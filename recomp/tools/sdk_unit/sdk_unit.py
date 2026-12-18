#!/usr/bin/env python3
"""sdk_unit.py - tests the register-exact natives of the SDK / C library functions (runtime/rt_sdk_*.c)
against the recompiled originals, outside the game, in under a minute:

    sh tools/gen.sh                         (out/ is needed, and orig/main.dol)
    python3 tools/sdk_unit/sdk_unit.py      [--cc clang] [--march x86-64-v3] [--keep]

It takes each listed function's original (orig_<name>) out of out/recomp_*.c, builds it with the
natives into a small program (sdk_unit.c) and calls both with the same random registers and
memory, special values, overlapping arguments and poll counter: all registers, all memory, and
the polls (how many, at which counts) must be the same. A NaN only has to be a NaN: which of two
NaNs an x86 addition passes on is the compiler's choice, in the original too. Then it prints what
a call costs, before and after (both include ~15 ns for setting up the registers).
The reverb has a test of its own: it replaces a part of hle_fn_801A3880 (gm_ax.c), which is
compared with itself under RT_SDK_ORIG."""
import argparse, glob, os, re, struct, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(os.path.dirname(HERE))
NOT_HERE = {'fn_801A2B10'}                      # (only prefetches; calls others)

def dol_word(dol, addr):
    for i in range(18):
        off, start, size = (struct.unpack_from('>I', dol, b + 4 * i)[0] for b in (0x00, 0x48, 0x90))
        if start <= addr < start + size: return struct.unpack_from('>I', dol, off + addr - start)[0]
    sys.exit(f'{addr:08X} is not in main.dol')

def main():
    ap = argparse.ArgumentParser(); ap.add_argument('--cc', default='clang'); ap.add_argument('--march', default='x86-64'); ap.add_argument('--keep', action='store_true')
    a = ap.parse_args()
    listed = open(f'{ROOT}/runtime/hle_funcs.txt').read().split('(feature/sdk-hot')[1].split('\n')[1:]
    names = [n for n in listed if re.fullmatch(r'\w+', n) and n not in NOT_HERE]
    code = ''.join(open(f).read() for f in sorted(glob.glob(f'{ROOT}/out/recomp_*.c')))
    bodies = []
    for n in names:
        i = code.index(f'\nvoid orig_{n}(ppc_context') + 1
        bodies.append(code[i:code.index('\n}\n', i) + 3])
    # the constants they load from small data (r2, set in __init_registers; r13 + n: zero-initialised or run-time data, see sdk_unit.c)
    dol = open(f'{ROOT}/orig/main.dol', 'rb').read(); R2 = 0x80433080
    offs = sorted({o + k for o in map(int, re.findall(r'r\[2\] \+ (-?\d+)', ''.join(bodies))) for k in (0, 4)})
    with tempfile.TemporaryDirectory() as tmp:
        if a.keep: tmp = tempfile.mkdtemp(); print(tmp)
        open(f'{tmp}/orig.c', 'w').write('#include "rt_sdk.h"\n' + '\n'.join(bodies))
        open(f'{tmp}/consts.h', 'w').write('static const struct { int32_t off; uint32_t v; } consts[] = {%s};\n' % ', '.join(f'{{{o}, {dol_word(dol, R2 + o):#x}u}}' for o in offs))
        src = [f'{HERE}/sdk_unit.c', f'{tmp}/orig.c'] + [f'{ROOT}/runtime/{f}.c' for f in ('rt_sdk_lib', 'rt_sdk_mtx', 'rt_sdk_axfx', 'gm_ax')]
        cmd = a.cc.split() + ['-O2', '-std=gnu11', '-w', '-ffp-contract=off', f'-march={a.march}', f'-I{ROOT}/runtime', f'-I{ROOT}/out', f'-I{tmp}', *src,
                              '-ffunction-sections', '-Wl,--gc-sections', '-lm', '-o', f'{tmp}/sdk_unit']
        r = subprocess.run(cmd, capture_output=True, text=True)
        if r.returncode: sys.exit(r.stderr[-4000:])
        sys.exit(subprocess.run([f'{tmp}/sdk_unit']).returncode)

if __name__ == '__main__': main()
