#!/usr/bin/env python3
"""Check the natives against the late-frame mistake: a PowerPC function that makes its stack frame
after a few instructions (loads that leave r1 alone, then stwu r1, -n(r1)) gets no frame size in
runtime/gm_prologue.c (tools/gm_prologues.py stops at code before the frame), so a native that
starts with GM_FN(addr) / I2_FN(addr) for it makes no frame - its locals at sp + 8 .. then land in
the caller's frame. Such natives must start with GM_FRAME(n) instead (fix/stage6-regressions:
fn_2_60090's native overwrote OBJ_ROY's timer limit and Roy's castle kept shaking).
Run from recomp/ after tools/gen.sh: lists every offender (none: exit 0)."""
import re, glob, sys
stwu = re.compile(r'\{ uint32_t ea_ = ctx->r\[1\] \+ -(\d+); st32\(base, ea_, ctx->r\[1\]\); ctx->r\[1\] = ea_; \}')
fn_re = re.compile(r'/\* (\S+) @ ([0-9A-F]+) size 0x[0-9a-f]+ \*/\nvoid [^\n]*\{\n(.*?)\n}\n', re.S)
late = {}
for f in glob.glob('out/recomp_*.c'):
    for m in fn_re.finditer(open(f).read()):
        s = stwu.search(m.group(3))
        if not s: continue
        first = [l.strip() for l in m.group(3).split('\n') if l.strip() and not l.strip().startswith('PPC_ENTER')][0]
        if not stwu.search(first): late[int(m.group(2), 16)] = (m.group(1), int(s.group(1)))
size = {}
for l in open('runtime/gm_prologue.c'):
    m = re.match(r'\s*\{ 0x([0-9A-F]{8})u, (\d+),', l)
    if m: size[int(m.group(1), 16)] = int(m.group(2))
bad = 0
for src in sorted(glob.glob('runtime/gm_*.c')):
    txt = open(src).read()
    for m in re.finditer(r'^\s*(I2_FN|GM_FN)\(0x([0-9A-Fa-f]{8})u?\)', txt, re.M):
        a = int(m.group(2), 16)
        if a in late and size.get(a, 0) == 0:
            bad += 1
            print('%s:%d: %s(0x%08X) %s makes its %d-byte frame after other code: use GM_FRAME(%d)'
                  % (src, txt[:m.start()].count('\n') + 1, m.group(1), a, late[a][0], late[a][1], late[a][1]))
sys.exit(1 if bad else 0)
