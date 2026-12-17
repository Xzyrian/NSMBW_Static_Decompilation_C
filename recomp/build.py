#!/usr/bin/env python3
"""Build the game (Windows exe) and put it in ../game - works on Windows, Linux and macOS.

    python build.py            build what changed, then deploy to ../game
    python build.py --clean    recompile everything
    python build.py --jobs 4   limit parallel compiles (default: CPU cores, fewer if memory is short)

Needs Python 3.8+ and zig's compiler as a Python package:  python -m pip install ziglang
(On Windows you can also just double-click build_windows.bat.)

Steps:
 1. generate the C code in out/ from the game (skipped when nothing changed)
 2. compile out/recomp_*.c (slow the first time: ~100 big files; later only what changed)
 3. compile runtime/*.c, link nsmbw.exe
 4. copy it to ../game/nsmbw.exe with what the game needs next to it
"""
import argparse, concurrent.futures, hashlib, os, shutil, subprocess, sys, tempfile, time

ROOT = os.path.dirname(os.path.abspath(__file__))
GAME = os.environ.get('NSMBW_GAME_DIR') or os.path.normpath(os.path.join(ROOT, '..', 'game'))
OBJ = os.path.join(ROOT, 'out', 'objwin')
RUNTIME = ['rt_core', 'rt_bootscreen', 'rt_hw', 'rt_input', 'rt_bind', 'rt_pads', 'rt_ios', 'rt_disc', 'rt_gx', 'rt_gxrender', 'rt_gxthread', 'rt_wiimote', 'rt_remotes', 'rt_net', 'rt_det', 'rt_state', 'rt_profiles', 'rt_si', 'rt_threads',
           'rt_ax', 'rt_hdtex', 'rt_aspect', 'rt_menu', 'rt_gamesetup', 'rt_lyt', 'smb1_physics', 'rt_retro', 'rt_sfx', 'rt_chars', 'rt_charmdl', 'rt_discord', 'rt_dvd', 'rt_vi', 'rt_exi', 'rt_audio', 'rt_os', 'rt_osalarm', 'rt_perf', 'gm_verify', 'gm_c_list', 'gm_f_list', 'gm_f_base', 'gm_f_manager', 'gm_s_state', 'gm_d_base', 'gm_d_actor', 'gm_d_enemy', 'gm_d_enemy_death', 'gm_d_enemy_carry', 'gm_bg', 'gm_m3d', 'gm_m3d_scene', 'gm_m3d_anm', 'gm_m_mtx', 'gm_m_heap', 'gm_m_allocator', 'gm_m_fader', 'gm_d_cc', 'gm_m_2d', 'gm_m_frustum', 'gm_s_lib', 'gm_c_lib', 'gm_m_color', 'gm_d_cd', 'gm_d_rail', 'gm_d_actorcreate', 'gm_d_wipe', 'gm_d_smallscore', 'gm_d_scene', 'gm_d_next', 'gm_d_lytbase', 'gm_d_wm', 'gm_d_stage', 'gm_d_2d', 'gm_d_res', 'gm_d_lytbuild', 'gm_d_lyttextbox', 'gm_d_message', 'gm_d_selectcursor', 'gm_d_util', 'gm_d_misc', 'gm_nw4r_ut', 'gm_egg', 'gm_nw4r_g3d', 'gm_state_ids', 'gm_prologue', 'gm_d_player_base', 'gm_d_player', 'gm_en_enemies', 'gm_d_player_conv', 'gm_eb_boss', 'gm_os', 'gm_ax', 'gm_py_mng', 'gm_mj2d', 'gm_info', 'gm_save_mng', 'gm_nand', 'gm_py_demo', 'gm_game_display', 'gm_fukidashi', 'gm_wm_se', 'gm_wm_connect', 'gm_wm_csvdata', 'gm_wm_demo_actor', 'gm_wm_enemy', 'gm_sc_stage', 'gm_wm_scene', 'gm_wm_effect', 'gm_wm_lib', 'gm_wm_curve', 'gm_wm_obj_actor', 'gm_wm_path', 'gm_wm_map', 'gm_wm_player', 'gm_yoshi_mdl', 'gm_da_wm_player', 'gm_da_wm_map', 'gm_da_wm_subplayer', 'gm_da_wm_objects', 'gm_char_change', 'gm_coin_course', 'gm_file_select', 'gm_menu_windows', 'gm_menu_mode_model', 'gm_menu_multi', 'gm_menu_result', 'gm_menu_select_stock', 'gm_scenes_a', 'gm_scenes_b', 'gm_profile', 'gm_obj_01', 'gm_obj_02', 'gm_en_19', 'gm_en_18', 'gm_en_17', 'gm_en_16', 'gm_en_15', 'gm_en_14', 'gm_en_13', 'gm_en_12', 'gm_en_11', 'gm_da_wm_kinoko', 'gm_da_wm_actors_a', 'gm_en_10', 'gm_da_wm_actors_b', 'gm_da_wm_actors_c', 'gm_obj_03', 'gm_obj_04', 'gm_obj_05', 'gm_obj_06', 'gm_obj_07', 'gm_obj_08', 'gm_obj_09', 'gm_obj_10', 'gm_obj_11', 'gm_obj_12', 'gm_obj_13', 'gm_obj_14', 'gm_obj_15', 'gm_obj_16', 'gm_obj_17', 'gm_obj_18', 'gm_en_01', 'gm_en_02', 'gm_en_03', 'gm_en_04', 'gm_en_05', 'gm_en_06', 'gm_en_07', 'gm_en_08', 'gm_en_09', 'gm_boss_01', 'gm_boss_02', 'gm_boss_03', 'gm_boss_04', 'gm_boss_05', 'gm_pl_base', 'gm_d_acpy', 'gm_d_bg', 'gm_leftovers', 'gm_d_boot', 'gm_d_layout_1', 'gm_d_layout_2', 'gm_d_player_parts', 'gm_d_course_flow', 'gm_d_bg_collision', 'gm_d_yoshi', 'gm_actor_core', 'gm_d_enemy_core', 'gm_en_base_1', 'gm_ead_lib', 'gm_snd', 'gm_d_sys', 'gm_egg_core', 'gm_nw4r_g3d_core', 'gm_nw4r_lyt_ef', 'gm_nw4r_snd_core', 'gm_nw4r_ut_math', 'gm_d_actors_ice', 'gm_en_base_2', 'gm_en_base_3', 'gm_d_enemy_boss_effects', 'gm_d_koopalings', 'gm_d_level_mech', 'rt_plat_win']
