#!/usr/bin/env python3
"""The Linux sampler's nsmbw_profile.txt (NSMBW_PROFILE=1) by function and thread, named with nm.

    python3 tools/profile_report.py <binary> <nsmbw_profile.txt> [functions per thread, default 40] [--per-frame]

Linux samples are 1 ms of CPU time each, so idle time isn't in them: --per-frame gives microseconds
of CPU time per game frame, the number to compare two builds by. (On Windows nsmbw_profile.txt
already names everything.)"""
import bisect, collections, re, subprocess, sys

args = [a for a in sys.argv[1:] if not a.startswith('--')]
binary, path = args[0], args[1]
top = int(args[2]) if len(args) > 2 else 40
syms = []
for l in subprocess.run(['nm', '-n', binary], capture_output=True, text=True).stdout.splitlines():
    p = l.split()
    if len(p) == 3 and p[1] in 'tTwW': syms.append((int(p[0], 16), p[2]))
addrs = [a for a, _ in syms]
count, total, frames = collections.defaultdict(collections.Counter), collections.Counter(), 0
for l in open(path):
    if l[0] == '#':
        m = re.search(r'frames (\d+)', l)
        if m: frames = int(m.group(1))
        continue
    p = l.split(); n, pc, t = int(p[0]), int(p[1], 16), int(p[3])
    i = bisect.bisect_right(addrs, pc) - 1
    name = syms[i][1] if i >= 0 and pc < addrs[-1] + 0x10000 else '(a library or the kernel)'
    if len(p) > 4: name = '(%s)' % p[4]                   # (a library's: named by the sampler)
    count[t][name] += n; total[t] += n
for t in sorted(count):
    us = 1000 * total[t] / frames if frames else 0
    print('== %s thread%s: %d samples, %.0f us of CPU time a frame (%d frames)' % (('game', 'render', 'other')[t], 's' if t == 2 else '', total[t], us, frames))
    for name, n in count[t].most_common(top):
        print('%6.2f%%%s  %s' % (100 * n / total[t], '  %7.1f us' % (1000 * n / frames) if '--per-frame' in sys.argv and frames else '', name))
