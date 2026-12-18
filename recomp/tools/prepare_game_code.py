#!/usr/bin/env python3
"""Make orig/ and linked/ (the game's code, never in git) from the extracted disc.

The build recompiles the game's own code, so it needs it from the player's copy of the game:
  orig/main.dol                 the disc's sys/main.dol
  orig/<module>.rel             the disc's files/rels/<module>.rel.LZ, decompressed (LZ77, type 0x11)
  linked/                       the modules linked at their in-game addresses (tools/link_rels.py)
The extracted disc is looked for in NSMBW_DISC_DIR, ../extracted (beside recomp/), then
../game/disc. Extract it with Dolphin: right-click the game > Properties > Filesystem > right-click
the disc > Extract Entire Disc..., into the folder "extracted" beside recomp/ (the USA disc, rev 2).
Run by build.py before generating; does nothing when orig/ and linked/ are already there.
"""
import os, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
MODULES = ['d_profileNP', 'd_basesNP', 'd_enemiesNP', 'd_en_bossNP']
LZ11 = 0x11                                          # (the compression type byte the modules use)
LZ_SHORT, LZ_MID, LZ_LONG = 0x1, 0x11, 0x111         # (the length bias of the three match forms)


def lz11_decompress(src):
    """Nintendo's LZ77 type 0x11: a flag byte per 8 items, each a literal byte or a back-reference"""
    if src[0] != LZ11: raise ValueError('not LZ77 type 0x11 (first byte %02X)' % src[0])
    size, pos = int.from_bytes(src[1:4], 'little'), 4
    if size == 0: size, pos = int.from_bytes(src[4:8], 'little'), 8
    out = bytearray()
    while len(out) < size:
        flags = src[pos]; pos += 1
        for bit in range(8):
            if len(out) >= size: break
            if not flags & (0x80 >> bit):
                out.append(src[pos]); pos += 1
                continue
            b0 = src[pos]; kind = b0 >> 4
            if kind == 0:                            # 8-bit length
                n = ((b0 & 0xF) << 4 | src[pos + 1] >> 4) + LZ_MID
                d = ((src[pos + 1] & 0xF) << 8 | src[pos + 2]) + 1; pos += 3
            elif kind == 1:                          # 16-bit length
                n = ((b0 & 0xF) << 12 | src[pos + 1] << 4 | src[pos + 2] >> 4) + LZ_LONG
                d = ((src[pos + 2] & 0xF) << 8 | src[pos + 3]) + 1; pos += 4
            else:                                    # 4-bit length
                n = kind + LZ_SHORT
                d = ((b0 & 0xF) << 8 | src[pos + 1]) + 1; pos += 2
            start = len(out) - d
            if start < 0: raise ValueError('a back-reference before the start')
            for k in range(n): out.append(out[start + k])
    return bytes(out)


def find_disc():
    for d in (os.environ.get('NSMBW_DISC_DIR', ''), os.path.join(ROOT, '..', 'extracted'), os.path.join(ROOT, '..', 'game', 'disc')):
        if d and os.path.exists(os.path.join(d, 'sys', 'main.dol')) and os.path.isdir(os.path.join(d, 'files', 'rels')):
            return os.path.normpath(d)
    return None


def ready():
    return all(os.path.exists(os.path.join(ROOT, 'orig', f)) for f in ['main.dol'] + [m + '.rel' for m in MODULES]) and \
        os.path.exists(os.path.join(ROOT, 'linked', 'manifest.json'))


def prepare(say=print):
    """1 = orig/ and linked/ are there (made now or before); 0 = no disc found (says what to do)"""
    if ready(): return 1
    disc = find_disc()
    if not disc:
        say('The game\'s code is needed to build: extract your copy of the game (USA, rev 2) with Dolphin -\n'
            '  right-click the game > Properties > Filesystem > right-click the disc > Extract Entire Disc... -\n'
            '  into "%s" (or set NSMBW_DISC_DIR to where it is), then build again.'
            % os.path.normpath(os.path.join(ROOT, '..', 'extracted')))
        return 0
    say('    the game\'s code from %s (one time)' % disc)
    os.makedirs(os.path.join(ROOT, 'orig'), exist_ok=True)
    with open(os.path.join(disc, 'sys', 'main.dol'), 'rb') as f: dol = f.read()
    with open(os.path.join(ROOT, 'orig', 'main.dol'), 'wb') as f: f.write(dol)
    for m in MODULES:
        src = os.path.join(disc, 'files', 'rels', m + '.rel.LZ')
        if not os.path.exists(src): say('missing %s' % src); return 0
        with open(src, 'rb') as f: rel = lz11_decompress(f.read())
        with open(os.path.join(ROOT, 'orig', m + '.rel'), 'wb') as f: f.write(rel)
    r = subprocess.run([sys.executable, os.path.join(HERE, 'link_rels.py')], cwd=ROOT, capture_output=True, text=True)
    if r.returncode: say('tools/link_rels.py failed:\n' + r.stdout[-1500:] + r.stderr[-1500:]); return 0
    return 1


if __name__ == '__main__':
    sys.exit(0 if prepare() else 1)