ZCC = [sys.executable, '-m', 'ziglang', 'cc', '-target', 'x86_64-windows-gnu']
FLAGS = ['-std=gnu11', '-O2', '-fno-stack-protector', '-march=x86_64_v3', '-ffp-contract=off', '-w', '-Iruntime', '-Iout']
# the runtime (not the generated game code) also gets line tables: its functions, static ones
# included, are then in nsmbw.pdb, and tools/pdb_syms.py turns them into game\nsmbw.syms - the
# names the sampling profiler writes into nsmbw_profile.txt (rt_plat_win.c). No effect on the code.
RT_FLAGS = ['-gline-tables-only']


def say(msg): print(msg, flush=True)


def fail(msg):
    say('\nBUILD FAILED: ' + msg)
    sys.exit(1)


def check_zig():
    try:
        subprocess.run(ZCC[:3] + ['version'], check=True, capture_output=True, cwd=ROOT)
    except (subprocess.CalledProcessError, FileNotFoundError):
        fail('zig is not installed for this Python. Run:\n    "%s" -m pip install ziglang' % sys.executable)


def generate():
    """tools/gen.sh in Python: regenerate out/ when an input changed"""
    inputs = ['tools/recomp.py', 'runtime/hle_funcs.txt', 'orig/main.dol', 'linked/manifest.json', 'config/symbols.txt']
    for d in sorted(os.listdir(os.path.join(ROOT, 'linked'))):
        if d.endswith('NP.bin'): inputs.append('linked/' + d)
    for d in sorted(os.listdir(os.path.join(ROOT, 'config'))):
        if d.startswith('d_') and d.endswith('NP'): inputs.append('config/%s/symbols.txt' % d)
    h = hashlib.md5()
    for f in inputs:
        p = os.path.join(ROOT, f)
        if os.path.exists(p):
            with open(p, 'rb') as fh: h.update(fh.read())
    stamp = h.hexdigest()
    sp = os.path.join(ROOT, 'out', '.gen_stamp_py')
    if os.path.exists(sp) and open(sp).read().strip() == stamp and os.path.exists(os.path.join(ROOT, 'out', 'recomp_table.c')):
        say('[1/4] generated code is up to date')
        return
    say('[1/4] generating C code (about a minute)...')
    os.makedirs(os.path.join(ROOT, 'out'), exist_ok=True)
    r = subprocess.run([sys.executable, 'tools/recomp.py'], cwd=ROOT, capture_output=True, text=True, encoding='utf-8', errors='replace')
    if r.returncode: fail('tools/recomp.py:\n%s%s' % (r.stdout[-2000:], r.stderr[-2000:]))
    open(sp, 'w').write(stamp)


