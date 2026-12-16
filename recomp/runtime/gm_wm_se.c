/* gm_wm_se.c - dWmSeManager_c, the world map's sound effects: the game's own class (track B,
 * gm.h, docs/DECOMP.md; STOCK.md stage 6). Its functions were partly in gm_wmc_worldmap.c (the
 * transliteration) and moved here.
 *
 * The manager (1,596 bytes, made by the world map scene) owns the sound objects: one
 * SndObjctPly per player (+ 16 .. + 28) and a fifth (+ 32, "index 4"), the map's object (+ 4)
 * and two 2D objects (+ 8, + 12), and 30 entries of sounds held over frames (position, target
 * object, an s16 argument, ...). A world-map sound is an index (0-119) into a table of sound
 * archive ids (six of them by world); its kind (0-7) says which object plays it. Each frame the
 * update puts every object at its player's screen position, sets the 3D-controlled volume,
 * priority and pan of the sounds playing, and plays / holds the entries still active.
 * Names from NSMBW-Decomp where they exist (playSound, endSound), otherwise "(by use)".
 * Also here: the unit's static object and its destructor.
 *
 * Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_i2.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

/* ---- dWmSeManager_c */
#define SE_P                0x8042A27Cu /* dWmSeManager_c::m_pInstance (r13 - 21508) */
#define SE_SIZE             1596
#define SE_VTABLE           0x80321B60u
#define SE_MAP_OBJ          4           /* the map's sound object (172 bytes) */
#define SE_OBJ_2D_A         8           /* 2D sound objects (380 bytes) */
#define SE_OBJ_2D_B         12
#define SE_PLY              16          /* SndObjctPly * [5]: the four players', then "index 4" */
#define SE_PLY_4            32          /*   (at the map player, or at 0 while 0x8042A19E is 1) */
#define SE_ENTRIES          30
#define SE_ENT_SIZE         52
#define SE_ENT_CTOR         0x80103EC0u
#define SE_ENT_DTOR         0x80103ED0u
/* an entry (offsets from the manager + 52 x index) */
#define E_ID                36          /* the world-map sound (SE_NONE: free) */
#define E_SRC_A             40          /* fn_800FC4F0's arguments: the position from them */
#define E_SRC_B             44
#define E_SRC_POS           48          /* mVec3_c *: or the position followed */
#define E_POS               52          /* mVec3_c */
#define E_ARG               64          /* s16 *: the sound's argument, 0 */
#define E_68                68          /* (passed to the start / hold) */
#define E_OBJ               72          /* the player object (0-3; 4 = + 32) */
#define E_PLY_KIND          76          /* (fn_80105B90's argument) */
#define E_ACTIVE            80          /* u8 */
#define E_84                84          /* (the 2D object's argument) */
#define SE_NONE             121
#define SE_HOLD_NONE        71
/* ---- the sound objects (NMSndObjectBase / SndObjctPly, 184 bytes) */
#define SO_COUNT            84          /* the playable sounds (6; 14 for the 2D ones) */
#define SO_88               88
#define SO_CALC             92          /* (Snd2DCalc's) */
#define SO_VOLUME           100         /* f32 */
#define SO_PRIO             104         /* s32: the priority's offset */
#define SO_108              108         /* f32 */
#define SO_PAN              112         /* f32 */
#define SO_HANDLE           116         /* the handles [6] x 8: + 0 the BasicSound * */
#define SO_2D_HANDLES       100         /*   (the 2D objects': [14] x 20) */
#define SO_POS2D            164         /* f32 [2]: the screen position */
#define SO_PLY_KIND         172
#define SO_176              176
#define SO_180              180
#define SND_ID              156         /* (the BasicSound's id) */
#define SO_PLY_SIZE         184
#define SO_MAP_SIZE         172
#define SO_2D_SIZE          380
#define SO_PLY_VT_BASE      0x80308A40u /* (while constructed) */
#define SO_PLY_VT           0x80321B70u
#define SO_MAP_VT           0x8032E038u
#define SO_2D_VT_BASE       0x8030F154u
#define SO_2D_A_VT          0x8032E000u
#define SO_2D_B_VT          0x8032E078u
#define SND_HANDLE_CT       0x80046470u
#define SND_HANDLE_DT       0x80046490u
#define SND_2D_HANDLE_CT    0x800699D0u
#define SND_2D_HANDLE_DT    0x80069A00u
#define VT_DELETE           8
#define VT_START_2D         32          /* (by use) */
#define VT_SET_POS          32          /* the map object's (by use: at a screen position) */
#define VT_START            36
#define VT_HOLD             40
#define VT_HOLD_POS         44
#define VT_HOLD_ARG_POS     48
#define VT_HOLD_ARG         52
/* ---- the tables */
#define SE_ID_JUMP          0x803218ECu /* the switch's table over the 120 sounds */
#define SE_HOLD_JUMP        0x80321ACCu
#define SE_WORLD_JUMP       0x80321B40u /* (- 32 x k for the k-th per-world sound, k < 3) */
#define SE_WORLD_FIRST      78
#define SE_STATIC           0x803218C8u /* (by use) a static 36-byte object */
#define SE_STATIC_DT        0x80014200u
#define SE_STATIC_REC       0x80374900u
#define SE_STATIC_P         0x8042A278u /* (r13 - 21512) */
#define OBJ_INIT_12         0x8042CF6Cu /* (r2 - 24852) */
#define OBJ_INIT_G          0x8042CF84u /* (r2 - 24828) */
/* ---- other classes */
#define WM_PLAYER_P         0x8042A1A0u /* daWmPlayer_c::ms_instance */
#define WM_PLY_POS          172         /* mVec3_c */
#define WM_PLY_NEXT         388         /* the next walker (the other players) */
#define WM_PLY_SHOWN        292         /* u8 */
#define WM_PLY_INFO         460         /* -> + 4 -> + 337 u8 the player's number */
#define WM_POS_ZERO_FLAG    0x8042A19Eu /* s16 (by use: 1 puts the fifth object at 0) */
#define WM_WORLD            0x8042A24Du /* dScWMap_c::m_WorldNo */
#define SND_AUDIO_MGR_P     0x8042A488u /* SndAudioMgr::sInstance */
#define SND_SCENE_MGR_P     0x8042A4A8u /* SndSceneMgr::sInstance */
#define SND_ARCHIVE         256         /* (SndAudioMgr's) */
#define SND_PLAYER          1468
#define VEC_ZERO            0x80377DC8u /* mVec3_c::Zero (bss) */
#define F_ONE               0x8042D1F0u
#define F_ZERO              0x8042D1F4u
#define F_2160              0x8042D1F8u
#define F_M30               0x8042D1FCu
#define F_M478              0x8042D200u

#define LF(n, a)  (ctx->f[n].d = ctx->ps1[n] = ldfs(base, (a)))
#define F(n)      ctx->f[n].d
#define STF(a, n) stfs(base, (a), ctx->f[n].d)
#define LSL2(v)   (i2_rotl((v), 2) & 0xFFFFFFFCu)

/* cmpwi against each value in turn, as the compiler's chain of compares does (CR0 the last one);
   the index of the first equal one, or -1 */
static int se_chain(GM_CTX, uint32_t v, const int *c, int n) {
    for (int i = 0; i < n; i++) if (CMPS(v, c[i]) == 0) return i;
    return -1;
}
/* a call through the object's vtable (r3 = the object) */
static void se_vcall(GM_CTX, uint32_t ra, uint32_t slot) {
    R(12) = gm_u32(R(3)); R(12) = gm_u32(R(12) + slot); ctx->ctr = R(12);
    ctx->lr = ra; ppc_call_indirect(ctx, base, ctx->ctr);
}

