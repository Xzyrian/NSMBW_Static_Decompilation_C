# tools/ab_local - the A/B tests on the user's PC

The strict A/B (the game run twice headless from one build - every native, then
`RT_GM_VERIFY=orig:@<list>` with the listed natives replaced by the original PowerPC code - and
the per-field memory hashes compared) takes an hour and more on the agents' 2-core sessions,
most of it spent waiting. `ab_runner.py` runs the same pairs side by side on the user's PC, much
faster, and writes a short result an agent reads once.

## For the user: starting it

Double-click `start_ab_runner.bat` (or `python tools\ab_local\ab_runner.py serve`) and leave the
window open. That window starts each job in **a window of its own**, titled with the job's name:
up to 3 jobs at once (`--jobs M`), sharing up to half the PC's threads of game runs between them
(`--parallel N`; at most 10 by default) - so one job's last slow run overlaps the next job's
start. While nothing is queued it does nothing.

- **Cancel one job:** close its window. Its game runs and its build end with it, and its result
  says `cancelled` (it is not run again). `ab_runner.py cancel <id>` does the same from a shell,
  and takes a queued job out of the queue.
- **Stop the runner:** close the main window (or Ctrl+C). Running job windows finish their jobs;
  no new ones start. A job whose window was still open when the PC restarted is queued again
  the next time the runner starts.

What it reads and writes:
- reads your checkout (nothing is changed there): `recomp\orig`, `recomp\linked`, `recomp\ui`,
  `recomp\nand` (the stock test save), `game\mod`, `extracted\`
- writes `..\nsmbw_ab_work\` beside the project folder (its own clone of the repo, the builds,
  the run folders of the last 12 jobs, the baselines) and `_stage6_coordination\ab_queue\`
- builds and runs only the repo's `main_working`, `stage6/...`, `fix/...` and `feature/...`
  branches - the same code you'd get by building them yourself.

Test runs are hidden (`RT_HIDDEN=1`): no window, no sound, no Wii Remotes (never scanned,
paired or switched off), no keyboard, no Discord status, no crash dialog. Each stops at a fixed
field (`RT_DET_STOP`), so a result is the same however fast the PC is.

## For agents: a job

Write a JSON file into `_stage6_coordination/ab_queue/jobs/` (its name is the job's id: letters,
digits, `.`, `_`, `-`), or let the runner write it:

    python3 tools/ab_local/ab_runner.py submit --ref stage6/dol-sys --runs qs,goal,d,roy,tower --requester dol-sys

(from a shell on the user's machine; `--queue` if the folder isn't at its usual place). The
result appears as `ab_queue/results/<id>.txt` (and `.json`); `ab_runner.py wait <id>` waits up to
170 s for it, `ab_runner.py status` lists the running jobs with their progress and the queue
(oldest first). **Push your branch before you submit**: the runner builds what is on GitHub,
not your session's files. Pushed a fix while your job runs? `ab_runner.py cancel <id>` the old
one before you submit the new one, so the PC doesn't spend half an hour on a stale build.

    {
     "ref": "stage6/dol-sys",            the branch (main_working, stage6/..., fix/..., feature/...)
     "sha": "1a2b3c4",                   optional: a commit on that branch instead of its tip
     "requester": "dol-sys",             free text, shown in the result
     "runs": ["qs", "goal", "d", "roy", "tower",
              {"name": "w5", "preset": "s1", "env": {"RT_TEST_WORLD": "5", "RT_TEST_PROGRESS": "6"},
               "fields": 8000, "exclude": ["fn_2_1B9E20"]},
              {"name": "spawn", "input": "s_stock_1-1.txt", "env": {"RT_WARP": "0,1,0,0"}, "fields": 6000},
              {"name": "custom", "autopress": "2:100:200,5:100:200", "fields": 3000, "mode": "native"}],
     "list": "stage6",                   which natives the PowerPC run replaces: "stage6" (every name
                                         after fn_80105FB0 in runtime/hle_funcs.txt), "file:<path in
                                         recomp/>", or a list of names
     "exclude": ["fn_2_1B9E20"],         left out of the list for every run (a hook's own function)
     "baseline": "compare"               or "record": compare each native run with (or store it as)
                                         this PC's baseline of that run's name
     "timeout_s": 7200                   optional: each run's time limit (default: native 1 s for
                                         6 fields, PowerPC 1 s for 2 fields, at least 30 min)
    }

Presets (tools/ab_inputs; the fields each run stops at):

| preset | input | fields | covers |
|---|---|---|---|
| `qs` | s_stock_quicksave.txt | 32,000 | boot, title, file select, 1-1, the world map, the quick save, back to the title |
| `s1` | s_stock_1-1.txt | 20,000 | boot to 1-1 and the world map |
| `d` | d_no_input.txt | 20,000 | the title screen and its demos |
| `goal` | s_stock_1-1 to 88 s, then right and jumps; `RT_TEST_POS=5500,4600,-480` | 12,000 | 1-1's goal pole, the course clear, the map, 1-2 |
| `roy` | r_castle_roy.txt; `RT_WARP=1,23,1,1 RT_TEST_POS=5400,2200,-1590` | 12,000 | Roy's castle and the fight |
| `tower` | t_tower_climb.txt; `RT_WARP=2,21,0,0 RT_TEST_POS=5620,700,-4850` | 9,000 | the World 3 tower's rotating blocks |

A run is `"mode": "pair"` (native and PowerPC, compared: the default) or `"native"` (only the
native run, for a baseline). `env` takes `RT_` / `NSMBW_` switches (your hooks: `RT_TEST_...`,
`RT_WARP`, `RT_TEST_POS`...); the ones the runner sets itself, and any that names a file or a
folder, are refused. The usual rule holds: a hook's own function goes in `exclude`, or the
PowerPC run skips the hook (tools/ab_inputs/README.md).

**Which list:** the PowerPC side gets slower as the list grows (with every stage-6 name, 27,557
on 2026-12-16, the job takes about 65-90 minutes, most of it d's PowerPC run). For a row's own
check, `"list": "file:<your list>"` with just your row's names is enough and much faster - it
runs your natives as the original's code with everything else native. The full `"stage6"` list
is what the coordinator runs on a merge.

## Reading a result

    A/B job dol-sys-1 - IDENTICAL
    stage6/dol-sys at 1a2b3c4d5e6f, windows, 6.5 min
      qs       native  32000 fields | vs PowerPC (22451 natives): 32000 fields, 0 differ
      ...

The verdict is `identical`, `cancelled` (its window was closed, or `ab_runner.py cancel`), `differs` (some difference persists over consecutive fields - a real
one), `isolated differences only` (single fields that agree again at once: report them with
their field numbers, they are not counted as a pass), `incomplete` (a run hit its time limit
before its last field), or `error` (a bad job, a failed build - its log is in the result - or a
run that ended early, with the end of its log). The `.json` has the details: each run's fields,
the first differing field and the two hash lines there.

Baselines are per PC (`windows` / `linux` in the result): a mod folder with other files, for
example, changes the memory hashes but not the A/B (both runs have it).
