#!/usr/bin/env python3
"""dol_scope.py - the survey of the main program's remaining game code (HANDOFF_dol-scope.md).

Prints, from the tree and out/ (run tools/gen.sh first):
  - every function of the main program in 0x80004000-0x801A0000 with its status: native (stage 6),
    transliterated (track B instance 1, or the scripted conversions gm_d_player_conv.c /
    gm_bg_scroll.c / gm_pf_family.c / gm_d_player*.c), a generated state-ID template copy
    (gm_state_ids.c), hooked by the port (rt_*.c), or recompiled only - from runtime/hle_funcs.txt's
    section headers;
  - the regions (the game's code, EAD's libraries, the HOME Menu library, the game's sound, the
    RVL SDK) and which are in scope;
  - the units: functions grouped between known unit boundaries - NSMBW-Decomp's slices
    (tools/decomp_slices/wiimj2d.json, ported to this build with tools/versions-nsmbw.txt), the
    static initialisers in .ctors (each unit's last function), the profiles built in the DOL (each
    unit's first) - labelled by the class names in the StateID strings, the vtables and the named
    symbols the unit's functions use;
  - per unit and per proposed row: sizes, jump tables, floating point, the biggest function, the
    callers from outside, and (with --reach) which inputs reach it;
  - the proposed rows (ROWS below) in ASSIGNMENTS.md's table format.

Reach (--reach name=file ...): coverage dumps ("ADDRESS COUNT" per function entered) from a
coverage build (tools/coverage/build_cov.sh: every recompiled function's entry counts, and every
call into an hle_ function) run with RT_GM_VERIFY=orig and RT_COVERAGE_OUT=<file>.

Usage: python3 tools/dol_scope.py [--units] [--rows] [--table] [--reach NAME=FILE ...]
       [--slices PATH]   (default: everything but --table, which prints the rows for ASSIGNMENTS.md)
"""
import argparse, bisect, collections, glob, json, os, re, struct, sys

HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
from nsmbw_versions import VersionMap

LO, HI = 0x80004000, 0x801A0000
# the regions of 0x80004000-0x801A0000 (this build's addresses) - how they were found: the HANDOFF
REGIONS = [
    (0x80004000, 0x80006780, 'init',   False, '.init: the start-up code and the runtime (memcpy, __start) - library'),
    (0x80006780, 0x8015F130, 'game',   True,  "dol/bases: the game's own code (actors, managers, layouts, scenes)"),
    (0x8015F130, 0x80171400, 'eadlib', True,  "sLib / cLib / framework (f_) / mLib (m_): the game's own framework, EAD's libraries"),
    (0x80171400, 0x80194950, 'hbm',    False, 'the HOME Button Menu library (homebutton, nw4hbm, its sound): Nintendo SDK - out of scope'),
    (0x80194950, 0x8019F0B0, 'snd',    True,  "the game's sound classes (SndAudioMgr, SndObjct*, SndSceneMgr, NMSndObjectBase, Snd2DCalc)"),
    (0x8019F0B0, 0x801A0000, 'sdk',    False, 'the RVL SDK (AI, ARC ...; continues past 0x801A0000) - out of scope'),
]
CTORS = (0x802ED9E0, 0x2E0)                        # .ctors: the static initialisers
DATA = (0x802FE3A0, 0x802FE3A0 + 0x532A0)           # .data
PROFILE_LIST = 0x8076B0D8 - 596 * 4                 # d_profileNP's profile list (AC_BG_WATER = 596)
PROFILE_NAMES = 0x80320840                          # dProf_getName's table