/* ================================================================== the sound tables */
/* the sound archive id of each world-map sound (0: none; 78-83 by world) */
static const uint16_t se_ids[120] = {
       0, 1566, 1567, 1568, 1593, 1602, 1604, 1569, 1590, 1572, 1570, 1571, 1647, 1591,    0,    0,
    1540, 1556, 1542, 1546, 1546, 1548, 1550, 1552, 1558, 1562, 1564, 1544,    0,    0, 1536, 1539,
    1574, 1575, 1576, 1592, 1573, 1594, 1595, 1577, 1578, 1579, 1618, 1619, 1620, 1623, 1580, 1581,
    1582, 1583, 1584, 1585, 1586, 1086, 1633, 1088, 1629, 1630, 1627, 1628, 1588, 1538, 1537, 1265,
    1637, 1638, 1635, 1266, 1636, 1267,    0,    0, 1587, 1588, 1589, 1624, 1625, 1626,    0,    0,
       0,    0,    0,    0,    0,    0, 1605, 1606, 1607, 1608, 1609, 1610, 1611, 1612, 1613, 1614,
    1639, 1640, 1275, 1622, 1603, 1598, 1599, 1600, 1601,    0,    0, 1615, 1616, 1617, 1621, 1596,
    1597, 1087,    0,    0, 1899, 1921, 1920, 1922,
};
/* the six per-world sounds: the world's first id + k (world 8 has only the first three) */
static const uint16_t se_world_base[8] = { 1108, 1130, 1150, 1168, 1196, 1215, 1236, 1248 };
/* the held sounds (fn_80104FD0) -> the world-map sound */
static const uint8_t se_hold_ids[13] = { 9, 11, 12, 13, 5, 6, 7, 25, 4, 10, 8, 14, 64 };

/* 0x80105C10: the per-world sounds (78-83) */
static void se_id_world(GM_CTX) {
    static const int ks[] = { 78, 79, 80, 81, 82, 83 };
    static const int ws[] = { 0, 1, 2, 3, 4, 5, 6 };
    const int k = se_chain(GM_PASS, R(4), ks, 6);
    if (k < 0) { R(3) = 0; return; }
    R(0) = gm_u8(WM_WORLD);
    if (k < 3) {                                /* (a jump table by world) */
        if (CMPU(R(0), 7) > 0) { R(3) = 0; return; }
        const uint32_t w = R(0);
        R(3) = 0x80320000u; R(0) = LSL2(R(0)); R(3) = SE_WORLD_JUMP - 32 * (uint32_t)k;
        R(3) = gm_u32(R(3) + R(0)); ctx->ctr = R(3);
        R(3) = se_world_base[w] + (uint32_t)k;
    } else {                                    /* (compares) */
        const int w = se_chain(GM_PASS, R(0), ws, 7);
        R(3) = w < 0 ? 0 : se_world_base[w] + (uint32_t)k;
    }
}
/* 0x801056C0 (by use): the sound archive id of a world-map sound, 0 for none */
static void se_id(GM_CTX) {
    if (CMPU(R(4), 119) > 0) { R(3) = 0; return; }
    R(5) = 0x80320000u; R(0) = LSL2(R(4)); R(5) = SE_ID_JUMP; R(5) = gm_u32(R(5) + R(0)); ctx->ctr = R(5);
    if (R(4) >= SE_WORLD_FIRST && R(4) < SE_WORLD_FIRST + 6) { hle_fn_80105C10(ctx, base); return; }
    R(3) = se_ids[R(4)];
}
/* 0x80105A20 (by use): which object plays a sound - 0 a player's, 1 (none here), 2 the 2D
   object + 12, 3 the map's, 4 the 2D object + 8, 5 the audio manager, 6 stop it, 7 none */
static void se_kind(GM_CTX) {
    static const struct { uint32_t lo, span; } r[6] = { {1, 12}, {16, 11}, {30, 39}, {72, 11}, {86, 18}, {107, 6} };
    for (uint32_t k = 0; k < 6; k++) { R(0) = R(4) - r[k].lo; if (CMPU(R(0), r[k].span) <= 0) { R(3) = k; return; } }
    R(0) = R(4) - 116; R(3) = 7;
    if (CMPU(R(0), 3) > 0) return;
    R(3) = 6;
}
/* 0x80105AB0 (by use): a held sound's world-map sound (71: none) */
static void se_hold_id(GM_CTX) {
    if (CMPU(R(4), 12) > 0) { R(3) = SE_HOLD_NONE; return; }
    const uint32_t i = R(4);
    R(3) = 0x80320000u; R(0) = LSL2(R(4)); R(3) = SE_HOLD_JUMP; R(3) = gm_u32(R(3) + R(0)); ctx->ctr = R(3);
    R(3) = se_hold_ids[i];
}
/* 0x80105B40 (by use): a player's object kind (0-3, else 5) */
static void se_ply_kind(GM_CTX) {
    static const int c[] = { 0, 1, 2, 3 };
    const int i = se_chain(GM_PASS, R(4), c, 4);
    R(3) = i < 0 ? 5 : (uint32_t)i;
}
/* 0x80105B90 (by use): 0, 1, 6 -> 2, 2-5, else 6 */
static void se_kind_b(GM_CTX) {
    static const int c[] = { 0, 1, 6, 2, 3, 4, 5 };
    static const uint8_t v[] = { 0, 1, 2, 2, 3, 4, 5 };
    const int i = se_chain(GM_PASS, R(4), c, 7);
    R(3) = i < 0 ? 6 : v[i];
}
/* 0x80105EE0 (by use): 1 when the sound isn't playing (or has no id) */
static void se_not_playing(GM_CTX) {
    I2_FN(0x80105EE0u);
    BL(0x80105EF0u, hle_fn_801056C0);
    const int none = CMPS(R(3), 0) == 0;
    R(4) = R(3);
    if (none) { R(3) = 0; return; }
    R(3) = gm_u32(SND_AUDIO_MGR_P);
    BL(0x80105F04u, CheckIfPlayingSound_80196600);
    R(0) = cntlzw(R(3)); R(3) = R(0) >> 5;
}

