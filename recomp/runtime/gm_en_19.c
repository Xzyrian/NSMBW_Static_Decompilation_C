/* gm_en_19.c - d_enemiesNP's last units (linked 0x80AC9F70-0x80ACD1F7), the profiles built at
 * 0x80AC9F70-0x80ACCEB0: daEnWrturn_c (EN_WIRE_TURN and EN_BIG_WIRE_TURN: the castles' turning
 * fences, the small one a model, the big one background tiles), daEnWoodBox_c (EN_WOODBOX: the
 * wooden / iron boxes, a daEnBlockMain_c), daEnYajirushi_c (EN_YAJIRUSHI: an arrow sign's model)
 * and daEnZoom_c (EN_ZOOM: a zone for the camera): the game's own code (track B, gm.h,
 * docs/DECOMP.md; STOCK.md stage 6; HANDOFF_en-19.md). Functions that were in gm_en_enemies.c (the
 * module's transliteration: the two static inits) or recompiled only moved here.
 *
 * Names: the classes' from the StateID names their static inits register (daEnWrturn_c,
 * daEnWoodBox_c) or made from their profiles (daEnYajirushi_c, daEnZoom_c); the virtuals by their
 * vtable slots (fBase_c .. dEn_c, NSMBW-Decomp's headers - reference only); the states from the
 * sFStateID_c PTMFs; the rest by use (a name whose comment starts "probably" is a reading of its
 * calls and fields, not of every branch). Not here: the StateID template copies (gm_state_ids.c).
 * NSMBW-Decomp has no source for these units.
 *
 * Converted from the recompiled bodies by a script, the branches restructured (no PowerPC-branch
 * gotos; two loops entered at their tests; one skip flag where a branch leaves a nested
 * block), then named. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_wm_actors.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define WR_SIZE             2256        /* daEnWrturn_c */
#define WB_SIZE             1864        /* daEnWoodBox_c */
#define YA_SIZE             1360        /* daEnYajirushi_c */
#define ZM_SIZE             1328        /* daEnZoom_c */
#define PL_RANGE            0x1500      /* (a player's bytes a callback may change, as a verify range) */
#define WR_SID_BASE         0x80B1C880u /* (the static init's bss: the StateIDs and their destroy records) */
#define WR_SID_LEN          0x80        /* (WR_SID_REC_WAIT .. WR_SID_MOVE's end) */
#define WB_SID_BASE         0x80B1C900u /* (the static init's bss: the StateID and its destroy record) */
#define WB_SID_LEN          0x40        /* (WB_SID_REC_WAIT .. WB_SID_WAIT's end) */
#define WB_PHYS_LEN         0x38        /* (the two Physics::Info records, WB_PHYS_A and WB_PHYS_B) */
/* the fields (fBase_c's, dBaseActor_c's; the classes' own stay numeric - HANDOFF open item) */
#define FB_PROF_NAME        8           /* u16 fBase_c::mProfName */
#define FB_VTABLE           96          /* (fBase_c's vtable pointer) */
#define AC_POS_X            172         /* dBaseActor_c: mVec3_c mPos (x, y + 4, z + 8) (NSMBW-Decomp's member order) */
#define AC_POS_Y            176         /* dBaseActor_c: mPos.y */
#define AC_POS_Z            180         /* dBaseActor_c: mPos.z */
#define AC_SCALE_X          220         /* dBaseActor_c: mVec3_c mScale */
#define AC_SCALE_Y          224         /* dBaseActor_c: mScale.y */
#define AC_SCALE_Z          228         /* dBaseActor_c: mScale.z */
#define AC_SPEED_X          232         /* dBaseActor_c: mVec3_c mSpeed */
#define AC_SPEED_Y          236         /* dBaseActor_c: mSpeed.y */
#define AC_SPEED_Z          240         /* dBaseActor_c: mSpeed.z */
#define AC_ANGLE_X          256         /* dBaseActor_c: mAng3_c mAngle (s16 x, y + 2, z + 4) */
#define AC_ANGLE_Y          258         /* dBaseActor_c: mAngle.y */
#define AC_ANGLE_Z          260         /* dBaseActor_c: mAngle.z */
/* the addresses the bodies use (the units' data, the main program's) */
#define ACTOR_MNG_P         0x80429D40u /* dActorMng_c::m_instance */
#define BG_P                0x80429DD0u /* dBg_c::m_bg_p */
#define BLOCKMAIN_VTABLE    0x80301EA8u /* daEnBlockMain_c's vtable (the constructor's first store) */
#define EFF_ACTOR_MNG_P     0x80429EE8u /* dEffActorMng_c::m_instance */
#define EL_CTOR             0x809D2930u /* (the 12-byte array elements' constructor, by use) */
#define EL_DTOR             0x809A2EE0u /* (the 12-byte array elements' destructor, by use) */
#define EN_COLLISION_CB     0x80095950u /* dEn_c::collisionCallback (a function pointer) */
#define F_256               0x8042BB0Cu /* 256f (the main program's .sdata2, by use) */
#define F_80                0x8042BB08u /* 80f (the main program's .sdata2, by use) */
#define MHEAP_GAMEHEAPS     0x80377C48u /* mHeap::gameHeaps */
#define QUAKE_P             0x8042A008u /* dQuake_c::m_instance */
#define RES_MNG_P           0x8042A038u /* (the dResMng_c pointer: the archives) */
#define SC_STAGE_P          0x8042A1C8u /* dScStage_c::m_instance */
#define SND_OBJ_MAP_P       0x80429D60u /* dAudio::g_pSndObjMap */
#define WB_IRON_NAMES       0x80B10810u /* the iron box's model names by size (4 pointers: box_iron_2X2 ..) */
#define WB_PHYS_A           0x80B10724u /* a Physics::Info (rectangle, 3 callbacks: wb_physAbove_a ..) - the wooden box's */
#define WB_PHYS_B           0x80B10740u /* a Physics::Info (wb_physAbove_b ..) - the iron box's */
#define WB_PROFILE          0x80B10718u /* the profile EN_WOODBOX (its build first) and the unit's data after it */
#define WB_PTMF             0x80B10B68u /* the state's functions as PTMFs (finalize, execute, initialize of Wait) */
#define WB_RO_5970          0x80AD5970u /* 0xFFFFFFFF (rodata, by use) */
#define WB_RO_5978          0x80AD5978u /* u32 0 (rodata, by use) */
#define WB_RO_5988          0x80AD5988u /* u32 0 (rodata, by use) */
#define WB_RO_5998          0x80AD5998u /* u32 0 (rodata, by use) */
#define WB_RO_599C          0x80AD599Cu /* u32 0 (rodata, by use) */
#define WB_RO_59A0          0x80AD59A0u /* 128f (rodata, by use) */
#define WB_RO_59A4          0x80AD59A4u /* 128f (rodata, by use) */
#define WB_RO_59A8          0x80AD59A8u /* u32 0 (rodata, by use) */
#define WB_RO_59AC          0x80AD59ACu /* u32 0 (rodata, by use) */
#define WB_RO_59B0          0x80AD59B0u /* 384f (rodata, by use) */
#define WB_RO_59B4          0x80AD59B4u /* 300f (rodata, by use) */
#define WB_RO_59B8          0x80AD59B8u /* -80f (rodata, by use) */
#define WB_RO_59BC          0x80AD59BCu /* 0.5f (rodata, by use) */
#define WB_RO_59C0          0x80AD59C0u /* u32 0 (rodata, by use) */
#define WB_RO_59C4          0x80AD59C4u /* -4f (rodata, by use) */
#define WB_RO_59C8          0x80AD59C8u /* -0.1875f (rodata, by use) */
#define WB_RO_59CC          0x80AD59CCu /* -0.375f (rodata, by use) */
#define WB_RO_59D0          0x80AD59D0u /* 1f (rodata, by use) */
#define WB_RO_59D4          0x80AD59D4u /* 16f (rodata, by use) */
#define WB_RO_59D8          0x80AD59D8u /* -32f (rodata, by use) */
#define WB_RO_59DC          0x80AD59DCu /* 32f (rodata, by use) */
#define WB_RO_59E0          0x80AD59E0u /* 15f (rodata, by use) */
#define WB_RO_59E8          0x80AD59E8u /* u32 6 (rodata, by use) */
#define WB_RO_5A28          0x80AD5A28u /* u32 0 (rodata, by use) */
#define WB_RO_5A68          0x80AD5A68u /* 0.7f (rodata, by use) */
#define WB_RO_5A6C          0x80AD5A6Cu /* -16f (rodata, by use) */
#define WB_SID_DTOR         0x80ACC930u /* the StateID's destroy function (the template copy, gm_state_ids.c) */
#define WB_SID_REC_WAIT     0x80B1C900u /* (the destroy record of StateID_Wait) */
#define WB_SID_VTABLE       0x80B10BA8u /* sFStateID_c<daEnWoodBox_c>'s vtable */
#define WB_SID_WAIT         0x80B1C910u /* daEnWoodBox_c::StateID_Wait (sFStateID_c, its static init) */
#define WB_STR_GRAIN        0x80B10854u /* "Wm_ob_cmnboxgrain" */
#define WB_STR_IRON         0x80B10834u /* "box_iron" (the archive) */
#define WB_STR_IRON_BRRES   0x80B10820u /* "g3d/box_iron.brres" */
#define WB_STR_PIECE        0x80B10868u /* "Wm_ob_cmnboxpiece" */
#define WB_STR_SMOKE        0x80B10840u /* "Wm_ob_cmnboxsmoke" */
#define WB_STR_WAIT         0x80B10B8Cu /* "daEnWoodBox_c::StateID_Wait" */
#define WB_STR_WOOD         0x80B107C4u /* "box_wood" (the archive) */
#define WB_STR_WOOD_BRRES   0x80B107B0u /* "g3d/box_wood.brres" */
#define WB_VTABLE           0x80B1087Cu /* daEnWoodBox_c's vtable */
#define WB_WOOD_NAMES       0x80B107A0u /* the wooden box's model names by size (4 pointers: box_wood_2X2 ..) */
#define WR_BIG_MDL_VTABLE   0x80315BF8u /* (the big fence's model member's vtable, by use) */
#define WR_PROFILE          0x80B10380u /* the profile EN_WIRE_TURN (its build first), then EN_BIG_WIRE_TURN's (+ 12) and the unit's data */
#define WR_PTMF             0x80B10660u /* the states' functions as PTMFs (finalize, execute, initialize of Wait, then of Move: 12 bytes each) */
#define WR_RO_58B0          0x80AD58B0u /* 0xFFFFFFFF (rodata, by use) */
#define WR_RO_58BC          0x80AD58BCu /* u32 0 (rodata, by use) */
#define WR_RO_58E0          0x80AD58E0u /* u32 0 (rodata, by use) */
#define WR_RO_5904          0x80AD5904u /* 96f (rodata, by use) */
#define WR_RO_5908          0x80AD5908u /* 32f (rodata, by use) */
#define WR_RO_590C          0x80AD590Cu /* 48f (rodata, by use) */
#define WR_RO_5910          0x80AD5910u /* 24f (rodata, by use) */
#define WR_RO_5914          0x80AD5914u /* 1f (rodata, by use) */
#define WR_RO_5918          0x80AD5918u /* u32 0 (rodata, by use) */
#define WR_RO_5920          0x80AD5920u /* 7f (rodata, by use) */
#define WR_RO_5928          0x80AD5928u /* u32 3 (rodata, by use) */
#define WR_RO_5930          0x80AD5930u /* u32 3 (rodata, by use) */
#define WR_RO_5938          0x80AD5938u /* 0x008A008B (rodata, by use) */
#define WR_RO_593C          0x80AD593Cu /* 0.4f (rodata, by use) */
#define WR_RO_5940          0x80AD5940u /* 16384f (rodata, by use) */
#define WR_RO_5944          0x80AD5944u /* 0.1f (rodata, by use) */
#define WR_RO_5948          0x80AD5948u /* 0.0625f (rodata, by use) */
#define WR_RO_5950          0x80AD5950u /* (double) 2^52 + 2^31: the int-to-float constant (rodata, by use) */
#define WR_RO_5958          0x80AD5958u /* 0.00390625f (rodata, by use) */
#define WR_RO_595C          0x80AD595Cu /* 0x0200FE00 (rodata, by use) */
#define WR_RO_5960          0x80AD5960u /* 0x0600FA00 (rodata, by use) */
#define WR_SID_DTOR         0x80ACB680u /* the StateIDs' destroy function (the template copy, gm_state_ids.c) */
#define WR_SID_MOVE         0x80B1C8D0u /* daEnWrturn_c::StateID_Move (sFStateID_c, its static init) */
#define WR_SID_REC_MOVE     0x80B1C8C0u /* (the destroy record of StateID_Move) */
#define WR_SID_REC_WAIT     0x80B1C880u /* (the destroy record of StateID_Wait) */
#define WR_SID_VTABLE       0x80B106E0u /* sFStateID_c<daEnWrturn_c>'s vtable */
#define WR_SID_WAIT         0x80B1C890u /* daEnWrturn_c::StateID_Wait (sFStateID_c, its static init) */
#define WR_STR_ARC          0x80B103B0u /* "kanaami" (the archive) */
#define WR_STR_BRRES        0x80B10398u /* "g3d/kanaami.brres" */
#define WR_STR_MDL          0x80B103B8u /* "kanaami_small" (the small fence's model) */
#define WR_STR_MOVE         0x80B106C4u /* "daEnWrturn_c::StateID_Move" */
#define WR_STR_WAIT         0x80B106A8u /* "daEnWrturn_c::StateID_Wait" */
#define WR_VTABLE           0x80B103C8u /* daEnWrturn_c's vtable */
#define YA_RO_5A80          0x80AD5A80u /* 1f (rodata, by use) */
#define YA_RO_5A84          0x80AD5A84u /* u32 0 (rodata, by use) */
#define YA_RO_5A88          0x80AD5A88u /* 16f (rodata, by use) */
#define YA_STR_ARC          0x80B10C00u /* "arrow" (the archive and the model) */
#define YA_STR_BRRES        0x80B10BF0u /* "g3d/arrow.brres" */
#define YA_VTABLE           0x80B10C08u /* daEnYajirushi_c's vtable */
#define ZM_RO_5A90          0x80AD5A90u /* 16f (rodata, by use) */
#define ZM_RO_5A98          0x80AD5A98u /* (double) 2^52: the int-to-float constant (rodata, by use) */
#define ZM_VTABLE           0x80B10E98u /* daEnZoom_c's vtable */

/* ================================================================== daEnWrturn_c (wr, linked 0x80AC9F70-0x80ACB7FF) */

/* 0x80AC9F70: the profile's build (EN_WIRE_TURN): new daEnWrturn_c, its constructor inlined (the vtable WR_VTABLE; the big fence's model member at + 1412: an m3d::mdl_c pair with two arrays of 8 and 6 12-byte elements) */
static void wr_build(GM_CTX) {
    I2_FN(0x80AC9F70u);
    R(3) = 2256;
    BL(0x80AC9F94u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80AC9FA4u, hle___ct__5dEn_cFv);
        R(4) = 0x80B10000u;
        R(3) = R(29) + 1316;
        R(4) = WR_VTABLE;
        gm_set_u32(R(29) + FB_VTABLE, R(4));
        BL(0x80AC9FB8u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1344, R(30));
        R(3) = R(29) + 1348;
        BL(0x80AC9FC8u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = 0x80310000u;
        NV_R(28, R(29) + 1412);
        R(3) = WR_BIG_MDL_VTABLE;
        gm_set_u32(R(29) + 1412, R(3));
        R(3) = R(28) + 8;
        gm_set_u32(R(28) + 4, R(28));
        BL(0x80AC9FE4u, __ct__16dHeapAllocator_cFv_80069020);
        gm_set_u32(R(28) + 36, R(30));
        R(3) = R(28) + 40;
        BL(0x80AC9FF0u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, 0x809D0000u);
        NV_R(31, 0x809A0000u);
        R(3) = R(28) + 116;
        R(6) = 12;
        R(4) = EL_CTOR;
        R(5) = EL_DTOR;
        R(7) = 8;
        BL(0x80ACA010u, __construct_array_802DC9A0);
        R(3) = R(28) + 212;
        R(4) = EL_CTOR;
        R(5) = EL_DTOR;
        R(6) = 12;
        R(7) = 6;
        BL(0x80ACA028u, __construct_array_802DC9A0);
    }
    R(3) = R(29);
}

