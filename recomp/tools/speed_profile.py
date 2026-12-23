#!/usr/bin/env python3
"""Make profile/runtime.profdata: how often each part of the runtime's code ran while the game was
played, for the compiler (build.py: -fprofile-instr-use). It then keeps what runs often together and
moves what never runs out of the way. No effect on what the code does.

    python tools/speed_profile.py run1.raw run2.raw ...

A function that changed since the recording is compiled as without a profile, so an old one does no
harm; it just helps less. To record a new one (Linux, with clang's llvm-profdata, 18 or later):
 1. compile the runtime with build.py's FLAGS plus -fprofile-instr-generate, and
    tools/speed_profile_rt.c without it; link all of it with rt_plat_linux in place of rt_plat_win
 2. play with PROFILE_OUT=<file>.raw set, a file each run, and end the game normally: menus, the
    world map, levels, a boss (the first one: 42,000 frames, RT_DETERMINISTIC=1 RT_GL_NODRAW=1)
 3. run this with those files"""
import hashlib, os, re, struct, subprocess, sys, tempfile, zlib
OUT = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'profile', 'runtime.profdata')
CAP = 20000000      # a function's counts are scaled so that none passes this: else a few loops are "hot" and all the rest counts as rare
MIN = 100           # functions that ran less than this: left out (compiled as before)
TESTS = re.compile(r'(rt_det\.c:.*|(.*:)?(det_\w+|XXH3_\w+|gl_read_efb|write_tex_texel|gx_render_efb_copy_impl|gl_dump_frame))$')   # busy only in the test runs


def leb(b, i):
    v = s = 0
    while True:
        c = b[i]; i += 1; v |= (c & 127) << s; s += 7
        if c < 128: return v, i


def read_raw(path, total, names):
    d = open(path, 'rb').read(); da, dl, ca, cl, _, nl = struct.unpack_from('<6Q', d)
    data, cnts, nm = d[48:48 + dl], d[48 + dl:48 + dl + cl], d[48 + dl + cl:48 + dl + cl + nl]
    i = 0
    while i < len(nm):
        if not nm[i]: i += 1; continue                          # (padding between two files' names)
        plain, i = leb(nm, i); packed, i = leb(nm, i)
        s = zlib.decompress(nm[i:i + packed]) if packed else nm[i:i + plain]; i += packed or plain
        for n in s.split(b'\x01'): names[int.from_bytes(hashlib.md5(n).digest()[:8], 'little')] = n.decode()
    for k in range(0, dl, 64):                                  # (one function: its name's md5, its shape, where its counts are, how many)
        ref, shape, rel = struct.unpack_from('<3Q', data, k); n, = struct.unpack_from('<I', data, k + 48)
        v = struct.unpack_from('<%dQ' % n, cnts, (da + k + rel - ca) & (2**64 - 1)); old = total.get((ref, shape))
        total[ref, shape] = tuple(a + b for a, b in zip(old, v)) if old else v


def main():
    if len(sys.argv) < 2: sys.exit(__doc__)
    total, names = {}, {}
    for p in sys.argv[1:]: read_raw(p, total, names)
    kept, text = 0, [':fe']
    for (ref, shape), v in sorted(total.items()):
        m = max(v)
        if not m or TESTS.match(names[ref]): continue
        if m > CAP: v = [max(1, x * CAP // m) if x else 0 for x in v]
        if max(v) < MIN: continue
        kept += 1; text += [names[ref], str(shape), str(len(v))] + [str(x) for x in v] + ['']
    os.makedirs(os.path.dirname(OUT), exist_ok=True)
    with tempfile.TemporaryDirectory() as tmp:
        t = os.path.join(tmp, 'all.proftext')
        with open(t, 'w') as f: f.write('\n'.join(text) + '\n')
        subprocess.run(['llvm-profdata', 'merge', t, '-o', OUT], check=True)
    print('%s: %d of %d functions, %d KB' % (os.path.relpath(OUT), kept, len(total), os.path.getsize(OUT) // 1024))


if __name__ == '__main__': main()
