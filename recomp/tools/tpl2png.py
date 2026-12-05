#!/usr/bin/env python3
"""tpl2png.py - decode GameCube/Wii .tpl textures to PNG.

  python3 tpl2png.py out_dir file1.tpl [file2.tpl ...]

Every image in a TPL is written; a TPL with one image becomes <name>.png,
extra images become <name>_1.png, <name>_2.png ...  Mipmaps are skipped
(level 0 only). Palette formats (CI4/CI8/CI14x2) use the TPL's own palette.
Uses the GX decoders from brres2glb.py (same folder).
"""
import os, struct, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from brres2glb import decode_tex, decode_palette, FMT_NAME  # noqa: E402


def read_tpl(d):
    magic, n, table = struct.unpack('>III', d[:12])
    if magic != 0x0020AF30:
        raise ValueError('not a TPL (magic %#x)' % magic)
    out = []
    for i in range(n):
        ih, ph = struct.unpack('>II', d[table + i * 8:table + i * 8 + 8])
        h, w, fmt, data = struct.unpack('>HHII', d[ih:ih + 12])
        pal = None
        if ph:
            pn, _unp, pfmt, pdata = struct.unpack('>HBxII', d[ph:ph + 12])
            pal = decode_palette(d, pdata, pfmt, pn)
        out.append((decode_tex(d, data, w, h, fmt, pal), w, h, FMT_NAME.get(fmt, str(fmt))))
    return out


if __name__ == '__main__':
    out_dir = sys.argv[1]
    os.makedirs(out_dir, exist_ok=True)
    for path in sys.argv[2:]:
        base = os.path.splitext(os.path.basename(path))[0]
        for i, (img, w, h, fmt) in enumerate(read_tpl(open(path, 'rb').read())):
            name = base + ('' if i == 0 else '_%d' % i) + '.png'
            img.save(os.path.join(out_dir, name))
            print('%-34s %4dx%-4d %s' % (name, w, h, fmt))
