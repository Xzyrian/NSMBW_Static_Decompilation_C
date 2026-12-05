#!/usr/bin/env python3
"""
brres2glb.py - convert an NW4R .brres (MDL0 v11 + TEX0 v3 + CHR0 v5, as used by
New Super Mario Bros. Wii) to a binary glTF 2.0 (.glb).

  python3 brres2glb.py model.brres out.glb [--model NAME[+NAME...]] [--attach MODEL:BONE]
                      [--png-dir DIR] [--embed used|all] [--name NAME] [--no-anims]

  e.g. Big Mario (body + head on the face_1 bone):
  python3 brres2glb.py model.brres Mario.glb --model MB_model+MH_model --attach MH_model:face_1

What goes into the GLB
  * every object (polygon) of the chosen MDL0 as one primitive, in bind pose,
    model space, with POSITION / NORMAL / COLOR_0 / TEXCOORD_n
  * the bone tree as glTF nodes plus a skin (rigid and enveloped vertices both
    become JOINTS_0 / WEIGHTS_0), so it imports as an armature
  * one glTF material per MDL0 material: first texture layer = base colour,
    wrap modes and filters from the layer, cull mode -> doubleSided,
    XLU flag -> BLEND
  * the TEX0s the models use, decoded to PNG and embedded (lightmaps like
    lm_01i ride along even though glTF has no slot for them); --embed all for every TEX0
  * every CHR0 baked per frame (60 fps) into glTF animations

Units are BRRES units (1:1) so the result can go back through BrawlBox/BrawlCrate
without rescaling.
"""
import argparse, io, json, math, os, struct, sys

import numpy as np
from PIL import Image

# ----------------------------------------------------------------------------
# BRRES container
# ----------------------------------------------------------------------------

def cstr(d, o):
    return d[o:d.index(b'\0', o)].decode('ascii', 'replace')


def index_group(d, off):
    """BRRES dictionary -> list of (name, absolute data offset)."""
    n = struct.unpack('>I', d[off + 4:off + 8])[0]
    out = []
    for i in range(1, n + 1):
        e = off + 8 + i * 16
        no, do = struct.unpack('>ii', d[e + 8:e + 16])
        out.append((cstr(d, off + no), off + do))
    return out


def brres_files(d):
    """-> {'MDL0': [(name, off)], 'TEX0': [...], 'CHR0': [...], ...}"""
    if d[:4] != b'bres':
        raise ValueError('not a BRRES file')
    root = struct.unpack('>H', d[0xC:0xE])[0]
    out = {}

    def walk(goff):
        for nm, off in index_group(d, goff):
            tag = d[off:off + 4]
            if tag in (b'MDL0', b'TEX0', b'PLT0', b'CHR0', b'CLR0', b'SRT0',
                       b'PAT0', b'VIS0', b'SHP0', b'SCN0'):
                out.setdefault(tag.decode(), []).append((nm, off))
            else:
                walk(off)
    walk(root + 8)
    return out

# ----------------------------------------------------------------------------
# TEX0 / PLT0 decoding
# ----------------------------------------------------------------------------

BLOCK = {0: (8, 8, 4), 1: (8, 4, 8), 2: (8, 4, 8), 3: (4, 4, 16), 4: (4, 4, 16),
         5: (4, 4, 16), 6: (4, 4, 32), 8: (8, 8, 4), 9: (8, 4, 8), 10: (4, 4, 16),
         14: (8, 8, 4)}
FMT_NAME = {0: 'I4', 1: 'I8', 2: 'IA4', 3: 'IA8', 4: 'RGB565', 5: 'RGB5A3',
            6: 'RGBA8', 8: 'CI4', 9: 'CI8', 10: 'CI14x2', 14: 'CMPR'}


def c565(v):
    r, g, b = (v >> 11) & 31, (v >> 5) & 63, v & 31
    return (r << 3 | r >> 2, g << 2 | g >> 4, b << 3 | b >> 2, 255)


def c5a3(v):
    if v & 0x8000:
        r, g, b = (v >> 10) & 31, (v >> 5) & 31, v & 31
        return (r << 3 | r >> 2, g << 3 | g >> 2, b << 3 | b >> 2, 255)
    a, r, g, b = (v >> 12) & 7, (v >> 8) & 15, (v >> 4) & 15, v & 15
    return (r * 17, g * 17, b * 17, a << 5 | a << 2 | a >> 1)


def decode_palette(d, off, fmt, n):
    pal = []
    for i in range(n):
        v = struct.unpack('>H', d[off + i * 2:off + i * 2 + 2])[0]
        if fmt == 0:      # IA8
            pal.append((v & 255, v & 255, v & 255, v >> 8))
        elif fmt == 1:    # RGB565
            pal.append(c565(v))
        else:             # RGB5A3
            pal.append(c5a3(v))
    return pal