def compile_one(src, obj):
    r = subprocess.run(ZCC + FLAGS + (RT_FLAGS if src.startswith('runtime') else []) + ['-c', src, '-o', obj], cwd=ROOT, capture_output=True, text=True, encoding='utf-8', errors='replace')
    if r.returncode:
        if os.path.exists(obj): os.remove(obj)
        return src, r.stderr[-3000:]
    return src, None


def compile_all(srcs, jobs, label, deps):
    """compile what is older than its source or than deps (the newest header those sources include)"""
    todo = []
    for src in srcs:
        obj = os.path.join(OBJ, os.path.basename(src)[:-2] + ('.c.o' if 'recomp_' in src else '.o'))
        if os.path.exists(obj) and os.path.getmtime(obj) >= max(os.path.getmtime(src), deps): continue
        todo.append((src, obj))
    if not todo:
        say('%s: up to date' % label)
        return
    say('%s: compiling %d file(s) on %d core(s)%s' % (label, len(todo), jobs, ' - the first build takes a while' if len(todo) > 20 else ''))
    t0, done = time.time(), 0
    with concurrent.futures.ThreadPoolExecutor(jobs) as ex:
        for src, err in ex.map(lambda t: compile_one(*t), todo):
            done += 1
            if err: fail('%s:\n%s' % (src, err))
            say('    [%d/%d] %s (%.0f s)' % (done, len(todo), os.path.basename(src), time.time() - t0))


def write_over(src, dst):
    """copy into place without renaming (renames over a shared folder leave .fuse_hidden files)"""
    with open(src, 'rb') as a, open(dst, 'wb') as b: shutil.copyfileobj(a, b)


def same(a, b):
    return os.path.exists(b) and os.path.getsize(a) == os.path.getsize(b) and open(a, 'rb').read() == open(b, 'rb').read()


def deploy_sdl():
    """SDL2.dll for controllers (runtime/rt_pads.c) and its licence, beside the game"""
    sys.path.insert(0, os.path.join(ROOT, 'tools'))
    import fetch_sdl
    try: dll = fetch_sdl.fetch()
    except (OSError, ValueError) as e:
        say('    SDL2.dll: %s' % e)
        say('    (no controllers without it; the rest of the game works - build again to retry)')
        return
    for s, name in ((dll, 'SDL2.dll'), (os.path.join(ROOT, 'third_party', 'SDL2', 'LICENSE.txt'), 'SDL2-LICENSE.txt')):
        d = os.path.join(GAME, name)
        if same(s, d): continue
        try: write_over(s, d)
        except PermissionError: say('    game\\%s is in use (game running?) - close the game and build again for the new one' % name)


