#!/usr/bin/env python3
"""pdb_syms.py <exe> <pdb> <out.syms>: the function names of a PDB as a plain sorted list.

Writes a header ("# nsmbw.syms" and the exe's TimeDateStamp, entry point and SizeOfImage), then
one line per function, "RVA name" (RVA in hex, sorted), for the Windows sampling profiler
(rt_plat_win.c): it reads game/nsmbw.syms when it writes nsmbw_profile.txt, so runtime functions
appear by name without the exe's PDB. build.py runs this after linking (the PDB comes from
linking with -g; the runtime is compiled with -gline-tables-only so static functions are in it).

Reads: the MSF container (superblock, stream directory), the DBI stream's module list (each
module's symbol stream: S_GPROC32 / S_LPROC32 and their _ID forms) and its global symbol record
stream (S_PUB32: externals without debug info, e.g. the recompiled game functions). Section
numbers are turned into RVAs with the exe's own section table."""
import struct, sys

S_PUB32, S_GPROC32, S_LPROC32, S_GPROC32_ID, S_LPROC32_ID = 0x110E, 0x1110, 0x110F, 0x1147, 0x1146
PROCS = (S_GPROC32, S_LPROC32, S_GPROC32_ID, S_LPROC32_ID)


def msf_streams(data):
    if not data.startswith(b'Microsoft C/C++ MSF 7.00\r\n\x1aDS\0\0\0'):
        raise SystemExit('not an MSF 7.00 PDB')
    bs, _fpm, nblocks, dir_bytes, _unk, dir_map = struct.unpack_from('<6I', data, 32)
    nmap = (dir_bytes + bs - 1) // bs
    dir_blocks = struct.unpack_from('<%dI' % nmap, data, dir_map * bs)   # (the block map: the directory's blocks)
    d = b''.join(data[b * bs:(b + 1) * bs] for b in dir_blocks)[:dir_bytes]
    n = struct.unpack_from('<I', d)[0]
    sizes = struct.unpack_from('<%dI' % n, d, 4)
    off = 4 + 4 * n
    streams = []
    for s in sizes:
        if s == 0xFFFFFFFF: streams.append(b''); continue
        k = (s + bs - 1) // bs
        blocks = struct.unpack_from('<%dI' % k, d, off); off += 4 * k
        streams.append(b''.join(data[b * bs:(b + 1) * bs] for b in blocks)[:s])
    return streams


def cstr(b, o):
    e = b.index(b'\0', o)
    return b[o:e].decode('utf-8', 'replace')


def records(b, start=0):
    o = start
    while o + 4 <= len(b):
        ln, kind = struct.unpack_from('<HH', b, o)
        if ln < 2: break
        yield kind, o + 4, b[o + 4:o + 2 + ln]
        o += 2 + ln


def exe_sections(path):
    """the sections' RVAs, and the exe's identity: TimeDateStamp, entry point, SizeOfImage
    (the profiler compares them with its own headers before it trusts the names)"""
    d = open(path, 'rb').read(4096)
    pe = struct.unpack_from('<I', d, 0x3C)[0]
    nsec = struct.unpack_from('<H', d, pe + 6)[0]
    stamp = struct.unpack_from('<I', d, pe + 8)[0]
    opt = struct.unpack_from('<H', d, pe + 20)[0]
    entry = struct.unpack_from('<I', d, pe + 24 + 16)[0]
    size = struct.unpack_from('<I', d, pe + 24 + 56)[0]
    return [struct.unpack_from('<I', d, pe + 24 + opt + 40 * i + 12)[0] for i in range(nsec)], (stamp, entry, size)


def main():
    exe, pdb, out = sys.argv[1:4]
    secs, ident = exe_sections(exe)
    st = msf_streams(open(pdb, 'rb').read())
    dbi = st[3]
    # DBI header (64 bytes): ... sym record stream at +20 (u16), module info size at +24
    sym_rec = struct.unpack_from('<H', dbi, 20)[0]
    modi_size = struct.unpack_from('<i', dbi, 24)[0]
    names = {}

    def add(seg, off, name):
        if 1 <= seg <= len(secs) and name:
            rva = secs[seg - 1] + off
            names.setdefault(rva, name)

    o, end = 64, 64 + modi_size
    while o < end:
        stream, sym_bytes = struct.unpack_from('<hI', dbi, o + 34)
        o += 64
        o = dbi.index(b'\0', o) + 1                 # module name
        o = dbi.index(b'\0', o) + 1                 # object file name
        o = (o + 3) & ~3
        if stream < 0 or stream >= len(st): continue
        ms = st[stream][:sym_bytes]
        for kind, _, r in records(ms, 4):          # (4: the CV signature)
            if kind in PROCS and len(r) >= 35:
                off, seg = struct.unpack_from('<IH', r, 28)
                add(seg, off, cstr(r, 35))
    if 0 <= sym_rec < len(st):
        for kind, _, r in records(st[sym_rec]):
            if kind == S_PUB32 and len(r) >= 11:
                flags, off, seg = struct.unpack_from('<IIH', r, 0)
                add(seg, off, cstr(r, 10))   # (modules first: a public name never replaces a procedure's)
    with open(out, 'w', newline='\n') as f:
        f.write('# nsmbw.syms %08X %08X %08X\n' % ident)      # (TimeDateStamp, entry point, SizeOfImage)
        for rva in sorted(names):
            f.write('%X %s\n' % (rva, names[rva]))
    print('%s: %d names' % (out, len(names)))


if __name__ == '__main__':
    main()