/* ================================================================== create / destroy */
static void se_create(GM_CTX) {
    I2_FN(0x80103E40u);
    R(3) = SE_SIZE; BL(0x80103E58u, __nw__FUl_802B9210);
    const int none = CMPS(R(3), 0) == 0;
    NV_R(31, R(3));
    if (!none) {
        gm_set_u32(R(3), SE_VTABLE);
        R(4) = SE_ENT_CTOR; R(5) = SE_ENT_DTOR; R(6) = SE_ENT_SIZE; R(7) = SE_ENTRIES; R(3) += E_ID;
        BL(0x80103E90u, __construct_array_802DC9A0);
    }
    R(3) = R(31); BL(0x80103E98u, hle_fn_80104140);
    gm_set_u32(SE_P, R(31)); R(3) = R(31);
}
/* the entries' deleting destructor (nothing of their own) */
static void se_ent_dtor(GM_CTX) {
    I2_FN(0x80103ED0u);
    const int none = CMPS(R(3), 0) == 0;
    NV_R(31, R(3));
    if (!none && CMPS(R(4), 0) > 0) BL(0x80103EF8u, __dl__FPv_802B9280);
    R(3) = R(31);
}
/* 0x80103F10: delete the objects and the manager */
static void se_destroy(GM_CTX) {
    I2_FN(0x80103F10u);
    static const uint32_t objs[4] = { SE_PLY_4, SE_MAP_OBJ, SE_OBJ_2D_A, SE_OBJ_2D_B };
    static const uint32_t ras[4] = { 0x80103F90u, 0x80103FB8u, 0x80103FE0u, 0x80104008u };
    NV_R(31, 0); NV_R(30, 0);
    for (;;) {
        R(0) = gm_u32(SE_P); R(3) = R(0) + R(31); R(3) = gm_u32(R(3) + SE_PLY);
        if (CMPS(R(3), 0) != 0) { R(4) = 1; se_vcall(GM_PASS, 0x80103F58u, VT_DELETE); }
        NV_R(30, R(30) + 1); NV_R(31, R(31) + 4);
        if (CMPS(R(30), 4) < 0) { GM_LOOP(); continue; }
        break;
    }
    for (int i = 0; i < 4; i++) {
        R(3) = gm_u32(SE_P); R(3) = gm_u32(R(3) + objs[i]);
        if (CMPS(R(3), 0) != 0) { R(4) = 1; se_vcall(GM_PASS, ras[i], VT_DELETE); }
    }
    R(3) = gm_u32(SE_P);
    if (CMPS(R(3), 0) == 0) return;
    R(4) = 1; se_vcall(GM_PASS, 0x8010402Cu, VT_DELETE);
    R(0) = 0; gm_set_u32(SE_P, 0);
}
/* 0x80104050: the player objects' deleting destructor */
static void se_obj_dtor(GM_CTX) {
    I2_FN(0x80104050u);
    const int none = CMPS(R(3), 0) == 0;
    NV_R(31, R(4)); NV_R(30, R(3));
    if (!none) {
        R(4) = SND_HANDLE_DT; R(5) = 8; R(6) = 6; R(3) += SO_HANDLE;
        BL(0x80104098u, __destroy_arr_802DCA98);
        R(3) = R(30); R(4) = 0; BL(0x801040A4u, __dt__15NMSndObjectBaseFv_80197380);
        if (CMPS(R(31), 0) > 0) { R(3) = R(30); BL(0x801040B4u, __dl__FPv_802B9280); }
    }
    R(3) = R(30);
}
/* 0x801040D0: the manager's deleting destructor */
static void se_dtor(GM_CTX) {
    I2_FN(0x801040D0u);
    const int none = CMPS(R(3), 0) == 0;
    NV_R(31, R(4)); NV_R(30, R(3));
    if (!none) {
        R(4) = SE_ENT_DTOR; R(5) = SE_ENT_SIZE; R(6) = SE_ENTRIES; R(3) += E_ID;
        BL(0x8010410Cu, __destroy_arr_802DCA98);
        if (CMPS(R(31), 0) > 0) { R(3) = R(30); BL(0x8010411Cu, __dl__FPv_802B9280); }
    }
    R(3) = R(30);
}
/* a sound object's base: NMSndObjectBase(type, the sound archive player) */
static void se_obj_base(GM_CTX, uint32_t ra, uint32_t type) {
    R(5) = gm_u32(SND_AUDIO_MGR_P); R(4) = type; R(5) = gm_u32(R(5) + SND_PLAYER);
    BL(ra, __ct__15NMSndObjectBaseFQ215NMSndObjectBase8OBJ_TYPERQ34nw4r3snd18SoundArchivePlayer_80197300);
}
/* a 2D object's construction (380 bytes; ras: new, the base, the array, the count) */
static void se_new_2d(GM_CTX, const uint32_t *ra, uint32_t vt) {
    R(3) = SO_2D_SIZE; BL(ra[0], __nw__FUl_802B9210);
    const int none = CMPS(R(3), 0) == 0;
    NV_R(22, R(3));
    if (none) return;
    se_obj_base(GM_PASS, ra[1], 1);
    R(3) = 0x80310000u; R(4) = 0x80070000u; R(3) = SO_2D_VT_BASE; R(5) = 0x80070000u;
    gm_set_u32(R(22), R(3));
    R(3) = R(22) + SO_2D_HANDLES; R(4) = SND_2D_HANDLE_CT; R(5) = SND_2D_HANDLE_DT; R(6) = 20; R(7) = 14;
    BL(ra[2], __construct_array_802DC9A0);
    R(3) = R(22); R(4) = 0; R(5) = 12; BL(ra[3], hle_SetPlayableSoundCount__Q34nw4r3snd10SoundActorFii);
    R(0) = 14; gm_set_u32(R(22) + SO_COUNT, R(0)); R(0) = 1; R(3) = 0x80330000u;
    gm_set_u32(R(22) + SO_88, R(0)); R(3) = vt; gm_set_u32(R(22), R(3));
}
/* 0x80104140 (by use: init): the entries, then the sound objects */
static void se_init(GM_CTX, gptr self) {
    I2_FN(0x80104140u);
    gptr sp = gm_frame_sp;
    NV_R(31, self);
    R(4) = 0x80370000u; R(0) = 10; R(7) = SE_NONE; R(8) = R(31); R(3) = VEC_ZERO; R(6) = 0; R(5) = 1;
    ctx->ctr = R(0);
    for (;;) {                                  /* (three entries a round) */
        for (uint32_t k = 0; k < 3; k++) {
            const gptr e = R(8) + SE_ENT_SIZE * k;
            gm_set_u32(e + E_ID, R(7)); gm_set_u32(e + E_SRC_A, R(6)); gm_set_u32(e + E_SRC_B, R(6));
            gm_set_u32(e + E_SRC_POS, R(6)); gm_set_u32(e + E_ARG, R(6)); gm_set_u32(e + E_68, R(5));
            LF(0, VEC_ZERO); STF(e + E_POS, 0); LF(0, R(3) + 4); STF(e + E_POS + 4, 0);
            LF(0, R(3) + 8); STF(e + E_POS + 8, 0);
            gm_set_u8(e + E_ACTIVE, (uint8_t)R(6)); gm_set_u32(e + E_84, R(5));
        }
        R(8) += 3 * SE_ENT_SIZE;
        if (--ctx->ctr != 0) { GM_LOOP(); continue; }
        break;
    }
    /* the players' objects */
    NV_R(23, 0x80310000u); NV_R(30, 0x80320000u); NV_FL(30, ldfs(base, F_ONE)); NV_R(21, R(31));
    NV_FL(31, ldfs(base, F_ZERO)); NV_R(23, SO_PLY_VT_BASE); NV_R(30, SO_PLY_VT); NV_R(20, 0); NV_R(24, 0);
    NV_R(25, 0x80040000u); NV_R(26, 0x80040000u); NV_R(27, 6); NV_R(28, 1); NV_R(29, 5);
    for (;;) {
        R(3) = SO_PLY_SIZE; BL(0x80104278u, __nw__FUl_802B9210);
        const int none = CMPS(R(3), 0) == 0;
        NV_R(22, R(3));
        if (!none) {
            se_obj_base(GM_PASS, 0x80104294u, 0);
            gm_set_u32(R(22), R(23)); R(3) = R(22) + SO_HANDLE; R(4) = R(25) + 25712; R(5) = R(26) + 25744;
            STF(R(22) + SO_VOLUME, 30); R(6) = 8; R(7) = 6; gm_set_u32(R(22) + SO_PRIO, R(24));
            STF(R(22) + SO_108, 30); STF(R(22) + SO_PAN, 31);
            BL(0x801042C0u, __construct_array_802DC9A0);
            R(3) = R(22); R(4) = 0; R(5) = 4; BL(0x801042D0u, hle_SetPlayableSoundCount__Q34nw4r3snd10SoundActorFii);
            gm_set_u32(R(22) + SO_COUNT, R(27)); gm_set_u32(R(22) + SO_88, R(28)); gm_set_u32(R(22) + SO_PLY_KIND, R(29));
            gm_set_u32(R(22) + SO_176, R(27)); gm_set_u8(R(22) + SO_180, (uint8_t)R(24)); gm_set_u32(R(22), R(30));
        }
        gm_set_u32(R(21) + SE_PLY, R(22));
        R(3) = R(31); R(4) = R(20); BL(0x801042F8u, hle_fn_80105B40);
        R(4) = gm_u32(R(21) + SE_PLY); NV_R(20, R(20) + 1);
        const int more = CMPS(R(20), 4) < 0;
        NV_R(21, R(21) + 4); gm_set_u32(R(4) + SO_PLY_KIND, R(3));
        if (more) { GM_LOOP(); continue; }
        break;
    }
    /* index 4 */
    R(3) = SO_PLY_SIZE; BL(0x80104318u, __nw__FUl_802B9210);
    int none = CMPS(R(3), 0) == 0;
    NV_R(22, R(3));
    if (!none) {
        se_obj_base(GM_PASS, 0x80104334u, 0);
        R(3) = 0x80310000u; R(4) = 0x80040000u; R(3) = SO_PLY_VT_BASE; gm_set_u32(R(22), R(3));
        LF(1, F_ONE); R(5) = 0x80040000u; STF(R(22) + SO_VOLUME, 1); NV_R(30, 0); LF(0, F_ZERO);
        R(3) = R(22) + SO_HANDLE; gm_set_u32(R(22) + SO_PRIO, R(30)); R(4) = SND_HANDLE_CT; R(5) = SND_HANDLE_DT;
        R(6) = 8; STF(R(22) + SO_108, 1); R(7) = 6; STF(R(22) + SO_PAN, 0);
        BL(0x8010437Cu, __construct_array_802DC9A0);
        R(3) = R(22); R(4) = 0; R(5) = 4; BL(0x8010438Cu, hle_SetPlayableSoundCount__Q34nw4r3snd10SoundActorFii);
        R(4) = 6; gm_set_u32(R(22) + SO_COUNT, R(4)); R(0) = 1; R(3) = 0x80320000u; gm_set_u32(R(22) + SO_88, R(0));
        R(0) = 5; R(3) = SO_PLY_VT; gm_set_u32(R(22) + SO_PLY_KIND, R(0)); gm_set_u32(R(22) + SO_176, R(4));
        gm_set_u8(R(22) + SO_180, (uint8_t)R(30)); gm_set_u32(R(22), R(3));
    }
    gm_set_u32(R(31) + SE_PLY_4, R(22));
    R(3) = R(31); R(4) = 0; BL(0x801043C8u, hle_fn_80105B40);
    R(4) = gm_u32(R(31) + SE_PLY_4); gm_set_u32(R(4) + SO_PLY_KIND, R(3));
    /* the map's object */
    R(3) = SO_MAP_SIZE; BL(0x801043D8u, __nw__FUl_802B9210);
    none = CMPS(R(3), 0) == 0;
    NV_R(22, R(3));
    if (!none) {
        se_obj_base(GM_PASS, 0x801043F4u, 0);
        R(3) = 0x80310000u; R(4) = 0x80040000u; R(3) = SO_PLY_VT_BASE; gm_set_u32(R(22), R(3));
        LF(1, F_ONE); R(5) = 0x80040000u; STF(R(22) + SO_VOLUME, 1); R(0) = 0; LF(0, F_ZERO);
        R(3) = R(22) + SO_HANDLE; gm_set_u32(R(22) + SO_PRIO, R(0)); R(4) = SND_HANDLE_CT; R(5) = SND_HANDLE_DT;
        R(6) = 8; STF(R(22) + SO_108, 1); R(7) = 6; STF(R(22) + SO_PAN, 0);
        BL(0x8010443Cu, __construct_array_802DC9A0);
        R(3) = R(22); R(4) = 0; R(5) = 4; BL(0x8010444Cu, hle_SetPlayableSoundCount__Q34nw4r3snd10SoundActorFii);
        R(0) = 6; gm_set_u32(R(22) + SO_COUNT, R(0)); R(0) = 1; R(3) = 0x80330000u;
        gm_set_u32(R(22) + SO_88, R(0)); R(3) = SO_MAP_VT; gm_set_u32(R(22), R(3));
    }
    gm_set_u32(R(31) + SE_MAP_OBJ, R(22));
    /* the 2D objects */
    static const uint32_t ra_a[4] = { 0x80104474u, 0x80104490u, 0x801044BCu, 0x801044CCu };
    static const uint32_t ra_b[4] = { 0x801044F4u, 0x80104510u, 0x8010453Cu, 0x8010454Cu };
    se_new_2d(GM_PASS, ra_a, SO_2D_A_VT); gm_set_u32(R(31) + SE_OBJ_2D_A, R(22));
    se_new_2d(GM_PASS, ra_b, SO_2D_B_VT); gm_set_u32(R(31) + SE_OBJ_2D_B, R(22));
    R(11) = sp + 64;
}

