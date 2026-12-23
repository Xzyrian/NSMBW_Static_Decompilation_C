#!/usr/bin/env python3
"""Add the TEV configurations of game folders' shaderkeys.bin (what was drawn there and wasn't in the
shipped list) to shaderkeys_base.bin, whose programs are compiled in the background at start-up.

    python tools/merge_shaderkeys.py [--first <one>] <folder with shaderkeys.bin, or the file> ...

--first: its configurations go to the front of the list, in its order - they are compiled in that
order, so what a new player sees first should be first: the file of a run from the title screen
through the opening movie and the map to 1-1, played without a shaderkeys_base.bin."""
import os, struct, sys
BASE = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'shaderkeys_base.bin')


def read(path):
    with open(path, 'rb') as f: d = f.read()
    if d[:8] != b'NSKEYS01': sys.exit('%s: not a list of shader keys' % path)
    size, = struct.unpack_from('<I', d, 8)                       # (of a tevkey: rt_gxgl.inc)
    return d[:12], [d[i:i + size] for i in range(12, len(d) - size + 1, size)]


def main():
    if len(sys.argv) < 2: sys.exit(__doc__)
    head, keys = read(BASE); have, n = set(keys), len(keys); args = sys.argv[1:]; first = []
    if args[0] == '--first':
        h, first = read(args[1]); args = args[1:]
        if h != head: sys.exit('%s: another version\'s' % args[0])
    for p in args:
        p = os.path.join(p, 'shaderkeys.bin') if os.path.isdir(p) else p; h, more = read(p)
        if h != head: print('%s: another version\'s, left out' % p); continue
        new = [k for k in dict.fromkeys(more) if k not in have]; have.update(new); keys += new
        print('%s: %d, %d of them new' % (p, len(more), len(new)))
    keys = list(dict.fromkeys(first + keys))
    with open(BASE, 'wb') as f: f.write(head + b''.join(keys))
    print('%d configurations (were %d)' % (len(keys), n))


if __name__ == '__main__': main()
