#!/usr/bin/env python3
"""Sum up nsmbw_perf.csv (settings.ini perf_log = 1, or RT_PERF=1: rt_perf.c).

    python3 tools/frame_perf.py <nsmbw_perf.csv> [more.csv ...] [--from FRAME] [--to FRAME] [--scene N] [--worst N]

For each file: the frame times (percentiles, a histogram, how many were slow), what the game thread,
the render thread and the GPU spent a frame on, and the worst frames. Several files: side by side,
e.g. before and after. nsmbw_perf_slow.txt has what happened in each slow frame."""
import argparse, csv, os

ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
ap.add_argument('csv', nargs='+'); ap.add_argument('--from', dest='lo', type=int, default=300)   # (300: past the boot)
ap.add_argument('--to', dest='hi', type=int, default=10 ** 9); ap.add_argument('--scene', type=int); ap.add_argument('--worst', type=int, default=8)
a = ap.parse_args()
FIELD = 1001 / 60.0                                    # ms: one NTSC video field
EDGES = [8, 15, 16, 16.5, 17, 17.5, 18.5, 20, 25, 30, 35, 50, 100]
data = []
for p in a.csv:
    rows = [{k: float(v) for k, v in r.items()} for r in csv.DictReader(open(p)) if r.get('draws') not in (None, '')]
    rows = [r for r in rows if a.lo <= r['frame'] <= a.hi and (a.scene is None or r['scene'] == a.scene)]
    if not rows: raise SystemExit('%s: no frames in that range' % p)
    data.append(rows)
def pct(rows, k, q): v = sorted(r[k] for r in rows); return v[min(len(v) - 1, int(q * len(v)))]
def mean(rows, k): return sum(r[k] for r in rows) / len(rows)
def line(name, cells, unit=''): print('  %-46s' % name + ''.join('%14s' % c for c in cells) + ('  ' + unit if unit else ''))
print('%-48s' % '' + ''.join('%14s' % os.path.basename(os.path.dirname(os.path.abspath(p)))[-13:] for p in a.csv))
line('frames', [len(d) for d in data])
for who, k in (('game thread, frame to frame', 'g_ms'), ('shown, frame to frame', 'r_ms')):
    print(who)
    line('average', ['%.3f' % mean(d, k) for d in data], 'ms')
    for q in (0.01, 0.5, 0.95, 0.99, 0.999): line('%g %% of the frames are under' % (100 * q), ['%.2f' % pct(d, k, q) for d in data], 'ms')
    line('worst', ['%.1f' % max(r[k] for r in d) for d in data], 'ms')
    line('off an even 16.68 ms by (average)', ['%.3f' % (sum(abs(r[k] - FIELD) for r in d) / len(d)) for d in data], 'ms')
    line('over 20 ms', ['%d (%.2f%%)' % (n, 100 * n / len(d)) for d in data for n in [sum(r[k] > 20 for r in d)]])
    lo = 0
    for e in EDGES + [1e9]:
        n = [sum(lo <= r[k] < e for r in d) for d in data]
        if any(n): line('    %5g - %s ms' % (lo, '%g' % e if e < 1e9 else '...'), n)
        lo = e
WAITS = ('idle', 'spin', 'wait')
for who, pre, keys in (('the game thread, per frame', 'g_', ['busy', 'cpu', 'idle', 'spin', 'wait', 'audio', 'remotes', 'pump', 'file', 'log', 'drawdone']),
                       ('the render thread, per frame', 'r_', ['busy', 'cpu', 'idle', 'sync', 'copy', 'present', 'shader', 'texture'])):
    print(who)
    for k in keys: line({'busy': 'busy (awake and not waiting)', 'cpu': 'on the CPU', 'idle': 'asleep', 'spin': 'spinning up to the retrace', 'wait': 'waiting for the other thread', 'drawdone': '(asleep) from GXDrawDone to its answer'}.get(k, '  ' + k),
                        ['%.3f' % mean(d, pre + k) for d in data], 'ms')
    line('busy: 99 % under', ['%.2f' % pct(d, pre + 'busy', 0.99) for d in data], 'ms')
print('per frame')
line('GPU', ['%.3f' % mean(d, 'gpu') for d in data], 'ms'); line('GPU: 99 % under', ['%.2f' % pct(d, 'gpu', 0.99) for d in data], 'ms')
line('video retrace raised late by', ['%.3f' % mean(d, 'retrace_late') for d in data], 'ms')
line('                  99 % under', ['%.3f' % pct(d, 'retrace_late', 0.99) for d in data], 'ms')
for k, n in (('polls', 'poll points'), ('hw', 'of them with something due'), ('remotes', 'looks at the remotes'), ('sleeps', 'sleeps'), ('puts', 'FIFO batches handed over'), ('wakes', 'render thread woken'), ('draws', 'draws')):
    line(n, ['%.1f' % mean(d, k) for d in data])
for p, d in zip(a.csv, data):
    if a.worst: print('worst frames of %s (nsmbw_perf_slow.txt has what happened in them)' % p)
    for r in sorted(d, key=lambda r: -max(r['g_ms'], r['r_ms']))[:a.worst]:
        print('  frame %6d scene %2d: game %6.1f ms (busy %5.1f, CPU %5.1f, overslept %5.1f, retrace +%.1f)  shown %6.1f ms (busy %5.1f, GPU %5.1f)  file %.1f shader %.1f texture %.1f' % (
            r['frame'], r['scene'], r['g_ms'], r['g_busy'], r['g_cpu'], r['oversleep'], r['retrace_late'], r['r_ms'], r['r_busy'], r['gpu'], r['g_file'] + r['r_file'], r['r_shader'] + r['g_shader'], r['r_texture'] + r['g_texture']))