/* 0x80ACA050: the profile's build (EN_BIG_WIRE_TURN): the same code as wr_build */
static void wr_buildBig(GM_CTX) {
    I2_FN(0x80ACA050u);
    R(3) = 2256;
    BL(0x80ACA074u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80ACA084u, hle___ct__5dEn_cFv);
        R(4) = 0x80B10000u;
        R(3) = R(29) + 1316;
        R(4) = WR_VTABLE;
        gm_set_u32(R(29) + FB_VTABLE, R(4));
        BL(0x80ACA098u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1344, R(30));
        R(3) = R(29) + 1348;
        BL(0x80ACA0A8u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = 0x80310000u;
        NV_R(28, R(29) + 1412);
        R(3) = WR_BIG_MDL_VTABLE;
        gm_set_u32(R(29) + 1412, R(3));
        R(3) = R(28) + 8;
        gm_set_u32(R(28) + 4, R(28));
        BL(0x80ACA0C4u, __ct__16dHeapAllocator_cFv_80069020);
        gm_set_u32(R(28) + 36, R(30));
        R(3) = R(28) + 40;
        BL(0x80ACA0D0u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, 0x809D0000u);
        NV_R(31, 0x809A0000u);
        R(3) = R(28) + 116;
        R(6) = 12;
        R(4) = EL_CTOR;
        R(5) = EL_DTOR;
        R(7) = 8;
        BL(0x80ACA0F0u, __construct_array_802DC9A0);
        R(3) = R(28) + 212;
        R(4) = EL_CTOR;
        R(5) = EL_DTOR;
        R(6) = 12;
        R(7) = 6;
        BL(0x80ACA108u, __construct_array_802DC9A0);
    }
    R(3) = R(29);
}

/* 0x80ACA130: create (vtable + 0x08): the turning point (+ 1836 ..) from the position, the kind (+ 2220: 1 for EN_BIG_WIRE_TURN, its tiles' model, 0 the small fence's model), the collision, then StateID_Wait */
static void wr_create(GM_CTX) {
    I2_FN(0x80ACA130u);
    NV_R(31, WR_RO_58B0);
    NV_R(30, R(3));
    R(0) = gm_u16(R(3) + FB_PROF_NAME);
    LFS(3, R(3) + AC_POS_X);
    LFS(4, R(3) + AC_POS_Y);
    cr_cmp_u(ctx, 0, R(0), 0xA9u);
    LFS(0, R(3) + AC_POS_Z);
    STFS(R(3) + 1836, 3);
    STFS(R(3) + 1840, 4);
    STFS(R(3) + 1844, 0);
    if (CR_BIT(ctx, 2)) {
        LFS(0, WR_RO_5904);
        R(0) = 1;
        R(4) = 0x80430000u;
        LFS(2, WR_RO_5908);
        FS(3, F(3) - F(0));
        LFS(1, WR_RO_590C);
        LFS(0, F_80);
        FS(2, F(4) + F(2));
        gm_set_u32(R(3) + 2220, R(0));
        FS(0, F(1) + F(0));
        STFS(R(3) + 1836, 3);
        STFS(R(3) + 1840, 2);
        STFS(R(3) + 832, 0);
        STFS(R(3) + 836, 0);
    } else {
        LFS(0, WR_RO_5910);
        R(0) = 0;
        gm_set_u32(R(3) + 2220, R(0));
        FS(1, F(3) - F(0));
        FS(0, F(4) + F(0));
        STFS(R(3) + 1836, 1);
        STFS(R(3) + 1840, 0);
    }
    R(0) = gm_u32(R(3) + 2220);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x80ACA1E0u, hle_fn_3_127B20);
    } else {
        R(4) = 0;
        R(3) = R(3) + 1412;
        BL(0x80ACA1F0u, fn_800BBF10);
        R(4) = R(30);
        R(3) = R(30) + 328;
        R(5) = WR_RO_58E0;
        R(6) = 3;
        BL(0x80ACA204u, hle_fn_8008C440);
    }
    LFS(1, WR_RO_5914);
    R(4) = 0;
    R(0) = -1;
    LFS(0, WR_RO_5918);
    gm_set_u8(R(30) + 877, R(4));
    R(3) = R(30) + 328;
    STFS(R(30) + AC_SCALE_X, 1);
    STFS(R(30) + AC_SCALE_Y, 1);
    STFS(R(30) + AC_SCALE_Z, 1);
    STFS(R(30) + AC_POS_Z, 0);
    gm_set_u8(R(30) + 2248, R(0));
    gm_set_u8(R(30) + 2244, R(4));
    gm_set_u8(R(30) + 2249, R(0));
    gm_set_u8(R(30) + 2245, R(4));
    gm_set_u8(R(30) + 2250, R(0));
    gm_set_u8(R(30) + 2246, R(4));
    gm_set_u8(R(30) + 2251, R(0));
    gm_set_u8(R(30) + 2247, R(4));
    gm_set_u16(R(30) + 2234, R(4));
    gm_set_u16(R(30) + 2230, R(4));
    BL(0x80ACA258u, hle_ActivePhysics_AddToList);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(4) = 0x80B20000u;
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = WR_SID_WAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x80ACA274u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, WR_RO_5918);
    R(3) = 1;
    STFS(R(30) + 800, 0);
    STFS(R(30) + 804, 0);
}

/* 0x80ACA2A0: preExecute (vtable + 0x24): dEn_c's, then + 2230 (the caught actors' next slot) cleared */
static void wr_preExecute(GM_CTX) {
    I2_FN(0x80ACA2A0u);
    NV_R(31, R(3));
    BL(0x80ACA2B8u, beforeExecute__5dEn_cFv_80095240);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        R(0) = 0;
        gm_set_u16(R(31) + 2230, R(0));
        R(3) = 1;
    }
}

/* 0x80ACA2F0: execute (vtable + 0x20): the state machine's execute (+ 916), the big fence's tiles, the zone check, the caught players / actors cleared for the next frame */
static void wr_execute(GM_CTX) {
    I2_FN(0x80ACA2F0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80ACA318u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 2220);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31) + 1412;
        BL(0x80ACA32Cu, fn_800BBE10);
        R(3) = R(31) + 1412;
        R(4) = R(31) + 172;
        BL(0x80ACA338u, fn_800BBF70);
    }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80ACA344u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(4) = -1;
    gm_set_u8(R(31) + 2248, R(4));
    R(0) = 0;
    R(3) = 1;
    gm_set_u8(R(31) + 2249, R(4));
    gm_set_u8(R(31) + 2250, R(4));
    gm_set_u8(R(31) + 2251, R(4));
    gm_set_u32(R(31) + 1700, R(0));
    gm_set_u32(R(31) + 1704, R(0));
    gm_set_u32(R(31) + 1708, R(0));
    gm_set_u32(R(31) + 1712, R(0));
    gm_set_u32(R(31) + 1716, R(0));
    gm_set_u32(R(31) + 1720, R(0));
    gm_set_u32(R(31) + 1724, R(0));
    gm_set_u32(R(31) + 1728, R(0));
    gm_set_u32(R(31) + 1732, R(0));
    gm_set_u32(R(31) + 1736, R(0));
    gm_set_u32(R(31) + 1740, R(0));
    gm_set_u32(R(31) + 1744, R(0));
    gm_set_u32(R(31) + 1748, R(0));
    gm_set_u32(R(31) + 1752, R(0));
    gm_set_u32(R(31) + 1756, R(0));
    gm_set_u32(R(31) + 1760, R(0));
    gm_set_u32(R(31) + 1764, R(0));
    gm_set_u16(R(31) + 2230, R(0));
}

/* 0x80ACA3C0: draw (vtable + 0x2C): the small fence's model at its position and angle, or the big fence's tile model */
static void wr_draw(GM_CTX) {
    I2_FN(0x80ACA3C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2220);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(3) + AC_POS_X);
        LFS(2, R(3) + AC_POS_Y);
        LFS(3, R(3) + AC_POS_Z);
        R(3) = R(3) + 124;
        STFS(sp + 20, 1);
        STFS(sp + 24, 2);
        STFS(sp + 28, 3);
        BL(0x80ACA400u, PSMTXTrans_801C0BD0);
        R(0) = gm_u16(R(31) + AC_ANGLE_X);
        R(3) = R(31) + 124;
        gm_set_u16(sp + 16, R(0));
        R(4) = sp + 16;
        BL(0x80ACA414u, hle_applyRotationX__4mMtxFPs);
        R(0) = gm_u16(R(31) + AC_ANGLE_Y);
        R(3) = R(31) + 124;
        gm_set_u16(sp + 12, R(0));
        R(4) = sp + 12;
        BL(0x80ACA428u, hle_applyRotationY__4mMtxFPs);
        R(0) = gm_u16(R(31) + AC_ANGLE_Z);
        R(3) = R(31) + 124;
        gm_set_u16(sp + 8, R(0));
        R(4) = sp + 8;
        BL(0x80ACA43Cu, hle_applyRotationZ__4mMtxFPs);
        R(3) = R(31) + 1348;
        R(4) = R(31) + 124;
        BL(0x80ACA448u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(31) + 1348;
        R(4) = R(31) + 220;
        BL(0x80ACA454u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        R(3) = R(31) + 1348;
        R(4) = 0;
        BL(0x80ACA460u, hle_calcWorld__Q23m3d5mdl_cFb);
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80ACA474u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(3) = R(3) + 1412;
        BL(0x80ACA480u, fn_800BC010);
    }
    R(3) = 1;
}

/* 0x80ACA4A0: doDelete (vtable + 0x14): the big fence's tiles removed */
static void wr_doDelete(GM_CTX) {
    I2_FN(0x80ACA4A0u);
    R(0) = gm_u32(R(3) + 2220);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(3) + 1412;
        BL(0x80ACA4C0u, fn_800BC020);
    }
    R(3) = 1;
}

/* 0x80ACA4E0: the collision callback (self dCc_c, other dCc_c; the collision data's): a player on the fence (kind 1) that attacks it requests the turn (+ 2234), its side from the players' x (+ 2232); another actor (kind 3, not a profile 0x8D / 0xAA-0xAB) is listed in + 1700 .. (17) (by use) */
static void wr_ccCallback(GM_CTX) {
    I2_FN(0x80ACA4E0u);
    NV_R(30, gm_u32(R(4) + 4));
    NV_R(31, gm_u32(R(3) + 4));
    R(0) = gm_u8(R(30) + 908);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(4) = R(30) + 328;
        BL(0x80ACA510u, fn_8008C590);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x80ACA52Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = gm_u8(R(3) + 0);
            R(0) = (uint32_t)(int8_t)R(4);
            R(3) = R(31) + R(0);
            gm_set_u8(R(3) + 2248, R(4));
            R(0) = gm_u16(R(31) + 2234);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = R(30);
                BL(0x80ACA550u, hle_fn_80133640);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(30) + 4149);
                    LFS(1, R(30) + AC_POS_X);
                    LFS(0, R(31) + AC_POS_X);
                    cr_cmp_u(ctx, 0, R(0), 0x2u);
                    FS(1, F(1) - F(0));
                    if (CR_BIT(ctx, 2)) {
                        R(3) = 0x80AD0000u;
                        LFS(0, WR_RO_5918);
                        cr_fcmp(ctx, 0, F(1), F(0));
                        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                        if (CR_BIT(ctx, 2)) {
                            R(0) = 1;
                            gm_set_u16(R(31) + 2232, R(0));
                        } else {
                            R(0) = 0;
                            gm_set_u16(R(31) + 2232, R(0));
                        }
                    } else {
                        R(3) = 0x80AD0000u;
                        LFS(0, WR_RO_5918);
                        cr_fcmp(ctx, 0, F(1), F(0));
                        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                        if (CR_BIT(ctx, 2)) {
                            R(0) = 0;
                            gm_set_u16(R(31) + 2232, R(0));
                        } else {
                            R(0) = 1;
                            gm_set_u16(R(31) + 2232, R(0));
                        }
                    }
                    R(0) = 1;
                    gm_set_u16(R(31) + 2234, R(0));
                    R(3) = 1;
                    BL(0x80ACA5D4u, fn_80044AC0);
                }
            }
        }
    } else {
        cr_cmp_u(ctx, 0, R(0), 0x3u);
        if (CR_BIT(ctx, 2)) {
            BL(0x80ACA5E4u, fn_8008C590);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u16(R(30) + FB_PROF_NAME);
                cr_cmp_u(ctx, 0, R(3), 0x8Du);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(3) + 0x10000u;
                    R(0) = R(3) - 170;
                    R(0) = R(0) & 0xFFFFu;
                    cr_cmp_u(ctx, 0, R(0), 0x1u);
                    if (CR_BIT(ctx, 1)) {
                        return;
                    }
                }
                R(0) = gm_u16(R(31) + 2230);
                R(4) = gm_u32(R(30) + 0);
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(3) = R(31) + R(0);
                gm_set_u32(R(3) + 1700, R(4));
                R(3) = gm_u16(R(31) + 2230);
                R(0) = R(3) + 1;
                gm_set_u16(R(31) + 2230, R(0));
                R(0) = R(0) & 0xFFFFu;
                cr_cmp_u(ctx, 0, R(0), 0x11u);
                if (!CR_BIT(ctx, 0)) {
                    R(0) = 0;
                    gm_set_u16(R(31) + 2230, R(0));
                }
            }
        }
    }
}

/* 0x80ACA660: (this, player number; wr_checkTurn's): probably player i's offset from the fence (+ 1860 + 4i ..) and its state (+ 2240 + i), the player marked caught (+ 2244 + i) when it is on the fence (fn_801336E0) (by use) */
static void wr_catchPlayer(GM_CTX) {
    I2_FN(0x80ACA660u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = (uint32_t)(int8_t)R(4);
    BL(0x80ACA688u, hle_getPlayer__9daPyMng_cFi);
    NV_R(31, R(3));
    R(4) = R(29) + 172;
    BL(0x80ACA694u, hle_fn_801336E0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(31) + AC_POS_X);
        R(0) = (uint32_t)(int8_t)R(30);
        LFS(0, R(29) + AC_POS_X);
        R(3) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = R(29) + R(3);
        FS(0, F(1) - F(0));
        R(3) = R(29) + R(0);
        R(0) = 1;
        STFS(R(4) + 1860, 0);
        LFS(1, R(31) + AC_POS_Y);
        LFS(0, R(29) + AC_POS_Y);
        FS(0, F(1) - F(0));
        STFS(R(4) + 1876, 0);
        LFS(1, R(31) + AC_POS_Z);
        LFS(0, R(29) + AC_POS_Z);
        FS(0, F(1) - F(0));
        STFS(R(4) + 1892, 0);
        R(4) = gm_u8(R(31) + 4149);
        gm_set_u8(R(3) + 2240, R(4));
        gm_set_u8(R(3) + 2244, R(0));
    }
}