# The rows that already exist in ASSIGNMENTS.md ("The main program (DOL)"), as functions: listed
# here so the survey counts them, never proposed again. dol-bg's 0x80076800-0x80084000 as functions
# is fn_80076BB0 .. fn_80083FC0 (which ends at 0x80084683); fn_800768D0 before it is dBc_c's.
EXISTING = [
    ('dol-player-base', 'daPlBase_c', [(0x800460D0, 0x8005B3A0)]),
    ('dol-player', 'dAcPy_c', [(0x80126510, 0x8014A6F0)]),
    ('dol-bg', 'dBg_c / dBg_ctr_c', [(0x80076BB0, 0x80084690)]),
]
# The proposed rows: name, the classes / units, [(lo, hi), ...] (this build's addresses, unit
# boundaries). Every in-scope function to do is in exactly one row (checked below). Listed in the
# suggested order (ROW_ORDER below; the reasons are in HANDOFF_dol-scope.md).
_ROWS = [
    ('dol-player-parts', "the player's parts: dPyMdlMng_c / dPyMdlBase_c / dMarioMdl_c (the models), dPc_c, dPyEffectMng_c, dPosGoAndComeExeFrm_c (dPlayerOrchestra_c), dPropelParts_c / dQuake_c, StageActorLight, dPlayerInput_c (d_ac_py_key), the HIO tables, daPyMng_c (rest), PLAYER_ICE",
     [(0x8005D7C0, 0x800613B0), (0x800CA060, 0x800CD1A0), (0x800D0910, 0x800D90C0), (0x8014A6F0, 0x8014B2C0)]),
    ('dol-yoshi', "daYoshi_c (YOSHI), the player's fireballs and iceballs (daFireBall_Base_c, PL_FIREBALL, ICEBALL)",
     [(0x80040920, 0x80041860), (0x8011A410, 0x8011B500), (0x801232B0, 0x80124C00), (0x8014B2C0, 0x801546C0)]),
    ('dol-bg-collision', "collision and the rest of the background: dBc_c / collisionMgr_c (the actors against the background), StandOnTopCollider, dCc_c (rest), dRail_c (rest); after dol-bg's range: the rest of the dBg_ctr_c / dBgParameter_c unit, m3d::capture_c and the background renderers, the stage camera's unit (EGG::LookAtCamera, by use), BG_GM",
     [(0x8006CF40, 0x80076BB0), (0x80043430, 0x80044940), (0x8008C200, 0x8008DED0), (0x800D90C0, 0x800D9760),
      (0x80084690, 0x8008C200), (0x801546C0, 0x80156EA0)]),
    ('dol-course-flow', 'the course flow: dStageTimer_c (the course timer) and dFlagMgr_c, dScoreMng_c, dGoalManager_c (GOAL_MANAGER), dGameCom, Pausewindow_c (PAUSEWINDOW), dScene_c / dNext_c (rest), dInfo_c (rest), dReplayPlay_c',
     [(0x800B2C30, 0x800B58C0), (0x800BAAC0, 0x800BBD10), (0x800CFBF0, 0x800D0610), (0x800DD770, 0x800DE940),
      (0x800E19B0, 0x800E45F0), (0x8010AF40, 0x8010C020), (0x8015A340, 0x8015B930)]),
    ('dol-en-base-1', 'the enemy base classes in the DOL (1/3): daBossDemo_c, daBullet_c, the giant skewer base (by use), daEnBlockMain_c, daEnBrosBase_c, daEnCarry_c, the balloon-coin base (by use)',
     [(0x8001CBB0, 0x800281C0)]),
    ('dol-en-base-2', 'the enemy base classes (2/3): daEnDfpakkun_c, daEnDoor_c, daEnDpakkun_c / daEnDpakkunBase_c, daEnJimenPakkunBase_c, daEnKuriboBase_c, daEnLkuriboBase_c',
     [(0x800281C0, 0x80035320)]),
    ('dol-en-base-3', 'the enemy and object base classes (3/3): daEnNetNoko_c, daEnObjCoinBlock_c, daEnShell_c, daEnSuperBigPile_c, daEnTogezoBase_c, daLiftDownOnBase_c, daNetEnemy_c, the pipe base (by use)',
     [(0x80035320, 0x80040920), (0x80041860, 0x80043430), (0x80044940, 0x800460D0)]),
    ('dol-actor-core', 'the actor core: daLightBase_c, daRotObjsBase_c, daSpinChildBase_c; dActor_c / dStageActor_c (rest), dActorGroupIdMng_c, dActorMng_c, dActorState_c / dActorMultiState_c, dAudio / dHeapAllocator_c / dAttention_c, dBase_c / dBaseActor_c (rest); dCourse_c (rest), dDvd / dDvdLoader_c, dDylink (rest)',
     [(0x800613B0, 0x8006CF40), (0x8008DED0, 0x8008F920)]),
    ('dol-enemy-core', 'dEn_c (rest: d_enemy, the death, the states), dEnBoss_c, dEnemyCarry_c, dEnCombo_c, dEnemyMng_c, dEnBoyoMng_c',
     [(0x80094E80, 0x8009ACA0), (0x8009E670, 0x800A2870), (0x800A70B0, 0x800A8710)]),
    ('dol-enemy-boss-effects', 'dEnBossKoopaJrBase_c, dEnJrClownBase_c; the effects: dEf, dEffectBreakMgr_c, dEffActorMng_c, EffectManager_c, BGGMEffectRenderer',
     [(0x8009ACA0, 0x8009E670), (0x800A2870, 0x800A70B0), (0x8008F920, 0x80094E80)]),
    ('dol-koopalings', "dEnTorideKokoopa_c (the tower Koopalings' base) and the other units of 0x800A8710-0x800B03DF (by use), dIggyWanKusari_c, dWanKusari_c (the chain chomps' chains)",
     [(0x800A8710, 0x800B03E0), (0x800B9050, 0x800BAAC0), (0x800E8300, 0x800EA540)]),
    ('dol-level-mech', "the courses' mechanisms: dLineMng_c (the line lifts and the lift-up-down), the mushroom-platform unit at 0x800BBD10 (by use), dWaterManager_c",
     [(0x800BBD10, 0x800C8950), (0x800EA540, 0x800F1920)]),
    ('dol-actors-ice', "the DOL's actors: daIce_c (ICE_ACTOR), daEnemyIce_c (ENEMY_ICE), freezeMgr_c / dIceMng_c, daEnEatCoin_c, daEnHatenaBalloon_c, FAR_BG, LASTACTOR, MASK (dCircleLightMask_c)",
     [(0x800B8440, 0x800B9050), (0x8010F860, 0x8011A410), (0x8011B500, 0x801232B0), (0x80124C00, 0x80126510)]),
    ('dol-sys', "the systems: dRemoconMng_c (the Wii Remotes' connection and extensions), dFader_c / dFontMng_c, dGameKey_c / dGraph_c, LytBase_c (rest), dMaskMng, dMdActor, dMessage_c (rest), the save block, dPad, dRes_c / dResMng_c (rest), dSaveMng_c (rest), dSys_c (rest), TagProcessor_c, the frame counter",
     [(0x800B03E0, 0x800B14E0), (0x800B58C0, 0x800B8440), (0x800C8950, 0x800CA060), (0x800CD1A0, 0x800CEC10),
      (0x800D0610, 0x800D0910), (0x800D9760, 0x800DD770), (0x800DE940, 0x800E19B0), (0x800E45F0, 0x800E8300)]),
    ('dol-layout-1', "the DOL's 2D: d2d (rest), the m3d proc unit at 0x8000D740 (by use), dCourseSelectGuide_c, TileRenderer, dSmallScore_c (rest)",
     [(0x80006780, 0x80015D60)]),
    ('dol-layout-2', 'the warnings: dWarningBattery_c / ErrorInfo_c / Nunchuk_c / Other_c / YoKo_c and dWarningManager_c (WARNING_MANAGER), the wipes (rest), dSmallScoreManager_c (rest), WII_STRAP, CURSOR',
     [(0x80015D60, 0x8001CBB0), (0x8010C020, 0x8010F860)]),
    ('dol-boot', "dScBoot_c (BOOT), dReset::Manage_c / dDvdErr_c / dRomFontMgr_c, dHbm::Manage_c (the HOME Menu's driver), m3d::anmChr_c's unit at 0x800F1920 (by use), dWmActor_c (rest), dfukidashiManager_c (rest)",
     [(0x800F1920, 0x800F2AF0), (0x80106DD0, 0x8010AF40), (0x80156EA0, 0x801576E0), (0x8015B930, 0x8015F130)]),
    ('dol-lib', "EAD's libraries (what is not native yet): sLib, cLib, the framework (fBase_c ...), m2d, m3d, mAllocator_c, mDvd, mEf (the effects), mMtx, mPad, mVideo, mVec ...",
     [(0x8015F130, 0x80171400)]),
    ('dol-sound', "the game's sound: SndAudioMgr, SndSceneMgr, SndObjctPly / SndObjctEmy / SndObjctCmn*, NMSndObjectBase, Snd2DCalc",
     [(0x80194950, 0x8019F0B0)]),
    # (not a new row: the functions left in finished units, for the existing stage6/leftovers row)
    ('leftovers', "add to the existing stage6/leftovers row: dScStage_c's getLoopPosX (older) and setNextScene (hooked by rt_lyt.c: a native goes under the hook), dWmLib's two 4-byte stubs fn_800FA61C / fn_800FA620",
     [(0x800FA61C, 0x800FA624), (0x80101AA0, 0x80101AA4), (0x80102260, 0x80102264)]),
]
ROW_ORDER = ['dol-player-parts', 'dol-course-flow', 'dol-bg-collision', 'dol-yoshi', 'dol-actor-core',
             'dol-enemy-core', 'dol-sys', 'dol-lib', 'dol-sound', 'dol-en-base-1', 'dol-en-base-2',
             'dol-en-base-3', 'dol-enemy-boss-effects', 'dol-actors-ice', 'dol-level-mech',
             'dol-koopalings', 'dol-layout-1', 'dol-layout-2', 'dol-boot', 'leftovers']
