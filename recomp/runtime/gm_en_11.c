/* gm_en_11.c - d_enemiesNP's units linked 0x80A48F80-0x80A5B09F: the profiles built there -
 * daEnKiller_c (EN_KILLER / EN_SEARCH_KILLER / EN_MAGNUM_KILLER / EN_SEARCH_MAGNUM_KILLER: the
 * Bullet Bills, one class, four builds), daEnKild_c (EN_MAGNUM_KILLER_HOUDAI /
 * EN_KILLER_HOUDAI / EN_KILLER_HOUDAI_SLIDE: the Bill Blasters, one class, three builds),
 * daEnKingKiller_c (EN_KING_KILLER), daEnKoopadoor_c (EN_KOOPADOOR), daEnKopone_c (EN_KOPONE),
 * daEnKuribo_c (EN_KURIBO: the Goomba), daEnLandBarrel_c (EN_LANDBARREL), daEnLargeBarnar_c
 * (EN_LARGE_BARNAR) and daEnLargeKuribo_c (EN_LARGE_KURIBO): the game's own code
 * (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6; HANDOFF_en-11.md). Functions that were in
 * gm_en_enemies.c (the module's transliteration) or recompiled only moved here.
 *
 * Names: the classes' from the StateID names their static inits register or made from their
 * profiles; the virtuals by their vtable slots (fBase_c .. dEn_c from NSMBW-Decomp's headers -
 * reference only; past those, vfXXX; further vtables in a unit, a helper class's, c<n>_vfXX); the
 * states from the sFStateID_c PTMFs; the superID getters of the virtual states
 * (sFStateVirtualID_c) by what they return; the helpers by gm_en_enemies.c's names where it had
 * them, else by address (<unit>_fXXXX) with their calls in the comment. Assigned by a script over
 * the module's data (HANDOFF_en-11.md); not here: the StateID template copies (gm_state_ids.c).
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

#define KL_SIZE             2592        /* daEnKiller_c */
#define KH_SIZE             3656        /* daEnKild_c */
#define KK_SIZE             6168        /* daEnKingKiller_c */
#define KD_SIZE             1592        /* daEnKoopadoor_c */
#define KPN_SIZE            2472        /* daEnKopone_c */
#define KB_SIZE             2168        /* daEnKuribo_c */
#define LBR_SIZE            1400        /* daEnLandBarrel_c */
#define LBN_SIZE            3048        /* daEnLargeBarnar_c */
#define LKB_SIZE            1904        /* daEnLargeKuribo_c */
#define PL_RANGE            0x1500      /* (a player's bytes a callback may change, as a verify range) */
#define KL_SID_BASE         0x80B17B60u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define KL_SID_LEN          0x280       /* (their extent, from the addresses the body uses) */
#define KH_SID_BASE         0x80B17DE0u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define KH_SID_LEN          0xD0        /* (their extent, from the addresses the body uses) */
#define KK_SID_BASE         0x80B17EA0u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define KK_SID_LEN          0x90        /* (their extent, from the addresses the body uses) */
#define KPN_SID_BASE        0x80B17F20u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define KPN_SID_LEN         0x190       /* (their extent, from the addresses the body uses) */
#define KB_SID_BASE         0x80B180A0u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define KB_SID_LEN          0x1D0       /* (their extent, from the addresses the body uses) */
#define LBR_SID_BASE        0x80B182A0u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define LBR_SID_LEN         0x110       /* (their extent, from the addresses the body uses) */
#define LBN_SID_BASE        0x80B183A0u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define LBN_SID_LEN         0x80        /* (their extent, from the addresses the body uses) */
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
#define D_8006CF40          0x8006CF40u /* __ct__5dBc_cFv (by use) */
#define D_8006CFA0          0x8006CFA0u /* __dt__5dBc_cFv (by use) */
#define D_80169CD0          0x80169CD0u /* __ct__Q23m3d5mdl_cFv (by use) */
#define D_80169D20          0x80169D20u /* __dt__Q23m3d5mdl_cFv (by use) */
#define D_80303658          0x80303658u /* (by use) */
#define D_80304938          0x80304938u /* (by use) */
#define D_80304E10          0x80304E10u /* (by use) */
#define D_80329518          0x80329518u /* __vt__Q23m3d8anmClr_c (by use) */
#define D_80329548          0x80329548u /* __vt__Q23m3d11anmTexPat_c (by use) */
#define D_80329578          0x80329578u /* __vt__Q23m3d11anmTexSrt_c (by use) */
#define D_803295D8          0x803295D8u /* __vt__Q23m3d6banm_c (by use) */
#define D_8032989C          0x8032989Cu /* __vt__Q23mEf16levelOneEffect_c (by use) */
#define D_80329958          0x80329958u /* __vt__Q23mEf13levelEffect_c (by use) */
#define D_80353090          0x80353090u /* (by use) */
#define D_803534EC          0x803534ECu /* (by use) */
#define D_8035352C          0x8035352Cu /* (by use) */
#define D_8035356C          0x8035356Cu /* (by use) */
#define D_803535EC          0x803535ECu /* (by use) */
#define D_80357BB4          0x80357BB4u /* StateID_DieFumi__5dEn_c (by use) */
#define D_80357BF4          0x80357BF4u /* StateID_DieFall__5dEn_c (by use) */
#define D_80357C34          0x80357C34u /* StateID_DieBigFall__5dEn_c (by use) */
#define D_80357D34          0x80357D34u /* StateID_DieGoal__5dEn_c (by use) */
#define D_80357D74          0x80357D74u /* StateID_DieOther__5dEn_c (by use) */
#define D_80358104          0x80358104u /* (by use) */
#define D_80377C48          0x80377C48u /* gameHeaps__5mHeap (by use) */
#define D_80429CA0          0x80429CA0u /* mNum__9daPyMng_c (by use) */
#define D_80429CFA          0x80429CFAu /* TimeStopFlag (by use) */
#define D_80429D28          0x80429D28u /* (by use) */
#define D_80429D40          0x80429D40u /* m_instance__11dActorMng_c (by use) */
#define D_80429D48          0x80429D48u /* instance__16dStageActorMgr_c (by use) */
#define D_80429D5C          0x80429D5Cu /* g_pSndObjEmy__6dAudio (by use) */
#define D_80429D60          0x80429D60u /* g_pSndObjMap__6dAudio (by use) */
#define D_80429DD0          0x80429DD0u /* m_bg_p__5dBg_c (by use) */
#define D_80429E00          0x80429E00u /* ms_Instance_p__14dBgParameter_c (by use) */
#define D_80429EE8          0x80429EE8u /* m_instance__14dEffActorMng_c (by use) */
#define D_80429F10          0x80429F10u /* m_instance__11dEnemyMng_c (by use) */
#define D_80429FB0          0x80429FB0u /* (by use) */
#define D_8042A038          0x8042A038u /* DVDClass (by use) */
#define D_8042A050          0x8042A050u /* m_instance__11dScoreMng_c (by use) */
#define D_8042A310          0x8042A310u /* EnemyBounceValue (by use) */
#define D_8042B4D0          0x8042B4D0u /* (by use) */
#define D_8042BB08          0x8042BB08u /* (by use) */
#define D_8042BB0C          0x8042BB0Cu /* (by use) */
#define D_8042BB20          0x8042BB20u /* (by use) */
#define D_8042C1A4          0x8042C1A4u /* (by use) */
#define D_8042C1B0          0x8042C1B0u /* (by use) */
#define D_8042C1B8          0x8042C1B8u /* (by use) */
#define D_8042C1BC          0x8042C1BCu /* (by use) */
#define D_8042C1C0          0x8042C1C0u /* (by use) */
#define D_8042C1C4          0x8042C1C4u /* (by use) */
#define D_8042C2D0          0x8042C2D0u /* (by use) */
#define D_8042C2D4          0x8042C2D4u /* (by use) */
#define D_8042C2D8          0x8042C2D8u /* (by use) */
#define D_8042C2DC          0x8042C2DCu /* (by use) */
#define D_8042CC88          0x8042CC88u /* smc_SCORE_X__11dScoreMng_c (by use) */
#define D_8042CC8C          0x8042CC8Cu /* smc_SCORE_Y__11dScoreMng_c (by use) */
#define D_809A2EE0          0x809A2EE0u /* (by use) */
#define D_809AE280          0x809AE280u /* __dt__8dIceInfoFv (by use) */
#define D_809D2930          0x809D2930u /* (by use) */
#define D_80A4DAF0          0x80A4DAF0u /* (by use) */
#define D_80A4DB50          0x80A4DB50u /* (by use) */
#define D_80A4EBB0          0x80A4EBB0u /* (by use) */
#define D_80A4EBC0          0x80A4EBC0u /* (by use) */
#define D_80A50F20          0x80A50F20u /* (by use) */
#define D_80A52870          0x80A52870u /* (by use) */
#define D_80A55DE0          0x80A55DE0u /* (by use) */
#define D_80A57CA0          0x80A57CA0u /* (by use) */
#define D_80A59730          0x80A59730u /* (by use) */
#define D_80A5A2B0          0x80A5A2B0u /* (by use) */
#define KB_BSS_80A0         0x80B180A0u /* (bss, by use) */
#define KB_BSS_80B0         0x80B180B0u /* (bss, by use) */
#define KB_BSS_80BC         0x80B180BCu /* (bss, by use) */
#define KB_BSS_80C0         0x80B180C0u /* (bss, by use) */
#define KB_BSS_80C4         0x80B180C4u /* (bss, by use) */
#define KB_BSS_80C8         0x80B180C8u /* (bss, by use) */
#define KB_BSS_80CC         0x80B180CCu /* (bss, by use) */
#define KB_BSS_80D0         0x80B180D0u /* (bss, by use) */
#define KB_BSS_80D4         0x80B180D4u /* (bss, by use) */
#define KB_BSS_80D8         0x80B180D8u /* (bss, by use) */
#define KB_BSS_80DC         0x80B180DCu /* (bss, by use) */
#define KB_BSS_80E0         0x80B180E0u /* (bss, by use) */
#define KB_BSS_80F0         0x80B180F0u /* (bss, by use) */
#define KB_BSS_80FC         0x80B180FCu /* (bss, by use) */
#define KB_BSS_8100         0x80B18100u /* (bss, by use) */
#define KB_BSS_8104         0x80B18104u /* (bss, by use) */
#define KB_BSS_8108         0x80B18108u /* (bss, by use) */
#define KB_BSS_810C         0x80B1810Cu /* (bss, by use) */
#define KB_BSS_8110         0x80B18110u /* (bss, by use) */
#define KB_BSS_8114         0x80B18114u /* (bss, by use) */
#define KB_BSS_8118         0x80B18118u /* (bss, by use) */
#define KB_BSS_811C         0x80B1811Cu /* (bss, by use) */
#define KB_BSS_8120         0x80B18120u /* (bss, by use) */
#define KB_BSS_8130         0x80B18130u /* (bss, by use) */
#define KB_BSS_813C         0x80B1813Cu /* (bss, by use) */
#define KB_BSS_8140         0x80B18140u /* (bss, by use) */
#define KB_BSS_8144         0x80B18144u /* (bss, by use) */
#define KB_BSS_8148         0x80B18148u /* (bss, by use) */
#define KB_BSS_814C         0x80B1814Cu /* (bss, by use) */
#define KB_BSS_8150         0x80B18150u /* (bss, by use) */
#define KB_BSS_8154         0x80B18154u /* (bss, by use) */
#define KB_BSS_8158         0x80B18158u /* (bss, by use) */
#define KB_BSS_815C         0x80B1815Cu /* (bss, by use) */
#define KB_BSS_8160         0x80B18160u /* (bss, by use) */
#define KB_BSS_8170         0x80B18170u /* (bss, by use) */
#define KB_BSS_817C         0x80B1817Cu /* (bss, by use) */
#define KB_BSS_8180         0x80B18180u /* (bss, by use) */
#define KB_BSS_8184         0x80B18184u /* (bss, by use) */
#define KB_BSS_8188         0x80B18188u /* (bss, by use) */
#define KB_BSS_818C         0x80B1818Cu /* (bss, by use) */
#define KB_BSS_8190         0x80B18190u /* (bss, by use) */
#define KB_BSS_8194         0x80B18194u /* (bss, by use) */
#define KB_BSS_8198         0x80B18198u /* (bss, by use) */
#define KB_BSS_819C         0x80B1819Cu /* (bss, by use) */
#define KB_BSS_81A0         0x80B181A0u /* (bss, by use) */
#define KB_BSS_81B0         0x80B181B0u /* (bss, by use) */
#define KB_BSS_81BC         0x80B181BCu /* (bss, by use) */
#define KB_BSS_81C0         0x80B181C0u /* (bss, by use) */
#define KB_BSS_81C4         0x80B181C4u /* (bss, by use) */
#define KB_BSS_81C8         0x80B181C8u /* (bss, by use) */
#define KB_BSS_81CC         0x80B181CCu /* (bss, by use) */
#define KB_BSS_81D0         0x80B181D0u /* (bss, by use) */
#define KB_BSS_81D4         0x80B181D4u /* (bss, by use) */
#define KB_BSS_81D8         0x80B181D8u /* (bss, by use) */
#define KB_BSS_81DC         0x80B181DCu /* (bss, by use) */
#define KB_BSS_81E0         0x80B181E0u /* (bss, by use) */
#define KB_BSS_81F0         0x80B181F0u /* (bss, by use) */
#define KB_BSS_81FC         0x80B181FCu /* (bss, by use) */
#define KB_BSS_8200         0x80B18200u /* (bss, by use) */
#define KB_BSS_8204         0x80B18204u /* (bss, by use) */
#define KB_BSS_8208         0x80B18208u /* (bss, by use) */
#define KB_BSS_820C         0x80B1820Cu /* (bss, by use) */
#define KB_BSS_8210         0x80B18210u /* (bss, by use) */
#define KB_BSS_8214         0x80B18214u /* (bss, by use) */
#define KB_BSS_8218         0x80B18218u /* (bss, by use) */
#define KB_BSS_821C         0x80B1821Cu /* (bss, by use) */
#define KB_BSS_8220         0x80B18220u /* (bss, by use) */
#define KB_BSS_8230         0x80B18230u /* (bss, by use) */
#define KB_BSS_823C         0x80B1823Cu /* (bss, by use) */
#define KB_BSS_8240         0x80B18240u /* (bss, by use) */
#define KB_BSS_8244         0x80B18244u /* (bss, by use) */
#define KB_BSS_8248         0x80B18248u /* (bss, by use) */
#define KB_BSS_824C         0x80B1824Cu /* (bss, by use) */
#define KB_BSS_8250         0x80B18250u /* (bss, by use) */
#define KB_BSS_8254         0x80B18254u /* (bss, by use) */
#define KB_BSS_8258         0x80B18258u /* (bss, by use) */
#define KB_BSS_825C         0x80B1825Cu /* (bss, by use) */
#define KB_BSS_8260         0x80B18260u /* (bss, by use) */
#define KB_BSS_8268         0x80B18268u /* (bss, by use) */
#define KB_BSS_826C         0x80B1826Cu /* (bss, by use) */
#define KB_BSS_8270         0x80B18270u /* (bss, by use) */
#define KB_BSS_8274         0x80B18274u /* (bss, by use) */
#define KB_BSS_8278         0x80B18278u /* (bss, by use) */
#define KB_BSS_8280         0x80B18280u /* (bss, by use) */
#define KB_BSS_8284         0x80B18284u /* (bss, by use) */
#define KB_BSS_8288         0x80B18288u /* (bss, by use) */
#define KB_BSS_828C         0x80B1828Cu /* (bss, by use) */
#define KB_BSS_8290         0x80B18290u /* (bss, by use) */
#define KB_BSS_8294         0x80B18294u /* (bss, by use) */
#define KB_BSS_8298         0x80B18298u /* (bss, by use) */
#define KB_BSS_829C         0x80B1829Cu /* (bss, by use) */
#define KB_DATA_5DC0        0x80AD5DC0u /* (data, by use) */
#define KB_DATA_7E1C        0x80AF7E1Cu /* "walk" (data, by use) */
#define KB_DATA_8320        0x80AF8320u /* (data, by use) */
#define KB_PROFILE          0x80AF7E10u /* the profile EN_KURIBO (id 51, its build first) and the unit's data after it */
#define KB_PTMF             0x80AF8130u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define KB_RO_2878          0x80AD2878u /* 0.5f (rodata, by use) */
#define KB_RO_2880          0x80AD2880u /* u32 1 (rodata, by use) */
#define KB_RO_2890          0x80AD2890u /* u32 0 (rodata, by use) */
#define KB_RO_28A0          0x80AD28A0u /* u32 1 (rodata, by use) */
#define KB_RO_28B0          0x80AD28B0u /* 0.5f (rodata, by use) */
#define KB_RO_28B8          0x80AD28B8u /* 1f (rodata, by use) */
#define KB_RO_28BC          0x80AD28BCu /* u32 0 (rodata, by use) */
#define KB_RO_28C0          0x80AD28C0u /* 8f (rodata, by use) */
#define KB_RO_28C4          0x80AD28C4u /* 16f (rodata, by use) */
#define KB_RO_28C8          0x80AD28C8u /* (double) 2^52: the int-to-float constant (rodata, by use) */
#define KB_RO_28D0          0x80AD28D0u /* (double) 2^52 + 2^31: the int-to-float constant (rodata, by use) */
#define KB_RO_28D8          0x80AD28D8u /* 2f (rodata, by use) */
#define KB_RO_28DC          0x80AD28DCu /* 1.2f (rodata, by use) */
#define KB_RO_28E0          0x80AD28E0u /* 0.5f (rodata, by use) */
#define KB_RO_28E4          0x80AD28E4u /* 3f (rodata, by use) */
#define KB_RO_28E8          0x80AD28E8u /* -0.5f (rodata, by use) */
#define KB_RO_28EC          0x80AD28ECu /* 4f (rodata, by use) */
#define KB_RO_28F0          0x80AD28F0u /* 5f (rodata, by use) */
#define KB_RO_28F4          0x80AD28F4u /* -1f (rodata, by use) */
#define KB_RO_28F8          0x80AD28F8u /* -0.75f (rodata, by use) */
#define KB_RO_28FC          0x80AD28FCu /* 10f (rodata, by use) */
#define KB_RO_2900          0x80AD2900u /* 1500f (rodata, by use) */
#define KB_RO_2908          0x80AD2908u /* u32 0 (rodata, by use) */
#define KB_RO_2918          0x80AD2918u /* 0.5f (rodata, by use) */
#define KB_RO_2928          0x80AD2928u /* u32 0 (rodata, by use) */
#define KB_RO_2938          0x80AD2938u /* 16f (rodata, by use) */
#define KB_STR_AUTO_WALK    0x80AF82B8u /* "daEnKuribo_c::StateID_Auto_Walk" */
#define KB_STR_BLOCKAPPEAR  0x80AF8274u /* "daEnKuribo_c::StateID_BlockAppear" */
#define KB_STR_BORN_SPLIT1  0x80AF822Cu /* "daEnKuribo_c::StateID_Born_Split1" */
#define KB_STR_BORN_SPLIT2  0x80AF8250u /* "daEnKuribo_c::StateID_Born_Split2" */
#define KB_STR_DOKAN_DOWN   0x80AF82D8u /* "daEnKuribo_c::StateID_Dokan_Down" */
#define KB_STR_DOWN         0x80AF8298u /* "daEnKuribo_c::StateID_Down" */
#define KB_STR_EATOUT_READY 0x80AF82FCu /* "daEnKuribo_c::StateID_EatOut_Ready" */
#define KB_VTABLE           0x80AF7E28u /* daEnKuribo_c's vtable */
#define KD_DATA_5DC0        0x80AD5DC0u /* (data, by use) */
#define KD_DATA_7574        0x80AF7574u /* "g3d/boss_koopa_door.brres" (data, by use) */
#define KD_DATA_7590        0x80AF7590u /* "boss_koopa_door" (data, by use) */
#define KD_DATA_75A0        0x80AF75A0u /* "BKD" (data, by use) */
#define KD_PROFILE          0x80AF7568u /* the profile EN_KOOPADOOR (id 233, its build first) and the unit's data after it */
#define KD_RO_2700          0x80AD2700u /* u32 0 (rodata, by use) */
#define KD_RO_2724          0x80AD2724u /* u32 0 (rodata, by use) */
#define KD_RO_2728          0x80AD2728u /* 128f (rodata, by use) */
#define KD_RO_272C          0x80AD272Cu /* 1f (rodata, by use) */
#define KD_VTABLE           0x80AF75A4u /* daEnKoopadoor_c's vtable */
#define KH_BSS_7DE0         0x80B17DE0u /* (bss, by use) */
#define KH_BSS_7DF0         0x80B17DF0u /* (bss, by use) */
#define KH_BSS_7DFC         0x80B17DFCu /* (bss, by use) */
#define KH_BSS_7E00         0x80B17E00u /* (bss, by use) */
#define KH_BSS_7E04         0x80B17E04u /* (bss, by use) */
#define KH_BSS_7E08         0x80B17E08u /* (bss, by use) */
#define KH_BSS_7E0C         0x80B17E0Cu /* (bss, by use) */
#define KH_BSS_7E10         0x80B17E10u /* (bss, by use) */
#define KH_BSS_7E14         0x80B17E14u /* (bss, by use) */
#define KH_BSS_7E18         0x80B17E18u /* (bss, by use) */
#define KH_BSS_7E1C         0x80B17E1Cu /* (bss, by use) */
#define KH_BSS_7E20         0x80B17E20u /* (bss, by use) */
#define KH_BSS_7E30         0x80B17E30u /* (bss, by use) */
#define KH_BSS_7E3C         0x80B17E3Cu /* (bss, by use) */
#define KH_BSS_7E40         0x80B17E40u /* (bss, by use) */
#define KH_BSS_7E44         0x80B17E44u /* (bss, by use) */
#define KH_BSS_7E48         0x80B17E48u /* (bss, by use) */
#define KH_BSS_7E4C         0x80B17E4Cu /* (bss, by use) */
#define KH_BSS_7E50         0x80B17E50u /* (bss, by use) */
#define KH_BSS_7E54         0x80B17E54u /* (bss, by use) */
#define KH_BSS_7E58         0x80B17E58u /* (bss, by use) */
#define KH_BSS_7E5C         0x80B17E5Cu /* (bss, by use) */
#define KH_BSS_7E60         0x80B17E60u /* (bss, by use) */
#define KH_BSS_7E70         0x80B17E70u /* (bss, by use) */
#define KH_BSS_7E7C         0x80B17E7Cu /* (bss, by use) */
#define KH_BSS_7E80         0x80B17E80u /* (bss, by use) */
#define KH_BSS_7E84         0x80B17E84u /* (bss, by use) */
#define KH_BSS_7E88         0x80B17E88u /* (bss, by use) */
#define KH_BSS_7E8C         0x80B17E8Cu /* (bss, by use) */
#define KH_BSS_7E90         0x80B17E90u /* (bss, by use) */
#define KH_BSS_7E94         0x80B17E94u /* (bss, by use) */
#define KH_BSS_7E98         0x80B17E98u /* (bss, by use) */
#define KH_BSS_7E9C         0x80B17E9Cu /* (bss, by use) */
#define KH_DATA_5DC0        0x80AD5DC0u /* (data, by use) */
#define KH_DATA_6D38        0x80AF6D38u /* "g3d/killer_houdai.brres" (data, by use) */
#define KH_DATA_6D50        0x80AF6D50u /* "killer_houdai" (data, by use) */
#define KH_DATA_6D60        0x80AF6D60u /* "killer_houdai_a" (data, by use) */
#define KH_DATA_6D70        0x80AF6D70u /* "shot" (data, by use) */
#define KH_DATA_6D78        0x80AF6D78u /* "killer_houdai_b" (data, by use) */
#define KH_DATA_6D88        0x80AF6D88u /* "killer_houdai_c" (data, by use) */
#define KH_DATA_6D98        0x80AF6D98u /* "g3d/killer_mag_houdai.brres" (data, by use) */
#define KH_DATA_6DB4        0x80AF6DB4u /* "killer_mag_houdai" (data, by use) */
#define KH_DATA_6DC8        0x80AF6DC8u /* "Wm_en_mgkillershot_r" (data, by use) */
#define KH_DATA_6DE0        0x80AF6DE0u /* "Wm_en_mgkillershot_l" (data, by use) */
#define KH_DATA_7150        0x80AF7150u /* (data, by use) */
#define KH_PROFILE          0x80AF6D10u /* the profile EN_MAGNUM_KILLER_HOUDAI (id 471, its build first) and the unit's data after it */
#define KH_PTMF             0x80AF7090u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define KH_RO_2560          0x80AD2560u /* 0xFFFFFFFF (rodata, by use) */
#define KH_RO_2574          0x80AD2574u /* u32 0 (rodata, by use) */
#define KH_RO_2578          0x80AD2578u /* 400f (rodata, by use) */
#define KH_RO_257C          0x80AD257Cu /* 32f (rodata, by use) */
#define KH_RO_2580          0x80AD2580u /* 1500f (rodata, by use) */
#define KH_RO_2584          0x80AD2584u /* 16f (rodata, by use) */
#define KH_RO_2588          0x80AD2588u /* 2f (rodata, by use) */
#define KH_RO_258C          0x80AD258Cu /* 0.5f (rodata, by use) */
#define KH_RO_2590          0x80AD2590u /* 8f (rodata, by use) */
#define KH_RO_2594          0x80AD2594u /* u32 0 (rodata, by use) */
#define KH_RO_2598          0x80AD2598u /* 0.0625f (rodata, by use) */
#define KH_RO_259C          0x80AD259Cu /* 1f (rodata, by use) */
#define KH_RO_25A0          0x80AD25A0u /* 1.25f (rodata, by use) */
#define KH_RO_25A4          0x80AD25A4u /* 1.5f (rodata, by use) */
#define KH_RO_25A8          0x80AD25A8u /* -32f (rodata, by use) */
#define KH_RO_25AC          0x80AD25ACu /* 78f (rodata, by use) */
#define KH_RO_25B0          0x80AD25B0u /* -8f (rodata, by use) */
#define KH_RO_25B4          0x80AD25B4u /* 33f (rodata, by use) */
#define KH_RO_25B8          0x80AD25B8u /* 64f (rodata, by use) */
#define KH_RO_25C0          0x80AD25C0u /* (double) 2^52: the int-to-float constant (rodata, by use) */
#define KH_RO_25C8          0x80AD25C8u /* 48f (rodata, by use) */
#define KH_RO_25D4          0x80AD25D4u /* 24f (rodata, by use) */
#define KH_RO_25D8          0x80AD25D8u /* 4f (rodata, by use) */
#define KH_RO_25DC          0x80AD25DCu /* 3000f (rodata, by use) */
#define KH_RO_25E0          0x80AD25E0u /* (double) 2^52 + 2^31: the int-to-float constant (rodata, by use) */
#define KH_RO_25E8          0x80AD25E8u /* -7f (rodata, by use) */
#define KH_RO_2608          0x80AD2608u /* 4f (rodata, by use) */
#define KH_RO_2618          0x80AD2618u /* 0.0625f (rodata, by use) */
#define KH_RO_2620          0x80AD2620u /* 0.21875f (rodata, by use) */
#define KH_RO_2624          0x80AD2624u /* -4f (rodata, by use) */
#define KH_STR_FALL         0x80AF7134u /* "daEnKild_c::StateID_Fall" */
#define KH_STR_SLIDE        0x80AF7118u /* "daEnKild_c::StateID_Slide" */
#define KH_STR_WAIT         0x80AF70FCu /* "daEnKild_c::StateID_Wait" */
#define KH_VTABLE           0x80AF6DF8u /* daEnKild_c's vtable */
#define KK_BSS_7EA0         0x80B17EA0u /* (bss, by use) */
#define KK_BSS_7EB0         0x80B17EB0u /* (bss, by use) */
#define KK_BSS_7EBC         0x80B17EBCu /* (bss, by use) */
#define KK_BSS_7EC0         0x80B17EC0u /* (bss, by use) */
#define KK_BSS_7EC4         0x80B17EC4u /* (bss, by use) */
#define KK_BSS_7EC8         0x80B17EC8u /* (bss, by use) */
#define KK_BSS_7ECC         0x80B17ECCu /* (bss, by use) */
#define KK_BSS_7ED0         0x80B17ED0u /* (bss, by use) */
#define KK_BSS_7ED4         0x80B17ED4u /* (bss, by use) */
#define KK_BSS_7ED8         0x80B17ED8u /* (bss, by use) */
#define KK_BSS_7EDC         0x80B17EDCu /* (bss, by use) */
#define KK_BSS_7EE0         0x80B17EE0u /* (bss, by use) */
#define KK_BSS_7EF0         0x80B17EF0u /* (bss, by use) */
#define KK_BSS_7EFC         0x80B17EFCu /* (bss, by use) */
#define KK_BSS_7F00         0x80B17F00u /* (bss, by use) */
#define KK_BSS_7F04         0x80B17F04u /* (bss, by use) */
#define KK_BSS_7F08         0x80B17F08u /* (bss, by use) */
#define KK_BSS_7F0C         0x80B17F0Cu /* (bss, by use) */
#define KK_BSS_7F10         0x80B17F10u /* (bss, by use) */
#define KK_BSS_7F14         0x80B17F14u /* (bss, by use) */
#define KK_BSS_7F18         0x80B17F18u /* (bss, by use) */
#define KK_BSS_7F1C         0x80B17F1Cu /* (bss, by use) */
#define KK_DATA_7194        0x80AF7194u /* "eye_left" (data, by use) */
#define KK_DATA_71A0        0x80AF71A0u /* "eye_right" (data, by use) */
#define KK_DATA_71AC        0x80AF71ACu /* "g3d/killer_king.brres" (data, by use) */
#define KK_DATA_71C4        0x80AF71C4u /* "killer_king" (data, by use) */
#define KK_DATA_71D0        0x80AF71D0u /* "Wm_en_killervanish" (data, by use) */
#define KK_DATA_71E4        0x80AF71E4u /* "Wm_en_kingkiller" (data, by use) */
#define KK_DATA_7478        0x80AF7478u /* (data, by use) */
#define KK_DATA_7530        0x80AF7530u /* (data, by use) */
#define KK_PROFILE          0x80AF7188u /* the profile EN_KING_KILLER (id 378, its build first) and the unit's data after it */
#define KK_PTMF             0x80AF74A8u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define KK_RO_2638          0x80AD2638u /* 0xFFFFFFFF (rodata, by use) */
#define KK_RO_2644          0x80AD2644u /* u32 0 (rodata, by use) */
#define KK_RO_2668          0x80AD2668u /* 0x01000203 (rodata, by use) */
#define KK_RO_266C          0x80AD266Cu /* 0.5f (rodata, by use) */
#define KK_RO_2670          0x80AD2670u /* 1f (rodata, by use) */
#define KK_RO_2674          0x80AD2674u /* u32 0 (rodata, by use) */
#define KK_RO_2678          0x80AD2678u /* 112f (rodata, by use) */
#define KK_RO_267C          0x80AD267Cu /* 64f (rodata, by use) */
#define KK_RO_2680          0x80AD2680u /* 16f (rodata, by use) */
#define KK_RO_2684          0x80AD2684u /* 48f (rodata, by use) */
#define KK_RO_2688          0x80AD2688u /* 32f (rodata, by use) */
#define KK_RO_268C          0x80AD268Cu /* 512f (rodata, by use) */
#define KK_RO_2690          0x80AD2690u /* (double) 2^52: the int-to-float constant (rodata, by use) */
#define KK_RO_2698          0x80AD2698u /* 40f (rodata, by use) */
#define KK_RO_269C          0x80AD269Cu /* -40f (rodata, by use) */
#define KK_RO_26A0          0x80AD26A0u /* 18f (rodata, by use) */
#define KK_RO_26A4          0x80AD26A4u /* -50f (rodata, by use) */
#define KK_RO_26A8          0x80AD26A8u /* -118f (rodata, by use) */
#define KK_RO_26B0          0x80AD26B0u /* (double) 2^52 + 2^31: the int-to-float constant (rodata, by use) */
#define KK_RO_26B8          0x80AD26B8u /* u32 0 (rodata, by use) */
#define KK_RO_26C0          0x80AD26C0u /* 2.01172f (rodata, by use) */
#define KK_RO_26C8          0x80AD26C8u /* 2.01172f (rodata, by use) */
#define KK_RO_26D0          0x80AD26D0u /* 1f (rodata, by use) */
#define KK_RO_26E0          0x80AD26E0u /* u32 0 (rodata, by use) */
#define KK_RO_26F0          0x80AD26F0u /* 128f (rodata, by use) */
#define KK_RO_26F4          0x80AD26F4u /* -1f (rodata, by use) */
#define KK_STR_MOVE         0x80AF7510u /* "daEnKingKiller_c::StateID_Move" */
#define KK_STR_WAIT         0x80AF74F0u /* "daEnKingKiller_c::StateID_Wait" */
#define KK_VTABLE           0x80AF71F8u /* daEnKingKiller_c's vtable */
#define KL_BSS_7B60         0x80B17B60u /* (bss, by use) */
#define KL_BSS_7B70         0x80B17B70u /* (bss, by use) */
#define KL_BSS_7B7C         0x80B17B7Cu /* (bss, by use) */
#define KL_BSS_7B80         0x80B17B80u /* (bss, by use) */
#define KL_BSS_7B84         0x80B17B84u /* (bss, by use) */
#define KL_BSS_7B88         0x80B17B88u /* (bss, by use) */
#define KL_BSS_7B8C         0x80B17B8Cu /* (bss, by use) */
#define KL_BSS_7B90         0x80B17B90u /* (bss, by use) */
#define KL_BSS_7B94         0x80B17B94u /* (bss, by use) */
#define KL_BSS_7B98         0x80B17B98u /* (bss, by use) */
#define KL_BSS_7B9C         0x80B17B9Cu /* (bss, by use) */
#define KL_BSS_7BA0         0x80B17BA0u /* (bss, by use) */
#define KL_BSS_7BB0         0x80B17BB0u /* (bss, by use) */
#define KL_BSS_7BBC         0x80B17BBCu /* (bss, by use) */
#define KL_BSS_7BC0         0x80B17BC0u /* (bss, by use) */
#define KL_BSS_7BC4         0x80B17BC4u /* (bss, by use) */
#define KL_BSS_7BC8         0x80B17BC8u /* (bss, by use) */
#define KL_BSS_7BCC         0x80B17BCCu /* (bss, by use) */
#define KL_BSS_7BD0         0x80B17BD0u /* (bss, by use) */
#define KL_BSS_7BD4         0x80B17BD4u /* (bss, by use) */
#define KL_BSS_7BD8         0x80B17BD8u /* (bss, by use) */
#define KL_BSS_7BDC         0x80B17BDCu /* (bss, by use) */
#define KL_BSS_7BE0         0x80B17BE0u /* (bss, by use) */
#define KL_BSS_7BF0         0x80B17BF0u /* (bss, by use) */
#define KL_BSS_7BFC         0x80B17BFCu /* (bss, by use) */
#define KL_BSS_7C00         0x80B17C00u /* (bss, by use) */
#define KL_BSS_7C04         0x80B17C04u /* (bss, by use) */
#define KL_BSS_7C08         0x80B17C08u /* (bss, by use) */
#define KL_BSS_7C0C         0x80B17C0Cu /* (bss, by use) */
#define KL_BSS_7C10         0x80B17C10u /* (bss, by use) */
#define KL_BSS_7C14         0x80B17C14u /* (bss, by use) */
#define KL_BSS_7C18         0x80B17C18u /* (bss, by use) */
#define KL_BSS_7C1C         0x80B17C1Cu /* (bss, by use) */
#define KL_BSS_7C20         0x80B17C20u /* (bss, by use) */
#define KL_BSS_7C30         0x80B17C30u /* (bss, by use) */
#define KL_BSS_7C3C         0x80B17C3Cu /* (bss, by use) */
#define KL_BSS_7C40         0x80B17C40u /* (bss, by use) */
#define KL_BSS_7C44         0x80B17C44u /* (bss, by use) */
#define KL_BSS_7C48         0x80B17C48u /* (bss, by use) */
#define KL_BSS_7C4C         0x80B17C4Cu /* (bss, by use) */
#define KL_BSS_7C50         0x80B17C50u /* (bss, by use) */
#define KL_BSS_7C54         0x80B17C54u /* (bss, by use) */
#define KL_BSS_7C58         0x80B17C58u /* (bss, by use) */
#define KL_BSS_7C5C         0x80B17C5Cu /* (bss, by use) */
#define KL_BSS_7C60         0x80B17C60u /* (bss, by use) */
#define KL_BSS_7C6C         0x80B17C6Cu /* (bss, by use) */
#define KL_BSS_7C78         0x80B17C78u /* (bss, by use) */
#define KL_BSS_7C7C         0x80B17C7Cu /* (bss, by use) */
#define KL_BSS_7C80         0x80B17C80u /* (bss, by use) */
#define KL_BSS_7C84         0x80B17C84u /* (bss, by use) */
#define KL_BSS_7C88         0x80B17C88u /* (bss, by use) */
#define KL_BSS_7C8C         0x80B17C8Cu /* (bss, by use) */
#define KL_BSS_7C90         0x80B17C90u /* (bss, by use) */
#define KL_BSS_7C94         0x80B17C94u /* (bss, by use) */
#define KL_BSS_7C98         0x80B17C98u /* (bss, by use) */
#define KL_BSS_7C9C         0x80B17C9Cu /* (bss, by use) */
#define KL_BSS_7CA0         0x80B17CA0u /* (bss, by use) */
#define KL_BSS_7CAC         0x80B17CACu /* (bss, by use) */
#define KL_BSS_7CB8         0x80B17CB8u /* (bss, by use) */
#define KL_BSS_7CBC         0x80B17CBCu /* (bss, by use) */
#define KL_BSS_7CC0         0x80B17CC0u /* (bss, by use) */
#define KL_BSS_7CC4         0x80B17CC4u /* (bss, by use) */
#define KL_BSS_7CC8         0x80B17CC8u /* (bss, by use) */
#define KL_BSS_7CCC         0x80B17CCCu /* (bss, by use) */
#define KL_BSS_7CD0         0x80B17CD0u /* (bss, by use) */
#define KL_BSS_7CD4         0x80B17CD4u /* (bss, by use) */
#define KL_BSS_7CD8         0x80B17CD8u /* (bss, by use) */
#define KL_BSS_7CDC         0x80B17CDCu /* (bss, by use) */
#define KL_BSS_7CE0         0x80B17CE0u /* (bss, by use) */
#define KL_BSS_7CEC         0x80B17CECu /* (bss, by use) */
#define KL_BSS_7CF8         0x80B17CF8u /* (bss, by use) */
#define KL_BSS_7CFC         0x80B17CFCu /* (bss, by use) */
#define KL_BSS_7D00         0x80B17D00u /* (bss, by use) */
#define KL_BSS_7D04         0x80B17D04u /* (bss, by use) */
#define KL_BSS_7D08         0x80B17D08u /* (bss, by use) */
#define KL_BSS_7D0C         0x80B17D0Cu /* (bss, by use) */
#define KL_BSS_7D10         0x80B17D10u /* (bss, by use) */
#define KL_BSS_7D14         0x80B17D14u /* (bss, by use) */
#define KL_BSS_7D18         0x80B17D18u /* (bss, by use) */
#define KL_BSS_7D1C         0x80B17D1Cu /* (bss, by use) */
#define KL_BSS_7D20         0x80B17D20u /* (bss, by use) */
#define KL_BSS_7D2C         0x80B17D2Cu /* (bss, by use) */
#define KL_BSS_7D38         0x80B17D38u /* (bss, by use) */
#define KL_BSS_7D3C         0x80B17D3Cu /* (bss, by use) */
#define KL_BSS_7D40         0x80B17D40u /* (bss, by use) */
#define KL_BSS_7D44         0x80B17D44u /* (bss, by use) */
#define KL_BSS_7D48         0x80B17D48u /* (bss, by use) */
#define KL_BSS_7D4C         0x80B17D4Cu /* (bss, by use) */
#define KL_BSS_7D50         0x80B17D50u /* (bss, by use) */
#define KL_BSS_7D54         0x80B17D54u /* (bss, by use) */
#define KL_BSS_7D58         0x80B17D58u /* (bss, by use) */
#define KL_BSS_7D5C         0x80B17D5Cu /* (bss, by use) */
#define KL_BSS_7D60         0x80B17D60u /* (bss, by use) */
#define KL_BSS_7D6C         0x80B17D6Cu /* (bss, by use) */
#define KL_BSS_7D78         0x80B17D78u /* (bss, by use) */
#define KL_BSS_7D7C         0x80B17D7Cu /* (bss, by use) */
#define KL_BSS_7D80         0x80B17D80u /* (bss, by use) */
#define KL_BSS_7D84         0x80B17D84u /* (bss, by use) */
#define KL_BSS_7D88         0x80B17D88u /* (bss, by use) */
#define KL_BSS_7D8C         0x80B17D8Cu /* (bss, by use) */
#define KL_BSS_7D90         0x80B17D90u /* (bss, by use) */
#define KL_BSS_7D94         0x80B17D94u /* (bss, by use) */
#define KL_BSS_7D98         0x80B17D98u /* (bss, by use) */
#define KL_BSS_7D9C         0x80B17D9Cu /* (bss, by use) */
#define KL_BSS_7DA0         0x80B17DA0u /* (bss, by use) */
#define KL_BSS_7DAC         0x80B17DACu /* (bss, by use) */
#define KL_BSS_7DB8         0x80B17DB8u /* (bss, by use) */
#define KL_BSS_7DBC         0x80B17DBCu /* (bss, by use) */
#define KL_BSS_7DC0         0x80B17DC0u /* (bss, by use) */
#define KL_BSS_7DC4         0x80B17DC4u /* (bss, by use) */
#define KL_BSS_7DC8         0x80B17DC8u /* (bss, by use) */
#define KL_BSS_7DCC         0x80B17DCCu /* (bss, by use) */
#define KL_BSS_7DD0         0x80B17DD0u /* (bss, by use) */
#define KL_BSS_7DD4         0x80B17DD4u /* (bss, by use) */
#define KL_BSS_7DD8         0x80B17DD8u /* (bss, by use) */
#define KL_BSS_7DDC         0x80B17DDCu /* (bss, by use) */
#define KL_DATA_5DC0        0x80AD5DC0u /* (data, by use) */
#define KL_DATA_6640        0x80AF6640u /* "Wm_en_killervanish" (data, by use) */
#define KL_DATA_6654        0x80AF6654u /* "Wm_mr_hardhit" (data, by use) */
#define KL_DATA_6678        0x80AF6678u /* (data, by use) */
#define KL_DATA_66B0        0x80AF66B0u /* (data, by use) */
#define KL_DATA_66B8        0x80AF66B8u /* (data, by use) */
#define KL_DATA_66C0        0x80AF66C0u /* "search" (data, by use) */
#define KL_DATA_66C8        0x80AF66C8u /* "Wm_en_magkillersmoke" (data, by use) */
#define KL_DATA_66E0        0x80AF66E0u /* "Wm_en_searchkiller" (data, by use) */
#define KL_DATA_66F4        0x80AF66F4u /* "Wm_en_wfsplash_in_r" (data, by use) */
#define KL_DATA_6708        0x80AF6708u /* "Wm_en_wfsplash_out_r" (data, by use) */
#define KL_DATA_6720        0x80AF6720u /* "Wm_en_wfsplash_in_l" (data, by use) */
#define KL_DATA_6734        0x80AF6734u /* "Wm_en_wfsplash_out_l" (data, by use) */
#define KL_DATA_674C        0x80AF674Cu /* "Wm_ob_cmnspark" (data, by use) */
#define KL_DATA_6A88        0x80AF6A88u /* (data, by use) */
#define KL_DATA_6A8C        0x80AF6A8Cu /* (data, by use) */
#define KL_DATA_6A90        0x80AF6A90u /* (data, by use) */
#define KL_DATA_6A94        0x80AF6A94u /* (data, by use) */
#define KL_DATA_6A98        0x80AF6A98u /* (data, by use) */
#define KL_DATA_6A9C        0x80AF6A9Cu /* (data, by use) */
#define KL_DATA_6AA0        0x80AF6AA0u /* (data, by use) */
#define KL_DATA_6AA4        0x80AF6AA4u /* (data, by use) */
#define KL_DATA_6AA8        0x80AF6AA8u /* (data, by use) */
#define KL_DATA_6AAC        0x80AF6AACu /* (data, by use) */
#define KL_DATA_6AB0        0x80AF6AB0u /* (data, by use) */
#define KL_DATA_6AB4        0x80AF6AB4u /* (data, by use) */
#define KL_DATA_6AB8        0x80AF6AB8u /* (data, by use) */
#define KL_DATA_6ABC        0x80AF6ABCu /* (data, by use) */
#define KL_DATA_6AC0        0x80AF6AC0u /* (data, by use) */
#define KL_DATA_6AC4        0x80AF6AC4u /* (data, by use) */
#define KL_DATA_6AC8        0x80AF6AC8u /* (data, by use) */
#define KL_DATA_6ACC        0x80AF6ACCu /* (data, by use) */
#define KL_DATA_6AD0        0x80AF6AD0u /* (data, by use) */
#define KL_DATA_6AD4        0x80AF6AD4u /* (data, by use) */
#define KL_DATA_6AD8        0x80AF6AD8u /* (data, by use) */
#define KL_DATA_6ADC        0x80AF6ADCu /* (data, by use) */
#define KL_DATA_6AE0        0x80AF6AE0u /* (data, by use) */
#define KL_DATA_6AE4        0x80AF6AE4u /* (data, by use) */
#define KL_DATA_6AE8        0x80AF6AE8u /* (data, by use) */
#define KL_DATA_6AEC        0x80AF6AECu /* (data, by use) */
#define KL_DATA_6AF0        0x80AF6AF0u /* (data, by use) */
#define KL_DATA_6AF4        0x80AF6AF4u /* (data, by use) */
#define KL_DATA_6AF8        0x80AF6AF8u /* (data, by use) */
#define KL_DATA_6AFC        0x80AF6AFCu /* (data, by use) */
#define KL_DATA_6B00        0x80AF6B00u /* (data, by use) */
#define KL_DATA_6B04        0x80AF6B04u /* (data, by use) */
#define KL_DATA_6B08        0x80AF6B08u /* (data, by use) */
#define KL_DATA_6B0C        0x80AF6B0Cu /* (data, by use) */
#define KL_DATA_6B10        0x80AF6B10u /* (data, by use) */
#define KL_DATA_6B14        0x80AF6B14u /* (data, by use) */
#define KL_DATA_6B18        0x80AF6B18u /* (data, by use) */
#define KL_DATA_6B1C        0x80AF6B1Cu /* (data, by use) */
#define KL_DATA_6B20        0x80AF6B20u /* (data, by use) */
#define KL_DATA_6B24        0x80AF6B24u /* (data, by use) */
#define KL_DATA_6B28        0x80AF6B28u /* (data, by use) */
#define KL_DATA_6B2C        0x80AF6B2Cu /* (data, by use) */
#define KL_DATA_6B30        0x80AF6B30u /* (data, by use) */
#define KL_DATA_6B34        0x80AF6B34u /* (data, by use) */
#define KL_DATA_6B38        0x80AF6B38u /* (data, by use) */
#define KL_DATA_6B3C        0x80AF6B3Cu /* (data, by use) */
#define KL_DATA_6B40        0x80AF6B40u /* (data, by use) */
#define KL_DATA_6B44        0x80AF6B44u /* (data, by use) */
#define KL_DATA_6B48        0x80AF6B48u /* (data, by use) */
#define KL_DATA_6B4C        0x80AF6B4Cu /* (data, by use) */
#define KL_DATA_6B50        0x80AF6B50u /* (data, by use) */
#define KL_DATA_6B54        0x80AF6B54u /* (data, by use) */
#define KL_DATA_6B58        0x80AF6B58u /* (data, by use) */
#define KL_DATA_6B5C        0x80AF6B5Cu /* (data, by use) */
#define KL_DATA_6CA8        0x80AF6CA8u /* (data, by use) */
#define KL_DATA_6CDC        0x80AF6CDCu /* (data, by use) */
#define KL_PROFILE          0x80AF6610u /* the profile EN_KILLER (id 127, its build first) and the unit's data after it */
#define KL_PTMF             0x80AF69F8u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define KL_RO_2270          0x80AD2270u /* 0xFFFFFFFF (rodata, by use) */
#define KL_RO_22A0          0x80AD22A0u /* 2.01172f (rodata, by use) */
#define KL_RO_22A4          0x80AD22A4u /* 0x0400FC00 (rodata, by use) */
#define KL_RO_22A8          0x80AD22A8u /* 1f (rodata, by use) */
#define KL_RO_22B8          0x80AD22B8u /* u32 0 (rodata, by use) */
#define KL_RO_22BC          0x80AD22BCu /* u32 0 (rodata, by use) */
#define KL_RO_22C0          0x80AD22C0u /* 32f (rodata, by use) */
#define KL_RO_22C4          0x80AD22C4u /* 16f (rodata, by use) */
#define KL_RO_22C8          0x80AD22C8u /* u32 0 (rodata, by use) */
#define KL_RO_22CC          0x80AD22CCu /* u32 0 (rodata, by use) */
#define KL_RO_22D0          0x80AD22D0u /* 64f (rodata, by use) */
#define KL_RO_22D4          0x80AD22D4u /* 48f (rodata, by use) */
#define KL_RO_22D8          0x80AD22D8u /* u32 0 (rodata, by use) */
#define KL_RO_22DC          0x80AD22DCu /* u32 0 (rodata, by use) */
#define KL_RO_22E0          0x80AD22E0u /* 128f (rodata, by use) */
#define KL_RO_22E4          0x80AD22E4u /* 300f (rodata, by use) */
#define KL_RO_22E8          0x80AD22E8u /* u32 0 (rodata, by use) */
#define KL_RO_230C          0x80AD230Cu /* u32 0 (rodata, by use) */
#define KL_RO_2330          0x80AD2330u /* 1f (rodata, by use) */
#define KL_RO_2350          0x80AD2350u /* u32 0 (rodata, by use) */
#define KL_RO_2370          0x80AD2370u /* -0f (rodata, by use) */
#define KL_RO_2380          0x80AD2380u /* u32 0 (rodata, by use) */
#define KL_RO_2384          0x80AD2384u /* 1f (rodata, by use) */
#define KL_RO_2388          0x80AD2388u /* -0.125f (rodata, by use) */
#define KL_RO_238C          0x80AD238Cu /* 26f (rodata, by use) */
#define KL_RO_2390          0x80AD2390u /* 30f (rodata, by use) */
#define KL_RO_2394          0x80AD2394u /* 16f (rodata, by use) */
#define KL_RO_2398          0x80AD2398u /* -22f (rodata, by use) */
#define KL_RO_239C          0x80AD239Cu /* 11f (rodata, by use) */
#define KL_RO_23A0          0x80AD23A0u /* 3f (rodata, by use) */
#define KL_RO_23A4          0x80AD23A4u /* -10f (rodata, by use) */
#define KL_RO_23A8          0x80AD23A8u /* 20f (rodata, by use) */
#define KL_RO_23AC          0x80AD23ACu /* -24f (rodata, by use) */
#define KL_RO_23B0          0x80AD23B0u /* -16f (rodata, by use) */
#define KL_RO_23B4          0x80AD23B4u /* 22f (rodata, by use) */
#define KL_RO_23B8          0x80AD23B8u /* -2f (rodata, by use) */
#define KL_RO_23BC          0x80AD23BCu /* 2f (rodata, by use) */
#define KL_RO_23C0          0x80AD23C0u /* 12f (rodata, by use) */
#define KL_RO_23C8          0x80AD23C8u /* (double) 2^52: the int-to-float constant (rodata, by use) */
#define KL_RO_23D0          0x80AD23D0u /* 0.1f (rodata, by use) */
#define KL_RO_23D4          0x80AD23D4u /* 0.2815f (rodata, by use) */
#define KL_RO_23D8          0x80AD23D8u /* 0.8125f (rodata, by use) */
#define KL_RO_23DC          0x80AD23DCu /* 0.3f (rodata, by use) */
#define KL_RO_23E0          0x80AD23E0u /* 0.5f (rodata, by use) */
#define KL_RO_23E8          0x80AD23E8u /* 2f (rodata, by use) */
#define KL_RO_23F0          0x80AD23F0u /* 9f (rodata, by use) */
#define KL_RO_23F4          0x80AD23F4u /* 0.8f (rodata, by use) */
#define KL_RO_23F8          0x80AD23F8u /* 1.5f (rodata, by use) */
#define KL_RO_23FC          0x80AD23FCu /* 35f (rodata, by use) */
#define KL_RO_2400          0x80AD2400u /* 1.1f (rodata, by use) */
#define KL_RO_2404          0x80AD2404u /* 1.25f (rodata, by use) */
#define KL_RO_2408          0x80AD2408u /* u32 0 (rodata, by use) */
#define KL_RO_240C          0x80AD240Cu /* u32 0 (rodata, by use) */
#define KL_RO_2410          0x80AD2410u /* -4f (rodata, by use) */
#define KL_RO_2414          0x80AD2414u /* -0.1875f (rodata, by use) */
#define KL_RO_2418          0x80AD2418u /* 0x80357BB4 (rodata, by use) */
#define KL_RO_241C          0x80AD241Cu /* 0xFFFFFFFF (rodata, by use) */
#define KL_RO_2420          0x80AD2420u /* 0xFFFFFFFF (rodata, by use) */
#define KL_RO_2424          0x80AD2424u /* 0x00FF0000 (rodata, by use) */
#define KL_RO_2428          0x80AD2428u /* u32 0 (rodata, by use) */
#define KL_RO_242C          0x80AD242Cu /* u32 0 (rodata, by use) */
#define KL_RO_2430          0x80AD2430u /* -4f (rodata, by use) */
#define KL_RO_2434          0x80AD2434u /* -0.1875f (rodata, by use) */
#define KL_RO_2438          0x80AD2438u /* 0x80357BB4 (rodata, by use) */
#define KL_RO_243C          0x80AD243Cu /* 0xFFFFFFFF (rodata, by use) */
#define KL_RO_2440          0x80AD2440u /* 0xFFFFFFFF (rodata, by use) */
#define KL_RO_2444          0x80AD2444u /* u32 0 (rodata, by use) */
#define KL_RO_2448          0x80AD2448u /* u32 0 (rodata, by use) */
#define KL_RO_2468          0x80AD2468u /* 5500f (rodata, by use) */
#define KL_RO_2470          0x80AD2470u /* u32 0 (rodata, by use) */
#define KL_RO_2490          0x80AD2490u /* u32 0 (rodata, by use) */
#define KL_RO_24B0          0x80AD24B0u /* u32 0 (rodata, by use) */
#define KL_RO_24D8          0x80AD24D8u /* 36f (rodata, by use) */
#define KL_RO_24F8          0x80AD24F8u /* 1f (rodata, by use) */
#define KL_RO_2500          0x80AD2500u /* "E @" (rodata, by use) */
#define KL_RO_2504          0x80AD2504u /* 1564f (rodata, by use) */
#define KL_RO_2510          0x80AD2510u /* (double) 2^52 + 2^31: the int-to-float constant (rodata, by use) */
#define KL_RO_2518          0x80AD2518u /* 0.06f (rodata, by use) */
#define KL_RO_251C          0x80AD251Cu /* 21f (rodata, by use) */
#define KL_RO_2520          0x80AD2520u /* 8f (rodata, by use) */
#define KL_RO_2524          0x80AD2524u /* 0.4f (rodata, by use) */
#define KL_RO_2528          0x80AD2528u /* 0.00390625f (rodata, by use) */
#define KL_RO_2530          0x80AD2530u /* 40f (rodata, by use) */
#define KL_RO_2538          0x80AD2538u /* 40f (rodata, by use) */
#define KL_RO_2540          0x80AD2540u /* 0.03125f (rodata, by use) */
#define KL_RO_2544          0x80AD2544u /* 0.031f (rodata, by use) */
#define KL_RO_2548          0x80AD2548u /* 0x0100FF00 (rodata, by use) */
#define KL_STR_DIEBIGFALL   0x80AF6BE4u /* "daEnKiller_c::StateID_DieBigFall" */
#define KL_STR_DIEFALL      0x80AF6C88u /* "daEnKiller_c::StateID_DieFall" */
#define KL_STR_DIEFUMI      0x80AF6C68u /* "daEnKiller_c::StateID_DieFumi" */
#define KL_STR_DIEGOAL      0x80AF6C08u /* "daEnKiller_c::StateID_DieGoal" */
#define KL_STR_DIEOTHER     0x80AF6C48u /* "daEnKiller_c::StateID_DieOther" */
#define KL_STR_EATOUT       0x80AF6C28u /* "daEnKiller_c::StateID_EatOut" */
#define KL_STR_MAGMOVE      0x80AF6B60u /* "daEnKiller_c::StateID_MagMove" */
#define KL_STR_MOVE         0x80AF6B80u /* "daEnKiller_c::StateID_Move" */
#define KL_STR_SEARCHMAGMOVE 0x80AF6BC0u /* "daEnKiller_c::StateID_SearchMagMove" */
#define KL_STR_SEARCHMOVE   0x80AF6B9Cu /* "daEnKiller_c::StateID_SearchMove" */
#define KL_VTABLE           0x80AF6760u /* daEnKiller_c's vtable */
#define KPN_BSS_7F20        0x80B17F20u /* (bss, by use) */
#define KPN_BSS_7F30        0x80B17F30u /* (bss, by use) */
#define KPN_BSS_7F3C        0x80B17F3Cu /* (bss, by use) */
#define KPN_BSS_7F40        0x80B17F40u /* (bss, by use) */
#define KPN_BSS_7F44        0x80B17F44u /* (bss, by use) */
#define KPN_BSS_7F48        0x80B17F48u /* (bss, by use) */
#define KPN_BSS_7F4C        0x80B17F4Cu /* (bss, by use) */
#define KPN_BSS_7F50        0x80B17F50u /* (bss, by use) */
#define KPN_BSS_7F54        0x80B17F54u /* (bss, by use) */
#define KPN_BSS_7F58        0x80B17F58u /* (bss, by use) */
#define KPN_BSS_7F5C        0x80B17F5Cu /* (bss, by use) */
#define KPN_BSS_7F60        0x80B17F60u /* (bss, by use) */
#define KPN_BSS_7F70        0x80B17F70u /* (bss, by use) */
#define KPN_BSS_7F7C        0x80B17F7Cu /* (bss, by use) */
#define KPN_BSS_7F80        0x80B17F80u /* (bss, by use) */
#define KPN_BSS_7F84        0x80B17F84u /* (bss, by use) */
#define KPN_BSS_7F88        0x80B17F88u /* (bss, by use) */
#define KPN_BSS_7F8C        0x80B17F8Cu /* (bss, by use) */
#define KPN_BSS_7F90        0x80B17F90u /* (bss, by use) */
#define KPN_BSS_7F94        0x80B17F94u /* (bss, by use) */
#define KPN_BSS_7F98        0x80B17F98u /* (bss, by use) */
#define KPN_BSS_7F9C        0x80B17F9Cu /* (bss, by use) */
#define KPN_BSS_7FA0        0x80B17FA0u /* (bss, by use) */
#define KPN_BSS_7FB0        0x80B17FB0u /* (bss, by use) */
#define KPN_BSS_7FBC        0x80B17FBCu /* (bss, by use) */
#define KPN_BSS_7FC0        0x80B17FC0u /* (bss, by use) */
#define KPN_BSS_7FC4        0x80B17FC4u /* (bss, by use) */
#define KPN_BSS_7FC8        0x80B17FC8u /* (bss, by use) */
#define KPN_BSS_7FCC        0x80B17FCCu /* (bss, by use) */
#define KPN_BSS_7FD0        0x80B17FD0u /* (bss, by use) */
#define KPN_BSS_7FD4        0x80B17FD4u /* (bss, by use) */
#define KPN_BSS_7FD8        0x80B17FD8u /* (bss, by use) */
#define KPN_BSS_7FDC        0x80B17FDCu /* (bss, by use) */
#define KPN_BSS_7FE0        0x80B17FE0u /* (bss, by use) */
#define KPN_BSS_7FF0        0x80B17FF0u /* (bss, by use) */
#define KPN_BSS_7FFC        0x80B17FFCu /* (bss, by use) */
#define KPN_BSS_8000        0x80B18000u /* (bss, by use) */
#define KPN_BSS_8004        0x80B18004u /* (bss, by use) */
#define KPN_BSS_8008        0x80B18008u /* (bss, by use) */
#define KPN_BSS_800C        0x80B1800Cu /* (bss, by use) */
#define KPN_BSS_8010        0x80B18010u /* (bss, by use) */
#define KPN_BSS_8014        0x80B18014u /* (bss, by use) */
#define KPN_BSS_8018        0x80B18018u /* (bss, by use) */
#define KPN_BSS_801C        0x80B1801Cu /* (bss, by use) */
#define KPN_BSS_8020        0x80B18020u /* (bss, by use) */
#define KPN_BSS_8030        0x80B18030u /* (bss, by use) */
#define KPN_BSS_803C        0x80B1803Cu /* (bss, by use) */
#define KPN_BSS_8040        0x80B18040u /* (bss, by use) */
#define KPN_BSS_8044        0x80B18044u /* (bss, by use) */
#define KPN_BSS_8048        0x80B18048u /* (bss, by use) */
#define KPN_BSS_804C        0x80B1804Cu /* (bss, by use) */
#define KPN_BSS_8050        0x80B18050u /* (bss, by use) */
#define KPN_BSS_8054        0x80B18054u /* (bss, by use) */
#define KPN_BSS_8058        0x80B18058u /* (bss, by use) */
#define KPN_BSS_805C        0x80B1805Cu /* (bss, by use) */
#define KPN_BSS_8060        0x80B18060u /* (bss, by use) */
#define KPN_BSS_8070        0x80B18070u /* (bss, by use) */
#define KPN_BSS_807C        0x80B1807Cu /* (bss, by use) */
#define KPN_BSS_8080        0x80B18080u /* (bss, by use) */
#define KPN_BSS_8084        0x80B18084u /* (bss, by use) */
#define KPN_BSS_8088        0x80B18088u /* (bss, by use) */
#define KPN_BSS_808C        0x80B1808Cu /* (bss, by use) */
#define KPN_BSS_8090        0x80B18090u /* (bss, by use) */
#define KPN_BSS_8094        0x80B18094u /* (bss, by use) */
#define KPN_BSS_8098        0x80B18098u /* (bss, by use) */
#define KPN_BSS_809C        0x80B1809Cu /* (bss, by use) */
#define KPN_DATA_5DC0       0x80AD5DC0u /* (data, by use) */
#define KPN_DATA_787C       0x80AF787Cu /* (data, by use) */
#define KPN_DATA_7880       0x80AF7880u /* (data, by use) */
#define KPN_DATA_7884       0x80AF7884u /* (data, by use) */
#define KPN_DATA_7888       0x80AF7888u /* (data, by use) */
#define KPN_DATA_788C       0x80AF788Cu /* (data, by use) */
#define KPN_DATA_7890       0x80AF7890u /* (data, by use) */
#define KPN_DATA_7894       0x80AF7894u /* (data, by use) */
#define KPN_DATA_7898       0x80AF7898u /* (data, by use) */
#define KPN_DATA_789A       0x80AF789Au /* (data, by use) */
#define KPN_DATA_78E0       0x80AF78E0u /* (data, by use) */
#define KPN_DATA_78E4       0x80AF78E4u /* (data, by use) */
#define KPN_DATA_78F0       0x80AF78F0u /* "attack_st" (data, by use) */
#define KPN_DATA_78FC       0x80AF78FCu /* "g3d/fishbone.brres" (data, by use) */
#define KPN_DATA_7910       0x80AF7910u /* "fishbone" (data, by use) */
#define KPN_DATA_791C       0x80AF791Cu /* "swim" (data, by use) */
#define KPN_DATA_7924       0x80AF7924u /* "fish_bone_eye_light" (data, by use) */
#define KPN_DATA_7938       0x80AF7938u /* "fish_bone_eye_light_mask" (data, by use) */
#define KPN_DATA_7970       0x80AF7970u /* (data, by use) */
#define KPN_DATA_797C       0x80AF797Cu /* "Wm_en_burst_water01" (data, by use) */
#define KPN_DATA_7990       0x80AF7990u /* "Wm_en_burst_water02" (data, by use) */
#define KPN_DATA_7DDC       0x80AF7DDCu /* (data, by use) */
#define KPN_PROFILE         0x80AF7870u /* the profile EN_KOPONE (id 288, its build first) and the unit's data after it */
#define KPN_PTMF            0x80AF7C40u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define KPN_RO_2730         0x80AD2730u /* 0xFFFFFFFF (rodata, by use) */
#define KPN_RO_2754         0x80AD2754u /* 2.01172f (rodata, by use) */
#define KPN_RO_2758         0x80AD2758u /* 0x0100FF00 (rodata, by use) */
#define KPN_RO_2760         0x80AD2760u /* u32 0 (rodata, by use) */
#define KPN_RO_2764         0x80AD2764u /* u32 0 (rodata, by use) */
#define KPN_RO_2768         0x80AD2768u /* 32f (rodata, by use) */
#define KPN_RO_276C         0x80AD276Cu /* 16f (rodata, by use) */
#define KPN_RO_2770         0x80AD2770u /* u32 0 (rodata, by use) */
#define KPN_RO_2794         0x80AD2794u /* u32 0 (rodata, by use) */
#define KPN_RO_27A0         0x80AD27A0u /* u32 0 (rodata, by use) */
#define KPN_RO_27AC         0x80AD27ACu /* u32 0 (rodata, by use) */
#define KPN_RO_27B8         0x80AD27B8u /* 1532f (rodata, by use) */
#define KPN_RO_27BC         0x80AD27BCu /* 16f (rodata, by use) */
#define KPN_RO_27C0         0x80AD27C0u /* -4f (rodata, by use) */
#define KPN_RO_27C4         0x80AD27C4u /* u32 0 (rodata, by use) */
#define KPN_RO_27C8         0x80AD27C8u /* 8f (rodata, by use) */
#define KPN_RO_27CC         0x80AD27CCu /* 12f (rodata, by use) */
#define KPN_RO_27D0         0x80AD27D0u /* 1f (rodata, by use) */
#define KPN_RO_27D4         0x80AD27D4u /* 0.03125f (rodata, by use) */
#define KPN_RO_27D8         0x80AD27D8u /* (double) 2^52: the int-to-float constant (rodata, by use) */
#define KPN_RO_27E0         0x80AD27E0u /* 10.5f (rodata, by use) */
#define KPN_RO_27E4         0x80AD27E4u /* 0.9f (rodata, by use) */
#define KPN_RO_27E8         0x80AD27E8u /* 28f (rodata, by use) */
#define KPN_RO_27EC         0x80AD27ECu /* 32f (rodata, by use) */
#define KPN_RO_27F0         0x80AD27F0u /* u32 296 (rodata, by use) */
#define KPN_RO_27F4         0x80AD27F4u /* u32 32 (rodata, by use) */
#define KPN_RO_2800         0x80AD2800u /* u32 0 (rodata, by use) */
#define KPN_RO_2810         0x80AD2810u /* 6f (rodata, by use) */
#define KPN_RO_2818         0x80AD2818u /* -0.000244141f (rodata, by use) */
#define KPN_RO_281C         0x80AD281Cu /* 0.000732422f (rodata, by use) */
#define KPN_RO_2820         0x80AD2820u /* (double) 2^52 + 2^31: the int-to-float constant (rodata, by use) */
#define KPN_RO_2828         0x80AD2828u /* 0.00390625f (rodata, by use) */
#define KPN_RO_282C         0x80AD282Cu /* 0.5f (rodata, by use) */
#define KPN_RO_2830         0x80AD2830u /* 1f (rodata, by use) */
#define KPN_RO_2838         0x80AD2838u /* u32 0 (rodata, by use) */
#define KPN_RO_283C         0x80AD283Cu /* -0.25f (rodata, by use) */
#define KPN_RO_2850         0x80AD2850u /* u32 0 (rodata, by use) */
#define KPN_RO_2854         0x80AD2854u /* 1f (rodata, by use) */
#define KPN_RO_2868         0x80AD2868u /* 0.015f (rodata, by use) */
#define KPN_STR_ATTACKREVIVALWAIT 0x80AF7D98u /* "daEnKopone_c::StateID_AttackRevivalWait" */
#define KPN_STR_ATTACK_SWIM 0x80AF7D74u /* "daEnKopone_c::StateID_Attack_swim" */
#define KPN_STR_ATTACK_WAIT 0x80AF7D50u /* "daEnKopone_c::StateID_Attack_wait" */
#define KPN_STR_DIE         0x80AF7DC0u /* "daEnKopone_c::StateID_Die" */
#define KPN_STR_SWIM        0x80AF7D18u /* "daEnKopone_c::StateID_Swim" */
#define KPN_STR_TURN        0x80AF7D34u /* "daEnKopone_c::StateID_Turn" */
#define KPN_VTABLE          0x80AF79A8u /* daEnKopone_c's vtable */
#define LBN_BSS_1888        0x80B11888u /* (bss, by use) */
#define LBN_BSS_18B4        0x80B118B4u /* (bss, by use) */
#define LBN_BSS_18F4        0x80B118F4u /* (bss, by use) */
#define LBN_BSS_83A0        0x80B183A0u /* (bss, by use) */
#define LBN_BSS_83AC        0x80B183ACu /* (bss, by use) */
#define LBN_BSS_83B8        0x80B183B8u /* (bss, by use) */
#define LBN_BSS_83BC        0x80B183BCu /* (bss, by use) */
#define LBN_BSS_83C0        0x80B183C0u /* (bss, by use) */
#define LBN_BSS_83C4        0x80B183C4u /* (bss, by use) */
#define LBN_BSS_83C8        0x80B183C8u /* (bss, by use) */
#define LBN_BSS_83CC        0x80B183CCu /* (bss, by use) */
#define LBN_BSS_83D0        0x80B183D0u /* (bss, by use) */
#define LBN_BSS_83D4        0x80B183D4u /* (bss, by use) */
#define LBN_BSS_83D8        0x80B183D8u /* (bss, by use) */
#define LBN_BSS_83DC        0x80B183DCu /* (bss, by use) */
#define LBN_BSS_83E0        0x80B183E0u /* (bss, by use) */
#define LBN_BSS_83EC        0x80B183ECu /* (bss, by use) */
#define LBN_BSS_83F8        0x80B183F8u /* (bss, by use) */
#define LBN_BSS_83FC        0x80B183FCu /* (bss, by use) */
#define LBN_BSS_8400        0x80B18400u /* (bss, by use) */
#define LBN_BSS_8404        0x80B18404u /* (bss, by use) */
#define LBN_BSS_8408        0x80B18408u /* (bss, by use) */
#define LBN_BSS_840C        0x80B1840Cu /* (bss, by use) */
#define LBN_BSS_8410        0x80B18410u /* (bss, by use) */
#define LBN_BSS_8414        0x80B18414u /* (bss, by use) */
#define LBN_BSS_8418        0x80B18418u /* (bss, by use) */
#define LBN_BSS_841C        0x80B1841Cu /* (bss, by use) */
#define LBN_DATA_6C3C       0x80AD6C3Cu /* (data, by use) */
#define LBN_DATA_8764       0x80AF8764u /* "Wm_en_firebrnsign" (data, by use) */
#define LBN_DATA_8778       0x80AF8778u /* "Wm_en_firebrnsignind" (data, by use) */
#define LBN_DATA_8AC8       0x80AF8AC8u /* (data, by use) */
#define LBN_PROFILE         0x80AF8758u /* the profile EN_LARGE_BARNAR (id 156, its build first) and the unit's data after it */
#define LBN_PTMF            0x80AF8A3Cu /* the states' functions as PTMFs (virtual: {0, vtable slot, 0x60}; finalize, execute, initialize per state, 12 bytes each) */
#define LBN_RO_2A48         0x80AD2A48u /* 52f (rodata, by use) */
#define LBN_RO_2A4C         0x80AD2A4Cu /* -52f (rodata, by use) */
#define LBN_RO_2A58         0x80AD2A58u /* u32 0 (rodata, by use) */
#define LBN_RO_2A60         0x80AD2A60u /* 52f (rodata, by use) */
#define LBN_RO_2A64         0x80AD2A64u /* -52f (rodata, by use) */
#define LBN_RO_2A68         0x80AD2A68u /* 44f (rodata, by use) */
#define LBN_RO_2A6C         0x80AD2A6Cu /* 44f (rodata, by use) */
#define LBN_RO_2A70         0x80AD2A70u /* 5f (rodata, by use) */
#define LBN_RO_2A74         0x80AD2A74u /* 5f (rodata, by use) */
#define LBN_RO_2A78         0x80AD2A78u /* 5f (rodata, by use) */
#define LBN_RO_2A7C         0x80AD2A7Cu /* 5f (rodata, by use) */
#define LBN_RO_2A80         0x80AD2A80u /* 44f (rodata, by use) */
#define LBN_RO_2A84         0x80AD2A84u /* 44f (rodata, by use) */
#define LBN_RO_2A8C         0x80AD2A8Cu /* 128f (rodata, by use) */
#define LBN_RO_2A90         0x80AD2A90u /* u32 0 (rodata, by use) */
#define LBN_RO_2AC0         0x80AD2AC0u /* u32 0 (rodata, by use) */
#define LBN_RO_2AC4         0x80AD2AC4u /* 0.117188f (rodata, by use) */
#define LBN_RO_2AC8         0x80AD2AC8u /* 1f (rodata, by use) */
#define LBN_RO_2ACC         0x80AD2ACCu /* 5500f (rodata, by use) */
#define LBN_STR_FIRE        0x80AF8AA8u /* "daEnLargeBarnar_c::StateID_Fire" */
#define LBN_STR_WAIT        0x80AF8A88u /* "daEnLargeBarnar_c::StateID_Wait" */
#define LBN_VTABLE          0x80AF8790u /* daEnLargeBarnar_c's vtable */
#define LBR_BSS_82A0        0x80B182A0u /* (bss, by use) */
#define LBR_BSS_82B0        0x80B182B0u /* (bss, by use) */
#define LBR_BSS_82BC        0x80B182BCu /* (bss, by use) */
#define LBR_BSS_82C0        0x80B182C0u /* (bss, by use) */
#define LBR_BSS_82C4        0x80B182C4u /* (bss, by use) */
#define LBR_BSS_82C8        0x80B182C8u /* (bss, by use) */
#define LBR_BSS_82CC        0x80B182CCu /* (bss, by use) */
#define LBR_BSS_82D0        0x80B182D0u /* (bss, by use) */
#define LBR_BSS_82D4        0x80B182D4u /* (bss, by use) */
#define LBR_BSS_82D8        0x80B182D8u /* (bss, by use) */
#define LBR_BSS_82DC        0x80B182DCu /* (bss, by use) */
#define LBR_BSS_82E0        0x80B182E0u /* (bss, by use) */
#define LBR_BSS_82F0        0x80B182F0u /* (bss, by use) */
#define LBR_BSS_82FC        0x80B182FCu /* (bss, by use) */
#define LBR_BSS_8300        0x80B18300u /* (bss, by use) */
#define LBR_BSS_8304        0x80B18304u /* (bss, by use) */
#define LBR_BSS_8308        0x80B18308u /* (bss, by use) */
#define LBR_BSS_830C        0x80B1830Cu /* (bss, by use) */
#define LBR_BSS_8310        0x80B18310u /* (bss, by use) */
#define LBR_BSS_8314        0x80B18314u /* (bss, by use) */
#define LBR_BSS_8318        0x80B18318u /* (bss, by use) */
#define LBR_BSS_831C        0x80B1831Cu /* (bss, by use) */
#define LBR_BSS_8320        0x80B18320u /* (bss, by use) */
#define LBR_BSS_8330        0x80B18330u /* (bss, by use) */
#define LBR_BSS_833C        0x80B1833Cu /* (bss, by use) */
#define LBR_BSS_8340        0x80B18340u /* (bss, by use) */
#define LBR_BSS_8344        0x80B18344u /* (bss, by use) */
#define LBR_BSS_8348        0x80B18348u /* (bss, by use) */
#define LBR_BSS_834C        0x80B1834Cu /* (bss, by use) */
#define LBR_BSS_8350        0x80B18350u /* (bss, by use) */
#define LBR_BSS_8354        0x80B18354u /* (bss, by use) */
#define LBR_BSS_8358        0x80B18358u /* (bss, by use) */
#define LBR_BSS_835C        0x80B1835Cu /* (bss, by use) */
#define LBR_BSS_8360        0x80B18360u /* (bss, by use) */
#define LBR_BSS_8370        0x80B18370u /* (bss, by use) */
#define LBR_BSS_837C        0x80B1837Cu /* (bss, by use) */
#define LBR_BSS_8380        0x80B18380u /* (bss, by use) */
#define LBR_BSS_8384        0x80B18384u /* (bss, by use) */
#define LBR_BSS_8388        0x80B18388u /* (bss, by use) */
#define LBR_BSS_838C        0x80B1838Cu /* (bss, by use) */
#define LBR_BSS_8390        0x80B18390u /* (bss, by use) */
#define LBR_BSS_8394        0x80B18394u /* (bss, by use) */
#define LBR_BSS_8398        0x80B18398u /* (bss, by use) */
#define LBR_BSS_839C        0x80B1839Cu /* (bss, by use) */
#define LBR_DATA_8364       0x80AF8364u /* "g3d/lift_taru.brres" (data, by use) */
#define LBR_DATA_8378       0x80AF8378u /* "lift_taru" (data, by use) */
#define LBR_DATA_8720       0x80AF8720u /* (data, by use) */
#define LBR_PROFILE         0x80AF8358u /* the profile EN_LANDBARREL (id 342, its build first) and the unit's data after it */
#define LBR_PTMF            0x80AF8608u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define LBR_RO_2950         0x80AD2950u /* u32 0 (rodata, by use) */
#define LBR_RO_295C         0x80AD295Cu /* u32 0 (rodata, by use) */
#define LBR_RO_2968         0x80AD2968u /* u32 1 (rodata, by use) */
#define LBR_RO_2978         0x80AD2978u /* 1f (rodata, by use) */
#define LBR_RO_2980         0x80AD2980u /* u32 0 (rodata, by use) */
#define LBR_RO_29B8         0x80AD29B8u /* 2f (rodata, by use) */
#define LBR_RO_29C0         0x80AD29C0u /* 0.6f (rodata, by use) */
#define LBR_RO_29C4         0x80AD29C4u /* u32 0 (rodata, by use) */
#define LBR_RO_29C8         0x80AD29C8u /* 14f (rodata, by use) */
#define LBR_RO_29CC         0x80AD29CCu /* 32f (rodata, by use) */
#define LBR_RO_29D0         0x80AD29D0u /* -4f (rodata, by use) */
#define LBR_RO_29D4         0x80AD29D4u /* 0.75f (rodata, by use) */
#define LBR_RO_29D8         0x80AD29D8u /* -1.25f (rodata, by use) */
#define LBR_RO_29DC         0x80AD29DCu /* 0.5f (rodata, by use) */
#define LBR_RO_29E0         0x80AD29E0u /* 0.35f (rodata, by use) */
#define LBR_RO_29E4         0x80AD29E4u /* 2048f (rodata, by use) */
#define LBR_RO_29E8         0x80AD29E8u /* 0.00390625f (rodata, by use) */
#define LBR_RO_29F0         0x80AD29F0u /* (double) 2^52 + 2^31: the int-to-float constant (rodata, by use) */
#define LBR_RO_29F8         0x80AD29F8u /* 1f (rodata, by use) */
#define LBR_RO_2A08         0x80AD2A08u /* 0.025f (rodata, by use) */
#define LBR_RO_2A0C         0x80AD2A0Cu /* 1f (rodata, by use) */
#define LBR_RO_2A10         0x80AD2A10u /* u32 0 (rodata, by use) */
#define LBR_RO_2A30         0x80AD2A30u /* -0.75f (rodata, by use) */
#define LBR_RO_2A34         0x80AD2A34u /* 0.25f (rodata, by use) */
#define LBR_RO_2A38         0x80AD2A38u /* 3f (rodata, by use) */
#define LBR_STR_AIR         0x80AF86BCu /* "daEnLandBarrel_c::StateID_Air" */
#define LBR_STR_AIR_1ST     0x80AF8698u /* "daEnLandBarrel_c::StateID_Air_1st" */
#define LBR_STR_BREAK       0x80AF8700u /* "daEnLandBarrel_c::StateID_Break" */
#define LBR_STR_MOVE        0x80AF86DCu /* "daEnLandBarrel_c::StateID_Move" */
#define LBR_VTABLE          0x80AF8388u /* daEnLandBarrel_c's vtable */
#define LKB_DATA_5DC0       0x80AD5DC0u /* (data, by use) */
#define LKB_DATA_8B3C       0x80AF8B3Cu /* "Wm_en_sndlandsmk" (data, by use) */
#define LKB_DATA_8B50       0x80AF8B50u /* "Wm_en_landsmoke" (data, by use) */
#define LKB_DATA_8B60       0x80AF8B60u /* "Wm_en_kuribobigsplit" (data, by use) */
#define LKB_DATA_8E68       0x80AF8E68u /* "walk" (data, by use) */
#define LKB_DATA_8E70       0x80AF8E70u /* "walk" (data, by use) */
#define LKB_DATA_8E78       0x80AF8E78u /* "walk" (data, by use) */
#define LKB_RO_2AD0         0x80AD2AD0u /* u32 1 (rodata, by use) */
#define LKB_RO_2AE0         0x80AD2AE0u /* u32 0 (rodata, by use) */
#define LKB_RO_2AEC         0x80AD2AECu /* 1f (rodata, by use) */
#define LKB_RO_2AF0         0x80AD2AF0u /* u32 0 (rodata, by use) */
#define LKB_RO_2AF4         0x80AD2AF4u /* 24f (rodata, by use) */
#define LKB_RO_2AF8         0x80AD2AF8u /* 48f (rodata, by use) */
#define LKB_RO_2AFC         0x80AD2AFCu /* 20f (rodata, by use) */
#define LKB_RO_2B00         0x80AD2B00u /* 18f (rodata, by use) */
#define LKB_RO_2B08         0x80AD2B08u /* 0.125f (rodata, by use) */
#define LKB_RO_2B10         0x80AD2B10u /* 0.5f (rodata, by use) */
#define LKB_RO_2B14         0x80AD2B14u /* 110f (rodata, by use) */
#define LKB_RO_2B18         0x80AD2B18u /* 3f (rodata, by use) */
#define LKB_RO_2B1C         0x80AD2B1Cu /* 65f (rodata, by use) */
#define LKB_RO_2B20         0x80AD2B20u /* 155f (rodata, by use) */
#define LKB_RO_2B24         0x80AD2B24u /* 9f (rodata, by use) */
#define LKB_RO_2B28         0x80AD2B28u /* 16f (rodata, by use) */
#define LKB_RO_2B2C         0x80AD2B2Cu /* 8f (rodata, by use) */
#define LKB_RO_2B30         0x80AD2B30u /* -2f (rodata, by use) */
#define LKB_RO_2B38         0x80AD2B38u /* 2f (rodata, by use) */
#define LKB_RO_2B3C         0x80AD2B3Cu /* 0.85f (rodata, by use) */
#define LKB_RO_2B40         0x80AD2B40u /* 0.87f (rodata, by use) */
#define LKB_RO_2B44         0x80AD2B44u /* "?fffB4" (rodata, by use) */
#define LKB_RO_2B48         0x80AD2B48u /* 45f (rodata, by use) */
#define LKB_VTABLE          0x80AF8B78u /* daEnLargeKuribo_c's vtable */

/* ================================================================== daEnKiller_c (kl, linked 0x80A48F80-0x80A4DEEF) */

/* 0x80A48F80: the profile's build (EN_KILLER): new daEnKiller_c, its constructor inlined */
static void kl_build(GM_CTX) {
    I2_FN(0x80A48F80u);
    gptr sp = gm_frame_sp;
    R(3) = 2592;
    BL(0x80A48F9Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A48FACu, hle___ct__5dEn_cFv);
        R(4) = 0x80AF0000u;
        R(3) = R(29) + 1316;
        R(4) = KL_VTABLE;
        gm_set_u32(R(29) + FB_VTABLE, R(4));
        BL(0x80A48FC0u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1344, R(30));
        R(3) = R(29) + 1348;
        BL(0x80A48FD0u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(27, R(29) + 1412);
        R(3) = R(27);
        BL(0x80A48FDCu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = 0x80AD0000u;
        NV_R(31, 0x80330000u);
        R(3) = KL_DATA_5DC0;
        gm_set_u32(R(27) + 0, R(3));
        NV_R(31, D_803295D8);
        gm_set_u32(R(29) + 1468, R(30));
        R(3) = R(29) + 1484;
        gm_set_u32(R(29) + 1472, R(31));
        gm_set_u32(R(29) + 1476, R(30));
        gm_set_u32(R(29) + 1480, R(30));
        BL(0x80A49008u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(29) + 1472, R(3));
        R(3) = R(29) + 1528;
        gm_set_u32(R(29) + 1512, R(30));
        gm_set_u32(R(29) + 1516, R(31));
        gm_set_u32(R(29) + 1520, R(30));
        gm_set_u32(R(29) + 1524, R(30));
        BL(0x80A4902Cu, hle___ct__12mAllocator_cFv);
        R(3) = 0x80330000u;
        NV_R(27, R(29) + 1560);
        R(3) = D_80329518;
        gm_set_u32(R(29) + 1516, R(3));
        R(3) = R(27);
        gm_set_u32(R(29) + 1556, R(30));
        BL(0x80A49048u, hle___ct__Q23EGG6EffectFv);
        NV_R(31, 0x80330000u);
        NV_R(28, R(29) + 1856);
        NV_R(31, D_80329958);
        gm_set_u32(R(27) + 0, R(31));
        R(3) = R(28);
        gm_set_u32(R(27) + 276, R(30));
        gm_set_u32(R(27) + 280, R(30));
        gm_set_u8(R(27) + 284, R(30));
        gm_set_u8(R(27) + 285, R(30));
        gm_set_u32(R(27) + 288, R(30));
        gm_set_u32(R(27) + 292, R(30));
        BL(0x80A49078u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(28) + 0, R(31));
        R(3) = R(29) + 2152;
        gm_set_u32(R(28) + 276, R(30));
        gm_set_u32(R(28) + 280, R(30));
        gm_set_u8(R(28) + 284, R(30));
        gm_set_u8(R(28) + 285, R(30));
        gm_set_u32(R(28) + 288, R(30));
        gm_set_u32(R(28) + 292, R(30));
        BL(0x80A4909Cu, __ct__21RideableActorColliderFv_800DB450);
        R(3) = R(29) + 2244;
        BL(0x80A490A4u, hle___ct__13ActivePhysicsFv);
    }
    R(3) = R(29);
    R(11) = sp + 32;
}

/* 0x80A490C0: the profile's build (EN_SEARCH_KILLER): new daEnSearchKiller_c, its constructor inlined */
static void kl_buildSearch(GM_CTX) {
    I2_FN(0x80A490C0u);
    gptr sp = gm_frame_sp;
    R(3) = 2592;
    BL(0x80A490DCu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A490ECu, hle___ct__5dEn_cFv);
        R(4) = 0x80AF0000u;
        R(3) = R(29) + 1316;
        R(4) = KL_VTABLE;
        gm_set_u32(R(29) + FB_VTABLE, R(4));
        BL(0x80A49100u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1344, R(30));
        R(3) = R(29) + 1348;
        BL(0x80A49110u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(27, R(29) + 1412);
        R(3) = R(27);
        BL(0x80A4911Cu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = 0x80AD0000u;
        NV_R(31, 0x80330000u);
        R(3) = KL_DATA_5DC0;
        gm_set_u32(R(27) + 0, R(3));
        NV_R(31, D_803295D8);
        gm_set_u32(R(29) + 1468, R(30));
        R(3) = R(29) + 1484;
        gm_set_u32(R(29) + 1472, R(31));
        gm_set_u32(R(29) + 1476, R(30));
        gm_set_u32(R(29) + 1480, R(30));
        BL(0x80A49148u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(29) + 1472, R(3));
        R(3) = R(29) + 1528;
        gm_set_u32(R(29) + 1512, R(30));
        gm_set_u32(R(29) + 1516, R(31));
        gm_set_u32(R(29) + 1520, R(30));
        gm_set_u32(R(29) + 1524, R(30));
        BL(0x80A4916Cu, hle___ct__12mAllocator_cFv);
        R(3) = 0x80330000u;
        NV_R(27, R(29) + 1560);
        R(3) = D_80329518;
        gm_set_u32(R(29) + 1516, R(3));
        R(3) = R(27);
        gm_set_u32(R(29) + 1556, R(30));
        BL(0x80A49188u, hle___ct__Q23EGG6EffectFv);
        NV_R(31, 0x80330000u);
        NV_R(28, R(29) + 1856);
        NV_R(31, D_80329958);
        gm_set_u32(R(27) + 0, R(31));
        R(3) = R(28);
        gm_set_u32(R(27) + 276, R(30));
        gm_set_u32(R(27) + 280, R(30));
        gm_set_u8(R(27) + 284, R(30));
        gm_set_u8(R(27) + 285, R(30));
        gm_set_u32(R(27) + 288, R(30));
        gm_set_u32(R(27) + 292, R(30));
        BL(0x80A491B8u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(28) + 0, R(31));
        R(3) = R(29) + 2152;
        gm_set_u32(R(28) + 276, R(30));
        gm_set_u32(R(28) + 280, R(30));
        gm_set_u8(R(28) + 284, R(30));
        gm_set_u8(R(28) + 285, R(30));
        gm_set_u32(R(28) + 288, R(30));
        gm_set_u32(R(28) + 292, R(30));
        BL(0x80A491DCu, __ct__21RideableActorColliderFv_800DB450);
        R(3) = R(29) + 2244;
        BL(0x80A491E4u, hle___ct__13ActivePhysicsFv);
    }
    R(3) = R(29);
    R(11) = sp + 32;
}

/* 0x80A49200: the profile's build (EN_MAGNUM_KILLER): new daEnMagnumKiller_c, its constructor inlined */
static void kl_buildMagnum(GM_CTX) {
    I2_FN(0x80A49200u);
    gptr sp = gm_frame_sp;
    R(3) = 2592;
    BL(0x80A4921Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A4922Cu, hle___ct__5dEn_cFv);
        R(4) = 0x80AF0000u;
        R(3) = R(29) + 1316;
        R(4) = KL_VTABLE;
        gm_set_u32(R(29) + FB_VTABLE, R(4));
        BL(0x80A49240u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1344, R(30));
        R(3) = R(29) + 1348;
        BL(0x80A49250u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(27, R(29) + 1412);
        R(3) = R(27);
        BL(0x80A4925Cu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = 0x80AD0000u;
        NV_R(31, 0x80330000u);
        R(3) = KL_DATA_5DC0;
        gm_set_u32(R(27) + 0, R(3));
        NV_R(31, D_803295D8);
        gm_set_u32(R(29) + 1468, R(30));
        R(3) = R(29) + 1484;
        gm_set_u32(R(29) + 1472, R(31));
        gm_set_u32(R(29) + 1476, R(30));
        gm_set_u32(R(29) + 1480, R(30));
        BL(0x80A49288u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(29) + 1472, R(3));
        R(3) = R(29) + 1528;
        gm_set_u32(R(29) + 1512, R(30));
        gm_set_u32(R(29) + 1516, R(31));
        gm_set_u32(R(29) + 1520, R(30));
        gm_set_u32(R(29) + 1524, R(30));
        BL(0x80A492ACu, hle___ct__12mAllocator_cFv);
        R(3) = 0x80330000u;
        NV_R(27, R(29) + 1560);
        R(3) = D_80329518;
        gm_set_u32(R(29) + 1516, R(3));
        R(3) = R(27);
        gm_set_u32(R(29) + 1556, R(30));
        BL(0x80A492C8u, hle___ct__Q23EGG6EffectFv);
        NV_R(31, 0x80330000u);
        NV_R(28, R(29) + 1856);
        NV_R(31, D_80329958);
        gm_set_u32(R(27) + 0, R(31));
        R(3) = R(28);
        gm_set_u32(R(27) + 276, R(30));
        gm_set_u32(R(27) + 280, R(30));
        gm_set_u8(R(27) + 284, R(30));
        gm_set_u8(R(27) + 285, R(30));
        gm_set_u32(R(27) + 288, R(30));
        gm_set_u32(R(27) + 292, R(30));
        BL(0x80A492F8u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(28) + 0, R(31));
        R(3) = R(29) + 2152;
        gm_set_u32(R(28) + 276, R(30));
        gm_set_u32(R(28) + 280, R(30));
        gm_set_u8(R(28) + 284, R(30));
        gm_set_u8(R(28) + 285, R(30));
        gm_set_u32(R(28) + 288, R(30));
        gm_set_u32(R(28) + 292, R(30));
        BL(0x80A4931Cu, __ct__21RideableActorColliderFv_800DB450);
        R(3) = R(29) + 2244;
        BL(0x80A49324u, hle___ct__13ActivePhysicsFv);
    }
    R(3) = R(29);
    R(11) = sp + 32;
}

/* 0x80A49340: the profile's build (EN_SEARCH_MAGNUM_KILLER): new daEnKiller_c, its constructor inlined */
static void kl_buildSearchMagnum(GM_CTX) {
    I2_FN(0x80A49340u);
    gptr sp = gm_frame_sp;
    R(3) = 2592;
    BL(0x80A4935Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A4936Cu, hle___ct__5dEn_cFv);
        R(4) = 0x80AF0000u;
        R(3) = R(29) + 1316;
        R(4) = KL_VTABLE;
        gm_set_u32(R(29) + FB_VTABLE, R(4));
        BL(0x80A49380u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1344, R(30));
        R(3) = R(29) + 1348;
        BL(0x80A49390u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(27, R(29) + 1412);
        R(3) = R(27);
        BL(0x80A4939Cu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = 0x80AD0000u;
        NV_R(31, 0x80330000u);
        R(3) = KL_DATA_5DC0;
        gm_set_u32(R(27) + 0, R(3));
        NV_R(31, D_803295D8);
        gm_set_u32(R(29) + 1468, R(30));
        R(3) = R(29) + 1484;
        gm_set_u32(R(29) + 1472, R(31));
        gm_set_u32(R(29) + 1476, R(30));
        gm_set_u32(R(29) + 1480, R(30));
        BL(0x80A493C8u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(29) + 1472, R(3));
        R(3) = R(29) + 1528;
        gm_set_u32(R(29) + 1512, R(30));
        gm_set_u32(R(29) + 1516, R(31));
        gm_set_u32(R(29) + 1520, R(30));
        gm_set_u32(R(29) + 1524, R(30));
        BL(0x80A493ECu, hle___ct__12mAllocator_cFv);
        R(3) = 0x80330000u;
        NV_R(27, R(29) + 1560);
        R(3) = D_80329518;
        gm_set_u32(R(29) + 1516, R(3));
        R(3) = R(27);
        gm_set_u32(R(29) + 1556, R(30));
        BL(0x80A49408u, hle___ct__Q23EGG6EffectFv);
        NV_R(31, 0x80330000u);
        NV_R(28, R(29) + 1856);
        NV_R(31, D_80329958);
        gm_set_u32(R(27) + 0, R(31));
        R(3) = R(28);
        gm_set_u32(R(27) + 276, R(30));
        gm_set_u32(R(27) + 280, R(30));
        gm_set_u8(R(27) + 284, R(30));
        gm_set_u8(R(27) + 285, R(30));
        gm_set_u32(R(27) + 288, R(30));
        gm_set_u32(R(27) + 292, R(30));
        BL(0x80A49438u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(28) + 0, R(31));
        R(3) = R(29) + 2152;
        gm_set_u32(R(28) + 276, R(30));
        gm_set_u32(R(28) + 280, R(30));
        gm_set_u8(R(28) + 284, R(30));
        gm_set_u8(R(28) + 285, R(30));
        gm_set_u32(R(28) + 288, R(30));
        gm_set_u32(R(28) + 292, R(30));
        BL(0x80A4945Cu, __ct__21RideableActorColliderFv_800DB450);
        R(3) = R(29) + 2244;
        BL(0x80A49464u, hle___ct__13ActivePhysicsFv);
    }
    R(3) = R(29);
    R(11) = sp + 32;
}

/* 0x80A49480: create (vtable + 0x8) */
static void kl_create(GM_CTX) {
    I2_FN(0x80A49480u);
    gptr sp = gm_frame_sp;
    int skip_80A494F8 = 0;
    int skip_80A49508 = 0;
    int skip_80A497E8 = 0;
    int skip_80A49864 = 0;
    int skip_80A49A00 = 0;
    int skip_80A49A18 = 0;
    int skip_80A49A40 = 0;
    int skip_R0003 = 0;
    R(0) = gm_u16(R(3) + FB_PROF_NAME);
    NV_R(30, 0x80B10000u);
    NV_R(31, 0x80AD0000u);
    NV_R(28, R(3));
    cr_cmp_u(ctx, 0, R(0), 0x7Fu);
    NV_R(30, KL_BSS_7B60);
    NV_R(31, KL_RO_2270);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(0), 0x80u);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(0), 0x81u);
            if (!CR_BIT(ctx, 2)) skip_80A494F8 = 1;
            if (!skip_80A494F8) {
                R(0) = 0;
                gm_set_u32(R(3) + 2540, R(0));
                gm_set_u32(R(3) + 2548, R(0));
                skip_80A49508 = 1;
            }
        }
        if (!skip_80A494F8 && !skip_80A49508) {
            R(0) = 1;
            gm_set_u32(R(3) + 2540, R(0));
            gm_set_u32(R(3) + 2548, R(0));
            skip_80A49508 = 1;
        }
    }
    if (!skip_80A494F8 && !skip_80A49508) {
        R(4) = 0;
        R(0) = 1;
        gm_set_u32(R(3) + 2540, R(4));
        gm_set_u32(R(3) + 2548, R(0));
        skip_80A49508 = 1;
    }
    if (!skip_80A49508) {
        R(4) = 1;
        R(0) = 0;
        gm_set_u32(R(3) + 2540, R(4));
        gm_set_u32(R(3) + 2548, R(0));
    }
    R(0) = gm_u32(R(3) + 2548);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = 1;
        R(5) = 1;
        R(6) = 1;
        R(3) = R(3) + 1156;
        BL(0x80A49528u, setSomething__11freezeMgr_cFUiUiUi_800B86F0);
    } else {
        R(4) = 0;
        R(5) = 1;
        R(6) = 1;
        R(3) = R(3) + 1156;
        BL(0x80A49540u, setSomething__11freezeMgr_cFUiUiUi_800B86F0);
        R(3) = 0x80430000u;
        R(4) = gm_u32(D_80429F10);
        R(3) = gm_u16(R(4) + 328);
        R(0) = R(3) + 1;
        gm_set_u16(R(4) + 328, R(0));
        R(0) = gm_u32(R(28) + 1276);
        R(0) = R(0) | 0x10000u;
        gm_set_u32(R(28) + 1276, R(0));
    }
    R(3) = R(28);
    BL(0x80A49568u, hle_fn_3_A85D0);
    R(8) = gm_u32(R(28) + 4);
    R(0) = gm_u32(R(28) + 2548);
    LFS(0, KL_RO_2380);
    R(3) = rotl32(R(8), 20) & 0xFu;
    R(4) = gm_u32(R(28) + 1276);
    NV_R(29, R(8) & 0xFu);
    R(6) = rotl32(R(8), 12) & 0x1u;
    R(5) = rotl32(R(8), 11) & 0x1u;
    R(7) = R(4) | 0x2u;
    R(4) = R(3) + 1;
    R(3) = rotl32(R(8), 24) & 0xFu;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    gm_set_u32(R(28) + 1276, R(7));
    NV_R(27, rotl32(R(8), 28) & 0xFu);
    gm_set_u32(R(28) + 2524, R(29));
    gm_set_u32(R(28) + 2528, R(6));
    gm_set_u32(R(28) + 2532, R(5));
    gm_set_u32(R(28) + 2536, R(4));
    gm_set_u32(R(28) + 2544, R(3));
    STFS(R(28) + 2452, 0);
    STFS(R(28) + 2456, 0);
    STFS(R(28) + 2460, 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(8), 4) & 0xFu;
        CR0(ctx, R(0));
        R(3) = R(0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 1;
        }
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = 0x43300000u;
            gm_set_u32(sp + 28, R(3));
            { uint32_t ea_ = KL_RO_23C8; FU(3) = ld64(base, ea_); }
            gm_set_u32(sp + 24, R(0));
            { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
            gm_set_u32(sp + 36, R(3));
            FS(2, F(0) - F(3));
            gm_set_u32(sp + 32, R(0));
            { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
            gm_set_u32(sp + 44, R(3));
            FS(1, F(0) - F(3));
            gm_set_u32(sp + 40, R(0));
            { uint32_t ea_ = sp + 40; FU(0) = ld64(base, ea_); }
            STFS(R(28) + AC_SCALE_X, 2);
            FS(0, F(0) - F(3));
            STFS(R(28) + AC_SCALE_Y, 1);
            STFS(R(28) + AC_SCALE_Z, 0);
        } else {
            LFS(0, KL_RO_2384);
            STFS(R(28) + AC_SCALE_X, 0);
            STFS(R(28) + AC_SCALE_Y, 0);
            STFS(R(28) + AC_SCALE_Z, 0);
        }
        R(4) = R(28);
        R(3) = R(28) + 328;
        R(5) = KL_RO_22E8;
        BL(0x80A49644u, hle_ActivePhysics_InitWithStruct);
        R(3) = R(28) + 328;
        BL(0x80A4964Cu, hle_ActivePhysics_AddToList);
        R(3) = KL_RO_22C8;
        LFS(3, KL_RO_22C8);
        LFS(2, KL_RO_22CC);
        R(0) = 0;
        LFS(0, KL_RO_22D4);
        LFS(1, KL_RO_22D0);
        STFS(R(28) + 800, 3);
        STFS(R(28) + 804, 2);
        STFS(R(28) + 792, 1);
        STFS(R(28) + 796, 0);
        gm_set_u8(R(28) + 877, R(0));
    } else {
        LFS(0, KL_RO_2384);
        R(4) = R(28);
        STFS(R(28) + AC_SCALE_X, 0);
        R(3) = R(28) + 328;
        R(5) = KL_RO_230C;
        STFS(R(28) + AC_SCALE_Y, 0);
        STFS(R(28) + AC_SCALE_Z, 0);
        BL(0x80A4969Cu, hle_ActivePhysics_InitWithStruct);
        R(0) = gm_u32(R(28) + 2540);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(28) + 328;
            BL(0x80A496B0u, hle_ActivePhysics_AddToList);
        }
        R(3) = KL_RO_22B8;
        LFS(3, KL_RO_22B8);
        LFS(2, KL_RO_22BC);
        R(0) = 256;
        LFS(0, KL_RO_22C4);
        LFS(1, KL_RO_22C0);
        STFS(R(28) + 800, 3);
        STFS(R(28) + 804, 2);
        STFS(R(28) + 792, 1);
        STFS(R(28) + 796, 0);
        gm_set_u16(R(28) + 2578, R(0));
    }
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(29), 0x2u);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(29), 0x1u);
            if (!CR_BIT(ctx, 2)) skip_80A497E8 = 1;
            if (!skip_80A497E8) {
                R(0) = -1;
                gm_set_u32(R(28) + 2504, R(0));
                R(3) = R(28);
                BL(0x80A4979Cu, hle_fn_3_A9540);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) skip_R0003 = 1;
                if (!skip_R0003) {
                    R(0) = gm_u8(R(28) + 840);
                    R(3) = KL_RO_22D8;
                    LFS(2, KL_RO_22DC);
                    R(4) = KL_RO_22A0;
                    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                    LFS(3, KL_RO_22D8);
                    R(0) = (uint32_t)gm_s16(R(4) + R(0));
                    LFS(0, KL_RO_22E4);
                    LFS(1, KL_RO_22E0);
                    gm_set_u16(R(28) + AC_ANGLE_Y, R(0));
                    STFS(R(28) + 800, 3);
                    STFS(R(28) + 804, 2);
                    STFS(R(28) + 792, 1);
                    STFS(R(28) + 796, 0);
                    skip_80A49864 = 1;
                }
            }
        }
    }
    if (!skip_80A497E8 && !skip_80A49864 && !skip_R0003) {
        cr_cmp_u(ctx, 0, R(29), 0x2u);
        if (CR_BIT(ctx, 2)) {
            gm_set_u8(R(28) + 840, R(27));
        } else {
            R(3) = R(28);
            R(4) = R(28) + 172;
            BL(0x80A49708u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
            gm_set_u8(R(28) + 840, R(3));
        }
        R(4) = gm_u8(R(28) + 840);
        R(5) = KL_RO_22A8;
        R(0) = gm_u32(R(28) + 2548);
        R(3) = KL_RO_22A0;
        R(6) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        R(4) = rotl32(R(4), 1) & 0xFFFFFFFEu;
        LFS(1, KL_RO_2380);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        LFS(2, R(5) + R(6));
        LFS(0, KL_RO_2388);
        R(0) = (uint32_t)gm_s16(R(3) + R(4));
        STFS(R(28) + AC_SPEED_X, 2);
        STFS(R(28) + AC_SPEED_Y, 1);
        STFS(R(28) + AC_SPEED_Z, 1);
        STFS(R(28) + 244, 2);
        STFS(R(28) + 248, 0);
        STFS(R(28) + 252, 1);
        gm_set_u16(R(28) + AC_ANGLE_Y, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = 8;
            R(0) = 14;
            gm_set_u16(R(28) + 2568, R(3));
            gm_set_u16(R(28) + 2560, R(0));
            gm_set_u16(R(28) + 2566, R(3));
            skip_80A49864 = 1;
        }
        if (!skip_80A49864) {
            R(3) = 74;
            R(0) = 64;
            gm_set_u16(R(28) + 2568, R(3));
            gm_set_u16(R(28) + 2566, R(0));
            skip_80A49864 = 1;
        }
    }
    if (!skip_80A497E8 && !skip_80A49864) {
        R(3) = 2;
        R(11) = sp + 80;
        return;
    }
    if (!skip_80A49864) {
        cr_cmp_u(ctx, 0, R(29), 0xBu);
        if (CR_BIT(ctx, 0)) {
            R(0) = R(29) - 3;
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            if (!CR_BIT(ctx, 1)) {
                gm_set_u8(R(28) + 840, R(0));
            }
            R(6) = rotl32(R(29), 2) & 0xFFFFFFFCu;
            R(5) = KL_RO_2350;
            R(4) = KL_RO_2330;
            R(3) = KL_RO_2370;
            LFS(1, KL_RO_2380);
            R(0) = rotl32(R(29), 1) & 0xFFFFFFFEu;
            R(3) = R(3) + R(0);
            R(5) = R(5) + R(6);
            LFS(3, R(5) - 12);
            R(4) = R(4) + R(6);
            LFS(2, R(4) - 12);
            R(4) = -16384;
            R(3) = (uint32_t)gm_s16(R(3) - 6);
            R(0) = 0;
            LFS(0, R(28) + AC_SCALE_Y);
            STFS(R(28) + AC_SPEED_X, 2);
            STFS(R(28) + AC_SPEED_Y, 3);
            STFS(R(28) + AC_SPEED_Z, 1);
            STFS(R(28) + 244, 2);
            STFS(R(28) + 248, 3);
            STFS(R(28) + 252, 1);
            gm_set_u16(R(28) + AC_ANGLE_Y, R(4));
            gm_set_u16(R(28) + AC_ANGLE_X, R(3));
            gm_set_u16(R(28) + 2568, R(0));
            STFS(R(28) + AC_SCALE_Z, 0);
        }
    }
    R(0) = gm_u32(R(28) + 2548);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(28) + 2540);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (!CR_BIT(ctx, 2)) skip_80A49A00 = 1;
        if (!skip_80A49A00) {
            R(12) = gm_u32(R(28) + FB_VTABLE);
            R(3) = R(28);
            R(4) = KL_BSS_7BF0;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A499FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            skip_80A49A18 = 1;
        }
    }
    if (!skip_80A49A00 && !skip_80A49A18) {
        R(0) = gm_u32(R(28) + 2540);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(28) + FB_VTABLE);
            R(3) = R(28);
            R(4) = KL_BSS_7C30;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A49894u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(12) = gm_u32(R(28) + FB_VTABLE);
            R(3) = R(28);
            R(4) = KL_BSS_7B70;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A498B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = R(28);
        BL(0x80A498B8u, hle_fn_3_A8860);
        R(4) = R(28);
        R(3) = R(28) + 2244;
        R(5) = KL_RO_22E8;
        BL(0x80A498C8u, hle_ActivePhysics_InitWithStruct);
        R(0) = 2;
        gm_set_u8(R(28) + 2402, R(0));
        R(0) = gm_u8(R(28) + 840);
        R(3) = 0x80430000u;
        R(4) = gm_u8(D_80429D28);
        R(3) = 1;
        LFS(7, KL_RO_2380);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        LFS(1, KL_RO_238C);
        LFS(0, KL_RO_2390);
        gm_set_u8(R(28) + 2404, R(4));
        STFS(R(28) + 2412, 7);
        STFS(R(28) + 2416, 1);
        STFS(R(28) + 2420, 0);
        gm_set_u16(R(28) + 2572, R(3));
        if (!CR_BIT(ctx, 2)) {
            LFS(6, KL_RO_2394);
            LFS(5, KL_RO_2398);
            LFS(4, KL_RO_239C);
            LFS(3, KL_RO_23A0);
            LFS(2, KL_RO_23A4);
            LFS(1, KL_RO_23A8);
            LFS(0, KL_RO_23AC);
            STFS(R(28) + 2408, 6);
            STFS(R(28) + 2272, 5);
            STFS(R(28) + 2276, 7);
            STFS(R(28) + 2280, 4);
            STFS(R(28) + 2284, 7);
            STFS(sp + 8, 3);
            STFS(sp + 12, 2);
            STFS(sp + 16, 1);
            STFS(sp + 20, 0);
        } else {
            LFS(6, KL_RO_23B0);
            LFS(5, KL_RO_23B4);
            LFS(4, KL_RO_239C);
            LFS(3, KL_RO_23A8);
            LFS(2, KL_RO_23AC);
            LFS(1, KL_RO_23A0);
            LFS(0, KL_RO_23A4);
            STFS(R(28) + 2408, 6);
            STFS(R(28) + 2272, 5);
            STFS(R(28) + 2276, 7);
            STFS(R(28) + 2280, 4);
            STFS(R(28) + 2284, 7);
            STFS(sp + 8, 3);
            STFS(sp + 12, 2);
            STFS(sp + 16, 1);
            STFS(sp + 20, 0);
        }
        LFS(3, R(28) + 2408);
        R(3) = R(28) + 2244;
        LFS(2, R(28) + 2412);
        LFS(1, R(28) + 2416);
        LFS(0, R(28) + 2420);
        LFS(7, sp + 20);
        LFS(6, sp + 16);
        LFS(5, sp + 12);
        LFS(4, sp + 8);
        STFS(R(28) + 356, 3);
        STFS(R(28) + 360, 2);
        STFS(R(28) + 364, 1);
        STFS(R(28) + 368, 0);
        STFS(R(28) + 2308, 4);
        STFS(R(28) + 2312, 5);
        STFS(R(28) + 2316, 6);
        STFS(R(28) + 2320, 7);
        BL(0x80A499D4u, hle_ActivePhysics_AddToList);
        skip_80A49A40 = 1;
    }
    if (!skip_80A49A18 && !skip_80A49A40) {
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(3) = R(28);
        R(4) = KL_BSS_7BB0;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A49A18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    if (!skip_80A49A40) {
        R(0) = gm_u8(R(28) + 840);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(0, KL_RO_23B8);
            STFS(R(28) + 356, 0);
        } else {
            LFS(0, KL_RO_23BC);
            STFS(R(28) + 356, 0);
        }
        LFS(0, KL_RO_23C0);
        STFS(R(28) + 364, 0);
    }
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A49A54u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
    R(11) = sp + 80;
}

/* 0x80A49A70: execute (vtable + 0x20) */
static void kl_execute(GM_CTX) {
    I2_FN(0x80A49A70u);
    NV_R(31, R(3));
    BL(0x80A49A88u, hle_fn_3_A6ED0);
    R(3) = gm_u16(R(31) + 2568);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(3) - 1;
        gm_set_u16(R(31) + 2568, R(0));
    }
    R(3) = gm_u16(R(31) + 2566);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(3) - 1;
        gm_set_u16(R(31) + 2566, R(0));
    }
    R(3) = gm_u16(R(31) + 2570);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(3) - 1;
        gm_set_u16(R(31) + 2570, R(0));
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A49AD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80A49AE4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = gm_u32(R(31) + 2508);
    R(0) = 0;
    gm_set_u32(R(31) + 2512, R(3));
    R(3) = 1;
    gm_set_u32(R(31) + 2508, R(0));
}

/* 0x80A49B10: draw (vtable + 0x2C) */
static void kl_draw(GM_CTX) {
    I2_FN(0x80A49B10u);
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
    BL(0x80A49B64u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80A49B78u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 22);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A49B8Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 20);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A49BA0u, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A49BB4u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80A49BC0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 220;
    BL(0x80A49BCCu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80A49BD8u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A49BECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A49C10: doDelete (vtable + 0x14) */
static void kl_doDelete(GM_CTX) {
    I2_FN(0x80A49C10u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2548);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        R(5) = gm_u32(D_80429F10);
        R(4) = gm_u16(R(5) + 328);
        R(0) = R(4) - 1;
        gm_set_u16(R(5) + 328, R(0));
    }
    R(0) = gm_u32(R(3) + 2524);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(3) + 2504);
        cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
        if (!CR_BIT(ctx, 2)) {
            R(3) = 0x80430000u;
            R(3) = gm_u32(D_80429F10);
            BL(0x80A49C68u, fn_800A7D80);
        }
    }
    R(0) = gm_u16(R(31) + 2572);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31) + 2152;
        BL(0x80A49C7Cu, fn_800DAED0);
        R(3) = R(31) + 2244;
        BL(0x80A49C84u, hle_removeFromList__13ActivePhysicsFv);
    }
    R(3) = 1;
}

/* 0x80A49CA0: (by use) referenced from 0x8078DDC4 (a callback); calls fn_80064AF0, PSMTXTrans, applyRotationY, applyRotationX, applyRotationZ, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf .. */
static void kl_callback_9CA0(GM_CTX) {
    I2_FN(0x80A49CA0u);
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
    BL(0x80A49CF4u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80A49D08u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 22);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A49D1Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 20);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A49D30u, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A49D44u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80A49D50u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 220;
    BL(0x80A49D5Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80A49D68u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(31) + 1348;
    R(5) = sp + 40;
    R(4) = 0;
    BL(0x80A49D78u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(2, sp + 84);
    LFS(1, sp + 68);
    LFS(0, sp + 52);
    STFS(R(31) + 2452, 0);
    STFS(R(31) + 2456, 1);
    STFS(R(31) + 2460, 2);
}

/* 0x80A49DB0: Normal_VsPlHitCheck (vtable + 0xF8) */
static void kl_Normal_VsPlHitCheck(GM_CTX) {
    I2_FN(0x80A49DB0u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    NV_R(28, KL_BSS_7B60);
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A49DF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = KL_BSS_7B70;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A49E08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A49E2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = KL_BSS_7BB0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A49E40u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(29) + 916);
            R(3) = R(29) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A49E64u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = KL_BSS_7BF0;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A49E78u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(29) + 916);
                R(3) = R(29) + 916;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A49E9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = KL_BSS_7C30;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A49EB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    return;
                }
            }
        }
    }
    R(0) = gm_u32(R(29) + 2548);
    NV_R(28, gm_u32(R(31) + 4));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(28) + 908);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(28);
            BL(0x80A49EE4u, hle_fn_80056BD0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(28);
                R(4) = 55;
                BL(0x80A49EF8u, hle_testFlag__10daPlBase_cFi);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(28) + FB_VTABLE);
                    R(3) = R(28);
                    R(4) = R(29);
                    R(5) = 0;
                    R(12) = gm_u32(R(12) + 1012);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A49F1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    return;
                }
            }
        }
    }
    R(0) = R(29) + 328;
    cr_cmp_u(ctx, 0, R(30), R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(29);
        R(4) = R(30);
        R(5) = R(31);
        R(6) = 0;
        BL(0x80A49F40u, hle_usedForDeterminingStatePress_or_playerCollision);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
            if (CR_BIT(ctx, 2)) {
                return;
            }
            R(4) = gm_u32(R(31) + 4);
            R(3) = R(29);
            BL(0x80A49F5Cu, hle_fn_3_A7B60);
            return;
            return;
        }
    }
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(3) = R(28);
    R(4) = R(29);
    R(5) = 0;
    R(12) = gm_u32(R(12) + 1012);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A49F80u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(29) + 2548);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = 24;
            gm_set_u16(R(29) + 2570, R(0));
            R(3) = R(29) + 2152;
            BL(0x80A49FA4u, fn_800DAED0);
        }
    }
}

/* 0x80A49FD0: Normal_VsYoshiHitCheck (vtable + 0xFC) */
static void kl_Normal_VsYoshiHitCheck(GM_CTX) {
    hle_fn_3_A6FE0(ctx, base); return;
}

/* 0x80A49FE0: Normal_VsEnHitCheck (vtable + 0xF4) */
static void kl_Normal_VsEnHitCheck(GM_CTX) {
    I2_FN(0x80A49FE0u);
    gptr sp = gm_frame_sp;
    int skip_80A4A0C0 = 0;
    int skip_80A4A0D8 = 0;
    int skip_80A4A13C = 0;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2548);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(5) = gm_u32(R(5) + 4);
        R(7) = gm_u32(R(4) + 4);
        R(6) = gm_u16(R(5) + FB_PROF_NAME);
        R(0) = gm_u16(R(7) + FB_PROF_NAME);
        cr_cmp_u(ctx, 0, R(6), 0x7Fu);
        LFS(2, R(4) + 108);
        LFS(3, R(4) + 140);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(0), 0x80u);
            if (!CR_BIT(ctx, 2)) skip_80A4A13C = 1;
            if (!skip_80A4A13C) {
                cr_cmp_u(ctx, 0, R(6), 0x80u);
                if (!CR_BIT(ctx, 2)) skip_80A4A13C = 1;
                if (!skip_80A4A13C) {
                    FU(1) = FU(2) & ~0x8000000000000000ull;
                    R(3) = 0x80AD0000u;
                    LFS(0, KL_RO_2384);
                    F(1) = frsp(F(1));
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (!CR_BIT(ctx, 0)) skip_80A4A0C0 = 1;
                    if (!skip_80A4A0C0) {
                        LFS(0, R(7) + AC_POS_X);
                        FS(0, F(0) + F(2));
                        STFS(R(7) + AC_POS_X, 0);
                        skip_80A4A0D8 = 1;
                    }
                }
            }
        }
        if (!skip_80A4A0C0 && !skip_80A4A0D8 && !skip_80A4A13C) {
            FU(1) = FU(3) & ~0x8000000000000000ull;
            R(3) = 0x80AD0000u;
            LFS(0, KL_RO_2384);
            F(1) = frsp(F(1));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                LFS(0, R(7) + AC_POS_Y);
                FS(0, F(0) + F(3));
                STFS(R(7) + AC_POS_Y, 0);
            } else {
                R(3) = 0x80AD0000u;
                LFS(0, R(7) + AC_POS_Y);
                LFS(1, KL_RO_23D0);
                FS(1, F(1) * F(3));
                FS(0, F(0) + F(1));
                STFS(R(7) + AC_POS_Y, 0);
            }
            R(0) = 1;
            gm_set_u32(R(7) + 2508, R(0));
            R(0) = gm_u32(R(7) + 2520);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                return;
            }
            R(3) = R(31);
            R(4) = R(7);
            BL(0x80A4A084u, hle_fn_3_A7590);
            return;
        }
        if (!skip_80A4A0D8 && !skip_80A4A13C) {
            R(3) = 0x80AD0000u;
            LFS(0, R(7) + AC_POS_X);
            LFS(1, KL_RO_23D0);
            FS(1, F(1) * F(2));
            FS(0, F(0) + F(1));
            STFS(R(7) + AC_POS_X, 0);
        }
        if (!skip_80A4A13C) {
            FU(1) = FU(3) & ~0x8000000000000000ull;
            R(3) = 0x80AD0000u;
            LFS(0, KL_RO_2384);
            F(1) = frsp(F(1));
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                LFS(0, R(7) + AC_POS_Y);
                FS(0, F(0) + F(3));
                STFS(R(7) + AC_POS_Y, 0);
            } else {
                R(3) = 0x80AD0000u;
                LFS(0, R(7) + AC_POS_Y);
                LFS(1, KL_RO_23D0);
                FS(1, F(1) * F(3));
                FS(0, F(0) + F(1));
                STFS(R(7) + AC_POS_Y, 0);
            }
            R(0) = 1;
            gm_set_u32(R(7) + 2508, R(0));
            R(0) = gm_u32(R(7) + 2520);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                return;
            }
            R(3) = R(31);
            R(4) = R(7);
            BL(0x80A4A138u, hle_fn_3_A7590);
            return;
        }
        cr_cmp_u(ctx, 0, R(6), 0x81u);
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u8(R(3) + 840);
            R(0) = gm_u8(R(5) + 840);
            cr_cmp_u(ctx, 0, R(3), R(0));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0x80430000u;
                R(3) = sp + 16;
                NV_R(30, gm_u32(D_80429D5C));
                R(4) = R(31) + 172;
                BL(0x80A4A168u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(30);
                R(5) = sp + 16;
                R(4) = 448;
                R(6) = 0;
                BL(0x80A4A17Cu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
                R(3) = R(31);
                BL(0x80A4A184u, hle_fn_3_A7AA0);
            }
        } else {
            cr_cmp_u(ctx, 0, R(6), 0x82u);
            if (CR_BIT(ctx, 2)) {
                R(4) = 0x80430000u;
                R(3) = sp + 8;
                NV_R(30, gm_u32(D_80429D5C));
                R(4) = R(31) + 172;
                BL(0x80A4A1A4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(30);
                R(5) = sp + 8;
                R(4) = 448;
                R(6) = 0;
                BL(0x80A4A1B8u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
                R(3) = R(31);
                BL(0x80A4A1C0u, hle_fn_3_A7AA0);
            }
        }
    }
}

/* 0x80A4A1E0: vf254 (vtable + 0x254) (dEn_c's slot: _vf254) */
static void kl_vf254(GM_CTX) {
    I2_FN(0x80A4A1E0u);
    R(5) = 0x80AD0000u;
    R(3) = 0x80430000u;
    R(6) = 2;
    LFS(1, KL_RO_23D4);
    R(5) = 0x80AD0000u;
    LFS(0, D_8042A310);
    R(3) = R(4);
    R(12) = gm_u32(R(4) + FB_VTABLE);
    FS(1, F(1) + F(0));
    LFS(0, KL_RO_23D8);
    R(12) = gm_u32(R(12) + 1024);
    R(5) = 0;
    LFS(2, R(4) + 268);
    R(4) = 1;
    FS(1, F(1) * F(0));
    ctx->ctr = R(12);
    { ctx->lr = 0x80A4A230u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    R(0) = 1;
    R(3) = gm_u32(D_80429F10);
    gm_set_u32(R(3) + 312, R(0));
}

/* 0x80A4A250: addScoreWhenHit (vtable + 0x250) (dEn_c's slot: addScoreWhenHit) */
static void kl_addScoreWhenHit(GM_CTX) {
    I2_FN(0x80A4A250u);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 1117);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(4);
        R(4) = 0x80430000u;
        R(12) = gm_u32(R(3) + FB_VTABLE);
        NV_R(31, gm_u32(D_8042A050));
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A4A290u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(4) = 0x80430000u;
        R(3) = 0x80430000u;
        LFS(1, D_8042CC88);
        LFS(2, D_8042CC8C);
        R(3) = R(31);
        R(4) = R(30);
        R(6) = (uint32_t)(int8_t)R(0);
        R(5) = 1;
        BL(0x80A4A2B8u, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
    } else {
        BL(0x80A4A2C0u, hle_addScoreWhenHit__5dEn_cFPv);
    }
}

/* 0x80A4A2E0: vf278 (vtable + 0x278) (dEn_c's slot: _vf278) */
static void kl_vf278(GM_CTX) {
    hle__vf260__5dEn_cFPv(ctx, base); return;
}

/* 0x80A4A2F0: killedByLevelClear (vtable + 0xB0) (dEn_c's slot: killedByLevelClear) */
static void kl_killedByLevelClear(GM_CTX) {
    I2_FN(0x80A4A2F0u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(3) + 2548);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = R(3);
        R(3) = sp + 20;
        BL(0x80A4A314u, hle_Actor_GetVec3WithValuesAdded);
        R(4) = 0x80AD0000u;
        R(3) = 0x80AF0000u;
        LFS(0, KL_RO_23DC);
        R(3) = KL_DATA_6640;
        STFS(sp + 8, 0);
        R(5) = sp + 20;
        R(7) = sp + 8;
        R(4) = 0;
        STFS(sp + 12, 0);
        R(6) = 0;
        STFS(sp + 16, 0);
        BL(0x80A4A344u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    } else {
        BL(0x80A4A34Cu, killedByLevelClear__13dStageActor_cFv_80065660);
    }
}

/* 0x80A4A360: (by use) no calls */
static void kl_fA360(GM_CTX) {
    GM_FN(0x80A4A360u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(0) = 2;
    gm_set_u32(R(4) + 2520, R(0));
    R(0) = 1;
    gm_set_u32(R(5) + 2520, R(0));
    LFS(3, R(5) + AC_POS_Z);
    LFS(0, R(4) + AC_POS_Z);
    LFS(1, R(4) + AC_POS_Y);
    LFS(4, R(5) + AC_POS_Y);
    FS(6, F(0) - F(3));
    LFS(2, R(4) + AC_POS_X);
    LFS(5, R(5) + AC_POS_X);
    FS(7, F(1) - F(4));
    STFS(sp + 32, 2);
    FS(8, F(2) - F(5));
    cr_fcmp(ctx, 0, F(2), F(5));
    STFS(sp + 36, 1);
    STFS(sp + 40, 0);
    STFS(sp + 20, 5);
    STFS(sp + 24, 4);
    STFS(sp + 28, 3);
    STFS(sp + 8, 8);
    STFS(sp + 12, 7);
    STFS(sp + 16, 6);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        FU(1) = FU(8) & ~0x8000000000000000ull;
        R(3) = 0x80AD0000u;
        LFS(0, KL_RO_23E0);
        F(1) = frsp(F(1));
        FS(0, F(0) * F(1));
        FS(0, F(5) + F(0));
        STFS(R(4) + 2476, 0);
    } else {
        FU(1) = FU(8) & ~0x8000000000000000ull;
        R(3) = 0x80AD0000u;
        LFS(0, KL_RO_23E0);
        F(1) = frsp(F(1));
        FS(0, F(0) * F(1));
        FS(0, F(2) + F(0));
        STFS(R(4) + 2476, 0);
    }
    LFS(2, sp + 36);
    LFS(1, sp + 24);
    cr_fcmp(ctx, 0, F(2), F(1));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        LFS(2, sp + 12);
        R(3) = 0x80AD0000u;
        LFS(0, KL_RO_23E0);
        FU(2) = FU(2) & ~0x8000000000000000ull;
        F(2) = frsp(F(2));
        FS(0, F(0) * F(2));
        FS(0, F(1) + F(0));
        STFS(R(4) + 2480, 0);
    } else {
        LFS(1, sp + 12);
        R(3) = 0x80AD0000u;
        LFS(0, KL_RO_23E0);
        FU(1) = FU(1) & ~0x8000000000000000ull;
        F(1) = frsp(F(1));
        FS(0, F(0) * F(1));
        FS(0, F(2) + F(0));
        STFS(R(4) + 2480, 0);
    }
}

/* 0x80A4A470: vf8C (vtable + 0x8C) (dEn_c's slot: _vf8C) */
static void kl_vf8C(GM_CTX) {
    I2_FN(0x80A4A470u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x80A4A490u, _vfA4__13dStageActor_cFPv_80065970);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A4A4A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    R(7) = 16;
    R(0) = (uint32_t)(int8_t)R(0);
    R(5) = KL_RO_22A8;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(4) = KL_RO_22A0;
    R(6) = R(30) + R(0);
    R(3) = R(30);
    gm_set_u16(R(6) + 1284, R(7));
    R(0) = gm_u8(R(31) + 840);
    gm_set_u8(R(30) + 840, R(0));
    R(6) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    LFS(0, R(5) + R(6));
    R(0) = (uint32_t)gm_s16(R(4) + R(0));
    STFS(R(30) + AC_SPEED_X, 0);
    STFS(R(30) + 244, 0);
    gm_set_u16(R(30) + AC_ANGLE_Y, R(0));
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A4A504u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(4) = 0x80B10000u;
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = KL_BSS_7CEC;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A4A520u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A4A540: CreateIceActors (vtable + 0x22C) (dEn_c's slot: CreateIceActors) */
static void kl_CreateIceActors(GM_CTX) {
    I2_FN(0x80A4A540u);
    gptr sp = gm_frame_sp;
    R(6) = KL_RO_2270;
    R(0) = gm_u32(R(3) + 2548);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 840);
        R(4) = KL_RO_23E8;
        LFS(1, KL_RO_23F4);
        R(7) = 2;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(5, R(3) + AC_POS_Z);
        LFS(4, R(3) + AC_POS_Y);
        LFS(0, KL_RO_23F0);
        LFS(3, R(3) + AC_POS_X);
        FS(4, F(4) - F(0));
        LFS(2, R(4) + R(0));
        LFS(0, KL_RO_23F8);
        FS(2, F(3) + F(2));
        STFS(sp + 36, 4);
        STFS(sp + 32, 2);
        STFS(sp + 40, 5);
        STFS(sp + 20, 1);
        STFS(sp + 24, 1);
        STFS(sp + 28, 0);
    } else {
        LFS(1, R(3) + AC_POS_Y);
        R(7) = 5;
        LFS(0, KL_RO_23FC);
        LFS(5, R(3) + AC_POS_Z);
        FS(4, F(1) - F(0));
        LFS(3, R(3) + AC_POS_X);
        LFS(2, KL_RO_2384);
        LFS(1, KL_RO_2400);
        LFS(0, KL_RO_2404);
        STFS(sp + 32, 3);
        STFS(sp + 36, 4);
        STFS(sp + 40, 5);
        STFS(sp + 20, 2);
        STFS(sp + 24, 1);
        STFS(sp + 28, 0);
    }
    R(0) = 0;
    gm_set_u32(sp + 48, R(0));
    LFS(3, sp + 32);
    R(4) = sp + 44;
    LFS(6, sp + 28);
    R(5) = 1;
    gm_set_u32(sp + 68, R(0));
    R(3) = R(3) + 1156;
    LFS(5, sp + 24);
    gm_set_u32(sp + 64, R(0));
    LFS(4, sp + 20);
    gm_set_u32(sp + 60, R(0));
    LFS(1, sp + 40);
    gm_set_u32(sp + 56, R(0));
    LFS(2, sp + 36);
    gm_set_u32(sp + 52, R(0));
    LFS(0, KL_RO_2380);
    gm_set_u32(sp + 72, R(0));
    gm_set_u32(sp + 76, R(0));
    gm_set_u32(sp + 80, R(0));
    gm_set_u32(sp + 84, R(0));
    gm_set_u32(sp + 88, R(0));
    gm_set_u32(sp + 92, R(0));
    gm_set_u32(sp + 96, R(0));
    gm_set_u32(sp + 100, R(0));
    gm_set_u32(sp + 44, R(7));
    STFS(sp + 48, 3);
    STFS(sp + 52, 2);
    STFS(sp + 56, 1);
    STFS(sp + 8, 4);
    STFS(sp + 12, 5);
    STFS(sp + 16, 6);
    STFS(sp + 60, 4);
    STFS(sp + 64, 5);
    STFS(sp + 68, 6);
    STFS(sp + 72, 0);
    STFS(sp + 76, 0);
    STFS(sp + 80, 0);
    STFS(sp + 84, 0);
    STFS(sp + 88, 0);
    STFS(sp + 92, 0);
    STFS(sp + 96, 0);
    STFS(sp + 100, 0);
    BL(0x80A4A6A0u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    R(4) = 0x809B0000u;
    NV_R(31, R(3));
    R(3) = sp + 44;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x80A4A6BCu, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x80A4A6E0: vf230 (vtable + 0x230) (dEn_c's slot: _vf230) */
static void kl_vf230(GM_CTX) {
    I2_FN(0x80A4A6E0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2548);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 2540);
        R(4) = 0;
        gm_set_u16(R(3) + AC_ANGLE_X, R(4));
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        gm_set_u16(R(3) + AC_ANGLE_Z, R(4));
        gm_set_u32(R(3) + 2516, R(4));
        if (CR_BIT(ctx, 2)) {
            R(4) = 0x80AD0000u;
            R(3) = R(3) + 1472;
            LFS(1, KL_RO_2380);
            R(4) = 0;
            BL(0x80A4A730u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
        }
        R(0) = gm_u32(R(31) + 2492);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(5) = gm_u8(R(31) + 840);
            cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Y);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 1)) {
                    R(5) = R(5) ^ 0x1u;
                }
            } else {
                R(0) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Y);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 0)) {
                    R(5) = R(5) ^ 0x1u;
                }
            }
            R(3) = 0x80AD0000u;
            R(0) = 0;
            R(4) = rotl32(R(5), 1) & 0x1FEu;
            gm_set_u8(R(31) + 840, R(5));
            R(3) = KL_RO_22A0;
            R(3) = (uint32_t)gm_s16(R(3) + R(4));
            gm_set_u16(R(31) + AC_ANGLE_Y, R(3));
            gm_set_u32(R(31) + 2492, R(0));
        }
    } else {
        R(0) = gm_u32(R(3) + 2540);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 2)) {
            R(4) = 0x80AD0000u;
            R(3) = R(3) + 1516;
            LFS(1, KL_RO_2380);
            R(4) = 0;
            BL(0x80A4A7B0u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
        }
    }
}

/* 0x80A4A7D0: removeMyActivePhysics (vtable + 0x98) (dEn_c's slot: removeMyActivePhysics) */
static void kl_removeMyActivePhysics(GM_CTX) {
    I2_FN(0x80A4A7D0u);
    NV_R(31, R(3));
    R(3) = R(3) + 328;
    BL(0x80A4A7ECu, hle_removeFromList__13ActivePhysicsFv);
    R(0) = gm_u16(R(31) + 2572);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31) + 2152;
        BL(0x80A4A800u, fn_800DAED0);
        R(3) = R(31) + 2244;
        BL(0x80A4A808u, hle_removeFromList__13ActivePhysicsFv);
    }
}

/* 0x80A4A820: addMyActivePhysics (vtable + 0x9C) (dEn_c's slot: addMyActivePhysics) */
static void kl_addMyActivePhysics(GM_CTX) {
    I2_FN(0x80A4A820u);
    NV_R(31, R(3));
    R(3) = R(3) + 328;
    BL(0x80A4A83Cu, hle_ActivePhysics_AddToList);
    R(0) = gm_u16(R(31) + 2572);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31) + 2152;
        BL(0x80A4A850u, addToList__13BasicColliderFv_800DAE80);
        R(3) = R(31) + 2244;
        BL(0x80A4A858u, hle_ActivePhysics_AddToList);
    }
}

/* 0x80A4A870: (by use) no calls */
static void kl_fA870(GM_CTX) {
    GM_FN(0x80A4A870u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(11) = 1;
    R(10) = 0x80AD0000u;
    LFS(0, R(3) + AC_SPEED_X);
    R(10) = KL_RO_2408;
    R(0) = gm_u8(R(3) + 840);
    FU(3) = FU(0) ^ 0x8000000000000000ull;
    R(7) = gm_u32(KL_RO_2418);
    R(4) = R(0) ^ 0x1u;
    R(9) = gm_u32(KL_RO_2410);
    gm_set_u32(sp + 16, R(9));
    R(8) = gm_u32(KL_RO_2414);
    R(6) = gm_u32(KL_RO_241C);
    F(4) = frsp(F(3));
    R(5) = gm_u32(KL_RO_2420);
    R(0) = gm_u32(KL_RO_2424);
    gm_set_u32(sp + 36, R(0));
    R(9) = gm_u32(KL_RO_2408);
    gm_set_u32(sp + 20, R(8));
    R(0) = gm_u32(KL_RO_240C);
    gm_set_u32(sp + 8, R(9));
    LFS(2, R(3) + AC_SPEED_Y);
    gm_set_u32(sp + 12, R(0));
    LFS(1, sp + 16);
    LFS(0, sp + 20);
    R(0) = gm_u8(sp + 37);
    gm_set_u32(R(3) + 2500, R(11));
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    STFS(sp + 8, 3);
    STFS(sp + 12, 2);
    gm_set_u8(sp + 36, R(4));
    gm_set_u8(R(3) + 1074, R(11));
    STFS(R(3) + 1044, 4);
    STFS(R(3) + 1048, 2);
    STFS(R(3) + 1052, 1);
    STFS(R(3) + 1056, 0);
    gm_set_u32(R(3) + 1060, R(7));
    gm_set_u32(R(3) + 1064, R(6));
    gm_set_u32(R(3) + 1068, R(5));
    gm_set_u8(R(3) + 1072, R(4));
    gm_set_u8(R(3) + 1073, R(0));
}

/* 0x80A4A930: (by use) 1 virtual / pointer call */
static void kl_fA930(GM_CTX) {
    I2_FN(0x80A4A930u);
    gptr sp = gm_frame_sp;
    R(0) = 0;
    NV_R(31, R(3));
    gm_set_u32(R(3) + 2500, R(0));
    R(3) = R(4);
    R(12) = gm_u32(R(4) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A4A960u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(9) = 0x80AD0000u;
    R(10) = gm_u8(R(3) + 0);
    R(9) = KL_RO_2428;
    LFS(3, R(31) + AC_SPEED_X);
    R(4) = gm_u32(KL_RO_2430);
    R(0) = 1;
    gm_set_u32(sp + 16, R(4));
    R(3) = gm_u32(KL_RO_2434);
    gm_set_u32(sp + 20, R(3));
    R(7) = gm_u32(KL_RO_2438);
    R(6) = gm_u32(KL_RO_243C);
    R(5) = gm_u32(KL_RO_2440);
    R(3) = gm_u32(KL_RO_242C);
    LFS(2, R(31) + AC_SPEED_Y);
    gm_set_u32(sp + 12, R(3));
    R(3) = gm_u8(R(31) + 840);
    LFS(1, sp + 16);
    LFS(0, sp + 20);
    R(8) = gm_u32(KL_RO_2428);
    R(4) = gm_u32(KL_RO_2444);
    gm_set_u32(sp + 36, R(4));
    gm_set_u32(sp + 8, R(8));
    gm_set_u8(R(31) + 1074, R(0));
    STFS(R(31) + 1044, 3);
    STFS(R(31) + 1048, 2);
    STFS(R(31) + 1052, 1);
    STFS(R(31) + 1056, 0);
    gm_set_u32(R(31) + 1060, R(7));
    gm_set_u32(R(31) + 1064, R(6));
    gm_set_u32(R(31) + 1068, R(5));
    gm_set_u8(R(31) + 1072, R(3));
    gm_set_u8(R(31) + 1073, R(10));
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    STFS(sp + 8, 3);
    STFS(sp + 12, 2);
    gm_set_u8(sp + 36, R(3));
    gm_set_u8(sp + 37, R(10));
}

/* 0x80A4AA10: hitCallback_Shell (vtable + 0x12C) */
static void kl_hitCallback_Shell(GM_CTX) {
    I2_FN(0x80A4AA10u);
    gptr sp = gm_frame_sp;
    NV_R(27, gm_u32(R(5) + 4));
    NV_R(29, R(3));
    NV_R(26, R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(3, R(27) + AC_POS_X);
        LFS(2, R(27) + 208);
        LFS(1, R(3) + AC_POS_X);
        LFS(0, R(3) + 208);
        FS(2, F(3) + F(2));
        FS(1, F(1) + F(0));
        BL(0x80A4AA54u, hle_fn_80064A30);
        R(12) = gm_u32(R(27) + FB_VTABLE);
        NV_R(31, R(3) & 0xFFu);
        R(3) = R(27);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A4AA6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(30, gm_u8(R(3) + 0));
        R(5) = 0x80AD0000u;
        LFS(1, R(26) + 148);
        R(3) = R(29);
        LFS(2, R(26) + 144);
        R(4) = sp + 16;
        LFS(0, KL_RO_2468);
        STFS(sp + 8, 2);
        STFS(sp + 12, 1);
        STFS(sp + 16, 2);
        STFS(sp + 20, 1);
        STFS(sp + 24, 0);
        BL(0x80A4AAA0u, hle_fn_800954D0);
        cr_cmp_u(ctx, 0, R(30), 0x3u);
        NV_R(26, -1);
        if (!CR_BIT(ctx, 1)) {
            R(4) = gm_u32(R(27) + 308);
            R(3) = R(27);
            R(5) = 0;
            BL(0x80A4AABCu, hle_fn_80065B80);
            R(3) = gm_u32(R(27) + 308);
            R(0) = R(3) + 1;
            gm_set_u32(R(27) + 308, R(0));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 8);
            if (!CR_BIT(ctx, 0)) {
                R(0) = 8;
                gm_set_u32(R(27) + 308, R(0));
            }
            NV_R(26, gm_u32(R(27) + 308));
        }
        R(8) = 0x80AD0000u;
        { uint32_t ea_ = KL_RO_2448; R(27) = gm_u32(ea_); R(8) = ea_; }
        R(6) = 0x80430000u;
        R(5) = 0x80430000u;
        R(10) = gm_u32(R(8) + 16);
        R(4) = 0x80430000u;
        R(9) = gm_u32(R(8) + 24);
        R(3) = 0x80430000u;
        NV_R(28, gm_u32(R(8) + 4));
        R(7) = rotl32(R(31), 2) & 0x3FCu;
        R(12) = gm_u32(R(8) + 8);
        R(6) = D_8042C1B0;
        R(11) = gm_u32(R(8) + 12);
        R(0) = 1;
        R(8) = gm_u32(R(8) + 28);
        gm_set_u32(sp + 60, R(8));
        LFS(3, R(6) + R(7));
        gm_set_u32(sp + 32, R(27));
        LFS(2, D_8042C2D4);
        gm_set_u32(sp + 36, R(28));
        LFS(1, D_8042C2D8);
        gm_set_u32(sp + 40, R(12));
        LFS(0, D_8042C2D0);
        gm_set_u32(sp + 44, R(11));
        gm_set_u32(sp + 48, R(10));
        gm_set_u32(sp + 56, R(9));
        STFS(sp + 32, 3);
        STFS(sp + 36, 2);
        STFS(sp + 40, 1);
        STFS(sp + 44, 0);
        gm_set_u32(sp + 52, R(26));
        gm_set_u8(sp + 60, R(31));
        gm_set_u8(sp + 61, R(30));
        gm_set_u8(R(29) + 1074, R(0));
        STFS(R(29) + 1044, 3);
        STFS(R(29) + 1048, 2);
        STFS(R(29) + 1052, 1);
        STFS(R(29) + 1056, 0);
        gm_set_u32(R(29) + 1060, R(10));
        gm_set_u32(R(29) + 1064, R(26));
        gm_set_u32(R(29) + 1068, R(9));
        gm_set_u8(R(29) + 1072, R(31));
        gm_set_u8(R(29) + 1073, R(30));
    }
    R(3) = 1;
    R(11) = sp + 96;
}

/* 0x80A4ABB0: hitCallback_Star (vtable + 0x100) */
static void kl_hitCallback_Star(GM_CTX) {
    I2_FN(0x80A4ABB0u);
    gptr sp = gm_frame_sp;
    NV_R(25, gm_u32(R(5) + 4));
    NV_R(29, R(3));
    NV_R(26, R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(25), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(3, R(25) + AC_POS_X);
        LFS(2, R(25) + 208);
        LFS(1, R(3) + AC_POS_X);
        LFS(0, R(3) + 208);
        FS(2, F(3) + F(2));
        FS(1, F(1) + F(0));
        BL(0x80A4ABF4u, hle_fn_80064A30);
        R(12) = gm_u32(R(25) + FB_VTABLE);
        NV_R(30, R(3) & 0xFFu);
        R(3) = R(25);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A4AC0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, gm_u8(R(3) + 0));
        R(5) = 0x80AD0000u;
        LFS(1, R(26) + 148);
        R(3) = R(29);
        LFS(2, R(26) + 144);
        R(4) = sp + 16;
        LFS(0, KL_RO_2468);
        STFS(sp + 8, 2);
        STFS(sp + 12, 1);
        STFS(sp + 16, 2);
        STFS(sp + 20, 1);
        STFS(sp + 24, 0);
        BL(0x80A4AC40u, hle_fn_800954D0);
        R(12) = gm_u32(R(25) + FB_VTABLE);
        R(3) = R(25);
        R(12) = gm_u32(R(12) + 1000);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A4AC54u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = (uint32_t)(int8_t)R(3);
        R(3) = R(25);
        R(5) = 0;
        BL(0x80A4AC64u, hle_fn_80065B80);
        R(8) = 0x80AD0000u;
        { uint32_t ea_ = KL_RO_2470; R(26) = gm_u32(ea_); R(8) = ea_; }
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
        BL(0x80A4ACE8u, calcPlStarCnt__10dEnCombo_cFP8dActor_c_8009F630);
        LFS(2, sp + 36);
        R(5) = 1;
        LFS(3, sp + 32);
        LFS(1, sp + 40);
        LFS(0, sp + 44);
        R(4) = gm_u32(sp + 48);
        R(0) = gm_u32(sp + 56);
        gm_set_u32(sp + 52, R(3));
        gm_set_u8(sp + 60, R(30));
        gm_set_u8(sp + 61, R(31));
        gm_set_u8(R(29) + 1074, R(5));
        STFS(R(29) + 1044, 3);
        STFS(R(29) + 1048, 2);
        STFS(R(29) + 1052, 1);
        STFS(R(29) + 1056, 0);
        gm_set_u32(R(29) + 1060, R(4));
        gm_set_u32(R(29) + 1064, R(3));
        gm_set_u32(R(29) + 1068, R(0));
        gm_set_u8(R(29) + 1072, R(30));
        gm_set_u8(R(29) + 1073, R(31));
    }
    R(3) = 1;
    R(11) = sp + 96;
}

/* 0x80A4AD60: hitCallback_Spin (vtable + 0x10C) */
static void kl_hitCallback_Spin(GM_CTX) {
    I2_FN(0x80A4AD60u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = R(3) + 328;
    BL(0x80A4AD8Cu, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(29) + 2152;
    BL(0x80A4AD94u, fn_800DAED0);
    R(3) = R(29) + 2244;
    BL(0x80A4AD9Cu, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(29);
    R(4) = R(30);
    R(5) = R(31);
    BL(0x80A4ADACu, collisionCatD_Drill__5dEn_cFP13ActivePhysicsP13ActivePhysics_8009FFD0);
}

/* 0x80A4ADD0: hitCallback_HipAttk (vtable + 0x118) */
static void kl_hitCallback_HipAttk(GM_CTX) {
    I2_FN(0x80A4ADD0u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = R(3) + 328;
    BL(0x80A4ADFCu, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(29) + 2152;
    BL(0x80A4AE04u, fn_800DAED0);
    R(3) = R(29) + 2244;
    BL(0x80A4AE0Cu, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(29);
    R(4) = R(30);
    R(5) = R(31);
    BL(0x80A4AE1Cu, collisionCat7_GroundPound__5dEn_cFP13ActivePhysicsP13ActivePhysics_800A0150);
}

/* 0x80A4AE40: hitCallback_YoshiHipAttk (vtable + 0x11C) */
static void kl_hitCallback_YoshiHipAttk(GM_CTX) {
    hle_fn_3_A8000(ctx, base); return;
}

/* 0x80A4AE50: (by use) calls fn_80064A30, calcPlComboCnt, getComboScore; 3 virtual / pointer calls */
static void kl_fAE50(GM_CTX) {
    I2_FN(0x80A4AE50u);
    gptr sp = gm_frame_sp;
    LFS(3, R(4) + AC_POS_X);
    NV_R(29, R(3));
    LFS(2, R(4) + 208);
    NV_R(26, R(4));
    LFS(1, R(3) + AC_POS_X);
    LFS(0, R(3) + 208);
    FS(2, F(3) + F(2));
    FS(1, F(1) + F(0));
    BL(0x80A4AE88u, hle_fn_80064A30);
    R(12) = gm_u32(R(26) + FB_VTABLE);
    NV_R(30, R(3) & 0xFFu);
    R(3) = R(26);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A4AEA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    NV_R(31, gm_u8(R(3) + 0));
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 356);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A4AEB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(2, R(26) + AC_POS_X);
    R(4) = 0x80AD0000u;
    LFS(1, R(26) + AC_POS_Y);
    R(3) = R(29);
    LFS(0, KL_RO_2468);
    R(4) = sp + 16;
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    STFS(sp + 8, 2);
    R(12) = gm_u32(R(12) + 524);
    STFS(sp + 12, 1);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A4AEF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(26);
    BL(0x80A4AEFCu, calcPlComboCnt__10dEnCombo_cFP8dActor_c_8009F690);
    R(4) = R(3);
    R(3) = R(29) + 1296;
    BL(0x80A4AF08u, getComboScore__10dEnCombo_cFi_8009F710);
    R(9) = 0x80AD0000u;
    { uint32_t ea_ = KL_RO_2490; R(26) = gm_u32(ea_); R(9) = ea_; }
    R(7) = 0x80430000u;
    R(6) = 0x80430000u;
    R(11) = gm_u32(R(9) + 16);
    R(5) = 0x80430000u;
    R(10) = gm_u32(R(9) + 24);
    R(4) = 0x80430000u;
    NV_R(27, gm_u32(R(9) + 4));
    R(0) = 1;
    NV_R(28, gm_u32(R(9) + 8));
    R(8) = rotl32(R(30), 2) & 0x3FCu;
    R(12) = gm_u32(R(9) + 12);
    R(7) = D_8042C1B0;
    R(9) = gm_u32(R(9) + 28);
    gm_set_u32(sp + 60, R(9));
    LFS(3, R(7) + R(8));
    LFS(2, D_8042C2D4);
    LFS(1, D_8042C2D8);
    LFS(0, D_8042C2D0);
    gm_set_u32(sp + 32, R(26));
    gm_set_u32(sp + 36, R(27));
    gm_set_u32(sp + 40, R(28));
    gm_set_u32(sp + 44, R(12));
    gm_set_u8(R(29) + 1074, R(0));
    STFS(R(29) + 1044, 3);
    STFS(R(29) + 1048, 2);
    STFS(R(29) + 1052, 1);
    STFS(R(29) + 1056, 0);
    gm_set_u32(R(29) + 1060, R(11));
    gm_set_u32(sp + 48, R(11));
    gm_set_u32(R(29) + 1064, R(3));
    gm_set_u32(R(29) + 1068, R(10));
    gm_set_u8(R(29) + 1072, R(30));
    gm_set_u8(R(29) + 1073, R(31));
    gm_set_u32(sp + 56, R(10));
    STFS(sp + 32, 3);
    STFS(sp + 36, 2);
    STFS(sp + 40, 1);
    STFS(sp + 44, 0);
    gm_set_u32(sp + 52, R(3));
    gm_set_u8(sp + 60, R(30));
    gm_set_u8(sp + 61, R(31));
    R(11) = sp + 96;
}

/* 0x80A4AFD0: (by use) calls fn_80064A30, calcPlComboCnt, getComboScore; 3 virtual / pointer calls */
static void kl_fAFD0(GM_CTX) {
    I2_FN(0x80A4AFD0u);
    gptr sp = gm_frame_sp;
    LFS(3, R(4) + AC_POS_X);
    NV_R(29, R(3));
    LFS(2, R(4) + 208);
    NV_R(26, R(4));
    LFS(1, R(3) + AC_POS_X);
    LFS(0, R(3) + 208);
    FS(2, F(3) + F(2));
    FS(1, F(1) + F(0));
    BL(0x80A4B008u, hle_fn_80064A30);
    R(12) = gm_u32(R(26) + FB_VTABLE);
    NV_R(30, R(3) & 0xFFu);
    R(3) = R(26);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A4B020u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    NV_R(31, gm_u8(R(3) + 0));
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 344);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A4B038u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(2, R(26) + AC_POS_X);
    R(4) = 0x80AD0000u;
    LFS(1, R(26) + AC_POS_Y);
    R(3) = R(29);
    LFS(0, KL_RO_2468);
    R(4) = sp + 16;
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    STFS(sp + 8, 2);
    R(12) = gm_u32(R(12) + 524);
    STFS(sp + 12, 1);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A4B074u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(26);
    BL(0x80A4B07Cu, calcPlComboCnt__10dEnCombo_cFP8dActor_c_8009F690);
    R(4) = R(3);
    R(3) = R(29) + 1296;
    BL(0x80A4B088u, getComboScore__10dEnCombo_cFi_8009F710);
    R(9) = 0x80AD0000u;
    { uint32_t ea_ = KL_RO_24B0; R(26) = gm_u32(ea_); R(9) = ea_; }
    R(7) = 0x80430000u;
    R(6) = 0x80430000u;
    R(11) = gm_u32(R(9) + 16);
    R(5) = 0x80430000u;
    R(10) = gm_u32(R(9) + 24);
    R(4) = 0x80430000u;
    NV_R(27, gm_u32(R(9) + 4));
    R(0) = 1;
    NV_R(28, gm_u32(R(9) + 8));
    R(8) = rotl32(R(30), 2) & 0x3FCu;
    R(12) = gm_u32(R(9) + 12);
    R(7) = D_8042C1B0;
    R(9) = gm_u32(R(9) + 28);
    gm_set_u32(sp + 60, R(9));
    LFS(3, R(7) + R(8));
    LFS(2, D_8042C2D4);
    LFS(1, D_8042C2D8);
    LFS(0, D_8042C2D0);
    gm_set_u32(sp + 32, R(26));
    gm_set_u32(sp + 36, R(27));
    gm_set_u32(sp + 40, R(28));
    gm_set_u32(sp + 44, R(12));
    gm_set_u8(R(29) + 1074, R(0));
    STFS(R(29) + 1044, 3);
    STFS(R(29) + 1048, 2);
    STFS(R(29) + 1052, 1);
    STFS(R(29) + 1056, 0);
    gm_set_u32(R(29) + 1060, R(11));
    gm_set_u32(sp + 48, R(11));
    gm_set_u32(R(29) + 1064, R(3));
    gm_set_u32(R(29) + 1068, R(10));
    gm_set_u8(R(29) + 1072, R(30));
    gm_set_u8(R(29) + 1073, R(31));
    gm_set_u32(sp + 56, R(10));
    STFS(sp + 32, 3);
    STFS(sp + 36, 2);
    STFS(sp + 40, 1);
    STFS(sp + 44, 0);
    gm_set_u32(sp + 52, R(3));
    gm_set_u8(sp + 60, R(30));
    gm_set_u8(sp + 61, R(31));
    R(11) = sp + 96;
}

/* 0x80A4B150: (by use) calls testFlag, fn_80056BD0, createEffect_change, bouncePlayerWhenJumpedOn, addScoreWhenHit, Actor_GetVec3WithValuesAdded ..; 5 calls to the row's own; 2 virtual / pointer calls */
static void kl_fB150(GM_CTX) {
    I2_FN(0x80A4B150u);
    gptr sp = gm_frame_sp;
    int skip_80A4B31C = 0;
    int skip_80A4B35C = 0;
    R(4) = 0x80430000u;
    LFS(30, D_8042A310);
    NV_R(31, KL_RO_2270);
    LFS(29, KL_RO_23D4);
    LFS(31, KL_RO_23D8);
    NV_R(28, R(3));
    NV_R(29, gm_u32(R(3) + 2168));
    for (;;) {                                  /* (entered at its test) */
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        NV_R(30, gm_u32(R(29) + 4));
        R(0) = gm_u8(R(30) + 908);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(0), 0x2u);
            if (!CR_BIT(ctx, 2)) skip_80A4B31C = 1;
        }
        if (!skip_80A4B31C) {
            R(3) = R(30);
            R(4) = 28;
            BL(0x80A4B1CCu, hle_testFlag__10daPlBase_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(30) + 908);
                cr_cmp_u(ctx, 0, R(0), 0x1u);
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(30);
                    BL(0x80A4B1E8u, hle_fn_80056BD0);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = 0x80AF0000u;
                        R(5) = R(28) + 172;
                        R(3) = KL_DATA_6654;
                        R(4) = 0;
                        R(6) = 0;
                        R(7) = 0;
                        BL(0x80A4B20Cu, createEffect_change__3dEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8008F9F0);
                        R(3) = R(28);
                        R(4) = R(30);
                        BL(0x80A4B218u, hle_bouncePlayerWhenJumpedOn__5dEn_cFPv);
                        R(3) = R(28);
                        R(4) = R(30);
                        BL(0x80A4B224u, hle_addScoreWhenHit__5dEn_cFPv);
                        R(4) = R(28);
                        R(3) = sp + 16;
                        BL(0x80A4B230u, hle_Actor_GetVec3WithValuesAdded);
                        R(4) = 0x80430000u;
                        R(3) = sp + 8;
                        NV_R(31, gm_u32(D_80429D5C));
                        R(4) = sp + 16;
                        BL(0x80A4B244u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                        R(3) = R(31);
                        R(5) = sp + 8;
                        R(4) = 352;
                        R(6) = 0;
                        BL(0x80A4B258u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
                        R(3) = R(28);
                        R(4) = R(30);
                        BL(0x80A4B264u, hle_fn_3_A7B60);
                        break;
                    }
                }
                R(3) = R(28);
                R(4) = R(30);
                BL(0x80A4B274u, hle_fn_3_A8200);
                break;
            }
            R(3) = R(30);
            R(4) = 31;
            BL(0x80A4B284u, hle_testFlag__10daPlBase_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(28);
                R(4) = R(30);
                BL(0x80A4B298u, hle_fn_3_A8080);
                skip_80A4B35C = 1;
            }
            if (!skip_80A4B35C) {
                R(0) = gm_u8(R(30) + 908);
                cr_cmp_u(ctx, 0, R(0), 0x1u);
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(30);
                    BL(0x80A4B2B0u, hle_fn_80056BD0);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (!CR_BIT(ctx, 2)) {
                        FS(1, F(29) + F(30));
                        R(12) = gm_u32(R(30) + FB_VTABLE);
                        R(3) = R(30);
                        R(4) = 1;
                        R(12) = gm_u32(R(12) + 1020);
                        R(5) = 0;
                        FS(1, F(1) * F(31));
                        LFS(2, R(31) + 272);
                        R(6) = 0;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80A4B2E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        skip_80A4B35C = 1;
                    }
                }
                if (!skip_80A4B35C) {
                    R(3) = R(28);
                    R(4) = R(30);
                    BL(0x80A4B2F4u, hle_bouncePlayerWhenJumpedOn__5dEn_cFPv);
                    R(3) = R(28);
                    R(4) = R(30);
                    BL(0x80A4B300u, hle__vf260__5dEn_cFPv);
                    R(3) = R(28);
                    R(4) = R(30);
                    BL(0x80A4B30Cu, hle_addScoreWhenHit__5dEn_cFPv);
                    R(3) = R(28);
                    R(4) = R(30);
                    BL(0x80A4B318u, hle_fn_3_A7B60);
                    break;
                }
            }
        }
        skip_80A4B31C = 0;
        if (!skip_80A4B35C) {
            cr_cmp_u(ctx, 0, R(0), 0x3u);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u16(R(30) + FB_PROF_NAME);
                cr_cmp_u(ctx, 0, R(0), 0x3Cu);
                if (CR_BIT(ctx, 2)) skip_80A4B35C = 1;
                if (!skip_80A4B35C) {
                    R(3) = R(28);
                    R(4) = R(30);
                    BL(0x80A4B33Cu, hle_fn_3_A7B60);
                    break;
                }
            }
            if (!skip_80A4B35C) {
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(28) + FB_VTABLE);
                    R(3) = R(28);
                    R(12) = gm_u32(R(12) + 548);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A4B35Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
        skip_80A4B35C = 0;
        skip_80A4B35C = 0;
        NV_R(29, gm_u32(R(29) + 12));
    }
}

/* 0x80A4B3A0: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; 2 virtual / pointer calls */
static void kl_fB3A0(GM_CTX) {
    I2_FN(0x80A4B3A0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, KL_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80A4B3E4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(0) = gm_u32(R(30) + 2548);
    R(3) = 0x80430000u;
    R(6) = gm_u32(D_8042A038);
    R(3) = KL_DATA_6678;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = KL_DATA_66B0;
    R(4) = gm_u32(R(3) + R(0));
    R(3) = R(6) + 4;
    R(5) = gm_u32(R(5) + R(0));
    BL(0x80A4B40Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(4) = gm_u32(R(30) + 2548);
    NV_R(29, 35);
    gm_set_u32(R(30) + 1344, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + 2540);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 2)) {
            NV_R(29, 296);
        }
    }
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(3) = KL_DATA_66B8;
    R(4) = gm_u32(R(3) + R(0));
    R(3) = R(30) + 1344;
    BL(0x80A4B444u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 32, R(3));
    NV_R(28, R(3));
    R(6) = R(29);
    R(3) = R(30) + 1348;
    R(4) = sp + 32;
    R(5) = R(30) + 1316;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A4B468u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1348;
    BL(0x80A4B470u, hle_sub_80064BD0);
    R(0) = gm_u32(R(30) + 2548);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + 2540);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(30) + 1344;
            R(4) = KL_DATA_66C0;
            BL(0x80A4B494u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 24, R(3));
            NV_R(29, R(3));
            R(3) = R(30) + 1412;
            R(4) = sp + 28;
            gm_set_u32(sp + 28, R(28));
            R(5) = sp + 24;
            R(6) = R(30) + 1316;
            R(7) = 0;
            BL(0x80A4B4B8u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
            gm_set_u32(sp + 40, R(29));
            R(3) = R(30) + 1412;
            R(4) = R(30) + 1348;
            R(5) = sp + 40;
            R(6) = 0;
            BL(0x80A4B4D0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
            R(4) = 0x80AD0000u;
            R(3) = R(30) + 1348;
            LFS(1, KL_RO_2384);
            R(4) = R(30) + 1412;
            BL(0x80A4B4E4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        }
    }
    R(0) = gm_u32(R(30) + 2540);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + 2548);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(30) + 1344;
            R(4) = KL_DATA_66C0;
            BL(0x80A4B508u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(R(30) + 1468, R(3));
            R(4) = sp + 20;
            R(5) = sp + 16;
            R(6) = R(30) + 1316;
            gm_set_u32(sp + 16, R(3));
            R(3) = R(30) + 1472;
            R(7) = 0;
            R(8) = 1;
            gm_set_u32(sp + 20, R(28));
            BL(0x80A4B530u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
            R(0) = gm_u32(R(30) + 1468);
            R(3) = R(30) + 1472;
            gm_set_u32(sp + 36, R(0));
            R(4) = R(30) + 1348;
            R(5) = sp + 36;
            R(6) = 0;
            R(7) = 0;
            BL(0x80A4B550u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
            R(12) = gm_u32(R(30) + 1348);
            R(3) = R(30) + 1348;
            R(4) = R(30) + 1472;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A4B568u; ppc_call_indirect(ctx, base, ctx->ctr); }
            NV_R(31, 0x80AD0000u);
            R(3) = R(30) + 1472;
            LFS(1, KL_RO_2384);
            R(4) = 0;
            BL(0x80A4B57Cu, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
            LFS(1, KL_RO_2384);
            R(3) = R(30) + 1472;
            R(4) = 0;
            BL(0x80A4B58Cu, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
        } else {
            R(3) = R(30) + 1344;
            R(4) = KL_DATA_66C0;
            BL(0x80A4B59Cu, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 8, R(3));
            R(3) = R(30) + 1516;
            R(4) = sp + 12;
            R(5) = sp + 8;
            gm_set_u32(sp + 12, R(28));
            R(6) = R(30) + 1316;
            R(7) = 0;
            R(8) = 1;
            BL(0x80A4B5C0u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
            R(12) = gm_u32(R(30) + 1348);
            R(3) = R(30) + 1348;
            R(4) = R(30) + 1516;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A4B5D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(30) + 1516;
            R(4) = 0;
            R(5) = 0;
            BL(0x80A4B5E8u, hle_setEntryByte34__Q23m3d8anmClrFUci);
            R(4) = 0x80AD0000u;
            R(3) = R(30) + 1516;
            LFS(1, KL_RO_2380);
            R(4) = 0;
            BL(0x80A4B5FCu, hle_setFrameForEntry__Q23m3d8anmClrFfi);
        }
    }
    R(3) = R(30) + 1316;
    BL(0x80A4B604u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A4B630: (by use) calls init, addToList */
static void kl_fB630(GM_CTX) {
    I2_FN(0x80A4B630u);
    R(6) = KL_RO_24D8;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 840);
    R(3) = R(3) + 2152;
    R(8) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(7) = rotl32(R(0), 4) & 0xFFFFFFF0u;
    R(5) = R(8) + 1;
    LFS(1, R(6) + R(7));
    R(4) = R(8) + 2;
    R(0) = R(8) + 3;
    R(5) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(3, R(6) + R(4));
    R(4) = R(31);
    LFS(2, R(6) + R(5));
    LFS(4, R(6) + R(0));
    BL(0x80A4B68Cu, init__21RideableActorColliderFP13dStageActor_cffff_800DB530);
    R(0) = 512;
    gm_set_u32(R(31) + 2212, R(0));
    R(3) = 0x80430000u;
    R(4) = gm_u8(D_80429D28);
    R(0) = 3;
    gm_set_u8(R(31) + 2226, R(4));
    R(3) = R(31) + 2152;
    gm_set_u8(R(31) + 2221, R(0));
    BL(0x80A4B6B0u, addToList__13BasicColliderFv_800DAE80);
    R(0) = 1;
    gm_set_u16(R(31) + 2572, R(0));
}

/* 0x80A4B6D0: (by use) no calls */
static void kl_fB6D0(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(2, R(3) + AC_SCALE_Z);
    { uint32_t ea_ = KL_RO_24F8; FU(1) = ld64(base, ea_); }
    LFS(0, R(3) + AC_SCALE_Y);
    F(1) = F(2) + F(1);
    F(1) = frsp(F(1));
    STFS(R(3) + AC_SCALE_Z, 1);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2)) return;
    STFS(R(3) + AC_SCALE_Z, 0);
}

/* 0x80A4B700: (by use) no calls */
static void kl_fB700(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(4) = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 4096);
        if (!CR_BIT(ctx, 0)) {
            R(4) = 1;
        }
    } else {
        R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
        cr_cmp_s(ctx, 0, (int32_t)R(0), -4096);
        if (!CR_BIT(ctx, 1)) {
            R(4) = 1;
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = (uint32_t)gm_s16(R(3) + 2578);
        R(0) = R(0) - R(6);
        gm_set_u16(R(3) + 2578, R(0));
        R(0) = (uint32_t)(int16_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 1)) return;
        R(0) = 0;
        gm_set_u16(R(3) + 2578, R(0));
        return;
    }
    R(0) = (uint32_t)gm_s16(R(3) + 2578);
    R(0) = R(0) + R(6);
    gm_set_u16(R(3) + 2578, R(0));
    R(0) = (uint32_t)(int16_t)R(0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(5));
    if (CR_BIT(ctx, 0)) return;
    gm_set_u16(R(3) + 2578, R(5));
}

/* 0x80A4B780: (by use) no calls */
static void kl_fB780(GM_CTX) {
    R(0) = gm_u8(R(3) + 2582);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = (uint32_t)gm_s16(R(3) + 2578);
        R(4) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        R(0) = R(4) + R(0);
        gm_set_u16(R(3) + AC_ANGLE_Z, R(0));
        if (!CR_BIT(ctx, 2)) return;
        R(0) = 1;
        gm_set_u8(R(3) + 2582, R(0));
        return;
    }
    R(4) = (uint32_t)gm_s16(R(3) + 2578);
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(0) = R(0) - R(4);
    gm_set_u16(R(3) + AC_ANGLE_Z, R(0));
    if (!CR_BIT(ctx, 2)) return;
    R(0) = 0;
    gm_set_u8(R(3) + 2582, R(0));
}

/* 0x80A4B7E0: (by use) no calls */
static void kl_fB7E0(GM_CTX) {
    int skip_80A4B89C = 0;
    int skip_80A4B8A8 = 0;
    int skip_80A4B8E4 = 0;
    R(4) = gm_u32(R(3) + 2516);
    R(0) = R(4) - 2;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 1)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
        if (!CR_BIT(ctx, 2)) skip_80A4B8E4 = 1;
        if (!skip_80A4B8E4) {
            R(0) = gm_u8(R(3) + 2583);
            R(4) = gm_u32(R(3) + 2556);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            R(0) = R(4) + 2048;
            gm_set_u32(R(3) + 2556, R(0));
            if (!CR_BIT(ctx, 2)) skip_80A4B89C = 1;
            if (!skip_80A4B89C) {
                R(4) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
                R(0) = R(4) + 2048;
                gm_set_u16(R(3) + AC_ANGLE_Z, R(0));
                skip_80A4B8A8 = 1;
            }
        }
    }
    if (!skip_80A4B89C && !skip_80A4B8A8 && !skip_80A4B8E4) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 3);
        R(5) = 0x10000u;
        if (CR_BIT(ctx, 2)) {
            R(5) = 0x20000u;
        }
        R(0) = gm_u8(R(3) + 2583);
        R(4) = gm_u32(R(3) + 2556);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        R(0) = R(4) + 2048;
        gm_set_u32(R(3) + 2556, R(0));
        if (CR_BIT(ctx, 2)) {
            R(4) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
            R(0) = R(4) + 2048;
            gm_set_u16(R(3) + AC_ANGLE_Z, R(0));
        } else {
            R(4) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
            R(0) = R(4) - 2048;
            gm_set_u16(R(3) + AC_ANGLE_Z, R(0));
        }
        R(0) = gm_u32(R(3) + 2556);
        cr_cmp_u(ctx, 0, R(0), R(5));
        if (!CR_BIT(ctx, 0)) {
            R(0) = gm_u32(R(3) + 2508);
            R(4) = 0;
            R(5) = (uint32_t)gm_s16(R(3) + 2580);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            gm_set_u16(R(3) + AC_ANGLE_Z, R(5));
            gm_set_u32(R(3) + 2556, R(4));
            gm_set_u32(R(3) + 2516, R(4));
            if (CR_BIT(ctx, 2)) {
                gm_set_u32(R(3) + 2520, R(4));
            }
        }
        R(3) = 1;
        return;
    }
    if (!skip_80A4B8A8 && !skip_80A4B8E4) {
        R(4) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
        R(0) = R(4) - 2048;
        gm_set_u16(R(3) + AC_ANGLE_Z, R(0));
    }
    if (!skip_80A4B8E4) {
        R(4) = gm_u32(R(3) + 2556);
        R(0) = 0x10000u;
        cr_cmp_u(ctx, 0, R(4), R(0));
        if (!CR_BIT(ctx, 0)) {
            R(0) = gm_u32(R(3) + 2508);
            R(4) = 0;
            gm_set_u32(R(3) + 2556, R(4));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = (uint32_t)gm_s16(R(3) + 2580);
                gm_set_u16(R(3) + AC_ANGLE_Z, R(0));
                gm_set_u32(R(3) + 2516, R(4));
                gm_set_u32(R(3) + 2520, R(4));
            }
        }
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x80A4B8F0: (by use) no calls */
static void kl_fB8F0(GM_CTX) {
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    R(4) = 0;
    R(5) = 3;
    gm_set_u32(R(3) + 2516, R(5));
    gm_set_u32(R(3) + 2556, R(4));
    gm_set_u16(R(3) + 2580, R(0));
    gm_set_u8(R(3) + 2583, R(4));
}

/* 0x80A4B910: (by use) no calls */
static void kl_fB910(GM_CTX) {
    R(0) = gm_u32(R(3) + 2516);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) return;
    R(5) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    R(6) = 0;
    R(0) = gm_u8(R(3) + 2582);
    gm_set_u32(R(3) + 2516, R(4));
    gm_set_u32(R(3) + 2556, R(6));
    gm_set_u16(R(3) + 2580, R(5));
    gm_set_u8(R(3) + 2583, R(0));
}

/* 0x80A4B940: (by use) 3 calls to the row's own */
static void kl_fB940(GM_CTX) {
    I2_FN(0x80A4B940u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80A4B958u, hle_fn_3_A8A10);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 2516);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u16(R(31) + 2568);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(4) = gm_u8(R(31) + 2582);
                R(3) = R(31);
                R(5) = 256;
                R(6) = 16;
                BL(0x80A4B98Cu, hle_fn_3_A8930);
                R(3) = R(31);
                BL(0x80A4B994u, hle_fn_3_A89B0);
            }
        }
    }
    R(3) = gm_u16(R(31) + 2560);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(3) - 1;
        gm_set_u16(R(31) + 2560, R(0));
    }
    R(0) = gm_u16(R(31) + 2560);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(31) + 2544);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 12, R(3));
        R(5) = 0x80AD0000u;
        R(4) = 0x80AD0000u;
        { uint32_t ea_ = KL_RO_23C8; FU(2) = ld64(base, ea_); }
        gm_set_u32(sp + 8, R(0));
        R(3) = 0x80AD0000u;
        LFS(1, KL_RO_2394);
        { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
        FS(2, F(0) - F(2));
        LFS(0, KL_RO_2500);
        FS(1, F(1) * F(2));
        FS(0, F(0) - F(1));
        STFS(R(31) + AC_POS_Z, 0);
    }
}

/* 0x80A4BA10: (by use) 1 call to the row's own */
static void kl_fBA10(GM_CTX) {
    I2_FN(0x80A4BA10u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2540);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(3) + 2568);
        cr_cmp_u(ctx, 0, R(0), 0x32u);
        if (CR_BIT(ctx, 0)) {
            BL(0x80A4BA40u, hle_fn_3_A8900);
        }
        R(0) = gm_u16(R(31) + 2568);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(31) + 2544);
            R(0) = 0x43300000u;
            gm_set_u32(sp + 12, R(3));
            R(5) = 0x80AD0000u;
            R(4) = 0x80AD0000u;
            { uint32_t ea_ = KL_RO_23C8; FU(2) = ld64(base, ea_); }
            gm_set_u32(sp + 8, R(0));
            R(3) = 0x80AD0000u;
            LFS(1, KL_RO_2394);
            { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
            FS(2, F(0) - F(2));
            LFS(0, KL_RO_2504);
            FS(1, F(1) * F(2));
            FS(0, F(0) - F(1));
            STFS(R(31) + AC_POS_Z, 0);
        }
    }
    R(0) = gm_u8(R(31) + 840);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Z);
        R(0) = R(3) - 512;
        gm_set_u16(R(31) + AC_ANGLE_Z, R(0));
    } else {
        R(3) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Z);
        R(0) = R(3) + 512;
        gm_set_u16(R(31) + AC_ANGLE_Z, R(0));
    }
}

/* 0x80A4BAD0: (by use) calls fn_80168400, GetResNode__Q34nw4r3g3d6ResMdlCFi, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_80094420; 3 virtual / pointer calls */
static void kl_fBAD0(GM_CTX) {
    I2_FN(0x80A4BAD0u);
    gptr sp = gm_frame_sp;
    int skip_80A4BC20 = 0;
    int skip_80A4BC28 = 0;
    R(0) = 0x43300000u;
    NV_R(31, R(3));
    R(4) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    R(5) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
    R(6) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
    R(4) = R(4) ^ 0x80000000u;
    LFS(0, R(3) + AC_SCALE_Z);
    LFS(1, R(3) + AC_SCALE_Y);
    LFS(2, R(3) + AC_SCALE_X);
    R(3) = R(3) + 1348;
    gm_set_u16(sp + 28, R(6));
    gm_set_u16(sp + 30, R(5));
    STFS(sp + 84, 2);
    STFS(sp + 40, 1);
    STFS(sp + 56, 0);
    gm_set_u32(sp + 148, R(4));
    gm_set_u32(sp + 144, R(0));
    gm_set_u16(sp + 32, R(5));
    BL(0x80A4BB2Cu, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    R(3) = sp + 8;
    R(4) = 0;
    BL(0x80A4BB3Cu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFi);
    R(4) = R(3);
    CR0(ctx, R(4));
    R(3) = R(31) + 1348;
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(4) + 12);
    } else {
        R(4) = 0;
    }
    R(5) = sp + 96;
    BL(0x80A4BB5Cu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(0) = gm_u32(R(31) + 2548);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(D_80429F10);
        R(0) = gm_u16(R(3) + 328);
        cr_cmp_u(ctx, 0, R(0), 0x8u);
        if (!CR_BIT(ctx, 0)) skip_80A4BC20 = 1;
        if (!skip_80A4BC20) {
            R(3) = 0x80AD0000u;
            LFS(1, KL_RO_23D0);
            skip_80A4BC28 = 1;
        }
    }
    if (!skip_80A4BC20 && !skip_80A4BC28) {
        R(12) = gm_u32(R(31) + 1560);
        R(4) = 0x80AF0000u;
        R(3) = R(31) + 1560;
        R(6) = sp + 96;
        R(12) = gm_u32(R(12) + 164);
        R(4) = KL_DATA_66C8;
        R(5) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A4BB8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u32(R(31) + 2540);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(3) = (uint32_t)gm_s16(R(31) + AC_ANGLE_X);
        R(4) = 0x80AF0000u;
        gm_set_u16(sp + 20, R(3));
        R(0) = 0;
        R(9) = R(3) - 16384;
        LFS(2, sp + 140);
        R(5) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Y);
        R(3) = R(31) + 1856;
        LFS(1, sp + 124);
        R(4) = KL_DATA_66E0;
        LFS(0, sp + 108);
        R(6) = sp + 72;
        gm_set_u16(sp + 22, R(5));
        R(7) = sp + 20;
        R(5) = 0;
        R(8) = 0;
        gm_set_u16(sp + 20, R(9));
        gm_set_u16(sp + 24, R(0));
        STFS(sp + 72, 0);
        STFS(sp + 76, 1);
        STFS(sp + 80, 2);
        R(12) = gm_u32(R(31) + 1856);
        R(12) = gm_u32(R(12) + 160);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A4BBFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    if (!skip_80A4BC28) {
        R(3) = 0x80AD0000u;
        LFS(1, KL_RO_2518);
    }
    LFS(3, sp + 140);
    R(3) = sp + 60;
    LFS(2, sp + 124);
    LFS(0, sp + 108);
    STFS(sp + 60, 0);
    STFS(sp + 64, 2);
    STFS(sp + 68, 3);
    BL(0x80A4BC48u, fn_80094420);
    R(0) = gm_u32(R(31) + 2540);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(3) = (uint32_t)gm_s16(R(31) + AC_ANGLE_X);
        R(4) = 0x80AF0000u;
        gm_set_u16(sp + 12, R(3));
        R(0) = 0;
        R(8) = R(3) - 16384;
        R(3) = R(31) + 1856;
        R(5) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Y);
        R(4) = KL_DATA_66E0;
        gm_set_u16(sp + 14, R(5));
        R(6) = sp + 60;
        R(7) = sp + 12;
        R(5) = 0;
        gm_set_u16(sp + 12, R(8));
        R(8) = 0;
        gm_set_u16(sp + 16, R(0));
        R(12) = gm_u32(R(31) + 1856);
        R(12) = gm_u32(R(12) + 160);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A4BCA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A4BCC0: (by use) calls checkWater, createEffect, cvtSndObjctPos, startSound */
static void kl_fBCC0(GM_CTX) {
    I2_FN(0x80A4BCC0u);
    gptr sp = gm_frame_sp;
    int skip_80A4BEA0 = 0;
    int skip_80A4BECC = 0;
    R(0) = gm_u32(R(3) + 2548);
    NV_R(29, 0x80AF0000u);
    NV_R(30, 0x80AD0000u);
    NV_R(31, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(29, KL_PROFILE);
    NV_R(30, KL_RO_2270);
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(3) + AC_POS_X);
        LFS(0, KL_RO_251C);
        FS(31, F(1) - F(0));
        FS(30, F(0) + F(1));
    } else {
        LFS(1, R(3) + AC_POS_X);
        LFS(0, KL_RO_2520);
        FS(31, F(1) - F(0));
        FS(30, F(0) + F(1));
    }
    LFS(0, KL_RO_2380);
    FU(1) = FU(31);
    NV_R(28, 0);
    STFS(sp + 24, 0);
    LFS(2, R(3) + AC_POS_Y);
    NV_R(27, 0);
    gm_set_u8(R(3) + 1117, R(28));
    R(3) = gm_u8(R(3) + 911);
    R(4) = 0;
    STFS(sp + 28, 0);
    STFS(sp + 16, 0);
    STFS(sp + 20, 0);
    BL(0x80A4BD5Cu, checkWater__5dBc_cFffUcPf_80075270);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 840);
        R(3) = 1;
        LFS(0, R(31) + AC_POS_Y);
        NV_R(27, R(27) | 0x1u);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        gm_set_u8(R(31) + 1117, R(3));
        STFS(sp + 24, 31);
        STFS(sp + 28, 0);
        if (CR_BIT(ctx, 2)) {
            NV_R(28, 1);
        }
    }
    FU(1) = FU(30);
    LFS(2, R(31) + AC_POS_Y);
    R(3) = gm_u8(R(31) + 911);
    R(4) = 0;
    BL(0x80A4BDA0u, checkWater__5dBc_cFffUcPf_80075270);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 840);
        R(3) = 1;
        LFS(0, R(31) + AC_POS_Y);
        NV_R(27, R(27) | 0x2u);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        gm_set_u8(R(31) + 1117, R(3));
        STFS(sp + 16, 30);
        STFS(sp + 20, 0);
        if (!CR_BIT(ctx, 2)) {
            NV_R(28, 1);
        }
    }
    R(3) = R(27) & 0xFFu;
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(3), 0x3u);
        if (!CR_BIT(ctx, 2)) {
            LFS(0, KL_RO_2468);
            STFS(sp + 40, 0);
            R(0) = gm_u8(R(31) + 2584);
            cr_cmp_u(ctx, 0, R(3), R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(31) + 840);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    cr_cmp_u(ctx, 0, R(3), 0x2u);
                    if (!CR_BIT(ctx, 2)) skip_80A4BEA0 = 1;
                    if (!skip_80A4BEA0) {
                        LFS(1, sp + 16);
                        R(3) = KL_DATA_6720;
                        LFS(0, sp + 20);
                        R(5) = sp + 32;
                        STFS(sp + 32, 1);
                        R(4) = 0;
                        R(6) = 0;
                        R(7) = 0;
                        STFS(sp + 36, 0);
                        BL(0x80A4BE98u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
                        R(0) = 1;
                        skip_80A4BECC = 1;
                    }
                }
                if (!skip_80A4BEA0 && !skip_80A4BECC) {
                    cr_cmp_u(ctx, 0, R(3), 0x1u);
                    if (!CR_BIT(ctx, 2)) {
                        LFS(1, sp + 16);
                        R(3) = KL_DATA_6708;
                        LFS(0, sp + 20);
                        R(5) = sp + 32;
                        STFS(sp + 32, 1);
                        R(4) = 0;
                        R(6) = 0;
                        R(7) = 0;
                        STFS(sp + 36, 0);
                        BL(0x80A4BE60u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
                        R(0) = 1;
                        skip_80A4BECC = 1;
                    }
                    if (!skip_80A4BECC) {
                        LFS(1, sp + 24);
                        R(3) = KL_DATA_66F4;
                        LFS(0, sp + 28);
                        R(5) = sp + 32;
                        STFS(sp + 32, 1);
                        R(4) = 0;
                        R(6) = 0;
                        R(7) = 0;
                        STFS(sp + 36, 0);
                        BL(0x80A4BE30u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
                        R(0) = 1;
                        skip_80A4BECC = 1;
                    }
                }
                if (!skip_80A4BECC) {
                    LFS(1, sp + 24);
                    R(3) = KL_DATA_6734;
                    LFS(0, sp + 28);
                    R(5) = sp + 32;
                    STFS(sp + 32, 1);
                    R(4) = 0;
                    R(6) = 0;
                    R(7) = 0;
                    STFS(sp + 36, 0);
                    BL(0x80A4BEC8u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
                    R(0) = 1;
                }
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0x80430000u;
                    R(3) = sp + 8;
                    NV_R(29, gm_u32(D_80429D5C));
                    R(4) = R(31) + 172;
                    BL(0x80A4BEE8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                    R(3) = R(29);
                    R(5) = sp + 8;
                    R(4) = 645;
                    R(6) = 0;
                    BL(0x80A4BEFCu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
                }
            }
        }
    }
    gm_set_u8(R(31) + 2584, R(27));
    R(3) = R(28);
    R(11) = sp + 80;
}

/* 0x80A4BF30: (by use) calls checkWater, _vf21C */
static void kl_fBF30(GM_CTX) {
    I2_FN(0x80A4BF30u);
    R(4) = 0;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    R(3) = gm_u8(R(3) + 911);
    BL(0x80A4BF58u, checkWater__5dBc_cFffUcPf_80075270);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80A4BF68u, hle__vf21C__5dEn_cFv);
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x80A4BF90: (by use) no calls */
static void kl_fBF90(GM_CTX) {
    R(0) = gm_u8(R(3) + 1117);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80AD0000u;
        LFS(0, R(3) + 244);
        LFS(1, KL_RO_2524);
        FS(0, F(1) * F(0));
        STFS(R(3) + AC_SPEED_X, 0);
        return;
    }
    LFS(0, R(3) + 244);
    STFS(R(3) + AC_SPEED_X, 0);
}

/* 0x80A4BFC0: (by use) calls fn_80097B30 */
static void kl_fBFC0(GM_CTX) {
    I2_FN(0x80A4BFC0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2492);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80AD0000u;
        R(5) = 0x80AD0000u;
        R(4) = KL_RO_22A0;
        R(5) = KL_RO_22A4;
        BL(0x80A4BFF4u, hle_fn_80097B30);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u32(R(31) + 2492, R(0));
        }
        R(0) = gm_u32(R(31) + 2492);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80A4C030: (by use) calls fn_801611C0, SmoothRotation */
static void kl_fC030(GM_CTX) {
    I2_FN(0x80A4C030u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(5));
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 840);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(4) + 4);
        LFS(1, R(4) + 0);
        FU(2) = FU(0) ^ 0x8000000000000000ull;
        BL(0x80A4C06Cu, hle_fn_801611C0);
        R(0) = R(3) + 16384;
        NV_R(31, (uint32_t)(int16_t)R(0));
    } else {
        LFS(1, R(4) + 0);
        LFS(2, R(4) + 4);
        BL(0x80A4C084u, hle_fn_801611C0);
        R(0) = R(3) - 16384;
        NV_R(31, (uint32_t)(int16_t)R(0));
    }
    R(0) = (uint32_t)gm_s16(R(29) + AC_ANGLE_X);
    R(4) = R(31);
    gm_set_u16(sp + 8, R(0));
    R(5) = R(30);
    R(3) = sp + 8;
    BL(0x80A4C0A4u, hle_SmoothRotation__FPsss);
    R(0) = (uint32_t)(int16_t)gm_u16(sp + 8);
    R(3) = R(31);
    gm_set_u16(R(29) + AC_ANGLE_X, R(0));
}

/* 0x80A4C0D0: (by use) calls CalculateDistanceFromActorsNextPosToFurthestPlayer, UpdateObjectPosBasedOnSpeedValues_real, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, PSVECMag, CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf; 2 calls to the row's own */
static void kl_fC0D0(GM_CTX) {
    I2_FN(0x80A4C0D0u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 16;
    NV_R(30, KL_RO_2270);
    NV_R(29, 0);
    NV_R(28, R(3));
    BL(0x80A4C114u, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(28);
        BL(0x80A4C124u, hle_UpdateObjectPosBasedOnSpeedValues_real);
        R(3) = 0;
    } else {
        LFS(3, R(3) + AC_POS_Y);
        R(4) = R(28) + 172;
        LFS(2, R(28) + 212);
        LFS(1, R(3) + AC_POS_X);
        FS(4, F(3) + F(2));
        LFS(0, R(28) + 208);
        LFS(3, R(3) + AC_POS_Z);
        R(3) = R(28);
        FS(5, F(1) + F(0));
        LFS(2, R(28) + 216);
        LFS(1, R(28) + AC_POS_Y);
        FS(2, F(3) + F(2));
        LFS(0, R(28) + AC_POS_X);
        FS(1, F(4) - F(1));
        STFS(sp + 36, 5);
        FS(3, F(5) - F(0));
        LFS(0, KL_RO_2380);
        STFS(sp + 40, 4);
        STFS(sp + 44, 2);
        STFS(sp + 24, 3);
        STFS(sp + 28, 1);
        STFS(sp + 32, 0);
        BL(0x80A4C188u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
        NV_R(31, R(3) & 0xFFu);
        R(3) = sp + 24;
        BL(0x80A4C194u, PSVECMag_801C14C0);
        R(3) = gm_u32(R(28) + 2496);
        FU(31) = FU(1);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(3) - 1;
            gm_set_u32(R(28) + 2496, R(0));
        }
        R(0) = gm_u32(R(28) + 2496);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(28) + 840);
            cr_cmp_u(ctx, 0, R(0), R(31));
            if (!CR_BIT(ctx, 2)) {
                R(0) = 1;
                gm_set_u8(R(28) + 840, R(31));
                NV_R(29, 1);
                gm_set_u32(R(28) + 2492, R(0));
            } else {
                R(3) = R(28);
                R(4) = sp + 24;
                R(5) = 224;
                BL(0x80A4C1D4u, hle_fn_3_A9260);
                gm_set_u16(sp + 10, R(3));
                R(4) = sp + 10;
                NV_R(31, R(3));
                { uint32_t ea_ = R(4) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
                LFS(0, KL_RO_2528);
                FS(1, F(0) * F(1));
                BL(0x80A4C1F0u, hle_CosFIdx__Q24nw4r4mathFf);
                gm_set_u16(sp + 8, R(31));
                R(3) = sp + 8;
                FU(30) = FU(1);
                { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
                LFS(0, KL_RO_2528);
                FS(1, F(0) * F(1));
                BL(0x80A4C20Cu, hle_SinFIdx__Q24nw4r4mathFf);
                R(0) = gm_u8(R(28) + 840);
                FU(1) = FU(1) ^ 0x8000000000000000ull;
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    FU(30) = FU(30) ^ 0x8000000000000000ull;
                }
                LFS(0, KL_RO_2380);
                STFS(R(28) + AC_SPEED_X, 30);
                STFS(R(28) + AC_SPEED_Y, 1);
                STFS(R(28) + AC_SPEED_Z, 0);
                STFS(R(28) + 2464, 30);
                STFS(R(28) + 2468, 1);
                STFS(R(28) + 2472, 0);
            }
        } else {
            R(3) = R(28);
            R(4) = R(28) + 2464;
            R(5) = 224;
            BL(0x80A4C264u, hle_fn_3_A9260);
        }
        R(3) = R(28);
        BL(0x80A4C26Cu, hle_UpdateObjectPosBasedOnSpeedValues_real);
        LFS(0, KL_RO_2384);
        cr_fcmp(ctx, 0, F(31), F(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = gm_u32(R(28) + 2496);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = 40;
                gm_set_u32(R(28) + 2496, R(0));
            }
        }
        R(3) = R(29);
    }
}

/* 0x80A4C2C0: (by use) 2 calls to the row's own */
static void kl_fC2C0(GM_CTX) {
    I2_FN(0x80A4C2C0u);
    NV_R(31, R(3));
    BL(0x80A4C2D8u, hle_fn_3_A8EF0);
    R(0) = gm_u16(R(31) + 2566);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x80A4C2F4u, hle_fn_3_A8D00);
        }
    }
}

/* 0x80A4C310: (by use) calls CalculateDistanceFromActorsNextPosToFurthestPlayer, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, fn_800A79A0 */
static void kl_fC310(GM_CTX) {
    I2_FN(0x80A4C310u);
    gptr sp = gm_frame_sp;
    int skip_80A4C37C = 0;
    int skip_80A4C384 = 0;
    R(4) = sp + 16;
    NV_R(31, KL_RO_2270);
    NV_R(30, R(3));
    BL(0x80A4C338u, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(2, R(30) + AC_POS_X);
        LFS(1, KL_RO_2538);
        LFS(0, R(3) + AC_POS_X);
        FS(1, F(2) - F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) skip_80A4C37C = 1;
        if (!skip_80A4C37C) {
            R(0) = 0;
            gm_set_u8(R(30) + 840, R(0));
            skip_80A4C384 = 1;
        }
    }
    if (!skip_80A4C37C && !skip_80A4C384) {
        R(3) = R(30);
        R(4) = R(30) + 172;
        BL(0x80A4C34Cu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
        gm_set_u8(R(30) + 840, R(3));
        R(3) = 0;
        return;
    }
    if (!skip_80A4C384) {
        R(0) = 1;
        gm_set_u8(R(30) + 840, R(0));
    }
    R(4) = 0x80430000u;
    LFS(1, R(3) + AC_POS_Y);
    R(3) = gm_u32(D_80429F10);
    R(4) = sp + 8;
    R(5) = gm_u8(R(30) + 840);
    BL(0x80A4C39Cu, fn_800A79A0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), -1);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u8(R(30) + 840);
    R(4) = KL_RO_2530;
    LFS(3, R(30) + AC_POS_X);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(2, KL_RO_2520);
    LFS(1, R(4) + R(0));
    LFS(0, R(30) + AC_POS_Z);
    FS(1, F(3) + F(1));
    STFS(R(30) + 2464, 1);
    LFS(1, sp + 8);
    FS(1, F(2) + F(1));
    gm_set_u32(R(30) + 2504, R(3));
    R(3) = 1;
    STFS(R(30) + 2468, 1);
    STFS(R(30) + 2472, 0);
}

/* 0x80A4C400: (by use) no calls */
static void kl_fC400(GM_CTX) {
}

/* 0x80A4C410: initializeState_MagMove (daEnKiller_c::StateID_MagMove) */
static void kl_initializeState_MagMove(GM_CTX) {
    LFS(1, R(3) + AC_POS_X);
    R(5) = 0x80430000u;
    LFS(0, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_Z);
    STFS(R(3) + 2440, 1);
    LFS(1, R(3) + AC_POS_X);
    STFS(R(3) + 2444, 0);
    LFS(0, R(3) + AC_POS_Y);
    STFS(R(3) + 2448, 2);
    R(4) = gm_u32(D_80429E00);
    LFS(2, R(4) + 56);
    FS(1, F(1) - F(2));
    STFS(R(3) + 2440, 1);
    R(4) = gm_u32(D_80429E00);
    LFS(1, R(4) + 60);
    FS(0, F(1) - F(0));
    STFS(R(3) + 2444, 0);
}

/* 0x80A4C460: finalizeState_MagMove (daEnKiller_c::StateID_MagMove) */
static void kl_finalizeState_MagMove(GM_CTX) {
}

/* 0x80A4C470: executeState_MagMove (daEnKiller_c::StateID_MagMove) */
static void kl_executeState_MagMove(GM_CTX) {
    I2_FN(0x80A4C470u);
    NV_R(31, R(3));
    R(0) = gm_u16(R(3) + 2570);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(3) + 2152;
        BL(0x80A4C498u, addToList__13BasicColliderFv_800DAE80);
    }
    R(3) = R(31);
    BL(0x80A4C4A0u, hle_fn_3_A91C0);
    R(0) = gm_u32(R(31) + 2528);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(31) + 2440);
        R(3) = 0x80430000u;
        LFS(0, R(31) + AC_SPEED_X);
        FS(0, F(1) + F(0));
        STFS(R(31) + 2440, 0);
        R(3) = gm_u32(D_80429E00);
        LFS(1, R(3) + 56);
        FS(0, F(0) + F(1));
        STFS(R(31) + AC_POS_X, 0);
    } else {
        LFS(1, R(31) + AC_POS_X);
        LFS(0, R(31) + AC_SPEED_X);
        FS(0, F(1) + F(0));
        STFS(R(31) + AC_POS_X, 0);
    }
    R(0) = gm_u32(R(31) + 2532);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(31) + 2444);
        R(3) = 0x80430000u;
        LFS(0, R(31) + AC_SPEED_Y);
        FS(0, F(1) - F(0));
        STFS(R(31) + 2444, 0);
        R(3) = gm_u32(D_80429E00);
        LFS(1, R(3) + 60);
        FS(0, F(1) - F(0));
        STFS(R(31) + AC_POS_Y, 0);
    } else {
        LFS(1, R(31) + AC_POS_Y);
        LFS(0, R(31) + AC_SPEED_Y);
        FS(0, F(1) + F(0));
        STFS(R(31) + AC_POS_Y, 0);
    }
    R(3) = R(31);
    BL(0x80A4C530u, hle_fn_3_A8C40);
    R(3) = R(31);
    BL(0x80A4C538u, hle_fn_3_A94F0);
    R(3) = R(31);
    BL(0x80A4C540u, hle_fn_3_A9630);
    R(3) = R(31);
    BL(0x80A4C548u, hle_fn_3_A8380);
    R(12) = gm_u32(R(31) + 2152);
    R(3) = R(31) + 2152;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A4C55Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 2244;
    BL(0x80A4C564u, hle_clear__13ActivePhysicsFv);
}

/* 0x80A4C580: initializeState_Move (daEnKiller_c::StateID_Move) */
static void kl_initializeState_Move(GM_CTX) {
    LFS(1, R(3) + AC_POS_X);
    R(0) = 5;
    LFS(0, R(3) + AC_POS_Y);
    R(5) = 0x80430000u;
    LFS(2, R(3) + AC_POS_Z);
    STFS(R(3) + 2440, 1);
    LFS(1, R(3) + AC_POS_X);
    STFS(R(3) + 2444, 0);
    LFS(0, R(3) + AC_POS_Y);
    STFS(R(3) + 2448, 2);
    gm_set_u16(R(3) + 2570, R(0));
    R(4) = gm_u32(D_80429E00);
    LFS(2, R(4) + 56);
    FS(1, F(1) - F(2));
    STFS(R(3) + 2440, 1);
    R(4) = gm_u32(D_80429E00);
    LFS(1, R(4) + 60);
    FS(0, F(1) - F(0));
    STFS(R(3) + 2444, 0);
    hle_fn_3_A8B20(ctx, base); return;
}

/* 0x80A4C5D0: finalizeState_Move (daEnKiller_c::StateID_Move) */
static void kl_finalizeState_Move(GM_CTX) {
}

/* 0x80A4C5E0: executeState_Move (daEnKiller_c::StateID_Move) */
static void kl_executeState_Move(GM_CTX) {
    I2_FN(0x80A4C5E0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(0) = gm_u16(R(3) + 2570);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(3) + 328;
        BL(0x80A4C60Cu, hle_ActivePhysics_AddToList);
    }
    R(3) = R(30);
    BL(0x80A4C614u, hle_fn_3_A91C0);
    R(0) = gm_u32(R(30) + 2508);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        R(0) = gm_u32(R(30) + 2512);
        LFS(1, R(30) + AC_SPEED_X);
        LFS(0, KL_RO_23E0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        FS(0, F(1) * F(0));
        STFS(R(30) + AC_SPEED_X, 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = 1;
            BL(0x80A4C64Cu, hle_fn_3_A8B40);
            R(0) = gm_u32(R(30) + 2520);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
            if (CR_BIT(ctx, 2)) {
                R(0) = 1;
                gm_set_u32(R(30) + 2520, R(0));
                LFS(0, R(30) + 2484);
                R(3) = 0x80AF0000u;
                LFS(1, R(30) + 2480);
                R(3) = KL_DATA_674C;
                LFS(2, R(30) + 2476);
                R(5) = sp + 16;
                STFS(sp + 16, 2);
                R(4) = 0;
                R(6) = 0;
                R(7) = 0;
                STFS(sp + 20, 1);
                STFS(sp + 24, 0);
                LFS(0, R(30) + AC_POS_Z);
                STFS(sp + 24, 0);
                BL(0x80A4C69Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
                R(4) = 0x80430000u;
                R(3) = sp + 8;
                NV_R(31, gm_u32(D_80429D5C));
                R(4) = R(30) + 172;
                BL(0x80A4C6B0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(31);
                R(5) = sp + 8;
                R(4) = 447;
                R(6) = 0;
                BL(0x80A4C6C4u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
            }
        }
    }
    R(0) = gm_u32(R(30) + 2528);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(30) + 2440);
        R(3) = 0x80430000u;
        LFS(0, R(30) + AC_SPEED_X);
        FS(0, F(1) + F(0));
        STFS(R(30) + 2440, 0);
        R(3) = gm_u32(D_80429E00);
        LFS(1, R(3) + 56);
        FS(0, F(0) + F(1));
        STFS(R(30) + AC_POS_X, 0);
    } else {
        LFS(1, R(30) + AC_POS_X);
        LFS(0, R(30) + AC_SPEED_X);
        FS(0, F(1) + F(0));
        STFS(R(30) + AC_POS_X, 0);
    }
    R(0) = gm_u32(R(30) + 2532);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(30) + 2444);
        R(3) = 0x80430000u;
        LFS(0, R(30) + AC_SPEED_Y);
        FS(0, F(1) - F(0));
        STFS(R(30) + 2444, 0);
        R(3) = gm_u32(D_80429E00);
        LFS(1, R(3) + 60);
        FS(0, F(1) - F(0));
        STFS(R(30) + AC_POS_Y, 0);
    } else {
        LFS(1, R(30) + AC_POS_Y);
        LFS(0, R(30) + AC_SPEED_Y);
        FS(0, F(1) + F(0));
        STFS(R(30) + AC_POS_Y, 0);
    }
    R(3) = R(30);
    BL(0x80A4C754u, hle_fn_3_A8B70);
    R(3) = R(30);
    BL(0x80A4C75Cu, hle_fn_3_A94F0);
    R(3) = R(30);
    BL(0x80A4C764u, hle_fn_3_A9630);
}

/* 0x80A4C780: initializeState_SearchMove (daEnKiller_c::StateID_SearchMove) */
static void kl_initializeState_SearchMove(GM_CTX) {
    R(5) = gm_u8(R(3) + 840);
    R(4) = 0x80AD0000u;
    R(0) = 35;
    gm_set_u16(R(3) + 2562, R(0));
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(4) = KL_RO_22A8;
    LFS(0, R(4) + R(0));
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + 244, 0);
    hle_fn_3_A8B20(ctx, base); return;
}

/* 0x80A4C7B0: finalizeState_SearchMove (daEnKiller_c::StateID_SearchMove) */
static void kl_finalizeState_SearchMove(GM_CTX) {
}

/* 0x80A4C7C0: executeState_SearchMove (daEnKiller_c::StateID_SearchMove) */
static void kl_executeState_SearchMove(GM_CTX) {
    I2_FN(0x80A4C7C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, KL_RO_2270);
    NV_R(29, R(3));
    R(4) = gm_u16(R(3) + 2562);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u16(R(3) + 2562, R(0));
    }
    R(0) = gm_u32(R(3) + 2508);
    NV_R(30, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 2512);
        NV_R(30, 1);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(29);
            R(4) = 1;
            BL(0x80A4C824u, hle_fn_3_A8B40);
        }
    }
    R(0) = gm_u16(R(29) + 2562);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(29);
        R(4) = R(30);
        BL(0x80A4C83Cu, hle_fn_3_A9300);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(29);
            R(4) = 2;
            BL(0x80A4C850u, hle_fn_3_A8B40);
        }
        R(3) = R(29);
        BL(0x80A4C858u, hle_fn_3_A91F0);
    } else {
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(29) + 2544);
            R(0) = 0x43300000u;
            gm_set_u32(sp + 12, R(3));
            { uint32_t ea_ = KL_RO_23C8; FU(3) = ld64(base, ea_); }
            gm_set_u32(sp + 8, R(0));
            LFS(1, KL_RO_2394);
            { uint32_t ea_ = sp + 8; FU(2) = ld64(base, ea_); }
            LFS(0, KL_RO_2504);
            FS(2, F(2) - F(3));
            FS(1, F(1) * F(2));
            FS(0, F(0) - F(1));
            STFS(R(29) + AC_POS_Z, 0);
        }
        R(0) = gm_u8(R(29) + 840);
        R(4) = KL_RO_22A8;
        R(3) = R(29);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(0, R(4) + R(0));
        STFS(R(29) + AC_SPEED_X, 0);
        STFS(R(29) + 244, 0);
        BL(0x80A4C8B4u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    }
    R(3) = R(29);
    BL(0x80A4C8BCu, hle_fn_3_A8A10);
    R(3) = R(29);
    BL(0x80A4C8C4u, hle_fn_3_A94F0);
    R(3) = R(29);
    BL(0x80A4C8CCu, hle_fn_3_A9630);
    R(12) = gm_u32(R(29) + 1472);
    R(3) = R(29) + 1472;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A4C8E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A4C8F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A4C910: initializeState_SearchMagMove (daEnKiller_c::StateID_SearchMagMove) */
static void kl_initializeState_SearchMagMove(GM_CTX) {
    R(5) = gm_u8(R(3) + 840);
    R(4) = 0x80AD0000u;
    R(0) = 16;
    gm_set_u16(R(3) + 2562, R(0));
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(4) = KL_RO_22A8;
    LFS(0, R(4) + R(0));
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + 244, 0);
}

/* 0x80A4C940: finalizeState_SearchMagMove (daEnKiller_c::StateID_SearchMagMove) */
static void kl_finalizeState_SearchMagMove(GM_CTX) {
}

/* 0x80A4C950: executeState_SearchMagMove (daEnKiller_c::StateID_SearchMagMove) */
static void kl_executeState_SearchMagMove(GM_CTX) {
    I2_FN(0x80A4C950u);
    gptr sp = gm_frame_sp;
    NV_R(31, KL_RO_2270);
    NV_R(30, R(3));
    R(0) = gm_u16(R(3) + 2570);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(3) + 2152;
        BL(0x80A4C984u, addToList__13BasicColliderFv_800DAE80);
    }
    R(0) = gm_u8(R(30) + 2585);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        LFS(3, R(30) + 2468);
        R(3) = sp + 16;
        LFS(0, R(30) + AC_POS_Y);
        LFS(2, R(30) + 2464);
        LFS(1, R(30) + AC_POS_X);
        FS(3, F(3) - F(0));
        LFS(0, KL_RO_2380);
        FS(1, F(2) - F(1));
        STFS(sp + 20, 3);
        STFS(sp + 16, 1);
        STFS(sp + 24, 0);
        BL(0x80A4C9C0u, hle_fn_80170A00);
        LFS(2, sp + 16);
        R(3) = R(30);
        LFS(4, KL_RO_2384);
        LFS(1, sp + 24);
        FS(3, F(2) * F(4));
        LFS(0, sp + 20);
        FS(1, F(1) * F(4));
        FS(2, F(0) * F(4));
        STFS(sp + 16, 3);
        LFS(0, KL_RO_2380);
        STFS(sp + 20, 2);
        STFS(sp + 24, 1);
        STFS(R(30) + AC_SPEED_X, 3);
        STFS(R(30) + AC_SPEED_Y, 2);
        STFS(R(30) + AC_SPEED_Z, 0);
        BL(0x80A4CA00u, hle_UpdateObjectPosBasedOnSpeedValues_real);
        LFS(3, R(30) + 2464);
        LFS(0, R(30) + AC_POS_X);
        LFS(2, R(30) + 2468);
        FS(4, F(3) - F(0));
        LFS(1, R(30) + AC_POS_Y);
        LFS(0, KL_RO_2384);
        FS(1, F(2) - F(1));
        FU(4) = FU(4) & ~0x8000000000000000ull;
        FU(5) = FU(1) & ~0x8000000000000000ull;
        F(1) = frsp(F(4));
        F(4) = frsp(F(5));
        STFS(sp + 8, 1);
        cr_fcmp(ctx, 0, F(1), F(0));
        STFS(sp + 12, 4);
        if (CR_BIT(ctx, 0)) {
            cr_fcmp(ctx, 0, F(4), F(0));
            if (CR_BIT(ctx, 0)) {
                R(0) = gm_u8(R(30) + 840);
                R(4) = 1;
                LFS(0, KL_RO_2540);
                R(3) = KL_RO_22A8;
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                STFS(R(30) + AC_POS_X, 3);
                LFS(1, R(3) + R(0));
                STFS(R(30) + AC_POS_Y, 2);
                gm_set_u8(R(30) + 2585, R(4));
                STFS(R(30) + 244, 1);
                STFS(R(30) + 284, 0);
            }
        }
    } else {
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 2)) {
            LFS(2, R(30) + AC_SPEED_Y);
            LFS(1, KL_RO_2380);
            cr_fcmp(ctx, 0, F(2), F(1));
            if (!CR_BIT(ctx, 2)) {
                LFS(0, KL_RO_2544);
                FS(0, F(2) - F(0));
                cr_fcmp(ctx, 0, F(0), F(1));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    FU(0) = FU(1);
                }
                STFS(R(30) + AC_SPEED_Y, 0);
            }
            R(3) = R(30);
            BL(0x80A4CAB0u, hle_HandleXSpeed);
            R(3) = R(30);
            BL(0x80A4CAB8u, hle_UpdateObjectPosBasedOnSpeedValues_real);
        }
    }
    R(3) = R(30);
    BL(0x80A4CAC0u, hle_fn_3_A8C40);
    R(3) = R(30);
    BL(0x80A4CAC8u, hle_fn_3_A94F0);
    R(3) = R(30);
    BL(0x80A4CAD0u, hle_fn_3_A9630);
    R(3) = R(30);
    BL(0x80A4CAD8u, hle_fn_3_A8380);
    R(12) = gm_u32(R(30) + 2152);
    R(3) = R(30) + 2152;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A4CAECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 2244;
    BL(0x80A4CAF4u, hle_clear__13ActivePhysicsFv);
    R(12) = gm_u32(R(30) + 1516);
    R(3) = R(30) + 1516;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A4CB08u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A4CB20: initializeState_DieBigFall (vtable + 0x184) */
static void kl_initializeState_DieBigFall(GM_CTX) {
    I2_FN(0x80A4CB20u);
    NV_R(31, R(3));
    BL(0x80A4CB38u, hle_dieFall_Begin__5dEn_cFv);
    R(0) = gm_u16(R(31) + 2572);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31) + 2152;
        BL(0x80A4CB4Cu, fn_800DAED0);
        R(3) = R(31) + 2244;
        BL(0x80A4CB54u, hle_removeFromList__13ActivePhysicsFv);
    }
    R(0) = gm_u32(R(31) + 2548);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(0, KL_RO_2384);
        STFS(R(31) + AC_SCALE_X, 0);
        STFS(R(31) + AC_SCALE_Y, 0);
        STFS(R(31) + AC_SCALE_Z, 0);
    }
    R(0) = gm_u32(R(31) + 2540);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 2548);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 2)) {
            R(4) = 0x80AD0000u;
            R(3) = R(31) + 1472;
            LFS(1, KL_RO_2380);
            R(4) = 0;
            BL(0x80A4CBA0u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
        } else {
            R(4) = 0x80AD0000u;
            R(3) = R(31) + 1516;
            LFS(1, KL_RO_2380);
            R(4) = 0;
            BL(0x80A4CBB8u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
        }
    }
}

/* 0x80A4CBD0: finalizeState_DieBigFall (vtable + 0x18C) */
static void kl_finalizeState_DieBigFall(GM_CTX) {
    hle_dieFumi_End__5dEn_cFv(ctx, base); return;
}

/* 0x80A4CBE0: executeState_DieBigFall (vtable + 0x188) */
static void kl_executeState_DieBigFall(GM_CTX) {
    dieFall_Execute__5dEn_cFv_800A1830(ctx, base); return;
}

/* 0x80A4CBF0: initializeState_DieOther (vtable + 0x1C0) */
static void kl_initializeState_DieOther(GM_CTX) {
    I2_FN(0x80A4CBF0u);
    NV_R(31, R(3));
    BL(0x80A4CC08u, hle_dieFall_Begin__5dEn_cFv);
    R(0) = gm_u16(R(31) + 2572);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31) + 2152;
        BL(0x80A4CC1Cu, fn_800DAED0);
        R(3) = R(31) + 2244;
        BL(0x80A4CC24u, hle_removeFromList__13ActivePhysicsFv);
    }
    R(0) = gm_u32(R(31) + 2548);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(0, KL_RO_2384);
        STFS(R(31) + AC_SCALE_X, 0);
        STFS(R(31) + AC_SCALE_Y, 0);
        STFS(R(31) + AC_SCALE_Z, 0);
    }
    R(0) = gm_u32(R(31) + 2540);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 2548);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 2)) {
            R(4) = 0x80AD0000u;
            R(3) = R(31) + 1472;
            LFS(1, KL_RO_2380);
            R(4) = 0;
            BL(0x80A4CC70u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
        } else {
            R(4) = 0x80AD0000u;
            R(3) = R(31) + 1516;
            LFS(1, KL_RO_2380);
            R(4) = 0;
            BL(0x80A4CC88u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
        }
    }
}

/* 0x80A4CCA0: finalizeState_DieOther (vtable + 0x1C8) */
static void kl_finalizeState_DieOther(GM_CTX) {
    hle_dieFumi_End__5dEn_cFv(ctx, base); return;
}

/* 0x80A4CCB0: executeState_DieOther (vtable + 0x1C4) */
static void kl_executeState_DieOther(GM_CTX) {
    I2_FN(0x80A4CCB0u);
    NV_R(31, R(3));
    R(4) = gm_u8(R(3) + 840);
    R(0) = gm_u8(R(3) + 1113);
    cr_cmp_u(ctx, 0, R(4), R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        R(5) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
        R(0) = (uint32_t)gm_s16(D_8042C2DC);
        R(0) = R(5) + R(0);
        gm_set_u16(R(3) + AC_ANGLE_X, R(0));
    } else {
        R(4) = 0x80430000u;
        R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
        R(4) = (uint32_t)gm_s16(D_8042C2DC);
        R(0) = R(0) - R(4);
        gm_set_u16(R(3) + AC_ANGLE_X, R(0));
    }
    R(3) = R(31);
    BL(0x80A4CD08u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A4CD10u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x80A4CD18u, hle_fn_3_A9160);
}

/* 0x80A4CD30: initializeState_DieGoal (vtable + 0x1B4) */
static void kl_initializeState_DieGoal(GM_CTX) {
}

/* 0x80A4CD40: finalizeState_DieGoal (vtable + 0x1BC) */
static void kl_finalizeState_DieGoal(GM_CTX) {
    hle_dieGoal_End__5dEn_cFv(ctx, base); return;
}

/* 0x80A4CD50: executeState_DieGoal (vtable + 0x1B8) */
static void kl_executeState_DieGoal(GM_CTX) {
    hle_dieGoal_Execute__5dEn_cFv(ctx, base); return;
}

/* 0x80A4CD60: initializeState_DieFumi (vtable + 0x16C) */
static void kl_initializeState_DieFumi(GM_CTX) {
    I2_FN(0x80A4CD60u);
    NV_R(31, R(3));
    BL(0x80A4CD78u, dieFumi_Begin__5dEn_cFv_800A1470);
    R(0) = gm_u32(R(31) + 2540);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 2548);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 2)) {
            R(4) = 0x80AD0000u;
            R(3) = R(31) + 1472;
            LFS(1, KL_RO_2380);
            R(4) = 0;
            BL(0x80A4CDA4u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
        } else {
            R(4) = 0x80AD0000u;
            R(3) = R(31) + 1516;
            LFS(1, KL_RO_2380);
            R(4) = 0;
            BL(0x80A4CDBCu, hle_setFrameForEntry__Q23m3d8anmClrFfi);
        }
    }
}

/* 0x80A4CDD0: finalizeState_DieFumi (vtable + 0x174) */
static void kl_finalizeState_DieFumi(GM_CTX) {
    hle_fn_800A15F0(ctx, base); return;
}

/* 0x80A4CDE0: executeState_DieFumi (vtable + 0x170) */
static void kl_executeState_DieFumi(GM_CTX) {
    I2_FN(0x80A4CDE0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2500);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        R(4) = gm_u8(R(3) + 840);
        R(0) = gm_u8(R(3) + 1113);
        cr_cmp_u(ctx, 0, R(4), R(0));
        if (!CR_BIT(ctx, 2)) {
            R(4) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
            R(0) = R(4) - 768;
            gm_set_u16(R(3) + AC_ANGLE_X, R(0));
        } else {
            R(4) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
            R(0) = R(4) + 768;
            gm_set_u16(R(3) + AC_ANGLE_X, R(0));
        }
    } else {
        R(4) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
        R(0) = R(4) + 768;
        gm_set_u16(R(3) + AC_ANGLE_X, R(0));
    }
    R(3) = R(31);
    BL(0x80A4CE44u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A4CE4Cu, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x80A4CE54u, hle_fn_3_A9160);
}

/* 0x80A4CE70: initializeState_DieFall (vtable + 0x178) */
static void kl_initializeState_DieFall(GM_CTX) {
    hle_dieFall_Begin__5dEn_cFv(ctx, base); return;
}

/* 0x80A4CE80: finalizeState_DieFall (vtable + 0x180) */
static void kl_finalizeState_DieFall(GM_CTX) {
    hle_dieFumi_End__5dEn_cFv(ctx, base); return;
}

/* 0x80A4CE90: executeState_DieFall (vtable + 0x17C) */
static void kl_executeState_DieFall(GM_CTX) {
    I2_FN(0x80A4CE90u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(6) = gm_u8(R(3) + 1113);
    R(0) = gm_u8(R(3) + 840);
    cr_cmp_u(ctx, 0, R(0), R(6));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80AD0000u;
        R(5) = 0x80430000u;
        R(0) = rotl32(R(6), 1) & 0x1FEu;
        R(5) = (uint32_t)gm_s16(D_8042C2DC);
        R(4) = KL_RO_2548;
        R(0) = (uint32_t)gm_s16(R(4) + R(0));
        R(0) = (uint32_t)-(int32_t)R(0);
        R(6) = (uint32_t)(int16_t)R(0);
    } else {
        R(5) = 0x80430000u;
        R(4) = 0x80AD0000u;
        R(5) = (uint32_t)gm_s16(D_8042C2DC);
        R(0) = rotl32(R(6), 1) & 0x1FEu;
        R(4) = KL_RO_2548;
        R(6) = (uint32_t)gm_s16(R(4) + R(0));
        R(0) = (uint32_t)-(int32_t)R(5);
        R(5) = (uint32_t)(int16_t)R(0);
    }
    R(0) = gm_u8(R(3) + 1117);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(5) ^ 0x80000000u;
        R(0) = 0x43300000u;
        gm_set_u32(sp + 12, R(4));
        R(5) = 0x80AD0000u;
        { uint32_t ea_ = KL_RO_2510; FU(2) = ld64(base, ea_); }
        R(4) = 0x80430000u;
        gm_set_u32(sp + 8, R(0));
        LFS(0, D_8042C1C4);
        { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
        FS(1, F(1) - F(2));
        FS(0, F(1) * F(0));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
        R(5) = gm_u32(sp + 20);
    }
    R(4) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
    R(4) = R(4) + R(5);
    gm_set_u16(R(3) + AC_ANGLE_X, R(4));
    R(0) = R(0) + R(6);
    gm_set_u16(R(3) + AC_ANGLE_Y, R(0));
    R(3) = R(31);
    BL(0x80A4CF5Cu, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A4CF64u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x80A4CF6Cu, hle_fn_3_A9160);
}

/* 0x80A4CF80: initializeState_EatOut (vtable + 0x1E4) */
static void kl_initializeState_EatOut(GM_CTX) {
    R(0) = 5;
    gm_set_u32(R(3) + 2488, R(0));
    hle_fn_3_A97B0(ctx, base); return;
}

/* 0x80A4CF90: finalizeState_EatOut (vtable + 0x1EC) */
static void kl_finalizeState_EatOut(GM_CTX) {
}

/* 0x80A4CFA0: executeState_EatOut (vtable + 0x1E8) */
static void kl_executeState_EatOut(GM_CTX) {
    I2_FN(0x80A4CFA0u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 2488);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 2488, R(0));
    }
    R(0) = gm_u32(R(3) + 2488);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 156);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A4CFE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
    BL(0x80A4CFF0u, hle_fn_3_A9810);
}

/* 0x80A4D010: (by use) no calls */
static void kl_fD010(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        R(4) = gm_u32(D_80429F10);
        R(0) = gm_u16(R(4) + 328);
        cr_cmp_u(ctx, 0, R(0), R(3));
        if (!CR_BIT(ctx, 0)) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80A4D040: (by use) calls create; 1 call to the row's own */
static void kl_fD040(GM_CTX) {
    I2_FN(0x80A4D040u);
    R(0) = 0;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = R(6);
    gm_set_u8(R(5) + 0, R(0));
    BL(0x80A4D074u, hle_fn_3_AA240);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        R(0) = 1;
        gm_set_u8(R(31) + 0, R(0));
        R(4) = R(30);
        R(5) = R(29);
        R(3) = 127;
        R(6) = 0;
        R(7) = 0;
        BL(0x80A4D0A4u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    }
}

/* 0x80A4D0C0: (by use) calls create */
static void kl_fD0C0(GM_CTX) {
    R(5) = R(3);
    R(3) = 129;
    R(6) = 0;
    R(7) = 0;
    hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc(ctx, base); return;
}

/* 0x80A4D0E0: (by use) calls create; 1 call to the row's own */
static void kl_fD0E0(GM_CTX) {
    I2_FN(0x80A4D0E0u);
    R(0) = 0;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = R(6);
    gm_set_u8(R(5) + 0, R(0));
    BL(0x80A4D114u, hle_fn_3_AA240);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        R(0) = 1;
        gm_set_u8(R(31) + 0, R(0));
        R(4) = R(30);
        R(5) = R(29);
        R(3) = 128;
        R(6) = 0;
        R(7) = 0;
        BL(0x80A4D144u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    }
}

/* 0x80A4D160: (by use) calls create */
static void kl_fD160(GM_CTX) {
    R(5) = R(3);
    R(3) = 130;
    R(6) = 0;
    R(7) = 0;
    hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc(ctx, base); return;
}

/* 0x80A4D180: playEnemyDownSound2 (vtable + 0x210) (dEn_c's slot: playEnemyDownSound2) */
static void kl_playEnemyDownSound2(GM_CTX) {
}

/* 0x80A4D190: hitCallback_Fire (vtable + 0x130) */
static void kl_hitCallback_Fire(GM_CTX) {
    I2_FN(0x80A4D190u);
    BL(0x80A4D1A0u, fn_80097E50);
    R(3) = 1;
}

/* 0x80A4D1C0: dtor (vtable + 0x48) */
static void kl_dtor(GM_CTX) {
    I2_FN(0x80A4D1C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 2244;
        BL(0x80A4D1F4u, hle___dt__13ActivePhysicsFv);
        { uint32_t a_ = R(29); R(3) = a_ + 0x868u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A4D204u, __dt__13BasicColliderFv_800DAE00);
        }
        { uint32_t a_ = R(29); R(31) = a_ + 0x740u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80330000u;
            R(3) = R(31);
            R(4) = D_80329958;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x80A4D220u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x80A4D234u, hle___dt__Q23EGG6EffectFv);
            }
        }
        { uint32_t a_ = R(29); R(31) = a_ + 0x618u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80330000u;
            R(3) = R(31);
            R(4) = D_80329958;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x80A4D250u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x80A4D264u, hle___dt__Q23EGG6EffectFv);
            }
        }
        R(3) = R(29) + 1516;
        R(4) = -1;
        BL(0x80A4D270u, hle___dt__Q23m3d8anmClr_cFv);
        R(3) = R(29) + 1472;
        R(4) = -1;
        BL(0x80A4D27Cu, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A4D28Cu, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(29) + 1348;
        R(4) = -1;
        BL(0x80A4D298u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1316;
        R(4) = -1;
        BL(0x80A4D2A4u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x80A4D2B0u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80A4D2C0u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80A4D2E0: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, killer_static_init_4d2e0: static initialiser of daEnKiller_c: its state objects MagMove 0x80B17B70, Move 0x80B17BB0, SearchMove 0x80B17BF0, SearchMagMove 0x80B17C30, and the virtual states DieBigFall 0x80B17C6C, DieGoal 0x80B17CAC, EatOut 0x80B17CEC, DieOther 0x80B17D2C, DieFumi 0x80B17D6C, DieFall 0x80B17DAC on dEn_c's, each named (0x80AF6B60..) and registered for destruction) */
static void kl_staticInit(GM_CTX) {
    I2_FN(0x80A4D2E0u);
    gptr sp = gm_frame_sp;
    NV_R(28, 0x80AF0000u);
    NV_R(29, 0x80B10000u);
    NV_R(28, KL_PROFILE);
    R(3) = KL_PTMF;
    NV_R(25, gm_u32(KL_PTMF));
    R(6) = KL_PTMF + 12;
    R(5) = KL_PTMF + 24;
    R(12) = gm_u32(KL_PTMF + 4);
    NV_R(29, KL_BSS_7B60);
    R(11) = gm_u32(KL_PTMF + 8);
    R(4) = KL_STR_MAGMOVE;
    R(10) = gm_u32(KL_PTMF + 12);
    R(3) = KL_BSS_7B70;
    R(9) = gm_u32(KL_PTMF + 16);
    R(8) = gm_u32(KL_PTMF + 20);
    R(7) = gm_u32(KL_PTMF + 24);
    R(6) = gm_u32(KL_PTMF + 28);
    R(0) = gm_u32(KL_PTMF + 32);
    gm_set_u32(sp + 332, R(25));
    gm_set_u32(sp + 336, R(12));
    gm_set_u32(sp + 340, R(11));
    gm_set_u32(sp + 344, R(10));
    gm_set_u32(sp + 348, R(9));
    gm_set_u32(sp + 352, R(8));
    gm_set_u32(sp + 356, R(7));
    gm_set_u32(sp + 360, R(6));
    gm_set_u32(sp + 364, R(0));
    BL(0x80A4D364u, hle___ct__12dStateBase_cFPCc);
    NV_R(31, 0x80AF0000u);
    R(3) = KL_BSS_7B70;
    NV_R(25, gm_u32(sp + 356));
    NV_R(31, KL_DATA_6CDC);
    R(12) = gm_u32(sp + 360);
    NV_R(30, 0x80A50000u);
    R(11) = gm_u32(sp + 364);
    R(4) = D_80A4DAF0;
    R(10) = gm_u32(sp + 344);
    R(5) = KL_BSS_7B60;
    R(9) = gm_u32(sp + 348);
    R(8) = gm_u32(sp + 352);
    R(7) = gm_u32(sp + 332);
    R(6) = gm_u32(sp + 336);
    R(0) = gm_u32(sp + 340);
    gm_set_u32(KL_BSS_7B70, R(31));
    gm_set_u32(KL_BSS_7B7C, R(25));
    gm_set_u32(KL_BSS_7B80, R(12));
    gm_set_u32(KL_BSS_7B84, R(11));
    gm_set_u32(KL_BSS_7B88, R(10));
    gm_set_u32(KL_BSS_7B8C, R(9));
    gm_set_u32(KL_BSS_7B90, R(8));
    gm_set_u32(KL_BSS_7B94, R(7));
    gm_set_u32(KL_BSS_7B98, R(6));
    gm_set_u32(KL_BSS_7B9C, R(0));
    BL(0x80A4D3CCu, __register_global_object_809A2E40);
    R(3) = KL_PTMF + 36;
    R(6) = KL_PTMF + 48;
    R(5) = KL_PTMF + 60;
    NV_R(25, gm_u32(KL_PTMF + 36));
    R(12) = gm_u32(KL_PTMF + 40);
    R(4) = KL_STR_MOVE;
    R(11) = gm_u32(KL_PTMF + 44);
    R(3) = KL_BSS_7BB0;
    R(10) = gm_u32(KL_PTMF + 48);
    R(9) = gm_u32(KL_PTMF + 52);
    R(8) = gm_u32(KL_PTMF + 56);
    R(7) = gm_u32(KL_PTMF + 60);
    R(6) = gm_u32(KL_PTMF + 64);
    R(0) = gm_u32(KL_PTMF + 68);
    gm_set_u32(sp + 296, R(25));
    gm_set_u32(sp + 300, R(12));
    gm_set_u32(sp + 304, R(11));
    gm_set_u32(sp + 308, R(10));
    gm_set_u32(sp + 312, R(9));
    gm_set_u32(sp + 316, R(8));
    gm_set_u32(sp + 320, R(7));
    gm_set_u32(sp + 324, R(6));
    gm_set_u32(sp + 328, R(0));
    BL(0x80A4D42Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = KL_BSS_7BB0;
    NV_R(25, gm_u32(sp + 320));
    R(12) = gm_u32(sp + 324);
    R(4) = D_80A4DAF0;
    R(11) = gm_u32(sp + 328);
    R(5) = KL_BSS_7BA0;
    R(10) = gm_u32(sp + 308);
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
    gm_set_u32(KL_BSS_7BB0, R(31));
    gm_set_u32(KL_BSS_7BBC, R(25));
    gm_set_u32(KL_BSS_7BC0, R(12));
    gm_set_u32(KL_BSS_7BC4, R(11));
    gm_set_u32(KL_BSS_7BC8, R(10));
    gm_set_u32(KL_BSS_7BCC, R(9));
    gm_set_u32(KL_BSS_7BD0, R(8));
    gm_set_u32(KL_BSS_7BD4, R(7));
    gm_set_u32(KL_BSS_7BD8, R(6));
    gm_set_u32(KL_BSS_7BDC, R(0));
    BL(0x80A4D488u, __register_global_object_809A2E40);
    R(3) = KL_PTMF + 72;
    R(6) = KL_PTMF + 84;
    R(5) = KL_PTMF + 96;
    NV_R(25, gm_u32(KL_PTMF + 72));
    R(12) = gm_u32(KL_PTMF + 76);
    R(4) = KL_STR_SEARCHMOVE;
    R(11) = gm_u32(KL_PTMF + 80);
    R(3) = KL_BSS_7BF0;
    R(10) = gm_u32(KL_PTMF + 84);
    R(9) = gm_u32(KL_PTMF + 88);
    R(8) = gm_u32(KL_PTMF + 92);
    R(7) = gm_u32(KL_PTMF + 96);
    R(6) = gm_u32(KL_PTMF + 100);
    R(0) = gm_u32(KL_PTMF + 104);
    gm_set_u32(sp + 260, R(25));
    gm_set_u32(sp + 264, R(12));
    gm_set_u32(sp + 268, R(11));
    gm_set_u32(sp + 272, R(10));
    gm_set_u32(sp + 276, R(9));
    gm_set_u32(sp + 280, R(8));
    gm_set_u32(sp + 284, R(7));
    gm_set_u32(sp + 288, R(6));
    gm_set_u32(sp + 292, R(0));
    BL(0x80A4D4E8u, hle___ct__12dStateBase_cFPCc);
    R(3) = KL_BSS_7BF0;
    NV_R(25, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = D_80A4DAF0;
    R(11) = gm_u32(sp + 292);
    R(5) = KL_BSS_7BE0;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
    gm_set_u32(KL_BSS_7BF0, R(31));
    gm_set_u32(KL_BSS_7BFC, R(25));
    gm_set_u32(KL_BSS_7C00, R(12));
    gm_set_u32(KL_BSS_7C04, R(11));
    gm_set_u32(KL_BSS_7C08, R(10));
    gm_set_u32(KL_BSS_7C0C, R(9));
    gm_set_u32(KL_BSS_7C10, R(8));
    gm_set_u32(KL_BSS_7C14, R(7));
    gm_set_u32(KL_BSS_7C18, R(6));
    gm_set_u32(KL_BSS_7C1C, R(0));
    BL(0x80A4D544u, __register_global_object_809A2E40);
    R(3) = KL_PTMF + 108;
    R(6) = KL_PTMF + 120;
    R(5) = KL_PTMF + 132;
    NV_R(25, gm_u32(KL_PTMF + 108));
    R(12) = gm_u32(KL_PTMF + 112);
    R(4) = KL_STR_SEARCHMAGMOVE;
    R(11) = gm_u32(KL_PTMF + 116);
    R(3) = KL_BSS_7C30;
    R(10) = gm_u32(KL_PTMF + 120);
    R(9) = gm_u32(KL_PTMF + 124);
    R(8) = gm_u32(KL_PTMF + 128);
    R(7) = gm_u32(KL_PTMF + 132);
    R(6) = gm_u32(KL_PTMF + 136);
    R(0) = gm_u32(KL_PTMF + 140);
    gm_set_u32(sp + 224, R(25));
    gm_set_u32(sp + 228, R(12));
    gm_set_u32(sp + 232, R(11));
    gm_set_u32(sp + 236, R(10));
    gm_set_u32(sp + 240, R(9));
    gm_set_u32(sp + 244, R(8));
    gm_set_u32(sp + 248, R(7));
    gm_set_u32(sp + 252, R(6));
    gm_set_u32(sp + 256, R(0));
    BL(0x80A4D5A4u, hle___ct__12dStateBase_cFPCc);
    R(3) = KL_BSS_7C30;
    NV_R(25, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = D_80A4DAF0;
    R(11) = gm_u32(sp + 256);
    R(5) = KL_BSS_7C20;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(KL_BSS_7C30, R(31));
    gm_set_u32(KL_BSS_7C3C, R(25));
    gm_set_u32(KL_BSS_7C40, R(12));
    gm_set_u32(KL_BSS_7C44, R(11));
    gm_set_u32(KL_BSS_7C48, R(10));
    gm_set_u32(KL_BSS_7C4C, R(9));
    gm_set_u32(KL_BSS_7C50, R(8));
    gm_set_u32(KL_BSS_7C54, R(7));
    gm_set_u32(KL_BSS_7C58, R(6));
    gm_set_u32(KL_BSS_7C5C, R(0));
    BL(0x80A4D600u, __register_global_object_809A2E40);
    R(5) = KL_DATA_6A88;
    R(4) = KL_DATA_6A94;
    R(3) = KL_DATA_6AA0;
    R(11) = gm_u32(KL_DATA_6A88);
    R(10) = gm_u32(KL_DATA_6A8C);
    NV_R(25, KL_STR_DIEBIGFALL);
    R(9) = gm_u32(KL_DATA_6A90);
    R(8) = gm_u32(KL_DATA_6A94);
    R(7) = gm_u32(KL_DATA_6A98);
    R(6) = gm_u32(KL_DATA_6A9C);
    R(5) = gm_u32(KL_DATA_6AA0);
    R(4) = gm_u32(KL_DATA_6AA4);
    R(0) = gm_u32(KL_DATA_6AA8);
    gm_set_u32(sp + 188, R(11));
    gm_set_u32(sp + 192, R(10));
    gm_set_u32(sp + 196, R(9));
    gm_set_u32(sp + 200, R(8));
    gm_set_u32(sp + 204, R(7));
    gm_set_u32(sp + 208, R(6));
    gm_set_u32(sp + 212, R(5));
    gm_set_u32(sp + 216, R(4));
    gm_set_u32(sp + 220, R(0));
    BL(0x80A4D65Cu, hle_fn_3_AAE30);
    NV_R(26, R(3));
    R(4) = R(25);
    R(3) = KL_BSS_7C6C;
    BL(0x80A4D66Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = KL_BSS_7C6C;
    NV_R(25, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    NV_R(30, 0x80AF0000u);
    R(11) = gm_u32(sp + 220);
    NV_R(30, KL_DATA_6CA8);
    R(10) = gm_u32(sp + 200);
    NV_R(31, 0x80A50000u);
    R(9) = gm_u32(sp + 204);
    R(4) = D_80A4DB50;
    R(8) = gm_u32(sp + 208);
    R(5) = KL_BSS_7C60;
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(KL_BSS_7C78, R(25));
    gm_set_u32(KL_BSS_7C7C, R(12));
    gm_set_u32(KL_BSS_7C80, R(11));
    gm_set_u32(KL_BSS_7C84, R(10));
    gm_set_u32(KL_BSS_7C88, R(9));
    gm_set_u32(KL_BSS_7C8C, R(8));
    gm_set_u32(KL_BSS_7C90, R(7));
    gm_set_u32(KL_BSS_7C94, R(6));
    gm_set_u32(KL_BSS_7C98, R(0));
    gm_set_u32(KL_BSS_7C6C, R(30));
    gm_set_u32(KL_BSS_7C9C, R(26));
    BL(0x80A4D6D8u, __register_global_object_809A2E40);
    R(5) = KL_DATA_6AAC;
    R(4) = KL_DATA_6AB8;
    R(3) = KL_DATA_6AC4;
    R(11) = gm_u32(KL_DATA_6AAC);
    R(10) = gm_u32(KL_DATA_6AB0);
    NV_R(27, KL_STR_DIEGOAL);
    R(9) = gm_u32(KL_DATA_6AB4);
    R(8) = gm_u32(KL_DATA_6AB8);
    R(7) = gm_u32(KL_DATA_6ABC);
    R(6) = gm_u32(KL_DATA_6AC0);
    R(5) = gm_u32(KL_DATA_6AC4);
    R(4) = gm_u32(KL_DATA_6AC8);
    R(0) = gm_u32(KL_DATA_6ACC);
    gm_set_u32(sp + 152, R(11));
    gm_set_u32(sp + 156, R(10));
    gm_set_u32(sp + 160, R(9));
    gm_set_u32(sp + 164, R(8));
    gm_set_u32(sp + 168, R(7));
    gm_set_u32(sp + 172, R(6));
    gm_set_u32(sp + 176, R(5));
    gm_set_u32(sp + 180, R(4));
    gm_set_u32(sp + 184, R(0));
    BL(0x80A4D734u, hle_fn_3_AAE20);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = KL_BSS_7CAC;
    BL(0x80A4D744u, hle___ct__12dStateBase_cFPCc);
    R(3) = KL_BSS_7CAC;
    NV_R(25, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = D_80A4DB50;
    R(11) = gm_u32(sp + 184);
    R(5) = KL_BSS_7CA0;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(KL_BSS_7CB8, R(25));
    gm_set_u32(KL_BSS_7CBC, R(12));
    gm_set_u32(KL_BSS_7CC0, R(11));
    gm_set_u32(KL_BSS_7CC4, R(10));
    gm_set_u32(KL_BSS_7CC8, R(9));
    gm_set_u32(KL_BSS_7CCC, R(8));
    gm_set_u32(KL_BSS_7CD0, R(7));
    gm_set_u32(KL_BSS_7CD4, R(6));
    gm_set_u32(KL_BSS_7CD8, R(0));
    gm_set_u32(KL_BSS_7CAC, R(30));
    gm_set_u32(KL_BSS_7CDC, R(26));
    BL(0x80A4D7A4u, __register_global_object_809A2E40);
    R(5) = KL_DATA_6AD0;
    R(4) = KL_DATA_6ADC;
    R(3) = KL_DATA_6AE8;
    R(11) = gm_u32(KL_DATA_6AD0);
    R(10) = gm_u32(KL_DATA_6AD4);
    NV_R(27, KL_STR_EATOUT);
    R(9) = gm_u32(KL_DATA_6AD8);
    R(8) = gm_u32(KL_DATA_6ADC);
    R(7) = gm_u32(KL_DATA_6AE0);
    R(6) = gm_u32(KL_DATA_6AE4);
    R(5) = gm_u32(KL_DATA_6AE8);
    R(4) = gm_u32(KL_DATA_6AEC);
    R(0) = gm_u32(KL_DATA_6AF0);
    gm_set_u32(sp + 116, R(11));
    gm_set_u32(sp + 120, R(10));
    gm_set_u32(sp + 124, R(9));
    gm_set_u32(sp + 128, R(8));
    gm_set_u32(sp + 132, R(7));
    gm_set_u32(sp + 136, R(6));
    gm_set_u32(sp + 140, R(5));
    gm_set_u32(sp + 144, R(4));
    gm_set_u32(sp + 148, R(0));
    BL(0x80A4D800u, hle_fn_3_AAE10);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = KL_BSS_7CEC;
    BL(0x80A4D810u, hle___ct__12dStateBase_cFPCc);
    R(3) = KL_BSS_7CEC;
    NV_R(25, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = D_80A4DB50;
    R(11) = gm_u32(sp + 148);
    R(5) = KL_BSS_7CE0;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(KL_BSS_7CF8, R(25));
    gm_set_u32(KL_BSS_7CFC, R(12));
    gm_set_u32(KL_BSS_7D00, R(11));
    gm_set_u32(KL_BSS_7D04, R(10));
    gm_set_u32(KL_BSS_7D08, R(9));
    gm_set_u32(KL_BSS_7D0C, R(8));
    gm_set_u32(KL_BSS_7D10, R(7));
    gm_set_u32(KL_BSS_7D14, R(6));
    gm_set_u32(KL_BSS_7D18, R(0));
    gm_set_u32(KL_BSS_7CEC, R(30));
    gm_set_u32(KL_BSS_7D1C, R(26));
    BL(0x80A4D870u, __register_global_object_809A2E40);
    R(5) = KL_DATA_6AF4;
    R(4) = KL_DATA_6B00;
    R(3) = KL_DATA_6B0C;
    R(11) = gm_u32(KL_DATA_6AF4);
    R(10) = gm_u32(KL_DATA_6AF8);
    NV_R(27, KL_STR_DIEOTHER);
    R(9) = gm_u32(KL_DATA_6AFC);
    R(8) = gm_u32(KL_DATA_6B00);
    R(7) = gm_u32(KL_DATA_6B04);
    R(6) = gm_u32(KL_DATA_6B08);
    R(5) = gm_u32(KL_DATA_6B0C);
    R(4) = gm_u32(KL_DATA_6B10);
    R(0) = gm_u32(KL_DATA_6B14);
    gm_set_u32(sp + 80, R(11));
    gm_set_u32(sp + 84, R(10));
    gm_set_u32(sp + 88, R(9));
    gm_set_u32(sp + 92, R(8));
    gm_set_u32(sp + 96, R(7));
    gm_set_u32(sp + 100, R(6));
    gm_set_u32(sp + 104, R(5));
    gm_set_u32(sp + 108, R(4));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A4D8CCu, hle_fn_3_AAE00);
    NV_R(25, R(3));
    R(4) = R(27);
    R(3) = KL_BSS_7D2C;
    BL(0x80A4D8DCu, hle___ct__12dStateBase_cFPCc);
    R(3) = KL_BSS_7D2C;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = D_80A4DB50;
    R(11) = gm_u32(sp + 112);
    R(5) = KL_BSS_7D20;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(KL_BSS_7D38, R(26));
    gm_set_u32(KL_BSS_7D3C, R(12));
    gm_set_u32(KL_BSS_7D40, R(11));
    gm_set_u32(KL_BSS_7D44, R(10));
    gm_set_u32(KL_BSS_7D48, R(9));
    gm_set_u32(KL_BSS_7D4C, R(8));
    gm_set_u32(KL_BSS_7D50, R(7));
    gm_set_u32(KL_BSS_7D54, R(6));
    gm_set_u32(KL_BSS_7D58, R(0));
    gm_set_u32(KL_BSS_7D2C, R(30));
    gm_set_u32(KL_BSS_7D5C, R(25));
    BL(0x80A4D93Cu, __register_global_object_809A2E40);
    R(5) = KL_DATA_6B18;
    R(4) = KL_DATA_6B24;
    R(3) = KL_DATA_6B30;
    R(11) = gm_u32(KL_DATA_6B18);
    R(10) = gm_u32(KL_DATA_6B1C);
    NV_R(27, KL_STR_DIEFUMI);
    R(9) = gm_u32(KL_DATA_6B20);
    R(8) = gm_u32(KL_DATA_6B24);
    R(7) = gm_u32(KL_DATA_6B28);
    R(6) = gm_u32(KL_DATA_6B2C);
    R(5) = gm_u32(KL_DATA_6B30);
    R(4) = gm_u32(KL_DATA_6B34);
    R(0) = gm_u32(KL_DATA_6B38);
    gm_set_u32(sp + 44, R(11));
    gm_set_u32(sp + 48, R(10));
    gm_set_u32(sp + 52, R(9));
    gm_set_u32(sp + 56, R(8));
    gm_set_u32(sp + 60, R(7));
    gm_set_u32(sp + 64, R(6));
    gm_set_u32(sp + 68, R(5));
    gm_set_u32(sp + 72, R(4));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A4D998u, hle_fn_3_AADF0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = KL_BSS_7D6C;
    BL(0x80A4D9A8u, hle___ct__12dStateBase_cFPCc);
    R(3) = KL_BSS_7D6C;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80A4DB50;
    R(11) = gm_u32(sp + 76);
    R(5) = KL_BSS_7D60;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(KL_BSS_7D78, R(27));
    gm_set_u32(KL_BSS_7D7C, R(12));
    gm_set_u32(KL_BSS_7D80, R(11));
    gm_set_u32(KL_BSS_7D84, R(10));
    gm_set_u32(KL_BSS_7D88, R(9));
    gm_set_u32(KL_BSS_7D8C, R(8));
    gm_set_u32(KL_BSS_7D90, R(7));
    gm_set_u32(KL_BSS_7D94, R(6));
    gm_set_u32(KL_BSS_7D98, R(0));
    gm_set_u32(KL_BSS_7D6C, R(30));
    gm_set_u32(KL_BSS_7D9C, R(26));
    BL(0x80A4DA08u, __register_global_object_809A2E40);
    R(5) = KL_DATA_6B3C;
    R(4) = KL_DATA_6B48;
    R(3) = KL_DATA_6B54;
    R(11) = gm_u32(KL_DATA_6B3C);
    R(10) = gm_u32(KL_DATA_6B40);
    NV_R(27, KL_STR_DIEFALL);
    R(9) = gm_u32(KL_DATA_6B44);
    R(8) = gm_u32(KL_DATA_6B48);
    R(7) = gm_u32(KL_DATA_6B4C);
    R(6) = gm_u32(KL_DATA_6B50);
    R(5) = gm_u32(KL_DATA_6B54);
    R(4) = gm_u32(KL_DATA_6B58);
    R(0) = gm_u32(KL_DATA_6B5C);
    gm_set_u32(sp + 8, R(11));
    gm_set_u32(sp + 12, R(10));
    gm_set_u32(sp + 16, R(9));
    gm_set_u32(sp + 20, R(8));
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    gm_set_u32(sp + 36, R(4));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A4DA64u, hle_fn_3_AADE0);
    NV_R(28, R(3));
    R(4) = R(27);
    R(3) = KL_BSS_7DAC;
    BL(0x80A4DA74u, hle___ct__12dStateBase_cFPCc);
    R(3) = KL_BSS_7DAC;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = D_80A4DB50;
    R(11) = gm_u32(sp + 40);
    R(5) = KL_BSS_7DA0;
    R(10) = gm_u32(sp + 20);
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(KL_BSS_7DB8, R(27));
    gm_set_u32(KL_BSS_7DBC, R(12));
    gm_set_u32(KL_BSS_7DC0, R(11));
    gm_set_u32(KL_BSS_7DC4, R(10));
    gm_set_u32(KL_BSS_7DC8, R(9));
    gm_set_u32(KL_BSS_7DCC, R(8));
    gm_set_u32(KL_BSS_7DD0, R(7));
    gm_set_u32(KL_BSS_7DD4, R(6));
    gm_set_u32(KL_BSS_7DD8, R(0));
    gm_set_u32(KL_BSS_7DAC, R(30));
    gm_set_u32(KL_BSS_7DDC, R(28));
    BL(0x80A4DAD4u, __register_global_object_809A2E40);
    R(11) = sp + 400;
}

/* 0x80A4DBB0: a state's base StateID (sFStateVirtualID_c: returns StateID_DieFall__5dEn_c, 0x80357BF4) - (gm_en_enemies.c, killer_base_state_diefall_4dbb0: returns dEn_c::StateID_DieFall 0x80357BF4) */
static void kl_superID_DieFall(GM_CTX) {
    R(3) = D_80357BF4;
}

/* 0x80A4DBC0: a state's base StateID (sFStateVirtualID_c: returns StateID_DieFumi__5dEn_c, 0x80357BB4) - (gm_en_enemies.c, killer_base_state_diefumi_4dbc0: returns dEn_c::StateID_DieFumi 0x80357BB4) */
static void kl_superID_DieFumi(GM_CTX) {
    R(3) = D_80357BB4;
}

/* 0x80A4DBD0: a state's base StateID (sFStateVirtualID_c: returns StateID_DieOther__5dEn_c, 0x80357D74) - (gm_en_enemies.c, killer_base_state_dieother_4dbd0: returns dEn_c::StateID_DieOther 0x80357D74) */
static void kl_superID_DieOther(GM_CTX) {
    R(3) = D_80357D74;
}

/* 0x80A4DBE0: a state's base StateID (sFStateVirtualID_c: returns lbl_80358104, 0x80358104) - (gm_en_enemies.c, killer_base_state_eatout_4dbe0: returns the dEn_c state 0x80358104, the base of daEnKiller_c's StateID_EatOut) */
static void kl_superID_EatOut(GM_CTX) {
    R(3) = D_80358104;
}

/* 0x80A4DBF0: a state's base StateID (sFStateVirtualID_c: returns StateID_DieGoal__5dEn_c, 0x80357D34) - (gm_en_enemies.c, killer_base_state_diegoal_4dbf0: returns dEn_c::StateID_DieGoal 0x80357D34) */
static void kl_superID_DieGoal(GM_CTX) {
    R(3) = D_80357D34;
}

/* 0x80A4DC00: a state's base StateID (sFStateVirtualID_c: returns StateID_DieBigFall__5dEn_c, 0x80357C34) - (gm_en_enemies.c, killer_base_state_diebigfall_4dc00: returns dEn_c::StateID_DieBigFall 0x80357C34) */
static void kl_superID_DieBigFall(GM_CTX) {
    R(3) = D_80357C34;
}

/* ================================================================== daEnKild_c (kh, linked 0x80A4DEF0-0x80A5109F) */

/* 0x80A4DEF0: the profile's build (EN_MAGNUM_KILLER_HOUDAI): new daEnKild_c, its constructor inlined */
static void kh_build(GM_CTX) {
    I2_FN(0x80A4DEF0u);
    R(3) = 3656;
    BL(0x80A4DF10u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A4DF20u, hle___ct__5dEn_cFv);
        R(4) = 0x80AF0000u;
        R(3) = R(29) + 1320;
        R(4) = KH_VTABLE;
        gm_set_u32(R(29) + FB_VTABLE, R(4));
        BL(0x80A4DF34u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(29) + 1348, R(0));
        R(5) = R(29) + 1360;
        R(3) = R(29) + 1420;
        gm_set_u32(R(29) + 1352, R(0));
        cr_cmp_u(ctx, 0, R(5), R(3));
        gm_set_u32(R(29) + 1356, R(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = R(29) + 1360;
            R(4) = R(29) + 1388;
            cr_cmp_u(ctx, 0, R(0), R(3));
            R(3) = 0;
            R(0) = 0;
            if (!CR_BIT(ctx, 1)) {
                R(3) = 1;
            }
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = 1;
            }
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(4) + 31;
                R(3) = 0;
                R(0) = R(0) - R(5);
                R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
                ctx->ctr = R(0);
                cr_cmp_u(ctx, 0, R(5), R(4));
                if (CR_BIT(ctx, 0)) {
                    for (;;) {
                        gm_set_u32(R(5) + 0, R(3));
                        gm_set_u32(R(5) + 4, R(3));
                        gm_set_u32(R(5) + 8, R(3));
                        gm_set_u32(R(5) + 12, R(3));
                        gm_set_u32(R(5) + 16, R(3));
                        gm_set_u32(R(5) + 20, R(3));
                        gm_set_u32(R(5) + 24, R(3));
                        gm_set_u32(R(5) + 28, R(3));
                        R(5) = R(5) + 32;
                        ctx->ctr--;
                        if (!(ctx->ctr != 0)) break;
                        GM_LOOP();
                    }
                }
            }
            R(3) = R(29) + 1420;
            R(4) = 0;
            R(0) = R(3) + 3;
            R(0) = R(0) - R(5);
            R(0) = rotl32(R(0), 30) & 0x3FFFFFFFu;
            ctx->ctr = R(0);
            cr_cmp_u(ctx, 0, R(5), R(3));
            if (CR_BIT(ctx, 0)) {
                for (;;) {
                    gm_set_u32(R(5) + 0, R(4));
                    R(5) = R(5) + 4;
                    ctx->ctr--;
                    if (!(ctx->ctr != 0)) break;
                    GM_LOOP();
                }
            }
        }
        R(3) = R(29) + 1420;
        BL(0x80A4DFFCu, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1484;
        BL(0x80A4E004u, hle___ct__Q23m3d5mdl_cFv);
        R(4) = 0x80170000u;
        R(5) = 0x80170000u;
        R(3) = R(29) + 1548;
        R(6) = 64;
        R(4) = D_80169CD0;
        R(5) = D_80169D20;
        R(7) = 16;
        BL(0x80A4E024u, __construct_array_802DC9A0);
        NV_R(30, R(29) + 2572);
        R(3) = R(30);
        BL(0x80A4E030u, hle___ct__Q23m3d6fanm_cFv);
        R(4) = 0x80AD0000u;
        R(3) = R(29) + 2656;
        R(4) = KH_DATA_5DC0;
        gm_set_u32(R(30) + 0, R(4));
        BL(0x80A4E044u, hle___ct__9dBg_ctr_cFv);
        NV_R(30, 0x809D0000u);
        NV_R(31, 0x809A0000u);
        R(3) = R(29) + 3000;
        R(6) = 12;
        R(4) = D_809D2930;
        R(5) = D_809A2EE0;
        R(7) = 16;
        BL(0x80A4E064u, __construct_array_802DC9A0);
        R(3) = R(29) + 3216;
        R(4) = D_809D2930;
        R(5) = D_809A2EE0;
        R(6) = 12;
        R(7) = 16;
        BL(0x80A4E07Cu, __construct_array_802DC9A0);
    }
    R(3) = R(29);
}

/* 0x80A4E0A0: the profile's build (EN_KILLER_HOUDAI): new daEnKillerHoudai_c, its constructor inlined */
static void kh_buildKiller(GM_CTX) {
    I2_FN(0x80A4E0A0u);
    R(3) = 3656;
    BL(0x80A4E0C0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A4E0D0u, hle___ct__5dEn_cFv);
        R(4) = 0x80AF0000u;
        R(3) = R(29) + 1320;
        R(4) = KH_VTABLE;
        gm_set_u32(R(29) + FB_VTABLE, R(4));
        BL(0x80A4E0E4u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(29) + 1348, R(0));
        R(5) = R(29) + 1360;
        R(3) = R(29) + 1420;
        gm_set_u32(R(29) + 1352, R(0));
        cr_cmp_u(ctx, 0, R(5), R(3));
        gm_set_u32(R(29) + 1356, R(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = R(29) + 1360;
            R(4) = R(29) + 1388;
            cr_cmp_u(ctx, 0, R(0), R(3));
            R(3) = 0;
            R(0) = 0;
            if (!CR_BIT(ctx, 1)) {
                R(3) = 1;
            }
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = 1;
            }
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(4) + 31;
                R(3) = 0;
                R(0) = R(0) - R(5);
                R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
                ctx->ctr = R(0);
                cr_cmp_u(ctx, 0, R(5), R(4));
                if (CR_BIT(ctx, 0)) {
                    for (;;) {
                        gm_set_u32(R(5) + 0, R(3));
                        gm_set_u32(R(5) + 4, R(3));
                        gm_set_u32(R(5) + 8, R(3));
                        gm_set_u32(R(5) + 12, R(3));
                        gm_set_u32(R(5) + 16, R(3));
                        gm_set_u32(R(5) + 20, R(3));
                        gm_set_u32(R(5) + 24, R(3));
                        gm_set_u32(R(5) + 28, R(3));
                        R(5) = R(5) + 32;
                        ctx->ctr--;
                        if (!(ctx->ctr != 0)) break;
                        GM_LOOP();
                    }
                }
            }
            R(3) = R(29) + 1420;
            R(4) = 0;
            R(0) = R(3) + 3;
            R(0) = R(0) - R(5);
            R(0) = rotl32(R(0), 30) & 0x3FFFFFFFu;
            ctx->ctr = R(0);
            cr_cmp_u(ctx, 0, R(5), R(3));
            if (CR_BIT(ctx, 0)) {
                for (;;) {
                    gm_set_u32(R(5) + 0, R(4));
                    R(5) = R(5) + 4;
                    ctx->ctr--;
                    if (!(ctx->ctr != 0)) break;
                    GM_LOOP();
                }
            }
        }
        R(3) = R(29) + 1420;
        BL(0x80A4E1ACu, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1484;
        BL(0x80A4E1B4u, hle___ct__Q23m3d5mdl_cFv);
        R(4) = 0x80170000u;
        R(5) = 0x80170000u;
        R(3) = R(29) + 1548;
        R(6) = 64;
        R(4) = D_80169CD0;
        R(5) = D_80169D20;
        R(7) = 16;
        BL(0x80A4E1D4u, __construct_array_802DC9A0);
        NV_R(30, R(29) + 2572);
        R(3) = R(30);
        BL(0x80A4E1E0u, hle___ct__Q23m3d6fanm_cFv);
        R(4) = 0x80AD0000u;
        R(3) = R(29) + 2656;
        R(4) = KH_DATA_5DC0;
        gm_set_u32(R(30) + 0, R(4));
        BL(0x80A4E1F4u, hle___ct__9dBg_ctr_cFv);
        NV_R(30, 0x809D0000u);
        NV_R(31, 0x809A0000u);
        R(3) = R(29) + 3000;
        R(6) = 12;
        R(4) = D_809D2930;
        R(5) = D_809A2EE0;
        R(7) = 16;
        BL(0x80A4E214u, __construct_array_802DC9A0);
        R(3) = R(29) + 3216;
        R(4) = D_809D2930;
        R(5) = D_809A2EE0;
        R(6) = 12;
        R(7) = 16;
        BL(0x80A4E22Cu, __construct_array_802DC9A0);
    }
    R(3) = R(29);
}

/* 0x80A4E250: the profile's build (EN_KILLER_HOUDAI_SLIDE): new daEnKild_c, its constructor inlined */
static void kh_buildSlide(GM_CTX) {
    I2_FN(0x80A4E250u);
    R(3) = 3656;
    BL(0x80A4E270u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A4E280u, hle___ct__5dEn_cFv);
        R(4) = 0x80AF0000u;
        R(3) = R(29) + 1320;
        R(4) = KH_VTABLE;
        gm_set_u32(R(29) + FB_VTABLE, R(4));
        BL(0x80A4E294u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(29) + 1348, R(0));
        R(5) = R(29) + 1360;
        R(3) = R(29) + 1420;
        gm_set_u32(R(29) + 1352, R(0));
        cr_cmp_u(ctx, 0, R(5), R(3));
        gm_set_u32(R(29) + 1356, R(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = R(29) + 1360;
            R(4) = R(29) + 1388;
            cr_cmp_u(ctx, 0, R(0), R(3));
            R(3) = 0;
            R(0) = 0;
            if (!CR_BIT(ctx, 1)) {
                R(3) = 1;
            }
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = 1;
            }
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(4) + 31;
                R(3) = 0;
                R(0) = R(0) - R(5);
                R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
                ctx->ctr = R(0);
                cr_cmp_u(ctx, 0, R(5), R(4));
                if (CR_BIT(ctx, 0)) {
                    for (;;) {
                        gm_set_u32(R(5) + 0, R(3));
                        gm_set_u32(R(5) + 4, R(3));
                        gm_set_u32(R(5) + 8, R(3));
                        gm_set_u32(R(5) + 12, R(3));
                        gm_set_u32(R(5) + 16, R(3));
                        gm_set_u32(R(5) + 20, R(3));
                        gm_set_u32(R(5) + 24, R(3));
                        gm_set_u32(R(5) + 28, R(3));
                        R(5) = R(5) + 32;
                        ctx->ctr--;
                        if (!(ctx->ctr != 0)) break;
                        GM_LOOP();
                    }
                }
            }
            R(3) = R(29) + 1420;
            R(4) = 0;
            R(0) = R(3) + 3;
            R(0) = R(0) - R(5);
            R(0) = rotl32(R(0), 30) & 0x3FFFFFFFu;
            ctx->ctr = R(0);
            cr_cmp_u(ctx, 0, R(5), R(3));
            if (CR_BIT(ctx, 0)) {
                for (;;) {
                    gm_set_u32(R(5) + 0, R(4));
                    R(5) = R(5) + 4;
                    ctx->ctr--;
                    if (!(ctx->ctr != 0)) break;
                    GM_LOOP();
                }
            }
        }
        R(3) = R(29) + 1420;
        BL(0x80A4E35Cu, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1484;
        BL(0x80A4E364u, hle___ct__Q23m3d5mdl_cFv);
        R(4) = 0x80170000u;
        R(5) = 0x80170000u;
        R(3) = R(29) + 1548;
        R(6) = 64;
        R(4) = D_80169CD0;
        R(5) = D_80169D20;
        R(7) = 16;
        BL(0x80A4E384u, __construct_array_802DC9A0);
        NV_R(30, R(29) + 2572);
        R(3) = R(30);
        BL(0x80A4E390u, hle___ct__Q23m3d6fanm_cFv);
        R(4) = 0x80AD0000u;
        R(3) = R(29) + 2656;
        R(4) = KH_DATA_5DC0;
        gm_set_u32(R(30) + 0, R(4));
        BL(0x80A4E3A4u, hle___ct__9dBg_ctr_cFv);
        NV_R(30, 0x809D0000u);
        NV_R(31, 0x809A0000u);
        R(3) = R(29) + 3000;
        R(6) = 12;
        R(4) = D_809D2930;
        R(5) = D_809A2EE0;
        R(7) = 16;
        BL(0x80A4E3C4u, __construct_array_802DC9A0);
        R(3) = R(29) + 3216;
        R(4) = D_809D2930;
        R(5) = D_809A2EE0;
        R(6) = 12;
        R(7) = 16;
        BL(0x80A4E3DCu, __construct_array_802DC9A0);
    }
    R(3) = R(29);
}

/* 0x80A4E400: create (vtable + 0x8) */
static void kh_create(GM_CTX) {
    I2_FN(0x80A4E400u);
    gptr sp = gm_frame_sp;
    int skip_80A4E458 = 0;
    int skip_80A4E460 = 0;
    int skip_80A4E610 = 0;
    int skip_80A4E61C = 0;
    int skip_80A4E678 = 0;
    int skip_80A4E698 = 0;
    int skip_80A4E82C = 0;
    int skip_80A4E860 = 0;
    int skip_80A4E8D0 = 0;
    int skip_80A4E900 = 0;
    R(4) = 0x43300000u;
    NV_R(31, KH_RO_2560);
    NV_R(30, R(3));
    R(0) = gm_u16(R(3) + FB_PROF_NAME);
    gm_set_u32(sp + 8, R(4));
    cr_cmp_u(ctx, 0, R(0), 0x1D6u);
    gm_set_u32(sp + 16, R(4));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(0), 0x22Cu);
        if (!CR_BIT(ctx, 2)) skip_80A4E458 = 1;
        if (!skip_80A4E458) {
            R(0) = 2;
            gm_set_u32(R(3) + 3608, R(0));
            skip_80A4E460 = 1;
        }
    }
    if (!skip_80A4E458 && !skip_80A4E460) {
        R(0) = 1;
        gm_set_u32(R(3) + 3608, R(0));
        skip_80A4E460 = 1;
    }
    if (!skip_80A4E460) {
        R(0) = 0;
        gm_set_u32(R(3) + 3608, R(0));
    }
    R(0) = gm_u32(R(3) + 3608);
    R(7) = gm_u32(R(3) + 4);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (CR_BIT(ctx, 2)) {
            R(0) = rotl32(R(7), 16) & 0xFu;
            gm_set_u32(sp + 12, R(0));
            { uint32_t ea_ = KH_RO_25C0; FU(2) = ld64(base, ea_); }
            { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
            LFS(1, KH_RO_257C);
            FS(2, F(0) - F(2));
            LFS(0, KH_RO_2578);
            FS(1, F(1) * F(2));
            FS(0, F(0) - F(1));
            STFS(R(3) + AC_POS_Z, 0);
        } else {
            R(0) = rotl32(R(7), 16) & 0xFu;
            gm_set_u32(sp + 20, R(0));
            { uint32_t ea_ = KH_RO_25C0; FU(2) = ld64(base, ea_); }
            { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
            LFS(1, KH_RO_257C);
            FS(2, F(0) - F(2));
            LFS(0, KH_RO_2580);
            FS(1, F(1) * F(2));
            FS(0, F(0) - F(1));
            STFS(R(3) + AC_POS_Z, 0);
        }
    }
    R(0) = gm_u32(R(3) + 3608);
    R(5) = 192;
    R(4) = 32;
    gm_set_u32(R(3) + 3596, R(5));
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    gm_set_u32(R(3) + 3624, R(4));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        R(6) = rotl32(R(7), 28) & 0xFu;
        R(5) = R(7) & 0x1u;
        R(4) = rotl32(R(7), 20) & 0xFu;
        R(0) = rotl32(R(7), 24) & 0xFu;
        gm_set_u32(R(3) + 3616, R(6));
        gm_set_u32(R(3) + 3600, R(5));
        gm_set_u32(R(3) + 3604, R(4));
        gm_set_u32(R(3) + 3620, R(0));
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(5), 0x1u);
            if (!CR_BIT(ctx, 2)) skip_80A4E610 = 1;
            if (!skip_80A4E610) {
                R(4) = rotl32(R(7), 8) & 0xFu;
                R(0) = R(4) + 1;
                gm_set_u32(R(3) + 3624, R(0));
                skip_80A4E61C = 1;
            }
        }
        if (!skip_80A4E610 && !skip_80A4E61C) {
            R(0) = rotl32(R(7), 8) & 0xFFu;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) skip_80A4E61C = 1;
            if (!skip_80A4E61C) {
                R(0) = (uint32_t)((int32_t)R(0) * 20);
                gm_set_u32(R(3) + 3596, R(0));
                skip_80A4E61C = 1;
            }
        }
    }
    if (!skip_80A4E610 && !skip_80A4E61C) {
        R(0) = R(7) & 0xFu;
        gm_set_u32(sp + 12, R(0));
        R(0) = rotl32(R(7), 28) & 0xFu;
        R(4) = rotl32(R(7), 12) & 0x3u;
        gm_set_u32(sp + 20, R(0));
        { uint32_t ea_ = KH_RO_25C0; FU(2) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
        FS(3, F(1) - F(2));
        gm_set_u32(R(3) + 3620, R(4));
        FS(4, F(0) - F(2));
        cr_fcmp(ctx, 0, F(3), F(4));
        if (CR_BIT(ctx, 0)) {
            LFS(0, KH_RO_2588);
            R(0) = 2;
            LFS(2, KH_RO_2584);
            FS(1, F(0) + F(3));
            gm_set_u8(R(3) + 3640, R(0));
            FS(0, F(0) + F(4));
            FS(1, F(2) * F(1));
            FS(0, F(2) * F(0));
            STFS(R(3) + 3584, 1);
            STFS(R(3) + 3580, 0);
            STFS(R(3) + 3588, 1);
        } else {
            LFS(0, KH_RO_2588);
            R(0) = 0;
            LFS(2, KH_RO_2584);
            FS(1, F(0) + F(4));
            gm_set_u8(R(3) + 3640, R(0));
            FS(0, F(0) + F(3));
            FS(1, F(2) * F(1));
            FS(0, F(2) * F(0));
            STFS(R(3) + 3584, 1);
            STFS(R(3) + 3580, 0);
            STFS(R(3) + 3588, 0);
        }
        R(0) = rotl32(R(7), 20) & 0x3u;
        CR0(ctx, R(0));
        gm_set_u8(R(3) + 3647, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = 3;
            gm_set_u8(R(3) + 3647, R(0));
        }
        R(4) = rotl32(R(7), 24) & 0xFu;
        R(0) = 1;
        R(4) = R(4) + 1;
        gm_set_u32(sp + 12, R(4));
        { uint32_t ea_ = KH_RO_25C0; FU(2) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
        LFS(0, KH_RO_258C);
        FS(1, F(1) - F(2));
        gm_set_u32(R(3) + 3616, R(0));
        FS(0, F(0) * F(1));
        STFS(R(3) + 3592, 0);
        skip_80A4E61C = 1;
    }
    if (!skip_80A4E61C) {
        R(4) = rotl32(R(7), 8) & 0xFu;
        R(0) = R(4) + 32;
        gm_set_u32(R(3) + 3624, R(0));
    }
    R(3) = R(30);
    BL(0x80A4E624u, hle_fn_3_ABE00);
    R(0) = gm_u32(R(30) + 3608);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (!CR_BIT(ctx, 2)) skip_80A4E678 = 1;
        if (!skip_80A4E678) {
            R(3) = 0;
            R(0) = 16384;
            gm_set_u16(R(30) + AC_ANGLE_X, R(3));
            gm_set_u16(R(30) + AC_ANGLE_Y, R(0));
            gm_set_u16(R(30) + AC_ANGLE_Z, R(3));
            skip_80A4E698 = 1;
        }
    }
    if (!skip_80A4E678 && !skip_80A4E698) {
        LFS(1, R(30) + AC_POS_Y);
        R(3) = 0;
        LFS(0, KH_RO_2584);
        R(0) = 16384;
        gm_set_u16(R(30) + AC_ANGLE_X, R(3));
        FS(0, F(1) - F(0));
        gm_set_u16(R(30) + AC_ANGLE_Y, R(0));
        STFS(R(30) + AC_POS_Y, 0);
        gm_set_u16(R(30) + AC_ANGLE_Z, R(3));
        skip_80A4E698 = 1;
    }
    if (!skip_80A4E698) {
        LFS(1, R(30) + AC_POS_X);
        R(0) = 0;
        LFS(0, KH_RO_2590);
        gm_set_u16(R(30) + AC_ANGLE_X, R(0));
        FS(0, F(1) - F(0));
        gm_set_u16(R(30) + AC_ANGLE_Y, R(0));
        STFS(R(30) + AC_POS_X, 0);
        gm_set_u16(R(30) + AC_ANGLE_Z, R(0));
    }
    R(4) = 0;
    R(3) = 16384;
    R(0) = (uint32_t)((int32_t)R(4) * 6);
    gm_set_u16(R(30) + 3410, R(3));
    LFS(0, KH_RO_2598);
    gm_set_u16(R(30) + 3416, R(3));
    R(5) = R(30) + R(0);
    LFS(1, KH_RO_259C);
    gm_set_u16(R(30) + 3408, R(4));
    R(0) = 8;
    R(0) = (uint32_t)((int32_t)R(0) * 6);
    LFS(2, KH_RO_2594);
    gm_set_u16(R(30) + 3412, R(4));
    gm_set_u16(R(30) + 3414, R(4));
    gm_set_u16(R(30) + 3418, R(4));
    gm_set_u16(R(5) + 3420, R(4));
    gm_set_u16(R(5) + 3422, R(3));
    gm_set_u16(R(5) + 3424, R(4));
    gm_set_u16(R(5) + 3426, R(4));
    gm_set_u16(R(5) + 3428, R(3));
    gm_set_u16(R(5) + 3430, R(4));
    gm_set_u16(R(5) + 3432, R(4));
    gm_set_u16(R(5) + 3434, R(3));
    gm_set_u16(R(5) + 3436, R(4));
    gm_set_u16(R(5) + 3438, R(4));
    gm_set_u16(R(5) + 3440, R(3));
    gm_set_u16(R(5) + 3442, R(4));
    gm_set_u16(R(5) + 3444, R(4));
    gm_set_u16(R(5) + 3446, R(3));
    gm_set_u16(R(5) + 3448, R(4));
    gm_set_u16(R(5) + 3450, R(4));
    gm_set_u16(R(5) + 3452, R(3));
    gm_set_u16(R(5) + 3454, R(4));
    gm_set_u16(R(5) + 3456, R(4));
    gm_set_u16(R(5) + 3458, R(3));
    gm_set_u16(R(5) + 3460, R(4));
    gm_set_u16(R(5) + 3462, R(4));
    gm_set_u16(R(5) + 3464, R(3));
    gm_set_u16(R(5) + 3466, R(4));
    R(5) = R(30) + R(0);
    gm_set_u16(R(5) + 3420, R(4));
    gm_set_u16(R(5) + 3422, R(3));
    gm_set_u16(R(5) + 3424, R(4));
    gm_set_u16(R(5) + 3426, R(4));
    gm_set_u16(R(5) + 3428, R(3));
    gm_set_u16(R(5) + 3430, R(4));
    gm_set_u16(R(5) + 3432, R(4));
    gm_set_u16(R(5) + 3434, R(3));
    gm_set_u16(R(5) + 3436, R(4));
    gm_set_u16(R(5) + 3438, R(4));
    gm_set_u16(R(5) + 3440, R(3));
    gm_set_u16(R(5) + 3442, R(4));
    gm_set_u16(R(5) + 3444, R(4));
    gm_set_u16(R(5) + 3446, R(3));
    gm_set_u16(R(5) + 3448, R(4));
    gm_set_u16(R(5) + 3450, R(4));
    gm_set_u16(R(5) + 3452, R(3));
    gm_set_u16(R(5) + 3454, R(4));
    gm_set_u16(R(5) + 3456, R(4));
    gm_set_u16(R(5) + 3458, R(3));
    gm_set_u16(R(5) + 3460, R(4));
    gm_set_u16(R(5) + 3462, R(4));
    gm_set_u16(R(5) + 3464, R(3));
    gm_set_u16(R(5) + 3466, R(4));
    gm_set_u32(R(30) + 2884, R(4));
    gm_set_u32(R(30) + 2888, R(4));
    gm_set_u32(R(30) + 2892, R(4));
    gm_set_u32(R(30) + 2896, R(4));
    gm_set_u32(R(30) + 2900, R(4));
    gm_set_u32(R(30) + 2904, R(4));
    gm_set_u32(R(30) + 2908, R(4));
    gm_set_u32(R(30) + 2912, R(4));
    gm_set_u32(R(30) + 2916, R(4));
    gm_set_u32(R(30) + 2920, R(4));
    gm_set_u32(R(30) + 2924, R(4));
    gm_set_u32(R(30) + 2928, R(4));
    gm_set_u32(R(30) + 2932, R(4));
    gm_set_u32(R(30) + 2936, R(4));
    gm_set_u32(R(30) + 2940, R(4));
    gm_set_u32(R(30) + 2944, R(4));
    gm_set_u32(R(30) + 2948, R(4));
    gm_set_u32(R(30) + 2952, R(4));
    gm_set_u32(R(30) + 2956, R(4));
    gm_set_u32(R(30) + 2960, R(4));
    R(0) = gm_u32(R(30) + 3608);
    STFS(R(30) + 3572, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(R(30) + AC_SCALE_X, 1);
    STFS(R(30) + AC_SCALE_Y, 1);
    STFS(R(30) + AC_SCALE_Z, 1);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (!CR_BIT(ctx, 2)) skip_80A4E82C = 1;
        if (!skip_80A4E82C) {
            LFS(0, KH_RO_25A4);
            FS(0, F(0) * F(1));
            STFS(R(30) + 3568, 0);
            skip_80A4E860 = 1;
        }
    }
    if (!skip_80A4E82C && !skip_80A4E860) {
        LFS(0, KH_RO_25A0);
        FS(0, F(0) * F(1));
        STFS(R(30) + 3568, 0);
        skip_80A4E860 = 1;
    }
    if (!skip_80A4E860) {
        R(0) = gm_u32(R(30) + 3616);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            gm_set_u32(sp + 20, R(0));
            { uint32_t ea_ = KH_RO_25C0; FU(2) = ld64(base, ea_); }
            { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
            LFS(0, KH_RO_2584);
            FS(1, F(1) - F(2));
            FS(2, F(0) * F(1));
        }
        LFS(1, KH_RO_25A4);
        LFS(0, R(30) + AC_SCALE_X);
        FS(0, F(1) * F(0));
        STFS(R(30) + 3568, 0);
    }
    R(0) = gm_u32(R(30) + 3608);
    LFS(0, KH_RO_259C);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(R(30) + 3516, 0);
    STFS(R(30) + 3520, 0);
    STFS(R(30) + 3524, 0);
    STFS(R(30) + 3564, 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (!CR_BIT(ctx, 2)) skip_80A4E8D0 = 1;
        if (!skip_80A4E8D0) {
            LFS(3, KH_RO_25B0);
            LFS(2, R(30) + 3588);
            LFS(1, KH_RO_2590);
            LFS(0, KH_RO_2594);
            STFS(R(30) + 2628, 3);
            STFS(R(30) + 2632, 2);
            STFS(R(30) + 2636, 1);
            STFS(R(30) + 2640, 0);
            skip_80A4E900 = 1;
        }
    }
    if (!skip_80A4E8D0 && !skip_80A4E900) {
        LFS(3, KH_RO_25A8);
        LFS(2, KH_RO_25AC);
        LFS(1, KH_RO_257C);
        LFS(0, KH_RO_2594);
        STFS(R(30) + 2628, 3);
        STFS(R(30) + 2632, 2);
        STFS(R(30) + 2636, 1);
        STFS(R(30) + 2640, 0);
        skip_80A4E900 = 1;
    }
    if (!skip_80A4E900) {
        LFS(0, KH_RO_25B4);
        LFS(3, KH_RO_2584);
        FS(2, F(0) + F(2));
        LFS(0, KH_RO_2590);
        LFS(4, KH_RO_25B0);
        LFS(1, KH_RO_2588);
        FS(2, F(3) + F(2));
        STFS(R(30) + 2636, 0);
        STFS(R(30) + 2628, 4);
        FS(0, F(2) - F(1));
        STFS(R(30) + 2640, 3);
        STFS(R(30) + 2632, 0);
    }
    LFS(2, R(30) + AC_SCALE_X);
    R(3) = 0x80A50000u;
    LFS(1, R(30) + AC_SCALE_Y);
    R(9) = 0x80A50000u;
    LFS(0, R(30) + AC_SCALE_Z);
    R(3) = D_80A4EBB0;
    R(9) = D_80A4EBC0;
    R(0) = 0;
    gm_set_u32(R(30) + 2644, R(3));
    R(4) = R(30);
    R(7) = gm_u8(R(30) + 911);
    R(3) = R(30) + 2656;
    gm_set_u32(R(30) + 2648, R(0));
    R(5) = R(30) + 2628;
    R(8) = R(30) + 2964;
    R(6) = 3;
    gm_set_u32(R(30) + 2652, R(9));
    STFS(R(30) + 2964, 2);
    STFS(R(30) + 2968, 1);
    STFS(R(30) + 2972, 0);
    BL(0x80A4E954u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(0) = gm_u32(R(30) + 3608);
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u32(R(30) + 2864, R(0));
    }
    R(3) = R(30) + 2656;
    BL(0x80A4E970u, hle_entry__9dBg_ctr_cFv);
    R(0) = gm_u32(R(30) + 3608);
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = 0x80B10000u;
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = KH_BSS_7DF0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A4E998u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = 0x80B10000u;
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = KH_BSS_7E30;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A4E9B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    LFS(1, KH_RO_2594);
    R(3) = 1;
    LFS(0, KH_RO_25B8);
    STFS(R(30) + 800, 1);
    STFS(R(30) + 804, 0);
}

/* 0x80A4E9F0: execute (vtable + 0x20) */
static void kh_execute(GM_CTX) {
    I2_FN(0x80A4E9F0u);
    NV_R(31, KH_RO_2560);
    NV_R(30, R(3));
    BL(0x80A4EA14u, hle_fn_3_ACEB0);
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A4EA28u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 3608);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        LFS(1, KH_RO_2574);
        LFS(0, KH_RO_2594);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 2)) {
            LFS(1, KH_RO_25A4);
            LFS(0, KH_RO_25A0);
            STFS(R(30) + AC_SCALE_X, 1);
            FS(0, F(0) * F(1));
            STFS(R(30) + AC_SCALE_Y, 1);
            STFS(R(30) + AC_SCALE_Z, 1);
            STFS(R(30) + 3568, 0);
        } else {
            LFS(1, KH_RO_259C);
            LFS(0, KH_RO_25A0);
            STFS(R(30) + AC_SCALE_X, 1);
            FS(0, F(0) * F(1));
            STFS(R(30) + AC_SCALE_Y, 1);
            STFS(R(30) + AC_SCALE_Z, 1);
            STFS(R(30) + 3568, 0);
        }
    }
    R(3) = R(30) + 2656;
    BL(0x80A4EA88u, hle_calc__9dBg_ctr_cFv);
    R(0) = gm_u8(R(30) + 3642);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = 0;
        BL(0x80A4EAA0u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    }
    R(0) = -1;
    R(3) = 0;
    gm_set_u8(R(30) + 3641, R(3));
    R(3) = 1;
    gm_set_u8(R(30) + 3648, R(0));
    gm_set_u8(R(30) + 3649, R(0));
    gm_set_u8(R(30) + 3650, R(0));
    gm_set_u8(R(30) + 3651, R(0));
}

/* 0x80A4EAE0: draw (vtable + 0x2C) */
static void kh_draw(GM_CTX) {
    I2_FN(0x80A4EAE0u);
    int skip_80A4EB24 = 0;
    int skip_80A4EB28 = 0;
    R(0) = gm_u32(R(3) + 3608);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(3) + 3642);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) skip_80A4EB24 = 1;
            if (!skip_80A4EB24) {
                BL(0x80A4EB20u, hle_fn_3_AC780);
                skip_80A4EB28 = 1;
            }
        }
        if (!skip_80A4EB24 && !skip_80A4EB28) {
            BL(0x80A4EB0Cu, hle_fn_3_AC520);
            skip_80A4EB28 = 1;
        }
    }
    if (!skip_80A4EB24 && !skip_80A4EB28) {
        BL(0x80A4EAFCu, hle_fn_3_ACB10);
        skip_80A4EB28 = 1;
    }
    if (!skip_80A4EB28) {
        BL(0x80A4EB28u, hle_fn_3_AC270);
    }
    R(3) = 1;
}

/* 0x80A4EB40: doDelete (vtable + 0x14) */
static void kh_doDelete(GM_CTX) {
    I2_FN(0x80A4EB40u);
    R(3) = R(3) + 2656;
    BL(0x80A4EB54u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x80A4EB70: (by use) no calls */
static void kh_fEB70(GM_CTX) {
    R(0) = gm_u8(R(4) + 908);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (!CR_BIT(ctx, 2)) return;
    }
    R(4) = 0x80430000u;
    R(0) = gm_u8(D_80429CFA);
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) return;
    R(4) = gm_u32(R(3) + 3596);
    R(0) = 1;
    gm_set_u32(R(3) + 3612, R(4));
    gm_set_u32(R(3) + 3632, R(0));
}

/* 0x80A4EBB0: (by use) 1 call to the row's own */
static void kh_fEBB0(GM_CTX) {
    hle_fn_3_ABDA0(ctx, base); return;
}

/* 0x80A4EBC0: (by use) 1 call to the row's own */
static void kh_fEBC0(GM_CTX) {
    hle_fn_3_ABDA0(ctx, base); return;
}

/* 0x80A4EBD0: (by use) calls createFrmHeap, adjustFrmHeap; 3 calls to the row's own */
static void kh_fEBD0(GM_CTX) {
    I2_FN(0x80A4EBD0u);
    int skip_80A4EC2C = 0;
    int skip_80A4EC34 = 0;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, R(3));
    R(3) = R(3) + 1320;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80A4EC00u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(0) = gm_u32(R(31) + 3608);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (!CR_BIT(ctx, 2)) skip_80A4EC2C = 1;
        if (!skip_80A4EC2C) {
            R(3) = R(31);
            BL(0x80A4EC28u, hle_fn_3_AC020);
            skip_80A4EC34 = 1;
        }
    }
    if (!skip_80A4EC2C && !skip_80A4EC34) {
        R(3) = R(31);
        BL(0x80A4EC14u, hle_fn_3_ABE80);
        skip_80A4EC34 = 1;
    }
    if (!skip_80A4EC34) {
        R(3) = R(31);
        BL(0x80A4EC34u, hle_fn_3_AC180);
    }
    R(3) = R(31) + 1320;
    BL(0x80A4EC3Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A4EC50: (by use) calls _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi .. */
static void kh_fEC50(GM_CTX) {
    I2_FN(0x80A4EC50u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(29, 0x80AF0000u);
    R(6) = gm_u32(D_8042A038);
    NV_R(29, KH_PROFILE);
    NV_R(27, R(3));
    R(5) = KH_DATA_6D38;
    R(4) = KH_DATA_6D50;
    R(3) = R(6) + 4;
    BL(0x80A4EC88u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(27) + 1348, R(3));
    NV_R(28, R(3));
    R(3) = R(27) + 1348;
    R(4) = KH_DATA_6D60;
    BL(0x80A4EC9Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(30, R(3));
    R(3) = R(27) + 1420;
    R(4) = sp + 24;
    R(5) = R(27) + 1320;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A4ECC0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(27) + 1420;
    BL(0x80A4ECC8u, hle_sub_80064BD0);
    R(3) = R(27) + 1348;
    R(4) = KH_DATA_6D70;
    BL(0x80A4ECD4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(27) + 2572;
    R(4) = sp + 20;
    gm_set_u32(sp + 20, R(30));
    R(5) = sp + 16;
    R(6) = R(27) + 1320;
    R(7) = 0;
    BL(0x80A4ECF8u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 28, R(31));
    R(3) = R(27) + 2572;
    R(4) = R(27) + 1420;
    R(5) = sp + 28;
    R(6) = 1;
    BL(0x80A4ED10u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80AD0000u;
    R(3) = R(27) + 1420;
    LFS(1, KH_RO_259C);
    R(4) = R(27) + 2572;
    BL(0x80A4ED24u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    gm_set_u32(R(27) + 1352, R(28));
    R(3) = R(27) + 1352;
    R(4) = KH_DATA_6D78;
    BL(0x80A4ED34u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(27) + 1484;
    R(4) = sp + 12;
    R(5) = R(27) + 1320;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A4ED54u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(27) + 1484;
    BL(0x80A4ED5Cu, hle_sub_80064BD0);
    R(0) = gm_u32(R(27) + 3616);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, 0);
        if (!CR_BIT(ctx, 2)) {
            for (;;) {                                  /* (entered at its test) */
                R(0) = gm_u32(R(27) + 3616);
                R(3) = R(31) & 0xFFu;
                cr_cmp_u(ctx, 0, R(3), R(0));
                if (!CR_BIT(ctx, 0)) break;
                GM_LOOP();
                R(0) = rotl32(R(31), 2) & 0x3FCu;
                R(4) = KH_DATA_6D88;
                R(3) = R(27) + R(0);
                { uint32_t ea_ = R(3) + 1356; st32(base, ea_, R(28)); R(3) = ea_; }
                BL(0x80A4ED88u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
                R(0) = rotl32(R(31), 6) & 0x3FC0u;
                gm_set_u32(sp + 8, R(3));
                R(3) = R(27) + R(0);
                R(4) = sp + 8;
                NV_R(30, R(3) + 1548);
                R(5) = R(27) + 1320;
                R(3) = R(30);
                R(6) = 32;
                R(7) = 1;
                R(8) = 0;
                BL(0x80A4EDB4u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
                R(3) = R(30);
                BL(0x80A4EDBCu, hle_sub_80064BD0);
                NV_R(31, R(31) + 1);
            }
        }
    }
    R(11) = sp + 64;
}

/* 0x80A4EDF0: (by use) calls _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi .. */
static void kh_fEDF0(GM_CTX) {
    I2_FN(0x80A4EDF0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(28, 0x80AF0000u);
    R(6) = gm_u32(D_8042A038);
    NV_R(28, KH_PROFILE);
    NV_R(27, R(3));
    R(5) = KH_DATA_6D38;
    R(4) = KH_DATA_6D50;
    R(3) = R(6) + 4;
    BL(0x80A4EE28u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(27) + 1348, R(3));
    NV_R(29, R(3));
    R(3) = R(27) + 1348;
    R(4) = KH_DATA_6D60;
    BL(0x80A4EE3Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(30, R(3));
    R(3) = R(27) + 1420;
    R(4) = sp + 24;
    R(5) = R(27) + 1320;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A4EE60u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(27) + 1420;
    BL(0x80A4EE68u, hle_sub_80064BD0);
    R(3) = R(27) + 1348;
    R(4) = KH_DATA_6D70;
    BL(0x80A4EE74u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(27) + 2572;
    R(4) = sp + 20;
    gm_set_u32(sp + 20, R(30));
    R(5) = sp + 16;
    R(6) = R(27) + 1320;
    R(7) = 0;
    BL(0x80A4EE98u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 28, R(31));
    R(3) = R(27) + 2572;
    R(4) = R(27) + 1420;
    R(5) = sp + 28;
    R(6) = 1;
    BL(0x80A4EEB0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80AD0000u;
    R(3) = R(27) + 1420;
    LFS(1, KH_RO_259C);
    R(4) = R(27) + 2572;
    BL(0x80A4EEC4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    gm_set_u32(R(27) + 1352, R(29));
    R(3) = R(27) + 1352;
    R(4) = KH_DATA_6D78;
    BL(0x80A4EED4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(27) + 1484;
    R(4) = sp + 12;
    R(5) = R(27) + 1320;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A4EEF4u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(27) + 1484;
    BL(0x80A4EEFCu, hle_sub_80064BD0);
    gm_set_u32(R(27) + 1356, R(29));
    R(3) = R(27) + 1356;
    R(4) = KH_DATA_6D88;
    BL(0x80A4EF0Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(27) + 1548;
    R(4) = sp + 8;
    R(5) = R(27) + 1320;
    R(6) = 37;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A4EF2Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(27) + 1548;
    BL(0x80A4EF34u, hle_sub_80064BD0);
    R(11) = sp + 64;
}

/* 0x80A4EF50: (by use) calls _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb .. */
static void kh_fEF50(GM_CTX) {
    I2_FN(0x80A4EF50u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, KH_PROFILE);
    R(5) = KH_DATA_6D98;
    NV_R(29, R(3));
    R(6) = gm_u32(D_8042A038);
    R(4) = KH_DATA_6DB4;
    R(3) = R(6) + 4;
    BL(0x80A4EF8Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1348, R(3));
    R(3) = R(29) + 1348;
    R(4) = KH_DATA_6DB4;
    BL(0x80A4EF9Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(30, R(3));
    R(3) = R(29) + 1420;
    R(4) = sp + 16;
    R(5) = R(29) + 1320;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A4EFC0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    R(4) = KH_DATA_6D70;
    BL(0x80A4EFCCu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 2572;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(30));
    R(5) = sp + 8;
    R(6) = R(29) + 1320;
    R(7) = 0;
    BL(0x80A4EFF0u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 20, R(31));
    R(3) = R(29) + 2572;
    R(4) = R(29) + 1420;
    R(5) = sp + 20;
    R(6) = 1;
    BL(0x80A4F008u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80AD0000u;
    R(3) = R(29) + 1420;
    LFS(1, KH_RO_259C);
    R(4) = R(29) + 2572;
    BL(0x80A4F01Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
}

/* 0x80A4F040: (by use) calls PSMTXTrans, applyRotationY, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d, calcWorld__Q23m3d5mdl_cFb, PSMTXScale ..; 3 virtual / pointer calls */
static void kh_fF040(GM_CTX) {
    I2_FN(0x80A4F040u);
    gptr sp = gm_frame_sp;
    NV_R(31, KH_RO_2560);
    LFS(31, KH_RO_2584);
    NV_R(28, R(3));
    LFS(1, R(3) + AC_POS_Z);
    LFS(3, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(4, R(3) + AC_SCALE_Z);
    LFS(5, R(3) + AC_SCALE_Y);
    LFS(0, R(3) + AC_SCALE_X);
    STFS(sp + 24, 0);
    FS(0, F(31) * F(5));
    STFS(sp + 28, 5);
    FS(0, F(2) + F(0));
    STFS(sp + 32, 4);
    R(0) = gm_u32(R(3) + 3616);
    STFS(sp + 36, 3);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(sp + 44, 1);
    STFS(sp + 40, 0);
    if (!CR_BIT(ctx, 2)) {
        NV_R(29, 0);
        for (;;) {                                  /* (entered at its test) */
            R(0) = gm_u32(R(28) + 3616);
            R(3) = R(29) & 0xFFu;
            cr_cmp_u(ctx, 0, R(3), R(0));
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
            LFS(3, sp + 44);
            R(3) = sp + 192;
            LFS(2, sp + 40);
            LFS(1, sp + 36);
            BL(0x80A4F0D4u, PSMTXTrans_801C0BD0);
            R(0) = gm_u16(R(28) + AC_ANGLE_Y);
            R(3) = sp + 192;
            gm_set_u16(sp + 20, R(0));
            R(4) = sp + 20;
            BL(0x80A4F0E8u, hle_applyRotationY__4mMtxFPs);
            R(0) = rotl32(R(29), 6) & 0x3FC0u;
            R(4) = sp + 192;
            R(3) = R(28) + R(0);
            NV_R(30, R(3) + 1548);
            R(3) = R(30);
            BL(0x80A4F100u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
            R(3) = R(30);
            R(4) = sp + 24;
            BL(0x80A4F10Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
            R(3) = R(30);
            R(4) = 0;
            BL(0x80A4F118u, hle_calcWorld__Q23m3d5mdl_cFb);
            R(12) = gm_u32(R(30) + 0);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A4F12Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            LFS(1, sp + 28);
            NV_R(29, R(29) + 1);
            LFS(0, sp + 40);
            FS(1, F(31) * F(1));
            FS(0, F(0) + F(1));
            STFS(sp + 40, 0);
        }
    }
    LFS(3, sp + 44);
    R(3) = sp + 192;
    LFS(2, sp + 40);
    LFS(1, sp + 36);
    BL(0x80A4F168u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(R(28) + AC_ANGLE_Y);
    R(3) = sp + 192;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A4F17Cu, hle_applyRotationY__4mMtxFPs);
    R(3) = R(28) + 1484;
    R(4) = sp + 192;
    BL(0x80A4F188u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(28) + 1484;
    R(4) = sp + 24;
    BL(0x80A4F194u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(28) + 1484;
    R(4) = 0;
    BL(0x80A4F1A0u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(28) + 1484);
    R(3) = R(28) + 1484;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A4F1B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(28) + 3516);
    R(3) = sp + 192;
    STFS(sp + 24, 0);
    LFS(2, KH_RO_2584);
    LFS(0, R(28) + 3520);
    STFS(sp + 28, 0);
    LFS(4, sp + 44);
    LFS(0, R(28) + 3524);
    STFS(sp + 32, 0);
    LFS(3, KH_RO_259C);
    LFS(0, R(28) + AC_SCALE_Y);
    FS(3, F(4) - F(3));
    LFS(1, sp + 36);
    FS(2, F(2) * F(0));
    LFS(0, sp + 40);
    STFS(sp + 44, 3);
    FS(2, F(0) + F(2));
    STFS(sp + 40, 2);
    BL(0x80A4F200u, PSMTXTrans_801C0BD0);
    LFS(1, sp + 24);
    R(3) = sp + 144;
    LFS(2, sp + 28);
    LFS(3, sp + 32);
    BL(0x80A4F214u, PSMTXScale_801C0C60);
    R(3) = sp + 192;
    R(4) = sp + 144;
    R(5) = R(3);
    BL(0x80A4F224u, PSMTXConcat_801C0540);
    R(0) = gm_u16(R(28) + AC_ANGLE_Y);
    R(3) = sp + 192;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A4F238u, hle_applyRotationY__4mMtxFPs);
    LFS(1, KH_RO_2594);
    R(3) = sp + 96;
    LFS(2, KH_RO_2590);
    FU(3) = FU(1);
    BL(0x80A4F24Cu, PSMTXTrans_801C0BD0);
    R(3) = sp + 192;
    R(4) = sp + 96;
    R(5) = R(3);
    BL(0x80A4F25Cu, PSMTXConcat_801C0540);
    R(0) = gm_u16(R(28) + AC_ANGLE_X);
    R(3) = sp + 192;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A4F270u, hle_applyRotationX__4mMtxFPs);
    LFS(1, KH_RO_2594);
    R(3) = sp + 48;
    LFS(2, KH_RO_25B0);
    FU(3) = FU(1);
    BL(0x80A4F284u, PSMTXTrans_801C0BD0);
    R(3) = sp + 192;
    R(4) = sp + 48;
    R(5) = R(3);
    BL(0x80A4F294u, PSMTXConcat_801C0540);
    R(3) = R(28) + 1420;
    R(4) = sp + 192;
    BL(0x80A4F2A0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(28) + 1420;
    R(4) = 0;
    BL(0x80A4F2ACu, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(28) + 1420);
    R(3) = R(28) + 1420;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A4F2C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A4F2F0: (by use) calls PSMTXTrans, applyRotationY, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d, calcWorld__Q23m3d5mdl_cFb, PSMTXScale ..; 3 virtual / pointer calls */
static void kh_fF2F0(GM_CTX) {
    I2_FN(0x80A4F2F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, KH_RO_2560);
    NV_R(30, R(3));
    LFS(3, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_X);
    LFS(4, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_SCALE_Z);
    LFS(5, R(3) + AC_SCALE_Y);
    LFS(0, R(3) + AC_SCALE_X);
    STFS(sp + 24, 0);
    LFS(0, KH_RO_257C);
    STFS(sp + 28, 5);
    STFS(sp + 32, 2);
    LFS(2, R(3) + 3588);
    R(3) = sp + 192;
    STFS(sp + 36, 1);
    FS(0, F(2) - F(0));
    STFS(sp + 44, 3);
    FS(2, F(4) + F(0));
    STFS(sp + 40, 2);
    BL(0x80A4F358u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(R(30) + AC_ANGLE_Y);
    R(3) = sp + 192;
    gm_set_u16(sp + 20, R(0));
    R(4) = sp + 20;
    BL(0x80A4F36Cu, hle_applyRotationY__4mMtxFPs);
    R(3) = R(30) + 1484;
    R(4) = sp + 192;
    BL(0x80A4F378u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1484;
    R(4) = sp + 24;
    BL(0x80A4F384u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1484;
    R(4) = 0;
    BL(0x80A4F390u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(30) + 1484);
    R(3) = R(30) + 1484;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A4F3A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(30) + 3516);
    R(3) = sp + 192;
    STFS(sp + 24, 0);
    LFS(1, sp + 44);
    LFS(0, KH_RO_259C);
    LFS(2, R(30) + 3520);
    FS(3, F(1) - F(0));
    STFS(sp + 28, 2);
    LFS(2, sp + 40);
    LFS(0, KH_RO_2584);
    LFS(4, R(30) + 3524);
    FS(2, F(2) + F(0));
    LFS(1, sp + 36);
    STFS(sp + 32, 4);
    STFS(sp + 44, 3);
    STFS(sp + 40, 2);
    BL(0x80A4F3E8u, PSMTXTrans_801C0BD0);
    LFS(1, sp + 24);
    R(3) = sp + 144;
    LFS(2, sp + 28);
    LFS(3, sp + 32);
    BL(0x80A4F3FCu, PSMTXScale_801C0C60);
    R(3) = sp + 192;
    R(4) = sp + 144;
    R(5) = R(3);
    BL(0x80A4F40Cu, PSMTXConcat_801C0540);
    R(0) = gm_u16(R(30) + AC_ANGLE_Y);
    R(3) = sp + 192;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A4F420u, hle_applyRotationY__4mMtxFPs);
    LFS(1, KH_RO_2594);
    R(3) = sp + 96;
    LFS(2, KH_RO_2590);
    FU(3) = FU(1);
    BL(0x80A4F434u, PSMTXTrans_801C0BD0);
    R(3) = sp + 192;
    R(4) = sp + 96;
    R(5) = R(3);
    BL(0x80A4F444u, PSMTXConcat_801C0540);
    R(0) = gm_u16(R(30) + AC_ANGLE_X);
    R(3) = sp + 192;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A4F458u, hle_applyRotationX__4mMtxFPs);
    LFS(1, KH_RO_2594);
    R(3) = sp + 48;
    LFS(2, KH_RO_25B0);
    FU(3) = FU(1);
    BL(0x80A4F46Cu, PSMTXTrans_801C0BD0);
    R(3) = sp + 192;
    R(4) = sp + 48;
    R(5) = R(3);
    BL(0x80A4F47Cu, PSMTXConcat_801C0540);
    R(3) = R(30) + 1420;
    R(4) = sp + 192;
    BL(0x80A4F488u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1420;
    R(4) = 0;
    BL(0x80A4F494u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(30) + 1420);
    R(3) = R(30) + 1420;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A4F4A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(30) + 3528);
    R(3) = sp + 192;
    LFS(2, R(30) + 3532);
    LFS(3, R(30) + 3536);
    LFS(0, R(30) + 3540);
    STFS(sp + 24, 0);
    LFS(0, R(30) + 3544);
    STFS(sp + 28, 0);
    LFS(0, R(30) + 3548);
    STFS(sp + 36, 1);
    STFS(sp + 40, 2);
    STFS(sp + 44, 3);
    STFS(sp + 32, 0);
    BL(0x80A4F4E0u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(R(30) + AC_ANGLE_Y);
    R(3) = sp + 192;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A4F4F4u, hle_applyRotationY__4mMtxFPs);
    R(3) = R(30) + 1548;
    R(4) = sp + 192;
    BL(0x80A4F500u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1548;
    R(4) = sp + 24;
    BL(0x80A4F50Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1548;
    R(4) = 0;
    BL(0x80A4F518u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(30) + 1548);
    R(3) = R(30) + 1548;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A4F52Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A4F550: (by use) calls fn_80064AF0, PSMTXTrans, applyRotationY, PSMTXConcat, applyRotationX, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; 3 virtual / pointer calls */
static void kh_fF550(GM_CTX) {
    I2_FN(0x80A4F550u);
    gptr sp = gm_frame_sp;
    NV_R(31, KH_RO_2560);
    NV_R(29, R(3));
    LFS(0, R(3) + AC_SCALE_Z);
    LFS(1, R(3) + AC_SCALE_Y);
    LFS(2, R(3) + AC_SCALE_X);
    STFS(sp + 40, 2);
    STFS(sp + 44, 1);
    STFS(sp + 48, 0);
    R(0) = gm_u32(R(3) + 3616);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        NV_R(30, 0);
        for (;;) {                                  /* (entered at its test) */
            R(0) = gm_u32(R(29) + 3616);
            R(3) = R(30) & 0xFFu;
            cr_cmp_u(ctx, 0, R(3), R(0));
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
            R(6) = R(30) & 0xFFu;
            R(3) = sp + 52;
            R(0) = (uint32_t)((int32_t)R(6) * 12);
            R(4) = sp + 32;
            R(5) = 1;
            R(7) = R(29) + R(0);
            LFS(0, R(7) + 3000);
            R(0) = (uint32_t)((int32_t)R(6) * 6);
            STFS(sp + 52, 0);
            LFS(0, R(7) + 3004);
            R(6) = R(29) + R(0);
            STFS(sp + 56, 0);
            R(0) = (uint32_t)gm_s16(R(6) + 3420);
            gm_set_u16(sp + 32, R(0));
            R(0) = (uint32_t)gm_s16(R(6) + 3422);
            gm_set_u16(sp + 34, R(0));
            R(0) = (uint32_t)gm_s16(R(6) + 3424);
            gm_set_u16(sp + 36, R(0));
            BL(0x80A4F5F0u, hle_fn_80064AF0);
            LFS(3, sp + 60);
            R(3) = sp + 352;
            LFS(2, sp + 56);
            LFS(1, sp + 52);
            BL(0x80A4F604u, PSMTXTrans_801C0BD0);
            R(0) = gm_u16(sp + 34);
            R(3) = sp + 352;
            gm_set_u16(sp + 28, R(0));
            R(4) = sp + 28;
            BL(0x80A4F618u, hle_applyRotationY__4mMtxFPs);
            LFS(1, KH_RO_2594);
            R(3) = sp + 304;
            LFS(2, KH_RO_2590);
            FU(3) = FU(1);
            BL(0x80A4F62Cu, PSMTXTrans_801C0BD0);
            R(3) = sp + 352;
            R(4) = sp + 304;
            R(5) = R(3);
            BL(0x80A4F63Cu, PSMTXConcat_801C0540);
            R(0) = gm_u16(R(29) + AC_ANGLE_X);
            R(3) = sp + 352;
            gm_set_u16(sp + 24, R(0));
            R(4) = sp + 24;
            BL(0x80A4F650u, hle_applyRotationX__4mMtxFPs);
            LFS(1, KH_RO_2594);
            R(3) = sp + 256;
            LFS(2, KH_RO_25B0);
            FU(3) = FU(1);
            BL(0x80A4F664u, PSMTXTrans_801C0BD0);
            R(3) = sp + 352;
            R(4) = sp + 256;
            R(5) = R(3);
            BL(0x80A4F674u, PSMTXConcat_801C0540);
            R(0) = rotl32(R(30), 6) & 0x3FC0u;
            R(4) = sp + 352;
            R(3) = R(29) + R(0);
            NV_R(28, R(3) + 1548);
            R(3) = R(28);
            BL(0x80A4F68Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
            R(3) = R(28);
            R(4) = sp + 40;
            BL(0x80A4F698u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
            R(3) = R(28);
            R(4) = 0;
            BL(0x80A4F6A4u, hle_calcWorld__Q23m3d5mdl_cFb);
            R(12) = gm_u32(R(28) + 0);
            R(3) = R(28);
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A4F6B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            NV_R(30, R(30) + 1);
        }
    }
    LFS(0, R(29) + 2988);
    R(3) = sp + 52;
    STFS(sp + 52, 0);
    R(4) = sp + 32;
    R(5) = 1;
    LFS(0, R(29) + 2992);
    STFS(sp + 56, 0);
    R(0) = (uint32_t)gm_s16(R(29) + 3414);
    gm_set_u16(sp + 32, R(0));
    R(0) = (uint32_t)gm_s16(R(29) + 3416);
    gm_set_u16(sp + 34, R(0));
    R(0) = (uint32_t)gm_s16(R(29) + 3418);
    gm_set_u16(sp + 36, R(0));
    BL(0x80A4F704u, hle_fn_80064AF0);
    LFS(3, sp + 60);
    R(3) = sp + 352;
    LFS(2, sp + 56);
    LFS(1, sp + 52);
    BL(0x80A4F718u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 34);
    R(3) = sp + 352;
    gm_set_u16(sp + 20, R(0));
    R(4) = sp + 20;
    BL(0x80A4F72Cu, hle_applyRotationY__4mMtxFPs);
    LFS(1, KH_RO_2594);
    R(3) = sp + 208;
    LFS(2, KH_RO_2590);
    FU(3) = FU(1);
    BL(0x80A4F740u, PSMTXTrans_801C0BD0);
    R(3) = sp + 352;
    R(4) = sp + 208;
    R(5) = R(3);
    BL(0x80A4F750u, PSMTXConcat_801C0540);
    R(0) = gm_u16(R(29) + AC_ANGLE_X);
    R(3) = sp + 352;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A4F764u, hle_applyRotationX__4mMtxFPs);
    LFS(1, KH_RO_2594);
    R(3) = sp + 160;
    LFS(2, KH_RO_25B0);
    FU(3) = FU(1);
    BL(0x80A4F778u, PSMTXTrans_801C0BD0);
    R(3) = sp + 352;
    R(4) = sp + 160;
    R(5) = R(3);
    BL(0x80A4F788u, PSMTXConcat_801C0540);
    R(3) = R(29) + 1484;
    R(4) = sp + 352;
    BL(0x80A4F794u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(29) + 1484;
    R(4) = sp + 40;
    BL(0x80A4F7A0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(29) + 1484;
    R(4) = 0;
    BL(0x80A4F7ACu, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(29) + 1484);
    R(3) = R(29) + 1484;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A4F7C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(29) + 2976);
    R(3) = sp + 52;
    STFS(sp + 52, 0);
    R(4) = sp + 32;
    R(5) = 1;
    LFS(0, R(29) + 2980);
    STFS(sp + 56, 0);
    R(0) = (uint32_t)gm_s16(R(29) + 3408);
    gm_set_u16(sp + 32, R(0));
    R(0) = (uint32_t)gm_s16(R(29) + 3410);
    gm_set_u16(sp + 34, R(0));
    R(0) = (uint32_t)gm_s16(R(29) + 3412);
    gm_set_u16(sp + 36, R(0));
    BL(0x80A4F7F8u, hle_fn_80064AF0);
    LFS(3, sp + 60);
    R(3) = sp + 352;
    LFS(2, sp + 56);
    LFS(1, sp + 52);
    BL(0x80A4F80Cu, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 34);
    R(3) = sp + 352;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A4F820u, hle_applyRotationY__4mMtxFPs);
    LFS(1, KH_RO_2594);
    R(3) = sp + 112;
    LFS(2, KH_RO_2590);
    FU(3) = FU(1);
    BL(0x80A4F834u, PSMTXTrans_801C0BD0);
    R(3) = sp + 352;
    R(4) = sp + 112;
    R(5) = R(3);
    BL(0x80A4F844u, PSMTXConcat_801C0540);
    R(0) = gm_u16(R(29) + AC_ANGLE_X);
    R(3) = sp + 352;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A4F858u, hle_applyRotationX__4mMtxFPs);
    LFS(1, KH_RO_2594);
    R(3) = sp + 64;
    LFS(2, KH_RO_25B0);
    FU(3) = FU(1);
    BL(0x80A4F86Cu, PSMTXTrans_801C0BD0);
    R(3) = sp + 352;
    R(4) = sp + 64;
    R(5) = R(3);
    BL(0x80A4F87Cu, PSMTXConcat_801C0540);
    R(3) = R(29) + 1420;
    R(4) = sp + 352;
    BL(0x80A4F888u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(29) + 1420;
    R(4) = sp + 40;
    BL(0x80A4F894u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(29) + 1420;
    R(4) = 0;
    BL(0x80A4F8A0u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(29) + 1420);
    R(3) = R(29) + 1420;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A4F8B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A4F8E0: (by use) calls fn_80064AF0, PSMTXTrans, applyRotationY, applyRotationX, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d ..; 1 virtual / pointer call */
static void kh_fF8E0(GM_CTX) {
    I2_FN(0x80A4F8E0u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 16;
    NV_R(31, R(3));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
    gm_set_u16(sp + 16, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
    gm_set_u16(sp + 18, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    gm_set_u16(sp + 20, R(0));
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 60, 2);
    STFS(sp + 64, 1);
    STFS(sp + 68, 0);
    LFS(0, R(3) + AC_SCALE_Z);
    LFS(1, R(3) + AC_SCALE_Y);
    LFS(2, R(3) + AC_SCALE_X);
    R(3) = sp + 60;
    STFS(sp + 48, 2);
    STFS(sp + 28, 1);
    STFS(sp + 44, 0);
    BL(0x80A4F94Cu, hle_fn_80064AF0);
    LFS(3, sp + 68);
    R(3) = sp + 120;
    LFS(2, sp + 64);
    LFS(1, sp + 60);
    BL(0x80A4F960u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 18);
    R(3) = sp + 120;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A4F974u, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 16);
    R(3) = sp + 120;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A4F988u, hle_applyRotationX__4mMtxFPs);
    R(3) = R(31) + 1420;
    R(4) = sp + 120;
    BL(0x80A4F994u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1420;
    R(4) = R(31) + 220;
    BL(0x80A4F9A0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1420;
    R(4) = 0;
    BL(0x80A4F9ACu, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(31) + 1420;
    R(5) = sp + 72;
    R(4) = 2;
    BL(0x80A4F9BCu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(2, sp + 116);
    R(3) = R(31) + 1420;
    LFS(1, sp + 100);
    LFS(0, sp + 84);
    STFS(R(31) + 3552, 0);
    STFS(R(31) + 3556, 1);
    STFS(R(31) + 3560, 2);
    R(12) = gm_u32(R(31) + 1420);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A4F9E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A4FA00: (by use) no calls */
static void kh_fFA00(GM_CTX) {
    R(5) = 0x80AD0000u;
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + 3588);
    R(4) = 0x80AD0000u;
    LFS(0, KH_RO_257C);
    STFS(R(3) + 3532, 1);
    FS(2, F(2) - F(0));
    LFS(0, KH_RO_2598);
    FS(0, F(2) * F(0));
    STFS(R(3) + 3544, 0);
}

/* 0x80A4FA30: (by use) no calls */
static void kh_fFA30(GM_CTX) {
    int skip_80A4FAE8 = 0;
    int skip_80A4FB5C = 0;
    R(5) = 0x80430000u;
    R(4) = gm_u32(R(3) + 3608);
    R(6) = gm_u32(D_80429E00);
    R(5) = 0x80AD0000u;
    R(0) = R(4) - 1;
    R(4) = 0;
    LFS(4, R(6) + 56);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    LFS(0, R(6) + 64);
    R(5) = KH_RO_2560;
    FS(8, F(4) + F(0));
    if (CR_BIT(ctx, 1)) {
        R(0) = gm_u32(R(3) + 3600);
        LFS(6, R(6) + 60);
        LFS(0, R(6) + 68);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        FS(9, F(6) - F(0));
        if (!CR_BIT(ctx, 2)) skip_80A4FAE8 = 1;
        if (!skip_80A4FAE8) {
            LFS(2, KH_RO_258C);
            LFS(0, R(3) + 792);
            LFS(1, R(3) + AC_POS_X);
            FS(2, F(2) * F(0));
            FS(0, F(1) + F(2));
            cr_fcmp(ctx, 0, F(4), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) skip_80A4FB5C = 1;
            if (!skip_80A4FB5C) {
                FS(0, F(1) - F(2));
                cr_fcmp(ctx, 0, F(8), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                if (!CR_BIT(ctx, 2)) skip_80A4FB5C = 1;
                if (!skip_80A4FB5C) {
                    R(4) = 1;
                    skip_80A4FB5C = 1;
                }
            }
        }
    }
    if (!skip_80A4FAE8 && !skip_80A4FB5C) {
        LFS(2, KH_RO_258C);
        LFS(0, R(3) + 792);
        LFS(1, R(3) + AC_POS_X);
        FS(2, F(2) * F(0));
        FS(0, F(1) + F(2));
        cr_fcmp(ctx, 0, F(4), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) skip_80A4FB5C = 1;
        if (!skip_80A4FB5C) {
            FS(0, F(1) - F(2));
            cr_fcmp(ctx, 0, F(8), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) skip_80A4FB5C = 1;
            if (!skip_80A4FB5C) {
                R(4) = 1;
                skip_80A4FB5C = 1;
            }
        }
    }
    if (!skip_80A4FB5C) {
        LFS(1, KH_RO_258C);
        LFS(0, R(3) + 792);
        LFS(3, KH_RO_2584);
        FS(2, F(1) * F(0));
        LFS(1, R(3) + AC_POS_X);
        FS(7, F(4) - F(3));
        LFS(4, KH_RO_25B8);
        LFS(5, KH_RO_257C);
        FS(8, F(8) + F(3));
        FS(0, F(1) + F(2));
        FS(3, F(6) + F(5));
        FS(9, F(9) - F(4));
        cr_fcmp(ctx, 0, F(7), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            FS(0, F(1) - F(2));
            cr_fcmp(ctx, 0, F(8), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                LFS(1, R(3) + AC_POS_Y);
                cr_fcmp(ctx, 0, F(3), F(1));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    LFS(0, R(3) + 796);
                    FS(0, F(1) + F(0));
                    cr_fcmp(ctx, 0, F(9), F(0));
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                    if (CR_BIT(ctx, 2)) {
                        R(4) = 1;
                    }
                }
            }
        }
    }
    R(3) = R(4);
}

/* 0x80A4FB70: (by use) no calls */
static void kh_fFB70(GM_CTX) {
    R(0) = 2;
    R(4) = 0;
    ctx->ctr = R(0);
    R(0) = R(0) | 0x0u;
    for (;;) {
        R(0) = gm_u32(R(3) + 2884);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(4);
            return;
        }
        R(0) = gm_u32(R(3) + 2888);
        R(4) = R(4) + 1;
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(4);
            return;
        }
        R(0) = gm_u32(R(3) + 2892);
        R(4) = R(4) + 1;
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(4);
            return;
        }
        R(0) = gm_u32(R(3) + 2896);
        R(4) = R(4) + 1;
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(4);
            return;
        }
        R(0) = gm_u32(R(3) + 2900);
        R(4) = R(4) + 1;
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(4);
            return;
        }
        R(0) = gm_u32(R(3) + 2904);
        R(4) = R(4) + 1;
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(4);
            return;
        }
        R(0) = gm_u32(R(3) + 2908);
        R(4) = R(4) + 1;
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(4);
            return;
        }
        R(0) = gm_u32(R(3) + 2912);
        R(4) = R(4) + 1;
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(4);
            return;
        }
        R(0) = gm_u32(R(3) + 2916);
        R(4) = R(4) + 1;
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(4);
            return;
        }
        R(0) = gm_u32(R(3) + 2920);
        R(4) = R(4) + 1;
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(4);
            return;
        }
        R(3) = R(3) + 40;
        R(4) = R(4) + 1;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(3) = -1;
}

/* 0x80A4FC80: (by use) calls search */
static void kh_fFC80(GM_CTX) {
    I2_FN(0x80A4FC80u);
    NV_R(31, 0);
    NV_R(30, R(3));
    NV_R(29, 0);
    for (;;) {
        R(3) = gm_u32(R(30) + 2884);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            BL(0x80A4FCB4u, hle_search__7fBase_cFUi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                gm_set_u32(R(30) + 2884, R(31));
            }
        }
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 20);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
}

/* 0x80A4FCF0: (by use) calls dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, cvtSndObjctPos, startSound, createEffect, setCurrentFrame__Q23m3d6fanm_cFf, fn_80094490; 6 calls to the row's own */
static void kh_fFCF0(GM_CTX) {
    I2_FN(0x80A4FCF0u);
    gptr sp = gm_frame_sp;
    int skip_80A4FE84 = 0;
    int skip_80A4FE8C = 0;
    int skip_80A4FFEC = 0;
    int skip_80A5000C = 0;
    int skip_80A50064 = 0;
    int skip_80A5008C = 0;
    int skip_80A50114 = 0;
    int skip_80A50120 = 0;
    int skip_80A50140 = 0;
    R(0) = gm_u16(R(3) + 1280);
    NV_R(30, 0x80AD0000u);
    NV_R(27, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(30, KH_RO_2560);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        R(4) = 0x80430000u;
        R(4) = gm_u32(D_80429D48);
        R(0) = gm_u8(R(4) + 3019);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
        } else {
            R(4) = gm_u32(R(3) + 3612);
            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(4) - 1;
                gm_set_u32(R(3) + 3612, R(0));
            }
            R(0) = gm_u32(R(3) + 3612);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = R(27);
                BL(0x80A4FD68u, hle_fn_3_ACC60);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = 0;
                } else {
                    R(3) = R(27);
                    BL(0x80A4FD80u, hle_fn_3_ACDA0);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), -1);
                    NV_R(31, R(3));
                    if (CR_BIT(ctx, 2)) {
                        R(3) = 0;
                    } else {
                        R(3) = R(3) ^ 0x80000000u;
                        R(0) = 0x43300000u;
                        gm_set_u32(sp + 60, R(3));
                        R(3) = KH_RO_25C8;
                        { uint32_t ea_ = KH_RO_25E0; FU(2) = ld64(base, ea_); }
                        gm_set_u32(sp + 56, R(0));
                        R(4) = gm_u32(R(27) + 3608);
                        { uint32_t ea_ = sp + 56; FU(0) = ld64(base, ea_); }
                        LFS(1, KH_RO_2584);
                        R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                        FS(0, F(0) - F(2));
                        R(5) = gm_u32(R(27) + 3596);
                        LFS(3, R(27) + AC_POS_Y);
                        cr_cmp_u(ctx, 0, R(4), 0x1u);
                        LFS(2, R(3) + R(0));
                        FS(0, F(1) * F(0));
                        FS(3, F(3) + F(2));
                        gm_set_u32(R(27) + 3612, R(5));
                        LFS(2, R(27) + AC_POS_X);
                        FU(0) = FU(0) ^ 0x8000000000000000ull;
                        STFS(sp + 40, 2);
                        STFS(sp + 44, 3);
                        STFS(sp + 48, 0);
                        if (CR_BIT(ctx, 2)) {
                            LFS(0, R(27) + AC_POS_Z);
                            FS(0, F(0) - F(1));
                            STFS(sp + 48, 0);
                        }
                        R(0) = gm_u32(R(27) + 3608);
                        cr_cmp_u(ctx, 0, R(0), 0x1u);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = gm_u32(R(27) + 3616);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            if (!CR_BIT(ctx, 2)) {
                                R(0) = 0x43300000u;
                                gm_set_u32(sp + 60, R(3));
                                { uint32_t ea_ = KH_RO_25C0; FU(3) = ld64(base, ea_); }
                                gm_set_u32(sp + 56, R(0));
                                LFS(2, KH_RO_2584);
                                { uint32_t ea_ = sp + 56; FU(0) = ld64(base, ea_); }
                                LFS(1, R(27) + AC_SCALE_Y);
                                FS(3, F(0) - F(3));
                                LFS(0, sp + 44);
                                FS(2, F(2) * F(3));
                                FS(1, F(2) * F(1));
                                FS(0, F(0) + F(1));
                                STFS(sp + 44, 0);
                            }
                        }
                        R(0) = gm_u32(R(27) + 3620);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (!CR_BIT(ctx, 2)) {
                            cr_cmp_u(ctx, 0, R(0), 0x1u);
                            if (!CR_BIT(ctx, 2)) skip_80A4FE84 = 1;
                            if (!skip_80A4FE84) {
                                NV_R(29, 18);
                                NV_R(28, 1);
                                skip_80A4FE8C = 1;
                            }
                        }
                        if (!skip_80A4FE84 && !skip_80A4FE8C) {
                            R(3) = R(27);
                            R(4) = R(27) + 172;
                            NV_R(29, 0);
                            BL(0x80A4FE68u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
                            NV_R(28, R(3) & 0xFFu);
                            skip_80A4FE8C = 1;
                        }
                        if (!skip_80A4FE8C) {
                            NV_R(29, 2);
                            NV_R(28, 0);
                        }
                        R(0) = gm_u32(R(27) + 3608);
                        R(4) = rotl32(R(31), 8) & 0xFFFFFF00u;
                        R(3) = gm_u32(R(27) + 4);
                        NV_R(29, R(29) | R(4));
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        R(0) = R(3) & 0x300000u;
                        NV_R(29, R(29) | R(0));
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = 0;
                            gm_set_u8(sp + 8, R(0));
                            R(0) = gm_u32(R(27) + 3600);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                            if (!CR_BIT(ctx, 2)) skip_80A4FFEC = 1;
                            if (!skip_80A4FFEC) {
                                R(0) = gm_u32(R(27) + 3624);
                                R(4) = R(29);
                                R(3) = sp + 40;
                                R(5) = sp + 8;
                                R(6) = R(0) & 0xFFFFu;
                                BL(0x80A4FFE8u, hle_fn_3_AA270);
                                skip_80A5000C = 1;
                            }
                        }
                        if (!skip_80A4FFEC && !skip_80A5000C) {
                            LFS(1, KH_RO_2574);
                            LFS(0, KH_RO_2594);
                            cr_fcmp(ctx, 0, F(1), F(0));
                            if (!CR_BIT(ctx, 2)) {
                                FU(0) = fctiw_bits(F(1), 1);
                                { uint32_t ea_ = sp + 56; st64(base, ea_, FU(0)); }
                                R(4) = gm_u32(sp + 60);
                                cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                                if (CR_BIT(ctx, 2)) {
                                    R(4) = 1;
                                }
                                R(3) = R(4) ^ 0x80000000u;
                                R(0) = 0x43300000u;
                                gm_set_u32(sp + 68, R(3));
                                R(3) = rotl32(R(4), 28) & 0xF0000000u;
                                { uint32_t ea_ = KH_RO_25E0; FU(3) = ld64(base, ea_); }
                                NV_R(29, R(29) | R(3));
                                gm_set_u32(sp + 64, R(0));
                                LFS(1, KH_RO_25D4);
                                { uint32_t ea_ = sp + 64; FU(2) = ld64(base, ea_); }
                                LFS(0, sp + 44);
                                FS(2, F(2) - F(3));
                                FS(1, F(1) * F(2));
                                FS(0, F(0) + F(1));
                                STFS(sp + 44, 0);
                            }
                            cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
                            if (!CR_BIT(ctx, 2)) {
                                LFS(1, sp + 40);
                                LFS(0, KH_RO_25D8);
                                FS(0, F(1) - F(0));
                                STFS(sp + 40, 0);
                            } else {
                                LFS(1, sp + 40);
                                LFS(0, KH_RO_25D8);
                                FS(0, F(1) + F(0));
                                STFS(sp + 40, 0);
                            }
                            R(0) = gm_u32(R(27) + 3600);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                            if (CR_BIT(ctx, 2)) {
                                LFS(1, R(27) + AC_POS_Z);
                                R(4) = R(29);
                                LFS(0, KH_RO_25B8);
                                R(3) = sp + 40;
                                FS(0, F(1) - F(0));
                                STFS(sp + 48, 0);
                                BL(0x80A4FF60u, hle_fn_3_AA2F0);
                            } else {
                                R(0) = gm_u32(R(27) + 3604);
                                R(3) = sp + 40;
                                R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
                                R(4) = R(29) | R(0);
                                BL(0x80A4FF78u, hle_fn_3_AA390);
                            }
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            if (CR_BIT(ctx, 2)) skip_80A5008C = 1;
                            if (!skip_80A5008C) {
                                R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
                                R(4) = gm_u32(R(3) + 0);
                                R(3) = R(27) + R(0);
                                R(5) = 0x80430000u;
                                gm_set_u32(R(3) + 2884, R(4));
                                R(3) = sp + 32;
                                R(4) = sp + 40;
                                NV_R(29, gm_u32(D_80429D60));
                                BL(0x80A4FFA4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                                R(3) = R(29);
                                R(5) = sp + 32;
                                R(4) = 449;
                                R(6) = 0;
                                BL(0x80A4FFB8u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                                skip_80A5008C = 1;
                            }
                        }
                        if (!skip_80A5000C && !skip_80A5008C) {
                            R(4) = gm_u32(R(27) + 3604);
                            R(3) = sp + 40;
                            R(0) = gm_u32(R(27) + 3624);
                            R(5) = sp + 8;
                            R(4) = rotl32(R(4), 12) & 0xFFFFF000u;
                            R(4) = R(29) | R(4);
                            R(6) = R(0) & 0xFFFFu;
                            BL(0x80A5000Cu, hle_fn_3_AA310);
                        }
                        if (!skip_80A5008C) {
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            if (!CR_BIT(ctx, 2)) {
                                R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
                                R(4) = gm_u32(R(3) + 0);
                                R(3) = R(27) + R(0);
                                gm_set_u32(R(3) + 2884, R(4));
                                R(0) = gm_u32(R(27) + 3600);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                                if (!CR_BIT(ctx, 2)) skip_80A50064 = 1;
                                if (!skip_80A50064) {
                                    R(4) = 0x80430000u;
                                    R(3) = sp + 24;
                                    NV_R(29, gm_u32(D_80429D60));
                                    R(4) = sp + 40;
                                    BL(0x80A5004Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                                    R(3) = R(29);
                                    R(5) = sp + 24;
                                    R(4) = 445;
                                    R(6) = 0;
                                    BL(0x80A50060u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                                    skip_80A5008C = 1;
                                }
                            }
                            if (!skip_80A50064 && !skip_80A5008C) {
                                R(3) = 0;
                                R(11) = sp + 96;
                                return;
                            }
                            if (!skip_80A5008C) {
                                R(4) = 0x80430000u;
                                R(3) = sp + 16;
                                NV_R(29, gm_u32(D_80429D60));
                                R(4) = sp + 40;
                                BL(0x80A50078u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                                R(3) = R(29);
                                R(5) = sp + 16;
                                R(4) = 452;
                                R(6) = 0;
                                BL(0x80A5008Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                            }
                        }
                        LFS(0, KH_RO_25DC);
                        STFS(sp + 48, 0);
                        R(0) = gm_u32(R(27) + 3608);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (!CR_BIT(ctx, 2)) {
                            cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
                            if (CR_BIT(ctx, 2)) skip_80A50114 = 1;
                            if (!skip_80A50114) {
                                LFS(1, R(27) + AC_POS_X);
                                LFS(0, KH_RO_2590);
                                FS(0, F(1) - F(0));
                                skip_80A50120 = 1;
                            }
                        }
                        if (!skip_80A50114 && !skip_80A50120) {
                            cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
                            if (!CR_BIT(ctx, 2)) {
                                R(3) = 0x80AF0000u;
                                R(5) = R(27) + 3552;
                                R(3) = KH_DATA_6DC8;
                                R(4) = 0;
                                R(6) = 0;
                                R(7) = 0;
                                BL(0x80A500C4u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
                            } else {
                                R(3) = 0x80AF0000u;
                                R(5) = R(27) + 3552;
                                R(3) = KH_DATA_6DE0;
                                R(4) = 0;
                                R(6) = 0;
                                R(7) = 0;
                                BL(0x80A500E4u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
                            }
                            R(0) = 1;
                            gm_set_u16(R(27) + 3636, R(0));
                            LFS(1, KH_RO_2594);
                            R(3) = R(27) + 2572;
                            BL(0x80A500F8u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                            skip_80A50140 = 1;
                        }
                        if (!skip_80A50120 && !skip_80A50140) {
                            LFS(1, KH_RO_2590);
                            LFS(0, R(27) + AC_POS_X);
                            FS(0, F(1) + F(0));
                        }
                        if (!skip_80A50140) {
                            STFS(sp + 40, 0);
                            R(3) = sp + 40;
                            BL(0x80A5012Cu, fn_80094490);
                            R(0) = 1;
                            gm_set_u16(R(27) + 3636, R(0));
                            LFS(1, KH_RO_2594);
                            R(3) = R(27) + 2572;
                            BL(0x80A50140u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                        }
                        R(3) = 1;
                    }
                }
            } else {
                R(3) = 0;
            }
        }
    }
    R(11) = sp + 96;
}

/* 0x80A50170: (by use) calls dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, cvtSndObjctPos, startSound, fn_80094490, setCurrentFrame__Q23m3d6fanm_cFf; 3 calls to the row's own */
static void kh_f0170(GM_CTX) {
    I2_FN(0x80A50170u);
    gptr sp = gm_frame_sp;
    int skip_80A5027C = 0;
    int skip_80A50284 = 0;
    int skip_80A50304 = 0;
    int skip_80A50310 = 0;
    int skip_R0000 = 0;
    int skip_R0001 = 0;
    NV_R(29, 0x80AD0000u);
    NV_R(31, R(3));
    NV_R(29, KH_RO_2560);
    BL(0x80A50194u, hle_fn_3_ACC60);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 3632);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) skip_R0001 = 1;
        if (!skip_R0001) {
            R(3) = R(31);
            BL(0x80A501C0u, hle_fn_3_ACDA0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), -1);
            NV_R(30, R(3));
            if (CR_BIT(ctx, 2)) skip_R0000 = 1;
            if (!skip_R0000) {
                R(3) = R(3) ^ 0x80000000u;
                R(0) = 0x43300000u;
                gm_set_u32(sp + 44, R(3));
                R(3) = KH_RO_25C8;
                { uint32_t ea_ = KH_RO_25E0; FU(1) = ld64(base, ea_); }
                gm_set_u32(sp + 40, R(0));
                R(0) = gm_u32(R(31) + 3608);
                { uint32_t ea_ = sp + 40; FU(0) = ld64(base, ea_); }
                LFS(2, KH_RO_2584);
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                FS(0, F(0) - F(1));
                LFS(4, R(31) + AC_POS_Y);
                LFS(3, R(3) + R(0));
                LFS(5, R(31) + AC_POS_X);
                FS(1, F(2) * F(0));
                STFS(sp + 24, 5);
                FS(3, F(4) + F(3));
                LFS(0, KH_RO_257C);
                FU(1) = FU(1) ^ 0x8000000000000000ull;
                STFS(sp + 28, 3);
                STFS(sp + 32, 1);
                LFS(1, R(31) + 3588);
                FS(0, F(1) - F(0));
                FS(0, F(3) + F(0));
                STFS(sp + 28, 0);
                LFS(0, R(31) + AC_POS_Z);
                FS(0, F(0) - F(2));
                STFS(sp + 32, 0);
                R(0) = gm_u32(R(31) + 3620);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    cr_cmp_u(ctx, 0, R(0), 0x1u);
                    if (!CR_BIT(ctx, 2)) skip_80A5027C = 1;
                    if (!skip_80A5027C) {
                        NV_R(28, 18);
                        NV_R(27, 1);
                        skip_80A50284 = 1;
                    }
                }
                if (!skip_80A5027C && !skip_80A50284) {
                    R(3) = R(31);
                    R(4) = R(31) + 172;
                    NV_R(28, 0);
                    BL(0x80A50260u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
                    NV_R(27, R(3) & 0xFFu);
                    skip_80A50284 = 1;
                }
            }
        }
    }
    if (!skip_80A5027C && !skip_80A50284 && !skip_R0000 && !skip_R0001) {
        R(3) = 0;
        R(11) = sp + 80;
        return;
    }
    if (!skip_80A5027C && !skip_80A50284 && !skip_R0000) {
        R(3) = 0;
        R(11) = sp + 80;
        return;
    }
    if (!skip_80A5027C && !skip_80A50284) {
        R(3) = 0;
        R(11) = sp + 80;
        return;
    }
    if (!skip_80A50284) {
        NV_R(28, 2);
        NV_R(27, 0);
    }
    R(3) = rotl32(R(30), 8) & 0xFFFFFF00u;
    R(0) = 0;
    R(4) = R(28) | R(3);
    gm_set_u8(sp + 8, R(0));
    R(3) = sp + 24;
    R(5) = sp + 8;
    R(6) = 20;
    BL(0x80A502A4u, hle_fn_3_AA270);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(30), 2) & 0xFFFFFFFCu;
        R(4) = gm_u32(R(3) + 0);
        R(3) = R(31) + R(0);
        R(5) = 0x80430000u;
        gm_set_u32(R(3) + 2884, R(4));
        R(3) = sp + 16;
        R(4) = R(31) + 172;
        NV_R(30, gm_u32(D_80429D60));
        BL(0x80A502D8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(30);
        R(5) = sp + 16;
        R(4) = 445;
        R(6) = 0;
        BL(0x80A502ECu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
        if (CR_BIT(ctx, 2)) skip_80A50304 = 1;
        if (!skip_80A50304) {
            LFS(1, R(31) + AC_POS_X);
            LFS(0, KH_RO_2590);
            FS(1, F(1) - F(0));
            skip_80A50310 = 1;
        }
    }
    if (!skip_80A50304 && !skip_80A50310) {
        R(3) = 0;
        R(11) = sp + 80;
        return;
    }
    if (!skip_80A50310) {
        LFS(1, KH_RO_2590);
        LFS(0, R(31) + AC_POS_X);
        FS(1, F(1) + F(0));
    }
    LFS(0, KH_RO_25DC);
    R(3) = sp + 24;
    STFS(sp + 24, 1);
    STFS(sp + 32, 0);
    BL(0x80A50324u, fn_80094490);
    R(0) = 1;
    gm_set_u16(R(31) + 3636, R(0));
    LFS(1, KH_RO_2594);
    R(3) = R(31) + 2572;
    BL(0x80A50338u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(3) = 1;
    R(11) = sp + 80;
}

/* 0x80A50360: (by use) no calls */
static void kh_f0360(GM_CTX) {
    int skip_80A503A4 = 0;
    R(0) = gm_u8(R(3) + 3646);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(0, KH_RO_2594);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) skip_80A503A4 = 1;
        if (!skip_80A503A4) {
            R(3) = 1;
            return;
        }
    }
    if (!skip_80A503A4) {
        R(3) = 0x80AD0000u;
        LFS(0, KH_RO_2594);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80A503B0: (by use) referenced from 0x80010878 (a callback); calls isAnimationDone__Q23m3d6fanm_cFv; 1 virtual / pointer call */
static void kh_callback_03B0(GM_CTX) {
    I2_FN(0x80A503B0u);
    NV_R(31, R(3));
    R(0) = gm_u16(R(3) + 3636);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + 2572;
        BL(0x80A503D8u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u16(R(31) + 3636, R(0));
        }
        R(12) = gm_u32(R(31) + 1420);
        R(3) = R(31) + 1420;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A503FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A50410: initializeState_Wait (daEnKild_c::StateID_Wait) */
static void kh_initializeState_Wait(GM_CTX) {
    R(0) = gm_u32(R(3) + 3608);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 3600);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u32(R(3) + 3612, R(0));
            return;
        }
    }
    R(0) = 48;
    gm_set_u32(R(3) + 3612, R(0));
}

/* 0x80A50440: finalizeState_Wait (daEnKild_c::StateID_Wait) */
static void kh_finalizeState_Wait(GM_CTX) {
}

/* 0x80A50450: executeState_Wait (daEnKild_c::StateID_Wait) */
static void kh_executeState_Wait(GM_CTX) {
    I2_FN(0x80A50450u);
    NV_R(31, R(3));
    BL(0x80A50468u, hle_fn_3_ACF20);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 32;
        gm_set_u16(R(31) + 1280, R(0));
    }
    R(3) = R(31);
    BL(0x80A50480u, hle_fn_3_AD5E0);
}

/* 0x80A504A0: initializeState_Slide (daEnKild_c::StateID_Slide) */
static void kh_initializeState_Slide(GM_CTX) {
    I2_FN(0x80A504A0u);
    NV_R(31, R(3));
    LFS(5, R(3) + AC_POS_X);
    LFS(4, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_SCALE_X);
    LFS(1, R(3) + AC_SCALE_Y);
    LFS(0, R(3) + AC_SCALE_Z);
    STFS(R(3) + 3528, 5);
    STFS(R(3) + 3532, 4);
    STFS(R(3) + 3536, 3);
    STFS(R(3) + 3540, 2);
    STFS(R(3) + 3544, 1);
    STFS(R(3) + 3548, 0);
    BL(0x80A504E8u, hle_fn_3_ACC30);
    R(0) = 2;
    gm_set_u32(R(31) + 3628, R(0));
}

/* 0x80A50510: finalizeState_Slide (daEnKild_c::StateID_Slide) */
static void kh_finalizeState_Slide(GM_CTX) {
}

/* 0x80A50520: executeState_Slide (daEnKild_c::StateID_Slide) */
static void kh_executeState_Slide(GM_CTX) {
    I2_FN(0x80A50520u);
    int skip_80A505D0 = 0;
    int skip_80A50654 = 0;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 3628);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 3628, R(0));
    }
    R(0) = gm_u8(R(3) + 3640);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (!CR_BIT(ctx, 2)) skip_80A505D0 = 1;
        if (!skip_80A505D0) {
            R(0) = gm_u16(R(3) + 1280);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) skip_80A50654 = 1;
            if (!skip_80A50654) {
                LFS(2, R(3) + 3588);
                LFS(1, R(3) + 3592);
                LFS(0, R(3) + 3584);
                FS(1, F(2) - F(1));
                STFS(R(3) + 3588, 1);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (!CR_BIT(ctx, 0)) skip_80A50654 = 1;
                if (!skip_80A50654) {
                    R(4) = 8;
                    R(0) = 2;
                    STFS(R(3) + 3588, 0);
                    gm_set_u32(R(3) + 3628, R(4));
                    gm_set_u8(R(3) + 3640, R(0));
                    skip_80A50654 = 1;
                }
            }
        }
    }
    if (!skip_80A505D0 && !skip_80A50654) {
        R(0) = gm_u32(R(3) + 3628);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) skip_80A50654 = 1;
        if (!skip_80A50654) {
            R(0) = gm_u8(R(3) + 3647);
            R(0) = R(0) & 0x2u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                BL(0x80A50574u, hle_fn_3_AD3A0);
            }
            R(3) = 1;
            R(0) = 32;
            gm_set_u8(R(31) + 3640, R(3));
            gm_set_u16(R(31) + 1280, R(0));
            skip_80A50654 = 1;
        }
    }
    if (!skip_80A50654) {
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(3) + 3628);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(3) + 3647);
                R(0) = R(0) & 0x1u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(31);
                    BL(0x80A505F8u, hle_fn_3_AD3A0);
                }
                R(3) = 3;
                R(0) = 32;
                gm_set_u8(R(31) + 3640, R(3));
                gm_set_u16(R(31) + 1280, R(0));
            }
        } else {
            cr_cmp_u(ctx, 0, R(0), 0x3u);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u16(R(3) + 1280);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    LFS(2, R(3) + 3588);
                    LFS(1, R(3) + 3592);
                    LFS(0, R(3) + 3580);
                    FS(1, F(2) + F(1));
                    STFS(R(3) + 3588, 1);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                    if (CR_BIT(ctx, 2)) {
                        R(4) = 8;
                        R(0) = 0;
                        STFS(R(3) + 3588, 0);
                        gm_set_u32(R(3) + 3628, R(4));
                        gm_set_u8(R(3) + 3640, R(0));
                    }
                }
            }
        }
    }
    LFS(1, R(31) + 3588);
    R(3) = R(31) + 2656;
    BL(0x80A50660u, hle_fn_8007FD10);
    R(3) = R(31);
    BL(0x80A50668u, hle_fn_3_ACC30);
    R(0) = 0;
    gm_set_u32(R(31) + 3632, R(0));
    R(3) = R(31);
    BL(0x80A50678u, hle_fn_3_AD5E0);
}

/* 0x80A50690: initializeState_Fall (daEnKild_c::StateID_Fall) */
static void kh_initializeState_Fall(GM_CTX) {
    I2_FN(0x80A50690u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80AD0000u);
    LFS(4, R(3) + AC_POS_X);
    NV_R(31, KH_RO_2560);
    R(0) = gm_u32(R(3) + 3616);
    LFS(1, R(3) + AC_POS_X);
    NV_R(28, R(3));
    LFS(0, KH_RO_2590);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(2, R(3) + AC_POS_Z);
    FS(1, F(1) - F(0));
    LFS(31, KH_RO_2584);
    LFS(0, R(3) + AC_SCALE_Y);
    LFS(3, R(3) + AC_POS_Y);
    FU(1) = fctiw_bits(F(1), 1);
    STFS(sp + 8, 4);
    FS(0, F(31) * F(0));
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(1)); }
    FS(0, F(3) + F(0));
    R(0) = gm_u32(sp + 28);
    STFS(sp + 16, 2);
    NV_R(30, R(0) & 0xFFF0u);
    STFS(R(3) + 2988, 4);
    STFS(R(3) + 2976, 4);
    STFS(sp + 12, 0);
    if (!CR_BIT(ctx, 2)) {
        NV_R(25, KH_RO_25E8);
        NV_R(26, KH_RO_2608);
        NV_R(29, 0);
        NV_R(27, 0x80430000u);
        for (;;) {                                  /* (entered at its test) */
            R(0) = gm_u32(R(28) + 3616);
            R(3) = R(29) & 0xFFu;
            cr_cmp_u(ctx, 0, R(3), R(0));
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
            R(3) = 4;
            BL(0x80A5072Cu, rndInt__8dGameComFUl_800B2EE0);
            R(4) = R(29) & 0xFFu;
            R(0) = rotl32(R(3), 1) & 0xFEu;
            R(4) = (uint32_t)((int32_t)R(4) * 12);
            LFS(1, sp + 8);
            LFS(0, sp + 12);
            R(3) = 4;
            NV_R(24, R(28) + R(4));
            STFS(R(24) + 3000, 1);
            STFS(R(24) + 3004, 0);
            R(4) = gm_u8(R(28) + 3646);
            R(0) = R(4) + R(0);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            LFS(0, R(25) + R(0));
            STFS(R(24) + 3216, 0);
            BL(0x80A50768u, rndInt__8dGameComFUl_800B2EE0);
            LFS(0, sp + 12);
            R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
            LFS(1, R(26) + R(0));
            R(4) = R(30);
            FS(0, F(31) + F(0));
            STFS(R(24) + 3220, 1);
            R(6) = 0;
            R(7) = 0;
            R(3) = gm_u32(D_80429DD0);
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
            R(0) = gm_u32(sp + 28);
            R(0) = R(0) & 0xFFF0u;
            R(0) = (uint32_t)-(int32_t)R(0);
            R(5) = R(0) & 0xFFFFu;
            BL(0x80A507A8u, hle_placeTile__8BgGmBaseFUsUsii);
            LFS(1, R(28) + AC_SCALE_Y);
            NV_R(29, R(29) + 1);
            LFS(0, sp + 12);
            FS(1, F(31) * F(1));
            FS(0, F(0) + F(1));
            STFS(sp + 12, 0);
        }
    }
    LFS(1, sp + 12);
    NV_R(29, 0x80430000u);
    LFS(0, KH_RO_2584);
    R(4) = R(30);
    STFS(R(28) + 2992, 1);
    R(6) = 0;
    FS(0, F(0) + F(1));
    R(7) = 0;
    R(3) = gm_u32(D_80429DD0);
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 28);
    R(0) = R(0) & 0xFFF0u;
    R(0) = (uint32_t)-(int32_t)R(0);
    R(5) = R(0) & 0xFFFFu;
    BL(0x80A50810u, hle_placeTile__8BgGmBaseFUsUsii);
    LFS(2, KH_RO_2584);
    R(4) = R(30);
    LFS(1, R(28) + AC_SCALE_Y);
    R(6) = 0;
    LFS(0, sp + 12);
    R(7) = 0;
    FS(1, F(2) * F(1));
    R(3) = gm_u32(D_80429DD0);
    FS(0, F(0) + F(1));
    STFS(sp + 12, 0);
    FS(0, F(2) + F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 32; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 36);
    R(0) = R(0) & 0xFFF0u;
    R(0) = (uint32_t)-(int32_t)R(0);
    R(5) = R(0) & 0xFFFFu;
    BL(0x80A50858u, hle_placeTile__8BgGmBaseFUsUsii);
    LFS(0, sp + 12);
    R(3) = 4;
    STFS(R(28) + 2980, 0);
    BL(0x80A50868u, rndInt__8dGameComFUl_800B2EE0);
    R(4) = gm_u8(R(28) + 3646);
    R(0) = rotl32(R(3), 1) & 0xFEu;
    NV_R(29, KH_RO_25E8);
    R(3) = 4;
    R(0) = R(4) + R(0);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, R(29) + R(0));
    STFS(R(28) + 3192, 0);
    BL(0x80A5088Cu, rndInt__8dGameComFUl_800B2EE0);
    R(4) = gm_u8(R(28) + 3646);
    R(0) = rotl32(R(3), 1) & 0xFEu;
    R(3) = 4;
    R(0) = R(4) + R(0);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, R(29) + R(0));
    STFS(R(28) + 3204, 0);
    BL(0x80A508ACu, rndInt__8dGameComFUl_800B2EE0);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    NV_R(29, KH_RO_2608);
    LFS(0, R(29) + R(0));
    R(3) = 4;
    STFS(R(28) + 3196, 0);
    BL(0x80A508C4u, rndInt__8dGameComFUl_800B2EE0);
    R(0) = gm_u8(R(28) + 3646);
    R(3) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    LFS(1, R(29) + R(3));
    NV_R(29, 1);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = KH_RO_2618;
    LFS(0, R(3) + R(0));
    R(0) = 600;
    STFS(R(28) + 3208, 1);
    R(3) = R(28) + 2656;
    STFS(R(28) + 3576, 0);
    gm_set_u8(R(28) + 3642, R(29));
    gm_set_u16(R(28) + 3638, R(0));
    BL(0x80A508FCu, hle_release__9dBg_ctr_cFv);
    gm_set_u8(R(28) + 912, R(29));
    R(11) = sp + 80;
}

/* 0x80A50920: finalizeState_Fall (daEnKild_c::StateID_Fall) */
static void kh_finalizeState_Fall(GM_CTX) {
}

/* 0x80A50930: executeState_Fall (daEnKild_c::StateID_Fall) */
static void kh_executeState_Fall(GM_CTX) {
    I2_FN(0x80A50930u);
    NV_R(31, R(3));
    NV_R(30, KH_RO_2560);
    R(5) = (uint32_t)gm_s16(R(3) + 3412);
    LFS(1, R(3) + 3192);
    LFS(2, R(3) + 3576);
    R(0) = R(5) + 4096;
    LFS(0, R(3) + 3204);
    FS(1, F(1) + F(2));
    R(4) = (uint32_t)gm_s16(R(3) + 3418);
    FS(0, F(0) + F(2));
    gm_set_u16(R(3) + 3412, R(0));
    R(0) = R(4) + 4096;
    gm_set_u16(R(3) + 3418, R(0));
    STFS(R(3) + 3192, 1);
    STFS(R(3) + 3204, 0);
    BL(0x80A509A4u, hle_fn_3_AD590);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, KH_RO_2594);
        STFS(R(31) + 3192, 0);
    }
    LFS(1, R(31) + 3204);
    R(3) = R(31);
    BL(0x80A509C0u, hle_fn_3_AD590);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, KH_RO_2594);
        STFS(R(31) + 3204, 0);
    }
    LFS(0, R(31) + 3196);
    LFS(3, KH_RO_2620);
    LFS(1, R(31) + 3208);
    FS(2, F(0) - F(3));
    LFS(0, KH_RO_2624);
    FS(1, F(1) - F(3));
    STFS(R(31) + 3196, 2);
    cr_fcmp(ctx, 0, F(2), F(0));
    STFS(R(31) + 3208, 1);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        STFS(R(31) + 3196, 0);
    }
    LFS(1, R(31) + 3208);
    LFS(0, KH_RO_2624);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        STFS(R(31) + 3208, 0);
    }
    LFS(1, R(31) + 2976);
    LFS(0, R(31) + 3192);
    R(0) = gm_u32(R(31) + 3616);
    FS(7, F(1) + F(0));
    LFS(1, R(31) + 2980);
    LFS(0, R(31) + 3196);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(3, R(31) + 2984);
    FS(6, F(1) + F(0));
    LFS(2, R(31) + 3200);
    LFS(1, R(31) + 2988);
    FS(5, F(3) + F(2));
    LFS(0, R(31) + 3204);
    LFS(3, R(31) + 2992);
    FS(4, F(1) + F(0));
    LFS(2, R(31) + 3208);
    LFS(1, R(31) + 2996);
    LFS(0, R(31) + 3212);
    FS(2, F(3) + F(2));
    STFS(R(31) + 2976, 7);
    FS(0, F(1) + F(0));
    STFS(R(31) + 2980, 6);
    STFS(R(31) + 2984, 5);
    STFS(R(31) + 2988, 4);
    STFS(R(31) + 2992, 2);
    STFS(R(31) + 2996, 0);
    STFS(R(31) + AC_POS_X, 7);
    STFS(R(31) + AC_POS_Y, 6);
    if (!CR_BIT(ctx, 2)) {
        LFS(29, KH_RO_2594);
        NV_R(29, 0);
        LFS(30, KH_RO_2620);
        LFS(31, KH_RO_2624);
        for (;;) {                                  /* (entered at its test) */
            R(0) = gm_u32(R(31) + 3616);
            R(3) = R(29) & 0xFFu;
            cr_cmp_u(ctx, 0, R(3), R(0));
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
            R(4) = R(29) & 0xFFu;
            R(3) = R(31);
            R(0) = (uint32_t)((int32_t)R(4) * 6);
            R(5) = R(31) + R(0);
            R(6) = (uint32_t)((int32_t)R(4) * 12);
            R(4) = (uint32_t)gm_s16(R(5) + 3424);
            R(0) = R(4) + 4096;
            gm_set_u16(R(5) + 3424, R(0));
            NV_R(30, R(31) + R(6));
            LFS(1, R(30) + 3216);
            LFS(0, R(31) + 3576);
            FS(1, F(1) + F(0));
            STFS(R(30) + 3216, 1);
            BL(0x80A50AD8u, hle_fn_3_AD590);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                STFS(R(30) + 3216, 29);
            }
            LFS(0, R(30) + 3220);
            FS(0, F(0) - F(30));
            STFS(R(30) + 3220, 0);
            cr_fcmp(ctx, 0, F(0), F(31));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                STFS(R(30) + 3220, 31);
            }
            LFS(1, R(30) + 3000);
            NV_R(29, R(29) + 1);
            LFS(0, R(30) + 3216);
            FS(0, F(1) + F(0));
            STFS(R(30) + 3000, 0);
            LFS(1, R(30) + 3004);
            LFS(0, R(30) + 3220);
            FS(0, F(1) + F(0));
            STFS(R(30) + 3004, 0);
            LFS(1, R(30) + 3008);
            LFS(0, R(30) + 3224);
            FS(0, F(1) + F(0));
            STFS(R(30) + 3008, 0);
        }
    }
    R(3) = gm_u16(R(31) + 3638);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(3) - 1;
        gm_set_u16(R(31) + 3638, R(0));
    }
    R(0) = gm_u16(R(31) + 3638);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = gm_u8(R(31) + 912);
        R(3) = R(31);
        BL(0x80A50B70u, hle_Delete__13dStageActor_cFUc);
    }
}

/* 0x80A50BB0: dtor (vtable + 0x48) */
static void kh_dtor(GM_CTX) {
    I2_FN(0x80A50BB0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, 0x809A0000u);
        R(5) = 12;
        R(4) = D_809A2EE0;
        R(6) = 16;
        R(3) = R(3) + 3216;
        BL(0x80A50BF0u, __destroy_arr_802DCA98);
        R(3) = R(29) + 3000;
        R(4) = D_809A2EE0;
        R(5) = 12;
        R(6) = 16;
        BL(0x80A50C04u, __destroy_arr_802DCA98);
        R(3) = R(29) + 2656;
        R(4) = -1;
        BL(0x80A50C10u, hle___dt__9dBg_ctr_cFv);
        { uint32_t a_ = R(29); R(3) = a_ + 0xA0Cu; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A50C20u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(4) = 0x80170000u;
        R(3) = R(29) + 1548;
        R(4) = D_80169D20;
        R(5) = 64;
        R(6) = 16;
        BL(0x80A50C38u, __destroy_arr_802DCA98);
        R(3) = R(29) + 1484;
        R(4) = -1;
        BL(0x80A50C44u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1420;
        R(4) = -1;
        BL(0x80A50C50u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1320;
        R(4) = -1;
        BL(0x80A50C5Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x80A50C68u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80A50C78u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80A50CA0: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, kild_static_init_50ca0: static initialiser of daEnKild_c: its state objects Wait 0x80B17DF0, Slide 0x80B17E30, Fall 0x80B17E70, each named (0x80AF70FC..) and registered for destruction) */
static void kh_staticInit(GM_CTX) {
    I2_FN(0x80A50CA0u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80AF0000u);
    NV_R(28, 0x80B10000u);
    NV_R(29, KH_PROFILE);
    R(3) = KH_PTMF;
    NV_R(27, gm_u32(KH_PTMF));
    R(6) = KH_PTMF + 12;
    R(5) = KH_PTMF + 24;
    R(12) = gm_u32(KH_PTMF + 4);
    NV_R(28, KH_BSS_7DE0);
    R(11) = gm_u32(KH_PTMF + 8);
    R(4) = KH_STR_WAIT;
    R(10) = gm_u32(KH_PTMF + 12);
    R(3) = KH_BSS_7DF0;
    R(9) = gm_u32(KH_PTMF + 16);
    R(8) = gm_u32(KH_PTMF + 20);
    R(7) = gm_u32(KH_PTMF + 24);
    R(6) = gm_u32(KH_PTMF + 28);
    R(0) = gm_u32(KH_PTMF + 32);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A50D24u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80AF0000u);
    R(3) = KH_BSS_7DF0;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, KH_DATA_7150);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x80A50000u);
    R(11) = gm_u32(sp + 112);
    R(4) = D_80A50F20;
    R(10) = gm_u32(sp + 92);
    R(5) = KH_BSS_7DE0;
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(KH_BSS_7DF0, R(30));
    gm_set_u32(KH_BSS_7DFC, R(27));
    gm_set_u32(KH_BSS_7E00, R(12));
    gm_set_u32(KH_BSS_7E04, R(11));
    gm_set_u32(KH_BSS_7E08, R(10));
    gm_set_u32(KH_BSS_7E0C, R(9));
    gm_set_u32(KH_BSS_7E10, R(8));
    gm_set_u32(KH_BSS_7E14, R(7));
    gm_set_u32(KH_BSS_7E18, R(6));
    gm_set_u32(KH_BSS_7E1C, R(0));
    BL(0x80A50D8Cu, __register_global_object_809A2E40);
    R(3) = KH_PTMF + 36;
    R(6) = KH_PTMF + 48;
    R(5) = KH_PTMF + 60;
    NV_R(27, gm_u32(KH_PTMF + 36));
    R(12) = gm_u32(KH_PTMF + 40);
    R(4) = KH_STR_SLIDE;
    R(11) = gm_u32(KH_PTMF + 44);
    R(3) = KH_BSS_7E30;
    R(10) = gm_u32(KH_PTMF + 48);
    R(9) = gm_u32(KH_PTMF + 52);
    R(8) = gm_u32(KH_PTMF + 56);
    R(7) = gm_u32(KH_PTMF + 60);
    R(6) = gm_u32(KH_PTMF + 64);
    R(0) = gm_u32(KH_PTMF + 68);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A50DECu, hle___ct__12dStateBase_cFPCc);
    R(3) = KH_BSS_7E30;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80A50F20;
    R(11) = gm_u32(sp + 76);
    R(5) = KH_BSS_7E20;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(KH_BSS_7E30, R(30));
    gm_set_u32(KH_BSS_7E3C, R(27));
    gm_set_u32(KH_BSS_7E40, R(12));
    gm_set_u32(KH_BSS_7E44, R(11));
    gm_set_u32(KH_BSS_7E48, R(10));
    gm_set_u32(KH_BSS_7E4C, R(9));
    gm_set_u32(KH_BSS_7E50, R(8));
    gm_set_u32(KH_BSS_7E54, R(7));
    gm_set_u32(KH_BSS_7E58, R(6));
    gm_set_u32(KH_BSS_7E5C, R(0));
    BL(0x80A50E48u, __register_global_object_809A2E40);
    R(3) = KH_PTMF + 72;
    R(6) = KH_PTMF + 84;
    R(5) = KH_PTMF + 96;
    NV_R(27, gm_u32(KH_PTMF + 72));
    R(12) = gm_u32(KH_PTMF + 76);
    R(4) = KH_STR_FALL;
    R(11) = gm_u32(KH_PTMF + 80);
    R(3) = KH_BSS_7E70;
    R(10) = gm_u32(KH_PTMF + 84);
    R(9) = gm_u32(KH_PTMF + 88);
    R(8) = gm_u32(KH_PTMF + 92);
    R(7) = gm_u32(KH_PTMF + 96);
    R(6) = gm_u32(KH_PTMF + 100);
    R(0) = gm_u32(KH_PTMF + 104);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A50EA8u, hle___ct__12dStateBase_cFPCc);
    R(3) = KH_BSS_7E70;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = D_80A50F20;
    R(10) = gm_u32(sp + 20);
    R(5) = KH_BSS_7E60;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(KH_BSS_7E70, R(30));
    gm_set_u32(KH_BSS_7E7C, R(29));
    gm_set_u32(KH_BSS_7E80, R(12));
    gm_set_u32(KH_BSS_7E84, R(11));
    gm_set_u32(KH_BSS_7E88, R(10));
    gm_set_u32(KH_BSS_7E8C, R(9));
    gm_set_u32(KH_BSS_7E90, R(8));
    gm_set_u32(KH_BSS_7E94, R(7));
    gm_set_u32(KH_BSS_7E98, R(6));
    gm_set_u32(KH_BSS_7E9C, R(0));
    BL(0x80A50F04u, __register_global_object_809A2E40);
    R(11) = sp + 144;
}

/* ================================================================== daEnKingKiller_c (kk, linked 0x80A510A0-0x80A529EF) */

/* 0x80A510A0: the profile's build (EN_KING_KILLER): new daEnKingKiller_c, its constructor inlined */
static void kk_build(GM_CTX) {
    I2_FN(0x80A510A0u);
    R(3) = 6168;
    BL(0x80A510C0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A510D0u, hle___ct__5dEn_cFv);
        R(3) = 0x80AF0000u;
        R(4) = 0x80AF0000u;
        R(3) = KK_VTABLE;
        gm_set_u32(R(30) + FB_VTABLE, R(3));
        R(4) = KK_DATA_7478;
        gm_set_u32(R(30) + 1316, R(4));
        R(3) = R(30) + 1324;
        gm_set_u32(R(30) + 1320, R(30));
        BL(0x80A510F4u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1352, R(31));
        R(3) = R(30) + 1356;
        BL(0x80A51104u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 1420, R(3));
        R(3) = R(30) + 1432;
        gm_set_u32(R(30) + 1424, R(31));
        gm_set_u32(R(30) + 1428, R(31));
        BL(0x80A51120u, hle___ct__12mAllocator_cFv);
        R(3) = 0x80330000u;
        NV_R(29, R(30) + 1464);
        R(3) = D_80329518;
        gm_set_u32(R(30) + 1420, R(3));
        R(3) = R(29);
        gm_set_u32(R(30) + 1460, R(31));
        BL(0x80A5113Cu, hle___ct__Q23EGG6EffectFv);
        R(3) = D_80329958;
        gm_set_u32(R(29) + 0, R(3));
        R(3) = R(30) + 1760;
        gm_set_u32(R(29) + 276, R(31));
        gm_set_u32(R(29) + 280, R(31));
        gm_set_u8(R(29) + 284, R(31));
        gm_set_u8(R(29) + 285, R(31));
        gm_set_u32(R(29) + 288, R(31));
        gm_set_u32(R(29) + 292, R(31));
        BL(0x80A51168u, hle___ct__13ActivePhysicsFv);
        R(3) = R(30) + 1924;
        BL(0x80A51170u, hle___ct__13ActivePhysicsFv);
        R(3) = R(30) + 2088;
        BL(0x80A51178u, hle___ct__13ActivePhysicsFv);
        R(4) = 0x80070000u;
        R(5) = 0x80070000u;
        R(3) = R(30) + 2316;
        R(6) = 240;
        R(4) = D_8006CF40;
        R(5) = D_8006CFA0;
        R(7) = 15;
        BL(0x80A51198u, __construct_array_802DC9A0);
    }
    R(3) = R(30);
}

/* 0x80A511C0: (by use) calls __dl */
static void kk_f11C0(GM_CTX) {
    I2_FN(0x80A511C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 1)) {
            BL(0x80A511E8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80A51200: create (vtable + 0x8) */
static void kk_create(GM_CTX) {
    I2_FN(0x80A51200u);
    gptr sp = gm_frame_sp;
    int skip_80A5140C = 0;
    int skip_80A51518 = 0;
    int skip_80A51628 = 0;
    R(5) = gm_u32(R(3) + 4);
    NV_R(31, KK_RO_2638);
    R(0) = 0x43300000u;
    R(4) = rotl32(R(5), 24) & 0xFu;
    gm_set_u32(sp + 8, R(0));
    R(0) = R(4) + 1;
    { uint32_t ea_ = KK_RO_2690; FU(2) = ld64(base, ea_); }
    gm_set_u32(sp + 12, R(0));
    R(0) = R(5) & 0x3u;
    R(4) = KK_RO_2668;
    LFS(0, KK_RO_266C);
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    NV_R(30, R(3));
    R(0) = gm_u8(R(4) + R(0));
    FS(1, F(1) - F(2));
    gm_set_u8(R(3) + 840, R(0));
    FS(0, F(0) * F(1));
    STFS(R(3) + 6152, 0);
    BL(0x80A5127Cu, hle_fn_3_AEF60);
    LFS(0, KK_RO_2670);
    R(0) = 0;
    STFS(R(30) + AC_SCALE_X, 0);
    R(4) = R(30);
    R(3) = R(30) + 328;
    R(5) = KK_RO_2644;
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    gm_set_u8(R(30) + 877, R(0));
    BL(0x80A512A4u, hle_ActivePhysics_InitWithStruct);
    LFS(1, KK_RO_2674);
    R(0) = 1;
    LFS(0, KK_RO_2678);
    R(4) = R(30);
    gm_set_u8(R(30) + 486, R(0));
    R(3) = R(30) + 1760;
    R(5) = KK_RO_2644;
    STFS(R(30) + 2252, 1);
    STFS(R(30) + 2256, 1);
    STFS(R(30) + 2260, 0);
    STFS(R(30) + 2264, 0);
    STFS(R(30) + 356, 1);
    STFS(R(30) + 360, 1);
    STFS(R(30) + 364, 0);
    STFS(R(30) + 368, 0);
    BL(0x80A512E4u, hle_ActivePhysics_InitWithStruct);
    R(0) = gm_u8(R(30) + 840);
    LFS(0, KK_RO_2674);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    STFS(R(30) + 2268, 0);
    STFS(R(30) + 2272, 0);
    if (!CR_BIT(ctx, 1)) {
        LFS(1, KK_RO_267C);
        LFS(0, KK_RO_2678);
        STFS(R(30) + 2276, 1);
        STFS(R(30) + 2280, 0);
    } else {
        LFS(1, KK_RO_2678);
        LFS(0, KK_RO_267C);
        STFS(R(30) + 2276, 1);
        STFS(R(30) + 2280, 0);
    }
    LFS(3, R(30) + 2268);
    R(3) = R(30);
    LFS(2, R(30) + 2272);
    LFS(1, R(30) + 2276);
    LFS(0, R(30) + 2280);
    STFS(R(30) + 1788, 3);
    STFS(R(30) + 1792, 2);
    STFS(R(30) + 1796, 1);
    STFS(R(30) + 1800, 0);
    BL(0x80A51348u, hle_fn_3_AEA40);
    R(0) = gm_u8(R(30) + 840);
    LFS(31, KK_RO_2678);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 1)) {
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (CR_BIT(ctx, 2)) skip_80A5140C = 1;
        if (!skip_80A5140C) {
            cr_cmp_u(ctx, 0, R(0), 0x3u);
            if (CR_BIT(ctx, 2)) skip_80A51518 = 1;
            if (!skip_80A51518) {
                skip_80A51628 = 1;
            }
        }
    }
    if (!skip_80A5140C && !skip_80A51518 && !skip_80A51628) {
        R(3) = 0x91800000u;
        LFS(29, KK_RO_2680);
        NV_R(26, R(30));
        NV_R(27, R(30) + 5916);
        NV_R(28, R(30) + 2316);
        NV_R(29, R(3) + 16640);
        NV_R(25, 0);
        for (;;) {
            FU(2) = FU(31);
            LFS(1, KK_RO_2678);
            R(3) = R(30);
            BL(0x80A51398u, hle_fn_3_AF1C0);
            LFS(0, R(30) + 2252);
            R(3) = R(28);
            R(4) = R(30);
            R(7) = R(27);
            FS(0, F(0) + F(1));
            R(5) = 0;
            R(6) = 0;
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
            R(0) = gm_u32(sp + 12);
            R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
            gm_set_u32(R(26) + 5920, R(0));
            LFS(0, R(30) + 2256);
            FS(0, F(0) + F(31));
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
            R(0) = gm_u32(sp + 20);
            R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
            gm_set_u32(R(26) + 5924, R(0));
            gm_set_u32(R(26) + 5916, R(29));
            BL(0x80A513ECu, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
            NV_R(25, R(25) + 1);
            FS(31, F(31) - F(29));
            cr_cmp_s(ctx, 0, (int32_t)R(25), 15);
            NV_R(26, R(26) + 12);
            NV_R(27, R(27) + 12);
            NV_R(28, R(28) + AC_SPEED_Z);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        skip_80A51628 = 1;
    }
    if (!skip_80A51518 && !skip_80A51628) {
        R(3) = 0x91800000u;
        LFS(30, KK_RO_2684);
        LFS(29, KK_RO_2680);
        NV_R(26, R(30));
        NV_R(27, R(30) + 5916);
        NV_R(28, R(30) + 2316);
        NV_R(29, R(3) + 16640);
        NV_R(25, 0);
        for (;;) {
            FU(2) = FU(31);
            LFS(1, KK_RO_2678);
            R(3) = R(30);
            BL(0x80A5143Cu, hle_fn_3_AF1C0);
            LFS(0, R(30) + 2252);
            R(3) = R(28);
            R(4) = R(30);
            R(5) = R(27);
            FS(0, F(0) + F(31));
            R(6) = 0;
            R(7) = 0;
            FS(0, F(0) - F(30));
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
            R(0) = gm_u32(sp + 20);
            R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
            gm_set_u32(R(26) + 5920, R(0));
            LFS(0, R(30) + 2256);
            FS(0, F(0) - F(1));
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
            R(0) = gm_u32(sp + 12);
            R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
            gm_set_u32(R(26) + 5924, R(0));
            gm_set_u32(R(26) + 5916, R(29));
            BL(0x80A51494u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
            NV_R(25, R(25) + 1);
            FS(31, F(31) - F(29));
            cr_cmp_s(ctx, 0, (int32_t)R(25), 15);
            NV_R(26, R(26) + 12);
            NV_R(27, R(27) + 12);
            NV_R(28, R(28) + AC_SPEED_Z);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        LFS(2, KK_RO_2678);
        R(3) = 0x91800000u;
        LFS(1, R(30) + 2252);
        R(0) = R(3) + 16640;
        LFS(0, R(30) + 2256);
        R(4) = R(30);
        FS(2, F(2) + F(1));
        LFS(1, KK_RO_2688);
        FU(0) = fctiw_bits(F(0), 1);
        gm_set_u32(R(30) + 6096, R(0));
        R(3) = R(30) + 492;
        R(5) = R(30) + 6096;
        FS(1, F(2) - F(1));
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
        R(6) = 0;
        R(7) = 0;
        R(0) = gm_u32(sp + 12);
        FU(0) = fctiw_bits(F(1), 1);
        R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
        gm_set_u32(R(30) + 6104, R(0));
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 20);
        R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
        gm_set_u32(R(30) + 6100, R(0));
        BL(0x80A51514u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
        skip_80A51628 = 1;
    }
    if (!skip_80A51628) {
        R(3) = 0x91800000u;
        LFS(29, KK_RO_2688);
        LFS(30, KK_RO_2680);
        NV_R(28, R(30));
        NV_R(27, R(30) + 5916);
        NV_R(26, R(30) + 2316);
        NV_R(29, R(3) + 16640);
        NV_R(25, 0);
        for (;;) {
            FU(2) = FU(31);
            LFS(1, KK_RO_2678);
            R(3) = R(30);
            BL(0x80A51548u, hle_fn_3_AF1C0);
            LFS(0, R(30) + 2252);
            R(3) = R(26);
            R(4) = R(30);
            R(6) = R(27);
            FS(0, F(0) + F(31));
            R(5) = 0;
            R(7) = 0;
            FS(0, F(29) + F(0));
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
            R(0) = gm_u32(sp + 20);
            R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
            gm_set_u32(R(28) + 5920, R(0));
            LFS(0, R(30) + 2256);
            FS(0, F(0) + F(1));
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
            R(0) = gm_u32(sp + 12);
            R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
            gm_set_u32(R(28) + 5924, R(0));
            gm_set_u32(R(28) + 5916, R(29));
            BL(0x80A515A0u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
            NV_R(25, R(25) + 1);
            FS(31, F(31) - F(30));
            cr_cmp_s(ctx, 0, (int32_t)R(25), 15);
            NV_R(28, R(28) + 12);
            NV_R(27, R(27) + 12);
            NV_R(26, R(26) + AC_SPEED_Z);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        LFS(2, KK_RO_2678);
        R(3) = 0x91800000u;
        LFS(1, R(30) + 2252);
        R(0) = R(3) + 16640;
        LFS(0, R(30) + 2256);
        R(4) = R(30);
        FS(3, F(2) + F(1));
        LFS(2, KK_RO_2680);
        FU(0) = fctiw_bits(F(0), 1);
        LFS(1, KK_RO_2688);
        gm_set_u32(R(30) + 6096, R(0));
        R(3) = R(30) + 492;
        FS(2, F(2) + F(3));
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
        R(6) = R(30) + 6096;
        R(5) = 0;
        R(0) = gm_u32(sp + 12);
        R(7) = 0;
        FS(0, F(1) + F(2));
        R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
        gm_set_u32(R(30) + 6104, R(0));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 20);
        R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
        gm_set_u32(R(30) + 6100, R(0));
        BL(0x80A51628u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    }
    LFS(0, KK_RO_268C);
    R(4) = 0x80B10000u;
    STFS(R(30) + 792, 0);
    R(3) = R(30);
    R(4) = KK_BSS_7EB0;
    STFS(R(30) + 796, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A51650u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
    R(11) = sp + 64;
}

/* 0x80A51690: execute (vtable + 0x20) */
static void kk_execute(GM_CTX) {
    I2_FN(0x80A51690u);
    NV_R(31, R(3));
    BL(0x80A516A8u, hle_fn_3_AF230);
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A516BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A516C4u, hle_fn_3_AEA40);
    R(3) = R(31);
    BL(0x80A516CCu, hle_fn_3_AF0D0);
    LFS(7, R(31) + 2252);
    R(3) = R(31);
    LFS(6, R(31) + 2256);
    R(4) = 0;
    LFS(5, R(31) + 2260);
    LFS(4, R(31) + 2264);
    LFS(3, R(31) + 2268);
    LFS(2, R(31) + 2272);
    LFS(1, R(31) + 2276);
    LFS(0, R(31) + 2280);
    STFS(R(31) + 356, 7);
    STFS(R(31) + 360, 6);
    STFS(R(31) + 364, 5);
    STFS(R(31) + 368, 4);
    STFS(R(31) + 1788, 3);
    STFS(R(31) + 1792, 2);
    STFS(R(31) + 1796, 1);
    STFS(R(31) + 1800, 0);
    BL(0x80A51718u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
}

/* 0x80A51730: draw (vtable + 0x2C) */
static void kk_draw(GM_CTX) {
    I2_FN(0x80A51730u);
    R(0) = gm_u8(R(3) + 6165);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        { uint32_t ea_ = R(3) + 1356; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A51758u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80A51770: doDelete (vtable + 0x14) */
static void kk_doDelete(GM_CTX) {
    I2_FN(0x80A51770u);
    R(3) = R(3) + 1760;
    BL(0x80A51784u, hle_removeFromList__13ActivePhysicsFv);
    R(3) = 1;
}

/* 0x80A517A0: Normal_VsPlHitCheck (vtable + 0xF8) */
static void kk_Normal_VsPlHitCheck(GM_CTX) {
    I2_FN(0x80A517A0u);
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1008);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A517D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = R(30);
        R(5) = 0;
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A517F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A51810: (by use) calls fn_80064AF0, PSMTXTrans, applyRotationY, PSMTXConcat, applyRotationX, applyRotationZ .. */
static void kk_f1810(GM_CTX) {
    I2_FN(0x80A51810u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, KK_RO_2638);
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
    BL(0x80A51878u, hle_fn_80064AF0);
    LFS(3, sp + 48);
    R(3) = R(30) + 124;
    LFS(2, sp + 44);
    LFS(1, sp + 40);
    BL(0x80A5188Cu, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 22);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A518A0u, hle_applyRotationY__4mMtxFPs);
    LFS(1, KK_RO_2674);
    R(3) = sp + 248;
    LFS(3, KK_RO_2698);
    FU(2) = FU(1);
    BL(0x80A518B4u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 248;
    R(5) = R(3);
    BL(0x80A518C4u, PSMTXConcat_801C0540);
    R(0) = gm_u16(sp + 20);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A518D8u, hle_applyRotationX__4mMtxFPs);
    LFS(1, KK_RO_2674);
    R(3) = sp + 200;
    LFS(3, KK_RO_269C);
    FU(2) = FU(1);
    BL(0x80A518ECu, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 200;
    R(5) = R(3);
    BL(0x80A518FCu, PSMTXConcat_801C0540);
    R(0) = gm_u16(sp + 24);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A51910u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1356;
    R(4) = R(30) + 124;
    BL(0x80A5191Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1356;
    R(4) = R(30) + 220;
    BL(0x80A51928u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1356;
    R(4) = 0;
    BL(0x80A51934u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(30) + 1356;
    R(5) = sp + 344;
    R(4) = 0;
    BL(0x80A51944u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(1, KK_RO_2674);
    R(3) = sp + 152;
    NV_R(28, gm_u32(sp + 344));
    NV_R(29, gm_u32(sp + 348));
    FU(2) = FU(1);
    R(12) = gm_u32(sp + 352);
    R(11) = gm_u32(sp + 356);
    R(10) = gm_u32(sp + 360);
    R(9) = gm_u32(sp + 364);
    R(8) = gm_u32(sp + 368);
    R(7) = gm_u32(sp + 372);
    R(6) = gm_u32(sp + 376);
    R(5) = gm_u32(sp + 380);
    R(4) = gm_u32(sp + 384);
    R(0) = gm_u32(sp + 388);
    gm_set_u32(sp + 296, R(28));
    LFS(3, KK_RO_26A0);
    gm_set_u32(sp + 300, R(29));
    gm_set_u32(sp + 304, R(12));
    gm_set_u32(sp + 308, R(11));
    gm_set_u32(sp + 312, R(10));
    gm_set_u32(sp + 316, R(9));
    gm_set_u32(sp + 320, R(8));
    gm_set_u32(sp + 324, R(7));
    gm_set_u32(sp + 328, R(6));
    gm_set_u32(sp + 332, R(5));
    gm_set_u32(sp + 336, R(4));
    gm_set_u32(sp + 340, R(0));
    BL(0x80A519B8u, PSMTXTrans_801C0BD0);
    R(3) = sp + 344;
    R(4) = sp + 152;
    R(5) = R(3);
    BL(0x80A519C8u, PSMTXConcat_801C0540);
    LFS(5, sp + 372);
    R(3) = sp + 104;
    LFS(4, sp + 356);
    LFS(1, R(30) + AC_POS_X);
    LFS(0, R(30) + AC_POS_Y);
    LFS(6, sp + 388);
    FS(2, F(4) - F(1));
    FS(0, F(5) - F(0));
    LFS(1, KK_RO_2674);
    STFS(R(30) + 2252, 2);
    FU(2) = FU(1);
    LFS(3, KK_RO_26A4);
    STFS(R(30) + 2256, 0);
    LFS(0, sp + 296);
    LFS(11, sp + 300);
    LFS(10, sp + 304);
    LFS(9, sp + 308);
    LFS(8, sp + 312);
    LFS(7, sp + 316);
    STFS(sp + 344, 0);
    LFS(0, sp + 320);
    STFS(sp + 348, 11);
    LFS(11, sp + 324);
    STFS(sp + 352, 10);
    LFS(10, sp + 328);
    STFS(sp + 356, 9);
    LFS(9, sp + 332);
    STFS(sp + 360, 8);
    LFS(8, sp + 336);
    STFS(sp + 364, 7);
    LFS(7, sp + 340);
    STFS(sp + 28, 4);
    STFS(sp + 32, 5);
    STFS(sp + 36, 6);
    STFS(sp + 368, 0);
    STFS(sp + 372, 11);
    STFS(sp + 376, 10);
    STFS(sp + 380, 9);
    STFS(sp + 384, 8);
    STFS(sp + 388, 7);
    BL(0x80A51A6Cu, PSMTXTrans_801C0BD0);
    R(3) = sp + 344;
    R(4) = sp + 104;
    R(5) = R(3);
    BL(0x80A51A7Cu, PSMTXConcat_801C0540);
    LFS(3, sp + 372);
    R(3) = R(30) + 1356;
    LFS(2, sp + 356);
    R(5) = sp + 344;
    LFS(1, R(30) + AC_POS_X);
    R(4) = 1;
    LFS(0, R(30) + AC_POS_Y);
    LFS(4, sp + 388);
    FS(1, F(2) - F(1));
    FS(0, F(3) - F(0));
    STFS(sp + 28, 2);
    STFS(sp + 32, 3);
    STFS(sp + 36, 4);
    STFS(R(30) + 2268, 1);
    STFS(R(30) + 2272, 0);
    BL(0x80A51ABCu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(2, sp + 388);
    R(3) = R(30) + 1356;
    LFS(1, sp + 372);
    R(5) = sp + 344;
    LFS(0, sp + 356);
    R(4) = 2;
    STFS(R(30) + 6108, 0);
    STFS(R(30) + 6112, 1);
    STFS(R(30) + 6116, 2);
    BL(0x80A51AE4u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(5, sp + 388);
    R(3) = sp + 56;
    LFS(4, sp + 372);
    LFS(0, sp + 356);
    LFS(1, KK_RO_2674);
    STFS(R(30) + 6120, 0);
    FU(2) = FU(1);
    LFS(3, KK_RO_26A8);
    STFS(R(30) + 6124, 4);
    STFS(R(30) + 6128, 5);
    LFS(0, sp + 296);
    LFS(8, sp + 300);
    LFS(7, sp + 304);
    LFS(6, sp + 308);
    LFS(5, sp + 312);
    LFS(4, sp + 316);
    STFS(sp + 344, 0);
    LFS(0, sp + 320);
    STFS(sp + 348, 8);
    LFS(8, sp + 324);
    STFS(sp + 352, 7);
    LFS(7, sp + 328);
    STFS(sp + 356, 6);
    LFS(6, sp + 332);
    STFS(sp + 360, 5);
    LFS(5, sp + 336);
    STFS(sp + 364, 4);
    LFS(4, sp + 340);
    STFS(sp + 368, 0);
    STFS(sp + 372, 8);
    STFS(sp + 376, 7);
    STFS(sp + 380, 6);
    STFS(sp + 384, 5);
    STFS(sp + 388, 4);
    BL(0x80A51B70u, PSMTXTrans_801C0BD0);
    R(3) = sp + 344;
    R(4) = sp + 56;
    R(5) = R(3);
    BL(0x80A51B80u, PSMTXConcat_801C0540);
    LFS(2, sp + 388);
    LFS(1, sp + 372);
    LFS(0, sp + 356);
    STFS(R(30) + 6132, 0);
    STFS(R(30) + 6136, 1);
    STFS(R(30) + 6140, 2);
}

/* 0x80A51BC0: (by use) calls GetResNode__Q34nw4r3g3d6ResMdlCFUl, strcmp, fn_80241710, fn_80241AA0 */
static void kk_f1BC0(GM_CTX) {
    I2_FN(0x80A51BC0u);
    gptr sp = gm_frame_sp;
    int skip_80A51C90 = 0;
    int skip_80A51C94 = 0;
    NV_R(31, R(5));
    NV_R(28, R(3));
    R(3) = R(6);
    BL(0x80A51BF4u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    NV_R(29, gm_u32(R(3) + 8));
    NV_R(30, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + R(29);
    } else {
        R(3) = 0;
    }
    R(4) = KK_DATA_7194;
    BL(0x80A51C1Cu, hle_strcmp);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        if (CR_BIT(ctx, 2)) skip_80A51C90 = 1;
        if (!skip_80A51C90) {
            R(3) = R(30) + R(29);
            skip_80A51C94 = 1;
        }
    }
    if (!skip_80A51C90 && !skip_80A51C94) {
        R(3) = gm_u32(R(28) + 4);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 24, R(0));
        R(4) = 0x80AD0000u;
        R(0) = (uint32_t)gm_s16(R(3) + 6156);
        R(3) = R(31);
        { uint32_t ea_ = KK_RO_26B0; FU(1) = ld64(base, ea_); }
        R(4) = sp + 8;
        R(0) = (uint32_t)-(int32_t)R(0);
        R(0) = (uint32_t)((int32_t)R(0) * 90);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3FFFu) != 0; R(0) = (uint32_t)(v_ >> 14); }
        { uint64_t t_ = (uint64_t)(uint32_t)(R(0)) + (uint32_t)(0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        FS(31, F(0) - F(1));
        BL(0x80A51C68u, hle_fn_80241710);
        FU(0) = FU(31) ^ 0x8000000000000000ull;
        R(3) = R(31);
        R(4) = sp + 8;
        STFS(sp + 16, 0);
        BL(0x80A51C7Cu, hle_fn_80241AA0);
        return;
    }
    if (!skip_80A51C94) {
        R(3) = 0;
    }
    R(4) = KK_DATA_71A0;
    BL(0x80A51CA0u, hle_strcmp);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(28) + 4);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 24, R(0));
        R(4) = 0x80AD0000u;
        R(0) = (uint32_t)gm_s16(R(3) + 6158);
        R(3) = R(31);
        { uint32_t ea_ = KK_RO_26B0; FU(1) = ld64(base, ea_); }
        R(4) = sp + 8;
        R(0) = (uint32_t)-(int32_t)R(0);
        R(0) = (uint32_t)((int32_t)R(0) * 90);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3FFFu) != 0; R(0) = (uint32_t)(v_ >> 14); }
        { uint64_t t_ = (uint64_t)(uint32_t)(R(0)) + (uint32_t)(0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        FS(31, F(0) - F(1));
        BL(0x80A51CECu, hle_fn_80241710);
        FU(0) = FU(31) ^ 0x8000000000000000ull;
        R(3) = R(31);
        R(4) = sp + 8;
        STFS(sp + 16, 0);
        BL(0x80A51D00u, hle_fn_80241AA0);
    }
}

/* 0x80A51D30: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, fn_8016A000 ..; 1 virtual / pointer call */
static void kk_f1D30(GM_CTX) {
    I2_FN(0x80A51D30u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, R(3));
    R(3) = R(3) + 1324;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80A51D68u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = 0x80AF0000u;
    R(3) = gm_u32(D_8042A038);
    NV_R(30, 0x80AF0000u);
    R(5) = KK_DATA_71AC;
    R(4) = KK_DATA_71C4;
    R(3) = R(3) + 4;
    BL(0x80A51D88u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1352, R(3));
    R(3) = R(29) + 1352;
    R(4) = KK_DATA_71C4;
    BL(0x80A51D98u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1356;
    R(4) = sp + 16;
    R(5) = R(29) + 1324;
    R(6) = 296;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A51DBCu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1356;
    BL(0x80A51DC4u, hle_sub_80064BD0);
    R(3) = R(29) + 1356;
    R(4) = R(29) + 1316;
    BL(0x80A51DD0u, hle_fn_8016A000);
    R(3) = R(29) + 1352;
    R(4) = KK_DATA_71C4;
    BL(0x80A51DDCu, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1420;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 1324;
    R(7) = 0;
    R(8) = 1;
    BL(0x80A51E00u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    R(12) = gm_u32(R(29) + 1356);
    R(3) = R(29) + 1356;
    R(4) = R(29) + 1420;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A51E18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 1420;
    R(4) = 0;
    R(5) = 0;
    BL(0x80A51E28u, hle_setEntryByte34__Q23m3d8anmClrFUci);
    R(3) = R(29) + 1324;
    BL(0x80A51E30u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A51E50: killedByLevelClear (vtable + 0xB0) (dEn_c's slot: killedByLevelClear) */
static void kk_killedByLevelClear(GM_CTX) {
    I2_FN(0x80A51E50u);
    gptr sp = gm_frame_sp;
    R(4) = R(3);
    R(3) = sp + 8;
    BL(0x80A51E68u, hle_Actor_GetVec3WithValuesAdded);
    R(3) = 0x80AF0000u;
    R(5) = sp + 8;
    R(3) = KK_DATA_71D0;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x80A51E84u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x80A51EA0: (by use) calls CalculateDistanceFromActorsNextPosToFurthestPlayer, fn_801611C0, SmoothRotation */
static void kk_f1EA0(GM_CTX) {
    I2_FN(0x80A51EA0u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 16;
    NV_R(30, R(3));
    BL(0x80A51EC0u, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u8(R(30) + 840);
        R(0) = R(3) + 254;
        R(0) = R(0) & 0xFFu;
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (!CR_BIT(ctx, 1)) {
            LFS(0, sp + 16);
            LFS(1, sp + 20);
            FU(2) = FU(0) ^ 0x8000000000000000ull;
            BL(0x80A51EECu, hle_fn_801611C0);
        } else {
            LFS(0, sp + 16);
            LFS(2, sp + 20);
            FU(1) = FU(0) ^ 0x8000000000000000ull;
            BL(0x80A51F00u, hle_fn_801611C0);
        }
        R(3) = (uint32_t)(int16_t)R(3);
        R(0) = R(3) - 16384;
        NV_R(31, (uint32_t)(int16_t)R(0));
        cr_cmp_s(ctx, 0, (int32_t)R(31), -3641);
        if (!CR_BIT(ctx, 1)) {
            NV_R(31, -3641);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 3641);
        if (!CR_BIT(ctx, 0)) {
            NV_R(31, 3641);
        }
        R(3) = (uint32_t)gm_s16(R(30) + 6158);
        R(0) = R(31) + 27306;
        gm_set_u16(sp + 8, R(3));
        R(3) = sp + 8;
        R(4) = (uint32_t)(int16_t)R(0);
        R(5) = 512;
        BL(0x80A51F40u, hle_SmoothRotation__FPsss);
        R(3) = (uint32_t)(int16_t)gm_u16(sp + 8);
        R(0) = (uint32_t)-(int32_t)R(31);
        gm_set_u16(R(30) + 6158, R(3));
        R(4) = (uint32_t)(int16_t)R(0);
        R(3) = (uint32_t)gm_s16(R(30) + 6156);
        R(0) = R(4) + 5461;
        gm_set_u16(sp + 8, R(3));
        R(3) = sp + 8;
        R(4) = (uint32_t)(int16_t)R(0);
        R(5) = 512;
        BL(0x80A51F6Cu, hle_SmoothRotation__FPsss);
        R(0) = (uint32_t)(int16_t)gm_u16(sp + 8);
        gm_set_u16(R(30) + 6156, R(0));
    }
}

/* 0x80A51F90: (by use) calls FrSqrt__Q24nw4r4mathFf */
static void kk_f1F90(GM_CTX) {
    I2_FN(0x80A51F90u);
    int skip_80A51FD4 = 0;
    int skip_80A51FE0 = 0;
    R(3) = 0x80AD0000u;
    LFS(3, KK_RO_2674);
    cr_fcmp(ctx, 0, F(3), F(2));
    if (!CR_BIT(ctx, 2)) {
        FS(1, F(1) * F(1));
        FS(0, F(2) * F(2));
        FS(31, F(1) - F(0));
        cr_fcmp(ctx, 0, F(31), F(3));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) skip_80A51FD4 = 1;
        if (!skip_80A51FD4) {
            skip_80A51FE0 = 1;
        }
    }
    if (!skip_80A51FD4 && !skip_80A51FE0) {
        return;
    }
    if (!skip_80A51FE0) {
        FU(1) = FU(31);
        BL(0x80A51FDCu, hle_FrSqrt__Q24nw4r4mathFf);
        FS(3, F(31) * F(1));
    }
    FU(1) = FU(3);
}

/* 0x80A52000: (by use) no calls */
static void kk_f2000(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 2452, R(0));
    gm_set_u32(R(3) + 2692, R(0));
    gm_set_u32(R(3) + 2932, R(0));
    gm_set_u32(R(3) + 3172, R(0));
    gm_set_u32(R(3) + 3412, R(0));
    gm_set_u32(R(3) + 3652, R(0));
    gm_set_u32(R(3) + 3892, R(0));
    gm_set_u32(R(3) + 4132, R(0));
    gm_set_u32(R(3) + 4372, R(0));
    gm_set_u32(R(3) + 4612, R(0));
    gm_set_u32(R(3) + 4852, R(0));
    gm_set_u32(R(3) + 5092, R(0));
    gm_set_u32(R(3) + 5332, R(0));
    gm_set_u32(R(3) + 5572, R(0));
    gm_set_u32(R(3) + 5812, R(0));
}

/* 0x80A52050: (by use) no calls */
static void kk_f2050(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(4) = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 4096);
        if (!CR_BIT(ctx, 0)) {
            R(4) = 1;
        }
    } else {
        R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
        cr_cmp_s(ctx, 0, (int32_t)R(0), -4096);
        if (!CR_BIT(ctx, 1)) {
            R(4) = 1;
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = (uint32_t)gm_s16(R(3) + 6162);
        R(0) = R(4) - 8;
        gm_set_u16(R(3) + 6162, R(0));
        R(0) = (uint32_t)(int16_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 1)) return;
        R(0) = 0;
        gm_set_u16(R(3) + 6162, R(0));
        return;
    }
    R(4) = (uint32_t)gm_s16(R(3) + 6162);
    R(0) = R(4) + 8;
    gm_set_u16(R(3) + 6162, R(0));
    R(0) = (uint32_t)(int16_t)R(0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 128);
    if (CR_BIT(ctx, 0)) return;
    R(0) = 128;
    gm_set_u16(R(3) + 6162, R(0));
}

/* 0x80A520D0: (by use) 1 call to the row's own */
static void kk_f20D0(GM_CTX) {
    I2_FN(0x80A520D0u);
    NV_R(31, R(3));
    R(4) = gm_u8(R(3) + 6164);
    BL(0x80A520ECu, hle_fn_3_AF280);
    R(0) = gm_u8(R(31) + 6164);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = (uint32_t)gm_s16(R(31) + 6162);
        R(3) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Z);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        R(0) = R(3) + R(0);
        gm_set_u16(R(31) + AC_ANGLE_Z, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = 1;
            gm_set_u8(R(31) + 6164, R(0));
        }
    } else {
        R(3) = (uint32_t)gm_s16(R(31) + 6162);
        R(0) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Z);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(0) = R(0) - R(3);
        gm_set_u16(R(31) + AC_ANGLE_Z, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u8(R(31) + 6164, R(0));
        }
    }
}

/* 0x80A52150: (by use) no calls */
static void kk_f2150(GM_CTX) {
    int skip_80A521A8 = 0;
    R(4) = 0x80430000u;
    R(0) = gm_u8(R(3) + 840);
    R(4) = gm_u32(D_80429E00);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(1, R(4) + 56);
    LFS(0, R(4) + 64);
    FS(2, F(1) + F(0));
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(3) + AC_POS_X);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 0)) skip_80A521A8 = 1;
        if (!skip_80A521A8) {
            R(3) = 1;
            return;
        }
    }
    if (!skip_80A521A8) {
        LFS(0, R(3) + AC_POS_X);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            cr_fcmp(ctx, 0, F(2), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(3) = 1;
                return;
            }
        }
    }
    R(3) = 0;
}

/* 0x80A521B0: initializeState_Wait (daEnKingKiller_c::StateID_Wait) */
static void kk_initializeState_Wait(GM_CTX) {
    R(0) = gm_u32(R(3) + 4);
    R(4) = 1;
    gm_set_u8(R(3) + 6165, R(4));
    R(0) = rotl32(R(0), 28) & 0xFu;
    R(0) = (uint32_t)((int32_t)R(0) * 60);
    gm_set_u16(R(3) + 1280, R(0));
}

/* 0x80A521D0: finalizeState_Wait (daEnKingKiller_c::StateID_Wait) */
static void kk_finalizeState_Wait(GM_CTX) {
}

/* 0x80A521E0: executeState_Wait (daEnKingKiller_c::StateID_Wait) */
static void kk_executeState_Wait(GM_CTX) {
    I2_FN(0x80A521E0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(0) = gm_u16(R(3) + 1280);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        BL(0x80A52208u, hle_fn_3_AF380);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80430000u;
            R(3) = sp + 8;
            NV_R(31, gm_u32(D_80429D60));
            R(4) = R(30) + 172;
            BL(0x80A52224u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(31);
            R(5) = sp + 8;
            R(4) = 450;
            R(6) = 0;
            BL(0x80A52238u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(4) = 0x80B10000u;
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = KK_BSS_7EF0;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A52254u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(12) = gm_u32(R(30) + 1420);
    R(3) = R(30) + 1420;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A52268u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A52280: initializeState_Move (daEnKingKiller_c::StateID_Move) */
static void kk_initializeState_Move(GM_CTX) {
    I2_FN(0x80A52280u);
    int skip_80A52374 = 0;
    int skip_80A5239C = 0;
    R(9) = 0x80AD0000u;
    R(8) = 0;
    R(9) = KK_RO_2638;
    R(5) = KK_RO_26E0;
    LFS(0, KK_RO_2674);
    R(4) = KK_RO_26D0;
    R(6) = KK_RO_26B8;
    NV_R(31, R(3));
    R(7) = gm_u8(R(3) + 840);
    LFS(3, R(3) + 6152);
    R(10) = rotl32(R(7), 2) & 0xFFFFFFFCu;
    R(0) = rotl32(R(7), 1) & 0xFFFFFFFEu;
    LFS(2, R(5) + R(10));
    R(5) = KK_RO_26C0;
    LFS(1, R(4) + R(10));
    R(4) = KK_RO_26C8;
    FS(2, F(3) * F(2));
    R(6) = (uint32_t)gm_s16(R(6) + R(0));
    R(5) = (uint32_t)gm_s16(R(5) + R(0));
    FS(1, F(3) * F(1));
    R(0) = (uint32_t)gm_s16(R(4) + R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
    gm_set_u8(R(3) + 6165, R(8));
    gm_set_u16(R(3) + AC_ANGLE_X, R(6));
    gm_set_u16(R(3) + AC_ANGLE_Y, R(5));
    gm_set_u16(R(3) + 6148, R(0));
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + AC_SPEED_Y, 2);
    STFS(R(3) + AC_SPEED_Z, 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(7), 0x1u);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(7), 0x2u);
            if (!CR_BIT(ctx, 2)) skip_80A52374 = 1;
            if (!skip_80A52374) {
                R(4) = 0x80430000u;
                LFS(0, KK_RO_2678);
                R(4) = gm_u32(D_80429E00);
                LFS(1, R(4) + 60);
                FS(0, F(0) + F(1));
                STFS(R(3) + AC_POS_Y, 0);
                skip_80A5239C = 1;
            }
        }
        if (!skip_80A52374 && !skip_80A5239C) {
            R(4) = 0x80430000u;
            LFS(0, KK_RO_26F0);
            R(4) = gm_u32(D_80429E00);
            LFS(1, R(4) + 64);
            LFS(2, R(4) + 56);
            FS(1, F(2) + F(1));
            FS(0, F(0) + F(1));
            STFS(R(3) + AC_POS_X, 0);
            skip_80A5239C = 1;
        }
    }
    if (!skip_80A52374 && !skip_80A5239C) {
        R(4) = 0x80430000u;
        LFS(0, KK_RO_26F0);
        R(4) = gm_u32(D_80429E00);
        LFS(1, R(4) + 56);
        FS(0, F(1) - F(0));
        STFS(R(3) + AC_POS_X, 0);
        skip_80A5239C = 1;
    }
    if (!skip_80A5239C) {
        cr_cmp_u(ctx, 0, R(7), 0x3u);
        if (CR_BIT(ctx, 2)) {
            R(4) = 0x80430000u;
            LFS(0, KK_RO_2678);
            R(4) = gm_u32(D_80429E00);
            LFS(1, R(4) + 68);
            LFS(2, R(4) + 60);
            FS(1, F(2) - F(1));
            FS(0, F(1) - F(0));
            STFS(R(3) + AC_POS_Y, 0);
        }
    }
    R(3) = R(3) + 328;
    BL(0x80A523A4u, hle_ActivePhysics_AddToList);
    R(3) = R(31) + 1760;
    BL(0x80A523ACu, hle_ActivePhysics_AddToList);
}

/* 0x80A523C0: finalizeState_Move (daEnKingKiller_c::StateID_Move) */
static void kk_finalizeState_Move(GM_CTX) {
}

/* 0x80A523D0: executeState_Move (daEnKingKiller_c::StateID_Move) */
static void kk_executeState_Move(GM_CTX) {
    I2_FN(0x80A523D0u);
    gptr sp = gm_frame_sp;
    int skip_80A52454 = 0;
    int skip_80A52480 = 0;
    int skip_80A524B0 = 0;
    NV_R(29, R(3));
    BL(0x80A523F0u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(29);
    BL(0x80A523F8u, hle_fn_3_AF300);
    R(0) = gm_u8(R(29) + 840);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 1)) {
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (CR_BIT(ctx, 2)) skip_80A52454 = 1;
        if (!skip_80A52454) {
            skip_80A52480 = 1;
        }
    }
    if (!skip_80A52454 && !skip_80A52480) {
        R(3) = 0x80AD0000u;
        LFS(0, KK_RO_2670);
        STFS(sp + 8, 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0x80AD0000u;
            LFS(0, KK_RO_26F4);
            STFS(sp + 8, 0);
        }
        NV_R(30, R(29) + 2316);
        NV_R(31, 0);
        for (;;) {
            R(3) = R(30);
            R(4) = sp + 8;
            BL(0x80A52440u, checkWallEnm__5dBc_cFPf_80072CB0);
            NV_R(31, R(31) + 1);
            NV_R(30, R(30) + AC_SPEED_Z);
            cr_cmp_s(ctx, 0, (int32_t)R(31), 15);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        skip_80A524B0 = 1;
    }
    if (!skip_80A52480 && !skip_80A524B0) {
        NV_R(30, R(29) + 2316);
        NV_R(31, 0);
        for (;;) {
            R(3) = R(30);
            BL(0x80A52464u, checkFoot__5dBc_cFv_8006DB30);
            NV_R(31, R(31) + 1);
            NV_R(30, R(30) + AC_SPEED_Z);
            cr_cmp_s(ctx, 0, (int32_t)R(31), 15);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        R(3) = R(29) + 492;
        BL(0x80A5247Cu, checkFoot__5dBc_cFv_8006DB30);
        skip_80A524B0 = 1;
    }
    if (!skip_80A524B0) {
        NV_R(30, R(29) + 2316);
        NV_R(31, 0);
        for (;;) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x80A52494u, checkHead__5dBc_cFUl_8006EF40);
            NV_R(31, R(31) + 1);
            NV_R(30, R(30) + AC_SPEED_Z);
            cr_cmp_s(ctx, 0, (int32_t)R(31), 15);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        R(3) = R(29) + 492;
        R(4) = 0;
        BL(0x80A524B0u, checkHead__5dBc_cFUl_8006EF40);
    }
    R(12) = gm_u32(R(29) + 1420);
    R(3) = R(29) + 1420;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A524C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 1464);
    R(4) = 0x80AF0000u;
    R(3) = R(29) + 1464;
    R(6) = R(29) + 6132;
    R(12) = gm_u32(R(12) + 160);
    R(4) = KK_DATA_71E4;
    R(7) = R(29) + 6144;
    R(5) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A524F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    NV_R(31, gm_u32(R(29) + 0));
    NV_R(30, gm_u32(D_80429D5C));
    R(3) = sp + 16;
    R(4) = R(29) + 6132;
    BL(0x80A52508u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = R(31);
    R(6) = sp + 16;
    R(4) = 451;
    R(7) = 0;
    BL(0x80A52520u, fn_80198660);
}

/* 0x80A52540: hitCallback_Star (vtable + 0x100) */
static void kk_hitCallback_Star(GM_CTX) {
    R(3) = 1;
}

/* 0x80A52550: hitCallback_Ice (vtable + 0x134) */
static void kk_hitCallback_Ice(GM_CTX) {
    I2_FN(0x80A52550u);
    BL(0x80A52560u, hle_fn_80097EA0);
    R(3) = 1;
}

/* 0x80A52580: hitCallback_Fire (vtable + 0x130) */
static void kk_hitCallback_Fire(GM_CTX) {
    I2_FN(0x80A52580u);
    BL(0x80A52590u, fn_80097E50);
    R(3) = 1;
}

/* 0x80A525B0: dtor (vtable + 0x48) */
static void kk_dtor(GM_CTX) {
    I2_FN(0x80A525B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80070000u;
        R(5) = 240;
        R(4) = D_8006CFA0;
        R(6) = 15;
        R(3) = R(3) + 2316;
        BL(0x80A525F0u, __destroy_arr_802DCA98);
        R(3) = R(29) + 2088;
        R(4) = -1;
        BL(0x80A525FCu, hle___dt__13ActivePhysicsFv);
        R(3) = R(29) + 1924;
        R(4) = -1;
        BL(0x80A52608u, hle___dt__13ActivePhysicsFv);
        R(3) = R(29) + 1760;
        R(4) = -1;
        BL(0x80A52614u, hle___dt__13ActivePhysicsFv);
        { uint32_t a_ = R(29); R(31) = a_ + 0x5B8u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80330000u;
            R(3) = R(31);
            R(4) = D_80329958;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x80A52630u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x80A52644u, hle___dt__Q23EGG6EffectFv);
            }
        }
        R(3) = R(29) + 1420;
        R(4) = -1;
        BL(0x80A52650u, hle___dt__Q23m3d8anmClr_cFv);
        R(3) = R(29) + 1356;
        R(4) = -1;
        BL(0x80A5265Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1324;
        R(4) = -1;
        BL(0x80A52668u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x80A52674u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80A52684u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80A526B0: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, kingkiller_static_init_526b0: static initialiser of daEnKingKiller_c: its state objects Wait 0x80B17EB0 and Move 0x80B17EF0, named (0x80AF74F0, 0x80AF7510) and registered for destruction) */
static void kk_staticInit(GM_CTX) {
    I2_FN(0x80A526B0u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80AF0000u);
    NV_R(28, 0x80B10000u);
    NV_R(29, KK_PROFILE);
    R(3) = KK_PTMF;
    NV_R(27, gm_u32(KK_PTMF));
    R(6) = KK_PTMF + 12;
    R(5) = KK_PTMF + 24;
    R(12) = gm_u32(KK_PTMF + 4);
    NV_R(28, KK_BSS_7EA0);
    R(11) = gm_u32(KK_PTMF + 8);
    R(4) = KK_STR_WAIT;
    R(10) = gm_u32(KK_PTMF + 12);
    R(3) = KK_BSS_7EB0;
    R(9) = gm_u32(KK_PTMF + 16);
    R(8) = gm_u32(KK_PTMF + 20);
    R(7) = gm_u32(KK_PTMF + 24);
    R(6) = gm_u32(KK_PTMF + 28);
    R(0) = gm_u32(KK_PTMF + 32);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A52734u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80AF0000u);
    R(3) = KK_BSS_7EB0;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, KK_DATA_7530);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x80A50000u);
    R(11) = gm_u32(sp + 76);
    R(4) = D_80A52870;
    R(10) = gm_u32(sp + 56);
    R(5) = KK_BSS_7EA0;
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(KK_BSS_7EB0, R(30));
    gm_set_u32(KK_BSS_7EBC, R(27));
    gm_set_u32(KK_BSS_7EC0, R(12));
    gm_set_u32(KK_BSS_7EC4, R(11));
    gm_set_u32(KK_BSS_7EC8, R(10));
    gm_set_u32(KK_BSS_7ECC, R(9));
    gm_set_u32(KK_BSS_7ED0, R(8));
    gm_set_u32(KK_BSS_7ED4, R(7));
    gm_set_u32(KK_BSS_7ED8, R(6));
    gm_set_u32(KK_BSS_7EDC, R(0));
    BL(0x80A5279Cu, __register_global_object_809A2E40);
    R(3) = KK_PTMF + 36;
    R(6) = KK_PTMF + 48;
    R(5) = KK_PTMF + 60;
    NV_R(27, gm_u32(KK_PTMF + 36));
    R(12) = gm_u32(KK_PTMF + 40);
    R(4) = KK_STR_MOVE;
    R(11) = gm_u32(KK_PTMF + 44);
    R(3) = KK_BSS_7EF0;
    R(10) = gm_u32(KK_PTMF + 48);
    R(9) = gm_u32(KK_PTMF + 52);
    R(8) = gm_u32(KK_PTMF + 56);
    R(7) = gm_u32(KK_PTMF + 60);
    R(6) = gm_u32(KK_PTMF + 64);
    R(0) = gm_u32(KK_PTMF + 68);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A527FCu, hle___ct__12dStateBase_cFPCc);
    R(3) = KK_BSS_7EF0;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = D_80A52870;
    R(10) = gm_u32(sp + 20);
    R(5) = KK_BSS_7EE0;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(KK_BSS_7EF0, R(30));
    gm_set_u32(KK_BSS_7EFC, R(29));
    gm_set_u32(KK_BSS_7F00, R(12));
    gm_set_u32(KK_BSS_7F04, R(11));
    gm_set_u32(KK_BSS_7F08, R(10));
    gm_set_u32(KK_BSS_7F0C, R(9));
    gm_set_u32(KK_BSS_7F10, R(8));
    gm_set_u32(KK_BSS_7F14, R(7));
    gm_set_u32(KK_BSS_7F18, R(6));
    gm_set_u32(KK_BSS_7F1C, R(0));
    BL(0x80A52858u, __register_global_object_809A2E40);
    R(11) = sp + 112;
}

/* ================================================================== daEnKoopadoor_c (kd, linked 0x80A529F0-0x80A530EF) */

/* 0x80A529F0: the profile's build (EN_KOOPADOOR): new daEnKoopadoor_c, its constructor inlined */
static void kd_build(GM_CTX) {
    I2_FN(0x80A529F0u);
    R(3) = 1592;
    BL(0x80A52A10u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A52A20u, hle___ct__5dEn_cFv);
        R(4) = 0x80300000u;
        R(3) = R(29) + 1316;
        R(4) = D_80303658;
        gm_set_u32(R(29) + FB_VTABLE, R(4));
        BL(0x80A52A34u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1344, R(30));
        R(3) = R(29) + 1348;
        BL(0x80A52A44u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(31, R(29) + 1412);
        R(3) = R(31);
        BL(0x80A52A50u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = 0x80AD0000u;
        R(4) = 0x80AF0000u;
        R(3) = KD_DATA_5DC0;
        gm_set_u32(R(31) + 0, R(3));
        NV_R(31, 0x80330000u);
        R(4) = KD_VTABLE;
        gm_set_u32(R(29) + 1488, R(30));
        NV_R(31, D_803295D8);
        R(3) = R(29) + 1516;
        gm_set_u32(R(29) + FB_VTABLE, R(4));
        gm_set_u32(R(29) + 1500, R(30));
        gm_set_u32(R(29) + 1504, R(31));
        gm_set_u32(R(29) + 1508, R(30));
        gm_set_u32(R(29) + 1512, R(30));
        BL(0x80A52A8Cu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(29) + 1504, R(3));
        R(3) = R(29) + 1560;
        gm_set_u32(R(29) + 1544, R(30));
        gm_set_u32(R(29) + 1548, R(31));
        gm_set_u32(R(29) + 1552, R(30));
        gm_set_u32(R(29) + 1556, R(30));
        BL(0x80A52AB0u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329518;
        gm_set_u32(R(29) + 1548, R(3));
        gm_set_u32(R(29) + 1588, R(30));
    }
    R(3) = R(29);
}

/* 0x80A52AE0: execute (vtable + 0x20) */
static void kd_execute(GM_CTX) {
    I2_FN(0x80A52AE0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A52B08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1548);
    R(3) = R(31) + 1548;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A52B1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1504);
    R(3) = R(31) + 1504;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A52B30u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A52B38u, fn_8002B180);
    R(3) = R(31);
    R(4) = 0;
    BL(0x80A52B44u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
}

/* 0x80A52B60: vf288 (vtable + 0x288) (past dEn_c's slots: the class's own) */
static void kd_vf288(GM_CTX) {
    I2_FN(0x80A52B60u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(29, KD_PROFILE);
    NV_R(28, R(3));
    R(5) = KD_DATA_7574;
    R(6) = gm_u32(D_8042A038);
    R(4) = KD_DATA_7590;
    R(3) = R(6) + 4;
    BL(0x80A52BA0u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1344, R(3));
    R(3) = R(28) + 1344;
    R(4) = KD_DATA_7590;
    BL(0x80A52BB0u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 40, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 1348;
    R(4) = sp + 40;
    R(5) = R(28) + 1316;
    R(6) = 812;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A52BD4u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1348;
    BL(0x80A52BDCu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(28) + 1344;
    R(4) = KD_DATA_7590;
    BL(0x80A52BE8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 32, R(3));
    R(3) = R(28) + 1412;
    R(4) = sp + 36;
    R(5) = sp + 32;
    gm_set_u32(sp + 36, R(30));
    R(6) = R(28) + 1316;
    R(7) = 0;
    BL(0x80A52C08u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(28) + 1344;
    R(4) = KD_DATA_75A0;
    BL(0x80A52C14u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1548;
    R(4) = sp + 20;
    gm_set_u32(sp + 20, R(30));
    R(5) = sp + 16;
    R(6) = R(28) + 1316;
    R(7) = 0;
    R(8) = 1;
    BL(0x80A52C3Cu, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    gm_set_u32(sp + 28, R(31));
    R(3) = R(28) + 1548;
    R(4) = R(28) + 1348;
    R(5) = sp + 28;
    R(6) = 0;
    R(7) = 0;
    BL(0x80A52C58u, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
    R(12) = gm_u32(R(28) + 1348);
    R(3) = R(28) + 1348;
    R(4) = R(28) + 1548;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A52C70u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(28) + 1344;
    R(4) = KD_DATA_75A0;
    BL(0x80A52C7Cu, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(28) + 1500, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(28) + 1316;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 1504;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(30));
    BL(0x80A52CA4u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(0) = gm_u32(R(28) + 1500);
    R(3) = R(28) + 1504;
    gm_set_u32(sp + 24, R(0));
    R(4) = R(28) + 1348;
    R(5) = sp + 24;
    R(6) = 0;
    R(7) = 0;
    BL(0x80A52CC4u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(12) = gm_u32(R(28) + 1348);
    R(3) = R(28) + 1348;
    R(4) = R(28) + 1504;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A52CDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A52D00: vf28C (vtable + 0x28C) (past dEn_c's slots: the class's own) */
static void kd_vf28C(GM_CTX) {
    I2_FN(0x80A52D00u);
    gptr sp = gm_frame_sp;
    R(4) = KD_DATA_7590;
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x80A52D28u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80A52D40u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80AD0000u);
    R(3) = R(30) + 1348;
    LFS(1, KD_RO_2724);
    R(4) = R(30) + 1412;
    BL(0x80A52D54u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, KD_RO_2724);
    R(3) = R(30) + 1412;
    BL(0x80A52D60u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x80A52D80: vf290 (vtable + 0x290) (past dEn_c's slots: the class's own) */
static void kd_vf290(GM_CTX) {
    I2_FN(0x80A52D80u);
    R(5) = KD_RO_2700;
    NV_R(31, R(3));
    R(4) = R(31);
    R(3) = R(3) + 328;
    BL(0x80A52DA8u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(31) + 328;
    BL(0x80A52DB0u, hle_ActivePhysics_AddToList);
}

/* 0x80A52DD0: vf294 (vtable + 0x294) (past dEn_c's slots: the class's own) */
static void kd_vf294(GM_CTX) {
    GM_FRAME(32); GM_NV_KEEP;   /* (the PowerPC code makes its frame after the first loads: the same registers) */
    gptr sp = gm_frame_sp;
    R(5) = 0x80AD0000u;
    R(4) = 0x80430000u;
    LFS(1, KD_RO_2728);
    R(5) = 0x80430000u;
    LFS(0, D_8042BB08);
    FS(0, F(1) + F(0));
    LFS(2, D_8042BB0C);
    STFS(sp + 8, 2);
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
    STFS(sp + 20, 0);
    STFS(R(3) + 824, 2);
    STFS(R(3) + 828, 2);
    STFS(R(3) + 832, 0);
    STFS(R(3) + 836, 0);
}

/* 0x80A52E20: vf29C (vtable + 0x29C) (past dEn_c's slots: the class's own) */
static void kd_vf29C(GM_CTX) {
    I2_FN(0x80A52E20u);
    R(4) = 0x80AD0000u;
    LFS(1, KD_RO_272C);
    NV_R(31, R(3));
    R(3) = R(3) + 1412;
    BL(0x80A52E44u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = 1;
    gm_set_u8(R(31) + 1464, R(0));
}

/* 0x80A52E60: vf2A4 (vtable + 0x2A4) (past dEn_c's slots: the class's own) */
static void kd_vf2A4(GM_CTX) {
    I2_FN(0x80A52E60u);
    R(4) = 0x80AD0000u;
    LFS(1, KD_RO_272C);
    NV_R(31, R(3));
    R(3) = R(3) + 1412;
    BL(0x80A52E84u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = 3;
    gm_set_u8(R(31) + 1464, R(0));
}

/* 0x80A52EA0: vf2B0 (vtable + 0x2B0) (past dEn_c's slots: the class's own) */
static void kd_vf2B0(GM_CTX) {
    I2_FN(0x80A52EA0u);
    NV_R(31, 0x80AD0000u);
    LFS(1, KD_RO_2724);
    NV_R(30, R(3));
    R(3) = R(3) + 1412;
    BL(0x80A52EC8u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, KD_RO_2724);
    R(3) = R(30) + 1412;
    BL(0x80A52ED4u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
}

/* 0x80A52EF0: vf2AC (vtable + 0x2AC) (past dEn_c's slots: the class's own) */
static void kd_vf2AC(GM_CTX) {
    I2_FN(0x80A52EF0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(5) = R(3);
    NV_R(31, gm_u32(R(3) + 0));
    R(3) = sp + 8;
    NV_R(30, gm_u32(D_80429D60));
    R(4) = R(5) + 172;
    BL(0x80A52F20u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = R(31);
    R(6) = sp + 8;
    R(4) = 659;
    R(7) = 0;
    BL(0x80A52F38u, fn_80199390);
}

/* 0x80A52F50: vf2A8 (vtable + 0x2A8) (past dEn_c's slots: the class's own) */
static void kd_vf2A8(GM_CTX) {
    I2_FN(0x80A52F50u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(D_80429D60));
    R(4) = R(5) + 172;
    BL(0x80A52F78u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 660;
    R(6) = 0;
    BL(0x80A52F8Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x80A52FA0: vf2A0 (vtable + 0x2A0) (past dEn_c's slots: the class's own) */
static void kd_vf2A0(GM_CTX) {
    I2_FN(0x80A52FA0u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(D_80429D60));
    R(4) = R(5) + 172;
    BL(0x80A52FC8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 658;
    R(6) = 0;
    BL(0x80A52FDCu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x80A52FF0: vf280 (vtable + 0x280) (past dEn_c's slots: the class's own) */
static void kd_vf280(GM_CTX) {
    I2_FN(0x80A52FF0u);
    { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A5300Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80353090;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A53024u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80A53040: dtor (vtable + 0x48) */
static void kd_dtor(GM_CTX) {
    I2_FN(0x80A53040u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1548;
        BL(0x80A53070u, hle___dt__Q23m3d8anmClr_cFv);
        R(3) = R(30) + 1504;
        R(4) = -1;
        BL(0x80A5307Cu, hle___dt__Q23m3d11anmTexSrt_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(30); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80A53094u, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(30) + 1348;
            R(4) = -1;
            BL(0x80A530A0u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 1316;
            R(4) = -1;
            BL(0x80A530ACu, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x80A530B8u, hle___dt__5dEn_cFv);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A530C8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* ================================================================== daEnKopone_c (kpn, linked 0x80A530F0-0x80A55F5F) */

/* 0x80A530F0: the profile's build (EN_KOPONE): new daEnKopone_c, its constructor inlined */
static void kpn_build(GM_CTX) {
    I2_FN(0x80A530F0u);
    R(3) = 2472;
    BL(0x80A53114u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A53124u, hle___ct__5dEn_cFv);
        R(4) = 0x80AF0000u;
        R(3) = R(28) + 1316;
        R(4) = KPN_VTABLE;
        gm_set_u32(R(28) + FB_VTABLE, R(4));
        BL(0x80A53138u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(29, 0);
        R(4) = 0x80170000u;
        R(5) = 0x80170000u;
        gm_set_u32(R(28) + 1344, R(29));
        R(3) = R(28) + 1348;
        R(4) = D_80169CD0;
        R(5) = D_80169D20;
        R(6) = 64;
        R(7) = 5;
        BL(0x80A53160u, __construct_array_802DC9A0);
        R(3) = R(28) + 1668;
        BL(0x80A53168u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(28) + 1732;
        BL(0x80A53170u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, R(28) + 1796);
        R(3) = R(30);
        BL(0x80A5317Cu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = 0x80AD0000u;
        NV_R(31, 0x80330000u);
        R(3) = KPN_DATA_5DC0;
        gm_set_u32(R(30) + 0, R(3));
        NV_R(31, D_803295D8);
        gm_set_u32(R(28) + 1852, R(31));
        R(3) = R(28) + 1864;
        gm_set_u32(R(28) + 1856, R(29));
        gm_set_u32(R(28) + 1860, R(29));
        BL(0x80A531A4u, hle___ct__12mAllocator_cFv);
        NV_R(30, 0x80330000u);
        R(3) = R(28) + 1908;
        NV_R(30, D_80329518);
        gm_set_u32(R(28) + 1852, R(30));
        gm_set_u32(R(28) + 1892, R(29));
        gm_set_u32(R(28) + 1896, R(31));
        gm_set_u32(R(28) + 1900, R(29));
        gm_set_u32(R(28) + 1904, R(29));
        BL(0x80A531C8u, hle___ct__12mAllocator_cFv);
        gm_set_u32(R(28) + 1896, R(30));
        R(3) = R(28) + 1952;
        gm_set_u32(R(28) + 1936, R(29));
        gm_set_u32(R(28) + 1940, R(31));
        gm_set_u32(R(28) + 1944, R(29));
        gm_set_u32(R(28) + 1948, R(29));
        BL(0x80A531E4u, hle___ct__12mAllocator_cFv);
        gm_set_u32(R(28) + 1940, R(30));
        R(3) = R(28) + 1984;
        gm_set_u32(R(28) + 1980, R(29));
        BL(0x80A531F4u, hle___ct__13ActivePhysicsFv);
        NV_R(30, 0x809D0000u);
        NV_R(31, 0x809A0000u);
        R(3) = R(28) + 2240;
        R(6) = 12;
        R(4) = D_809D2930;
        R(5) = D_809A2EE0;
        R(7) = 5;
        BL(0x80A53214u, __construct_array_802DC9A0);
        R(3) = R(28) + 2300;
        R(4) = D_809D2930;
        R(5) = D_809A2EE0;
        R(6) = 12;
        R(7) = 5;
        BL(0x80A5322Cu, __construct_array_802DC9A0);
    }
    R(3) = R(28);
}

/* 0x80A53250: create (vtable + 0x8) */
static void kpn_create(GM_CTX) {
    I2_FN(0x80A53250u);
    gptr sp = gm_frame_sp;
    R(0) = 0;
    NV_R(31, KPN_RO_2730);
    NV_R(30, R(3));
    gm_set_u32(R(3) + 2440, R(0));
    BL(0x80A53280u, fn_800CD250);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 1;
        R(0) = 255;
        gm_set_u32(R(30) + 2440, R(3));
        gm_set_u32(R(30) + 2464, R(0));
    }
    R(6) = gm_u32(R(30) + 4);
    R(5) = 0x43300000u;
    LFS(1, R(30) + AC_POS_X);
    R(0) = -1;
    R(4) = rotl32(R(6), 24) & 0xFu;
    gm_set_u32(sp + 12, R(4));
    R(3) = R(6) & 0xFu;
    LFS(0, R(30) + AC_POS_Y);
    gm_set_u32(sp + 8, R(5));
    R(7) = R(3) + 1;
    { uint32_t ea_ = KPN_RO_27D8; FU(7) = ld64(base, ea_); }
    R(4) = rotl32(R(6), 28) & 0xFu;
    { uint32_t ea_ = sp + 8; FU(2) = ld64(base, ea_); }
    R(3) = R(30);
    gm_set_u32(sp + 20, R(7));
    FS(3, F(2) - F(7));
    LFS(6, KPN_RO_27BC);
    gm_set_u32(sp + 16, R(5));
    LFS(4, KPN_RO_27B8);
    FS(5, F(6) * F(3));
    { uint32_t ea_ = sp + 16; FU(2) = ld64(base, ea_); }
    gm_set_u32(sp + 28, R(7));
    FS(3, F(2) - F(7));
    gm_set_u32(sp + 24, R(5));
    FS(4, F(4) - F(5));
    { uint32_t ea_ = sp + 24; FU(2) = ld64(base, ea_); }
    FU(3) = FU(3) ^ 0x8000000000000000ull;
    STFS(R(30) + AC_POS_Z, 4);
    FS(2, F(2) - F(7));
    FS(3, F(6) * F(3));
    gm_set_u8(R(30) + 840, R(4));
    FS(2, F(6) * F(2));
    STFS(R(30) + 2428, 3);
    STFS(R(30) + 2432, 2);
    STFS(R(30) + 2192, 1);
    STFS(R(30) + 2196, 0);
    STFS(R(30) + 2200, 4);
    gm_set_u8(R(30) + 2460, R(0));
    BL(0x80A53334u, hle_fn_3_B1420);
    R(0) = gm_u8(R(30) + 840);
    R(5) = KPN_RO_2754;
    R(6) = 0x80AF0000u;
    R(4) = R(30);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(3) = R(30) + 328;
    R(0) = (uint32_t)gm_s16(R(5) + R(0));
    R(5) = KPN_RO_2770;
    gm_set_u16(R(30) + AC_ANGLE_Y, R(0));
    LFS(0, KPN_DATA_787C);
    STFS(R(30) + AC_SCALE_X, 0);
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    BL(0x80A5336Cu, hle_ActivePhysics_InitWithStruct);
    LFS(0, KPN_RO_27C8);
    NV_R(29, 1);
    LFS(2, KPN_RO_27C0);
    R(3) = R(30) + 328;
    LFS(1, KPN_RO_27C4);
    STFS(R(30) + 2148, 2);
    STFS(R(30) + 2152, 1);
    STFS(R(30) + 2156, 0);
    STFS(R(30) + 2160, 0);
    STFS(R(30) + 356, 2);
    STFS(R(30) + 360, 1);
    STFS(R(30) + 364, 0);
    STFS(R(30) + 368, 0);
    gm_set_u8(R(30) + 486, R(29));
    BL(0x80A533A8u, hle_ActivePhysics_AddToList);
    R(4) = R(30);
    R(3) = R(30) + 1984;
    R(5) = KPN_RO_2770;
    BL(0x80A533B8u, hle_ActivePhysics_InitWithStruct);
    LFS(0, KPN_RO_27C8);
    R(4) = 0x80430000u;
    LFS(2, KPN_RO_27CC);
    R(3) = R(30) + 1984;
    LFS(1, KPN_RO_27C4);
    STFS(R(30) + 2164, 2);
    STFS(R(30) + 2168, 1);
    STFS(R(30) + 2172, 0);
    STFS(R(30) + 2176, 0);
    STFS(R(30) + 2012, 2);
    STFS(R(30) + 2016, 1);
    STFS(R(30) + 2020, 0);
    STFS(R(30) + 2024, 0);
    gm_set_u8(R(30) + 2142, R(29));
    R(0) = gm_u8(D_80429D28);
    gm_set_u8(R(30) + 2144, R(0));
    BL(0x80A533FCu, hle_ActivePhysics_AddToList);
    R(3) = R(30);
    BL(0x80A53404u, hle_fn_3_B17A0);
    R(0) = 0;
    gm_set_u8(R(30) + 877, R(0));
    R(4) = R(30);
    R(3) = R(30) + 492;
    R(5) = KPN_RO_2794;
    R(6) = KPN_RO_27A0;
    R(7) = KPN_RO_27AC;
    BL(0x80A53424u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(5) = KPN_RO_2760;
    LFS(1, KPN_RO_2760);
    LFS(3, KPN_RO_2764);
    R(3) = R(30);
    LFS(0, KPN_RO_276C);
    R(4) = 0;
    LFS(2, KPN_RO_2768);
    STFS(R(30) + 800, 1);
    LFS(1, KPN_RO_27D0);
    STFS(R(30) + 804, 3);
    STFS(R(30) + 792, 2);
    STFS(R(30) + 796, 0);
    BL(0x80A53458u, hle_fn_3_B1690);
    R(0) = gm_u8(R(30) + 840);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80AF0000u;
        LFS(0, KPN_RO_27C4);
        LFS(1, KPN_DATA_7880);
        FU(1) = FU(1) ^ 0x8000000000000000ull;
        STFS(R(30) + AC_SPEED_Y, 0);
        STFS(R(30) + AC_SPEED_X, 1);
        STFS(R(30) + AC_SPEED_Z, 0);
    } else {
        R(3) = 0x80AF0000u;
        LFS(0, KPN_RO_27C4);
        LFS(1, KPN_DATA_7880);
        STFS(R(30) + AC_SPEED_X, 1);
        STFS(R(30) + AC_SPEED_Y, 0);
        STFS(R(30) + AC_SPEED_Z, 0);
    }
    LFS(1, R(30) + AC_SPEED_X);
    R(4) = 0x80B10000u;
    LFS(0, KPN_RO_27D4);
    R(3) = R(30);
    STFS(R(30) + 244, 1);
    R(4) = KPN_BSS_7F30;
    STFS(R(30) + 284, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A534C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A534F0: execute (vtable + 0x20) */
static void kpn_execute(GM_CTX) {
    I2_FN(0x80A534F0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A53518u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80AF0000u;
    R(3) = R(31);
    LFS(0, KPN_DATA_787C);
    R(4) = 0;
    STFS(R(31) + AC_SCALE_X, 0);
    STFS(R(31) + AC_SCALE_Y, 0);
    STFS(R(31) + AC_SCALE_Z, 0);
    BL(0x80A53538u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
}

/* 0x80A53550: draw (vtable + 0x2C) */
static void kpn_draw(GM_CTX) {
    I2_FN(0x80A53550u);
    NV_R(29, R(3));
    BL(0x80A53570u, hle_fn_3_B0DF0);
    R(0) = gm_u8(R(29) + 2459);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + 1348);
        R(3) = R(29) + 1348;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A53590u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        NV_R(31, R(29) + 1412);
        NV_R(30, 1);
        for (;;) {
            R(12) = gm_u32(R(31) + 0);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A535B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            NV_R(30, R(30) + 1);
            NV_R(31, R(31) + 64);
            cr_cmp_s(ctx, 0, (int32_t)R(30), 5);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
    }
    R(0) = gm_u32(R(29) + 2440);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(29);
        BL(0x80A535D4u, hle_fn_3_B1070);
        R(12) = gm_u32(R(29) + 1732);
        R(3) = R(29) + 1732;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A535E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 1668);
        R(3) = R(29) + 1668;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A535FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80A53620: doDelete (vtable + 0x14) */
static void kpn_doDelete(GM_CTX) {
    I2_FN(0x80A53620u);
    BL(0x80A53630u, hle_fn_3_B1910);
    R(3) = 1;
}

/* 0x80A53650: Normal_VsPlHitCheck (vtable + 0xF8) */
static void kpn_Normal_VsPlHitCheck(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(5) + 4);
    R(5) = 0;
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1012);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A53670: hitCallback_Fire (vtable + 0x130) */
static void kpn_hitCallback_Fire(GM_CTX) {
    I2_FN(0x80A53670u);
    BL(0x80A53680u, fn_80097E50);
    R(3) = 1;
}

/* 0x80A536A0: Normal_VsEnHitCheck (vtable + 0xF4) */
static void kpn_Normal_VsEnHitCheck(GM_CTX) {
    I2_FN(0x80A536A0u);
    R(3) = gm_u32(R(4) + 4);
    NV_R(31, gm_u32(R(5) + 4));
    R(0) = gm_u16(R(3) + FB_PROF_NAME);
    R(4) = gm_u16(R(31) + FB_PROF_NAME);
    cr_cmp_u(ctx, 0, R(0), 0x120u);
    if (CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(4), 0x120u);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(3) + 2452);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                BL(0x80A536E0u, hle_fn_3_B1D10);
            }
            R(0) = gm_u32(R(31) + 2452);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                BL(0x80A536F4u, hle_fn_3_B1D10);
            }
        }
    }
}

/* 0x80A53710: hitCallback_Shell (vtable + 0x12C) */
static void kpn_hitCallback_Shell(GM_CTX) {
    I2_FN(0x80A53710u);
    NV_R(28, R(3));
    NV_R(30, gm_u32(R(5) + 4));
    NV_R(29, gm_u32(R(4) + 4));
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A5374Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u8(R(3) + 0));
    R(3) = R(30);
    R(4) = gm_u32(R(30) + 308);
    R(5) = 0;
    BL(0x80A53760u, hle_fn_80065B80);
    R(3) = gm_u32(R(30) + 308);
    R(0) = R(3) + 1;
    gm_set_u32(R(30) + 308, R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 8);
    if (!CR_BIT(ctx, 0)) {
        R(0) = 8;
        gm_set_u32(R(30) + 308, R(0));
    }
    R(4) = gm_u32(R(30) + 308);
    R(3) = R(28) + 1296;
    BL(0x80A53788u, getComboScore__10dEnCombo_cFi_8009F710);
    R(6) = 0x80430000u;
    R(7) = 0x80430000u;
    LFS(1, D_8042CC88);
    R(4) = 0x80430000u;
    R(5) = R(3);
    R(3) = gm_u32(D_8042A050);
    LFS(2, D_8042CC8C);
    R(4) = R(28);
    R(6) = R(31);
    BL(0x80A537B0u, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), -1);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        R(4) = R(31);
        R(3) = gm_u32(D_80429FB0);
        BL(0x80A537C8u, fn_800CEA20);
    }
    R(3) = R(29);
    BL(0x80A537D0u, hle_fn_3_B1D10);
    R(0) = 1;
    gm_set_u8(R(29) + 912, R(0));
    R(3) = 1;
}

/* 0x80A53800: hitCallback_Star (vtable + 0x100) */
static void kpn_hitCallback_Star(GM_CTX) {
    I2_FN(0x80A53800u);
    NV_R(28, R(3));
    NV_R(30, gm_u32(R(5) + 4));
    NV_R(29, gm_u32(R(4) + 4));
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A5383Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    NV_R(31, gm_u8(R(3) + 0));
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 1000);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A53854u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = (uint32_t)(int8_t)R(3);
    R(3) = R(30);
    R(5) = 0;
    BL(0x80A53864u, hle_fn_80065B80);
    R(3) = R(30);
    BL(0x80A5386Cu, calcPlStarCnt__10dEnCombo_cFP8dActor_c_8009F630);
    R(6) = 0x80430000u;
    R(7) = 0x80430000u;
    LFS(1, D_8042CC88);
    R(4) = 0x80430000u;
    R(5) = R(3);
    R(3) = gm_u32(D_8042A050);
    LFS(2, D_8042CC8C);
    R(4) = R(28);
    R(6) = R(31);
    BL(0x80A53894u, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), -1);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        R(4) = R(31);
        R(3) = gm_u32(D_80429FB0);
        BL(0x80A538ACu, fn_800CEA20);
    }
    R(3) = R(29);
    BL(0x80A538B4u, hle_fn_3_B1D10);
    R(0) = 1;
    gm_set_u8(R(29) + 912, R(0));
    R(3) = 1;
}

/* 0x80A538E0: CreateIceActors (vtable + 0x22C) (dEn_c's slot: CreateIceActors) */
static void kpn_CreateIceActors(GM_CTX) {
    I2_FN(0x80A538E0u);
    gptr sp = gm_frame_sp;
    int skip_80A5397C = 0;
    int skip_80A539B0 = 0;
    R(7) = KPN_RO_2730;
    R(0) = gm_u32(R(3) + 2444);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
        if (!CR_BIT(ctx, 2)) skip_80A5397C = 1;
        if (!skip_80A5397C) {
            LFS(2, R(3) + AC_POS_Y);
            LFS(0, KPN_RO_27E0);
            LFS(1, KPN_RO_27D0);
            FS(3, F(2) - F(0));
            LFS(4, R(3) + AC_POS_Z);
            LFS(2, R(3) + AC_POS_X);
            LFS(0, KPN_RO_27E4);
            STFS(sp + 32, 2);
            STFS(sp + 36, 3);
            STFS(sp + 40, 4);
            STFS(sp + 20, 1);
            STFS(sp + 24, 0);
            STFS(sp + 28, 1);
            skip_80A539B0 = 1;
        }
    }
    if (!skip_80A5397C && !skip_80A539B0) {
        LFS(2, R(3) + AC_POS_Y);
        LFS(0, KPN_RO_27E0);
        LFS(1, KPN_RO_27D0);
        FS(3, F(2) - F(0));
        LFS(4, R(3) + AC_POS_Z);
        LFS(2, R(3) + AC_POS_X);
        LFS(0, KPN_RO_27E4);
        STFS(sp + 32, 2);
        STFS(sp + 36, 3);
        STFS(sp + 40, 4);
        STFS(sp + 20, 1);
        STFS(sp + 24, 0);
        STFS(sp + 28, 1);
        skip_80A539B0 = 1;
    }
    if (!skip_80A539B0) {
        LFS(2, R(3) + AC_POS_Y);
        LFS(0, KPN_RO_27E0);
        LFS(1, KPN_RO_27D0);
        FS(3, F(2) - F(0));
        LFS(4, R(3) + AC_POS_Z);
        LFS(2, R(3) + AC_POS_X);
        LFS(0, KPN_RO_27E4);
        STFS(sp + 32, 2);
        STFS(sp + 36, 3);
        STFS(sp + 40, 4);
        STFS(sp + 20, 1);
        STFS(sp + 24, 0);
        STFS(sp + 28, 1);
    }
    R(6) = 0;
    gm_set_u32(sp + 48, R(6));
    LFS(3, sp + 32);
    R(0) = 2;
    LFS(6, sp + 28);
    R(4) = sp + 44;
    gm_set_u32(sp + 68, R(6));
    R(5) = 1;
    LFS(5, sp + 24);
    R(3) = R(3) + 1156;
    gm_set_u32(sp + 64, R(6));
    LFS(4, sp + 20);
    gm_set_u32(sp + 60, R(6));
    LFS(1, sp + 40);
    gm_set_u32(sp + 56, R(6));
    LFS(2, sp + 36);
    gm_set_u32(sp + 52, R(6));
    LFS(0, KPN_RO_27C4);
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(6));
    gm_set_u32(sp + 80, R(6));
    gm_set_u32(sp + 84, R(6));
    gm_set_u32(sp + 88, R(6));
    gm_set_u32(sp + 92, R(6));
    gm_set_u32(sp + 96, R(6));
    gm_set_u32(sp + 100, R(6));
    gm_set_u32(sp + 44, R(0));
    STFS(sp + 48, 3);
    STFS(sp + 52, 2);
    STFS(sp + 56, 1);
    STFS(sp + 8, 4);
    STFS(sp + 12, 5);
    STFS(sp + 16, 6);
    STFS(sp + 60, 4);
    STFS(sp + 64, 5);
    STFS(sp + 68, 6);
    STFS(sp + 72, 0);
    STFS(sp + 76, 0);
    STFS(sp + 80, 0);
    STFS(sp + 84, 0);
    STFS(sp + 88, 0);
    STFS(sp + 92, 0);
    STFS(sp + 96, 0);
    STFS(sp + 100, 0);
    BL(0x80A53A64u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    R(4) = 0x809B0000u;
    NV_R(31, R(3));
    R(3) = sp + 44;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x80A53A80u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x80A53AA0: removeMyActivePhysics (vtable + 0x98) (dEn_c's slot: removeMyActivePhysics) */
static void kpn_removeMyActivePhysics(GM_CTX) {
    I2_FN(0x80A53AA0u);
    NV_R(31, R(3));
    R(3) = R(3) + 328;
    BL(0x80A53ABCu, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(31) + 1984;
    BL(0x80A53AC4u, hle_removeFromList__13ActivePhysicsFv);
}

/* 0x80A53AE0: vf230 (vtable + 0x230) (dEn_c's slot: _vf230) */
static void kpn_vf230(GM_CTX) {
    I2_FN(0x80A53AE0u);
    NV_R(31, KPN_RO_2730);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 2444);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if (CR_BIT(ctx, 2)) {
        LFS(1, KPN_RO_27E8);
        R(3) = R(3) + 1796;
        BL(0x80A53B18u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    } else {
        LFS(1, KPN_RO_27C4);
        R(3) = R(3) + 1796;
        BL(0x80A53B28u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    }
    R(0) = gm_u8(R(30) + 2458);
    R(3) = 0;
    gm_set_u16(R(30) + AC_ANGLE_X, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u8(R(30) + 840);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = (uint32_t)gm_s16(R(30) + AC_ANGLE_Y);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 1)) {
                R(3) = R(3) ^ 0x1u;
            }
        } else {
            R(0) = (uint32_t)gm_s16(R(30) + AC_ANGLE_Y);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 0)) {
                R(3) = R(3) ^ 0x1u;
            }
        }
        R(0) = rotl32(R(3), 1) & 0x1FEu;
        R(3) = KPN_RO_2754;
        R(0) = (uint32_t)gm_s16(R(3) + R(0));
        gm_set_u16(R(30) + AC_ANGLE_Y, R(0));
    }
    LFS(1, KPN_RO_27C4);
    R(3) = R(30) + 1852;
    R(4) = 0;
    BL(0x80A53B8Cu, hle_setFrameForEntry__Q23m3d8anmClrFfi);
    R(0) = gm_u32(R(30) + 2440);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        LFS(1, KPN_RO_27C4);
        R(3) = R(30) + 1940;
        R(4) = 0;
        BL(0x80A53BA8u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
    }
}

/* 0x80A53BC0: (by use) calls fn_80064AF0, PSMTXTrans, applyRotationY, applyRotationX, applyRotationZ, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf .. */
static void kpn_f3BC0(GM_CTX) {
    I2_FN(0x80A53BC0u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u8(R(3) + 2459);
    NV_R(31, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(3) + AC_POS_Z);
        R(4) = sp + 40;
        LFS(1, R(3) + AC_POS_Y);
        R(5) = 1;
        LFS(2, R(3) + AC_POS_X);
        STFS(sp + 60, 2);
        STFS(sp + 64, 1);
        STFS(sp + 68, 0);
        R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
        gm_set_u16(sp + 40, R(0));
        R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
        gm_set_u16(sp + 42, R(0));
        R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
        R(3) = sp + 60;
        gm_set_u16(sp + 44, R(0));
        BL(0x80A53C24u, hle_fn_80064AF0);
        LFS(3, sp + 68);
        R(3) = R(31) + 124;
        LFS(2, sp + 64);
        LFS(1, sp + 60);
        BL(0x80A53C38u, PSMTXTrans_801C0BD0);
        R(0) = gm_u16(sp + 42);
        R(3) = R(31) + 124;
        gm_set_u16(sp + 28, R(0));
        R(4) = sp + 28;
        BL(0x80A53C4Cu, hle_applyRotationY__4mMtxFPs);
        R(0) = gm_u16(sp + 40);
        R(3) = R(31) + 124;
        gm_set_u16(sp + 24, R(0));
        R(4) = sp + 24;
        BL(0x80A53C60u, hle_applyRotationX__4mMtxFPs);
        R(0) = gm_u16(sp + 44);
        R(3) = R(31) + 124;
        gm_set_u16(sp + 20, R(0));
        R(4) = sp + 20;
        BL(0x80A53C74u, hle_applyRotationZ__4mMtxFPs);
        R(3) = R(31) + 1348;
        R(4) = R(31) + 124;
        BL(0x80A53C80u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(31) + 1348;
        R(4) = R(31) + 220;
        BL(0x80A53C8Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        R(3) = R(31) + 1348;
        R(4) = 0;
        BL(0x80A53C98u, hle_calcWorld__Q23m3d5mdl_cFb);
        R(3) = R(31) + 1348;
        R(5) = sp + 120;
        R(4) = 4;
        BL(0x80A53CA8u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
        LFS(2, sp + 164);
        R(3) = R(31) + 1348;
        LFS(1, sp + 148);
        R(5) = sp + 120;
        LFS(0, sp + 132);
        R(4) = 0;
        STFS(R(31) + 2204, 0);
        STFS(R(31) + 2208, 1);
        STFS(R(31) + 2212, 2);
        BL(0x80A53CD0u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
        LFS(2, sp + 164);
        R(3) = R(31) + 1348;
        LFS(1, sp + 148);
        R(5) = sp + 120;
        LFS(0, sp + 132);
        R(4) = 5;
        STFS(R(31) + 2216, 0);
        STFS(R(31) + 2220, 1);
        STFS(R(31) + 2224, 2);
        BL(0x80A53CF8u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
        LFS(2, sp + 164);
        LFS(1, sp + 148);
        LFS(0, sp + 132);
        STFS(R(31) + 2180, 0);
        STFS(R(31) + 2184, 1);
        STFS(R(31) + 2188, 2);
    } else {
        NV_R(30, R(3) + 12);
        NV_R(29, R(3) + 2366);
        NV_R(28, R(3) + 6);
        NV_R(27, R(3) + 1412);
        NV_R(26, 1);
        for (;;) {
            LFS(0, R(30) + 2248);
            R(3) = sp + 48;
            LFS(1, R(30) + 2244);
            R(4) = sp + 32;
            LFS(2, R(30) + 2240);
            R(5) = 1;
            STFS(sp + 48, 2);
            STFS(sp + 52, 1);
            STFS(sp + 56, 0);
            R(0) = (uint32_t)gm_s16(R(29) + 0);
            gm_set_u16(sp + 32, R(0));
            R(0) = (uint32_t)gm_s16(R(28) + 2362);
            gm_set_u16(sp + 34, R(0));
            R(0) = (uint32_t)gm_s16(R(28) + 2364);
            gm_set_u16(sp + 36, R(0));
            BL(0x80A53D68u, hle_fn_80064AF0);
            LFS(3, sp + 56);
            R(3) = R(31) + 124;
            LFS(2, sp + 52);
            LFS(1, sp + 48);
            BL(0x80A53D7Cu, PSMTXTrans_801C0BD0);
            R(0) = gm_u16(sp + 34);
            R(3) = R(31) + 124;
            gm_set_u16(sp + 16, R(0));
            R(4) = sp + 16;
            BL(0x80A53D90u, hle_applyRotationY__4mMtxFPs);
            R(0) = gm_u16(sp + 32);
            R(3) = R(31) + 124;
            gm_set_u16(sp + 12, R(0));
            R(4) = sp + 12;
            BL(0x80A53DA4u, hle_applyRotationX__4mMtxFPs);
            R(0) = gm_u16(sp + 36);
            R(3) = R(31) + 124;
            gm_set_u16(sp + 8, R(0));
            R(4) = sp + 8;
            BL(0x80A53DB8u, hle_applyRotationZ__4mMtxFPs);
            R(3) = R(27);
            R(4) = R(31) + 124;
            BL(0x80A53DC4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
            R(3) = R(27);
            R(4) = R(31) + 220;
            BL(0x80A53DD0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
            R(3) = R(27);
            R(4) = 0;
            BL(0x80A53DDCu, hle_calcWorld__Q23m3d5mdl_cFb);
            cr_cmp_s(ctx, 0, (int32_t)R(26), 1);
            if (CR_BIT(ctx, 2)) {
                R(3) = R(27);
                R(5) = sp + 72;
                R(4) = 1;
                BL(0x80A53DF4u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
                LFS(2, sp + 116);
                LFS(1, sp + 100);
                LFS(0, sp + 84);
                STFS(R(31) + 2204, 0);
                STFS(R(31) + 2208, 1);
                STFS(R(31) + 2212, 2);
            }
            NV_R(26, R(26) + 1);
            NV_R(29, R(29) + 6);
            cr_cmp_s(ctx, 0, (int32_t)R(26), 5);
            NV_R(28, R(28) + 6);
            NV_R(27, R(27) + 64);
            NV_R(30, R(30) + 12);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
    }
    R(11) = sp + 192;
}

/* 0x80A53E40: (by use) calls fn_80064AF0, PSMTXTrans, applyRotationY, applyRotationX, applyRotationZ, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; 1 call to the row's own */
static void kpn_f3E40(GM_CTX) {
    I2_FN(0x80A53E40u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(0) = 0;
    R(4) = sp + 32;
    NV_R(31, 0x80AD0000u);
    LFS(0, KPN_RO_27EC);
    NV_R(30, R(3));
    LFS(1, R(3) + 2212);
    LFS(2, R(3) + 2208);
    LFS(3, R(3) + 2204);
    FS(0, F(1) + F(0));
    STFS(sp + 40, 3);
    R(3) = sp + 40;
    STFS(sp + 44, 2);
    STFS(sp + 48, 0);
    gm_set_u16(sp + 32, R(0));
    gm_set_u16(sp + 34, R(0));
    gm_set_u16(sp + 36, R(0));
    BL(0x80A53E9Cu, hle_fn_80064AF0);
    LFS(3, sp + 48);
    R(3) = R(30) + 124;
    LFS(2, sp + 44);
    LFS(1, sp + 40);
    BL(0x80A53EB0u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 34);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 28, R(0));
    R(4) = sp + 28;
    BL(0x80A53EC4u, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 32);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 24, R(0));
    R(4) = sp + 24;
    BL(0x80A53ED8u, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 36);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 20, R(0));
    R(4) = sp + 20;
    BL(0x80A53EECu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1732;
    R(4) = R(30) + 124;
    BL(0x80A53EF8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1732;
    R(4) = R(30) + 220;
    BL(0x80A53F04u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1732;
    R(4) = 0;
    BL(0x80A53F10u, hle_calcWorld__Q23m3d5mdl_cFb);
    LFS(1, sp + 48);
    R(3) = R(30) + 124;
    LFS(0, KPN_RO_27EC);
    LFS(2, sp + 44);
    FS(3, F(1) + F(0));
    LFS(1, sp + 40);
    STFS(sp + 48, 3);
    BL(0x80A53F30u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 34);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A53F44u, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 32);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A53F58u, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 36);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A53F6Cu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1668;
    R(4) = R(30) + 124;
    BL(0x80A53F78u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1668;
    R(4) = R(30) + 220;
    BL(0x80A53F84u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1668;
    R(4) = 0;
    BL(0x80A53F90u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(0) = gm_u32(R(30) + 2464);
    R(3) = R(30);
    R(4) = 1;
    R(5) = 0;
    R(6) = R(0) & 0xFFu;
    BL(0x80A53FA8u, hle_fn_3_B11F0);
}

/* 0x80A53FC0: (by use) calls fn_80168400, fn_80168480, fn_8023D300, fn_801685E0, fn_8023D460, fn_80168880 .. */
static void kpn_f3FC0(GM_CTX) {
    I2_FN(0x80A53FC0u);
    gptr sp = gm_frame_sp;
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(30, R(6));
    R(3) = R(3) + 1668;
    BL(0x80A53FECu, hle_fn_80168400);
    gm_set_u32(sp + 24, R(3));
    NV_R(31, 0);
    for (;;) {                                  /* (entered at its test) */
        R(3) = sp + 24;
        BL(0x80A54094u, hle_GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv);
        cr_cmp_u(ctx, 0, R(31), R(3));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        R(4) = R(31);
        R(3) = R(27) + 1668;
        BL(0x80A54004u, hle_fn_80168480);
        R(0) = gm_u32(R(3) + 60);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(3) + R(0);
        } else {
            R(3) = 0;
        }
        R(0) = R(3) + 32;
        gm_set_u32(sp + 20, R(0));
        R(4) = R(28);
        R(3) = sp + 20;
        R(5) = sp + 16;
        BL(0x80A54034u, hle_fn_8023D300);
        gm_set_u8(sp + 19, R(30));
        R(4) = R(31);
        R(5) = R(28);
        R(3) = R(27) + 1668;
        R(0) = gm_u32(sp + 16);
        R(6) = sp + 12;
        gm_set_u32(sp + 12, R(0));
        R(7) = 0;
        BL(0x80A54058u, hle_fn_801685E0);
        R(4) = R(29);
        R(3) = sp + 20;
        R(5) = sp + 16;
        BL(0x80A54068u, hle_fn_8023D460);
        R(0) = gm_u32(sp + 16);
        R(4) = R(31);
        gm_set_u32(sp + 8, R(0));
        R(5) = R(29);
        R(3) = R(27) + 1668;
        R(6) = sp + 8;
        R(7) = 0;
        BL(0x80A54088u, hle_fn_80168880);
        NV_R(31, R(31) + 1);
    }
    R(11) = sp + 64;
}

/* 0x80A540C0: (by use) calls GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii, setEntryByte34__Q23m3d8anmClrFUci ..; 1 virtual / pointer call */
static void kpn_f40C0(GM_CTX) {
    I2_FN(0x80A540C0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80AF0000u;
    R(4) = 0x80AD0000u;
    R(5) = KPN_DATA_78E0;
    NV_R(24, R(3));
    R(4) = KPN_RO_27F0;
    NV_R(26, R(3) + 1412);
    NV_R(28, KPN_DATA_78E4);
    NV_R(25, 1);
    NV_R(27, KPN_RO_27F4);
    NV_R(30, 0x80AF0000u);
    NV_R(31, 0x80AD0000u);
    for (;;) {
        R(4) = gm_u32(R(28) - 4);
        R(3) = R(24) + 1344;
        BL(0x80A5410Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 16, R(3));
        NV_R(29, R(3));
        R(6) = gm_u32(R(27) - 4);
        R(3) = R(26);
        R(4) = sp + 16;
        R(5) = R(24) + 1316;
        R(7) = 1;
        R(8) = 0;
        BL(0x80A54130u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
        R(3) = R(26);
        BL(0x80A54138u, hle_sub_80064BD0);
        cr_cmp_s(ctx, 0, (int32_t)R(25), 1);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(24) + 1344;
            R(4) = KPN_DATA_78F0;
            BL(0x80A5414Cu, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 8, R(3));
            R(3) = R(24) + 1896;
            R(4) = sp + 12;
            R(5) = sp + 8;
            gm_set_u32(sp + 12, R(29));
            R(6) = R(24) + 1316;
            R(7) = 0;
            R(8) = 1;
            BL(0x80A54170u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
            R(12) = gm_u32(R(26) + 0);
            R(3) = R(26);
            R(4) = R(24) + 1896;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A54188u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(24) + 1896;
            R(4) = 3;
            R(5) = 0;
            BL(0x80A54198u, hle_setEntryByte34__Q23m3d8anmClrFUci);
            R(3) = R(24) + 1896;
            R(4) = 0;
            BL(0x80A541A4u, getEntryField28__Q23m3d8anmClrFv_80166360);
            R(3) = R(24) + 1896;
            R(4) = 0;
            BL(0x80A541B0u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
            LFS(1, KPN_RO_27D0);
            R(3) = R(24) + 1896;
            R(4) = 0;
            BL(0x80A541C0u, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
        }
        NV_R(25, R(25) + 1);
        NV_R(27, R(27) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(25), 5);
        NV_R(26, R(26) + 64);
        NV_R(28, R(28) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 64;
}

/* 0x80A541F0: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; 1 call to the row's own; 2 virtual / pointer calls */
static void kpn_f41F0(GM_CTX) {
    I2_FN(0x80A541F0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, KPN_PROFILE);
    NV_R(28, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80A54234u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = KPN_DATA_78FC;
    R(3) = gm_u32(D_8042A038);
    R(4) = KPN_DATA_7910;
    R(3) = R(3) + 4;
    BL(0x80A5424Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1344, R(3));
    R(3) = R(28) + 1344;
    R(4) = KPN_DATA_7910;
    BL(0x80A5425Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 40, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1348;
    R(4) = sp + 40;
    R(5) = R(28) + 1316;
    R(6) = 296;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A54280u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1348;
    BL(0x80A54288u, hle_sub_80064BD0);
    R(3) = R(28);
    BL(0x80A54290u, hle_fn_3_B12F0);
    R(3) = R(28) + 1344;
    R(4) = KPN_DATA_791C;
    BL(0x80A5429Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 32, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 1796;
    R(4) = sp + 36;
    gm_set_u32(sp + 36, R(31));
    R(5) = sp + 32;
    R(6) = R(28) + 1316;
    R(7) = 0;
    BL(0x80A542C0u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 44, R(30));
    R(3) = R(28) + 1796;
    R(4) = R(28) + 1348;
    R(5) = sp + 44;
    R(6) = 0;
    BL(0x80A542D8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80AD0000u;
    R(3) = R(28) + 1348;
    LFS(1, KPN_RO_27D0);
    R(4) = R(28) + 1796;
    BL(0x80A542ECu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(28) + 1344;
    R(4) = KPN_DATA_78F0;
    BL(0x80A542F8u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    R(3) = R(28) + 1852;
    R(4) = sp + 28;
    R(5) = sp + 24;
    gm_set_u32(sp + 28, R(31));
    R(6) = R(28) + 1316;
    R(7) = 0;
    R(8) = 1;
    BL(0x80A5431Cu, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    R(12) = gm_u32(R(28) + 1348);
    R(3) = R(28) + 1348;
    R(4) = R(28) + 1852;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A54334u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(28) + 1852;
    R(4) = 1;
    R(5) = 0;
    BL(0x80A54344u, hle_setEntryByte34__Q23m3d8anmClrFUci);
    NV_R(30, 0x80AD0000u);
    R(3) = R(28) + 1852;
    LFS(1, KPN_RO_27C4);
    R(4) = 0;
    BL(0x80A54358u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
    R(0) = gm_u32(R(28) + 2440);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(28) + 1344;
        R(4) = KPN_DATA_7924;
        BL(0x80A54370u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 20, R(3));
        NV_R(31, R(3));
        R(3) = R(28) + 1732;
        R(4) = sp + 20;
        R(5) = R(28) + 1316;
        R(6) = 296;
        R(7) = 1;
        R(8) = 0;
        BL(0x80A54394u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
        R(3) = R(28) + 1344;
        R(4) = KPN_DATA_7924;
        BL(0x80A543A0u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 12, R(3));
        R(3) = R(28) + 1940;
        R(4) = sp + 16;
        R(5) = sp + 12;
        gm_set_u32(sp + 16, R(31));
        R(6) = R(28) + 1316;
        R(7) = 0;
        R(8) = 1;
        BL(0x80A543C4u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
        R(12) = gm_u32(R(28) + 1732);
        R(3) = R(28) + 1732;
        R(4) = R(28) + 1940;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A543DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(28) + 1940;
        R(4) = 1;
        R(5) = 0;
        BL(0x80A543ECu, hle_setEntryByte34__Q23m3d8anmClrFUci);
        LFS(1, KPN_RO_27C4);
        R(3) = R(28) + 1940;
        R(4) = 0;
        BL(0x80A543FCu, hle_setFrameForEntry__Q23m3d8anmClrFfi);
        R(3) = R(28) + 1344;
        R(4) = KPN_DATA_7938;
        BL(0x80A54408u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(28) + 1668;
        R(4) = sp + 8;
        R(5) = R(28) + 1316;
        R(6) = 288;
        R(7) = 1;
        R(8) = 0;
        BL(0x80A54428u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
        R(3) = R(28) + 1668;
        R(4) = -1;
        R(5) = 136;
        BL(0x80A54438u, hle_fn_8016A2A0);
    }
    R(3) = R(28) + 1316;
    BL(0x80A54440u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A54460: (by use) calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf */
static void kpn_f4460(GM_CTX) {
    I2_FN(0x80A54460u);
    gptr sp = gm_frame_sp;
    R(5) = KPN_DATA_7970;
    FU(31) = FU(1);
    NV_R(31, rotl32(R(4), 2) & 0xFFFFFFFCu);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = R(3) + 1344;
    R(4) = gm_u32(R(5) + R(31));
    BL(0x80A544A4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    R(4) = 0x80AD0000u;
    gm_set_u32(sp + 8, R(3));
    R(4) = KPN_RO_2800;
    R(3) = R(29) + 1796;
    R(6) = gm_u32(R(4) + R(31));
    R(4) = R(29) + 1348;
    R(5) = sp + 8;
    BL(0x80A544C4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FU(1) = FU(31);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1796;
    BL(0x80A544D4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80AD0000u;
    R(3) = R(29) + 1796;
    LFS(1, KPN_RO_27D0);
    BL(0x80A544E4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    gm_set_u32(R(29) + 2444, R(30));
}

/* 0x80A54510: (by use) calls fn_80078470 */
static void kpn_f4510(GM_CTX) {
    R(4) = gm_u32(R(3) + 2436);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 2436, R(0));
    }
    R(0) = gm_u32(R(3) + 2436);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) return;
    R(0) = gm_u8(R(3) + 840);
    R(4) = 0x80AD0000u;
    R(6) = 64;
    LFS(1, R(3) + 2180);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = KPN_RO_2810;
    LFS(0, R(4) + R(0));
    R(5) = 0x80430000u;
    gm_set_u32(R(3) + 2436, R(6));
    R(4) = 1;
    FS(1, F(1) + F(0));
    LFS(2, R(3) + 2184);
    R(3) = gm_u32(D_80429DD0);
    R(5) = 1;
    fn_80078470(ctx, base); return;
}

/* 0x80A5456C: (by use) no calls */
static void kpn_f456C(GM_CTX) {
}

/* 0x80A54570: (by use) no calls */
static void kpn_f4570(GM_CTX) {
    GM_FN(0x80A54570u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    R(7) = 0x80AD0000u;
    R(5) = 0x80AD0000u;
    R(4) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
    gm_set_u32(sp + 8, R(0));
    R(6) = R(4) ^ 0x80000000u;
    { uint32_t ea_ = KPN_RO_2820; FU(4) = ld64(base, ea_); }
    gm_set_u32(sp + 12, R(6));
    R(4) = 0x80AD0000u;
    LFS(2, KPN_RO_2818);
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    gm_set_u32(sp + 20, R(6));
    FS(3, F(0) - F(4));
    LFS(0, KPN_RO_281C);
    gm_set_u32(sp + 16, R(0));
    { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
    FS(2, F(2) * F(3));
    FS(1, F(1) - F(4));
    FU(2) = FU(2) ^ 0x8000000000000000ull;
    FS(0, F(0) * F(1));
    STFS(R(3) + 356, 2);
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    STFS(R(3) + 2012, 0);
}

/* 0x80A545E0: (by use) calls SinFIdx__Q24nw4r4mathFf, CosFIdx__Q24nw4r4mathFf */
static void kpn_f45E0(GM_CTX) {
    I2_FN(0x80A545E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, KPN_RO_2730);
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 840);
    R(4) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(0) = R(4) - 16384;
    NV_R(30, (uint32_t)(int16_t)R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = (uint32_t)-(int32_t)R(30);
        NV_R(30, (uint32_t)(int16_t)R(0));
    }
    gm_set_u16(sp + 14, R(30));
    R(3) = sp + 14;
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, KPN_RO_2828);
    FS(1, F(0) * F(1));
    BL(0x80A54644u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(0, KPN_RO_27C0);
    R(3) = sp + 12;
    gm_set_u16(sp + 12, R(30));
    FS(31, F(0) * F(1));
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, KPN_RO_2828);
    FS(1, F(0) * F(1));
    BL(0x80A54664u, hle_CosFIdx__Q24nw4r4mathFf);
    LFS(0, KPN_RO_27C0);
    R(3) = sp + 10;
    STFS(R(29) + 356, 31);
    FS(0, F(0) * F(1));
    STFS(R(29) + 360, 0);
    gm_set_u16(sp + 10, R(30));
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, KPN_RO_2828);
    FS(1, F(0) * F(1));
    BL(0x80A5468Cu, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(0, KPN_RO_27CC);
    R(3) = sp + 8;
    gm_set_u16(sp + 8, R(30));
    FS(31, F(0) * F(1));
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, KPN_RO_2828);
    FS(1, F(0) * F(1));
    BL(0x80A546ACu, hle_CosFIdx__Q24nw4r4mathFf);
    LFS(0, KPN_RO_27CC);
    STFS(R(29) + 2012, 31);
    FS(0, F(0) * F(1));
    STFS(R(29) + 2016, 0);
}

/* 0x80A546E0: (by use) calls removeFromList */
static void kpn_f46E0(GM_CTX) {
    R(3) = R(3) + 1984;
    hle_removeFromList__13ActivePhysicsFv(ctx, base); return;
}

/* 0x80A546F0: (by use) calls fn_80097B30 */
static void kpn_f46F0(GM_CTX) {
    I2_FN(0x80A546F0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 2458);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80AD0000u;
        R(5) = 0x80AD0000u;
        R(4) = KPN_RO_2754;
        R(5) = KPN_RO_2758;
        BL(0x80A54724u, hle_fn_80097B30);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u8(R(31) + 2458, R(0));
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80A54760: (by use) no calls */
static void kpn_f4760(GM_CTX) {
    GM_FN(0x80A54760u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    LFS(3, R(4) + AC_POS_Z);
    LFS(6, R(4) + 216);
    LFS(4, R(4) + AC_POS_Y);
    LFS(7, R(4) + 212);
    FS(9, F(3) + F(6));
    LFS(5, R(4) + AC_POS_X);
    LFS(8, R(4) + 208);
    FS(10, F(4) + F(7));
    LFS(2, R(3) + AC_POS_Z);
    FS(11, F(5) + F(8));
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS_X);
    FS(2, F(9) - F(2));
    FS(1, F(10) - F(1));
    STFS(sp + 44, 5);
    FS(0, F(11) - F(0));
    STFS(sp + 48, 4);
    STFS(sp + 52, 3);
    STFS(sp + 32, 8);
    STFS(sp + 36, 7);
    STFS(sp + 40, 6);
    STFS(sp + 8, 11);
    STFS(sp + 12, 10);
    STFS(sp + 16, 9);
    STFS(sp + 20, 0);
    STFS(sp + 24, 1);
    STFS(sp + 28, 2);
    STFS(R(5) + 0, 0);
    STFS(R(5) + 4, 1);
    STFS(R(5) + 8, 2);
}

/* 0x80A547F0: (by use) calls CalculateDistanceFromActorsNextPosToFurthestPlayer, testFlag, fn_801611C0; 1 call to the row's own; 1 virtual / pointer call */
static void kpn_f47F0(GM_CTX) {
    I2_FN(0x80A547F0u);
    gptr sp = gm_frame_sp;
    int skip_80A548F0 = 0;
    R(4) = sp + 8;
    NV_R(31, R(3));
    BL(0x80A54810u, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        R(4) = 58;
        BL(0x80A5482Cu, hle_testFlag__10daPlBase_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
        } else {
            R(3) = R(31);
            R(4) = R(30);
            R(5) = sp + 16;
            BL(0x80A5484Cu, hle_fn_3_B1990);
            LFS(1, sp + 16);
            LFS(0, sp + 20);
            FU(1) = FU(1) & ~0x8000000000000000ull;
            FU(2) = FU(0) ^ 0x8000000000000000ull;
            F(1) = frsp(F(1));
            BL(0x80A54864u, hle_fn_801611C0);
            R(4) = 0x80AF0000u;
            R(5) = 0x43300000u;
            R(6) = (uint32_t)gm_s16(KPN_DATA_7898);
            R(7) = 0x80AD0000u;
            R(4) = 0x80AD0000u;
            R(0) = gm_u8(R(31) + 840);
            R(6) = R(6) ^ 0x80000000u;
            gm_set_u32(sp + 36, R(6));
            { uint32_t ea_ = KPN_RO_2820; FU(2) = ld64(base, ea_); }
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            gm_set_u32(sp + 32, R(5));
            R(3) = R(3) - 16384;
            LFS(0, KPN_RO_282C);
            R(4) = (uint32_t)(int16_t)R(3);
            { uint32_t ea_ = sp + 32; FU(1) = ld64(base, ea_); }
            FS(1, F(1) - F(2));
            FS(0, F(0) * F(1));
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 40; st64(base, ea_, FU(0)); }
            R(0) = gm_u32(sp + 44);
            if (!CR_BIT(ctx, 2)) {
                R(3) = 0x80AD0000u;
                LFS(1, sp + 16);
                LFS(0, KPN_RO_27C4);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (!CR_BIT(ctx, 1)) skip_80A548F0 = 1;
                if (!skip_80A548F0) {
                    R(3) = 0;
                    return;
                }
            }
            if (!skip_80A548F0) {
                R(3) = 0x80AD0000u;
                LFS(1, sp + 16);
                LFS(0, KPN_RO_27C4);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 0)) {
                    R(3) = 0;
                    return;
                }
            }
            LFS(1, sp + 16);
            R(3) = 0x80AF0000u;
            LFS(0, KPN_DATA_788C);
            FU(1) = FU(1) & ~0x8000000000000000ull;
            F(1) = frsp(F(1));
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(3) = (uint32_t)(int16_t)R(0);
                R(0) = (uint32_t)-(int32_t)R(3);
                cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(0));
                if (!CR_BIT(ctx, 0)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(3));
                    if (!CR_BIT(ctx, 1)) {
                        LFS(0, sp + 16);
                        R(3) = R(30);
                        STFS(R(31) + 2228, 0);
                        LFS(0, sp + 20);
                        STFS(R(31) + 2232, 0);
                        LFS(0, sp + 24);
                        STFS(R(31) + 2236, 0);
                        R(12) = gm_u32(R(30) + FB_VTABLE);
                        R(12) = gm_u32(R(12) + 108);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80A54954u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(0) = gm_u8(R(3) + 0);
                        R(3) = 1;
                        gm_set_u8(R(31) + 2460, R(0));
                        return;
                    }
                }
            }
            R(3) = 0;
        }
    }
}

/* 0x80A54980: (by use) no calls */
static void kpn_f4980(GM_CTX) {
    R(5) = 0x80430000u;
    R(4) = 0x80AD0000u;
    R(5) = gm_u32(D_80429DD0);
    LFS(0, KPN_RO_27BC);
    R(4) = R(5) + 0x90000u;
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(4) - 316);
    FS(0, F(2) - F(0));
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        STFS(R(3) + AC_POS_Y, 0);
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x80A549C0: (by use) calls getPlayer, testFlag; 1 call to the row's own */
static void kpn_f49C0(GM_CTX) {
    I2_FN(0x80A549C0u);
    NV_R(31, R(3));
    BL(0x80A549D8u, hle_fn_3_B1BB0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = -1;
        gm_set_u8(R(31) + 2460, R(0));
        R(3) = 0;
    } else {
        R(0) = gm_u8(R(31) + 2460);
        R(3) = (uint32_t)(int8_t)R(0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), -1);
        if (!CR_BIT(ctx, 2)) {
            BL(0x80A54A04u, hle_getPlayer__9daPyMng_cFi);
            R(4) = 58;
            BL(0x80A54A0Cu, hle_testFlag__10daPlBase_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = 1;
                return;
            }
            R(0) = -1;
            gm_set_u8(R(31) + 2460, R(0));
        }
        R(3) = 0;
    }
}

/* 0x80A54A40: (by use) calls fn_801611C0, SmoothRotation */
static void kpn_f4A40(GM_CTX) {
    I2_FN(0x80A54A40u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 840);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(4) + 4);
        LFS(1, R(4) + 0);
        FU(2) = FU(0) ^ 0x8000000000000000ull;
        BL(0x80A54A78u, hle_fn_801611C0);
        R(0) = R(3) + 16384;
        R(4) = (uint32_t)(int16_t)R(0);
    } else {
        LFS(1, R(4) + 0);
        LFS(2, R(4) + 4);
        BL(0x80A54A90u, hle_fn_801611C0);
        R(0) = R(3) - 16384;
        R(4) = (uint32_t)(int16_t)R(0);
    }
    R(0) = (uint32_t)gm_s16(R(30) + AC_ANGLE_X);
    R(5) = R(31);
    gm_set_u16(sp + 8, R(0));
    R(3) = sp + 8;
    BL(0x80A54AACu, hle_SmoothRotation__FPsss);
    R(0) = (uint32_t)(int16_t)gm_u16(sp + 8);
    gm_set_u16(R(30) + AC_ANGLE_X, R(0));
}

/* 0x80A54AD0: (by use) 1 virtual / pointer call */
static void kpn_f4AD0(GM_CTX) {
    { uint32_t ea_ = R(3) + 1348; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A54AE0: (by use) calls cvtSndObjctPos, startSound, createEffect; 1 virtual / pointer call */
static void kpn_f4AE0(GM_CTX) {
    I2_FN(0x80A54AE0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(0) = 1;
    NV_R(30, R(3));
    gm_set_u8(R(3) + 2459, R(0));
    R(3) = sp + 8;
    NV_R(31, gm_u32(D_80429D5C));
    R(4) = R(30) + 172;
    BL(0x80A54B14u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 521;
    R(6) = 0;
    BL(0x80A54B28u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(3) = 0x80AF0000u;
    R(5) = R(30) + 2216;
    R(3) = KPN_DATA_797C;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x80A54B44u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = 0x80AF0000u;
    R(5) = R(30) + 2216;
    R(3) = KPN_DATA_7990;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x80A54B60u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(4) = 0x80B20000u;
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = KPN_BSS_8070;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A54B7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A54BA0: (by use) calls SomeStrangeModification; 1 call to the row's own */
static void kpn_f4BA0(GM_CTX) {
    I2_FN(0x80A54BA0u);
    NV_R(31, R(3));
    BL(0x80A54BB8u, hle_SomeStrangeModification);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80A54BC8u, hle_fn_3_B1D10);
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x80A54BF0: (by use) no calls */
static void kpn_f4BF0(GM_CTX) {
    R(5) = (uint32_t)((int32_t)R(4) * 12);
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(0);
    R(5) = R(3) + R(5);
    LFS(1, R(4) + 2404);
    LFS(2, R(5) + 2300);
    cr_fcmp(ctx, 0, F(2), F(1));
    if (CR_BIT(ctx, 0)) {
        LFS(0, R(3) + 2396);
        FS(2, F(2) + F(0));
        cr_fcmp(ctx, 0, F(2), F(1));
        if (CR_BIT(ctx, 1)) {
            FU(2) = FU(1);
        }
    } else {
        if (CR_BIT(ctx, 1)) {
            LFS(0, R(3) + 2396);
            FS(2, F(2) - F(0));
            cr_fcmp(ctx, 0, F(2), F(1));
            if (CR_BIT(ctx, 0)) {
                FU(2) = FU(1);
            }
        }
    }
    STFS(R(5) + 2300, 2);
}

/* 0x80A54C50: (by use) no calls */
static void kpn_f4C50(GM_CTX) {
    R(0) = (uint32_t)((int32_t)R(4) * 12);
    LFS(2, R(3) + 2400);
    LFS(0, R(3) + 2424);
    R(3) = R(3) + R(0);
    LFS(1, R(3) + 2304);
    FS(1, F(2) + F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        FU(1) = FU(0);
    }
    STFS(R(3) + 2304, 1);
}

/* 0x80A54C80: (by use) no calls */
static void kpn_f4C80(GM_CTX) {
    R(0) = gm_u32(R(3) + 2448);
    R(5) = 0;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
        R(0) = R(4) + 212;
        gm_set_u16(R(3) + AC_ANGLE_Z, R(0));
        R(0) = (uint32_t)(int16_t)R(0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 6370);
        if (!CR_BIT(ctx, 0)) {
            R(4) = 6370;
            R(0) = 1;
            gm_set_u16(R(3) + AC_ANGLE_Z, R(4));
            R(5) = 1;
            gm_set_u32(R(3) + 2448, R(0));
        }
    } else {
        R(4) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
        R(0) = R(4) - 212;
        gm_set_u16(R(3) + AC_ANGLE_Z, R(0));
        R(0) = (uint32_t)(int16_t)R(0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), -6370);
        if (!CR_BIT(ctx, 1)) {
            R(4) = -6370;
            R(0) = 0;
            gm_set_u16(R(3) + AC_ANGLE_Z, R(4));
            R(5) = 1;
            gm_set_u32(R(3) + 2448, R(0));
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    if (CR_BIT(ctx, 2)) return;
    R(4) = gm_u8(R(3) + 2461);
    R(0) = R(4) + 1;
    R(0) = R(0) & 0x3u;
    gm_set_u8(R(3) + 2461, R(0));
}

/* 0x80A54D10: initializeState_Swim (daEnKopone_c::StateID_Swim) */
static void kpn_initializeState_Swim(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 2458, R(0));
}

/* 0x80A54D20: finalizeState_Swim (daEnKopone_c::StateID_Swim) */
static void kpn_finalizeState_Swim(GM_CTX) {
}

/* 0x80A54D30: executeState_Swim (daEnKopone_c::StateID_Swim) */
static void kpn_executeState_Swim(GM_CTX) {
    I2_FN(0x80A54D30u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80A54D48u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x80A54D50u, hle_fn_3_B1DD0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = (uint32_t)gm_s16(R(31) + AC_ANGLE_X);
        R(3) = sp + 8;
        gm_set_u16(sp + 8, R(0));
        R(4) = 0;
        R(5) = 512;
        BL(0x80A54D70u, hle_SmoothRotation__FPsss);
        R(0) = gm_u8(R(31) + 840);
        LFS(2, R(31) + 2192);
        LFS(1, R(31) + 2428);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        R(0) = (uint32_t)(int16_t)gm_u16(sp + 8);
        LFS(0, R(31) + 2432);
        FS(1, F(2) + F(1));
        gm_set_u16(R(31) + AC_ANGLE_X, R(0));
        FS(2, F(2) + F(0));
        if (!CR_BIT(ctx, 2)) {
            LFS(0, R(31) + AC_POS_X);
            cr_fcmp(ctx, 0, F(0), F(1));
            if (CR_BIT(ctx, 0)) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(4) = 0x80B10000u;
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = KPN_BSS_7F70;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A54DC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        } else {
            LFS(0, R(31) + AC_POS_X);
            cr_fcmp(ctx, 0, F(0), F(2));
            if (CR_BIT(ctx, 1)) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(4) = 0x80B10000u;
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = KPN_BSS_7F70;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A54DECu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A54E00u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = KPN_BSS_7F70;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A54E18u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x80A54E30u, hle_fn_3_B1A20);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(4) = 0x80B10000u;
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = KPN_BSS_7FB0;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A54E54u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
        R(3) = R(31);
        BL(0x80A54E5Cu, hle_fn_3_B1D00);
        R(3) = R(31);
        BL(0x80A54E64u, hle_fn_3_B1740);
    }
}

/* 0x80A54E80: initializeState_Turn (daEnKopone_c::StateID_Turn) */
static void kpn_initializeState_Turn(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(4) = 1;
    gm_set_u8(R(3) + 2458, R(4));
    R(0) = R(0) ^ 0x1u;
    gm_set_u8(R(3) + 840, R(0));
}

/* 0x80A54EA0: finalizeState_Turn (daEnKopone_c::StateID_Turn) */
static void kpn_finalizeState_Turn(GM_CTX) {
}

/* 0x80A54EB0: executeState_Turn (daEnKopone_c::StateID_Turn) */
static void kpn_executeState_Turn(GM_CTX) {
    I2_FN(0x80A54EB0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80A54EC8u, hle_fn_3_B1920);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B10000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = KPN_BSS_7F30;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A54EECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Y);
    R(3) = sp + 8;
    gm_set_u16(sp + 8, R(0));
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    R(3) = 0x80AD0000u;
    LFS(0, KPN_RO_2828);
    FS(1, F(0) * F(1));
    BL(0x80A54F0Cu, hle_SinFIdx__Q24nw4r4mathFf);
    R(4) = 0x80AF0000u;
    R(3) = R(31);
    LFS(0, KPN_DATA_7880);
    FS(0, F(0) * F(1));
    STFS(R(31) + AC_SPEED_X, 0);
    BL(0x80A54F24u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x80A54F2Cu, hle_fn_3_B1DD0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80A54F3Cu, hle_fn_3_B17A0);
        R(3) = R(31);
        BL(0x80A54F44u, hle_fn_3_B1D00);
        R(3) = R(31);
        BL(0x80A54F4Cu, hle_fn_3_B1740);
    }
}

/* 0x80A54F60: initializeState_Attack_wait (daEnKopone_c::StateID_Attack_wait) */
static void kpn_initializeState_Attack_wait(GM_CTX) {
    I2_FN(0x80A54F60u);
    R(4) = 0x80AD0000u;
    LFS(1, KPN_RO_27D0);
    R(4) = 1;
    NV_R(31, R(3));
    BL(0x80A54F84u, hle_fn_3_B1690);
    R(0) = 40;
    gm_set_u16(R(31) + 2456, R(0));
}

/* 0x80A54FA0: finalizeState_Attack_wait (daEnKopone_c::StateID_Attack_wait) */
static void kpn_finalizeState_Attack_wait(GM_CTX) {
}

/* 0x80A54FB0: executeState_Attack_wait (daEnKopone_c::StateID_Attack_wait) */
static void kpn_executeState_Attack_wait(GM_CTX) {
    I2_FN(0x80A54FB0u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(4) = gm_u16(R(3) + 2456);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u16(R(3) + 2456, R(0));
    }
    R(3) = R(29);
    BL(0x80A54FE8u, hle_fn_3_B1A20);
    R(3) = 0x80430000u;
    NV_R(31, gm_u32(R(29) + 0));
    NV_R(30, gm_u32(D_80429D5C));
    R(3) = sp + 8;
    R(4) = R(29) + 172;
    BL(0x80A55000u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = R(31);
    R(6) = sp + 8;
    R(4) = 519;
    R(7) = 0;
    BL(0x80A55018u, fn_80198660);
    R(4) = 0x80AF0000u;
    R(3) = R(29);
    R(5) = (uint32_t)gm_s16(KPN_DATA_789A);
    R(4) = R(29) + 2228;
    BL(0x80A5502Cu, hle_fn_3_B1C70);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(29) + 2456);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(4) = 0x80B10000u;
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 212);
            R(4) = KPN_BSS_7FF0;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A5505Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = R(29);
    BL(0x80A55064u, hle_fn_3_B1810);
    R(12) = gm_u32(R(29) + 1852);
    R(3) = R(29) + 1852;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A55078u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(29) + 2440);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + 1940);
        R(3) = R(29) + 1940;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A55098u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(29);
    BL(0x80A550A0u, hle_fn_3_B1D00);
    R(3) = R(29);
    BL(0x80A550A8u, hle_fn_3_B1740);
}

/* 0x80A550D0: initializeState_Attack_swim (daEnKopone_c::StateID_Attack_swim) */
static void kpn_initializeState_Attack_swim(GM_CTX) {
    I2_FN(0x80A550D0u);
    R(4) = 0x80AD0000u;
    LFS(1, KPN_RO_27D0);
    R(4) = 2;
    NV_R(31, R(3));
    BL(0x80A550F4u, hle_fn_3_B1690);
    R(4) = 0x80AF0000u;
    R(3) = 1;
    LFS(0, KPN_DATA_7884);
    R(0) = 10;
    STFS(R(31) + 2392, 0);
    gm_set_u32(R(31) + 2452, R(3));
    gm_set_u16(R(31) + 2456, R(0));
}

/* 0x80A55130: finalizeState_Attack_swim (daEnKopone_c::StateID_Attack_swim) */
static void kpn_finalizeState_Attack_swim(GM_CTX) {
}

/* 0x80A55140: executeState_Attack_swim (daEnKopone_c::StateID_Attack_swim) */
static void kpn_executeState_Attack_swim(GM_CTX) {
    I2_FN(0x80A55140u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(4) = gm_u16(R(3) + 2456);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u16(R(3) + 2456, R(0));
    }
    R(0) = gm_u16(R(3) + 2456);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(29);
        BL(0x80A55184u, hle_fn_3_B1BF0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 212);
            R(4) = KPN_BSS_8030;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A551A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    R(4) = 0x80AD0000u;
    LFS(1, R(29) + 2232);
    LFS(2, R(29) + 2228);
    R(3) = sp + 16;
    LFS(0, KPN_RO_27C4);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    BL(0x80A551D0u, hle_fn_80170A00);
    R(3) = 0x80AF0000u;
    LFS(1, R(29) + 2392);
    LFS(0, KPN_DATA_7890);
    R(3) = 0x80AF0000u;
    FS(1, F(1) - F(0));
    STFS(R(29) + 2392, 1);
    LFS(0, KPN_DATA_7888);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        STFS(R(29) + 2392, 0);
    }
    LFS(4, R(29) + 2392);
    R(4) = 0x80AD0000u;
    LFS(2, sp + 16);
    R(3) = R(29);
    LFS(1, sp + 24);
    FS(3, F(2) * F(4));
    LFS(0, sp + 20);
    FS(1, F(1) * F(4));
    FS(2, F(0) * F(4));
    STFS(sp + 16, 3);
    LFS(0, KPN_RO_27C4);
    STFS(sp + 20, 2);
    STFS(sp + 24, 1);
    STFS(R(29) + AC_SPEED_X, 3);
    STFS(R(29) + AC_SPEED_Y, 2);
    STFS(R(29) + AC_SPEED_Z, 0);
    BL(0x80A55240u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(29);
    BL(0x80A55248u, hle_fn_3_B1DD0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(29) + 2456);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(29);
            BL(0x80A55264u, hle_fn_3_B1BB0);
        }
        R(3) = 0x80430000u;
        NV_R(31, gm_u32(R(29) + 0));
        NV_R(30, gm_u32(D_80429D5C));
        R(3) = sp + 8;
        R(4) = R(29) + 172;
        BL(0x80A5527Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(30);
        R(5) = R(31);
        R(6) = sp + 8;
        R(4) = 520;
        R(7) = 0;
        BL(0x80A55294u, fn_80198660);
        R(3) = R(29);
        BL(0x80A5529Cu, hle_fn_3_B1EB0);
        R(12) = gm_u32(R(29) + 1852);
        R(3) = R(29) + 1852;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A552B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u32(R(29) + 2440);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(29) + 1940);
            R(3) = R(29) + 1940;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A552D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = R(29);
        BL(0x80A552D8u, hle_fn_3_B1D00);
        R(3) = R(29);
        BL(0x80A552E0u, hle_fn_3_B1740);
    }
}

/* 0x80A55300: initializeState_AttackRevivalWait (daEnKopone_c::StateID_AttackRevivalWait) */
static void kpn_initializeState_AttackRevivalWait(GM_CTX) {
    I2_FN(0x80A55300u);
    R(4) = 3;
    R(5) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + 1852;
    BL(0x80A55324u, hle_setEntryByte34__Q23m3d8anmClrFUci);
    R(0) = gm_u32(R(31) + 2440);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31) + 1940;
        R(4) = 3;
        R(5) = 0;
        BL(0x80A55340u, hle_setEntryByte34__Q23m3d8anmClrFUci);
    }
    R(4) = 0x80AD0000u;
    R(3) = R(31);
    LFS(1, KPN_RO_27D0);
    R(4) = 1;
    BL(0x80A55354u, hle_fn_3_B1690);
    R(0) = 0;
    gm_set_u16(R(31) + AC_ANGLE_Z, R(0));
}

/* 0x80A55370: finalizeState_AttackRevivalWait (daEnKopone_c::StateID_AttackRevivalWait) */
static void kpn_finalizeState_AttackRevivalWait(GM_CTX) {
}

/* 0x80A55380: executeState_AttackRevivalWait (daEnKopone_c::StateID_AttackRevivalWait) */
static void kpn_executeState_AttackRevivalWait(GM_CTX) {
    I2_FN(0x80A55380u);
    gptr sp = gm_frame_sp;
    NV_R(31, KPN_RO_2730);
    NV_R(30, 0);
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 2440);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        { uint32_t ea_ = R(3) + 1940; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A553C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(29) + 1852);
    R(3) = R(29) + 1852;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A553D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 1852;
    R(4) = 0;
    BL(0x80A553E4u, hle_isEntryAnimationDone__Q23m3d8anmClrFv);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        NV_R(30, 1);
    }
    R(3) = R(29);
    BL(0x80A553F8u, hle_fn_3_B1D00);
    R(0) = gm_u8(R(29) + 840);
    R(5) = 0x80AF0000u;
    LFS(0, KPN_RO_27C4);
    R(3) = KPN_RO_2830;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    STFS(sp + 12, 0);
    LFS(1, R(3) + R(0));
    R(3) = R(29);
    STFS(sp + 8, 1);
    R(4) = sp + 8;
    R(5) = (uint32_t)gm_s16(KPN_DATA_789A);
    STFS(sp + 16, 0);
    BL(0x80A5542Cu, hle_fn_3_B1C70);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        NV_R(30, R(30) + 1);
    }
    R(3) = R(29);
    BL(0x80A55440u, hle_fn_3_B1810);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 2);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(29) + 840);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = 0x80AF0000u;
            LFS(0, KPN_DATA_7880);
            FU(0) = FU(0) ^ 0x8000000000000000ull;
            STFS(R(29) + AC_SPEED_X, 0);
        } else {
            R(3) = 0x80AF0000u;
            LFS(0, KPN_DATA_7880);
            STFS(R(29) + AC_SPEED_X, 0);
        }
        LFS(4, R(29) + AC_SPEED_X);
        R(3) = R(29) + 1852;
        LFS(3, KPN_RO_27C4);
        R(4) = 1;
        LFS(2, R(29) + AC_POS_X);
        R(5) = 0;
        LFS(1, R(29) + AC_POS_Y);
        LFS(0, R(29) + AC_POS_Z);
        STFS(R(29) + 244, 4);
        STFS(R(29) + AC_SPEED_Y, 3);
        STFS(R(29) + 2192, 2);
        STFS(R(29) + 2196, 1);
        STFS(R(29) + 2200, 0);
        BL(0x80A554ACu, hle_setEntryByte34__Q23m3d8anmClrFUci);
        R(0) = gm_u32(R(29) + 2440);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(29) + 1940;
            R(4) = 1;
            R(5) = 0;
            BL(0x80A554C8u, hle_setEntryByte34__Q23m3d8anmClrFUci);
        }
        LFS(1, KPN_RO_27C8);
        R(3) = R(29);
        R(4) = 0;
        BL(0x80A554D8u, hle_fn_3_B1690);
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(4) = 0x80B10000u;
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 212);
        R(4) = KPN_BSS_7F30;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A554F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(29);
    BL(0x80A554FCu, hle_fn_3_B1740);
}

/* 0x80A55520: initializeState_Die (daEnKopone_c::StateID_Die) */
static void kpn_initializeState_Die(GM_CTX) {
    I2_FN(0x80A55520u);
    R(6) = 0x80AD0000u;
    R(7) = R(3) + 12;
    R(6) = KPN_RO_2730;
    R(5) = KPN_RO_2838;
    R(0) = 2;
    R(4) = KPN_RO_2850;
    R(8) = KPN_RO_283C;
    NV_R(31, R(3));
    R(10) = KPN_RO_2854;
    R(9) = R(3) + 4;
    R(11) = R(3) + 6;
    LFS(4, KPN_RO_27C8);
    LFS(0, KPN_RO_27C4);
    R(5) = 0;
    R(4) = 16384;
    ctx->ctr = R(0);
    for (;;) {
        LFS(3, R(3) + AC_POS_X);
        STFS(R(7) + 2240, 3);
        LFS(2, R(8) + 0);
        LFS(3, R(3) + AC_POS_Y);
        STFS(R(7) + 2244, 3);
        FS(3, F(3) + F(4));
        LFS(1, R(10) + 0);
        LFS(5, R(3) + AC_POS_Z);
        STFS(R(7) + 2248, 5);
        STFS(R(7) + 2244, 3);
        STFS(R(7) + 2300, 2);
        STFS(R(9) + 2404, 2);
        LFS(2, R(8) + 4);
        R(8) = R(8) + 8;
        STFS(R(7) + 2304, 1);
        LFS(1, R(10) + 4);
        R(10) = R(10) + 8;
        STFS(R(7) + 2308, 0);
        gm_set_u16(R(11) + 2360, R(5));
        gm_set_u16(R(11) + 2362, R(4));
        gm_set_u16(R(11) + 2364, R(5));
        LFS(3, R(3) + AC_POS_X);
        STFS(R(7) + 2252, 3);
        LFS(3, R(3) + AC_POS_Y);
        STFS(R(7) + 2256, 3);
        FS(3, F(3) + F(4));
        LFS(5, R(3) + AC_POS_Z);
        STFS(R(7) + 2260, 5);
        STFS(R(7) + 2256, 3);
        STFS(R(7) + 2312, 2);
        STFS(R(9) + 2408, 2);
        R(9) = R(9) + 8;
        STFS(R(7) + 2316, 1);
        STFS(R(7) + 2320, 0);
        R(7) = R(7) + 24;
        gm_set_u16(R(11) + 2366, R(5));
        gm_set_u16(R(11) + 2368, R(4));
        gm_set_u16(R(11) + 2370, R(5));
        R(11) = R(11) + 12;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    LFS(3, D_8042C1C0);
    R(4) = 0x80430000u;
    LFS(1, D_8042C1B8);
    LFS(2, D_8042C1BC);
    LFS(0, KPN_RO_2868);
    STFS(R(3) + 248, 3);
    STFS(R(3) + AC_SPEED_Y, 2);
    STFS(R(3) + 276, 1);
    STFS(R(3) + 2424, 3);
    STFS(R(3) + 2400, 1);
    STFS(R(3) + 2396, 0);
    R(3) = R(3) + 328;
    BL(0x80A5564Cu, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(31);
    BL(0x80A55654u, hle_fn_3_B1910);
    R(0) = gm_u32(R(31) + 2440);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31) + 1940;
        R(4) = 3;
        R(5) = 0;
        BL(0x80A55670u, hle_setEntryByte34__Q23m3d8anmClrFUci);
    }
}

/* 0x80A55690: finalizeState_Die (daEnKopone_c::StateID_Die) */
static void kpn_finalizeState_Die(GM_CTX) {
}

/* 0x80A556A0: executeState_Die (daEnKopone_c::StateID_Die) */
static void kpn_executeState_Die(GM_CTX) {
    I2_FN(0x80A556A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80A556C4u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A556CCu, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = 0x80AD0000u;
    NV_R(30, R(31) + 6);
    LFS(31, KPN_RO_27C4);
    NV_R(29, R(31) + 12);
    NV_R(28, R(31) + 4);
    NV_R(27, 1);
    for (;;) {
        R(5) = (uint32_t)gm_s16(R(30) + 2360);
        R(3) = R(31);
        R(4) = R(27);
        R(0) = R(5) + 1024;
        gm_set_u16(R(30) + 2360, R(0));
        R(5) = (uint32_t)gm_s16(R(30) + 2362);
        R(0) = R(5) + 512;
        gm_set_u16(R(30) + 2362, R(0));
        BL(0x80A55708u, hle_fn_3_B1E80);
        R(3) = R(31);
        R(4) = R(27);
        BL(0x80A55714u, hle_fn_3_B1E20);
        LFS(0, R(29) + 2304);
        cr_fcmp(ctx, 0, F(0), F(31));
        if (CR_BIT(ctx, 0)) {
            STFS(R(28) + 2404, 31);
        }
        LFS(1, R(29) + 2240);
        NV_R(27, R(27) + 1);
        LFS(0, R(29) + 2300);
        cr_cmp_s(ctx, 0, (int32_t)R(27), 5);
        NV_R(30, R(30) + 6);
        NV_R(28, R(28) + 4);
        FS(0, F(1) + F(0));
        STFS(R(29) + 2240, 0);
        LFS(1, R(29) + 2244);
        LFS(0, R(29) + 2304);
        FS(0, F(1) + F(0));
        STFS(R(29) + 2244, 0);
        LFS(1, R(29) + 2248);
        LFS(0, R(29) + 2308);
        FS(0, F(1) + F(0));
        STFS(R(29) + 2248, 0);
        NV_R(29, R(29) + 12);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(12) = gm_u32(R(31) + 1896);
    R(3) = R(31) + 1896;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A55780u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 2440);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 1940);
        R(3) = R(31) + 1940;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A557A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u32(R(31) + 2464);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(0) ^ 0x80000000u;
            R(0) = 0x43300000u;
            gm_set_u32(sp + 12, R(3));
            R(4) = 0x80AD0000u;
            { uint32_t ea_ = KPN_RO_2820; FU(2) = ld64(base, ea_); }
            R(3) = 0x80AF0000u;
            gm_set_u32(sp + 8, R(0));
            LFS(0, KPN_DATA_7894);
            { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
            FS(1, F(1) - F(2));
            FS(0, F(1) - F(0));
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
            R(0) = gm_u32(sp + 20);
            gm_set_u32(R(31) + 2464, R(0));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 1)) {
                R(0) = 0;
                gm_set_u32(R(31) + 2464, R(0));
            }
        }
    }
    R(11) = sp + 48;
}

/* 0x80A55820: dtor (vtable + 0x48) */
static void kpn_dtor(GM_CTX) {
    I2_FN(0x80A55820u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, 0x809A0000u);
        R(5) = 12;
        R(4) = D_809A2EE0;
        R(6) = 5;
        R(3) = R(3) + 2300;
        BL(0x80A55860u, __destroy_arr_802DCA98);
        R(3) = R(29) + 2240;
        R(4) = D_809A2EE0;
        R(5) = 12;
        R(6) = 5;
        BL(0x80A55874u, __destroy_arr_802DCA98);
        R(3) = R(29) + 1984;
        R(4) = -1;
        BL(0x80A55880u, hle___dt__13ActivePhysicsFv);
        R(3) = R(29) + 1940;
        R(4) = -1;
        BL(0x80A5588Cu, hle___dt__Q23m3d8anmClr_cFv);
        R(3) = R(29) + 1896;
        R(4) = -1;
        BL(0x80A55898u, hle___dt__Q23m3d8anmClr_cFv);
        R(3) = R(29) + 1852;
        R(4) = -1;
        BL(0x80A558A4u, hle___dt__Q23m3d8anmClr_cFv);
        { uint32_t a_ = R(29); R(3) = a_ + 0x704u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A558B4u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(29) + 1732;
        R(4) = -1;
        BL(0x80A558C0u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1668;
        R(4) = -1;
        BL(0x80A558CCu, hle___dt__Q23m3d5mdl_cFv);
        R(4) = 0x80170000u;
        R(3) = R(29) + 1348;
        R(4) = D_80169D20;
        R(5) = 64;
        R(6) = 5;
        BL(0x80A558E4u, __destroy_arr_802DCA98);
        R(3) = R(29) + 1316;
        R(4) = -1;
        BL(0x80A558F0u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x80A558FCu, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80A5590Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80A55930: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, kopone_static_init_55930: static initialiser of daEnKopone_c: its state objects Swim 0x80B17F30, Turn 0x80B17F70, Attack_wait 0x80B17FB0, Attack_swim 0x80B17FF0, AttackRevivalWait 0x80B18030, Die 0x80B18070, each named (0x80AF7D18..) and registered for destruction) */
static void kpn_staticInit(GM_CTX) {
    I2_FN(0x80A55930u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80AF0000u);
    NV_R(28, 0x80B10000u);
    NV_R(29, KPN_PROFILE);
    R(3) = KPN_PTMF;
    NV_R(27, gm_u32(KPN_PTMF));
    R(6) = KPN_PTMF + 12;
    R(5) = KPN_PTMF + 24;
    R(12) = gm_u32(KPN_PTMF + 4);
    NV_R(28, KPN_BSS_7F20);
    R(11) = gm_u32(KPN_PTMF + 8);
    R(4) = KPN_STR_SWIM;
    R(10) = gm_u32(KPN_PTMF + 12);
    R(3) = KPN_BSS_7F30;
    R(9) = gm_u32(KPN_PTMF + 16);
    R(8) = gm_u32(KPN_PTMF + 20);
    R(7) = gm_u32(KPN_PTMF + 24);
    R(6) = gm_u32(KPN_PTMF + 28);
    R(0) = gm_u32(KPN_PTMF + 32);
    gm_set_u32(sp + 188, R(27));
    gm_set_u32(sp + 192, R(12));
    gm_set_u32(sp + 196, R(11));
    gm_set_u32(sp + 200, R(10));
    gm_set_u32(sp + 204, R(9));
    gm_set_u32(sp + 208, R(8));
    gm_set_u32(sp + 212, R(7));
    gm_set_u32(sp + 216, R(6));
    gm_set_u32(sp + 220, R(0));
    BL(0x80A559B4u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80AF0000u);
    R(3) = KPN_BSS_7F30;
    NV_R(27, gm_u32(sp + 212));
    NV_R(30, KPN_DATA_7DDC);
    R(12) = gm_u32(sp + 216);
    NV_R(31, 0x80A50000u);
    R(11) = gm_u32(sp + 220);
    R(4) = D_80A55DE0;
    R(10) = gm_u32(sp + 200);
    R(5) = KPN_BSS_7F20;
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(KPN_BSS_7F30, R(30));
    gm_set_u32(KPN_BSS_7F3C, R(27));
    gm_set_u32(KPN_BSS_7F40, R(12));
    gm_set_u32(KPN_BSS_7F44, R(11));
    gm_set_u32(KPN_BSS_7F48, R(10));
    gm_set_u32(KPN_BSS_7F4C, R(9));
    gm_set_u32(KPN_BSS_7F50, R(8));
    gm_set_u32(KPN_BSS_7F54, R(7));
    gm_set_u32(KPN_BSS_7F58, R(6));
    gm_set_u32(KPN_BSS_7F5C, R(0));
    BL(0x80A55A1Cu, __register_global_object_809A2E40);
    R(3) = KPN_PTMF + 36;
    R(6) = KPN_PTMF + 48;
    R(5) = KPN_PTMF + 60;
    NV_R(27, gm_u32(KPN_PTMF + 36));
    R(12) = gm_u32(KPN_PTMF + 40);
    R(4) = KPN_STR_TURN;
    R(11) = gm_u32(KPN_PTMF + 44);
    R(3) = KPN_BSS_7F70;
    R(10) = gm_u32(KPN_PTMF + 48);
    R(9) = gm_u32(KPN_PTMF + 52);
    R(8) = gm_u32(KPN_PTMF + 56);
    R(7) = gm_u32(KPN_PTMF + 60);
    R(6) = gm_u32(KPN_PTMF + 64);
    R(0) = gm_u32(KPN_PTMF + 68);
    gm_set_u32(sp + 152, R(27));
    gm_set_u32(sp + 156, R(12));
    gm_set_u32(sp + 160, R(11));
    gm_set_u32(sp + 164, R(10));
    gm_set_u32(sp + 168, R(9));
    gm_set_u32(sp + 172, R(8));
    gm_set_u32(sp + 176, R(7));
    gm_set_u32(sp + 180, R(6));
    gm_set_u32(sp + 184, R(0));
    BL(0x80A55A7Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = KPN_BSS_7F70;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = D_80A55DE0;
    R(11) = gm_u32(sp + 184);
    R(5) = KPN_BSS_7F60;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(KPN_BSS_7F70, R(30));
    gm_set_u32(KPN_BSS_7F7C, R(27));
    gm_set_u32(KPN_BSS_7F80, R(12));
    gm_set_u32(KPN_BSS_7F84, R(11));
    gm_set_u32(KPN_BSS_7F88, R(10));
    gm_set_u32(KPN_BSS_7F8C, R(9));
    gm_set_u32(KPN_BSS_7F90, R(8));
    gm_set_u32(KPN_BSS_7F94, R(7));
    gm_set_u32(KPN_BSS_7F98, R(6));
    gm_set_u32(KPN_BSS_7F9C, R(0));
    BL(0x80A55AD8u, __register_global_object_809A2E40);
    R(3) = KPN_PTMF + 72;
    R(6) = KPN_PTMF + 84;
    R(5) = KPN_PTMF + 96;
    NV_R(27, gm_u32(KPN_PTMF + 72));
    R(12) = gm_u32(KPN_PTMF + 76);
    R(4) = KPN_STR_ATTACK_WAIT;
    R(11) = gm_u32(KPN_PTMF + 80);
    R(3) = KPN_BSS_7FB0;
    R(10) = gm_u32(KPN_PTMF + 84);
    R(9) = gm_u32(KPN_PTMF + 88);
    R(8) = gm_u32(KPN_PTMF + 92);
    R(7) = gm_u32(KPN_PTMF + 96);
    R(6) = gm_u32(KPN_PTMF + 100);
    R(0) = gm_u32(KPN_PTMF + 104);
    gm_set_u32(sp + 116, R(27));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80A55B38u, hle___ct__12dStateBase_cFPCc);
    R(3) = KPN_BSS_7FB0;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = D_80A55DE0;
    R(11) = gm_u32(sp + 148);
    R(5) = KPN_BSS_7FA0;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(KPN_BSS_7FB0, R(30));
    gm_set_u32(KPN_BSS_7FBC, R(27));
    gm_set_u32(KPN_BSS_7FC0, R(12));
    gm_set_u32(KPN_BSS_7FC4, R(11));
    gm_set_u32(KPN_BSS_7FC8, R(10));
    gm_set_u32(KPN_BSS_7FCC, R(9));
    gm_set_u32(KPN_BSS_7FD0, R(8));
    gm_set_u32(KPN_BSS_7FD4, R(7));
    gm_set_u32(KPN_BSS_7FD8, R(6));
    gm_set_u32(KPN_BSS_7FDC, R(0));
    BL(0x80A55B94u, __register_global_object_809A2E40);
    R(3) = KPN_PTMF + 108;
    R(6) = KPN_PTMF + 120;
    R(5) = KPN_PTMF + 132;
    NV_R(27, gm_u32(KPN_PTMF + 108));
    R(12) = gm_u32(KPN_PTMF + 112);
    R(4) = KPN_STR_ATTACK_SWIM;
    R(11) = gm_u32(KPN_PTMF + 116);
    R(3) = KPN_BSS_7FF0;
    R(10) = gm_u32(KPN_PTMF + 120);
    R(9) = gm_u32(KPN_PTMF + 124);
    R(8) = gm_u32(KPN_PTMF + 128);
    R(7) = gm_u32(KPN_PTMF + 132);
    R(6) = gm_u32(KPN_PTMF + 136);
    R(0) = gm_u32(KPN_PTMF + 140);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A55BF4u, hle___ct__12dStateBase_cFPCc);
    R(3) = KPN_BSS_7FF0;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = D_80A55DE0;
    R(11) = gm_u32(sp + 112);
    R(5) = KPN_BSS_7FE0;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(KPN_BSS_7FF0, R(30));
    gm_set_u32(KPN_BSS_7FFC, R(27));
    gm_set_u32(KPN_BSS_8000, R(12));
    gm_set_u32(KPN_BSS_8004, R(11));
    gm_set_u32(KPN_BSS_8008, R(10));
    gm_set_u32(KPN_BSS_800C, R(9));
    gm_set_u32(KPN_BSS_8010, R(8));
    gm_set_u32(KPN_BSS_8014, R(7));
    gm_set_u32(KPN_BSS_8018, R(6));
    gm_set_u32(KPN_BSS_801C, R(0));
    BL(0x80A55C50u, __register_global_object_809A2E40);
    R(3) = KPN_PTMF + 144;
    R(6) = KPN_PTMF + 156;
    R(5) = KPN_PTMF + 168;
    NV_R(27, gm_u32(KPN_PTMF + 144));
    R(12) = gm_u32(KPN_PTMF + 148);
    R(4) = KPN_STR_ATTACKREVIVALWAIT;
    R(11) = gm_u32(KPN_PTMF + 152);
    R(3) = KPN_BSS_8030;
    R(10) = gm_u32(KPN_PTMF + 156);
    R(9) = gm_u32(KPN_PTMF + 160);
    R(8) = gm_u32(KPN_PTMF + 164);
    R(7) = gm_u32(KPN_PTMF + 168);
    R(6) = gm_u32(KPN_PTMF + 172);
    R(0) = gm_u32(KPN_PTMF + 176);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A55CB0u, hle___ct__12dStateBase_cFPCc);
    R(3) = KPN_BSS_8030;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80A55DE0;
    R(11) = gm_u32(sp + 76);
    R(5) = KPN_BSS_8020;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(KPN_BSS_8030, R(30));
    gm_set_u32(KPN_BSS_803C, R(27));
    gm_set_u32(KPN_BSS_8040, R(12));
    gm_set_u32(KPN_BSS_8044, R(11));
    gm_set_u32(KPN_BSS_8048, R(10));
    gm_set_u32(KPN_BSS_804C, R(9));
    gm_set_u32(KPN_BSS_8050, R(8));
    gm_set_u32(KPN_BSS_8054, R(7));
    gm_set_u32(KPN_BSS_8058, R(6));
    gm_set_u32(KPN_BSS_805C, R(0));
    BL(0x80A55D0Cu, __register_global_object_809A2E40);
    R(3) = KPN_PTMF + 180;
    R(6) = KPN_PTMF + 192;
    R(5) = KPN_PTMF + 204;
    NV_R(27, gm_u32(KPN_PTMF + 180));
    R(12) = gm_u32(KPN_PTMF + 184);
    R(4) = KPN_STR_DIE;
    R(11) = gm_u32(KPN_PTMF + 188);
    R(3) = KPN_BSS_8070;
    R(10) = gm_u32(KPN_PTMF + 192);
    R(9) = gm_u32(KPN_PTMF + 196);
    R(8) = gm_u32(KPN_PTMF + 200);
    R(7) = gm_u32(KPN_PTMF + 204);
    R(6) = gm_u32(KPN_PTMF + 208);
    R(0) = gm_u32(KPN_PTMF + 212);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A55D6Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = KPN_BSS_8070;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = D_80A55DE0;
    R(10) = gm_u32(sp + 20);
    R(5) = KPN_BSS_8060;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(KPN_BSS_8070, R(30));
    gm_set_u32(KPN_BSS_807C, R(29));
    gm_set_u32(KPN_BSS_8080, R(12));
    gm_set_u32(KPN_BSS_8084, R(11));
    gm_set_u32(KPN_BSS_8088, R(10));
    gm_set_u32(KPN_BSS_808C, R(9));
    gm_set_u32(KPN_BSS_8090, R(8));
    gm_set_u32(KPN_BSS_8094, R(7));
    gm_set_u32(KPN_BSS_8098, R(6));
    gm_set_u32(KPN_BSS_809C, R(0));
    BL(0x80A55DC8u, __register_global_object_809A2E40);
    R(11) = sp + 256;
}

/* ================================================================== daEnKuribo_c (kb, linked 0x80A55F60-0x80A57E1F) */

/* 0x80A55F60: the profile's build (EN_KURIBO): new daEnKuribo_c, its constructor inlined - (gm_en_enemies.c, kuribo_build_55f60: daEnKuribo_c build function in its profile: allocates 2168 bytes, dEn_c constructor, a DOL walker-enemy base (vtable 0x80304938) with heap allocator +1316, model +1348, anim +1412, a texture-pattern anim (anmTexPat_c) at +1472 with its allocator +1484, two effects +1528 and +1824, then the vtable 0x80AF7E28 and +2161 = 0; returns the object or 0) */
static void kb_build(GM_CTX) {
    I2_FN(0x80A55F60u);
    R(3) = 2168;
    BL(0x80A55F84u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A55F94u, hle___ct__5dEn_cFv);
        R(4) = 0x80300000u;
        R(3) = R(30) + 1316;
        R(4) = D_80304938;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80A55FA8u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80A55FB8u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1412);
        R(3) = R(29);
        BL(0x80A55FC4u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = 0x80AD0000u;
        R(4) = 0x80330000u;
        R(3) = KB_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(3));
        R(4) = D_803295D8;
        gm_set_u32(R(30) + 1468, R(31));
        R(3) = R(30) + 1484;
        gm_set_u32(R(30) + 1472, R(4));
        gm_set_u32(R(30) + 1476, R(31));
        gm_set_u32(R(30) + 1480, R(31));
        BL(0x80A55FF0u, hle___ct__12mAllocator_cFv);
        R(3) = 0x80330000u;
        NV_R(29, R(30) + 1528);
        R(3) = D_80329548;
        gm_set_u32(R(30) + 1472, R(3));
        R(3) = R(29);
        gm_set_u32(R(30) + 1512, R(31));
        BL(0x80A5600Cu, hle___ct__Q23EGG6EffectFv);
        R(3) = 0x80330000u;
        NV_R(28, R(30) + 1824);
        R(3) = D_80329958;
        gm_set_u32(R(29) + 0, R(3));
        R(3) = R(28);
        gm_set_u32(R(29) + 276, R(31));
        gm_set_u32(R(29) + 280, R(31));
        gm_set_u8(R(29) + 284, R(31));
        gm_set_u8(R(29) + 285, R(31));
        gm_set_u32(R(29) + 288, R(31));
        gm_set_u32(R(29) + 292, R(31));
        BL(0x80A5603Cu, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(28) + 276, R(31));
        R(4) = D_8032989C;
        R(3) = R(28);
        gm_set_u32(R(28) + 280, R(31));
        gm_set_u8(R(28) + 284, R(31));
        gm_set_u8(R(28) + 285, R(31));
        gm_set_u32(R(28) + 288, R(31));
        gm_set_u32(R(28) + 292, R(31));
        gm_set_u32(R(28) + 0, R(4));
        R(12) = gm_u32(R(28) + 0);
        R(12) = gm_u32(R(12) + 152);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A56074u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = KB_VTABLE;
        gm_set_u32(R(30) + FB_VTABLE, R(3));
        gm_set_u8(R(30) + 2161, R(31));
    }
    R(3) = R(30);
}

/* 0x80A560B0: vf2C8 (vtable + 0x2C8) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, kuribo_initialize_560b0: daEnKuribo_c slot +712, called by the base create: scale, background sensors +492, sizes, +877 = 2; by the settings nybble picks the first state: 1 Down 0x80B18170 (another foot sensor when the global 0x80429CA0 is 1), 2 Auto_Walk 0x80B181B0 (+2162 = settings bits 4-7), 3 BlockAppear, 4 Born_Split1, 5 Born_Split2, 6 EatOut_Ready (pos.z from the layer table), else the base state 0x803534EC; then +1516 from the settings or a rolling counter, and a global count +336 raised) */
static void kb_vf2C8(GM_CTX) {
    I2_FN(0x80A560B0u);
    gptr sp = gm_frame_sp;
    int skip_80A56350 = 0;
    NV_R(31, KB_RO_2878);
    NV_R(30, 0x80B20000u);
    LFS(0, KB_RO_28B8);
    NV_R(30, KB_BSS_80A0);
    R(5) = KB_RO_2880;
    R(6) = KB_RO_2890;
    R(7) = KB_RO_28A0;
    NV_R(28, R(3));
    R(4) = R(28);
    STFS(R(3) + AC_SCALE_X, 0);
    STFS(R(3) + AC_SCALE_Y, 0);
    STFS(R(3) + AC_SCALE_Z, 0);
    R(3) = R(3) + 492;
    BL(0x80A56108u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(3) = gm_u32(R(28) + 4);
    R(0) = 2;
    LFS(2, KB_RO_28BC);
    NV_R(29, R(3) & 0xFu);
    LFS(1, KB_RO_28C0);
    LFS(0, KB_RO_28C4);
    cr_cmp_u(ctx, 0, R(29), 0x1u);
    STFS(R(28) + 208, 2);
    STFS(R(28) + 212, 1);
    STFS(R(28) + 216, 2);
    STFS(R(28) + 800, 2);
    STFS(R(28) + 804, 1);
    STFS(R(28) + 792, 0);
    STFS(R(28) + 796, 0);
    gm_set_u8(R(28) + 877, R(0));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(29), 0x2u);
        if (CR_BIT(ctx, 2)) {
            R(5) = gm_u32(R(28) + 376);
            R(7) = rotl32(R(3), 28) & 0xFu;
            R(0) = gm_u16(R(28) + 2136);
            R(3) = R(28);
            R(6) = R(5) & 0xFFFFFFF7u;
            R(4) = gm_u32(R(28) + 1276);
            R(0) = R(0) | 0x8u;
            gm_set_u16(R(28) + 2162, R(7));
            R(5) = R(4) | 0x10000u;
            R(4) = KB_BSS_81B0;
            gm_set_u32(R(28) + 376, R(6));
            STFS(R(28) + 800, 2);
            STFS(R(28) + 804, 1);
            STFS(R(28) + 792, 0);
            STFS(R(28) + 796, 0);
            gm_set_u32(R(28) + 1276, R(5));
            gm_set_u16(R(28) + 2136, R(0));
            R(12) = gm_u32(R(28) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A56248u; ppc_call_indirect(ctx, base, ctx->ctr); }
            skip_80A56350 = 1;
        }
        if (!skip_80A56350) {
            cr_cmp_u(ctx, 0, R(29), 0x3u);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(28) + 913);
                R(5) = D_8042BB20;
                R(3) = R(28);
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(4) = KB_BSS_8130;
                LFS(0, R(5) + R(0));
                STFS(R(28) + AC_POS_Z, 0);
                R(12) = gm_u32(R(28) + FB_VTABLE);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A5627Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                skip_80A56350 = 1;
            }
            if (!skip_80A56350) {
                cr_cmp_u(ctx, 0, R(29), 0x4u);
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(28) + 913);
                    R(5) = D_8042BB20;
                    R(3) = R(28);
                    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                    R(4) = KB_BSS_80B0;
                    LFS(0, R(5) + R(0));
                    STFS(R(28) + AC_POS_Z, 0);
                    R(12) = gm_u32(R(28) + FB_VTABLE);
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A562B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    skip_80A56350 = 1;
                }
                if (!skip_80A56350) {
                    cr_cmp_u(ctx, 0, R(29), 0x5u);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = gm_u8(R(28) + 913);
                        R(5) = D_8042BB20;
                        R(3) = R(28);
                        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                        R(4) = KB_BSS_80F0;
                        LFS(0, R(5) + R(0));
                        STFS(R(28) + AC_POS_Z, 0);
                        R(12) = gm_u32(R(28) + FB_VTABLE);
                        R(12) = gm_u32(R(12) + 212);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80A562E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        skip_80A56350 = 1;
                    }
                    if (!skip_80A56350) {
                        cr_cmp_u(ctx, 0, R(29), 0x6u);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u8(R(28) + 913);
                            R(5) = D_8042BB20;
                            R(3) = R(28);
                            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                            R(4) = KB_BSS_8230;
                            LFS(0, R(5) + R(0));
                            STFS(R(28) + AC_POS_Z, 0);
                            R(12) = gm_u32(R(28) + FB_VTABLE);
                            R(12) = gm_u32(R(12) + 212);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x80A56318u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            skip_80A56350 = 1;
                        }
                    }
                }
            }
        }
    } else {
        R(3) = 0x80430000u;
        R(0) = gm_u32(D_80429CA0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
        if (CR_BIT(ctx, 2)) {
            R(0) = 0;
            R(3) = 0x80000000u;
            gm_set_u32(R(28) + 2140, R(3));
            R(4) = R(28);
            R(3) = R(28) + 492;
            R(5) = R(28) + 2140;
            gm_set_u32(R(28) + 2144, R(0));
            R(7) = KB_RO_28A0;
            R(6) = 0;
            gm_set_u32(R(28) + 2148, R(0));
            BL(0x80A561B0u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
        }
        R(0) = gm_u32(R(28) + 1276);
        R(3) = R(28);
        LFS(0, KB_RO_28C4);
        R(4) = KB_BSS_8170;
        LFS(2, KB_RO_28BC);
        R(0) = R(0) | 0x10000u;
        LFS(1, KB_RO_28C0);
        STFS(R(28) + 800, 2);
        STFS(R(28) + 804, 1);
        STFS(R(28) + 792, 0);
        STFS(R(28) + 796, 0);
        gm_set_u32(R(28) + 1276, R(0));
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A561F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        skip_80A56350 = 1;
    }
    if (!skip_80A56350) {
        R(0) = gm_u8(R(28) + 913);
        R(5) = 0x80430000u;
        R(4) = 0x80350000u;
        R(3) = R(28);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(5) = D_8042BB20;
        LFS(0, R(5) + R(0));
        R(4) = D_803534EC;
        STFS(R(28) + AC_POS_Z, 0);
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A56350u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    cr_cmp_u(ctx, 0, R(29), 0x2u);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(28) + 4);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 8, R(0));
        R(0) = rotl32(R(3), 8) & 0xFu;
        { uint32_t ea_ = KB_RO_28C8; FU(2) = ld64(base, ea_); }
        gm_set_u32(sp + 12, R(0));
        LFS(0, KB_RO_28C4);
        { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
        FS(1, F(1) - F(2));
        FS(0, F(0) * F(1));
        STFS(R(28) + 1516, 0);
    } else {
        R(4) = 0x80430000u;
        R(0) = 0x43300000u;
        R(3) = gm_u32(D_80429D40);
        gm_set_u32(sp + 8, R(0));
        R(0) = gm_u32(R(3) + 40);
        { uint32_t ea_ = KB_RO_28D0; FU(2) = ld64(base, ea_); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 12, R(0));
        LFS(0, KB_RO_28C4);
        { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
        FS(1, F(1) - F(2));
        FS(0, F(0) * F(1));
        STFS(R(28) + 1516, 0);
        R(4) = gm_u32(D_80429D40);
        R(3) = gm_u32(R(4) + 40);
        R(0) = R(3) + 1;
        R(0) = R(0) & 0xFu;
        gm_set_u32(R(4) + 40, R(0));
    }
    R(3) = 0x80430000u;
    R(4) = gm_u32(D_80429F10);
    R(3) = gm_u32(R(4) + 336);
    R(0) = R(3) + 1;
    gm_set_u32(R(4) + 336, R(0));
}

/* 0x80A56410: doDelete (vtable + 0x14) - (gm_en_enemies.c, kuribo_do_delete_56410: daEnKuribo_c doDelete: lowers the count +336 of the global object 0x80429F10, not below 0; returns 1) */
static void kb_doDelete(GM_CTX) {
    R(5) = 0x80430000u;
    R(4) = gm_u32(D_80429F10);
    R(3) = gm_u32(R(4) + 336);
    R(0) = R(3) - 1;
    gm_set_u32(R(4) + 336, R(0));
    R(3) = gm_u32(D_80429F10);
    R(0) = gm_u32(R(3) + 336);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 0)) {
        R(0) = 0;
        gm_set_u32(R(3) + 336, R(0));
    }
    R(3) = 1;
}

/* 0x80A56450: hitCallback_HipAttk (vtable + 0x118) */
static void kb_hitCallback_HipAttk(GM_CTX) {
    I2_FN(0x80A56450u);
    R(6) = 1;
    R(0) = gm_u8(R(3) + 2161);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        BL(0x80A56470u, collisionCat7_GroundPound__5dEn_cFP13ActivePhysicsP13ActivePhysics_800A0150);
        R(6) = R(3);
    }
    R(3) = R(6);
}

/* 0x80A56490: vf2D4 (vtable + 0x2D4) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, kuribo_set_walk_speed_56490: daEnKuribo_c slot +724: speed.x +232 = the float 0x80AD28B0[direction byte +840]) */
static void kb_vf2D4(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(4) = KB_RO_28B0;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, R(4) + R(0));
    STFS(R(3) + AC_SPEED_X, 0);
}

/* 0x80A564B0: vf2CC (vtable + 0x2CC) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, kuribo_turn_reaction_564b0: daEnKuribo_c slot +716: in Born_Split1 or Born_Split2 it negates speed.x; in the base state 0x8035356C it negates speed.x and flips the direction +840; otherwise, unless already in the base state 0x8035352C or in Down 0x80B18170, it changes to the state 0x8035352C) */
static void kb_vf2CC(GM_CTX) {
    I2_FN(0x80A564B0u);
    int skip_80A56554 = 0;
    NV_R(31, R(3));
    NV_R(29, KB_BSS_80A0);
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A564E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = KB_BSS_80B0;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A564FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A56520u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = KB_BSS_80F0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A56534u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) skip_80A56554 = 1;
    }
    if (!skip_80A56554) {
        LFS(0, R(31) + AC_SPEED_X);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        STFS(R(31) + AC_SPEED_X, 0);
        return;
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A56568u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_8035356C;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A56580u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(31) + AC_SPEED_X);
        R(0) = gm_u8(R(31) + 840);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        R(0) = R(0) ^ 0x1u;
        gm_set_u8(R(31) + 840, R(0));
        STFS(R(31) + AC_SPEED_X, 0);
        return;
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A565C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    NV_R(30, 0x80350000u);
    R(4) = D_8035352C;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A565D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A565FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = KB_BSS_8170;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A56610u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(4) = D_8035352C;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A56638u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A56660: CreateIceActors (vtable + 0x22C) (dEn_c's slot: CreateIceActors) */
static void kb_CreateIceActors(GM_CTX) {
    I2_FN(0x80A56660u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80AD0000u;
    R(5) = 1;
    R(6) = KB_RO_2878;
    LFS(1, KB_RO_28DC);
    R(0) = 0;
    R(4) = sp + 32;
    LFS(0, KB_RO_28D8);
    LFS(4, R(3) + AC_POS_Z);
    LFS(3, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    R(3) = R(3) + 1156;
    STFS(sp + 20, 3);
    FS(2, F(2) - F(0));
    LFS(0, KB_RO_28BC);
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
    BL(0x80A56734u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    R(4) = 0x809B0000u;
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x80A56750u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x80A56770: initializeState_Down (daEnKuribo_c::StateID_Down) */
static void kb_initializeState_Down(GM_CTX) {
    R(5) = 0x80AD0000u;
    R(4) = 0x80430000u;
    LFS(1, KB_RO_28BC);
    R(0) = 0;
    LFS(0, D_8042B4D0);
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + AC_SPEED_Y, 1);
    STFS(R(3) + AC_SPEED_Z, 1);
    STFS(R(3) + 244, 1);
    STFS(R(3) + 248, 0);
    STFS(R(3) + 252, 1);
    gm_set_u8(R(3) + 2160, R(0));
}

/* 0x80A567B0: finalizeState_Down (daEnKuribo_c::StateID_Down) */
static void kb_finalizeState_Down(GM_CTX) {
}

/* 0x80A567C0: executeState_Down (daEnKuribo_c::StateID_Down) */
static void kb_executeState_Down(GM_CTX) {
    I2_FN(0x80A567C0u);
    NV_R(31, R(3));
    R(4) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
    R(0) = R(4) + 2048;
    gm_set_u16(R(3) + AC_ANGLE_X, R(0));
    BL(0x80A567E4u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A567ECu, hle_doSpriteMovement);
    R(3) = 0x80430000u;
    R(0) = gm_u32(D_80429CA0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80A56804u, hle_fn_3_B4420);
    }
}

/* 0x80A56820: initializeState_Born_Split1 (daEnKuribo_c::StateID_Born_Split1) */
static void kb_initializeState_Born_Split1(GM_CTX) {
    I2_FN(0x80A56820u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80B20000u;
    NV_R(31, R(3));
    NV_R(30, KB_RO_2878);
    R(0) = gm_u8(KB_BSS_8260);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(5) = 0x80B20000u;
        LFS(2, KB_RO_28E0);
        R(4) = KB_BSS_8268;
        LFS(1, KB_RO_28E4);
        LFS(0, KB_RO_28E8);
        R(0) = 1;
        STFS(KB_BSS_8268, 2);
        STFS(KB_BSS_826C, 1);
        STFS(KB_BSS_8270, 0);
        STFS(KB_BSS_8274, 1);
        gm_set_u8(KB_BSS_8260, R(0));
    }
    R(4) = 0x80AF0000u;
    R(3) = R(3) + 1344;
    R(4) = KB_DATA_7E1C;
    BL(0x80A5688Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1412;
    R(4) = R(31) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80A568A4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, KB_RO_28D8);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 1412;
    BL(0x80A568B4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, KB_RO_28EC);
    R(3) = R(31) + 1412;
    BL(0x80A568C0u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = gm_u32(R(31) + 4);
    R(3) = 0x80B20000u;
    LFS(0, KB_RO_28BC);
    R(3) = KB_BSS_8268;
    R(0) = rotl32(R(0), 11) & 0x78u;
    STFS(R(31) + AC_SPEED_Z, 0);
    LFS(2, R(3) + R(0));
    R(3) = R(3) + R(0);
    LFS(1, R(3) + 4);
    cr_fcmp(ctx, 0, F(2), F(0));
    STFS(R(31) + AC_SPEED_X, 2);
    STFS(R(31) + AC_SPEED_Y, 1);
    STFS(R(31) + 284, 0);
    STFS(R(31) + 244, 2);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u8(R(31) + 840, R(0));
    } else {
        R(0) = 1;
        gm_set_u8(R(31) + 840, R(0));
    }
    R(4) = gm_u8(R(31) + 840);
    R(3) = 0x80430000u;
    R(0) = 1;
    gm_set_u32(R(31) + 864, R(0));
    R(0) = R(4) ^ 0x1u;
    R(3) = D_8042C1A4;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = (uint32_t)gm_s16(R(3) + R(0));
    gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
}

/* 0x80A56950: finalizeState_Born_Split1 (daEnKuribo_c::StateID_Born_Split1) */
static void kb_finalizeState_Born_Split1(GM_CTX) {
}

/* 0x80A56960: executeState_Born_Split1 (daEnKuribo_c::StateID_Born_Split1) */
static void kb_executeState_Born_Split1(GM_CTX) {
    hle_fn_3_B3D10(ctx, base); return;
}

/* 0x80A56970: initializeState_Born_Split2 (daEnKuribo_c::StateID_Born_Split2) */
static void kb_initializeState_Born_Split2(GM_CTX) {
    I2_FN(0x80A56970u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80B20000u;
    NV_R(31, R(3));
    NV_R(30, KB_RO_2878);
    R(0) = gm_u8(KB_BSS_8278);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(5) = 0x80B20000u;
        LFS(5, KB_RO_28E0);
        R(4) = KB_BSS_8280;
        LFS(4, KB_RO_28F0);
        LFS(1, KB_RO_28EC);
        R(0) = 1;
        LFS(3, KB_RO_28E8);
        LFS(2, KB_RO_28B8);
        LFS(0, KB_RO_28F4);
        STFS(KB_BSS_8280, 5);
        STFS(KB_BSS_8284, 4);
        STFS(KB_BSS_8288, 3);
        STFS(KB_BSS_828C, 4);
        STFS(KB_BSS_8290, 2);
        STFS(KB_BSS_8294, 1);
        STFS(KB_BSS_8298, 0);
        STFS(KB_BSS_829C, 1);
        gm_set_u8(KB_BSS_8278, R(0));
    }
    R(4) = 0x80AF0000u;
    R(3) = R(3) + 1344;
    R(4) = KB_DATA_7E1C;
    BL(0x80A569F8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1412;
    R(4) = R(31) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80A56A10u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, KB_RO_28D8);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 1412;
    BL(0x80A56A20u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, KB_RO_28EC);
    R(3) = R(31) + 1412;
    BL(0x80A56A2Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = gm_u32(R(31) + 4);
    R(3) = 0x80B20000u;
    LFS(0, KB_RO_28BC);
    R(3) = KB_BSS_8280;
    R(0) = rotl32(R(0), 11) & 0x78u;
    STFS(R(31) + AC_SPEED_Z, 0);
    LFS(2, R(3) + R(0));
    R(3) = R(3) + R(0);
    LFS(1, R(3) + 4);
    cr_fcmp(ctx, 0, F(2), F(0));
    STFS(R(31) + AC_SPEED_X, 2);
    STFS(R(31) + AC_SPEED_Y, 1);
    STFS(R(31) + 284, 0);
    STFS(R(31) + 244, 2);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u8(R(31) + 840, R(0));
    } else {
        R(0) = 1;
        gm_set_u8(R(31) + 840, R(0));
    }
    R(0) = gm_u8(R(31) + 840);
    R(4) = 0x80430000u;
    NV_R(30, 1);
    gm_set_u8(R(31) + 2161, R(30));
    R(0) = R(0) ^ 0x1u;
    R(4) = D_8042C1A4;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(3) = R(31) + 328;
    R(0) = (uint32_t)gm_s16(R(4) + R(0));
    gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
    BL(0x80A56AACu, hle_removeFromList__13ActivePhysicsFv);
    gm_set_u32(R(31) + 864, R(30));
}

/* 0x80A56AD0: finalizeState_Born_Split2 (daEnKuribo_c::StateID_Born_Split2) */
static void kb_finalizeState_Born_Split2(GM_CTX) {
}

/* 0x80A56AE0: executeState_Born_Split2 (daEnKuribo_c::StateID_Born_Split2) */
static void kb_executeState_Born_Split2(GM_CTX) {
    I2_FN(0x80A56AE0u);
    int skip_80A56BE0 = 0;
    int skip_80A56C28 = 0;
    int skip_80A56C64 = 0;
    NV_R(31, KB_RO_2878);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A56B14u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80A56B1Cu, hle_HandleXSpeed);
    R(3) = R(30);
    BL(0x80A56B24u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80A56B2Cu, hle_doSpriteMovement);
    R(3) = R(30) + 492;
    R(4) = 0;
    BL(0x80A56B38u, checkHead__5dBc_cFUl_8006EF40);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(30) + AC_SPEED_Y);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(3) = R(30) + 492;
    R(4) = 0;
    BL(0x80A56B58u, checkWall__5dBc_cFPf_8006FA40);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(30) + AC_SPEED_X);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        STFS(R(30) + AC_SPEED_X, 0);
    }
    R(0) = gm_u32(R(30) + 864);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (CR_BIT(ctx, 2)) skip_80A56BE0 = 1;
        if (!skip_80A56BE0) {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
            if (CR_BIT(ctx, 2)) skip_80A56C28 = 1;
            if (!skip_80A56C28) {
                cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
                if (CR_BIT(ctx, 2)) skip_80A56C64 = 1;
                if (!skip_80A56C64) {
                    return;
                }
            }
        }
    }
    if (!skip_80A56BE0 && !skip_80A56C28 && !skip_80A56C64) {
        LFS(1, R(30) + AC_SPEED_Y);
        LFS(0, KB_RO_28BC);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            return;
        }
        R(3) = R(30) + 328;
        BL(0x80A56BACu, hle_ActivePhysics_AddToList);
        R(0) = 0;
        gm_set_u8(R(30) + 2161, R(0));
        R(3) = R(30) + 492;
        BL(0x80A56BBCu, checkFootEnm__5dBc_cFv_80072BC0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            return;
        }
        LFS(1, KB_RO_28F8);
        R(0) = 2;
        LFS(0, R(30) + AC_SPEED_Y);
        gm_set_u32(R(30) + 864, R(0));
        FS(0, F(1) * F(0));
        STFS(R(30) + AC_SPEED_Y, 0);
        return;
    }
    if (!skip_80A56C28 && !skip_80A56C64) {
        R(3) = R(30) + 492;
        BL(0x80A56BE8u, checkFootEnm__5dBc_cFv_80072BC0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            return;
        }
        LFS(0, R(30) + AC_SPEED_X);
        R(3) = 10;
        LFS(1, KB_RO_28BC);
        R(0) = 3;
        FU(2) = FU(0) & ~0x8000000000000000ull;
        LFS(0, KB_RO_28FC);
        gm_set_u16(R(30) + 1280, R(3));
        F(2) = frsp(F(2));
        STFS(R(30) + AC_SPEED_Y, 1);
        STFS(R(30) + 244, 1);
        FS(0, F(2) / F(0));
        gm_set_u32(R(30) + 864, R(0));
        STFS(R(30) + 284, 0);
        return;
    }
    if (!skip_80A56C64) {
        R(3) = R(30) + 492;
        BL(0x80A56C30u, checkFootEnm__5dBc_cFv_80072BC0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(0, KB_RO_28BC);
            STFS(R(30) + AC_SPEED_Y, 0);
        }
        R(0) = gm_u16(R(30) + 1280);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(3) = gm_u8(R(30) + 840);
        R(0) = 4;
        gm_set_u32(R(30) + 864, R(0));
        R(0) = R(3) ^ 0x1u;
        gm_set_u8(R(30) + 840, R(0));
        return;
    }
    R(3) = R(30) + 492;
    BL(0x80A56C6Cu, checkFootEnm__5dBc_cFv_80072BC0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, KB_RO_28BC);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(0) = gm_u8(R(30) + 840);
    R(4) = D_8042C1A4;
    R(3) = R(30) + 258;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(5) = 1024;
    R(4) = (uint32_t)gm_s16(R(4) + R(0));
    BL(0x80A56C9Cu, hle_SmoothRotation__FPsss);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = 0x80350000u;
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_803534EC;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A56CC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A56CE0: initializeState_BlockAppear (daEnKuribo_c::StateID_BlockAppear) */
static void kb_initializeState_BlockAppear(GM_CTX) {
    R(0) = 40;
    gm_set_u16(R(3) + 1280, R(0));
    R(3) = R(3) + 328;
    hle_removeFromList__13ActivePhysicsFv(ctx, base); return;
}

/* 0x80A56CF0: finalizeState_BlockAppear (daEnKuribo_c::StateID_BlockAppear) */
static void kb_finalizeState_BlockAppear(GM_CTX) {
    R(3) = R(3) + 328;
    hle_ActivePhysics_AddToList(ctx, base); return;
}

/* 0x80A56D00: executeState_BlockAppear (daEnKuribo_c::StateID_BlockAppear) */
static void kb_executeState_BlockAppear(GM_CTX) {
    R(0) = gm_u16(R(3) + 1280);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) return;
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = D_803534EC;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A56D24: (by use) no calls */
static void kb_f6D24(GM_CTX) {
}

/* 0x80A56D30: initializeState_EatOut_Ready (daEnKuribo_c::StateID_EatOut_Ready) */
static void kb_initializeState_EatOut_Ready(GM_CTX) {
    R(0) = 2;
    gm_set_u8(R(3) + 876, R(0));
    R(3) = R(3) + 328;
    hle_removeFromList__13ActivePhysicsFv(ctx, base); return;
}

/* 0x80A56D40: finalizeState_EatOut_Ready (daEnKuribo_c::StateID_EatOut_Ready) */
static void kb_finalizeState_EatOut_Ready(GM_CTX) {
}

/* 0x80A56D50: executeState_EatOut_Ready (daEnKuribo_c::StateID_EatOut_Ready) */
static void kb_executeState_EatOut_Ready(GM_CTX) {
    I2_FN(0x80A56D50u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 872);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 4;
        gm_set_u8(R(3) + 876, R(0));
        R(3) = R(3) + 328;
        BL(0x80A56D80u, hle_ActivePhysics_AddToList);
        R(0) = gm_u32(R(31) + 4);
        R(4) = 0x80360000u;
        R(6) = 16;
        R(3) = R(31);
        R(0) = rotl32(R(0), 13) & 0x6u;
        R(4) = D_80358104;
        R(5) = R(31) + R(0);
        gm_set_u16(R(5) + 1284, R(6));
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A56DB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A56DD0: initializeState_Dokan_Down (daEnKuribo_c::StateID_Dokan_Down) - (gm_en_enemies.c, kuribo_state_dokandown_init_56dd0: daEnKuribo_c StateID_Dokan_Down initialise: speeds +232..+244 and +252 zeroed, +248 = the global float 0x8042B4D0, the animation "walk" (0x80AF7E1C) bound to the model +1348 through +1412 at a constant rate) */
static void kb_initializeState_Dokan_Down(GM_CTX) {
    I2_FN(0x80A56DD0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    R(5) = 0x80430000u;
    LFS(1, KB_RO_28BC);
    R(4) = KB_DATA_7E1C;
    LFS(0, D_8042B4D0);
    NV_R(30, R(3));
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + AC_SPEED_Y, 1);
    STFS(R(3) + AC_SPEED_Z, 1);
    STFS(R(3) + 244, 1);
    STFS(R(3) + 248, 0);
    STFS(R(3) + 252, 1);
    R(3) = R(3) + 1344;
    BL(0x80A56E20u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80A56E38u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80AD0000u);
    R(3) = R(30) + 1348;
    LFS(1, KB_RO_28D8);
    R(4) = R(30) + 1412;
    BL(0x80A56E4Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, KB_RO_28D8);
    R(3) = R(30) + 1412;
    BL(0x80A56E58u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x80A56E70: finalizeState_Dokan_Down (daEnKuribo_c::StateID_Dokan_Down) - (gm_en_enemies.c, kuribo_state_dokandown_final_56e70: daEnKuribo_c StateID_Dokan_Down finalise: empty) */
static void kb_finalizeState_Dokan_Down(GM_CTX) {
}

/* 0x80A56E80: executeState_Dokan_Down (daEnKuribo_c::StateID_Dokan_Down) - (gm_en_enemies.c, kuribo_state_dokandown_exec_56e80: daEnKuribo_c StateID_Dokan_Down execute: plays the animation (model vfunc +28), calcSpeedY, posMove, EnBgCheck; on the ground pos.z = a constant, flag 0x10000 of +1276 cleared and the base state 0x803534EC; then WaterCheck at the position) */
static void kb_executeState_Dokan_Down(GM_CTX) {
    I2_FN(0x80A56E80u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A56EA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A56EB0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A56EB8u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x80A56EC0u, hle_SomeStrangeModification);
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 1276);
        R(3) = 0x80AD0000u;
        LFS(0, KB_RO_2900);
        R(4) = 0x80350000u;
        R(0) = R(0) & 0xFFFEFFFFu;
        STFS(R(31) + AC_POS_Z, 0);
        R(3) = R(31);
        R(4) = D_803534EC;
        gm_set_u32(R(31) + 1276, R(0));
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A56EFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(4) = 0x80AD0000u;
    R(3) = R(31);
    LFS(1, KB_RO_28B8);
    R(4) = R(31) + 172;
    BL(0x80A56F10u, hle_DoStuffAndMarkDead);
}

/* 0x80A56F30: initializeState_Auto_Walk (daEnKuribo_c::StateID_Auto_Walk) - (gm_en_enemies.c, kuribo_state_autowalk_init_56f30: daEnKuribo_c StateID_Auto_Walk initialise: the "walk" animation; by the kind +2162 the speed x/y from the tables 0x80AD2908/0x80AD2918 and a target point +2152/+2156 = position + 0x80AD2928/0x80AD2938; direction +840 = 1 for kind 2, 0 for kind 3, else toward the furthest player; rot.y from the table 0x8042C1A4) */
static void kb_initializeState_Auto_Walk(GM_CTX) {
    I2_FN(0x80A56F30u);
    gptr sp = gm_frame_sp;
    int skip_80A5700C = 0;
    int skip_80A5701C = 0;
    R(4) = KB_DATA_7E1C;
    NV_R(31, KB_RO_2878);
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x80A56F60u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80A56F78u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, KB_RO_28D8);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x80A56F88u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, KB_RO_28D8);
    R(3) = R(30) + 1412;
    BL(0x80A56F94u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = gm_u16(R(30) + 2162);
    R(4) = KB_RO_2928;
    LFS(4, KB_RO_28BC);
    R(3) = KB_RO_2938;
    R(7) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(3, R(30) + AC_POS_X);
    LFS(2, R(4) + R(7));
    R(6) = KB_RO_2918;
    LFS(1, R(30) + AC_POS_Y);
    R(5) = KB_RO_2908;
    FS(2, F(3) + F(2));
    LFS(0, R(3) + R(7));
    LFS(3, R(6) + R(7));
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    FS(0, F(1) + F(0));
    LFS(1, R(5) + R(7));
    STFS(R(30) + AC_SPEED_X, 1);
    STFS(R(30) + AC_SPEED_Y, 3);
    STFS(R(30) + AC_SPEED_Z, 4);
    STFS(R(30) + 2152, 2);
    STFS(R(30) + 2156, 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(0), 0x3u);
        if (!CR_BIT(ctx, 2)) skip_80A5700C = 1;
        if (!skip_80A5700C) {
            R(0) = 0;
            gm_set_u8(R(30) + 840, R(0));
            skip_80A5701C = 1;
        }
    }
    if (!skip_80A5700C && !skip_80A5701C) {
        R(0) = 1;
        gm_set_u8(R(30) + 840, R(0));
        skip_80A5701C = 1;
    }
    if (!skip_80A5701C) {
        R(3) = R(30);
        R(4) = R(30) + 172;
        BL(0x80A57018u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
        gm_set_u8(R(30) + 840, R(3));
    }
    R(0) = gm_u8(R(30) + 840);
    R(3) = D_8042C1A4;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = (uint32_t)gm_s16(R(3) + R(0));
    gm_set_u16(R(30) + AC_ANGLE_Y, R(0));
}

/* 0x80A57050: finalizeState_Auto_Walk (daEnKuribo_c::StateID_Auto_Walk) - (gm_en_enemies.c, kuribo_state_autowalk_final_57050: daEnKuribo_c StateID_Auto_Walk finalise: empty) */
static void kb_finalizeState_Auto_Walk(GM_CTX) {
}

/* 0x80A57060: executeState_Auto_Walk (daEnKuribo_c::StateID_Auto_Walk) - (gm_en_enemies.c, kuribo_state_autowalk_exec_57060: daEnKuribo_c StateID_Auto_Walk execute: plays the animation and moves (posMove) until the target +2152/+2156 is reached in the kind's direction (+2162: 0 up, 1 down, 2 left, 3 right), then snaps to it, pos.z = a constant plus a step times the settings nybble 24-27, flag 0x8 of +376, and goes to Dokan_Down 0x80B181F0 for kind 1, else clears 0x10000 of +1276 and goes to the base state 0x803534EC) */
static void kb_executeState_Auto_Walk(GM_CTX) {
    I2_FN(0x80A57060u);
    gptr sp = gm_frame_sp;
    int skip_80A57110 = 0;
    int skip_80A5712C = 0;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A57088u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A57090u, hle_doSpriteMovement);
    R(0) = gm_u16(R(31) + 2162);
    R(3) = 0;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(0), 0x2u);
            if (!CR_BIT(ctx, 2)) skip_80A57110 = 1;
            if (!skip_80A57110) {
                LFS(1, R(31) + AC_POS_X);
                LFS(0, R(31) + 2152);
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (!CR_BIT(ctx, 2)) skip_80A5712C = 1;
                if (!skip_80A5712C) {
                    STFS(R(31) + AC_POS_X, 0);
                    R(3) = 1;
                    skip_80A5712C = 1;
                }
            }
        }
        if (!skip_80A57110 && !skip_80A5712C) {
            LFS(1, R(31) + AC_POS_Y);
            LFS(0, R(31) + 2156);
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) skip_80A5712C = 1;
            if (!skip_80A5712C) {
                STFS(R(31) + AC_POS_Y, 0);
                R(3) = 1;
                skip_80A5712C = 1;
            }
        }
    }
    if (!skip_80A57110 && !skip_80A5712C) {
        LFS(1, R(31) + AC_POS_Y);
        LFS(0, R(31) + 2156);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) skip_80A5712C = 1;
        if (!skip_80A5712C) {
            STFS(R(31) + AC_POS_Y, 0);
            R(3) = 1;
            skip_80A5712C = 1;
        }
    }
    if (!skip_80A5712C) {
        LFS(1, R(31) + AC_POS_X);
        LFS(0, R(31) + 2152);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            STFS(R(31) + AC_POS_X, 0);
            R(3) = 1;
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 4);
        R(5) = 0x43300000u;
        R(6) = 0x80AD0000u;
        R(4) = 0x80AD0000u;
        R(0) = rotl32(R(0), 8) & 0xFu;
        gm_set_u32(sp + 12, R(0));
        R(0) = gm_u16(R(31) + 2162);
        R(3) = 0x80AD0000u;
        gm_set_u32(sp + 8, R(5));
        { uint32_t ea_ = KB_RO_28C8; FU(2) = ld64(base, ea_); }
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
        LFS(1, KB_RO_28C4);
        FS(2, F(0) - F(2));
        R(0) = gm_u32(R(31) + 376);
        LFS(0, KB_RO_2900);
        R(0) = R(0) | 0x8u;
        gm_set_u32(R(31) + 376, R(0));
        FS(1, F(1) * F(2));
        FS(0, F(0) + F(1));
        STFS(R(31) + AC_POS_Z, 0);
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = KB_BSS_81F0;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A571A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(0) = gm_u32(R(31) + 1276);
            R(4) = 0x80350000u;
            R(3) = R(31);
            R(0) = R(0) & 0xFFFEFFFFu;
            gm_set_u32(R(31) + 1276, R(0));
            R(4) = D_803534EC;
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A571D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A571F0: (by use) calls checkFootEnm, fn_800976B0; 1 virtual / pointer call */
static void kb_f71F0(GM_CTX) {
    I2_FN(0x80A571F0u);
    int skip_80A5728C = 0;
    int skip_80A57294 = 0;
    int skip_80A572BC = 0;
    int skip_80A57300 = 0;
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 2160);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(3) + 492;
            BL(0x80A5726Cu, checkFootEnm__5dBc_cFv_80072BC0);
            NV_R(31, R(3));
            R(3) = R(30);
            R(4) = R(30) + 172;
            BL(0x80A5727Cu, hle_fn_800976B0);
            R(0) = R(31) & 0x18000u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) skip_80A5728C = 1;
            if (!skip_80A5728C) {
                R(0) = 0;
                skip_80A57294 = 1;
            }
        }
        if (!skip_80A5728C && !skip_80A57294) {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
            if (CR_BIT(ctx, 2)) skip_80A572BC = 1;
            if (!skip_80A572BC) {
                cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
                if (CR_BIT(ctx, 2)) skip_80A57300 = 1;
                if (!skip_80A57300) {
                    return;
                }
            }
        }
    }
    if (!skip_80A5728C && !skip_80A57294 && !skip_80A572BC && !skip_80A57300) {
        R(4) = 0x80AD0000u;
        R(5) = 0x80430000u;
        LFS(0, KB_RO_28C4);
        LFS(1, R(3) + AC_POS_Y);
        R(4) = gm_u32(D_80429E00);
        FS(0, F(1) - F(0));
        LFS(1, R(4) + 60);
        cr_fcmp(ctx, 0, F(0), F(1));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(0) = 1;
        gm_set_u8(R(3) + 2160, R(0));
        return;
    }
    if (!skip_80A57294 && !skip_80A572BC && !skip_80A57300) {
        R(0) = cntlzw(R(31));
        R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    }
    if (!skip_80A572BC && !skip_80A57300) {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = 3;
            R(0) = 0;
            gm_set_u8(R(30) + 2160, R(3));
            gm_set_u32(R(30) + 2140, R(0));
            return;
        }
        R(0) = 2;
        gm_set_u8(R(30) + 2160, R(0));
        return;
    }
    if (!skip_80A57300) {
        R(3) = R(3) + 492;
        BL(0x80A572C4u, checkFootEnm__5dBc_cFv_80072BC0);
        NV_R(31, R(3));
        R(3) = R(30);
        R(4) = R(30) + 172;
        BL(0x80A572D4u, hle_fn_800976B0);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        R(0) = 0;
        if (CR_BIT(ctx, 2)) {
            R(0) = 1;
        }
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(3) = 3;
        R(0) = 0;
        gm_set_u8(R(30) + 2160, R(3));
        gm_set_u32(R(30) + 2140, R(0));
        return;
    }
    R(3) = R(3) + 492;
    BL(0x80A57308u, checkFootEnm__5dBc_cFv_80072BC0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        R(0) = 0;
        LFS(0, KB_RO_28BC);
        R(4) = 0x80350000u;
        STFS(R(30) + AC_SPEED_Y, 0);
        R(3) = R(30);
        R(4) = D_803534EC;
        gm_set_u16(R(30) + AC_ANGLE_X, R(0));
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A57340u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(30);
    R(4) = R(30) + 172;
    BL(0x80A5734Cu, hle_fn_800976B0);
}

/* 0x80A57370: vf5C (vtable + 0x5C) (dEn_c's slot: _vf5C) - (gm_en_enemies.c, kuribo_vcall_2a4_57370: shared walker slot +92 (daEnKuribo_c and two other classes): a tail call to the actor's own vfunc +676) */
static void kb_vf5C(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 676);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A57380: vf244 (vtable + 0x244) (dEn_c's slot: _vf244) */
static void kb_vf244(GM_CTX) {
    R(3) = gm_u32(R(3) + 1520);
}

/* 0x80A57390: vf240 (vtable + 0x240) (dEn_c's slot: _vf240) */
static void kb_vf240(GM_CTX) {
    I2_FN(0x80A57390u);
    R(4) = 0x80AD0000u;
    LFS(1, KB_RO_28D8);
    NV_R(31, R(3));
    R(3) = R(3) + 1412;
    BL(0x80A573B4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(0, R(31) + 1524);
    R(0) = 0;
    STFS(R(31) + AC_SPEED_X, 0);
    gm_set_u32(R(31) + 1520, R(0));
}

/* 0x80A573E0: vf23C (vtable + 0x23C) (dEn_c's slot: _vf23C) */
static void kb_vf23C(GM_CTX) {
    I2_FN(0x80A573E0u);
    R(4) = 0x80AD0000u;
    LFS(1, KB_RO_28E4);
    NV_R(31, R(3));
    R(3) = R(3) + 1412;
    BL(0x80A57404u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(31) + AC_SPEED_X);
    R(3) = 0x80AD0000u;
    LFS(0, KB_RO_28BC);
    R(0) = 1;
    STFS(R(31) + 1524, 1);
    STFS(R(31) + AC_SPEED_X, 0);
    STFS(R(31) + AC_SPEED_Y, 0);
    STFS(R(31) + AC_SPEED_Z, 0);
    gm_set_u32(R(31) + 1520, R(0));
}

/* 0x80A57440: vf2E0 (vtable + 0x2E0) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, kuribo_empty_57440: shared walker slot +736: empty) */
static void kb_vf2E0(GM_CTX) {
}

/* 0x80A57450: vf2DC (vtable + 0x2DC) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, kuribo_play_anims_57450: shared walker slot +732: the model +1348 vfunc +28, then the texture-pattern anim +1472 vfunc +20) */
static void kb_vf2DC(GM_CTX) {
    I2_FN(0x80A57450u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A57478u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1472);
    R(3) = R(31) + 1472;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A5748Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A574A0: vf2C4 (vtable + 0x2C4) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, kuribo_draw_model_574a0: shared walker slot +708: a tail call to the model +1348 vfunc +20) */
static void kb_vf2C4(GM_CTX) {
    { uint32_t ea_ = R(3) + 1348; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A574B0: vf2C0 (vtable + 0x2C0) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, kuribo_empty_574b0: shared walker slot +704: empty) */
static void kb_vf2C0(GM_CTX) {
}

/* 0x80A574C0: playEnemyDownSound2 (vtable + 0x210) (dEn_c's slot: playEnemyDownSound2) */
static void kb_playEnemyDownSound2(GM_CTX) {
    I2_FN(0x80A574C0u);
    gptr sp = gm_frame_sp;
    R(4) = R(3);
    R(3) = sp + 16;
    NV_R(30, R(5));
    BL(0x80A574E4u, hle_Actor_GetVec3WithValuesAdded);
    R(3) = R(30);
    BL(0x80A574ECu, getRemotePlayer__6dAudioFi_80069530);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    NV_R(30, gm_u32(D_80429D5C));
    R(3) = sp + 8;
    R(4) = sp + 16;
    BL(0x80A57504u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(6) = R(31);
    R(5) = sp + 8;
    R(4) = 371;
    BL(0x80A57518u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x80A57530: vf2B4 (vtable + 0x2B4) (past dEn_c's slots: the class's own) */
static void kb_vf2B4(GM_CTX) {
    fn_800A0FB0(ctx, base); return;
}

/* 0x80A57540: vf2B0 (vtable + 0x2B0) (past dEn_c's slots: the class's own) */
static void kb_vf2B0(GM_CTX) {
    R(5) = 1;
    killByDieFall__5dEn_cFP13dStageActor_c_800A1190(ctx, base); return;
}

/* 0x80A57550: vf2E8 (vtable + 0x2E8) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, kuribo_vcall_2e4_57550: daEnKuribo_c slot +744: a tail call to the actor's own vfunc +740) */
static void kb_vf2E8(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 740);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A57560: vf2E4 (vtable + 0x2E4) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, kuribo_in_down_or_autowalk_57560: daEnKuribo_c slot +740: 1 when the current state is Auto_Walk 0x80B181B0 or Down 0x80B18170, else 0) */
static void kb_vf2E4(GM_CTX) {
    I2_FN(0x80A57560u);
    NV_R(31, 1);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A57590u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = KB_BSS_81B0;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A575A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A575CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = KB_BSS_8170;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A575E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            NV_R(31, 0);
        }
    }
    R(3) = R(31);
}

/* 0x80A57620: vf2EC (vtable + 0x2EC) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, kuribo_ret1_57620: daEnKuribo_c slot +748: returns 1) */
static void kb_vf2EC(GM_CTX) {
    R(3) = 1;
}

/* 0x80A57630: dtor (vtable + 0x48) - (gm_en_enemies.c, kuribo_dtor_57630: daEnKuribo_c destructor: the level effects +1824 and +1528 cleaned up and destroyed, the anmTexPat_c +1472, anim +1412, model +1348, heap allocator +1316, then dEn_c's destructor; freed when r4 > 0) */
static void kb_dtor(GM_CTX) {
    I2_FN(0x80A57630u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(3); R(31) = a_ + 0x720u; ctx->xer_ca = R(31) < a_; }
            CR0(ctx, R(31));
            if (!CR_BIT(ctx, 2)) {
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0x80330000u;
                    R(3) = R(31);
                    R(4) = D_80329958;
                    gm_set_u32(R(31) + 0, R(4));
                    BL(0x80A5767Cu, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
                    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = R(31);
                        R(4) = 0;
                        BL(0x80A57690u, hle___dt__Q23EGG6EffectFv);
                    }
                }
            }
            { uint32_t a_ = R(29); R(31) = a_ + 0x5F8u; ctx->xer_ca = R(31) < a_; }
            CR0(ctx, R(31));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0x80330000u;
                R(3) = R(31);
                R(4) = D_80329958;
                gm_set_u32(R(31) + 0, R(4));
                BL(0x80A576ACu, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
                cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(31);
                    R(4) = 0;
                    BL(0x80A576C0u, hle___dt__Q23EGG6EffectFv);
                }
            }
            R(3) = R(29) + 1472;
            R(4) = -1;
            BL(0x80A576CCu, hle___dt__Q23m3d11anmTexPat_cFv);
            { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80A576DCu, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(29) + 1348;
            R(4) = -1;
            BL(0x80A576E8u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(29) + 1316;
            R(4) = -1;
            BL(0x80A576F4u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(29);
            R(4) = 0;
            BL(0x80A57700u, hle___dt__5dEn_cFv);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80A57710u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80A57730: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, kuribo_static_init_57730: static initialiser of daEnKuribo_c: its state objects Born_Split1 0x80B180B0, Born_Split2 0x80B180F0, BlockAppear 0x80B18130, Down 0x80B18170, Auto_Walk 0x80B181B0, Dokan_Down 0x80B181F0, EatOut_Ready 0x80B18230 from the function table 0x80AF812C, each named (0x80AF822C..) and registered for destruction) */
static void kb_staticInit(GM_CTX) {
    I2_FN(0x80A57730u);
    gptr sp = gm_frame_sp;
    NV_R(28, 0x80AF0000u);
    NV_R(29, 0x80B20000u);
    NV_R(28, KB_PROFILE);
    R(3) = KB_PTMF;
    NV_R(27, gm_u32(KB_PTMF));
    R(6) = KB_PTMF + 12;
    R(5) = KB_PTMF + 24;
    R(12) = gm_u32(KB_PTMF + 4);
    NV_R(29, KB_BSS_80A0);
    R(11) = gm_u32(KB_PTMF + 8);
    R(4) = KB_STR_BORN_SPLIT1;
    R(10) = gm_u32(KB_PTMF + 12);
    R(3) = KB_BSS_80B0;
    R(9) = gm_u32(KB_PTMF + 16);
    R(8) = gm_u32(KB_PTMF + 20);
    R(7) = gm_u32(KB_PTMF + 24);
    R(6) = gm_u32(KB_PTMF + 28);
    R(0) = gm_u32(KB_PTMF + 32);
    gm_set_u32(sp + 224, R(27));
    gm_set_u32(sp + 228, R(12));
    gm_set_u32(sp + 232, R(11));
    gm_set_u32(sp + 236, R(10));
    gm_set_u32(sp + 240, R(9));
    gm_set_u32(sp + 244, R(8));
    gm_set_u32(sp + 248, R(7));
    gm_set_u32(sp + 252, R(6));
    gm_set_u32(sp + 256, R(0));
    BL(0x80A577B4u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B00000u);
    R(3) = KB_BSS_80B0;
    NV_R(27, gm_u32(sp + 248));
    NV_R(30, KB_DATA_8320);
    R(12) = gm_u32(sp + 252);
    NV_R(31, 0x80A50000u);
    R(11) = gm_u32(sp + 256);
    R(4) = D_80A57CA0;
    R(10) = gm_u32(sp + 236);
    R(5) = KB_BSS_80A0;
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(KB_BSS_80B0, R(30));
    gm_set_u32(KB_BSS_80BC, R(27));
    gm_set_u32(KB_BSS_80C0, R(12));
    gm_set_u32(KB_BSS_80C4, R(11));
    gm_set_u32(KB_BSS_80C8, R(10));
    gm_set_u32(KB_BSS_80CC, R(9));
    gm_set_u32(KB_BSS_80D0, R(8));
    gm_set_u32(KB_BSS_80D4, R(7));
    gm_set_u32(KB_BSS_80D8, R(6));
    gm_set_u32(KB_BSS_80DC, R(0));
    BL(0x80A5781Cu, __register_global_object_809A2E40);
    R(3) = KB_PTMF + 36;
    R(6) = KB_PTMF + 48;
    R(5) = KB_PTMF + 60;
    NV_R(27, gm_u32(KB_PTMF + 36));
    R(12) = gm_u32(KB_PTMF + 40);
    R(4) = KB_STR_BORN_SPLIT2;
    R(11) = gm_u32(KB_PTMF + 44);
    R(3) = KB_BSS_80F0;
    R(10) = gm_u32(KB_PTMF + 48);
    R(9) = gm_u32(KB_PTMF + 52);
    R(8) = gm_u32(KB_PTMF + 56);
    R(7) = gm_u32(KB_PTMF + 60);
    R(6) = gm_u32(KB_PTMF + 64);
    R(0) = gm_u32(KB_PTMF + 68);
    gm_set_u32(sp + 188, R(27));
    gm_set_u32(sp + 192, R(12));
    gm_set_u32(sp + 196, R(11));
    gm_set_u32(sp + 200, R(10));
    gm_set_u32(sp + 204, R(9));
    gm_set_u32(sp + 208, R(8));
    gm_set_u32(sp + 212, R(7));
    gm_set_u32(sp + 216, R(6));
    gm_set_u32(sp + 220, R(0));
    BL(0x80A5787Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = KB_BSS_80F0;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = D_80A57CA0;
    R(11) = gm_u32(sp + 220);
    R(5) = KB_BSS_80E0;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(KB_BSS_80F0, R(30));
    gm_set_u32(KB_BSS_80FC, R(27));
    gm_set_u32(KB_BSS_8100, R(12));
    gm_set_u32(KB_BSS_8104, R(11));
    gm_set_u32(KB_BSS_8108, R(10));
    gm_set_u32(KB_BSS_810C, R(9));
    gm_set_u32(KB_BSS_8110, R(8));
    gm_set_u32(KB_BSS_8114, R(7));
    gm_set_u32(KB_BSS_8118, R(6));
    gm_set_u32(KB_BSS_811C, R(0));
    BL(0x80A578D8u, __register_global_object_809A2E40);
    R(3) = KB_PTMF + 72;
    R(6) = KB_PTMF + 84;
    R(5) = KB_PTMF + 96;
    NV_R(27, gm_u32(KB_PTMF + 72));
    R(12) = gm_u32(KB_PTMF + 76);
    R(4) = KB_STR_BLOCKAPPEAR;
    R(11) = gm_u32(KB_PTMF + 80);
    R(3) = KB_BSS_8130;
    R(10) = gm_u32(KB_PTMF + 84);
    R(9) = gm_u32(KB_PTMF + 88);
    R(8) = gm_u32(KB_PTMF + 92);
    R(7) = gm_u32(KB_PTMF + 96);
    R(6) = gm_u32(KB_PTMF + 100);
    R(0) = gm_u32(KB_PTMF + 104);
    gm_set_u32(sp + 152, R(27));
    gm_set_u32(sp + 156, R(12));
    gm_set_u32(sp + 160, R(11));
    gm_set_u32(sp + 164, R(10));
    gm_set_u32(sp + 168, R(9));
    gm_set_u32(sp + 172, R(8));
    gm_set_u32(sp + 176, R(7));
    gm_set_u32(sp + 180, R(6));
    gm_set_u32(sp + 184, R(0));
    BL(0x80A57938u, hle___ct__12dStateBase_cFPCc);
    R(3) = KB_BSS_8130;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = D_80A57CA0;
    R(11) = gm_u32(sp + 184);
    R(5) = KB_BSS_8120;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(KB_BSS_8130, R(30));
    gm_set_u32(KB_BSS_813C, R(27));
    gm_set_u32(KB_BSS_8140, R(12));
    gm_set_u32(KB_BSS_8144, R(11));
    gm_set_u32(KB_BSS_8148, R(10));
    gm_set_u32(KB_BSS_814C, R(9));
    gm_set_u32(KB_BSS_8150, R(8));
    gm_set_u32(KB_BSS_8154, R(7));
    gm_set_u32(KB_BSS_8158, R(6));
    gm_set_u32(KB_BSS_815C, R(0));
    BL(0x80A57994u, __register_global_object_809A2E40);
    R(3) = KB_PTMF + 108;
    R(6) = KB_PTMF + 120;
    R(5) = KB_PTMF + 132;
    NV_R(27, gm_u32(KB_PTMF + 108));
    R(12) = gm_u32(KB_PTMF + 112);
    R(4) = KB_STR_DOWN;
    R(11) = gm_u32(KB_PTMF + 116);
    R(3) = KB_BSS_8170;
    R(10) = gm_u32(KB_PTMF + 120);
    R(9) = gm_u32(KB_PTMF + 124);
    R(8) = gm_u32(KB_PTMF + 128);
    R(7) = gm_u32(KB_PTMF + 132);
    R(6) = gm_u32(KB_PTMF + 136);
    R(0) = gm_u32(KB_PTMF + 140);
    gm_set_u32(sp + 116, R(27));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80A579F4u, hle___ct__12dStateBase_cFPCc);
    R(3) = KB_BSS_8170;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = D_80A57CA0;
    R(11) = gm_u32(sp + 148);
    R(5) = KB_BSS_8160;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(KB_BSS_8170, R(30));
    gm_set_u32(KB_BSS_817C, R(27));
    gm_set_u32(KB_BSS_8180, R(12));
    gm_set_u32(KB_BSS_8184, R(11));
    gm_set_u32(KB_BSS_8188, R(10));
    gm_set_u32(KB_BSS_818C, R(9));
    gm_set_u32(KB_BSS_8190, R(8));
    gm_set_u32(KB_BSS_8194, R(7));
    gm_set_u32(KB_BSS_8198, R(6));
    gm_set_u32(KB_BSS_819C, R(0));
    BL(0x80A57A50u, __register_global_object_809A2E40);
    R(3) = KB_PTMF + 144;
    R(6) = KB_PTMF + 156;
    R(5) = KB_PTMF + 168;
    NV_R(27, gm_u32(KB_PTMF + 144));
    R(12) = gm_u32(KB_PTMF + 148);
    R(4) = KB_STR_AUTO_WALK;
    R(11) = gm_u32(KB_PTMF + 152);
    R(3) = KB_BSS_81B0;
    R(10) = gm_u32(KB_PTMF + 156);
    R(9) = gm_u32(KB_PTMF + 160);
    R(8) = gm_u32(KB_PTMF + 164);
    R(7) = gm_u32(KB_PTMF + 168);
    R(6) = gm_u32(KB_PTMF + 172);
    R(0) = gm_u32(KB_PTMF + 176);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A57AB0u, hle___ct__12dStateBase_cFPCc);
    R(3) = KB_BSS_81B0;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = D_80A57CA0;
    R(11) = gm_u32(sp + 112);
    R(5) = KB_BSS_81A0;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(KB_BSS_81B0, R(30));
    gm_set_u32(KB_BSS_81BC, R(27));
    gm_set_u32(KB_BSS_81C0, R(12));
    gm_set_u32(KB_BSS_81C4, R(11));
    gm_set_u32(KB_BSS_81C8, R(10));
    gm_set_u32(KB_BSS_81CC, R(9));
    gm_set_u32(KB_BSS_81D0, R(8));
    gm_set_u32(KB_BSS_81D4, R(7));
    gm_set_u32(KB_BSS_81D8, R(6));
    gm_set_u32(KB_BSS_81DC, R(0));
    BL(0x80A57B0Cu, __register_global_object_809A2E40);
    R(3) = KB_PTMF + 180;
    R(6) = KB_PTMF + 192;
    R(5) = KB_PTMF + 204;
    NV_R(27, gm_u32(KB_PTMF + 180));
    R(12) = gm_u32(KB_PTMF + 184);
    R(4) = KB_STR_DOKAN_DOWN;
    R(11) = gm_u32(KB_PTMF + 188);
    R(3) = KB_BSS_81F0;
    R(10) = gm_u32(KB_PTMF + 192);
    R(9) = gm_u32(KB_PTMF + 196);
    R(8) = gm_u32(KB_PTMF + 200);
    R(7) = gm_u32(KB_PTMF + 204);
    R(6) = gm_u32(KB_PTMF + 208);
    R(0) = gm_u32(KB_PTMF + 212);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A57B6Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = KB_BSS_81F0;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80A57CA0;
    R(11) = gm_u32(sp + 76);
    R(5) = KB_BSS_81E0;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(KB_BSS_81F0, R(30));
    gm_set_u32(KB_BSS_81FC, R(27));
    gm_set_u32(KB_BSS_8200, R(12));
    gm_set_u32(KB_BSS_8204, R(11));
    gm_set_u32(KB_BSS_8208, R(10));
    gm_set_u32(KB_BSS_820C, R(9));
    gm_set_u32(KB_BSS_8210, R(8));
    gm_set_u32(KB_BSS_8214, R(7));
    gm_set_u32(KB_BSS_8218, R(6));
    gm_set_u32(KB_BSS_821C, R(0));
    BL(0x80A57BC8u, __register_global_object_809A2E40);
    R(3) = KB_PTMF + 216;
    R(6) = KB_PTMF + 228;
    R(5) = KB_PTMF + 240;
    NV_R(27, gm_u32(KB_PTMF + 216));
    R(12) = gm_u32(KB_PTMF + 220);
    R(4) = KB_STR_EATOUT_READY;
    R(11) = gm_u32(KB_PTMF + 224);
    R(3) = KB_BSS_8230;
    R(10) = gm_u32(KB_PTMF + 228);
    R(9) = gm_u32(KB_PTMF + 232);
    R(8) = gm_u32(KB_PTMF + 236);
    R(7) = gm_u32(KB_PTMF + 240);
    R(6) = gm_u32(KB_PTMF + 244);
    R(0) = gm_u32(KB_PTMF + 248);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A57C28u, hle___ct__12dStateBase_cFPCc);
    R(3) = KB_BSS_8230;
    NV_R(28, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = D_80A57CA0;
    R(10) = gm_u32(sp + 20);
    R(5) = KB_BSS_8220;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(KB_BSS_8230, R(30));
    gm_set_u32(KB_BSS_823C, R(28));
    gm_set_u32(KB_BSS_8240, R(12));
    gm_set_u32(KB_BSS_8244, R(11));
    gm_set_u32(KB_BSS_8248, R(10));
    gm_set_u32(KB_BSS_824C, R(9));
    gm_set_u32(KB_BSS_8250, R(8));
    gm_set_u32(KB_BSS_8254, R(7));
    gm_set_u32(KB_BSS_8258, R(6));
    gm_set_u32(KB_BSS_825C, R(0));
    BL(0x80A57C84u, __register_global_object_809A2E40);
    R(11) = sp + 288;
}

/* ================================================================== daEnLandBarrel_c (lbr, linked 0x80A57E20-0x80A598AF) */

/* 0x80A57E20: the profile's build (EN_LANDBARREL): new daEnLandBarrel_c, its constructor inlined */
static void lbr_build(GM_CTX) {
    I2_FN(0x80A57E20u);
    R(3) = 1400;
    BL(0x80A57E3Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A57E4Cu, hle___ct__5dEn_cFv);
        R(4) = 0x80B00000u;
        R(3) = R(30) + 1316;
        R(4) = LBR_VTABLE;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80A57E60u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80A57E70u, hle_fn_8016A2F0);
        gm_set_u32(R(30) + 1372, R(31));
        gm_set_u32(R(30) + 1376, R(31));
    }
    R(3) = R(30);
}

/* 0x80A57EA0: create (vtable + 0x8) */
static void lbr_create(GM_CTX) {
    I2_FN(0x80A57EA0u);
    NV_R(31, LBR_RO_2950);
    NV_R(30, R(3));
    BL(0x80A57ECCu, hle_fn_3_B5260);
    LFS(3, LBR_RO_29C0);
    R(0) = 16384;
    LFS(2, LBR_RO_29C4);
    R(4) = R(30);
    LFS(1, LBR_RO_29C8);
    R(3) = R(30) + 492;
    LFS(0, LBR_RO_29CC);
    R(5) = LBR_RO_295C;
    STFS(R(30) + AC_SCALE_X, 3);
    R(6) = LBR_RO_2950;
    R(7) = LBR_RO_2968;
    STFS(R(30) + AC_SCALE_Y, 3);
    STFS(R(30) + AC_SCALE_Z, 3);
    gm_set_u16(R(30) + AC_ANGLE_Y, R(0));
    STFS(R(30) + 208, 2);
    STFS(R(30) + 212, 1);
    STFS(R(30) + 216, 2);
    STFS(R(30) + 800, 2);
    STFS(R(30) + 804, 1);
    STFS(R(30) + 792, 0);
    STFS(R(30) + 796, 0);
    BL(0x80A57F24u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(3) = R(30);
    BL(0x80A57F2Cu, hle_fn_3_B5BD0);
    R(4) = R(30);
    R(3) = R(30) + 328;
    R(5) = LBR_RO_2980;
    BL(0x80A57F3Cu, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 328;
    BL(0x80A57F44u, hle_ActivePhysics_AddToList);
    R(0) = gm_u8(R(30) + 840);
    R(4) = LBR_RO_2978;
    LFS(4, R(30) + AC_POS_X);
    R(3) = R(30) + 492;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(3, R(30) + AC_POS_Y);
    LFS(1, R(4) + R(0));
    LFS(0, LBR_RO_29B8);
    LFS(2, R(30) + AC_POS_Z);
    FS(31, F(1) * F(0));
    STFS(R(30) + 1380, 4);
    STFS(R(30) + 1384, 3);
    STFS(R(30) + 1388, 2);
    BL(0x80A57F7Cu, checkFootEnm__5dBc_cFv_80072BC0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, LBR_RO_29C4);
        R(4) = 0x80B20000u;
        LFS(1, LBR_RO_29D0);
        R(3) = R(30);
        STFS(R(30) + 244, 31);
        R(4) = LBR_BSS_8330;
        STFS(R(30) + 248, 1);
        STFS(R(30) + 252, 0);
        STFS(R(30) + AC_SPEED_X, 31);
        STFS(R(30) + AC_SPEED_Y, 0);
        STFS(R(30) + AC_SPEED_Z, 0);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A57FC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        LFS(1, LBR_RO_29C4);
        R(4) = 0x80B20000u;
        LFS(0, LBR_RO_29D0);
        R(3) = R(30);
        STFS(R(30) + 244, 1);
        R(4) = LBR_BSS_82B0;
        STFS(R(30) + 248, 0);
        STFS(R(30) + 252, 1);
        STFS(R(30) + AC_SPEED_X, 1);
        STFS(R(30) + AC_SPEED_Y, 0);
        STFS(R(30) + AC_SPEED_Z, 1);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A58000u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80A58030: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap */
static void lbr_f8030(GM_CTX) {
    I2_FN(0x80A58030u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80A58064u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = 0x80B00000u;
    R(3) = gm_u32(D_8042A038);
    NV_R(31, 0x80B00000u);
    R(5) = LBR_DATA_8364;
    R(4) = LBR_DATA_8378;
    R(3) = R(3) + 4;
    BL(0x80A58084u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(4) = LBR_DATA_8378;
    BL(0x80A58094u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1348;
    R(4) = sp + 8;
    R(5) = R(30) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A580B4u, hle_fn_8016A3A0);
    R(3) = R(30) + 1348;
    BL(0x80A580BCu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1316;
    BL(0x80A580C4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A580E0: execute (vtable + 0x20) */
static void lbr_execute(GM_CTX) {
    I2_FN(0x80A580E0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A58108u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A58110u, hle_fn_3_B53C0);
    R(3) = R(31);
    R(4) = 0;
    BL(0x80A5811Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
}

/* 0x80A58140: draw (vtable + 0x2C) */
static void lbr_draw(GM_CTX) {
    I2_FN(0x80A58140u);
    { uint32_t ea_ = R(3) + 1348; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A5815Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A58170: deleteReady (vtable + 0x38) */
static void lbr_deleteReady(GM_CTX) {
}

/* 0x80A58180: doDelete (vtable + 0x14) */
static void lbr_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80A58190: (by use) calls fn_80064AF0, PSMTXTrans, applyRotationY, applyRotationX, applyRotationZ, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf .. */
static void lbr_f8190(GM_CTX) {
    I2_FN(0x80A58190u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    R(5) = 1;
    LFS(1, LBR_RO_29C8);
    R(4) = sp + 20;
    NV_R(31, R(3));
    LFS(0, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_X);
    FS(0, F(1) + F(0));
    STFS(sp + 28, 2);
    STFS(sp + 32, 0);
    STFS(sp + 36, 3);
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
    gm_set_u16(sp + 20, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
    gm_set_u16(sp + 22, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    R(3) = sp + 28;
    gm_set_u16(sp + 24, R(0));
    BL(0x80A581F0u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80A58204u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 22);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A58218u, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 20);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A5822Cu, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A58240u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80A5824Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 220;
    BL(0x80A58258u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80A58264u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80A58280: Normal_VsEnHitCheck (vtable + 0xF4) */
static void lbr_Normal_VsEnHitCheck(GM_CTX) {
    I2_FN(0x80A58280u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(5) + 4);
    R(0) = gm_u16(R(4) + FB_PROF_NAME);
    cr_cmp_u(ctx, 0, R(0), 0x156u);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 1372);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u32(R(3) + 1372, R(0));
        } else {
            BL(0x80A582C0u, hle_fn_3_B5620);
            R(0) = 1;
            gm_set_u32(R(31) + 1372, R(0));
        }
    }
}

/* 0x80A582E0: Normal_VsPlHitCheck (vtable + 0xF8) */
static void lbr_Normal_VsPlHitCheck(GM_CTX) {
    I2_FN(0x80A582E0u);
    R(6) = 1;
    NV_R(31, R(5));
    NV_R(30, R(3));
    BL(0x80A58304u, hle_usedForDeterminingStatePress_or_playerCollision);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(31) + 4);
        R(4) = R(30);
        R(5) = 3;
        R(12) = gm_u32(R(3) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A58328u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30);
        BL(0x80A58330u, hle_fn_3_B5D60);
    }
}

/* 0x80A58350: Normal_VsYoshiHitCheck (vtable + 0xFC) */
static void lbr_Normal_VsYoshiHitCheck(GM_CTX) {
    I2_FN(0x80A58350u);
    R(6) = 1;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x80A5837Cu, hle_usedForDeterminingStatePress_or_playerCollision);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(29);
        R(4) = R(30);
        R(5) = R(31);
        BL(0x80A58394u, yoshiCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics_80095C80);
    }
}

/* 0x80A583B0: hitCallback_Shell (vtable + 0x12C) */
static void lbr_hitCallback_Shell(GM_CTX) {
    I2_FN(0x80A583B0u);
    R(4) = gm_u32(R(5) + 4);
    R(5) = 0;
    R(0) = gm_u16(R(4) + FB_PROF_NAME);
    cr_cmp_u(ctx, 0, R(0), 0x156u);
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A583D4u, hle_fn_3_B5D60);
        R(5) = 1;
    }
    R(3) = R(5);
}

/* 0x80A583F0: (by use) calls cvtSndObjctPos, startSound; 24 virtual / pointer calls */
static void lbr_f83F0(GM_CTX) {
    I2_FN(0x80A583F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, LBR_RO_2950);
    NV_R(30, R(4));
    NV_R(29, R(3));
    LFS(0, R(3) + AC_SPEED_Y);
    LFS(2, R(4) + AC_SPEED_Y);
    FU(3) = FU(0) & ~0x8000000000000000ull;
    LFS(1, R(3) + AC_POS_Y);
    FU(2) = FU(2) & ~0x8000000000000000ull;
    LFS(0, R(4) + AC_POS_Y);
    cr_fcmp(ctx, 0, F(1), F(0));
    F(31) = frsp(F(3));
    F(30) = frsp(F(2));
    if (CR_BIT(ctx, 1)) {
        { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A58464u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = LBR_BSS_82F0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A5847Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 916);
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 40);
        NV_R(28, rotl32(R(0), 1) & 0x1u);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A5849Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = LBR_BSS_82B0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A584B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        R(0) = R(0) | R(28);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            LFS(0, LBR_RO_29D4);
            FS(0, F(0) * F(31));
            STFS(R(29) + AC_SPEED_Y, 0);
        }
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A584E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = LBR_BSS_82F0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A58500u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + 916);
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        NV_R(28, rotl32(R(0), 1) & 0x1u);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A58520u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = LBR_BSS_82B0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A58538u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        R(0) = R(0) | R(28);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            LFS(0, LBR_RO_29D8);
            FS(0, F(0) * F(30));
            STFS(R(30) + AC_SPEED_Y, 0);
        }
    } else {
        { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A5856Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = LBR_BSS_82F0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A58584u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 916);
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 40);
        NV_R(28, rotl32(R(0), 1) & 0x1u);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A585A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = LBR_BSS_82B0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A585BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        R(0) = R(0) | R(28);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            LFS(0, LBR_RO_29D8);
            FS(0, F(0) * F(31));
            STFS(R(29) + AC_SPEED_Y, 0);
        }
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A585F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = LBR_BSS_82F0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A58608u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + 916);
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        NV_R(28, rotl32(R(0), 1) & 0x1u);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A58628u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = LBR_BSS_82B0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A58640u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        R(0) = R(0) | R(28);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            LFS(0, LBR_RO_29D4);
            FS(0, F(0) * F(30));
            STFS(R(30) + AC_SPEED_Y, 0);
        }
    }
    R(0) = gm_u8(R(29) + 840);
    R(3) = LBR_RO_2978;
    LFS(0, R(29) + AC_SPEED_X);
    R(0) = R(0) ^ 0x1u;
    gm_set_u8(R(29) + 840, R(0));
    FU(3) = FU(0) & ~0x8000000000000000ull;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, R(30) + AC_SPEED_X);
    LFS(2, LBR_RO_29DC);
    FU(4) = FU(0) & ~0x8000000000000000ull;
    LFS(1, R(3) + R(0));
    F(3) = frsp(F(3));
    LFS(0, LBR_RO_29E0);
    F(4) = frsp(F(4));
    FS(3, F(3) + F(4));
    FS(2, F(2) * F(3));
    FS(1, F(2) * F(1));
    STFS(R(29) + AC_SPEED_X, 1);
    FU(2) = FU(1) & ~0x8000000000000000ull;
    FU(1) = FU(1) ^ 0x8000000000000000ull;
    F(2) = frsp(F(2));
    STFS(R(30) + AC_SPEED_X, 1);
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 0)) {
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A586D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = LBR_BSS_82F0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A586ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 916);
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 40);
        NV_R(28, rotl32(R(0), 1) & 0x1u);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A5870Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = LBR_BSS_82B0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A58724u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        R(0) = R(0) | R(28);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            LFS(0, LBR_RO_29C4);
            STFS(R(29) + AC_SPEED_X, 0);
        }
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A58754u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = LBR_BSS_82F0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A5876Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + 916);
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        NV_R(28, rotl32(R(0), 1) & 0x1u);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A5878Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = LBR_BSS_82B0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A587A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        R(0) = R(0) | R(28);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            LFS(0, LBR_RO_29C4);
            STFS(R(30) + AC_SPEED_X, 0);
        }
    }
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(28, gm_u32(D_80429D60));
    R(4) = R(29) + 172;
    BL(0x80A587D4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(28);
    R(5) = sp + 8;
    R(4) = 720;
    R(6) = 0;
    BL(0x80A587E8u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x80A58820: (by use) calls cvtSndObjctPos, fn_80199390 */
static void lbr_f8820(GM_CTX) {
    I2_FN(0x80A58820u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    R(5) = 0x80430000u;
    LFS(1, LBR_RO_29E4);
    R(4) = R(3) + 172;
    LFS(0, R(3) + AC_SPEED_X);
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
    FS(0, F(1) * F(0));
    NV_R(31, gm_u32(R(3) + 0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(6) = gm_u32(sp + 20);
    R(0) = R(0) + R(6);
    gm_set_u16(R(3) + AC_ANGLE_X, R(0));
    R(3) = sp + 8;
    NV_R(30, gm_u32(D_80429D60));
    BL(0x80A58874u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = R(31);
    R(6) = sp + 8;
    R(4) = 718;
    R(7) = 0;
    BL(0x80A5888Cu, fn_80199390);
}

/* 0x80A588B0: (by use) calls SinFIdx__Q24nw4r4mathFf */
static void lbr_f88B0(GM_CTX) {
    I2_FN(0x80A588B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = (uint32_t)gm_s16(R(3) + 1360);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 1)) {
        R(0) = (uint32_t)gm_s16(R(3) + 1362);
        R(3) = sp + 8;
        gm_set_u16(sp + 8, R(0));
        { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
        R(3) = 0x80AD0000u;
        LFS(0, LBR_RO_29E8);
        FS(1, F(0) * F(1));
        BL(0x80A588F0u, hle_SinFIdx__Q24nw4r4mathFf);
        R(0) = (uint32_t)gm_s16(R(31) + 1360);
        R(4) = 0x43300000u;
        R(5) = 0x80AD0000u;
        gm_set_u32(sp + 16, R(4));
        R(0) = R(0) ^ 0x80000000u;
        { uint32_t ea_ = LBR_RO_29F0; FU(2) = ld64(base, ea_); }
        gm_set_u32(sp + 20, R(0));
        R(3) = (uint32_t)gm_s16(R(31) + 1362);
        { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
        R(0) = R(3) + 3072;
        gm_set_u16(R(31) + 1362, R(0));
        FS(0, F(0) - F(2));
        FS(0, F(0) * F(1));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 28);
        gm_set_u16(R(31) + AC_ANGLE_Z, R(0));
    }
}

/* 0x80A58950: (by use) no calls */
static void lbr_f8950(GM_CTX) {
    R(4) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 16384);
    if (CR_BIT(ctx, 1)) {
        R(0) = R(4) - 128;
        gm_set_u16(R(3) + AC_ANGLE_Y, R(0));
        R(0) = (uint32_t)(int16_t)R(0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 16384);
        if (!CR_BIT(ctx, 0)) return;
        R(0) = 16384;
        gm_set_u16(R(3) + AC_ANGLE_Y, R(0));
        return;
    }
    if (!CR_BIT(ctx, 0)) return;
    R(0) = R(4) + 128;
    gm_set_u16(R(3) + AC_ANGLE_Y, R(0));
    R(0) = (uint32_t)(int16_t)R(0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 16384);
    if (!CR_BIT(ctx, 1)) return;
    R(0) = 16384;
    gm_set_u16(R(3) + AC_ANGLE_Y, R(0));
}

/* 0x80A589A0: (by use) calls dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3 */
static void lbr_f89A0(GM_CTX) {
    I2_FN(0x80A589A0u);
    int skip_80A589DC = 0;
    int skip_80A589E8 = 0;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(0) = R(0) & 0x3u;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (CR_BIT(ctx, 2)) skip_80A589DC = 1;
        if (!skip_80A589DC) {
            skip_80A589E8 = 1;
        }
    }
    if (!skip_80A589DC && !skip_80A589E8) {
        R(0) = 1;
        gm_set_u8(R(3) + 840, R(0));
        return;
    }
    if (!skip_80A589E8) {
        R(0) = 0;
        gm_set_u8(R(3) + 840, R(0));
        return;
    }
    R(4) = R(3) + 172;
    BL(0x80A589F0u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(31) + 840, R(3));
}

/* 0x80A58A10: (by use) calls HandleXSpeed */
static void lbr_f8A10(GM_CTX) {
    I2_FN(0x80A58A10u);
    int skip_80A58A84 = 0;
    int skip_80A58A90 = 0;
    NV_R(31, LBR_RO_2950);
    R(4) = LBR_RO_29F8;
    LFS(0, LBR_RO_2A08);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 1365);
    R(5) = gm_u8(R(3) + 1364);
    R(0) = (uint32_t)(int8_t)R(0);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(2, R(4) + R(0));
    R(0) = (uint32_t)(int8_t)R(5);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    FS(0, F(0) * F(2));
    STFS(R(3) + 284, 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) skip_80A58A84 = 1;
        if (!skip_80A58A84) {
            R(0) = gm_u8(R(3) + 840);
            R(0) = (uint32_t)(int8_t)R(0);
            skip_80A58A90 = 1;
        }
    }
    if (!skip_80A58A84 && !skip_80A58A90) {
        R(0) = gm_u8(R(3) + 840);
        R(0) = R(0) ^ 0x1u;
        R(0) = (uint32_t)(int8_t)R(0);
        skip_80A58A90 = 1;
    }
    if (!skip_80A58A90) {
        R(0) = gm_u8(R(3) + 840);
        LFS(2, R(3) + 1368);
        R(0) = (uint32_t)(int8_t)R(0);
    }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = LBR_RO_2978;
    LFS(1, R(4) + R(0));
    LFS(0, LBR_RO_29B8);
    FS(1, F(2) * F(1));
    FS(0, F(1) * F(0));
    STFS(R(3) + 244, 0);
    R(3) = R(30);
    BL(0x80A58AB4u, hle_HandleXSpeed);
    LFS(1, R(30) + AC_SPEED_X);
    LFS(0, LBR_RO_29C4);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u8(R(30) + 840, R(0));
    } else {
        R(0) = 1;
        gm_set_u8(R(30) + 840, R(0));
    }
    R(0) = gm_u8(R(30) + 1364);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(30) + AC_SPEED_X);
        LFS(1, LBR_RO_29B8);
        FU(2) = FU(0) & ~0x8000000000000000ull;
        LFS(0, LBR_RO_2A0C);
        F(2) = frsp(F(2));
        FS(1, F(2) / F(1));
        STFS(R(30) + 1368, 1);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            STFS(R(30) + 1368, 0);
        }
    }
}

/* 0x80A58B30: (by use) no calls */
static void lbr_f8B30(GM_CTX) {
    GM_FRAME(48); GM_NV_KEEP;   /* (the PowerPC code makes its frame after the first loads: the same registers) */
    gptr sp = gm_frame_sp;
    R(11) = 0x80AD0000u;
    { uint32_t ea_ = LBR_RO_2A10; R(4) = gm_u32(ea_); R(11) = ea_; }
    R(0) = 1;
    R(10) = gm_u32(R(11) + 4);
    gm_set_u8(R(3) + 1074, R(0));
    R(9) = gm_u32(R(11) + 8);
    R(7) = gm_u32(R(11) + 16);
    R(6) = gm_u32(R(11) + 20);
    R(5) = gm_u32(R(11) + 24);
    R(8) = gm_u32(R(11) + 12);
    R(0) = gm_u32(R(11) + 28);
    gm_set_u32(sp + 36, R(0));
    gm_set_u32(sp + 8, R(4));
    R(4) = gm_u8(sp + 36);
    gm_set_u32(sp + 12, R(10));
    LFS(3, sp + 8);
    gm_set_u32(sp + 16, R(9));
    LFS(2, sp + 12);
    gm_set_u32(sp + 20, R(8));
    LFS(1, sp + 16);
    LFS(0, sp + 20);
    R(0) = gm_u8(sp + 37);
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    STFS(R(3) + 1044, 3);
    STFS(R(3) + 1048, 2);
    STFS(R(3) + 1052, 1);
    STFS(R(3) + 1056, 0);
    gm_set_u32(R(3) + 1060, R(7));
    gm_set_u32(R(3) + 1064, R(6));
    gm_set_u32(R(3) + 1068, R(5));
    gm_set_u8(R(3) + 1072, R(4));
    gm_set_u8(R(3) + 1073, R(0));
}

/* 0x80A58BD0: initializeState_Air_1st (daEnLandBarrel_c::StateID_Air_1st) */
static void lbr_initializeState_Air_1st(GM_CTX) {
    R(5) = 0x80AD0000u;
    R(4) = 3072;
    LFS(0, LBR_RO_2A08);
    R(0) = 0;
    STFS(R(3) + 284, 0);
    gm_set_u16(R(3) + 1360, R(4));
    gm_set_u16(R(3) + 1362, R(0));
}

/* 0x80A58BF0: finalizeState_Air_1st (daEnLandBarrel_c::StateID_Air_1st) */
static void lbr_finalizeState_Air_1st(GM_CTX) {
}

/* 0x80A58C00: executeState_Air_1st (daEnLandBarrel_c::StateID_Air_1st) */
static void lbr_executeState_Air_1st(GM_CTX) {
    I2_FN(0x80A58C00u);
    gptr sp = gm_frame_sp;
    NV_R(31, LBR_RO_2950);
    NV_R(30, R(3));
    BL(0x80A58C24u, hle_HandleXSpeed);
    R(3) = R(30);
    BL(0x80A58C2Cu, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80A58C34u, hle_doSpriteMovement);
    R(3) = R(30);
    BL(0x80A58C3Cu, hle_fn_3_B5AE0);
    R(3) = R(30) + 492;
    BL(0x80A58C44u, checkFootEnm__5dBc_cFv_80072BC0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(1, LBR_RO_29C4);
        LFS(0, R(30) + AC_SPEED_X);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(30) + 840);
            R(3) = LBR_RO_2978;
            LFS(0, LBR_RO_29B8);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            LFS(1, R(3) + R(0));
            FS(0, F(1) * F(0));
            STFS(R(30) + 244, 0);
        }
        LFS(1, LBR_RO_2A30);
        R(5) = 0x80430000u;
        LFS(0, R(30) + AC_SPEED_Y);
        R(3) = sp + 8;
        R(4) = R(30) + 172;
        FS(0, F(1) * F(0));
        STFS(R(30) + AC_SPEED_Y, 0);
        NV_R(31, gm_u32(D_80429D60));
        BL(0x80A58C9Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 720;
        R(6) = 0;
        BL(0x80A58CB0u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        R(0) = (uint32_t)gm_s16(R(30) + 1360);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(0) = (uint32_t)(v_ >> 1); }
        gm_set_u16(R(30) + 1360, R(0));
        cr_cmp_s(ctx, 0, (int32_t)R(0), 16);
        if (CR_BIT(ctx, 0)) {
            R(0) = 16;
            gm_set_u16(R(30) + 1360, R(0));
        }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = LBR_BSS_82F0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A58CE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A58D00: initializeState_Air (daEnLandBarrel_c::StateID_Air) */
static void lbr_initializeState_Air(GM_CTX) {
    I2_FN(0x80A58D00u);
    R(4) = 0x80AD0000u;
    LFS(0, LBR_RO_2A08);
    NV_R(31, R(3));
    STFS(R(3) + 284, 0);
    { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A58D30u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = LBR_BSS_82B0;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A58D48u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u16(R(31) + 1360, R(0));
        gm_set_u16(R(31) + 1362, R(0));
    }
}

/* 0x80A58D70: finalizeState_Air (daEnLandBarrel_c::StateID_Air) */
static void lbr_finalizeState_Air(GM_CTX) {
}

/* 0x80A58D80: executeState_Air (daEnLandBarrel_c::StateID_Air) */
static void lbr_executeState_Air(GM_CTX) {
    I2_FN(0x80A58D80u);
    gptr sp = gm_frame_sp;
    NV_R(31, LBR_RO_2950);
    NV_R(29, R(3));
    BL(0x80A58DA8u, hle_HandleXSpeed);
    R(3) = R(29);
    BL(0x80A58DB0u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x80A58DB8u, hle_doSpriteMovement);
    R(3) = R(29);
    BL(0x80A58DC0u, hle_fn_3_B5A50);
    R(3) = R(29) + 492;
    R(4) = 0;
    BL(0x80A58DCCu, checkWall__5dBc_cFPf_8006FA40);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(29) + AC_SPEED_X);
        LFS(0, LBR_RO_29C4);
        FU(2) = FU(1) & ~0x8000000000000000ull;
        F(2) = frsp(F(2));
        cr_fcmp(ctx, 0, F(2), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(29);
            BL(0x80A58DF8u, hle_fn_3_B5D60);
            return;
        }
        LFS(2, LBR_RO_2A30);
        LFS(0, R(29) + 244);
        FS(1, F(2) * F(1));
        R(0) = gm_u8(R(29) + 840);
        FS(0, F(2) * F(0));
        R(0) = R(0) ^ 0x1u;
        gm_set_u8(R(29) + 840, R(0));
        STFS(R(29) + AC_SPEED_X, 1);
        STFS(R(29) + 244, 0);
    }
    R(3) = R(29);
    BL(0x80A58E28u, hle_fn_3_B5AE0);
    R(3) = R(29);
    BL(0x80A58E30u, hle_fn_3_B5B80);
    R(3) = R(29) + 492;
    BL(0x80A58E38u, checkFootEnm__5dBc_cFv_80072BC0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(1, LBR_RO_2A30);
        LFS(0, R(29) + AC_SPEED_Y);
        R(0) = (uint32_t)gm_s16(R(29) + 1360);
        FS(0, F(1) * F(0));
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        STFS(R(29) + AC_SPEED_Y, 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 3072;
            R(0) = 0;
            gm_set_u16(R(29) + 1360, R(3));
            gm_set_u16(R(29) + 1362, R(0));
        } else {
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(0) = (uint32_t)(v_ >> 1); }
            gm_set_u16(R(29) + 1360, R(0));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 16);
            if (CR_BIT(ctx, 0)) {
                R(0) = 16;
                gm_set_u16(R(29) + 1360, R(0));
            }
        }
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(30, gm_u32(D_80429D60));
        R(4) = R(29) + 172;
        BL(0x80A58E9Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(30);
        R(5) = sp + 8;
        R(4) = 720;
        R(6) = 0;
        BL(0x80A58EB0u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        LFS(1, R(29) + AC_SPEED_Y);
        LFS(0, LBR_RO_2A0C);
        FU(1) = FU(1) & ~0x8000000000000000ull;
        F(1) = frsp(F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            LFS(0, LBR_RO_29C4);
            R(3) = R(29) + 492;
            STFS(R(29) + AC_SPEED_Y, 0);
            R(4) = gm_u8(R(29) + 840);
            BL(0x80A58EDCu, getSakaUpDown__5dBc_cFUc_80070820);
            gm_set_u8(R(29) + 1364, R(3));
            R(3) = R(29) + 492;
            BL(0x80A58EE8u, getSakaType__5dBc_cFv_80070760);
            gm_set_u8(R(29) + 1365, R(3));
            R(4) = 0x80B20000u;
            R(3) = R(29);
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(4) = LBR_BSS_8330;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A58F08u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A58F30: initializeState_Move (daEnLandBarrel_c::StateID_Move) */
static void lbr_initializeState_Move(GM_CTX) {
    R(4) = 0x80AD0000u;
    R(0) = 0;
    LFS(0, LBR_RO_2A0C);
    STFS(R(3) + 1368, 0);
    gm_set_u16(R(3) + AC_ANGLE_Z, R(0));
}

/* 0x80A58F50: finalizeState_Move (daEnLandBarrel_c::StateID_Move) */
static void lbr_finalizeState_Move(GM_CTX) {
}

/* 0x80A58F60: executeState_Move (daEnLandBarrel_c::StateID_Move) */
static void lbr_executeState_Move(GM_CTX) {
    I2_FN(0x80A58F60u);
    gptr sp = gm_frame_sp;
    NV_R(30, LBR_RO_2950);
    NV_R(29, R(3));
    BL(0x80A58F88u, hle_fn_3_B5C40);
    R(3) = R(29);
    BL(0x80A58F90u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x80A58F98u, hle_doSpriteMovement);
    R(3) = R(29);
    BL(0x80A58FA0u, hle_fn_3_B5A50);
    R(3) = R(29) + 492;
    R(4) = 0;
    BL(0x80A58FACu, checkWall__5dBc_cFPf_8006FA40);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(29) + AC_SPEED_X);
        LFS(0, LBR_RO_29C4);
        FU(2) = FU(1) & ~0x8000000000000000ull;
        F(2) = frsp(F(2));
        cr_fcmp(ctx, 0, F(2), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(29);
            BL(0x80A58FD8u, hle_fn_3_B5D60);
            return;
        }
        LFS(2, LBR_RO_2A30);
        R(5) = 0x80430000u;
        LFS(0, R(29) + 244);
        R(3) = sp + 16;
        FS(1, F(2) * F(1));
        R(0) = gm_u8(R(29) + 840);
        FS(0, F(2) * F(0));
        R(4) = R(29) + 172;
        R(0) = R(0) ^ 0x1u;
        gm_set_u8(R(29) + 840, R(0));
        STFS(R(29) + AC_SPEED_X, 1);
        STFS(R(29) + 244, 0);
        NV_R(31, gm_u32(D_80429D60));
        BL(0x80A59014u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 16;
        R(4) = 720;
        R(6) = 0;
        BL(0x80A59028u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        LFS(1, R(29) + 244);
        LFS(0, LBR_RO_2A34);
        FU(1) = FU(1) & ~0x8000000000000000ull;
        F(1) = frsp(F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            LFS(0, LBR_RO_29C4);
            STFS(R(29) + 244, 0);
            STFS(R(29) + AC_SPEED_X, 0);
        }
    }
    R(3) = R(29) + 492;
    BL(0x80A59054u, isFoot__5dBc_cFv_80070CB0);
    NV_R(31, R(3));
    R(3) = R(29) + 492;
    BL(0x80A59060u, checkFootEnm__5dBc_cFv_80072BC0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 2)) {
            R(4) = 0x80430000u;
            R(3) = sp + 8;
            NV_R(31, gm_u32(D_80429D60));
            R(4) = R(29) + 172;
            BL(0x80A59084u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(31);
            R(5) = sp + 8;
            R(4) = 720;
            R(6) = 0;
            BL(0x80A59098u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        }
        LFS(0, LBR_RO_29C4);
        R(3) = R(29) + 492;
        STFS(R(29) + AC_SPEED_Y, 0);
        BL(0x80A590A8u, getSakaType__5dBc_cFv_80070760);
        R(0) = R(3) & 0xFFu;
        gm_set_u8(R(29) + 1365, R(3));
        R(0) = (uint32_t)(int8_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = 2;
            gm_set_u8(R(29) + 1364, R(0));
            return;
        }
        R(4) = gm_u8(R(29) + 840);
        R(3) = R(29) + 492;
        BL(0x80A590D0u, getSakaUpDown__5dBc_cFUc_80070820);
        gm_set_u8(R(29) + 1364, R(3));
        return;
    }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(4) = 0x80B20000u;
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 212);
    R(4) = LBR_BSS_82F0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A590F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A59110: initializeState_Break (daEnLandBarrel_c::StateID_Break) */
static void lbr_initializeState_Break(GM_CTX) {
    I2_FN(0x80A59110u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    R(5) = 0x80430000u;
    R(6) = 3;
    LFS(1, LBR_RO_29C8);
    R(4) = sp + 16;
    NV_R(30, R(3));
    LFS(0, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_X);
    FS(0, F(1) + F(0));
    R(3) = gm_u32(D_80429EE8);
    R(5) = 2;
    STFS(sp + 16, 2);
    STFS(sp + 20, 0);
    STFS(sp + 24, 3);
    BL(0x80A59164u, spawnTile__17dEffectBreakMgr_cFP7Point3dUic_800925F0);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(D_80429D60));
    R(4) = R(30) + 172;
    BL(0x80A59178u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 719;
    R(6) = 0;
    BL(0x80A5918Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(3) = R(30);
    R(4) = 0;
    BL(0x80A59198u, hle_Delete__13dStageActor_cFUc);
}

/* 0x80A591B0: finalizeState_Break (daEnLandBarrel_c::StateID_Break) */
static void lbr_finalizeState_Break(GM_CTX) {
}

/* 0x80A591C0: executeState_Break (daEnLandBarrel_c::StateID_Break) */
static void lbr_executeState_Break(GM_CTX) {
}

/* 0x80A591D0: addScoreWhenHit (vtable + 0x250) (dEn_c's slot: addScoreWhenHit) */
static void lbr_addScoreWhenHit(GM_CTX) {
}

/* 0x80A591E0: hitCallback_Ice (vtable + 0x134) */
static void lbr_hitCallback_Ice(GM_CTX) {
    I2_FN(0x80A591E0u);
    BL(0x80A591F0u, hle_fn_80097EA0);
    R(3) = 1;
}

/* 0x80A59210: hitCallback_Fire (vtable + 0x130) */
static void lbr_hitCallback_Fire(GM_CTX) {
    I2_FN(0x80A59210u);
    BL(0x80A59220u, fn_80097E50);
    R(3) = 1;
}

/* 0x80A59240: kill (vtable + 0x64) (dEn_c's slot: kill) */
static void lbr_kill(GM_CTX) {
    R(5) = 0x80AD0000u;
    R(4) = 0x80B20000u;
    LFS(0, LBR_RO_2A38);
    R(4) = LBR_BSS_82F0;
    STFS(R(3) + AC_SPEED_Y, 0);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A59270: hitCallback_PenguinSlide (vtable + 0x124) */
static void lbr_hitCallback_PenguinSlide(GM_CTX) {
    I2_FN(0x80A59270u);
    BL(0x80A59280u, hle_fn_3_B5D60);
    R(3) = 1;
}

/* 0x80A592A0: hitCallback_HipAttk (vtable + 0x118) */
static void lbr_hitCallback_HipAttk(GM_CTX) {
    I2_FN(0x80A592A0u);
    BL(0x80A592B0u, hle_fn_3_B5D60);
    R(3) = 1;
}

/* 0x80A592D0: hitCallback_Spin (vtable + 0x10C) */
static void lbr_hitCallback_Spin(GM_CTX) {
    I2_FN(0x80A592D0u);
    BL(0x80A592E0u, hle_fn_3_B5D60);
    R(3) = 1;
}

/* 0x80A59300: hitCallback_Large (vtable + 0x108) */
static void lbr_hitCallback_Large(GM_CTX) {
    I2_FN(0x80A59300u);
    BL(0x80A59310u, hle_fn_3_B5D60);
    R(3) = 1;
}

/* 0x80A59330: hitCallback_Slip (vtable + 0x104) */
static void lbr_hitCallback_Slip(GM_CTX) {
    R(3) = 0;
}

/* 0x80A59340: hitCallback_Star (vtable + 0x100) */
static void lbr_hitCallback_Star(GM_CTX) {
    I2_FN(0x80A59340u);
    BL(0x80A59350u, hle_fn_3_B5D60);
    R(3) = 1;
}

/* 0x80A59370: dtor (vtable + 0x48) */
static void lbr_dtor(GM_CTX) {
    I2_FN(0x80A59370u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1348;
        BL(0x80A593A0u, hle_fn_8016A340);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80A593ACu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80A593B8u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A593C8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80A593F0: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, landbarrel_static_init_593f0: static initialiser of daEnLandBarrel_c: its state objects Air_1st 0x80B182B0, Air 0x80B182F0, Move 0x80B18330, Break 0x80B18370, each named (0x80AF8698..) and registered for destruction) */
static void lbr_staticInit(GM_CTX) {
    I2_FN(0x80A593F0u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B00000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, LBR_PROFILE);
    R(3) = LBR_PTMF;
    NV_R(27, gm_u32(LBR_PTMF));
    R(6) = LBR_PTMF + 12;
    R(5) = LBR_PTMF + 24;
    R(12) = gm_u32(LBR_PTMF + 4);
    NV_R(28, LBR_BSS_82A0);
    R(11) = gm_u32(LBR_PTMF + 8);
    R(4) = LBR_STR_AIR_1ST;
    R(10) = gm_u32(LBR_PTMF + 12);
    R(3) = LBR_BSS_82B0;
    R(9) = gm_u32(LBR_PTMF + 16);
    R(8) = gm_u32(LBR_PTMF + 20);
    R(7) = gm_u32(LBR_PTMF + 24);
    R(6) = gm_u32(LBR_PTMF + 28);
    R(0) = gm_u32(LBR_PTMF + 32);
    gm_set_u32(sp + 116, R(27));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80A59474u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B00000u);
    R(3) = LBR_BSS_82B0;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, LBR_DATA_8720);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x80A60000u);
    R(11) = gm_u32(sp + 148);
    R(4) = D_80A59730;
    R(10) = gm_u32(sp + 128);
    R(5) = LBR_BSS_82A0;
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(LBR_BSS_82B0, R(30));
    gm_set_u32(LBR_BSS_82BC, R(27));
    gm_set_u32(LBR_BSS_82C0, R(12));
    gm_set_u32(LBR_BSS_82C4, R(11));
    gm_set_u32(LBR_BSS_82C8, R(10));
    gm_set_u32(LBR_BSS_82CC, R(9));
    gm_set_u32(LBR_BSS_82D0, R(8));
    gm_set_u32(LBR_BSS_82D4, R(7));
    gm_set_u32(LBR_BSS_82D8, R(6));
    gm_set_u32(LBR_BSS_82DC, R(0));
    BL(0x80A594DCu, __register_global_object_809A2E40);
    R(3) = LBR_PTMF + 36;
    R(6) = LBR_PTMF + 48;
    R(5) = LBR_PTMF + 60;
    NV_R(27, gm_u32(LBR_PTMF + 36));
    R(12) = gm_u32(LBR_PTMF + 40);
    R(4) = LBR_STR_AIR;
    R(11) = gm_u32(LBR_PTMF + 44);
    R(3) = LBR_BSS_82F0;
    R(10) = gm_u32(LBR_PTMF + 48);
    R(9) = gm_u32(LBR_PTMF + 52);
    R(8) = gm_u32(LBR_PTMF + 56);
    R(7) = gm_u32(LBR_PTMF + 60);
    R(6) = gm_u32(LBR_PTMF + 64);
    R(0) = gm_u32(LBR_PTMF + 68);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A5953Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = LBR_BSS_82F0;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = D_80A59730;
    R(11) = gm_u32(sp + 112);
    R(5) = LBR_BSS_82E0;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(LBR_BSS_82F0, R(30));
    gm_set_u32(LBR_BSS_82FC, R(27));
    gm_set_u32(LBR_BSS_8300, R(12));
    gm_set_u32(LBR_BSS_8304, R(11));
    gm_set_u32(LBR_BSS_8308, R(10));
    gm_set_u32(LBR_BSS_830C, R(9));
    gm_set_u32(LBR_BSS_8310, R(8));
    gm_set_u32(LBR_BSS_8314, R(7));
    gm_set_u32(LBR_BSS_8318, R(6));
    gm_set_u32(LBR_BSS_831C, R(0));
    BL(0x80A59598u, __register_global_object_809A2E40);
    R(3) = LBR_PTMF + 72;
    R(6) = LBR_PTMF + 84;
    R(5) = LBR_PTMF + 96;
    NV_R(27, gm_u32(LBR_PTMF + 72));
    R(12) = gm_u32(LBR_PTMF + 76);
    R(4) = LBR_STR_MOVE;
    R(11) = gm_u32(LBR_PTMF + 80);
    R(3) = LBR_BSS_8330;
    R(10) = gm_u32(LBR_PTMF + 84);
    R(9) = gm_u32(LBR_PTMF + 88);
    R(8) = gm_u32(LBR_PTMF + 92);
    R(7) = gm_u32(LBR_PTMF + 96);
    R(6) = gm_u32(LBR_PTMF + 100);
    R(0) = gm_u32(LBR_PTMF + 104);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A595F8u, hle___ct__12dStateBase_cFPCc);
    R(3) = LBR_BSS_8330;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80A59730;
    R(11) = gm_u32(sp + 76);
    R(5) = LBR_BSS_8320;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(LBR_BSS_8330, R(30));
    gm_set_u32(LBR_BSS_833C, R(27));
    gm_set_u32(LBR_BSS_8340, R(12));
    gm_set_u32(LBR_BSS_8344, R(11));
    gm_set_u32(LBR_BSS_8348, R(10));
    gm_set_u32(LBR_BSS_834C, R(9));
    gm_set_u32(LBR_BSS_8350, R(8));
    gm_set_u32(LBR_BSS_8354, R(7));
    gm_set_u32(LBR_BSS_8358, R(6));
    gm_set_u32(LBR_BSS_835C, R(0));
    BL(0x80A59654u, __register_global_object_809A2E40);
    R(3) = LBR_PTMF + 108;
    R(6) = LBR_PTMF + 120;
    R(5) = LBR_PTMF + 132;
    NV_R(27, gm_u32(LBR_PTMF + 108));
    R(12) = gm_u32(LBR_PTMF + 112);
    R(4) = LBR_STR_BREAK;
    R(11) = gm_u32(LBR_PTMF + 116);
    R(3) = LBR_BSS_8370;
    R(10) = gm_u32(LBR_PTMF + 120);
    R(9) = gm_u32(LBR_PTMF + 124);
    R(8) = gm_u32(LBR_PTMF + 128);
    R(7) = gm_u32(LBR_PTMF + 132);
    R(6) = gm_u32(LBR_PTMF + 136);
    R(0) = gm_u32(LBR_PTMF + 140);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A596B4u, hle___ct__12dStateBase_cFPCc);
    R(3) = LBR_BSS_8370;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = D_80A59730;
    R(10) = gm_u32(sp + 20);
    R(5) = LBR_BSS_8360;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(LBR_BSS_8370, R(30));
    gm_set_u32(LBR_BSS_837C, R(29));
    gm_set_u32(LBR_BSS_8380, R(12));
    gm_set_u32(LBR_BSS_8384, R(11));
    gm_set_u32(LBR_BSS_8388, R(10));
    gm_set_u32(LBR_BSS_838C, R(9));
    gm_set_u32(LBR_BSS_8390, R(8));
    gm_set_u32(LBR_BSS_8394, R(7));
    gm_set_u32(LBR_BSS_8398, R(6));
    gm_set_u32(LBR_BSS_839C, R(0));
    BL(0x80A59710u, __register_global_object_809A2E40);
    R(11) = sp + 176;
}

/* ================================================================== daEnLargeBarnar_c (lbn, linked 0x80A598B0-0x80A5A60F) */

/* 0x80A598B0: the profile's build (EN_LARGE_BARNAR): new daEnLargeBarnar_c, its constructor inlined */
static void lbn_build(GM_CTX) {
    I2_FN(0x80A598B0u);
    gptr sp = gm_frame_sp;
    R(3) = 3048;
    BL(0x80A598CCu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A598DCu, hle___ct__5dEn_cFv);
        R(4) = 0x80AD0000u;
        R(3) = R(28) + 1316;
        R(4) = LBN_DATA_6C3C;
        gm_set_u32(R(28) + FB_VTABLE, R(4));
        BL(0x80A598F0u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(29, 0);
        gm_set_u32(R(28) + 1344, R(29));
        R(3) = R(28) + 1348;
        BL(0x80A59900u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(28) + 1412, R(29));
        NV_R(30, D_803295D8);
        R(3) = R(28) + 1428;
        gm_set_u32(R(28) + 1416, R(30));
        gm_set_u32(R(28) + 1420, R(29));
        gm_set_u32(R(28) + 1424, R(29));
        BL(0x80A59920u, hle___ct__12mAllocator_cFv);
        NV_R(31, 0x80330000u);
        R(3) = R(28) + 1460;
        NV_R(31, D_80329578);
        gm_set_u32(R(28) + 1416, R(31));
        gm_set_u32(R(28) + 1456, R(29));
        BL(0x80A59938u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(28) + 1524, R(29));
        R(3) = R(28) + 1540;
        gm_set_u32(R(28) + 1528, R(30));
        gm_set_u32(R(28) + 1532, R(29));
        gm_set_u32(R(28) + 1536, R(29));
        BL(0x80A59950u, hle___ct__12mAllocator_cFv);
        gm_set_u32(R(28) + 1528, R(31));
        R(3) = R(28) + 1580;
        gm_set_u32(R(28) + 1568, R(29));
        BL(0x80A59960u, hle___ct__9dBg_ctr_cFv);
        NV_R(27, R(28) + 1860);
        R(3) = R(27);
        BL(0x80A5996Cu, hle___ct__Q23EGG6EffectFv);
        NV_R(31, 0x80330000u);
        NV_R(30, R(28) + 2156);
        NV_R(31, D_80329958);
        gm_set_u32(R(27) + 0, R(31));
        R(3) = R(30);
        gm_set_u32(R(27) + 276, R(29));
        gm_set_u32(R(27) + 280, R(29));
        gm_set_u8(R(27) + 284, R(29));
        gm_set_u8(R(27) + 285, R(29));
        gm_set_u32(R(27) + 288, R(29));
        gm_set_u32(R(27) + 292, R(29));
        BL(0x80A5999Cu, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(30) + 0, R(31));
        R(4) = 0x80B00000u;
        NV_R(27, R(28) + 2456);
        gm_set_u32(R(30) + 276, R(29));
        R(4) = LBN_VTABLE;
        R(3) = R(27);
        gm_set_u32(R(30) + 280, R(29));
        gm_set_u8(R(30) + 284, R(29));
        gm_set_u8(R(30) + 285, R(29));
        gm_set_u32(R(30) + 288, R(29));
        gm_set_u32(R(30) + 292, R(29));
        gm_set_u32(R(28) + FB_VTABLE, R(4));
        BL(0x80A599D0u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(27) + 0, R(31));
        NV_R(30, R(28) + 2752);
        R(3) = R(30);
        gm_set_u32(R(27) + 276, R(29));
        gm_set_u32(R(27) + 280, R(29));
        gm_set_u8(R(27) + 284, R(29));
        gm_set_u8(R(27) + 285, R(29));
        gm_set_u32(R(27) + 288, R(29));
        gm_set_u32(R(27) + 292, R(29));
        BL(0x80A599F8u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(30) + 0, R(31));
        gm_set_u32(R(30) + 276, R(29));
        gm_set_u32(R(30) + 280, R(29));
        gm_set_u8(R(30) + 284, R(29));
        gm_set_u8(R(30) + 285, R(29));
        gm_set_u32(R(30) + 288, R(29));
        gm_set_u32(R(30) + 292, R(29));
    }
    R(3) = R(28);
    R(11) = sp + 32;
}

/* 0x80A59A30: vf29C (vtable + 0x29C) (past dEn_c's slots: the class's own) */
static void lbn_vf29C(GM_CTX) {
    GM_FRAME(32); GM_NV_KEEP;   /* (the PowerPC code makes its frame after the first loads: the same registers) */
    gptr sp = gm_frame_sp;
    R(5) = 0x80AD0000u;
    R(4) = 0x80430000u;
    LFS(1, LBN_RO_2A8C);
    R(5) = 0x80430000u;
    LFS(0, D_8042BB08);
    FS(0, F(1) + F(0));
    LFS(2, D_8042BB0C);
    STFS(sp + 8, 2);
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
    STFS(sp + 20, 0);
    STFS(R(3) + 824, 2);
    STFS(R(3) + 828, 2);
    STFS(R(3) + 832, 0);
    STFS(R(3) + 836, 0);
}

/* 0x80A59A80: vf298 (vtable + 0x298) (past dEn_c's slots: the class's own) */
static void lbn_vf298(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(4) = LBN_RO_2A48;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(7) = LBN_RO_2A58;
    R(6) = LBN_RO_2A48;
    R(5) = LBN_RO_2A78;
    R(4) = LBN_RO_2A68;
    LFS(1, R(7) + R(0));
    LFS(0, R(6) + R(0));
    LFS(3, R(5) + R(0));
    LFS(2, R(4) + R(0));
    STFS(R(3) + 356, 0);
    STFS(R(3) + 360, 1);
    STFS(R(3) + 364, 2);
    STFS(R(3) + 368, 3);
}

/* 0x80A59AD0: (by use) calls __ptmf_scall */
static void lbn_f9AD0(GM_CTX) {
    I2_FN(0x80A59AD0u);
    R(4) = LBN_RO_2A90;
    R(0) = gm_u8(R(3) + 840);
    R(0) = (uint32_t)((int32_t)R(0) * 12);
    R(12) = R(4) + R(0);
    BL(0x80A59AF4u, __ptmf_scall_802DCBFC);
    R(0) = R(0) | 0x0u;
}

/* 0x80A59B10: (by use) referenced from 0x80AD2A98 (a callback); no calls */
static void lbn_callback_9B10(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(2, R(3) + AC_SCALE_X);
    R(4) = LBN_RO_2A48;
    LFS(3, LBN_RO_2A48);
    LFS(1, LBN_RO_2A68);
    LFS(0, LBN_RO_2A78);
    FS(3, F(3) * F(2));
    FS(1, F(1) * F(2));
    FS(0, F(0) * F(2));
    STFS(R(3) + 356, 3);
    STFS(R(3) + 364, 1);
    STFS(R(3) + 368, 0);
}

/* 0x80A59B50: (by use) referenced from 0x80AD2AA4 (a callback); no calls */
static void lbn_callback_9B50(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(2, R(3) + AC_SCALE_X);
    R(4) = LBN_RO_2A48;
    R(6) = LBN_RO_2A48;
    R(5) = LBN_RO_2A68;
    R(4) = LBN_RO_2A78;
    LFS(3, LBN_RO_2A4C);
    LFS(1, LBN_RO_2A6C);
    LFS(0, LBN_RO_2A7C);
    FS(3, F(3) * F(2));
    FS(1, F(1) * F(2));
    FS(0, F(0) * F(2));
    STFS(R(3) + 356, 3);
    STFS(R(3) + 364, 1);
    STFS(R(3) + 368, 0);
}

/* 0x80A59B90: (by use) referenced from 0x80AD2AB0 (a callback); no calls */
static void lbn_callback_9B90(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(2, R(3) + AC_SCALE_X);
    R(4) = LBN_RO_2A48;
    R(6) = LBN_RO_2A58;
    R(5) = LBN_RO_2A68;
    R(4) = LBN_RO_2A78;
    LFS(3, LBN_RO_2A60);
    LFS(1, LBN_RO_2A70);
    LFS(0, LBN_RO_2A80);
    FS(3, F(3) * F(2));
    FS(1, F(1) * F(2));
    FS(0, F(0) * F(2));
    STFS(R(3) + 360, 3);
    STFS(R(3) + 364, 1);
    STFS(R(3) + 368, 0);
}

/* 0x80A59BD0: (by use) referenced from 0x80AD2ABC (a callback); no calls */
static void lbn_callback_9BD0(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(2, R(3) + AC_SCALE_X);
    R(4) = LBN_RO_2A48;
    R(6) = LBN_RO_2A58;
    R(5) = LBN_RO_2A68;
    R(4) = LBN_RO_2A78;
    LFS(3, LBN_RO_2A64);
    LFS(1, LBN_RO_2A74);
    LFS(0, LBN_RO_2A84);
    FS(3, F(3) * F(2));
    FS(1, F(1) * F(2));
    FS(0, F(0) * F(2));
    STFS(R(3) + 360, 3);
    STFS(R(3) + 364, 1);
    STFS(R(3) + 368, 0);
}

/* 0x80A59C10: initializeState_Fire (daEnLargeBarnar_c::StateID_Fire: a virtual state, its PTMF the vtable slot + 0x28C) */
static void lbn_initializeState_Fire(GM_CTX) {
    I2_FN(0x80A59C10u);
    R(4) = 0x80AD0000u;
    LFS(1, LBN_RO_2AC0);
    R(4) = 0;
    NV_R(31, R(3));
    R(3) = R(3) + 1528;
    BL(0x80A59C38u, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
    R(3) = 90;
    R(0) = 1;
    gm_set_u16(R(31) + 2452, R(3));
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80A59C60: finalizeState_Fire (daEnLargeBarnar_c::StateID_Fire: a virtual state, its PTMF the vtable slot + 0x294) */
static void lbn_finalizeState_Fire(GM_CTX) {
    fn_3_7C50_809AAA20(ctx, base); return;
}

/* 0x80A59C70: executeState_Fire (daEnLargeBarnar_c::StateID_Fire: a virtual state, its PTMF the vtable slot + 0x290) */
static void lbn_executeState_Fire(GM_CTX) {
    I2_FN(0x80A59C70u);
    int skip_80A59CFC = 0;
    int skip_80A59D38 = 0;
    NV_R(31, LBN_RO_2A48);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1528;
    { ctx->lr = 0x80A59CA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 864);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (CR_BIT(ctx, 2)) skip_80A59CFC = 1;
        if (!skip_80A59CFC) {
            skip_80A59D38 = 1;
        }
    }
    if (!skip_80A59CFC && !skip_80A59D38) {
        LFS(2, R(30) + AC_SCALE_X);
        LFS(1, LBN_RO_2AC4);
        LFS(0, LBN_RO_2AC8);
        FS(1, F(2) + F(1));
        STFS(R(30) + AC_SCALE_X, 1);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            STFS(R(30) + AC_SCALE_X, 0);
        }
        R(3) = gm_u16(R(30) + 2452);
        R(0) = R(3) - 1;
        gm_set_u16(R(30) + 2452, R(0));
        R(0) = R(0) & 0xFFFFu;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) skip_80A59D38 = 1;
        if (!skip_80A59D38) {
            R(0) = 2;
            gm_set_u32(R(30) + 864, R(0));
            skip_80A59D38 = 1;
        }
    }
    if (!skip_80A59D38) {
        LFS(2, R(30) + AC_SCALE_X);
        LFS(1, LBN_RO_2AC4);
        LFS(0, LBN_RO_2AC0);
        FS(1, F(2) - F(1));
        STFS(R(30) + AC_SCALE_X, 1);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(30) + AC_SCALE_X, 0);
            R(4) = 0x80B20000u;
            R(3) = R(30);
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(4) = LBN_BSS_83AC;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A59D38u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    LFS(0, R(30) + AC_SCALE_X);
    R(3) = R(30);
    STFS(R(30) + AC_SCALE_Y, 0);
    BL(0x80A59D48u, hle_fn_3_B6D00);
}

/* 0x80A59D60: initializeState_Wait (daEnLargeBarnar_c::StateID_Wait: a virtual state, its PTMF the vtable slot + 0x280) */
static void lbn_initializeState_Wait(GM_CTX) {
    R(0) = 140;
    gm_set_u16(R(3) + 2452, R(0));
}

/* 0x80A59D70: finalizeState_Wait (daEnLargeBarnar_c::StateID_Wait: a virtual state, its PTMF the vtable slot + 0x288) */
static void lbn_finalizeState_Wait(GM_CTX) {
}

/* 0x80A59D80: executeState_Wait (daEnLargeBarnar_c::StateID_Wait: a virtual state, its PTMF the vtable slot + 0x284) */
static void lbn_executeState_Wait(GM_CTX) {
    I2_FN(0x80A59D80u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1528);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1528;
    { ctx->lr = 0x80A59DA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u16(R(31) + 2452);
    R(0) = R(3) - 1;
    gm_set_u16(R(31) + 2452, R(0));
    R(0) = R(0) & 0xFFFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = LBN_BSS_83EC;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A59DD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        cr_cmp_u(ctx, 0, R(0), 0x28u);
        if (CR_BIT(ctx, 0)) {
            R(0) = gm_u8(R(31) + 840);
            R(3) = 0x80B10000u;
            R(4) = 0x80B00000u;
            LFS(2, R(31) + AC_POS_X);
            R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
            R(3) = LBN_BSS_1888;
            LFS(0, R(3) + R(0));
            R(6) = R(3) + R(0);
            LFS(1, R(6) + 4);
            R(5) = 0x80AD0000u;
            FS(2, F(2) + F(0));
            LFS(0, LBN_RO_2ACC);
            R(3) = R(31) + 2456;
            R(4) = LBN_DATA_8764;
            STFS(sp + 8, 2);
            R(6) = sp + 8;
            LFS(2, R(31) + AC_POS_Y);
            R(5) = 0;
            R(7) = 0;
            R(8) = 0;
            FS(1, F(2) + F(1));
            STFS(sp + 16, 0);
            STFS(sp + 12, 1);
            R(12) = gm_u32(R(31) + 2456);
            R(12) = gm_u32(R(12) + 160);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A59E50u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(31) + 2752);
            R(4) = 0x80B00000u;
            R(3) = R(31) + 2752;
            R(6) = sp + 8;
            R(12) = gm_u32(R(12) + 160);
            R(4) = LBN_DATA_8778;
            R(5) = 0;
            R(7) = 0;
            R(8) = 0;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A59E7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A59E90: vf2A8 (vtable + 0x2A8) (past dEn_c's slots: the class's own) */
static void lbn_vf2A8(GM_CTX) {
    R(3) = 1;
}

/* 0x80A59EA0: vf2A0 (vtable + 0x2A0) (past dEn_c's slots: the class's own) */
static void lbn_vf2A0(GM_CTX) {
    I2_FN(0x80A59EA0u);
    { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A59EBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = LBN_BSS_83EC;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A59ED4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80A59EF0: dtor (vtable + 0x48) */
static void lbn_dtor(GM_CTX) {
    I2_FN(0x80A59EF0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(31) = a_ + 0xAC0u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80330000u;
            R(3) = R(31);
            R(4) = D_80329958;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x80A59F34u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x80A59F48u, hle___dt__Q23EGG6EffectFv);
            }
        }
        { uint32_t a_ = R(29); R(31) = a_ + 0x998u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80330000u;
            R(3) = R(31);
            R(4) = D_80329958;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x80A59F64u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x80A59F78u, hle___dt__Q23EGG6EffectFv);
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(29); R(31) = a_ + 0x86Cu; ctx->xer_ca = R(31) < a_; }
            CR0(ctx, R(31));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0x80330000u;
                R(3) = R(31);
                R(4) = D_80329958;
                gm_set_u32(R(31) + 0, R(4));
                BL(0x80A59F9Cu, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
                cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(31);
                    R(4) = 0;
                    BL(0x80A59FB0u, hle___dt__Q23EGG6EffectFv);
                }
            }
            { uint32_t a_ = R(29); R(31) = a_ + 0x744u; ctx->xer_ca = R(31) < a_; }
            CR0(ctx, R(31));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0x80330000u;
                R(3) = R(31);
                R(4) = D_80329958;
                gm_set_u32(R(31) + 0, R(4));
                BL(0x80A59FCCu, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
                cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(31);
                    R(4) = 0;
                    BL(0x80A59FE0u, hle___dt__Q23EGG6EffectFv);
                }
            }
            R(3) = R(29) + 1580;
            R(4) = -1;
            BL(0x80A59FECu, hle___dt__9dBg_ctr_cFv);
            R(3) = R(29) + 1528;
            R(4) = -1;
            BL(0x80A59FF8u, hle___dt__Q23m3d11anmTexSrt_cFv);
            R(3) = R(29) + 1460;
            R(4) = -1;
            BL(0x80A5A004u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(29) + 1416;
            R(4) = -1;
            BL(0x80A5A010u, hle___dt__Q23m3d11anmTexSrt_cFv);
            R(3) = R(29) + 1348;
            R(4) = -1;
            BL(0x80A5A01Cu, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(29) + 1316;
            R(4) = -1;
            BL(0x80A5A028u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(29);
            R(4) = 0;
            BL(0x80A5A034u, hle___dt__5dEn_cFv);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80A5A044u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80A5A070: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, largebarnar_static_init_5a070: static initialiser of daEnLargeBarnar_c: the virtual states Wait 0x80B183AC and Fire 0x80B183EC over daEnBarnar_c's Wait and Fire (fn_3_B7550, fn_3_B7540), named (0x80AF8A88, 0x80AF8AA8) and registered for destruction) */
static void lbn_staticInit(GM_CTX) {
    I2_FN(0x80A5A070u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B00000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, LBN_PROFILE);
    R(5) = LBN_PTMF;
    R(11) = gm_u32(LBN_PTMF);
    R(4) = LBN_PTMF + 12;
    R(3) = LBN_PTMF + 24;
    R(10) = gm_u32(LBN_PTMF + 4);
    NV_R(28, LBN_BSS_83A0);
    R(9) = gm_u32(LBN_PTMF + 8);
    NV_R(27, LBN_STR_WAIT);
    R(8) = gm_u32(LBN_PTMF + 12);
    R(7) = gm_u32(LBN_PTMF + 16);
    R(6) = gm_u32(LBN_PTMF + 20);
    R(5) = gm_u32(LBN_PTMF + 24);
    R(4) = gm_u32(LBN_PTMF + 28);
    R(0) = gm_u32(LBN_PTMF + 32);
    gm_set_u32(sp + 44, R(11));
    gm_set_u32(sp + 48, R(10));
    gm_set_u32(sp + 52, R(9));
    gm_set_u32(sp + 56, R(8));
    gm_set_u32(sp + 60, R(7));
    gm_set_u32(sp + 64, R(6));
    gm_set_u32(sp + 68, R(5));
    gm_set_u32(sp + 72, R(4));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A5A0F0u, hle_fn_3_B7550);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = LBN_BSS_83AC;
    BL(0x80A5A100u, hle___ct__12dStateBase_cFPCc);
    R(3) = LBN_BSS_83AC;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    NV_R(30, 0x80B00000u);
    R(11) = gm_u32(sp + 76);
    NV_R(30, LBN_DATA_8AC8);
    R(10) = gm_u32(sp + 56);
    NV_R(31, 0x80A60000u);
    R(9) = gm_u32(sp + 60);
    R(4) = D_80A5A2B0;
    R(8) = gm_u32(sp + 64);
    R(5) = LBN_BSS_83A0;
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(LBN_BSS_83B8, R(27));
    gm_set_u32(LBN_BSS_83BC, R(12));
    gm_set_u32(LBN_BSS_83C0, R(11));
    gm_set_u32(LBN_BSS_83C4, R(10));
    gm_set_u32(LBN_BSS_83C8, R(9));
    gm_set_u32(LBN_BSS_83CC, R(8));
    gm_set_u32(LBN_BSS_83D0, R(7));
    gm_set_u32(LBN_BSS_83D4, R(6));
    gm_set_u32(LBN_BSS_83D8, R(0));
    gm_set_u32(LBN_BSS_83AC, R(30));
    gm_set_u32(LBN_BSS_83DC, R(26));
    BL(0x80A5A16Cu, __register_global_object_809A2E40);
    R(5) = LBN_PTMF + 36;
    R(4) = LBN_PTMF + 48;
    R(3) = LBN_PTMF + 60;
    R(11) = gm_u32(LBN_PTMF + 36);
    R(10) = gm_u32(LBN_PTMF + 40);
    NV_R(27, LBN_STR_FIRE);
    R(9) = gm_u32(LBN_PTMF + 44);
    R(8) = gm_u32(LBN_PTMF + 48);
    R(7) = gm_u32(LBN_PTMF + 52);
    R(6) = gm_u32(LBN_PTMF + 56);
    R(5) = gm_u32(LBN_PTMF + 60);
    R(4) = gm_u32(LBN_PTMF + 64);
    R(0) = gm_u32(LBN_PTMF + 68);
    gm_set_u32(sp + 8, R(11));
    gm_set_u32(sp + 12, R(10));
    gm_set_u32(sp + 16, R(9));
    gm_set_u32(sp + 20, R(8));
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    gm_set_u32(sp + 36, R(4));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A5A1C8u, hle_fn_3_B7540);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = LBN_BSS_83EC;
    BL(0x80A5A1D8u, hle___ct__12dStateBase_cFPCc);
    R(3) = LBN_BSS_83EC;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = D_80A5A2B0;
    R(11) = gm_u32(sp + 40);
    R(5) = LBN_BSS_83E0;
    R(10) = gm_u32(sp + 20);
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(LBN_BSS_83F8, R(27));
    gm_set_u32(LBN_BSS_83FC, R(12));
    gm_set_u32(LBN_BSS_8400, R(11));
    gm_set_u32(LBN_BSS_8404, R(10));
    gm_set_u32(LBN_BSS_8408, R(9));
    gm_set_u32(LBN_BSS_840C, R(8));
    gm_set_u32(LBN_BSS_8410, R(7));
    gm_set_u32(LBN_BSS_8414, R(6));
    gm_set_u32(LBN_BSS_8418, R(0));
    gm_set_u32(LBN_BSS_83EC, R(30));
    gm_set_u32(LBN_BSS_841C, R(29));
    BL(0x80A5A238u, __register_global_object_809A2E40);
    R(11) = sp + 112;
}

/* 0x80A5A310: a state's base StateID (sFStateVirtualID_c: returns 0x80B118F4, 0x80B118F4) - (gm_en_enemies.c, largebarnar_base_state_fire_5a310: returns daEnBarnar_c's StateID_Fire 0x80B118F4) */
static void lbn_superID_Fire(GM_CTX) {
    R(3) = LBN_BSS_18F4;
}

/* 0x80A5A320: a state's base StateID (sFStateVirtualID_c: returns 0x80B118B4, 0x80B118B4) - (gm_en_enemies.c, largebarnar_base_state_wait_5a320: returns daEnBarnar_c's StateID_Wait 0x80B118B4) */
static void lbn_superID_Wait(GM_CTX) {
    R(3) = LBN_BSS_18B4;
}

/* ================================================================== daEnLargeKuribo_c (lkb, linked 0x80A5A610-0x80A5B09F) */

/* 0x80A5A610: the profile's build (EN_LARGE_KURIBO): new daEnLargeKuribo_c, its constructor inlined */
static void lkb_build(GM_CTX) {
    I2_FN(0x80A5A610u);
    R(3) = 1904;
    BL(0x80A5A630u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A5A640u, hle___ct__5dEn_cFv);
        R(4) = 0x80300000u;
        R(3) = R(30) + 1316;
        R(4) = D_80304E10;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80A5A654u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80A5A664u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1412);
        R(3) = R(29);
        BL(0x80A5A670u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = 0x80AD0000u;
        R(4) = 0x80330000u;
        R(3) = LKB_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(3));
        R(4) = D_803295D8;
        gm_set_u32(R(30) + 1468, R(31));
        R(3) = R(30) + 1484;
        gm_set_u32(R(30) + 1472, R(4));
        gm_set_u32(R(30) + 1476, R(31));
        gm_set_u32(R(30) + 1480, R(31));
        BL(0x80A5A69Cu, hle___ct__12mAllocator_cFv);
        R(3) = 0x80330000u;
        NV_R(29, R(30) + 1520);
        R(3) = D_80329548;
        gm_set_u32(R(30) + 1472, R(3));
        R(3) = R(29);
        gm_set_u32(R(30) + 1512, R(31));
        BL(0x80A5A6B8u, hle___ct__Q23EGG6EffectFv);
        R(4) = 0x80330000u;
        R(3) = 0x80B00000u;
        R(4) = D_80329958;
        gm_set_u32(R(29) + 0, R(4));
        R(3) = LKB_VTABLE;
        gm_set_u32(R(29) + 276, R(31));
        gm_set_u32(R(29) + 280, R(31));
        gm_set_u8(R(29) + 284, R(31));
        gm_set_u8(R(29) + 285, R(31));
        gm_set_u32(R(29) + 288, R(31));
        gm_set_u32(R(29) + 292, R(31));
        gm_set_u32(R(30) + FB_VTABLE, R(3));
    }
    R(3) = R(30);
}

/* 0x80A5A710: vf2BC (vtable + 0x2BC) (past dEn_c's slots: the class's own) */
static void lkb_vf2BC(GM_CTX) {
    I2_FN(0x80A5A710u);
    R(6) = 0;
    NV_R(31, LKB_RO_2AD0);
    NV_R(30, R(3));
    LFS(0, LKB_RO_2AEC);
    R(4) = R(30);
    STFS(R(3) + AC_SCALE_X, 0);
    R(5) = LKB_RO_2AD0;
    R(7) = LKB_RO_2AE0;
    STFS(R(3) + AC_SCALE_Y, 0);
    STFS(R(3) + AC_SCALE_Z, 0);
    R(3) = R(3) + 492;
    BL(0x80A5A758u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(0) = gm_u8(R(30) + 913);
    R(6) = 0x80430000u;
    LFS(7, LKB_RO_2AF0);
    R(4) = 0x80430000u;
    R(5) = 0x80430000u;
    R(7) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(6, LKB_RO_2AF4);
    R(6) = D_8042BB20;
    LFS(5, LKB_RO_2AF8);
    R(0) = 4;
    LFS(1, LKB_RO_2AFC);
    R(3) = R(30) + 1156;
    LFS(4, D_8042BB08);
    R(4) = 1;
    LFS(3, D_8042BB0C);
    R(5) = 0;
    LFS(2, R(6) + R(7));
    R(6) = 4;
    LFS(0, LKB_RO_2B00);
    STFS(R(30) + 208, 7);
    STFS(R(30) + 212, 6);
    STFS(R(30) + 216, 7);
    STFS(R(30) + 800, 7);
    STFS(R(30) + 804, 6);
    STFS(R(30) + 792, 5);
    STFS(R(30) + 796, 5);
    STFS(R(30) + 808, 4);
    STFS(R(30) + 812, 3);
    STFS(R(30) + AC_POS_Z, 2);
    gm_set_u16(R(30) + 1864, R(0));
    STFS(R(30) + 356, 7);
    STFS(R(30) + 360, 1);
    STFS(R(30) + 364, 0);
    STFS(R(30) + 368, 1);
    BL(0x80A5A7E4u, setSomething__11freezeMgr_cFUiUiUi_800B86F0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(4) = 0x80350000u;
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = D_803535EC;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A5A800u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A5A820: vf2C8 (vtable + 0x2C8) (past dEn_c's slots: the class's own) */
static void lkb_vf2C8(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = LKB_RO_2B08;
    LFS(1, R(5) + R(0));
    LFS(0, LKB_RO_2AF0);
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + AC_SPEED_Y, 0);
}

/* 0x80A5A850: vf2D0 (vtable + 0x2D0) (past dEn_c's slots: the class's own) */
static void lkb_vf2D0(GM_CTX) {
    I2_FN(0x80A5A850u);
    gptr sp = gm_frame_sp;
    int skip_80A5A92C = 0;
    NV_R(31, LKB_RO_2AD0);
    NV_R(30, R(3));
    LFS(0, LKB_RO_2B10);
    R(3) = R(3) + 492;
    STFS(sp + 8, 0);
    STFS(sp + 12, 0);
    STFS(sp + 16, 0);
    BL(0x80A5A888u, isFoot__5dBc_cFv_80070CB0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(1, LKB_RO_2AFC);
        R(3) = R(30) + 1412;
        BL(0x80A5A89Cu, hle_querySomething__Q23m3d6fanm_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            LFS(1, LKB_RO_2B14);
            R(3) = R(30) + 1412;
            BL(0x80A5A8B0u, hle_querySomething__Q23m3d6fanm_cFv);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) skip_80A5A92C = 1;
        }
        if (!skip_80A5A92C) {
            LFS(1, R(30) + 1820);
            R(3) = R(30) + 492;
            LFS(0, LKB_RO_2B18);
            LFS(3, R(30) + 1824);
            LFS(2, R(30) + 1816);
            FS(0, F(1) - F(0));
            STFS(sp + 20, 2);
            STFS(sp + 24, 0);
            STFS(sp + 28, 3);
            BL(0x80A5A8E0u, getFootAttr__5dBc_cFv_80070720);
            R(0) = R(3) & 0xFFFFu;
            cr_cmp_u(ctx, 0, R(0), 0xCu);
            if (CR_BIT(ctx, 2)) {
                R(3) = 0x80B00000u;
                R(5) = sp + 20;
                R(3) = LKB_DATA_8B3C;
                R(7) = sp + 8;
                R(4) = 0;
                R(6) = 0;
                BL(0x80A5A908u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
                return;
            }
            R(3) = 0x80B00000u;
            R(5) = sp + 20;
            R(3) = LKB_DATA_8B50;
            R(7) = sp + 8;
            R(4) = 0;
            R(6) = 0;
            BL(0x80A5A928u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
            return;
        }
        LFS(1, LKB_RO_2B1C);
        R(3) = R(30) + 1412;
        BL(0x80A5A938u, hle_querySomething__Q23m3d6fanm_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            LFS(1, LKB_RO_2B20);
            R(3) = R(30) + 1412;
            BL(0x80A5A94Cu, hle_querySomething__Q23m3d6fanm_cFv);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                return;
            }
        }
        LFS(1, R(30) + 1832);
        R(3) = R(30) + 492;
        LFS(0, LKB_RO_2B18);
        LFS(3, R(30) + 1836);
        LFS(2, R(30) + 1828);
        FS(0, F(1) - F(0));
        STFS(sp + 20, 2);
        STFS(sp + 24, 0);
        STFS(sp + 28, 3);
        BL(0x80A5A97Cu, getFootAttr__5dBc_cFv_80070720);
        R(0) = R(3) & 0xFFFFu;
        cr_cmp_u(ctx, 0, R(0), 0xCu);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0x80B00000u;
            R(5) = sp + 20;
            R(3) = LKB_DATA_8B3C;
            R(7) = sp + 8;
            R(4) = 0;
            R(6) = 0;
            BL(0x80A5A9A4u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        } else {
            R(3) = 0x80B00000u;
            R(5) = sp + 20;
            R(3) = LKB_DATA_8B50;
            R(7) = sp + 8;
            R(4) = 0;
            R(6) = 0;
            BL(0x80A5A9C4u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        }
    }
}

/* 0x80A5A9E0: vf2D4 (vtable + 0x2D4) (past dEn_c's slots: the class's own) */
static void lkb_vf2D4(GM_CTX) {
    I2_FN(0x80A5A9E0u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(0) = (uint32_t)gm_s16(R(3) + 1864);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        R(3) = sp + 24;
        NV_R(31, gm_u32(D_80429D5C));
        R(4) = R(5) + 172;
        BL(0x80A5AA14u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 24;
        R(4) = 514;
        R(6) = 0;
        BL(0x80A5AA28u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (CR_BIT(ctx, 2)) {
            R(4) = 0x80430000u;
            R(3) = sp + 16;
            NV_R(31, gm_u32(D_80429D5C));
            R(4) = R(5) + 172;
            BL(0x80A5AA48u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(31);
            R(5) = sp + 16;
            R(4) = 515;
            R(6) = 0;
            BL(0x80A5AA5Cu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
        } else {
            R(4) = 0x80430000u;
            R(3) = sp + 8;
            NV_R(31, gm_u32(D_80429D5C));
            R(4) = R(5) + 172;
            BL(0x80A5AA74u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(31);
            R(5) = sp + 8;
            R(4) = 516;
            R(6) = 0;
            BL(0x80A5AA88u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
        }
    }
}

/* 0x80A5AAA0: vf2E8 (vtable + 0x2E8) (past dEn_c's slots: the class's own) */
static void lkb_vf2E8(GM_CTX) {
    I2_FN(0x80A5AAA0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    R(6) = 0;
    R(5) = sp + 20;
    LFS(1, LKB_RO_2B24);
    R(7) = 0;
    LFS(0, R(3) + AC_POS_X);
    R(0) = gm_u8(R(3) + 913);
    FS(2, F(1) + F(0));
    LFS(4, R(3) + AC_POS_Z);
    LFS(3, R(3) + AC_POS_Y);
    FS(0, F(0) - F(1));
    NV_R(31, rotl32(R(0), 16) & 0xFFFF0000u);
    STFS(sp + 24, 3);
    STFS(sp + 20, 2);
    R(4) = R(31) | 0x10000000u;
    R(3) = 290;
    STFS(sp + 28, 4);
    STFS(sp + 8, 0);
    STFS(sp + 12, 3);
    STFS(sp + 16, 4);
    BL(0x80A5AB04u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    R(4) = R(31) | 0x11000000u;
    R(5) = sp + 8;
    R(3) = 290;
    R(6) = 0;
    R(7) = 0;
    BL(0x80A5AB1Cu, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
}

/* 0x80A5AB30: vf2EC (vtable + 0x2EC) (past dEn_c's slots: the class's own) */
static void lkb_vf2EC(GM_CTX) {
    I2_FN(0x80A5AB30u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    R(6) = 0;
    LFS(0, LKB_RO_2B28);
    R(5) = sp + 44;
    R(7) = 0;
    LFS(1, LKB_RO_2B2C);
    LFS(2, R(3) + AC_POS_Y);
    R(0) = gm_u8(R(3) + 913);
    FS(4, F(0) + F(2));
    LFS(0, R(3) + AC_POS_X);
    LFS(5, R(3) + AC_POS_Z);
    NV_R(31, rotl32(R(0), 16) & 0xFFFF0000u);
    FS(3, F(1) + F(0));
    STFS(sp + 52, 5);
    FS(0, F(0) - F(1));
    STFS(sp + 48, 4);
    R(4) = R(31) | 0x5u;
    R(3) = 51;
    STFS(sp + 44, 3);
    STFS(sp + 32, 0);
    STFS(sp + 36, 4);
    STFS(sp + 40, 5);
    STFS(sp + 20, 3);
    STFS(sp + 24, 2);
    STFS(sp + 28, 5);
    STFS(sp + 8, 0);
    STFS(sp + 12, 2);
    STFS(sp + 16, 5);
    BL(0x80A5ABB8u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    R(4) = R(31) | 0x1000000u;
    R(5) = sp + 32;
    R(4) = R(4) | 0x5u;
    R(3) = 51;
    R(6) = 0;
    R(7) = 0;
    BL(0x80A5ABD4u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    R(4) = R(31) | 0x2000000u;
    R(5) = sp + 20;
    R(4) = R(4) | 0x5u;
    R(3) = 51;
    R(6) = 0;
    R(7) = 0;
    BL(0x80A5ABF0u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    R(4) = R(31) | 0x3000000u;
    R(5) = sp + 8;
    R(4) = R(4) | 0x5u;
    R(3) = 51;
    R(6) = 0;
    R(7) = 0;
    BL(0x80A5AC0Cu, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
}

/* 0x80A5AC20: vf2DC (vtable + 0x2DC) (past dEn_c's slots: the class's own) */
static void lkb_vf2DC(GM_CTX) {
    I2_FN(0x80A5AC20u);
    gptr sp = gm_frame_sp;
    R(4) = R(3);
    R(3) = sp + 8;
    BL(0x80A5AC38u, hle_Actor_GetVec3WithValuesAdded);
    R(3) = 0x80B00000u;
    R(5) = sp + 8;
    R(3) = LKB_DATA_8B60;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x80A5AC54u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x80A5AC70: CreateIceActors (vtable + 0x22C) (dEn_c's slot: CreateIceActors) */
static void lkb_CreateIceActors(GM_CTX) {
    I2_FN(0x80A5AC70u);
    gptr sp = gm_frame_sp;
    R(7) = 0x80AD0000u;
    R(6) = 0;
    R(7) = LKB_RO_2AD0;
    LFS(3, LKB_RO_2B3C);
    R(4) = LKB_RO_2B30;
    LFS(2, LKB_RO_2B38);
    R(0) = gm_u8(R(3) + 840);
    LFS(6, R(3) + AC_POS_Z);
    R(5) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(4, R(3) + AC_POS_Y);
    LFS(1, R(3) + AC_POS_X);
    R(0) = 3;
    LFS(0, R(4) + R(5));
    FS(5, F(4) - F(2));
    gm_set_u32(sp + 40, R(6));
    R(4) = sp + 32;
    FS(4, F(1) + F(0));
    LFS(2, LKB_RO_2B40);
    gm_set_u32(sp + 36, R(6));
    LFS(1, LKB_RO_2B44);
    R(5) = 1;
    gm_set_u32(sp + 44, R(6));
    LFS(0, LKB_RO_2AF0);
    R(3) = R(3) + 1156;
    gm_set_u32(sp + 48, R(6));
    gm_set_u32(sp + 52, R(6));
    gm_set_u32(sp + 56, R(6));
    gm_set_u32(sp + 60, R(6));
    gm_set_u32(sp + 64, R(6));
    gm_set_u32(sp + 68, R(6));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(6));
    gm_set_u32(sp + 80, R(6));
    gm_set_u32(sp + 84, R(6));
    gm_set_u32(sp + 88, R(6));
    STFS(sp + 20, 4);
    STFS(sp + 24, 5);
    STFS(sp + 28, 6);
    gm_set_u32(sp + 32, R(0));
    STFS(sp + 36, 4);
    STFS(sp + 40, 5);
    STFS(sp + 44, 6);
    STFS(sp + 8, 3);
    STFS(sp + 12, 2);
    STFS(sp + 16, 1);
    STFS(sp + 48, 3);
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
    BL(0x80A5AD64u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    R(4) = 0x809B0000u;
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x80A5AD80u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x80A5ADA0: vf5C (vtable + 0x5C) (dEn_c's slot: _vf5C) */
static void lkb_vf5C(GM_CTX) {
    I2_FN(0x80A5ADA0u);
    NV_R(31, R(3));
    BL(0x80A5ADB8u, fn_800334F0);
    R(3) = R(31);
    BL(0x80A5ADC0u, fn_80033650);
}

/* 0x80A5ADE0: vf2C0 (vtable + 0x2C0) (past dEn_c's slots: the class's own) */
static void lkb_vf2C0(GM_CTX) {
}

/* 0x80A5ADF0: playEnemyDownSound2 (vtable + 0x210) (dEn_c's slot: playEnemyDownSound2) */
static void lkb_playEnemyDownSound2(GM_CTX) {
    I2_FN(0x80A5ADF0u);
    gptr sp = gm_frame_sp;
    R(4) = R(3);
    R(3) = sp + 16;
    NV_R(30, R(5));
    BL(0x80A5AE14u, hle_Actor_GetVec3WithValuesAdded);
    R(3) = R(30);
    BL(0x80A5AE1Cu, getRemotePlayer__6dAudioFi_80069530);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    NV_R(30, gm_u32(D_80429D5C));
    R(3) = sp + 8;
    R(4) = sp + 16;
    BL(0x80A5AE34u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(6) = R(31);
    R(5) = sp + 8;
    R(4) = 371;
    BL(0x80A5AE48u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x80A5AE60: hitCallback_YoshiHipAttk (vtable + 0x11C) */
static void lkb_hitCallback_YoshiHipAttk(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 280);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A5AE70: vf230 (vtable + 0x230) (dEn_c's slot: _vf230) */
static void lkb_vf230(GM_CTX) {
    I2_FN(0x80A5AE70u);
    R(5) = 0x80AD0000u;
    R(4) = LKB_DATA_8E78;
    LFS(1, LKB_RO_2AF0);
    R(5) = 0;
    NV_R(31, R(3));
    BL(0x80A5AE9Cu, fn_80034260);
    R(4) = 0x80AD0000u;
    R(3) = R(31) + 1412;
    LFS(1, LKB_RO_2B48);
    BL(0x80A5AEACu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
}

/* 0x80A5AEC0: vf2E4 (vtable + 0x2E4) (past dEn_c's slots: the class's own) */
static void lkb_vf2E4(GM_CTX) {
}

/* 0x80A5AED0: vf2E0 (vtable + 0x2E0) (past dEn_c's slots: the class's own) */
static void lkb_vf2E0(GM_CTX) {
    I2_FN(0x80A5AED0u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(D_80429D5C));
    R(4) = R(5) + 172;
    BL(0x80A5AEF8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 513;
    R(6) = 0;
    BL(0x80A5AF0Cu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x80A5AF20: vf2D8 (vtable + 0x2D8) (past dEn_c's slots: the class's own) */
static void lkb_vf2D8(GM_CTX) {
    I2_FN(0x80A5AF20u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(D_80429D5C));
    R(4) = R(5) + 172;
    BL(0x80A5AF48u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 512;
    R(6) = 0;
    BL(0x80A5AF5Cu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x80A5AF70: vf2CC (vtable + 0x2CC) (past dEn_c's slots: the class's own) */
static void lkb_vf2CC(GM_CTX) {
    I2_FN(0x80A5AF70u);
    R(5) = 0x80AD0000u;
    R(4) = LKB_DATA_8E70;
    LFS(1, LKB_RO_2AF0);
    R(5) = 0;
    NV_R(31, R(3));
    BL(0x80A5AF9Cu, fn_80034260);
    R(4) = 0x80B00000u;
    R(3) = R(31);
    R(4) = LKB_DATA_8E68;
    R(5) = 0;
    BL(0x80A5AFB0u, fn_800342F0);
}

/* 0x80A5AFD0: dtor (vtable + 0x48) */
static void lkb_dtor(GM_CTX) {
    I2_FN(0x80A5AFD0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(3); R(31) = a_ + 0x5F0u; ctx->xer_ca = R(31) < a_; }
            CR0(ctx, R(31));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0x80330000u;
                R(3) = R(31);
                R(4) = D_80329958;
                gm_set_u32(R(31) + 0, R(4));
                BL(0x80A5B018u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
                cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(31);
                    R(4) = 0;
                    BL(0x80A5B02Cu, hle___dt__Q23EGG6EffectFv);
                }
            }
            R(3) = R(29) + 1472;
            R(4) = -1;
            BL(0x80A5B038u, hle___dt__Q23m3d11anmTexPat_cFv);
            { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80A5B048u, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(29) + 1348;
            R(4) = -1;
            BL(0x80A5B054u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(29) + 1316;
            R(4) = -1;
            BL(0x80A5B060u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(29);
            R(4) = 0;
            BL(0x80A5B06Cu, hle___dt__5dEn_cFv);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80A5B07Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void en11_test_hook(GM_CTX);   /* (below: RT_TEST_EN11, RT_GM_SELFTEST=en11) */
GM_HLE_INT (fn_3_A61B0, A(0), KL_SIZE) { kl_build(GM_PASS); }
GM_HLE_INT (fn_3_A62F0, A(0), KL_SIZE) { kl_buildSearch(GM_PASS); }
GM_HLE_INT (fn_3_A6430, A(0), KL_SIZE) { kl_buildMagnum(GM_PASS); }
GM_HLE_INT (fn_3_A6570, A(0), KL_SIZE) { kl_buildSearchMagnum(GM_PASS); }
GM_HLE_INT (fn_3_A66B0, A(0), KL_SIZE) { kl_create(GM_PASS); }
GM_HLE_INT (fn_3_A6CA0, A(0), KL_SIZE) { kl_execute(GM_PASS); }
GM_HLE_INT (fn_3_A6D40, A(0), KL_SIZE) { kl_draw(GM_PASS); }
GM_HLE_INT (fn_3_A6E40, A(0), KL_SIZE) { kl_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_A6ED0, A(0), KL_SIZE) { kl_callback_9CA0(GM_PASS); }
GM_HLE_VOID(fn_3_A6FE0, A(0), KL_SIZE) { kl_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_A7200, A(0), KL_SIZE) { kl_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_A7210, A(0), KL_SIZE) { kl_Normal_VsEnHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_A7410, A(0), KL_SIZE) { kl_vf254(GM_PASS); }
GM_HLE_VOID(fn_3_A7480, A(0), KL_SIZE) { kl_addScoreWhenHit(GM_PASS); }
GM_HLE_VOID(fn_3_A7510, A(0), KL_SIZE) { kl_vf278(GM_PASS); }
GM_HLE_VOID(fn_3_A7520, A(0), KL_SIZE) { kl_killedByLevelClear(GM_PASS); }
GM_HLE_VOID(fn_3_A7590, A(0), KL_SIZE) { kl_fA360(GM_PASS); }
GM_HLE_VOID(fn_3_A76A0, A(0), KL_SIZE) { kl_vf8C(GM_PASS); }
GM_HLE_VOID(fn_3_A7770, A(0), KL_SIZE) { kl_CreateIceActors(GM_PASS); }
GM_HLE_VOID(fn_3_A7910, A(0), KL_SIZE) { kl_vf230(GM_PASS); }
GM_HLE_VOID(fn_3_A7A00, A(0), KL_SIZE) { kl_removeMyActivePhysics(GM_PASS); }
GM_HLE_VOID(fn_3_A7A50, A(0), KL_SIZE) { kl_addMyActivePhysics(GM_PASS); }
GM_HLE_VOID(fn_3_A7AA0, A(0), KL_SIZE) { kl_fA870(GM_PASS); }
GM_HLE_VOID(fn_3_A7B60, A(0), KL_SIZE) { kl_fA930(GM_PASS); }
GM_HLE_INT (fn_3_A7C40, A(0), KL_SIZE) { kl_hitCallback_Shell(GM_PASS); }
GM_HLE_INT (fn_3_A7DE0, A(0), KL_SIZE) { kl_hitCallback_Star(GM_PASS); }
GM_HLE_INT (fn_3_A7F90, A(0), KL_SIZE) { kl_hitCallback_Spin(GM_PASS); }
GM_HLE_INT (fn_3_A8000, A(0), KL_SIZE) { kl_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_3_A8070, A(0), KL_SIZE) { kl_hitCallback_YoshiHipAttk(GM_PASS); }
GM_HLE_VOID(fn_3_A8080, A(0), KL_SIZE) { kl_fAE50(GM_PASS); }
GM_HLE_VOID(fn_3_A8200, A(0), KL_SIZE) { kl_fAFD0(GM_PASS); }
GM_HLE_VOID(fn_3_A8380, A(0), KL_SIZE) { kl_fB150(GM_PASS); }
GM_HLE_VOID(fn_3_A85D0, A(0), KL_SIZE) { kl_fB3A0(GM_PASS); }
GM_HLE_VOID(fn_3_A8860, A(0), KL_SIZE) { kl_fB630(GM_PASS); }
GM_HLE_VOID(fn_3_A8900, A(0), KL_SIZE) { kl_fB6D0(GM_PASS); }
GM_HLE_VOID(fn_3_A8930, A(0), KL_SIZE) { kl_fB700(GM_PASS); }
GM_HLE_VOID(fn_3_A89B0, A(0), KL_SIZE) { kl_fB780(GM_PASS); }
GM_HLE_VOID(fn_3_A8A10, A(0), KL_SIZE) { kl_fB7E0(GM_PASS); }
GM_HLE_VOID(fn_3_A8B20, A(0), KL_SIZE) { kl_fB8F0(GM_PASS); }
GM_HLE_VOID(fn_3_A8B40, A(0), KL_SIZE) { kl_fB910(GM_PASS); }
GM_HLE_VOID(fn_3_A8B70, A(0), KL_SIZE) { kl_fB940(GM_PASS); }
GM_HLE_VOID(fn_3_A8C40, A(0), KL_SIZE) { kl_fBA10(GM_PASS); }
GM_HLE_VOID(fn_3_A8D00, A(0), KL_SIZE) { kl_fBAD0(GM_PASS); }
GM_HLE_VOID(fn_3_A8EF0, A(0), KL_SIZE) { kl_fBCC0(GM_PASS); }
GM_HLE_VOID(fn_3_A9160, A(0), KL_SIZE) { kl_fBF30(GM_PASS); }
GM_HLE_VOID(fn_3_A91C0, A(0), KL_SIZE) { kl_fBF90(GM_PASS); }
GM_HLE_VOID(fn_3_A91F0, A(0), KL_SIZE) { kl_fBFC0(GM_PASS); }
GM_HLE_VOID(fn_3_A9260, A(0), KL_SIZE) { kl_fC030(GM_PASS); }
GM_HLE_VOID(fn_3_A9300, A(0), KL_SIZE) { kl_fC0D0(GM_PASS); }
GM_HLE_VOID(fn_3_A94F0, A(0), KL_SIZE) { kl_fC2C0(GM_PASS); }
GM_HLE_VOID(fn_3_A9540, A(0), KL_SIZE) { kl_fC310(GM_PASS); }
GM_HLE_VOID(fn_3_A9630, A(0), KL_SIZE) { kl_fC400(GM_PASS); }
GM_HLE_VOID(fn_3_A9640, A(0), KL_SIZE) { kl_initializeState_MagMove(GM_PASS); }
GM_HLE_VOID(fn_3_A9690, A(0), KL_SIZE) { kl_finalizeState_MagMove(GM_PASS); }
GM_HLE_VOID(fn_3_A96A0, A(0), KL_SIZE) { kl_executeState_MagMove(GM_PASS); }
GM_HLE_VOID(fn_3_A97B0, A(0), KL_SIZE) { kl_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_A9800, A(0), KL_SIZE) { kl_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_A9810, A(0), KL_SIZE) { kl_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_A99B0, A(0), KL_SIZE) { kl_initializeState_SearchMove(GM_PASS); }
GM_HLE_VOID(fn_3_A99E0, A(0), KL_SIZE) { kl_finalizeState_SearchMove(GM_PASS); }
GM_HLE_VOID(fn_3_A99F0, A(0), KL_SIZE) { kl_executeState_SearchMove(GM_PASS); }
GM_HLE_VOID(fn_3_A9B40, A(0), KL_SIZE) { kl_initializeState_SearchMagMove(GM_PASS); }
GM_HLE_VOID(fn_3_A9B70, A(0), KL_SIZE) { kl_finalizeState_SearchMagMove(GM_PASS); }
GM_HLE_VOID(fn_3_A9B80, A(0), KL_SIZE) { kl_executeState_SearchMagMove(GM_PASS); }
GM_HLE_VOID(fn_3_A9D50, A(0), KL_SIZE) { kl_initializeState_DieBigFall(GM_PASS); }
GM_HLE_VOID(fn_3_A9E00, A(0), KL_SIZE) { kl_finalizeState_DieBigFall(GM_PASS); }
GM_HLE_VOID(fn_3_A9E10, A(0), KL_SIZE) { kl_executeState_DieBigFall(GM_PASS); }
GM_HLE_VOID(fn_3_A9E20, A(0), KL_SIZE) { kl_initializeState_DieOther(GM_PASS); }
GM_HLE_VOID(fn_3_A9ED0, A(0), KL_SIZE) { kl_finalizeState_DieOther(GM_PASS); }
GM_HLE_VOID(fn_3_A9EE0, A(0), KL_SIZE) { kl_executeState_DieOther(GM_PASS); }
GM_HLE_VOID(fn_3_A9F60, A(0), KL_SIZE) { kl_initializeState_DieGoal(GM_PASS); }
GM_HLE_VOID(fn_3_A9F70, A(0), KL_SIZE) { kl_finalizeState_DieGoal(GM_PASS); }
GM_HLE_VOID(fn_3_A9F80, A(0), KL_SIZE) { kl_executeState_DieGoal(GM_PASS); }
GM_HLE_VOID(fn_3_A9F90, A(0), KL_SIZE) { kl_initializeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_AA000, A(0), KL_SIZE) { kl_finalizeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_AA010, A(0), KL_SIZE) { kl_executeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_AA0A0, A(0), KL_SIZE) { kl_initializeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_AA0B0, A(0), KL_SIZE) { kl_finalizeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_AA0C0, A(0), KL_SIZE) { kl_executeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_AA1B0, A(0), KL_SIZE) { kl_initializeState_EatOut(GM_PASS); }
GM_HLE_VOID(fn_3_AA1C0, A(0), KL_SIZE) { kl_finalizeState_EatOut(GM_PASS); }
GM_HLE_VOID(fn_3_AA1D0, A(0), KL_SIZE) { kl_executeState_EatOut(GM_PASS); }
GM_HLE_VOID(fn_3_AA240, A(0), KL_SIZE) { kl_fD010(GM_PASS); }
GM_HLE_VOID(fn_3_AA270, A(0), KL_SIZE) { kl_fD040(GM_PASS); }
GM_HLE_VOID(fn_3_AA2F0, A(0), KL_SIZE) { kl_fD0C0(GM_PASS); }
GM_HLE_VOID(fn_3_AA310, A(0), KL_SIZE) { kl_fD0E0(GM_PASS); }
GM_HLE_VOID(fn_3_AA390, A(0), KL_SIZE) { kl_fD160(GM_PASS); }
GM_HLE_VOID(fn_3_AA3B0, A(0), KL_SIZE) { kl_playEnemyDownSound2(GM_PASS); }
GM_HLE_INT (fn_3_AA3C0, A(0), KL_SIZE) { kl_hitCallback_Fire(GM_PASS); }
GM_HLE_INT (fn_3_AA3F0, A(0), KL_SIZE) { kl_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_AA510, KL_SID_BASE, KL_SID_LEN) { kl_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_AADE0, A(0), KL_SIZE) { kl_superID_DieFall(GM_PASS); }
GM_HLE_INT (fn_3_AADF0, A(0), KL_SIZE) { kl_superID_DieFumi(GM_PASS); }
GM_HLE_INT (fn_3_AAE00, A(0), KL_SIZE) { kl_superID_DieOther(GM_PASS); }
GM_HLE_INT (fn_3_AAE10, A(0), KL_SIZE) { kl_superID_EatOut(GM_PASS); }
GM_HLE_INT (fn_3_AAE20, A(0), KL_SIZE) { kl_superID_DieGoal(GM_PASS); }
GM_HLE_INT (fn_3_AAE30, A(0), KL_SIZE) { kl_superID_DieBigFall(GM_PASS); }
GM_HLE_INT (fn_3_AB120, A(0), KH_SIZE) { kh_build(GM_PASS); }
GM_HLE_INT (fn_3_AB2D0, A(0), KH_SIZE) { kh_buildKiller(GM_PASS); }
GM_HLE_INT (fn_3_AB480, A(0), KH_SIZE) { kh_buildSlide(GM_PASS); }
GM_HLE_INT (fn_3_AB630, A(0), KH_SIZE) { kh_create(GM_PASS); }
GM_HLE_INT (fn_3_ABC20, A(0), KH_SIZE) { en11_test_hook(GM_PASS); kh_execute(GM_PASS); }
GM_HLE_INT (fn_3_ABD10, A(0), KH_SIZE) { kh_draw(GM_PASS); }
GM_HLE_INT (fn_3_ABD70, A(0), KH_SIZE) { kh_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_ABDA0, A(0), KH_SIZE) { kh_fEB70(GM_PASS); }
GM_HLE_VOID(fn_3_ABDE0, A(0), KH_SIZE) { kh_fEBB0(GM_PASS); }
GM_HLE_VOID(fn_3_ABDF0, A(0), KH_SIZE) { kh_fEBC0(GM_PASS); }
GM_HLE_VOID(fn_3_ABE00, A(0), KH_SIZE) { kh_fEBD0(GM_PASS); }
GM_HLE_VOID(fn_3_ABE80, A(0), KH_SIZE) { kh_fEC50(GM_PASS); }
GM_HLE_VOID(fn_3_AC020, A(0), KH_SIZE) { kh_fEDF0(GM_PASS); }
GM_HLE_VOID(fn_3_AC180, A(0), KH_SIZE) { kh_fEF50(GM_PASS); }
GM_HLE_VOID(fn_3_AC270, A(0), KH_SIZE) { kh_fF040(GM_PASS); }
GM_HLE_VOID(fn_3_AC520, A(0), KH_SIZE) { kh_fF2F0(GM_PASS); }
GM_HLE_VOID(fn_3_AC780, A(0), KH_SIZE) { kh_fF550(GM_PASS); }
GM_HLE_VOID(fn_3_ACB10, A(0), KH_SIZE) { kh_fF8E0(GM_PASS); }
GM_HLE_VOID(fn_3_ACC30, A(0), KH_SIZE) { kh_fFA00(GM_PASS); }
GM_HLE_VOID(fn_3_ACC60, A(0), KH_SIZE) { kh_fFA30(GM_PASS); }
GM_HLE_VOID(fn_3_ACDA0, A(0), KH_SIZE) { kh_fFB70(GM_PASS); }
GM_HLE_VOID(fn_3_ACEB0, A(0), KH_SIZE) { kh_fFC80(GM_PASS); }
GM_HLE_VOID(fn_3_ACF20, A(0), KH_SIZE) { kh_fFCF0(GM_PASS); }
GM_HLE_VOID(fn_3_AD3A0, A(0), KH_SIZE) { kh_f0170(GM_PASS); }
GM_HLE_VOID(fn_3_AD590, A(0), KH_SIZE) { kh_f0360(GM_PASS); }
GM_HLE_VOID(fn_3_AD5E0, A(0), KH_SIZE) { kh_callback_03B0(GM_PASS); }
GM_HLE_VOID(fn_3_AD640, A(0), KH_SIZE) { kh_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_AD670, A(0), KH_SIZE) { kh_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_AD680, A(0), KH_SIZE) { kh_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_AD6D0, A(0), KH_SIZE) { kh_initializeState_Slide(GM_PASS); }
GM_HLE_VOID(fn_3_AD740, A(0), KH_SIZE) { kh_finalizeState_Slide(GM_PASS); }
GM_HLE_VOID(fn_3_AD750, A(0), KH_SIZE) { kh_executeState_Slide(GM_PASS); }
GM_HLE_VOID(fn_3_AD8C0, A(0), KH_SIZE) { kh_initializeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_3_ADB50, A(0), KH_SIZE) { kh_finalizeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_3_ADB60, A(0), KH_SIZE) { kh_executeState_Fall(GM_PASS); }
GM_HLE_INT (fn_3_ADDE0, A(0), KH_SIZE) { kh_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_ADED0, KH_SID_BASE, KH_SID_LEN) { kh_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_AE2D0, A(0), KK_SIZE) { kk_build(GM_PASS); }
GM_HLE_VOID(fn_3_AE3F0, A(0), KK_SIZE) { kk_f11C0(GM_PASS); }
GM_HLE_INT (fn_3_AE430, A(0), KK_SIZE) { kk_create(GM_PASS); }
GM_HLE_INT (fn_3_AE8C0, A(0), KK_SIZE) { kk_execute(GM_PASS); }
GM_HLE_INT (fn_3_AE960, A(0), KK_SIZE) { kk_draw(GM_PASS); }
GM_HLE_INT (fn_3_AE9A0, A(0), KK_SIZE) { kk_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_AE9D0, A(0), KK_SIZE) { kk_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_AEA40, A(0), KK_SIZE) { kk_f1810(GM_PASS); }
GM_HLE_VOID(fn_3_AEDF0, A(0), KK_SIZE) { kk_f1BC0(GM_PASS); }
GM_HLE_VOID(fn_3_AEF60, A(0), KK_SIZE) { kk_f1D30(GM_PASS); }
GM_HLE_VOID(fn_3_AF080, A(0), KK_SIZE) { kk_killedByLevelClear(GM_PASS); }
GM_HLE_VOID(fn_3_AF0D0, A(0), KK_SIZE) { kk_f1EA0(GM_PASS); }
GM_HLE_VOID(fn_3_AF1C0, A(0), KK_SIZE) { kk_f1F90(GM_PASS); }
GM_HLE_VOID(fn_3_AF230, A(0), KK_SIZE) { kk_f2000(GM_PASS); }
GM_HLE_VOID(fn_3_AF280, A(0), KK_SIZE) { kk_f2050(GM_PASS); }
GM_HLE_VOID(fn_3_AF300, A(0), KK_SIZE) { kk_f20D0(GM_PASS); }
GM_HLE_VOID(fn_3_AF380, A(0), KK_SIZE) { kk_f2150(GM_PASS); }
GM_HLE_VOID(fn_3_AF3E0, A(0), KK_SIZE) { kk_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_AF400, A(0), KK_SIZE) { kk_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_AF410, A(0), KK_SIZE) { kk_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_AF4B0, A(0), KK_SIZE) { kk_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_AF5F0, A(0), KK_SIZE) { kk_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_AF600, A(0), KK_SIZE) { kk_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_3_AF770, A(0), KK_SIZE) { kk_hitCallback_Star(GM_PASS); }
GM_HLE_INT (fn_3_AF780, A(0), KK_SIZE) { kk_hitCallback_Ice(GM_PASS); }
GM_HLE_INT (fn_3_AF7B0, A(0), KK_SIZE) { kk_hitCallback_Fire(GM_PASS); }
GM_HLE_INT (fn_3_AF7E0, A(0), KK_SIZE) { kk_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_AF8E0, KK_SID_BASE, KK_SID_LEN) { kk_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_AFC20, A(0), KD_SIZE) { kd_build(GM_PASS); }
GM_HLE_INT (fn_3_AFD10, A(0), KD_SIZE) { kd_execute(GM_PASS); }
GM_HLE_VOID(fn_3_AFD90, A(0), KD_SIZE) { kd_vf288(GM_PASS); }
GM_HLE_VOID(fn_3_AFF30, A(0), KD_SIZE) { kd_vf28C(GM_PASS); }
GM_HLE_VOID(fn_3_AFFB0, A(0), KD_SIZE) { kd_vf290(GM_PASS); }
GM_HLE_VOID(fn_3_B0000, A(0), KD_SIZE) { kd_vf294(GM_PASS); }
GM_HLE_VOID(fn_3_B0050, A(0), KD_SIZE) { kd_vf29C(GM_PASS); }
GM_HLE_VOID(fn_3_B0090, A(0), KD_SIZE) { kd_vf2A4(GM_PASS); }
GM_HLE_VOID(fn_3_B00D0, A(0), KD_SIZE) { kd_vf2B0(GM_PASS); }
GM_HLE_VOID(fn_3_B0120, A(0), KD_SIZE) { kd_vf2AC(GM_PASS); }
GM_HLE_VOID(fn_3_B0180, A(0), KD_SIZE) { kd_vf2A8(GM_PASS); }
GM_HLE_VOID(fn_3_B01D0, A(0), KD_SIZE) { kd_vf2A0(GM_PASS); }
GM_HLE_VOID(fn_3_B0220, A(0), KD_SIZE) { kd_vf280(GM_PASS); }
GM_HLE_INT (fn_3_B0270, A(0), KD_SIZE) { kd_dtor(GM_PASS); }
GM_HLE_INT (fn_3_B0320, A(0), KPN_SIZE) { kpn_build(GM_PASS); }
GM_HLE_INT (fn_3_B0480, A(0), KPN_SIZE) { kpn_create(GM_PASS); }
GM_HLE_INT (fn_3_B0720, A(0), KPN_SIZE) { kpn_execute(GM_PASS); }
GM_HLE_INT (fn_3_B0780, A(0), KPN_SIZE) { kpn_draw(GM_PASS); }
GM_HLE_INT (fn_3_B0850, A(0), KPN_SIZE) { kpn_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_B0880, A(0), KPN_SIZE) { kpn_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_INT (fn_3_B08A0, A(0), KPN_SIZE) { kpn_hitCallback_Fire(GM_PASS); }
GM_HLE_VOID(fn_3_B08D0, A(0), KPN_SIZE) { kpn_Normal_VsEnHitCheck(GM_PASS); }
GM_HLE_INT (fn_3_B0940, A(0), KPN_SIZE) { kpn_hitCallback_Shell(GM_PASS); }
GM_HLE_INT (fn_3_B0A30, A(0), KPN_SIZE) { kpn_hitCallback_Star(GM_PASS); }
GM_HLE_VOID(fn_3_B0B10, A(0), KPN_SIZE) { kpn_CreateIceActors(GM_PASS); }
GM_HLE_VOID(fn_3_B0CD0, A(0), KPN_SIZE) { kpn_removeMyActivePhysics(GM_PASS); }
GM_HLE_VOID(fn_3_B0D10, A(0), KPN_SIZE) { kpn_vf230(GM_PASS); }
GM_HLE_VOID(fn_3_B0DF0, A(0), KPN_SIZE) { kpn_f3BC0(GM_PASS); }
GM_HLE_VOID(fn_3_B1070, A(0), KPN_SIZE) { kpn_f3E40(GM_PASS); }
GM_HLE_VOID(fn_3_B11F0, A(0), KPN_SIZE) { kpn_f3FC0(GM_PASS); }
GM_HLE_VOID(fn_3_B12F0, A(0), KPN_SIZE) { kpn_f40C0(GM_PASS); }
GM_HLE_VOID(fn_3_B1420, A(0), KPN_SIZE) { kpn_f41F0(GM_PASS); }
GM_HLE_VOID(fn_3_B1690, A(0), KPN_SIZE) { kpn_f4460(GM_PASS); }
GM_HLE_VOID(fn_3_B1740, A(0), KPN_SIZE) { kpn_f4510(GM_PASS); }
GM_HLE_VOID(fn_3_B179C, A(0), KPN_SIZE) { kpn_f456C(GM_PASS); }
GM_HLE_VOID(fn_3_B17A0, A(0), KPN_SIZE) { kpn_f4570(GM_PASS); }
GM_HLE_VOID(fn_3_B1810, A(0), KPN_SIZE) { kpn_f45E0(GM_PASS); }
GM_HLE_VOID(fn_3_B1910, A(0), KPN_SIZE) { kpn_f46E0(GM_PASS); }
GM_HLE_VOID(fn_3_B1920, A(0), KPN_SIZE) { kpn_f46F0(GM_PASS); }
GM_HLE_VOID(fn_3_B1990, A(0), KPN_SIZE) { kpn_f4760(GM_PASS); }
GM_HLE_VOID(fn_3_B1A20, A(0), KPN_SIZE) { kpn_f47F0(GM_PASS); }
GM_HLE_VOID(fn_3_B1BB0, A(0), KPN_SIZE) { kpn_f4980(GM_PASS); }
GM_HLE_VOID(fn_3_B1BF0, A(0), KPN_SIZE) { kpn_f49C0(GM_PASS); }
GM_HLE_VOID(fn_3_B1C70, A(0), KPN_SIZE) { kpn_f4A40(GM_PASS); }
GM_HLE_VOID(fn_3_B1D00, A(0), KPN_SIZE) { kpn_f4AD0(GM_PASS); }
GM_HLE_VOID(fn_3_B1D10, A(0), KPN_SIZE) { kpn_f4AE0(GM_PASS); }
GM_HLE_VOID(fn_3_B1DD0, A(0), KPN_SIZE) { kpn_f4BA0(GM_PASS); }
GM_HLE_VOID(fn_3_B1E20, A(0), KPN_SIZE) { kpn_f4BF0(GM_PASS); }
GM_HLE_VOID(fn_3_B1E80, A(0), KPN_SIZE) { kpn_f4C50(GM_PASS); }
GM_HLE_VOID(fn_3_B1EB0, A(0), KPN_SIZE) { kpn_f4C80(GM_PASS); }
GM_HLE_VOID(fn_3_B1F40, A(0), KPN_SIZE) { kpn_initializeState_Swim(GM_PASS); }
GM_HLE_VOID(fn_3_B1F50, A(0), KPN_SIZE) { kpn_finalizeState_Swim(GM_PASS); }
GM_HLE_VOID(fn_3_B1F60, A(0), KPN_SIZE) { kpn_executeState_Swim(GM_PASS); }
GM_HLE_VOID(fn_3_B20B0, A(0), KPN_SIZE) { kpn_initializeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_B20D0, A(0), KPN_SIZE) { kpn_finalizeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_B20E0, A(0), KPN_SIZE) { kpn_executeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_B2190, A(0), KPN_SIZE) { kpn_initializeState_Attack_wait(GM_PASS); }
GM_HLE_VOID(fn_3_B21D0, A(0), KPN_SIZE) { kpn_finalizeState_Attack_wait(GM_PASS); }
GM_HLE_VOID(fn_3_B21E0, A(0), KPN_SIZE) { kpn_executeState_Attack_wait(GM_PASS); }
GM_HLE_VOID(fn_3_B2300, A(0), KPN_SIZE) { kpn_initializeState_Attack_swim(GM_PASS); }
GM_HLE_VOID(fn_3_B2360, A(0), KPN_SIZE) { kpn_finalizeState_Attack_swim(GM_PASS); }
GM_HLE_VOID(fn_3_B2370, A(0), KPN_SIZE) { kpn_executeState_Attack_swim(GM_PASS); }
GM_HLE_VOID(fn_3_B2530, A(0), KPN_SIZE) { kpn_initializeState_AttackRevivalWait(GM_PASS); }
GM_HLE_VOID(fn_3_B25A0, A(0), KPN_SIZE) { kpn_finalizeState_AttackRevivalWait(GM_PASS); }
GM_HLE_VOID(fn_3_B25B0, A(0), KPN_SIZE) { kpn_executeState_AttackRevivalWait(GM_PASS); }
GM_HLE_VOID(fn_3_B2750, A(0), KPN_SIZE) { kpn_initializeState_Die(GM_PASS); }
GM_HLE_VOID(fn_3_B28C0, A(0), KPN_SIZE) { kpn_finalizeState_Die(GM_PASS); }
GM_HLE_VOID(fn_3_B28D0, A(0), KPN_SIZE) { kpn_executeState_Die(GM_PASS); }
GM_HLE_INT (fn_3_B2A50, A(0), KPN_SIZE) { kpn_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_B2B60, KPN_SID_BASE, KPN_SID_LEN) { kpn_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_B3190, A(0), KB_SIZE) { kb_build(GM_PASS); }
GM_HLE_VOID(fn_3_B32E0, A(0), KB_SIZE) { kb_vf2C8(GM_PASS); }
GM_HLE_INT (fn_3_B3640, A(0), KB_SIZE) { kb_doDelete(GM_PASS); }
GM_HLE_INT (fn_3_B3680, A(0), KB_SIZE) { kb_hitCallback_HipAttk(GM_PASS); }
GM_HLE_VOID(fn_3_B36C0, A(0), KB_SIZE) { kb_vf2D4(GM_PASS); }
GM_HLE_VOID(fn_3_B36E0, A(0), KB_SIZE) { kb_vf2CC(GM_PASS); }
GM_HLE_VOID(fn_3_B3890, A(0), KB_SIZE) { kb_CreateIceActors(GM_PASS); }
GM_HLE_VOID(fn_3_B39A0, A(0), KB_SIZE) { kb_initializeState_Down(GM_PASS); }
GM_HLE_VOID(fn_3_B39E0, A(0), KB_SIZE) { kb_finalizeState_Down(GM_PASS); }
GM_HLE_VOID(fn_3_B39F0, A(0), KB_SIZE) { kb_executeState_Down(GM_PASS); }
GM_HLE_VOID(fn_3_B3A50, A(0), KB_SIZE) { kb_initializeState_Born_Split1(GM_PASS); }
GM_HLE_VOID(fn_3_B3B80, A(0), KB_SIZE) { kb_finalizeState_Born_Split1(GM_PASS); }
GM_HLE_VOID(fn_3_B3B90, A(0), KB_SIZE) { kb_executeState_Born_Split1(GM_PASS); }
GM_HLE_VOID(fn_3_B3BA0, A(0), KB_SIZE) { kb_initializeState_Born_Split2(GM_PASS); }
GM_HLE_VOID(fn_3_B3D00, A(0), KB_SIZE) { kb_finalizeState_Born_Split2(GM_PASS); }
GM_HLE_VOID(fn_3_B3D10, A(0), KB_SIZE) { kb_executeState_Born_Split2(GM_PASS); }
GM_HLE_VOID(fn_3_B3F10, A(0), KB_SIZE) { kb_initializeState_BlockAppear(GM_PASS); }
GM_HLE_VOID(fn_3_B3F20, A(0), KB_SIZE) { kb_finalizeState_BlockAppear(GM_PASS); }
GM_HLE_VOID(fn_3_B3F30, A(0), KB_SIZE) { kb_executeState_BlockAppear(GM_PASS); }
GM_HLE_VOID(fn_3_B3F54, A(0), KB_SIZE) { kb_f6D24(GM_PASS); }
GM_HLE_VOID(fn_3_B3F60, A(0), KB_SIZE) { kb_initializeState_EatOut_Ready(GM_PASS); }
GM_HLE_VOID(fn_3_B3F70, A(0), KB_SIZE) { kb_finalizeState_EatOut_Ready(GM_PASS); }
GM_HLE_VOID(fn_3_B3F80, A(0), KB_SIZE) { kb_executeState_EatOut_Ready(GM_PASS); }
GM_HLE_VOID(fn_3_B4000, A(0), KB_SIZE) { kb_initializeState_Dokan_Down(GM_PASS); }
GM_HLE_VOID(fn_3_B40A0, A(0), KB_SIZE) { kb_finalizeState_Dokan_Down(GM_PASS); }
GM_HLE_VOID(fn_3_B40B0, A(0), KB_SIZE) { kb_executeState_Dokan_Down(GM_PASS); }
GM_HLE_VOID(fn_3_B4160, A(0), KB_SIZE) { kb_initializeState_Auto_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_B4280, A(0), KB_SIZE) { kb_finalizeState_Auto_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_B4290, A(0), KB_SIZE) { kb_executeState_Auto_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_B4420, A(0), KB_SIZE) { kb_f71F0(GM_PASS); }
GM_HLE_VOID(fn_3_B45A0, A(0), KB_SIZE) { kb_vf5C(GM_PASS); }
GM_HLE_VOID(fn_3_B45B0, A(0), KB_SIZE) { kb_vf244(GM_PASS); }
GM_HLE_VOID(fn_3_B45C0, A(0), KB_SIZE) { kb_vf240(GM_PASS); }
GM_HLE_VOID(fn_3_B4610, A(0), KB_SIZE) { kb_vf23C(GM_PASS); }
GM_HLE_VOID(fn_3_B4670, A(0), KB_SIZE) { kb_vf2E0(GM_PASS); }
GM_HLE_VOID(fn_3_B4680, A(0), KB_SIZE) { kb_vf2DC(GM_PASS); }
GM_HLE_VOID(fn_3_B46D0, A(0), KB_SIZE) { kb_vf2C4(GM_PASS); }
GM_HLE_VOID(fn_3_B46E0, A(0), KB_SIZE) { kb_vf2C0(GM_PASS); }
GM_HLE_VOID(fn_3_B46F0, A(0), KB_SIZE) { kb_playEnemyDownSound2(GM_PASS); }
GM_HLE_VOID(fn_3_B4760, A(0), KB_SIZE) { kb_vf2B4(GM_PASS); }
GM_HLE_VOID(fn_3_B4770, A(0), KB_SIZE) { kb_vf2B0(GM_PASS); }
GM_HLE_VOID(fn_3_B4780, A(0), KB_SIZE) { kb_vf2E8(GM_PASS); }
GM_HLE_VOID(fn_3_B4790, A(0), KB_SIZE) { kb_vf2E4(GM_PASS); }
GM_HLE_VOID(fn_3_B4850, A(0), KB_SIZE) { kb_vf2EC(GM_PASS); }
GM_HLE_INT (fn_3_B4860, A(0), KB_SIZE) { kb_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_B4960, KB_SID_BASE, KB_SID_LEN) { kb_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_B5050, A(0), LBR_SIZE) { lbr_build(GM_PASS); }
GM_HLE_INT (fn_3_B50D0, A(0), LBR_SIZE) { lbr_create(GM_PASS); }
GM_HLE_VOID(fn_3_B5260, A(0), LBR_SIZE) { lbr_f8030(GM_PASS); }
GM_HLE_INT (fn_3_B5310, A(0), LBR_SIZE) { lbr_execute(GM_PASS); }
GM_HLE_INT (fn_3_B5370, A(0), LBR_SIZE) { lbr_draw(GM_PASS); }
GM_HLE_VOID(fn_3_B53A0, A(0), LBR_SIZE) { lbr_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_B53B0, A(0), LBR_SIZE) { lbr_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_B53C0, A(0), LBR_SIZE) { lbr_f8190(GM_PASS); }
GM_HLE_VOID(fn_3_B54B0, A(0), LBR_SIZE) { lbr_Normal_VsEnHitCheck(GM_PASS); }
GM_HLE_VOID(EN_LandbarrelPlayerCollision, A(0), LBR_SIZE) { lbr_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_B5580, A(0), LBR_SIZE) { lbr_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_INT (fn_3_B55E0, A(0), LBR_SIZE) { lbr_hitCallback_Shell(GM_PASS); }
GM_HLE_VOID(fn_3_B5620, A(0), LBR_SIZE) { lbr_f83F0(GM_PASS); }
GM_HLE_VOID(fn_3_B5A50, A(0), LBR_SIZE) { lbr_f8820(GM_PASS); }
GM_HLE_VOID(fn_3_B5AE0, A(0), LBR_SIZE) { lbr_f88B0(GM_PASS); }
GM_HLE_VOID(fn_3_B5B80, A(0), LBR_SIZE) { lbr_f8950(GM_PASS); }
GM_HLE_VOID(fn_3_B5BD0, A(0), LBR_SIZE) { lbr_f89A0(GM_PASS); }
GM_HLE_VOID(fn_3_B5C40, A(0), LBR_SIZE) { lbr_f8A10(GM_PASS); }
GM_HLE_VOID(fn_3_B5D60, A(0), LBR_SIZE) { lbr_f8B30(GM_PASS); }
GM_HLE_VOID(fn_3_B5E00, A(0), LBR_SIZE) { lbr_initializeState_Air_1st(GM_PASS); }
GM_HLE_VOID(fn_3_B5E20, A(0), LBR_SIZE) { lbr_finalizeState_Air_1st(GM_PASS); }
GM_HLE_VOID(fn_3_B5E30, A(0), LBR_SIZE) { lbr_executeState_Air_1st(GM_PASS); }
GM_HLE_VOID(fn_3_B5F30, A(0), LBR_SIZE) { lbr_initializeState_Air(GM_PASS); }
GM_HLE_VOID(fn_3_B5FA0, A(0), LBR_SIZE) { lbr_finalizeState_Air(GM_PASS); }
GM_HLE_VOID(fn_3_B5FB0, A(0), LBR_SIZE) { lbr_executeState_Air(GM_PASS); }
GM_HLE_VOID(fn_3_B6160, A(0), LBR_SIZE) { lbr_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_B6180, A(0), LBR_SIZE) { lbr_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_B6190, A(0), LBR_SIZE) { lbr_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_B6340, A(0), LBR_SIZE) { lbr_initializeState_Break(GM_PASS); }
GM_HLE_VOID(fn_3_B63E0, A(0), LBR_SIZE) { lbr_finalizeState_Break(GM_PASS); }
GM_HLE_VOID(fn_3_B63F0, A(0), LBR_SIZE) { lbr_executeState_Break(GM_PASS); }
GM_HLE_VOID(fn_3_B6400, A(0), LBR_SIZE) { lbr_addScoreWhenHit(GM_PASS); }
GM_HLE_INT (fn_3_B6410, A(0), LBR_SIZE) { lbr_hitCallback_Ice(GM_PASS); }
GM_HLE_INT (fn_3_B6440, A(0), LBR_SIZE) { lbr_hitCallback_Fire(GM_PASS); }
GM_HLE_VOID(fn_3_B6470, A(0), LBR_SIZE) { lbr_kill(GM_PASS); }
GM_HLE_INT (fn_3_B64A0, A(0), LBR_SIZE) { lbr_hitCallback_PenguinSlide(GM_PASS); }
GM_HLE_INT (fn_3_B64D0, A(0), LBR_SIZE) { lbr_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_3_B6500, A(0), LBR_SIZE) { lbr_hitCallback_Spin(GM_PASS); }
GM_HLE_INT (fn_3_B6530, A(0), LBR_SIZE) { lbr_hitCallback_Large(GM_PASS); }
GM_HLE_INT (fn_3_B6560, A(0), LBR_SIZE) { lbr_hitCallback_Slip(GM_PASS); }
GM_HLE_INT (fn_3_B6570, A(0), LBR_SIZE) { lbr_hitCallback_Star(GM_PASS); }
GM_HLE_INT (fn_3_B65A0, A(0), LBR_SIZE) { lbr_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_B6620, LBR_SID_BASE, LBR_SID_LEN) { lbr_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_B6AE0, A(0), LBN_SIZE) { lbn_build(GM_PASS); }
GM_HLE_VOID(fn_3_B6C60, A(0), LBN_SIZE) { lbn_vf29C(GM_PASS); }
GM_HLE_VOID(fn_3_B6CB0, A(0), LBN_SIZE) { lbn_vf298(GM_PASS); }
GM_HLE_VOID(fn_3_B6D00, A(0), LBN_SIZE) { lbn_f9AD0(GM_PASS); }
GM_HLE_VOID(fn_3_B6D40, A(0), LBN_SIZE) { lbn_callback_9B10(GM_PASS); }
GM_HLE_VOID(fn_3_B6D80, A(0), LBN_SIZE) { lbn_callback_9B50(GM_PASS); }
GM_HLE_VOID(fn_3_B6DC0, A(0), LBN_SIZE) { lbn_callback_9B90(GM_PASS); }
GM_HLE_VOID(fn_3_B6E00, A(0), LBN_SIZE) { lbn_callback_9BD0(GM_PASS); }
GM_HLE_VOID(fn_3_B6E40, A(0), LBN_SIZE) { lbn_initializeState_Fire(GM_PASS); }
GM_HLE_VOID(fn_3_B6E90, A(0), LBN_SIZE) { lbn_finalizeState_Fire(GM_PASS); }
GM_HLE_VOID(fn_3_B6EA0, A(0), LBN_SIZE) { lbn_executeState_Fire(GM_PASS); }
GM_HLE_VOID(fn_3_B6F90, A(0), LBN_SIZE) { lbn_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_B6FA0, A(0), LBN_SIZE) { lbn_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_B6FB0, A(0), LBN_SIZE) { lbn_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_B70C0, A(0), LBN_SIZE) { lbn_vf2A8(GM_PASS); }
GM_HLE_VOID(fn_3_B70D0, A(0), LBN_SIZE) { lbn_vf2A0(GM_PASS); }
GM_HLE_INT (fn_3_B7120, A(0), LBN_SIZE) { lbn_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_B72A0, LBN_SID_BASE, LBN_SID_LEN) { lbn_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_B7540, A(0), LBN_SIZE) { lbn_superID_Fire(GM_PASS); }
GM_HLE_INT (fn_3_B7550, A(0), LBN_SIZE) { lbn_superID_Wait(GM_PASS); }
GM_HLE_INT (fn_3_B7840, A(0), LKB_SIZE) { lkb_build(GM_PASS); }
GM_HLE_VOID(fn_3_B7940, A(0), LKB_SIZE) { lkb_vf2BC(GM_PASS); }
GM_HLE_VOID(fn_3_B7A50, A(0), LKB_SIZE) { lkb_vf2C8(GM_PASS); }
GM_HLE_VOID(fn_3_B7A80, A(0), LKB_SIZE) { lkb_vf2D0(GM_PASS); }
GM_HLE_VOID(fn_3_B7C10, A(0), LKB_SIZE) { lkb_vf2D4(GM_PASS); }
GM_HLE_VOID(fn_3_B7CD0, A(0), LKB_SIZE) { lkb_vf2E8(GM_PASS); }
GM_HLE_VOID(fn_3_B7D60, A(0), LKB_SIZE) { lkb_vf2EC(GM_PASS); }
GM_HLE_VOID(fn_3_B7E50, A(0), LKB_SIZE) { lkb_vf2DC(GM_PASS); }
GM_HLE_VOID(fn_3_B7EA0, A(0), LKB_SIZE) { lkb_CreateIceActors(GM_PASS); }
GM_HLE_VOID(fn_3_B7FD0, A(0), LKB_SIZE) { lkb_vf5C(GM_PASS); }
GM_HLE_VOID(fn_3_B8010, A(0), LKB_SIZE) { lkb_vf2C0(GM_PASS); }
GM_HLE_VOID(fn_3_B8020, A(0), LKB_SIZE) { lkb_playEnemyDownSound2(GM_PASS); }
GM_HLE_INT (fn_3_B8090, A(0), LKB_SIZE) { lkb_hitCallback_YoshiHipAttk(GM_PASS); }
GM_HLE_VOID(fn_3_B80A0, A(0), LKB_SIZE) { lkb_vf230(GM_PASS); }
GM_HLE_VOID(fn_3_B80F0, A(0), LKB_SIZE) { lkb_vf2E4(GM_PASS); }
GM_HLE_VOID(fn_3_B8100, A(0), LKB_SIZE) { lkb_vf2E0(GM_PASS); }
GM_HLE_VOID(fn_3_B8150, A(0), LKB_SIZE) { lkb_vf2D8(GM_PASS); }
GM_HLE_VOID(fn_3_B81A0, A(0), LKB_SIZE) { lkb_vf2CC(GM_PASS); }
GM_HLE_INT (fn_3_B8200, A(0), LKB_SIZE) { lkb_dtor(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=en11)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included -, no loops, no addresses of the program: the empty ones, the states' small initializes /
   finalizes, the virtuals that return a constant, the small getters and setters; chosen by a script
   over the converted bodies) over a scratch object whose words are small numbers or pointers into
   the scratch (the low 128 KB, where a small number used as a pointer lands, compared and put back
   too); a further argument the body reads is a pointer into the scratch ('P'). Run once from
   the Bill Blasters' execute (3-2: RT_WARP=2,1,0,0, from the start). Not here: what needs the
   models, the background, the players, the sounds and the state machines. */
#define E11_SCRATCH         0x80380000u
#define E11_SCRATCH_LEN     0x3000      /* (the classes are up to 0x1818 bytes) */
#define E11_S_PTR           (E11_SCRATCH + 0x1000)
#define E11_S_PTRS          0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define E11_LOWMEM          0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define E11_LOWMEM_LEN      0x20000
#define E11_ROUNDS          300
static const gm_test_t e11_tests[] = {
    GM_TEST(fn_3_A8930, 0, "PPP"), GM_TEST(fn_3_A89B0, 0, ""), GM_TEST(fn_3_A8A10, 0, ""), GM_TEST(fn_3_A8B20, 0, ""),
    GM_TEST(fn_3_A8B40, 0, "P"), GM_TEST(fn_3_A9630, 0, ""), GM_TEST(fn_3_A9690, 0, ""), GM_TEST(fn_3_A9800, 0, ""),
    GM_TEST(fn_3_A99E0, 0, ""), GM_TEST(fn_3_A9B70, 0, ""), GM_TEST(fn_3_A9F60, 0, ""), GM_TEST(fn_3_AA1C0, 0, ""),
    GM_TEST(fn_3_AA3B0, 0, ""), GM_TEST(fn_3_AD640, 0, ""), GM_TEST(fn_3_AD670, 0, ""), GM_TEST(fn_3_AD740, 0, ""),
    GM_TEST(fn_3_ADB50, 0, ""), GM_TEST(fn_3_AF230, 0, ""), GM_TEST(fn_3_AF280, 0, "P"), GM_TEST(fn_3_AF3E0, 0, ""),
    GM_TEST(fn_3_AF400, 0, ""), GM_TEST(fn_3_AF5F0, 0, ""), GM_TEST(fn_3_AF770, GMV_RET, ""), GM_TEST(fn_3_B179C, 0, ""),
    GM_TEST(fn_3_B1E20, 0, "P"), GM_TEST(fn_3_B1E80, 0, "P"), GM_TEST(fn_3_B1EB0, 0, ""), GM_TEST(fn_3_B1F40, 0, ""),
    GM_TEST(fn_3_B1F50, 0, ""), GM_TEST(fn_3_B20B0, 0, ""), GM_TEST(fn_3_B20D0, 0, ""), GM_TEST(fn_3_B21D0, 0, ""),
    GM_TEST(fn_3_B2360, 0, ""), GM_TEST(fn_3_B25A0, 0, ""), GM_TEST(fn_3_B28C0, 0, ""), GM_TEST(fn_3_B39E0, 0, ""),
    GM_TEST(fn_3_B3B80, 0, ""), GM_TEST(fn_3_B3D00, 0, ""), GM_TEST(fn_3_B3F54, 0, ""), GM_TEST(fn_3_B3F70, 0, ""),
    GM_TEST(fn_3_B40A0, 0, ""), GM_TEST(fn_3_B4280, 0, ""), GM_TEST(fn_3_B45B0, 0, ""), GM_TEST(fn_3_B4670, 0, ""),
    GM_TEST(fn_3_B46E0, 0, ""), GM_TEST(fn_3_B4850, 0, ""), GM_TEST(fn_3_B53A0, 0, ""), GM_TEST(fn_3_B53B0, GMV_RET, ""),
    GM_TEST(fn_3_B5B80, 0, ""), GM_TEST(fn_3_B5E20, 0, ""), GM_TEST(fn_3_B5FA0, 0, ""), GM_TEST(fn_3_B6180, 0, ""),
    GM_TEST(fn_3_B63E0, 0, ""), GM_TEST(fn_3_B63F0, 0, ""), GM_TEST(fn_3_B6400, 0, ""), GM_TEST(fn_3_B6560, GMV_RET, ""),
    GM_TEST(fn_3_B6F90, 0, ""), GM_TEST(fn_3_B6FA0, 0, ""), GM_TEST(fn_3_B70C0, 0, ""), GM_TEST(fn_3_B8010, 0, ""),
    GM_TEST(fn_3_B80F0, 0, ""),
};
static void e11_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < E11_SCRATCH_LEN; a += 4)
        gm_set_u32(E11_SCRATCH + a, gm_rand() % 2 ? E11_SCRATCH + (gm_rand() % E11_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t e11_arg(char k) {
    if (k == 'P') return E11_S_PTR;
    return 0xDEADBEEFu;
}
static void e11_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("en11")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { E11_SCRATCH, E11_SCRATCH_LEN, E11_LOWMEM, E11_LOWMEM_LEN };
    const gm_selftest_t t = { "en11", e11_tests, (int)(sizeof e11_tests / sizeof *e11_tests), E11_ROUNDS, r, 2, e11_randomize, e11_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}

/* ================================================================== directed test (RT_TEST_EN11)
   RT_TEST_EN11="<frame>:<profile>:<param, hex>:<dx>:<dy>[:<arc>][;...]" (inert without the variable):
   actors of this row created beside player 1 once the game has shown <frame> frames, from
   the Bill Blasters' execute (daEnKild_c: so in 3-2, RT_WARP=2,1,0,0, every frame from the
   start, once per blaster alive) - at
   player 1's position plus (dx, dy), layer 0, through dStageActor_c::create as a course's own
   actors are. <arc>: an Object archive the actor needs and the course does not load, queued first
   (dResMng_c's QueueArcLoad) and waited for. For the actors outside their own courses (and those of
   this row no stock input reaches). Its wrapper is daEnKild_c's execute: leave fn_3_ABC20 out
   of an `orig:` list. */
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
static void e11_spawn(GM_CTX) {
    static int n = -1;
    static ts_spawn_t t[TS_MAX];
    static uint32_t buf;
    if (n < 0) {
        n = 0;
        const char *e = getenv("RT_TEST_EN11");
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
            rt_log("test", "RT_TEST_EN11: the archive %s queued", s->arc);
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
        rt_log("test", "RT_TEST_EN11: profile %u (param %08X) created at %.1f, %.1f: %08X", s->prof, s->param,
               gm_f32(buf + TS_BUF_POS), gm_f32(buf + TS_BUF_POS + 4), a);
        s->state = TS_DONE;
    }
}
/* (daEnKild_c's execute runs them first: the self-test once, the spawns every frame; the
   registers are put back for the execute) */
static void en11_test_hook(GM_CTX) {
    const ppc_context keep = *ctx;
    e11_selftest(GM_PASS);
    e11_spawn(GM_PASS);
    *ctx = keep;
}