/* 0x80ACA710: (executeState_Wait's, each frame of the Wait state) when a turn was requested (+ 2234): the caught players (wr_catchPlayer) and the listed actors (+ 1700 ..: their offsets + 1908 .., heights + 2112 .., angles + 2180 ..) recorded, then StateID_Move (by use) */
static void wr_checkTurn(GM_CTX) {
    I2_FN(0x80ACA710u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u16(R(3) + 2234);
    NV_R(31, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        NV_R(24, 0);
        for (;;) {
            R(3) = R(31) + R(24);
            R(0) = gm_u8(R(3) + 2248);
            R(0) = (uint32_t)(int8_t)R(0);
            cr_cmp_s(ctx, 0, (int32_t)R(0), -1);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = (uint32_t)(int8_t)R(24);
                BL(0x80ACA758u, hle_fn_3_127890);
            }
            NV_R(24, R(24) + 1);
            cr_cmp_s(ctx, 0, (int32_t)R(24), 4);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        NV_R(28, 0);
        gm_set_u32(R(31) + 1768, R(28));
        R(3) = 0x80AD0000u;
        NV_R(27, R(31));
        gm_set_u32(R(31) + 1772, R(28));
        NV_R(26, R(31));
        NV_R(25, R(31));
        NV_R(29, WR_RO_5920);
        gm_set_u32(R(31) + 1776, R(28));
        NV_R(24, 0);
        NV_R(30, 1);
        gm_set_u32(R(31) + 1780, R(28));
        gm_set_u32(R(31) + 1784, R(28));
        gm_set_u32(R(31) + 1788, R(28));
        gm_set_u32(R(31) + 1792, R(28));
        gm_set_u32(R(31) + 1796, R(28));
        gm_set_u32(R(31) + 1800, R(28));
        gm_set_u32(R(31) + 1804, R(28));
        gm_set_u32(R(31) + 1808, R(28));
        gm_set_u32(R(31) + 1812, R(28));
        gm_set_u32(R(31) + 1816, R(28));
        gm_set_u32(R(31) + 1820, R(28));
        gm_set_u32(R(31) + 1824, R(28));
        gm_set_u32(R(31) + 1828, R(28));
        gm_set_u32(R(31) + 1832, R(28));
        for (;;) {
            R(3) = gm_u32(R(27) + 1700);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                BL(0x80ACA7D8u, hle_search__7fBase_cFUi);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(27) + 1700);
                    R(4) = 0;
                    gm_set_u32(R(26) + 1768, R(0));
                    R(0) = gm_u16(R(3) + FB_PROF_NAME);
                    cr_cmp_u(ctx, 0, R(0), 0x8Du);
                    if (CR_BIT(ctx, 2)) {
                        R(4) = 1;
                    }
                    R(0) = gm_u8(R(3) + 913);
                    cr_cmp_u(ctx, 0, R(0), 0x1u);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = rotl32(R(4), 2) & 0x3FCu;
                        LFS(0, R(29) + R(0));
                        FU(0) = FU(0) ^ 0x8000000000000000ull;
                        STFS(R(3) + AC_POS_Z, 0);
                    } else {
                        R(0) = rotl32(R(4), 2) & 0x3FCu;
                        LFS(0, R(29) + R(0));
                        STFS(R(3) + AC_POS_Z, 0);
                    }
                    LFS(1, R(3) + AC_POS_X);
                    LFS(0, R(31) + AC_POS_X);
                    FS(0, F(1) - F(0));
                    STFS(R(26) + 1908, 0);
                    LFS(1, R(3) + AC_POS_Y);
                    LFS(0, R(31) + AC_POS_Y);
                    FS(0, F(1) - F(0));
                    STFS(R(26) + 1976, 0);
                    LFS(1, R(3) + AC_POS_Z);
                    LFS(0, R(31) + AC_POS_Z);
                    FS(0, F(1) - F(0));
                    STFS(R(26) + 2044, 0);
                    NV_R(26, R(26) + 4);
                    LFS(0, R(3) + AC_POS_Y);
                    STFS(R(27) + 2112, 0);
                    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
                    gm_set_u16(R(25) + 2180, R(0));
                    NV_R(25, R(25) + 2);
                    gm_set_u32(R(3) + 1316, R(30));
                    gm_set_u32(R(3) + 388, R(28));
                }
            }
            NV_R(24, R(24) + 1);
            NV_R(27, R(27) + 4);
            cr_cmp_s(ctx, 0, (int32_t)R(24), 17);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        LFS(2, R(31) + AC_POS_X);
        R(4) = 0x80B20000u;
        LFS(1, R(31) + AC_POS_Y);
        R(3) = R(31);
        LFS(0, R(31) + AC_POS_Z);
        R(4) = WR_SID_MOVE;
        STFS(R(31) + 1848, 2);
        STFS(R(31) + 1852, 1);
        STFS(R(31) + 1856, 0);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80ACA8BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(11) = sp + 48;
}

/* 0x80ACA8E0: hitCallback_HipAttk (vtable + 0x118): true */
static void wr_hitCallback_HipAttk(GM_CTX) {
    R(3) = 1;
}

