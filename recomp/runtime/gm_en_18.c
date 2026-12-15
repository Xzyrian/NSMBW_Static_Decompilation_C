/* gm_en_18.c - d_enemiesNP's units linked 0x80ABBD50-0x80AC9F6F: the profiles built there -
 * daEnWakiIgaPuku_c (EN_WAKI_IGAPUKU: the spawner of the spiky balls), daEnWakiJugem_c
 * (EN_WAKI_JUGEM: Lakitu's spawner), daEnWalkPakkun_c (EN_WALK_PAKKUN: the walking piranha plant),
 * daEnWallinsect_c (EN_WALLINSECT), daEnWanWan_c (EN_WANWAN: the chain chomp, with its chain's
 * class), daEnWanPile_c (EN_WANWAN_PILE: its stake), daEnBlockHelp_c (EN_BLOCK_HELP: the course's
 * help block), daEnWaterBubbleBullet_c (EN_WATER_BUBBLE_BULLET), daEnWaterPaipo_c (EN_WATERPAIPO),
 * daEnWaterPakkun_c (EN_WATERPAKKUN: the spitting piranha plant), daEnWaterstream_c
 * (EN_WATERSTREAM) and daEnWhiteBlock_c (EN_WHITE_BLOCK, a daEnBlockMain_c): the game's own code
 * (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6; HANDOFF_en-18.md). Functions that were in
 * gm_en_enemies.c (the module's transliteration: static inits, a few builds and helpers) or
 * recompiled only moved here.
 *
 * Names: the classes' from the StateID names their static inits register or made from their
 * profiles; the virtuals by their vtable slots (fBase_c .. dEn_c, NSMBW-Decomp's headers -
 * reference only; a slot past dEn_c's by the name the module's other vtables agree on there, "the
 * slot's base"); the states from the sFStateID_c PTMFs; the superID getters of the virtual states
 * (sFStateVirtualID_c) by what they return; the helpers by address (<unit>_fXXXX) with their calls in
 * the comment, or by gm_en_enemies.c's names where it had them. Assigned by a script over the
 * module's data (HANDOFF_en-18.md); not here: the StateID template copies (gm_state_ids.c).
 * NSMBW-Decomp has no source for these units.
 *
 * Converted from the recompiled bodies by a script, the branches restructured (no PowerPC-branch
 * gotos: loops, if / else, a skip flag where a branch leaves a nested block), then named.
 * Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_wm_actors.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define WIG_SIZE            1344        /* daEnWakiIgaPuku_c */
#define WJU_SIZE            1328        /* daEnWakiJugem_c */
#define WPK_SIZE            1528        /* daEnWalkPakkun_c */
#define WIS_SIZE            1320        /* daEnWallinsect_c */
#define WW_SIZE             1752        /* daEnWanWan_c */
#define WWP_SIZE            1632        /* daEnWanPile_c */
#define BH_SIZE             1936        /* daEnBlockHelp_c */
#define WBB_SIZE            1536        /* daEnWaterBubbleBullet_c */
#define WPP_SIZE            1368        /* daEnWaterPaipo_c */
#define WTP_SIZE            2136        /* daEnWaterPakkun_c */
#define WST_SIZE            1656        /* daEnWaterstream_c */
#define WB_SIZE             1880        /* daEnWhiteBlock_c */
#define PL_RANGE            0x1500      /* (a player's bytes a callback may change, as a verify range) */
#define WIG_SID_BASE        0x80B1BF80u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define WIG_SID_LEN         0xD0        /* (their extent, from the addresses the body uses) */
#define WJU_SID_BASE        0x80B1C040u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define WJU_SID_LEN         0x50        /* (their extent, from the addresses the body uses) */
#define WPK_SID_BASE        0x80B1C080u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define WPK_SID_LEN         0x190       /* (their extent, from the addresses the body uses) */
#define WW_SID_BASE         0x80B1C200u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define WW_SID_LEN          0x210       /* (their extent, from the addresses the body uses) */
#define WWP_SID_BASE        0x80B1C400u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define WWP_SID_LEN         0x90        /* (their extent, from the addresses the body uses) */
#define BH_SID_BASE         0x80B1C480u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define BH_SID_LEN          0x50        /* (their extent, from the addresses the body uses) */
#define WBB_SID_BASE        0x80B1C4C0u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define WBB_SID_LEN         0x50        /* (their extent, from the addresses the body uses) */
#define WPP_SID_BASE        0x80B1C500u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define WPP_SID_LEN         0x90        /* (their extent, from the addresses the body uses) */
#define WTP_SID_BASE        0x80B1C580u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define WTP_SID_LEN         0x190       /* (their extent, from the addresses the body uses) */
#define WB_SID_BASE         0x80B1C780u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define WB_SID_LEN          0x110       /* (their extent, from the addresses the body uses) */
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
#define BH_BSS_C488         0x80B1C488u /* (bss, by use) */
#define BH_BSS_C498         0x80B1C498u /* (bss, by use) */
#define BH_BSS_C4A4         0x80B1C4A4u /* (bss, by use) */
#define BH_BSS_C4A8         0x80B1C4A8u /* (bss, by use) */
#define BH_BSS_C4AC         0x80B1C4ACu /* (bss, by use) */
#define BH_BSS_C4B0         0x80B1C4B0u /* (bss, by use) */
#define BH_BSS_C4B4         0x80B1C4B4u /* (bss, by use) */
#define BH_BSS_C4B8         0x80B1C4B8u /* (bss, by use) */
#define BH_BSS_C4BC         0x80B1C4BCu /* (bss, by use) */
#define BH_BSS_C4C0         0x80B1C4C0u /* (bss, by use) */
#define BH_BSS_C4C4         0x80B1C4C4u /* (bss, by use) */
#define BH_DATA_EC7C        0x80B0EC7Cu /* "g3d/block_help.brres" (data, by use) */
#define BH_DATA_EC94        0x80B0EC94u /* "block_help" (data, by use) */
#define BH_DATA_EFE4        0x80B0EFE4u /* (data, by use) */
#define BH_PROFILE          0x80B0EC70u /* the profile EN_BLOCK_HELP (id 594, its build first) and the unit's data after it */
#define BH_PTMF             0x80B0EFA0u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define BH_RO_5458          0x80AD5458u /* 0xFFFFFFFF (rodata, by use) */
#define BH_RO_5460          0x80AD5460u /* u32 0 (rodata, by use) */
#define BH_RO_5464          0x80AD5464u /* 1f (rodata, by use) */
#define BH_RO_5468          0x80AD5468u /* -12f (rodata, by use) */
#define BH_RO_546C          0x80AD546Cu /* 12f (rodata, by use) */
#define BH_RO_5470          0x80AD5470u /* 15f (rodata, by use) */
#define BH_RO_5474          0x80AD5474u /* 8f (rodata, by use) */
#define BH_RO_5478          0x80AD5478u /* 120f (rodata, by use) */
#define BH_STR_WAIT         0x80B0EFC4u /* "daEnBlockHelp_c::StateID_Wait" */
#define BH_VTABLE           0x80B0ECA0u /* daEnBlockHelp_c's vtable */
#define D_80020E70          0x80020E70u /* OPhysicsCallback2__15daEnBlockMain_c (by use) */
#define D_80021010          0x80021010u /* OPhysicsCallback3__15daEnBlockMain_c (by use) */
#define D_80021170          0x80021170u /* PhysicsCallback2__15daEnBlockMain_c (by use) */
#define D_80021180          0x80021180u /* PhysicsCallback1__15daEnBlockMain_c (by use) */
#define D_800211A0          0x800211A0u /* PhysicsCallback3__15daEnBlockMain_c (by use) */
#define D_802FD328          0x802FD328u /* __ptmf_null (by use) */
#define D_802FD32C          0x802FD32Cu /* (by use) */
#define D_802FD330          0x802FD330u /* (by use) */
#define D_80301EA8          0x80301EA8u /* __vt__15daEnBlockMain_c (by use) */
#define D_80310ED8          0x80310ED8u /* __vt__Q23dEf14dLevelEffect_c (by use) */
#define D_80315B90          0x80315B90u /* m_startGameInfo__7dInfo_c (by use) */
#define D_80315B98          0x80315B98u /* (by use) */
#define D_80317860          0x80317860u /* __vt__18dCircleLightMask_c (by use) */
#define D_80329518          0x80329518u /* __vt__Q23m3d8anmClr_c (by use) */
#define D_80329548          0x80329548u /* __vt__Q23m3d11anmTexPat_c (by use) */
#define D_803295D8          0x803295D8u /* __vt__Q23m3d6banm_c (by use) */
#define D_80329958          0x80329958u /* __vt__Q23mEf13levelEffect_c (by use) */
#define D_80352A34          0x80352A34u /* StateID_UpMove__15daEnBlockMain_c (by use) */
#define D_80352A74          0x80352A74u /* StateID_DownMove__15daEnBlockMain_c (by use) */
#define D_80357BF4          0x80357BF4u /* StateID_DieFall__5dEn_c (by use) */
#define D_80358004          0x80358004u /* (by use) */
#define D_80358104          0x80358104u /* (by use) */
#define D_80371B48          0x80371B48u /* (by use) */
#define D_80371B88          0x80371B88u /* (by use) */
#define D_80371BC8          0x80371BC8u /* (by use) */
#define D_80371C08          0x80371C08u /* (by use) */
#define D_80371C48          0x80371C48u /* (by use) */
#define D_80377A04          0x80377A04u /* mNoState__12dStateBase_c (by use) */
#define D_80377C48          0x80377C48u /* gameHeaps__5mHeap (by use) */
#define D_80429CA0          0x80429CA0u /* mNum__9daPyMng_c (by use) */
#define D_80429CA8          0x80429CA8u /* mActPlayerInfo__9daPyMng_c (by use) */
#define D_80429CFB          0x80429CFBu /* (by use) */
#define D_80429D40          0x80429D40u /* m_instance__11dActorMng_c (by use) */
#define D_80429D48          0x80429D48u /* instance__16dStageActorMgr_c (by use) */
#define D_80429D5C          0x80429D5Cu /* g_pSndObjEmy__6dAudio (by use) */
#define D_80429D60          0x80429D60u /* g_pSndObjMap__6dAudio (by use) */
#define D_80429DD0          0x80429DD0u /* m_bg_p__5dBg_c (by use) */
#define D_80429E00          0x80429E00u /* ms_Instance_p__14dBgParameter_c (by use) */
#define D_80429E98          0x80429E98u /* m_instance__5dCd_c (by use) */
#define D_80429EE8          0x80429EE8u /* m_instance__14dEffActorMng_c (by use) */
#define D_80429F7C          0x80429F7Cu /* m_instance__7dInfo_c (by use) */
#define D_8042A008          0x8042A008u /* m_instance__8dQuake_c (by use) */
#define D_8042A038          0x8042A038u /* DVDClass (by use) */
#define D_8042A040          0x8042A040u /* m_instance__10dSaveMng_c (by use) */
#define D_8042A050          0x8042A050u /* m_instance__11dScoreMng_c (by use) */
#define D_8042A070          0x8042A070u /* m_instance__13dStageTimer_c (by use) */
#define D_8042A078          0x8042A078u /* m_instance__16dSwitchFlagMng_c (by use) */
#define D_8042A100          0x8042A100u /* m_instance__16dWaterEntryMng_c (by use) */
#define D_8042A1C8          0x8042A1C8u /* m_instance__10dScStage_c (by use) */
#define D_8042A200          0x8042A200u /* m_exeFrame__10dScStage_c (by use) */
#define D_8042BB08          0x8042BB08u /* (by use) */
#define D_8042BB0C          0x8042BB0Cu /* (by use) */
#define D_8042C1A0          0x8042C1A0u /* (by use) */
#define D_8042C1B0          0x8042C1B0u /* (by use) */
#define D_8042C2D0          0x8042C2D0u /* (by use) */
#define D_8042C2D4          0x8042C2D4u /* (by use) */
#define D_8042C2D8          0x8042C2D8u /* (by use) */
#define D_8042CC88          0x8042CC88u /* smc_SCORE_X__11dScoreMng_c (by use) */
#define D_8042CC8C          0x8042CC8Cu /* smc_SCORE_Y__11dScoreMng_c (by use) */
#define D_809988D8          0x809988D8u /* (by use) */
#define D_80998958          0x80998958u /* (by use) */
#define D_809989D8          0x809989D8u /* (by use) */
#define D_80998A18          0x80998A18u /* (by use) */
#define D_809AE280          0x809AE280u /* __dt__8dIceInfoFv (by use) */
#define D_80ABC700          0x80ABC700u /* (by use) */
#define D_80ABCEA0          0x80ABCEA0u /* (by use) */
#define D_80ABF020          0x80ABF020u /* (by use) */
#define D_80ABF080          0x80ABF080u /* (by use) */
#define D_80AC2650          0x80AC2650u /* (by use) */
#define D_80AC26B0          0x80AC26B0u /* (by use) */
#define D_80AC2FE0          0x80AC2FE0u /* (by use) */
#define D_80AC3540          0x80AC3540u /* (by use) */
#define D_80AC3D90          0x80AC3D90u /* (by use) */
#define D_80AC41C0          0x80AC41C0u /* (by use) */
#define D_80AC4D30          0x80AC4D30u /* (by use) */
#define D_80AC5700          0x80AC5700u /* (by use) */
#define D_80AC7490          0x80AC7490u /* (by use) */
#define D_80AC74F0          0x80AC74F0u /* (by use) */
#define D_80AC8980          0x80AC8980u /* (by use) */
#define D_80AC89F0          0x80AC89F0u /* (by use) */
#define D_80AC9BB0          0x80AC9BB0u /* (by use) */
#define D_80AC9C10          0x80AC9C10u /* (by use) */
#define WBB_BSS_C4C8        0x80B1C4C8u /* (bss, by use) */
#define WBB_BSS_C4D8        0x80B1C4D8u /* (bss, by use) */
#define WBB_BSS_C4E4        0x80B1C4E4u /* (bss, by use) */
#define WBB_BSS_C4E8        0x80B1C4E8u /* (bss, by use) */
#define WBB_BSS_C4EC        0x80B1C4ECu /* (bss, by use) */
#define WBB_BSS_C4F0        0x80B1C4F0u /* (bss, by use) */
#define WBB_BSS_C4F4        0x80B1C4F4u /* (bss, by use) */
#define WBB_BSS_C4F8        0x80B1C4F8u /* (bss, by use) */
#define WBB_BSS_C4FC        0x80B1C4FCu /* (bss, by use) */
#define WBB_BSS_C500        0x80B1C500u /* (bss, by use) */
#define WBB_BSS_C504        0x80B1C504u /* (bss, by use) */
#define WBB_DATA_5DC0       0x80AD5DC0u /* (data, by use) */
#define WBB_DATA_F024       0x80B0F024u /* "g3d/waterbubble.brres" (data, by use) */
#define WBB_DATA_F03C       0x80B0F03Cu /* "waterbubble" (data, by use) */
#define WBB_DATA_F32C       0x80B0F32Cu /* (data, by use) */
#define WBB_PROFILE         0x80B0F018u /* the profile EN_WATER_BUBBLE_BULLET (id 379, its build first) and the unit's data after it */
#define WBB_PTMF            0x80B0F2E0u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define WBB_RO_5480         0x80AD5480u /* 0xFFFFFFFF (rodata, by use) */
#define WBB_RO_5488         0x80AD5488u /* u32 0 (rodata, by use) */
#define WBB_RO_548C         0x80AD548Cu /* u32 0 (rodata, by use) */
#define WBB_RO_5490         0x80AD5490u /* 32f (rodata, by use) */
#define WBB_RO_5494         0x80AD5494u /* 16f (rodata, by use) */
#define WBB_RO_5498         0x80AD5498u /* u32 0 (rodata, by use) */
#define WBB_RO_549C         0x80AD549Cu /* u32 0 (rodata, by use) */
#define WBB_RO_54A0         0x80AD54A0u /* 64f (rodata, by use) */
#define WBB_RO_54A4         0x80AD54A4u /* 48f (rodata, by use) */
#define WBB_RO_54A8         0x80AD54A8u /* u32 0 (rodata, by use) */
#define WBB_RO_54CC         0x80AD54CCu /* u32 0 (rodata, by use) */
#define WBB_RO_54F0         0x80AD54F0u /* -10f (rodata, by use) */
#define WBB_RO_54F4         0x80AD54F4u /* u32 0 (rodata, by use) */
#define WBB_RO_54F8         0x80AD54F8u /* 0.25f (rodata, by use) */
#define WBB_RO_54FC         0x80AD54FCu /* 22f (rodata, by use) */
#define WBB_RO_5500         0x80AD5500u /* 10f (rodata, by use) */
#define WBB_RO_5508         0x80AD5508u /* (double) 2^52: the int-to-float constant (rodata, by use) */
#define WBB_RO_5510         0x80AD5510u /* 4f (rodata, by use) */
#define WBB_RO_5514         0x80AD5514u /* 1f (rodata, by use) */
#define WBB_STR_MOVE        0x80B0F304u /* "daEnWaterBubbleBullet_c::StateID_Move" */
#define WBB_VTABLE          0x80B0F048u /* daEnWaterBubbleBullet_c's vtable */
#define WB_BSS_C780         0x80B1C780u /* (bss, by use) */
#define WB_BSS_C78C         0x80B1C78Cu /* (bss, by use) */
#define WB_BSS_C798         0x80B1C798u /* (bss, by use) */
#define WB_BSS_C79C         0x80B1C79Cu /* (bss, by use) */
#define WB_BSS_C7A0         0x80B1C7A0u /* (bss, by use) */
#define WB_BSS_C7A4         0x80B1C7A4u /* (bss, by use) */
#define WB_BSS_C7A8         0x80B1C7A8u /* (bss, by use) */
#define WB_BSS_C7AC         0x80B1C7ACu /* (bss, by use) */
#define WB_BSS_C7B0         0x80B1C7B0u /* (bss, by use) */
#define WB_BSS_C7B4         0x80B1C7B4u /* (bss, by use) */
#define WB_BSS_C7B8         0x80B1C7B8u /* (bss, by use) */
#define WB_BSS_C7BC         0x80B1C7BCu /* (bss, by use) */
#define WB_BSS_C7C0         0x80B1C7C0u /* (bss, by use) */
#define WB_BSS_C7CC         0x80B1C7CCu /* (bss, by use) */
#define WB_BSS_C7D8         0x80B1C7D8u /* (bss, by use) */
#define WB_BSS_C7DC         0x80B1C7DCu /* (bss, by use) */
#define WB_BSS_C7E0         0x80B1C7E0u /* (bss, by use) */
#define WB_BSS_C7E4         0x80B1C7E4u /* (bss, by use) */
#define WB_BSS_C7E8         0x80B1C7E8u /* (bss, by use) */
#define WB_BSS_C7EC         0x80B1C7ECu /* (bss, by use) */
#define WB_BSS_C7F0         0x80B1C7F0u /* (bss, by use) */
#define WB_BSS_C7F4         0x80B1C7F4u /* (bss, by use) */
#define WB_BSS_C7F8         0x80B1C7F8u /* (bss, by use) */
#define WB_BSS_C7FC         0x80B1C7FCu /* (bss, by use) */
#define WB_BSS_C800         0x80B1C800u /* (bss, by use) */
#define WB_BSS_C80C         0x80B1C80Cu /* (bss, by use) */
#define WB_BSS_C818         0x80B1C818u /* (bss, by use) */
#define WB_BSS_C81C         0x80B1C81Cu /* (bss, by use) */
#define WB_BSS_C820         0x80B1C820u /* (bss, by use) */
#define WB_BSS_C824         0x80B1C824u /* (bss, by use) */
#define WB_BSS_C828         0x80B1C828u /* (bss, by use) */
#define WB_BSS_C82C         0x80B1C82Cu /* (bss, by use) */
#define WB_BSS_C830         0x80B1C830u /* (bss, by use) */
#define WB_BSS_C834         0x80B1C834u /* (bss, by use) */
#define WB_BSS_C838         0x80B1C838u /* (bss, by use) */
#define WB_BSS_C83C         0x80B1C83Cu /* (bss, by use) */
#define WB_BSS_C840         0x80B1C840u /* (bss, by use) */
#define WB_BSS_C850         0x80B1C850u /* (bss, by use) */
#define WB_BSS_C85C         0x80B1C85Cu /* (bss, by use) */
#define WB_BSS_C860         0x80B1C860u /* (bss, by use) */
#define WB_BSS_C864         0x80B1C864u /* (bss, by use) */
#define WB_BSS_C868         0x80B1C868u /* (bss, by use) */
#define WB_BSS_C86C         0x80B1C86Cu /* (bss, by use) */
#define WB_BSS_C870         0x80B1C870u /* (bss, by use) */
#define WB_BSS_C874         0x80B1C874u /* (bss, by use) */
#define WB_BSS_C878         0x80B1C878u /* (bss, by use) */
#define WB_BSS_C87C         0x80B1C87Cu /* (bss, by use) */
#define WB_DATA_021C        0x80B1021Cu /* (data, by use) */
#define WB_DATA_0220        0x80B10220u /* (data, by use) */
#define WB_DATA_0224        0x80B10224u /* (data, by use) */
#define WB_DATA_0228        0x80B10228u /* (data, by use) */
#define WB_DATA_022C        0x80B1022Cu /* (data, by use) */
#define WB_DATA_0230        0x80B10230u /* (data, by use) */
#define WB_DATA_0234        0x80B10234u /* (data, by use) */
#define WB_DATA_0238        0x80B10238u /* (data, by use) */
#define WB_DATA_023C        0x80B1023Cu /* (data, by use) */
#define WB_DATA_0240        0x80B10240u /* (data, by use) */
#define WB_DATA_0244        0x80B10244u /* (data, by use) */
#define WB_DATA_0248        0x80B10248u /* (data, by use) */
#define WB_DATA_024C        0x80B1024Cu /* (data, by use) */
#define WB_DATA_0250        0x80B10250u /* (data, by use) */
#define WB_DATA_0254        0x80B10254u /* (data, by use) */
#define WB_DATA_0258        0x80B10258u /* (data, by use) */
#define WB_DATA_025C        0x80B1025Cu /* (data, by use) */
#define WB_DATA_0260        0x80B10260u /* (data, by use) */
#define WB_DATA_0264        0x80B10264u /* (data, by use) */
#define WB_DATA_0268        0x80B10268u /* (data, by use) */
#define WB_DATA_026C        0x80B1026Cu /* (data, by use) */
#define WB_DATA_0270        0x80B10270u /* (data, by use) */
#define WB_DATA_0274        0x80B10274u /* (data, by use) */
#define WB_DATA_0278        0x80B10278u /* (data, by use) */
#define WB_DATA_027C        0x80B1027Cu /* (data, by use) */
#define WB_DATA_0280        0x80B10280u /* (data, by use) */
#define WB_DATA_0284        0x80B10284u /* (data, by use) */
#define WB_DATA_0288        0x80B10288u /* "daEnWhiteBlock_c::StateID_Wait" (data, by use) */
#define WB_DATA_02A8        0x80B102A8u /* "daEnWhiteBlock_c::StateID_UpMove" (data, by use) */
#define WB_DATA_02CC        0x80B102CCu /* "daEnWhiteBlock_c::StateID_DownMove" (data, by use) */
#define WB_DATA_02F0        0x80B102F0u /* "daEnWhiteBlock_c::StateID_DownWait" (data, by use) */
#define WB_DATA_0314        0x80B10314u /* (data, by use) */
#define WB_DATA_0348        0x80B10348u /* (data, by use) */
#define WB_DATA_FEC8        0x80B0FEC8u /* (data, by use) */
#define WB_DATA_FED0        0x80B0FED0u /* "g3d/block_jump.brres" (data, by use) */
#define WB_DATA_FEE8        0x80B0FEE8u /* "block_jump" (data, by use) */
#define WB_PROFILE          0x80B0FEA0u /* the profile EN_WHITE_BLOCK (id 524, its build first) and the unit's data after it */
#define WB_PTMF             0x80B101F8u /* StateID_Wait's functions as PTMFs (finalize, execute, initialize: virtuals, {0, vtable slot, 0x60}) */
#define WB_RO_5768          0x80AD5768u /* 4.5f (rodata, by use) */
#define WB_RO_5774          0x80AD5774u /* u32 0 (rodata, by use) */
#define WB_RO_5778          0x80AD5778u /* -3500f (rodata, by use) */
#define WB_RO_577C          0x80AD577Cu /* 1f (rodata, by use) */
#define WB_RO_5780          0x80AD5780u /* -8f (rodata, by use) */
#define WB_RO_5784          0x80AD5784u /* 16f (rodata, by use) */
#define WB_RO_5788          0x80AD5788u /* 8f (rodata, by use) */
#define WB_RO_5790          0x80AD5790u /* 3f (rodata, by use) */
#define WB_RO_57D0          0x80AD57D0u /* 4.1f (rodata, by use) */
#define WB_RO_5810          0x80AD5810u /* 3.9f (rodata, by use) */
#define WB_RO_5850          0x80AD5850u /* 4.1f (rodata, by use) */
#define WB_RO_5890          0x80AD5890u /* 5.2f (rodata, by use) */
#define WB_RO_589C          0x80AD589Cu /* 4.5f (rodata, by use) */
#define WB_RO_58A0          0x80AD58A0u /* 0.64f (rodata, by use) */
#define WB_RO_58A4          0x80AD58A4u /* -4.5f (rodata, by use) */
#define WB_VTABLE           0x80B0FEF8u /* daEnWhiteBlock_c's vtable */
#define WIG_BSS_BF88        0x80B1BF88u /* (bss, by use) */
#define WIG_BSS_BF98        0x80B1BF98u /* (bss, by use) */
#define WIG_BSS_BFA4        0x80B1BFA4u /* (bss, by use) */
#define WIG_BSS_BFA8        0x80B1BFA8u /* (bss, by use) */
#define WIG_BSS_BFAC        0x80B1BFACu /* (bss, by use) */
#define WIG_BSS_BFB0        0x80B1BFB0u /* (bss, by use) */
#define WIG_BSS_BFB4        0x80B1BFB4u /* (bss, by use) */
#define WIG_BSS_BFB8        0x80B1BFB8u /* (bss, by use) */
#define WIG_BSS_BFBC        0x80B1BFBCu /* (bss, by use) */
#define WIG_BSS_BFC0        0x80B1BFC0u /* (bss, by use) */
#define WIG_BSS_BFC4        0x80B1BFC4u /* (bss, by use) */
#define WIG_BSS_BFC8        0x80B1BFC8u /* (bss, by use) */
#define WIG_BSS_BFD8        0x80B1BFD8u /* (bss, by use) */
#define WIG_BSS_BFE4        0x80B1BFE4u /* (bss, by use) */
#define WIG_BSS_BFE8        0x80B1BFE8u /* (bss, by use) */
#define WIG_BSS_BFEC        0x80B1BFECu /* (bss, by use) */
#define WIG_BSS_BFF0        0x80B1BFF0u /* (bss, by use) */
#define WIG_BSS_BFF4        0x80B1BFF4u /* (bss, by use) */
#define WIG_BSS_BFF8        0x80B1BFF8u /* (bss, by use) */
#define WIG_BSS_BFFC        0x80B1BFFCu /* (bss, by use) */
#define WIG_BSS_C000        0x80B1C000u /* (bss, by use) */
#define WIG_BSS_C004        0x80B1C004u /* (bss, by use) */
#define WIG_BSS_C008        0x80B1C008u /* (bss, by use) */
#define WIG_BSS_C018        0x80B1C018u /* (bss, by use) */
#define WIG_BSS_C024        0x80B1C024u /* (bss, by use) */
#define WIG_BSS_C028        0x80B1C028u /* (bss, by use) */
#define WIG_BSS_C02C        0x80B1C02Cu /* (bss, by use) */
#define WIG_BSS_C030        0x80B1C030u /* (bss, by use) */
#define WIG_BSS_C034        0x80B1C034u /* (bss, by use) */
#define WIG_BSS_C038        0x80B1C038u /* (bss, by use) */
#define WIG_BSS_C03C        0x80B1C03Cu /* (bss, by use) */
#define WIG_BSS_C040        0x80B1C040u /* (bss, by use) */
#define WIG_BSS_C044        0x80B1C044u /* (bss, by use) */
#define WIG_DATA_D754       0x80B0D754u /* (data, by use) */
#define WIG_PROFILE         0x80B0D3F0u /* the profile EN_WAKI_IGAPUKU (id 193, its build first) and the unit's data after it */
#define WIG_PTMF            0x80B0D680u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define WIG_RO_5100         0x80AD5100u /* u32 0 (rodata, by use) */
#define WIG_RO_5104         0x80AD5104u /* 32f (rodata, by use) */
#define WIG_RO_5108         0x80AD5108u /* 0.5f (rodata, by use) */
#define WIG_RO_510C         0x80AD510Cu /* 1484f (rodata, by use) */
#define WIG_RO_5110         0x80AD5110u /* (double) 2^52 + 2^31: the int-to-float constant (rodata, by use) */
#define WIG_STR_WAIT        0x80B0D6F0u /* "daEnWakiIgaPuku_c::StateID_Wait" */
#define WIG_STR_WAKI        0x80B0D710u /* "daEnWakiIgaPuku_c::StateID_Waki" */
#define WIG_STR_WATCH       0x80B0D730u /* "daEnWakiIgaPuku_c::StateID_Watch" */
#define WIG_VTABLE          0x80B0D400u /* daEnWakiIgaPuku_c's vtable */
#define WIS_VTABLE          0x80B0DFF0u /* daEnWallinsect_c's vtable */
#define WJU_BSS_C048        0x80B1C048u /* (bss, by use) */
#define WJU_BSS_C058        0x80B1C058u /* (bss, by use) */
#define WJU_BSS_C064        0x80B1C064u /* (bss, by use) */
#define WJU_BSS_C068        0x80B1C068u /* (bss, by use) */
#define WJU_BSS_C06C        0x80B1C06Cu /* (bss, by use) */
#define WJU_BSS_C070        0x80B1C070u /* (bss, by use) */
#define WJU_BSS_C074        0x80B1C074u /* (bss, by use) */
#define WJU_BSS_C078        0x80B1C078u /* (bss, by use) */
#define WJU_BSS_C07C        0x80B1C07Cu /* (bss, by use) */
#define WJU_BSS_C080        0x80B1C080u /* (bss, by use) */
#define WJU_BSS_C084        0x80B1C084u /* (bss, by use) */
#define WJU_DATA_DA60       0x80B0DA60u /* (data, by use) */
#define WJU_PROFILE         0x80B0D788u /* the profile EN_WAKI_JUGEM (id 167, its build first) and the unit's data after it */
#define WJU_PTMF            0x80B0DA18u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define WJU_RO_5118         0x80AD5118u /* u32 0 (rodata, by use) */
#define WJU_RO_511C         0x80AD511Cu /* 8f (rodata, by use) */
#define WJU_STR_WAKIMOVE    0x80B0DA3Cu /* "daEnWakiJugem_c::StateID_WakiMove" */
#define WJU_VTABLE          0x80B0D798u /* daEnWakiJugem_c's vtable */
#define WPK_BSS_C088        0x80B1C088u /* (bss, by use) */
#define WPK_BSS_C098        0x80B1C098u /* (bss, by use) */
#define WPK_BSS_C0A4        0x80B1C0A4u /* (bss, by use) */
#define WPK_BSS_C0A8        0x80B1C0A8u /* (bss, by use) */
#define WPK_BSS_C0AC        0x80B1C0ACu /* (bss, by use) */
#define WPK_BSS_C0B0        0x80B1C0B0u /* (bss, by use) */
#define WPK_BSS_C0B4        0x80B1C0B4u /* (bss, by use) */
#define WPK_BSS_C0B8        0x80B1C0B8u /* (bss, by use) */
#define WPK_BSS_C0BC        0x80B1C0BCu /* (bss, by use) */
#define WPK_BSS_C0C0        0x80B1C0C0u /* (bss, by use) */
#define WPK_BSS_C0C4        0x80B1C0C4u /* (bss, by use) */
#define WPK_BSS_C0C8        0x80B1C0C8u /* (bss, by use) */
#define WPK_BSS_C0D8        0x80B1C0D8u /* (bss, by use) */
#define WPK_BSS_C0E4        0x80B1C0E4u /* (bss, by use) */
#define WPK_BSS_C0E8        0x80B1C0E8u /* (bss, by use) */
#define WPK_BSS_C0EC        0x80B1C0ECu /* (bss, by use) */
#define WPK_BSS_C0F0        0x80B1C0F0u /* (bss, by use) */
#define WPK_BSS_C0F4        0x80B1C0F4u /* (bss, by use) */
#define WPK_BSS_C0F8        0x80B1C0F8u /* (bss, by use) */
#define WPK_BSS_C0FC        0x80B1C0FCu /* (bss, by use) */
#define WPK_BSS_C100        0x80B1C100u /* (bss, by use) */
#define WPK_BSS_C104        0x80B1C104u /* (bss, by use) */
#define WPK_BSS_C108        0x80B1C108u /* (bss, by use) */
#define WPK_BSS_C118        0x80B1C118u /* (bss, by use) */
#define WPK_BSS_C124        0x80B1C124u /* (bss, by use) */
#define WPK_BSS_C128        0x80B1C128u /* (bss, by use) */
#define WPK_BSS_C12C        0x80B1C12Cu /* (bss, by use) */
#define WPK_BSS_C130        0x80B1C130u /* (bss, by use) */
#define WPK_BSS_C134        0x80B1C134u /* (bss, by use) */
#define WPK_BSS_C138        0x80B1C138u /* (bss, by use) */
#define WPK_BSS_C13C        0x80B1C13Cu /* (bss, by use) */
#define WPK_BSS_C140        0x80B1C140u /* (bss, by use) */
#define WPK_BSS_C144        0x80B1C144u /* (bss, by use) */
#define WPK_BSS_C148        0x80B1C148u /* (bss, by use) */
#define WPK_BSS_C158        0x80B1C158u /* (bss, by use) */
#define WPK_BSS_C164        0x80B1C164u /* (bss, by use) */
#define WPK_BSS_C168        0x80B1C168u /* (bss, by use) */
#define WPK_BSS_C16C        0x80B1C16Cu /* (bss, by use) */
#define WPK_BSS_C170        0x80B1C170u /* (bss, by use) */
#define WPK_BSS_C174        0x80B1C174u /* (bss, by use) */
#define WPK_BSS_C178        0x80B1C178u /* (bss, by use) */
#define WPK_BSS_C17C        0x80B1C17Cu /* (bss, by use) */
#define WPK_BSS_C180        0x80B1C180u /* (bss, by use) */
#define WPK_BSS_C184        0x80B1C184u /* (bss, by use) */
#define WPK_BSS_C188        0x80B1C188u /* (bss, by use) */
#define WPK_BSS_C198        0x80B1C198u /* (bss, by use) */
#define WPK_BSS_C1A4        0x80B1C1A4u /* (bss, by use) */
#define WPK_BSS_C1A8        0x80B1C1A8u /* (bss, by use) */
#define WPK_BSS_C1AC        0x80B1C1ACu /* (bss, by use) */
#define WPK_BSS_C1B0        0x80B1C1B0u /* (bss, by use) */
#define WPK_BSS_C1B4        0x80B1C1B4u /* (bss, by use) */
#define WPK_BSS_C1B8        0x80B1C1B8u /* (bss, by use) */
#define WPK_BSS_C1BC        0x80B1C1BCu /* (bss, by use) */
#define WPK_BSS_C1C0        0x80B1C1C0u /* (bss, by use) */
#define WPK_BSS_C1C4        0x80B1C1C4u /* (bss, by use) */
#define WPK_BSS_C1C8        0x80B1C1C8u /* (bss, by use) */
#define WPK_BSS_C1D4        0x80B1C1D4u /* (bss, by use) */
#define WPK_BSS_C1E0        0x80B1C1E0u /* (bss, by use) */
#define WPK_BSS_C1E4        0x80B1C1E4u /* (bss, by use) */
#define WPK_BSS_C1E8        0x80B1C1E8u /* (bss, by use) */
#define WPK_BSS_C1EC        0x80B1C1ECu /* (bss, by use) */
#define WPK_BSS_C1F0        0x80B1C1F0u /* (bss, by use) */
#define WPK_BSS_C1F4        0x80B1C1F4u /* (bss, by use) */
#define WPK_BSS_C1F8        0x80B1C1F8u /* (bss, by use) */
#define WPK_BSS_C1FC        0x80B1C1FCu /* (bss, by use) */
#define WPK_BSS_C200        0x80B1C200u /* (bss, by use) */
#define WPK_BSS_C204        0x80B1C204u /* (bss, by use) */
#define WPK_DATA_5DC0       0x80AD5DC0u /* (data, by use) */
#define WPK_DATA_DAA4       0x80B0DAA4u /* "g3d/pakkun_walk.brres" (data, by use) */
#define WPK_DATA_DABC       0x80B0DABCu /* "pakkun_walk" (data, by use) */
#define WPK_DATA_DAC8       0x80B0DAC8u /* "walk" (data, by use) */
#define WPK_DATA_DAD0       0x80B0DAD0u /* "check" (data, by use) */
#define WPK_DATA_DAD8       0x80B0DAD8u /* "attack_st" (data, by use) */
#define WPK_DATA_DAE4       0x80B0DAE4u /* "attack" (data, by use) */
#define WPK_DATA_DAEC       0x80B0DAECu /* "attack_ed" (data, by use) */
#define WPK_DATA_DAF8       0x80B0DAF8u /* "dead" (data, by use) */
#define WPK_DATA_DB00       0x80B0DB00u /* "head" (data, by use) */
#define WPK_DATA_DD88       0x80B0DD88u /* (data, by use) */
#define WPK_DATA_DE84       0x80B0DE84u /* (data, by use) */
#define WPK_DATA_DE88       0x80B0DE88u /* (data, by use) */
#define WPK_DATA_DE8C       0x80B0DE8Cu /* (data, by use) */
#define WPK_DATA_DE90       0x80B0DE90u /* (data, by use) */
#define WPK_DATA_DE94       0x80B0DE94u /* (data, by use) */
#define WPK_DATA_DE98       0x80B0DE98u /* (data, by use) */
#define WPK_DATA_DE9C       0x80B0DE9Cu /* (data, by use) */
#define WPK_DATA_DEA0       0x80B0DEA0u /* (data, by use) */
#define WPK_DATA_DEA4       0x80B0DEA4u /* (data, by use) */
#define WPK_DATA_DF78       0x80B0DF78u /* (data, by use) */
#define WPK_DATA_DFAC       0x80B0DFACu /* (data, by use) */
#define WPK_PROFILE         0x80B0DA98u /* the profile EN_WALK_PAKKUN (id 103, its build first) and the unit's data after it */
#define WPK_PTMF            0x80B0DDD0u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define WPK_RO_5120         0x80AD5120u /* u32 0 (rodata, by use) */
#define WPK_RO_5130         0x80AD5130u /* u32 1 (rodata, by use) */
#define WPK_RO_5140         0x80AD5140u /* u32 0 (rodata, by use) */
#define WPK_RO_5168         0x80AD5168u /* 5.81511e-09f (rodata, by use) */
#define WPK_RO_516C         0x80AD516Cu /* 7.96436e-07f (rodata, by use) */
#define WPK_RO_5178         0x80AD5178u /* 1f (rodata, by use) */
#define WPK_RO_517C         0x80AD517Cu /* 16f (rodata, by use) */
#define WPK_RO_5180         0x80AD5180u /* 200f (rodata, by use) */
#define WPK_RO_5184         0x80AD5184u /* 32f (rodata, by use) */
#define WPK_RO_5188         0x80AD5188u /* (double) 2^52: the int-to-float constant (rodata, by use) */
#define WPK_RO_5190         0x80AD5190u /* 0.5f (rodata, by use) */
#define WPK_RO_5194         0x80AD5194u /* u32 0 (rodata, by use) */
#define WPK_RO_5198         0x80AD5198u /* 24f (rodata, by use) */
#define WPK_RO_519C         0x80AD519Cu /* 6f (rodata, by use) */
#define WPK_RO_51A0         0x80AD51A0u /* -16f (rodata, by use) */
#define WPK_RO_51A4         0x80AD51A4u /* 1.25f (rodata, by use) */
#define WPK_RO_51A8         0x80AD51A8u /* -1.25f (rodata, by use) */
#define WPK_RO_51AC         0x80AD51ACu /* 4.5f (rodata, by use) */
#define WPK_RO_51B0         0x80AD51B0u /* u32 0 (rodata, by use) */
#define WPK_RO_51D0         0x80AD51D0u /* 5500f (rodata, by use) */
#define WPK_RO_51D4         0x80AD51D4u /* 4f (rodata, by use) */
#define WPK_RO_51D8         0x80AD51D8u /* 8f (rodata, by use) */
#define WPK_RO_51DC         0x80AD51DCu /* 29f (rodata, by use) */
#define WPK_RO_51E0         0x80AD51E0u /* 27f (rodata, by use) */
#define WPK_RO_51E4         0x80AD51E4u /* 1.55f (rodata, by use) */
#define WPK_RO_51E8         0x80AD51E8u /* 1.917f (rodata, by use) */
#define WPK_RO_51EC         0x80AD51ECu /* 2f (rodata, by use) */
#define WPK_RO_51F0         0x80AD51F0u /* 1.75f (rodata, by use) */
#define WPK_RO_51F4         0x80AD51F4u /* 1.194f (rodata, by use) */
#define WPK_RO_51F8         0x80AD51F8u /* 3f (rodata, by use) */
#define WPK_RO_5200         0x80AD5200u /* 1f (rodata, by use) */
#define WPK_RO_5208         0x80AD5208u /* 31f (rodata, by use) */
#define WPK_RO_520C         0x80AD520Cu /* 22f (rodata, by use) */
#define WPK_RO_5210         0x80AD5210u /* 0x2000E000 (rodata, by use) */
#define WPK_RO_5214         0x80AD5214u /* 0x6000A000 (rodata, by use) */
#define WPK_RO_5218         0x80AD5218u /* 4500f (rodata, by use) */
#define WPK_RO_5220         0x80AD5220u /* (double) 2^52 + 2^31: the int-to-float constant (rodata, by use) */
#define WPK_STR_ATTACK      0x80B0DF0Cu /* "daEnWalkPakkun_c::StateID_Attack" */
#define WPK_STR_ATTACKED    0x80B0DF30u /* "daEnWalkPakkun_c::StateID_AttackEd" */
#define WPK_STR_ATTACKST    0x80B0DEE8u /* "daEnWalkPakkun_c::StateID_AttackSt" */
#define WPK_STR_DIEFALL     0x80B0DF54u /* "daEnWalkPakkun_c::StateID_DieFall" */
#define WPK_STR_TURN        0x80B0DEC8u /* "daEnWalkPakkun_c::StateID_Turn" */
#define WPK_STR_WALK        0x80B0DEA8u /* "daEnWalkPakkun_c::StateID_Walk" */
#define WPK_VTABLE          0x80B0DB08u /* daEnWalkPakkun_c's vtable */
#define WPP_BSS_C508        0x80B1C508u /* (bss, by use) */
#define WPP_BSS_C518        0x80B1C518u /* (bss, by use) */
#define WPP_BSS_C524        0x80B1C524u /* (bss, by use) */
#define WPP_BSS_C528        0x80B1C528u /* (bss, by use) */
#define WPP_BSS_C52C        0x80B1C52Cu /* (bss, by use) */
#define WPP_BSS_C530        0x80B1C530u /* (bss, by use) */
#define WPP_BSS_C534        0x80B1C534u /* (bss, by use) */
#define WPP_BSS_C538        0x80B1C538u /* (bss, by use) */
#define WPP_BSS_C53C        0x80B1C53Cu /* (bss, by use) */
#define WPP_BSS_C540        0x80B1C540u /* (bss, by use) */
#define WPP_BSS_C544        0x80B1C544u /* (bss, by use) */
#define WPP_BSS_C548        0x80B1C548u /* (bss, by use) */
#define WPP_BSS_C558        0x80B1C558u /* (bss, by use) */
#define WPP_BSS_C564        0x80B1C564u /* (bss, by use) */
#define WPP_BSS_C568        0x80B1C568u /* (bss, by use) */
#define WPP_BSS_C56C        0x80B1C56Cu /* (bss, by use) */
#define WPP_BSS_C570        0x80B1C570u /* (bss, by use) */
#define WPP_BSS_C574        0x80B1C574u /* (bss, by use) */
#define WPP_BSS_C578        0x80B1C578u /* (bss, by use) */
#define WPP_BSS_C57C        0x80B1C57Cu /* (bss, by use) */
#define WPP_BSS_C580        0x80B1C580u /* (bss, by use) */
#define WPP_BSS_C584        0x80B1C584u /* (bss, by use) */
#define WPP_DATA_F370       0x80B0F370u /* "g3d/paipo.brres" (data, by use) */
#define WPP_DATA_F380       0x80B0F380u /* "paipo" (data, by use) */
#define WPP_DATA_F690       0x80B0F690u /* (data, by use) */
#define WPP_PROFILE         0x80B0F360u /* the profile EN_WATERPAIPO (id 331, its build first) and the unit's data after it */
#define WPP_PTMF            0x80B0F608u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define WPP_RO_5518         0x80AD5518u /* u32 0 (rodata, by use) */
#define WPP_RO_553C         0x80AD553Cu /* 1f (rodata, by use) */
#define WPP_RO_5540         0x80AD5540u /* u32 0 (rodata, by use) */
#define WPP_RO_5544         0x80AD5544u /* 16f (rodata, by use) */
#define WPP_RO_5548         0x80AD5548u /* -2500f (rodata, by use) */
#define WPP_RO_554C         0x80AD554Cu /* 10f (rodata, by use) */
#define WPP_RO_5550         0x80AD5550u /* 0.25f (rodata, by use) */
#define WPP_RO_5554         0x80AD5554u /* 0.00390625f (rodata, by use) */
#define WPP_RO_5558         0x80AD5558u /* 2f (rodata, by use) */
#define WPP_STR_MOVE        0x80B0F670u /* "daEnWaterPaipo_c::StateID_Move" */
#define WPP_STR_WAKI        0x80B0F650u /* "daEnWaterPaipo_c::StateID_Waki" */
#define WPP_VTABLE          0x80B0F388u /* daEnWaterPaipo_c's vtable */
#define WST_BSS_C708        0x80B1C708u /* (bss, by use) */
#define WST_BSS_C710        0x80B1C710u /* (bss, by use) */
#define WST_BSS_C714        0x80B1C714u /* (bss, by use) */
#define WST_BSS_C718        0x80B1C718u /* (bss, by use) */
#define WST_BSS_C71C        0x80B1C71Cu /* (bss, by use) */
#define WST_BSS_C720        0x80B1C720u /* (bss, by use) */
#define WST_BSS_C724        0x80B1C724u /* (bss, by use) */
#define WST_BSS_C728        0x80B1C728u /* (bss, by use) */
#define WST_BSS_C72C        0x80B1C72Cu /* (bss, by use) */
#define WST_BSS_C730        0x80B1C730u /* (bss, by use) */
#define WST_BSS_C738        0x80B1C738u /* (bss, by use) */
#define WST_BSS_C73C        0x80B1C73Cu /* (bss, by use) */
#define WST_BSS_C740        0x80B1C740u /* (bss, by use) */
#define WST_BSS_C744        0x80B1C744u /* (bss, by use) */
#define WST_BSS_C748        0x80B1C748u /* (bss, by use) */
#define WST_BSS_C74C        0x80B1C74Cu /* (bss, by use) */
#define WST_BSS_C750        0x80B1C750u /* (bss, by use) */
#define WST_BSS_C754        0x80B1C754u /* (bss, by use) */
#define WST_BSS_C758        0x80B1C758u /* (bss, by use) */
#define WST_BSS_C760        0x80B1C760u /* (bss, by use) */
#define WST_BSS_C764        0x80B1C764u /* (bss, by use) */
#define WST_BSS_C768        0x80B1C768u /* (bss, by use) */
#define WST_BSS_C76C        0x80B1C76Cu /* (bss, by use) */
#define WST_BSS_C770        0x80B1C770u /* (bss, by use) */
#define WST_BSS_C774        0x80B1C774u /* (bss, by use) */
#define WST_BSS_C778        0x80B1C778u /* (bss, by use) */
#define WST_BSS_C77C        0x80B1C77Cu /* (bss, by use) */
#define WST_DATA_FC0C       0x80B0FC0Cu /* "Wm_ob_stream" (data, by use) */
#define WST_RO_5628         0x80AD5628u /* u32 0 (rodata, by use) */
#define WST_RO_5650         0x80AD5650u /* 0.101562f (rodata, by use) */
#define WST_RO_5670         0x80AD5670u /* u32 13 (rodata, by use) */
#define WST_RO_5690         0x80AD5690u /* u32 15 (rodata, by use) */
#define WST_RO_56B8         0x80AD56B8u /* 23f (rodata, by use) */
#define WST_RO_56BC         0x80AD56BCu /* 1.3f (rodata, by use) */
#define WST_RO_56C0         0x80AD56C0u /* 16f (rodata, by use) */
#define WST_RO_56D0         0x80AD56D0u /* u32 0 (rodata, by use) */
#define WST_RO_56E0         0x80AD56E0u /* u32 0 (rodata, by use) */
#define WST_RO_56F8         0x80AD56F8u /* 128f (rodata, by use) */
#define WST_RO_56FC         0x80AD56FCu /* u32 0 (rodata, by use) */
#define WST_RO_5700         0x80AD5700u /* 1f (rodata, by use) */
#define WST_RO_5704         0x80AD5704u /* -1f (rodata, by use) */
#define WST_RO_5708         0x80AD5708u /* 48f (rodata, by use) */
#define WST_RO_5710         0x80AD5710u /* u32 0 (rodata, by use) */
#define WST_RO_5720         0x80AD5720u /* 48f (rodata, by use) */
#define WST_RO_5730         0x80AD5730u /* 14f (rodata, by use) */
#define WST_RO_5740         0x80AD5740u /* 48f (rodata, by use) */
#define WST_RO_5750         0x80AD5750u /* u32 32768 (rodata, by use) */
#define WST_RO_5758         0x80AD5758u /* 5500f (rodata, by use) */
#define WST_RO_575C         0x80AD575Cu /* 16f (rodata, by use) */
#define WST_RO_5760         0x80AD5760u /* 0.0625f (rodata, by use) */
#define WST_VTABLE          0x80B0FC20u /* daEnWaterstream_c's vtable */
#define WTP_BSS_C588        0x80B1C588u /* (bss, by use) */
#define WTP_BSS_C598        0x80B1C598u /* (bss, by use) */
#define WTP_BSS_C5A4        0x80B1C5A4u /* (bss, by use) */
#define WTP_BSS_C5A8        0x80B1C5A8u /* (bss, by use) */
#define WTP_BSS_C5AC        0x80B1C5ACu /* (bss, by use) */
#define WTP_BSS_C5B0        0x80B1C5B0u /* (bss, by use) */
#define WTP_BSS_C5B4        0x80B1C5B4u /* (bss, by use) */
#define WTP_BSS_C5B8        0x80B1C5B8u /* (bss, by use) */
#define WTP_BSS_C5BC        0x80B1C5BCu /* (bss, by use) */
#define WTP_BSS_C5C0        0x80B1C5C0u /* (bss, by use) */
#define WTP_BSS_C5C4        0x80B1C5C4u /* (bss, by use) */
#define WTP_BSS_C5C8        0x80B1C5C8u /* (bss, by use) */
#define WTP_BSS_C5D8        0x80B1C5D8u /* (bss, by use) */
#define WTP_BSS_C5E4        0x80B1C5E4u /* (bss, by use) */
#define WTP_BSS_C5E8        0x80B1C5E8u /* (bss, by use) */
#define WTP_BSS_C5EC        0x80B1C5ECu /* (bss, by use) */
#define WTP_BSS_C5F0        0x80B1C5F0u /* (bss, by use) */
#define WTP_BSS_C5F4        0x80B1C5F4u /* (bss, by use) */
#define WTP_BSS_C5F8        0x80B1C5F8u /* (bss, by use) */
#define WTP_BSS_C5FC        0x80B1C5FCu /* (bss, by use) */
#define WTP_BSS_C600        0x80B1C600u /* (bss, by use) */
#define WTP_BSS_C604        0x80B1C604u /* (bss, by use) */
#define WTP_BSS_C608        0x80B1C608u /* (bss, by use) */
#define WTP_BSS_C618        0x80B1C618u /* (bss, by use) */
#define WTP_BSS_C624        0x80B1C624u /* (bss, by use) */
#define WTP_BSS_C628        0x80B1C628u /* (bss, by use) */
#define WTP_BSS_C62C        0x80B1C62Cu /* (bss, by use) */
#define WTP_BSS_C630        0x80B1C630u /* (bss, by use) */
#define WTP_BSS_C634        0x80B1C634u /* (bss, by use) */
#define WTP_BSS_C638        0x80B1C638u /* (bss, by use) */
#define WTP_BSS_C63C        0x80B1C63Cu /* (bss, by use) */
#define WTP_BSS_C640        0x80B1C640u /* (bss, by use) */
#define WTP_BSS_C644        0x80B1C644u /* (bss, by use) */
#define WTP_BSS_C648        0x80B1C648u /* (bss, by use) */
#define WTP_BSS_C658        0x80B1C658u /* (bss, by use) */
#define WTP_BSS_C664        0x80B1C664u /* (bss, by use) */
#define WTP_BSS_C668        0x80B1C668u /* (bss, by use) */
#define WTP_BSS_C66C        0x80B1C66Cu /* (bss, by use) */
#define WTP_BSS_C670        0x80B1C670u /* (bss, by use) */
#define WTP_BSS_C674        0x80B1C674u /* (bss, by use) */
#define WTP_BSS_C678        0x80B1C678u /* (bss, by use) */
#define WTP_BSS_C67C        0x80B1C67Cu /* (bss, by use) */
#define WTP_BSS_C680        0x80B1C680u /* (bss, by use) */
#define WTP_BSS_C684        0x80B1C684u /* (bss, by use) */
#define WTP_BSS_C688        0x80B1C688u /* (bss, by use) */
#define WTP_BSS_C698        0x80B1C698u /* (bss, by use) */
#define WTP_BSS_C6A4        0x80B1C6A4u /* (bss, by use) */
#define WTP_BSS_C6A8        0x80B1C6A8u /* (bss, by use) */
#define WTP_BSS_C6AC        0x80B1C6ACu /* (bss, by use) */
#define WTP_BSS_C6B0        0x80B1C6B0u /* (bss, by use) */
#define WTP_BSS_C6B4        0x80B1C6B4u /* (bss, by use) */
#define WTP_BSS_C6B8        0x80B1C6B8u /* (bss, by use) */
#define WTP_BSS_C6BC        0x80B1C6BCu /* (bss, by use) */
#define WTP_BSS_C6C0        0x80B1C6C0u /* (bss, by use) */
#define WTP_BSS_C6C4        0x80B1C6C4u /* (bss, by use) */
#define WTP_BSS_C6C8        0x80B1C6C8u /* (bss, by use) */
#define WTP_BSS_C6D4        0x80B1C6D4u /* (bss, by use) */
#define WTP_BSS_C6E0        0x80B1C6E0u /* (bss, by use) */
#define WTP_BSS_C6E4        0x80B1C6E4u /* (bss, by use) */
#define WTP_BSS_C6E8        0x80B1C6E8u /* (bss, by use) */
#define WTP_BSS_C6EC        0x80B1C6ECu /* (bss, by use) */
#define WTP_BSS_C6F0        0x80B1C6F0u /* (bss, by use) */
#define WTP_BSS_C6F4        0x80B1C6F4u /* (bss, by use) */
#define WTP_BSS_C6F8        0x80B1C6F8u /* (bss, by use) */
#define WTP_BSS_C6FC        0x80B1C6FCu /* (bss, by use) */
#define WTP_BSS_C700        0x80B1C700u /* (bss, by use) */
#define WTP_BSS_C704        0x80B1C704u /* (bss, by use) */
#define WTP_DATA_5DC0       0x80AD5DC0u /* (data, by use) */
#define WTP_DATA_F6F0       0x80B0F6F0u /* "g3d/pakkun_water.brres" (data, by use) */
#define WTP_DATA_F708       0x80B0F708u /* "pakkun_water" (data, by use) */
#define WTP_DATA_F718       0x80B0F718u /* "foo" (data, by use) */
#define WTP_DATA_F71C       0x80B0F71Cu /* "Wm_en_pakkun_foo" (data, by use) */
#define WTP_DATA_F730       0x80B0F730u /* "Wm_en_pakkunsweat" (data, by use) */
#define WTP_DATA_FA94       0x80B0FA94u /* (data, by use) */
#define WTP_DATA_FA98       0x80B0FA98u /* (data, by use) */
#define WTP_DATA_FA9C       0x80B0FA9Cu /* (data, by use) */
#define WTP_DATA_FAA0       0x80B0FAA0u /* (data, by use) */
#define WTP_DATA_FAA4       0x80B0FAA4u /* (data, by use) */
#define WTP_DATA_FAA8       0x80B0FAA8u /* (data, by use) */
#define WTP_DATA_FAAC       0x80B0FAACu /* (data, by use) */
#define WTP_DATA_FAB0       0x80B0FAB0u /* (data, by use) */
#define WTP_DATA_FAB4       0x80B0FAB4u /* (data, by use) */
#define WTP_DATA_FB98       0x80B0FB98u /* (data, by use) */
#define WTP_DATA_FBCC       0x80B0FBCCu /* (data, by use) */
#define WTP_PROFILE         0x80B0F6C8u /* the profile EN_WATERPAKKUN (id 332, its build first) and the unit's data after it */
#define WTP_PTMF            0x80B0F9E0u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define WTP_RO_5560         0x80AD5560u /* u32 0 (rodata, by use) */
#define WTP_RO_5584         0x80AD5584u /* u32 0 (rodata, by use) */
#define WTP_RO_5590         0x80AD5590u /* 0x80B0F6D4 (rodata, by use) */
#define WTP_RO_55C0         0x80AD55C0u /* u32 0 (rodata, by use) */
#define WTP_RO_55C4         0x80AD55C4u /* 12f (rodata, by use) */
#define WTP_RO_55C8         0x80AD55C8u /* 32f (rodata, by use) */
#define WTP_RO_55CC         0x80AD55CCu /* 1f (rodata, by use) */
#define WTP_RO_55D0         0x80AD55D0u /* 8f (rodata, by use) */
#define WTP_RO_55D4         0x80AD55D4u /* 3f (rodata, by use) */
#define WTP_RO_55D8         0x80AD55D8u /* 0.25f (rodata, by use) */
#define WTP_RO_55DC         0x80AD55DCu /* -12f (rodata, by use) */
#define WTP_RO_55E0         0x80AD55E0u /* 3.5f (rodata, by use) */
#define WTP_RO_55E4         0x80AD55E4u /* 2f (rodata, by use) */
#define WTP_RO_55E8         0x80AD55E8u /* 1.6f (rodata, by use) */
#define WTP_RO_55EC         0x80AD55ECu /* 0.00390625f (rodata, by use) */
#define WTP_RO_55F0         0x80AD55F0u /* 16384f (rodata, by use) */
#define WTP_RO_55F4         0x80AD55F4u /* 4096f (rodata, by use) */
#define WTP_RO_55F8         0x80AD55F8u /* 48f (rodata, by use) */
#define WTP_RO_55FC         0x80AD55FCu /* 0.2f (rodata, by use) */
#define WTP_RO_5600         0x80AD5600u /* 0.8f (rodata, by use) */
#define WTP_RO_5604         0x80AD5604u /* 96f (rodata, by use) */
#define WTP_RO_5608         0x80AD5608u /* 40f (rodata, by use) */
#define WTP_RO_560C         0x80AD560Cu /* 4f (rodata, by use) */
#define WTP_RO_5610         0x80AD5610u /* 0.5f (rodata, by use) */
#define WTP_RO_5618         0x80AD5618u /* -0.075f (rodata, by use) */
#define WTP_RO_561C         0x80AD561Cu /* -2f (rodata, by use) */
#define WTP_RO_5620         0x80AD5620u /* 0x0200FE00 (rodata, by use) */
#define WTP_STR_DIEFALL     0x80B0FB74u /* "daEnWaterPakkun_c::StateID_DieFall" */
#define WTP_STR_FOOFALL     0x80B0FB04u /* "daEnWaterPakkun_c::StateID_FooFall" */
#define WTP_STR_FOOFALL_END 0x80B0FB28u /* "daEnWaterPakkun_c::StateID_FooFall_End" */
#define WTP_STR_FOORISE     0x80B0FAB8u /* "daEnWaterPakkun_c::StateID_FooRise" */
#define WTP_STR_FOORISE_END 0x80B0FADCu /* "daEnWaterPakkun_c::StateID_FooRise_End" */
#define WTP_STR_HURRY       0x80B0FB50u /* "daEnWaterPakkun_c::StateID_Hurry" */
#define WTP_VTABLE          0x80B0F748u /* daEnWaterPakkun_c's vtable */
#define WWP_BSS_C408        0x80B1C408u /* (bss, by use) */
#define WWP_BSS_C418        0x80B1C418u /* (bss, by use) */
#define WWP_BSS_C424        0x80B1C424u /* (bss, by use) */
#define WWP_BSS_C428        0x80B1C428u /* (bss, by use) */
#define WWP_BSS_C42C        0x80B1C42Cu /* (bss, by use) */
#define WWP_BSS_C430        0x80B1C430u /* (bss, by use) */
#define WWP_BSS_C434        0x80B1C434u /* (bss, by use) */
#define WWP_BSS_C438        0x80B1C438u /* (bss, by use) */
#define WWP_BSS_C43C        0x80B1C43Cu /* (bss, by use) */
#define WWP_BSS_C440        0x80B1C440u /* (bss, by use) */
#define WWP_BSS_C444        0x80B1C444u /* (bss, by use) */
#define WWP_BSS_C448        0x80B1C448u /* (bss, by use) */
#define WWP_BSS_C458        0x80B1C458u /* (bss, by use) */
#define WWP_BSS_C464        0x80B1C464u /* (bss, by use) */
#define WWP_BSS_C468        0x80B1C468u /* (bss, by use) */
#define WWP_BSS_C46C        0x80B1C46Cu /* (bss, by use) */
#define WWP_BSS_C470        0x80B1C470u /* (bss, by use) */
#define WWP_BSS_C474        0x80B1C474u /* (bss, by use) */
#define WWP_BSS_C478        0x80B1C478u /* (bss, by use) */
#define WWP_BSS_C47C        0x80B1C47Cu /* (bss, by use) */
#define WWP_BSS_C480        0x80B1C480u /* (bss, by use) */
#define WWP_BSS_C484        0x80B1C484u /* (bss, by use) */
#define WWP_DATA_E8FC       0x80B0E8FCu /* "g3d/wanwan.brres" (data, by use) */
#define WWP_DATA_E910       0x80B0E910u /* "wanwan" (data, by use) */
#define WWP_DATA_E918       0x80B0E918u /* "wanwan_kui" (data, by use) */
#define WWP_DATA_E924       0x80B0E924u /* "wanwan_chain_ring" (data, by use) */
#define WWP_DATA_EC3C       0x80B0EC3Cu /* (data, by use) */
#define WWP_PROFILE         0x80B0E8F0u /* the profile EN_WANWAN_PILE (id 190, its build first) and the unit's data after it */
#define WWP_PTMF            0x80B0EBB8u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define WWP_RO_5408         0x80AD5408u /* u32 0 (rodata, by use) */
#define WWP_RO_540C         0x80AD540Cu /* -1f (rodata, by use) */
#define WWP_RO_5410         0x80AD5410u /* 30f (rodata, by use) */
#define WWP_RO_5414         0x80AD5414u /* -32f (rodata, by use) */
#define WWP_RO_5418         0x80AD5418u /* 1500f (rodata, by use) */
#define WWP_RO_541C         0x80AD541Cu /* 1f (rodata, by use) */
#define WWP_RO_5420         0x80AD5420u /* 80f (rodata, by use) */
#define WWP_RO_5424         0x80AD5424u /* u32 0 (rodata, by use) */
#define WWP_RO_5428         0x80AD5428u /* 54f (rodata, by use) */
#define WWP_RO_542C         0x80AD542Cu /* 16f (rodata, by use) */
#define WWP_RO_5430         0x80AD5430u /* 108f (rodata, by use) */
#define WWP_RO_5434         0x80AD5434u /* -8f (rodata, by use) */
#define WWP_RO_5438         0x80AD5438u /* 48f (rodata, by use) */
#define WWP_RO_543C         0x80AD543Cu /* 8f (rodata, by use) */
#define WWP_RO_5440         0x80AD5440u /* 24f (rodata, by use) */
#define WWP_RO_5448         0x80AD5448u /* 12f (rodata, by use) */
#define WWP_RO_544C         0x80AD544Cu /* -2f (rodata, by use) */
#define WWP_RO_5450         0x80AD5450u /* (double) 2^52 + 2^31: the int-to-float constant (rodata, by use) */
#define WWP_STR_DAMAGE      0x80B0EC1Cu /* "daEnWanPile_c::StateID_Damage" */
#define WWP_STR_WAIT        0x80B0EC00u /* "daEnWanPile_c::StateID_Wait" */
#define WWP_VTABLE          0x80B0E938u /* daEnWanPile_c's vtable */
#define WW_BSS_C208         0x80B1C208u /* (bss, by use) */
#define WW_BSS_C218         0x80B1C218u /* (bss, by use) */
#define WW_BSS_C224         0x80B1C224u /* (bss, by use) */
#define WW_BSS_C228         0x80B1C228u /* (bss, by use) */
#define WW_BSS_C22C         0x80B1C22Cu /* (bss, by use) */
#define WW_BSS_C230         0x80B1C230u /* (bss, by use) */
#define WW_BSS_C234         0x80B1C234u /* (bss, by use) */
#define WW_BSS_C238         0x80B1C238u /* (bss, by use) */
#define WW_BSS_C23C         0x80B1C23Cu /* (bss, by use) */
#define WW_BSS_C240         0x80B1C240u /* (bss, by use) */
#define WW_BSS_C244         0x80B1C244u /* (bss, by use) */
#define WW_BSS_C248         0x80B1C248u /* (bss, by use) */
#define WW_BSS_C258         0x80B1C258u /* (bss, by use) */
#define WW_BSS_C264         0x80B1C264u /* (bss, by use) */
#define WW_BSS_C268         0x80B1C268u /* (bss, by use) */
#define WW_BSS_C26C         0x80B1C26Cu /* (bss, by use) */
#define WW_BSS_C270         0x80B1C270u /* (bss, by use) */
#define WW_BSS_C274         0x80B1C274u /* (bss, by use) */
#define WW_BSS_C278         0x80B1C278u /* (bss, by use) */
#define WW_BSS_C27C         0x80B1C27Cu /* (bss, by use) */
#define WW_BSS_C280         0x80B1C280u /* (bss, by use) */
#define WW_BSS_C284         0x80B1C284u /* (bss, by use) */
#define WW_BSS_C288         0x80B1C288u /* (bss, by use) */
#define WW_BSS_C298         0x80B1C298u /* (bss, by use) */
#define WW_BSS_C2A4         0x80B1C2A4u /* (bss, by use) */
#define WW_BSS_C2A8         0x80B1C2A8u /* (bss, by use) */
#define WW_BSS_C2AC         0x80B1C2ACu /* (bss, by use) */
#define WW_BSS_C2B0         0x80B1C2B0u /* (bss, by use) */
#define WW_BSS_C2B4         0x80B1C2B4u /* (bss, by use) */
#define WW_BSS_C2B8         0x80B1C2B8u /* (bss, by use) */
#define WW_BSS_C2BC         0x80B1C2BCu /* (bss, by use) */
#define WW_BSS_C2C0         0x80B1C2C0u /* (bss, by use) */
#define WW_BSS_C2C4         0x80B1C2C4u /* (bss, by use) */
#define WW_BSS_C2C8         0x80B1C2C8u /* (bss, by use) */
#define WW_BSS_C2D8         0x80B1C2D8u /* (bss, by use) */
#define WW_BSS_C2E4         0x80B1C2E4u /* (bss, by use) */
#define WW_BSS_C2E8         0x80B1C2E8u /* (bss, by use) */
#define WW_BSS_C2EC         0x80B1C2ECu /* (bss, by use) */
#define WW_BSS_C2F0         0x80B1C2F0u /* (bss, by use) */
#define WW_BSS_C2F4         0x80B1C2F4u /* (bss, by use) */
#define WW_BSS_C2F8         0x80B1C2F8u /* (bss, by use) */
#define WW_BSS_C2FC         0x80B1C2FCu /* (bss, by use) */
#define WW_BSS_C300         0x80B1C300u /* (bss, by use) */
#define WW_BSS_C304         0x80B1C304u /* (bss, by use) */
#define WW_BSS_C308         0x80B1C308u /* (bss, by use) */
#define WW_BSS_C318         0x80B1C318u /* (bss, by use) */
#define WW_BSS_C324         0x80B1C324u /* (bss, by use) */
#define WW_BSS_C328         0x80B1C328u /* (bss, by use) */
#define WW_BSS_C32C         0x80B1C32Cu /* (bss, by use) */
#define WW_BSS_C330         0x80B1C330u /* (bss, by use) */
#define WW_BSS_C334         0x80B1C334u /* (bss, by use) */
#define WW_BSS_C338         0x80B1C338u /* (bss, by use) */
#define WW_BSS_C33C         0x80B1C33Cu /* (bss, by use) */
#define WW_BSS_C340         0x80B1C340u /* (bss, by use) */
#define WW_BSS_C344         0x80B1C344u /* (bss, by use) */
#define WW_BSS_C348         0x80B1C348u /* (bss, by use) */
#define WW_BSS_C358         0x80B1C358u /* (bss, by use) */
#define WW_BSS_C364         0x80B1C364u /* (bss, by use) */
#define WW_BSS_C368         0x80B1C368u /* (bss, by use) */
#define WW_BSS_C36C         0x80B1C36Cu /* (bss, by use) */
#define WW_BSS_C370         0x80B1C370u /* (bss, by use) */
#define WW_BSS_C374         0x80B1C374u /* (bss, by use) */
#define WW_BSS_C378         0x80B1C378u /* (bss, by use) */
#define WW_BSS_C37C         0x80B1C37Cu /* (bss, by use) */
#define WW_BSS_C380         0x80B1C380u /* (bss, by use) */
#define WW_BSS_C384         0x80B1C384u /* (bss, by use) */
#define WW_BSS_C388         0x80B1C388u /* (bss, by use) */
#define WW_BSS_C394         0x80B1C394u /* (bss, by use) */
#define WW_BSS_C3A0         0x80B1C3A0u /* (bss, by use) */
#define WW_BSS_C3A4         0x80B1C3A4u /* (bss, by use) */
#define WW_BSS_C3A8         0x80B1C3A8u /* (bss, by use) */
#define WW_BSS_C3AC         0x80B1C3ACu /* (bss, by use) */
#define WW_BSS_C3B0         0x80B1C3B0u /* (bss, by use) */
#define WW_BSS_C3B4         0x80B1C3B4u /* (bss, by use) */
#define WW_BSS_C3B8         0x80B1C3B8u /* (bss, by use) */
#define WW_BSS_C3BC         0x80B1C3BCu /* (bss, by use) */
#define WW_BSS_C3C0         0x80B1C3C0u /* (bss, by use) */
#define WW_BSS_C3C4         0x80B1C3C4u /* (bss, by use) */
#define WW_BSS_C3C8         0x80B1C3C8u /* (bss, by use) */
#define WW_BSS_C3D4         0x80B1C3D4u /* (bss, by use) */
#define WW_BSS_C3E0         0x80B1C3E0u /* (bss, by use) */
#define WW_BSS_C3E4         0x80B1C3E4u /* (bss, by use) */
#define WW_BSS_C3E8         0x80B1C3E8u /* (bss, by use) */
#define WW_BSS_C3EC         0x80B1C3ECu /* (bss, by use) */
#define WW_BSS_C3F0         0x80B1C3F0u /* (bss, by use) */
#define WW_BSS_C3F4         0x80B1C3F4u /* (bss, by use) */
#define WW_BSS_C3F8         0x80B1C3F8u /* (bss, by use) */
#define WW_BSS_C3FC         0x80B1C3FCu /* (bss, by use) */
#define WW_BSS_C400         0x80B1C400u /* (bss, by use) */
#define WW_BSS_C404         0x80B1C404u /* (bss, by use) */
#define WW_DATA_5DC0        0x80AD5DC0u /* (data, by use) */
#define WW_DATA_9B28        0x80AF9B28u /* (data, by use) */
#define WW_DATA_E27C        0x80B0E27Cu /* "g3d/wanwan.brres" (data, by use) */
#define WW_DATA_E290        0x80B0E290u /* "wanwan" (data, by use) */
#define WW_DATA_E298        0x80B0E298u /* "wait" (data, by use) */
#define WW_DATA_E2A0        0x80B0E2A0u /* "Wm_en_landsmoke_s" (data, by use) */
#define WW_DATA_E2B4        0x80B0E2B4u /* "attack" (data, by use) */
#define WW_DATA_E570        0x80B0E570u /* (data, by use) */
#define WW_DATA_E5A0        0x80B0E5A0u /* (data, by use) */
#define WW_DATA_E5B8        0x80B0E5B8u /* (data, by use) */
#define WW_DATA_E740        0x80B0E740u /* (data, by use) */
#define WW_DATA_E744        0x80B0E744u /* (data, by use) */
#define WW_DATA_E748        0x80B0E748u /* (data, by use) */
#define WW_DATA_E74C        0x80B0E74Cu /* (data, by use) */
#define WW_DATA_E750        0x80B0E750u /* (data, by use) */
#define WW_DATA_E754        0x80B0E754u /* (data, by use) */
#define WW_DATA_E758        0x80B0E758u /* (data, by use) */
#define WW_DATA_E75C        0x80B0E75Cu /* (data, by use) */
#define WW_DATA_E760        0x80B0E760u /* (data, by use) */
#define WW_DATA_E764        0x80B0E764u /* (data, by use) */
#define WW_DATA_E768        0x80B0E768u /* (data, by use) */
#define WW_DATA_E76C        0x80B0E76Cu /* (data, by use) */
#define WW_DATA_E770        0x80B0E770u /* (data, by use) */
#define WW_DATA_E774        0x80B0E774u /* (data, by use) */
#define WW_DATA_E778        0x80B0E778u /* (data, by use) */
#define WW_DATA_E77C        0x80B0E77Cu /* (data, by use) */
#define WW_DATA_E780        0x80B0E780u /* (data, by use) */
#define WW_DATA_E784        0x80B0E784u /* (data, by use) */
#define WW_DATA_E888        0x80B0E888u /* (data, by use) */
#define WW_DATA_E8BC        0x80B0E8BCu /* (data, by use) */
#define WW_PROFILE          0x80B0E270u /* the profile EN_WANWAN (id 189, its build first) and the unit's data after it */
#define WW_PTMF             0x80B0E668u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define WW_RO_5238          0x80AD5238u /* u32 0 (rodata, by use) */
#define WW_RO_523C          0x80AD523Cu /* u32 0 (rodata, by use) */
#define WW_RO_5260          0x80AD5260u /* 0x0400FC00 (rodata, by use) */
#define WW_RO_5264          0x80AD5264u /* 2.01172f (rodata, by use) */
#define WW_RO_5268          0x80AD5268u /* 0x1800E800 (rodata, by use) */
#define WW_RO_5270          0x80AD5270u /* 0.6f (rodata, by use) */
#define WW_RO_5278          0x80AD5278u /* u32 0 (rodata, by use) */
#define WW_RO_5298          0x80AD5298u /* u32 0 (rodata, by use) */
#define WW_RO_52D8          0x80AD52D8u /* 0x91804105 (rodata, by use) */
#define WW_RO_52E8          0x80AD52E8u /* 0x91804105 (rodata, by use) */
#define WW_RO_52F8          0x80AD52F8u /* 0x91804105 (rodata, by use) */
#define WW_RO_5308          0x80AD5308u /* u32 120 (rodata, by use) */
#define WW_RO_530C          0x80AD530Cu /* 1.5f (rodata, by use) */
#define WW_RO_5310          0x80AD5310u /* 0.25f (rodata, by use) */
#define WW_RO_5314          0x80AD5314u /* 0.2f (rodata, by use) */
#define WW_RO_5320          0x80AD5320u /* 1f (rodata, by use) */
#define WW_RO_5324          0x80AD5324u /* 256f (rodata, by use) */
#define WW_RO_5328          0x80AD5328u /* (double) 2^52 + 2^31: the int-to-float constant (rodata, by use) */
#define WW_RO_5330          0x80AD5330u /* 12f (rodata, by use) */
#define WW_RO_5334          0x80AD5334u /* -16f (rodata, by use) */
#define WW_RO_5338          0x80AD5338u /* 0.05f (rodata, by use) */
#define WW_RO_533C          0x80AD533Cu /* 5500f (rodata, by use) */
#define WW_RO_5340          0x80AD5340u /* 1.2f (rodata, by use) */
#define WW_RO_5348          0x80AD5348u /* 1f (rodata, by use) */
#define WW_RO_5350          0x80AD5350u /* 0x0D002000 (rodata, by use) */
#define WW_RO_535C          0x80AD535Cu /* 14f (rodata, by use) */
#define WW_RO_5360          0x80AD5360u /* 0.00390625f (rodata, by use) */
#define WW_RO_5364          0x80AD5364u /* 8f (rodata, by use) */
#define WW_RO_5368          0x80AD5368u /* 16.5f (rodata, by use) */
#define WW_RO_536C          0x80AD536Cu /* 1.75f (rodata, by use) */
#define WW_RO_5370          0x80AD5370u /* 4f (rodata, by use) */
#define WW_RO_5374          0x80AD5374u /* 3f (rodata, by use) */
#define WW_RO_5378          0x80AD5378u /* 16f (rodata, by use) */
#define WW_RO_537C          0x80AD537Cu /* 36f (rodata, by use) */
#define WW_RO_5380          0x80AD5380u /* 1.5f (rodata, by use) */
#define WW_RO_5384          0x80AD5384u /* 0.1f (rodata, by use) */
#define WW_RO_5388          0x80AD5388u /* 0.4f (rodata, by use) */
#define WW_RO_538C          0x80AD538Cu /* -0.4f (rodata, by use) */
#define WW_RO_5390          0x80AD5390u /* 2f (rodata, by use) */
#define WW_RO_5394          0x80AD5394u /* 24f (rodata, by use) */
#define WW_RO_5398          0x80AD5398u /* 4f (rodata, by use) */
#define WW_RO_53A0          0x80AD53A0u /* -6f (rodata, by use) */
#define WW_RO_53A8          0x80AD53A8u /* u32 0 (rodata, by use) */
#define WW_RO_53AC          0x80AD53ACu /* 3f (rodata, by use) */
#define WW_RO_53B0          0x80AD53B0u /* -4f (rodata, by use) */
#define WW_RO_53B4          0x80AD53B4u /* -0.1875f (rodata, by use) */
#define WW_RO_53B8          0x80AD53B8u /* 0x80B1C358 (rodata, by use) */
#define WW_RO_53BC          0x80AD53BCu /* 0xFFFFFFFF (rodata, by use) */
#define WW_RO_53C0          0x80AD53C0u /* 0xFFFFFFFF (rodata, by use) */
#define WW_RO_53C4          0x80AD53C4u /* 0x00FF0000 (rodata, by use) */
#define WW_RO_53C8          0x80AD53C8u /* 4f (rodata, by use) */
#define WW_RO_53D0          0x80AD53D0u /* u32 0 (rodata, by use) */
#define WW_RO_53F0          0x80AD53F0u /* 1.5f (rodata, by use) */
#define WW_STR_ATTACK       0x80B0E7C8u /* "daEnWanWan_c::StateID_Attack" */
#define WW_STR_ATTACKEND    0x80B0E7E8u /* "daEnWanWan_c::StateID_AttackEnd" */
#define WW_STR_ATTACKREADY  0x80B0E7A4u /* "daEnWanWan_c::StateID_AttackReady" */
#define WW_STR_DIECRUSH     0x80B0E828u /* "daEnWanWan_c::StateID_DieCrush" */
#define WW_STR_DIEFALL      0x80B0E868u /* "daEnWanWan_c::StateID_DieFall" */
#define WW_STR_EATOUT       0x80B0E848u /* "daEnWanWan_c::StateID_EatOut" */
#define WW_STR_RELEASE      0x80B0E808u /* "daEnWanWan_c::StateID_Release" */
#define WW_STR_WALK         0x80B0E788u /* "daEnWanWan_c::StateID_Walk" */
#define WW_VTABLE0          0x80B0E2C0u /* daEnWanWan_c's vtable */
#define WW_VTABLE1          0x80B0E540u /* (a class of the unit, by its vtable)'s vtable */

/* ================================================================== daEnWakiIgaPuku_c (wig, linked 0x80ABBD50-0x80ABC87F) */

/* 0x80ABBD50: the profile's build (EN_WAKI_IGAPUKU): new daEnWakiIgaPuku_c, its constructor inlined */
static void wig_build(GM_CTX) {
    I2_FN(0x80ABBD50u);
    R(3) = 1344;
    BL(0x80ABBD68u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80ABBD78u, hle___ct__5dEn_cFv);
        R(3) = 0x80B10000u;
        R(0) = 0;
        R(3) = WIG_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(3));
        gm_set_u32(R(31) + 1316, R(0));
    }
    R(3) = R(31);
}

/* 0x80ABBDB0: create (vtable + 0x8) */
static void wig_create(GM_CTX) {
    I2_FN(0x80ABBDB0u);
    R(0) = 8;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 4);
    gm_set_u8(R(3) + 1322, R(4));
    gm_set_u16(R(3) + 1320, R(0));
    BL(0x80ABBDD8u, fn_800B30C0);
    STFS(R(31) + 1340, 1);
    R(3) = R(31);
    BL(0x80ABBDE4u, hle_fn_3_1190C0);
    R(0) = 0;
    gm_set_u8(R(31) + 292, R(0));
    R(4) = 0x80B20000u;
    R(3) = R(31);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(4) = WIG_BSS_BF98;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80ABBE08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80ABBE20: execute (vtable + 0x20) */
static void wig_execute(GM_CTX) {
    I2_FN(0x80ABBE20u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80ABBE48u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80ABBE50u, hle_fn_3_1192A0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = 0;
        BL(0x80ABBE64u, hle_Delete__13dStageActor_cFUc);
    } else {
        BL(0x80ABBE6Cu, fn_800B30C0);
        STFS(R(31) + 1340, 1);
    }
    R(3) = 1;
}

/* 0x80ABBE90: (by use) calls getRectByID */
static void wig_fBE90(GM_CTX) {
    I2_FN(0x80ABBE90u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    NV_R(31, R(3));
    R(4) = gm_u32(D_8042A1C8);
    R(3) = gm_u32(D_80429E98);
    R(0) = gm_u8(R(4) + 4622);
    R(0) = (uint32_t)((int32_t)R(0) * 944);
    R(3) = R(3) + R(0);
    R(0) = gm_u32(R(3) + 44);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    }
    R(4) = gm_u8(R(31) + 1322);
    R(5) = sp + 8;
    BL(0x80ABBEE0u, hle_getRectByID__9dCourse_cFUcP5mRect);
    LFS(1, sp + 12);
    LFS(0, sp + 8);
    STFS(R(31) + 1324, 0);
    STFS(R(31) + 1328, 1);
    LFS(3, sp + 12);
    LFS(2, sp + 20);
    LFS(1, sp + 8);
    LFS(0, sp + 16);
    FS(2, F(3) - F(2));
    FS(0, F(1) + F(0));
    STFS(R(31) + 1336, 2);
    STFS(R(31) + 1332, 0);
}

/* 0x80ABBF30: (by use) calls getCtrlPlayer; 1 call to the row's own */
static void wig_fBF30(GM_CTX) {
    I2_FN(0x80ABBF30u);
    NV_R(31, 1);
    NV_R(30, 0x80430000u);
    NV_R(29, 0);
    NV_R(28, R(3));
    for (;;) {
        R(3) = R(29);
        BL(0x80ABBF64u, hle_getCtrlPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(4) = R(3);
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(29) & 0xFFu;
            R(3) = gm_u8(D_80429CA8);
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
            R(0) = R(3) &R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(28);
                BL(0x80ABBF8Cu, hle_fn_3_119200);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = 1;
                    return;
                }
            }
        }
        NV_R(29, R(29) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = 0;
}

/* 0x80ABBFD0: (by use) calls getLoopPosX */
static void wig_fBFD0(GM_CTX) {
    I2_FN(0x80ABBFD0u);
    NV_R(31, R(3));
    LFS(1, R(4) + AC_POS_X);
    BL(0x80ABBFECu, hle_getLoopPosX__10dScStage_cFf);
    LFS(0, R(31) + 1324);
    cr_fcmp(ctx, 0, F(0), F(1));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 1332);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80ABC030: (by use) calls fn_800B30C0 */
static void wig_fC030(GM_CTX) {
    I2_FN(0x80ABC030u);
    NV_R(31, R(3));
    BL(0x80ABC048u, fn_800B30C0);
    LFS(0, R(31) + 1340);
    FS(1, F(1) - F(0));
}

/* 0x80ABC070: (by use) no calls */
static void wig_fC070(GM_CTX) {
    R(3) = 0;
}

/* 0x80ABC080: (by use) calls fn_800B30C0, create; 1 call to the row's own */
static void wig_fC080(GM_CTX) {
    I2_FN(0x80ABC080u);
    gptr sp = gm_frame_sp;
    NV_R(31, WIG_RO_5100);
    NV_R(29, R(3));
    BL(0x80ABC0A8u, hle_fn_3_119260);
    LFS(0, WIG_RO_5100);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    R(0) = rotl32(R(0), 3) & 0x1u;
    R(0) = cntlzw(R(0));
    NV_R(30, rotl32(R(0), 27) & 0xFFu);
    BL(0x80ABC0C8u, fn_800B30C0);
    R(3) = 0x80430000u;
    R(4) = 0x80430000u;
    R(3) = D_8042C1A0;
    R(0) = 0x43300000u;
    R(3) = gm_u8(R(3) + R(30));
    F(2) = frsp(F(1));
    STFS(sp + 8, 1);
    R(5) = sp + 8;
    R(4) = gm_u32(D_80429E00);
    R(3) = (uint32_t)(int8_t)R(3);
    R(6) = R(3) ^ 0x80000000u;
    LFS(1, R(4) + 64);
    R(3) = 192;
    LFS(0, WIG_RO_5108);
    R(4) = 16;
    gm_set_u32(sp + 28, R(6));
    R(6) = 0;
    FS(1, F(0) * F(1));
    LFS(0, WIG_RO_5104);
    gm_set_u32(sp + 24, R(0));
    R(7) = 0;
    { uint32_t ea_ = WIG_RO_5110; FU(4) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 24; FU(3) = ld64(base, ea_); }
    FS(1, F(0) + F(1));
    LFS(0, WIG_RO_510C);
    FS(3, F(3) - F(4));
    FS(1, F(3) * F(1));
    FS(1, F(2) + F(1));
    STFS(sp + 8, 1);
    LFS(1, R(29) + AC_POS_Y);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x80ABC14Cu, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(29) + 0);
        gm_set_u32(R(3) + 1468, R(0));
        R(0) = gm_u8(R(29) + 841);
        gm_set_u8(R(3) + 841, R(0));
        R(3) = gm_u32(R(3) + 0);
    } else {
        R(3) = 0;
    }
}

/* 0x80ABC190: initializeState_Wait (daEnWakiIgaPuku_c::StateID_Wait) */
static void wig_initializeState_Wait(GM_CTX) {
    I2_FN(0x80ABC190u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1316);
    BL(0x80ABC1ACu, hle_search__7fBase_cFUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u32(R(3) + 1516, R(0));
        R(0) = 0;
        gm_set_u32(R(31) + 1316, R(0));
    }
}

/* 0x80ABC1E0: finalizeState_Wait (daEnWakiIgaPuku_c::StateID_Wait) */
static void wig_finalizeState_Wait(GM_CTX) {
}

/* 0x80ABC1F0: executeState_Wait (daEnWakiIgaPuku_c::StateID_Wait) */
static void wig_executeState_Wait(GM_CTX) {
    I2_FN(0x80ABC1F0u);
    NV_R(31, R(3));
    BL(0x80ABC208u, hle_fn_3_119160);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 1316);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = WIG_BSS_BFD8;
            ctx->ctr = R(12);
            { ctx->lr = 0x80ABC238u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = WIG_BSS_C018;
            ctx->ctr = R(12);
            { ctx->lr = 0x80ABC258u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80ABC270: initializeState_Waki (daEnWakiIgaPuku_c::StateID_Waki) */
static void wig_initializeState_Waki(GM_CTX) {
}

/* 0x80ABC280: finalizeState_Waki (daEnWakiIgaPuku_c::StateID_Waki) */
static void wig_finalizeState_Waki(GM_CTX) {
}

/* 0x80ABC290: executeState_Waki (daEnWakiIgaPuku_c::StateID_Waki) */
static void wig_executeState_Waki(GM_CTX) {
    I2_FN(0x80ABC290u);
    int skip_80ABC2F8 = 0;
    NV_R(31, R(3));
    BL(0x80ABC2A8u, hle_fn_3_119160);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(D_80429D40);
        R(0) = gm_u32(R(3) + 36);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) skip_80ABC2F8 = 1;
    }
    if (!skip_80ABC2F8) {
        R(0) = gm_u32(R(31) + 4);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(5) = rotl32(R(0), 24) & 0xFFu;
        R(4) = WIG_BSS_BF98;
        R(0) = R(5) + 1;
        R(0) = (uint32_t)((int32_t)R(0) * 30);
        gm_set_u16(R(31) + 1320, R(0));
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80ABC2F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(3) = gm_u16(R(31) + 1320);
    R(0) = R(3) - 1;
    gm_set_u16(R(31) + 1320, R(0));
    R(0) = R(0) & 0xFFFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80ABC314u, hle_fn_3_1192B0);
        R(0) = gm_u32(R(31) + 4);
        R(4) = 0x80B20000u;
        gm_set_u32(R(31) + 1316, R(3));
        R(3) = R(31);
        R(5) = rotl32(R(0), 24) & 0xFFu;
        R(4) = WIG_BSS_C018;
        R(0) = R(5) + 1;
        R(0) = (uint32_t)((int32_t)R(0) * 30);
        gm_set_u16(R(31) + 1320, R(0));
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80ABC348u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80ABC360: initializeState_Watch (daEnWakiIgaPuku_c::StateID_Watch) */
static void wig_initializeState_Watch(GM_CTX) {
}

/* 0x80ABC370: finalizeState_Watch (daEnWakiIgaPuku_c::StateID_Watch) */
static void wig_finalizeState_Watch(GM_CTX) {
}

/* 0x80ABC380: executeState_Watch (daEnWakiIgaPuku_c::StateID_Watch) */
static void wig_executeState_Watch(GM_CTX) {
    I2_FN(0x80ABC380u);
    NV_R(31, R(3));
    BL(0x80ABC398u, hle_fn_3_119160);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(31) + 1316);
        BL(0x80ABC3A8u, hle_search__7fBase_cFUi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = WIG_BSS_BFD8;
            ctx->ctr = R(12);
            { ctx->lr = 0x80ABC3CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    } else {
        R(0) = gm_u32(R(31) + 4);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(5) = rotl32(R(0), 24) & 0xFFu;
        R(4) = WIG_BSS_BF98;
        R(0) = R(5) + 1;
        R(0) = (uint32_t)((int32_t)R(0) * 30);
        gm_set_u16(R(31) + 1320, R(0));
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80ABC400u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80ABC420: dtor (vtable + 0x48) */
static void wig_dtor(GM_CTX) {
    I2_FN(0x80ABC420u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80ABC44Cu, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80ABC45Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80ABC480: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, wakiigapuku_static_init_bc480: static initialiser of daEnWakiIgaPuku_c: its state objects Wait 0x80B1BF98, Waki 0x80B1BFD8, Watch 0x80B1C018 (vtable 0x80B0D754, functions from 0x80B0D680), each named (0x80B0D6F0..) and registered for destruction with 0x80ABC700) */
static void wig_staticInit(GM_CTX) {
    I2_FN(0x80ABC480u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B10000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, WIG_PROFILE);
    R(3) = WIG_PTMF;
    NV_R(27, gm_u32(WIG_PTMF));
    R(6) = WIG_PTMF + 12;
    R(5) = WIG_PTMF + 24;
    R(12) = gm_u32(WIG_PTMF + 4);
    NV_R(28, WIG_BSS_BF88);
    R(11) = gm_u32(WIG_PTMF + 8);
    R(4) = WIG_STR_WAIT;
    R(10) = gm_u32(WIG_PTMF + 12);
    R(3) = WIG_BSS_BF98;
    R(9) = gm_u32(WIG_PTMF + 16);
    R(8) = gm_u32(WIG_PTMF + 20);
    R(7) = gm_u32(WIG_PTMF + 24);
    R(6) = gm_u32(WIG_PTMF + 28);
    R(0) = gm_u32(WIG_PTMF + 32);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80ABC504u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B10000u);
    R(3) = WIG_BSS_BF98;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, WIG_DATA_D754);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x80AC0000u);
    R(11) = gm_u32(sp + 112);
    R(4) = D_80ABC700;
    R(10) = gm_u32(sp + 92);
    R(5) = WIG_BSS_BF88;
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(WIG_BSS_BF98, R(30));
    gm_set_u32(WIG_BSS_BFA4, R(27));
    gm_set_u32(WIG_BSS_BFA8, R(12));
    gm_set_u32(WIG_BSS_BFAC, R(11));
    gm_set_u32(WIG_BSS_BFB0, R(10));
    gm_set_u32(WIG_BSS_BFB4, R(9));
    gm_set_u32(WIG_BSS_BFB8, R(8));
    gm_set_u32(WIG_BSS_BFBC, R(7));
    gm_set_u32(WIG_BSS_BFC0, R(6));
    gm_set_u32(WIG_BSS_BFC4, R(0));
    BL(0x80ABC56Cu, __register_global_object_809A2E40);
    R(3) = WIG_PTMF + 36;
    R(6) = WIG_PTMF + 48;
    R(5) = WIG_PTMF + 60;
    NV_R(27, gm_u32(WIG_PTMF + 36));
    R(12) = gm_u32(WIG_PTMF + 40);
    R(4) = WIG_STR_WAKI;
    R(11) = gm_u32(WIG_PTMF + 44);
    R(3) = WIG_BSS_BFD8;
    R(10) = gm_u32(WIG_PTMF + 48);
    R(9) = gm_u32(WIG_PTMF + 52);
    R(8) = gm_u32(WIG_PTMF + 56);
    R(7) = gm_u32(WIG_PTMF + 60);
    R(6) = gm_u32(WIG_PTMF + 64);
    R(0) = gm_u32(WIG_PTMF + 68);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80ABC5CCu, hle___ct__12dStateBase_cFPCc);
    R(3) = WIG_BSS_BFD8;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80ABC700;
    R(11) = gm_u32(sp + 76);
    R(5) = WIG_BSS_BFC8;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(WIG_BSS_BFD8, R(30));
    gm_set_u32(WIG_BSS_BFE4, R(27));
    gm_set_u32(WIG_BSS_BFE8, R(12));
    gm_set_u32(WIG_BSS_BFEC, R(11));
    gm_set_u32(WIG_BSS_BFF0, R(10));
    gm_set_u32(WIG_BSS_BFF4, R(9));
    gm_set_u32(WIG_BSS_BFF8, R(8));
    gm_set_u32(WIG_BSS_BFFC, R(7));
    gm_set_u32(WIG_BSS_C000, R(6));
    gm_set_u32(WIG_BSS_C004, R(0));
    BL(0x80ABC628u, __register_global_object_809A2E40);
    R(3) = WIG_PTMF + 72;
    R(6) = WIG_PTMF + 84;
    R(5) = WIG_PTMF + 96;
    NV_R(27, gm_u32(WIG_PTMF + 72));
    R(12) = gm_u32(WIG_PTMF + 76);
    R(4) = WIG_STR_WATCH;
    R(11) = gm_u32(WIG_PTMF + 80);
    R(3) = WIG_BSS_C018;
    R(10) = gm_u32(WIG_PTMF + 84);
    R(9) = gm_u32(WIG_PTMF + 88);
    R(8) = gm_u32(WIG_PTMF + 92);
    R(7) = gm_u32(WIG_PTMF + 96);
    R(6) = gm_u32(WIG_PTMF + 100);
    R(0) = gm_u32(WIG_PTMF + 104);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80ABC688u, hle___ct__12dStateBase_cFPCc);
    R(3) = WIG_BSS_C018;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = D_80ABC700;
    R(10) = gm_u32(sp + 20);
    R(5) = WIG_BSS_C008;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(WIG_BSS_C018, R(30));
    gm_set_u32(WIG_BSS_C024, R(29));
    gm_set_u32(WIG_BSS_C028, R(12));
    gm_set_u32(WIG_BSS_C02C, R(11));
    gm_set_u32(WIG_BSS_C030, R(10));
    gm_set_u32(WIG_BSS_C034, R(9));
    gm_set_u32(WIG_BSS_C038, R(8));
    gm_set_u32(WIG_BSS_C03C, R(7));
    gm_set_u32(WIG_BSS_C040, R(6));
    gm_set_u32(WIG_BSS_C044, R(0));
    BL(0x80ABC6E4u, __register_global_object_809A2E40);
    R(11) = sp + 144;
}

/* ================================================================== daEnWakiJugem_c (wju, linked 0x80ABC880-0x80ABD01F) */

/* 0x80ABC880: the profile's build (EN_WAKI_JUGEM): new daEnWakiJugem_c, its constructor inlined - (gm_en_enemies.c, wakijugem_build_bc880: build function of daEnWakiJugem_c (profile 0x80B0D788): allocates 1328 bytes, dEn_c's constructor and the vtable 0x80B0D798; returns the object or 0) */
static void wju_build(GM_CTX) {
    I2_FN(0x80ABC880u);
    R(3) = 1328;
    BL(0x80ABC898u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80ABC8A8u, hle___ct__5dEn_cFv);
        R(3) = WJU_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(3));
    }
    R(3) = R(31);
}

/* 0x80ABC8D0: create (vtable + 0x8) - (gm_en_enemies.c, wakijugem_create_bc8d0: daEnWakiJugem_c create: +292 = 0, +1326 = settings bits 4-7, +1325 = bits 8-15, the state WakiMove 0x80B1C058, the visible box +800 / +804 from a constant; returns 1) */
static void wju_create(GM_CTX) {
    I2_FN(0x80ABC8D0u);
    R(4) = 0x80B20000u;
    R(0) = 0;
    R(4) = WJU_BSS_C058;
    NV_R(31, R(3));
    R(6) = gm_u32(R(3) + 4);
    gm_set_u8(R(3) + 292, R(0));
    R(5) = rotl32(R(6), 28) & 0xFu;
    R(0) = rotl32(R(6), 24) & 0xFFu;
    gm_set_u8(R(3) + 1326, R(5));
    gm_set_u8(R(3) + 1325, R(0));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80ABC918u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80AD0000u;
    R(3) = 1;
    LFS(0, WJU_RO_5118);
    STFS(R(31) + 800, 0);
    STFS(R(31) + 804, 0);
}

/* 0x80ABC940: execute (vtable + 0x20) - (gm_en_enemies.c, wakijugem_execute_bc940: daEnWakiJugem_c execute: runs the state manager +916, then fn_3_119CB0; returns 1) */
static void wju_execute(GM_CTX) {
    I2_FN(0x80ABC940u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80ABC968u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80ABC970u, hle_fn_3_119CB0);
    R(3) = 1;
}

/* 0x80ABC990: (gm_en_enemies.c, wakijugem_player_in_rect_bc990: daEnWakiJugem_c: 0 when the player r4 has flag 83; else the course rectangle number +1325 of the current area (dCd_c::m_instance, area byte +4622 of dScStage_c::m_instance, dCourse_c::getRectByID) and 1 when the player's position lies inside it) */
static void wju_playerInRect(GM_CTX) {
    I2_FN(0x80ABC990u);
    gptr sp = gm_frame_sp;
    int skip_80ABC9F4 = 0;
    int skip_80ABC9F8 = 0;
    NV_R(31, R(4));
    R(4) = 83;
    NV_R(30, R(3));
    R(3) = R(31);
    BL(0x80ABC9B8u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        R(4) = 0x80430000u;
        R(3) = gm_u32(D_8042A1C8);
        R(4) = gm_u32(D_80429E98);
        R(0) = gm_u8(R(3) + 4622);
        R(0) = (uint32_t)((int32_t)R(0) * 944);
        R(3) = R(4) + R(0);
        R(0) = gm_u32(R(3) + 44);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) skip_80ABC9F4 = 1;
        if (!skip_80ABC9F4) {
            skip_80ABC9F8 = 1;
        }
    }
    if (!skip_80ABC9F4 && !skip_80ABC9F8) {
        R(3) = 0;
        return;
    }
    if (!skip_80ABC9F8) {
        R(3) = 0;
    }
    R(4) = gm_u8(R(30) + 1325);
    R(5) = sp + 8;
    BL(0x80ABCA04u, hle_getRectByID__9dCourse_cFUcP5mRect);
    LFS(4, sp + 8);
    LFS(0, R(31) + AC_POS_X);
    LFS(3, sp + 16);
    LFS(2, sp + 12);
    cr_fcmp(ctx, 0, F(4), F(0));
    LFS(1, sp + 20);
    FS(3, F(4) + F(3));
    FS(1, F(2) - F(1));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        cr_fcmp(ctx, 0, F(0), F(3));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            LFS(0, R(31) + AC_POS_Y);
            cr_fcmp(ctx, 0, F(2), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                cr_fcmp(ctx, 0, F(0), F(1));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    R(3) = 1;
                    return;
                }
            }
        }
    }
    R(3) = 0;
}

/* 0x80ABCA80: (by use) calls getPlayer, Delete */
static void wju_fCA80(GM_CTX) {
    I2_FN(0x80ABCA80u);
    NV_R(31, 0);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(3) = R(30);
        BL(0x80ABCAACu, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u8(R(3) + 841);
            R(0) = gm_u8(R(29) + 841);
            cr_cmp_u(ctx, 0, R(3), R(0));
            if (!CR_BIT(ctx, 2)) {
                NV_R(31, R(31) + 1);
            }
        }
        NV_R(30, R(30) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = 0x80430000u;
    R(0) = gm_u32(D_80429CA0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), (int32_t)R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(29);
        R(4) = 1;
        BL(0x80ABCAF0u, hle_Delete__13dStageActor_cFUc);
    }
}

/* 0x80ABCB10: (gm_en_enemies.c, wakijugem_spawn_jugem_bcb10: daEnWakiJugem_c: creates an actor of profile 83 just right of the view (dBgParameter_c x +56 plus width +64 plus a constant) at this y, z from fn_80068BC0(dStageActorMgr_c::instance), settings +1326 or 0x110 with bit 24 of its own; the new actor's +1768 = this id; returns it) */
static void wju_spawnJugem(GM_CTX) {
    I2_FN(0x80ABCB10u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = gm_u32(D_80429D48);
    BL(0x80ABCB30u, hle_fn_80068BC0);
    LFS(2, R(31) + AC_POS_Y);
    R(3) = 0x80AD0000u;
    LFS(0, WJU_RO_5118);
    R(3) = 0x80430000u;
    R(8) = gm_u32(D_80429E00);
    R(4) = 0x80AD0000u;
    STFS(sp + 8, 0);
    R(5) = sp + 8;
    LFS(0, WJU_RO_511C);
    R(3) = 83;
    STFS(sp + 12, 2);
    R(6) = 0;
    R(7) = 0;
    STFS(sp + 16, 1);
    LFS(1, R(8) + 64);
    LFS(2, R(8) + 56);
    FS(1, F(2) + F(1));
    FS(0, F(0) + F(1));
    STFS(sp + 8, 0);
    R(0) = gm_u8(R(31) + 1326);
    R(8) = gm_u32(R(31) + 4);
    R(4) = R(0) | 0x110u;
    R(4) = (rotl32(R(8), 0) & 0x1000000u) | (R(4) & ~0x1000000u);
    BL(0x80ABCB90u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 0);
        gm_set_u32(R(3) + 1768, R(0));
    }
}

/* 0x80ABCBC0: (by use) 1 call to the row's own - (gm_en_enemies.c, wakijugem_spawn_tick_bcbc0: daEnWakiJugem_c: when +1280 is 0 and r4 is 0, counts the u16 +1320 down and at 0 spawns (fn_3_119D40), keeping its id at +1316 and rearming 128) */
static void wju_spawnTick(GM_CTX) {
    I2_FN(0x80ABCBC0u);
    NV_R(31, R(3));
    R(0) = gm_u16(R(3) + 1280);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 2)) {
            R(4) = gm_u16(R(3) + 1320);
            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(4) - 1;
                gm_set_u16(R(3) + 1320, R(0));
            } else {
                BL(0x80ABCC04u, hle_fn_3_119D40);
                R(3) = gm_u32(R(3) + 0);
                R(0) = 128;
                gm_set_u32(R(31) + 1316, R(3));
                gm_set_u16(R(31) + 1320, R(0));
            }
        }
    }
}

/* 0x80ABCC30: (gm_en_enemies.c, wakijugem_hand_over_bcc30: daEnWakiJugem_c: with an actor r4, +1320 = 0 and that actor's u16 +1080 = 1) */
static void wju_handOver(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (CR_BIT(ctx, 2)) return;
    R(0) = 0;
    gm_set_u16(R(3) + 1320, R(0));
    R(0) = 1;
    gm_set_u16(R(4) + 1080, R(0));
}

/* 0x80ABCC50: initializeState_WakiMove (daEnWakiJugem_c::StateID_WakiMove) - (gm_en_enemies.c, wakijugem_stop_bcc50: daEnWakiJugem_c: +1320 = 0, +1280 = 2, +1316 = 0) */
static void wju_initializeState_WakiMove(GM_CTX) {
    R(4) = 0;
    R(0) = 2;
    gm_set_u16(R(3) + 1320, R(4));
    gm_set_u16(R(3) + 1280, R(0));
    gm_set_u32(R(3) + 1316, R(4));
}

/* 0x80ABCC70: finalizeState_WakiMove (daEnWakiJugem_c::StateID_WakiMove) */
static void wju_finalizeState_WakiMove(GM_CTX) {
}

/* 0x80ABCC80: executeState_WakiMove (daEnWakiJugem_c::StateID_WakiMove) */
static void wju_executeState_WakiMove(GM_CTX) {
    I2_FN(0x80ABCC80u);
    NV_R(31, 0);
    NV_R(28, R(3));
    R(3) = gm_u32(R(3) + 1316);
    BL(0x80ABCCACu, hle_search__7fBase_cFUi);
    NV_R(30, R(3));
    NV_R(29, 0);
    for (;;) {
        R(3) = R(29);
        BL(0x80ABCCBCu, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(4) = R(3);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(28);
            BL(0x80ABCCD0u, hle_fn_3_119BC0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                NV_R(31, 1);
                break;
            }
        }
        NV_R(29, R(29) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(28);
        R(4) = R(30);
        BL(0x80ABCD00u, hle_fn_3_119DF0);
    } else {
        R(3) = R(28);
        R(4) = R(30);
        BL(0x80ABCD10u, hle_fn_3_119E60);
    }
}

/* 0x80ABCD30: dtor (vtable + 0x48) - (gm_en_enemies.c, wakijugem_dtor_bcd30: daEnWakiJugem_c destructor: dEn_c's destructor; freed when r4 > 0; returns this) */
static void wju_dtor(GM_CTX) {
    I2_FN(0x80ABCD30u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80ABCD5Cu, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80ABCD6Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80ABCD90: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, wakijugem_static_init_bcd90: static initialiser of daEnWakiJugem_c: its state object WakiMove 0x80B1C058 (vtable 0x80B0DA60, functions from 0x80B0DA18, name 0x80B0DA3C) registered for destruction with 0x80ABCEA0) */
static void wju_staticInit(GM_CTX) {
    I2_FN(0x80ABCD90u);
    gptr sp = gm_frame_sp;
    R(7) = WJU_PROFILE;
    R(3) = WJU_PTMF;
    R(6) = WJU_PTMF + 12;
    R(5) = WJU_PTMF + 24;
    R(4) = WJU_STR_WAKIMOVE;
    NV_R(29, 0x80B20000u);
    NV_R(30, gm_u32(WJU_PTMF));
    R(10) = gm_u32(WJU_PTMF + 12);
    R(12) = gm_u32(WJU_PTMF + 4);
    R(11) = gm_u32(WJU_PTMF + 8);
    R(3) = WJU_BSS_C058;
    R(9) = gm_u32(WJU_PTMF + 16);
    R(8) = gm_u32(WJU_PTMF + 20);
    R(7) = gm_u32(WJU_PTMF + 24);
    R(6) = gm_u32(WJU_PTMF + 28);
    R(0) = gm_u32(WJU_PTMF + 32);
    gm_set_u32(sp + 8, R(30));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80ABCE14u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B10000u);
    R(3) = WJU_BSS_C058;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, WJU_DATA_DA60);
    R(12) = gm_u32(sp + 36);
    R(4) = 0x80AC0000u;
    R(11) = gm_u32(sp + 40);
    R(5) = 0x80B20000u;
    R(10) = gm_u32(sp + 20);
    R(4) = D_80ABCEA0;
    R(9) = gm_u32(sp + 24);
    R(5) = WJU_BSS_C048;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(WJU_BSS_C058, R(30));
    gm_set_u32(WJU_BSS_C064, R(31));
    gm_set_u32(WJU_BSS_C068, R(12));
    gm_set_u32(WJU_BSS_C06C, R(11));
    gm_set_u32(WJU_BSS_C070, R(10));
    gm_set_u32(WJU_BSS_C074, R(9));
    gm_set_u32(WJU_BSS_C078, R(8));
    gm_set_u32(WJU_BSS_C07C, R(7));
    gm_set_u32(WJU_BSS_C080, R(6));
    gm_set_u32(WJU_BSS_C084, R(0));
    BL(0x80ABCE80u, __register_global_object_809A2E40);
}

/* ================================================================== daEnWalkPakkun_c (wpk, linked 0x80ABD020-0x80ABF3CF) */

/* 0x80ABD020: the profile's build (EN_WALK_PAKKUN): new daEnWalkPakkun_c, its constructor inlined */
static void wpk_build(GM_CTX) {
    I2_FN(0x80ABD020u);
    R(3) = 1528;
    BL(0x80ABD03Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80ABD04Cu, hle___ct__5dEn_cFv);
        R(4) = 0x80B10000u;
        R(3) = R(31) + 1316;
        R(4) = WPK_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80ABD060u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1344, R(0));
        R(3) = R(31) + 1348;
        BL(0x80ABD070u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, R(31) + 1412);
        R(3) = R(30);
        BL(0x80ABD07Cu, hle___ct__Q23m3d6fanm_cFv);
        R(4) = 0x80AD0000u;
        R(3) = 0x80B10000u;
        R(4) = WPK_DATA_5DC0;
        gm_set_u32(R(30) + 0, R(4));
        R(3) = WPK_DATA_DD88;
        gm_set_u32(R(31) + 1512, R(3));
        gm_set_u32(R(31) + 1516, R(31));
    }
    R(3) = R(31);
}

/* 0x80ABD0C0: (by use) calls __dl */
static void wpk_fD0C0(GM_CTX) {
    I2_FN(0x80ABD0C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 1)) {
            BL(0x80ABD0E8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80ABD100: create (vtable + 0x8) */
static void wpk_create(GM_CTX) {
    I2_FN(0x80ABD100u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, WPK_RO_5120);
    BL(0x80ABD124u, hle_fn_3_11A490);
    R(0) = gm_u32(R(31) + 4);
    LFS(0, WPK_RO_5178);
    R(3) = R(0) & 0xFu;
    CR0(ctx, R(3));
    STFS(R(31) + AC_SCALE_X, 0);
    STFS(R(31) + AC_SCALE_Y, 0);
    STFS(R(31) + AC_SCALE_Z, 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + 1;
        R(0) = 0x43300000u;
        gm_set_u32(sp + 12, R(3));
        { uint32_t ea_ = WPK_RO_5188; FU(2) = ld64(base, ea_); }
        gm_set_u32(sp + 8, R(0));
        LFS(0, WPK_RO_517C);
        { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
        FS(1, F(1) - F(2));
        FS(0, F(0) * F(1));
        STFS(R(31) + 1468, 0);
    } else {
        LFS(0, WPK_RO_517C);
        STFS(R(31) + 1468, 0);
    }
    R(0) = gm_u32(R(31) + 4);
    R(0) = rotl32(R(0), 20) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(31) + AC_POS_Z);
        LFS(0, WPK_RO_5180);
        FS(0, F(1) + F(0));
        STFS(R(31) + AC_POS_Z, 0);
    }
    R(5) = gm_u32(R(31) + 4);
    R(4) = WPK_RO_5168;
    R(0) = gm_u32(R(31) + 1276);
    R(3) = WPK_RO_516C;
    R(5) = rotl32(R(5), 24) & 0x1u;
    LFS(3, R(31) + AC_POS_X);
    R(8) = R(5) ^ 0x1u;
    LFS(2, R(31) + AC_POS_Y);
    R(5) = rotl32(R(8), 1) & 0xFFFFFFFEu;
    LFS(1, R(31) + AC_POS_Z);
    R(7) = (uint32_t)gm_s16(R(4) + R(5));
    R(0) = R(0) | 0x10000u;
    R(6) = (uint32_t)gm_s16(R(3) + R(5));
    R(4) = R(31);
    LFS(0, WPK_RO_5184);
    R(3) = R(31) + 328;
    gm_set_u8(R(31) + 840, R(8));
    R(5) = WPK_RO_5140;
    STFS(R(31) + 1476, 3);
    STFS(R(31) + 1480, 2);
    STFS(R(31) + 1484, 1);
    gm_set_u16(R(31) + AC_ANGLE_Y, R(7));
    gm_set_u16(R(31) + 1490, R(6));
    STFS(R(31) + 1472, 0);
    gm_set_u32(R(31) + 1276, R(0));
    BL(0x80ABD1F8u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(31) + 328;
    BL(0x80ABD200u, hle_ActivePhysics_AddToList);
    R(4) = R(31);
    R(3) = R(31) + 492;
    R(5) = WPK_RO_5120;
    R(7) = WPK_RO_5130;
    R(6) = 0;
    BL(0x80ABD218u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 1512;
    BL(0x80ABD224u, hle_fn_8016A000);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(4) = 0x80B20000u;
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = WPK_BSS_C118;
    ctx->ctr = R(12);
    { ctx->lr = 0x80ABD240u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80ABD260: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. */
static void wpk_fD260(GM_CTX) {
    I2_FN(0x80ABD260u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, WPK_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80ABD2A0u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = WPK_DATA_DAA4;
    R(3) = gm_u32(D_8042A038);
    R(4) = WPK_DATA_DABC;
    R(3) = R(3) + 4;
    BL(0x80ABD2B8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = WPK_DATA_DABC;
    BL(0x80ABD2C8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 288;
    R(7) = 1;
    R(8) = 0;
    BL(0x80ABD2ECu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x80ABD2F4u, hle_sub_80064BD0);
    R(3) = R(29) + 1344;
    R(4) = WPK_DATA_DAC8;
    BL(0x80ABD300u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80ABD320u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1316;
    BL(0x80ABD328u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80ABD350: execute (vtable + 0x20) */
static void wpk_execute(GM_CTX) {
    I2_FN(0x80ABD350u);
    NV_R(31, WPK_RO_5120);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80ABD384u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, WPK_RO_5190);
    R(3) = R(30);
    LFS(0, R(30) + 1472);
    LFS(2, WPK_RO_5194);
    FS(3, F(1) * F(0));
    LFS(0, WPK_RO_5184);
    LFS(1, WPK_RO_5198);
    STFS(R(30) + 208, 2);
    FS(0, F(0) + F(3));
    STFS(R(30) + 212, 3);
    STFS(R(30) + 216, 2);
    STFS(R(30) + 800, 2);
    STFS(R(30) + 804, 3);
    STFS(R(30) + 792, 1);
    STFS(R(30) + 796, 0);
    BL(0x80ABD3C4u, hle_fn_3_11A740);
    R(3) = R(30);
    R(4) = 0;
    BL(0x80ABD3D0u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
}

/* 0x80ABD3F0: draw (vtable + 0x2C) */
static void wpk_draw(GM_CTX) {
    I2_FN(0x80ABD3F0u);
    { uint32_t ea_ = R(3) + 1348; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80ABD40Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80ABD420: deleteReady (vtable + 0x38) */
static void wpk_deleteReady(GM_CTX) {
}

/* 0x80ABD430: doDelete (vtable + 0x14) */
static void wpk_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80ABD440: (by use) calls isFoot */
static void wpk_fD440(GM_CTX) {
    I2_FN(0x80ABD440u);
    int skip_80ABD4A8 = 0;
    NV_R(31, R(3));
    R(5) = gm_u8(R(3) + 840);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(3) + 1476);
        LFS(0, R(3) + 1468);
        LFS(2, R(3) + AC_POS_X);
        FS(0, F(1) + F(0));
        cr_fcmp(ctx, 0, F(2), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) skip_80ABD4A8 = 1;
        if (!skip_80ABD4A8) {
            R(3) = 1;
            return;
        }
    }
    if (!skip_80ABD4A8) {
        LFS(1, R(3) + 1476);
        LFS(0, R(3) + 1468);
        LFS(2, R(3) + AC_POS_X);
        FS(0, F(1) - F(0));
        cr_fcmp(ctx, 0, F(2), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            R(3) = 1;
            return;
        }
    }
    R(0) = 21;
    R(4) = gm_u32(R(3) + 628);
    { uint32_t s_ = R(5) & 63; R(0) = s_ > 31 ? 0 : R(0) << s_; }
    R(0) = R(4) &R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 1;
        return;
    }
    R(3) = R(3) + 492;
    BL(0x80ABD4CCu, isFoot__5dBc_cFv_80070CB0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        LFS(2, R(31) + 184);
        R(3) = 1;
        LFS(1, R(31) + 188);
        LFS(0, R(31) + 192);
        STFS(R(31) + AC_POS_X, 2);
        STFS(R(31) + AC_POS_Y, 1);
        STFS(R(31) + AC_POS_Z, 0);
        return;
    }
    R(3) = 0;
}

/* 0x80ABD510: (by use) no calls */
static void wpk_fD510(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, R(3) + 1472);
    R(4) = WPK_RO_5120;
    LFS(2, WPK_RO_5190);
    LFS(1, WPK_RO_5194);
    FS(2, F(2) * F(0));
    LFS(0, WPK_RO_519C);
    STFS(R(3) + 356, 1);
    STFS(R(3) + 360, 2);
    STFS(R(3) + 364, 0);
    STFS(R(3) + 368, 2);
}

/* 0x80ABD540: (by use) calls fn_80064AF0, PSMTXTrans, applyRotationY, PSMTXConcat, applyRotationX, applyRotationZ ..; 1 call to the row's own */
static void wpk_fD540(GM_CTX) {
    I2_FN(0x80ABD540u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, WPK_RO_5120);
    NV_R(30, R(3));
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
    BL(0x80ABD5A0u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(30) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80ABD5B4u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 22);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80ABD5C8u, hle_applyRotationY__4mMtxFPs);
    LFS(1, WPK_RO_5194);
    R(3) = sp + 88;
    LFS(2, WPK_RO_517C);
    FU(3) = FU(1);
    BL(0x80ABD5DCu, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 88;
    R(5) = R(3);
    BL(0x80ABD5ECu, PSMTXConcat_801C0540);
    R(0) = gm_u16(sp + 20);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80ABD600u, hle_applyRotationX__4mMtxFPs);
    LFS(1, WPK_RO_5194);
    R(3) = sp + 40;
    LFS(2, WPK_RO_51A0);
    FU(3) = FU(1);
    BL(0x80ABD614u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x80ABD624u, PSMTXConcat_801C0540);
    R(0) = gm_u16(sp + 24);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80ABD638u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 124;
    BL(0x80ABD644u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 220;
    BL(0x80ABD650u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1348;
    R(4) = 0;
    BL(0x80ABD65Cu, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(30);
    BL(0x80ABD664u, hle_fn_3_11A8B0);
}

/* 0x80ABD680: (by use) calls fn_80168400, GetResNode__Q34nw4r3g3d6ResMdlCFPCc, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130 */
static void wpk_fD680(GM_CTX) {
    I2_FN(0x80ABD680u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1348;
    BL(0x80ABD69Cu, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    R(4) = 0x80B10000u;
    R(3) = sp + 8;
    R(4) = WPK_DATA_DAD0;
    BL(0x80ABD6B0u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    R(4) = R(3);
    CR0(ctx, R(4));
    R(3) = R(31) + 1348;
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(4) + 12);
    } else {
        R(4) = 0;
    }
    R(5) = sp + 24;
    BL(0x80ABD6D0u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 24;
    R(4) = sp + 12;
    BL(0x80ABD6DCu, hle_fn_8016F130);
    LFS(1, sp + 16);
    LFS(0, R(31) + AC_POS_Y);
    FS(0, F(1) - F(0));
    STFS(R(31) + 1472, 0);
}

/* 0x80ABD700: hitCallback_YoshiHipAttk (vtable + 0x11C) */
static void wpk_hitCallback_YoshiHipAttk(GM_CTX) {
    I2_FN(0x80ABD700u);
    gptr sp = gm_frame_sp;
    int skip_80ABD7A8 = 0;
    int skip_80ABD7AC = 0;
    NV_R(30, WPK_RO_5120);
    NV_R(28, R(3));
    NV_R(29, gm_u32(R(5) + 4));
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80ABD740u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(0) = (uint32_t)(int8_t)R(0);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(3) = R(28) + R(0);
    R(0) = gm_u16(R(3) + 1284);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        NV_R(31, 16);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80ABD77Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(0) = (uint32_t)(int8_t)R(0);
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(3) = R(28) + R(0);
        gm_set_u16(R(3) + 1284, R(31));
        LFS(1, R(29) + AC_POS_X);
        LFS(0, R(28) + AC_POS_X);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) skip_80ABD7A8 = 1;
        if (!skip_80ABD7A8) {
            LFS(2, WPK_RO_51A4);
            skip_80ABD7AC = 1;
        }
    }
    if (!skip_80ABD7A8 && !skip_80ABD7AC) {
        R(3) = 1;
        return;
    }
    if (!skip_80ABD7AC) {
        LFS(2, WPK_RO_51A8);
    }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(4) = 1;
    LFS(1, WPK_RO_51AC);
    R(12) = gm_u32(R(12) + 1020);
    R(5) = 0;
    R(6) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80ABD7D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(30, gm_u32(D_80429D5C));
    R(4) = R(28) + 172;
    BL(0x80ABD7E4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = sp + 8;
    R(4) = 353;
    R(6) = 0;
    BL(0x80ABD7F8u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(3) = 1;
}

/* 0x80ABD820: hitCallback_PenguinSlide (vtable + 0x124) */
static void wpk_hitCallback_PenguinSlide(GM_CTX) {
    I2_FN(0x80ABD820u);
    gptr sp = gm_frame_sp;
    NV_R(25, gm_u32(R(5) + 4));
    NV_R(29, R(3));
    LFS(1, R(3) + AC_POS_X);
    NV_R(26, R(4));
    LFS(0, R(3) + 208);
    LFS(3, R(25) + AC_POS_X);
    LFS(2, R(25) + 208);
    FS(1, F(1) + F(0));
    FS(2, F(3) + F(2));
    BL(0x80ABD85Cu, hle_fn_80064A30);
    R(12) = gm_u32(R(25) + FB_VTABLE);
    NV_R(30, R(3) & 0xFFu);
    R(3) = R(25);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80ABD874u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u8(R(3) + 0));
    R(5) = 0x80AD0000u;
    LFS(1, R(26) + 148);
    R(3) = R(29);
    LFS(2, R(26) + 144);
    R(4) = sp + 16;
    LFS(0, WPK_RO_51D0);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    BL(0x80ABD8A8u, hle_fn_800954D0);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(4) = R(25);
    R(12) = gm_u32(R(12) + 352);
    ctx->ctr = R(12);
    { ctx->lr = 0x80ABD8C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(8) = 0x80AD0000u;
    { uint32_t ea_ = WPK_RO_51B0; R(26) = gm_u32(ea_); R(8) = ea_; }
    R(7) = 0x80430000u;
    R(6) = 0x80430000u;
    NV_R(27, gm_u32(R(8) + 4));
    R(5) = 0x80430000u;
    NV_R(28, gm_u32(R(8) + 8));
    R(4) = 0x80430000u;
    R(12) = gm_u32(R(8) + 12);
    R(0) = rotl32(R(30), 2) & 0x3FCu;
    R(7) = D_8042C1B0;
    R(11) = gm_u32(R(8) + 16);
    R(10) = gm_u32(R(8) + 20);
    R(3) = R(25);
    R(9) = gm_u32(R(8) + 24);
    R(8) = gm_u32(R(8) + 28);
    gm_set_u32(sp + 32, R(26));
    LFS(3, R(7) + R(0));
    gm_set_u32(sp + 36, R(27));
    LFS(2, D_8042C2D4);
    gm_set_u32(sp + 40, R(28));
    LFS(1, D_8042C2D8);
    gm_set_u32(sp + 44, R(12));
    LFS(0, D_8042C2D0);
    gm_set_u32(sp + 48, R(11));
    gm_set_u32(sp + 52, R(10));
    gm_set_u32(sp + 56, R(9));
    gm_set_u32(sp + 60, R(8));
    STFS(sp + 32, 3);
    STFS(sp + 36, 2);
    STFS(sp + 40, 1);
    STFS(sp + 44, 0);
    BL(0x80ABD944u, calcPlComboCnt__10dEnCombo_cFP8dActor_c_8009F690);
    LFS(2, sp + 36);
    R(5) = 1;
    LFS(3, sp + 32);
    LFS(1, sp + 40);
    LFS(0, sp + 44);
    R(4) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 56);
    gm_set_u32(R(29) + 1064, R(3));
    gm_set_u32(sp + 52, R(3));
    R(3) = 1;
    gm_set_u8(R(29) + 1074, R(5));
    STFS(R(29) + 1044, 3);
    STFS(R(29) + 1048, 2);
    STFS(R(29) + 1052, 1);
    STFS(R(29) + 1056, 0);
    gm_set_u32(R(29) + 1060, R(4));
    gm_set_u32(R(29) + 1068, R(0));
    gm_set_u8(R(29) + 1072, R(30));
    gm_set_u8(R(29) + 1073, R(31));
    gm_set_u8(sp + 60, R(30));
    gm_set_u8(sp + 61, R(31));
    R(11) = sp + 96;
}

/* 0x80ABD9B0: Normal_VsYoshiHitCheck (vtable + 0xFC) */
static void wpk_Normal_VsYoshiHitCheck(GM_CTX) {
    I2_FN(0x80ABD9B0u);
    R(6) = 1;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x80ABD9DCu, hle_usedForDeterminingStatePress_or_playerCollision);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(29);
        R(4) = R(30);
        R(5) = R(31);
        BL(0x80ABD9F4u, yoshiCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics_80095C80);
    }
}

/* 0x80ABDA10: hitCallback_Ice (vtable + 0x134) */
static void wpk_hitCallback_Ice(GM_CTX) {
    I2_FN(0x80ABDA10u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80AD0000u);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(31, WPK_RO_5120);
    BL(0x80ABDA3Cu, hle_fn_3_11AD50);
    R(0) = gm_u32(R(27) + 4);
    R(4) = gm_u32(R(27) + 1276);
    R(0) = rotl32(R(0), 16) & 0x1u;
    CR0(ctx, R(0));
    gm_set_u32(R(27) + 1508, R(3));
    R(0) = R(4) | 0x10000u;
    gm_set_u32(R(27) + 1276, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, WPK_RO_5194);
        R(4) = sp + 8;
        STFS(sp + 8, 0);
        LFS(2, WPK_RO_51D4);
        LFS(0, R(27) + AC_POS_Y);
        LFS(1, R(27) + AC_POS_X);
        FS(2, F(2) + F(0));
        R(3) = gm_u8(R(27) + 911);
        BL(0x80ABDA7Cu, checkWater__5dBc_cFffUcPf_80075270);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(1, WPK_RO_51D4);
            NV_R(30, 0);
            LFS(0, R(27) + AC_POS_Y);
            LFS(2, sp + 8);
            FS(0, F(1) + F(0));
            cr_fcmp(ctx, 0, F(2), F(0));
            if (CR_BIT(ctx, 1)) {
                R(4) = R(27);
                R(3) = sp + 12;
                BL(0x80ABDAACu, hle_Actor_GetVec3WithValuesAdded);
                LFS(1, WPK_RO_51D8);
                LFS(0, sp + 16);
                LFS(2, sp + 8);
                FS(0, F(1) + F(0));
                cr_fcmp(ctx, 0, F(2), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    NV_R(30, 1);
                }
            }
            cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
            if (!CR_BIT(ctx, 2)) {
                LFS(1, sp + 8);
                LFS(0, R(27) + 212);
                R(0) = gm_u32(R(27) + 1276);
                FS(0, F(1) - F(0));
                R(0) = R(0) & 0xFFFEFFFFu;
                gm_set_u32(R(27) + 1276, R(0));
                STFS(R(27) + AC_POS_Y, 0);
            }
        }
    }
    R(3) = R(27);
    R(4) = R(28);
    R(5) = R(29);
    BL(0x80ABDB00u, hle_collisionCat2_IceBall_15_YoshiIce__5dEn_cFP13ActivePhysicsP13ActivePhysics);
    R(11) = sp + 48;
}

/* 0x80ABDB20: (by use) calls getCurrentFrame__Q23m3d6banm_cFv; 6 virtual / pointer calls */
static void wpk_fDB20(GM_CTX) {
    I2_FN(0x80ABDB20u);
    NV_R(31, WPK_BSS_C088);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80ABDB54u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = WPK_BSS_C158;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80ABDB68u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 1;
    } else {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80ABDB94u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = WPK_BSS_C118;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80ABDBA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30) + 1412;
            BL(0x80ABDBC0u, hle_getCurrentFrame__Q23m3d6banm_cFv);
            R(3) = 0x80AD0000u;
            LFS(0, WPK_RO_51DC);
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(3) = 1;
                return;
            }
        }
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80ABDBF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = WPK_BSS_C198;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80ABDC04u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30) + 1412;
            BL(0x80ABDC1Cu, hle_getCurrentFrame__Q23m3d6banm_cFv);
            R(3) = 0x80AD0000u;
            LFS(0, WPK_RO_51E0);
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(3) = 1;
                return;
            }
        }
        R(3) = 0;
    }
}

/* 0x80ABDC60: CreateIceActors (vtable + 0x22C) (the slot's base: CreateIceActors) */
static void wpk_CreateIceActors(GM_CTX) {
    I2_FN(0x80ABDC60u);
    gptr sp = gm_frame_sp;
    R(7) = WPK_RO_5120;
    LFS(0, WPK_RO_5178);
    LFS(1, R(3) + AC_POS_Y);
    R(0) = gm_u32(R(3) + 1508);
    FS(0, F(1) - F(0));
    LFS(3, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_X);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(sp + 20, 2);
    STFS(sp + 24, 0);
    STFS(sp + 28, 3);
    if (!CR_BIT(ctx, 2)) {
        LFS(2, WPK_RO_51E4);
        LFS(1, WPK_RO_51E8);
        LFS(0, WPK_RO_51EC);
        STFS(sp + 8, 2);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
    } else {
        LFS(2, WPK_RO_51F0);
        LFS(1, WPK_RO_51F4);
        LFS(0, WPK_RO_51EC);
        STFS(sp + 8, 2);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
    }
    R(6) = 0;
    gm_set_u32(sp + 36, R(6));
    LFS(3, sp + 20);
    R(4) = 0x20000u;
    R(0) = R(4) + 1;
    gm_set_u32(sp + 40, R(6));
    LFS(2, sp + 24);
    R(4) = sp + 32;
    gm_set_u32(sp + 44, R(6));
    R(5) = 1;
    LFS(1, sp + 28);
    R(3) = R(3) + 1156;
    gm_set_u32(sp + 48, R(6));
    LFS(6, sp + 8);
    gm_set_u32(sp + 52, R(6));
    LFS(5, sp + 12);
    gm_set_u32(sp + 56, R(6));
    LFS(4, sp + 16);
    gm_set_u32(sp + 60, R(6));
    LFS(0, WPK_RO_5194);
    gm_set_u32(sp + 64, R(6));
    gm_set_u32(sp + 68, R(6));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(6));
    gm_set_u32(sp + 80, R(6));
    gm_set_u32(sp + 84, R(6));
    gm_set_u32(sp + 88, R(6));
    gm_set_u32(sp + 32, R(0));
    STFS(sp + 36, 3);
    STFS(sp + 40, 2);
    STFS(sp + 44, 1);
    STFS(sp + 48, 6);
    STFS(sp + 52, 5);
    STFS(sp + 56, 4);
    STFS(sp + 60, 0);
    STFS(sp + 64, 0);
    STFS(sp + 68, 0);
    STFS(sp + 72, 0);
    STFS(sp + 76, 0);
    STFS(sp + 80, 0);
    STFS(sp + 84, 0);
    STFS(sp + 88, 0);
    BL(0x80ABDD84u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    R(4) = 0x809B0000u;
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x80ABDDA0u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x80ABDDC0: (by use) calls SmoothRotation */
static void wpk_fDDC0(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(4) = WPK_RO_5168;
    R(5) = 2048;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(3) = R(3) + 258;
    R(4) = (uint32_t)gm_s16(R(4) + R(0));
    hle_SmoothRotation__FPsss(ctx, base); return;
}

/* 0x80ABDDE0: vf258 (vtable + 0x258) (the slot's base: vf258) */
static void wpk_vf258(GM_CTX) {
    R(5) = 0x80AD0000u;
    LFS(1, WPK_RO_51F8);
    hle_bouncePlayer__5dEn_cFPvf(ctx, base); return;
}

/* 0x80ABDDF0: initializeState_Walk (daEnWalkPakkun_c::StateID_Walk) */
static void wpk_initializeState_Walk(GM_CTX) {
    I2_FN(0x80ABDDF0u);
    gptr sp = gm_frame_sp;
    NV_R(31, WPK_RO_5120);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80ABDE24u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = WPK_BSS_C0D8;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80ABDE3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80B10000u;
        R(3) = R(30) + 1344;
        R(4) = WPK_DATA_DAC8;
        BL(0x80ABDE54u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(30) + 1412;
        R(4) = R(30) + 1348;
        R(5) = sp + 8;
        R(6) = 0;
        BL(0x80ABDE6Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, WPK_RO_5194);
        R(3) = R(30) + 1348;
        R(4) = R(30) + 1412;
        BL(0x80ABDE7Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, WPK_RO_5178);
        R(3) = R(30) + 1412;
        BL(0x80ABDE88u, hle_setUpdateRate__Q23m3d6banm_cFf);
        R(3) = 2;
        BL(0x80ABDE90u, rndInt__8dGameComFUl_800B2EE0);
        R(3) = rotl32(R(3), 7) & 0xFFFFFF80u;
        R(0) = R(3) + 120;
        gm_set_u32(R(30) + 1500, R(0));
    }
    R(0) = gm_u8(R(30) + 840);
    R(3) = WPK_RO_5200;
    LFS(0, WPK_RO_5194);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    STFS(R(30) + AC_SPEED_Y, 0);
    LFS(1, R(3) + R(0));
    STFS(R(30) + AC_SPEED_X, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    STFS(R(30) + AC_SPEED_Z, 0);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u32(R(30) + 1504, R(0));
    } else {
        R(0) = 1;
        gm_set_u32(R(30) + 1504, R(0));
    }
    R(0) = 1;
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80ABDF00: finalizeState_Walk (daEnWalkPakkun_c::StateID_Walk) */
static void wpk_finalizeState_Walk(GM_CTX) {
}

/* 0x80ABDF10: executeState_Walk (daEnWalkPakkun_c::StateID_Walk) */
static void wpk_executeState_Walk(GM_CTX) {
    I2_FN(0x80ABDF10u);
    int skip_80ABE008 = 0;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80ABDF38u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80ABDF40u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80ABDF48u, hle_doSpriteMovement);
    R(3) = 0x80AD0000u;
    LFS(1, R(31) + AC_SPEED_X);
    LFS(0, WPK_RO_5194);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u32(R(31) + 1504, R(0));
    } else {
        R(0) = 1;
        gm_set_u32(R(31) + 1504, R(0));
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80ABDF80u, checkWallEnm__5dBc_cFPf_80072CB0);
    R(3) = R(31) + 492;
    BL(0x80ABDF88u, checkFootEnm__5dBc_cFv_80072BC0);
    R(3) = R(31) + 492;
    BL(0x80ABDF90u, isFoot__5dBc_cFv_80070CB0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(0, WPK_RO_5194);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = R(31);
    BL(0x80ABDFACu, hle_fn_3_11A670);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = WPK_BSS_C0D8;
        ctx->ctr = R(12);
        { ctx->lr = 0x80ABDFD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(0) = gm_u32(R(31) + 864);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
            if (CR_BIT(ctx, 2)) skip_80ABE008 = 1;
            if (!skip_80ABE008) {
                return;
            }
        }
        if (!skip_80ABE008) {
            R(3) = gm_u32(R(31) + 1500);
            { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            gm_set_u32(R(31) + 1500, R(0));
            if (CR_BIT(ctx, 1)) {
                return;
            }
            R(0) = 2;
            gm_set_u32(R(31) + 864, R(0));
            return;
        }
        LFS(0, R(31) + AC_POS_X);
        LFS(1, R(31) + 1476);
        cr_fcmp(ctx, 0, F(0), F(1));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            LFS(0, R(31) + 184);
            cr_fcmp(ctx, 0, F(0), F(1));
            if (CR_BIT(ctx, 0)) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(4) = 0x80B20000u;
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = WPK_BSS_C118;
                ctx->ctr = R(12);
                { ctx->lr = 0x80ABE044u; ppc_call_indirect(ctx, base, ctx->ctr); }
                return;
            }
        }
        LFS(0, R(31) + AC_POS_X);
        LFS(1, R(31) + 1476);
        cr_fcmp(ctx, 0, F(0), F(1));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            LFS(0, R(31) + 184);
            cr_fcmp(ctx, 0, F(0), F(1));
            if (CR_BIT(ctx, 1)) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(4) = 0x80B20000u;
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = WPK_BSS_C118;
                ctx->ctr = R(12);
                { ctx->lr = 0x80ABE084u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x80ABE0A0: initializeState_Turn (daEnWalkPakkun_c::StateID_Turn) */
static void wpk_initializeState_Turn(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(4) = 0x80AD0000u;
    LFS(0, WPK_RO_5194);
    R(0) = R(0) ^ 0x1u;
    STFS(R(3) + AC_SPEED_X, 0);
    gm_set_u8(R(3) + 840, R(0));
}

/* 0x80ABE0C0: finalizeState_Turn (daEnWalkPakkun_c::StateID_Turn) */
static void wpk_finalizeState_Turn(GM_CTX) {
}

/* 0x80ABE0D0: executeState_Turn (daEnWalkPakkun_c::StateID_Turn) */
static void wpk_executeState_Turn(GM_CTX) {
    I2_FN(0x80ABE0D0u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80ABE0FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80ABE104u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80ABE10Cu, hle_doSpriteMovement);
    R(3) = R(30) + 492;
    R(4) = 0;
    BL(0x80ABE118u, checkWallEnm__5dBc_cFPf_80072CB0);
    R(3) = R(30) + 492;
    BL(0x80ABE120u, checkFootEnm__5dBc_cFv_80072BC0);
    R(3) = R(30) + 492;
    BL(0x80ABE128u, isFoot__5dBc_cFv_80070CB0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(0, WPK_RO_5194);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(3) = R(30);
    BL(0x80ABE144u, hle_fn_3_11AFF0);
    R(4) = 0x80430000u;
    R(6) = gm_u8(R(30) + 840);
    R(4) = D_8042C1A0;
    R(5) = 0x80AD0000u;
    R(0) = gm_u8(R(4) + R(6));
    NV_R(31, R(3));
    R(3) = rotl32(R(6), 1) & 0xFFFFFFFEu;
    R(5) = WPK_RO_5168;
    R(0) = (uint32_t)(int8_t)R(0);
    R(4) = (uint32_t)gm_s16(R(5) + R(3));
    R(0) = (uint32_t)((int32_t)R(0) * 13653);
    R(3) = R(30) + 1490;
    R(5) = 1536;
    R(0) = R(0) - R(4);
    R(4) = (uint32_t)(int16_t)R(0);
    BL(0x80ABE184u, hle_SmoothRotation__FPsss);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = WPK_BSS_C098;
            ctx->ctr = R(12);
            { ctx->lr = 0x80ABE1B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80ABE1D0: initializeState_AttackSt (daEnWalkPakkun_c::StateID_AttackSt) */
static void wpk_initializeState_AttackSt(GM_CTX) {
    I2_FN(0x80ABE1D0u);
    gptr sp = gm_frame_sp;
    R(4) = WPK_DATA_DAD8;
    NV_R(31, WPK_RO_5120);
    NV_R(29, R(3));
    R(3) = R(3) + 1344;
    BL(0x80ABE204u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1412;
    R(4) = R(29) + 1348;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80ABE21Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, WPK_RO_5194);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1412;
    BL(0x80ABE22Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, WPK_RO_5178);
    R(3) = R(29) + 1412;
    BL(0x80ABE238u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(0, R(29) + 1452);
    R(3) = WPK_RO_5168;
    R(0) = gm_u8(R(29) + 840);
    FU(0) = fctiw_bits(F(0), 1);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(3) = (uint32_t)gm_s16(R(3) + R(0));
    NV_R(30, gm_u32(sp + 20));
    BL(0x80ABE25Cu, abs_802DE514);
    R(0) = divw((int32_t)R(3), (int32_t)R(30));
    LFS(0, WPK_RO_5194);
    STFS(R(29) + AC_SPEED_X, 0);
    STFS(R(29) + AC_SPEED_Y, 0);
    STFS(R(29) + AC_SPEED_Z, 0);
    gm_set_u16(R(29) + 1488, R(0));
}

/* 0x80ABE290: finalizeState_AttackSt (daEnWalkPakkun_c::StateID_AttackSt) */
static void wpk_finalizeState_AttackSt(GM_CTX) {
}

/* 0x80ABE2A0: executeState_AttackSt (daEnWalkPakkun_c::StateID_AttackSt) */
static void wpk_executeState_AttackSt(GM_CTX) {
    I2_FN(0x80ABE2A0u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80ABE2D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x80ABE2D8u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x80ABE2E0u, hle_doSpriteMovement);
    R(3) = R(29) + 492;
    BL(0x80ABE2E8u, checkFootEnm__5dBc_cFv_80072BC0);
    R(3) = R(29) + 492;
    BL(0x80ABE2F0u, isFoot__5dBc_cFv_80070CB0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(0, WPK_RO_5194);
        STFS(R(29) + AC_SPEED_Y, 0);
    }
    R(5) = (uint32_t)gm_s16(R(29) + 1488);
    R(3) = R(29) + 258;
    R(4) = 0;
    BL(0x80ABE314u, hle_SmoothRotation__FPsss);
    R(5) = 0x80430000u;
    R(0) = gm_u8(R(29) + 840);
    R(5) = D_8042C1A0;
    R(4) = 0x80AD0000u;
    R(0) = gm_u8(R(5) + R(0));
    NV_R(31, R(3));
    R(5) = (uint32_t)gm_s16(R(29) + AC_ANGLE_Y);
    R(3) = R(29) + 1412;
    R(0) = (uint32_t)(int8_t)R(0);
    LFS(1, WPK_RO_5208);
    R(0) = (uint32_t)((int32_t)R(0) * 13653);
    R(0) = (uint32_t)(int16_t)R(0);
    R(0) = R(0) - R(5);
    gm_set_u16(R(29) + 1490, R(0));
    BL(0x80ABE350u, hle_querySomething__Q23m3d6fanm_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(30, gm_u32(D_80429D5C));
        R(4) = R(29) + 172;
        BL(0x80ABE36Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(30);
        R(5) = sp + 8;
        R(4) = 434;
        R(6) = 0;
        BL(0x80ABE380u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(29) + 1412;
        BL(0x80ABE390u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 212);
            R(4) = WPK_BSS_C158;
            ctx->ctr = R(12);
            { ctx->lr = 0x80ABE3B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80ABE3D0: initializeState_Attack (daEnWalkPakkun_c::StateID_Attack) */
static void wpk_initializeState_Attack(GM_CTX) {
    I2_FN(0x80ABE3D0u);
    gptr sp = gm_frame_sp;
    R(4) = WPK_DATA_DAE4;
    NV_R(31, R(3));
    R(3) = R(3) + 1344;
    BL(0x80ABE3F4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1412;
    R(4) = R(31) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80ABE40Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80AD0000u;
    R(3) = R(31) + 1348;
    LFS(1, WPK_RO_51D4);
    R(4) = R(31) + 1412;
    BL(0x80ABE420u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80AD0000u;
    R(3) = R(31) + 1412;
    LFS(1, WPK_RO_5178);
    BL(0x80ABE430u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = 180;
    R(0) = 0;
    gm_set_u32(R(31) + 1500, R(3));
    gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
}

/* 0x80ABE460: finalizeState_Attack (daEnWalkPakkun_c::StateID_Attack) */
static void wpk_finalizeState_Attack(GM_CTX) {
}

/* 0x80ABE470: executeState_Attack (daEnWalkPakkun_c::StateID_Attack) */
static void wpk_executeState_Attack(GM_CTX) {
    I2_FN(0x80ABE470u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80ABE498u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80ABE4A0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80ABE4A8u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80ABE4B0u, checkFootEnm__5dBc_cFv_80072BC0);
    R(3) = R(31) + 492;
    BL(0x80ABE4B8u, isFoot__5dBc_cFv_80070CB0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(0, WPK_RO_5194);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = gm_u32(R(31) + 1500);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(31) + 1500, R(0));
    if (CR_BIT(ctx, 0)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = WPK_BSS_C198;
        ctx->ctr = R(12);
        { ctx->lr = 0x80ABE4F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80ABE510: initializeState_AttackEd (daEnWalkPakkun_c::StateID_AttackEd) */
static void wpk_initializeState_AttackEd(GM_CTX) {
    I2_FN(0x80ABE510u);
    gptr sp = gm_frame_sp;
    R(4) = WPK_DATA_DAEC;
    NV_R(31, WPK_RO_5120);
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x80ABE540u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80ABE558u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, WPK_RO_519C);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x80ABE568u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, WPK_RO_5178);
    R(3) = R(30) + 1412;
    BL(0x80ABE574u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(0, R(30) + 1452);
    R(3) = WPK_RO_5168;
    R(0) = gm_u8(R(30) + 840);
    FU(0) = fctiw_bits(F(0), 1);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(3) = (uint32_t)gm_s16(R(3) + R(0));
    NV_R(31, gm_u32(sp + 20));
    BL(0x80ABE598u, abs_802DE514);
    R(0) = divw((int32_t)R(3), (int32_t)R(31));
    gm_set_u16(R(30) + 1488, R(0));
}

/* 0x80ABE5C0: finalizeState_AttackEd (daEnWalkPakkun_c::StateID_AttackEd) */
static void wpk_finalizeState_AttackEd(GM_CTX) {
}

/* 0x80ABE5D0: executeState_AttackEd (daEnWalkPakkun_c::StateID_AttackEd) */
static void wpk_executeState_AttackEd(GM_CTX) {
    I2_FN(0x80ABE5D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(29, WPK_RO_5120);
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80ABE60Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80ABE614u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80ABE61Cu, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80ABE624u, checkFootEnm__5dBc_cFv_80072BC0);
    R(3) = R(31) + 492;
    BL(0x80ABE62Cu, isFoot__5dBc_cFv_80070CB0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, WPK_RO_5194);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(0) = gm_u8(R(31) + 840);
    R(4) = WPK_RO_5168;
    R(5) = (uint32_t)gm_s16(R(31) + 1488);
    R(3) = R(31) + 258;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(4) = (uint32_t)gm_s16(R(4) + R(0));
    BL(0x80ABE658u, hle_SmoothRotation__FPsss);
    R(4) = 0x80430000u;
    R(0) = gm_u8(R(31) + 840);
    R(4) = D_8042C1A0;
    NV_R(30, R(3));
    R(0) = gm_u8(R(4) + R(0));
    R(3) = R(31) + 1412;
    R(4) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Y);
    R(0) = (uint32_t)(int8_t)R(0);
    LFS(1, WPK_RO_520C);
    R(0) = (uint32_t)((int32_t)R(0) * 13653);
    R(0) = (uint32_t)(int16_t)R(0);
    R(0) = R(0) - R(4);
    gm_set_u16(R(31) + 1490, R(0));
    BL(0x80ABE690u, hle_querySomething__Q23m3d6fanm_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(28, gm_u32(D_80429D5C));
        R(4) = R(31) + 172;
        BL(0x80ABE6ACu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(28);
        R(5) = sp + 8;
        R(4) = 435;
        R(6) = 0;
        BL(0x80ABE6C0u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31) + 1412;
        BL(0x80ABE6D0u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(31) + 840);
            R(4) = 0x80B20000u;
            R(5) = WPK_RO_5168;
            R(3) = R(31);
            R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
            R(4) = WPK_BSS_C098;
            R(0) = (uint32_t)gm_s16(R(5) + R(0));
            gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80ABE708u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80ABE730: initializeState_DieFall (vtable + 0x178) */
static void wpk_initializeState_DieFall(GM_CTX) {
    I2_FN(0x80ABE730u);
    gptr sp = gm_frame_sp;
    R(4) = WPK_DATA_DAF8;
    NV_R(31, R(3));
    R(3) = R(3) + 1344;
    NV_R(30, WPK_RO_5120);
    BL(0x80ABE760u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1412;
    R(4) = R(31) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80ABE778u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, WPK_RO_5194);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 1412;
    BL(0x80ABE788u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, WPK_RO_5178);
    R(3) = R(31) + 1412;
    BL(0x80ABE794u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x80ABE7A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 1504);
    R(4) = 0;
    R(3) = gm_u8(R(31) + 1072);
    R(5) = R(0) & 0xFFu;
    LFS(1, WPK_RO_5194);
    LFS(2, R(31) + 1048);
    cr_cmp_u(ctx, 0, R(5), R(3));
    LFS(3, R(31) + 1044);
    LFS(4, R(31) + 1052);
    LFS(0, WPK_RO_5218);
    LFS(5, R(31) + 1056);
    gm_set_u32(R(31) + 628, R(4));
    STFS(R(31) + AC_SPEED_X, 3);
    STFS(R(31) + AC_SPEED_Y, 2);
    STFS(R(31) + AC_SPEED_Z, 1);
    STFS(R(31) + 244, 1);
    STFS(R(31) + 248, 4);
    STFS(R(31) + 252, 1);
    STFS(R(31) + AC_POS_Z, 0);
    gm_set_u8(R(31) + 1113, R(3));
    STFS(R(31) + 284, 1);
    STFS(R(31) + 276, 5);
    gm_set_u8(R(31) + 840, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(5), 1) & 0x1FEu;
        R(3) = WPK_RO_5210;
        R(0) = (uint32_t)gm_s16(R(3) + R(0));
        gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
    } else {
        R(0) = rotl32(R(5), 1) & 0x1FEu;
        R(3) = WPK_RO_5214;
        R(0) = (uint32_t)gm_s16(R(3) + R(0));
        gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
    }
    LFS(1, R(31) + 796);
    R(0) = 0;
    LFS(0, WPK_RO_51EC);
    R(5) = gm_u32(R(31) + 1064);
    FS(0, F(1) * F(0));
    R(6) = gm_u8(R(31) + 1073);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    gm_set_u16(R(31) + 1490, R(0));
    R(6) = (uint32_t)(int8_t)R(6);
    STFS(R(31) + 796, 0);
    if (!CR_BIT(ctx, 0)) {
        cr_cmp_u(ctx, 0, R(6), 0x3u);
        if (!CR_BIT(ctx, 1)) {
            R(3) = 0x80430000u;
            R(4) = 0x80430000u;
            R(7) = 0x80430000u;
            LFS(1, D_8042CC88);
            R(3) = gm_u32(D_8042A050);
            R(4) = R(31);
            LFS(2, D_8042CC8C);
            BL(0x80ABE880u, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(6), 50);
            if (CR_BIT(ctx, 2)) {
                R(3) = 0x80430000u;
                LFS(1, WPK_RO_5194);
                R(3) = gm_u32(D_8042A050);
                R(4) = R(31);
                LFS(2, WPK_RO_5198);
                BL(0x80ABE8A4u, UnKnownScoreSet__11dScoreMng_cFP8dActor_cUlff_800E23C0);
            }
        }
    }
    R(4) = 0x80430000u;
    R(3) = sp + 16;
    NV_R(30, gm_u32(D_80429D5C));
    R(4) = R(31) + 172;
    BL(0x80ABE8B8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = sp + 16;
    R(4) = 436;
    R(6) = 0;
    BL(0x80ABE8CCu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x80ABE8F0: finalizeState_DieFall (vtable + 0x180) */
static void wpk_finalizeState_DieFall(GM_CTX) {
}

/* 0x80ABE900: executeState_DieFall (vtable + 0x17C) */
static void wpk_executeState_DieFall(GM_CTX) {
    I2_FN(0x80ABE900u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80ABE928u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u8(R(31) + 840);
    R(0) = gm_u8(R(31) + 1113);
    cr_cmp_u(ctx, 0, R(3), R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = (uint32_t)gm_s16(R(31) + AC_ANGLE_X);
        R(0) = R(3) + 384;
        gm_set_u16(R(31) + AC_ANGLE_X, R(0));
    } else {
        R(3) = (uint32_t)gm_s16(R(31) + AC_ANGLE_X);
        R(0) = R(3) - 384;
        gm_set_u16(R(31) + AC_ANGLE_X, R(0));
    }
    R(3) = R(31);
    BL(0x80ABE95Cu, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80ABE964u, hle_doSpriteMovement);
    R(4) = 0x80AD0000u;
    R(3) = R(31);
    LFS(1, WPK_RO_5178);
    R(4) = R(31) + 172;
    BL(0x80ABE978u, hle_DoStuffAndMarkDead);
}

/* 0x80ABE990: (this callback, node id, matrix r5, model): a model node callback - for the node named "head" (WPK_DATA_DB00) the matrix's rotation (fn_80241710 / fn_80241AA0) is turned by the owner's s16 + 1490 x 90 / 16384 (the owner: this + 4) (by use; its verify range is the matrix, changed in place) */
static void wpk_headNodeCallback(GM_CTX) {
    I2_FN(0x80ABE990u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(6);
    BL(0x80ABE9BCu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    R(0) = gm_u32(R(3) + 8);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + R(0);
    } else {
        R(3) = 0;
    }
    R(4) = WPK_DATA_DB00;
    BL(0x80ABE9E0u, hle_strcmp);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(30) + 4);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 24, R(0));
        R(4) = 0x80AD0000u;
        R(0) = (uint32_t)gm_s16(R(3) + 1490);
        R(3) = R(31);
        { uint32_t ea_ = WPK_RO_5220; FU(1) = ld64(base, ea_); }
        R(4) = sp + 8;
        R(0) = (uint32_t)((int32_t)R(0) * 90);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3FFFu) != 0; R(0) = (uint32_t)(v_ >> 14); }
        { uint64_t t_ = (uint64_t)(uint32_t)(R(0)) + (uint32_t)(0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        FS(31, F(0) - F(1));
        BL(0x80ABEA28u, hle_fn_80241710);
        LFS(0, sp + 8);
        R(3) = R(31);
        R(4) = sp + 8;
        FS(0, F(0) + F(31));
        STFS(sp + 8, 0);
        BL(0x80ABEA40u, hle_fn_80241AA0);
    }
}

/* 0x80ABEA60: vf25C (vtable + 0x25C) (the slot's base: vf25C) */
static void wpk_vf25C(GM_CTX) {
}

/* 0x80ABEA70: vf5C (vtable + 0x5C) (the slot's base: vf5C) */
static void wpk_vf5C(GM_CTX) {
    hle_fn_3_11A770(ctx, base); return;
}

/* 0x80ABEA80: kill (vtable + 0x64) (the slot's base: kill) */
static void wpk_kill(GM_CTX) {
}

/* 0x80ABEA90: hitCallback_Spin (vtable + 0x10C) */
static void wpk_hitCallback_Spin(GM_CTX) {
    R(3) = 0;
}

/* 0x80ABEAA0: hitCallback_HipAttk (vtable + 0x118) */
static void wpk_hitCallback_HipAttk(GM_CTX) {
    R(3) = 0;
}

/* 0x80ABEAB0: hitCallback_Slip (vtable + 0x104) */
static void wpk_hitCallback_Slip(GM_CTX) {
    R(3) = 0;
}

/* 0x80ABEAC0: dtor (vtable + 0x48) */
static void wpk_dtor(GM_CTX) {
    I2_FN(0x80ABEAC0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80ABEAF4u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x80ABEB00u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80ABEB0Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80ABEB18u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80ABEB28u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80ABEB50: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, walkpakkun_static_init_beb50: static initialiser of daEnWalkPakkun_c: the sFStateID_c states (vtable 0x80B0DFAC, functions from 0x80B0DDD0) Walk 0x80B1C098, Turn 0x80B1C0D8, AttackSt 0x80B1C118, Attack 0x80B1C158, AttackEd 0x80B1C198, then the sFStateVirtualID_c DieFall 0x80B1C1D4 (vtable 0x80B0DF78, base from fn_3_11C310), each named (0x80B0DEA8..) and registered for destruction with 0x80ABF020) */
static void wpk_staticInit(GM_CTX) {
    I2_FN(0x80ABEB50u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B10000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, WPK_PROFILE);
    R(3) = WPK_PTMF;
    NV_R(27, gm_u32(WPK_PTMF));
    R(6) = WPK_PTMF + 12;
    R(5) = WPK_PTMF + 24;
    R(12) = gm_u32(WPK_PTMF + 4);
    NV_R(28, WPK_BSS_C088);
    R(11) = gm_u32(WPK_PTMF + 8);
    R(4) = WPK_STR_WALK;
    R(10) = gm_u32(WPK_PTMF + 12);
    R(3) = WPK_BSS_C098;
    R(9) = gm_u32(WPK_PTMF + 16);
    R(8) = gm_u32(WPK_PTMF + 20);
    R(7) = gm_u32(WPK_PTMF + 24);
    R(6) = gm_u32(WPK_PTMF + 28);
    R(0) = gm_u32(WPK_PTMF + 32);
    gm_set_u32(sp + 188, R(27));
    gm_set_u32(sp + 192, R(12));
    gm_set_u32(sp + 196, R(11));
    gm_set_u32(sp + 200, R(10));
    gm_set_u32(sp + 204, R(9));
    gm_set_u32(sp + 208, R(8));
    gm_set_u32(sp + 212, R(7));
    gm_set_u32(sp + 216, R(6));
    gm_set_u32(sp + 220, R(0));
    BL(0x80ABEBD4u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B10000u);
    R(3) = WPK_BSS_C098;
    NV_R(27, gm_u32(sp + 212));
    NV_R(30, WPK_DATA_DFAC);
    R(12) = gm_u32(sp + 216);
    NV_R(31, 0x80AC0000u);
    R(11) = gm_u32(sp + 220);
    R(4) = D_80ABF020;
    R(10) = gm_u32(sp + 200);
    R(5) = WPK_BSS_C088;
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(WPK_BSS_C098, R(30));
    gm_set_u32(WPK_BSS_C0A4, R(27));
    gm_set_u32(WPK_BSS_C0A8, R(12));
    gm_set_u32(WPK_BSS_C0AC, R(11));
    gm_set_u32(WPK_BSS_C0B0, R(10));
    gm_set_u32(WPK_BSS_C0B4, R(9));
    gm_set_u32(WPK_BSS_C0B8, R(8));
    gm_set_u32(WPK_BSS_C0BC, R(7));
    gm_set_u32(WPK_BSS_C0C0, R(6));
    gm_set_u32(WPK_BSS_C0C4, R(0));
    BL(0x80ABEC3Cu, __register_global_object_809A2E40);
    R(3) = WPK_PTMF + 36;
    R(6) = WPK_PTMF + 48;
    R(5) = WPK_PTMF + 60;
    NV_R(27, gm_u32(WPK_PTMF + 36));
    R(12) = gm_u32(WPK_PTMF + 40);
    R(4) = WPK_STR_TURN;
    R(11) = gm_u32(WPK_PTMF + 44);
    R(3) = WPK_BSS_C0D8;
    R(10) = gm_u32(WPK_PTMF + 48);
    R(9) = gm_u32(WPK_PTMF + 52);
    R(8) = gm_u32(WPK_PTMF + 56);
    R(7) = gm_u32(WPK_PTMF + 60);
    R(6) = gm_u32(WPK_PTMF + 64);
    R(0) = gm_u32(WPK_PTMF + 68);
    gm_set_u32(sp + 152, R(27));
    gm_set_u32(sp + 156, R(12));
    gm_set_u32(sp + 160, R(11));
    gm_set_u32(sp + 164, R(10));
    gm_set_u32(sp + 168, R(9));
    gm_set_u32(sp + 172, R(8));
    gm_set_u32(sp + 176, R(7));
    gm_set_u32(sp + 180, R(6));
    gm_set_u32(sp + 184, R(0));
    BL(0x80ABEC9Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = WPK_BSS_C0D8;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = D_80ABF020;
    R(11) = gm_u32(sp + 184);
    R(5) = WPK_BSS_C0C8;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(WPK_BSS_C0D8, R(30));
    gm_set_u32(WPK_BSS_C0E4, R(27));
    gm_set_u32(WPK_BSS_C0E8, R(12));
    gm_set_u32(WPK_BSS_C0EC, R(11));
    gm_set_u32(WPK_BSS_C0F0, R(10));
    gm_set_u32(WPK_BSS_C0F4, R(9));
    gm_set_u32(WPK_BSS_C0F8, R(8));
    gm_set_u32(WPK_BSS_C0FC, R(7));
    gm_set_u32(WPK_BSS_C100, R(6));
    gm_set_u32(WPK_BSS_C104, R(0));
    BL(0x80ABECF8u, __register_global_object_809A2E40);
    R(3) = WPK_PTMF + 72;
    R(6) = WPK_PTMF + 84;
    R(5) = WPK_PTMF + 96;
    NV_R(27, gm_u32(WPK_PTMF + 72));
    R(12) = gm_u32(WPK_PTMF + 76);
    R(4) = WPK_STR_ATTACKST;
    R(11) = gm_u32(WPK_PTMF + 80);
    R(3) = WPK_BSS_C118;
    R(10) = gm_u32(WPK_PTMF + 84);
    R(9) = gm_u32(WPK_PTMF + 88);
    R(8) = gm_u32(WPK_PTMF + 92);
    R(7) = gm_u32(WPK_PTMF + 96);
    R(6) = gm_u32(WPK_PTMF + 100);
    R(0) = gm_u32(WPK_PTMF + 104);
    gm_set_u32(sp + 116, R(27));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80ABED58u, hle___ct__12dStateBase_cFPCc);
    R(3) = WPK_BSS_C118;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = D_80ABF020;
    R(11) = gm_u32(sp + 148);
    R(5) = WPK_BSS_C108;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(WPK_BSS_C118, R(30));
    gm_set_u32(WPK_BSS_C124, R(27));
    gm_set_u32(WPK_BSS_C128, R(12));
    gm_set_u32(WPK_BSS_C12C, R(11));
    gm_set_u32(WPK_BSS_C130, R(10));
    gm_set_u32(WPK_BSS_C134, R(9));
    gm_set_u32(WPK_BSS_C138, R(8));
    gm_set_u32(WPK_BSS_C13C, R(7));
    gm_set_u32(WPK_BSS_C140, R(6));
    gm_set_u32(WPK_BSS_C144, R(0));
    BL(0x80ABEDB4u, __register_global_object_809A2E40);
    R(3) = WPK_PTMF + 108;
    R(6) = WPK_PTMF + 120;
    R(5) = WPK_PTMF + 132;
    NV_R(27, gm_u32(WPK_PTMF + 108));
    R(12) = gm_u32(WPK_PTMF + 112);
    R(4) = WPK_STR_ATTACK;
    R(11) = gm_u32(WPK_PTMF + 116);
    R(3) = WPK_BSS_C158;
    R(10) = gm_u32(WPK_PTMF + 120);
    R(9) = gm_u32(WPK_PTMF + 124);
    R(8) = gm_u32(WPK_PTMF + 128);
    R(7) = gm_u32(WPK_PTMF + 132);
    R(6) = gm_u32(WPK_PTMF + 136);
    R(0) = gm_u32(WPK_PTMF + 140);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80ABEE14u, hle___ct__12dStateBase_cFPCc);
    R(3) = WPK_BSS_C158;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = D_80ABF020;
    R(11) = gm_u32(sp + 112);
    R(5) = WPK_BSS_C148;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(WPK_BSS_C158, R(30));
    gm_set_u32(WPK_BSS_C164, R(27));
    gm_set_u32(WPK_BSS_C168, R(12));
    gm_set_u32(WPK_BSS_C16C, R(11));
    gm_set_u32(WPK_BSS_C170, R(10));
    gm_set_u32(WPK_BSS_C174, R(9));
    gm_set_u32(WPK_BSS_C178, R(8));
    gm_set_u32(WPK_BSS_C17C, R(7));
    gm_set_u32(WPK_BSS_C180, R(6));
    gm_set_u32(WPK_BSS_C184, R(0));
    BL(0x80ABEE70u, __register_global_object_809A2E40);
    R(3) = WPK_PTMF + 144;
    R(6) = WPK_PTMF + 156;
    R(5) = WPK_PTMF + 168;
    NV_R(27, gm_u32(WPK_PTMF + 144));
    R(12) = gm_u32(WPK_PTMF + 148);
    R(4) = WPK_STR_ATTACKED;
    R(11) = gm_u32(WPK_PTMF + 152);
    R(3) = WPK_BSS_C198;
    R(10) = gm_u32(WPK_PTMF + 156);
    R(9) = gm_u32(WPK_PTMF + 160);
    R(8) = gm_u32(WPK_PTMF + 164);
    R(7) = gm_u32(WPK_PTMF + 168);
    R(6) = gm_u32(WPK_PTMF + 172);
    R(0) = gm_u32(WPK_PTMF + 176);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80ABEED0u, hle___ct__12dStateBase_cFPCc);
    R(3) = WPK_BSS_C198;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80ABF020;
    R(11) = gm_u32(sp + 76);
    R(5) = WPK_BSS_C188;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(WPK_BSS_C198, R(30));
    gm_set_u32(WPK_BSS_C1A4, R(27));
    gm_set_u32(WPK_BSS_C1A8, R(12));
    gm_set_u32(WPK_BSS_C1AC, R(11));
    gm_set_u32(WPK_BSS_C1B0, R(10));
    gm_set_u32(WPK_BSS_C1B4, R(9));
    gm_set_u32(WPK_BSS_C1B8, R(8));
    gm_set_u32(WPK_BSS_C1BC, R(7));
    gm_set_u32(WPK_BSS_C1C0, R(6));
    gm_set_u32(WPK_BSS_C1C4, R(0));
    BL(0x80ABEF2Cu, __register_global_object_809A2E40);
    R(5) = WPK_DATA_DE84;
    R(4) = WPK_DATA_DE90;
    R(3) = WPK_DATA_DE9C;
    R(11) = gm_u32(WPK_DATA_DE84);
    R(10) = gm_u32(WPK_DATA_DE88);
    NV_R(27, WPK_STR_DIEFALL);
    R(9) = gm_u32(WPK_DATA_DE8C);
    R(8) = gm_u32(WPK_DATA_DE90);
    R(7) = gm_u32(WPK_DATA_DE94);
    R(6) = gm_u32(WPK_DATA_DE98);
    R(5) = gm_u32(WPK_DATA_DE9C);
    R(4) = gm_u32(WPK_DATA_DEA0);
    R(0) = gm_u32(WPK_DATA_DEA4);
    gm_set_u32(sp + 8, R(11));
    gm_set_u32(sp + 12, R(10));
    gm_set_u32(sp + 16, R(9));
    gm_set_u32(sp + 20, R(8));
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    gm_set_u32(sp + 36, R(4));
    gm_set_u32(sp + 40, R(0));
    BL(0x80ABEF88u, hle_fn_3_11C310);
    NV_R(31, R(3));
    R(4) = R(27);
    R(3) = WPK_BSS_C1D4;
    BL(0x80ABEF98u, hle___ct__12dStateBase_cFPCc);
    R(3) = WPK_BSS_C1D4;
    NV_R(30, gm_u32(sp + 32));
    NV_R(29, gm_u32(sp + 36));
    R(6) = 0x80B10000u;
    R(12) = gm_u32(sp + 40);
    R(6) = WPK_DATA_DF78;
    R(11) = gm_u32(sp + 20);
    R(4) = 0x80AC0000u;
    R(10) = gm_u32(sp + 24);
    R(4) = D_80ABF080;
    R(9) = gm_u32(sp + 28);
    R(5) = WPK_BSS_C1C8;
    R(8) = gm_u32(sp + 8);
    R(7) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(WPK_BSS_C1E0, R(30));
    gm_set_u32(WPK_BSS_C1E4, R(29));
    gm_set_u32(WPK_BSS_C1E8, R(12));
    gm_set_u32(WPK_BSS_C1EC, R(11));
    gm_set_u32(WPK_BSS_C1F0, R(10));
    gm_set_u32(WPK_BSS_C1F4, R(9));
    gm_set_u32(WPK_BSS_C1F8, R(8));
    gm_set_u32(WPK_BSS_C1FC, R(7));
    gm_set_u32(WPK_BSS_C200, R(0));
    gm_set_u32(WPK_BSS_C1D4, R(6));
    gm_set_u32(WPK_BSS_C204, R(31));
    BL(0x80ABF004u, __register_global_object_809A2E40);
    R(11) = sp + 256;
}

/* 0x80ABF0E0: a state's base StateID (sFStateVirtualID_c: returns StateID_DieFall__5dEn_c, 0x80357BF4) - (gm_en_enemies.c, walkpakkun_base_state_diefall_bf0e0: returns dEn_c::StateID_DieFall 0x80357BF4, the base of daEnWalkPakkun_c::StateID_DieFall) */
static void wpk_superID_DieFall(GM_CTX) {
    R(3) = D_80357BF4;
}

/* ================================================================== daEnWallinsect_c (wis, linked 0x80ABF3D0-0x80ABF4EF) */

/* 0x80ABF3D0: the profile's build (EN_WALLINSECT): new daEnWallinsect_c, its constructor inlined */
static void wis_build(GM_CTX) {
    I2_FN(0x80ABF3D0u);
    R(3) = 1320;
    BL(0x80ABF3E8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80ABF3F8u, hle___ct__5dEn_cFv);
        R(3) = WIS_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(3));
    }
    R(3) = R(31);
}

/* 0x80ABF420: create (vtable + 0x8) */
static void wis_create(GM_CTX) {
    I2_FN(0x80ABF420u);
    BL(0x80ABF430u, hle_Delete__7fBase_cFv);
    R(3) = 0;
}

/* 0x80ABF450: execute (vtable + 0x20) */
static void wis_execute(GM_CTX) {
    R(3) = 1;
}

/* 0x80ABF460: draw (vtable + 0x2C) */
static void wis_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x80ABF470: deleteReady (vtable + 0x38) */
static void wis_deleteReady(GM_CTX) {
}

/* 0x80ABF480: doDelete (vtable + 0x14) */
static void wis_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80ABF490: dtor (vtable + 0x48) */
static void wis_dtor(GM_CTX) {
    I2_FN(0x80ABF490u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80ABF4BCu, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80ABF4CCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* ================================================================== daEnWanWan_c (ww, linked 0x80ABF4F0-0x80AC2A0F) */

/* 0x80ABF4F0: the profile's build (EN_WANWAN): new daEnWanWan_c, its constructor inlined */
static void ww_build(GM_CTX) {
    I2_FN(0x80ABF4F0u);
    gptr sp = gm_frame_sp;
    R(3) = 1752;
    BL(0x80ABF510u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80ABF520u, hle___ct__5dEn_cFv);
        R(4) = 0x80B10000u;
        R(3) = R(30) + 1316;
        R(4) = WW_VTABLE0;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80ABF534u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80ABF544u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1412);
        R(3) = R(29);
        BL(0x80ABF550u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = 0x80AD0000u;
        R(4) = 0x80330000u;
        R(3) = WW_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(3));
        R(4) = D_803295D8;
        gm_set_u32(R(30) + 1468, R(31));
        R(3) = R(30) + 1484;
        gm_set_u32(R(30) + 1472, R(4));
        gm_set_u32(R(30) + 1476, R(31));
        gm_set_u32(R(30) + 1480, R(31));
        BL(0x80ABF57Cu, hle___ct__12mAllocator_cFv);
        R(4) = 0x80330000u;
        R(3) = 0x80AD0000u;
        R(4) = D_80329548;
        gm_set_u32(R(30) + 1472, R(4));
        LFS(0, WW_RO_5238);
        NV_R(29, R(30) + 1640);
        gm_set_u32(R(30) + 1512, R(31));
        R(0) = 1;
        R(3) = R(29);
        gm_set_u32(R(30) + 1516, R(31));
        gm_set_u32(R(30) + 1520, R(31));
        gm_set_u32(R(30) + 1552, R(0));
        STFS(R(30) + 1576, 0);
        STFS(R(30) + 1580, 0);
        STFS(sp + 8, 0);
        STFS(sp + 12, 0);
        STFS(sp + 16, 0);
        STFS(R(30) + 1584, 0);
        BL(0x80ABF5C8u, __ct__16dHeapAllocator_cFv_80069020);
        gm_set_u32(R(29) + 28, R(31));
        R(9) = 0x80B10000u;
        R(3) = 0x80B00000u;
        R(8) = 0x80B10000u;
        gm_set_u32(R(29) + 36, R(31));
        R(7) = 0x80B10000u;
        R(6) = 0x80370000u;
        R(9) = WW_DATA_E570;
        gm_set_u32(R(29) + 40, R(30));
        R(3) = WW_DATA_9B28;
        R(8) = WW_DATA_E5A0;
        R(7) = WW_DATA_E5B8;
        gm_set_u32(R(29) + 44, R(9));
        R(4) = R(29) + 48;
        R(5) = R(29) + 52;
        R(6) = D_80377A04;
        gm_set_u32(R(29) + 48, R(3));
        R(3) = R(29) + 68;
        gm_set_u32(R(29) + 52, R(8));
        gm_set_u32(R(29) + 56, R(7));
        gm_set_u32(R(29) + 60, R(29));
        gm_set_u32(R(29) + 64, R(31));
        BL(0x80ABF624u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
        R(3) = WW_VTABLE1;
        gm_set_u32(R(29) + 44, R(3));
    }
    R(3) = R(30);
}

/* 0x80ABF650: (by use) calls __dl */
static void ww_fF650(GM_CTX) {
    I2_FN(0x80ABF650u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 1)) {
            BL(0x80ABF678u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80ABF690: (by use) calls __dl */
static void ww_fF690(GM_CTX) {
    I2_FN(0x80ABF690u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 1)) {
            BL(0x80ABF6B8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80ABF6D0: (by use) calls __dt, __dl */
static void ww_fF6D0(GM_CTX) {
    I2_FN(0x80ABF6D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80ABF704u, hle___dt__15dStateMgrBase_cFv);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80ABF714u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80ABF730: destructor (vtable WW_VTABLE1 + 0x8: a state manager's wrapper - slot 0x8 destroys a dStateMgrBase_c at + 0x18; not an fBase_c's vtable) */
static void ww_sm_dtor(GM_CTX) {
    I2_FN(0x80ABF730u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80ABF768u, hle___dt__15dStateMgrBase_cFv);
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80ABF778u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80ABF7A0: create (vtable WW_VTABLE0 (daEnWanWan_c) + 0x8) */
static void ww_create(GM_CTX) {
    I2_FN(0x80ABF7A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, WW_RO_5238);
    NV_R(30, R(3));
    BL(0x80ABF7C4u, hle_fn_3_11CB60);
    R(3) = R(30);
    R(4) = R(30) + 172;
    BL(0x80ABF7D0u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(0) = R(3) & 0xFFu;
    R(4) = 0x80430000u;
    R(0) = R(0) ^ 0x1u;
    LFS(2, WW_RO_5320);
    R(4) = D_8042C1A0;
    LFS(1, WW_RO_5238);
    R(4) = gm_u8(R(4) + R(0));
    R(0) = 0x43300000u;
    LFS(0, WW_RO_5324);
    R(7) = rotl32(R(3), 1) & 0x1FEu;
    R(4) = (uint32_t)(int8_t)R(4);
    gm_set_u32(sp + 8, R(0));
    R(0) = R(4) ^ 0x80000000u;
    { uint32_t ea_ = WW_RO_5328; FU(4) = ld64(base, ea_); }
    gm_set_u32(sp + 12, R(0));
    R(6) = WW_RO_5264;
    R(0) = (uint32_t)gm_s16(R(6) + R(7));
    R(4) = R(30);
    { uint32_t ea_ = sp + 8; FU(3) = ld64(base, ea_); }
    R(5) = WW_RO_523C;
    gm_set_u8(R(30) + 840, R(3));
    R(3) = R(30) + 328;
    FS(3, F(3) - F(4));
    gm_set_u16(R(30) + AC_ANGLE_Y, R(0));
    STFS(R(30) + 1528, 3);
    STFS(R(30) + AC_SCALE_X, 2);
    STFS(R(30) + AC_SCALE_Y, 2);
    STFS(R(30) + AC_SCALE_Z, 2);
    STFS(R(30) + 800, 1);
    STFS(R(30) + 804, 1);
    STFS(R(30) + 792, 0);
    STFS(R(30) + 796, 0);
    BL(0x80ABF854u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 328;
    BL(0x80ABF85Cu, hle_ActivePhysics_AddToList);
    R(0) = 1;
    gm_set_u32(R(30) + 1516, R(0));
    R(3) = 2;
    BL(0x80ABF86Cu, rndInt__8dGameComFUl_800B2EE0);
    R(0) = R(3) + 2;
    gm_set_u32(R(30) + 1540, R(0));
    R(3) = 4095;
    BL(0x80ABF87Cu, rndInt__8dGameComFUl_800B2EE0);
    LFS(2, R(30) + AC_POS_X);
    R(0) = R(3) & 0x7u;
    LFS(1, R(30) + AC_POS_Y);
    R(3) = R(30) + 1156;
    LFS(0, R(30) + AC_POS_Z);
    R(4) = 1;
    gm_set_u32(R(30) + 1628, R(0));
    R(5) = 1;
    R(6) = 1;
    STFS(R(30) + 1612, 2);
    STFS(R(30) + 1616, 1);
    STFS(R(30) + 1620, 0);
    BL(0x80ABF8B0u, setSomething__11freezeMgr_cFUiUiUi_800B86F0);
    R(0) = 0;
    gm_set_u8(R(30) + 877, R(0));
    R(4) = 0x80B20000u;
    R(3) = R(30);
    gm_set_u32(R(30) + 1632, R(0));
    R(4) = WW_BSS_C218;
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80ABF8D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80ABF8E0u, hle_fn_3_11CFA0);
    R(3) = R(30);
    BL(0x80ABF8E8u, hle_fn_3_11D120);
    LFS(2, R(30) + 1576);
    R(3) = R(30) + 1640;
    LFS(1, R(30) + 1580);
    R(4) = 15;
    LFS(0, R(30) + 1584);
    R(5) = 2;
    STFS(R(30) + 1588, 2);
    STFS(R(30) + 1592, 1);
    STFS(R(30) + 1596, 0);
    BL(0x80ABF910u, fn_800E8B30);
    R(3) = 1;
}

/* 0x80ABF930: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; 1 virtual / pointer call */
static void ww_fF930(GM_CTX) {
    I2_FN(0x80ABF930u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, WW_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80ABF970u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = WW_DATA_E27C;
    R(3) = gm_u32(D_8042A038);
    R(4) = WW_DATA_E290;
    R(3) = R(3) + 4;
    BL(0x80ABF988u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = WW_DATA_E290;
    BL(0x80ABF998u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 24;
    R(5) = R(29) + 1316;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x80ABF9BCu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x80ABF9C4u, hle_sub_80064BD0);
    R(3) = R(29) + 1344;
    R(4) = WW_DATA_E298;
    BL(0x80ABF9D0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 20;
    R(5) = sp + 16;
    gm_set_u32(sp + 20, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80ABF9F0u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1344;
    R(4) = WW_DATA_E298;
    BL(0x80ABF9FCu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1468, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(29) + 1316;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1472;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(31));
    BL(0x80ABFA24u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(0) = gm_u32(R(29) + 1468);
    R(3) = R(29) + 1472;
    gm_set_u32(sp + 28, R(0));
    R(4) = R(29) + 1348;
    R(5) = sp + 28;
    R(6) = 0;
    R(7) = 0;
    BL(0x80ABFA44u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1472;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80ABFA5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 1316;
    BL(0x80ABFA64u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80ABFA80: execute (vtable WW_VTABLE0 (daEnWanWan_c) + 0x20) */
static void ww_execute(GM_CTX) {
    I2_FN(0x80ABFA80u);
    int skip_80ABFBCC = 0;
    int skip_80ABFBD8 = 0;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80ABFAA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80ABFABCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80358004;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80ABFAD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80ABFAECu, hle_fn_3_11D1A0);
    }
    LFS(1, R(31) + 1604);
    LFS(0, R(31) + AC_POS_Y);
    R(0) = gm_u8(R(31) + 912);
    FS(2, F(1) - F(0));
    LFS(1, R(31) + 1600);
    LFS(0, R(31) + AC_POS_X);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(R(31) + 360, 2);
    FS(0, F(1) - F(0));
    STFS(R(31) + 356, 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 1684);
        R(3) = R(31) + 1684;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80ABFB2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_80371C48;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80ABFB44u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) skip_80ABFBCC = 1;
    }
    if (!skip_80ABFBCC) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80ABFB68u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = WW_BSS_C318;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80ABFB80u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x80ABFBA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = WW_BSS_C394;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80ABFBBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) skip_80ABFBD8 = 1;
        }
    }
    if (!skip_80ABFBD8) {
        R(3) = R(31);
        R(4) = 0;
        BL(0x80ABFBD8u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    }
    R(3) = 1;
}

/* 0x80ABFBF0: vf28 (vtable WW_VTABLE1 + 0x28: a state manager's wrapper - slot 0x8 destroys a dStateMgrBase_c at + 0x18; not an fBase_c's vtable) */
static void ww_sm_vf28(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80ABFC00: preDraw (vtable WW_VTABLE0 (daEnWanWan_c) + 0x30) */
static void ww_preDraw(GM_CTX) {
    I2_FN(0x80ABFC00u);
    int skip_80ABFC48 = 0;
    NV_R(31, R(3));
    BL(0x80ABFC18u, hle_fn_8006C9F0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 908);
        R(4) = 0x80430000u;
        R(3) = 1;
        R(4) = gm_u8(D_80429CFB);
        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
        R(0) = R(0) & 0xFFu;
        R(0) = R(4) &R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) skip_80ABFC48 = 1;
    }
    if (!skip_80ABFC48) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(31) + 288);
    R(0) = R(0) & 0x2u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + FB_VTABLE);
        ctx->ctr = R(12);
        { ctx->lr = 0x80ABFC68u; ppc_call_indirect(ctx, base, ctx->ctr); }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = 0;
            return;
        }
    }
    R(3) = 1;
}

/* 0x80ABFC90: draw (vtable WW_VTABLE0 (daEnWanWan_c) + 0x2C) */
static void ww_draw(GM_CTX) {
    I2_FN(0x80ABFC90u);
    NV_R(31, R(3));
    R(3) = R(3) + 1640;
    BL(0x80ABFCACu, fn_800E8C50);
    R(0) = gm_u8(R(31) + 876);
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80ABFCCCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80ABFCF0: deleteReady (vtable WW_VTABLE0 (daEnWanWan_c) + 0x38) */
static void ww_deleteReady(GM_CTX) {
}

/* 0x80ABFD00: doDelete (vtable WW_VTABLE0 (daEnWanWan_c) + 0x14) */
static void ww_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80ABFD10: vf5C (vtable WW_VTABLE0 (daEnWanWan_c) + 0x5C) (the slot's base: vf5C) */
static void ww_vf5C(GM_CTX) {
    I2_FN(0x80ABFD10u);
    NV_R(31, R(3));
    BL(0x80ABFD28u, hle_fn_3_11CFA0);
    LFS(2, R(31) + 1576);
    R(3) = R(31);
    LFS(1, R(31) + 1580);
    LFS(0, R(31) + 1584);
    STFS(R(31) + 1588, 2);
    STFS(R(31) + 1592, 1);
    STFS(R(31) + 1596, 0);
    BL(0x80ABFD48u, hle_fn_3_11D120);
    R(3) = R(31) + 1640;
    BL(0x80ABFD50u, fn_800E8C00);
}

/* 0x80ABFD70: (by use) calls fn_80064AF0, PSMTXTrans, PSMTXConcat, applyRotationY, applyRotationX, applyRotationZ .. */
static void ww_fFD70(GM_CTX) {
    I2_FN(0x80ABFD70u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(30, R(3));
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
    BL(0x80ABFDD0u, hle_fn_80064AF0);
    R(4) = 0x80AD0000u;
    LFS(3, sp + 36);
    LFS(2, sp + 32);
    R(3) = R(30) + 124;
    LFS(1, sp + 28);
    LFS(31, WW_RO_5330);
    BL(0x80ABFDECu, PSMTXTrans_801C0BD0);
    NV_R(31, 0x80AD0000u);
    FU(3) = FU(31);
    LFS(1, WW_RO_5238);
    R(3) = sp + 88;
    FU(2) = FU(1);
    BL(0x80ABFE04u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 88;
    R(5) = R(3);
    BL(0x80ABFE14u, PSMTXConcat_801C0540);
    R(0) = gm_u16(sp + 22);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80ABFE28u, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 20);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80ABFE3Cu, hle_applyRotationX__4mMtxFPs);
    LFS(1, WW_RO_5238);
    FU(3) = FU(31) ^ 0x8000000000000000ull;
    R(3) = sp + 40;
    FU(2) = FU(1);
    BL(0x80ABFE50u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x80ABFE60u, PSMTXConcat_801C0540);
    R(0) = gm_u16(sp + 24);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80ABFE74u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 124;
    BL(0x80ABFE80u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 220;
    BL(0x80ABFE8Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1348;
    R(4) = 0;
    BL(0x80ABFE98u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80ABFEC0: hitCallback_Ice (vtable WW_VTABLE0 (daEnWanWan_c) + 0x134) */
static void ww_hitCallback_Ice(GM_CTX) {
    I2_FN(0x80ABFEC0u);
    BL(0x80ABFED0u, hle_fn_80097EA0);
    R(3) = 1;
}

/* 0x80ABFEF0: (by use) calls fn_80168400, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130, PSMTXMultVec */
static void ww_fFEF0(GM_CTX) {
    I2_FN(0x80ABFEF0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1348;
    BL(0x80ABFF0Cu, hle_fn_80168400);
    R(3) = R(31) + 1348;
    R(5) = sp + 24;
    R(4) = 0;
    BL(0x80ABFF1Cu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 24;
    R(4) = R(31) + 1600;
    BL(0x80ABFF28u, hle_fn_8016F130);
    R(4) = 0x80AD0000u;
    R(3) = 0x80AD0000u;
    LFS(0, WW_RO_5238);
    R(3) = sp + 24;
    LFS(1, WW_RO_5334);
    R(4) = sp + 8;
    STFS(sp + 8, 1);
    R(5) = R(31) + 1576;
    STFS(sp + 12, 0);
    STFS(sp + 16, 0);
    BL(0x80ABFF54u, PSMTXMultVec_801C1160);
}

/* 0x80ABFF70: (by use) 1 call to the row's own */
static void ww_fFF70(GM_CTX) {
    I2_FN(0x80ABFF70u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1516);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        BL(0x80ABFF94u, hle_fn_3_11D1F0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u32(R(31) + 1516, R(0));
        }
    }
}

/* 0x80ABFFC0: (by use) calls abs */
static void ww_fFFC0(GM_CTX) {
    I2_FN(0x80ABFFC0u);
    NV_R(31, WW_RO_5238);
    R(4) = WW_RO_5260;
    LFS(0, WW_RO_5338);
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 840);
    LFS(1, R(3) + AC_POS_Z);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(5) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
    FS(0, F(1) + F(0));
    R(0) = (uint32_t)gm_s16(R(4) + R(0));
    R(0) = R(5) + R(0);
    gm_set_u16(R(3) + AC_ANGLE_Y, R(0));
    STFS(R(3) + AC_POS_Z, 0);
    R(3) = (uint32_t)(int16_t)R(0);
    BL(0x80AC0018u, abs_802DE514);
    R(0) = gm_u8(R(29) + 840);
    NV_R(31, WW_RO_5264);
    NV_R(30, (uint32_t)(int16_t)R(3));
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(3) = (uint32_t)gm_s16(R(31) + R(0));
    BL(0x80AC0030u, abs_802DE514);
    R(0) = (uint32_t)(int16_t)R(3);
    cr_cmp_s(ctx, 0, (int32_t)R(30), (int32_t)R(0));
    if (!CR_BIT(ctx, 0)) {
        R(0) = gm_u8(R(29) + 840);
        R(3) = 1;
        LFS(0, R(29) + 1620);
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        STFS(R(29) + AC_POS_Z, 0);
        R(0) = (uint32_t)gm_s16(R(31) + R(0));
        gm_set_u16(R(29) + AC_ANGLE_Y, R(0));
    } else {
        R(3) = 0;
    }
}

/* 0x80AC0080: hitCallback_YoshiHipAttk (vtable WW_VTABLE0 (daEnWanWan_c) + 0x11C) */
static void ww_hitCallback_YoshiHipAttk(GM_CTX) {
    I2_FN(0x80AC0080u);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = gm_u32(R(5) + 4);
    R(12) = gm_u32(R(12) + 600);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC00A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80AC00C0: Normal_VsYoshiHitCheck (vtable WW_VTABLE0 (daEnWanWan_c) + 0xFC) */
static void ww_Normal_VsYoshiHitCheck(GM_CTX) {
    I2_FN(0x80AC00C0u);
    R(6) = 1;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x80AC00ECu, hle_usedForDeterminingStatePress_or_playerCollision);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(29);
        R(4) = R(30);
        R(5) = R(31);
        BL(0x80AC0104u, yoshiCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics_80095C80);
    }
}

/* 0x80AC0120: (by use) calls createEffect, cvtSndObjctPos, startSound */
static void ww_f0120(GM_CTX) {
    I2_FN(0x80AC0120u);
    gptr sp = gm_frame_sp;
    R(5) = WW_RO_5238;
    LFS(4, WW_RO_5330);
    NV_R(30, R(3));
    LFS(1, R(3) + 1604);
    LFS(0, R(3) + 1568);
    FS(1, F(1) - F(4));
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        FS(2, F(0) + F(4));
        LFS(3, R(3) + AC_POS_X);
        LFS(1, WW_RO_533C);
        R(4) = 0x80B10000u;
        STFS(R(3) + AC_POS_Y, 2);
        R(3) = WW_DATA_E2A0;
        LFS(0, WW_RO_5340);
        FS(2, F(2) - F(4));
        STFS(sp + 28, 3);
        R(5) = sp + 28;
        R(7) = sp + 16;
        R(4) = 0;
        STFS(sp + 32, 2);
        R(6) = 0;
        STFS(sp + 36, 1);
        STFS(sp + 16, 0);
        STFS(sp + 20, 0);
        STFS(sp + 24, 0);
        BL(0x80AC01A8u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(D_80429D5C));
        R(4) = R(30) + 172;
        BL(0x80AC01BCu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 455;
        R(6) = 0;
        BL(0x80AC01D0u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x80AC0200: (by use) calls fn_800E9020, CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf, sqrt__Q23EGG7Math_f_Ff */
static void ww_f0200(GM_CTX) {
    I2_FN(0x80AC0200u);
    gptr sp = gm_frame_sp;
    R(4) = 3;
    NV_R(31, WW_RO_5238);
    NV_R(30, R(3));
    NV_R(29, WW_RO_5350);
    R(6) = gm_u32(R(3) + 1624);
    R(0) = rotl32(R(6), 1) & 0xFFFFFFFEu;
    { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(5) = (uint32_t)(v_ >> 31); }
    R(0) = (uint32_t)gm_s16(R(29) + R(0));
    { uint64_t t_ = (uint64_t)(uint32_t)(~R(4)) + (uint32_t)(R(6)) + 1; R(4) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
    R(4) = 0;
    R(0) = (uint32_t)-(int32_t)R(0);
    gm_set_u16(R(3) + 1544, R(0));
    { uint64_t t_ = (uint64_t)(uint32_t)(R(5)) + (uint32_t)(R(4)) + ctx->xer_ca; R(28) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
    R(3) = R(3) + 1640;
    BL(0x80AC026Cu, fn_800E9020);
    R(0) = gm_u32(R(30) + 1624);
    R(3) = sp + 10;
    LFS(0, WW_RO_535C);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = (uint32_t)gm_s16(R(29) + R(0));
    FS(30, F(0) + F(1));
    gm_set_u16(sp + 10, R(0));
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, WW_RO_5360);
    FS(1, F(0) * F(1));
    BL(0x80AC0298u, hle_CosFIdx__Q24nw4r4mathFf);
    R(0) = gm_u32(R(30) + 1624);
    R(3) = sp + 8;
    FU(31) = FU(1);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = (uint32_t)gm_s16(R(29) + R(0));
    gm_set_u16(sp + 8, R(0));
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, WW_RO_5360);
    FS(1, F(0) * F(1));
    BL(0x80AC02C0u, hle_SinFIdx__Q24nw4r4mathFf);
    R(0) = rotl32(R(28), 2) & 0xFFFFFFFCu;
    R(3) = WW_RO_5348;
    LFS(0, R(3) + R(0));
    FS(1, F(30) * F(1));
    LFS(3, R(30) + 1568);
    FS(5, F(31) * F(0));
    LFS(4, R(30) + 1564);
    FS(1, F(3) + F(1));
    LFS(2, R(30) + AC_POS_X);
    LFS(0, R(30) + AC_POS_Y);
    FS(5, F(30) * F(5));
    STFS(sp + 28, 1);
    FS(1, F(1) - F(0));
    FS(3, F(4) + F(5));
    STFS(sp + 20, 1);
    FS(0, F(1) * F(1));
    STFS(sp + 24, 3);
    FS(2, F(3) - F(2));
    STFS(sp + 16, 2);
    FS(1, F(2) * F(2));
    FS(1, F(1) + F(0));
    BL(0x80AC0318u, sqrt__Q23EGG7Math_f_Ff_802BE470);
    LFS(2, sp + 16);
    LFS(0, sp + 20);
    FS(2, F(2) / F(1));
    STFS(R(30) + 1556, 2);
    FS(0, F(0) / F(1));
    STFS(R(30) + 1560, 0);
}

/* 0x80AC0360: (by use) calls sqrt__Q23EGG7Math_f_Ff */
static void ww_f0360(GM_CTX) {
    I2_FN(0x80AC0360u);
    gptr sp = gm_frame_sp;
    LFS(3, R(3) + 1580);
    LFS(2, R(3) + 1576);
    LFS(1, R(3) + 1568);
    LFS(0, R(3) + 1564);
    FS(6, F(3) - F(1));
    LFS(4, R(3) + 1584);
    FS(5, F(2) - F(0));
    STFS(sp + 16, 2);
    FS(0, F(6) * F(6));
    STFS(sp + 20, 3);
    FS(1, F(5) * F(5));
    STFS(sp + 24, 4);
    FS(1, F(1) + F(0));
    STFS(sp + 8, 5);
    STFS(sp + 12, 6);
    BL(0x80AC03ACu, sqrt__Q23EGG7Math_f_Ff_802BE470);
}

/* 0x80AC03C0: vf230 (vtable WW_VTABLE0 (daEnWanWan_c) + 0x230) (the slot's base: vf230) */
static void ww_vf230(GM_CTX) {
    I2_FN(0x80AC03C0u);
    R(5) = 0;
    NV_R(31, 0x80AD0000u);
    LFS(1, WW_RO_5238);
    NV_R(30, 0x80B10000u);
    R(4) = WW_DATA_E298;
    NV_R(29, R(3));
    BL(0x80AC03F4u, hle_fn_3_11DB10);
    LFS(1, WW_RO_5238);
    R(3) = R(29) + 1412;
    BL(0x80AC0400u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(3) = R(29);
    R(4) = WW_DATA_E298;
    R(5) = 0;
    BL(0x80AC0410u, hle_fn_3_11DB80);
    LFS(1, WW_RO_5238);
    R(3) = R(29) + 1472;
    R(4) = 0;
    BL(0x80AC0420u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
}

/* 0x80AC0440: CreateIceActors (vtable WW_VTABLE0 (daEnWanWan_c) + 0x22C) (the slot's base: CreateIceActors) */
static void ww_CreateIceActors(GM_CTX) {
    I2_FN(0x80AC0440u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80AD0000u;
    R(5) = 1;
    R(6) = WW_RO_5238;
    LFS(3, WW_RO_5364);
    R(0) = 0;
    R(4) = sp + 32;
    LFS(0, WW_RO_5368);
    LFS(4, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    R(3) = R(3) + 1156;
    FS(5, F(3) + F(2));
    LFS(2, WW_RO_536C);
    FS(3, F(1) - F(0));
    gm_set_u32(sp + 36, R(0));
    LFS(1, WW_RO_5370);
    gm_set_u32(sp + 40, R(0));
    LFS(0, WW_RO_5238);
    gm_set_u32(sp + 44, R(0));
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
    STFS(sp + 20, 4);
    STFS(sp + 24, 3);
    STFS(sp + 28, 5);
    gm_set_u32(sp + 32, R(0));
    STFS(sp + 36, 4);
    STFS(sp + 40, 3);
    STFS(sp + 44, 5);
    STFS(sp + 8, 2);
    STFS(sp + 12, 2);
    STFS(sp + 16, 1);
    STFS(sp + 48, 2);
    STFS(sp + 52, 2);
    STFS(sp + 56, 1);
    STFS(sp + 60, 0);
    STFS(sp + 64, 0);
    STFS(sp + 68, 0);
    STFS(sp + 72, 0);
    STFS(sp + 76, 0);
    STFS(sp + 80, 0);
    STFS(sp + 84, 0);
    STFS(sp + 88, 0);
    BL(0x80AC0520u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    R(4) = 0x809B0000u;
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x80AC053Cu, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x80AC0560: vf238 (vtable WW_VTABLE0 (daEnWanWan_c) + 0x238) (the slot's base: vf238) */
static void ww_vf238(GM_CTX) {
    I2_FN(0x80AC0560u);
    int skip_80AC05FC = 0;
    NV_R(31, WW_BSS_C208);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80AC0598u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(29) + 1520);
    NV_R(30, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 0);
        R(4) = WW_BSS_C318;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AC05BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) skip_80AC05FC = 1;
    }
    if (!skip_80AC05FC) {
        R(12) = gm_u32(R(29) + 1684);
        R(4) = 0x80370000u;
        R(3) = R(29) + 1684;
        R(12) = gm_u32(R(12) + 24);
        R(4) = D_80371B48;
        ctx->ctr = R(12);
        { ctx->lr = 0x80AC05E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(3) = R(29);
        R(4) = WW_BSS_C318;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AC05F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = 0;
    gm_set_u32(R(29) + 1536, R(0));
    R(3) = R(30);
    R(4) = WW_BSS_C298;
    R(12) = gm_u32(R(30) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC061Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u32(R(29) + 1536, R(0));
        R(4) = 0x80370000u;
        R(3) = R(29) + 1684;
        R(12) = gm_u32(R(29) + 1684);
        R(4) = D_80371B48;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AC0648u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(4) = WW_BSS_C218;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC0660u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80AC0680: vf18 (vtable WW_VTABLE1 + 0x18: a state manager's wrapper - slot 0x8 destroys a dStateMgrBase_c at + 0x18; not an fBase_c's vtable) */
static void ww_sm_vf18(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80AC0690: (by use) 3 virtual / pointer calls */
static void ww_f0690(GM_CTX) {
    I2_FN(0x80AC0690u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80AC06B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80358004;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC06D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u32(R(31) + 1520, R(0));
    } else {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = WW_BSS_C318;
        ctx->ctr = R(12);
        { ctx->lr = 0x80AC0708u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80AC0720: (by use) calls fn_800E9020, sqrt__Q23EGG7Math_f_Ff */
static void ww_f0720(GM_CTX) {
    I2_FN(0x80AC0720u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1640;
    BL(0x80AC0744u, fn_800E9020);
    LFS(3, R(31) + 1576);
    R(3) = 0x80AD0000u;
    LFS(0, R(31) + 1564);
    LFS(2, R(31) + 1580);
    FS(3, F(3) - F(0));
    LFS(0, R(31) + 1568);
    LFS(4, WW_RO_535C);
    FS(0, F(2) - F(0));
    STFS(sp + 8, 3);
    FS(2, F(3) * F(3));
    STFS(sp + 12, 0);
    FS(31, F(4) + F(1));
    FS(0, F(0) * F(0));
    FS(1, F(2) + F(0));
    BL(0x80AC0780u, sqrt__Q23EGG7Math_f_Ff_802BE470);
    R(3) = 0x80AD0000u;
    LFS(4, sp + 8);
    LFS(0, WW_RO_5370);
    LFS(2, sp + 12);
    FS(5, F(0) + F(31));
    LFS(3, R(31) + 1564);
    LFS(0, R(31) + 1568);
    FS(1, F(5) / F(1));
    FS(4, F(1) * F(4));
    FS(1, F(1) * F(2));
    FS(2, F(3) + F(4));
    FS(0, F(0) + F(1));
    STFS(R(31) + AC_POS_X, 2);
    STFS(R(31) + AC_POS_Y, 0);
}

/* 0x80AC07E0: vf8C (vtable WW_VTABLE0 (daEnWanWan_c) + 0x8C) (the slot's base: vf8C) */
static void ww_vf8C(GM_CTX) {
    I2_FN(0x80AC07E0u);
    NV_R(31, WW_RO_5238);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 164);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC0818u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(29) + AC_POS_Y);
    R(3) = R(29);
    LFS(0, WW_RO_5374);
    FS(0, F(1) + F(0));
    STFS(R(29) + AC_POS_Y, 0);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 156);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC083Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC0850u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u8(R(3) + 0);
    R(4) = 0x80B20000u;
    R(6) = 16;
    LFS(2, WW_RO_5330);
    R(3) = (uint32_t)(int8_t)R(3);
    R(0) = 0;
    R(3) = rotl32(R(3), 1) & 0xFFFFFFFEu;
    R(5) = WW_RO_5264;
    R(3) = R(29) + R(3);
    LFS(0, WW_RO_5320);
    gm_set_u16(R(3) + 1284, R(6));
    R(3) = R(29);
    R(4) = WW_BSS_C394;
    LFS(1, R(30) + AC_POS_Y);
    FS(1, F(2) + F(1));
    gm_set_u16(R(29) + AC_ANGLE_X, R(0));
    STFS(R(29) + 1532, 1);
    R(0) = gm_u8(R(30) + 840);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    STFS(R(29) + AC_SCALE_X, 0);
    R(0) = (uint32_t)gm_s16(R(5) + R(0));
    gm_set_u16(R(29) + AC_ANGLE_Y, R(0));
    STFS(R(29) + AC_SCALE_Y, 0);
    STFS(R(29) + AC_SCALE_Z, 0);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC08C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80AC08E0: (by use) calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf */
static void ww_f08E0(GM_CTX) {
    I2_FN(0x80AC08E0u);
    gptr sp = gm_frame_sp;
    FU(31) = FU(1);
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x80AC090Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(6) = R(31);
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    BL(0x80AC0924u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FU(1) = FU(31);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x80AC0934u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
}

/* 0x80AC0950: (by use) calls GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexPat_cFv; 1 virtual / pointer call */
static void ww_f0950(GM_CTX) {
    I2_FN(0x80AC0950u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x80AC0974u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(30) + 1468, R(3));
    R(7) = R(31);
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1472;
    R(6) = 0;
    BL(0x80AC0994u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1472;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC09ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80AC09D0: (by use) calls CalculateDistanceFromActorsNextPosToFurthestPlayer */
static void ww_f09D0(GM_CTX) {
    I2_FN(0x80AC09D0u);
    gptr sp = gm_frame_sp;
    int skip_80AC0A5C = 0;
    R(4) = sp + 8;
    NV_R(31, R(3));
    BL(0x80AC09ECu, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(5) = 0;
    if (!CR_BIT(ctx, 2)) {
        LFS(2, R(3) + AC_POS_Y);
        R(4) = 0x80AD0000u;
        LFS(1, R(31) + 1568);
        R(5) = 0;
        LFS(0, WW_RO_5378);
        FS(1, F(2) - F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            R(4) = 0x80AD0000u;
            LFS(0, WW_RO_537C);
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(5) = 1;
                skip_80AC0A5C = 1;
            }
        }
        if (!skip_80AC0A5C) {
            R(4) = 0x80AD0000u;
            LFS(0, WW_RO_537C);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                R(4) = gm_u32(R(31) + 1632);
                R(5) = 2;
                { uint32_t a_ = R(4); R(0) = a_ + 0x1u; ctx->xer_ca = R(0) < a_; }
                CR0(ctx, R(0));
                gm_set_u32(R(31) + 1632, R(0));
                if (CR_BIT(ctx, 1)) {
                    R(5) = 1;
                }
            }
        }
        LFS(1, R(3) + AC_POS_X);
        LFS(0, R(31) + 1564);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(5); R(5) = 0x5u - a_; ctx->xer_ca = 0x5u >= a_; }
        }
    }
    R(3) = R(5);
}

/* 0x80AC0A90: initializeState_DieFall (vtable WW_VTABLE0 (daEnWanWan_c) + 0x178) */
static void ww_initializeState_DieFall(GM_CTX) {
    I2_FN(0x80AC0A90u);
    R(5) = 0;
    NV_R(31, 0x80B10000u);
    R(4) = WW_DATA_E298;
    NV_R(30, WW_RO_5238);
    NV_R(29, R(3));
    LFS(1, WW_RO_5238);
    BL(0x80AC0AC8u, hle_fn_3_11DB10);
    R(3) = R(29);
    R(4) = WW_DATA_E298;
    R(5) = 0;
    BL(0x80AC0AD8u, hle_fn_3_11DB80);
    R(3) = R(29);
    BL(0x80AC0AE0u, hle_dieFall_Begin__5dEn_cFv);
    R(12) = gm_u32(R(29) + 1684);
    R(4) = 0x80370000u;
    R(3) = R(29) + 1684;
    R(12) = gm_u32(R(12) + 24);
    R(4) = D_80371C08;
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC0AFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(29) + 840);
    R(4) = 0;
    LFS(1, R(29) + AC_SPEED_Y);
    R(3) = WW_RO_5264;
    LFS(0, WW_RO_5380);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = (uint32_t)gm_s16(R(3) + R(0));
    FS(0, F(1) * F(0));
    gm_set_u32(R(29) + 1516, R(4));
    gm_set_u16(R(29) + AC_ANGLE_Y, R(0));
    STFS(R(29) + AC_SPEED_Y, 0);
}

/* 0x80AC0B50: finalizeState_DieFall (vtable WW_VTABLE0 (daEnWanWan_c) + 0x180) */
static void ww_finalizeState_DieFall(GM_CTX) {
    hle_dieFumi_End__5dEn_cFv(ctx, base); return;
}

/* 0x80AC0B60: executeState_DieFall (vtable WW_VTABLE0 (daEnWanWan_c) + 0x17C) */
static void ww_executeState_DieFall(GM_CTX) {
    I2_FN(0x80AC0B60u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80AC0B88u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 1;
    gm_set_u8(R(31) + 1114, R(0));
    R(3) = R(31);
    BL(0x80AC0B98u, dieFall_Execute__5dEn_cFv_800A1830);
}

/* 0x80AC0BB0: initializeState_Walk (daEnWanWan_c::StateID_Walk) */
static void ww_initializeState_Walk(GM_CTX) {
    I2_FN(0x80AC0BB0u);
    NV_R(30, WW_RO_5238);
    R(4) = WW_RO_5270;
    LFS(0, WW_RO_5238);
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 840);
    STFS(R(3) + AC_SPEED_Y, 0);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(1, R(4) + R(0));
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + AC_SPEED_Z, 0);
    { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC0C04u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = WW_BSS_C2D8;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC0C1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 60;
        BL(0x80AC0C2Cu, rndInt__8dGameComFUl_800B2EE0);
        R(0) = R(3) + 120;
        gm_set_u32(R(29) + 1548, R(0));
    } else {
        NV_R(31, 0x80B10000u);
        LFS(1, WW_RO_5238);
        R(3) = R(29);
        R(5) = 0;
        R(4) = WW_DATA_E298;
        BL(0x80AC0C50u, hle_fn_3_11DB10);
        R(3) = R(29);
        R(4) = WW_DATA_E298;
        R(5) = 0;
        BL(0x80AC0C60u, hle_fn_3_11DB80);
        R(0) = 20;
        gm_set_u32(R(29) + 1548, R(0));
    }
    R(4) = gm_u8(R(29) + 840);
    R(0) = 0;
    LFS(0, WW_RO_5384);
    R(3) = WW_RO_5270;
    R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    STFS(R(29) + 284, 0);
    LFS(0, R(3) + R(4));
    STFS(R(29) + 244, 0);
    gm_set_u32(R(29) + 1524, R(0));
}

/* 0x80AC0CB0: finalizeState_Walk (daEnWanWan_c::StateID_Walk) */
static void ww_finalizeState_Walk(GM_CTX) {
}

/* 0x80AC0CC0: executeState_Walk (daEnWanWan_c::StateID_Walk) */
static void ww_executeState_Walk(GM_CTX) {
    I2_FN(0x80AC0CC0u);
    gptr sp = gm_frame_sp;
    NV_R(30, WW_RO_5238);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80AC0D00u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 1472);
    R(3) = R(29) + 1472;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC0D14u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x80AC0D1Cu, hle_HandleXSpeed);
    R(3) = R(29);
    BL(0x80AC0D24u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x80AC0D2Cu, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(0) = gm_u32(R(29) + 1524);
    R(4) = WW_RO_5268;
    R(3) = R(29) + 260;
    R(5) = 768;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(4) = (uint32_t)gm_s16(R(4) + R(0));
    BL(0x80AC0D48u, hle_SmoothRotation__FPsss);
    R(3) = R(29) + 256;
    R(4) = 0;
    R(5) = 384;
    BL(0x80AC0D58u, hle_SmoothRotation__FPsss);
    LFS(1, R(29) + AC_SPEED_Y);
    LFS(0, WW_RO_5238);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = R(29);
        BL(0x80AC0D70u, hle_fn_3_11D350);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(29) + 1516);
            NV_R(31, 1);
            R(3) = gm_u32(R(29) + 1524);
            LFS(0, WW_RO_536C);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            R(0) = R(3) ^ 0x1u;
            gm_set_u32(R(29) + 1524, R(0));
            STFS(R(29) + AC_SPEED_Y, 0);
            gm_set_u32(R(29) + 1552, R(31));
            if (!CR_BIT(ctx, 2)) {
                return;
            }
            LFS(1, R(29) + 1576);
            LFS(0, R(29) + 1564);
            R(0) = gm_u8(R(29) + 840);
            LFS(2, R(29) + 1584);
            FS(31, F(1) - F(0));
            LFS(0, R(29) + 1580);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            STFS(sp + 8, 1);
            STFS(sp + 12, 0);
            STFS(sp + 16, 2);
            if (CR_BIT(ctx, 2)) {
                R(3) = R(29) + 1640;
                BL(0x80AC0DD4u, fn_800E9020);
                LFS(0, WW_RO_5388);
                FS(0, F(0) * F(1));
                cr_fcmp(ctx, 0, F(31), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    LFS(1, R(29) + AC_SPEED_X);
                    LFS(0, R(29) + 244);
                    FU(1) = FU(1) ^ 0x8000000000000000ull;
                    R(0) = gm_u8(R(29) + 840);
                    FU(0) = FU(0) ^ 0x8000000000000000ull;
                    gm_set_u32(R(29) + 1516, R(31));
                    R(0) = R(0) ^ 0x1u;
                    gm_set_u8(R(29) + 840, R(0));
                    STFS(R(29) + AC_SPEED_X, 1);
                    STFS(R(29) + 244, 0);
                }
            } else {
                R(3) = R(29) + 1640;
                BL(0x80AC0E1Cu, fn_800E9020);
                LFS(0, WW_RO_538C);
                FS(0, F(0) * F(1));
                cr_fcmp(ctx, 0, F(31), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    LFS(1, R(29) + AC_SPEED_X);
                    LFS(0, R(29) + 244);
                    FU(1) = FU(1) ^ 0x8000000000000000ull;
                    R(0) = gm_u8(R(29) + 840);
                    FU(0) = FU(0) ^ 0x8000000000000000ull;
                    gm_set_u32(R(29) + 1516, R(31));
                    R(0) = R(0) ^ 0x1u;
                    gm_set_u8(R(29) + 840, R(0));
                    STFS(R(29) + AC_SPEED_X, 1);
                    STFS(R(29) + 244, 0);
                }
            }
        }
    }
    R(3) = gm_u32(R(29) + 1548);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 1)) {
        R(0) = R(3) - 1;
        gm_set_u32(R(29) + 1548, R(0));
        return;
    }
    LFS(0, R(29) + 184);
    LFS(3, R(29) + 1564);
    LFS(1, R(29) + AC_POS_X);
    FS(2, F(0) - F(3));
    LFS(0, WW_RO_5238);
    FS(1, F(1) - F(3));
    FS(1, F(2) * F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        STFS(R(29) + AC_POS_X, 3);
        R(4) = 0x80B20000u;
        R(3) = R(29);
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(4) = WW_BSS_C258;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AC0EB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80AC0EE0: initializeState_AttackReady (daEnWanWan_c::StateID_AttackReady) */
static void ww_initializeState_AttackReady(GM_CTX) {
    I2_FN(0x80AC0EE0u);
    NV_R(31, R(3));
    R(3) = R(3) + 1412;
    NV_R(30, WW_RO_5238);
    LFS(1, WW_RO_5374);
    BL(0x80AC0F0Cu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    LFS(1, WW_RO_5238);
    R(3) = R(31) + 1412;
    BL(0x80AC0F18u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, WW_RO_5390);
    R(3) = R(31) + 1472;
    R(4) = 0;
    BL(0x80AC0F28u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(0) = gm_u32(R(31) + 1628);
    R(3) = WW_RO_5278;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = gm_u32(R(3) + R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80AC0F48u, hle_fn_3_11DC00);
        gm_set_u32(R(31) + 1624, R(3));
    } else {
        R(3) = 16;
        BL(0x80AC0F58u, rndInt__8dGameComFUl_800B2EE0);
        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(3) = WW_RO_5298;
        R(0) = gm_u32(R(3) + R(0));
        gm_set_u32(R(31) + 1624, R(0));
    }
    R(3) = R(31);
    BL(0x80AC0F70u, hle_fn_3_11D430);
    R(4) = gm_u32(R(31) + 1624);
    R(3) = 1;
    LFS(0, WW_RO_5238);
    R(0) = 3;
    { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(5) = (uint32_t)(v_ >> 31); }
    R(6) = gm_u32(R(31) + 1628);
    { uint64_t t_ = (uint64_t)(uint32_t)(~R(0)) + (uint32_t)(R(4)) + 1; R(0) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
    R(4) = 0;
    { uint64_t t_ = (uint64_t)(uint32_t)(R(5)) + (uint32_t)(R(4)) + ctx->xer_ca; R(4) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
    R(0) = gm_u8(R(31) + 840);
    R(5) = R(6) + 1;
    gm_set_u32(R(31) + 1552, R(3));
    R(5) = R(5) & 0x7u;
    cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(0));
    gm_set_u32(R(31) + 1628, R(5));
    STFS(R(31) + AC_SPEED_X, 0);
    if (!CR_BIT(ctx, 2)) {
        gm_set_u8(R(31) + 840, R(4));
        gm_set_u32(R(31) + 1516, R(3));
        gm_set_u32(R(31) + 864, R(3));
    } else {
        R(0) = 2;
        gm_set_u32(R(31) + 864, R(0));
    }
}

/* 0x80AC0FF0: finalizeState_AttackReady (daEnWanWan_c::StateID_AttackReady) */
static void ww_finalizeState_AttackReady(GM_CTX) {
}

/* 0x80AC1000: executeState_AttackReady (daEnWanWan_c::StateID_AttackReady) */
static void ww_executeState_AttackReady(GM_CTX) {
    I2_FN(0x80AC1000u);
    int skip_80AC1070 = 0;
    int skip_80AC10B4 = 0;
    NV_R(31, WW_RO_5238);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 864);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 1516);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = 2;
            gm_set_u32(R(3) + 864, R(0));
        }
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
            if (CR_BIT(ctx, 2)) skip_80AC1070 = 1;
            if (!skip_80AC1070) {
                skip_80AC10B4 = 1;
            }
        }
        if (!skip_80AC1070 && !skip_80AC10B4) {
            LFS(0, WW_RO_5238);
            R(4) = 60;
            R(0) = 3;
            STFS(R(3) + AC_SPEED_X, 0);
            gm_set_u16(R(3) + 1280, R(4));
            gm_set_u32(R(3) + 864, R(0));
        }
        if (!skip_80AC10B4) {
            R(4) = (uint32_t)gm_s16(R(3) + 1544);
            R(5) = 384;
            R(3) = R(3) + 256;
            BL(0x80AC1080u, hle_SmoothRotation__FPsss);
            R(0) = gm_u16(R(30) + 1280);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(30) + FB_VTABLE);
                    R(4) = 0x80B20000u;
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = WW_BSS_C298;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80AC10B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    return;
                }
            }
        }
    }
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC10C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1472);
    R(3) = R(30) + 1472;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC10DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80AC10E4u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80AC10ECu, hle_UpdateObjectPosBasedOnSpeedValues_real);
    LFS(1, R(30) + AC_SPEED_Y);
    LFS(0, WW_RO_5238);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = R(30);
        BL(0x80AC1104u, hle_fn_3_11D350);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(30) + 1524);
            LFS(0, WW_RO_536C);
            R(0) = R(0) ^ 0x1u;
            STFS(R(30) + AC_SPEED_Y, 0);
            gm_set_u32(R(30) + 1524, R(0));
        }
    }
    R(0) = gm_u32(R(30) + 1524);
    R(4) = WW_RO_5268;
    R(3) = R(30) + 260;
    R(5) = 768;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(4) = (uint32_t)gm_s16(R(4) + R(0));
    BL(0x80AC113Cu, hle_SmoothRotation__FPsss);
}

/* 0x80AC1160: initializeState_Attack (daEnWanWan_c::StateID_Attack) */
static void ww_initializeState_Attack(GM_CTX) {
    I2_FN(0x80AC1160u);
    gptr sp = gm_frame_sp;
    R(5) = 0;
    NV_R(31, 0x80AD0000u);
    LFS(1, WW_RO_5238);
    NV_R(30, 0x80B10000u);
    R(4) = WW_DATA_E2B4;
    NV_R(29, R(3));
    BL(0x80AC1194u, hle_fn_3_11DB10);
    R(3) = R(29);
    R(4) = WW_DATA_E2B4;
    R(5) = 0;
    BL(0x80AC11A4u, hle_fn_3_11DB80);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(30, gm_u32(D_80429D5C));
    R(4) = R(29) + 172;
    BL(0x80AC11B8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = sp + 8;
    R(4) = 454;
    R(6) = 0;
    BL(0x80AC11CCu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    LFS(1, WW_RO_5238);
    R(3) = 0;
    LFS(0, R(29) + 1620);
    R(0) = 1;
    STFS(R(29) + 268, 1);
    gm_set_u16(R(29) + AC_ANGLE_Z, R(3));
    STFS(R(29) + AC_POS_Z, 0);
    gm_set_u32(R(29) + 1552, R(3));
    gm_set_u32(R(29) + 864, R(0));
}

/* 0x80AC1210: finalizeState_Attack (daEnWanWan_c::StateID_Attack) */
static void ww_finalizeState_Attack(GM_CTX) {
}

/* 0x80AC1220: executeState_Attack (daEnWanWan_c::StateID_Attack) */
static void ww_executeState_Attack(GM_CTX) {
    I2_FN(0x80AC1220u);
    int skip_80AC1338 = 0;
    NV_R(31, WW_RO_5238);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80AC125Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1472);
    R(3) = R(30) + 1472;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC1270u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 864);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (CR_BIT(ctx, 2)) skip_80AC1338 = 1;
        if (!skip_80AC1338) {
            return;
        }
    }
    if (!skip_80AC1338) {
        LFS(2, R(30) + 268);
        LFS(1, WW_RO_5320);
        LFS(0, WW_RO_5364);
        FS(1, F(2) + F(1));
        STFS(R(30) + 268, 1);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            STFS(R(30) + 268, 0);
        }
        LFS(2, R(30) + 268);
        R(3) = R(30);
        LFS(1, R(30) + 1556);
        LFS(0, R(30) + 1560);
        FS(1, F(2) * F(1));
        FS(0, F(2) * F(0));
        STFS(R(30) + AC_SPEED_X, 1);
        STFS(R(30) + AC_SPEED_Y, 0);
        BL(0x80AC12CCu, hle_UpdateObjectPosBasedOnSpeedValues_real);
        R(3) = R(30) + 260;
        R(4) = 0;
        R(5) = 1152;
        BL(0x80AC12DCu, hle_SmoothRotation__FPsss);
        R(3) = R(30) + 1640;
        BL(0x80AC12E4u, fn_800E9020);
        LFS(0, WW_RO_5370);
        R(3) = R(30);
        FS(31, F(0) + F(1));
        BL(0x80AC12F4u, hle_fn_3_11D590);
        cr_fcmp(ctx, 0, F(1), F(31));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(3) = R(30);
        BL(0x80AC1308u, hle_fn_3_11D950);
        R(12) = gm_u32(R(30) + 1684);
        R(4) = 0x80370000u;
        R(3) = R(30) + 1684;
        R(12) = gm_u32(R(12) + 24);
        R(4) = D_80371B88;
        ctx->ctr = R(12);
        { ctx->lr = 0x80AC1324u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 120;
        R(0) = 2;
        gm_set_u16(R(30) + 1280, R(3));
        gm_set_u32(R(30) + 864, R(0));
        return;
    }
    R(0) = gm_u16(R(30) + 1280);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 1684);
        R(4) = 0x80370000u;
        R(3) = R(30) + 1684;
        R(12) = gm_u32(R(12) + 24);
        R(4) = D_80371B48;
        ctx->ctr = R(12);
        { ctx->lr = 0x80AC1360u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = WW_BSS_C2D8;
        ctx->ctr = R(12);
        { ctx->lr = 0x80AC137Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80AC13A0: initializeState_AttackEnd (daEnWanWan_c::StateID_AttackEnd) */
static void ww_initializeState_AttackEnd(GM_CTX) {
    I2_FN(0x80AC13A0u);
    gptr sp = gm_frame_sp;
    R(5) = WW_RO_5308;
    LFS(3, WW_RO_530C);
    NV_R(31, 0x80AD0000u);
    LFS(2, WW_RO_5310);
    NV_R(30, 0x80B10000u);
    LFS(0, WW_RO_5314);
    R(4) = WW_DATA_E298;
    NV_R(29, R(3));
    LFS(1, WW_RO_5238);
    R(5) = 0;
    STFS(sp + 8, 3);
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
    STFS(sp + 20, 0);
    STFS(sp + 24, 2);
    STFS(sp + 28, 3);
    BL(0x80AC1400u, hle_fn_3_11DB10);
    R(3) = R(29);
    R(4) = WW_DATA_E298;
    R(5) = 0;
    BL(0x80AC1410u, hle_fn_3_11DB80);
    R(0) = gm_u8(R(29) + 840);
    R(3) = 0x80430000u;
    LFS(0, WW_RO_5238);
    R(4) = 0x43300000u;
    R(0) = R(0) ^ 0x1u;
    R(3) = D_8042C1A0;
    R(6) = gm_u8(R(3) + R(0));
    R(5) = 0x80AD0000u;
    R(0) = 5;
    gm_set_u32(sp + 32, R(4));
    R(6) = (uint32_t)(int8_t)R(6);
    R(3) = gm_u32(R(29) + 1624);
    R(4) = R(6) ^ 0x80000000u;
    gm_set_u32(sp + 36, R(4));
    R(4) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(3) = sp + 8;
    { uint32_t ea_ = WW_RO_5328; FU(3) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 32; FU(2) = ld64(base, ea_); }
    LFS(1, R(3) + R(4));
    FS(2, F(2) - F(3));
    STFS(R(29) + AC_SPEED_Y, 0);
    STFS(R(29) + AC_SPEED_Z, 0);
    FS(0, F(2) * F(1));
    gm_set_u32(R(29) + 1636, R(0));
    STFS(R(29) + AC_SPEED_X, 0);
}

/* 0x80AC1490: finalizeState_AttackEnd (daEnWanWan_c::StateID_AttackEnd) */
static void ww_finalizeState_AttackEnd(GM_CTX) {
    GM_FN(0x80AC1490u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    LFS(2, R(3) + 1576);
    LFS(0, R(3) + 1564);
    LFS(4, R(3) + 1584);
    FS(1, F(2) - F(0));
    STFS(sp + 8, 2);
    LFS(3, R(3) + 1580);
    LFS(0, WW_RO_5394);
    FU(2) = FU(1) & ~0x8000000000000000ull;
    STFS(sp + 12, 3);
    STFS(sp + 16, 4);
    F(2) = frsp(F(2));
    STFS(R(3) + 1528, 1);
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 0)) {
        R(0) = 2;
        gm_set_u32(R(3) + 1540, R(0));
    } else {
        R(0) = 1;
        gm_set_u32(R(3) + 1540, R(0));
    }
    R(4) = gm_u8(R(3) + 840);
    R(0) = 1;
    gm_set_u32(R(3) + 1516, R(0));
    R(0) = R(4) ^ 0x1u;
    gm_set_u8(R(3) + 840, R(0));
}

/* 0x80AC1500: executeState_AttackEnd (daEnWanWan_c::StateID_AttackEnd) */
static void ww_executeState_AttackEnd(GM_CTX) {
    I2_FN(0x80AC1500u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80AC152Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1472);
    R(3) = R(30) + 1472;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC1540u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80AC1548u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80AC1550u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(30) + 256;
    R(4) = 2048;
    R(5) = 384;
    BL(0x80AC1560u, hle_SmoothRotation__FPsss);
    NV_R(31, 0x80AD0000u);
    LFS(1, R(30) + AC_SPEED_Y);
    LFS(0, WW_RO_5238);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = R(30);
        BL(0x80AC157Cu, hle_fn_3_11D350);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(30) + 1636);
            R(4) = 0x80AD0000u;
            LFS(1, WW_RO_5238);
            { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            LFS(0, WW_RO_5380);
            STFS(R(30) + AC_SPEED_X, 1);
            STFS(R(30) + AC_SPEED_Y, 0);
            gm_set_u32(R(30) + 1636, R(0));
            if (!CR_BIT(ctx, 1)) {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(4) = 0x80B20000u;
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 212);
                R(4) = WW_BSS_C218;
                ctx->ctr = R(12);
                { ctx->lr = 0x80AC15C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x80AC15E0: initializeState_Release (daEnWanWan_c::StateID_Release) */
static void ww_initializeState_Release(GM_CTX) {
    I2_FN(0x80AC15E0u);
    NV_R(30, WW_RO_5238);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80AC1618u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80358004;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC1630u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        NV_R(31, 0x80B10000u);
        LFS(1, WW_RO_5238);
        R(3) = R(29);
        R(5) = 0;
        R(4) = WW_DATA_E2B4;
        BL(0x80AC1650u, hle_fn_3_11DB10);
        R(3) = R(29);
        R(4) = WW_DATA_E2B4;
        R(5) = 0;
        BL(0x80AC1660u, hle_fn_3_11DB80);
        R(0) = (uint32_t)gm_s16(R(29) + AC_ANGLE_Y);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 0)) {
            R(0) = 0;
            gm_set_u8(R(29) + 840, R(0));
        } else {
            R(0) = 1;
            gm_set_u8(R(29) + 840, R(0));
        }
        R(0) = gm_u8(R(29) + 840);
        R(3) = WW_RO_5398;
        LFS(1, WW_RO_5238);
        R(4) = R(29);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(2, WW_RO_5374);
        LFS(3, R(3) + R(0));
        R(3) = R(29) + 492;
        LFS(0, WW_RO_53A0);
        R(5) = WW_RO_52D8;
        STFS(R(29) + AC_SPEED_X, 3);
        R(6) = WW_RO_52E8;
        R(7) = WW_RO_52F8;
        STFS(R(29) + AC_SPEED_Y, 2);
        STFS(R(29) + AC_SPEED_Z, 1);
        STFS(R(29) + 244, 3);
        STFS(R(29) + 248, 0);
        STFS(R(29) + 252, 1);
        BL(0x80AC16CCu, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
        R(0) = 0;
        gm_set_u32(R(29) + 1516, R(0));
        R(4) = 0x80370000u;
        R(3) = R(29) + 1684;
        gm_set_u16(R(29) + AC_ANGLE_Z, R(0));
        R(4) = D_80371BC8;
        R(12) = gm_u32(R(29) + 1684);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AC16F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = 1;
        gm_set_u32(R(29) + 1552, R(0));
        gm_set_u32(R(29) + 864, R(0));
    }
}

/* 0x80AC1720: finalizeState_Release (daEnWanWan_c::StateID_Release) */
static void ww_finalizeState_Release(GM_CTX) {
}

/* 0x80AC1730: executeState_Release (daEnWanWan_c::StateID_Release) */
static void ww_executeState_Release(GM_CTX) {
    I2_FN(0x80AC1730u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, WW_RO_5238);
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80AC1764u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1472);
    R(3) = R(31) + 1472;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC1778u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 256;
    R(4) = 0;
    R(5) = 384;
    BL(0x80AC1788u, hle_SmoothRotation__FPsss);
    R(0) = gm_u8(R(31) + 840);
    R(4) = WW_RO_5264;
    R(3) = R(31) + 258;
    R(5) = 1024;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(4) = (uint32_t)gm_s16(R(4) + R(0));
    BL(0x80AC17A4u, hle_SmoothRotation__FPsss);
    R(3) = R(31);
    BL(0x80AC17ACu, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80AC17B4u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80AC17C0u, checkWall__5dBc_cFPf_8006FA40);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 628);
        R(0) = R(0) & 0x100u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(4) = WW_RO_53A8;
            R(11) = gm_u32(WW_RO_53A8);
            R(10) = gm_u32(WW_RO_53AC);
            R(3) = 1;
            R(9) = gm_u32(WW_RO_53B0);
            R(8) = gm_u32(WW_RO_53B4);
            R(7) = gm_u32(WW_RO_53B8);
            R(6) = gm_u32(WW_RO_53BC);
            R(5) = gm_u32(WW_RO_53C0);
            R(0) = gm_u32(WW_RO_53C4);
            gm_set_u32(sp + 16, R(11));
            R(4) = gm_u8(R(31) + 840);
            gm_set_u32(sp + 44, R(0));
            LFS(3, sp + 16);
            gm_set_u32(sp + 20, R(10));
            R(0) = gm_u8(sp + 45);
            gm_set_u32(sp + 24, R(9));
            LFS(2, sp + 20);
            gm_set_u32(sp + 28, R(8));
            LFS(1, sp + 24);
            LFS(0, sp + 28);
            gm_set_u32(sp + 32, R(7));
            gm_set_u32(sp + 36, R(6));
            gm_set_u32(sp + 40, R(5));
            gm_set_u8(sp + 44, R(4));
            gm_set_u8(R(31) + 1074, R(3));
            STFS(R(31) + 1044, 3);
            STFS(R(31) + 1048, 2);
            STFS(R(31) + 1052, 1);
            STFS(R(31) + 1056, 0);
            gm_set_u32(R(31) + 1060, R(7));
            gm_set_u32(R(31) + 1064, R(6));
            gm_set_u32(R(31) + 1068, R(5));
            gm_set_u8(R(31) + 1072, R(4));
            gm_set_u8(R(31) + 1073, R(0));
            return;
        }
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80AC1870u, checkHead__5dBc_cFUl_8006EF40);
    R(3) = R(31) + 492;
    BL(0x80AC1878u, checkFoot__5dBc_cFv_8006DB30);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 628);
        R(0) = R(0) & 0x400000u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            LFS(0, WW_RO_5374);
            R(5) = 0x80430000u;
            STFS(R(31) + AC_SPEED_Y, 0);
            R(3) = sp + 8;
            R(4) = R(31) + 172;
            NV_R(30, gm_u32(D_80429D5C));
            BL(0x80AC18A8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(30);
            R(5) = sp + 8;
            R(4) = 456;
            R(6) = 0;
            BL(0x80AC18BCu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
        }
    }
}

/* 0x80AC18E0: initializeState_EatOut (vtable WW_VTABLE0 (daEnWanWan_c) + 0x1E4) */
static void ww_initializeState_EatOut(GM_CTX) {
    I2_FN(0x80AC18E0u);
    NV_R(30, WW_RO_5238);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80AC1918u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80358004;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC1930u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        NV_R(31, 0x80B10000u);
        LFS(1, WW_RO_5238);
        R(3) = R(29);
        R(5) = 0;
        R(4) = WW_DATA_E2B4;
        BL(0x80AC1950u, hle_fn_3_11DB10);
        LFS(1, WW_RO_5380);
        R(3) = R(29) + 1412;
        BL(0x80AC195Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
        R(3) = R(29);
        R(4) = WW_DATA_E2B4;
        R(5) = 0;
        BL(0x80AC196Cu, hle_fn_3_11DB80);
        LFS(1, WW_RO_5380);
        R(3) = R(29) + 1472;
        R(4) = 0;
        BL(0x80AC197Cu, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
        R(0) = (uint32_t)gm_s16(R(29) + AC_ANGLE_Y);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 0)) {
            R(0) = 0;
            gm_set_u8(R(29) + 840, R(0));
        } else {
            R(0) = 1;
            gm_set_u8(R(29) + 840, R(0));
        }
        R(0) = gm_u8(R(29) + 840);
        R(3) = WW_RO_53C8;
        LFS(1, WW_RO_5238);
        R(4) = R(29);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(2, WW_RO_5374);
        LFS(3, R(3) + R(0));
        R(3) = R(29) + 492;
        LFS(0, WW_RO_53A0);
        R(5) = WW_RO_52D8;
        STFS(R(29) + AC_SPEED_X, 3);
        R(6) = WW_RO_52E8;
        R(7) = WW_RO_52F8;
        STFS(R(29) + AC_SPEED_Y, 2);
        STFS(R(29) + AC_SPEED_Z, 1);
        STFS(R(29) + 244, 3);
        STFS(R(29) + 248, 0);
        STFS(R(29) + 252, 1);
        BL(0x80AC19E8u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
        R(0) = 0;
        gm_set_u16(R(29) + AC_ANGLE_Z, R(0));
        gm_set_u32(R(29) + 1516, R(0));
    }
}

/* 0x80AC1A10: finalizeState_EatOut (vtable WW_VTABLE0 (daEnWanWan_c) + 0x1EC) */
static void ww_finalizeState_EatOut(GM_CTX) {
    hle_eatOut_End__5dEn_cFv(ctx, base); return;
}

/* 0x80AC1A20: executeState_EatOut (vtable WW_VTABLE0 (daEnWanWan_c) + 0x1E8) */
static void ww_executeState_EatOut(GM_CTX) {
    I2_FN(0x80AC1A20u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80AC1A48u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1472);
    R(3) = R(31) + 1472;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC1A5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80AC1A64u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80AC1A6Cu, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80AC1A78u, checkWall__5dBc_cFPf_8006FA40);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 628);
        R(0) = R(0) & 0x100u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = 0x80AD0000u;
            { uint32_t ea_ = WW_RO_53D0; R(11) = gm_u32(ea_); R(12) = ea_; }
            gm_set_u32(sp + 16, R(11));
            R(3) = 1;
            R(10) = gm_u32(R(12) + 4);
            R(9) = gm_u32(R(12) + 8);
            R(8) = gm_u32(R(12) + 12);
            R(7) = gm_u32(R(12) + 16);
            R(6) = gm_u32(R(12) + 20);
            R(5) = gm_u32(R(12) + 24);
            R(0) = gm_u32(R(12) + 28);
            gm_set_u32(sp + 44, R(0));
            R(4) = gm_u8(R(31) + 840);
            gm_set_u32(sp + 20, R(10));
            R(0) = gm_u8(sp + 45);
            gm_set_u32(sp + 24, R(9));
            LFS(3, sp + 16);
            gm_set_u32(sp + 28, R(8));
            LFS(2, sp + 20);
            LFS(1, sp + 24);
            LFS(0, sp + 28);
            gm_set_u32(sp + 32, R(7));
            gm_set_u32(sp + 36, R(6));
            gm_set_u32(sp + 40, R(5));
            gm_set_u8(sp + 44, R(4));
            gm_set_u8(R(31) + 1074, R(3));
            STFS(R(31) + 1044, 3);
            STFS(R(31) + 1048, 2);
            STFS(R(31) + 1052, 1);
            STFS(R(31) + 1056, 0);
            gm_set_u32(R(31) + 1060, R(7));
            gm_set_u32(R(31) + 1064, R(6));
            gm_set_u32(R(31) + 1068, R(5));
            gm_set_u8(R(31) + 1072, R(4));
            gm_set_u8(R(31) + 1073, R(0));
            return;
        }
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80AC1B28u, checkHead__5dBc_cFUl_8006EF40);
    R(3) = R(31) + 492;
    BL(0x80AC1B30u, checkFootEnm__5dBc_cFv_80072BC0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 628);
        R(0) = R(0) & 0x400000u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0x80AD0000u;
            R(5) = 0x80430000u;
            LFS(0, WW_RO_5374);
            R(4) = R(31) + 172;
            STFS(R(31) + AC_SPEED_Y, 0);
            R(3) = sp + 8;
            NV_R(31, gm_u32(D_80429D5C));
            BL(0x80AC1B64u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(31);
            R(5) = sp + 8;
            R(4) = 456;
            R(6) = 0;
            BL(0x80AC1B78u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
        }
    }
}

/* 0x80AC1B90: initializeState_DieCrush (daEnWanWan_c::StateID_DieCrush) */
static void ww_initializeState_DieCrush(GM_CTX) {
    I2_FN(0x80AC1B90u);
    gptr sp = gm_frame_sp;
    R(7) = 0x80AD0000u;
    R(5) = 0x80430000u;
    R(7) = WW_RO_5238;
    R(4) = WW_RO_53F0;
    LFS(1, WW_RO_5238);
    LFS(2, WW_RO_5374);
    NV_R(30, R(3));
    LFS(0, WW_RO_53A0);
    R(0) = gm_u8(R(3) + 840);
    STFS(R(3) + AC_SPEED_Y, 2);
    R(6) = R(0) ^ 0x1u;
    R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    gm_set_u8(R(3) + 840, R(6));
    LFS(3, R(4) + R(0));
    R(4) = R(30) + 172;
    STFS(R(3) + AC_SPEED_X, 3);
    STFS(R(3) + AC_SPEED_Z, 1);
    STFS(R(3) + 244, 3);
    STFS(R(3) + 248, 0);
    STFS(R(3) + 252, 1);
    R(3) = sp + 8;
    NV_R(31, gm_u32(D_80429D5C));
    BL(0x80AC1C00u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 456;
    R(6) = 0;
    BL(0x80AC1C14u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    NV_R(31, 0);
    gm_set_u16(R(30) + AC_ANGLE_Z, R(31));
    R(3) = R(30);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC1C30u; ppc_call_indirect(ctx, base, ctx->ctr); }
    gm_set_u32(R(30) + 1516, R(31));
}

/* 0x80AC1C50: finalizeState_DieCrush (daEnWanWan_c::StateID_DieCrush) */
static void ww_finalizeState_DieCrush(GM_CTX) {
}

/* 0x80AC1C60: executeState_DieCrush (daEnWanWan_c::StateID_DieCrush) */
static void ww_executeState_DieCrush(GM_CTX) {
    I2_FN(0x80AC1C60u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80AC1C88u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1472);
    R(3) = R(31) + 1472;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC1C9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80AC1CA4u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80AC1CACu, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(0) = gm_u8(R(31) + 840);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Y);
        R(0) = R(3) + 1024;
        gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
        R(0) = (uint32_t)(int16_t)R(0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 16384);
        if (CR_BIT(ctx, 1)) {
            R(0) = 16384;
            gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
        }
    } else {
        R(3) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Y);
        R(0) = R(3) - 1024;
        gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
        R(0) = (uint32_t)(int16_t)R(0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), -16384);
        if (CR_BIT(ctx, 0)) {
            R(0) = -16384;
            gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
        }
    }
}

/* 0x80AC1D10: vf25C (vtable WW_VTABLE0 (daEnWanWan_c) + 0x25C) (the slot's base: vf25C) */
static void ww_vf25C(GM_CTX) {
}

/* 0x80AC1D20: isQuakeDamage (vtable WW_VTABLE0 (daEnWanWan_c) + 0x150) */
static void ww_isQuakeDamage(GM_CTX) {
    R(3) = gm_u32(R(3) + 1552);
}

/* 0x80AC1D30: eatIn (vtable WW_VTABLE0 (daEnWanWan_c) + 0x80) (the slot's base: eatIn) */
static void ww_eatIn(GM_CTX) {
    I2_FN(0x80AC1D30u);
    NV_R(31, R(3));
    BL(0x80AC1D48u, hle_eatIn__5dEn_cFv);
    R(12) = gm_u32(R(31) + 1684);
    R(4) = 0x80370000u;
    R(3) = R(31) + 1684;
    R(12) = gm_u32(R(12) + 24);
    R(4) = D_80371C08;
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC1D64u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80AC1D80: hitCallback_Fire (vtable WW_VTABLE0 (daEnWanWan_c) + 0x130) */
static void ww_hitCallback_Fire(GM_CTX) {
    I2_FN(0x80AC1D80u);
    BL(0x80AC1D90u, fn_80097E50);
    R(3) = 1;
}

/* 0x80AC1DB0: hitCallback_Slip (vtable WW_VTABLE0 (daEnWanWan_c) + 0x104) */
static void ww_hitCallback_Slip(GM_CTX) {
    R(3) = 0;
}

/* 0x80AC1DC0: hitCallback_Spin (vtable WW_VTABLE0 (daEnWanWan_c) + 0x10C) */
static void ww_hitCallback_Spin(GM_CTX) {
    R(3) = 0;
}

/* 0x80AC1DD0: hitCallback_HipAttk (vtable WW_VTABLE0 (daEnWanWan_c) + 0x118) */
static void ww_hitCallback_HipAttk(GM_CTX) {
    R(3) = 0;
}

/* 0x80AC1DE0: dtor (vtable WW_VTABLE0 (daEnWanWan_c) + 0x48) */
static void ww_dtor(GM_CTX) {
    I2_FN(0x80AC1DE0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(31) = a_ + 0x668u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x80AC1E18u, fn_800E8D30);
            { uint32_t a_ = R(31); R(0) = a_ + 0x2Cu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                if (!CR_BIT(ctx, 2)) {
                    { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                    CR0(ctx, R(3));
                    if (!CR_BIT(ctx, 2)) {
                        R(4) = 0;
                        BL(0x80AC1E34u, hle___dt__15dStateMgrBase_cFv);
                    }
                }
            }
            R(3) = R(31);
            R(4) = -1;
            BL(0x80AC1E40u, __dt__16dHeapAllocator_cFv_80069060);
        }
        R(3) = R(29) + 1472;
        R(4) = -1;
        BL(0x80AC1E4Cu, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80AC1E5Cu, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(29) + 1348;
        R(4) = -1;
        BL(0x80AC1E68u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1316;
        R(4) = -1;
        BL(0x80AC1E74u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x80AC1E80u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80AC1E90u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80AC1EB0: vfC (vtable WW_VTABLE1 + 0xC: a state manager's wrapper - slot 0x8 destroys a dStateMgrBase_c at + 0x18; not an fBase_c's vtable) */
static void ww_sm_vfC(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80AC1EC0: vf10 (vtable WW_VTABLE1 + 0x10: a state manager's wrapper - slot 0x8 destroys a dStateMgrBase_c at + 0x18; not an fBase_c's vtable) */
static void ww_sm_vf10(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80AC1ED0: vf14 (vtable WW_VTABLE1 + 0x14: a state manager's wrapper - slot 0x8 destroys a dStateMgrBase_c at + 0x18; not an fBase_c's vtable) */
static void ww_sm_vf14(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80AC1EE0: vf1C (vtable WW_VTABLE1 + 0x1C: a state manager's wrapper - slot 0x8 destroys a dStateMgrBase_c at + 0x18; not an fBase_c's vtable) */
static void ww_sm_vf1C(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80AC1EF0: vf2C (vtable WW_VTABLE1 + 0x2C: a state manager's wrapper - slot 0x8 destroys a dStateMgrBase_c at + 0x18; not an fBase_c's vtable) */
static void ww_sm_vf2C(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80AC1F00: (by use) 1 virtual / pointer call */
static void ww_f1F00(GM_CTX) {
    I2_FN(0x80AC1F00u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC1F30u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x80AC1F60: (by use) no calls */
static void ww_f1F60(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x80AC1F70: (by use) 1 virtual / pointer call */
static void ww_f1F70(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80AC1F90: (by use) 1 virtual / pointer call */
static void ww_f1F90(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80AC1FB0: (by use) 1 virtual / pointer call */
static void ww_f1FB0(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80AC1FD0: vf20 (vtable WW_VTABLE1 + 0x20: a state manager's wrapper - slot 0x8 destroys a dStateMgrBase_c at + 0x18; not an fBase_c's vtable) */
static void ww_sm_vf20(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80AC1FE0: vf24 (vtable WW_VTABLE1 + 0x24: a state manager's wrapper - slot 0x8 destroys a dStateMgrBase_c at + 0x18; not an fBase_c's vtable) */
static void ww_sm_vf24(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80AC1FF0: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, wanwan_static_init_c1ff0: static initialiser of daEnWanWan_c: the sFStateID_c states (vtable 0x80B0E8BC, functions from 0x80B0E668) Walk 0x80B1C218, AttackReady 0x80B1C258, Attack 0x80B1C298, AttackEnd 0x80B1C2D8, Release 0x80B1C318, DieCrush 0x80B1C358, then the sFStateVirtualID_c EatOut 0x80B1C394 and DieFall 0x80B1C3D4 (vtable 0x80B0E888, bases from fn_3_11F950 / fn_3_11F940), each named (0x80B0E788..) and registered for destruction with 0x80AC26B0) */
static void ww_staticInit(GM_CTX) {
    I2_FN(0x80AC1FF0u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B10000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, WW_PROFILE);
    R(3) = WW_PTMF;
    NV_R(26, gm_u32(WW_PTMF));
    R(6) = WW_PTMF + 12;
    R(5) = WW_PTMF + 24;
    R(12) = gm_u32(WW_PTMF + 4);
    NV_R(28, WW_BSS_C208);
    R(11) = gm_u32(WW_PTMF + 8);
    R(4) = WW_STR_WALK;
    R(10) = gm_u32(WW_PTMF + 12);
    R(3) = WW_BSS_C218;
    R(9) = gm_u32(WW_PTMF + 16);
    R(8) = gm_u32(WW_PTMF + 20);
    R(7) = gm_u32(WW_PTMF + 24);
    R(6) = gm_u32(WW_PTMF + 28);
    R(0) = gm_u32(WW_PTMF + 32);
    gm_set_u32(sp + 260, R(26));
    gm_set_u32(sp + 264, R(12));
    gm_set_u32(sp + 268, R(11));
    gm_set_u32(sp + 272, R(10));
    gm_set_u32(sp + 276, R(9));
    gm_set_u32(sp + 280, R(8));
    gm_set_u32(sp + 284, R(7));
    gm_set_u32(sp + 288, R(6));
    gm_set_u32(sp + 292, R(0));
    BL(0x80AC2074u, hle___ct__12dStateBase_cFPCc);
    NV_R(31, 0x80B10000u);
    R(3) = WW_BSS_C218;
    NV_R(26, gm_u32(sp + 284));
    NV_R(31, WW_DATA_E8BC);
    R(12) = gm_u32(sp + 288);
    NV_R(30, 0x80AC0000u);
    R(11) = gm_u32(sp + 292);
    R(4) = D_80AC2650;
    R(10) = gm_u32(sp + 272);
    R(5) = WW_BSS_C208;
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
    gm_set_u32(WW_BSS_C218, R(31));
    gm_set_u32(WW_BSS_C224, R(26));
    gm_set_u32(WW_BSS_C228, R(12));
    gm_set_u32(WW_BSS_C22C, R(11));
    gm_set_u32(WW_BSS_C230, R(10));
    gm_set_u32(WW_BSS_C234, R(9));
    gm_set_u32(WW_BSS_C238, R(8));
    gm_set_u32(WW_BSS_C23C, R(7));
    gm_set_u32(WW_BSS_C240, R(6));
    gm_set_u32(WW_BSS_C244, R(0));
    BL(0x80AC20DCu, __register_global_object_809A2E40);
    R(3) = WW_PTMF + 36;
    R(6) = WW_PTMF + 48;
    R(5) = WW_PTMF + 60;
    NV_R(26, gm_u32(WW_PTMF + 36));
    R(12) = gm_u32(WW_PTMF + 40);
    R(4) = WW_STR_ATTACKREADY;
    R(11) = gm_u32(WW_PTMF + 44);
    R(3) = WW_BSS_C258;
    R(10) = gm_u32(WW_PTMF + 48);
    R(9) = gm_u32(WW_PTMF + 52);
    R(8) = gm_u32(WW_PTMF + 56);
    R(7) = gm_u32(WW_PTMF + 60);
    R(6) = gm_u32(WW_PTMF + 64);
    R(0) = gm_u32(WW_PTMF + 68);
    gm_set_u32(sp + 224, R(26));
    gm_set_u32(sp + 228, R(12));
    gm_set_u32(sp + 232, R(11));
    gm_set_u32(sp + 236, R(10));
    gm_set_u32(sp + 240, R(9));
    gm_set_u32(sp + 244, R(8));
    gm_set_u32(sp + 248, R(7));
    gm_set_u32(sp + 252, R(6));
    gm_set_u32(sp + 256, R(0));
    BL(0x80AC213Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = WW_BSS_C258;
    NV_R(26, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = D_80AC2650;
    R(11) = gm_u32(sp + 256);
    R(5) = WW_BSS_C248;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(WW_BSS_C258, R(31));
    gm_set_u32(WW_BSS_C264, R(26));
    gm_set_u32(WW_BSS_C268, R(12));
    gm_set_u32(WW_BSS_C26C, R(11));
    gm_set_u32(WW_BSS_C270, R(10));
    gm_set_u32(WW_BSS_C274, R(9));
    gm_set_u32(WW_BSS_C278, R(8));
    gm_set_u32(WW_BSS_C27C, R(7));
    gm_set_u32(WW_BSS_C280, R(6));
    gm_set_u32(WW_BSS_C284, R(0));
    BL(0x80AC2198u, __register_global_object_809A2E40);
    R(3) = WW_PTMF + 72;
    R(6) = WW_PTMF + 84;
    R(5) = WW_PTMF + 96;
    NV_R(26, gm_u32(WW_PTMF + 72));
    R(12) = gm_u32(WW_PTMF + 76);
    R(4) = WW_STR_ATTACK;
    R(11) = gm_u32(WW_PTMF + 80);
    R(3) = WW_BSS_C298;
    R(10) = gm_u32(WW_PTMF + 84);
    R(9) = gm_u32(WW_PTMF + 88);
    R(8) = gm_u32(WW_PTMF + 92);
    R(7) = gm_u32(WW_PTMF + 96);
    R(6) = gm_u32(WW_PTMF + 100);
    R(0) = gm_u32(WW_PTMF + 104);
    gm_set_u32(sp + 188, R(26));
    gm_set_u32(sp + 192, R(12));
    gm_set_u32(sp + 196, R(11));
    gm_set_u32(sp + 200, R(10));
    gm_set_u32(sp + 204, R(9));
    gm_set_u32(sp + 208, R(8));
    gm_set_u32(sp + 212, R(7));
    gm_set_u32(sp + 216, R(6));
    gm_set_u32(sp + 220, R(0));
    BL(0x80AC21F8u, hle___ct__12dStateBase_cFPCc);
    R(3) = WW_BSS_C298;
    NV_R(26, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = D_80AC2650;
    R(11) = gm_u32(sp + 220);
    R(5) = WW_BSS_C288;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(WW_BSS_C298, R(31));
    gm_set_u32(WW_BSS_C2A4, R(26));
    gm_set_u32(WW_BSS_C2A8, R(12));
    gm_set_u32(WW_BSS_C2AC, R(11));
    gm_set_u32(WW_BSS_C2B0, R(10));
    gm_set_u32(WW_BSS_C2B4, R(9));
    gm_set_u32(WW_BSS_C2B8, R(8));
    gm_set_u32(WW_BSS_C2BC, R(7));
    gm_set_u32(WW_BSS_C2C0, R(6));
    gm_set_u32(WW_BSS_C2C4, R(0));
    BL(0x80AC2254u, __register_global_object_809A2E40);
    R(3) = WW_PTMF + 108;
    R(6) = WW_PTMF + 120;
    R(5) = WW_PTMF + 132;
    NV_R(26, gm_u32(WW_PTMF + 108));
    R(12) = gm_u32(WW_PTMF + 112);
    R(4) = WW_STR_ATTACKEND;
    R(11) = gm_u32(WW_PTMF + 116);
    R(3) = WW_BSS_C2D8;
    R(10) = gm_u32(WW_PTMF + 120);
    R(9) = gm_u32(WW_PTMF + 124);
    R(8) = gm_u32(WW_PTMF + 128);
    R(7) = gm_u32(WW_PTMF + 132);
    R(6) = gm_u32(WW_PTMF + 136);
    R(0) = gm_u32(WW_PTMF + 140);
    gm_set_u32(sp + 152, R(26));
    gm_set_u32(sp + 156, R(12));
    gm_set_u32(sp + 160, R(11));
    gm_set_u32(sp + 164, R(10));
    gm_set_u32(sp + 168, R(9));
    gm_set_u32(sp + 172, R(8));
    gm_set_u32(sp + 176, R(7));
    gm_set_u32(sp + 180, R(6));
    gm_set_u32(sp + 184, R(0));
    BL(0x80AC22B4u, hle___ct__12dStateBase_cFPCc);
    R(3) = WW_BSS_C2D8;
    NV_R(26, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = D_80AC2650;
    R(11) = gm_u32(sp + 184);
    R(5) = WW_BSS_C2C8;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(WW_BSS_C2D8, R(31));
    gm_set_u32(WW_BSS_C2E4, R(26));
    gm_set_u32(WW_BSS_C2E8, R(12));
    gm_set_u32(WW_BSS_C2EC, R(11));
    gm_set_u32(WW_BSS_C2F0, R(10));
    gm_set_u32(WW_BSS_C2F4, R(9));
    gm_set_u32(WW_BSS_C2F8, R(8));
    gm_set_u32(WW_BSS_C2FC, R(7));
    gm_set_u32(WW_BSS_C300, R(6));
    gm_set_u32(WW_BSS_C304, R(0));
    BL(0x80AC2310u, __register_global_object_809A2E40);
    R(3) = WW_PTMF + 144;
    R(6) = WW_PTMF + 156;
    R(5) = WW_PTMF + 168;
    NV_R(26, gm_u32(WW_PTMF + 144));
    R(12) = gm_u32(WW_PTMF + 148);
    R(4) = WW_STR_RELEASE;
    R(11) = gm_u32(WW_PTMF + 152);
    R(3) = WW_BSS_C318;
    R(10) = gm_u32(WW_PTMF + 156);
    R(9) = gm_u32(WW_PTMF + 160);
    R(8) = gm_u32(WW_PTMF + 164);
    R(7) = gm_u32(WW_PTMF + 168);
    R(6) = gm_u32(WW_PTMF + 172);
    R(0) = gm_u32(WW_PTMF + 176);
    gm_set_u32(sp + 116, R(26));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80AC2370u, hle___ct__12dStateBase_cFPCc);
    R(3) = WW_BSS_C318;
    NV_R(26, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = D_80AC2650;
    R(11) = gm_u32(sp + 148);
    R(5) = WW_BSS_C308;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(WW_BSS_C318, R(31));
    gm_set_u32(WW_BSS_C324, R(26));
    gm_set_u32(WW_BSS_C328, R(12));
    gm_set_u32(WW_BSS_C32C, R(11));
    gm_set_u32(WW_BSS_C330, R(10));
    gm_set_u32(WW_BSS_C334, R(9));
    gm_set_u32(WW_BSS_C338, R(8));
    gm_set_u32(WW_BSS_C33C, R(7));
    gm_set_u32(WW_BSS_C340, R(6));
    gm_set_u32(WW_BSS_C344, R(0));
    BL(0x80AC23CCu, __register_global_object_809A2E40);
    R(3) = WW_PTMF + 180;
    R(6) = WW_PTMF + 192;
    R(5) = WW_PTMF + 204;
    NV_R(26, gm_u32(WW_PTMF + 180));
    R(12) = gm_u32(WW_PTMF + 184);
    R(4) = WW_STR_DIECRUSH;
    R(11) = gm_u32(WW_PTMF + 188);
    R(3) = WW_BSS_C358;
    R(10) = gm_u32(WW_PTMF + 192);
    R(9) = gm_u32(WW_PTMF + 196);
    R(8) = gm_u32(WW_PTMF + 200);
    R(7) = gm_u32(WW_PTMF + 204);
    R(6) = gm_u32(WW_PTMF + 208);
    R(0) = gm_u32(WW_PTMF + 212);
    gm_set_u32(sp + 80, R(26));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80AC242Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = WW_BSS_C358;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = D_80AC2650;
    R(11) = gm_u32(sp + 112);
    R(5) = WW_BSS_C348;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(WW_BSS_C358, R(31));
    gm_set_u32(WW_BSS_C364, R(26));
    gm_set_u32(WW_BSS_C368, R(12));
    gm_set_u32(WW_BSS_C36C, R(11));
    gm_set_u32(WW_BSS_C370, R(10));
    gm_set_u32(WW_BSS_C374, R(9));
    gm_set_u32(WW_BSS_C378, R(8));
    gm_set_u32(WW_BSS_C37C, R(7));
    gm_set_u32(WW_BSS_C380, R(6));
    gm_set_u32(WW_BSS_C384, R(0));
    BL(0x80AC2488u, __register_global_object_809A2E40);
    R(5) = WW_DATA_E740;
    R(4) = WW_DATA_E74C;
    R(3) = WW_DATA_E758;
    R(11) = gm_u32(WW_DATA_E740);
    R(10) = gm_u32(WW_DATA_E744);
    NV_R(27, WW_STR_EATOUT);
    R(9) = gm_u32(WW_DATA_E748);
    R(8) = gm_u32(WW_DATA_E74C);
    R(7) = gm_u32(WW_DATA_E750);
    R(6) = gm_u32(WW_DATA_E754);
    R(5) = gm_u32(WW_DATA_E758);
    R(4) = gm_u32(WW_DATA_E75C);
    R(0) = gm_u32(WW_DATA_E760);
    gm_set_u32(sp + 44, R(11));
    gm_set_u32(sp + 48, R(10));
    gm_set_u32(sp + 52, R(9));
    gm_set_u32(sp + 56, R(8));
    gm_set_u32(sp + 60, R(7));
    gm_set_u32(sp + 64, R(6));
    gm_set_u32(sp + 68, R(5));
    gm_set_u32(sp + 72, R(4));
    gm_set_u32(sp + 76, R(0));
    BL(0x80AC24E4u, hle_fn_3_11F950);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = WW_BSS_C394;
    BL(0x80AC24F4u, hle___ct__12dStateBase_cFPCc);
    R(3) = WW_BSS_C394;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    NV_R(30, 0x80B10000u);
    R(11) = gm_u32(sp + 76);
    NV_R(30, WW_DATA_E888);
    R(10) = gm_u32(sp + 56);
    NV_R(31, 0x80AC0000u);
    R(9) = gm_u32(sp + 60);
    R(4) = D_80AC26B0;
    R(8) = gm_u32(sp + 64);
    R(5) = WW_BSS_C388;
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(WW_BSS_C3A0, R(27));
    gm_set_u32(WW_BSS_C3A4, R(12));
    gm_set_u32(WW_BSS_C3A8, R(11));
    gm_set_u32(WW_BSS_C3AC, R(10));
    gm_set_u32(WW_BSS_C3B0, R(9));
    gm_set_u32(WW_BSS_C3B4, R(8));
    gm_set_u32(WW_BSS_C3B8, R(7));
    gm_set_u32(WW_BSS_C3BC, R(6));
    gm_set_u32(WW_BSS_C3C0, R(0));
    gm_set_u32(WW_BSS_C394, R(30));
    gm_set_u32(WW_BSS_C3C4, R(26));
    BL(0x80AC2560u, __register_global_object_809A2E40);
    R(5) = WW_DATA_E764;
    R(4) = WW_DATA_E770;
    R(3) = WW_DATA_E77C;
    R(11) = gm_u32(WW_DATA_E764);
    R(10) = gm_u32(WW_DATA_E768);
    NV_R(27, WW_STR_DIEFALL);
    R(9) = gm_u32(WW_DATA_E76C);
    R(8) = gm_u32(WW_DATA_E770);
    R(7) = gm_u32(WW_DATA_E774);
    R(6) = gm_u32(WW_DATA_E778);
    R(5) = gm_u32(WW_DATA_E77C);
    R(4) = gm_u32(WW_DATA_E780);
    R(0) = gm_u32(WW_DATA_E784);
    gm_set_u32(sp + 8, R(11));
    gm_set_u32(sp + 12, R(10));
    gm_set_u32(sp + 16, R(9));
    gm_set_u32(sp + 20, R(8));
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    gm_set_u32(sp + 36, R(4));
    gm_set_u32(sp + 40, R(0));
    BL(0x80AC25BCu, hle_fn_3_11F940);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = WW_BSS_C3D4;
    BL(0x80AC25CCu, hle___ct__12dStateBase_cFPCc);
    R(3) = WW_BSS_C3D4;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = D_80AC26B0;
    R(11) = gm_u32(sp + 40);
    R(5) = WW_BSS_C3C8;
    R(10) = gm_u32(sp + 20);
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(WW_BSS_C3E0, R(27));
    gm_set_u32(WW_BSS_C3E4, R(12));
    gm_set_u32(WW_BSS_C3E8, R(11));
    gm_set_u32(WW_BSS_C3EC, R(10));
    gm_set_u32(WW_BSS_C3F0, R(9));
    gm_set_u32(WW_BSS_C3F4, R(8));
    gm_set_u32(WW_BSS_C3F8, R(7));
    gm_set_u32(WW_BSS_C3FC, R(6));
    gm_set_u32(WW_BSS_C400, R(0));
    gm_set_u32(WW_BSS_C3D4, R(30));
    gm_set_u32(WW_BSS_C404, R(29));
    BL(0x80AC262Cu, __register_global_object_809A2E40);
    R(11) = sp + 320;
}

/* 0x80AC2710: a state's base StateID (sFStateVirtualID_c: returns StateID_DieFall__5dEn_c, 0x80357BF4) - (gm_en_enemies.c, wanwan_base_state_diefall_c2710: returns dEn_c::StateID_DieFall 0x80357BF4, the base of daEnWanWan_c::StateID_DieFall) */
static void ww_superID_DieFall(GM_CTX) {
    R(3) = D_80357BF4;
}

/* 0x80AC2720: a state's base StateID (sFStateVirtualID_c: returns lbl_80358104, 0x80358104) - (gm_en_enemies.c, wanwan_base_state_eatout_c2720: returns the state at 0x80358104, the base of daEnWanWan_c::StateID_EatOut) */
static void ww_superID_EatOut(GM_CTX) {
    R(3) = D_80358104;
}

/* ================================================================== daEnWanPile_c (wwp, linked 0x80AC2A10-0x80AC36BF) */

/* 0x80AC2A10: the profile's build (EN_WANWAN_PILE): new daEnWanPile_c, its constructor inlined */
static void wwp_build(GM_CTX) {
    I2_FN(0x80AC2A10u);
    R(3) = 1632;
    BL(0x80AC2A2Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80AC2A3Cu, hle___ct__5dEn_cFv);
        R(4) = 0x80B10000u;
        R(3) = R(30) + 1316;
        R(4) = WWP_VTABLE;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80AC2A50u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80AC2A60u, hle_fn_8016A2F0);
        R(3) = R(30) + 1360;
        BL(0x80AC2A68u, hle_fn_8016A2F0);
        R(0) = 3;
        gm_set_u32(R(30) + 1384, R(0));
        R(3) = R(30) + 1388;
        BL(0x80AC2A78u, hle___ct__9dBg_ctr_cFv);
        gm_set_u32(R(30) + 1616, R(31));
        gm_set_u32(R(30) + 1620, R(31));
    }
    R(3) = R(30);
}

/* 0x80AC2AA0: create (vtable + 0x8) */
static void wwp_create(GM_CTX) {
    I2_FN(0x80AC2AA0u);
    gptr sp = gm_frame_sp;
    NV_R(31, WWP_RO_5408);
    NV_R(30, R(3));
    BL(0x80AC2AC4u, hle_fn_3_11FE40);
    R(3) = R(30);
    BL(0x80AC2ACCu, hle_fn_3_11FF20);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x80AC2ADCu, hle_Delete__7fBase_cFv);
        R(3) = 0;
    } else {
        R(0) = gm_u32(R(3) + 0);
        R(11) = 0x80430000u;
        LFS(5, WWP_RO_5414);
        R(10) = 0x80430000u;
        LFS(3, R(30) + AC_POS_X);
        R(5) = 0x80AC0000u;
        LFS(2, R(30) + AC_POS_Y);
        R(4) = R(30);
        LFS(12, R(30) + AC_POS_Y);
        R(5) = D_80AC2FE0;
        STFS(R(30) + 1372, 3);
        R(6) = 0;
        LFS(11, R(30) + AC_POS_X);
        R(7) = 0;
        STFS(R(30) + 1376, 2);
        R(8) = 3;
        LFS(10, WWP_RO_5418);
        R(9) = 0;
        LFS(8, D_8042BB0C);
        R(10) = 0;
        gm_set_u32(R(30) + 1620, R(0));
        LFS(1, WWP_RO_5420);
        LFS(0, D_8042BB08);
        STFS(R(30) + AC_POS_Z, 5);
        FS(7, F(1) + F(0));
        LFS(4, WWP_RO_5424);
        STFS(R(30) + 1380, 5);
        LFS(9, WWP_RO_541C);
        STFS(R(3) + 1564, 11);
        LFS(6, WWP_RO_5428);
        STFS(R(3) + 1568, 12);
        LFS(5, WWP_RO_542C);
        STFS(R(3) + 1572, 10);
        R(3) = R(30) + 1388;
        LFS(0, WWP_RO_5430);
        LFS(1, WWP_RO_5434);
        LFS(2, WWP_RO_5438);
        STFS(sp + 24, 11);
        LFS(3, WWP_RO_543C);
        STFS(sp + 28, 12);
        STFS(sp + 32, 10);
        STFS(R(30) + AC_SCALE_X, 9);
        STFS(R(30) + AC_SCALE_Y, 9);
        STFS(R(30) + AC_SCALE_Z, 9);
        STFS(sp + 8, 8);
        STFS(sp + 12, 8);
        STFS(sp + 16, 7);
        STFS(sp + 20, 7);
        STFS(R(30) + 800, 4);
        STFS(R(30) + 804, 6);
        STFS(R(30) + 792, 5);
        STFS(R(30) + 796, 0);
        STFS(R(30) + 824, 8);
        STFS(R(30) + 828, 8);
        STFS(R(30) + 832, 7);
        STFS(R(30) + 836, 7);
        BL(0x80AC2BC8u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
        R(0) = 1;
        gm_set_u32(R(30) + 1596, R(0));
        R(3) = R(30) + 1388;
        BL(0x80AC2BD8u, hle_entry__9dBg_ctr_cFv);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = WWP_BSS_C418;
        ctx->ctr = R(12);
        { ctx->lr = 0x80AC2BF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x80AC2C10: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub, adjustFrmHeap */
static void wwp_f2C10(GM_CTX) {
    I2_FN(0x80AC2C10u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, WWP_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80AC2C4Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = WWP_DATA_E8FC;
    R(3) = gm_u32(D_8042A038);
    R(4) = WWP_DATA_E910;
    R(3) = R(3) + 4;
    BL(0x80AC2C64u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(4) = WWP_DATA_E918;
    BL(0x80AC2C74u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(30) + 1348;
    R(4) = sp + 12;
    R(5) = R(30) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80AC2C94u, hle_fn_8016A3A0);
    R(3) = R(30) + 1348;
    BL(0x80AC2C9Cu, hle_sub_80064BD0);
    R(3) = R(30) + 1344;
    R(4) = WWP_DATA_E924;
    BL(0x80AC2CA8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1360;
    R(4) = sp + 8;
    R(5) = R(30) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80AC2CC8u, hle_fn_8016A3A0);
    R(3) = R(30) + 1360;
    BL(0x80AC2CD0u, hle_sub_80064BD0);
    R(3) = R(30) + 1316;
    BL(0x80AC2CD8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80AC2CF0: (by use) calls dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, create */
static void wwp_f2CF0(GM_CTX) {
    I2_FN(0x80AC2CF0u);
    gptr sp = gm_frame_sp;
    R(4) = R(3) + 172;
    NV_R(31, WWP_RO_5408);
    NV_R(30, R(3));
    LFS(1, WWP_RO_5448);
    LFS(0, R(3) + AC_POS_Y);
    FS(31, F(1) + F(0));
    BL(0x80AC2D2Cu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(3) = WWP_RO_5440;
    LFS(2, R(30) + AC_POS_X);
    R(5) = sp + 8;
    LFS(1, R(3) + R(0));
    R(3) = 189;
    LFS(0, WWP_RO_5418);
    R(4) = 0;
    FS(1, F(2) + F(1));
    STFS(sp + 12, 31);
    R(6) = 0;
    R(7) = 0;
    STFS(sp + 8, 1);
    STFS(sp + 16, 0);
    BL(0x80AC2D68u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
}

/* 0x80AC2D90: execute (vtable + 0x20) */
static void wwp_execute(GM_CTX) {
    I2_FN(0x80AC2D90u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80AC2DB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1388;
    BL(0x80AC2DC0u, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x80AC2DC8u, hle_fn_3_1200F0);
    R(3) = R(31);
    R(4) = 0;
    BL(0x80AC2DD4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
}

/* 0x80AC2DF0: draw (vtable + 0x2C) */
static void wwp_draw(GM_CTX) {
    I2_FN(0x80AC2DF0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80AC2E18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1360);
    R(3) = R(31) + 1360;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC2E2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80AC2E50: deleteReady (vtable + 0x38) */
static void wwp_deleteReady(GM_CTX) {
}

/* 0x80AC2E60: doDelete (vtable + 0x14) */
static void wwp_doDelete(GM_CTX) {
    I2_FN(0x80AC2E60u);
    NV_R(31, R(3));
    R(3) = R(3) + 1388;
    BL(0x80AC2E7Cu, hle_release__9dBg_ctr_cFv);
    R(0) = gm_u32(R(31) + 1616);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(31) + 1620);
        BL(0x80AC2E90u, hle_search__7fBase_cFUi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            BL(0x80AC2E9Cu, hle_Delete__7fBase_cFv);
        }
    }
    R(3) = 1;
}

/* 0x80AC2EC0: (by use) calls fn_80064AF0, PSMTXTrans, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d, calcWorld__Q23m3d5mdl_cFb */
static void wwp_f2EC0(GM_CTX) {
    I2_FN(0x80AC2EC0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    R(5) = 1;
    LFS(1, WWP_RO_542C);
    R(4) = 0;
    NV_R(31, R(3));
    LFS(0, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_X);
    FS(0, F(1) + F(0));
    STFS(sp + 8, 2);
    R(3) = sp + 8;
    STFS(sp + 12, 0);
    STFS(sp + 16, 3);
    BL(0x80AC2F08u, hle_fn_80064AF0);
    LFS(3, sp + 16);
    R(3) = R(31) + 124;
    LFS(2, sp + 12);
    LFS(1, sp + 8);
    BL(0x80AC2F1Cu, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80AC2F28u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 220;
    BL(0x80AC2F34u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80AC2F40u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = 0x80AD0000u;
    LFS(2, R(31) + 1372);
    LFS(0, WWP_RO_5408);
    R(4) = WWP_RO_5408;
    LFS(1, WWP_RO_540C);
    R(3) = sp + 8;
    FS(2, F(2) + F(0));
    LFS(0, WWP_RO_5410);
    R(4) = 0;
    R(5) = 1;
    STFS(sp + 8, 2);
    LFS(2, R(31) + 1376);
    FS(1, F(2) + F(1));
    STFS(sp + 12, 1);
    LFS(1, R(31) + 1380);
    FS(0, F(1) + F(0));
    STFS(sp + 16, 0);
    BL(0x80AC2F88u, hle_fn_80064AF0);
    LFS(3, sp + 16);
    R(3) = R(31) + 124;
    LFS(2, sp + 12);
    LFS(1, sp + 8);
    BL(0x80AC2F9Cu, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 1360;
    R(4) = R(31) + 124;
    BL(0x80AC2FA8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1360;
    R(4) = R(31) + 220;
    BL(0x80AC2FB4u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1360;
    R(4) = 0;
    BL(0x80AC2FC0u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80AC2FE0: (by use) calls testFlag, fn_80056BD0; 6 virtual / pointer calls */
static void wwp_f2FE0(GM_CTX) {
    I2_FN(0x80AC2FE0u);
    NV_R(30, R(3));
    R(0) = gm_u8(R(4) + 908);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        NV_R(31, R(4));
        R(4) = 28;
        R(3) = R(31);
        BL(0x80AC3014u, hle_testFlag__10daPlBase_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x80AC3024u, hle_fn_80056BD0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(30) + 916);
                R(3) = R(30) + 916;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x80AC3040u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = WWP_BSS_C418;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x80AC3058u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(5) = gm_u32(R(30) + 1384);
                    R(4) = 0x80B20000u;
                    R(3) = R(30);
                    R(0) = R(5) - 1;
                    gm_set_u32(R(30) + 1384, R(0));
                    R(4) = WWP_BSS_C458;
                    R(12) = gm_u32(R(30) + FB_VTABLE);
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80AC3090u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
    } else {
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(4);
            R(4) = 28;
            BL(0x80AC30A8u, hle_testFlag__10daPlBase_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(30) + 916);
                R(3) = R(30) + 916;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x80AC30C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = WWP_BSS_C418;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x80AC30DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(5) = gm_u32(R(30) + 1384);
                    R(4) = 0x80B20000u;
                    R(3) = R(30);
                    R(0) = R(5) - 1;
                    gm_set_u32(R(30) + 1384, R(0));
                    R(4) = WWP_BSS_C458;
                    R(12) = gm_u32(R(30) + FB_VTABLE);
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80AC3114u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
    }
}

/* 0x80AC3130: (by use) calls search; 1 call to the row's own */
static void wwp_f3130(GM_CTX) {
    I2_FN(0x80AC3130u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1616);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + 1620);
        BL(0x80AC3158u, hle_search__7fBase_cFUi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            BL(0x80AC3164u, hle_fn_3_11D8C0);
            R(0) = 1;
            gm_set_u32(R(31) + 1616, R(0));
        }
    }
}

/* 0x80AC3180: (by use) calls fn_80092AD0 */
static void wwp_f3180(GM_CTX) {
    I2_FN(0x80AC3180u);
    gptr sp = gm_frame_sp;
    R(7) = 0x80430000u;
    R(5) = 0;
    R(4) = sp + 8;
    R(6) = -1;
    LFS(0, R(3) + 1380);
    LFS(1, R(3) + 1376);
    LFS(2, R(3) + 1372);
    STFS(sp + 8, 2);
    R(3) = gm_u32(D_80429EE8);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x80AC31BCu, fn_80092AD0);
}

/* 0x80AC31D0: initializeState_Wait (daEnWanPile_c::StateID_Wait) */
static void wwp_initializeState_Wait(GM_CTX) {
}

/* 0x80AC31E0: finalizeState_Wait (daEnWanPile_c::StateID_Wait) */
static void wwp_finalizeState_Wait(GM_CTX) {
}

/* 0x80AC31F0: executeState_Wait (daEnWanPile_c::StateID_Wait) */
static void wwp_executeState_Wait(GM_CTX) {
}

/* 0x80AC3200: initializeState_Damage (daEnWanPile_c::StateID_Damage) */
static void wwp_initializeState_Damage(GM_CTX) {
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(1, WWP_RO_5424);
    LFS(0, WWP_RO_544C);
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 1);
}

/* 0x80AC3220: finalizeState_Damage (daEnWanPile_c::StateID_Damage) */
static void wwp_finalizeState_Damage(GM_CTX) {
}

/* 0x80AC3230: executeState_Damage (daEnWanPile_c::StateID_Damage) */
static void wwp_executeState_Damage(GM_CTX) {
    I2_FN(0x80AC3230u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80AC3248u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(6) = gm_u32(R(31) + 1384);
    R(0) = 0x43300000u;
    R(4) = 0x80AD0000u;
    R(3) = 0x80AD0000u;
    { uint32_t a_ = R(6); R(5) = 0x3u - a_; ctx->xer_ca = 0x3u >= a_; }
    gm_set_u32(sp + 8, R(0));
    R(0) = R(5) ^ 0x80000000u;
    { uint32_t ea_ = WWP_RO_5450; FU(3) = ld64(base, ea_); }
    gm_set_u32(sp + 12, R(0));
    LFS(2, WWP_RO_542C);
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    LFS(1, R(31) + 1376);
    FS(3, F(0) - F(3));
    LFS(0, R(31) + AC_POS_Y);
    FS(2, F(2) * F(3));
    FS(1, F(1) - F(2));
    cr_fcmp(ctx, 0, F(0), F(1));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
        STFS(R(31) + AC_POS_Y, 1);
        if (CR_BIT(ctx, 1)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = WWP_BSS_C418;
            ctx->ctr = R(12);
            { ctx->lr = 0x80AC32BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(3) = R(31);
            BL(0x80AC32C8u, hle_fn_3_120360);
            R(3) = R(31);
            BL(0x80AC32D0u, hle_fn_3_1203B0);
            R(3) = R(31);
            R(4) = 1;
            BL(0x80AC32DCu, hle_Delete__13dStageActor_cFUc);
        }
    }
}

/* 0x80AC32F0: dtor (vtable + 0x48) */
static void wwp_dtor(GM_CTX) {
    I2_FN(0x80AC32F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1388;
        BL(0x80AC3320u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30) + 1360;
        R(4) = -1;
        BL(0x80AC332Cu, hle_fn_8016A340);
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x80AC3338u, hle_fn_8016A340);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80AC3344u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80AC3350u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80AC3360u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80AC3380: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, wanpile_static_init_c3380: static initialiser of daEnWanPile_c: its state objects Wait 0x80B1C418 and Damage 0x80B1C458 (vtable 0x80B0EC3C, functions from 0x80B0EBB8), named (0x80B0EC00, 0x80B0EC1C) and registered for destruction with 0x80AC3540) */
static void wwp_staticInit(GM_CTX) {
    I2_FN(0x80AC3380u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B10000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, WWP_PROFILE);
    R(3) = WWP_PTMF;
    NV_R(27, gm_u32(WWP_PTMF));
    R(6) = WWP_PTMF + 12;
    R(5) = WWP_PTMF + 24;
    R(12) = gm_u32(WWP_PTMF + 4);
    NV_R(28, WWP_BSS_C408);
    R(11) = gm_u32(WWP_PTMF + 8);
    R(4) = WWP_STR_WAIT;
    R(10) = gm_u32(WWP_PTMF + 12);
    R(3) = WWP_BSS_C418;
    R(9) = gm_u32(WWP_PTMF + 16);
    R(8) = gm_u32(WWP_PTMF + 20);
    R(7) = gm_u32(WWP_PTMF + 24);
    R(6) = gm_u32(WWP_PTMF + 28);
    R(0) = gm_u32(WWP_PTMF + 32);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80AC3404u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B10000u);
    R(3) = WWP_BSS_C418;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, WWP_DATA_EC3C);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x80AC0000u);
    R(11) = gm_u32(sp + 76);
    R(4) = D_80AC3540;
    R(10) = gm_u32(sp + 56);
    R(5) = WWP_BSS_C408;
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(WWP_BSS_C418, R(30));
    gm_set_u32(WWP_BSS_C424, R(27));
    gm_set_u32(WWP_BSS_C428, R(12));
    gm_set_u32(WWP_BSS_C42C, R(11));
    gm_set_u32(WWP_BSS_C430, R(10));
    gm_set_u32(WWP_BSS_C434, R(9));
    gm_set_u32(WWP_BSS_C438, R(8));
    gm_set_u32(WWP_BSS_C43C, R(7));
    gm_set_u32(WWP_BSS_C440, R(6));
    gm_set_u32(WWP_BSS_C444, R(0));
    BL(0x80AC346Cu, __register_global_object_809A2E40);
    R(3) = WWP_PTMF + 36;
    R(6) = WWP_PTMF + 48;
    R(5) = WWP_PTMF + 60;
    NV_R(27, gm_u32(WWP_PTMF + 36));
    R(12) = gm_u32(WWP_PTMF + 40);
    R(4) = WWP_STR_DAMAGE;
    R(11) = gm_u32(WWP_PTMF + 44);
    R(3) = WWP_BSS_C458;
    R(10) = gm_u32(WWP_PTMF + 48);
    R(9) = gm_u32(WWP_PTMF + 52);
    R(8) = gm_u32(WWP_PTMF + 56);
    R(7) = gm_u32(WWP_PTMF + 60);
    R(6) = gm_u32(WWP_PTMF + 64);
    R(0) = gm_u32(WWP_PTMF + 68);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80AC34CCu, hle___ct__12dStateBase_cFPCc);
    R(3) = WWP_BSS_C458;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = D_80AC3540;
    R(10) = gm_u32(sp + 20);
    R(5) = WWP_BSS_C448;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(WWP_BSS_C458, R(30));
    gm_set_u32(WWP_BSS_C464, R(29));
    gm_set_u32(WWP_BSS_C468, R(12));
    gm_set_u32(WWP_BSS_C46C, R(11));
    gm_set_u32(WWP_BSS_C470, R(10));
    gm_set_u32(WWP_BSS_C474, R(9));
    gm_set_u32(WWP_BSS_C478, R(8));
    gm_set_u32(WWP_BSS_C47C, R(7));
    gm_set_u32(WWP_BSS_C480, R(6));
    gm_set_u32(WWP_BSS_C484, R(0));
    BL(0x80AC3528u, __register_global_object_809A2E40);
    R(11) = sp + 112;
}

/* ================================================================== daEnBlockHelp_c (bh, linked 0x80AC36C0-0x80AC433F) */

/* 0x80AC36C0: the profile's build (EN_BLOCK_HELP): new daEnBlockHelp_c, its constructor inlined - (gm_en_enemies.c, blockhelp_build_c36c0: build function of daEnBlockHelp_c (profile 0x80B0EC70): allocates 1936 bytes, dEn_c's constructor, the dBg_ctr_c +1332, the vtable 0x80B0ECA0, heap allocator +1688, model +1720, an animation object with allocator at +1784, +1880 via fn_8016A740, +1908 = 0x80317860, +1924 from a constant, +1716 / +1824 / +1928 / +1932 cleared; returns the object or 0) */
static void bh_build(GM_CTX) {
    I2_FN(0x80AC36C0u);
    R(3) = 1936;
    BL(0x80AC36DCu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80AC36ECu, hle___ct__5dEn_cFv);
        R(4) = 0x80300000u;
        R(3) = R(30) + 1332;
        R(4) = D_80301EA8;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80AC3700u, hle___ct__9dBg_ctr_cFv);
        R(4) = 0x80B10000u;
        R(3) = R(30) + 1688;
        R(4) = BH_VTABLE;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80AC3714u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1716, R(31));
        R(3) = R(30) + 1720;
        BL(0x80AC3724u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 1784, R(3));
        R(3) = R(30) + 1796;
        gm_set_u32(R(30) + 1788, R(31));
        gm_set_u32(R(30) + 1792, R(31));
        BL(0x80AC3740u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329518;
        gm_set_u32(R(30) + 1784, R(3));
        R(3) = R(30) + 1880;
        gm_set_u32(R(30) + 1824, R(31));
        BL(0x80AC3758u, hle_fn_8016A740);
        R(4) = 0x80310000u;
        R(3) = 0x80AD0000u;
        R(4) = D_80317860;
        gm_set_u32(R(30) + 1908, R(4));
        LFS(0, BH_RO_5460);
        STFS(R(30) + 1924, 0);
        gm_set_u32(R(30) + 1928, R(31));
        gm_set_u32(R(30) + 1932, R(31));
    }
    R(3) = R(30);
}

/* 0x80AC37A0: create (vtable + 0x8) - (gm_en_enemies.c, blockhelp_create_c37a0: daEnBlockHelp_c create: returns 2 (not created) with more than one player entered, with the word 0x80315B98 set, when the save count for this level (fn_800CE2C0) is below 8, or when +1868 (settings bits 0-3) does not suit the object 0x80429F7C points to; otherwise the model fn_3_120E90, the animation +1908, daEnBlockMain_c::blockInit, the Physics +1332 set up with its callbacks and entered, the state Wait 0x80B1C498; returns 1) */
static void bh_create(GM_CTX) {
    I2_FN(0x80AC37A0u);
    gptr sp = gm_frame_sp;
    int skip_80AC3814 = 0;
    int skip_80AC3880 = 0;
    R(4) = 0x80430000u;
    NV_R(30, R(3));
    NV_R(31, 0x80AD0000u);
    R(3) = gm_u32(D_8042A040);
    NV_R(31, BH_RO_5458);
    R(4) = -1;
    BL(0x80AC37D0u, hle_getSaveGame__10dSaveMng_cFSc);
    R(4) = 0x80430000u;
    NV_R(27, R(3));
    NV_R(28, gm_u32(D_8042A1C8));
    BL(0x80AC37E0u, hle_getEntryNum__9daPyMng_cFv);
    R(0) = R(3) ^ 0x1u;
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(4) = (uint32_t)(v_ >> 1); }
    R(0) = R(0) &R(3);
    R(0) = R(4) - R(0);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = D_80315B90;
        R(0) = gm_u32(D_80315B98);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) skip_80AC3814 = 1;
    }
    if (!skip_80AC3814) {
        R(3) = 2;
        R(11) = sp + 32;
        return;
    }
    NV_R(29, 0x80430000u);
    R(4) = gm_u8(R(28) + 4620);
    R(6) = gm_u32(D_80429F7C);
    R(3) = R(27);
    R(5) = gm_u8(R(28) + 4621);
    R(6) = gm_u8(R(6) + 896);
    BL(0x80AC3830u, fn_800CE260_entry_800CE2C0);
    R(0) = R(3) & 0xFFu;
    cr_cmp_u(ctx, 0, R(0), 0x8u);
    if (CR_BIT(ctx, 0)) {
        R(3) = 2;
        R(11) = sp + 32;
        return;
    }
    R(0) = gm_u32(R(30) + 4);
    R(4) = R(0) & 0xFu;
    gm_set_u32(R(30) + 1868, R(4));
    R(3) = gm_u32(D_80429F7C);
    R(0) = gm_u32(R(3) + 2804);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 0)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (!CR_BIT(ctx, 2)) skip_80AC3880 = 1;
        if (!skip_80AC3880) {
            R(3) = 2;
            R(11) = sp + 32;
            return;
        }
    }
    if (!skip_80AC3880) {
        cr_cmp_u(ctx, 0, R(4), 0x1u);
        if (CR_BIT(ctx, 2)) {
            R(3) = 2;
            R(11) = sp + 32;
            return;
        }
    }
    R(3) = R(30);
    BL(0x80AC3888u, hle_fn_3_120E90);
    R(12) = gm_u32(R(30) + 1908);
    R(3) = R(30) + 1908;
    R(4) = R(30) + 1880;
    R(5) = 2;
    R(12) = gm_u32(R(12) + 8);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC38A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, BH_RO_5464);
    R(3) = R(30);
    STFS(R(30) + AC_SCALE_X, 0);
    LFS(1, R(30) + AC_POS_Y);
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    BL(0x80AC38C0u, blockInit__15daEnBlockMain_cFf_80021690);
    LFS(2, BH_RO_5464);
    R(11) = 0x80AC0000u;
    LFS(1, BH_RO_5468);
    R(10) = 0x80020000u;
    LFS(0, BH_RO_546C);
    R(9) = 0x80020000u;
    R(11) = D_80AC3D90;
    R(10) = D_80020E70;
    R(9) = D_80021010;
    STFS(R(30) + 1856, 2);
    R(7) = gm_u8(R(30) + 911);
    R(4) = R(30);
    STFS(R(30) + 1860, 2);
    R(3) = R(30) + 1332;
    R(5) = R(30) + 1828;
    R(8) = R(30) + 1856;
    STFS(R(30) + 1864, 2);
    R(6) = 3;
    STFS(R(30) + 1828, 1);
    STFS(R(30) + 1832, 0);
    STFS(R(30) + 1836, 0);
    STFS(R(30) + 1840, 1);
    gm_set_u32(R(30) + 1844, R(11));
    gm_set_u32(R(30) + 1848, R(10));
    gm_set_u32(R(30) + 1852, R(9));
    BL(0x80AC3928u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(6) = 0x80020000u;
    R(5) = 0x80020000u;
    R(4) = 0x80020000u;
    R(0) = 608;
    R(6) = D_80021180;
    R(5) = D_80021170;
    R(4) = D_800211A0;
    gm_set_u32(R(30) + 1540, R(0));
    R(3) = R(30) + 1332;
    gm_set_u32(R(30) + 1408, R(6));
    gm_set_u32(R(30) + 1412, R(5));
    gm_set_u32(R(30) + 1416, R(4));
    BL(0x80AC395Cu, hle_entry__9dBg_ctr_cFv);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(4) = 0x80B20000u;
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = BH_BSS_C498;
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC3978u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
    R(11) = sp + 32;
}

/* 0x80AC39A0: execute (vtable + 0x20) */
static void bh_execute(GM_CTX) {
    I2_FN(0x80AC39A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, BH_RO_5458);
    NV_R(29, R(3));
    R(4) = gm_u32(R(3) + 1872);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1872, R(0));
    }
    { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC39E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 1332;
    BL(0x80AC39F0u, hle_calc__9dBg_ctr_cFv);
    R(3) = R(29);
    BL(0x80AC39F8u, blockUpdate__15daEnBlockMain_cFv_800217B0);
    R(12) = gm_u32(R(29) + 1784);
    R(3) = R(29) + 1784;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC3A0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 1784;
    R(4) = 0;
    BL(0x80AC3A18u, hle_getFrameForEntry__Q23m3d8anmClrFv);
    LFS(0, BH_RO_5470);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(30, gm_u32(D_80429D60));
        R(4) = R(29) + 172;
        BL(0x80AC3A38u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(30);
        R(5) = sp + 8;
        R(4) = 629;
        R(6) = 0;
        BL(0x80AC3A4Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    }
    LFS(1, R(29) + AC_POS_Y);
    R(3) = R(29) + 1908;
    LFS(0, BH_RO_5474);
    LFS(2, R(29) + AC_POS_Z);
    FS(1, F(1) + F(0));
    LFS(3, R(29) + AC_POS_X);
    LFS(0, BH_RO_5478);
    STFS(R(29) + 1912, 3);
    STFS(R(29) + 1916, 1);
    STFS(R(29) + 1920, 2);
    STFS(R(29) + 1924, 0);
    R(12) = gm_u32(R(29) + 1908);
    STFS(sp + 16, 3);
    R(12) = gm_u32(R(12) + 12);
    STFS(sp + 24, 2);
    STFS(sp + 20, 1);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC3A94u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    R(4) = 0;
    BL(0x80AC3AA0u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
}

/* 0x80AC3AC0: preDraw (vtable + 0x30) */
static void bh_preDraw(GM_CTX) {
    I2_FN(0x80AC3AC0u);
    NV_R(31, R(3));
    BL(0x80AC3AD8u, hle_AlwaysDrawFlag);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        R(3) = R(31);
        BL(0x80AC3AF0u, hle_fn_3_120DA0);
        R(3) = 1;
    }
}

/* 0x80AC3B10: draw (vtable + 0x2C) */
static void bh_draw(GM_CTX) {
    I2_FN(0x80AC3B10u);
    { uint32_t ea_ = R(3) + 1720; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC3B2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80AC3B40: doDelete (vtable + 0x14) - (gm_en_enemies.c, blockhelp_do_delete_c3b40: daEnBlockHelp_c doDelete: releases the Physics +1332; returns 1) */
static void bh_doDelete(GM_CTX) {
    I2_FN(0x80AC3B40u);
    R(3) = R(3) + 1332;
    BL(0x80AC3B54u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x80AC3B70: (by use) calls fn_80064AF0, PSMTXTrans, applyRotationY, applyRotationX, applyRotationZ, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; 1 virtual / pointer call */
static void bh_f3B70(GM_CTX) {
    I2_FN(0x80AC3B70u);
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
    BL(0x80AC3BC4u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80AC3BD8u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 22);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80AC3BECu, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 20);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80AC3C00u, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80AC3C14u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1720;
    R(4) = R(31) + 124;
    BL(0x80AC3C20u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1720;
    R(4) = R(31) + 220;
    BL(0x80AC3C2Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1720;
    R(4) = 0;
    BL(0x80AC3C38u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1908);
    R(3) = R(31) + 1908;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC3C4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80AC3C60: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc ..; 1 virtual / pointer call */
static void bh_f3C60(GM_CTX) {
    I2_FN(0x80AC3C60u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, R(3));
    R(3) = R(3) + 1688;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80AC3C98u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = 0x80B10000u;
    R(3) = gm_u32(D_8042A038);
    NV_R(30, 0x80B10000u);
    R(5) = BH_DATA_EC7C;
    R(4) = BH_DATA_EC94;
    R(3) = R(3) + 4;
    BL(0x80AC3CB8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1716, R(3));
    R(3) = R(29) + 1716;
    R(4) = BH_DATA_EC94;
    BL(0x80AC3CC8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1720;
    R(4) = sp + 16;
    R(5) = R(29) + 1688;
    R(6) = 296;
    R(7) = 1;
    R(8) = 0;
    BL(0x80AC3CECu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1720;
    BL(0x80AC3CF4u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1716;
    R(4) = BH_DATA_EC94;
    BL(0x80AC3D00u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1784;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 1688;
    R(7) = 0;
    R(8) = 1;
    BL(0x80AC3D24u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    R(12) = gm_u32(R(29) + 1720);
    R(3) = R(29) + 1720;
    R(4) = R(29) + 1784;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC3D3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 1784;
    R(4) = 0;
    R(5) = 0;
    BL(0x80AC3D4Cu, hle_setEntryByte34__Q23m3d8anmClrFUci);
    R(4) = 0x80AD0000u;
    R(3) = R(29) + 1784;
    LFS(1, BH_RO_5464);
    R(4) = 0;
    BL(0x80AC3D60u, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
    R(3) = R(29) + 1688;
    BL(0x80AC3D68u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80AC3D90: (by use) calls KazanRock_Explode, OPhysicsCallback1 */
static void bh_f3D90(GM_CTX) {
    R(0) = gm_u16(R(4) + FB_PROF_NAME);
    cr_cmp_u(ctx, 0, R(0), 0x15Au);
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u32(R(3) + 1548, R(0));
        R(3) = R(4);
        hle_KazanRock_Explode(ctx, base); return;
    }
    OPhysicsCallback1__15daEnBlockMain_c_80020BF0(ctx, base); return;
}

/* 0x80AC3DB0: (by use) calls blockResult, getCtrlPlayer, testFlag; 4 virtual / pointer calls */
static void bh_f3DB0(GM_CTX) {
    I2_FN(0x80AC3DB0u);
    int skip_80AC3E74 = 0;
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80AC3DDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = BH_BSS_C498;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC3DF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + 1872);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(30);
            BL(0x80AC3E18u, blockResult__15daEnBlockMain_cFv_800212C0);
            R(0) = R(3) & 0xFFu;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_u(ctx, 0, R(0), 0x1u);
                R(0) = 0;
                gm_set_u32(R(30) + 1876, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(3) = gm_u8(R(30) + 1684);
                    R(3) = (uint32_t)(int8_t)R(3);
                    BL(0x80AC3E3Cu, hle_getCtrlPlayer__9daPyMng_cFi);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    NV_R(31, R(3));
                    if (!CR_BIT(ctx, 2)) {
                        R(4) = 39;
                        BL(0x80AC3E50u, hle_testFlag__10daPlBase_cFi);
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = R(31);
                            R(4) = 38;
                            BL(0x80AC3E64u, hle_testFlag__10daPlBase_cFi);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            if (CR_BIT(ctx, 2)) skip_80AC3E74 = 1;
                        }
                        if (!skip_80AC3E74) {
                            R(0) = 1;
                            gm_set_u32(R(30) + 1876, R(0));
                        }
                    }
                    R(12) = gm_u32(R(30) + FB_VTABLE);
                    R(4) = 0x80350000u;
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = D_80352A34;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80AC3E90u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(3) = 2;
                    R(0) = 0;
                    gm_set_u8(R(30) + 1674, R(3));
                    gm_set_u8(R(30) + 1673, R(0));
                } else {
                    R(12) = gm_u32(R(30) + FB_VTABLE);
                    R(4) = 0x80350000u;
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = D_80352A74;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80AC3EC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = 1;
                    gm_set_u8(R(30) + 1674, R(0));
                    gm_set_u8(R(30) + 1673, R(0));
                }
            }
        }
    }
}

/* 0x80AC3EF0: (by use) calls fn_800D14B0; 1 virtual / pointer call */
static void bh_f3EF0(GM_CTX) {
    I2_FN(0x80AC3EF0u);
    R(4) = 0x80AD0000u;
    LFS(0, BH_RO_5464);
    R(4) = 0x80B20000u;
    NV_R(31, R(3));
    R(4) = BH_BSS_C498;
    LFS(1, R(3) + 1584);
    STFS(R(3) + AC_POS_Y, 1);
    STFS(R(3) + AC_SCALE_X, 0);
    STFS(R(3) + AC_SCALE_Y, 0);
    STFS(R(3) + AC_SCALE_Z, 0);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC3F38u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 1876);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 60;
        gm_set_u32(R(31) + 1872, R(0));
    }
    R(0) = 0;
    gm_set_u32(R(31) + 1876, R(0));
    R(3) = 0x80430000u;
    R(3) = gm_u32(D_8042A070);
    R(3) = gm_u32(R(3) + 4);
    R(0) = R(3) + 4095;
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFFFu) != 0; R(0) = (uint32_t)(v_ >> 12); }
    R(0) = (uint32_t)(int16_t)R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(D_8042A1C8);
        R(3) = R(3) + 196;
        BL(0x80AC3F80u, fn_800D14B0);
    }
}

/* 0x80AC3FA0: vf288 (vtable + 0x288) (the slot's base: ?) */
static void bh_vf288(GM_CTX) {
    LFS(1, R(3) + 1584);
    LFS(0, R(3) + AC_POS_Y);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2)) return;
    hle_fn_3_121120(ctx, base); return;
}

/* 0x80AC3FB8: (by use) no calls */
static void bh_f3FB8(GM_CTX) {
}

/* 0x80AC3FC0: vf290 (vtable + 0x290) (the slot's base: ?) */
static void bh_vf290(GM_CTX) {
    LFS(1, R(3) + 1584);
    LFS(0, R(3) + AC_POS_Y);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2)) return;
    hle_fn_3_121120(ctx, base); return;
}

/* 0x80AC3FD8: (by use) no calls */
static void bh_f3FD8(GM_CTX) {
}

/* 0x80AC3FE0: initializeState_Wait (daEnBlockHelp_c::StateID_Wait) */
static void bh_initializeState_Wait(GM_CTX) {
}

/* 0x80AC3FF0: finalizeState_Wait (daEnBlockHelp_c::StateID_Wait) */
static void bh_finalizeState_Wait(GM_CTX) {
}

/* 0x80AC4000: executeState_Wait (daEnBlockHelp_c::StateID_Wait) */
static void bh_executeState_Wait(GM_CTX) {
    hle_fn_3_120FE0(ctx, base); return;
}

/* 0x80AC4010: dtor (vtable + 0x48) - (gm_en_enemies.c, blockhelp_dtor_c4010: daEnBlockHelp_c destructor: the object +1880 (fn_8016A780), the anmClr_c +1784, model +1720, heap allocator +1688, the dBg_ctr_c +1332, then dEn_c's destructor; freed when r4 > 0; returns this) */
static void bh_dtor(GM_CTX) {
    I2_FN(0x80AC4010u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1880;
        BL(0x80AC4040u, hle_fn_8016A780);
        R(3) = R(30) + 1784;
        R(4) = -1;
        BL(0x80AC404Cu, hle___dt__Q23m3d8anmClr_cFv);
        R(3) = R(30) + 1720;
        R(4) = -1;
        BL(0x80AC4058u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1688;
        R(4) = -1;
        BL(0x80AC4064u, __dt__16dHeapAllocator_cFv_80069060);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30) + 1332;
            R(4) = -1;
            BL(0x80AC4078u, hle___dt__9dBg_ctr_cFv);
            R(3) = R(30);
            R(4) = 0;
            BL(0x80AC4084u, hle___dt__5dEn_cFv);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80AC4094u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80AC40B0: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, blockhelp_static_init_c40b0: static initialiser of daEnBlockHelp_c: its state object Wait 0x80B1C498 (vtable 0x80B0EFE4, functions from 0x80B0EFA0, name 0x80B0EFC4) registered for destruction with 0x80AC41C0) */
static void bh_staticInit(GM_CTX) {
    I2_FN(0x80AC40B0u);
    gptr sp = gm_frame_sp;
    R(7) = BH_PROFILE;
    R(3) = BH_PTMF;
    R(6) = BH_PTMF + 12;
    R(5) = BH_PTMF + 24;
    R(4) = BH_STR_WAIT;
    NV_R(29, 0x80B20000u);
    NV_R(30, gm_u32(BH_PTMF));
    R(10) = gm_u32(BH_PTMF + 12);
    R(12) = gm_u32(BH_PTMF + 4);
    R(11) = gm_u32(BH_PTMF + 8);
    R(3) = BH_BSS_C498;
    R(9) = gm_u32(BH_PTMF + 16);
    R(8) = gm_u32(BH_PTMF + 20);
    R(7) = gm_u32(BH_PTMF + 24);
    R(6) = gm_u32(BH_PTMF + 28);
    R(0) = gm_u32(BH_PTMF + 32);
    gm_set_u32(sp + 8, R(30));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80AC4134u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B10000u);
    R(3) = BH_BSS_C498;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, BH_DATA_EFE4);
    R(12) = gm_u32(sp + 36);
    R(4) = 0x80AC0000u;
    R(11) = gm_u32(sp + 40);
    R(5) = 0x80B20000u;
    R(10) = gm_u32(sp + 20);
    R(4) = D_80AC41C0;
    R(9) = gm_u32(sp + 24);
    R(5) = BH_BSS_C488;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(BH_BSS_C498, R(30));
    gm_set_u32(BH_BSS_C4A4, R(31));
    gm_set_u32(BH_BSS_C4A8, R(12));
    gm_set_u32(BH_BSS_C4AC, R(11));
    gm_set_u32(BH_BSS_C4B0, R(10));
    gm_set_u32(BH_BSS_C4B4, R(9));
    gm_set_u32(BH_BSS_C4B8, R(8));
    gm_set_u32(BH_BSS_C4BC, R(7));
    gm_set_u32(BH_BSS_C4C0, R(6));
    gm_set_u32(BH_BSS_C4C4, R(0));
    BL(0x80AC41A0u, __register_global_object_809A2E40);
}

/* ================================================================== daEnWaterBubbleBullet_c (wbb, linked 0x80AC4340-0x80AC4EAF) */

/* 0x80AC4340: the profile's build (EN_WATER_BUBBLE_BULLET): new daEnWaterBubbleBullet_c, its constructor inlined */
static void wbb_build(GM_CTX) {
    I2_FN(0x80AC4340u);
    R(3) = 1536;
    BL(0x80AC435Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80AC436Cu, hle___ct__5dEn_cFv);
        R(4) = 0x80B10000u;
        R(3) = R(31) + 1316;
        R(4) = WBB_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80AC4380u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1344, R(0));
        R(3) = R(31) + 1348;
        BL(0x80AC4390u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, R(31) + 1412);
        R(3) = R(30);
        BL(0x80AC439Cu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = WBB_DATA_5DC0;
        gm_set_u32(R(30) + 0, R(3));
    }
    R(3) = R(31);
}

/* 0x80AC43D0: create (vtable + 0x8) */
static void wbb_create(GM_CTX) {
    I2_FN(0x80AC43D0u);
    gptr sp = gm_frame_sp;
    int skip_80AC45A8 = 0;
    int skip_80AC45AC = 0;
    R(0) = 0x43300000u;
    NV_R(31, R(3));
    NV_R(30, WBB_RO_5480);
    R(6) = gm_u32(R(3) + 4);
    LFS(3, WBB_RO_54F4);
    R(5) = rotl32(R(6), 24) & 0xFu;
    gm_set_u32(sp + 8, R(0));
    R(4) = R(5) + 1;
    LFS(4, WBB_RO_54F0);
    gm_set_u32(sp + 12, R(4));
    R(4) = R(6) & 0xFu;
    { uint32_t ea_ = WBB_RO_5508; FU(2) = ld64(base, ea_); }
    R(0) = rotl32(R(6), 20) & 0xFu;
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    LFS(0, WBB_RO_54F8);
    FS(1, F(1) - F(2));
    gm_set_u32(R(3) + 1516, R(4));
    STFS(R(3) + AC_POS_Z, 4);
    FS(31, F(0) * F(1));
    gm_set_u32(R(3) + 1520, R(0));
    STFS(R(3) + AC_SPEED_X, 3);
    STFS(R(3) + AC_SPEED_Y, 3);
    STFS(R(3) + AC_SPEED_Z, 3);
    gm_set_u32(R(3) + 1524, R(5));
    BL(0x80AC4454u, hle_fn_3_121AE0);
    R(0) = gm_u32(R(31) + 1516);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        LFS(0, WBB_RO_54FC);
        R(4) = R(31);
        STFS(R(31) + AC_SCALE_X, 0);
        R(3) = R(31) + 328;
        R(5) = WBB_RO_54CC;
        STFS(R(31) + AC_SCALE_Y, 0);
        STFS(R(31) + AC_SCALE_Z, 0);
        BL(0x80AC4480u, hle_ActivePhysics_InitWithStruct);
        R(6) = WBB_RO_5498;
        R(5) = 0;
        LFS(2, WBB_RO_549C);
        R(3) = 0x20000u;
        R(0) = R(3) - 8192;
        R(4) = 0xFFFE0000u;
        LFS(3, WBB_RO_5498);
        R(3) = R(4) + 8192;
        LFS(0, WBB_RO_54A4);
        LFS(1, WBB_RO_54A0);
        STFS(R(31) + 800, 3);
        STFS(R(31) + 804, 2);
        STFS(R(31) + 792, 1);
        STFS(R(31) + 796, 0);
        gm_set_u32(R(31) + 1472, R(5));
        gm_set_u32(R(31) + 1476, R(3));
        gm_set_u32(R(31) + 1484, R(5));
        gm_set_u32(R(31) + 1488, R(0));
        gm_set_u32(R(31) + 1496, R(0));
        gm_set_u32(R(31) + 1500, R(5));
    } else {
        LFS(0, WBB_RO_5500);
        R(4) = R(31);
        STFS(R(31) + AC_SCALE_X, 0);
        R(3) = R(31) + 328;
        R(5) = WBB_RO_54A8;
        STFS(R(31) + AC_SCALE_Y, 0);
        STFS(R(31) + AC_SCALE_Z, 0);
        BL(0x80AC44F4u, hle_ActivePhysics_InitWithStruct);
        R(6) = WBB_RO_5488;
        R(5) = 0;
        LFS(2, WBB_RO_548C);
        R(3) = 0x10000u;
        R(0) = R(3) - 8192;
        R(4) = 0xFFFF0000u;
        LFS(3, WBB_RO_5488);
        R(3) = R(4) + 8192;
        LFS(0, WBB_RO_5494);
        LFS(1, WBB_RO_5490);
        STFS(R(31) + 800, 3);
        STFS(R(31) + 804, 2);
        STFS(R(31) + 792, 1);
        STFS(R(31) + 796, 0);
        gm_set_u32(R(31) + 1472, R(5));
        gm_set_u32(R(31) + 1476, R(3));
        gm_set_u32(R(31) + 1484, R(5));
        gm_set_u32(R(31) + 1488, R(0));
        gm_set_u32(R(31) + 1496, R(0));
        gm_set_u32(R(31) + 1500, R(5));
    }
    R(0) = 0x80000000u;
    gm_set_u32(R(31) + 1468, R(0));
    R(4) = R(31);
    R(3) = R(31) + 492;
    gm_set_u32(R(31) + 1480, R(0));
    R(5) = R(31) + 1468;
    R(6) = R(31) + 1480;
    R(7) = R(31) + 1492;
    gm_set_u32(R(31) + 1492, R(0));
    BL(0x80AC456Cu, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(0) = gm_u32(R(31) + 1520);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(0), 0x2u);
            if (!CR_BIT(ctx, 2)) skip_80AC45A8 = 1;
            if (!skip_80AC45A8) {
                FU(0) = FU(31) ^ 0x8000000000000000ull;
                STFS(R(31) + AC_SPEED_X, 0);
                skip_80AC45AC = 1;
            }
        }
        if (!skip_80AC45A8 && !skip_80AC45AC) {
            FU(0) = FU(31) ^ 0x8000000000000000ull;
            STFS(R(31) + AC_SPEED_Y, 0);
            skip_80AC45AC = 1;
        }
    }
    if (!skip_80AC45A8 && !skip_80AC45AC) {
        STFS(R(31) + AC_SPEED_Y, 31);
        skip_80AC45AC = 1;
    }
    if (!skip_80AC45AC) {
        STFS(R(31) + AC_SPEED_X, 31);
    }
    R(3) = 0;
    R(0) = 1;
    gm_set_u8(R(31) + 877, R(3));
    R(3) = R(31) + 328;
    gm_set_u8(R(31) + 486, R(0));
    BL(0x80AC45C4u, hle_ActivePhysics_AddToList);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(4) = 0x80B20000u;
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = WBB_BSS_C4D8;
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC45E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80AC4610: execute (vtable + 0x20) */
static void wbb_execute(GM_CTX) {
    I2_FN(0x80AC4610u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80AC4638u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80AC4640u, hle_fn_3_121C00);
    R(3) = R(31);
    R(4) = 0;
    BL(0x80AC464Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
}

/* 0x80AC4670: draw (vtable + 0x2C) */
static void wbb_draw(GM_CTX) {
    I2_FN(0x80AC4670u);
    { uint32_t ea_ = R(3) + 1348; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC468Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80AC46A0: doDelete (vtable + 0x14) */
static void wbb_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80AC46B0: (by use) referenced from 0x80AD54C8 (a callback); 2 calls to the row's own */
static void wbb_callback_46B0(GM_CTX) {
    R(4) = gm_u32(R(4) + 4);
    R(3) = gm_u32(R(3) + 4);
    R(0) = gm_u8(R(4) + 908);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        hle_fn_3_121910(ctx, base); return;
    }
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    if (!CR_BIT(ctx, 2)) return;
    hle_fn_3_121990(ctx, base); return;
}

/* 0x80AC46D4: (by use) no calls */
static void wbb_f46D4(GM_CTX) {
}

/* 0x80AC46E0: (by use) 1 call to the row's own; 2 virtual / pointer calls */
static void wbb_f46E0(GM_CTX) {
    I2_FN(0x80AC46E0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80AC4710u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = WBB_BSS_C4D8;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC4728u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = R(31);
        BL(0x80AC4744u, hle_fn_3_1219D0);
    }
}

/* 0x80AC4760: (by use) calls Delete; 1 call to the row's own */
static void wbb_f4760(GM_CTX) {
    int skip_80AC4778 = 0;
    R(5) = gm_u16(R(4) + FB_PROF_NAME);
    cr_cmp_u(ctx, 0, R(5), 0xE3u);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(5), 0x9Fu);
        if (!CR_BIT(ctx, 2)) skip_80AC4778 = 1;
    }
    if (!skip_80AC4778) {
        hle_fn_3_121AA0(ctx, base); return;
    }
    R(4) = R(5) + 0x10000u;
    R(0) = R(4) - 284;
    R(0) = R(0) & 0xFFFFu;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 1)) return;
    R(4) = 1;
    hle_Delete__13dStageActor_cFUc(ctx, base); return;
}

/* 0x80AC4794: (by use) no calls */
static void wbb_f4794(GM_CTX) {
}

/* 0x80AC47A0: (by use) calls fn_8012F810, fn_8012F8E0; 1 virtual / pointer call */
static void wbb_f47A0(GM_CTX) {
    I2_FN(0x80AC47A0u);
    NV_R(31, WBB_RO_5480);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = R(4);
    R(12) = gm_u32(R(4) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC47DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(29) + 1524);
    LFS(3, WBB_RO_5500);
    cr_cmp_u(ctx, 0, R(0), 0xAu);
    if (!CR_BIT(ctx, 0)) {
        LFS(3, WBB_RO_5510);
    }
    LFS(0, R(29) + AC_SPEED_Y);
    LFS(1, WBB_RO_54F4);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (!CR_BIT(ctx, 2)) {
        FU(2) = FU(0) & ~0x8000000000000000ull;
        cr_fcmp(ctx, 0, F(0), F(1));
        F(0) = frsp(F(2));
        FS(1, F(0) / F(3));
        if (CR_BIT(ctx, 0)) {
            FU(1) = FU(1) ^ 0x8000000000000000ull;
        }
        R(3) = R(30);
        BL(0x80AC4820u, hle_fn_8012F810);
    } else {
        LFS(0, R(29) + AC_SPEED_X);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 2)) {
            FU(2) = FU(0) & ~0x8000000000000000ull;
            cr_fcmp(ctx, 0, F(0), F(1));
            F(0) = frsp(F(2));
            FS(1, F(0) / F(3));
            if (CR_BIT(ctx, 0)) {
                FU(1) = FU(1) ^ 0x8000000000000000ull;
            }
            R(3) = R(30);
            BL(0x80AC4850u, hle_fn_8012F8E0);
        }
    }
}

/* 0x80AC4870: (by use) no calls */
static void wbb_f4870(GM_CTX) {
    GM_FN(0x80AC4870u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    LFS(2, R(3) + AC_SPEED_Y);
    LFS(0, R(4) + AC_POS_Y);
    LFS(1, R(3) + AC_SPEED_X);
    FS(2, F(2) + F(0));
    LFS(0, R(4) + AC_POS_X);
    LFS(3, R(4) + AC_POS_Z);
    FS(0, F(1) + F(0));
    STFS(sp + 12, 2);
    STFS(sp + 16, 3);
    STFS(sp + 8, 0);
    STFS(R(4) + AC_POS_X, 0);
    STFS(R(4) + AC_POS_Y, 2);
    STFS(R(4) + AC_POS_Z, 3);
}

/* 0x80AC48B0: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. */
static void wbb_f48B0(GM_CTX) {
    I2_FN(0x80AC48B0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80AC48E8u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = 0x80B10000u;
    R(3) = gm_u32(D_8042A038);
    NV_R(31, 0x80B10000u);
    R(5) = WBB_DATA_F024;
    R(4) = WBB_DATA_F03C;
    R(3) = R(3) + 4;
    BL(0x80AC4908u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = WBB_DATA_F03C;
    BL(0x80AC4918u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(30, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80AC493Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x80AC4944u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1344;
    R(4) = WBB_DATA_F03C;
    BL(0x80AC4950u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(30));
    R(5) = sp + 8;
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80AC4974u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 20, R(31));
    R(3) = R(29) + 1412;
    R(4) = R(29) + 1348;
    R(5) = sp + 20;
    R(6) = 0;
    BL(0x80AC498Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80AD0000u;
    R(3) = R(29) + 1348;
    LFS(1, WBB_RO_5514);
    R(4) = R(29) + 1412;
    BL(0x80AC49A0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(29) + 1316;
    BL(0x80AC49A8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80AC49D0: (by use) calls fn_80064AF0, PSMTXTrans, applyRotationY, applyRotationX, applyRotationZ, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf .. */
static void wbb_f49D0(GM_CTX) {
    I2_FN(0x80AC49D0u);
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
    BL(0x80AC4A24u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80AC4A38u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 22);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80AC4A4Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 20);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80AC4A60u, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80AC4A74u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80AC4A80u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 220;
    BL(0x80AC4A8Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80AC4A98u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80AC4AB0: initializeState_Move (daEnWaterBubbleBullet_c::StateID_Move) */
static void wbb_initializeState_Move(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 1528, R(0));
}

/* 0x80AC4AC0: finalizeState_Move (daEnWaterBubbleBullet_c::StateID_Move) */
static void wbb_finalizeState_Move(GM_CTX) {
}

/* 0x80AC4AD0: executeState_Move (daEnWaterBubbleBullet_c::StateID_Move) */
static void wbb_executeState_Move(GM_CTX) {
    I2_FN(0x80AC4AD0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80AC4AF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80AC4B00u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    LFS(2, R(31) + AC_SPEED_X);
    R(3) = R(31);
    LFS(1, R(31) + AC_SPEED_Y);
    LFS(0, R(31) + AC_SPEED_Z);
    STFS(R(31) + 1504, 2);
    STFS(R(31) + 1508, 1);
    STFS(R(31) + 1512, 0);
    BL(0x80AC4B20u, hle_SomeStrangeModification);
    R(0) = gm_u32(R(31) + 1528);
    LFS(2, R(31) + 1504);
    LFS(1, R(31) + 1508);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(0, R(31) + 1512);
    STFS(R(31) + AC_SPEED_X, 2);
    STFS(R(31) + AC_SPEED_Y, 1);
    STFS(R(31) + AC_SPEED_Z, 0);
    if (CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = 0;
            R(3) = 1;
            gm_set_u32(R(31) + 1528, R(3));
            gm_set_u32(R(31) + 1468, R(0));
            gm_set_u32(R(31) + 1480, R(0));
            gm_set_u32(R(31) + 1492, R(0));
        }
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = 1;
            BL(0x80AC4B7Cu, hle_Delete__13dStageActor_cFUc);
        }
    }
}

/* 0x80AC4B90: dtor (vtable + 0x48) */
static void wbb_dtor(GM_CTX) {
    I2_FN(0x80AC4B90u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80AC4BC4u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x80AC4BD0u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80AC4BDCu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80AC4BE8u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80AC4BF8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80AC4C20: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, waterbubblebullet_static_init_c4c20: static initialiser of daEnWaterBubbleBullet_c: its state object Move 0x80B1C4D8 (vtable 0x80B0F32C, functions from 0x80B0F2E0, name 0x80B0F304) registered for destruction with 0x80AC4D30) */
static void wbb_staticInit(GM_CTX) {
    I2_FN(0x80AC4C20u);
    gptr sp = gm_frame_sp;
    R(7) = WBB_PROFILE;
    R(3) = WBB_PTMF;
    R(6) = WBB_PTMF + 12;
    R(5) = WBB_PTMF + 24;
    R(4) = WBB_STR_MOVE;
    NV_R(29, 0x80B20000u);
    NV_R(30, gm_u32(WBB_PTMF));
    R(10) = gm_u32(WBB_PTMF + 12);
    R(12) = gm_u32(WBB_PTMF + 4);
    R(11) = gm_u32(WBB_PTMF + 8);
    R(3) = WBB_BSS_C4D8;
    R(9) = gm_u32(WBB_PTMF + 16);
    R(8) = gm_u32(WBB_PTMF + 20);
    R(7) = gm_u32(WBB_PTMF + 24);
    R(6) = gm_u32(WBB_PTMF + 28);
    R(0) = gm_u32(WBB_PTMF + 32);
    gm_set_u32(sp + 8, R(30));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80AC4CA4u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B10000u);
    R(3) = WBB_BSS_C4D8;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, WBB_DATA_F32C);
    R(12) = gm_u32(sp + 36);
    R(4) = 0x80AC0000u;
    R(11) = gm_u32(sp + 40);
    R(5) = 0x80B20000u;
    R(10) = gm_u32(sp + 20);
    R(4) = D_80AC4D30;
    R(9) = gm_u32(sp + 24);
    R(5) = WBB_BSS_C4C8;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(WBB_BSS_C4D8, R(30));
    gm_set_u32(WBB_BSS_C4E4, R(31));
    gm_set_u32(WBB_BSS_C4E8, R(12));
    gm_set_u32(WBB_BSS_C4EC, R(11));
    gm_set_u32(WBB_BSS_C4F0, R(10));
    gm_set_u32(WBB_BSS_C4F4, R(9));
    gm_set_u32(WBB_BSS_C4F8, R(8));
    gm_set_u32(WBB_BSS_C4FC, R(7));
    gm_set_u32(WBB_BSS_C500, R(6));
    gm_set_u32(WBB_BSS_C504, R(0));
    BL(0x80AC4D10u, __register_global_object_809A2E40);
}

/* ================================================================== daEnWaterPaipo_c (wpp, linked 0x80AC4EB0-0x80AC587F) */

/* 0x80AC4EB0: the profile's build (EN_WATERPAIPO): new daEnWaterPaipo_c, its constructor inlined */
static void wpp_build(GM_CTX) {
    I2_FN(0x80AC4EB0u);
    R(3) = 1368;
    BL(0x80AC4EC8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80AC4ED8u, hle___ct__5dEn_cFv);
        R(4) = 0x80B10000u;
        R(3) = R(31) + 1316;
        R(4) = WPP_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80AC4EECu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1344, R(0));
        R(3) = R(31) + 1348;
        BL(0x80AC4EFCu, hle_fn_8016A2F0);
    }
    R(3) = R(31);
}

/* 0x80AC4F20: create (vtable + 0x8) */
static void wpp_create(GM_CTX) {
    I2_FN(0x80AC4F20u);
    NV_R(31, WPP_RO_5518);
    NV_R(30, R(3));
    BL(0x80AC4F44u, hle_fn_3_1221F0);
    LFS(2, WPP_RO_553C);
    R(4) = R(30);
    LFS(1, WPP_RO_5540);
    R(3) = R(30) + 328;
    LFS(0, WPP_RO_5544);
    R(5) = WPP_RO_5518;
    STFS(R(30) + AC_SCALE_X, 2);
    STFS(R(30) + AC_SCALE_Y, 2);
    STFS(R(30) + AC_SCALE_Z, 2);
    STFS(R(30) + 800, 1);
    STFS(R(30) + 804, 1);
    STFS(R(30) + 792, 0);
    STFS(R(30) + 796, 0);
    BL(0x80AC4F7Cu, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 328;
    BL(0x80AC4F84u, hle_ActivePhysics_AddToList);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(4) = 0x80B20000u;
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = WPP_BSS_C518;
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC4FA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80AC4FC0: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub, adjustFrmHeap */
static void wpp_f4FC0(GM_CTX) {
    I2_FN(0x80AC4FC0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80AC4FF4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = 0x80B10000u;
    R(3) = gm_u32(D_8042A038);
    NV_R(31, 0x80B10000u);
    R(5) = WPP_DATA_F370;
    R(4) = WPP_DATA_F380;
    R(3) = R(3) + 4;
    BL(0x80AC5014u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(4) = WPP_DATA_F380;
    BL(0x80AC5024u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1348;
    R(4) = sp + 8;
    R(5) = R(30) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80AC5044u, hle_fn_8016A3A0);
    R(3) = R(30) + 1348;
    BL(0x80AC504Cu, hle_sub_80064BD0);
    R(3) = R(30) + 1316;
    BL(0x80AC5054u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80AC5070: execute (vtable + 0x20) */
static void wpp_execute(GM_CTX) {
    I2_FN(0x80AC5070u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80AC5098u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80AC50A4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
}

/* 0x80AC50C0: draw (vtable + 0x2C) */
static void wpp_draw(GM_CTX) {
    I2_FN(0x80AC50C0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    R(5) = 1;
    LFS(0, WPP_RO_5548);
    R(4) = sp + 20;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_Y);
    STFS(R(3) + AC_POS_Z, 0);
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
    BL(0x80AC511Cu, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80AC5130u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 22);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80AC5144u, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 20);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80AC5158u, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80AC516Cu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80AC5178u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 220;
    BL(0x80AC5184u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80AC5190u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC51A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80AC51C0: deleteReady (vtable + 0x38) */
static void wpp_deleteReady(GM_CTX) {
}

/* 0x80AC51D0: doDelete (vtable + 0x14) */
static void wpp_doDelete(GM_CTX) {
    I2_FN(0x80AC51D0u);
    NV_R(31, R(3));
    BL(0x80AC51E8u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 1336);
    cr_cmp_u(ctx, 0, R(0), R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AC5208u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80AC5220: CreateIceActors (vtable + 0x22C) (the slot's base: CreateIceActors) */
static void wpp_CreateIceActors(GM_CTX) {
    I2_FN(0x80AC5220u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80AD0000u;
    R(5) = 1;
    R(6) = WPP_RO_5518;
    LFS(1, WPP_RO_553C);
    R(0) = 0;
    R(4) = sp + 32;
    LFS(0, WPP_RO_554C);
    LFS(4, R(3) + AC_POS_Z);
    LFS(3, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    R(3) = R(3) + 1156;
    STFS(sp + 20, 3);
    FS(2, F(2) - F(0));
    LFS(0, WPP_RO_5540);
    gm_set_u32(sp + 36, R(0));
    gm_set_u32(sp + 40, R(0));
    gm_set_u32(sp + 44, R(0));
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
    STFS(sp + 24, 2);
    STFS(sp + 28, 4);
    gm_set_u32(sp + 32, R(0));
    STFS(sp + 36, 3);
    STFS(sp + 40, 2);
    STFS(sp + 44, 4);
    STFS(sp + 8, 1);
    STFS(sp + 12, 1);
    STFS(sp + 16, 1);
    STFS(sp + 48, 1);
    STFS(sp + 52, 1);
    STFS(sp + 56, 1);
    STFS(sp + 60, 0);
    STFS(sp + 64, 0);
    STFS(sp + 68, 0);
    STFS(sp + 72, 0);
    STFS(sp + 76, 0);
    STFS(sp + 80, 0);
    STFS(sp + 84, 0);
    STFS(sp + 88, 0);
    BL(0x80AC52F4u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    R(4) = 0x809B0000u;
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x80AC5310u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x80AC5330: initializeState_Waki (daEnWaterPaipo_c::StateID_Waki) */
static void wpp_initializeState_Waki(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, WPP_RO_5540);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x80AC5350: finalizeState_Waki (daEnWaterPaipo_c::StateID_Waki) */
static void wpp_finalizeState_Waki(GM_CTX) {
}

/* 0x80AC5360: executeState_Waki (daEnWaterPaipo_c::StateID_Waki) */
static void wpp_executeState_Waki(GM_CTX) {
    I2_FN(0x80AC5360u);
    NV_R(31, R(3));
    BL(0x80AC5378u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80AC5380u, hle_doSpriteMovement);
    R(3) = 0x80430000u;
    LFS(0, R(31) + AC_POS_Y);
    R(3) = gm_u32(D_80429DD0);
    R(3) = R(3) + 0x90000u;
    LFS(1, R(3) - 316);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 0)) {
        STFS(R(31) + AC_POS_Y, 1);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = WPP_BSS_C558;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AC53BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80AC53D0: initializeState_Move (daEnWaterPaipo_c::StateID_Move) */
static void wpp_initializeState_Move(GM_CTX) {
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(1, WPP_RO_5540);
    R(5) = 0x80430000u;
    STFS(R(3) + AC_SPEED_X, 1);
    R(0) = 0;
    LFS(0, WPP_RO_5550);
    STFS(R(3) + AC_SPEED_Y, 1);
    R(4) = gm_u32(D_8042A100);
    LFS(1, R(4) + 2240);
    FU(1) = FU(1) & ~0x8000000000000000ull;
    STFS(R(3) + 284, 0);
    gm_set_u16(R(3) + 1360, R(0));
    F(0) = frsp(F(1));
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    STFS(R(3) + 244, 0);
}

/* 0x80AC5420: finalizeState_Move (daEnWaterPaipo_c::StateID_Move) */
static void wpp_finalizeState_Move(GM_CTX) {
}

/* 0x80AC5430: executeState_Move (daEnWaterPaipo_c::StateID_Move) */
static void wpp_executeState_Move(GM_CTX) {
    I2_FN(0x80AC5430u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80AC5448u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x80AC5450u, hle_doSpriteMovement);
    R(3) = (uint32_t)gm_s16(R(31) + 1360);
    R(4) = sp + 8;
    R(0) = R(3) + 768;
    gm_set_u16(R(31) + 1360, R(0));
    gm_set_u16(sp + 8, R(0));
    { uint32_t ea_ = R(4) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    R(3) = 0x80AD0000u;
    LFS(0, WPP_RO_5554);
    FS(1, F(0) * F(1));
    BL(0x80AC5478u, hle_SinFIdx__Q24nw4r4mathFf);
    R(4) = 0x80430000u;
    R(3) = 0x80AD0000u;
    LFS(0, WPP_RO_5558);
    R(4) = gm_u32(D_80429DD0);
    FS(0, F(0) * F(1));
    R(3) = R(4) + 0x90000u;
    LFS(1, R(3) - 316);
    FS(0, F(1) + F(0));
    STFS(R(31) + AC_POS_Y, 0);
}

/* 0x80AC54B0: hitCallback_HipAttk (vtable + 0x118) */
static void wpp_hitCallback_HipAttk(GM_CTX) {
    R(3) = 0;
}

/* 0x80AC54C0: dtor (vtable + 0x48) */
static void wpp_dtor(GM_CTX) {
    I2_FN(0x80AC54C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1348;
        BL(0x80AC54F0u, hle_fn_8016A340);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80AC54FCu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80AC5508u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80AC5518u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80AC5540: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, waterpaipo_static_init_c5540: static initialiser of daEnWaterPaipo_c: its state objects Waki 0x80B1C518 and Move 0x80B1C558 (vtable 0x80B0F690, functions from 0x80B0F608), named (0x80B0F650, 0x80B0F670) and registered for destruction with 0x80AC5700) */
static void wpp_staticInit(GM_CTX) {
    I2_FN(0x80AC5540u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B10000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, WPP_PROFILE);
    R(3) = WPP_PTMF;
    NV_R(27, gm_u32(WPP_PTMF));
    R(6) = WPP_PTMF + 12;
    R(5) = WPP_PTMF + 24;
    R(12) = gm_u32(WPP_PTMF + 4);
    NV_R(28, WPP_BSS_C508);
    R(11) = gm_u32(WPP_PTMF + 8);
    R(4) = WPP_STR_WAKI;
    R(10) = gm_u32(WPP_PTMF + 12);
    R(3) = WPP_BSS_C518;
    R(9) = gm_u32(WPP_PTMF + 16);
    R(8) = gm_u32(WPP_PTMF + 20);
    R(7) = gm_u32(WPP_PTMF + 24);
    R(6) = gm_u32(WPP_PTMF + 28);
    R(0) = gm_u32(WPP_PTMF + 32);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80AC55C4u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B10000u);
    R(3) = WPP_BSS_C518;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, WPP_DATA_F690);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x80AC0000u);
    R(11) = gm_u32(sp + 76);
    R(4) = D_80AC5700;
    R(10) = gm_u32(sp + 56);
    R(5) = WPP_BSS_C508;
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(WPP_BSS_C518, R(30));
    gm_set_u32(WPP_BSS_C524, R(27));
    gm_set_u32(WPP_BSS_C528, R(12));
    gm_set_u32(WPP_BSS_C52C, R(11));
    gm_set_u32(WPP_BSS_C530, R(10));
    gm_set_u32(WPP_BSS_C534, R(9));
    gm_set_u32(WPP_BSS_C538, R(8));
    gm_set_u32(WPP_BSS_C53C, R(7));
    gm_set_u32(WPP_BSS_C540, R(6));
    gm_set_u32(WPP_BSS_C544, R(0));
    BL(0x80AC562Cu, __register_global_object_809A2E40);
    R(3) = WPP_PTMF + 36;
    R(6) = WPP_PTMF + 48;
    R(5) = WPP_PTMF + 60;
    NV_R(27, gm_u32(WPP_PTMF + 36));
    R(12) = gm_u32(WPP_PTMF + 40);
    R(4) = WPP_STR_MOVE;
    R(11) = gm_u32(WPP_PTMF + 44);
    R(3) = WPP_BSS_C558;
    R(10) = gm_u32(WPP_PTMF + 48);
    R(9) = gm_u32(WPP_PTMF + 52);
    R(8) = gm_u32(WPP_PTMF + 56);
    R(7) = gm_u32(WPP_PTMF + 60);
    R(6) = gm_u32(WPP_PTMF + 64);
    R(0) = gm_u32(WPP_PTMF + 68);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80AC568Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = WPP_BSS_C558;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = D_80AC5700;
    R(10) = gm_u32(sp + 20);
    R(5) = WPP_BSS_C548;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(WPP_BSS_C558, R(30));
    gm_set_u32(WPP_BSS_C564, R(29));
    gm_set_u32(WPP_BSS_C568, R(12));
    gm_set_u32(WPP_BSS_C56C, R(11));
    gm_set_u32(WPP_BSS_C570, R(10));
    gm_set_u32(WPP_BSS_C574, R(9));
    gm_set_u32(WPP_BSS_C578, R(8));
    gm_set_u32(WPP_BSS_C57C, R(7));
    gm_set_u32(WPP_BSS_C580, R(6));
    gm_set_u32(WPP_BSS_C584, R(0));
    BL(0x80AC56E8u, __register_global_object_809A2E40);
    R(11) = sp + 112;
}

/* ================================================================== daEnWaterPakkun_c (wtp, linked 0x80AC5880-0x80AC783F) */

/* 0x80AC5880: the profile's build (EN_WATERPAKKUN): new daEnWaterPakkun_c, its constructor inlined */
static void wtp_build(GM_CTX) {
    I2_FN(0x80AC5880u);
    gptr sp = gm_frame_sp;
    R(3) = 2136;
    BL(0x80AC589Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80AC58ACu, hle___ct__5dEn_cFv);
        R(4) = 0x80B10000u;
        R(3) = R(29) + 1316;
        R(4) = WTP_VTABLE;
        gm_set_u32(R(29) + FB_VTABLE, R(4));
        BL(0x80AC58C0u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1344, R(30));
        R(3) = R(29) + 1348;
        BL(0x80AC58D0u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(28, R(29) + 1412);
        R(3) = R(28);
        BL(0x80AC58DCu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = 0x80AD0000u;
        NV_R(27, R(29) + 1536);
        R(3) = WTP_DATA_5DC0;
        gm_set_u32(R(28) + 0, R(3));
        R(3) = R(27);
        gm_set_u16(R(29) + 1468, R(30));
        gm_set_u16(R(29) + 1470, R(30));
        gm_set_u32(R(29) + 1512, R(30));
        gm_set_u32(R(29) + 1520, R(30));
        BL(0x80AC5904u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(27) + 276, R(30));
        NV_R(31, 0x80310000u);
        NV_R(28, R(29) + 1832);
        gm_set_u32(R(27) + 280, R(30));
        NV_R(31, D_80310ED8);
        R(3) = R(28);
        gm_set_u8(R(27) + 284, R(30));
        gm_set_u8(R(27) + 285, R(30));
        gm_set_u32(R(27) + 288, R(30));
        gm_set_u32(R(27) + 292, R(30));
        gm_set_u32(R(27) + 0, R(31));
        BL(0x80AC5934u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(28) + 276, R(30));
        gm_set_u32(R(28) + 280, R(30));
        gm_set_u8(R(28) + 284, R(30));
        gm_set_u8(R(28) + 285, R(30));
        gm_set_u32(R(28) + 288, R(30));
        gm_set_u32(R(28) + 292, R(30));
        gm_set_u32(R(28) + 0, R(31));
    }
    R(3) = R(29);
    R(11) = sp + 32;
}

/* 0x80AC5970: create (vtable + 0x8) */
static void wtp_create(GM_CTX) {
    I2_FN(0x80AC5970u);
    NV_R(31, WTP_RO_5560);
    NV_R(30, R(3));
    BL(0x80AC5994u, hle_fn_3_122D10);
    LFS(1, R(30) + AC_POS_Y);
    R(0) = 16384;
    LFS(0, WTP_RO_55D0);
    R(4) = R(30) + 1472;
    LFS(5, WTP_RO_55C0);
    LFS(3, WTP_RO_55CC);
    FS(2, F(1) - F(0));
    LFS(4, WTP_RO_55C4);
    LFS(0, WTP_RO_55C8);
    STFS(R(30) + 208, 5);
    LFS(1, R(30) + AC_POS_X);
    STFS(R(30) + 212, 4);
    R(3) = gm_u8(R(30) + 911);
    STFS(R(30) + 216, 5);
    STFS(R(30) + 800, 5);
    STFS(R(30) + 804, 4);
    STFS(R(30) + 792, 0);
    STFS(R(30) + 796, 0);
    gm_set_u16(R(30) + AC_ANGLE_Y, R(0));
    STFS(R(30) + AC_SCALE_X, 3);
    STFS(R(30) + AC_SCALE_Y, 3);
    STFS(R(30) + AC_SCALE_Z, 3);
    BL(0x80AC59F0u, checkWater__5dBc_cFffUcPf_80075270);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x80AC5A00u, hle_Delete__7fBase_cFv);
        R(3) = 0;
    } else {
        LFS(2, R(30) + 1472);
        R(0) = 0;
        LFS(0, WTP_RO_55D4);
        R(7) = 0x80430000u;
        LFS(1, WTP_RO_55C0);
        R(3) = R(30) + 1156;
        FS(2, F(2) - F(0));
        LFS(0, WTP_RO_55D8);
        gm_set_u16(R(30) + 1468, R(0));
        R(4) = 0;
        R(5) = 0;
        R(6) = 1;
        gm_set_u16(R(30) + 1470, R(0));
        STFS(R(30) + AC_POS_Y, 2);
        STFS(R(30) + AC_SPEED_X, 1);
        STFS(R(30) + AC_SPEED_Y, 1);
        STFS(R(30) + AC_SPEED_Z, 1);
        STFS(R(30) + 284, 0);
        R(7) = gm_u32(D_8042A100);
        LFS(0, R(7) + 2240);
        FU(0) = FU(0) & ~0x8000000000000000ull;
        F(0) = frsp(F(0));
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        STFS(R(30) + 244, 0);
        BL(0x80AC5A6Cu, setSomething__11freezeMgr_cFUiUiUi_800B86F0);
        R(4) = R(30);
        R(3) = R(30) + 328;
        R(5) = WTP_RO_5560;
        BL(0x80AC5A7Cu, hle_ActivePhysics_InitWithStruct);
        R(3) = R(30) + 328;
        BL(0x80AC5A84u, hle_ActivePhysics_AddToList);
        R(3) = R(30);
        BL(0x80AC5A8Cu, hle_fn_3_123450);
        gm_set_u32(R(30) + 1520, R(3));
        R(3) = R(30);
        LFS(1, WTP_RO_55C0);
        R(4) = 1;
        BL(0x80AC5AA0u, hle_fn_3_1237A0);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = WTP_BSS_C598;
        ctx->ctr = R(12);
        { ctx->lr = 0x80AC5ABCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x80AC5AE0: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. */
static void wtp_f5AE0(GM_CTX) {
    I2_FN(0x80AC5AE0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, WTP_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80AC5B20u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = WTP_DATA_F6F0;
    R(3) = gm_u32(D_8042A038);
    R(4) = WTP_DATA_F708;
    R(3) = R(3) + 4;
    BL(0x80AC5B38u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = WTP_DATA_F708;
    BL(0x80AC5B48u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80AC5B6Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x80AC5B74u, hle_sub_80064BD0);
    R(3) = R(29) + 1344;
    R(4) = WTP_DATA_F718;
    BL(0x80AC5B80u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80AC5BA0u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1316;
    BL(0x80AC5BA8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80AC5BD0: execute (vtable + 0x20) */
static void wtp_execute(GM_CTX) {
    I2_FN(0x80AC5BD0u);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 912);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AC5C04u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_80358004;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AC5C1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x80AC5C40u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            NV_R(31, 0x80B20000u);
            R(4) = WTP_BSS_C698;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80AC5C58u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = R(30);
                BL(0x80AC5C70u, hle_fn_3_123630);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(30) + FB_VTABLE);
                    R(3) = R(30);
                    R(4) = WTP_BSS_C698;
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80AC5C90u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
    }
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC5CA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 1512);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = 0;
        BL(0x80AC5CBCu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    }
    R(3) = 1;
}

/* 0x80AC5CE0: draw (vtable + 0x2C) */
static void wtp_draw(GM_CTX) {
    I2_FN(0x80AC5CE0u);
    { uint32_t ea_ = R(3) + 1348; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC5CFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80AC5D10: deleteReady (vtable + 0x38) */
static void wtp_deleteReady(GM_CTX) {
}

/* 0x80AC5D20: doDelete (vtable + 0x14) */
static void wtp_doDelete(GM_CTX) {
    I2_FN(0x80AC5D20u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 912);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + 1520);
        BL(0x80AC5D48u, hle_search__7fBase_cFUi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            BL(0x80AC5D54u, hle_Delete__7fBase_cFv);
            R(0) = 0;
            gm_set_u32(R(31) + 1520, R(0));
        }
    }
    R(3) = 1;
}

/* 0x80AC5D80: (by use) calls fn_80064AF0, PSMTXTrans, applyRotationY, PSMTXConcat, applyRotationX, applyRotationZ ..; 1 call to the row's own */
static void wtp_f5D80(GM_CTX) {
    I2_FN(0x80AC5D80u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, WTP_RO_5560);
    NV_R(30, R(3));
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 40, 2);
    STFS(sp + 44, 1);
    STFS(sp + 48, 0);
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
    gm_set_u16(sp + 20, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
    gm_set_u16(sp + 22, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    R(3) = sp + 40;
    gm_set_u16(sp + 24, R(0));
    BL(0x80AC5DE0u, hle_fn_80064AF0);
    LFS(3, sp + 48);
    R(3) = R(30) + 124;
    LFS(2, sp + 44);
    LFS(1, sp + 40);
    BL(0x80AC5DF4u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 22);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80AC5E08u, hle_applyRotationY__4mMtxFPs);
    LFS(1, WTP_RO_55C0);
    R(3) = sp + 104;
    LFS(2, WTP_RO_55C4);
    FU(3) = FU(1);
    BL(0x80AC5E1Cu, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 104;
    R(5) = R(3);
    BL(0x80AC5E2Cu, PSMTXConcat_801C0540);
    R(0) = gm_u16(sp + 20);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80AC5E40u, hle_applyRotationX__4mMtxFPs);
    LFS(1, WTP_RO_55C0);
    R(3) = sp + 56;
    LFS(2, WTP_RO_55DC);
    FU(3) = FU(1);
    BL(0x80AC5E54u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 56;
    R(5) = R(3);
    BL(0x80AC5E64u, PSMTXConcat_801C0540);
    R(0) = gm_u16(sp + 24);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80AC5E78u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 124;
    BL(0x80AC5E84u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(2, R(30) + 1132);
    R(3) = R(30) + 1348;
    LFS(1, R(30) + 1128);
    R(4) = sp + 28;
    LFS(0, R(30) + 1124);
    STFS(sp + 28, 0);
    STFS(sp + 32, 1);
    STFS(sp + 36, 2);
    BL(0x80AC5EA8u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1348;
    R(4) = 0;
    BL(0x80AC5EB4u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(30);
    BL(0x80AC5EBCu, hle_fn_3_123110);
}

/* 0x80AC5EE0: (by use) calls getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130 */
static void wtp_f5EE0(GM_CTX) {
    I2_FN(0x80AC5EE0u);
    gptr sp = gm_frame_sp;
    R(4) = 2;
    R(5) = sp + 8;
    NV_R(31, R(3));
    R(3) = R(3) + 1348;
    BL(0x80AC5F04u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 8;
    R(4) = R(31) + 1524;
    BL(0x80AC5F10u, hle_fn_8016F130);
}

/* 0x80AC5F30: Normal_VsYoshiHitCheck (vtable + 0xFC) */
static void wtp_Normal_VsYoshiHitCheck(GM_CTX) {
    I2_FN(0x80AC5F30u);
    R(6) = 1;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x80AC5F5Cu, hle_usedForDeterminingStatePress_or_playerCollision);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(29);
        R(4) = R(30);
        R(5) = R(31);
        BL(0x80AC5F74u, yoshiCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics_80095C80);
    }
}

/* 0x80AC5F90: hitCallback_YoshiHipAttk (vtable + 0x11C) */
static void wtp_hitCallback_YoshiHipAttk(GM_CTX) {
    I2_FN(0x80AC5F90u);
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    R(4) = R(31);
    BL(0x80AC5FB4u, fn_80096CA0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(4) = R(31);
    R(12) = gm_u32(R(12) + 600);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC5FCCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80AC5FF0: hitCallback_Ice (vtable + 0x134) */
static void wtp_hitCallback_Ice(GM_CTX) {
    I2_FN(0x80AC5FF0u);
    R(0) = gm_u32(R(3) + 1168);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(5) = 0x80AD0000u;
        R(4) = 0x80360000u;
        LFS(1, R(3) + AC_POS_Y);
        R(4) = D_80358004;
        LFS(0, WTP_RO_55E0);
        FS(0, F(1) + F(0));
        STFS(R(3) + AC_POS_Y, 0);
        R(12) = gm_u32(R(3) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AC6034u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80AC6050: CreateIceActors (vtable + 0x22C) (the slot's base: CreateIceActors) */
static void wtp_CreateIceActors(GM_CTX) {
    I2_FN(0x80AC6050u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80AD0000u;
    R(5) = 1;
    R(6) = WTP_RO_5560;
    LFS(1, WTP_RO_55E8);
    R(0) = 0;
    R(4) = sp + 32;
    LFS(0, WTP_RO_55E4);
    LFS(4, R(3) + AC_POS_Z);
    LFS(3, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    R(3) = R(3) + 1156;
    STFS(sp + 20, 3);
    FS(2, F(2) - F(0));
    LFS(0, WTP_RO_55C0);
    gm_set_u32(sp + 36, R(0));
    gm_set_u32(sp + 40, R(0));
    gm_set_u32(sp + 44, R(0));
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
    STFS(sp + 24, 2);
    STFS(sp + 28, 4);
    gm_set_u32(sp + 32, R(0));
    STFS(sp + 36, 3);
    STFS(sp + 40, 2);
    STFS(sp + 44, 4);
    STFS(sp + 8, 1);
    STFS(sp + 12, 1);
    STFS(sp + 16, 1);
    STFS(sp + 48, 1);
    STFS(sp + 52, 1);
    STFS(sp + 56, 1);
    STFS(sp + 60, 0);
    STFS(sp + 64, 0);
    STFS(sp + 68, 0);
    STFS(sp + 72, 0);
    STFS(sp + 76, 0);
    STFS(sp + 80, 0);
    STFS(sp + 84, 0);
    STFS(sp + 88, 0);
    BL(0x80AC6124u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    R(4) = 0x809B0000u;
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x80AC6140u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x80AC6160: (by use) calls SinFIdx__Q24nw4r4mathFf */
static void wtp_f6160(GM_CTX) {
    I2_FN(0x80AC6160u);
    gptr sp = gm_frame_sp;
    R(5) = sp + 10;
    NV_R(31, WTP_RO_5560);
    NV_R(30, R(3));
    R(4) = (uint32_t)gm_s16(R(3) + 1468);
    R(0) = R(4) + 768;
    gm_set_u16(R(3) + 1468, R(0));
    gm_set_u16(sp + 10, R(0));
    { uint32_t ea_ = R(5) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, WTP_RO_55EC);
    FS(1, F(0) * F(1));
    BL(0x80AC61A4u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(2, R(30) + 1472);
    R(4) = sp + 8;
    LFS(0, WTP_RO_55D4);
    R(3) = (uint32_t)gm_s16(R(30) + 1470);
    FS(0, F(2) - F(0));
    R(0) = R(3) + 512;
    gm_set_u16(R(30) + 1470, R(0));
    FS(0, F(0) + F(1));
    STFS(R(30) + AC_POS_Y, 0);
    gm_set_u16(sp + 8, R(0));
    { uint32_t ea_ = R(4) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, WTP_RO_55EC);
    FS(1, F(0) * F(1));
    BL(0x80AC61DCu, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(2, WTP_RO_55F4);
    LFS(0, WTP_RO_55F0);
    FS(1, F(2) * F(1));
    FS(0, F(0) + F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 20);
    gm_set_u16(R(30) + AC_ANGLE_Y, R(0));
}

/* 0x80AC6220: (by use) calls createChild */
static void wtp_f6220(GM_CTX) {
    I2_FN(0x80AC6220u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    R(5) = 0;
    R(6) = sp + 8;
    LFS(1, WTP_RO_55F8);
    R(7) = 0;
    NV_R(31, R(3));
    R(4) = R(31);
    R(8) = 0;
    LFS(0, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_X);
    FS(0, F(1) + F(0));
    STFS(sp + 8, 2);
    R(3) = 333;
    STFS(sp + 12, 0);
    STFS(sp + 16, 3);
    BL(0x80AC6274u, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 0);
        gm_set_u32(R(3) + 1392, R(0));
        R(3) = gm_u32(R(3) + 0);
    } else {
        R(3) = 0;
    }
}

/* 0x80AC62B0: (by use) calls search */
static void wtp_f62B0(GM_CTX) {
    I2_FN(0x80AC62B0u);
    R(3) = gm_u32(R(3) + 1520);
    BL(0x80AC62C4u, hle_search__7fBase_cFUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u32(R(3) + 1360, R(0));
    }
}

/* 0x80AC62F0: (by use) calls search */
static void wtp_f62F0(GM_CTX) {
    I2_FN(0x80AC62F0u);
    R(3) = gm_u32(R(3) + 1520);
    BL(0x80AC6304u, hle_search__7fBase_cFUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u32(R(3) + 1364, R(0));
    }
}

/* 0x80AC6330: (by use) calls copyExEffectParam__Q23mEf8effect_cFv; 2 virtual / pointer calls */
static void wtp_f6330(GM_CTX) {
    I2_FN(0x80AC6330u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80AD0000u;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(5) = WTP_RO_5560;
    LFS(0, WTP_RO_55CC);
    NV_R(31, R(3));
    STFS(sp + 8, 0);
    STFS(sp + 12, 0);
    STFS(sp + 16, 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(1, WTP_RO_55F8);
        LFS(0, R(3) + AC_POS_Y);
        LFS(3, R(4) + AC_POS_Y);
        FS(4, F(1) + F(0));
        LFS(2, WTP_RO_5600);
        LFS(1, WTP_RO_5604);
        LFS(0, WTP_RO_55FC);
        FS(3, F(3) - F(4));
        FS(2, F(2) * F(3));
        FS(1, F(2) / F(1));
        FS(0, F(0) + F(1));
        STFS(sp + 12, 0);
    }
    R(12) = gm_u32(R(3) + 1536);
    R(4) = WTP_DATA_F71C;
    R(6) = R(3) + 1524;
    R(12) = gm_u32(R(12) + 160);
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    R(3) = R(3) + 1536;
    { ctx->lr = 0x80AC63C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1536);
    R(3) = R(31) + 1536;
    R(4) = sp + 8;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 124);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC63DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1536;
    BL(0x80AC63E4u, copyExEffectParam__Q23mEf8effect_cFv_8016CFD0);
}

/* 0x80AC6400: (by use) calls search; 8 virtual / pointer calls */
static void wtp_f6400(GM_CTX) {
    I2_FN(0x80AC6400u);
    R(3) = gm_u32(R(3) + 1520);
    BL(0x80AC6420u, hle_search__7fBase_cFUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = 1;
    } else {
        { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
        NV_R(30, 1);
        NV_R(29, 1);
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AC644Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_80357BF4;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AC6464u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x80AC6488u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = D_80998A18;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80AC64A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                NV_R(29, 0);
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x80AC64D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = D_809989D8;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80AC64E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                NV_R(30, 0);
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = 1;
        } else {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x80AC6520u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = D_80358004;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80AC6538u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(3) = rotl32(R(0), 1) & 0x1u;
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(3) = rotl32(R(0), 1) & 0x1u;
        }
    }
}

/* 0x80AC6570: (by use) calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf */
static void wtp_f6570(GM_CTX) {
    I2_FN(0x80AC6570u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80AD0000u;
    R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
    R(5) = WTP_RO_5590;
    FU(31) = FU(1);
    NV_R(31, R(3));
    gm_set_u32(R(3) + 1508, R(4));
    R(3) = R(3) + 1344;
    { uint32_t ea_ = R(5) + R(0); R(4) = gm_u32(ea_); R(5) = ea_; }
    gm_set_u32(sp + 16, R(4));
    R(0) = gm_u32(R(5) + 4);
    gm_set_u32(sp + 20, R(0));
    BL(0x80AC65B8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1412;
    R(6) = gm_u32(sp + 20);
    R(4) = R(31) + 1348;
    R(5) = sp + 8;
    BL(0x80AC65D0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FU(1) = FU(31);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 1412;
    BL(0x80AC65E0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80AD0000u;
    R(3) = R(31) + 1412;
    LFS(1, WTP_RO_55CC);
    BL(0x80AC65F0u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x80AC6610: initializeState_FooRise (daEnWaterPakkun_c::StateID_FooRise) */
static void wtp_initializeState_FooRise(GM_CTX) {
    R(4) = 0;
    R(0) = 240;
    gm_set_u32(R(3) + 1516, R(4));
    gm_set_u32(R(3) + 1476, R(0));
}

/* 0x80AC6630: finalizeState_FooRise (daEnWaterPakkun_c::StateID_FooRise) */
static void wtp_finalizeState_FooRise(GM_CTX) {
}

/* 0x80AC6640: executeState_FooRise (daEnWaterPakkun_c::StateID_FooRise) */
static void wtp_executeState_FooRise(GM_CTX) {
    I2_FN(0x80AC6640u);
    NV_R(31, WTP_RO_5560);
    NV_R(29, R(3));
    R(3) = gm_u32(R(3) + 1520);
    BL(0x80AC666Cu, hle_search__7fBase_cFUi);
    R(0) = gm_u32(R(29) + 1516);
    NV_R(30, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(2, WTP_RO_55F8);
            LFS(1, R(29) + AC_POS_Y);
            LFS(0, WTP_RO_5608);
            FS(1, F(2) + F(1));
            LFS(2, R(3) + AC_POS_Y);
            FS(0, F(0) + F(1));
            cr_fcmp(ctx, 0, F(2), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                LFS(1, WTP_RO_55C0);
                R(3) = R(29) + 1412;
                BL(0x80AC66B4u, hle_querySomething__Q23m3d6fanm_cFv);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    LFS(1, WTP_RO_560C);
                    R(3) = R(29);
                    R(4) = 1;
                    BL(0x80AC66CCu, hle_fn_3_1237A0);
                    R(0) = 1;
                    gm_set_u32(R(29) + 1516, R(0));
                }
            }
        }
    }
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC66E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x80AC66F0u, hle_HandleXSpeed);
    R(3) = R(29);
    BL(0x80AC66F8u, hle_doSpriteMovement);
    R(3) = R(29);
    BL(0x80AC6700u, hle_fn_3_123390);
    R(3) = R(29);
    R(4) = R(30);
    BL(0x80AC670Cu, hle_fn_3_123560);
    R(3) = gm_u32(R(29) + 1476);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(29) + 1476, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(3) = R(29);
        BL(0x80AC6724u, hle_fn_3_123520);
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 212);
        R(4) = WTP_BSS_C5D8;
        ctx->ctr = R(12);
        { ctx->lr = 0x80AC6740u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AC6754u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80AC6770: initializeState_FooRise_End (daEnWaterPakkun_c::StateID_FooRise_End) */
static void wtp_initializeState_FooRise_End(GM_CTX) {
    R(0) = 85;
    gm_set_u32(R(3) + 1504, R(0));
}

/* 0x80AC6780: finalizeState_FooRise_End (daEnWaterPakkun_c::StateID_FooRise_End) */
static void wtp_finalizeState_FooRise_End(GM_CTX) {
}

/* 0x80AC6790: executeState_FooRise_End (daEnWaterPakkun_c::StateID_FooRise_End) */
static void wtp_executeState_FooRise_End(GM_CTX) {
    I2_FN(0x80AC6790u);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1520);
    BL(0x80AC67B0u, hle_search__7fBase_cFUi);
    R(0) = gm_u32(R(30) + 1504);
    NV_R(31, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 1)) {
        { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        gm_set_u32(R(30) + 1504, R(0));
        if (CR_BIT(ctx, 2)) {
            R(4) = 0x80AD0000u;
            R(3) = R(30);
            LFS(1, WTP_RO_560C);
            R(4) = 2;
            BL(0x80AC67E0u, hle_fn_3_1237A0);
        }
    }
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC67F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80AC67FCu, hle_HandleXSpeed);
    R(3) = R(30);
    BL(0x80AC6804u, hle_doSpriteMovement);
    R(3) = R(30);
    BL(0x80AC680Cu, hle_fn_3_123390);
    R(3) = R(30);
    R(4) = R(31);
    BL(0x80AC6818u, hle_fn_3_123560);
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC682Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80998958;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC6844u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = WTP_BSS_C618;
        ctx->ctr = R(12);
        { ctx->lr = 0x80AC6870u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80AC6890: initializeState_FooFall (daEnWaterPakkun_c::StateID_FooFall) */
static void wtp_initializeState_FooFall(GM_CTX) {
    R(4) = 0;
    R(0) = 240;
    gm_set_u32(R(3) + 1516, R(4));
    gm_set_u32(R(3) + 1480, R(0));
}

/* 0x80AC68B0: finalizeState_FooFall (daEnWaterPakkun_c::StateID_FooFall) */
static void wtp_finalizeState_FooFall(GM_CTX) {
}

/* 0x80AC68C0: executeState_FooFall (daEnWaterPakkun_c::StateID_FooFall) */
static void wtp_executeState_FooFall(GM_CTX) {
    I2_FN(0x80AC68C0u);
    NV_R(31, WTP_RO_5560);
    NV_R(29, R(3));
    R(3) = gm_u32(R(3) + 1520);
    BL(0x80AC68ECu, hle_search__7fBase_cFUi);
    R(0) = gm_u32(R(29) + 1516);
    NV_R(30, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(2, WTP_RO_55F8);
            LFS(1, R(29) + AC_POS_Y);
            LFS(0, WTP_RO_5608);
            FS(1, F(2) + F(1));
            LFS(2, R(3) + AC_POS_Y);
            FS(0, F(0) + F(1));
            cr_fcmp(ctx, 0, F(2), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                LFS(1, WTP_RO_55C0);
                R(3) = R(29) + 1412;
                BL(0x80AC6934u, hle_querySomething__Q23m3d6fanm_cFv);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    LFS(1, WTP_RO_560C);
                    R(3) = R(29);
                    R(4) = 0;
                    BL(0x80AC694Cu, hle_fn_3_1237A0);
                    R(0) = 1;
                    gm_set_u32(R(29) + 1516, R(0));
                }
            }
        }
    }
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC6968u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x80AC6970u, hle_HandleXSpeed);
    R(3) = R(29);
    BL(0x80AC6978u, hle_doSpriteMovement);
    R(3) = R(29);
    BL(0x80AC6980u, hle_fn_3_123390);
    R(3) = R(29);
    R(4) = R(30);
    BL(0x80AC698Cu, hle_fn_3_123560);
    R(3) = gm_u32(R(29) + 1480);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(29) + 1480, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(3) = R(29);
        BL(0x80AC69A4u, hle_fn_3_1234E0);
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 212);
        R(4) = WTP_BSS_C658;
        ctx->ctr = R(12);
        { ctx->lr = 0x80AC69C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AC69D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80AC69F0: initializeState_FooFall_End (daEnWaterPakkun_c::StateID_FooFall_End) */
static void wtp_initializeState_FooFall_End(GM_CTX) {
    R(0) = 85;
    gm_set_u32(R(3) + 1504, R(0));
}

/* 0x80AC6A00: finalizeState_FooFall_End (daEnWaterPakkun_c::StateID_FooFall_End) */
static void wtp_finalizeState_FooFall_End(GM_CTX) {
}

/* 0x80AC6A10: executeState_FooFall_End (daEnWaterPakkun_c::StateID_FooFall_End) */
static void wtp_executeState_FooFall_End(GM_CTX) {
    I2_FN(0x80AC6A10u);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1520);
    BL(0x80AC6A30u, hle_search__7fBase_cFUi);
    R(0) = gm_u32(R(30) + 1504);
    NV_R(31, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 1)) {
        { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        gm_set_u32(R(30) + 1504, R(0));
        if (CR_BIT(ctx, 2)) {
            R(4) = 0x80AD0000u;
            R(3) = R(30);
            LFS(1, WTP_RO_560C);
            R(4) = 2;
            BL(0x80AC6A60u, hle_fn_3_1237A0);
        }
    }
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC6A74u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80AC6A7Cu, hle_HandleXSpeed);
    R(3) = R(30);
    BL(0x80AC6A84u, hle_doSpriteMovement);
    R(3) = R(30);
    BL(0x80AC6A8Cu, hle_fn_3_123390);
    R(3) = R(30);
    R(4) = R(31);
    BL(0x80AC6A98u, hle_fn_3_123560);
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC6AACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_809988D8;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC6AC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = WTP_BSS_C598;
        ctx->ctr = R(12);
        { ctx->lr = 0x80AC6AF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80AC6B10: initializeState_Hurry (daEnWaterPakkun_c::StateID_Hurry) */
static void wtp_initializeState_Hurry(GM_CTX) {
    I2_FN(0x80AC6B10u);
    R(4) = 0x80AD0000u;
    LFS(1, WTP_RO_55C0);
    R(4) = 3;
    NV_R(31, R(3));
    BL(0x80AC6B34u, hle_fn_3_1237A0);
    R(0) = 0;
    gm_set_u32(R(31) + 1496, R(0));
}

/* 0x80AC6B50: finalizeState_Hurry (daEnWaterPakkun_c::StateID_Hurry) */
static void wtp_finalizeState_Hurry(GM_CTX) {
}

/* 0x80AC6B60: executeState_Hurry (daEnWaterPakkun_c::StateID_Hurry) */
static void wtp_executeState_Hurry(GM_CTX) {
    I2_FN(0x80AC6B60u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80AC6B88u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80AC6B90u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x80AC6B98u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x80AC6BA0u, hle_fn_3_123390);
    R(12) = gm_u32(R(31) + 1832);
    R(4) = 0x80B10000u;
    R(3) = R(31) + 1832;
    R(6) = R(31) + 1524;
    R(12) = gm_u32(R(12) + 160);
    R(4) = WTP_DATA_F730;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC6BCCu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80AC6BE0: initializeState_DieFall (vtable + 0x178) */
static void wtp_initializeState_DieFall(GM_CTX) {
    I2_FN(0x80AC6BE0u);
    gptr sp = gm_frame_sp;
    NV_R(31, WTP_RO_5560);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1508);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if (!CR_BIT(ctx, 2)) {
        LFS(1, WTP_RO_55C0);
        R(4) = 2;
        BL(0x80AC6C18u, hle_fn_3_1237A0);
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC6C2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u8(R(30) + 1072);
    R(7) = 0;
    R(5) = gm_u32(R(30) + 1064);
    R(3) = WTP_RO_5610;
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    LFS(2, WTP_RO_55C0);
    LFS(1, WTP_RO_5618);
    cr_cmp_s(ctx, 0, (int32_t)R(5), -1);
    LFS(3, R(3) + R(0));
    LFS(0, WTP_RO_561C);
    R(6) = gm_u8(R(30) + 1073);
    gm_set_u32(R(30) + 628, R(7));
    R(6) = (uint32_t)(int8_t)R(6);
    gm_set_u8(R(30) + 1113, R(4));
    gm_set_u8(R(30) + 840, R(4));
    STFS(R(30) + 284, 2);
    STFS(R(30) + 276, 1);
    STFS(R(30) + AC_SPEED_X, 3);
    STFS(R(30) + AC_SPEED_Y, 2);
    STFS(R(30) + AC_SPEED_Z, 2);
    STFS(R(30) + 244, 2);
    STFS(R(30) + 248, 0);
    STFS(R(30) + 252, 2);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(6), 0x3u);
        if (!CR_BIT(ctx, 1)) {
            R(3) = 0x80430000u;
            R(4) = 0x80430000u;
            R(7) = 0x80430000u;
            LFS(1, D_8042CC88);
            R(3) = gm_u32(D_8042A050);
            R(4) = R(30);
            LFS(2, D_8042CC8C);
            BL(0x80AC6CB4u, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
        }
    }
    R(0) = 1;
    gm_set_u32(R(30) + 1512, R(0));
    R(4) = R(30);
    R(3) = R(30) + 492;
    R(7) = WTP_RO_5584;
    R(5) = 0;
    R(6) = 0;
    BL(0x80AC6CD4u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(0) = 720;
    gm_set_u16(R(30) + 1280, R(0));
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(D_80429D5C));
    R(4) = R(30) + 172;
    BL(0x80AC6CF0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 433;
    R(6) = 0;
    BL(0x80AC6D04u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x80AC6D20: finalizeState_DieFall (vtable + 0x180) */
static void wtp_finalizeState_DieFall(GM_CTX) {
}

/* 0x80AC6D30: executeState_DieFall (vtable + 0x17C) */
static void wtp_executeState_DieFall(GM_CTX) {
    I2_FN(0x80AC6D30u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80AC6D58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80AC6D60u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80AC6D68u, hle_doSpriteMovement);
    R(4) = gm_u8(R(31) + 840);
    R(3) = 0x80AD0000u;
    R(0) = gm_u32(R(31) + 4);
    R(3) = WTP_RO_5620;
    R(4) = rotl32(R(4), 1) & 0xFFFFFFFEu;
    R(6) = (uint32_t)gm_s16(R(31) + AC_ANGLE_X);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + R(4));
    R(5) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Y);
    R(3) = R(6) + 768;
    gm_set_u16(R(31) + AC_ANGLE_X, R(3));
    R(0) = R(5) + R(0);
    gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31) + 492;
        R(4) = 0;
        BL(0x80AC6DACu, checkWall__5dBc_cFPf_8006FA40);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(0, R(31) + AC_SPEED_X);
            R(0) = gm_u8(R(31) + 840);
            FU(0) = FU(0) ^ 0x8000000000000000ull;
            R(0) = R(0) ^ 0x1u;
            gm_set_u8(R(31) + 840, R(0));
            STFS(R(31) + AC_SPEED_X, 0);
        }
    }
    R(4) = 0x80430000u;
    R(3) = 0x80AD0000u;
    R(4) = gm_u32(D_80429E00);
    LFS(1, WTP_RO_55F8);
    LFS(2, R(4) + 68);
    LFS(3, R(4) + 60);
    LFS(0, R(31) + AC_POS_Y);
    FS(2, F(3) - F(2));
    FS(1, F(2) - F(1));
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 0)) {
        STFS(R(31) + AC_POS_Y, 1);
    }
    R(3) = gm_u32(R(31) + 1520);
    BL(0x80AC6E04u, hle_search__7fBase_cFUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(31) + 1280);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            return;
        }
    }
    R(3) = R(31);
    R(4) = 1;
    BL(0x80AC6E24u, hle_Delete__13dStageActor_cFUc);
}

/* 0x80AC6E40: vf5C (vtable + 0x5C) (the slot's base: vf5C) */
static void wtp_vf5C(GM_CTX) {
    hle_fn_3_122FB0(ctx, base); return;
}

/* 0x80AC6E50: vf25C (vtable + 0x25C) (the slot's base: vf25C) */
static void wtp_vf25C(GM_CTX) {
}

/* 0x80AC6E60: vf238 (vtable + 0x238) (the slot's base: vf238) */
static void wtp_vf238(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = WTP_BSS_C698;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80AC6E80: vf230 (vtable + 0x230) (the slot's base: vf230) */
static void wtp_vf230(GM_CTX) {
    R(5) = 0x80AD0000u;
    R(4) = 0;
    LFS(1, WTP_RO_55C0);
    hle_fn_3_1237A0(ctx, base); return;
}

/* 0x80AC6E90: hitCallback_Slip (vtable + 0x104) */
static void wtp_hitCallback_Slip(GM_CTX) {
    R(3) = 0;
}

/* 0x80AC6EA0: hitCallback_Spin (vtable + 0x10C) */
static void wtp_hitCallback_Spin(GM_CTX) {
    R(3) = 0;
}

/* 0x80AC6EB0: hitCallback_HipAttk (vtable + 0x118) */
static void wtp_hitCallback_HipAttk(GM_CTX) {
    R(3) = 0;
}

/* 0x80AC6EC0: dtor (vtable + 0x48) */
static void wtp_dtor(GM_CTX) {
    I2_FN(0x80AC6EC0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(31) = a_ + 0x728u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0x80330000u;
                R(3) = R(31);
                R(4) = D_80329958;
                gm_set_u32(R(31) + 0, R(4));
                BL(0x80AC6F08u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
                cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(31);
                    R(4) = 0;
                    BL(0x80AC6F1Cu, hle___dt__Q23EGG6EffectFv);
                }
            }
        }
        { uint32_t a_ = R(29); R(31) = a_ + 0x600u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0x80330000u;
                R(3) = R(31);
                R(4) = D_80329958;
                gm_set_u32(R(31) + 0, R(4));
                BL(0x80AC6F3Cu, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
                cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(31);
                    R(4) = 0;
                    BL(0x80AC6F50u, hle___dt__Q23EGG6EffectFv);
                }
            }
        }
        { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80AC6F60u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(29) + 1348;
        R(4) = -1;
        BL(0x80AC6F6Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1316;
        R(4) = -1;
        BL(0x80AC6F78u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x80AC6F84u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80AC6F94u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80AC6FC0: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, waterpakkun_static_init_c6fc0: static initialiser of daEnWaterPakkun_c: the sFStateID_c states (vtable 0x80B0FBCC, functions from 0x80B0F9E0) FooRise 0x80B1C598, FooRise_End 0x80B1C5D8, FooFall 0x80B1C618, FooFall_End 0x80B1C658, Hurry 0x80B1C698, then the sFStateVirtualID_c DieFall 0x80B1C6D4 (base from fn_3_124780), each named (0x80B0FAB8..) and registered for destruction with 0x80AC7490) */
static void wtp_staticInit(GM_CTX) {
    I2_FN(0x80AC6FC0u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B10000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, WTP_PROFILE);
    R(3) = WTP_PTMF;
    NV_R(27, gm_u32(WTP_PTMF));
    R(6) = WTP_PTMF + 12;
    R(5) = WTP_PTMF + 24;
    R(12) = gm_u32(WTP_PTMF + 4);
    NV_R(28, WTP_BSS_C588);
    R(11) = gm_u32(WTP_PTMF + 8);
    R(4) = WTP_STR_FOORISE;
    R(10) = gm_u32(WTP_PTMF + 12);
    R(3) = WTP_BSS_C598;
    R(9) = gm_u32(WTP_PTMF + 16);
    R(8) = gm_u32(WTP_PTMF + 20);
    R(7) = gm_u32(WTP_PTMF + 24);
    R(6) = gm_u32(WTP_PTMF + 28);
    R(0) = gm_u32(WTP_PTMF + 32);
    gm_set_u32(sp + 188, R(27));
    gm_set_u32(sp + 192, R(12));
    gm_set_u32(sp + 196, R(11));
    gm_set_u32(sp + 200, R(10));
    gm_set_u32(sp + 204, R(9));
    gm_set_u32(sp + 208, R(8));
    gm_set_u32(sp + 212, R(7));
    gm_set_u32(sp + 216, R(6));
    gm_set_u32(sp + 220, R(0));
    BL(0x80AC7044u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B10000u);
    R(3) = WTP_BSS_C598;
    NV_R(27, gm_u32(sp + 212));
    NV_R(30, WTP_DATA_FBCC);
    R(12) = gm_u32(sp + 216);
    NV_R(31, 0x80AC0000u);
    R(11) = gm_u32(sp + 220);
    R(4) = D_80AC7490;
    R(10) = gm_u32(sp + 200);
    R(5) = WTP_BSS_C588;
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(WTP_BSS_C598, R(30));
    gm_set_u32(WTP_BSS_C5A4, R(27));
    gm_set_u32(WTP_BSS_C5A8, R(12));
    gm_set_u32(WTP_BSS_C5AC, R(11));
    gm_set_u32(WTP_BSS_C5B0, R(10));
    gm_set_u32(WTP_BSS_C5B4, R(9));
    gm_set_u32(WTP_BSS_C5B8, R(8));
    gm_set_u32(WTP_BSS_C5BC, R(7));
    gm_set_u32(WTP_BSS_C5C0, R(6));
    gm_set_u32(WTP_BSS_C5C4, R(0));
    BL(0x80AC70ACu, __register_global_object_809A2E40);
    R(3) = WTP_PTMF + 36;
    R(6) = WTP_PTMF + 48;
    R(5) = WTP_PTMF + 60;
    NV_R(27, gm_u32(WTP_PTMF + 36));
    R(12) = gm_u32(WTP_PTMF + 40);
    R(4) = WTP_STR_FOORISE_END;
    R(11) = gm_u32(WTP_PTMF + 44);
    R(3) = WTP_BSS_C5D8;
    R(10) = gm_u32(WTP_PTMF + 48);
    R(9) = gm_u32(WTP_PTMF + 52);
    R(8) = gm_u32(WTP_PTMF + 56);
    R(7) = gm_u32(WTP_PTMF + 60);
    R(6) = gm_u32(WTP_PTMF + 64);
    R(0) = gm_u32(WTP_PTMF + 68);
    gm_set_u32(sp + 152, R(27));
    gm_set_u32(sp + 156, R(12));
    gm_set_u32(sp + 160, R(11));
    gm_set_u32(sp + 164, R(10));
    gm_set_u32(sp + 168, R(9));
    gm_set_u32(sp + 172, R(8));
    gm_set_u32(sp + 176, R(7));
    gm_set_u32(sp + 180, R(6));
    gm_set_u32(sp + 184, R(0));
    BL(0x80AC710Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = WTP_BSS_C5D8;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = D_80AC7490;
    R(11) = gm_u32(sp + 184);
    R(5) = WTP_BSS_C5C8;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(WTP_BSS_C5D8, R(30));
    gm_set_u32(WTP_BSS_C5E4, R(27));
    gm_set_u32(WTP_BSS_C5E8, R(12));
    gm_set_u32(WTP_BSS_C5EC, R(11));
    gm_set_u32(WTP_BSS_C5F0, R(10));
    gm_set_u32(WTP_BSS_C5F4, R(9));
    gm_set_u32(WTP_BSS_C5F8, R(8));
    gm_set_u32(WTP_BSS_C5FC, R(7));
    gm_set_u32(WTP_BSS_C600, R(6));
    gm_set_u32(WTP_BSS_C604, R(0));
    BL(0x80AC7168u, __register_global_object_809A2E40);
    R(3) = WTP_PTMF + 72;
    R(6) = WTP_PTMF + 84;
    R(5) = WTP_PTMF + 96;
    NV_R(27, gm_u32(WTP_PTMF + 72));
    R(12) = gm_u32(WTP_PTMF + 76);
    R(4) = WTP_STR_FOOFALL;
    R(11) = gm_u32(WTP_PTMF + 80);
    R(3) = WTP_BSS_C618;
    R(10) = gm_u32(WTP_PTMF + 84);
    R(9) = gm_u32(WTP_PTMF + 88);
    R(8) = gm_u32(WTP_PTMF + 92);
    R(7) = gm_u32(WTP_PTMF + 96);
    R(6) = gm_u32(WTP_PTMF + 100);
    R(0) = gm_u32(WTP_PTMF + 104);
    gm_set_u32(sp + 116, R(27));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80AC71C8u, hle___ct__12dStateBase_cFPCc);
    R(3) = WTP_BSS_C618;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = D_80AC7490;
    R(11) = gm_u32(sp + 148);
    R(5) = WTP_BSS_C608;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(WTP_BSS_C618, R(30));
    gm_set_u32(WTP_BSS_C624, R(27));
    gm_set_u32(WTP_BSS_C628, R(12));
    gm_set_u32(WTP_BSS_C62C, R(11));
    gm_set_u32(WTP_BSS_C630, R(10));
    gm_set_u32(WTP_BSS_C634, R(9));
    gm_set_u32(WTP_BSS_C638, R(8));
    gm_set_u32(WTP_BSS_C63C, R(7));
    gm_set_u32(WTP_BSS_C640, R(6));
    gm_set_u32(WTP_BSS_C644, R(0));
    BL(0x80AC7224u, __register_global_object_809A2E40);
    R(3) = WTP_PTMF + 108;
    R(6) = WTP_PTMF + 120;
    R(5) = WTP_PTMF + 132;
    NV_R(27, gm_u32(WTP_PTMF + 108));
    R(12) = gm_u32(WTP_PTMF + 112);
    R(4) = WTP_STR_FOOFALL_END;
    R(11) = gm_u32(WTP_PTMF + 116);
    R(3) = WTP_BSS_C658;
    R(10) = gm_u32(WTP_PTMF + 120);
    R(9) = gm_u32(WTP_PTMF + 124);
    R(8) = gm_u32(WTP_PTMF + 128);
    R(7) = gm_u32(WTP_PTMF + 132);
    R(6) = gm_u32(WTP_PTMF + 136);
    R(0) = gm_u32(WTP_PTMF + 140);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80AC7284u, hle___ct__12dStateBase_cFPCc);
    R(3) = WTP_BSS_C658;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = D_80AC7490;
    R(11) = gm_u32(sp + 112);
    R(5) = WTP_BSS_C648;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(WTP_BSS_C658, R(30));
    gm_set_u32(WTP_BSS_C664, R(27));
    gm_set_u32(WTP_BSS_C668, R(12));
    gm_set_u32(WTP_BSS_C66C, R(11));
    gm_set_u32(WTP_BSS_C670, R(10));
    gm_set_u32(WTP_BSS_C674, R(9));
    gm_set_u32(WTP_BSS_C678, R(8));
    gm_set_u32(WTP_BSS_C67C, R(7));
    gm_set_u32(WTP_BSS_C680, R(6));
    gm_set_u32(WTP_BSS_C684, R(0));
    BL(0x80AC72E0u, __register_global_object_809A2E40);
    R(3) = WTP_PTMF + 144;
    R(6) = WTP_PTMF + 156;
    R(5) = WTP_PTMF + 168;
    NV_R(27, gm_u32(WTP_PTMF + 144));
    R(12) = gm_u32(WTP_PTMF + 148);
    R(4) = WTP_STR_HURRY;
    R(11) = gm_u32(WTP_PTMF + 152);
    R(3) = WTP_BSS_C698;
    R(10) = gm_u32(WTP_PTMF + 156);
    R(9) = gm_u32(WTP_PTMF + 160);
    R(8) = gm_u32(WTP_PTMF + 164);
    R(7) = gm_u32(WTP_PTMF + 168);
    R(6) = gm_u32(WTP_PTMF + 172);
    R(0) = gm_u32(WTP_PTMF + 176);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80AC7340u, hle___ct__12dStateBase_cFPCc);
    R(3) = WTP_BSS_C698;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80AC7490;
    R(11) = gm_u32(sp + 76);
    R(5) = WTP_BSS_C688;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(WTP_BSS_C698, R(30));
    gm_set_u32(WTP_BSS_C6A4, R(27));
    gm_set_u32(WTP_BSS_C6A8, R(12));
    gm_set_u32(WTP_BSS_C6AC, R(11));
    gm_set_u32(WTP_BSS_C6B0, R(10));
    gm_set_u32(WTP_BSS_C6B4, R(9));
    gm_set_u32(WTP_BSS_C6B8, R(8));
    gm_set_u32(WTP_BSS_C6BC, R(7));
    gm_set_u32(WTP_BSS_C6C0, R(6));
    gm_set_u32(WTP_BSS_C6C4, R(0));
    BL(0x80AC739Cu, __register_global_object_809A2E40);
    R(5) = WTP_DATA_FA94;
    R(4) = WTP_DATA_FAA0;
    R(3) = WTP_DATA_FAAC;
    R(11) = gm_u32(WTP_DATA_FA94);
    R(10) = gm_u32(WTP_DATA_FA98);
    NV_R(27, WTP_STR_DIEFALL);
    R(9) = gm_u32(WTP_DATA_FA9C);
    R(8) = gm_u32(WTP_DATA_FAA0);
    R(7) = gm_u32(WTP_DATA_FAA4);
    R(6) = gm_u32(WTP_DATA_FAA8);
    R(5) = gm_u32(WTP_DATA_FAAC);
    R(4) = gm_u32(WTP_DATA_FAB0);
    R(0) = gm_u32(WTP_DATA_FAB4);
    gm_set_u32(sp + 8, R(11));
    gm_set_u32(sp + 12, R(10));
    gm_set_u32(sp + 16, R(9));
    gm_set_u32(sp + 20, R(8));
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    gm_set_u32(sp + 36, R(4));
    gm_set_u32(sp + 40, R(0));
    BL(0x80AC73F8u, hle_fn_3_124780);
    NV_R(31, R(3));
    R(4) = R(27);
    R(3) = WTP_BSS_C6D4;
    BL(0x80AC7408u, hle___ct__12dStateBase_cFPCc);
    R(3) = WTP_BSS_C6D4;
    NV_R(30, gm_u32(sp + 32));
    NV_R(29, gm_u32(sp + 36));
    R(6) = 0x80B10000u;
    R(12) = gm_u32(sp + 40);
    R(6) = WTP_DATA_FB98;
    R(11) = gm_u32(sp + 20);
    R(4) = 0x80AC0000u;
    R(10) = gm_u32(sp + 24);
    R(4) = D_80AC74F0;
    R(9) = gm_u32(sp + 28);
    R(5) = WTP_BSS_C6C8;
    R(8) = gm_u32(sp + 8);
    R(7) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(WTP_BSS_C6E0, R(30));
    gm_set_u32(WTP_BSS_C6E4, R(29));
    gm_set_u32(WTP_BSS_C6E8, R(12));
    gm_set_u32(WTP_BSS_C6EC, R(11));
    gm_set_u32(WTP_BSS_C6F0, R(10));
    gm_set_u32(WTP_BSS_C6F4, R(9));
    gm_set_u32(WTP_BSS_C6F8, R(8));
    gm_set_u32(WTP_BSS_C6FC, R(7));
    gm_set_u32(WTP_BSS_C700, R(0));
    gm_set_u32(WTP_BSS_C6D4, R(6));
    gm_set_u32(WTP_BSS_C704, R(31));
    BL(0x80AC7474u, __register_global_object_809A2E40);
    R(11) = sp + 256;
}

/* 0x80AC7550: a state's base StateID (sFStateVirtualID_c: returns StateID_DieFall__5dEn_c, 0x80357BF4) - (gm_en_enemies.c, waterpakkun_base_state_diefall_c7550: returns dEn_c::StateID_DieFall 0x80357BF4, the base of daEnWaterPakkun_c::StateID_DieFall) */
static void wtp_superID_DieFall(GM_CTX) {
    R(3) = D_80357BF4;
}

/* ================================================================== daEnWaterstream_c (wst, linked 0x80AC7840-0x80AC82AF) */

/* 0x80AC7840: the profile's build (EN_WATERSTREAM): new daEnWaterstream_c, its constructor inlined */
static void wst_build(GM_CTX) {
    I2_FN(0x80AC7840u);
    R(3) = 1656;
    BL(0x80AC7860u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80AC7870u, hle___ct__5dEn_cFv);
        R(3) = 0x80B10000u;
        R(5) = 0x80300000u;
        R(3) = WST_VTABLE;
        gm_set_u32(R(30) + FB_VTABLE, R(3));
        R(5) = D_802FD328;
        NV_R(29, R(30) + 1340);
        R(0) = gm_u32(D_802FD32C);
        NV_R(31, 0);
        R(4) = gm_u32(D_802FD328);
        R(3) = R(29);
        gm_set_u32(R(30) + 1320, R(4));
        gm_set_u32(R(30) + 1324, R(0));
        R(0) = gm_u32(D_802FD330);
        gm_set_u32(R(30) + 1328, R(0));
        gm_set_u32(R(30) + 1332, R(31));
        gm_set_u32(R(30) + 1336, R(31));
        BL(0x80AC78B4u, hle___ct__Q23EGG6EffectFv);
        R(3) = D_80329958;
        gm_set_u32(R(29) + 0, R(3));
        gm_set_u32(R(29) + 276, R(31));
        gm_set_u32(R(29) + 280, R(31));
        gm_set_u8(R(29) + 284, R(31));
        gm_set_u8(R(29) + 285, R(31));
        gm_set_u32(R(29) + 288, R(31));
        gm_set_u32(R(29) + 292, R(31));
    }
    R(3) = R(30);
}

/* 0x80AC7900: create (vtable + 0x8) */
static void wst_create(GM_CTX) {
    I2_FN(0x80AC7900u);
    gptr sp = gm_frame_sp;
    R(11) = 0x80AD0000u;
    R(4) = 0x80430000u;
    R(11) = WST_RO_5628;
    LFS(6, WST_RO_56F8);
    R(6) = 0x80430000u;
    R(5) = gm_u32(R(3) + 4);
    R(8) = WST_RO_56C0;
    LFS(7, D_8042BB0C);
    R(7) = WST_RO_56D0;
    LFS(0, D_8042BB08);
    R(0) = rotl32(R(5), 31) & 0x1u;
    R(9) = rotl32(R(5), 2) & 0xCu;
    LFS(4, WST_RO_56FC);
    FS(5, F(6) + F(0));
    R(4) = (uint32_t)((int32_t)R(0) * 12);
    R(0) = WST_RO_56E0;
    LFS(3, R(3) + AC_POS_X);
    LFS(2, R(8) + R(9));
    R(10) = R(5) & 0x3u;
    FS(2, F(3) + F(2));
    R(5) = gm_u32(R(4) + R(0));
    R(6) = R(0) + R(4);
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(7) + R(9));
    R(4) = gm_u32(R(6) + 4);
    FS(0, F(1) + F(0));
    R(0) = gm_u32(R(6) + 8);
    STFS(sp + 8, 7);
    STFS(sp + 12, 7);
    STFS(sp + 16, 5);
    STFS(sp + 20, 5);
    STFS(R(3) + 800, 4);
    STFS(R(3) + 804, 4);
    STFS(R(3) + 792, 6);
    STFS(R(3) + 796, 6);
    STFS(R(3) + 824, 7);
    STFS(R(3) + 828, 7);
    STFS(R(3) + 832, 5);
    STFS(R(3) + 836, 5);
    gm_set_u32(R(3) + 1316, R(10));
    STFS(R(3) + AC_POS_X, 2);
    STFS(R(3) + AC_POS_Y, 0);
    gm_set_u32(R(3) + 1320, R(5));
    gm_set_u32(R(3) + 1324, R(4));
    gm_set_u32(R(3) + 1328, R(0));
    BL(0x80AC79C4u, hle_fn_3_124EA0);
    R(3) = 1;
}

/* 0x80AC79E0: execute (vtable + 0x20) */
static void wst_execute(GM_CTX) {
    I2_FN(0x80AC79E0u);
    NV_R(31, R(3));
    BL(0x80AC79F8u, hle_fn_3_124DF0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80AC7A08u, hle_fn_3_124F30);
        R(3) = R(31);
        BL(0x80AC7A10u, hle_fn_3_124CA0);
    }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80AC7A1Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
}

/* 0x80AC7A40: draw (vtable + 0x2C) */
static void wst_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x80AC7A50: deleteReady (vtable + 0x38) */
static void wst_deleteReady(GM_CTX) {
}

/* 0x80AC7A60: doDelete (vtable + 0x14) */
static void wst_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80AC7A70: (by use) no calls */
static void wst_f7A70(GM_CTX) {
    R(5) = 0x80B20000u;
    R(8) = 0x80AD0000u;
    R(5) = WST_BSS_C708;
    R(0) = gm_u8(WST_BSS_C708);
    R(8) = WST_RO_5628;
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(2, WST_RO_56FC);
        R(4) = WST_BSS_C710;
        LFS(1, WST_RO_5700);
        R(0) = 1;
        LFS(0, WST_RO_5704);
        STFS(WST_BSS_C710, 2);
        STFS(WST_BSS_C714, 1);
        STFS(WST_BSS_C718, 2);
        STFS(WST_BSS_C71C, 0);
        STFS(WST_BSS_C720, 1);
        STFS(WST_BSS_C724, 2);
        STFS(WST_BSS_C728, 0);
        STFS(WST_BSS_C72C, 2);
        gm_set_u8(WST_BSS_C708, R(0));
    }
    R(0) = gm_u8(WST_BSS_C730);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(1, WST_RO_5700);
        R(4) = WST_BSS_C738;
        LFS(0, WST_RO_56FC);
        R(0) = 1;
        STFS(WST_BSS_C738, 1);
        STFS(WST_BSS_C73C, 0);
        STFS(WST_BSS_C740, 1);
        STFS(WST_BSS_C744, 0);
        STFS(WST_BSS_C748, 0);
        STFS(WST_BSS_C74C, 1);
        STFS(WST_BSS_C750, 0);
        STFS(WST_BSS_C754, 1);
        gm_set_u8(WST_BSS_C730, R(0));
    }
    R(0) = gm_u8(WST_BSS_C758);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(1, WST_RO_56FC);
        R(4) = WST_BSS_C760;
        LFS(0, WST_RO_5700);
        R(0) = 1;
        STFS(WST_BSS_C760, 1);
        STFS(WST_BSS_C764, 0);
        STFS(WST_BSS_C768, 1);
        STFS(WST_BSS_C76C, 0);
        STFS(WST_BSS_C770, 0);
        STFS(WST_BSS_C774, 1);
        STFS(WST_BSS_C778, 0);
        STFS(WST_BSS_C77C, 1);
        gm_set_u8(WST_BSS_C758, R(0));
    }
    R(0) = gm_u32(R(3) + 1316);
    R(4) = WST_BSS_C760;
    R(6) = WST_BSS_C738;
    LFS(6, WST_RO_5708);
    R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
    R(7) = WST_BSS_C710;
    LFS(0, R(4) + R(0));
    R(5) = R(6) + R(0);
    R(4) = R(4) + R(0);
    LFS(3, R(6) + R(0));
    LFS(4, WST_RO_56B8);
    FS(2, F(6) * F(0));
    LFS(1, R(5) + 4);
    R(6) = R(7) + R(0);
    LFS(0, R(4) + 4);
    FS(3, F(4) * F(3));
    FS(1, F(4) * F(1));
    FS(0, F(6) * F(0));
    LFS(5, R(7) + R(0));
    FS(3, F(3) + F(2));
    LFS(4, R(6) + 4);
    FS(5, F(6) * F(5));
    FS(2, F(6) * F(4));
    FS(0, F(1) + F(0));
    STFS(R(3) + 356, 5);
    STFS(R(3) + 360, 2);
    STFS(R(3) + 364, 3);
    STFS(R(3) + 368, 0);
}

/* 0x80AC7BC0: (by use) calls removeFromList, ActivePhysics_AddToList */
static void wst_f7BC0(GM_CTX) {
    I2_FN(0x80AC7BC0u);
    NV_R(31, 1);
    NV_R(30, R(3));
    R(5) = gm_u32(R(3) + 856);
    R(6) = gm_u32(R(3) + 860);
    R(0) = R(6) | R(5);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        R(4) = gm_u32(D_8042A078);
        R(0) = gm_u32(R(4) + 0);
        R(4) = gm_u32(R(4) + 4);
        R(0) = R(5) &R(0);
        R(4) = R(6) &R(4);
        R(0) = R(4) | R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(3) + 1332);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = R(3) + 328;
                BL(0x80AC7C20u, hle_removeFromList__13ActivePhysicsFv);
            }
            R(0) = 1;
            gm_set_u32(R(30) + 1332, R(0));
            NV_R(31, 0);
        } else {
            R(0) = gm_u32(R(3) + 1332);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(3) + 328;
                BL(0x80AC7C44u, hle_ActivePhysics_AddToList);
            }
            R(0) = 0;
            gm_set_u32(R(30) + 1332, R(0));
        }
    }
    R(3) = R(31);
}

/* 0x80AC7C70: (by use) calls ActivePhysics_InitWithStruct, ActivePhysics_AddToList */
static void wst_f7C70(GM_CTX) {
    I2_FN(0x80AC7C70u);
    NV_R(31, WST_RO_5628);
    NV_R(30, R(3));
    R(4) = R(30);
    R(5) = WST_RO_5628;
    R(3) = R(3) + 328;
    BL(0x80AC7CA0u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 328;
    BL(0x80AC7CA8u, hle_ActivePhysics_AddToList);
    R(0) = gm_u32(R(30) + 1316);
    R(6) = WST_RO_5720;
    R(5) = WST_RO_5710;
    R(4) = WST_RO_5740;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = WST_RO_5730;
    LFS(1, R(6) + R(0));
    LFS(0, R(5) + R(0));
    LFS(3, R(4) + R(0));
    LFS(2, R(3) + R(0));
    STFS(R(30) + 356, 0);
    STFS(R(30) + 360, 1);
    STFS(R(30) + 364, 2);
    STFS(R(30) + 368, 3);
}

/* 0x80AC7D00: (by use) calls search, isFoot, ActivePhysics_AddToList, cvtSndObjctPos, fn_80199390, removeFromList; 2 calls to the row's own */
static void wst_f7D00(GM_CTX) {
    I2_FN(0x80AC7D00u);
    gptr sp = gm_frame_sp;
    int skip_80AC7D50 = 0;
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 1336);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(0);
        BL(0x80AC7D30u, hle_search__7fBase_cFUi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(3) + 492;
            BL(0x80AC7D40u, isFoot__5dBc_cFv_80070CB0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) skip_80AC7D50 = 1;
        }
        if (!skip_80AC7D50) {
            R(0) = 0;
            gm_set_u32(R(29) + 1336, R(0));
        }
    }
    R(0) = gm_u32(R(29) + 1336);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(29) + 328;
        BL(0x80AC7D64u, hle_ActivePhysics_AddToList);
        R(3) = 0x80430000u;
        NV_R(31, gm_u32(R(29) + 0));
        NV_R(30, gm_u32(D_80429D60));
        R(3) = sp + 8;
        R(4) = R(29) + 172;
        BL(0x80AC7D7Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(30);
        R(5) = R(31);
        R(6) = sp + 8;
        R(4) = 772;
        R(7) = 0;
        BL(0x80AC7D94u, fn_80199390);
        R(3) = R(29);
        BL(0x80AC7D9Cu, hle_fn_3_125040);
        R(3) = R(29);
        BL(0x80AC7DA4u, hle_fn_3_125000);
    } else {
        R(3) = R(29) + 328;
        BL(0x80AC7DB0u, hle_removeFromList__13ActivePhysicsFv);
    }
}

/* 0x80AC7DD0: (by use) calls fn_80078470 */
static void wst_f7DD0(GM_CTX) {
    R(4) = 0x80430000u;
    R(6) = R(3);
    R(0) = gm_u32(D_8042A200);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) return;
    R(4) = gm_u32(R(6) + 1316);
    R(3) = 0x80430000u;
    R(3) = gm_u32(D_80429DD0);
    R(5) = 2;
    R(0) = R(4) + 10;
    LFS(1, R(6) + AC_POS_X);
    LFS(2, R(6) + AC_POS_Y);
    R(4) = R(0) & 0xFFu;
    hle_fn_80078470(ctx, base); return;
}

/* 0x80AC7E08: (by use) no calls */
static void wst_f7E08(GM_CTX) {
}

/* 0x80AC7E10: (by use) 1 virtual / pointer call */
static void wst_f7E10(GM_CTX) {
    I2_FN(0x80AC7E10u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    R(9) = WST_RO_5750;
    LFS(0, WST_RO_5758);
    R(4) = 0x80B10000u;
    LFS(2, R(3) + AC_POS_Y);
    R(0) = 0;
    LFS(1, R(3) + AC_POS_X);
    R(4) = WST_DATA_FC0C;
    STFS(sp + 16, 1);
    R(6) = sp + 16;
    R(7) = sp + 8;
    R(5) = 0;
    STFS(sp + 20, 2);
    R(8) = 0;
    STFS(sp + 24, 0);
    R(10) = gm_u32(R(3) + 1316);
    R(10) = rotl32(R(10), 1) & 0xFFFFFFFEu;
    gm_set_u16(sp + 8, R(0));
    R(9) = (uint32_t)gm_s16(R(9) + R(10));
    gm_set_u16(sp + 10, R(0));
    gm_set_u16(sp + 12, R(9));
    { uint32_t ea_ = R(3) + 1340; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC7E84u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80AC7EA0: (by use) referenced from 0x80AD5648 (a callback); calls __ptmf_scall, isFoot */
static void wst_callback_7EA0(GM_CTX) {
    I2_FN(0x80AC7EA0u);
    NV_R(30, gm_u32(R(3) + 4));
    NV_R(31, gm_u32(R(4) + 4));
    R(0) = gm_u32(R(30) + 1336);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 908);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = R(31);
            R(12) = R(30) + 1320;
            BL(0x80AC7EE4u, __ptmf_scall_802DCBFC);
            R(0) = R(0) | 0x0u;
        } else {
            cr_cmp_u(ctx, 0, R(0), 0x3u);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(30) + 1316);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u16(R(31) + FB_PROF_NAME);
                    cr_cmp_u(ctx, 0, R(0), 0x11Cu);
                    if (CR_BIT(ctx, 2)) {
                        LFS(2, R(31) + AC_POS_X);
                        R(3) = 0x80AD0000u;
                        LFS(1, R(30) + AC_POS_X);
                        LFS(0, WST_RO_575C);
                        FS(1, F(2) - F(1));
                        FU(1) = FU(1) & ~0x8000000000000000ull;
                        F(1) = frsp(F(1));
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (CR_BIT(ctx, 0)) {
                            R(3) = R(31) + 492;
                            BL(0x80AC7F38u, isFoot__5dBc_cFv_80070CB0);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            if (!CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(31) + 0);
                                gm_set_u32(R(30) + 1336, R(0));
                            }
                        }
                    }
                }
            }
        }
    }
}

/* 0x80AC7F60: (by use) referenced from 0x80AD56F4 (a callback); calls Actor_GetVec3WithValuesAdded, shockMotor, fn_8012F8E0; 1 virtual / pointer call */
static void wst_callback_7F60(GM_CTX) {
    I2_FN(0x80AC7F60u);
    gptr sp = gm_frame_sp;
    NV_R(28, 0x80AD0000u);
    NV_R(30, R(3));
    NV_R(31, R(4));
    R(3) = sp + 8;
    NV_R(28, WST_RO_5628);
    BL(0x80AC7F94u, hle_Actor_GetVec3WithValuesAdded);
    LFS(1, sp + 8);
    R(5) = WST_RO_56B8;
    LFS(0, R(30) + AC_POS_X);
    R(4) = WST_RO_5650;
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    FS(1, F(1) - F(0));
    LFS(0, WST_RO_5760);
    LFS(2, WST_RO_56BC);
    R(12) = gm_u32(R(12) + 108);
    FU(1) = FU(1) & ~0x8000000000000000ull;
    F(1) = frsp(F(1));
    FS(0, F(1) * F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 28);
    NV_R(27, rotl32(R(0), 2) & 0xFFFFFFFCu);
    LFS(0, R(4) + R(27));
    FS(31, F(2) * F(0));
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC7FE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u8(R(3) + 0);
    R(4) = (uint32_t)(int8_t)R(4);
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    NV_R(29, R(30) + R(0));
    R(3) = gm_u32(R(29) + 1636);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(29) + 1636, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(0) = gm_u32(R(31) + 4240);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
        if (CR_BIT(ctx, 2)) {
            R(5) = WST_RO_5690;
            R(3) = 0x80430000u;
            R(3) = gm_u32(D_8042A008);
            R(6) = 0;
            R(5) = gm_u32(R(5) + R(27));
            R(7) = 0;
            BL(0x80AC8030u, shockMotor__8dQuake_cFScQ28dQuake_c12TYPE_SHOCK_eib_800D8BB0);
            R(0) = 8;
            gm_set_u32(R(29) + 1636, R(0));
        } else {
            R(5) = WST_RO_5670;
            R(3) = 0x80430000u;
            R(3) = gm_u32(D_8042A008);
            R(6) = 0;
            R(5) = gm_u32(R(5) + R(27));
            R(7) = 0;
            BL(0x80AC8058u, shockMotor__8dQuake_cFScQ28dQuake_c12TYPE_SHOCK_eib_800D8BB0);
            R(0) = 8;
            gm_set_u32(R(29) + 1636, R(0));
        }
    }
    R(0) = gm_u32(R(30) + 1316);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if (CR_BIT(ctx, 2)) {
        FU(1) = FU(31) ^ 0x8000000000000000ull;
        R(3) = R(31);
        BL(0x80AC8078u, hle_fn_8012F8E0);
    } else {
        FU(1) = FU(31);
        R(3) = R(31);
        BL(0x80AC8088u, hle_fn_8012F8E0);
    }
    R(11) = sp + 64;
}

/* 0x80AC80B0: (by use) referenced from 0x80AD56E8 (a callback); calls Actor_GetVec3WithValuesAdded, shockMotor, fn_8012F810; 1 virtual / pointer call */
static void wst_callback_80B0(GM_CTX) {
    I2_FN(0x80AC80B0u);
    gptr sp = gm_frame_sp;
    NV_R(28, 0x80AD0000u);
    NV_R(30, R(3));
    NV_R(31, R(4));
    R(3) = sp + 8;
    NV_R(28, WST_RO_5628);
    BL(0x80AC80E4u, hle_Actor_GetVec3WithValuesAdded);
    LFS(1, sp + 12);
    R(5) = WST_RO_56B8;
    LFS(0, R(30) + AC_POS_Y);
    R(4) = WST_RO_5650;
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    FS(1, F(1) - F(0));
    LFS(0, WST_RO_5760);
    LFS(2, WST_RO_56BC);
    R(12) = gm_u32(R(12) + 108);
    FU(1) = FU(1) & ~0x8000000000000000ull;
    F(1) = frsp(F(1));
    FS(0, F(1) * F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 28);
    NV_R(27, rotl32(R(0), 2) & 0xFFFFFFFCu);
    LFS(0, R(4) + R(27));
    FS(31, F(2) * F(0));
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC8138u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u8(R(3) + 0);
    R(4) = (uint32_t)(int8_t)R(4);
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    NV_R(29, R(30) + R(0));
    R(3) = gm_u32(R(29) + 1636);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(29) + 1636, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(0) = gm_u32(R(31) + 4240);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
        if (CR_BIT(ctx, 2)) {
            R(5) = WST_RO_5690;
            R(3) = 0x80430000u;
            R(3) = gm_u32(D_8042A008);
            R(6) = 0;
            R(5) = gm_u32(R(5) + R(27));
            R(7) = 0;
            BL(0x80AC8180u, shockMotor__8dQuake_cFScQ28dQuake_c12TYPE_SHOCK_eib_800D8BB0);
            R(0) = 8;
            gm_set_u32(R(29) + 1636, R(0));
        } else {
            R(5) = WST_RO_5670;
            R(3) = 0x80430000u;
            R(3) = gm_u32(D_8042A008);
            R(6) = 0;
            R(5) = gm_u32(R(5) + R(27));
            R(7) = 0;
            BL(0x80AC81A8u, shockMotor__8dQuake_cFScQ28dQuake_c12TYPE_SHOCK_eib_800D8BB0);
            R(0) = 8;
            gm_set_u32(R(29) + 1636, R(0));
        }
    }
    R(0) = gm_u32(R(30) + 1316);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        FU(1) = FU(31) ^ 0x8000000000000000ull;
        R(3) = R(31);
        BL(0x80AC81C8u, hle_fn_8012F810);
    } else {
        FU(1) = FU(31);
        R(3) = R(31);
        BL(0x80AC81D8u, hle_fn_8012F810);
    }
    R(11) = sp + 64;
}

/* 0x80AC8200: kill (vtable + 0x64) (the slot's base: kill) */
static void wst_kill(GM_CTX) {
}

/* 0x80AC8210: dtor (vtable + 0x48) */
static void wst_dtor(GM_CTX) {
    I2_FN(0x80AC8210u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(31) = a_ + 0x53Cu; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80330000u;
            R(3) = R(31);
            R(4) = D_80329958;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x80AC8254u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x80AC8268u, hle___dt__Q23EGG6EffectFv);
            }
        }
        R(3) = R(29);
        R(4) = 0;
        BL(0x80AC8274u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80AC8284u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* ================================================================== daEnWhiteBlock_c (wb, linked 0x80AC82B0-0x80AC9F6F) */

/* 0x80AC82B0: the profile's build (EN_WHITE_BLOCK): new daEnWhiteBlock_c, its constructor inlined */
static void wb_build(GM_CTX) {
    I2_FN(0x80AC82B0u);
    R(3) = 1880;
    BL(0x80AC82C8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80AC82D8u, hle___ct__5dEn_cFv);
        R(4) = 0x80300000u;
        R(3) = R(31) + 1332;
        R(4) = D_80301EA8;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80AC82ECu, hle___ct__9dBg_ctr_cFv);
        R(4) = 0x80B10000u;
        R(3) = R(31) + 1688;
        R(4) = WB_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80AC8300u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1716, R(0));
        R(3) = R(31) + 1720;
        BL(0x80AC8310u, hle___ct__Q23m3d5mdl_cFv);
    }
    R(3) = R(31);
}

/* 0x80AC8330: a state's base StateID (sFStateVirtualID_c: returns mNoState__12dStateBase_c, 0x80377A04) - (gm_en_enemies.c, whiteblock_base_state_wait_c8330: returns dStateBase_c::mNoState 0x80377A04, the base of daEnWhiteBlock_c::StateID_Wait) */
static void wb_superID_Wait(GM_CTX) {
    R(3) = D_80377A04;
}

/* 0x80AC8340: create (vtable + 0x8) */
static void wb_create(GM_CTX) {
    I2_FN(0x80AC8340u);
    NV_R(31, WB_RO_5768);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 911);
    R(4) = gm_u32(R(3) + 4);
    LFS(2, R(3) + AC_POS_X);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(1, R(3) + AC_POS_Y);
    R(0) = R(4) & 0xFu;
    LFS(0, R(3) + AC_POS_Z);
    gm_set_u32(R(3) + 1856, R(0));
    STFS(R(3) + 1824, 2);
    STFS(R(3) + 1828, 1);
    STFS(R(3) + 1832, 0);
    if (CR_BIT(ctx, 2)) {
        LFS(0, WB_RO_5774);
        STFS(R(3) + AC_POS_Z, 0);
    } else {
        LFS(0, WB_RO_5778);
        STFS(R(3) + AC_POS_Z, 0);
    }
    R(0) = -1;
    gm_set_u8(R(3) + 1849, R(0));
    R(3) = R(30);
    BL(0x80AC83B4u, hle_fn_3_125870);
    LFS(4, WB_RO_577C);
    R(10) = 0x80AD0000u;
    LFS(3, WB_RO_5780);
    R(9) = 0x80AD0000u;
    LFS(2, WB_RO_5784);
    R(10) = D_80AC8980;
    LFS(1, WB_RO_5788);
    R(9) = D_80AC89F0;
    LFS(0, WB_RO_5774);
    R(0) = 0;
    STFS(R(30) + AC_SCALE_X, 4);
    R(4) = R(30);
    R(7) = gm_u8(R(30) + 911);
    R(3) = R(30) + 1332;
    STFS(R(30) + AC_SCALE_Y, 4);
    R(5) = R(30) + 1784;
    R(8) = R(30) + 1812;
    R(6) = 3;
    STFS(R(30) + AC_SCALE_Z, 4);
    STFS(R(30) + 1812, 4);
    STFS(R(30) + 1816, 4);
    STFS(R(30) + 1820, 4);
    STFS(R(30) + 1784, 3);
    STFS(R(30) + 1788, 2);
    STFS(R(30) + 1792, 1);
    STFS(R(30) + 1796, 0);
    gm_set_u32(R(30) + 1800, R(10));
    gm_set_u32(R(30) + 1804, R(9));
    gm_set_u32(R(30) + 1808, R(0));
    BL(0x80AC842Cu, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(3) = R(30) + 1332;
    BL(0x80AC8434u, hle_entry__9dBg_ctr_cFv);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(4) = 0x80B20000u;
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = WB_BSS_C78C;
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC8450u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80AC8470: execute (vtable + 0x20) */
static void wb_execute(GM_CTX) {
    I2_FN(0x80AC8470u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1852);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1852, R(0));
    }
    R(4) = gm_u32(R(3) + 1876);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1876, R(0));
    }
    { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC84BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(31) + 1844);
    R(5) = 0;
    R(4) = -1;
    gm_set_u8(R(31) + 1836, R(5));
    R(3) = R(31) + 1332;
    gm_set_u8(R(31) + 1837, R(5));
    gm_set_u8(R(31) + 1838, R(5));
    gm_set_u8(R(31) + 1841, R(5));
    gm_set_u8(R(31) + 1849, R(4));
    gm_set_u8(R(31) + 1845, R(0));
    gm_set_u8(R(31) + 1844, R(5));
    BL(0x80AC84ECu, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31);
    R(4) = 0;
    BL(0x80AC84F8u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
}

/* 0x80AC8510: draw (vtable + 0x2C) */
static void wb_draw(GM_CTX) {
    I2_FN(0x80AC8510u);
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
    BL(0x80AC8564u, hle_fn_80064AF0);
    R(3) = 0x80AD0000u;
    LFS(0, sp + 32);
    LFS(2, WB_RO_5788);
    R(3) = R(31) + 124;
    LFS(3, sp + 36);
    FS(2, F(2) + F(0));
    LFS(1, sp + 28);
    BL(0x80AC8584u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 22);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80AC8598u, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 20);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80AC85ACu, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80AC85C0u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1720;
    R(4) = R(31) + 124;
    BL(0x80AC85CCu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1720;
    R(4) = R(31) + 220;
    BL(0x80AC85D8u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1720;
    R(4) = 0;
    BL(0x80AC85E4u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1720);
    R(3) = R(31) + 1720;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC85F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80AC8610: doDelete (vtable + 0x14) */
static void wb_doDelete(GM_CTX) {
    I2_FN(0x80AC8610u);
    R(3) = R(3) + 1332;
    BL(0x80AC8624u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x80AC8640: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap */
static void wb_f8640(GM_CTX) {
    I2_FN(0x80AC8640u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, WB_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 1688;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80AC867Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = WB_DATA_FED0;
    R(3) = gm_u32(D_8042A038);
    R(4) = WB_DATA_FEE8;
    R(3) = R(3) + 4;
    BL(0x80AC8694u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(0) = gm_u32(R(30) + 1856);
    R(4) = WB_DATA_FEC8;
    gm_set_u32(R(30) + 1716, R(3));
    R(3) = R(30) + 1716;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x80AC86B0u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1720;
    R(4) = sp + 8;
    R(5) = R(30) + 1688;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80AC86D0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1720;
    BL(0x80AC86D8u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1688;
    BL(0x80AC86E0u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80AC8700: (by use) calls getYoshi, getPlayer, testFlag, fn_800568F0; 11 virtual / pointer calls */
static void wb_f8700(GM_CTX) {
    I2_FN(0x80AC8700u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    NV_R(29, R(5));
    gm_set_u8(R(3) + 1836, R(5));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC873Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    cr_cmp_u(ctx, 0, R(29), 0x1u);
    gm_set_u8(R(30) + 1849, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 908);
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x80AC876Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = gm_u8(R(3) + 0);
            NV_R(29, 1);
            R(0) = gm_u8(R(30) + 1838);
            R(3) = R(31);
            R(4) = (uint32_t)(int8_t)R(4);
            { uint32_t s_ = R(4) & 63; R(4) = s_ > 31 ? 0 : R(29) << s_; }
            R(4) = R(4) & 0xFFu;
            R(0) = R(0) | R(4);
            gm_set_u8(R(30) + 1838, R(0));
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x80AC87A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = gm_u8(R(3) + 0);
            R(3) = R(31);
            R(0) = gm_u8(R(30) + 1840);
            R(4) = (uint32_t)(int8_t)R(4);
            { uint32_t s_ = R(4) & 63; R(4) = s_ > 31 ? 0 : R(29) << s_; }
            R(4) = R(4) & 0xFFu;
            R(0) = R(0) | R(4);
            gm_set_u8(R(30) + 1840, R(0));
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x80AC87D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = gm_u8(R(3) + 0);
            R(3) = R(31);
            R(0) = gm_u8(R(30) + 1844);
            R(4) = (uint32_t)(int8_t)R(4);
            { uint32_t s_ = R(4) & 63; R(4) = s_ > 31 ? 0 : R(29) << s_; }
            R(4) = R(4) & 0xFFu;
            R(0) = R(0) | R(4);
            gm_set_u8(R(30) + 1844, R(0));
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x80AC8800u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(3) + 0);
            R(3) = (uint32_t)(int8_t)R(0);
            BL(0x80AC880Cu, hle_getYoshi__9daPyMng_cFi);
            NV_R(29, R(3));
        } else {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x80AC8828u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = gm_u8(R(3) + 0);
            NV_R(29, 1);
            R(0) = gm_u8(R(30) + 1837);
            R(3) = R(31);
            R(4) = (uint32_t)(int8_t)R(4);
            { uint32_t s_ = R(4) & 63; R(4) = s_ > 31 ? 0 : R(29) << s_; }
            R(4) = R(4) & 0xFFu;
            R(0) = R(0) | R(4);
            gm_set_u8(R(30) + 1837, R(0));
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x80AC885Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = gm_u8(R(3) + 0);
            R(3) = R(31);
            R(0) = gm_u8(R(30) + 1839);
            R(4) = (uint32_t)(int8_t)R(4);
            { uint32_t s_ = R(4) & 63; R(4) = s_ > 31 ? 0 : R(29) << s_; }
            R(4) = R(4) & 0xFFu;
            R(0) = R(0) | R(4);
            gm_set_u8(R(30) + 1839, R(0));
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x80AC888Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = gm_u8(R(3) + 0);
            R(3) = R(31);
            R(0) = gm_u8(R(30) + 1844);
            R(4) = (uint32_t)(int8_t)R(4);
            { uint32_t s_ = R(4) & 63; R(4) = s_ > 31 ? 0 : R(29) << s_; }
            R(4) = R(4) & 0xFFu;
            R(0) = R(0) | R(4);
            gm_set_u8(R(30) + 1844, R(0));
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x80AC88BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(3) + 0);
            R(3) = (uint32_t)(int8_t)R(0);
            BL(0x80AC88C8u, hle_getPlayer__9daPyMng_cFi);
            NV_R(29, R(3));
        }
        R(3) = R(29);
        R(4) = 28;
        BL(0x80AC88D8u, hle_testFlag__10daPlBase_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x80AC88F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = gm_u8(R(3) + 0);
            R(3) = 1;
            R(0) = gm_u8(R(30) + 1841);
            R(4) = (uint32_t)(int8_t)R(4);
            { uint32_t s_ = R(4) & 63; R(3) = s_ > 31 ? 0 : R(3) << s_; }
            R(3) = R(3) & 0xFFu;
            R(0) = R(0) | R(3);
            gm_set_u8(R(30) + 1841, R(0));
        }
        R(3) = R(29);
        R(4) = 43;
        BL(0x80AC8920u, hle_testFlag__10daPlBase_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x80AC893Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = gm_u8(R(3) + 0);
            R(3) = 1;
            R(0) = gm_u8(R(30) + 1846);
            R(4) = (uint32_t)(int8_t)R(4);
            { uint32_t s_ = R(4) & 63; R(3) = s_ > 31 ? 0 : R(3) << s_; }
            R(3) = R(3) & 0xFFu;
            R(0) = R(0) | R(3);
            gm_set_u8(R(30) + 1846, R(0));
        }
        R(3) = R(29);
        BL(0x80AC8964u, hle_fn_800568F0);
    }
}

/* 0x80AC8980: (by use) calls fn_80020910; 1 call to the row's own */
static void wb_f8980(GM_CTX) {
    I2_FN(0x80AC8980u);
    int skip_80AC89C0 = 0;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u8(R(4) + 908);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (!CR_BIT(ctx, 2)) skip_80AC89C0 = 1;
    }
    if (!skip_80AC89C0) {
        R(3) = R(30);
        R(4) = R(31);
        R(5) = 1;
        BL(0x80AC89C0u, hle_fn_3_125930);
    }
    R(3) = R(30);
    R(4) = R(31);
    BL(0x80AC89CCu, fn_80020910);
}

/* 0x80AC89F0: (by use) 1 call to the row's own; 1 virtual / pointer call */
static void wb_f89F0(GM_CTX) {
    I2_FN(0x80AC89F0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u8(R(4) + 908);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (!CR_BIT(ctx, 2)) {
            return;
        }
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC8A34u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u8(R(3) + 0);
    R(0) = 1;
    gm_set_u8(R(30) + 909, R(3));
    R(3) = R(30);
    R(4) = R(31);
    R(5) = 2;
    gm_set_u8(R(30) + 1663, R(0));
    BL(0x80AC8A54u, hle_fn_3_125930);
}

/* 0x80AC8A70: (by use) 2 virtual / pointer calls */
static void wb_f8A70(GM_CTX) {
    R(0) = gm_u8(R(3) + 1836);
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + FB_VTABLE);
        R(4) = D_80352A34;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr); return;
    }
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 2)) return;
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = D_80352A74;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80AC8AB4: (by use) no calls */
static void wb_f8AB4(GM_CTX) {
}

/* 0x80AC8AC0: (by use) no calls */
static void wb_f8AC0(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 1860, R(0));
    gm_set_u8(R(3) + 1864, R(0));
    gm_set_u8(R(3) + 1868, R(0));
    gm_set_u8(R(3) + 1861, R(0));
    gm_set_u8(R(3) + 1865, R(0));
    gm_set_u8(R(3) + 1869, R(0));
    gm_set_u8(R(3) + 1862, R(0));
    gm_set_u8(R(3) + 1866, R(0));
    gm_set_u8(R(3) + 1870, R(0));
    gm_set_u8(R(3) + 1863, R(0));
    gm_set_u8(R(3) + 1867, R(0));
    gm_set_u8(R(3) + 1871, R(0));
    gm_set_u8(R(3) + 1842, R(0));
    gm_set_u8(R(3) + 1847, R(0));
}

/* 0x80AC8B00: (by use) calls getPlayer, getYoshi, fn_8005E6F0 */
static void wb_f8B00(GM_CTX) {
    I2_FN(0x80AC8B00u);
    NV_R(31, 1);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(3) = R(30);
        BL(0x80AC8B2Cu, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(30);
            BL(0x80AC8B3Cu, hle_getYoshi__9daPyMng_cFi);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(3) + 3748;
            BL(0x80AC8B4Cu, fn_8005E6F0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                { uint32_t s_ = R(30) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
                R(3) = gm_u8(R(29) + 1842);
                R(0) = R(0) & 0xFFu;
                R(0) = R(3) | R(0);
                gm_set_u8(R(29) + 1842, R(0));
            }
        }
        NV_R(30, R(30) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
}

/* 0x80AC8B90: (by use) no calls */
static void wb_f8B90(GM_CTX) {
    GM_FN(0x80AC8B90u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(6) = 0x80AD0000u;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    LFS(1, R(3) + 1828);
    R(6) = WB_RO_5768;
    LFS(0, R(3) + AC_POS_Y);
    FS(0, F(1) - F(0));
    FU(0) = FU(0) & ~0x8000000000000000ull;
    F(0) = frsp(F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(7) = gm_u32(sp + 12);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(3) + R(5);
        R(0) = gm_u8(R(3) + 1868);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = rotl32(R(7), 2) & 0xFFFFFFFCu;
            R(3) = WB_RO_5790;
            LFS(1, R(3) + R(0));
        } else {
            R(0) = rotl32(R(7), 2) & 0xFFFFFFFCu;
            R(3) = WB_RO_57D0;
            LFS(1, R(3) + R(0));
        }
    } else {
        cr_cmp_u(ctx, 0, R(4), 0x1u);
        if (CR_BIT(ctx, 2)) {
            R(0) = rotl32(R(7), 2) & 0xFFFFFFFCu;
            R(3) = WB_RO_5810;
            LFS(1, R(3) + R(0));
        } else {
            R(0) = rotl32(R(7), 2) & 0xFFFFFFFCu;
            R(3) = WB_RO_5850;
            LFS(1, R(3) + R(0));
        }
    }
}

/* 0x80AC8C20: (by use) calls cvtSndObjctPos, startSound; 1 call to the row's own; 1 virtual / pointer call */
static void wb_f8C20(GM_CTX) {
    I2_FN(0x80AC8C20u);
    gptr sp = gm_frame_sp;
    R(7) = 0x80430000u;
    NV_R(27, R(3));
    NV_R(31, gm_u32(D_80429D60));
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(30, R(6));
    R(3) = sp + 8;
    R(4) = R(27) + 172;
    BL(0x80AC8C58u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 633;
    R(6) = 0;
    BL(0x80AC8C6Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(3) = R(27);
    R(4) = R(29);
    R(5) = R(30);
    BL(0x80AC8C7Cu, hle_fn_3_125DC0);
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(3) = R(28);
    LFS(2, R(28) + 268);
    R(4) = 1;
    R(12) = gm_u32(R(12) + 1020);
    R(5) = 1;
    R(6) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC8CA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 48;
}

/* 0x80AC8CC0: (by use) calls fn_80146D00; 1 call to the row's own */
static void wb_f8CC0(GM_CTX) {
    I2_FN(0x80AC8CC0u);
    NV_R(31, R(4));
    R(4) = R(5);
    R(5) = R(6);
    BL(0x80AC8CE0u, hle_fn_3_125DC0);
    LFS(2, R(31) + 268);
    R(3) = R(31);
    R(4) = 1;
    BL(0x80AC8CF0u, hle_fn_80146D00);
}

/* 0x80AC8D10: (by use) calls cvtSndObjctPos, startSound; 1 virtual / pointer call */
static void wb_f8D10(GM_CTX) {
    I2_FN(0x80AC8D10u);
    gptr sp = gm_frame_sp;
    R(7) = R(3);
    R(6) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(30, R(5));
    NV_R(29, R(4));
    R(4) = R(7) + 172;
    NV_R(31, gm_u32(D_80429D60));
    BL(0x80AC8D48u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 632;
    R(6) = 0;
    BL(0x80AC8D5Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(4) = 0x80AD0000u;
    R(0) = rotl32(R(30), 2) & 0x3FCu;
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 1020);
    R(4) = WB_RO_5890;
    LFS(1, R(4) + R(0));
    R(4) = 1;
    LFS(2, R(29) + 268);
    R(5) = 2;
    R(6) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC8D90u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80AC8DB0: (by use) calls getPlayer, fn_80056BD0, getYoshi, cvtSndObjctPos, startSound; 3 calls to the row's own */
static void wb_f8DB0(GM_CTX) {
    I2_FN(0x80AC8DB0u);
    gptr sp = gm_frame_sp;
    NV_R(26, R(3));
    NV_R(29, 0);
    NV_R(22, 0x80430000u);
    NV_R(24, 1);
    NV_R(25, 9);
    NV_R(23, 2);
    for (;;) {
        R(0) = gm_u8(R(26) + 1845);
        { uint32_t s_ = R(29) & 63; R(31) = s_ > 31 ? 0 : R(24) << s_; }
        NV_R(28, 0);
        R(0) = R(0) &R(31);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(26) + 1844);
            R(0) = R(0) &R(31);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                NV_R(30, R(26) + R(29));
                R(0) = gm_u8(R(30) + 1864);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(26) + 1839);
                    NV_R(27, 0);
                    R(0) = R(0) &R(31);
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = R(29);
                        BL(0x80AC8E24u, hle_getPlayer__9daPyMng_cFi);
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        NV_R(28, R(3));
                        NV_R(27, 1);
                        if (!CR_BIT(ctx, 2)) {
                            BL(0x80AC8E38u, hle_fn_80056BD0);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            if (!CR_BIT(ctx, 2)) {
                                NV_R(27, 2);
                            }
                        }
                    }
                    R(0) = gm_u8(R(26) + 1840);
                    R(0) = R(0) &R(31);
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = R(29);
                        BL(0x80AC8E58u, hle_getYoshi__9daPyMng_cFi);
                        NV_R(28, R(3));
                        NV_R(27, 3);
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
                    if (!CR_BIT(ctx, 2)) {
                        NV_R(21, gm_u32(D_80429D60));
                        R(3) = sp + 8;
                        R(4) = R(26) + 172;
                        BL(0x80AC8E78u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                        R(3) = R(21);
                        R(5) = sp + 8;
                        R(4) = 632;
                        R(6) = 0;
                        BL(0x80AC8E8Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                        cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
                        if (CR_BIT(ctx, 2)) {
                            NV_R(27, 1);
                        }
                        NV_R(27, R(27) - 1);
                        R(3) = 0;
                        R(0) = R(27) & 0xFFu;
                        cr_cmp_u(ctx, 0, R(0), 0x1u);
                        if (!CR_BIT(ctx, 1)) {
                            R(0) = gm_u8(R(26) + 1846);
                            R(0) = R(0) &R(31);
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                R(3) = 1;
                            }
                        }
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(3) = R(26);
                            R(4) = R(28);
                            R(6) = R(29);
                            R(5) = R(27) & 0xFFu;
                            BL(0x80AC8ED8u, hle_fn_3_125EF0);
                            gm_set_u8(R(30) + 1864, R(23));
                        } else {
                            R(0) = gm_u8(R(26) + 1842);
                            R(0) = R(0) &R(31);
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                R(3) = R(26);
                                R(4) = R(28);
                                R(6) = R(29);
                                R(5) = R(27) & 0xFFu;
                                BL(0x80AC8F00u, hle_fn_3_125E50);
                                gm_set_u8(R(30) + 1864, R(23));
                            } else {
                                R(3) = R(26);
                                R(4) = R(28);
                                R(6) = R(29);
                                R(5) = R(27) & 0xFFu;
                                BL(0x80AC8F1Cu, hle_fn_3_125F40);
                                R(0) = R(27) + 1;
                                gm_set_u8(R(30) + 1860, R(0));
                                gm_set_u8(R(30) + 1864, R(24));
                                gm_set_u8(R(30) + 1868, R(24));
                                gm_set_u32(R(26) + 1852, R(25));
                            }
                        }
                    }
                }
            }
        }
        NV_R(29, R(29) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 64;
}

/* 0x80AC8F60: (by use) calls getPlayer, fn_80056BD0, getYoshi; 3 calls to the row's own */
static void wb_f8F60(GM_CTX) {
    I2_FN(0x80AC8F60u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    NV_R(31, 0);
    NV_R(28, 1);
    NV_R(29, 2);
    for (;;) {
        R(0) = gm_u8(R(30) + 1837);
        { uint32_t s_ = R(31) & 63; R(27) = s_ > 31 ? 0 : R(28) << s_; }
        NV_R(26, 0);
        NV_R(25, 0);
        R(0) = R(0) &R(27);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x80AC8FA4u, hle_getPlayer__9daPyMng_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(25, R(3));
            NV_R(26, 1);
            if (!CR_BIT(ctx, 2)) {
                BL(0x80AC8FB8u, hle_fn_80056BD0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    NV_R(26, 2);
                }
            }
        }
        R(0) = gm_u8(R(30) + 1838);
        R(0) = R(0) &R(27);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x80AC8FD8u, hle_getYoshi__9daPyMng_cFi);
            NV_R(25, R(3));
            NV_R(26, 3);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(25), 0);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
            if (CR_BIT(ctx, 2)) {
                NV_R(26, 1);
            }
            NV_R(26, R(26) - 1);
            R(3) = 0;
            R(0) = R(26) & 0xFFu;
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            if (!CR_BIT(ctx, 1)) {
                R(0) = gm_u8(R(30) + 1846);
                R(0) = R(0) &R(27);
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = 1;
                }
            }
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(30);
                R(4) = R(25);
                R(6) = R(31);
                R(5) = R(26) & 0xFFu;
                BL(0x80AC9034u, hle_fn_3_125EF0);
                R(3) = R(30) + R(31);
                gm_set_u8(R(3) + 1864, R(29));
            } else {
                R(0) = gm_u8(R(30) + 1842);
                R(0) = R(0) &R(27);
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(30);
                    R(4) = R(25);
                    R(6) = R(31);
                    R(5) = R(26) & 0xFFu;
                    BL(0x80AC9060u, hle_fn_3_125E50);
                    R(3) = R(30) + R(31);
                    gm_set_u8(R(3) + 1864, R(29));
                } else {
                    R(3) = R(30);
                    R(4) = R(25);
                    R(6) = R(31);
                    R(5) = R(26) & 0xFFu;
                    BL(0x80AC9080u, hle_fn_3_125F40);
                    R(3) = R(30) + R(31);
                    R(0) = R(26) + 1;
                    gm_set_u8(R(3) + 1860, R(0));
                    gm_set_u8(R(3) + 1864, R(28));
                }
            }
        }
        NV_R(31, R(31) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
}

/* 0x80AC90C0: (by use) calls getYoshi, getPlayer; 1 call to the row's own */
static void wb_f90C0(GM_CTX) {
    I2_FN(0x80AC90C0u);
    gptr sp = gm_frame_sp;
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(28, 0);
    NV_R(31, 2);
    NV_R(30, 1);
    for (;;) {
        NV_R(29, R(26) + R(28));
        R(0) = gm_u8(R(29) + 1864);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u8(R(26) + 1842);
            { uint32_t s_ = R(28) & 63; R(0) = s_ > 31 ? 0 : R(30) << s_; }
            R(0) = R(3) &R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(29) + 1860);
                cr_cmp_u(ctx, 0, R(0), 0x3u);
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(28);
                    BL(0x80AC911Cu, hle_getYoshi__9daPyMng_cFi);
                } else {
                    R(3) = R(28);
                    BL(0x80AC9128u, hle_getPlayer__9daPyMng_cFi);
                }
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                R(4) = R(3);
                if (!CR_BIT(ctx, 2)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
                    R(3) = 0;
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = gm_u8(R(29) + 1868);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(3) = 1;
                        }
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(5) = gm_u8(R(29) + 1860);
                        R(3) = R(26);
                        R(6) = R(28);
                        R(0) = R(5) - 1;
                        R(5) = R(0) & 0xFFu;
                        BL(0x80AC9170u, hle_fn_3_125E50);
                        gm_set_u8(R(29) + 1864, R(31));
                    }
                }
            }
        }
        NV_R(28, R(28) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 32;
}

/* 0x80AC91A0: (by use) calls getPlayer, fn_80056BD0, testFlag, fn_8005E780; 1 call to the row's own */
static void wb_f91A0(GM_CTX) {
    I2_FN(0x80AC91A0u);
    gptr sp = gm_frame_sp;
    NV_R(25, R(3));
    NV_R(28, 0);
    NV_R(30, 1);
    NV_R(31, 2);
    for (;;) {
        R(3) = gm_u8(R(25) + 1837);
        { uint32_t s_ = R(28) & 63; R(0) = s_ > 31 ? 0 : R(30) << s_; }
        NV_R(27, 0);
        NV_R(26, 0);
        R(0) = R(3) &R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(28);
            BL(0x80AC91E4u, hle_getPlayer__9daPyMng_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(26, R(3));
            NV_R(27, 1);
            if (!CR_BIT(ctx, 2)) {
                BL(0x80AC91F8u, hle_fn_80056BD0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    NV_R(27, 2);
                }
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(26);
            R(4) = 43;
            BL(0x80AC9218u, hle_testFlag__10daPlBase_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = R(26) + 3748;
                BL(0x80AC9228u, hle_fn_8005E780);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    NV_R(29, R(25) + R(28));
                    R(0) = gm_u8(R(29) + 1864);
                    cr_cmp_u(ctx, 0, R(0), 0x2u);
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = R(25);
                        R(4) = R(26);
                        R(5) = R(27);
                        R(6) = R(28);
                        BL(0x80AC9254u, hle_fn_3_125EF0);
                        gm_set_u8(R(29) + 1864, R(31));
                    }
                }
            }
        }
        NV_R(28, R(28) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
}

/* 0x80AC9280: (by use) 1 virtual / pointer call */
static void wb_f9280(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = WB_BSS_C78C;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80AC92A0: (by use) no calls */
static void wb_f92A0(GM_CTX) {
    R(0) = gm_u32(R(3) + 1852);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (!CR_BIT(ctx, 2)) return;
    R(4) = gm_u8(R(3) + 1868);
    R(0) = 2;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        gm_set_u8(R(3) + 1864, R(0));
    }
    R(4) = gm_u8(R(3) + 1869);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        gm_set_u8(R(3) + 1865, R(0));
    }
    R(4) = gm_u8(R(3) + 1870);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        gm_set_u8(R(3) + 1866, R(0));
    }
    R(4) = gm_u8(R(3) + 1871);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (CR_BIT(ctx, 2)) return;
    gm_set_u8(R(3) + 1867, R(0));
}

/* 0x80AC9300: (by use) no calls */
static void wb_f9300(GM_CTX) {
    LFS(1, R(3) + 1828);
    LFS(0, R(3) + AC_POS_Y);
    LFS(2, R(3) + 1824);
    cr_fcmp(ctx, 0, F(1), F(0));
    STFS(R(3) + AC_POS_X, 2);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80AD0000u;
        STFS(R(3) + AC_POS_Y, 1);
        LFS(0, WB_RO_577C);
        STFS(R(3) + AC_SCALE_X, 0);
        STFS(R(3) + AC_SCALE_Y, 0);
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x80AC9340: vf2EC (vtable + 0x2EC: a daEnWhiteBlock_c virtual) */
static void wb_vf2EC(GM_CTX) {
    I2_FN(0x80AC9340u);
    NV_R(31, R(3));
    BL(0x80AC9358u, hle_fn_3_126530);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80AC9368u, hle_fn_3_1264B0);
    }
}

/* 0x80AC9380: (by use) no calls */
static void wb_f9380(GM_CTX) {
    LFS(1, R(3) + 1828);
    LFS(0, R(3) + AC_POS_Y);
    LFS(2, R(3) + 1824);
    cr_fcmp(ctx, 0, F(1), F(0));
    STFS(R(3) + AC_POS_X, 2);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80AD0000u;
        STFS(R(3) + AC_POS_Y, 1);
        LFS(0, WB_RO_577C);
        STFS(R(3) + AC_SCALE_X, 0);
        STFS(R(3) + AC_SCALE_Y, 0);
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x80AC93C0: vf2F0 (vtable + 0x2F0: a daEnWhiteBlock_c virtual) */
static void wb_vf2F0(GM_CTX) {
    I2_FN(0x80AC93C0u);
    NV_R(31, R(3));
    BL(0x80AC93D8u, hle_fn_3_1265B0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = WB_BSS_C850;
        ctx->ctr = R(12);
        { ctx->lr = 0x80AC93FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80AC9410: initializeState_Wait (daEnWhiteBlock_c::StateID_Wait, a virtual: its PTMF {0, vtable + 0x2F4}) */
static void wb_initializeState_Wait(GM_CTX) {
    R(0) = 2;
    gm_set_u8(R(3) + 1673, R(0));
}

/* 0x80AC9420: finalizeState_Wait (daEnWhiteBlock_c::StateID_Wait, a virtual: its PTMF {0, vtable + 0x2FC}) */
static void wb_finalizeState_Wait(GM_CTX) {
}

/* 0x80AC9430: executeState_Wait (daEnWhiteBlock_c::StateID_Wait, a virtual: its PTMF {0, vtable + 0x2F8}) */
static void wb_executeState_Wait(GM_CTX) {
    I2_FN(0x80AC9430u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(4) = gm_u32(D_80429D40);
    R(0) = gm_u32(R(4) + 20);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 1876);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            BL(0x80AC9468u, hle_fn_3_1263D0);
        }
        R(3) = R(31);
        BL(0x80AC9470u, hle_fn_3_125CA0);
    }
}

/* 0x80AC9490: upMove_Begin (vtable + 0x2A4) (the slot's base: upMove_Begin) */
static void wb_upMove_Begin(GM_CTX) {
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(1, WB_RO_589C);
    R(0) = 0;
    LFS(0, WB_RO_58A0);
    STFS(R(3) + AC_SPEED_Y, 1);
    STFS(R(3) + 1588, 0);
    gm_set_u8(R(3) + 1673, R(0));
}

/* 0x80AC94C0: upMove_End (vtable + 0x2AC) (the slot's base: upMove_End) */
static void wb_upMove_End(GM_CTX) {
    R(0) = 2;
    gm_set_u8(R(3) + 1673, R(0));
}

/* 0x80AC94D0: upMove_Execute (vtable + 0x2A8) (the slot's base: upMove_Execute) */
static void wb_upMove_Execute(GM_CTX) {
    I2_FN(0x80AC94D0u);
    R(5) = WB_RO_5768;
    LFS(0, WB_RO_5774);
    NV_R(31, R(3));
    LFS(2, R(3) + AC_SPEED_Y);
    LFS(1, R(3) + 1588);
    FS(1, F(2) - F(1));
    STFS(R(3) + AC_SPEED_Y, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(4) = 0;
        R(0) = -1;
        gm_set_u8(R(3) + 1663, R(4));
        gm_set_u8(R(3) + 909, R(0));
    }
    LFS(1, R(3) + AC_SPEED_Y);
    LFS(0, WB_RO_58A4);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        LFS(0, WB_RO_589C);
        STFS(R(3) + AC_SPEED_Y, 0);
    }
    R(3) = R(31);
    BL(0x80AC953Cu, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 748);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC9550u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80AC9570: downMove_Begin (vtable + 0x2B0) (the slot's base: downMove_Begin) */
static void wb_downMove_Begin(GM_CTX) {
    I2_FN(0x80AC9570u);
    NV_R(31, R(3));
    BL(0x80AC9588u, hle_fn_3_125CF0);
    R(4) = 0x80AD0000u;
    R(3) = 0x80AD0000u;
    LFS(1, WB_RO_58A4);
    R(0) = 1;
    LFS(0, WB_RO_58A0);
    STFS(R(31) + AC_SPEED_Y, 1);
    STFS(R(31) + 1588, 0);
    gm_set_u8(R(31) + 1673, R(0));
}

/* 0x80AC95C0: downMove_End (vtable + 0x2B8) (the slot's base: downMove_End) */
static void wb_downMove_End(GM_CTX) {
    R(0) = 2;
    gm_set_u8(R(3) + 1673, R(0));
}

/* 0x80AC95D0: downMove_Execute (vtable + 0x2B4) (the slot's base: downMove_Execute) */
static void wb_downMove_Execute(GM_CTX) {
    I2_FN(0x80AC95D0u);
    R(4) = 0x80AD0000u;
    LFS(0, WB_RO_589C);
    NV_R(31, R(3));
    LFS(2, R(3) + AC_SPEED_Y);
    LFS(1, R(3) + 1588);
    FS(1, F(2) + F(1));
    STFS(R(3) + AC_SPEED_Y, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        STFS(R(3) + AC_SPEED_Y, 0);
    }
    R(3) = R(31);
    BL(0x80AC9614u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(31);
    BL(0x80AC961Cu, hle_fn_3_1264D0);
    R(3) = R(31);
    BL(0x80AC9624u, hle_fn_3_125D30);
    R(3) = R(31);
    BL(0x80AC962Cu, hle_fn_3_125FE0);
    R(3) = R(31);
    BL(0x80AC9634u, hle_fn_3_1263D0);
    R(0) = gm_u8(R(31) + 1847);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(1, R(31) + AC_SPEED_Y);
        LFS(0, WB_RO_5774);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            R(0) = 1;
            gm_set_u8(R(31) + 1847, R(0));
        }
    }
    R(0) = gm_u8(R(31) + 1847);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80AC9674u, hle_fn_3_126190);
        R(0) = 2;
        gm_set_u8(R(31) + 1847, R(0));
    } else {
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x80AC9694u, hle_fn_3_1262F0);
        }
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 752);
    ctx->ctr = R(12);
    { ctx->lr = 0x80AC96A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80AC96C0: (by use) no calls */
static void wb_f96C0(GM_CTX) {
    R(4) = 1;
    R(0) = 8;
    gm_set_u32(R(3) + 1872, R(4));
    gm_set_u32(R(3) + 1876, R(0));
}

/* 0x80AC96E0: (by use) no calls */
static void wb_f96E0(GM_CTX) {
}

/* 0x80AC96F0: (by use) 5 calls to the row's own; 1 virtual / pointer call */
static void wb_f96F0(GM_CTX) {
    I2_FN(0x80AC96F0u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1872);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1872, R(0));
    }
    R(3) = R(31);
    BL(0x80AC9720u, hle_fn_3_1264D0);
    R(3) = R(31);
    BL(0x80AC9728u, hle_fn_3_125D30);
    R(3) = R(31);
    R(4) = 1;
    BL(0x80AC9734u, hle_fn_3_1262F0);
    R(3) = R(31);
    BL(0x80AC973Cu, hle_fn_3_1263D0);
    R(0) = gm_u32(R(31) + 1872);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u8(R(31) + 1848, R(0));
        R(4) = 0x80B20000u;
        R(3) = R(31);
        gm_set_u8(R(31) + 1842, R(0));
        R(4) = WB_BSS_C78C;
        gm_set_u8(R(31) + 1839, R(0));
        gm_set_u8(R(31) + 1840, R(0));
        gm_set_u8(R(31) + 1846, R(0));
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80AC977Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
    BL(0x80AC9784u, hle_fn_3_125CA0);
}

/* 0x80AC97A0: dtor (vtable + 0x48) */
static void wb_dtor(GM_CTX) {
    I2_FN(0x80AC97A0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1720;
        BL(0x80AC97D0u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1688;
        R(4) = -1;
        BL(0x80AC97DCu, __dt__16dHeapAllocator_cFv_80069060);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30) + 1332;
            R(4) = -1;
            BL(0x80AC97F0u, hle___dt__9dBg_ctr_cFv);
            R(3) = R(30);
            R(4) = 0;
            BL(0x80AC97FCu, hle___dt__5dEn_cFv);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80AC980Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80AC9830: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, whiteblock_static_init_c9830: static initialiser of daEnWhiteBlock_c: Wait 0x80B1C78C, UpMove 0x80B1C7CC and DownMove 0x80B1C80C as sFStateVirtualID_c (vtable 0x80B10314, bases from fn_3_125560, fn_3_126EB0, fn_3_126EA0), then DownWait 0x80B1C850 as an sFStateID_c (vtable 0x80B10348), functions from 0x80B101F8, each named (0x80B10288..) and registered for destruction with 0x80AC9C10) */
static void wb_staticInit(GM_CTX) {
    I2_FN(0x80AC9830u);
    gptr sp = gm_frame_sp;
    NV_R(28, 0x80B10000u);
    NV_R(27, 0x80B20000u);
    NV_R(28, WB_PROFILE);
    R(5) = WB_PTMF;
    R(11) = gm_u32(WB_PTMF);
    R(4) = WB_PTMF + 12;
    R(3) = WB_PTMF + 24;
    R(10) = gm_u32(WB_PTMF + 4);
    NV_R(27, WB_BSS_C780);
    R(9) = gm_u32(WB_PTMF + 8);
    NV_R(24, WB_DATA_0288);
    R(8) = gm_u32(WB_PTMF + 12);
    R(7) = gm_u32(WB_PTMF + 16);
    R(6) = gm_u32(WB_PTMF + 20);
    R(5) = gm_u32(WB_PTMF + 24);
    R(4) = gm_u32(WB_PTMF + 28);
    R(0) = gm_u32(WB_PTMF + 32);
    gm_set_u32(sp + 116, R(11));
    gm_set_u32(sp + 120, R(10));
    gm_set_u32(sp + 124, R(9));
    gm_set_u32(sp + 128, R(8));
    gm_set_u32(sp + 132, R(7));
    gm_set_u32(sp + 136, R(6));
    gm_set_u32(sp + 140, R(5));
    gm_set_u32(sp + 144, R(4));
    gm_set_u32(sp + 148, R(0));
    BL(0x80AC98B0u, hle_fn_3_125560);
    NV_R(25, R(3));
    R(4) = R(24);
    R(3) = WB_BSS_C78C;
    BL(0x80AC98C0u, hle___ct__12dStateBase_cFPCc);
    R(3) = WB_BSS_C78C;
    NV_R(24, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    NV_R(30, 0x80B10000u);
    R(11) = gm_u32(sp + 148);
    NV_R(30, WB_DATA_0314);
    R(10) = gm_u32(sp + 128);
    NV_R(29, 0x80B10000u);
    R(9) = gm_u32(sp + 132);
    NV_R(31, 0x80AD0000u);
    R(8) = gm_u32(sp + 136);
    NV_R(29, WB_DATA_0348);
    R(7) = gm_u32(sp + 116);
    R(4) = D_80AC9C10;
    R(6) = gm_u32(sp + 120);
    R(5) = WB_BSS_C780;
    R(0) = gm_u32(sp + 124);
    gm_set_u32(WB_BSS_C798, R(24));
    gm_set_u32(WB_BSS_C79C, R(12));
    gm_set_u32(WB_BSS_C7A0, R(11));
    gm_set_u32(WB_BSS_C7A4, R(10));
    gm_set_u32(WB_BSS_C7A8, R(9));
    gm_set_u32(WB_BSS_C7AC, R(8));
    gm_set_u32(WB_BSS_C7B0, R(7));
    gm_set_u32(WB_BSS_C7B4, R(6));
    gm_set_u32(WB_BSS_C7B8, R(0));
    gm_set_u32(WB_BSS_C78C, R(30));
    gm_set_u32(WB_BSS_C7BC, R(25));
    BL(0x80AC9934u, __register_global_object_809A2E40);
    R(5) = WB_DATA_021C;
    R(4) = WB_DATA_0228;
    R(3) = WB_DATA_0234;
    R(11) = gm_u32(WB_DATA_021C);
    R(10) = gm_u32(WB_DATA_0220);
    NV_R(26, WB_DATA_02A8);
    R(9) = gm_u32(WB_DATA_0224);
    R(8) = gm_u32(WB_DATA_0228);
    R(7) = gm_u32(WB_DATA_022C);
    R(6) = gm_u32(WB_DATA_0230);
    R(5) = gm_u32(WB_DATA_0234);
    R(4) = gm_u32(WB_DATA_0238);
    R(0) = gm_u32(WB_DATA_023C);
    gm_set_u32(sp + 80, R(11));
    gm_set_u32(sp + 84, R(10));
    gm_set_u32(sp + 88, R(9));
    gm_set_u32(sp + 92, R(8));
    gm_set_u32(sp + 96, R(7));
    gm_set_u32(sp + 100, R(6));
    gm_set_u32(sp + 104, R(5));
    gm_set_u32(sp + 108, R(4));
    gm_set_u32(sp + 112, R(0));
    BL(0x80AC9990u, hle_fn_3_126EB0);
    NV_R(24, R(3));
    R(4) = R(26);
    R(3) = WB_BSS_C7CC;
    BL(0x80AC99A0u, hle___ct__12dStateBase_cFPCc);
    R(3) = WB_BSS_C7CC;
    NV_R(25, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = D_80AC9C10;
    R(11) = gm_u32(sp + 112);
    R(5) = WB_BSS_C7C0;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(WB_BSS_C7D8, R(25));
    gm_set_u32(WB_BSS_C7DC, R(12));
    gm_set_u32(WB_BSS_C7E0, R(11));
    gm_set_u32(WB_BSS_C7E4, R(10));
    gm_set_u32(WB_BSS_C7E8, R(9));
    gm_set_u32(WB_BSS_C7EC, R(8));
    gm_set_u32(WB_BSS_C7F0, R(7));
    gm_set_u32(WB_BSS_C7F4, R(6));
    gm_set_u32(WB_BSS_C7F8, R(0));
    gm_set_u32(WB_BSS_C7CC, R(30));
    gm_set_u32(WB_BSS_C7FC, R(24));
    BL(0x80AC9A00u, __register_global_object_809A2E40);
    R(5) = WB_DATA_0240;
    R(4) = WB_DATA_024C;
    R(3) = WB_DATA_0258;
    R(11) = gm_u32(WB_DATA_0240);
    R(10) = gm_u32(WB_DATA_0244);
    NV_R(26, WB_DATA_02CC);
    R(9) = gm_u32(WB_DATA_0248);
    R(8) = gm_u32(WB_DATA_024C);
    R(7) = gm_u32(WB_DATA_0250);
    R(6) = gm_u32(WB_DATA_0254);
    R(5) = gm_u32(WB_DATA_0258);
    R(4) = gm_u32(WB_DATA_025C);
    R(0) = gm_u32(WB_DATA_0260);
    gm_set_u32(sp + 44, R(11));
    gm_set_u32(sp + 48, R(10));
    gm_set_u32(sp + 52, R(9));
    gm_set_u32(sp + 56, R(8));
    gm_set_u32(sp + 60, R(7));
    gm_set_u32(sp + 64, R(6));
    gm_set_u32(sp + 68, R(5));
    gm_set_u32(sp + 72, R(4));
    gm_set_u32(sp + 76, R(0));
    BL(0x80AC9A5Cu, hle_fn_3_126EA0);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = WB_BSS_C80C;
    BL(0x80AC9A6Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = WB_BSS_C80C;
    NV_R(26, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80AC9C10;
    R(11) = gm_u32(sp + 76);
    R(5) = WB_BSS_C800;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(WB_BSS_C818, R(26));
    gm_set_u32(WB_BSS_C81C, R(12));
    gm_set_u32(WB_BSS_C820, R(11));
    gm_set_u32(WB_BSS_C824, R(10));
    gm_set_u32(WB_BSS_C828, R(9));
    gm_set_u32(WB_BSS_C82C, R(8));
    gm_set_u32(WB_BSS_C830, R(7));
    gm_set_u32(WB_BSS_C834, R(6));
    gm_set_u32(WB_BSS_C838, R(0));
    gm_set_u32(WB_BSS_C80C, R(30));
    gm_set_u32(WB_BSS_C83C, R(25));
    BL(0x80AC9ACCu, __register_global_object_809A2E40);
    R(3) = WB_DATA_0264;
    R(6) = WB_DATA_0270;
    R(5) = WB_DATA_027C;
    NV_R(26, gm_u32(WB_DATA_0264));
    R(12) = gm_u32(WB_DATA_0268);
    R(4) = WB_DATA_02F0;
    R(11) = gm_u32(WB_DATA_026C);
    R(3) = WB_BSS_C850;
    R(10) = gm_u32(WB_DATA_0270);
    R(9) = gm_u32(WB_DATA_0274);
    R(8) = gm_u32(WB_DATA_0278);
    R(7) = gm_u32(WB_DATA_027C);
    R(6) = gm_u32(WB_DATA_0280);
    R(0) = gm_u32(WB_DATA_0284);
    gm_set_u32(sp + 8, R(26));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80AC9B2Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = WB_BSS_C850;
    NV_R(26, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = 0x80AD0000u;
    R(11) = gm_u32(sp + 40);
    R(4) = D_80AC9BB0;
    R(10) = gm_u32(sp + 20);
    R(5) = WB_BSS_C840;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(WB_BSS_C850, R(29));
    gm_set_u32(WB_BSS_C85C, R(26));
    gm_set_u32(WB_BSS_C860, R(12));
    gm_set_u32(WB_BSS_C864, R(11));
    gm_set_u32(WB_BSS_C868, R(10));
    gm_set_u32(WB_BSS_C86C, R(9));
    gm_set_u32(WB_BSS_C870, R(8));
    gm_set_u32(WB_BSS_C874, R(7));
    gm_set_u32(WB_BSS_C878, R(6));
    gm_set_u32(WB_BSS_C87C, R(0));
    BL(0x80AC9B8Cu, __register_global_object_809A2E40);
    R(11) = sp + 192;
}

/* 0x80AC9C70: a state's base StateID (sFStateVirtualID_c: returns StateID_DownMove__15daEnBlockMain_c, 0x80352A74) - (gm_en_enemies.c, whiteblock_base_state_downmove_c9c70: returns daEnBlockMain_c::StateID_DownMove 0x80352A74, the base of daEnWhiteBlock_c::StateID_DownMove) */
static void wb_superID_DownMove(GM_CTX) {
    R(3) = D_80352A74;
}

/* 0x80AC9C80: a state's base StateID (sFStateVirtualID_c: returns StateID_UpMove__15daEnBlockMain_c, 0x80352A34) - (gm_en_enemies.c, whiteblock_base_state_upmove_c9c80: returns daEnBlockMain_c::StateID_UpMove 0x80352A34, the base of daEnWhiteBlock_c::StateID_UpMove) */
static void wb_superID_UpMove(GM_CTX) {
    R(3) = D_80352A34;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void en18_test_hook(GM_CTX);   /* (below: RT_TEST_EN18, RT_GM_SELFTEST=en18) */
GM_HLE_INT (fn_3_118F80, A(0), WIG_SIZE) { wig_build(GM_PASS); }
GM_HLE_INT (fn_3_118FE0, A(0), WIG_SIZE) { wig_create(GM_PASS); }
GM_HLE_INT (fn_3_119050, A(0), WIG_SIZE) { wig_execute(GM_PASS); }
GM_HLE_VOID(fn_3_1190C0, A(0), WIG_SIZE) { wig_fBE90(GM_PASS); }
GM_HLE_VOID(fn_3_119160, A(0), WIG_SIZE) { wig_fBF30(GM_PASS); }
GM_HLE_VOID(fn_3_119200, A(0), WIG_SIZE) { wig_fBFD0(GM_PASS); }
GM_HLE_VOID(fn_3_119260, A(0), WIG_SIZE) { wig_fC030(GM_PASS); }
GM_HLE_VOID(fn_3_1192A0, A(0), WIG_SIZE) { wig_fC070(GM_PASS); }
GM_HLE_VOID(fn_3_1192B0, A(0), WIG_SIZE) { wig_fC080(GM_PASS); }
GM_HLE_VOID(fn_3_1193C0, A(0), WIG_SIZE) { wig_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_119410, A(0), WIG_SIZE) { wig_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_119420, A(0), WIG_SIZE) { wig_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_1194A0, A(0), WIG_SIZE) { wig_initializeState_Waki(GM_PASS); }
GM_HLE_VOID(fn_3_1194B0, A(0), WIG_SIZE) { wig_finalizeState_Waki(GM_PASS); }
GM_HLE_VOID(fn_3_1194C0, A(0), WIG_SIZE) { wig_executeState_Waki(GM_PASS); }
GM_HLE_VOID(fn_3_119590, A(0), WIG_SIZE) { wig_initializeState_Watch(GM_PASS); }
GM_HLE_VOID(fn_3_1195A0, A(0), WIG_SIZE) { wig_finalizeState_Watch(GM_PASS); }
GM_HLE_VOID(fn_3_1195B0, A(0), WIG_SIZE) { wig_executeState_Watch(GM_PASS); }
GM_HLE_INT (fn_3_119650, A(0), WIG_SIZE) { wig_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_1196B0, WIG_SID_BASE, WIG_SID_LEN) { wig_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_119AB0, A(0), WJU_SIZE) { wju_build(GM_PASS); }
GM_HLE_INT (fn_3_119B00, A(0), WJU_SIZE) { wju_create(GM_PASS); }
GM_HLE_INT (fn_3_119B70, A(0), WJU_SIZE) { wju_execute(GM_PASS); }
GM_HLE_VOID(fn_3_119BC0, A(0), WJU_SIZE) { wju_playerInRect(GM_PASS); }
GM_HLE_VOID(fn_3_119CB0, A(0), WJU_SIZE) { wju_fCA80(GM_PASS); }
GM_HLE_VOID(fn_3_119D40, A(0), WJU_SIZE) { wju_spawnJugem(GM_PASS); }
GM_HLE_VOID(fn_3_119DF0, A(0), WJU_SIZE) { wju_spawnTick(GM_PASS); }
GM_HLE_VOID(fn_3_119E60, A(0), WJU_SIZE) { wju_handOver(GM_PASS); }
GM_HLE_VOID(fn_3_119E80, A(0), WJU_SIZE) { wju_initializeState_WakiMove(GM_PASS); }
GM_HLE_VOID(fn_3_119EA0, A(0), WJU_SIZE) { wju_finalizeState_WakiMove(GM_PASS); }
GM_HLE_VOID(fn_3_119EB0, A(0), WJU_SIZE) { wju_executeState_WakiMove(GM_PASS); }
GM_HLE_INT (fn_3_119F60, A(0), WJU_SIZE) { wju_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_119FC0, WJU_SID_BASE, WJU_SID_LEN) { wju_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_11A250, A(0), WPK_SIZE) { wpk_build(GM_PASS); }
GM_HLE_VOID(fn_3_11A2F0, A(0), WPK_SIZE) { wpk_fD0C0(GM_PASS); }
GM_HLE_INT (fn_3_11A330, A(0), WPK_SIZE) { wpk_create(GM_PASS); }
GM_HLE_VOID(fn_3_11A490, A(0), WPK_SIZE) { wpk_fD260(GM_PASS); }
GM_HLE_INT (fn_3_11A580, A(0), WPK_SIZE) { wpk_execute(GM_PASS); }
GM_HLE_INT (fn_3_11A620, A(0), WPK_SIZE) { wpk_draw(GM_PASS); }
GM_HLE_VOID(fn_3_11A650, A(0), WPK_SIZE) { wpk_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_11A660, A(0), WPK_SIZE) { wpk_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_11A670, A(0), WPK_SIZE) { wpk_fD440(GM_PASS); }
GM_HLE_VOID(fn_3_11A740, A(0), WPK_SIZE) { wpk_fD510(GM_PASS); }
GM_HLE_VOID(fn_3_11A770, A(0), WPK_SIZE) { wpk_fD540(GM_PASS); }
GM_HLE_VOID(fn_3_11A8B0, A(0), WPK_SIZE) { wpk_fD680(GM_PASS); }
GM_HLE_INT (fn_3_11A930, A(0), WPK_SIZE) { wpk_hitCallback_YoshiHipAttk(GM_PASS); }
GM_HLE_INT (fn_3_11AA50, A(0), WPK_SIZE) { wpk_hitCallback_PenguinSlide(GM_PASS); }
GM_HLE_VOID(fn_3_11ABE0, A(0), WPK_SIZE) { wpk_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_INT (fn_3_11AC40, A(0), WPK_SIZE) { wpk_hitCallback_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_11AD50, A(0), WPK_SIZE) { wpk_fDB20(GM_PASS); }
GM_HLE_VOID(fn_3_11AE90, A(0), WPK_SIZE) { wpk_CreateIceActors(GM_PASS); }
GM_HLE_VOID(fn_3_11AFF0, A(0), WPK_SIZE) { wpk_fDDC0(GM_PASS); }
GM_HLE_VOID(fn_3_11B010, A(0), WPK_SIZE) { wpk_vf258(GM_PASS); }
GM_HLE_VOID(fn_3_11B020, A(0), WPK_SIZE) { wpk_initializeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_11B130, A(0), WPK_SIZE) { wpk_finalizeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_11B140, A(0), WPK_SIZE) { wpk_executeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_11B2D0, A(0), WPK_SIZE) { wpk_initializeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_11B2F0, A(0), WPK_SIZE) { wpk_finalizeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_11B300, A(0), WPK_SIZE) { wpk_executeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_11B400, A(0), WPK_SIZE) { wpk_initializeState_AttackSt(GM_PASS); }
GM_HLE_VOID(fn_3_11B4C0, A(0), WPK_SIZE) { wpk_finalizeState_AttackSt(GM_PASS); }
GM_HLE_VOID(fn_3_11B4D0, A(0), WPK_SIZE) { wpk_executeState_AttackSt(GM_PASS); }
GM_HLE_VOID(fn_3_11B600, A(0), WPK_SIZE) { wpk_initializeState_Attack(GM_PASS); }
GM_HLE_VOID(fn_3_11B690, A(0), WPK_SIZE) { wpk_finalizeState_Attack(GM_PASS); }
GM_HLE_VOID(fn_3_11B6A0, A(0), WPK_SIZE) { wpk_executeState_Attack(GM_PASS); }
GM_HLE_VOID(fn_3_11B740, A(0), WPK_SIZE) { wpk_initializeState_AttackEd(GM_PASS); }
GM_HLE_VOID(fn_3_11B7F0, A(0), WPK_SIZE) { wpk_finalizeState_AttackEd(GM_PASS); }
GM_HLE_VOID(fn_3_11B800, A(0), WPK_SIZE) { wpk_executeState_AttackEd(GM_PASS); }
GM_HLE_VOID(fn_3_11B960, A(0), WPK_SIZE) { wpk_initializeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_11BB20, A(0), WPK_SIZE) { wpk_finalizeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_11BB30, A(0), WPK_SIZE) { wpk_executeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_11BBC0, A(2), 48) { wpk_headNodeCallback(GM_PASS); }
GM_HLE_VOID(fn_3_11BC90, A(0), WPK_SIZE) { wpk_vf25C(GM_PASS); }
GM_HLE_VOID(fn_3_11BCA0, A(0), WPK_SIZE) { wpk_vf5C(GM_PASS); }
GM_HLE_VOID(fn_3_11BCB0, A(0), WPK_SIZE) { wpk_kill(GM_PASS); }
GM_HLE_INT (fn_3_11BCC0, A(0), WPK_SIZE) { wpk_hitCallback_Spin(GM_PASS); }
GM_HLE_INT (fn_3_11BCD0, A(0), WPK_SIZE) { wpk_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_3_11BCE0, A(0), WPK_SIZE) { wpk_hitCallback_Slip(GM_PASS); }
GM_HLE_INT (fn_3_11BCF0, A(0), WPK_SIZE) { wpk_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_11BD80, WPK_SID_BASE, WPK_SID_LEN) { wpk_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_11C310, A(0), WPK_SIZE) { wpk_superID_DieFall(GM_PASS); }
GM_HLE_INT (fn_3_11C600, A(0), WIS_SIZE) { wis_build(GM_PASS); }
GM_HLE_INT (fn_3_11C650, A(0), WIS_SIZE) { wis_create(GM_PASS); }
GM_HLE_INT (fn_3_11C680, A(0), WIS_SIZE) { wis_execute(GM_PASS); }
GM_HLE_INT (fn_3_11C690, A(0), WIS_SIZE) { wis_draw(GM_PASS); }
GM_HLE_VOID(fn_3_11C6A0, A(0), WIS_SIZE) { wis_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_11C6B0, A(0), WIS_SIZE) { wis_doDelete(GM_PASS); }
GM_HLE_INT (fn_3_11C6C0, A(0), WIS_SIZE) { wis_dtor(GM_PASS); }
GM_HLE_INT (fn_3_11C720, A(0), WW_SIZE) { ww_build(GM_PASS); }
GM_HLE_VOID(fn_3_11C880, A(0), WW_SIZE) { ww_fF650(GM_PASS); }
GM_HLE_VOID(fn_3_11C8C0, A(0), WW_SIZE) { ww_fF690(GM_PASS); }
GM_HLE_VOID(fn_3_11C900, A(0), WW_SIZE) { ww_fF6D0(GM_PASS); }
GM_HLE_INT (fn_3_11C960, A(0), WW_SIZE) { ww_sm_dtor(GM_PASS); }
GM_HLE_INT (fn_3_11C9D0, A(0), WW_SIZE) { ww_create(GM_PASS); }
GM_HLE_VOID(fn_3_11CB60, A(0), WW_SIZE) { ww_fF930(GM_PASS); }
GM_HLE_INT (fn_3_11CCB0, A(0), WW_SIZE) { ww_execute(GM_PASS); }
GM_HLE_VOID(fn_3_11CE20, A(0), WW_SIZE) { ww_sm_vf28(GM_PASS); }
GM_HLE_INT (fn_3_11CE30, A(0), WW_SIZE) { ww_preDraw(GM_PASS); }
GM_HLE_INT (fn_3_11CEC0, A(0), WW_SIZE) { ww_draw(GM_PASS); }
GM_HLE_VOID(fn_3_11CF20, A(0), WW_SIZE) { ww_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_11CF30, A(0), WW_SIZE) { ww_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_11CF40, A(0), WW_SIZE) { ww_vf5C(GM_PASS); }
GM_HLE_VOID(fn_3_11CFA0, A(0), WW_SIZE) { ww_fFD70(GM_PASS); }
GM_HLE_INT (fn_3_11D0F0, A(0), WW_SIZE) { ww_hitCallback_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_11D120, A(0), WW_SIZE) { ww_fFEF0(GM_PASS); }
GM_HLE_VOID(fn_3_11D1A0, A(0), WW_SIZE) { ww_fFF70(GM_PASS); }
GM_HLE_VOID(fn_3_11D1F0, A(0), WW_SIZE) { ww_fFFC0(GM_PASS); }
GM_HLE_INT (fn_3_11D2B0, A(0), WW_SIZE) { ww_hitCallback_YoshiHipAttk(GM_PASS); }
GM_HLE_VOID(fn_3_11D2F0, A(0), WW_SIZE) { ww_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_11D350, A(0), WW_SIZE) { ww_f0120(GM_PASS); }
GM_HLE_VOID(fn_3_11D430, A(0), WW_SIZE) { ww_f0200(GM_PASS); }
GM_HLE_VOID(fn_3_11D590, A(0), WW_SIZE) { ww_f0360(GM_PASS); }
GM_HLE_VOID(fn_3_11D5F0, A(0), WW_SIZE) { ww_vf230(GM_PASS); }
GM_HLE_VOID(fn_3_11D670, A(0), WW_SIZE) { ww_CreateIceActors(GM_PASS); }
GM_HLE_VOID(fn_3_11D790, A(0), WW_SIZE) { ww_vf238(GM_PASS); }
GM_HLE_VOID(fn_3_11D8B0, A(0), WW_SIZE) { ww_sm_vf18(GM_PASS); }
GM_HLE_VOID(fn_3_11D8C0, A(0), WW_SIZE) { ww_f0690(GM_PASS); }
GM_HLE_VOID(fn_3_11D950, A(0), WW_SIZE) { ww_f0720(GM_PASS); }
GM_HLE_VOID(fn_3_11DA10, A(0), WW_SIZE) { ww_vf8C(GM_PASS); }
GM_HLE_VOID(fn_3_11DB10, A(0), WW_SIZE) { ww_f08E0(GM_PASS); }
GM_HLE_VOID(fn_3_11DB80, A(0), WW_SIZE) { ww_f0950(GM_PASS); }
GM_HLE_VOID(fn_3_11DC00, A(0), WW_SIZE) { ww_f09D0(GM_PASS); }
GM_HLE_VOID(fn_3_11DCC0, A(0), WW_SIZE) { ww_initializeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_11DD80, A(0), WW_SIZE) { ww_finalizeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_11DD90, A(0), WW_SIZE) { ww_executeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_11DDE0, A(0), WW_SIZE) { ww_initializeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_11DEE0, A(0), WW_SIZE) { ww_finalizeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_11DEF0, A(0), WW_SIZE) { ww_executeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_11E110, A(0), WW_SIZE) { ww_initializeState_AttackReady(GM_PASS); }
GM_HLE_VOID(fn_3_11E220, A(0), WW_SIZE) { ww_finalizeState_AttackReady(GM_PASS); }
GM_HLE_VOID(fn_3_11E230, A(0), WW_SIZE) { ww_executeState_AttackReady(GM_PASS); }
GM_HLE_VOID(fn_3_11E390, A(0), WW_SIZE) { ww_initializeState_Attack(GM_PASS); }
GM_HLE_VOID(fn_3_11E440, A(0), WW_SIZE) { ww_finalizeState_Attack(GM_PASS); }
GM_HLE_VOID(fn_3_11E450, A(0), WW_SIZE) { ww_executeState_Attack(GM_PASS); }
GM_HLE_VOID(fn_3_11E5D0, A(0), WW_SIZE) { ww_initializeState_AttackEnd(GM_PASS); }
GM_HLE_VOID(fn_3_11E6C0, A(0), WW_SIZE) { ww_finalizeState_AttackEnd(GM_PASS); }
GM_HLE_VOID(fn_3_11E730, A(0), WW_SIZE) { ww_executeState_AttackEnd(GM_PASS); }
GM_HLE_VOID(fn_3_11E810, A(0), WW_SIZE) { ww_initializeState_Release(GM_PASS); }
GM_HLE_VOID(fn_3_11E950, A(0), WW_SIZE) { ww_finalizeState_Release(GM_PASS); }
GM_HLE_VOID(fn_3_11E960, A(0), WW_SIZE) { ww_executeState_Release(GM_PASS); }
GM_HLE_VOID(fn_3_11EB10, A(0), WW_SIZE) { ww_initializeState_EatOut(GM_PASS); }
GM_HLE_VOID(fn_3_11EC40, A(0), WW_SIZE) { ww_finalizeState_EatOut(GM_PASS); }
GM_HLE_VOID(fn_3_11EC50, A(0), WW_SIZE) { ww_executeState_EatOut(GM_PASS); }
GM_HLE_VOID(fn_3_11EDC0, A(0), WW_SIZE) { ww_initializeState_DieCrush(GM_PASS); }
GM_HLE_VOID(fn_3_11EE80, A(0), WW_SIZE) { ww_finalizeState_DieCrush(GM_PASS); }
GM_HLE_VOID(fn_3_11EE90, A(0), WW_SIZE) { ww_executeState_DieCrush(GM_PASS); }
GM_HLE_VOID(fn_3_11EF40, A(0), WW_SIZE) { ww_vf25C(GM_PASS); }
GM_HLE_INT (fn_3_11EF50, A(0), WW_SIZE) { ww_isQuakeDamage(GM_PASS); }
GM_HLE_VOID(fn_3_11EF60, A(0), WW_SIZE) { ww_eatIn(GM_PASS); }
GM_HLE_INT (fn_3_11EFB0, A(0), WW_SIZE) { ww_hitCallback_Fire(GM_PASS); }
GM_HLE_INT (fn_3_11EFE0, A(0), WW_SIZE) { ww_hitCallback_Slip(GM_PASS); }
GM_HLE_INT (fn_3_11EFF0, A(0), WW_SIZE) { ww_hitCallback_Spin(GM_PASS); }
GM_HLE_INT (fn_3_11F000, A(0), WW_SIZE) { ww_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_3_11F010, A(0), WW_SIZE) { ww_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_11F0E0, A(0), WW_SIZE) { ww_sm_vfC(GM_PASS); }
GM_HLE_VOID(fn_3_11F0F0, A(0), WW_SIZE) { ww_sm_vf10(GM_PASS); }
GM_HLE_VOID(fn_3_11F100, A(0), WW_SIZE) { ww_sm_vf14(GM_PASS); }
GM_HLE_VOID(fn_3_11F110, A(0), WW_SIZE) { ww_sm_vf1C(GM_PASS); }
GM_HLE_VOID(fn_3_11F120, A(0), WW_SIZE) { ww_sm_vf2C(GM_PASS); }
GM_HLE_VOID(fn_3_11F130, A(0), WW_SIZE) { ww_f1F00(GM_PASS); }
GM_HLE_VOID(fn_3_11F190, A(0), WW_SIZE) { ww_f1F60(GM_PASS); }
GM_HLE_VOID(fn_3_11F1A0, A(0), WW_SIZE) { ww_f1F70(GM_PASS); }
GM_HLE_VOID(fn_3_11F1C0, A(0), WW_SIZE) { ww_f1F90(GM_PASS); }
GM_HLE_VOID(fn_3_11F1E0, A(0), WW_SIZE) { ww_f1FB0(GM_PASS); }
GM_HLE_VOID(fn_3_11F200, A(0), WW_SIZE) { ww_sm_vf20(GM_PASS); }
GM_HLE_VOID(fn_3_11F210, A(0), WW_SIZE) { ww_sm_vf24(GM_PASS); }
GM_HLE_VOID(fn_3_11F220, WW_SID_BASE, WW_SID_LEN) { ww_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_11F940, A(0), WW_SIZE) { ww_superID_DieFall(GM_PASS); }
GM_HLE_INT (fn_3_11F950, A(0), WW_SIZE) { ww_superID_EatOut(GM_PASS); }
GM_HLE_INT (fn_3_11FC40, A(0), WWP_SIZE) { wwp_build(GM_PASS); }
GM_HLE_INT (fn_3_11FCD0, A(0), WWP_SIZE) { wwp_create(GM_PASS); }
GM_HLE_VOID(fn_3_11FE40, A(0), WWP_SIZE) { wwp_f2C10(GM_PASS); }
GM_HLE_VOID(fn_3_11FF20, A(0), WWP_SIZE) { wwp_f2CF0(GM_PASS); }
GM_HLE_INT (fn_3_11FFC0, A(0), WWP_SIZE) { wwp_execute(GM_PASS); }
GM_HLE_INT (fn_3_120020, A(0), WWP_SIZE) { wwp_draw(GM_PASS); }
GM_HLE_VOID(fn_3_120080, A(0), WWP_SIZE) { wwp_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_120090, A(0), WWP_SIZE) { wwp_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_1200F0, A(0), WWP_SIZE) { wwp_f2EC0(GM_PASS); }
GM_HLE_VOID(fn_3_120210, A(0), WWP_SIZE) { wwp_f2FE0(GM_PASS); }
GM_HLE_VOID(fn_3_120360, A(0), WWP_SIZE) { wwp_f3130(GM_PASS); }
GM_HLE_VOID(fn_3_1203B0, A(0), WWP_SIZE) { wwp_f3180(GM_PASS); }
GM_HLE_VOID(fn_3_120400, A(0), WWP_SIZE) { wwp_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_120410, A(0), WWP_SIZE) { wwp_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_120420, A(0), WWP_SIZE) { wwp_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_120430, A(0), WWP_SIZE) { wwp_initializeState_Damage(GM_PASS); }
GM_HLE_VOID(fn_3_120450, A(0), WWP_SIZE) { wwp_finalizeState_Damage(GM_PASS); }
GM_HLE_VOID(fn_3_120460, A(0), WWP_SIZE) { wwp_executeState_Damage(GM_PASS); }
GM_HLE_INT (fn_3_120520, A(0), WWP_SIZE) { wwp_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_1205B0, WWP_SID_BASE, WWP_SID_LEN) { wwp_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_1208F0, A(0), BH_SIZE) { bh_build(GM_PASS); }
GM_HLE_INT (fn_3_1209D0, A(0), BH_SIZE) { bh_create(GM_PASS); }
GM_HLE_INT (fn_3_120BD0, A(0), BH_SIZE) { bh_execute(GM_PASS); }
GM_HLE_INT (fn_3_120CF0, A(0), BH_SIZE) { bh_preDraw(GM_PASS); }
GM_HLE_INT (fn_3_120D40, A(0), BH_SIZE) { bh_draw(GM_PASS); }
GM_HLE_INT (fn_3_120D70, A(0), BH_SIZE) { bh_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_120DA0, A(0), BH_SIZE) { bh_f3B70(GM_PASS); }
GM_HLE_VOID(fn_3_120E90, A(0), BH_SIZE) { bh_f3C60(GM_PASS); }
GM_HLE_VOID(fn_3_120FC0, A(0), BH_SIZE) { bh_f3D90(GM_PASS); }
GM_HLE_VOID(fn_3_120FE0, A(0), BH_SIZE) { bh_f3DB0(GM_PASS); }
GM_HLE_VOID(fn_3_121120, A(0), BH_SIZE) { bh_f3EF0(GM_PASS); }
GM_HLE_VOID(fn_3_1211D0, A(0), BH_SIZE) { bh_vf288(GM_PASS); }
GM_HLE_VOID(fn_3_1211E8, A(0), BH_SIZE) { bh_f3FB8(GM_PASS); }
GM_HLE_VOID(fn_3_1211F0, A(0), BH_SIZE) { bh_vf290(GM_PASS); }
GM_HLE_VOID(fn_3_121208, A(0), BH_SIZE) { bh_f3FD8(GM_PASS); }
GM_HLE_VOID(fn_3_121210, A(0), BH_SIZE) { bh_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_121220, A(0), BH_SIZE) { bh_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_121230, A(0), BH_SIZE) { bh_executeState_Wait(GM_PASS); }
GM_HLE_INT (fn_3_121240, A(0), BH_SIZE) { bh_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_1212E0, BH_SID_BASE, BH_SID_LEN) { bh_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_121570, A(0), WBB_SIZE) { wbb_build(GM_PASS); }
GM_HLE_INT (fn_3_121600, A(0), WBB_SIZE) { wbb_create(GM_PASS); }
GM_HLE_INT (fn_3_121840, A(0), WBB_SIZE) { wbb_execute(GM_PASS); }
GM_HLE_INT (fn_3_1218A0, A(0), WBB_SIZE) { wbb_draw(GM_PASS); }
GM_HLE_INT (fn_3_1218D0, A(0), WBB_SIZE) { wbb_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_1218E0, A(0), WBB_SIZE) { wbb_callback_46B0(GM_PASS); }
GM_HLE_VOID(fn_3_121904, A(0), WBB_SIZE) { wbb_f46D4(GM_PASS); }
GM_HLE_VOID(fn_3_121910, A(0), WBB_SIZE) { wbb_f46E0(GM_PASS); }
GM_HLE_VOID(fn_3_121990, A(0), WBB_SIZE) { wbb_f4760(GM_PASS); }
GM_HLE_VOID(fn_3_1219C4, A(0), WBB_SIZE) { wbb_f4794(GM_PASS); }
GM_HLE_VOID(fn_3_1219D0, A(0), WBB_SIZE) { wbb_f47A0(GM_PASS); }
GM_HLE_VOID(fn_3_121AA0, A(0), WBB_SIZE) { wbb_f4870(GM_PASS); }
GM_HLE_VOID(fn_3_121AE0, A(0), WBB_SIZE) { wbb_f48B0(GM_PASS); }
GM_HLE_VOID(fn_3_121C00, A(0), WBB_SIZE) { wbb_f49D0(GM_PASS); }
GM_HLE_VOID(fn_3_121CE0, A(0), WBB_SIZE) { wbb_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_121CF0, A(0), WBB_SIZE) { wbb_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_121D00, A(0), WBB_SIZE) { wbb_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_3_121DC0, A(0), WBB_SIZE) { wbb_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_121E50, WBB_SID_BASE, WBB_SID_LEN) { wbb_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_1220E0, A(0), WPP_SIZE) { wpp_build(GM_PASS); }
GM_HLE_INT (fn_3_122150, A(0), WPP_SIZE) { wpp_create(GM_PASS); }
GM_HLE_VOID(fn_3_1221F0, A(0), WPP_SIZE) { wpp_f4FC0(GM_PASS); }
GM_HLE_INT (fn_3_1222A0, A(0), WPP_SIZE) { wpp_execute(GM_PASS); }
GM_HLE_INT (fn_3_1222F0, A(0), WPP_SIZE) { wpp_draw(GM_PASS); }
GM_HLE_VOID(fn_3_1223F0, A(0), WPP_SIZE) { wpp_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_122400, A(0), WPP_SIZE) { wpp_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_122450, A(0), WPP_SIZE) { wpp_CreateIceActors(GM_PASS); }
GM_HLE_VOID(fn_3_122560, A(0), WPP_SIZE) { wpp_initializeState_Waki(GM_PASS); }
GM_HLE_VOID(fn_3_122580, A(0), WPP_SIZE) { wpp_finalizeState_Waki(GM_PASS); }
GM_HLE_VOID(fn_3_122590, A(0), WPP_SIZE) { wpp_executeState_Waki(GM_PASS); }
GM_HLE_VOID(fn_3_122600, A(0), WPP_SIZE) { wpp_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_122650, A(0), WPP_SIZE) { wpp_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_122660, A(0), WPP_SIZE) { wpp_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_3_1226E0, A(0), WPP_SIZE) { wpp_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_3_1226F0, A(0), WPP_SIZE) { wpp_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_122770, WPP_SID_BASE, WPP_SID_LEN) { wpp_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_122AB0, A(0), WTP_SIZE) { wtp_build(GM_PASS); }
GM_HLE_INT (fn_3_122BA0, A(0), WTP_SIZE) { wtp_create(GM_PASS); }
GM_HLE_VOID(fn_3_122D10, A(0), WTP_SIZE) { wtp_f5AE0(GM_PASS); }
GM_HLE_INT (fn_3_122E00, A(0), WTP_SIZE) { wtp_execute(GM_PASS); }
GM_HLE_INT (fn_3_122F10, A(0), WTP_SIZE) { wtp_draw(GM_PASS); }
GM_HLE_VOID(fn_3_122F40, A(0), WTP_SIZE) { wtp_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_122F50, A(0), WTP_SIZE) { wtp_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_122FB0, A(0), WTP_SIZE) { wtp_f5D80(GM_PASS); }
GM_HLE_VOID(fn_3_123110, A(0), WTP_SIZE) { wtp_f5EE0(GM_PASS); }
GM_HLE_VOID(fn_3_123160, A(0), WTP_SIZE) { wtp_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_INT (fn_3_1231C0, A(0), WTP_SIZE) { wtp_hitCallback_YoshiHipAttk(GM_PASS); }
GM_HLE_INT (fn_3_123220, A(0), WTP_SIZE) { wtp_hitCallback_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_123280, A(0), WTP_SIZE) { wtp_CreateIceActors(GM_PASS); }
GM_HLE_VOID(fn_3_123390, A(0), WTP_SIZE) { wtp_f6160(GM_PASS); }
GM_HLE_VOID(fn_3_123450, A(0), WTP_SIZE) { wtp_f6220(GM_PASS); }
GM_HLE_VOID(fn_3_1234E0, A(0), WTP_SIZE) { wtp_f62B0(GM_PASS); }
GM_HLE_VOID(fn_3_123520, A(0), WTP_SIZE) { wtp_f62F0(GM_PASS); }
GM_HLE_VOID(fn_3_123560, A(0), WTP_SIZE) { wtp_f6330(GM_PASS); }
GM_HLE_VOID(fn_3_123630, A(0), WTP_SIZE) { wtp_f6400(GM_PASS); }
GM_HLE_VOID(fn_3_1237A0, A(0), WTP_SIZE) { wtp_f6570(GM_PASS); }
GM_HLE_VOID(fn_3_123840, A(0), WTP_SIZE) { wtp_initializeState_FooRise(GM_PASS); }
GM_HLE_VOID(fn_3_123860, A(0), WTP_SIZE) { wtp_finalizeState_FooRise(GM_PASS); }
GM_HLE_VOID(fn_3_123870, A(0), WTP_SIZE) { wtp_executeState_FooRise(GM_PASS); }
GM_HLE_VOID(fn_3_1239A0, A(0), WTP_SIZE) { wtp_initializeState_FooRise_End(GM_PASS); }
GM_HLE_VOID(fn_3_1239B0, A(0), WTP_SIZE) { wtp_finalizeState_FooRise_End(GM_PASS); }
GM_HLE_VOID(fn_3_1239C0, A(0), WTP_SIZE) { wtp_executeState_FooRise_End(GM_PASS); }
GM_HLE_VOID(fn_3_123AC0, A(0), WTP_SIZE) { wtp_initializeState_FooFall(GM_PASS); }
GM_HLE_VOID(fn_3_123AE0, A(0), WTP_SIZE) { wtp_finalizeState_FooFall(GM_PASS); }
GM_HLE_VOID(fn_3_123AF0, A(0), WTP_SIZE) { wtp_executeState_FooFall(GM_PASS); }
GM_HLE_VOID(fn_3_123C20, A(0), WTP_SIZE) { wtp_initializeState_FooFall_End(GM_PASS); }
GM_HLE_VOID(fn_3_123C30, A(0), WTP_SIZE) { wtp_finalizeState_FooFall_End(GM_PASS); }
GM_HLE_VOID(fn_3_123C40, A(0), WTP_SIZE) { wtp_executeState_FooFall_End(GM_PASS); }
GM_HLE_VOID(fn_3_123D40, A(0), WTP_SIZE) { wtp_initializeState_Hurry(GM_PASS); }
GM_HLE_VOID(fn_3_123D80, A(0), WTP_SIZE) { wtp_finalizeState_Hurry(GM_PASS); }
GM_HLE_VOID(fn_3_123D90, A(0), WTP_SIZE) { wtp_executeState_Hurry(GM_PASS); }
GM_HLE_VOID(fn_3_123E10, A(0), WTP_SIZE) { wtp_initializeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_123F50, A(0), WTP_SIZE) { wtp_finalizeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_123F60, A(0), WTP_SIZE) { wtp_executeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_124070, A(0), WTP_SIZE) { wtp_vf5C(GM_PASS); }
GM_HLE_VOID(fn_3_124080, A(0), WTP_SIZE) { wtp_vf25C(GM_PASS); }
GM_HLE_VOID(fn_3_124090, A(0), WTP_SIZE) { wtp_vf238(GM_PASS); }
GM_HLE_VOID(fn_3_1240B0, A(0), WTP_SIZE) { wtp_vf230(GM_PASS); }
GM_HLE_INT (fn_3_1240C0, A(0), WTP_SIZE) { wtp_hitCallback_Slip(GM_PASS); }
GM_HLE_INT (fn_3_1240D0, A(0), WTP_SIZE) { wtp_hitCallback_Spin(GM_PASS); }
GM_HLE_INT (fn_3_1240E0, A(0), WTP_SIZE) { wtp_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_3_1240F0, A(0), WTP_SIZE) { wtp_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_1241F0, WTP_SID_BASE, WTP_SID_LEN) { wtp_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_124780, A(0), WTP_SIZE) { wtp_superID_DieFall(GM_PASS); }
GM_HLE_INT (fn_3_124A70, A(0), WST_SIZE) { wst_build(GM_PASS); }
GM_HLE_INT (fn_3_124B30, A(0), WST_SIZE) { wst_create(GM_PASS); }
GM_HLE_INT (fn_3_124C10, A(0), WST_SIZE) { en18_test_hook(GM_PASS); wst_execute(GM_PASS); }
GM_HLE_INT (fn_3_124C70, A(0), WST_SIZE) { wst_draw(GM_PASS); }
GM_HLE_VOID(fn_3_124C80, A(0), WST_SIZE) { wst_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_124C90, A(0), WST_SIZE) { wst_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_124CA0, A(0), WST_SIZE) { wst_f7A70(GM_PASS); }
GM_HLE_VOID(fn_3_124DF0, A(0), WST_SIZE) { wst_f7BC0(GM_PASS); }
GM_HLE_VOID(fn_3_124EA0, A(0), WST_SIZE) { wst_f7C70(GM_PASS); }
GM_HLE_VOID(fn_3_124F30, A(0), WST_SIZE) { wst_f7D00(GM_PASS); }
GM_HLE_VOID(fn_3_125000, A(0), WST_SIZE) { wst_f7DD0(GM_PASS); }
GM_HLE_VOID(fn_3_125038, A(0), WST_SIZE) { wst_f7E08(GM_PASS); }
GM_HLE_VOID(fn_3_125040, A(0), WST_SIZE) { wst_f7E10(GM_PASS); }
GM_HLE_VOID(fn_3_1250D0, A(0), WST_SIZE) { wst_callback_7EA0(GM_PASS); }
GM_HLE_VOID(fn_3_125190, A(0), WST_SIZE) { wst_callback_7F60(GM_PASS); }
GM_HLE_VOID(fn_3_1252E0, A(0), WST_SIZE) { wst_callback_80B0(GM_PASS); }
GM_HLE_VOID(fn_3_125430, A(0), WST_SIZE) { wst_kill(GM_PASS); }
GM_HLE_INT (fn_3_125440, A(0), WST_SIZE) { wst_dtor(GM_PASS); }
GM_HLE_INT (fn_3_1254E0, A(0), WB_SIZE) { wb_build(GM_PASS); }
GM_HLE_INT (fn_3_125560, A(0), WB_SIZE) { wb_superID_Wait(GM_PASS); }
GM_HLE_INT (fn_3_125570, A(0), WB_SIZE) { wb_create(GM_PASS); }
GM_HLE_INT (fn_3_1256A0, A(0), WB_SIZE) { wb_execute(GM_PASS); }
GM_HLE_INT (fn_3_125740, A(0), WB_SIZE) { wb_draw(GM_PASS); }
GM_HLE_INT (fn_3_125840, A(0), WB_SIZE) { wb_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_125870, A(0), WB_SIZE) { wb_f8640(GM_PASS); }
GM_HLE_VOID(fn_3_125930, A(0), WB_SIZE) { wb_f8700(GM_PASS); }
GM_HLE_VOID(fn_3_125BB0, A(0), WB_SIZE) { wb_f8980(GM_PASS); }
GM_HLE_VOID(fn_3_125C20, A(0), WB_SIZE) { wb_f89F0(GM_PASS); }
GM_HLE_VOID(fn_3_125CA0, A(0), WB_SIZE) { wb_f8A70(GM_PASS); }
GM_HLE_VOID(fn_3_125CE4, A(0), WB_SIZE) { wb_f8AB4(GM_PASS); }
GM_HLE_VOID(fn_3_125CF0, A(0), WB_SIZE) { wb_f8AC0(GM_PASS); }
GM_HLE_VOID(fn_3_125D30, A(0), WB_SIZE) { wb_f8B00(GM_PASS); }
GM_HLE_VOID(fn_3_125DC0, A(0), WB_SIZE) { wb_f8B90(GM_PASS); }
GM_HLE_VOID(fn_3_125E50, A(0), WB_SIZE) { wb_f8C20(GM_PASS); }
GM_HLE_VOID(fn_3_125EF0, A(0), WB_SIZE) { wb_f8CC0(GM_PASS); }
GM_HLE_VOID(fn_3_125F40, A(0), WB_SIZE) { wb_f8D10(GM_PASS); }
GM_HLE_VOID(fn_3_125FE0, A(0), WB_SIZE) { wb_f8DB0(GM_PASS); }
GM_HLE_VOID(fn_3_126190, A(0), WB_SIZE) { wb_f8F60(GM_PASS); }
GM_HLE_VOID(fn_3_1262F0, A(0), WB_SIZE) { wb_f90C0(GM_PASS); }
GM_HLE_VOID(fn_3_1263D0, A(0), WB_SIZE) { wb_f91A0(GM_PASS); }
GM_HLE_VOID(fn_3_1264B0, A(0), WB_SIZE) { wb_f9280(GM_PASS); }
GM_HLE_VOID(fn_3_1264D0, A(0), WB_SIZE) { wb_f92A0(GM_PASS); }
GM_HLE_VOID(fn_3_126530, A(0), WB_SIZE) { wb_f9300(GM_PASS); }
GM_HLE_VOID(fn_3_126570, A(0), WB_SIZE) { wb_vf2EC(GM_PASS); }
GM_HLE_VOID(fn_3_1265B0, A(0), WB_SIZE) { wb_f9380(GM_PASS); }
GM_HLE_VOID(fn_3_1265F0, A(0), WB_SIZE) { wb_vf2F0(GM_PASS); }
GM_HLE_VOID(fn_3_126640, A(0), WB_SIZE) { wb_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_126650, A(0), WB_SIZE) { wb_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_126660, A(0), WB_SIZE) { wb_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_1266C0, A(0), WB_SIZE) { wb_upMove_Begin(GM_PASS); }
GM_HLE_VOID(fn_3_1266F0, A(0), WB_SIZE) { wb_upMove_End(GM_PASS); }
GM_HLE_VOID(fn_3_126700, A(0), WB_SIZE) { wb_upMove_Execute(GM_PASS); }
GM_HLE_VOID(fn_3_1267A0, A(0), WB_SIZE) { wb_downMove_Begin(GM_PASS); }
GM_HLE_VOID(fn_3_1267F0, A(0), WB_SIZE) { wb_downMove_End(GM_PASS); }
GM_HLE_VOID(fn_3_126800, A(0), WB_SIZE) { wb_downMove_Execute(GM_PASS); }
GM_HLE_VOID(fn_3_1268F0, A(0), WB_SIZE) { wb_f96C0(GM_PASS); }
GM_HLE_VOID(fn_3_126910, A(0), WB_SIZE) { wb_f96E0(GM_PASS); }
GM_HLE_VOID(fn_3_126920, A(0), WB_SIZE) { wb_f96F0(GM_PASS); }
GM_HLE_INT (fn_3_1269D0, A(0), WB_SIZE) { wb_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_126A60, WB_SID_BASE, WB_SID_LEN) { wb_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_126EA0, A(0), WB_SIZE) { wb_superID_DownMove(GM_PASS); }
GM_HLE_INT (fn_3_126EB0, A(0), WB_SIZE) { wb_superID_UpMove(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=en18)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included -, no loops, no addresses of the program: the empty ones, the states' small initializes /
   finalizes, the virtuals that return a constant, the small getters and setters; chosen by a script
   over the converted bodies) over a scratch object whose words are small numbers or pointers into
   the scratch (the low 128 KB, where a small number used as a pointer lands, compared and put back
   too); a further argument the body reads is a pointer into the scratch ('P'). Run once from
   EN_WATERSTREAM's execute (4-1: RT_WARP=3,0,0,0, its streams from x 2640). Not here: what needs the models, the background,
   the players, the sounds and the state machines. */
#define E18_SCRATCH         0x80380000u
#define E18_SCRATCH_LEN     0x2000
#define E18_S_PTR           (E18_SCRATCH + 0x1000)
#define E18_S_PTRS          0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define E18_LOWMEM          0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define E18_LOWMEM_LEN      0x20000
#define E18_ROUNDS          300
static const gm_test_t e18_tests[] = {
    GM_TEST(fn_3_1192A0, 0, ""), GM_TEST(fn_3_119410, 0, ""), GM_TEST(fn_3_1194A0, 0, ""), GM_TEST(fn_3_1194B0, 0, ""),
    GM_TEST(fn_3_119590, 0, ""), GM_TEST(fn_3_1195A0, 0, ""), GM_TEST(fn_3_119E60, 0, "P"), GM_TEST(fn_3_119E80, 0, ""),
    GM_TEST(fn_3_119EA0, 0, ""), GM_TEST(fn_3_11A650, 0, ""), GM_TEST(fn_3_11A660, GMV_RET, ""), GM_TEST(fn_3_11B130, 0, ""),
    GM_TEST(fn_3_11B2F0, 0, ""), GM_TEST(fn_3_11B4C0, 0, ""), GM_TEST(fn_3_11B690, 0, ""), GM_TEST(fn_3_11B7F0, 0, ""),
    GM_TEST(fn_3_11BB20, 0, ""), GM_TEST(fn_3_11BC90, 0, ""), GM_TEST(fn_3_11BCB0, 0, ""), GM_TEST(fn_3_11BCC0, GMV_RET, ""),
    GM_TEST(fn_3_11BCD0, GMV_RET, ""), GM_TEST(fn_3_11BCE0, GMV_RET, ""), GM_TEST(fn_3_11C680, GMV_RET, ""), GM_TEST(fn_3_11C690, GMV_RET, ""),
    GM_TEST(fn_3_11C6A0, 0, ""), GM_TEST(fn_3_11C6B0, GMV_RET, ""), GM_TEST(fn_3_11CF20, 0, ""), GM_TEST(fn_3_11CF30, GMV_RET, ""),
    GM_TEST(fn_3_11DEE0, 0, ""), GM_TEST(fn_3_11E220, 0, ""), GM_TEST(fn_3_11E440, 0, ""), GM_TEST(fn_3_11E950, 0, ""),
    GM_TEST(fn_3_11EE80, 0, ""), GM_TEST(fn_3_11EF40, 0, ""), GM_TEST(fn_3_11EF50, GMV_RET, ""), GM_TEST(fn_3_11EFE0, GMV_RET, ""),
    GM_TEST(fn_3_11EFF0, GMV_RET, ""), GM_TEST(fn_3_11F000, GMV_RET, ""), GM_TEST(fn_3_11F190, 0, "P"), GM_TEST(fn_3_120080, 0, ""),
    GM_TEST(fn_3_120400, 0, ""), GM_TEST(fn_3_120410, 0, ""), GM_TEST(fn_3_120420, 0, ""), GM_TEST(fn_3_120450, 0, ""),
    GM_TEST(fn_3_1211E8, 0, ""), GM_TEST(fn_3_121208, 0, ""), GM_TEST(fn_3_121210, 0, ""), GM_TEST(fn_3_121220, 0, ""),
    GM_TEST(fn_3_1218D0, GMV_RET, ""), GM_TEST(fn_3_121904, 0, ""), GM_TEST(fn_3_1219C4, 0, ""), GM_TEST(fn_3_121CE0, 0, ""),
    GM_TEST(fn_3_121CF0, 0, ""), GM_TEST(fn_3_1223F0, 0, ""), GM_TEST(fn_3_122580, 0, ""), GM_TEST(fn_3_122650, 0, ""),
    GM_TEST(fn_3_1226E0, GMV_RET, ""), GM_TEST(fn_3_122F40, 0, ""), GM_TEST(fn_3_123840, 0, ""), GM_TEST(fn_3_123860, 0, ""),
    GM_TEST(fn_3_1239A0, 0, ""), GM_TEST(fn_3_1239B0, 0, ""), GM_TEST(fn_3_123AC0, 0, ""), GM_TEST(fn_3_123AE0, 0, ""),
    GM_TEST(fn_3_123C20, 0, ""), GM_TEST(fn_3_123C30, 0, ""), GM_TEST(fn_3_123D80, 0, ""), GM_TEST(fn_3_123F50, 0, ""),
    GM_TEST(fn_3_124080, 0, ""), GM_TEST(fn_3_1240C0, GMV_RET, ""), GM_TEST(fn_3_1240D0, GMV_RET, ""), GM_TEST(fn_3_1240E0, GMV_RET, ""),
    GM_TEST(fn_3_124C70, GMV_RET, ""), GM_TEST(fn_3_124C80, 0, ""), GM_TEST(fn_3_124C90, GMV_RET, ""), GM_TEST(fn_3_125038, 0, ""),
    GM_TEST(fn_3_125430, 0, ""), GM_TEST(fn_3_125CE4, 0, ""), GM_TEST(fn_3_125CF0, 0, ""), GM_TEST(fn_3_1264D0, 0, ""),
    GM_TEST(fn_3_126640, 0, ""), GM_TEST(fn_3_126650, 0, ""), GM_TEST(fn_3_1266F0, 0, ""), GM_TEST(fn_3_1267F0, 0, ""),
    GM_TEST(fn_3_1268F0, 0, ""), GM_TEST(fn_3_126910, 0, ""),
};
static void e18_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < E18_SCRATCH_LEN; a += 4)
        gm_set_u32(E18_SCRATCH + a, gm_rand() % 2 ? E18_SCRATCH + (gm_rand() % E18_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t e18_arg(char k) {
    if (k == 'P') return E18_S_PTR;
    return 0xDEADBEEFu;
}
static void e18_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("en18")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { E18_SCRATCH, E18_SCRATCH_LEN, E18_LOWMEM, E18_LOWMEM_LEN };
    const gm_selftest_t t = { "en18", e18_tests, (int)(sizeof e18_tests / sizeof *e18_tests), E18_ROUNDS, r, 2, e18_randomize, e18_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}

/* ================================================================== directed test (RT_TEST_EN18)
   RT_TEST_EN18="<frame>:<profile>:<param, hex>:<dx>:<dy>[:<arc>][;...]" (inert without the variable):
   actors of this row created beside player 1 once the game has shown <frame> frames, from
   EN_WATERSTREAM's execute (so in 4-1: RT_WARP=3,0,0,0, its streams at x 2640 .. 5344) - at
   player 1's position plus (dx, dy), layer 0, through dStageActor_c::create as a course's own
   actors are. <arc>: an Object archive the actor needs and the course does not load, queued first
   (dResMng_c's QueueArcLoad) and waited for. For the actors outside their own courses (and those of
   this row no stock input reaches). Its wrapper is EN_WATERSTREAM's execute: leave fn_3_124C10 out of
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
static void e18_spawn(GM_CTX) {
    static int n = -1;
    static ts_spawn_t t[TS_MAX];
    static uint32_t buf;
    if (n < 0) {
        n = 0;
        const char *e = getenv("RT_TEST_EN18");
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
            rt_log("test", "RT_TEST_EN18: the archive %s queued", s->arc);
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
        rt_log("test", "RT_TEST_EN18: profile %u (param %08X) created at %.1f, %.1f: %08X", s->prof, s->param,
               gm_f32(buf + TS_BUF_POS), gm_f32(buf + TS_BUF_POS + 4), a);
        s->state = TS_DONE;
    }
}
/* (EN_WATERSTREAM's execute runs them first: the self-test once, the spawns every frame; the
   registers are put back for the execute) */
static void en18_test_hook(GM_CTX) {
    const ppc_context keep = *ctx;
    e18_selftest(GM_PASS);
    e18_spawn(GM_PASS);
    *ctx = keep;
}
