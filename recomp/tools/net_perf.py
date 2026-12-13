#!/usr/bin/env python3
"""Summarize online performance logs (rt_net.c: settings.ini net_perf_log = 1, or RT_NET_PERF=file).

    python3 tools/net_perf.py <net_perf_*.csv> [more.csv ...] [--from SECONDS] [--to SECONDS]

Each log has one line per field shown. Per file this prints how smooth the game was (frame time
percentiles, frames over 1 / 2 field times, fields shown per second) and where the time went per
field shown: the game's own code, running fields again after rollbacks, keeping rollback states,
the 120-field state check, waiting for the other players, pacing (idle), drawing, packets. Give the
host's and the clients' files of one game together to compare them.
"""
import csv
import sys

FIELD_MS = 1000.0 / 59.94          # one video field
SLOW_1 = FIELD_MS * 1.05           # a frame noticeably late (one field missed)
SLOW_2 = FIELD_MS * 2.05           # two or more fields missed
SPIKE_LIST = 8                     # the worst frames listed
ADD = ("frame_ms", "rerun", "rerun_ms", "rollbacks", "save_ms", "apply_ms", "hash_ms", "wait_ms", "slow_ms",
       "sleep_ms", "render_ms", "poll_ms", "pages")


def pct(values, p):
    if not values:
        return 0.0
    v = sorted(values)
    k = min(len(v) - 1, max(0, int(round(p / 100.0 * (len(v) - 1)))))
    return v[k]


def load(path, t_from, t_to):
    head = ""
    rows = []
    with open(path, newline="") as f:
        lines = []
        for line in f:
            if line.startswith("#"):
                head = line[1:].strip()
            else:
                lines.append(line)
    for r in csv.DictReader(lines):
        try:
            row = {k: float(v) for k, v in r.items()}
        except (TypeError, ValueError):
            continue                                   # (a line cut short when the game closed)
        t = row["t_ms"] / 1000.0
        if t < t_from or (t_to is not None and t > t_to):
            continue
        rows.append(row)
    return head, rows


def summarize(path, t_from, t_to):
    head, rows = load(path, t_from, t_to)
    print("== %s" % path)
    if head:
        print("   %s" % head)
    unseen = sum(1 for r in rows if r["catchup"])
    rows = [r for r in rows if not r["catchup"]]
    merged, carry = [], None                            # (logs of older builds: a field shown again after a rollback
    for r in rows:                                     #  - its time belongs to the next one)
        if carry:
            for k in ADD:
                r[k] += carry[k]
            carry = None
        if merged and r["field"] == merged[-1]["field"]:
            carry = r
            continue
        merged.append(r)
    rows = merged
    if len(rows) < 2:
        print("   (too few fields)")
        return
    rows = rows[1:]                                    # (the first line covers the start)
    n = len(rows)
    span_s = (rows[-1]["t_ms"] - rows[0]["t_ms"]) / 1000.0 or 1.0
    fields = rows[-1]["field"] - rows[0]["field"] + 1
    frame = [r["frame_ms"] for r in rows]
    tot = {k: sum(r[k] for r in rows) for k in rows[0]}
    game = tot["frame_ms"] - tot["rerun_ms"] - tot["save_ms"] - tot["hash_ms"] - tot["wait_ms"] \
        - tot["sleep_ms"] - tot["render_ms"] - tot["poll_ms"]
    print("   %d fields shown in %.1f s: %.1f per second (the game runs 59.94)%s" % (n, span_s, fields / span_s,
          "" if not unseen else "; %d fields ran unseen (catching up)" % unseen))
    print("   frame time ms: avg %.2f  median %.2f  p95 %.2f  p99 %.2f  max %.2f" %
          (tot["frame_ms"] / n, pct(frame, 50), pct(frame, 95), pct(frame, 99), max(frame)))
    late1 = sum(1 for x in frame if x > SLOW_1)
    late2 = sum(1 for x in frame if x > SLOW_2)
    print("   frames late: %d (%.1f%%) over one field, %d (%.1f%%) over two" % (late1, 100.0 * late1 / n, late2, 100.0 * late2 / n))
    rb = tot["rollbacks"]
    print("   rollbacks: %d (%.1f per second), %.0f fields run again (%.2f per field shown, %.1f per rollback)" %
          (rb, rb / span_s, tot["rerun"], tot["rerun"] / n, tot["rerun"] / rb if rb else 0.0))
    if tot["rerun"]:
        print("   one field run again costs %.2f ms (going back included)" % (tot["rerun_ms"] / tot["rerun"]))
    print("   per field shown, ms:")
    parts = [("the game's own code", game), ("running fields again (rollbacks)", tot["rerun_ms"]),
             ("  (of which going back)", tot["apply_ms"]), ("keeping rollback states", tot["save_ms"]),
             ("state check (every 120 fields)", tot["hash_ms"]), ("waiting for buttons", tot["wait_ms"]),
             ("drawing", tot["render_ms"]), ("packets", tot["poll_ms"]), ("idle (pacing)", tot["sleep_ms"])]
    for name, v in parts:
        print("     %-34s %7.2f" % (name, v / n))
    print("     %-34s %7.2f" % ("slowed down for time sync", tot["slow_ms"] / n))
    print("   undo-list pages per field kept: %.0f; ping avg %.0f ms, max %.0f; input delay %d; behind avg %.1f, max %d fields" %
          (tot["pages"] / max(1.0, tot["rerun"] + n), tot["ping_ms"] / n, max(r["ping_ms"] for r in rows),
           int(rows[-1]["delay"]), tot["behind"] / n, int(max(r["behind"] for r in rows))))
    worst = sorted(rows, key=lambda r: -r["frame_ms"])[:SPIKE_LIST]
    print("   the worst frames (field: ms = re-run fields/ms, hash, wait):")
    for r in worst:
        print("     %7d: %6.1f = %d/%.1f, %.1f, %.1f" % (r["field"], r["frame_ms"], r["rerun"], r["rerun_ms"], r["hash_ms"], r["wait_ms"]))


def main():
    args = sys.argv[1:]
    t_from, t_to, files = 0.0, None, []
    i = 0
    while i < len(args):
        if args[i] == "--from":
            t_from = float(args[i + 1]); i += 2
        elif args[i] == "--to":
            t_to = float(args[i + 1]); i += 2
        else:
            files.append(args[i]); i += 1
    if not files:
        print(__doc__)
        return 1
    for p in files:
        summarize(p, t_from, t_to)
    return 0


if __name__ == "__main__":
    sys.exit(main())
