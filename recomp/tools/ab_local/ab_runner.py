#!/usr/bin/env python3
"""ab_runner.py - run the stage-6 A/B tests on this PC instead of in the agents' sessions.

A worker (or the coordinator) drops a job file into the queue folder; `ab_runner.py serve`
(left running on the user's PC) starts each job in a window of its own, which builds the job's
branch, runs the A/B pairs side by side and writes a short result. Closing a job's window
cancels that job (its game runs too). See tools/ab_local/README.md for the job format.

    python ab_runner.py serve [--jobs M] [--parallel N]   start jobs as they arrive, up to M at
                                                          once, N game runs at once between them
    python ab_runner.py submit --ref BRANCH [--runs qs,goal,d,roy,tower] [--id NAME]
    python ab_runner.py cancel ID                     cancel a queued or running job
    python ab_runner.py wait ID [--timeout S]         print a job's result once it exists
    python ab_runner.py status                        the running jobs, their progress, the queue
    python ab_runner.py run JOB.json                  run one job file now, in this window (testing)

An A/B pair is the game run twice headless from the same build: once with every native, once
with RT_GM_VERIFY=orig:@<list> (the listed natives replaced by the original PowerPC code); the
per-field memory hashes (RT_DET_HASH) must be identical. Runs stop at a fixed field
(RT_DET_STOP), so a result doesn't depend on how fast the PC is.

What it touches: its work folder (a clone of the repo, the builds, the run folders), the queue
folder, and nothing else - the user's own checkout is only read (orig/, linked/, ui/, nand/,
game/mod, extracted/). It builds and runs code from the repo's stage6/ fix/ feature/ branches
and main_working only, as the user would by building them.
"""
import argparse, concurrent.futures, datetime, glob, hashlib, json, os, platform, re, shutil
import subprocess, sys, threading, time

HERE = os.path.dirname(os.path.abspath(__file__))
RECOMP = os.path.normpath(os.path.join(HERE, '..', '..'))        # the user's checkout: recomp/
ROOT = os.path.dirname(RECOMP)                                     # ... and the folder around it
WIN = os.name == 'nt'
PLATFORM = 'windows' if WIN else 'linux'
STAGE6_MARK = 'fn_80105FB0'       # names after this line of hle_funcs.txt are the stage-6 natives
JOB_ID_RE = re.compile(r'^[A-Za-z0-9._-]{1,80}$')
REF_RE = re.compile(r'^(main_working|(stage6|fix|feature)/[A-Za-z0-9._/-]{1,100})$')
SHA_RE = re.compile(r'^[0-9a-f]{7,40}$')
ENV_KEY_RE = re.compile(r'^(RT|NSMBW)_[A-Z0-9_]{1,40}$')
# set by the runner itself, or would write files where it doesn't look: not allowed in a job
ENV_RESERVED = {'RT_DET_HASH', 'RT_DET_HASH_LIVE', 'RT_DET_STOP', 'RT_HIDDEN', 'RT_GM_VERIFY', 'NSMBW_RENDERER',
                'RT_DETERMINISTIC', 'RT_DET_UNPACED', 'RT_AUTOPRESS', 'RT_AUTOPRESS_FRAMES',
                'RT_BOOT_KEYBOARD'}
ENV_PATHLIKE = ('DIR', 'FILE', 'PATH', 'DUMP', 'LOG', 'OUT')
RESULT_KEEP_RUNS = 12            # run folders of this many recent jobs are kept (logs, hashes)

# ----------------------------------------------------------------------------- the tests
# fields: where the run stops (RT_DET_STOP). The coordinator's checks have used these inputs
# (tools/ab_inputs/README.md); the field counts cover what each is for.
def goal_autopress(stock):
    keep = [e for e in stock.split(',') if e and float(e.split(':')[0]) < 88]
    jumps = ['%.1f:100:500' % (92 + 0.8 * i) for i in range(60)]
    return ','.join(keep + ['90:004:200000'] + jumps)

PRESETS = {
    # name: (input file in tools/ab_inputs, extra env, fields, what it covers)
    'qs':    ('s_stock_quicksave.txt', {}, 32000, 'boot, title, file select, 1-1, the world map, the quick save, back to the title'),
    's1':    ('s_stock_1-1.txt', {}, 20000, 'boot to 1-1 and the world map'),
    'd':     ('d_no_input.txt', {}, 20000, 'the title screen and its demos'),
    'goal':  ('s_stock_1-1.txt', {'RT_TEST_POS': '5500,4600,-480'}, 12000, '1-1 to the goal pole, the course clear, the map, 1-2'),
    'roy':   ('r_castle_roy.txt', {'RT_WARP': '1,23,1,1', 'RT_TEST_POS': '5400,2200,-1590'}, 12000, "Roy's castle and the fight"),
    'tower': ('t_tower_climb.txt', {'RT_WARP': '2,21,0,0', 'RT_TEST_POS': '5620,700,-4850'}, 9000, "the World 3 tower's rotating blocks"),
}
DEFAULT_RUNS = ['qs', 'goal', 'd', 'roy', 'tower']
COMMON_ENV = {'NSMBW_RENDERER': 'null', 'RT_DETERMINISTIC': '1', 'RT_DET_UNPACED': '1', 'RT_BOOT_KEYBOARD': '0',
              'RT_AUTOPRESS_FRAMES': '1', 'RT_DET_HASH_LIVE': '1', 'RT_HIDDEN': '1',
              'NSMBW_HANGWATCH': '0'}