def deploy(exe):
    say('[4/4] deploying to %s' % GAME)
    for d in ['', 'orig', 'nand', 'mod', 'ui']: os.makedirs(os.path.join(GAME, d), exist_ok=True)
    try:
        write_over(exe, os.path.join(GAME, 'nsmbw.exe'))
        say('    game\\nsmbw.exe updated')
    except PermissionError:
        alt = os.path.join(GAME, 'nsmbw_new.exe')
        write_over(exe, alt)
        say('    game\\nsmbw.exe is in use (game running?) - wrote game\\nsmbw_new.exe instead; close the game and rename it')
    for src in ('orig/main.dol', 'shaderkeys_base.bin'):   # (shaderkeys_base.bin: shipped TEV configurations, compiled at start-up - rt_gxgl.inc)
        s, d = os.path.join(ROOT, src), os.path.join(GAME, src)
        if os.path.exists(s) and not same(s, d): write_over(s, d)
    deploy_sdl()
    # character models / portraits from the mods in game\mod (zips, the 8-player archive): extracted
    # when one is newer, or Toadette's files aren't there yet
    md = os.path.join(GAME, 'mod')
    zips = [os.path.join(md, f) for f in os.listdir(md) if f.lower().endswith('.zip') or f.lower() == 'nsmbw-8p.arc']
    stamp = os.path.join(md, 'characters', '.imported')
    toadette_missing = os.path.exists(os.path.join(md, 'nsmbw-8p.arc')) and not os.path.exists(os.path.join(md, 'characters', 'toadette', 'model.brres'))
    if zips and (toadette_missing or not os.path.exists(stamp) or max(os.path.getmtime(z) for z in zips) > os.path.getmtime(stamp)):
        if subprocess.run([sys.executable, 'tools/import_char_mods.py', '--game', GAME], cwd=ROOT).returncode:
            say('    (character mods: import failed - see above)')
        os.makedirs(os.path.dirname(stamp), exist_ok=True); open(stamp, 'w').close()
    for dp, _, fs in os.walk(os.path.join(ROOT, 'ui')):          # ui/ with subfolders (retro sprite sheets...)
        if os.sep + 'guide' in dp: continue
        for f in fs:
            if not f.endswith(('.png', '.json', '.wav')): continue
            s = os.path.join(dp, f); d = os.path.join(GAME, os.path.relpath(s, ROOT))
            os.makedirs(os.path.dirname(d), exist_ok=True)
            if same(s, d): continue
            if os.path.exists(d) and os.path.getmtime(d) > os.path.getmtime(s):   # edited in game\ui: keep it
                say('    kept game\\%s (newer than recomp\\%s - copy it there to keep it for good)' % (os.path.relpath(d, GAME), os.path.relpath(s, ROOT)))
                continue
            write_over(s, d)
    if not os.path.exists(os.path.join(GAME, 'nand', 'shared2', 'sys', 'SYSCONF')):     # console settings, once
        subprocess.run([sys.executable, 'tools/make_nand.py', '--out', os.path.join(GAME, 'nand')], check=True, cwd=ROOT)
    disc = os.path.join(GAME, 'disc')
    ext = os.path.normpath(os.path.join(ROOT, '..', 'extracted'))
    if not os.path.exists(os.path.join(disc, 'sys', 'main.dol')) and os.path.isdir(os.path.join(ext, 'sys')):
        say('    copying the extracted disc into game\\disc (one time)')
        for d in ['sys', 'files']: shutil.copytree(os.path.join(ext, d), os.path.join(disc, d), dirs_exist_ok=True)


newest_header = 0


def ram_gb():
    try:
        if os.name == 'nt':
            import ctypes
            class MS(ctypes.Structure):
                _fields_ = [('len', ctypes.c_ulong), ('load', ctypes.c_ulong), ('total', ctypes.c_ulonglong), ('avail', ctypes.c_ulonglong),
                            ('tp', ctypes.c_ulonglong), ('ap', ctypes.c_ulonglong), ('tv', ctypes.c_ulonglong), ('av', ctypes.c_ulonglong), ('x', ctypes.c_ulonglong)]
            m = MS(); m.len = ctypes.sizeof(MS)
            ctypes.windll.kernel32.GlobalMemoryStatusEx(ctypes.byref(m))
            return m.total / 2**30
        return os.sysconf('SC_PAGE_SIZE') * os.sysconf('SC_PHYS_PAGES') / 2**30
    except Exception:
        return 8.0


def default_jobs():
    """all cores, but the big generated files take up to ~1.3 GB each to compile"""
    return max(1, min(os.cpu_count() or 4, int(ram_gb() / 1.6)))