ROWS = sorted(_ROWS, key=lambda r: ROW_ORDER.index(r[0]))

# --- the recompiled output --------------------------------------------------------------------
def load_funcs():
    t = open(os.path.join(ROOT, 'out', 'recomp_table.c')).read()
    t = t[t.index('ppc_func_names'):]
    return [(int(a, 16), int(s, 16), n) for a, s, n in re.findall(r'\{ 0x([0-9A-F]{8})u, 0x([0-9A-F]+)u, "([^"]*)" \}', t)]

HDR = re.compile(r'^/\* (\S+) @ ([0-9A-F]{8}) size (0x[0-9a-f]+) \*/$', re.M)
LIS = re.compile(r'ctx->r\[(\d+)\] = \(uint32_t\)\(0 \+ (0x[0-9A-F]{8})u\);')
ADD = re.compile(r'ctx->r\[(\d+)\] = \(uint32_t\)\(ctx->r\[(\d+)\] \+ (-?\d+)\);')
MEM = re.compile(r'\(uint32_t\)\(ctx->r\[(\d+)\] \+ (-?\d+)\)')
WR = re.compile(r'\s*ctx->r\[(\d+)\] =')
CALL = re.compile(r'\b(?:hle_|orig_)?([A-Za-z_][A-Za-z0-9_]*)\(ctx, base\)')