# ----------------------------------------------------------------------------- small helpers
def say(*a):
    print(datetime.datetime.now().strftime('%H:%M:%S'), *a, flush=True)

def git(args, cwd, check=True):
    r = subprocess.run(['git'] + args, cwd=cwd, capture_output=True, text=True, encoding='utf-8', errors='replace')
    if check and r.returncode:
        raise RuntimeError('git %s: %s' % (' '.join(args), (r.stderr or r.stdout).strip()[-800:]))
    return r.stdout.strip()

def write_json(path, obj):
    tmp = path + '.tmp'
    with open(tmp, 'w', encoding='utf-8') as f: json.dump(obj, f, indent=1)
    os.replace(tmp, path)

# --- processes: alive, killed, and tied to their job window --------------------------------
def pid_alive(pid):
    if not pid: return False
    if WIN:
        import ctypes
        k = ctypes.windll.kernel32
        h = k.OpenProcess(0x1000, False, int(pid))             # (PROCESS_QUERY_LIMITED_INFORMATION)
        if not h: return False
        code = ctypes.c_ulong(); ok = k.GetExitCodeProcess(h, ctypes.byref(code)); k.CloseHandle(h)
        return bool(ok) and code.value == 259                  # (STILL_ACTIVE)
    try: os.kill(int(pid), 0); return True
    except OSError: return False

def kill_job_window(pid):
    """end a job's window and every game run it started"""
    if WIN:
        import ctypes
        k = ctypes.windll.kernel32
        h = k.OpenProcess(0x0001, False, int(pid))             # (PROCESS_TERMINATE: the job object
        if h: k.TerminateProcess(h, 1); k.CloseHandle(h)        #  then ends its children)
    else:
        import signal
        try: os.killpg(int(pid), signal.SIGTERM)                # (the window's own process group)
        except OSError: pass

_job_handle = []
def tie_children_to_me():
    """Windows: put this process in a job object that kills its members when it closes - so
       closing a job's window (or the window being killed) ends its game runs and its build too"""
    if not WIN: return
    import ctypes
    from ctypes import wintypes
    k = ctypes.windll.kernel32
    class IO(ctypes.Structure):
        _fields_ = [(n, ctypes.c_ulonglong) for n in ('r', 'w', 'o', 'rb', 'wb', 'ob')]
    class BASIC(ctypes.Structure):
        _fields_ = [('PerProcessUserTimeLimit', ctypes.c_int64), ('PerJobUserTimeLimit', ctypes.c_int64),
                    ('LimitFlags', wintypes.DWORD), ('MinimumWorkingSetSize', ctypes.c_size_t),
                    ('MaximumWorkingSetSize', ctypes.c_size_t), ('ActiveProcessLimit', wintypes.DWORD),
                    ('Affinity', ctypes.c_size_t), ('PriorityClass', wintypes.DWORD), ('SchedulingClass', wintypes.DWORD)]
    class EXT(ctypes.Structure):
        _fields_ = [('Basic', BASIC), ('Io', IO), ('ProcessMemoryLimit', ctypes.c_size_t), ('JobMemoryLimit', ctypes.c_size_t),
                    ('PeakProcessMemoryUsed', ctypes.c_size_t), ('PeakJobMemoryUsed', ctypes.c_size_t)]
    k.CreateJobObjectW.restype = wintypes.HANDLE
    job = k.CreateJobObjectW(None, None)
    info = EXT(); info.Basic.LimitFlags = 0x2000                 # (JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE)
    k.SetInformationJobObject(wintypes.HANDLE(job), 9, ctypes.byref(info), ctypes.sizeof(info))
    k.AssignProcessToJobObject(wintypes.HANDLE(job), k.GetCurrentProcess())
    _job_handle.append(job)

def set_title(t):
    if WIN:
        import ctypes; ctypes.windll.kernel32.SetConsoleTitleW(t)

class Slots:
    """N places shared by every job window (files made with O_EXCL; a dead holder's place is
       taken back). Game runs take one of `parallel` places, builds the single "build" place."""
    def __init__(self, folder, n):
        self.folder, self.n = folder, n
        os.makedirs(folder, exist_ok=True)
    def acquire(self, wait=2.0):
        while True:
            for i in range(self.n):
                p = os.path.join(self.folder, 'slot%02d' % i)
                try:
                    fd = os.open(p, os.O_CREAT | os.O_EXCL | os.O_WRONLY)
                    os.write(fd, str(os.getpid()).encode()); os.close(fd)
                    return p
                except FileExistsError:
                    try: holder = int(open(p).read().strip() or 0)
                    except (OSError, ValueError): holder = 0
                    if holder and not pid_alive(holder):
                        try: os.remove(p)
                        except OSError: pass
            time.sleep(wait)
    def release(self, p):
        try: os.remove(p)
        except OSError: pass

def inside(path, folder):
    path, folder = os.path.realpath(path), os.path.realpath(folder)
    return path == folder or path.startswith(folder + os.sep)