def version_ok(v):
    parts = v.split('.')
    return 1 <= len(parts) <= 4 and all(p.isdigit() and len(p) <= 4 for p in parts)


def set_version(v):
    if not version_ok(v): fail('"%s" is not a version number (like 0.2.0)' % v)
    with open(os.path.join(ROOT, 'VERSION'), 'w') as f: f.write(v + '\n')
    say('version set to %s' % v)


def version_tuple(v):
    nums = [int(x) for x in v.split('.')] if version_ok(v) else [0]
    while len(nums) < 3: nums.append(0)
    return tuple(nums)


def next_patch(v):
    """0.1.102 -> 0.1.103 (a shorter number gets its patch part: 0.2 -> 0.2.1)"""
    nums = list(version_tuple(v))
    return '.'.join(map(str, nums[:-1] + [nums[-1] + 1]))


def current_version():
    p = os.path.join(ROOT, 'VERSION')
    v = open(p).read().strip() if os.path.exists(p) else ''
    return v if version_ok(v) else '0.0.0'


def players_version():
    """the version in the update server's latest.txt - what players have now ('' = not set up,
    not reachable, or nothing published yet)"""
    try:
        sys.path.insert(0, os.path.join(ROOT, 'tools'))
        import publish_update, urllib.request
        base = publish_update.server_folder()
        if not base: return ''
        req = urllib.request.Request(base + 'latest.txt', headers={'User-Agent': 'nsmbw-build/1'})
        with urllib.request.urlopen(req, timeout=SERVER_TIMEOUT_S) as r:
            for line in r.read().decode('utf-8', 'replace').splitlines():
                if line.startswith('version '):
                    v = line[8:].strip()
                    return v if version_ok(v) else ''
    except Exception:
        pass
    return ''


# ------------------------------------------------------------------ the automatic version number
# build_windows.bat (--auto-version): a build of code that changed since the last build gets the
# next patch number after the higher of VERSION and the players' version; a rebuild of the same
# code keeps its number. "The code" is everything that goes into what players download: the
# fingerprint below. out/version_stamp.txt remembers "<version> <fingerprint>" of the last choice
# (out/ is never committed). By hand: --version X (or edit VERSION), or --ask-version to be asked.
SERVER_TIMEOUT_S = 4
VERSION_STAMP = os.path.join(ROOT, 'out', 'version_stamp.txt')
FINGERPRINT_DIRS = ['runtime', 'ui', 'config']             # (recursively)
FINGERPRINT_FILES = ['tools/recomp.py', 'orig/main.dol', 'linked/manifest.json', 'shaderkeys_base.bin',
                     'update_url.txt', 'update_key.pub', 'discord_app_id.txt', 'build.py', 'tools/fetch_sdl.py']


def source_fingerprint():
    """SHA-256 of the files the build is made from (line ends ignored: a checkout with CRLF and
    one with LF are the same code)"""
    files = set(FINGERPRINT_FILES)
    if os.path.isdir(os.path.join(ROOT, 'linked')):
        files.update('linked/' + f for f in os.listdir(os.path.join(ROOT, 'linked')) if f.endswith('NP.bin'))
    for d in FINGERPRINT_DIRS:
        for top, dirs, names in os.walk(os.path.join(ROOT, d)):
            dirs[:] = [x for x in dirs if x != '__pycache__']
            files.update(os.path.relpath(os.path.join(top, n), ROOT).replace(os.sep, '/') for n in names if not n.endswith('.pyc'))
    h = hashlib.sha256()
    for rel in sorted(files):
        p = os.path.join(ROOT, rel)
        if not os.path.isfile(p): continue
        with open(p, 'rb') as fh: data = fh.read()
        h.update(rel.encode('utf-8') + b'\0' + data.replace(b'\r\n', b'\n') + b'\0')
    return h.hexdigest()


def read_stamp():
    try:
        v, fp = open(VERSION_STAMP).read().split()[:2]
        return v, fp
    except (OSError, ValueError):
        return '', ''


def write_stamp(v, fp):
    os.makedirs(os.path.dirname(VERSION_STAMP), exist_ok=True)
    with open(VERSION_STAMP, 'w') as f: f.write('%s %s\n' % (v, fp))


