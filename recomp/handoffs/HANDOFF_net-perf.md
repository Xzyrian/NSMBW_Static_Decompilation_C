# HANDOFF feature/net-perf - online multiplayer performance

Branch `feature/net-perf`, from main_working 82017b4 (still the latest when this was pushed).
Only the port's own code: `rt_net.c`, `rt_state.c`, `rt_core.c` (pacing, two settings, one
accessor), `rt_det.c` (one accessor), `rt_gxrender.c` (one counter), a new `tools/net_perf.py`,
`docs/ONLINE.md`. No `gm_*.c`, no `out/`, no VERSION.

## Result

An online game now runs at full speed (60 fields a second) where it used to drop to 43-56, and
far fewer frames are late. **The main cause was the pacing after a rollback, not the network.**
The fields run again after a rollback take real time, and the pacing then started again from
that moment, so that time was never made up. Every rollback put the PC further behind real time.
The other PCs saw it behind and slowed down (time sync). A client more than 8 fields behind
then ran fields unseen to catch up, and the game swung between slowing down and catching up.
Smaller costs on top: keeping rollback states (1.3 ms a field), and the state check hashing
96 MB every 120 fields (5 ms; 10-15 ms on a slow PC).

## How it was measured

- **Performance log** (new, also for the user's real games): settings.ini `net_perf_log = 1`
  (each PC's own setting) or `RT_NET_PERF=<file>`. It writes one CSV line per field shown,
  with where the time since the previous field went: frame time, fields run again (count and
  time, going back included), rollbacks, keeping states, going back, the state check, waiting
  for buttons, time sync, pacing sleep, drawing, packets, undo-list pages, ping, input delay,
  how far behind the others' buttons, and catching up. `python3 tools/net_perf.py <csv...>`
  summarizes it: real fields per second, frame-time percentiles, late frames, rollbacks, the
  time per field shown by part, and the worst frames. The log also fixes the per-600-field
  log line's re-run time, `st_rb_ns`, which was never measured (`rt_now_ns() -
  SS.stall_t0 * 0`).
- **Setup:** host and clients on one PC, on the user's i5-13600K (the desktop app's Linux VM,
  4 cores, 4 GB), using `NSMBW_RENDERER=null`. The host plays `s_stock_1-1` (title, menus,
  1-1). Each client presses `busy.txt`: right / left / run / jump at random, ~3 presses a
  second, generated with seed 7. The script is below. Lag is `RT_NET_LAG=<one way>:<jitter>`
  on every copy. Each run is 150 s and the summary covers the last 125 s. The 2.1 GHz cloud VM
  (2 cores) was used for the long sessions and the single-player hash.
- "Before" is main_working plus the performance log only (it changes nothing else). "After" is
  this branch.

### Numbers (fields/s = real fields per second, 59.94 = full speed; late = frames longer than one field, in brackets: longer than two)

| players, round trip | before: host | before: clients | after: host | after: clients |
|---|---|---|---|---|
| 2, ~2 ms | 59.1, late 2.4% | 59.1, 2.5% | 60, 0.1% | 60, 0.2% |
| 2, ~55 ms (`20:10`) | 55.7, 9.4% | 55.8, 42.1% | 60, 1.1% | 60, 0.4% |
| 2, ~128 ms (`50:20`) | 53.5, 11.3% (5.7% over two fields) | 53.5, 64.5%; behind 5.8 fields, catching up | 60, 11.8% (0.2%) | 60, 2.9% |
| 2, ~128 ms, input delay 2 | | | 60, 4.9% | 60, 1.2% |
| 4, ~58 ms (`20:10`) | 49.1, 38.4% (9.2%) | 49.1-50.6, ~14% (10%); one copy stopped after 68 s, most likely out of memory | 59.7, 5.2% (0%) | 59.7, 13-14% (0.3%) |
| 4, ~135 ms (`50:20`) | 42.7, 57.7% (10.7%), 6 s stalls | 42.7-46.1, ~12.5% (11%); one copy stopped after 77 s, the same | 59.0, 23.2% (1.4%) | 59.0, 22% (9.4%) |
| 4, ~135 ms, `net_input_delay = -1` (picked 3) | | | 59.5, 6.3% (0%) | 59.5, 16.6% (3.1%) |

Per field, 2 players at ~128 ms (host): keeping states 1.25 -> 0.54 ms; one field run again
5.9 -> 4.3 ms; undo-list pages 379 -> 109; state check 4.7 ms -> 0.28 ms per check (one every
120 fields); waiting 0. The time that's left is the rollbacks themselves. Each rollback goes
back as far as the buttons take to arrive. Between two clients the buttons go through the
host, so they take two trips: 6 fields at ~135 ms with 4 players. A field run again costs
~4 ms there. Before (2.1 GHz VM, 2 players, 0 ms): keeping a state 1.74 ms/field = a third of
the game's own code, and a state check 11-14 ms.

Single setups on the cloud VM (2.1 GHz, two copies on 2 cores), before: 2 players, ~128 ms, busy
client: 51.3 fields/s on both, a client late 67% of the time.

## What changed and why

1. **Pacing through re-runs** (`rt_core.c det_pace`): the pacing's clock runs on during fields
   run again (`g_resim`). After them, the next fields run without sleeping until the game is
   back on time (`PACE_CATCH_UP_NS`, 100 ms; further behind, it starts anew as before).
   Catching up after a join (`g_det_fast`) is unchanged. `rb_field` no longer resets the
   pacing when the re-runs end. Old behaviour: `RT_NET_PACE_RESET=1`. Only wall-clock timing
   changes; the virtual clock and the game are the same.
2. **Undo lists only for pages that changed** (`rt_state.c rb_note`): a watched page that was
   written is compared with its shadow first, and if it's the same, nothing is noted. That is
   ~400 written pages a field, of which ~110 changed. Exact, because the undo list only has to
   restore contents that differ. It also cuts memory: the undo-list buffers grow to the most
   pages a field ever had. Old behaviour: `RT_RB_NOTE_ALL=1`.
3. **Linux: re-protecting in runs** (`dt_reprotect`): the written pages are sorted and each run
   of neighbours gets one `mprotect`. collect: 1.02 -> 0.41 ms a field. Linux only (the test
   platform); Windows uses `GetWriteWatch`.
4. **The unused part of the thread pool isn't compared** (`rt_core.c rt_thread_pool_unused`,
   `rb_collect`): `thread_pool` is 3.8 MB of the 5.3 MB compared every field, and the records
   past `nthreads` are never written before a thread is made there (`t =
   &thread_pool[nthreads++]; memset...`). When the pool grows, the next collect compares the
   new record. `rb_apply` collects with the larger count before it restores. Old behaviour:
   `RT_RB_COMPARE_ALL=1`.
5. **The state check from the pages that changed** (`rt_state.c rb_mem_hash`, `rt_net.c
   session_hash`): a hash per 4 KB page of the same memory as `det_state_hash` (0x80000000-
   0x82000000 and MEM2), kept between checks. A page is hashed again only when `rb_note` saw
   it change or `rb_apply` put it back. All pages count as changed at `rb_start`. The check is
   XXH3 over the page hashes, leaving out the renderer's pages (`det_hash_skip`, the same as
   `det_state_hash`). A PC without rollback states, or a lockstep game, hashes every page the
   same way (`rb_mem_hash_full`, the same number). `RT_NET_HASH_VERIFY=1` re-hashes every page
   and logs kept hashes that were out of date: **0 in 192 checks**, including re-runs.
   `RT_NET_FULL_HASH=1` on every PC gives the old check.
6. **Online revision in HELLO** (`NET_REV` in bits 23-30 of HELLO's build word): the state
   check's number changed, so a main_working build and this branch (same VERSION) would see
   every check differ. A host now refuses a joiner with another revision ("Different builds of
   version X (online revision host 1, you 0)"). An old host refuses a new client with its usual
   "Different game versions" message: the words don't match, so it still refuses.
7. **A client's state check waits for the host's published fields** (`final_to`), and a client
   that is waiting for the host's game sends none. Found with `RT_NET_BLIP_AT` landing on a
   check (fields 3000 / 6000): the client sent a check that could only fail, so the host
   reported OUT OF SYNC for nothing.
   - The client sent its check once it had the *others'* buttons. It treated its own as final,
     but the host had decided "none" for them while the client was away, and those SPEERs were
     lost in the drop.
   - A client that couldn't go back that far had already asked for the host's game, and it
     still sent the check.
   The check now goes out once the host has published every field before it, so the client's
   own buttons are the host's word too. If a gap in the published fields is more than
   `PUB_GAP_FIELDS` (40) behind, the client asks for them again (SFREQ).
10. **The state sent to a client that joins again or gets the game again is final**
    (`rb_snap_final`). The host took it at the next field even if fields before it had run with
    guessed buttons. A rollback after that changed the host's game, and the client loaded a game
    that was already wrong. At ~128 ms with a busy player that was every time: OUT OF SYNC at
    the next check, the game again, and again (31 of 70 checks; "OUT OF SYNC - leave and join
    again"). The host now first decides for the absent PCs, then waits up to 250 ms for the
    others' buttons up to F - 1. If a guess turns out wrong meanwhile, it takes the state at a
    later field (or the same field run again). After 2 s it takes it anyway, as before.
8. **Getting the game again (RESYNC) works again** (`client_load`): `client_pump` gives up
   after 30 s without a packet, timed from the static `host_heard`. In a game that was last
   set in the lobby, so the first pump without a packet gave up at once: "Lost the host while
   loading its game", and the client's online game ended. This happened on main_working at
   0 ms and at 100 ms after a forced desync (`RT_NET_TEST_DESYNC`), so every RESYNC (out of
   sync, fell out of step) dropped the client. Now `host_heard` is set when loading starts.
9. **`net_input_delay = -1`** (rollback): picks a delay from the pings at the start. It's the
   fields the buttons take one way (worst pair; client to client through the host), less one,
   at most `RB_AUTO_MAXDELAY` = 3. **The default stays 0** (no delay: the user's goal on
   2026-10-16 was 0 ms latency). The measurements above are the trade-off to decide on.

## Shared-file changes (all in the port's own code)

- `runtime/rt_core.c`: settings `net_perf_log` (new, kept per PC) and the `net_input_delay` help
  text (-1); `rt_thread_pool_unused`; `det_pace` (`PACE_CATCH_UP_NS`, `RT_NET_PACE_RESET`);
  `g_pace_sleep_total_ns` (RT_LOCAL, for the log).
- `runtime/rt_state.c`: `rb_note` (unchanged pages), `dt_reprotect` (runs), `rb_collect` (thread
  pool), `rb_mem_hash` / `rb_mem_hash_full` / `hp_*` (RT_LOCAL), `rb_perf` totals (RT_LOCAL),
  `rb_apply` marks restored pages.
- `runtime/rt_det.c`: `det_hash_skip()` (read access to `skip_pg`).
- `runtime/rt_gxrender.c`: `g_render_total_ns` (a counter for the log).
- `runtime/rt_net.c`: the performance log, `session_hash`, `NET_REV`, `rb_auto_delay`,
  `host_heard` at loading, the client's state-check condition (`final_to`, not while resyncing)
  and `PUB_GAP_FIELDS`, `rb_snap_final` (+ its call in `net_snap_point`), `st_rb_ns`.
- `tools/net_perf.py` (new), `docs/ONLINE.md` ("Performance", States, the state check, settings,
  Testing variables).
No `rt.h` change (no full rebuild needed). No new RT_STATE variables: the save state's layout is
the same.

## Determinism / desync results

All state checks identical in every measured run above (2 players: 63-75 checks a run; 4
players: 71 checks on each of 3 clients).
- `RT_NET_HASH_VERIFY=1`, 2 players at ~128 ms, busy client: 192 checks (re-runs included),
  **0 pages out of date**; 75 checks identical.
- `RT_NET_TEST_DESYNC=3000` (client), 2 players at ~128 ms, busy client: the check at 3120
  differed (**caught**). The client got the game again (0.1 MB) and was **identical for all 69
  checks after**. Along the way: before the branch the client was dropped ("Lost the host
  while loading its game", item 8). With 8 fixed but not 10, the client went out of sync again
  after every reload (31 of 70 checks; with the old check too, so it wasn't the new hash).
  `RT_NET_HASH_VERIFY=1` showed no stale page there, and `RT_NET_LOG_USED` showed the same
  buttons on both PCs after the reload: the loaded state itself was wrong (item 10).
- `RT_NET_BLIP_AT=3000:3000` (host: network down both ways for 3 s, on a check's field) and
  `RT_NET_BLIP_OUT_AT=6000:2500` (the client's packets lost), 2 players at ~128 ms: 67 checks,
  **0 differ**. The host played on without the client, which got the game again (the field it
  was away from was too far back to go back to) and was back. Before items 7 and 10, the check
  at 3000 failed for nothing.
- Long session (cloud VM, 600 s, ~128 ms with jitter, busy client), `RT_NET_BLIP_AT=6000:3000`
  (host: network down both ways for 3 s), `RT_NET_BLIP_OUT_AT=12000:2500` (client's packets
  lost), `RT_NET_LEAVE_AT=30000` (client leaves): **244 checks, 0 differ**. At 6000 the host
  played on without the client, which then got the game again (the state at 6117) and was
  back from 6197. At 12000 the client was away, then too far out of step: it got the game
  again and was back from 12059. At 30000 it left and the host played on. Without items 7
  and 10 (intermediate builds), the same session had an OUT OF SYNC for nothing at 6000.
- Single-player: `s_stock_quicksave`, common environment, fresh `nand/` each run.
  main_working 82017b4 unchanged vs this branch (the final build), both built with
  `build_linux_clang.sh` (zig -O2) on the cloud VM: **run.hash identical for all 31,905 fields**
  (the shorter run; it passes the quick save, ~28,000). The final build on the i5-13600K VM
  (another CPU) also matched the first 19,518 fields.
- Windows: `rt_net.c`, `rt_state.c`, `rt_core.c`, `rt_det.c`, `rt_gxrender.c` compile with
  `python3 -m ziglang cc -target x86_64-windows-gnu -O2 -w -Iruntime -Iout -c`. Not run on
  Windows (no Windows here).

## CHANGELOG entry draft

    ## 2026-12-12 - Claude: feature/net-perf - online games at full speed

    **An online game ran at 43-56 fields a second instead of 60**, and a client's frames were late
    40-65% of the time (measured: 2-4 copies on an i5-13600K, 55-135 ms round trips, a busy
    player). The main cause was the pacing, not the network. The fields run again after a
    rollback take real time, and the pacing started again afterwards, so every rollback left
    that PC behind real time for good. The others slowed down to match, and a client that fell
    8 fields behind ran fields unseen to catch up. Now the pacing keeps its clock through the
    re-runs and catches up after them (rt_core.c det_pace): 60 fields a second in every setup.
    Rollback states cost 1.3 -> 0.5 ms a field: undo lists only for pages that really changed
    (~110 of ~400 written), the unused thread pool not compared, Linux re-protecting in runs.
    The 120-field state check hashes only the pages that changed since the last one: 5 -> 0.3 ms
    (a new number, so HELLO carries an online revision and different builds refuse each other).
    Also fixed: getting the host's game again after an OUT OF SYNC ended the client's game at
    once (a stale 30 s timer); the state sent for it (or for joining again) could be one the
    host's next rollback changed, so the client went out of sync again after every reload - now
    the host takes it once every button before it is in; a client's state check waits for the
    host's published fields (a network drop on a check's field gave an OUT OF SYNC for nothing). New: settings.ini `net_perf_log = 1` (a CSV of where each frame's time went;
    tools/net_perf.py sums it up), `net_input_delay = -1` (an automatic rollback delay, 0-3;
    the default stays 0). Numbers and how they were measured: docs/ONLINE.md "Performance",
    HANDOFF_net-perf.md. All state checks identical (including RT_NET_HASH_VERIFY: no stale
    page hash); single-player run.hash identical to main_working.

## Open items

- **What a real Windows game looks like:** these numbers are from Linux with the null renderer
  (`GetWriteWatch` and a real renderer not measured). The user offered to play online with the
  performance log on (`net_perf_log = 1` on each PC, then `python tools/net_perf.py` on the CSVs
  from `game/online/<host|pN>/`). Those numbers would show the Windows cost of keeping states,
  and whether drawing matters.
- **The rollbacks themselves** are what's left (a client at ~135 ms with 4 players: 22% late
  frames, 6 fields back). Options: the input delay (`net_input_delay` 1-3, or -1), measured
  above; a direct client-to-client path for buttons (TODO.md), which would halve the depth for
  3-4 players; an input delay each PC adapts by itself from how many frames it drops. That
  needs a protocol change (each PC's delay in SINPUT, filling the field a delay change skips).
- Getting the game again and joining again pause the host until the others' buttons are in
  (up to ~one trip, at most 250 ms at a field; item 10). It's rare, but it's a visible hitch.
- 4 copies with the old build don't fit on a 4 GB PC (one stopped, most likely out of memory).
  With the branch they do (3.66 GB peak).
- Not done: a network thread to forward buttons on the host while it sleeps. The host reads
  packets at least every ~4 ms of pacing sleep (`ios_update` every 0.5 ms of virtual time).
  That's ~2 ms on average per relay, small next to the network trip.

## Real games (the user, 2026-12-13, Windows, two PCs over the internet)

The branch's build, `net_perf_log = 1`, no input delay. Summaries from `tools/net_perf.py`.

- **Game 1** (ping ~144 ms; client: p1's PC, 460 s): 59.1 fields/s. Per field: the game's code
  7.1 ms, drawing 2.6, keeping states **1.5** (Windows; 0.5 on the Linux VM), ~4 ms idle. The
  stutter you'd see is rollbacks: 2.5 a second re-running ~5 fields (7.7 ms each), so a ~50 ms
  frame each time; once a second over 50 ms, worst 167 ms (21 fields, at ping spikes). Most
  of the summary's "late" frames (17.5-20 ms) are Windows timer wobble. An input delay of 3
  (`-1` picks it at this ping) would cut a rollback to ~2 fields.
- **Game 2** (ping ~120 ms, 105 s): **the client's PC was too slow** for online: per field the
  game's code 14.3 ms, keeping states 2.6, drawing 2.5 = ~22 ms over the 16.7 ms budget. The
  whole game ran at 46 fields/s, and the host waited for the client (behind 12.8 fields,
  11-field rollbacks, time sync 3.5 ms/field). The same PC alone runs 56-59 fps, because its
  drawing is on the render thread (draws ~4 ms) and there are no rollback states.
- **A crash on that client** (non-fatal: the profiler's thread, with `profile = 1`) at
  image+0x32DAF46 reading 14B571720. `rt_guest_of_host`'s binary search over `host_inv`
  (`mov r11,[rax+r10]` with r9 = the middle index): `host_inv` / `host_ninv` were statics of
  rt_core.c, an RT_STATE_FILE, so they were part of the save state. The client loaded the
  host's game and got **the host's heap pointer**. Fixed: both RT_LOCAL (commit after
  9b22299). s_stock_quicksave run.hash still identical (31,905 fields).

Open from these:
- Drawing on a render thread in online games (deterministic mode turns it off: `rt_det_enable`
  -> `gxt_stop`). That's ~2.5-4 ms a field back on slow PCs. It needs the PE interrupts and
  frame counts raised at the FIFO-write points as now, and an answer to TODO's "null vs GL
  drift" (something the renderer writes is read by the game).
- Why the slow PC's game code was ~3 ms a field slower online than alone (14.3 vs ~11 ms).
  A likely cause is Windows write-watch: the first write to each page after `ResetWriteWatch`
  faults, ~450 pages a field. To check, compare `net_rollback = 0` (lockstep, no write watch)
  with 1 on that PC, and `RT_RB_DEBUG=1` for the collect split.
- Settings: a key listed twice in settings.ini takes the *first* value (the user appended
  `net_perf_log = 1` below the game's `= 0` line and got no log). The last should probably win.

## The busy client script (tools: generate, then RT_AUTOPRESS on the clients)

    import random; random.seed(7); t = 8.0; out = []
    masks = [0x004, 0x204, 0x104, 0x304, 0x001, 0x201, 0x100, 0x200, 0x004, 0x204]
    while t < 400:
        m = random.choice(masks); d = random.randint(100, 350)
        out.append("%.2f:%03x:%d" % (t, m, d)); t += d / 1000.0 + random.uniform(0.03, 0.12)
    open("busy.txt", "w").write(",".join(out))

Host: `RT_NET_HOST=<port> RT_NET_START=400 RT_AUTOPRESS="$(cat tools/ab_inputs/s_stock_1-1.txt)"`;
clients: `RT_NET_JOIN=127.0.0.1:<port> RT_AUTOPRESS="$(cat busy.txt)"`; all: `NSMBW_RENDERER=null
RT_BOOT_KEYBOARD=0 RT_AUTOPRESS_FRAMES=1 RT_NET_LOG_HASH=1 RT_NET_LAG=<ms>:<jitter>
RT_NET_PERF=<file>`, each in its own game folder with a fresh `nand/`.