/* ================================================================== the update */
/* the sounds an object plays: at its screen position, their 3D-controlled volume, priority and
   pan (inlined four times; o the object's register, c the counter's, fl the flags', the sound
   info at sp + info, ra the first call's return address) */
static void se_snd_calc(GM_CTX, gptr sp, int o, int c, int fl, uint32_t info, uint32_t ra) {
    const gptr obj = R(o);
    for (;;) {                                  /* (only when one is playing) */
        R(3) = obj; R(4) = R(c); BL(ra, GetPlayingSoundCount__Q34nw4r3snd10SoundActorCFi_80275560);
        if (CMPS(R(3), 0) > 0) break;
        NV_R(c, R(c) + 1);
        if (CMPS(R(c), 4) < 0) { GM_LOOP(); continue; }
        return;
    }
    R(3) = gm_u32(obj + SO_CALC); R(4) = obj + SO_VOLUME; R(5) = obj + SO_POS2D; R(6) = 0;
    BL(ra + 0x1C, fn_8019ee20__9Snd2DCalcFRfRQ34nw4r4math4VEC2Ul_8019ECE0);
    NV_R(27, obj); NV_R(c, 0);
    for (;;) {
        R(0) = gm_u32(obj + SO_COUNT);
        if (CMPU(R(c), R(0)) >= 0) return;
        GM_LOOP();
        R(4) = gm_u32(R(27) + SO_HANDLE);
        if (CMPS(R(4), 0) != 0) {
            R(3) = gm_u32(SND_AUDIO_MGR_P); R(4) = gm_u32(R(4) + SND_ID);
            BL(ra + 0x4C, get3DCtrlFlag__11SndAudioMgrFUl_80196660);
            NV_R(fl, ~R(3));
            R(0) = R(fl) & 1; CR0(ctx, R(0));
            int vol = R(0) != 0, ra_vol = 0x70;
            if (!vol) {                         /* (or by the scene) */
                R(3) = gm_u32(SND_SCENE_MGR_P); R(0) = gm_u32(R(3) + 20);
                vol = CMPS(R(0), 3) == 0;
                if (!vol && CMPS(R(0), 2) == 0) { R(0) = gm_u32(R(3) + 16); vol = CMPS(R(0), 3) == 0; }
                ra_vol = 0xB0;
            }
            if (vol) {
                R(3) = gm_u32(R(27) + SO_HANDLE); LF(1, obj + SO_VOLUME);
                if (CMPS(R(3), 0) != 0) { R(4) = 0; BL(ra + ra_vol, SetVolume__Q44nw4r3snd6detail10BasicSoundFfi_80267420); }
            }
            R(0) = R(fl) & 8; CR0(ctx, R(0));
            if (R(0) != 0) {
                R(4) = gm_u32(R(27) + SO_HANDLE); R(3) = gm_u32(SND_AUDIO_MGR_P);
                const int z = CMPS(R(4), 0) == 0;
                R(3) = gm_u32(R(3) + SND_ARCHIVE);
                R(4) = z ? 0xFFFFFFFFu : gm_u32(R(4) + SND_ID);
                R(5) = sp + info;
                BL(ra + 0xE0, ReadSoundInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9SoundInfo_80275780);
                R(4) = gm_u32(obj + SO_PRIO);
                if (CMPS(R(4), 0) < 0) {
                    R(3) = gm_u32(R(27) + SO_HANDLE); R(0) = gm_u32(sp + info + 12);
                    const int z2 = CMPS(R(3), 0) == 0;
                    R(4) = R(0) + R(4);
                    if (!z2) BL(ra + 0x104, SetPlayerPriority__Q44nw4r3snd6detail10BasicSoundFi_80267390);
                } else {
                    R(3) = gm_u32(R(27) + SO_HANDLE); R(4) = gm_u32(sp + info + 12);
                    if (CMPS(R(3), 0) != 0) BL(ra + 0x11C, SetPlayerPriority__Q44nw4r3snd6detail10BasicSoundFi_80267390);
                }
            }
            R(0) = R(fl) & 2; CR0(ctx, R(0));
            if (R(0) != 0) {
                R(3) = gm_u32(R(27) + SO_HANDLE); LF(1, obj + SO_PAN);
                if (CMPS(R(3), 0) != 0) BL(ra + 0x138, SetPan__Q44nw4r3snd6detail10BasicSoundFf_802674C0);
            }
        }
        NV_R(27, R(27) + 8); NV_R(c, R(c) + 1);
    }
}
/* 0x801045A0 (by use: update) */
static void se_update(GM_CTX, gptr self) {
    I2_FN(0x801045A0u);
    gptr sp = gm_frame_sp;
    /* player 1's object at the map player */
    R(4) = gm_u32(WM_PLAYER_P); NV_R(30, self); NV_R(31, gm_u32(self + SE_PLY)); R(3) = sp + 24; R(4) += WM_PLY_POS;
    BL(0x801045CCu, hle_fn_8006A5E0);
    LF(0, sp + 24); NV_R(29, 0); STF(R(31) + SO_POS2D, 0); LF(0, sp + 28); STF(R(31) + SO_POS2D + 4, 0);
    se_snd_calc(GM_PASS, sp, 31, 29, 28, 144, 0x801045ECu);
    /* index 4: at 0, or at the map player */
    R(0) = (uint32_t)(int32_t)(int16_t)gm_u16(WM_POS_ZERO_FLAG);
    if (CMPS(R(0), 1) == 0) {
        NV_R(29, gm_u32(R(30) + SE_PLY_4)); NV_R(31, 0); LF(0, F_ZERO);
        STF(R(29) + SO_POS2D, 0); STF(sp + 40, 0); STF(sp + 44, 0); STF(R(29) + SO_POS2D + 4, 0);
        se_snd_calc(GM_PASS, sp, 29, 31, 28, 112, 0x8010477Cu);
    } else {
        R(4) = gm_u32(WM_PLAYER_P); R(3) = sp + 16; NV_R(29, gm_u32(R(30) + SE_PLY_4)); R(4) += WM_PLY_POS;
        BL(0x801048F0u, hle_fn_8006A5E0);
        LF(0, sp + 16); NV_R(31, 0); STF(R(29) + SO_POS2D, 0); LF(0, sp + 20); STF(R(29) + SO_POS2D + 4, 0);
        se_snd_calc(GM_PASS, sp, 29, 31, 28, 80, 0x80104910u);
    }
    /* each walker shown: its player's object at it */
    R(3) = gm_u32(WM_PLAYER_P); NV_R(31, gm_u32(R(3) + WM_PLY_NEXT));
    for (;;) {
        if (CMPS(R(31), 0) == 0) break;
        GM_LOOP();
        R(0) = gm_u8(R(31) + WM_PLY_SHOWN);
        if (CMPS(R(0), 0) != 0) {
            R(5) = gm_u32(R(31) + WM_PLY_INFO); R(3) = sp + 8; R(4) = R(31) + WM_PLY_POS; R(5) = gm_u32(R(5) + 4);
            R(0) = gm_u8(R(5) + 337); R(0) = LSL2(R(0)); R(5) = R(30) + R(0); NV_R(29, gm_u32(R(5) + SE_PLY));
            BL(0x80104AA8u, hle_fn_8006A5E0);
            LF(0, sp + 8); NV_R(28, 0); STF(R(29) + SO_POS2D, 0); LF(0, sp + 12); STF(R(29) + SO_POS2D + 4, 0);
            se_snd_calc(GM_PASS, sp, 29, 28, 26, 48, 0x80104AC8u);
        }
        NV_R(31, gm_u32(R(31) + WM_PLY_NEXT));
    }
    /* the map's object at the world's actor (by use) */
    R(3) = gm_u8(WM_WORLD); BL(0x80104C38u, hle_fn_800FD180);
    R(3) &= 0xFFFFu; R(4) = 0; BL(0x80104C44u, hle_search__7fBase_cF6ActorsP7fBase_c);
    const int none = CMPS(R(3), 0) == 0;
    R(4) = R(3);
    if (!none) {
        R(3) = sp + 32; R(4) += WM_PLY_POS; BL(0x80104C5Cu, hle_fn_8006A5E0);
        R(3) = gm_u32(R(30) + SE_MAP_OBJ); R(4) = sp + 32; se_vcall(GM_PASS, 0x80104C74u, VT_SET_POS);
    }
    /* the active entries */
    NV_R(28, R(30)); NV_R(26, 0);
    for (;;) {
        R(0) = gm_u8(R(28) + E_ACTIVE);
        if (CMPS(R(0), 0) != 0) { R(3) = R(30); R(4) = R(26); BL(0x80104C94u, hle_fn_80104CC0); }
        NV_R(26, R(26) + 1); NV_R(28, R(28) + SE_ENT_SIZE);
        if (CMPS(R(26), SE_ENTRIES) < 0) { GM_LOOP(); continue; }
        break;
    }
    R(11) = sp + 208;
}
/* 0x80104CC0 (by use): an entry's frame - its position, then hold / start its sound */
static void se_entry(GM_CTX, gptr self, uint32_t i) {
    I2_FN(0x80104CC0u);
    gptr sp = gm_frame_sp;
    LF(0, F_ZERO); R(0) = (uint32_t)((int32_t)i * SE_ENT_SIZE); NV_R(31, self); NV_R(30, self + R(0));
    STF(sp + 24, 0); STF(sp + 28, 0);
    R(4) = gm_u32(R(30) + E_SRC_A);
    if (CMPS(R(4), 0) != 0 && (R(5) = gm_u32(R(30) + E_SRC_B), CMPS(R(5), 0) != 0)) {
        R(3) = sp + 32; BL(0x80104D10u, hle_fn_800FC4F0);
        LF(0, sp + 32); R(3) = sp + 16; STF(R(30) + E_POS, 0); R(4) = R(30) + E_POS;
        LF(0, sp + 36); STF(R(30) + E_POS + 4, 0); LF(0, sp + 40); STF(R(30) + E_POS + 8, 0);
        BL(0x80104D34u, hle_fn_8006A5E0);
        LF(1, sp + 16); LF(0, sp + 20); STF(sp + 24, 1); STF(sp + 28, 0);
    } else if (R(5) = gm_u32(R(30) + E_SRC_POS), CMPS(R(5), 0) != 0) {
        LF(0, R(5)); R(3) = sp + 8; STF(R(30) + E_POS, 0); R(4) = R(30) + E_POS;
        LF(0, R(5) + 4); STF(R(30) + E_POS + 4, 0); LF(0, R(5) + 8); STF(R(30) + E_POS + 8, 0);
        BL(0x80104D78u, hle_fn_8006A5E0);
        LF(1, sp + 8); LF(0, sp + 12); STF(sp + 24, 1); STF(sp + 28, 0);
    }
    R(4) = gm_u32(R(30) + E_ID); R(3) = R(31); BL(0x80104D94u, hle_fn_801056C0);
    const int none = CMPS(R(3), 0) == 0;
    NV_R(29, R(3));
    if (none) return;
    R(4) = gm_u32(R(30) + E_ID); R(3) = R(31); BL(0x80104DACu, hle_fn_80105A20);
    static const int kinds[] = { 0, 2, 3, 4, 5 };
    switch (se_chain(GM_PASS, R(3), kinds, 5)) {
    case 0:                                     /* a player's object */
        R(0) = gm_u32(R(30) + E_ID);
        if (CMPS(R(0), 12) == 0) {              /* (sound 12: always index 4) */
            R(4) = gm_u32(R(30) + E_PLY_KIND); R(3) = R(31); BL(0x80104DF0u, hle_fn_80105B90);
            R(5) = gm_u32(R(31) + SE_PLY_4); R(4) = R(29); R(6) = 0; gm_set_u32(R(5) + SO_176, R(3));
            R(3) = gm_u32(R(31) + SE_PLY_4); R(5) = gm_u32(R(30) + E_ARG);
            R(5) = (uint32_t)(int32_t)(int16_t)gm_u16(R(5));
            se_vcall(GM_PASS, 0x80104E1Cu, VT_HOLD_ARG);
            break;
        }
        R(4) = gm_u32(R(30) + E_PLY_KIND); R(3) = R(31); BL(0x80104E2Cu, hle_fn_80105B90);
        R(0) = gm_u32(R(30) + E_OBJ); R(0) = LSL2(R(0)); R(4) = R(31) + R(0); R(4) = gm_u32(R(4) + SE_PLY);
        gm_set_u32(R(4) + SO_176, R(3));
        R(3) = gm_u32(R(30) + E_ARG);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(30) + E_OBJ); R(4) = R(29); R(5) = (uint32_t)(int32_t)(int16_t)gm_u16(R(3)); R(6) = 0;
            R(0) = LSL2(R(0)); R(3) = R(31) + R(0); R(3) = gm_u32(R(3) + SE_PLY);
            se_vcall(GM_PASS, 0x80104E78u, VT_HOLD_ARG);
        } else {
            R(0) = gm_u32(R(30) + E_OBJ); R(4) = R(29); R(5) = 0;
            R(0) = LSL2(R(0)); R(3) = R(31) + R(0); R(3) = gm_u32(R(3) + SE_PLY);
            se_vcall(GM_PASS, 0x80104EA4u, VT_HOLD);
        }
        break;
    case 1:                                     /* the 2D object + 12, at the position */
        R(5) = gm_u32(R(30) + E_ARG);
        if (CMPS(R(5), 0) != 0) {
            R(3) = gm_u32(R(31) + SE_OBJ_2D_B); R(4) = R(29); R(7) = (uint32_t)(int32_t)(int16_t)gm_u16(R(5));
            R(6) = sp + 24; R(5) = 1; R(8) = gm_u32(R(30) + E_68);
            se_vcall(GM_PASS, 0x80104EDCu, VT_HOLD_ARG_POS);
        } else {
            R(3) = gm_u32(R(31) + SE_OBJ_2D_B); R(4) = R(29); R(6) = sp + 24; R(7) = gm_u32(R(30) + E_68); R(5) = 1;
            se_vcall(GM_PASS, 0x80104F04u, VT_HOLD_POS);
        }
        break;
    case 2:                                     /* the map's object */
        R(5) = gm_u32(R(30) + E_ARG);
        if (CMPS(R(5), 0) != 0) {
            R(3) = gm_u32(R(31) + SE_MAP_OBJ); R(4) = R(29); R(5) = (uint32_t)(int32_t)(int16_t)gm_u16(R(5));
            R(6) = gm_u32(R(30) + E_68);
            se_vcall(GM_PASS, 0x80104F34u, VT_HOLD_ARG);
        } else {
            R(3) = gm_u32(R(31) + SE_MAP_OBJ); R(4) = R(29); R(5) = gm_u32(R(30) + E_68);
            se_vcall(GM_PASS, 0x80104F54u, VT_HOLD);
        }
        break;
    case 3:                                     /* the 2D object + 8 */
        R(3) = gm_u32(R(31) + SE_OBJ_2D_A); R(4) = R(29); R(6) = sp + 24; R(5) = gm_u32(R(30) + E_84);
        R(7) = gm_u32(R(30) + E_68);
        se_vcall(GM_PASS, 0x80104F7Cu, VT_HOLD_POS);
        break;
    case 4:                                     /* the audio manager */
        R(3) = gm_u32(SND_AUDIO_MGR_P); R(4) = R(29); R(5) = 1; BL(0x80104F90u, fn_80195390);
        break;
    }
}

