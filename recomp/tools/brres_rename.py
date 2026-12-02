#!/usr/bin/env python3
"""Rename entries inside a .brres file (same-length names only) and rebuild its name
dictionaries, so the game finds them under the new names.

    python3 tools/brres_rename.py in.brres out.brres OLD=NEW [OLD=NEW ...]
    python3 tools/brres_rename.py --check file.brres     (rebuild every dictionary; must match)

A rule renames every entry whose name starts with OLD (CB_=KB_ turns CB_wait into KB_wait).
Used by tools/import_char_mods.py for Toadette: her model and animations become a Toad-rig
replacement (the names the game's Toad model asks for). Names live in the file's string pool,
referenced by offset from the dictionaries and the entries' own headers, so a same-length rename
changes the bytes in place; each dictionary (NW4R ResDic, a patricia tree on the name's bits)
is then rebuilt for its new names.
"""
import struct, sys


def bit(name, b):
    i = b >> 3
    return (name[i] >> (b & 7)) & 1 if i < len(name) else 0


def build_dict(names):
    """names (bytes) in entry order -> list of (ref, left, right) for the root + entries"""
    nodes = [[0xFFFF, 0, 0, b'']]
    for idx, nm in enumerate(names, 1):
        x, y = 0, nodes[0][1]
        while nodes[x][0] > nodes[y][0]:
            x, y = y, (nodes[y][2] if bit(nm, nodes[y][0]) else nodes[y][1])
        other = nodes[y][3]
        b = max(len(nm), len(other)) * 8 - 1
        while b >= 0 and bit(nm, b) == bit(other, b):
            b -= 1
        assert b >= 0, 'duplicate name %r' % nm
        x, y = 0, nodes[0][1]
        while nodes[x][0] > nodes[y][0] and nodes[y][0] > b:
            x, y = y, (nodes[y][2] if bit(nm, nodes[y][0]) else nodes[y][1])
        new = [b, y, idx, nm] if bit(nm, b) else [b, idx, y, nm]
        nodes.append(new)
        if x == 0:
            nodes[0][1] = idx
        elif bit(nm, nodes[x][0]):
            nodes[x][2] = idx
        else:
            nodes[x][1] = idx
    return [(n[0], n[1], n[2]) for n in nodes]


def groups(d):
    """every dictionary in the file: (offset, [(entry offset, name offset abs)])"""
    root = struct.unpack('>H', d[0xC:0xE])[0]
    assert d[root:root + 4] == b'root'
    out = []

    def walk(go, depth):
        n = struct.unpack('>I', d[go + 4:go + 8])[0]
        ents = []
        for i in range(1, n + 1):
            e = go + 8 + 16 * i
            no, do = struct.unpack('>ii', d[e + 8:e + 16])
            ents.append((e, go + no, go + do))
        out.append((go, ents))
        if depth == 0:
            for _, _, sub in ents:
                walk(sub, 1)
    walk(root + 8, 0)
    return out


def name_at(d, o):
    ln = struct.unpack('>I', d[o - 4:o])[0]
    return bytes(d[o:o + ln])


def rebuild(d):
    for go, ents in groups(d):
        names = [name_at(d, no) for _, no, _ in ents]
        for i, (ref, l, r) in enumerate(build_dict(names)):
            e = go + 8 + 16 * i
            d[e:e + 8] = struct.pack('>HHHH', ref, 0, l, r)


def rename(d, rules):
    done = []
    for go, ents in groups(d):
        for _, no, _ in ents:
            nm = name_at(d, no)
            for old, new in rules:
                if nm.startswith(old) and not any(no == x for x, _ in done):
                    d[no:no + len(old)] = new
                    done.append((no, nm))
    rebuild(d)
    return [(n, name_at(d, o)) for o, n in done]


def main():
    a = sys.argv[1:]
    if a and a[0] == '--check':
        d = bytearray(open(a[1], 'rb').read()); orig = bytes(d); rebuild(d)
        same = bytes(d) == orig
        print('dictionaries rebuilt %s' % ('identical' if same else 'DIFFERENT'))
        sys.exit(0 if same else 1)
    if len(a) < 3:
        print(__doc__); sys.exit(2)
    rules = []
    for r in a[2:]:
        old, new = r.split('=')
        assert len(old) == len(new), 'names must keep their length: ' + r
        rules.append((old.encode(), new.encode()))
    d = bytearray(open(a[0], 'rb').read())
    for old, new in rename(d, rules):
        print('  %s -> %s' % (old.decode(), new.decode()))
    open(a[1], 'wb').write(bytes(d))


if __name__ == '__main__':
    main()