def auto_version():
    """build_windows.bat: pick the version number of this build by itself (rules above)"""
    cur, players = current_version(), players_version()
    fp = source_fingerprint()
    st_ver, st_fp = read_stamp()
    have = ('   (players have %s)' % players) if players else ''
    if st_fp == fp and st_ver == cur:
        say('\nVersion of this build: %s - the same code as the last build%s' % (cur, have))
        return
    hand_set = st_ver != cur                                  # (VERSION changed since the last automatic choice)
    if hand_set and (not players or version_tuple(cur) > version_tuple(players)):
        v, why = cur, 'VERSION was set by hand - kept'
    else:
        base = cur if not players or version_tuple(cur) >= version_tuple(players) else players
        v, why = next_patch(base), 'the code changed since %s' % base
    if v != cur: set_version(v)
    write_stamp(v, fp)
    say('\nVersion of this build: %s (automatic: %s)%s' % (v, why, have))
    say('  To choose it yourself: build_windows.bat --version 0.2.0  (or --ask-version)')


def ask_version():
    """--ask-version: the version number for this build (Enter keeps it, + the next one)"""
    if not sys.stdin.isatty(): return
    cur, server = current_version(), players_version()
    nxt = next_patch(cur)
    say('\nVersion of this build: %s%s' % (cur, ('   (players have %s)' % server) if server else ''))
    while True:
        v = input('  Enter = keep %s,  + = %s,  or type a version: ' % (cur, nxt)).strip()
        if not v: return
        if v == '+': v = nxt
        if version_ok(v): break
        say('  "%s" is not a version number (like 0.2.0)' % v)
    if v != cur: set_version(v)
    write_stamp(v, source_fingerprint())