/* ================================================================== playing */
/* 0x80104FD0 (by use): hold a sound on a player's object */
static void se_hold(GM_CTX) {
    I2_FN(0x80104FD0u);
    NV_R(30, R(6)); NV_R(29, R(5)); NV_R(28, R(3));
    BL(0x80104FFCu, hle_fn_80105AB0);
    const int none = CMPS(R(3), SE_HOLD_NONE) == 0;
    NV_R(31, R(3));
    if (none) return;
    R(3) = R(28); R(4) = R(30); BL(0x80105014u, hle_fn_80105B90);
    R(0) = LSL2(R(29)); R(4) = R(31); R(7) = R(28) + R(0); R(5) = 0; R(6) = gm_u32(R(7) + SE_PLY);
    gm_set_u32(R(6) + SO_176, R(3)); R(3) = gm_u32(R(7) + SE_PLY);
    BL(0x80105034u, fn_8019AAB0__11SndObjctPlyFUli_8019A970);
}
/* 0x80105060 (by use): a player's footstep (f1 the argument) */
static void se_foot(GM_CTX) {
    I2_FN(0x80105060u);
    gptr sp = gm_frame_sp;
    ctx->f[31].u = ctx->f[1].u;
    NV_R(27, R(3)); NV_R(28, R(4)); NV_R(31, R(5)); NV_R(29, R(6));
    BL(0x80105090u, hle_fn_801056C0);
    const int none = CMPS(R(3), 0) == 0;
    NV_R(30, R(3));
    if (!none) {
        R(3) = R(27); R(4) = R(29); BL(0x801050A8u, hle_fn_80105B90);
        R(0) = LSL2(R(31)); R(4) = R(28); NV_R(31, R(27) + R(0)); R(5) = gm_u32(R(31) + SE_PLY);
        gm_set_u32(R(5) + SO_176, R(3)); R(3) = R(27);
        BL(0x801050C4u, hle_fn_80105A20);
        static const int k01[] = { 0, 1 };
        const int k = se_chain(GM_PASS, R(3), k01, 2);
        if (k == 0) {
            if (CMPS(R(28), 1) == 0) {
                if (CMPS(R(29), 0) == 0) { R(3) = R(27); R(4) = 2; BL(0x801050F4u, hle_fn_801056C0); NV_R(30, R(3)); }
                else if (CMPS(R(29), 3) == 0) { R(3) = R(27); R(4) = 3; BL(0x80105110u, hle_fn_801056C0); NV_R(30, R(3)); }
            }
            if (CMPS(R(28), 8) == 0 && CMPS(R(29), 5) == 0) {
                R(3) = R(27); R(4) = 13; BL(0x80105130u, hle_fn_801056C0); NV_R(30, R(3));
            }
            R(3) = gm_u32(R(31) + SE_PLY); R(4) = R(30); R(5) = 0;
            se_vcall(GM_PASS, 0x80105150u, VT_START);
        } else if (k == 1) {
            if (CMPS(R(29), 5) == 0) {
                R(3) = R(27); R(4) = 24; BL(0x80105168u, hle_fn_801056C0);
                ctx->f[1].u = ctx->f[31].u; R(4) = R(3); R(3) = gm_u32(R(31) + SE_PLY); R(5) = 0;
                BL(0x8010517Cu, startFootSound__11SndObjctPlyFUlfUl_8019A6D0);
            } else {
                ctx->f[1].u = ctx->f[31].u; R(3) = gm_u32(R(31) + SE_PLY); R(4) = R(30); R(5) = 0;
                BL(0x80105194u, startFootSound__11SndObjctPlyFUlfUl_8019A6D0);
            }
        }
    }
    R(11) = sp + 40;
}
/* 0x801051D0 (by use): playSound at the position from fn_800FC4F0(r5, r6) */
static void se_play_at(GM_CTX) {
    I2_FN(0x801051D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(7)); NV_R(30, R(4)); R(4) = R(5); R(5) = R(6); NV_R(29, R(3)); R(3) = sp + 8;
    BL(0x80105204u, hle_fn_800FC4F0);
    R(3) = R(29); R(4) = R(30); R(6) = R(31); R(5) = sp + 8;
    BL(0x80105218u, hle_playSound__14dWmSeManager_cFiRC7mVec3_ci);
}
/* 0x80105240 playSound(int, const mVec3_c &, int) */
static void se_playSound(GM_CTX) {
    I2_FN(0x80105240u);
    gptr sp = gm_frame_sp;
    NV_R(27, R(3)); NV_R(28, R(4)); NV_R(29, R(5)); NV_R(30, R(6));
    BL(0x80105268u, hle_fn_801056C0);
    const int none = CMPS(R(3), 0) == 0;
    NV_R(31, R(3));
    if (!none) {
        R(3) = R(27); R(4) = R(28); BL(0x80105280u, hle_fn_80105A20);
        static const int kinds[] = { 2, 3, 4, 5, 6 };
        switch (se_chain(GM_PASS, R(3), kinds, 5)) {
        case 0:
            R(4) = R(29); R(3) = sp + 16; BL(0x801052B8u, hle_fn_8006A5E0);
            R(3) = gm_u32(R(27) + SE_OBJ_2D_B); R(4) = R(31); R(6) = R(30); R(5) = sp + 16;
            se_vcall(GM_PASS, 0x801052D8u, VT_START_2D);
            break;
        case 1:
            R(3) = gm_u32(R(27) + SE_MAP_OBJ); R(4) = R(31); R(5) = R(30);
            se_vcall(GM_PASS, 0x801052F8u, VT_START);
            break;
        case 2:
            R(4) = R(29); R(3) = sp + 8; BL(0x80105308u, hle_fn_8006A5E0);
            R(3) = gm_u32(R(27) + SE_OBJ_2D_A); R(4) = R(31); R(6) = R(30); R(5) = sp + 8;
            se_vcall(GM_PASS, 0x80105328u, VT_START_2D);
            break;
        case 3:
            R(3) = gm_u32(SND_AUDIO_MGR_P); R(4) = R(31); R(5) = R(30); BL(0x8010533Cu, fn_80195370);
            break;
        case 4:
            R(3) = gm_u32(SND_AUDIO_MGR_P); R(4) = R(31); BL(0x8010534Cu, StopSoundBasic_801954A0);
            break;
        }
    }
    R(11) = sp + 48;
}
/* 0x80105370 (by use): stop a sound */
static void se_stop(GM_CTX) {
    I2_FN(0x80105370u);
    NV_R(30, R(4)); NV_R(29, R(3));
    BL(0x80105394u, hle_fn_801056C0);
    const int none = CMPS(R(3), 0) == 0;
    NV_R(31, R(3));
    if (none) return;
    R(3) = R(29); R(4) = R(30); BL(0x801053ACu, hle_fn_80105A20);
    static const int kinds[] = { 2, 3, 4 };
    switch (se_chain(GM_PASS, R(3), kinds, 3)) {
    case 0: R(3) = gm_u32(R(29) + SE_OBJ_2D_B); R(4) = R(31); BL(0x801053D4u, fn_80199810); break;
    case 1: R(3) = gm_u32(R(29) + SE_MAP_OBJ); R(4) = R(31); BL(0x801053E4u, fn_80197E30); break;
    case 2: R(3) = gm_u32(R(29) + SE_OBJ_2D_A); R(4) = R(31); BL(0x801053F4u, fn_80198AE0); break;
    }
}
/* 0x80105410 (by use): an entry held from fn_800FC4F0's position (r5 the argument, r6 / r7
   its sources, r8 -> + 84, r9 -> + 68) */
