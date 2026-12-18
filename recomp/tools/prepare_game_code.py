#!/usr/bin/env python3
"""Make orig/ and linked/ (the game's code, never in git) from your copy of the game.

Put your New Super Mario Bros. Wii disc image (USA, rev 2: .iso, .rvz, .wbfs, .wia, .gcz or
.ciso) in INSERT_ROM_HERE/ at the top of the repository. The first build extracts its game
partition into extracted/ (beside INSERT_ROM_HERE/, never in git) with DolphinTool - the
command-line tool that comes with the Dolphin emulator (DolphinTool.exe next to Dolphin.exe) -
then makes:
  orig/main.dol                 the disc's sys/main.dol
  orig/<module>.rel             the disc's files/rels/<module>.rel.LZ, decompressed (LZ77, type 0x11)
  linked/                       the modules linked at their in-game addresses (tools/link_rels.py)
and checks them against the known USA rev 2 files. An already extracted disc (a folder with sys/
and files/) in INSERT_ROM_HERE/, in extracted/, or in NSMBW_DISC_DIR works too. DolphinTool is
found on PATH, in DOLPHIN_TOOL (its full path), or in the usual places Dolphin is installed.
Run by build.py (and tools/gen.sh) before generating; does nothing when orig/ and linked/ are there.
"""
import hashlib, os, shutil, subprocess, sys

HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
TOP = os.path.dirname(ROOT)                                    # (the repository's top folder)
ROM_DIR = os.path.join(TOP, 'INSERT_ROM_HERE')
EXTRACTED = os.path.join(TOP, 'extracted')
IMAGE_EXTS = ('.iso', '.rvz', '.wbfs', '.wia', '.gcz', '.ciso')
MODULES = ['d_profileNP', 'd_basesNP', 'd_enemiesNP', 'd_en_bossNP']
# the USA rev 2 game's code (SHA-1): what every native was written and checked against
KNOWN_SHA1 = {'main.dol': '26c5fae84e9a43cf39f101265bf03589e85e3bec',
              'd_profileNP.rel': 'f4c244673ac32496b252dc672657ffdaec3426c8',
              'd_basesNP.rel': 'afefa38b687600cc0b622d9370c286112198b8c4',
              'd_enemiesNP.rel': 'e7a9e1222bd0bcaa653cbbd46e67a3f9e57dcde8',
              'd_en_bossNP.rel': '216e64f3deaddae473fb457985bb75c5887af8d9'}
LZ11 = 0x11                                          # (the compression type byte the modules use)
LZ_SHORT, LZ_MID, LZ_LONG = 0x1, 0x11, 0x111         # (the length bias of the three match forms)
TOOL_NAMES = ('DolphinTool.exe', 'DolphinTool', 'dolphin-tool')
SEARCH_DEPTH = 3                                     # (folders below Desktop / Downloads / ... looked into for Dolphin)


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


def is_disc(d):
    return bool(d) and os.path.exists(os.path.join(d, 'sys', 'main.dol')) and os.path.isdir(os.path.join(d, 'files', 'rels'))


def disc_in(folder):
    """an extracted disc in this folder, or one level below it (DolphinTool may put the partition in DATA/)"""
    if is_disc(folder): return folder
    if os.path.isdir(folder):
        for n in sorted(os.listdir(folder)):
            if is_disc(os.path.join(folder, n)): return os.path.join(folder, n)
    return None


def find_disc():
    for d in (os.environ.get('NSMBW_DISC_DIR', ''), EXTRACTED, ROM_DIR, os.path.join(ROOT, '..', 'game', 'disc')):
        found = d and disc_in(d)
        if found: return os.path.normpath(found)
    return None


def find_image():
    if not os.path.isdir(ROM_DIR): return None
    imgs = sorted(f for f in os.listdir(ROM_DIR) if f.lower().endswith(IMAGE_EXTS))
    return os.path.join(ROM_DIR, imgs[0]) if imgs else None


