#!/usr/bin/env python3
"""hle_callers.py - after a function gets listed in runtime/hle_funcs.txt, natives that call it by its
recompiled symbol (PSMTXCopy_801C0500, fn_801C0610) no longer compile ("call to undeclared
function"): they have to go through its entry, hle_<name>. This rewrites those calls.

    python3 tools/hle_callers.py NAME...        names as in hle_funcs.txt; prints the calls per file
    python3 tools/hle_callers.py --check NAME...    only counts them

Comments and the GM_HLE_* / SDK_HLE definition lines stay as they are."""
import collections, glob, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

def symbols(names):
    """recompiled symbol -> its entry (fn_ names carry their address already)"""
    addr = {}
    with open(os.path.join(ROOT, 'config', 'symbols.txt'), errors='replace') as f:
        for l in f:
            m = re.match(r'(\S+)\s*=\s*\.?\w+:0x([0-9A-Fa-f]+);', l)
            if m and m[1] in names: addr[m[1]] = m[2].upper()
    missing = [n for n in names if n not in addr and not n.startswith('fn_')]
    if missing: sys.exit(f'not in config/symbols.txt: {missing}')
    return {n if n.startswith('fn_') else f'{n}_{addr[n]}': f'hle_{n}' for n in names}

def main():
    args = sys.argv[1:]; check = '--check' in args
    names = [a for a in args if not a.startswith('-')]
    if not names: sys.exit(__doc__)
    to = symbols(names)
    call = re.compile(r'(?<![\w"])(' + '|'.join(sorted(to, key=len, reverse=True)) + r')(?=\s*[(),;])')
    by_sym, by_file = collections.Counter(), collections.Counter()
    for path in sorted(glob.glob(os.path.join(ROOT, 'runtime', '*.[ch]'))):
        with open(path, newline='') as f: src = f.read()
        out = []
        for line in src.split('\n'):
            if not line.strip().startswith(('/*', '*', '//')) and 'GM_HLE' not in line and 'SDK_HLE' not in line:
                def entry(m): by_sym[m[1]] += 1; by_file[os.path.basename(path)] += 1; return to[m[1]]
                line = call.sub(entry, line)
            out.append(line)
        if not check and (new := '\n'.join(out)) != src:
            with open(path, 'w', newline='') as f: f.write(new)
    print(f'{sum(by_sym.values())} calls in {len(by_file)} files:', dict(by_sym))
    for f, n in by_file.items(): print(f'  {f}: {n}')

if __name__ == '__main__': main()