def safe_rmtree(path, work):
    """delete a folder the runner made - only inside its work folder, never through a link"""
    if not os.path.exists(path): return
    if not inside(path, work): raise RuntimeError('refusing to delete %s (outside %s)' % (path, work))
    for dirpath, dirnames, filenames in os.walk(path, topdown=True, followlinks=False):
        for d in list(dirnames):
            p = os.path.join(dirpath, d)
            if os.path.islink(p) or (hasattr(os.path, 'isjunction') and os.path.isjunction(p)):
                os.unlink(p) if os.path.islink(p) else os.rmdir(p)
                dirnames.remove(d)
    shutil.rmtree(path, ignore_errors=True)

def link_tree(src, dst, skip_ext=()):
    """dst gets src's files as hard links (copies where that fails): fast, no extra space, and
       deleting dst never touches src"""
    for dirpath, dirnames, filenames in os.walk(src):
        rel = os.path.relpath(dirpath, src)
        os.makedirs(os.path.join(dst, rel), exist_ok=True)
        for f in filenames:
            if f.lower().endswith(skip_ext): continue
            s, d = os.path.join(dirpath, f), os.path.join(dst, rel, f)
            if os.path.exists(d): continue
            try: os.link(s, d)
            except OSError: shutil.copy2(s, d)

def hash_lines(path):
    try:
        with open(path, encoding='utf-8', errors='replace') as f: return f.read().split('\n')
    except OSError: return []

def compare(a, b):
    """compare two run.hash files over their common length (each line: field frame hash)"""
    n = min(len(a), len(b)) - 1                       # (the last line may be cut off)
    if n < 0: n = 0
    diff = [i for i in range(n) if a[i] != b[i]]
    ds = set(diff)
    isolated = [i for i in diff if (i - 1) not in ds and (i + 1) not in ds and i + 1 < n]
    return {'fields': n, 'differences': len(diff), 'first': diff[0] if diff else None,
            'first_lines': [a[diff[0]][:60], b[diff[0]][:60]] if diff else None,
            'isolated': len(isolated), 'persistent': len(diff) - len(isolated),
            'isolated_at': isolated[:20]}

