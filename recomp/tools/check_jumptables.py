#!/usr/bin/env python3
"""check_jumptables.py - find structured jump tables in the natives whose last case runs into `default:`.

A PowerPC jump table (bctr through a table of case addresses) is written in the natives as

    switch (ctx->ctr) {
    case 0x...u: { ...; break; }
    ...
    default: ppc_call_indirect(ctx, base, ctx->ctr); return;     /* (outside the table) */
    }

In the original the last case usually needs no branch: it runs on into the code after the table.
A case body that ends without break / return therefore falls into `default:`, which treats the
case's own address as a function to call ("*** FATAL: call to ... which is not a known function
start"), or calls whatever CTR holds again. HANDOFF_fix-jumptable-fallthrough.md: seven of these,
one of them the power-up panel game's Bowser Jr. tile.

Usage: python3 tools/check_jumptables.py [files...]   (default: runtime/gm_*.c). Exit 1 if any.
"""
import glob, re, sys

DEFAULT = re.compile(r'\s*default:\s*ppc_call_indirect\(ctx, base, ctx->ctr\);\s*return;')
ENDS = re.compile(r'(break;|return;|goto \w+;)(\s*/\*.*\*/)?\s*$')


def check(path):
    lines = open(path, encoding='utf-8').read().split('\n')
    bad = []
    for i, line in enumerate(lines):
        if not DEFAULT.match(line):
            continue
        j = i - 1
        while j >= 0 and not lines[j].strip():
            j -= 1
        if lines[j].strip() != '}':                 # `default:` right after a case label: fine
            continue
        k = j - 1
        while k >= 0 and not lines[k].strip():
            k -= 1
        last = lines[k].strip()
        if not ENDS.search(last):
            bad.append((i + 1, last))
    return bad


def main(argv):
    files = argv[1:] or sorted(glob.glob('runtime/gm_*.c'))
    n = 0
    for f in files:
        for line, last in check(f):
            print('%s:%d: the case before default: ends with "%s" - add break;' % (f, line, last))
            n += 1
    print('%d jump-table case(s) running into default:' % n)
    return 1 if n else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv))