def load_bodies(byname):
    """per function: callees, jump tables, floating-point operations, absolute data addresses used"""
    info = {}
    for fn in sorted(glob.glob(os.path.join(ROOT, 'out', 'recomp_[0-9][0-9][0-9].c'))):
        txt = open(fn).read(); ms = list(HDR.finditer(txt))
        for i, m in enumerate(ms):
            a = int(m.group(2), 16)
            if not LO <= a < HI: continue
            body = txt[m.end(): ms[i + 1].start() if i + 1 < len(ms) else len(txt)]
            callees = [byname[c] for c in CALL.findall(body) if c in byname]
            hi = {}; refs = set()
            for line in body.split('\n'):
                ml = LIS.search(line)
                if ml: hi[int(ml.group(1))] = int(ml.group(2), 16); continue
                ma = ADD.search(line)
                if ma and int(ma.group(2)) in hi:
                    v = (hi[int(ma.group(2))] + int(ma.group(3))) & 0xFFFFFFFF; refs.add(v); hi[int(ma.group(1))] = v; continue
                for r, o in MEM.findall(line):
                    if int(r) in hi: refs.add((hi[int(r)] + int(o)) & 0xFFFFFFFF)
                mw = WR.match(line)
                if mw: hi.pop(int(mw.group(1)), None)
            info[a] = dict(callees=callees, jt=body.count('switch (ctx->ctr)'),
                           fp=len(re.findall(r'ctx->f\[', body)), refs=refs)
    return info

# --- hle_funcs.txt: each listed name's section header -> status --------------------------------
def load_status():
    sec = {}; block = []; prev = False; cur = ''; last = ''
    for l in open(os.path.join(ROOT, 'runtime', 'hle_funcs.txt')):
        s = l.strip()
        if s.startswith('#'):
            if not prev: block = []
            block.append(s); prev = True; continue
        if not s: prev = False; continue
        if prev:
            txt = ' '.join(block)
            cur = (last + ' ' + txt) if txt.startswith('# (') else txt   # "# (empty bodies ...)": a part of the section above
            if not txt.startswith('# ('): last = txt
        prev = False; sec[s] = cur
    return sec