static void se_hold_at(GM_CTX) {
    I2_FN(0x80105410u);
    gptr sp = gm_frame_sp;
    R(10) = sp + 8; gm_set_u32(sp + 8, R(9)); R(9) = R(8); R(8) = 0;
    BL(0x80105430u, hle_fn_80105480);
}
/* 0x80105440 playSound(int, int, const mVec3_c &, int, int): an entry following a position */
static void se_playSound_held(GM_CTX) {
    I2_FN(0x80105440u);
    gptr sp = gm_frame_sp;
    R(9) = R(7); R(7) = 0; R(10) = sp + 8; gm_set_u32(sp + 8, R(8)); R(8) = R(6); R(6) = 0;
    BL(0x80105468u, hle_fn_80105480);
}
/* 0x80105480 (by use): take an entry for a sound - the index, -1 if none is free or no sound */
static void se_entry_add(GM_CTX) {
    I2_FN(0x80105480u);
    gptr sp = gm_frame_sp;
    NV_R(24, R(3)); NV_R(25, R(4)); NV_R(26, R(5)); NV_R(27, R(6));
    NV_R(28, R(7)); NV_R(29, R(8)); NV_R(30, R(9)); NV_R(31, R(10));
    BL(0x801054B8u, hle_fn_801055F0);
    if (CMPS(R(3), 0) < 0) R(3) = 0xFFFFFFFFu;
    else if (CMPS(R(25), SE_NONE) == 0) R(3) = 0xFFFFFFFFu;
    else {
        R(0) = (uint32_t)((int32_t)R(3) * SE_ENT_SIZE); R(6) = gm_u32(R(31)); R(5) = 4; R(4) = 7; R(7) = R(24) + R(0);
        gm_set_u32(R(7) + E_ID, R(25)); R(0) = 1; gm_set_u32(R(7) + E_SRC_A, R(27)); gm_set_u32(R(7) + E_SRC_B, R(28));
        gm_set_u32(R(7) + E_SRC_POS, R(29)); gm_set_u32(R(7) + E_ARG, R(26)); gm_set_u32(R(7) + E_68, R(6));
        gm_set_u32(R(7) + E_OBJ, R(5)); gm_set_u32(R(7) + E_PLY_KIND, R(4)); gm_set_u8(R(7) + E_ACTIVE, (uint8_t)R(0));
        gm_set_u32(R(7) + E_84, R(30));
    }
    R(11) = sp + 48;
}
/* 0x80105530 (by use): take an entry for a player's object (r6) and kind (r7) */
static void se_entry_add_ply(GM_CTX) {
    I2_FN(0x80105530u);
    gptr sp = gm_frame_sp;
    NV_R(27, R(3)); NV_R(28, R(4)); NV_R(29, R(5)); NV_R(30, R(6)); NV_R(31, R(7));
    BL(0x8010555Cu, hle_fn_801055F0);
    if (CMPS(R(3), 0) < 0) R(3) = 0xFFFFFFFFu;
    else if (CMPS(R(28), SE_NONE) == 0) R(3) = 0xFFFFFFFFu;
    else {
        R(5) = (uint32_t)((int32_t)R(3) * SE_ENT_SIZE); R(4) = 0; R(0) = 1; R(5) = R(27) + R(5);
        gm_set_u32(R(5) + E_ID, R(28)); gm_set_u32(R(5) + E_SRC_A, R(4)); gm_set_u32(R(5) + E_SRC_B, R(4));
        gm_set_u32(R(5) + E_SRC_POS, R(4)); gm_set_u32(R(5) + E_ARG, R(29)); gm_set_u32(R(5) + E_68, R(0));
        gm_set_u32(R(5) + E_OBJ, R(30)); gm_set_u32(R(5) + E_PLY_KIND, R(31)); gm_set_u8(R(5) + E_ACTIVE, (uint8_t)R(0));
        gm_set_u32(R(5) + E_84, R(0));
    }
    R(11) = sp + 32;
}
/* 0x801055D0 endSound(int) */
static void se_endSound(GM_CTX) {
    R(0) = (uint32_t)((int32_t)R(4) * SE_ENT_SIZE); R(4) = 0; R(3) += R(0); gm_set_u8(R(3) + E_ACTIVE, 0);
}
/* 0x801055F0 (by use): the first free entry, -1 if all 30 are used (ten a round) */
static void se_free_entry(GM_CTX) {
    R(0) = 3; R(4) = 0; ctx->ctr = R(0);
    for (;;) {
        for (uint32_t k = 0; k < 10; k++) {
            if (k) R(4) += 1;
            R(0) = gm_u8(R(3) + E_ACTIVE + SE_ENT_SIZE * k);
            if (CMPS(R(0), 0) == 0) goto found;
        }
        R(3) += 10 * SE_ENT_SIZE; R(4) += 1;
        if (--ctx->ctr != 0) { GM_LOOP(); continue; }
        break;
    }
found:
    if (CMPS(R(4), SE_ENTRIES) == 0) { R(3) = 0xFFFFFFFFu; return; }
    R(3) = R(4);
}