# ----------------------------------------------------------------------------- the runner
class Runner:
    def __init__(self, a):
        self.work = os.path.abspath(a.work)
        self.queue = os.path.abspath(a.queue)
        self.data = os.path.abspath(a.data)
        self.disc = os.path.abspath(a.disc)
        self.mod = os.path.abspath(a.mod) if a.mod else ''
        self.parallel = a.parallel
        self.max_jobs = getattr(a, 'jobs', 3)
        self.binary = a.binary
        self.status_path = os.path.join(self.queue, 'status.json')     # (a job window: status/<id>.json)                                  # (testing: skip the build, use this exe)
        self.repo_url = a.repo_url or git(['remote', 'get-url', 'origin'], ROOT, check=False) or \
            'https://github.com/Xzyrian/NSMBW-Slop-Edition.git'
        self.status = {'state': 'starting', 'since': time.time()}
        self.lock = threading.Lock()
        for d in ('src', 'bin', 'runs', 'baselines/' + PLATFORM):
            os.makedirs(os.path.join(self.work, d), exist_ok=True)
        for d in ('jobs', 'running', 'results', 'done', 'status'):
            os.makedirs(os.path.join(self.queue, d), exist_ok=True)
        self.run_slots = Slots(os.path.join(self.work, 'slots', 'runs'), self.parallel)
        self.build_slot = Slots(os.path.join(self.work, 'slots', 'build'), 1)
        for need in (os.path.join(self.data, 'orig', 'main.dol'), os.path.join(self.data, 'nand'),
                     os.path.join(self.disc, 'sys')):
            if not os.path.exists(need): raise SystemExit('missing %s (see --data / --disc)' % need)

    def set_status(self, **kw):
        with self.lock:
            self.status.update(kw); self.status['updated'] = time.time()
            write_json(self.status_path, self.status)

    # --- the build ---------------------------------------------------------------------
    def checkout(self, ref, sha):
        src = os.path.join(self.work, 'src')
        if not os.path.isdir(os.path.join(src, '.git')):
            say('cloning %s (once)' % self.repo_url)
            git(['clone', '--no-checkout', self.repo_url, src], self.work)
        git(['fetch', '--force', 'origin', '+refs/heads/%s:refs/remotes/origin/%s' % (ref, ref)], src)
        tip = git(['rev-parse', 'origin/' + ref], src)
        if sha:
            full = git(['rev-parse', sha], src, check=False)
            if not full or subprocess.run(['git', 'merge-base', '--is-ancestor', full, tip], cwd=src).returncode:
                raise RuntimeError('%s is not on %s' % (sha, ref))
            tip = full
        git(['checkout', '--force', '--detach', tip], src)
        git(['clean', '-fd', '-e', 'recomp/out', '-e', 'recomp/orig', '-e', 'recomp/linked'], src)
        return src, tip

    def build(self, ref, sha):
        if self.binary: return os.path.abspath(self.binary), None, 'given'
        src, tip = self.checkout(ref, sha)
        exe = os.path.join(self.work, 'bin', tip[:12] + ('.exe' if WIN else ''))
        if os.path.exists(exe): return exe, os.path.join(src, 'recomp'), tip
        rc = os.path.join(src, 'recomp')
        for d in ('orig', 'linked'):                      # (the game's code: not in git)
            if not os.path.isdir(os.path.join(rc, d)): link_tree(os.path.join(self.data, d), os.path.join(rc, d))
        log = os.path.join(self.work, 'bin', tip[:12] + '.build.txt')
        t0 = time.time()
        if WIN:
            cmd = [sys.executable, 'build.py', '--no-deploy']
            out = os.path.join(rc, 'out', 'nsmbw.exe')
        else:
            cmd = ['sh', 'build_linux_clang.sh']
            out = os.path.join(os.environ.get('BUILD_TMP', '/tmp/nsmbw_build'), 'nsmbw_clang')
        with open(log, 'w', encoding='utf-8') as f:
            r = subprocess.run(cmd, cwd=rc, stdout=f, stderr=subprocess.STDOUT)
        if r.returncode or not os.path.exists(out):
            with open(log, encoding='utf-8', errors='replace') as f: tail = f.read()[-3000:]
            raise RuntimeError('build failed (%s):\n%s' % (log, tail))
        shutil.copy2(out, exe)
        say('built %s in %.0f s' % (tip[:12], time.time() - t0))
        return exe, rc, tip

    # --- one game run --------------------------------------------------------------------
    def run_one(self, exe, rdir, env_extra, fields, timeout):
        safe_rmtree(rdir, self.work)                     # (a run cut off before: its files go first)
        if os.path.exists(rdir):                         # (still in use - an older runner's game run:
            rdir = rdir + '_%d' % int(time.time())       #  this run goes beside it)
        os.makedirs(rdir, exist_ok=True)
        shutil.copytree(os.path.join(self.data, 'nand'), os.path.join(rdir, 'nand'))   # (a fresh save each run)
        shutil.copy2(os.path.join(HERE, 'settings_ab.ini'), os.path.join(rdir, 'settings.ini'))
        for d in ('orig', 'ui', 'linked'):
            link_tree(os.path.join(self.data, d), os.path.join(rdir, d))
        if self.mod and os.path.isdir(self.mod):
            link_tree(self.mod, os.path.join(rdir, 'mod'), skip_ext=('.zip',))
        env = dict(os.environ); env.update(COMMON_ENV); env.update(env_extra)
        env['RT_DET_HASH'] = os.path.join(rdir, 'run.hash'); env['RT_DET_STOP'] = str(fields)
        t0 = time.time(); timed_out = False
        with open(os.path.join(rdir, 'stdout.txt'), 'w', encoding='utf-8') as out:
            flags = 0x08000000 if WIN else 0                       # (CREATE_NO_WINDOW: no console either)
            p = subprocess.Popen([exe, rdir, self.disc], cwd=rdir, env=env, stdout=out, stderr=subprocess.STDOUT,
                                 creationflags=flags)
            try: p.wait(timeout=timeout)
            except subprocess.TimeoutExpired:
                timed_out = True; p.kill(); p.wait()
        lines = hash_lines(env['RT_DET_HASH'])
        reached = max(0, len(lines) - 1)
        res = {'fields': reached, 'seconds': round(time.time() - t0), 'exit': p.returncode, 'timed_out': timed_out,
               'complete': reached >= fields, 'hash': env['RT_DET_HASH']}
        if not res['complete'] and not timed_out:                  # (ended early: a crash or a fatal error)
            logf = os.path.join(rdir, 'nsmbw_log.txt')
            if not os.path.exists(logf): logf = os.path.join(rdir, 'stdout.txt')
            with open(logf, encoding='utf-8', errors='replace') as f: res['log_tail'] = f.read()[-2500:]
        return res, lines

    # --- a job ---------------------------------------------------------------------------
    def parse_job(self, job):
        ref = job.get('ref', '')
        if not REF_RE.match(ref): raise ValueError('ref must be main_working or stage6/ fix/ feature/<name>: %r' % ref)
        sha = job.get('sha', '')
        if sha and not SHA_RE.match(sha): raise ValueError('sha: %r' % sha)
        runs = []
        for r in job.get('runs') or DEFAULT_RUNS:
            if isinstance(r, str): r = {'preset': r}
            preset = r.get('preset')
            if preset and preset not in PRESETS: raise ValueError('unknown preset %r (%s)' % (preset, ', '.join(PRESETS)))
            name = r.get('name') or preset
            if not name or not JOB_ID_RE.match(name): raise ValueError('run name: %r' % name)
            env = {}
            for k, v in (r.get('env') or {}).items():
                v = str(v)
                if not ENV_KEY_RE.match(k) or k in ENV_RESERVED or any(p in k for p in ENV_PATHLIKE):
                    raise ValueError('env %s is not allowed in a job' % k)
                if len(v) > 4000 or '\n' in v or '\r' in v: raise ValueError('env %s: value too long or multi-line' % k)
                env[k] = v
            fields = int(r.get('fields') or (PRESETS[preset][2] if preset else 0))
            if not 100 <= fields <= 200000: raise ValueError('run %s: fields must be 100..200000' % name)
            inp = r.get('input') or (PRESETS[preset][0] if preset else None)
            if inp and not re.match(r'^[A-Za-z0-9._-]+\.txt$', inp): raise ValueError('input must be a file name in tools/ab_inputs: %r' % inp)
            ap = r.get('autopress')
            if ap and (len(ap) > 60000 or not re.match(r'^[0-9.:,A-Fa-f]*$', ap)): raise ValueError('autopress: digits . : , only')
            mode = r.get('mode') or job.get('mode') or 'pair'
            if mode not in ('pair', 'native'): raise ValueError('mode: pair or native')
            excl = list(job.get('exclude') or []) + list(r.get('exclude') or [])
            runs.append({'name': name, 'preset': preset, 'env': env, 'fields': fields, 'input': inp, 'autopress': ap,
                         'mode': mode, 'exclude': excl, 'baseline': r.get('baseline', job.get('baseline'))})
        names = [r['name'] for r in runs]
        if len(set(names)) != len(names): raise ValueError('two runs have the same name')
        return ref, sha, runs

    def verify_list(self, rc, job, excl):
        lst = job.get('list', 'stage6')
        if isinstance(lst, list): names = [str(x) for x in lst]
        else:
            src = os.path.join(rc, 'runtime', 'hle_funcs.txt') if rc else os.path.join(RECOMP, 'runtime', 'hle_funcs.txt')
            if isinstance(lst, str) and lst.startswith('file:'):
                rel = lst[5:]
                if not re.match(r'^[A-Za-z0-9._/-]+$', rel) or '..' in rel: raise ValueError('list file: %r' % rel)
                src = os.path.join(rc or RECOMP, rel)
            with open(src, encoding='utf-8') as f: L = [l.strip() for l in f]
            if lst == 'stage6':
                L = L[L.index(STAGE6_MARK) + 1:]
            names = [l for l in L if l and not l.startswith('#')]
        ex = set(excl)
        names = [n for n in names if n not in ex and re.match(r'^[A-Za-z0-9_]+$', n)]
        return names

    def run_job(self, job, jid):
        t0 = time.time()
        ref, sha, runs = self.parse_job(job)
        result = {'id': jid, 'ref': ref, 'platform': PLATFORM, 'requester': job.get('requester', ''),
                  'started': datetime.datetime.now().isoformat(timespec='seconds'), 'runs': []}
        self.set_status(state='waiting to build', job=jid, ref=ref)
        bslot = self.build_slot.acquire()                # (one build at a time: one clone)
        try:
            self.set_status(state='building', job=jid, ref=ref)
            exe, rc, tip, tasks, jdir = self.build_and_prepare(job, jid, ref, sha, runs)
        finally:
            self.build_slot.release(bslot)
        result['commit'] = tip
        return self.run_tasks(job, jid, ref, runs, exe, tip, tasks, jdir, result, t0)

    def build_and_prepare(self, job, jid, ref, sha, runs):
        exe, rc, tip = self.build(ref, sha)
        jdir = os.path.join(self.work, 'runs', jid)
        safe_rmtree(jdir, self.work)
        tasks = []                                      # (run, side, env, list file)
        for r in runs:
            env = dict(r['env'])
            if r['preset']: env.update({k: v for k, v in PRESETS[r['preset']][1].items() if k not in r['env']})
            if r['autopress']: env['RT_AUTOPRESS'] = r['autopress']
            elif r['input']:
                inpath = os.path.join(rc or RECOMP, 'tools', 'ab_inputs', r['input'])
                with open(inpath, encoding='utf-8') as f: text = f.read().strip()
                env['RT_AUTOPRESS'] = goal_autopress(text) if r['preset'] == 'goal' else text
            tasks.append((r, 'native', env))
            if r['mode'] == 'pair':
                names = self.verify_list(rc, job, r['exclude'])
                os.makedirs(jdir, exist_ok=True)
                lf = os.path.join(jdir, r['name'] + '.list.txt')
                with open(lf, 'w', encoding='utf-8') as f: f.write(','.join(names))
                r['list_size'] = len(names)
                tasks.append((r, 'orig', dict(env, RT_GM_VERIFY='orig:@' + lf)))
        if self.binary is None and rc:                   # (the build's own copy: the clone moves on)
            os.makedirs(jdir, exist_ok=True)
        return exe, rc, tip, tasks, jdir

    def run_tasks(self, job, jid, ref, runs, exe, tip, tasks, jdir, result, t0):
        done = {}
        self.set_status(state='running', job=jid, ref=ref, runs_total=len(tasks), runs_done=0)
        def go(t):
            r, side, env = t
            # the PowerPC side slows as the list grows: at 27,557 names it does ~4 fields/s
            # (d: 20,000 fields in ~80 min on the user's PC), so it gets 0.5 s a field
            per = 6 if side == 'native' else 2
            timeout = int(job.get('timeout_s') or max(1800, r['fields'] // per))
            slot = self.run_slots.acquire()              # (shared with the other job windows)
            try:
                return t, self.run_one(exe, os.path.join(jdir, '%s_%s' % (r['name'], side)), env, r['fields'], timeout)
            finally:
                self.run_slots.release(slot)
        with concurrent.futures.ThreadPoolExecutor(max_workers=max(1, len(tasks))) as ex:
            for fut in concurrent.futures.as_completed([ex.submit(go, t) for t in tasks]):
                (r, side, env), (res, lines) = fut.result()
                done[(r['name'], side)] = (res, lines)
                self.set_status(runs_done=len(done))
                say('  %s %s: %d fields in %d s%s' % (r['name'], side, res['fields'], res['seconds'],
                                                     '' if res['complete'] else ' (INCOMPLETE)'))
        verdict = 'identical'
        for r in runs:
            nres, nl = done[(r['name'], 'native')]
            out = {'name': r['name'], 'mode': r['mode'], 'fields_wanted': r['fields'], 'native': nres}
            if r['mode'] == 'pair':
                ores, ol = done[(r['name'], 'orig')]
                out['orig'] = ores; out['list_size'] = r.get('list_size')
                out['compare'] = compare(nl, ol)
                c = out['compare']
                if c['persistent']: verdict = 'differs'
                elif c['isolated'] and verdict == 'identical': verdict = 'isolated differences only'
            b = r.get('baseline')
            if b in ('compare', 'record'):
                bpath = os.path.join(self.work, 'baselines', PLATFORM, r['name'] + '.hash')
                if b == 'record':
                    if not nres['complete']: out['baseline'] = 'not recorded: the run is incomplete'
                    else:
                        shutil.copy2(nres['hash'], bpath)
                        out['baseline'] = 'recorded (%s, commit %s)' % (PLATFORM, (tip or '')[:12])
                elif os.path.exists(bpath):
                    out['baseline_compare'] = compare(nl, hash_lines(bpath))
                    if out['baseline_compare']['persistent']: verdict = 'differs'
                else: out['baseline'] = 'no %s baseline named %s yet (run once with "baseline": "record")' % (PLATFORM, r['name'])
            for side in ('native', 'orig'):
                s = out.get(side)
                if s and not s['complete']:
                    verdict = 'error' if not s['timed_out'] else (verdict if verdict == 'differs' else 'incomplete')
            result['runs'].append(out)
        result['verdict'] = verdict
        result['minutes'] = round((time.time() - t0) / 60, 1)
        self.cleanup_runs(keep=jid)
        return result

    def cleanup_runs(self, keep):
        rd = os.path.join(self.work, 'runs')
        dirs = sorted((os.path.getmtime(os.path.join(rd, d)), d) for d in os.listdir(rd))
        for _, d in dirs[:-RESULT_KEEP_RUNS]:
            if d != keep: safe_rmtree(os.path.join(rd, d), self.work)

    # --- the queue -----------------------------------------------------------------------
    def finish(self, jid, res, jobfile):
        write_json(os.path.join(self.queue, 'results', jid + '.json'), res)
        with open(os.path.join(self.queue, 'results', jid + '.txt'), 'w', encoding='utf-8') as f: f.write(summary(res))
        if os.path.exists(jobfile): os.replace(jobfile, os.path.join(self.queue, 'done', jid + '.json'))
        for x in (os.path.join(self.queue, 'running', jid + '.pid'), os.path.join(self.queue, 'status', jid + '.json'),
                  os.path.join(self.queue, 'status', jid + '.log')):
            try: os.remove(x)
            except OSError: pass

    def work_job(self, jobfile):
        """a job's own window: run it, write its result, close"""
        jid = os.path.splitext(os.path.basename(jobfile))[0]
        tie_children_to_me()
        set_title('nsmbw A/B: %s - close this window to cancel the job' % jid)
        self.status_path = os.path.join(self.queue, 'status', jid + '.json')
        say('job %s (close this window to cancel it)' % jid)
        try:
            with open(jobfile, encoding='utf-8') as f: job = json.load(f)
            res = self.run_job(job, jid)
        except Exception as e:                                       # (a bad job or a failed build)
            res = {'id': jid, 'verdict': 'error', 'error': str(e)[-4000:], 'platform': PLATFORM}
        self.finish(jid, res, jobfile)
        say('job %s: %s' % (jid, res['verdict']))
        print(summary(res), flush=True)
        if WIN:
            for left in range(30, 0, -5):
                print('this window closes in %d s' % left, flush=True); time.sleep(5)

    def start_window(self, jobfile):
        jid = os.path.splitext(os.path.basename(jobfile))[0]
        cmd = [sys.executable, os.path.abspath(__file__), 'work', jobfile] + self.passthrough
        if WIN:
            p = subprocess.Popen(cmd, creationflags=0x00000010)        # (CREATE_NEW_CONSOLE: a window of its own)
        else:
            log = open(os.path.join(self.queue, 'status', jid + '.log'), 'w')
            p = subprocess.Popen(cmd, stdout=log, stderr=subprocess.STDOUT, start_new_session=True)
        with open(os.path.join(self.queue, 'running', jid + '.pid'), 'w') as f: f.write(str(p.pid))
        return p

    def running_jobs(self):
        out = {}
        for pf in glob.glob(os.path.join(self.queue, 'running', '*.pid')):
            jid = os.path.splitext(os.path.basename(pf))[0]
            try: pid = int(open(pf).read().strip() or 0)
            except (OSError, ValueError): pid = 0
            out[jid] = pid
        return out

    def serve(self):
        set_title('nsmbw A/B runner - jobs start in windows of their own')
        say('serving %s: up to %d jobs at once, %d game runs between them (Ctrl+C to stop starting jobs;'
            ' close a job\'s window to cancel it)' % (self.queue, self.max_jobs, self.parallel))
        children = {}
        # a job in running/ with no live window: the PC restarted or the runner was closed - again
        for jf in glob.glob(os.path.join(self.queue, 'running', '*.json')):
            jid = os.path.splitext(os.path.basename(jf))[0]
            if not pid_alive(self.running_jobs().get(jid)):
                for x in (jf[:-5] + '.pid',):
                    try: os.remove(x)
                    except OSError: pass
                os.replace(jf, os.path.join(self.queue, 'jobs', os.path.basename(jf)))
                say('job %s was cut off: queued again' % jid)
        while True:
            for pid, ch in list(children.items()):          # (finished windows: reaped)
                if ch.poll() is not None: children.pop(pid)
            live = 0
            for jid, pid in self.running_jobs().items():
                if pid_alive(pid): live += 1; continue
                if pid in children: children.pop(pid).wait()
                jf = os.path.join(self.queue, 'running', jid + '.json')
                if not os.path.exists(os.path.join(self.queue, 'results', jid + '.txt')):
                    self.finish(jid, {'id': jid, 'verdict': 'cancelled', 'platform': PLATFORM,
                                      'error': 'its window was closed before it finished'}, jf)
                    say('job %s: cancelled' % jid)
                else:
                    try: os.remove(os.path.join(self.queue, 'running', jid + '.pid'))
                    except OSError: pass
            jobs = sorted(glob.glob(os.path.join(self.queue, 'jobs', '*.json')), key=os.path.getmtime)
            while jobs and live < self.max_jobs:
                jf = jobs.pop(0); name = os.path.basename(jf)
                jid = os.path.splitext(name)[0]
                if not JOB_ID_RE.match(jid):
                    os.replace(jf, os.path.join(self.queue, 'done', name)); continue
                running = os.path.join(self.queue, 'running', name)
                os.replace(jf, running)
                p = self.start_window(running); children[p.pid] = p
                say('job %s started in its own window' % jid); live += 1
            self.set_status(state='serving', running=sorted(self.running_jobs()), max_jobs=self.max_jobs,
                            parallel=self.parallel)
            time.sleep(5)

def summary(res):
    L = ['A/B job %s - %s' % (res.get('id'), res.get('verdict', '?').upper())]
    if res.get('error'): return '\n'.join(L + ['', res['error']]) + '\n'
    L.append('%s at %s, %s, %s min' % (res.get('ref'), (res.get('commit') or '?')[:12], res.get('platform'), res.get('minutes')))
    for r in res.get('runs', []):
        n = r['native']
        line = '  %-8s native %6d fields%s' % (r['name'], n['fields'], '' if n['complete'] else ' (incomplete)')
        if 'compare' in r:
            c = r['compare']
            line += ' | vs PowerPC (%s natives): %d fields, %d differ' % (r.get('list_size'), c['fields'], c['differences'])
            if c['differences']:
                line += ' (%d isolated, %d persistent; first at field %s)' % (c['isolated'], c['persistent'], c['first'])
        if 'baseline_compare' in r:
            c = r['baseline_compare']; line += ' | vs baseline: %d fields, %d differ' % (c['fields'], c['differences'])
        if r.get('baseline'): line += ' | ' + r['baseline']
        L.append(line)
        for side in ('native', 'orig'):
            s = r.get(side)
            if s and s.get('log_tail'): L += ['    %s run ended early - its log ends:' % side] + ['      ' + x for x in s['log_tail'].splitlines()[-15:]]
    return '\n'.join(L) + '\n'

# ----------------------------------------------------------------------------- the command line
def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('cmd', choices=['serve', 'work', 'run', 'submit', 'cancel', 'wait', 'status'])
    ap.add_argument('arg', nargs='?')
    ap.add_argument('--queue', default=os.path.join(ROOT, '_stage6_coordination', 'ab_queue'))
    ap.add_argument('--work', default=os.path.join(os.path.dirname(ROOT), 'nsmbw_ab_work'))
    ap.add_argument('--data', default=RECOMP, help='the folder with orig/ linked/ ui/ nand/ (the user\'s recomp/)')
    ap.add_argument('--disc', default=os.path.join(ROOT, 'extracted'))
    ap.add_argument('--mod', default=os.path.join(ROOT, 'game', 'mod'))
    ap.add_argument('--parallel', type=int, default=max(1, min(10, (os.cpu_count() or 2) // 2)),
                    help='game runs at once, between all the jobs')
    ap.add_argument('--jobs', type=int, default=3, help='jobs at once, each in a window of its own')
    ap.add_argument('--binary', help='testing: use this game binary instead of building the job\'s branch')
    ap.add_argument('--repo-url')
    ap.add_argument('--ref'); ap.add_argument('--runs'); ap.add_argument('--id'); ap.add_argument('--requester', default='')
    ap.add_argument('--timeout', type=int, default=170)
    a = ap.parse_args()
    q = os.path.abspath(a.queue)
    if a.cmd == 'submit':
        if not a.ref: sys.exit('--ref BRANCH')
        jid = a.id or re.sub(r'[^A-Za-z0-9._-]', '-', a.ref) + '-' + datetime.datetime.now().strftime('%m%d-%H%M%S')
        if not JOB_ID_RE.match(jid): sys.exit('--id: letters, digits, . _ - only')
        for d in ('jobs', 'running'):
            if os.path.exists(os.path.join(q, d, jid + '.json')): sys.exit('job %s is already %s' % (jid, 'queued' if d == 'jobs' else 'running'))
        job = {'ref': a.ref, 'requester': a.requester}
        if a.runs: job['runs'] = a.runs.split(',')
        os.makedirs(os.path.join(q, 'jobs'), exist_ok=True)
        write_json(os.path.join(q, 'jobs', jid + '.json'), job)
        print(jid); return
    if a.cmd == 'cancel':
        jid = a.arg or ''
        if not JOB_ID_RE.match(jid): sys.exit('cancel ID')
        res = {'id': jid, 'verdict': 'cancelled', 'platform': PLATFORM, 'error': 'cancelled with ab_runner.py cancel'}
        queued = os.path.join(q, 'jobs', jid + '.json')
        if os.path.exists(queued):
            os.replace(queued, os.path.join(q, 'done', jid + '.json'))
            write_json(os.path.join(q, 'results', jid + '.json'), res)
            open(os.path.join(q, 'results', jid + '.txt'), 'w', encoding='utf-8').write(summary(res))
            print('job %s: taken out of the queue' % jid); return
        pf = os.path.join(q, 'running', jid + '.pid')
        if os.path.exists(pf):
            pid = int(open(pf).read().strip() or 0)
            write_json(os.path.join(q, 'results', jid + '.json'), res)        # (before the window goes: the
            open(os.path.join(q, 'results', jid + '.txt'), 'w', encoding='utf-8').write(summary(res))  # runner sees a result)
            kill_job_window(pid)
            jf = os.path.join(q, 'running', jid + '.json')
            time.sleep(1)
            if os.path.exists(jf): os.replace(jf, os.path.join(q, 'done', jid + '.json'))
            for x in (pf, os.path.join(q, 'status', jid + '.json')):
                try: os.remove(x)
                except OSError: pass
            print('job %s: cancelled (its window and game runs ended)' % jid); return
        sys.exit('no queued or running job %s' % jid)
    if a.cmd == 'wait':
        p = os.path.join(q, 'results', (a.arg or '') + '.txt'); t0 = time.time()
        while not os.path.exists(p):
            if time.time() - t0 > a.timeout: print('not finished yet'); sys.exit(2)
            time.sleep(5)
        print(open(p, encoding='utf-8').read()); return
    if a.cmd == 'status':
        p = os.path.join(q, 'status.json')
        st = json.load(open(p)) if os.path.exists(p) else {'state': 'not running'}
        if st.get('updated') and time.time() - st['updated'] > 60:
            st['state'] = 'not running (no update for %d min: the runner window may be closed)' % ((time.time() - st['updated']) // 60)
        jobs = []
        for f in glob.glob(os.path.join(q, 'status', '*.json')):
            try: j = json.load(open(f))
            except (OSError, ValueError): continue
            jobs.append({k: j.get(k) for k in ('job', 'ref', 'state', 'runs_done', 'runs_total')})
        st['jobs_running'] = jobs
        st['queued'] = [os.path.basename(f)[:-5] for f in sorted(glob.glob(os.path.join(q, 'jobs', '*.json')), key=os.path.getmtime)]
        for k in ('since', 'updated', 'job', 'ref', 'runs_total', 'runs_done', 'last', 'last_verdict'): st.pop(k, None)
        print(json.dumps(st, indent=1)); return
    r = Runner(a)
    r.passthrough = []
    for k in ('queue', 'work', 'data', 'disc', 'mod', 'parallel', 'jobs', 'binary', 'repo_url'):
        v = getattr(a, k)
        if v not in (None, ''): r.passthrough += ['--' + k.replace('_', '-'), str(os.path.abspath(v) if k in ('queue', 'work', 'data', 'disc', 'mod', 'binary') else v)]
    if a.cmd == 'serve': r.serve()
    elif a.cmd == 'work':
        if not a.arg: sys.exit('work JOBFILE')
        jf = os.path.abspath(a.arg)
        try: r.work_job(jf)
        except Exception as e:                       # (the window itself failed: say so, not "cancelled")
            jid = os.path.splitext(os.path.basename(jf))[0]
            import traceback
            r.finish(jid, {'id': jid, 'verdict': 'error', 'platform': PLATFORM,
                           'error': 'the job window failed: ' + traceback.format_exc()[-3000:]}, jf)
            raise
    else:
        if not a.arg: sys.exit('run JOB.json')
        jid = os.path.splitext(os.path.basename(a.arg))[0]
        r.status_path = os.path.join(q, 'status', jid + '.json')
        with open(a.arg, encoding='utf-8') as f: job = json.load(f)
        try: res = r.run_job(job, jid)
        finally:
            try: os.remove(r.status_path)
            except OSError: pass
        print(summary(res))

if __name__ == '__main__':
    main()