/* 0x80ACA8F0: the small fence's model (kanaami / kanaami.brres in its heap) and collision (by use) */
static void wr_createModel(GM_CTX) {
    I2_FN(0x80ACA8F0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, WR_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80ACA92Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = WR_STR_BRRES;
    R(3) = gm_u32(RES_MNG_P);
    R(4) = WR_STR_ARC;
    R(3) = R(3) + 4;
    BL(0x80ACA944u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(4) = WR_STR_MDL;
    BL(0x80ACA954u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1348;
    R(4) = sp + 8;
    R(5) = R(30) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80ACA974u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1348;
    BL(0x80ACA97Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1316;
    BL(0x80ACA984u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(5) = 0x80AD0000u;
    R(4) = R(30);
    R(3) = R(30) + 328;
    R(6) = 3;
    R(5) = WR_RO_58BC;
    BL(0x80ACA99Cu, hle_fn_8008C440);
}

/* 0x80ACA9C0: (this, set): the big fence's tiles placed in the background (BgGmBase::placeTile, rows x columns from the kind's tables) - set 0 / 1 picks the tile numbers (by use) */
static void wr_placeTiles(GM_CTX) {
    I2_FN(0x80ACA9C0u);
    gptr sp = gm_frame_sp;
    LFS(1, R(3) + 1836);
    R(5) = 0x80AD0000u;
    LFS(0, R(3) + 1840);
    R(5) = WR_RO_58B0;
    FU(1) = fctiw_bits(F(1), 1);
    NV_R(27, R(3));
    FU(0) = fctiw_bits(F(0), 1);
    NV_R(22, rotl32(R(4), 1) & 0xFFFFFFFEu);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(1)); }
    NV_R(23, WR_RO_5938);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    NV_R(25, WR_RO_5930);
    NV_R(31, gm_u32(sp + 12));
    NV_R(26, WR_RO_5928);
    NV_R(30, gm_u32(sp + 20));
    NV_R(28, 0);
    NV_R(29, R(31));
    NV_R(24, 0x80430000u);
    for (;;) {                                  /* (entered at its test) */
        R(0) = gm_u32(R(27) + 2220);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(0) = gm_u32(R(26) + R(0));
        cr_cmp_s(ctx, 0, (int32_t)R(28), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        R(0) = R(30) & 0xFFFFu;
        NV_R(20, 0);
        NV_R(21, (uint32_t)-(int32_t)R(0));
        for (;;) {                                  /* (entered at its test) */
            R(0) = gm_u32(R(27) + 2220);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(0) = gm_u32(R(25) + R(0));
            cr_cmp_s(ctx, 0, (int32_t)R(20), (int32_t)R(0));
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
            R(3) = gm_u32(BG_P);
            R(4) = R(31) & 0xFFFFu;
            R(7) = gm_u16(R(23) + R(22));
            R(5) = R(21) & 0xFFFFu;
            R(6) = 0;
            BL(0x80ACAA48u, hle_placeTile__8BgGmBaseFUsUsii);
            NV_R(31, R(31) + 16);
            NV_R(20, R(20) + 1);
        }
        NV_R(31, R(29));
        NV_R(30, R(30) - 16);
        NV_R(28, R(28) + 1);
    }
    R(11) = sp + 80;
}

/* 0x80ACAAA0: (this, angle, distance in f1): f1 = the offset of a point at that distance for the turn's angle (the kind's scale, the side + 2232) (by use) */
static void wr_turnOffset(GM_CTX) {
    I2_FN(0x80ACAAA0u);
    gptr sp = gm_frame_sp;
    FU(31) = FU(1);
    NV_R(31, WR_RO_58B0);
    NV_R(30, R(3));
    R(3) = R(4);
    BL(0x80ACAAD4u, abs_802DE514);
    R(4) = (uint32_t)(int16_t)R(3);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 16384);
    if (CR_BIT(ctx, 1)) {
        R(3) = 0x10000u;
        R(0) = R(3) - 32768;
        R(0) = R(0) - R(4);
        R(4) = (uint32_t)(int16_t)R(0);
    }
    R(0) = gm_u32(R(30) + 2220);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(4) ^ 0x80000000u;
        R(0) = 0x43300000u;
        gm_set_u32(sp + 12, R(3));
        { uint32_t ea_ = WR_RO_5950; FU(3) = ld64(base, ea_); }
        gm_set_u32(sp + 8, R(0));
        LFS(2, WR_RO_593C);
        { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
        LFS(1, WR_RO_5940);
        FS(3, F(0) - F(3));
        LFS(0, WR_RO_5904);
        FS(2, F(2) * F(3));
        FS(1, F(2) / F(1));
        FS(1, F(31) * F(1));
        FS(1, F(1) / F(0));
    } else {
        R(3) = R(4) ^ 0x80000000u;
        R(0) = 0x43300000u;
        gm_set_u32(sp + 12, R(3));
        { uint32_t ea_ = WR_RO_5950; FU(3) = ld64(base, ea_); }
        gm_set_u32(sp + 8, R(0));
        LFS(2, WR_RO_5944);
        { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
        LFS(1, WR_RO_5940);
        FS(3, F(0) - F(3));
        LFS(0, WR_RO_5948);
        FS(2, F(2) * F(3));
        FS(1, F(2) / F(1));
        FS(1, F(31) * F(1));
        FS(1, F(1) * F(0));
    }
    R(0) = gm_u16(R(30) + 2232);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        LFS(0, WR_RO_5914);
        FS(1, F(0) - F(1));
    } else {
        LFS(0, WR_RO_5914);
        FS(1, F(0) + F(1));
    }
}

/* 0x80ACABB0: (this, angle, i): probably the i-th caught actor (+ 1768 + 4i) moved round the turning point: its position from the turn's cos / sin and its recorded offset (by use) */
static void wr_moveActor(GM_CTX) {
    I2_FN(0x80ACABB0u);
    gptr sp = gm_frame_sp;
    NV_R(31, rotl32(R(5), 2) & 0xFFFFFFFCu);
    NV_R(27, R(3));
    R(3) = R(3) + R(31);
    NV_R(28, R(4));
    R(3) = gm_u32(R(3) + 1768);
    NV_R(29, R(5));
    BL(0x80ACABF8u, hle_search__7fBase_cFUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(29), 1) & 0xFFFFFFFEu;
        R(4) = R(27) + R(0);
        R(0) = (uint32_t)gm_s16(R(4) + 2180);
        R(0) = R(28) + R(0);
        gm_set_u16(R(3) + AC_ANGLE_Y, R(0));
        R(0) = gm_u32(R(27) + 2220);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 2)) {
            NV_R(31, R(27) + R(31));
            R(3) = R(27) + 1412;
            LFS(2, R(31) + 2044);
            R(4) = sp + 24;
            LFS(1, R(31) + 1976);
            R(5) = sp + 12;
            LFS(0, R(31) + 1908);
            STFS(sp + 24, 0);
            STFS(sp + 28, 1);
            STFS(sp + 32, 2);
            BL(0x80ACAC50u, fn_800BC070);
            LFS(1, R(27) + 1848);
            R(3) = R(27);
            LFS(0, sp + 12);
            FS(0, F(1) + F(0));
            STFS(R(30) + AC_POS_X, 0);
            LFS(1, R(27) + 1852);
            LFS(0, sp + 16);
            FS(0, F(1) + F(0));
            STFS(R(30) + AC_POS_Y, 0);
            LFS(1, R(27) + 1856);
            LFS(0, sp + 20);
            FS(0, F(1) + F(0));
            STFS(R(30) + AC_POS_Z, 0);
            LFS(1, R(31) + 1908);
            R(4) = (uint32_t)gm_s16(R(27) + AC_ANGLE_Y);
            BL(0x80ACAC90u, hle_fn_3_127CD0);
            STFS(R(30) + AC_SCALE_X, 1);
            STFS(R(30) + AC_SCALE_Y, 1);
            STFS(R(30) + AC_SCALE_Z, 1);
        } else {
            R(3) = R(27) + R(31);
            R(4) = sp + 10;
            LFS(30, R(3) + 1908);
            LFS(29, R(3) + 2044);
            gm_set_u16(sp + 10, R(28));
            { uint32_t ea_ = R(4) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
            NV_R(31, 0x80AD0000u);
            LFS(0, WR_RO_5958);
            FS(1, F(0) * F(1));
            BL(0x80ACACC8u, hle_CosFIdx__Q24nw4r4mathFf);
            gm_set_u16(sp + 8, R(28));
            R(3) = sp + 8;
            FU(31) = FU(1);
            { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
            LFS(0, WR_RO_5958);
            FS(1, F(0) * F(1));
            BL(0x80ACACE4u, hle_SinFIdx__Q24nw4r4mathFf);
            FS(5, F(31) * F(30));
            LFS(0, R(27) + 1848);
            FS(4, F(1) * F(29));
            R(3) = R(27);
            FS(2, F(1) * F(30));
            FS(3, F(31) * F(29));
            FS(4, F(5) + F(4));
            FU(1) = FU(30);
            FS(2, F(3) - F(2));
            FS(0, F(0) + F(4));
            STFS(R(30) + AC_POS_X, 0);
            LFS(0, R(27) + 1856);
            FS(0, F(0) + F(2));
            STFS(R(30) + AC_POS_Z, 0);
            R(4) = (uint32_t)gm_s16(R(27) + AC_ANGLE_Y);
            BL(0x80ACAD24u, hle_fn_3_127CD0);
            STFS(R(30) + AC_SCALE_X, 1);
            STFS(R(30) + AC_SCALE_Y, 1);
            STFS(R(30) + AC_SCALE_Z, 1);
        }
    }
    R(11) = sp + 64;
}

/* 0x80ACAD60: (this, angle): wr_moveActor for each caught actor up to the first empty slot (17) */
static void wr_moveActors(GM_CTX) {
    I2_FN(0x80ACAD60u);
    NV_R(30, 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(31, R(28));
    for (;;) {
        R(0) = gm_u32(R(31) + 1768);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) break;
        R(3) = R(28);
        R(4) = R(29);
        R(5) = R(30);
        BL(0x80ACADA8u, hle_fn_3_127DE0);
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 17);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
}

/* 0x80ACADE0: (this, angle): probably the caught actors let go at the turn's end: their angle, height and scale back, their collision restored (by use) */
static void wr_releaseActors(GM_CTX) {
    I2_FN(0x80ACADE0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80AD0000u;
    NV_R(31, 0x80090000u);
    LFS(31, WR_RO_5914);
    NV_R(26, R(4));
    NV_R(29, R(3));
    NV_R(28, R(3));
    NV_R(31, EN_COLLISION_CB);
    NV_R(27, 0);
    NV_R(30, 0);
    for (;;) {
        R(3) = gm_u32(R(29) + 1768);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            BL(0x80ACAE30u, hle_search__7fBase_cFUi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = (uint32_t)gm_s16(R(28) + 2180);
                R(0) = R(26) + R(0);
                gm_set_u16(R(3) + AC_ANGLE_Y, R(0));
                LFS(0, R(29) + 2112);
                STFS(R(3) + AC_POS_Y, 0);
                gm_set_u32(R(3) + 1316, R(30));
                STFS(R(3) + AC_SCALE_X, 31);
                STFS(R(3) + AC_SCALE_Y, 31);
                STFS(R(3) + AC_SCALE_Z, 31);
                gm_set_u32(R(3) + 388, R(31));
            }
        }
        NV_R(27, R(27) + 1);
        NV_R(28, R(28) + 2);
        cr_cmp_s(ctx, 0, (int32_t)R(27), 17);
        NV_R(29, R(29) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = 0;
    BL(0x80ACAE7Cu, fn_80044AC0);
    R(11) = sp + 32;
}

/* 0x80ACAEA0: (this, angle): probably the caught players moved with the turn (their recorded offsets, wr_turnOffset) (by use) */
static void wr_movePlayers(GM_CTX) {
    I2_FN(0x80ACAEA0u);
    gptr sp = gm_frame_sp;
    NV_R(28, R(3));
    R(0) = gm_u32(R(3) + 2220);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        NV_R(31, R(28));
        NV_R(30, 0);
        for (;;) {
            R(3) = R(28) + R(30);
            R(0) = gm_u8(R(3) + 2244);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                LFS(0, R(31) + 1860);
                R(3) = R(28) + 1412;
                STFS(sp + 20, 0);
                R(4) = sp + 20;
                R(5) = sp + 8;
                LFS(0, R(31) + 1876);
                STFS(sp + 24, 0);
                LFS(0, R(31) + 1892);
                STFS(sp + 28, 0);
                BL(0x80ACAF0Cu, fn_800BC070);
                LFS(1, sp + 8);
                R(3) = R(30);
                LFS(0, R(28) + 1848);
                LFS(2, sp + 12);
                FS(0, F(1) + F(0));
                LFS(1, sp + 16);
                STFS(sp + 8, 0);
                LFS(0, R(28) + 1852);
                FS(0, F(2) + F(0));
                STFS(sp + 12, 0);
                LFS(0, R(28) + 1856);
                FS(0, F(1) + F(0));
                STFS(sp + 16, 0);
                BL(0x80ACAF44u, hle_getPlayer__9daPyMng_cFi);
                LFS(1, R(31) + 1860);
                NV_R(29, R(3));
                R(4) = (uint32_t)gm_s16(R(28) + AC_ANGLE_Y);
                R(3) = R(28);
                BL(0x80ACAF58u, hle_fn_3_127CD0);
                R(4) = (uint32_t)gm_s16(R(28) + 2228);
                R(3) = R(29);
                R(5) = sp + 8;
                BL(0x80ACAF68u, hle_fn_80133950);
            }
            NV_R(30, R(30) + 1);
            NV_R(31, R(31) + 4);
            cr_cmp_s(ctx, 0, (int32_t)R(30), 4);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
    } else {
        NV_R(31, R(28));
        NV_R(30, 0);
        for (;;) {
            R(3) = R(28) + R(30);
            R(0) = gm_u8(R(3) + 2244);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(30);
                BL(0x80ACAF9Cu, hle_getPlayer__9daPyMng_cFi);
                LFS(1, R(31) + 1860);
                NV_R(29, R(3));
                R(4) = (uint32_t)gm_s16(R(28) + AC_ANGLE_Y);
                R(3) = R(28);
                BL(0x80ACAFB0u, hle_fn_3_127CD0);
                R(4) = (uint32_t)gm_s16(R(28) + 2228);
                R(3) = R(29);
                BL(0x80ACAFBCu, hle_fn_80133860);
            }
            NV_R(30, R(30) + 1);
            NV_R(31, R(31) + 4);
            cr_cmp_s(ctx, 0, (int32_t)R(30), 4);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
    }
}

/* 0x80ACAFF0: probably each caught player given the turn's angle (+ 2228; fn_801339E0) (by use) */
static void wr_setPlayersAngle(GM_CTX) {
    I2_FN(0x80ACAFF0u);
    NV_R(31, 0);
    NV_R(30, R(3));
    for (;;) {
        R(3) = R(30) + R(31);
        R(0) = gm_u8(R(3) + 2244);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x80ACB024u, hle_getPlayer__9daPyMng_cFi);
            R(4) = (uint32_t)gm_s16(R(30) + 2228);
            BL(0x80ACB02Cu, hle_fn_801339E0);
        }
        NV_R(31, R(31) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
}

/* 0x80ACB050: initializeState_Wait: the turn request and the caught players cleared */
static void wr_initializeState_Wait(GM_CTX) {
    R(0) = 0;
    gm_set_u16(R(3) + 2234, R(0));
    gm_set_u8(R(3) + 2244, R(0));
    gm_set_u8(R(3) + 2245, R(0));
    gm_set_u8(R(3) + 2246, R(0));
    gm_set_u8(R(3) + 2247, R(0));
}

/* 0x80ACB070: finalizeState_Wait (empty) */
static void wr_finalizeState_Wait(GM_CTX) {
}

/* 0x80ACB080: executeState_Wait: wr_checkTurn (a tail call) */
static void wr_executeState_Wait(GM_CTX) {
    hle_fn_3_127940(ctx, base); return;
}

/* 0x80ACB090: initializeState_Move: the angle and its total cleared, the big fence's tiles cleared (wr_placeTiles 1), the turn's sound (753 / 754 for the big fence) */
static void wr_initializeState_Move(GM_CTX) {
    I2_FN(0x80ACB090u);
    gptr sp = gm_frame_sp;
    R(4) = 1;
    NV_R(31, 0);
    NV_R(30, R(3));
    gm_set_u16(R(3) + 2228, R(31));
    gm_set_u32(R(3) + 2224, R(31));
    BL(0x80ACB0BCu, hle_fn_3_127BF0);
    R(0) = gm_u32(R(30) + 2220);
    gm_set_u8(R(30) + 2236, R(31));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    gm_set_u8(R(30) + 2237, R(31));
    gm_set_u8(R(30) + 2238, R(31));
    gm_set_u8(R(30) + 2239, R(31));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        R(3) = sp + 16;
        NV_R(31, gm_u32(SND_OBJ_MAP_P));
        R(4) = R(30) + 172;
        BL(0x80ACB0ECu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 16;
        R(4) = 754;
        R(6) = 0;
        BL(0x80ACB100u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    } else {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(SND_OBJ_MAP_P));
        R(4) = R(30) + 172;
        BL(0x80ACB118u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 753;
        R(6) = 0;
        BL(0x80ACB12Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    }
}

/* 0x80ACB150: finalizeState_Move (empty) */
static void wr_finalizeState_Move(GM_CTX) {
}

/* 0x80ACB160: executeState_Move: the angle stepped (the kind's step table), the caught players / actors moved, at a half turn the fence set back (its tiles, the actors let go, the sound 755) and StateID_Wait */
static void wr_executeState_Move(GM_CTX) {
    I2_FN(0x80ACB160u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(3) + 2220);
    NV_R(31, R(3));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(3) + 2232);
        R(4) = WR_RO_595C;
        R(6) = (uint32_t)gm_s16(R(3) + 2228);
        R(5) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
        R(5) = (uint32_t)gm_s16(R(4) + R(5));
        R(4) = R(6) + R(5);
        R(0) = R(0) + R(5);
        gm_set_u16(R(3) + 2228, R(4));
        gm_set_u16(R(3) + AC_ANGLE_Y, R(0));
        R(3) = R(5);
        BL(0x80ACB1B8u, abs_802DE514);
        R(4) = gm_u32(R(31) + 2224);
        R(0) = (uint32_t)gm_s16(R(31) + 2228);
        R(3) = R(4) + R(3);
        gm_set_u32(R(31) + 2224, R(3));
        gm_set_u16(R(31) + 1696, R(0));
    } else {
        R(0) = gm_u16(R(3) + 2232);
        R(4) = WR_RO_5960;
        R(6) = (uint32_t)gm_s16(R(3) + 2228);
        R(5) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
        R(5) = (uint32_t)gm_s16(R(4) + R(5));
        R(4) = R(6) + R(5);
        R(0) = R(0) + R(5);
        gm_set_u16(R(3) + 2228, R(4));
        gm_set_u16(R(3) + AC_ANGLE_Y, R(0));
        R(3) = R(5);
        BL(0x80ACB204u, abs_802DE514);
        R(0) = gm_u32(R(31) + 2224);
        R(0) = R(0) + R(3);
        gm_set_u32(R(31) + 2224, R(0));
    }
    R(0) = gm_u32(R(31) + 2220);
    NV_R(27, 0);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(3) = (uint32_t)gm_s16(R(31) + 2228);
        BL(0x80ACB228u, abs_802DE514);
        R(0) = R(3) & 0xFFFFu;
        cr_cmp_u(ctx, 0, R(0), 0x71Cu);
        if (!CR_BIT(ctx, 0)) {
            NV_R(27, 1);
        }
        R(0) = R(3) & 0xFFFFu;
        cr_cmp_u(ctx, 0, R(0), 0x2000u);
        if (!CR_BIT(ctx, 0)) {
            NV_R(27, 2);
        }
    } else {
        R(0) = gm_u32(R(31) + 2224);
        cr_cmp_u(ctx, 0, R(0), 0x71Cu);
        if (!CR_BIT(ctx, 0)) {
            NV_R(27, 1);
        }
        cr_cmp_u(ctx, 0, R(0), 0x2000u);
        if (!CR_BIT(ctx, 0)) {
            NV_R(27, 2);
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
    if (!CR_BIT(ctx, 2)) {
        NV_R(26, 0);
        NV_R(29, 1);
        NV_R(30, 2);
        for (;;) {
            NV_R(28, R(31) + R(26));
            R(0) = gm_u8(R(28) + 2244);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(28) + 2236);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(26);
                    BL(0x80ACB2A0u, hle_getPlayer__9daPyMng_cFi);
                    R(0) = gm_u8(R(28) + 2240);
                    cr_cmp_u(ctx, 0, R(0), 0x1u);
                    if (CR_BIT(ctx, 2)) {
                        gm_set_u8(R(3) + 4149, R(30));
                        gm_set_u8(R(28) + 2236, R(29));
                    } else {
                        cr_cmp_u(ctx, 0, R(27), 0x2u);
                        if (CR_BIT(ctx, 2)) {
                            gm_set_u8(R(3) + 4149, R(29));
                            gm_set_u8(R(28) + 2236, R(29));
                        }
                    }
                }
            }
            NV_R(26, R(26) + 1);
            cr_cmp_s(ctx, 0, (int32_t)R(26), 4);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
    }
    R(3) = R(31);
    BL(0x80ACB2DCu, hle_fn_3_1280D0);
    R(4) = (uint32_t)gm_s16(R(31) + 2228);
    R(3) = R(31);
    BL(0x80ACB2E8u, hle_fn_3_127F90);
    R(0) = gm_u32(R(31) + 2220);
    NV_R(26, 0);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(3) = (uint32_t)gm_s16(R(31) + 2228);
        BL(0x80ACB300u, abs_802DE514);
        R(0) = R(3) & 0xFFFFu;
        cr_cmp_u(ctx, 0, R(0), 0x8000u);
        if (!CR_BIT(ctx, 0)) {
            NV_R(26, 1);
        }
    } else {
        R(0) = gm_u32(R(31) + 2224);
        cr_cmp_u(ctx, 0, R(0), 0x8000u);
        if (!CR_BIT(ctx, 0)) {
            NV_R(26, 1);
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
    if (!CR_BIT(ctx, 2)) {
        NV_R(29, -32768);
        NV_R(30, 0);
        gm_set_u16(R(31) + 2228, R(29));
        R(3) = R(31);
        R(4) = 0;
        gm_set_u32(R(31) + 2224, R(30));
        BL(0x80ACB348u, hle_fn_3_127BF0);
        R(3) = R(31);
        BL(0x80ACB350u, hle_fn_3_128220);
        R(4) = (uint32_t)gm_s16(R(31) + 2228);
        R(3) = R(31);
        BL(0x80ACB35Cu, hle_fn_3_128010);
        gm_set_u8(R(31) + 2236, R(30));
        R(3) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Y);
        gm_set_u8(R(31) + 2237, R(30));
        gm_set_u8(R(31) + 2238, R(30));
        gm_set_u8(R(31) + 2239, R(30));
        BL(0x80ACB374u, abs_802DE514);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 16384);
        if (!CR_BIT(ctx, 0)) {
            gm_set_u16(R(31) + AC_ANGLE_Y, R(29));
        } else {
            gm_set_u16(R(31) + AC_ANGLE_Y, R(30));
        }
        R(0) = gm_u32(R(31) + 2220);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 2)) {
            R(4) = 0x80430000u;
            R(3) = sp + 8;
            NV_R(29, gm_u32(SND_OBJ_MAP_P));
            R(4) = R(31) + 172;
            BL(0x80ACB3A8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(29);
            R(5) = sp + 8;
            R(4) = 755;
            R(6) = 0;
            BL(0x80ACB3BCu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = WR_SID_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80ACB3D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(11) = sp + 48;
}

/* 0x80ACB3F0: the destructor (vtable + 0x48; this, flags) */
static void wr_dtor(GM_CTX) {
    I2_FN(0x80ACB3F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(30) = a_ + 0x584u; ctx->xer_ca = R(30) < a_; }
        CR0(ctx, R(30));
        if (!CR_BIT(ctx, 2)) {
            NV_R(31, 0x809A0000u);
            R(3) = R(30) + 212;
            R(4) = EL_DTOR;
            R(5) = 12;
            R(6) = 6;
            BL(0x80ACB43Cu, __destroy_arr_802DCA98);
            R(3) = R(30) + 116;
            R(4) = EL_DTOR;
            R(5) = 12;
            R(6) = 8;
            BL(0x80ACB450u, __destroy_arr_802DCA98);
            R(3) = R(30) + 40;
            R(4) = -1;
            BL(0x80ACB45Cu, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 8;
            R(4) = -1;
            BL(0x80ACB468u, __dt__16dHeapAllocator_cFv_80069060);
        }
        R(3) = R(28) + 1348;
        R(4) = -1;
        BL(0x80ACB474u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(28) + 1316;
        R(4) = -1;
        BL(0x80ACB480u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(28);
        R(4) = 0;
        BL(0x80ACB48Cu, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(28);
            BL(0x80ACB49Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(28);
}

/* 0x80ACB4C0: the unit's static init: StateID_Wait / StateID_Move (sFStateID_c<daEnWrturn_c>, WR_SID_WAIT / WR_SID_MOVE) built from the PTMF table WR_PTMF and registered for destruction (the template copy 0x80ACB680) */
static void wr_staticInit(GM_CTX) {
    I2_FN(0x80ACB4C0u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B10000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, WR_PROFILE);
    R(3) = WR_PTMF;
    NV_R(27, gm_u32(WR_PTMF));
    R(6) = WR_PTMF + 12;
    R(5) = WR_PTMF + 24;
    R(12) = gm_u32(WR_PTMF + 4);
    NV_R(28, WR_SID_REC_WAIT);
    R(11) = gm_u32(WR_PTMF + 8);
    R(4) = WR_STR_WAIT;
    R(10) = gm_u32(WR_PTMF + 12);
    R(3) = WR_SID_WAIT;
    R(9) = gm_u32(WR_PTMF + 16);
    R(8) = gm_u32(WR_PTMF + 20);
    R(7) = gm_u32(WR_PTMF + 24);
    R(6) = gm_u32(WR_PTMF + 28);
    R(0) = gm_u32(WR_PTMF + 32);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80ACB544u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B10000u);
    R(3) = WR_SID_WAIT;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, WR_SID_VTABLE);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x80AD0000u);
    R(11) = gm_u32(sp + 76);
    R(4) = WR_SID_DTOR;
    R(10) = gm_u32(sp + 56);
    R(5) = WR_SID_REC_WAIT;
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(WR_SID_WAIT, R(30));
    gm_set_u32(WR_SID_WAIT + 12, R(27));
    gm_set_u32(WR_SID_WAIT + 16, R(12));
    gm_set_u32(WR_SID_WAIT + 20, R(11));
    gm_set_u32(WR_SID_WAIT + 24, R(10));
    gm_set_u32(WR_SID_WAIT + 28, R(9));
    gm_set_u32(WR_SID_WAIT + 32, R(8));
    gm_set_u32(WR_SID_WAIT + 36, R(7));
    gm_set_u32(WR_SID_WAIT + 40, R(6));
    gm_set_u32(WR_SID_WAIT + 44, R(0));
    BL(0x80ACB5ACu, __register_global_object_809A2E40);
    R(3) = WR_PTMF + 36;
    R(6) = WR_PTMF + 48;
    R(5) = WR_PTMF + 60;
    NV_R(27, gm_u32(WR_PTMF + 36));
    R(12) = gm_u32(WR_PTMF + 40);
    R(4) = WR_STR_MOVE;
    R(11) = gm_u32(WR_PTMF + 44);
    R(3) = WR_SID_MOVE;
    R(10) = gm_u32(WR_PTMF + 48);
    R(9) = gm_u32(WR_PTMF + 52);
    R(8) = gm_u32(WR_PTMF + 56);
    R(7) = gm_u32(WR_PTMF + 60);
    R(6) = gm_u32(WR_PTMF + 64);
    R(0) = gm_u32(WR_PTMF + 68);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80ACB60Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = WR_SID_MOVE;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = WR_SID_DTOR;
    R(10) = gm_u32(sp + 20);
    R(5) = WR_SID_REC_MOVE;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(WR_SID_MOVE, R(30));
    gm_set_u32(WR_SID_MOVE + 12, R(29));
    gm_set_u32(WR_SID_MOVE + 16, R(12));
    gm_set_u32(WR_SID_MOVE + 20, R(11));
    gm_set_u32(WR_SID_MOVE + 24, R(10));
    gm_set_u32(WR_SID_MOVE + 28, R(9));
    gm_set_u32(WR_SID_MOVE + 32, R(8));
    gm_set_u32(WR_SID_MOVE + 36, R(7));
    gm_set_u32(WR_SID_MOVE + 40, R(6));
    gm_set_u32(WR_SID_MOVE + 44, R(0));
    BL(0x80ACB668u, __register_global_object_809A2E40);
    R(11) = sp + 112;
}

/* ================================================================== daEnWoodBox_c (wb, linked 0x80ACB800-0x80ACCAAF) */

/* 0x80ACB800: the profile's build (EN_WOODBOX): new daEnWoodBox_c, its constructor inlined (daEnBlockMain_c's vtable, then WB_VTABLE) */
static void wb_build(GM_CTX) {
    I2_FN(0x80ACB800u);
    R(3) = 1864;
    BL(0x80ACB818u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80ACB828u, hle___ct__5dEn_cFv);
        R(4) = 0x80300000u;
        R(3) = R(31) + 1332;
        R(4) = BLOCKMAIN_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80ACB83Cu, hle___ct__9dBg_ctr_cFv);
        R(4) = 0x80B10000u;
        R(3) = R(31) + 1688;
        R(4) = WB_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80ACB850u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1716, R(0));
        R(3) = R(31) + 1720;
        BL(0x80ACB860u, hle___ct__Q23m3d5mdl_cFv);
    }
    R(3) = R(31);
}

/* 0x80ACB880: create (vtable + 0x08): the params (+ 1836 the size, + 1840 the model, + 1844 iron, + 1848 the fall), the model, the size's collision (Physics::Info WB_PHYS_A / WB_PHYS_B), the background collision, the block's init and StateID_Wait */
static void wb_create(GM_CTX) {
    I2_FN(0x80ACB880u);
    gptr sp = gm_frame_sp;
    NV_R(31, WB_RO_5970);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 4);
    R(0) = rotl32(R(4), 4) & 0xFu;
    R(6) = rotl32(R(4), 28) & 0xFu;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    R(5) = R(4) & 0xFu;
    R(4) = rotl32(R(4), 24) & 0xFu;
    gm_set_u32(R(3) + 1840, R(6));
    gm_set_u32(R(3) + 1836, R(5));
    gm_set_u32(R(3) + 1844, R(4));
    gm_set_u32(R(3) + 1848, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(0, WB_RO_59B8);
        STFS(R(3) + AC_POS_Z, 0);
    }
    R(0) = gm_u32(R(3) + 1844);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x80ACB8E8u, hle_fn_3_1291E0);
    } else {
        R(3) = R(30);
        BL(0x80ACB8F4u, hle_fn_3_1292A0);
    }
    R(0) = gm_u32(R(30) + 1840);
    R(4) = WB_RO_5978;
    LFS(1, WB_RO_59C0);
    R(3) = WB_RO_5988;
    R(5) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = gm_u32(R(30) + 1844);
    LFS(4, WB_RO_59BC);
    LFS(3, R(4) + R(5));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(2, R(3) + R(5));
    LFS(0, WB_RO_59C4);
    FS(3, F(4) * F(3));
    FS(2, F(4) * F(2));
    STFS(R(30) + 244, 1);
    STFS(R(30) + 248, 0);
    STFS(R(30) + 252, 1);
    if (CR_BIT(ctx, 2)) {
        LFS(0, WB_RO_59C8);
        STFS(R(30) + 276, 0);
    } else {
        LFS(0, WB_RO_59CC);
        STFS(R(30) + 276, 0);
    }
    LFS(8, WB_RO_59D0);
    R(0) = gm_u32(R(30) + 1844);
    FS(7, F(8) + F(2));
    LFS(2, WB_RO_59D4);
    FS(6, F(8) + F(3));
    LFS(1, WB_RO_59D8);
    LFS(0, WB_RO_59DC);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    FS(5, F(2) * F(7));
    LFS(4, R(30) + AC_POS_X);
    FS(3, F(1) * F(6));
    LFS(2, R(30) + AC_POS_Y);
    FS(1, F(0) * F(6));
    LFS(0, WB_RO_59BC);
    FS(4, F(4) + F(5));
    STFS(R(30) + AC_SCALE_X, 8);
    FS(2, F(2) + F(3));
    FS(0, F(0) * F(1));
    STFS(R(30) + AC_SCALE_Y, 8);
    STFS(R(30) + AC_SCALE_Z, 8);
    STFS(R(30) + 1792, 8);
    STFS(R(30) + 1784, 7);
    STFS(R(30) + 1788, 6);
    STFS(R(30) + AC_POS_X, 4);
    STFS(R(30) + AC_POS_Y, 2);
    STFS(R(30) + 1824, 0);
    if (CR_BIT(ctx, 2)) {
        R(5) = 0x80B10000u;
        R(7) = gm_u8(R(30) + 911);
        R(4) = R(30);
        R(3) = R(30) + 1332;
        R(5) = WB_PHYS_A;
        R(8) = R(30) + 1784;
        R(6) = 3;
        BL(0x80ACB9D8u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
        R(0) = 224;
        gm_set_u32(R(30) + 1540, R(0));
    } else {
        R(5) = 0x80B10000u;
        R(7) = gm_u8(R(30) + 911);
        R(4) = R(30);
        R(3) = R(30) + 1332;
        R(5) = WB_PHYS_B;
        R(8) = R(30) + 1784;
        R(6) = 3;
        BL(0x80ACBA04u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    }
    R(3) = R(30) + 1332;
    BL(0x80ACBA0Cu, hle_entry__9dBg_ctr_cFv);
    LFS(2, WB_RO_59E0);
    R(0) = 0;
    LFS(0, R(30) + 1784);
    R(3) = 0x80000000u;
    R(3) = R(3) + 193;
    gm_set_u32(R(30) + 1808, R(3));
    FS(2, F(2) * F(0));
    R(4) = R(30);
    gm_set_u32(R(30) + 1820, R(0));
    R(3) = R(30) + 492;
    R(5) = R(30) + 1808;
    R(6) = 0;
    FU(1) = FU(2) ^ 0x8000000000000000ull;
    R(7) = 0;
    FU(0) = fctiw_bits(F(2), 1);
    FU(1) = fctiw_bits(F(1), 1);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(1)); }
    R(0) = gm_u32(sp + 20);
    R(8) = gm_u32(sp + 12);
    R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
    gm_set_u32(R(30) + 1816, R(0));
    R(0) = rotl32(R(8), 12) & 0xFFFFF000u;
    gm_set_u32(R(30) + 1812, R(0));
    BL(0x80ACBA70u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    LFS(1, R(30) + AC_POS_Y);
    R(3) = R(30);
    BL(0x80ACBA7Cu, blockInit__15daEnBlockMain_cFf_80021690);
    R(0) = gm_u32(R(30) + 1848);
    LFS(0, WB_RO_59C0);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    STFS(R(30) + 208, 0);
    STFS(R(30) + 212, 0);
    STFS(R(30) + 216, 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = WB_RO_5998;
        LFS(3, WB_RO_5998);
        LFS(2, WB_RO_599C);
        LFS(0, WB_RO_59A4);
        LFS(1, WB_RO_59A0);
        STFS(R(30) + 800, 3);
        STFS(R(30) + 804, 2);
        STFS(R(30) + 792, 1);
        STFS(R(30) + 796, 0);
    } else {
        R(0) = gm_u32(R(30) + 1844);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = WB_RO_59A8;
            LFS(3, WB_RO_59A8);
            LFS(2, WB_RO_59AC);
            LFS(0, WB_RO_59B4);
            LFS(1, WB_RO_59B0);
            STFS(R(30) + 800, 3);
            STFS(R(30) + 804, 2);
            STFS(R(30) + 792, 1);
            STFS(R(30) + 796, 0);
        }
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(4) = 0x80B20000u;
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = WB_SID_WAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x80ACBB0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80ACBB30: execute (vtable + 0x20): the state machine, the physics, the model (wb_calcModel), the block's update, the zone check (a falling box deleted out of it) */
static void wb_execute(GM_CTX) {
    I2_FN(0x80ACBB30u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80ACBB5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 1332;
    BL(0x80ACBB64u, hle_calc__9dBg_ctr_cFv);
    R(0) = 0;
    gm_set_u8(R(30) + 1854, R(0));
    R(3) = R(30);
    BL(0x80ACBB74u, hle_fn_3_128EA0);
    R(3) = R(30);
    BL(0x80ACBB7Cu, blockUpdate__15daEnBlockMain_cFv_800217B0);
    R(0) = gm_u32(R(30) + 1844);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = 0;
        BL(0x80ACBB94u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    } else {
        R(0) = gm_u32(R(30) + 1848);
        NV_R(31, 0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = 2;
            BL(0x80ACBBB4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = 1;
                gm_set_u8(R(30) + 912, R(0));
                R(3) = R(30);
                R(4) = 1;
                BL(0x80ACBBD0u, hle_Delete__13dStageActor_cFUc);
            } else {
                NV_R(31, 1);
            }
        } else {
            NV_R(31, 1);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x80ACBBF4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
        }
    }
    R(3) = 1;
}

/* 0x80ACBC10: draw (vtable + 0x2C): the model's entry */
static void wb_draw(GM_CTX) {
    I2_FN(0x80ACBC10u);
    { uint32_t ea_ = R(3) + 1720; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80ACBC2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80ACBC40: doDelete (vtable + 0x14): the physics released */
static void wb_doDelete(GM_CTX) {
    I2_FN(0x80ACBC40u);
    R(3) = R(3) + 1332;
    BL(0x80ACBC54u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x80ACBC70: the model's matrix: the position, the angles about its centre, the scale (by use) */
static void wb_calcModel(GM_CTX) {
    I2_FN(0x80ACBC70u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80AD0000u;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(30, R(3));
    LFS(0, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + AC_POS_X);
    STFS(sp + 28, 1);
    LFS(1, WB_RO_59D4);
    STFS(sp + 32, 2);
    STFS(sp + 36, 0);
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
    gm_set_u16(sp + 20, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
    gm_set_u16(sp + 22, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    gm_set_u16(sp + 24, R(0));
    LFS(0, R(3) + 1788);
    R(3) = sp + 28;
    FS(31, F(1) * F(0));
    BL(0x80ACBCE0u, hle_fn_80064AF0);
    LFS(0, sp + 32);
    R(3) = R(30) + 124;
    LFS(3, sp + 36);
    FS(2, F(0) + F(31));
    LFS(1, sp + 28);
    BL(0x80ACBCF8u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 22);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80ACBD0Cu, hle_applyRotationY__4mMtxFPs);
    NV_R(31, 0x80AD0000u);
    FU(2) = FU(31);
    LFS(1, WB_RO_59C0);
    R(3) = sp + 88;
    FU(3) = FU(1);
    BL(0x80ACBD24u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 88;
    R(5) = R(3);
    BL(0x80ACBD34u, PSMTXConcat_801C0540);
    R(0) = gm_u16(sp + 20);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80ACBD48u, hle_applyRotationX__4mMtxFPs);
    LFS(1, WB_RO_59C0);
    FU(2) = FU(31) ^ 0x8000000000000000ull;
    R(3) = sp + 40;
    FU(3) = FU(1);
    BL(0x80ACBD5Cu, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x80ACBD6Cu, PSMTXConcat_801C0540);
    R(0) = gm_u16(sp + 24);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80ACBD80u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1720;
    R(4) = R(30) + 124;
    BL(0x80ACBD8Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1720;
    R(4) = R(30) + 220;
    BL(0x80ACBD98u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1720;
    R(4) = 0;
    BL(0x80ACBDA4u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(30) + 1720;
    R(4) = 2;
    R(5) = 1;
    BL(0x80ACBDB4u, hle_fn_8016A0F0);
}

/* 0x80ACBDE0: (this, actor): Physics::Info WB_PHYS_B's first callback: an actor of kind 3 that is profile 0x21B (EN_WOODBOX) takes this box's speed (+ 1088 ..) (by use) */
static void wb_physAbove_b(GM_CTX) {
    R(0) = gm_u8(R(4) + 908);
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    if (!CR_BIT(ctx, 2)) return;
    R(0) = gm_u16(R(4) + FB_PROF_NAME);
    cr_cmp_u(ctx, 0, R(0), 0x21Bu);
    if (!CR_BIT(ctx, 2)) return;
    LFS(0, R(3) + 1088);
    STFS(R(4) + 1796, 0);
    LFS(0, R(3) + 1092);
    STFS(R(4) + 1800, 0);
    LFS(0, R(3) + 1096);
    STFS(R(4) + 1804, 0);
}

/* 0x80ACBE20: (this, player): WB_PHYS_B's second callback: a player on the ground under a rising box is hit (its vtable + 1016, 11) (by use) */
static void wb_physBelow_b(GM_CTX) {
    I2_FN(0x80ACBE20u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u8(R(4) + 908);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(4) + 492;
        BL(0x80ACBE50u, isFoot__5dBc_cFv_80070CB0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = 0x80AD0000u;
            LFS(1, R(30) + AC_SPEED_Y);
            LFS(0, WB_RO_59C0);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(4) = R(30);
                R(5) = 11;
                R(12) = gm_u32(R(12) + 1016);
                ctx->ctr = R(12);
                { ctx->lr = 0x80ACBE88u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x80ACBEA0: (this, player, side): WB_PHYS_B's third callback: a player squashed (HurtMarioBecauseOfBeingSquashed 5 / 6) by a box moving that way (by use) */
static void wb_physSide_b(GM_CTX) {
    R(0) = gm_u8(R(4) + 908);
    R(6) = R(3);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 2)) return;
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    if (CR_BIT(ctx, 2)) {
        R(5) = 0x80AD0000u;
        LFS(1, R(3) + 1088);
        LFS(0, WB_RO_59C0);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) return;
        R(3) = R(4);
        R(4) = R(6);
        R(5) = 5;
        hle_HurtMarioBecauseOfBeingSquashed(ctx, base); return;
    }
    R(5) = 0x80AD0000u;
    LFS(1, R(3) + 1088);
    LFS(0, WB_RO_59C0);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 1)) return;
    R(3) = R(4);
    R(4) = R(6);
    R(5) = 6;
    hle_HurtMarioBecauseOfBeingSquashed(ctx, base); return;
}

/* 0x80ACBF00: (empty; no table or call refers to it) */
static void wb_noop_cbf00(GM_CTX) {
}

/* 0x80ACBF10: (this, actor): WB_PHYS_A's first callback: wb_physAbove_b, then daEnBlockMain_c's */
static void wb_physAbove_a(GM_CTX) {
    I2_FN(0x80ACBF10u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x80ACBF30u, hle_fn_3_129010);
    R(3) = R(30);
    R(4) = R(31);
    BL(0x80ACBF3Cu, OPhysicsCallback1__15daEnBlockMain_c_80020BF0);
}

/* 0x80ACBF60: (this, player): WB_PHYS_A's second callback: a player squashed (2) under a falling box (by use) */
static void wb_physBelow_a(GM_CTX) {
    R(0) = gm_u8(R(4) + 908);
    R(6) = R(3);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 2)) return;
    R(5) = 0x80AD0000u;
    LFS(1, R(3) + AC_SPEED_Y);
    LFS(0, WB_RO_59C0);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 0)) return;
    R(3) = R(4);
    R(4) = R(6);
    R(5) = 2;
    hle_HurtMarioBecauseOfBeingSquashed(ctx, base); return;
}

/* 0x80ACBF94: (empty; no table or call refers to it) */
static void wb_noop_cbf94(GM_CTX) {
}

/* 0x80ACBFA0: WB_PHYS_A's third callback: daEnBlockMain_c's (a tail call) */
static void wb_physSide_a(GM_CTX) {
    fn_800210F0(ctx, base); return;
}

/* 0x80ACBFB0: the wooden box's model (box_wood / its size's model name, WB_WOOD_NAMES) (by use) */
static void wb_createModelWood(GM_CTX) {
    I2_FN(0x80ACBFB0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, WB_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 1688;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80ACBFECu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = WB_STR_WOOD_BRRES;
    R(3) = gm_u32(RES_MNG_P);
    R(4) = WB_STR_WOOD;
    R(3) = R(3) + 4;
    BL(0x80ACC004u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(0) = gm_u32(R(30) + 1840);
    R(4) = WB_WOOD_NAMES;
    gm_set_u32(R(30) + 1716, R(3));
    R(3) = R(30) + 1716;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x80ACC020u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1720;
    R(4) = sp + 8;
    R(5) = R(30) + 1688;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80ACC040u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1720;
    BL(0x80ACC048u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1688;
    BL(0x80ACC050u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80ACC070: the iron box's model (box_iron, WB_IRON_NAMES) (by use) */
static void wb_createModelIron(GM_CTX) {
    I2_FN(0x80ACC070u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, WB_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 1688;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80ACC0ACu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = WB_STR_IRON_BRRES;
    R(3) = gm_u32(RES_MNG_P);
    R(4) = WB_STR_IRON;
    R(3) = R(3) + 4;
    BL(0x80ACC0C4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(0) = gm_u32(R(30) + 1840);
    R(4) = WB_IRON_NAMES;
    gm_set_u32(R(30) + 1716, R(3));
    R(3) = R(30) + 1716;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x80ACC0E0u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1720;
    R(4) = sp + 8;
    R(5) = R(30) + 1688;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80ACC100u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1720;
    BL(0x80ACC108u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1688;
    BL(0x80ACC110u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80ACC130: probably the block's hit result: broken (the effects Wm_ob_cmnboxsmoke / grain / piece over its size, the sound) and deleted, an item created from the params (by use) */
static void wb_result(GM_CTX) {
    I2_FN(0x80ACC130u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(3) + 1844);
    NV_R(30, 0x80B10000u);
    NV_R(31, 0x80AD0000u);
    NV_R(29, R(3));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    NV_R(30, WB_PROFILE);
    NV_R(31, WB_RO_5970);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 1854);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            BL(0x80ACC174u, hle_Delete__7fBase_cFv);
        } else {
            R(0) = -1;
            gm_set_u8(R(3) + 1684, R(0));
            NV_R(28, 0);
            BL(0x80ACC188u, blockResult__15daEnBlockMain_cFv_800212C0);
            R(0) = R(3) & 0xFFu;
            cr_cmp_u(ctx, 0, R(0), 0x2u);
            if (CR_BIT(ctx, 2)) {
                NV_R(28, 1);
            } else {
                cr_cmp_u(ctx, 0, R(0), 0x3u);
                if (CR_BIT(ctx, 2)) {
                    NV_R(28, 1);
                }
            }
            R(0) = gm_u32(R(29) + 1548);
            R(0) = R(0) & 0xEu;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                NV_R(28, 1);
            }
            R(0) = gm_u8(R(29) + 716);
            R(0) = R(0) & 0x4u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                NV_R(28, 1);
            }
            cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
            if (!CR_BIT(ctx, 2)) {
                LFS(0, R(29) + AC_POS_Z);
                NV_R(28, 0);
                LFS(1, R(29) + AC_POS_Y);
                LFS(2, R(29) + AC_POS_X);
                STFS(sp + 64, 2);
                STFS(sp + 68, 1);
                STFS(sp + 72, 0);
                R(0) = gm_u32(R(29) + 1836);
                cr_cmp_u(ctx, 0, R(0), 0x9u);
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(29);
                    R(4) = 0;
                    BL(0x80ACC204u, fn_800223C0);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = 3;
                        gm_set_u32(R(29) + 1836, R(0));
                    } else {
                        NV_R(28, 1);
                    }
                } else {
                    cr_cmp_u(ctx, 0, R(0), 0xEu);
                    if (CR_BIT(ctx, 2)) {
                        R(3) = R(29);
                        R(4) = 3;
                        BL(0x80ACC234u, fn_80021910);
                        NV_R(28, 1);
                    } else {
                        cr_cmp_u(ctx, 0, R(0), 0xAu);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = 0x80430000u;
                            R(6) = gm_u8(R(29) + 911);
                            R(3) = gm_u32(ACTOR_MNG_P);
                            R(4) = sp + 64;
                            R(5) = 5;
                            BL(0x80ACC25Cu, fn_80066740);
                            NV_R(28, 1);
                        }
                    }
                }
                R(3) = gm_u32(R(29) + 1836);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(5) = gm_u8(R(29) + 1684);
                        R(0) = (uint32_t)(int8_t)R(5);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), -1);
                        if (CR_BIT(ctx, 2)) {
                            R(5) = 0;
                        }
                        R(4) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                        R(3) = WB_RO_5A28;
                        LFS(0, R(3) + R(4));
                        R(0) = (uint32_t)(int8_t)R(5);
                        LFS(1, sp + 68);
                        R(0) = rotl32(R(0), 16) & 0xFFFF0000u;
                        NV_R(28, WB_RO_59E8);
                        R(5) = sp + 64;
                        FS(0, F(1) + F(0));
                        R(0) = R(0) | 0xA000000u;
                        R(3) = 60;
                        R(6) = 0;
                        STFS(sp + 68, 0);
                        R(7) = 0;
                        R(4) = gm_u32(R(29) + 1836);
                        R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                        R(4) = gm_u32(R(28) + R(4));
                        R(4) = R(4) | R(0);
                        BL(0x80ACC2D4u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
                        R(0) = gm_u8(R(29) + 1684);
                        R(6) = (uint32_t)(int8_t)R(0);
                        cr_cmp_s(ctx, 0, (int32_t)R(6), -1);
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(R(29) + 1836);
                            R(3) = R(29);
                            R(4) = sp + 64;
                            R(7) = 0;
                            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                            R(8) = 0;
                            R(5) = gm_u32(R(28) + R(0));
                            BL(0x80ACC304u, fn_80022490);
                        }
                    }
                }
                LFS(0, R(29) + AC_POS_Z);
                NV_R(27, 1);
                LFS(2, R(29) + AC_POS_Y);
                LFS(1, R(29) + AC_POS_X);
                STFS(sp + 52, 1);
                STFS(sp + 56, 2);
                STFS(sp + 60, 0);
                STFS(sp + 40, 1);
                STFS(sp + 44, 2);
                STFS(sp + 48, 0);
                LFS(0, R(29) + 1824);
                FS(0, F(2) + F(0));
                STFS(sp + 44, 0);
                R(0) = gm_u32(R(29) + 1840);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    LFS(1, WB_RO_59D4);
                    R(3) = WB_STR_SMOKE;
                    LFS(0, WB_RO_59BC);
                    R(5) = sp + 40;
                    FS(1, F(2) - F(1));
                    STFS(sp + 28, 0);
                    R(7) = sp + 28;
                    NV_R(27, 2);
                    STFS(sp + 56, 1);
                    R(4) = 0;
                    STFS(sp + 32, 0);
                    R(6) = 0;
                    STFS(sp + 36, 0);
                    BL(0x80ACC37Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
                    R(3) = WB_STR_GRAIN;
                    R(5) = sp + 40;
                    R(7) = sp + 28;
                    R(4) = 0;
                    R(6) = 0;
                    BL(0x80ACC394u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
                    R(3) = WB_STR_PIECE;
                    R(5) = sp + 40;
                    R(7) = sp + 28;
                    R(4) = 0;
                    R(6) = 0;
                    BL(0x80ACC3ACu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
                } else {
                    LFS(0, WB_RO_5A68);
                    R(3) = WB_STR_SMOKE;
                    STFS(sp + 16, 0);
                    R(5) = sp + 40;
                    R(7) = sp + 16;
                    R(4) = 0;
                    STFS(sp + 20, 0);
                    R(6) = 0;
                    STFS(sp + 24, 0);
                    BL(0x80ACC3D8u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
                    R(3) = WB_STR_GRAIN;
                    R(5) = sp + 40;
                    R(7) = sp + 16;
                    R(4) = 0;
                    R(6) = 0;
                    BL(0x80ACC3F0u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
                    R(3) = WB_STR_PIECE;
                    R(5) = sp + 40;
                    R(7) = sp + 16;
                    R(4) = 0;
                    R(6) = 0;
                    BL(0x80ACC408u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
                }
                R(0) = gm_u32(R(29) + 1840);
                R(3) = 0x80430000u;
                NV_R(30, gm_u32(SND_OBJ_MAP_P));
                R(3) = sp + 8;
                NV_R(28, (uint32_t)(int16_t)R(0));
                R(4) = R(29) + 172;
                BL(0x80ACC424u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(30);
                R(6) = R(28);
                R(5) = sp + 8;
                R(4) = 639;
                R(7) = 0;
                BL(0x80ACC43Cu, YetAnotherSoundPlayer_80198FC0);
                R(3) = 0x80430000u;
                R(5) = R(27);
                R(3) = gm_u32(EFF_ACTOR_MNG_P);
                R(4) = sp + 52;
                R(6) = -1;
                BL(0x80ACC454u, fn_80092830);
                R(3) = R(29) + 1332;
                BL(0x80ACC45Cu, hle_release__9dBg_ctr_cFv);
                R(3) = R(29);
                BL(0x80ACC464u, hle_Delete__7fBase_cFv);
            }
        }
    }
    R(11) = sp + 112;
}

/* 0x80ACC480: probably the falling box's landing: on the ground (checkFootEnm) a quake and its sound, the fall over (+ 1828 / + 1832) (by use) */
static void wb_land(GM_CTX) {
    I2_FN(0x80ACC480u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1832);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(3) + 492;
        BL(0x80ACC4B4u, checkFootEnm__5dBc_cFv_80072BC0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 193;
            R(0) = 1;
            gm_set_u32(R(31) + 1808, R(3));
            gm_set_u32(R(31) + 1832, R(0));
        }
    } else {
        NV_R(28, 0);
        R(3) = R(3) + 492;
        BL(0x80ACC4DCu, checkFootEnm__5dBc_cFv_80072BC0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + 1828);
            R(3) = 0x80AD0000u;
            LFS(3, WB_RO_59C0);
            NV_R(28, 1);
            LFS(2, R(31) + 524);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            LFS(1, R(31) + 528);
            LFS(0, R(31) + 532);
            STFS(R(31) + AC_SPEED_Y, 3);
            STFS(R(31) + 1088, 2);
            STFS(R(31) + 1092, 1);
            STFS(R(31) + 1096, 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(31) + 1844);
                cr_cmp_u(ctx, 0, R(0), 0x1u);
                if (CR_BIT(ctx, 2)) {
                    R(3) = 0x80430000u;
                    R(4) = 6;
                    R(3) = gm_u32(QUAKE_P);
                    R(5) = 1;
                    R(6) = 0;
                    R(7) = 0;
                    BL(0x80ACC540u, startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib_800D8C60);
                    R(0) = gm_u32(R(31) + 1840);
                    R(3) = 0x80430000u;
                    NV_R(29, gm_u32(SND_OBJ_MAP_P));
                    R(3) = sp + 16;
                    NV_R(30, (uint32_t)(int16_t)R(0));
                    R(4) = R(31) + 172;
                    BL(0x80ACC55Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                    R(3) = R(29);
                    R(6) = R(30);
                    R(5) = sp + 16;
                    R(4) = 640;
                    R(7) = 0;
                    BL(0x80ACC574u, YetAnotherSoundPlayer_80198FC0);
                } else {
                    R(0) = gm_u32(R(31) + 1840);
                    R(3) = 0x80430000u;
                    NV_R(30, gm_u32(SND_OBJ_MAP_P));
                    R(3) = sp + 8;
                    NV_R(29, (uint32_t)(int16_t)R(0));
                    R(4) = R(31) + 172;
                    BL(0x80ACC594u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                    R(3) = R(30);
                    R(6) = R(29);
                    R(5) = sp + 8;
                    R(4) = 638;
                    R(7) = 0;
                    BL(0x80ACC5ACu, YetAnotherSoundPlayer_80198FC0);
                }
            }
        } else {
            R(3) = 0x80AD0000u;
            LFS(0, WB_RO_59C0);
            STFS(R(31) + 1088, 0);
            STFS(R(31) + 1092, 0);
            STFS(R(31) + 1096, 0);
        }
        gm_set_u32(R(31) + 1828, R(28));
    }
}

/* 0x80ACC5F0: initializeState_Wait: the speed cleared; a falling box that is not on the ground marked so (+ 1828), its collision flags (193) */
static void wb_initializeState_Wait(GM_CTX) {
    I2_FN(0x80ACC5F0u);
    R(4) = 0x80AD0000u;
    LFS(0, WB_RO_59C0);
    R(4) = 0;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1848);
    STFS(R(3) + AC_SPEED_X, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
    gm_set_u32(R(3) + 1828, R(4));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(3) + 492;
        BL(0x80ACC634u, checkFootEnm__5dBc_cFv_80072BC0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = 1;
            gm_set_u32(R(31) + 1828, R(0));
        }
        R(3) = 193;
        R(0) = 1;
        gm_set_u32(R(31) + 1808, R(3));
        gm_set_u32(R(31) + 1832, R(0));
    } else {
        gm_set_u32(R(3) + 1832, R(4));
    }
}

/* 0x80ACC670: finalizeState_Wait (empty) */
static void wb_finalizeState_Wait(GM_CTX) {
}

/* 0x80ACC680: executeState_Wait: the fall (HandleYSpeed, doSpriteMovement, the extra speed + 1796), wb_land, wb_result */
static void wb_executeState_Wait(GM_CTX) {
    I2_FN(0x80ACC680u);
    NV_R(30, R(3));
    BL(0x80ACC69Cu, hle_HandleYSpeed);
    LFS(1, R(30) + 1796);
    NV_R(31, 0x80AD0000u);
    LFS(0, WB_RO_59C0);
    R(3) = R(30);
    STFS(R(30) + AC_SPEED_X, 1);
    STFS(R(30) + 1796, 0);
    BL(0x80ACC6B8u, hle_doSpriteMovement);
    LFS(0, WB_RO_59C0);
    R(3) = R(30);
    STFS(R(30) + AC_SPEED_X, 0);
    BL(0x80ACC6C8u, hle_fn_3_1296B0);
    R(3) = R(30);
    BL(0x80ACC6D0u, hle_fn_3_129360);
}

/* 0x80ACC6F0: (pos, size, kind): a static helper: an EN_WOODBOX created at pos (dStageActor_c::create, params from size and kind) - AC_WAKI_WOODBOX's (0x808BC064) (by use) */
static void wb_spawn(GM_CTX) {
    R(4) = rotl32(R(4), 4) & 0xFFFFFFF0u;
    R(6) = R(3);
    R(0) = rotl32(R(5), 8) & 0xFFFFFF00u;
    R(3) = 539;
    R(4) = R(4) | 0x10000000u;
    R(5) = R(6);
    R(4) = R(4) | R(0);
    R(6) = 0;
    R(7) = 0;
    hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc(ctx, base); return;
}

/* 0x80ACC720: isQuakeDamage (vtable + 0x150): false */
static void wb_isQuakeDamage(GM_CTX) {
    R(3) = 0;
}

/* 0x80ACC730: the destructor (vtable + 0x48; this, flags) */
static void wb_dtor(GM_CTX) {
    I2_FN(0x80ACC730u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1720;
        BL(0x80ACC760u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1688;
        R(4) = -1;
        BL(0x80ACC76Cu, __dt__16dHeapAllocator_cFv_80069060);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30) + 1332;
            R(4) = -1;
            BL(0x80ACC780u, hle___dt__9dBg_ctr_cFv);
            R(3) = R(30);
            R(4) = 0;
            BL(0x80ACC78Cu, hle___dt__5dEn_cFv);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80ACC79Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80ACC7C0: the unit's static init: StateID_Wait (WB_SID_WAIT, from the PTMF table WB_PTMF, registered for destruction with the template copy 0x80ACC930), then the two Physics::Info records' rectangles (WB_PHYS_A, WB_PHYS_B) from the rodata */
static void wb_staticInit(GM_CTX) {
    I2_FN(0x80ACC7C0u);
    gptr sp = gm_frame_sp;
    NV_R(30, 0x80B10000u);
    NV_R(31, 0x80AD0000u);
    NV_R(30, WB_PROFILE);
    NV_R(27, 0x80B20000u);
    R(3) = WB_PTMF;
    NV_R(28, gm_u32(WB_PTMF));
    R(6) = WB_PTMF + 12;
    R(5) = WB_PTMF + 24;
    R(12) = gm_u32(WB_PTMF + 4);
    NV_R(31, WB_RO_5970);
    R(11) = gm_u32(WB_PTMF + 8);
    R(4) = WB_STR_WAIT;
    R(10) = gm_u32(WB_PTMF + 12);
    R(3) = WB_SID_WAIT;
    R(9) = gm_u32(WB_PTMF + 16);
    R(8) = gm_u32(WB_PTMF + 20);
    R(7) = gm_u32(WB_PTMF + 24);
    R(6) = gm_u32(WB_PTMF + 28);
    R(0) = gm_u32(WB_PTMF + 32);
    gm_set_u32(sp + 40, R(28));
    gm_set_u32(sp + 44, R(12));
    gm_set_u32(sp + 48, R(11));
    gm_set_u32(sp + 52, R(10));
    gm_set_u32(sp + 56, R(9));
    gm_set_u32(sp + 60, R(8));
    gm_set_u32(sp + 64, R(7));
    gm_set_u32(sp + 68, R(6));
    gm_set_u32(sp + 72, R(0));
    BL(0x80ACC848u, hle___ct__12dStateBase_cFPCc);
    NV_R(28, 0x80B10000u);
    R(3) = WB_SID_WAIT;
    NV_R(29, gm_u32(sp + 64));
    NV_R(28, WB_SID_VTABLE);
    R(12) = gm_u32(sp + 68);
    R(4) = 0x80AD0000u;
    R(11) = gm_u32(sp + 72);
    R(5) = 0x80B20000u;
    R(10) = gm_u32(sp + 52);
    R(4) = WB_SID_DTOR;
    R(9) = gm_u32(sp + 56);
    R(5) = WB_SID_REC_WAIT;
    R(8) = gm_u32(sp + 60);
    R(7) = gm_u32(sp + 40);
    R(6) = gm_u32(sp + 44);
    R(0) = gm_u32(sp + 48);
    gm_set_u32(WB_SID_WAIT, R(28));
    gm_set_u32(WB_SID_WAIT + 12, R(29));
    gm_set_u32(WB_SID_WAIT + 16, R(12));
    gm_set_u32(WB_SID_WAIT + 20, R(11));
    gm_set_u32(WB_SID_WAIT + 24, R(10));
    gm_set_u32(WB_SID_WAIT + 28, R(9));
    gm_set_u32(WB_SID_WAIT + 32, R(8));
    gm_set_u32(WB_SID_WAIT + 36, R(7));
    gm_set_u32(WB_SID_WAIT + 40, R(6));
    gm_set_u32(WB_SID_WAIT + 44, R(0));
    BL(0x80ACC8B4u, __register_global_object_809A2E40);
    LFS(3, WB_RO_5A6C);
    R(4) = WB_PHYS_A;
    LFS(2, WB_RO_59DC);
    R(3) = WB_PHYS_B;
    LFS(1, WB_RO_59D4);
    LFS(0, WB_RO_59C0);
    STFS(WB_PHYS_A, 3);
    STFS(WB_PHYS_A + 4, 2);
    STFS(WB_PHYS_A + 8, 1);
    STFS(WB_PHYS_A + 12, 0);
    STFS(WB_PHYS_B, 3);
    STFS(WB_PHYS_B + 4, 2);
    STFS(WB_PHYS_B + 8, 1);
    STFS(WB_PHYS_B + 12, 0);
    STFS(sp + 32, 3);
    STFS(sp + 36, 2);
    STFS(sp + 24, 1);
    STFS(sp + 28, 0);
    STFS(sp + 16, 3);
    STFS(sp + 20, 2);
    STFS(sp + 8, 1);
    STFS(sp + 12, 0);
    R(11) = sp + 112;
}

/* ================================================================== daEnYajirushi_c (ya, linked 0x80ACCAB0-0x80ACCEAF) */

/* 0x80ACCAB0: the profile's build (EN_YAJIRUSHI): new daEnYajirushi_c, its constructor inlined (YA_VTABLE; a heap and an m3d::smdl_c at + 1348) */
static void ya_build(GM_CTX) {
    I2_FN(0x80ACCAB0u);
    R(3) = 1360;
    BL(0x80ACCAC8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80ACCAD8u, hle___ct__5dEn_cFv);
        R(4) = 0x80B10000u;
        R(3) = R(31) + 1316;
        R(4) = YA_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80ACCAECu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1344, R(0));
        R(3) = R(31) + 1348;
        BL(0x80ACCAFCu, hle_fn_8016A2F0);
    }
    R(3) = R(31);
}

/* 0x80ACCB20: create (vtable + 0x08): the model, the scale, the angle from the params (the low 3 bits of the nybble 5: eighths of a turn), the cull box, the matrix */
static void ya_create(GM_CTX) {
    I2_FN(0x80ACCB20u);
    NV_R(31, YA_RO_5A80);
    NV_R(30, R(3));
    BL(0x80ACCB44u, hle_fn_3_129DF0);
    R(0) = gm_u32(R(30) + 4);
    R(5) = 0x80430000u;
    LFS(4, YA_RO_5A80);
    R(4) = 0x80430000u;
    LFS(3, YA_RO_5A84);
    R(0) = rotl32(R(0), 13) & 0xE000u;
    LFS(2, YA_RO_5A88);
    R(3) = R(30);
    LFS(1, F_80);
    LFS(0, F_256);
    STFS(R(30) + AC_SCALE_X, 4);
    STFS(R(30) + AC_SCALE_Y, 4);
    STFS(R(30) + AC_SCALE_Z, 4);
    gm_set_u16(R(30) + AC_ANGLE_Z, R(0));
    STFS(R(30) + 800, 3);
    STFS(R(30) + 804, 2);
    STFS(R(30) + 792, 3);
    STFS(R(30) + 796, 3);
    STFS(R(30) + 808, 1);
    STFS(R(30) + 812, 0);
    BL(0x80ACCB98u, hle_fn_3_129F80);
    R(3) = 1;
}

/* 0x80ACCBC0: the arrow's model (arrow / arrow.brres) (by use) */
static void ya_createModel(GM_CTX) {
    I2_FN(0x80ACCBC0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80ACCBF4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = 0x80B10000u;
    R(3) = gm_u32(RES_MNG_P);
    NV_R(31, 0x80B10000u);
    R(5) = YA_STR_BRRES;
    R(4) = YA_STR_ARC;
    R(3) = R(3) + 4;
    BL(0x80ACCC14u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(4) = YA_STR_ARC;
    BL(0x80ACCC24u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1348;
    R(4) = sp + 8;
    R(5) = R(30) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80ACCC44u, hle_fn_8016A3A0);
    R(3) = R(30) + 1348;
    BL(0x80ACCC4Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1316;
    BL(0x80ACCC54u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80ACCC70: execute (vtable + 0x20): the zone check */
static void ya_execute(GM_CTX) {
    I2_FN(0x80ACCC70u);
    R(4) = 0;
    BL(0x80ACCC84u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
}

/* 0x80ACCCA0: draw (vtable + 0x2C): the model's entry (fn_8016A0F0 2, 1, then its vtable + 20) */
static void ya_draw(GM_CTX) {
    I2_FN(0x80ACCCA0u);
    R(4) = 2;
    R(5) = 1;
    NV_R(31, R(3));
    R(3) = R(3) + 1348;
    BL(0x80ACCCC4u, hle_fn_8016A0F0);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80ACCCD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80ACCCF0: deleteReady (vtable + 0x38): empty */
static void ya_deleteReady(GM_CTX) {
}

/* 0x80ACCD00: doDelete (vtable + 0x14): the model's removal (its vtable + 16) when its heap is not the current one (by use) */
static void ya_doDelete(GM_CTX) {
    I2_FN(0x80ACCD00u);
    NV_R(31, R(3));
    BL(0x80ACCD18u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 1336);
    cr_cmp_u(ctx, 0, R(0), R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80ACCD38u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80ACCD50: the model's matrix: the position, the angles, the scale (by use) */
static void ya_calcModel(GM_CTX) {
    I2_FN(0x80ACCD50u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, R(3));
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 28, 2);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
    gm_set_u16(sp + 20, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
    gm_set_u16(sp + 22, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    R(3) = sp + 28;
    gm_set_u16(sp + 24, R(0));
    BL(0x80ACCDA4u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80ACCDB8u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 22);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80ACCDCCu, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 20);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80ACCDE0u, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80ACCDF4u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80ACCE00u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 220;
    BL(0x80ACCE0Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80ACCE18u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80ACCE30: the destructor (vtable + 0x48; this, flags) */
static void ya_dtor(GM_CTX) {
    I2_FN(0x80ACCE30u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1348;
        BL(0x80ACCE60u, hle_fn_8016A340);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80ACCE6Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80ACCE78u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80ACCE88u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* ================================================================== daEnZoom_c (zm, linked 0x80ACCEB0-0x80ACD1F7) */

/* 0x80ACCEB0: the profile's build (EN_ZOOM): new daEnZoom_c (dEn_c's constructor, ZM_VTABLE) */
static void zm_build(GM_CTX) {
    I2_FN(0x80ACCEB0u);
    R(3) = 1328;
    BL(0x80ACCEC8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80ACCED8u, hle___ct__5dEn_cFv);
        R(3) = ZM_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(3));
    }
    R(3) = R(31);
}

/* 0x80ACCF00: create (vtable + 0x08): probably a camera zoom area from the params (its size + 1316 / + 1320, + 1324 .. 1326 three of the params' fields), registered with the background (fn_8007E060) except in course 2-5's first area with more than one player (by use) */
static void zm_create(GM_CTX) {
    I2_FN(0x80ACCF00u);
    gptr sp = gm_frame_sp;
    int skip_80ACD024 = 0;
    R(8) = 0x43300000u;
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    { uint32_t ea_ = ZM_RO_5A98; FU(3) = ld64(base, ea_); }
    R(9) = 0x80430000u;
    LFS(2, ZM_RO_5A90);
    NV_R(30, R(3));
    R(10) = gm_u32(R(3) + 4);
    LFS(7, R(3) + AC_POS_X);
    R(0) = R(10) & 0xFFu;
    gm_set_u32(sp + 44, R(0));
    R(7) = rotl32(R(10), 24) & 0xFFu;
    LFS(6, R(3) + AC_POS_Y);
    gm_set_u32(sp + 40, R(8));
    R(5) = rotl32(R(10), 4) & 0x7u;
    NV_R(31, gm_u32(SC_STAGE_P));
    R(6) = rotl32(R(10), 8) & 0x3u;
    { uint32_t ea_ = sp + 40; FU(0) = ld64(base, ea_); }
    R(0) = rotl32(R(10), 1) & 0x1u;
    gm_set_u32(sp + 52, R(7));
    cr_cmp_u(ctx, 0, R(5), 0x4u);
    FS(4, F(0) - F(3));
    LFS(5, R(3) + AC_POS_Z);
    gm_set_u32(sp + 48, R(8));
    { uint32_t ea_ = sp + 48; FU(1) = ld64(base, ea_); }
    FS(0, F(2) * F(4));
    STFS(R(3) + 1316, 4);
    FS(3, F(1) - F(3));
    FS(1, F(7) + F(0));
    gm_set_u8(R(3) + 1324, R(6));
    FS(0, F(2) * F(3));
    STFS(R(3) + 1320, 3);
    gm_set_u8(R(3) + 1325, R(5));
    FS(0, F(6) + F(0));
    gm_set_u8(R(3) + 1326, R(0));
    STFS(sp + 8, 7);
    STFS(sp + 12, 6);
    STFS(sp + 16, 5);
    STFS(sp + 20, 7);
    STFS(sp + 24, 1);
    STFS(sp + 28, 0);
    STFS(sp + 32, 6);
    gm_set_u8(sp + 36, R(6));
    gm_set_u8(sp + 37, R(5));
    if (CR_BIT(ctx, 2)) {
        R(0) = 15;
        gm_set_u8(sp + 37, R(0));
    }
    R(0) = gm_u8(R(3) + 1326);
    gm_set_u8(sp + 38, R(0));
    BL(0x80ACCFDCu, hle_getEntryNum__9daPyMng_cFv);
    R(0) = R(3) - 1;
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 4620);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(31) + 4621);
            cr_cmp_u(ctx, 0, R(0), 0x4u);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(31) + 4622);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) skip_80ACD024 = 1;
            }
        }
    }
    if (!skip_80ACD024) {
        R(3) = 0x80430000u;
        R(5) = gm_u8(R(30) + 841);
        R(3) = gm_u32(BG_P);
        R(4) = sp + 20;
        BL(0x80ACD024u, hle_fn_8007E060);
    }
    skip_80ACD024 = 0;
    R(3) = 1;
}

/* 0x80ACD040: execute (vtable + 0x20): probably in course 2-5's first area with more than one player (dScStage_c + 4620 .. 4622: world 1, course 4, area 0) the background's flag (+ 0x90000 + 2507) raised while a player is within the area's x range (by use) */
static void zm_execute(GM_CTX) {
    I2_FN(0x80ACD040u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80AD0000u;
    R(4) = 0x80430000u;
    R(0) = 0;
    LFS(1, ZM_RO_5A90);
    R(5) = 0x80430000u;
    LFS(0, R(3) + 1316);
    LFS(31, R(3) + AC_POS_X);
    FS(0, F(1) * F(0));
    LFS(1, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_Y);
    R(4) = gm_u32(BG_P);
    NV_R(31, gm_u32(SC_STAGE_P));
    FS(30, F(31) + F(0));
    R(3) = R(4) + 0x90000u;
    STFS(sp + 20, 31);
    STFS(sp + 24, 2);
    STFS(sp + 28, 1);
    gm_set_u8(R(3) + 2507, R(0));
    BL(0x80ACD0B0u, hle_getEntryNum__9daPyMng_cFv);
    R(0) = R(3) - 1;
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 4620);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(31) + 4621);
            cr_cmp_u(ctx, 0, R(0), 0x4u);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(31) + 4622);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    NV_R(31, 0);
                    NV_R(30, 0);
                    for (;;) {
                        R(3) = R(30);
                        BL(0x80ACD0F4u, hle_getPlayer__9daPyMng_cFi);
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (!CR_BIT(ctx, 2)) {
                            LFS(2, R(3) + 5420);
                            LFS(1, R(3) + 5424);
                            cr_fcmp(ctx, 0, F(2), F(31));
                            LFS(0, R(3) + 5428);
                            STFS(sp + 8, 2);
                            STFS(sp + 12, 1);
                            STFS(sp + 16, 0);
                            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                            if (CR_BIT(ctx, 2)) {
                                cr_fcmp(ctx, 0, F(2), F(30));
                                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                                if (CR_BIT(ctx, 2)) {
                                    NV_R(31, R(31) + 1);
                                }
                            }
                        }
                        NV_R(30, R(30) + 1);
                        cr_cmp_s(ctx, 0, (int32_t)R(30), 4);
                        if (!CR_BIT(ctx, 0)) break;
                        GM_LOOP();
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = 0x80430000u;
                        R(0) = 1;
                        R(3) = gm_u32(BG_P);
                        R(3) = R(3) + 0x90000u;
                        gm_set_u8(R(3) + 2507, R(0));
                    }
                }
            }
        }
    }
    R(3) = 1;
}

/* 0x80ACD190: draw (vtable + 0x2C): nothing to draw (1) */
static void zm_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x80ACD1A0: the destructor (vtable + 0x48; this, flags) */
static void zm_dtor(GM_CTX) {
    I2_FN(0x80ACD1A0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80ACD1CCu, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80ACD1DCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void en19_test_hook(GM_CTX);   /* (below: RT_TEST_EN19, RT_GM_SELFTEST=en19) */
GM_HLE_INT (fn_3_1271A0, A(0), WR_SIZE) { wr_build(GM_PASS); }
GM_HLE_INT (fn_3_127280, A(0), WR_SIZE) { wr_buildBig(GM_PASS); }
GM_HLE_INT (fn_3_127360, A(0), WR_SIZE) { wr_create(GM_PASS); }
GM_HLE_INT (fn_3_1274D0, A(0), WR_SIZE) { wr_preExecute(GM_PASS); }
GM_HLE_INT (fn_3_127520, A(0), WR_SIZE) { en19_test_hook(GM_PASS); wr_execute(GM_PASS); }
GM_HLE_INT (fn_3_1275F0, A(0), WR_SIZE) { wr_draw(GM_PASS); }
GM_HLE_INT (fn_3_1276D0, A(0), WR_SIZE) { wr_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_127710, R32(A(0) + 4), WR_SIZE) { wr_ccCallback(GM_PASS); }
GM_HLE_VOID(fn_3_127890, A(0), WR_SIZE) { wr_catchPlayer(GM_PASS); }
GM_HLE_VOID(fn_3_127940, A(0), WR_SIZE) { wr_checkTurn(GM_PASS); }
GM_HLE_INT (fn_3_127B10, A(0), WR_SIZE) { wr_hitCallback_HipAttk(GM_PASS); }
GM_HLE_VOID(fn_3_127B20, A(0), WR_SIZE) { wr_createModel(GM_PASS); }
GM_HLE_VOID(fn_3_127BF0, A(0), WR_SIZE) { wr_placeTiles(GM_PASS); }
GM_HLE_VOID(fn_3_127CD0, A(0), WR_SIZE) { wr_turnOffset(GM_PASS); }
GM_HLE_VOID(fn_3_127DE0, A(0), WR_SIZE) { wr_moveActor(GM_PASS); }
GM_HLE_VOID(fn_3_127F90, A(0), WR_SIZE) { wr_moveActors(GM_PASS); }
GM_HLE_VOID(fn_3_128010, A(0), WR_SIZE) { wr_releaseActors(GM_PASS); }
GM_HLE_VOID(fn_3_1280D0, A(0), WR_SIZE) { wr_movePlayers(GM_PASS); }
GM_HLE_VOID(fn_3_128220, A(0), WR_SIZE) { wr_setPlayersAngle(GM_PASS); }
GM_HLE_VOID(fn_3_128280, A(0), WR_SIZE) { wr_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_1282A0, A(0), WR_SIZE) { wr_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_1282B0, A(0), WR_SIZE) { wr_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_1282C0, A(0), WR_SIZE) { wr_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_128380, A(0), WR_SIZE) { wr_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_128390, A(0), WR_SIZE) { wr_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_3_128620, A(0), WR_SIZE) { wr_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_1286F0, WR_SID_BASE, WR_SID_LEN) { wr_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_128A30, A(0), WB_SIZE) { wb_build(GM_PASS); }
GM_HLE_INT (fn_3_128AB0, A(0), WB_SIZE) { wb_create(GM_PASS); }
GM_HLE_INT (fn_3_128D60, A(0), WB_SIZE) { wb_execute(GM_PASS); }
GM_HLE_INT (fn_3_128E40, A(0), WB_SIZE) { wb_draw(GM_PASS); }
GM_HLE_INT (fn_3_128E70, A(0), WB_SIZE) { wb_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_128EA0, A(0), WB_SIZE) { wb_calcModel(GM_PASS); }
GM_HLE_VOID(fn_3_129010, A(1), PL_RANGE) { wb_physAbove_b(GM_PASS); }
GM_HLE_VOID(fn_3_129050, A(1), PL_RANGE) { wb_physBelow_b(GM_PASS); }
GM_HLE_VOID(fn_3_1290D0, A(1), PL_RANGE) { wb_physSide_b(GM_PASS); }
GM_HLE_VOID(fn_3_129130, A(0), WB_SIZE) { wb_noop_cbf00(GM_PASS); }
GM_HLE_VOID(fn_3_129140, A(1), PL_RANGE) { wb_physAbove_a(GM_PASS); }
GM_HLE_VOID(fn_3_129190, A(1), PL_RANGE) { wb_physBelow_a(GM_PASS); }
GM_HLE_VOID(fn_3_1291C4, A(0), WB_SIZE) { wb_noop_cbf94(GM_PASS); }
GM_HLE_VOID(fn_3_1291D0, A(1), PL_RANGE) { wb_physSide_a(GM_PASS); }
GM_HLE_VOID(fn_3_1291E0, A(0), WB_SIZE) { wb_createModelWood(GM_PASS); }
GM_HLE_VOID(fn_3_1292A0, A(0), WB_SIZE) { wb_createModelIron(GM_PASS); }
GM_HLE_VOID(fn_3_129360, A(0), WB_SIZE) { wb_result(GM_PASS); }
GM_HLE_VOID(fn_3_1296B0, A(0), WB_SIZE) { wb_land(GM_PASS); }
GM_HLE_VOID(fn_3_129820, A(0), WB_SIZE) { wb_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_1298A0, A(0), WB_SIZE) { wb_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_1298B0, A(0), WB_SIZE) { wb_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_129920, A(0), 16) { wb_spawn(GM_PASS); }
GM_HLE_INT (fn_3_129950, A(0), WB_SIZE) { wb_isQuakeDamage(GM_PASS); }
GM_HLE_INT (fn_3_129960, A(0), WB_SIZE) { wb_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_1299F0, WB_SID_BASE, WB_SID_LEN, WB_PHYS_A, WB_PHYS_LEN) { wb_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_129CE0, A(0), YA_SIZE) { ya_build(GM_PASS); }
GM_HLE_INT (fn_3_129D50, A(0), YA_SIZE) { ya_create(GM_PASS); }
GM_HLE_VOID(fn_3_129DF0, A(0), YA_SIZE) { ya_createModel(GM_PASS); }
GM_HLE_INT (fn_3_129EA0, A(0), YA_SIZE) { ya_execute(GM_PASS); }
GM_HLE_INT (fn_3_129ED0, A(0), YA_SIZE) { ya_draw(GM_PASS); }
GM_HLE_VOID(fn_3_129F20, A(0), YA_SIZE) { ya_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_129F30, A(0), YA_SIZE) { ya_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_129F80, A(0), YA_SIZE) { ya_calcModel(GM_PASS); }
GM_HLE_INT (fn_3_12A060, A(0), YA_SIZE) { ya_dtor(GM_PASS); }
GM_HLE_INT (fn_3_12A0E0, A(0), ZM_SIZE) { zm_build(GM_PASS); }
GM_HLE_INT (fn_3_12A130, A(0), ZM_SIZE) { zm_create(GM_PASS); }
GM_HLE_INT (fn_3_12A270, A(0), ZM_SIZE) { zm_execute(GM_PASS); }
GM_HLE_INT (fn_3_12A3C0, A(0), ZM_SIZE) { zm_draw(GM_PASS); }
GM_HLE_INT (fn_3_12A3D0, A(0), ZM_SIZE) { zm_dtor(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=en19)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included: executeState_Wait's tail call to wr_checkTurn keeps it out -, no loops, no stores to
   fixed addresses: the empty ones, the states' small
   initializes / finalizes, the virtuals that return a constant, the box's first physics callback)
   over a scratch object whose words are small numbers or pointers into the scratch (the low 128 KB,
   where a small number used as a pointer lands, compared and put back too); run once from the
   turning fence's execute (4-castle, RT_WARP=3,23,0,0 - no stock input creates one). Not here:
   what needs the models, the background, the players, the sounds and the state machines. */
#define E19_SCRATCH         0x80380000u
#define E19_SCRATCH_LEN     0x2000
#define E19_S_PTR           (E19_SCRATCH + 0x1000)
#define E19_S_PTRS          0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define E19_LOWMEM          0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define E19_LOWMEM_LEN      0x20000
#define E19_ROUNDS          300
static const gm_test_t e19_tests[] = {
    GM_TEST(fn_3_127B10, 0, ""), GM_TEST(fn_3_128280, 0, ""), GM_TEST(fn_3_1282A0, 0, ""),
    GM_TEST(fn_3_128380, 0, ""), GM_TEST(fn_3_129010, 0, "P"), GM_TEST(fn_3_129130, 0, ""), GM_TEST(fn_3_1291C4, 0, ""),
    GM_TEST(fn_3_1298A0, 0, ""), GM_TEST(fn_3_129950, 0, ""), GM_TEST(fn_3_129F20, 0, ""), GM_TEST(fn_3_12A3C0, 0, ""),
};
static void e19_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < E19_SCRATCH_LEN; a += 4)
        gm_set_u32(E19_SCRATCH + a, gm_rand() % 2 ? E19_SCRATCH + (gm_rand() % E19_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t e19_arg(char k) {
    if (k == 'P') return E19_S_PTR;
    return 0xDEADBEEFu;
}
static void e19_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("en19")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { E19_SCRATCH, E19_SCRATCH_LEN, E19_LOWMEM, E19_LOWMEM_LEN };
    const gm_selftest_t t = { "en19", e19_tests, (int)(sizeof e19_tests / sizeof *e19_tests), E19_ROUNDS, r, 2, e19_randomize, e19_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}

/* ================================================================== directed test (RT_TEST_EN19)
   RT_TEST_EN19="<frame>:<profile>:<param, hex>:<dx>:<dy>[:<arc>][;...]" (inert without the variable):
   actors of this row created beside player 1 once the game has shown <frame> frames, from the
   turning fence's execute (so in 4-castle: RT_WARP=3,23,0,0, its fences at x 1528 / 2480 / 3800) -
   at player 1's position plus (dx, dy), layer 0, through dStageActor_c::create as a course's own
   actors are. <arc>: an Object archive the actor needs and the course does not load (arrow for
   EN_YAJIRUSHI, box_wood / box_iron for EN_WOODBOX), queued first (dResMng_c's QueueArcLoad) and
   waited for. For EN_YAJIRUSHI, which no course places, and for the boxes and the zoom zone outside
   their own courses. Its wrapper is the fence's execute: leave fn_3_127520 out of an `orig:` list. */
#define TS_CREATE           0x80064610u /* dStageActor_c::create(profile, param, &pos, &angle, layer) */
#define TS_GET_PLAYER       0x8005F900u /* daPyMng_c::getPlayer(i) */
#define TS_ALLOC            0x801628C0u /* AllocateMemoryBlock(size): the game heap */
#define TS_QUEUE_ARC_LOAD   0x800DF840u /* QueueArcLoad(dResMng's list, dir, name, 0) */
#define TS_ARCS_LOADING     0x800DF4E0u /* EnsureAllArcsAreLoaded(dResMng's list + 4): 0 once all are in */
#define TS_MAX              8
#define TS_BUF_POS          0           /* (the buffer: the position, x y z) */
#define TS_BUF_ANGLE        12          /* (the angle, s16 x 3 and a pad) */
#define TS_BUF_DIR          32          /* ("Object") */
#define TS_BUF_ARCS         48          /* (the archives' names, 32 bytes each) */
#define TS_ARC_LEN          32
#define TS_BUF_LEN          (TS_BUF_ARCS + TS_ARC_LEN * TS_MAX)
#define TS_OBJ_DIR          "Object"
enum { TS_WAIT, TS_LOADING, TS_DONE };
typedef struct { unsigned long long frame; uint32_t prof, param; float dx, dy; char arc[TS_ARC_LEN - 4]; int state; } ts_spawn_t;
static void ts_put_str(GM_CTX, uint32_t at, const char *s) {
    (void)ctx;
    do gm_set_u8(at++, (uint8_t)*s); while (*s++);
}
static void e19_spawn(GM_CTX) {
    static int n = -1;
    static ts_spawn_t t[TS_MAX];
    static uint32_t buf;
    if (n < 0) {
        n = 0;
        const char *e = getenv("RT_TEST_EN19");
        while (e && *e && n < TS_MAX) {
            ts_spawn_t *s = &t[n];
            memset(s, 0, sizeof *s);
            if (sscanf(e, "%llu:%u:%x:%f:%f:%27[^;]", &s->frame, &s->prof, &s->param, &s->dx, &s->dy, s->arc) >= 5) n++;
            e = strchr(e, ';');
            if (e) e++;
        }
    }
    for (int i = 0; i < n; i++) {
        ts_spawn_t *s = &t[i];
        if (s->state == TS_DONE || g_frames_presented < s->frame) continue;
        if (!buf) {
            buf = rt_gcall(ctx, base, TS_ALLOC, 1, TS_BUF_LEN);
            if (!buf) return;
            ts_put_str(GM_PASS, buf + TS_BUF_DIR, TS_OBJ_DIR);
        }
        if (s->state == TS_WAIT && s->arc[0]) {
            const uint32_t name = buf + TS_BUF_ARCS + TS_ARC_LEN * (uint32_t)i;
            ts_put_str(GM_PASS, name, s->arc);
            rt_gcall(ctx, base, TS_QUEUE_ARC_LOAD, 4, gm_u32(RES_MNG_P), buf + TS_BUF_DIR, name, 0);
            rt_log("test", "RT_TEST_EN19: the archive %s queued", s->arc);
            s->state = TS_LOADING;
            continue;
        }
        if (s->state == TS_LOADING && rt_gcall(ctx, base, TS_ARCS_LOADING, 1, gm_u32(RES_MNG_P) + 4)) continue;
        const uint32_t pl = rt_gcall(ctx, base, TS_GET_PLAYER, 1, 0);
        if (!pl) continue;
        gm_set_f32(buf + TS_BUF_POS, gm_f32(pl + AC_POS_X) + s->dx);
        gm_set_f32(buf + TS_BUF_POS + 4, gm_f32(pl + AC_POS_Y) + s->dy);
        gm_set_f32(buf + TS_BUF_POS + 8, gm_f32(pl + AC_POS_Z));
        gm_set_u32(buf + TS_BUF_ANGLE, 0);
        gm_set_u32(buf + TS_BUF_ANGLE + 4, 0);
        const uint32_t a = rt_gcall(ctx, base, TS_CREATE, 5, s->prof, s->param, buf + TS_BUF_POS, buf + TS_BUF_ANGLE, 0);
        rt_log("test", "RT_TEST_EN19: profile %u (param %08X) created at %.1f, %.1f: %08X", s->prof, s->param,
               gm_f32(buf + TS_BUF_POS), gm_f32(buf + TS_BUF_POS + 4), a);
        s->state = TS_DONE;
    }
}
/* RT_TEST_EN19_TURN=<frames> (inert without it): every <frames> frames each turning fence whose
   execute runs is asked to turn (the request + 2234 a player's punch sets, wr_ccCallback; the side
   + 2232 alternating), so StateID_Move, the caught players' and actors' moves and the tiles run
   without an input that climbs and punches it. */
#define WR_TURN_REQ         2234        /* u16: the turn requested (wr_ccCallback, by use) */
#define WR_TURN_SIDE        2232        /* u16: the turn's side (by use) */
static void e19_turn(GM_CTX, gptr self) {
    static int n = -1;
    if (n < 0) { const char *e = getenv("RT_TEST_EN19_TURN"); n = e ? atoi(e) : 0; }
    if (n <= 0 || g_frames_presented % (uint64_t)n) return;
    gm_set_u16(self + WR_TURN_SIDE, (uint16_t)(g_frames_presented / (uint64_t)n & 1));
    gm_set_u16(self + WR_TURN_REQ, 1);
}
/* (the fence's execute runs them first: the self-test once, the spawns every frame, the turn
   requests; the registers are put back for the execute) */
static void en19_test_hook(GM_CTX) {
    const ppc_context keep = *ctx;
    e19_selftest(GM_PASS);
    e19_spawn(GM_PASS);
    e19_turn(GM_PASS, keep.r[3]);
    *ctx = keep;
}