def find_dolphin_tool():
    env = os.environ.get('DOLPHIN_TOOL', '')
    if env and os.path.isfile(env): return env
    for n in TOOL_NAMES:
        p = shutil.which(n)
        if p: return p
    places = []
    for v in ('ProgramFiles', 'ProgramFiles(x86)', 'LOCALAPPDATA', 'APPDATA'):
        base = os.environ.get(v)
        if base: places += [os.path.join(base, 'Dolphin'), os.path.join(base, 'Dolphin-x64'), os.path.join(base, 'Programs')]
    home = os.path.expanduser('~')
    places += [os.path.join(home, n) for n in ('Desktop', 'Downloads', 'Documents', os.path.join('scoop', 'apps', 'dolphin', 'current'))]
    places += ['/usr/bin', '/usr/local/bin', '/Applications/Dolphin.app/Contents/MacOS']
    for base in places:
        if not os.path.isdir(base): continue
        top = base.rstrip(os.sep).count(os.sep)
        for dp, dirs, files in os.walk(base):
            if dp.count(os.sep) - top >= SEARCH_DEPTH: dirs[:] = []
            for n in TOOL_NAMES:
                if n in files: return os.path.join(dp, n)
    return None


def extract_image(image, say):
    tool = find_dolphin_tool()
    if not tool:
        say('Found %s, but DolphinTool (it comes with the Dolphin emulator: DolphinTool.exe next to\n'
            '  Dolphin.exe) is needed to extract it. Install Dolphin (https://dolphin-emu.org), or set\n'
            '  DOLPHIN_TOOL to DolphinTool.exe\'s full path, then build again.' % os.path.basename(image))
        return None
    say('    extracting %s with %s (one time, a few minutes)...' % (os.path.basename(image), tool))
    os.makedirs(EXTRACTED, exist_ok=True)
    r = subprocess.run([tool, 'extract', '-i', image, '-o', EXTRACTED, '-p', 'DATA', '-q'], capture_output=True, text=True)
    if r.returncode and not disc_in(EXTRACTED):              # (an older DolphinTool: no -q)
        r = subprocess.run([tool, 'extract', '-i', image, '-o', EXTRACTED, '-p', 'DATA'], capture_output=True, text=True)
    found = disc_in(EXTRACTED)
    if not found:
        say('DolphinTool could not extract %s:\n%s%s' % (os.path.basename(image), r.stdout[-1500:], r.stderr[-1500:]))
    return found


def sha1(p):
    h = hashlib.sha1()
    with open(p, 'rb') as f: h.update(f.read())
    return h.hexdigest()


def ready():
    return all(os.path.exists(os.path.join(ROOT, 'orig', f)) for f in KNOWN_SHA1) and \
        os.path.exists(os.path.join(ROOT, 'linked', 'manifest.json'))


def prepare(say=print):
    """1 = orig/ and linked/ are there (made now or before); 0 = not possible yet (says what to do)"""
    if ready(): return 1
    disc = find_disc()
    if not disc:
        image = find_image()
        if image: disc = extract_image(image, say)
        else:
            os.makedirs(ROM_DIR, exist_ok=True)
            say('The game is needed to build: put your New Super Mario Bros. Wii disc image (USA, rev 2:\n'
                '  .iso, .rvz, .wbfs ...) in %s, then build again.' % ROM_DIR)
        if not disc: return 0
    say('    the game\'s code from %s (one time)' % disc)
    os.makedirs(os.path.join(ROOT, 'orig'), exist_ok=True)
    shutil.copyfile(os.path.join(disc, 'sys', 'main.dol'), os.path.join(ROOT, 'orig', 'main.dol'))
    for m in MODULES:
        src = os.path.join(disc, 'files', 'rels', m + '.rel.LZ')
        if not os.path.exists(src): say('missing %s' % src); return 0
        with open(src, 'rb') as f: rel = lz11_decompress(f.read())
        with open(os.path.join(ROOT, 'orig', m + '.rel'), 'wb') as f: f.write(rel)
    bad = [f for f, h in KNOWN_SHA1.items() if sha1(os.path.join(ROOT, 'orig', f)) != h]
    if bad:
        for f in bad: os.remove(os.path.join(ROOT, 'orig', f))
        say('This is not the USA rev 2 game (%s differ). The port is built for New Super Mario Bros. Wii,\n'
            '  USA, revision 2 (game ID SMNE01, rev 2): put that disc image in %s.' % (', '.join(bad), ROM_DIR))
        return 0
    r = subprocess.run([sys.executable, os.path.join(HERE, 'link_rels.py')], cwd=ROOT, capture_output=True, text=True)
    if r.returncode: say('tools/link_rels.py failed:\n' + r.stdout[-1500:] + r.stderr[-1500:]); return 0
    return 1


if __name__ == '__main__':
    sys.exit(0 if prepare() else 1)