# the statement-for-statement conversions: to be redone as register-exact natives by the rows
TRANSLIT_FILES = ('gm_d_player_conv.c', 'gm_bg_scroll.c', 'gm_pf_family.c')
_SEC = None
def translit_file(name):
    global _SEC
    if _SEC is None: _SEC = load_status()
    h = _SEC.get(name, '')
    return next((f for f in TRANSLIT_FILES if '(' + f in h or ' ' + f in h), '?')

def status_of(name, sec):
    """native: a stage-6 native; translit: in a statement-for-statement conversion (TRANSLIT_FILES);
    older: an earlier track-B native (instance 1, gm_d_player.c, gm_bg.c ...: stays where it is);
    template: a generated state-ID template copy (gm_state_ids.c); hooked: replaced by the port's
    own code (rt_*.c, track A); recompiled: recompiled only"""
    if name not in sec: return 'recompiled'
    h = sec[name]
    if '(stage 6)' in h: return 'native'           # (before the file test: a stage-6 heading may name
                                                   #  the conversion its functions were moved from)
    if any('(' + f in h or ' ' + f in h for f in TRANSLIT_FILES): return 'translit'
    if 'state-ID templates' in h: return 'template'
    if '(instance 1)' in h or re.match(r'#\s*track B:', h): return 'older'
    return 'hooked'
STATUSES = ['native', 'older', 'translit', 'template', 'hooked', 'recompiled']
TODO = ('translit', 'recompiled')          # what a row does (a hooked function's native goes under its hook)

# --- guest memory: main.dol + the linked RELs --------------------------------------------------
class Mem:
    def __init__(self):
        self.segs = []
        d = open(os.path.join(ROOT, 'orig', 'main.dol'), 'rb').read()
        offs = struct.unpack('>18I', d[0:72]); addrs = struct.unpack('>18I', d[72:144]); sizes = struct.unpack('>18I', d[144:216])
        for o, a, s in zip(offs, addrs, sizes):
            if s: self.segs.append((a, a + s, d[o:o + s]))
        for mod in json.load(open(os.path.join(ROOT, 'linked', 'manifest.json'))):
            img = open(os.path.join(ROOT, 'linked', mod['image']), 'rb').read()
            self.segs.append((mod['load_addr'], mod['load_addr'] + len(img), img))
    def get(self, a, n):
        for lo, hi, b in self.segs:
            if lo <= a and a + n <= hi: return b[a - lo:a - lo + n]
    def u32(self, a):
        b = self.get(a, 4); return struct.unpack('>I', b)[0] if b else None
    def cstr(self, a, maxlen=96):
        for lo, hi, b in self.segs:
            if lo <= a < hi:
                e = b.find(b'\0', a - lo, min(hi - lo, a - lo + maxlen))
                if e < 0: return None
                s = b[a - lo:e]
                return s.decode() if len(s) >= 2 and all(32 <= c < 127 for c in s) else None

# --- CodeWarrior-mangled names: the class of a member -----------------------------------------
def parse_qual(s, i):
    if i < len(s) and s[i] == 'Q' and i + 1 < len(s) and s[i + 1].isdigit():
        n = int(s[i + 1]); i += 2; parts = []
        for _ in range(n):
            m = re.match(r'\d+', s[i:])
            if not m: return None, i
            L = int(m.group()); i += len(m.group()); parts.append(s[i:i + L]); i += L
        return '::'.join(parts), i
    m = re.match(r'\d+', s[i:])
    if not m: return None, i
    L = int(m.group()); i += len(m.group()); return s[i:i + L], i + L

def class_of(n):
    j = n.find('__', 2 if n.startswith('__') else 0)
    while j != -1:
        k = j + 2
        if k < len(n) and (n[k].isdigit() or (n[k] == 'Q' and k + 1 < len(n) and n[k + 1].isdigit())):
            c, _ = parse_qual(n, k)
            if c: return c
        j = n.find('__', j + 1)
    return None

