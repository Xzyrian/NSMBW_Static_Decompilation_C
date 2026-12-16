/* gm_en_15.c - d_enemiesNP's units linked 0x80A8D5F0-0x80A9B6DF: the profiles built there -
 * daEnPukuPukuParent_c (EN_PUKUPUKU_PARENT), the rail polygons daEnRailPolyChild_c,
 * daEnRailPolyIce_c, daEnRailPolyParent_c and daEnRailPoly_c (EN_RAIL_POLY_CHILD / _ICE / _PARENT,
 * EN_RAIL_POLYGON), daEnRedRing_c (EN_REDRING) and daEnRedcoin_c (EN_REDCOIN), daEnRemoconCannon_c
 * (EN_REMOCON_CANNON: the cannon steered with the remote), daEnRemoconTorimochi_c
 * (EN_REMOCON_TORIMOCHI), daEnReverse_c (EN_REVERSE), daEnLrStopUp_c (EN_LR_STOP_UP and
 * EN_LR_STOP_DW: one unit), daEnRotBlock_c (EN_LIFT_ROTATION_FULL), daEnRotPakkun_c
 * (EN_ROT_PAKKUN), daEnRotarionGhost_c (EN_ROTATION_GHOST, the game's spelling) and
 * daEnRouletBlock_c (EN_RULETBLOCK: the roulette block, a daEnBlockMain_c): the game's own code
 * (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6; HANDOFF_en-15.md). Functions that were in
 * gm_en_enemies.c (the module's transliteration) or recompiled only moved here.
 *
 * Names: the classes' from the StateID names their static inits register or made from their
 * profiles; the virtuals by their vtable slots (fBase_c .. dEn_c from NSMBW-Decomp's headers -
 * reference only; daEnBlockMain_c's from its vtable's symbols for the classes that inherit from
 * it; past those, vfXXX; a unit's further vtables `c<n>_vfXX`); the states from the sFStateID_c
 * PTMFs; the superID getters of the virtual states (sFStateVirtualID_c) by what they return; the
 * helpers by gm_en_enemies.c's names where it had them, else by address (<unit>_fXXXX) with their
 * calls in the comment. Assigned by a script over the module's data (HANDOFF_en-15.md); not here:
 * the StateID template copies (gm_state_ids.c). NSMBW-Decomp has no source for these units.
 *
 * Converted from the recompiled bodies by a script, the branches restructured (no PowerPC-branch
 * gotos: loops, if / else, a skip flag where a branch leaves a nested block), then named.
 * Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_wm_actors.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define PPP_SIZE            2104        /* daEnPukuPukuParent_c */
#define RPC_SIZE            1840        /* daEnRailPolyChild_c */
#define RPI_SIZE            1840        /* daEnRailPolyIce_c */
#define RPP_SIZE            1032        /* daEnRailPolyParent_c */
#define RPG_SIZE            1816        /* daEnRailPoly_c */
#define RR_SIZE             2048        /* daEnRedRing_c */
#define RC_SIZE             1704        /* daEnRedcoin_c */
#define RMC_SIZE            2912        /* daEnRemoconCannon_c */
#define RMT_SIZE            1320        /* daEnRemoconTorimochi_c */
#define RV_SIZE             1400        /* daEnReverse_c */
#define LS_SIZE             1320        /* daEnLrStopUp_c */
#define LRF_SIZE            1616        /* daEnRotBlock_c */
#define RP_SIZE             1416        /* daEnRotPakkun_c */
#define RG_SIZE             2040        /* daEnRotarionGhost_c */
#define RB_SIZE             2008        /* daEnRouletBlock_c */
#define PL_RANGE            0x1500      /* (a player's bytes a callback may change, as a verify range) */
#define PPP_SID_BASE        0x80B1A4E0u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define PPP_SID_LEN         0x50        /* (their extent, from the addresses the body uses) */
#define RPC_SID_BASE        0x80B1A520u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define RPC_SID_LEN         0x90        /* (their extent, from the addresses the body uses) */
#define RPP_SID_BASE        0x80B1A5A0u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define RPP_SID_LEN         0x110       /* (their extent, from the addresses the body uses) */
#define RPG_SID_BASE        0x80B1A6A0u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define RPG_SID_LEN         0xD0        /* (their extent, from the addresses the body uses) */
#define RR_SID_BASE         0x80B1A760u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define RR_SID_LEN          0xD0        /* (their extent, from the addresses the body uses) */
#define RC_SID_BASE         0x80B1A820u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define RC_SID_LEN          0x110       /* (their extent, from the addresses the body uses) */
#define RMC_SID_BASE        0x80B1A940u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define RMC_SID_LEN         0x190       /* (their extent, from the addresses the body uses) */
#define LRF_SID_BASE        0x80B1AAC0u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define LRF_SID_LEN         0x90        /* (their extent, from the addresses the body uses) */
#define RG_SID_BASE         0x80B1AB40u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define RG_SID_LEN          0x50        /* (their extent, from the addresses the body uses) */
#define RB_SID_BASE         0x80B1AB80u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define RB_SID_LEN          0x90        /* (their extent, from the addresses the body uses) */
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
#define D_80020BF0          0x80020BF0u /* OPhysicsCallback1__15daEnBlockMain_c (by use) */
#define D_80020E70          0x80020E70u /* OPhysicsCallback2__15daEnBlockMain_c (by use) */
#define D_80021010          0x80021010u /* OPhysicsCallback3__15daEnBlockMain_c (by use) */
#define D_80021140          0x80021140u /* (by use) */
#define D_80021150          0x80021150u /* (by use) */
#define D_80021160          0x80021160u /* (by use) */
#define D_80021170          0x80021170u /* PhysicsCallback2__15daEnBlockMain_c (by use) */
#define D_80021180          0x80021180u /* PhysicsCallback1__15daEnBlockMain_c (by use) */
#define D_800211A0          0x800211A0u /* PhysicsCallback3__15daEnBlockMain_c (by use) */
#define D_802F8FF0          0x802F8FF0u /* TYPE_NAME__Q34nw4r3g3d6ScnMdl (by use) */
#define D_80301EA8          0x80301EA8u /* __vt__15daEnBlockMain_c (by use) */
#define D_80329518          0x80329518u /* __vt__Q23m3d8anmClr_c (by use) */
#define D_80329548          0x80329548u /* __vt__Q23m3d11anmTexPat_c (by use) */
#define D_80329578          0x80329578u /* __vt__Q23m3d11anmTexSrt_c (by use) */
#define D_803295D8          0x803295D8u /* __vt__Q23m3d6banm_c (by use) */
#define D_80329958          0x80329958u /* __vt__Q23mEf13levelEffect_c (by use) */
#define D_80352A34          0x80352A34u /* StateID_UpMove__15daEnBlockMain_c (by use) */
#define D_80352A74          0x80352A74u /* StateID_DownMove__15daEnBlockMain_c (by use) */
#define D_80357BF4          0x80357BF4u /* StateID_DieFall__5dEn_c (by use) */
#define D_80377A04          0x80377A04u /* mNoState__12dStateBase_c (by use) */
#define D_80377C48          0x80377C48u /* gameHeaps__5mHeap (by use) */
#define D_80377C88          0x80377C88u /* g_core__4mPad (by use) */
#define D_80429CA8          0x80429CA8u /* mActPlayerInfo__9daPyMng_c (by use) */
#define D_80429D14          0x80429D14u /* (by use) */
#define D_80429D20          0x80429D20u /* (by use) */
#define D_80429D24          0x80429D24u /* (by use) */
#define D_80429D28          0x80429D28u /* (by use) */
#define D_80429D5C          0x80429D5Cu /* g_pSndObjEmy__6dAudio (by use) */
#define D_80429D60          0x80429D60u /* g_pSndObjMap__6dAudio (by use) */
#define D_80429DD0          0x80429DD0u /* m_bg_p__5dBg_c (by use) */
#define D_80429E00          0x80429E00u /* ms_Instance_p__14dBgParameter_c (by use) */
#define D_80429E80          0x80429E80u /* (by use) */
#define D_80429E82          0x80429E82u /* (by use) */
#define D_80429E98          0x80429E98u /* m_instance__5dCd_c (by use) */
#define D_80429F10          0x80429F10u /* m_instance__11dEnemyMng_c (by use) */
#define D_80429F30          0x80429F30u /* (by use) */
#define D_80429FB0          0x80429FB0u /* (by use) */
#define D_8042A008          0x8042A008u /* m_instance__8dQuake_c (by use) */
#define D_8042A038          0x8042A038u /* DVDClass (by use) */
#define D_8042A050          0x8042A050u /* m_instance__11dScoreMng_c (by use) */
#define D_8042A078          0x8042A078u /* m_instance__16dSwitchFlagMng_c (by use) */
#define D_8042A1C8          0x8042A1C8u /* m_instance__10dScStage_c (by use) */
#define D_8042A44C          0x8042A44Cu /* archiveHeap__5mHeap (by use) */
#define D_8042A488          0x8042A488u /* sInstance__11SndAudioMgr (by use) */
#define D_8042BB08          0x8042BB08u /* (by use) */
#define D_8042BB0C          0x8042BB0Cu /* (by use) */
#define D_8042C1A0          0x8042C1A0u /* (by use) */
#define D_8042C1A4          0x8042C1A4u /* (by use) */
#define D_8042CC88          0x8042CC88u /* smc_SCORE_X__11dScoreMng_c (by use) */
#define D_8042CC8C          0x8042CC8Cu /* smc_SCORE_Y__11dScoreMng_c (by use) */
#define D_8099CC88          0x8099CC88u /* (by use) */
#define D_809A2F20          0x809A2F20u /* (by use) */
#define D_809A8AD0          0x809A8AD0u /* (by use) */
#define D_809AE280          0x809AE280u /* __dt__8dIceInfoFv (by use) */
#define D_809D2910          0x809D2910u /* (by use) */
#define D_80A8E560          0x80A8E560u /* (by use) */
#define D_80A8F090          0x80A8F090u /* (by use) */
#define D_80A8F0E0          0x80A8F0E0u /* (by use) */
#define D_80A8F130          0x80A8F130u /* (by use) */
#define D_80A8FBE0          0x80A8FBE0u /* (by use) */
#define D_80A913B0          0x80A913B0u /* (by use) */
#define D_80A91AC0          0x80A91AC0u /* (by use) */
#define D_80A91B10          0x80A91B10u /* (by use) */
#define D_80A91B60          0x80A91B60u /* (by use) */
#define D_80A91BF0          0x80A91BF0u /* (by use) */
#define D_80A91C10          0x80A91C10u /* (by use) */
#define D_80A91C30          0x80A91C30u /* (by use) */
#define D_80A925F0          0x80A925F0u /* (by use) */
#define D_80A93850          0x80A93850u /* (by use) */
#define D_80A94C50          0x80A94C50u /* (by use) */
#define D_80A94F70          0x80A94F70u /* (by use) */
#define D_80A96630          0x80A96630u /* (by use) */
#define D_80A978D0          0x80A978D0u /* (by use) */
#define D_80A98E70          0x80A98E70u /* (by use) */
#define D_80A9A310          0x80A9A310u /* (by use) */
#define D_80A9B340          0x80A9B340u /* (by use) */
#define D_80A9B3A0          0x80A9B3A0u /* (by use) */
#define LRF_BSS_AAC0        0x80B1AAC0u /* (bss, by use) */
#define LRF_BSS_AAD0        0x80B1AAD0u /* (bss, by use) */
#define LRF_BSS_AADC        0x80B1AADCu /* (bss, by use) */
#define LRF_BSS_AAE0        0x80B1AAE0u /* (bss, by use) */
#define LRF_BSS_AAE4        0x80B1AAE4u /* (bss, by use) */
#define LRF_BSS_AAE8        0x80B1AAE8u /* (bss, by use) */
#define LRF_BSS_AAEC        0x80B1AAECu /* (bss, by use) */
#define LRF_BSS_AAF0        0x80B1AAF0u /* (bss, by use) */
#define LRF_BSS_AAF4        0x80B1AAF4u /* (bss, by use) */
#define LRF_BSS_AAF8        0x80B1AAF8u /* (bss, by use) */
#define LRF_BSS_AAFC        0x80B1AAFCu /* (bss, by use) */
#define LRF_BSS_AB00        0x80B1AB00u /* (bss, by use) */
#define LRF_BSS_AB10        0x80B1AB10u /* (bss, by use) */
#define LRF_BSS_AB1C        0x80B1AB1Cu /* (bss, by use) */
#define LRF_BSS_AB20        0x80B1AB20u /* (bss, by use) */
#define LRF_BSS_AB24        0x80B1AB24u /* (bss, by use) */
#define LRF_BSS_AB28        0x80B1AB28u /* (bss, by use) */
#define LRF_BSS_AB2C        0x80B1AB2Cu /* (bss, by use) */
#define LRF_BSS_AB30        0x80B1AB30u /* (bss, by use) */
#define LRF_BSS_AB34        0x80B1AB34u /* (bss, by use) */
#define LRF_BSS_AB38        0x80B1AB38u /* (bss, by use) */
#define LRF_BSS_AB3C        0x80B1AB3Cu /* (bss, by use) */
#define LRF_DATA_6644       0x80B06644u /* "g3d/test_lift.brres" (data, by use) */
#define LRF_DATA_6658       0x80B06658u /* "test_lift" (data, by use) */
#define LRF_DATA_6970       0x80B06970u /* (data, by use) */
#define LRF_PROFILE         0x80B06638u /* the profile EN_LIFT_ROTATION_FULL (id 421, its build first) and the unit's data after it */
#define LRF_PTMF            0x80B068E8u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define LRF_RO_4118         0x80AD4118u /* 0.5f (rodata, by use) */
#define LRF_RO_411C         0x80AD411Cu /* 1f (rodata, by use) */
#define LRF_RO_4120         0x80AD4120u /* -20f (rodata, by use) */
#define LRF_RO_4124         0x80AD4124u /* -40f (rodata, by use) */
#define LRF_RO_4128         0x80AD4128u /* 20f (rodata, by use) */
#define LRF_RO_412C         0x80AD412Cu /* 32f (rodata, by use) */
#define LRF_RO_4130         0x80AD4130u /* u32 0 (rodata, by use) */
#define LRF_RO_4138         0x80AD4138u /* (double) 2^52: the int-to-float constant (rodata, by use) */
#define LRF_RO_4140         0x80AD4140u /* 0.00390625f (rodata, by use) */
#define LRF_STR_MOVE        0x80B06950u /* "daEnRotBlock_c::StateID_Move" */
#define LRF_STR_SEARCH      0x80B06930u /* "daEnRotBlock_c::StateID_Search" */
#define LRF_VTABLE          0x80B06668u /* daEnRotBlock_c's vtable */
#define LS_RO_40F8          0x80AD40F8u /* 16f (rodata, by use) */
#define LS_RO_40FC          0x80AD40FCu /* 5f (rodata, by use) */
#define LS_RO_4100          0x80AD4100u /* u32 0 (rodata, by use) */
#define LS_RO_4108          0x80AD4108u /* (double) 2^52: the int-to-float constant (rodata, by use) */
#define LS_RO_4110          0x80AD4110u /* (double) 2^52 + 2^31: the int-to-float constant (rodata, by use) */
#define LS_VTABLE           0x80B063B8u /* daEnLrStopDw_c's vtable */
#define PPP_BSS_A4E0        0x80B1A4E0u /* (bss, by use) */
#define PPP_BSS_A4F0        0x80B1A4F0u /* (bss, by use) */
#define PPP_BSS_A4FC        0x80B1A4FCu /* (bss, by use) */
#define PPP_BSS_A500        0x80B1A500u /* (bss, by use) */
#define PPP_BSS_A504        0x80B1A504u /* (bss, by use) */
#define PPP_BSS_A508        0x80B1A508u /* (bss, by use) */
#define PPP_BSS_A50C        0x80B1A50Cu /* (bss, by use) */
#define PPP_BSS_A510        0x80B1A510u /* (bss, by use) */
#define PPP_BSS_A514        0x80B1A514u /* (bss, by use) */
#define PPP_BSS_A518        0x80B1A518u /* (bss, by use) */
#define PPP_BSS_A51C        0x80B1A51Cu /* (bss, by use) */
#define PPP_DATA_3EE8       0x80B03EE8u /* (data, by use) */
#define PPP_PROFILE         0x80B03DB0u /* the profile EN_PUKUPUKU_PARENT (id 157, its build first) and the unit's data after it */
#define PPP_PTMF            0x80B03EA0u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define PPP_RO_3E30         0x80AD3E30u /* 32f (rodata, by use) */
#define PPP_RO_3E38         0x80AD3E38u /* u32 0 (rodata, by use) */
#define PPP_RO_3E3C         0x80AD3E3Cu /* 32f (rodata, by use) */
#define PPP_RO_3E7C         0x80AD3E7Cu /* 0.5f (rodata, by use) */
#define PPP_RO_3E80         0x80AD3E80u /* 64f (rodata, by use) */
#define PPP_RO_3E84         0x80AD3E84u /* 32f (rodata, by use) */
#define PPP_RO_3E88         0x80AD3E88u /* (double) 2^52 + 2^31: the int-to-float constant (rodata, by use) */
#define PPP_RO_3E90         0x80AD3E90u /* u32 0 (rodata, by use) */
#define PPP_RO_3E94         0x80AD3E94u /* 0.25f (rodata, by use) */
#define PPP_RO_3E98         0x80AD3E98u /* 0.00390625f (rodata, by use) */
#define PPP_STR_MOVE        0x80B03EC4u /* "daEnPukuPukuParent_c::StateID_Move" */
#define PPP_VTABLE          0x80B03DC0u /* daEnPukuPukuParent_c's vtable */
#define RB_BSS_AB80         0x80B1AB80u /* (bss, by use) */
#define RB_BSS_AB8C         0x80B1AB8Cu /* (bss, by use) */
#define RB_BSS_AB98         0x80B1AB98u /* (bss, by use) */
#define RB_BSS_AB9C         0x80B1AB9Cu /* (bss, by use) */
#define RB_BSS_ABA0         0x80B1ABA0u /* (bss, by use) */
#define RB_BSS_ABA4         0x80B1ABA4u /* (bss, by use) */
#define RB_BSS_ABA8         0x80B1ABA8u /* (bss, by use) */
#define RB_BSS_ABAC         0x80B1ABACu /* (bss, by use) */
#define RB_BSS_ABB0         0x80B1ABB0u /* (bss, by use) */
#define RB_BSS_ABB4         0x80B1ABB4u /* (bss, by use) */
#define RB_BSS_ABB8         0x80B1ABB8u /* (bss, by use) */
#define RB_BSS_ABBC         0x80B1ABBCu /* (bss, by use) */
#define RB_BSS_ABC0         0x80B1ABC0u /* (bss, by use) */
#define RB_BSS_ABD0         0x80B1ABD0u /* (bss, by use) */
#define RB_BSS_ABDC         0x80B1ABDCu /* (bss, by use) */
#define RB_BSS_ABE0         0x80B1ABE0u /* (bss, by use) */
#define RB_BSS_ABE4         0x80B1ABE4u /* (bss, by use) */
#define RB_BSS_ABE8         0x80B1ABE8u /* (bss, by use) */
#define RB_BSS_ABEC         0x80B1ABECu /* (bss, by use) */
#define RB_BSS_ABF0         0x80B1ABF0u /* (bss, by use) */
#define RB_BSS_ABF4         0x80B1ABF4u /* (bss, by use) */
#define RB_BSS_ABF8         0x80B1ABF8u /* (bss, by use) */
#define RB_BSS_ABFC         0x80B1ABFCu /* (bss, by use) */
#define RB_DATA_707C        0x80B0707Cu /* "g3d/block_roulette.brres" (data, by use) */
#define RB_DATA_7098        0x80B07098u /* "block_roulette" (data, by use) */
#define RB_DATA_70A8        0x80B070A8u /* "block_roulette_glass" (data, by use) */
#define RB_DATA_70C0        0x80B070C0u /* "block_roulette_empty" (data, by use) */
#define RB_DATA_7418        0x80B07418u /* "daEnRouletBlock_c::StateID_Wait" (data, by use) */
#define RB_DATA_7438        0x80B07438u /* "daEnRouletBlock_c::StateID_HitEnd" (data, by use) */
#define RB_DATA_745C        0x80B0745Cu /* (data, by use) */
#define RB_DATA_7490        0x80B07490u /* (data, by use) */
#define RB_PROFILE          0x80B07070u /* the profile EN_RULETBLOCK (id 505, its build first) and the unit's data after it */
#define RB_PTMF             0x80B073D0u /* StateID_Wait's (virtuals: {0, vtable slot, 0x60}) and StateID_HitEnd's functions as PTMFs (finalize, execute, initialize) */
#define RB_RO_41C8          0x80AD41C8u /* 0xFFFFFFFF (rodata, by use) */
#define RB_RO_41CC          0x80AD41CCu /* 500f (rodata, by use) */
#define RB_RO_41D0          0x80AD41D0u /* 1f (rodata, by use) */
#define RB_RO_41D4          0x80AD41D4u /* -12f (rodata, by use) */
#define RB_RO_41D8          0x80AD41D8u /* 24f (rodata, by use) */
#define RB_RO_41DC          0x80AD41DCu /* 12f (rodata, by use) */
#define RB_RO_41E0          0x80AD41E0u /* u32 0 (rodata, by use) */
#define RB_RO_41E4          0x80AD41E4u /* 8f (rodata, by use) */
#define RB_RO_41E8          0x80AD41E8u /* u32 2 (rodata, by use) */
#define RB_RO_4208          0x80AD4208u /* u32 0 (rodata, by use) */
#define RB_VTABLE           0x80B070D8u /* daEnRouletBlock_c's vtable */
#define RC_BSS_A820         0x80B1A820u /* (bss, by use) */
#define RC_BSS_A830         0x80B1A830u /* (bss, by use) */
#define RC_BSS_A83C         0x80B1A83Cu /* (bss, by use) */
#define RC_BSS_A840         0x80B1A840u /* (bss, by use) */
#define RC_BSS_A844         0x80B1A844u /* (bss, by use) */
#define RC_BSS_A848         0x80B1A848u /* (bss, by use) */
#define RC_BSS_A84C         0x80B1A84Cu /* (bss, by use) */
#define RC_BSS_A850         0x80B1A850u /* (bss, by use) */
#define RC_BSS_A854         0x80B1A854u /* (bss, by use) */
#define RC_BSS_A858         0x80B1A858u /* (bss, by use) */
#define RC_BSS_A85C         0x80B1A85Cu /* (bss, by use) */
#define RC_BSS_A860         0x80B1A860u /* (bss, by use) */
#define RC_BSS_A870         0x80B1A870u /* (bss, by use) */
#define RC_BSS_A87C         0x80B1A87Cu /* (bss, by use) */
#define RC_BSS_A880         0x80B1A880u /* (bss, by use) */
#define RC_BSS_A884         0x80B1A884u /* (bss, by use) */
#define RC_BSS_A888         0x80B1A888u /* (bss, by use) */
#define RC_BSS_A88C         0x80B1A88Cu /* (bss, by use) */
#define RC_BSS_A890         0x80B1A890u /* (bss, by use) */
#define RC_BSS_A894         0x80B1A894u /* (bss, by use) */
#define RC_BSS_A898         0x80B1A898u /* (bss, by use) */
#define RC_BSS_A89C         0x80B1A89Cu /* (bss, by use) */
#define RC_BSS_A8A0         0x80B1A8A0u /* (bss, by use) */
#define RC_BSS_A8B0         0x80B1A8B0u /* (bss, by use) */
#define RC_BSS_A8BC         0x80B1A8BCu /* (bss, by use) */
#define RC_BSS_A8C0         0x80B1A8C0u /* (bss, by use) */
#define RC_BSS_A8C4         0x80B1A8C4u /* (bss, by use) */
#define RC_BSS_A8C8         0x80B1A8C8u /* (bss, by use) */
#define RC_BSS_A8CC         0x80B1A8CCu /* (bss, by use) */
#define RC_BSS_A8D0         0x80B1A8D0u /* (bss, by use) */
#define RC_BSS_A8D4         0x80B1A8D4u /* (bss, by use) */
#define RC_BSS_A8D8         0x80B1A8D8u /* (bss, by use) */
#define RC_BSS_A8DC         0x80B1A8DCu /* (bss, by use) */
#define RC_BSS_A8E0         0x80B1A8E0u /* (bss, by use) */
#define RC_BSS_A8F0         0x80B1A8F0u /* (bss, by use) */
#define RC_BSS_A8FC         0x80B1A8FCu /* (bss, by use) */
#define RC_BSS_A900         0x80B1A900u /* (bss, by use) */
#define RC_BSS_A904         0x80B1A904u /* (bss, by use) */
#define RC_BSS_A908         0x80B1A908u /* (bss, by use) */
#define RC_BSS_A90C         0x80B1A90Cu /* (bss, by use) */
#define RC_BSS_A910         0x80B1A910u /* (bss, by use) */
#define RC_BSS_A914         0x80B1A914u /* (bss, by use) */
#define RC_BSS_A918         0x80B1A918u /* (bss, by use) */
#define RC_BSS_A91C         0x80B1A91Cu /* (bss, by use) */
#define RC_BSS_A920         0x80B1A920u /* (bss, by use) */
#define RC_BSS_A924         0x80B1A924u /* (bss, by use) */
#define RC_BSS_A928         0x80B1A928u /* (bss, by use) */
#define RC_BSS_A92C         0x80B1A92Cu /* (bss, by use) */
#define RC_BSS_A930         0x80B1A930u /* (bss, by use) */
#define RC_BSS_A934         0x80B1A934u /* (bss, by use) */
#define RC_BSS_A938         0x80B1A938u /* (bss, by use) */
#define RC_BSS_A93C         0x80B1A93Cu /* (bss, by use) */
#define RC_DATA_5424        0x80B05424u /* (data, by use) */
#define RC_DATA_5428        0x80B05428u /* (data, by use) */
#define RC_DATA_542C        0x80B0542Cu /* (data, by use) */
#define RC_DATA_5430        0x80B05430u /* (data, by use) */
#define RC_DATA_5440        0x80B05440u /* "Wm_ob_redcoinkira" (data, by use) */
#define RC_DATA_5454        0x80B05454u /* "g3d/obj_coin.brres" (data, by use) */
#define RC_DATA_5468        0x80B05468u /* "obj_coin" (data, by use) */
#define RC_DATA_5474        0x80B05474u /* "obj_coin_red" (data, by use) */
#define RC_DATA_5774        0x80B05774u /* (data, by use) */
#define RC_DATA_5778        0x80B05778u /* (data, by use) */
#define RC_DATA_577C        0x80B0577Cu /* (data, by use) */
#define RC_DATA_5780        0x80B05780u /* (data, by use) */
#define RC_DATA_5784        0x80B05784u /* (data, by use) */
#define RC_DATA_5788        0x80B05788u /* (data, by use) */
#define RC_DATA_578C        0x80B0578Cu /* (data, by use) */
#define RC_DATA_5790        0x80B05790u /* (data, by use) */
#define RC_DATA_5794        0x80B05794u /* (data, by use) */
#define RC_DATA_5810        0x80B05810u /* (data, by use) */
#define RC_PROFILE          0x80B05418u /* the profile EN_REDCOIN (id 409, its build first) and the unit's data after it */
#define RC_PTMF             0x80B05708u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define RC_RO_3FA0          0x80AD3FA0u /* 0xFFFFFFFF (rodata, by use) */
#define RC_RO_3FA8          0x80AD3FA8u /* u32 0 (rodata, by use) */
#define RC_RO_3FAC          0x80AD3FACu /* 8f (rodata, by use) */
#define RC_RO_3FB0          0x80AD3FB0u /* 16f (rodata, by use) */
#define RC_RO_3FB4          0x80AD3FB4u /* 16f (rodata, by use) */
#define RC_RO_3FB8          0x80AD3FB8u /* u32 0 (rodata, by use) */
#define RC_RO_3FBC          0x80AD3FBCu /* 16f (rodata, by use) */
#define RC_RO_3FC0          0x80AD3FC0u /* 32f (rodata, by use) */
#define RC_RO_3FC4          0x80AD3FC4u /* 32f (rodata, by use) */
#define RC_RO_3FC8          0x80AD3FC8u /* -3000f (rodata, by use) */
#define RC_RO_3FCC          0x80AD3FCCu /* -32f (rodata, by use) */
#define RC_RO_3FD0          0x80AD3FD0u /* 500f (rodata, by use) */
#define RC_RO_3FD4          0x80AD3FD4u /* 1f (rodata, by use) */
#define RC_RO_3FD8          0x80AD3FD8u /* u32 0 (rodata, by use) */
#define RC_RO_3FDC          0x80AD3FDCu /* 8f (rodata, by use) */
#define RC_RO_3FE0          0x80AD3FE0u /* u32 8 (rodata, by use) */
#define RC_RO_4000          0x80AD4000u /* 5500f (rodata, by use) */
#define RC_RO_4004          0x80AD4004u /* 32f (rodata, by use) */
#define RC_RO_4008          0x80AD4008u /* u32 9 (rodata, by use) */
#define RC_RO_4018          0x80AD4018u /* 2f (rodata, by use) */
#define RC_RO_401C          0x80AD401Cu /* -4f (rodata, by use) */
#define RC_RO_4020          0x80AD4020u /* -0.1875f (rodata, by use) */
#define RC_RO_4024          0x80AD4024u /* 3f (rodata, by use) */
#define RC_RO_4028          0x80AD4028u /* -1.5f (rodata, by use) */
#define RC_RO_402C          0x80AD402Cu /* -8f (rodata, by use) */
#define RC_STR_EATOUT       0x80B057F0u /* "daEnRedcoin_c::StateID_EatOut" */
#define RC_STR_GETDEMO      0x80B057D0u /* "daEnRedcoin_c::StateID_GetDemo" */
#define RC_STR_MOVE         0x80B057B4u /* "daEnRedcoin_c::StateID_Move" */
#define RC_STR_WAIT         0x80B05798u /* "daEnRedcoin_c::StateID_Wait" */
#define RC_VTABLE           0x80B05488u /* daEnRedcoin_c's vtable */
#define RG_BSS_AB40         0x80B1AB40u /* (bss, by use) */
#define RG_BSS_AB50         0x80B1AB50u /* (bss, by use) */
#define RG_BSS_AB5C         0x80B1AB5Cu /* (bss, by use) */
#define RG_BSS_AB60         0x80B1AB60u /* (bss, by use) */
#define RG_BSS_AB64         0x80B1AB64u /* (bss, by use) */
#define RG_BSS_AB68         0x80B1AB68u /* (bss, by use) */
#define RG_BSS_AB6C         0x80B1AB6Cu /* (bss, by use) */
#define RG_BSS_AB70         0x80B1AB70u /* (bss, by use) */
#define RG_BSS_AB74         0x80B1AB74u /* (bss, by use) */
#define RG_BSS_AB78         0x80B1AB78u /* (bss, by use) */
#define RG_BSS_AB7C         0x80B1AB7Cu /* (bss, by use) */
#define RG_DATA_5DC0        0x80AD5DC0u /* (data, by use) */
#define RG_DATA_6C44        0x80B06C44u /* "Wm_en_teresavanish" (data, by use) */
#define RG_DATA_6C90        0x80B06C90u /* (data, by use) */
#define RG_DATA_6CF4        0x80B06CF4u /* (data, by use) */
#define RG_DATA_6D18        0x80B06D18u /* "g3d/teresa.brres" (data, by use) */
#define RG_DATA_6D2C        0x80B06D2Cu /* "teresa" (data, by use) */
#define RG_DATA_6D34        0x80B06D34u /* "fog" (data, by use) */
#define RG_DATA_6D38        0x80B06D38u /* "Wm_en_teresatail" (data, by use) */
#define RG_DATA_7038        0x80B07038u /* (data, by use) */
#define RG_PROFILE          0x80B06C38u /* the profile EN_ROTATION_GHOST (id 369, its build first) and the unit's data after it */
#define RG_PTMF             0x80B06FE8u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define RG_RO_4150          0x80AD4150u /* 0xFFFFFFFF (rodata, by use) */
#define RG_RO_4168          0x80AD4168u /* 0x2000E000 (rodata, by use) */
#define RG_RO_416C          0x80AD416Cu /* 0x0100FF00 (rodata, by use) */
#define RG_RO_4170          0x80AD4170u /* u32 0 (rodata, by use) */
#define RG_RO_4174          0x80AD4174u /* u32 0 (rodata, by use) */
#define RG_RO_4178          0x80AD4178u /* 64f (rodata, by use) */
#define RG_RO_417C          0x80AD417Cu /* 64f (rodata, by use) */
#define RG_RO_4180          0x80AD4180u /* u32 0 (rodata, by use) */
#define RG_RO_41A4          0x80AD41A4u /* u32 0 (rodata, by use) */
#define RG_RO_41A8          0x80AD41A8u /* 8f (rodata, by use) */
#define RG_RO_41AC          0x80AD41ACu /* 1f (rodata, by use) */
#define RG_RO_41B0          0x80AD41B0u /* 11f (rodata, by use) */
#define RG_RO_41B4          0x80AD41B4u /* 1.2f (rodata, by use) */
#define RG_RO_41B8          0x80AD41B8u /* 4f (rodata, by use) */
#define RG_RO_41BC          0x80AD41BCu /* 6f (rodata, by use) */
#define RG_RO_41C0          0x80AD41C0u /* 24f (rodata, by use) */
#define RG_STR_ROTETIONMOVE 0x80B0700Cu /* "daEnRotarionGhost_c::StateID_RotetionMove" */
#define RG_VTABLE           0x80B06D50u /* daEnRotarionGhost_c's vtable */
#define RMC_BSS_A940        0x80B1A940u /* (bss, by use) */
#define RMC_BSS_A950        0x80B1A950u /* (bss, by use) */
#define RMC_BSS_A95C        0x80B1A95Cu /* (bss, by use) */
#define RMC_BSS_A960        0x80B1A960u /* (bss, by use) */
#define RMC_BSS_A964        0x80B1A964u /* (bss, by use) */
#define RMC_BSS_A968        0x80B1A968u /* (bss, by use) */
#define RMC_BSS_A96C        0x80B1A96Cu /* (bss, by use) */
#define RMC_BSS_A970        0x80B1A970u /* (bss, by use) */
#define RMC_BSS_A974        0x80B1A974u /* (bss, by use) */
#define RMC_BSS_A978        0x80B1A978u /* (bss, by use) */
#define RMC_BSS_A97C        0x80B1A97Cu /* (bss, by use) */
#define RMC_BSS_A980        0x80B1A980u /* (bss, by use) */
#define RMC_BSS_A990        0x80B1A990u /* (bss, by use) */
#define RMC_BSS_A99C        0x80B1A99Cu /* (bss, by use) */
#define RMC_BSS_A9A0        0x80B1A9A0u /* (bss, by use) */
#define RMC_BSS_A9A4        0x80B1A9A4u /* (bss, by use) */
#define RMC_BSS_A9A8        0x80B1A9A8u /* (bss, by use) */
#define RMC_BSS_A9AC        0x80B1A9ACu /* (bss, by use) */
#define RMC_BSS_A9B0        0x80B1A9B0u /* (bss, by use) */
#define RMC_BSS_A9B4        0x80B1A9B4u /* (bss, by use) */
#define RMC_BSS_A9B8        0x80B1A9B8u /* (bss, by use) */
#define RMC_BSS_A9BC        0x80B1A9BCu /* (bss, by use) */
#define RMC_BSS_A9C0        0x80B1A9C0u /* (bss, by use) */
#define RMC_BSS_A9D0        0x80B1A9D0u /* (bss, by use) */
#define RMC_BSS_A9DC        0x80B1A9DCu /* (bss, by use) */
#define RMC_BSS_A9E0        0x80B1A9E0u /* (bss, by use) */
#define RMC_BSS_A9E4        0x80B1A9E4u /* (bss, by use) */
#define RMC_BSS_A9E8        0x80B1A9E8u /* (bss, by use) */
#define RMC_BSS_A9EC        0x80B1A9ECu /* (bss, by use) */
#define RMC_BSS_A9F0        0x80B1A9F0u /* (bss, by use) */
#define RMC_BSS_A9F4        0x80B1A9F4u /* (bss, by use) */
#define RMC_BSS_A9F8        0x80B1A9F8u /* (bss, by use) */
#define RMC_BSS_A9FC        0x80B1A9FCu /* (bss, by use) */
#define RMC_BSS_AA00        0x80B1AA00u /* (bss, by use) */
#define RMC_BSS_AA10        0x80B1AA10u /* (bss, by use) */
#define RMC_BSS_AA1C        0x80B1AA1Cu /* (bss, by use) */
#define RMC_BSS_AA20        0x80B1AA20u /* (bss, by use) */
#define RMC_BSS_AA24        0x80B1AA24u /* (bss, by use) */
#define RMC_BSS_AA28        0x80B1AA28u /* (bss, by use) */
#define RMC_BSS_AA2C        0x80B1AA2Cu /* (bss, by use) */
#define RMC_BSS_AA30        0x80B1AA30u /* (bss, by use) */
#define RMC_BSS_AA34        0x80B1AA34u /* (bss, by use) */
#define RMC_BSS_AA38        0x80B1AA38u /* (bss, by use) */
#define RMC_BSS_AA3C        0x80B1AA3Cu /* (bss, by use) */
#define RMC_BSS_AA40        0x80B1AA40u /* (bss, by use) */
#define RMC_BSS_AA50        0x80B1AA50u /* (bss, by use) */
#define RMC_BSS_AA5C        0x80B1AA5Cu /* (bss, by use) */
#define RMC_BSS_AA60        0x80B1AA60u /* (bss, by use) */
#define RMC_BSS_AA64        0x80B1AA64u /* (bss, by use) */
#define RMC_BSS_AA68        0x80B1AA68u /* (bss, by use) */
#define RMC_BSS_AA6C        0x80B1AA6Cu /* (bss, by use) */
#define RMC_BSS_AA70        0x80B1AA70u /* (bss, by use) */
#define RMC_BSS_AA74        0x80B1AA74u /* (bss, by use) */
#define RMC_BSS_AA78        0x80B1AA78u /* (bss, by use) */
#define RMC_BSS_AA7C        0x80B1AA7Cu /* (bss, by use) */
#define RMC_BSS_AA80        0x80B1AA80u /* (bss, by use) */
#define RMC_BSS_AA90        0x80B1AA90u /* (bss, by use) */
#define RMC_BSS_AA9C        0x80B1AA9Cu /* (bss, by use) */
#define RMC_BSS_AAA0        0x80B1AAA0u /* (bss, by use) */
#define RMC_BSS_AAA4        0x80B1AAA4u /* (bss, by use) */
#define RMC_BSS_AAA8        0x80B1AAA8u /* (bss, by use) */
#define RMC_BSS_AAAC        0x80B1AAACu /* (bss, by use) */
#define RMC_BSS_AAB0        0x80B1AAB0u /* (bss, by use) */
#define RMC_BSS_AAB4        0x80B1AAB4u /* (bss, by use) */
#define RMC_BSS_AAB8        0x80B1AAB8u /* (bss, by use) */
#define RMC_BSS_AABC        0x80B1AABCu /* (bss, by use) */
#define RMC_DATA_5854       0x80B05854u /* "g3d/MG_remo_cannon.brres" (data, by use) */
#define RMC_DATA_5870       0x80B05870u /* "MG_remo_cannon" (data, by use) */
#define RMC_DATA_5880       0x80B05880u /* "MG_remo_cannon_guide" (data, by use) */
#define RMC_DATA_5898       0x80B05898u /* "guide_wait" (data, by use) */
#define RMC_DATA_58A4       0x80B058A4u /* "guide_st" (data, by use) */
#define RMC_DATA_58B0       0x80B058B0u /* "change_mark" (data, by use) */
#define RMC_DATA_58BC       0x80B058BCu /* "Wm_mg_dischargetail01" (data, by use) */
#define RMC_DATA_58D4       0x80B058D4u /* "Wm_mg_dischargetail02" (data, by use) */
#define RMC_DATA_58EC       0x80B058ECu /* "Wm_en_burst_m" (data, by use) */
#define RMC_DATA_58FC       0x80B058FCu /* "shoot" (data, by use) */
#define RMC_DATA_5904       0x80B05904u /* "Wm_mg_discharge01" (data, by use) */
#define RMC_DATA_5918       0x80B05918u /* "Wm_mg_discharge02" (data, by use) */
#define RMC_DATA_592C       0x80B0592Cu /* "Wm_mg_discharge03_r" (data, by use) */
#define RMC_DATA_5940       0x80B05940u /* "Wm_mg_discharge03_g" (data, by use) */
#define RMC_DATA_5954       0x80B05954u /* "Wm_mg_discharge03_b" (data, by use) */
#define RMC_DATA_5968       0x80B05968u /* "Wm_mg_discharge03_y" (data, by use) */
#define RMC_DATA_597C       0x80B0597Cu /* "cannon" (data, by use) */
#define RMC_DATA_5984       0x80B05984u /* "gear" (data, by use) */
#define RMC_DATA_598C       0x80B0598Cu /* "mark" (data, by use) */
#define RMC_DATA_5C18       0x80B05C18u /* (data, by use) */
#define RMC_DATA_5DC0       0x80AD5DC0u /* (data, by use) */
#define RMC_DATA_5E1C       0x80B05E1Cu /* (data, by use) */
#define RMC_PROFILE         0x80B05848u /* the profile EN_REMOCON_CANNON (id 294, its build first) and the unit's data after it */
#define RMC_PTMF            0x80B05C60u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define RMC_RO_4058         0x80AD4058u /* 0.75f (rodata, by use) */
#define RMC_RO_4064         0x80AD4064u /* 20f (rodata, by use) */
#define RMC_RO_4068         0x80AD4068u /* 1f (rodata, by use) */
#define RMC_RO_406C         0x80AD406Cu /* 15f (rodata, by use) */
#define RMC_RO_4070         0x80AD4070u /* 7f (rodata, by use) */
#define RMC_RO_4074         0x80AD4074u /* 7f (rodata, by use) */
#define RMC_RO_4078         0x80AD4078u /* 7f (rodata, by use) */
#define RMC_RO_407C         0x80AD407Cu /* 1f (rodata, by use) */
#define RMC_RO_4080         0x80AD4080u /* u32 0 (rodata, by use) */
#define RMC_RO_4084         0x80AD4084u /* 2f (rodata, by use) */
#define RMC_RO_4088         0x80AD4088u /* 3f (rodata, by use) */
#define RMC_RO_408C         0x80AD408Cu /* 28f (rodata, by use) */
#define RMC_RO_4090         0x80AD4090u /* 32f (rodata, by use) */
#define RMC_RO_4094         0x80AD4094u /* 56f (rodata, by use) */
#define RMC_RO_4098         0x80AD4098u /* 16f (rodata, by use) */
#define RMC_RO_409C         0x80AD409Cu /* -16f (rodata, by use) */
#define RMC_RO_40A0         0x80AD40A0u /* 8f (rodata, by use) */
#define RMC_RO_40A4         0x80AD40A4u /* 4f (rodata, by use) */
#define RMC_RO_40A8         0x80AD40A8u /* 5500f (rodata, by use) */
#define RMC_RO_40AC         0x80AD40ACu /* 6f (rodata, by use) */
#define RMC_RO_40B0         0x80AD40B0u /* 14f (rodata, by use) */
#define RMC_RO_40B4         0x80AD40B4u /* 0.00390625f (rodata, by use) */
#define RMC_RO_40B8         0x80AD40B8u /* 1.4f (rodata, by use) */
#define RMC_RO_40C0         0x80AD40C0u /* (double) 2^52 + 2^31: the int-to-float constant (rodata, by use) */
#define RMC_RO_40C8         0x80AD40C8u /* 24f (rodata, by use) */
#define RMC_STR_CONTROL     0x80B05D80u /* "daEnRemoconCannon_c::StateID_Control" */
#define RMC_STR_FIRE        0x80B05DA8u /* "daEnRemoconCannon_c::StateID_Fire" */
#define RMC_STR_FIREEND     0x80B05DCCu /* "daEnRemoconCannon_c::StateID_FireEnd" */
#define RMC_STR_RECOVER     0x80B05DF4u /* "daEnRemoconCannon_c::StateID_Recover" */
#define RMC_STR_WAIT        0x80B05D38u /* "daEnRemoconCannon_c::StateID_Wait" */
#define RMC_STR_WAKEN       0x80B05D5Cu /* "daEnRemoconCannon_c::StateID_Waken" */
#define RMC_VTABLE          0x80B05998u /* daEnRemoconCannon_c's vtable */
#define RMT_VTABLE          0x80B05E60u /* daEnRemoconTorimochi_c's vtable */
#define RPC_BSS_A520        0x80B1A520u /* (bss, by use) */
#define RPC_BSS_A530        0x80B1A530u /* (bss, by use) */
#define RPC_BSS_A53C        0x80B1A53Cu /* (bss, by use) */
#define RPC_BSS_A540        0x80B1A540u /* (bss, by use) */
#define RPC_BSS_A544        0x80B1A544u /* (bss, by use) */
#define RPC_BSS_A548        0x80B1A548u /* (bss, by use) */
#define RPC_BSS_A54C        0x80B1A54Cu /* (bss, by use) */
#define RPC_BSS_A550        0x80B1A550u /* (bss, by use) */
#define RPC_BSS_A554        0x80B1A554u /* (bss, by use) */
#define RPC_BSS_A558        0x80B1A558u /* (bss, by use) */
#define RPC_BSS_A55C        0x80B1A55Cu /* (bss, by use) */
#define RPC_BSS_A560        0x80B1A560u /* (bss, by use) */
#define RPC_BSS_A570        0x80B1A570u /* (bss, by use) */
#define RPC_BSS_A57C        0x80B1A57Cu /* (bss, by use) */
#define RPC_BSS_A580        0x80B1A580u /* (bss, by use) */
#define RPC_BSS_A584        0x80B1A584u /* (bss, by use) */
#define RPC_BSS_A588        0x80B1A588u /* (bss, by use) */
#define RPC_BSS_A58C        0x80B1A58Cu /* (bss, by use) */
#define RPC_BSS_A590        0x80B1A590u /* (bss, by use) */
#define RPC_BSS_A594        0x80B1A594u /* (bss, by use) */
#define RPC_BSS_A598        0x80B1A598u /* (bss, by use) */
#define RPC_BSS_A59C        0x80B1A59Cu /* (bss, by use) */
#define RPC_DATA_3F2C       0x80B03F2Cu /* "g3d/test_lift.brres" (data, by use) */
#define RPC_DATA_3F40       0x80B03F40u /* "test_lift" (data, by use) */
#define RPC_DATA_4280       0x80B04280u /* (data, by use) */
#define RPC_DATA_42B0       0x80B042B0u /* (data, by use) */
#define RPC_DATA_42C8       0x80B042C8u /* (data, by use) */
#define RPC_DATA_43F8       0x80B043F8u /* (data, by use) */
#define RPC_DATA_9B28       0x80AF9B28u /* (data, by use) */
#define RPC_PROFILE         0x80B03F20u /* the profile EN_RAIL_POLY_CHILD (id 490, its build first) and the unit's data after it */
#define RPC_PTMF            0x80B04360u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define RPC_RO_3EA0         0x80AD3EA0u /* -0.15f (rodata, by use) */
#define RPC_RO_3EA4         0x80AD3EA4u /* -10f (rodata, by use) */
#define RPC_RO_3EA8         0x80AD3EA8u /* 0.5f (rodata, by use) */
#define RPC_RO_3EAC         0x80AD3EACu /* 1f (rodata, by use) */
#define RPC_RO_3EB0         0x80AD3EB0u /* -16f (rodata, by use) */
#define RPC_RO_3EB4         0x80AD3EB4u /* 16f (rodata, by use) */
#define RPC_RO_3EB8         0x80AD3EB8u /* u32 0 (rodata, by use) */
#define RPC_RO_3EBC         0x80AD3EBCu /* 32f (rodata, by use) */
#define RPC_RO_3EC0         0x80AD3EC0u /* -32f (rodata, by use) */
#define RPC_RO_3EC4         0x80AD3EC4u /* 4096f (rodata, by use) */
#define RPC_RO_3EC8         0x80AD3EC8u /* (double) 2^52: the int-to-float constant (rodata, by use) */
#define RPC_STR_MOVE        0x80B043D4u /* "daEnRailPolyChild_c::StateID_Move" */
#define RPC_STR_WAITCTPARENT 0x80B043A8u /* "daEnRailPolyChild_c::StateID_WaitCtParent" */
#define RPC_VTABLE          0x80B03F50u /* daEnRailPolyChild_c's vtable */
#define RPC_VTABLE1         0x80B041D0u /* (a class of the unit's, by its vtable: not an fBase_c's - its slots by number) */
#define RPC_VTABLE2         0x80B04210u /* (a class of the unit's, by its vtable: not an fBase_c's - its slots by number) */
#define RPC_VTABLE3         0x80B04250u /* (a class of the unit's, by its vtable: not an fBase_c's - its slots by number) */
#define RPG_BSS_A6A0        0x80B1A6A0u /* (bss, by use) */
#define RPG_BSS_A6B0        0x80B1A6B0u /* (bss, by use) */
#define RPG_BSS_A6BC        0x80B1A6BCu /* (bss, by use) */
#define RPG_BSS_A6C0        0x80B1A6C0u /* (bss, by use) */
#define RPG_BSS_A6C4        0x80B1A6C4u /* (bss, by use) */
#define RPG_BSS_A6C8        0x80B1A6C8u /* (bss, by use) */
#define RPG_BSS_A6CC        0x80B1A6CCu /* (bss, by use) */
#define RPG_BSS_A6D0        0x80B1A6D0u /* (bss, by use) */
#define RPG_BSS_A6D4        0x80B1A6D4u /* (bss, by use) */
#define RPG_BSS_A6D8        0x80B1A6D8u /* (bss, by use) */
#define RPG_BSS_A6DC        0x80B1A6DCu /* (bss, by use) */
#define RPG_BSS_A6E0        0x80B1A6E0u /* (bss, by use) */
#define RPG_BSS_A6F0        0x80B1A6F0u /* (bss, by use) */
#define RPG_BSS_A6FC        0x80B1A6FCu /* (bss, by use) */
#define RPG_BSS_A700        0x80B1A700u /* (bss, by use) */
#define RPG_BSS_A704        0x80B1A704u /* (bss, by use) */
#define RPG_BSS_A708        0x80B1A708u /* (bss, by use) */
#define RPG_BSS_A70C        0x80B1A70Cu /* (bss, by use) */
#define RPG_BSS_A710        0x80B1A710u /* (bss, by use) */
#define RPG_BSS_A714        0x80B1A714u /* (bss, by use) */
#define RPG_BSS_A718        0x80B1A718u /* (bss, by use) */
#define RPG_BSS_A71C        0x80B1A71Cu /* (bss, by use) */
#define RPG_BSS_A720        0x80B1A720u /* (bss, by use) */
#define RPG_BSS_A730        0x80B1A730u /* (bss, by use) */
#define RPG_BSS_A73C        0x80B1A73Cu /* (bss, by use) */
#define RPG_BSS_A740        0x80B1A740u /* (bss, by use) */
#define RPG_BSS_A744        0x80B1A744u /* (bss, by use) */
#define RPG_BSS_A748        0x80B1A748u /* (bss, by use) */
#define RPG_BSS_A74C        0x80B1A74Cu /* (bss, by use) */
#define RPG_BSS_A750        0x80B1A750u /* (bss, by use) */
#define RPG_BSS_A754        0x80B1A754u /* (bss, by use) */
#define RPG_BSS_A758        0x80B1A758u /* (bss, by use) */
#define RPG_BSS_A75C        0x80B1A75Cu /* (bss, by use) */
#define RPG_DATA_4798       0x80B04798u /* (data, by use) */
#define RPG_DATA_47C8       0x80B047C8u /* (data, by use) */
#define RPG_DATA_47E0       0x80B047E0u /* (data, by use) */
#define RPG_DATA_4ADC       0x80B04ADCu /* "g3d/test_lift.brres" (data, by use) */
#define RPG_DATA_4AF0       0x80B04AF0u /* "test_lift" (data, by use) */
#define RPG_DATA_4AFC       0x80B04AFCu /* (data, by use) */
#define RPG_DATA_4FEC       0x80B04FECu /* (data, by use) */
#define RPG_DATA_9B28       0x80AF9B28u /* (data, by use) */
#define RPG_PROFILE         0x80B04AD0u /* the profile EN_RAIL_POLYGON (id 487, its build first) and the unit's data after it */
#define RPG_PTMF            0x80B04F18u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define RPG_RO_3F20         0x80AD3F20u /* -0.15f (rodata, by use) */
#define RPG_RO_3F24         0x80AD3F24u /* 0.5f (rodata, by use) */
#define RPG_RO_3F28         0x80AD3F28u /* 1f (rodata, by use) */
#define RPG_RO_3F30         0x80AD3F30u /* (double) 2^52: the int-to-float constant (rodata, by use) */
#define RPG_RO_3F38         0x80AD3F38u /* u32 0 (rodata, by use) */
#define RPG_RO_3F3C         0x80AD3F3Cu /* -16f (rodata, by use) */
#define RPG_RO_3F40         0x80AD3F40u /* 16f (rodata, by use) */
#define RPG_RO_3F44         0x80AD3F44u /* 32f (rodata, by use) */
#define RPG_RO_3F48         0x80AD3F48u /* -32f (rodata, by use) */
#define RPG_RO_3F4C         0x80AD3F4Cu /* 4096f (rodata, by use) */
#define RPG_RO_3F50         0x80AD3F50u /* 0.01f (rodata, by use) */
#define RPG_RO_3F54         0x80AD3F54u /* -0.01f (rodata, by use) */
#define RPG_RO_3F58         0x80AD3F58u /* 0.00390625f (rodata, by use) */
#define RPG_RO_3F5C         0x80AD3F5Cu /* 0.0001f (rodata, by use) */
#define RPG_RO_3F60         0x80AD3F60u /* 0.1f (rodata, by use) */
#define RPG_RO_3F68         0x80AD3F68u /* (double) 2^52 + 2^31: the int-to-float constant (rodata, by use) */
#define RPG_RO_3F70         0x80AD3F70u /* -0.15f (rodata, by use) */
#define RPG_STR_DROP        0x80B04FCCu /* "daEnRailPoly_c::StateID_Drop" */
#define RPG_STR_RAILMOVE    0x80B04F84u /* "daEnRailPoly_c::StateID_RailMove" */
#define RPG_STR_RAILMOVEEND 0x80B04FA8u /* "daEnRailPoly_c::StateID_RailMoveEnd" */
#define RPI_DATA_443C       0x80B0443Cu /* "g3d/ice.brres" (data, by use) */
#define RPI_DATA_444C       0x80B0444Cu /* "ice" (data, by use) */
#define RPI_DATA_4450       0x80B04450u /* "ice_A1" (data, by use) */
#define RPI_DATA_4798       0x80B04798u /* (data, by use) */
#define RPI_DATA_47C8       0x80B047C8u /* (data, by use) */
#define RPI_DATA_47E0       0x80B047E0u /* (data, by use) */
#define RPI_DATA_4AFC       0x80B04AFCu /* (data, by use) */
#define RPI_DATA_9B28       0x80AF9B28u /* (data, by use) */
#define RPI_PROFILE         0x80B04430u /* the profile EN_RAIL_POLY_ICE (id 488, its build first) and the unit's data after it */
#define RPI_RO_3ED0         0x80AD3ED0u /* u32 0 (rodata, by use) */
#define RPI_RO_3ED4         0x80AD3ED4u /* 8f (rodata, by use) */
#define RPI_RO_3ED8         0x80AD3ED8u /* -16f (rodata, by use) */
#define RPI_RO_3EDC         0x80AD3EDCu /* 0.8f (rodata, by use) */
#define RPI_RO_3EE0         0x80AD3EE0u /* (double) 2^52 + 2^31: the int-to-float constant (rodata, by use) */
#define RPI_VTABLE          0x80B04458u /* daEnRailPolyIce_c's vtable */
#define RPI_VTABLE1         0x80B046E8u /* (a class of the unit's, by its vtable: not an fBase_c's - its slots by number) */
#define RPI_VTABLE2         0x80B04728u /* (a class of the unit's, by its vtable: not an fBase_c's - its slots by number) */
#define RPI_VTABLE3         0x80B04768u /* (a class of the unit's, by its vtable: not an fBase_c's - its slots by number) */
#define RPP_BSS_A5A0        0x80B1A5A0u /* (bss, by use) */
#define RPP_BSS_A5B0        0x80B1A5B0u /* (bss, by use) */
#define RPP_BSS_A5BC        0x80B1A5BCu /* (bss, by use) */
#define RPP_BSS_A5C0        0x80B1A5C0u /* (bss, by use) */
#define RPP_BSS_A5C4        0x80B1A5C4u /* (bss, by use) */
#define RPP_BSS_A5C8        0x80B1A5C8u /* (bss, by use) */
#define RPP_BSS_A5CC        0x80B1A5CCu /* (bss, by use) */
#define RPP_BSS_A5D0        0x80B1A5D0u /* (bss, by use) */
#define RPP_BSS_A5D4        0x80B1A5D4u /* (bss, by use) */
#define RPP_BSS_A5D8        0x80B1A5D8u /* (bss, by use) */
#define RPP_BSS_A5DC        0x80B1A5DCu /* (bss, by use) */
#define RPP_BSS_A5E0        0x80B1A5E0u /* (bss, by use) */
#define RPP_BSS_A5F0        0x80B1A5F0u /* (bss, by use) */
#define RPP_BSS_A5FC        0x80B1A5FCu /* (bss, by use) */
#define RPP_BSS_A600        0x80B1A600u /* (bss, by use) */
#define RPP_BSS_A604        0x80B1A604u /* (bss, by use) */
#define RPP_BSS_A608        0x80B1A608u /* (bss, by use) */
#define RPP_BSS_A60C        0x80B1A60Cu /* (bss, by use) */
#define RPP_BSS_A610        0x80B1A610u /* (bss, by use) */
#define RPP_BSS_A614        0x80B1A614u /* (bss, by use) */
#define RPP_BSS_A618        0x80B1A618u /* (bss, by use) */
#define RPP_BSS_A61C        0x80B1A61Cu /* (bss, by use) */
#define RPP_BSS_A620        0x80B1A620u /* (bss, by use) */
#define RPP_BSS_A630        0x80B1A630u /* (bss, by use) */
#define RPP_BSS_A63C        0x80B1A63Cu /* (bss, by use) */
#define RPP_BSS_A640        0x80B1A640u /* (bss, by use) */
#define RPP_BSS_A644        0x80B1A644u /* (bss, by use) */
#define RPP_BSS_A648        0x80B1A648u /* (bss, by use) */
#define RPP_BSS_A64C        0x80B1A64Cu /* (bss, by use) */
#define RPP_BSS_A650        0x80B1A650u /* (bss, by use) */
#define RPP_BSS_A654        0x80B1A654u /* (bss, by use) */
#define RPP_BSS_A658        0x80B1A658u /* (bss, by use) */
#define RPP_BSS_A65C        0x80B1A65Cu /* (bss, by use) */
#define RPP_BSS_A660        0x80B1A660u /* (bss, by use) */
#define RPP_BSS_A670        0x80B1A670u /* (bss, by use) */
#define RPP_BSS_A67C        0x80B1A67Cu /* (bss, by use) */
#define RPP_BSS_A680        0x80B1A680u /* (bss, by use) */
#define RPP_BSS_A684        0x80B1A684u /* (bss, by use) */
#define RPP_BSS_A688        0x80B1A688u /* (bss, by use) */
#define RPP_BSS_A68C        0x80B1A68Cu /* (bss, by use) */
#define RPP_BSS_A690        0x80B1A690u /* (bss, by use) */
#define RPP_BSS_A694        0x80B1A694u /* (bss, by use) */
#define RPP_BSS_A698        0x80B1A698u /* (bss, by use) */
#define RPP_BSS_A69C        0x80B1A69Cu /* (bss, by use) */
#define RPP_DATA_4A9C       0x80B04A9Cu /* (data, by use) */
#define RPP_PROFILE         0x80B04878u /* the profile EN_RAIL_POLY_PARENT (id 489, its build first) and the unit's data after it */
#define RPP_PTMF            0x80B04968u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define RPP_RO_3EE8         0x80AD3EE8u /* -0.15f (rodata, by use) */
#define RPP_RO_3EF0         0x80AD3EF0u /* 1f (rodata, by use) */
#define RPP_RO_3EF4         0x80AD3EF4u /* u32 0 (rodata, by use) */
#define RPP_RO_3EF8         0x80AD3EF8u /* 4096f (rodata, by use) */
#define RPP_RO_3EFC         0x80AD3EFCu /* 0.01f (rodata, by use) */
#define RPP_RO_3F00         0x80AD3F00u /* -0.01f (rodata, by use) */
#define RPP_RO_3F04         0x80AD3F04u /* 0.00390625f (rodata, by use) */
#define RPP_RO_3F08         0x80AD3F08u /* 0.0001f (rodata, by use) */
#define RPP_RO_3F0C         0x80AD3F0Cu /* 0.1f (rodata, by use) */
#define RPP_RO_3F10         0x80AD3F10u /* (double) 2^52 + 2^31: the int-to-float constant (rodata, by use) */
#define RPP_RO_3F18         0x80AD3F18u /* -0.15f (rodata, by use) */
#define RPP_STR_DROP        0x80B04A78u /* "daEnRailPolyParent_c::StateID_Drop" */
#define RPP_STR_RAILMOVE    0x80B04A24u /* "daEnRailPolyParent_c::StateID_RailMove" */
#define RPP_STR_RAILMOVEEND 0x80B04A4Cu /* "daEnRailPolyParent_c::StateID_RailMoveEnd" */
#define RPP_STR_RAILMOVEWAIT 0x80B049F8u /* "daEnRailPolyParent_c::StateID_RailMoveWait" */
#define RPP_VTABLE          0x80B04888u /* daEnRailPolyParent_c's vtable */
#define RP_RO_4148          0x80AD4148u /* 1f (rodata, by use) */
#define RP_VTABLE           0x80B069B8u /* daEnRotPakkun_c's vtable */
#define RR_BSS_A760         0x80B1A760u /* (bss, by use) */
#define RR_BSS_A770         0x80B1A770u /* (bss, by use) */
#define RR_BSS_A77C         0x80B1A77Cu /* (bss, by use) */
#define RR_BSS_A780         0x80B1A780u /* (bss, by use) */
#define RR_BSS_A784         0x80B1A784u /* (bss, by use) */
#define RR_BSS_A788         0x80B1A788u /* (bss, by use) */
#define RR_BSS_A78C         0x80B1A78Cu /* (bss, by use) */
#define RR_BSS_A790         0x80B1A790u /* (bss, by use) */
#define RR_BSS_A794         0x80B1A794u /* (bss, by use) */
#define RR_BSS_A798         0x80B1A798u /* (bss, by use) */
#define RR_BSS_A79C         0x80B1A79Cu /* (bss, by use) */
#define RR_BSS_A7A0         0x80B1A7A0u /* (bss, by use) */
#define RR_BSS_A7B0         0x80B1A7B0u /* (bss, by use) */
#define RR_BSS_A7BC         0x80B1A7BCu /* (bss, by use) */
#define RR_BSS_A7C0         0x80B1A7C0u /* (bss, by use) */
#define RR_BSS_A7C4         0x80B1A7C4u /* (bss, by use) */
#define RR_BSS_A7C8         0x80B1A7C8u /* (bss, by use) */
#define RR_BSS_A7CC         0x80B1A7CCu /* (bss, by use) */
#define RR_BSS_A7D0         0x80B1A7D0u /* (bss, by use) */
#define RR_BSS_A7D4         0x80B1A7D4u /* (bss, by use) */
#define RR_BSS_A7D8         0x80B1A7D8u /* (bss, by use) */
#define RR_BSS_A7DC         0x80B1A7DCu /* (bss, by use) */
#define RR_BSS_A7E0         0x80B1A7E0u /* (bss, by use) */
#define RR_BSS_A7F0         0x80B1A7F0u /* (bss, by use) */
#define RR_BSS_A7FC         0x80B1A7FCu /* (bss, by use) */
#define RR_BSS_A800         0x80B1A800u /* (bss, by use) */
#define RR_BSS_A804         0x80B1A804u /* (bss, by use) */
#define RR_BSS_A808         0x80B1A808u /* (bss, by use) */
#define RR_BSS_A80C         0x80B1A80Cu /* (bss, by use) */
#define RR_BSS_A810         0x80B1A810u /* (bss, by use) */
#define RR_BSS_A814         0x80B1A814u /* (bss, by use) */
#define RR_BSS_A818         0x80B1A818u /* (bss, by use) */
#define RR_BSS_A81C         0x80B1A81Cu /* (bss, by use) */
#define RR_DATA_502C        0x80B0502Cu /* "g3d/red_ring.brres" (data, by use) */
#define RR_DATA_5040        0x80B05040u /* "red_ring" (data, by use) */
#define RR_DATA_504C        0x80B0504Cu /* "red_ring_fog" (data, by use) */
#define RR_DATA_505C        0x80B0505Cu /* "Wm_ob_redringkira" (data, by use) */
#define RR_DATA_5070        0x80B05070u /* "Wm_ob_redringget" (data, by use) */
#define RR_DATA_53E4        0x80B053E4u /* (data, by use) */
#define RR_DATA_5DC0        0x80AD5DC0u /* (data, by use) */
#define RR_PROFILE          0x80B05020u /* the profile EN_REDRING (id 495, its build first) and the unit's data after it */
#define RR_PTMF             0x80B05320u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define RR_RO_3F78          0x80AD3F78u /* 8f (rodata, by use) */
#define RR_RO_3F7C          0x80AD3F7Cu /* 1f (rodata, by use) */
#define RR_RO_3F80          0x80AD3F80u /* u32 0 (rodata, by use) */
#define RR_RO_3F84          0x80AD3F84u /* 468f (rodata, by use) */
#define RR_RO_3F88          0x80AD3F88u /* 20f (rodata, by use) */
#define RR_RO_3F8C          0x80AD3F8Cu /* 16f (rodata, by use) */
#define RR_RO_3F90          0x80AD3F90u /* 24f (rodata, by use) */
#define RR_RO_3F94          0x80AD3F94u /* "It$" (rodata, by use) */
#define RR_RO_3F98          0x80AD3F98u /* 0.0351562f (rodata, by use) */
#define RR_STR_KILL         0x80B053C8u /* "daEnRedRing_c::StateID_Kill" */
#define RR_STR_VANISH       0x80B053A8u /* "daEnRedRing_c::StateID_Vanish" */
#define RR_STR_WAIT         0x80B0538Cu /* "daEnRedRing_c::StateID_Wait" */
#define RR_VTABLE           0x80B05088u /* daEnRedRing_c's vtable */
#define RV_DATA_60EC        0x80B060ECu /* "Sample/tobira.bti" (data, by use) */
#define RV_DATA_6380        0x80B06380u /* (data, by use) */
#define RV_RO_40E0          0x80AD40E0u /* 1f (rodata, by use) */
#define RV_RO_40E4          0x80AD40E4u /* 18f (rodata, by use) */
#define RV_RO_40E8          0x80AD40E8u /* 8f (rodata, by use) */
#define RV_RO_40EC          0x80AD40ECu /* 0.5f (rodata, by use) */
#define RV_RO_40F0          0x80AD40F0u /* 0.54f (rodata, by use) */
#define RV_VTABLE           0x80B06100u /* daEnReverse_c's vtable */

/* ================================================================== daEnPukuPukuParent_c (ppp, linked 0x80A8D5F0-0x80A8E6DF) */

/* 0x80A8D5F0: the profile's build (EN_PUKUPUKU_PARENT): new daEnPukuPukuParent_c, its constructor inlined */
static void ppp_build(GM_CTX) {
    I2_FN(0x80A8D5F0u);
    R(3) = 2104;
    BL(0x80A8D608u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A8D618u, __ct__13dActorState_cFv_80066FC0);
        R(3) = PPP_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(3));
    }
    R(3) = R(31);
}

/* 0x80A8D640: create (vtable + 0x8) */
static void ppp_create(GM_CTX) {
    I2_FN(0x80A8D640u);
    int skip_80A8D758 = 0;
    R(4) = 0;
    R(0) = 8;
    NV_R(31, R(3));
    R(5) = R(31);
    ctx->ctr = R(0);
    for (;;) {
        gm_set_u32(R(5) + 976, R(4));
        gm_set_u32(R(5) + 980, R(4));
        gm_set_u32(R(5) + 984, R(4));
        gm_set_u32(R(5) + 988, R(4));
        gm_set_u32(R(5) + 992, R(4));
        gm_set_u32(R(5) + 996, R(4));
        gm_set_u32(R(5) + 1000, R(4));
        gm_set_u32(R(5) + 1004, R(4));
        gm_set_u32(R(5) + 1008, R(4));
        gm_set_u32(R(5) + 1012, R(4));
        gm_set_u32(R(5) + 1016, R(4));
        gm_set_u32(R(5) + 1020, R(4));
        gm_set_u32(R(5) + 1024, R(4));
        gm_set_u32(R(5) + 1028, R(4));
        gm_set_u32(R(5) + 1032, R(4));
        gm_set_u32(R(5) + 1036, R(4));
        gm_set_u32(R(5) + 1040, R(4));
        gm_set_u32(R(5) + 1044, R(4));
        gm_set_u32(R(5) + 1048, R(4));
        gm_set_u32(R(5) + 1052, R(4));
        gm_set_u32(R(5) + 1056, R(4));
        gm_set_u32(R(5) + 1060, R(4));
        gm_set_u32(R(5) + 1064, R(4));
        gm_set_u32(R(5) + 1068, R(4));
        gm_set_u32(R(5) + 1072, R(4));
        gm_set_u32(R(5) + 1076, R(4));
        gm_set_u32(R(5) + 1080, R(4));
        gm_set_u32(R(5) + 1084, R(4));
        gm_set_u32(R(5) + 1088, R(4));
        gm_set_u32(R(5) + 1092, R(4));
        gm_set_u32(R(5) + 1096, R(4));
        gm_set_u32(R(5) + 1100, R(4));
        R(5) = R(5) + 128;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(0) = gm_u32(R(3) + 4);
    R(8) = R(0) & 0xFu;
    R(7) = rotl32(R(0), 28) & 0xFu;
    cr_cmp_u(ctx, 0, R(8), 0x2u);
    R(6) = rotl32(R(0), 24) & 0xFu;
    R(5) = rotl32(R(0), 20) & 0xFu;
    R(4) = rotl32(R(0), 16) & 0xFu;
    R(0) = rotl32(R(0), 12) & 0xFu;
    gm_set_u32(R(3) + 2064, R(8));
    gm_set_u32(R(3) + 2068, R(7));
    gm_set_u32(R(3) + 2072, R(6));
    gm_set_u32(R(3) + 2076, R(5));
    gm_set_u32(R(3) + 2080, R(4));
    gm_set_u32(R(3) + 2084, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80A8D730u, hle_fn_3_EB2E0);
        R(0) = gm_u32(R(31) + 2076);
        cr_cmp_u(ctx, 0, R(0), R(3));
        if (CR_BIT(ctx, 2)) skip_80A8D758 = 1;
        if (!skip_80A8D758) {
            R(0) = 1;
            gm_set_u32(R(31) + 2092, R(0));
            R(3) = 1;
            return;
        }
    }
    if (!skip_80A8D758) {
        R(3) = R(31);
        BL(0x80A8D754u, hle_fn_3_EB2E0);
        gm_set_u32(R(31) + 2076, R(3));
    }
    R(0) = gm_u32(R(31) + 2064);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80A8D76Cu, hle_fn_3_EADE0);
    } else {
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x80A8D780u, hle_fn_3_EAF00);
        } else {
            cr_cmp_u(ctx, 0, R(0), 0x3u);
            if (CR_BIT(ctx, 2)) {
                R(3) = R(31);
                BL(0x80A8D794u, hle_fn_3_EAFE0);
            } else {
                cr_cmp_u(ctx, 0, R(0), 0x4u);
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(31);
                    BL(0x80A8D7A8u, hle_fn_3_EB110);
                } else {
                    R(3) = R(31);
                    BL(0x80A8D7B4u, hle_fn_3_EACC0);
                }
            }
        }
    }
    R(12) = gm_u32(R(31) + 916);
    R(4) = 0x80B20000u;
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = PPP_BSS_A4F0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A8D7D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A8D7F0: execute (vtable + 0x20) */
static void ppp_execute(GM_CTX) {
    I2_FN(0x80A8D7F0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2092);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80A8D818u, hle_Delete__13dStageActor_cFUc);
        R(3) = 1;
    } else {
        { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A8D830u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31);
        BL(0x80A8D838u, hle_fn_3_EB240);
        R(3) = 1;
    }
}

/* 0x80A8D850: draw (vtable + 0x2C) */
static void ppp_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x80A8D860: doDelete (vtable + 0x14) */
static void ppp_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80A8D870: (by use) calls createChild */
static void ppp_fD870(GM_CTX) {
    I2_FN(0x80A8D870u);
    R(5) = rotl32(R(5), 24) & 0xFF000000u;
    R(6) = R(4);
    R(5) = R(5) | 0x10000000u;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2084);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(5) = R(5) | 0x1000u;
    }
    R(0) = gm_u32(R(3) + 2080);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(5) = R(5) | 0x20000000u;
    }
    R(8) = gm_u8(R(31) + 911);
    R(4) = R(31);
    R(3) = 159;
    R(7) = 0;
    BL(0x80A8D8C4u, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 2088);
        R(4) = gm_u32(R(3) + 0);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(31) + R(0);
        gm_set_u32(R(3) + 976, R(4));
        R(3) = gm_u32(R(31) + 2088);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 2088, R(0));
    }
}

/* 0x80A8D900: (by use) 1 call to the row's own */
static void ppp_fD900(GM_CTX) {
    I2_FN(0x80A8D900u);
    gptr sp = gm_frame_sp;
    FU(31) = FU(1);
    NV_R(31, R(5) + 1);
    NV_R(30, 0);
    NV_R(29, R(6));
    NV_R(28, R(3));
    LFS(0, R(4) + 8);
    LFS(1, R(4) + 4);
    LFS(2, R(4) + 0);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    for (;;) {                                  /* (entered at its test) */
        cr_cmp_s(ctx, 0, (int32_t)R(30), (int32_t)R(31));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        R(3) = R(28);
        R(5) = R(29);
        R(4) = sp + 8;
        BL(0x80A8D964u, hle_fn_3_EAAA0);
        R(0) = gm_u32(R(28) + 2076);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(0, sp + 8);
            FS(0, F(0) + F(31));
            STFS(sp + 8, 0);
        } else {
            LFS(0, sp + 8);
            FS(0, F(0) - F(31));
            STFS(sp + 8, 0);
        }
        NV_R(30, R(30) + 1);
    }
}

/* 0x80A8D9C0: (by use) 1 call to the row's own */
static void ppp_fD9C0(GM_CTX) {
    I2_FN(0x80A8D9C0u);
    gptr sp = gm_frame_sp;
    FU(31) = FU(1);
    NV_R(31, R(5) + 1);
    NV_R(30, 0);
    NV_R(29, R(6));
    NV_R(28, R(3));
    LFS(0, R(4) + 8);
    LFS(1, R(4) + 4);
    LFS(2, R(4) + 0);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    for (;;) {                                  /* (entered at its test) */
        cr_cmp_s(ctx, 0, (int32_t)R(30), (int32_t)R(31));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        R(0) = R(30) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(28);
            R(5) = R(29);
            R(4) = sp + 8;
            BL(0x80A8DA2Cu, hle_fn_3_EAAA0);
        }
        R(0) = gm_u32(R(28) + 2076);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(0, sp + 8);
            FS(0, F(0) + F(31));
            STFS(sp + 8, 0);
        } else {
            LFS(0, sp + 8);
            FS(0, F(0) - F(31));
            STFS(sp + 8, 0);
        }
        NV_R(30, R(30) + 1);
    }
}

/* 0x80A8DA90: (by use) 1 call to the row's own */
static void ppp_fDA90(GM_CTX) {
    I2_FN(0x80A8DA90u);
    gptr sp = gm_frame_sp;
    NV_R(31, PPP_RO_3E30);
    NV_R(30, PPP_RO_3E38);
    LFS(31, PPP_RO_3E7C);
    NV_R(29, 0);
    NV_R(28, R(3));
    for (;;) {                                  /* (entered at its test) */
        R(3) = gm_u32(R(28) + 2072);
        R(0) = R(3) + 1;
        cr_cmp_u(ctx, 0, R(29), R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        LFS(1, R(28) + AC_POS_X);
        STFS(sp + 8, 1);
        LFS(0, R(28) + AC_POS_Y);
        STFS(sp + 12, 0);
        LFS(0, R(28) + AC_POS_Z);
        STFS(sp + 16, 0);
        R(0) = gm_u32(R(28) + 2076);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(0, R(30) + 0);
            FU(0) = FU(0) & ~0x8000000000000000ull;
            F(0) = frsp(F(0));
            FS(0, F(1) + F(0));
            STFS(sp + 8, 0);
        } else {
            LFS(0, R(30) + 0);
            FU(0) = FU(0) & ~0x8000000000000000ull;
            F(0) = frsp(F(0));
            FS(0, F(1) - F(0));
            STFS(sp + 8, 0);
        }
        R(0) = gm_u32(R(28) + 2080);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(1, sp + 12);
            LFS(0, R(30) + 0);
            FS(0, F(1) + F(0));
            STFS(sp + 12, 0);
        } else {
            LFS(1, R(30) + 0);
            LFS(0, sp + 12);
            FS(1, F(1) * F(31));
            FS(0, F(0) + F(1));
            STFS(sp + 12, 0);
        }
        LFS(1, PPP_RO_3E80);
        R(3) = R(28);
        R(5) = gm_u32(R(28) + 2068);
        R(6) = R(29);
        R(4) = sp + 8;
        BL(0x80A8DB6Cu, hle_fn_3_EAB30);
        NV_R(30, R(30) + 4);
        NV_R(29, R(29) + 1);
    }
}

/* 0x80A8DBB0: (by use) 1 call to the row's own */
static void ppp_fDBB0(GM_CTX) {
    I2_FN(0x80A8DBB0u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80AD0000u);
    NV_R(29, gm_u32(R(3) + 2068));
    NV_R(31, PPP_RO_3E30);
    NV_R(27, R(3));
    LFS(31, PPP_RO_3E7C);
    NV_R(30, PPP_RO_3E38);
    NV_R(28, 0);
    for (;;) {                                  /* (entered at its test) */
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        if (CR_BIT(ctx, 0)) break;
        GM_LOOP();
        R(0) = R(28) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            NV_R(29, R(29) - 1);
        }
        LFS(1, R(27) + AC_POS_X);
        STFS(sp + 8, 1);
        LFS(0, R(27) + AC_POS_Y);
        STFS(sp + 12, 0);
        LFS(0, R(27) + AC_POS_Z);
        STFS(sp + 16, 0);
        R(0) = gm_u32(R(27) + 2076);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(0, R(30) + 0);
            FU(0) = FU(0) & ~0x8000000000000000ull;
            F(0) = frsp(F(0));
            FS(0, F(1) + F(0));
            STFS(sp + 8, 0);
        } else {
            LFS(0, R(30) + 0);
            FU(0) = FU(0) & ~0x8000000000000000ull;
            F(0) = frsp(F(0));
            FS(0, F(1) - F(0));
            STFS(sp + 8, 0);
        }
        R(0) = gm_u32(R(27) + 2080);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(1, sp + 12);
            LFS(0, R(30) + 0);
            FS(0, F(1) + F(0));
            STFS(sp + 12, 0);
        } else {
            LFS(1, R(30) + 0);
            LFS(0, sp + 12);
            FS(1, F(1) * F(31));
            FS(0, F(0) + F(1));
            STFS(sp + 12, 0);
        }
        LFS(1, PPP_RO_3E84);
        R(3) = R(27);
        R(5) = R(29);
        R(6) = R(28);
        R(4) = sp + 8;
        BL(0x80A8DC94u, hle_fn_3_EABF0);
        NV_R(30, R(30) + 4);
        NV_R(28, R(28) + 1);
    }
    R(0) = R(28) - 1;
    gm_set_u32(R(27) + 2072, R(0));
    R(11) = sp + 48;
}

/* 0x80A8DCD0: (by use) 1 call to the row's own */
static void ppp_fDCD0(GM_CTX) {
    I2_FN(0x80A8DCD0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(31, PPP_RO_3E84);
    { uint32_t ea_ = PPP_RO_3E88; FU(30) = ld64(base, ea_); }
    NV_R(31, 0x43300000u);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {                                  /* (entered at its test) */
        R(3) = gm_u32(R(29) + 2072);
        R(0) = R(3) + 1;
        cr_cmp_u(ctx, 0, R(30), R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        R(0) = R(30) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        LFS(2, R(29) + AC_POS_X);
        FU(1) = FU(31);
        gm_set_u32(sp + 24, R(31));
        R(3) = R(29);
        R(6) = R(30);
        R(4) = sp + 8;
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        STFS(sp + 8, 2);
        FS(0, F(0) - F(30));
        LFS(3, R(29) + AC_POS_Y);
        STFS(sp + 12, 3);
        FS(0, F(31) * F(0));
        LFS(2, R(29) + AC_POS_Z);
        STFS(sp + 16, 2);
        FS(0, F(3) - F(0));
        STFS(sp + 12, 0);
        R(5) = gm_u32(R(29) + 2068);
        BL(0x80A8DD68u, hle_fn_3_EAB30);
        NV_R(30, R(30) + 1);
    }
}

/* 0x80A8DDB0: (by use) 1 call to the row's own */
static void ppp_fDDB0(GM_CTX) {
    I2_FN(0x80A8DDB0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    R(5) = 0x80AD0000u;
    LFS(31, PPP_RO_3E84);
    { uint32_t ea_ = PPP_RO_3E88; FU(30) = ld64(base, ea_); }
    NV_R(31, 0x43300000u);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {                                  /* (entered at its test) */
        R(3) = gm_u32(R(29) + 2072);
        R(0) = R(3) + 1;
        cr_cmp_u(ctx, 0, R(30), R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        LFS(1, R(29) + AC_POS_X);
        STFS(sp + 8, 1);
        LFS(0, R(29) + AC_POS_Y);
        STFS(sp + 12, 0);
        LFS(0, R(29) + AC_POS_Z);
        STFS(sp + 16, 0);
        R(0) = gm_u32(R(29) + 2076);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(30) ^ 0x80000000u;
            gm_set_u32(sp + 28, R(0));
            gm_set_u32(sp + 24, R(31));
            { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
            FS(0, F(0) - F(30));
            FS(0, F(31) * F(0));
            FS(0, F(1) + F(0));
            STFS(sp + 8, 0);
        } else {
            R(0) = R(30) ^ 0x80000000u;
            gm_set_u32(sp + 28, R(0));
            gm_set_u32(sp + 24, R(31));
            { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
            FS(0, F(0) - F(30));
            FS(0, F(31) * F(0));
            FS(0, F(1) - F(0));
            STFS(sp + 8, 0);
        }
        R(0) = R(30) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        LFS(0, sp + 12);
        FU(1) = FU(31);
        gm_set_u32(sp + 24, R(31));
        R(3) = R(29);
        R(6) = R(30);
        R(4) = sp + 8;
        { uint32_t ea_ = sp + 24; FU(2) = ld64(base, ea_); }
        FS(2, F(2) - F(30));
        FS(2, F(31) * F(2));
        FS(0, F(0) + F(2));
        STFS(sp + 12, 0);
        R(5) = gm_u32(R(29) + 2068);
        BL(0x80A8DE9Cu, hle_fn_3_EAB30);
        NV_R(30, R(30) + 1);
    }
}

/* 0x80A8DEE0: (by use) 1 call to the row's own */
static void ppp_fDEE0(GM_CTX) {
    I2_FN(0x80A8DEE0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    R(5) = 0x80AD0000u;
    LFS(31, PPP_RO_3E84);
    { uint32_t ea_ = PPP_RO_3E88; FU(30) = ld64(base, ea_); }
    NV_R(31, 0x43300000u);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {                                  /* (entered at its test) */
        R(3) = gm_u32(R(29) + 2072);
        R(0) = R(3) + 1;
        cr_cmp_u(ctx, 0, R(30), R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        LFS(1, R(29) + AC_POS_X);
        STFS(sp + 8, 1);
        LFS(0, R(29) + AC_POS_Y);
        STFS(sp + 12, 0);
        LFS(0, R(29) + AC_POS_Z);
        STFS(sp + 16, 0);
        R(0) = gm_u32(R(29) + 2076);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(30) ^ 0x80000000u;
            gm_set_u32(sp + 28, R(0));
            gm_set_u32(sp + 24, R(31));
            { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
            FS(0, F(0) - F(30));
            FS(0, F(31) * F(0));
            FS(0, F(1) + F(0));
            STFS(sp + 8, 0);
        } else {
            R(0) = R(30) ^ 0x80000000u;
            gm_set_u32(sp + 28, R(0));
            gm_set_u32(sp + 24, R(31));
            { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
            FS(0, F(0) - F(30));
            FS(0, F(31) * F(0));
            FS(0, F(1) - F(0));
            STFS(sp + 8, 0);
        }
        R(0) = R(30) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        LFS(0, sp + 12);
        FU(1) = FU(31);
        gm_set_u32(sp + 24, R(31));
        R(3) = R(29);
        R(6) = R(30);
        R(4) = sp + 8;
        { uint32_t ea_ = sp + 24; FU(2) = ld64(base, ea_); }
        FS(2, F(2) - F(30));
        FS(2, F(31) * F(2));
        FS(0, F(0) - F(2));
        STFS(sp + 12, 0);
        R(5) = gm_u32(R(29) + 2068);
        BL(0x80A8DFCCu, hle_fn_3_EAB30);
        NV_R(30, R(30) + 1);
    }
}

/* 0x80A8E010: (by use) calls search, Delete */
static void ppp_fE010(GM_CTX) {
    I2_FN(0x80A8E010u);
    NV_R(30, 0);
    NV_R(29, 0);
    NV_R(28, R(3));
    NV_R(31, R(28));
    for (;;) {                                  /* (entered at its test) */
        R(0) = gm_u32(R(28) + 2088);
        cr_cmp_u(ctx, 0, R(29), R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        R(3) = gm_u32(R(31) + 976);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            BL(0x80A8E050u, hle_search__7fBase_cFUi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                NV_R(30, R(30) + 1);
            }
        }
        NV_R(31, R(31) + 4);
        NV_R(29, R(29) + 1);
    }
    cr_cmp_u(ctx, 0, R(0), R(30));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(28);
        R(4) = 0;
        BL(0x80A8E084u, hle_Delete__13dStageActor_cFUc);
    }
}

/* 0x80A8E0B0: (by use) calls fn_80064790 */
static void ppp_fE0B0(GM_CTX) {
    I2_FN(0x80A8E0B0u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS_X);
    R(3) = sp + 16;
    STFS(sp + 8, 0);
    STFS(sp + 12, 1);
    BL(0x80A8E0D8u, hle_fn_80064790);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        R(3) = 0x80AD0000u;
        LFS(1, sp + 16);
        LFS(0, PPP_RO_3E90);
        cr_fcmp(ctx, 0, F(1), F(0));
        R(3) = ctx->cr;
        R(3) = rotl32(R(3), 1) & 0x1u;
    }
}

/* 0x80A8E110: initializeState_Move (daEnPukuPukuParent_c::StateID_Move) */
static void ppp_initializeState_Move(GM_CTX) {
}

/* 0x80A8E120: finalizeState_Move (daEnPukuPukuParent_c::StateID_Move) */
static void ppp_finalizeState_Move(GM_CTX) {
}

/* 0x80A8E130: executeState_Move (daEnPukuPukuParent_c::StateID_Move) */
static void ppp_executeState_Move(GM_CTX) {
    I2_FN(0x80A8E130u);
    gptr sp = gm_frame_sp;
    int skip_80A8E264 = 0;
    int skip_80A8E308 = 0;
    R(0) = gm_u32(R(3) + 2080);
    R(5) = 0x80AD0000u;
    NV_R(31, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(5) = PPP_RO_3E30;
    if (!CR_BIT(ctx, 2)) {
        R(6) = gm_u32(R(3) + 2064);
        R(4) = (uint32_t)gm_s16(R(3) + 2096);
        LFS(0, R(3) + AC_POS_Y);
        cr_cmp_u(ctx, 0, R(6), 0x1u);
        R(0) = R(4) + 256;
        gm_set_u16(R(3) + 2096, R(0));
        STFS(R(3) + 2000, 0);
        if (CR_BIT(ctx, 1)) {
            cr_cmp_u(ctx, 0, R(6), 0x2u);
            if (CR_BIT(ctx, 2)) skip_80A8E264 = 1;
            if (!skip_80A8E264) {
                cr_cmp_u(ctx, 0, R(6), 0x4u);
                if (CR_BIT(ctx, 2)) skip_80A8E264 = 1;
                if (!skip_80A8E264) {
                    cr_cmp_u(ctx, 0, R(6), 0x3u);
                    if (CR_BIT(ctx, 2)) skip_80A8E308 = 1;
                    if (!skip_80A8E308) {
                        R(11) = sp + 48;
                        return;
                    }
                }
            }
        }
        if (!skip_80A8E264 && !skip_80A8E308) {
            R(4) = gm_u32(R(3) + 2072);
            NV_R(27, 1);
            R(0) = R(4) + 1;
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            if (!CR_BIT(ctx, 1)) {
                R(11) = sp + 48;
                return;
            }
            R(4) = PPP_RO_3E38;
            LFS(30, PPP_RO_3E94);
            LFS(29, PPP_RO_3E98);
            NV_R(30, sp + 12);
            LFS(28, PPP_RO_3E90);
            NV_R(28, PPP_RO_3E3C);
            NV_R(29, R(3) + 4);
            for (;;) {                                  /* (entered at its test) */
                R(3) = gm_u32(R(31) + 2072);
                R(0) = R(3) + 1;
                cr_cmp_u(ctx, 0, R(27), R(0));
                if (!CR_BIT(ctx, 0)) break;
                GM_LOOP();
                R(0) = (uint32_t)gm_s16(R(31) + 2096);
                LFS(27, R(28) + 0);
                gm_set_u16(sp + 12, R(0));
                FS(31, F(27) * F(30));
                { uint32_t ea_ = R(30) + 0; psq_l(ctx, base, 0, ea_, 1, 3); }
                FS(1, F(29) * F(0));
                BL(0x80A8E218u, hle_SinFIdx__Q24nw4r4mathFf);
                FU(0) = FU(31) & ~0x8000000000000000ull;
                cr_fcmp(ctx, 0, F(31), F(28));
                F(0) = frsp(F(0));
                FS(1, F(0) * F(1));
                if (CR_BIT(ctx, 0)) {
                    FU(1) = FU(1) ^ 0x8000000000000000ull;
                }
                LFS(0, R(31) + AC_POS_Y);
                NV_R(28, R(28) + 4);
                NV_R(27, R(27) + 1);
                FS(0, F(0) + F(27));
                FS(0, F(0) - F(31));
                FS(0, F(1) + F(0));
                STFS(R(29) + 2000, 0);
                NV_R(29, R(29) + 4);
            }
            R(11) = sp + 48;
            return;
        }
        if (!skip_80A8E308) {
            R(4) = gm_u32(R(3) + 2072);
            NV_R(27, 1);
            R(0) = R(4) + 1;
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            if (!CR_BIT(ctx, 1)) {
                R(11) = sp + 48;
                return;
            }
            { uint32_t ea_ = R(5) + 88; FU(31) = ld64(base, ea_); }
            NV_R(29, sp + 10);
            LFS(30, R(5) + 108);
            NV_R(28, R(3) + 4);
            LFS(29, R(5) + 100);
            NV_R(30, 0x43300000u);
            LFS(28, R(5) + 104);
            for (;;) {                                  /* (entered at its test) */
                R(3) = gm_u32(R(31) + 2072);
                R(0) = R(3) + 1;
                cr_cmp_u(ctx, 0, R(27), R(0));
                if (!CR_BIT(ctx, 0)) break;
                GM_LOOP();
                R(0) = R(27) ^ 0x80000000u;
                gm_set_u32(sp + 20, R(0));
                R(0) = (uint32_t)gm_s16(R(31) + 2096);
                gm_set_u32(sp + 16, R(30));
                { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
                gm_set_u16(sp + 10, R(0));
                FS(0, F(0) - F(31));
                FS(27, F(30) * F(0));
                FS(26, F(27) * F(29));
                { uint32_t ea_ = R(29) + 0; psq_l(ctx, base, 0, ea_, 1, 3); }
                FS(1, F(28) * F(0));
                BL(0x80A8E2C8u, hle_SinFIdx__Q24nw4r4mathFf);
                FU(2) = FU(26) & ~0x8000000000000000ull;
                LFS(0, R(31) + AC_POS_Y);
                NV_R(27, R(27) + 1);
                FS(0, F(0) + F(27));
                F(2) = frsp(F(2));
                FS(0, F(0) - F(26));
                FS(1, F(2) * F(1));
                FU(1) = FU(1) ^ 0x8000000000000000ull;
                FS(0, F(1) + F(0));
                STFS(R(28) + 2000, 0);
                NV_R(28, R(28) + 4);
            }
            R(11) = sp + 48;
            return;
        }
        R(4) = gm_u32(R(3) + 2072);
        NV_R(27, 1);
        R(0) = R(4) + 1;
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 1)) {
            { uint32_t ea_ = R(5) + 88; FU(28) = ld64(base, ea_); }
            NV_R(29, sp + 8);
            LFS(29, R(5) + 84);
            NV_R(28, R(3) + 4);
            LFS(30, R(5) + 100);
            NV_R(30, 0x43300000u);
            LFS(31, R(5) + 104);
            for (;;) {                                  /* (entered at its test) */
                R(3) = gm_u32(R(31) + 2072);
                R(0) = R(3) + 1;
                cr_cmp_u(ctx, 0, R(27), R(0));
                if (!CR_BIT(ctx, 0)) break;
                GM_LOOP();
                R(0) = R(27) ^ 0x80000000u;
                gm_set_u32(sp + 20, R(0));
                R(0) = (uint32_t)gm_s16(R(31) + 2096);
                gm_set_u32(sp + 16, R(30));
                { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
                gm_set_u16(sp + 8, R(0));
                FS(0, F(0) - F(28));
                FS(27, F(29) * F(0));
                FS(26, F(27) * F(30));
                { uint32_t ea_ = R(29) + 0; psq_l(ctx, base, 0, ea_, 1, 3); }
                FS(1, F(31) * F(0));
                BL(0x80A8E36Cu, hle_SinFIdx__Q24nw4r4mathFf);
                FU(2) = FU(26) & ~0x8000000000000000ull;
                LFS(0, R(31) + AC_POS_Y);
                NV_R(27, R(27) + 1);
                FS(0, F(0) + F(27));
                F(2) = frsp(F(2));
                FS(0, F(0) - F(26));
                FS(1, F(2) * F(1));
                FS(0, F(1) + F(0));
                STFS(R(28) + 2000, 0);
                NV_R(28, R(28) + 4);
            }
        }
    }
    R(11) = sp + 48;
}

/* 0x80A8E3F0: dtor (vtable + 0x48) */
static void ppp_dtor(GM_CTX) {
    I2_FN(0x80A8E3F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80A8E41Cu, __dt__13dActorState_cFv_800671B0);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A8E42Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80A8E450: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, pukupukuparent_static_init_8e450: static initialiser of daEnPukuPukuParent_c: its state object Move 0x80B1A4F0 (vtable 0x80B03EE8, functions from 0x80B03EA0, name 0x80B03EC4) registered for destruction with 0x80A8C560) */
static void ppp_staticInit(GM_CTX) {
    I2_FN(0x80A8E450u);
    gptr sp = gm_frame_sp;
    R(7) = PPP_PROFILE;
    R(3) = PPP_PTMF;
    R(6) = PPP_PTMF + 12;
    R(5) = PPP_PTMF + 24;
    R(4) = PPP_STR_MOVE;
    NV_R(29, 0x80B20000u);
    NV_R(30, gm_u32(PPP_PTMF));
    R(10) = gm_u32(PPP_PTMF + 12);
    R(12) = gm_u32(PPP_PTMF + 4);
    R(11) = gm_u32(PPP_PTMF + 8);
    R(3) = PPP_BSS_A4F0;
    R(9) = gm_u32(PPP_PTMF + 16);
    R(8) = gm_u32(PPP_PTMF + 20);
    R(7) = gm_u32(PPP_PTMF + 24);
    R(6) = gm_u32(PPP_PTMF + 28);
    R(0) = gm_u32(PPP_PTMF + 32);
    gm_set_u32(sp + 8, R(30));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A8E4D4u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B00000u);
    R(3) = PPP_BSS_A4F0;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, PPP_DATA_3EE8);
    R(12) = gm_u32(sp + 36);
    R(4) = 0x80A90000u;
    R(11) = gm_u32(sp + 40);
    R(5) = 0x80B20000u;
    R(10) = gm_u32(sp + 20);
    R(4) = D_80A8E560;
    R(9) = gm_u32(sp + 24);
    R(5) = PPP_BSS_A4E0;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(PPP_BSS_A4F0, R(30));
    gm_set_u32(PPP_BSS_A4FC, R(31));
    gm_set_u32(PPP_BSS_A500, R(12));
    gm_set_u32(PPP_BSS_A504, R(11));
    gm_set_u32(PPP_BSS_A508, R(10));
    gm_set_u32(PPP_BSS_A50C, R(9));
    gm_set_u32(PPP_BSS_A510, R(8));
    gm_set_u32(PPP_BSS_A514, R(7));
    gm_set_u32(PPP_BSS_A518, R(6));
    gm_set_u32(PPP_BSS_A51C, R(0));
    BL(0x80A8E540u, __register_global_object_809A2E40);
}

/* ================================================================== daEnRailPolyChild_c (rpc, linked 0x80A8E6E0-0x80A8FCCF) */

/* 0x80A8E6E0: the profile's build (EN_RAIL_POLY_CHILD): new daEnRailPolyChild_c, its constructor inlined */
static void rpc_build(GM_CTX) {
    I2_FN(0x80A8E6E0u);
    R(3) = 1840;
    BL(0x80A8E6F4u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A8E700u, hle_fn_3_EB940);
    }
}

/* 0x80A8E710: (by use) calls __ct, __ct__Q23m3d5mdl_cFv */
static void rpc_fE710(GM_CTX) {
    I2_FN(0x80A8E710u);
    gptr sp = gm_frame_sp;
    NV_R(22, R(3));
    BL(0x80A8E72Cu, hle___ct__5dEn_cFv);
    R(6) = 0x80B00000u;
    R(3) = 0x80B00000u;
    NV_R(24, R(22) + 1320);
    NV_R(25, 0x80B00000u);
    NV_R(26, 0x80B00000u);
    NV_R(27, 0x80B00000u);
    NV_R(28, 0x80B00000u);
    R(6) = RPC_VTABLE;
    R(3) = RPC_VTABLE2;
    NV_R(25, RPC_DATA_4280);
    NV_R(26, RPC_DATA_9B28);
    NV_R(27, RPC_DATA_42B0);
    NV_R(28, RPC_DATA_42C8);
    NV_R(29, 0);
    gm_set_u32(R(22) + 1316, R(3));
    NV_R(30, 0x80370000u);
    R(5) = R(24) + 8;
    R(4) = R(24) + 4;
    gm_set_u32(R(22) + FB_VTABLE, R(6));
    R(3) = R(24) + 24;
    R(6) = D_80377A04;
    gm_set_u32(R(22) + 1320, R(25));
    gm_set_u32(R(22) + 1324, R(26));
    gm_set_u32(R(22) + 1328, R(27));
    gm_set_u32(R(22) + 1332, R(28));
    gm_set_u32(R(22) + 1336, R(22));
    gm_set_u32(R(22) + 1340, R(29));
    BL(0x80A8E79Cu, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    NV_R(31, 0x80B00000u);
    NV_R(23, R(22) + 1380);
    NV_R(31, RPC_VTABLE3);
    gm_set_u32(R(22) + 1380, R(25));
    R(5) = R(23) + 8;
    R(4) = R(23) + 4;
    gm_set_u32(R(24) + 0, R(31));
    R(3) = R(23) + 24;
    R(6) = D_80377A04;
    gm_set_u32(R(22) + 1384, R(26));
    gm_set_u32(R(22) + 1388, R(27));
    gm_set_u32(R(22) + 1392, R(28));
    gm_set_u32(R(22) + 1396, R(22));
    gm_set_u32(R(22) + 1400, R(29));
    BL(0x80A8E7D8u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(4) = 0x80B00000u;
    R(0) = R(24);
    R(4) = RPC_VTABLE1;
    gm_set_u32(R(23) + 0, R(31));
    R(3) = R(22) + 1444;
    gm_set_u32(R(22) + 1440, R(0));
    gm_set_u32(R(22) + 1316, R(4));
    BL(0x80A8E7F8u, __ct__16dHeapAllocator_cFv_80069020);
    gm_set_u32(R(22) + 1472, R(29));
    R(3) = R(22) + 1476;
    BL(0x80A8E804u, hle___ct__Q23m3d5mdl_cFv);
    R(3) = R(22) + 1540;
    BL(0x80A8E80Cu, hle___ct__9dBg_ctr_cFv);
    R(3) = R(22);
    R(11) = sp + 48;
}

/* 0x80A8E830: (by use) calls __dl */
static void rpc_fE830(GM_CTX) {
    I2_FN(0x80A8E830u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 1)) {
            BL(0x80A8E858u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80A8E870: (by use) calls __dl */
static void rpc_fE870(GM_CTX) {
    I2_FN(0x80A8E870u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 1)) {
            BL(0x80A8E898u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80A8E8B0: (by use) calls __dt, __dl */
static void rpc_fE8B0(GM_CTX) {
    I2_FN(0x80A8E8B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A8E8E4u, hle___dt__15dStateMgrBase_cFv);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A8E8F4u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80A8E910: vf8 (vtable RPC_VTABLE3 + 0x8) */
static void rpc_c3_vf8(GM_CTX) {
    I2_FN(0x80A8E910u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80A8E948u, hle___dt__15dStateMgrBase_cFv);
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A8E958u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80A8E980: vf8 (vtable RPC_VTABLE2 + 0x8) */
static void rpc_c2_vf8(GM_CTX) {
    I2_FN(0x80A8E980u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(0) = a_ + 0x40u; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                CR0(ctx, R(3));
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0;
                    BL(0x80A8E9C0u, hle___dt__15dStateMgrBase_cFv);
                }
            }
        }
        { uint32_t a_ = R(30); R(0) = a_ + 0x4u; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                CR0(ctx, R(3));
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0;
                    BL(0x80A8E9DCu, hle___dt__15dStateMgrBase_cFv);
                }
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A8E9ECu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80A8EA10: vf8 (vtable RPC_VTABLE1 + 0x8) */
static void rpc_c1_vf8(GM_CTX) {
    I2_FN(0x80A8EA10u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(3); R(0) = a_ + 0x40u; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                if (!CR_BIT(ctx, 2)) {
                    { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                    CR0(ctx, R(3));
                    if (!CR_BIT(ctx, 2)) {
                        R(4) = 0;
                        BL(0x80A8EA54u, hle___dt__15dStateMgrBase_cFv);
                    }
                }
            }
            { uint32_t a_ = R(30); R(0) = a_ + 0x4u; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                if (!CR_BIT(ctx, 2)) {
                    { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                    CR0(ctx, R(3));
                    if (!CR_BIT(ctx, 2)) {
                        R(4) = 0;
                        BL(0x80A8EA70u, hle___dt__15dStateMgrBase_cFv);
                    }
                }
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A8EA80u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80A8EAA0: dtor (vtable + 0x48) */
static void rpc_dtor(GM_CTX) {
    I2_FN(0x80A8EAA0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1540;
        BL(0x80A8EAD4u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(29) + 1476;
        R(4) = -1;
        BL(0x80A8EAE0u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1444;
        R(4) = -1;
        BL(0x80A8EAECu, __dt__16dHeapAllocator_cFv_80069060);
        { uint32_t a_ = R(29); R(31) = a_ + 0x524u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                { uint32_t a_ = R(31); R(0) = a_ + 0x40u; ctx->xer_ca = R(0) < a_; }
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    if (!CR_BIT(ctx, 2)) {
                        { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                        CR0(ctx, R(3));
                        if (!CR_BIT(ctx, 2)) {
                            R(4) = 0;
                            BL(0x80A8EB14u, hle___dt__15dStateMgrBase_cFv);
                        }
                    }
                }
                { uint32_t a_ = R(31); R(0) = a_ + 0x4u; ctx->xer_ca = R(0) < a_; }
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    if (!CR_BIT(ctx, 2)) {
                        { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                        CR0(ctx, R(3));
                        if (!CR_BIT(ctx, 2)) {
                            R(4) = 0;
                            BL(0x80A8EB30u, hle___dt__15dStateMgrBase_cFv);
                        }
                    }
                }
            }
        }
        R(3) = R(29);
        R(4) = 0;
        BL(0x80A8EB3Cu, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80A8EB4Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80A8EB70: create (vtable + 0x8) */
static void rpc_create(GM_CTX) {
    I2_FN(0x80A8EB70u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0x10000u;
    R(0) = 0x43300000u;
    R(7) = 32;
    NV_R(31, RPC_RO_3EA0);
    NV_R(30, R(3));
    R(3) = R(3) + 1444;
    R(5) = gm_u32(D_80377C48);
    R(4) = R(6) - 32768;
    gm_set_u32(sp + 80, R(0));
    R(6) = 0;
    gm_set_u32(sp + 88, R(0));
    BL(0x80A8EBC0u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = 0x80B00000u;
    R(3) = gm_u32(D_8042A038);
    NV_R(29, 0x80B00000u);
    R(5) = RPC_DATA_3F2C;
    R(4) = RPC_DATA_3F40;
    R(3) = R(3) + 4;
    BL(0x80A8EBE0u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1472, R(3));
    R(3) = R(30) + 1472;
    R(4) = RPC_DATA_3F40;
    BL(0x80A8EBF0u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1476;
    R(4) = sp + 8;
    R(5) = R(30) + 1444;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A8EC10u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30);
    R(4) = R(30) + 1476;
    BL(0x80A8EC1Cu, hle_fn_3_EC3F0);
    R(3) = R(30) + 1444;
    BL(0x80A8EC24u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(4) = gm_u32(R(30) + 4);
    R(10) = 0x80A90000u;
    LFS(2, RPC_RO_3EB8);
    R(9) = 0x80A90000u;
    R(0) = rotl32(R(4), 16) & 0xFu;
    gm_set_u32(sp + 84, R(0));
    R(0) = rotl32(R(4), 12) & 0xFu;
    LFS(6, RPC_RO_3EA4);
    gm_set_u32(sp + 92, R(0));
    R(7) = 0x80A90000u;
    { uint32_t ea_ = sp + 80; FU(0) = ld64(base, ea_); }
    R(3) = rotl32(R(4), 24) & 0xFu;
    R(0) = rotl32(R(4), 20) & 0xFu;
    { uint32_t ea_ = sp + 88; FU(3) = ld64(base, ea_); }
    gm_set_u32(sp + 84, R(3));
    R(10) = D_80A8F090;
    { uint32_t ea_ = RPC_RO_3EC8; FU(5) = ld64(base, ea_); }
    R(9) = D_80A8F0E0;
    { uint32_t ea_ = sp + 80; FU(1) = ld64(base, ea_); }
    R(7) = D_80A8F130;
    gm_set_u32(sp + 92, R(0));
    FS(9, F(0) - F(5));
    FS(4, F(1) - F(5));
    LFS(1, RPC_RO_3EAC);
    { uint32_t ea_ = sp + 88; FU(0) = ld64(base, ea_); }
    FS(7, F(3) - F(5));
    LFS(8, R(30) + AC_POS_X);
    FS(0, F(0) - F(5));
    FS(4, F(1) + F(4));
    LFS(3, RPC_RO_3EA8);
    FS(8, F(8) + F(9));
    STFS(R(30) + AC_POS_Z, 6);
    FS(1, F(1) + F(0));
    FS(5, F(3) * F(4));
    LFS(0, R(30) + AC_POS_Y);
    R(4) = R(30);
    FS(4, F(3) * F(1));
    LFS(1, RPC_RO_3EB0);
    FS(7, F(0) - F(7));
    LFS(0, RPC_RO_3EB4);
    R(3) = R(30) + 1540;
    FS(10, F(1) * F(4));
    FS(9, F(0) * F(5));
    LFS(3, sp + 44);
    STFS(R(30) + AC_POS_X, 8);
    R(5) = sp + 48;
    LFS(1, RPC_RO_3EBC);
    STFS(R(30) + AC_POS_Y, 7);
    LFS(0, RPC_RO_3EC0);
    R(8) = sp + 24;
    STFS(R(30) + 1780, 8);
    R(6) = 3;
    STFS(R(30) + 1784, 7);
    STFS(R(30) + 1788, 6);
    STFS(R(30) + 184, 8);
    STFS(R(30) + 188, 7);
    STFS(R(30) + 192, 6);
    STFS(R(30) + AC_SCALE_X, 5);
    STFS(R(30) + AC_SCALE_Y, 4);
    STFS(R(30) + AC_SCALE_Z, 3);
    STFS(R(30) + 208, 9);
    STFS(R(30) + 212, 10);
    STFS(R(30) + 216, 2);
    STFS(R(30) + 1792, 2);
    STFS(R(30) + 1796, 2);
    STFS(R(30) + 1800, 2);
    STFS(sp + 48, 2);
    STFS(sp + 52, 2);
    STFS(sp + 56, 1);
    STFS(sp + 60, 0);
    gm_set_u32(sp + 64, R(10));
    gm_set_u32(sp + 68, R(9));
    gm_set_u32(sp + 72, R(7));
    STFS(sp + 24, 5);
    STFS(sp + 28, 4);
    STFS(sp + 32, 3);
    STFS(sp + 36, 5);
    R(7) = gm_u8(R(30) + 911);
    STFS(sp + 40, 4);
    BL(0x80A8ED64u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(3) = R(30) + 1540;
    BL(0x80A8ED6Cu, hle_entry__9dBg_ctr_cFv);
    R(0) = gm_u32(R(30) + 4);
    LFS(1, RPC_RO_3EB8);
    R(0) = rotl32(R(0), 8) & 0xFu;
    LFS(0, RPC_RO_3EC4);
    LFS(3, R(30) + 212);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    LFS(2, R(30) + 208);
    STFS(R(30) + AC_SPEED_X, 1);
    STFS(R(30) + AC_SPEED_Y, 1);
    STFS(R(30) + AC_SPEED_Z, 1);
    STFS(R(30) + 276, 1);
    STFS(R(30) + 800, 2);
    STFS(R(30) + 804, 3);
    STFS(R(30) + 792, 0);
    STFS(R(30) + 796, 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u8(R(30) + 1824, R(0));
    } else {
        R(0) = 0;
        gm_set_u8(R(30) + 1824, R(0));
    }
    LFS(0, RPC_RO_3EB8);
    R(0) = 0;
    STFS(R(30) + 1804, 0);
    R(4) = 0x80B20000u;
    R(3) = R(30);
    gm_set_u8(R(30) + 1826, R(0));
    R(4) = RPC_BSS_A530;
    gm_set_u8(R(30) + 1830, R(0));
    STFS(R(30) + 1808, 0);
    gm_set_u8(R(30) + 1827, R(0));
    gm_set_u8(R(30) + 1831, R(0));
    STFS(R(30) + 1812, 0);
    gm_set_u8(R(30) + 1828, R(0));
    gm_set_u8(R(30) + 1832, R(0));
    STFS(R(30) + 1816, 0);
    gm_set_u8(R(30) + 1829, R(0));
    gm_set_u8(R(30) + 1833, R(0));
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A8EE14u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(30) + AC_POS_Z);
    R(3) = 1;
    LFS(0, R(30) + 192);
    LFS(2, R(30) + AC_POS_Y);
    FS(3, F(1) - F(0));
    LFS(0, R(30) + 188);
    LFS(1, R(30) + AC_POS_X);
    FS(2, F(2) - F(0));
    LFS(0, R(30) + 184);
    STFS(R(30) + 1776, 3);
    FS(0, F(1) - F(0));
    STFS(R(30) + 1772, 2);
    STFS(R(30) + 1768, 0);
    STFS(sp + 20, 3);
    STFS(sp + 16, 2);
    STFS(sp + 12, 0);
}

/* 0x80A8EE70: changeState (vtable + 0xD4) */
static void rpc_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 1316; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A8EE80: vf18 (vtable RPC_VTABLE1 + 0x18) */
static void rpc_c1_vf18(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A8EEA0: execute (vtable + 0x20) */
static void rpc_execute(GM_CTX) {
    I2_FN(0x80A8EEA0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1316);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 1316;
    { ctx->lr = 0x80A8EED4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(30) + AC_POS_Z);
    R(3) = R(30);
    LFS(0, R(30) + 192);
    LFS(2, R(30) + AC_POS_Y);
    FS(3, F(1) - F(0));
    LFS(0, R(30) + 188);
    LFS(1, R(30) + AC_POS_X);
    FS(2, F(2) - F(0));
    LFS(0, R(30) + 184);
    STFS(sp + 16, 3);
    FS(0, F(1) - F(0));
    STFS(sp + 12, 2);
    STFS(sp + 8, 0);
    STFS(R(30) + 1768, 0);
    STFS(R(30) + 1772, 2);
    STFS(R(30) + 1776, 3);
    BL(0x80A8EF18u, hle_fn_3_EC520);
    R(3) = R(30) + 1540;
    BL(0x80A8EF20u, hle_calc__9dBg_ctr_cFv);
    R(0) = gm_u8(R(30) + 1825);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        NV_R(31, 0);
        LFS(31, RPC_RO_3EB8);
        for (;;) {
            LFS(0, R(30) + 1804);
            cr_fcmp(ctx, 0, F(31), F(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                BL(0x80A8EF4Cu, hle_getPlayer__9daPyMng_cFi);
                LFS(1, R(30) + 1804);
                BL(0x80A8EF54u, hle_modifyPlayerPropertiesWithRollingObject);
            }
            NV_R(31, R(31) + 1);
            NV_R(30, R(30) + 4);
            cr_cmp_s(ctx, 0, (int32_t)R(31), 4);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
    }
    R(3) = 1;
}

/* 0x80A8EF90: vf10 (vtable RPC_VTABLE1 + 0x10) */
static void rpc_c1_vf10(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A8EFB0: draw (vtable + 0x2C) */
static void rpc_draw(GM_CTX) {
    I2_FN(0x80A8EFB0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_Z);
    LFS(0, R(3) + 216);
    LFS(4, R(3) + AC_POS_Y);
    FS(3, F(1) + F(0));
    LFS(2, R(3) + 212);
    LFS(1, R(3) + AC_POS_X);
    LFS(0, R(3) + 208);
    FS(2, F(4) + F(2));
    R(3) = R(3) + 124;
    FS(1, F(1) + F(0));
    BL(0x80A8EFF0u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(R(31) + AC_ANGLE_Z);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A8F004u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1476;
    R(4) = R(31) + 124;
    BL(0x80A8F010u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1476;
    R(4) = R(31) + 220;
    BL(0x80A8F01Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1476;
    R(4) = 0;
    BL(0x80A8F028u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1476);
    R(3) = R(31) + 1476;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A8F03Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A8F060: doDelete (vtable + 0x14) */
static void rpc_doDelete(GM_CTX) {
    I2_FN(0x80A8F060u);
    R(3) = R(3) + 1540;
    BL(0x80A8F074u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x80A8F090: (by use) calls HurtMarioBecauseOfBeingSquashed */
static void rpc_fF090(GM_CTX) {
    R(0) = gm_u8(R(4) + 908);
    R(6) = R(3);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 2)) return;
    R(5) = 0x80AD0000u;
    LFS(1, R(3) + 1772);
    LFS(0, RPC_RO_3EB8);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(3) = R(4);
        R(4) = R(6);
        R(5) = 1;
        hle_HurtMarioBecauseOfBeingSquashed(ctx, base); return;
    }
    R(3) = R(4);
    R(4) = R(6);
    R(5) = 9;
    hle_HurtMarioBecauseOfBeingSquashed(ctx, base); return;
}

/* 0x80A8F0D4: (by use) no calls */
static void rpc_fF0D4(GM_CTX) {
}

/* 0x80A8F0E0: (by use) calls HurtMarioBecauseOfBeingSquashed */
static void rpc_fF0E0(GM_CTX) {
    R(0) = gm_u8(R(4) + 908);
    R(6) = R(3);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 2)) return;
    R(5) = 0x80AD0000u;
    LFS(1, R(3) + 1772);
    LFS(0, RPC_RO_3EB8);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = R(4);
        R(4) = R(6);
        R(5) = 2;
        hle_HurtMarioBecauseOfBeingSquashed(ctx, base); return;
    }
    R(3) = R(4);
    R(4) = R(6);
    R(5) = 10;
    hle_HurtMarioBecauseOfBeingSquashed(ctx, base); return;
}

/* 0x80A8F124: (by use) no calls */
static void rpc_fF124(GM_CTX) {
}

/* 0x80A8F130: (by use) calls HurtMarioBecauseOfBeingSquashed */
static void rpc_fF130(GM_CTX) {
    R(0) = gm_u8(R(4) + 908);
    R(6) = R(3);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 2)) return;
    LFS(1, R(4) + AC_POS_X);
    LFS(0, R(3) + AC_POS_X);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(5) = 0x80AD0000u;
        LFS(1, R(3) + 1768);
        LFS(0, RPC_RO_3EB8);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(3) = R(4);
            R(4) = R(6);
            R(5) = 5;
            hle_HurtMarioBecauseOfBeingSquashed(ctx, base); return;
        }
        R(3) = R(4);
        R(4) = R(6);
        R(5) = 11;
        hle_HurtMarioBecauseOfBeingSquashed(ctx, base); return;
    }
    if (!CR_BIT(ctx, 1)) return;
    R(5) = 0x80AD0000u;
    LFS(1, R(3) + 1768);
    LFS(0, RPC_RO_3EB8);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(3) = R(4);
        R(4) = R(6);
        R(5) = 6;
        hle_HurtMarioBecauseOfBeingSquashed(ctx, base); return;
    }
    R(3) = R(4);
    R(4) = R(6);
    R(5) = 12;
    hle_HurtMarioBecauseOfBeingSquashed(ctx, base); return;
}

/* 0x80A8F1BC: (by use) no calls */
static void rpc_fF1BC(GM_CTX) {
}

/* 0x80A8F1C0: (by use) calls fn_80168400, __ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl, GetResMatMisc__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb, SetLightSetIdx__Q34nw4r3g3d10ResMatMiscFi, fn_8023D170, GetResMat__Q34nw4r3g3d6ResMdlCFUl ..; 1 virtual / pointer call */
static void rpc_fF1C0(GM_CTX) {
    I2_FN(0x80A8F1C0u);
    gptr sp = gm_frame_sp;
    NV_R(25, R(4));
    R(3) = R(25);
    BL(0x80A8F1E0u, hle_fn_80168400);
    NV_R(30, 0x80300000u);
    gm_set_u32(sp + 28, R(3));
    NV_R(30, D_802F8FF0);
    NV_R(29, sp + 16);
    NV_R(26, 0);
    NV_R(31, 255);
    for (;;) {                                  /* (entered at its test) */
        R(3) = sp + 28;
        BL(0x80A8F2C4u, hle_GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv);
        cr_cmp_u(ctx, 0, R(26), R(3));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        NV_R(28, gm_u32(R(25) + 4));
        NV_R(27, 0);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
        if (!CR_BIT(ctx, 2)) {
            gm_set_u32(sp + 8, R(30));
            R(3) = R(28);
            R(4) = sp + 8;
            R(12) = gm_u32(R(28) + 0);
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A8F228u; ppc_call_indirect(ctx, base, ctx->ctr); }
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                NV_R(27, 1);
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
        R(3) = sp + 32;
        if (!CR_BIT(ctx, 2)) {
            R(4) = R(28);
        } else {
            R(4) = 0;
        }
        R(5) = R(26);
        BL(0x80A8F254u, hle___ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl);
        R(3) = sp + 32;
        R(4) = 0;
        BL(0x80A8F260u, hle_GetResMatMisc__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb);
        gm_set_u32(sp + 24, R(3));
        R(3) = sp + 24;
        R(4) = -1;
        BL(0x80A8F270u, hle_SetLightSetIdx__Q34nw4r3g3d10ResMatMiscFi);
        R(3) = sp + 24;
        R(4) = -1;
        BL(0x80A8F27Cu, fn_8023D170);
        R(4) = R(26);
        R(3) = sp + 28;
        BL(0x80A8F288u, hle_GetResMat__Q34nw4r3g3d6ResMdlCFUl);
        gm_set_u8(sp + 12, R(31));
        R(6) = R(3) + 1008;
        R(5) = R(29);
        R(3) = sp + 20;
        gm_set_u8(sp + 13, R(31));
        R(4) = 0;
        gm_set_u8(sp + 14, R(31));
        gm_set_u8(sp + 15, R(31));
        R(0) = gm_u32(sp + 12);
        gm_set_u32(sp + 20, R(6));
        gm_set_u32(sp + 16, R(0));
        BL(0x80A8F2B8u, fn_8023DC10);
        NV_R(26, R(26) + 1);
    }
    R(11) = sp + 128;
}

/* 0x80A8F2F0: (by use) 1 virtual / pointer call */
static void rpc_fF2F0(GM_CTX) {
    I2_FN(0x80A8F2F0u);
    int skip_80A8F394 = 0;
    R(5) = 0;
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 1824);
    gm_set_u8(R(3) + 1825, R(5));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80AD0000u;
        gm_set_u8(R(3) + 1826, R(5));
        LFS(0, RPC_RO_3EB8);
        NV_R(31, 1);
        STFS(R(3) + 1804, 0);
        NV_R(30, gm_u32(R(3) + 1552));
        gm_set_u8(R(3) + 1827, R(5));
        STFS(R(3) + 1808, 0);
        gm_set_u8(R(3) + 1828, R(5));
        STFS(R(3) + 1812, 0);
        gm_set_u8(R(3) + 1829, R(5));
        STFS(R(3) + 1816, 0);
        for (;;) {                                  /* (entered at its test) */
            cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
            if (CR_BIT(ctx, 2)) break;
            GM_LOOP();
            R(3) = gm_u32(R(30) + 4);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(3) + 908);
                cr_cmp_u(ctx, 0, R(0), 0x1u);
                if (!CR_BIT(ctx, 2)) {
                    cr_cmp_u(ctx, 0, R(0), 0x2u);
                    if (!CR_BIT(ctx, 2)) skip_80A8F394 = 1;
                }
                if (!skip_80A8F394) {
                    R(12) = gm_u32(R(3) + FB_VTABLE);
                    R(12) = gm_u32(R(12) + 108);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A8F384u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = gm_u8(R(3) + 0);
                    R(0) = (uint32_t)(int8_t)R(0);
                    R(3) = R(29) + R(0);
                    gm_set_u8(R(3) + 1826, R(31));
                }
            }
            skip_80A8F394 = 0;
            NV_R(30, gm_u32(R(30) + 108));
        }
        R(3) = gm_u8(R(29) + 1830);
        R(0) = 1;
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u8(R(29) + 1826);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                LFS(0, R(29) + 1768);
                STFS(R(29) + 1804, 0);
                gm_set_u8(R(29) + 1825, R(0));
            }
        }
        R(3) = gm_u8(R(29) + 1831);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u8(R(29) + 1827);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                LFS(0, R(29) + 1768);
                STFS(R(29) + 1808, 0);
                gm_set_u8(R(29) + 1825, R(0));
            }
        }
        R(3) = gm_u8(R(29) + 1832);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u8(R(29) + 1828);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                LFS(0, R(29) + 1768);
                STFS(R(29) + 1812, 0);
                gm_set_u8(R(29) + 1825, R(0));
            }
        }
        R(3) = gm_u8(R(29) + 1833);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u8(R(29) + 1829);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                LFS(0, R(29) + 1768);
                STFS(R(29) + 1816, 0);
                gm_set_u8(R(29) + 1825, R(0));
            }
        }
        R(5) = gm_u8(R(29) + 1826);
        R(4) = gm_u8(R(29) + 1827);
        R(3) = gm_u8(R(29) + 1828);
        R(0) = gm_u8(R(29) + 1829);
        gm_set_u8(R(29) + 1830, R(5));
        gm_set_u8(R(29) + 1831, R(4));
        gm_set_u8(R(29) + 1832, R(3));
        gm_set_u8(R(29) + 1833, R(0));
    }
}

/* 0x80A8F470: initializeState_WaitCtParent (daEnRailPolyChild_c::StateID_WaitCtParent) */
static void rpc_initializeState_WaitCtParent(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 1820, R(0));
}

/* 0x80A8F480: finalizeState_WaitCtParent (daEnRailPolyChild_c::StateID_WaitCtParent) */
static void rpc_finalizeState_WaitCtParent(GM_CTX) {
}

/* 0x80A8F490: executeState_WaitCtParent (daEnRailPolyChild_c::StateID_WaitCtParent) */
static void rpc_executeState_WaitCtParent(GM_CTX) {
    I2_FN(0x80A8F490u);
    R(4) = 0;
    NV_R(31, 0x80B20000u);
    NV_R(29, R(3));
    for (;;) {
        R(3) = 489;
        BL(0x80A8F4BCu, hle_search__7fBase_cF6ActorsP7fBase_c);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = gm_u32(R(29) + 4);
            R(0) = gm_u32(R(3) + 4);
            R(4) = rotl32(R(4), 28) & 0xFu;
            R(0) = rotl32(R(0), 28) & 0xFu;
            cr_cmp_u(ctx, 0, R(4), R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(3) + 0);
                R(3) = R(29);
                gm_set_u32(R(29) + 1820, R(0));
                R(4) = RPC_BSS_A570;
                R(12) = gm_u32(R(29) + FB_VTABLE);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A8F500u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        R(4) = R(30);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
    }
}

/* 0x80A8F530: initializeState_Move (daEnRailPolyChild_c::StateID_Move) */
static void rpc_initializeState_Move(GM_CTX) {
    I2_FN(0x80A8F530u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1820);
    BL(0x80A8F54Cu, hle_search__7fBase_cFUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(3, R(31) + 1788);
        LFS(0, R(3) + 1012);
        LFS(2, R(31) + 1784);
        FS(3, F(3) - F(0));
        LFS(1, R(3) + 1008);
        LFS(0, R(3) + 1004);
        FS(2, F(2) - F(1));
        LFS(1, R(31) + 1780);
        STFS(sp + 16, 3);
        FS(0, F(1) - F(0));
        STFS(sp + 12, 2);
        STFS(sp + 8, 0);
        STFS(R(31) + 1792, 0);
        STFS(R(31) + 1796, 2);
        STFS(R(31) + 1800, 3);
    }
}

/* 0x80A8F5B0: finalizeState_Move (daEnRailPolyChild_c::StateID_Move) */
static void rpc_finalizeState_Move(GM_CTX) {
}

/* 0x80A8F5C0: executeState_Move (daEnRailPolyChild_c::StateID_Move) */
static void rpc_executeState_Move(GM_CTX) {
    I2_FN(0x80A8F5C0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1820);
    BL(0x80A8F5E0u, hle_search__7fBase_cFUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x80A8F5F4u, hle_Delete__7fBase_cFv);
    }
    LFS(3, R(31) + AC_POS_Z);
    R(3) = 0x80AD0000u;
    LFS(2, R(30) + 1800);
    LFS(1, R(31) + AC_POS_Y);
    FS(3, F(3) + F(2));
    LFS(0, R(30) + 1796);
    LFS(2, R(31) + AC_POS_X);
    FS(4, F(1) + F(0));
    LFS(1, R(30) + 1792);
    LFS(0, RPC_RO_3EA4);
    FS(1, F(2) + F(1));
    STFS(R(30) + AC_POS_Y, 4);
    STFS(R(30) + AC_POS_X, 1);
    STFS(R(30) + AC_POS_Z, 0);
    STFS(sp + 12, 4);
    STFS(sp + 8, 1);
    STFS(sp + 16, 3);
}

/* 0x80A8F650: vfC (vtable RPC_VTABLE1 + 0xC) */
static void rpc_c1_vfC(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A8F670: vf14 (vtable RPC_VTABLE1 + 0x14) */
static void rpc_c1_vf14(GM_CTX) {
    I2_FN(0x80A8F670u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 56);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A8F694u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 52);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A8F6B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(3) = gm_u32(R(31) + 124);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A8F6C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A8F6E0: vf38 (vtable RPC_VTABLE1 + 0x38) */
static void rpc_c1_vf38(GM_CTX) {
    R(4) = gm_u32(R(3) + 124);
    R(0) = R(3) + 64;
    R(0) = R(0) - R(4);
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80A8F700: vf34 (vtable RPC_VTABLE1 + 0x34) */
static void rpc_c1_vf34(GM_CTX) {
    I2_FN(0x80A8F700u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 56);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A8F724u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(31) + 124);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A8F740u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = R(31) + 4;
        gm_set_u32(R(31) + 124, R(0));
    }
}

/* 0x80A8F760: vf28 (vtable RPC_VTABLE1 + 0x28) */
static void rpc_c1_vf28(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A8F780: vf2C (vtable RPC_VTABLE1 + 0x2C) */
static void rpc_c1_vf2C(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A8F7A0: (by use) 1 virtual / pointer call */
static void rpc_fF7A0(GM_CTX) {
    I2_FN(0x80A8F7A0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A8F7D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x80A8F800: (by use) no calls */
static void rpc_fF800(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x80A8F810: (by use) 1 virtual / pointer call */
static void rpc_fF810(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A8F830: (by use) 1 virtual / pointer call */
static void rpc_fF830(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A8F850: (by use) 1 virtual / pointer call */
static void rpc_fF850(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A8F870: vf1C (vtable RPC_VTABLE1 + 0x1C) */
static void rpc_c1_vf1C(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A8F890: vf30 (vtable RPC_VTABLE1 + 0x30) */
static void rpc_c1_vf30(GM_CTX) {
    R(0) = R(3) + 64;
    gm_set_u32(R(3) + 124, R(0));
    R(3) = R(0);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A8F8B0: vf20 (vtable RPC_VTABLE1 + 0x20) */
static void rpc_c1_vf20(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A8F8D0: vf24 (vtable RPC_VTABLE1 + 0x24) */
static void rpc_c1_vf24(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A8F8F0: vf3C (vtable RPC_VTABLE1 + 0x3C) */
static void rpc_c1_vf3C(GM_CTX) {
    { uint32_t ea_ = R(3) + 4; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A8F900: vfC (vtable RPC_VTABLE3 + 0xC) */
static void rpc_c3_vfC(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A8F910: vf10 (vtable RPC_VTABLE3 + 0x10) */
static void rpc_c3_vf10(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A8F920: vf14 (vtable RPC_VTABLE3 + 0x14) */
static void rpc_c3_vf14(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A8F930: vf18 (vtable RPC_VTABLE3 + 0x18) */
static void rpc_c3_vf18(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A8F940: vf1C (vtable RPC_VTABLE3 + 0x1C) */
static void rpc_c3_vf1C(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A8F950: vf20 (vtable RPC_VTABLE3 + 0x20) */
static void rpc_c3_vf20(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A8F960: vf24 (vtable RPC_VTABLE3 + 0x24) */
static void rpc_c3_vf24(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A8F970: vf28 (vtable RPC_VTABLE3 + 0x28) */
static void rpc_c3_vf28(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A8F980: vf2C (vtable RPC_VTABLE3 + 0x2C) */
static void rpc_c3_vf2C(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A8FA20: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, railpolychild_static_init_8fa20: static initialiser of daEnRailPolyChild_c: its state objects WaitCtParent 0x80B1A530 and Move 0x80B1A570 (vtable 0x80B043F8, functions from 0x80B04360), named (0x80B043A8, 0x80B043D4) and registered for destruction) */
static void rpc_staticInit(GM_CTX) {
    I2_FN(0x80A8FA20u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B00000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, RPC_PROFILE);
    R(3) = RPC_PTMF;
    NV_R(27, gm_u32(RPC_PTMF));
    R(6) = RPC_PTMF + 12;
    R(5) = RPC_PTMF + 24;
    R(12) = gm_u32(RPC_PTMF + 4);
    NV_R(28, RPC_BSS_A520);
    R(11) = gm_u32(RPC_PTMF + 8);
    R(4) = RPC_STR_WAITCTPARENT;
    R(10) = gm_u32(RPC_PTMF + 12);
    R(3) = RPC_BSS_A530;
    R(9) = gm_u32(RPC_PTMF + 16);
    R(8) = gm_u32(RPC_PTMF + 20);
    R(7) = gm_u32(RPC_PTMF + 24);
    R(6) = gm_u32(RPC_PTMF + 28);
    R(0) = gm_u32(RPC_PTMF + 32);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A8FAA4u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B00000u);
    R(3) = RPC_BSS_A530;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, RPC_DATA_43F8);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x80A90000u);
    R(11) = gm_u32(sp + 76);
    R(4) = D_80A8FBE0;
    R(10) = gm_u32(sp + 56);
    R(5) = RPC_BSS_A520;
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(RPC_BSS_A530, R(30));
    gm_set_u32(RPC_BSS_A53C, R(27));
    gm_set_u32(RPC_BSS_A540, R(12));
    gm_set_u32(RPC_BSS_A544, R(11));
    gm_set_u32(RPC_BSS_A548, R(10));
    gm_set_u32(RPC_BSS_A54C, R(9));
    gm_set_u32(RPC_BSS_A550, R(8));
    gm_set_u32(RPC_BSS_A554, R(7));
    gm_set_u32(RPC_BSS_A558, R(6));
    gm_set_u32(RPC_BSS_A55C, R(0));
    BL(0x80A8FB0Cu, __register_global_object_809A2E40);
    R(3) = RPC_PTMF + 36;
    R(6) = RPC_PTMF + 48;
    R(5) = RPC_PTMF + 60;
    NV_R(27, gm_u32(RPC_PTMF + 36));
    R(12) = gm_u32(RPC_PTMF + 40);
    R(4) = RPC_STR_MOVE;
    R(11) = gm_u32(RPC_PTMF + 44);
    R(3) = RPC_BSS_A570;
    R(10) = gm_u32(RPC_PTMF + 48);
    R(9) = gm_u32(RPC_PTMF + 52);
    R(8) = gm_u32(RPC_PTMF + 56);
    R(7) = gm_u32(RPC_PTMF + 60);
    R(6) = gm_u32(RPC_PTMF + 64);
    R(0) = gm_u32(RPC_PTMF + 68);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A8FB6Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = RPC_BSS_A570;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = D_80A8FBE0;
    R(10) = gm_u32(sp + 20);
    R(5) = RPC_BSS_A560;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(RPC_BSS_A570, R(30));
    gm_set_u32(RPC_BSS_A57C, R(29));
    gm_set_u32(RPC_BSS_A580, R(12));
    gm_set_u32(RPC_BSS_A584, R(11));
    gm_set_u32(RPC_BSS_A588, R(10));
    gm_set_u32(RPC_BSS_A58C, R(9));
    gm_set_u32(RPC_BSS_A590, R(8));
    gm_set_u32(RPC_BSS_A594, R(7));
    gm_set_u32(RPC_BSS_A598, R(6));
    gm_set_u32(RPC_BSS_A59C, R(0));
    BL(0x80A8FBC8u, __register_global_object_809A2E40);
    R(11) = sp + 112;
}

/* ================================================================== daEnRailPolyIce_c (rpi, linked 0x80A8FCD0-0x80A9086F) */

/* 0x80A8FCD0: the profile's build (EN_RAIL_POLY_ICE): new daEnRailPolyIce_c, its constructor inlined */
static void rpi_build(GM_CTX) {
    I2_FN(0x80A8FCD0u);
    gptr sp = gm_frame_sp;
    R(3) = 1840;
    BL(0x80A8FCECu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(24, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A8FCFCu, hle___ct__5dEn_cFv);
        R(4) = 0x80B00000u;
        R(3) = R(24) + 1316;
        R(4) = RPI_DATA_4AFC;
        gm_set_u32(R(24) + FB_VTABLE, R(4));
        BL(0x80A8FD10u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(25, 0);
        gm_set_u32(R(24) + 1344, R(25));
        R(3) = R(24) + 1348;
        BL(0x80A8FD20u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(24) + 1412;
        BL(0x80A8FD28u, hle___ct__9dBg_ctr_cFv);
        R(3) = 0x80B00000u;
        NV_R(23, R(24) + 1688);
        R(3) = RPI_VTABLE2;
        gm_set_u32(R(24) + 1684, R(3));
        NV_R(26, 0x80B00000u);
        NV_R(27, 0x80B00000u);
        NV_R(26, RPI_DATA_4798);
        gm_set_u32(R(24) + 1688, R(26));
        NV_R(27, RPI_DATA_9B28);
        NV_R(28, 0x80B00000u);
        gm_set_u32(R(24) + 1692, R(27));
        NV_R(28, RPI_DATA_47C8);
        NV_R(29, 0x80B00000u);
        NV_R(30, 0x80370000u);
        gm_set_u32(R(24) + 1696, R(28));
        NV_R(29, RPI_DATA_47E0);
        R(4) = R(23) + 4;
        R(5) = R(23) + 8;
        gm_set_u32(R(24) + 1700, R(29));
        R(3) = R(23) + 24;
        R(6) = D_80377A04;
        gm_set_u32(R(24) + 1704, R(24));
        gm_set_u32(R(24) + 1708, R(25));
        BL(0x80A8FD88u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
        NV_R(31, 0x80B00000u);
        NV_R(22, R(24) + 1748);
        NV_R(31, RPI_VTABLE3);
        gm_set_u32(R(23) + 0, R(31));
        R(4) = R(22) + 4;
        R(5) = R(22) + 8;
        gm_set_u32(R(24) + 1748, R(26));
        R(3) = R(22) + 24;
        R(6) = D_80377A04;
        gm_set_u32(R(24) + 1752, R(27));
        gm_set_u32(R(24) + 1756, R(28));
        gm_set_u32(R(24) + 1760, R(29));
        gm_set_u32(R(24) + 1764, R(24));
        gm_set_u32(R(24) + 1768, R(25));
        BL(0x80A8FDC4u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
        gm_set_u32(R(22) + 0, R(31));
        R(0) = R(23);
        R(4) = 0x80B00000u;
        R(3) = 0x80B00000u;
        gm_set_u32(R(24) + 1808, R(0));
        R(4) = RPI_VTABLE1;
        R(3) = RPI_VTABLE;
        gm_set_u32(R(24) + 1684, R(4));
        gm_set_u32(R(24) + FB_VTABLE, R(3));
    }
    R(3) = R(24);
    R(11) = sp + 48;
}

/* 0x80A8FE10: (by use) calls __dl */
static void rpi_fFE10(GM_CTX) {
    I2_FN(0x80A8FE10u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 1)) {
            BL(0x80A8FE38u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80A8FE50: (by use) calls __dl */
static void rpi_fFE50(GM_CTX) {
    I2_FN(0x80A8FE50u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 1)) {
            BL(0x80A8FE78u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80A8FE90: (by use) calls __dt, __dl */
static void rpi_fFE90(GM_CTX) {
    I2_FN(0x80A8FE90u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A8FEC4u, hle___dt__15dStateMgrBase_cFv);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A8FED4u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80A8FEF0: vf8 (vtable RPI_VTABLE3 + 0x8) */
static void rpi_c3_vf8(GM_CTX) {
    I2_FN(0x80A8FEF0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80A8FF28u, hle___dt__15dStateMgrBase_cFv);
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A8FF38u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80A8FF60: vf8 (vtable RPI_VTABLE2 + 0x8) */
static void rpi_c2_vf8(GM_CTX) {
    I2_FN(0x80A8FF60u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(0) = a_ + 0x40u; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                CR0(ctx, R(3));
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0;
                    BL(0x80A8FFA0u, hle___dt__15dStateMgrBase_cFv);
                }
            }
        }
        { uint32_t a_ = R(30); R(0) = a_ + 0x4u; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                CR0(ctx, R(3));
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0;
                    BL(0x80A8FFBCu, hle___dt__15dStateMgrBase_cFv);
                }
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A8FFCCu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80A8FFF0: vf8 (vtable RPI_VTABLE1 + 0x8) */
static void rpi_c1_vf8(GM_CTX) {
    I2_FN(0x80A8FFF0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(3); R(0) = a_ + 0x40u; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                if (!CR_BIT(ctx, 2)) {
                    { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                    CR0(ctx, R(3));
                    if (!CR_BIT(ctx, 2)) {
                        R(4) = 0;
                        BL(0x80A90034u, hle___dt__15dStateMgrBase_cFv);
                    }
                }
            }
            { uint32_t a_ = R(30); R(0) = a_ + 0x4u; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                if (!CR_BIT(ctx, 2)) {
                    { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                    CR0(ctx, R(3));
                    if (!CR_BIT(ctx, 2)) {
                        R(4) = 0;
                        BL(0x80A90050u, hle___dt__15dStateMgrBase_cFv);
                    }
                }
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A90060u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80A90080: (by use) calls __dt, __dt__Q23m3d5mdl_cFv, _Z17FreeFromGameHeap1Pv */
static void rpi_f0080(GM_CTX) {
    I2_FN(0x80A90080u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(31) = a_ + 0x694u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                { uint32_t a_ = R(31); R(0) = a_ + 0x40u; ctx->xer_ca = R(0) < a_; }
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    if (!CR_BIT(ctx, 2)) {
                        { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                        CR0(ctx, R(3));
                        if (!CR_BIT(ctx, 2)) {
                            R(4) = 0;
                            BL(0x80A900D0u, hle___dt__15dStateMgrBase_cFv);
                        }
                    }
                }
                { uint32_t a_ = R(31); R(0) = a_ + 0x4u; ctx->xer_ca = R(0) < a_; }
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    if (!CR_BIT(ctx, 2)) {
                        { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                        CR0(ctx, R(3));
                        if (!CR_BIT(ctx, 2)) {
                            R(4) = 0;
                            BL(0x80A900ECu, hle___dt__15dStateMgrBase_cFv);
                        }
                    }
                }
            }
        }
        R(3) = R(29) + 1412;
        R(4) = -1;
        BL(0x80A900F8u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(29) + 1348;
        R(4) = -1;
        BL(0x80A90104u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1316;
        R(4) = -1;
        BL(0x80A90110u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x80A9011Cu, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80A9012Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80A90150: vf280 (vtable + 0x280) (past dEn_c's slots: the class's own) */
static void rpi_vf280(GM_CTX) {
    I2_FN(0x80A90150u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, RPI_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80A9018Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = RPI_DATA_443C;
    R(3) = gm_u32(D_8042A038);
    R(4) = RPI_DATA_444C;
    R(3) = R(3) + 4;
    BL(0x80A901A4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(4) = RPI_DATA_4450;
    BL(0x80A901B4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1348;
    R(4) = sp + 8;
    R(5) = R(30) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A901D4u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1348;
    BL(0x80A901DCu, hle_sub_80064BD0);
    R(3) = R(30) + 1316;
    BL(0x80A901E4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A90200: vf284 (vtable + 0x284) (past dEn_c's slots: the class's own) */
static void rpi_vf284(GM_CTX) {
    I2_FN(0x80A90200u);
    gptr sp = gm_frame_sp;
    NV_R(31, RPI_RO_3ED0);
    NV_R(30, R(3));
    BL(0x80A90224u, hle_fn_3_EE940);
    R(0) = gm_u32(R(30) + 4);
    R(4) = 0x43300000u;
    LFS(5, RPI_RO_3ED0);
    R(5) = R(0) & 0xFu;
    R(3) = rotl32(R(0), 28) & 0xFu;
    R(0) = R(3) + 1;
    LFS(0, sp + 16);
    R(5) = R(5) + 1;
    gm_set_u32(sp + 24, R(4));
    R(3) = R(5) ^ 0x80000000u;
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(3));
    { uint32_t ea_ = RPI_RO_3EE0; FU(7) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
    gm_set_u32(sp + 36, R(0));
    FS(8, F(1) - F(7));
    LFS(4, RPI_RO_3ED4);
    gm_set_u32(sp + 32, R(4));
    LFS(1, RPI_RO_3EDC);
    FS(4, F(4) * F(8));
    { uint32_t ea_ = sp + 32; FU(6) = ld64(base, ea_); }
    FS(2, F(1) * F(8));
    STFS(R(30) + 1820, 5);
    FS(5, F(6) - F(7));
    LFS(3, RPI_RO_3ED8);
    STFS(R(30) + 1812, 4);
    FS(1, F(1) * F(5));
    FS(3, F(3) * F(5));
    STFS(R(30) + 1824, 2);
    STFS(R(30) + 1816, 3);
    STFS(R(30) + 1828, 1);
    STFS(R(30) + 1832, 0);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
}

/* 0x80A902D0: draw (vtable + 0x2C) */
static void rpi_draw(GM_CTX) {
    I2_FN(0x80A902D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(3, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + AC_POS_X);
    R(3) = R(3) + 124;
    BL(0x80A902F8u, PSMTXTrans_801C0BD0);
    LFS(3, R(31) + 1820);
    R(3) = sp + 8;
    LFS(2, R(31) + 1816);
    LFS(1, R(31) + 1812);
    BL(0x80A9030Cu, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 124;
    R(4) = sp + 8;
    R(5) = R(3);
    BL(0x80A9031Cu, PSMTXConcat_801C0540);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80A90328u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 1824;
    BL(0x80A90334u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80A90340u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A90354u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A90370: changeState (vtable + 0xD4) */
static void rpi_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 1684; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A90380: vf18 (vtable RPI_VTABLE1 + 0x18) */
static void rpi_c1_vf18(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A903A0: vf288 (vtable + 0x288) (past dEn_c's slots: the class's own) */
static void rpi_vf288(GM_CTX) {
    R(0) = gm_u32(R(3) + 1620);
    R(0) = R(0) | 0x4u;
    gm_set_u32(R(3) + 1620, R(0));
}

/* 0x80A903B0: vfC (vtable RPI_VTABLE1 + 0xC) */
static void rpi_c1_vfC(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A903D0: vf10 (vtable RPI_VTABLE1 + 0x10) */
static void rpi_c1_vf10(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A903F0: vf14 (vtable RPI_VTABLE1 + 0x14) */
static void rpi_c1_vf14(GM_CTX) {
    I2_FN(0x80A903F0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 56);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A90414u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 52);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A90430u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(3) = gm_u32(R(31) + 124);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A90448u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A90460: vf38 (vtable RPI_VTABLE1 + 0x38) */
static void rpi_c1_vf38(GM_CTX) {
    R(4) = gm_u32(R(3) + 124);
    R(0) = R(3) + 64;
    R(0) = R(0) - R(4);
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80A90480: vf34 (vtable RPI_VTABLE1 + 0x34) */
static void rpi_c1_vf34(GM_CTX) {
    I2_FN(0x80A90480u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 56);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A904A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(31) + 124);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A904C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = R(31) + 4;
        gm_set_u32(R(31) + 124, R(0));
    }
}

/* 0x80A904E0: vf28 (vtable RPI_VTABLE1 + 0x28) */
static void rpi_c1_vf28(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A90500: vf2C (vtable RPI_VTABLE1 + 0x2C) */
static void rpi_c1_vf2C(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A90520: (by use) 1 virtual / pointer call */
static void rpi_f0520(GM_CTX) {
    I2_FN(0x80A90520u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A90550u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x80A90580: (by use) no calls */
static void rpi_f0580(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x80A90590: (by use) 1 virtual / pointer call */
static void rpi_f0590(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A905B0: (by use) 1 virtual / pointer call */
static void rpi_f05B0(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A905D0: (by use) 1 virtual / pointer call */
static void rpi_f05D0(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A905F0: vf1C (vtable RPI_VTABLE1 + 0x1C) */
static void rpi_c1_vf1C(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A90610: vf30 (vtable RPI_VTABLE1 + 0x30) */
static void rpi_c1_vf30(GM_CTX) {
    R(0) = R(3) + 64;
    gm_set_u32(R(3) + 124, R(0));
    R(3) = R(0);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A90630: vf20 (vtable RPI_VTABLE1 + 0x20) */
static void rpi_c1_vf20(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A90650: vf24 (vtable RPI_VTABLE1 + 0x24) */
static void rpi_c1_vf24(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A90670: vf3C (vtable RPI_VTABLE1 + 0x3C) */
static void rpi_c1_vf3C(GM_CTX) {
    { uint32_t ea_ = R(3) + 4; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A90680: vfC (vtable RPI_VTABLE3 + 0xC) */
static void rpi_c3_vfC(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A90690: vf10 (vtable RPI_VTABLE3 + 0x10) */
static void rpi_c3_vf10(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A906A0: vf14 (vtable RPI_VTABLE3 + 0x14) */
static void rpi_c3_vf14(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A906B0: vf18 (vtable RPI_VTABLE3 + 0x18) */
static void rpi_c3_vf18(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A906C0: vf1C (vtable RPI_VTABLE3 + 0x1C) */
static void rpi_c3_vf1C(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A906D0: vf20 (vtable RPI_VTABLE3 + 0x20) */
static void rpi_c3_vf20(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A906E0: vf24 (vtable RPI_VTABLE3 + 0x24) */
static void rpi_c3_vf24(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A906F0: vf28 (vtable RPI_VTABLE3 + 0x28) */
static void rpi_c3_vf28(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A90700: vf2C (vtable RPI_VTABLE3 + 0x2C) */
static void rpi_c3_vf2C(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A907A0: dtor (vtable + 0x48) */
static void rpi_dtor(GM_CTX) {
    I2_FN(0x80A907A0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(3); R(31) = a_ + 0x694u; ctx->xer_ca = R(31) < a_; }
            CR0(ctx, R(31));
            if (!CR_BIT(ctx, 2)) {
                if (!CR_BIT(ctx, 2)) {
                    { uint32_t a_ = R(31); R(0) = a_ + 0x40u; ctx->xer_ca = R(0) < a_; }
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        if (!CR_BIT(ctx, 2)) {
                            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                            CR0(ctx, R(3));
                            if (!CR_BIT(ctx, 2)) {
                                R(4) = 0;
                                BL(0x80A907F4u, hle___dt__15dStateMgrBase_cFv);
                            }
                        }
                    }
                    { uint32_t a_ = R(31); R(0) = a_ + 0x4u; ctx->xer_ca = R(0) < a_; }
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        if (!CR_BIT(ctx, 2)) {
                            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                            CR0(ctx, R(3));
                            if (!CR_BIT(ctx, 2)) {
                                R(4) = 0;
                                BL(0x80A90810u, hle___dt__15dStateMgrBase_cFv);
                            }
                        }
                    }
                }
            }
            R(3) = R(29) + 1412;
            R(4) = -1;
            BL(0x80A9081Cu, hle___dt__9dBg_ctr_cFv);
            R(3) = R(29) + 1348;
            R(4) = -1;
            BL(0x80A90828u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(29) + 1316;
            R(4) = -1;
            BL(0x80A90834u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(29);
            R(4) = 0;
            BL(0x80A90840u, hle___dt__5dEn_cFv);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80A90850u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* ================================================================== daEnRailPolyParent_c (rpp, linked 0x80A90870-0x80A9152F) */

/* 0x80A90870: the profile's build (EN_RAIL_POLY_PARENT): new daEnRailPolyParent_c, its constructor inlined */
static void rpp_build(GM_CTX) {
    I2_FN(0x80A90870u);
    R(3) = 1032;
    BL(0x80A90888u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A90898u, __ct__13dActorState_cFv_80066FC0);
        R(3) = RPP_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(3));
    }
    R(3) = R(31);
}

/* 0x80A908C0: create (vtable + 0x8) */
static void rpp_create(GM_CTX) {
    I2_FN(0x80A908C0u);
    R(5) = 0x80AD0000u;
    R(4) = 0x80B20000u;
    R(5) = RPP_RO_3EE8;
    LFS(1, RPP_RO_3EF4);
    R(0) = 0;
    LFS(2, RPP_RO_3EF0);
    R(4) = RPP_BSS_A5F0;
    LFS(5, R(3) + AC_POS_X);
    LFS(4, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    LFS(0, RPP_RO_3EF8);
    LFS(7, R(3) + 212);
    LFS(6, R(3) + 208);
    STFS(R(3) + 1004, 5);
    STFS(R(3) + 1008, 4);
    STFS(R(3) + 1012, 3);
    STFS(R(3) + 184, 5);
    STFS(R(3) + 188, 4);
    STFS(R(3) + 192, 3);
    STFS(R(3) + AC_SCALE_X, 2);
    STFS(R(3) + AC_SCALE_Y, 2);
    STFS(R(3) + AC_SCALE_Z, 2);
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + AC_SPEED_Y, 1);
    STFS(R(3) + AC_SPEED_Z, 1);
    STFS(R(3) + 276, 1);
    STFS(R(3) + 800, 6);
    STFS(R(3) + 804, 7);
    STFS(R(3) + 792, 0);
    STFS(R(3) + 796, 0);
    gm_set_u32(R(3) + 992, R(0));
    gm_set_u32(R(3) + 988, R(0));
    { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A9095Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A90970: execute (vtable + 0x20) */
static void rpp_execute(GM_CTX) {
    I2_FN(0x80A90970u);
    { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A9098Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A909A0: draw (vtable + 0x2C) */
static void rpp_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x80A909B0: doDelete (vtable + 0x14) */
static void rpp_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80A909C0: initializeState_RailMove (daEnRailPolyParent_c::StateID_RailMove) */
static void rpp_initializeState_RailMove(GM_CTX) {
    R(0) = gm_u32(R(3) + 988);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) return;
    R(4) = 0x80AD0000u;
    R(0) = 0;
    LFS(1, RPP_RO_3EF4);
    R(4) = 0x80AD0000u;
    LFS(0, RPP_RO_3EFC);
    R(5) = gm_u32(R(3) + 4);
    gm_set_u16(R(3) + 1000, R(0));
    R(4) = rotl32(R(5), 8) & 0xFFu;
    R(5) = 1;
    gm_set_u32(R(3) + 976, R(5));
    gm_set_u32(R(3) + 980, R(4));
    gm_set_u16(R(3) + 998, R(0));
    gm_set_u16(R(3) + 996, R(0));
    STFS(R(3) + 1020, 1);
    STFS(R(3) + 1024, 1);
    STFS(R(3) + 1016, 0);
}

/* 0x80A90A10: finalizeState_RailMove (daEnRailPolyParent_c::StateID_RailMove) */
static void rpp_finalizeState_RailMove(GM_CTX) {
}

/* 0x80A90A20: executeState_RailMove (daEnRailPolyParent_c::StateID_RailMove) */
static void rpp_executeState_RailMove(GM_CTX) {
    I2_FN(0x80A90A20u);
    gptr sp = gm_frame_sp;
    int skip_80A90B90 = 0;
    int skip_80A90DB4 = 0;
    int skip_80A90E04 = 0;
    R(0) = gm_u32(R(3) + 4);
    NV_R(29, 0x80B20000u);
    NV_R(30, 0x80AD0000u);
    NV_R(27, R(3));
    NV_R(29, RPP_BSS_A5A0);
    R(3) = rotl32(R(0), 12) & 0xFu;
    NV_R(30, RPP_RO_3EE8);
    BL(0x80A90A5Cu, hle_GetRail);
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    R(4) = gm_u32(D_8042A1C8);
    NV_R(31, R(3));
    R(5) = gm_u32(D_80429E98);
    R(0) = gm_u8(R(4) + 4622);
    R(0) = (uint32_t)((int32_t)R(0) * 944);
    R(5) = R(5) + R(0);
    R(0) = gm_u32(R(5) + 44);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(5) = 0;
    }
    R(4) = gm_u16(R(3) + 2);
    R(3) = 0x43300000u;
    R(6) = gm_u32(R(5) + 60);
    R(0) = gm_u32(R(27) + 980);
    R(5) = rotl32(R(4), 4) & 0xFFFFFFF0u;
    LFS(7, R(27) + AC_POS_X);
    R(4) = rotl32(R(0), 4) & 0xFFFFFFF0u;
    R(0) = R(6) + R(5);
    NV_R(28, R(4) + R(0));
    R(4) = (uint32_t)gm_s16(R(4) + R(0));
    R(0) = (uint32_t)gm_s16(R(28) + 2);
    R(4) = R(4) ^ 0x80000000u;
    gm_set_u32(sp + 84, R(4));
    R(0) = (uint32_t)-(int32_t)R(0);
    { uint32_t ea_ = RPP_RO_3F10; FU(4) = ld64(base, ea_); }
    gm_set_u32(sp + 80, R(3));
    R(0) = R(0) ^ 0x80000000u;
    LFS(6, R(27) + AC_POS_Y);
    { uint32_t ea_ = sp + 80; FU(1) = ld64(base, ea_); }
    gm_set_u32(sp + 92, R(0));
    FS(3, F(1) - F(4));
    LFS(5, R(27) + AC_POS_Z);
    gm_set_u32(sp + 88, R(3));
    LFS(0, sp + 76);
    FS(9, F(3) - F(7));
    { uint32_t ea_ = sp + 88; FU(2) = ld64(base, ea_); }
    FS(8, F(0) - F(5));
    LFS(1, RPP_RO_3F00);
    FS(2, F(2) - F(4));
    LFS(0, RPP_RO_3EF4);
    cr_fcmp(ctx, 0, F(9), F(1));
    STFS(sp + 56, 7);
    FS(4, F(2) - F(6));
    STFS(sp + 60, 6);
    STFS(sp + 64, 5);
    STFS(sp + 68, 3);
    STFS(sp + 72, 2);
    STFS(sp + 20, 9);
    STFS(sp + 24, 4);
    STFS(sp + 28, 8);
    STFS(sp + 32, 9);
    STFS(sp + 36, 4);
    STFS(sp + 40, 0);
    if (CR_BIT(ctx, 1)) {
        LFS(0, RPP_RO_3EFC);
        cr_fcmp(ctx, 0, F(9), F(0));
        if (CR_BIT(ctx, 0)) {
            cr_fcmp(ctx, 0, F(4), F(1));
            if (CR_BIT(ctx, 1)) {
                cr_fcmp(ctx, 0, F(4), F(0));
                if (CR_BIT(ctx, 0)) {
                    LFS(0, R(27) + 1016);
                    STFS(sp + 32, 0);
                    LFS(0, R(27) + 1020);
                    STFS(sp + 36, 0);
                    LFS(0, R(27) + 1024);
                    STFS(sp + 40, 0);
                    skip_80A90B90 = 1;
                }
            }
        }
    }
    if (!skip_80A90B90) {
        LFS(0, sp + 32);
        STFS(R(27) + 1016, 0);
        LFS(0, sp + 36);
        STFS(R(27) + 1020, 0);
        LFS(0, sp + 40);
        STFS(R(27) + 1024, 0);
    }
    R(3) = sp + 32;
    BL(0x80A90B98u, hle_fn_80170980);
    LFS(1, sp + 32);
    LFS(0, sp + 40);
    FS(1, F(1) * F(1));
    FS(0, F(0) * F(0));
    FS(1, F(1) + F(0));
    BL(0x80A90BB0u, sqrt__Q23EGG7Math_f_Ff_802BE470);
    FU(2) = FU(1);
    LFS(1, sp + 36);
    BL(0x80A90BBCu, hle_fn_801611C0);
    LFS(1, sp + 32);
    NV_R(25, R(3));
    LFS(2, sp + 40);
    BL(0x80A90BCCu, hle_fn_801611C0);
    R(0) = gm_u32(R(27) + 4);
    NV_R(26, R(3));
    R(0) = rotl32(R(0), 13) & 0x1u;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u16(R(27) + 996, R(25));
        gm_set_u16(R(27) + 998, R(3));
        gm_set_u16(R(27) + 1000, R(0));
    } else {
        R(3) = R(27) + 996;
        R(4) = (uint32_t)(int16_t)R(25);
        R(5) = 1;
        R(6) = 100;
        R(7) = 100;
        BL(0x80A90C0Cu, hle_fn_8015F200);
        R(3) = R(27) + 998;
        R(4) = (uint32_t)(int16_t)R(26);
        R(5) = 1;
        R(6) = 100;
        R(7) = 100;
        BL(0x80A90C24u, hle_fn_8015F200);
    }
    R(0) = (uint32_t)gm_s16(R(27) + 996);
    R(3) = sp + 16;
    gm_set_u16(sp + 16, R(0));
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, RPP_RO_3F04);
    FS(1, F(0) * F(1));
    BL(0x80A90C40u, hle_CosFIdx__Q24nw4r4mathFf);
    R(0) = (uint32_t)gm_s16(R(27) + 998);
    R(3) = sp + 14;
    gm_set_u16(sp + 14, R(0));
    FU(31) = FU(1);
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, RPP_RO_3F04);
    FS(1, F(0) * F(1));
    BL(0x80A90C60u, hle_SinFIdx__Q24nw4r4mathFf);
    R(0) = (uint32_t)gm_s16(R(27) + 996);
    FS(0, F(31) * F(1));
    gm_set_u16(sp + 12, R(0));
    R(3) = sp + 12;
    STFS(sp + 44, 0);
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, RPP_RO_3F04);
    FS(1, F(0) * F(1));
    BL(0x80A90C84u, hle_SinFIdx__Q24nw4r4mathFf);
    R(0) = (uint32_t)gm_s16(R(27) + 996);
    R(3) = sp + 10;
    gm_set_u16(sp + 10, R(0));
    STFS(sp + 48, 1);
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, RPP_RO_3F04);
    FS(1, F(0) * F(1));
    BL(0x80A90CA4u, hle_CosFIdx__Q24nw4r4mathFf);
    R(0) = (uint32_t)gm_s16(R(27) + 998);
    R(3) = sp + 8;
    gm_set_u16(sp + 8, R(0));
    FU(31) = FU(1);
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, RPP_RO_3F04);
    FS(1, F(0) * F(1));
    BL(0x80A90CC4u, hle_CosFIdx__Q24nw4r4mathFf);
    FS(0, F(31) * F(1));
    LFS(3, R(28) + 8);
    LFS(1, R(28) + 4);
    R(3) = R(27) + 232;
    STFS(sp + 52, 0);
    LFS(2, RPP_RO_3EF0);
    LFS(4, RPP_RO_3F08);
    BL(0x80A90CE4u, hle_fn_8015F140);
    LFS(2, sp + 44);
    LFS(1, R(27) + AC_SPEED_X);
    LFS(0, sp + 48);
    FS(4, F(2) * F(1));
    LFS(3, R(27) + AC_POS_X);
    FS(5, F(0) * F(1));
    LFS(2, RPP_RO_3F0C);
    LFS(1, sp + 68);
    FS(6, F(3) + F(4));
    FS(0, F(2) + F(1));
    LFS(4, R(27) + AC_POS_Y);
    LFS(3, RPP_RO_3EF4);
    FS(4, F(4) + F(5));
    STFS(R(27) + AC_POS_X, 6);
    cr_fcmp(ctx, 0, F(6), F(0));
    STFS(R(27) + AC_POS_Y, 4);
    STFS(R(27) + AC_POS_Z, 3);
    if (CR_BIT(ctx, 0)) {
        FS(0, F(1) - F(2));
        cr_fcmp(ctx, 0, F(6), F(0));
        if (CR_BIT(ctx, 1)) {
            STFS(R(27) + AC_POS_X, 1);
        }
    }
    LFS(2, RPP_RO_3F0C);
    LFS(1, sp + 72);
    LFS(3, R(27) + AC_POS_Y);
    FS(0, F(2) + F(1));
    cr_fcmp(ctx, 0, F(3), F(0));
    if (CR_BIT(ctx, 0)) {
        FS(0, F(1) - F(2));
        cr_fcmp(ctx, 0, F(3), F(0));
        if (CR_BIT(ctx, 1)) {
            STFS(R(27) + AC_POS_Y, 1);
        }
    }
    LFS(1, sp + 32);
    LFS(0, RPP_RO_3EF4);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(27) + AC_POS_X);
        LFS(0, sp + 68);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) skip_80A90DB4 = 1;
    }
    if (!skip_80A90DB4) {
        LFS(1, sp + 32);
        LFS(0, RPP_RO_3EF4);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            R(11) = sp + 128;
            return;
        }
        LFS(1, R(27) + AC_POS_X);
        LFS(0, sp + 68);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            R(11) = sp + 128;
            return;
        }
    }
    LFS(1, sp + 36);
    LFS(0, RPP_RO_3EF4);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(27) + AC_POS_Y);
        LFS(0, sp + 72);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) skip_80A90E04 = 1;
    }
    if (!skip_80A90E04) {
        LFS(1, sp + 36);
        LFS(0, RPP_RO_3EF4);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            R(11) = sp + 128;
            return;
        }
        LFS(1, R(27) + AC_POS_Y);
        LFS(0, sp + 72);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            R(11) = sp + 128;
            return;
        }
    }
    R(0) = gm_u32(R(27) + 992);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(28) + 12);
        gm_set_u16(R(27) + 984, R(0));
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(27) + 916);
            R(3) = R(27) + 916;
            R(4) = RPP_BSS_A5B0;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A90E38u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(0) = 1;
    gm_set_u32(R(27) + 992, R(0));
    R(4) = gm_u32(R(27) + 980);
    R(3) = gm_u32(R(27) + 976);
    R(0) = gm_u16(R(31) + 4);
    NV_R(25, R(4) + R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(25), (int32_t)R(0));
    if (!CR_BIT(ctx, 0)) {
        R(0) = gm_u32(R(27) + 4);
        R(3) = rotl32(R(0), 16) & 0x3u;
        CR0(ctx, R(3));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(27) + 916);
            R(3) = R(27) + 916;
            R(4) = RPP_BSS_A630;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A90E90u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
            if (CR_BIT(ctx, 2)) {
                NV_R(25, rotl32(R(0), 24) & 0xFu);
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
                if (CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(27) + 916);
                    R(3) = R(27) + 916;
                    R(4) = RPP_BSS_A670;
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A90EB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
    }
    gm_set_u32(R(27) + 980, R(25));
    R(11) = sp + 128;
}

/* 0x80A90EE0: initializeState_RailMoveWait (daEnRailPolyParent_c::StateID_RailMoveWait) */
static void rpp_initializeState_RailMoveWait(GM_CTX) {
}

/* 0x80A90EF0: finalizeState_RailMoveWait (daEnRailPolyParent_c::StateID_RailMoveWait) */
static void rpp_finalizeState_RailMoveWait(GM_CTX) {
}

/* 0x80A90F00: executeState_RailMoveWait (daEnRailPolyParent_c::StateID_RailMoveWait) */
static void rpp_executeState_RailMoveWait(GM_CTX) {
    R(4) = gm_u16(R(3) + 984);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u16(R(3) + 984, R(0));
    }
    R(0) = gm_u16(R(3) + 984);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) return;
    R(0) = 1;
    gm_set_u32(R(3) + 988, R(0));
    R(4) = 0x80B20000u;
    { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(4) = RPP_BSS_A5F0;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A90F40: (by use) no calls */
static void rpp_f0F40(GM_CTX) {
}

/* 0x80A90F50: initializeState_RailMoveEnd (daEnRailPolyParent_c::StateID_RailMoveEnd) */
static void rpp_initializeState_RailMoveEnd(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, RPP_RO_3EF4);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x80A90F70: finalizeState_RailMoveEnd (daEnRailPolyParent_c::StateID_RailMoveEnd) */
static void rpp_finalizeState_RailMoveEnd(GM_CTX) {
}

/* 0x80A90F80: executeState_RailMoveEnd (daEnRailPolyParent_c::StateID_RailMoveEnd) */
static void rpp_executeState_RailMoveEnd(GM_CTX) {
}

/* 0x80A90F90: initializeState_Drop (daEnRailPolyParent_c::StateID_Drop) */
static void rpp_initializeState_Drop(GM_CTX) {
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(1, RPP_RO_3EF4);
    LFS(0, RPP_RO_3F18);
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + AC_SPEED_Y, 1);
    STFS(R(3) + AC_SPEED_Z, 1);
    STFS(R(3) + 276, 0);
}

/* 0x80A90FC0: finalizeState_Drop (daEnRailPolyParent_c::StateID_Drop) */
static void rpp_finalizeState_Drop(GM_CTX) {
}

/* 0x80A90FD0: executeState_Drop (daEnRailPolyParent_c::StateID_Drop) */
static void rpp_executeState_Drop(GM_CTX) {
    LFS(2, R(3) + AC_SPEED_Y);
    LFS(1, R(3) + 276);
    LFS(0, R(3) + 248);
    FS(1, F(2) + F(1));
    STFS(R(3) + AC_SPEED_Y, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(3) + AC_SPEED_Y, 0);
    }
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_SPEED_Y);
    FS(0, F(1) + F(0));
    STFS(R(3) + AC_POS_Y, 0);
}

/* 0x80A91010: dtor (vtable + 0x48) */
static void rpp_dtor(GM_CTX) {
    I2_FN(0x80A91010u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80A9103Cu, __dt__13dActorState_cFv_800671B0);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A9104Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80A91070: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, railpolyparent_static_init_91070: static initialiser of daEnRailPolyParent_c: its state objects RailMoveWait 0x80B1A5B0, RailMove 0x80B1A5F0, RailMoveEnd 0x80B1A630, Drop 0x80B1A670 (vtable 0x80B04A9C, functions from 0x80B04968), each named (0x80B049F8..) and registered for destruction with 0x80A913B0) */
static void rpp_staticInit(GM_CTX) {
    I2_FN(0x80A91070u);
    gptr sp = gm_frame_sp;
    NV_R(28, 0x80B00000u);
    NV_R(29, 0x80B20000u);
    NV_R(28, RPP_PROFILE);
    R(3) = RPP_PTMF;
    NV_R(27, gm_u32(RPP_PTMF));
    R(6) = RPP_PTMF + 12;
    R(5) = RPP_PTMF + 24;
    R(12) = gm_u32(RPP_PTMF + 4);
    NV_R(29, RPP_BSS_A5A0);
    R(11) = gm_u32(RPP_PTMF + 8);
    R(4) = RPP_STR_RAILMOVEWAIT;
    R(10) = gm_u32(RPP_PTMF + 12);
    R(3) = RPP_BSS_A5B0;
    R(9) = gm_u32(RPP_PTMF + 16);
    R(8) = gm_u32(RPP_PTMF + 20);
    R(7) = gm_u32(RPP_PTMF + 24);
    R(6) = gm_u32(RPP_PTMF + 28);
    R(0) = gm_u32(RPP_PTMF + 32);
    gm_set_u32(sp + 116, R(27));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80A910F4u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B00000u);
    R(3) = RPP_BSS_A5B0;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, RPP_DATA_4A9C);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x80A90000u);
    R(11) = gm_u32(sp + 148);
    R(4) = D_80A913B0;
    R(10) = gm_u32(sp + 128);
    R(5) = RPP_BSS_A5A0;
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(RPP_BSS_A5B0, R(30));
    gm_set_u32(RPP_BSS_A5BC, R(27));
    gm_set_u32(RPP_BSS_A5C0, R(12));
    gm_set_u32(RPP_BSS_A5C4, R(11));
    gm_set_u32(RPP_BSS_A5C8, R(10));
    gm_set_u32(RPP_BSS_A5CC, R(9));
    gm_set_u32(RPP_BSS_A5D0, R(8));
    gm_set_u32(RPP_BSS_A5D4, R(7));
    gm_set_u32(RPP_BSS_A5D8, R(6));
    gm_set_u32(RPP_BSS_A5DC, R(0));
    BL(0x80A9115Cu, __register_global_object_809A2E40);
    R(3) = RPP_PTMF + 36;
    R(6) = RPP_PTMF + 48;
    R(5) = RPP_PTMF + 60;
    NV_R(27, gm_u32(RPP_PTMF + 36));
    R(12) = gm_u32(RPP_PTMF + 40);
    R(4) = RPP_STR_RAILMOVE;
    R(11) = gm_u32(RPP_PTMF + 44);
    R(3) = RPP_BSS_A5F0;
    R(10) = gm_u32(RPP_PTMF + 48);
    R(9) = gm_u32(RPP_PTMF + 52);
    R(8) = gm_u32(RPP_PTMF + 56);
    R(7) = gm_u32(RPP_PTMF + 60);
    R(6) = gm_u32(RPP_PTMF + 64);
    R(0) = gm_u32(RPP_PTMF + 68);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A911BCu, hle___ct__12dStateBase_cFPCc);
    R(3) = RPP_BSS_A5F0;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = D_80A913B0;
    R(11) = gm_u32(sp + 112);
    R(5) = RPP_BSS_A5E0;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(RPP_BSS_A5F0, R(30));
    gm_set_u32(RPP_BSS_A5FC, R(27));
    gm_set_u32(RPP_BSS_A600, R(12));
    gm_set_u32(RPP_BSS_A604, R(11));
    gm_set_u32(RPP_BSS_A608, R(10));
    gm_set_u32(RPP_BSS_A60C, R(9));
    gm_set_u32(RPP_BSS_A610, R(8));
    gm_set_u32(RPP_BSS_A614, R(7));
    gm_set_u32(RPP_BSS_A618, R(6));
    gm_set_u32(RPP_BSS_A61C, R(0));
    BL(0x80A91218u, __register_global_object_809A2E40);
    R(3) = RPP_PTMF + 72;
    R(6) = RPP_PTMF + 84;
    R(5) = RPP_PTMF + 96;
    NV_R(27, gm_u32(RPP_PTMF + 72));
    R(12) = gm_u32(RPP_PTMF + 76);
    R(4) = RPP_STR_RAILMOVEEND;
    R(11) = gm_u32(RPP_PTMF + 80);
    R(3) = RPP_BSS_A630;
    R(10) = gm_u32(RPP_PTMF + 84);
    R(9) = gm_u32(RPP_PTMF + 88);
    R(8) = gm_u32(RPP_PTMF + 92);
    R(7) = gm_u32(RPP_PTMF + 96);
    R(6) = gm_u32(RPP_PTMF + 100);
    R(0) = gm_u32(RPP_PTMF + 104);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A91278u, hle___ct__12dStateBase_cFPCc);
    R(3) = RPP_BSS_A630;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80A913B0;
    R(11) = gm_u32(sp + 76);
    R(5) = RPP_BSS_A620;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(RPP_BSS_A630, R(30));
    gm_set_u32(RPP_BSS_A63C, R(27));
    gm_set_u32(RPP_BSS_A640, R(12));
    gm_set_u32(RPP_BSS_A644, R(11));
    gm_set_u32(RPP_BSS_A648, R(10));
    gm_set_u32(RPP_BSS_A64C, R(9));
    gm_set_u32(RPP_BSS_A650, R(8));
    gm_set_u32(RPP_BSS_A654, R(7));
    gm_set_u32(RPP_BSS_A658, R(6));
    gm_set_u32(RPP_BSS_A65C, R(0));
    BL(0x80A912D4u, __register_global_object_809A2E40);
    R(3) = RPP_PTMF + 108;
    R(6) = RPP_PTMF + 120;
    R(5) = RPP_PTMF + 132;
    NV_R(27, gm_u32(RPP_PTMF + 108));
    R(12) = gm_u32(RPP_PTMF + 112);
    R(4) = RPP_STR_DROP;
    R(11) = gm_u32(RPP_PTMF + 116);
    R(3) = RPP_BSS_A670;
    R(10) = gm_u32(RPP_PTMF + 120);
    R(9) = gm_u32(RPP_PTMF + 124);
    R(8) = gm_u32(RPP_PTMF + 128);
    R(7) = gm_u32(RPP_PTMF + 132);
    R(6) = gm_u32(RPP_PTMF + 136);
    R(0) = gm_u32(RPP_PTMF + 140);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A91334u, hle___ct__12dStateBase_cFPCc);
    R(3) = RPP_BSS_A670;
    NV_R(28, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = D_80A913B0;
    R(10) = gm_u32(sp + 20);
    R(5) = RPP_BSS_A660;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(RPP_BSS_A670, R(30));
    gm_set_u32(RPP_BSS_A67C, R(28));
    gm_set_u32(RPP_BSS_A680, R(12));
    gm_set_u32(RPP_BSS_A684, R(11));
    gm_set_u32(RPP_BSS_A688, R(10));
    gm_set_u32(RPP_BSS_A68C, R(9));
    gm_set_u32(RPP_BSS_A690, R(8));
    gm_set_u32(RPP_BSS_A694, R(7));
    gm_set_u32(RPP_BSS_A698, R(6));
    gm_set_u32(RPP_BSS_A69C, R(0));
    BL(0x80A91390u, __register_global_object_809A2E40);
    R(11) = sp + 176;
}

/* ================================================================== daEnRailPoly_c (rpg, linked 0x80A91530-0x80A926DF) */

/* 0x80A91530: the profile's build (EN_RAIL_POLYGON): new daEnRailPoly_c, its constructor inlined */
static void rpg_build(GM_CTX) {
    I2_FN(0x80A91530u);
    gptr sp = gm_frame_sp;
    R(3) = 1816;
    BL(0x80A9154Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(24, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A9155Cu, hle___ct__5dEn_cFv);
        R(4) = 0x80B00000u;
        R(3) = R(24) + 1316;
        R(4) = RPG_DATA_4AFC;
        gm_set_u32(R(24) + FB_VTABLE, R(4));
        BL(0x80A91570u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(25, 0);
        gm_set_u32(R(24) + 1344, R(25));
        R(3) = R(24) + 1348;
        BL(0x80A91580u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(24) + 1412;
        BL(0x80A91588u, hle___ct__9dBg_ctr_cFv);
        R(3) = 0x80B00000u;
        NV_R(22, R(24) + 1688);
        R(3) = RPI_VTABLE2;
        gm_set_u32(R(24) + 1684, R(3));
        NV_R(26, 0x80B00000u);
        NV_R(27, 0x80B00000u);
        NV_R(26, RPG_DATA_4798);
        gm_set_u32(R(24) + 1688, R(26));
        NV_R(27, RPG_DATA_9B28);
        NV_R(28, 0x80B00000u);
        gm_set_u32(R(24) + 1692, R(27));
        NV_R(28, RPG_DATA_47C8);
        NV_R(29, 0x80B00000u);
        NV_R(30, 0x80370000u);
        gm_set_u32(R(24) + 1696, R(28));
        NV_R(29, RPG_DATA_47E0);
        R(4) = R(22) + 4;
        R(5) = R(22) + 8;
        gm_set_u32(R(24) + 1700, R(29));
        R(3) = R(22) + 24;
        R(6) = D_80377A04;
        gm_set_u32(R(24) + 1704, R(24));
        gm_set_u32(R(24) + 1708, R(25));
        BL(0x80A915E8u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
        NV_R(31, 0x80B00000u);
        NV_R(23, R(24) + 1748);
        NV_R(31, RPI_VTABLE3);
        gm_set_u32(R(22) + 0, R(31));
        R(4) = R(23) + 4;
        R(5) = R(23) + 8;
        gm_set_u32(R(24) + 1748, R(26));
        R(3) = R(23) + 24;
        R(6) = D_80377A04;
        gm_set_u32(R(24) + 1752, R(27));
        gm_set_u32(R(24) + 1756, R(28));
        gm_set_u32(R(24) + 1760, R(29));
        gm_set_u32(R(24) + 1764, R(24));
        gm_set_u32(R(24) + 1768, R(25));
        BL(0x80A91624u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
        gm_set_u32(R(23) + 0, R(31));
        R(0) = R(22);
        R(3) = 0x80B00000u;
        gm_set_u32(R(24) + 1808, R(0));
        R(3) = RPI_VTABLE1;
        gm_set_u32(R(24) + 1684, R(3));
    }
    R(3) = R(24);
    R(11) = sp + 48;
}

/* 0x80A91660: (by use) referenced from 0x80B04D7C (a callback); calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, adjustFrmHeap; 1 call to the row's own */
static void rpg_callback_1660(GM_CTX) {
    I2_FN(0x80A91660u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80A91694u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = 0x80B00000u;
    R(3) = gm_u32(D_8042A038);
    NV_R(31, 0x80B00000u);
    R(5) = RPG_DATA_4ADC;
    R(4) = RPG_DATA_4AF0;
    R(3) = R(3) + 4;
    BL(0x80A916B4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(4) = RPG_DATA_4AF0;
    BL(0x80A916C4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1348;
    R(4) = sp + 8;
    R(5) = R(30) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A916E4u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30);
    R(4) = R(30) + 1348;
    BL(0x80A916F0u, hle_fn_3_EEEB0);
    R(3) = R(30) + 1316;
    BL(0x80A916F8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A91710: (by use) referenced from 0x80B04D80 (a callback); no calls */
static void rpg_callback_1710(GM_CTX) {
    GM_FN(0x80A91710u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(6) = 0x43300000u;
    R(7) = 0x80AD0000u;
    R(5) = 0x80AD0000u;
    R(0) = gm_u32(R(3) + 4);
    LFS(0, sp + 16);
    R(4) = R(0) & 0xFu;
    gm_set_u32(sp + 28, R(4));
    R(0) = rotl32(R(0), 28) & 0xFu;
    { uint32_t ea_ = RPG_RO_3F30; FU(5) = ld64(base, ea_); }
    gm_set_u32(sp + 24, R(6));
    R(4) = 0x80AD0000u;
    LFS(4, RPG_RO_3F28);
    { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
    gm_set_u32(sp + 36, R(0));
    FS(3, F(1) - F(5));
    LFS(2, RPG_RO_3F24);
    gm_set_u32(sp + 32, R(6));
    { uint32_t ea_ = sp + 32; FU(1) = ld64(base, ea_); }
    FS(3, F(4) + F(3));
    STFS(R(3) + AC_SCALE_Z, 0);
    FS(0, F(1) - F(5));
    FS(1, F(2) * F(3));
    FS(0, F(4) + F(0));
    STFS(sp + 8, 1);
    STFS(R(3) + AC_SCALE_X, 1);
    FS(0, F(2) * F(0));
    STFS(sp + 12, 0);
    STFS(R(3) + AC_SCALE_Y, 0);
}

/* 0x80A91790: (by use) referenced from 0x80B04460 (a callback); calls setup, entry; 4 virtual / pointer calls */
static void rpg_callback_1790(GM_CTX) {
    I2_FN(0x80A91790u);
    gptr sp = gm_frame_sp;
    NV_R(31, RPG_RO_3F20);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 640);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A917C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(30) + 911);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        LFS(0, RPG_RO_3F38);
        STFS(R(30) + AC_POS_Z, 0);
    }
    LFS(2, R(30) + AC_POS_X);
    R(3) = R(30);
    LFS(1, R(30) + AC_POS_Y);
    LFS(0, R(30) + AC_POS_Z);
    STFS(R(30) + 184, 2);
    STFS(R(30) + 188, 1);
    STFS(R(30) + 192, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 644);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A91800u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, RPG_RO_3F3C);
    R(10) = 0x80A90000u;
    LFS(4, R(30) + AC_SCALE_Y);
    R(9) = 0x80A90000u;
    LFS(0, RPG_RO_3F40);
    R(7) = 0x80A90000u;
    LFS(3, R(30) + AC_SCALE_X);
    FS(1, F(1) * F(4));
    LFS(2, RPG_RO_3F38);
    R(10) = D_80A91AC0;
    FS(0, F(0) * F(3));
    STFS(R(30) + 212, 1);
    LFS(1, RPG_RO_3F44);
    STFS(R(30) + 208, 0);
    R(9) = D_80A91B10;
    LFS(0, RPG_RO_3F48);
    STFS(R(30) + 216, 2);
    R(7) = D_80A91B60;
    R(4) = R(30);
    R(3) = R(30) + 1412;
    STFS(sp + 20, 2);
    R(5) = sp + 20;
    R(8) = sp + 8;
    R(6) = 3;
    STFS(sp + 24, 2);
    STFS(sp + 28, 1);
    STFS(sp + 32, 0);
    gm_set_u32(sp + 36, R(10));
    gm_set_u32(sp + 40, R(9));
    gm_set_u32(sp + 44, R(7));
    STFS(sp + 8, 3);
    STFS(sp + 12, 4);
    LFS(0, R(30) + AC_SCALE_Z);
    STFS(sp + 16, 0);
    R(7) = gm_u8(R(30) + 911);
    BL(0x80A91890u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(6) = 0x80A90000u;
    R(5) = 0x80A90000u;
    R(4) = 0x80A90000u;
    R(3) = R(30);
    R(6) = D_80A91BF0;
    R(5) = D_80A91C10;
    R(4) = D_80A91C30;
    gm_set_u32(R(30) + 1488, R(6));
    gm_set_u32(R(30) + 1492, R(5));
    gm_set_u32(R(30) + 1496, R(4));
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 648);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A918C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 1412;
    BL(0x80A918D0u, hle_entry__9dBg_ctr_cFv);
    LFS(1, RPG_RO_3F38);
    R(4) = 0x80B20000u;
    LFS(0, RPG_RO_3F4C);
    R(3) = R(30);
    LFS(3, R(30) + 212);
    R(4) = RPG_BSS_A6B0;
    LFS(2, R(30) + 208);
    STFS(R(30) + AC_SPEED_X, 1);
    STFS(R(30) + AC_SPEED_Y, 1);
    STFS(R(30) + AC_SPEED_Z, 1);
    STFS(R(30) + 276, 1);
    STFS(R(30) + 800, 2);
    STFS(R(30) + 804, 3);
    STFS(R(30) + 792, 0);
    STFS(R(30) + 796, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A9191Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A91940: (by use) referenced from 0x80B04D84 (a callback); no calls */
static void rpg_callback_1940(GM_CTX) {
}

/* 0x80A91950: (by use) referenced from 0x80B04478 (a callback); calls calc; 1 virtual / pointer call */
static void rpg_callback_1950(GM_CTX) {
    I2_FN(0x80A91950u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1684);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 1684;
    { ctx->lr = 0x80A91978u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + AC_POS_Z);
    R(3) = R(31) + 1412;
    LFS(0, R(31) + 192);
    LFS(2, R(31) + AC_POS_Y);
    FS(3, F(1) - F(0));
    LFS(0, R(31) + 188);
    LFS(1, R(31) + AC_POS_X);
    FS(2, F(2) - F(0));
    LFS(0, R(31) + 184);
    STFS(sp + 16, 3);
    FS(0, F(1) - F(0));
    STFS(sp + 12, 2);
    STFS(sp + 8, 0);
    STFS(R(31) + 1660, 0);
    STFS(R(31) + 1664, 2);
    STFS(R(31) + 1668, 3);
    BL(0x80A919BCu, hle_calc__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x80A919E0: (by use) referenced from 0x80B04B28 (a callback); calls PSMTXTrans, applyRotationZ, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d, calcWorld__Q23m3d5mdl_cFb; 1 virtual / pointer call */
static void rpg_callback_19E0(GM_CTX) {
    I2_FN(0x80A919E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_Z);
    LFS(0, R(3) + 216);
    LFS(4, R(3) + AC_POS_Y);
    FS(3, F(1) + F(0));
    LFS(2, R(3) + 212);
    LFS(1, R(3) + AC_POS_X);
    LFS(0, R(3) + 208);
    FS(2, F(4) + F(2));
    R(3) = R(3) + 124;
    FS(1, F(1) + F(0));
    BL(0x80A91A20u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(R(31) + AC_ANGLE_Z);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A91A34u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80A91A40u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 220;
    BL(0x80A91A4Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80A91A58u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A91A6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A91A90: (by use) referenced from 0x80B0446C (a callback); calls release */
static void rpg_callback_1A90(GM_CTX) {
    I2_FN(0x80A91A90u);
    R(3) = R(3) + 1412;
    BL(0x80A91AA4u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x80A91AC0: (by use) calls HurtMarioBecauseOfBeingSquashed */
static void rpg_f1AC0(GM_CTX) {
    R(0) = gm_u8(R(4) + 908);
    R(6) = R(3);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 2)) return;
    R(5) = 0x80AD0000u;
    LFS(1, R(3) + 200);
    LFS(0, RPG_RO_3F38);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(3) = R(4);
        R(4) = R(6);
        R(5) = 1;
        hle_HurtMarioBecauseOfBeingSquashed(ctx, base); return;
    }
    R(3) = R(4);
    R(4) = R(6);
    R(5) = 9;
    hle_HurtMarioBecauseOfBeingSquashed(ctx, base); return;
}

/* 0x80A91B04: (by use) no calls */
static void rpg_f1B04(GM_CTX) {
}

/* 0x80A91B10: (by use) calls HurtMarioBecauseOfBeingSquashed */
static void rpg_f1B10(GM_CTX) {
    R(0) = gm_u8(R(4) + 908);
    R(6) = R(3);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 2)) return;
    R(5) = 0x80AD0000u;
    LFS(1, R(3) + 200);
    LFS(0, RPG_RO_3F38);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = R(4);
        R(4) = R(6);
        R(5) = 2;
        hle_HurtMarioBecauseOfBeingSquashed(ctx, base); return;
    }
    R(3) = R(4);
    R(4) = R(6);
    R(5) = 10;
    hle_HurtMarioBecauseOfBeingSquashed(ctx, base); return;
}

/* 0x80A91B54: (by use) no calls */
static void rpg_f1B54(GM_CTX) {
}

/* 0x80A91B60: (by use) calls HurtMarioBecauseOfBeingSquashed */
static void rpg_f1B60(GM_CTX) {
    R(0) = gm_u8(R(4) + 908);
    R(6) = R(3);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 2)) return;
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    if (!CR_BIT(ctx, 2)) {
        R(5) = 0x80AD0000u;
        LFS(1, R(3) + 196);
        LFS(0, RPG_RO_3F38);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            R(3) = R(4);
            R(4) = R(6);
            R(5) = 6;
            hle_HurtMarioBecauseOfBeingSquashed(ctx, base); return;
        }
        R(3) = R(4);
        R(4) = R(6);
        R(5) = 12;
        hle_HurtMarioBecauseOfBeingSquashed(ctx, base); return;
    }
    R(5) = 0x80AD0000u;
    LFS(1, R(3) + 196);
    LFS(0, RPG_RO_3F38);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = R(4);
        R(4) = R(6);
        R(5) = 5;
        hle_HurtMarioBecauseOfBeingSquashed(ctx, base); return;
    }
    R(3) = R(4);
    R(4) = R(6);
    R(5) = 11;
    hle_HurtMarioBecauseOfBeingSquashed(ctx, base); return;
}

/* 0x80A91BE0: (by use) no calls */
static void rpg_f1BE0(GM_CTX) {
}

/* 0x80A91BF0: (by use) no calls */
static void rpg_f1BF0(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(1, R(3) + 200);
    LFS(0, RPG_RO_3F38);
    cr_fcmp(ctx, 0, F(1), F(0));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 2) & 0x1u;
}

/* 0x80A91C10: (by use) no calls */
static void rpg_f1C10(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(1, R(3) + 200);
    LFS(0, RPG_RO_3F38);
    cr_fcmp(ctx, 0, F(1), F(0));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 1) & 0x1u;
}

/* 0x80A91C30: (by use) no calls */
static void rpg_f1C30(GM_CTX) {
    int skip_80A91C70 = 0;
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80AD0000u;
        LFS(1, R(3) + 196);
        LFS(0, RPG_RO_3F38);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) skip_80A91C70 = 1;
        if (!skip_80A91C70) {
            R(3) = 1;
            return;
        }
    }
    if (!skip_80A91C70) {
        R(4) = 0x80AD0000u;
        LFS(1, R(3) + 196);
        LFS(0, RPG_RO_3F38);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80A91C80: (by use) calls fn_80168400, __ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl, GetResMatMisc__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb, SetLightSetIdx__Q34nw4r3g3d10ResMatMiscFi, fn_8023D170, GetResMat__Q34nw4r3g3d6ResMdlCFUl ..; 1 virtual / pointer call */
static void rpg_f1C80(GM_CTX) {
    I2_FN(0x80A91C80u);
    gptr sp = gm_frame_sp;
    NV_R(25, R(4));
    R(3) = R(25);
    BL(0x80A91CA0u, hle_fn_80168400);
    NV_R(30, 0x80300000u);
    gm_set_u32(sp + 28, R(3));
    NV_R(30, D_802F8FF0);
    NV_R(29, sp + 16);
    NV_R(26, 0);
    NV_R(31, 255);
    for (;;) {                                  /* (entered at its test) */
        R(3) = sp + 28;
        BL(0x80A91D84u, hle_GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv);
        cr_cmp_u(ctx, 0, R(26), R(3));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        NV_R(28, gm_u32(R(25) + 4));
        NV_R(27, 0);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
        if (!CR_BIT(ctx, 2)) {
            gm_set_u32(sp + 8, R(30));
            R(3) = R(28);
            R(4) = sp + 8;
            R(12) = gm_u32(R(28) + 0);
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A91CE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                NV_R(27, 1);
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
        R(3) = sp + 32;
        if (!CR_BIT(ctx, 2)) {
            R(4) = R(28);
        } else {
            R(4) = 0;
        }
        R(5) = R(26);
        BL(0x80A91D14u, hle___ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl);
        R(3) = sp + 32;
        R(4) = 0;
        BL(0x80A91D20u, hle_GetResMatMisc__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFb);
        gm_set_u32(sp + 24, R(3));
        R(3) = sp + 24;
        R(4) = -1;
        BL(0x80A91D30u, hle_SetLightSetIdx__Q34nw4r3g3d10ResMatMiscFi);
        R(3) = sp + 24;
        R(4) = -1;
        BL(0x80A91D3Cu, fn_8023D170);
        R(4) = R(26);
        R(3) = sp + 28;
        BL(0x80A91D48u, hle_GetResMat__Q34nw4r3g3d6ResMdlCFUl);
        gm_set_u8(sp + 12, R(31));
        R(6) = R(3) + 1008;
        R(5) = R(29);
        R(3) = sp + 20;
        gm_set_u8(sp + 13, R(31));
        R(4) = 0;
        gm_set_u8(sp + 14, R(31));
        gm_set_u8(sp + 15, R(31));
        R(0) = gm_u32(sp + 12);
        gm_set_u32(sp + 20, R(6));
        gm_set_u32(sp + 16, R(0));
        BL(0x80A91D78u, fn_8023DC10);
        NV_R(26, R(26) + 1);
    }
    R(11) = sp + 128;
}

/* 0x80A91DB0: initializeState_RailMove (daEnRailPoly_c::StateID_RailMove) */
static void rpg_initializeState_RailMove(GM_CTX) {
    R(4) = 0x80AD0000u;
    R(0) = 0;
    LFS(1, RPG_RO_3F38);
    R(4) = 0x80AD0000u;
    LFS(0, RPG_RO_3F50);
    R(6) = -1;
    R(5) = gm_u32(R(3) + 4);
    gm_set_u32(R(3) + 1640, R(6));
    R(4) = rotl32(R(5), 8) & 0xFFu;
    R(5) = 1;
    gm_set_u32(R(3) + 1644, R(5));
    gm_set_u32(R(3) + 1648, R(4));
    gm_set_u16(R(3) + 1656, R(0));
    gm_set_u16(R(3) + 1654, R(0));
    gm_set_u16(R(3) + 1652, R(0));
    STFS(R(3) + 1676, 1);
    STFS(R(3) + 1680, 1);
    STFS(R(3) + 1672, 0);
}

/* 0x80A91E00: finalizeState_RailMove (daEnRailPoly_c::StateID_RailMove) */
static void rpg_finalizeState_RailMove(GM_CTX) {
}

/* 0x80A91E10: executeState_RailMove (daEnRailPoly_c::StateID_RailMove) */
static void rpg_executeState_RailMove(GM_CTX) {
    I2_FN(0x80A91E10u);
    gptr sp = gm_frame_sp;
    int skip_80A91F78 = 0;
    int skip_80A921B0 = 0;
    int skip_80A92200 = 0;
    int skip_80A92204 = 0;
    R(0) = gm_u32(R(3) + 4);
    NV_R(30, 0x80AD0000u);
    NV_R(28, R(3));
    NV_R(30, RPG_RO_3F20);
    R(3) = rotl32(R(0), 12) & 0xFu;
    BL(0x80A91E44u, hle_GetRail);
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    R(4) = gm_u32(D_8042A1C8);
    NV_R(31, R(3));
    R(5) = gm_u32(D_80429E98);
    R(0) = gm_u8(R(4) + 4622);
    R(0) = (uint32_t)((int32_t)R(0) * 944);
    R(5) = R(5) + R(0);
    R(0) = gm_u32(R(5) + 44);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(5) = 0;
    }
    R(4) = gm_u16(R(3) + 2);
    R(3) = 0x43300000u;
    R(6) = gm_u32(R(5) + 60);
    R(0) = gm_u32(R(28) + 1648);
    R(5) = rotl32(R(4), 4) & 0xFFFFFFF0u;
    LFS(7, R(28) + AC_POS_X);
    R(4) = rotl32(R(0), 4) & 0xFFFFFFF0u;
    R(0) = R(6) + R(5);
    NV_R(29, R(4) + R(0));
    R(4) = (uint32_t)gm_s16(R(4) + R(0));
    R(0) = (uint32_t)gm_s16(R(29) + 2);
    R(4) = R(4) ^ 0x80000000u;
    gm_set_u32(sp + 84, R(4));
    R(0) = (uint32_t)-(int32_t)R(0);
    { uint32_t ea_ = RPG_RO_3F68; FU(4) = ld64(base, ea_); }
    gm_set_u32(sp + 80, R(3));
    R(0) = R(0) ^ 0x80000000u;
    LFS(6, R(28) + AC_POS_Y);
    { uint32_t ea_ = sp + 80; FU(1) = ld64(base, ea_); }
    gm_set_u32(sp + 92, R(0));
    FS(3, F(1) - F(4));
    LFS(5, R(28) + AC_POS_Z);
    LFS(0, RPG_RO_3F38);
    gm_set_u32(sp + 88, R(3));
    FS(9, F(3) - F(7));
    LFS(1, RPG_RO_3F54);
    { uint32_t ea_ = sp + 88; FU(2) = ld64(base, ea_); }
    FS(8, F(0) - F(5));
    STFS(sp + 56, 7);
    FS(2, F(2) - F(4));
    cr_fcmp(ctx, 0, F(9), F(1));
    STFS(sp + 60, 6);
    FS(4, F(2) - F(6));
    STFS(sp + 64, 5);
    STFS(sp + 68, 3);
    STFS(sp + 72, 2);
    STFS(sp + 76, 0);
    STFS(sp + 20, 9);
    STFS(sp + 24, 4);
    STFS(sp + 28, 8);
    STFS(sp + 32, 9);
    STFS(sp + 36, 4);
    STFS(sp + 40, 0);
    if (CR_BIT(ctx, 1)) {
        LFS(0, RPG_RO_3F50);
        cr_fcmp(ctx, 0, F(9), F(0));
        if (CR_BIT(ctx, 0)) {
            cr_fcmp(ctx, 0, F(4), F(1));
            if (CR_BIT(ctx, 1)) {
                cr_fcmp(ctx, 0, F(4), F(0));
                if (CR_BIT(ctx, 0)) {
                    LFS(0, R(28) + 1672);
                    STFS(sp + 32, 0);
                    LFS(0, R(28) + 1676);
                    STFS(sp + 36, 0);
                    LFS(0, R(28) + 1680);
                    STFS(sp + 40, 0);
                    skip_80A91F78 = 1;
                }
            }
        }
    }
    if (!skip_80A91F78) {
        LFS(0, sp + 32);
        STFS(R(28) + 1672, 0);
        LFS(0, sp + 36);
        STFS(R(28) + 1676, 0);
        LFS(0, sp + 40);
        STFS(R(28) + 1680, 0);
    }
    R(3) = sp + 32;
    BL(0x80A91F80u, hle_fn_80170980);
    LFS(1, sp + 32);
    LFS(0, sp + 40);
    FS(1, F(1) * F(1));
    FS(0, F(0) * F(0));
    FS(1, F(1) + F(0));
    BL(0x80A91F98u, sqrt__Q23EGG7Math_f_Ff_802BE470);
    FU(2) = FU(1);
    LFS(1, sp + 36);
    BL(0x80A91FA4u, hle_fn_801611C0);
    LFS(1, sp + 32);
    NV_R(26, R(3));
    LFS(2, sp + 40);
    BL(0x80A91FB4u, hle_fn_801611C0);
    R(0) = gm_u32(R(28) + 4);
    NV_R(27, R(3));
    R(0) = rotl32(R(0), 13) & 0x1u;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u16(R(28) + 1652, R(26));
        gm_set_u16(R(28) + 1654, R(3));
        gm_set_u16(R(28) + 1656, R(0));
    } else {
        R(3) = R(28) + 1652;
        R(4) = (uint32_t)(int16_t)R(26);
        R(5) = 1;
        R(6) = 100;
        R(7) = 100;
        BL(0x80A91FF4u, hle_fn_8015F200);
        R(3) = R(28) + 1654;
        R(4) = (uint32_t)(int16_t)R(27);
        R(5) = 1;
        R(6) = 100;
        R(7) = 100;
        BL(0x80A9200Cu, hle_fn_8015F200);
    }
    R(0) = (uint32_t)gm_s16(R(28) + 1652);
    R(3) = sp + 16;
    gm_set_u16(sp + 16, R(0));
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, RPG_RO_3F58);
    FS(1, F(0) * F(1));
    BL(0x80A92028u, hle_CosFIdx__Q24nw4r4mathFf);
    R(0) = (uint32_t)gm_s16(R(28) + 1654);
    R(3) = sp + 14;
    gm_set_u16(sp + 14, R(0));
    FU(31) = FU(1);
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, RPG_RO_3F58);
    FS(1, F(0) * F(1));
    BL(0x80A92048u, hle_SinFIdx__Q24nw4r4mathFf);
    R(0) = (uint32_t)gm_s16(R(28) + 1652);
    FS(0, F(31) * F(1));
    gm_set_u16(sp + 12, R(0));
    R(3) = sp + 12;
    STFS(sp + 44, 0);
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, RPG_RO_3F58);
    FS(1, F(0) * F(1));
    BL(0x80A9206Cu, hle_SinFIdx__Q24nw4r4mathFf);
    R(0) = (uint32_t)gm_s16(R(28) + 1652);
    R(3) = sp + 10;
    gm_set_u16(sp + 10, R(0));
    STFS(sp + 48, 1);
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, RPG_RO_3F58);
    FS(1, F(0) * F(1));
    BL(0x80A9208Cu, hle_CosFIdx__Q24nw4r4mathFf);
    R(0) = (uint32_t)gm_s16(R(28) + 1654);
    R(3) = sp + 8;
    gm_set_u16(sp + 8, R(0));
    FU(31) = FU(1);
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, RPG_RO_3F58);
    FS(1, F(0) * F(1));
    BL(0x80A920ACu, hle_CosFIdx__Q24nw4r4mathFf);
    FS(0, F(31) * F(1));
    LFS(3, R(29) + 8);
    LFS(1, R(29) + 4);
    R(3) = R(28) + 232;
    STFS(sp + 52, 0);
    LFS(2, RPG_RO_3F28);
    LFS(4, RPG_RO_3F5C);
    BL(0x80A920CCu, hle_fn_8015F140);
    LFS(2, sp + 44);
    LFS(1, R(28) + AC_SPEED_X);
    LFS(0, sp + 48);
    FS(3, F(2) * F(1));
    LFS(2, R(28) + AC_POS_X);
    FS(1, F(0) * F(1));
    LFS(0, R(28) + AC_POS_Y);
    R(0) = gm_u8(R(28) + 911);
    FS(2, F(2) + F(3));
    FS(0, F(0) + F(1));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(R(28) + AC_POS_X, 2);
    STFS(R(28) + AC_POS_Y, 0);
    if (CR_BIT(ctx, 2)) {
        LFS(0, RPG_RO_3F38);
        STFS(R(28) + AC_POS_Z, 0);
    }
    LFS(2, RPG_RO_3F60);
    R(0) = 0;
    LFS(1, sp + 68);
    LFS(3, R(28) + AC_POS_X);
    FS(0, F(2) + F(1));
    cr_fcmp(ctx, 0, F(3), F(0));
    if (CR_BIT(ctx, 0)) {
        FS(0, F(1) - F(2));
        cr_fcmp(ctx, 0, F(3), F(0));
        if (CR_BIT(ctx, 1)) {
            STFS(R(28) + AC_POS_X, 1);
        }
    }
    LFS(2, RPG_RO_3F60);
    LFS(1, sp + 72);
    LFS(3, R(28) + AC_POS_Y);
    FS(0, F(2) + F(1));
    cr_fcmp(ctx, 0, F(3), F(0));
    if (CR_BIT(ctx, 0)) {
        FS(0, F(1) - F(2));
        cr_fcmp(ctx, 0, F(3), F(0));
        if (CR_BIT(ctx, 1)) {
            STFS(R(28) + AC_POS_Y, 1);
        }
    }
    LFS(1, sp + 32);
    LFS(0, RPG_RO_3F38);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(28) + AC_POS_X);
        LFS(0, sp + 68);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) skip_80A921B0 = 1;
    }
    if (!skip_80A921B0) {
        LFS(1, sp + 32);
        LFS(0, RPG_RO_3F38);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) skip_80A92204 = 1;
        if (!skip_80A92204) {
            LFS(1, R(28) + AC_POS_X);
            LFS(0, sp + 68);
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) skip_80A92204 = 1;
        }
    }
    if (!skip_80A92204) {
        LFS(1, sp + 36);
        LFS(0, RPG_RO_3F38);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            LFS(1, R(28) + AC_POS_Y);
            LFS(0, sp + 72);
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) skip_80A92200 = 1;
        }
        if (!skip_80A92200) {
            LFS(1, sp + 36);
            LFS(0, RPG_RO_3F38);
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) skip_80A92204 = 1;
            if (!skip_80A92204) {
                LFS(1, R(28) + AC_POS_Y);
                LFS(0, sp + 72);
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (!CR_BIT(ctx, 2)) skip_80A92204 = 1;
            }
        }
        if (!skip_80A92204) {
            R(0) = 1;
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(28) + 1648);
        R(3) = gm_u32(R(28) + 1644);
        R(0) = gm_u16(R(31) + 4);
        NV_R(26, R(4) + R(3));
        cr_cmp_s(ctx, 0, (int32_t)R(26), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) {
            R(0) = gm_u32(R(28) + 4);
            R(3) = rotl32(R(0), 16) & 0x3u;
            CR0(ctx, R(3));
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(28) + FB_VTABLE);
                R(4) = 0x80B20000u;
                R(3) = R(28);
                R(12) = gm_u32(R(12) + 212);
                R(4) = RPG_BSS_A6F0;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A92260u; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
                if (CR_BIT(ctx, 2)) {
                    NV_R(26, rotl32(R(0), 24) & 0xFu);
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
                    if (CR_BIT(ctx, 2)) {
                        R(12) = gm_u32(R(28) + FB_VTABLE);
                        R(4) = 0x80B20000u;
                        R(3) = R(28);
                        R(12) = gm_u32(R(12) + 212);
                        R(4) = RPG_BSS_A730;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80A92288u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
            }
        }
        gm_set_u32(R(28) + 1648, R(26));
    }
    R(11) = sp + 128;
}

/* 0x80A922B0: initializeState_RailMoveEnd (daEnRailPoly_c::StateID_RailMoveEnd) */
static void rpg_initializeState_RailMoveEnd(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, RPG_RO_3F38);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x80A922D0: finalizeState_RailMoveEnd (daEnRailPoly_c::StateID_RailMoveEnd) */
static void rpg_finalizeState_RailMoveEnd(GM_CTX) {
}

/* 0x80A922E0: executeState_RailMoveEnd (daEnRailPoly_c::StateID_RailMoveEnd) */
static void rpg_executeState_RailMoveEnd(GM_CTX) {
}

/* 0x80A922F0: initializeState_Drop (daEnRailPoly_c::StateID_Drop) */
static void rpg_initializeState_Drop(GM_CTX) {
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(1, RPG_RO_3F38);
    LFS(0, RPG_RO_3F70);
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + AC_SPEED_Y, 1);
    STFS(R(3) + AC_SPEED_Z, 1);
    STFS(R(3) + 276, 0);
}

/* 0x80A92320: finalizeState_Drop (daEnRailPoly_c::StateID_Drop) */
static void rpg_finalizeState_Drop(GM_CTX) {
}

/* 0x80A92330: executeState_Drop (daEnRailPoly_c::StateID_Drop) */
static void rpg_executeState_Drop(GM_CTX) {
    LFS(2, R(3) + AC_SPEED_Y);
    LFS(1, R(3) + 276);
    LFS(0, R(3) + 248);
    FS(1, F(2) + F(1));
    STFS(R(3) + AC_SPEED_Y, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(3) + AC_SPEED_Y, 0);
    }
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_SPEED_Y);
    FS(0, F(1) + F(0));
    STFS(R(3) + AC_POS_Y, 0);
}

/* 0x80A92370: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, railpoly_static_init_92370: static initialiser of daEnRailPoly_c: its state objects RailMove 0x80B1A6B0, RailMoveEnd 0x80B1A6F0, Drop 0x80B1A730 (vtable 0x80B04FEC, functions from 0x80B04F18), each named (0x80B04F84..) and registered for destruction with 0x80A925F0) */
static void rpg_staticInit(GM_CTX) {
    I2_FN(0x80A92370u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B00000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, RPG_PROFILE);
    R(3) = RPG_PTMF;
    NV_R(27, gm_u32(RPG_PTMF));
    R(6) = RPG_PTMF + 12;
    R(5) = RPG_PTMF + 24;
    R(12) = gm_u32(RPG_PTMF + 4);
    NV_R(28, RPG_BSS_A6A0);
    R(11) = gm_u32(RPG_PTMF + 8);
    R(4) = RPG_STR_RAILMOVE;
    R(10) = gm_u32(RPG_PTMF + 12);
    R(3) = RPG_BSS_A6B0;
    R(9) = gm_u32(RPG_PTMF + 16);
    R(8) = gm_u32(RPG_PTMF + 20);
    R(7) = gm_u32(RPG_PTMF + 24);
    R(6) = gm_u32(RPG_PTMF + 28);
    R(0) = gm_u32(RPG_PTMF + 32);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A923F4u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B00000u);
    R(3) = RPG_BSS_A6B0;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, RPG_DATA_4FEC);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x80A90000u);
    R(11) = gm_u32(sp + 112);
    R(4) = D_80A925F0;
    R(10) = gm_u32(sp + 92);
    R(5) = RPG_BSS_A6A0;
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(RPG_BSS_A6B0, R(30));
    gm_set_u32(RPG_BSS_A6BC, R(27));
    gm_set_u32(RPG_BSS_A6C0, R(12));
    gm_set_u32(RPG_BSS_A6C4, R(11));
    gm_set_u32(RPG_BSS_A6C8, R(10));
    gm_set_u32(RPG_BSS_A6CC, R(9));
    gm_set_u32(RPG_BSS_A6D0, R(8));
    gm_set_u32(RPG_BSS_A6D4, R(7));
    gm_set_u32(RPG_BSS_A6D8, R(6));
    gm_set_u32(RPG_BSS_A6DC, R(0));
    BL(0x80A9245Cu, __register_global_object_809A2E40);
    R(3) = RPG_PTMF + 36;
    R(6) = RPG_PTMF + 48;
    R(5) = RPG_PTMF + 60;
    NV_R(27, gm_u32(RPG_PTMF + 36));
    R(12) = gm_u32(RPG_PTMF + 40);
    R(4) = RPG_STR_RAILMOVEEND;
    R(11) = gm_u32(RPG_PTMF + 44);
    R(3) = RPG_BSS_A6F0;
    R(10) = gm_u32(RPG_PTMF + 48);
    R(9) = gm_u32(RPG_PTMF + 52);
    R(8) = gm_u32(RPG_PTMF + 56);
    R(7) = gm_u32(RPG_PTMF + 60);
    R(6) = gm_u32(RPG_PTMF + 64);
    R(0) = gm_u32(RPG_PTMF + 68);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A924BCu, hle___ct__12dStateBase_cFPCc);
    R(3) = RPG_BSS_A6F0;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80A925F0;
    R(11) = gm_u32(sp + 76);
    R(5) = RPG_BSS_A6E0;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(RPG_BSS_A6F0, R(30));
    gm_set_u32(RPG_BSS_A6FC, R(27));
    gm_set_u32(RPG_BSS_A700, R(12));
    gm_set_u32(RPG_BSS_A704, R(11));
    gm_set_u32(RPG_BSS_A708, R(10));
    gm_set_u32(RPG_BSS_A70C, R(9));
    gm_set_u32(RPG_BSS_A710, R(8));
    gm_set_u32(RPG_BSS_A714, R(7));
    gm_set_u32(RPG_BSS_A718, R(6));
    gm_set_u32(RPG_BSS_A71C, R(0));
    BL(0x80A92518u, __register_global_object_809A2E40);
    R(3) = RPG_PTMF + 72;
    R(6) = RPG_PTMF + 84;
    R(5) = RPG_PTMF + 96;
    NV_R(27, gm_u32(RPG_PTMF + 72));
    R(12) = gm_u32(RPG_PTMF + 76);
    R(4) = RPG_STR_DROP;
    R(11) = gm_u32(RPG_PTMF + 80);
    R(3) = RPG_BSS_A730;
    R(10) = gm_u32(RPG_PTMF + 84);
    R(9) = gm_u32(RPG_PTMF + 88);
    R(8) = gm_u32(RPG_PTMF + 92);
    R(7) = gm_u32(RPG_PTMF + 96);
    R(6) = gm_u32(RPG_PTMF + 100);
    R(0) = gm_u32(RPG_PTMF + 104);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A92578u, hle___ct__12dStateBase_cFPCc);
    R(3) = RPG_BSS_A730;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = D_80A925F0;
    R(10) = gm_u32(sp + 20);
    R(5) = RPG_BSS_A720;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(RPG_BSS_A730, R(30));
    gm_set_u32(RPG_BSS_A73C, R(29));
    gm_set_u32(RPG_BSS_A740, R(12));
    gm_set_u32(RPG_BSS_A744, R(11));
    gm_set_u32(RPG_BSS_A748, R(10));
    gm_set_u32(RPG_BSS_A74C, R(9));
    gm_set_u32(RPG_BSS_A750, R(8));
    gm_set_u32(RPG_BSS_A754, R(7));
    gm_set_u32(RPG_BSS_A758, R(6));
    gm_set_u32(RPG_BSS_A75C, R(0));
    BL(0x80A925D4u, __register_global_object_809A2E40);
    R(11) = sp + 144;
}

/* ================================================================== daEnRedRing_c (rr, linked 0x80A926E0-0x80A939CF) */

/* 0x80A926E0: the profile's build (EN_REDRING): new daEnRedRing_c, its constructor inlined */
static void rr_build(GM_CTX) {
    I2_FN(0x80A926E0u);
    R(3) = 2048;
    BL(0x80A92704u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A92714u, hle___ct__5dEn_cFv);
        R(4) = 0x80B00000u;
        R(3) = R(28) + 1316;
        R(4) = RR_VTABLE;
        gm_set_u32(R(28) + FB_VTABLE, R(4));
        BL(0x80A92728u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(29, 0);
        gm_set_u32(R(28) + 1344, R(29));
        R(3) = R(28) + 1348;
        BL(0x80A92738u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, R(28) + 1412);
        R(3) = R(30);
        BL(0x80A92744u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = 0x80AD0000u;
        NV_R(31, 0x80330000u);
        R(3) = RR_DATA_5DC0;
        gm_set_u32(R(30) + 0, R(3));
        NV_R(31, D_803295D8);
        gm_set_u32(R(28) + 1468, R(29));
        R(3) = R(28) + 1484;
        gm_set_u32(R(28) + 1472, R(31));
        gm_set_u32(R(28) + 1476, R(29));
        gm_set_u32(R(28) + 1480, R(29));
        BL(0x80A92770u, hle___ct__12mAllocator_cFv);
        NV_R(30, 0x80330000u);
        R(3) = R(28) + 1516;
        NV_R(30, D_80329578);
        gm_set_u32(R(28) + 1472, R(30));
        gm_set_u32(R(28) + 1512, R(29));
        BL(0x80A92788u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(28) + 1580, R(29));
        R(3) = R(28) + 1596;
        gm_set_u32(R(28) + 1584, R(31));
        gm_set_u32(R(28) + 1588, R(29));
        gm_set_u32(R(28) + 1592, R(29));
        BL(0x80A927A0u, hle___ct__12mAllocator_cFv);
        gm_set_u32(R(28) + 1584, R(30));
        R(3) = R(28) + 1640;
        gm_set_u32(R(28) + 1624, R(29));
        gm_set_u32(R(28) + 1628, R(31));
        gm_set_u32(R(28) + 1632, R(29));
        gm_set_u32(R(28) + 1636, R(29));
        BL(0x80A927BCu, hle___ct__12mAllocator_cFv);
        R(3) = 0x80330000u;
        NV_R(30, 0x809D0000u);
        R(3) = D_80329518;
        gm_set_u32(R(28) + 1628, R(3));
        NV_R(31, 0x809A0000u);
        R(4) = D_809D2910;
        gm_set_u32(R(28) + 1668, R(29));
        R(3) = R(28) + 1672;
        R(5) = D_809A2F20;
        R(6) = 8;
        R(7) = 4;
        BL(0x80A927ECu, __construct_array_802DC9A0);
        R(3) = R(28) + 1704;
        R(4) = D_809D2910;
        R(5) = D_809A2F20;
        R(6) = 8;
        R(7) = 4;
        BL(0x80A92804u, __construct_array_802DC9A0);
        NV_R(30, R(28) + 1752);
        R(3) = R(30);
        BL(0x80A92810u, hle___ct__Q23EGG6EffectFv);
        R(3) = D_80329958;
        gm_set_u32(R(30) + 0, R(3));
        gm_set_u32(R(30) + 276, R(29));
        gm_set_u32(R(30) + 280, R(29));
        gm_set_u8(R(30) + 284, R(29));
        gm_set_u8(R(30) + 285, R(29));
        gm_set_u32(R(30) + 288, R(29));
        gm_set_u32(R(30) + 292, R(29));
    }
    R(3) = R(28);
}

/* 0x80A92860: create (vtable + 0x8) */
static void rr_create(GM_CTX) {
    I2_FN(0x80A92860u);
    NV_R(31, RR_RO_3F78);
    NV_R(28, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(3) + AC_POS_X);
        LFS(0, RR_RO_3F78);
        FS(0, F(1) + F(0));
        STFS(R(3) + AC_POS_X, 0);
    }
    R(3) = 0x80430000u;
    R(5) = 0x80430000u;
    R(4) = gm_u32(D_8042A1C8);
    R(3) = gm_u32(D_80429F30);
    R(4) = gm_u8(R(4) + 4622);
    LFS(1, R(28) + AC_POS_X);
    LFS(2, R(28) + AC_POS_Y);
    BL(0x80A928C4u, RestoreObjectState_800B0FD0);
    R(0) = R(3) & 0xFFFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(28);
        BL(0x80A928D4u, hle_Delete__7fBase_cFv);
        R(3) = 0;
    } else {
        R(3) = R(28);
        BL(0x80A928E4u, hle_fn_3_EFC00);
        R(3) = R(28);
        R(4) = R(28) + 172;
        BL(0x80A928F0u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
        R(4) = 0x80430000u;
        LFS(1, RR_RO_3F80);
        R(0) = rotl32(R(3), 1) & 0x1FEu;
        LFS(2, RR_RO_3F7C);
        R(4) = D_8042C1A4;
        LFS(0, RR_RO_3F84);
        R(0) = (uint32_t)gm_s16(R(4) + R(0));
        NV_R(30, R(28));
        gm_set_u8(R(28) + 840, R(3));
        NV_R(29, 0);
        STFS(R(28) + AC_SCALE_X, 2);
        STFS(R(28) + AC_SCALE_Y, 2);
        STFS(R(28) + AC_SCALE_Z, 2);
        STFS(R(28) + 208, 1);
        STFS(R(28) + 212, 1);
        STFS(R(28) + 216, 1);
        STFS(R(28) + 800, 1);
        STFS(R(28) + 804, 1);
        gm_set_u16(R(28) + AC_ANGLE_Y, R(0));
        STFS(R(28) + AC_POS_Z, 0);
        for (;;) {
            R(3) = R(28);
            R(4) = R(29);
            BL(0x80A9294Cu, hle_fn_3_F01D0);
            LFS(0, R(30) + 1672);
            NV_R(29, R(29) + 1);
            STFS(R(30) + 1704, 0);
            cr_cmp_s(ctx, 0, (int32_t)R(29), 4);
            LFS(0, R(30) + 1676);
            STFS(R(30) + 1708, 0);
            NV_R(30, R(30) + 8);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        LFS(1, RR_RO_3F80);
        R(3) = R(28) + 1472;
        R(4) = 0;
        BL(0x80A9297Cu, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
        R(3) = R(28);
        BL(0x80A92984u, hle_fn_3_EFF20);
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(28);
        R(12) = gm_u32(R(12) + 212);
        R(4) = RR_BSS_A770;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A929A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x80A929D0: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; 1 virtual / pointer call */
static void rr_f29D0(GM_CTX) {
    I2_FN(0x80A929D0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, RR_PROFILE);
    NV_R(28, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80A92A14u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = RR_DATA_502C;
    R(3) = gm_u32(D_8042A038);
    R(4) = RR_DATA_5040;
    R(3) = R(3) + 4;
    BL(0x80A92A2Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1344, R(3));
    R(3) = R(28) + 1344;
    R(4) = RR_DATA_5040;
    BL(0x80A92A3Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 44, R(3));
    NV_R(29, R(3));
    R(3) = R(28) + 1348;
    R(4) = sp + 44;
    R(5) = R(28) + 1316;
    R(6) = 548;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A92A60u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1348;
    BL(0x80A92A68u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(28) + 1344;
    R(4) = RR_DATA_5040;
    BL(0x80A92A74u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 36, R(3));
    R(3) = R(28) + 1412;
    R(4) = sp + 40;
    R(5) = sp + 36;
    gm_set_u32(sp + 40, R(29));
    R(6) = R(28) + 1316;
    R(7) = 0;
    BL(0x80A92A94u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(28) + 1344;
    R(4) = RR_DATA_5040;
    BL(0x80A92AA0u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(28) + 1468, R(3));
    R(4) = sp + 32;
    R(5) = sp + 28;
    R(6) = R(28) + 1316;
    gm_set_u32(sp + 28, R(3));
    R(3) = R(28) + 1472;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 32, R(29));
    BL(0x80A92AC8u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(0) = gm_u32(R(28) + 1468);
    R(3) = R(28) + 1472;
    gm_set_u32(sp + 56, R(0));
    R(4) = R(28) + 1348;
    R(5) = sp + 56;
    R(6) = 0;
    R(7) = 0;
    BL(0x80A92AE8u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(3) = R(28) + 1344;
    R(4) = RR_DATA_504C;
    BL(0x80A92AF4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(29, R(3));
    R(3) = R(28) + 1516;
    R(4) = sp + 24;
    R(5) = R(28) + 1316;
    R(6) = 812;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A92B18u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1516;
    BL(0x80A92B20u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(28) + 1344;
    R(4) = RR_DATA_504C;
    BL(0x80A92B2Cu, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(28) + 1580, R(3));
    R(4) = sp + 20;
    R(5) = sp + 16;
    R(6) = R(28) + 1316;
    gm_set_u32(sp + 16, R(3));
    R(3) = R(28) + 1584;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 20, R(29));
    BL(0x80A92B54u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(0) = gm_u32(R(28) + 1580);
    R(3) = R(28) + 1584;
    gm_set_u32(sp + 52, R(0));
    R(4) = R(28) + 1516;
    R(5) = sp + 52;
    R(6) = 0;
    R(7) = 0;
    BL(0x80A92B74u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    NV_R(30, 0x80AD0000u);
    R(3) = R(28) + 1516;
    LFS(1, RR_RO_3F7C);
    R(4) = R(28) + 1584;
    BL(0x80A92B88u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(28) + 1344;
    R(4) = RR_DATA_504C;
    BL(0x80A92B94u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1628;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(29));
    R(5) = sp + 8;
    R(6) = R(28) + 1316;
    R(7) = 0;
    R(8) = 1;
    BL(0x80A92BBCu, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    gm_set_u32(sp + 48, R(31));
    R(3) = R(28) + 1628;
    R(4) = R(28) + 1516;
    R(5) = sp + 48;
    R(6) = 0;
    R(7) = 0;
    BL(0x80A92BD8u, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
    R(12) = gm_u32(R(28) + 1516);
    R(3) = R(28) + 1516;
    R(4) = R(28) + 1628;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A92BF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, RR_RO_3F7C);
    R(3) = R(28) + 1628;
    R(4) = 0;
    BL(0x80A92C00u, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
    R(3) = R(28) + 1316;
    BL(0x80A92C08u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A92C30: execute (vtable + 0x20) */
static void rr_execute(GM_CTX) {
    I2_FN(0x80A92C30u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A92C58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1584);
    R(3) = R(31) + 1584;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A92C6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1628);
    R(3) = R(31) + 1628;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A92C80u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A92C94u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = RR_BSS_A770;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A92CACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = 0;
        BL(0x80A92CC8u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    }
    R(3) = R(31);
    BL(0x80A92CD0u, hle_fn_3_EFF20);
    R(3) = 1;
}

/* 0x80A92CF0: (by use) calls fn_80064AF0, PSMTXTrans, applyRotationY, applyRotationX, applyRotationZ, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; 1 call to the row's own */
static void rr_f2CF0(GM_CTX) {
    I2_FN(0x80A92CF0u);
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
    BL(0x80A92D44u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80A92D58u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 22);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A92D6Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 20);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A92D80u, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A92D94u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80A92DA0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 220;
    BL(0x80A92DACu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80A92DB8u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(31);
    BL(0x80A92DC0u, hle_fn_3_F00F0);
    LFS(0, R(31) + AC_POS_X);
    R(3) = sp + 28;
    STFS(sp + 28, 0);
    R(4) = 0;
    R(5) = 1;
    LFS(0, R(31) + AC_POS_Y);
    STFS(sp + 32, 0);
    LFS(0, R(31) + AC_POS_Z);
    STFS(sp + 36, 0);
    BL(0x80A92DE8u, hle_fn_80064AF0);
    R(4) = 0x80AD0000u;
    LFS(3, sp + 36);
    LFS(0, RR_RO_3F88);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    FS(3, F(3) - F(0));
    LFS(1, sp + 28);
    BL(0x80A92E08u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 1516;
    R(4) = R(31) + 124;
    BL(0x80A92E14u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1516;
    R(4) = R(31) + 220;
    BL(0x80A92E20u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1516;
    R(4) = 0;
    BL(0x80A92E2Cu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80A92E40: draw (vtable + 0x2C) */
static void rr_draw(GM_CTX) {
    I2_FN(0x80A92E40u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A92E68u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1516);
    R(3) = R(31) + 1516;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A92E7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A92EA0: deleteReady (vtable + 0x38) */
static void rr_deleteReady(GM_CTX) {
}

/* 0x80A92EB0: doDelete (vtable + 0x14) */
static void rr_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80A92EC0: (by use) calls getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130 */
static void rr_f2EC0(GM_CTX) {
    I2_FN(0x80A92EC0u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    R(5) = sp + 8;
    NV_R(31, R(3));
    R(3) = R(3) + 1348;
    BL(0x80A92EE4u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 8;
    R(4) = R(31) + 1736;
    BL(0x80A92EF0u, hle_fn_8016F130);
}

/* 0x80A92F10: (by use) calls getPlayer */
static void rr_f2F10(GM_CTX) {
    I2_FN(0x80A92F10u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    BL(0x80A92F34u, hle_getPlayer__9daPyMng_cFi);
    R(0) = rotl32(R(31), 3) & 0xFFFFFFF8u;
    R(5) = 0x80AD0000u;
    R(3) = R(30) + R(0);
    R(4) = 0x80AD0000u;
    LFS(0, R(3) + 1672);
    LFS(1, RR_RO_3F8C);
    FU(0) = FU(0) & ~0x8000000000000000ull;
    LFS(2, RR_RO_3F90);
    F(0) = frsp(F(0));
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 1)) {
        R(3) = 0;
    } else {
        LFS(0, R(3) + 1676);
        FU(0) = FU(0) & ~0x8000000000000000ull;
        F(0) = frsp(F(0));
        cr_fcmp(ctx, 0, F(0), F(2));
        R(0) = ctx->cr;
        R(0) = rotl32(R(0), 2) & 0x1u;
        R(0) = cntlzw(R(0));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x80A92FA0: (by use) calls getPlayer, Actor_GetVec3WithValuesAdded, getLoopPosX */
static void rr_f2FA0(GM_CTX) {
    I2_FN(0x80A92FA0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    BL(0x80A92FC4u, hle_getPlayer__9daPyMng_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(3);
        R(3) = sp + 20;
        BL(0x80A92FD8u, hle_Actor_GetVec3WithValuesAdded);
        R(4) = R(30);
        R(3) = sp + 8;
        BL(0x80A92FE4u, hle_Actor_GetVec3WithValuesAdded);
        LFS(1, sp + 20);
        NV_R(31, rotl32(R(31), 3) & 0xFFFFFFF8u);
        BL(0x80A92FF0u, hle_getLoopPosX__10dScStage_cFf);
        LFS(0, sp + 8);
        R(3) = R(30) + R(31);
        FS(0, F(1) - F(0));
        STFS(R(3) + 1672, 0);
        LFS(1, sp + 24);
        LFS(0, sp + 12);
        FS(0, F(1) - F(0));
        STFS(R(3) + 1676, 0);
    } else {
        R(0) = rotl32(R(31), 3) & 0xFFFFFFF8u;
        R(4) = 0x80AD0000u;
        R(3) = R(30) + R(0);
        LFS(0, RR_RO_3F94);
        STFS(R(3) + 1672, 0);
        STFS(R(3) + 1676, 0);
    }
}

/* 0x80A93050: (by use) calls set */
static void rr_f3050(GM_CTX) {
    R(4) = gm_u8(R(3) + 853);
    R(6) = 0x80430000u;
    R(3) = gm_u32(D_8042A078);
    R(5) = 60;
    R(0) = R(4) - 1;
    R(6) = 1;
    R(7) = 0;
    R(8) = 1;
    R(4) = R(0) & 0xFFu;
    R(9) = 0;
    set__10dFlagMgr_cFUcibbbUi_800E41C0(ctx, base); return;
}

/* 0x80A93080: initializeState_Wait (daEnRedRing_c::StateID_Wait) */
static void rr_initializeState_Wait(GM_CTX) {
    I2_FN(0x80A93080u);
    gptr sp = gm_frame_sp;
    R(4) = RR_DATA_5040;
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x80A930A8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80A930C0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80AD0000u;
    R(3) = R(30) + 1348;
    LFS(1, RR_RO_3F80);
    R(4) = R(30) + 1412;
    BL(0x80A930D4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    NV_R(31, 0x80AD0000u);
    R(3) = R(30) + 1412;
    LFS(1, RR_RO_3F7C);
    BL(0x80A930E4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(30) + 1472;
    R(4) = 0;
    R(5) = 0;
    BL(0x80A930F4u, hle_setEntryByte34__Q23m3d11anmTexSrt_cFUci);
    LFS(1, RR_RO_3F7C);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1472;
    BL(0x80A93104u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
}

/* 0x80A93120: finalizeState_Wait (daEnRedRing_c::StateID_Wait) */
static void rr_finalizeState_Wait(GM_CTX) {
    I2_FN(0x80A93120u);
    R(4) = 0x80430000u;
    R(5) = 1;
    NV_R(31, R(3));
    R(3) = 0x80430000u;
    R(4) = gm_u32(D_8042A1C8);
    R(3) = gm_u32(D_80429F30);
    R(4) = gm_u8(R(4) + 4622);
    LFS(1, R(31) + AC_POS_X);
    LFS(2, R(31) + AC_POS_Y);
    BL(0x80A93158u, StoreObjectState_800B1100);
    R(0) = gm_u8(R(31) + 853);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80A9316Cu, hle_fn_3_F0280);
    }
}

/* 0x80A93180: executeState_Wait (daEnRedRing_c::StateID_Wait) */
static void rr_executeState_Wait(GM_CTX) {
    I2_FN(0x80A93180u);
    gptr sp = gm_frame_sp;
    R(12) = gm_u32(R(3) + 1348);
    NV_R(27, R(3));
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A931ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(27) + 1472);
    R(3) = R(27) + 1472;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A931C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(27) + 1752);
    R(4) = 0x80B00000u;
    R(3) = R(27) + 1752;
    R(6) = R(27) + 1736;
    R(12) = gm_u32(R(12) + 160);
    R(4) = RR_DATA_505C;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A931ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(29, R(27));
    NV_R(28, 0);
    NV_R(30, 0x80430000u);
    NV_R(31, 1);
    for (;;) {
        R(3) = R(28);
        BL(0x80A93204u, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(28) & 0xFFu;
            R(4) = gm_u8(D_80429CA8);
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
            R(0) = R(4) &R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 4;
                BL(0x80A93228u, hle_testFlag__10daPlBase_cFi);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    LFS(0, R(29) + 1672);
                    R(3) = R(27);
                    STFS(R(29) + 1704, 0);
                    R(4) = R(28);
                    LFS(0, R(29) + 1676);
                    STFS(R(29) + 1708, 0);
                    BL(0x80A9324Cu, hle_fn_3_F01D0);
                    R(3) = R(27);
                    R(4) = R(28);
                    BL(0x80A93258u, hle_fn_3_F0140);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = 0x80430000u;
                        R(4) = 182;
                        R(3) = gm_u32(D_8042A488);
                        R(5) = 1;
                        BL(0x80A93274u, hle_startSystemSe__11SndAudioMgrFUiUl);
                        R(3) = 0x80B00000u;
                        R(5) = R(27) + 1736;
                        R(3) = RR_DATA_5070;
                        R(4) = 0;
                        R(6) = 0;
                        R(7) = 0;
                        BL(0x80A93290u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
                        R(12) = gm_u32(R(27) + FB_VTABLE);
                        R(4) = 0x80B20000u;
                        R(3) = R(27);
                        R(12) = gm_u32(R(12) + 212);
                        R(4) = RR_BSS_A7F0;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80A932ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(12) = gm_u32(R(27) + 916);
                        R(3) = R(27) + 916;
                        R(12) = gm_u32(R(12) + 28);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80A932C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        break;
                    }
                }
            }
        }
        NV_R(28, R(28) + 1);
        NV_R(29, R(29) + 8);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 32;
}

/* 0x80A932F0: initializeState_Vanish (daEnRedRing_c::StateID_Vanish) */
static void rr_initializeState_Vanish(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(4) = 0x80430000u;
    R(6) = 1;
    R(5) = 9;
    R(0) = R(0) ^ 0x1u;
    R(4) = D_8042C1A0;
    R(0) = gm_u8(R(4) + R(0));
    gm_set_u8(R(3) + 912, R(6));
    R(0) = (uint32_t)(int8_t)R(0);
    R(0) = (uint32_t)((int32_t)R(0) * 3328);
    gm_set_u16(R(3) + 1280, R(5));
    gm_set_u16(R(3) + 1748, R(0));
}

/* 0x80A93330: finalizeState_Vanish (daEnRedRing_c::StateID_Vanish) */
static void rr_finalizeState_Vanish(GM_CTX) {
}

/* 0x80A93340: executeState_Vanish (daEnRedRing_c::StateID_Vanish) */
static void rr_executeState_Vanish(GM_CTX) {
    I2_FN(0x80A93340u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A93368u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1472);
    R(3) = R(31) + 1472;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A9337Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80AD0000u;
    R(3) = 0x80AD0000u;
    LFS(2, R(31) + AC_SCALE_X);
    LFS(1, RR_RO_3F98);
    LFS(0, RR_RO_3F80);
    FS(2, F(2) - F(1));
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 0)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = RR_BSS_A7F0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A933B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A933CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(0) = gm_u16(R(31) + 1280);
        R(4) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Y);
        R(3) = (uint32_t)gm_s16(R(31) + 1748);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        STFS(R(31) + AC_SCALE_X, 2);
        R(0) = R(4) + R(3);
        STFS(R(31) + AC_SCALE_Y, 2);
        STFS(R(31) + AC_SCALE_Z, 2);
        gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(31) + 840);
            R(4) = D_8042C1A0;
            R(3) = R(31) + 1748;
            R(0) = R(0) ^ 0x1u;
            R(5) = 32;
            R(0) = gm_u8(R(4) + R(0));
            R(0) = (uint32_t)(int8_t)R(0);
            R(0) = (uint32_t)((int32_t)R(0) * 768);
            R(4) = (uint32_t)(int16_t)R(0);
            BL(0x80A93424u, hle_fn_8015F340);
        }
    }
}

/* 0x80A93440: initializeState_Kill (daEnRedRing_c::StateID_Kill) */
static void rr_initializeState_Kill(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, RR_RO_3F80);
    STFS(R(3) + AC_SCALE_X, 0);
    STFS(R(3) + AC_SCALE_Y, 0);
    STFS(R(3) + AC_SCALE_Z, 0);
}

/* 0x80A93460: finalizeState_Kill (daEnRedRing_c::StateID_Kill) */
static void rr_finalizeState_Kill(GM_CTX) {
}

/* 0x80A93470: executeState_Kill (daEnRedRing_c::StateID_Kill) */
static void rr_executeState_Kill(GM_CTX) {
    R(4) = 0x80430000u;
    R(5) = gm_u32(R(3) + 856);
    R(4) = gm_u32(D_8042A078);
    R(6) = gm_u32(R(3) + 860);
    R(0) = gm_u32(R(4) + 0);
    R(4) = gm_u32(R(4) + 4);
    R(0) = R(5) &R(0);
    R(4) = R(6) &R(4);
    R(0) = R(4) | R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) return;
    R(4) = 1;
    hle_Delete__13dStageActor_cFUc(ctx, base); return;
}

/* 0x80A934A0: (by use) no calls */
static void rr_f34A0(GM_CTX) {
}

/* 0x80A934B0: dtor (vtable + 0x48) */
static void rr_dtor(GM_CTX) {
    I2_FN(0x80A934B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(31) = a_ + 0x6D8u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80330000u;
            R(3) = R(31);
            R(4) = D_80329958;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x80A934F4u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x80A93508u, hle___dt__Q23EGG6EffectFv);
            }
        }
        NV_R(31, 0x809A0000u);
        R(3) = R(29) + 1704;
        R(4) = D_809A2F20;
        R(5) = 8;
        R(6) = 4;
        BL(0x80A93520u, __destroy_arr_802DCA98);
        R(3) = R(29) + 1672;
        R(4) = D_809A2F20;
        R(5) = 8;
        R(6) = 4;
        BL(0x80A93534u, __destroy_arr_802DCA98);
        R(3) = R(29) + 1628;
        R(4) = -1;
        BL(0x80A93540u, hle___dt__Q23m3d8anmClr_cFv);
        R(3) = R(29) + 1584;
        R(4) = -1;
        BL(0x80A9354Cu, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(29) + 1516;
        R(4) = -1;
        BL(0x80A93558u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1472;
        R(4) = -1;
        BL(0x80A93564u, hle___dt__Q23m3d11anmTexSrt_cFv);
        { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A93574u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(29) + 1348;
        R(4) = -1;
        BL(0x80A93580u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1316;
        R(4) = -1;
        BL(0x80A9358Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x80A93598u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80A935A8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80A935D0: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, redring_static_init_935d0: static initialiser of daEnRedRing_c: its state objects Wait 0x80B1A770, Vanish 0x80B1A7B0, Kill 0x80B1A7F0 (vtable 0x80B053E4, functions from 0x80B05320), each named (0x80B0538C..) and registered for destruction with 0x80A93850) */
static void rr_staticInit(GM_CTX) {
    I2_FN(0x80A935D0u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B00000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, RR_PROFILE);
    R(3) = RR_PTMF;
    NV_R(27, gm_u32(RR_PTMF));
    R(6) = RR_PTMF + 12;
    R(5) = RR_PTMF + 24;
    R(12) = gm_u32(RR_PTMF + 4);
    NV_R(28, RR_BSS_A760);
    R(11) = gm_u32(RR_PTMF + 8);
    R(4) = RR_STR_WAIT;
    R(10) = gm_u32(RR_PTMF + 12);
    R(3) = RR_BSS_A770;
    R(9) = gm_u32(RR_PTMF + 16);
    R(8) = gm_u32(RR_PTMF + 20);
    R(7) = gm_u32(RR_PTMF + 24);
    R(6) = gm_u32(RR_PTMF + 28);
    R(0) = gm_u32(RR_PTMF + 32);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A93654u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B00000u);
    R(3) = RR_BSS_A770;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, RR_DATA_53E4);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x80A90000u);
    R(11) = gm_u32(sp + 112);
    R(4) = D_80A93850;
    R(10) = gm_u32(sp + 92);
    R(5) = RR_BSS_A760;
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(RR_BSS_A770, R(30));
    gm_set_u32(RR_BSS_A77C, R(27));
    gm_set_u32(RR_BSS_A780, R(12));
    gm_set_u32(RR_BSS_A784, R(11));
    gm_set_u32(RR_BSS_A788, R(10));
    gm_set_u32(RR_BSS_A78C, R(9));
    gm_set_u32(RR_BSS_A790, R(8));
    gm_set_u32(RR_BSS_A794, R(7));
    gm_set_u32(RR_BSS_A798, R(6));
    gm_set_u32(RR_BSS_A79C, R(0));
    BL(0x80A936BCu, __register_global_object_809A2E40);
    R(3) = RR_PTMF + 36;
    R(6) = RR_PTMF + 48;
    R(5) = RR_PTMF + 60;
    NV_R(27, gm_u32(RR_PTMF + 36));
    R(12) = gm_u32(RR_PTMF + 40);
    R(4) = RR_STR_VANISH;
    R(11) = gm_u32(RR_PTMF + 44);
    R(3) = RR_BSS_A7B0;
    R(10) = gm_u32(RR_PTMF + 48);
    R(9) = gm_u32(RR_PTMF + 52);
    R(8) = gm_u32(RR_PTMF + 56);
    R(7) = gm_u32(RR_PTMF + 60);
    R(6) = gm_u32(RR_PTMF + 64);
    R(0) = gm_u32(RR_PTMF + 68);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A9371Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = RR_BSS_A7B0;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80A93850;
    R(11) = gm_u32(sp + 76);
    R(5) = RR_BSS_A7A0;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(RR_BSS_A7B0, R(30));
    gm_set_u32(RR_BSS_A7BC, R(27));
    gm_set_u32(RR_BSS_A7C0, R(12));
    gm_set_u32(RR_BSS_A7C4, R(11));
    gm_set_u32(RR_BSS_A7C8, R(10));
    gm_set_u32(RR_BSS_A7CC, R(9));
    gm_set_u32(RR_BSS_A7D0, R(8));
    gm_set_u32(RR_BSS_A7D4, R(7));
    gm_set_u32(RR_BSS_A7D8, R(6));
    gm_set_u32(RR_BSS_A7DC, R(0));
    BL(0x80A93778u, __register_global_object_809A2E40);
    R(3) = RR_PTMF + 72;
    R(6) = RR_PTMF + 84;
    R(5) = RR_PTMF + 96;
    NV_R(27, gm_u32(RR_PTMF + 72));
    R(12) = gm_u32(RR_PTMF + 76);
    R(4) = RR_STR_KILL;
    R(11) = gm_u32(RR_PTMF + 80);
    R(3) = RR_BSS_A7F0;
    R(10) = gm_u32(RR_PTMF + 84);
    R(9) = gm_u32(RR_PTMF + 88);
    R(8) = gm_u32(RR_PTMF + 92);
    R(7) = gm_u32(RR_PTMF + 96);
    R(6) = gm_u32(RR_PTMF + 100);
    R(0) = gm_u32(RR_PTMF + 104);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A937D8u, hle___ct__12dStateBase_cFPCc);
    R(3) = RR_BSS_A7F0;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = D_80A93850;
    R(10) = gm_u32(sp + 20);
    R(5) = RR_BSS_A7E0;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(RR_BSS_A7F0, R(30));
    gm_set_u32(RR_BSS_A7FC, R(29));
    gm_set_u32(RR_BSS_A800, R(12));
    gm_set_u32(RR_BSS_A804, R(11));
    gm_set_u32(RR_BSS_A808, R(10));
    gm_set_u32(RR_BSS_A80C, R(9));
    gm_set_u32(RR_BSS_A810, R(8));
    gm_set_u32(RR_BSS_A814, R(7));
    gm_set_u32(RR_BSS_A818, R(6));
    gm_set_u32(RR_BSS_A81C, R(0));
    BL(0x80A93834u, __register_global_object_809A2E40);
    R(11) = sp + 144;
}

/* ================================================================== daEnRedcoin_c (rc, linked 0x80A939D0-0x80A94DCF) */

/* 0x80A939D0: the profile's build (EN_REDCOIN): new daEnRedcoin_c, its constructor inlined */
static void rc_build(GM_CTX) {
    I2_FN(0x80A939D0u);
    R(3) = 1704;
    BL(0x80A939E8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A939F8u, hle___ct__5dEn_cFv);
        R(4) = 0x80B00000u;
        R(3) = R(31) + 1316;
        R(4) = RC_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80A93A0Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1344, R(0));
        R(3) = R(31) + 1348;
        BL(0x80A93A1Cu, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(31) + 1412;
        BL(0x80A93A24u, hle___ct__9dBg_ctr_cFv);
    }
    R(3) = R(31);
}

/* 0x80A93A40: create (vtable + 0x8) - (gm_en_enemies.c, redcoin_create_93a40: daEnRedcoin_c create: pos.z from one of three constants (the global byte 0x80429D28, else settings bits 8-11), the model setup fn_3_F1410, +1640 = settings bits 0-3, the Physics +1412 set up from 0x80B05424 with +1616 = 6 and entered, scale, +208..+216, +877 = 2, the visible box; then by the 64-bit flag test of 0x80429D20 against the mask the global 0x8042A078 points to, +1652 = 0 and the state Wait 0x80B1A830 or +1652 = 1 and Move 0x80B1A870; +1656 = -1; returns 1) */
static void rc_create(GM_CTX) {
    I2_FN(0x80A93A40u);
    int skip_80A93A94 = 0;
    int skip_80A93A9C = 0;
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    NV_R(30, RC_RO_3FA0);
    R(0) = gm_u8(D_80429D28);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 4);
        R(0) = rotl32(R(0), 24) & 0xFu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) skip_80A93A94 = 1;
        if (!skip_80A93A94) {
            LFS(0, RC_RO_3FCC);
            STFS(R(3) + AC_POS_Z, 0);
            skip_80A93A9C = 1;
        }
    }
    if (!skip_80A93A94 && !skip_80A93A9C) {
        LFS(0, RC_RO_3FC8);
        STFS(R(3) + AC_POS_Z, 0);
        skip_80A93A9C = 1;
    }
    if (!skip_80A93A9C) {
        LFS(0, RC_RO_3FD0);
        STFS(R(3) + AC_POS_Z, 0);
    }
    R(3) = R(31);
    BL(0x80A93AA4u, hle_fn_3_F1410);
    R(0) = gm_u32(R(31) + 4);
    R(5) = 0x80B00000u;
    R(4) = R(31);
    R(3) = R(31) + 1412;
    R(0) = R(0) & 0xFu;
    gm_set_u32(R(31) + 1640, R(0));
    R(5) = RC_DATA_5424;
    R(6) = 1;
    R(7) = 0;
    R(8) = 0;
    BL(0x80A93AD0u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(0) = 6;
    gm_set_u32(R(31) + 1616, R(0));
    R(3) = R(31) + 1412;
    BL(0x80A93AE0u, hle_entry__9dBg_ctr_cFv);
    R(6) = RC_RO_3FA8;
    LFS(2, RC_RO_3FD4);
    LFS(1, RC_RO_3FD8);
    R(0) = 2;
    LFS(0, RC_RO_3FDC);
    R(4) = 0x80430000u;
    LFS(5, RC_RO_3FAC);
    R(5) = 0x80430000u;
    LFS(6, RC_RO_3FA8);
    R(3) = D_80429D20;
    LFS(3, RC_RO_3FB4);
    LFS(4, RC_RO_3FB0);
    STFS(R(31) + AC_SCALE_X, 2);
    STFS(R(31) + AC_SCALE_Y, 2);
    STFS(R(31) + AC_SCALE_Z, 2);
    STFS(R(31) + 208, 1);
    STFS(R(31) + 212, 0);
    STFS(R(31) + 216, 1);
    gm_set_u8(R(31) + 877, R(0));
    STFS(R(31) + 800, 6);
    STFS(R(31) + 804, 5);
    STFS(R(31) + 792, 4);
    STFS(R(31) + 796, 3);
    R(5) = gm_u32(D_8042A078);
    R(0) = gm_u32(D_80429D20);
    R(4) = gm_u32(R(5) + 0);
    R(5) = gm_u32(R(5) + 4);
    R(3) = gm_u32(D_80429D24);
    R(0) = R(4) &R(0);
    R(3) = R(5) &R(3);
    R(0) = R(3) | R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u16(R(31) + 1652, R(0));
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = RC_BSS_A830;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A93B84u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(0) = 1;
        gm_set_u16(R(31) + 1652, R(0));
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = RC_BSS_A870;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A93BACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = -1;
    gm_set_u8(R(31) + 1656, R(0));
    R(3) = 1;
}

/* 0x80A93BD0: execute (vtable + 0x20) - (gm_en_enemies.c, redcoin_execute_93bd0: daEnRedcoin_c execute: releases the Physics +1412, runs the state manager +916, checkZoneBoundaries(0), and when +1652 is set the Physics calc; returns 1) */
static void rc_execute(GM_CTX) {
    I2_FN(0x80A93BD0u);
    NV_R(31, R(3));
    R(3) = R(3) + 1412;
    BL(0x80A93BECu, hle_release__9dBg_ctr_cFv);
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A93C00u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80A93C0Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(0) = gm_u16(R(31) + 1652);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31) + 1412;
        BL(0x80A93C20u, hle_calc__9dBg_ctr_cFv);
    }
    R(3) = 1;
}

/* 0x80A93C40: draw (vtable + 0x2C) - (gm_en_enemies.c, redcoin_draw_93c40: daEnRedcoin_c draw: nothing while +1652 is 0 or the u16 +1648 is 2; else the matrix +124 from the position (raised by a constant) with rot.y taken from the shared s16 0x80429E82, rotations Y, X, Z, given to the model +1348 with the scale +1124.. and calcWorld, then its vfunc +20; returns 1) */
static void rc_draw(GM_CTX) {
    I2_FN(0x80A93C40u);
    gptr sp = gm_frame_sp;
    int skip_80A93C74 = 0;
    NV_R(31, R(3));
    R(0) = gm_u16(R(3) + 1652);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(3) + 1648);
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (!CR_BIT(ctx, 2)) skip_80A93C74 = 1;
    }
    if (!skip_80A93C74) {
        R(3) = 1;
        return;
    }
    LFS(0, R(3) + AC_POS_Z);
    R(6) = 0x80430000u;
    LFS(1, R(3) + AC_POS_Y);
    R(6) = D_80429E80;
    LFS(2, R(3) + AC_POS_X);
    R(4) = sp + 20;
    STFS(sp + 40, 2);
    R(5) = 1;
    R(0) = (uint32_t)gm_s16(D_80429E82);
    STFS(sp + 44, 1);
    STFS(sp + 48, 0);
    R(6) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
    gm_set_u16(sp + 20, R(6));
    R(6) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
    gm_set_u16(sp + 22, R(6));
    R(6) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    R(3) = sp + 40;
    gm_set_u16(sp + 24, R(6));
    gm_set_u16(sp + 22, R(0));
    BL(0x80A93CC4u, hle_fn_80064AF0);
    R(3) = 0x80AD0000u;
    LFS(0, sp + 44);
    LFS(2, RC_RO_3FDC);
    R(3) = R(31) + 124;
    LFS(3, sp + 48);
    FS(2, F(2) + F(0));
    LFS(1, sp + 40);
    BL(0x80A93CE4u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 22);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A93CF8u, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 20);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A93D0Cu, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A93D20u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80A93D2Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(2, R(31) + 1132);
    R(3) = R(31) + 1348;
    LFS(1, R(31) + 1128);
    R(4) = sp + 28;
    LFS(0, R(31) + 1124);
    STFS(sp + 28, 0);
    STFS(sp + 32, 1);
    STFS(sp + 36, 2);
    BL(0x80A93D50u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80A93D5Cu, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A93D70u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A93D90: doDelete (vtable + 0x14) - (gm_en_enemies.c, redcoin_do_delete_93d90: daEnRedcoin_c doDelete: releases the Physics +1412; returns 1) */
static void rc_doDelete(GM_CTX) {
    I2_FN(0x80A93D90u);
    R(3) = R(3) + 1412;
    BL(0x80A93DA4u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x80A93DC0: (by use) 1 virtual / pointer call */
static void rc_f3DC0(GM_CTX) {
    I2_FN(0x80A93DC0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1628);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(3) + 1652);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A93E08u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(3) + 0);
            gm_set_u8(R(30) + 1656, R(0));
            R(0) = gm_u8(R(31) + 908);
            cr_cmp_u(ctx, 0, R(0), 0x2u);
            if (!CR_BIT(ctx, 2)) {
                R(0) = 0;
                gm_set_u32(R(30) + 1696, R(0));
            } else {
                R(0) = 1;
                gm_set_u32(R(30) + 1696, R(0));
            }
        }
    }
}

/* 0x80A93E50: (by use) referenced from 0x80B05434 (a callback); 1 call to the row's own */
static void rc_callback_3E50(GM_CTX) {
    hle_fn_3_F0FF0(ctx, base); return;
}

/* 0x80A93E60: (by use) referenced from 0x80B05438 (a callback); 1 call to the row's own */
static void rc_callback_3E60(GM_CTX) {
    hle_fn_3_F0FF0(ctx, base); return;
}

/* 0x80A93E70: (by use) referenced from 0x80B0543C (a callback); 1 call to the row's own */
static void rc_callback_3E70(GM_CTX) {
    hle_fn_3_F0FF0(ctx, base); return;
}

/* 0x80A93E80: vf90 (vtable + 0x90) (dEn_c's slot: _vf90) */
static void rc_vf90(GM_CTX) {
    I2_FN(0x80A93E80u);
    NV_R(31, R(3));
    R(3) = R(4);
    R(12) = gm_u32(R(4) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A93EA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(3) = R(31);
    gm_set_u8(R(31) + 1656, R(0));
    BL(0x80A93EB8u, hle_fn_3_F1110);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80A93EC8u, hle_Delete__7fBase_cFv);
    }
    R(3) = 1;
}

/* 0x80A93EE0: (by use) calls fn_80060250, createEffect, fn_800B3510, CreateSmallScore, addScore, search ..; 1 call to the row's own; 1 virtual / pointer call */
static void rc_f3EE0(GM_CTX) {
    I2_FN(0x80A93EE0u);
    gptr sp = gm_frame_sp;
    NV_R(31, RC_RO_3FA0);
    NV_R(30, RC_BSS_A820);
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 1656);
    R(0) = (uint32_t)(int8_t)R(0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), -1);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(0);
        BL(0x80A93F28u, hle_fn_80060250);
        R(0) = gm_u32(R(29) + 1640);
        NV_R(28, 0x80430000u);
        R(4) = gm_u32(D_80429F10);
        R(3) = 0x80B00000u;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(2, RC_RO_3FDC);
        R(7) = R(4) + R(0);
        LFS(0, RC_RO_4000);
        R(6) = gm_u32(R(7) + 276);
        R(3) = RC_DATA_5440;
        R(5) = sp + 36;
        R(4) = 0;
        R(0) = R(6) + 1;
        gm_set_u32(R(7) + 276, R(0));
        R(6) = 0;
        R(7) = 0;
        LFS(1, R(29) + AC_POS_Y);
        LFS(3, R(29) + AC_POS_X);
        FS(1, F(2) + F(1));
        STFS(sp + 36, 3);
        STFS(sp + 40, 1);
        STFS(sp + 44, 0);
        BL(0x80A93F84u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        R(0) = gm_u32(R(29) + 1640);
        R(3) = gm_u32(D_80429F10);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(3) + R(0);
        R(0) = gm_u32(R(3) + 276);
        gm_set_u16(R(29) + 1654, R(0));
        R(0) = R(0) & 0xFFFFu;
        cr_cmp_u(ctx, 0, R(0), 0x8u);
        if (!CR_BIT(ctx, 0)) {
            R(0) = 8;
            gm_set_u16(R(29) + 1654, R(0));
        }
        LFS(2, R(29) + AC_POS_Y);
        LFS(0, RC_RO_4004);
        LFS(1, R(29) + AC_POS_Z);
        LFS(3, R(29) + AC_POS_X);
        FS(0, F(2) + F(0));
        STFS(sp + 24, 3);
        STFS(sp + 32, 1);
        STFS(sp + 28, 0);
        R(3) = gm_u16(R(29) + 1654);
        cr_cmp_u(ctx, 0, R(3), 0x8u);
        if (CR_BIT(ctx, 2)) {
            R(4) = gm_u8(R(29) + 1656);
            R(3) = sp + 24;
            R(4) = (uint32_t)(int8_t)R(4);
            BL(0x80A93FECu, fn_800B3510);
        } else {
            R(0) = R(3) - 1;
            R(5) = gm_u8(R(29) + 1656);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = RC_RO_3FE0;
            R(4) = gm_u32(R(3) + R(0));
            R(3) = sp + 24;
            R(5) = (uint32_t)(int8_t)R(5);
            R(6) = 0;
            BL(0x80A94014u, CreateSmallScore__8dGameComFRC7mVec3_ciib_800B3540);
        }
        R(4) = gm_u8(R(29) + 1656);
        R(3) = 100;
        R(4) = (uint32_t)(int8_t)R(4);
        BL(0x80A94024u, hle_addScore__9daPyMng_cFii);
        R(0) = gm_u32(R(29) + 1640);
        R(3) = 0x80430000u;
        R(3) = gm_u32(D_80429F10);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(3) + R(0);
        R(0) = gm_u32(R(3) + 276);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 8);
        if (!CR_BIT(ctx, 0)) {
            R(0) = 0;
            gm_set_u32(R(3) + 276, R(0));
        }
        R(0) = gm_u16(R(29) + 1654);
        cr_cmp_u(ctx, 0, R(0), 0x8u);
        if (CR_BIT(ctx, 2)) {
            R(4) = 0;
            gm_set_u32(R(29) + 1644, R(4));
            for (;;) {                                  /* (entered at its test) */
                R(3) = 495;
                BL(0x80A9408Cu, hle_search__7fBase_cF6ActorsP7fBase_c);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                R(4) = R(3);
                if (CR_BIT(ctx, 2)) break;
                GM_LOOP();
                R(5) = gm_u8(R(3) + 853);
                R(0) = gm_u8(R(29) + 853);
                cr_cmp_u(ctx, 0, R(5), R(0));
                if (!CR_BIT(ctx, 2)) { continue; }
                R(0) = gm_u32(R(3) + 4);
                R(0) = rotl32(R(0), 28) & 0x3u;
                gm_set_u32(R(29) + 1644, R(0));
                break;
            }
            R(3) = 0x80430000u;
            R(3) = gm_u32(D_80429FB0);
            BL(0x80A940A4u, OneofManySoundPlayers_800CE8C0);
            R(4) = 0x80430000u;
            R(3) = sp + 16;
            NV_R(28, gm_u32(D_80429D60));
            R(4) = R(29) + 172;
            BL(0x80A940B8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(28);
            R(5) = sp + 16;
            R(4) = 579;
            R(6) = 0;
            BL(0x80A940CCu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            R(0) = gm_u32(R(29) + 1696);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = gm_u8(R(29) + 1656);
                R(3) = (uint32_t)(int8_t)R(3);
                BL(0x80A940E4u, hle_getPlayer__9daPyMng_cFi);
            } else {
                R(3) = gm_u8(R(29) + 1656);
                R(3) = (uint32_t)(int8_t)R(3);
                BL(0x80A940F4u, hle_getYoshi__9daPyMng_cFi);
            }
            BL(0x80A940F8u, hle_fn_80058170);
            R(3) = R(29);
            BL(0x80A94100u, hle_fn_3_F14C0);
        } else {
            R(0) = gm_u8(RC_BSS_A93C);
            R(0) = (uint32_t)(int8_t)R(0);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(8) = RC_BSS_A920;
                R(10) = 572;
                R(9) = 573;
                R(7) = 574;
                R(6) = 575;
                R(5) = 576;
                R(4) = 577;
                R(3) = 578;
                R(0) = 1;
                gm_set_u32(RC_BSS_A920, R(10));
                gm_set_u32(RC_BSS_A924, R(9));
                gm_set_u32(RC_BSS_A928, R(7));
                gm_set_u32(RC_BSS_A92C, R(6));
                gm_set_u32(RC_BSS_A930, R(5));
                gm_set_u32(RC_BSS_A934, R(4));
                gm_set_u32(RC_BSS_A938, R(3));
                gm_set_u8(RC_BSS_A93C, R(0));
            }
            R(4) = gm_u16(R(29) + 1654);
            R(3) = 0x80430000u;
            NV_R(31, gm_u32(D_80429D60));
            R(5) = RC_BSS_A920;
            R(0) = R(4) - 1;
            R(3) = sp + 8;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(4) = R(29) + 172;
            NV_R(28, gm_u32(R(5) + R(0)));
            BL(0x80A9417Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(31);
            R(4) = R(28);
            R(5) = sp + 8;
            R(6) = 0;
            BL(0x80A94190u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        }
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(4) = RC_BSS_A8B0;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A941A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    } else {
        R(3) = R(3) + 1412;
        BL(0x80A941B8u, hle_entry__9dBg_ctr_cFv);
        R(3) = 0;
    }
}

/* 0x80A941E0: (gm_en_enemies.c, redcoin_model_setup_941e0: daEnRedcoin_c model setup: frame heap on +1316, "g3d/obj_coin.brres" from the archive "obj_coin" as +1344, the model "obj_coin_red" set up at +1348 (fn_80064BF0); the heap adjusted) */
static void rc_modelSetup(GM_CTX) {
    I2_FN(0x80A941E0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, RC_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80A9421Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = RC_DATA_5454;
    R(3) = gm_u32(D_8042A038);
    R(4) = RC_DATA_5468;
    R(3) = R(3) + 4;
    BL(0x80A94234u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(4) = RC_DATA_5474;
    BL(0x80A94244u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1348;
    R(4) = sp + 8;
    R(5) = R(30) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A94264u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1348;
    BL(0x80A9426Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1316;
    BL(0x80A94274u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A94290: (by use) calls getPlayer, testFlag; 1 virtual / pointer call */
static void rc_f4290(GM_CTX) {
    I2_FN(0x80A94290u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0);
    NV_R(28, 0x80AD0000u);
    NV_R(30, R(3));
    NV_R(29, 0);
    NV_R(25, R(31));
    NV_R(28, RC_RO_4008);
    NV_R(27, 1);
    NV_R(26, 0x80430000u);
    for (;;) {
        NV_R(24, R(30) + R(29));
        R(3) = R(31);
        gm_set_u32(R(24) + 1660, R(25));
        BL(0x80A942D4u, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(23, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(31) & 0xFFu;
            R(4) = gm_u8(D_80429CA8);
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(27) << s_; }
            R(0) = R(4) &R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 83;
                BL(0x80A942FCu, hle_testFlag__10daPlBase_cFi);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(23) + FB_VTABLE);
                    R(3) = R(23);
                    R(12) = gm_u32(R(12) + AC_SCALE_Y);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A94318u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        gm_set_u32(R(24) + 1660, R(27));
                        R(3) = gm_u32(R(23) + 4240);
                        R(0) = R(3) - 2;
                        cr_cmp_u(ctx, 0, R(0), 0x4u);
                        if (!CR_BIT(ctx, 1)) {
                            R(0) = 7;
                        } else {
                            R(0) = gm_u32(R(30) + 1644);
                            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                            R(0) = gm_u32(R(28) + R(0));
                        }
                        R(3) = R(30) + R(29);
                        gm_set_u32(R(3) + 1676, R(0));
                    }
                }
            }
        }
        NV_R(31, R(31) + 1);
        NV_R(29, R(29) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
}

/* 0x80A94380: (by use) calls getPlayer, testFlag, create; 1 virtual / pointer call */
static void rc_f4380(GM_CTX) {
    I2_FN(0x80A94380u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(30, RC_RO_4018);
    NV_R(28, R(3));
    LFS(31, RC_RO_3FD8);
    NV_R(26, 0);
    NV_R(27, 0);
    NV_R(31, 0x80430000u);
    NV_R(29, 0x80430000u);
    NV_R(30, 1);
    for (;;) {
        R(0) = gm_u32(R(28) + 1660);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(26);
            BL(0x80A943E0u, hle_getPlayer__9daPyMng_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(25, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(26) & 0xFFu;
                R(4) = gm_u8(D_80429CA8);
                { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(30) << s_; }
                R(0) = R(4) &R(0);
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 83;
                    BL(0x80A94408u, hle_testFlag__10daPlBase_cFi);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(12) = gm_u32(R(25) + FB_VTABLE);
                        R(3) = R(25);
                        R(12) = gm_u32(R(12) + AC_SCALE_Y);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80A94424u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = gm_u32(D_80429E00);
                            R(0) = R(27) | 0x2080u;
                            LFS(0, R(25) + AC_POS_Z);
                            R(5) = sp + 8;
                            LFS(3, R(3) + 60);
                            R(3) = 60;
                            LFS(1, R(25) + AC_POS_Y);
                            R(6) = 0;
                            LFS(2, R(25) + AC_POS_X);
                            FS(3, F(30) + F(3));
                            STFS(sp + 8, 2);
                            R(7) = 0;
                            STFS(sp + 12, 3);
                            STFS(sp + 16, 31);
                            R(4) = gm_u32(R(28) + 1676);
                            STFS(sp + 20, 2);
                            R(4) = R(4) | R(0);
                            STFS(sp + 24, 1);
                            STFS(sp + 28, 0);
                            BL(0x80A9447Cu, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
                        }
                    }
                }
            }
        }
        NV_R(26, R(26) + 1);
        NV_R(27, R(27) + 0x10000u);
        cr_cmp_s(ctx, 0, (int32_t)R(26), 4);
        NV_R(28, R(28) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 64;
}

/* 0x80A944C0: initializeState_Wait (daEnRedcoin_c::StateID_Wait) - (gm_en_enemies.c, redcoin_state_wait_init_944c0: daEnRedcoin_c StateID_Wait initialise: empty) */
static void rc_initializeState_Wait(GM_CTX) {
}

/* 0x80A944D0: finalizeState_Wait (daEnRedcoin_c::StateID_Wait) */
static void rc_finalizeState_Wait(GM_CTX) {
}

/* 0x80A944E0: executeState_Wait (daEnRedcoin_c::StateID_Wait) - (gm_en_enemies.c, redcoin_state_wait_exec_944e0: daEnRedcoin_c StateID_Wait execute: counts the byte +1692 down, at 1 clearing the word +276 of the entry +1640 of the array the global 0x80429F10 points to; when the 64-bit mask +856 shares a bit with the one the global 0x8042A078 points to, +1652 = 1 and the state Move 0x80B1A870 (a tail call)) */
static void rc_executeState_Wait(GM_CTX) {
    R(4) = gm_u8(R(3) + 1692);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u8(R(3) + 1692, R(0));
    }
    R(0) = gm_u8(R(3) + 1692);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 1640);
        R(4) = 0x80430000u;
        R(4) = gm_u32(D_80429F10);
        R(5) = 0;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = R(4) + R(0);
        gm_set_u32(R(4) + 276, R(5));
    }
    R(4) = 0x80430000u;
    R(0) = gm_u32(R(3) + 856);
    R(6) = gm_u32(D_8042A078);
    R(4) = gm_u32(R(3) + 860);
    R(5) = gm_u32(R(6) + 0);
    R(6) = gm_u32(R(6) + 4);
    R(0) = R(5) &R(0);
    R(4) = R(6) &R(4);
    R(0) = R(4) | R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) return;
    R(0) = 1;
    gm_set_u16(R(3) + 1652, R(0));
    R(4) = 0x80B20000u;
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = RC_BSS_A870;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A94564: (by use) no calls */
static void rc_f4564(GM_CTX) {
}

/* 0x80A94570: initializeState_Move (daEnRedcoin_c::StateID_Move) */
static void rc_initializeState_Move(GM_CTX) {
}

/* 0x80A94580: finalizeState_Move (daEnRedcoin_c::StateID_Move) */
static void rc_finalizeState_Move(GM_CTX) {
}

/* 0x80A94590: executeState_Move (daEnRedcoin_c::StateID_Move) */
static void rc_executeState_Move(GM_CTX) {
    I2_FN(0x80A94590u);
    NV_R(31, R(3));
    BL(0x80A945A8u, hle_fn_3_F1110);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        R(0) = gm_u32(R(31) + 856);
        R(5) = gm_u32(D_8042A078);
        R(3) = gm_u32(R(31) + 860);
        R(4) = gm_u32(R(5) + 0);
        R(5) = gm_u32(R(5) + 4);
        R(0) = R(4) &R(0);
        R(3) = R(5) &R(3);
        R(0) = R(3) | R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = 4;
            R(0) = 0;
            gm_set_u8(R(31) + 1692, R(3));
            R(4) = 0x80B20000u;
            R(3) = R(31);
            gm_set_u16(R(31) + 1652, R(0));
            R(4) = RC_BSS_A830;
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A94604u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A94620: initializeState_GetDemo (daEnRedcoin_c::StateID_GetDemo) */
static void rc_initializeState_GetDemo(GM_CTX) {
    R(5) = 0x80AD0000u;
    R(0) = 0;
    R(5) = RC_RO_3FA0;
    gm_set_u16(R(3) + 1648, R(0));
    R(4) = RC_RO_3FB8;
    LFS(2, RC_RO_401C);
    LFS(1, RC_RO_4020);
    LFS(0, RC_RO_4024);
    LFS(5, RC_RO_3FBC);
    LFS(6, RC_RO_3FB8);
    LFS(3, RC_RO_3FC4);
    LFS(4, RC_RO_3FC0);
    gm_set_u16(R(3) + 1650, R(0));
    gm_set_u8(R(3) + 1693, R(0));
    gm_set_u8(R(3) + 1694, R(0));
    STFS(R(3) + 248, 2);
    STFS(R(3) + 276, 1);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + 800, 6);
    STFS(R(3) + 804, 5);
    STFS(R(3) + 792, 4);
    STFS(R(3) + 796, 3);
}

/* 0x80A94680: finalizeState_GetDemo (daEnRedcoin_c::StateID_GetDemo) */
static void rc_finalizeState_GetDemo(GM_CTX) {
}

/* 0x80A94690: executeState_GetDemo (daEnRedcoin_c::StateID_GetDemo) */
static void rc_executeState_GetDemo(GM_CTX) {
    I2_FN(0x80A94690u);
    NV_R(31, R(3));
    R(0) = gm_u16(R(3) + 1648);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        BL(0x80A946BCu, hle_HandleYSpeed);
        R(3) = R(31);
        BL(0x80A946C4u, hle_doSpriteMovement);
        R(3) = 0x80AD0000u;
        LFS(1, R(31) + AC_SPEED_Y);
        LFS(0, RC_RO_4028);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            R(3) = 8;
            R(0) = 1;
            gm_set_u16(R(31) + 1650, R(3));
            gm_set_u16(R(31) + 1648, R(0));
        }
    } else {
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 2)) {
            R(4) = gm_u16(R(3) + 1650);
            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(4) - 1;
                gm_set_u16(R(3) + 1650, R(0));
            }
            R(0) = gm_u16(R(3) + 1650);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u16(R(3) + 1654);
                cr_cmp_u(ctx, 0, R(0), 0x8u);
                if (CR_BIT(ctx, 2)) {
                    NV_R(29, 0x80430000u);
                    R(0) = gm_u32(R(3) + 856);
                    R(7) = gm_u32(D_8042A078);
                    R(3) = gm_u32(R(3) + 860);
                    R(4) = gm_u32(R(7) + 0);
                    R(6) = gm_u32(R(7) + 4);
                    R(5) = R(4) &R(0);
                    R(6) = R(6) &R(3);
                    R(0) = R(6) | R(5);
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = R(7);
                        BL(0x80A94754u, findLowestFlagInSet__10dFlagMgr_cFUiUl_800E4470);
                        R(5) = R(3) & 0xFFu;
                        NV_R(30, R(3));
                        cr_cmp_u(ctx, 0, R(5), 0xFFu);
                        if (!CR_BIT(ctx, 2)) {
                            NV_R(29, gm_u32(D_8042A078));
                            R(4) = 1;
                            R(3) = 0;
                            BL(0x80A94774u, hle___shl2i);
                            R(6) = ~(R(3) | R(3));
                            R(5) = gm_u32(R(29) + 0);
                            R(7) = ~(R(4) | R(4));
                            R(3) = gm_u32(R(29) + 4);
                            R(0) = rotl32(R(30), 2) & 0x3FCu;
                            R(4) = R(5) &R(6);
                            R(3) = R(3) &R(7);
                            gm_set_u32(R(29) + 4, R(3));
                            R(3) = R(29) + R(0);
                            R(0) = 0;
                            gm_set_u32(R(29) + 0, R(4));
                            gm_set_u32(R(3) + 1160, R(0));
                        }
                    }
                    R(3) = 2;
                    R(0) = 20;
                    gm_set_u16(R(31) + 1648, R(3));
                    gm_set_u16(R(31) + 1650, R(0));
                } else {
                    R(3) = R(31);
                    BL(0x80A947C0u, hle_Delete__7fBase_cFv);
                }
            }
        } else {
            R(4) = gm_u16(R(3) + 1650);
            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(4) - 1;
                gm_set_u16(R(3) + 1650, R(0));
            }
            R(0) = gm_u16(R(3) + 1650);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = 0x80430000u;
                R(4) = 186;
                R(3) = gm_u32(D_8042A488);
                R(5) = 1;
                BL(0x80A947F8u, hle_startSystemSe__11SndAudioMgrFUiUl);
                R(3) = R(31);
                BL(0x80A94800u, hle_fn_3_F15B0);
                R(3) = R(31);
                BL(0x80A94808u, hle_Delete__7fBase_cFv);
            }
        }
    }
}

/* 0x80A94830: initializeState_EatOut (vtable + 0x1E4) */
static void rc_initializeState_EatOut(GM_CTX) {
    hle_Delete__7fBase_cFv(ctx, base); return;
}

/* 0x80A94840: finalizeState_EatOut (vtable + 0x1EC) */
static void rc_finalizeState_EatOut(GM_CTX) {
}

/* 0x80A94850: executeState_EatOut (vtable + 0x1E8) */
static void rc_executeState_EatOut(GM_CTX) {
}

/* 0x80A94860: dtor (vtable + 0x48) - (gm_en_enemies.c, redcoin_dtor_94860: daEnRedcoin_c destructor: the Physics +1412 (dBg_ctr_c), model +1348 and heap allocator +1316 destroyed, then dEn_c's destructor; freed when r4 > 0; returns this) */
static void rc_dtor(GM_CTX) {
    I2_FN(0x80A94860u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1412;
        BL(0x80A94890u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x80A9489Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80A948A8u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80A948B4u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A948C4u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80A948E0: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, redcoin_static_init_948e0: static initialiser of daEnRedcoin_c: its state objects Wait 0x80B1A830, Move 0x80B1A870, GetDemo 0x80B1A8B0, EatOut 0x80B1A8F0 (vtable 0x80B05810, functions from 0x80B05708), each named (0x80B05798..) and registered for destruction with 0x80A94C50; then the four floats of the Physics info 0x80B05424 from two constants) */
static void rc_staticInit(GM_CTX) {
    I2_FN(0x80A948E0u);
    gptr sp = gm_frame_sp;
    NV_R(28, 0x80B00000u);
    NV_R(29, 0x80B20000u);
    NV_R(28, RC_PROFILE);
    R(3) = RC_PTMF;
    NV_R(27, gm_u32(RC_PTMF));
    R(6) = RC_PTMF + 12;
    R(5) = RC_PTMF + 24;
    R(12) = gm_u32(RC_PTMF + 4);
    NV_R(29, RC_BSS_A820);
    R(11) = gm_u32(RC_PTMF + 8);
    R(4) = RC_STR_WAIT;
    R(10) = gm_u32(RC_PTMF + 12);
    R(3) = RC_BSS_A830;
    R(9) = gm_u32(RC_PTMF + 16);
    R(8) = gm_u32(RC_PTMF + 20);
    R(7) = gm_u32(RC_PTMF + 24);
    R(6) = gm_u32(RC_PTMF + 28);
    R(0) = gm_u32(RC_PTMF + 32);
    gm_set_u32(sp + 132, R(27));
    gm_set_u32(sp + 136, R(12));
    gm_set_u32(sp + 140, R(11));
    gm_set_u32(sp + 144, R(10));
    gm_set_u32(sp + 148, R(9));
    gm_set_u32(sp + 152, R(8));
    gm_set_u32(sp + 156, R(7));
    gm_set_u32(sp + 160, R(6));
    gm_set_u32(sp + 164, R(0));
    BL(0x80A94964u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B00000u);
    R(3) = RC_BSS_A830;
    NV_R(27, gm_u32(sp + 156));
    NV_R(30, RC_DATA_5810);
    R(12) = gm_u32(sp + 160);
    NV_R(31, 0x80A90000u);
    R(11) = gm_u32(sp + 164);
    R(4) = D_80A94C50;
    R(10) = gm_u32(sp + 144);
    R(5) = RC_BSS_A820;
    R(9) = gm_u32(sp + 148);
    R(8) = gm_u32(sp + 152);
    R(7) = gm_u32(sp + 132);
    R(6) = gm_u32(sp + 136);
    R(0) = gm_u32(sp + 140);
    gm_set_u32(RC_BSS_A830, R(30));
    gm_set_u32(RC_BSS_A83C, R(27));
    gm_set_u32(RC_BSS_A840, R(12));
    gm_set_u32(RC_BSS_A844, R(11));
    gm_set_u32(RC_BSS_A848, R(10));
    gm_set_u32(RC_BSS_A84C, R(9));
    gm_set_u32(RC_BSS_A850, R(8));
    gm_set_u32(RC_BSS_A854, R(7));
    gm_set_u32(RC_BSS_A858, R(6));
    gm_set_u32(RC_BSS_A85C, R(0));
    BL(0x80A949CCu, __register_global_object_809A2E40);
    R(3) = RC_PTMF + 36;
    R(6) = RC_PTMF + 48;
    R(5) = RC_PTMF + 60;
    NV_R(27, gm_u32(RC_PTMF + 36));
    R(12) = gm_u32(RC_PTMF + 40);
    R(4) = RC_STR_MOVE;
    R(11) = gm_u32(RC_PTMF + 44);
    R(3) = RC_BSS_A870;
    R(10) = gm_u32(RC_PTMF + 48);
    R(9) = gm_u32(RC_PTMF + 52);
    R(8) = gm_u32(RC_PTMF + 56);
    R(7) = gm_u32(RC_PTMF + 60);
    R(6) = gm_u32(RC_PTMF + 64);
    R(0) = gm_u32(RC_PTMF + 68);
    gm_set_u32(sp + 96, R(27));
    gm_set_u32(sp + 100, R(12));
    gm_set_u32(sp + 104, R(11));
    gm_set_u32(sp + 108, R(10));
    gm_set_u32(sp + 112, R(9));
    gm_set_u32(sp + 116, R(8));
    gm_set_u32(sp + 120, R(7));
    gm_set_u32(sp + 124, R(6));
    gm_set_u32(sp + 128, R(0));
    BL(0x80A94A2Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = RC_BSS_A870;
    NV_R(27, gm_u32(sp + 120));
    R(12) = gm_u32(sp + 124);
    R(4) = D_80A94C50;
    R(11) = gm_u32(sp + 128);
    R(5) = RC_BSS_A860;
    R(10) = gm_u32(sp + 108);
    R(9) = gm_u32(sp + 112);
    R(8) = gm_u32(sp + 116);
    R(7) = gm_u32(sp + 96);
    R(6) = gm_u32(sp + 100);
    R(0) = gm_u32(sp + 104);
    gm_set_u32(RC_BSS_A870, R(30));
    gm_set_u32(RC_BSS_A87C, R(27));
    gm_set_u32(RC_BSS_A880, R(12));
    gm_set_u32(RC_BSS_A884, R(11));
    gm_set_u32(RC_BSS_A888, R(10));
    gm_set_u32(RC_BSS_A88C, R(9));
    gm_set_u32(RC_BSS_A890, R(8));
    gm_set_u32(RC_BSS_A894, R(7));
    gm_set_u32(RC_BSS_A898, R(6));
    gm_set_u32(RC_BSS_A89C, R(0));
    BL(0x80A94A88u, __register_global_object_809A2E40);
    R(3) = RC_PTMF + 72;
    R(6) = RC_PTMF + 84;
    R(5) = RC_PTMF + 96;
    NV_R(27, gm_u32(RC_PTMF + 72));
    R(12) = gm_u32(RC_PTMF + 76);
    R(4) = RC_STR_GETDEMO;
    R(11) = gm_u32(RC_PTMF + 80);
    R(3) = RC_BSS_A8B0;
    R(10) = gm_u32(RC_PTMF + 84);
    R(9) = gm_u32(RC_PTMF + 88);
    R(8) = gm_u32(RC_PTMF + 92);
    R(7) = gm_u32(RC_PTMF + 96);
    R(6) = gm_u32(RC_PTMF + 100);
    R(0) = gm_u32(RC_PTMF + 104);
    gm_set_u32(sp + 60, R(27));
    gm_set_u32(sp + 64, R(12));
    gm_set_u32(sp + 68, R(11));
    gm_set_u32(sp + 72, R(10));
    gm_set_u32(sp + 76, R(9));
    gm_set_u32(sp + 80, R(8));
    gm_set_u32(sp + 84, R(7));
    gm_set_u32(sp + 88, R(6));
    gm_set_u32(sp + 92, R(0));
    BL(0x80A94AE8u, hle___ct__12dStateBase_cFPCc);
    R(3) = RC_BSS_A8B0;
    NV_R(27, gm_u32(sp + 84));
    R(12) = gm_u32(sp + 88);
    R(4) = D_80A94C50;
    R(11) = gm_u32(sp + 92);
    R(5) = RC_BSS_A8A0;
    R(10) = gm_u32(sp + 72);
    R(9) = gm_u32(sp + 76);
    R(8) = gm_u32(sp + 80);
    R(7) = gm_u32(sp + 60);
    R(6) = gm_u32(sp + 64);
    R(0) = gm_u32(sp + 68);
    gm_set_u32(RC_BSS_A8B0, R(30));
    gm_set_u32(RC_BSS_A8BC, R(27));
    gm_set_u32(RC_BSS_A8C0, R(12));
    gm_set_u32(RC_BSS_A8C4, R(11));
    gm_set_u32(RC_BSS_A8C8, R(10));
    gm_set_u32(RC_BSS_A8CC, R(9));
    gm_set_u32(RC_BSS_A8D0, R(8));
    gm_set_u32(RC_BSS_A8D4, R(7));
    gm_set_u32(RC_BSS_A8D8, R(6));
    gm_set_u32(RC_BSS_A8DC, R(0));
    BL(0x80A94B44u, __register_global_object_809A2E40);
    R(3) = RC_DATA_5774;
    R(6) = RC_DATA_5780;
    R(5) = RC_DATA_578C;
    NV_R(27, gm_u32(RC_DATA_5774));
    R(12) = gm_u32(RC_DATA_5778);
    R(4) = RC_STR_EATOUT;
    R(11) = gm_u32(RC_DATA_577C);
    R(3) = RC_BSS_A8F0;
    R(10) = gm_u32(RC_DATA_5780);
    R(9) = gm_u32(RC_DATA_5784);
    R(8) = gm_u32(RC_DATA_5788);
    R(7) = gm_u32(RC_DATA_578C);
    R(6) = gm_u32(RC_DATA_5790);
    R(0) = gm_u32(RC_DATA_5794);
    gm_set_u32(sp + 24, R(27));
    gm_set_u32(sp + 28, R(12));
    gm_set_u32(sp + 32, R(11));
    gm_set_u32(sp + 36, R(10));
    gm_set_u32(sp + 40, R(9));
    gm_set_u32(sp + 44, R(8));
    gm_set_u32(sp + 48, R(7));
    gm_set_u32(sp + 52, R(6));
    gm_set_u32(sp + 56, R(0));
    BL(0x80A94BA4u, hle___ct__12dStateBase_cFPCc);
    R(3) = RC_BSS_A8F0;
    NV_R(27, gm_u32(sp + 48));
    R(12) = gm_u32(sp + 52);
    R(4) = D_80A94C50;
    R(11) = gm_u32(sp + 56);
    R(5) = RC_BSS_A8E0;
    R(10) = gm_u32(sp + 36);
    R(9) = gm_u32(sp + 40);
    R(8) = gm_u32(sp + 44);
    R(7) = gm_u32(sp + 24);
    R(6) = gm_u32(sp + 28);
    R(0) = gm_u32(sp + 32);
    gm_set_u32(RC_BSS_A8F0, R(30));
    gm_set_u32(RC_BSS_A8FC, R(27));
    gm_set_u32(RC_BSS_A900, R(12));
    gm_set_u32(RC_BSS_A904, R(11));
    gm_set_u32(RC_BSS_A908, R(10));
    gm_set_u32(RC_BSS_A90C, R(9));
    gm_set_u32(RC_BSS_A910, R(8));
    gm_set_u32(RC_BSS_A914, R(7));
    gm_set_u32(RC_BSS_A918, R(6));
    gm_set_u32(RC_BSS_A91C, R(0));
    BL(0x80A94C00u, __register_global_object_809A2E40);
    R(3) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(1, RC_RO_402C);
    R(3) = RC_DATA_5424;
    LFS(0, RC_RO_3FDC);
    STFS(RC_DATA_5424, 1);
    STFS(RC_DATA_5428, 0);
    STFS(RC_DATA_542C, 0);
    STFS(RC_DATA_5430, 1);
    STFS(sp + 16, 1);
    STFS(sp + 20, 0);
    STFS(sp + 8, 0);
    STFS(sp + 12, 1);
    R(11) = sp + 192;
}

/* ================================================================== daEnRemoconCannon_c (rmc, linked 0x80A94DD0-0x80A97A4F) */

/* 0x80A94DD0: the profile's build (EN_REMOCON_CANNON): new daEnRemoconCannon_c, its constructor inlined */
static void rmc_build(GM_CTX) {
    I2_FN(0x80A94DD0u);
    gptr sp = gm_frame_sp;
    R(3) = 2912;
    BL(0x80A94DECu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(27, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A94DFCu, hle___ct__5dEn_cFv);
        R(4) = 0x80B00000u;
        R(3) = R(27) + 1316;
        R(4) = RMC_VTABLE;
        gm_set_u32(R(27) + FB_VTABLE, R(4));
        BL(0x80A94E10u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(28, 0);
        gm_set_u32(R(27) + 1344, R(28));
        R(3) = R(27) + 1348;
        BL(0x80A94E20u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, 0x80330000u);
        R(3) = R(27) + 1424;
        NV_R(29, D_803295D8);
        gm_set_u32(R(27) + 1412, R(29));
        gm_set_u32(R(27) + 1416, R(28));
        gm_set_u32(R(27) + 1420, R(28));
        BL(0x80A94E3Cu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329518;
        gm_set_u32(R(27) + 1412, R(3));
        R(3) = R(27) + 1456;
        gm_set_u32(R(27) + 1452, R(28));
        BL(0x80A94E54u, hle___ct__9dBg_ctr_cFv);
        R(3) = R(27) + 1684;
        BL(0x80A94E5Cu, hle___ct__9dBg_ctr_cFv);
        gm_set_u16(R(27) + 1956, R(28));
        R(3) = R(27) + 1984;
        gm_set_u32(R(27) + 1980, R(28));
        BL(0x80A94E6Cu, hle___ct__Q23m3d5mdl_cFv);
        NV_R(31, R(27) + 2048);
        R(3) = R(31);
        BL(0x80A94E78u, hle___ct__Q23m3d6fanm_cFv);
        NV_R(30, 0x80AD0000u);
        NV_R(26, R(27) + 2108);
        NV_R(30, RMC_DATA_5DC0);
        gm_set_u32(R(31) + 0, R(30));
        R(3) = R(26) + 12;
        gm_set_u32(R(27) + 2104, R(28));
        gm_set_u32(R(27) + 2108, R(29));
        gm_set_u32(R(27) + 2112, R(28));
        gm_set_u32(R(27) + 2116, R(28));
        BL(0x80A94EA0u, hle___ct__12mAllocator_cFv);
        NV_R(31, 0x80330000u);
        R(4) = 0x80B00000u;
        NV_R(31, D_80329548);
        gm_set_u32(R(26) + 0, R(31));
        R(4) = RMC_DATA_5C18;
        R(3) = R(27) + 2212;
        gm_set_u32(R(26) + 40, R(28));
        gm_set_u32(R(27) + 2188, R(4));
        gm_set_u32(R(27) + 2192, R(27));
        gm_set_u32(R(27) + 2196, R(28));
        gm_set_u32(R(27) + 2200, R(29));
        gm_set_u32(R(27) + 2204, R(28));
        gm_set_u32(R(27) + 2208, R(28));
        BL(0x80A94ED8u, hle___ct__12mAllocator_cFv);
        gm_set_u32(R(27) + 2200, R(31));
        NV_R(29, R(27) + 2244);
        R(3) = R(29);
        gm_set_u32(R(27) + 2240, R(28));
        BL(0x80A94EECu, hle___ct__Q23m3d6fanm_cFv);
        R(4) = 0x80A90000u;
        R(5) = 0x809B0000u;
        gm_set_u32(R(29) + 0, R(30));
        R(3) = R(27) + 2300;
        R(4) = D_80A94F70;
        R(5) = D_809A8AD0;
        R(6) = 296;
        R(7) = 2;
        BL(0x80A94F10u, __construct_array_802DC9A0);
    }
    R(3) = R(27);
    R(11) = sp + 32;
}

/* 0x80A94F30: (by use) calls __dl */
static void rmc_f4F30(GM_CTX) {
    I2_FN(0x80A94F30u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 1)) {
            BL(0x80A94F58u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80A94F70: (by use) calls __ct__Q23EGG6EffectFv */
static void rmc_f4F70(GM_CTX) {
    I2_FN(0x80A94F70u);
    NV_R(31, R(3));
    BL(0x80A94F88u, hle___ct__Q23EGG6EffectFv);
    R(3) = 0x80330000u;
    R(0) = 0;
    R(3) = D_80329958;
    gm_set_u32(R(31) + 0, R(3));
    R(3) = R(31);
    gm_set_u32(R(31) + 276, R(0));
    gm_set_u32(R(31) + 280, R(0));
    gm_set_u8(R(31) + 284, R(0));
    gm_set_u8(R(31) + 285, R(0));
    gm_set_u32(R(31) + 288, R(0));
    gm_set_u32(R(31) + 292, R(0));
}

/* 0x80A94FD0: (by use) calls _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc .. */
static void rmc_f4FD0(GM_CTX) {
    I2_FN(0x80A94FD0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80430000u;
    NV_R(30, RMC_PROFILE);
    NV_R(29, R(4));
    R(4) = RMC_DATA_5870;
    NV_R(28, R(3));
    R(6) = gm_u32(D_8042A038);
    R(5) = RMC_DATA_5854;
    R(3) = R(6) + 4;
    BL(0x80A95014u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 0, R(3));
    R(3) = R(28);
    R(4) = RMC_DATA_5880;
    BL(0x80A95024u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(31, R(3));
    R(5) = R(29);
    R(3) = R(28) + 4;
    R(4) = sp + 24;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A95048u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28);
    R(4) = RMC_DATA_5898;
    BL(0x80A95054u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    R(6) = R(29);
    R(3) = R(28) + 68;
    R(4) = sp + 20;
    gm_set_u32(sp + 20, R(31));
    R(5) = sp + 16;
    R(7) = 0;
    BL(0x80A95074u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(28);
    R(4) = RMC_DATA_5880;
    BL(0x80A95080u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(28) + 124, R(3));
    R(6) = R(29);
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 128;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(31));
    BL(0x80A950A8u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(3) = 0x80AD0000u;
    LFS(0, RMC_RO_407C);
    STFS(R(28) + 192, 0);
    STFS(R(28) + 196, 0);
    STFS(R(28) + 200, 0);
}

/* 0x80A950E0: (by use) calls getPlayer, setEntryByte34__Q23m3d11anmTexPat_cFUci, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setFrameForEntry__Q23m3d11anmTexPat_cFfi, setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. */
static void rmc_f50E0(GM_CTX) {
    I2_FN(0x80A950E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, RMC_RO_4058);
    NV_R(30, R(3));
    R(3) = R(4);
    BL(0x80A95110u, hle_getPlayer__9daPyMng_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    LFS(31, RMC_RO_4080);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 5332);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
            if (CR_BIT(ctx, 2)) {
                LFS(31, RMC_RO_407C);
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
                if (CR_BIT(ctx, 2)) {
                    LFS(31, RMC_RO_4084);
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
                    if (CR_BIT(ctx, 2)) {
                        LFS(31, RMC_RO_4088);
                    }
                }
            }
        }
        R(3) = R(30) + 128;
        R(4) = 1;
        R(5) = 0;
        BL(0x80A9516Cu, hle_setEntryByte34__Q23m3d11anmTexPat_cFUci);
        LFS(1, RMC_RO_4080);
        R(3) = R(30) + 4;
        R(4) = R(30) + 128;
        BL(0x80A9517Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        FU(1) = FU(31);
        R(3) = R(30) + 128;
        R(4) = 0;
        BL(0x80A9518Cu, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
        LFS(1, RMC_RO_4080);
        R(3) = R(30) + 128;
        R(4) = 0;
        BL(0x80A9519Cu, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    }
    R(4) = 0x80B00000u;
    R(3) = R(30);
    R(4) = RMC_DATA_58A4;
    BL(0x80A951ACu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 68;
    R(4) = R(30) + 4;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80A951C4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, RMC_RO_407C);
    R(3) = R(30) + 68;
    BL(0x80A951D0u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, RMC_RO_4080);
    R(3) = R(30) + 4;
    R(4) = R(30) + 68;
    BL(0x80A951E0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
}

/* 0x80A95200: (by use) calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, setUpdateRate__Q23m3d6banm_cFf, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf */
static void rmc_f5200(GM_CTX) {
    I2_FN(0x80A95200u);
    gptr sp = gm_frame_sp;
    R(4) = RMC_DATA_5898;
    NV_R(30, R(3));
    BL(0x80A95224u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 68;
    R(4) = R(30) + 4;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80A9523Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80AD0000u);
    R(3) = R(30) + 68;
    LFS(1, RMC_RO_407C);
    BL(0x80A9524Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, RMC_RO_407C);
    R(3) = R(30) + 4;
    R(4) = R(30) + 68;
    BL(0x80A9525Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
}

/* 0x80A95280: (by use) calls fn_80064AF0, PSMTXTrans, applyRotationY, applyRotationX, applyRotationZ, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; 2 virtual / pointer calls */
static void rmc_f5280(GM_CTX) {
    I2_FN(0x80A95280u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 4);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 4;
    { ctx->lr = 0x80A952A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(31) + AC_POS_Z);
    R(3) = sp + 28;
    LFS(1, R(31) + AC_POS_Y);
    R(4) = sp + 20;
    LFS(2, R(31) + AC_POS_X);
    R(5) = 1;
    STFS(sp + 28, 2);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    R(0) = (uint32_t)gm_s16(R(31) + 184);
    gm_set_u16(sp + 20, R(0));
    R(0) = (uint32_t)gm_s16(R(31) + 186);
    gm_set_u16(sp + 22, R(0));
    R(0) = (uint32_t)gm_s16(R(31) + 188);
    gm_set_u16(sp + 24, R(0));
    BL(0x80A952E8u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = sp + 40;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80A952FCu, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 22);
    R(3) = sp + 40;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A95310u, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 20);
    R(3) = sp + 40;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A95324u, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 24);
    R(3) = sp + 40;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A95338u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 4;
    R(4) = sp + 40;
    BL(0x80A95344u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 4;
    R(4) = R(31) + 192;
    BL(0x80A95350u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 4;
    R(4) = 0;
    BL(0x80A9535Cu, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 4);
    R(3) = R(31) + 4;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A95370u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A95390: create (vtable + 0x8) */
static void rmc_create(GM_CTX) {
    I2_FN(0x80A95390u);
    NV_R(31, RMC_RO_4058);
    NV_R(30, R(3));
    BL(0x80A953B4u, hle_fn_3_F2720);
    R(6) = 0x80430000u;
    R(5) = 0x80430000u;
    LFS(6, RMC_RO_407C);
    R(3) = R(30) + 1348;
    LFS(5, RMC_RO_4080);
    R(4) = R(30) + 2188;
    LFS(4, RMC_RO_408C);
    LFS(3, RMC_RO_4090);
    LFS(2, RMC_RO_4094);
    LFS(1, D_8042BB08);
    LFS(0, D_8042BB0C);
    STFS(R(30) + AC_SCALE_X, 6);
    STFS(R(30) + AC_SCALE_Y, 6);
    STFS(R(30) + AC_SCALE_Z, 6);
    STFS(R(30) + 800, 5);
    STFS(R(30) + 804, 4);
    STFS(R(30) + 792, 3);
    STFS(R(30) + 796, 2);
    STFS(R(30) + 808, 1);
    STFS(R(30) + 812, 0);
    BL(0x80A95408u, hle_fn_8016A000);
    LFS(0, RMC_RO_4080);
    R(5) = 0x80A90000u;
    LFS(3, RMC_RO_4098);
    R(4) = R(30);
    STFS(R(30) + 208, 0);
    R(3) = R(30) + 1456;
    LFS(1, RMC_RO_409C);
    R(5) = D_80A96630;
    STFS(R(30) + 212, 3);
    R(6) = 0;
    LFS(2, RMC_RO_4094);
    R(7) = 0;
    STFS(R(30) + 216, 0);
    R(8) = 1;
    LFS(4, RMC_RO_40A0);
    R(9) = 0;
    R(10) = 0;
    BL(0x80A95450u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    R(3) = R(30) + 1456;
    R(4) = R(30) + 1960;
    BL(0x80A9545Cu, hle_setPtrToRotation__7PhysicsFPs);
    R(3) = R(30) + 1456;
    BL(0x80A95464u, hle_entry__9dBg_ctr_cFv);
    LFS(2, RMC_RO_4098);
    R(4) = R(30);
    LFS(1, RMC_RO_409C);
    R(3) = R(30) + 1684;
    FU(3) = FU(2);
    LFS(4, RMC_RO_4080);
    R(5) = 0;
    R(6) = 0;
    R(7) = 0;
    R(8) = 1;
    R(9) = 0;
    R(10) = 0;
    BL(0x80A95498u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    R(3) = R(30) + 1684;
    BL(0x80A954A0u, hle_entry__9dBg_ctr_cFv);
    R(0) = -1;
    gm_set_u32(R(30) + 2900, R(0));
    R(4) = 0x80B20000u;
    R(3) = R(30);
    gm_set_u32(R(30) + 2904, R(0));
    R(4) = RMC_BSS_A950;
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A954C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A954F0: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; 1 call to the row's own; 1 virtual / pointer call */
static void rmc_f54F0(GM_CTX) {
    I2_FN(0x80A954F0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, RMC_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80A95530u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = RMC_DATA_5854;
    R(3) = gm_u32(D_8042A038);
    R(4) = RMC_DATA_5870;
    R(3) = R(3) + 4;
    BL(0x80A95548u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = RMC_DATA_5870;
    BL(0x80A95558u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 8;
    R(5) = R(29) + 1316;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A9557Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x80A95584u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1344;
    R(4) = RMC_DATA_58B0;
    BL(0x80A95590u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    R(3) = R(29) + 2244;
    R(4) = sp + 28;
    R(5) = sp + 24;
    gm_set_u32(sp + 28, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80A955B0u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1344;
    R(4) = RMC_DATA_5870;
    BL(0x80A955BCu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 2196, R(3));
    R(4) = sp + 20;
    R(5) = sp + 16;
    R(6) = R(29) + 1316;
    gm_set_u32(sp + 16, R(3));
    R(3) = R(29) + 2200;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 20, R(31));
    BL(0x80A955E4u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(0) = gm_u32(R(29) + 2196);
    R(3) = R(29) + 2200;
    gm_set_u32(sp + 12, R(0));
    R(4) = R(29) + 1348;
    R(5) = sp + 12;
    R(6) = 0;
    R(7) = 1;
    BL(0x80A95604u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 2200;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A9561Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, 0x80AD0000u);
    R(3) = R(29) + 2200;
    LFS(1, RMC_RO_4080);
    R(4) = 0;
    BL(0x80A95630u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, RMC_RO_4080);
    R(3) = R(29) + 2200;
    R(4) = 0;
    BL(0x80A95640u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(29) + 1980;
    R(4) = R(29) + 1316;
    BL(0x80A9564Cu, hle_fn_3_F2200);
    R(0) = 0;
    gm_set_u8(R(29) + 2892, R(0));
    R(3) = R(29) + 1316;
    gm_set_u8(R(29) + 2893, R(0));
    gm_set_u8(R(29) + 2894, R(0));
    gm_set_u8(R(29) + 2895, R(0));
    gm_set_u8(R(29) + 2184, R(0));
    gm_set_u8(R(29) + 2896, R(0));
    BL(0x80A95670u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A95690: execute (vtable + 0x20) */
static void rmc_execute(GM_CTX) {
    I2_FN(0x80A95690u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A956B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)gm_s16(R(31) + 1956);
    R(3) = R(31) + 1456;
    R(0) = (uint32_t)-(int32_t)R(0);
    gm_set_u16(R(31) + 1960, R(0));
    BL(0x80A956CCu, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31) + 1684;
    BL(0x80A956D4u, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x80A956DCu, hle_fn_3_F2C00);
    R(3) = R(31);
    BL(0x80A956E4u, hle_fn_3_F2E70);
    R(4) = R(31);
    R(3) = sp + 48;
    BL(0x80A956F0u, hle_fn_3_F3480);
    R(4) = R(31);
    R(3) = sp + 36;
    BL(0x80A956FCu, hle_fn_3_F3480);
    R(4) = R(31);
    R(3) = sp + 24;
    BL(0x80A95708u, hle_fn_3_F3480);
    R(0) = (uint32_t)gm_s16(R(31) + 1956);
    R(4) = 0;
    LFS(2, sp + 32);
    R(3) = 1;
    R(0) = (uint32_t)-(int32_t)R(0);
    LFS(1, sp + 40);
    LFS(0, sp + 48);
    STFS(R(31) + 2152, 0);
    STFS(R(31) + 2156, 1);
    STFS(R(31) + 2160, 2);
    gm_set_u16(R(31) + 2164, R(4));
    gm_set_u16(R(31) + 2166, R(4));
    gm_set_u16(R(31) + 2168, R(0));
    gm_set_u16(sp + 20, R(0));
    gm_set_u16(sp + 12, R(0));
    gm_set_u16(sp + 16, R(4));
    gm_set_u16(sp + 18, R(4));
    gm_set_u16(sp + 8, R(4));
    gm_set_u16(sp + 10, R(4));
}

/* 0x80A95770: draw (vtable + 0x2C) */
static void rmc_draw(GM_CTX) {
    I2_FN(0x80A95770u);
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
    BL(0x80A957C4u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80A957D8u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 22);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A957ECu, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 20);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A95800u, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A95814u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80A95820u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 220;
    BL(0x80A9582Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80A95838u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A9584Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A95854u, hle_fn_3_F3550);
    R(0) = gm_u8(R(31) + 2184);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31) + 1980;
        BL(0x80A95868u, hle_fn_3_F24B0);
    }
    R(3) = 1;
}

/* 0x80A95880: deleteReady (vtable + 0x38) */
static void rmc_deleteReady(GM_CTX) {
}

/* 0x80A95890: doDelete (vtable + 0x14) */
static void rmc_doDelete(GM_CTX) {
    I2_FN(0x80A95890u);
    NV_R(31, R(3));
    R(3) = R(3) + 1456;
    BL(0x80A958ACu, hle_release__9dBg_ctr_cFv);
    R(3) = R(31) + 1684;
    BL(0x80A958B4u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x80A958D0: (by use) calls getPlayer, setFrameForEntry__Q23m3d11anmTexPat_cFfi, setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi, PlayPlayerSound, showFukidashi; 1 call to the row's own */
static void rmc_f58D0(GM_CTX) {
    I2_FN(0x80A958D0u);
    NV_R(31, RMC_RO_4058);
    NV_R(28, R(3));
    NV_R(30, gm_u32(R(3) + 1912));
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if (!CR_BIT(ctx, 0)) {
        R(3) = R(30);
        BL(0x80A9590Cu, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        LFS(1, RMC_RO_4080);
        NV_R(29, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(3) + 5332);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                LFS(1, RMC_RO_407C);
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                if (CR_BIT(ctx, 2)) {
                    LFS(1, RMC_RO_4084);
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
                    if (CR_BIT(ctx, 2)) {
                        LFS(1, RMC_RO_4088);
                    } else {
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
                        if (CR_BIT(ctx, 2)) {
                            LFS(1, RMC_RO_40A4);
                        }
                    }
                }
            }
            R(3) = R(28) + 2200;
            R(4) = 0;
            BL(0x80A9596Cu, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
            LFS(1, RMC_RO_4080);
            R(3) = R(28) + 2200;
            R(4) = 0;
            BL(0x80A9597Cu, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
            R(3) = R(29);
            R(4) = 678;
            R(5) = 0;
            BL(0x80A9598Cu, hle_PlayPlayerSound);
        }
        R(4) = R(30);
        R(3) = R(28) + 1980;
        BL(0x80A95998u, hle_fn_3_F2310);
        R(0) = 1;
        gm_set_u8(R(28) + 2184, R(0));
        R(3) = R(30);
        R(4) = 15;
        gm_set_u32(R(28) + 2900, R(30));
        BL(0x80A959B0u, showFukidashi__8dGameComFii_800B3600);
    }
}

/* 0x80A959D0: (by use) calls getPlayer, testFlag; 6 virtual / pointer calls */
static void rmc_f59D0(GM_CTX) {
    I2_FN(0x80A959D0u);
    gptr sp = gm_frame_sp;
    int skip_80A95ACC = 0;
    int skip_80A95AF0 = 0;
    int skip_80A95B14 = 0;
    int skip_80A95B34 = 0;
    R(4) = 0x80AD0000u;
    NV_R(29, R(3));
    LFS(31, RMC_RO_40A8);
    NV_R(30, 0);
    NV_R(16, -1);
    NV_R(24, 255);
    NV_R(25, 172);
    NV_R(26, 0);
    NV_R(23, 108);
    NV_R(19, 204);
    NV_R(20, 206);
    NV_R(21, 41);
    NV_R(22, 51);
    NV_R(17, 221);
    NV_R(18, 112);
    NV_R(27, 0x80B00000u);
    NV_R(28, 0x80B00000u);
    for (;;) {
        R(3) = R(30);
        BL(0x80A95A38u, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(31, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 125;
            BL(0x80A95A4Cu, hle_testFlag__10daPlBase_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = R(29) + R(30);
                R(0) = gm_u8(R(3) + 2892);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    LFS(0, R(31) + AC_POS_Y);
                    LFS(1, R(31) + AC_POS_X);
                    STFS(sp + 16, 1);
                    STFS(sp + 20, 0);
                    STFS(sp + 24, 31);
                    gm_set_u32(sp + 12, R(16));
                    gm_set_u32(sp + 8, R(16));
                    R(0) = gm_u32(R(31) + 5332);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (!CR_BIT(ctx, 2)) {
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                        if (CR_BIT(ctx, 2)) skip_80A95ACC = 1;
                        if (!skip_80A95ACC) {
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
                            if (CR_BIT(ctx, 2)) skip_80A95AF0 = 1;
                            if (!skip_80A95AF0) {
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
                                if (CR_BIT(ctx, 2)) skip_80A95B14 = 1;
                                if (!skip_80A95B14) {
                                    skip_80A95B34 = 1;
                                }
                            }
                        }
                    }
                    if (!skip_80A95ACC && !skip_80A95AF0 && !skip_80A95B14 && !skip_80A95B34) {
                        gm_set_u8(sp + 12, R(24));
                        gm_set_u8(sp + 13, R(19));
                        gm_set_u8(sp + 14, R(17));
                        gm_set_u8(sp + 15, R(24));
                        gm_set_u8(sp + 8, R(24));
                        gm_set_u8(sp + 9, R(21));
                        gm_set_u8(sp + 10, R(18));
                        gm_set_u8(sp + 11, R(24));
                        skip_80A95B34 = 1;
                    }
                    skip_80A95ACC = 0;
                    if (!skip_80A95AF0 && !skip_80A95B14 && !skip_80A95B34) {
                        gm_set_u8(sp + 12, R(19));
                        gm_set_u8(sp + 13, R(24));
                        gm_set_u8(sp + 14, R(20));
                        gm_set_u8(sp + 15, R(24));
                        gm_set_u8(sp + 8, R(21));
                        gm_set_u8(sp + 9, R(24));
                        gm_set_u8(sp + 10, R(22));
                        gm_set_u8(sp + 11, R(24));
                        skip_80A95B34 = 1;
                    }
                    skip_80A95AF0 = 0;
                    if (!skip_80A95B14 && !skip_80A95B34) {
                        gm_set_u8(sp + 12, R(26));
                        gm_set_u8(sp + 13, R(24));
                        gm_set_u8(sp + 14, R(24));
                        gm_set_u8(sp + 15, R(24));
                        gm_set_u8(sp + 8, R(26));
                        gm_set_u8(sp + 9, R(23));
                        gm_set_u8(sp + 10, R(24));
                        gm_set_u8(sp + 11, R(24));
                        skip_80A95B34 = 1;
                    }
                    skip_80A95B14 = 0;
                    if (!skip_80A95B34) {
                        gm_set_u8(sp + 12, R(24));
                        gm_set_u8(sp + 13, R(24));
                        gm_set_u8(sp + 14, R(25));
                        gm_set_u8(sp + 15, R(24));
                        gm_set_u8(sp + 8, R(24));
                        gm_set_u8(sp + 9, R(24));
                        gm_set_u8(sp + 10, R(26));
                        gm_set_u8(sp + 11, R(24));
                    }
                    skip_80A95B34 = 0;
                    R(12) = gm_u32(R(29) + 2300);
                    R(3) = R(29) + 2300;
                    R(4) = RMC_DATA_58BC;
                    R(6) = sp + 16;
                    R(12) = gm_u32(R(12) + 160);
                    R(5) = 0;
                    R(7) = 0;
                    R(8) = 0;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A95B5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(12) = gm_u32(R(29) + 2300);
                    R(3) = R(29) + 2300;
                    R(4) = sp + 12;
                    R(5) = sp + 8;
                    R(12) = gm_u32(R(12) + 92);
                    R(6) = 0;
                    R(7) = 3;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A95B80u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(12) = gm_u32(R(29) + 2300);
                    R(3) = R(29) + 2300;
                    R(4) = gm_u8(sp + 15);
                    R(6) = 0;
                    R(12) = gm_u32(R(12) + FB_VTABLE);
                    R(7) = 3;
                    R(5) = gm_u8(sp + 11);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A95BA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(12) = gm_u32(R(29) + 2596);
                    R(3) = R(29) + 2596;
                    R(4) = RMC_DATA_58D4;
                    R(6) = sp + 16;
                    R(12) = gm_u32(R(12) + 160);
                    R(5) = 0;
                    R(7) = 0;
                    R(8) = 0;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A95BCCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(12) = gm_u32(R(29) + 2596);
                    R(3) = R(29) + 2596;
                    R(4) = sp + 12;
                    R(5) = sp + 8;
                    R(12) = gm_u32(R(12) + 92);
                    R(6) = 0;
                    R(7) = 3;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A95BF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(12) = gm_u32(R(29) + 2596);
                    R(3) = R(29) + 2596;
                    R(4) = gm_u8(sp + 15);
                    R(6) = 0;
                    R(12) = gm_u32(R(12) + FB_VTABLE);
                    R(7) = 3;
                    R(5) = gm_u8(sp + 11);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A95C14u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
        NV_R(30, R(30) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 96;
}

/* 0x80A95C40: (by use) calls getPlayer, testFlag, fn_2_F8EB0 */
static void rmc_f5C40(GM_CTX) {
    I2_FN(0x80A95C40u);
    NV_R(31, 0x809A0000u);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(3) = R(30);
        BL(0x80A95C6Cu, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(4) = 125;
            BL(0x80A95C7Cu, hle_testFlag__10daPlBase_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(29) + R(30);
                R(0) = gm_u8(R(3) + 2892);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = gm_u32(D_8099CC88);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(4) = R(30);
                        BL(0x80A95CA8u, hle_fn_2_F8EB0);
                    }
                }
            }
        }
        NV_R(30, R(30) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
}

/* 0x80A95CD0: (by use) calls getPlayer, fn_8013FAC0 */
static void rmc_f5CD0(GM_CTX) {
    I2_FN(0x80A95CD0u);
    NV_R(31, R(3));
    NV_R(30, 0);
    for (;;) {
        R(3) = gm_u32(R(31) + 1912);
        cr_cmp_s(ctx, 0, (int32_t)R(3), -1);
        if (CR_BIT(ctx, 2)) break;
        BL(0x80A95CFCu, hle_getPlayer__9daPyMng_cFi);
        BL(0x80A95D00u, hle_fn_8013FAC0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
            return;
        }
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = 1;
}

/* 0x80A95D40: (by use) calls getPlayer, testFlag */
static void rmc_f5D40(GM_CTX) {
    I2_FN(0x80A95D40u);
    NV_R(31, 0);
    for (;;) {
        R(3) = R(31);
        BL(0x80A95D5Cu, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(4) = 90;
            BL(0x80A95D6Cu, hle_testFlag__10daPlBase_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = 0;
                return;
            }
        }
        NV_R(31, R(31) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = 1;
}

/* 0x80A95DA0: (by use) no calls */
static void rmc_f5DA0(GM_CTX) {
    R(0) = gm_u32(R(4) + 4240);
    R(5) = RMC_RO_4058;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if (CR_BIT(ctx, 2)) {
        LFS(4, RMC_RO_4084);
    } else {
        LFS(4, RMC_RO_40AC);
    }
    LFS(1, R(4) + AC_POS_X);
    LFS(3, R(3) + AC_POS_X);
    LFS(2, RMC_RO_40B0);
    FS(0, F(4) + F(1));
    FS(5, F(2) + F(3));
    FS(2, F(3) - F(2));
    cr_fcmp(ctx, 0, F(0), F(5));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        FS(0, F(1) - F(4));
        cr_fcmp(ctx, 0, F(0), F(2));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80A95E10: (by use) 3 calls to the row's own */
static void rmc_f5E10(GM_CTX) {
    I2_FN(0x80A95E10u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(30, R(3));
    BL(0x80A95E30u, hle_fn_3_F3120);
    NV_R(31, R(3));
    R(3) = R(30);
    BL(0x80A95E3Cu, hle_fn_3_F2F00);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        R(0) = gm_u32(R(30) + 1972);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 1)) {
            R(3) = 1;
        } else {
            R(3) = R(30);
            BL(0x80A95E68u, hle_fn_3_F3210);
            cr_cmp_s(ctx, 0, (int32_t)R(31), (int32_t)R(3));
            if (!CR_BIT(ctx, 2)) {
                R(3) = 0;
            } else {
                R(6) = R(31);
                R(4) = sp + 8;
                R(7) = 0;
                for (;;) {                                  /* (entered at its test) */
                    cr_cmp_s(ctx, 0, (int32_t)R(7), (int32_t)R(31));
                    if (!CR_BIT(ctx, 0)) break;
                    GM_LOOP();
                    R(5) = R(30);
                    R(3) = gm_u32(R(4) + 0);
                    ctx->ctr = R(31);
                    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                    if (CR_BIT(ctx, 1)) {
                        R(0) = R(0) | 0x0u;
                        for (;;) {
                            R(0) = gm_u32(R(5) + 1912);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                            if (CR_BIT(ctx, 2)) {
                                R(6) = R(6) - 1;
                            }
                            R(5) = R(5) + 4;
                            ctx->ctr--;
                            if (!(ctx->ctr != 0)) break;
                            GM_LOOP();
                        }
                    }
                    R(4) = R(4) + 4;
                    R(7) = R(7) + 1;
                }
                R(0) = cntlzw(R(6));
                R(3) = 1;
                R(3) = rotl32(R(3), (R(0) & 31)) & 0x1u;
            }
        }
    }
}

/* 0x80A95EF0: (by use) no calls */
static void rmc_f5EF0(GM_CTX) {
    R(7) = -1;
    gm_set_u32(R(4) + 0, R(7));
    R(6) = 0x80430000u;
    R(3) = 0;
    R(5) = 1;
    gm_set_u32(R(4) + 4, R(7));
    { uint32_t s_ = R(3) & 63; R(0) = s_ > 31 ? 0 : R(5) << s_; }
    R(8) = 0;
    gm_set_u32(R(4) + 8, R(7));
    gm_set_u32(R(4) + 12, R(7));
    R(6) = gm_u8(D_80429CA8);
    R(0) = R(6) &R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        gm_set_u32(R(4) + 0, R(8));
        R(4) = R(4) + 4;
        R(3) = 1;
    }
    R(8) = 1;
    { uint32_t s_ = R(8) & 63; R(0) = s_ > 31 ? 0 : R(5) << s_; }
    R(0) = R(6) &R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        gm_set_u32(R(4) + 0, R(8));
        R(4) = R(4) + 4;
        R(3) = R(3) + 1;
    }
    R(8) = 2;
    { uint32_t s_ = R(8) & 63; R(0) = s_ > 31 ? 0 : R(5) << s_; }
    R(0) = R(6) &R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        gm_set_u32(R(4) + 0, R(8));
        R(4) = R(4) + 4;
        R(3) = R(3) + 1;
    }
    R(8) = 3;
    { uint32_t s_ = R(8) & 63; R(0) = s_ > 31 ? 0 : R(5) << s_; }
    R(0) = R(6) &R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) return;
    gm_set_u32(R(4) + 0, R(8));
    R(3) = R(3) + 1;
}

/* 0x80A95F90: (by use) no calls */
static void rmc_f5F90(GM_CTX) {
    R(0) = 4;
    R(5) = 0;
    gm_set_u32(R(3) + 1972, R(5));
    R(6) = R(3);
    R(5) = 0;
    ctx->ctr = R(0);
    for (;;) {
        R(0) = gm_u32(R(6) + 1912);
        cr_cmp_s(ctx, 0, (int32_t)R(0), -1);
        if (CR_BIT(ctx, 2)) {
            R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
            R(5) = R(3) + R(0);
            R(3) = 1;
            gm_set_u32(R(5) + 1912, R(4));
            return;
        }
        R(6) = R(6) + 4;
        R(5) = R(5) + 1;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(3) = 0;
}

/* 0x80A95FE0: (by use) no calls */
static void rmc_f5FE0(GM_CTX) {
    R(0) = gm_u32(R(3) + 1912);
    R(4) = 0;
    cr_cmp_s(ctx, 0, (int32_t)R(0), -1);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 1916);
        R(4) = 1;
        cr_cmp_s(ctx, 0, (int32_t)R(0), -1);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(3) + 1920);
            R(4) = 2;
            cr_cmp_s(ctx, 0, (int32_t)R(0), -1);
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(3) + 1924);
                R(4) = 3;
                cr_cmp_s(ctx, 0, (int32_t)R(0), -1);
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 4;
                }
            }
        }
    }
    R(3) = R(4);
}

/* 0x80A96030: (by use) calls getPlayer, fn_8005E570 */
static void rmc_f6030(GM_CTX) {
    I2_FN(0x80A96030u);
    R(3) = gm_u32(R(3) + 1912);
    BL(0x80A96044u, hle_getPlayer__9daPyMng_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + 3748;
        BL(0x80A96054u, hle_fn_8005E570);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80A96080: (by use) 2 calls to the row's own */
static void rmc_f6080(GM_CTX) {
    I2_FN(0x80A96080u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1912);
    cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
    if (CR_BIT(ctx, 2)) {
        R(3) = 1;
    } else {
        BL(0x80A960ACu, hle_fn_3_F3310);
        R(3) = R(31);
        BL(0x80A960B4u, hle_fn_3_F3450);
        R(3) = gm_u32(R(31) + 1912);
        R(0) = R(3) + 1;
        R(0) = cntlzw(R(0));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
}

/* 0x80A960E0: (by use) calls getPlayer, fn_8013FAA0, SinFIdx__Q24nw4r4mathFf, CosFIdx__Q24nw4r4mathFf, fn_80146E20, setFlag; 1 virtual / pointer call */
static void rmc_f60E0(GM_CTX) {
    I2_FN(0x80A960E0u);
    gptr sp = gm_frame_sp;
    R(5) = RMC_RO_4058;
    LFS(3, RMC_RO_406C);
    LFS(2, RMC_RO_4070);
    LFS(1, RMC_RO_4074);
    LFS(0, RMC_RO_4078);
    NV_R(29, R(3));
    R(3) = R(4);
    STFS(sp + 16, 3);
    STFS(sp + 20, 2);
    STFS(sp + 24, 1);
    STFS(sp + 28, 0);
    BL(0x80A9613Cu, hle_getPlayer__9daPyMng_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(29) + 1932;
        BL(0x80A96150u, hle_fn_8013FAA0);
        R(4) = gm_u32(R(29) + 4);
        R(3) = sp + 16;
        R(0) = (uint32_t)gm_s16(R(29) + 1956);
        R(5) = sp + 10;
        gm_set_u16(sp + 10, R(0));
        R(0) = rotl32(R(4), 2) & 0xCu;
        LFS(31, R(3) + R(0));
        { uint32_t ea_ = R(5) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
        NV_R(31, 0x80AD0000u);
        LFS(0, RMC_RO_40B4);
        FS(1, F(0) * F(1));
        BL(0x80A96180u, hle_SinFIdx__Q24nw4r4mathFf);
        R(0) = (uint32_t)gm_s16(R(29) + 1956);
        R(3) = sp + 8;
        gm_set_u16(sp + 8, R(0));
        FS(30, F(31) * F(1));
        { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, RMC_RO_40B4);
        FS(1, F(0) * F(1));
        BL(0x80A961A0u, hle_CosFIdx__Q24nw4r4mathFf);
        FS(1, F(31) * F(1));
        R(3) = R(30);
        FU(2) = FU(30);
        R(4) = 1000;
        BL(0x80A961B4u, hle_fn_80146E20);
        R(3) = R(30);
        R(4) = 142;
        BL(0x80A961C0u, hle_setFlag__10daPlBase_cFi);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        NV_R(31, 1);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A961D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(0) = (uint32_t)(int8_t)R(0);
        R(3) = R(29) + R(0);
        gm_set_u8(R(3) + 2892, R(31));
    }
}

/* 0x80A96220: (by use) no calls */
static void rmc_f6220(GM_CTX) {
    R(6) = gm_u32(R(3) + 1916);
    R(0) = -1;
    R(5) = gm_u32(R(3) + 1920);
    R(4) = gm_u32(R(3) + 1924);
    gm_set_u32(R(3) + 1912, R(6));
    gm_set_u32(R(3) + 1916, R(5));
    gm_set_u32(R(3) + 1920, R(4));
    gm_set_u32(R(3) + 1924, R(0));
}

/* 0x80A96250: (by use) calls SinFIdx__Q24nw4r4mathFf, CosFIdx__Q24nw4r4mathFf */
static void rmc_f6250(GM_CTX) {
    I2_FN(0x80A96250u);
    gptr sp = gm_frame_sp;
    R(5) = sp + 10;
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(0) = (uint32_t)gm_s16(R(4) + 1956);
    gm_set_u16(sp + 10, R(0));
    { uint32_t ea_ = R(5) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    NV_R(30, 0x80AD0000u);
    LFS(0, RMC_RO_40B4);
    FS(1, F(0) * F(1));
    BL(0x80A9629Cu, hle_SinFIdx__Q24nw4r4mathFf);
    R(0) = (uint32_t)gm_s16(R(29) + 1956);
    NV_R(31, 0x80AD0000u);
    LFS(0, RMC_RO_4090);
    R(3) = sp + 8;
    gm_set_u16(sp + 8, R(0));
    FS(31, F(0) * F(1));
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, RMC_RO_40B4);
    FS(1, F(0) * F(1));
    BL(0x80A962C4u, hle_CosFIdx__Q24nw4r4mathFf);
    LFS(2, RMC_RO_4090);
    LFS(0, R(29) + 1944);
    FS(3, F(2) * F(1));
    LFS(1, R(29) + 1948);
    LFS(2, R(29) + 1952);
    FS(0, F(0) + F(31));
    STFS(R(28) + 8, 2);
    FS(1, F(1) + F(3));
    STFS(R(28) + 0, 0);
    STFS(R(28) + 4, 1);
}

/* 0x80A96320: (by use) calls fn_80168400, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130 */
static void rmc_f6320(GM_CTX) {
    I2_FN(0x80A96320u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1348;
    BL(0x80A9633Cu, hle_fn_80168400);
    R(3) = R(31) + 1348;
    R(5) = sp + 8;
    R(4) = 2;
    BL(0x80A9634Cu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 8;
    R(4) = R(31) + 1944;
    BL(0x80A96358u, hle_fn_8016F130);
}

/* 0x80A96370: (by use) 1 call to the row's own */
static void rmc_f6370(GM_CTX) {
    I2_FN(0x80A96370u);
    R(4) = (uint32_t)(int16_t)R(4);
    NV_R(30, R(3));
    NV_R(31, (uint32_t)gm_s16(R(3) + 1956));
    BL(0x80A96394u, hle_fn_3_F3750);
    R(6) = (uint32_t)gm_s16(R(30) + 1956);
    R(3) = 0;
    cr_cmp_s(ctx, 0, (int32_t)R(6), (int32_t)R(31));
    if (CR_BIT(ctx, 1)) {
        R(4) = 0x10000u;
        R(0) = 13;
        R(7) = -15584;
        R(8) = 0;
        R(5) = R(4) - 32768;
        ctx->ctr = R(0);
        R(0) = R(0) | 0x0u;
        for (;;) {
            R(0) = (uint32_t)(int16_t)R(7);
            cr_cmp_s(ctx, 0, (int32_t)R(31), (int32_t)R(0));
            if (CR_BIT(ctx, 0)) {
                cr_cmp_s(ctx, 0, (int32_t)R(6), (int32_t)R(0));
                if (!CR_BIT(ctx, 0)) {
                    gm_set_u16(R(30) + 1956, R(0));
                    R(3) = 1;
                    return;
                }
            }
            R(7) = R(7) + 800;
            cr_cmp_s(ctx, 0, (int32_t)R(7), (int32_t)R(5));
            if (CR_BIT(ctx, 1)) {
                R(7) = R(4) - 32768;
            }
            R(0) = (uint32_t)(int16_t)R(7);
            cr_cmp_s(ctx, 0, (int32_t)R(31), (int32_t)R(0));
            if (CR_BIT(ctx, 0)) {
                cr_cmp_s(ctx, 0, (int32_t)R(6), (int32_t)R(0));
                if (!CR_BIT(ctx, 0)) {
                    gm_set_u16(R(30) + 1956, R(0));
                    R(3) = 1;
                    return;
                }
            }
            R(7) = R(7) + 800;
            cr_cmp_s(ctx, 0, (int32_t)R(7), (int32_t)R(5));
            if (CR_BIT(ctx, 1)) {
                R(7) = R(4) - 32768;
            }
            R(0) = (uint32_t)(int16_t)R(7);
            cr_cmp_s(ctx, 0, (int32_t)R(31), (int32_t)R(0));
            if (CR_BIT(ctx, 0)) {
                cr_cmp_s(ctx, 0, (int32_t)R(6), (int32_t)R(0));
                if (!CR_BIT(ctx, 0)) {
                    gm_set_u16(R(30) + 1956, R(0));
                    R(3) = 1;
                    return;
                }
            }
            R(7) = R(7) + 800;
            cr_cmp_s(ctx, 0, (int32_t)R(7), (int32_t)R(5));
            if (CR_BIT(ctx, 1)) {
                R(7) = R(4) - 32768;
            }
            R(8) = R(8) + 2;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    } else {
        if (CR_BIT(ctx, 0)) {
            R(0) = 13;
            R(4) = 15584;
            R(5) = 0;
            ctx->ctr = R(0);
            for (;;) {
                R(0) = (uint32_t)(int16_t)R(4);
                cr_cmp_s(ctx, 0, (int32_t)R(31), (int32_t)R(0));
                if (CR_BIT(ctx, 1)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(6), (int32_t)R(0));
                    if (!CR_BIT(ctx, 1)) {
                        gm_set_u16(R(30) + 1956, R(0));
                        R(3) = 1;
                        break;
                    }
                }
                R(4) = R(4) - 800;
                cr_cmp_s(ctx, 0, (int32_t)R(4), -32768);
                if (CR_BIT(ctx, 0)) {
                    R(4) = -32768;
                }
                R(0) = (uint32_t)(int16_t)R(4);
                cr_cmp_s(ctx, 0, (int32_t)R(31), (int32_t)R(0));
                if (CR_BIT(ctx, 1)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(6), (int32_t)R(0));
                    if (!CR_BIT(ctx, 1)) {
                        gm_set_u16(R(30) + 1956, R(0));
                        R(3) = 1;
                        break;
                    }
                }
                R(4) = R(4) - 800;
                cr_cmp_s(ctx, 0, (int32_t)R(4), -32768);
                if (CR_BIT(ctx, 0)) {
                    R(4) = -32768;
                }
                R(0) = (uint32_t)(int16_t)R(4);
                cr_cmp_s(ctx, 0, (int32_t)R(31), (int32_t)R(0));
                if (CR_BIT(ctx, 1)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(6), (int32_t)R(0));
                    if (!CR_BIT(ctx, 1)) {
                        gm_set_u16(R(30) + 1956, R(0));
                        R(3) = 1;
                        break;
                    }
                }
                R(4) = R(4) - 800;
                cr_cmp_s(ctx, 0, (int32_t)R(4), -32768);
                if (CR_BIT(ctx, 0)) {
                    R(4) = -32768;
                }
                R(5) = R(5) + 2;
                ctx->ctr--;
                if (!(ctx->ctr != 0)) break;
                GM_LOOP();
            }
        }
    }
}

/* 0x80A96520: (by use) calls SmoothRotation */
static void rmc_f6520(GM_CTX) {
    R(4) = (uint32_t)(int16_t)R(4);
    R(5) = 400;
    R(3) = R(3) + 1956;
    hle_SmoothRotation__FPsss(ctx, base); return;
}

/* 0x80A96530: (by use) 1 call to the row's own */
static void rmc_f6530(GM_CTX) {
    I2_FN(0x80A96530u);
    BL(0x80A96540u, hle_fn_3_F37C0);
    R(4) = (uint32_t)(int16_t)R(3);
    CR0(ctx, R(4));
    R(0) = R(3) - 400;
    R(0) = (uint32_t)(int16_t)R(0);
    if (!CR_BIT(ctx, 0)) {
        R(0) = R(3) + 400;
        R(0) = (uint32_t)(int16_t)R(0);
    }
    R(3) = 0x51EC0000u;
    R(3) = R(3) - 31457;
    R(0) = (uint32_t)(((int64_t)(int32_t)R(3) * (int32_t)R(0)) >> 32);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFFu) != 0; R(0) = (uint32_t)(v_ >> 8); }
    R(3) = rotl32(R(0), 1) & 0x1u;
    R(0) = R(0) + R(3);
    R(0) = (uint32_t)((int32_t)R(0) * 800);
    R(3) = (uint32_t)(int16_t)R(0);
}

/* 0x80A96590: (by use) calls fn_800B3980 */
static void rmc_f6590(GM_CTX) {
    I2_FN(0x80A96590u);
    gptr sp = gm_frame_sp;
    R(3) = gm_u32(R(3) + 1912);
    cr_cmp_s(ctx, 0, (int32_t)R(3), -1);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        R(4) = RMC_RO_4058;
        LFS(1, RMC_RO_4064);
        LFS(2, RMC_RO_4068);
        BL(0x80A965C4u, fn_800B3980);
        R(3) = (uint32_t)(int16_t)R(3);
        R(0) = 0x43300000u;
        R(3) = R(3) ^ 0x80000000u;
        gm_set_u32(sp + 12, R(3));
        R(4) = 0x80AD0000u;
        gm_set_u32(sp + 8, R(0));
        R(3) = 0x80AD0000u;
        { uint32_t ea_ = RMC_RO_40C0; FU(2) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
        LFS(0, RMC_RO_40B8);
        FS(1, F(1) - F(2));
        FS(0, F(1) * F(0));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
        R(3) = gm_u32(sp + 20);
        R(0) = (uint32_t)(int16_t)R(3);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 13500);
        if (CR_BIT(ctx, 1)) {
            R(3) = 13500;
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(0), -13500);
            if (CR_BIT(ctx, 0)) {
                R(3) = -13500;
            }
        }
    }
}

/* 0x80A96630: (by use) calls fn_8005E500, fn_8013F9E0; 3 calls to the row's own; 3 virtual / pointer calls */
static void rmc_f6630(GM_CTX) {
    I2_FN(0x80A96630u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u8(R(4) + 908);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A96668u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = RMC_BSS_A950;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A96680u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(30) + 2896);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = R(31) + 3748;
                BL(0x80A966A4u, hle_fn_8005E500);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(30);
                    R(4) = R(31);
                    BL(0x80A966B8u, hle_fn_3_F2FD0);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(4) = R(30);
                        R(3) = sp + 8;
                        BL(0x80A966CCu, hle_fn_3_F3480);
                        R(3) = R(31);
                        R(4) = sp + 8;
                        R(5) = 0;
                        BL(0x80A966DCu, hle_fn_8013F9E0);
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(12) = gm_u32(R(31) + FB_VTABLE);
                            R(3) = R(31);
                            R(12) = gm_u32(R(12) + 108);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x80A966F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            R(0) = gm_u8(R(3) + 0);
                            R(3) = R(30);
                            R(4) = (uint32_t)(int8_t)R(0);
                            BL(0x80A96708u, hle_fn_3_F31C0);
                            R(0) = 1;
                            gm_set_u8(R(30) + 2896, R(0));
                        }
                    }
                }
            }
        }
    }
}

/* 0x80A96730: initializeState_Wait (daEnRemoconCannon_c::StateID_Wait) */
static void rmc_initializeState_Wait(GM_CTX) {
    R(5) = -1;
    R(4) = 0;
    R(0) = 1;
    gm_set_u32(R(3) + 1912, R(5));
    gm_set_u32(R(3) + 1916, R(5));
    gm_set_u32(R(3) + 1920, R(5));
    gm_set_u32(R(3) + 1924, R(5));
    gm_set_u16(R(3) + 1956, R(4));
    gm_set_u16(R(3) + 1958, R(4));
    gm_set_u32(R(3) + 1972, R(4));
    gm_set_u32(R(3) + 864, R(0));
}

/* 0x80A96760: finalizeState_Wait (daEnRemoconCannon_c::StateID_Wait) */
static void rmc_finalizeState_Wait(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 1972, R(0));
}

/* 0x80A96770: executeState_Wait (daEnRemoconCannon_c::StateID_Wait) */
static void rmc_executeState_Wait(GM_CTX) {
    I2_FN(0x80A96770u);
    int skip_80A967C4 = 0;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 864);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (CR_BIT(ctx, 2)) skip_80A967C4 = 1;
        if (!skip_80A967C4) {
            return;
        }
    }
    if (!skip_80A967C4) {
        R(3) = gm_u32(R(3) + 1912);
        cr_cmp_s(ctx, 0, (int32_t)R(3), -1);
        if (CR_BIT(ctx, 2)) {
            return;
        }
        BL(0x80A967ACu, hle_getPlayer__9daPyMng_cFi);
        BL(0x80A967B0u, hle_fn_8013FAC0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(0) = 2;
        gm_set_u32(R(31) + 864, R(0));
        return;
    }
    BL(0x80A967C8u, hle_fn_3_F2F70);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u32(R(31) + 1972, R(0));
    }
    R(3) = R(31);
    BL(0x80A967E0u, hle_fn_3_F3040);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = RMC_BSS_A9D0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A96804u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A96820: initializeState_Waken (daEnRemoconCannon_c::StateID_Waken) */
static void rmc_initializeState_Waken(GM_CTX) {
    I2_FN(0x80A96820u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80AD0000u;
    R(5) = 0x80430000u;
    R(6) = RMC_RO_4058;
    LFS(2, RMC_RO_4058);
    LFS(0, RMC_RO_40C8);
    FS(0, F(0) / F(2));
    LFS(1, RMC_RO_4080);
    NV_R(29, R(3));
    R(4) = R(29) + 172;
    FU(0) = fctiw_bits(F(0), 1);
    STFS(R(3) + AC_SPEED_X, 1);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    STFS(R(3) + AC_SPEED_Y, 2);
    NV_R(30, gm_u32(sp + 20));
    STFS(R(3) + AC_SPEED_Z, 1);
    R(3) = sp + 8;
    NV_R(31, gm_u32(D_80429D60));
    BL(0x80A96880u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 681;
    R(6) = 0;
    BL(0x80A96894u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(3) = 0x10000u;
    R(0) = (uint32_t)(int16_t)R(30);
    R(3) = R(3) - 32768;
    gm_set_u16(R(29) + 1280, R(30));
    R(0) = divw((int32_t)R(3), (int32_t)R(0));
    gm_set_u16(R(29) + 1928, R(0));
}

/* 0x80A968D0: finalizeState_Waken (daEnRemoconCannon_c::StateID_Waken) */
static void rmc_finalizeState_Waken(GM_CTX) {
}

/* 0x80A968E0: executeState_Waken (daEnRemoconCannon_c::StateID_Waken) */
static void rmc_executeState_Waken(GM_CTX) {
    I2_FN(0x80A968E0u);
    NV_R(31, R(3));
    BL(0x80A968F8u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(6) = (uint32_t)gm_s16(R(31) + 1962);
    R(3) = R(31) + 258;
    R(5) = (uint32_t)gm_s16(R(31) + 1928);
    R(4) = -32768;
    R(0) = R(6) + 1024;
    gm_set_u16(R(31) + 1962, R(0));
    BL(0x80A96914u, hle_SmoothRotation__FPsss);
    R(0) = gm_u16(R(31) + 1280);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = RMC_BSS_A9D0;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A96944u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A96960: initializeState_Control (daEnRemoconCannon_c::StateID_Control) */
static void rmc_initializeState_Control(GM_CTX) {
    I2_FN(0x80A96960u);
    gptr sp = gm_frame_sp;
    R(5) = -32768;
    R(4) = 13;
    R(0) = 1;
    NV_R(30, R(3));
    gm_set_u16(R(3) + AC_ANGLE_Y, R(5));
    gm_set_u32(R(3) + 1976, R(4));
    gm_set_u32(R(3) + 864, R(0));
    BL(0x80A96994u, hle_fn_3_F2B00);
    R(4) = 0x80B00000u;
    R(3) = R(30) + 1344;
    R(4) = RMC_DATA_58B0;
    BL(0x80A969A4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 2244;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80A969BCu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80AD0000u);
    R(3) = R(30) + 2244;
    LFS(1, RMC_RO_407C);
    BL(0x80A969CCu, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, RMC_RO_407C);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 2244;
    BL(0x80A969DCu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = R(30);
    R(3) = sp + 12;
    BL(0x80A969E8u, hle_fn_3_F44C0);
    R(4) = 0x80AD0000u;
    R(3) = 0x80B00000u;
    LFS(0, RMC_RO_40A8);
    R(3) = RMC_DATA_58EC;
    STFS(sp + 20, 0);
    R(5) = sp + 12;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x80A96A10u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(0) = 70;
    gm_set_u32(R(30) + 2904, R(0));
}

/* 0x80A96A30: finalizeState_Control (daEnRemoconCannon_c::StateID_Control) */
static void rmc_finalizeState_Control(GM_CTX) {
}

/* 0x80A96A40: executeState_Control (daEnRemoconCannon_c::StateID_Control) */
static void rmc_executeState_Control(GM_CTX) {
    I2_FN(0x80A96A40u);
    gptr sp = gm_frame_sp;
    int skip_80A96AAC = 0;
    int skip_80A96B3C = 0;
    int skip_80A96B88 = 0;
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A96A74u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 864);
    NV_R(31, (uint32_t)gm_s16(R(30) + 1956));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (CR_BIT(ctx, 2)) skip_80A96AAC = 1;
        if (!skip_80A96AAC) {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
            if (CR_BIT(ctx, 2)) {
                R(3) = R(30);
                BL(0x80A96AD0u, hle_fn_3_F3760);
                R(0) = R(3);
                gm_set_u16(R(30) + 1958, R(3));
                R(3) = R(30);
                R(4) = (uint32_t)(int16_t)R(0);
                BL(0x80A96AE4u, hle_fn_3_F35A0);
                R(0) = (uint32_t)gm_s16(R(30) + 1956);
                cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(31));
                if (!CR_BIT(ctx, 0)) skip_80A96B3C = 1;
                if (!skip_80A96B3C) {
                    R(4) = (uint32_t)gm_s16(R(30) + 1962);
                    R(5) = 0x80430000u;
                    NV_R(29, gm_u32(R(30) + 0));
                    R(3) = sp + 16;
                    R(0) = R(4) - 768;
                    gm_set_u16(R(30) + 1962, R(0));
                    R(4) = R(30) + 172;
                    NV_R(28, gm_u32(D_80429D60));
                    BL(0x80A96B14u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                    R(3) = R(28);
                    R(5) = R(29);
                    R(6) = sp + 16;
                    R(4) = 1525;
                    R(7) = 0;
                    BL(0x80A96B2Cu, fn_80199390);
                    R(3) = gm_u32(R(30) + 2904);
                    R(0) = R(3) - 1;
                    gm_set_u32(R(30) + 2904, R(0));
                    skip_80A96B88 = 1;
                }
            }
            if (!skip_80A96B3C && !skip_80A96B88) {
                return;
            }
        }
    }
    if (!skip_80A96AAC && !skip_80A96B3C && !skip_80A96B88) {
        R(3) = R(30) + 1980;
        BL(0x80A96AA0u, hle_fn_3_F2430);
        R(0) = 2;
        gm_set_u32(R(30) + 864, R(0));
        return;
    }
    if (!skip_80A96B3C && !skip_80A96B88) {
        R(3) = gm_u32(R(30) + 1976);
        { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        gm_set_u32(R(30) + 1976, R(0));
        if (CR_BIT(ctx, 1)) {
            return;
        }
        R(0) = 3;
        gm_set_u32(R(30) + 864, R(0));
        return;
    }
    if (!skip_80A96B88) {
        if (CR_BIT(ctx, 1)) {
            R(4) = (uint32_t)gm_s16(R(30) + 1962);
            R(5) = 0x80430000u;
            NV_R(28, gm_u32(R(30) + 0));
            R(3) = sp + 8;
            R(0) = R(4) + 768;
            gm_set_u16(R(30) + 1962, R(0));
            R(4) = R(30) + 172;
            NV_R(29, gm_u32(D_80429D60));
            BL(0x80A96B64u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(29);
            R(5) = R(28);
            R(6) = sp + 8;
            R(4) = 1525;
            R(7) = 0;
            BL(0x80A96B7Cu, fn_80199390);
            R(3) = gm_u32(R(30) + 2904);
            R(0) = R(3) - 1;
            gm_set_u32(R(30) + 2904, R(0));
        }
    }
    R(0) = (uint32_t)gm_s16(R(30) + 1956);
    R(3) = R(0) - R(31);
    BL(0x80A96B94u, abs_802DE514);
    R(0) = gm_u32(R(30) + 2904);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(30) + 2900);
        R(4) = 15;
        R(5) = 60;
        BL(0x80A96BB0u, hideFukidashiForLevel__8dGameComFiii_800B3720);
        R(0) = -1;
        gm_set_u32(R(30) + 2904, R(0));
    }
    R(3) = R(30);
    BL(0x80A96BC0u, hle_fn_3_F3260);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + 1912);
        R(3) = 0x80430000u;
        R(3) = gm_u32(D_8042A008);
        R(5) = 8;
        R(4) = (uint32_t)(int8_t)R(0);
        R(6) = 2;
        R(7) = 0;
        R(8) = 0;
        BL(0x80A96BECu, hle_fn_800D8B00);
        R(0) = gm_u32(R(30) + 2904);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
        if (!CR_BIT(ctx, 0)) {
            R(3) = gm_u32(R(30) + 2900);
            R(4) = 15;
            R(5) = 0;
            BL(0x80A96C08u, hideFukidashiTemporarily__8dGameComFiii_800B3750);
        }
        R(0) = -1;
        gm_set_u32(R(30) + 2900, R(0));
        R(4) = 0x80B20000u;
        R(3) = R(30);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = RMC_BSS_AA10;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A96C2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A96C50: initializeState_Fire (daEnRemoconCannon_c::StateID_Fire) */
static void rmc_initializeState_Fire(GM_CTX) {
    I2_FN(0x80A96C50u);
    gptr sp = gm_frame_sp;
    NV_R(27, R(3));
    NV_R(29, 0x80AD0000u);
    NV_R(30, 0x80B00000u);
    NV_R(31, 0);
    gm_set_u16(R(3) + 1280, R(31));
    R(4) = R(27);
    NV_R(29, RMC_RO_4058);
    NV_R(30, RMC_PROFILE);
    R(3) = sp + 44;
    BL(0x80A96C8Cu, hle_fn_3_F3480);
    LFS(0, sp + 44);
    R(5) = 0x80430000u;
    STFS(R(27) + 1932, 0);
    R(3) = sp + 16;
    R(4) = R(27) + 1932;
    LFS(0, sp + 48);
    STFS(R(27) + 1936, 0);
    LFS(0, sp + 52);
    STFS(R(27) + 1940, 0);
    NV_R(28, gm_u32(D_80429D60));
    BL(0x80A96CB8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(28);
    R(5) = sp + 16;
    R(4) = 1526;
    R(6) = 0;
    BL(0x80A96CCCu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(0) = 1;
    gm_set_u32(R(27) + 864, R(0));
    R(3) = R(27) + 1344;
    R(4) = RMC_DATA_58FC;
    BL(0x80A96CE0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(27) + 2244;
    R(4) = R(27) + 1348;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80A96CF8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, RMC_RO_407C);
    R(3) = R(27) + 2244;
    BL(0x80A96D04u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, RMC_RO_4080);
    R(3) = R(27) + 1348;
    R(4) = R(27) + 2244;
    BL(0x80A96D14u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(0, RMC_RO_4080);
    R(4) = R(27);
    STFS(sp + 56, 0);
    R(3) = sp + 32;
    STFS(sp + 60, 0);
    STFS(sp + 64, 0);
    BL(0x80A96D30u, hle_fn_3_F3480);
    LFS(2, sp + 32);
    R(3) = RMC_DATA_5904;
    LFS(1, sp + 36);
    R(5) = sp + 56;
    LFS(0, RMC_RO_40A8);
    R(6) = sp + 24;
    STFS(sp + 56, 2);
    R(4) = 0;
    R(7) = 0;
    STFS(sp + 60, 1);
    STFS(sp + 64, 0);
    R(0) = (uint32_t)gm_s16(R(27) + 1958);
    R(0) = (uint32_t)-(int32_t)R(0);
    gm_set_u16(sp + 24, R(31));
    gm_set_u16(sp + 26, R(31));
    gm_set_u16(sp + 28, R(0));
    BL(0x80A96D74u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = RMC_DATA_5918;
    R(5) = sp + 56;
    R(6) = sp + 24;
    R(4) = 0;
    R(7) = 0;
    BL(0x80A96D8Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = gm_u32(R(27) + 1912);
    BL(0x80A96D94u, hle_getPlayer__9daPyMng_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 5332);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = RMC_DATA_592C;
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
            if (CR_BIT(ctx, 2)) {
                R(3) = RMC_DATA_5940;
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
                if (CR_BIT(ctx, 2)) {
                    R(3) = RMC_DATA_5954;
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
                    if (CR_BIT(ctx, 2)) {
                        R(3) = RMC_DATA_5968;
                    }
                }
            }
        }
        R(5) = sp + 56;
        R(6) = sp + 24;
        R(4) = 0;
        R(7) = 0;
        BL(0x80A96DF4u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    }
    R(0) = 0;
    gm_set_u8(R(27) + 2184, R(0));
    R(11) = sp + 96;
}

/* 0x80A96E20: finalizeState_Fire (daEnRemoconCannon_c::StateID_Fire) */
static void rmc_finalizeState_Fire(GM_CTX) {
}

/* 0x80A96E30: executeState_Fire (daEnRemoconCannon_c::StateID_Fire) */
static void rmc_executeState_Fire(GM_CTX) {
    I2_FN(0x80A96E30u);
    int skip_80A96EAC = 0;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A96E58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 864);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (CR_BIT(ctx, 2)) skip_80A96EAC = 1;
        if (!skip_80A96EAC) {
            return;
        }
    }
    if (!skip_80A96EAC) {
        R(0) = gm_u16(R(31) + 1280);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(3) = R(31);
        BL(0x80A96E84u, hle_fn_3_F32B0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = 120;
            R(0) = 2;
            gm_set_u16(R(31) + 1280, R(3));
            gm_set_u32(R(31) + 864, R(0));
            return;
        }
        R(0) = 3;
        gm_set_u16(R(31) + 1280, R(0));
        return;
    }
    R(0) = gm_u16(R(31) + 1280);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = RMC_BSS_AA50;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A96ED4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A96EF0: initializeState_FireEnd (daEnRemoconCannon_c::StateID_FireEnd) */
static void rmc_initializeState_FireEnd(GM_CTX) {
    I2_FN(0x80A96EF0u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    NV_R(31, 0x80AD0000u);
    LFS(1, RMC_RO_4080);
    NV_R(30, R(3));
    R(3) = R(3) + 2200;
    BL(0x80A96F1Cu, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, RMC_RO_4080);
    R(3) = R(30) + 2200;
    R(4) = 0;
    BL(0x80A96F2Cu, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(4) = 0x80B00000u;
    R(3) = R(30) + 1344;
    R(4) = RMC_DATA_58B0;
    BL(0x80A96F3Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 2244;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 3;
    BL(0x80A96F54u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80AD0000u);
    R(3) = R(30) + 1348;
    LFS(1, RMC_RO_407C);
    R(4) = R(30) + 2244;
    BL(0x80A96F68u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, RMC_RO_407C);
    R(3) = R(30) + 2244;
    BL(0x80A96F74u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x80A96F90: finalizeState_FireEnd (daEnRemoconCannon_c::StateID_FireEnd) */
static void rmc_finalizeState_FireEnd(GM_CTX) {
}

/* 0x80A96FA0: executeState_FireEnd (daEnRemoconCannon_c::StateID_FireEnd) */
static void rmc_executeState_FireEnd(GM_CTX) {
    I2_FN(0x80A96FA0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A96FC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80A96FD4u, hle_fn_3_F3750);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31) + 2244;
        BL(0x80A96FE4u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = RMC_BSS_A950;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A97008u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = 0;
            gm_set_u8(R(31) + 2896, R(0));
        }
    }
}

/* 0x80A97030: initializeState_Recover (daEnRemoconCannon_c::StateID_Recover) */
static void rmc_initializeState_Recover(GM_CTX) {
    GM_FRAME(16); GM_NV_KEEP;   /* (the PowerPC code makes its frame after the first loads: the same registers) */
    gptr sp = gm_frame_sp;
    R(5) = 0x80AD0000u;
    R(4) = 0x10000u;
    R(5) = RMC_RO_4058;
    LFS(2, RMC_RO_4058);
    R(4) = R(4) - 32768;
    LFS(0, RMC_RO_40C8);
    LFS(1, RMC_RO_4080);
    FU(3) = FU(2) ^ 0x8000000000000000ull;
    FS(0, F(0) / F(2));
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + AC_SPEED_Y, 3);
    STFS(R(3) + AC_SPEED_Z, 1);
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 12);
    gm_set_u16(R(3) + 1280, R(0));
    R(0) = (uint32_t)(int16_t)R(0);
    R(0) = divw((int32_t)R(4), (int32_t)R(0));
    gm_set_u16(R(3) + 1928, R(0));
}

/* 0x80A97090: finalizeState_Recover (daEnRemoconCannon_c::StateID_Recover) */
static void rmc_finalizeState_Recover(GM_CTX) {
}

/* 0x80A970A0: executeState_Recover (daEnRemoconCannon_c::StateID_Recover) */
static void rmc_executeState_Recover(GM_CTX) {
    I2_FN(0x80A970A0u);
    NV_R(31, R(3));
    BL(0x80A970B8u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(6) = (uint32_t)gm_s16(R(31) + 1962);
    R(3) = R(31) + 258;
    R(5) = (uint32_t)gm_s16(R(31) + 1928);
    R(4) = 0;
    R(0) = R(6) - 1024;
    gm_set_u16(R(31) + 1962, R(0));
    BL(0x80A970D4u, hle_SmoothRotation__FPsss);
    R(0) = gm_u16(R(31) + 1280);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = RMC_BSS_A950;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A97104u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A97120: (by use) calls GetResNode__Q34nw4r3g3d6ResMdlCFUl, strcmp, fn_80241710, fn_80241AA0 */
static void rmc_f7120(GM_CTX) {
    I2_FN(0x80A97120u);
    gptr sp = gm_frame_sp;
    int skip_80A971F0 = 0;
    int skip_80A971F4 = 0;
    NV_R(31, R(5));
    NV_R(28, R(3));
    R(3) = R(6);
    BL(0x80A97154u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    NV_R(29, gm_u32(R(3) + 8));
    NV_R(30, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + R(29);
    } else {
        R(3) = 0;
    }
    R(4) = RMC_DATA_597C;
    BL(0x80A9717Cu, hle_strcmp);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        if (CR_BIT(ctx, 2)) skip_80A971F0 = 1;
        if (!skip_80A971F0) {
            R(3) = R(30) + R(29);
            skip_80A971F4 = 1;
        }
    }
    if (!skip_80A971F0 && !skip_80A971F4) {
        R(3) = gm_u32(R(28) + 4);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 24, R(0));
        R(4) = 0x80AD0000u;
        R(0) = (uint32_t)gm_s16(R(3) + 1956);
        R(3) = R(31);
        { uint32_t ea_ = RMC_RO_40C0; FU(1) = ld64(base, ea_); }
        R(4) = sp + 8;
        R(0) = (uint32_t)((int32_t)R(0) * 90);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3FFFu) != 0; R(0) = (uint32_t)(v_ >> 14); }
        { uint64_t t_ = (uint64_t)(uint32_t)(R(0)) + (uint32_t)(0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        FS(31, F(0) - F(1));
        BL(0x80A971C4u, hle_fn_80241710);
        LFS(0, sp + 16);
        R(3) = R(31);
        R(4) = sp + 8;
        FS(0, F(0) + F(31));
        STFS(sp + 16, 0);
        BL(0x80A971DCu, hle_fn_80241AA0);
        return;
    }
    if (!skip_80A971F4) {
        R(3) = 0;
    }
    R(4) = RMC_DATA_5984;
    BL(0x80A97200u, hle_strcmp);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(28) + 4);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 24, R(0));
        R(4) = 0x80AD0000u;
        R(0) = (uint32_t)gm_s16(R(3) + 1962);
        R(3) = R(31);
        { uint32_t ea_ = RMC_RO_40C0; FU(1) = ld64(base, ea_); }
        R(4) = sp + 8;
        R(0) = (uint32_t)((int32_t)R(0) * 90);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3FFFu) != 0; R(0) = (uint32_t)(v_ >> 14); }
        { uint64_t t_ = (uint64_t)(uint32_t)(R(0)) + (uint32_t)(0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        FS(31, F(0) - F(1));
        BL(0x80A97248u, hle_fn_80241710);
        LFS(0, sp + 16);
        R(3) = R(31);
        R(4) = sp + 8;
        FS(0, F(0) + F(31));
        STFS(sp + 16, 0);
        BL(0x80A97260u, hle_fn_80241AA0);
    }
}

/* 0x80A97290: (by use) calls fn_80168400, GetResNode__Q34nw4r3g3d6ResMdlCFPCc, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130 */
static void rmc_f7290(GM_CTX) {
    I2_FN(0x80A97290u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(4) + 1348;
    BL(0x80A972B4u, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    R(4) = 0x80B00000u;
    R(3) = sp + 8;
    R(4) = RMC_DATA_598C;
    BL(0x80A972C8u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    R(4) = R(3);
    CR0(ctx, R(4));
    R(3) = R(31) + 1348;
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(4) + 12);
    } else {
        R(4) = 0;
    }
    R(5) = sp + 16;
    BL(0x80A972E8u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(4) = R(30);
    R(3) = sp + 16;
    BL(0x80A972F4u, hle_fn_8016F130);
}

/* 0x80A97310: dtor (vtable + 0x48) */
static void rmc_dtor(GM_CTX) {
    I2_FN(0x80A97310u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x809B0000u;
        R(5) = 296;
        R(4) = D_809A8AD0;
        R(6) = 2;
        R(3) = R(3) + 2300;
        BL(0x80A97350u, __destroy_arr_802DCA98);
        { uint32_t a_ = R(29); R(3) = a_ + 0x8C4u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A97360u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(29) + 2200;
        R(4) = -1;
        BL(0x80A9736Cu, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(29); R(31) = a_ + 0x7BCu; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31) + 128;
            R(4) = -1;
            BL(0x80A97380u, hle___dt__Q23m3d11anmTexPat_cFv);
            { uint32_t a_ = R(31); R(3) = a_ + 0x44u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80A97390u, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(31) + 4;
            R(4) = -1;
            BL(0x80A9739Cu, hle___dt__Q23m3d5mdl_cFv);
        }
        R(3) = R(29) + 1684;
        R(4) = -1;
        BL(0x80A973A8u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(29) + 1456;
        R(4) = -1;
        BL(0x80A973B4u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(29) + 1412;
        R(4) = -1;
        BL(0x80A973C0u, hle___dt__Q23m3d8anmClr_cFv);
        R(3) = R(29) + 1348;
        R(4) = -1;
        BL(0x80A973CCu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1316;
        R(4) = -1;
        BL(0x80A973D8u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x80A973E4u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80A973F4u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80A97420: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, remoconcannon_static_init_97420: static initialiser of daEnRemoconCannon_c: its state objects Wait 0x80B1A950, Waken 0x80B1A990, Control 0x80B1A9D0, Fire 0x80B1AA10, FireEnd 0x80B1AA50, Recover 0x80B1AA90 (vtable 0x80B05E1C, functions from 0x80B05C60), each named (0x80B05D38..) and registered for destruction with 0x80A978D0) */
static void rmc_staticInit(GM_CTX) {
    I2_FN(0x80A97420u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B00000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, RMC_PROFILE);
    R(3) = RMC_PTMF;
    NV_R(27, gm_u32(RMC_PTMF));
    R(6) = RMC_PTMF + 12;
    R(5) = RMC_PTMF + 24;
    R(12) = gm_u32(RMC_PTMF + 4);
    NV_R(28, RMC_BSS_A940);
    R(11) = gm_u32(RMC_PTMF + 8);
    R(4) = RMC_STR_WAIT;
    R(10) = gm_u32(RMC_PTMF + 12);
    R(3) = RMC_BSS_A950;
    R(9) = gm_u32(RMC_PTMF + 16);
    R(8) = gm_u32(RMC_PTMF + 20);
    R(7) = gm_u32(RMC_PTMF + 24);
    R(6) = gm_u32(RMC_PTMF + 28);
    R(0) = gm_u32(RMC_PTMF + 32);
    gm_set_u32(sp + 188, R(27));
    gm_set_u32(sp + 192, R(12));
    gm_set_u32(sp + 196, R(11));
    gm_set_u32(sp + 200, R(10));
    gm_set_u32(sp + 204, R(9));
    gm_set_u32(sp + 208, R(8));
    gm_set_u32(sp + 212, R(7));
    gm_set_u32(sp + 216, R(6));
    gm_set_u32(sp + 220, R(0));
    BL(0x80A974A4u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B00000u);
    R(3) = RMC_BSS_A950;
    NV_R(27, gm_u32(sp + 212));
    NV_R(30, RMC_DATA_5E1C);
    R(12) = gm_u32(sp + 216);
    NV_R(31, 0x80A90000u);
    R(11) = gm_u32(sp + 220);
    R(4) = D_80A978D0;
    R(10) = gm_u32(sp + 200);
    R(5) = RMC_BSS_A940;
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(RMC_BSS_A950, R(30));
    gm_set_u32(RMC_BSS_A95C, R(27));
    gm_set_u32(RMC_BSS_A960, R(12));
    gm_set_u32(RMC_BSS_A964, R(11));
    gm_set_u32(RMC_BSS_A968, R(10));
    gm_set_u32(RMC_BSS_A96C, R(9));
    gm_set_u32(RMC_BSS_A970, R(8));
    gm_set_u32(RMC_BSS_A974, R(7));
    gm_set_u32(RMC_BSS_A978, R(6));
    gm_set_u32(RMC_BSS_A97C, R(0));
    BL(0x80A9750Cu, __register_global_object_809A2E40);
    R(3) = RMC_PTMF + 36;
    R(6) = RMC_PTMF + 48;
    R(5) = RMC_PTMF + 60;
    NV_R(27, gm_u32(RMC_PTMF + 36));
    R(12) = gm_u32(RMC_PTMF + 40);
    R(4) = RMC_STR_WAKEN;
    R(11) = gm_u32(RMC_PTMF + 44);
    R(3) = RMC_BSS_A990;
    R(10) = gm_u32(RMC_PTMF + 48);
    R(9) = gm_u32(RMC_PTMF + 52);
    R(8) = gm_u32(RMC_PTMF + 56);
    R(7) = gm_u32(RMC_PTMF + 60);
    R(6) = gm_u32(RMC_PTMF + 64);
    R(0) = gm_u32(RMC_PTMF + 68);
    gm_set_u32(sp + 152, R(27));
    gm_set_u32(sp + 156, R(12));
    gm_set_u32(sp + 160, R(11));
    gm_set_u32(sp + 164, R(10));
    gm_set_u32(sp + 168, R(9));
    gm_set_u32(sp + 172, R(8));
    gm_set_u32(sp + 176, R(7));
    gm_set_u32(sp + 180, R(6));
    gm_set_u32(sp + 184, R(0));
    BL(0x80A9756Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = RMC_BSS_A990;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = D_80A978D0;
    R(11) = gm_u32(sp + 184);
    R(5) = RMC_BSS_A980;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(RMC_BSS_A990, R(30));
    gm_set_u32(RMC_BSS_A99C, R(27));
    gm_set_u32(RMC_BSS_A9A0, R(12));
    gm_set_u32(RMC_BSS_A9A4, R(11));
    gm_set_u32(RMC_BSS_A9A8, R(10));
    gm_set_u32(RMC_BSS_A9AC, R(9));
    gm_set_u32(RMC_BSS_A9B0, R(8));
    gm_set_u32(RMC_BSS_A9B4, R(7));
    gm_set_u32(RMC_BSS_A9B8, R(6));
    gm_set_u32(RMC_BSS_A9BC, R(0));
    BL(0x80A975C8u, __register_global_object_809A2E40);
    R(3) = RMC_PTMF + 72;
    R(6) = RMC_PTMF + 84;
    R(5) = RMC_PTMF + 96;
    NV_R(27, gm_u32(RMC_PTMF + 72));
    R(12) = gm_u32(RMC_PTMF + 76);
    R(4) = RMC_STR_CONTROL;
    R(11) = gm_u32(RMC_PTMF + 80);
    R(3) = RMC_BSS_A9D0;
    R(10) = gm_u32(RMC_PTMF + 84);
    R(9) = gm_u32(RMC_PTMF + 88);
    R(8) = gm_u32(RMC_PTMF + 92);
    R(7) = gm_u32(RMC_PTMF + 96);
    R(6) = gm_u32(RMC_PTMF + 100);
    R(0) = gm_u32(RMC_PTMF + 104);
    gm_set_u32(sp + 116, R(27));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80A97628u, hle___ct__12dStateBase_cFPCc);
    R(3) = RMC_BSS_A9D0;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = D_80A978D0;
    R(11) = gm_u32(sp + 148);
    R(5) = RMC_BSS_A9C0;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(RMC_BSS_A9D0, R(30));
    gm_set_u32(RMC_BSS_A9DC, R(27));
    gm_set_u32(RMC_BSS_A9E0, R(12));
    gm_set_u32(RMC_BSS_A9E4, R(11));
    gm_set_u32(RMC_BSS_A9E8, R(10));
    gm_set_u32(RMC_BSS_A9EC, R(9));
    gm_set_u32(RMC_BSS_A9F0, R(8));
    gm_set_u32(RMC_BSS_A9F4, R(7));
    gm_set_u32(RMC_BSS_A9F8, R(6));
    gm_set_u32(RMC_BSS_A9FC, R(0));
    BL(0x80A97684u, __register_global_object_809A2E40);
    R(3) = RMC_PTMF + 108;
    R(6) = RMC_PTMF + 120;
    R(5) = RMC_PTMF + 132;
    NV_R(27, gm_u32(RMC_PTMF + 108));
    R(12) = gm_u32(RMC_PTMF + 112);
    R(4) = RMC_STR_FIRE;
    R(11) = gm_u32(RMC_PTMF + 116);
    R(3) = RMC_BSS_AA10;
    R(10) = gm_u32(RMC_PTMF + 120);
    R(9) = gm_u32(RMC_PTMF + 124);
    R(8) = gm_u32(RMC_PTMF + 128);
    R(7) = gm_u32(RMC_PTMF + 132);
    R(6) = gm_u32(RMC_PTMF + 136);
    R(0) = gm_u32(RMC_PTMF + 140);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A976E4u, hle___ct__12dStateBase_cFPCc);
    R(3) = RMC_BSS_AA10;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = D_80A978D0;
    R(11) = gm_u32(sp + 112);
    R(5) = RMC_BSS_AA00;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(RMC_BSS_AA10, R(30));
    gm_set_u32(RMC_BSS_AA1C, R(27));
    gm_set_u32(RMC_BSS_AA20, R(12));
    gm_set_u32(RMC_BSS_AA24, R(11));
    gm_set_u32(RMC_BSS_AA28, R(10));
    gm_set_u32(RMC_BSS_AA2C, R(9));
    gm_set_u32(RMC_BSS_AA30, R(8));
    gm_set_u32(RMC_BSS_AA34, R(7));
    gm_set_u32(RMC_BSS_AA38, R(6));
    gm_set_u32(RMC_BSS_AA3C, R(0));
    BL(0x80A97740u, __register_global_object_809A2E40);
    R(3) = RMC_PTMF + 144;
    R(6) = RMC_PTMF + 156;
    R(5) = RMC_PTMF + 168;
    NV_R(27, gm_u32(RMC_PTMF + 144));
    R(12) = gm_u32(RMC_PTMF + 148);
    R(4) = RMC_STR_FIREEND;
    R(11) = gm_u32(RMC_PTMF + 152);
    R(3) = RMC_BSS_AA50;
    R(10) = gm_u32(RMC_PTMF + 156);
    R(9) = gm_u32(RMC_PTMF + 160);
    R(8) = gm_u32(RMC_PTMF + 164);
    R(7) = gm_u32(RMC_PTMF + 168);
    R(6) = gm_u32(RMC_PTMF + 172);
    R(0) = gm_u32(RMC_PTMF + 176);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A977A0u, hle___ct__12dStateBase_cFPCc);
    R(3) = RMC_BSS_AA50;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80A978D0;
    R(11) = gm_u32(sp + 76);
    R(5) = RMC_BSS_AA40;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(RMC_BSS_AA50, R(30));
    gm_set_u32(RMC_BSS_AA5C, R(27));
    gm_set_u32(RMC_BSS_AA60, R(12));
    gm_set_u32(RMC_BSS_AA64, R(11));
    gm_set_u32(RMC_BSS_AA68, R(10));
    gm_set_u32(RMC_BSS_AA6C, R(9));
    gm_set_u32(RMC_BSS_AA70, R(8));
    gm_set_u32(RMC_BSS_AA74, R(7));
    gm_set_u32(RMC_BSS_AA78, R(6));
    gm_set_u32(RMC_BSS_AA7C, R(0));
    BL(0x80A977FCu, __register_global_object_809A2E40);
    R(3) = RMC_PTMF + 180;
    R(6) = RMC_PTMF + 192;
    R(5) = RMC_PTMF + 204;
    NV_R(27, gm_u32(RMC_PTMF + 180));
    R(12) = gm_u32(RMC_PTMF + 184);
    R(4) = RMC_STR_RECOVER;
    R(11) = gm_u32(RMC_PTMF + 188);
    R(3) = RMC_BSS_AA90;
    R(10) = gm_u32(RMC_PTMF + 192);
    R(9) = gm_u32(RMC_PTMF + 196);
    R(8) = gm_u32(RMC_PTMF + 200);
    R(7) = gm_u32(RMC_PTMF + 204);
    R(6) = gm_u32(RMC_PTMF + 208);
    R(0) = gm_u32(RMC_PTMF + 212);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A9785Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = RMC_BSS_AA90;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = D_80A978D0;
    R(10) = gm_u32(sp + 20);
    R(5) = RMC_BSS_AA80;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(RMC_BSS_AA90, R(30));
    gm_set_u32(RMC_BSS_AA9C, R(29));
    gm_set_u32(RMC_BSS_AAA0, R(12));
    gm_set_u32(RMC_BSS_AAA4, R(11));
    gm_set_u32(RMC_BSS_AAA8, R(10));
    gm_set_u32(RMC_BSS_AAAC, R(9));
    gm_set_u32(RMC_BSS_AAB0, R(8));
    gm_set_u32(RMC_BSS_AAB4, R(7));
    gm_set_u32(RMC_BSS_AAB8, R(6));
    gm_set_u32(RMC_BSS_AABC, R(0));
    BL(0x80A978B8u, __register_global_object_809A2E40);
    R(11) = sp + 256;
}

/* ================================================================== daEnRemoconTorimochi_c (rmt, linked 0x80A97A50-0x80A97B6F) */

/* 0x80A97A50: the profile's build (EN_REMOCON_TORIMOCHI): new daEnRemoconTorimochi_c, its constructor inlined */
static void rmt_build(GM_CTX) {
    I2_FN(0x80A97A50u);
    R(3) = 1320;
    BL(0x80A97A68u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A97A78u, hle___ct__5dEn_cFv);
        R(3) = RMT_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(3));
    }
    R(3) = R(31);
}

/* 0x80A97AA0: create (vtable + 0x8) */
static void rmt_create(GM_CTX) {
    I2_FN(0x80A97AA0u);
    BL(0x80A97AB0u, hle_Delete__7fBase_cFv);
    R(3) = 0;
}

/* 0x80A97AD0: execute (vtable + 0x20) */
static void rmt_execute(GM_CTX) {
    R(3) = 1;
}

/* 0x80A97AE0: draw (vtable + 0x2C) */
static void rmt_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x80A97AF0: deleteReady (vtable + 0x38) */
static void rmt_deleteReady(GM_CTX) {
}

/* 0x80A97B00: doDelete (vtable + 0x14) */
static void rmt_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80A97B10: dtor (vtable + 0x48) */
static void rmt_dtor(GM_CTX) {
    I2_FN(0x80A97B10u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80A97B3Cu, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A97B4Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* ================================================================== daEnReverse_c (rv, linked 0x80A97B70-0x80A9806F) */

/* 0x80A97B70: the profile's build (EN_REVERSE): new daEnReverse_c, its constructor inlined */
static void rv_build(GM_CTX) {
    I2_FN(0x80A97B70u);
    R(3) = 1400;
    BL(0x80A97B8Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A97B9Cu, hle___ct__5dEn_cFv);
        R(4) = 0x80B00000u;
        R(3) = R(31) + 1316;
        R(4) = RV_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80A97BB0u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, R(31) + 1344);
        R(3) = R(30);
        BL(0x80A97BBCu, hle___ct__Q23m3d9scnLeaf_cFv);
        R(4) = 0x80B00000u;
        R(3) = 0x80AD0000u;
        R(4) = RV_DATA_6380;
        gm_set_u32(R(30) + 0, R(4));
        LFS(0, RV_RO_40E0);
        R(4) = -1;
        STFS(R(30) + 12, 0);
        R(0) = 255;
        R(3) = R(31) + 1372;
        STFS(R(30) + 16, 0);
        gm_set_u32(R(30) + 20, R(4));
        gm_set_u32(R(30) + 24, R(0));
        BL(0x80A97BF0u, hle___ct__Q24dDvd8loader_cFv);
    }
    R(3) = R(31);
}

/* 0x80A97C10: (by use) calls __dt__Q23m3d9scnLeaf_cFv, __dl */
static void rv_f7C10(GM_CTX) {
    I2_FN(0x80A97C10u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80A97C44u, hle___dt__Q23m3d9scnLeaf_cFv);
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A97C54u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80A97C70: create (vtable + 0x8) */
static void rv_create(GM_CTX) {
    I2_FN(0x80A97C70u);
    R(4) = 0x80B00000u;
    R(5) = 0x80430000u;
    R(0) = 0;
    R(4) = RV_DATA_60EC;
    NV_R(30, R(3));
    gm_set_u8(R(3) + 1392, R(0));
    R(3) = R(3) + 1372;
    R(6) = gm_u32(D_8042A44C);
    R(5) = 0;
    BL(0x80A97CACu, hle_request__Q24dDvd8loader_cFPCcUcPQ23EGG4Heap);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        R(4) = 0x80370000u;
        R(3) = R(30) + 1316;
        R(5) = gm_u32(D_80377C48);
        R(4) = -1;
        R(6) = 0;
        R(7) = 32;
        BL(0x80A97CDCu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
        R(4) = R(31);
        R(3) = R(30) + 1344;
        R(7) = R(30) + 1316;
        R(5) = -1;
        R(6) = 127;
        BL(0x80A97CF4u, hle_fn_800077A0);
        R(3) = R(30) + 1316;
        BL(0x80A97CFCu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
        R(3) = 1;
    }
}

/* 0x80A97D20: (by use) calls fn_801C1650, sqrt__Q23EGG7Math_f_Ff; 1 virtual / pointer call */
static void rv_f7D20(GM_CTX) {
    I2_FN(0x80A97D20u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80370000u;
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(6) = D_80377C88;
    NV_R(31, R(4));
    R(4) = 2;
    NV_R(30, R(3));
    R(3) = gm_u32(R(6) + R(0));
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A97D60u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(0, R(30) + AC_POS_X);
            R(4) = 0x80AD0000u;
            STFS(sp + 8, 0);
            R(3) = R(31) + 172;
            LFS(0, RV_RO_40E4);
            R(4) = sp + 8;
            LFS(1, R(30) + AC_POS_Y);
            STFS(sp + 12, 1);
            FS(0, F(1) - F(0));
            LFS(1, R(30) + AC_POS_Z);
            STFS(sp + 16, 1);
            STFS(sp + 12, 0);
            LFS(0, R(31) + AC_POS_Z);
            STFS(sp + 16, 0);
            BL(0x80A97DACu, fn_801C1650);
            BL(0x80A97DB0u, sqrt__Q23EGG7Math_f_Ff_802BE470);
            R(3) = 0x80AD0000u;
            LFS(0, RV_RO_40E8);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                R(0) = gm_u8(R(31) + 911);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = 0;
                    gm_set_u8(R(31) + 911, R(0));
                } else {
                    R(0) = 1;
                    gm_set_u8(R(31) + 911, R(0));
                }
            }
        }
    }
    R(3) = 1;
}

/* 0x80A97E00: execute (vtable + 0x20) */
static void rv_execute(GM_CTX) {
    I2_FN(0x80A97E00u);
    gptr sp = gm_frame_sp;
    NV_R(27, R(3));
    R(3) = 0;
    BL(0x80A97E20u, hle_getPlayer__9daPyMng_cFi);
    NV_R(31, R(3));
    R(3) = 1;
    BL(0x80A97E2Cu, hle_getPlayer__9daPyMng_cFi);
    NV_R(30, R(3));
    R(3) = 2;
    BL(0x80A97E38u, hle_getPlayer__9daPyMng_cFi);
    NV_R(29, R(3));
    R(3) = 3;
    BL(0x80A97E44u, hle_getPlayer__9daPyMng_cFi);
    NV_R(28, R(3));
    R(3) = R(27);
    R(4) = R(31);
    R(5) = 0;
    BL(0x80A97E58u, hle_fn_3_F4F50);
    R(3) = R(27);
    R(4) = R(30);
    R(5) = 1;
    BL(0x80A97E68u, hle_fn_3_F4F50);
    R(3) = R(27);
    R(4) = R(29);
    R(5) = 2;
    BL(0x80A97E78u, hle_fn_3_F4F50);
    R(3) = R(27);
    R(4) = R(28);
    R(5) = 3;
    BL(0x80A97E88u, hle_fn_3_F4F50);
    LFS(3, R(27) + AC_POS_Z);
    R(3) = R(27) + 124;
    LFS(2, R(27) + AC_POS_Y);
    LFS(1, R(27) + AC_POS_X);
    BL(0x80A97E9Cu, PSMTXTrans_801C0BD0);
    R(0) = (uint32_t)gm_s16(R(27) + 1394);
    R(3) = R(27) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A97EB0u, hle_applyRotationZ__4mMtxFPs);
    R(3) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(1, RV_RO_40EC);
    R(3) = sp + 16;
    LFS(2, RV_RO_40F0);
    FU(3) = FU(1);
    BL(0x80A97ECCu, PSMTXScale_801C0C60);
    R(3) = R(27) + 124;
    R(4) = sp + 16;
    R(5) = R(3);
    BL(0x80A97EDCu, PSMTXConcat_801C0540);
    R(0) = gm_u16(R(27) + 1394);
    R(3) = R(27) + 124;
    R(4) = sp + 8;
    R(0) = (uint32_t)-(int32_t)R(0);
    gm_set_u16(sp + 8, R(0));
    BL(0x80A97EF4u, hle_applyRotationZ__4mMtxFPs);
    R(5) = gm_u16(R(27) + 1394);
    R(3) = R(27) + 1344;
    R(4) = R(27) + 124;
    R(0) = R(5) + 400;
    gm_set_u16(R(27) + 1394, R(0));
    BL(0x80A97F0Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = 1;
    R(11) = sp + 96;
}

/* 0x80A97F30: draw (vtable + 0x2C) */
static void rv_draw(GM_CTX) {
    I2_FN(0x80A97F30u);
    { uint32_t ea_ = R(3) + 1344; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A97F4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A97F60: doDelete (vtable + 0x14) */
static void rv_doDelete(GM_CTX) {
    I2_FN(0x80A97F60u);
    NV_R(31, R(3));
    BL(0x80A97F78u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 1336);
    cr_cmp_u(ctx, 0, R(0), R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 1344);
        R(3) = R(31) + 1344;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A97F98u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31) + 1372;
        BL(0x80A97FA0u, unload__12dDvdLoader_cFv_8008F310);
    }
    R(3) = 1;
}

/* 0x80A97FC0: (by use) calls fn_80007860 */
static void rv_f7FC0(GM_CTX) {
    hle_fn_80007860(ctx, base); return;
}

/* 0x80A97FD0: (by use) calls fn_80007860 */
static void rv_f7FD0(GM_CTX) {
    hle_fn_80007860(ctx, base); return;
}

/* 0x80A97FE0: dtor (vtable + 0x48) */
static void rv_dtor(GM_CTX) {
    I2_FN(0x80A97FE0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1372;
        BL(0x80A98010u, hle___dt__Q24dDvd8loader_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x540u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0;
                    BL(0x80A98028u, hle___dt__Q23m3d9scnLeaf_cFv);
                }
            }
        }
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80A98034u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80A98040u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A98050u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* ================================================================== daEnLrStopUp_c (ls, linked 0x80A98070-0x80A9844F) */

/* 0x80A98070: the profile's build (EN_LR_STOP_UP): new daEnLrStopUp_c, its constructor inlined */
static void ls_build(GM_CTX) {
    I2_FN(0x80A98070u);
    R(3) = 1320;
    BL(0x80A98088u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A98098u, hle___ct__5dEn_cFv);
        R(3) = LS_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(3));
    }
    R(3) = R(31);
}

/* 0x80A980C0: the profile's build (EN_LR_STOP_DW): new daEnLrStopDw_c, its constructor inlined */
static void ls_buildDw(GM_CTX) {
    I2_FN(0x80A980C0u);
    R(3) = 1320;
    BL(0x80A980D8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A980E8u, hle___ct__5dEn_cFv);
        R(3) = LS_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(3));
    }
    R(3) = R(31);
}

/* 0x80A98110: create (vtable + 0x8) */
static void ls_create(GM_CTX) {
    I2_FN(0x80A98110u);
    gptr sp = gm_frame_sp;
    R(7) = 0x43300000u;
    R(4) = 0x80430000u;
    NV_R(31, LS_RO_40F8);
    { uint32_t ea_ = LS_RO_4108; FU(2) = ld64(base, ea_); }
    NV_R(29, R(3));
    NV_R(30, gm_u32(R(3) + 4));
    gm_set_u32(sp + 80, R(7));
    R(6) = rotl32(R(30), 28) & 0xFu;
    R(4) = gm_u32(D_8042A1C8);
    gm_set_u32(sp + 84, R(6));
    R(5) = R(30) & 0xFu;
    R(0) = gm_u8(R(4) + 4622);
    R(4) = 0x80430000u;
    { uint32_t ea_ = sp + 80; FU(0) = ld64(base, ea_); }
    gm_set_u32(sp + 88, R(7));
    R(0) = (uint32_t)((int32_t)R(0) * 944);
    FS(1, F(0) - F(2));
    LFS(0, LS_RO_40F8);
    R(3) = gm_u32(D_80429E98);
    gm_set_u32(sp + 92, R(5));
    FS(31, F(0) * F(1));
    R(3) = R(3) + R(0);
    { uint32_t ea_ = sp + 88; FU(0) = ld64(base, ea_); }
    R(0) = gm_u32(R(3) + 44);
    FS(0, F(0) - F(2));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    FS(31, F(31) + F(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    }
    R(4) = gm_u8(R(29) + 841);
    R(5) = 0;
    BL(0x80A981B8u, hle_fn_8008E410);
    R(4) = gm_u16(R(3) + 2);
    R(0) = R(30) & 0xF0000000u;
    CR0(ctx, R(0));
    gm_set_u32(sp + 84, R(4));
    { uint32_t ea_ = LS_RO_4108; FU(3) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 80; FU(0) = ld64(base, ea_); }
    { uint32_t ea_ = LS_RO_4110; FU(2) = ld64(base, ea_); }
    FS(0, F(0) - F(3));
    STFS(sp + 56, 0);
    R(4) = gm_u16(R(3) + 2);
    R(0) = gm_u16(R(3) + 6);
    R(0) = R(4) + R(0);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 92, R(0));
    { uint32_t ea_ = sp + 88; FU(0) = ld64(base, ea_); }
    FS(0, F(0) - F(2));
    STFS(sp + 60, 0);
    R(0) = gm_u16(R(3) + 0);
    gm_set_u32(sp + 84, R(0));
    { uint32_t ea_ = sp + 80; FU(0) = ld64(base, ea_); }
    FS(0, F(0) - F(3));
    STFS(sp + 64, 0);
    R(4) = gm_u16(R(3) + 0);
    R(0) = gm_u16(R(3) + 4);
    R(0) = R(4) + R(0);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 92, R(0));
    { uint32_t ea_ = sp + 88; FU(0) = ld64(base, ea_); }
    FS(0, F(0) - F(2));
    STFS(sp + 68, 0);
    LFS(1, R(29) + AC_POS_X);
    STFS(sp + 52, 1);
    if (!CR_BIT(ctx, 2)) {
        FS(0, F(1) - F(31));
        R(0) = R(30) & 0x1000u;
        CR0(ctx, R(0));
        STFS(sp + 48, 1);
        R(0) = 64;
        STFS(sp + 40, 0);
        R(4) = gm_u16(R(3) + 0);
        R(3) = gm_u16(R(3) + 4);
        R(3) = R(4) + R(3);
        gm_set_u16(sp + 72, R(0));
        R(3) = R(3) ^ 0x80000000u;
        gm_set_u32(sp + 84, R(3));
        { uint32_t ea_ = sp + 80; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(2));
        STFS(sp + 52, 0);
        STFS(sp + 44, 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = R(0) | 0x100u;
            gm_set_u16(sp + 72, R(0));
        }
    } else {
        R(3) = gm_u16(R(3) + 0);
        R(0) = R(30) & 0x1000u;
        CR0(ctx, R(0));
        LFS(0, LS_RO_40F8);
        R(0) = 128;
        gm_set_u32(sp + 92, R(3));
        FS(0, F(0) + F(1));
        { uint32_t ea_ = sp + 88; FU(1) = ld64(base, ea_); }
        gm_set_u16(sp + 72, R(0));
        FS(1, F(1) - F(3));
        FS(0, F(0) + F(31));
        STFS(sp + 48, 1);
        STFS(sp + 40, 1);
        STFS(sp + 44, 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = R(0) | 0x200u;
            gm_set_u16(sp + 72, R(0));
        }
    }
    R(0) = rotl32(R(30), 8) & 0xFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u16(sp + 72);
        R(0) = R(0) | 0x1000u;
        gm_set_u16(sp + 72, R(0));
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u16(sp + 72);
            R(0) = R(0) | 0x2000u;
            gm_set_u16(sp + 72, R(0));
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u16(sp + 72);
                R(0) = R(0) | 0x4000u;
                gm_set_u16(sp + 72, R(0));
            }
        }
    }
    R(0) = gm_u16(R(29) + FB_PROF_NAME);
    cr_cmp_u(ctx, 0, R(0), 0x14Fu);
    if (CR_BIT(ctx, 2)) {
        LFS(2, LS_RO_40FC);
        R(3) = 0x80430000u;
        LFS(1, R(29) + AC_POS_Y);
        R(4) = sp + 8;
        LFS(0, LS_RO_4100);
        R(7) = rotl32(R(30), 24) & 0xFu;
        FS(1, F(2) + F(1));
        STFS(sp + 36, 0);
        R(3) = gm_u32(D_80429DD0);
        R(6) = 4;
        STFS(sp + 32, 1);
        R(5) = gm_u8(R(29) + 841);
        BL(0x80A9834Cu, hle_fn_8007D930);
    }
    R(0) = gm_u16(R(29) + FB_PROF_NAME);
    cr_cmp_u(ctx, 0, R(0), 0x150u);
    if (CR_BIT(ctx, 2)) {
        LFS(0, LS_RO_4100);
        R(3) = 0x80430000u;
        STFS(sp + 32, 0);
        R(4) = sp + 8;
        LFS(0, LS_RO_40FC);
        R(7) = rotl32(R(30), 24) & 0xFu;
        LFS(1, R(29) + AC_POS_Y);
        R(6) = 5;
        R(3) = gm_u32(D_80429DD0);
        FS(0, F(1) - F(0));
        STFS(sp + 36, 0);
        R(5) = gm_u8(R(29) + 841);
        BL(0x80A9838Cu, hle_fn_8007D930);
    }
    R(3) = 0x80430000u;
    R(3) = gm_u32(D_80429D14);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 0);
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(3) + 0, R(0));
    }
    R(3) = 1;
}

/* 0x80A983D0: execute (vtable + 0x20) */
static void ls_execute(GM_CTX) {
    R(3) = 1;
}

/* 0x80A983E0: draw (vtable + 0x2C) */
static void ls_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x80A983F0: dtor (vtable + 0x48) */
static void ls_dtor(GM_CTX) {
    I2_FN(0x80A983F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80A9841Cu, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A9842Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* ================================================================== daEnRotBlock_c (lrf, linked 0x80A98450-0x80A98FEF) */

/* 0x80A98450: the profile's build (EN_LIFT_ROTATION_FULL): new daEnRotBlock_c, its constructor inlined */
static void lrf_build(GM_CTX) {
    I2_FN(0x80A98450u);
    R(3) = 1616;
    BL(0x80A98464u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A98470u, hle_fn_3_F56B0);
    }
}

/* 0x80A98480: (by use) calls __ct, fn_8016A2F0 */
static void lrf_f8480(GM_CTX) {
    I2_FN(0x80A98480u);
    NV_R(30, R(3));
    BL(0x80A9849Cu, hle___ct__5dEn_cFv);
    R(4) = 0x80B00000u;
    R(3) = R(30) + 1316;
    R(4) = LRF_VTABLE;
    gm_set_u32(R(30) + FB_VTABLE, R(4));
    BL(0x80A984B0u, __ct__16dHeapAllocator_cFv_80069020);
    NV_R(31, 0);
    gm_set_u32(R(30) + 1344, R(31));
    R(3) = R(30) + 1348;
    BL(0x80A984C0u, hle_fn_8016A2F0);
    R(3) = R(30) + 1372;
    BL(0x80A984C8u, hle___ct__9dBg_ctr_cFv);
    gm_set_u32(R(30) + 1600, R(31));
    R(3) = R(30);
}

/* 0x80A984F0: create (vtable + 0x8) */
static void lrf_create(GM_CTX) {
    I2_FN(0x80A984F0u);
    gptr sp = gm_frame_sp;
    int skip_80A985A4 = 0;
    int skip_80A985AC = 0;
    NV_R(30, LRF_RO_4118);
    NV_R(29, R(3));
    BL(0x80A98520u, hle_fn_3_F5C90);
    gm_set_u32(sp + 28, R(3));
    NV_R(31, 0x43300000u);
    { uint32_t ea_ = LRF_RO_4138; FU(2) = ld64(base, ea_); }
    R(3) = R(29);
    gm_set_u32(sp + 24, R(31));
    LFS(0, LRF_RO_4118);
    { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    FS(31, F(0) * F(1));
    BL(0x80A98548u, hle_fn_3_F5C80);
    gm_set_u32(sp + 36, R(3));
    R(0) = gm_u32(R(29) + 4);
    gm_set_u32(sp + 32, R(31));
    { uint32_t ea_ = LRF_RO_4138; FU(2) = ld64(base, ea_); }
    R(0) = rotl32(R(0), 8) & 0xFFu;
    { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    LFS(1, LRF_RO_4118);
    FS(2, F(0) - F(2));
    LFS(0, LRF_RO_411C);
    STFS(sp + 12, 31);
    FS(1, F(1) * F(2));
    STFS(sp + 16, 0);
    STFS(sp + 8, 1);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (!CR_BIT(ctx, 2)) skip_80A985A4 = 1;
        if (!skip_80A985A4) {
            LFS(0, LRF_RO_4124);
            STFS(R(29) + AC_POS_Z, 0);
            skip_80A985AC = 1;
        }
    }
    if (!skip_80A985A4 && !skip_80A985AC) {
        LFS(0, LRF_RO_4120);
        STFS(R(29) + AC_POS_Z, 0);
        skip_80A985AC = 1;
    }
    if (!skip_80A985AC) {
        LFS(0, LRF_RO_4128);
        STFS(R(29) + AC_POS_Z, 0);
    }
    LFS(9, sp + 8);
    R(3) = R(29);
    LFS(0, LRF_RO_412C);
    LFS(8, sp + 12);
    FS(6, F(0) * F(9));
    LFS(4, LRF_RO_4118);
    FS(5, F(0) * F(8));
    LFS(7, LRF_RO_4130);
    LFS(0, R(29) + AC_POS_Y);
    FS(3, F(4) * F(6));
    LFS(2, R(29) + AC_POS_X);
    FS(1, F(0) - F(5));
    FS(0, F(4) * F(5));
    LFS(4, sp + 16);
    FS(2, F(2) + F(3));
    STFS(R(29) + AC_SCALE_X, 9);
    STFS(R(29) + AC_SCALE_Y, 8);
    STFS(R(29) + AC_SCALE_Z, 4);
    STFS(R(29) + 1368, 7);
    STFS(R(29) + 1360, 6);
    STFS(R(29) + 1364, 5);
    STFS(R(29) + AC_POS_X, 2);
    STFS(R(29) + AC_POS_Y, 1);
    STFS(R(29) + 208, 7);
    STFS(R(29) + 212, 0);
    BL(0x80A98614u, hle_fn_3_F5CA0);
    gm_set_u8(R(29) + 1612, R(3));
    R(3) = R(29);
    BL(0x80A98620u, hle_fn_3_F5CB0);
    LFS(3, R(29) + 1360);
    R(4) = R(29);
    LFS(0, LRF_RO_4118);
    R(3) = R(29) + 1372;
    FU(1) = FU(3) ^ 0x8000000000000000ull;
    LFS(2, R(29) + 1364);
    FS(3, F(0) * F(3));
    LFS(4, LRF_RO_4130);
    R(5) = 0;
    R(6) = 0;
    FS(1, F(0) * F(1));
    R(7) = 0;
    R(8) = 3;
    R(9) = 0;
    R(10) = 0;
    BL(0x80A98660u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    R(0) = 1;
    gm_set_u32(R(29) + 1580, R(0));
    R(3) = R(29) + 1372;
    BL(0x80A98670u, hle_entry__9dBg_ctr_cFv);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(4) = 0x80B20000u;
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 212);
    R(4) = LRF_BSS_AAD0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A9868Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(2, R(29) + 1360);
    LFS(1, R(29) + 1364);
    cr_fcmp(ctx, 0, F(2), F(1));
    if (CR_BIT(ctx, 1)) {
        LFS(0, LRF_RO_412C);
        FS(3, F(0) + F(2));
    } else {
        LFS(0, LRF_RO_412C);
        FS(3, F(0) + F(1));
    }
    R(0) = gm_u8(R(29) + 910);
    R(3) = 1;
    LFS(2, LRF_RO_4118);
    LFS(1, R(29) + 1364);
    R(0) = R(0) & 0xF7u;
    CR0(ctx, R(0));
    LFS(0, LRF_RO_4130);
    FS(1, F(2) * F(1));
    STFS(R(29) + 800, 0);
    STFS(R(29) + 804, 1);
    STFS(R(29) + 792, 3);
    STFS(R(29) + 796, 3);
    gm_set_u8(R(29) + 910, R(0));
}

/* 0x80A98710: execute (vtable + 0x20) */
static void lrf_execute(GM_CTX) {
    I2_FN(0x80A98710u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A98738u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1372;
    BL(0x80A98740u, hle_calc__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x80A98760: draw (vtable + 0x2C) */
static void lrf_draw(GM_CTX) {
    I2_FN(0x80A98760u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1600);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 1;
    } else {
        R(4) = R(31);
        R(3) = sp + 20;
        BL(0x80A98794u, hle_Actor_GetVec3WithValuesAdded);
        LFS(1, sp + 20);
        R(3) = R(31) + 124;
        LFS(2, sp + 24);
        LFS(3, sp + 28);
        BL(0x80A987A8u, PSMTXTrans_801C0BD0);
        R(0) = gm_u16(R(31) + AC_ANGLE_Y);
        R(3) = R(31) + 124;
        gm_set_u16(sp + 16, R(0));
        R(4) = sp + 16;
        BL(0x80A987BCu, hle_applyRotationY__4mMtxFPs);
        R(0) = gm_u16(R(31) + AC_ANGLE_X);
        R(3) = R(31) + 124;
        gm_set_u16(sp + 12, R(0));
        R(4) = sp + 12;
        BL(0x80A987D0u, hle_applyRotationX__4mMtxFPs);
        R(0) = gm_u16(R(31) + AC_ANGLE_Z);
        R(3) = R(31) + 124;
        gm_set_u16(sp + 8, R(0));
        R(4) = sp + 8;
        BL(0x80A987E4u, hle_applyRotationZ__4mMtxFPs);
        R(3) = R(31) + 1348;
        R(4) = R(31) + 124;
        BL(0x80A987F0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(31) + 1348;
        R(4) = R(31) + 220;
        BL(0x80A987FCu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A98810u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x80A98830: deleteReady (vtable + 0x38) */
static void lrf_deleteReady(GM_CTX) {
}

/* 0x80A98840: doDelete (vtable + 0x14) */
static void lrf_doDelete(GM_CTX) {
    I2_FN(0x80A98840u);
    NV_R(31, R(3));
    R(3) = R(3) + 1372;
    BL(0x80A9885Cu, hle_release__9dBg_ctr_cFv);
    BL(0x80A98860u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 1336);
    cr_cmp_u(ctx, 0, R(0), R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A98880u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80A988A0: initializeState_Search (daEnRotBlock_c::StateID_Search) */
static void lrf_initializeState_Search(GM_CTX) {
}

/* 0x80A988B0: finalizeState_Search (daEnRotBlock_c::StateID_Search) */
static void lrf_finalizeState_Search(GM_CTX) {
}

/* 0x80A988C0: executeState_Search (daEnRotBlock_c::StateID_Search) */
static void lrf_executeState_Search(GM_CTX) {
    I2_FN(0x80A988C0u);
    NV_R(31, R(3));
    BL(0x80A988D8u, hle_fn_3_F5D60);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80A988ECu, hle_fn_3_F5DF0);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = LRF_BSS_AB10;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A98908u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A98920: initializeState_Move (daEnRotBlock_c::StateID_Move) */
static void lrf_initializeState_Move(GM_CTX) {
}

/* 0x80A98930: finalizeState_Move (daEnRotBlock_c::StateID_Move) */
static void lrf_finalizeState_Move(GM_CTX) {
}

/* 0x80A98940: executeState_Move (daEnRotBlock_c::StateID_Move) */
static void lrf_executeState_Move(GM_CTX) {
    I2_FN(0x80A98940u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(3) = gm_u32(R(3) + 1600);
    BL(0x80A9896Cu, hle_search__7fBase_cFUi);
    LFS(0, R(3) + AC_POS_Z);
    R(4) = sp + 10;
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    NV_R(30, (uint32_t)gm_s16(R(3) + AC_ANGLE_Z));
    STFS(sp + 12, 2);
    NV_R(30, R(30) + 16384);
    gm_set_u16(R(29) + AC_ANGLE_Z, R(30));
    gm_set_u16(sp + 10, R(30));
    STFS(sp + 16, 1);
    STFS(sp + 20, 0);
    { uint32_t ea_ = R(4) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    NV_R(31, 0x80AD0000u);
    LFS(0, LRF_RO_4140);
    FS(1, F(0) * F(1));
    BL(0x80A989ACu, hle_CosFIdx__Q24nw4r4mathFf);
    gm_set_u16(sp + 8, R(30));
    R(3) = sp + 8;
    FU(31) = FU(1);
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, LRF_RO_4140);
    FS(1, F(0) * F(1));
    BL(0x80A989C8u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(2, R(29) + 1604);
    LFS(5, R(29) + 1608);
    FS(8, F(2) * F(31));
    LFS(7, sp + 12);
    FS(0, F(5) * F(1));
    LFS(4, sp + 16);
    FS(6, F(2) * F(1));
    LFS(1, R(29) + AC_POS_Z);
    FS(5, F(5) * F(31));
    LFS(3, R(29) + 208);
    FS(8, F(8) - F(0));
    LFS(0, R(29) + 216);
    LFS(2, R(29) + 212);
    FS(5, F(6) + F(5));
    FS(0, F(1) - F(0));
    FS(6, F(7) + F(8));
    FS(4, F(4) + F(5));
    STFS(R(29) + AC_POS_Z, 0);
    FS(1, F(6) - F(3));
    FS(0, F(4) - F(2));
    STFS(R(29) + AC_POS_X, 1);
    STFS(R(29) + AC_POS_Y, 0);
}

/* 0x80A98A50: (by use) no calls */
static void lrf_f8A50(GM_CTX) {
    R(0) = gm_u32(R(3) + 4);
    R(3) = rotl32(R(0), 20) & 0x1Fu;
}

/* 0x80A98A60: (by use) no calls */
static void lrf_f8A60(GM_CTX) {
    R(0) = gm_u32(R(3) + 4);
    R(3) = rotl32(R(0), 24) & 0xFu;
}

/* 0x80A98A70: (by use) no calls */
static void lrf_f8A70(GM_CTX) {
    R(0) = gm_u32(R(3) + 4);
    R(3) = R(0) & 0xFFu;
}

/* 0x80A98A80: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, adjustFrmHeap */
static void lrf_f8A80(GM_CTX) {
    I2_FN(0x80A98A80u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80A98AB4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = 0x80B00000u;
    R(3) = gm_u32(D_8042A038);
    NV_R(31, 0x80B00000u);
    R(5) = LRF_DATA_6644;
    R(4) = LRF_DATA_6658;
    R(3) = R(3) + 4;
    BL(0x80A98AD4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(4) = LRF_DATA_6658;
    BL(0x80A98AE4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1348;
    R(4) = sp + 8;
    R(5) = R(30) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A98B04u, hle_fn_8016A3A0);
    R(3) = R(30) + 1316;
    BL(0x80A98B0Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A98B30: (by use) calls search */
static void lrf_f8B30(GM_CTX) {
    I2_FN(0x80A98B30u);
    NV_R(31, R(3));
    R(3) = 0;
    for (;;) {                                  /* (entered at its test) */
        R(4) = R(3);
        R(3) = 419;
        BL(0x80A98B6Cu, hle_search__7fBase_cF6ActorsP7fBase_c);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(4) = gm_u8(R(31) + 1612);
        R(0) = gm_u8(R(3) + 924);
        cr_cmp_u(ctx, 0, R(4), R(0));
        if (!CR_BIT(ctx, 2)) { continue; }
        return;
    }
    R(3) = 0;
    for (;;) {                                  /* (entered at its test) */
        R(4) = R(3);
        R(3) = 420;
        BL(0x80A98B9Cu, hle_search__7fBase_cF6ActorsP7fBase_c);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(4) = gm_u8(R(31) + 1612);
        R(0) = gm_u8(R(3) + 994);
        cr_cmp_u(ctx, 0, R(4), R(0));
        if (!CR_BIT(ctx, 2)) { continue; }
        return;
    }
    R(3) = 0;
}

/* 0x80A98BC0: (by use) calls Actor_GetVec3WithValuesAdded */
static void lrf_f8BC0(GM_CTX) {
    I2_FN(0x80A98BC0u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(4) + 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(4) = R(30);
    gm_set_u32(R(3) + 1600, R(0));
    R(3) = sp + 8;
    BL(0x80A98BF0u, hle_Actor_GetVec3WithValuesAdded);
    LFS(3, sp + 12);
    LFS(2, R(31) + AC_POS_Y);
    LFS(1, sp + 8);
    LFS(0, R(31) + AC_POS_X);
    FS(2, F(3) - F(2));
    FS(0, F(1) - F(0));
    STFS(R(30) + 1608, 2);
    STFS(R(30) + 1604, 0);
}

/* 0x80A98C30: dtor (vtable + 0x48) */
static void lrf_dtor(GM_CTX) {
    I2_FN(0x80A98C30u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1372;
        BL(0x80A98C60u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x80A98C6Cu, hle_fn_8016A340);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80A98C78u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80A98C84u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A98C94u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80A98CB0: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, rotblock_static_init_98cb0: static initialiser of daEnRotBlock_c: its state objects Search 0x80B1AAD0 and Move 0x80B1AB10 (vtable 0x80B06970, functions from 0x80B068E8), named (0x80B06930, 0x80B06950) and registered for destruction with 0x80A98E70) */
static void lrf_staticInit(GM_CTX) {
    I2_FN(0x80A98CB0u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B00000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, LRF_PROFILE);
    R(3) = LRF_PTMF;
    NV_R(27, gm_u32(LRF_PTMF));
    R(6) = LRF_PTMF + 12;
    R(5) = LRF_PTMF + 24;
    R(12) = gm_u32(LRF_PTMF + 4);
    NV_R(28, LRF_BSS_AAC0);
    R(11) = gm_u32(LRF_PTMF + 8);
    R(4) = LRF_STR_SEARCH;
    R(10) = gm_u32(LRF_PTMF + 12);
    R(3) = LRF_BSS_AAD0;
    R(9) = gm_u32(LRF_PTMF + 16);
    R(8) = gm_u32(LRF_PTMF + 20);
    R(7) = gm_u32(LRF_PTMF + 24);
    R(6) = gm_u32(LRF_PTMF + 28);
    R(0) = gm_u32(LRF_PTMF + 32);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A98D34u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B00000u);
    R(3) = LRF_BSS_AAD0;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, LRF_DATA_6970);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x80AA0000u);
    R(11) = gm_u32(sp + 76);
    R(4) = D_80A98E70;
    R(10) = gm_u32(sp + 56);
    R(5) = LRF_BSS_AAC0;
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(LRF_BSS_AAD0, R(30));
    gm_set_u32(LRF_BSS_AADC, R(27));
    gm_set_u32(LRF_BSS_AAE0, R(12));
    gm_set_u32(LRF_BSS_AAE4, R(11));
    gm_set_u32(LRF_BSS_AAE8, R(10));
    gm_set_u32(LRF_BSS_AAEC, R(9));
    gm_set_u32(LRF_BSS_AAF0, R(8));
    gm_set_u32(LRF_BSS_AAF4, R(7));
    gm_set_u32(LRF_BSS_AAF8, R(6));
    gm_set_u32(LRF_BSS_AAFC, R(0));
    BL(0x80A98D9Cu, __register_global_object_809A2E40);
    R(3) = LRF_PTMF + 36;
    R(6) = LRF_PTMF + 48;
    R(5) = LRF_PTMF + 60;
    NV_R(27, gm_u32(LRF_PTMF + 36));
    R(12) = gm_u32(LRF_PTMF + 40);
    R(4) = LRF_STR_MOVE;
    R(11) = gm_u32(LRF_PTMF + 44);
    R(3) = LRF_BSS_AB10;
    R(10) = gm_u32(LRF_PTMF + 48);
    R(9) = gm_u32(LRF_PTMF + 52);
    R(8) = gm_u32(LRF_PTMF + 56);
    R(7) = gm_u32(LRF_PTMF + 60);
    R(6) = gm_u32(LRF_PTMF + 64);
    R(0) = gm_u32(LRF_PTMF + 68);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A98DFCu, hle___ct__12dStateBase_cFPCc);
    R(3) = LRF_BSS_AB10;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = D_80A98E70;
    R(10) = gm_u32(sp + 20);
    R(5) = LRF_BSS_AB00;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(LRF_BSS_AB10, R(30));
    gm_set_u32(LRF_BSS_AB1C, R(29));
    gm_set_u32(LRF_BSS_AB20, R(12));
    gm_set_u32(LRF_BSS_AB24, R(11));
    gm_set_u32(LRF_BSS_AB28, R(10));
    gm_set_u32(LRF_BSS_AB2C, R(9));
    gm_set_u32(LRF_BSS_AB30, R(8));
    gm_set_u32(LRF_BSS_AB34, R(7));
    gm_set_u32(LRF_BSS_AB38, R(6));
    gm_set_u32(LRF_BSS_AB3C, R(0));
    BL(0x80A98E58u, __register_global_object_809A2E40);
    R(11) = sp + 112;
}

/* ================================================================== daEnRotPakkun_c (rp, linked 0x80A98FF0-0x80A9919F) */

/* 0x80A98FF0: the profile's build (EN_ROT_PAKKUN): new daEnRotPakkun_c, its constructor inlined */
static void rp_build(GM_CTX) {
    I2_FN(0x80A98FF0u);
    R(3) = 1416;
    BL(0x80A99008u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A99018u, hle___ct__5dEn_cFv);
        R(4) = 0x80B00000u;
        R(3) = R(31) + 1316;
        R(4) = RP_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80A9902Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1344, R(0));
        R(3) = R(31) + 1348;
        BL(0x80A9903Cu, hle___ct__Q23m3d5mdl_cFv);
    }
    R(3) = R(31);
}

/* 0x80A99060: create (vtable + 0x8) */
static void rp_create(GM_CTX) {
    I2_FN(0x80A99060u);
    NV_R(31, R(3));
    BL(0x80A99078u, hle_fn_3_F62E0);
    R(4) = 0x80AD0000u;
    R(3) = 1;
    LFS(0, RP_RO_4148);
    STFS(R(31) + AC_SCALE_X, 0);
    STFS(R(31) + AC_SCALE_Y, 0);
    STFS(R(31) + AC_SCALE_Z, 0);
}

/* 0x80A990B0: (by use) no calls */
static void rp_f90B0(GM_CTX) {
}

/* 0x80A990C0: execute (vtable + 0x20) */
static void rp_execute(GM_CTX) {
    I2_FN(0x80A990C0u);
    R(4) = 0;
    BL(0x80A990D4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
}

/* 0x80A990F0: draw (vtable + 0x2C) */
static void rp_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x80A99100: deleteReady (vtable + 0x38) */
static void rp_deleteReady(GM_CTX) {
}

/* 0x80A99110: doDelete (vtable + 0x14) */
static void rp_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80A99120: dtor (vtable + 0x48) */
static void rp_dtor(GM_CTX) {
    I2_FN(0x80A99120u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1348;
        BL(0x80A99150u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80A9915Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80A99168u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A99178u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* ================================================================== daEnRotarionGhost_c (rg, linked 0x80A991A0-0x80A9A48F) */

/* 0x80A991A0: the profile's build (EN_ROTATION_GHOST): new daEnRotarionGhost_c, its constructor inlined */
static void rg_build(GM_CTX) {
    I2_FN(0x80A991A0u);
    gptr sp = gm_frame_sp;
    R(3) = 2040;
    BL(0x80A991BCu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A991CCu, hle___ct__5dEn_cFv);
        R(4) = 0x80B00000u;
        R(3) = R(29) + 1316;
        R(4) = RG_VTABLE;
        gm_set_u32(R(29) + FB_VTABLE, R(4));
        BL(0x80A991E0u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1344, R(30));
        R(3) = R(29) + 1348;
        BL(0x80A991F0u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1412;
        BL(0x80A991F8u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(27, R(29) + 1476);
        R(3) = R(27);
        BL(0x80A99204u, hle___ct__Q23m3d6fanm_cFv);
        NV_R(31, 0x80AD0000u);
        NV_R(28, R(29) + 1532);
        NV_R(31, RG_DATA_5DC0);
        gm_set_u32(R(27) + 0, R(31));
        R(3) = R(28);
        BL(0x80A9921Cu, hle___ct__Q23m3d6fanm_cFv);
        gm_set_u32(R(28) + 0, R(31));
        NV_R(31, D_803295D8);
        R(3) = R(29) + 1604;
        gm_set_u32(R(29) + 1588, R(30));
        gm_set_u32(R(29) + 1592, R(31));
        gm_set_u32(R(29) + 1596, R(30));
        gm_set_u32(R(29) + 1600, R(30));
        BL(0x80A99240u, hle___ct__12mAllocator_cFv);
        R(3) = 0x80330000u;
        NV_R(28, R(29) + 1636);
        R(3) = D_80329548;
        gm_set_u32(R(29) + 1592, R(3));
        R(3) = R(28);
        gm_set_u32(R(29) + 1632, R(30));
        BL(0x80A9925Cu, hle___ct__Q23EGG6EffectFv);
        R(3) = D_80329958;
        gm_set_u32(R(28) + 0, R(3));
        R(3) = R(29) + 1948;
        gm_set_u32(R(28) + 276, R(30));
        gm_set_u32(R(28) + 280, R(30));
        gm_set_u8(R(28) + 284, R(30));
        gm_set_u8(R(28) + 285, R(30));
        gm_set_u32(R(28) + 288, R(30));
        gm_set_u32(R(28) + 292, R(30));
        gm_set_u32(R(29) + 1932, R(30));
        gm_set_u32(R(29) + 1936, R(31));
        gm_set_u32(R(29) + 1940, R(30));
        gm_set_u32(R(29) + 1944, R(30));
        BL(0x80A99298u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(29) + 1936, R(3));
        gm_set_u32(R(29) + 1976, R(30));
    }
    R(3) = R(29);
    R(11) = sp + 32;
}

/* 0x80A992D0: create (vtable + 0x8) */
static void rg_create(GM_CTX) {
    I2_FN(0x80A992D0u);
    NV_R(29, RG_RO_4150);
    NV_R(28, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(0) = R(0) & 0xFu;
    gm_set_u32(R(3) + 2020, R(0));
    BL(0x80A99308u, hle_fn_3_F6DE0);
    R(3) = R(28);
    R(4) = R(28) + 172;
    BL(0x80A99314u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(6) = RG_RO_4170;
    LFS(0, RG_RO_41AC);
    LFS(2, RG_RO_41A4);
    NV_R(30, 0);
    LFS(5, RG_RO_4174);
    R(4) = R(28);
    LFS(6, RG_RO_4170);
    R(5) = RG_RO_4180;
    LFS(3, RG_RO_417C);
    LFS(4, RG_RO_4178);
    LFS(1, RG_RO_41A8);
    gm_set_u8(R(28) + 840, R(3));
    R(3) = R(28) + 328;
    gm_set_u8(R(28) + 877, R(30));
    STFS(R(28) + 800, 6);
    STFS(R(28) + 804, 5);
    STFS(R(28) + 792, 4);
    STFS(R(28) + 796, 3);
    STFS(R(28) + 208, 2);
    STFS(R(28) + 212, 1);
    STFS(R(28) + 216, 2);
    STFS(R(28) + AC_SCALE_X, 0);
    STFS(R(28) + AC_SCALE_Y, 0);
    STFS(R(28) + AC_SCALE_Z, 0);
    BL(0x80A99378u, hle_ActivePhysics_InitWithStruct);
    R(0) = gm_u8(R(28) + 840);
    R(4) = 0x80430000u;
    LFS(1, RG_RO_41A4);
    NV_R(31, 1);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(4) = D_8042C1A4;
    LFS(0, RG_RO_41B0);
    R(3) = R(28) + 328;
    R(0) = (uint32_t)gm_s16(R(4) + R(0));
    STFS(R(28) + 1980, 1);
    STFS(R(28) + 1984, 1);
    STFS(R(28) + 1988, 0);
    STFS(R(28) + 1992, 0);
    gm_set_u8(R(28) + 486, R(31));
    gm_set_u16(R(28) + AC_ANGLE_Y, R(0));
    BL(0x80A993B8u, hle_ActivePhysics_AddToList);
    LFS(3, R(28) + 1980);
    R(4) = 0x80B20000u;
    LFS(2, R(28) + 1984);
    R(3) = R(28);
    LFS(1, R(28) + 1988);
    R(4) = RG_BSS_AB50;
    LFS(0, R(28) + 1992);
    STFS(R(28) + 356, 3);
    STFS(R(28) + 360, 2);
    STFS(R(28) + 364, 1);
    STFS(R(28) + 368, 0);
    gm_set_u32(R(28) + 2028, R(30));
    gm_set_u32(R(28) + 2024, R(31));
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A993FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, RG_RO_41A4);
    R(3) = 1;
    STFS(R(28) + 800, 0);
    STFS(R(28) + 804, 0);
}

/* 0x80A99430: execute (vtable + 0x20) */
static void rg_execute(GM_CTX) {
    I2_FN(0x80A99430u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A99458u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1412);
    R(3) = R(31) + 1412;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A9946Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1936);
    R(3) = R(31) + 1936;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A99480u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A99488u, hle_fn_3_F6BE0);
    LFS(1, R(31) + 1996);
    R(3) = R(31) + 916;
    LFS(0, R(31) + AC_POS_X);
    LFS(2, R(31) + 2000);
    FS(3, F(1) - F(0));
    LFS(0, R(31) + AC_POS_Y);
    LFS(1, R(31) + 1988);
    FS(2, F(2) - F(0));
    LFS(0, R(31) + 1992);
    STFS(R(31) + 1980, 3);
    STFS(R(31) + 1984, 2);
    STFS(R(31) + 356, 3);
    STFS(R(31) + 360, 2);
    STFS(R(31) + 364, 1);
    STFS(R(31) + 368, 0);
    R(12) = gm_u32(R(31) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A994D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80357BF4;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A994ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = 0;
        BL(0x80A99508u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    }
    R(3) = 1;
}

/* 0x80A99520: draw (vtable + 0x2C) */
static void rg_draw(GM_CTX) {
    I2_FN(0x80A99520u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A99548u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1412);
    R(3) = R(31) + 1412;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A9955Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A99580: doDelete (vtable + 0x14) */
static void rg_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80A99590: Normal_VsPlHitCheck (vtable + 0xF8) */
static void rg_Normal_VsPlHitCheck(GM_CTX) {
    I2_FN(0x80A99590u);
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1008);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A995C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = R(30);
        R(5) = 0;
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A995E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A99600: hitCallback_HipAttk (vtable + 0x118) */
static void rg_hitCallback_HipAttk(GM_CTX) {
    I2_FN(0x80A99600u);
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1008);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A99630u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 1;
    } else {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = R(30);
        R(5) = 0;
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A9965Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x80A99680: hitCallback_YoshiHipAttk (vtable + 0x11C) */
static void rg_hitCallback_YoshiHipAttk(GM_CTX) {
    I2_FN(0x80A99680u);
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1008);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A996B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 1;
    } else {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = R(30);
        R(5) = 0;
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A996DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x80A99700: hitCallback_Star (vtable + 0x100) */
static void rg_hitCallback_Star(GM_CTX) {
    I2_FN(0x80A99700u);
    gptr sp = gm_frame_sp;
    R(8) = 0x80B00000u;
    R(4) = 0;
    R(7) = sp + 16;
    R(6) = 0;
    NV_R(30, R(5));
    R(5) = sp + 28;
    NV_R(29, R(3));
    LFS(0, R(3) + 2016);
    LFS(1, R(3) + 2012);
    LFS(2, R(3) + 2008);
    STFS(sp + 28, 2);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    LFS(0, R(3) + AC_SCALE_Z);
    LFS(1, R(3) + AC_SCALE_Y);
    LFS(2, R(3) + AC_SCALE_X);
    R(3) = RG_DATA_6C44;
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    BL(0x80A9976Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    NV_R(30, gm_u32(R(30) + 4));
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A99784u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    NV_R(31, gm_u8(R(3) + 0));
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1000);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A9979Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = (uint32_t)(int8_t)R(3);
    R(3) = R(30);
    R(5) = 0;
    BL(0x80A997ACu, hle_fn_80065B80);
    R(3) = R(30);
    BL(0x80A997B4u, calcPlStarCnt__10dEnCombo_cFP8dActor_c_8009F630);
    R(6) = 0x80430000u;
    R(7) = 0x80430000u;
    LFS(1, D_8042CC88);
    R(4) = 0x80430000u;
    R(5) = R(3);
    R(3) = gm_u32(D_8042A050);
    LFS(2, D_8042CC8C);
    R(4) = R(29);
    R(6) = R(31);
    BL(0x80A997DCu, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(D_80429D5C));
    R(4) = R(29) + 172;
    BL(0x80A997F0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 485;
    R(6) = 0;
    BL(0x80A99804u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(3) = R(29);
    R(4) = 1;
    BL(0x80A99810u, hle_Delete__13dStageActor_cFUc);
    R(3) = 1;
}

/* 0x80A99830: CreateIceActors (vtable + 0x22C) (dEn_c's slot: CreateIceActors) */
static void rg_CreateIceActors(GM_CTX) {
    I2_FN(0x80A99830u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80AD0000u;
    R(5) = 1;
    R(6) = RG_RO_4150;
    LFS(2, RG_RO_41B4);
    R(0) = 0;
    R(4) = sp + 44;
    LFS(0, RG_RO_41B8);
    LFS(4, R(3) + AC_POS_Z);
    LFS(3, R(3) + AC_POS_X);
    LFS(1, R(3) + AC_POS_Y);
    R(3) = R(3) + 1156;
    STFS(sp + 20, 2);
    FS(1, F(1) - F(0));
    LFS(0, RG_RO_41A4);
    gm_set_u32(sp + 48, R(0));
    gm_set_u32(sp + 52, R(0));
    gm_set_u32(sp + 56, R(0));
    gm_set_u32(sp + 60, R(0));
    gm_set_u32(sp + 64, R(0));
    gm_set_u32(sp + 68, R(0));
    gm_set_u32(sp + 72, R(0));
    gm_set_u32(sp + 76, R(0));
    gm_set_u32(sp + 80, R(0));
    gm_set_u32(sp + 84, R(0));
    gm_set_u32(sp + 88, R(0));
    gm_set_u32(sp + 92, R(0));
    gm_set_u32(sp + 96, R(0));
    gm_set_u32(sp + 100, R(0));
    STFS(sp + 24, 2);
    STFS(sp + 28, 2);
    STFS(sp + 32, 3);
    STFS(sp + 36, 1);
    STFS(sp + 40, 4);
    gm_set_u32(sp + 44, R(0));
    STFS(sp + 48, 3);
    STFS(sp + 52, 1);
    STFS(sp + 56, 4);
    STFS(sp + 8, 2);
    STFS(sp + 12, 2);
    STFS(sp + 16, 2);
    STFS(sp + 60, 2);
    STFS(sp + 64, 2);
    STFS(sp + 68, 2);
    STFS(sp + 72, 0);
    STFS(sp + 76, 0);
    STFS(sp + 80, 0);
    STFS(sp + 84, 0);
    STFS(sp + 88, 0);
    STFS(sp + 92, 0);
    STFS(sp + 96, 0);
    STFS(sp + 100, 0);
    BL(0x80A99910u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    R(4) = 0x809B0000u;
    NV_R(31, R(3));
    R(3) = sp + 44;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x80A9992Cu, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x80A99950: vf230 (vtable + 0x230) (dEn_c's slot: _vf230) */
static void rg_vf230(GM_CTX) {
    I2_FN(0x80A99950u);
    R(4) = 0x80AD0000u;
    LFS(1, RG_RO_41A4);
    NV_R(31, R(3));
    R(3) = R(3) + 1476;
    BL(0x80A99974u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(0) = gm_u32(R(31) + 2028);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80AD0000u;
        R(3) = R(31) + 1592;
        LFS(1, RG_RO_41BC);
        R(4) = 0;
        BL(0x80A99994u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    }
}

/* 0x80A999B0: (by use) calls fn_80064AF0, PSMTXTrans, applyRotationY, applyRotationX, applyRotationZ, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf .. */
static void rg_f99B0(GM_CTX) {
    I2_FN(0x80A999B0u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 32;
    NV_R(31, R(3));
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 40, 2);
    STFS(sp + 44, 1);
    STFS(sp + 48, 0);
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
    gm_set_u16(sp + 32, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
    gm_set_u16(sp + 34, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    R(3) = sp + 40;
    gm_set_u16(sp + 36, R(0));
    BL(0x80A99A04u, hle_fn_80064AF0);
    LFS(3, sp + 48);
    R(3) = R(31) + 124;
    LFS(2, sp + 44);
    LFS(1, sp + 40);
    BL(0x80A99A18u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 34);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 28, R(0));
    R(4) = sp + 28;
    BL(0x80A99A2Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 32);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 24, R(0));
    R(4) = sp + 24;
    BL(0x80A99A40u, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 36);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 20, R(0));
    R(4) = sp + 20;
    BL(0x80A99A54u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80A99A60u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 220;
    BL(0x80A99A6Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80A99A78u, hle_fn_8016A220);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80A99A84u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(31) + 1348;
    BL(0x80A99A8Cu, hle_fn_80168400);
    R(3) = R(31) + 1348;
    R(5) = sp + 56;
    R(4) = 3;
    BL(0x80A99A9Cu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(2, sp + 100);
    R(3) = R(31) + 1348;
    LFS(1, sp + 84);
    R(5) = sp + 56;
    LFS(0, sp + 68);
    R(4) = 0;
    STFS(R(31) + 1996, 0);
    STFS(R(31) + 2000, 1);
    STFS(R(31) + 2004, 2);
    BL(0x80A99AC4u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(3, sp + 100);
    R(6) = 0x80AD0000u;
    LFS(2, sp + 84);
    R(0) = 0;
    LFS(0, sp + 68);
    R(3) = sp + 40;
    STFS(R(31) + 2008, 0);
    R(4) = sp + 32;
    LFS(1, R(31) + 1996);
    R(5) = 1;
    STFS(R(31) + 2012, 2);
    LFS(0, RG_RO_41C0);
    STFS(R(31) + 2016, 3);
    STFS(sp + 40, 1);
    LFS(1, R(31) + 2000);
    STFS(sp + 44, 1);
    LFS(1, R(31) + 2004);
    FS(0, F(1) - F(0));
    gm_set_u16(sp + 32, R(0));
    STFS(sp + 48, 0);
    gm_set_u16(sp + 34, R(0));
    gm_set_u16(sp + 36, R(0));
    BL(0x80A99B20u, hle_fn_80064AF0);
    LFS(3, sp + 48);
    R(3) = R(31) + 124;
    LFS(2, sp + 44);
    LFS(1, sp + 40);
    BL(0x80A99B34u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 34);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A99B48u, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 32);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A99B5Cu, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 36);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A99B70u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1412;
    R(4) = R(31) + 124;
    BL(0x80A99B7Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1412;
    R(4) = R(31) + 220;
    BL(0x80A99B88u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1412;
    R(4) = 0;
    BL(0x80A99B94u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80A99BB0: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. */
static void rg_f9BB0(GM_CTX) {
    I2_FN(0x80A99BB0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x38E40000u;
    R(8) = gm_u32(R(3) + 2020);
    R(0) = R(4) - 29127;
    NV_R(27, 0x80B00000u);
    R(0) = (uint32_t)(((uint64_t)R(0) * R(8)) >> 32);
    R(4) = 0x80370000u;
    R(5) = gm_u32(D_80377C48);
    NV_R(31, R(3));
    NV_R(27, RG_PROFILE);
    R(4) = -1;
    R(0) = rotl32(R(0), 31) & 0x7FFFFFFFu;
    R(6) = 0;
    R(0) = (uint32_t)((int32_t)R(0) * 9);
    R(7) = 32;
    R(3) = R(3) + 1316;
    NV_R(28, R(8) - R(0));
    BL(0x80A99C08u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = RG_DATA_6D18;
    R(3) = gm_u32(D_8042A038);
    R(4) = RG_DATA_6D2C;
    R(3) = R(3) + 4;
    BL(0x80A99C20u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(31) + 1344, R(3));
    NV_R(28, rotl32(R(28), 2) & 0xFFFFFFFCu);
    R(4) = RG_DATA_6C90;
    R(3) = R(31) + 1344;
    R(4) = gm_u32(R(4) + R(28));
    BL(0x80A99C38u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 36, R(3));
    NV_R(29, R(3));
    R(3) = R(31) + 1348;
    R(4) = sp + 36;
    R(5) = R(31) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A99C5Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(31) + 1348;
    BL(0x80A99C64u, hle_sub_80064BD0);
    R(4) = RG_DATA_6CF4;
    R(3) = R(31) + 1344;
    R(4) = gm_u32(R(4) + R(28));
    BL(0x80A99C74u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 28, R(3));
    NV_R(28, R(3));
    R(3) = R(31) + 1476;
    R(4) = sp + 32;
    gm_set_u32(sp + 32, R(29));
    R(5) = sp + 28;
    R(6) = R(31) + 1316;
    R(7) = 0;
    BL(0x80A99C98u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 48, R(28));
    R(3) = R(31) + 1476;
    R(4) = R(31) + 1348;
    R(5) = sp + 48;
    R(6) = 0;
    BL(0x80A99CB0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(28, 0x80AD0000u);
    R(3) = R(31) + 1348;
    LFS(1, RG_RO_41AC);
    R(4) = R(31) + 1476;
    BL(0x80A99CC4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, RG_RO_41AC);
    R(3) = R(31) + 1476;
    BL(0x80A99CD0u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(31) + 1344;
    R(4) = RG_DATA_6D34;
    BL(0x80A99CDCu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(29, R(3));
    R(3) = R(31) + 1412;
    R(4) = sp + 24;
    R(5) = R(31) + 1316;
    R(6) = 548;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A99D00u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(31) + 1412;
    BL(0x80A99D08u, hle_sub_80064BD0);
    R(3) = R(31) + 1344;
    R(4) = RG_DATA_6D34;
    BL(0x80A99D14u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(30, R(3));
    R(3) = R(31) + 1532;
    R(4) = sp + 20;
    gm_set_u32(sp + 20, R(29));
    R(5) = sp + 16;
    R(6) = R(31) + 1316;
    R(7) = 0;
    BL(0x80A99D38u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 44, R(30));
    R(3) = R(31) + 1532;
    R(4) = R(31) + 1412;
    R(5) = sp + 44;
    R(6) = 0;
    BL(0x80A99D50u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, RG_RO_41AC);
    R(3) = R(31) + 1412;
    R(4) = R(31) + 1532;
    BL(0x80A99D60u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, RG_RO_41AC);
    R(3) = R(31) + 1532;
    BL(0x80A99D6Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(31) + 1344;
    R(4) = RG_DATA_6D34;
    BL(0x80A99D78u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(30, R(3));
    R(3) = R(31) + 1936;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(29));
    R(5) = sp + 8;
    R(6) = R(31) + 1316;
    R(7) = 0;
    R(8) = 1;
    BL(0x80A99DA0u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    gm_set_u32(sp + 40, R(30));
    R(3) = R(31) + 1936;
    R(4) = R(31) + 1412;
    R(5) = sp + 40;
    R(6) = 0;
    R(7) = 0;
    BL(0x80A99DBCu, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    LFS(1, RG_RO_41AC);
    R(3) = R(31) + 1412;
    R(4) = R(31) + 1936;
    BL(0x80A99DCCu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(31) + 1316;
    BL(0x80A99DD4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(11) = sp + 80;
}

/* 0x80A99DF0: (by use) calls fn_80097B30 */
static void rg_f9DF0(GM_CTX) {
    I2_FN(0x80A99DF0u);
    NV_R(31, R(3));
    R(0) = gm_u16(R(3) + 2032);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80AD0000u;
        R(5) = 0x80AD0000u;
        R(4) = RG_RO_4168;
        R(5) = RG_RO_416C;
        BL(0x80A99E24u, hle_fn_80097B30);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u16(R(31) + 2032, R(0));
        }
        R(0) = gm_u16(R(31) + 2032);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80A99E60: (by use) calls fn_801611C0, SmoothRotation */
static void rg_f9E60(GM_CTX) {
    I2_FN(0x80A99E60u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(5));
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 840);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(4) + 4);
        LFS(1, R(4) + 0);
        FU(2) = FU(0) ^ 0x8000000000000000ull;
        BL(0x80A99E9Cu, hle_fn_801611C0);
        R(0) = R(3) + 16384;
        NV_R(31, (uint32_t)(int16_t)R(0));
    } else {
        LFS(1, R(4) + 0);
        LFS(2, R(4) + 4);
        BL(0x80A99EB4u, hle_fn_801611C0);
        R(0) = R(3) - 16384;
        NV_R(31, (uint32_t)(int16_t)R(0));
    }
    cr_cmp_s(ctx, 0, (int32_t)R(31), -3640);
    if (!CR_BIT(ctx, 1)) {
        NV_R(31, -3640);
    }
    R(0) = (uint32_t)(int16_t)R(31);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3640);
    if (!CR_BIT(ctx, 0)) {
        NV_R(31, 3640);
    }
    R(0) = (uint32_t)gm_s16(R(29) + AC_ANGLE_X);
    R(5) = R(30);
    gm_set_u16(sp + 8, R(0));
    R(3) = sp + 8;
    R(4) = (uint32_t)(int16_t)R(31);
    BL(0x80A99EF0u, hle_SmoothRotation__FPsss);
    R(0) = (uint32_t)(int16_t)gm_u16(sp + 8);
    R(3) = R(31);
    gm_set_u16(R(29) + AC_ANGLE_X, R(0));
}

/* 0x80A99F20: (by use) calls CalculateDistanceFromActorsNextPosToFurthestPlayer; 2 calls to the row's own */
static void rg_f9F20(GM_CTX) {
    I2_FN(0x80A99F20u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(31, R(3));
    BL(0x80A99F3Cu, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(3, R(3) + AC_POS_Y);
        R(4) = 0x80AD0000u;
        LFS(0, R(31) + 212);
        R(5) = 0;
        LFS(2, R(3) + AC_POS_X);
        FS(5, F(3) + F(0));
        LFS(1, R(31) + 208);
        LFS(0, R(31) + AC_POS_Y);
        FS(6, F(2) + F(1));
        LFS(2, R(31) + AC_POS_X);
        FS(7, F(5) - F(0));
        LFS(4, R(3) + AC_POS_Z);
        LFS(3, R(31) + 216);
        FS(2, F(6) - F(2));
        LFS(1, RG_RO_41A4);
        LFS(0, sp + 8);
        FS(3, F(4) + F(3));
        STFS(sp + 28, 6);
        cr_fcmp(ctx, 0, F(0), F(1));
        STFS(sp + 32, 5);
        STFS(sp + 36, 3);
        STFS(sp + 16, 2);
        STFS(sp + 20, 7);
        STFS(sp + 24, 1);
        if (CR_BIT(ctx, 0)) {
            R(5) = 1;
        }
        R(0) = gm_u8(R(31) + 840);
        cr_cmp_u(ctx, 0, R(0), R(5));
        if (!CR_BIT(ctx, 2)) {
            R(0) = 1;
            gm_set_u8(R(31) + 840, R(5));
            gm_set_u16(R(31) + 2032, R(0));
        }
        R(3) = R(31);
        R(4) = sp + 16;
        R(5) = 512;
        BL(0x80A99FD4u, hle_fn_3_F7090);
        R(3) = R(31);
        BL(0x80A99FDCu, hle_fn_3_F7020);
    }
}

/* 0x80A99FF0: initializeState_RotetionMove (daEnRotarionGhost_c::StateID_RotetionMove) */
static void rg_initializeState_RotetionMove(GM_CTX) {
    R(0) = 0;
    gm_set_u16(R(3) + 2032, R(0));
}

/* 0x80A9A000: finalizeState_RotetionMove (daEnRotarionGhost_c::StateID_RotetionMove) */
static void rg_finalizeState_RotetionMove(GM_CTX) {
}

/* 0x80A9A010: executeState_RotetionMove (daEnRotarionGhost_c::StateID_RotetionMove) */
static void rg_executeState_RotetionMove(GM_CTX) {
    I2_FN(0x80A9A010u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80A9A028u, hle_GetObjectParent);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(31) + 2020);
        R(5) = sp + 8;
        BL(0x80A9A03Cu, hle_fn_2_1329B0);
        LFS(0, sp + 8);
        STFS(R(31) + AC_POS_X, 0);
        LFS(0, sp + 12);
        STFS(R(31) + AC_POS_Y, 0);
    }
    R(12) = gm_u32(R(31) + 1636);
    R(4) = 0x80B00000u;
    R(3) = R(31) + 1636;
    R(6) = R(31) + 1996;
    R(12) = gm_u32(R(12) + 160);
    R(4) = RG_DATA_6D38;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A9A078u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A9A080u, hle_fn_3_F7150);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A9A094u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A9A0B0: hitCallback_Ice (vtable + 0x134) */
static void rg_hitCallback_Ice(GM_CTX) {
    I2_FN(0x80A9A0B0u);
    BL(0x80A9A0C0u, hle_fn_80097EA0);
    R(3) = 1;
}

/* 0x80A9A0E0: hitCallback_Fire (vtable + 0x130) */
static void rg_hitCallback_Fire(GM_CTX) {
    I2_FN(0x80A9A0E0u);
    BL(0x80A9A0F0u, fn_80097E50);
    R(3) = 1;
}

/* 0x80A9A110: dtor (vtable + 0x48) */
static void rg_dtor(GM_CTX) {
    I2_FN(0x80A9A110u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1936;
        BL(0x80A9A144u, hle___dt__Q23m3d11anmTexSrt_cFv);
        { uint32_t a_ = R(29); R(31) = a_ + 0x664u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80330000u;
            R(3) = R(31);
            R(4) = D_80329958;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x80A9A160u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x80A9A174u, hle___dt__Q23EGG6EffectFv);
            }
        }
        R(3) = R(29) + 1592;
        R(4) = -1;
        BL(0x80A9A180u, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(29); R(3) = a_ + 0x5FCu; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A9A190u, hle___dt__Q23m3d6fanm_cFv);
        }
        { uint32_t a_ = R(29); R(3) = a_ + 0x5C4u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A9A1A0u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(29) + 1412;
        R(4) = -1;
        BL(0x80A9A1ACu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1348;
        R(4) = -1;
        BL(0x80A9A1B8u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1316;
        R(4) = -1;
        BL(0x80A9A1C4u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x80A9A1D0u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80A9A1E0u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80A9A200: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, rotarionghost_static_init_9a200: static initialiser of daEnRotarionGhost_c: its state object RotetionMove 0x80B1AB50 (vtable 0x80B07038, functions from 0x80B06FE8, name 0x80B0700C) registered for destruction with 0x80A9A310) */
static void rg_staticInit(GM_CTX) {
    I2_FN(0x80A9A200u);
    gptr sp = gm_frame_sp;
    R(7) = RG_PROFILE;
    R(3) = RG_PTMF;
    R(6) = RG_PTMF + 12;
    R(5) = RG_PTMF + 24;
    R(4) = RG_STR_ROTETIONMOVE;
    NV_R(29, 0x80B20000u);
    NV_R(30, gm_u32(RG_PTMF));
    R(10) = gm_u32(RG_PTMF + 12);
    R(12) = gm_u32(RG_PTMF + 4);
    R(11) = gm_u32(RG_PTMF + 8);
    R(3) = RG_BSS_AB50;
    R(9) = gm_u32(RG_PTMF + 16);
    R(8) = gm_u32(RG_PTMF + 20);
    R(7) = gm_u32(RG_PTMF + 24);
    R(6) = gm_u32(RG_PTMF + 28);
    R(0) = gm_u32(RG_PTMF + 32);
    gm_set_u32(sp + 8, R(30));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A9A284u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B00000u);
    R(3) = RG_BSS_AB50;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, RG_DATA_7038);
    R(12) = gm_u32(sp + 36);
    R(4) = 0x80AA0000u;
    R(11) = gm_u32(sp + 40);
    R(5) = 0x80B20000u;
    R(10) = gm_u32(sp + 20);
    R(4) = D_80A9A310;
    R(9) = gm_u32(sp + 24);
    R(5) = RG_BSS_AB40;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(RG_BSS_AB50, R(30));
    gm_set_u32(RG_BSS_AB5C, R(31));
    gm_set_u32(RG_BSS_AB60, R(12));
    gm_set_u32(RG_BSS_AB64, R(11));
    gm_set_u32(RG_BSS_AB68, R(10));
    gm_set_u32(RG_BSS_AB6C, R(9));
    gm_set_u32(RG_BSS_AB70, R(8));
    gm_set_u32(RG_BSS_AB74, R(7));
    gm_set_u32(RG_BSS_AB78, R(6));
    gm_set_u32(RG_BSS_AB7C, R(0));
    BL(0x80A9A2F0u, __register_global_object_809A2E40);
}

/* ================================================================== daEnRouletBlock_c (rb, linked 0x80A9A490-0x80A9B6DF) */

/* 0x80A9A490: the profile's build (EN_RULETBLOCK): new daEnRouletBlock_c, its constructor inlined */
static void rb_build(GM_CTX) {
    I2_FN(0x80A9A490u);
    R(3) = 2008;
    BL(0x80A9A4B0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A9A4C0u, hle___ct__5dEn_cFv);
        R(4) = 0x80300000u;
        R(3) = R(29) + 1332;
        R(4) = D_80301EA8;
        gm_set_u32(R(29) + FB_VTABLE, R(4));
        BL(0x80A9A4D4u, hle___ct__9dBg_ctr_cFv);
        R(4) = 0x80B00000u;
        R(3) = R(29) + 1688;
        R(4) = RB_VTABLE;
        gm_set_u32(R(29) + FB_VTABLE, R(4));
        BL(0x80A9A4E8u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1716, R(30));
        R(3) = R(29) + 1720;
        BL(0x80A9A4F8u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1784;
        BL(0x80A9A500u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(29) + 1848, R(30));
        NV_R(31, D_803295D8);
        R(3) = R(29) + 1864;
        gm_set_u32(R(29) + 1852, R(31));
        gm_set_u32(R(29) + 1856, R(30));
        gm_set_u32(R(29) + 1860, R(30));
        BL(0x80A9A520u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(29) + 1852, R(3));
        R(3) = R(29) + 1908;
        gm_set_u32(R(29) + 1892, R(30));
        gm_set_u32(R(29) + 1896, R(31));
        gm_set_u32(R(29) + 1900, R(30));
        gm_set_u32(R(29) + 1904, R(30));
        BL(0x80A9A544u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(29) + 1896, R(3));
        gm_set_u32(R(29) + 1936, R(30));
    }
    R(3) = R(29);
}

/* 0x80A9A580: a state's base StateID (sFStateVirtualID_c: returns mNoState__12dStateBase_c, 0x80377A04) - (gm_en_enemies.c, rouletblock_base_state_wait_9a580: returns dStateBase_c::mNoState 0x80377A04, the base of daEnRouletBlock_c::StateID_Wait) */
static void rb_superID_Wait(GM_CTX) {
    R(3) = D_80377A04;
}

/* 0x80A9A590: create (vtable + 0x8) */
static void rb_create(GM_CTX) {
    I2_FN(0x80A9A590u);
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    R(0) = 0;
    NV_R(31, RB_RO_41C8);
    NV_R(30, R(3));
    LFS(0, RB_RO_41CC);
    STFS(R(3) + AC_POS_Z, 0);
    LFS(1, R(3) + AC_POS_X);
    gm_set_u8(R(3) + 2001, R(0));
    LFS(2, R(3) + AC_POS_Y);
    R(4) = gm_u32(D_8042A1C8);
    R(3) = gm_u32(D_80429F30);
    R(4) = gm_u8(R(4) + 4622);
    BL(0x80A9A5E0u, RestoreObjectState_800B0FD0);
    R(0) = R(3) & 0xFFFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        R(0) = 1;
        R(4) = gm_u32(D_80429D14);
        R(3) = gm_u8(R(4) + 0);
        R(3) = R(3) | 0x1u;
        gm_set_u8(R(4) + 0, R(3));
        gm_set_u8(R(30) + 2001, R(0));
    }
    R(0) = gm_u32(R(30) + 4);
    R(3) = R(30);
    R(0) = R(0) & 0x3u;
    gm_set_u32(R(30) + 1992, R(0));
    BL(0x80A9A618u, hle_fn_3_F7BB0);
    R(0) = gm_u8(R(30) + 2001);
    LFS(4, RB_RO_41D0);
    LFS(7, R(30) + AC_POS_X);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(6, R(30) + AC_POS_Y);
    LFS(5, R(30) + AC_POS_Z);
    LFS(3, RB_RO_41D4);
    LFS(2, RB_RO_41D8);
    LFS(1, RB_RO_41DC);
    LFS(0, RB_RO_41E0);
    STFS(R(30) + 1980, 7);
    STFS(R(30) + 1984, 6);
    STFS(R(30) + 1988, 5);
    STFS(R(30) + AC_SCALE_X, 4);
    STFS(R(30) + AC_SCALE_Y, 4);
    STFS(R(30) + AC_SCALE_Z, 4);
    STFS(R(30) + 1968, 4);
    STFS(R(30) + 1972, 4);
    STFS(R(30) + 1976, 4);
    STFS(R(30) + 1940, 3);
    STFS(R(30) + 1944, 2);
    STFS(R(30) + 1948, 1);
    STFS(R(30) + 1952, 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u32(R(30) + 1956, R(0));
        gm_set_u32(R(30) + 1960, R(0));
        gm_set_u32(R(30) + 1964, R(0));
    } else {
        R(5) = 0x80020000u;
        R(4) = 0x80020000u;
        R(3) = 0x80020000u;
        R(5) = D_80020BF0;
        R(4) = D_80020E70;
        R(3) = D_80021010;
        gm_set_u32(R(30) + 1956, R(5));
        gm_set_u32(R(30) + 1960, R(4));
        gm_set_u32(R(30) + 1964, R(3));
    }
    R(7) = gm_u8(R(30) + 911);
    R(4) = R(30);
    R(3) = R(30) + 1332;
    R(5) = R(30) + 1940;
    R(8) = R(30) + 1968;
    R(6) = 3;
    BL(0x80A9A6CCu, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(0) = gm_u8(R(30) + 2001);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 96;
        gm_set_u32(R(30) + 1540, R(0));
        R(4) = 0x80B20000u;
        R(3) = R(30);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = RB_BSS_ABD0;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A9A6FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(0) = 608;
        gm_set_u32(R(30) + 1540, R(0));
        R(4) = 0x80B20000u;
        R(3) = R(30);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = RB_BSS_AB8C;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A9A724u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(6) = 0x80020000u;
    R(5) = 0x80020000u;
    R(4) = 0x80020000u;
    R(3) = R(30) + 1332;
    R(6) = D_80021180;
    R(5) = D_80021170;
    R(4) = D_800211A0;
    gm_set_u32(R(30) + 1408, R(6));
    gm_set_u32(R(30) + 1412, R(5));
    gm_set_u32(R(30) + 1416, R(4));
    BL(0x80A9A750u, hle_entry__9dBg_ctr_cFv);
    R(0) = 1;
    gm_set_u32(R(30) + 308, R(0));
    LFS(1, R(30) + AC_POS_Y);
    R(3) = R(30);
    BL(0x80A9A764u, blockInit__15daEnBlockMain_cFf_80021690);
    R(0) = 0;
    gm_set_u8(R(30) + 1674, R(0));
    R(3) = R(30);
    BL(0x80A9A774u, hle_fn_3_F7A30);
    LFS(0, RB_RO_41E0);
    R(3) = 1;
    STFS(R(30) + 800, 0);
    STFS(R(30) + 804, 0);
}

/* 0x80A9A7A0: execute (vtable + 0x20) */
static void rb_execute(GM_CTX) {
    I2_FN(0x80A9A7A0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A9A7C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1332;
    BL(0x80A9A7D0u, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x80A9A7D8u, hle_fn_3_F7AB0);
    R(3) = R(31);
    BL(0x80A9A7E0u, blockUpdate__15daEnBlockMain_cFv_800217B0);
    R(3) = 1;
}

/* 0x80A9A800: draw (vtable + 0x2C) */
static void rb_draw(GM_CTX) {
    I2_FN(0x80A9A800u);
    R(0) = gm_u8(R(3) + 2001);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        { uint32_t ea_ = R(3) + 1720; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A9A828u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        { uint32_t ea_ = R(3) + 1784; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A9A83Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80A9A850: doDelete (vtable + 0x14) */
static void rb_doDelete(GM_CTX) {
    I2_FN(0x80A9A850u);
    R(3) = R(3) + 1332;
    BL(0x80A9A864u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x80A9A880: (by use) calls fn_80064AF0, PSMTXTrans, applyRotationY, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d, calcWorld__Q23m3d5mdl_cFb */
static void rb_fA880(GM_CTX) {
    I2_FN(0x80A9A880u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 12;
    NV_R(31, R(3));
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 20, 2);
    STFS(sp + 24, 1);
    STFS(sp + 28, 0);
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
    gm_set_u16(sp + 12, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
    gm_set_u16(sp + 14, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    R(3) = sp + 20;
    gm_set_u16(sp + 16, R(0));
    BL(0x80A9A8D4u, hle_fn_80064AF0);
    R(3) = 0x80AD0000u;
    LFS(0, sp + 24);
    LFS(2, RB_RO_41DC);
    R(3) = R(31) + 124;
    LFS(3, sp + 28);
    FS(2, F(2) + F(0));
    LFS(1, sp + 20);
    BL(0x80A9A8F4u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 14);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A9A908u, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u8(R(31) + 2001);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31) + 1720;
        R(4) = R(31) + 124;
        BL(0x80A9A920u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(31) + 1720;
        R(4) = R(31) + 220;
        BL(0x80A9A92Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        R(3) = R(31) + 1720;
        R(4) = 0;
        BL(0x80A9A938u, hle_calcWorld__Q23m3d5mdl_cFb);
    } else {
        R(3) = R(31) + 1784;
        R(4) = R(31) + 124;
        BL(0x80A9A948u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(31) + 1784;
        R(4) = R(31) + 220;
        BL(0x80A9A954u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        R(3) = R(31) + 1784;
        R(4) = 0;
        BL(0x80A9A960u, hle_calcWorld__Q23m3d5mdl_cFb);
    }
}

/* 0x80A9A980: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc ..; 1 virtual / pointer call */
static void rb_fA980(GM_CTX) {
    I2_FN(0x80A9A980u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    NV_R(28, 0x80B00000u);
    R(5) = gm_u32(D_80377C48);
    NV_R(27, R(3));
    NV_R(28, RB_PROFILE);
    R(4) = -1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 1688;
    BL(0x80A9A9BCu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = RB_DATA_707C;
    R(3) = gm_u32(D_8042A038);
    R(4) = RB_DATA_7098;
    R(3) = R(3) + 4;
    BL(0x80A9A9D4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(27) + 1716, R(3));
    R(3) = R(27) + 1716;
    R(4) = RB_DATA_7098;
    BL(0x80A9A9E4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 28, R(3));
    NV_R(29, R(3));
    R(3) = R(27) + 1720;
    R(4) = sp + 28;
    R(5) = R(27) + 1688;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A9AA08u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(27) + 1720;
    BL(0x80A9AA10u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(27) + 1716;
    R(4) = RB_DATA_7098;
    BL(0x80A9AA1Cu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(27) + 1848, R(3));
    R(4) = sp + 24;
    R(5) = sp + 20;
    R(6) = R(27) + 1688;
    gm_set_u32(sp + 20, R(3));
    R(3) = R(27) + 1852;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 24, R(29));
    BL(0x80A9AA44u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(0) = gm_u32(R(27) + 1848);
    R(3) = R(27) + 1852;
    gm_set_u32(sp + 36, R(0));
    R(4) = R(27) + 1720;
    R(5) = sp + 36;
    R(6) = 0;
    R(7) = 1;
    BL(0x80A9AA64u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(27) + 1720);
    R(3) = R(27) + 1720;
    R(4) = R(27) + 1852;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A9AA7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80AD0000u;
    R(3) = R(27) + 1852;
    LFS(1, RB_RO_41E0);
    R(4) = 0;
    BL(0x80A9AA90u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    NV_R(30, 0x80AD0000u);
    R(3) = R(27) + 1852;
    LFS(1, RB_RO_41D0);
    R(4) = 0;
    BL(0x80A9AAA4u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(27) + 1716;
    R(4) = RB_DATA_70A8;
    BL(0x80A9AAB0u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    NV_R(31, R(3));
    R(3) = R(27) + 1896;
    R(4) = sp + 16;
    gm_set_u32(sp + 16, R(29));
    R(5) = sp + 12;
    R(6) = R(27) + 1688;
    R(7) = 0;
    R(8) = 1;
    BL(0x80A9AAD8u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    gm_set_u32(sp + 32, R(31));
    R(3) = R(27) + 1896;
    R(4) = R(27) + 1720;
    R(5) = sp + 32;
    R(6) = 0;
    R(7) = 0;
    BL(0x80A9AAF4u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    LFS(1, RB_RO_41D0);
    R(3) = R(27) + 1720;
    R(4) = R(27) + 1896;
    BL(0x80A9AB04u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(27) + 1716;
    R(4) = RB_DATA_70C0;
    BL(0x80A9AB10u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(27) + 1784;
    R(4) = sp + 8;
    R(5) = R(27) + 1688;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A9AB30u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(27) + 1784;
    BL(0x80A9AB38u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(27) + 1688;
    BL(0x80A9AB40u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(11) = sp + 64;
}

/* 0x80A9AB60: (by use) calls blockResult, fn_80022600; 1 call to the row's own; 4 virtual / pointer calls */
static void rb_fAB60(GM_CTX) {
    I2_FN(0x80A9AB60u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A9AB88u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = RB_BSS_AB8C;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A9ABA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80A9ABB8u, blockResult__15daEnBlockMain_cFv_800212C0);
        R(0) = R(3) & 0xFFu;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(4) = 0x80350000u;
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = D_80352A34;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A9ABE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = 2;
                R(0) = 0;
                gm_set_u8(R(31) + 1674, R(3));
                gm_set_u8(R(31) + 1673, R(0));
            } else {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(4) = 0x80350000u;
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = D_80352A74;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A9AC14u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = 1;
                gm_set_u8(R(31) + 1674, R(0));
                gm_set_u8(R(31) + 1673, R(0));
            }
            R(0) = gm_u8(R(31) + 1677);
            LFS(0, R(31) + AC_POS_Z);
            LFS(1, R(31) + AC_POS_Y);
            cr_cmp_u(ctx, 0, R(0), 0x2u);
            LFS(2, R(31) + AC_POS_X);
            STFS(sp + 8, 2);
            STFS(sp + 12, 1);
            STFS(sp + 16, 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = 0x80AD0000u;
                LFS(0, RB_RO_41E4);
                FS(0, F(1) + F(0));
                STFS(sp + 12, 0);
            } else {
                R(3) = 0x80AD0000u;
                LFS(0, RB_RO_41E4);
                FS(0, F(1) - F(0));
                STFS(sp + 12, 0);
            }
            LFS(2, sp + 8);
            R(3) = R(31);
            LFS(1, sp + 12);
            LFS(0, sp + 16);
            STFS(sp + 24, 2);
            STFS(sp + 28, 1);
            STFS(sp + 32, 0);
            R(0) = gm_u8(R(31) + 1684);
            gm_set_u8(sp + 36, R(0));
            BL(0x80A9AC90u, hle_fn_3_F7F10);
            R(0) = 0;
            gm_set_u32(sp + 40, R(3));
            R(4) = 2;
            R(3) = R(31);
            gm_set_u8(sp + 44, R(4));
            R(4) = sp + 24;
            gm_set_u8(sp + 45, R(0));
            gm_set_u8(sp + 46, R(0));
            BL(0x80A9ACB4u, fn_80022600);
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80A9ACE0: (by use) calls getFrameForEntry__Q23m3d11anmTexPat_cFi */
static void rb_fACE0(GM_CTX) {
    I2_FN(0x80A9ACE0u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    R(3) = R(3) + 1852;
    BL(0x80A9ACF8u, hle_getFrameForEntry__Q23m3d11anmTexPat_cFi);
    FU(0) = fctiw_bits(F(1), 1);
    R(3) = RB_RO_41E8;
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 12);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = gm_u32(R(3) + R(0));
}

/* 0x80A9AD30: (by use) calls fn_80022770, fn_80022390, fn_80022780, fn_800226D0; 1 call to the row's own */
static void rb_fAD30(GM_CTX) {
    I2_FN(0x80A9AD30u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x80A9AD4Cu, hle_fn_3_F7F10);
    NV_R(31, R(3));
    R(3) = R(30);
    R(4) = R(31);
    BL(0x80A9AD5Cu, fn_80022770);
    R(0) = R(3) & 0xFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x80A9AD6Cu, fn_80022390);
        R(0) = gm_u8(R(30) + 1677);
        R(5) = R(3);
        LFS(0, R(30) + AC_POS_Z);
        LFS(1, R(30) + AC_POS_Y);
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        LFS(2, R(30) + AC_POS_X);
        STFS(sp + 8, 2);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
        if (CR_BIT(ctx, 2)) {
            R(4) = 0x80AD0000u;
            LFS(0, RB_RO_41E4);
            FS(0, F(1) + F(0));
            STFS(sp + 12, 0);
        } else {
            R(4) = 0x80AD0000u;
            LFS(0, RB_RO_41E4);
            FS(0, F(1) - F(0));
            STFS(sp + 12, 0);
        }
        LFS(2, sp + 8);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        LFS(1, sp + 12);
        R(3) = 2;
        LFS(0, sp + 16);
        R(0) = 0;
        STFS(sp + 24, 2);
        STFS(sp + 28, 1);
        STFS(sp + 32, 0);
        R(4) = gm_u8(R(30) + 1684);
        gm_set_u8(sp + 36, R(4));
        gm_set_u32(sp + 40, R(31));
        gm_set_u8(sp + 44, R(3));
        gm_set_u8(sp + 45, R(0));
        gm_set_u8(sp + 46, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = sp + 24;
            R(6) = 0;
            BL(0x80A9AE08u, fn_80022780);
        } else {
            R(3) = R(30);
            R(4) = sp + 24;
            BL(0x80A9AE18u, fn_800226D0);
        }
    }
}

/* 0x80A9AE30: (by use) calls setFrameForEntry__Q23m3d11anmTexPat_cFfi, cvtSndObjctPos, startSound */
static void rb_fAE30(GM_CTX) {
    I2_FN(0x80A9AE30u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 1996);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1996, R(0));
    } else {
        R(4) = gm_u8(R(3) + 2000);
        R(5) = 0x80AD0000u;
        R(0) = gm_u32(R(3) + 1992);
        R(7) = 9;
        R(4) = R(4) + 1;
        R(5) = RB_RO_4208;
        R(6) = R(4) & 0x3u;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(0) = R(0) + R(6);
        gm_set_u32(R(3) + 1996, R(7));
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = 0;
        gm_set_u8(R(3) + 2000, R(6));
        R(3) = R(3) + 1852;
        LFS(1, R(5) + R(0));
        BL(0x80A9AEA0u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(D_80429D60));
        R(4) = R(30) + 172;
        BL(0x80A9AEB4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 630;
        R(6) = 0;
        BL(0x80A9AEC8u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    }
}

/* 0x80A9AEE0: (by use) calls StoreObjectState; 1 call to the row's own; 1 virtual / pointer call */
static void rb_fAEE0(GM_CTX) {
    I2_FN(0x80A9AEE0u);
    R(4) = 0;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 2001);
    LFS(0, R(3) + 1584);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(R(3) + AC_POS_Y, 0);
    gm_set_u8(R(3) + 1653, R(4));
    gm_set_u8(R(3) + 1654, R(4));
    gm_set_u8(R(3) + 1655, R(4));
    gm_set_u8(R(3) + 1656, R(4));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 1540);
        R(9) = 0x80020000u;
        R(8) = 0x80020000u;
        R(7) = 0x80020000u;
        R(9) = D_80021140;
        R(0) = R(0) & 0xFFFFFDFFu;
        R(8) = D_80021150;
        R(7) = D_80021160;
        gm_set_u32(R(3) + 1956, R(9));
        R(4) = 0x80430000u;
        R(6) = 0x80430000u;
        LFS(1, R(31) + 1980);
        gm_set_u32(R(3) + 1960, R(8));
        R(5) = 1;
        LFS(2, R(31) + 1984);
        gm_set_u32(R(3) + 1964, R(7));
        gm_set_u32(R(3) + 1396, R(9));
        gm_set_u32(R(3) + 1400, R(8));
        gm_set_u32(R(3) + 1404, R(7));
        gm_set_u32(R(3) + 1540, R(0));
        R(4) = gm_u32(D_8042A1C8);
        R(3) = gm_u32(D_80429F30);
        R(4) = gm_u8(R(4) + 4622);
        BL(0x80A9AF7Cu, StoreObjectState_800B1100);
        R(3) = R(31);
        BL(0x80A9AF84u, hle_fn_3_F7F60);
    }
    R(3) = 1;
    R(0) = 0;
    gm_set_u8(R(31) + 2001, R(3));
    R(4) = 0x80B20000u;
    R(3) = R(31);
    gm_set_u8(R(31) + 1674, R(0));
    R(4) = RB_BSS_ABD0;
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A9AFB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A9AFD0: calledWhenUpMoveExecutes (vtable + 0x288) (daEnBlockMain_c's slot: calledWhenUpMoveExecutes) */
static void rb_calledWhenUpMoveExecutes(GM_CTX) {
    LFS(1, R(3) + 1584);
    LFS(0, R(3) + AC_POS_Y);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2)) return;
    hle_fn_3_F8110(ctx, base); return;
}

/* 0x80A9AFE8: (by use) no calls */
static void rb_fAFE8(GM_CTX) {
}

/* 0x80A9AFF0: calledWhenDownMoveExecutes (vtable + 0x290) (daEnBlockMain_c's slot: calledWhenDownMoveExecutes) */
static void rb_calledWhenDownMoveExecutes(GM_CTX) {
    LFS(1, R(3) + 1584);
    LFS(0, R(3) + AC_POS_Y);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2)) return;
    hle_fn_3_F8110(ctx, base); return;
}

/* 0x80A9B008: (by use) no calls */
static void rb_fB008(GM_CTX) {
}

/* 0x80A9B010: initializeState_Wait (daEnRouletBlock_c::StateID_Wait, a virtual: its PTMF {0, vtable + 0x2EC}) */
static void rb_initializeState_Wait(GM_CTX) {
}

/* 0x80A9B020: finalizeState_Wait (daEnRouletBlock_c::StateID_Wait, a virtual: its PTMF {0, vtable + 0x2F4}) */
static void rb_finalizeState_Wait(GM_CTX) {
}

/* 0x80A9B030: executeState_Wait (daEnRouletBlock_c::StateID_Wait, a virtual: its PTMF {0, vtable + 0x2F0}) */
static void rb_executeState_Wait(GM_CTX) {
    I2_FN(0x80A9B030u);
    NV_R(31, R(3));
    BL(0x80A9B048u, hle_fn_3_F7D90);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80A9B058u, hle_fn_3_F8060);
        R(12) = gm_u32(R(31) + 1896);
        R(3) = R(31) + 1896;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A9B06Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A9B080: initializeState_HitEnd (daEnRouletBlock_c::StateID_HitEnd) */
static void rb_initializeState_HitEnd(GM_CTX) {
}

/* 0x80A9B090: finalizeState_HitEnd (daEnRouletBlock_c::StateID_HitEnd) */
static void rb_finalizeState_HitEnd(GM_CTX) {
}

/* 0x80A9B0A0: executeState_HitEnd (daEnRouletBlock_c::StateID_HitEnd) */
static void rb_executeState_HitEnd(GM_CTX) {
}

/* 0x80A9B0B0: dtor (vtable + 0x48) */
static void rb_dtor(GM_CTX) {
    I2_FN(0x80A9B0B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1896;
        BL(0x80A9B0E0u, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(30) + 1852;
        R(4) = -1;
        BL(0x80A9B0ECu, hle___dt__Q23m3d11anmTexPat_cFv);
        R(3) = R(30) + 1784;
        R(4) = -1;
        BL(0x80A9B0F8u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1720;
        R(4) = -1;
        BL(0x80A9B104u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1688;
        R(4) = -1;
        BL(0x80A9B110u, __dt__16dHeapAllocator_cFv_80069060);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30) + 1332;
            R(4) = -1;
            BL(0x80A9B124u, hle___dt__9dBg_ctr_cFv);
            R(3) = R(30);
            R(4) = 0;
            BL(0x80A9B130u, hle___dt__5dEn_cFv);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A9B140u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80A9B160: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, rouletblock_static_init_9b160: static initialiser of daEnRouletBlock_c: Wait 0x80B1AB8C as an sFStateVirtualID_c (vtable 0x80B0745C, base from fn_3_F77B0) and HitEnd 0x80B1ABD0 as an sFStateID_c (vtable 0x80B07490), functions from 0x80B073D0, named (0x80B07418, 0x80B07438) and registered for destruction) */
static void rb_staticInit(GM_CTX) {
    I2_FN(0x80A9B160u);
    gptr sp = gm_frame_sp;
    NV_R(30, 0x80B00000u);
    NV_R(29, 0x80B20000u);
    NV_R(30, RB_PROFILE);
    R(5) = RB_PTMF;
    R(11) = gm_u32(RB_PTMF);
    R(4) = RB_PTMF + 12;
    R(3) = RB_PTMF + 24;
    R(10) = gm_u32(RB_PTMF + 4);
    NV_R(29, RB_BSS_AB80);
    R(9) = gm_u32(RB_PTMF + 8);
    NV_R(27, RB_DATA_7418);
    R(8) = gm_u32(RB_PTMF + 12);
    R(7) = gm_u32(RB_PTMF + 16);
    R(6) = gm_u32(RB_PTMF + 20);
    R(5) = gm_u32(RB_PTMF + 24);
    R(4) = gm_u32(RB_PTMF + 28);
    R(0) = gm_u32(RB_PTMF + 32);
    gm_set_u32(sp + 44, R(11));
    gm_set_u32(sp + 48, R(10));
    gm_set_u32(sp + 52, R(9));
    gm_set_u32(sp + 56, R(8));
    gm_set_u32(sp + 60, R(7));
    gm_set_u32(sp + 64, R(6));
    gm_set_u32(sp + 68, R(5));
    gm_set_u32(sp + 72, R(4));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A9B1E0u, hle_fn_3_F77B0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = RB_BSS_AB8C;
    BL(0x80A9B1F0u, hle___ct__12dStateBase_cFPCc);
    R(3) = RB_BSS_AB8C;
    NV_R(27, gm_u32(sp + 68));
    NV_R(28, gm_u32(sp + 72));
    R(6) = 0x80B00000u;
    R(12) = gm_u32(sp + 76);
    R(6) = RB_DATA_745C;
    R(11) = gm_u32(sp + 56);
    NV_R(31, 0x80B00000u);
    R(10) = gm_u32(sp + 60);
    R(4) = 0x80AA0000u;
    R(9) = gm_u32(sp + 64);
    NV_R(31, RB_DATA_7490);
    R(8) = gm_u32(sp + 44);
    R(4) = D_80A9B3A0;
    R(7) = gm_u32(sp + 48);
    R(5) = RB_BSS_AB80;
    R(0) = gm_u32(sp + 52);
    gm_set_u32(RB_BSS_AB98, R(27));
    gm_set_u32(RB_BSS_AB9C, R(28));
    gm_set_u32(RB_BSS_ABA0, R(12));
    gm_set_u32(RB_BSS_ABA4, R(11));
    gm_set_u32(RB_BSS_ABA8, R(10));
    gm_set_u32(RB_BSS_ABAC, R(9));
    gm_set_u32(RB_BSS_ABB0, R(8));
    gm_set_u32(RB_BSS_ABB4, R(7));
    gm_set_u32(RB_BSS_ABB8, R(0));
    gm_set_u32(RB_BSS_AB8C, R(6));
    gm_set_u32(RB_BSS_ABBC, R(26));
    BL(0x80A9B264u, __register_global_object_809A2E40);
    R(3) = RB_PTMF + 36;
    R(6) = RB_PTMF + 48;
    R(5) = RB_PTMF + 60;
    NV_R(28, gm_u32(RB_PTMF + 36));
    R(12) = gm_u32(RB_PTMF + 40);
    R(4) = RB_DATA_7438;
    R(11) = gm_u32(RB_PTMF + 44);
    R(3) = RB_BSS_ABD0;
    R(10) = gm_u32(RB_PTMF + 48);
    R(9) = gm_u32(RB_PTMF + 52);
    R(8) = gm_u32(RB_PTMF + 56);
    R(7) = gm_u32(RB_PTMF + 60);
    R(6) = gm_u32(RB_PTMF + 64);
    R(0) = gm_u32(RB_PTMF + 68);
    gm_set_u32(sp + 8, R(28));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A9B2C4u, hle___ct__12dStateBase_cFPCc);
    R(3) = RB_BSS_ABD0;
    NV_R(30, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = 0x80AA0000u;
    R(11) = gm_u32(sp + 40);
    R(7) = R(28);
    R(10) = gm_u32(sp + 20);
    R(4) = D_80A9B340;
    R(9) = gm_u32(sp + 24);
    R(5) = RB_BSS_ABC0;
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(RB_BSS_ABD0, R(31));
    gm_set_u32(RB_BSS_ABDC, R(30));
    gm_set_u32(RB_BSS_ABE0, R(12));
    gm_set_u32(RB_BSS_ABE4, R(11));
    gm_set_u32(RB_BSS_ABE8, R(10));
    gm_set_u32(RB_BSS_ABEC, R(9));
    gm_set_u32(RB_BSS_ABF0, R(8));
    gm_set_u32(RB_BSS_ABF4, R(7));
    gm_set_u32(RB_BSS_ABF8, R(6));
    gm_set_u32(RB_BSS_ABFC, R(0));
    BL(0x80A9B324u, __register_global_object_809A2E40);
    R(11) = sp + 112;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void en15_test_hook(GM_CTX);   /* (below: RT_TEST_EN15, RT_GM_SELFTEST=en15) */
GM_HLE_INT (fn_3_EA820, A(0), PPP_SIZE) { ppp_build(GM_PASS); }
GM_HLE_INT (fn_3_EA870, A(0), PPP_SIZE) { ppp_create(GM_PASS); }
GM_HLE_INT (fn_3_EAA20, A(0), PPP_SIZE) { ppp_execute(GM_PASS); }
GM_HLE_INT (fn_3_EAA80, A(0), PPP_SIZE) { ppp_draw(GM_PASS); }
GM_HLE_INT (fn_3_EAA90, A(0), PPP_SIZE) { ppp_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_EAAA0, A(0), PPP_SIZE) { ppp_fD870(GM_PASS); }
GM_HLE_VOID(fn_3_EAB30, A(0), PPP_SIZE) { ppp_fD900(GM_PASS); }
GM_HLE_VOID(fn_3_EABF0, A(0), PPP_SIZE) { ppp_fD9C0(GM_PASS); }
GM_HLE_VOID(fn_3_EACC0, A(0), PPP_SIZE) { ppp_fDA90(GM_PASS); }
GM_HLE_VOID(fn_3_EADE0, A(0), PPP_SIZE) { ppp_fDBB0(GM_PASS); }
GM_HLE_VOID(fn_3_EAF00, A(0), PPP_SIZE) { ppp_fDCD0(GM_PASS); }
GM_HLE_VOID(fn_3_EAFE0, A(0), PPP_SIZE) { ppp_fDDB0(GM_PASS); }
GM_HLE_VOID(fn_3_EB110, A(0), PPP_SIZE) { ppp_fDEE0(GM_PASS); }
GM_HLE_VOID(fn_3_EB240, A(0), PPP_SIZE) { ppp_fE010(GM_PASS); }
GM_HLE_VOID(fn_3_EB2E0, A(0), PPP_SIZE) { ppp_fE0B0(GM_PASS); }
GM_HLE_VOID(fn_3_EB340, A(0), PPP_SIZE) { ppp_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_EB350, A(0), PPP_SIZE) { ppp_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_EB360, A(0), PPP_SIZE) { ppp_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_3_EB620, A(0), PPP_SIZE) { ppp_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_EB680, PPP_SID_BASE, PPP_SID_LEN) { ppp_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_EB910, A(0), RPC_SIZE) { rpc_build(GM_PASS); }
GM_HLE_VOID(fn_3_EB940, A(0), RPC_SIZE) { rpc_fE710(GM_PASS); }
GM_HLE_VOID(fn_3_EBA60, A(0), RPC_SIZE) { rpc_fE830(GM_PASS); }
GM_HLE_VOID(fn_3_EBAA0, A(0), RPC_SIZE) { rpc_fE870(GM_PASS); }
GM_HLE_VOID(fn_3_EBAE0, A(0), RPC_SIZE) { rpc_fE8B0(GM_PASS); }
GM_HLE_INT (fn_3_EBB40, A(0), RPC_SIZE) { rpc_c3_vf8(GM_PASS); }
GM_HLE_INT (fn_3_EBBB0, A(0), RPC_SIZE) { rpc_c2_vf8(GM_PASS); }
GM_HLE_INT (fn_3_EBC40, A(0), RPC_SIZE) { rpc_c1_vf8(GM_PASS); }
GM_HLE_INT (fn_3_EBCD0, A(0), RPC_SIZE) { rpc_dtor(GM_PASS); }
GM_HLE_INT (fn_3_EBDA0, A(0), RPC_SIZE) { rpc_create(GM_PASS); }
GM_HLE_VOID(fn_3_EC0A0, A(0), RPC_SIZE) { rpc_changeState(GM_PASS); }
GM_HLE_INT (fn_3_EC0B0, A(0), RPC_SIZE) { rpc_c1_vf18(GM_PASS); }
GM_HLE_INT (fn_3_EC0D0, A(0), RPC_SIZE) { rpc_execute(GM_PASS); }
GM_HLE_VOID(fn_3_EC1C0, A(0), RPC_SIZE) { rpc_c1_vf10(GM_PASS); }
GM_HLE_INT (fn_3_EC1E0, A(0), RPC_SIZE) { rpc_draw(GM_PASS); }
GM_HLE_INT (fn_3_EC290, A(0), RPC_SIZE) { rpc_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_EC2C0, A(0), RPC_SIZE) { rpc_fF090(GM_PASS); }
GM_HLE_VOID(fn_3_EC304, A(0), RPC_SIZE) { rpc_fF0D4(GM_PASS); }
GM_HLE_VOID(fn_3_EC310, A(0), RPC_SIZE) { rpc_fF0E0(GM_PASS); }
GM_HLE_VOID(fn_3_EC354, A(0), RPC_SIZE) { rpc_fF124(GM_PASS); }
GM_HLE_VOID(fn_3_EC360, A(0), RPC_SIZE) { rpc_fF130(GM_PASS); }
GM_HLE_VOID(fn_3_EC3EC, A(0), RPC_SIZE) { rpc_fF1BC(GM_PASS); }
GM_HLE_VOID(fn_3_EC3F0, A(0), RPC_SIZE) { rpc_fF1C0(GM_PASS); }
GM_HLE_VOID(fn_3_EC520, A(0), RPC_SIZE) { rpc_fF2F0(GM_PASS); }
GM_HLE_VOID(fn_3_EC6A0, A(0), RPC_SIZE) { rpc_initializeState_WaitCtParent(GM_PASS); }
GM_HLE_VOID(fn_3_EC6B0, A(0), RPC_SIZE) { rpc_finalizeState_WaitCtParent(GM_PASS); }
GM_HLE_VOID(fn_3_EC6C0, A(0), RPC_SIZE) { rpc_executeState_WaitCtParent(GM_PASS); }
GM_HLE_VOID(fn_3_EC760, A(0), RPC_SIZE) { rpc_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_EC7E0, A(0), RPC_SIZE) { rpc_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_EC7F0, A(0), RPC_SIZE) { rpc_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_3_EC880, A(0), RPC_SIZE) { rpc_c1_vfC(GM_PASS); }
GM_HLE_INT (fn_3_EC8A0, A(0), RPC_SIZE) { rpc_c1_vf14(GM_PASS); }
GM_HLE_VOID(fn_3_EC910, A(0), RPC_SIZE) { rpc_c1_vf38(GM_PASS); }
GM_HLE_VOID(fn_3_EC930, A(0), RPC_SIZE) { rpc_c1_vf34(GM_PASS); }
GM_HLE_VOID(fn_3_EC990, A(0), RPC_SIZE) { rpc_c1_vf28(GM_PASS); }
GM_HLE_INT (fn_3_EC9B0, A(0), RPC_SIZE) { rpc_c1_vf2C(GM_PASS); }
GM_HLE_VOID(fn_3_EC9D0, A(0), RPC_SIZE) { rpc_fF7A0(GM_PASS); }
GM_HLE_VOID(fn_3_ECA30, A(0), RPC_SIZE) { rpc_fF800(GM_PASS); }
GM_HLE_VOID(fn_3_ECA40, A(0), RPC_SIZE) { rpc_fF810(GM_PASS); }
GM_HLE_VOID(fn_3_ECA60, A(0), RPC_SIZE) { rpc_fF830(GM_PASS); }
GM_HLE_VOID(fn_3_ECA80, A(0), RPC_SIZE) { rpc_fF850(GM_PASS); }
GM_HLE_VOID(fn_3_ECAA0, A(0), RPC_SIZE) { rpc_c1_vf1C(GM_PASS); }
GM_HLE_INT (fn_3_ECAC0, A(0), RPC_SIZE) { rpc_c1_vf30(GM_PASS); }
GM_HLE_INT (fn_3_ECAE0, A(0), RPC_SIZE) { rpc_c1_vf20(GM_PASS); }
GM_HLE_INT (fn_3_ECB00, A(0), RPC_SIZE) { rpc_c1_vf24(GM_PASS); }
GM_HLE_VOID(fn_3_ECB20, A(0), RPC_SIZE) { rpc_c1_vf3C(GM_PASS); }
GM_HLE_INT (fn_3_ECB30, A(0), RPC_SIZE) { rpc_c3_vfC(GM_PASS); }
GM_HLE_VOID(fn_3_ECB40, A(0), RPC_SIZE) { rpc_c3_vf10(GM_PASS); }
GM_HLE_INT (fn_3_ECB50, A(0), RPC_SIZE) { rpc_c3_vf14(GM_PASS); }
GM_HLE_INT (fn_3_ECB60, A(0), RPC_SIZE) { rpc_c3_vf18(GM_PASS); }
GM_HLE_VOID(fn_3_ECB70, A(0), RPC_SIZE) { rpc_c3_vf1C(GM_PASS); }
GM_HLE_INT (fn_3_ECB80, A(0), RPC_SIZE) { rpc_c3_vf20(GM_PASS); }
GM_HLE_INT (fn_3_ECB90, A(0), RPC_SIZE) { rpc_c3_vf24(GM_PASS); }
GM_HLE_VOID(fn_3_ECBA0, A(0), RPC_SIZE) { rpc_c3_vf28(GM_PASS); }
GM_HLE_INT (fn_3_ECBB0, A(0), RPC_SIZE) { rpc_c3_vf2C(GM_PASS); }
GM_HLE_VOID(fn_3_ECC50, RPC_SID_BASE, RPC_SID_LEN) { rpc_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_ECF00, A(0), RPI_SIZE) { rpi_build(GM_PASS); }
GM_HLE_VOID(fn_3_ED040, A(0), RPI_SIZE) { rpi_fFE10(GM_PASS); }
GM_HLE_VOID(fn_3_ED080, A(0), RPI_SIZE) { rpi_fFE50(GM_PASS); }
GM_HLE_VOID(fn_3_ED0C0, A(0), RPI_SIZE) { rpi_fFE90(GM_PASS); }
GM_HLE_INT (fn_3_ED120, A(0), RPI_SIZE) { rpi_c3_vf8(GM_PASS); }
GM_HLE_INT (fn_3_ED190, A(0), RPI_SIZE) { rpi_c2_vf8(GM_PASS); }
GM_HLE_INT (fn_3_ED220, A(0), RPI_SIZE) { rpi_c1_vf8(GM_PASS); }
GM_HLE_VOID(fn_3_ED2B0, A(0), RPI_SIZE) { rpi_f0080(GM_PASS); }
GM_HLE_VOID(fn_3_ED380, A(0), RPI_SIZE) { rpi_vf280(GM_PASS); }
GM_HLE_VOID(fn_3_ED430, A(0), RPI_SIZE) { rpi_vf284(GM_PASS); }
GM_HLE_INT (fn_3_ED500, A(0), RPI_SIZE) { rpi_draw(GM_PASS); }
GM_HLE_VOID(fn_3_ED5A0, A(0), RPI_SIZE) { rpi_changeState(GM_PASS); }
GM_HLE_INT (fn_3_ED5B0, A(0), RPI_SIZE) { rpi_c1_vf18(GM_PASS); }
GM_HLE_VOID(fn_3_ED5D0, A(0), RPI_SIZE) { rpi_vf288(GM_PASS); }
GM_HLE_INT (fn_3_ED5E0, A(0), RPI_SIZE) { rpi_c1_vfC(GM_PASS); }
GM_HLE_VOID(fn_3_ED600, A(0), RPI_SIZE) { rpi_c1_vf10(GM_PASS); }
GM_HLE_INT (fn_3_ED620, A(0), RPI_SIZE) { rpi_c1_vf14(GM_PASS); }
GM_HLE_VOID(fn_3_ED690, A(0), RPI_SIZE) { rpi_c1_vf38(GM_PASS); }
GM_HLE_VOID(fn_3_ED6B0, A(0), RPI_SIZE) { rpi_c1_vf34(GM_PASS); }
GM_HLE_VOID(fn_3_ED710, A(0), RPI_SIZE) { rpi_c1_vf28(GM_PASS); }
GM_HLE_INT (fn_3_ED730, A(0), RPI_SIZE) { rpi_c1_vf2C(GM_PASS); }
GM_HLE_VOID(fn_3_ED750, A(0), RPI_SIZE) { rpi_f0520(GM_PASS); }
GM_HLE_VOID(fn_3_ED7B0, A(0), RPI_SIZE) { rpi_f0580(GM_PASS); }
GM_HLE_VOID(fn_3_ED7C0, A(0), RPI_SIZE) { rpi_f0590(GM_PASS); }
GM_HLE_VOID(fn_3_ED7E0, A(0), RPI_SIZE) { rpi_f05B0(GM_PASS); }
GM_HLE_VOID(fn_3_ED800, A(0), RPI_SIZE) { rpi_f05D0(GM_PASS); }
GM_HLE_VOID(fn_3_ED820, A(0), RPI_SIZE) { rpi_c1_vf1C(GM_PASS); }
GM_HLE_INT (fn_3_ED840, A(0), RPI_SIZE) { rpi_c1_vf30(GM_PASS); }
GM_HLE_INT (fn_3_ED860, A(0), RPI_SIZE) { rpi_c1_vf20(GM_PASS); }
GM_HLE_INT (fn_3_ED880, A(0), RPI_SIZE) { rpi_c1_vf24(GM_PASS); }
GM_HLE_VOID(fn_3_ED8A0, A(0), RPI_SIZE) { rpi_c1_vf3C(GM_PASS); }
GM_HLE_INT (fn_3_ED8B0, A(0), RPI_SIZE) { rpi_c3_vfC(GM_PASS); }
GM_HLE_VOID(fn_3_ED8C0, A(0), RPI_SIZE) { rpi_c3_vf10(GM_PASS); }
GM_HLE_INT (fn_3_ED8D0, A(0), RPI_SIZE) { rpi_c3_vf14(GM_PASS); }
GM_HLE_INT (fn_3_ED8E0, A(0), RPI_SIZE) { rpi_c3_vf18(GM_PASS); }
GM_HLE_VOID(fn_3_ED8F0, A(0), RPI_SIZE) { rpi_c3_vf1C(GM_PASS); }
GM_HLE_INT (fn_3_ED900, A(0), RPI_SIZE) { rpi_c3_vf20(GM_PASS); }
GM_HLE_INT (fn_3_ED910, A(0), RPI_SIZE) { rpi_c3_vf24(GM_PASS); }
GM_HLE_VOID(fn_3_ED920, A(0), RPI_SIZE) { rpi_c3_vf28(GM_PASS); }
GM_HLE_INT (fn_3_ED930, A(0), RPI_SIZE) { rpi_c3_vf2C(GM_PASS); }
GM_HLE_INT (fn_3_ED9D0, A(0), RPI_SIZE) { rpi_dtor(GM_PASS); }
GM_HLE_INT (fn_3_EDAA0, A(0), RPP_SIZE) { rpp_build(GM_PASS); }
GM_HLE_INT (fn_3_EDAF0, A(0), RPP_SIZE) { rpp_create(GM_PASS); }
GM_HLE_INT (fn_3_EDBA0, A(0), RPP_SIZE) { rpp_execute(GM_PASS); }
GM_HLE_INT (fn_3_EDBD0, A(0), RPP_SIZE) { rpp_draw(GM_PASS); }
GM_HLE_INT (fn_3_EDBE0, A(0), RPP_SIZE) { rpp_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_EDBF0, A(0), RPP_SIZE) { rpp_initializeState_RailMove(GM_PASS); }
GM_HLE_VOID(fn_3_EDC40, A(0), RPP_SIZE) { rpp_finalizeState_RailMove(GM_PASS); }
GM_HLE_VOID(fn_3_EDC50, A(0), RPP_SIZE) { rpp_executeState_RailMove(GM_PASS); }
GM_HLE_VOID(fn_3_EE110, A(0), RPP_SIZE) { rpp_initializeState_RailMoveWait(GM_PASS); }
GM_HLE_VOID(fn_3_EE120, A(0), RPP_SIZE) { rpp_finalizeState_RailMoveWait(GM_PASS); }
GM_HLE_VOID(fn_3_EE130, A(0), RPP_SIZE) { rpp_executeState_RailMoveWait(GM_PASS); }
GM_HLE_VOID(fn_3_EE170, A(0), RPP_SIZE) { rpp_f0F40(GM_PASS); }
GM_HLE_VOID(fn_3_EE180, A(0), RPP_SIZE) { rpp_initializeState_RailMoveEnd(GM_PASS); }
GM_HLE_VOID(fn_3_EE1A0, A(0), RPP_SIZE) { rpp_finalizeState_RailMoveEnd(GM_PASS); }
GM_HLE_VOID(fn_3_EE1B0, A(0), RPP_SIZE) { rpp_executeState_RailMoveEnd(GM_PASS); }
GM_HLE_VOID(fn_3_EE1C0, A(0), RPP_SIZE) { rpp_initializeState_Drop(GM_PASS); }
GM_HLE_VOID(fn_3_EE1F0, A(0), RPP_SIZE) { rpp_finalizeState_Drop(GM_PASS); }
GM_HLE_VOID(fn_3_EE200, A(0), RPP_SIZE) { rpp_executeState_Drop(GM_PASS); }
GM_HLE_INT (fn_3_EE240, A(0), RPP_SIZE) { rpp_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_EE2A0, RPP_SID_BASE, RPP_SID_LEN) { rpp_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_EE760, A(0), RPG_SIZE) { rpg_build(GM_PASS); }
GM_HLE_VOID(fn_3_EE890, A(0), RPG_SIZE) { rpg_callback_1660(GM_PASS); }
GM_HLE_VOID(fn_3_EE940, A(0), RPG_SIZE) { rpg_callback_1710(GM_PASS); }
GM_HLE_VOID(fn_3_EE9C0, A(0), RPG_SIZE) { rpg_callback_1790(GM_PASS); }
GM_HLE_VOID(fn_3_EEB70, A(0), RPG_SIZE) { rpg_callback_1940(GM_PASS); }
GM_HLE_VOID(fn_3_EEB80, A(0), RPG_SIZE) { rpg_callback_1950(GM_PASS); }
GM_HLE_VOID(fn_3_EEC10, A(0), RPG_SIZE) { rpg_callback_19E0(GM_PASS); }
GM_HLE_VOID(fn_3_EECC0, A(0), RPG_SIZE) { rpg_callback_1A90(GM_PASS); }
GM_HLE_VOID(fn_3_EECF0, A(0), RPG_SIZE) { rpg_f1AC0(GM_PASS); }
GM_HLE_VOID(fn_3_EED34, A(0), RPG_SIZE) { rpg_f1B04(GM_PASS); }
GM_HLE_VOID(fn_3_EED40, A(0), RPG_SIZE) { rpg_f1B10(GM_PASS); }
GM_HLE_VOID(fn_3_EED84, A(0), RPG_SIZE) { rpg_f1B54(GM_PASS); }
GM_HLE_VOID(fn_3_EED90, A(0), RPG_SIZE) { rpg_f1B60(GM_PASS); }
GM_HLE_VOID(fn_3_EEE10, A(0), RPG_SIZE) { rpg_f1BE0(GM_PASS); }
GM_HLE_VOID(fn_3_EEE20, A(0), RPG_SIZE) { rpg_f1BF0(GM_PASS); }
GM_HLE_VOID(fn_3_EEE40, A(0), RPG_SIZE) { rpg_f1C10(GM_PASS); }
GM_HLE_VOID(fn_3_EEE60, A(0), RPG_SIZE) { rpg_f1C30(GM_PASS); }
GM_HLE_VOID(fn_3_EEEB0, A(0), RPG_SIZE) { rpg_f1C80(GM_PASS); }
GM_HLE_VOID(fn_3_EEFE0, A(0), RPG_SIZE) { rpg_initializeState_RailMove(GM_PASS); }
GM_HLE_VOID(fn_3_EF030, A(0), RPG_SIZE) { rpg_finalizeState_RailMove(GM_PASS); }
GM_HLE_VOID(fn_3_EF040, A(0), RPG_SIZE) { rpg_executeState_RailMove(GM_PASS); }
GM_HLE_VOID(fn_3_EF4E0, A(0), RPG_SIZE) { rpg_initializeState_RailMoveEnd(GM_PASS); }
GM_HLE_VOID(fn_3_EF500, A(0), RPG_SIZE) { rpg_finalizeState_RailMoveEnd(GM_PASS); }
GM_HLE_VOID(fn_3_EF510, A(0), RPG_SIZE) { rpg_executeState_RailMoveEnd(GM_PASS); }
GM_HLE_VOID(fn_3_EF520, A(0), RPG_SIZE) { rpg_initializeState_Drop(GM_PASS); }
GM_HLE_VOID(fn_3_EF550, A(0), RPG_SIZE) { rpg_finalizeState_Drop(GM_PASS); }
GM_HLE_VOID(fn_3_EF560, A(0), RPG_SIZE) { rpg_executeState_Drop(GM_PASS); }
GM_HLE_VOID(fn_3_EF5A0, RPG_SID_BASE, RPG_SID_LEN) { rpg_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_EF910, A(0), RR_SIZE) { rr_build(GM_PASS); }
GM_HLE_INT (fn_3_EFA90, A(0), RR_SIZE) { rr_create(GM_PASS); }
GM_HLE_VOID(fn_3_EFC00, A(0), RR_SIZE) { rr_f29D0(GM_PASS); }
GM_HLE_INT (fn_3_EFE60, A(0), RR_SIZE) { rr_execute(GM_PASS); }
GM_HLE_VOID(fn_3_EFF20, A(0), RR_SIZE) { rr_f2CF0(GM_PASS); }
GM_HLE_INT (fn_3_F0070, A(0), RR_SIZE) { rr_draw(GM_PASS); }
GM_HLE_VOID(fn_3_F00D0, A(0), RR_SIZE) { rr_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_F00E0, A(0), RR_SIZE) { rr_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_F00F0, A(0), RR_SIZE) { rr_f2EC0(GM_PASS); }
GM_HLE_VOID(fn_3_F0140, A(0), RR_SIZE) { rr_f2F10(GM_PASS); }
GM_HLE_VOID(fn_3_F01D0, A(0), RR_SIZE) { rr_f2FA0(GM_PASS); }
GM_HLE_VOID(fn_3_F0280, A(0), RR_SIZE) { rr_f3050(GM_PASS); }
GM_HLE_VOID(fn_3_F02B0, A(0), RR_SIZE) { rr_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_F0350, A(0), RR_SIZE) { rr_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_F03B0, A(0), RR_SIZE) { rr_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_F0520, A(0), RR_SIZE) { rr_initializeState_Vanish(GM_PASS); }
GM_HLE_VOID(fn_3_F0560, A(0), RR_SIZE) { rr_finalizeState_Vanish(GM_PASS); }
GM_HLE_VOID(fn_3_F0570, A(0), RR_SIZE) { rr_executeState_Vanish(GM_PASS); }
GM_HLE_VOID(fn_3_F0670, A(0), RR_SIZE) { rr_initializeState_Kill(GM_PASS); }
GM_HLE_VOID(fn_3_F0690, A(0), RR_SIZE) { rr_finalizeState_Kill(GM_PASS); }
GM_HLE_VOID(fn_3_F06A0, A(0), RR_SIZE) { rr_executeState_Kill(GM_PASS); }
GM_HLE_VOID(fn_3_F06D0, A(0), RR_SIZE) { rr_f34A0(GM_PASS); }
GM_HLE_INT (fn_3_F06E0, A(0), RR_SIZE) { rr_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_F0800, RR_SID_BASE, RR_SID_LEN) { rr_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_F0C00, A(0), RC_SIZE) { rc_build(GM_PASS); }
GM_HLE_INT (fn_3_F0C70, A(0), RC_SIZE) { rc_create(GM_PASS); }
GM_HLE_INT (fn_3_F0E00, A(0), RC_SIZE) { rc_execute(GM_PASS); }
GM_HLE_INT (fn_3_F0E70, A(0), RC_SIZE) { rc_draw(GM_PASS); }
GM_HLE_INT (fn_3_F0FC0, A(0), RC_SIZE) { rc_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_F0FF0, A(0), RC_SIZE) { rc_f3DC0(GM_PASS); }
GM_HLE_VOID(fn_3_F1080, A(0), RC_SIZE) { rc_callback_3E50(GM_PASS); }
GM_HLE_VOID(fn_3_F1090, A(0), RC_SIZE) { rc_callback_3E60(GM_PASS); }
GM_HLE_VOID(fn_3_F10A0, A(0), RC_SIZE) { rc_callback_3E70(GM_PASS); }
GM_HLE_VOID(fn_3_F10B0, A(0), RC_SIZE) { rc_vf90(GM_PASS); }
GM_HLE_VOID(fn_3_F1110, A(0), RC_SIZE) { rc_f3EE0(GM_PASS); }
GM_HLE_VOID(fn_3_F1410, A(0), RC_SIZE) { rc_modelSetup(GM_PASS); }
GM_HLE_VOID(fn_3_F14C0, A(0), RC_SIZE) { rc_f4290(GM_PASS); }
GM_HLE_VOID(fn_3_F15B0, A(0), RC_SIZE) { rc_f4380(GM_PASS); }
GM_HLE_VOID(fn_3_F16F0, A(0), RC_SIZE) { rc_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_F1700, A(0), RC_SIZE) { rc_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_F1710, A(0), RC_SIZE) { rc_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_F1794, A(0), RC_SIZE) { rc_f4564(GM_PASS); }
GM_HLE_VOID(fn_3_F17A0, A(0), RC_SIZE) { rc_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_F17B0, A(0), RC_SIZE) { rc_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_F17C0, A(0), RC_SIZE) { rc_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_F1850, A(0), RC_SIZE) { rc_initializeState_GetDemo(GM_PASS); }
GM_HLE_VOID(fn_3_F18B0, A(0), RC_SIZE) { rc_finalizeState_GetDemo(GM_PASS); }
GM_HLE_VOID(fn_3_F18C0, A(0), RC_SIZE) { rc_executeState_GetDemo(GM_PASS); }
GM_HLE_VOID(fn_3_F1A60, A(0), RC_SIZE) { rc_initializeState_EatOut(GM_PASS); }
GM_HLE_VOID(fn_3_F1A70, A(0), RC_SIZE) { rc_finalizeState_EatOut(GM_PASS); }
GM_HLE_VOID(fn_3_F1A80, A(0), RC_SIZE) { rc_executeState_EatOut(GM_PASS); }
GM_HLE_INT (fn_3_F1A90, A(0), RC_SIZE) { rc_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_F1B10, RC_SID_BASE, RC_SID_LEN) { rc_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_F2000, A(0), RMC_SIZE) { rmc_build(GM_PASS); }
GM_HLE_VOID(fn_3_F2160, A(0), RMC_SIZE) { rmc_f4F30(GM_PASS); }
GM_HLE_VOID(fn_3_F21A0, A(0), RMC_SIZE) { rmc_f4F70(GM_PASS); }
GM_HLE_VOID(fn_3_F2200, A(0), RMC_SIZE) { rmc_f4FD0(GM_PASS); }
GM_HLE_VOID(fn_3_F2310, A(0), RMC_SIZE) { rmc_f50E0(GM_PASS); }
GM_HLE_VOID(fn_3_F2430, A(0), RMC_SIZE) { rmc_f5200(GM_PASS); }
GM_HLE_VOID(fn_3_F24B0, A(0), RMC_SIZE) { rmc_f5280(GM_PASS); }
GM_HLE_INT (fn_3_F25C0, A(0), RMC_SIZE) { rmc_create(GM_PASS); }
GM_HLE_VOID(fn_3_F2720, A(0), RMC_SIZE) { rmc_f54F0(GM_PASS); }
GM_HLE_INT (fn_3_F28C0, A(0), RMC_SIZE) { rmc_execute(GM_PASS); }
GM_HLE_INT (fn_3_F29A0, A(0), RMC_SIZE) { rmc_draw(GM_PASS); }
GM_HLE_VOID(fn_3_F2AB0, A(0), RMC_SIZE) { rmc_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_F2AC0, A(0), RMC_SIZE) { rmc_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_F2B00, A(0), RMC_SIZE) { rmc_f58D0(GM_PASS); }
GM_HLE_VOID(fn_3_F2C00, A(0), RMC_SIZE) { rmc_f59D0(GM_PASS); }
GM_HLE_VOID(fn_3_F2E70, A(0), RMC_SIZE) { rmc_f5C40(GM_PASS); }
GM_HLE_VOID(fn_3_F2F00, A(0), RMC_SIZE) { rmc_f5CD0(GM_PASS); }
GM_HLE_VOID(fn_3_F2F70, A(0), RMC_SIZE) { rmc_f5D40(GM_PASS); }
GM_HLE_VOID(fn_3_F2FD0, A(0), RMC_SIZE) { rmc_f5DA0(GM_PASS); }
GM_HLE_VOID(fn_3_F3040, A(0), RMC_SIZE) { rmc_f5E10(GM_PASS); }
GM_HLE_VOID(fn_3_F3120, A(0), RMC_SIZE) { rmc_f5EF0(GM_PASS); }
GM_HLE_VOID(fn_3_F31C0, A(0), RMC_SIZE) { rmc_f5F90(GM_PASS); }
GM_HLE_VOID(fn_3_F3210, A(0), RMC_SIZE) { rmc_f5FE0(GM_PASS); }
GM_HLE_VOID(fn_3_F3260, A(0), RMC_SIZE) { rmc_f6030(GM_PASS); }
GM_HLE_VOID(fn_3_F32B0, A(0), RMC_SIZE) { rmc_f6080(GM_PASS); }
GM_HLE_VOID(fn_3_F3310, A(0), RMC_SIZE) { rmc_f60E0(GM_PASS); }
GM_HLE_VOID(fn_3_F3450, A(0), RMC_SIZE) { rmc_f6220(GM_PASS); }
GM_HLE_VOID(fn_3_F3480, A(0), RMC_SIZE) { rmc_f6250(GM_PASS); }
GM_HLE_VOID(fn_3_F3550, A(0), RMC_SIZE) { rmc_f6320(GM_PASS); }
GM_HLE_VOID(fn_3_F35A0, A(0), RMC_SIZE) { rmc_f6370(GM_PASS); }
GM_HLE_VOID(fn_3_F3750, A(0), RMC_SIZE) { rmc_f6520(GM_PASS); }
GM_HLE_VOID(fn_3_F3760, A(0), RMC_SIZE) { rmc_f6530(GM_PASS); }
GM_HLE_VOID(fn_3_F37C0, A(0), RMC_SIZE) { rmc_f6590(GM_PASS); }
GM_HLE_VOID(fn_3_F3860, A(0), RMC_SIZE) { rmc_f6630(GM_PASS); }
GM_HLE_VOID(fn_3_F3960, A(0), RMC_SIZE) { rmc_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_F3990, A(0), RMC_SIZE) { rmc_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_F39A0, A(0), RMC_SIZE) { rmc_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_F3A50, A(0), RMC_SIZE) { rmc_initializeState_Waken(GM_PASS); }
GM_HLE_VOID(fn_3_F3B00, A(0), RMC_SIZE) { rmc_finalizeState_Waken(GM_PASS); }
GM_HLE_VOID(fn_3_F3B10, A(0), RMC_SIZE) { rmc_executeState_Waken(GM_PASS); }
GM_HLE_VOID(fn_3_F3B90, A(0), RMC_SIZE) { rmc_initializeState_Control(GM_PASS); }
GM_HLE_VOID(fn_3_F3C60, A(0), RMC_SIZE) { rmc_finalizeState_Control(GM_PASS); }
GM_HLE_VOID(fn_3_F3C70, A(0), RMC_SIZE) { rmc_executeState_Control(GM_PASS); }
GM_HLE_VOID(fn_3_F3E80, A(0), RMC_SIZE) { rmc_initializeState_Fire(GM_PASS); }
GM_HLE_VOID(fn_3_F4050, A(0), RMC_SIZE) { rmc_finalizeState_Fire(GM_PASS); }
GM_HLE_VOID(fn_3_F4060, A(0), RMC_SIZE) { rmc_executeState_Fire(GM_PASS); }
GM_HLE_VOID(fn_3_F4120, A(0), RMC_SIZE) { rmc_initializeState_FireEnd(GM_PASS); }
GM_HLE_VOID(fn_3_F41C0, A(0), RMC_SIZE) { rmc_finalizeState_FireEnd(GM_PASS); }
GM_HLE_VOID(fn_3_F41D0, A(0), RMC_SIZE) { rmc_executeState_FireEnd(GM_PASS); }
GM_HLE_VOID(fn_3_F4260, A(0), RMC_SIZE) { rmc_initializeState_Recover(GM_PASS); }
GM_HLE_VOID(fn_3_F42C0, A(0), RMC_SIZE) { rmc_finalizeState_Recover(GM_PASS); }
GM_HLE_VOID(fn_3_F42D0, A(0), RMC_SIZE) { rmc_executeState_Recover(GM_PASS); }
GM_HLE_VOID(fn_3_F4350, A(0), RMC_SIZE) { rmc_f7120(GM_PASS); }
GM_HLE_VOID(fn_3_F44C0, A(0), RMC_SIZE) { rmc_f7290(GM_PASS); }
GM_HLE_INT (fn_3_F4540, A(0), RMC_SIZE) { rmc_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_F4650, RMC_SID_BASE, RMC_SID_LEN) { rmc_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_F4C80, A(0), RMT_SIZE) { rmt_build(GM_PASS); }
GM_HLE_INT (fn_3_F4CD0, A(0), RMT_SIZE) { rmt_create(GM_PASS); }
GM_HLE_INT (fn_3_F4D00, A(0), RMT_SIZE) { rmt_execute(GM_PASS); }
GM_HLE_INT (fn_3_F4D10, A(0), RMT_SIZE) { rmt_draw(GM_PASS); }
GM_HLE_VOID(fn_3_F4D20, A(0), RMT_SIZE) { rmt_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_F4D30, A(0), RMT_SIZE) { rmt_doDelete(GM_PASS); }
GM_HLE_INT (fn_3_F4D40, A(0), RMT_SIZE) { rmt_dtor(GM_PASS); }
GM_HLE_INT (fn_3_F4DA0, A(0), RV_SIZE) { rv_build(GM_PASS); }
GM_HLE_VOID(fn_3_F4E40, A(0), RV_SIZE) { rv_f7C10(GM_PASS); }
GM_HLE_INT (fn_3_F4EA0, A(0), RV_SIZE) { rv_create(GM_PASS); }
GM_HLE_VOID(fn_3_F4F50, A(0), RV_SIZE) { rv_f7D20(GM_PASS); }
GM_HLE_INT (fn_3_F5030, A(0), RV_SIZE) { rv_execute(GM_PASS); }
GM_HLE_INT (fn_3_F5160, A(0), RV_SIZE) { rv_draw(GM_PASS); }
GM_HLE_INT (fn_3_F5190, A(0), RV_SIZE) { rv_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_F51F0, A(0), RV_SIZE) { rv_f7FC0(GM_PASS); }
GM_HLE_VOID(fn_3_F5200, A(0), RV_SIZE) { rv_f7FD0(GM_PASS); }
GM_HLE_INT (fn_3_F5210, A(0), RV_SIZE) { rv_dtor(GM_PASS); }
GM_HLE_INT (fn_3_F52A0, A(0), LS_SIZE) { ls_build(GM_PASS); }
GM_HLE_INT (fn_3_F52F0, A(0), LS_SIZE) { ls_buildDw(GM_PASS); }
GM_HLE_INT (fn_3_F5340, A(0), LS_SIZE) { ls_create(GM_PASS); }
GM_HLE_INT (fn_3_F5600, A(0), LS_SIZE) { en15_test_hook(GM_PASS); ls_execute(GM_PASS); }
GM_HLE_INT (fn_3_F5610, A(0), LS_SIZE) { ls_draw(GM_PASS); }
GM_HLE_INT (fn_3_F5620, A(0), LS_SIZE) { ls_dtor(GM_PASS); }
GM_HLE_INT (fn_3_F5680, A(0), LRF_SIZE) { lrf_build(GM_PASS); }
GM_HLE_VOID(fn_3_F56B0, A(0), LRF_SIZE) { lrf_f8480(GM_PASS); }
GM_HLE_INT (fn_3_F5720, A(0), LRF_SIZE) { lrf_create(GM_PASS); }
GM_HLE_INT (fn_3_F5940, A(0), LRF_SIZE) { lrf_execute(GM_PASS); }
GM_HLE_INT (fn_3_F5990, A(0), LRF_SIZE) { lrf_draw(GM_PASS); }
GM_HLE_VOID(fn_3_F5A60, A(0), LRF_SIZE) { lrf_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_F5A70, A(0), LRF_SIZE) { lrf_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_F5AD0, A(0), LRF_SIZE) { lrf_initializeState_Search(GM_PASS); }
GM_HLE_VOID(fn_3_F5AE0, A(0), LRF_SIZE) { lrf_finalizeState_Search(GM_PASS); }
GM_HLE_VOID(fn_3_F5AF0, A(0), LRF_SIZE) { lrf_executeState_Search(GM_PASS); }
GM_HLE_VOID(fn_3_F5B50, A(0), LRF_SIZE) { lrf_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_F5B60, A(0), LRF_SIZE) { lrf_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_F5B70, A(0), LRF_SIZE) { lrf_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_F5C80, A(0), LRF_SIZE) { lrf_f8A50(GM_PASS); }
GM_HLE_VOID(fn_3_F5C90, A(0), LRF_SIZE) { lrf_f8A60(GM_PASS); }
GM_HLE_VOID(fn_3_F5CA0, A(0), LRF_SIZE) { lrf_f8A70(GM_PASS); }
GM_HLE_VOID(fn_3_F5CB0, A(0), LRF_SIZE) { lrf_f8A80(GM_PASS); }
GM_HLE_VOID(fn_3_F5D60, A(0), LRF_SIZE) { lrf_f8B30(GM_PASS); }
GM_HLE_VOID(fn_3_F5DF0, A(0), LRF_SIZE) { lrf_f8BC0(GM_PASS); }
GM_HLE_INT (fn_3_F5E60, A(0), LRF_SIZE) { lrf_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_F5EE0, LRF_SID_BASE, LRF_SID_LEN) { lrf_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_F6220, A(0), RP_SIZE) { rp_build(GM_PASS); }
GM_HLE_INT (fn_3_F6290, A(0), RP_SIZE) { rp_create(GM_PASS); }
GM_HLE_VOID(fn_3_F62E0, A(0), RP_SIZE) { rp_f90B0(GM_PASS); }
GM_HLE_INT (fn_3_F62F0, A(0), RP_SIZE) { rp_execute(GM_PASS); }
GM_HLE_INT (fn_3_F6320, A(0), RP_SIZE) { rp_draw(GM_PASS); }
GM_HLE_VOID(fn_3_F6330, A(0), RP_SIZE) { rp_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_F6340, A(0), RP_SIZE) { rp_doDelete(GM_PASS); }
GM_HLE_INT (fn_3_F6350, A(0), RP_SIZE) { rp_dtor(GM_PASS); }
GM_HLE_INT (fn_3_F63D0, A(0), RG_SIZE) { rg_build(GM_PASS); }
GM_HLE_INT (fn_3_F6500, A(0), RG_SIZE) { rg_create(GM_PASS); }
GM_HLE_INT (fn_3_F6660, A(0), RG_SIZE) { rg_execute(GM_PASS); }
GM_HLE_INT (fn_3_F6750, A(0), RG_SIZE) { rg_draw(GM_PASS); }
GM_HLE_INT (fn_3_F67B0, A(0), RG_SIZE) { rg_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_F67C0, A(0), RG_SIZE) { rg_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_INT (fn_3_F6830, A(0), RG_SIZE) { rg_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_3_F68B0, A(0), RG_SIZE) { rg_hitCallback_YoshiHipAttk(GM_PASS); }
GM_HLE_INT (fn_3_F6930, A(0), RG_SIZE) { rg_hitCallback_Star(GM_PASS); }
GM_HLE_VOID(fn_3_F6A60, A(0), RG_SIZE) { rg_CreateIceActors(GM_PASS); }
GM_HLE_VOID(fn_3_F6B80, A(0), RG_SIZE) { rg_vf230(GM_PASS); }
GM_HLE_VOID(fn_3_F6BE0, A(0), RG_SIZE) { rg_f99B0(GM_PASS); }
GM_HLE_VOID(fn_3_F6DE0, A(0), RG_SIZE) { rg_f9BB0(GM_PASS); }
GM_HLE_VOID(fn_3_F7020, A(0), RG_SIZE) { rg_f9DF0(GM_PASS); }
GM_HLE_VOID(fn_3_F7090, A(0), RG_SIZE) { rg_f9E60(GM_PASS); }
GM_HLE_VOID(fn_3_F7150, A(0), RG_SIZE) { rg_f9F20(GM_PASS); }
GM_HLE_VOID(fn_3_F7220, A(0), RG_SIZE) { rg_initializeState_RotetionMove(GM_PASS); }
GM_HLE_VOID(fn_3_F7230, A(0), RG_SIZE) { rg_finalizeState_RotetionMove(GM_PASS); }
GM_HLE_VOID(fn_3_F7240, A(0), RG_SIZE) { rg_executeState_RotetionMove(GM_PASS); }
GM_HLE_INT (fn_3_F72E0, A(0), RG_SIZE) { rg_hitCallback_Ice(GM_PASS); }
GM_HLE_INT (fn_3_F7310, A(0), RG_SIZE) { rg_hitCallback_Fire(GM_PASS); }
GM_HLE_INT (fn_3_F7340, A(0), RG_SIZE) { rg_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_F7430, RG_SID_BASE, RG_SID_LEN) { rg_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_F76C0, A(0), RB_SIZE) { rb_build(GM_PASS); }
GM_HLE_INT (fn_3_F77B0, A(0), RB_SIZE) { rb_superID_Wait(GM_PASS); }
GM_HLE_INT (fn_3_F77C0, A(0), RB_SIZE) { rb_create(GM_PASS); }
GM_HLE_INT (fn_3_F79D0, A(0), RB_SIZE) { rb_execute(GM_PASS); }
GM_HLE_INT (fn_3_F7A30, A(0), RB_SIZE) { rb_draw(GM_PASS); }
GM_HLE_INT (fn_3_F7A80, A(0), RB_SIZE) { rb_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_F7AB0, A(0), RB_SIZE) { rb_fA880(GM_PASS); }
GM_HLE_VOID(fn_3_F7BB0, A(0), RB_SIZE) { rb_fA980(GM_PASS); }
GM_HLE_VOID(fn_3_F7D90, A(0), RB_SIZE) { rb_fAB60(GM_PASS); }
GM_HLE_VOID(fn_3_F7F10, A(0), RB_SIZE) { rb_fACE0(GM_PASS); }
GM_HLE_VOID(fn_3_F7F60, A(0), RB_SIZE) { rb_fAD30(GM_PASS); }
GM_HLE_VOID(fn_3_F8060, A(0), RB_SIZE) { rb_fAE30(GM_PASS); }
GM_HLE_VOID(fn_3_F8110, A(0), RB_SIZE) { rb_fAEE0(GM_PASS); }
GM_HLE_VOID(fn_3_F8200, A(0), RB_SIZE) { rb_calledWhenUpMoveExecutes(GM_PASS); }
GM_HLE_VOID(fn_3_F8218, A(0), RB_SIZE) { rb_fAFE8(GM_PASS); }
GM_HLE_VOID(fn_3_F8220, A(0), RB_SIZE) { rb_calledWhenDownMoveExecutes(GM_PASS); }
GM_HLE_VOID(fn_3_F8238, A(0), RB_SIZE) { rb_fB008(GM_PASS); }
GM_HLE_VOID(fn_3_F8240, A(0), RB_SIZE) { rb_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_F8250, A(0), RB_SIZE) { rb_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_F8260, A(0), RB_SIZE) { rb_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_F82B0, A(0), RB_SIZE) { rb_initializeState_HitEnd(GM_PASS); }
GM_HLE_VOID(fn_3_F82C0, A(0), RB_SIZE) { rb_finalizeState_HitEnd(GM_PASS); }
GM_HLE_VOID(fn_3_F82D0, A(0), RB_SIZE) { rb_executeState_HitEnd(GM_PASS); }
GM_HLE_INT (fn_3_F82E0, A(0), RB_SIZE) { rb_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_F8390, RB_SID_BASE, RB_SID_LEN) { rb_staticInit(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=en15)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included -, no loops, no addresses of the program: the empty ones, the states' small initializes /
   finalizes, the virtuals that return a constant, the small getters and setters; chosen by a script
   over the converted bodies) over a scratch object whose words are small numbers or pointers into
   the scratch (the low 128 KB, where a small number used as a pointer lands, compared and put back
   too); a further argument the body reads is a pointer into the scratch ('P'). Run once from
   EN_LR_STOP_UP / _DW's execute (1-36: RT_WARP=0,35,0,0, from the start). Not here: what needs the
   models, the background, the players, the sounds and the state machines. */
#define E15_SCRATCH         0x80380000u
#define E15_SCRATCH_LEN     0x2000
#define E15_S_PTR           (E15_SCRATCH + 0x1000)
#define E15_S_PTRS          0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define E15_LOWMEM          0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define E15_LOWMEM_LEN      0x20000
#define E15_ROUNDS          300
static const gm_test_t e15_tests[] = {
    GM_TEST(fn_3_EAA80, GMV_RET, ""), GM_TEST(fn_3_EAA90, GMV_RET, ""), GM_TEST(fn_3_EB340, 0, ""), GM_TEST(fn_3_EB350, 0, ""),
    GM_TEST(fn_3_EC304, 0, ""), GM_TEST(fn_3_EC354, 0, ""), GM_TEST(fn_3_EC3EC, 0, ""), GM_TEST(fn_3_EC6A0, 0, ""),
    GM_TEST(fn_3_EC6B0, 0, ""), GM_TEST(fn_3_EC7E0, 0, ""), GM_TEST(fn_3_EC910, 0, ""), GM_TEST(fn_3_ECA30, 0, "P"),
    GM_TEST(fn_3_ED5D0, 0, ""), GM_TEST(fn_3_ED690, 0, ""), GM_TEST(fn_3_ED7B0, 0, "P"), GM_TEST(fn_3_EDBD0, GMV_RET, ""),
    GM_TEST(fn_3_EDBE0, GMV_RET, ""), GM_TEST(fn_3_EDC40, 0, ""), GM_TEST(fn_3_EE110, 0, ""), GM_TEST(fn_3_EE120, 0, ""),
    GM_TEST(fn_3_EE170, 0, ""), GM_TEST(fn_3_EE1A0, 0, ""), GM_TEST(fn_3_EE1B0, 0, ""), GM_TEST(fn_3_EE1F0, 0, ""),
    GM_TEST(fn_3_EE200, 0, ""), GM_TEST(fn_3_EEB70, 0, ""), GM_TEST(fn_3_EED34, 0, ""), GM_TEST(fn_3_EED84, 0, ""),
    GM_TEST(fn_3_EEE10, 0, ""), GM_TEST(fn_3_EF030, 0, ""), GM_TEST(fn_3_EF500, 0, ""), GM_TEST(fn_3_EF510, 0, ""),
    GM_TEST(fn_3_EF550, 0, ""), GM_TEST(fn_3_EF560, 0, ""), GM_TEST(fn_3_F00D0, 0, ""), GM_TEST(fn_3_F00E0, GMV_RET, ""),
    GM_TEST(fn_3_F0560, 0, ""), GM_TEST(fn_3_F0690, 0, ""), GM_TEST(fn_3_F06D0, 0, ""), GM_TEST(fn_3_F16F0, 0, ""),
    GM_TEST(fn_3_F1700, 0, ""), GM_TEST(fn_3_F1794, 0, ""), GM_TEST(fn_3_F17A0, 0, ""), GM_TEST(fn_3_F17B0, 0, ""),
    GM_TEST(fn_3_F18B0, 0, ""), GM_TEST(fn_3_F1A70, 0, ""), GM_TEST(fn_3_F1A80, 0, ""), GM_TEST(fn_3_F2AB0, 0, ""),
    GM_TEST(fn_3_F3210, 0, ""), GM_TEST(fn_3_F3450, 0, ""), GM_TEST(fn_3_F3960, 0, ""), GM_TEST(fn_3_F3990, 0, ""),
    GM_TEST(fn_3_F3B00, 0, ""), GM_TEST(fn_3_F3C60, 0, ""), GM_TEST(fn_3_F4050, 0, ""), GM_TEST(fn_3_F41C0, 0, ""),
    GM_TEST(fn_3_F42C0, 0, ""), GM_TEST(fn_3_F4D00, GMV_RET, ""), GM_TEST(fn_3_F4D10, GMV_RET, ""), GM_TEST(fn_3_F4D20, 0, ""),
    GM_TEST(fn_3_F4D30, GMV_RET, ""), GM_TEST(fn_3_F5600, GMV_RET, ""), GM_TEST(fn_3_F5610, GMV_RET, ""), GM_TEST(fn_3_F5A60, 0, ""),
    GM_TEST(fn_3_F5AD0, 0, ""), GM_TEST(fn_3_F5AE0, 0, ""), GM_TEST(fn_3_F5B50, 0, ""), GM_TEST(fn_3_F5B60, 0, ""),
    GM_TEST(fn_3_F5C80, 0, ""), GM_TEST(fn_3_F5C90, 0, ""), GM_TEST(fn_3_F5CA0, 0, ""), GM_TEST(fn_3_F62E0, 0, ""),
    GM_TEST(fn_3_F6320, GMV_RET, ""), GM_TEST(fn_3_F6330, 0, ""), GM_TEST(fn_3_F6340, GMV_RET, ""), GM_TEST(fn_3_F67B0, GMV_RET, ""),
    GM_TEST(fn_3_F7220, 0, ""), GM_TEST(fn_3_F7230, 0, ""), GM_TEST(fn_3_F8218, 0, ""), GM_TEST(fn_3_F8238, 0, ""),
    GM_TEST(fn_3_F8240, 0, ""), GM_TEST(fn_3_F8250, 0, ""), GM_TEST(fn_3_F82B0, 0, ""), GM_TEST(fn_3_F82C0, 0, ""),
    GM_TEST(fn_3_F82D0, 0, ""),
};
static void e15_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < E15_SCRATCH_LEN; a += 4)
        gm_set_u32(E15_SCRATCH + a, gm_rand() % 2 ? E15_SCRATCH + (gm_rand() % E15_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t e15_arg(char k) {
    if (k == 'P') return E15_S_PTR;
    return 0xDEADBEEFu;
}
static void e15_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("en15")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { E15_SCRATCH, E15_SCRATCH_LEN, E15_LOWMEM, E15_LOWMEM_LEN };
    const gm_selftest_t t = { "en15", e15_tests, (int)(sizeof e15_tests / sizeof *e15_tests), E15_ROUNDS, r, 2, e15_randomize, e15_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}

/* ================================================================== directed test (RT_TEST_EN15)
   RT_TEST_EN15="<frame>:<profile>:<param, hex>:<dx>:<dy>[:<arc>][;...]" (inert without the variable):
   actors of this row created beside player 1 once the game has shown <frame> frames, from
   EN_LR_STOP_UP / _DW's execute (an empty one: so in 1-36, RT_WARP=0,35,0,0, every frame from the
   start - twice, one each) - at
   player 1's position plus (dx, dy), layer 0, through dStageActor_c::create as a course's own
   actors are. <arc>: an Object archive the actor needs and the course does not load, queued first
   (dResMng_c's QueueArcLoad) and waited for. For the actors outside their own courses (and those of
   this row no stock input reaches). Its wrapper is EN_LR_STOP's execute: leave fn_3_F5600 out of
   an `orig:` list. */
#define TS_RES_MNG_P        0x8042A038u /* (the dResMng_c pointer: the archives) */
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
static void e15_spawn(GM_CTX) {
    static int n = -1;
    static ts_spawn_t t[TS_MAX];
    static uint32_t buf;
    if (n < 0) {
        n = 0;
        const char *e = getenv("RT_TEST_EN15");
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
            rt_gcall(ctx, base, TS_QUEUE_ARC_LOAD, 4, gm_u32(TS_RES_MNG_P), buf + TS_BUF_DIR, name, 0);
            rt_log("test", "RT_TEST_EN15: the archive %s queued", s->arc);
            s->state = TS_LOADING;
            continue;
        }
        if (s->state == TS_LOADING && rt_gcall(ctx, base, TS_ARCS_LOADING, 1, gm_u32(TS_RES_MNG_P) + 4)) continue;
        const uint32_t pl = rt_gcall(ctx, base, TS_GET_PLAYER, 1, 0);
        if (!pl) continue;
        gm_set_f32(buf + TS_BUF_POS, gm_f32(pl + AC_POS_X) + s->dx);
        gm_set_f32(buf + TS_BUF_POS + 4, gm_f32(pl + AC_POS_Y) + s->dy);
        gm_set_f32(buf + TS_BUF_POS + 8, gm_f32(pl + AC_POS_Z));
        gm_set_u32(buf + TS_BUF_ANGLE, 0);
        gm_set_u32(buf + TS_BUF_ANGLE + 4, 0);
        const uint32_t a = rt_gcall(ctx, base, TS_CREATE, 5, s->prof, s->param, buf + TS_BUF_POS, buf + TS_BUF_ANGLE, 0);
        rt_log("test", "RT_TEST_EN15: profile %u (param %08X) created at %.1f, %.1f: %08X", s->prof, s->param,
               gm_f32(buf + TS_BUF_POS), gm_f32(buf + TS_BUF_POS + 4), a);
        s->state = TS_DONE;
    }
}
/* (EN_LR_STOP's execute runs them first: the self-test once, the spawns every frame; the
   registers are put back for the execute) */
static void en15_test_hook(GM_CTX) {
    const ppc_context keep = *ctx;
    e15_selftest(GM_PASS);
    e15_spawn(GM_PASS);
    *ctx = keep;
}