def main():
    global newest_header
    ap = argparse.ArgumentParser(description='Build nsmbw.exe and deploy it to ../game')
    ap.add_argument('--jobs', '-j', type=int, default=0, help='parallel compiles (default: cores, limited by memory)')
    ap.add_argument('--clean', action='store_true', help='recompile everything')
    ap.add_argument('--no-deploy', action='store_true', help='only build (exe left in out/nsmbw.exe)')
    ap.add_argument('--publish', action='store_true', help='then publish it as an update (tools/publish_update.py; raise VERSION first)')
    ap.add_argument('--notes', default='', help='with --publish: what changed (\\n breaks a line; shown when the game asks to update)')
    ap.add_argument('--ask-publish', action='store_true', help='after building, offer to publish when VERSION is higher than the server\'s (build_windows.bat)')
    ap.add_argument('--ask-version', action='store_true', help='before building, ask for the version number (Enter keeps it, + the next one)')
    ap.add_argument('--auto-version', action='store_true', help='before building, pick the version number by itself: the next patch number when the code changed (build_windows.bat)')
    ap.add_argument('--version', default='', help='set the version number (written to VERSION) before building')
    a = ap.parse_args()
    os.chdir(ROOT)
    if a.version:                                           # (by hand wins over --ask-version / --auto-version)
        set_version(a.version); write_stamp(a.version, source_fingerprint())   # (an automatic build of this code keeps it)
    elif a.ask_version: ask_version()
    elif a.auto_version: auto_version()
    if a.jobs <= 0: a.jobs = default_jobs()
    t0 = time.time()
    check_zig()
    generate()
    if a.clean and os.path.isdir(OBJ): shutil.rmtree(OBJ)
    os.makedirs(OBJ, exist_ok=True)
    sys.path.insert(0, os.path.join(ROOT, 'tools'))
    import version_header                                         # out/rt_version.h: VERSION, update server + key
    ver = version_header.write()
    url = version_header.first_line('update_url.txt'); key = version_header.first_line('update_key.pub')
    say('    version %s - updates %s' % (ver, 'from ' + url.split('?')[0] if url and key else
        'OFF in this build (%s)' % ' and '.join(x for x, ok in (('no recomp\\update_url.txt', url), ('no update key: python tools/publish_update.py keygen', key)) if not ok)))
    rt = os.path.join(ROOT, 'runtime')
    newest_header = max(os.path.getmtime(os.path.join(rt, f)) for f in os.listdir(rt) if f.endswith(('.h', '.inc')))
    newest_header = max(newest_header, os.path.getmtime(os.path.join(ROOT, 'out', 'recomp_funcs.h')),
                        os.path.getmtime(os.path.join(ROOT, 'out', 'rt_version.h')))
    recomp = sorted('out/' + f for f in os.listdir('out') if f.startswith('recomp_') and f.endswith('.c'))
    # the game code includes out/recomp_funcs.h, which includes runtime/ppc_context.h (the PPC
    # instruction helpers): a change there has to reach every chunk, not only the runtime
    game_deps = max(os.path.getmtime(os.path.join(ROOT, 'out', 'recomp_funcs.h')), os.path.getmtime(os.path.join(rt, 'ppc_context.h')))
    compile_all(recomp, a.jobs, '[2/4] game code', game_deps)
    rtflags = os.path.join(OBJ, '.rtflags')                 # (runtime flags changed: the runtime once more)
    if not os.path.exists(rtflags) or open(rtflags).read() != ' '.join(RT_FLAGS): newest_header = time.time()
    compile_all(['runtime/%s.c' % f for f in RUNTIME], a.jobs, '[3/4] runtime', newest_header)
    open(rtflags, 'w').write(' '.join(RT_FLAGS))
    say('    linking...')
    tmp = tempfile.mkdtemp(prefix='nsmbw_build_')
    exe = os.path.join(tmp, 'nsmbw.exe')
    objs = [os.path.join(OBJ, os.path.basename(s)[:-2] + '.c.o') for s in recomp] + [os.path.join(OBJ, f + '.o') for f in RUNTIME]
    # (only the objects of today's sources: not those of removed runtime files or of generated
    #  chunks an earlier, bigger generation had)
    r = subprocess.run(ZCC + objs + ['runtime/nsmbw.rc', '-o', exe, '-luser32', '-lgdi32', '-lwinmm', '-lws2_32', '-lwinhttp', '-Wl,--stack,67108864',
                        # fixed load address, no ASLR: save states hold code addresses (rt_state.c)
                        '-Wl,--image-base,0x140000000', '-Wl,--no-dynamicbase',
                        '-g'],                        # (nsmbw.pdb beside it: the function names, below)
                       cwd=ROOT, capture_output=True, text=True, encoding='utf-8', errors='replace')
    if r.returncode: fail('link:\n' + r.stderr[-3000:])
    syms = os.path.join(tmp, 'nsmbw.syms')                  # function names for the profiler (tools/pdb_syms.py)
    pdb = os.path.join(tmp, 'nsmbw.pdb')
    if os.path.exists(pdb):
        r = subprocess.run([sys.executable, 'tools/pdb_syms.py', exe, pdb, syms], cwd=ROOT, capture_output=True, text=True, encoding='utf-8', errors='replace')
        if r.returncode: say('    (function names for the profiler: failed - %s)' % r.stderr.strip()[-300:])
    if a.no_deploy:
        write_over(exe, os.path.join(ROOT, 'out', 'nsmbw.exe'))
        if os.path.exists(syms): write_over(syms, os.path.join(ROOT, 'out', 'nsmbw.syms'))
        say('built out\\nsmbw.exe')
    else:
        deploy(exe)
        if os.path.exists(syms):                             # (the names belong to this exe: deployed with it)
            write_over(syms, os.path.join(GAME, 'nsmbw.syms'))
    shutil.rmtree(tmp, ignore_errors=True)
    if (a.publish or a.ask_publish) and not a.no_deploy:
        if a.publish: say('\npublishing version %s...' % ver)
        cmd = [sys.executable, 'tools/publish_update.py', 'publish', '--game', GAME] + ([] if a.publish else ['--ask'])
        if a.notes: cmd += ['--notes', a.notes]
        if subprocess.run(cmd, cwd=ROOT).returncode: fail('publishing failed (see above) - the build itself is fine')
    elif a.publish: fail('--publish publishes the game folder: leave out --no-deploy')
    say('\ndone in %.0f s' % (time.time() - t0))


if __name__ == '__main__':
    main()