# --- the survey -------------------------------------------------------------------------------
def survey(slices_path):
    F = [f for f in load_funcs()]
    byname = {n: a for a, s, n in F}; name = {a: n for a, s, n in F}; size = {a: s for a, s, n in F}
    G = [a for a, s, n in F if LO <= a < HI]
    info = load_bodies(byname); sec = load_status(); mem = Mem()
    status = {a: status_of(name[a], sec) for a in G}
    region = {}
    for a in G:
        for lo, hi, r, ins, _ in REGIONS:
            if lo <= a < hi: region[a] = r
    # unit boundaries: slices, static initialisers, profile builds, the regions
    anchors = {}
    vm = VersionMap(os.path.join(HERE, 'versions-nsmbw.txt'))
    sl = json.load(open(slices_path)); tbase = int(sl['meta']['sections']['.text']['addr'], 16)
    gidx = {a: i for i, a in enumerate(G)}
    def snap(x):
        i = bisect.bisect_left(G, x); return G[i] if i < len(G) else None
    slices = []
    for s in sl['slices']:
        r = s['memoryRanges'].get('.text')
        if not r: continue
        lo, hi = [int(x, 16) for x in r.split('-')]
        e = vm.port(tbase + lo, 'E2'); eh = vm.port(tbase + hi - 4, 'E2')
        if not e or not eh: continue
        src = s['source'].split('/')[-1]; slices.append((e, eh + 4, src))
        if snap(e): anchors.setdefault(snap(e), 'slice ' + src)
        if snap(eh + 4) and snap(eh + 4) != snap(e): anchors.setdefault(snap(eh + 4), 'after ' + src)
    sinits = set()
    for i in range(CTORS[1] // 4):
        c = mem.u32(CTORS[0] + 4 * i)
        if c in gidx:
            sinits.add(c)
            if gidx[c] + 1 < len(G): anchors.setdefault(G[gidx[c] + 1], 'after a static init')
    builds = {}
    for i in range(800):
        p = mem.u32(PROFILE_LIST + 4 * i)
        if not p: continue
        b = mem.u32(p)
        if b in gidx:
            nm = mem.u32(PROFILE_NAMES + 4 * i); builds[b] = mem.cstr(nm) if nm else str(i); anchors[b] = 'build ' + builds[b]
    for lo, hi, r, ins, _ in REGIONS:
        if snap(lo) is not None and snap(lo) < hi: anchors.setdefault(snap(lo), 'region ' + r)
    # vtables in .data: two zero words, then pointers to function starts
    fstart = set(name)
    vt = {}
    a = DATA[0]
    while a < DATA[1]:
        if mem.u32(a) == 0 and mem.u32(a + 4) == 0 and mem.u32(a + 8) in fstart:
            n = 0; b = a + 8
            while b < DATA[1] and mem.u32(b) in fstart: n += 1; b += 4
            if n >= 2:
                c = collections.Counter(class_of(name.get(mem.u32(a + 8 + 4 * k), '')) for k in range(n))
                c.pop(None, None); vt[a] = c.most_common(1)[0][0] if c else None; a = b; continue
        a += 4
    # segments between anchors; a segment of state-ID copies alone joins the unit before it
    A = sorted(anchors); units = []
    for i, a in enumerate(A):
        e = A[i + 1] if i + 1 < len(A) else HI
        fs = G[bisect.bisect_left(G, a):bisect.bisect_left(G, e)]
        rest = [f for f in fs if status[f] != 'template']
        if units and len(rest) <= 1 and not anchors[a].startswith(('slice', 'build', 'region')):
            units[-1]['hi'] = e; units[-1]['funcs'] += fs; continue
        units.append(dict(lo=a, hi=e, why=anchors[a], funcs=list(fs)))
    owner = {}
    for u in units:
        for f in u['funcs']: owner[f] = u['lo']
    callers = collections.defaultdict(set)
    for f in G:
        for c in info.get(f, {}).get('callees', []): callers[c].add(f)
    for u in units:
        fs = u['funcs']; st = collections.Counter(); vts = []; cls = collections.Counter(); strs = collections.Counter()
        for f in fs:
            c = class_of(name[f])
            if c and not name[f].startswith('fn_'): cls[c] += 1
            for r in info.get(f, {}).get('refs', ()):
                if r in vt: vts.append(vt[r] or 'vtable %08X' % r)
                if DATA[0] <= r < 0x80440000 or 0x802EDCE0 <= r < DATA[0]:
                    s = mem.cstr(r)
                    if s:
                        m = re.match(r'(.*)::StateID_', s)
                        if m: st[m.group(1)] += 1
                        elif 3 <= len(s) <= 40 and re.match(r'^[A-Za-z_][\w./ -]*$', s): strs[s] += 1
        u['states'] = list(st); u['vtables'] = [v for v in dict.fromkeys(vts) if not v.startswith('vtable ')]
        u['classes'] = [c for c, _ in cls.most_common(4)]; u['strings'] = [s for s, _ in strs.most_common(3)]
        u['status'] = collections.Counter(status[f] for f in fs)
        u['region'] = region[fs[0]] if fs else '?'
        u['bytes'] = sum(size[f] for f in fs)
        u['left'] = [f for f in fs if status[f] in TODO]
        u['jt'] = sum(info.get(f, {}).get('jt', 0) for f in u['left'])
        u['fp'] = sum(1 for f in u['left'] if info.get(f, {}).get('fp', 0))
        u['maxfn'] = max((size[f] for f in u['left']), default=0)
        ext = collections.Counter()
        for f in fs:
            for c in callers[f]:
                if owner.get(c) != u['lo']: ext[owner.get(c, c & ~0xFFFF)] += 1
        u['ext'] = ext
    return dict(F=F, G=G, name=name, size=size, status=status, region=region, units=units, info=info,
                callers=callers, owner=owner, slices=slices, builds=builds, sinits=sinits)

def label(u):
    if u['why'].startswith(('slice ', 'build ')): head = u['why'].split(' ', 1)[1]
    else: head = ''
    ev = u['states'][:3] or u['classes'][:3] or u['vtables'][:2] or u['strings'][:2]
    return (head + (': ' if head and ev else '') + ', '.join(ev))[:90] or '(no names)'

def load_reach(specs):
    R = {}
    for sp in specs:
        n, p = sp.split('=', 1)
        R[n] = {int(a, 16): int(c) for a, c in (l.split() for l in open(p) if l.strip())}
    return R

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--units', action='store_true'); ap.add_argument('--rows', action='store_true')
    ap.add_argument('--table', action='store_true'); ap.add_argument('--summary', action='store_true')
    ap.add_argument('--detail', action='store_true', help="each row's units")
    ap.add_argument('--reach', nargs='*', default=[])
    ap.add_argument('--slices', default=os.path.join(HERE, 'decomp_slices', 'wiimj2d.json'))
    a = ap.parse_args()
    if not (a.units or a.rows or a.table or a.summary): a.units = a.rows = a.summary = True
    S = survey(a.slices); R = load_reach(a.reach)
    G, size, status, region, units = S['G'], S['size'], S['status'], S['region'], S['units']
    def reach(fs):
        s = ' '.join('%s %d' % (n, sum(1 for f in fs if R[n].get(f))) for n in R)
        return s + ' any %d' % sum(1 for f in fs if any(R[n].get(f) for n in R)) if len(R) > 1 else s
    if a.summary:
        print('# 0x%08X-0x%08X: %d functions, %d bytes' % (LO, HI, len(G), sum(size[f] for f in G)))
        print('| region | range | in scope | %s | functions | bytes |' % ' | '.join(STATUSES))
        print('|---|---|---|%s---|---|' % ('---|' * len(STATUSES)))
        for lo, hi, r, ins, why in REGIONS:
            fs = [f for f in G if region[f] == r]; c = collections.Counter(status[f] for f in fs)
            print('| %s | 0x%08X-0x%08X | %s | %s | %d | %d |' % (r, lo, hi - 1, 'yes' if ins else 'no',
                  ' | '.join(str(c[k]) for k in STATUSES), len(fs), sum(size[f] for f in fs)))
        c = collections.Counter(status[f] for f in G)
        print('| all | | | %s | %d | %d |' % (' | '.join(str(c[k]) for k in STATUSES), len(G), sum(size[f] for f in G)))
        ins = [f for f in G if any(lo <= f < hi and i for lo, hi, r, i, _ in REGIONS)]
        left = [f for f in ins if status[f] in TODO]
        print('\nin scope: %d functions; to do (translit + recompiled): %d (%d bytes); hooked: %d; older natives: %d' % (
            len(ins), len(left), sum(size[f] for f in left), sum(1 for f in ins if status[f] == 'hooked'), sum(1 for f in ins if status[f] == 'older')))
    if a.units:
        print('\n# units (%d): range, region, functions, to do, native / older / translit / template / hooked / recompiled, jump tables, fp functions, biggest to do, calls from outside, label%s' % (len(units), '; reach' if R else ''))
        for u in units:
            c = u['status']
            print('%08X-%08X %-6s %4d %4d %3d/%3d/%3d/%3d/%2d/%4d jt%-3d fp%-3d max%-6d ext%-4d %s%s' % (
                u['lo'], u['hi'] - 1, u['region'], len(u['funcs']), len(u['left']), c['native'], c['older'], c['translit'], c['template'],
                c['hooked'], c['recompiled'], u['jt'], u['fp'], u['maxfn'], sum(u['ext'].values()), label(u),
                ('  [' + reach(u['left']) + ']') if R else ''))
    # rows: check the cover, then print
    ALL = EXISTING + ROWS; EXN = {n for n, _, _ in EXISTING}
    rowof = {}
    for name_, title, rng in ALL:
        for lo, hi in rng:
            for f in G:
                if lo <= f < hi:
                    if f in rowof: print('WARNING: %08X in %s and %s' % (f, rowof[f], name_))
                    rowof[f] = name_
    miss = [f for f in G if f not in rowof and status[f] in TODO + ('hooked',)
            and any(lo <= f < hi and i for lo, hi, r, i, _ in REGIONS)]
    if miss: print('WARNING: %d in-scope functions left in no row: %s' % (len(miss), ' '.join('%08X' % f for f in miss[:20])))
    def row_links(name_):
        """the rows (or regions) that call into this row's functions, and the unfinished rows it calls"""
        fs = [f for f in G if rowof.get(f) == name_]; fset = set(fs); cin = collections.Counter(); cout = collections.Counter()
        for f in fs:
            for c in S['callers'][f]:
                if c not in fset: cin[rowof.get(c) or ('native' if status.get(c) == 'native' else region.get(c, 'other'))] += 1
            for c in S['info'].get(f, {}).get('callees', []):
                if c in G and c not in fset and rowof.get(c) and status[c] in TODO: cout[rowof[c]] += 1
        return cin, cout
    if a.rows:
        print('\n# rows: name, functions to do, translit / recompiled, (hooked, older natives in its ranges), bytes, jump tables, fp functions, biggest function%s' % ('; reach' if R else ''))
        tot = 0
        for name_, title, rng in ALL:
            fs = [f for f in G if rowof.get(f) == name_ and status[f] in TODO]
            c = collections.Counter(status[f] for f in G if rowof.get(f) == name_); tot += len(fs)
            if name_ in EXN: name_ += ' (exists)'
            jt = sum(S['info'].get(f, {}).get('jt', 0) for f in fs); fp = sum(1 for f in fs if S['info'].get(f, {}).get('fp', 0))
            print('%-22s %4d  %3d/%3d  (%d, %3d)  %6d  jt%-3d fp%-3d max%-5d %s' % (name_, len(fs), c['translit'], c['recompiled'], c['hooked'], c['older'],
                  sum(size[f] for f in fs), jt, fp, max((size[f] for f in fs), default=0), ('[' + reach(fs) + ']') if R else ''))
        print('%-22s %4d' % ('all rows', tot))
        print('\n# rows: who calls in (calls from other rows / native code / regions), and the unfinished rows each calls')
        for name_, title, rng in ALL:
            cin, cout = row_links(name_)
            print('%-22s in: %s\n%-22s out: %s' % (name_, ', '.join('%s %d' % kv for kv in cin.most_common(6)), '', ', '.join('%s %d' % kv for kv in cout.most_common(6))))
    if a.detail:
        print('\n# the units of each row')
        for name_, title, rng in ALL:
            print('%s%s: %s' % (name_, ' (exists)' if name_ in EXN else '', title))
            for u in units:
                left = [f for f in u['left'] if rowof.get(f) == name_]
                if left: print('    %08X-%08X %4d left  %s%s' % (u['lo'], u['hi'] - 1, len(left), label(u), ('  [' + reach(left) + ']') if R else ''))
    if a.table:
        print('| Name / branch | Range / classes | Functions to do | Status |\n|---|---|---|---|')
        for name_, title, rng in ROWS:
            if name_ == 'leftovers': continue
            fs = [f for f in G if rowof.get(f) == name_ and status[f] in TODO]
            tl = collections.Counter(translit_file(S['name'][f]) for f in fs if status[f] == 'translit')
            parts = ['%d from %s' % (n, fl) for fl, n in tl.most_common()]
            parts.append('%d recompiled only' % sum(1 for f in fs if status[f] == 'recompiled'))
            print('| `stage6/%s` | %s: %s - %s | ~%d | open |' % (name_, title, ', '.join('0x%08X-0x%08X' % (lo, hi) for lo, hi in rng), ' + '.join(parts), len(fs)))

if __name__ == '__main__':
    main()