/* ================================================================== the unit's static object */
static void se_sinit(GM_CTX) {
    I2_FN(0x80105F40u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80320000u; LF(2, F_2160); R(6) = SE_STATIC; LF(1, F_M30); R(4) = 0x80100000u; LF(0, F_M478);
    R(5) = 0x80370000u; R(0) = gm_u32(OBJ_INIT_12); R(4) = 0x80105FB0u; gm_set_u32(R(6) + 12, R(0));
    R(5) = SE_STATIC_REC; R(3) = 0;
    STF(sp + 8, 2); STF(sp + 12, 1); STF(sp + 16, 0);
    STF(R(6) + 24, 2); STF(R(6) + 28, 1); STF(R(6) + 32, 0);
    BL(0x80105F98u, __register_global_object_802DC780);
    R(0) = gm_u32(OBJ_INIT_G); gm_set_u32(SE_STATIC_P, R(0));
}

/* ================================================================== hle entry points
   Verified memory: the manager (its entries). Left out of RT_GM_VERIFY: create, init and the
   destructors (they allocate / free), and the ones that start sounds (they can't run twice the
   same way) - the strict A/B covers them. */
#define A(i) GM_ARG(i)
#define SE_MEM A(0), SE_SIZE
static void se_selftest(GM_CTX);
GM_HLE_INT (fn_80103E40, 0, 0)          { se_selftest(GM_PASS); se_create(GM_PASS); }
GM_HLE_INT (fn_80103EC0, 0, 0)          { }
GM_HLE_INT (fn_80103ED0, 0, 0)          { se_ent_dtor(GM_PASS); }
GM_HLE_VOID(fn_80103F10, 0, 0)          { se_destroy(GM_PASS); }
GM_HLE_INT (fn_80104050, 0, 0)          { se_obj_dtor(GM_PASS); }
GM_HLE_INT (fn_801040D0, 0, 0)          { se_dtor(GM_PASS); }
GM_HLE_VOID(fn_80104140, 0, 0)          { se_init(GM_PASS, A(0)); }
/* RT_TEST_WMSE="frame,sound[;...]": a directed test - playSound(sound, the map player's position, 0)
   called at those frames from the update (before it, in the native and the PowerPC runs alike),
   the registers put back: our inputs play none of the kinds 2-6. Inert without the variable. */
static void se_test(GM_CTX) {
    static const char *e RT_LOCAL; static int init RT_LOCAL, next RT_LOCAL;
    if (!init) { init = 1; e = getenv("RT_TEST_WMSE"); }
    if (!e) return;
    static int seen RT_LOCAL;
    if (!seen) { seen = 1; rt_log("test", "the world map's sound update from frame %llu", (unsigned long long)g_frames_presented); }
    const char *q = e; int k = 0;
    for (; *q; k++) {
        unsigned long long f; int snd, n = 0;
        if (sscanf(q, "%llu,%d%n", &f, &snd, &n) != 2) return;
        if (k == next && g_frames_presented >= f) {
            const ppc_context keep = *ctx;
            GM_CALL(0x80105240u, 4, R(3), (uint32_t)snd, gm_u32(WM_PLAYER_P) + WM_PLY_POS, 0u);
            *ctx = keep; next++;
            rt_log("test", "dWmSeManager_c::playSound(%d) at frame %llu", snd, (unsigned long long)g_frames_presented);
            return;
        }
        q += n; if (*q == ';') q++;
    }
}
static void fn_801045A0_native(ppc_context *ctx, uint8_t *base);
GM_HLE(fn_801045A0) {                           /* (GM_HLE_VOID's, with the test first) */
    se_test(GM_PASS);
    if (gm_verifying()) { const gptr r_[] = { 0, 0 }; gm_verify("fn_801045A0", ctx, base, fn_801045A0_native, orig_fn_801045A0, r_, 1, 0); }
    else fn_801045A0_native(ctx, base);
}
static void fn_801045A0_native(ppc_context *ctx, uint8_t *base) { se_update(GM_PASS, A(0)); }
GM_HLE_VOID(fn_80104CC0, 0, 0)          { se_entry(GM_PASS, A(0), A(1)); }
GM_HLE_VOID(fn_80104FB0, 0, 0)          { R(5) = (uint32_t)(int32_t)(int16_t)R(5); holdSound__11SndObjctPlyFUlsUl_8019A310(ctx, base); }
GM_HLE_VOID(fn_80104FC0, 0, 0)          { holdSound__11SndObjctPlyFUlUl_8019A0A0(ctx, base); }
GM_HLE_VOID(fn_80104FD0, 0, 0)          { se_hold(GM_PASS); }
GM_HLE_VOID(fn_80105060, 0, 0)          { se_foot(GM_PASS); }
GM_HLE_VOID(fn_801051B0, 0, 0)          { startSound__11SndObjctPlyFUlUl_80199FB0(ctx, base); }
GM_HLE_INT (fn_801051C0, 0, 0)          { hle_fn_80105530(ctx, base); }
GM_HLE_VOID(fn_801051D0, 0, 0)          { se_play_at(GM_PASS); }
GM_HLE_VOID(playSound__14dWmSeManager_cFiRC7mVec3_ci, 0, 0)   { se_playSound(GM_PASS); }
GM_HLE_VOID(fn_80105370, 0, 0)          { se_stop(GM_PASS); }
GM_HLE_INT (fn_80105410, SE_MEM)        { se_hold_at(GM_PASS); }
GM_HLE_INT (playSound__14dWmSeManager_cFiiRC7mVec3_cii, SE_MEM) { se_playSound_held(GM_PASS); }
GM_HLE_INT (fn_80105480, SE_MEM)        { se_entry_add(GM_PASS); }
GM_HLE_INT (fn_80105530, SE_MEM)        { se_entry_add_ply(GM_PASS); }
GM_HLE_VOID(endSound__14dWmSeManager_cFi, SE_MEM) { se_endSound(GM_PASS); }
GM_HLE_INT (fn_801055F0, 0, 0)          { se_free_entry(GM_PASS); }
GM_HLE_INT (fn_801056C0, 0, 0)          { se_id(GM_PASS); }
GM_HLE_INT (fn_80105A20, 0, 0)          { se_kind(GM_PASS); }
GM_HLE_INT (fn_80105AB0, 0, 0)          { se_hold_id(GM_PASS); }
GM_HLE_INT (fn_80105B40, 0, 0)          { se_ply_kind(GM_PASS); }
GM_HLE_INT (fn_80105B90, 0, 0)          { se_kind_b(GM_PASS); }
GM_HLE_INT (fn_80105C10, 0, 0)          { se_id_world(GM_PASS); }
GM_HLE_INT (fn_80105EE0, 0, 0)          { se_not_playing(GM_PASS); }
GM_HLE_VOID(fn_80105F30, 0, 0)          { R(5) = (uint32_t)(int32_t)(int16_t)R(5); startSound__11SndObjctPlyFUlsUl_8019A1F0(ctx, base); }
GM_HLE_VOID(fn_80105F40, 0, 0)          { se_sinit(GM_PASS); }
GM_HLE_VOID(fn_80105FB0, 0, 0)          {
    R(3) = 0x80320000u; R(4) = 0x80010000u; R(3) = SE_STATIC; R(5) = 36; R(4) = SE_STATIC_DT; R(6) = 1;
    __destroy_arr_802DCA98(ctx, base);
}

/* ================================================================== self-test (RT_GM_SELFTEST=wmse)
   The sound tables over every index (and the world: 0-8), the entries' allocation, end and search
   on a scratch manager (entries active at random, sometimes all of them). */
#define SE_SCRATCH 0x80380000u
static const gm_test_t se_tests[] = {
    GM_TEST(fn_801056C0, 0, "u"), GM_TEST(fn_80105C10, 0, "x"), GM_TEST(fn_80105A20, 0, "u"),
    GM_TEST(fn_80105AB0, 0, "h"), GM_TEST(fn_80105B40, 0, "q"), GM_TEST(fn_80105B90, 0, "q"),
    GM_TEST(fn_801055F0, 0, ""), GM_TEST(fn_80105480, 0, "urrrrrP"), GM_TEST(fn_80105530, 0, "urrr"),
    GM_TEST(fn_80105410, 0, "urrrrr"), GM_TEST(playSound__14dWmSeManager_cFiiRC7mVec3_cii, 0, "urrrr"),
    GM_TEST(endSound__14dWmSeManager_cFi, 0, "t"),
};
static void se_randomize(GM_CTX, int round) {
    for (uint32_t a = 0; a < SE_SIZE + 64; a += 4) gm_set_u32(SE_SCRATCH + a, gm_rand());
    const uint32_t full = round % 4 == 0;
    for (uint32_t i = 0; i < SE_ENTRIES; i++)
        gm_set_u8(SE_SCRATCH + E_ACTIVE + SE_ENT_SIZE * i, (uint8_t)(full || gm_rand() % 8 != 0));
    gm_set_u8(WM_WORLD, (uint8_t)(gm_rand() % 9));
}
static uint32_t se_arg(char k) {
    if (k == 'u') return gm_rand() % 128;                       /* a world-map sound (also past 119, 121) */
    if (k == 'x') return 74 + gm_rand() % 12;                   /* around the per-world ones */
    if (k == 'h') return gm_rand() % 16;                        /* a held sound */
    if (k == 'q') return (uint32_t)((int32_t)(gm_rand() % 10) - 1);
    if (k == 't') return gm_rand() % SE_ENTRIES;
    if (k == 'r') return gm_rand();
    if (k == 'P') return SE_SCRATCH + SE_SIZE;                  /* (a word for + 68) */
    return 0xDEADBEEFu;
}
static void se_selftest(GM_CTX) {
    if (!gm_selftest_wanted("wmse")) return;
    const gptr r[] = { SE_SCRATCH, SE_SIZE + 64, WM_WORLD, 1 };
    const gm_selftest_t t = { "wmse", se_tests, (int)(sizeof se_tests / sizeof *se_tests), 300, r, 2, se_randomize, se_arg };
    gm_selftest(GM_PASS, &t);
}