def decode_tex(d, off, w, h, fmt, palette=None):
    """Decode one GX image level -> PIL RGBA image."""
    bw, bh, bpp = BLOCK[fmt]
    px = np.zeros((h + bh, w + bw, 4), np.uint8)
    bx_n, by_n = (w + bw - 1) // bw, (h + bh - 1) // bh
    p = off
    for by in range(by_n):
        for bx in range(bx_n):
            x0, y0 = bx * bw, by * bh
            if fmt == 6:   # RGBA8: AR plane then GB plane
                blk = d[p:p + 64]; p += 64
                for i in range(16):
                    a, r = blk[i * 2], blk[i * 2 + 1]
                    g, b = blk[32 + i * 2], blk[32 + i * 2 + 1]
                    px[y0 + i // 4, x0 + i % 4] = (r, g, b, a)
                continue
            if fmt == 14:  # CMPR: 2x2 DXT1 sub-blocks
                for sb in range(4):
                    blk = d[p:p + 8]; p += 8
                    c0, c1 = struct.unpack('>HH', blk[:4])
                    a, b = c565(c0), c565(c1)
                    if c0 > c1:
                        cols = [a, b, tuple((2 * a[k] + b[k]) // 3 for k in range(3)) + (255,),
                                tuple((a[k] + 2 * b[k]) // 3 for k in range(3)) + (255,)]
                    else:
                        cols = [a, b, tuple((a[k] + b[k]) // 2 for k in range(3)) + (255,), (0, 0, 0, 0)]
                    sx, sy = x0 + (sb & 1) * 4, y0 + (sb >> 1) * 4
                    for yy in range(4):
                        bits = blk[4 + yy]
                        for xx in range(4):
                            px[sy + yy, sx + xx] = cols[(bits >> (6 - xx * 2)) & 3]
                continue
            nbytes = bw * bh * bpp // 8
            blk = d[p:p + nbytes]; p += nbytes
            for i in range(bw * bh):
                yy, xx = divmod(i, bw)
                if bpp == 4:
                    v = (blk[i // 2] >> (4 if i % 2 == 0 else 0)) & 15
                elif bpp == 8:
                    v = blk[i]
                else:
                    v = struct.unpack('>H', blk[i * 2:i * 2 + 2])[0]
                if fmt == 0:
                    c = (v * 17,) * 3 + (255,)
                elif fmt == 1:
                    c = (v, v, v, 255)
                elif fmt == 2:
                    c = ((v & 15) * 17,) * 3 + ((v >> 4) * 17,)
                elif fmt == 3:
                    c = (v & 255,) * 3 + (v >> 8,)
                elif fmt == 4:
                    c = c565(v)
                elif fmt == 5:
                    c = c5a3(v)
                else:  # CI4 / CI8 / CI14x2
                    idx = v & 0x3FFF
                    c = palette[idx] if palette and idx < len(palette) else (255, 0, 255, 255)
                px[y0 + yy, x0 + xx] = c
    return Image.fromarray(px[:h, :w], 'RGBA')


def read_tex0(d, off, plt=None):
    (_m, _sz, ver, _br, data_off, name_off, flags, w, h, fmt, mips) = \
        struct.unpack('>4sIIiiiIHHII', d[off:off + 0x28])
    name = cstr(d, off + name_off)
    palette = None
    if fmt in (8, 9, 10):
        if plt is None:
            raise ValueError('%s is a palette format but no PLT0 was found' % name)
        poff = plt
        pfmt, pn = struct.unpack('>IH', d[poff + 0x18:poff + 0x1E])
        pdata = poff + struct.unpack('>i', d[poff + 0x10:poff + 0x14])[0]
        palette = decode_palette(d, pdata, pfmt, pn)
    img = decode_tex(d, off + data_off, w, h, fmt, palette)
    return name, img, FMT_NAME.get(fmt, str(fmt))

# ----------------------------------------------------------------------------
# MDL0
# ----------------------------------------------------------------------------

MDL0_SECTIONS = ['defs', 'bones', 'verts', 'norms', 'colors', 'uvs', 'furvec',
                 'furpos', 'mats', 'tev', 'objs', 'texlinks', 'pltlinks', 'user']
COMP_FMT = {0: ('B', 1), 1: ('b', 1), 2: ('H', 2), 3: ('h', 2), 4: ('f', 4)}


def mat34(d, o):
    m = np.eye(4)
    m[:3, :] = np.array(struct.unpack('>12f', d[o:o + 48])).reshape(3, 4)
    return m


def euler_to_quat(rx, ry, rz):
    """NW4R: R = Rz * Ry * Rx (degrees) -> quaternion xyzw."""
    hx, hy, hz = (math.radians(a) / 2 for a in (rx, ry, rz))
    cx, sx, cy, sy, cz, sz = math.cos(hx), math.sin(hx), math.cos(hy), math.sin(hy), math.cos(hz), math.sin(hz)
    w = cz * cy * cx + sz * sy * sx
    x = cz * cy * sx - sz * sy * cx
    y = cz * sy * cx + sz * cy * sx
    z = sz * cy * cx - cz * sy * sx
    return [x, y, z, w]


def srt_matrix(s, r, t):
    rx, ry, rz = (math.radians(a) for a in r)
    Rx = np.array([[1, 0, 0], [0, math.cos(rx), -math.sin(rx)], [0, math.sin(rx), math.cos(rx)]])
    Ry = np.array([[math.cos(ry), 0, math.sin(ry)], [0, 1, 0], [-math.sin(ry), 0, math.cos(ry)]])
    Rz = np.array([[math.cos(rz), -math.sin(rz), 0], [math.sin(rz), math.cos(rz), 0], [0, 0, 1]])
    m = np.eye(4)
    m[:3, :3] = Rz @ Ry @ Rx @ np.diag(s)
    m[:3, 3] = t
    return m


class MDL0:
    def __init__(self, d, off):
        self.d = d
        self.off = off
        ver = struct.unpack('>I', d[off + 8:off + 12])[0]
        if ver != 11:
            print('warning: MDL0 version %d (parser written for v11)' % ver, file=sys.stderr)
        secs = struct.unpack('>14i', d[off + 0x10:off + 0x48])
        self.g = {k: (index_group(d, off + s) if s else []) for k, s in zip(MDL0_SECTIONS, secs)}
        self.name = cstr(d, off + struct.unpack('>i', d[off + 0x48:off + 0x4C])[0])
        self.read_bones()
        self.read_defs()
        self.arrays = {k: {} for k in ('verts', 'norms', 'colors', 'uvs')}
        for k in self.arrays:
            for i, (nm, o) in enumerate(self.g[k]):
                idx = struct.unpack('>i', d[o + 0x10:o + 0x14])[0]
                self.arrays[k][idx] = (nm, self.read_array(k, o))
        self.read_materials()
        self.objects = [self.read_object(nm, o) for nm, o in self.g['objs']]

    # -- bones --------------------------------------------------------------
    def read_bones(self):
        d = self.d
        self.bones = []
        by_off = {}
        for nm, o in self.g['bones']:
            idx, node_id, flags, bb = struct.unpack('>IIII', d[o + 0x0C:o + 0x1C])
            s = struct.unpack('>3f', d[o + 0x20:o + 0x2C])
            r = struct.unpack('>3f', d[o + 0x2C:o + 0x38])
            t = struct.unpack('>3f', d[o + 0x38:o + 0x44])
            parent_rel = struct.unpack('>i', d[o + 0x5C:o + 0x60])[0]
            b = dict(name=nm, off=o, index=idx, node_id=node_id, flags=flags, billboard=bb,
                     s=s, r=r, t=t, parent_off=(o + parent_rel) if parent_rel else None,
                     world=mat34(d, o + 0x70), inv=mat34(d, o + 0xA0))
            by_off[o] = b
            self.bones.append(b)
        self.bones.sort(key=lambda b: b['index'])
        for b in self.bones:
            b['parent'] = by_off[b['parent_off']]['index'] if b['parent_off'] else -1
        # sanity: the stored world matrix should equal the SRT chain
        for b in self.bones:
            local = srt_matrix(b['s'], b['r'], b['t'])
            calc = local if b['parent'] < 0 else self.bones[b['parent']]['calc'] @ local
            b['calc'] = calc
            if not np.allclose(calc, b['world'], atol=1e-3):
                print('note: bone %s stored matrix differs from its SRT chain' % b['name'], file=sys.stderr)

    # -- definitions (NodeTree / NodeMix / DrawOpa / DrawXlu) ----------------
    def read_defs(self):
        d = self.d
        # matrix id -> [(bone index, weight)]
        self.mtx = {}
        for b in self.bones:
            self.mtx[b['node_id']] = [(b['index'], 1.0)]
        self.draws = []
        for nm, o in self.g['defs']:
            p = o
            while True:
                op = d[p]
                if op == 0x01:
                    break
                elif op == 0x02:   # NodeTree: bone, parent matrix
                    p += 5
                elif op == 0x03:   # NodeMix: weighted envelope
                    mid, n = struct.unpack('>HB', d[p + 1:p + 4]); p += 4
                    infl = []
                    for _ in range(n):
                        bid, w = struct.unpack('>Hf', d[p:p + 6]); p += 6
                        bone = next(b for b in self.bones if b['node_id'] == bid)
                        infl.append((bone['index'], w))
                    self.mtx[mid] = infl
                elif op == 0x04:   # Draw: material, object, bone, priority
                    mat, obj, bone, prio = struct.unpack('>HHHB', d[p + 1:p + 8]); p += 8
                    self.draws.append(dict(list=nm, mat=mat, obj=obj, bone=bone, prio=prio))
                elif op == 0x05:   # NodeMix: matrix id -> bone (single influence)
                    mid, bone = struct.unpack('>HH', d[p + 1:p + 5]); p += 5
                    self.mtx[mid] = [(bone, 1.0)]
                elif op == 0x06:   # duplicate matrix
                    p += 5
                else:
                    raise ValueError('unknown definition opcode %#x in %s' % (op, nm))

    # -- vertex arrays -------------------------------------------------------
    def read_array(self, kind, o):
        d = self.d
        data_off = struct.unpack('>i', d[o + 0x08:o + 0x0C])[0]
        comp, fmt = struct.unpack('>II', d[o + 0x14:o + 0x1C])
        if kind == 'colors':
            stride, count = struct.unpack('>BxH', d[o + 0x1C:o + 0x20])
            base = o + data_off
            out = []
            for i in range(count):
                e = d[base + i * stride:base + i * stride + stride]
                if fmt == 0:
                    c = c565(struct.unpack('>H', e[:2])[0])
                elif fmt == 1:
                    c = (e[0], e[1], e[2], 255)
                elif fmt == 2:
                    c = (e[0], e[1], e[2], 255)
                elif fmt == 3:
                    v = struct.unpack('>H', e[:2])[0]
                    c = tuple(((v >> s) & 15) * 17 for s in (12, 8, 4, 0))
                elif fmt == 4:
                    v = e[0] << 16 | e[1] << 8 | e[2]
                    c = tuple(int(((v >> s) & 63) * 255 / 63 + .5) for s in (18, 12, 6, 0))
                else:
                    c = tuple(e[:4])
                out.append(c)
            return np.array(out, np.uint8)
        div, stride, count = struct.unpack('>BBH', d[o + 0x1C:o + 0x20])
        ncomp = {'verts': (2, 3), 'norms': (3, 9, 9), 'uvs': (1, 2)}[kind][comp]
        if kind == 'norms' and comp:
            ncomp = 9  # NBT: keep only N below
        code, size = COMP_FMT[fmt]
        base = o + data_off
        vals = []
        for i in range(count):
            e = base + i * stride
            v = struct.unpack('>%d%s' % (ncomp, code), d[e:e + ncomp * size])
            vals.append(v)
        a = np.array(vals, np.float64)
        if fmt != 4:
            a /= float(1 << div)
        if kind == 'norms':
            a = a[:, :3]
        if kind == 'verts' and a.shape[1] == 2:
            a = np.hstack([a, np.zeros((len(a), 1))])
        if kind == 'uvs' and a.shape[1] == 1:
            a = np.hstack([a, np.zeros((len(a), 1))])
        return a

    # -- materials -----------------------------------------------------------
    def read_materials(self):
        d = self.d
        self.materials = []
        for nm, o in self.g['mats']:
            idx, flags = struct.unpack('>II', d[o + 0x0C:o + 0x14])
            ntexgen, nchan, nstage, nind = d[o + 0x14:o + 0x18]
            cull = struct.unpack('>I', d[o + 0x18:o + 0x1C])[0]
            nlayer, lay_rel = struct.unpack('>Ii', d[o + 0x2C:o + 0x34])
            layers = []
            for i in range(nlayer):
                L = o + lay_rel + i * 0x34
                tname = cstr(d, L + struct.unpack('>i', d[L:L + 4])[0])
                tex_id, pal_id, ws, wt, minf, magf = struct.unpack('>IIIIII', d[L + 0x10:L + 0x28])
                lod_bias = struct.unpack('>f', d[L + 0x28:L + 0x2C])[0]
                # texture SRT block (fixed spot in the v10/v11 material): u32 flags,
                # u32 matrix mode, then 8 x (scaleS, scaleT, rot, transS, transT)
                srt = struct.unpack('>5f', d[o + 0x1B0 + i * 20:o + 0x1B0 + i * 20 + 20]) if i < 8 else (1, 1, 0, 0, 0)
                layers.append(dict(tex=tname, tex_id=tex_id, wrap_s=ws, wrap_t=wt,
                                   min=minf, mag=magf, lod_bias=lod_bias, srt=srt))
            mtx_mode = struct.unpack('>I', d[o + 0x1AC:o + 0x1B0])[0]
            self.materials.append(dict(name=nm, index=idx, xlu=bool(flags & 0x80000000),
                                       cull=cull, layers=layers, ntexgen=ntexgen, texmtx_mode=mtx_mode))
        self.materials.sort(key=lambda m: m['index'])

    # -- objects -------------------------------------------------------------
    def read_object(self, nm, o):
        d = self.d
        node_id = struct.unpack('>i', d[o + 0x08:o + 0x0C])[0]
        vcd_lo, vcd_hi = struct.unpack('>II', d[o + 0x0C:o + 0x14])
        prim_size, _, prim_rel = struct.unpack('>IIi', d[o + 0x24:o + 0x30])
        idx = struct.unpack('>I', d[o + 0x3C:o + 0x40])[0]
        ids = struct.unpack('>hhhh8h', d[o + 0x48:o + 0x60])
        vid, nid, cid0, cid1, uids = ids[0], ids[1], ids[2], ids[3], ids[4:]
        tbl_rel = struct.unpack('>i', d[o + 0x64:o + 0x68])[0]
        tcount = struct.unpack('>I', d[o + tbl_rel:o + tbl_rel + 4])[0]
        node_table = list(struct.unpack('>%dH' % tcount, d[o + tbl_rel + 4:o + tbl_rel + 4 + 2 * tcount]))

        # attribute list in GX order: (name, kind)  kind: 0 none 1 direct 2 idx8 3 idx16
        attrs = [('pnmtx', vcd_lo & 1)]
        for i in range(8):
            attrs.append(('texmtx%d' % i, (vcd_lo >> (1 + i)) & 1))
        attrs += [('pos', (vcd_lo >> 9) & 3), ('nrm', (vcd_lo >> 11) & 3),
                  ('clr0', (vcd_lo >> 13) & 3), ('clr1', (vcd_lo >> 15) & 3)]
        for i in range(8):
            attrs.append(('tex%d' % i, (vcd_hi >> (2 * i)) & 3))
        attrs = [(n, k) for n, k in attrs if k]
        for n, k in attrs:
            if k == 1 and n not in ('pnmtx',) and not n.startswith('texmtx'):
                raise ValueError('%s: direct (non-indexed) %s data is not supported' % (nm, n))

        p = o + 0x24 + prim_rel
        end = p + prim_size
        slots = {}         # PNMTX slot -> matrix id
        tris = []          # list of 3 vertex tuples
        while p < end:
            op = d[p]
            if op == 0:
                p += 1
            elif op in (0x20, 0x28, 0x30, 0x38):
                mi, addr = struct.unpack('>HH', d[p + 1:p + 5]); p += 5
                if op == 0x20:
                    slots[(addr & 0xFFF) // 12] = mi
            elif op == 0x08:
                p += 6
            elif op == 0x10:
                n = struct.unpack('>H', d[p + 1:p + 3])[0] + 1
                p += 5 + 4 * n
            elif op & 0xF8 in (0x80, 0x90, 0x98, 0xA0, 0xA8, 0xB0, 0xB8):
                prim = op & 0xF8
                count = struct.unpack('>H', d[p + 1:p + 3])[0]; p += 3
                verts = []
                for _ in range(count):
                    v = {}
                    for n, k in attrs:
                        if k == 1 or k == 2:
                            v[n] = d[p]; p += 1
                        else:
                            v[n] = struct.unpack('>H', d[p:p + 2])[0]; p += 2
                    mtx = slots.get(v['pnmtx'] // 3) if 'pnmtx' in v else None
                    verts.append((mtx, v.get('pos'), v.get('nrm'), v.get('clr0'), v.get('clr1'),
                                  tuple(v.get('tex%d' % i) for i in range(8))))
                # GX front faces are clockwise; emit counter-clockwise for glTF
                if prim == 0x90:
                    for i in range(0, count - 2, 3):
                        tris.append((verts[i], verts[i + 2], verts[i + 1]))
                elif prim == 0x98:
                    for i in range(count - 2):
                        a, b, c = verts[i], verts[i + 1], verts[i + 2]
                        tris.append((a, c, b) if i % 2 == 0 else (a, b, c))
                elif prim == 0xA0:
                    for i in range(1, count - 1):
                        tris.append((verts[0], verts[i + 1], verts[i]))
                elif prim == 0x80:
                    for i in range(0, count - 3, 4):
                        q = verts[i:i + 4]
                        tris.append((q[0], q[2], q[1]))
                        tris.append((q[0], q[3], q[2]))
                # lines / points carry no surface: skipped
            else:
                raise ValueError('%s: unknown display list opcode %#x at %#x' % (nm, op, p))
        return dict(name=nm, index=idx, node_id=node_id, vid=vid, nid=nid,
                    cid=(cid0, cid1), uids=uids, tris=tris, node_table=node_table)

# ----------------------------------------------------------------------------
# CHR0
# ----------------------------------------------------------------------------

def hermite(keys, f):
    if f <= keys[0][0]:
        return keys[0][1]
    if f >= keys[-1][0]:
        return keys[-1][1]
    for (f0, v0, t0), (f1, v1, t1) in zip(keys, keys[1:]):
        if f0 <= f <= f1:
            span = f1 - f0
            if span == 0:
                return v1
            s = (f - f0) / span
            s2, s3 = s * s, s * s * s
            return ((2 * s3 - 3 * s2 + 1) * v0 + (s3 - 2 * s2 + s) * span * t0 +
                    (-2 * s3 + 3 * s2) * v1 + (s3 - s2) * span * t1)
    return keys[-1][1]


def read_curve(d, o, fmt, nframes):
    """-> function frame -> value"""
    if fmt == 1:    # I4
        n, _, _fs, step, base = struct.unpack('>HHfff', d[o:o + 16])
        keys = []
        for i in range(n):
            v = struct.unpack('>I', d[o + 16 + i * 4:o + 20 + i * 4])[0]
            tan = ((v & 0xFFF) ^ 0x800) - 0x800
            keys.append((v >> 24, base + step * ((v >> 12) & 0xFFF), tan / 32.0))
        return lambda f: hermite(keys, f)
    if fmt == 2:    # I6
        n, _, _fs, step, base = struct.unpack('>HHfff', d[o:o + 16])
        keys = []
        for i in range(n):
            fr, st, tan = struct.unpack('>HHh', d[o + 16 + i * 6:o + 22 + i * 6])
            keys.append((fr / 32.0, base + step * st, tan / 256.0))
        return lambda f: hermite(keys, f)
    if fmt == 3:    # I12
        n, _, _fs = struct.unpack('>HHf', d[o:o + 8])
        keys = [struct.unpack('>fff', d[o + 8 + i * 12:o + 20 + i * 12]) for i in range(n)]
        return lambda f: hermite(keys, f)
    if fmt in (4, 5):  # L1 / L2 linear, header step + base
        step, base = struct.unpack('>ff', d[o:o + 8])
        code, sz = ('B', 1) if fmt == 4 else ('H', 2)
        vals = [base + step * struct.unpack('>' + code, d[o + 8 + i * sz:o + 8 + (i + 1) * sz])[0]
                for i in range(nframes + 1)]
        return lambda f: vals[min(int(round(f)), len(vals) - 1)]
    if fmt == 6:    # L4 float per frame
        vals = [struct.unpack('>f', d[o + i * 4:o + i * 4 + 4])[0] for i in range(nframes + 1)]
        return lambda f: vals[min(int(round(f)), len(vals) - 1)]
    raise ValueError('unknown CHR0 key format %d' % fmt)


def read_chr0(d, off):
    ver = struct.unpack('>I', d[off + 8:off + 12])[0]
    if ver == 5:
        data_rel, _user, name_rel, _path = struct.unpack('>iiii', d[off + 0x10:off + 0x20])
        nframes, nbones, loop = struct.unpack('>HHI', d[off + 0x20:off + 0x28])
    else:  # v4
        data_rel, name_rel, _path = struct.unpack('>iii', d[off + 0x10:off + 0x1C])
        nframes, nbones, loop = struct.unpack('>HHI', d[off + 0x1C:off + 0x24])
    name = cstr(d, off + name_rel)
    tracks = {}
    for bname, b in index_group(d, off + data_rel):
        fl = struct.unpack('>I', d[b + 4:b + 8])[0]
        p = b + 8
        tr = dict(flags=fl)
        for comp, exist_bit, iso_bit, fixed0, fmt in (
                ('s', 22, 4, 13, (fl >> 25) & 3),
                ('r', 23, 5, 16, (fl >> 27) & 7),
                ('t', 24, 6, 19, (fl >> 30) & 3)):
            if not (fl >> exist_bit) & 1:
                continue
            iso = (fl >> iso_bit) & 1
            axes = []
            for ax in range(1 if iso else 3):
                fixed = (fl >> (fixed0 + ax)) & 1
                raw = d[p:p + 4]; p += 4
                if fixed:
                    val = struct.unpack('>f', raw)[0]
                    axes.append(lambda f, v=val: v)
                else:
                    rel = struct.unpack('>i', raw)[0]
                    axes.append(read_curve(d, b + rel, fmt, nframes))
            if iso:
                axes = axes * 3
            tr[comp] = axes
        tracks[bname] = tr
    return dict(name=name, frames=nframes, loop=bool(loop), tracks=tracks)

# ----------------------------------------------------------------------------
# GLB writer
# ----------------------------------------------------------------------------

class GLTF:
    def __init__(self):
        self.j = {'asset': {'version': '2.0', 'generator': 'brres2glb.py'},
                  'scene': 0, 'scenes': [{'nodes': []}], 'nodes': [], 'meshes': [],
                  'materials': [], 'textures': [], 'images': [], 'samplers': [],
                  'accessors': [], 'bufferViews': [], 'buffers': [{'byteLength': 0}]}
        self.bin = bytearray()

    def view(self, data, target=None):
        while len(self.bin) % 4:
            self.bin.append(0)
        bv = {'buffer': 0, 'byteOffset': len(self.bin), 'byteLength': len(data)}
        if target:
            bv['target'] = target
        self.bin += data
        self.j['bufferViews'].append(bv)
        return len(self.j['bufferViews']) - 1

    def accessor(self, arr, ctype, atype, target=None, normalized=False, minmax=False):
        arr = np.ascontiguousarray(arr)
        bv = self.view(arr.tobytes(), target)
        acc = {'bufferView': bv, 'componentType': ctype, 'count': int(arr.shape[0]), 'type': atype}
        if normalized:
            acc['normalized'] = True
        if minmax:
            a2 = arr.reshape(arr.shape[0], -1)
            acc['min'] = [float(x) for x in a2.min(0)]
            acc['max'] = [float(x) for x in a2.max(0)]
        self.j['accessors'].append(acc)
        return len(self.j['accessors']) - 1

    def save(self, path):
        while len(self.bin) % 4:
            self.bin.append(0)
        self.j['buffers'][0]['byteLength'] = len(self.bin)
        for k in [k for k, v in self.j.items() if isinstance(v, list) and not v]:
            del self.j[k]
        js = json.dumps(self.j, separators=(',', ':')).encode()
        js += b' ' * ((4 - len(js) % 4) % 4)
        total = 12 + 8 + len(js) + 8 + len(self.bin)
        with open(path, 'wb') as f:
            f.write(struct.pack('<4sII', b'glTF', 2, total))
            f.write(struct.pack('<I4s', len(js), b'JSON')); f.write(js)
            f.write(struct.pack('<I4s', len(self.bin), b'BIN\0')); f.write(self.bin)


WRAP = {0: 33071, 1: 10497, 2: 33648}   # clamp, repeat, mirror
FILTER = {0: 9728, 1: 9729, 2: 9984, 3: 9985, 4: 9986, 5: 9987}


def _sampler_for(layer):
    return {'wrapS': WRAP.get(layer['wrap_s'], 10497), 'wrapT': WRAP.get(layer['wrap_t'], 10497),
            'magFilter': 9729 if layer['mag'] else 9728, 'minFilter': FILTER.get(layer['min'], 9729)}


def convert(brres_path, out_path, model=None, png_dir=None, anims=True, fps=60,
            attach=None, embed='used', name=None):
    """
    model   : model name, or several joined with '+', e.g. 'MB_model+MH_model'
              (default: the first MDL0 in the file)
    attach  : {'MH_model': 'face_1'} - parent that model's root bone under a bone
              of an earlier model, merging everything into one armature
    embed   : 'used' (textures referenced by the chosen models) or 'all'
    """
    d = open(brres_path, 'rb').read()
    files = brres_files(d)
    all_mdls = files.get('MDL0', [])
    if not all_mdls:
        raise SystemExit('no MDL0 in %s' % brres_path)
    wanted = model.split('+') if model else [all_mdls[0][0]]
    by_name = dict(all_mdls)
    for w in wanted:
        if w not in by_name:
            raise SystemExit('no model named %s (have: %s)' % (w, ', '.join(by_name)))
    attach = attach or {}
    mdls = [(w, MDL0(d, by_name[w])) for w in wanted]
    G = GLTF()
    title = name or '+'.join(wanted)
    report = {'models': wanted}

    # ---- merged skeleton -------------------------------------------------
    # gbones: global list of dicts {name, parent(global), s, r, t, world(scene space)}
    gbones, part_base = [], {}
    for mname, mdl in mdls:
        base = len(gbones)
        part_base[mname] = base
        attach_world, attach_idx = np.eye(4), -1
        if mname in attach:
            tgt = attach[mname]
            hit = [i for i, b in enumerate(gbones) if b['name'] == tgt]
            if not hit:
                raise SystemExit('%s: attach bone %s not found in earlier models' % (mname, tgt))
            attach_idx = hit[0]
            attach_world = gbones[attach_idx]['world']
        for b in mdl.bones:
            gbones.append(dict(name=b['name'], s=b['s'], r=b['r'], t=b['t'],
                               parent=(base + b['parent']) if b['parent'] >= 0 else attach_idx,
                               world=attach_world @ b['world'], part=mname))
        mdl.attach_world = attach_world
    names = [b['name'] for b in gbones]
    if len(set(names)) != len(names):
        for b in gbones:
            if names.count(b['name']) > 1:
                b['name'] = '%s.%s' % (b['part'], b['name'])

    for b in gbones:
        n = {'name': b['name']}
        if any(abs(x - 1) > 1e-6 for x in b['s']):
            n['scale'] = list(b['s'])
        if any(abs(x) > 1e-6 for x in b['r']):
            n['rotation'] = euler_to_quat(*b['r'])
        if any(abs(x) > 1e-6 for x in b['t']):
            n['translation'] = list(b['t'])
        G.j['nodes'].append(n)
    for i, b in enumerate(gbones):
        if b['parent'] >= 0:
            G.j['nodes'][b['parent']].setdefault('children', []).append(i)
    roots = [i for i, b in enumerate(gbones) if b['parent'] < 0]

    # ---- textures ----------------------------------------------------------
    used = set()
    for _, mdl in mdls:
        for m in mdl.materials:
            used.update(l['tex'] for l in m['layers'])
    plts = dict(files.get('PLT0', []))
    tex_index = {}
    report['textures'] = []
    for tname, toff in files.get('TEX0', []):
        tname_d, img, fmt = read_tex0(d, toff, plts.get(tname))
        if png_dir:
            os.makedirs(png_dir, exist_ok=True)
            img.save(os.path.join(png_dir, tname_d + '.png'))
        if embed == 'used' and tname_d not in used:
            continue
        buf = io.BytesIO(); img.save(buf, 'PNG')
        G.j['images'].append({'name': tname_d, 'mimeType': 'image/png', 'bufferView': G.view(buf.getvalue())})
        tex_index[tname_d] = len(G.j['images']) - 1
        report['textures'].append('%s %dx%d %s' % (tname_d, img.width, img.height, fmt))

    # ---- materials -----------------------------------------------------------
    mat_index = {}   # (model, material index) -> glTF material
    mat_names = set()
    for mname, mdl in mdls:
        for m in mdl.materials:
            nm = m['name'] if m['name'] not in mat_names else '%s.%s' % (mname, m['name'])
            mat_names.add(nm)
            gm = {'name': nm, 'pbrMetallicRoughness': {'metallicFactor': 0.0, 'roughnessFactor': 1.0},
                  'doubleSided': m['cull'] == 0,
                  'extras': {'brres_model': mname, 'brres_material': m['name'],
                             'brres_layers': [l['tex'] for l in m['layers']]}}
            if m['xlu']:
                gm['alphaMode'] = 'BLEND'
            base = next((l for l in m['layers'] if l['tex'] in tex_index), None)
            if base:
                G.j['samplers'].append(_sampler_for(base))
                G.j['textures'].append({'name': base['tex'], 'source': tex_index[base['tex']],
                                        'sampler': len(G.j['samplers']) - 1})
                gm['pbrMetallicRoughness']['baseColorTexture'] = {'index': len(G.j['textures']) - 1}
            G.j['materials'].append(gm)
            mat_index[(mname, m['index'])] = len(G.j['materials']) - 1

    # ---- geometry ------------------------------------------------------------
    prims, nverts, ntris = [], 0, 0
    for mname, mdl in mdls:
        base_i = part_base[mname]
        draws = sorted(mdl.draws, key=lambda x: (x['list'] != 'DrawOpa', x['prio'], x['obj']))
        if not draws:
            draws = [dict(mat=0, obj=o['index'], bone=0) for o in mdl.objects]
        objs = {o['index']: o for o in mdl.objects}
        for dr in draws:
            o = objs[dr['obj']]
            pos_a = mdl.arrays['verts'][o['vid']][1]
            nrm_a = mdl.arrays['norms'][o['nid']][1] if o['nid'] >= 0 else None
            clr_a = mdl.arrays['colors'][o['cid'][0]][1] if o['cid'][0] >= 0 else None
            uv_sets = [(i, mdl.arrays['uvs'][u][1]) for i, u in enumerate(o['uids']) if u >= 0]
            uniq, index = {}, []
            for tri in o['tris']:
                for v in tri:
                    if v not in uniq:
                        uniq[v] = len(uniq)
                    index.append(uniq[v])
            verts = list(uniq)
            nv = len(verts)
            P, N = np.zeros((nv, 3)), np.zeros((nv, 3))
            C = np.zeros((nv, 4), np.uint8)
            UV = {i: np.zeros((nv, 2)) for i, _ in uv_sets}
            J, W = np.zeros((nv, 4), np.uint16), np.zeros((nv, 4), np.float32)
            if o['node_id'] >= 0:
                obj_bone = next((b['index'] for b in mdl.bones if b['node_id'] == o['node_id']), dr.get('bone', 0))
            else:
                obj_bone = dr.get('bone', 0)
            for k, (mtx, pi, ni, ci, _c1, ti) in enumerate(verts):
                infl = [(obj_bone, 1.0)] if mtx is None else mdl.mtx[mtx]
                p = np.append(pos_a[pi], 1.0)
                n = nrm_a[ni] if nrm_a is not None else np.zeros(3)
                if len(infl) == 1:   # rigid: bone space -> model space
                    wm = mdl.bones[infl[0][0]]['world']
                    p = wm @ p
                    n = wm[:3, :3] @ n
                p = mdl.attach_world @ p           # model space -> scene space
                n = mdl.attach_world[:3, :3] @ n
                P[k] = p[:3]
                ln = np.linalg.norm(n)
                N[k] = n / ln if ln > 1e-8 else (0, 1, 0)
                if clr_a is not None:
                    C[k] = clr_a[ci]
                for i, arr in uv_sets:
                    UV[i][k] = arr[ti[i]]
                infl = sorted(infl, key=lambda x: -x[1])[:4]
                tw = sum(w for _, w in infl)
                for s, (bi, w) in enumerate(infl):
                    J[k, s] = base_i + bi
                    W[k, s] = w / tw
            attrs = {'POSITION': G.accessor(P.astype(np.float32), 5126, 'VEC3', 34962, minmax=True),
                     'JOINTS_0': G.accessor(J, 5123, 'VEC4', 34962),
                     'WEIGHTS_0': G.accessor(W, 5126, 'VEC4', 34962)}
            if nrm_a is not None:
                attrs['NORMAL'] = G.accessor(N.astype(np.float32), 5126, 'VEC3', 34962)
            if clr_a is not None:
                attrs['COLOR_0'] = G.accessor(C, 5121, 'VEC4', 34962, normalized=True)
            # bake the base layer's texture SRT into its UV set (glTF has no per-layer matrix)
            mat = next(m for m in mdl.materials if m['index'] == dr['mat'])
            if mat['layers'] and uv_sets:
                sx, sy, rot, tx, ty = mat['layers'][0]['srt']
                if (sx, sy, rot, tx, ty) != (1, 1, 0, 0, 0):
                    uv = UV[uv_sets[0][0]]
                    if mat['texmtx_mode'] == 0:      # Maya: S scales from 0, T from 1
                        uv[:, 0] = sx * (uv[:, 0] - tx)
                        uv[:, 1] = sy * (uv[:, 1] - 1 + ty) + 1
                    else:                            # XSI / 3ds Max: about the centre
                        uv[:, 0] = sx * (uv[:, 0] - 0.5 - tx) + 0.5
                        uv[:, 1] = sy * (uv[:, 1] - 0.5 + ty) + 0.5
                    note = '%s: texture scale %g x %g baked into UVs' % (mat['name'], sx, sy)
                    if rot or tx or ty:
                        note += ' (rotation %g / translation %g,%g: approximate)' % (rot, tx, ty)
                    report.setdefault('notes', []).append(note)
            for slot, (i, _) in enumerate(uv_sets):
                attrs['TEXCOORD_%d' % slot] = G.accessor(UV[i].astype(np.float32), 5126, 'VEC2', 34962)
            ix = np.array(index, np.uint16 if nv < 65536 else np.uint32)
            prims.append({'attributes': attrs, 'material': mat_index[(mname, dr['mat'])], 'mode': 4,
                          'indices': G.accessor(ix, 5123 if ix.dtype == np.uint16 else 5125, 'SCALAR', 34963),
                          'extras': {'brres_model': mname, 'brres_object': o['name']}})
            nverts += nv; ntris += len(index) // 3
            if nrm_a is not None and len(index):
                tri = np.array(index).reshape(-1, 3)
                fn = np.cross(P[tri[:, 1]] - P[tri[:, 0]], P[tri[:, 2]] - P[tri[:, 0]])
                agree = np.mean(np.einsum('ij,ij->i', fn, N[tri].sum(1)) > 0)
                report.setdefault('winding_agreement', []).append(round(float(agree), 3))

    G.j['meshes'].append({'name': title, 'primitives': prims})
    inv = np.array([np.linalg.inv(b['world']).T for b in gbones], np.float32)   # column-major
    G.j['skins'] = [{'name': title + '_skin', 'joints': list(range(len(gbones))), 'skeleton': roots[0],
                     'inverseBindMatrices': G.accessor(inv.reshape(len(gbones), 16), 5126, 'MAT4')}]
    G.j['nodes'].append({'name': title, 'mesh': 0, 'skin': 0})
    G.j['scenes'][0]['nodes'] = [len(G.j['nodes']) - 1] + roots
    G.j['scenes'][0]['name'] = title

    # ---- CHR0 animations (bones matched by name) -----------------------------
    report['animations'] = []
    if anims and files.get('CHR0'):
        G.j['animations'] = []
        for aname, aoff in files['CHR0']:
            a = read_chr0(d, aoff)
            frames = np.arange(a['frames'] + 1) if a['frames'] else np.array([0])
            t_acc = G.accessor((frames / float(fps)).astype(np.float32), 5126, 'SCALAR', minmax=True)
            chans, samplers = [], []
            for bname, tr in a['tracks'].items():
                gi = next((i for i, b in enumerate(gbones)
                           if b['name'] == bname or b['name'].endswith('.' + bname)), None)
                if gi is None:
                    continue
                bone = gbones[gi]
                fl = tr['flags']
                S, R, T = [], [], []
                for f in frames:
                    s, r, t = list(bone['s']), list(bone['r']), list(bone['t'])
                    if fl & 2:
                        s, r, t = [1, 1, 1], [0, 0, 0], [0, 0, 0]
                    if fl & 8 and 's' not in tr:
                        s = [1, 1, 1]
                    if fl & 4:
                        if 'r' not in tr: r = [0, 0, 0]
                        if 't' not in tr: t = [0, 0, 0]
                    if 's' in tr: s = [c(f) for c in tr['s']]
                    if 'r' in tr: r = [c(f) for c in tr['r']]
                    if 't' in tr: t = [c(f) for c in tr['t']]
                    S.append(s); R.append(euler_to_quat(*r)); T.append(t)
                R = np.array(R)
                for i in range(1, len(R)):
                    if np.dot(R[i], R[i - 1]) < 0:
                        R[i] = -R[i]
                for path, arr in (('scale', np.array(S)), ('rotation', R), ('translation', np.array(T))):
                    acc = G.accessor(arr.astype(np.float32), 5126, 'VEC4' if path == 'rotation' else 'VEC3')
                    samplers.append({'input': t_acc, 'output': acc, 'interpolation': 'LINEAR'})
                    chans.append({'sampler': len(samplers) - 1, 'target': {'node': gi, 'path': path}})
            if chans:
                G.j['animations'].append({'name': a['name'], 'channels': chans, 'samplers': samplers,
                                          'extras': {'frames': a['frames'], 'loop': a['loop'], 'fps': fps}})
                report['animations'].append('%s %d frames%s' % (a['name'], a['frames'], ' loop' if a['loop'] else ''))

    G.j['extras'] = {'source': os.path.basename(brres_path), 'models': wanted,
                     'attach': attach, 'units': 'BRRES units (1:1)'}
    G.save(out_path)
    report.update(bones=[b['name'] for b in gbones], materials=[m['name'] for m in G.j['materials']],
                  vertices=nverts, triangles=ntris)
    return report


if __name__ == '__main__':
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('brres'); ap.add_argument('glb')
    ap.add_argument('--model', help="model name, or several joined with '+' (e.g. MB_model+MH_model)")
    ap.add_argument('--attach', action='append', default=[], metavar='MODEL:BONE',
                    help='parent MODEL under BONE of an earlier model (e.g. MH_model:face_1)')
    ap.add_argument('--png-dir', help='also write every TEX0 in the file as PNG here')
    ap.add_argument('--embed', choices=('used', 'all'), default='used',
                    help='which textures go inside the GLB (default: the ones the models use)')
    ap.add_argument('--name', help='name for the merged mesh/scene')
    ap.add_argument('--no-anims', action='store_true')
    a = ap.parse_args()
    att = dict(x.split(':', 1) for x in a.attach)
    r = convert(a.brres, a.glb, a.model, a.png_dir, not a.no_anims, attach=att, embed=a.embed, name=a.name)
    for k, v in r.items():
        print('%s: %s' % (k, v))
