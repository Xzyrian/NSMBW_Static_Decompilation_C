/* gm_en_12.c - d_enemiesNP's units linked 0x80A5B0A0-0x80A69C5F: the profiles built there -
 * daEnLiftBuranko_c (EN_LIFT_BURANKO: the swinging lift), daEnLiftHammerBros_c (EN_LIFT_HAMMERBROS:
 * the Hammer Bro on a lift), daEnLiftRemoconTrpln_c (EN_LIFT_REMOCON_TRPLN: the tilt-controlled
 * trampoline lift), daEnLiftRotHalf_c (EN_LIFT_ROTATION_HALF), daEnLiftZenToge_c (LIFT_ZEN_TOGE:
 * the all-spikes lift), daEnLineBirikyu_c (EN_LINE_BIRIKYU: the Amp on a line), daEnMadopu_c
 * (EN_MADOPU), daEnMameKuribo_c (EN_MAME_KURIBO: the mini Goomba), daEnManholeChoropu_c
 * (EN_MANHOLE_CHOROPU: the Monty Mole under a manhole), daEnMaruta_c (EN_MARUTA: the rolling log),
 * daEnMaxUe_c (EN_MAX_UE_LEFT / _RIGHT / EN_MAX_UE2_LEFT / _RIGHT: one class, four builds),
 * daEnMechaKoopa_c (EN_MECHA_KOOPA) and daEnMet_c (EN_MET: the Buzzy Beetle): the game's own code
 * (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6; HANDOFF_en-12.md). Functions that were in
 * gm_en_enemies.c (the module's transliteration) or recompiled only moved here.
 *
 * Names: the classes' from the StateID names their static inits register or made from their
 * profiles; the virtuals by their vtable slots (fBase_c .. dEn_c from NSMBW-Decomp's headers -
 * reference only; past those, vfXXX; further vtables in a unit, a helper class's, c<n>_vfXX); the
 * states from the sFStateID_c PTMFs; the superID getters of the virtual states
 * (sFStateVirtualID_c) by what they return; the helpers by gm_en_enemies.c's names where it had
 * them, else by address (<unit>_fXXXX) with their calls in the comment. Assigned by a script over
 * the module's data (HANDOFF_en-12.md); not here: the StateID template copies (gm_state_ids.c).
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

#define LBU_SIZE            1472        /* daEnLiftBuranko_c */
#define LHB_SIZE            2136        /* daEnLiftHammerBros_c */
#define LRT_SIZE            1352        /* daEnLiftRemoconTrpln_c */
#define LRH_SIZE            1672        /* daEnLiftRotHalf_c */
#define LZT_SIZE            1712        /* daEnLiftZenToge_c */
#define LBK_SIZE            2088        /* daEnLineBirikyu_c */
#define MDP_SIZE            1320        /* daEnMadopu_c */
#define MMK_SIZE            2144        /* daEnMameKuribo_c */
#define MHC_SIZE            1808        /* daEnManholeChoropu_c */
#define MRT_SIZE            1512        /* daEnMaruta_c */
#define MU_SIZE             1320        /* daEnMaxUe_c */
#define MCK_SIZE            1536        /* daEnMechaKoopa_c */
#define MET_SIZE            2176        /* daEnMet_c */
#define PL_RANGE            0x1500      /* (a player's bytes a callback may change, as a verify range) */
#define LHB_SID_BASE        0x80B18420u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define LHB_SID_LEN         0xD0        /* (their extent, from the addresses the body uses) */
#define LRH_SID_BASE        0x80B184E0u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define LRH_SID_LEN         0x90        /* (their extent, from the addresses the body uses) */
#define LZT_SID_BASE        0x80B18560u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define LZT_SID_LEN         0x90        /* (their extent, from the addresses the body uses) */
#define LBK_SID_BASE        0x80B185E0u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define LBK_SID_LEN         0x50        /* (their extent, from the addresses the body uses) */
#define MHC_SID_BASE        0x80B18620u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define MHC_SID_LEN         0x290       /* (their extent, from the addresses the body uses) */
#define MCK_SID_BASE        0x80B188D0u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define MCK_SID_LEN         0x220       /* (their extent, from the addresses the body uses) */
#define MET_SID_BASE        0x80B18B00u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define MET_SID_LEN         0x200       /* (their extent, from the addresses the body uses) */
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
#define D_80302414          0x80302414u /* (by use) */
#define D_80302738          0x80302738u /* (by use) */
#define D_80304938          0x80304938u /* (by use) */
#define D_80329518          0x80329518u /* __vt__Q23m3d8anmClr_c (by use) */
#define D_80329548          0x80329548u /* __vt__Q23m3d11anmTexPat_c (by use) */
#define D_803295D8          0x803295D8u /* __vt__Q23m3d6banm_c (by use) */
#define D_8032989C          0x8032989Cu /* __vt__Q23mEf16levelOneEffect_c (by use) */
#define D_80329958          0x80329958u /* __vt__Q23mEf13levelEffect_c (by use) */
#define D_80352BB4          0x80352BB4u /* (by use) */
#define D_80352DB4          0x80352DB4u /* (by use) */
#define D_803534EC          0x803534ECu /* (by use) */
#define D_8035352C          0x8035352Cu /* (by use) */
#define D_803539E4          0x803539E4u /* (by use) */
#define D_80353A64          0x80353A64u /* (by use) */
#define D_80353AA4          0x80353AA4u /* (by use) */
#define D_80353AE4          0x80353AE4u /* (by use) */
#define D_80353B24          0x80353B24u /* (by use) */
#define D_80357BB4          0x80357BB4u /* StateID_DieFumi__5dEn_c (by use) */
#define D_80357BF4          0x80357BF4u /* StateID_DieFall__5dEn_c (by use) */
#define D_80358004          0x80358004u /* (by use) */
#define D_80358084          0x80358084u /* (by use) */
#define D_80377A04          0x80377A04u /* mNoState__12dStateBase_c (by use) */
#define D_80377C48          0x80377C48u /* gameHeaps__5mHeap (by use) */
#define D_80429CA8          0x80429CA8u /* mActPlayerInfo__9daPyMng_c (by use) */
#define D_80429CFA          0x80429CFAu /* TimeStopFlag (by use) */
#define D_80429D14          0x80429D14u /* (by use) */
#define D_80429D28          0x80429D28u /* (by use) */
#define D_80429D5C          0x80429D5Cu /* g_pSndObjEmy__6dAudio (by use) */
#define D_80429D60          0x80429D60u /* g_pSndObjMap__6dAudio (by use) */
#define D_80429DD0          0x80429DD0u /* m_bg_p__5dBg_c (by use) */
#define D_80429E00          0x80429E00u /* ms_Instance_p__14dBgParameter_c (by use) */
#define D_80429E98          0x80429E98u /* m_instance__5dCd_c (by use) */
#define D_8042A038          0x8042A038u /* DVDClass (by use) */
#define D_8042A050          0x8042A050u /* m_instance__11dScoreMng_c (by use) */
#define D_8042A1C8          0x8042A1C8u /* m_instance__10dScStage_c (by use) */
#define D_8042A200          0x8042A200u /* m_exeFrame__10dScStage_c (by use) */
#define D_8042BB08          0x8042BB08u /* (by use) */
#define D_8042BB0C          0x8042BB0Cu /* (by use) */
#define D_8042BB18          0x8042BB18u /* (by use) */
#define D_8042BB20          0x8042BB20u /* (by use) */
#define D_8042C1A0          0x8042C1A0u /* (by use) */
#define D_8042C1A4          0x8042C1A4u /* (by use) */
#define D_8042C1A8          0x8042C1A8u /* (by use) */
#define D_8042C1B0          0x8042C1B0u /* (by use) */
#define D_8042C2D0          0x8042C2D0u /* (by use) */
#define D_8042C2D4          0x8042C2D4u /* (by use) */
#define D_8042C2D8          0x8042C2D8u /* (by use) */
#define D_8042CC88          0x8042CC88u /* smc_SCORE_X__11dScoreMng_c (by use) */
#define D_8042CC8C          0x8042CC8Cu /* smc_SCORE_Y__11dScoreMng_c (by use) */
#define D_809A2F20          0x809A2F20u /* (by use) */
#define D_809AE280          0x809AE280u /* __dt__8dIceInfoFv (by use) */
#define D_80A5C590          0x80A5C590u /* (by use) */
#define D_80A5E0B0          0x80A5E0B0u /* (by use) */
#define D_80A5E3D0          0x80A5E3D0u /* (by use) */
#define D_80A5E460          0x80A5E460u /* (by use) */
#define D_80A5EFF0          0x80A5EFF0u /* (by use) */
#define D_80A5F010          0x80A5F010u /* (by use) */
#define D_80A5F050          0x80A5F050u /* (by use) */
#define D_80A5FB60          0x80A5FB60u /* (by use) */
#define D_80A60A20          0x80A60A20u /* (by use) */
#define D_80A62F60          0x80A62F60u /* (by use) */
#define D_80A62FC0          0x80A62FC0u /* (by use) */
#define D_80A633E0          0x80A633E0u /* (by use) */
#define D_80A633F0          0x80A633F0u /* (by use) */
#define D_80A67090          0x80A67090u /* (by use) */
#define D_80A670B0          0x80A670B0u /* (by use) */
#define D_80A670F0          0x80A670F0u /* (by use) */
#define D_80A67150          0x80A67150u /* (by use) */
#define D_80A69880          0x80A69880u /* (by use) */
#define D_80A698E0          0x80A698E0u /* (by use) */
#define LBK_BSS_24B8        0x80B124B8u /* (bss, by use) */
#define LBK_BSS_85E8        0x80B185E8u /* (bss, by use) */
#define LBK_BSS_85F8        0x80B185F8u /* (bss, by use) */
#define LBK_BSS_8604        0x80B18604u /* (bss, by use) */
#define LBK_BSS_8608        0x80B18608u /* (bss, by use) */
#define LBK_BSS_860C        0x80B1860Cu /* (bss, by use) */
#define LBK_BSS_8610        0x80B18610u /* (bss, by use) */
#define LBK_BSS_8614        0x80B18614u /* (bss, by use) */
#define LBK_BSS_8618        0x80B18618u /* (bss, by use) */
#define LBK_BSS_861C        0x80B1861Cu /* (bss, by use) */
#define LBK_BSS_8620        0x80B18620u /* (bss, by use) */
#define LBK_BSS_8624        0x80B18624u /* (bss, by use) */
#define LBK_DATA_5DC0       0x80AD5DC0u /* (data, by use) */
#define LBK_DATA_A44C       0x80AFA44Cu /* "body_wait" (data, by use) */
#define LBK_DATA_A5F8       0x80ADA5F8u /* (data, by use) */
#define LBK_DATA_A740       0x80AFA740u /* (data, by use) */
#define LBK_PROFILE         0x80AFA440u /* the profile EN_LINE_BIRIKYU (id 142, its build first) and the unit's data after it */
#define LBK_PTMF            0x80AFA6F8u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define LBK_RO_2CF0         0x80AD2CF0u /* u32 0 (rodata, by use) */
#define LBK_RO_2CF4         0x80AD2CF4u /* (double) 2^52: the int-to-float constant (rodata, by use) */
#define LBK_RO_2CF8         0x80AD2CF8u /* 48f (rodata, by use) */
#define LBK_RO_2CFC         0x80AD2CFCu /* 0.25f (rodata, by use) */
#define LBK_RO_2D00         0x80AD2D00u /* 1f (rodata, by use) */
#define LBK_RO_2D40         0x80AD2D40u /* 1f (rodata, by use) */
#define LBK_RO_2D44         0x80AD2D44u /* 1.25f (rodata, by use) */
#define LBK_RO_2D48         0x80AD2D48u /* 0.125f (rodata, by use) */
#define LBK_RO_2D4C         0x80AD2D4Cu /* 0.0625f (rodata, by use) */
#define LBK_RO_E1A4         0x80ACE1A4u /* u32 0 (rodata, by use) */
#define LBK_STR_APPEAR      0x80AFA71Cu /* "daEnLineBirikyu_c::StateID_Appear" */
#define LBK_VTABLE          0x80AFA458u /* daEnLineBirikyu_c's vtable */
#define LBU_DATA_8E8C       0x80AF8E8Cu /* "g3d/lift_buranko.brres" (data, by use) */
#define LBU_DATA_8EA4       0x80AF8EA4u /* "lift_buranko" (data, by use) */
#define LBU_RO_2B68         0x80AD2B68u /* 112f (rodata, by use) */
#define LBU_RO_2B70         0x80AD2B70u /* 1f (rodata, by use) */
#define LBU_RO_2B74         0x80AD2B74u /* 0.5f (rodata, by use) */
#define LBU_RO_2B78         0x80AD2B78u /* 128f (rodata, by use) */
#define LBU_RO_2B7C         0x80AD2B7Cu /* 304f (rodata, by use) */
#define LBU_RO_2B80         0x80AD2B80u /* 0.00390625f (rodata, by use) */
#define LBU_RO_2B84         0x80AD2B84u /* u32 0 (rodata, by use) */
#define LBU_RO_2B88         0x80AD2B88u /* -112f (rodata, by use) */
#define LBU_RO_2B8C         0x80AD2B8Cu /* 64f (rodata, by use) */
#define LBU_RO_2B90         0x80AD2B90u /* -64f (rodata, by use) */
#define LBU_RO_2B98         0x80AD2B98u /* (double) 2^52: the int-to-float constant (rodata, by use) */
#define LBU_RO_2BA0         0x80AD2BA0u /* (double) 2^52 + 2^31: the int-to-float constant (rodata, by use) */
#define LBU_VTABLE          0x80AF8EB8u /* daEnLiftBuranko_c's vtable */
#define LHB_BSS_8420        0x80B18420u /* (bss, by use) */
#define LHB_BSS_8430        0x80B18430u /* (bss, by use) */
#define LHB_BSS_843C        0x80B1843Cu /* (bss, by use) */
#define LHB_BSS_8440        0x80B18440u /* (bss, by use) */
#define LHB_BSS_8444        0x80B18444u /* (bss, by use) */
#define LHB_BSS_8448        0x80B18448u /* (bss, by use) */
#define LHB_BSS_844C        0x80B1844Cu /* (bss, by use) */
#define LHB_BSS_8450        0x80B18450u /* (bss, by use) */
#define LHB_BSS_8454        0x80B18454u /* (bss, by use) */
#define LHB_BSS_8458        0x80B18458u /* (bss, by use) */
#define LHB_BSS_845C        0x80B1845Cu /* (bss, by use) */
#define LHB_BSS_8460        0x80B18460u /* (bss, by use) */
#define LHB_BSS_8470        0x80B18470u /* (bss, by use) */
#define LHB_BSS_847C        0x80B1847Cu /* (bss, by use) */
#define LHB_BSS_8480        0x80B18480u /* (bss, by use) */
#define LHB_BSS_8484        0x80B18484u /* (bss, by use) */
#define LHB_BSS_8488        0x80B18488u /* (bss, by use) */
#define LHB_BSS_848C        0x80B1848Cu /* (bss, by use) */
#define LHB_BSS_8490        0x80B18490u /* (bss, by use) */
#define LHB_BSS_8494        0x80B18494u /* (bss, by use) */
#define LHB_BSS_8498        0x80B18498u /* (bss, by use) */
#define LHB_BSS_849C        0x80B1849Cu /* (bss, by use) */
#define LHB_BSS_84A0        0x80B184A0u /* (bss, by use) */
#define LHB_BSS_84B0        0x80B184B0u /* (bss, by use) */
#define LHB_BSS_84BC        0x80B184BCu /* (bss, by use) */
#define LHB_BSS_84C0        0x80B184C0u /* (bss, by use) */
#define LHB_BSS_84C4        0x80B184C4u /* (bss, by use) */
#define LHB_BSS_84C8        0x80B184C8u /* (bss, by use) */
#define LHB_BSS_84CC        0x80B184CCu /* (bss, by use) */
#define LHB_BSS_84D0        0x80B184D0u /* (bss, by use) */
#define LHB_BSS_84D4        0x80B184D4u /* (bss, by use) */
#define LHB_BSS_84D8        0x80B184D8u /* (bss, by use) */
#define LHB_BSS_84DC        0x80B184DCu /* (bss, by use) */
#define LHB_DATA_5DC0       0x80AD5DC0u /* (data, by use) */
#define LHB_DATA_9148       0x80AF9148u /* "jump_st" (data, by use) */
#define LHB_DATA_9150       0x80AF9150u /* "jump_md" (data, by use) */
#define LHB_DATA_9158       0x80AF9158u /* "Wm_en_landsmoke_s" (data, by use) */
#define LHB_DATA_9170       0x80AF9170u /* "jump_ed" (data, by use) */
#define LHB_DATA_9538       0x80AF9538u /* (data, by use) */
#define LHB_DATA_95B0       0x80AF95B0u /* (data, by use) */
#define LHB_PROFILE         0x80AF9138u /* the profile EN_LIFT_HAMMERBROS (id 114, its build first) and the unit's data after it */
#define LHB_PTMF            0x80AF94CCu /* the states' functions as PTMFs (virtual: {0, vtable slot, 0x60}; finalize, execute, initialize per state, 12 bytes each) */
#define LHB_RO_2BA8         0x80AD2BA8u /* 0.1875f (rodata, by use) */
#define LHB_RO_2BAC         0x80AD2BACu /* 2f (rodata, by use) */
#define LHB_RO_2BB0         0x80AD2BB0u /* 16f (rodata, by use) */
#define LHB_RO_2BB4         0x80AD2BB4u /* 32f (rodata, by use) */
#define LHB_RO_2BB8         0x80AD2BB8u /* 0.1875f (rodata, by use) */
#define LHB_RO_2BC0         0x80AD2BC0u /* u32 0 (rodata, by use) */
#define LHB_RO_2BC8         0x80AD2BC8u /* u32 70 (rodata, by use) */
#define LHB_RO_2BD8         0x80AD2BD8u /* 3f (rodata, by use) */
#define LHB_RO_2BE0         0x80AD2BE0u /* u32 40 (rodata, by use) */
#define LHB_RO_2BE8         0x80AD2BE8u /* 1f (rodata, by use) */
#define LHB_RO_2BEC         0x80AD2BECu /* 7f (rodata, by use) */
#define LHB_RO_2BF0         0x80AD2BF0u /* 5500f (rodata, by use) */
#define LHB_RO_2BF4         0x80AD2BF4u /* 1.3f (rodata, by use) */
#define LHB_RO_2BF8         0x80AD2BF8u /* 1.5f (rodata, by use) */
#define LHB_RO_2BFC         0x80AD2BFCu /* 25f (rodata, by use) */
#define LHB_STR_JUMP        0x80AF9564u /* "daEnLiftHammerBros_c::StateID_Jump" */
#define LHB_STR_JUMPED      0x80AF9588u /* "daEnLiftHammerBros_c::StateID_JumpEd" */
#define LHB_STR_JUMPST      0x80AF953Cu /* "daEnLiftHammerBros_c::StateID_JumpSt" */
#define LHB_VTABLE          0x80AF9178u /* daEnLiftHammerBros_c's vtable */
#define LRH_BSS_84E0        0x80B184E0u /* (bss, by use) */
#define LRH_BSS_84F0        0x80B184F0u /* (bss, by use) */
#define LRH_BSS_84FC        0x80B184FCu /* (bss, by use) */
#define LRH_BSS_8500        0x80B18500u /* (bss, by use) */
#define LRH_BSS_8504        0x80B18504u /* (bss, by use) */
#define LRH_BSS_8508        0x80B18508u /* (bss, by use) */
#define LRH_BSS_850C        0x80B1850Cu /* (bss, by use) */
#define LRH_BSS_8510        0x80B18510u /* (bss, by use) */
#define LRH_BSS_8514        0x80B18514u /* (bss, by use) */
#define LRH_BSS_8518        0x80B18518u /* (bss, by use) */
#define LRH_BSS_851C        0x80B1851Cu /* (bss, by use) */
#define LRH_BSS_8520        0x80B18520u /* (bss, by use) */
#define LRH_BSS_8530        0x80B18530u /* (bss, by use) */
#define LRH_BSS_853C        0x80B1853Cu /* (bss, by use) */
#define LRH_BSS_8540        0x80B18540u /* (bss, by use) */
#define LRH_BSS_8544        0x80B18544u /* (bss, by use) */
#define LRH_BSS_8548        0x80B18548u /* (bss, by use) */
#define LRH_BSS_854C        0x80B1854Cu /* (bss, by use) */
#define LRH_BSS_8550        0x80B18550u /* (bss, by use) */
#define LRH_BSS_8554        0x80B18554u /* (bss, by use) */
#define LRH_BSS_8558        0x80B18558u /* (bss, by use) */
#define LRH_BSS_855C        0x80B1855Cu /* (bss, by use) */
#define LRH_DATA_9744       0x80AF9744u /* "g3d/test_lift.brres" (data, by use) */
#define LRH_DATA_9758       0x80AF9758u /* "test_lift" (data, by use) */
#define LRH_DATA_9A98       0x80AF9A98u /* (data, by use) */
#define LRH_DATA_9AC8       0x80AF9AC8u /* (data, by use) */
#define LRH_DATA_9AE0       0x80AF9AE0u /* (data, by use) */
#define LRH_DATA_9B28       0x80AF9B28u /* (data, by use) */
#define LRH_DATA_9C08       0x80AF9C08u /* (data, by use) */
#define LRH_PROFILE         0x80AF9738u /* the profile EN_LIFT_ROTATION_HALF (id 481, its build first) and the unit's data after it */
#define LRH_PTMF            0x80AF9B78u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define LRH_RO_2C68         0x80AD2C68u /* 16f (rodata, by use) */
#define LRH_RO_2C6C         0x80AD2C6Cu /* 20f (rodata, by use) */
#define LRH_RO_2C70         0x80AD2C70u /* 0.5f (rodata, by use) */
#define LRH_RO_2C78         0x80AD2C78u /* (double) 2^52: the int-to-float constant (rodata, by use) */
#define LRH_RO_2C80         0x80AD2C80u /* 0.00390625f (rodata, by use) */
#define LRH_RO_2C84         0x80AD2C84u /* u32 0 (rodata, by use) */
#define LRH_RO_2C88         0x80AD2C88u /* 8f (rodata, by use) */
#define LRH_RO_2C8C         0x80AD2C8Cu /* -1f (rodata, by use) */
#define LRH_STR_CREATEWAIT  0x80AF9BC0u /* "daEnLiftRotHalf_c::StateID_CreateWait" */
#define LRH_STR_MOVE        0x80AF9BE8u /* "daEnLiftRotHalf_c::StateID_Move" */
#define LRH_VTABLE          0x80AF9768u /* daEnLiftRotHalf_c's vtable */
#define LRH_VTABLE1         0x80AF99E8u /* (a class of the unit's, by its vtable: not an fBase_c's - its slots by number) */
#define LRH_VTABLE2         0x80AF9A28u /* (a class of the unit's, by its vtable: not an fBase_c's - its slots by number) */
#define LRH_VTABLE3         0x80AF9A68u /* (a class of the unit's, by its vtable: not an fBase_c's - its slots by number) */
#define LRT_DATA_5DC0       0x80AD5DC0u /* (data, by use) */
#define LRT_DATA_9634       0x80AF9634u /* "g3d/lift_trampoline.brres" (data, by use) */
#define LRT_DATA_9650       0x80AF9650u /* "lift_trampoline" (data, by use) */
#define LRT_RO_2C00         0x80AD2C00u /* 0x80AF95F8 (rodata, by use) */
#define LRT_RO_2C18         0x80AD2C18u /* 0x10000000 (rodata, by use) */
#define LRT_RO_2C28         0x80AD2C28u /* 5.2f (rodata, by use) */
#define LRT_RO_2C30         0x80AD2C30u /* u32 0 (rodata, by use) */
#define LRT_RO_2C34         0x80AD2C34u /* 0.5f (rodata, by use) */
#define LRT_RO_2C38         0x80AD2C38u /* 64f (rodata, by use) */
#define LRT_RO_2C3C         0x80AD2C3Cu /* 128f (rodata, by use) */
#define LRT_RO_2C40         0x80AD2C40u /* 16f (rodata, by use) */
#define LRT_RO_2C44         0x80AD2C44u /* 1f (rodata, by use) */
#define LRT_RO_2C48         0x80AD2C48u /* 8f (rodata, by use) */
#define LRT_RO_2C4C         0x80AD2C4Cu /* -8f (rodata, by use) */
#define LRT_RO_2C50         0x80AD2C50u /* (double) 2^52: the int-to-float constant (rodata, by use) */
#define LRT_RO_2C58         0x80AD2C58u /* 0.00390625f (rodata, by use) */
#define LRT_VTABLE          0x80AF9660u /* daEnLiftRemoconTrpln_c's vtable */
#define LZT_BSS_8560        0x80B18560u /* (bss, by use) */
#define LZT_BSS_856C        0x80B1856Cu /* (bss, by use) */
#define LZT_BSS_8578        0x80B18578u /* (bss, by use) */
#define LZT_BSS_8584        0x80B18584u /* (bss, by use) */
#define LZT_BSS_8588        0x80B18588u /* (bss, by use) */
#define LZT_BSS_858C        0x80B1858Cu /* (bss, by use) */
#define LZT_BSS_8590        0x80B18590u /* (bss, by use) */
#define LZT_BSS_8594        0x80B18594u /* (bss, by use) */
#define LZT_BSS_8598        0x80B18598u /* (bss, by use) */
#define LZT_BSS_859C        0x80B1859Cu /* (bss, by use) */
#define LZT_BSS_85A0        0x80B185A0u /* (bss, by use) */
#define LZT_BSS_85A4        0x80B185A4u /* (bss, by use) */
#define LZT_BSS_85A8        0x80B185A8u /* (bss, by use) */
#define LZT_BSS_85B8        0x80B185B8u /* (bss, by use) */
#define LZT_BSS_85C4        0x80B185C4u /* (bss, by use) */
#define LZT_BSS_85C8        0x80B185C8u /* (bss, by use) */
#define LZT_BSS_85CC        0x80B185CCu /* (bss, by use) */
#define LZT_BSS_85D0        0x80B185D0u /* (bss, by use) */
#define LZT_BSS_85D4        0x80B185D4u /* (bss, by use) */
#define LZT_BSS_85D8        0x80B185D8u /* (bss, by use) */
#define LZT_BSS_85DC        0x80B185DCu /* (bss, by use) */
#define LZT_BSS_85E0        0x80B185E0u /* (bss, by use) */
#define LZT_BSS_85E4        0x80B185E4u /* (bss, by use) */
#define LZT_DATA_9B28       0x80AF9B28u /* (data, by use) */
#define LZT_DATA_9D40       0x80AF9D40u /* (data, by use) */
#define LZT_DATA_9D64       0x80AF9D64u /* (data, by use) */
#define LZT_DATA_9D68       0x80AF9D68u /* (data, by use) */
#define LZT_DATA_9D6C       0x80AF9D6Cu /* (data, by use) */
#define LZT_DATA_9D70       0x80AF9D70u /* (data, by use) */
#define LZT_DATA_9D74       0x80AF9D74u /* (data, by use) */
#define LZT_DATA_9D78       0x80AF9D78u /* (data, by use) */
#define LZT_DATA_9DA4       0x80AF9DA4u /* (data, by use) */
#define LZT_DATA_9DA8       0x80AF9DA8u /* (data, by use) */
#define LZT_DATA_9DAC       0x80AF9DACu /* (data, by use) */
#define LZT_DATA_9DB0       0x80AF9DB0u /* (data, by use) */
#define LZT_DATA_9DB4       0x80AF9DB4u /* (data, by use) */
#define LZT_DATA_9DB8       0x80AF9DB8u /* (data, by use) */
#define LZT_DATA_9DE4       0x80AF9DE4u /* (data, by use) */
#define LZT_DATA_9DE8       0x80AF9DE8u /* (data, by use) */
#define LZT_DATA_9DEC       0x80AF9DECu /* (data, by use) */
#define LZT_DATA_9DF0       0x80AF9DF0u /* (data, by use) */
#define LZT_DATA_9DF4       0x80AF9DF4u /* (data, by use) */
#define LZT_DATA_9DF8       0x80AF9DF8u /* (data, by use) */
#define LZT_DATA_9E24       0x80AF9E24u /* (data, by use) */
#define LZT_DATA_9E28       0x80AF9E28u /* (data, by use) */
#define LZT_DATA_9E2C       0x80AF9E2Cu /* (data, by use) */
#define LZT_DATA_9E30       0x80AF9E30u /* (data, by use) */
#define LZT_DATA_9E34       0x80AF9E34u /* (data, by use) */
#define LZT_DATA_9E38       0x80AF9E38u /* (data, by use) */
#define LZT_DATA_9E64       0x80AF9E64u /* (data, by use) */
#define LZT_DATA_9E68       0x80AF9E68u /* (data, by use) */
#define LZT_DATA_9E6C       0x80AF9E6Cu /* (data, by use) */
#define LZT_DATA_9E70       0x80AF9E70u /* (data, by use) */
#define LZT_DATA_9E74       0x80AF9E74u /* (data, by use) */
#define LZT_DATA_9E78       0x80AF9E78u /* (data, by use) */
#define LZT_DATA_9EA4       0x80AF9EA4u /* (data, by use) */
#define LZT_DATA_9EA8       0x80AF9EA8u /* (data, by use) */
#define LZT_DATA_9EAC       0x80AF9EACu /* (data, by use) */
#define LZT_DATA_9EB0       0x80AF9EB0u /* (data, by use) */
#define LZT_DATA_9EB4       0x80AF9EB4u /* (data, by use) */
#define LZT_DATA_9EB8       0x80AF9EB8u /* (data, by use) */
#define LZT_DATA_9EE4       0x80AF9EE4u /* (data, by use) */
#define LZT_DATA_9EE8       0x80AF9EE8u /* (data, by use) */
#define LZT_DATA_9EEC       0x80AF9EECu /* (data, by use) */
#define LZT_DATA_9EF0       0x80AF9EF0u /* (data, by use) */
#define LZT_DATA_9EF4       0x80AF9EF4u /* (data, by use) */
#define LZT_DATA_9EF8       0x80AF9EF8u /* (data, by use) */
#define LZT_DATA_9F24       0x80AF9F24u /* (data, by use) */
#define LZT_DATA_9F28       0x80AF9F28u /* (data, by use) */
#define LZT_DATA_9F2C       0x80AF9F2Cu /* (data, by use) */
#define LZT_DATA_9F30       0x80AF9F30u /* (data, by use) */
#define LZT_DATA_9F34       0x80AF9F34u /* (data, by use) */
#define LZT_DATA_9F38       0x80AF9F38u /* (data, by use) */
#define LZT_DATA_9F64       0x80AF9F64u /* (data, by use) */
#define LZT_DATA_9F68       0x80AF9F68u /* (data, by use) */
#define LZT_DATA_9F6C       0x80AF9F6Cu /* (data, by use) */
#define LZT_DATA_9F70       0x80AF9F70u /* (data, by use) */
#define LZT_DATA_9F74       0x80AF9F74u /* (data, by use) */
#define LZT_DATA_9F78       0x80AF9F78u /* (data, by use) */
#define LZT_DATA_9FA4       0x80AF9FA4u /* (data, by use) */
#define LZT_DATA_9FA8       0x80AF9FA8u /* (data, by use) */
#define LZT_DATA_9FAC       0x80AF9FACu /* (data, by use) */
#define LZT_DATA_9FB0       0x80AF9FB0u /* (data, by use) */
#define LZT_DATA_9FB8       0x80AF9FB8u /* (data, by use) */
#define LZT_DATA_9FC0       0x80AF9FC0u /* "g3d/lift_zen_toge.brres" (data, by use) */
#define LZT_DATA_9FD8       0x80AF9FD8u /* "lift_zen_toge" (data, by use) */
#define LZT_DATA_A298       0x80AFA298u /* (data, by use) */
#define LZT_DATA_A2C8       0x80AFA2C8u /* (data, by use) */
#define LZT_DATA_A2E0       0x80AFA2E0u /* (data, by use) */
#define LZT_DATA_A40C       0x80AFA40Cu /* (data, by use) */
#define LZT_PROFILE         0x80AF9C40u /* the profile LIFT_ZEN_TOGE (id 444, its build first) and the unit's data after it */
#define LZT_PTMF            0x80AFA378u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define LZT_RO_2C90         0x80AD2C90u /* u32 0 (rodata, by use) */
#define LZT_RO_2C94         0x80AD2C94u /* 192f (rodata, by use) */
#define LZT_RO_2C98         0x80AD2C98u /* 8f (rodata, by use) */
#define LZT_RO_2C9C         0x80AD2C9Cu /* -376f (rodata, by use) */
#define LZT_RO_2CA0         0x80AD2CA0u /* 896f (rodata, by use) */
#define LZT_RO_2CA4         0x80AD2CA4u /* 16f (rodata, by use) */
#define LZT_RO_2CA8         0x80AD2CA8u /* 752f (rodata, by use) */
#define LZT_RO_2CB0         0x80AD2CB0u /* (double) 2^52: the int-to-float constant (rodata, by use) */
#define LZT_RO_2CB8         0x80AD2CB8u /* 272f (rodata, by use) */
#define LZT_RO_2CBC         0x80AD2CBCu /* -448f (rodata, by use) */
#define LZT_RO_2CC0         0x80AD2CC0u /* 144f (rodata, by use) */
#define LZT_RO_2CC4         0x80AD2CC4u /* -224f (rodata, by use) */
#define LZT_RO_2CC8         0x80AD2CC8u /* 288f (rodata, by use) */
#define LZT_RO_2CCC         0x80AD2CCCu /* -256f (rodata, by use) */
#define LZT_RO_2CD0         0x80AD2CD0u /* -128f (rodata, by use) */
#define LZT_RO_2CD4         0x80AD2CD4u /* -656f (rodata, by use) */
#define LZT_RO_2CD8         0x80AD2CD8u /* -328f (rodata, by use) */
#define LZT_RO_2CDC         0x80AD2CDCu /* -752f (rodata, by use) */
#define LZT_RO_2CE0         0x80AD2CE0u /* -368f (rodata, by use) */
#define LZT_RO_2CE4         0x80AD2CE4u /* 368f (rodata, by use) */
#define LZT_RO_2CE8         0x80AD2CE8u /* -496f (rodata, by use) */
#define LZT_RO_2CEC         0x80AD2CECu /* 384f (rodata, by use) */
#define LZT_STR_MOVENORMAL  0x80AFA3E4u /* "daEnLiftZenToge_c::StateID_MoveNormal" */
#define LZT_STR_STILL       0x80AFA3C0u /* "daEnLiftZenToge_c::StateID_Still" */
#define LZT_VTABLE          0x80AF9FE8u /* daEnLiftZenToge_c's vtable */
#define LZT_VTABLE0         0x80AF9FB4u /* (a class of the unit's, by its vtable: not an fBase_c's - its slots by number) */
#define LZT_VTABLE2         0x80AFA268u /* (a class of the unit's, by its vtable: not an fBase_c's - its slots by number) */
#define MCK_BSS_88D8        0x80B188D8u /* (bss, by use) */
#define MCK_BSS_88DC        0x80B188DCu /* (bss, by use) */
#define MCK_BSS_88E0        0x80B188E0u /* (bss, by use) */
#define MCK_BSS_88E4        0x80B188E4u /* (bss, by use) */
#define MCK_BSS_88F0        0x80B188F0u /* (bss, by use) */
#define MCK_BSS_8900        0x80B18900u /* (bss, by use) */
#define MCK_BSS_890C        0x80B1890Cu /* (bss, by use) */
#define MCK_BSS_8910        0x80B18910u /* (bss, by use) */
#define MCK_BSS_8914        0x80B18914u /* (bss, by use) */
#define MCK_BSS_8918        0x80B18918u /* (bss, by use) */
#define MCK_BSS_891C        0x80B1891Cu /* (bss, by use) */
#define MCK_BSS_8920        0x80B18920u /* (bss, by use) */
#define MCK_BSS_8924        0x80B18924u /* (bss, by use) */
#define MCK_BSS_8928        0x80B18928u /* (bss, by use) */
#define MCK_BSS_892C        0x80B1892Cu /* (bss, by use) */
#define MCK_BSS_8930        0x80B18930u /* (bss, by use) */
#define MCK_BSS_8940        0x80B18940u /* (bss, by use) */
#define MCK_BSS_894C        0x80B1894Cu /* (bss, by use) */
#define MCK_BSS_8950        0x80B18950u /* (bss, by use) */
#define MCK_BSS_8954        0x80B18954u /* (bss, by use) */
#define MCK_BSS_8958        0x80B18958u /* (bss, by use) */
#define MCK_BSS_895C        0x80B1895Cu /* (bss, by use) */
#define MCK_BSS_8960        0x80B18960u /* (bss, by use) */
#define MCK_BSS_8964        0x80B18964u /* (bss, by use) */
#define MCK_BSS_8968        0x80B18968u /* (bss, by use) */
#define MCK_BSS_896C        0x80B1896Cu /* (bss, by use) */
#define MCK_BSS_8970        0x80B18970u /* (bss, by use) */
#define MCK_BSS_8980        0x80B18980u /* (bss, by use) */
#define MCK_BSS_898C        0x80B1898Cu /* (bss, by use) */
#define MCK_BSS_8990        0x80B18990u /* (bss, by use) */
#define MCK_BSS_8994        0x80B18994u /* (bss, by use) */
#define MCK_BSS_8998        0x80B18998u /* (bss, by use) */
#define MCK_BSS_899C        0x80B1899Cu /* (bss, by use) */
#define MCK_BSS_89A0        0x80B189A0u /* (bss, by use) */
#define MCK_BSS_89A4        0x80B189A4u /* (bss, by use) */
#define MCK_BSS_89A8        0x80B189A8u /* (bss, by use) */
#define MCK_BSS_89AC        0x80B189ACu /* (bss, by use) */
#define MCK_BSS_89B0        0x80B189B0u /* (bss, by use) */
#define MCK_BSS_89BC        0x80B189BCu /* (bss, by use) */
#define MCK_BSS_89C8        0x80B189C8u /* (bss, by use) */
#define MCK_BSS_89CC        0x80B189CCu /* (bss, by use) */
#define MCK_BSS_89D0        0x80B189D0u /* (bss, by use) */
#define MCK_BSS_89D4        0x80B189D4u /* (bss, by use) */
#define MCK_BSS_89D8        0x80B189D8u /* (bss, by use) */
#define MCK_BSS_89DC        0x80B189DCu /* (bss, by use) */
#define MCK_BSS_89E0        0x80B189E0u /* (bss, by use) */
#define MCK_BSS_89E4        0x80B189E4u /* (bss, by use) */
#define MCK_BSS_89E8        0x80B189E8u /* (bss, by use) */
#define MCK_BSS_89EC        0x80B189ECu /* (bss, by use) */
#define MCK_BSS_89F0        0x80B189F0u /* (bss, by use) */
#define MCK_BSS_8A00        0x80B18A00u /* (bss, by use) */
#define MCK_BSS_8A0C        0x80B18A0Cu /* (bss, by use) */
#define MCK_BSS_8A10        0x80B18A10u /* (bss, by use) */
#define MCK_BSS_8A14        0x80B18A14u /* (bss, by use) */
#define MCK_BSS_8A18        0x80B18A18u /* (bss, by use) */
#define MCK_BSS_8A1C        0x80B18A1Cu /* (bss, by use) */
#define MCK_BSS_8A20        0x80B18A20u /* (bss, by use) */
#define MCK_BSS_8A24        0x80B18A24u /* (bss, by use) */
#define MCK_BSS_8A28        0x80B18A28u /* (bss, by use) */
#define MCK_BSS_8A2C        0x80B18A2Cu /* (bss, by use) */
#define MCK_BSS_8A30        0x80B18A30u /* (bss, by use) */
#define MCK_BSS_8A40        0x80B18A40u /* (bss, by use) */
#define MCK_BSS_8A4C        0x80B18A4Cu /* (bss, by use) */
#define MCK_BSS_8A50        0x80B18A50u /* (bss, by use) */
#define MCK_BSS_8A54        0x80B18A54u /* (bss, by use) */
#define MCK_BSS_8A58        0x80B18A58u /* (bss, by use) */
#define MCK_BSS_8A5C        0x80B18A5Cu /* (bss, by use) */
#define MCK_BSS_8A60        0x80B18A60u /* (bss, by use) */
#define MCK_BSS_8A64        0x80B18A64u /* (bss, by use) */
#define MCK_BSS_8A68        0x80B18A68u /* (bss, by use) */
#define MCK_BSS_8A6C        0x80B18A6Cu /* (bss, by use) */
#define MCK_BSS_8A70        0x80B18A70u /* (bss, by use) */
#define MCK_BSS_8A80        0x80B18A80u /* (bss, by use) */
#define MCK_BSS_8A8C        0x80B18A8Cu /* (bss, by use) */
#define MCK_BSS_8A90        0x80B18A90u /* (bss, by use) */
#define MCK_BSS_8A94        0x80B18A94u /* (bss, by use) */
#define MCK_BSS_8A98        0x80B18A98u /* (bss, by use) */
#define MCK_BSS_8A9C        0x80B18A9Cu /* (bss, by use) */
#define MCK_BSS_8AA0        0x80B18AA0u /* (bss, by use) */
#define MCK_BSS_8AA4        0x80B18AA4u /* (bss, by use) */
#define MCK_BSS_8AA8        0x80B18AA8u /* (bss, by use) */
#define MCK_BSS_8AAC        0x80B18AACu /* (bss, by use) */
#define MCK_BSS_8AB0        0x80B18AB0u /* (bss, by use) */
#define MCK_BSS_8ABC        0x80B18ABCu /* (bss, by use) */
#define MCK_BSS_8AC8        0x80B18AC8u /* (bss, by use) */
#define MCK_BSS_8ACC        0x80B18ACCu /* (bss, by use) */
#define MCK_BSS_8AD0        0x80B18AD0u /* (bss, by use) */
#define MCK_BSS_8AD4        0x80B18AD4u /* (bss, by use) */
#define MCK_BSS_8AD8        0x80B18AD8u /* (bss, by use) */
#define MCK_BSS_8ADC        0x80B18ADCu /* (bss, by use) */
#define MCK_BSS_8AE0        0x80B18AE0u /* (bss, by use) */
#define MCK_BSS_8AE4        0x80B18AE4u /* (bss, by use) */
#define MCK_BSS_8AE8        0x80B18AE8u /* (bss, by use) */
#define MCK_BSS_8AEC        0x80B18AECu /* (bss, by use) */
#define MCK_BSS_8AF0        0x80B18AF0u /* (bss, by use) */
#define MCK_BSS_8AF4        0x80B18AF4u /* (bss, by use) */
#define MCK_BSS_8AF8        0x80B18AF8u /* (bss, by use) */
#define MCK_BSS_8AFC        0x80B18AFCu /* (bss, by use) */
#define MCK_DATA_5DC0       0x80AD5DC0u /* (data, by use) */
#define MCK_DATA_B940       0x80AFB940u /* (data, by use) */
#define MCK_DATA_B944       0x80AFB944u /* (data, by use) */
#define MCK_DATA_B948       0x80AFB948u /* (data, by use) */
#define MCK_DATA_B958       0x80AFB958u /* (data, by use) */
#define MCK_DATA_B95C       0x80AFB95Cu /* (data, by use) */
#define MCK_DATA_B960       0x80AFB960u /* (data, by use) */
#define MCK_DATA_B970       0x80AFB970u /* (data, by use) */
#define MCK_DATA_B974       0x80AFB974u /* (data, by use) */
#define MCK_DATA_B978       0x80AFB978u /* (data, by use) */
#define MCK_DATA_B988       0x80AFB988u /* (data, by use) */
#define MCK_DATA_B98C       0x80AFB98Cu /* (data, by use) */
#define MCK_DATA_B990       0x80AFB990u /* (data, by use) */
#define MCK_DATA_B9C0       0x80AFB9C0u /* "g3d/mecha_koopa.brres" (data, by use) */
#define MCK_DATA_B9D8       0x80AFB9D8u /* "mecha_koopa" (data, by use) */
#define MCK_DATA_B9E8       0x80AFB9E8u /* "Wm_en_comattack" (data, by use) */
#define MCK_DATA_B9F8       0x80AFB9F8u /* "Wm_mr_hardhit" (data, by use) */
#define MCK_DATA_BD88       0x80AFBD88u /* (data, by use) */
#define MCK_DATA_BD8C       0x80AFBD8Cu /* (data, by use) */
#define MCK_DATA_BD90       0x80AFBD90u /* (data, by use) */
#define MCK_DATA_BD94       0x80AFBD94u /* (data, by use) */
#define MCK_DATA_BD98       0x80AFBD98u /* (data, by use) */
#define MCK_DATA_BD9C       0x80AFBD9Cu /* (data, by use) */
#define MCK_DATA_BDA0       0x80AFBDA0u /* (data, by use) */
#define MCK_DATA_BDA4       0x80AFBDA4u /* (data, by use) */
#define MCK_DATA_BDA8       0x80AFBDA8u /* (data, by use) */
#define MCK_DATA_BDAC       0x80AFBDACu /* (data, by use) */
#define MCK_DATA_BDB0       0x80AFBDB0u /* (data, by use) */
#define MCK_DATA_BDB4       0x80AFBDB4u /* (data, by use) */
#define MCK_DATA_BDB8       0x80AFBDB8u /* (data, by use) */
#define MCK_DATA_BDBC       0x80AFBDBCu /* (data, by use) */
#define MCK_DATA_BDC0       0x80AFBDC0u /* (data, by use) */
#define MCK_DATA_BDC4       0x80AFBDC4u /* (data, by use) */
#define MCK_DATA_BDC8       0x80AFBDC8u /* (data, by use) */
#define MCK_DATA_BDCC       0x80AFBDCCu /* (data, by use) */
#define MCK_DATA_BED8       0x80AFBED8u /* (data, by use) */
#define MCK_DATA_BF0C       0x80AFBF0Cu /* (data, by use) */
#define MCK_PROFILE         0x80AFB930u /* the profile EN_MECHA_KOOPA (id 135, its build first) and the unit's data after it */
#define MCK_PTMF            0x80AFBCB0u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define MCK_RO_2EE0         0x80AD2EE0u /* 0.5f (rodata, by use) */
#define MCK_RO_2EF0         0x80AD2EF0u /* 0x80AFB9A0 (rodata, by use) */
#define MCK_RO_2F04         0x80AD2F04u /* 1f (rodata, by use) */
#define MCK_RO_2F08         0x80AD2F08u /* 2f (rodata, by use) */
#define MCK_RO_2F0C         0x80AD2F0Cu /* 0x2C00D400 (rodata, by use) */
#define MCK_RO_2F10         0x80AD2F10u /* u32 0 (rodata, by use) */
#define MCK_RO_2F1C         0x80AD2F1Cu /* u32 0 (rodata, by use) */
#define MCK_RO_2F28         0x80AD2F28u /* u32 0 (rodata, by use) */
#define MCK_RO_2F34         0x80AD2F34u /* u32 0 (rodata, by use) */
#define MCK_RO_2F5C         0x80AD2F5Cu /* u32 0 (rodata, by use) */
#define MCK_RO_2F60         0x80AD2F60u /* 1f (rodata, by use) */
#define MCK_RO_2F68         0x80AD2F68u /* 1.3f (rodata, by use) */
#define MCK_RO_2F70         0x80AD2F70u /* u32 0 (rodata, by use) */
#define MCK_RO_2F74         0x80AD2F74u /* 3f (rodata, by use) */
#define MCK_RO_2F78         0x80AD2F78u /* -4f (rodata, by use) */
#define MCK_RO_2F7C         0x80AD2F7Cu /* -0.1875f (rodata, by use) */
#define MCK_RO_2F80         0x80AD2F80u /* 0x80B18ABC (rodata, by use) */
#define MCK_RO_2F84         0x80AD2F84u /* 0xFFFFFFFF (rodata, by use) */
#define MCK_RO_2F88         0x80AD2F88u /* 0xFFFFFFFF (rodata, by use) */
#define MCK_RO_2F8C         0x80AD2F8Cu /* u32 0 (rodata, by use) */
#define MCK_RO_2F90         0x80AD2F90u /* 0.1875f (rodata, by use) */
#define MCK_RO_2F94         0x80AD2F94u /* 0.5f (rodata, by use) */
#define MCK_RO_2F98         0x80AD2F98u /* u32 0 (rodata, by use) */
#define MCK_RO_2F9C         0x80AD2F9Cu /* u32 0 (rodata, by use) */
#define MCK_RO_2FA0         0x80AD2FA0u /* u32 0 (rodata, by use) */
#define MCK_RO_2FA4         0x80AD2FA4u /* u32 0 (rodata, by use) */
#define MCK_RO_2FA8         0x80AD2FA8u /* 0x80357BF4 (rodata, by use) */
#define MCK_RO_2FAC         0x80AD2FACu /* 0xFFFFFFFF (rodata, by use) */
#define MCK_RO_2FB0         0x80AD2FB0u /* 0xFFFFFFFF (rodata, by use) */
#define MCK_RO_2FB4         0x80AD2FB4u /* 0x00FF0000 (rodata, by use) */
#define MCK_RO_2FB8         0x80AD2FB8u /* 5500f (rodata, by use) */
#define MCK_RO_2FBC         0x80AD2FBCu /* 1f (rodata, by use) */
#define MCK_RO_2FC0         0x80AD2FC0u /* -4f (rodata, by use) */
#define MCK_RO_2FC4         0x80AD2FC4u /* 16f (rodata, by use) */
#define MCK_RO_2FC8         0x80AD2FC8u /* 32f (rodata, by use) */
#define MCK_RO_2FCC         0x80AD2FCCu /* 8f (rodata, by use) */
#define MCK_RO_2FD0         0x80AD2FD0u /* -5f (rodata, by use) */
#define MCK_RO_2FD4         0x80AD2FD4u /* 6f (rodata, by use) */
#define MCK_RO_2FD8         0x80AD2FD8u /* u32 0 (rodata, by use) */
#define MCK_RO_2FF8         0x80AD2FF8u /* 0.5f (rodata, by use) */
#define MCK_RO_3000         0x80AD3000u /* 3f (rodata, by use) */
#define MCK_RO_3008         0x80AD3008u /* (double) 2^52 + 2^31: the int-to-float constant (rodata, by use) */
#define MCK_RO_3010         0x80AD3010u /* 4f (rodata, by use) */
#define MCK_RO_3018         0x80AD3018u /* 0.0625f (rodata, by use) */
#define MCK_RO_3020         0x80AD3020u /* 2.5f (rodata, by use) */
#define MCK_RO_3028         0x80AD3028u /* 2f (rodata, by use) */
#define MCK_RO_302C         0x80AD302Cu /* -0.1875f (rodata, by use) */
#define MCK_RO_3030         0x80AD3030u /* 12f (rodata, by use) */
#define MCK_RO_3034         0x80AD3034u /* 1.5f (rodata, by use) */
#define MCK_RO_3038         0x80AD3038u /* 0.88f (rodata, by use) */
#define MCK_RO_303C         0x80AD303Cu /* 1.75f (rodata, by use) */
#define MCK_RO_3040         0x80AD3040u /* 1.1f (rodata, by use) */
#define MCK_RO_3044         0x80AD3044u /* 1.8f (rodata, by use) */
#define MCK_STR_CARRY       0x80AFBE30u /* "daEnMechaKoopa_c::StateID_Carry" */
#define MCK_STR_DIEFALL     0x80AFBEB4u /* "daEnMechaKoopa_c::StateID_DieFall" */
#define MCK_STR_KICK        0x80AFBE70u /* "daEnMechaKoopa_c::StateID_Kick" */
#define MCK_STR_RECOVER     0x80AFBE90u /* "daEnMechaKoopa_c::StateID_Recover" */
#define MCK_STR_SLEEP       0x80AFBE10u /* "daEnMechaKoopa_c::StateID_Sleep" */
#define MCK_STR_SLIDE       0x80AFBE50u /* "daEnMechaKoopa_c::StateID_Slide" */
#define MCK_STR_TURN        0x80AFBDF0u /* "daEnMechaKoopa_c::StateID_Turn" */
#define MCK_STR_WALK        0x80AFBDD0u /* "daEnMechaKoopa_c::StateID_Walk" */
#define MCK_VTABLE          0x80AFBA08u /* daEnMechaKoopa_c's vtable */
#define MDP_VTABLE          0x80AFA788u /* daEnMadopu_c's vtable */
#define MET_BSS_8B00        0x80B18B00u /* (bss, by use) */
#define MET_BSS_8B10        0x80B18B10u /* (bss, by use) */
#define MET_BSS_8B1C        0x80B18B1Cu /* (bss, by use) */
#define MET_BSS_8B20        0x80B18B20u /* (bss, by use) */
#define MET_BSS_8B24        0x80B18B24u /* (bss, by use) */
#define MET_BSS_8B28        0x80B18B28u /* (bss, by use) */
#define MET_BSS_8B2C        0x80B18B2Cu /* (bss, by use) */
#define MET_BSS_8B30        0x80B18B30u /* (bss, by use) */
#define MET_BSS_8B34        0x80B18B34u /* (bss, by use) */
#define MET_BSS_8B38        0x80B18B38u /* (bss, by use) */
#define MET_BSS_8B3C        0x80B18B3Cu /* (bss, by use) */
#define MET_BSS_8B40        0x80B18B40u /* (bss, by use) */
#define MET_BSS_8B50        0x80B18B50u /* (bss, by use) */
#define MET_BSS_8B5C        0x80B18B5Cu /* (bss, by use) */
#define MET_BSS_8B60        0x80B18B60u /* (bss, by use) */
#define MET_BSS_8B64        0x80B18B64u /* (bss, by use) */
#define MET_BSS_8B68        0x80B18B68u /* (bss, by use) */
#define MET_BSS_8B6C        0x80B18B6Cu /* (bss, by use) */
#define MET_BSS_8B70        0x80B18B70u /* (bss, by use) */
#define MET_BSS_8B74        0x80B18B74u /* (bss, by use) */
#define MET_BSS_8B78        0x80B18B78u /* (bss, by use) */
#define MET_BSS_8B7C        0x80B18B7Cu /* (bss, by use) */
#define MET_BSS_8B80        0x80B18B80u /* (bss, by use) */
#define MET_BSS_8B90        0x80B18B90u /* (bss, by use) */
#define MET_BSS_8B9C        0x80B18B9Cu /* (bss, by use) */
#define MET_BSS_8BA0        0x80B18BA0u /* (bss, by use) */
#define MET_BSS_8BA4        0x80B18BA4u /* (bss, by use) */
#define MET_BSS_8BA8        0x80B18BA8u /* (bss, by use) */
#define MET_BSS_8BAC        0x80B18BACu /* (bss, by use) */
#define MET_BSS_8BB0        0x80B18BB0u /* (bss, by use) */
#define MET_BSS_8BB4        0x80B18BB4u /* (bss, by use) */
#define MET_BSS_8BB8        0x80B18BB8u /* (bss, by use) */
#define MET_BSS_8BBC        0x80B18BBCu /* (bss, by use) */
#define MET_BSS_8BC0        0x80B18BC0u /* (bss, by use) */
#define MET_BSS_8BD0        0x80B18BD0u /* (bss, by use) */
#define MET_BSS_8BDC        0x80B18BDCu /* (bss, by use) */
#define MET_BSS_8BE0        0x80B18BE0u /* (bss, by use) */
#define MET_BSS_8BE4        0x80B18BE4u /* (bss, by use) */
#define MET_BSS_8BE8        0x80B18BE8u /* (bss, by use) */
#define MET_BSS_8BEC        0x80B18BECu /* (bss, by use) */
#define MET_BSS_8BF0        0x80B18BF0u /* (bss, by use) */
#define MET_BSS_8BF4        0x80B18BF4u /* (bss, by use) */
#define MET_BSS_8BF8        0x80B18BF8u /* (bss, by use) */
#define MET_BSS_8BFC        0x80B18BFCu /* (bss, by use) */
#define MET_BSS_8C00        0x80B18C00u /* (bss, by use) */
#define MET_BSS_8C0C        0x80B18C0Cu /* (bss, by use) */
#define MET_BSS_8C18        0x80B18C18u /* (bss, by use) */
#define MET_BSS_8C1C        0x80B18C1Cu /* (bss, by use) */
#define MET_BSS_8C20        0x80B18C20u /* (bss, by use) */
#define MET_BSS_8C24        0x80B18C24u /* (bss, by use) */
#define MET_BSS_8C28        0x80B18C28u /* (bss, by use) */
#define MET_BSS_8C2C        0x80B18C2Cu /* (bss, by use) */
#define MET_BSS_8C30        0x80B18C30u /* (bss, by use) */
#define MET_BSS_8C34        0x80B18C34u /* (bss, by use) */
#define MET_BSS_8C38        0x80B18C38u /* (bss, by use) */
#define MET_BSS_8C3C        0x80B18C3Cu /* (bss, by use) */
#define MET_BSS_8C40        0x80B18C40u /* (bss, by use) */
#define MET_BSS_8C4C        0x80B18C4Cu /* (bss, by use) */
#define MET_BSS_8C58        0x80B18C58u /* (bss, by use) */
#define MET_BSS_8C5C        0x80B18C5Cu /* (bss, by use) */
#define MET_BSS_8C60        0x80B18C60u /* (bss, by use) */
#define MET_BSS_8C64        0x80B18C64u /* (bss, by use) */
#define MET_BSS_8C68        0x80B18C68u /* (bss, by use) */
#define MET_BSS_8C6C        0x80B18C6Cu /* (bss, by use) */
#define MET_BSS_8C70        0x80B18C70u /* (bss, by use) */
#define MET_BSS_8C74        0x80B18C74u /* (bss, by use) */
#define MET_BSS_8C78        0x80B18C78u /* (bss, by use) */
#define MET_BSS_8C7C        0x80B18C7Cu /* (bss, by use) */
#define MET_BSS_8C80        0x80B18C80u /* (bss, by use) */
#define MET_BSS_8C8C        0x80B18C8Cu /* (bss, by use) */
#define MET_BSS_8C98        0x80B18C98u /* (bss, by use) */
#define MET_BSS_8C9C        0x80B18C9Cu /* (bss, by use) */
#define MET_BSS_8CA0        0x80B18CA0u /* (bss, by use) */
#define MET_BSS_8CA4        0x80B18CA4u /* (bss, by use) */
#define MET_BSS_8CA8        0x80B18CA8u /* (bss, by use) */
#define MET_BSS_8CAC        0x80B18CACu /* (bss, by use) */
#define MET_BSS_8CB0        0x80B18CB0u /* (bss, by use) */
#define MET_BSS_8CB4        0x80B18CB4u /* (bss, by use) */
#define MET_BSS_8CB8        0x80B18CB8u /* (bss, by use) */
#define MET_BSS_8CBC        0x80B18CBCu /* (bss, by use) */
#define MET_BSS_8CC0        0x80B18CC0u /* (bss, by use) */
#define MET_BSS_8CCC        0x80B18CCCu /* (bss, by use) */
#define MET_BSS_8CD8        0x80B18CD8u /* (bss, by use) */
#define MET_BSS_8CDC        0x80B18CDCu /* (bss, by use) */
#define MET_BSS_8CE0        0x80B18CE0u /* (bss, by use) */
#define MET_BSS_8CE4        0x80B18CE4u /* (bss, by use) */
#define MET_BSS_8CE8        0x80B18CE8u /* (bss, by use) */
#define MET_BSS_8CEC        0x80B18CECu /* (bss, by use) */
#define MET_BSS_8CF0        0x80B18CF0u /* (bss, by use) */
#define MET_BSS_8CF4        0x80B18CF4u /* (bss, by use) */
#define MET_BSS_8CF8        0x80B18CF8u /* (bss, by use) */
#define MET_BSS_8CFC        0x80B18CFCu /* (bss, by use) */
#define MET_BSS_8D00        0x80B18D00u /* (bss, by use) */
#define MET_BSS_8D04        0x80B18D04u /* (bss, by use) */
#define MET_BSS_8D08        0x80B18D08u /* (bss, by use) */
#define MET_BSS_8D0C        0x80B18D0Cu /* (bss, by use) */
#define MET_BSS_8D10        0x80B18D10u /* (bss, by use) */
#define MET_BSS_8D14        0x80B18D14u /* (bss, by use) */
#define MET_BSS_8D18        0x80B18D18u /* (bss, by use) */
#define MET_BSS_8D1C        0x80B18D1Cu /* (bss, by use) */
#define MET_BSS_8D20        0x80B18D20u /* (bss, by use) */
#define MET_BSS_8D24        0x80B18D24u /* (bss, by use) */
#define MET_DATA_5DC0       0x80AD5DC0u /* (data, by use) */
#define MET_DATA_BF4C       0x80AFBF4Cu /* "met" (data, by use) */
#define MET_DATA_BF50       0x80AFBF50u /* "g3d/met.brres" (data, by use) */
#define MET_DATA_BF60       0x80AFBF60u /* "met_shell" (data, by use) */
#define MET_DATA_BF6C       0x80AFBF6Cu /* "walk" (data, by use) */
#define MET_DATA_BF74       0x80AFBF74u /* "Wm_en_landsmoke_s" (data, by use) */
#define MET_DATA_C330       0x80AFC330u /* (data, by use) */
#define MET_DATA_C334       0x80AFC334u /* (data, by use) */
#define MET_DATA_C338       0x80AFC338u /* (data, by use) */
#define MET_DATA_C33C       0x80AFC33Cu /* (data, by use) */
#define MET_DATA_C340       0x80AFC340u /* (data, by use) */
#define MET_DATA_C344       0x80AFC344u /* (data, by use) */
#define MET_DATA_C348       0x80AFC348u /* (data, by use) */
#define MET_DATA_C34C       0x80AFC34Cu /* (data, by use) */
#define MET_DATA_C350       0x80AFC350u /* (data, by use) */
#define MET_DATA_C354       0x80AFC354u /* (data, by use) */
#define MET_DATA_C358       0x80AFC358u /* (data, by use) */
#define MET_DATA_C35C       0x80AFC35Cu /* (data, by use) */
#define MET_DATA_C360       0x80AFC360u /* (data, by use) */
#define MET_DATA_C364       0x80AFC364u /* (data, by use) */
#define MET_DATA_C368       0x80AFC368u /* (data, by use) */
#define MET_DATA_C36C       0x80AFC36Cu /* (data, by use) */
#define MET_DATA_C370       0x80AFC370u /* (data, by use) */
#define MET_DATA_C374       0x80AFC374u /* (data, by use) */
#define MET_DATA_C378       0x80AFC378u /* (data, by use) */
#define MET_DATA_C37C       0x80AFC37Cu /* (data, by use) */
#define MET_DATA_C380       0x80AFC380u /* (data, by use) */
#define MET_DATA_C384       0x80AFC384u /* (data, by use) */
#define MET_DATA_C388       0x80AFC388u /* (data, by use) */
#define MET_DATA_C38C       0x80AFC38Cu /* (data, by use) */
#define MET_DATA_C390       0x80AFC390u /* (data, by use) */
#define MET_DATA_C394       0x80AFC394u /* (data, by use) */
#define MET_DATA_C398       0x80AFC398u /* (data, by use) */
#define MET_DATA_C39C       0x80AFC39Cu /* (data, by use) */
#define MET_DATA_C3A0       0x80AFC3A0u /* (data, by use) */
#define MET_DATA_C3A4       0x80AFC3A4u /* (data, by use) */
#define MET_DATA_C3A8       0x80AFC3A8u /* (data, by use) */
#define MET_DATA_C3AC       0x80AFC3ACu /* (data, by use) */
#define MET_DATA_C3B0       0x80AFC3B0u /* (data, by use) */
#define MET_DATA_C3B4       0x80AFC3B4u /* (data, by use) */
#define MET_DATA_C3B8       0x80AFC3B8u /* (data, by use) */
#define MET_DATA_C3BC       0x80AFC3BCu /* (data, by use) */
#define MET_DATA_C4AC       0x80AFC4ACu /* (data, by use) */
#define MET_DATA_C4E0       0x80AFC4E0u /* (data, by use) */
#define MET_DATA_C514       0x80AFC514u /* "Wm_mr_kickhit" (data, by use) */
#define MET_PROFILE         0x80AFBF40u /* the profile EN_MET (id 56, its build first) and the unit's data after it */
#define MET_PTMF            0x80AFC2A0u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define MET_RO_3060         0x80AD3060u /* 0.5f (rodata, by use) */
#define MET_RO_3098         0x80AD3098u /* u32 0 (rodata, by use) */
#define MET_RO_309C         0x80AD309Cu /* 7.5f (rodata, by use) */
#define MET_RO_30A0         0x80AD30A0u /* 8f (rodata, by use) */
#define MET_RO_30A4         0x80AD30A4u /* 7.5f (rodata, by use) */
#define MET_RO_30B8         0x80AD30B8u /* 0x80095950 (rodata, by use) */
#define MET_RO_30BC         0x80AD30BCu /* 0xA0006000 (rodata, by use) */
#define MET_RO_30C0         0x80AD30C0u /* 0.5f (rodata, by use) */
#define MET_RO_30C8         0x80AD30C8u /* 2.5f (rodata, by use) */
#define MET_RO_30D4         0x80AD30D4u /* u32 0 (rodata, by use) */
#define MET_RO_30D8         0x80AD30D8u /* 1f (rodata, by use) */
#define MET_RO_30DC         0x80AD30DCu /* 8f (rodata, by use) */
#define MET_RO_30E0         0x80AD30E0u /* -0.1875f (rodata, by use) */
#define MET_RO_30E4         0x80AD30E4u /* -4f (rodata, by use) */
#define MET_RO_30E8         0x80AD30E8u /* 6f (rodata, by use) */
#define MET_RO_30EC         0x80AD30ECu /* -4.5f (rodata, by use) */
#define MET_RO_30F0         0x80AD30F0u /* 7f (rodata, by use) */
#define MET_RO_30F4         0x80AD30F4u /* -7f (rodata, by use) */
#define MET_RO_30F8         0x80AD30F8u /* 8f (rodata, by use) */
#define MET_RO_3100         0x80AD3100u /* 4f (rodata, by use) */
#define MET_RO_3104         0x80AD3104u /* 0.9f (rodata, by use) */
#define MET_RO_3108         0x80AD3108u /* 1.05f (rodata, by use) */
#define MET_RO_310C         0x80AD310Cu /* 2f (rodata, by use) */
#define MET_RO_3110         0x80AD3110u /* 5500f (rodata, by use) */
#define MET_RO_3114         0x80AD3114u /* 1.75f (rodata, by use) */
#define MET_RO_3118         0x80AD3118u /* 0.1875f (rodata, by use) */
#define MET_RO_311C         0x80AD311Cu /* 64f (rodata, by use) */
#define MET_RO_3124         0x80AD3124u /* 2.5f (rodata, by use) */
#define MET_STR_SLIDE       0x80AFC430u /* "daEnMet_c::StateID_Slide" */
#define MET_STR_TURN        0x80AFC3F8u /* "daEnMet_c::StateID_Turn" */
#define MET_STR_UPMET_TURN  0x80AFC410u /* "daEnMet_c::StateID_Upmet_Turn" */
#define MET_STR_UPMET_WALK  0x80AFC3D8u /* "daEnMet_c::StateID_Upmet_Walk" */
#define MET_STR_WAKEUP      0x80AFC44Cu /* "daEnMet_c::StateID_Wakeup" */
#define MET_STR_WAKEUPREVERSE 0x80AFC488u /* "daEnMet_c::StateID_WakeupReverse" */
#define MET_STR_WAKEUPTURN  0x80AFC468u /* "daEnMet_c::StateID_WakeupTurn" */
#define MET_STR_WALK        0x80AFC3C0u /* "daEnMet_c::StateID_Walk" */
#define MET_VTABLE          0x80AFBF88u /* daEnMet_c's vtable */
#define MHC_BSS_8628        0x80B18628u /* (bss, by use) */
#define MHC_BSS_8638        0x80B18638u /* (bss, by use) */
#define MHC_BSS_8644        0x80B18644u /* (bss, by use) */
#define MHC_BSS_8648        0x80B18648u /* (bss, by use) */
#define MHC_BSS_864C        0x80B1864Cu /* (bss, by use) */
#define MHC_BSS_8650        0x80B18650u /* (bss, by use) */
#define MHC_BSS_8654        0x80B18654u /* (bss, by use) */
#define MHC_BSS_8658        0x80B18658u /* (bss, by use) */
#define MHC_BSS_865C        0x80B1865Cu /* (bss, by use) */
#define MHC_BSS_8660        0x80B18660u /* (bss, by use) */
#define MHC_BSS_8664        0x80B18664u /* (bss, by use) */
#define MHC_BSS_8668        0x80B18668u /* (bss, by use) */
#define MHC_BSS_8678        0x80B18678u /* (bss, by use) */
#define MHC_BSS_8684        0x80B18684u /* (bss, by use) */
#define MHC_BSS_8688        0x80B18688u /* (bss, by use) */
#define MHC_BSS_868C        0x80B1868Cu /* (bss, by use) */
#define MHC_BSS_8690        0x80B18690u /* (bss, by use) */
#define MHC_BSS_8694        0x80B18694u /* (bss, by use) */
#define MHC_BSS_8698        0x80B18698u /* (bss, by use) */
#define MHC_BSS_869C        0x80B1869Cu /* (bss, by use) */
#define MHC_BSS_86A0        0x80B186A0u /* (bss, by use) */
#define MHC_BSS_86A4        0x80B186A4u /* (bss, by use) */
#define MHC_BSS_86A8        0x80B186A8u /* (bss, by use) */
#define MHC_BSS_86B8        0x80B186B8u /* (bss, by use) */
#define MHC_BSS_86C4        0x80B186C4u /* (bss, by use) */
#define MHC_BSS_86C8        0x80B186C8u /* (bss, by use) */
#define MHC_BSS_86CC        0x80B186CCu /* (bss, by use) */
#define MHC_BSS_86D0        0x80B186D0u /* (bss, by use) */
#define MHC_BSS_86D4        0x80B186D4u /* (bss, by use) */
#define MHC_BSS_86D8        0x80B186D8u /* (bss, by use) */
#define MHC_BSS_86DC        0x80B186DCu /* (bss, by use) */
#define MHC_BSS_86E0        0x80B186E0u /* (bss, by use) */
#define MHC_BSS_86E4        0x80B186E4u /* (bss, by use) */
#define MHC_BSS_86E8        0x80B186E8u /* (bss, by use) */
#define MHC_BSS_86F8        0x80B186F8u /* (bss, by use) */
#define MHC_BSS_8704        0x80B18704u /* (bss, by use) */
#define MHC_BSS_8708        0x80B18708u /* (bss, by use) */
#define MHC_BSS_870C        0x80B1870Cu /* (bss, by use) */
#define MHC_BSS_8710        0x80B18710u /* (bss, by use) */
#define MHC_BSS_8714        0x80B18714u /* (bss, by use) */
#define MHC_BSS_8718        0x80B18718u /* (bss, by use) */
#define MHC_BSS_871C        0x80B1871Cu /* (bss, by use) */
#define MHC_BSS_8720        0x80B18720u /* (bss, by use) */
#define MHC_BSS_8724        0x80B18724u /* (bss, by use) */
#define MHC_BSS_8728        0x80B18728u /* (bss, by use) */
#define MHC_BSS_8738        0x80B18738u /* (bss, by use) */
#define MHC_BSS_8744        0x80B18744u /* (bss, by use) */
#define MHC_BSS_8748        0x80B18748u /* (bss, by use) */
#define MHC_BSS_874C        0x80B1874Cu /* (bss, by use) */
#define MHC_BSS_8750        0x80B18750u /* (bss, by use) */
#define MHC_BSS_8754        0x80B18754u /* (bss, by use) */
#define MHC_BSS_8758        0x80B18758u /* (bss, by use) */
#define MHC_BSS_875C        0x80B1875Cu /* (bss, by use) */
#define MHC_BSS_8760        0x80B18760u /* (bss, by use) */
#define MHC_BSS_8764        0x80B18764u /* (bss, by use) */
#define MHC_BSS_8768        0x80B18768u /* (bss, by use) */
#define MHC_BSS_8778        0x80B18778u /* (bss, by use) */
#define MHC_BSS_8784        0x80B18784u /* (bss, by use) */
#define MHC_BSS_8788        0x80B18788u /* (bss, by use) */
#define MHC_BSS_878C        0x80B1878Cu /* (bss, by use) */
#define MHC_BSS_8790        0x80B18790u /* (bss, by use) */
#define MHC_BSS_8794        0x80B18794u /* (bss, by use) */
#define MHC_BSS_8798        0x80B18798u /* (bss, by use) */
#define MHC_BSS_879C        0x80B1879Cu /* (bss, by use) */
#define MHC_BSS_87A0        0x80B187A0u /* (bss, by use) */
#define MHC_BSS_87A4        0x80B187A4u /* (bss, by use) */
#define MHC_BSS_87A8        0x80B187A8u /* (bss, by use) */
#define MHC_BSS_87B4        0x80B187B4u /* (bss, by use) */
#define MHC_BSS_87C0        0x80B187C0u /* (bss, by use) */
#define MHC_BSS_87C4        0x80B187C4u /* (bss, by use) */
#define MHC_BSS_87C8        0x80B187C8u /* (bss, by use) */
#define MHC_BSS_87CC        0x80B187CCu /* (bss, by use) */
#define MHC_BSS_87D0        0x80B187D0u /* (bss, by use) */
#define MHC_BSS_87D4        0x80B187D4u /* (bss, by use) */
#define MHC_BSS_87D8        0x80B187D8u /* (bss, by use) */
#define MHC_BSS_87DC        0x80B187DCu /* (bss, by use) */
#define MHC_BSS_87E0        0x80B187E0u /* (bss, by use) */
#define MHC_BSS_87E4        0x80B187E4u /* (bss, by use) */
#define MHC_BSS_87E8        0x80B187E8u /* (bss, by use) */
#define MHC_BSS_87F4        0x80B187F4u /* (bss, by use) */
#define MHC_BSS_8800        0x80B18800u /* (bss, by use) */
#define MHC_BSS_8804        0x80B18804u /* (bss, by use) */
#define MHC_BSS_8808        0x80B18808u /* (bss, by use) */
#define MHC_BSS_880C        0x80B1880Cu /* (bss, by use) */
#define MHC_BSS_8810        0x80B18810u /* (bss, by use) */
#define MHC_BSS_8814        0x80B18814u /* (bss, by use) */
#define MHC_BSS_8818        0x80B18818u /* (bss, by use) */
#define MHC_BSS_881C        0x80B1881Cu /* (bss, by use) */
#define MHC_BSS_8820        0x80B18820u /* (bss, by use) */
#define MHC_BSS_8824        0x80B18824u /* (bss, by use) */
#define MHC_BSS_8828        0x80B18828u /* (bss, by use) */
#define MHC_BSS_8834        0x80B18834u /* (bss, by use) */
#define MHC_BSS_8840        0x80B18840u /* (bss, by use) */
#define MHC_BSS_8844        0x80B18844u /* (bss, by use) */
#define MHC_BSS_8848        0x80B18848u /* (bss, by use) */
#define MHC_BSS_884C        0x80B1884Cu /* (bss, by use) */
#define MHC_BSS_8850        0x80B18850u /* (bss, by use) */
#define MHC_BSS_8854        0x80B18854u /* (bss, by use) */
#define MHC_BSS_8858        0x80B18858u /* (bss, by use) */
#define MHC_BSS_885C        0x80B1885Cu /* (bss, by use) */
#define MHC_BSS_8860        0x80B18860u /* (bss, by use) */
#define MHC_BSS_8864        0x80B18864u /* (bss, by use) */
#define MHC_BSS_8868        0x80B18868u /* (bss, by use) */
#define MHC_BSS_8874        0x80B18874u /* (bss, by use) */
#define MHC_BSS_8880        0x80B18880u /* (bss, by use) */
#define MHC_BSS_8884        0x80B18884u /* (bss, by use) */
#define MHC_BSS_8888        0x80B18888u /* (bss, by use) */
#define MHC_BSS_888C        0x80B1888Cu /* (bss, by use) */
#define MHC_BSS_8890        0x80B18890u /* (bss, by use) */
#define MHC_BSS_8894        0x80B18894u /* (bss, by use) */
#define MHC_BSS_8898        0x80B18898u /* (bss, by use) */
#define MHC_BSS_889C        0x80B1889Cu /* (bss, by use) */
#define MHC_BSS_88A0        0x80B188A0u /* (bss, by use) */
#define MHC_BSS_88A4        0x80B188A4u /* (bss, by use) */
#define MHC_BSS_88A8        0x80B188A8u /* (bss, by use) */
#define MHC_BSS_88B0        0x80B188B0u /* (bss, by use) */
#define MHC_BSS_88B4        0x80B188B4u /* (bss, by use) */
#define MHC_BSS_88B8        0x80B188B8u /* (bss, by use) */
#define MHC_BSS_88BC        0x80B188BCu /* (bss, by use) */
#define MHC_BSS_88C0        0x80B188C0u /* (bss, by use) */
#define MHC_BSS_88C8        0x80B188C8u /* (bss, by use) */
#define MHC_BSS_88CC        0x80B188CCu /* (bss, by use) */
#define MHC_BSS_88D0        0x80B188D0u /* (bss, by use) */
#define MHC_BSS_88D4        0x80B188D4u /* (bss, by use) */
#define MHC_DATA_5DC0       0x80AD5DC0u /* (data, by use) */
#define MHC_DATA_AD14       0x80AFAD14u /* "g3d/choropoo.brres" (data, by use) */
#define MHC_DATA_AD28       0x80AFAD28u /* "choropoo" (data, by use) */
#define MHC_DATA_AD34       0x80AFAD34u /* "walk" (data, by use) */
#define MHC_DATA_AD40       0x80AFAD40u /* "manhole" (data, by use) */
#define MHC_DATA_AD48       0x80AFAD48u /* "arm_spanner_left" (data, by use) */
#define MHC_DATA_AD5C       0x80AFAD5Cu /* "arm_spanner_right" (data, by use) */
#define MHC_DATA_AD70       0x80AFAD70u /* "throw_1" (data, by use) */
#define MHC_DATA_AD78       0x80AFAD78u /* "throw_2" (data, by use) */
#define MHC_DATA_AD80       0x80AFAD80u /* "throw_3" (data, by use) */
#define MHC_DATA_AD88       0x80AFAD88u /* "throw_4_left_hand" (data, by use) */
#define MHC_DATA_AD9C       0x80AFAD9Cu /* "throw_4_right_hand" (data, by use) */
#define MHC_DATA_ADB0       0x80AFADB0u /* "throw_5" (data, by use) */
#define MHC_DATA_ADB8       0x80AFADB8u /* "Wm_en_landsmoke_s" (data, by use) */
#define MHC_DATA_ADCC       0x80AFADCCu /* "dead" (data, by use) */
#define MHC_DATA_B148       0x80AFB148u /* (data, by use) */
#define MHC_DATA_B14C       0x80AFB14Cu /* (data, by use) */
#define MHC_DATA_B150       0x80AFB150u /* (data, by use) */
#define MHC_DATA_B154       0x80AFB154u /* (data, by use) */
#define MHC_DATA_B158       0x80AFB158u /* (data, by use) */
#define MHC_DATA_B15C       0x80AFB15Cu /* (data, by use) */
#define MHC_DATA_B160       0x80AFB160u /* (data, by use) */
#define MHC_DATA_B164       0x80AFB164u /* (data, by use) */
#define MHC_DATA_B168       0x80AFB168u /* (data, by use) */
#define MHC_DATA_B16C       0x80AFB16Cu /* (data, by use) */
#define MHC_DATA_B170       0x80AFB170u /* (data, by use) */
#define MHC_DATA_B174       0x80AFB174u /* (data, by use) */
#define MHC_DATA_B178       0x80AFB178u /* (data, by use) */
#define MHC_DATA_B17C       0x80AFB17Cu /* (data, by use) */
#define MHC_DATA_B180       0x80AFB180u /* (data, by use) */
#define MHC_DATA_B184       0x80AFB184u /* (data, by use) */
#define MHC_DATA_B188       0x80AFB188u /* (data, by use) */
#define MHC_DATA_B18C       0x80AFB18Cu /* (data, by use) */
#define MHC_DATA_B190       0x80AFB190u /* (data, by use) */
#define MHC_DATA_B194       0x80AFB194u /* (data, by use) */
#define MHC_DATA_B198       0x80AFB198u /* (data, by use) */
#define MHC_DATA_B19C       0x80AFB19Cu /* (data, by use) */
#define MHC_DATA_B1A0       0x80AFB1A0u /* (data, by use) */
#define MHC_DATA_B1A4       0x80AFB1A4u /* (data, by use) */
#define MHC_DATA_B1A8       0x80AFB1A8u /* (data, by use) */
#define MHC_DATA_B1AC       0x80AFB1ACu /* (data, by use) */
#define MHC_DATA_B1B0       0x80AFB1B0u /* (data, by use) */
#define MHC_DATA_B1B4       0x80AFB1B4u /* (data, by use) */
#define MHC_DATA_B1B8       0x80AFB1B8u /* (data, by use) */
#define MHC_DATA_B1BC       0x80AFB1BCu /* (data, by use) */
#define MHC_DATA_B1C0       0x80AFB1C0u /* (data, by use) */
#define MHC_DATA_B1C4       0x80AFB1C4u /* (data, by use) */
#define MHC_DATA_B1C8       0x80AFB1C8u /* (data, by use) */
#define MHC_DATA_B1CC       0x80AFB1CCu /* (data, by use) */
#define MHC_DATA_B1D0       0x80AFB1D0u /* (data, by use) */
#define MHC_DATA_B1D4       0x80AFB1D4u /* (data, by use) */
#define MHC_DATA_B368       0x80AFB368u /* (data, by use) */
#define MHC_DATA_B39C       0x80AFB39Cu /* (data, by use) */
#define MHC_PROFILE         0x80AFAD08u /* the profile EN_MANHOLE_CHOROPU (id 349, its build first) and the unit's data after it */
#define MHC_PTMF            0x80AFB070u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define MHC_RO_2DA8         0x80AD2DA8u /* u32 0 (rodata, by use) */
#define MHC_RO_2DCC         0x80AD2DCCu /* 1f (rodata, by use) */
#define MHC_RO_2DD0         0x80AD2DD0u /* -32f (rodata, by use) */
#define MHC_RO_2DD4         0x80AD2DD4u /* u32 0 (rodata, by use) */
#define MHC_RO_2DD8         0x80AD2DD8u /* 8f (rodata, by use) */
#define MHC_RO_2DDC         0x80AD2DDCu /* 13f (rodata, by use) */
#define MHC_RO_2DE0         0x80AD2DE0u /* 20f (rodata, by use) */
#define MHC_RO_2DE4         0x80AD2DE4u /* 21f (rodata, by use) */
#define MHC_RO_2DE8         0x80AD2DE8u /* 4f (rodata, by use) */
#define MHC_RO_2DEC         0x80AD2DECu /* 0.5f (rodata, by use) */
#define MHC_RO_2DF0         0x80AD2DF0u /* 11.5f (rodata, by use) */
#define MHC_RO_2DF4         0x80AD2DF4u /* 1e+07f (rodata, by use) */
#define MHC_RO_2DF8         0x80AD2DF8u /* 160f (rodata, by use) */
#define MHC_RO_2DFC         0x80AD2DFCu /* -160f (rodata, by use) */
#define MHC_RO_2E00         0x80AD2E00u /* 1.5f (rodata, by use) */
#define MHC_RO_2E04         0x80AD2E04u /* 2f (rodata, by use) */
#define MHC_RO_2E08         0x80AD2E08u /* -2f (rodata, by use) */
#define MHC_RO_2E10         0x80AD2E10u /* (double) 2^52 + 2^31: the int-to-float constant (rodata, by use) */
#define MHC_RO_2E18         0x80AD2E18u /* 0.75f (rodata, by use) */
#define MHC_RO_2E1C         0x80AD2E1Cu /* 5f (rodata, by use) */
#define MHC_RO_2E20         0x80AD2E20u /* 3f (rodata, by use) */
#define MHC_RO_2E24         0x80AD2E24u /* 9f (rodata, by use) */
#define MHC_RO_2E28         0x80AD2E28u /* 1.1f (rodata, by use) */
#define MHC_RO_2E2C         0x80AD2E2Cu /* -0.3f (rodata, by use) */
#define MHC_RO_2E30         0x80AD2E30u /* 7f (rodata, by use) */
#define MHC_RO_2E34         0x80AD2E34u /* 14f (rodata, by use) */
#define MHC_RO_2E38         0x80AD2E38u /* 47f (rodata, by use) */
#define MHC_RO_2E3C         0x80AD2E3Cu /* 1.2f (rodata, by use) */
#define MHC_RO_2E40         0x80AD2E40u /* -0.1875f (rodata, by use) */
#define MHC_RO_2E44         0x80AD2E44u /* 19f (rodata, by use) */
#define MHC_RO_2E48         0x80AD2E48u /* 5500f (rodata, by use) */
#define MHC_RO_2E4C         0x80AD2E4Cu /* 2.5f (rodata, by use) */
#define MHC_RO_2E50         0x80AD2E50u /* 1.95f (rodata, by use) */
#define MHC_RO_2E54         0x80AD2E54u /* 1.6f (rodata, by use) */
#define MHC_RO_2E58         0x80AD2E58u /* 1.35f (rodata, by use) */
#define MHC_RO_2E5C         0x80AD2E5Cu /* 1.3f (rodata, by use) */
#define MHC_STR_APPEARFULL  0x80AFB250u /* "daEnManholeChoropu_c::StateID_AppearFull" */
#define MHC_STR_APPEARLITTLE 0x80AFB1FCu /* "daEnManholeChoropu_c::StateID_AppearLittle" */
#define MHC_STR_ATTACK      0x80AFB27Cu /* "daEnManholeChoropu_c::StateID_Attack" */
#define MHC_STR_DIEFALL     0x80AFB2D0u /* "daEnManholeChoropu_c::StateID_DieFall" */
#define MHC_STR_DIEFUMI     0x80AFB2F8u /* "daEnManholeChoropu_c::StateID_DieFumi" */
#define MHC_STR_DISAPPEAR   0x80AFB2A8u /* "daEnManholeChoropu_c::StateID_Disappear" */
#define MHC_STR_EATIN       0x80AFB320u /* "daEnManholeChoropu_c::StateID_EatIn" */
#define MHC_STR_HIDE        0x80AFB1D8u /* "daEnManholeChoropu_c::StateID_Hide" */
#define MHC_STR_ICE         0x80AFB344u /* "daEnManholeChoropu_c::StateID_Ice" */
#define MHC_STR_SEARCH      0x80AFB228u /* "daEnManholeChoropu_c::StateID_Search" */
#define MHC_VTABLE          0x80AFADD8u /* daEnManholeChoropu_c's vtable */
#define MMK_DATA_5DC0       0x80AD5DC0u /* (data, by use) */
#define MMK_RO_2D50         0x80AD2D50u /* 0.25f (rodata, by use) */
#define MMK_RO_2D54         0x80AD2D54u /* u32 0 (rodata, by use) */
#define MMK_RO_2D60         0x80AD2D60u /* u32 0 (rodata, by use) */
#define MMK_RO_2D70         0x80AD2D70u /* 0.25f (rodata, by use) */
#define MMK_RO_2D78         0x80AD2D78u /* u32 0 (rodata, by use) */
#define MMK_RO_2D7C         0x80AD2D7Cu /* 4f (rodata, by use) */
#define MMK_RO_2D80         0x80AD2D80u /* 5f (rodata, by use) */
#define MMK_RO_2D84         0x80AD2D84u /* 0.6f (rodata, by use) */
#define MMK_RO_2D88         0x80AD2D88u /* 8f (rodata, by use) */
#define MMK_RO_2D8C         0x80AD2D8Cu /* 0.7f (rodata, by use) */
#define MMK_RO_2D90         0x80AD2D90u /* 1.5f (rodata, by use) */
#define MMK_RO_2D94         0x80AD2D94u /* 0.5f (rodata, by use) */
#define MMK_VTABLE          0x80AFAA18u /* daEnMameKuribo_c's vtable */
#define MRT_DATA_B3DC       0x80AFB3DCu /* "g3d/lift_maruta.brres" (data, by use) */
#define MRT_DATA_B3F4       0x80AFB3F4u /* "lift_maruta" (data, by use) */
#define MRT_RO_2E70         0x80AD2E70u /* u32 0 (rodata, by use) */
#define MRT_RO_2E74         0x80AD2E74u /* 0.5f (rodata, by use) */
#define MRT_RO_2E78         0x80AD2E78u /* 0.00390625f (rodata, by use) */
#define MRT_RO_2E7C         0x80AD2E7Cu /* 32f (rodata, by use) */
#define MRT_RO_2E80         0x80AD2E80u /* 304f (rodata, by use) */
#define MRT_RO_2E84         0x80AD2E84u /* u32 0 (rodata, by use) */
#define MRT_RO_2EA8         0x80AD2EA8u /* 1f (rodata, by use) */
#define MRT_RO_2EAC         0x80AD2EACu /* 384f (rodata, by use) */
#define MRT_RO_2EB0         0x80AD2EB0u /* 152f (rodata, by use) */
#define MRT_RO_2EB4         0x80AD2EB4u /* 0.1f (rodata, by use) */
#define MRT_VTABLE          0x80AFB400u /* daEnMaruta_c's vtable */
#define MU_RO_2EC0          0x80AD2EC0u /* 16f (rodata, by use) */
#define MU_RO_2EC4          0x80AD2EC4u /* -1f (rodata, by use) */
#define MU_RO_2EC8          0x80AD2EC8u /* 5f (rodata, by use) */
#define MU_RO_2ECC          0x80AD2ECCu /* u32 0 (rodata, by use) */
#define MU_RO_2ED0          0x80AD2ED0u /* (double) 2^52: the int-to-float constant (rodata, by use) */
#define MU_RO_2ED8          0x80AD2ED8u /* (double) 2^52 + 2^31: the int-to-float constant (rodata, by use) */
#define MU_VTABLE           0x80AFB6B0u /* daEnMaxUe2Right_c's vtable */

/* ================================================================== daEnLiftBuranko_c (lbu, linked 0x80A5B0A0-0x80A5B61F) */

/* 0x80A5B0A0: the profile's build (EN_LIFT_BURANKO): new daEnLiftBuranko_c, its constructor inlined */
static void lbu_build(GM_CTX) {
    I2_FN(0x80A5B0A0u);
    R(3) = 1472;
    BL(0x80A5B0B8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A5B0C8u, hle___ct__5dEn_cFv);
        R(4) = 0x80B00000u;
        R(3) = R(31) + 1316;
        R(4) = LBU_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80A5B0DCu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1344, R(0));
        R(3) = R(31) + 1348;
        BL(0x80A5B0ECu, hle_fn_8016A2F0);
        R(3) = R(31) + 1360;
        BL(0x80A5B0F4u, __ct__18StandOnTopColliderFv_800DB130);
    }
    R(3) = R(31);
}

/* 0x80A5B110: create (vtable + 0x8) */
static void lbu_create(GM_CTX) {
    I2_FN(0x80A5B110u);
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    NV_R(31, R(3));
    NV_R(30, LBU_RO_2B68);
    gm_set_u32(sp + 32, R(0));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A5B140u, hle_fn_3_B84E0);
    R(0) = gm_u32(R(31) + 4);
    R(0) = rotl32(R(0), 20) & 0xFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(0, LBU_RO_2B70);
        STFS(R(31) + AC_SCALE_X, 0);
        STFS(R(31) + AC_SCALE_Y, 0);
        STFS(R(31) + AC_SCALE_Z, 0);
    } else {
        gm_set_u32(sp + 36, R(0));
        { uint32_t ea_ = LBU_RO_2B98; FU(4) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
        gm_set_u32(sp + 44, R(0));
        FS(2, F(0) - F(4));
        LFS(3, LBU_RO_2B74);
        gm_set_u32(sp + 36, R(0));
        { uint32_t ea_ = sp + 40; FU(1) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
        FS(2, F(3) * F(2));
        FS(1, F(1) - F(4));
        FS(0, F(0) - F(4));
        STFS(R(31) + AC_SCALE_X, 2);
        FS(1, F(3) * F(1));
        FS(0, F(3) * F(0));
        STFS(R(31) + AC_SCALE_Y, 1);
        STFS(R(31) + AC_SCALE_Z, 0);
    }
    R(4) = 0x80430000u;
    LFS(1, LBU_RO_2B78);
    LFS(0, D_8042BB0C);
    R(5) = 0x80430000u;
    R(4) = gm_u32(R(31) + 4);
    R(3) = 0x80430000u;
    FS(2, F(1) + F(0));
    LFS(0, D_8042BB08);
    LFS(1, LBU_RO_2B7C);
    R(0) = rotl32(R(4), 10) & 0x3C00u;
    R(5) = rotl32(R(4), 2) & 0x3C0u;
    STFS(R(31) + 824, 2);
    FS(0, F(1) + F(0));
    STFS(R(31) + 828, 2);
    R(4) = rotl32(R(4), 4) & 0xF000u;
    R(6) = sp + 8;
    STFS(R(31) + 832, 0);
    STFS(R(31) + 836, 0);
    gm_set_u32(R(31) + 1456, R(0));
    gm_set_u16(R(31) + 1462, R(5));
    R(0) = gm_u32(D_8042A200);
    STFS(sp + 16, 2);
    R(0) = (uint32_t)((int32_t)R(5) * (int32_t)R(0));
    STFS(sp + 20, 2);
    STFS(sp + 24, 0);
    R(0) = R(4) + R(0);
    gm_set_u16(R(31) + 1460, R(0));
    gm_set_u16(sp + 8, R(0));
    STFS(sp + 28, 0);
    { uint32_t ea_ = R(6) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, LBU_RO_2B80);
    FS(1, F(0) * F(1));
    BL(0x80A5B228u, hle_SinFIdx__Q24nw4r4mathFf);
    R(0) = gm_u32(R(31) + 1456);
    R(8) = 0x80430000u;
    { uint32_t ea_ = LBU_RO_2BA0; FU(2) = ld64(base, ea_); }
    R(4) = R(31);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 44, R(0));
    LFS(3, LBU_RO_2B88);
    R(3) = R(31) + 1360;
    { uint32_t ea_ = sp + 40; FU(0) = ld64(base, ea_); }
    R(7) = R(31) + 220;
    LFS(4, LBU_RO_2B8C);
    R(6) = 1;
    FS(0, F(0) - F(2));
    LFS(5, LBU_RO_2B90);
    FS(0, F(0) * F(1));
    LFS(1, LBU_RO_2B84);
    FU(2) = FU(1);
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 52);
    gm_set_u16(R(31) + AC_ANGLE_Z, R(0));
    R(5) = (uint32_t)(int16_t)R(0);
    R(0) = gm_u8(D_80429D28);
    gm_set_u8(R(31) + 1434, R(0));
    BL(0x80A5B28Cu, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    R(3) = R(31) + 1360;
    BL(0x80A5B294u, addToList__13BasicColliderFv_800DAE80);
    R(3) = 1;
}

/* 0x80A5B2B0: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap */
static void lbu_fB2B0(GM_CTX) {
    I2_FN(0x80A5B2B0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80A5B2E4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = 0x80B00000u;
    R(3) = gm_u32(D_8042A038);
    NV_R(31, 0x80B00000u);
    R(5) = LBU_DATA_8E8C;
    R(4) = LBU_DATA_8EA4;
    R(3) = R(3) + 4;
    BL(0x80A5B304u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(4) = LBU_DATA_8EA4;
    BL(0x80A5B314u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1348;
    R(4) = sp + 8;
    R(5) = R(30) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A5B334u, hle_fn_8016A3A0);
    R(3) = R(30) + 1348;
    BL(0x80A5B33Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1316;
    BL(0x80A5B344u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A5B360: execute (vtable + 0x20) */
static void lbu_execute(GM_CTX) {
    I2_FN(0x80A5B360u);
    gptr sp = gm_frame_sp;
    R(5) = sp + 8;
    NV_R(31, R(3));
    R(4) = gm_u16(R(3) + 1460);
    R(0) = gm_u16(R(3) + 1462);
    R(0) = R(4) + R(0);
    gm_set_u16(R(3) + 1460, R(0));
    gm_set_u16(sp + 8, R(0));
    { uint32_t ea_ = R(5) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    R(3) = 0x80AD0000u;
    LFS(0, LBU_RO_2B80);
    FS(1, F(0) * F(1));
    BL(0x80A5B3A0u, hle_SinFIdx__Q24nw4r4mathFf);
    R(4) = gm_u32(R(31) + 1456);
    R(0) = 0x43300000u;
    gm_set_u32(sp + 16, R(0));
    R(3) = 0x80AD0000u;
    R(0) = R(4) ^ 0x80000000u;
    { uint32_t ea_ = LBU_RO_2BA0; FU(2) = ld64(base, ea_); }
    gm_set_u32(sp + 20, R(0));
    R(3) = R(31) + 1360;
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    FS(0, F(0) - F(2));
    FS(0, F(0) * F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 28);
    gm_set_u16(R(31) + AC_ANGLE_Z, R(0));
    gm_set_u16(R(31) + 1424, R(0));
    R(12) = gm_u32(R(31) + 1360);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A5B3F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80A5B3FCu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
}

/* 0x80A5B420: draw (vtable + 0x2C) */
static void lbu_draw(GM_CTX) {
    I2_FN(0x80A5B420u);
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
    BL(0x80A5B474u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80A5B488u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(R(31) + AC_ANGLE_Y);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A5B49Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(R(31) + AC_ANGLE_X);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A5B4B0u, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(R(31) + AC_ANGLE_Z);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A5B4C4u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80A5B4D0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 220;
    BL(0x80A5B4DCu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80A5B4E8u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A5B4FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A5B520: doDelete (vtable + 0x14) */
static void lbu_doDelete(GM_CTX) {
    I2_FN(0x80A5B520u);
    NV_R(31, R(3));
    R(3) = R(3) + 1360;
    BL(0x80A5B53Cu, fn_800DAED0);
    BL(0x80A5B540u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 1336);
    cr_cmp_u(ctx, 0, R(0), R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A5B560u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80A5B580: deleteReady (vtable + 0x38) */
static void lbu_deleteReady(GM_CTX) {
}

/* 0x80A5B590: dtor (vtable + 0x48) */
static void lbu_dtor(GM_CTX) {
    I2_FN(0x80A5B590u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x550u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A5B5C4u, __dt__13BasicColliderFv_800DAE00);
        }
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x80A5B5D0u, hle_fn_8016A340);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80A5B5DCu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80A5B5E8u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A5B5F8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* ================================================================== daEnLiftHammerBros_c (lhb, linked 0x80A5B620-0x80A5C70F) */

/* 0x80A5B620: the profile's build (EN_LIFT_HAMMERBROS): new daEnLiftHammerBros_c, its constructor inlined */
static void lhb_build(GM_CTX) {
    I2_FN(0x80A5B620u);
    R(3) = 2136;
    BL(0x80A5B640u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A5B650u, hle___ct__5dEn_cFv);
        R(4) = 0x80300000u;
        R(3) = R(30) + 1316;
        R(4) = D_80302414;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80A5B664u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80A5B674u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1412);
        R(3) = R(29);
        BL(0x80A5B680u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = 0x80AD0000u;
        R(4) = 0x80330000u;
        R(3) = LHB_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(3));
        R(4) = D_803295D8;
        gm_set_u32(R(30) + 1468, R(31));
        R(3) = R(30) + 1484;
        gm_set_u32(R(30) + 1472, R(4));
        gm_set_u32(R(30) + 1476, R(31));
        gm_set_u32(R(30) + 1480, R(31));
        BL(0x80A5B6ACu, hle___ct__12mAllocator_cFv);
        R(3) = 0x80330000u;
        R(4) = 0x80300000u;
        R(3) = D_80329548;
        gm_set_u32(R(30) + 1472, R(3));
        NV_R(29, R(30) + 1828);
        R(4) = D_80302738;
        gm_set_u32(R(30) + 1512, R(31));
        R(3) = R(29);
        gm_set_u16(R(30) + 1796, R(31));
        gm_set_u16(R(30) + 1798, R(31));
        gm_set_u32(R(30) + 1816, R(31));
        gm_set_u32(R(30) + 1820, R(4));
        gm_set_u32(R(30) + 1824, R(30));
        BL(0x80A5B6E4u, hle___ct__Q23EGG6EffectFv);
        R(4) = 0x80330000u;
        R(3) = 0x80B00000u;
        R(4) = D_80329958;
        gm_set_u32(R(29) + 0, R(4));
        R(3) = LHB_VTABLE;
        R(0) = 3;
        gm_set_u32(R(29) + 276, R(31));
        gm_set_u32(R(29) + 280, R(31));
        gm_set_u8(R(29) + 284, R(31));
        gm_set_u8(R(29) + 285, R(31));
        gm_set_u32(R(29) + 288, R(31));
        gm_set_u32(R(29) + 292, R(31));
        gm_set_u32(R(30) + FB_VTABLE, R(3));
        gm_set_u32(R(30) + 2124, R(31));
        gm_set_u32(R(30) + 2132, R(0));
    }
    R(3) = R(30);
}

/* 0x80A5B740: (by use) calls rndInt */
static void lhb_fB740(GM_CTX) {
    I2_FN(0x80A5B740u);
    int skip_80A5B7B0 = 0;
    int skip_80A5B7B8 = 0;
    int skip_80A5B7DC = 0;
    int skip_80A5B7E4 = 0;
    R(5) = 0;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 2132);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (CR_BIT(ctx, 1)) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 2132, R(0));
    }
    R(0) = gm_u32(R(3) + 2128);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u32(R(3) + 2128, R(0));
        R(5) = 0;
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(3) + 2132);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 1)) skip_80A5B7B0 = 1;
            if (!skip_80A5B7B0) {
                R(3) = 1;
                skip_80A5B7B8 = 1;
            }
        }
        if (!skip_80A5B7B0 && !skip_80A5B7B8) {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
            if (CR_BIT(ctx, 2)) skip_80A5B7DC = 1;
            if (!skip_80A5B7DC) {
                skip_80A5B7E4 = 1;
            }
        }
        if (!skip_80A5B7B8 && !skip_80A5B7DC && !skip_80A5B7E4) {
            R(3) = 2;
            BL(0x80A5B7B8u, rndInt__8dGameComFUl_800B2EE0);
        }
        if (!skip_80A5B7DC && !skip_80A5B7E4) {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            R(5) = R(3);
            if (!CR_BIT(ctx, 2)) {
                R(0) = 0;
                gm_set_u32(R(31) + 2128, R(0));
                skip_80A5B7E4 = 1;
            }
            if (!skip_80A5B7E4) {
                R(0) = 2;
                gm_set_u32(R(31) + 2128, R(0));
                skip_80A5B7E4 = 1;
            }
        }
        if (!skip_80A5B7E4) {
            R(5) = 1;
            gm_set_u32(R(3) + 2128, R(5));
        }
    }
    R(3) = R(5);
}

/* 0x80A5B800: vf2D4 (vtable + 0x2D4) (past dEn_c's slots: the class's own) */
static void lhb_vf2D4(GM_CTX) {
    R(4) = 0x80430000u;
    R(5) = 0x80AD0000u;
    R(4) = gm_u32(D_80429E00);
    R(5) = LHB_RO_2BA8;
    LFS(0, LHB_RO_2BB0);
    LFS(2, R(4) + 60);
    LFS(3, R(4) + 68);
    FS(0, F(2) - F(0));
    LFS(1, R(3) + AC_POS_Y);
    FS(6, F(2) - F(3));
    LFS(4, R(4) + 56);
    LFS(5, R(4) + 64);
    LFS(3, LHB_RO_2BAC);
    LFS(2, R(3) + 796);
    cr_fcmp(ctx, 0, F(1), F(0));
    FS(5, F(4) + F(5));
    LFS(7, R(3) + 792);
    FS(2, F(3) * F(2));
    if (CR_BIT(ctx, 1)) {
        R(3) = 0;
        return;
    }
    LFS(0, LHB_RO_2BB4);
    FS(1, F(1) + F(2));
    FS(0, F(6) - F(0));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = 0;
        return;
    }
    LFS(1, R(3) + AC_POS_X);
    FS(0, F(1) + F(7));
    cr_fcmp(ctx, 0, F(0), F(4));
    if (CR_BIT(ctx, 0)) {
        R(3) = 0;
        return;
    }
    FS(0, F(1) - F(7));
    cr_fcmp(ctx, 0, F(0), F(5));
    R(0) = ctx->cr;
    R(0) = rotl32(R(0), 2) & 0x1u;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80A5B8B0: vf2D0 (vtable + 0x2D0) (past dEn_c's slots: the class's own) */
static void lhb_vf2D0(GM_CTX) {
    R(0) = gm_u8(R(3) + 1812);
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = LHB_RO_2BB8;
    LFS(0, LHB_RO_2BC0);
    LFS(1, R(5) + R(0));
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x80A5B8E0: vf300 (vtable + 0x300) (past dEn_c's slots: the class's own) */
static void lhb_vf300(GM_CTX) {
    R(4) = gm_u32(R(3) + 2124);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (CR_BIT(ctx, 1)) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 2124, R(0));
    }
    R(3) = gm_u32(R(3) + 2124);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80A5B910: vf2F4 (vtable + 0x2F4) (past dEn_c's slots: the class's own) */
static void lhb_vf2F4(GM_CTX) {
    I2_FN(0x80A5B910u);
    NV_R(31, R(3));
    R(3) = 4;
    BL(0x80A5B92Cu, rndInt__8dGameComFUl_800B2EE0);
    R(4) = 0x80AD0000u;
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(4) = LHB_RO_2BC8;
    R(0) = gm_u32(R(4) + R(0));
    gm_set_u32(R(31) + 1760, R(0));
}

/* 0x80A5B960: vf2E4 (vtable + 0x2E4) (past dEn_c's slots: the class's own) */
static void lhb_vf2E4(GM_CTX) {
    R(0) = gm_u32(R(3) + 1780);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) return;
    R(4) = gm_u32(R(3) + 1764);
    R(0) = R(4) + 1;
    R(0) = R(0) & 0x3Fu;
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 1764, R(0));
    if (!CR_BIT(ctx, 2)) return;
    LFS(0, R(3) + AC_SPEED_X);
    R(0) = gm_u8(R(3) + 1812);
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    R(0) = R(0) ^ 0x1u;
    gm_set_u8(R(3) + 1812, R(0));
    STFS(R(3) + AC_SPEED_X, 0);
}

/* 0x80A5B9A0: vf2F8 (vtable + 0x2F8) (past dEn_c's slots: the class's own) */
static void lhb_vf2F8(GM_CTX) {
    I2_FN(0x80A5B9A0u);
    NV_R(31, LHB_RO_2BA8);
    NV_R(30, R(3));
    LFS(31, LHB_RO_2BC0);
    BL(0x80A5B9D0u, hle_fn_3_B8C60);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(31, R(3) + 4996);
    }
    R(3) = R(30);
    BL(0x80A5B9E4u, hle_fn_3_B8970);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(4) = LHB_RO_2BD8;
    LFS(0, R(4) + R(0));
    R(3) = LHB_RO_2BE0;
    R(0) = gm_u32(R(3) + R(0));
    STFS(R(30) + AC_SPEED_X, 31);
    STFS(R(30) + AC_SPEED_Y, 0);
    gm_set_u32(R(30) + 2124, R(0));
}

/* 0x80A5BA30: (by use) calls getRide */
static void lhb_fBA30(GM_CTX) {
    I2_FN(0x80A5BA30u);
    R(3) = R(3) + 732;
    BL(0x80A5BA44u, getRide__5dRc_cCFv_800D9900);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        R(3) = gm_u32(R(3) + 4);
    }
}

/* 0x80A5BA70: vf2E8 (vtable + 0x2E8) (past dEn_c's slots: the class's own) */
static void lhb_vf2E8(GM_CTX) {
    I2_FN(0x80A5BA70u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x80A5BA90u, hle_fn_3_B8E50);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30) + 1516;
        R(4) = sp + 16;
        BL(0x80A5BAA8u, hle_fn_8016F130);
        R(3) = R(30);
        NV_R(29, (uint32_t)gm_s16(R(31) + AC_ANGLE_Z));
        NV_R(30, (uint32_t)gm_s16(R(31) + AC_ANGLE_Y));
        BL(0x80A5BAB8u, hle_fn_3_B8D40);
        LFS(0, sp + 16);
        STFS(R(31) + AC_POS_X, 0);
        LFS(0, sp + 20);
        STFS(R(31) + AC_POS_Y, 0);
        LFS(0, sp + 24);
        STFS(R(31) + AC_POS_Z, 0);
        gm_set_u16(R(31) + AC_ANGLE_X, R(3));
        gm_set_u16(R(31) + AC_ANGLE_Y, R(30));
        gm_set_u16(sp + 8, R(3));
        gm_set_u16(sp + 10, R(30));
        gm_set_u16(sp + 12, R(29));
        gm_set_u16(R(31) + AC_ANGLE_Z, R(29));
    }
}

/* 0x80A5BB10: (by use) calls fn_8016F130, fn_801611C0 */
static void lhb_fBB10(GM_CTX) {
    I2_FN(0x80A5BB10u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 20;
    NV_R(31, R(3));
    R(3) = R(3) + 1516;
    BL(0x80A5BB30u, hle_fn_8016F130);
    R(3) = R(31) + 1564;
    R(4) = sp + 8;
    BL(0x80A5BB3Cu, hle_fn_8016F130);
    LFS(3, sp + 24);
    LFS(1, sp + 12);
    LFS(2, sp + 20);
    LFS(0, sp + 8);
    FS(1, F(3) - F(1));
    FS(2, F(2) - F(0));
    BL(0x80A5BB58u, hle_fn_801611C0);
    R(0) = R(3) - 32768;
    R(3) = (uint32_t)(int16_t)R(0);
}

/* 0x80A5BB80: eatIn (vtable + 0x80) (dEn_c's slot: eatIn) */
static void lhb_eatIn(GM_CTX) {
    I2_FN(0x80A5BB80u);
    NV_R(31, R(3));
    BL(0x80A5BB98u, hle_eatIn__5dEn_cFv);
    R(3) = R(31);
    BL(0x80A5BBA0u, hle_fn_3_B8E50);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A5BBACu, hle_Delete__7fBase_cFv);
        R(0) = 0;
        gm_set_u32(R(31) + 1816, R(0));
    }
}

/* 0x80A5BBD0: vf2F0 (vtable + 0x2F0) (past dEn_c's slots: the class's own) */
static void lhb_vf2F0(GM_CTX) {
    I2_FN(0x80A5BBD0u);
    NV_R(31, R(3));
    BL(0x80A5BBE8u, hle_fn_3_B8E50);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u32(R(3) + 1056, R(0));
        R(0) = 0;
        gm_set_u32(R(31) + 1816, R(0));
    }
}

/* 0x80A5BC20: (by use) calls search */
static void lhb_fBC20(GM_CTX) {
    I2_FN(0x80A5BC20u);
    R(3) = gm_u32(R(3) + 1816);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A5BC3Cu, hle_search__7fBase_cFUi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(3) + 1056);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                return;
            }
        }
    }
    R(3) = 0;
}

/* 0x80A5BC70: vf2EC (vtable + 0x2EC) (past dEn_c's slots: the class's own) */
static void lhb_vf2EC(GM_CTX) {
    I2_FN(0x80A5BC70u);
    NV_R(31, R(3));
    BL(0x80A5BC88u, hle_fn_3_B8EF0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 0);
        gm_set_u32(R(31) + 1816, R(0));
        R(4) = gm_u32(R(31) + 0);
        R(0) = gm_u32(R(3) + 1104);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            gm_set_u32(R(3) + 1104, R(4));
        }
    }
}

/* 0x80A5BCC0: (by use) calls fn_8016F130, create */
static void lhb_fBCC0(GM_CTX) {
    I2_FN(0x80A5BCC0u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(31, R(3));
    R(3) = R(3) + 1516;
    BL(0x80A5BCE0u, hle_fn_8016F130);
    R(0) = gm_u8(R(31) + 840);
    R(5) = sp + 8;
    R(3) = 115;
    R(6) = 0;
    R(4) = R(0) | 0x10u;
    R(7) = 0;
    BL(0x80A5BCFCu, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
}

/* 0x80A5BD10: initializeState_JumpSt (daEnLiftHammerBros_c::StateID_JumpSt: a virtual state, its PTMF the vtable slot + 0x298) */
static void lhb_initializeState_JumpSt(GM_CTX) {
    I2_FN(0x80A5BD10u);
    gptr sp = gm_frame_sp;
    R(4) = LHB_DATA_9148;
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x80A5BD38u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80A5BD50u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80AD0000u);
    R(3) = R(30) + 1348;
    LFS(1, LHB_RO_2BC0);
    R(4) = R(30) + 1412;
    BL(0x80A5BD64u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80AD0000u;
    R(3) = R(30) + 1412;
    LFS(1, LHB_RO_2BE8);
    BL(0x80A5BD74u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(0, LHB_RO_2BC0);
    STFS(R(30) + AC_SPEED_X, 0);
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
}

/* 0x80A5BDA0: finalizeState_JumpSt (daEnLiftHammerBros_c::StateID_JumpSt: a virtual state, its PTMF the vtable slot + 0x2A0) */
static void lhb_finalizeState_JumpSt(GM_CTX) {
}

/* 0x80A5BDB0: executeState_JumpSt (daEnLiftHammerBros_c::StateID_JumpSt: a virtual state, its PTMF the vtable slot + 0x29C) */
static void lhb_executeState_JumpSt(GM_CTX) {
    I2_FN(0x80A5BDB0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A5BDD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A5BDE0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A5BDE8u, hle_doSpriteMovement);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 768);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A5BDFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31) + 492;
        BL(0x80A5BE0Cu, checkFootEnm__5dBc_cFv_80072BC0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = 0x80AD0000u;
            LFS(0, LHB_RO_2BC0);
            STFS(R(31) + AC_SPEED_Y, 0);
        }
        R(3) = R(31) + 492;
        R(4) = 0;
        BL(0x80A5BE2Cu, checkWall__5dBc_cFPf_8006FA40);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(2, R(31) + 184);
            LFS(1, R(31) + 188);
            LFS(0, R(31) + 192);
            STFS(R(31) + AC_POS_X, 2);
            STFS(R(31) + AC_POS_Y, 1);
            STFS(R(31) + AC_POS_Z, 0);
        }
    }
    R(3) = R(31) + 1412;
    BL(0x80A5BE54u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = LHB_BSS_8470;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A5BE78u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(3) = R(31) + 1412;
        BL(0x80A5BE84u, hle_getCurrentFrame__Q23m3d6banm_cFv);
        R(3) = 0x80AD0000u;
        LFS(0, LHB_RO_2BEC);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 760);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A5BEA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A5BEC0: initializeState_Jump (daEnLiftHammerBros_c::StateID_Jump: a virtual state, its PTMF the vtable slot + 0x2A4) */
static void lhb_initializeState_Jump(GM_CTX) {
    I2_FN(0x80A5BEC0u);
    gptr sp = gm_frame_sp;
    R(4) = LHB_DATA_9150;
    NV_R(31, R(3));
    R(3) = R(3) + 1344;
    BL(0x80A5BEE4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1412;
    R(4) = R(31) + 1348;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80A5BEFCu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80AD0000u;
    R(3) = R(31) + 1348;
    LFS(1, LHB_RO_2BC0);
    R(4) = R(31) + 1412;
    BL(0x80A5BF10u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80AD0000u;
    R(3) = R(31) + 1412;
    LFS(1, LHB_RO_2BE8);
    BL(0x80A5BF20u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x80A5BF40: finalizeState_Jump (daEnLiftHammerBros_c::StateID_Jump: a virtual state, its PTMF the vtable slot + 0x2AC) */
static void lhb_finalizeState_Jump(GM_CTX) {
}

/* 0x80A5BF50: executeState_Jump (daEnLiftHammerBros_c::StateID_Jump: a virtual state, its PTMF the vtable slot + 0x2A8) */
static void lhb_executeState_Jump(GM_CTX) {
    I2_FN(0x80A5BF50u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A5BF78u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A5BF80u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A5BF88u, hle_doSpriteMovement);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 768);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A5BF9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31) + 492;
        R(4) = 0;
        BL(0x80A5BFB0u, checkWall__5dBc_cFPf_8006FA40);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(2, R(31) + 184);
            LFS(1, R(31) + 188);
            LFS(0, R(31) + 192);
            STFS(R(31) + AC_POS_X, 2);
            STFS(R(31) + AC_POS_Y, 1);
            STFS(R(31) + AC_POS_Z, 0);
        }
        R(3) = R(31) + 492;
        BL(0x80A5BFD8u, checkFootEnm__5dBc_cFv_80072BC0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(6) = 0x80AD0000u;
            R(4) = 0x80AD0000u;
            LFS(0, LHB_RO_2BF4);
            R(3) = 0x80B00000u;
            LFS(1, LHB_RO_2BF0);
            R(3) = LHB_DATA_9158;
            LFS(3, R(31) + AC_POS_Y);
            R(5) = sp + 20;
            LFS(2, R(31) + AC_POS_X);
            R(7) = sp + 8;
            STFS(sp + 20, 2);
            R(4) = 0;
            R(6) = 0;
            STFS(sp + 24, 3);
            STFS(sp + 28, 1);
            STFS(sp + 8, 0);
            STFS(sp + 12, 0);
            STFS(sp + 16, 0);
            BL(0x80A5C02Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = LHB_BSS_84B0;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A5C048u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A5C060: initializeState_JumpEd (daEnLiftHammerBros_c::StateID_JumpEd: a virtual state, its PTMF the vtable slot + 0x2B0) */
static void lhb_initializeState_JumpEd(GM_CTX) {
    I2_FN(0x80A5C060u);
    gptr sp = gm_frame_sp;
    R(4) = LHB_DATA_9170;
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x80A5C088u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80A5C0A0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80AD0000u);
    R(3) = R(30) + 1348;
    LFS(1, LHB_RO_2BC0);
    R(4) = R(30) + 1412;
    BL(0x80A5C0B4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80AD0000u;
    R(3) = R(30) + 1412;
    LFS(1, LHB_RO_2BF8);
    BL(0x80A5C0C4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(0, LHB_RO_2BC0);
    STFS(R(30) + AC_SPEED_X, 0);
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
}

/* 0x80A5C0F0: finalizeState_JumpEd (daEnLiftHammerBros_c::StateID_JumpEd: a virtual state, its PTMF the vtable slot + 0x2B8) */
static void lhb_finalizeState_JumpEd(GM_CTX) {
}

/* 0x80A5C100: executeState_JumpEd (daEnLiftHammerBros_c::StateID_JumpEd: a virtual state, its PTMF the vtable slot + 0x2B4) */
static void lhb_executeState_JumpEd(GM_CTX) {
    I2_FN(0x80A5C100u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A5C128u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A5C130u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A5C138u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80A5C140u, checkFootEnm__5dBc_cFv_80072BC0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(0, LHB_RO_2BC0);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = R(31) + 1412;
    BL(0x80A5C15Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 756);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A5C178u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80350000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_80352BB4;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A5C194u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A5C1B0: vf2CC (vtable + 0x2CC) (past dEn_c's slots: the class's own) */
static void lhb_vf2CC(GM_CTX) {
    R(3) = 0x80AD0000u;
    LFS(1, LHB_RO_2BFC);
}

/* 0x80A5C1C0: vf2FC (vtable + 0x2FC) (past dEn_c's slots: the class's own) */
static void lhb_vf2FC(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = LHB_BSS_8430;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A5C1E0: vf314 (vtable + 0x314) (past dEn_c's slots: the class's own) */
static void lhb_vf314(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 2128, R(0));
}

/* 0x80A5C1F0: vf304 (vtable + 0x304) (past dEn_c's slots: the class's own) */
static void lhb_vf304(GM_CTX) {
    R(0) = gm_u32(R(3) + 1780);
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80A5C200: vf2E0 (vtable + 0x2E0) (past dEn_c's slots: the class's own) */
static void lhb_vf2E0(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, LHB_RO_2BC0);
    STFS(R(3) + 0, 0);
    STFS(R(3) + 4, 0);
    STFS(R(3) + 8, 0);
}

/* 0x80A5C220: vf2DC (vtable + 0x2DC) (past dEn_c's slots: the class's own) */
static void lhb_vf2DC(GM_CTX) {
    R(0) = 40;
    gm_set_u32(R(3) + 1756, R(0));
}

/* 0x80A5C230: vf2D8 (vtable + 0x2D8) (past dEn_c's slots: the class's own) */
static void lhb_vf2D8(GM_CTX) {
    R(3) = 0;
}

/* 0x80A5C240: dtor (vtable + 0x48) */
static void lhb_dtor(GM_CTX) {
    I2_FN(0x80A5C240u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(3); R(31) = a_ + 0x724u; ctx->xer_ca = R(31) < a_; }
            CR0(ctx, R(31));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0x80330000u;
                R(3) = R(31);
                R(4) = D_80329958;
                gm_set_u32(R(31) + 0, R(4));
                BL(0x80A5C288u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
                cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(31);
                    R(4) = 0;
                    BL(0x80A5C29Cu, hle___dt__Q23EGG6EffectFv);
                }
            }
            R(3) = R(29) + 1472;
            R(4) = -1;
            BL(0x80A5C2A8u, hle___dt__Q23m3d11anmTexPat_cFv);
            { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80A5C2B8u, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(29) + 1348;
            R(4) = -1;
            BL(0x80A5C2C4u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(29) + 1316;
            R(4) = -1;
            BL(0x80A5C2D0u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(29);
            R(4) = 0;
            BL(0x80A5C2DCu, hle___dt__5dEn_cFv);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80A5C2ECu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80A5C310: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, lifthammerbros_static_init_5c310: static initialiser of daEnLiftHammerBros_c: its state objects JumpSt 0x80B18430, Jump 0x80B18470, JumpEd 0x80B184B0, each named (0x80AF953C..) and registered for destruction) */
static void lhb_staticInit(GM_CTX) {
    I2_FN(0x80A5C310u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B00000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, LHB_PROFILE);
    R(3) = LHB_PTMF + 4;
    NV_R(27, gm_u32(LHB_PTMF + 4));
    R(6) = LHB_PTMF + 16;
    R(5) = LHB_PTMF + 28;
    R(12) = gm_u32(LHB_PTMF + 8);
    NV_R(28, LHB_BSS_8420);
    R(11) = gm_u32(LHB_PTMF + 12);
    R(4) = LHB_STR_JUMPST;
    R(10) = gm_u32(LHB_PTMF + 16);
    R(3) = LHB_BSS_8430;
    R(9) = gm_u32(LHB_PTMF + 20);
    R(8) = gm_u32(LHB_PTMF + 24);
    R(7) = gm_u32(LHB_PTMF + 28);
    R(6) = gm_u32(LHB_PTMF + 32);
    R(0) = gm_u32(LHB_PTMF + 36);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A5C394u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B00000u);
    R(3) = LHB_BSS_8430;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, LHB_DATA_95B0);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x80A60000u);
    R(11) = gm_u32(sp + 112);
    R(4) = D_80A5C590;
    R(10) = gm_u32(sp + 92);
    R(5) = LHB_BSS_8420;
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(LHB_BSS_8430, R(30));
    gm_set_u32(LHB_BSS_843C, R(27));
    gm_set_u32(LHB_BSS_8440, R(12));
    gm_set_u32(LHB_BSS_8444, R(11));
    gm_set_u32(LHB_BSS_8448, R(10));
    gm_set_u32(LHB_BSS_844C, R(9));
    gm_set_u32(LHB_BSS_8450, R(8));
    gm_set_u32(LHB_BSS_8454, R(7));
    gm_set_u32(LHB_BSS_8458, R(6));
    gm_set_u32(LHB_BSS_845C, R(0));
    BL(0x80A5C3FCu, __register_global_object_809A2E40);
    R(3) = LHB_PTMF + 40;
    R(6) = LHB_PTMF + 52;
    R(5) = LHB_PTMF + 64;
    NV_R(27, gm_u32(LHB_PTMF + 40));
    R(12) = gm_u32(LHB_PTMF + 44);
    R(4) = LHB_STR_JUMP;
    R(11) = gm_u32(LHB_PTMF + 48);
    R(3) = LHB_BSS_8470;
    R(10) = gm_u32(LHB_PTMF + 52);
    R(9) = gm_u32(LHB_PTMF + 56);
    R(8) = gm_u32(LHB_PTMF + 60);
    R(7) = gm_u32(LHB_PTMF + 64);
    R(6) = gm_u32(LHB_PTMF + 68);
    R(0) = gm_u32(LHB_PTMF + 72);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A5C45Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = LHB_BSS_8470;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80A5C590;
    R(11) = gm_u32(sp + 76);
    R(5) = LHB_BSS_8460;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(LHB_BSS_8470, R(30));
    gm_set_u32(LHB_BSS_847C, R(27));
    gm_set_u32(LHB_BSS_8480, R(12));
    gm_set_u32(LHB_BSS_8484, R(11));
    gm_set_u32(LHB_BSS_8488, R(10));
    gm_set_u32(LHB_BSS_848C, R(9));
    gm_set_u32(LHB_BSS_8490, R(8));
    gm_set_u32(LHB_BSS_8494, R(7));
    gm_set_u32(LHB_BSS_8498, R(6));
    gm_set_u32(LHB_BSS_849C, R(0));
    BL(0x80A5C4B8u, __register_global_object_809A2E40);
    R(3) = LHB_PTMF + 76;
    R(6) = LHB_PTMF + 88;
    R(5) = LHB_PTMF + 100;
    NV_R(27, gm_u32(LHB_PTMF + 76));
    R(12) = gm_u32(LHB_PTMF + 80);
    R(4) = LHB_STR_JUMPED;
    R(11) = gm_u32(LHB_PTMF + 84);
    R(3) = LHB_BSS_84B0;
    R(10) = gm_u32(LHB_PTMF + 88);
    R(9) = gm_u32(LHB_PTMF + 92);
    R(8) = gm_u32(LHB_PTMF + 96);
    R(7) = gm_u32(LHB_PTMF + 100);
    R(6) = gm_u32(LHB_PTMF + 104);
    R(0) = gm_u32(LHB_DATA_9538);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A5C518u, hle___ct__12dStateBase_cFPCc);
    R(3) = LHB_BSS_84B0;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = D_80A5C590;
    R(10) = gm_u32(sp + 20);
    R(5) = LHB_BSS_84A0;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(LHB_BSS_84B0, R(30));
    gm_set_u32(LHB_BSS_84BC, R(29));
    gm_set_u32(LHB_BSS_84C0, R(12));
    gm_set_u32(LHB_BSS_84C4, R(11));
    gm_set_u32(LHB_BSS_84C8, R(10));
    gm_set_u32(LHB_BSS_84CC, R(9));
    gm_set_u32(LHB_BSS_84D0, R(8));
    gm_set_u32(LHB_BSS_84D4, R(7));
    gm_set_u32(LHB_BSS_84D8, R(6));
    gm_set_u32(LHB_BSS_84DC, R(0));
    BL(0x80A5C574u, __register_global_object_809A2E40);
    R(11) = sp + 144;
}

/* ================================================================== daEnLiftRemoconTrpln_c (lrt, linked 0x80A5C710-0x80A5CF3F) */

/* 0x80A5C710: the profile's build (EN_LIFT_REMOCON_TRPLN): new daEnLiftRemoconTrpln_c, its constructor inlined */
static void lrt_build(GM_CTX) {
    I2_FN(0x80A5C710u);
    R(3) = 1352;
    BL(0x80A5C730u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A5C740u, hle___ct__13dStageActor_cFv);
        R(4) = 0x80B00000u;
        R(3) = R(30) + 916;
        R(4) = LRT_VTABLE;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80A5C754u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 944, R(31));
        R(3) = R(30) + 948;
        BL(0x80A5C764u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1012);
        R(3) = R(29);
        BL(0x80A5C770u, hle___ct__Q23m3d6fanm_cFv);
        R(4) = 0x80AD0000u;
        R(3) = 0x80330000u;
        R(4) = LRT_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(4));
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 1068, R(3));
        R(3) = R(30) + 1080;
        gm_set_u32(R(30) + 1072, R(31));
        gm_set_u32(R(30) + 1076, R(31));
        BL(0x80A5C798u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(30) + 1068, R(3));
        R(3) = R(30) + 1112;
        gm_set_u32(R(30) + 1108, R(31));
        BL(0x80A5C7B0u, hle___ct__9dBg_ctr_cFv);
    }
    R(3) = R(30);
}

/* 0x80A5C7D0: create (vtable + 0x8) */
static void lrt_create(GM_CTX) {
    I2_FN(0x80A5C7D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, LRT_RO_2C00);
    LFS(0, LRT_RO_2C30);
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 4);
    STFS(R(3) + AC_POS_Z, 0);
    R(0) = rotl32(R(0), 20) & 0x1u;
    R(4) = (uint32_t)((int32_t)R(0) * 12);
    R(0) = LRT_RO_2C00;
    NV_R(30, R(0) + R(4));
    R(4) = R(30);
    BL(0x80A5C818u, hle_fn_3_B9B20);
    LFS(3, R(30) + 8);
    LFS(6, LRT_RO_2C34);
    R(0) = gm_u32(R(29) + 4);
    LFS(4, LRT_RO_2C30);
    FS(7, F(6) * F(3));
    LFS(2, LRT_RO_2C44);
    R(3) = rotl32(R(0), 24) & 0xFu;
    CR0(ctx, R(3));
    LFS(5, LRT_RO_2C38);
    LFS(1, LRT_RO_2C3C);
    LFS(0, LRT_RO_2C40);
    STFS(R(29) + 800, 5);
    STFS(R(29) + 804, 4);
    STFS(R(29) + 792, 1);
    STFS(R(29) + 796, 0);
    STFS(R(29) + 208, 7);
    STFS(R(29) + 212, 4);
    STFS(R(29) + 216, 4);
    STFS(R(29) + AC_SCALE_X, 2);
    STFS(R(29) + AC_SCALE_Y, 2);
    STFS(R(29) + AC_SCALE_Z, 2);
    if (CR_BIT(ctx, 2)) {
        STFS(R(29) + 1340, 6);
    } else {
        R(0) = 0x43300000u;
        gm_set_u32(sp + 12, R(3));
        { uint32_t ea_ = LRT_RO_2C50; FU(1) = ld64(base, ea_); }
        gm_set_u32(sp + 8, R(0));
        { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(1));
        FS(0, F(2) / F(0));
        STFS(R(29) + 1340, 0);
    }
    LFS(1, LRT_RO_2C30);
    R(4) = R(29);
    LFS(2, LRT_RO_2C48);
    R(3) = R(29) + 1112;
    LFS(4, LRT_RO_2C4C);
    R(5) = 0;
    R(6) = 0;
    R(7) = 0;
    R(8) = 3;
    R(9) = 0;
    R(10) = 0;
    BL(0x80A5C8C4u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    R(3) = R(29) + 1112;
    BL(0x80A5C8CCu, hle_entry__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x80A5C8F0: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. */
static void lrt_fC8F0(GM_CTX) {
    I2_FN(0x80A5C8F0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, R(4));
    R(4) = -1;
    NV_R(28, R(3));
    R(3) = R(3) + 916;
    R(5) = gm_u32(D_80377C48);
    BL(0x80A5C930u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = 0x80B00000u;
    R(3) = gm_u32(D_8042A038);
    R(4) = 0x80B00000u;
    R(5) = LRT_DATA_9634;
    R(4) = LRT_DATA_9650;
    R(3) = R(3) + 4;
    BL(0x80A5C950u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 944, R(3));
    R(3) = R(28) + 944;
    R(4) = gm_u32(R(29) + 0);
    BL(0x80A5C960u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 948;
    R(4) = sp + 8;
    R(5) = R(28) + 916;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A5C984u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 948;
    BL(0x80A5C98Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    NV_R(29, gm_u32(R(29) + 4));
    R(3) = R(28) + 944;
    gm_set_u32(R(28) + 1344, R(29));
    R(4) = R(29);
    BL(0x80A5C9A0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 28, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1012;
    R(4) = sp + 32;
    gm_set_u32(sp + 32, R(30));
    R(5) = sp + 28;
    R(6) = R(28) + 916;
    R(7) = 0;
    BL(0x80A5C9C4u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 24, R(31));
    R(3) = R(28) + 1012;
    R(4) = R(28) + 948;
    R(5) = sp + 24;
    R(6) = 1;
    BL(0x80A5C9DCu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = R(29);
    R(3) = R(28) + 944;
    BL(0x80A5C9E8u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1068;
    R(4) = sp + 20;
    gm_set_u32(sp + 20, R(30));
    R(5) = sp + 16;
    R(6) = R(28) + 916;
    R(7) = 0;
    R(8) = 1;
    BL(0x80A5CA10u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    gm_set_u32(sp + 12, R(31));
    R(3) = R(28) + 1068;
    R(4) = R(28) + 948;
    R(5) = sp + 12;
    R(6) = 0;
    R(7) = 1;
    BL(0x80A5CA2Cu, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(3) = R(28) + 916;
    BL(0x80A5CA34u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A5CA60: execute (vtable + 0x20) */
static void lrt_execute(GM_CTX) {
    I2_FN(0x80A5CA60u);
    gptr sp = gm_frame_sp;
    NV_R(27, R(3));
    R(4) = 0;
    BL(0x80A5CA80u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 1;
    } else {
        R(0) = gm_u8(R(27) + 1348);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(27) + 1068);
            R(3) = R(27) + 1068;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A5CAB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(27) + 948);
            R(3) = R(27) + 948;
            R(12) = gm_u32(R(12) + 28);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A5CAC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = R(27);
        BL(0x80A5CACCu, hle_fn_3_B9EF0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(29, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80430000u;
            R(3) = sp + 16;
            NV_R(30, gm_u32(D_80429D60));
            R(4) = R(27) + 172;
            BL(0x80A5CAECu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(30);
            R(5) = sp + 16;
            R(4) = 665;
            R(6) = 0;
            BL(0x80A5CB00u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            NV_R(28, gm_u32(R(27) + 1344));
            R(3) = R(27) + 944;
            R(4) = R(28);
            BL(0x80A5CB10u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 12, R(3));
            R(3) = R(27) + 1012;
            R(4) = R(27) + 948;
            R(5) = sp + 12;
            R(6) = 1;
            BL(0x80A5CB28u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
            NV_R(30, 0x80AD0000u);
            R(3) = R(27) + 948;
            LFS(1, LRT_RO_2C30);
            R(4) = R(27) + 1012;
            BL(0x80A5CB3Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
            NV_R(31, 0x80AD0000u);
            R(3) = R(27) + 1012;
            LFS(1, LRT_RO_2C44);
            BL(0x80A5CB4Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
            R(4) = R(28);
            R(3) = R(27) + 944;
            BL(0x80A5CB58u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 8, R(3));
            R(3) = R(27) + 1068;
            R(4) = R(27) + 948;
            R(5) = sp + 8;
            R(6) = 0;
            R(7) = 1;
            BL(0x80A5CB74u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
            LFS(1, LRT_RO_2C30);
            R(3) = R(27) + 948;
            R(4) = R(27) + 1068;
            BL(0x80A5CB84u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
            LFS(1, LRT_RO_2C44);
            R(3) = R(27) + 1068;
            R(4) = 0;
            BL(0x80A5CB94u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
            R(0) = 1;
            gm_set_u8(R(27) + 1348, R(0));
        }
        NV_R(28, 0);
        for (;;) {
            R(0) = R(29) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(28);
                BL(0x80A5CBB0u, hle_getPlayer__9daPyMng_cFi);
                R(4) = R(3);
                R(3) = R(27);
                BL(0x80A5CBBCu, hle_fn_3_B9F90);
            }
            NV_R(28, R(28) + 1);
            NV_R(29, rotl32(R(29), 31) & 0x7FFFFFFFu);
            cr_cmp_u(ctx, 0, R(28), 0x4u);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        R(3) = R(27) + 1112;
        BL(0x80A5CBD4u, hle_calc__9dBg_ctr_cFv);
        R(3) = 1;
    }
    R(11) = sp + 48;
}

/* 0x80A5CBF0: draw (vtable + 0x2C) */
static void lrt_draw(GM_CTX) {
    I2_FN(0x80A5CBF0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = sp + 16;
    R(4) = R(31);
    BL(0x80A5CC10u, hle_Actor_GetVec3WithValuesAdded);
    R(0) = (uint32_t)gm_s16(R(31) + AC_ANGLE_X);
    R(3) = sp + 16;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    R(5) = 1;
    R(0) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Y);
    gm_set_u16(sp + 10, R(0));
    R(0) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Z);
    gm_set_u16(sp + 12, R(0));
    BL(0x80A5CC38u, hle_fn_80064AF0);
    LFS(1, sp + 16);
    R(3) = R(31) + 124;
    LFS(2, sp + 20);
    LFS(3, sp + 24);
    BL(0x80A5CC4Cu, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 948;
    R(4) = R(31) + 124;
    BL(0x80A5CC58u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 948;
    R(4) = R(31) + 220;
    BL(0x80A5CC64u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(12) = gm_u32(R(31) + 948);
    R(3) = R(31) + 948;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A5CC78u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A5CC90: doDelete (vtable + 0x14) */
static void lrt_doDelete(GM_CTX) {
    I2_FN(0x80A5CC90u);
    R(3) = R(3) + 1112;
    BL(0x80A5CCA4u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x80A5CCC0: (by use) 1 virtual / pointer call */
static void lrt_fCCC0(GM_CTX) {
    I2_FN(0x80A5CCC0u);
    NV_R(31, 1);
    NV_R(30, 0);
    NV_R(29, gm_u32(R(3) + 1124));
    for (;;) {                                  /* (entered at its test) */
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(3) = gm_u32(R(29) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(3) + 908);
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(3) + FB_VTABLE);
                R(12) = gm_u32(R(12) + 108);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A5CD10u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u8(R(3) + 0);
                R(0) = (uint32_t)(int8_t)R(0);
                cr_cmp_u(ctx, 0, R(0), 0x4u);
                if (CR_BIT(ctx, 0)) {
                    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
                    NV_R(30, R(30) | R(0));
                }
            }
        }
        NV_R(29, gm_u32(R(29) + 108));
    }
    R(3) = R(30);
}

/* 0x80A5CD60: (by use) calls fn_801611C0, CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf, cvtSndObjctPos, startSound; 1 virtual / pointer call */
static void lrt_fCD60(GM_CTX) {
    I2_FN(0x80A5CD60u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(30, LRT_RO_2C00);
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(3) + 1340);
        R(3) = LRT_RO_2C18;
        LFS(0, R(4) + AC_SPEED_X);
        NV_R(29, R(4));
        LFS(31, LRT_RO_2C28);
        FS(0, F(1) * F(0));
        LFS(2, LRT_RO_2C30);
        FU(1) = FU(31);
        FS(2, F(2) + F(0));
        BL(0x80A5CDC8u, hle_fn_801611C0);
        gm_set_u16(sp + 10, R(3));
        R(4) = sp + 10;
        NV_R(31, R(3));
        { uint32_t ea_ = R(4) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, LRT_RO_2C58);
        FS(1, F(0) * F(1));
        BL(0x80A5CDE4u, hle_CosFIdx__Q24nw4r4mathFf);
        gm_set_u16(sp + 8, R(31));
        R(3) = sp + 8;
        FS(30, F(31) * F(1));
        { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, LRT_RO_2C58);
        FS(1, F(0) * F(1));
        BL(0x80A5CE00u, hle_SinFIdx__Q24nw4r4mathFf);
        FS(2, F(31) * F(1));
        LFS(0, LRT_RO_2C34);
        R(4) = 0x80430000u;
        R(3) = sp + 16;
        NV_R(30, gm_u32(D_80429D60));
        R(4) = R(28) + 172;
        FS(1, F(31) - F(2));
        FS(0, F(0) * F(1));
        FS(31, F(2) + F(0));
        BL(0x80A5CE28u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(30);
        R(5) = sp + 16;
        R(4) = 1798;
        R(6) = 0;
        BL(0x80A5CE3Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        R(12) = gm_u32(R(29) + FB_VTABLE);
        FU(1) = FU(31);
        FU(2) = FU(30);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 1020);
        R(4) = 1;
        R(5) = 1;
        R(6) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A5CE64u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A5CEA0: dtor (vtable + 0x48) */
static void lrt_dtor(GM_CTX) {
    I2_FN(0x80A5CEA0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1112;
        BL(0x80A5CED0u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30) + 1068;
        R(4) = -1;
        BL(0x80A5CEDCu, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x3F4u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A5CEECu, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 948;
        R(4) = -1;
        BL(0x80A5CEF8u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 916;
        R(4) = -1;
        BL(0x80A5CF04u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80A5CF10u, hle___dt__13dStageActor_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A5CF20u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* ================================================================== daEnLiftRotHalf_c (lrh, linked 0x80A5CF40-0x80A5E19F) */

/* 0x80A5CF40: the profile's build (EN_LIFT_ROTATION_HALF): new daEnLiftRotHalf_c, its constructor inlined */
static void lrh_build(GM_CTX) {
    I2_FN(0x80A5CF40u);
    R(3) = 1672;
    BL(0x80A5CF54u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A5CF60u, hle_fn_3_BA1A0);
    }
}

/* 0x80A5CF70: (by use) calls __ct, __ct__Q23m3d5mdl_cFv */
static void lrh_fCF70(GM_CTX) {
    I2_FN(0x80A5CF70u);
    gptr sp = gm_frame_sp;
    NV_R(22, R(3));
    BL(0x80A5CF8Cu, hle___ct__5dEn_cFv);
    R(4) = 0x80B00000u;
    R(3) = R(22) + 1316;
    R(4) = LRH_VTABLE;
    gm_set_u32(R(22) + FB_VTABLE, R(4));
    BL(0x80A5CFA0u, __ct__16dHeapAllocator_cFv_80069020);
    NV_R(25, 0);
    gm_set_u32(R(22) + 1344, R(25));
    R(3) = R(22) + 1348;
    BL(0x80A5CFB0u, hle___ct__Q23m3d5mdl_cFv);
    R(3) = R(22) + 1412;
    BL(0x80A5CFB8u, __ct__18StandOnTopColliderFv_800DB130);
    R(3) = 0x80B00000u;
    NV_R(26, 0x80B00000u);
    NV_R(24, R(22) + 1544);
    NV_R(27, 0x80B00000u);
    NV_R(28, 0x80B00000u);
    NV_R(29, 0x80B00000u);
    R(3) = LRH_VTABLE2;
    NV_R(26, LRH_DATA_9A98);
    NV_R(27, LRH_DATA_9B28);
    NV_R(28, LRH_DATA_9AC8);
    NV_R(29, LRH_DATA_9AE0);
    NV_R(30, 0x80370000u);
    gm_set_u32(R(22) + 1540, R(3));
    R(5) = R(24) + 8;
    R(4) = R(24) + 4;
    R(3) = R(24) + 24;
    gm_set_u32(R(22) + 1544, R(26));
    R(6) = D_80377A04;
    gm_set_u32(R(22) + 1548, R(27));
    gm_set_u32(R(22) + 1552, R(28));
    gm_set_u32(R(22) + 1556, R(29));
    gm_set_u32(R(22) + 1560, R(22));
    gm_set_u32(R(22) + 1564, R(25));
    BL(0x80A5D018u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    NV_R(31, 0x80B00000u);
    NV_R(23, R(22) + 1604);
    NV_R(31, LRH_VTABLE3);
    gm_set_u32(R(22) + 1604, R(26));
    R(5) = R(23) + 8;
    R(4) = R(23) + 4;
    gm_set_u32(R(24) + 0, R(31));
    R(3) = R(23) + 24;
    R(6) = D_80377A04;
    gm_set_u32(R(22) + 1608, R(27));
    gm_set_u32(R(22) + 1612, R(28));
    gm_set_u32(R(22) + 1616, R(29));
    gm_set_u32(R(22) + 1620, R(22));
    gm_set_u32(R(22) + 1624, R(25));
    BL(0x80A5D054u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
    R(3) = 0x80AD0000u;
    R(4) = 0x80B00000u;
    LFS(0, LRH_RO_2C68);
    R(5) = R(24);
    R(4) = LRH_VTABLE1;
    R(0) = -1;
    gm_set_u32(R(23) + 0, R(31));
    R(3) = R(22);
    gm_set_u32(R(22) + 1664, R(5));
    gm_set_u32(R(22) + 1540, R(4));
    gm_set_u32(R(22) + 1520, R(25));
    STFS(R(22) + 1524, 0);
    gm_set_u8(R(22) + 1537, R(0));
    R(11) = sp + 48;
}

/* 0x80A5D0A0: vf8 (vtable LRH_VTABLE1 + 0x8) */
static void lrh_c1_vf8(GM_CTX) {
    I2_FN(0x80A5D0A0u);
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
                        BL(0x80A5D0E4u, hle___dt__15dStateMgrBase_cFv);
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
                        BL(0x80A5D100u, hle___dt__15dStateMgrBase_cFv);
                    }
                }
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A5D110u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80A5D130: vf8 (vtable LRH_VTABLE2 + 0x8) */
static void lrh_c2_vf8(GM_CTX) {
    I2_FN(0x80A5D130u);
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
                    BL(0x80A5D170u, hle___dt__15dStateMgrBase_cFv);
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
                    BL(0x80A5D18Cu, hle___dt__15dStateMgrBase_cFv);
                }
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A5D19Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80A5D1C0: vf8 (vtable LRH_VTABLE3 + 0x8) */
static void lrh_c3_vf8(GM_CTX) {
    I2_FN(0x80A5D1C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80A5D1F8u, hle___dt__15dStateMgrBase_cFv);
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A5D208u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80A5D230: (by use) calls __dt, __dl */
static void lrh_fD230(GM_CTX) {
    I2_FN(0x80A5D230u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A5D264u, hle___dt__15dStateMgrBase_cFv);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A5D274u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80A5D290: (by use) calls __dl */
static void lrh_fD290(GM_CTX) {
    I2_FN(0x80A5D290u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 1)) {
            BL(0x80A5D2B8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80A5D2D0: (by use) calls __dl */
static void lrh_fD2D0(GM_CTX) {
    I2_FN(0x80A5D2D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 1)) {
            BL(0x80A5D2F8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80A5D310: create (vtable + 0x8) */
static void lrh_create(GM_CTX) {
    I2_FN(0x80A5D310u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x43300000u);
    NV_R(30, LRH_RO_2C68);
    { uint32_t ea_ = LRH_RO_2C78; FU(3) = ld64(base, ea_); }
    NV_R(28, R(3));
    LFS(0, LRH_RO_2C6C);
    R(5) = gm_u32(R(3) + 4);
    gm_set_u32(sp + 8, R(31));
    R(4) = rotl32(R(5), 24) & 0x1Fu;
    LFS(1, LRH_RO_2C68);
    R(0) = R(4) + 1;
    STFS(R(3) + AC_POS_Z, 0);
    NV_R(29, R(0) & 0xFFu);
    gm_set_u32(sp + 12, R(29));
    { uint32_t ea_ = sp + 8; FU(2) = ld64(base, ea_); }
    gm_set_u8(R(3) + 1536, R(5));
    FS(2, F(2) - F(3));
    FS(0, F(1) * F(2));
    STFS(R(3) + 1524, 0);
    BL(0x80A5D37Cu, hle_fn_3_BA7B0);
    gm_set_u32(sp + 20, R(29));
    R(4) = 0x80B20000u;
    LFS(2, LRH_RO_2C70);
    R(3) = R(28);
    gm_set_u32(sp + 16, R(31));
    R(4) = LRH_BSS_84F0;
    { uint32_t ea_ = LRH_RO_2C78; FU(3) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    LFS(1, LRH_RO_2C68);
    FS(3, F(0) - F(3));
    LFS(0, R(28) + 1524);
    STFS(R(28) + AC_SCALE_Y, 2);
    FS(1, F(1) + F(0));
    FS(0, F(2) * F(3));
    STFS(R(28) + AC_SCALE_Z, 2);
    STFS(R(28) + AC_SCALE_X, 0);
    STFS(R(28) + 792, 1);
    STFS(R(28) + 796, 1);
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A5D3D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(28) + 910);
    R(3) = 1;
    R(0) = R(0) & 0xF7u;
    CR0(ctx, R(0));
    gm_set_u8(R(28) + 910, R(0));
}

/* 0x80A5D410: changeState (vtable + 0xD4) */
static void lrh_changeState(GM_CTX) {
    { uint32_t ea_ = R(3) + 1540; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A5D420: vf18 (vtable LRH_VTABLE1 + 0x18) */
static void lrh_c1_vf18(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A5D440: execute (vtable + 0x20) */
static void lrh_execute(GM_CTX) {
    I2_FN(0x80A5D440u);
    { uint32_t ea_ = R(3) + 1540; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A5D45Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A5D470: vf10 (vtable LRH_VTABLE1 + 0x10) */
static void lrh_c1_vf10(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A5D490: doDelete (vtable + 0x14) */
static void lrh_doDelete(GM_CTX) {
    I2_FN(0x80A5D490u);
    R(3) = R(3) + 1412;
    BL(0x80A5D4A4u, fn_800DAED0);
    R(3) = 1;
}

/* 0x80A5D4C0: draw (vtable + 0x2C) */
static void lrh_draw(GM_CTX) {
    I2_FN(0x80A5D4C0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1520);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 1;
    } else {
        R(4) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
        LFS(3, R(3) + AC_POS_Z);
        LFS(2, R(3) + AC_POS_Y);
        R(0) = R(4) + 16384;
        LFS(1, R(3) + AC_POS_X);
        NV_R(31, (uint32_t)(int16_t)R(0));
        STFS(sp + 36, 1);
        R(3) = R(3) + 124;
        STFS(sp + 16, 2);
        STFS(sp + 32, 3);
        BL(0x80A5D518u, PSMTXTrans_801C0BD0);
        gm_set_u16(sp + 8, R(31));
        R(3) = R(30) + 124;
        R(4) = sp + 8;
        BL(0x80A5D528u, hle_applyRotationZ__4mMtxFPs);
        R(3) = R(30) + 1348;
        R(4) = R(30) + 124;
        BL(0x80A5D534u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(30) + 1348;
        R(4) = R(30) + 220;
        BL(0x80A5D540u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        R(3) = R(30) + 1348;
        R(4) = 0;
        BL(0x80A5D54Cu, hle_calcWorld__Q23m3d5mdl_cFb);
        R(12) = gm_u32(R(30) + 1348);
        R(3) = R(30) + 1348;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A5D560u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x80A5D580: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, adjustFrmHeap */
static void lrh_fD580(GM_CTX) {
    I2_FN(0x80A5D580u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80A5D5B4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = 0x80B00000u;
    R(3) = gm_u32(D_8042A038);
    NV_R(31, 0x80B00000u);
    R(5) = LRH_DATA_9744;
    R(4) = LRH_DATA_9758;
    R(3) = R(3) + 4;
    BL(0x80A5D5D4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(4) = LRH_DATA_9758;
    BL(0x80A5D5E4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1348;
    R(4) = sp + 8;
    R(5) = R(30) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A5D604u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1316;
    BL(0x80A5D60Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A5D630: (by use) calls CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf */
static void lrh_fD630(GM_CTX) {
    I2_FN(0x80A5D630u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 10;
    NV_R(30, R(3));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    gm_set_u16(sp + 10, R(0));
    { uint32_t ea_ = R(4) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    NV_R(31, 0x80AD0000u);
    LFS(0, LRH_RO_2C80);
    FS(1, F(0) * F(1));
    BL(0x80A5D670u, hle_CosFIdx__Q24nw4r4mathFf);
    R(0) = (uint32_t)gm_s16(R(30) + AC_ANGLE_Z);
    R(3) = sp + 8;
    gm_set_u16(sp + 8, R(0));
    FU(31) = FU(1);
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, LRH_RO_2C80);
    FS(1, F(0) * F(1));
    BL(0x80A5D690u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(0, R(30) + 1528);
    FS(1, F(0) * F(1));
    FS(0, F(0) * F(31));
    STFS(R(30) + 1492, 1);
    STFS(R(30) + 1488, 0);
    STFS(sp + 20, 1);
    STFS(sp + 16, 0);
}

/* 0x80A5D6D0: (by use) calls search */
static void lrh_fD6D0(GM_CTX) {
    I2_FN(0x80A5D6D0u);
    NV_R(31, R(3));
    R(3) = 0;
    for (;;) {                                  /* (entered at its test) */
        R(4) = R(3);
        R(3) = 419;
        BL(0x80A5D70Cu, hle_search__7fBase_cF6ActorsP7fBase_c);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(4) = gm_u8(R(31) + 1536);
        R(0) = gm_u8(R(3) + 924);
        cr_cmp_u(ctx, 0, R(4), R(0));
        if (!CR_BIT(ctx, 2)) { continue; }
        return;
    }
    R(3) = 0;
    for (;;) {                                  /* (entered at its test) */
        R(4) = R(3);
        R(3) = 420;
        BL(0x80A5D73Cu, hle_search__7fBase_cF6ActorsP7fBase_c);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(4) = gm_u8(R(31) + 1536);
        R(0) = gm_u8(R(3) + 994);
        cr_cmp_u(ctx, 0, R(4), R(0));
        if (!CR_BIT(ctx, 2)) { continue; }
        return;
    }
    R(3) = 0;
}

/* 0x80A5D760: initializeState_CreateWait (daEnLiftRotHalf_c::StateID_CreateWait) */
static void lrh_initializeState_CreateWait(GM_CTX) {
    I2_FN(0x80A5D760u);
    NV_R(31, R(3));
    BL(0x80A5D778u, hle_fn_3_BA900);
    R(4) = R(3);
    R(3) = R(31);
    BL(0x80A5D784u, hle_fn_3_BAB50);
}

/* 0x80A5D7A0: finalizeState_CreateWait (daEnLiftRotHalf_c::StateID_CreateWait) */
static void lrh_finalizeState_CreateWait(GM_CTX) {
}

/* 0x80A5D7B0: executeState_CreateWait (daEnLiftRotHalf_c::StateID_CreateWait) */
static void lrh_executeState_CreateWait(GM_CTX) {
    I2_FN(0x80A5D7B0u);
    NV_R(31, R(3));
    BL(0x80A5D7C8u, hle_fn_3_BA900);
    R(4) = R(3);
    R(3) = R(31);
    BL(0x80A5D7D4u, hle_fn_3_BAB50);
    R(0) = gm_u32(R(31) + 1520);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = LRH_BSS_8530;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A5D7FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A5D810: initializeState_Move (daEnLiftRotHalf_c::StateID_Move) */
static void lrh_initializeState_Move(GM_CTX) {
}

/* 0x80A5D820: finalizeState_Move (daEnLiftRotHalf_c::StateID_Move) */
static void lrh_finalizeState_Move(GM_CTX) {
}

/* 0x80A5D830: executeState_Move (daEnLiftRotHalf_c::StateID_Move) */
static void lrh_executeState_Move(GM_CTX) {
    I2_FN(0x80A5D830u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1520);
    BL(0x80A5D850u, hle_search__7fBase_cFUi);
    LFS(0, R(3) + AC_POS_X);
    R(4) = sp + 10;
    STFS(R(30) + 1508, 0);
    R(0) = (uint32_t)gm_s16(R(30) + 1532);
    LFS(0, R(3) + AC_POS_Y);
    STFS(R(30) + 1512, 0);
    LFS(0, R(3) + AC_POS_Z);
    STFS(R(30) + 1516, 0);
    R(3) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    gm_set_u16(R(30) + 1534, R(3));
    R(0) = R(3) + R(0);
    gm_set_u16(R(30) + AC_ANGLE_Z, R(0));
    gm_set_u16(sp + 10, R(0));
    { uint32_t ea_ = R(4) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    NV_R(31, 0x80AD0000u);
    LFS(0, LRH_RO_2C80);
    FS(1, F(0) * F(1));
    BL(0x80A5D898u, hle_CosFIdx__Q24nw4r4mathFf);
    LFS(2, R(30) + 1528);
    R(3) = sp + 8;
    LFS(0, R(30) + 1508);
    FS(1, F(2) * F(1));
    R(0) = (uint32_t)gm_s16(R(30) + AC_ANGLE_Z);
    FS(0, F(0) + F(1));
    STFS(R(30) + AC_POS_X, 0);
    gm_set_u16(sp + 8, R(0));
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, LRH_RO_2C80);
    FS(1, F(0) * F(1));
    BL(0x80A5D8C8u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(2, R(30) + 1528);
    R(3) = R(30);
    LFS(0, R(30) + 1512);
    FS(1, F(2) * F(1));
    FS(0, F(0) + F(1));
    STFS(R(30) + AC_POS_Y, 0);
    BL(0x80A5D8E4u, hle_fn_3_BA860);
    R(4) = (uint32_t)gm_s16(R(30) + AC_ANGLE_Z);
    R(3) = R(30) + 1412;
    R(0) = R(4) + 16384;
    gm_set_u16(R(30) + 1476, R(0));
    R(12) = gm_u32(R(30) + 1412);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A5D904u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A5D920: (by use) calls sqrt__Q23EGG7Math_f_Ff, fn_80237ED0, init, addToList */
static void lrh_fD920(GM_CTX) {
    I2_FN(0x80A5D920u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(31, LRH_RO_2C68);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(4) + 0);
        gm_set_u32(R(3) + 1520, R(0));
        LFS(1, R(3) + AC_POS_Y);
        LFS(3, R(4) + AC_POS_X);
        STFS(R(3) + 1508, 3);
        LFS(0, R(3) + AC_POS_X);
        LFS(2, R(4) + AC_POS_Y);
        FS(3, F(3) - F(0));
        STFS(R(3) + 1512, 2);
        FS(2, F(2) - F(1));
        LFS(0, R(4) + AC_POS_Z);
        STFS(R(3) + 1516, 0);
        FS(1, F(3) * F(3));
        FS(0, F(2) * F(2));
        R(0) = (uint32_t)gm_s16(R(4) + AC_ANGLE_Z);
        gm_set_u16(R(3) + 1534, R(0));
        FS(1, F(1) + F(0));
        STFS(sp + 8, 3);
        STFS(sp + 12, 2);
        BL(0x80A5D998u, sqrt__Q23EGG7Math_f_Ff_802BE470);
        LFS(0, sp + 8);
        LFS(3, sp + 12);
        STFS(R(30) + 1528, 1);
        FU(2) = FU(0) ^ 0x8000000000000000ull;
        FU(1) = FU(3) ^ 0x8000000000000000ull;
        BL(0x80A5D9B0u, hle_fn_80237ED0);
        LFS(2, R(30) + 1524);
        R(6) = 0;
        LFS(0, LRH_RO_2C70);
        R(0) = (uint32_t)(int16_t)R(3);
        R(5) = (uint32_t)gm_s16(R(30) + 1534);
        R(4) = R(30);
        FS(4, F(2) * F(0));
        LFS(1, LRH_RO_2C84);
        R(7) = R(0) - R(5);
        LFS(0, LRH_RO_2C8C);
        R(3) = (uint32_t)(int16_t)R(7);
        R(0) = gm_u8(R(30) + 911);
        R(8) = R(5) + R(3);
        gm_set_u16(R(30) + 1532, R(7));
        LFS(6, LRH_RO_2C88);
        FU(2) = FU(1);
        LFS(3, R(30) + 1528);
        FS(5, F(0) * F(4));
        gm_set_u16(R(30) + AC_ANGLE_X, R(6));
        R(5) = (uint32_t)(int16_t)R(8);
        FS(3, F(6) + F(3));
        gm_set_u16(R(30) + AC_ANGLE_Y, R(6));
        R(3) = R(30) + 1412;
        R(6) = 1;
        R(7) = 0;
        gm_set_u16(R(30) + AC_ANGLE_Z, R(8));
        gm_set_u8(R(30) + 1486, R(0));
        BL(0x80A5DA20u, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
        R(3) = R(30) + 1412;
        BL(0x80A5DA28u, addToList__13BasicColliderFv_800DAE80);
    }
}

/* 0x80A5DA40: dtor (vtable + 0x48) */
static void lrh_dtor(GM_CTX) {
    I2_FN(0x80A5DA40u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(31) = a_ + 0x604u; ctx->xer_ca = R(31) < a_; }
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
                            BL(0x80A5DA90u, hle___dt__15dStateMgrBase_cFv);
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
                            BL(0x80A5DAACu, hle___dt__15dStateMgrBase_cFv);
                        }
                    }
                }
            }
        }
        { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A5DABCu, __dt__13BasicColliderFv_800DAE00);
        }
        R(3) = R(29) + 1348;
        R(4) = -1;
        BL(0x80A5DAC8u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1316;
        R(4) = -1;
        BL(0x80A5DAD4u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x80A5DAE0u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80A5DAF0u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80A5DB10: vfC (vtable LRH_VTABLE1 + 0xC) */
static void lrh_c1_vfC(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A5DB30: vf14 (vtable LRH_VTABLE1 + 0x14) */
static void lrh_c1_vf14(GM_CTX) {
    I2_FN(0x80A5DB30u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 56);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A5DB54u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 52);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A5DB70u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(3) = gm_u32(R(31) + 124);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A5DB88u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A5DBA0: vf38 (vtable LRH_VTABLE1 + 0x38) */
static void lrh_c1_vf38(GM_CTX) {
    R(4) = gm_u32(R(3) + 124);
    R(0) = R(3) + 64;
    R(0) = R(0) - R(4);
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80A5DBC0: vf34 (vtable LRH_VTABLE1 + 0x34) */
static void lrh_c1_vf34(GM_CTX) {
    I2_FN(0x80A5DBC0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 56);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A5DBE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(31) + 124);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A5DC00u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = R(31) + 4;
        gm_set_u32(R(31) + 124, R(0));
    }
}

/* 0x80A5DC20: vf28 (vtable LRH_VTABLE1 + 0x28) */
static void lrh_c1_vf28(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A5DC40: vf2C (vtable LRH_VTABLE1 + 0x2C) */
static void lrh_c1_vf2C(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A5DC60: (by use) no calls */
static void lrh_fDC60(GM_CTX) {
    R(3) = 1;
}

/* 0x80A5DC70: (by use) 1 virtual / pointer call */
static void lrh_fDC70(GM_CTX) {
    I2_FN(0x80A5DC70u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A5DCA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x80A5DCD0: (by use) no calls */
static void lrh_fDCD0(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x80A5DCE0: (by use) 1 virtual / pointer call */
static void lrh_fDCE0(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A5DD00: (by use) 1 virtual / pointer call */
static void lrh_fDD00(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A5DD20: (by use) 1 virtual / pointer call */
static void lrh_fDD20(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A5DD40: vf1C (vtable LRH_VTABLE1 + 0x1C) */
static void lrh_c1_vf1C(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A5DD60: vf30 (vtable LRH_VTABLE1 + 0x30) */
static void lrh_c1_vf30(GM_CTX) {
    R(0) = R(3) + 64;
    gm_set_u32(R(3) + 124, R(0));
    R(3) = R(0);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A5DD80: vf20 (vtable LRH_VTABLE1 + 0x20) */
static void lrh_c1_vf20(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A5DDA0: vf24 (vtable LRH_VTABLE1 + 0x24) */
static void lrh_c1_vf24(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A5DDC0: vf3C (vtable LRH_VTABLE1 + 0x3C) */
static void lrh_c1_vf3C(GM_CTX) {
    { uint32_t ea_ = R(3) + 4; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A5DDD0: vfC (vtable LRH_VTABLE3 + 0xC) */
static void lrh_c3_vfC(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A5DDE0: vf10 (vtable LRH_VTABLE3 + 0x10) */
static void lrh_c3_vf10(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A5DDF0: vf14 (vtable LRH_VTABLE3 + 0x14) */
static void lrh_c3_vf14(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A5DE00: vf18 (vtable LRH_VTABLE3 + 0x18) */
static void lrh_c3_vf18(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A5DE10: vf1C (vtable LRH_VTABLE3 + 0x1C) */
static void lrh_c3_vf1C(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A5DE20: vf20 (vtable LRH_VTABLE3 + 0x20) */
static void lrh_c3_vf20(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A5DE30: vf24 (vtable LRH_VTABLE3 + 0x24) */
static void lrh_c3_vf24(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A5DE40: vf28 (vtable LRH_VTABLE3 + 0x28) */
static void lrh_c3_vf28(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A5DE50: vf2C (vtable LRH_VTABLE3 + 0x2C) */
static void lrh_c3_vf2C(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A5DEF0: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, liftrothalf_static_init_5def0: static initialiser of daEnLiftRotHalf_c: its state objects CreateWait 0x80B184F0 and Move 0x80B18530, named (0x80AF9BC0, 0x80AF9BE8) and registered for destruction) */
static void lrh_staticInit(GM_CTX) {
    I2_FN(0x80A5DEF0u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B00000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, LRH_PROFILE);
    R(3) = LRH_PTMF;
    NV_R(27, gm_u32(LRH_PTMF));
    R(6) = LRH_PTMF + 12;
    R(5) = LRH_PTMF + 24;
    R(12) = gm_u32(LRH_PTMF + 4);
    NV_R(28, LRH_BSS_84E0);
    R(11) = gm_u32(LRH_PTMF + 8);
    R(4) = LRH_STR_CREATEWAIT;
    R(10) = gm_u32(LRH_PTMF + 12);
    R(3) = LRH_BSS_84F0;
    R(9) = gm_u32(LRH_PTMF + 16);
    R(8) = gm_u32(LRH_PTMF + 20);
    R(7) = gm_u32(LRH_PTMF + 24);
    R(6) = gm_u32(LRH_PTMF + 28);
    R(0) = gm_u32(LRH_PTMF + 32);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A5DF74u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B00000u);
    R(3) = LRH_BSS_84F0;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, LRH_DATA_9C08);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x80A60000u);
    R(11) = gm_u32(sp + 76);
    R(4) = D_80A5E0B0;
    R(10) = gm_u32(sp + 56);
    R(5) = LRH_BSS_84E0;
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(LRH_BSS_84F0, R(30));
    gm_set_u32(LRH_BSS_84FC, R(27));
    gm_set_u32(LRH_BSS_8500, R(12));
    gm_set_u32(LRH_BSS_8504, R(11));
    gm_set_u32(LRH_BSS_8508, R(10));
    gm_set_u32(LRH_BSS_850C, R(9));
    gm_set_u32(LRH_BSS_8510, R(8));
    gm_set_u32(LRH_BSS_8514, R(7));
    gm_set_u32(LRH_BSS_8518, R(6));
    gm_set_u32(LRH_BSS_851C, R(0));
    BL(0x80A5DFDCu, __register_global_object_809A2E40);
    R(3) = LRH_PTMF + 36;
    R(6) = LRH_PTMF + 48;
    R(5) = LRH_PTMF + 60;
    NV_R(27, gm_u32(LRH_PTMF + 36));
    R(12) = gm_u32(LRH_PTMF + 40);
    R(4) = LRH_STR_MOVE;
    R(11) = gm_u32(LRH_PTMF + 44);
    R(3) = LRH_BSS_8530;
    R(10) = gm_u32(LRH_PTMF + 48);
    R(9) = gm_u32(LRH_PTMF + 52);
    R(8) = gm_u32(LRH_PTMF + 56);
    R(7) = gm_u32(LRH_PTMF + 60);
    R(6) = gm_u32(LRH_PTMF + 64);
    R(0) = gm_u32(LRH_PTMF + 68);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A5E03Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = LRH_BSS_8530;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = D_80A5E0B0;
    R(10) = gm_u32(sp + 20);
    R(5) = LRH_BSS_8520;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(LRH_BSS_8530, R(30));
    gm_set_u32(LRH_BSS_853C, R(29));
    gm_set_u32(LRH_BSS_8540, R(12));
    gm_set_u32(LRH_BSS_8544, R(11));
    gm_set_u32(LRH_BSS_8548, R(10));
    gm_set_u32(LRH_BSS_854C, R(9));
    gm_set_u32(LRH_BSS_8550, R(8));
    gm_set_u32(LRH_BSS_8554, R(7));
    gm_set_u32(LRH_BSS_8558, R(6));
    gm_set_u32(LRH_BSS_855C, R(0));
    BL(0x80A5E098u, __register_global_object_809A2E40);
    R(11) = sp + 112;
}

/* ================================================================== daEnLiftZenToge_c (lzt, linked 0x80A5E1A0-0x80A5F1CF) */

/* 0x80A5E1A0: the profile's build (LIFT_ZEN_TOGE): new daEnLiftZenToge_c, its constructor inlined */
static void lzt_build(GM_CTX) {
    I2_FN(0x80A5E1A0u);
    R(3) = 1712;
    BL(0x80A5E1C0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A5E1D0u, hle___ct__5dEn_cFv);
        R(4) = 0x80B00000u;
        R(3) = R(30) + 1316;
        R(4) = LZT_VTABLE;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80A5E1E4u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80A5E1F4u, hle_fn_8016A2F0);
        R(3) = 0x80B00000u;
        NV_R(29, R(30) + 1360);
        R(3) = LZT_DATA_A298;
        gm_set_u32(R(30) + 1360, R(3));
        R(3) = 0x80B00000u;
        R(6) = 0x80370000u;
        R(3) = LZT_DATA_9B28;
        gm_set_u32(R(30) + 1364, R(3));
        R(3) = 0x80B00000u;
        R(4) = R(29) + 4;
        R(3) = LZT_DATA_A2C8;
        gm_set_u32(R(30) + 1368, R(3));
        R(3) = 0x80B00000u;
        R(5) = R(29) + 8;
        R(3) = LZT_DATA_A2E0;
        gm_set_u32(R(30) + 1372, R(3));
        R(3) = R(29) + 24;
        R(6) = D_80377A04;
        gm_set_u32(R(29) + 16, R(29));
        gm_set_u32(R(30) + 1380, R(31));
        BL(0x80A5E248u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
        R(4) = 0x80B00000u;
        R(3) = R(30) + 1480;
        R(4) = LZT_VTABLE2;
        gm_set_u32(R(29) + 0, R(4));
        BL(0x80A5E25Cu, hle___ct__9dBg_ctr_cFv);
    }
    R(3) = R(30);
}

/* 0x80A5E280: (by use) calls __dl */
static void lzt_fE280(GM_CTX) {
    I2_FN(0x80A5E280u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 1)) {
            BL(0x80A5E2A8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80A5E2C0: (by use) calls __dl */
static void lzt_fE2C0(GM_CTX) {
    I2_FN(0x80A5E2C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 1)) {
            BL(0x80A5E2E8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80A5E300: (by use) calls __dt, __dl */
static void lzt_fE300(GM_CTX) {
    I2_FN(0x80A5E300u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A5E334u, hle___dt__15dStateMgrBase_cFv);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A5E344u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80A5E360: vf8 (vtable LZT_VTABLE2 + 0x8) */
static void lzt_c2_vf8(GM_CTX) {
    I2_FN(0x80A5E360u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(3); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80A5E398u, hle___dt__15dStateMgrBase_cFv);
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A5E3A8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80A5E3D0: (by use) calls HurtMarioBecauseOfBeingSquashed */
static void lzt_fE3D0(GM_CTX) {
    R(0) = gm_u8(R(4) + 908);
    R(6) = R(3);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 2)) return;
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    if (!CR_BIT(ctx, 2)) {
        R(5) = 0x80AD0000u;
        LFS(1, R(3) + 1456);
        LFS(0, LZT_RO_2C90);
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
    LFS(1, R(3) + 1456);
    LFS(0, LZT_RO_2C90);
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

/* 0x80A5E450: (by use) no calls */
static void lzt_fE450(GM_CTX) {
}

/* 0x80A5E460: (by use) no calls */
static void lzt_fE460(GM_CTX) {
    int skip_80A5E4A0 = 0;
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80AD0000u;
        LFS(1, R(3) + 1456);
        LFS(0, LZT_RO_2C90);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) skip_80A5E4A0 = 1;
        if (!skip_80A5E4A0) {
            R(3) = 1;
            return;
        }
    }
    if (!skip_80A5E4A0) {
        R(4) = 0x80AD0000u;
        LFS(1, R(3) + 1456);
        LFS(0, LZT_RO_2C90);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80A5E4B0: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap */
static void lzt_fE4B0(GM_CTX) {
    I2_FN(0x80A5E4B0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, R(4));
    R(4) = -1;
    NV_R(30, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(D_80377C48);
    BL(0x80A5E4E8u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = 0x80B00000u;
    R(3) = gm_u32(D_8042A038);
    R(4) = 0x80B00000u;
    R(5) = LZT_DATA_9FC0;
    R(4) = LZT_DATA_9FD8;
    R(3) = R(3) + 4;
    BL(0x80A5E508u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1344, R(3));
    R(4) = R(31);
    R(3) = R(30) + 1344;
    BL(0x80A5E518u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1348;
    R(4) = sp + 8;
    R(5) = R(30) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A5E538u, hle_fn_8016A3A0);
    R(3) = R(30) + 1348;
    BL(0x80A5E540u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1316;
    BL(0x80A5E548u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A5E560: (by use) no calls */
static void lzt_fE560(GM_CTX) {
    R(0) = gm_u8(R(3) + 1477);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(3) + AC_POS_X);
        STFS(R(3) + 1708, 0);
        return;
    }
    LFS(0, R(3) + AC_POS_Y);
    STFS(R(3) + 1708, 0);
}

/* 0x80A5E590: (by use) no calls */
static void lzt_fE590(GM_CTX) {
    R(0) = gm_u8(R(3) + 1477);
    LFS(1, R(3) + 1452);
    LFS(0, R(3) + 1708);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    FS(0, F(0) + F(1));
    if (CR_BIT(ctx, 2)) {
        STFS(R(3) + AC_POS_X, 0);
        return;
    }
    STFS(R(3) + AC_POS_Y, 0);
}

/* 0x80A5E5C0: (by use) calls fn_800D7880; 2 virtual / pointer calls */
static void lzt_fE5C0(GM_CTX) {
    I2_FN(0x80A5E5C0u);
    R(0) = rotl32(R(4), 20) & 0xFu;
    CR0(ctx, R(0));
    NV_R(31, R(3));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + FB_VTABLE);
        R(4) = LZT_BSS_8578;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A5E5F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(3) = R(3) + 1360;
        BL(0x80A5E600u, hle_fn_800D7880);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = LZT_BSS_85B8;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A5E61Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A5E630: create (vtable + 0x8) */
static void lzt_create(GM_CTX) {
    I2_FN(0x80A5E630u);
    gptr sp = gm_frame_sp;
    NV_R(30, gm_u32(R(3) + 4));
    NV_R(31, 0x80AD0000u);
    NV_R(27, R(3));
    R(3) = R(3) + 1360;
    NV_R(29, rotl32(R(30), 20) & 0xFu);
    NV_R(28, rotl32(R(30), 8) & 0x1u);
    R(4) = R(29);
    NV_R(31, LZT_RO_2C90);
    R(5) = R(28);
    R(6) = rotl32(R(30), 16) & 0xFu;
    R(7) = rotl32(R(30), 12) & 0xFu;
    R(8) = rotl32(R(30), 24) & 0x3u;
    BL(0x80A5E678u, hle_fn_800D77D0);
    R(3) = R(27);
    BL(0x80A5E680u, hle_fn_3_BB790);
    R(0) = R(30) & 0xFu;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 10);
    if (!CR_BIT(ctx, 0)) {
        R(0) = 0;
    }
    R(3) = 0x80B00000u;
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    R(0) = rotl32(R(0), 6) & 0xFFFFFFC0u;
    R(3) = LZT_DATA_9D40;
    NV_R(28, R(3) + R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 0x43300000u;
        gm_set_u32(sp + 36, R(29));
        { uint32_t ea_ = LZT_RO_2CB0; FU(3) = ld64(base, ea_); }
        gm_set_u32(sp + 32, R(0));
        LFS(1, LZT_RO_2C98);
        { uint32_t ea_ = sp + 32; FU(2) = ld64(base, ea_); }
        LFS(0, LZT_RO_2C94);
        FS(2, F(2) - F(3));
        FS(1, F(1) * F(2));
        FS(5, F(0) - F(1));
    } else {
        R(0) = 0x43300000u;
        gm_set_u32(sp + 44, R(29));
        { uint32_t ea_ = LZT_RO_2CB0; FU(3) = ld64(base, ea_); }
        gm_set_u32(sp + 40, R(0));
        LFS(1, LZT_RO_2C98);
        { uint32_t ea_ = sp + 40; FU(2) = ld64(base, ea_); }
        LFS(0, LZT_RO_2C94);
        FS(2, F(2) - F(3));
        FS(1, F(1) * F(2));
        FS(5, F(0) + F(1));
    }
    R(0) = 0x43300000u;
    gm_set_u32(sp + 52, R(29));
    LFS(4, LZT_RO_2C9C);
    R(3) = R(27);
    gm_set_u32(sp + 48, R(0));
    { uint32_t ea_ = LZT_RO_2CB0; FU(2) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 48; FU(1) = ld64(base, ea_); }
    LFS(0, LZT_RO_2CA4);
    FS(3, F(1) - F(2));
    LFS(1, LZT_RO_2CA8);
    LFS(2, LZT_RO_2CA0);
    STFS(R(27) + 800, 5);
    FS(3, F(0) * F(3));
    LFS(0, LZT_RO_2C90);
    STFS(R(27) + 804, 4);
    FS(2, F(2) + F(3));
    STFS(R(27) + 796, 1);
    STFS(R(27) + 792, 2);
    LFS(2, R(28) + 56);
    LFS(1, R(28) + 52);
    STFS(R(27) + 208, 1);
    STFS(R(27) + 212, 2);
    STFS(R(27) + 216, 0);
    R(4) = gm_u32(R(28) + 60);
    BL(0x80A5E760u, hle_fn_3_BB6E0);
    R(4) = R(27);
    R(5) = R(28);
    R(3) = R(27) + 328;
    BL(0x80A5E770u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(27) + 328;
    BL(0x80A5E778u, hle_ActivePhysics_AddToList);
    LFS(0, R(28) + 40);
    R(9) = 0x80A60000u;
    LFS(1, R(28) + 36);
    NV_R(31, 0);
    LFS(2, R(28) + 48);
    R(4) = R(27);
    LFS(3, R(28) + 44);
    R(3) = R(27) + 1480;
    STFS(sp + 24, 1);
    R(5) = sp + 24;
    R(6) = sp + 16;
    R(9) = D_80A5E3D0;
    STFS(sp + 28, 0);
    R(7) = 0;
    R(8) = 0;
    R(10) = 3;
    STFS(sp + 16, 3);
    STFS(sp + 20, 2);
    gm_set_u32(sp + 8, R(31));
    gm_set_u32(sp + 12, R(31));
    BL(0x80A5E7CCu, hle_fn_8007FAD0);
    R(4) = 0x80A60000u;
    R(0) = 1;
    R(4) = D_80A5E460;
    gm_set_u32(R(27) + 1556, R(31));
    R(3) = R(27) + 1480;
    gm_set_u32(R(27) + 1560, R(31));
    gm_set_u32(R(27) + 1564, R(4));
    gm_set_u32(R(27) + 1688, R(0));
    BL(0x80A5E7F0u, hle_entry__9dBg_ctr_cFv);
    R(3) = R(27);
    R(4) = R(30);
    BL(0x80A5E7FCu, hle_fn_3_BB7F0);
    R(3) = R(27);
    BL(0x80A5E804u, hle_fn_3_BB7C0);
    R(3) = 1;
    R(11) = sp + 80;
}

/* 0x80A5E820: execute (vtable + 0x20) */
static void lzt_execute(GM_CTX) {
    I2_FN(0x80A5E820u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x80A5E83Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 1;
    } else {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A5E860u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31) + 1480;
        BL(0x80A5E868u, hle_calc__9dBg_ctr_cFv);
        R(3) = 1;
    }
}

/* 0x80A5E880: draw (vtable + 0x2C) */
static void lzt_draw(GM_CTX) {
    I2_FN(0x80A5E880u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = sp + 8;
    R(4) = R(31);
    BL(0x80A5E8A0u, hle_Actor_GetVec3WithValuesAdded);
    LFS(1, sp + 8);
    R(3) = R(31) + 124;
    LFS(2, sp + 12);
    LFS(3, sp + 16);
    BL(0x80A5E8B4u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80A5E8C0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 220;
    BL(0x80A5E8CCu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A5E8E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A5E900: doDelete (vtable + 0x14) */
static void lzt_doDelete(GM_CTX) {
    I2_FN(0x80A5E900u);
    R(3) = R(3) + 1480;
    BL(0x80A5E914u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x80A5E930: hitCallback_Star (vtable + 0x100) */
static void lzt_hitCallback_Star(GM_CTX) {
    R(3) = 1;
}

/* 0x80A5E940: hitCallback_Shell (vtable + 0x12C) */
static void lzt_hitCallback_Shell(GM_CTX) {
    R(3) = 1;
}

/* 0x80A5E950: initializeState_Still (daEnLiftZenToge_c::StateID_Still) */
static void lzt_initializeState_Still(GM_CTX) {
}

/* 0x80A5E960: finalizeState_Still (daEnLiftZenToge_c::StateID_Still) */
static void lzt_finalizeState_Still(GM_CTX) {
}

/* 0x80A5E970: executeState_Still (daEnLiftZenToge_c::StateID_Still) */
static void lzt_executeState_Still(GM_CTX) {
}

/* 0x80A5E980: initializeState_MoveNormal (daEnLiftZenToge_c::StateID_MoveNormal) */
static void lzt_initializeState_MoveNormal(GM_CTX) {
}

/* 0x80A5E990: finalizeState_MoveNormal (daEnLiftZenToge_c::StateID_MoveNormal) */
static void lzt_finalizeState_MoveNormal(GM_CTX) {
}

/* 0x80A5E9A0: executeState_MoveNormal (daEnLiftZenToge_c::StateID_MoveNormal) */
static void lzt_executeState_MoveNormal(GM_CTX) {
    I2_FN(0x80A5E9A0u);
    NV_R(31, R(3));
    R(3) = R(3) + 1360;
    BL(0x80A5E9BCu, hle_fn_800D7820);
    R(3) = R(31);
    BL(0x80A5E9C4u, hle_fn_3_BB7C0);
}

/* 0x80A5E9E0: vfC (vtable LZT_VTABLE2 + 0xC) */
static void lzt_c2_vfC(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A5E9F0: vf10 (vtable LZT_VTABLE2 + 0x10) */
static void lzt_c2_vf10(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A5EA00: vf14 (vtable LZT_VTABLE2 + 0x14) */
static void lzt_c2_vf14(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A5EA10: vf18 (vtable LZT_VTABLE2 + 0x18) */
static void lzt_c2_vf18(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A5EA20: vf1C (vtable LZT_VTABLE2 + 0x1C) */
static void lzt_c2_vf1C(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A5EA30: vf28 (vtable LZT_VTABLE2 + 0x28) */
static void lzt_c2_vf28(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A5EA40: vf2C (vtable LZT_VTABLE2 + 0x2C) */
static void lzt_c2_vf2C(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A5EA50: (by use) 1 virtual / pointer call */
static void lzt_fEA50(GM_CTX) {
    I2_FN(0x80A5EA50u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A5EA80u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        gm_set_u32(R(30) + 12, R(31));
        R(3) = R(30) + 4;
    } else {
        R(3) = 0;
    }
}

/* 0x80A5EAB0: (by use) no calls */
static void lzt_fEAB0(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
}

/* 0x80A5EAC0: (by use) 1 virtual / pointer call */
static void lzt_fEAC0(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A5EAE0: (by use) 1 virtual / pointer call */
static void lzt_fEAE0(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A5EB00: (by use) 1 virtual / pointer call */
static void lzt_fEB00(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 8);
    R(4) = gm_u32(R(4) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 48);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A5EB20: vf20 (vtable LZT_VTABLE2 + 0x20) */
static void lzt_c2_vf20(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A5EB30: vf24 (vtable LZT_VTABLE2 + 0x24) */
static void lzt_c2_vf24(GM_CTX) {
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A5EB40: dtor (vtable + 0x48) */
static void lzt_dtor(GM_CTX) {
    I2_FN(0x80A5EB40u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1480;
        BL(0x80A5EB70u, hle___dt__9dBg_ctr_cFv);
        { uint32_t a_ = R(30); R(0) = a_ + 0x550u; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                if (!CR_BIT(ctx, 2)) {
                    { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                    CR0(ctx, R(3));
                    if (!CR_BIT(ctx, 2)) {
                        R(4) = 0;
                        BL(0x80A5EB90u, hle___dt__15dStateMgrBase_cFv);
                    }
                }
            }
        }
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x80A5EB9Cu, hle_fn_8016A340);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80A5EBA8u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80A5EBB4u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A5EBC4u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80A5EBE0: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, liftzentoge_static_init_5ebe0: static initialiser of daEnLiftZenToge_c: fills a table of float pairs at 0x80AF9D40 (+36..+632) from the constants 0x80AD2C90.., registers 0x80A5EFF0 for exit, then its state objects Still 0x80B18578 and MoveNormal 0x80B185B8, named (0x80AFA3C0, 0x80AFA3E4) and registered for destruction) */
static void lzt_staticInit(GM_CTX) {
    I2_FN(0x80A5EBE0u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B00000u);
    R(7) = LZT_RO_2C90;
    NV_R(28, 0x80B20000u);
    LFS(11, LZT_RO_2C90);
    NV_R(29, LZT_PROFILE);
    R(6) = LZT_DATA_9D40;
    LFS(9, LZT_RO_2CC0);
    LFS(10, LZT_RO_2CB8);
    NV_R(28, LZT_BSS_8560);
    LFS(8, LZT_RO_2CA4);
    LFS(7, LZT_RO_2CC8);
    LFS(4, LZT_RO_2CBC);
    LFS(3, LZT_RO_2CC4);
    LFS(6, LZT_RO_2CCC);
    LFS(2, LZT_RO_2CD0);
    LFS(1, LZT_RO_2CD4);
    LFS(0, LZT_RO_2CD8);
    LFS(5, LZT_RO_2CDC);
    STFS(sp + 240, 11);
    STFS(sp + 244, 11);
    STFS(LZT_DATA_9D64, 11);
    STFS(LZT_DATA_9D68, 11);
    STFS(sp + 232, 10);
    STFS(sp + 236, 4);
    STFS(LZT_DATA_9D6C, 10);
    STFS(LZT_DATA_9D70, 4);
    STFS(sp + 224, 9);
    STFS(sp + 228, 3);
    STFS(LZT_DATA_9D74, 9);
    STFS(LZT_DATA_9D78, 3);
    STFS(sp + 216, 8);
    STFS(sp + 220, 11);
    STFS(LZT_DATA_9DA4, 8);
    STFS(LZT_DATA_9DA8, 11);
    STFS(sp + 208, 7);
    STFS(sp + 212, 4);
    STFS(LZT_DATA_9DAC, 7);
    STFS(LZT_DATA_9DB0, 4);
    STFS(sp + 200, 9);
    STFS(sp + 204, 3);
    STFS(LZT_DATA_9DB4, 9);
    STFS(LZT_DATA_9DB8, 3);
    STFS(sp + 192, 11);
    STFS(sp + 196, 11);
    STFS(LZT_DATA_9DE4, 11);
    STFS(LZT_DATA_9DE8, 11);
    STFS(sp + 184, 10);
    STFS(sp + 188, 6);
    STFS(LZT_DATA_9DEC, 10);
    STFS(LZT_DATA_9DF0, 6);
    STFS(sp + 176, 9);
    STFS(sp + 180, 2);
    STFS(LZT_DATA_9DF4, 9);
    STFS(LZT_DATA_9DF8, 2);
    STFS(sp + 168, 8);
    STFS(sp + 172, 11);
    STFS(LZT_DATA_9E24, 8);
    STFS(LZT_DATA_9E28, 11);
    STFS(sp + 160, 7);
    STFS(sp + 164, 6);
    STFS(LZT_DATA_9E2C, 7);
    STFS(LZT_DATA_9E30, 6);
    STFS(sp + 152, 9);
    STFS(sp + 156, 2);
    STFS(LZT_DATA_9E34, 9);
    STFS(LZT_DATA_9E38, 2);
    STFS(sp + 144, 11);
    STFS(sp + 148, 11);
    STFS(LZT_DATA_9E64, 11);
    STFS(LZT_DATA_9E68, 11);
    STFS(sp + 136, 10);
    STFS(sp + 140, 1);
    STFS(LZT_DATA_9E6C, 10);
    STFS(LZT_DATA_9E70, 1);
    STFS(sp + 128, 9);
    STFS(sp + 132, 0);
    STFS(LZT_DATA_9E74, 9);
    STFS(LZT_DATA_9E78, 0);
    STFS(sp + 120, 8);
    STFS(sp + 124, 11);
    STFS(LZT_DATA_9EA4, 8);
    STFS(LZT_DATA_9EA8, 11);
    STFS(sp + 112, 7);
    STFS(sp + 116, 1);
    STFS(LZT_DATA_9EAC, 7);
    STFS(LZT_DATA_9EB0, 1);
    STFS(sp + 104, 9);
    STFS(sp + 108, 0);
    STFS(LZT_DATA_9EB4, 9);
    STFS(LZT_DATA_9EB8, 0);
    STFS(sp + 96, 11);
    STFS(sp + 100, 11);
    STFS(LZT_DATA_9EE4, 11);
    STFS(LZT_DATA_9EE8, 11);
    STFS(sp + 88, 10);
    STFS(sp + 92, 5);
    LFS(4, LZT_RO_2CE0);
    R(4) = 0x80A60000u;
    LFS(2, LZT_RO_2CE8);
    R(4) = D_80A5EFF0;
    LFS(1, LZT_RO_2C94);
    R(5) = LZT_BSS_8560;
    LFS(3, LZT_RO_2CE4);
    R(3) = 0;
    LFS(0, LZT_RO_2CEC);
    STFS(LZT_DATA_9EEC, 10);
    STFS(LZT_DATA_9EF0, 5);
    STFS(sp + 80, 9);
    STFS(sp + 84, 4);
    STFS(LZT_DATA_9EF4, 9);
    STFS(LZT_DATA_9EF8, 4);
    STFS(sp + 72, 8);
    STFS(sp + 76, 11);
    STFS(LZT_DATA_9F24, 8);
    STFS(LZT_DATA_9F28, 11);
    STFS(sp + 64, 7);
    STFS(sp + 68, 5);
    STFS(LZT_DATA_9F2C, 7);
    STFS(LZT_DATA_9F30, 5);
    STFS(sp + 56, 9);
    STFS(sp + 60, 4);
    STFS(LZT_DATA_9F34, 9);
    STFS(LZT_DATA_9F38, 4);
    STFS(sp + 48, 11);
    STFS(sp + 52, 11);
    STFS(LZT_DATA_9F64, 11);
    STFS(LZT_DATA_9F68, 11);
    STFS(sp + 40, 3);
    STFS(sp + 44, 2);
    STFS(LZT_DATA_9F6C, 3);
    STFS(LZT_DATA_9F70, 2);
    STFS(sp + 32, 1);
    STFS(sp + 36, 6);
    STFS(LZT_DATA_9F74, 1);
    STFS(LZT_DATA_9F78, 6);
    STFS(sp + 24, 8);
    STFS(sp + 28, 11);
    STFS(LZT_DATA_9FA4, 8);
    STFS(LZT_DATA_9FA8, 11);
    STFS(sp + 16, 0);
    STFS(sp + 20, 2);
    STFS(LZT_DATA_9FAC, 0);
    STFS(LZT_DATA_9FB0, 2);
    STFS(sp + 8, 1);
    STFS(sp + 12, 6);
    STFS(LZT_VTABLE0, 1);
    STFS(LZT_DATA_9FB8, 6);
    BL(0x80A5EE48u, __register_global_object_809A2E40);
    R(3) = LZT_PTMF;
    R(6) = LZT_PTMF + 12;
    R(5) = LZT_PTMF + 24;
    NV_R(27, gm_u32(LZT_PTMF));
    R(12) = gm_u32(LZT_PTMF + 4);
    R(4) = LZT_STR_STILL;
    R(11) = gm_u32(LZT_PTMF + 8);
    R(3) = LZT_BSS_8578;
    R(10) = gm_u32(LZT_PTMF + 12);
    R(9) = gm_u32(LZT_PTMF + 16);
    R(8) = gm_u32(LZT_PTMF + 20);
    R(7) = gm_u32(LZT_PTMF + 24);
    R(6) = gm_u32(LZT_PTMF + 28);
    R(0) = gm_u32(LZT_PTMF + 32);
    gm_set_u32(sp + 284, R(27));
    gm_set_u32(sp + 288, R(12));
    gm_set_u32(sp + 292, R(11));
    gm_set_u32(sp + 296, R(10));
    gm_set_u32(sp + 300, R(9));
    gm_set_u32(sp + 304, R(8));
    gm_set_u32(sp + 308, R(7));
    gm_set_u32(sp + 312, R(6));
    gm_set_u32(sp + 316, R(0));
    BL(0x80A5EEA8u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B00000u);
    R(3) = LZT_BSS_8578;
    NV_R(27, gm_u32(sp + 308));
    NV_R(30, LZT_DATA_A40C);
    R(12) = gm_u32(sp + 312);
    NV_R(31, 0x80A60000u);
    R(11) = gm_u32(sp + 316);
    R(4) = D_80A5F050;
    R(10) = gm_u32(sp + 296);
    R(5) = LZT_BSS_856C;
    R(9) = gm_u32(sp + 300);
    R(8) = gm_u32(sp + 304);
    R(7) = gm_u32(sp + 284);
    R(6) = gm_u32(sp + 288);
    R(0) = gm_u32(sp + 292);
    gm_set_u32(LZT_BSS_8578, R(30));
    gm_set_u32(LZT_BSS_8584, R(27));
    gm_set_u32(LZT_BSS_8588, R(12));
    gm_set_u32(LZT_BSS_858C, R(11));
    gm_set_u32(LZT_BSS_8590, R(10));
    gm_set_u32(LZT_BSS_8594, R(9));
    gm_set_u32(LZT_BSS_8598, R(8));
    gm_set_u32(LZT_BSS_859C, R(7));
    gm_set_u32(LZT_BSS_85A0, R(6));
    gm_set_u32(LZT_BSS_85A4, R(0));
    BL(0x80A5EF10u, __register_global_object_809A2E40);
    R(3) = LZT_PTMF + 36;
    R(6) = LZT_PTMF + 48;
    R(5) = LZT_PTMF + 60;
    NV_R(27, gm_u32(LZT_PTMF + 36));
    R(12) = gm_u32(LZT_PTMF + 40);
    R(4) = LZT_STR_MOVENORMAL;
    R(11) = gm_u32(LZT_PTMF + 44);
    R(3) = LZT_BSS_85B8;
    R(10) = gm_u32(LZT_PTMF + 48);
    R(9) = gm_u32(LZT_PTMF + 52);
    R(8) = gm_u32(LZT_PTMF + 56);
    R(7) = gm_u32(LZT_PTMF + 60);
    R(6) = gm_u32(LZT_PTMF + 64);
    R(0) = gm_u32(LZT_PTMF + 68);
    gm_set_u32(sp + 248, R(27));
    gm_set_u32(sp + 252, R(12));
    gm_set_u32(sp + 256, R(11));
    gm_set_u32(sp + 260, R(10));
    gm_set_u32(sp + 264, R(9));
    gm_set_u32(sp + 268, R(8));
    gm_set_u32(sp + 272, R(7));
    gm_set_u32(sp + 276, R(6));
    gm_set_u32(sp + 280, R(0));
    BL(0x80A5EF70u, hle___ct__12dStateBase_cFPCc);
    R(3) = LZT_BSS_85B8;
    NV_R(29, gm_u32(sp + 272));
    R(12) = gm_u32(sp + 276);
    R(7) = R(27);
    R(11) = gm_u32(sp + 280);
    R(4) = D_80A5F050;
    R(10) = gm_u32(sp + 260);
    R(5) = LZT_BSS_85A8;
    R(9) = gm_u32(sp + 264);
    R(8) = gm_u32(sp + 268);
    R(6) = gm_u32(sp + 252);
    R(0) = gm_u32(sp + 256);
    gm_set_u32(LZT_BSS_85B8, R(30));
    gm_set_u32(LZT_BSS_85C4, R(29));
    gm_set_u32(LZT_BSS_85C8, R(12));
    gm_set_u32(LZT_BSS_85CC, R(11));
    gm_set_u32(LZT_BSS_85D0, R(10));
    gm_set_u32(LZT_BSS_85D4, R(9));
    gm_set_u32(LZT_BSS_85D8, R(8));
    gm_set_u32(LZT_BSS_85DC, R(7));
    gm_set_u32(LZT_BSS_85E0, R(6));
    gm_set_u32(LZT_BSS_85E4, R(0));
    BL(0x80A5EFCCu, __register_global_object_809A2E40);
    R(11) = sp + 352;
}

/* 0x80A5EFF0: (by use) calls __destroy_arr */
static void lzt_fEFF0(GM_CTX) {
    R(3) = 0x80B00000u;
    R(4) = 0x80A60000u;
    R(3) = LZT_DATA_9D40;
    R(5) = 64;
    R(4) = D_80A5F010;
    R(6) = 10;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* 0x80A5F010: (by use) calls __dl */
static void lzt_fF010(GM_CTX) {
    I2_FN(0x80A5F010u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 1)) {
            BL(0x80A5F038u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* ================================================================== daEnLineBirikyu_c (lbk, linked 0x80A5F1D0-0x80A5FCDF) */

/* 0x80A5F1D0: the profile's build (EN_LINE_BIRIKYU): new daEnLineBirikyu_c, its constructor inlined */
static void lbk_build(GM_CTX) {
    I2_FN(0x80A5F1D0u);
    R(3) = 2088;
    BL(0x80A5F1F0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A5F200u, hle___ct__5dEn_cFv);
        R(4) = 0x80AE0000u;
        R(3) = R(30) + 1316;
        R(4) = LBK_DATA_A5F8;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80A5F214u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80A5F224u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1412);
        R(3) = R(29);
        BL(0x80A5F230u, hle___ct__Q23m3d6fanm_cFv);
        R(4) = 0x80AD0000u;
        R(3) = 0x80330000u;
        R(4) = LBK_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(4));
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 1468, R(3));
        R(3) = R(30) + 1480;
        gm_set_u32(R(30) + 1472, R(31));
        gm_set_u32(R(30) + 1476, R(31));
        BL(0x80A5F258u, hle___ct__12mAllocator_cFv);
        R(3) = 0x80330000u;
        NV_R(29, R(30) + 1524);
        R(3) = D_80329518;
        gm_set_u32(R(30) + 1468, R(3));
        R(3) = R(29);
        gm_set_u32(R(30) + 1508, R(31));
        BL(0x80A5F274u, hle___ct__Q23EGG6EffectFv);
        R(4) = 0x80330000u;
        R(3) = 0x80AD0000u;
        R(4) = D_80329958;
        gm_set_u32(R(29) + 0, R(4));
        LFS(0, LBK_RO_2CF0);
        R(4) = 0x80B00000u;
        gm_set_u32(R(29) + 276, R(31));
        R(4) = LBK_VTABLE;
        R(3) = R(30) + 1844;
        gm_set_u32(R(29) + 280, R(31));
        gm_set_u8(R(29) + 284, R(31));
        gm_set_u8(R(29) + 285, R(31));
        gm_set_u32(R(29) + 288, R(31));
        gm_set_u32(R(29) + 292, R(31));
        gm_set_u32(R(30) + 1824, R(31));
        STFS(R(30) + 1828, 0);
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        gm_set_u32(R(30) + 1836, R(31));
        gm_set_u32(R(30) + 1840, R(31));
        BL(0x80A5F2C4u, fn_800C0D70);
    }
    R(3) = R(30);
}

/* 0x80A5F2F0: (by use) calls search, fn_80161800, fn_80161750 */
static void lbk_fF2F0(GM_CTX) {
    I2_FN(0x80A5F2F0u);
    NV_R(30, R(3));
    R(3) = R(4);
    BL(0x80A5F310u, hle_search__7fBase_cFUi);
    R(4) = gm_u32(R(30) + 1836);
    NV_R(31, R(3));
    cr_cmp_u(ctx, 0, R(3), R(4));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(4); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
            CR0(ctx, R(5));
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) - 100;
            }
            R(3) = R(4) + 100;
            R(4) = R(30) + 1836;
            BL(0x80A5F340u, hle_fn_80161800);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(31); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
            CR0(ctx, R(5));
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(5) - 100;
            }
            R(3) = R(31) + 100;
            R(4) = R(30) + 1836;
            BL(0x80A5F360u, hle_fn_80161750);
        }
    }
}

/* 0x80A5F380: vf280 (vtable + 0x280) (past dEn_c's slots: the class's own) */
static void lbk_vf280(GM_CTX) {
    I2_FN(0x80A5F380u);
    gptr sp = gm_frame_sp;
    NV_R(31, LBK_RO_2CF0);
    NV_R(30, R(3));
    BL(0x80A5F3A4u, hle_fn_3_BC680);
    R(3) = 0x80430000u;
    LFS(0, LBK_RO_2CFC);
    LFS(1, D_8042BB08);
    R(4) = 0x80430000u;
    LFS(2, LBK_RO_2CF4);
    R(3) = R(30) + 1156;
    LFS(4, D_8042BB0C);
    R(4) = 0;
    FS(3, F(2) + F(1));
    LFS(2, LBK_RO_2CF0);
    LFS(1, LBK_RO_2CF8);
    R(5) = 7;
    STFS(sp + 8, 4);
    R(6) = 7;
    STFS(sp + 12, 4);
    STFS(sp + 16, 3);
    STFS(sp + 20, 3);
    STFS(R(30) + 800, 2);
    STFS(R(30) + 804, 2);
    STFS(R(30) + 792, 1);
    STFS(R(30) + 796, 1);
    STFS(R(30) + 824, 4);
    STFS(R(30) + 828, 4);
    STFS(R(30) + 832, 3);
    STFS(R(30) + 836, 3);
    STFS(R(30) + AC_SCALE_X, 0);
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    BL(0x80A5F418u, setSomething__11freezeMgr_cFUiUiUi_800B86F0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(4) = 0x80B20000u;
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = LBK_BSS_85F8;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A5F434u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A5F450: (by use) calls fn_800C10F0, fn_800C1580 */
static void lbk_fF450(GM_CTX) {
    I2_FN(0x80A5F450u);
    gptr sp = gm_frame_sp;
    R(8) = 0x80AD0000u;
    R(5) = 0;
    R(8) = LBK_RO_2D00;
    R(4) = sp + 8;
    R(6) = 1;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS_X);
    STFS(sp + 8, 0);
    STFS(sp + 12, 1);
    R(7) = gm_u32(R(3) + 4);
    R(3) = R(3) + 1844;
    R(0) = rotl32(R(7), 21) & 0x20u;
    R(7) = rotl32(R(7), 10) & 0x1Cu;
    R(0) = R(8) + R(0);
    LFS(1, R(7) + R(0));
    BL(0x80A5F4A4u, fn_800C10F0);
    R(3) = R(31) + 1844;
    BL(0x80A5F4ACu, fn_800C1580);
}

/* 0x80A5F4C0: execute (vtable + 0x20) */
static void lbk_execute(GM_CTX) {
    I2_FN(0x80A5F4C0u);
    int skip_80A5F59C = 0;
    int skip_80A5F5B0 = 0;
    NV_R(30, R(3));
    BL(0x80A5F4E0u, hle_fn_3_BC8B0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x80A5F4F4u, hle_Delete__7fBase_cFv);
        R(3) = 1;
    } else {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A5F510u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(30) + 912);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0x80430000u;
            R(0) = gm_u8(D_80429CFA);
            R(0) = R(0) & 0x8u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = R(30);
                BL(0x80A5F534u, hle_fn_3_BC850);
            }
        }
        R(3) = R(30);
        BL(0x80A5F53Cu, hle_fn_3_19D00);
        R(0) = gm_u8(R(30) + 912);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A5F55Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = D_80358004;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A5F574u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) skip_80A5F59C = 1;
        }
        if (!skip_80A5F59C) {
            R(4) = 0x80AD0000u;
            R(3) = R(30) + 1468;
            LFS(1, LBK_RO_2CF0);
            R(4) = 0;
            BL(0x80A5F598u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
            skip_80A5F5B0 = 1;
        }
        if (!skip_80A5F5B0) {
            R(12) = gm_u32(R(30) + 1468);
            R(3) = R(30) + 1468;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A5F5B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(0) = gm_u32(R(30) + 2080);
        NV_R(29, 1);
        R(5) = gm_u16(R(31) + 1556);
        R(3) = R(30);
        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(29) << s_; }
        R(4) = 1;
        R(0) = ~(R(0) | R(0));
        R(0) = R(0) & 0xFFFFu;
        R(0) = R(5) &R(0);
        gm_set_u16(R(31) + 1556, R(0));
        BL(0x80A5F5DCu, hle_checkZoneBoundaries__13dStageActor_cFUi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(30) + 2080);
            R(3) = gm_u16(R(31) + 1556);
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(29) << s_; }
            R(0) = R(0) & 0xFFFFu;
            R(0) = R(3) | R(0);
            gm_set_u16(R(31) + 1556, R(0));
        }
        R(3) = 1;
    }
}

/* 0x80A5F620: (by use) calls fn_800C1230, fn_800C12B0 */
static void lbk_fF620(GM_CTX) {
    I2_FN(0x80A5F620u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1844;
    BL(0x80A5F63Cu, fn_800C1230);
    R(3) = sp + 8;
    R(4) = R(31) + 1844;
    BL(0x80A5F648u, fn_800C12B0);
    LFS(1, sp + 8);
    LFS(0, sp + 12);
    STFS(R(31) + AC_POS_Y, 0);
    STFS(R(31) + AC_POS_X, 1);
    STFS(sp + 16, 1);
    STFS(sp + 20, 0);
}

/* 0x80A5F680: (by use) no calls */
static void lbk_fF680(GM_CTX) {
    R(3) = gm_u32(R(3) + 1836);
}

/* 0x80A5F690: deleteReady (vtable + 0x38) */
static void lbk_deleteReady(GM_CTX) {
    I2_FN(0x80A5F690u);
    NV_R(31, R(3));
    BL(0x80A5F6A8u, hle_fn_3_BC8B0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 2080);
        R(5) = 1;
        R(4) = gm_u16(R(3) + 1556);
        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(5) << s_; }
        R(0) = R(0) & 0xFFFFu;
        R(0) = R(4) | R(0);
        gm_set_u16(R(3) + 1556, R(0));
        R(0) = gm_u8(R(31) + 912);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + 2080);
            R(4) = gm_u16(R(3) + 1558);
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(5) << s_; }
            R(0) = R(0) & 0xFFFFu;
            R(0) = R(4) | R(0);
            gm_set_u16(R(3) + 1558, R(0));
        }
    }
}

/* 0x80A5F710: initializeState_Appear (daEnLineBirikyu_c::StateID_Appear) */
static void lbk_initializeState_Appear(GM_CTX) {
    I2_FN(0x80A5F710u);
    gptr sp = gm_frame_sp;
    R(4) = LBK_DATA_A44C;
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x80A5F738u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80A5F750u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80AD0000u);
    R(3) = R(30) + 1348;
    LFS(1, LBK_RO_2D40);
    R(4) = R(30) + 1412;
    BL(0x80A5F764u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, LBK_RO_2D40);
    R(3) = R(30) + 1412;
    BL(0x80A5F770u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = 1;
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80A5F790: finalizeState_Appear (daEnLineBirikyu_c::StateID_Appear) */
static void lbk_finalizeState_Appear(GM_CTX) {
    I2_FN(0x80A5F790u);
    R(5) = LBK_RO_E1A4;
    NV_R(31, R(3));
    R(4) = R(31);
    R(3) = R(3) + 328;
    BL(0x80A5F7B8u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(31) + 328;
    BL(0x80A5F7C0u, hle_ActivePhysics_AddToList);
    R(3) = 0x80430000u;
    R(0) = gm_u8(R(31) + 913);
    R(3) = D_8042BB18;
    R(0) = gm_u8(R(3) + R(0));
    gm_set_u8(R(31) + 487, R(0));
}

/* 0x80A5F7F0: executeState_Appear (daEnLineBirikyu_c::StateID_Appear) */
static void lbk_executeState_Appear(GM_CTX) {
    I2_FN(0x80A5F7F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, LBK_RO_2CF0);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A5F824u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(30) + AC_SCALE_X);
    STFS(sp + 8, 0);
    R(0) = gm_u32(R(30) + 864);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        LFS(1, LBK_RO_2D44);
        R(3) = sp + 8;
        LFS(2, LBK_RO_2D48);
        BL(0x80A5F848u, fn_8015F470);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(30) + 864);
            R(0) = R(3) + 1;
            gm_set_u32(R(30) + 864, R(0));
        }
    } else {
        LFS(1, LBK_RO_2D40);
        R(3) = sp + 8;
        LFS(2, LBK_RO_2D4C);
        BL(0x80A5F870u, fn_8015F470);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(0, sp + 8);
            R(4) = 0x80B10000u;
            STFS(R(30) + AC_SCALE_X, 0);
            R(3) = R(30);
            R(4) = LBK_BSS_24B8;
            STFS(R(30) + AC_SCALE_Y, 0);
            STFS(R(30) + AC_SCALE_Z, 0);
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A5F8A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    LFS(0, sp + 8);
    R(3) = R(30);
    STFS(R(30) + AC_SCALE_X, 0);
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    BL(0x80A5F8C0u, hle_fn_3_19DF0);
}

/* 0x80A5F8E0: dtor (vtable + 0x48) */
static void lbk_dtor(GM_CTX) {
    I2_FN(0x80A5F8E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(31) = a_ + 0x734u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(31); R(30) = a_ + 0x6Cu; ctx->xer_ca = R(30) < a_; }
            CR0(ctx, R(30));
            if (!CR_BIT(ctx, 2)) {
                if (!CR_BIT(ctx, 2)) {
                    { uint32_t a_ = R(30); R(0) = a_ + 0x40u; ctx->xer_ca = R(0) < a_; }
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        if (!CR_BIT(ctx, 2)) {
                            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                            CR0(ctx, R(3));
                            if (!CR_BIT(ctx, 2)) {
                                R(4) = 0;
                                BL(0x80A5F93Cu, hle___dt__15dStateMgrBase_cFv);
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
                                BL(0x80A5F958u, hle___dt__15dStateMgrBase_cFv);
                            }
                        }
                    }
                }
            }
            R(4) = 0x809A0000u;
            R(3) = R(31);
            R(4) = D_809A2F20;
            R(5) = 8;
            R(6) = 7;
            BL(0x80A5F970u, __destroy_arr_802DCA98);
        }
        { uint32_t a_ = R(28); R(0) = a_ + 0x72Cu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(28) + 1836);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                { uint32_t a_ = R(3); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
                CR0(ctx, R(5));
                if (!CR_BIT(ctx, 2)) {
                    R(5) = R(5) - 100;
                }
                R(3) = R(3) + 100;
                R(4) = R(28) + 1836;
                BL(0x80A5F99Cu, hle_fn_80161800);
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(28); R(30) = a_ + 0x5F4u; ctx->xer_ca = R(30) < a_; }
            CR0(ctx, R(30));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0x80330000u;
                R(3) = R(30);
                R(4) = D_80329958;
                gm_set_u32(R(30) + 0, R(4));
                BL(0x80A5F9C0u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
                cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(30);
                    R(4) = 0;
                    BL(0x80A5F9D4u, hle___dt__Q23EGG6EffectFv);
                }
            }
            R(3) = R(28) + 1468;
            R(4) = -1;
            BL(0x80A5F9E0u, hle___dt__Q23m3d8anmClr_cFv);
            { uint32_t a_ = R(28); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80A5F9F0u, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(28) + 1348;
            R(4) = -1;
            BL(0x80A5F9FCu, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(28) + 1316;
            R(4) = -1;
            BL(0x80A5FA08u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(28);
            R(4) = 0;
            BL(0x80A5FA14u, hle___dt__5dEn_cFv);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(28);
            BL(0x80A5FA24u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(28);
}

/* 0x80A5FA50: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, linebirikyu_static_init_5fa50: static initialiser of daEnLineBirikyu_c: its one state object StateID_Appear 0x80B185F8 from the function table 0x80AFA6F8 and the name 0x80AFA71C, registered for destruction) */
static void lbk_staticInit(GM_CTX) {
    I2_FN(0x80A5FA50u);
    gptr sp = gm_frame_sp;
    R(7) = LBK_PROFILE;
    R(3) = LBK_PTMF;
    R(6) = LBK_PTMF + 12;
    R(5) = LBK_PTMF + 24;
    R(4) = LBK_STR_APPEAR;
    NV_R(29, 0x80B20000u);
    NV_R(30, gm_u32(LBK_PTMF));
    R(10) = gm_u32(LBK_PTMF + 12);
    R(12) = gm_u32(LBK_PTMF + 4);
    R(11) = gm_u32(LBK_PTMF + 8);
    R(3) = LBK_BSS_85F8;
    R(9) = gm_u32(LBK_PTMF + 16);
    R(8) = gm_u32(LBK_PTMF + 20);
    R(7) = gm_u32(LBK_PTMF + 24);
    R(6) = gm_u32(LBK_PTMF + 28);
    R(0) = gm_u32(LBK_PTMF + 32);
    gm_set_u32(sp + 8, R(30));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A5FAD4u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B00000u);
    R(3) = LBK_BSS_85F8;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, LBK_DATA_A740);
    R(12) = gm_u32(sp + 36);
    R(4) = 0x80A60000u;
    R(11) = gm_u32(sp + 40);
    R(5) = 0x80B20000u;
    R(10) = gm_u32(sp + 20);
    R(4) = D_80A5FB60;
    R(9) = gm_u32(sp + 24);
    R(5) = LBK_BSS_85E8;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(LBK_BSS_85F8, R(30));
    gm_set_u32(LBK_BSS_8604, R(31));
    gm_set_u32(LBK_BSS_8608, R(12));
    gm_set_u32(LBK_BSS_860C, R(11));
    gm_set_u32(LBK_BSS_8610, R(10));
    gm_set_u32(LBK_BSS_8614, R(9));
    gm_set_u32(LBK_BSS_8618, R(8));
    gm_set_u32(LBK_BSS_861C, R(7));
    gm_set_u32(LBK_BSS_8620, R(6));
    gm_set_u32(LBK_BSS_8624, R(0));
    BL(0x80A5FB40u, __register_global_object_809A2E40);
}

/* ================================================================== daEnMadopu_c (mdp, linked 0x80A5FCE0-0x80A5FDFF) */

/* 0x80A5FCE0: the profile's build (EN_MADOPU): new daEnMadopu_c, its constructor inlined */
static void mdp_build(GM_CTX) {
    I2_FN(0x80A5FCE0u);
    R(3) = 1320;
    BL(0x80A5FCF8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A5FD08u, hle___ct__5dEn_cFv);
        R(3) = MDP_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(3));
    }
    R(3) = R(31);
}

/* 0x80A5FD30: create (vtable + 0x8) */
static void mdp_create(GM_CTX) {
    I2_FN(0x80A5FD30u);
    BL(0x80A5FD40u, hle_Delete__7fBase_cFv);
    R(3) = 0;
}

/* 0x80A5FD60: execute (vtable + 0x20) */
static void mdp_execute(GM_CTX) {
    R(3) = 1;
}

/* 0x80A5FD70: draw (vtable + 0x2C) */
static void mdp_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x80A5FD80: deleteReady (vtable + 0x38) */
static void mdp_deleteReady(GM_CTX) {
}

/* 0x80A5FD90: doDelete (vtable + 0x14) */
static void mdp_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80A5FDA0: dtor (vtable + 0x48) */
static void mdp_dtor(GM_CTX) {
    I2_FN(0x80A5FDA0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80A5FDCCu, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A5FDDCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* ================================================================== daEnMameKuribo_c (mmk, linked 0x80A5FE00-0x80A6042F) */

/* 0x80A5FE00: the profile's build (EN_MAME_KURIBO): new daEnMameKuribo_c, its constructor inlined */
static void mmk_build(GM_CTX) {
    I2_FN(0x80A5FE00u);
    R(3) = 2144;
    BL(0x80A5FE24u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A5FE34u, hle___ct__5dEn_cFv);
        R(4) = 0x80300000u;
        R(3) = R(30) + 1316;
        R(4) = D_80304938;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80A5FE48u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80A5FE58u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1412);
        R(3) = R(29);
        BL(0x80A5FE64u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = 0x80AD0000u;
        R(4) = 0x80330000u;
        R(3) = MMK_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(3));
        R(4) = D_803295D8;
        gm_set_u32(R(30) + 1468, R(31));
        R(3) = R(30) + 1484;
        gm_set_u32(R(30) + 1472, R(4));
        gm_set_u32(R(30) + 1476, R(31));
        gm_set_u32(R(30) + 1480, R(31));
        BL(0x80A5FE90u, hle___ct__12mAllocator_cFv);
        R(3) = 0x80330000u;
        NV_R(29, R(30) + 1528);
        R(3) = D_80329548;
        gm_set_u32(R(30) + 1472, R(3));
        R(3) = R(29);
        gm_set_u32(R(30) + 1512, R(31));
        BL(0x80A5FEACu, hle___ct__Q23EGG6EffectFv);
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
        BL(0x80A5FEDCu, hle___ct__Q23EGG6EffectFv);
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
        { ctx->lr = 0x80A5FF14u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = MMK_VTABLE;
        gm_set_u32(R(30) + FB_VTABLE, R(3));
    }
    R(3) = R(30);
}

/* 0x80A5FF50: vf2C8 (vtable + 0x2C8) (past dEn_c's slots: the class's own) */
static void mmk_vf2C8(GM_CTX) {
    I2_FN(0x80A5FF50u);
    R(6) = 0;
    NV_R(31, MMK_RO_2D50);
    NV_R(30, R(3));
    R(4) = R(30);
    R(5) = MMK_RO_2D54;
    R(7) = MMK_RO_2D60;
    R(3) = R(3) + 492;
    BL(0x80A5FF88u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(3) = gm_u8(R(30) + 913);
    R(5) = 0x80430000u;
    LFS(5, MMK_RO_2D78);
    R(0) = 2;
    R(6) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(5) = D_8042BB20;
    LFS(4, MMK_RO_2D7C);
    R(4) = 0x80350000u;
    LFS(2, MMK_RO_2D84);
    R(3) = R(30);
    LFS(0, MMK_RO_2D88);
    R(4) = D_803534EC;
    LFS(3, MMK_RO_2D80);
    LFS(1, R(5) + R(6));
    STFS(R(30) + 356, 5);
    STFS(R(30) + 360, 4);
    STFS(R(30) + 364, 3);
    STFS(R(30) + 368, 4);
    STFS(R(30) + 208, 5);
    STFS(R(30) + 212, 4);
    STFS(R(30) + 216, 5);
    STFS(R(30) + AC_SCALE_X, 2);
    STFS(R(30) + AC_SCALE_Y, 2);
    STFS(R(30) + AC_SCALE_Z, 2);
    STFS(R(30) + AC_POS_Z, 1);
    STFS(R(30) + 800, 5);
    STFS(R(30) + 804, 4);
    STFS(R(30) + 792, 0);
    STFS(R(30) + 796, 0);
    gm_set_u8(R(30) + 877, R(0));
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A60010u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A60030: CreateIceActors (vtable + 0x22C) (dEn_c's slot: CreateIceActors) */
static void mmk_CreateIceActors(GM_CTX) {
    I2_FN(0x80A60030u);
    gptr sp = gm_frame_sp;
    R(6) = MMK_RO_2D50;
    LFS(0, MMK_RO_2D8C);
    R(0) = gm_u8(R(3) + 840);
    STFS(sp + 20, 0);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    STFS(sp + 24, 0);
    STFS(sp + 28, 0);
    if (CR_BIT(ctx, 2)) {
        LFS(3, R(3) + AC_POS_Y);
        LFS(2, MMK_RO_2D90);
        LFS(1, R(3) + AC_POS_X);
        FS(2, F(3) - F(2));
        LFS(0, MMK_RO_2D94);
        LFS(3, R(3) + AC_POS_Z);
        FS(0, F(1) - F(0));
        STFS(sp + 12, 2);
        STFS(sp + 8, 0);
        STFS(sp + 16, 3);
    } else {
        LFS(3, R(3) + AC_POS_Y);
        LFS(2, MMK_RO_2D90);
        LFS(1, MMK_RO_2D94);
        FS(2, F(3) - F(2));
        LFS(0, R(3) + AC_POS_X);
        LFS(3, R(3) + AC_POS_Z);
        FS(0, F(1) + F(0));
        STFS(sp + 12, 2);
        STFS(sp + 8, 0);
        STFS(sp + 16, 3);
    }
    R(0) = 0;
    gm_set_u32(sp + 36, R(0));
    LFS(3, sp + 8);
    R(4) = sp + 32;
    gm_set_u32(sp + 40, R(0));
    R(5) = 1;
    LFS(2, sp + 12);
    R(3) = R(3) + 1156;
    gm_set_u32(sp + 44, R(0));
    LFS(1, sp + 16);
    gm_set_u32(sp + 48, R(0));
    LFS(6, sp + 20);
    gm_set_u32(sp + 52, R(0));
    LFS(5, sp + 24);
    gm_set_u32(sp + 56, R(0));
    LFS(4, sp + 28);
    gm_set_u32(sp + 60, R(0));
    LFS(0, MMK_RO_2D78);
    gm_set_u32(sp + 64, R(0));
    gm_set_u32(sp + 68, R(0));
    gm_set_u32(sp + 72, R(0));
    gm_set_u32(sp + 76, R(0));
    gm_set_u32(sp + 80, R(0));
    gm_set_u32(sp + 84, R(0));
    gm_set_u32(sp + 88, R(0));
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
    BL(0x80A6015Cu, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    R(4) = 0x809B0000u;
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x80A60178u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x80A60190: vf2D4 (vtable + 0x2D4) (past dEn_c's slots: the class's own) */
static void mmk_vf2D4(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(4) = MMK_RO_2D70;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, R(4) + R(0));
    STFS(R(3) + AC_SPEED_X, 0);
}

/* 0x80A601B0: PlDamageCheck (vtable + 0xE8) */
static void mmk_PlDamageCheck(GM_CTX) {
    I2_FN(0x80A601B0u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u8(R(6) + 908);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        R(0) = gm_u8(R(5) + 45);
        cr_cmp_u(ctx, 0, R(0), 0xBu);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
        } else {
            cr_cmp_u(ctx, 0, R(0), 0xFu);
            if (CR_BIT(ctx, 2)) {
                R(3) = 1;
            } else {
                R(0) = gm_u32(R(6) + 4240);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
                if (!CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(3) + FB_VTABLE);
                    R(12) = gm_u32(R(12) + 264);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A6022Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = 1;
                        return;
                    }
                }
                R(3) = R(29);
                R(4) = R(30);
                R(5) = R(31);
                BL(0x80A6024Cu, hle_prePlayerCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics);
            }
        }
    }
}

/* 0x80A60270: vf2EC (vtable + 0x2EC) (past dEn_c's slots: the class's own) */
static void mmk_vf2EC(GM_CTX) {
    R(3) = 1;
}

/* 0x80A60280: vf2E8 (vtable + 0x2E8) (past dEn_c's slots: the class's own) */
static void mmk_vf2E8(GM_CTX) {
    R(3) = 0;
}

/* 0x80A60290: vf2E4 (vtable + 0x2E4) (past dEn_c's slots: the class's own) */
static void mmk_vf2E4(GM_CTX) {
    R(3) = 0;
}

/* 0x80A602A0: vf2CC (vtable + 0x2CC) (past dEn_c's slots: the class's own) */
static void mmk_vf2CC(GM_CTX) {
    I2_FN(0x80A602A0u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A602CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    NV_R(31, 0x80350000u);
    R(4) = D_8035352C;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A602E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = D_8035352C;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A6030Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A60330: dtor (vtable + 0x48) */
static void mmk_dtor(GM_CTX) {
    I2_FN(0x80A60330u);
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
                    BL(0x80A6037Cu, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
                    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = R(31);
                        R(4) = 0;
                        BL(0x80A60390u, hle___dt__Q23EGG6EffectFv);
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
                BL(0x80A603ACu, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
                cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(31);
                    R(4) = 0;
                    BL(0x80A603C0u, hle___dt__Q23EGG6EffectFv);
                }
            }
            R(3) = R(29) + 1472;
            R(4) = -1;
            BL(0x80A603CCu, hle___dt__Q23m3d11anmTexPat_cFv);
            { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80A603DCu, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(29) + 1348;
            R(4) = -1;
            BL(0x80A603E8u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(29) + 1316;
            R(4) = -1;
            BL(0x80A603F4u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(29);
            R(4) = 0;
            BL(0x80A60400u, hle___dt__5dEn_cFv);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80A60410u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* ================================================================== daEnManholeChoropu_c (mhc, linked 0x80A60430-0x80A6333F) */

/* 0x80A60430: the profile's build (EN_MANHOLE_CHOROPU): new daEnManholeChoropu_c, its constructor inlined */
static void mhc_build(GM_CTX) {
    I2_FN(0x80A60430u);
    R(3) = 1808;
    BL(0x80A6044Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A6045Cu, hle___ct__5dEn_cFv);
        R(4) = 0x80B00000u;
        R(3) = R(31) + 1320;
        R(4) = MHC_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80A60470u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1348, R(0));
        R(3) = R(31) + 1352;
        BL(0x80A60480u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, R(31) + 1416);
        R(3) = R(30);
        BL(0x80A6048Cu, hle___ct__Q23m3d6fanm_cFv);
        R(4) = 0x80AD0000u;
        R(3) = R(31) + 1544;
        R(4) = MHC_DATA_5DC0;
        gm_set_u32(R(30) + 0, R(4));
        BL(0x80A604A0u, hle___ct__9dBg_ctr_cFv);
    }
    R(3) = R(31);
}

/* 0x80A604C0: create (vtable + 0x8) */
static void mhc_create(GM_CTX) {
    I2_FN(0x80A604C0u);
    NV_R(30, MHC_RO_2DA8);
    NV_R(29, R(3));
    BL(0x80A604E8u, hle_fn_3_BD860);
    LFS(0, MHC_RO_2DCC);
    R(3) = R(29);
    STFS(R(29) + AC_SCALE_X, 0);
    R(4) = R(29) + 172;
    STFS(R(29) + AC_SCALE_Y, 0);
    STFS(R(29) + AC_SCALE_Z, 0);
    BL(0x80A60504u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    LFS(1, MHC_RO_2DDC);
    R(5) = 0x80430000u;
    LFS(0, R(29) + AC_POS_Y);
    NV_R(31, 2);
    R(0) = rotl32(R(3), 1) & 0x1FEu;
    R(5) = D_8042C1A4;
    FS(1, F(1) + F(0));
    LFS(4, MHC_RO_2DD0);
    LFS(3, MHC_RO_2DD4);
    R(4) = 0;
    R(0) = (uint32_t)gm_s16(R(5) + R(0));
    R(5) = 1;
    LFS(2, MHC_RO_2DD8);
    R(6) = 1;
    LFS(0, R(29) + AC_POS_X);
    gm_set_u8(R(29) + 840, R(3));
    R(3) = R(29) + 1156;
    gm_set_u16(R(29) + AC_ANGLE_Y, R(0));
    STFS(R(29) + AC_POS_Z, 4);
    STFS(R(29) + 208, 3);
    STFS(R(29) + 212, 2);
    STFS(R(29) + 216, 3);
    STFS(R(29) + AC_POS_Y, 1);
    STFS(R(29) + 1532, 0);
    STFS(R(29) + 1536, 1);
    STFS(R(29) + 1540, 4);
    gm_set_u8(R(29) + 877, R(31));
    BL(0x80A60574u, setSomething__11freezeMgr_cFUiUiUi_800B86F0);
    R(4) = R(29);
    R(3) = R(29) + 328;
    R(5) = MHC_RO_2DA8;
    BL(0x80A60584u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(29);
    BL(0x80A6058Cu, hle_fn_3_BDA80);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(4) = 0x80B20000u;
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 212);
    R(4) = MHC_BSS_8638;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A605A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, MHC_RO_2DE4);
    R(5) = 0x80A60000u;
    LFS(0, MHC_RO_2DEC);
    R(4) = R(29);
    LFS(2, MHC_RO_2DE8);
    R(3) = R(29) + 1544;
    FS(3, F(1) * F(0));
    LFS(4, MHC_RO_2DE0);
    FS(0, F(2) * F(0));
    R(9) = gm_u8(R(29) + 911);
    R(5) = D_80A60A20;
    R(10) = R(29) + 220;
    FS(2, F(4) + F(0));
    R(6) = 0;
    FU(1) = FU(3) ^ 0x8000000000000000ull;
    R(7) = 0;
    FS(4, F(4) - F(0));
    R(8) = 3;
    BL(0x80A605F4u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    R(0) = 0;
    gm_set_u32(R(29) + 1788, R(31));
    R(3) = 1;
    gm_set_u8(R(29) + 1316, R(0));
    gm_set_u8(R(29) + 1317, R(0));
    gm_set_u8(R(29) + 1796, R(0));
}

/* 0x80A60630: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. */
static void mhc_f0630(GM_CTX) {
    I2_FN(0x80A60630u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, MHC_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1320;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80A60670u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = MHC_DATA_AD14;
    R(3) = gm_u32(D_8042A038);
    R(4) = MHC_DATA_AD28;
    R(3) = R(3) + 4;
    BL(0x80A60688u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1348, R(3));
    R(3) = R(29) + 1348;
    R(4) = MHC_DATA_AD28;
    BL(0x80A60698u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1352;
    R(4) = sp + 16;
    R(5) = R(29) + 1320;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A606BCu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1352;
    BL(0x80A606C4u, hle_sub_80064BD0);
    R(3) = R(29) + 1348;
    R(4) = MHC_DATA_AD34;
    BL(0x80A606D0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1416;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 1320;
    R(7) = 0;
    BL(0x80A606F0u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1320;
    BL(0x80A606F8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A60720: execute (vtable + 0x20) */
static void mhc_execute(GM_CTX) {
    I2_FN(0x80A60720u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A60748u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80A60754u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
}

/* 0x80A60770: vf5C (vtable + 0x5C) (dEn_c's slot: _vf5C) */
static void mhc_vf5C(GM_CTX) {
    I2_FN(0x80A60770u);
    NV_R(31, R(3));
    BL(0x80A60788u, hle_fn_3_BDA80);
    R(3) = R(31);
    BL(0x80A60790u, hle_fn_3_BDBD0);
    R(3) = R(31);
    BL(0x80A60798u, hle_fn_3_BDB60);
}

/* 0x80A607B0: draw (vtable + 0x2C) */
static void mhc_draw(GM_CTX) {
    I2_FN(0x80A607B0u);
    { uint32_t ea_ = R(3) + 1352; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A607CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A607E0: doDelete (vtable + 0x14) */
static void mhc_doDelete(GM_CTX) {
    I2_FN(0x80A607E0u);
    NV_R(31, R(3));
    BL(0x80A607F8u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 1340);
    cr_cmp_u(ctx, 0, R(0), R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 1352);
        R(3) = R(31) + 1352;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A60818u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1416);
        R(3) = R(31) + 1416;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A6082Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80A60850: (by use) calls fn_80064AF0, PSMTXTrans, applyRotationY, applyRotationX, applyRotationZ, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf .. */
static void mhc_f0850(GM_CTX) {
    I2_FN(0x80A60850u);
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
    BL(0x80A608A4u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80A608B8u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 22);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A608CCu, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 20);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A608E0u, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A608F4u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1352;
    R(4) = R(31) + 124;
    BL(0x80A60900u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1352;
    R(4) = R(31) + 220;
    BL(0x80A6090Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1352;
    R(4) = 0;
    BL(0x80A60918u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80A60930: (by use) calls fn_80168400, GetResNode__Q34nw4r3g3d6ResMdlCFPCc, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130 */
static void mhc_f0930(GM_CTX) {
    I2_FN(0x80A60930u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1352;
    BL(0x80A6094Cu, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    R(4) = 0x80B00000u;
    R(3) = sp + 8;
    R(4) = MHC_DATA_AD40;
    BL(0x80A60960u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    R(4) = R(3);
    CR0(ctx, R(4));
    R(3) = R(31) + 1352;
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(4) + 12);
    } else {
        R(4) = 0;
    }
    R(5) = sp + 16;
    BL(0x80A60980u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 16;
    R(4) = R(31) + 1776;
    BL(0x80A6098Cu, hle_fn_8016F130);
}

/* 0x80A609A0: (by use) calls fn_80168400, GetResNode__Q34nw4r3g3d6ResMdlCFPCc, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f */
static void mhc_f09A0(GM_CTX) {
    I2_FN(0x80A609A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1352;
    BL(0x80A609BCu, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    R(4) = 0x80B00000u;
    R(3) = sp + 8;
    R(0) = gm_u8(R(31) + 840);
    R(4) = MHC_DATA_AD5C;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = MHC_DATA_AD48;
    }
    BL(0x80A609E4u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    R(4) = R(3);
    CR0(ctx, R(4));
    R(3) = R(31) + 1352;
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(4) + 12);
    } else {
        R(4) = 0;
    }
    R(5) = R(31) + 1472;
    BL(0x80A60A04u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
}

/* 0x80A60A20: (by use) no calls */
static void mhc_f0A20(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 1317, R(0));
}

/* 0x80A60A30: preExecute (vtable + 0x24) */
static void mhc_preExecute(GM_CTX) {
    I2_FN(0x80A60A30u);
    int skip_80A60A70 = 0;
    int skip_80A60A78 = 0;
    NV_R(31, R(3));
    BL(0x80A60A48u, beforeExecute__5dEn_cFv_80095240);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 1317);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) skip_80A60A70 = 1;
        if (!skip_80A60A70) {
            R(0) = 1;
            gm_set_u8(R(31) + 1316, R(0));
            skip_80A60A78 = 1;
        }
    }
    if (!skip_80A60A70 && !skip_80A60A78) {
        R(3) = 0;
        return;
    }
    if (!skip_80A60A78) {
        R(0) = 0;
        gm_set_u8(R(31) + 1316, R(0));
    }
    R(0) = 0;
    gm_set_u8(R(31) + 1317, R(0));
    R(3) = 1;
}

/* 0x80A60AA0: (by use) calls release, ActivePhysics_AddToList */
static void mhc_f0AA0(GM_CTX) {
    I2_FN(0x80A60AA0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1316);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 1788);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(3) + 1544;
            BL(0x80A60AD4u, hle_release__9dBg_ctr_cFv);
            R(3) = R(31) + 328;
            BL(0x80A60ADCu, hle_ActivePhysics_AddToList);
            R(3) = 0x80AD0000u;
            R(0) = 1;
            LFS(0, MHC_RO_2DF0);
            STFS(R(31) + 360, 0);
            gm_set_u32(R(31) + 1788, R(0));
        }
    }
}

/* 0x80A60B10: Normal_VsPlHitCheck (vtable + 0xF8) */
static void mhc_Normal_VsPlHitCheck(GM_CTX) {
    I2_FN(0x80A60B10u);
    gptr sp = gm_frame_sp;
    R(6) = 0;
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    BL(0x80A60B44u, hle_usedForDeterminingStatePress_or_playerCollision);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(28);
        R(4) = R(29);
        R(5) = R(30);
        BL(0x80A60B5Cu, hle_playerCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics);
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0x80AD0000u;
            R(6) = 0x80350000u;
            LFS(0, MHC_RO_2DD4);
            R(3) = R(28);
            STFS(sp + 8, 0);
            R(4) = R(31);
            R(5) = sp + 8;
            R(6) = D_80357BB4;
            STFS(sp + 12, 0);
            R(7) = 1;
            BL(0x80A60B94u, hle_killWithSpecifiedState__5dEn_cFP13dStageActor_cP7Point2dP12dStateBase_cUi);
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
            if (CR_BIT(ctx, 2)) {
                R(3) = R(28);
                R(4) = R(31);
                R(5) = 1;
                BL(0x80A60BB0u, killByDieFall__5dEn_cFP13dStageActor_c_800A1190);
            }
        }
    }
}

/* 0x80A60BD0: Normal_VsYoshiHitCheck (vtable + 0xFC) */
static void mhc_Normal_VsYoshiHitCheck(GM_CTX) {
    I2_FN(0x80A60BD0u);
    R(6) = 0;
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    BL(0x80A60C04u, hle_usedForDeterminingStatePress_or_playerCollision);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(28);
        R(4) = R(29);
        R(5) = R(30);
        BL(0x80A60C1Cu, yoshiCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics_80095C80);
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(28);
            R(4) = R(31);
            BL(0x80A60C34u, fn_800A0FB0);
        }
    }
}

/* 0x80A60C60: (by use) calls getPlayer; 2 virtual / pointer calls */
static void mhc_f0C60(GM_CTX) {
    I2_FN(0x80A60C60u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    R(5) = 0x80AD0000u;
    LFS(30, MHC_RO_2DF4);
    NV_R(27, R(3));
    LFS(31, MHC_RO_2DD4);
    NV_R(29, -1);
    NV_R(28, 0);
    NV_R(30, 0x80430000u);
    NV_R(31, 1);
    for (;;) {
        R(3) = R(28);
        BL(0x80A60CB0u, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(28) & 0xFFu;
            R(4) = gm_u8(D_80429CA8);
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
            R(0) = R(4) &R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(27) + 840);
                LFS(1, R(3) + AC_POS_X);
                LFS(0, R(27) + AC_POS_X);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                FS(0, F(1) - F(0));
                if (CR_BIT(ctx, 2)) {
                    cr_fcmp(ctx, 0, F(0), F(31));
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                    if (CR_BIT(ctx, 2)) {
                        FU(0) = FU(0) & ~0x8000000000000000ull;
                        F(0) = frsp(F(0));
                        cr_fcmp(ctx, 0, F(0), F(30));
                        if (CR_BIT(ctx, 0)) {
                            R(12) = gm_u32(R(3) + FB_VTABLE);
                            FU(30) = FU(0);
                            R(12) = gm_u32(R(12) + 108);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x80A60D14u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            NV_R(29, gm_u8(R(3) + 0));
                            NV_R(29, (uint32_t)(int8_t)R(29));
                        }
                    }
                } else {
                    cr_fcmp(ctx, 0, F(0), F(31));
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                    if (CR_BIT(ctx, 2)) {
                        FU(0) = FU(0) & ~0x8000000000000000ull;
                        F(0) = frsp(F(0));
                        cr_fcmp(ctx, 0, F(0), F(30));
                        if (CR_BIT(ctx, 0)) {
                            R(12) = gm_u32(R(3) + FB_VTABLE);
                            FU(30) = FU(0);
                            R(12) = gm_u32(R(12) + 108);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x80A60D50u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            NV_R(29, gm_u8(R(3) + 0));
                            NV_R(29, (uint32_t)(int8_t)R(29));
                        }
                    }
                }
            }
        }
        NV_R(28, R(28) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = R(29);
    R(11) = sp + 32;
}

/* 0x80A60D90: (by use) calls fn_8016F130, create */
static void mhc_f0D90(GM_CTX) {
    I2_FN(0x80A60D90u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(31, R(3));
    R(3) = R(3) + 1472;
    BL(0x80A60DB0u, hle_fn_8016F130);
    R(5) = R(31) + 1776;
    R(3) = 375;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x80A60DC8u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 1092);
        R(4) = gm_u32(R(31) + 0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            gm_set_u32(R(3) + 1092, R(4));
        }
        R(3) = gm_u32(R(3) + 0);
    } else {
        R(3) = 0;
    }
}

/* 0x80A60E10: (by use) calls search, rotationY, applyRotationX, PSMTXTrans, PSMTXConcat, fn_8016F130 */
static void mhc_f0E10(GM_CTX) {
    I2_FN(0x80A60E10u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80B20000u;
    NV_R(31, R(4));
    NV_R(30, MHC_RO_2DA8);
    NV_R(28, R(3));
    R(0) = gm_u8(MHC_BSS_88A8);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(5) = 0x80B20000u;
        LFS(1, MHC_RO_2DF8);
        R(4) = MHC_BSS_88B0;
        LFS(0, MHC_RO_2DFC);
        R(0) = 1;
        STFS(MHC_BSS_88B0, 1);
        STFS(MHC_BSS_88B4, 1);
        STFS(MHC_BSS_88B8, 0);
        STFS(MHC_BSS_88BC, 1);
        gm_set_u8(MHC_BSS_88A8, R(0));
    }
    R(3) = gm_u32(R(3) + 1792);
    BL(0x80A60E7Cu, hle_search__7fBase_cFUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
        R(4) = sp + 12;
        R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
        R(6) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
        R(7) = (uint32_t)gm_s16(R(28) + AC_ANGLE_Y);
        gm_set_u16(sp + 16, R(6));
        gm_set_u16(R(3) + AC_ANGLE_X, R(6));
        gm_set_u16(R(3) + AC_ANGLE_Y, R(7));
        gm_set_u16(R(3) + AC_ANGLE_Z, R(0));
        R(3) = sp + 120;
        gm_set_u16(sp + 18, R(5));
        gm_set_u16(sp + 20, R(0));
        gm_set_u16(sp + 12, R(7));
        BL(0x80A60EC0u, hle_rotationY__4mMtxFPs);
        R(0) = gm_u16(R(29) + AC_ANGLE_X);
        R(3) = sp + 120;
        gm_set_u16(sp + 8, R(0));
        R(4) = sp + 8;
        BL(0x80A60ED4u, hle_applyRotationX__4mMtxFPs);
        LFS(1, MHC_RO_2DCC);
        R(3) = sp + 72;
        LFS(3, MHC_RO_2DD4);
        FU(2) = FU(1);
        STFS(sp + 36, 1);
        STFS(sp + 40, 1);
        STFS(sp + 44, 3);
        BL(0x80A60EF4u, PSMTXTrans_801C0BD0);
        R(3) = sp + 120;
        R(4) = sp + 72;
        R(5) = R(3);
        BL(0x80A60F04u, PSMTXConcat_801C0540);
        R(3) = sp + 120;
        R(4) = sp + 60;
        BL(0x80A60F10u, hle_fn_8016F130);
        R(3) = R(28) + 1472;
        R(4) = sp + 48;
        BL(0x80A60F1Cu, hle_fn_8016F130);
        LFS(1, R(28) + 1776);
        R(0) = 1;
        LFS(0, sp + 60);
        LFS(3, R(28) + 1784);
        FS(4, F(1) + F(0));
        LFS(2, sp + 68);
        LFS(1, R(28) + 1780);
        LFS(0, sp + 64);
        FS(2, F(3) + F(2));
        STFS(sp + 24, 4);
        FS(0, F(1) + F(0));
        STFS(R(29) + AC_POS_X, 4);
        STFS(R(29) + AC_POS_Y, 0);
        STFS(R(29) + AC_POS_Z, 2);
        gm_set_u32(R(29) + 1040, R(0));
        R(3) = gm_u8(R(28) + 840);
        STFS(sp + 28, 0);
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        STFS(sp + 32, 2);
        R(0) = rotl32(R(0), 1) & 0x1u;
        gm_set_u32(R(29) + 1108, R(0));
        LFS(0, R(31) + 0);
        STFS(R(29) + AC_SPEED_X, 0);
        LFS(0, R(31) + 4);
        STFS(R(29) + AC_SPEED_Y, 0);
        LFS(0, R(31) + 8);
        STFS(R(29) + AC_SPEED_Z, 0);
    }
}

/* 0x80A60FB0: (by use) 1 call to the row's own */
static void mhc_f0FB0(GM_CTX) {
    I2_FN(0x80A60FB0u);
    gptr sp = gm_frame_sp;
    R(5) = MHC_RO_2DA8;
    LFS(2, MHC_RO_2DD4);
    R(4) = sp + 8;
    LFS(1, MHC_RO_2E00);
    LFS(0, MHC_RO_2E04);
    STFS(sp + 20, 2);
    STFS(sp + 24, 1);
    STFS(sp + 28, 0);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x80A60FF0u, hle_fn_3_BE040);
}

/* 0x80A61000: (by use) 1 call to the row's own */
static void mhc_f1000(GM_CTX) {
    I2_FN(0x80A61000u);
    gptr sp = gm_frame_sp;
    int skip_80A6105C = 0;
    int skip_80A61070 = 0;
    R(4) = MHC_RO_2DA8;
    LFS(2, MHC_RO_2DD4);
    LFS(0, R(3) + AC_SPEED_X);
    cr_fcmp(ctx, 0, F(0), F(2));
    if (!CR_BIT(ctx, 1)) {
        if (!CR_BIT(ctx, 0)) skip_80A6105C = 1;
        if (!skip_80A6105C) {
            LFS(2, MHC_RO_2E08);
            LFS(1, MHC_RO_2E00);
            LFS(0, MHC_RO_2E04);
            STFS(sp + 20, 2);
            STFS(sp + 24, 1);
            STFS(sp + 28, 0);
            skip_80A61070 = 1;
        }
    }
    if (!skip_80A6105C && !skip_80A61070) {
        LFS(1, MHC_RO_2E04);
        LFS(0, MHC_RO_2E00);
        STFS(sp + 20, 1);
        STFS(sp + 24, 0);
        STFS(sp + 28, 1);
        skip_80A61070 = 1;
    }
    if (!skip_80A61070) {
        LFS(1, MHC_RO_2DEC);
        LFS(0, MHC_RO_2E04);
        STFS(sp + 20, 2);
        STFS(sp + 24, 1);
        STFS(sp + 28, 0);
    }
    LFS(0, sp + 28);
    R(4) = sp + 8;
    LFS(1, sp + 24);
    LFS(2, sp + 20);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    BL(0x80A61090u, hle_fn_3_BE040);
}

/* 0x80A610A0: (by use) calls fn_8016F130, create */
static void mhc_f10A0(GM_CTX) {
    I2_FN(0x80A610A0u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(30, R(3));
    R(5) = gm_u8(R(3) + 840);
    R(3) = R(3) + 1472;
    NV_R(31, R(5) + 16);
    BL(0x80A610CCu, hle_fn_8016F130);
    R(4) = R(31);
    R(5) = sp + 8;
    R(3) = 372;
    R(6) = 0;
    R(7) = 0;
    BL(0x80A610E4u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 1092);
        R(4) = gm_u32(R(30) + 0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            gm_set_u32(R(3) + 1092, R(4));
        }
        R(3) = gm_u32(R(3) + 0);
    } else {
        R(3) = 0;
    }
}

/* 0x80A61130: (by use) calls search */
static void mhc_f1130(GM_CTX) {
    I2_FN(0x80A61130u);
    NV_R(31, R(4));
    R(3) = gm_u32(R(3) + 1520);
    BL(0x80A6114Cu, hle_search__7fBase_cFUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u32(R(3) + 1076, R(0));
        gm_set_u32(R(3) + 1108, R(31));
    }
}

/* 0x80A61180: (by use) calls search, rotationY, applyRotationX, PSMTXTrans, PSMTXConcat, fn_8016F130 */
static void mhc_f1180(GM_CTX) {
    I2_FN(0x80A61180u);
    gptr sp = gm_frame_sp;
    NV_R(27, R(3));
    NV_R(31, 0x80AD0000u);
    R(3) = gm_u32(R(3) + 1520);
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(31, MHC_RO_2DA8);
    BL(0x80A611B0u, hle_search__7fBase_cFUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        gm_set_u32(R(3) + 1108, R(28));
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        R(5) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
        R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
        R(4) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
        gm_set_u16(sp + 16, R(5));
        gm_set_u16(sp + 18, R(0));
        gm_set_u16(sp + 20, R(4));
        if (CR_BIT(ctx, 2)) {
            R(0) = (uint32_t)gm_s16(R(27) + AC_ANGLE_Y);
            gm_set_u16(R(3) + AC_ANGLE_X, R(5));
            gm_set_u16(R(3) + AC_ANGLE_Y, R(0));
            gm_set_u16(R(3) + AC_ANGLE_Z, R(4));
        } else {
            gm_set_u16(R(3) + AC_ANGLE_X, R(5));
            R(0) = 0;
            gm_set_u16(R(3) + AC_ANGLE_Y, R(0));
            gm_set_u16(R(3) + AC_ANGLE_Z, R(4));
        }
        R(0) = gm_u16(R(3) + AC_ANGLE_Y);
        R(3) = sp + 184;
        gm_set_u16(sp + 12, R(0));
        R(4) = sp + 12;
        BL(0x80A61218u, hle_rotationY__4mMtxFPs);
        R(0) = gm_u16(R(30) + AC_ANGLE_X);
        R(3) = sp + 184;
        gm_set_u16(sp + 8, R(0));
        R(4) = sp + 8;
        BL(0x80A6122Cu, hle_applyRotationX__4mMtxFPs);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
        if (CR_BIT(ctx, 2)) {
            LFS(1, MHC_RO_2E08);
            R(3) = sp + 136;
            LFS(2, MHC_RO_2DE8);
            LFS(3, MHC_RO_2DD4);
            STFS(sp + 48, 1);
            STFS(sp + 52, 2);
            STFS(sp + 56, 3);
            BL(0x80A61254u, PSMTXTrans_801C0BD0);
            R(3) = sp + 184;
            R(4) = sp + 136;
            R(5) = R(3);
            BL(0x80A61264u, PSMTXConcat_801C0540);
        } else {
            LFS(1, MHC_RO_2DCC);
            R(3) = sp + 88;
            LFS(3, MHC_RO_2DD4);
            FU(2) = FU(1);
            STFS(sp + 36, 1);
            STFS(sp + 40, 1);
            STFS(sp + 44, 3);
            BL(0x80A61288u, PSMTXTrans_801C0BD0);
            R(3) = sp + 184;
            R(4) = sp + 88;
            R(5) = R(3);
            BL(0x80A61298u, PSMTXConcat_801C0540);
        }
        R(3) = sp + 184;
        R(4) = sp + 72;
        BL(0x80A612A4u, hle_fn_8016F130);
        R(3) = R(27) + 1472;
        R(4) = sp + 60;
        BL(0x80A612B0u, hle_fn_8016F130);
        LFS(1, sp + 60);
        LFS(0, sp + 72);
        LFS(3, sp + 68);
        FS(4, F(1) + F(0));
        LFS(2, sp + 80);
        LFS(1, sp + 64);
        LFS(0, sp + 76);
        FS(2, F(3) + F(2));
        STFS(sp + 24, 4);
        FS(0, F(1) + F(0));
        STFS(R(30) + AC_POS_X, 4);
        STFS(R(30) + AC_POS_Y, 0);
        STFS(sp + 28, 0);
        STFS(sp + 32, 2);
        STFS(R(30) + AC_POS_Z, 2);
    }
    R(11) = sp + 256;
}

/* 0x80A61310: (by use) calls search, getPlayer, Actor_GetVec3WithValuesAdded */
static void mhc_f1310(GM_CTX) {
    I2_FN(0x80A61310u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80B20000u;
    NV_R(31, R(3));
    NV_R(30, MHC_RO_2DA8);
    R(0) = gm_u8(MHC_BSS_88C0);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(5) = 0x80B20000u;
        LFS(1, MHC_RO_2DF8);
        R(4) = MHC_BSS_88C8;
        LFS(0, MHC_RO_2DFC);
        R(0) = 1;
        STFS(MHC_BSS_88C8, 1);
        STFS(MHC_BSS_88CC, 1);
        STFS(MHC_BSS_88D0, 0);
        STFS(MHC_BSS_88D4, 1);
        gm_set_u8(MHC_BSS_88C0, R(0));
    }
    R(3) = gm_u32(R(3) + 1520);
    BL(0x80A61374u, hle_search__7fBase_cFUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 840);
        R(5) = 0x80B20000u;
        R(3) = gm_u32(R(31) + 1524);
        R(5) = MHC_BSS_88C8;
        R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
        LFS(0, R(31) + AC_POS_Z);
        R(4) = R(5) + R(0);
        LFS(4, R(31) + AC_POS_X);
        LFS(3, R(5) + R(0));
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        LFS(2, R(31) + AC_POS_Y);
        FS(3, F(4) + F(3));
        LFS(1, R(4) + 4);
        STFS(sp + 28, 0);
        FS(0, F(2) + F(1));
        STFS(sp + 44, 3);
        STFS(sp + 12, 0);
        if (!CR_BIT(ctx, 0)) {
            BL(0x80A613CCu, hle_getPlayer__9daPyMng_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0x80430000u;
                R(5) = gm_u8(R(31) + 840);
                R(4) = D_8042C1A0;
                R(0) = 0x43300000u;
                R(4) = gm_u8(R(4) + R(5));
                gm_set_u32(sp + 56, R(0));
                R(0) = (uint32_t)(int8_t)R(4);
                LFS(3, R(3) + AC_POS_X);
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 60, R(0));
                LFS(0, R(31) + AC_POS_X);
                { uint32_t ea_ = MHC_RO_2E10; FU(2) = ld64(base, ea_); }
                { uint32_t ea_ = sp + 56; FU(1) = ld64(base, ea_); }
                FS(3, F(3) - F(0));
                LFS(0, MHC_RO_2DD4);
                FS(1, F(1) - F(2));
                FS(1, F(3) * F(1));
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    R(4) = R(3);
                    R(3) = sp + 32;
                    BL(0x80A61430u, hle_Actor_GetVec3WithValuesAdded);
                    LFS(0, sp + 32);
                    STFS(R(29) + 1080, 0);
                    LFS(0, sp + 36);
                    STFS(R(29) + 1084, 0);
                    LFS(0, sp + 40);
                    STFS(R(29) + 1088, 0);
                }
            }
        }
    }
}

/* 0x80A61470: initializeState_Hide (daEnManholeChoropu_c::StateID_Hide) */
static void mhc_initializeState_Hide(GM_CTX) {
    I2_FN(0x80A61470u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A61498u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = MHC_BSS_8778;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A614B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 90;
        gm_set_u32(R(31) + 1528, R(0));
    } else {
        R(0) = 1;
        gm_set_u32(R(31) + 1528, R(0));
    }
    R(0) = gm_u32(R(31) + 1788);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 1316);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            return;
        }
    }
    R(3) = R(31) + 328;
    BL(0x80A614ECu, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(31) + 1544;
    BL(0x80A614F4u, hle_entry__9dBg_ctr_cFv);
    R(0) = 0;
    gm_set_u32(R(31) + 1788, R(0));
}

/* 0x80A61510: finalizeState_Hide (daEnManholeChoropu_c::StateID_Hide) */
static void mhc_finalizeState_Hide(GM_CTX) {
}

/* 0x80A61520: executeState_Hide (daEnManholeChoropu_c::StateID_Hide) */
static void mhc_executeState_Hide(GM_CTX) {
    I2_FN(0x80A61520u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x80A61548u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1544;
    BL(0x80A61550u, hle_calc__9dBg_ctr_cFv);
    R(3) = gm_u32(R(31) + 1528);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(31) + 1528, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = MHC_BSS_8678;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A6157Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A61590: initializeState_AppearLittle (daEnManholeChoropu_c::StateID_AppearLittle) */
static void mhc_initializeState_AppearLittle(GM_CTX) {
    I2_FN(0x80A61590u);
    gptr sp = gm_frame_sp;
    R(4) = MHC_DATA_AD70;
    NV_R(31, MHC_RO_2DA8);
    NV_R(29, R(3));
    R(3) = R(3) + 1348;
    BL(0x80A615C4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1416;
    R(4) = R(29) + 1352;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80A615DCu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, MHC_RO_2DCC);
    R(3) = R(29) + 1416;
    BL(0x80A615E8u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, MHC_RO_2DD4);
    R(3) = R(29) + 1352;
    R(4) = R(29) + 1416;
    BL(0x80A615F8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80430000u;
    R(3) = sp + 16;
    NV_R(30, gm_u32(D_80429D5C));
    R(4) = R(29) + 172;
    BL(0x80A6160Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = sp + 16;
    R(4) = 543;
    R(6) = 0;
    BL(0x80A61620u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    LFS(1, MHC_RO_2DD4);
    R(0) = 1;
    LFS(0, MHC_RO_2E18);
    STFS(R(29) + AC_SPEED_X, 1);
    STFS(R(29) + AC_SPEED_Y, 0);
    STFS(R(29) + AC_SPEED_Z, 1);
    gm_set_u32(R(29) + 864, R(0));
}

/* 0x80A61660: finalizeState_AppearLittle (daEnManholeChoropu_c::StateID_AppearLittle) */
static void mhc_finalizeState_AppearLittle(GM_CTX) {
}

/* 0x80A61670: executeState_AppearLittle (daEnManholeChoropu_c::StateID_AppearLittle) */
static void mhc_executeState_AppearLittle(GM_CTX) {
    I2_FN(0x80A61670u);
    int skip_80A61790 = 0;
    NV_R(31, MHC_RO_2DA8);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x80A616A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 1544;
    BL(0x80A616ACu, hle_calc__9dBg_ctr_cFv);
    R(3) = R(30);
    BL(0x80A616B4u, hle_fn_3_BDCD0);
    R(3) = R(30);
    R(4) = R(30) + 172;
    BL(0x80A616C0u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(4) = 0x80430000u;
    R(0) = rotl32(R(3), 1) & 0x1FEu;
    R(4) = D_8042C1A4;
    gm_set_u8(R(30) + 840, R(3));
    R(4) = (uint32_t)gm_s16(R(4) + R(0));
    R(3) = R(30) + 258;
    R(5) = 1024;
    BL(0x80A616E0u, hle_SmoothRotation__FPsss);
    R(0) = gm_u32(R(30) + 864);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (CR_BIT(ctx, 2)) skip_80A61790 = 1;
        if (!skip_80A61790) {
            return;
        }
    }
    if (!skip_80A61790) {
        R(3) = R(30);
        BL(0x80A61700u, hle_UpdateObjectPosBasedOnSpeedValues_real);
        LFS(1, MHC_RO_2E1C);
        LFS(0, R(30) + 1536);
        LFS(2, R(30) + AC_POS_Y);
        FS(0, F(1) + F(0));
        cr_fcmp(ctx, 0, F(2), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            R(3) = 20;
            R(0) = 2;
            STFS(R(30) + AC_POS_Y, 0);
            gm_set_u32(R(30) + 1528, R(3));
            gm_set_u32(R(30) + 864, R(0));
        }
        LFS(1, MHC_RO_2E20);
        LFS(0, R(30) + 1536);
        LFS(2, R(30) + AC_POS_Y);
        FS(0, F(1) + F(0));
        cr_fcmp(ctx, 0, F(2), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(0) = gm_u8(R(30) + 1316);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30) + 328;
            BL(0x80A61760u, hle_ActivePhysics_AddToList);
            LFS(0, MHC_RO_2E24);
            STFS(R(30) + 360, 0);
            return;
        }
        R(3) = R(30) + 1544;
        BL(0x80A61774u, hle_release__9dBg_ctr_cFv);
        R(3) = R(30) + 328;
        BL(0x80A6177Cu, hle_ActivePhysics_AddToList);
        LFS(0, MHC_RO_2DF0);
        R(0) = 1;
        STFS(R(30) + 360, 0);
        gm_set_u32(R(30) + 1788, R(0));
        return;
    }
    R(4) = gm_u32(R(30) + 1528);
    { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(30) + 1528, R(0));
    if (!CR_BIT(ctx, 1)) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = MHC_BSS_86B8;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A617C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A617E0: initializeState_Search (daEnManholeChoropu_c::StateID_Search) */
static void mhc_initializeState_Search(GM_CTX) {
    I2_FN(0x80A617E0u);
    gptr sp = gm_frame_sp;
    R(4) = MHC_DATA_AD78;
    NV_R(31, R(3));
    R(3) = R(3) + 1348;
    BL(0x80A61804u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1416;
    R(4) = R(31) + 1352;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80A6181Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80AD0000u;
    R(3) = R(31) + 1416;
    LFS(1, MHC_RO_2DCC);
    BL(0x80A6182Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(4) = 0x80AD0000u;
    R(3) = R(31) + 1352;
    LFS(1, MHC_RO_2DD4);
    R(4) = R(31) + 1416;
    BL(0x80A61840u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(0) = 1;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80A61860: finalizeState_Search (daEnManholeChoropu_c::StateID_Search) */
static void mhc_finalizeState_Search(GM_CTX) {
}

/* 0x80A61870: executeState_Search (daEnManholeChoropu_c::StateID_Search) */
static void mhc_executeState_Search(GM_CTX) {
    I2_FN(0x80A61870u);
    int skip_80A61900 = 0;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x80A61898u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1544;
    BL(0x80A618A0u, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x80A618A8u, hle_fn_3_BDCD0);
    R(3) = R(31);
    R(4) = R(31) + 172;
    BL(0x80A618B4u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(4) = 0x80430000u;
    R(0) = rotl32(R(3), 1) & 0x1FEu;
    R(4) = D_8042C1A4;
    gm_set_u8(R(31) + 840, R(3));
    R(4) = (uint32_t)gm_s16(R(4) + R(0));
    R(3) = R(31) + 258;
    R(5) = 1024;
    BL(0x80A618D4u, hle_SmoothRotation__FPsss);
    R(0) = gm_u32(R(31) + 864);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (CR_BIT(ctx, 2)) skip_80A61900 = 1;
        if (!skip_80A61900) {
            return;
        }
    }
    if (!skip_80A61900) {
        R(3) = 75;
        R(0) = 2;
        gm_set_u32(R(31) + 1528, R(3));
        gm_set_u32(R(31) + 864, R(0));
        return;
    }
    R(4) = gm_u32(R(31) + 1528);
    { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(31) + 1528, R(0));
    if (!CR_BIT(ctx, 1)) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = MHC_BSS_86F8;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A61934u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A61950: initializeState_AppearFull (daEnManholeChoropu_c::StateID_AppearFull) */
static void mhc_initializeState_AppearFull(GM_CTX) {
    I2_FN(0x80A61950u);
    gptr sp = gm_frame_sp;
    R(4) = MHC_DATA_AD80;
    NV_R(31, MHC_RO_2DA8);
    NV_R(29, R(3));
    R(3) = R(3) + 1348;
    BL(0x80A61984u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1416;
    R(4) = R(29) + 1352;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80A6199Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, MHC_RO_2DCC);
    R(3) = R(29) + 1416;
    BL(0x80A619A8u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, MHC_RO_2DD4);
    R(3) = R(29) + 1352;
    R(4) = R(29) + 1416;
    BL(0x80A619B8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80430000u;
    R(3) = sp + 16;
    NV_R(30, gm_u32(D_80429D5C));
    R(4) = R(29) + 172;
    BL(0x80A619CCu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = sp + 16;
    R(4) = 544;
    R(6) = 0;
    BL(0x80A619E0u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    LFS(3, MHC_RO_2DD4);
    R(3) = 1;
    LFS(2, MHC_RO_2E28);
    R(0) = 0;
    LFS(1, MHC_RO_2E2C);
    LFS(0, MHC_RO_2E30);
    STFS(R(29) + AC_SPEED_X, 3);
    STFS(R(29) + AC_SPEED_Y, 2);
    STFS(R(29) + AC_SPEED_Z, 3);
    gm_set_u32(R(29) + 864, R(3));
    STFS(R(29) + 276, 1);
    STFS(R(29) + 244, 3);
    STFS(R(29) + 248, 0);
    STFS(R(29) + 252, 3);
    gm_set_u8(R(29) + 1772, R(0));
}

/* 0x80A61A40: finalizeState_AppearFull (daEnManholeChoropu_c::StateID_AppearFull) */
static void mhc_finalizeState_AppearFull(GM_CTX) {
}

/* 0x80A61A50: executeState_AppearFull (daEnManholeChoropu_c::StateID_AppearFull) */
static void mhc_executeState_AppearFull(GM_CTX) {
    I2_FN(0x80A61A50u);
    int skip_80A61B44 = 0;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x80A61A78u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1544;
    BL(0x80A61A80u, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x80A61A88u, hle_fn_3_BDCD0);
    R(0) = gm_u32(R(31) + 864);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (CR_BIT(ctx, 2)) skip_80A61B44 = 1;
        if (!skip_80A61B44) {
            return;
        }
    }
    if (!skip_80A61B44) {
        R(3) = 0x80AD0000u;
        LFS(0, R(31) + 1536);
        LFS(1, MHC_RO_2E34);
        LFS(2, R(31) + AC_POS_Y);
        FS(1, F(1) + F(0));
        cr_fcmp(ctx, 0, F(2), F(1));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(31) + 1772);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = 0x80AD0000u;
                R(0) = 1;
                LFS(0, MHC_RO_2E08);
                STFS(R(31) + AC_POS_Y, 1);
                gm_set_u8(R(31) + 1772, R(0));
                STFS(R(31) + 280, 0);
            }
        }
        R(3) = R(31);
        BL(0x80A61AECu, hle_UpdateObjectPosBasedOnSpeedValues_real);
        R(0) = gm_u8(R(31) + 1772);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x80A61B00u, hle_fn_8006CE70);
        }
        R(3) = 0x80AD0000u;
        LFS(0, R(31) + 1536);
        LFS(1, MHC_RO_2E34);
        LFS(2, R(31) + AC_POS_Y);
        FS(0, F(1) + F(0));
        cr_fcmp(ctx, 0, F(2), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(0) = gm_u8(R(31) + 1772);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(3) = 15;
        R(0) = 2;
        STFS(R(31) + AC_POS_Y, 0);
        gm_set_u32(R(31) + 1528, R(3));
        gm_set_u32(R(31) + 864, R(0));
        return;
    }
    R(3) = gm_u32(R(31) + 1528);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(31) + 1528, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = MHC_BSS_8738;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A61B70u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A61B90: initializeState_Attack (daEnManholeChoropu_c::StateID_Attack) */
static void mhc_initializeState_Attack(GM_CTX) {
    I2_FN(0x80A61B90u);
    gptr sp = gm_frame_sp;
    R(4) = MHC_DATA_AD9C;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 840);
    R(3) = R(3) + 1348;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = MHC_DATA_AD88;
    }
    BL(0x80A61BC8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1416;
    R(4) = R(31) + 1352;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80A61BE0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80AD0000u;
    R(3) = R(31) + 1416;
    LFS(1, MHC_RO_2DCC);
    BL(0x80A61BF0u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(4) = 0x80AD0000u;
    R(3) = R(31) + 1352;
    LFS(1, MHC_RO_2DD4);
    R(4) = R(31) + 1416;
    BL(0x80A61C04u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(31);
    BL(0x80A61C0Cu, hle_fn_3_BDE90);
    gm_set_u32(R(31) + 1524, R(3));
    R(3) = R(31);
    BL(0x80A61C18u, hle_fn_3_BE2D0);
    gm_set_u32(R(31) + 1520, R(3));
    R(3) = R(31);
    BL(0x80A61C24u, hle_fn_3_BE540);
    R(4) = gm_u8(R(31) + 840);
    R(3) = R(31);
    R(5) = 0;
    R(0) = (uint32_t)-(int32_t)R(4);
    R(0) = R(0) | R(4);
    R(4) = rotl32(R(0), 1) & 0x1u;
    BL(0x80A61C40u, hle_fn_3_BE3B0);
    R(0) = 1;
    gm_set_u8(R(31) + 1796, R(0));
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80A61C60: finalizeState_Attack (daEnManholeChoropu_c::StateID_Attack) */
static void mhc_finalizeState_Attack(GM_CTX) {
}

/* 0x80A61C70: executeState_Attack (daEnManholeChoropu_c::StateID_Attack) */
static void mhc_executeState_Attack(GM_CTX) {
    I2_FN(0x80A61C70u);
    int skip_80A61D78 = 0;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x80A61C98u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1544;
    BL(0x80A61CA0u, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x80A61CA8u, hle_fn_3_BDCD0);
    R(0) = gm_u32(R(31) + 864);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (CR_BIT(ctx, 2)) skip_80A61D78 = 1;
        if (!skip_80A61D78) {
            return;
        }
    }
    if (!skip_80A61D78) {
        R(0) = 0;
        gm_set_u8(R(31) + 1796, R(0));
        R(3) = R(31) + 1416;
        BL(0x80A61CD0u, hle_getCurrentFrame__Q23m3d6banm_cFv);
        R(3) = 0x80AD0000u;
        LFS(0, MHC_RO_2E38);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(4) = gm_u8(R(31) + 840);
            R(3) = R(31);
            R(5) = 0;
            R(0) = (uint32_t)-(int32_t)R(4);
            R(0) = R(0) | R(4);
            R(4) = rotl32(R(0), 1) & 0x1u;
            BL(0x80A61CFCu, hle_fn_3_BE3B0);
            R(0) = 1;
            gm_set_u8(R(31) + 1796, R(0));
            return;
        }
        FU(1) = FU(0);
        R(3) = R(31) + 1416;
        BL(0x80A61D14u, hle_querySomething__Q23m3d6fanm_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(4) = gm_u8(R(31) + 840);
            R(3) = R(31);
            R(5) = 1;
            R(0) = (uint32_t)-(int32_t)R(4);
            R(0) = R(0) | R(4);
            R(4) = rotl32(R(0), 1) & 0x1u;
            BL(0x80A61D38u, hle_fn_3_BE3B0);
            R(4) = gm_u8(R(31) + 840);
            R(3) = R(31);
            R(0) = (uint32_t)-(int32_t)R(4);
            R(0) = R(0) | R(4);
            R(4) = rotl32(R(0), 1) & 0x1u;
            BL(0x80A61D50u, hle_fn_3_BE360);
            return;
        }
        R(3) = R(31) + 1416;
        BL(0x80A61D5Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(3) = 10;
        R(0) = 2;
        gm_set_u32(R(31) + 1528, R(3));
        gm_set_u32(R(31) + 864, R(0));
        return;
    }
    R(3) = gm_u32(R(31) + 1528);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(31) + 1528, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = MHC_BSS_8778;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A61DA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A61DC0: initializeState_Disappear (daEnManholeChoropu_c::StateID_Disappear) */
static void mhc_initializeState_Disappear(GM_CTX) {
    I2_FN(0x80A61DC0u);
    gptr sp = gm_frame_sp;
    R(4) = MHC_DATA_ADB0;
    NV_R(31, MHC_RO_2DA8);
    NV_R(30, R(3));
    R(3) = R(3) + 1348;
    BL(0x80A61DF0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1416;
    R(4) = R(30) + 1352;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80A61E08u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, MHC_RO_2E3C);
    R(3) = R(30) + 1416;
    BL(0x80A61E14u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, MHC_RO_2DD4);
    R(3) = R(30) + 1352;
    R(4) = R(30) + 1416;
    BL(0x80A61E24u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(3, MHC_RO_2DD4);
    R(0) = 0;
    LFS(2, MHC_RO_2E18);
    LFS(1, MHC_RO_2E40);
    LFS(0, MHC_RO_2E1C);
    STFS(R(30) + AC_SPEED_X, 3);
    STFS(R(30) + AC_SPEED_Y, 2);
    STFS(R(30) + AC_SPEED_Z, 3);
    STFS(R(30) + 276, 1);
    STFS(R(30) + 244, 3);
    STFS(R(30) + 248, 0);
    STFS(R(30) + 252, 3);
    gm_set_u8(R(30) + 1772, R(0));
}

/* 0x80A61E70: finalizeState_Disappear (daEnManholeChoropu_c::StateID_Disappear) */
static void mhc_finalizeState_Disappear(GM_CTX) {
}

/* 0x80A61E80: executeState_Disappear (daEnManholeChoropu_c::StateID_Disappear) */
static void mhc_executeState_Disappear(GM_CTX) {
    I2_FN(0x80A61E80u);
    gptr sp = gm_frame_sp;
    NV_R(31, MHC_RO_2DA8);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x80A61EB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 1544;
    BL(0x80A61EBCu, hle_calc__9dBg_ctr_cFv);
    R(3) = R(30);
    BL(0x80A61EC4u, hle_fn_3_BDCD0);
    LFS(1, MHC_RO_2E34);
    LFS(0, R(30) + 1536);
    LFS(2, R(30) + AC_POS_Y);
    FS(1, F(1) + F(0));
    cr_fcmp(ctx, 0, F(2), F(1));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(30) + 1772);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            LFS(0, MHC_RO_2E08);
            R(0) = 1;
            STFS(R(30) + AC_POS_Y, 1);
            gm_set_u8(R(30) + 1772, R(0));
            STFS(R(30) + 280, 0);
        }
    }
    R(3) = R(30);
    BL(0x80A61F08u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(0) = gm_u8(R(30) + 1772);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x80A61F1Cu, hle_fn_8006CE70);
    }
    LFS(1, R(30) + AC_POS_Y);
    LFS(0, R(30) + 1536);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(30) + 1772);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            STFS(R(30) + AC_POS_Y, 0);
            R(3) = R(30) + 1416;
            BL(0x80A61F48u, hle_isAnimationDone__Q23m3d6fanm_cFv);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                return;
            }
            LFS(1, MHC_RO_2E00);
            R(3) = 0x80B00000u;
            STFS(sp + 28, 1);
            R(3) = MHC_DATA_ADB8;
            LFS(2, MHC_RO_2E44);
            R(5) = sp + 16;
            STFS(sp + 32, 1);
            R(7) = sp + 28;
            LFS(0, MHC_RO_2E48);
            R(4) = 0;
            STFS(sp + 36, 1);
            R(6) = 0;
            LFS(1, R(30) + 1536);
            LFS(3, R(30) + 1532);
            FS(1, F(2) + F(1));
            STFS(sp + 16, 3);
            STFS(sp + 20, 1);
            STFS(sp + 24, 0);
            BL(0x80A61F9Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
            R(4) = 0x80430000u;
            R(3) = sp + 8;
            NV_R(31, gm_u32(D_80429D5C));
            R(4) = R(30) + 172;
            BL(0x80A61FB0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(31);
            R(5) = sp + 8;
            R(4) = 545;
            R(6) = 0;
            BL(0x80A61FC4u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = MHC_BSS_8638;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A61FE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    LFS(1, R(31) + 64);
    LFS(0, R(30) + 1536);
    LFS(2, R(30) + AC_POS_Y);
    FS(0, F(1) + F(0));
    cr_fcmp(ctx, 0, F(2), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(30) + 1316);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(30) + 328;
            BL(0x80A62014u, hle_removeFromList__13ActivePhysicsFv);
            R(3) = R(30) + 1544;
            BL(0x80A6201Cu, hle_entry__9dBg_ctr_cFv);
            R(0) = 0;
            gm_set_u32(R(30) + 1788, R(0));
        }
    }
}

/* 0x80A62040: initializeState_DieFumi (vtable + 0x16C) */
static void mhc_initializeState_DieFumi(GM_CTX) {
    I2_FN(0x80A62040u);
    gptr sp = gm_frame_sp;
    R(4) = MHC_DATA_ADCC;
    NV_R(31, MHC_RO_2DA8);
    NV_R(30, R(3));
    R(3) = R(3) + 1348;
    BL(0x80A62070u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1416;
    R(4) = R(30) + 1352;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80A62088u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, MHC_RO_2DCC);
    R(3) = R(30) + 1416;
    BL(0x80A62094u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, MHC_RO_2DD4);
    R(3) = R(30) + 1352;
    R(4) = R(30) + 1416;
    BL(0x80A620A4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(30);
    BL(0x80A620ACu, dieFumi_Begin__5dEn_cFv_800A1470);
    LFS(2, R(30) + 1044);
    R(3) = R(30);
    LFS(1, MHC_RO_2DE8);
    LFS(0, MHC_RO_2DD4);
    STFS(R(30) + AC_SPEED_X, 2);
    STFS(R(30) + AC_SPEED_Y, 1);
    STFS(R(30) + AC_SPEED_Z, 0);
    BL(0x80A620CCu, hle_fn_3_BDFC0);
    gm_set_u32(R(30) + 1792, R(3));
    R(3) = R(30);
    BL(0x80A620D8u, hle_fn_3_BE1E0);
    R(3) = R(30) + 1544;
    BL(0x80A620E0u, hle_release__9dBg_ctr_cFv);
}

/* 0x80A62100: finalizeState_DieFumi (vtable + 0x174) */
static void mhc_finalizeState_DieFumi(GM_CTX) {
    hle_fn_800A15F0(ctx, base); return;
}

/* 0x80A62110: executeState_DieFumi (vtable + 0x170) */
static void mhc_executeState_DieFumi(GM_CTX) {
    I2_FN(0x80A62110u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x80A62138u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A62140u, dieFumi_Execute__5dEn_cFv_800A1600);
}

/* 0x80A62160: initializeState_DieFall (vtable + 0x178) */
static void mhc_initializeState_DieFall(GM_CTX) {
    I2_FN(0x80A62160u);
    gptr sp = gm_frame_sp;
    R(4) = MHC_DATA_ADCC;
    NV_R(31, MHC_RO_2DA8);
    NV_R(30, R(3));
    R(3) = R(3) + 1348;
    BL(0x80A62190u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1416;
    R(4) = R(30) + 1352;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80A621A8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, MHC_RO_2DCC);
    R(3) = R(30) + 1416;
    BL(0x80A621B4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, MHC_RO_2DD4);
    R(3) = R(30) + 1352;
    R(4) = R(30) + 1416;
    BL(0x80A621C4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(2, R(30) + 1044);
    R(3) = R(30);
    LFS(1, MHC_RO_2DE8);
    LFS(0, MHC_RO_2DD4);
    STFS(R(30) + AC_SPEED_X, 2);
    STFS(R(30) + AC_SPEED_Y, 1);
    STFS(R(30) + AC_SPEED_Z, 0);
    BL(0x80A621E4u, hle_fn_3_BDFC0);
    gm_set_u32(R(30) + 1792, R(3));
    R(3) = R(30);
    BL(0x80A621F0u, hle_fn_3_BE230);
    R(3) = R(30) + 1544;
    BL(0x80A621F8u, hle_release__9dBg_ctr_cFv);
    R(3) = R(30);
    BL(0x80A62200u, hle_dieFall_Begin__5dEn_cFv);
}

/* 0x80A62220: finalizeState_DieFall (vtable + 0x180) */
static void mhc_finalizeState_DieFall(GM_CTX) {
    hle_dieFumi_End__5dEn_cFv(ctx, base); return;
}

/* 0x80A62230: executeState_DieFall (vtable + 0x17C) */
static void mhc_executeState_DieFall(GM_CTX) {
    I2_FN(0x80A62230u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x80A62258u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A62260u, dieFall_Execute__5dEn_cFv_800A1830);
}

/* 0x80A62280: initializeState_EatIn (vtable + 0x1CC) */
static void mhc_initializeState_EatIn(GM_CTX) {
    I2_FN(0x80A62280u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1796);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u8(R(3) + 840);
        R(5) = 0;
        R(0) = (uint32_t)-(int32_t)R(4);
        R(0) = R(0) | R(4);
        R(4) = rotl32(R(0), 1) & 0x1u;
        BL(0x80A622B8u, hle_fn_3_BE3B0);
    }
    R(3) = R(31) + 1544;
    BL(0x80A622C0u, hle_release__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x80A622C8u, hle_eatIn_Begin__5dEn_cFv);
}

/* 0x80A622E0: finalizeState_EatIn (vtable + 0x1D4) */
static void mhc_finalizeState_EatIn(GM_CTX) {
    I2_FN(0x80A622E0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1796);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + 1520);
        BL(0x80A62308u, hle_search__7fBase_cFUi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            BL(0x80A62314u, hle_Delete__7fBase_cFv);
        }
    }
    R(3) = R(31);
    BL(0x80A6231Cu, hle_eatIn_End__5dEn_cFv);
}

/* 0x80A62330: executeState_EatIn (vtable + 0x1D0) */
static void mhc_executeState_EatIn(GM_CTX) {
    I2_FN(0x80A62330u);
    NV_R(31, R(3));
    BL(0x80A62348u, eatIn_Execute__5dEn_cFv_800A81E0);
    R(0) = gm_u8(R(31) + 1796);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u8(R(31) + 840);
        R(3) = R(31);
        R(5) = 0;
        R(0) = (uint32_t)-(int32_t)R(4);
        R(0) = R(0) | R(4);
        R(4) = rotl32(R(0), 1) & 0x1u;
        BL(0x80A62370u, hle_fn_3_BE3B0);
    }
}

/* 0x80A62390: CreateIceActors (vtable + 0x22C) (dEn_c's slot: CreateIceActors) */
static void mhc_CreateIceActors(GM_CTX) {
    I2_FN(0x80A62390u);
    gptr sp = gm_frame_sp;
    R(4) = MHC_BSS_8738;
    NV_R(31, MHC_RO_2DA8);
    NV_R(30, R(3));
    LFS(3, MHC_RO_2DCC);
    LFS(4, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    R(3) = gm_u32(R(3) + 1800);
    FS(2, F(3) + F(2));
    LFS(0, MHC_RO_2E4C);
    R(12) = gm_u32(R(3) + 0);
    FS(0, F(1) - F(0));
    STFS(sp + 20, 4);
    R(12) = gm_u32(R(12) + 20);
    STFS(sp + 24, 0);
    STFS(sp + 28, 2);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A623F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(30) + 1796);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            LFS(2, MHC_RO_2E58);
            LFS(1, MHC_RO_2E5C);
            LFS(0, MHC_RO_2E00);
            STFS(sp + 8, 2);
            STFS(sp + 12, 1);
            STFS(sp + 16, 0);
        } else {
            R(0) = gm_u8(R(30) + 840);
            LFS(2, MHC_RO_2E50);
            LFS(1, MHC_RO_2E54);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            LFS(0, MHC_RO_2E4C);
            STFS(sp + 8, 2);
            STFS(sp + 12, 1);
            STFS(sp + 16, 0);
            if (CR_BIT(ctx, 2)) {
                LFS(1, sp + 20);
                LFS(0, MHC_RO_2E04);
                FS(0, F(1) - F(0));
                STFS(sp + 20, 0);
            } else {
                LFS(1, sp + 20);
                LFS(0, MHC_RO_2E04);
                FS(0, F(1) + F(0));
                STFS(sp + 20, 0);
            }
        }
    } else {
        LFS(2, MHC_RO_2E58);
        LFS(1, MHC_RO_2E5C);
        LFS(0, MHC_RO_2E00);
        STFS(sp + 8, 2);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
    }
    R(6) = 0;
    gm_set_u32(sp + 36, R(6));
    LFS(3, sp + 20);
    R(0) = 4096;
    gm_set_u32(sp + 40, R(6));
    R(3) = R(30) + 1156;
    LFS(2, sp + 24);
    R(4) = sp + 32;
    gm_set_u32(sp + 44, R(6));
    R(5) = 1;
    LFS(1, sp + 28);
    gm_set_u32(sp + 48, R(6));
    LFS(6, sp + 8);
    gm_set_u32(sp + 52, R(6));
    LFS(5, sp + 12);
    gm_set_u32(sp + 56, R(6));
    LFS(4, sp + 16);
    gm_set_u32(sp + 60, R(6));
    LFS(0, MHC_RO_2DD4);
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
    BL(0x80A62530u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    R(4) = 0x809B0000u;
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x80A6254Cu, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x80A62570: hitCallback_Ice (vtable + 0x134) */
static void mhc_hitCallback_Ice(GM_CTX) {
    I2_FN(0x80A62570u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A625A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    gm_set_u32(R(29) + 1800, R(3));
    R(3) = R(29);
    R(4) = R(30);
    R(5) = R(31);
    BL(0x80A625BCu, hle_collisionCat2_IceBall_15_YoshiIce__5dEn_cFP13ActivePhysicsP13ActivePhysics);
    R(3) = 1;
}

/* 0x80A625E0: initializeState_Ice (vtable + 0x1FC) */
static void mhc_initializeState_Ice(GM_CTX) {
    hle_ice_Begin__5dEn_cFv(ctx, base); return;
}

/* 0x80A625F0: finalizeState_Ice (vtable + 0x204) */
static void mhc_finalizeState_Ice(GM_CTX) {
    hle_ice_End__5dEn_cFv(ctx, base); return;
}

/* 0x80A62600: executeState_Ice (vtable + 0x200) */
static void mhc_executeState_Ice(GM_CTX) {
    I2_FN(0x80A62600u);
    R(4) = MHC_BSS_8738;
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1800);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A62630u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 1796);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(4) = gm_u8(R(31) + 840);
            R(3) = R(31);
            R(5) = 0;
            R(0) = (uint32_t)-(int32_t)R(4);
            R(0) = R(0) | R(4);
            R(4) = rotl32(R(0), 1) & 0x1u;
            BL(0x80A62660u, hle_fn_3_BE3B0);
        }
    }
    R(3) = R(31);
    BL(0x80A62668u, hle_ice_Execute__5dEn_cFv);
}

/* 0x80A62680: setDeathInfo_Quake (vtable + 0x144) */
static void mhc_setDeathInfo_Quake(GM_CTX) {
    I2_FN(0x80A62680u);
    NV_R(31, R(3));
    BL(0x80A62698u, OriginalPowBlockActivated_800A0C70);
    R(4) = 0x80AD0000u;
    R(3) = 0x80AD0000u;
    LFS(1, MHC_RO_2DD4);
    LFS(0, MHC_RO_2DE8);
    STFS(R(31) + 1044, 1);
    STFS(R(31) + 1048, 0);
}

/* 0x80A626D0: isQuakeDamage (vtable + 0x150) */
static void mhc_isQuakeDamage(GM_CTX) {
    R(3) = 1;
}

/* 0x80A626E0: dtor (vtable + 0x48) */
static void mhc_dtor(GM_CTX) {
    I2_FN(0x80A626E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1544;
        BL(0x80A62710u, hle___dt__9dBg_ctr_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x588u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A62720u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1352;
        R(4) = -1;
        BL(0x80A6272Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1320;
        R(4) = -1;
        BL(0x80A62738u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80A62744u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A62754u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80A62770: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, manholechoropu_static_init_62770: static initialiser of daEnManholeChoropu_c: its state objects Hide 0x80B18638, AppearLittle 0x80B18678, Search 0x80B186B8, AppearFull 0x80B186F8, Attack 0x80B18738, Disappear 0x80B18778, and the virtual states DieFall 0x80B187B4, DieFumi 0x80B187F4, EatIn 0x80B18834, Ice 0x80B18874 on dEn_c's, each named (0x80AFB1D8..) and registered for destruction) */
static void mhc_staticInit(GM_CTX) {
    I2_FN(0x80A62770u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B00000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, MHC_PROFILE);
    R(3) = MHC_PTMF;
    NV_R(25, gm_u32(MHC_PTMF));
    R(6) = MHC_PTMF + 12;
    R(5) = MHC_PTMF + 24;
    R(12) = gm_u32(MHC_PTMF + 4);
    NV_R(28, MHC_BSS_8628);
    R(11) = gm_u32(MHC_PTMF + 8);
    R(4) = MHC_STR_HIDE;
    R(10) = gm_u32(MHC_PTMF + 12);
    R(3) = MHC_BSS_8638;
    R(9) = gm_u32(MHC_PTMF + 16);
    R(8) = gm_u32(MHC_PTMF + 20);
    R(7) = gm_u32(MHC_PTMF + 24);
    R(6) = gm_u32(MHC_PTMF + 28);
    R(0) = gm_u32(MHC_PTMF + 32);
    gm_set_u32(sp + 332, R(25));
    gm_set_u32(sp + 336, R(12));
    gm_set_u32(sp + 340, R(11));
    gm_set_u32(sp + 344, R(10));
    gm_set_u32(sp + 348, R(9));
    gm_set_u32(sp + 352, R(8));
    gm_set_u32(sp + 356, R(7));
    gm_set_u32(sp + 360, R(6));
    gm_set_u32(sp + 364, R(0));
    BL(0x80A627F4u, hle___ct__12dStateBase_cFPCc);
    NV_R(31, 0x80B00000u);
    R(3) = MHC_BSS_8638;
    NV_R(25, gm_u32(sp + 356));
    NV_R(31, MHC_DATA_B39C);
    R(12) = gm_u32(sp + 360);
    NV_R(30, 0x80A60000u);
    R(11) = gm_u32(sp + 364);
    R(4) = D_80A62F60;
    R(10) = gm_u32(sp + 344);
    R(5) = MHC_BSS_8628;
    R(9) = gm_u32(sp + 348);
    R(8) = gm_u32(sp + 352);
    R(7) = gm_u32(sp + 332);
    R(6) = gm_u32(sp + 336);
    R(0) = gm_u32(sp + 340);
    gm_set_u32(MHC_BSS_8638, R(31));
    gm_set_u32(MHC_BSS_8644, R(25));
    gm_set_u32(MHC_BSS_8648, R(12));
    gm_set_u32(MHC_BSS_864C, R(11));
    gm_set_u32(MHC_BSS_8650, R(10));
    gm_set_u32(MHC_BSS_8654, R(9));
    gm_set_u32(MHC_BSS_8658, R(8));
    gm_set_u32(MHC_BSS_865C, R(7));
    gm_set_u32(MHC_BSS_8660, R(6));
    gm_set_u32(MHC_BSS_8664, R(0));
    BL(0x80A6285Cu, __register_global_object_809A2E40);
    R(3) = MHC_PTMF + 36;
    R(6) = MHC_PTMF + 48;
    R(5) = MHC_PTMF + 60;
    NV_R(25, gm_u32(MHC_PTMF + 36));
    R(12) = gm_u32(MHC_PTMF + 40);
    R(4) = MHC_STR_APPEARLITTLE;
    R(11) = gm_u32(MHC_PTMF + 44);
    R(3) = MHC_BSS_8678;
    R(10) = gm_u32(MHC_PTMF + 48);
    R(9) = gm_u32(MHC_PTMF + 52);
    R(8) = gm_u32(MHC_PTMF + 56);
    R(7) = gm_u32(MHC_PTMF + 60);
    R(6) = gm_u32(MHC_PTMF + 64);
    R(0) = gm_u32(MHC_PTMF + 68);
    gm_set_u32(sp + 296, R(25));
    gm_set_u32(sp + 300, R(12));
    gm_set_u32(sp + 304, R(11));
    gm_set_u32(sp + 308, R(10));
    gm_set_u32(sp + 312, R(9));
    gm_set_u32(sp + 316, R(8));
    gm_set_u32(sp + 320, R(7));
    gm_set_u32(sp + 324, R(6));
    gm_set_u32(sp + 328, R(0));
    BL(0x80A628BCu, hle___ct__12dStateBase_cFPCc);
    R(3) = MHC_BSS_8678;
    NV_R(25, gm_u32(sp + 320));
    R(12) = gm_u32(sp + 324);
    R(4) = D_80A62F60;
    R(11) = gm_u32(sp + 328);
    R(5) = MHC_BSS_8668;
    R(10) = gm_u32(sp + 308);
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
    gm_set_u32(MHC_BSS_8678, R(31));
    gm_set_u32(MHC_BSS_8684, R(25));
    gm_set_u32(MHC_BSS_8688, R(12));
    gm_set_u32(MHC_BSS_868C, R(11));
    gm_set_u32(MHC_BSS_8690, R(10));
    gm_set_u32(MHC_BSS_8694, R(9));
    gm_set_u32(MHC_BSS_8698, R(8));
    gm_set_u32(MHC_BSS_869C, R(7));
    gm_set_u32(MHC_BSS_86A0, R(6));
    gm_set_u32(MHC_BSS_86A4, R(0));
    BL(0x80A62918u, __register_global_object_809A2E40);
    R(3) = MHC_PTMF + 72;
    R(6) = MHC_PTMF + 84;
    R(5) = MHC_PTMF + 96;
    NV_R(25, gm_u32(MHC_PTMF + 72));
    R(12) = gm_u32(MHC_PTMF + 76);
    R(4) = MHC_STR_SEARCH;
    R(11) = gm_u32(MHC_PTMF + 80);
    R(3) = MHC_BSS_86B8;
    R(10) = gm_u32(MHC_PTMF + 84);
    R(9) = gm_u32(MHC_PTMF + 88);
    R(8) = gm_u32(MHC_PTMF + 92);
    R(7) = gm_u32(MHC_PTMF + 96);
    R(6) = gm_u32(MHC_PTMF + 100);
    R(0) = gm_u32(MHC_PTMF + 104);
    gm_set_u32(sp + 260, R(25));
    gm_set_u32(sp + 264, R(12));
    gm_set_u32(sp + 268, R(11));
    gm_set_u32(sp + 272, R(10));
    gm_set_u32(sp + 276, R(9));
    gm_set_u32(sp + 280, R(8));
    gm_set_u32(sp + 284, R(7));
    gm_set_u32(sp + 288, R(6));
    gm_set_u32(sp + 292, R(0));
    BL(0x80A62978u, hle___ct__12dStateBase_cFPCc);
    R(3) = MHC_BSS_86B8;
    NV_R(25, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = D_80A62F60;
    R(11) = gm_u32(sp + 292);
    R(5) = MHC_BSS_86A8;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
    gm_set_u32(MHC_BSS_86B8, R(31));
    gm_set_u32(MHC_BSS_86C4, R(25));
    gm_set_u32(MHC_BSS_86C8, R(12));
    gm_set_u32(MHC_BSS_86CC, R(11));
    gm_set_u32(MHC_BSS_86D0, R(10));
    gm_set_u32(MHC_BSS_86D4, R(9));
    gm_set_u32(MHC_BSS_86D8, R(8));
    gm_set_u32(MHC_BSS_86DC, R(7));
    gm_set_u32(MHC_BSS_86E0, R(6));
    gm_set_u32(MHC_BSS_86E4, R(0));
    BL(0x80A629D4u, __register_global_object_809A2E40);
    R(3) = MHC_PTMF + 108;
    R(6) = MHC_PTMF + 120;
    R(5) = MHC_PTMF + 132;
    NV_R(25, gm_u32(MHC_PTMF + 108));
    R(12) = gm_u32(MHC_PTMF + 112);
    R(4) = MHC_STR_APPEARFULL;
    R(11) = gm_u32(MHC_PTMF + 116);
    R(3) = MHC_BSS_86F8;
    R(10) = gm_u32(MHC_PTMF + 120);
    R(9) = gm_u32(MHC_PTMF + 124);
    R(8) = gm_u32(MHC_PTMF + 128);
    R(7) = gm_u32(MHC_PTMF + 132);
    R(6) = gm_u32(MHC_PTMF + 136);
    R(0) = gm_u32(MHC_PTMF + 140);
    gm_set_u32(sp + 224, R(25));
    gm_set_u32(sp + 228, R(12));
    gm_set_u32(sp + 232, R(11));
    gm_set_u32(sp + 236, R(10));
    gm_set_u32(sp + 240, R(9));
    gm_set_u32(sp + 244, R(8));
    gm_set_u32(sp + 248, R(7));
    gm_set_u32(sp + 252, R(6));
    gm_set_u32(sp + 256, R(0));
    BL(0x80A62A34u, hle___ct__12dStateBase_cFPCc);
    R(3) = MHC_BSS_86F8;
    NV_R(25, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = D_80A62F60;
    R(11) = gm_u32(sp + 256);
    R(5) = MHC_BSS_86E8;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(MHC_BSS_86F8, R(31));
    gm_set_u32(MHC_BSS_8704, R(25));
    gm_set_u32(MHC_BSS_8708, R(12));
    gm_set_u32(MHC_BSS_870C, R(11));
    gm_set_u32(MHC_BSS_8710, R(10));
    gm_set_u32(MHC_BSS_8714, R(9));
    gm_set_u32(MHC_BSS_8718, R(8));
    gm_set_u32(MHC_BSS_871C, R(7));
    gm_set_u32(MHC_BSS_8720, R(6));
    gm_set_u32(MHC_BSS_8724, R(0));
    BL(0x80A62A90u, __register_global_object_809A2E40);
    R(3) = MHC_PTMF + 144;
    R(6) = MHC_PTMF + 156;
    R(5) = MHC_PTMF + 168;
    NV_R(25, gm_u32(MHC_PTMF + 144));
    R(12) = gm_u32(MHC_PTMF + 148);
    R(4) = MHC_STR_ATTACK;
    R(11) = gm_u32(MHC_PTMF + 152);
    R(3) = MHC_BSS_8738;
    R(10) = gm_u32(MHC_PTMF + 156);
    R(9) = gm_u32(MHC_PTMF + 160);
    R(8) = gm_u32(MHC_PTMF + 164);
    R(7) = gm_u32(MHC_PTMF + 168);
    R(6) = gm_u32(MHC_PTMF + 172);
    R(0) = gm_u32(MHC_PTMF + 176);
    gm_set_u32(sp + 188, R(25));
    gm_set_u32(sp + 192, R(12));
    gm_set_u32(sp + 196, R(11));
    gm_set_u32(sp + 200, R(10));
    gm_set_u32(sp + 204, R(9));
    gm_set_u32(sp + 208, R(8));
    gm_set_u32(sp + 212, R(7));
    gm_set_u32(sp + 216, R(6));
    gm_set_u32(sp + 220, R(0));
    BL(0x80A62AF0u, hle___ct__12dStateBase_cFPCc);
    R(3) = MHC_BSS_8738;
    NV_R(25, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = D_80A62F60;
    R(11) = gm_u32(sp + 220);
    R(5) = MHC_BSS_8728;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(MHC_BSS_8738, R(31));
    gm_set_u32(MHC_BSS_8744, R(25));
    gm_set_u32(MHC_BSS_8748, R(12));
    gm_set_u32(MHC_BSS_874C, R(11));
    gm_set_u32(MHC_BSS_8750, R(10));
    gm_set_u32(MHC_BSS_8754, R(9));
    gm_set_u32(MHC_BSS_8758, R(8));
    gm_set_u32(MHC_BSS_875C, R(7));
    gm_set_u32(MHC_BSS_8760, R(6));
    gm_set_u32(MHC_BSS_8764, R(0));
    BL(0x80A62B4Cu, __register_global_object_809A2E40);
    R(3) = MHC_PTMF + 180;
    R(6) = MHC_PTMF + 192;
    R(5) = MHC_PTMF + 204;
    NV_R(25, gm_u32(MHC_PTMF + 180));
    R(12) = gm_u32(MHC_PTMF + 184);
    R(4) = MHC_STR_DISAPPEAR;
    R(11) = gm_u32(MHC_PTMF + 188);
    R(3) = MHC_BSS_8778;
    R(10) = gm_u32(MHC_PTMF + 192);
    R(9) = gm_u32(MHC_PTMF + 196);
    R(8) = gm_u32(MHC_PTMF + 200);
    R(7) = gm_u32(MHC_PTMF + 204);
    R(6) = gm_u32(MHC_PTMF + 208);
    R(0) = gm_u32(MHC_PTMF + 212);
    gm_set_u32(sp + 152, R(25));
    gm_set_u32(sp + 156, R(12));
    gm_set_u32(sp + 160, R(11));
    gm_set_u32(sp + 164, R(10));
    gm_set_u32(sp + 168, R(9));
    gm_set_u32(sp + 172, R(8));
    gm_set_u32(sp + 176, R(7));
    gm_set_u32(sp + 180, R(6));
    gm_set_u32(sp + 184, R(0));
    BL(0x80A62BACu, hle___ct__12dStateBase_cFPCc);
    R(3) = MHC_BSS_8778;
    NV_R(25, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = D_80A62F60;
    R(11) = gm_u32(sp + 184);
    R(5) = MHC_BSS_8768;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(MHC_BSS_8778, R(31));
    gm_set_u32(MHC_BSS_8784, R(25));
    gm_set_u32(MHC_BSS_8788, R(12));
    gm_set_u32(MHC_BSS_878C, R(11));
    gm_set_u32(MHC_BSS_8790, R(10));
    gm_set_u32(MHC_BSS_8794, R(9));
    gm_set_u32(MHC_BSS_8798, R(8));
    gm_set_u32(MHC_BSS_879C, R(7));
    gm_set_u32(MHC_BSS_87A0, R(6));
    gm_set_u32(MHC_BSS_87A4, R(0));
    BL(0x80A62C08u, __register_global_object_809A2E40);
    R(5) = MHC_DATA_B148;
    R(4) = MHC_DATA_B154;
    R(3) = MHC_DATA_B160;
    R(11) = gm_u32(MHC_DATA_B148);
    R(10) = gm_u32(MHC_DATA_B14C);
    NV_R(25, MHC_STR_DIEFALL);
    R(9) = gm_u32(MHC_DATA_B150);
    R(8) = gm_u32(MHC_DATA_B154);
    R(7) = gm_u32(MHC_DATA_B158);
    R(6) = gm_u32(MHC_DATA_B15C);
    R(5) = gm_u32(MHC_DATA_B160);
    R(4) = gm_u32(MHC_DATA_B164);
    R(0) = gm_u32(MHC_DATA_B168);
    gm_set_u32(sp + 116, R(11));
    gm_set_u32(sp + 120, R(10));
    gm_set_u32(sp + 124, R(9));
    gm_set_u32(sp + 128, R(8));
    gm_set_u32(sp + 132, R(7));
    gm_set_u32(sp + 136, R(6));
    gm_set_u32(sp + 140, R(5));
    gm_set_u32(sp + 144, R(4));
    gm_set_u32(sp + 148, R(0));
    BL(0x80A62C64u, hle_fn_3_C0280);
    NV_R(26, R(3));
    R(4) = R(25);
    R(3) = MHC_BSS_87B4;
    BL(0x80A62C74u, hle___ct__12dStateBase_cFPCc);
    R(3) = MHC_BSS_87B4;
    NV_R(25, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    NV_R(30, 0x80B00000u);
    R(11) = gm_u32(sp + 148);
    NV_R(30, MHC_DATA_B368);
    R(10) = gm_u32(sp + 128);
    NV_R(31, 0x80A60000u);
    R(9) = gm_u32(sp + 132);
    R(4) = D_80A62FC0;
    R(8) = gm_u32(sp + 136);
    R(5) = MHC_BSS_87A8;
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(MHC_BSS_87C0, R(25));
    gm_set_u32(MHC_BSS_87C4, R(12));
    gm_set_u32(MHC_BSS_87C8, R(11));
    gm_set_u32(MHC_BSS_87CC, R(10));
    gm_set_u32(MHC_BSS_87D0, R(9));
    gm_set_u32(MHC_BSS_87D4, R(8));
    gm_set_u32(MHC_BSS_87D8, R(7));
    gm_set_u32(MHC_BSS_87DC, R(6));
    gm_set_u32(MHC_BSS_87E0, R(0));
    gm_set_u32(MHC_BSS_87B4, R(30));
    gm_set_u32(MHC_BSS_87E4, R(26));
    BL(0x80A62CE0u, __register_global_object_809A2E40);
    R(5) = MHC_DATA_B16C;
    R(4) = MHC_DATA_B178;
    R(3) = MHC_DATA_B184;
    R(11) = gm_u32(MHC_DATA_B16C);
    R(10) = gm_u32(MHC_DATA_B170);
    NV_R(27, MHC_STR_DIEFUMI);
    R(9) = gm_u32(MHC_DATA_B174);
    R(8) = gm_u32(MHC_DATA_B178);
    R(7) = gm_u32(MHC_DATA_B17C);
    R(6) = gm_u32(MHC_DATA_B180);
    R(5) = gm_u32(MHC_DATA_B184);
    R(4) = gm_u32(MHC_DATA_B188);
    R(0) = gm_u32(MHC_DATA_B18C);
    gm_set_u32(sp + 80, R(11));
    gm_set_u32(sp + 84, R(10));
    gm_set_u32(sp + 88, R(9));
    gm_set_u32(sp + 92, R(8));
    gm_set_u32(sp + 96, R(7));
    gm_set_u32(sp + 100, R(6));
    gm_set_u32(sp + 104, R(5));
    gm_set_u32(sp + 108, R(4));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A62D3Cu, hle_fn_3_C0270);
    NV_R(25, R(3));
    R(4) = R(27);
    R(3) = MHC_BSS_87F4;
    BL(0x80A62D4Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = MHC_BSS_87F4;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = D_80A62FC0;
    R(11) = gm_u32(sp + 112);
    R(5) = MHC_BSS_87E8;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(MHC_BSS_8800, R(26));
    gm_set_u32(MHC_BSS_8804, R(12));
    gm_set_u32(MHC_BSS_8808, R(11));
    gm_set_u32(MHC_BSS_880C, R(10));
    gm_set_u32(MHC_BSS_8810, R(9));
    gm_set_u32(MHC_BSS_8814, R(8));
    gm_set_u32(MHC_BSS_8818, R(7));
    gm_set_u32(MHC_BSS_881C, R(6));
    gm_set_u32(MHC_BSS_8820, R(0));
    gm_set_u32(MHC_BSS_87F4, R(30));
    gm_set_u32(MHC_BSS_8824, R(25));
    BL(0x80A62DACu, __register_global_object_809A2E40);
    R(5) = MHC_DATA_B190;
    R(4) = MHC_DATA_B19C;
    R(3) = MHC_DATA_B1A8;
    R(11) = gm_u32(MHC_DATA_B190);
    R(10) = gm_u32(MHC_DATA_B194);
    NV_R(27, MHC_STR_EATIN);
    R(9) = gm_u32(MHC_DATA_B198);
    R(8) = gm_u32(MHC_DATA_B19C);
    R(7) = gm_u32(MHC_DATA_B1A0);
    R(6) = gm_u32(MHC_DATA_B1A4);
    R(5) = gm_u32(MHC_DATA_B1A8);
    R(4) = gm_u32(MHC_DATA_B1AC);
    R(0) = gm_u32(MHC_DATA_B1B0);
    gm_set_u32(sp + 44, R(11));
    gm_set_u32(sp + 48, R(10));
    gm_set_u32(sp + 52, R(9));
    gm_set_u32(sp + 56, R(8));
    gm_set_u32(sp + 60, R(7));
    gm_set_u32(sp + 64, R(6));
    gm_set_u32(sp + 68, R(5));
    gm_set_u32(sp + 72, R(4));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A62E08u, hle_fn_3_C0260);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = MHC_BSS_8834;
    BL(0x80A62E18u, hle___ct__12dStateBase_cFPCc);
    R(3) = MHC_BSS_8834;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80A62FC0;
    R(11) = gm_u32(sp + 76);
    R(5) = MHC_BSS_8828;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(MHC_BSS_8840, R(27));
    gm_set_u32(MHC_BSS_8844, R(12));
    gm_set_u32(MHC_BSS_8848, R(11));
    gm_set_u32(MHC_BSS_884C, R(10));
    gm_set_u32(MHC_BSS_8850, R(9));
    gm_set_u32(MHC_BSS_8854, R(8));
    gm_set_u32(MHC_BSS_8858, R(7));
    gm_set_u32(MHC_BSS_885C, R(6));
    gm_set_u32(MHC_BSS_8860, R(0));
    gm_set_u32(MHC_BSS_8834, R(30));
    gm_set_u32(MHC_BSS_8864, R(26));
    BL(0x80A62E78u, __register_global_object_809A2E40);
    R(5) = MHC_DATA_B1B4;
    R(4) = MHC_DATA_B1C0;
    R(3) = MHC_DATA_B1CC;
    R(11) = gm_u32(MHC_DATA_B1B4);
    R(10) = gm_u32(MHC_DATA_B1B8);
    NV_R(27, MHC_STR_ICE);
    R(9) = gm_u32(MHC_DATA_B1BC);
    R(8) = gm_u32(MHC_DATA_B1C0);
    R(7) = gm_u32(MHC_DATA_B1C4);
    R(6) = gm_u32(MHC_DATA_B1C8);
    R(5) = gm_u32(MHC_DATA_B1CC);
    R(4) = gm_u32(MHC_DATA_B1D0);
    R(0) = gm_u32(MHC_DATA_B1D4);
    gm_set_u32(sp + 8, R(11));
    gm_set_u32(sp + 12, R(10));
    gm_set_u32(sp + 16, R(9));
    gm_set_u32(sp + 20, R(8));
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    gm_set_u32(sp + 36, R(4));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A62ED4u, hle_fn_3_C0250);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = MHC_BSS_8874;
    BL(0x80A62EE4u, hle___ct__12dStateBase_cFPCc);
    R(3) = MHC_BSS_8874;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = D_80A62FC0;
    R(11) = gm_u32(sp + 40);
    R(5) = MHC_BSS_8868;
    R(10) = gm_u32(sp + 20);
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(MHC_BSS_8880, R(27));
    gm_set_u32(MHC_BSS_8884, R(12));
    gm_set_u32(MHC_BSS_8888, R(11));
    gm_set_u32(MHC_BSS_888C, R(10));
    gm_set_u32(MHC_BSS_8890, R(9));
    gm_set_u32(MHC_BSS_8894, R(8));
    gm_set_u32(MHC_BSS_8898, R(7));
    gm_set_u32(MHC_BSS_889C, R(6));
    gm_set_u32(MHC_BSS_88A0, R(0));
    gm_set_u32(MHC_BSS_8874, R(30));
    gm_set_u32(MHC_BSS_88A4, R(29));
    BL(0x80A62F44u, __register_global_object_809A2E40);
    R(11) = sp + 400;
}

/* 0x80A63020: a state's base StateID (sFStateVirtualID_c: returns lbl_80358004, 0x80358004) - (gm_en_enemies.c, manholechoropu_base_state_ice_63020: returns the dEn_c state 0x80358004, the base of daEnManholeChoropu_c's StateID_Ice) */
static void mhc_superID_Ice(GM_CTX) {
    R(3) = D_80358004;
}

/* 0x80A63030: a state's base StateID (sFStateVirtualID_c: returns lbl_80358084, 0x80358084) - (gm_en_enemies.c, manholechoropu_base_state_eatin_63030: returns the dEn_c state 0x80358084, the base of daEnManholeChoropu_c's StateID_EatIn) */
static void mhc_superID_EatIn(GM_CTX) {
    R(3) = D_80358084;
}

/* 0x80A63040: a state's base StateID (sFStateVirtualID_c: returns StateID_DieFumi__5dEn_c, 0x80357BB4) - (gm_en_enemies.c, manholechoropu_base_state_diefumi_63040: returns dEn_c::StateID_DieFumi 0x80357BB4) */
static void mhc_superID_DieFumi(GM_CTX) {
    R(3) = D_80357BB4;
}

/* 0x80A63050: a state's base StateID (sFStateVirtualID_c: returns StateID_DieFall__5dEn_c, 0x80357BF4) - (gm_en_enemies.c, manholechoropu_base_state_diefall_63050: returns dEn_c::StateID_DieFall 0x80357BF4) */
static void mhc_superID_DieFall(GM_CTX) {
    R(3) = D_80357BF4;
}

/* ================================================================== daEnMaruta_c (mrt, linked 0x80A63340-0x80A63C9F) */

/* 0x80A63340: the profile's build (EN_MARUTA): new daEnMaruta_c, its constructor inlined */
static void mrt_build(GM_CTX) {
    I2_FN(0x80A63340u);
    R(3) = 1512;
    BL(0x80A6335Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A6336Cu, hle___ct__5dEn_cFv);
        R(4) = 0x80B00000u;
        R(3) = R(30) + 1316;
        R(4) = MRT_VTABLE;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80A63380u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80A63390u, hle_fn_8016A2F0);
        R(4) = 0x80A60000u;
        R(5) = 0x80A60000u;
        R(3) = R(30) + 1360;
        R(6) = 12;
        R(4) = D_80A633E0;
        R(5) = D_80A633F0;
        R(7) = 12;
        BL(0x80A633B0u, __construct_array_802DC9A0);
        gm_set_u16(R(30) + 1504, R(31));
        gm_set_u8(R(30) + 1506, R(31));
    }
    R(3) = R(30);
}

/* 0x80A633E0: (by use) no calls */
static void mrt_f33E0(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 0, R(0));
}

/* 0x80A633F0: (by use) calls __dl */
static void mrt_f33F0(GM_CTX) {
    I2_FN(0x80A633F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 1)) {
            BL(0x80A63418u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80A63430: (by use) calls search, FrSqrt__Q24nw4r4mathFf, fn_801611C0 */
static void mrt_f3430(GM_CTX) {
    I2_FN(0x80A63430u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = gm_u32(R(3) + 4);
    BL(0x80A63468u, hle_search__7fBase_cFUi);
    R(0) = gm_u32(R(30) + 0);
    R(5) = 0x80AD0000u;
    gm_set_u32(R(29) + 0, R(0));
    R(4) = 0x80AD0000u;
    LFS(0, MRT_RO_2E7C);
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(30) + AC_POS_Y);
    FS(30, F(0) * F(0));
    LFS(0, MRT_RO_2E70);
    FS(31, F(2) - F(1));
    FS(1, F(31) * F(31));
    FS(30, F(30) - F(1));
    cr_fcmp(ctx, 0, F(30), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        FU(30) = FU(0);
    }
    R(3) = 0x80AD0000u;
    LFS(1, MRT_RO_2E70);
    cr_fcmp(ctx, 0, F(30), F(1));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2)) {
        FU(1) = FU(30);
        BL(0x80A634CCu, hle_FrSqrt__Q24nw4r4mathFf);
        FS(1, F(30) * F(1));
    }
    FU(2) = FU(31);
    BL(0x80A634D8u, hle_fn_801611C0);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(3) = (uint32_t)(int16_t)R(0);
    CR0(ctx, R(3));
    if (CR_BIT(ctx, 1)) {
        R(3) = 0;
    }
    R(0) = (uint32_t)gm_s16(R(31) + AC_ANGLE_X);
    R(3) = R(3) + R(0);
    gm_set_u16(R(29) + 8, R(3));
}

/* 0x80A63520: (by use) calls search, CosFIdx__Q24nw4r4mathFf, fn_80057D30 */
static void mrt_f3520(GM_CTX) {
    I2_FN(0x80A63520u);
    gptr sp = gm_frame_sp;
    int skip_80A6365C = 0;
    int skip_80A63660 = 0;
    NV_R(31, R(3));
    NV_R(29, 0x80AD0000u);
    R(3) = gm_u32(R(3) + 4);
    NV_R(29, MRT_RO_2E70);
    BL(0x80A63550u, hle_search__7fBase_cFUi);
    R(4) = 0x10000u;
    R(6) = gm_u16(R(3) + AC_ANGLE_X);
    R(5) = gm_u16(R(31) + FB_PROF_NAME);
    R(0) = R(4) - 1;
    NV_R(28, R(3));
    R(0) = R(0) - R(5);
    cr_cmp_u(ctx, 0, R(6), R(5));
    R(0) = R(6) + R(0);
    NV_R(30, R(0) & 0xFFFFu);
    if (!CR_BIT(ctx, 0)) {
        R(0) = R(6) - R(5);
        NV_R(30, R(0) & 0xFFFFu);
    }
    R(3) = gm_u32(R(31) + 0);
    BL(0x80A63588u, hle_search__7fBase_cFUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(27, R(3));
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u32(R(31) + 0, R(0));
    } else {
        LFS(2, R(3) + AC_POS_X);
        R(4) = 0x80AD0000u;
        LFS(0, R(28) + AC_POS_X);
        LFS(1, MRT_RO_2E74);
        FS(2, F(2) - F(0));
        LFS(0, MRT_RO_2E80);
        FS(0, F(1) * F(0));
        FU(1) = FU(2) & ~0x8000000000000000ull;
        F(1) = frsp(F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            R(0) = gm_u8(R(3) + 908);
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_u(ctx, 0, R(0), 0x2u);
                if (!CR_BIT(ctx, 2)) {
                    LFS(0, MRT_RO_2E70);
                    STFS(R(3) + AC_SPEED_Y, 0);
                }
            }
            R(0) = 0;
            gm_set_u32(R(31) + 0, R(0));
        } else {
            LFS(1, R(3) + AC_SPEED_Y);
            LFS(0, MRT_RO_2E70);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                R(0) = 0;
                gm_set_u32(R(31) + 0, R(0));
            } else {
                gm_set_u16(sp + 8, R(30));
                R(3) = 0x80AD0000u;
                R(4) = sp + 8;
                LFS(31, MRT_RO_2E7C);
                { uint32_t ea_ = R(4) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
                LFS(0, MRT_RO_2E78);
                FS(1, F(0) * F(1));
                BL(0x80A63630u, hle_CosFIdx__Q24nw4r4mathFf);
                FS(1, F(31) * F(1));
                LFS(0, R(28) + AC_POS_Y);
                R(0) = gm_u8(R(27) + 908);
                cr_cmp_u(ctx, 0, R(0), 0x1u);
                FS(1, F(0) + F(1));
                if (!CR_BIT(ctx, 2)) {
                    cr_cmp_u(ctx, 0, R(0), 0x2u);
                    if (!CR_BIT(ctx, 2)) skip_80A6365C = 1;
                }
                if (!skip_80A6365C) {
                    R(3) = R(27);
                    BL(0x80A63658u, hle_fn_80057D30);
                    skip_80A63660 = 1;
                }
                if (!skip_80A63660) {
                    STFS(R(27) + AC_POS_Y, 1);
                }
                cr_cmp_u(ctx, 0, R(30), 0x4000u);
                if (CR_BIT(ctx, 1)) {
                    R(0) = gm_u8(R(27) + 908);
                    cr_cmp_u(ctx, 0, R(0), 0x1u);
                    if (!CR_BIT(ctx, 2)) {
                        cr_cmp_u(ctx, 0, R(0), 0x2u);
                        if (!CR_BIT(ctx, 2)) {
                            LFS(0, MRT_RO_2E70);
                            STFS(R(27) + AC_SPEED_Y, 0);
                        }
                    }
                    R(0) = 0;
                    gm_set_u32(R(31) + 0, R(0));
                }
            }
        }
    }
    R(11) = sp + 48;
}

/* 0x80A636B0: create (vtable + 0x8) */
static void mrt_create(GM_CTX) {
    I2_FN(0x80A636B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, MRT_RO_2E70);
    NV_R(30, R(3));
    BL(0x80A636D4u, hle_fn_3_C09A0);
    R(3) = 0x80430000u;
    LFS(3, MRT_RO_2E70);
    LFS(0, D_8042BB08);
    R(4) = 0x80430000u;
    LFS(1, MRT_RO_2EAC);
    R(3) = R(30);
    LFS(2, D_8042BB0C);
    FS(0, F(1) + F(0));
    LFS(1, MRT_RO_2EA8);
    STFS(R(30) + AC_POS_Z, 3);
    STFS(R(30) + AC_SCALE_X, 1);
    STFS(R(30) + AC_SCALE_Y, 1);
    STFS(R(30) + AC_SCALE_Z, 1);
    STFS(sp + 8, 2);
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
    STFS(sp + 20, 0);
    STFS(R(30) + 800, 3);
    STFS(R(30) + 804, 3);
    STFS(R(30) + 824, 2);
    STFS(R(30) + 828, 2);
    STFS(R(30) + 832, 0);
    STFS(R(30) + 836, 0);
    BL(0x80A63734u, hle_fn_3_C0C70);
    R(4) = R(30);
    R(3) = R(30) + 328;
    R(5) = MRT_RO_2E84;
    BL(0x80A63744u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 328;
    BL(0x80A6374Cu, hle_ActivePhysics_AddToList);
    R(3) = 1;
}

/* 0x80A63770: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap */
static void mrt_f3770(GM_CTX) {
    I2_FN(0x80A63770u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80A637A4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = 0x80B00000u;
    R(3) = gm_u32(D_8042A038);
    NV_R(31, 0x80B00000u);
    R(5) = MRT_DATA_B3DC;
    R(4) = MRT_DATA_B3F4;
    R(3) = R(3) + 4;
    BL(0x80A637C4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(4) = MRT_DATA_B3F4;
    BL(0x80A637D4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1348;
    R(4) = sp + 8;
    R(5) = R(30) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A637F4u, hle_fn_8016A3A0);
    R(3) = R(30) + 1348;
    BL(0x80A637FCu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1316;
    BL(0x80A63804u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A63820: execute (vtable + 0x20) */
static void mrt_execute(GM_CTX) {
    I2_FN(0x80A63820u);
    NV_R(31, R(3));
    BL(0x80A63838u, hle_fn_3_C0D10);
    R(3) = R(31);
    R(4) = 0;
    BL(0x80A63844u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
}

/* 0x80A63860: draw (vtable + 0x2C) */
static void mrt_draw(GM_CTX) {
    I2_FN(0x80A63860u);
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
    BL(0x80A638B4u, hle_fn_80064AF0);
    LFS(1, sp + 28);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(3, sp + 36);
    BL(0x80A638C8u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 22);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A638DCu, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 20);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A638F0u, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A63904u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80A63910u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 220;
    BL(0x80A6391Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A63930u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A63950: (by use) referenced from 0x80AD2EA4 (a callback); 2 calls to the row's own */
static void mrt_callback_3950(GM_CTX) {
    I2_FN(0x80A63950u);
    gptr sp = gm_frame_sp;
    int skip_80A639FC = 0;
    NV_R(31, gm_u32(R(4) + 4));
    R(4) = 0x80AD0000u;
    NV_R(30, gm_u32(R(3) + 4));
    R(4) = MRT_RO_2E70;
    LFS(6, R(31) + AC_POS_X);
    LFS(3, R(30) + AC_POS_X);
    LFS(1, R(30) + AC_POS_Z);
    FS(0, F(6) - F(3));
    LFS(2, R(30) + AC_POS_Y);
    LFS(4, R(31) + AC_POS_Z);
    LFS(5, R(31) + AC_POS_Y);
    FU(7) = FU(0) & ~0x8000000000000000ull;
    STFS(sp + 20, 3);
    LFS(0, MRT_RO_2EB0);
    STFS(sp + 24, 2);
    F(3) = frsp(F(7));
    STFS(sp + 28, 1);
    cr_fcmp(ctx, 0, F(3), F(0));
    STFS(sp + 8, 6);
    STFS(sp + 12, 5);
    STFS(sp + 16, 4);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        LFS(0, MRT_RO_2EB4);
        FS(0, F(0) + F(2));
        cr_fcmp(ctx, 0, F(5), F(0));
        if (CR_BIT(ctx, 1)) {
            R(0) = gm_u8(R(31) + 908);
            R(3) = 1;
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_u(ctx, 0, R(0), 0x2u);
                if (!CR_BIT(ctx, 2)) skip_80A639FC = 1;
            }
            if (!skip_80A639FC) {
                LFS(1, R(31) + AC_SPEED_Y);
                LFS(0, MRT_RO_2E70);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 1)) {
                    R(3) = 0;
                }
            }
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(30);
                R(4) = R(31);
                BL(0x80A63A10u, hle_fn_3_C0CA0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(30);
                    R(4) = R(31);
                    BL(0x80A63A24u, hle_fn_3_C0CE0);
                }
            }
        }
    }
}

/* 0x80A63A40: (by use) no calls */
static void mrt_f3A40(GM_CTX) {
    R(0) = gm_u32(R(3) + 0);
    R(4) = R(3) + 1360;
    R(3) = R(3) + 1504;
    R(0) = R(0) | 0x0u;
    for (;;) {
        gm_set_u32(R(4) + 4, R(0));
        R(4) = R(4) + 12;
        cr_cmp_u(ctx, 0, R(4), R(3));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
}

/* 0x80A63A70: (by use) no calls */
static void mrt_f3A70(GM_CTX) {
    R(4) = gm_u32(R(4) + 0);
    R(5) = R(3) + 1360;
    R(3) = R(3) + 1504;
    R(0) = R(0) | 0x0u;
    for (;;) {
        R(0) = gm_u32(R(5) + 0);
        cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
            return;
        }
        R(5) = R(5) + 12;
        cr_cmp_u(ctx, 0, R(5), R(3));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = 1;
}

/* 0x80A63AB0: (by use) 1 call to the row's own */
static void mrt_f3AB0(GM_CTX) {
    R(5) = R(3) + 1360;
    R(3) = R(3) + 1504;
    for (;;) {
        R(0) = gm_u32(R(5) + 0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(5);
            hle_fn_3_C0660(ctx, base); return;
        }
        R(5) = R(5) + 12;
        cr_cmp_u(ctx, 0, R(5), R(3));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
}

/* 0x80A63AE0: (by use) calls cvtSndObjctPos, fn_801995A0; 1 call to the row's own */
static void mrt_f3AE0(GM_CTX) {
    I2_FN(0x80A63AE0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3) + 1504);
    NV_R(30, R(3) + 1360);
    NV_R(28, R(3));
    R(3) = 0;
    for (;;) {
        R(0) = gm_u32(R(30) + 0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30);
            BL(0x80A63B20u, hle_fn_3_C0750);
            R(3) = 1;
        }
        NV_R(30, R(30) + 12);
        cr_cmp_u(ctx, 0, R(30), R(31));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, (uint32_t)gm_s16(R(28) + 1504));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(29), 128);
        R(3) = R(29) + 2;
        if (!CR_BIT(ctx, 0)) {
            R(3) = R(29) + 4;
        }
        R(0) = 1;
        gm_set_u8(R(28) + 1506, R(0));
        NV_R(29, R(3));
    } else {
        R(0) = gm_u8(R(28) + 1506);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(29), 128);
            R(0) = 0;
            gm_set_u8(R(28) + 1506, R(0));
            if (CR_BIT(ctx, 0)) {
                NV_R(29, 128);
            }
        }
        NV_R(29, R(29) - 2);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if (CR_BIT(ctx, 0)) {
        NV_R(29, 0);
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(29), 2048);
        if (CR_BIT(ctx, 1)) {
            NV_R(29, 2048);
        }
    }
    R(3) = (uint32_t)gm_s16(R(28) + AC_ANGLE_X);
    R(0) = (uint32_t)(int16_t)R(29);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    R(0) = R(3) + R(0);
    gm_set_u16(R(28) + AC_ANGLE_X, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        NV_R(31, gm_u32(R(28) + 0));
        NV_R(30, gm_u32(D_80429D60));
        R(3) = sp + 8;
        R(4) = R(28) + 172;
        BL(0x80A63BCCu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(30);
        R(5) = R(31);
        R(6) = sp + 8;
        R(7) = (uint32_t)(int16_t)R(29);
        R(4) = 690;
        R(8) = 0;
        BL(0x80A63BE8u, fn_801995A0);
    }
    gm_set_u16(R(28) + 1504, R(29));
}

/* 0x80A63C10: dtor (vtable + 0x48) */
static void mrt_dtor(GM_CTX) {
    I2_FN(0x80A63C10u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80A60000u;
        R(5) = 12;
        R(4) = D_80A633F0;
        R(6) = 12;
        R(3) = R(3) + 1360;
        BL(0x80A63C4Cu, __destroy_arr_802DCA98);
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x80A63C58u, hle_fn_8016A340);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80A63C64u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80A63C70u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A63C80u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* ================================================================== daEnMaxUe_c (mu, linked 0x80A63CA0-0x80A6414F) */

/* 0x80A63CA0: the profile's build (EN_MAX_UE_LEFT): new daEnMaxUe_c (the unit's one class), its constructor inlined - (gm_en_enemies.c, en_80afb6b0_build_63ca0: build function in a profile of the plain dEn_c class with vtable 0x80AFB6B0 (used by profiles 0xEC-0xEF): allocates 1320 bytes, dEn_c constructor, that vtable; returns the object or 0) */
static void mu_build(GM_CTX) {
    I2_FN(0x80A63CA0u);
    R(3) = 1320;
    BL(0x80A63CB8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A63CC8u, hle___ct__5dEn_cFv);
        R(3) = MU_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(3));
    }
    R(3) = R(31);
}

/* 0x80A63CF0: the profile's build (EN_MAX_UE_RIGHT): new daEnMaxUe_c (the unit's one class), its constructor inlined - (gm_en_enemies.c, en_80afb6b0_build2_63cf0: a second build function identical to 0x80A63CA0, constants included: 1320 bytes, dEn_c constructor, vtable 0x80AFB6B0) */
static void mu_buildRight(GM_CTX) {
    I2_FN(0x80A63CF0u);
    R(3) = 1320;
    BL(0x80A63D08u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A63D18u, hle___ct__5dEn_cFv);
        R(3) = MU_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(3));
    }
    R(3) = R(31);
}

/* 0x80A63D40: the profile's build (EN_MAX_UE2_LEFT): new daEnMaxUe_c (the unit's one class), its constructor inlined */
static void mu_build2Left(GM_CTX) {
    I2_FN(0x80A63D40u);
    R(3) = 1320;
    BL(0x80A63D58u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A63D68u, hle___ct__5dEn_cFv);
        R(3) = MU_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(3));
    }
    R(3) = R(31);
}

/* 0x80A63D90: the profile's build (EN_MAX_UE2_RIGHT): new daEnMaxUe_c (the unit's one class), its constructor inlined */
static void mu_build2Right(GM_CTX) {
    I2_FN(0x80A63D90u);
    R(3) = 1320;
    BL(0x80A63DA8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A63DB8u, hle___ct__5dEn_cFv);
        R(3) = MU_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(3));
    }
    R(3) = R(31);
}

/* 0x80A63DE0: create (vtable + 0x8) - (gm_en_enemies.c, en_80afb6b0_create_63de0: create of the class 0x80AFB6B0: from the settings and the area rectangle (getAreaDataP for the area +841) builds a record of a point, four bounds, the rectangle and flags (by settings bits 28-31, 0x1000 and nybble 24-27); profiles 0xEC/0xEE register it with fn_8007D930 on the global 0x80429DD0 as kind 1 left of the position, 0xED/0xEF as kind 2 to the right (0xEE/0xEF add flag 0x8); then bit 0x1 of the byte at the pointer 0x80429D14; returns 1) */
static void mu_create(GM_CTX) {
    I2_FN(0x80A63DE0u);
    gptr sp = gm_frame_sp;
    int skip_80A64038 = 0;
    int skip_80A6408C = 0;
    R(7) = 0x43300000u;
    R(4) = 0x80430000u;
    NV_R(31, MU_RO_2EC0);
    { uint32_t ea_ = MU_RO_2ED0; FU(2) = ld64(base, ea_); }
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
    LFS(0, MU_RO_2EC0);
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
    BL(0x80A63E88u, hle_fn_8008E410);
    R(4) = gm_u16(R(3) + 2);
    R(0) = R(30) & 0xF0000000u;
    CR0(ctx, R(0));
    gm_set_u32(sp + 84, R(4));
    { uint32_t ea_ = MU_RO_2ED0; FU(3) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 80; FU(0) = ld64(base, ea_); }
    { uint32_t ea_ = MU_RO_2ED8; FU(2) = ld64(base, ea_); }
    FS(0, F(0) - F(3));
    LFS(1, MU_RO_2EC4);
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
    LFS(0, R(29) + AC_POS_Y);
    FS(1, F(1) * F(0));
    STFS(sp + 28, 1);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, MU_RO_2EC0);
        R(0) = R(30) & 0x1000u;
        CR0(ctx, R(0));
        R(0) = 16;
        FS(0, F(1) - F(0));
        STFS(sp + 24, 0);
        FS(0, F(0) - F(31));
        STFS(sp + 16, 0);
        R(4) = gm_u16(R(3) + 2);
        R(3) = gm_u16(R(3) + 6);
        R(3) = R(4) + R(3);
        gm_set_u16(sp + 72, R(0));
        R(3) = R(3) ^ 0x80000000u;
        gm_set_u32(sp + 84, R(3));
        { uint32_t ea_ = sp + 80; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(2));
        STFS(sp + 28, 0);
        STFS(sp + 20, 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = R(0) | 0x100u;
            gm_set_u16(sp + 72, R(0));
        }
    } else {
        R(0) = gm_u16(R(3) + 2);
        FS(0, F(1) + F(31));
        gm_set_u32(sp + 92, R(0));
        R(0) = R(30) & 0x1000u;
        CR0(ctx, R(0));
        R(0) = 32;
        { uint32_t ea_ = sp + 88; FU(1) = ld64(base, ea_); }
        STFS(sp + 20, 0);
        FS(0, F(1) - F(3));
        gm_set_u16(sp + 72, R(0));
        STFS(sp + 24, 0);
        STFS(sp + 16, 0);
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
    cr_cmp_u(ctx, 0, R(0), 0xECu);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(0), 0xEEu);
        if (!CR_BIT(ctx, 2)) skip_80A64038 = 1;
        if (!skip_80A64038) {
            R(0) = gm_u16(sp + 72);
            R(0) = R(0) | 0x8u;
            gm_set_u16(sp + 72, R(0));
        }
    }
    if (!skip_80A64038) {
        LFS(2, R(29) + AC_POS_X);
        R(3) = 0x80430000u;
        LFS(1, MU_RO_2EC8);
        R(4) = sp + 8;
        LFS(0, MU_RO_2ECC);
        R(7) = rotl32(R(30), 24) & 0xFu;
        FS(1, F(2) - F(1));
        STFS(sp + 12, 0);
        R(3) = gm_u32(D_80429DD0);
        R(6) = 1;
        STFS(sp + 8, 1);
        R(5) = gm_u8(R(29) + 841);
        BL(0x80A64038u, hle_fn_8007D930);
    }
    R(0) = gm_u16(R(29) + FB_PROF_NAME);
    cr_cmp_u(ctx, 0, R(0), 0xEDu);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(0), 0xEFu);
        if (!CR_BIT(ctx, 2)) skip_80A6408C = 1;
        if (!skip_80A6408C) {
            R(0) = gm_u16(sp + 72);
            R(0) = R(0) | 0x8u;
            gm_set_u16(sp + 72, R(0));
        }
    }
    if (!skip_80A6408C) {
        LFS(0, MU_RO_2ECC);
        R(3) = 0x80430000u;
        STFS(sp + 8, 0);
        R(4) = sp + 8;
        LFS(1, MU_RO_2EC8);
        R(7) = rotl32(R(30), 24) & 0xFu;
        LFS(0, R(29) + AC_POS_X);
        R(6) = 2;
        R(3) = gm_u32(D_80429DD0);
        FS(0, F(1) + F(0));
        STFS(sp + 12, 0);
        R(5) = gm_u8(R(29) + 841);
        BL(0x80A6408Cu, hle_fn_8007D930);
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

/* 0x80A640D0: execute (vtable + 0x20) - (gm_en_enemies.c, en_80afb6b0_execute_640d0: execute of the class 0x80AFB6B0: returns 1) */
static void mu_execute(GM_CTX) {
    R(3) = 1;
}

/* 0x80A640E0: draw (vtable + 0x2C) - (gm_en_enemies.c, en_80afb6b0_draw_640e0: draw of the class 0x80AFB6B0: returns 1) */
static void mu_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x80A640F0: dtor (vtable + 0x48) - (gm_en_enemies.c, en_80afb6b0_dtor_640f0: destructor of the class 0x80AFB6B0: dEn_c's destructor, freed when r4 > 0) */
static void mu_dtor(GM_CTX) {
    I2_FN(0x80A640F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80A6411Cu, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A6412Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* ================================================================== daEnMechaKoopa_c (mck, linked 0x80A64150-0x80A674AF) */

/* 0x80A64150: the profile's build (EN_MECHA_KOOPA): new daEnMechaKoopa_c, its constructor inlined */
static void mck_build(GM_CTX) {
    I2_FN(0x80A64150u);
    R(3) = 1536;
    BL(0x80A64170u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A64180u, hle___ct__5dEn_cFv);
        R(4) = 0x80B00000u;
        R(3) = R(30) + 1320;
        R(4) = MCK_VTABLE;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80A64194u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1348, R(31));
        R(3) = R(30) + 1352;
        BL(0x80A641A4u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1416);
        R(3) = R(29);
        BL(0x80A641B0u, hle___ct__Q23m3d6fanm_cFv);
        R(4) = 0x80AD0000u;
        R(3) = 0x80330000u;
        R(4) = MCK_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(4));
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 1472, R(3));
        R(3) = R(30) + 1484;
        gm_set_u32(R(30) + 1476, R(31));
        gm_set_u32(R(30) + 1480, R(31));
        BL(0x80A641D8u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(30) + 1472, R(3));
        gm_set_u32(R(30) + 1512, R(31));
    }
    R(3) = R(30);
}

/* 0x80A64210: CreateIceActors (vtable + 0x22C) (dEn_c's slot: CreateIceActors) */
static void mck_CreateIceActors(GM_CTX) {
    I2_FN(0x80A64210u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80B00000u;
    R(6) = 0x80AD0000u;
    R(5) = MCK_DATA_B940;
    R(7) = 0;
    R(4) = sp + 20;
    R(0) = gm_u8(R(3) + 1532);
    LFS(3, R(3) + AC_POS_Z);
    R(0) = (uint32_t)((int32_t)R(0) * 24);
    LFS(2, R(3) + AC_POS_X);
    LFS(1, R(3) + AC_POS_Y);
    R(3) = R(3) + 1156;
    STFS(sp + 8, 2);
    R(8) = R(5) + R(0);
    LFS(0, R(8) + 12);
    R(5) = 1;
    gm_set_u32(sp + 24, R(7));
    FS(1, F(1) + F(0));
    R(0) = gm_u8(R(8) + 21);
    gm_set_u32(sp + 32, R(7));
    LFS(4, R(8) + 8);
    gm_set_u32(sp + 28, R(7));
    LFS(5, R(8) + 4);
    gm_set_u32(sp + 44, R(7));
    LFS(6, R(8) + 0);
    gm_set_u32(sp + 40, R(7));
    LFS(0, MCK_RO_2F5C);
    gm_set_u32(sp + 36, R(7));
    gm_set_u32(sp + 48, R(7));
    gm_set_u32(sp + 52, R(7));
    gm_set_u32(sp + 56, R(7));
    gm_set_u32(sp + 60, R(7));
    gm_set_u32(sp + 64, R(7));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(7));
    gm_set_u32(sp + 76, R(7));
    STFS(sp + 12, 1);
    STFS(sp + 16, 3);
    gm_set_u32(sp + 20, R(0));
    STFS(sp + 24, 2);
    STFS(sp + 28, 1);
    STFS(sp + 32, 3);
    STFS(sp + 36, 6);
    STFS(sp + 40, 5);
    STFS(sp + 44, 4);
    STFS(sp + 48, 0);
    STFS(sp + 52, 0);
    STFS(sp + 56, 0);
    STFS(sp + 60, 0);
    STFS(sp + 64, 0);
    STFS(sp + 68, 0);
    STFS(sp + 72, 0);
    STFS(sp + 76, 0);
    BL(0x80A642F4u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    R(4) = 0x809B0000u;
    NV_R(31, R(3));
    R(3) = sp + 20;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x80A64310u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x80A64330: vf230 (vtable + 0x230) (dEn_c's slot: _vf230) */
static void mck_vf230(GM_CTX) {
    I2_FN(0x80A64330u);
    R(4) = MCK_DATA_B940;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1532);
    R(0) = (uint32_t)((int32_t)R(0) * 24);
    R(4) = R(4) + R(0);
    R(0) = gm_u8(R(4) + 20);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(31, R(4) + 16);
        R(3) = R(3) + 1416;
        FU(1) = FU(31);
        BL(0x80A6437Cu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
        FU(1) = FU(31);
        R(3) = R(31) + 1472;
        R(4) = 0;
        BL(0x80A6438Cu, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    }
}

/* 0x80A643B0: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. */
static void mck_f43B0(GM_CTX) {
    I2_FN(0x80A643B0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(4));
    NV_R(29, R(3));
    gm_set_u8(R(3) + 1532, R(4));
    R(4) = -1;
    R(3) = R(3) + 1320;
    R(5) = gm_u32(D_80377C48);
    BL(0x80A643F0u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = 0x80B00000u;
    R(3) = gm_u32(D_8042A038);
    NV_R(31, 0x80B00000u);
    R(5) = MCK_DATA_B9C0;
    R(4) = MCK_DATA_B9D8;
    R(3) = R(3) + 4;
    BL(0x80A64410u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1348, R(3));
    R(3) = R(29) + 1348;
    R(4) = MCK_DATA_B9D8;
    BL(0x80A64420u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1352;
    R(4) = sp + 24;
    R(5) = R(29) + 1320;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A64444u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1352;
    BL(0x80A6444Cu, hle_sub_80064BD0);
    R(4) = 0x80AD0000u;
    R(0) = rotl32(R(30), 2) & 0xFFFFFFFCu;
    R(4) = MCK_RO_2EF0;
    R(3) = R(29) + 1348;
    NV_R(30, gm_u32(R(4) + R(0)));
    R(4) = R(30);
    BL(0x80A64468u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    R(3) = R(29) + 1416;
    R(4) = sp + 20;
    R(5) = sp + 16;
    gm_set_u32(sp + 20, R(31));
    R(6) = R(29) + 1320;
    R(7) = 0;
    BL(0x80A64488u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(4) = R(30);
    R(3) = R(29) + 1348;
    BL(0x80A64494u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1472;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 1320;
    R(7) = 0;
    R(8) = 1;
    BL(0x80A644B8u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(3) = R(29) + 1320;
    BL(0x80A644C0u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A644E0: (by use) calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf, GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc, bindEntry__Q23m3d11anmTexPat_cFv .. */
static void mck_f44E0(GM_CTX) {
    I2_FN(0x80A644E0u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80AD0000u;
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(6) = MCK_RO_2EF0;
    FU(31) = FU(2);
    FU(30) = FU(1);
    NV_R(31, gm_u32(R(6) + R(0)));
    NV_R(30, R(5));
    NV_R(29, R(3));
    gm_set_u8(R(3) + 1532, R(4));
    R(4) = R(31);
    R(3) = R(3) + 1348;
    BL(0x80A64538u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(6) = R(30);
    R(3) = R(29) + 1416;
    R(4) = R(29) + 1352;
    R(5) = sp + 12;
    BL(0x80A64550u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FU(1) = FU(30);
    R(3) = R(29) + 1352;
    R(4) = R(29) + 1416;
    BL(0x80A64560u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    FU(1) = FU(31);
    R(3) = R(29) + 1416;
    BL(0x80A6456Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(4) = R(31);
    R(3) = R(29) + 1348;
    BL(0x80A64578u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(7) = R(30);
    R(3) = R(29) + 1472;
    R(4) = R(29) + 1352;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80A64594u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    NV_R(31, 0x80AD0000u);
    R(3) = R(29) + 1352;
    LFS(1, MCK_RO_2F5C);
    R(4) = R(29) + 1472;
    BL(0x80A645A8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, MCK_RO_2F5C);
    R(3) = R(29) + 1472;
    R(4) = 0;
    BL(0x80A645B8u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    FU(1) = FU(31);
    R(3) = R(29) + 1472;
    R(4) = 0;
    BL(0x80A645C8u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
}

/* 0x80A64600: (by use) calls fn_80097A20, fn_80064AF0, PSMTXTrans, applyRotationY, PSMTXConcat, applyRotationX ..; 2 virtual / pointer calls */
static void mck_f4600(GM_CTX) {
    I2_FN(0x80A64600u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 48, 2);
    STFS(sp + 52, 1);
    STFS(sp + 56, 0);
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
    gm_set_u16(sp + 16, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
    gm_set_u16(sp + 18, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    gm_set_u16(sp + 20, R(0));
    { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6465Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = MCK_BSS_89BC;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A64674u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(29);
        R(3) = sp + 36;
        R(5) = R(29) + 1516;
        BL(0x80A64694u, hle_fn_80097A20);
        LFS(1, sp + 40);
        LFS(0, sp + 44);
        LFS(2, sp + 36);
        STFS(sp + 52, 1);
        STFS(sp + 56, 0);
        STFS(sp + 48, 2);
        STFS(R(29) + AC_POS_X, 2);
        LFS(0, sp + 52);
        STFS(R(29) + AC_POS_Y, 0);
    }
    R(3) = sp + 48;
    R(4) = sp + 16;
    R(5) = 1;
    BL(0x80A646C8u, hle_fn_80064AF0);
    LFS(1, sp + 48);
    R(3) = R(29) + 124;
    LFS(2, sp + 52);
    LFS(3, sp + 56);
    BL(0x80A646DCu, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 18);
    R(3) = R(29) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A646F0u, hle_applyRotationY__4mMtxFPs);
    NV_R(30, 0x80B20000u);
    R(3) = sp + 112;
    NV_R(31, MCK_BSS_88D8);
    LFS(1, MCK_BSS_88D8);
    LFS(2, MCK_BSS_88DC);
    LFS(3, MCK_BSS_88E0);
    BL(0x80A6470Cu, PSMTXTrans_801C0BD0);
    R(3) = R(29) + 124;
    R(4) = sp + 112;
    R(5) = R(3);
    BL(0x80A6471Cu, PSMTXConcat_801C0540);
    R(0) = gm_u16(sp + 16);
    R(3) = R(29) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A64730u, hle_applyRotationX__4mMtxFPs);
    LFS(0, MCK_BSS_88E0);
    R(3) = sp + 64;
    LFS(1, MCK_BSS_88DC);
    FU(2) = FU(0) ^ 0x8000000000000000ull;
    LFS(0, MCK_BSS_88D8);
    FU(4) = FU(1) ^ 0x8000000000000000ull;
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    STFS(sp + 32, 2);
    F(3) = frsp(F(2));
    F(2) = frsp(F(4));
    STFS(sp + 24, 0);
    F(1) = frsp(F(0));
    STFS(sp + 28, 4);
    BL(0x80A64768u, PSMTXTrans_801C0BD0);
    R(3) = R(29) + 124;
    R(4) = sp + 64;
    R(5) = R(3);
    BL(0x80A64778u, PSMTXConcat_801C0540);
    R(3) = R(29) + 1352;
    R(4) = R(29) + 124;
    BL(0x80A64784u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(29) + 1352;
    R(4) = R(29) + 220;
    BL(0x80A64790u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(29) + 1352;
    R(4) = 0;
    BL(0x80A6479Cu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80A647C0: (by use) no calls */
static void mck_f47C0(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(4) = MCK_RO_2F60;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, R(4) + R(0));
    STFS(R(3) + 356, 0);
}

/* 0x80A647E0: (by use) calls getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130, createEffect */
static void mck_f47E0(GM_CTX) {
    I2_FN(0x80A647E0u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    R(3) = R(3) + 1352;
    R(5) = sp + 24;
    BL(0x80A647FCu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 24;
    R(4) = sp + 8;
    BL(0x80A64808u, hle_fn_8016F130);
    R(5) = 0x80B20000u;
    R(0) = gm_u8(MCK_BSS_8AF0);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        R(4) = 0x80B20000u;
        LFS(0, MCK_RO_2F68);
        R(3) = MCK_BSS_8AF4;
        R(0) = 1;
        STFS(MCK_BSS_8AF4, 0);
        STFS(MCK_BSS_8AF8, 0);
        STFS(MCK_BSS_8AFC, 0);
        gm_set_u8(MCK_BSS_8AF0, R(0));
    }
    R(3) = 0x80B00000u;
    R(7) = 0x80B20000u;
    R(3) = MCK_DATA_B9E8;
    R(5) = sp + 8;
    R(7) = MCK_BSS_8AF4;
    R(4) = 0;
    R(6) = 0;
    BL(0x80A6485Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x80A64870: (by use) calls getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130, createEffect */
static void mck_f4870(GM_CTX) {
    I2_FN(0x80A64870u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    R(3) = R(3) + 1352;
    R(5) = sp + 24;
    BL(0x80A6488Cu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 24;
    R(4) = sp + 8;
    BL(0x80A64898u, hle_fn_8016F130);
    R(3) = 0x80B00000u;
    R(5) = sp + 8;
    R(3) = MCK_DATA_B9F8;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x80A648B4u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x80A648D0: (by use) 1 virtual / pointer call */
static void mck_f48D0(GM_CTX) {
    I2_FN(0x80A648D0u);
    gptr sp = gm_frame_sp;
    R(11) = MCK_RO_2F70;
    R(10) = gm_u32(MCK_RO_2F70);
    NV_R(31, R(3));
    R(9) = gm_u32(MCK_RO_2F74);
    R(3) = R(4);
    R(12) = gm_u32(R(4) + FB_VTABLE);
    R(4) = gm_u32(MCK_RO_2F8C);
    gm_set_u32(sp + 36, R(4));
    R(0) = gm_u8(R(31) + 840);
    R(8) = gm_u32(MCK_RO_2F78);
    R(7) = gm_u32(MCK_RO_2F7C);
    R(6) = gm_u32(MCK_RO_2F80);
    R(5) = gm_u32(MCK_RO_2F84);
    R(4) = gm_u32(MCK_RO_2F88);
    R(12) = gm_u32(R(12) + 108);
    gm_set_u32(sp + 8, R(10));
    gm_set_u32(sp + 12, R(9));
    gm_set_u32(sp + 16, R(8));
    gm_set_u32(sp + 20, R(7));
    gm_set_u32(sp + 24, R(6));
    gm_set_u32(sp + 28, R(5));
    gm_set_u32(sp + 32, R(4));
    gm_set_u8(sp + 36, R(0));
    ctx->ctr = R(12);
    { ctx->lr = 0x80A64948u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(7) = gm_u8(R(3) + 0);
    R(6) = 1;
    LFS(2, sp + 12);
    LFS(3, sp + 8);
    LFS(1, sp + 16);
    LFS(0, sp + 20);
    R(5) = gm_u32(sp + 24);
    R(4) = gm_u32(sp + 28);
    R(3) = gm_u32(sp + 32);
    R(0) = gm_u8(sp + 36);
    gm_set_u8(R(31) + 1074, R(6));
    STFS(R(31) + 1044, 3);
    STFS(R(31) + 1048, 2);
    STFS(R(31) + 1052, 1);
    STFS(R(31) + 1056, 0);
    gm_set_u32(R(31) + 1060, R(5));
    gm_set_u32(R(31) + 1064, R(4));
    gm_set_u32(R(31) + 1068, R(3));
    gm_set_u8(R(31) + 1072, R(0));
    gm_set_u8(R(31) + 1073, R(7));
    gm_set_u8(sp + 37, R(7));
}

/* 0x80A649B0: (by use) calls CalculateDistanceFromActorsNextPosToFurthestPlayer */
static void mck_f49B0(GM_CTX) {
    I2_FN(0x80A649B0u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    BL(0x80A649C4u, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
}

/* 0x80A649E0: (by use) 1 call to the row's own */
static void mck_f49E0(GM_CTX) {
    I2_FN(0x80A649E0u);
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(1, MCK_RO_2F08);
    R(5) = 1;
    NV_R(31, R(3));
    LFS(2, MCK_RO_2F04);
    R(4) = 1;
    BL(0x80A64A10u, hle_fn_3_C1710);
    R(0) = 511;
    gm_set_u16(R(31) + 1528, R(0));
}

/* 0x80A64A30: (by use) calls doSpriteMovement, fn_80096F60, stuffRelatingToCollisions, isFoot, cvtSndObjctPos, startSound .. */
static void mck_f4A30(GM_CTX) {
    I2_FN(0x80A64A30u);
    gptr sp = gm_frame_sp;
    NV_R(31, MCK_RO_2EE0);
    NV_R(29, R(3));
    BL(0x80A64A58u, hle_doSpriteMovement);
    R(3) = R(29);
    BL(0x80A64A60u, hle_fn_80096F60);
    LFS(2, MCK_RO_2F94);
    NV_R(30, R(3));
    LFS(1, MCK_RO_2F90);
    R(3) = R(29);
    FU(3) = FU(2);
    BL(0x80A64A78u, hle_stuffRelatingToCollisions__5dEn_cFfff);
    R(3) = R(29) + 492;
    BL(0x80A64A80u, isFoot__5dBc_cFv_80070CB0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(29) + AC_SPEED_Y);
        LFS(0, MCK_RO_2F5C);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            R(4) = 0x80430000u;
            R(3) = sp + 8;
            NV_R(31, gm_u32(D_80429D5C));
            R(4) = R(29) + 172;
            BL(0x80A64AACu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(31);
            R(5) = sp + 8;
            R(4) = 523;
            R(6) = 0;
            BL(0x80A64AC0u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
        }
    }
    R(4) = R(30);
    R(3) = R(29) + 492;
    BL(0x80A64ACCu, checkHead__5dBc_cFUl_8006EF40);
    R(3) = R(29);
    BL(0x80A64AD4u, hle_fn_80097050);
}

/* 0x80A64AF0: (by use) calls cvtSndObjctPos, fn_80198660; 1 call to the row's own */
static void mck_f4AF0(GM_CTX) {
    I2_FN(0x80A64AF0u);
    gptr sp = gm_frame_sp;
    NV_R(28, R(3));
    NV_R(29, gm_u16(R(3) + 1528));
    R(0) = R(29) - 1;
    gm_set_u16(R(3) + 1528, R(0));
    cr_cmp_u(ctx, 0, R(0), 0x60u);
    if (!CR_BIT(ctx, 1)) {
        R(4) = 0x80430000u;
        NV_R(31, gm_u32(R(3) + 0));
        NV_R(30, gm_u32(D_80429D5C));
        R(3) = sp + 8;
        R(4) = R(28) + 172;
        BL(0x80A64B3Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(30);
        R(5) = R(31);
        R(6) = sp + 8;
        R(4) = 524;
        R(7) = 0;
        BL(0x80A64B54u, fn_80198660);
    }
    R(0) = R(29) - 1;
    cr_cmp_u(ctx, 0, R(0), 0x60u);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        R(4) = 0x80AD0000u;
        LFS(1, MCK_RO_2F08);
        R(3) = R(28);
        LFS(2, MCK_RO_2F04);
        R(4) = 2;
        R(5) = 0;
        BL(0x80A64B80u, hle_fn_3_C1710);
    }
    R(3) = R(29) - 1;
}

/* 0x80A64BB0: (by use) calls fn_800954D0, cvtSndObjctPos, startSound */
static void mck_f4BB0(GM_CTX) {
    I2_FN(0x80A64BB0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80AD0000u;
    R(4) = sp + 24;
    NV_R(31, R(3));
    LFS(3, R(3) + AC_POS_Y);
    LFS(0, R(3) + 212);
    LFS(2, R(3) + AC_POS_X);
    FS(3, F(3) + F(0));
    LFS(1, R(3) + 208);
    LFS(0, MCK_RO_2FB8);
    FS(1, F(2) + F(1));
    STFS(sp + 20, 3);
    STFS(sp + 16, 1);
    STFS(sp + 24, 1);
    STFS(sp + 28, 3);
    STFS(sp + 32, 0);
    BL(0x80A64C0Cu, hle_fn_800954D0);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(29, gm_u32(D_80429D5C));
    R(4) = R(31) + 172;
    BL(0x80A64C20u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(29);
    R(5) = sp + 8;
    R(4) = 379;
    R(6) = 0;
    BL(0x80A64C34u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(11) = 0x80AD0000u;
    NV_R(28, gm_u8(R(31) + 840));
    R(11) = MCK_RO_2F98;
    R(7) = 0x80430000u;
    R(0) = gm_u32(MCK_RO_2FB4);
    R(6) = 0x80430000u;
    gm_set_u32(sp + 68, R(0));
    R(5) = 0x80430000u;
    R(4) = 0x80430000u;
    R(0) = rotl32(R(28), 2) & 0xFFFFFFFCu;
    R(10) = gm_u32(MCK_RO_2FA8);
    R(7) = D_8042C1B0;
    R(9) = gm_u32(MCK_RO_2FAC);
    R(3) = 1;
    R(8) = gm_u32(MCK_RO_2FB0);
    LFS(3, R(7) + R(0));
    LFS(2, D_8042C2D4);
    LFS(1, D_8042C2D8);
    LFS(0, D_8042C2D0);
    R(0) = gm_u8(sp + 69);
    NV_R(29, gm_u32(MCK_RO_2F98));
    NV_R(30, gm_u32(MCK_RO_2F9C));
    R(12) = gm_u32(MCK_RO_2FA0);
    R(11) = gm_u32(MCK_RO_2FA4);
    gm_set_u32(sp + 40, R(29));
    gm_set_u32(sp + 44, R(30));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u8(R(31) + 1074, R(3));
    STFS(R(31) + 1044, 3);
    STFS(R(31) + 1048, 2);
    STFS(R(31) + 1052, 1);
    STFS(R(31) + 1056, 0);
    gm_set_u32(R(31) + 1060, R(10));
    gm_set_u32(R(31) + 1064, R(9));
    gm_set_u32(R(31) + 1068, R(8));
    gm_set_u8(R(31) + 1072, R(28));
    gm_set_u8(R(31) + 1073, R(0));
    gm_set_u8(sp + 68, R(28));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    STFS(sp + 40, 3);
    STFS(sp + 44, 2);
    STFS(sp + 48, 1);
    STFS(sp + 52, 0);
}

/* 0x80A64D10: create (vtable + 0x8) */
static void mck_create(GM_CTX) {
    I2_FN(0x80A64D10u);
    R(4) = 0;
    NV_R(31, MCK_RO_2EE0);
    NV_R(30, R(3));
    BL(0x80A64D38u, hle_fn_3_C15E0);
    LFS(4, MCK_RO_2F5C);
    R(4) = R(30);
    LFS(5, MCK_RO_2FBC);
    R(3) = R(30) + 492;
    LFS(1, MCK_RO_2FC8);
    R(5) = MCK_RO_2F1C;
    LFS(3, MCK_RO_2FC0);
    R(6) = MCK_RO_2F10;
    LFS(2, MCK_RO_2FC4);
    R(7) = MCK_RO_2F28;
    LFS(0, MCK_RO_2FCC);
    STFS(R(30) + AC_SCALE_X, 5);
    STFS(R(30) + AC_SCALE_Y, 5);
    STFS(R(30) + AC_SCALE_Z, 5);
    STFS(R(30) + 244, 4);
    STFS(R(30) + 248, 3);
    STFS(R(30) + 252, 4);
    STFS(R(30) + 800, 4);
    STFS(R(30) + 804, 2);
    STFS(R(30) + 792, 1);
    STFS(R(30) + 796, 1);
    STFS(R(30) + 208, 4);
    STFS(R(30) + 212, 0);
    STFS(R(30) + 216, 4);
    BL(0x80A64D9Cu, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    LFS(0, R(30) + AC_POS_X);
    R(4) = R(30);
    STFS(R(30) + 568, 0);
    R(3) = R(30) + 328;
    R(5) = MCK_RO_2F34;
    BL(0x80A64DB4u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30);
    R(4) = R(30) + 172;
    BL(0x80A64DC0u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(30) + 840, R(3));
    R(3) = R(30);
    BL(0x80A64DCCu, hle_fn_3_C19F0);
    R(3) = R(30) + 328;
    BL(0x80A64DD4u, hle_ActivePhysics_AddToList);
    R(0) = gm_u8(R(30) + 840);
    R(5) = 40;
    R(4) = 0x80B20000u;
    R(3) = MCK_RO_2F0C;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    gm_set_u8(R(30) + 1530, R(5));
    R(0) = (uint32_t)gm_s16(R(3) + R(0));
    R(3) = R(30);
    gm_set_u16(R(30) + AC_ANGLE_Y, R(0));
    R(4) = MCK_BSS_8900;
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A64E0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A64E30: execute (vtable + 0x20) */
static void mck_execute(GM_CTX) {
    I2_FN(0x80A64E30u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x80A64E4Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 1;
    } else {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A64E70u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31);
        BL(0x80A64E78u, hle_fn_3_C19F0);
        R(3) = R(31);
        BL(0x80A64E80u, hle_fn_80065110);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x80A64E90u, hle_fn_3_C1DE0);
            R(3) = 1;
        } else {
            R(3) = gm_u8(R(31) + 1531);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(3) - 1;
                gm_set_u8(R(31) + 1531, R(0));
            }
            R(3) = 1;
        }
    }
}

/* 0x80A64ED0: draw (vtable + 0x2C) */
static void mck_draw(GM_CTX) {
    I2_FN(0x80A64ED0u);
    { uint32_t ea_ = R(3) + 1352; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A64EECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A64F00: doDelete (vtable + 0x14) */
static void mck_doDelete(GM_CTX) {
    I2_FN(0x80A64F00u);
    NV_R(31, 0);
    NV_R(29, R(3));
    for (;;) {
        R(3) = R(31);
        BL(0x80A64F28u, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(3) + 10872);
            BL(0x80A64F3Cu, hle_search__7fBase_cFUi);
            cr_cmp_u(ctx, 0, R(3), R(29));
            if (CR_BIT(ctx, 2)) {
                R(3) = R(30);
                R(4) = R(29);
                BL(0x80A64F50u, hle_fn_8012E510);
            }
        }
        NV_R(31, R(31) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    BL(0x80A64F60u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(29) + 1340);
    cr_cmp_u(ctx, 0, R(0), R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + 1416);
        R(3) = R(29) + 1416;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A64F80u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 1352);
        R(3) = R(29) + 1352;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A64F94u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + 1472);
        R(3) = R(29) + 1472;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A64FA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80A64FD0: vf5C (vtable + 0x5C) (dEn_c's slot: _vf5C) */
static void mck_vf5C(GM_CTX) {
    hle_fn_3_C1830(ctx, base); return;
}

/* 0x80A64FE0: kill (vtable + 0x64) (dEn_c's slot: kill) */
static void mck_kill(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = MCK_BSS_8A40;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A65000: vf74 (vtable + 0x74) (dEn_c's slot: _vf74) */
static void mck_vf74(GM_CTX) {
    I2_FN(0x80A65000u);
    { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6501Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = MCK_BSS_8980;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A65034u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80A65050: itemPickedUp (vtable + 0x78) (dEn_c's slot: itemPickedUp) */
static void mck_itemPickedUp(GM_CTX) {
    I2_FN(0x80A65050u);
    NV_R(31, R(3));
    R(3) = R(4);
    R(12) = gm_u32(R(4) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A65078u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(3) = 0x80AD0000u;
    LFS(0, MCK_RO_2F5C);
    R(4) = 0x80B20000u;
    R(0) = (uint32_t)(int8_t)R(0);
    gm_set_u8(R(31) + 909, R(0));
    R(3) = R(31);
    R(4) = MCK_BSS_89BC;
    STFS(R(31) + 1516, 0);
    STFS(R(31) + 1520, 0);
    STFS(R(31) + 1524, 0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A650B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A650D0: Normal_VsEnHitCheck (vtable + 0xF4) */
static void mck_Normal_VsEnHitCheck(GM_CTX) {
    I2_FN(0x80A650D0u);
    gptr sp = gm_frame_sp;
    int skip_80A651F0 = 0;
    R(12) = gm_u32(R(3) + 916);
    NV_R(31, 0x80B20000u);
    NV_R(27, R(3));
    NV_R(28, R(4));
    R(12) = gm_u32(R(12) + 40);
    NV_R(29, R(5));
    NV_R(31, MCK_BSS_88D8);
    NV_R(30, gm_u32(R(5) + 4));
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A65110u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = MCK_BSS_89BC;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A65124u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(29) + 52);
        R(0) = R(0) & 0x200u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u16(R(30) + FB_PROF_NAME);
            cr_cmp_u(ctx, 0, R(0), 0xDDu);
            if (!CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(27) + FB_VTABLE);
                R(3) = R(27);
                R(4) = R(28);
                R(5) = R(29);
                R(12) = gm_u32(R(12) + 300);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A65168u; ppc_call_indirect(ctx, base, ctx->ctr); }
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(29) + 161);
                    R(0) = R(0) | 0x2u;
                    gm_set_u8(R(29) + 161, R(0));
                    R(11) = sp + 32;
                    return;
                }
            }
        }
    }
    R(12) = gm_u32(R(27) + 916);
    R(3) = R(27) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A65194u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = MCK_BSS_8900;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A651A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(27) + 840);
        LFS(1, R(28) + 92);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0x80AD0000u;
            LFS(0, MCK_RO_2F5C);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) skip_80A651F0 = 1;
        }
        if (!skip_80A651F0) {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(11) = sp + 32;
                return;
            }
            R(3) = 0x80AD0000u;
            LFS(0, MCK_RO_2F5C);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 0)) {
                R(11) = sp + 32;
                return;
            }
        }
        R(12) = gm_u32(R(27) + FB_VTABLE);
        R(3) = R(27);
        R(4) = MCK_BSS_8940;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A65208u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(11) = sp + 32;
        return;
    }
    R(3) = R(27);
    R(4) = R(28);
    R(5) = R(29);
    BL(0x80A6521Cu, spriteCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics_80095C10);
    R(11) = sp + 32;
}

/* 0x80A65240: Normal_VsPlHitCheck (vtable + 0xF8) */
static void mck_Normal_VsPlHitCheck(GM_CTX) {
    I2_FN(0x80A65240u);
    gptr sp = gm_frame_sp;
    int skip_80A65420 = 0;
    NV_R(29, gm_u32(R(5) + 4));
    NV_R(30, 0x80B20000u);
    NV_R(31, 0x80AD0000u);
    NV_R(25, R(3));
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    NV_R(26, R(4));
    NV_R(27, R(5));
    R(12) = gm_u32(R(12) + 108);
    NV_R(30, MCK_BSS_88D8);
    NV_R(31, MCK_RO_2EE0);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A65288u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(28, gm_u8(R(3) + 0));
    NV_R(28, (uint32_t)(int8_t)R(28));
    cr_cmp_u(ctx, 0, R(28), 0x4u);
    if (CR_BIT(ctx, 0)) {
        R(3) = gm_u32(R(29) + 10872);
        BL(0x80A652A0u, hle_search__7fBase_cFUi);
        cr_cmp_u(ctx, 0, R(3), R(25));
        if (!CR_BIT(ctx, 2)) {
            LFS(1, R(26) + 80);
            LFS(0, MCK_RO_2F5C);
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            R(0) = ctx->cr;
            R(12) = gm_u32(R(25) + 916);
            R(0) = rotl32(R(0), 3) & 0x1u;
            R(3) = R(25) + 916;
            R(0) = cntlzw(R(0));
            R(12) = gm_u32(R(12) + 40);
            NV_R(24, rotl32(R(0), 27) & 0xFFu);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A652DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = MCK_BSS_8980;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A652F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(25);
                R(4) = R(29);
                BL(0x80A6530Cu, hle_fn_80096330);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    LFS(2, MCK_RO_2F5C);
                    R(3) = R(25);
                    LFS(1, MCK_RO_2FD0);
                    R(4) = MCK_BSS_89BC;
                    LFS(0, MCK_RO_2FD4);
                    STFS(R(25) + 1516, 2);
                    STFS(R(25) + 1520, 1);
                    STFS(R(25) + 1524, 0);
                    R(12) = gm_u32(R(25) + FB_VTABLE);
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A65344u; ppc_call_indirect(ctx, base, ctx->ctr); }
                } else {
                    gm_set_u8(R(25) + 840, R(24));
                    R(3) = R(25);
                    BL(0x80A65354u, hle_fn_3_C1830);
                    R(3) = R(25);
                    BL(0x80A6535Cu, hle_fn_3_C1A10);
                    R(12) = gm_u32(R(25) + FB_VTABLE);
                    R(3) = R(25);
                    R(4) = MCK_BSS_8A40;
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A65374u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    gm_set_u8(R(25) + 909, R(28));
                }
            } else {
                R(12) = gm_u32(R(25) + 916);
                R(3) = R(25) + 916;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A65390u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = MCK_BSS_8A00;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A653A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(25) + 916);
                    R(3) = R(25) + 916;
                    R(12) = gm_u32(R(12) + 40);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A653C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(12) = gm_u32(R(3) + 0);
                    R(4) = MCK_BSS_8A40;
                    R(12) = gm_u32(R(12) + 20);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A653DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = (uint32_t)-(int32_t)R(3);
                    R(0) = R(0) | R(3);
                    R(0) = rotl32(R(0), 1) & 0x1u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) skip_80A65420 = 1;
                }
                if (!skip_80A65420) {
                    gm_set_u8(R(25) + 840, R(24));
                    R(3) = R(25);
                    BL(0x80A653F8u, hle_fn_3_C1830);
                    R(3) = R(25);
                    BL(0x80A65400u, hle_fn_3_C1A10);
                    R(12) = gm_u32(R(25) + FB_VTABLE);
                    R(3) = R(25);
                    R(4) = MCK_BSS_8A40;
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A65418u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    gm_set_u8(R(25) + 909, R(28));
                    R(11) = sp + 48;
                    return;
                }
                R(12) = gm_u32(R(25) + 916);
                R(3) = R(25) + 916;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A65434u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = MCK_BSS_89BC;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A65448u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(25);
                    R(4) = R(26);
                    R(5) = R(27);
                    R(6) = 0;
                    BL(0x80A6546Cu, hle_usedForDeterminingStatePress_or_playerCollision);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
                    if (!CR_BIT(ctx, 2)) {
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
                        if (!CR_BIT(ctx, 2)) {
                            R(11) = sp + 48;
                            return;
                        }
                    }
                    R(3) = R(25);
                    R(4) = R(29);
                    BL(0x80A65488u, hle_fn_3_C1B00);
                } else {
                    R(3) = R(25);
                    R(4) = R(26);
                    R(5) = R(27);
                    R(6) = 0;
                    BL(0x80A654A0u, hle_usedForDeterminingStatePress_or_playerCollision);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(3) = R(25);
                        R(4) = R(26);
                        R(5) = R(27);
                        BL(0x80A654B8u, hle_playerCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics);
                    } else {
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
                        if (!CR_BIT(ctx, 2)) {
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
                            if (!CR_BIT(ctx, 2)) {
                                R(11) = sp + 48;
                                return;
                            }
                        }
                        R(4) = 0x80430000u;
                        R(3) = sp + 8;
                        NV_R(26, gm_u32(D_80429D5C));
                        R(4) = R(25) + 172;
                        BL(0x80A654E0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                        R(3) = R(26);
                        R(5) = sp + 8;
                        R(4) = 522;
                        R(6) = 0;
                        BL(0x80A654F4u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
                        R(3) = R(25);
                        BL(0x80A654FCu, hle_fn_3_C1830);
                        R(3) = R(25);
                        BL(0x80A65504u, hle_fn_3_C1A10);
                        LFS(0, MCK_RO_2F5C);
                        R(0) = 25;
                        gm_set_u8(R(25) + 1531, R(0));
                        R(3) = R(25);
                        STFS(R(25) + AC_SPEED_X, 0);
                        STFS(R(25) + AC_SPEED_Y, 0);
                        STFS(R(25) + AC_SPEED_Z, 0);
                        BL(0x80A65524u, hle_fn_3_C1C10);
                        R(12) = gm_u32(R(25) + FB_VTABLE);
                        R(3) = R(25);
                        R(4) = MCK_BSS_8980;
                        R(12) = gm_u32(R(12) + 212);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80A6553Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
            }
        }
    }
    R(11) = sp + 48;
}

/* 0x80A65560: hitCallback_Spin (vtable + 0x10C) */
static void mck_hitCallback_Spin(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 280);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A65570: hitCallback_HipAttk (vtable + 0x118) */
static void mck_hitCallback_HipAttk(GM_CTX) {
    I2_FN(0x80A65570u);
    gptr sp = gm_frame_sp;
    int skip_80A656E0 = 0;
    NV_R(27, gm_u32(R(5) + 4));
    NV_R(30, 0x80B20000u);
    NV_R(28, R(3));
    R(12) = gm_u32(R(27) + FB_VTABLE);
    R(3) = R(27);
    NV_R(30, MCK_BSS_88D8);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A655A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(29, gm_u8(R(3) + 0));
    NV_R(29, (uint32_t)(int8_t)R(29));
    cr_cmp_u(ctx, 0, R(29), 0x4u);
    if (!CR_BIT(ctx, 0)) {
        R(3) = 1;
    } else {
        R(0) = rotl32(R(29), 1) & 0xFFFFFFFEu;
        NV_R(31, R(28) + R(0));
        R(0) = gm_u16(R(31) + 1284);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = 1;
        } else {
            LFS(3, R(27) + AC_POS_X);
            LFS(2, R(27) + 208);
            LFS(1, R(28) + AC_POS_X);
            LFS(0, R(28) + 208);
            FS(2, F(3) + F(2));
            FS(1, F(1) + F(0));
            BL(0x80A655F8u, hle_fn_80064A30);
            gm_set_u8(R(28) + 840, R(3));
            R(3) = R(28) + 916;
            R(12) = gm_u32(R(28) + 916);
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A65610u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = MCK_BSS_8900;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A65624u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(28) + 916);
                R(3) = R(28) + 916;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A65648u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = MCK_BSS_8940;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A6565Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(28) + 916);
                    R(3) = R(28) + 916;
                    R(12) = gm_u32(R(12) + 40);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A65680u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(12) = gm_u32(R(3) + 0);
                    R(4) = MCK_BSS_8A80;
                    R(12) = gm_u32(R(12) + 20);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A65694u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = (uint32_t)-(int32_t)R(3);
                    R(0) = R(0) | R(3);
                    R(0) = rotl32(R(0), 1) & 0x1u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) skip_80A656E0 = 1;
                }
            }
            if (!skip_80A656E0) {
                R(3) = R(27);
                BL(0x80A656ACu, calcPlComboCnt__10dEnCombo_cFP8dActor_c_8009F690);
                R(4) = R(3);
                R(3) = R(28) + 1296;
                BL(0x80A656B8u, getComboScore__10dEnCombo_cFi_8009F710);
                R(6) = 0x80430000u;
                R(7) = 0x80430000u;
                LFS(1, D_8042CC88);
                R(4) = 0x80430000u;
                R(5) = R(3);
                R(3) = gm_u32(D_8042A050);
                LFS(2, D_8042CC8C);
                R(4) = R(28);
                R(6) = R(29);
                BL(0x80A656E0u, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
            }
            R(0) = 16;
            gm_set_u16(R(31) + 1284, R(0));
            R(3) = R(28);
            BL(0x80A656F0u, hle_fn_3_C1830);
            R(3) = R(28);
            BL(0x80A656F8u, hle_fn_3_C1AA0);
            R(12) = gm_u32(R(28) + FB_VTABLE);
            R(3) = R(28);
            R(4) = MCK_BSS_8A40;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A65710u; ppc_call_indirect(ctx, base, ctx->ctr); }
            gm_set_u8(R(28) + 909, R(29));
            R(3) = 1;
        }
    }
    R(11) = sp + 32;
}

/* 0x80A65730: hitCallback_Shell (vtable + 0x12C) */
static void mck_hitCallback_Shell(GM_CTX) {
    I2_FN(0x80A65730u);
    gptr sp = gm_frame_sp;
    NV_R(25, gm_u32(R(5) + 4));
    NV_R(28, R(3));
    LFS(1, R(3) + AC_POS_X);
    NV_R(26, R(4));
    LFS(0, R(3) + 208);
    LFS(3, R(25) + AC_POS_X);
    LFS(2, R(25) + 208);
    FS(1, F(1) + F(0));
    FS(2, F(3) + F(2));
    BL(0x80A6576Cu, hle_fn_80064A30);
    NV_R(30, R(3) & 0xFFu);
    R(3) = R(28);
    R(4) = R(25);
    BL(0x80A6577Cu, hle_fn_80026C00);
    NV_R(31, R(3));
    R(3) = R(28);
    R(4) = R(26);
    R(5) = R(25);
    BL(0x80A65790u, hle_fn_80026CA0);
    cr_cmp_u(ctx, 0, R(31), 0x4u);
    NV_R(29, -1);
    if (CR_BIT(ctx, 0)) {
        R(0) = gm_u32(R(28) + 1296);
        R(3) = 0;
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (CR_BIT(ctx, 2)) {
            R(3) = 1;
        }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(4) = gm_u32(R(25) + 308);
        R(0) = R(0) | R(3);
        R(3) = R(25);
        R(5) = rotl32(R(0), 1) & 0x1u;
        BL(0x80A657C8u, hle_fn_80065B80);
        R(3) = gm_u32(R(25) + 308);
        R(0) = R(3) + 1;
        gm_set_u32(R(25) + 308, R(0));
        cr_cmp_s(ctx, 0, (int32_t)R(0), 8);
        if (!CR_BIT(ctx, 0)) {
            R(0) = 8;
            gm_set_u32(R(25) + 308, R(0));
        }
        R(4) = gm_u32(R(25) + 308);
        R(3) = R(28) + 1296;
        BL(0x80A657F0u, getComboScore__10dEnCombo_cFi_8009F710);
        NV_R(29, R(3));
    } else {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(25, gm_u32(D_80429D5C));
        R(4) = R(28) + 172;
        BL(0x80A6580Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(25);
        R(5) = sp + 8;
        R(4) = 379;
        R(6) = 0;
        BL(0x80A65820u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    }
    R(3) = 0x80AD0000u;
    { uint32_t ea_ = MCK_RO_2FD8; R(25) = gm_u32(ea_); R(3) = ea_; }
    R(7) = 0x80430000u;
    R(6) = 0x80430000u;
    R(11) = gm_u32(R(3) + 16);
    R(5) = 0x80430000u;
    R(10) = gm_u32(R(3) + 24);
    R(4) = 0x80430000u;
    NV_R(26, gm_u32(R(3) + 4));
    R(0) = 1;
    NV_R(27, gm_u32(R(3) + 8));
    R(8) = rotl32(R(30), 2) & 0x3FCu;
    R(7) = D_8042C1B0;
    R(12) = gm_u32(R(3) + 12);
    R(9) = gm_u32(R(3) + 28);
    R(3) = 1;
    gm_set_u32(sp + 44, R(9));
    LFS(3, R(7) + R(8));
    LFS(2, D_8042C2D4);
    LFS(1, D_8042C2D8);
    LFS(0, D_8042C2D0);
    gm_set_u32(sp + 16, R(25));
    gm_set_u32(sp + 20, R(26));
    gm_set_u32(sp + 24, R(27));
    gm_set_u32(sp + 28, R(12));
    gm_set_u8(R(28) + 1074, R(0));
    STFS(R(28) + 1044, 3);
    STFS(R(28) + 1048, 2);
    STFS(R(28) + 1052, 1);
    STFS(R(28) + 1056, 0);
    gm_set_u32(R(28) + 1060, R(11));
    gm_set_u32(sp + 32, R(11));
    gm_set_u32(R(28) + 1064, R(29));
    gm_set_u32(R(28) + 1068, R(10));
    gm_set_u8(R(28) + 1072, R(30));
    gm_set_u8(R(28) + 1073, R(31));
    gm_set_u32(sp + 40, R(10));
    STFS(sp + 16, 3);
    STFS(sp + 20, 2);
    STFS(sp + 24, 1);
    STFS(sp + 28, 0);
    gm_set_u32(sp + 36, R(29));
    gm_set_u8(sp + 44, R(30));
    gm_set_u8(sp + 45, R(31));
    R(11) = sp + 80;
}

/* 0x80A658F0: hitCallback_Fire (vtable + 0x130) */
static void mck_hitCallback_Fire(GM_CTX) {
    I2_FN(0x80A658F0u);
    BL(0x80A65900u, fn_80097E50);
    R(3) = 1;
}

/* 0x80A65920: hitCallback_Ice (vtable + 0x134) */
static void mck_hitCallback_Ice(GM_CTX) {
    I2_FN(0x80A65920u);
    NV_R(30, R(4));
    NV_R(29, R(5));
    NV_R(28, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A6595Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = MCK_BSS_89BC;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A65974u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(28) + 1168);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u8(R(28) + 909);
            R(3) = (uint32_t)(int8_t)R(3);
            cr_cmp_u(ctx, 0, R(3), 0x4u);
            if (CR_BIT(ctx, 0)) {
                BL(0x80A659A4u, hle_getPlayer__9daPyMng_cFi);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(3) + 840);
                    gm_set_u8(R(28) + 840, R(0));
                }
            }
            R(12) = gm_u32(R(28) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(28);
            R(12) = gm_u32(R(12) + 212);
            R(4) = MCK_BSS_8980;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A659D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            NV_R(31, gm_u32(R(29) + 4));
            NV_R(30, 0);
            R(0) = gm_u8(R(28) + 840);
            gm_set_u8(R(28) + 1152, R(0));
            for (;;) {
                R(3) = R(30);
                BL(0x80A659E8u, hle_getPlayer__9daPyMng_cFi);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                NV_R(29, R(3));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = gm_u32(R(3) + 10872);
                    BL(0x80A659FCu, hle_search__7fBase_cFUi);
                    cr_cmp_u(ctx, 0, R(3), R(28));
                    if (CR_BIT(ctx, 2)) {
                        R(3) = R(29);
                        R(4) = R(28);
                        BL(0x80A65A10u, hle_fn_8012E510);
                        break;
                    }
                }
                NV_R(30, R(30) + 1);
                cr_cmp_s(ctx, 0, (int32_t)R(30), 4);
                if (!CR_BIT(ctx, 0)) break;
                GM_LOOP();
            }
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A65A34u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(3) + 0);
            R(4) = 0x80360000u;
            R(3) = R(28) + 916;
            R(0) = (uint32_t)(int8_t)R(0);
            gm_set_u32(R(28) + 1204, R(0));
            R(4) = D_80358004;
            R(12) = gm_u32(R(28) + 916);
            R(12) = gm_u32(R(12) + 48);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A65A5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = -1;
            gm_set_u8(R(28) + 909, R(0));
        }
    } else {
        R(3) = R(28);
        R(4) = R(30);
        R(5) = R(29);
        BL(0x80A65A78u, hle_collisionCat2_IceBall_15_YoshiIce__5dEn_cFP13ActivePhysicsP13ActivePhysics);
        return;
    }
    R(3) = 1;
}

/* 0x80A65AA0: initializeState_Walk (daEnMechaKoopa_c::StateID_Walk) */
static void mck_initializeState_Walk(GM_CTX) {
    I2_FN(0x80A65AA0u);
    NV_R(31, MCK_RO_2EE0);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A65AD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = MCK_BSS_8940;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A65AECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(1, MCK_RO_2F08);
        R(3) = R(30);
        LFS(2, MCK_RO_2F04);
        R(4) = 0;
        R(5) = 0;
        BL(0x80A65B0Cu, hle_fn_3_C1710);
    }
    R(0) = gm_u8(R(30) + 840);
    R(3) = MCK_RO_2FF8;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, R(3) + R(0));
    STFS(R(30) + AC_SPEED_X, 0);
}

/* 0x80A65B40: finalizeState_Walk (daEnMechaKoopa_c::StateID_Walk) */
static void mck_finalizeState_Walk(GM_CTX) {
}

/* 0x80A65B50: executeState_Walk (daEnMechaKoopa_c::StateID_Walk) */
static void mck_executeState_Walk(GM_CTX) {
    I2_FN(0x80A65B50u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1472);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1472;
    { ctx->lr = 0x80A65B7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1352);
    R(3) = R(31) + 1352;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A65B90u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1416;
    BL(0x80A65B98u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    R(3) = 0x80AD0000u;
    LFS(0, MCK_RO_3000);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(30, gm_u32(D_80429D5C));
        R(4) = R(31) + 172;
        BL(0x80A65BBCu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(30);
        R(5) = sp + 8;
        R(4) = 526;
        R(6) = 0;
        BL(0x80A65BD0u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    }
    R(3) = R(31);
    BL(0x80A65BD8u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A65BE0u, hle_doSpriteMovement);
    R(3) = R(31);
    NV_R(30, 0);
    BL(0x80A65BECu, hle_fn_80096F60);
    R(3) = R(31) + 492;
    BL(0x80A65BF4u, isFoot__5dBc_cFv_80070CB0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(0, MCK_RO_2F5C);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(4) = gm_u32(R(31) + 628);
    R(3) = R(31) + 492;
    BL(0x80A65C14u, checkHead__5dBc_cFUl_8006EF40);
    R(3) = R(31);
    BL(0x80A65C1Cu, hle_fn_80097050);
    R(0) = gm_u8(R(31) + 840);
    R(3) = 21;
    R(4) = gm_u32(R(31) + 628);
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
    R(0) = R(4) &R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        NV_R(30, 1);
    }
    R(3) = gm_u8(R(31) + 1530);
    R(0) = R(3) - 1;
    gm_set_u8(R(31) + 1530, R(0));
    R(0) = R(0) & 0xFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 40;
        gm_set_u8(R(31) + 1530, R(0));
        R(3) = R(31);
        BL(0x80A65C5Cu, hle_fn_3_C1BE0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(1, R(3) + AC_POS_X);
            LFS(0, R(31) + AC_POS_X);
            cr_fcmp(ctx, 0, F(1), F(0));
            R(3) = ctx->cr;
            R(0) = gm_u8(R(31) + 840);
            R(3) = rotl32(R(3), 1) & 0x1u;
            cr_cmp_u(ctx, 0, R(3), R(0));
            if (!CR_BIT(ctx, 2)) {
                NV_R(30, 1);
            }
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = MCK_BSS_8940;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A65CACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A65CD0: initializeState_Turn (daEnMechaKoopa_c::StateID_Turn) */
static void mck_initializeState_Turn(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(4) = 0x80AD0000u;
    LFS(0, MCK_RO_2F5C);
    R(0) = R(0) ^ 0x1u;
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    gm_set_u8(R(3) + 840, R(0));
}

/* 0x80A65CF0: finalizeState_Turn (daEnMechaKoopa_c::StateID_Turn) */
static void mck_finalizeState_Turn(GM_CTX) {
}

/* 0x80A65D00: executeState_Turn (daEnMechaKoopa_c::StateID_Turn) */
static void mck_executeState_Turn(GM_CTX) {
    I2_FN(0x80A65D00u);
    gptr sp = gm_frame_sp;
    NV_R(31, MCK_RO_2EE0);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1472);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1472;
    { ctx->lr = 0x80A65D38u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 1352);
    R(3) = R(29) + 1352;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A65D4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 1416;
    BL(0x80A65D54u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    LFS(0, MCK_RO_3000);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(30, gm_u32(D_80429D5C));
        R(4) = R(29) + 172;
        BL(0x80A65D74u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(30);
        R(5) = sp + 8;
        R(4) = 526;
        R(6) = 0;
        BL(0x80A65D88u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    }
    R(3) = R(29);
    BL(0x80A65D90u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x80A65D98u, hle_doSpriteMovement);
    R(3) = R(29);
    BL(0x80A65DA0u, hle_fn_80096F60);
    R(3) = R(29) + 492;
    BL(0x80A65DA8u, isFoot__5dBc_cFv_80070CB0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, MCK_RO_2F5C);
        STFS(R(29) + AC_SPEED_Y, 0);
    }
    R(4) = gm_u32(R(29) + 628);
    R(3) = R(29) + 492;
    BL(0x80A65DC4u, checkHead__5dBc_cFUl_8006EF40);
    R(3) = R(29);
    BL(0x80A65DCCu, hle_fn_80097050);
    R(0) = gm_u8(R(29) + 840);
    R(4) = MCK_RO_2F0C;
    R(3) = R(29) + 258;
    R(5) = 1024;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(4) = (uint32_t)gm_s16(R(4) + R(0));
    BL(0x80A65DE8u, hle_SmoothRotation__FPsss);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 44);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A65E04u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(4) = R(3);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A65E1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A65E40: initializeState_Sleep (daEnMechaKoopa_c::StateID_Sleep) */
static void mck_initializeState_Sleep(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(4) = 0x80AD0000u;
    R(5) = gm_u32(R(3) + 288);
    R(4) = MCK_RO_2F0C;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = (uint32_t)gm_s16(R(4) + R(0));
    R(4) = R(5) | 0x4u;
    gm_set_u32(R(3) + 288, R(4));
    gm_set_u16(R(3) + AC_ANGLE_Y, R(0));
}

/* 0x80A65E70: finalizeState_Sleep (daEnMechaKoopa_c::StateID_Sleep) */
static void mck_finalizeState_Sleep(GM_CTX) {
}

/* 0x80A65E80: executeState_Sleep (daEnMechaKoopa_c::StateID_Sleep) */
static void mck_executeState_Sleep(GM_CTX) {
    I2_FN(0x80A65E80u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1472);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1472;
    { ctx->lr = 0x80A65EA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1352);
    R(3) = R(31) + 1352;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A65EBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A65EC4u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A65ECCu, hle_fn_3_C1C60);
    R(3) = R(31);
    BL(0x80A65ED4u, hle_fn_3_C1D20);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = MCK_BSS_8A80;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A65EF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A65F10: vf280 (vtable + 0x280) (past dEn_c's slots: the class's own) */
static void mck_vf280(GM_CTX) {
    I2_FN(0x80A65F10u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 288);
    R(0) = R(0) | 0x4u;
    gm_set_u32(R(3) + 288, R(0));
    R(3) = gm_u8(R(3) + 909);
    R(3) = (uint32_t)(int8_t)R(3);
    BL(0x80A65F3Cu, hle_getPlayer__9daPyMng_cFi);
    R(0) = gm_u8(R(3) + 4149);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u8(R(31) + 913, R(0));
    } else {
        R(0) = 1;
        gm_set_u8(R(31) + 913, R(0));
    }
    R(4) = 0x80430000u;
    R(0) = gm_u8(R(31) + 913);
    R(4) = D_8042BB18;
    R(3) = gm_u32(R(31) + 376);
    R(6) = gm_u8(R(4) + R(0));
    R(0) = 9;
    R(5) = R(3) | 0x90u;
    gm_set_u8(R(31) + 487, R(6));
    R(3) = R(31) + 732;
    R(4) = 0;
    gm_set_u8(R(31) + 721, R(6));
    gm_set_u32(R(31) + 376, R(5));
    gm_set_u8(R(31) + 373, R(0));
    BL(0x80A65F94u, setRide__5dRc_cFP11dRide_ctr_c_800D98F0);
    R(0) = gm_u32(R(31) + 288);
    R(0) = R(0) & 0xFFFFFFFDu;
    gm_set_u32(R(31) + 288, R(0));
}

/* 0x80A65FC0: vf288 (vtable + 0x288) (past dEn_c's slots: the class's own) */
static void mck_vf288(GM_CTX) {
    I2_FN(0x80A65FC0u);
    NV_R(31, 0);
    NV_R(29, R(3));
    for (;;) {
        R(3) = R(31);
        BL(0x80A65FE8u, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(3) + 10872);
            BL(0x80A65FFCu, hle_search__7fBase_cFUi);
            cr_cmp_u(ctx, 0, R(3), R(29));
            if (CR_BIT(ctx, 2)) {
                R(3) = R(30);
                R(4) = R(29);
                BL(0x80A66010u, hle_fn_8012E510);
                break;
            }
        }
        NV_R(31, R(31) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = gm_u32(R(29) + 376);
    R(0) = -145;
    NV_R(31, 0);
    gm_set_u8(R(29) + 373, R(31));
    R(0) = R(3) &R(0);
    R(3) = R(29) + 732;
    gm_set_u32(R(29) + 376, R(0));
    R(4) = 0;
    BL(0x80A66044u, setRide__5dRc_cFP11dRide_ctr_c_800D98F0);
    R(0) = gm_u8(R(29) + 840);
    R(3) = 0x80AD0000u;
    R(5) = gm_u32(R(29) + 300);
    R(3) = MCK_RO_2F0C;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(4) = gm_u32(R(29) + 288);
    R(0) = (uint32_t)gm_s16(R(3) + R(0));
    R(5) = R(5) & 0xFFFFFFFCu;
    R(3) = R(4) | 0x2u;
    gm_set_u32(R(29) + 628, R(31));
    gm_set_u32(R(29) + 300, R(5));
    gm_set_u32(R(29) + 288, R(3));
    gm_set_u16(R(29) + AC_ANGLE_Y, R(0));
}

/* 0x80A660A0: vf284 (vtable + 0x284) (past dEn_c's slots: the class's own) */
static void mck_vf284(GM_CTX) {
    I2_FN(0x80A660A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, MCK_RO_2EE0);
    NV_R(30, MCK_BSS_88D8);
    NV_R(29, R(3));
    R(3) = gm_u8(R(3) + 909);
    R(3) = (uint32_t)(int8_t)R(3);
    BL(0x80A660DCu, hle_getPlayer__9daPyMng_cFi);
    R(12) = gm_u32(R(29) + 1472);
    NV_R(28, R(3));
    R(3) = R(29) + 1472;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A660F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 1352);
    R(3) = R(29) + 1352;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A66108u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x80A66110u, hle_fn_3_C1D20);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(28) + 840);
        R(3) = R(29);
        gm_set_u8(R(29) + 840, R(0));
        BL(0x80A66128u, hle_fn_800963B0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(29);
            R(4) = R(28);
            BL(0x80A6613Cu, hle_fn_3_C1B00);
        } else {
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(3) = R(29);
            R(4) = MCK_BSS_8A80;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A66158u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    } else {
        R(0) = gm_u32(R(29) + 300);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(29) + 304);
            R(4) = MCK_RO_2F0C;
            gm_set_u8(R(29) + 840, R(0));
            R(3) = R(29);
            R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
            R(0) = (uint32_t)gm_s16(R(4) + R(0));
            gm_set_u16(R(29) + AC_ANGLE_Y, R(0));
            BL(0x80A66188u, hle_fn_800963B0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(29);
                R(4) = R(28);
                BL(0x80A6619Cu, hle_fn_3_C1B00);
            } else {
                R(4) = gm_u8(R(29) + 840);
                R(0) = 21;
                R(3) = gm_u32(R(29) + 628);
                { uint32_t s_ = R(4) & 63; R(0) = s_ > 31 ? 0 : R(0) << s_; }
                R(0) = R(3) &R(0);
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(3) = 0x80430000u;
                    R(0) = 0x43300000u;
                    R(3) = D_8042C1A0;
                    gm_set_u32(sp + 8, R(0));
                    R(0) = gm_u8(R(3) + R(4));
                    { uint32_t ea_ = MCK_RO_3008; FU(3) = ld64(base, ea_); }
                    R(0) = (uint32_t)(int8_t)R(0);
                    LFS(1, MCK_RO_2FD4);
                    R(0) = R(0) ^ 0x80000000u;
                    gm_set_u32(sp + 12, R(0));
                    LFS(0, R(29) + AC_POS_X);
                    { uint32_t ea_ = sp + 8; FU(2) = ld64(base, ea_); }
                    FS(2, F(2) - F(3));
                    FS(1, F(1) * F(2));
                    FS(0, F(0) + F(1));
                    STFS(R(29) + AC_POS_X, 0);
                }
                R(0) = gm_u32(R(29) + 300);
                R(0) = R(0) & 0x2u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(29) + FB_VTABLE);
                    R(3) = R(29);
                    R(4) = MCK_BSS_8A00;
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A6621Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                } else {
                    R(12) = gm_u32(R(29) + FB_VTABLE);
                    R(3) = R(29);
                    R(4) = MCK_BSS_8980;
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A66238u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        } else {
            R(0) = (uint32_t)gm_s16(R(28) + AC_ANGLE_Y);
            R(3) = R(29);
            gm_set_u16(R(29) + AC_ANGLE_Y, R(0));
            R(4) = R(29) + 172;
            LFS(1, MCK_RO_2FBC);
            BL(0x80A66254u, hle_DoStuffAndMarkDead);
        }
    }
}

/* 0x80A66280: initializeState_Slide (daEnMechaKoopa_c::StateID_Slide) */
static void mck_initializeState_Slide(GM_CTX) {
    R(6) = gm_u8(R(3) + 840);
    R(9) = MCK_RO_2EE0;
    R(0) = gm_u8(R(3) + 909);
    R(5) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(7) = gm_u32(R(3) + 288);
    R(4) = MCK_RO_3010;
    R(0) = (uint32_t)(int8_t)R(0);
    LFS(1, R(4) + R(5));
    R(5) = rotl32(R(6), 1) & 0xFFFFFFFEu;
    R(8) = R(7) | 0x4u;
    R(4) = MCK_RO_2F0C;
    R(6) = (uint32_t)gm_s16(R(4) + R(5));
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    LFS(2, MCK_RO_3018);
    R(7) = 0;
    LFS(0, MCK_RO_2F5C);
    R(5) = R(3) + R(0);
    gm_set_u32(R(3) + 288, R(8));
    R(0) = 10;
    R(4) = 9;
    gm_set_u32(R(3) + 308, R(7));
    STFS(R(3) + 284, 2);
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + 244, 0);
    gm_set_u16(R(3) + AC_ANGLE_Y, R(6));
    gm_set_u16(R(5) + 1284, R(0));
    R(0) = gm_u32(R(3) + 376);
    gm_set_u8(R(3) + 373, R(4));
    R(0) = R(0) | 0x90u;
    gm_set_u32(R(3) + 376, R(0));
}

/* 0x80A66300: finalizeState_Slide (daEnMechaKoopa_c::StateID_Slide) */
static void mck_finalizeState_Slide(GM_CTX) {
    R(5) = 0x80AD0000u;
    R(4) = gm_u32(R(3) + 376);
    LFS(0, MCK_RO_2F5C);
    R(0) = -145;
    R(5) = 0;
    gm_set_u32(R(3) + 308, R(5));
    R(0) = R(4) &R(0);
    STFS(R(3) + 284, 0);
    STFS(R(3) + 244, 0);
    gm_set_u8(R(3) + 373, R(5));
    gm_set_u32(R(3) + 376, R(0));
}

/* 0x80A66330: executeState_Slide (daEnMechaKoopa_c::StateID_Slide) */
static void mck_executeState_Slide(GM_CTX) {
    I2_FN(0x80A66330u);
    NV_R(31, MCK_RO_2EE0);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1472);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1472;
    { ctx->lr = 0x80A66364u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1352);
    R(3) = R(30) + 1352;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A66378u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80A66380u, hle_HandleXSpeed);
    R(3) = R(30);
    BL(0x80A66388u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80A66390u, hle_fn_3_C1C60);
    R(3) = gm_u8(R(30) + 840);
    R(0) = 21;
    R(4) = gm_u32(R(30) + 628);
    { uint32_t s_ = R(3) & 63; R(0) = s_ > 31 ? 0 : R(0) << s_; }
    R(0) = R(4) &R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(30) + AC_SPEED_X);
        R(4) = R(3) ^ 0x1u;
        LFS(0, MCK_RO_2F94);
        R(0) = rotl32(R(4), 1) & 0xFFFFFFFEu;
        FU(1) = FU(1) ^ 0x8000000000000000ull;
        R(3) = MCK_RO_2F0C;
        R(0) = (uint32_t)gm_s16(R(3) + R(0));
        gm_set_u8(R(30) + 840, R(4));
        FS(0, F(0) * F(1));
        gm_set_u16(R(30) + AC_ANGLE_Y, R(0));
        STFS(R(30) + AC_SPEED_X, 0);
    }
    R(3) = R(30);
    BL(0x80A663DCu, hle_fn_3_C1D20);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = MCK_BSS_8A80;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A66400u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        LFS(1, MCK_RO_2F5C);
        LFS(0, R(30) + AC_SPEED_X);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = MCK_BSS_8980;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A66430u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A66450: initializeState_Kick (daEnMechaKoopa_c::StateID_Kick) */
static void mck_initializeState_Kick(GM_CTX) {
    I2_FN(0x80A66450u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, MCK_RO_2EE0);
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 288);
    R(0) = R(0) | 0x4u;
    gm_set_u32(R(3) + 288, R(0));
    R(3) = sp + 8;
    NV_R(30, gm_u32(D_80429D5C));
    R(4) = R(29) + 172;
    BL(0x80A66494u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = sp + 8;
    R(4) = 522;
    R(6) = 0;
    BL(0x80A664A8u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(7) = gm_u8(R(29) + 840);
    R(5) = 0;
    R(0) = gm_u32(R(29) + 376);
    R(4) = 9;
    R(6) = rotl32(R(7), 2) & 0xFFFFFFFCu;
    R(3) = MCK_RO_3020;
    LFS(3, R(3) + R(6));
    R(6) = rotl32(R(7), 1) & 0xFFFFFFFEu;
    R(3) = MCK_RO_2F0C;
    LFS(2, MCK_RO_3028);
    R(6) = (uint32_t)gm_s16(R(3) + R(6));
    R(0) = R(0) | 0x90u;
    LFS(1, MCK_RO_2F5C);
    R(3) = R(29);
    LFS(0, MCK_RO_302C);
    STFS(R(29) + AC_SPEED_X, 3);
    STFS(R(29) + AC_SPEED_Y, 2);
    STFS(R(29) + AC_SPEED_Z, 1);
    gm_set_u16(R(29) + AC_ANGLE_Y, R(6));
    gm_set_u32(R(29) + 308, R(5));
    STFS(R(29) + 276, 0);
    gm_set_u8(R(29) + 373, R(4));
    gm_set_u32(R(29) + 376, R(0));
    BL(0x80A66508u, hle_fn_3_C1C10);
}

/* 0x80A66530: finalizeState_Kick (daEnMechaKoopa_c::StateID_Kick) */
static void mck_finalizeState_Kick(GM_CTX) {
    R(4) = gm_u32(R(3) + 376);
    R(5) = 0;
    R(0) = -145;
    gm_set_u32(R(3) + 308, R(5));
    R(0) = R(4) &R(0);
    gm_set_u8(R(3) + 373, R(5));
    gm_set_u32(R(3) + 376, R(0));
}

/* 0x80A66550: executeState_Kick (daEnMechaKoopa_c::StateID_Kick) */
static void mck_executeState_Kick(GM_CTX) {
    I2_FN(0x80A66550u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1472);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1472;
    { ctx->lr = 0x80A6657Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1352);
    R(3) = R(30) + 1352;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A66590u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80A66598u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80A665A0u, hle_fn_3_C1C60);
    R(0) = gm_u8(R(30) + 840);
    R(3) = 21;
    R(4) = gm_u32(R(30) + 628);
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
    R(0) = R(4) &R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(D_80429D5C));
        R(4) = R(30) + 172;
        BL(0x80A665CCu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 523;
        R(6) = 0;
        BL(0x80A665E0u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
        R(0) = gm_u8(R(30) + 840);
        R(3) = 0x80AD0000u;
        LFS(0, R(30) + AC_SPEED_X);
        R(3) = MCK_RO_2F0C;
        R(0) = R(0) ^ 0x1u;
        gm_set_u8(R(30) + 840, R(0));
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        R(0) = (uint32_t)gm_s16(R(3) + R(0));
        gm_set_u16(R(30) + AC_ANGLE_Y, R(0));
        STFS(R(30) + AC_SPEED_X, 0);
    }
    R(3) = R(30);
    BL(0x80A66614u, hle_fn_3_C1D20);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = -1;
        gm_set_u8(R(30) + 909, R(0));
        R(4) = 0x80B20000u;
        R(3) = R(30);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = MCK_BSS_8A80;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A66640u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(3) = 0x80AD0000u;
        LFS(0, R(30) + AC_SPEED_X);
        LFS(1, MCK_RO_2F5C);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = -1;
            gm_set_u8(R(30) + 909, R(0));
            R(4) = 0x80B20000u;
            R(3) = R(30);
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(4) = MCK_BSS_8980;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A6667Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A666A0: initializeState_Recover (daEnMechaKoopa_c::StateID_Recover) */
static void mck_initializeState_Recover(GM_CTX) {
    I2_FN(0x80A666A0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80430000u;
    NV_R(30, R(3));
    R(4) = R(30) + 172;
    R(0) = gm_u32(R(3) + 288);
    R(0) = R(0) & 0xFFFFFFFBu;
    gm_set_u32(R(3) + 288, R(0));
    R(3) = sp + 8;
    NV_R(31, gm_u32(D_80429D5C));
    BL(0x80A666D8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 525;
    R(6) = 0;
    BL(0x80A666ECu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(3) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(1, MCK_RO_2F08);
    R(3) = R(30);
    LFS(2, MCK_RO_2F04);
    R(4) = 3;
    R(5) = 1;
    BL(0x80A6670Cu, hle_fn_3_C1710);
}

/* 0x80A66730: finalizeState_Recover (daEnMechaKoopa_c::StateID_Recover) */
static void mck_finalizeState_Recover(GM_CTX) {
}

/* 0x80A66740: executeState_Recover (daEnMechaKoopa_c::StateID_Recover) */
static void mck_executeState_Recover(GM_CTX) {
    I2_FN(0x80A66740u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1472);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1472;
    { ctx->lr = 0x80A66768u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1352);
    R(3) = R(31) + 1352;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6677Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A66784u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A6678Cu, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x80A66794u, hle_fn_80096F60);
    R(3) = R(31) + 492;
    BL(0x80A6679Cu, isFoot__5dBc_cFv_80070CB0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(0, MCK_RO_2F5C);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(4) = gm_u32(R(31) + 628);
    R(3) = R(31) + 492;
    BL(0x80A667BCu, checkHead__5dBc_cFUl_8006EF40);
    R(3) = R(31);
    BL(0x80A667C4u, hle_fn_80097050);
    R(3) = R(31) + 1416;
    BL(0x80A667CCu, hle_isAnimationDone__Q23m3d6fanm_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = MCK_BSS_8900;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A667F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A66810: initializeState_DieFall (vtable + 0x178) */
static void mck_initializeState_DieFall(GM_CTX) {
    I2_FN(0x80A66810u);
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(1, MCK_RO_2F08);
    R(5) = 0;
    NV_R(31, R(3));
    LFS(2, MCK_RO_2F04);
    R(4) = 0;
    BL(0x80A66840u, hle_fn_3_C1710);
    R(3) = R(31);
    BL(0x80A66848u, hle_dieFall_Begin__5dEn_cFv);
}

/* 0x80A66860: finalizeState_DieFall (vtable + 0x180) */
static void mck_finalizeState_DieFall(GM_CTX) {
    hle_dieFumi_End__5dEn_cFv(ctx, base); return;
}

/* 0x80A66870: executeState_DieFall (vtable + 0x17C) */
static void mck_executeState_DieFall(GM_CTX) {
    I2_FN(0x80A66870u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1472);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1472;
    { ctx->lr = 0x80A6689Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 1352);
    R(3) = R(30) + 1352;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A668B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, (uint32_t)gm_s16(R(30) + AC_ANGLE_Y));
    R(3) = R(30);
    BL(0x80A668BCu, dieFall_Execute__5dEn_cFv_800A1830);
    gm_set_u16(R(30) + AC_ANGLE_Y, R(31));
}

/* 0x80A668E0: dtor (vtable + 0x48) */
static void mck_dtor(GM_CTX) {
    I2_FN(0x80A668E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1472;
        BL(0x80A66910u, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x588u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A66920u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1352;
        R(4) = -1;
        BL(0x80A6692Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1320;
        R(4) = -1;
        BL(0x80A66938u, __dt__16dHeapAllocator_cFv_80069060);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x80A6694Cu, hle___dt__5dEn_cFv);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A6695Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80A66980: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, mechakoopa_static_init_66980: static initialiser of daEnMechaKoopa_c: a constant vector at 0x80B188D8 and four vectors at 0x80AFB950.. from the constants 0x80AD2EE0.., an exit function 0x80A67090 registered, then its state objects Walk 0x80B18900, Turn 0x80B18940, Sleep 0x80B18980, Slide 0x80B18A00, Kick 0x80B18A40, Recover 0x80B18A80, and the virtual states Carry 0x80B189BC (on the DOL state 0x80352DB4) and DieFall 0x80B18ABC (on dEn_c's), each named (0x80AFBDD0..) and registered for destruction) */
static void mck_staticInit(GM_CTX) {
    I2_FN(0x80A66980u);
    gptr sp = gm_frame_sp;
    NV_R(26, 0x80B00000u);
    NV_R(27, MCK_BSS_88D8);
    R(8) = MCK_RO_2EE0;
    NV_R(26, MCK_PROFILE);
    LFS(5, MCK_RO_3034);
    R(6) = MCK_DATA_B940;
    LFS(4, MCK_RO_3038);
    R(4) = 0x80A60000u;
    LFS(3, MCK_RO_303C);
    R(7) = MCK_BSS_88D8;
    LFS(2, MCK_RO_3040);
    R(4) = D_80A67090;
    LFS(1, MCK_RO_2FBC);
    R(5) = MCK_BSS_88E4;
    LFS(0, MCK_RO_3044);
    R(3) = 0;
    LFS(7, MCK_RO_2F5C);
    LFS(6, MCK_RO_3030);
    STFS(MCK_BSS_88D8, 7);
    STFS(MCK_BSS_88DC, 6);
    STFS(MCK_BSS_88E0, 7);
    STFS(sp + 332, 5);
    STFS(sp + 336, 4);
    STFS(sp + 340, 3);
    STFS(MCK_DATA_B940, 5);
    STFS(MCK_DATA_B944, 4);
    STFS(MCK_DATA_B948, 3);
    STFS(sp + 320, 2);
    STFS(sp + 324, 1);
    STFS(sp + 328, 0);
    STFS(MCK_DATA_B958, 2);
    STFS(MCK_DATA_B95C, 1);
    STFS(MCK_DATA_B960, 0);
    STFS(sp + 308, 2);
    STFS(sp + 312, 1);
    STFS(sp + 316, 0);
    STFS(MCK_DATA_B970, 2);
    STFS(MCK_DATA_B974, 1);
    STFS(MCK_DATA_B978, 0);
    STFS(sp + 296, 5);
    STFS(sp + 300, 4);
    STFS(sp + 304, 3);
    STFS(MCK_DATA_B988, 5);
    STFS(MCK_DATA_B98C, 4);
    STFS(MCK_DATA_B990, 3);
    BL(0x80A66A54u, __register_global_object_809A2E40);
    R(3) = MCK_PTMF;
    R(6) = MCK_PTMF + 12;
    R(5) = MCK_PTMF + 24;
    NV_R(24, gm_u32(MCK_PTMF));
    R(12) = gm_u32(MCK_PTMF + 4);
    R(4) = MCK_STR_WALK;
    R(11) = gm_u32(MCK_PTMF + 8);
    R(3) = MCK_BSS_8900;
    R(10) = gm_u32(MCK_PTMF + 12);
    R(9) = gm_u32(MCK_PTMF + 16);
    R(8) = gm_u32(MCK_PTMF + 20);
    R(7) = gm_u32(MCK_PTMF + 24);
    R(6) = gm_u32(MCK_PTMF + 28);
    R(0) = gm_u32(MCK_PTMF + 32);
    gm_set_u32(sp + 260, R(24));
    gm_set_u32(sp + 264, R(12));
    gm_set_u32(sp + 268, R(11));
    gm_set_u32(sp + 272, R(10));
    gm_set_u32(sp + 276, R(9));
    gm_set_u32(sp + 280, R(8));
    gm_set_u32(sp + 284, R(7));
    gm_set_u32(sp + 288, R(6));
    gm_set_u32(sp + 292, R(0));
    BL(0x80A66AB4u, hle___ct__12dStateBase_cFPCc);
    NV_R(28, 0x80B00000u);
    R(3) = MCK_BSS_8900;
    NV_R(24, gm_u32(sp + 284));
    NV_R(28, MCK_DATA_BF0C);
    R(12) = gm_u32(sp + 288);
    NV_R(29, 0x80A60000u);
    R(11) = gm_u32(sp + 292);
    R(4) = D_80A670F0;
    R(10) = gm_u32(sp + 272);
    R(5) = MCK_BSS_88F0;
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
    gm_set_u32(MCK_BSS_8900, R(28));
    gm_set_u32(MCK_BSS_890C, R(24));
    gm_set_u32(MCK_BSS_8910, R(12));
    gm_set_u32(MCK_BSS_8914, R(11));
    gm_set_u32(MCK_BSS_8918, R(10));
    gm_set_u32(MCK_BSS_891C, R(9));
    gm_set_u32(MCK_BSS_8920, R(8));
    gm_set_u32(MCK_BSS_8924, R(7));
    gm_set_u32(MCK_BSS_8928, R(6));
    gm_set_u32(MCK_BSS_892C, R(0));
    BL(0x80A66B1Cu, __register_global_object_809A2E40);
    R(3) = MCK_PTMF + 36;
    R(6) = MCK_PTMF + 48;
    R(5) = MCK_PTMF + 60;
    NV_R(24, gm_u32(MCK_PTMF + 36));
    R(12) = gm_u32(MCK_PTMF + 40);
    R(4) = MCK_STR_TURN;
    R(11) = gm_u32(MCK_PTMF + 44);
    R(3) = MCK_BSS_8940;
    R(10) = gm_u32(MCK_PTMF + 48);
    R(9) = gm_u32(MCK_PTMF + 52);
    R(8) = gm_u32(MCK_PTMF + 56);
    R(7) = gm_u32(MCK_PTMF + 60);
    R(6) = gm_u32(MCK_PTMF + 64);
    R(0) = gm_u32(MCK_PTMF + 68);
    gm_set_u32(sp + 224, R(24));
    gm_set_u32(sp + 228, R(12));
    gm_set_u32(sp + 232, R(11));
    gm_set_u32(sp + 236, R(10));
    gm_set_u32(sp + 240, R(9));
    gm_set_u32(sp + 244, R(8));
    gm_set_u32(sp + 248, R(7));
    gm_set_u32(sp + 252, R(6));
    gm_set_u32(sp + 256, R(0));
    BL(0x80A66B7Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = MCK_BSS_8940;
    NV_R(24, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = D_80A670F0;
    R(11) = gm_u32(sp + 256);
    R(5) = MCK_BSS_8930;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(MCK_BSS_8940, R(28));
    gm_set_u32(MCK_BSS_894C, R(24));
    gm_set_u32(MCK_BSS_8950, R(12));
    gm_set_u32(MCK_BSS_8954, R(11));
    gm_set_u32(MCK_BSS_8958, R(10));
    gm_set_u32(MCK_BSS_895C, R(9));
    gm_set_u32(MCK_BSS_8960, R(8));
    gm_set_u32(MCK_BSS_8964, R(7));
    gm_set_u32(MCK_BSS_8968, R(6));
    gm_set_u32(MCK_BSS_896C, R(0));
    BL(0x80A66BD8u, __register_global_object_809A2E40);
    R(3) = MCK_PTMF + 72;
    R(6) = MCK_PTMF + 84;
    R(5) = MCK_PTMF + 96;
    NV_R(24, gm_u32(MCK_PTMF + 72));
    R(12) = gm_u32(MCK_PTMF + 76);
    R(4) = MCK_STR_SLEEP;
    R(11) = gm_u32(MCK_PTMF + 80);
    R(3) = MCK_BSS_8980;
    R(10) = gm_u32(MCK_PTMF + 84);
    R(9) = gm_u32(MCK_PTMF + 88);
    R(8) = gm_u32(MCK_PTMF + 92);
    R(7) = gm_u32(MCK_PTMF + 96);
    R(6) = gm_u32(MCK_PTMF + 100);
    R(0) = gm_u32(MCK_PTMF + 104);
    gm_set_u32(sp + 188, R(24));
    gm_set_u32(sp + 192, R(12));
    gm_set_u32(sp + 196, R(11));
    gm_set_u32(sp + 200, R(10));
    gm_set_u32(sp + 204, R(9));
    gm_set_u32(sp + 208, R(8));
    gm_set_u32(sp + 212, R(7));
    gm_set_u32(sp + 216, R(6));
    gm_set_u32(sp + 220, R(0));
    BL(0x80A66C38u, hle___ct__12dStateBase_cFPCc);
    R(3) = MCK_BSS_8980;
    NV_R(24, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = D_80A670F0;
    R(11) = gm_u32(sp + 220);
    R(5) = MCK_BSS_8970;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(MCK_BSS_8980, R(28));
    gm_set_u32(MCK_BSS_898C, R(24));
    gm_set_u32(MCK_BSS_8990, R(12));
    gm_set_u32(MCK_BSS_8994, R(11));
    gm_set_u32(MCK_BSS_8998, R(10));
    gm_set_u32(MCK_BSS_899C, R(9));
    gm_set_u32(MCK_BSS_89A0, R(8));
    gm_set_u32(MCK_BSS_89A4, R(7));
    gm_set_u32(MCK_BSS_89A8, R(6));
    gm_set_u32(MCK_BSS_89AC, R(0));
    BL(0x80A66C94u, __register_global_object_809A2E40);
    R(5) = MCK_PTMF + 108;
    R(4) = MCK_PTMF + 120;
    R(3) = MCK_PTMF + 132;
    R(11) = gm_u32(MCK_PTMF + 108);
    R(10) = gm_u32(MCK_PTMF + 112);
    NV_R(30, MCK_STR_CARRY);
    R(9) = gm_u32(MCK_PTMF + 116);
    R(8) = gm_u32(MCK_PTMF + 120);
    R(7) = gm_u32(MCK_PTMF + 124);
    R(6) = gm_u32(MCK_PTMF + 128);
    R(5) = gm_u32(MCK_PTMF + 132);
    R(4) = gm_u32(MCK_PTMF + 136);
    R(0) = gm_u32(MCK_PTMF + 140);
    gm_set_u32(sp + 152, R(11));
    gm_set_u32(sp + 156, R(10));
    gm_set_u32(sp + 160, R(9));
    gm_set_u32(sp + 164, R(8));
    gm_set_u32(sp + 168, R(7));
    gm_set_u32(sp + 172, R(6));
    gm_set_u32(sp + 176, R(5));
    gm_set_u32(sp + 180, R(4));
    gm_set_u32(sp + 184, R(0));
    BL(0x80A66CF0u, hle_fn_3_C43F0);
    NV_R(24, R(3));
    R(4) = R(30);
    R(3) = MCK_BSS_89BC;
    BL(0x80A66D00u, hle___ct__12dStateBase_cFPCc);
    R(3) = MCK_BSS_89BC;
    NV_R(25, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    NV_R(30, 0x80B00000u);
    R(11) = gm_u32(sp + 184);
    NV_R(30, MCK_DATA_BED8);
    R(10) = gm_u32(sp + 164);
    NV_R(31, 0x80A60000u);
    R(9) = gm_u32(sp + 168);
    R(4) = D_80A67150;
    R(8) = gm_u32(sp + 172);
    R(5) = MCK_BSS_89B0;
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(MCK_BSS_89C8, R(25));
    gm_set_u32(MCK_BSS_89CC, R(12));
    gm_set_u32(MCK_BSS_89D0, R(11));
    gm_set_u32(MCK_BSS_89D4, R(10));
    gm_set_u32(MCK_BSS_89D8, R(9));
    gm_set_u32(MCK_BSS_89DC, R(8));
    gm_set_u32(MCK_BSS_89E0, R(7));
    gm_set_u32(MCK_BSS_89E4, R(6));
    gm_set_u32(MCK_BSS_89E8, R(0));
    gm_set_u32(MCK_BSS_89BC, R(30));
    gm_set_u32(MCK_BSS_89EC, R(24));
    BL(0x80A66D6Cu, __register_global_object_809A2E40);
    R(3) = MCK_PTMF + 144;
    R(6) = MCK_PTMF + 156;
    R(5) = MCK_PTMF + 168;
    NV_R(25, gm_u32(MCK_PTMF + 144));
    R(12) = gm_u32(MCK_PTMF + 148);
    R(4) = MCK_STR_SLIDE;
    R(11) = gm_u32(MCK_PTMF + 152);
    R(3) = MCK_BSS_8A00;
    R(10) = gm_u32(MCK_PTMF + 156);
    R(9) = gm_u32(MCK_PTMF + 160);
    R(8) = gm_u32(MCK_PTMF + 164);
    R(7) = gm_u32(MCK_PTMF + 168);
    R(6) = gm_u32(MCK_PTMF + 172);
    R(0) = gm_u32(MCK_PTMF + 176);
    gm_set_u32(sp + 116, R(25));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80A66DCCu, hle___ct__12dStateBase_cFPCc);
    R(3) = MCK_BSS_8A00;
    NV_R(25, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = D_80A670F0;
    R(11) = gm_u32(sp + 148);
    R(5) = MCK_BSS_89F0;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(MCK_BSS_8A00, R(28));
    gm_set_u32(MCK_BSS_8A0C, R(25));
    gm_set_u32(MCK_BSS_8A10, R(12));
    gm_set_u32(MCK_BSS_8A14, R(11));
    gm_set_u32(MCK_BSS_8A18, R(10));
    gm_set_u32(MCK_BSS_8A1C, R(9));
    gm_set_u32(MCK_BSS_8A20, R(8));
    gm_set_u32(MCK_BSS_8A24, R(7));
    gm_set_u32(MCK_BSS_8A28, R(6));
    gm_set_u32(MCK_BSS_8A2C, R(0));
    BL(0x80A66E28u, __register_global_object_809A2E40);
    R(3) = MCK_PTMF + 180;
    R(6) = MCK_PTMF + 192;
    R(5) = MCK_PTMF + 204;
    NV_R(25, gm_u32(MCK_PTMF + 180));
    R(12) = gm_u32(MCK_PTMF + 184);
    R(4) = MCK_STR_KICK;
    R(11) = gm_u32(MCK_PTMF + 188);
    R(3) = MCK_BSS_8A40;
    R(10) = gm_u32(MCK_PTMF + 192);
    R(9) = gm_u32(MCK_PTMF + 196);
    R(8) = gm_u32(MCK_PTMF + 200);
    R(7) = gm_u32(MCK_PTMF + 204);
    R(6) = gm_u32(MCK_PTMF + 208);
    R(0) = gm_u32(MCK_PTMF + 212);
    gm_set_u32(sp + 80, R(25));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A66E88u, hle___ct__12dStateBase_cFPCc);
    R(3) = MCK_BSS_8A40;
    NV_R(25, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = D_80A670F0;
    R(11) = gm_u32(sp + 112);
    R(5) = MCK_BSS_8A30;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(MCK_BSS_8A40, R(28));
    gm_set_u32(MCK_BSS_8A4C, R(25));
    gm_set_u32(MCK_BSS_8A50, R(12));
    gm_set_u32(MCK_BSS_8A54, R(11));
    gm_set_u32(MCK_BSS_8A58, R(10));
    gm_set_u32(MCK_BSS_8A5C, R(9));
    gm_set_u32(MCK_BSS_8A60, R(8));
    gm_set_u32(MCK_BSS_8A64, R(7));
    gm_set_u32(MCK_BSS_8A68, R(6));
    gm_set_u32(MCK_BSS_8A6C, R(0));
    BL(0x80A66EE4u, __register_global_object_809A2E40);
    R(3) = MCK_DATA_BD88;
    R(6) = MCK_DATA_BD94;
    R(5) = MCK_DATA_BDA0;
    NV_R(25, gm_u32(MCK_DATA_BD88));
    R(12) = gm_u32(MCK_DATA_BD8C);
    R(4) = MCK_STR_RECOVER;
    R(11) = gm_u32(MCK_DATA_BD90);
    R(3) = MCK_BSS_8A80;
    R(10) = gm_u32(MCK_DATA_BD94);
    R(9) = gm_u32(MCK_DATA_BD98);
    R(8) = gm_u32(MCK_DATA_BD9C);
    R(7) = gm_u32(MCK_DATA_BDA0);
    R(6) = gm_u32(MCK_DATA_BDA4);
    R(0) = gm_u32(MCK_DATA_BDA8);
    gm_set_u32(sp + 44, R(25));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A66F44u, hle___ct__12dStateBase_cFPCc);
    R(3) = MCK_BSS_8A80;
    NV_R(25, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80A670F0;
    R(11) = gm_u32(sp + 76);
    R(5) = MCK_BSS_8A70;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(MCK_BSS_8A80, R(28));
    gm_set_u32(MCK_BSS_8A8C, R(25));
    gm_set_u32(MCK_BSS_8A90, R(12));
    gm_set_u32(MCK_BSS_8A94, R(11));
    gm_set_u32(MCK_BSS_8A98, R(10));
    gm_set_u32(MCK_BSS_8A9C, R(9));
    gm_set_u32(MCK_BSS_8AA0, R(8));
    gm_set_u32(MCK_BSS_8AA4, R(7));
    gm_set_u32(MCK_BSS_8AA8, R(6));
    gm_set_u32(MCK_BSS_8AAC, R(0));
    BL(0x80A66FA0u, __register_global_object_809A2E40);
    R(5) = MCK_DATA_BDAC;
    R(4) = MCK_DATA_BDB8;
    R(3) = MCK_DATA_BDC4;
    R(11) = gm_u32(MCK_DATA_BDAC);
    R(10) = gm_u32(MCK_DATA_BDB0);
    NV_R(28, MCK_STR_DIEFALL);
    R(9) = gm_u32(MCK_DATA_BDB4);
    R(8) = gm_u32(MCK_DATA_BDB8);
    R(7) = gm_u32(MCK_DATA_BDBC);
    R(6) = gm_u32(MCK_DATA_BDC0);
    R(5) = gm_u32(MCK_DATA_BDC4);
    R(4) = gm_u32(MCK_DATA_BDC8);
    R(0) = gm_u32(MCK_DATA_BDCC);
    gm_set_u32(sp + 8, R(11));
    gm_set_u32(sp + 12, R(10));
    gm_set_u32(sp + 16, R(9));
    gm_set_u32(sp + 20, R(8));
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    gm_set_u32(sp + 36, R(4));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A66FFCu, hle_fn_3_C43E0);
    NV_R(29, R(3));
    R(4) = R(28);
    R(3) = MCK_BSS_8ABC;
    BL(0x80A6700Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = MCK_BSS_8ABC;
    NV_R(26, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = D_80A67150;
    R(11) = gm_u32(sp + 40);
    R(5) = MCK_BSS_8AB0;
    R(10) = gm_u32(sp + 20);
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(MCK_BSS_8AC8, R(26));
    gm_set_u32(MCK_BSS_8ACC, R(12));
    gm_set_u32(MCK_BSS_8AD0, R(11));
    gm_set_u32(MCK_BSS_8AD4, R(10));
    gm_set_u32(MCK_BSS_8AD8, R(9));
    gm_set_u32(MCK_BSS_8ADC, R(8));
    gm_set_u32(MCK_BSS_8AE0, R(7));
    gm_set_u32(MCK_BSS_8AE4, R(6));
    gm_set_u32(MCK_BSS_8AE8, R(0));
    gm_set_u32(MCK_BSS_8ABC, R(30));
    gm_set_u32(MCK_BSS_8AEC, R(29));
    BL(0x80A6706Cu, __register_global_object_809A2E40);
    R(11) = sp + 384;
}

/* 0x80A67090: (by use) calls __destroy_arr */
static void mck_f7090(GM_CTX) {
    R(3) = 0x80B00000u;
    R(4) = 0x80A60000u;
    R(3) = MCK_DATA_B940;
    R(5) = 24;
    R(4) = D_80A670B0;
    R(6) = 4;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* 0x80A670B0: (by use) calls __dl */
static void mck_f70B0(GM_CTX) {
    I2_FN(0x80A670B0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 1)) {
            BL(0x80A670D8u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80A671B0: a state's base StateID (sFStateVirtualID_c: returns StateID_DieFall__5dEn_c, 0x80357BF4) - (gm_en_enemies.c, mechakoopa_base_state_diefall_671b0: returns dEn_c::StateID_DieFall 0x80357BF4) */
static void mck_superID_DieFall(GM_CTX) {
    R(3) = D_80357BF4;
}

/* 0x80A671C0: a state's base StateID (sFStateVirtualID_c: returns lbl_80352DB4, 0x80352DB4) - (gm_en_enemies.c, mechakoopa_base_state_carry_671c0: returns the DOL state 0x80352DB4, the base of daEnMechaKoopa_c's StateID_Carry) */
static void mck_superID_Carry(GM_CTX) {
    R(3) = D_80352DB4;
}

/* ================================================================== daEnMet_c (met, linked 0x80A674B0-0x80A69C5F) */

/* 0x80A674B0: the profile's build (EN_MET): new daEnMet_c, its constructor inlined */
static void met_build(GM_CTX) {
    I2_FN(0x80A674B0u);
    R(3) = 2176;
    BL(0x80A674CCu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A674DCu, fn_80037EF0);
        R(4) = 0x80B00000u;
        R(3) = R(31) + 2012;
        R(4) = MET_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80A674F0u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 2040, R(0));
        R(3) = R(31) + 2044;
        BL(0x80A67500u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, R(31) + 2108);
        R(3) = R(30);
        BL(0x80A6750Cu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = MET_DATA_5DC0;
        gm_set_u32(R(30) + 0, R(3));
    }
    R(3) = R(31);
}

/* 0x80A67540: create (vtable + 0x8) */
static void met_create(GM_CTX) {
    I2_FN(0x80A67540u);
    NV_R(30, MET_PROFILE);
    NV_R(29, MET_RO_3060);
    NV_R(28, R(3));
    BL(0x80A67574u, hle_fn_3_C4A60);
    LFS(1, MET_RO_30D4);
    R(3) = R(28);
    R(4) = MET_DATA_BF4C;
    R(5) = MET_DATA_BF50;
    R(6) = MET_DATA_BF60;
    R(7) = 0;
    BL(0x80A67590u, fn_800381B0);
    LFS(0, MET_RO_30D8);
    R(3) = R(28);
    STFS(R(28) + AC_SCALE_X, 0);
    R(4) = R(28) + 172;
    STFS(R(28) + AC_SCALE_Y, 0);
    STFS(R(28) + AC_SCALE_Z, 0);
    BL(0x80A675ACu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    LFS(1, MET_RO_30D4);
    R(4) = 0x10000u;
    NV_R(30, 0);
    R(8) = 24576;
    LFS(0, MET_RO_30DC);
    R(11) = R(4) - 8192;
    R(0) = R(4) - 28672;
    gm_set_u8(R(28) + 840, R(3));
    NV_R(31, 1);
    R(10) = -16384;
    R(9) = 16384;
    STFS(R(28) + 208, 1);
    R(4) = R(28);
    R(3) = R(28) + 492;
    STFS(R(28) + 212, 0);
    R(5) = R(28) + 1568;
    R(6) = R(28) + 1556;
    R(7) = R(28) + 1584;
    STFS(R(28) + 216, 1);
    gm_set_u32(R(28) + 1556, R(30));
    gm_set_u32(R(28) + 1560, R(30));
    gm_set_u32(R(28) + 1564, R(11));
    gm_set_u32(R(28) + 1568, R(31));
    gm_set_u32(R(28) + 1572, R(10));
    gm_set_u32(R(28) + 1576, R(9));
    gm_set_u32(R(28) + 1580, R(30));
    gm_set_u32(R(28) + 1584, R(30));
    gm_set_u32(R(28) + 1588, R(8));
    gm_set_u32(R(28) + 1592, R(0));
    gm_set_u32(R(28) + 1596, R(8));
    BL(0x80A67628u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(4) = MET_RO_3098;
    LFS(4, R(28) + AC_POS_X);
    LFS(3, MET_RO_3098);
    R(3) = 0xFFBB0000u;
    R(6) = R(3) - 2;
    LFS(2, MET_RO_309C);
    LFS(1, MET_RO_30A0);
    R(8) = 3;
    LFS(0, MET_RO_30A4);
    R(7) = 79;
    R(0) = gm_u32(MET_RO_30B8);
    R(4) = R(28);
    STFS(R(28) + 568, 4);
    R(3) = R(28) + 328;
    R(5) = R(28) + 1520;
    STFS(R(28) + 1520, 3);
    STFS(R(28) + 1524, 2);
    STFS(R(28) + 1528, 1);
    STFS(R(28) + 1532, 0);
    gm_set_u8(R(28) + 1536, R(8));
    gm_set_u8(R(28) + 1537, R(30));
    gm_set_u32(R(28) + 1540, R(7));
    gm_set_u32(R(28) + 1544, R(6));
    gm_set_u16(R(28) + 1548, R(30));
    gm_set_u32(R(28) + 1552, R(0));
    BL(0x80A67690u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(28) + 328;
    BL(0x80A67698u, hle_ActivePhysics_AddToList);
    R(0) = gm_u32(R(28) + 4);
    LFS(3, MET_RO_30D4);
    LFS(2, MET_RO_30DC);
    R(0) = R(0) & 0x3u;
    CR0(ctx, R(0));
    LFS(1, MET_RO_30E0);
    LFS(0, MET_RO_30E4);
    STFS(R(28) + 800, 3);
    STFS(R(28) + 804, 2);
    STFS(R(28) + 276, 1);
    STFS(R(28) + 248, 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(28) + 840);
        R(3) = 0x80430000u;
        R(4) = 0x80B20000u;
        gm_set_u8(R(28) + 1988, R(30));
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(3) = D_8042C1A4;
        R(0) = (uint32_t)gm_s16(R(3) + R(0));
        R(3) = R(28);
        gm_set_u32(R(28) + 1916, R(31));
        R(4) = MET_BSS_8B10;
        gm_set_u16(R(28) + AC_ANGLE_Y, R(0));
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A6771Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(28) + 840);
            R(6) = 2;
            LFS(1, R(28) + AC_POS_Y);
            R(5) = -32768;
            LFS(0, MET_RO_30E8);
            R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
            R(3) = MET_RO_30BC;
            R(4) = 0x80B20000u;
            R(0) = (uint32_t)gm_s16(R(3) + R(0));
            FS(0, F(1) + F(0));
            gm_set_u8(R(28) + 1988, R(31));
            R(3) = R(28);
            R(4) = MET_BSS_8B50;
            gm_set_u32(R(28) + 1916, R(6));
            STFS(R(28) + AC_POS_Y, 0);
            gm_set_u16(R(28) + AC_ANGLE_X, R(5));
            gm_set_u16(R(28) + AC_ANGLE_Y, R(0));
            R(12) = gm_u32(R(28) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A67774u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            cr_cmp_u(ctx, 0, R(0), 0x2u);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(28) + 840);
                R(3) = 0x80430000u;
                R(4) = 0x80350000u;
                gm_set_u8(R(28) + 1988, R(30));
                R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                R(3) = D_8042C1A4;
                R(0) = (uint32_t)gm_s16(R(3) + R(0));
                R(3) = R(28);
                gm_set_u32(R(28) + 1916, R(30));
                R(4) = D_803539E4;
                gm_set_u16(R(28) + AC_ANGLE_Y, R(0));
                STFS(R(28) + AC_SPEED_Y, 3);
                R(12) = gm_u32(R(28) + FB_VTABLE);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A677B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                cr_cmp_u(ctx, 0, R(0), 0x3u);
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(28) + 840);
                    R(5) = -32768;
                    R(4) = 0x80350000u;
                    R(3) = MET_RO_30BC;
                    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                    gm_set_u8(R(28) + 1988, R(31));
                    R(0) = (uint32_t)gm_s16(R(3) + R(0));
                    R(3) = R(28);
                    gm_set_u32(R(28) + 1916, R(30));
                    R(4) = D_803539E4;
                    gm_set_u16(R(28) + AC_ANGLE_X, R(5));
                    gm_set_u16(R(28) + AC_ANGLE_Y, R(0));
                    STFS(R(28) + AC_SPEED_Y, 3);
                    R(12) = gm_u32(R(28) + FB_VTABLE);
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A67800u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
    }
    R(3) = 1;
}

/* 0x80A67830: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. */
static void met_f7830(GM_CTX) {
    I2_FN(0x80A67830u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, MET_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 2012;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80A67870u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = MET_DATA_BF50;
    R(3) = gm_u32(D_8042A038);
    R(4) = MET_DATA_BF4C;
    R(3) = R(3) + 4;
    BL(0x80A67888u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 2040, R(3));
    R(3) = R(29) + 2040;
    R(4) = MET_DATA_BF4C;
    BL(0x80A67898u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 2044;
    R(4) = sp + 16;
    R(5) = R(29) + 2012;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A678BCu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 2044;
    BL(0x80A678C4u, hle_sub_80064BD0);
    R(3) = R(29) + 2040;
    R(4) = MET_DATA_BF6C;
    BL(0x80A678D0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 2108;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 2012;
    R(7) = 0;
    BL(0x80A678F0u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 2012;
    BL(0x80A678F8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A67920: (by use) calls cvtSndObjctPos, startSound; 2 virtual / pointer calls */
static void met_f7920(GM_CTX) {
    I2_FN(0x80A67920u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80AD0000u;
    R(5) = 1;
    R(6) = MET_RO_3060;
    LFS(0, MET_RO_30D8);
    R(0) = 0;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_Y);
    gm_set_u8(R(3) + 1988, R(5));
    FS(1, F(1) - F(0));
    LFS(0, R(3) + AC_POS_X);
    gm_set_u32(R(3) + 1916, R(0));
    STFS(R(3) + AC_POS_Y, 1);
    LFS(1, R(4) + AC_POS_X);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        gm_set_u8(R(3) + 840, R(5));
    } else {
        gm_set_u8(R(3) + 840, R(0));
    }
    LFS(1, MET_RO_30D4);
    LFS(0, MET_RO_30EC);
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + AC_SPEED_Y, 1);
    STFS(R(3) + AC_SPEED_Z, 1);
    STFS(R(3) + 244, 1);
    STFS(R(3) + 248, 0);
    STFS(R(3) + 252, 1);
    R(3) = R(4);
    R(12) = gm_u32(R(4) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A679B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(7) = gm_u8(R(3) + 0);
    R(0) = 9;
    R(4) = gm_u32(R(31) + 376);
    R(5) = 0x80430000u;
    gm_set_u8(R(31) + 909, R(7));
    R(3) = sp + 8;
    R(6) = R(4) | 0xA0u;
    R(4) = R(31) + 172;
    gm_set_u32(R(31) + 376, R(6));
    gm_set_u8(R(31) + 373, R(0));
    gm_set_u8(R(31) + 644, R(7));
    NV_R(30, gm_u32(D_80429D5C));
    BL(0x80A679E4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = sp + 8;
    R(4) = 444;
    R(6) = 0;
    BL(0x80A679F8u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(4) = 0x80350000u;
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = D_80353A64;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A67A14u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u32(R(31) + 1556);
    R(0) = -1;
    R(3) = gm_u8(R(31) + 909);
    R(7) = R(4) & 0xFFF3FFFFu;
    R(6) = gm_u32(R(31) + 1568);
    R(5) = gm_u32(R(31) + 1584);
    R(4) = gm_u32(R(31) + 1600);
    R(6) = R(6) & 0xFFF3FFFFu;
    R(5) = R(5) & 0xFFF3FFFFu;
    gm_set_u32(R(31) + 1556, R(7));
    R(4) = R(4) & 0xFFF3FFFFu;
    gm_set_u32(R(31) + 1568, R(6));
    gm_set_u32(R(31) + 1584, R(5));
    gm_set_u32(R(31) + 1600, R(4));
    gm_set_u8(R(31) + 644, R(3));
    gm_set_u8(R(31) + 909, R(0));
}

/* 0x80A67A70: execute (vtable + 0x20) */
static void met_execute(GM_CTX) {
    I2_FN(0x80A67A70u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A67A98u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A67AA0u, fn_80039E50);
    R(3) = 1;
}

/* 0x80A67AC0: vf2D0 (vtable + 0x2D0) (past dEn_c's slots: the class's own) */
static void met_vf2D0(GM_CTX) {
    I2_FN(0x80A67AC0u);
    NV_R(31, MET_BSS_8B00);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A67AF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = MET_BSS_8B10;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A67B08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = MET_BSS_8B90;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A67B30u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A67B48u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = MET_BSS_8B50;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A67B5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(4) = MET_BSS_8BD0;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A67B84u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A67BA0: isQuakeDamage (vtable + 0x150) */
static void met_isQuakeDamage(GM_CTX) {
    R(0) = gm_u32(R(3) + 1916);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if (CR_BIT(ctx, 2)) {
        R(3) = 1;
        return;
    }
    R(0) = gm_u32(R(3) + 628);
    R(3) = R(0) & 0x1FE000u;
}

/* 0x80A67BC0: vf2C8 (vtable + 0x2C8) (past dEn_c's slots: the class's own) */
static void met_vf2C8(GM_CTX) {
    I2_FN(0x80A67BC0u);
    int skip_80A67C88 = 0;
    int skip_80A67CE4 = 0;
    R(5) = 0;
    NV_R(31, R(3));
    NV_R(30, R(4));
    R(3) = R(30);
    R(4) = R(31);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 1012);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A67BF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A67C14u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_80353A64;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A67C2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            LFS(3, R(31) + AC_POS_X);
            LFS(2, R(31) + 208);
            LFS(1, R(30) + AC_POS_X);
            LFS(0, R(30) + 208);
            FS(2, F(3) + F(2));
            FS(1, F(1) + F(0));
            BL(0x80A67C58u, hle_fn_80064A30);
            R(4) = gm_u8(R(31) + 1988);
            R(3) = R(3) & 0xFFu;
            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(31) + 840);
                cr_cmp_u(ctx, 0, R(0), R(3));
                if (!CR_BIT(ctx, 2)) skip_80A67C88 = 1;
            }
            if (!skip_80A67C88) {
                cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                if (CR_BIT(ctx, 2)) skip_80A67CE4 = 1;
                if (!skip_80A67CE4) {
                    R(0) = gm_u8(R(31) + 840);
                    cr_cmp_u(ctx, 0, R(0), R(3));
                    if (!CR_BIT(ctx, 2)) skip_80A67CE4 = 1;
                }
            }
            if (!skip_80A67CE4) {
                R(0) = gm_u8(R(31) + 1988);
                R(3) = gm_u8(R(31) + 840);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                R(0) = R(3) ^ 0x1u;
                gm_set_u8(R(31) + 840, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = 0x80AD0000u;
                    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                    R(3) = MET_RO_30BC;
                    R(0) = (uint32_t)gm_s16(R(3) + R(0));
                    gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
                } else {
                    R(3) = 0x80430000u;
                    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                    R(3) = D_8042C1A4;
                    R(0) = (uint32_t)gm_s16(R(3) + R(0));
                    gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
                }
                LFS(1, R(31) + AC_SPEED_X);
                LFS(0, R(31) + 244);
                FU(1) = FU(1) ^ 0x8000000000000000ull;
                FU(0) = FU(0) ^ 0x8000000000000000ull;
                STFS(R(31) + AC_SPEED_X, 1);
                STFS(R(31) + 244, 0);
            }
        }
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x80A67D10: draw (vtable + 0x2C) */
static void met_draw(GM_CTX) {
    I2_FN(0x80A67D10u);
    R(0) = gm_u32(R(3) + 1916);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        BL(0x80A67D2Cu, fn_800387D0);
    } else {
        { uint32_t ea_ = R(3) + 2044; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A67D40u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x80A67D60: deleteReady (vtable + 0x38) */
static void met_deleteReady(GM_CTX) {
}

/* 0x80A67D70: doDelete (vtable + 0x14) */
static void met_doDelete(GM_CTX) {
    I2_FN(0x80A67D70u);
    NV_R(31, R(3));
    BL(0x80A67D88u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 2032);
    cr_cmp_u(ctx, 0, R(0), R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 2108);
        R(3) = R(31) + 2108;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A67DA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 2044);
        R(3) = R(31) + 2044;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A67DBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80A67DE0: (by use) calls fn_80038360, PSMTXTrans, applyRotationY, PSMTXConcat, applyRotationX, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf .. */
static void met_f7DE0(GM_CTX) {
    I2_FN(0x80A67DE0u);
    gptr sp = gm_frame_sp;
    NV_R(31, MET_RO_3060);
    NV_R(30, R(3));
    BL(0x80A67E04u, fn_80038360);
    LFS(3, R(30) + AC_POS_Z);
    R(3) = R(30) + 124;
    LFS(2, R(30) + AC_POS_Y);
    LFS(1, R(30) + AC_POS_X);
    R(5) = (uint32_t)gm_s16(R(30) + AC_ANGLE_X);
    R(4) = (uint32_t)gm_s16(R(30) + AC_ANGLE_Y);
    R(0) = (uint32_t)gm_s16(R(30) + AC_ANGLE_Z);
    STFS(sp + 36, 1);
    STFS(sp + 40, 2);
    STFS(sp + 44, 3);
    gm_set_u16(sp + 16, R(5));
    gm_set_u16(sp + 18, R(4));
    gm_set_u16(sp + 20, R(0));
    BL(0x80A67E3Cu, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 18);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A67E50u, hle_applyRotationY__4mMtxFPs);
    LFS(1, MET_RO_30D4);
    R(3) = sp + 96;
    LFS(2, MET_RO_30F0);
    FU(3) = FU(1);
    BL(0x80A67E64u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 96;
    R(5) = R(3);
    BL(0x80A67E74u, PSMTXConcat_801C0540);
    R(0) = gm_u16(sp + 16);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A67E88u, hle_applyRotationX__4mMtxFPs);
    LFS(1, MET_RO_30D4);
    R(3) = sp + 48;
    LFS(2, MET_RO_30F4);
    FU(3) = FU(1);
    BL(0x80A67E9Cu, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 48;
    R(5) = R(3);
    BL(0x80A67EACu, PSMTXConcat_801C0540);
    R(3) = R(30) + 2044;
    R(4) = R(30) + 124;
    BL(0x80A67EB8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(2, R(30) + 1132);
    R(3) = R(30) + 2044;
    LFS(1, R(30) + 1128);
    R(4) = sp + 24;
    LFS(0, R(30) + 1124);
    STFS(sp + 24, 0);
    STFS(sp + 28, 1);
    STFS(sp + 32, 2);
    BL(0x80A67EDCu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 2044;
    R(4) = 0;
    BL(0x80A67EE8u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80A67F00: (by use) calls checkWater */
static void met_f7F00(GM_CTX) {
    I2_FN(0x80A67F00u);
    R(4) = 0x80AD0000u;
    R(5) = 0x80AD0000u;
    R(4) = MET_RO_30F8;
    LFS(0, MET_RO_3100);
    R(0) = gm_u8(R(3) + 840);
    LFS(2, R(3) + AC_POS_Y);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(3, R(3) + AC_POS_X);
    LFS(1, R(4) + R(0));
    FS(2, F(2) - F(0));
    R(3) = gm_u8(R(3) + 911);
    R(4) = 0;
    FS(1, F(3) + F(1));
    BL(0x80A67F44u, checkWater__5dBc_cFffUcPf_80075270);
    R(3) = R(3) & 0xFFu;
    R(0) = R(3) - 3;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x80A67F70: vf2E4 (vtable + 0x2E4) (past dEn_c's slots: the class's own) */
static void met_vf2E4(GM_CTX) {
    I2_FN(0x80A67F70u);
    int skip_80A68064 = 0;
    int skip_80A6809C = 0;
    R(4) = D_8042C1A8;
    NV_R(31, 0);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 840);
    R(5) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = (uint32_t)gm_s16(R(4) + R(0));
    R(0) = R(5) + R(0);
    gm_set_u16(R(3) + AC_ANGLE_Y, R(0));
    { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A67FC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = MET_BSS_8B50;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A67FDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A68000u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = MET_BSS_8BD0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A68018u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) skip_80A68064 = 1;
    }
    if (!skip_80A68064) {
        R(0) = gm_u8(R(30) + 840);
        R(3) = MET_RO_30BC;
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        NV_R(28, (uint32_t)gm_s16(R(3) + R(0)));
        R(3) = R(28);
        BL(0x80A68044u, abs_802DE514);
        NV_R(29, R(3));
        R(3) = (uint32_t)gm_s16(R(30) + AC_ANGLE_Y);
        BL(0x80A68050u, abs_802DE514);
        cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(29));
        if (CR_BIT(ctx, 1)) skip_80A6809C = 1;
        if (!skip_80A6809C) {
            gm_set_u16(R(30) + AC_ANGLE_Y, R(28));
            NV_R(31, 1);
            skip_80A6809C = 1;
        }
    }
    if (!skip_80A6809C) {
        R(0) = gm_u8(R(30) + 840);
        R(3) = D_8042C1A4;
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        NV_R(28, (uint32_t)gm_s16(R(3) + R(0)));
        R(3) = R(28);
        BL(0x80A68080u, abs_802DE514);
        NV_R(29, R(3));
        R(3) = (uint32_t)gm_s16(R(30) + AC_ANGLE_Y);
        BL(0x80A6808Cu, abs_802DE514);
        cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(29));
        if (!CR_BIT(ctx, 0)) {
            gm_set_u16(R(30) + AC_ANGLE_Y, R(28));
            NV_R(31, 1);
        }
    }
    R(3) = R(31);
}

/* 0x80A680C0: CreateIceActors (vtable + 0x22C) (dEn_c's slot: CreateIceActors) */
static void met_CreateIceActors(GM_CTX) {
    I2_FN(0x80A680C0u);
    gptr sp = gm_frame_sp;
    R(7) = 0x80AD0000u;
    R(6) = 0x80B20000u;
    R(7) = MET_RO_3060;
    R(0) = gm_u8(MET_BSS_8D00);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(5) = 0x80B20000u;
        LFS(2, MET_RO_30D8);
        R(4) = MET_BSS_8D04;
        LFS(0, MET_RO_3108);
        LFS(1, MET_RO_3104);
        R(0) = 1;
        STFS(MET_BSS_8D04, 2);
        STFS(MET_BSS_8D08, 1);
        STFS(MET_BSS_8D0C, 2);
        STFS(MET_BSS_8D10, 0);
        STFS(MET_BSS_8D14, 0);
        STFS(MET_BSS_8D18, 0);
        STFS(MET_BSS_8D1C, 0);
        STFS(MET_BSS_8D20, 0);
        STFS(MET_BSS_8D24, 0);
        gm_set_u8(MET_BSS_8D00, R(0));
    }
    LFS(3, R(3) + AC_POS_Z);
    R(6) = 0x80B20000u;
    LFS(2, R(3) + AC_POS_X);
    R(0) = 0;
    LFS(1, R(3) + AC_POS_Y);
    R(6) = MET_BSS_8D04;
    LFS(0, MET_RO_310C);
    R(4) = sp + 20;
    gm_set_u32(sp + 24, R(0));
    R(5) = 1;
    FS(1, F(1) - F(0));
    LFS(0, MET_RO_30D4);
    gm_set_u32(sp + 28, R(0));
    gm_set_u32(sp + 32, R(0));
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
    gm_set_u32(sp + 20, R(0));
    STFS(sp + 24, 2);
    STFS(sp + 28, 1);
    STFS(sp + 32, 3);
    R(0) = gm_u32(R(3) + 1916);
    R(3) = R(3) + 1156;
    STFS(sp + 8, 2);
    R(0) = (uint32_t)((int32_t)R(0) * 12);
    STFS(sp + 12, 1);
    R(6) = R(6) + R(0);
    STFS(sp + 16, 3);
    LFS(1, R(6) + 8);
    LFS(2, R(6) + 4);
    LFS(3, R(6) + 0);
    STFS(sp + 36, 3);
    STFS(sp + 40, 2);
    STFS(sp + 44, 1);
    STFS(sp + 48, 0);
    STFS(sp + 52, 0);
    STFS(sp + 56, 0);
    STFS(sp + 60, 0);
    STFS(sp + 64, 0);
    STFS(sp + 68, 0);
    STFS(sp + 72, 0);
    STFS(sp + 76, 0);
    BL(0x80A681F4u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    R(4) = 0x809B0000u;
    NV_R(31, R(3));
    R(3) = sp + 20;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x80A68210u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x80A68230: vf298 (vtable + 0x298) (past dEn_c's slots: the class's own) */
static void met_vf298(GM_CTX) {
    I2_FN(0x80A68230u);
    NV_R(31, R(3));
    BL(0x80A68248u, fn_8003B3E0);
    R(3) = 0x80AD0000u;
    LFS(0, MET_RO_30E4);
    STFS(R(31) + 280, 0);
}

/* 0x80A68270: vf2A0 (vtable + 0x2A0) (past dEn_c's slots: the class's own) */
static void met_vf2A0(GM_CTX) {
    fn_8003B6F0(ctx, base); return;
}

/* 0x80A68280: vf29C (vtable + 0x29C) (past dEn_c's slots: the class's own) */
static void met_vf29C(GM_CTX) {
    I2_FN(0x80A68280u);
    gptr sp = gm_frame_sp;
    NV_R(31, MET_RO_3060);
    NV_R(30, R(3));
    BL(0x80A682A4u, fn_8003B830);
    LFS(1, MET_RO_30D4);
    LFS(0, R(30) + 244);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30) + 492;
        BL(0x80A682BCu, isFoot__5dBc_cFv_80070CB0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(30) + 840);
            R(3) = 0x80B00000u;
            R(4) = MET_RO_30C8;
            LFS(3, R(30) + AC_POS_Y);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            LFS(2, R(30) + AC_POS_X);
            LFS(1, R(4) + R(0));
            R(3) = MET_DATA_BF74;
            STFS(R(30) + AC_SPEED_X, 1);
            R(5) = sp + 8;
            LFS(0, MET_RO_3110);
            R(4) = 0;
            STFS(R(30) + 244, 1);
            R(6) = 0;
            R(7) = 0;
            STFS(sp + 8, 2);
            STFS(sp + 12, 3);
            STFS(sp + 16, 0);
            BL(0x80A68310u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        }
    }
}

/* 0x80A68330: initializeState_Walk (daEnMet_c::StateID_Walk) */
static void met_initializeState_Walk(GM_CTX) {
    I2_FN(0x80A68330u);
    gptr sp = gm_frame_sp;
    NV_R(31, MET_RO_3060);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A68364u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = MET_BSS_8B90;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6837Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 44);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A68398u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_80353B24;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A683B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 44);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A683CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = D_80353AE4;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A683E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(30) + 916);
                R(3) = R(30) + 916;
                R(12) = gm_u32(R(12) + 44);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A68400u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = D_80353AA4;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A68418u; ppc_call_indirect(ctx, base, ctx->ctr); }
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0x80B00000u;
                    R(3) = R(30) + 2040;
                    R(4) = MET_DATA_BF6C;
                    BL(0x80A68430u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
                    gm_set_u32(sp + 8, R(3));
                    R(3) = R(30) + 2108;
                    R(4) = R(30) + 2044;
                    R(5) = sp + 8;
                    R(6) = 0;
                    BL(0x80A68448u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
                    LFS(1, MET_RO_310C);
                    R(3) = R(30) + 2044;
                    R(4) = R(30) + 2108;
                    BL(0x80A68458u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
                    LFS(1, MET_RO_30D8);
                    R(3) = R(30) + 2108;
                    BL(0x80A68464u, hle_setUpdateRate__Q23m3d6banm_cFf);
                }
            }
        }
    }
    R(4) = gm_u8(R(30) + 840);
    R(3) = 0x80430000u;
    R(0) = 1;
    R(5) = MET_RO_30C0;
    R(6) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(4) = rotl32(R(4), 1) & 0xFFFFFFFEu;
    R(3) = D_8042C1A4;
    LFS(0, R(5) + R(6));
    R(3) = (uint32_t)gm_s16(R(3) + R(4));
    STFS(R(30) + AC_SPEED_X, 0);
    gm_set_u16(R(30) + AC_ANGLE_Y, R(3));
    gm_set_u32(R(30) + 1916, R(0));
}

/* 0x80A684B0: finalizeState_Walk (daEnMet_c::StateID_Walk) */
static void met_finalizeState_Walk(GM_CTX) {
}

/* 0x80A684C0: executeState_Walk (daEnMet_c::StateID_Walk) */
static void met_executeState_Walk(GM_CTX) {
    I2_FN(0x80A684C0u);
    int skip_80A685DC = 0;
    NV_R(30, MET_RO_3060);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 2044);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 2044;
    { ctx->lr = 0x80A684F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x80A68500u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x80A68508u, hle_doSpriteMovement);
    R(3) = R(29) + 492;
    BL(0x80A68510u, isFoot__5dBc_cFv_80070CB0);
    NV_R(31, R(3));
    R(3) = R(29);
    BL(0x80A6851Cu, hle_fn_80096F60);
    R(4) = gm_u32(R(29) + 628);
    R(3) = R(29) + 492;
    BL(0x80A68528u, checkHead__5dBc_cFUl_8006EF40);
    R(3) = R(29);
    BL(0x80A68530u, hle_fn_80097050);
    R(3) = R(29) + 492;
    BL(0x80A68538u, isFoot__5dBc_cFv_80070CB0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 1;
        BL(0x80A68548u, isBgmAccentSign__6dAudioFUc_8006A200);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            LFS(0, MET_RO_30D4);
            STFS(R(29) + AC_SPEED_Y, 0);
        } else {
            LFS(2, MET_RO_30DC);
            R(4) = 0;
            LFS(0, R(29) + AC_POS_Y);
            LFS(1, R(29) + AC_POS_X);
            FS(2, F(2) + F(0));
            R(3) = gm_u8(R(29) + 911);
            BL(0x80A6856Cu, checkWater__5dBc_cFffUcPf_80075270);
            R(0) = gm_u8(R(29) + 1117);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    LFS(0, MET_RO_30D8);
                    STFS(R(29) + AC_SPEED_Y, 0);
                    skip_80A685DC = 1;
                }
            }
            if (!skip_80A685DC) {
                LFS(0, MET_RO_3114);
                STFS(R(29) + AC_SPEED_Y, 0);
            }
        }
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(29) + 1117);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                LFS(1, R(29) + AC_SPEED_Y);
                LFS(0, MET_RO_30D4);
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    LFS(1, R(29) + 1100);
                    LFS(0, R(29) + 784);
                    FS(0, F(1) + F(0));
                    STFS(R(29) + 1100, 0);
                }
            }
        }
    }
    R(0) = gm_u8(R(29) + 840);
    R(3) = 21;
    R(4) = gm_u32(R(29) + 628);
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
    R(0) = R(4) &R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(29);
        BL(0x80A685FCu, hle_fn_3_C5130);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            return;
        }
    }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(4) = 0x80B20000u;
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 212);
    R(4) = MET_BSS_8B90;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A68620u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A68640: initializeState_Upmet_Walk (daEnMet_c::StateID_Upmet_Walk) */
static void met_initializeState_Upmet_Walk(GM_CTX) {
    I2_FN(0x80A68640u);
    gptr sp = gm_frame_sp;
    R(4) = MET_DATA_BF6C;
    NV_R(31, MET_RO_3060);
    NV_R(30, R(3));
    R(3) = R(3) + 2040;
    BL(0x80A68670u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 2108;
    R(4) = R(30) + 2044;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80A68688u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, MET_RO_310C);
    R(3) = R(30) + 2044;
    R(4) = R(30) + 2108;
    BL(0x80A68698u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, MET_RO_30D8);
    R(3) = R(30) + 2108;
    BL(0x80A686A4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(6) = gm_u8(R(30) + 840);
    R(3) = 0;
    LFS(1, MET_RO_30D4);
    R(0) = 2;
    R(5) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(4) = MET_RO_30C0;
    LFS(2, R(4) + R(5));
    R(5) = rotl32(R(6), 1) & 0xFFFFFFFEu;
    R(4) = MET_RO_30BC;
    LFS(0, MET_RO_3118);
    R(4) = (uint32_t)gm_s16(R(4) + R(5));
    STFS(R(30) + AC_SPEED_X, 2);
    gm_set_u16(R(30) + AC_ANGLE_Y, R(4));
    STFS(R(30) + 280, 1);
    gm_set_u32(R(30) + 2164, R(3));
    gm_set_u32(R(30) + 1916, R(0));
    STFS(R(30) + 276, 0);
}

/* 0x80A68700: finalizeState_Upmet_Walk (daEnMet_c::StateID_Upmet_Walk) */
static void met_finalizeState_Upmet_Walk(GM_CTX) {
}

/* 0x80A68710: executeState_Upmet_Walk (daEnMet_c::StateID_Upmet_Walk) */
static void met_executeState_Upmet_Walk(GM_CTX) {
    I2_FN(0x80A68710u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 2044);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 2044;
    { ctx->lr = 0x80A68738u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A68740u, hle_fn_8006CE70);
    R(3) = R(31);
    BL(0x80A68748u, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80A68754u, checkHead__5dBc_cFUl_8006EF40);
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80A68760u, checkWall__5dBc_cFPf_8006FA40);
    R(3) = R(31);
    R(4) = sp + 8;
    BL(0x80A6876Cu, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
    R(0) = gm_u32(R(31) + 628);
    R(4) = R(3);
    R(0) = R(0) & 0x3C000000u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 0x80AD0000u;
        R(0) = 1;
        LFS(0, MET_RO_30D4);
        gm_set_u32(R(31) + 2164, R(0));
        STFS(R(31) + AC_SPEED_Y, 0);
    } else {
        R(0) = gm_u32(R(31) + 2164);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(2, R(31) + 184);
            R(0) = 0;
            LFS(1, R(31) + 188);
            R(4) = 0x80B20000u;
            LFS(0, R(31) + 192);
            R(3) = R(31);
            gm_set_u32(R(31) + 2164, R(0));
            R(4) = MET_BSS_8BD0;
            STFS(R(31) + AC_POS_X, 2);
            STFS(R(31) + AC_POS_Y, 1);
            STFS(R(31) + AC_POS_Z, 0);
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A687DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(3) = R(31);
        BL(0x80A687F0u, hle_fn_3_C4B50);
        return;
    }
    R(0) = gm_u8(R(31) + 840);
    R(5) = 21;
    R(6) = gm_u32(R(31) + 628);
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(5) << s_; }
    R(0) = R(6) &R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = MET_BSS_8BD0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A68828u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(1, sp + 8);
        R(3) = 0x80AD0000u;
        LFS(0, MET_RO_311C);
        FU(1) = FU(1) & ~0x8000000000000000ull;
        F(1) = frsp(F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(3) = R(31);
            BL(0x80A68858u, hle_fn_3_C4B50);
        }
    }
}

/* 0x80A68870: initializeState_Turn (daEnMet_c::StateID_Turn) */
static void met_initializeState_Turn(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(4) = 0x80AD0000u;
    LFS(0, MET_RO_30D4);
    R(0) = R(0) ^ 0x1u;
    gm_set_u8(R(3) + 840, R(0));
    STFS(R(3) + AC_SPEED_X, 0);
}

/* 0x80A68890: finalizeState_Turn (daEnMet_c::StateID_Turn) */
static void met_finalizeState_Turn(GM_CTX) {
}

/* 0x80A688A0: executeState_Turn (daEnMet_c::StateID_Turn) */
static void met_executeState_Turn(GM_CTX) {
    I2_FN(0x80A688A0u);
    NV_R(31, MET_RO_3060);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 2044);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 2044;
    { ctx->lr = 0x80A688D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80A688DCu, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80A688E4u, hle_doSpriteMovement);
    R(3) = R(30);
    BL(0x80A688ECu, hle_fn_80096F60);
    R(4) = gm_u32(R(30) + 628);
    R(3) = R(30) + 492;
    BL(0x80A688F8u, checkHead__5dBc_cFUl_8006EF40);
    R(3) = R(30);
    BL(0x80A68900u, hle_fn_80097050);
    R(3) = R(30) + 492;
    BL(0x80A68908u, isFoot__5dBc_cFv_80070CB0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 1;
        BL(0x80A68918u, isBgmAccentSign__6dAudioFUc_8006A200);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(30) + 1117);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                LFS(0, MET_RO_3114);
                STFS(R(30) + AC_SPEED_Y, 0);
            } else {
                LFS(0, MET_RO_30D8);
                STFS(R(30) + AC_SPEED_Y, 0);
            }
        } else {
            LFS(0, MET_RO_30D4);
            STFS(R(30) + AC_SPEED_Y, 0);
        }
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 740);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A68960u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 44);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A6897Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = R(3);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A68994u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A689B0: initializeState_Upmet_Turn (daEnMet_c::StateID_Upmet_Turn) */
static void met_initializeState_Upmet_Turn(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(4) = 0x80AD0000u;
    LFS(0, MET_RO_30D4);
    R(0) = R(0) ^ 0x1u;
    gm_set_u8(R(3) + 840, R(0));
    STFS(R(3) + AC_SPEED_X, 0);
}

/* 0x80A689D0: finalizeState_Upmet_Turn (daEnMet_c::StateID_Upmet_Turn) */
static void met_finalizeState_Upmet_Turn(GM_CTX) {
}

/* 0x80A689E0: executeState_Upmet_Turn (daEnMet_c::StateID_Upmet_Turn) */
static void met_executeState_Upmet_Turn(GM_CTX) {
    I2_FN(0x80A689E0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 2044);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 2044;
    { ctx->lr = 0x80A68A08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A68A10u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A68A18u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x80A68A20u, hle_fn_80096F60);
    R(4) = gm_u32(R(31) + 628);
    R(3) = R(31) + 492;
    BL(0x80A68A2Cu, checkHead__5dBc_cFUl_8006EF40);
    R(3) = R(31);
    BL(0x80A68A34u, hle_fn_80097050);
    R(0) = gm_u32(R(31) + 628);
    R(0) = R(0) & 0x3C000000u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(0, MET_RO_30D4);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 740);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A68A60u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 44);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A68A7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = R(3);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A68A94u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A68AB0: vf2A4 (vtable + 0x2A4) (past dEn_c's slots: the class's own) */
static void met_vf2A4(GM_CTX) {
    I2_FN(0x80A68AB0u);
    gptr sp = gm_frame_sp;
    R(4) = MET_DATA_BF6C;
    NV_R(30, MET_RO_3060);
    NV_R(29, R(3));
    R(3) = R(3) + 2040;
    BL(0x80A68AE4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 2108;
    R(4) = R(29) + 2044;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80A68AFCu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, MET_RO_310C);
    R(3) = R(29) + 2044;
    R(4) = R(29) + 2108;
    BL(0x80A68B0Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, MET_RO_30D8);
    R(3) = R(29) + 2108;
    BL(0x80A68B18u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, MET_RO_30D4);
    NV_R(31, 1);
    LFS(0, MET_RO_310C);
    R(3) = R(29);
    gm_set_u32(R(29) + 1916, R(31));
    R(4) = R(29) + 172;
    STFS(R(29) + AC_SPEED_X, 1);
    STFS(R(29) + AC_SPEED_Y, 0);
    STFS(R(29) + AC_SPEED_Z, 1);
    BL(0x80A68B40u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(29) + 840, R(3));
    gm_set_u32(R(29) + 864, R(31));
}

/* 0x80A68B70: vf2AC (vtable + 0x2AC) (past dEn_c's slots: the class's own) */
static void met_vf2AC(GM_CTX) {
}

/* 0x80A68B80: vf2A8 (vtable + 0x2A8) (past dEn_c's slots: the class's own) */
static void met_vf2A8(GM_CTX) {
    I2_FN(0x80A68B80u);
    int skip_80A68C8C = 0;
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 2044);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 2044;
    { ctx->lr = 0x80A68BACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80A68BB4u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80A68BBCu, hle_doSpriteMovement);
    R(3) = R(30);
    BL(0x80A68BC4u, hle_fn_80096F60);
    R(4) = gm_u32(R(30) + 628);
    R(3) = R(30) + 492;
    BL(0x80A68BD0u, checkHead__5dBc_cFUl_8006EF40);
    R(3) = R(30);
    BL(0x80A68BD8u, hle_fn_80097050);
    R(3) = R(30) + 492;
    NV_R(31, 0);
    BL(0x80A68BE4u, isFoot__5dBc_cFv_80070CB0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        NV_R(31, 1);
        LFS(0, MET_RO_30D4);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(0) = gm_u32(R(30) + 864);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (CR_BIT(ctx, 2)) skip_80A68C8C = 1;
        if (!skip_80A68C8C) {
            return;
        }
    }
    if (!skip_80A68C8C) {
        R(0) = gm_u8(R(30) + 840);
        R(3) = D_8042C1A4;
        R(4) = (uint32_t)gm_s16(R(30) + AC_ANGLE_Y);
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(3) = (uint32_t)gm_s16(R(3) + R(0));
        cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(3));
        if (CR_BIT(ctx, 1)) {
            R(0) = R(4) - 3072;
            gm_set_u16(R(30) + AC_ANGLE_Y, R(0));
            R(0) = (uint32_t)(int16_t)R(0);
            cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(3));
            if (CR_BIT(ctx, 1)) {
                return;
            }
            R(0) = 2;
            gm_set_u16(R(30) + AC_ANGLE_Y, R(3));
            gm_set_u32(R(30) + 864, R(0));
            return;
        }
        if (CR_BIT(ctx, 0)) {
            R(0) = R(4) + 3072;
            gm_set_u16(R(30) + AC_ANGLE_Y, R(0));
            R(0) = (uint32_t)(int16_t)R(0);
            cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(3));
            if (CR_BIT(ctx, 0)) {
                return;
            }
            R(0) = 2;
            gm_set_u16(R(30) + AC_ANGLE_Y, R(3));
            gm_set_u32(R(30) + 864, R(0));
            return;
        }
        R(0) = 2;
        gm_set_u32(R(30) + 864, R(0));
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = MET_BSS_8B10;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A68CB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A68CD0: vf2BC (vtable + 0x2BC) (past dEn_c's slots: the class's own) */
static void met_vf2BC(GM_CTX) {
    I2_FN(0x80A68CD0u);
    gptr sp = gm_frame_sp;
    R(4) = MET_DATA_BF6C;
    NV_R(30, R(3));
    R(3) = R(3) + 2040;
    BL(0x80A68CF8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 2108;
    R(4) = R(30) + 2044;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80A68D10u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80AD0000u);
    R(3) = R(30) + 2108;
    LFS(1, MET_RO_30D8);
    BL(0x80A68D20u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, MET_RO_30D8);
    R(3) = R(30) + 2044;
    R(4) = R(30) + 2108;
    BL(0x80A68D30u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(30);
    BL(0x80A68D38u, fn_8003BC30);
}

/* 0x80A68D50: vf2C4 (vtable + 0x2C4) (past dEn_c's slots: the class's own) */
static void met_vf2C4(GM_CTX) {
    fn_8003BC70(ctx, base); return;
}

/* 0x80A68D60: vf2C0 (vtable + 0x2C0) (past dEn_c's slots: the class's own) */
static void met_vf2C0(GM_CTX) {
    I2_FN(0x80A68D60u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 2044);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 2044;
    { ctx->lr = 0x80A68D88u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A68D90u, fn_8003BC80);
}

/* 0x80A68DB0: vf2B0 (vtable + 0x2B0) (past dEn_c's slots: the class's own) */
static void met_vf2B0(GM_CTX) {
    I2_FN(0x80A68DB0u);
    gptr sp = gm_frame_sp;
    R(4) = MET_DATA_BF6C;
    NV_R(30, MET_RO_3060);
    NV_R(29, R(3));
    R(3) = R(3) + 2040;
    BL(0x80A68DE4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 2108;
    R(4) = R(29) + 2044;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80A68DFCu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, MET_RO_310C);
    R(3) = R(29) + 2044;
    R(4) = R(29) + 2108;
    BL(0x80A68E0Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, MET_RO_30D8);
    R(3) = R(29) + 2108;
    BL(0x80A68E18u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, MET_RO_30D4);
    NV_R(31, 1);
    LFS(0, MET_RO_3124);
    R(3) = R(29);
    gm_set_u32(R(29) + 1916, R(31));
    R(4) = R(29) + 172;
    STFS(R(29) + AC_SPEED_X, 1);
    STFS(R(29) + AC_SPEED_Y, 0);
    STFS(R(29) + AC_SPEED_Z, 1);
    BL(0x80A68E40u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(29) + 840, R(3));
    gm_set_u32(R(29) + 864, R(31));
}

/* 0x80A68E70: vf2B8 (vtable + 0x2B8) (past dEn_c's slots: the class's own) */
static void met_vf2B8(GM_CTX) {
}

/* 0x80A68E80: vf2B4 (vtable + 0x2B4) (past dEn_c's slots: the class's own) */
static void met_vf2B4(GM_CTX) {
    I2_FN(0x80A68E80u);
    int skip_80A68F64 = 0;
    int skip_80A68F68 = 0;
    int skip_80A68FB0 = 0;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 2044);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 2044;
    { ctx->lr = 0x80A68EACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A68EB4u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A68EBCu, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x80A68EC4u, hle_fn_80096F60);
    R(4) = gm_u32(R(31) + 628);
    R(3) = R(31) + 492;
    BL(0x80A68ED0u, checkHead__5dBc_cFUl_8006EF40);
    R(3) = R(31);
    BL(0x80A68ED8u, hle_fn_80097050);
    R(3) = R(31) + 492;
    NV_R(30, 0);
    BL(0x80A68EE4u, isFoot__5dBc_cFv_80070CB0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        NV_R(30, 1);
        LFS(0, MET_RO_30D4);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(0) = gm_u8(R(31) + 840);
    R(3) = D_8042C1A4;
    R(4) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Y);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(5) = 0;
    R(3) = (uint32_t)gm_s16(R(3) + R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(3));
    if (!CR_BIT(ctx, 1)) {
        if (!CR_BIT(ctx, 0)) skip_80A68F64 = 1;
        if (!skip_80A68F64) {
            R(0) = R(4) + 1024;
            gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
            R(0) = (uint32_t)(int16_t)R(0);
            cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(3));
            if (CR_BIT(ctx, 0)) skip_80A68F68 = 1;
            if (!skip_80A68F68) {
                gm_set_u16(R(31) + AC_ANGLE_Y, R(3));
                R(5) = 1;
                skip_80A68F68 = 1;
            }
        }
    }
    if (!skip_80A68F64 && !skip_80A68F68) {
        R(0) = R(4) - 1024;
        gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
        R(0) = (uint32_t)(int16_t)R(0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(3));
        if (CR_BIT(ctx, 1)) skip_80A68F68 = 1;
        if (!skip_80A68F68) {
            gm_set_u16(R(31) + AC_ANGLE_Y, R(3));
            R(5) = 1;
            skip_80A68F68 = 1;
        }
    }
    if (!skip_80A68F68) {
        R(5) = 1;
    }
    R(0) = gm_u32(R(31) + 864);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (CR_BIT(ctx, 2)) skip_80A68FB0 = 1;
        if (!skip_80A68FB0) {
            return;
        }
    }
    if (!skip_80A68FB0) {
        R(3) = (uint32_t)gm_s16(R(31) + AC_ANGLE_X);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(0) = R(3) + 3072;
        gm_set_u16(R(31) + AC_ANGLE_X, R(0));
        if (!CR_BIT(ctx, 0)) {
            return;
        }
        R(0) = (uint32_t)(int16_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 0)) {
            return;
        }
        R(3) = 0;
        R(0) = 2;
        gm_set_u16(R(31) + AC_ANGLE_X, R(3));
        gm_set_u32(R(31) + 864, R(0));
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u8(R(31) + 1988, R(0));
            R(4) = 0x80B20000u;
            R(3) = R(31);
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = MET_BSS_8B10;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A68FE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A69000: vf25C (vtable + 0x25C) (dEn_c's slot: _vf25C) */
static void met_vf25C(GM_CTX) {
    fn_80039590(ctx, base); return;
}

/* 0x80A69010: vf2FC (vtable + 0x2FC) (past dEn_c's slots: the class's own) */
static void met_vf2FC(GM_CTX) {
    R(3) = 0;
}

/* 0x80A69020: vf2F8 (vtable + 0x2F8) (past dEn_c's slots: the class's own) */
static void met_vf2F8(GM_CTX) {
}

/* 0x80A69030: vf2F4 (vtable + 0x2F4) (past dEn_c's slots: the class's own) */
static void met_vf2F4(GM_CTX) {
}

/* 0x80A69040: vf2F0 (vtable + 0x2F0) (past dEn_c's slots: the class's own) */
static void met_vf2F0(GM_CTX) {
    R(3) = 1;
}

/* 0x80A69050: vf2EC (vtable + 0x2EC) (past dEn_c's slots: the class's own) */
static void met_vf2EC(GM_CTX) {
    R(3) = 0x80B00000u;
    R(5) = R(4);
    R(3) = MET_DATA_C514;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    createEffect_change__3dEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8008F9F0(ctx, base); return;
}

/* 0x80A69070: vf2DC (vtable + 0x2DC) (past dEn_c's slots: the class's own) */
static void met_vf2DC(GM_CTX) {
    R(3) = 0;
}

/* 0x80A69080: vf2D8 (vtable + 0x2D8) (past dEn_c's slots: the class's own) */
static void met_vf2D8(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 724);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A69090: vf2D4 (vtable + 0x2D4) (past dEn_c's slots: the class's own) */
static void met_vf2D4(GM_CTX) {
    R(3) = 0;
}

/* 0x80A690A0: vf74 (vtable + 0x74) (dEn_c's slot: _vf74) */
static void met_vf74(GM_CTX) {
    I2_FN(0x80A690A0u);
    { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A690BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_803539E4;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A690D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80A69100: vf224 (vtable + 0x224) (dEn_c's slot: _vf224) */
static void met_vf224(GM_CTX) {
}

/* 0x80A69110: vf2E0 (vtable + 0x2E0) (past dEn_c's slots: the class's own) */
static void met_vf2E0(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = MET_BSS_8B10;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A69130: vf5C (vtable + 0x5C) (dEn_c's slot: _vf5C) */
static void met_vf5C(GM_CTX) {
    hle_fn_3_C5010(ctx, base); return;
}

/* 0x80A69140: hitCallback_Fire (vtable + 0x130) */
static void met_hitCallback_Fire(GM_CTX) {
    I2_FN(0x80A69140u);
    BL(0x80A69150u, fn_80097E50);
    R(3) = 1;
}

/* 0x80A69170: dtor (vtable + 0x48) */
static void met_dtor(GM_CTX) {
    I2_FN(0x80A69170u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x83Cu; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A691A4u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 2044;
        R(4) = -1;
        BL(0x80A691B0u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 2012;
        R(4) = -1;
        BL(0x80A691BCu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80A691C8u, fn_80038080);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A691D8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80A69200: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, met_static_init_69200: static initialiser of daEnMet_c: its state objects Walk 0x80B18B10, Upmet_Walk 0x80B18B50, Turn 0x80B18B90, Upmet_Turn 0x80B18BD0, and the virtual states Slide 0x80B18C0C, Wakeup 0x80B18C4C, WakeupTurn 0x80B18C8C, WakeupReverse 0x80B18CCC on DOL states (fn_3_C6BA0..fn_3_C6B70), each named (0x80AFC3C0..) and registered for destruction) */
static void met_staticInit(GM_CTX) {
    I2_FN(0x80A69200u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B00000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, MET_PROFILE);
    R(3) = MET_PTMF;
    NV_R(25, gm_u32(MET_PTMF));
    R(6) = MET_PTMF + 12;
    R(5) = MET_PTMF + 24;
    R(12) = gm_u32(MET_PTMF + 4);
    NV_R(28, MET_BSS_8B00);
    R(11) = gm_u32(MET_PTMF + 8);
    R(4) = MET_STR_WALK;
    R(10) = gm_u32(MET_PTMF + 12);
    R(3) = MET_BSS_8B10;
    R(9) = gm_u32(MET_PTMF + 16);
    R(8) = gm_u32(MET_PTMF + 20);
    R(7) = gm_u32(MET_PTMF + 24);
    R(6) = gm_u32(MET_PTMF + 28);
    R(0) = gm_u32(MET_PTMF + 32);
    gm_set_u32(sp + 260, R(25));
    gm_set_u32(sp + 264, R(12));
    gm_set_u32(sp + 268, R(11));
    gm_set_u32(sp + 272, R(10));
    gm_set_u32(sp + 276, R(9));
    gm_set_u32(sp + 280, R(8));
    gm_set_u32(sp + 284, R(7));
    gm_set_u32(sp + 288, R(6));
    gm_set_u32(sp + 292, R(0));
    BL(0x80A69284u, hle___ct__12dStateBase_cFPCc);
    NV_R(31, 0x80B00000u);
    R(3) = MET_BSS_8B10;
    NV_R(25, gm_u32(sp + 284));
    NV_R(31, MET_DATA_C4E0);
    R(12) = gm_u32(sp + 288);
    NV_R(30, 0x80A70000u);
    R(11) = gm_u32(sp + 292);
    R(4) = D_80A69880;
    R(10) = gm_u32(sp + 272);
    R(5) = MET_BSS_8B00;
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
    gm_set_u32(MET_BSS_8B10, R(31));
    gm_set_u32(MET_BSS_8B1C, R(25));
    gm_set_u32(MET_BSS_8B20, R(12));
    gm_set_u32(MET_BSS_8B24, R(11));
    gm_set_u32(MET_BSS_8B28, R(10));
    gm_set_u32(MET_BSS_8B2C, R(9));
    gm_set_u32(MET_BSS_8B30, R(8));
    gm_set_u32(MET_BSS_8B34, R(7));
    gm_set_u32(MET_BSS_8B38, R(6));
    gm_set_u32(MET_BSS_8B3C, R(0));
    BL(0x80A692ECu, __register_global_object_809A2E40);
    R(3) = MET_PTMF + 36;
    R(6) = MET_PTMF + 48;
    R(5) = MET_PTMF + 60;
    NV_R(25, gm_u32(MET_PTMF + 36));
    R(12) = gm_u32(MET_PTMF + 40);
    R(4) = MET_STR_UPMET_WALK;
    R(11) = gm_u32(MET_PTMF + 44);
    R(3) = MET_BSS_8B50;
    R(10) = gm_u32(MET_PTMF + 48);
    R(9) = gm_u32(MET_PTMF + 52);
    R(8) = gm_u32(MET_PTMF + 56);
    R(7) = gm_u32(MET_PTMF + 60);
    R(6) = gm_u32(MET_PTMF + 64);
    R(0) = gm_u32(MET_PTMF + 68);
    gm_set_u32(sp + 224, R(25));
    gm_set_u32(sp + 228, R(12));
    gm_set_u32(sp + 232, R(11));
    gm_set_u32(sp + 236, R(10));
    gm_set_u32(sp + 240, R(9));
    gm_set_u32(sp + 244, R(8));
    gm_set_u32(sp + 248, R(7));
    gm_set_u32(sp + 252, R(6));
    gm_set_u32(sp + 256, R(0));
    BL(0x80A6934Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = MET_BSS_8B50;
    NV_R(25, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = D_80A69880;
    R(11) = gm_u32(sp + 256);
    R(5) = MET_BSS_8B40;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(MET_BSS_8B50, R(31));
    gm_set_u32(MET_BSS_8B5C, R(25));
    gm_set_u32(MET_BSS_8B60, R(12));
    gm_set_u32(MET_BSS_8B64, R(11));
    gm_set_u32(MET_BSS_8B68, R(10));
    gm_set_u32(MET_BSS_8B6C, R(9));
    gm_set_u32(MET_BSS_8B70, R(8));
    gm_set_u32(MET_BSS_8B74, R(7));
    gm_set_u32(MET_BSS_8B78, R(6));
    gm_set_u32(MET_BSS_8B7C, R(0));
    BL(0x80A693A8u, __register_global_object_809A2E40);
    R(3) = MET_PTMF + 72;
    R(6) = MET_PTMF + 84;
    R(5) = MET_PTMF + 96;
    NV_R(25, gm_u32(MET_PTMF + 72));
    R(12) = gm_u32(MET_PTMF + 76);
    R(4) = MET_STR_TURN;
    R(11) = gm_u32(MET_PTMF + 80);
    R(3) = MET_BSS_8B90;
    R(10) = gm_u32(MET_PTMF + 84);
    R(9) = gm_u32(MET_PTMF + 88);
    R(8) = gm_u32(MET_PTMF + 92);
    R(7) = gm_u32(MET_PTMF + 96);
    R(6) = gm_u32(MET_PTMF + 100);
    R(0) = gm_u32(MET_PTMF + 104);
    gm_set_u32(sp + 188, R(25));
    gm_set_u32(sp + 192, R(12));
    gm_set_u32(sp + 196, R(11));
    gm_set_u32(sp + 200, R(10));
    gm_set_u32(sp + 204, R(9));
    gm_set_u32(sp + 208, R(8));
    gm_set_u32(sp + 212, R(7));
    gm_set_u32(sp + 216, R(6));
    gm_set_u32(sp + 220, R(0));
    BL(0x80A69408u, hle___ct__12dStateBase_cFPCc);
    R(3) = MET_BSS_8B90;
    NV_R(25, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = D_80A69880;
    R(11) = gm_u32(sp + 220);
    R(5) = MET_BSS_8B80;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(MET_BSS_8B90, R(31));
    gm_set_u32(MET_BSS_8B9C, R(25));
    gm_set_u32(MET_BSS_8BA0, R(12));
    gm_set_u32(MET_BSS_8BA4, R(11));
    gm_set_u32(MET_BSS_8BA8, R(10));
    gm_set_u32(MET_BSS_8BAC, R(9));
    gm_set_u32(MET_BSS_8BB0, R(8));
    gm_set_u32(MET_BSS_8BB4, R(7));
    gm_set_u32(MET_BSS_8BB8, R(6));
    gm_set_u32(MET_BSS_8BBC, R(0));
    BL(0x80A69464u, __register_global_object_809A2E40);
    R(3) = MET_PTMF + 108;
    R(6) = MET_PTMF + 120;
    R(5) = MET_PTMF + 132;
    NV_R(25, gm_u32(MET_PTMF + 108));
    R(12) = gm_u32(MET_PTMF + 112);
    R(4) = MET_STR_UPMET_TURN;
    R(11) = gm_u32(MET_PTMF + 116);
    R(3) = MET_BSS_8BD0;
    R(10) = gm_u32(MET_PTMF + 120);
    R(9) = gm_u32(MET_PTMF + 124);
    R(8) = gm_u32(MET_PTMF + 128);
    R(7) = gm_u32(MET_PTMF + 132);
    R(6) = gm_u32(MET_PTMF + 136);
    R(0) = gm_u32(MET_PTMF + 140);
    gm_set_u32(sp + 152, R(25));
    gm_set_u32(sp + 156, R(12));
    gm_set_u32(sp + 160, R(11));
    gm_set_u32(sp + 164, R(10));
    gm_set_u32(sp + 168, R(9));
    gm_set_u32(sp + 172, R(8));
    gm_set_u32(sp + 176, R(7));
    gm_set_u32(sp + 180, R(6));
    gm_set_u32(sp + 184, R(0));
    BL(0x80A694C4u, hle___ct__12dStateBase_cFPCc);
    R(3) = MET_BSS_8BD0;
    NV_R(25, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = D_80A69880;
    R(11) = gm_u32(sp + 184);
    R(5) = MET_BSS_8BC0;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(MET_BSS_8BD0, R(31));
    gm_set_u32(MET_BSS_8BDC, R(25));
    gm_set_u32(MET_BSS_8BE0, R(12));
    gm_set_u32(MET_BSS_8BE4, R(11));
    gm_set_u32(MET_BSS_8BE8, R(10));
    gm_set_u32(MET_BSS_8BEC, R(9));
    gm_set_u32(MET_BSS_8BF0, R(8));
    gm_set_u32(MET_BSS_8BF4, R(7));
    gm_set_u32(MET_BSS_8BF8, R(6));
    gm_set_u32(MET_BSS_8BFC, R(0));
    BL(0x80A69520u, __register_global_object_809A2E40);
    R(5) = MET_DATA_C330;
    R(4) = MET_DATA_C33C;
    R(3) = MET_DATA_C348;
    R(11) = gm_u32(MET_DATA_C330);
    R(10) = gm_u32(MET_DATA_C334);
    NV_R(25, MET_STR_SLIDE);
    R(9) = gm_u32(MET_DATA_C338);
    R(8) = gm_u32(MET_DATA_C33C);
    R(7) = gm_u32(MET_DATA_C340);
    R(6) = gm_u32(MET_DATA_C344);
    R(5) = gm_u32(MET_DATA_C348);
    R(4) = gm_u32(MET_DATA_C34C);
    R(0) = gm_u32(MET_DATA_C350);
    gm_set_u32(sp + 116, R(11));
    gm_set_u32(sp + 120, R(10));
    gm_set_u32(sp + 124, R(9));
    gm_set_u32(sp + 128, R(8));
    gm_set_u32(sp + 132, R(7));
    gm_set_u32(sp + 136, R(6));
    gm_set_u32(sp + 140, R(5));
    gm_set_u32(sp + 144, R(4));
    gm_set_u32(sp + 148, R(0));
    BL(0x80A6957Cu, hle_fn_3_C6BA0);
    NV_R(26, R(3));
    R(4) = R(25);
    R(3) = MET_BSS_8C0C;
    BL(0x80A6958Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = MET_BSS_8C0C;
    NV_R(25, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    NV_R(30, 0x80B00000u);
    R(11) = gm_u32(sp + 148);
    NV_R(30, MET_DATA_C4AC);
    R(10) = gm_u32(sp + 128);
    NV_R(31, 0x80A70000u);
    R(9) = gm_u32(sp + 132);
    R(4) = D_80A698E0;
    R(8) = gm_u32(sp + 136);
    R(5) = MET_BSS_8C00;
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(MET_BSS_8C18, R(25));
    gm_set_u32(MET_BSS_8C1C, R(12));
    gm_set_u32(MET_BSS_8C20, R(11));
    gm_set_u32(MET_BSS_8C24, R(10));
    gm_set_u32(MET_BSS_8C28, R(9));
    gm_set_u32(MET_BSS_8C2C, R(8));
    gm_set_u32(MET_BSS_8C30, R(7));
    gm_set_u32(MET_BSS_8C34, R(6));
    gm_set_u32(MET_BSS_8C38, R(0));
    gm_set_u32(MET_BSS_8C0C, R(30));
    gm_set_u32(MET_BSS_8C3C, R(26));
    BL(0x80A695F8u, __register_global_object_809A2E40);
    R(5) = MET_DATA_C354;
    R(4) = MET_DATA_C360;
    R(3) = MET_DATA_C36C;
    R(11) = gm_u32(MET_DATA_C354);
    R(10) = gm_u32(MET_DATA_C358);
    NV_R(27, MET_STR_WAKEUP);
    R(9) = gm_u32(MET_DATA_C35C);
    R(8) = gm_u32(MET_DATA_C360);
    R(7) = gm_u32(MET_DATA_C364);
    R(6) = gm_u32(MET_DATA_C368);
    R(5) = gm_u32(MET_DATA_C36C);
    R(4) = gm_u32(MET_DATA_C370);
    R(0) = gm_u32(MET_DATA_C374);
    gm_set_u32(sp + 80, R(11));
    gm_set_u32(sp + 84, R(10));
    gm_set_u32(sp + 88, R(9));
    gm_set_u32(sp + 92, R(8));
    gm_set_u32(sp + 96, R(7));
    gm_set_u32(sp + 100, R(6));
    gm_set_u32(sp + 104, R(5));
    gm_set_u32(sp + 108, R(4));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A69654u, hle_fn_3_C6B90);
    NV_R(25, R(3));
    R(4) = R(27);
    R(3) = MET_BSS_8C4C;
    BL(0x80A69664u, hle___ct__12dStateBase_cFPCc);
    R(3) = MET_BSS_8C4C;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = D_80A698E0;
    R(11) = gm_u32(sp + 112);
    R(5) = MET_BSS_8C40;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(MET_BSS_8C58, R(26));
    gm_set_u32(MET_BSS_8C5C, R(12));
    gm_set_u32(MET_BSS_8C60, R(11));
    gm_set_u32(MET_BSS_8C64, R(10));
    gm_set_u32(MET_BSS_8C68, R(9));
    gm_set_u32(MET_BSS_8C6C, R(8));
    gm_set_u32(MET_BSS_8C70, R(7));
    gm_set_u32(MET_BSS_8C74, R(6));
    gm_set_u32(MET_BSS_8C78, R(0));
    gm_set_u32(MET_BSS_8C4C, R(30));
    gm_set_u32(MET_BSS_8C7C, R(25));
    BL(0x80A696C4u, __register_global_object_809A2E40);
    R(5) = MET_DATA_C378;
    R(4) = MET_DATA_C384;
    R(3) = MET_DATA_C390;
    R(11) = gm_u32(MET_DATA_C378);
    R(10) = gm_u32(MET_DATA_C37C);
    NV_R(27, MET_STR_WAKEUPTURN);
    R(9) = gm_u32(MET_DATA_C380);
    R(8) = gm_u32(MET_DATA_C384);
    R(7) = gm_u32(MET_DATA_C388);
    R(6) = gm_u32(MET_DATA_C38C);
    R(5) = gm_u32(MET_DATA_C390);
    R(4) = gm_u32(MET_DATA_C394);
    R(0) = gm_u32(MET_DATA_C398);
    gm_set_u32(sp + 44, R(11));
    gm_set_u32(sp + 48, R(10));
    gm_set_u32(sp + 52, R(9));
    gm_set_u32(sp + 56, R(8));
    gm_set_u32(sp + 60, R(7));
    gm_set_u32(sp + 64, R(6));
    gm_set_u32(sp + 68, R(5));
    gm_set_u32(sp + 72, R(4));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A69720u, hle_fn_3_C6B80);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = MET_BSS_8C8C;
    BL(0x80A69730u, hle___ct__12dStateBase_cFPCc);
    R(3) = MET_BSS_8C8C;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80A698E0;
    R(11) = gm_u32(sp + 76);
    R(5) = MET_BSS_8C80;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(MET_BSS_8C98, R(27));
    gm_set_u32(MET_BSS_8C9C, R(12));
    gm_set_u32(MET_BSS_8CA0, R(11));
    gm_set_u32(MET_BSS_8CA4, R(10));
    gm_set_u32(MET_BSS_8CA8, R(9));
    gm_set_u32(MET_BSS_8CAC, R(8));
    gm_set_u32(MET_BSS_8CB0, R(7));
    gm_set_u32(MET_BSS_8CB4, R(6));
    gm_set_u32(MET_BSS_8CB8, R(0));
    gm_set_u32(MET_BSS_8C8C, R(30));
    gm_set_u32(MET_BSS_8CBC, R(26));
    BL(0x80A69790u, __register_global_object_809A2E40);
    R(5) = MET_DATA_C39C;
    R(4) = MET_DATA_C3A8;
    R(3) = MET_DATA_C3B4;
    R(11) = gm_u32(MET_DATA_C39C);
    R(10) = gm_u32(MET_DATA_C3A0);
    NV_R(27, MET_STR_WAKEUPREVERSE);
    R(9) = gm_u32(MET_DATA_C3A4);
    R(8) = gm_u32(MET_DATA_C3A8);
    R(7) = gm_u32(MET_DATA_C3AC);
    R(6) = gm_u32(MET_DATA_C3B0);
    R(5) = gm_u32(MET_DATA_C3B4);
    R(4) = gm_u32(MET_DATA_C3B8);
    R(0) = gm_u32(MET_DATA_C3BC);
    gm_set_u32(sp + 8, R(11));
    gm_set_u32(sp + 12, R(10));
    gm_set_u32(sp + 16, R(9));
    gm_set_u32(sp + 20, R(8));
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    gm_set_u32(sp + 36, R(4));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A697ECu, hle_fn_3_C6B70);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = MET_BSS_8CCC;
    BL(0x80A697FCu, hle___ct__12dStateBase_cFPCc);
    R(3) = MET_BSS_8CCC;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = D_80A698E0;
    R(11) = gm_u32(sp + 40);
    R(5) = MET_BSS_8CC0;
    R(10) = gm_u32(sp + 20);
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(MET_BSS_8CD8, R(27));
    gm_set_u32(MET_BSS_8CDC, R(12));
    gm_set_u32(MET_BSS_8CE0, R(11));
    gm_set_u32(MET_BSS_8CE4, R(10));
    gm_set_u32(MET_BSS_8CE8, R(9));
    gm_set_u32(MET_BSS_8CEC, R(8));
    gm_set_u32(MET_BSS_8CF0, R(7));
    gm_set_u32(MET_BSS_8CF4, R(6));
    gm_set_u32(MET_BSS_8CF8, R(0));
    gm_set_u32(MET_BSS_8CCC, R(30));
    gm_set_u32(MET_BSS_8CFC, R(29));
    BL(0x80A6985Cu, __register_global_object_809A2E40);
    R(11) = sp + 336;
}

/* 0x80A69940: a state's base StateID (sFStateVirtualID_c: returns lbl_80353AE4, 0x80353AE4) - (gm_en_enemies.c, met_base_state_wakeupreverse_69940: returns the DOL state 0x80353AE4, the base of daEnMet_c's StateID_WakeupReverse) */
static void met_superID_WakeupReverse(GM_CTX) {
    R(3) = D_80353AE4;
}

/* 0x80A69950: a state's base StateID (sFStateVirtualID_c: returns lbl_80353B24, 0x80353B24) - (gm_en_enemies.c, met_base_state_wakeupturn_69950: returns the DOL state 0x80353B24, the base of daEnMet_c's StateID_WakeupTurn) */
static void met_superID_WakeupTurn(GM_CTX) {
    R(3) = D_80353B24;
}

/* 0x80A69960: a state's base StateID (sFStateVirtualID_c: returns lbl_80353AA4, 0x80353AA4) - (gm_en_enemies.c, met_base_state_wakeup_69960: returns the DOL state 0x80353AA4, the base of daEnMet_c's StateID_Wakeup) */
static void met_superID_Wakeup(GM_CTX) {
    R(3) = D_80353AA4;
}

/* 0x80A69970: a state's base StateID (sFStateVirtualID_c: returns lbl_80353A64, 0x80353A64) - (gm_en_enemies.c, met_base_state_slide_69970: returns the DOL state 0x80353A64, the base of daEnMet_c's StateID_Slide) */
static void met_superID_Slide(GM_CTX) {
    R(3) = D_80353A64;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void en12_test_hook(GM_CTX);   /* (below: RT_TEST_EN12, RT_GM_SELFTEST=en12) */
GM_HLE_INT (fn_3_B82D0, A(0), LBU_SIZE) { lbu_build(GM_PASS); }
GM_HLE_INT (fn_3_B8340, A(0), LBU_SIZE) { lbu_create(GM_PASS); }
GM_HLE_VOID(fn_3_B84E0, A(0), LBU_SIZE) { lbu_fB2B0(GM_PASS); }
GM_HLE_INT (fn_3_B8590, A(0), LBU_SIZE) { lbu_execute(GM_PASS); }
GM_HLE_INT (fn_3_B8650, A(0), LBU_SIZE) { lbu_draw(GM_PASS); }
GM_HLE_INT (fn_3_B8750, A(0), LBU_SIZE) { lbu_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_B87B0, A(0), LBU_SIZE) { lbu_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_B87C0, A(0), LBU_SIZE) { lbu_dtor(GM_PASS); }
GM_HLE_INT (fn_3_B8850, A(0), LHB_SIZE) { lhb_build(GM_PASS); }
GM_HLE_VOID(fn_3_B8970, A(0), LHB_SIZE) { lhb_fB740(GM_PASS); }
GM_HLE_VOID(fn_3_B8A30, A(0), LHB_SIZE) { lhb_vf2D4(GM_PASS); }
GM_HLE_VOID(fn_3_B8AE0, A(0), LHB_SIZE) { lhb_vf2D0(GM_PASS); }
GM_HLE_VOID(fn_3_B8B10, A(0), LHB_SIZE) { lhb_vf300(GM_PASS); }
GM_HLE_VOID(fn_3_B8B40, A(0), LHB_SIZE) { lhb_vf2F4(GM_PASS); }
GM_HLE_VOID(fn_3_B8B90, A(0), LHB_SIZE) { lhb_vf2E4(GM_PASS); }
GM_HLE_VOID(fn_3_B8BD0, A(0), LHB_SIZE) { lhb_vf2F8(GM_PASS); }
GM_HLE_VOID(fn_3_B8C60, A(0), LHB_SIZE) { lhb_fBA30(GM_PASS); }
GM_HLE_VOID(fn_3_B8CA0, A(0), LHB_SIZE) { lhb_vf2E8(GM_PASS); }
GM_HLE_VOID(fn_3_B8D40, A(0), LHB_SIZE) { lhb_fBB10(GM_PASS); }
GM_HLE_VOID(fn_3_B8DB0, A(0), LHB_SIZE) { lhb_eatIn(GM_PASS); }
GM_HLE_VOID(fn_3_B8E00, A(0), LHB_SIZE) { lhb_vf2F0(GM_PASS); }
GM_HLE_VOID(fn_3_B8E50, A(0), LHB_SIZE) { lhb_fBC20(GM_PASS); }
GM_HLE_VOID(fn_3_B8EA0, A(0), LHB_SIZE) { lhb_vf2EC(GM_PASS); }
GM_HLE_VOID(fn_3_B8EF0, A(0), LHB_SIZE) { lhb_fBCC0(GM_PASS); }
GM_HLE_VOID(fn_3_B8F40, A(0), LHB_SIZE) { lhb_initializeState_JumpSt(GM_PASS); }
GM_HLE_VOID(fn_3_B8FD0, A(0), LHB_SIZE) { lhb_finalizeState_JumpSt(GM_PASS); }
GM_HLE_VOID(fn_3_B8FE0, A(0), LHB_SIZE) { lhb_executeState_JumpSt(GM_PASS); }
GM_HLE_VOID(fn_3_B90F0, A(0), LHB_SIZE) { lhb_initializeState_Jump(GM_PASS); }
GM_HLE_VOID(fn_3_B9170, A(0), LHB_SIZE) { lhb_finalizeState_Jump(GM_PASS); }
GM_HLE_VOID(fn_3_B9180, A(0), LHB_SIZE) { lhb_executeState_Jump(GM_PASS); }
GM_HLE_VOID(fn_3_B9290, A(0), LHB_SIZE) { lhb_initializeState_JumpEd(GM_PASS); }
GM_HLE_VOID(fn_3_B9320, A(0), LHB_SIZE) { lhb_finalizeState_JumpEd(GM_PASS); }
GM_HLE_VOID(fn_3_B9330, A(0), LHB_SIZE) { lhb_executeState_JumpEd(GM_PASS); }
GM_HLE_VOID(fn_3_B93E0, A(0), LHB_SIZE) { lhb_vf2CC(GM_PASS); }
GM_HLE_VOID(fn_3_B93F0, A(0), LHB_SIZE) { lhb_vf2FC(GM_PASS); }
GM_HLE_VOID(fn_3_B9410, A(0), LHB_SIZE) { lhb_vf314(GM_PASS); }
GM_HLE_VOID(fn_3_B9420, A(0), LHB_SIZE) { lhb_vf304(GM_PASS); }
GM_HLE_VOID(fn_3_B9430, A(0), LHB_SIZE) { lhb_vf2E0(GM_PASS); }
GM_HLE_VOID(fn_3_B9450, A(0), LHB_SIZE) { lhb_vf2DC(GM_PASS); }
GM_HLE_VOID(fn_3_B9460, A(0), LHB_SIZE) { lhb_vf2D8(GM_PASS); }
GM_HLE_INT (fn_3_B9470, A(0), LHB_SIZE) { lhb_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_B9540, LHB_SID_BASE, LHB_SID_LEN) { lhb_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_B9940, A(0), LRT_SIZE) { lrt_build(GM_PASS); }
GM_HLE_INT (fn_3_B9A00, A(0), LRT_SIZE) { lrt_create(GM_PASS); }
GM_HLE_VOID(fn_3_B9B20, A(0), LRT_SIZE) { lrt_fC8F0(GM_PASS); }
GM_HLE_INT (fn_3_B9C90, A(0), LRT_SIZE) { lrt_execute(GM_PASS); }
GM_HLE_INT (fn_3_B9E20, A(0), LRT_SIZE) { lrt_draw(GM_PASS); }
GM_HLE_INT (fn_3_B9EC0, A(0), LRT_SIZE) { lrt_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_B9EF0, A(0), LRT_SIZE) { lrt_fCCC0(GM_PASS); }
GM_HLE_VOID(fn_3_B9F90, A(0), LRT_SIZE) { lrt_fCD60(GM_PASS); }
GM_HLE_INT (fn_3_BA0D0, A(0), LRT_SIZE) { lrt_dtor(GM_PASS); }
GM_HLE_INT (fn_3_BA170, A(0), LRH_SIZE) { lrh_build(GM_PASS); }
GM_HLE_VOID(fn_3_BA1A0, A(0), LRH_SIZE) { lrh_fCF70(GM_PASS); }
GM_HLE_INT (fn_3_BA2D0, A(0), LRH_SIZE) { lrh_c1_vf8(GM_PASS); }
GM_HLE_INT (fn_3_BA360, A(0), LRH_SIZE) { lrh_c2_vf8(GM_PASS); }
GM_HLE_INT (fn_3_BA3F0, A(0), LRH_SIZE) { lrh_c3_vf8(GM_PASS); }
GM_HLE_VOID(fn_3_BA460, A(0), LRH_SIZE) { lrh_fD230(GM_PASS); }
GM_HLE_VOID(fn_3_BA4C0, A(0), LRH_SIZE) { lrh_fD290(GM_PASS); }
GM_HLE_VOID(fn_3_BA500, A(0), LRH_SIZE) { lrh_fD2D0(GM_PASS); }
GM_HLE_INT (fn_3_BA540, A(0), LRH_SIZE) { lrh_create(GM_PASS); }
GM_HLE_VOID(fn_3_BA640, A(0), LRH_SIZE) { lrh_changeState(GM_PASS); }
GM_HLE_INT (fn_3_BA650, A(0), LRH_SIZE) { lrh_c1_vf18(GM_PASS); }
GM_HLE_INT (fn_3_BA670, A(0), LRH_SIZE) { lrh_execute(GM_PASS); }
GM_HLE_VOID(fn_3_BA6A0, A(0), LRH_SIZE) { lrh_c1_vf10(GM_PASS); }
GM_HLE_INT (fn_3_BA6C0, A(0), LRH_SIZE) { lrh_doDelete(GM_PASS); }
GM_HLE_INT (fn_3_BA6F0, A(0), LRH_SIZE) { lrh_draw(GM_PASS); }
GM_HLE_VOID(fn_3_BA7B0, A(0), LRH_SIZE) { lrh_fD580(GM_PASS); }
GM_HLE_VOID(fn_3_BA860, A(0), LRH_SIZE) { lrh_fD630(GM_PASS); }
GM_HLE_VOID(fn_3_BA900, A(0), LRH_SIZE) { lrh_fD6D0(GM_PASS); }
GM_HLE_VOID(fn_3_BA990, A(0), LRH_SIZE) { lrh_initializeState_CreateWait(GM_PASS); }
GM_HLE_VOID(fn_3_BA9D0, A(0), LRH_SIZE) { lrh_finalizeState_CreateWait(GM_PASS); }
GM_HLE_VOID(fn_3_BA9E0, A(0), LRH_SIZE) { lrh_executeState_CreateWait(GM_PASS); }
GM_HLE_VOID(fn_3_BAA40, A(0), LRH_SIZE) { lrh_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_BAA50, A(0), LRH_SIZE) { lrh_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_BAA60, A(0), LRH_SIZE) { lrh_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_BAB50, A(0), LRH_SIZE) { lrh_fD920(GM_PASS); }
GM_HLE_INT (fn_3_BAC70, A(0), LRH_SIZE) { lrh_dtor(GM_PASS); }
GM_HLE_INT (fn_3_BAD40, A(0), LRH_SIZE) { lrh_c1_vfC(GM_PASS); }
GM_HLE_INT (fn_3_BAD60, A(0), LRH_SIZE) { lrh_c1_vf14(GM_PASS); }
GM_HLE_VOID(fn_3_BADD0, A(0), LRH_SIZE) { lrh_c1_vf38(GM_PASS); }
GM_HLE_VOID(fn_3_BADF0, A(0), LRH_SIZE) { lrh_c1_vf34(GM_PASS); }
GM_HLE_VOID(fn_3_BAE50, A(0), LRH_SIZE) { lrh_c1_vf28(GM_PASS); }
GM_HLE_INT (fn_3_BAE70, A(0), LRH_SIZE) { lrh_c1_vf2C(GM_PASS); }
GM_HLE_VOID(fn_3_BAE90, A(0), LRH_SIZE) { lrh_fDC60(GM_PASS); }
GM_HLE_VOID(fn_3_BAEA0, A(0), LRH_SIZE) { lrh_fDC70(GM_PASS); }
GM_HLE_VOID(fn_3_BAF00, A(0), LRH_SIZE) { lrh_fDCD0(GM_PASS); }
GM_HLE_VOID(fn_3_BAF10, A(0), LRH_SIZE) { lrh_fDCE0(GM_PASS); }
GM_HLE_VOID(fn_3_BAF30, A(0), LRH_SIZE) { lrh_fDD00(GM_PASS); }
GM_HLE_VOID(fn_3_BAF50, A(0), LRH_SIZE) { lrh_fDD20(GM_PASS); }
GM_HLE_VOID(fn_3_BAF70, A(0), LRH_SIZE) { lrh_c1_vf1C(GM_PASS); }
GM_HLE_INT (fn_3_BAF90, A(0), LRH_SIZE) { lrh_c1_vf30(GM_PASS); }
GM_HLE_INT (fn_3_BAFB0, A(0), LRH_SIZE) { lrh_c1_vf20(GM_PASS); }
GM_HLE_INT (fn_3_BAFD0, A(0), LRH_SIZE) { lrh_c1_vf24(GM_PASS); }
GM_HLE_VOID(fn_3_BAFF0, A(0), LRH_SIZE) { lrh_c1_vf3C(GM_PASS); }
GM_HLE_INT (fn_3_BB000, A(0), LRH_SIZE) { lrh_c3_vfC(GM_PASS); }
GM_HLE_VOID(fn_3_BB010, A(0), LRH_SIZE) { lrh_c3_vf10(GM_PASS); }
GM_HLE_INT (fn_3_BB020, A(0), LRH_SIZE) { lrh_c3_vf14(GM_PASS); }
GM_HLE_INT (fn_3_BB030, A(0), LRH_SIZE) { lrh_c3_vf18(GM_PASS); }
GM_HLE_VOID(fn_3_BB040, A(0), LRH_SIZE) { lrh_c3_vf1C(GM_PASS); }
GM_HLE_INT (fn_3_BB050, A(0), LRH_SIZE) { lrh_c3_vf20(GM_PASS); }
GM_HLE_INT (fn_3_BB060, A(0), LRH_SIZE) { lrh_c3_vf24(GM_PASS); }
GM_HLE_VOID(fn_3_BB070, A(0), LRH_SIZE) { lrh_c3_vf28(GM_PASS); }
GM_HLE_INT (fn_3_BB080, A(0), LRH_SIZE) { lrh_c3_vf2C(GM_PASS); }
GM_HLE_VOID(fn_3_BB120, LRH_SID_BASE, LRH_SID_LEN) { lrh_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_BB3D0, A(0), LZT_SIZE) { lzt_build(GM_PASS); }
GM_HLE_VOID(fn_3_BB4B0, A(0), LZT_SIZE) { lzt_fE280(GM_PASS); }
GM_HLE_VOID(fn_3_BB4F0, A(0), LZT_SIZE) { lzt_fE2C0(GM_PASS); }
GM_HLE_VOID(fn_3_BB530, A(0), LZT_SIZE) { lzt_fE300(GM_PASS); }
GM_HLE_INT (fn_3_BB590, A(0), LZT_SIZE) { lzt_c2_vf8(GM_PASS); }
GM_HLE_VOID(fn_3_BB600, A(0), LZT_SIZE) { lzt_fE3D0(GM_PASS); }
GM_HLE_VOID(fn_3_BB680, A(0), LZT_SIZE) { lzt_fE450(GM_PASS); }
GM_HLE_VOID(fn_3_BB690, A(0), LZT_SIZE) { lzt_fE460(GM_PASS); }
GM_HLE_VOID(fn_3_BB6E0, A(0), LZT_SIZE) { lzt_fE4B0(GM_PASS); }
GM_HLE_VOID(fn_3_BB790, A(0), LZT_SIZE) { lzt_fE560(GM_PASS); }
GM_HLE_VOID(fn_3_BB7C0, A(0), LZT_SIZE) { lzt_fE590(GM_PASS); }
GM_HLE_VOID(fn_3_BB7F0, A(0), LZT_SIZE) { lzt_fE5C0(GM_PASS); }
GM_HLE_INT (fn_3_BB860, A(0), LZT_SIZE) { lzt_create(GM_PASS); }
GM_HLE_INT (fn_3_BBA50, A(0), LZT_SIZE) { lzt_execute(GM_PASS); }
GM_HLE_INT (fn_3_BBAB0, A(0), LZT_SIZE) { lzt_draw(GM_PASS); }
GM_HLE_INT (fn_3_BBB30, A(0), LZT_SIZE) { lzt_doDelete(GM_PASS); }
GM_HLE_INT (fn_3_BBB60, A(0), LZT_SIZE) { lzt_hitCallback_Star(GM_PASS); }
GM_HLE_INT (fn_3_BBB70, A(0), LZT_SIZE) { lzt_hitCallback_Shell(GM_PASS); }
GM_HLE_VOID(fn_3_BBB80, A(0), LZT_SIZE) { lzt_initializeState_Still(GM_PASS); }
GM_HLE_VOID(fn_3_BBB90, A(0), LZT_SIZE) { lzt_finalizeState_Still(GM_PASS); }
GM_HLE_VOID(fn_3_BBBA0, A(0), LZT_SIZE) { lzt_executeState_Still(GM_PASS); }
GM_HLE_VOID(fn_3_BBBB0, A(0), LZT_SIZE) { lzt_initializeState_MoveNormal(GM_PASS); }
GM_HLE_VOID(fn_3_BBBC0, A(0), LZT_SIZE) { lzt_finalizeState_MoveNormal(GM_PASS); }
GM_HLE_VOID(fn_3_BBBD0, A(0), LZT_SIZE) { lzt_executeState_MoveNormal(GM_PASS); }
GM_HLE_INT (fn_3_BBC10, A(0), LZT_SIZE) { lzt_c2_vfC(GM_PASS); }
GM_HLE_VOID(fn_3_BBC20, A(0), LZT_SIZE) { lzt_c2_vf10(GM_PASS); }
GM_HLE_INT (fn_3_BBC30, A(0), LZT_SIZE) { lzt_c2_vf14(GM_PASS); }
GM_HLE_INT (fn_3_BBC40, A(0), LZT_SIZE) { lzt_c2_vf18(GM_PASS); }
GM_HLE_VOID(fn_3_BBC50, A(0), LZT_SIZE) { lzt_c2_vf1C(GM_PASS); }
GM_HLE_VOID(fn_3_BBC60, A(0), LZT_SIZE) { lzt_c2_vf28(GM_PASS); }
GM_HLE_INT (fn_3_BBC70, A(0), LZT_SIZE) { lzt_c2_vf2C(GM_PASS); }
GM_HLE_VOID(fn_3_BBC80, A(0), LZT_SIZE) { lzt_fEA50(GM_PASS); }
GM_HLE_VOID(fn_3_BBCE0, A(0), LZT_SIZE) { lzt_fEAB0(GM_PASS); }
GM_HLE_VOID(fn_3_BBCF0, A(0), LZT_SIZE) { lzt_fEAC0(GM_PASS); }
GM_HLE_VOID(fn_3_BBD10, A(0), LZT_SIZE) { lzt_fEAE0(GM_PASS); }
GM_HLE_VOID(fn_3_BBD30, A(0), LZT_SIZE) { lzt_fEB00(GM_PASS); }
GM_HLE_INT (fn_3_BBD50, A(0), LZT_SIZE) { lzt_c2_vf20(GM_PASS); }
GM_HLE_INT (fn_3_BBD60, A(0), LZT_SIZE) { lzt_c2_vf24(GM_PASS); }
GM_HLE_INT (fn_3_BBD70, A(0), LZT_SIZE) { lzt_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_BBE10, LZT_SID_BASE, LZT_SID_LEN) { lzt_staticInit(GM_PASS); }
GM_HLE_VOID(fn_3_BC220, A(0), LZT_SIZE) { lzt_fEFF0(GM_PASS); }
GM_HLE_VOID(fn_3_BC240, A(0), LZT_SIZE) { lzt_fF010(GM_PASS); }
GM_HLE_INT (fn_3_BC400, A(0), LBK_SIZE) { lbk_build(GM_PASS); }
GM_HLE_VOID(fn_3_BC520, A(0), LBK_SIZE) { lbk_fF2F0(GM_PASS); }
GM_HLE_VOID(fn_3_BC5B0, A(0), LBK_SIZE) { lbk_vf280(GM_PASS); }
GM_HLE_VOID(fn_3_BC680, A(0), LBK_SIZE) { lbk_fF450(GM_PASS); }
GM_HLE_INT (fn_3_BC6F0, A(0), LBK_SIZE) { lbk_execute(GM_PASS); }
GM_HLE_VOID(fn_3_BC850, A(0), LBK_SIZE) { lbk_fF620(GM_PASS); }
GM_HLE_VOID(fn_3_BC8B0, A(0), LBK_SIZE) { lbk_fF680(GM_PASS); }
GM_HLE_VOID(fn_3_BC8C0, A(0), LBK_SIZE) { lbk_deleteReady(GM_PASS); }
GM_HLE_VOID(fn_3_BC940, A(0), LBK_SIZE) { lbk_initializeState_Appear(GM_PASS); }
GM_HLE_VOID(fn_3_BC9C0, A(0), LBK_SIZE) { lbk_finalizeState_Appear(GM_PASS); }
GM_HLE_VOID(fn_3_BCA20, A(0), LBK_SIZE) { lbk_executeState_Appear(GM_PASS); }
GM_HLE_INT (fn_3_BCB10, A(0), LBK_SIZE) { lbk_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_BCC80, LBK_SID_BASE, LBK_SID_LEN) { lbk_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_BCF10, A(0), MDP_SIZE) { mdp_build(GM_PASS); }
GM_HLE_INT (fn_3_BCF60, A(0), MDP_SIZE) { mdp_create(GM_PASS); }
GM_HLE_INT (fn_3_BCF90, A(0), MDP_SIZE) { mdp_execute(GM_PASS); }
GM_HLE_INT (fn_3_BCFA0, A(0), MDP_SIZE) { mdp_draw(GM_PASS); }
GM_HLE_VOID(fn_3_BCFB0, A(0), MDP_SIZE) { mdp_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_BCFC0, A(0), MDP_SIZE) { mdp_doDelete(GM_PASS); }
GM_HLE_INT (fn_3_BCFD0, A(0), MDP_SIZE) { mdp_dtor(GM_PASS); }
GM_HLE_INT (fn_3_BD030, A(0), MMK_SIZE) { mmk_build(GM_PASS); }
GM_HLE_VOID(fn_3_BD180, A(0), MMK_SIZE) { mmk_vf2C8(GM_PASS); }
GM_HLE_VOID(fn_3_BD260, A(0), MMK_SIZE) { mmk_CreateIceActors(GM_PASS); }
GM_HLE_VOID(fn_3_BD3C0, A(0), MMK_SIZE) { mmk_vf2D4(GM_PASS); }
GM_HLE_INT (fn_3_BD3E0, A(0), MMK_SIZE) { mmk_PlDamageCheck(GM_PASS); }
GM_HLE_VOID(fn_3_BD4A0, A(0), MMK_SIZE) { mmk_vf2EC(GM_PASS); }
GM_HLE_VOID(fn_3_BD4B0, A(0), MMK_SIZE) { mmk_vf2E8(GM_PASS); }
GM_HLE_VOID(fn_3_BD4C0, A(0), MMK_SIZE) { mmk_vf2E4(GM_PASS); }
GM_HLE_VOID(fn_3_BD4D0, A(0), MMK_SIZE) { mmk_vf2CC(GM_PASS); }
GM_HLE_INT (fn_3_BD560, A(0), MMK_SIZE) { mmk_dtor(GM_PASS); }
GM_HLE_INT (fn_3_BD660, A(0), MHC_SIZE) { mhc_build(GM_PASS); }
GM_HLE_INT (fn_3_BD6F0, A(0), MHC_SIZE) { mhc_create(GM_PASS); }
GM_HLE_VOID(fn_3_BD860, A(0), MHC_SIZE) { mhc_f0630(GM_PASS); }
GM_HLE_INT (fn_3_BD950, A(0), MHC_SIZE) { mhc_execute(GM_PASS); }
GM_HLE_VOID(fn_3_BD9A0, A(0), MHC_SIZE) { mhc_vf5C(GM_PASS); }
GM_HLE_INT (fn_3_BD9E0, A(0), MHC_SIZE) { mhc_draw(GM_PASS); }
GM_HLE_INT (fn_3_BDA10, A(0), MHC_SIZE) { mhc_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_BDA80, A(0), MHC_SIZE) { mhc_f0850(GM_PASS); }
GM_HLE_VOID(fn_3_BDB60, A(0), MHC_SIZE) { mhc_f0930(GM_PASS); }
GM_HLE_VOID(fn_3_BDBD0, A(0), MHC_SIZE) { mhc_f09A0(GM_PASS); }
GM_HLE_VOID(fn_3_BDC50, A(0), MHC_SIZE) { mhc_f0A20(GM_PASS); }
GM_HLE_INT (fn_3_BDC60, A(0), MHC_SIZE) { mhc_preExecute(GM_PASS); }
GM_HLE_VOID(fn_3_BDCD0, A(0), MHC_SIZE) { mhc_f0AA0(GM_PASS); }
GM_HLE_VOID(fn_3_BDD40, A(0), MHC_SIZE) { mhc_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_BDE00, A(0), MHC_SIZE) { mhc_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_BDE90, A(0), MHC_SIZE) { mhc_f0C60(GM_PASS); }
GM_HLE_VOID(fn_3_BDFC0, A(0), MHC_SIZE) { mhc_f0D90(GM_PASS); }
GM_HLE_VOID(fn_3_BE040, A(0), MHC_SIZE) { mhc_f0E10(GM_PASS); }
GM_HLE_VOID(fn_3_BE1E0, A(0), MHC_SIZE) { mhc_f0FB0(GM_PASS); }
GM_HLE_VOID(fn_3_BE230, A(0), MHC_SIZE) { mhc_f1000(GM_PASS); }
GM_HLE_VOID(fn_3_BE2D0, A(0), MHC_SIZE) { mhc_f10A0(GM_PASS); }
GM_HLE_VOID(fn_3_BE360, A(0), MHC_SIZE) { mhc_f1130(GM_PASS); }
GM_HLE_VOID(fn_3_BE3B0, A(0), MHC_SIZE) { mhc_f1180(GM_PASS); }
GM_HLE_VOID(fn_3_BE540, A(0), MHC_SIZE) { mhc_f1310(GM_PASS); }
GM_HLE_VOID(fn_3_BE6A0, A(0), MHC_SIZE) { mhc_initializeState_Hide(GM_PASS); }
GM_HLE_VOID(fn_3_BE740, A(0), MHC_SIZE) { mhc_finalizeState_Hide(GM_PASS); }
GM_HLE_VOID(fn_3_BE750, A(0), MHC_SIZE) { mhc_executeState_Hide(GM_PASS); }
GM_HLE_VOID(fn_3_BE7C0, A(0), MHC_SIZE) { mhc_initializeState_AppearLittle(GM_PASS); }
GM_HLE_VOID(fn_3_BE890, A(0), MHC_SIZE) { mhc_finalizeState_AppearLittle(GM_PASS); }
GM_HLE_VOID(fn_3_BE8A0, A(0), MHC_SIZE) { mhc_executeState_AppearLittle(GM_PASS); }
GM_HLE_VOID(fn_3_BEA10, A(0), MHC_SIZE) { mhc_initializeState_Search(GM_PASS); }
GM_HLE_VOID(fn_3_BEA90, A(0), MHC_SIZE) { mhc_finalizeState_Search(GM_PASS); }
GM_HLE_VOID(fn_3_BEAA0, A(0), MHC_SIZE) { mhc_executeState_Search(GM_PASS); }
GM_HLE_VOID(fn_3_BEB80, A(0), MHC_SIZE) { mhc_initializeState_AppearFull(GM_PASS); }
GM_HLE_VOID(fn_3_BEC70, A(0), MHC_SIZE) { mhc_finalizeState_AppearFull(GM_PASS); }
GM_HLE_VOID(fn_3_BEC80, A(0), MHC_SIZE) { mhc_executeState_AppearFull(GM_PASS); }
GM_HLE_VOID(fn_3_BEDC0, A(0), MHC_SIZE) { mhc_initializeState_Attack(GM_PASS); }
GM_HLE_VOID(fn_3_BEE90, A(0), MHC_SIZE) { mhc_finalizeState_Attack(GM_PASS); }
GM_HLE_VOID(fn_3_BEEA0, A(0), MHC_SIZE) { mhc_executeState_Attack(GM_PASS); }
GM_HLE_VOID(fn_3_BEFF0, A(0), MHC_SIZE) { mhc_initializeState_Disappear(GM_PASS); }
GM_HLE_VOID(fn_3_BF0A0, A(0), MHC_SIZE) { mhc_finalizeState_Disappear(GM_PASS); }
GM_HLE_VOID(fn_3_BF0B0, A(0), MHC_SIZE) { mhc_executeState_Disappear(GM_PASS); }
GM_HLE_VOID(fn_3_BF270, A(0), MHC_SIZE) { mhc_initializeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_BF330, A(0), MHC_SIZE) { mhc_finalizeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_BF340, A(0), MHC_SIZE) { mhc_executeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_BF390, A(0), MHC_SIZE) { mhc_initializeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_BF450, A(0), MHC_SIZE) { mhc_finalizeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_BF460, A(0), MHC_SIZE) { mhc_executeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_BF4B0, A(0), MHC_SIZE) { mhc_initializeState_EatIn(GM_PASS); }
GM_HLE_VOID(fn_3_BF510, A(0), MHC_SIZE) { mhc_finalizeState_EatIn(GM_PASS); }
GM_HLE_VOID(fn_3_BF560, A(0), MHC_SIZE) { mhc_executeState_EatIn(GM_PASS); }
GM_HLE_VOID(fn_3_BF5C0, A(0), MHC_SIZE) { mhc_CreateIceActors(GM_PASS); }
GM_HLE_INT (fn_3_BF7A0, A(0), MHC_SIZE) { mhc_hitCallback_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_BF810, A(0), MHC_SIZE) { mhc_initializeState_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_BF820, A(0), MHC_SIZE) { mhc_finalizeState_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_BF830, A(0), MHC_SIZE) { mhc_executeState_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_BF8B0, A(0), MHC_SIZE) { mhc_setDeathInfo_Quake(GM_PASS); }
GM_HLE_INT (fn_3_BF900, A(0), MHC_SIZE) { mhc_isQuakeDamage(GM_PASS); }
GM_HLE_INT (fn_3_BF910, A(0), MHC_SIZE) { mhc_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_BF9A0, MHC_SID_BASE, MHC_SID_LEN) { mhc_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_C0250, A(0), MHC_SIZE) { mhc_superID_Ice(GM_PASS); }
GM_HLE_INT (fn_3_C0260, A(0), MHC_SIZE) { mhc_superID_EatIn(GM_PASS); }
GM_HLE_INT (fn_3_C0270, A(0), MHC_SIZE) { mhc_superID_DieFumi(GM_PASS); }
GM_HLE_INT (fn_3_C0280, A(0), MHC_SIZE) { mhc_superID_DieFall(GM_PASS); }
GM_HLE_INT (fn_3_C0570, A(0), MRT_SIZE) { mrt_build(GM_PASS); }
GM_HLE_VOID(fn_3_C0610, A(0), MRT_SIZE) { mrt_f33E0(GM_PASS); }
GM_HLE_VOID(fn_3_C0620, A(0), MRT_SIZE) { mrt_f33F0(GM_PASS); }
GM_HLE_VOID(fn_3_C0660, A(0), MRT_SIZE) { mrt_f3430(GM_PASS); }
GM_HLE_VOID(fn_3_C0750, A(0), MRT_SIZE) { mrt_f3520(GM_PASS); }
GM_HLE_INT (fn_3_C08E0, A(0), MRT_SIZE) { mrt_create(GM_PASS); }
GM_HLE_VOID(fn_3_C09A0, A(0), MRT_SIZE) { mrt_f3770(GM_PASS); }
GM_HLE_INT (fn_3_C0A50, A(0), MRT_SIZE) { mrt_execute(GM_PASS); }
GM_HLE_INT (fn_3_C0A90, A(0), MRT_SIZE) { mrt_draw(GM_PASS); }
GM_HLE_VOID(fn_3_C0B80, A(0), MRT_SIZE) { mrt_callback_3950(GM_PASS); }
GM_HLE_VOID(fn_3_C0C70, A(0), MRT_SIZE) { mrt_f3A40(GM_PASS); }
GM_HLE_VOID(fn_3_C0CA0, A(0), MRT_SIZE) { mrt_f3A70(GM_PASS); }
GM_HLE_VOID(fn_3_C0CE0, A(0), MRT_SIZE) { mrt_f3AB0(GM_PASS); }
GM_HLE_VOID(fn_3_C0D10, A(0), MRT_SIZE) { mrt_f3AE0(GM_PASS); }
GM_HLE_INT (fn_3_C0E40, A(0), MRT_SIZE) { mrt_dtor(GM_PASS); }
GM_HLE_INT (fn_3_C0ED0, A(0), MU_SIZE) { mu_build(GM_PASS); }
GM_HLE_INT (fn_3_C0F20, A(0), MU_SIZE) { mu_buildRight(GM_PASS); }
GM_HLE_INT (fn_3_C0F70, A(0), MU_SIZE) { mu_build2Left(GM_PASS); }
GM_HLE_INT (fn_3_C0FC0, A(0), MU_SIZE) { mu_build2Right(GM_PASS); }
GM_HLE_INT (fn_3_C1010, A(0), MU_SIZE) { mu_create(GM_PASS); }
GM_HLE_INT (fn_3_C1300, A(0), MU_SIZE) { en12_test_hook(GM_PASS); mu_execute(GM_PASS); }
GM_HLE_INT (fn_3_C1310, A(0), MU_SIZE) { mu_draw(GM_PASS); }
GM_HLE_INT (fn_3_C1320, A(0), MU_SIZE) { mu_dtor(GM_PASS); }
GM_HLE_INT (fn_3_C1380, A(0), MCK_SIZE) { mck_build(GM_PASS); }
GM_HLE_VOID(fn_3_C1440, A(0), MCK_SIZE) { mck_CreateIceActors(GM_PASS); }
GM_HLE_VOID(fn_3_C1560, A(0), MCK_SIZE) { mck_vf230(GM_PASS); }
GM_HLE_VOID(fn_3_C15E0, A(0), MCK_SIZE) { mck_f43B0(GM_PASS); }
GM_HLE_VOID(fn_3_C1710, A(0), MCK_SIZE) { mck_f44E0(GM_PASS); }
GM_HLE_VOID(fn_3_C1830, A(0), MCK_SIZE) { mck_f4600(GM_PASS); }
GM_HLE_VOID(fn_3_C19F0, A(0), MCK_SIZE) { mck_f47C0(GM_PASS); }
GM_HLE_VOID(fn_3_C1A10, A(0), MCK_SIZE) { mck_f47E0(GM_PASS); }
GM_HLE_VOID(fn_3_C1AA0, A(0), MCK_SIZE) { mck_f4870(GM_PASS); }
GM_HLE_VOID(fn_3_C1B00, A(0), MCK_SIZE) { mck_f48D0(GM_PASS); }
GM_HLE_VOID(fn_3_C1BE0, A(0), MCK_SIZE) { mck_f49B0(GM_PASS); }
GM_HLE_VOID(fn_3_C1C10, A(0), MCK_SIZE) { mck_f49E0(GM_PASS); }
GM_HLE_VOID(fn_3_C1C60, A(0), MCK_SIZE) { mck_f4A30(GM_PASS); }
GM_HLE_VOID(fn_3_C1D20, A(0), MCK_SIZE) { mck_f4AF0(GM_PASS); }
GM_HLE_VOID(fn_3_C1DE0, A(0), MCK_SIZE) { mck_f4BB0(GM_PASS); }
GM_HLE_INT (fn_3_C1F40, A(0), MCK_SIZE) { mck_create(GM_PASS); }
GM_HLE_INT (fn_3_C2060, A(0), MCK_SIZE) { mck_execute(GM_PASS); }
GM_HLE_INT (fn_3_C2100, A(0), MCK_SIZE) { mck_draw(GM_PASS); }
GM_HLE_INT (fn_3_C2130, A(0), MCK_SIZE) { mck_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_C2200, A(0), MCK_SIZE) { mck_vf5C(GM_PASS); }
GM_HLE_VOID(fn_3_C2210, A(0), MCK_SIZE) { mck_kill(GM_PASS); }
GM_HLE_VOID(fn_3_C2230, A(0), MCK_SIZE) { mck_vf74(GM_PASS); }
GM_HLE_VOID(fn_3_C2280, A(0), MCK_SIZE) { mck_itemPickedUp(GM_PASS); }
GM_HLE_VOID(fn_3_C2300, A(0), MCK_SIZE) { mck_Normal_VsEnHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_C2470, A(0), MCK_SIZE) { mck_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_INT (fn_3_C2790, A(0), MCK_SIZE) { mck_hitCallback_Spin(GM_PASS); }
GM_HLE_INT (fn_3_C27A0, A(0), MCK_SIZE) { mck_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_3_C2960, A(0), MCK_SIZE) { mck_hitCallback_Shell(GM_PASS); }
GM_HLE_INT (fn_3_C2B20, A(0), MCK_SIZE) { mck_hitCallback_Fire(GM_PASS); }
GM_HLE_INT (fn_3_C2B50, A(0), MCK_SIZE) { mck_hitCallback_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_C2CD0, A(0), MCK_SIZE) { mck_initializeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_C2D70, A(0), MCK_SIZE) { mck_finalizeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_C2D80, A(0), MCK_SIZE) { mck_executeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_C2F00, A(0), MCK_SIZE) { mck_initializeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_C2F20, A(0), MCK_SIZE) { mck_finalizeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_C2F30, A(0), MCK_SIZE) { mck_executeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_C3070, A(0), MCK_SIZE) { mck_initializeState_Sleep(GM_PASS); }
GM_HLE_VOID(fn_3_C30A0, A(0), MCK_SIZE) { mck_finalizeState_Sleep(GM_PASS); }
GM_HLE_VOID(fn_3_C30B0, A(0), MCK_SIZE) { mck_executeState_Sleep(GM_PASS); }
GM_HLE_VOID(fn_3_C3140, A(0), MCK_SIZE) { mck_vf280(GM_PASS); }
GM_HLE_VOID(fn_3_C31F0, A(0), MCK_SIZE) { mck_vf288(GM_PASS); }
GM_HLE_VOID(fn_3_C32D0, A(0), MCK_SIZE) { mck_vf284(GM_PASS); }
GM_HLE_VOID(fn_3_C34B0, A(0), MCK_SIZE) { mck_initializeState_Slide(GM_PASS); }
GM_HLE_VOID(fn_3_C3530, A(0), MCK_SIZE) { mck_finalizeState_Slide(GM_PASS); }
GM_HLE_VOID(fn_3_C3560, A(0), MCK_SIZE) { mck_executeState_Slide(GM_PASS); }
GM_HLE_VOID(fn_3_C3680, A(0), MCK_SIZE) { mck_initializeState_Kick(GM_PASS); }
GM_HLE_VOID(fn_3_C3760, A(0), MCK_SIZE) { mck_finalizeState_Kick(GM_PASS); }
GM_HLE_VOID(fn_3_C3780, A(0), MCK_SIZE) { mck_executeState_Kick(GM_PASS); }
GM_HLE_VOID(fn_3_C38D0, A(0), MCK_SIZE) { mck_initializeState_Recover(GM_PASS); }
GM_HLE_VOID(fn_3_C3960, A(0), MCK_SIZE) { mck_finalizeState_Recover(GM_PASS); }
GM_HLE_VOID(fn_3_C3970, A(0), MCK_SIZE) { mck_executeState_Recover(GM_PASS); }
GM_HLE_VOID(fn_3_C3A40, A(0), MCK_SIZE) { mck_initializeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_C3A90, A(0), MCK_SIZE) { mck_finalizeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_C3AA0, A(0), MCK_SIZE) { mck_executeState_DieFall(GM_PASS); }
GM_HLE_INT (fn_3_C3B10, A(0), MCK_SIZE) { mck_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_C3BB0, MCK_SID_BASE, MCK_SID_LEN) { mck_staticInit(GM_PASS); }
GM_HLE_VOID(fn_3_C42C0, A(0), MCK_SIZE) { mck_f7090(GM_PASS); }
GM_HLE_VOID(fn_3_C42E0, A(0), MCK_SIZE) { mck_f70B0(GM_PASS); }
GM_HLE_INT (fn_3_C43E0, A(0), MCK_SIZE) { mck_superID_DieFall(GM_PASS); }
GM_HLE_INT (fn_3_C43F0, A(0), MCK_SIZE) { mck_superID_Carry(GM_PASS); }
GM_HLE_INT (fn_3_C46E0, A(0), MET_SIZE) { met_build(GM_PASS); }
GM_HLE_INT (fn_3_C4770, A(0), MET_SIZE) { met_create(GM_PASS); }
GM_HLE_VOID(fn_3_C4A60, A(0), MET_SIZE) { met_f7830(GM_PASS); }
GM_HLE_VOID(fn_3_C4B50, A(0), MET_SIZE) { met_f7920(GM_PASS); }
GM_HLE_INT (fn_3_C4CA0, A(0), MET_SIZE) { met_execute(GM_PASS); }
GM_HLE_VOID(fn_3_C4CF0, A(0), MET_SIZE) { met_vf2D0(GM_PASS); }
GM_HLE_INT (fn_3_C4DD0, A(0), MET_SIZE) { met_isQuakeDamage(GM_PASS); }
GM_HLE_VOID(fn_3_C4DF0, A(0), MET_SIZE) { met_vf2C8(GM_PASS); }
GM_HLE_INT (fn_3_C4F40, A(0), MET_SIZE) { met_draw(GM_PASS); }
GM_HLE_VOID(fn_3_C4F90, A(0), MET_SIZE) { met_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_C4FA0, A(0), MET_SIZE) { met_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_C5010, A(0), MET_SIZE) { met_f7DE0(GM_PASS); }
GM_HLE_VOID(fn_3_C5130, A(0), MET_SIZE) { met_f7F00(GM_PASS); }
GM_HLE_VOID(fn_3_C51A0, A(0), MET_SIZE) { met_vf2E4(GM_PASS); }
GM_HLE_VOID(fn_3_C52F0, A(0), MET_SIZE) { met_CreateIceActors(GM_PASS); }
GM_HLE_VOID(fn_3_C5460, A(0), MET_SIZE) { met_vf298(GM_PASS); }
GM_HLE_VOID(fn_3_C54A0, A(0), MET_SIZE) { met_vf2A0(GM_PASS); }
GM_HLE_VOID(fn_3_C54B0, A(0), MET_SIZE) { met_vf29C(GM_PASS); }
GM_HLE_VOID(fn_3_C5560, A(0), MET_SIZE) { met_initializeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_C56E0, A(0), MET_SIZE) { met_finalizeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_C56F0, A(0), MET_SIZE) { met_executeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_C5870, A(0), MET_SIZE) { met_initializeState_Upmet_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_C5930, A(0), MET_SIZE) { met_finalizeState_Upmet_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_C5940, A(0), MET_SIZE) { met_executeState_Upmet_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_C5AA0, A(0), MET_SIZE) { met_initializeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_C5AC0, A(0), MET_SIZE) { met_finalizeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_C5AD0, A(0), MET_SIZE) { met_executeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_C5BE0, A(0), MET_SIZE) { met_initializeState_Upmet_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_C5C00, A(0), MET_SIZE) { met_finalizeState_Upmet_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_C5C10, A(0), MET_SIZE) { met_executeState_Upmet_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_C5CE0, A(0), MET_SIZE) { met_vf2A4(GM_PASS); }
GM_HLE_VOID(fn_3_C5DA0, A(0), MET_SIZE) { met_vf2AC(GM_PASS); }
GM_HLE_VOID(fn_3_C5DB0, A(0), MET_SIZE) { met_vf2A8(GM_PASS); }
GM_HLE_VOID(fn_3_C5F00, A(0), MET_SIZE) { met_vf2BC(GM_PASS); }
GM_HLE_VOID(fn_3_C5F80, A(0), MET_SIZE) { met_vf2C4(GM_PASS); }
GM_HLE_VOID(fn_3_C5F90, A(0), MET_SIZE) { met_vf2C0(GM_PASS); }
GM_HLE_VOID(fn_3_C5FE0, A(0), MET_SIZE) { met_vf2B0(GM_PASS); }
GM_HLE_VOID(fn_3_C60A0, A(0), MET_SIZE) { met_vf2B8(GM_PASS); }
GM_HLE_VOID(fn_3_C60B0, A(0), MET_SIZE) { met_vf2B4(GM_PASS); }
GM_HLE_VOID(YoshiFumiScoreSet__11daEnShell_cFP8dActor_c, A(0), MET_SIZE) { met_vf25C(GM_PASS); }
GM_HLE_VOID(isBlockHitDeath__11daEnShell_cCFv, A(0), MET_SIZE) { met_vf2FC(GM_PASS); }
GM_HLE_VOID(fn_3_C6250, A(0), MET_SIZE) { met_vf2F8(GM_PASS); }
GM_HLE_VOID(fn_3_C6260, A(0), MET_SIZE) { met_vf2F4(GM_PASS); }
GM_HLE_VOID(isDieShell__11daEnShell_cFv, A(0), MET_SIZE) { met_vf2F0(GM_PASS); }
GM_HLE_VOID(kickEffect__11daEnShell_cF7mVec3_c, A(0), MET_SIZE) { met_vf2EC(GM_PASS); }
GM_HLE_VOID(isFumiInvalid__11daEnShell_cCFv, A(0), MET_SIZE) { met_vf2DC(GM_PASS); }
GM_HLE_VOID(specialFumiProc_Yoshi__11daEnShell_cFP8dActor_c, A(0), MET_SIZE) { met_vf2D8(GM_PASS); }
GM_HLE_VOID(specialFumiProc__11daEnShell_cFP8dActor_c, A(0), MET_SIZE) { met_vf2D4(GM_PASS); }
GM_HLE_VOID(isSpinLiftUpEnable__11daEnShell_cFv, A(0), MET_SIZE) { met_vf74(GM_PASS); }
GM_HLE_VOID(boyonBegin__11daEnShell_cFv, A(0), MET_SIZE) { met_vf224(GM_PASS); }
GM_HLE_VOID(fn_3_C6340, A(0), MET_SIZE) { met_vf2E0(GM_PASS); }
GM_HLE_VOID(fn_3_C6360, A(0), MET_SIZE) { met_vf5C(GM_PASS); }
GM_HLE_INT (fn_3_C6370, A(0), MET_SIZE) { met_hitCallback_Fire(GM_PASS); }
GM_HLE_INT (fn_3_C63A0, A(0), MET_SIZE) { met_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_C6430, MET_SID_BASE, MET_SID_LEN) { met_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_C6B70, A(0), MET_SIZE) { met_superID_WakeupReverse(GM_PASS); }
GM_HLE_INT (fn_3_C6B80, A(0), MET_SIZE) { met_superID_WakeupTurn(GM_PASS); }
GM_HLE_INT (fn_3_C6B90, A(0), MET_SIZE) { met_superID_Wakeup(GM_PASS); }
GM_HLE_INT (fn_3_C6BA0, A(0), MET_SIZE) { met_superID_Slide(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=en12)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included -, no loops, no addresses of the program: the empty ones, the states' small initializes /
   finalizes, the virtuals that return a constant, the small getters and setters; chosen by a script
   over the converted bodies) over a scratch object whose words are small numbers or pointers into
   the scratch (the low 128 KB, where a small number used as a pointer lands, compared and put back
   too); a further argument the body reads is a pointer into the scratch ('P'). Run once from
   the EN_MAX_UE profiles' execute (1-5: RT_WARP=0,4,0,0, from the start). Not here: what needs the
   models, the background, the players, the sounds and the state machines. */
#define E12_SCRATCH         0x80380000u
#define E12_SCRATCH_LEN     0x2000      /* (the classes are up to 0x880 bytes) */
#define E12_S_PTR           (E12_SCRATCH + 0x1000)
#define E12_S_PTRS          0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define E12_LOWMEM          0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define E12_LOWMEM_LEN      0x20000
#define E12_ROUNDS          300
static const gm_test_t e12_tests[] = {
    GM_TEST(fn_3_B87B0, 0, ""), GM_TEST(fn_3_B8B10, 0, ""), GM_TEST(fn_3_B8B90, 0, ""), GM_TEST(fn_3_B8FD0, 0, ""),
    GM_TEST(fn_3_B9170, 0, ""), GM_TEST(fn_3_B9320, 0, ""), GM_TEST(fn_3_B9410, 0, ""), GM_TEST(fn_3_B9420, 0, ""),
    GM_TEST(fn_3_B9450, 0, ""), GM_TEST(fn_3_B9460, 0, ""), GM_TEST(fn_3_BA9D0, 0, ""), GM_TEST(fn_3_BAA40, 0, ""),
    GM_TEST(fn_3_BAA50, 0, ""), GM_TEST(fn_3_BADD0, 0, ""), GM_TEST(fn_3_BAE90, 0, ""), GM_TEST(fn_3_BAF00, 0, "P"),
    GM_TEST(fn_3_BB680, 0, ""), GM_TEST(fn_3_BB790, 0, ""), GM_TEST(fn_3_BB7C0, 0, ""), GM_TEST(fn_3_BBB60, GMV_RET, ""),
    GM_TEST(fn_3_BBB70, GMV_RET, ""), GM_TEST(fn_3_BBB80, 0, ""), GM_TEST(fn_3_BBB90, 0, ""), GM_TEST(fn_3_BBBA0, 0, ""),
    GM_TEST(fn_3_BBBB0, 0, ""), GM_TEST(fn_3_BBBC0, 0, ""), GM_TEST(fn_3_BBCE0, 0, "P"), GM_TEST(fn_3_BC8B0, 0, ""),
    GM_TEST(fn_3_BCF90, GMV_RET, ""), GM_TEST(fn_3_BCFA0, GMV_RET, ""), GM_TEST(fn_3_BCFB0, 0, ""), GM_TEST(fn_3_BCFC0, GMV_RET, ""),
    GM_TEST(fn_3_BD4A0, 0, ""), GM_TEST(fn_3_BD4B0, 0, ""), GM_TEST(fn_3_BD4C0, 0, ""), GM_TEST(fn_3_BDC50, 0, ""),
    GM_TEST(fn_3_BE740, 0, ""), GM_TEST(fn_3_BE890, 0, ""), GM_TEST(fn_3_BEA90, 0, ""), GM_TEST(fn_3_BEC70, 0, ""),
    GM_TEST(fn_3_BEE90, 0, ""), GM_TEST(fn_3_BF0A0, 0, ""), GM_TEST(fn_3_BF900, GMV_RET, ""), GM_TEST(fn_3_C0610, 0, ""),
    GM_TEST(fn_3_C1310, GMV_RET, ""), GM_TEST(fn_3_C2D70, 0, ""), GM_TEST(fn_3_C2F20, 0, ""), GM_TEST(fn_3_C30A0, 0, ""),
    GM_TEST(fn_3_C3760, 0, ""), GM_TEST(fn_3_C3960, 0, ""), GM_TEST(fn_3_C4DD0, GMV_RET, ""), GM_TEST(fn_3_C4F90, 0, ""),
    GM_TEST(fn_3_C56E0, 0, ""), GM_TEST(fn_3_C5930, 0, ""), GM_TEST(fn_3_C5AC0, 0, ""), GM_TEST(fn_3_C5C00, 0, ""),
    GM_TEST(fn_3_C5DA0, 0, ""), GM_TEST(fn_3_C60A0, 0, ""), GM_TEST(isBlockHitDeath__11daEnShell_cCFv, 0, ""), GM_TEST(fn_3_C6250, 0, ""),
    GM_TEST(fn_3_C6260, 0, ""), GM_TEST(isDieShell__11daEnShell_cFv, 0, ""), GM_TEST(isFumiInvalid__11daEnShell_cCFv, 0, ""), GM_TEST(specialFumiProc__11daEnShell_cFP8dActor_c, 0, ""),
    GM_TEST(boyonBegin__11daEnShell_cFv, 0, ""),
};
static void e12_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < E12_SCRATCH_LEN; a += 4)
        gm_set_u32(E12_SCRATCH + a, gm_rand() % 2 ? E12_SCRATCH + (gm_rand() % E12_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t e12_arg(char k) {
    if (k == 'P') return E12_S_PTR;
    return 0xDEADBEEFu;
}
static void e12_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("en12")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { E12_SCRATCH, E12_SCRATCH_LEN, E12_LOWMEM, E12_LOWMEM_LEN };
    const gm_selftest_t t = { "en12", e12_tests, (int)(sizeof e12_tests / sizeof *e12_tests), E12_ROUNDS, r, 2, e12_randomize, e12_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}

/* ================================================================== directed test (RT_TEST_EN12)
   RT_TEST_EN12="<frame>:<profile>:<param, hex>:<dx>:<dy>[:<arc>][;...]" (inert without the variable):
   actors of this row created beside player 1 once the game has shown <frame> frames, from
   the EN_MAX_UE profiles' execute (daEnMaxUe_c: so in 1-5, RT_WARP=0,4,0,0, every frame from the
   start, once per such actor alive) - at
   player 1's position plus (dx, dy), layer 0, through dStageActor_c::create as a course's own
   actors are. <arc>: an Object archive the actor needs and the course does not load, queued first
   (dResMng_c's QueueArcLoad) and waited for. For the actors outside their own courses (and those of
   this row no stock input reaches). Its wrapper is daEnMaxUe_c's execute: leave fn_3_C1300 out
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
static void e12_spawn(GM_CTX) {
    static int n = -1;
    static ts_spawn_t t[TS_MAX];
    static uint32_t buf;
    if (n < 0) {
        n = 0;
        const char *e = getenv("RT_TEST_EN12");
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
            rt_log("test", "RT_TEST_EN12: the archive %s queued", s->arc);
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
        rt_log("test", "RT_TEST_EN12: profile %u (param %08X) created at %.1f, %.1f: %08X", s->prof, s->param,
               gm_f32(buf + TS_BUF_POS), gm_f32(buf + TS_BUF_POS + 4), a);
        s->state = TS_DONE;
    }
}
/* (daEnMaxUe_c's execute runs them first: the self-test once, the spawns every frame; the
   registers are put back for the execute) */
static void en12_test_hook(GM_CTX) {
    const ppc_context keep = *ctx;
    e12_selftest(GM_PASS);
    e12_spawn(GM_PASS);
    *ctx = keep;
}
