/* gm_en_10.c - d_enemiesNP's units linked 0x80A38A40-0x80A48F7F: the profiles built there -
 * daEnJumpdai_c (EN_JUMPDAI: the trampoline), daEnJumpPuku_c (EN_JUMPPUKU), daEnKaitenHoudai_c
 * (EN_KAITEN_HOUDAI), daEnKanibo_c (EN_KANIBO), daEnKanitama_c (EN_KANITAMA), daEnKanon_c
 * (EN_KARON / EN_BIGKARON: the Dry Bones, one class, two builds), daEnKanonHead_c (EN_KARON_HEAD)
 * and daEnKeronpa_c (EN_KERONPA): the game's own code
 * (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6; HANDOFF_en-10.md). Functions that were in
 * gm_en_enemies.c (the module's transliteration) or recompiled only moved here.
 *
 * Names: the classes' from the StateID names their static inits register or made from their
 * profiles; the virtuals by their vtable slots (fBase_c .. dEn_c from NSMBW-Decomp's headers -
 * reference only; past those, vfXXX; further vtables in a unit, a helper class's, c<n>_vfXX); the
 * states from the sFStateID_c PTMFs; the superID getters of the virtual states
 * (sFStateVirtualID_c) by what they return; the helpers by gm_en_enemies.c's names where it had
 * them, else by address (<unit>_fXXXX) with their calls in the comment. Assigned by a script over
 * the module's data (HANDOFF_en-10.md); not here: the StateID template copies (gm_state_ids.c).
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

#define JD_SIZE             1648        /* daEnJumpdai_c */
#define JP_SIZE             1544        /* daEnJumpPuku_c */
#define KTH_SIZE            3216        /* daEnKaitenHoudai_c */
#define KNB_SIZE            1632        /* daEnKanibo_c */
#define KNT_SIZE            1456        /* daEnKanitama_c */
#define KR_SIZE             2176        /* daEnKanon_c */
#define KRH_SIZE            1504        /* daEnKanonHead_c */
#define KRP_SIZE            2648        /* daEnKeronpa_c */
#define PL_RANGE            0x1500      /* (a player's bytes a callback may change, as a verify range) */
#define JD_SID_BASE         0x80B17100u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define JD_SID_LEN          0x110       /* (their extent, from the addresses the body uses) */
#define JP_SID_BASE         0x80B17210u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define JP_SID_LEN          0x210       /* (their extent, from the addresses the body uses) */
#define KNB_SID_BASE        0x80B17410u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define KNB_SID_LEN         0x190       /* (their extent, from the addresses the body uses) */
#define KR_SID_BASE         0x80B17590u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define KR_SID_LEN          0x250       /* (their extent, from the addresses the body uses) */
#define KRH_SID_BASE        0x80B177D0u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define KRH_SID_LEN         0x150       /* (their extent, from the addresses the body uses) */
#define KRP_SID_BASE        0x80B17910u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define KRP_SID_LEN         0x250       /* (their extent, from the addresses the body uses) */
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
#define D_80169CD0          0x80169CD0u /* __ct__Q23m3d5mdl_cFv (by use) */
#define D_80169D20          0x80169D20u /* __dt__Q23m3d5mdl_cFv (by use) */
#define D_80317860          0x80317860u /* __vt__18dCircleLightMask_c (by use) */
#define D_80329518          0x80329518u /* __vt__Q23m3d8anmClr_c (by use) */
#define D_80329548          0x80329548u /* __vt__Q23m3d11anmTexPat_c (by use) */
#define D_803295D8          0x803295D8u /* __vt__Q23m3d6banm_c (by use) */
#define D_80329958          0x80329958u /* __vt__Q23mEf13levelEffect_c (by use) */
#define D_80357BB4          0x80357BB4u /* StateID_DieFumi__5dEn_c (by use) */
#define D_80357BF4          0x80357BF4u /* StateID_DieFall__5dEn_c (by use) */
#define D_80357C34          0x80357C34u /* StateID_DieBigFall__5dEn_c (by use) */
#define D_80357D74          0x80357D74u /* StateID_DieOther__5dEn_c (by use) */
#define D_80358004          0x80358004u /* (by use) */
#define D_80358044          0x80358044u /* (by use) */
#define D_80358084          0x80358084u /* (by use) */
#define D_803580C4          0x803580C4u /* (by use) */
#define D_80358104          0x80358104u /* (by use) */
#define D_80377C48          0x80377C48u /* gameHeaps__5mHeap (by use) */
#define D_80429CFA          0x80429CFAu /* TimeStopFlag (by use) */
#define D_80429D28          0x80429D28u /* (by use) */
#define D_80429D40          0x80429D40u /* m_instance__11dActorMng_c (by use) */
#define D_80429D5C          0x80429D5Cu /* g_pSndObjEmy__6dAudio (by use) */
#define D_80429D60          0x80429D60u /* g_pSndObjMap__6dAudio (by use) */
#define D_80429DD0          0x80429DD0u /* m_bg_p__5dBg_c (by use) */
#define D_80429E00          0x80429E00u /* ms_Instance_p__14dBgParameter_c (by use) */
#define D_80429E98          0x80429E98u /* m_instance__5dCd_c (by use) */
#define D_80429F10          0x80429F10u /* m_instance__11dEnemyMng_c (by use) */
#define D_80429F7C          0x80429F7Cu /* m_instance__7dInfo_c (by use) */
#define D_80429FB0          0x80429FB0u /* (by use) */
#define D_8042A038          0x8042A038u /* DVDClass (by use) */
#define D_8042A050          0x8042A050u /* m_instance__11dScoreMng_c (by use) */
#define D_8042A100          0x8042A100u /* m_instance__16dWaterEntryMng_c (by use) */
#define D_8042A1C8          0x8042A1C8u /* m_instance__10dScStage_c (by use) */
#define D_8042A320          0x8042A320u /* m_instance__19dfukidashiManager_c (by use) */
#define D_8042C1A0          0x8042C1A0u /* (by use) */
#define D_8042C1A4          0x8042C1A4u /* (by use) */
#define D_8042C1A8          0x8042C1A8u /* (by use) */
#define D_8042C1B0          0x8042C1B0u /* (by use) */
#define D_8042C2D0          0x8042C2D0u /* (by use) */
#define D_8042C2D8          0x8042C2D8u /* (by use) */
#define D_8042CC88          0x8042CC88u /* smc_SCORE_X__11dScoreMng_c (by use) */
#define D_8042CC8C          0x8042CC8Cu /* smc_SCORE_Y__11dScoreMng_c (by use) */
#define D_809A2EE0          0x809A2EE0u /* (by use) */
#define D_809A2F20          0x809A2F20u /* (by use) */
#define D_809A3040          0x809A3040u /* (by use) */
#define D_809AE280          0x809AE280u /* __dt__8dIceInfoFv (by use) */
#define D_809D2910          0x809D2910u /* (by use) */
#define D_809D2930          0x809D2930u /* (by use) */
#define D_80A09920          0x80A09920u /* (by use) */
#define D_80A392B0          0x80A392B0u /* (by use) */
#define D_80A3AB80          0x80A3AB80u /* (by use) */
#define D_80A3ABE0          0x80A3ABE0u /* (by use) */
#define D_80A3D110          0x80A3D110u /* (by use) */
#define D_80A3D170          0x80A3D170u /* (by use) */
#define D_80A3DF90          0x80A3DF90u /* (by use) */
#define D_80A3DFC0          0x80A3DFC0u /* (by use) */
#define D_80A402B0          0x80A402B0u /* (by use) */
#define D_80A40310          0x80A40310u /* (by use) */
#define D_80A448D0          0x80A448D0u /* (by use) */
#define D_80A44930          0x80A44930u /* (by use) */
#define D_80A45E70          0x80A45E70u /* (by use) */
#define D_80A48BB0          0x80A48BB0u /* (by use) */
#define D_80A48C10          0x80A48C10u /* (by use) */
#define JD_BSS_7108         0x80B17108u /* (bss, by use) */
#define JD_BSS_7118         0x80B17118u /* (bss, by use) */
#define JD_BSS_7124         0x80B17124u /* (bss, by use) */
#define JD_BSS_7128         0x80B17128u /* (bss, by use) */
#define JD_BSS_712C         0x80B1712Cu /* (bss, by use) */
#define JD_BSS_7130         0x80B17130u /* (bss, by use) */
#define JD_BSS_7134         0x80B17134u /* (bss, by use) */
#define JD_BSS_7138         0x80B17138u /* (bss, by use) */
#define JD_BSS_713C         0x80B1713Cu /* (bss, by use) */
#define JD_BSS_7140         0x80B17140u /* (bss, by use) */
#define JD_BSS_7144         0x80B17144u /* (bss, by use) */
#define JD_BSS_7148         0x80B17148u /* (bss, by use) */
#define JD_BSS_7158         0x80B17158u /* (bss, by use) */
#define JD_BSS_7164         0x80B17164u /* (bss, by use) */
#define JD_BSS_7168         0x80B17168u /* (bss, by use) */
#define JD_BSS_716C         0x80B1716Cu /* (bss, by use) */
#define JD_BSS_7170         0x80B17170u /* (bss, by use) */
#define JD_BSS_7174         0x80B17174u /* (bss, by use) */
#define JD_BSS_7178         0x80B17178u /* (bss, by use) */
#define JD_BSS_717C         0x80B1717Cu /* (bss, by use) */
#define JD_BSS_7180         0x80B17180u /* (bss, by use) */
#define JD_BSS_7184         0x80B17184u /* (bss, by use) */
#define JD_BSS_7188         0x80B17188u /* (bss, by use) */
#define JD_BSS_7198         0x80B17198u /* (bss, by use) */
#define JD_BSS_71A4         0x80B171A4u /* (bss, by use) */
#define JD_BSS_71A8         0x80B171A8u /* (bss, by use) */
#define JD_BSS_71AC         0x80B171ACu /* (bss, by use) */
#define JD_BSS_71B0         0x80B171B0u /* (bss, by use) */
#define JD_BSS_71B4         0x80B171B4u /* (bss, by use) */
#define JD_BSS_71B8         0x80B171B8u /* (bss, by use) */
#define JD_BSS_71BC         0x80B171BCu /* (bss, by use) */
#define JD_BSS_71C0         0x80B171C0u /* (bss, by use) */
#define JD_BSS_71C4         0x80B171C4u /* (bss, by use) */
#define JD_BSS_71C8         0x80B171C8u /* (bss, by use) */
#define JD_BSS_71D4         0x80B171D4u /* (bss, by use) */
#define JD_BSS_71E0         0x80B171E0u /* (bss, by use) */
#define JD_BSS_71E4         0x80B171E4u /* (bss, by use) */
#define JD_BSS_71E8         0x80B171E8u /* (bss, by use) */
#define JD_BSS_71EC         0x80B171ECu /* (bss, by use) */
#define JD_BSS_71F0         0x80B171F0u /* (bss, by use) */
#define JD_BSS_71F4         0x80B171F4u /* (bss, by use) */
#define JD_BSS_71F8         0x80B171F8u /* (bss, by use) */
#define JD_BSS_71FC         0x80B171FCu /* (bss, by use) */
#define JD_BSS_7200         0x80B17200u /* (bss, by use) */
#define JD_BSS_7204         0x80B17204u /* (bss, by use) */
#define JD_BSS_720C         0x80B1720Cu /* (bss, by use) */
#define JD_BSS_7210         0x80B17210u /* (bss, by use) */
#define JD_BSS_7214         0x80B17214u /* (bss, by use) */
#define JD_DATA_3F24        0x80AF3F24u /* (data, by use) */
#define JD_DATA_3F28        0x80AF3F28u /* "j_spring" (data, by use) */
#define JD_DATA_3F34        0x80AF3F34u /* "g3d/jump_step.brres" (data, by use) */
#define JD_DATA_3F48        0x80AF3F48u /* "jump_step" (data, by use) */
#define JD_DATA_41F8        0x80AF41F8u /* (data, by use) */
#define JD_DATA_42AC        0x80AF42ACu /* (data, by use) */
#define JD_DATA_42B0        0x80AF42B0u /* (data, by use) */
#define JD_DATA_42B4        0x80AF42B4u /* (data, by use) */
#define JD_DATA_42B8        0x80AF42B8u /* (data, by use) */
#define JD_DATA_42BC        0x80AF42BCu /* (data, by use) */
#define JD_DATA_42C0        0x80AF42C0u /* (data, by use) */
#define JD_DATA_42C4        0x80AF42C4u /* (data, by use) */
#define JD_DATA_42C8        0x80AF42C8u /* (data, by use) */
#define JD_DATA_42CC        0x80AF42CCu /* (data, by use) */
#define JD_DATA_4350        0x80AF4350u /* (data, by use) */
#define JD_DATA_4384        0x80AF4384u /* (data, by use) */
#define JD_PROFILE          0x80AF3F10u /* the profile EN_JUMPDAI (id 497, its build first) and the unit's data after it */
#define JD_PTMF             0x80AF4240u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define JD_RO_1970          0x80AD1970u /* 0xFFFFFFFF (rodata, by use) */
#define JD_RO_19B4          0x80AD19B4u /* u32 0 (rodata, by use) */
#define JD_RO_19B8          0x80AD19B8u /* u32 0 (rodata, by use) */
#define JD_RO_19C8          0x80AD19C8u /* 0x80000001 (rodata, by use) */
#define JD_RO_19E0          0x80AD19E0u /* u32 1 (rodata, by use) */
#define JD_RO_19F0          0x80AD19F0u /* u32 0 (rodata, by use) */
#define JD_RO_1A14          0x80AD1A14u /* 8f (rodata, by use) */
#define JD_RO_1A18          0x80AD1A18u /* 1f (rodata, by use) */
#define JD_RO_1A1C          0x80AD1A1Cu /* -0.125f (rodata, by use) */
#define JD_RO_1A20          0x80AD1A20u /* 16f (rodata, by use) */
#define JD_RO_1A24          0x80AD1A24u /* 2f (rodata, by use) */
#define JD_RO_1A28          0x80AD1A28u /* 10f (rodata, by use) */
#define JD_RO_1A2C          0x80AD1A2Cu /* u32 0 (rodata, by use) */
#define JD_RO_1A30          0x80AD1A30u /* 4.43f (rodata, by use) */
#define JD_RO_1AB0          0x80AD1AB0u /* 6f (rodata, by use) */
#define JD_RO_1AB4          0x80AD1AB4u /* 4.43f (rodata, by use) */
#define JD_RO_1AB8          0x80AD1AB8u /* 0.15f (rodata, by use) */
#define JD_RO_1ABC          0x80AD1ABCu /* 0.25f (rodata, by use) */
#define JD_RO_1AC0          0x80AD1AC0u /* (double) 2^52 + 2^31: the int-to-float constant (rodata, by use) */
#define JD_RO_1AC8          0x80AD1AC8u /* -0.1875f (rodata, by use) */
#define JD_RO_1ACC          0x80AD1ACCu /* -0.5f (rodata, by use) */
#define JD_RO_1AD0          0x80AD1AD0u /* 2.5f (rodata, by use) */
#define JD_RO_1AD8          0x80AD1AD8u /* 0.75f (rodata, by use) */
#define JD_RO_1ADC          0x80AD1ADCu /* -1.5f (rodata, by use) */
#define JD_RO_1AE0          0x80AD1AE0u /* 0.5f (rodata, by use) */
#define JD_RO_1AE4          0x80AD1AE4u /* -0.8125f (rodata, by use) */
#define JD_RO_1AE8          0x80AD1AE8u /* 9f (rodata, by use) */
#define JD_RO_1AF0          0x80AD1AF0u /* 2.5f (rodata, by use) */
#define JD_RO_1AFC          0x80AD1AFCu /* 1.5f (rodata, by use) */
#define JD_RO_1B00          0x80AD1B00u /* 0.8f (rodata, by use) */
#define JD_STR_CARRYUP      0x80AF42ECu /* "daEnJumpdai_c::StateID_CarryUp" */
#define JD_STR_CARRYUPTHROW 0x80AF430Cu /* "daEnJumpdai_c::StateID_CarryUpThrow" */
#define JD_STR_EATOUT       0x80AF4330u /* "daEnJumpdai_c::StateID_EatOut" */
#define JD_STR_MOVE         0x80AF42D0u /* "daEnJumpdai_c::StateID_Move" */
#define JD_VTABLE           0x80AF3F54u /* daEnJumpdai_c's vtable */
#define JP_BSS_7218         0x80B17218u /* (bss, by use) */
#define JP_BSS_7228         0x80B17228u /* (bss, by use) */
#define JP_BSS_7234         0x80B17234u /* (bss, by use) */
#define JP_BSS_7238         0x80B17238u /* (bss, by use) */
#define JP_BSS_723C         0x80B1723Cu /* (bss, by use) */
#define JP_BSS_7240         0x80B17240u /* (bss, by use) */
#define JP_BSS_7244         0x80B17244u /* (bss, by use) */
#define JP_BSS_7248         0x80B17248u /* (bss, by use) */
#define JP_BSS_724C         0x80B1724Cu /* (bss, by use) */
#define JP_BSS_7250         0x80B17250u /* (bss, by use) */
#define JP_BSS_7254         0x80B17254u /* (bss, by use) */
#define JP_BSS_7258         0x80B17258u /* (bss, by use) */
#define JP_BSS_7268         0x80B17268u /* (bss, by use) */
#define JP_BSS_7274         0x80B17274u /* (bss, by use) */
#define JP_BSS_7278         0x80B17278u /* (bss, by use) */
#define JP_BSS_727C         0x80B1727Cu /* (bss, by use) */
#define JP_BSS_7280         0x80B17280u /* (bss, by use) */
#define JP_BSS_7284         0x80B17284u /* (bss, by use) */
#define JP_BSS_7288         0x80B17288u /* (bss, by use) */
#define JP_BSS_728C         0x80B1728Cu /* (bss, by use) */
#define JP_BSS_7290         0x80B17290u /* (bss, by use) */
#define JP_BSS_7294         0x80B17294u /* (bss, by use) */
#define JP_BSS_7298         0x80B17298u /* (bss, by use) */
#define JP_BSS_72A8         0x80B172A8u /* (bss, by use) */
#define JP_BSS_72B4         0x80B172B4u /* (bss, by use) */
#define JP_BSS_72B8         0x80B172B8u /* (bss, by use) */
#define JP_BSS_72BC         0x80B172BCu /* (bss, by use) */
#define JP_BSS_72C0         0x80B172C0u /* (bss, by use) */
#define JP_BSS_72C4         0x80B172C4u /* (bss, by use) */
#define JP_BSS_72C8         0x80B172C8u /* (bss, by use) */
#define JP_BSS_72CC         0x80B172CCu /* (bss, by use) */
#define JP_BSS_72D0         0x80B172D0u /* (bss, by use) */
#define JP_BSS_72D4         0x80B172D4u /* (bss, by use) */
#define JP_BSS_72D8         0x80B172D8u /* (bss, by use) */
#define JP_BSS_72E8         0x80B172E8u /* (bss, by use) */
#define JP_BSS_72F4         0x80B172F4u /* (bss, by use) */
#define JP_BSS_72F8         0x80B172F8u /* (bss, by use) */
#define JP_BSS_72FC         0x80B172FCu /* (bss, by use) */
#define JP_BSS_7300         0x80B17300u /* (bss, by use) */
#define JP_BSS_7304         0x80B17304u /* (bss, by use) */
#define JP_BSS_7308         0x80B17308u /* (bss, by use) */
#define JP_BSS_730C         0x80B1730Cu /* (bss, by use) */
#define JP_BSS_7310         0x80B17310u /* (bss, by use) */
#define JP_BSS_7314         0x80B17314u /* (bss, by use) */
#define JP_BSS_7318         0x80B17318u /* (bss, by use) */
#define JP_BSS_7328         0x80B17328u /* (bss, by use) */
#define JP_BSS_7334         0x80B17334u /* (bss, by use) */
#define JP_BSS_7338         0x80B17338u /* (bss, by use) */
#define JP_BSS_733C         0x80B1733Cu /* (bss, by use) */
#define JP_BSS_7340         0x80B17340u /* (bss, by use) */
#define JP_BSS_7344         0x80B17344u /* (bss, by use) */
#define JP_BSS_7348         0x80B17348u /* (bss, by use) */
#define JP_BSS_734C         0x80B1734Cu /* (bss, by use) */
#define JP_BSS_7350         0x80B17350u /* (bss, by use) */
#define JP_BSS_7354         0x80B17354u /* (bss, by use) */
#define JP_BSS_7358         0x80B17358u /* (bss, by use) */
#define JP_BSS_7364         0x80B17364u /* (bss, by use) */
#define JP_BSS_7370         0x80B17370u /* (bss, by use) */
#define JP_BSS_7374         0x80B17374u /* (bss, by use) */
#define JP_BSS_7378         0x80B17378u /* (bss, by use) */
#define JP_BSS_737C         0x80B1737Cu /* (bss, by use) */
#define JP_BSS_7380         0x80B17380u /* (bss, by use) */
#define JP_BSS_7384         0x80B17384u /* (bss, by use) */
#define JP_BSS_7388         0x80B17388u /* (bss, by use) */
#define JP_BSS_738C         0x80B1738Cu /* (bss, by use) */
#define JP_BSS_7390         0x80B17390u /* (bss, by use) */
#define JP_BSS_7394         0x80B17394u /* (bss, by use) */
#define JP_BSS_7398         0x80B17398u /* (bss, by use) */
#define JP_BSS_73A4         0x80B173A4u /* (bss, by use) */
#define JP_BSS_73B0         0x80B173B0u /* (bss, by use) */
#define JP_BSS_73B4         0x80B173B4u /* (bss, by use) */
#define JP_BSS_73B8         0x80B173B8u /* (bss, by use) */
#define JP_BSS_73BC         0x80B173BCu /* (bss, by use) */
#define JP_BSS_73C0         0x80B173C0u /* (bss, by use) */
#define JP_BSS_73C4         0x80B173C4u /* (bss, by use) */
#define JP_BSS_73C8         0x80B173C8u /* (bss, by use) */
#define JP_BSS_73CC         0x80B173CCu /* (bss, by use) */
#define JP_BSS_73D0         0x80B173D0u /* (bss, by use) */
#define JP_BSS_73D4         0x80B173D4u /* (bss, by use) */
#define JP_BSS_73D8         0x80B173D8u /* (bss, by use) */
#define JP_BSS_73E4         0x80B173E4u /* (bss, by use) */
#define JP_BSS_73F0         0x80B173F0u /* (bss, by use) */
#define JP_BSS_73F4         0x80B173F4u /* (bss, by use) */
#define JP_BSS_73F8         0x80B173F8u /* (bss, by use) */
#define JP_BSS_73FC         0x80B173FCu /* (bss, by use) */
#define JP_BSS_7400         0x80B17400u /* (bss, by use) */
#define JP_BSS_7404         0x80B17404u /* (bss, by use) */
#define JP_BSS_7408         0x80B17408u /* (bss, by use) */
#define JP_BSS_740C         0x80B1740Cu /* (bss, by use) */
#define JP_BSS_7410         0x80B17410u /* (bss, by use) */
#define JP_BSS_7414         0x80B17414u /* (bss, by use) */
#define JP_DATA_43C4        0x80AF43C4u /* "Wm_mr_softhit" (data, by use) */
#define JP_DATA_43D4        0x80AF43D4u /* "g3d/pukupuku.brres" (data, by use) */
#define JP_DATA_43E8        0x80AF43E8u /* "pukupuku" (data, by use) */
#define JP_DATA_43F4        0x80AF43F4u /* "swim" (data, by use) */
#define JP_DATA_474C        0x80AF474Cu /* (data, by use) */
#define JP_DATA_4750        0x80AF4750u /* (data, by use) */
#define JP_DATA_4754        0x80AF4754u /* (data, by use) */
#define JP_DATA_4758        0x80AF4758u /* (data, by use) */
#define JP_DATA_475C        0x80AF475Cu /* (data, by use) */
#define JP_DATA_4760        0x80AF4760u /* (data, by use) */
#define JP_DATA_4764        0x80AF4764u /* (data, by use) */
#define JP_DATA_4768        0x80AF4768u /* (data, by use) */
#define JP_DATA_476C        0x80AF476Cu /* (data, by use) */
#define JP_DATA_4770        0x80AF4770u /* (data, by use) */
#define JP_DATA_4774        0x80AF4774u /* (data, by use) */
#define JP_DATA_4778        0x80AF4778u /* (data, by use) */
#define JP_DATA_477C        0x80AF477Cu /* (data, by use) */
#define JP_DATA_4780        0x80AF4780u /* (data, by use) */
#define JP_DATA_4784        0x80AF4784u /* (data, by use) */
#define JP_DATA_4788        0x80AF4788u /* (data, by use) */
#define JP_DATA_478C        0x80AF478Cu /* (data, by use) */
#define JP_DATA_4790        0x80AF4790u /* (data, by use) */
#define JP_DATA_4794        0x80AF4794u /* (data, by use) */
#define JP_DATA_4798        0x80AF4798u /* (data, by use) */
#define JP_DATA_479C        0x80AF479Cu /* (data, by use) */
#define JP_DATA_47A0        0x80AF47A0u /* (data, by use) */
#define JP_DATA_47A4        0x80AF47A4u /* (data, by use) */
#define JP_DATA_47A8        0x80AF47A8u /* (data, by use) */
#define JP_DATA_47AC        0x80AF47ACu /* (data, by use) */
#define JP_DATA_47B0        0x80AF47B0u /* (data, by use) */
#define JP_DATA_47B4        0x80AF47B4u /* (data, by use) */
#define JP_DATA_48C8        0x80AF48C8u /* (data, by use) */
#define JP_DATA_48FC        0x80AF48FCu /* (data, by use) */
#define JP_DATA_5DC0        0x80AD5DC0u /* (data, by use) */
#define JP_PROFILE          0x80AF43B8u /* the profile EN_JUMPPUKU (id 191, its build first) and the unit's data after it */
#define JP_PTMF             0x80AF4698u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define JP_RO_1B20          0x80AD1B20u /* 0xFFFFFFFF (rodata, by use) */
#define JP_RO_1B30          0x80AD1B30u /* u32 0 (rodata, by use) */
#define JP_RO_1B54          0x80AD1B54u /* u32 0 (rodata, by use) */
#define JP_RO_1B60          0x80AD1B60u /* u32 0 (rodata, by use) */
#define JP_RO_1B70          0x80AD1B70u /* 2f (rodata, by use) */
#define JP_RO_1B88          0x80AD1B88u /* 1f (rodata, by use) */
#define JP_RO_1B90          0x80AD1B90u /* 1f (rodata, by use) */
#define JP_RO_1B94          0x80AD1B94u /* u32 0 (rodata, by use) */
#define JP_RO_1B98          0x80AD1B98u /* 3.2815f (rodata, by use) */
#define JP_RO_1BA0          0x80AD1BA0u /* u32 0 (rodata, by use) */
#define JP_RO_1BC0          0x80AD1BC0u /* 5500f (rodata, by use) */
#define JP_RO_1BC8          0x80AD1BC8u /* u32 0 (rodata, by use) */
#define JP_RO_1BCC          0x80AD1BCCu /* 3f (rodata, by use) */
#define JP_RO_1BD0          0x80AD1BD0u /* -4f (rodata, by use) */
#define JP_RO_1BD4          0x80AD1BD4u /* -0.1875f (rodata, by use) */
#define JP_RO_1BD8          0x80AD1BD8u /* 0x80357D74 (rodata, by use) */
#define JP_RO_1BDC          0x80AD1BDCu /* 0xFFFFFFFF (rodata, by use) */
#define JP_RO_1BE0          0x80AD1BE0u /* 0xFFFFFFFF (rodata, by use) */
#define JP_RO_1BE4          0x80AD1BE4u /* u32 0 (rodata, by use) */
#define JP_RO_1BE8          0x80AD1BE8u /* 6f (rodata, by use) */
#define JP_RO_1BEC          0x80AD1BECu /* -6f (rodata, by use) */
#define JP_RO_1BF0          0x80AD1BF0u /* (double) 2^52 + 2^31: the int-to-float constant (rodata, by use) */
#define JP_RO_1BF8          0x80AD1BF8u /* 0.5f (rodata, by use) */
#define JP_RO_1C00          0x80AD1C00u /* u32 0 (rodata, by use) */
#define JP_RO_1C20          0x80AD1C20u /* 12f (rodata, by use) */
#define JP_RO_1C24          0x80AD1C24u /* -1.5f (rodata, by use) */
#define JP_RO_1C28          0x80AD1C28u /* 4f (rodata, by use) */
#define JP_RO_1C2C          0x80AD1C2Cu /* -4f (rodata, by use) */
#define JP_RO_1C30          0x80AD1C30u /* 0.2f (rodata, by use) */
#define JP_RO_1C34          0x80AD1C34u /* -0.1875f (rodata, by use) */
#define JP_RO_1C38          0x80AD1C38u /* 0.0625f (rodata, by use) */
#define JP_RO_1C44          0x80AD1C44u /* 2f (rodata, by use) */
#define JP_RO_1C48          0x80AD1C48u /* 0.125f (rodata, by use) */
#define JP_RO_1C4C          0x80AD1C4Cu /* 0.25f (rodata, by use) */
#define JP_RO_1C50          0x80AD1C50u /* 0.375f (rodata, by use) */
#define JP_RO_1C54          0x80AD1C54u /* -0.375f (rodata, by use) */
#define JP_RO_1C58          0x80AD1C58u /* 1.5f (rodata, by use) */
#define JP_RO_1C5C          0x80AD1C5Cu /* 2.5f (rodata, by use) */
#define JP_RO_1C60          0x80AD1C60u /* -2f (rodata, by use) */
#define JP_RO_1C64          0x80AD1C64u /* 4.875f (rodata, by use) */
#define JP_RO_1C68          0x80AD1C68u /* -1f (rodata, by use) */
#define JP_RO_1C6C          0x80AD1C6Cu /* 7f (rodata, by use) */
#define JP_RO_1C70          0x80AD1C70u /* 4.68617e-10f (rodata, by use) */
#define JP_RO_1C74          0x80AD1C74u /* -7f (rodata, by use) */
#define JP_RO_1C78          0x80AD1C78u /* 1.75f (rodata, by use) */
#define JP_RO_1C80          0x80AD1C80u /* 8f (rodata, by use) */
#define JP_RO_1C84          0x80AD1C84u /* 96f (rodata, by use) */
#define JP_RO_1C88          0x80AD1C88u /* 2.5f (rodata, by use) */
#define JP_RO_1C90          0x80AD1C90u /* 0.5f (rodata, by use) */
#define JP_RO_1C98          0x80AD1C98u /* 0x1000F000 (rodata, by use) */
#define JP_RO_1C9C          0x80AD1C9Cu /* 0x0C00F400 (rodata, by use) */
#define JP_RO_1CA0          0x80AD1CA0u /* 0.8f (rodata, by use) */
#define JP_RO_1CA4          0x80AD1CA4u /* 3f (rodata, by use) */
#define JP_STR_DIEOTHER     0x80AF4864u /* "daEnJumpPuku_c::StateID_DieOther" */
#define JP_STR_EATOUT       0x80AF48A8u /* "daEnJumpPuku_c::StateID_EatOut" */
#define JP_STR_HITSPIN      0x80AF4888u /* "daEnJumpPuku_c::StateID_HitSpin" */
#define JP_STR_HITSPINDOWN  0x80AF4840u /* "daEnJumpPuku_c::StateID_HitSpinDown" */
#define JP_STR_JUMP         0x80AF4820u /* "daEnJumpPuku_c::StateID_Jump" */
#define JP_STR_JUMPREARY    0x80AF47FCu /* "daEnJumpPuku_c::StateID_JumpReary" */
#define JP_STR_JUMPWAIT     0x80AF47D8u /* "daEnJumpPuku_c::StateID_JumpWait" */
#define JP_STR_SWIM         0x80AF47B8u /* "daEnJumpPuku_c::StateID_Swim" */
#define JP_VTABLE           0x80AF4400u /* daEnJumpPuku_c's vtable */
#define KNB_BSS_7418        0x80B17418u /* (bss, by use) */
#define KNB_BSS_7428        0x80B17428u /* (bss, by use) */
#define KNB_BSS_7434        0x80B17434u /* (bss, by use) */
#define KNB_BSS_7438        0x80B17438u /* (bss, by use) */
#define KNB_BSS_743C        0x80B1743Cu /* (bss, by use) */
#define KNB_BSS_7440        0x80B17440u /* (bss, by use) */
#define KNB_BSS_7444        0x80B17444u /* (bss, by use) */
#define KNB_BSS_7448        0x80B17448u /* (bss, by use) */
#define KNB_BSS_744C        0x80B1744Cu /* (bss, by use) */
#define KNB_BSS_7450        0x80B17450u /* (bss, by use) */
#define KNB_BSS_7454        0x80B17454u /* (bss, by use) */
#define KNB_BSS_7458        0x80B17458u /* (bss, by use) */
#define KNB_BSS_7468        0x80B17468u /* (bss, by use) */
#define KNB_BSS_7474        0x80B17474u /* (bss, by use) */
#define KNB_BSS_7478        0x80B17478u /* (bss, by use) */
#define KNB_BSS_747C        0x80B1747Cu /* (bss, by use) */
#define KNB_BSS_7480        0x80B17480u /* (bss, by use) */
#define KNB_BSS_7484        0x80B17484u /* (bss, by use) */
#define KNB_BSS_7488        0x80B17488u /* (bss, by use) */
#define KNB_BSS_748C        0x80B1748Cu /* (bss, by use) */
#define KNB_BSS_7490        0x80B17490u /* (bss, by use) */
#define KNB_BSS_7494        0x80B17494u /* (bss, by use) */
#define KNB_BSS_7498        0x80B17498u /* (bss, by use) */
#define KNB_BSS_74A8        0x80B174A8u /* (bss, by use) */
#define KNB_BSS_74B4        0x80B174B4u /* (bss, by use) */
#define KNB_BSS_74B8        0x80B174B8u /* (bss, by use) */
#define KNB_BSS_74BC        0x80B174BCu /* (bss, by use) */
#define KNB_BSS_74C0        0x80B174C0u /* (bss, by use) */
#define KNB_BSS_74C4        0x80B174C4u /* (bss, by use) */
#define KNB_BSS_74C8        0x80B174C8u /* (bss, by use) */
#define KNB_BSS_74CC        0x80B174CCu /* (bss, by use) */
#define KNB_BSS_74D0        0x80B174D0u /* (bss, by use) */
#define KNB_BSS_74D4        0x80B174D4u /* (bss, by use) */
#define KNB_BSS_74D8        0x80B174D8u /* (bss, by use) */
#define KNB_BSS_74E8        0x80B174E8u /* (bss, by use) */
#define KNB_BSS_74F4        0x80B174F4u /* (bss, by use) */
#define KNB_BSS_74F8        0x80B174F8u /* (bss, by use) */
#define KNB_BSS_74FC        0x80B174FCu /* (bss, by use) */
#define KNB_BSS_7500        0x80B17500u /* (bss, by use) */
#define KNB_BSS_7504        0x80B17504u /* (bss, by use) */
#define KNB_BSS_7508        0x80B17508u /* (bss, by use) */
#define KNB_BSS_750C        0x80B1750Cu /* (bss, by use) */
#define KNB_BSS_7510        0x80B17510u /* (bss, by use) */
#define KNB_BSS_7514        0x80B17514u /* (bss, by use) */
#define KNB_BSS_7518        0x80B17518u /* (bss, by use) */
#define KNB_BSS_7524        0x80B17524u /* (bss, by use) */
#define KNB_BSS_7530        0x80B17530u /* (bss, by use) */
#define KNB_BSS_7534        0x80B17534u /* (bss, by use) */
#define KNB_BSS_7538        0x80B17538u /* (bss, by use) */
#define KNB_BSS_753C        0x80B1753Cu /* (bss, by use) */
#define KNB_BSS_7540        0x80B17540u /* (bss, by use) */
#define KNB_BSS_7544        0x80B17544u /* (bss, by use) */
#define KNB_BSS_7548        0x80B17548u /* (bss, by use) */
#define KNB_BSS_754C        0x80B1754Cu /* (bss, by use) */
#define KNB_BSS_7550        0x80B17550u /* (bss, by use) */
#define KNB_BSS_7554        0x80B17554u /* (bss, by use) */
#define KNB_BSS_7558        0x80B17558u /* (bss, by use) */
#define KNB_BSS_7564        0x80B17564u /* (bss, by use) */
#define KNB_BSS_7570        0x80B17570u /* (bss, by use) */
#define KNB_BSS_7574        0x80B17574u /* (bss, by use) */
#define KNB_BSS_7578        0x80B17578u /* (bss, by use) */
#define KNB_BSS_757C        0x80B1757Cu /* (bss, by use) */
#define KNB_BSS_7580        0x80B17580u /* (bss, by use) */
#define KNB_BSS_7584        0x80B17584u /* (bss, by use) */
#define KNB_BSS_7588        0x80B17588u /* (bss, by use) */
#define KNB_BSS_758C        0x80B1758Cu /* (bss, by use) */
#define KNB_BSS_7590        0x80B17590u /* (bss, by use) */
#define KNB_BSS_7594        0x80B17594u /* (bss, by use) */
#define KNB_DATA_4C94       0x80AF4C94u /* "g3d/kanibo.brres" (data, by use) */
#define KNB_DATA_4CA8       0x80AF4CA8u /* "kanibo" (data, by use) */
#define KNB_DATA_4CB0       0x80AF4CB0u /* "kanibo_rock" (data, by use) */
#define KNB_DATA_4CBC       0x80AF4CBCu /* "wait_L" (data, by use) */
#define KNB_DATA_4CC4       0x80AF4CC4u /* "wait_R" (data, by use) */
#define KNB_DATA_4D00       0x80AF4D00u /* (data, by use) */
#define KNB_DATA_4D48       0x80AF4D48u /* (data, by use) */
#define KNB_DATA_5088       0x80AF5088u /* (data, by use) */
#define KNB_DATA_508C       0x80AF508Cu /* (data, by use) */
#define KNB_DATA_5090       0x80AF5090u /* (data, by use) */
#define KNB_DATA_5094       0x80AF5094u /* (data, by use) */
#define KNB_DATA_5098       0x80AF5098u /* (data, by use) */
#define KNB_DATA_509C       0x80AF509Cu /* (data, by use) */
#define KNB_DATA_50A0       0x80AF50A0u /* (data, by use) */
#define KNB_DATA_50A4       0x80AF50A4u /* (data, by use) */
#define KNB_DATA_50A8       0x80AF50A8u /* (data, by use) */
#define KNB_DATA_50AC       0x80AF50ACu /* (data, by use) */
#define KNB_DATA_50B0       0x80AF50B0u /* (data, by use) */
#define KNB_DATA_50B4       0x80AF50B4u /* (data, by use) */
#define KNB_DATA_50B8       0x80AF50B8u /* (data, by use) */
#define KNB_DATA_50BC       0x80AF50BCu /* (data, by use) */
#define KNB_DATA_50C0       0x80AF50C0u /* (data, by use) */
#define KNB_DATA_50C4       0x80AF50C4u /* (data, by use) */
#define KNB_DATA_50C8       0x80AF50C8u /* (data, by use) */
#define KNB_DATA_50CC       0x80AF50CCu /* (data, by use) */
#define KNB_DATA_5188       0x80AF5188u /* (data, by use) */
#define KNB_DATA_51BC       0x80AF51BCu /* (data, by use) */
#define KNB_DATA_5DC0       0x80AD5DC0u /* (data, by use) */
#define KNB_PROFILE         0x80AF4C88u /* the profile EN_KANIBO (id 286, its build first) and the unit's data after it */
#define KNB_PTMF            0x80AF4FF8u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define KNB_RO_1D78         0x80AD1D78u /* 0xFFFFFFFF (rodata, by use) */
#define KNB_RO_1DA0         0x80AD1DA0u /* 1f (rodata, by use) */
#define KNB_RO_1DA4         0x80AD1DA4u /* 3.45f (rodata, by use) */
#define KNB_RO_1DA8         0x80AD1DA8u /* 1.3f (rodata, by use) */
#define KNB_RO_1DAC         0x80AD1DACu /* 0.03125f (rodata, by use) */
#define KNB_RO_1DB0         0x80AD1DB0u /* -0.1875f (rodata, by use) */
#define KNB_RO_1DB4         0x80AD1DB4u /* -0.2f (rodata, by use) */
#define KNB_RO_1DBC         0x80AD1DBCu /* 80f (rodata, by use) */
#define KNB_RO_1DC0         0x80AD1DC0u /* u32 0 (rodata, by use) */
#define KNB_RO_1DC4         0x80AD1DC4u /* u32 0 (rodata, by use) */
#define KNB_RO_1DC8         0x80AD1DC8u /* 32f (rodata, by use) */
#define KNB_RO_1DCC         0x80AD1DCCu /* 32f (rodata, by use) */
#define KNB_RO_1DD0         0x80AD1DD0u /* u32 0 (rodata, by use) */
#define KNB_RO_1DF4         0x80AD1DF4u /* u32 0 (rodata, by use) */
#define KNB_RO_1E00         0x80AD1E00u /* u32 0 (rodata, by use) */
#define KNB_RO_1E0C         0x80AD1E0Cu /* u32 0 (rodata, by use) */
#define KNB_RO_1E10         0x80AD1E10u /* 8f (rodata, by use) */
#define KNB_RO_1E14         0x80AD1E14u /* 1f (rodata, by use) */
#define KNB_RO_1E18         0x80AD1E18u /* -4f (rodata, by use) */
#define KNB_RO_1E1C         0x80AD1E1Cu /* 1.35f (rodata, by use) */
#define KNB_RO_1E20         0x80AD1E20u /* 1.25f (rodata, by use) */
#define KNB_RO_1E24         0x80AD1E24u /* 2.5f (rodata, by use) */
#define KNB_RO_1E28         0x80AD1E28u /* 4f (rodata, by use) */
#define KNB_RO_1E2C         0x80AD1E2Cu /* 12f (rodata, by use) */
#define KNB_RO_1E30         0x80AD1E30u /* 100f (rodata, by use) */
#define KNB_RO_1E34         0x80AD1E34u /* 2f (rodata, by use) */
#define KNB_RO_1E38         0x80AD1E38u /* 216f (rodata, by use) */
#define KNB_RO_1E3C         0x80AD1E3Cu /* 34f (rodata, by use) */
#define KNB_RO_1E40         0x80AD1E40u /* 96f (rodata, by use) */
#define KNB_RO_1E44         0x80AD1E44u /* u32 0 (rodata, by use) */
#define KNB_RO_1E58         0x80AD1E58u /* 16f (rodata, by use) */
#define KNB_RO_1E5C         0x80AD1E5Cu /* 17f (rodata, by use) */
#define KNB_RO_1E60         0x80AD1E60u /* 43f (rodata, by use) */
#define KNB_RO_1E68         0x80AD1E68u /* -16f (rodata, by use) */
#define KNB_RO_1E70         0x80AD1E70u /* 24f (rodata, by use) */
#define KNB_RO_1E74         0x80AD1E74u /* 3.2815f (rodata, by use) */
#define KNB_STR_BACKMOVE    0x80AF5128u /* "daEnKanibo_c::StateID_BackMove" */
#define KNB_STR_DIEFALL     0x80AF5168u /* "daEnKanibo_c::StateID_DieFall" */
#define KNB_STR_DIEFUMI     0x80AF5148u /* "daEnKanibo_c::StateID_DieFumi" */
#define KNB_STR_JUMP        0x80AF510Cu /* "daEnKanibo_c::StateID_Jump" */
#define KNB_STR_ROCKUP      0x80AF50ECu /* "daEnKanibo_c::StateID_RockUp" */
#define KNB_STR_WAIT        0x80AF50D0u /* "daEnKanibo_c::StateID_Wait" */
#define KNB_VTABLE          0x80AF4D60u /* daEnKanibo_c's vtable */
#define KNT_DATA_51FC       0x80AF51FCu /* "g3d/kanibo.brres" (data, by use) */
#define KNT_DATA_5210       0x80AF5210u /* "kanibo" (data, by use) */
#define KNT_DATA_5218       0x80AF5218u /* "kanibo_rock" (data, by use) */
#define KNT_DATA_5224       0x80AF5224u /* "Wm_ob_cmnboxsmoke" (data, by use) */
#define KNT_DATA_5238       0x80AF5238u /* "Wm_ob_cmnboxgrain" (data, by use) */
#define KNT_DATA_524C       0x80AF524Cu /* "Wm_ob_cmnrockpiece" (data, by use) */
#define KNT_PROFILE         0x80AF51F0u /* the profile EN_KANITAMA (id 287, its build first) and the unit's data after it */
#define KNT_RO_1E80         0x80AD1E80u /* 0xFFFFFFFF (rodata, by use) */
#define KNT_RO_1E84         0x80AD1E84u /* u32 0 (rodata, by use) */
#define KNT_RO_1EA8         0x80AD1EA8u /* u32 1 (rodata, by use) */
#define KNT_RO_1EB8         0x80AD1EB8u /* u32 0 (rodata, by use) */
#define KNT_RO_1EC8         0x80AD1EC8u /* 1.5f (rodata, by use) */
#define KNT_RO_1ED0         0x80AD1ED0u /* u32 0 (rodata, by use) */
#define KNT_RO_1ED4         0x80AD1ED4u /* u32 0 (rodata, by use) */
#define KNT_RO_1ED8         0x80AD1ED8u /* 32f (rodata, by use) */
#define KNT_RO_1EDC         0x80AD1EDCu /* 32f (rodata, by use) */
#define KNT_RO_1EE0         0x80AD1EE0u /* 1f (rodata, by use) */
#define KNT_RO_1EE4         0x80AD1EE4u /* -0.1875f (rodata, by use) */
#define KNT_RO_1EE8         0x80AD1EE8u /* -4f (rodata, by use) */
#define KNT_RO_1EEC         0x80AD1EECu /* u32 0 (rodata, by use) */
#define KNT_RO_1EF0         0x80AD1EF0u /* 0.3f (rodata, by use) */
#define KNT_RO_1EF8         0x80AD1EF8u /* 3f (rodata, by use) */
#define KNT_RO_1F00         0x80AD1F00u /* 8f (rodata, by use) */
#define KNT_VTABLE          0x80AF5260u /* daEnKanitama_c's vtable */
#define KRH_BSS_76E8        0x80B176E8u /* (bss, by use) */
#define KRH_BSS_77D8        0x80B177D8u /* (bss, by use) */
#define KRH_BSS_77E8        0x80B177E8u /* (bss, by use) */
#define KRH_BSS_77F4        0x80B177F4u /* (bss, by use) */
#define KRH_BSS_77F8        0x80B177F8u /* (bss, by use) */
#define KRH_BSS_77FC        0x80B177FCu /* (bss, by use) */
#define KRH_BSS_7800        0x80B17800u /* (bss, by use) */
#define KRH_BSS_7804        0x80B17804u /* (bss, by use) */
#define KRH_BSS_7808        0x80B17808u /* (bss, by use) */
#define KRH_BSS_780C        0x80B1780Cu /* (bss, by use) */
#define KRH_BSS_7810        0x80B17810u /* (bss, by use) */
#define KRH_BSS_7814        0x80B17814u /* (bss, by use) */
#define KRH_BSS_7818        0x80B17818u /* (bss, by use) */
#define KRH_BSS_7828        0x80B17828u /* (bss, by use) */
#define KRH_BSS_7834        0x80B17834u /* (bss, by use) */
#define KRH_BSS_7838        0x80B17838u /* (bss, by use) */
#define KRH_BSS_783C        0x80B1783Cu /* (bss, by use) */
#define KRH_BSS_7840        0x80B17840u /* (bss, by use) */
#define KRH_BSS_7844        0x80B17844u /* (bss, by use) */
#define KRH_BSS_7848        0x80B17848u /* (bss, by use) */
#define KRH_BSS_784C        0x80B1784Cu /* (bss, by use) */
#define KRH_BSS_7850        0x80B17850u /* (bss, by use) */
#define KRH_BSS_7854        0x80B17854u /* (bss, by use) */
#define KRH_BSS_7858        0x80B17858u /* (bss, by use) */
#define KRH_BSS_7868        0x80B17868u /* (bss, by use) */
#define KRH_BSS_7874        0x80B17874u /* (bss, by use) */
#define KRH_BSS_7878        0x80B17878u /* (bss, by use) */
#define KRH_BSS_787C        0x80B1787Cu /* (bss, by use) */
#define KRH_BSS_7880        0x80B17880u /* (bss, by use) */
#define KRH_BSS_7884        0x80B17884u /* (bss, by use) */
#define KRH_BSS_7888        0x80B17888u /* (bss, by use) */
#define KRH_BSS_788C        0x80B1788Cu /* (bss, by use) */
#define KRH_BSS_7890        0x80B17890u /* (bss, by use) */
#define KRH_BSS_7894        0x80B17894u /* (bss, by use) */
#define KRH_BSS_7898        0x80B17898u /* (bss, by use) */
#define KRH_BSS_78A8        0x80B178A8u /* (bss, by use) */
#define KRH_BSS_78B4        0x80B178B4u /* (bss, by use) */
#define KRH_BSS_78B8        0x80B178B8u /* (bss, by use) */
#define KRH_BSS_78BC        0x80B178BCu /* (bss, by use) */
#define KRH_BSS_78C0        0x80B178C0u /* (bss, by use) */
#define KRH_BSS_78C4        0x80B178C4u /* (bss, by use) */
#define KRH_BSS_78C8        0x80B178C8u /* (bss, by use) */
#define KRH_BSS_78CC        0x80B178CCu /* (bss, by use) */
#define KRH_BSS_78D0        0x80B178D0u /* (bss, by use) */
#define KRH_BSS_78D4        0x80B178D4u /* (bss, by use) */
#define KRH_BSS_78D8        0x80B178D8u /* (bss, by use) */
#define KRH_BSS_78E8        0x80B178E8u /* (bss, by use) */
#define KRH_BSS_78F4        0x80B178F4u /* (bss, by use) */
#define KRH_BSS_78F8        0x80B178F8u /* (bss, by use) */
#define KRH_BSS_78FC        0x80B178FCu /* (bss, by use) */
#define KRH_BSS_7900        0x80B17900u /* (bss, by use) */
#define KRH_BSS_7904        0x80B17904u /* (bss, by use) */
#define KRH_BSS_7908        0x80B17908u /* (bss, by use) */
#define KRH_BSS_790C        0x80B1790Cu /* (bss, by use) */
#define KRH_BSS_7910        0x80B17910u /* (bss, by use) */
#define KRH_BSS_7914        0x80B17914u /* (bss, by use) */
#define KRH_DATA_5B88       0x80AF5B88u /* "g3d/karon.brres" (data, by use) */
#define KRH_DATA_5B98       0x80AF5B98u /* "karon" (data, by use) */
#define KRH_DATA_5BA0       0x80AF5BA0u /* "karon_head" (data, by use) */
#define KRH_DATA_5BAC       0x80AF5BACu /* "head_anim" (data, by use) */
#define KRH_DATA_5BB8       0x80AF5BB8u /* "Wm_en_landsmoke_s" (data, by use) */
#define KRH_DATA_5DC0       0x80AD5DC0u /* (data, by use) */
#define KRH_DATA_5FCC       0x80AF5FCCu /* (data, by use) */
#define KRH_PROFILE         0x80AF5B78u /* the profile EN_KARON_HEAD (id 165, its build first) and the unit's data after it */
#define KRH_PTMF            0x80AF5E68u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define KRH_RO_20C8         0x80AD20C8u /* 0xFFFFFFFF (rodata, by use) */
#define KRH_RO_20D8         0x80AD20D8u /* 0x0400FC00 (rodata, by use) */
#define KRH_RO_20DC         0x80AD20DCu /* u32 0 (rodata, by use) */
#define KRH_RO_20E8         0x80AD20E8u /* -0f (rodata, by use) */
#define KRH_RO_20F4         0x80AD20F4u /* u32 0 (rodata, by use) */
#define KRH_RO_2100         0x80AD2100u /* 1f (rodata, by use) */
#define KRH_RO_2104         0x80AD2104u /* 8f (rodata, by use) */
#define KRH_RO_2108         0x80AD2108u /* 1.5f (rodata, by use) */
#define KRH_RO_210C         0x80AD210Cu /* 10f (rodata, by use) */
#define KRH_RO_2110         0x80AD2110u /* u32 0 (rodata, by use) */
#define KRH_RO_2114         0x80AD2114u /* 32f (rodata, by use) */
#define KRH_RO_2118         0x80AD2118u /* 2f (rodata, by use) */
#define KRH_RO_2120         0x80AD2120u /* u32 0 (rodata, by use) */
#define KRH_RO_2124         0x80AD2124u /* u32 0 (rodata, by use) */
#define KRH_RO_2128         0x80AD2128u /* u32 0 (rodata, by use) */
#define KRH_RO_212C         0x80AD212Cu /* u32 0 (rodata, by use) */
#define KRH_RO_2130         0x80AD2130u /* 0x80357BF4 (rodata, by use) */
#define KRH_RO_2134         0x80AD2134u /* 0xFFFFFFFF (rodata, by use) */
#define KRH_RO_2138         0x80AD2138u /* 0xFFFFFFFF (rodata, by use) */
#define KRH_RO_213C         0x80AD213Cu /* 0x00320000 (rodata, by use) */
#define KRH_RO_2140         0x80AD2140u /* 5500f (rodata, by use) */
#define KRH_RO_2144         0x80AD2144u /* 3.5f (rodata, by use) */
#define KRH_RO_2148         0x80AD2148u /* 1.4f (rodata, by use) */
#define KRH_RO_2150         0x80AD2150u /* (double) 2^52 + 2^31: the int-to-float constant (rodata, by use) */
#define KRH_RO_2158         0x80AD2158u /* 4f (rodata, by use) */
#define KRH_RO_2160         0x80AD2160u /* 0.75f (rodata, by use) */
#define KRH_RO_2168         0x80AD2168u /* 1f (rodata, by use) */
#define KRH_RO_2170         0x80AD2170u /* -4f (rodata, by use) */
#define KRH_RO_2174         0x80AD2174u /* -0.1875f (rodata, by use) */
#define KRH_RO_2178         0x80AD2178u /* 4f (rodata, by use) */
#define KRH_STR_DEAD        0x80AF5F40u /* "daEnKanonHead_c::StateID_Dead" */
#define KRH_STR_DEADWAIT    0x80AF5F1Cu /* "daEnKanonHead_c::StateID_DeadWait" */
#define KRH_STR_SEARCH      0x80AF5F88u /* "daEnKanonHead_c::StateID_Search" */
#define KRH_STR_SEARCHEND   0x80AF5FA8u /* "daEnKanonHead_c::StateID_SearchEnd" */
#define KRH_STR_VIBRATION   0x80AF5F60u /* "daEnKanonHead_c::StateID_Vibration" */
#define KRH_VTABLE          0x80AF5BD0u /* daEnKanonHead_c's vtable */
#define KRP_BSS_7918        0x80B17918u /* (bss, by use) */
#define KRP_BSS_791C        0x80B1791Cu /* (bss, by use) */
#define KRP_BSS_7920        0x80B17920u /* (bss, by use) */
#define KRP_BSS_7924        0x80B17924u /* (bss, by use) */
#define KRP_BSS_7930        0x80B17930u /* (bss, by use) */
#define KRP_BSS_793C        0x80B1793Cu /* (bss, by use) */
#define KRP_BSS_7940        0x80B17940u /* (bss, by use) */
#define KRP_BSS_7944        0x80B17944u /* (bss, by use) */
#define KRP_BSS_7948        0x80B17948u /* (bss, by use) */
#define KRP_BSS_794C        0x80B1794Cu /* (bss, by use) */
#define KRP_BSS_7950        0x80B17950u /* (bss, by use) */
#define KRP_BSS_7954        0x80B17954u /* (bss, by use) */
#define KRP_BSS_7958        0x80B17958u /* (bss, by use) */
#define KRP_BSS_795C        0x80B1795Cu /* (bss, by use) */
#define KRP_BSS_7960        0x80B17960u /* (bss, by use) */
#define KRP_BSS_7970        0x80B17970u /* (bss, by use) */
#define KRP_BSS_797C        0x80B1797Cu /* (bss, by use) */
#define KRP_BSS_7980        0x80B17980u /* (bss, by use) */
#define KRP_BSS_7984        0x80B17984u /* (bss, by use) */
#define KRP_BSS_7988        0x80B17988u /* (bss, by use) */
#define KRP_BSS_798C        0x80B1798Cu /* (bss, by use) */
#define KRP_BSS_7990        0x80B17990u /* (bss, by use) */
#define KRP_BSS_7994        0x80B17994u /* (bss, by use) */
#define KRP_BSS_7998        0x80B17998u /* (bss, by use) */
#define KRP_BSS_799C        0x80B1799Cu /* (bss, by use) */
#define KRP_BSS_79A0        0x80B179A0u /* (bss, by use) */
#define KRP_BSS_79B0        0x80B179B0u /* (bss, by use) */
#define KRP_BSS_79BC        0x80B179BCu /* (bss, by use) */
#define KRP_BSS_79C0        0x80B179C0u /* (bss, by use) */
#define KRP_BSS_79C4        0x80B179C4u /* (bss, by use) */
#define KRP_BSS_79C8        0x80B179C8u /* (bss, by use) */
#define KRP_BSS_79CC        0x80B179CCu /* (bss, by use) */
#define KRP_BSS_79D0        0x80B179D0u /* (bss, by use) */
#define KRP_BSS_79D4        0x80B179D4u /* (bss, by use) */
#define KRP_BSS_79D8        0x80B179D8u /* (bss, by use) */
#define KRP_BSS_79DC        0x80B179DCu /* (bss, by use) */
#define KRP_BSS_79E0        0x80B179E0u /* (bss, by use) */
#define KRP_BSS_79F0        0x80B179F0u /* (bss, by use) */
#define KRP_BSS_79FC        0x80B179FCu /* (bss, by use) */
#define KRP_BSS_7A00        0x80B17A00u /* (bss, by use) */
#define KRP_BSS_7A04        0x80B17A04u /* (bss, by use) */
#define KRP_BSS_7A08        0x80B17A08u /* (bss, by use) */
#define KRP_BSS_7A0C        0x80B17A0Cu /* (bss, by use) */
#define KRP_BSS_7A10        0x80B17A10u /* (bss, by use) */
#define KRP_BSS_7A14        0x80B17A14u /* (bss, by use) */
#define KRP_BSS_7A18        0x80B17A18u /* (bss, by use) */
#define KRP_BSS_7A1C        0x80B17A1Cu /* (bss, by use) */
#define KRP_BSS_7A20        0x80B17A20u /* (bss, by use) */
#define KRP_BSS_7A30        0x80B17A30u /* (bss, by use) */
#define KRP_BSS_7A3C        0x80B17A3Cu /* (bss, by use) */
#define KRP_BSS_7A40        0x80B17A40u /* (bss, by use) */
#define KRP_BSS_7A44        0x80B17A44u /* (bss, by use) */
#define KRP_BSS_7A48        0x80B17A48u /* (bss, by use) */
#define KRP_BSS_7A4C        0x80B17A4Cu /* (bss, by use) */
#define KRP_BSS_7A50        0x80B17A50u /* (bss, by use) */
#define KRP_BSS_7A54        0x80B17A54u /* (bss, by use) */
#define KRP_BSS_7A58        0x80B17A58u /* (bss, by use) */
#define KRP_BSS_7A5C        0x80B17A5Cu /* (bss, by use) */
#define KRP_BSS_7A60        0x80B17A60u /* (bss, by use) */
#define KRP_BSS_7A70        0x80B17A70u /* (bss, by use) */
#define KRP_BSS_7A7C        0x80B17A7Cu /* (bss, by use) */
#define KRP_BSS_7A80        0x80B17A80u /* (bss, by use) */
#define KRP_BSS_7A84        0x80B17A84u /* (bss, by use) */
#define KRP_BSS_7A88        0x80B17A88u /* (bss, by use) */
#define KRP_BSS_7A8C        0x80B17A8Cu /* (bss, by use) */
#define KRP_BSS_7A90        0x80B17A90u /* (bss, by use) */
#define KRP_BSS_7A94        0x80B17A94u /* (bss, by use) */
#define KRP_BSS_7A98        0x80B17A98u /* (bss, by use) */
#define KRP_BSS_7A9C        0x80B17A9Cu /* (bss, by use) */
#define KRP_BSS_7AA0        0x80B17AA0u /* (bss, by use) */
#define KRP_BSS_7AAC        0x80B17AACu /* (bss, by use) */
#define KRP_BSS_7AB8        0x80B17AB8u /* (bss, by use) */
#define KRP_BSS_7ABC        0x80B17ABCu /* (bss, by use) */
#define KRP_BSS_7AC0        0x80B17AC0u /* (bss, by use) */
#define KRP_BSS_7AC4        0x80B17AC4u /* (bss, by use) */
#define KRP_BSS_7AC8        0x80B17AC8u /* (bss, by use) */
#define KRP_BSS_7ACC        0x80B17ACCu /* (bss, by use) */
#define KRP_BSS_7AD0        0x80B17AD0u /* (bss, by use) */
#define KRP_BSS_7AD4        0x80B17AD4u /* (bss, by use) */
#define KRP_BSS_7AD8        0x80B17AD8u /* (bss, by use) */
#define KRP_BSS_7ADC        0x80B17ADCu /* (bss, by use) */
#define KRP_BSS_7AE0        0x80B17AE0u /* (bss, by use) */
#define KRP_BSS_7AEC        0x80B17AECu /* (bss, by use) */
#define KRP_BSS_7AF8        0x80B17AF8u /* (bss, by use) */
#define KRP_BSS_7AFC        0x80B17AFCu /* (bss, by use) */
#define KRP_BSS_7B00        0x80B17B00u /* (bss, by use) */
#define KRP_BSS_7B04        0x80B17B04u /* (bss, by use) */
#define KRP_BSS_7B08        0x80B17B08u /* (bss, by use) */
#define KRP_BSS_7B0C        0x80B17B0Cu /* (bss, by use) */
#define KRP_BSS_7B10        0x80B17B10u /* (bss, by use) */
#define KRP_BSS_7B14        0x80B17B14u /* (bss, by use) */
#define KRP_BSS_7B18        0x80B17B18u /* (bss, by use) */
#define KRP_BSS_7B1C        0x80B17B1Cu /* (bss, by use) */
#define KRP_BSS_7B20        0x80B17B20u /* (bss, by use) */
#define KRP_BSS_7B2C        0x80B17B2Cu /* (bss, by use) */
#define KRP_BSS_7B38        0x80B17B38u /* (bss, by use) */
#define KRP_BSS_7B3C        0x80B17B3Cu /* (bss, by use) */
#define KRP_BSS_7B40        0x80B17B40u /* (bss, by use) */
#define KRP_BSS_7B44        0x80B17B44u /* (bss, by use) */
#define KRP_BSS_7B48        0x80B17B48u /* (bss, by use) */
#define KRP_BSS_7B4C        0x80B17B4Cu /* (bss, by use) */
#define KRP_BSS_7B50        0x80B17B50u /* (bss, by use) */
#define KRP_BSS_7B54        0x80B17B54u /* (bss, by use) */
#define KRP_BSS_7B58        0x80B17B58u /* (bss, by use) */
#define KRP_BSS_7B5C        0x80B17B5Cu /* (bss, by use) */
#define KRP_DATA_5DC0       0x80AD5DC0u /* (data, by use) */
#define KRP_DATA_6040       0x80AF6040u /* "g3d/keronpa.brres" (data, by use) */
#define KRP_DATA_6058       0x80AF6058u /* "keronpa" (data, by use) */
#define KRP_DATA_6060       0x80AF6060u /* "pinch" (data, by use) */
#define KRP_DATA_6068       0x80AF6068u /* "Wm_mr_hardhit" (data, by use) */
#define KRP_DATA_6078       0x80AF6078u /* "Wm_en_keronpalight" (data, by use) */
#define KRP_DATA_6090       0x80AF6090u /* "Wm_en_explosion" (data, by use) */
#define KRP_DATA_6410       0x80AF6410u /* (data, by use) */
#define KRP_DATA_6414       0x80AF6414u /* (data, by use) */
#define KRP_DATA_6418       0x80AF6418u /* (data, by use) */
#define KRP_DATA_641C       0x80AF641Cu /* (data, by use) */
#define KRP_DATA_6420       0x80AF6420u /* (data, by use) */
#define KRP_DATA_6424       0x80AF6424u /* (data, by use) */
#define KRP_DATA_6428       0x80AF6428u /* (data, by use) */
#define KRP_DATA_642C       0x80AF642Cu /* (data, by use) */
#define KRP_DATA_6430       0x80AF6430u /* (data, by use) */
#define KRP_DATA_6434       0x80AF6434u /* (data, by use) */
#define KRP_DATA_6438       0x80AF6438u /* (data, by use) */
#define KRP_DATA_643C       0x80AF643Cu /* (data, by use) */
#define KRP_DATA_6440       0x80AF6440u /* (data, by use) */
#define KRP_DATA_6444       0x80AF6444u /* (data, by use) */
#define KRP_DATA_6448       0x80AF6448u /* (data, by use) */
#define KRP_DATA_644C       0x80AF644Cu /* (data, by use) */
#define KRP_DATA_6450       0x80AF6450u /* (data, by use) */
#define KRP_DATA_6454       0x80AF6454u /* (data, by use) */
#define KRP_DATA_6458       0x80AF6458u /* (data, by use) */
#define KRP_DATA_645C       0x80AF645Cu /* (data, by use) */
#define KRP_DATA_6460       0x80AF6460u /* (data, by use) */
#define KRP_DATA_6464       0x80AF6464u /* (data, by use) */
#define KRP_DATA_6468       0x80AF6468u /* (data, by use) */
#define KRP_DATA_646C       0x80AF646Cu /* (data, by use) */
#define KRP_DATA_6470       0x80AF6470u /* (data, by use) */
#define KRP_DATA_6474       0x80AF6474u /* (data, by use) */
#define KRP_DATA_6478       0x80AF6478u /* (data, by use) */
#define KRP_DATA_65A4       0x80AF65A4u /* (data, by use) */
#define KRP_DATA_65D8       0x80AF65D8u /* (data, by use) */
#define KRP_PROFILE         0x80AF6000u /* the profile EN_KERONPA (id 224, its build first) and the unit's data after it */
#define KRP_PTMF            0x80AF6338u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define KRP_RO_2188         0x80AD2188u /* 0x80AF600C (rodata, by use) */
#define KRP_RO_21AC         0x80AD21ACu /* 1f (rodata, by use) */
#define KRP_RO_21B0         0x80AD21B0u /* 16f (rodata, by use) */
#define KRP_RO_21E0         0x80AD21E0u /* 0.03125f (rodata, by use) */
#define KRP_RO_21E8         0x80AD21E8u /* u32 0 (rodata, by use) */
#define KRP_RO_220C         0x80AD220Cu /* u32 0 (rodata, by use) */
#define KRP_RO_2210         0x80AD2210u /* 1f (rodata, by use) */
#define KRP_RO_2214         0x80AD2214u /* 0.00390625f (rodata, by use) */
#define KRP_RO_2218         0x80AD2218u /* 1.25f (rodata, by use) */
#define KRP_RO_221C         0x80AD221Cu /* -1.25f (rodata, by use) */
#define KRP_RO_2220         0x80AD2220u /* (double) 2^52 + 2^31: the int-to-float constant (rodata, by use) */
#define KRP_RO_2228         0x80AD2228u /* 0.125f (rodata, by use) */
#define KRP_RO_222C         0x80AD222Cu /* 16f (rodata, by use) */
#define KRP_RO_2230         0x80AD2230u /* 12.5f (rodata, by use) */
#define KRP_RO_2234         0x80AD2234u /* 4f (rodata, by use) */
#define KRP_RO_2238         0x80AD2238u /* 32f (rodata, by use) */
#define KRP_RO_223C         0x80AD223Cu /* 12f (rodata, by use) */
#define KRP_RO_2240         0x80AD2240u /* -4f (rodata, by use) */
#define KRP_RO_2244         0x80AD2244u /* 3f (rodata, by use) */
#define KRP_RO_2248         0x80AD2248u /* -0.1875f (rodata, by use) */
#define KRP_RO_224C         0x80AD224Cu /* -384f (rodata, by use) */
#define KRP_RO_2250         0x80AD2250u /* 4500f (rodata, by use) */
#define KRP_RO_2254         0x80AD2254u /* 24f (rodata, by use) */
#define KRP_RO_2258         0x80AD2258u /* 36f (rodata, by use) */
#define KRP_RO_225C         0x80AD225Cu /* 18f (rodata, by use) */
#define KRP_STR_ATTACK      0x80AF6500u /* "daEnKeronpa_c::StateID_Attack" */
#define KRP_STR_ATTACKMD    0x80AF64B8u /* "daEnKeronpa_c::StateID_AttackMd" */
#define KRP_STR_ATTACKMDBOYON 0x80AF64D8u /* "daEnKeronpa_c::StateID_AttackMdBoyon" */
#define KRP_STR_ATTACKST    0x80AF6498u /* "daEnKeronpa_c::StateID_AttackSt" */
#define KRP_STR_DIEBIGFALL  0x80AF6580u /* "daEnKeronpa_c::StateID_DieBigFall" */
#define KRP_STR_DIEFALL     0x80AF6560u /* "daEnKeronpa_c::StateID_DieFall" */
#define KRP_STR_DIEFUMI     0x80AF6540u /* "daEnKeronpa_c::StateID_DieFumi" */
#define KRP_STR_EXPLODE     0x80AF6520u /* "daEnKeronpa_c::StateID_Explode" */
#define KRP_STR_MOVE        0x80AF647Cu /* "daEnKeronpa_c::StateID_Move" */
#define KRP_VTABLE          0x80AF60A0u /* daEnKeronpa_c's vtable */
#define KR_BSS_7598         0x80B17598u /* (bss, by use) */
#define KR_BSS_75A8         0x80B175A8u /* (bss, by use) */
#define KR_BSS_75B4         0x80B175B4u /* (bss, by use) */
#define KR_BSS_75B8         0x80B175B8u /* (bss, by use) */
#define KR_BSS_75BC         0x80B175BCu /* (bss, by use) */
#define KR_BSS_75C0         0x80B175C0u /* (bss, by use) */
#define KR_BSS_75C4         0x80B175C4u /* (bss, by use) */
#define KR_BSS_75C8         0x80B175C8u /* (bss, by use) */
#define KR_BSS_75CC         0x80B175CCu /* (bss, by use) */
#define KR_BSS_75D0         0x80B175D0u /* (bss, by use) */
#define KR_BSS_75D4         0x80B175D4u /* (bss, by use) */
#define KR_BSS_75D8         0x80B175D8u /* (bss, by use) */
#define KR_BSS_75E8         0x80B175E8u /* (bss, by use) */
#define KR_BSS_75F4         0x80B175F4u /* (bss, by use) */
#define KR_BSS_75F8         0x80B175F8u /* (bss, by use) */
#define KR_BSS_75FC         0x80B175FCu /* (bss, by use) */
#define KR_BSS_7600         0x80B17600u /* (bss, by use) */
#define KR_BSS_7604         0x80B17604u /* (bss, by use) */
#define KR_BSS_7608         0x80B17608u /* (bss, by use) */
#define KR_BSS_760C         0x80B1760Cu /* (bss, by use) */
#define KR_BSS_7610         0x80B17610u /* (bss, by use) */
#define KR_BSS_7614         0x80B17614u /* (bss, by use) */
#define KR_BSS_7618         0x80B17618u /* (bss, by use) */
#define KR_BSS_7628         0x80B17628u /* (bss, by use) */
#define KR_BSS_7634         0x80B17634u /* (bss, by use) */
#define KR_BSS_7638         0x80B17638u /* (bss, by use) */
#define KR_BSS_763C         0x80B1763Cu /* (bss, by use) */
#define KR_BSS_7640         0x80B17640u /* (bss, by use) */
#define KR_BSS_7644         0x80B17644u /* (bss, by use) */
#define KR_BSS_7648         0x80B17648u /* (bss, by use) */
#define KR_BSS_764C         0x80B1764Cu /* (bss, by use) */
#define KR_BSS_7650         0x80B17650u /* (bss, by use) */
#define KR_BSS_7654         0x80B17654u /* (bss, by use) */
#define KR_BSS_7658         0x80B17658u /* (bss, by use) */
#define KR_BSS_7668         0x80B17668u /* (bss, by use) */
#define KR_BSS_7674         0x80B17674u /* (bss, by use) */
#define KR_BSS_7678         0x80B17678u /* (bss, by use) */
#define KR_BSS_767C         0x80B1767Cu /* (bss, by use) */
#define KR_BSS_7680         0x80B17680u /* (bss, by use) */
#define KR_BSS_7684         0x80B17684u /* (bss, by use) */
#define KR_BSS_7688         0x80B17688u /* (bss, by use) */
#define KR_BSS_768C         0x80B1768Cu /* (bss, by use) */
#define KR_BSS_7690         0x80B17690u /* (bss, by use) */
#define KR_BSS_7694         0x80B17694u /* (bss, by use) */
#define KR_BSS_7698         0x80B17698u /* (bss, by use) */
#define KR_BSS_76A8         0x80B176A8u /* (bss, by use) */
#define KR_BSS_76B4         0x80B176B4u /* (bss, by use) */
#define KR_BSS_76B8         0x80B176B8u /* (bss, by use) */
#define KR_BSS_76BC         0x80B176BCu /* (bss, by use) */
#define KR_BSS_76C0         0x80B176C0u /* (bss, by use) */
#define KR_BSS_76C4         0x80B176C4u /* (bss, by use) */
#define KR_BSS_76C8         0x80B176C8u /* (bss, by use) */
#define KR_BSS_76CC         0x80B176CCu /* (bss, by use) */
#define KR_BSS_76D0         0x80B176D0u /* (bss, by use) */
#define KR_BSS_76D4         0x80B176D4u /* (bss, by use) */
#define KR_BSS_76D8         0x80B176D8u /* (bss, by use) */
#define KR_BSS_76E8         0x80B176E8u /* (bss, by use) */
#define KR_BSS_76F4         0x80B176F4u /* (bss, by use) */
#define KR_BSS_76F8         0x80B176F8u /* (bss, by use) */
#define KR_BSS_76FC         0x80B176FCu /* (bss, by use) */
#define KR_BSS_7700         0x80B17700u /* (bss, by use) */
#define KR_BSS_7704         0x80B17704u /* (bss, by use) */
#define KR_BSS_7708         0x80B17708u /* (bss, by use) */
#define KR_BSS_770C         0x80B1770Cu /* (bss, by use) */
#define KR_BSS_7710         0x80B17710u /* (bss, by use) */
#define KR_BSS_7714         0x80B17714u /* (bss, by use) */
#define KR_BSS_7718         0x80B17718u /* (bss, by use) */
#define KR_BSS_7728         0x80B17728u /* (bss, by use) */
#define KR_BSS_7734         0x80B17734u /* (bss, by use) */
#define KR_BSS_7738         0x80B17738u /* (bss, by use) */
#define KR_BSS_773C         0x80B1773Cu /* (bss, by use) */
#define KR_BSS_7740         0x80B17740u /* (bss, by use) */
#define KR_BSS_7744         0x80B17744u /* (bss, by use) */
#define KR_BSS_7748         0x80B17748u /* (bss, by use) */
#define KR_BSS_774C         0x80B1774Cu /* (bss, by use) */
#define KR_BSS_7750         0x80B17750u /* (bss, by use) */
#define KR_BSS_7754         0x80B17754u /* (bss, by use) */
#define KR_BSS_7758         0x80B17758u /* (bss, by use) */
#define KR_BSS_7764         0x80B17764u /* (bss, by use) */
#define KR_BSS_7770         0x80B17770u /* (bss, by use) */
#define KR_BSS_7774         0x80B17774u /* (bss, by use) */
#define KR_BSS_7778         0x80B17778u /* (bss, by use) */
#define KR_BSS_777C         0x80B1777Cu /* (bss, by use) */
#define KR_BSS_7780         0x80B17780u /* (bss, by use) */
#define KR_BSS_7784         0x80B17784u /* (bss, by use) */
#define KR_BSS_7788         0x80B17788u /* (bss, by use) */
#define KR_BSS_778C         0x80B1778Cu /* (bss, by use) */
#define KR_BSS_7790         0x80B17790u /* (bss, by use) */
#define KR_BSS_7794         0x80B17794u /* (bss, by use) */
#define KR_BSS_7798         0x80B17798u /* (bss, by use) */
#define KR_BSS_77A4         0x80B177A4u /* (bss, by use) */
#define KR_BSS_77B0         0x80B177B0u /* (bss, by use) */
#define KR_BSS_77B4         0x80B177B4u /* (bss, by use) */
#define KR_BSS_77B8         0x80B177B8u /* (bss, by use) */
#define KR_BSS_77BC         0x80B177BCu /* (bss, by use) */
#define KR_BSS_77C0         0x80B177C0u /* (bss, by use) */
#define KR_BSS_77C4         0x80B177C4u /* (bss, by use) */
#define KR_BSS_77C8         0x80B177C8u /* (bss, by use) */
#define KR_BSS_77CC         0x80B177CCu /* (bss, by use) */
#define KR_BSS_77D0         0x80B177D0u /* (bss, by use) */
#define KR_BSS_77D4         0x80B177D4u /* (bss, by use) */
#define KR_BSS_78E8         0x80B178E8u /* (bss, by use) */
#define KR_DATA_54F8        0x80AF54F8u /* "Wm_mr_softhit" (data, by use) */
#define KR_DATA_5568        0x80AF5568u /* (data, by use) */
#define KR_DATA_5580        0x80AF5580u /* "g3d/karon.brres" (data, by use) */
#define KR_DATA_5590        0x80AF5590u /* "karon" (data, by use) */
#define KR_DATA_5598        0x80AF5598u /* "walk" (data, by use) */
#define KR_DATA_55A0        0x80AF55A0u /* "head" (data, by use) */
#define KR_DATA_55D0        0x80AF55D0u /* (data, by use) */
#define KR_DATA_55E0        0x80AF55E0u /* "Wm_en_landsmoke_s" (data, by use) */
#define KR_DATA_5878        0x80AF5878u /* (data, by use) */
#define KR_DATA_59BC        0x80AF59BCu /* (data, by use) */
#define KR_DATA_59C0        0x80AF59C0u /* (data, by use) */
#define KR_DATA_59C4        0x80AF59C4u /* (data, by use) */
#define KR_DATA_59C8        0x80AF59C8u /* (data, by use) */
#define KR_DATA_59CC        0x80AF59CCu /* (data, by use) */
#define KR_DATA_59D0        0x80AF59D0u /* (data, by use) */
#define KR_DATA_59D4        0x80AF59D4u /* (data, by use) */
#define KR_DATA_59D8        0x80AF59D8u /* (data, by use) */
#define KR_DATA_59DC        0x80AF59DCu /* (data, by use) */
#define KR_DATA_59E0        0x80AF59E0u /* (data, by use) */
#define KR_DATA_59E4        0x80AF59E4u /* (data, by use) */
#define KR_DATA_59E8        0x80AF59E8u /* (data, by use) */
#define KR_DATA_59EC        0x80AF59ECu /* (data, by use) */
#define KR_DATA_59F0        0x80AF59F0u /* (data, by use) */
#define KR_DATA_59F4        0x80AF59F4u /* (data, by use) */
#define KR_DATA_59F8        0x80AF59F8u /* (data, by use) */
#define KR_DATA_59FC        0x80AF59FCu /* (data, by use) */
#define KR_DATA_5A00        0x80AF5A00u /* (data, by use) */
#define KR_DATA_5B10        0x80AF5B10u /* (data, by use) */
#define KR_DATA_5B44        0x80AF5B44u /* (data, by use) */
#define KR_DATA_5DC0        0x80AD5DC0u /* (data, by use) */
#define KR_PROFILE          0x80AF54E0u /* the profile EN_KARON (id 163, its build first) and the unit's data after it */
#define KR_PTMF             0x80AF58C0u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define KR_RO_1F08          0x80AD1F08u /* 0xFFFFFFFF (rodata, by use) */
#define KR_RO_1F14          0x80AD1F14u /* 0x2AAAD556 (rodata, by use) */
#define KR_RO_1F18          0x80AD1F18u /* 0x0400FC00 (rodata, by use) */
#define KR_RO_1F20          0x80AD1F20u /* 0.5f (rodata, by use) */
#define KR_RO_1F28          0x80AD1F28u /* u32 0 (rodata, by use) */
#define KR_RO_1F2C          0x80AD1F2Cu /* 8f (rodata, by use) */
#define KR_RO_1F30          0x80AD1F30u /* 48f (rodata, by use) */
#define KR_RO_1F34          0x80AD1F34u /* 48f (rodata, by use) */
#define KR_RO_1F38          0x80AD1F38u /* u32 0 (rodata, by use) */
#define KR_RO_1F3C          0x80AD1F3Cu /* 12f (rodata, by use) */
#define KR_RO_1F40          0x80AD1F40u /* 48f (rodata, by use) */
#define KR_RO_1F44          0x80AD1F44u /* 64f (rodata, by use) */
#define KR_RO_1F48          0x80AD1F48u /* u32 1 (rodata, by use) */
#define KR_RO_1F60          0x80AD1F60u /* u32 0 (rodata, by use) */
#define KR_RO_1F6C          0x80AD1F6Cu /* u32 0 (rodata, by use) */
#define KR_RO_1F78          0x80AD1F78u /* u32 0 (rodata, by use) */
#define KR_RO_1F9C          0x80AD1F9Cu /* u32 0 (rodata, by use) */
#define KR_RO_1FC0          0x80AD1FC0u /* 1f (rodata, by use) */
#define KR_RO_1FC4          0x80AD1FC4u /* 13f (rodata, by use) */
#define KR_RO_1FC8          0x80AD1FC8u /* 1.5f (rodata, by use) */
#define KR_RO_1FCC          0x80AD1FCCu /* 22f (rodata, by use) */
#define KR_RO_1FD0          0x80AD1FD0u /* -0.1875f (rodata, by use) */
#define KR_RO_1FD4          0x80AD1FD4u /* u32 0 (rodata, by use) */
#define KR_RO_1FD8          0x80AD1FD8u /* -4f (rodata, by use) */
#define KR_RO_1FDC          0x80AD1FDCu /* 8f (rodata, by use) */
#define KR_RO_1FE0          0x80AD1FE0u /* 5500f (rodata, by use) */
#define KR_RO_1FE8          0x80AD1FE8u /* 2.5f (rodata, by use) */
#define KR_RO_1FF0          0x80AD1FF0u /* 3.5f (rodata, by use) */
#define KR_RO_1FF8          0x80AD1FF8u /* 2.5f (rodata, by use) */
#define KR_RO_1FFC          0x80AD1FFCu /* 1.1f (rodata, by use) */
#define KR_RO_2000          0x80AD2000u /* 0.95f (rodata, by use) */
#define KR_RO_2004          0x80AD2004u /* 1.3f (rodata, by use) */
#define KR_RO_2008          0x80AD2008u /* 4f (rodata, by use) */
#define KR_RO_200C          0x80AD200Cu /* 0.65f (rodata, by use) */
#define KR_RO_2010          0x80AD2010u /* 0.58f (rodata, by use) */
#define KR_RO_2014          0x80AD2014u /* 44f (rodata, by use) */
#define KR_RO_2018          0x80AD2018u /* (double) 2^52 + 2^31: the int-to-float constant (rodata, by use) */
#define KR_RO_2020          0x80AD2020u /* u32 0 (rodata, by use) */
#define KR_RO_2030          0x80AD2030u /* 0.5f (rodata, by use) */
#define KR_RO_2034          0x80AD2034u /* 16f (rodata, by use) */
#define KR_RO_2038          0x80AD2038u /* 15f (rodata, by use) */
#define KR_RO_203C          0x80AD203Cu /* 48f (rodata, by use) */
#define KR_RO_2040          0x80AD2040u /* 31f (rodata, by use) */
#define KR_RO_2044          0x80AD2044u /* 1.6f (rodata, by use) */
#define KR_RO_2048          0x80AD2048u /* 0.1f (rodata, by use) */
#define KR_RO_2050          0x80AD2050u /* 2f (rodata, by use) */
#define KR_RO_2058          0x80AD2058u /* 0.0625f (rodata, by use) */
#define KR_RO_205C          0x80AD205Cu /* 7f (rodata, by use) */
#define KR_RO_2060          0x80AD2060u /* 55f (rodata, by use) */
#define KR_RO_2064          0x80AD2064u /* 112f (rodata, by use) */
#define KR_RO_2068          0x80AD2068u /* 1f (rodata, by use) */
#define KR_RO_206C          0x80AD206Cu /* -1f (rodata, by use) */
#define KR_RO_2070          0x80AD2070u /* 3f (rodata, by use) */
#define KR_RO_2078          0x80AD2078u /* 1.5f (rodata, by use) */
#define KR_RO_2090          0x80AD2090u /* 4.2f (rodata, by use) */
#define KR_RO_20A8          0x80AD20A8u /* 0.03f (rodata, by use) */
#define KR_RO_20AC          0x80AD20ACu /* 192f (rodata, by use) */
#define KR_STR_DAMAGE       0x80AF5A5Cu /* "daEnKanon_c::StateID_Damage" */
#define KR_STR_DIEFALL      0x80AF5AF0u /* "daEnKanon_c::StateID_DieFall" */
#define KR_STR_DIEOTHER     0x80AF5AD0u /* "daEnKanon_c::StateID_DieOther" */
#define KR_STR_FUMISTOP     0x80AF5A3Cu /* "daEnKanon_c::StateID_FumiStop" */
#define KR_STR_GETUP        0x80AF5A94u /* "daEnKanon_c::StateID_GetUp" */
#define KR_STR_SPINDIE      0x80AF5AB0u /* "daEnKanon_c::StateID_SpinDie" */
#define KR_STR_TURN         0x80AF5A20u /* "daEnKanon_c::StateID_Turn" */
#define KR_STR_WAIT         0x80AF5A78u /* "daEnKanon_c::StateID_Wait" */
#define KR_STR_WALK         0x80AF5A04u /* "daEnKanon_c::StateID_Walk" */
#define KR_VTABLE           0x80AF55F8u /* daEnKanon_c's vtable */
#define KTH_DATA_493C       0x80AF493Cu /* (data, by use) */
#define KTH_DATA_4940       0x80AF4940u /* (data, by use) */
#define KTH_DATA_4944       0x80AF4944u /* (data, by use) */
#define KTH_DATA_4948       0x80AF4948u /* "g3d/killer_rot_houdai.brres" (data, by use) */
#define KTH_DATA_4964       0x80AF4964u /* "killer_rot_houdai" (data, by use) */
#define KTH_DATA_4978       0x80AF4978u /* "killer_rot_houdai_a" (data, by use) */
#define KTH_DATA_498C       0x80AF498Cu /* "killer_rot_houdai_b" (data, by use) */
#define KTH_DATA_49A0       0x80AF49A0u /* "shot" (data, by use) */
#define KTH_DATA_49A8       0x80AF49A8u /* (data, by use) */
#define KTH_DATA_49AC       0x80AF49ACu /* (data, by use) */
#define KTH_DATA_49B0       0x80AF49B0u /* (data, by use) */
#define KTH_DATA_49B4       0x80AF49B4u /* (data, by use) */
#define KTH_DATA_49B8       0x80AF49B8u /* (data, by use) */
#define KTH_DATA_49BC       0x80AF49BCu /* (data, by use) */
#define KTH_DATA_49C0       0x80AF49C0u /* (data, by use) */
#define KTH_DATA_49C4       0x80AF49C4u /* (data, by use) */
#define KTH_DATA_49C8       0x80AF49C8u /* (data, by use) */
#define KTH_DATA_49CC       0x80AF49CCu /* (data, by use) */
#define KTH_DATA_49D0       0x80AF49D0u /* (data, by use) */
#define KTH_DATA_49D4       0x80AF49D4u /* (data, by use) */
#define KTH_DATA_49D8       0x80AF49D8u /* (data, by use) */
#define KTH_DATA_49DC       0x80AF49DCu /* (data, by use) */
#define KTH_DATA_49E0       0x80AF49E0u /* (data, by use) */
#define KTH_DATA_49E4       0x80AF49E4u /* (data, by use) */
#define KTH_PROFILE         0x80AF4930u /* the profile EN_KAITEN_HOUDAI (id 494, its build first) and the unit's data after it */
#define KTH_RO_1CB8         0x80AD1CB8u /* 0xFFFFFFFF (rodata, by use) */
#define KTH_RO_1CBC         0x80AD1CBCu /* 2.01172f (rodata, by use) */
#define KTH_RO_1CC0         0x80AD1CC0u /* 1f (rodata, by use) */
#define KTH_RO_1CC4         0x80AD1CC4u /* u32 0 (rodata, by use) */
#define KTH_RO_1CC8         0x80AD1CC8u /* 64f (rodata, by use) */
#define KTH_RO_1CCC         0x80AD1CCCu /* 24f (rodata, by use) */
#define KTH_RO_1CD0         0x80AD1CD0u /* 128f (rodata, by use) */
#define KTH_RO_1CD4         0x80AD1CD4u /* -8f (rodata, by use) */
#define KTH_RO_1CD8         0x80AD1CD8u /* 16f (rodata, by use) */
#define KTH_RO_1CDC         0x80AD1CDCu /* 8f (rodata, by use) */
#define KTH_RO_1CE0         0x80AD1CE0u /* (double) 2^52: the int-to-float constant (rodata, by use) */
#define KTH_RO_1CE8         0x80AD1CE8u /* (double) 2^52 + 2^31: the int-to-float constant (rodata, by use) */
#define KTH_RO_1CF0         0x80AD1CF0u /* 0.5f (rodata, by use) */
#define KTH_RO_1CF4         0x80AD1CF4u /* 3000f (rodata, by use) */
#define KTH_VTABLE          0x80AF49F0u /* daEnKaitenHoudai_c's vtable */

/* ================================================================== daEnJumpdai_c (jd, linked 0x80A38A40-0x80A3AF2F) */

/* 0x80A38A40: the profile's build (EN_JUMPDAI): new daEnJumpdai_c, its constructor inlined */
static void jd_build(GM_CTX) {
    I2_FN(0x80A38A40u);
    R(3) = 1648;
    BL(0x80A38A54u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A38A60u, hle_fn_3_95CA0);
    }
}

/* 0x80A38A70: (by use) calls fn_8009EB10, __ct, __ct__Q23m3d5mdl_cFv, fn_8016A740 */
static void jd_f8A70(GM_CTX) {
    I2_FN(0x80A38A70u);
    NV_R(30, R(3));
    BL(0x80A38A8Cu, fn_8009EB10);
    R(3) = 0x80AF0000u;
    R(4) = 0x80AF0000u;
    R(3) = JD_VTABLE;
    gm_set_u32(R(30) + FB_VTABLE, R(3));
    R(4) = JD_DATA_41F8;
    gm_set_u32(R(30) + 1320, R(4));
    R(3) = R(30) + 1328;
    gm_set_u32(R(30) + 1324, R(30));
    BL(0x80A38AB0u, __ct__16dHeapAllocator_cFv_80069020);
    NV_R(31, 0);
    gm_set_u32(R(30) + 1356, R(31));
    R(3) = R(30) + 1360;
    BL(0x80A38AC0u, hle___ct__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1592;
    BL(0x80A38AC8u, hle_fn_8016A740);
    R(3) = 0x80AD0000u;
    R(4) = 0x80310000u;
    LFS(0, JD_RO_19B4);
    R(4) = D_80317860;
    gm_set_u32(R(30) + 1620, R(4));
    R(3) = R(30);
    STFS(R(30) + 1636, 0);
    gm_set_u32(R(30) + 1640, R(31));
    gm_set_u32(R(30) + 1644, R(31));
}

/* 0x80A38B10: (by use) calls __dl */
static void jd_f8B10(GM_CTX) {
    I2_FN(0x80A38B10u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 1)) {
            BL(0x80A38B38u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80A38B50: create (vtable + 0x8) */
static void jd_create(GM_CTX) {
    I2_FN(0x80A38B50u);
    NV_R(30, JD_RO_1970);
    NV_R(29, R(3));
    LFS(0, R(3) + AC_POS_Z);
    STFS(R(3) + 1536, 0);
    BL(0x80A38B80u, hle_fn_3_967E0);
    R(4) = gm_u32(R(29) + 4);
    R(0) = 8;
    gm_set_u16(R(29) + 868, R(0));
    R(0) = rotl32(R(4), 28) & 0xFu;
    CR0(ctx, R(0));
    R(3) = rotl32(R(4), 4) & 0xFu;
    R(0) = rotl32(R(4), 24) & 0xFu;
    gm_set_u32(R(29) + 1520, R(3));
    gm_set_u32(R(29) + 1524, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(29) + AC_POS_X);
        LFS(0, JD_RO_1A14);
        FS(0, F(1) + F(0));
        STFS(R(29) + AC_POS_X, 0);
    }
    R(0) = gm_u32(R(29) + 1524);
    LFS(0, JD_RO_1A18);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    STFS(R(29) + 1528, 0);
    STFS(R(29) + 1532, 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + 1620);
        R(3) = R(29) + 1620;
        R(4) = R(29) + 1592;
        R(5) = 2;
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A38BE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(4) = R(29);
    R(3) = R(29) + 492;
    R(5) = JD_RO_19B8;
    R(6) = JD_RO_19C8;
    R(7) = JD_RO_19E0;
    BL(0x80A38C00u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    LFS(0, JD_RO_1A18);
    NV_R(31, 1);
    LFS(1, R(29) + AC_POS_X);
    R(4) = R(29);
    STFS(R(29) + AC_SCALE_X, 0);
    R(3) = R(29) + 328;
    R(5) = JD_RO_19F0;
    STFS(R(29) + AC_SCALE_Y, 0);
    STFS(R(29) + AC_SCALE_Z, 0);
    gm_set_u8(R(29) + 1318, R(31));
    STFS(R(29) + 568, 1);
    BL(0x80A38C30u, hle_ActivePhysics_InitWithStruct);
    LFS(3, JD_RO_1A14);
    R(3) = R(29) + 328;
    LFS(1, R(29) + AC_SCALE_Y);
    LFS(0, R(29) + AC_SCALE_X);
    FS(2, F(3) * F(1));
    LFS(1, JD_RO_19B4);
    FS(0, F(3) * F(0));
    STFS(R(29) + 1424, 1);
    STFS(R(29) + 1488, 2);
    STFS(R(29) + 1492, 2);
    STFS(R(29) + 1428, 2);
    STFS(R(29) + 1432, 0);
    STFS(R(29) + 1436, 2);
    STFS(R(29) + 356, 1);
    STFS(R(29) + 360, 2);
    STFS(R(29) + 364, 0);
    STFS(R(29) + 368, 2);
    BL(0x80A38C78u, hle_ActivePhysics_AddToList);
    LFS(4, JD_RO_19B4);
    R(0) = 0;
    LFS(6, R(29) + 1424);
    R(4) = 0x80B10000u;
    LFS(5, JD_RO_1A14);
    R(3) = R(29);
    LFS(3, R(29) + AC_POS_X);
    R(4) = JD_BSS_7118;
    LFS(2, R(29) + AC_POS_Y);
    LFS(1, R(29) + AC_POS_Z);
    LFS(0, JD_RO_1A1C);
    STFS(R(29) + 208, 6);
    STFS(R(29) + 212, 5);
    STFS(R(29) + 216, 4);
    STFS(R(29) + 800, 4);
    STFS(R(29) + 804, 4);
    STFS(R(29) + 1440, 3);
    STFS(R(29) + 1444, 2);
    STFS(R(29) + 1448, 1);
    STFS(R(29) + 1452, 4);
    gm_set_u8(R(29) + 1586, R(0));
    gm_set_u8(R(29) + 1585, R(0));
    gm_set_u16(R(29) + 1588, R(0));
    gm_set_u8(R(29) + 1584, R(0));
    gm_set_u16(R(29) + 1544, R(0));
    gm_set_u16(R(29) + 1554, R(0));
    gm_set_u16(R(29) + 1546, R(0));
    gm_set_u16(R(29) + 1556, R(0));
    gm_set_u16(R(29) + 1548, R(0));
    gm_set_u16(R(29) + 1558, R(0));
    gm_set_u16(R(29) + 1550, R(0));
    gm_set_u16(R(29) + 1560, R(0));
    STFS(R(29) + 276, 0);
    gm_set_u8(R(29) + 877, R(31));
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A38D10u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A38D30: execute (vtable + 0x20) */
static void jd_execute(GM_CTX) {
    I2_FN(0x80A38D30u);
    gptr sp = gm_frame_sp;
    NV_R(31, JD_RO_1970);
    NV_R(30, R(3));
    R(4) = gm_u8(R(3) + 1585);
    LFS(0, R(3) + 1528);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    STFS(R(3) + 1532, 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u8(R(3) + 1585, R(0));
    }
    R(4) = gm_u16(R(3) + 1554);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u16(R(3) + 1554, R(0));
    }
    R(4) = gm_u16(R(3) + 1556);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u16(R(3) + 1556, R(0));
    }
    R(4) = gm_u16(R(3) + 1558);
    R(5) = R(3) + 4;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u16(R(5) + 1554, R(0));
    }
    R(4) = gm_u16(R(5) + 1556);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u16(R(5) + 1556, R(0));
    }
    { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A38DD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 1524);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80AF0000u;
        LFS(2, R(30) + AC_POS_X);
        LFS(3, JD_DATA_3F24);
        R(3) = R(30) + 1620;
        LFS(1, R(30) + AC_POS_Y);
        LFS(0, R(30) + AC_POS_Z);
        STFS(R(30) + 1624, 2);
        STFS(R(30) + 1628, 1);
        STFS(R(30) + 1632, 0);
        STFS(R(30) + 1636, 3);
        R(12) = gm_u32(R(30) + 1620);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A38E14u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = gm_u32(R(30) + 1520);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = 0;
        BL(0x80A38E2Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    } else {
        LFS(0, JD_RO_1A20);
        R(3) = R(30);
        LFS(2, JD_RO_19B4);
        R(4) = R(30) + 172;
        LFS(1, JD_RO_1A14);
        R(5) = sp + 8;
        STFS(sp + 8, 2);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
        STFS(sp + 20, 0);
        R(6) = gm_u8(R(30) + 841);
        BL(0x80A38E60u, hle_outOfZone__13dStageActor_cF7Point3dPfUc);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30);
            BL(0x80A38E70u, hle_Delete__7fBase_cFv);
        }
    }
    R(3) = 1;
}

/* 0x80A38E90: preDraw (vtable + 0x30) */
static void jd_preDraw(GM_CTX) {
    I2_FN(0x80A38E90u);
    NV_R(31, R(3));
    BL(0x80A38EA8u, hle_fn_3_96140);
    R(3) = R(31);
    BL(0x80A38EB0u, hle_AlwaysDrawFlag);
}

/* 0x80A38ED0: draw (vtable + 0x2C) */
static void jd_draw(GM_CTX) {
    I2_FN(0x80A38ED0u);
    { uint32_t ea_ = R(3) + 1360; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A38EECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A38F00: doDelete (vtable + 0x14) */
static void jd_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80A38F10: (by use) calls getPlayer, testFlag, fn_8012DE80, PSMTXTrans, fn_80056E30, PSMTXConcat ..; 3 virtual / pointer calls */
static void jd_f8F10(GM_CTX) {
    I2_FN(0x80A38F10u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    LFS(31, R(3) + 1532);
    LFS(0, R(3) + 1528);
    STFS(R(3) + 1532, 0);
    { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A38F4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = JD_BSS_7158;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A38F64u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u8(R(30) + 909);
        R(3) = (uint32_t)(int8_t)R(3);
        BL(0x80A38F80u, hle_getPlayer__9daPyMng_cFi);
        NV_R(31, R(3));
        R(4) = 4;
        BL(0x80A38F8Cu, hle_testFlag__10daPlBase_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(4) = R(31);
            R(3) = sp + 40;
            BL(0x80A38FA0u, hle_fn_8012DE80);
            LFS(1, sp + 40);
            R(3) = sp + 128;
            LFS(2, sp + 44);
            LFS(3, sp + 48);
            BL(0x80A38FB4u, PSMTXTrans_801C0BD0);
            R(3) = R(31);
            BL(0x80A38FBCu, hle_fn_80056E30);
            R(4) = R(3);
            R(3) = sp + 128;
            R(5) = R(3);
            R(4) = R(4) + 264;
            BL(0x80A38FD0u, PSMTXConcat_801C0540);
            R(3) = sp + 128;
            R(4) = R(30) + 172;
            BL(0x80A38FDCu, hle_fn_8016F130);
        }
    }
    LFS(0, R(30) + AC_POS_Z);
    R(3) = sp + 64;
    LFS(1, R(30) + AC_POS_Y);
    R(4) = sp + 20;
    LFS(2, R(30) + AC_POS_X);
    R(5) = 1;
    STFS(sp + 64, 2);
    STFS(sp + 68, 1);
    STFS(sp + 72, 0);
    R(0) = (uint32_t)gm_s16(R(30) + AC_ANGLE_X);
    gm_set_u16(sp + 20, R(0));
    R(0) = (uint32_t)gm_s16(R(30) + AC_ANGLE_Y);
    gm_set_u16(sp + 22, R(0));
    R(0) = (uint32_t)gm_s16(R(30) + AC_ANGLE_Z);
    gm_set_u16(sp + 24, R(0));
    BL(0x80A3901Cu, hle_fn_80064AF0);
    LFS(3, sp + 72);
    R(3) = R(30) + 124;
    LFS(2, sp + 68);
    LFS(1, sp + 64);
    BL(0x80A39030u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 22);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A39044u, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 20);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A39058u, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 24);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A3906Cu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1360;
    R(4) = R(30) + 124;
    BL(0x80A39078u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(2, R(30) + 1132);
    R(3) = R(30) + 1360;
    LFS(1, R(30) + 1128);
    R(4) = sp + 28;
    LFS(0, R(30) + 1124);
    STFS(sp + 28, 0);
    STFS(sp + 32, 1);
    STFS(sp + 36, 2);
    BL(0x80A3909Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1360;
    R(4) = 0;
    BL(0x80A390A8u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(30) + 1360;
    BL(0x80A390B0u, hle_fn_80168400);
    R(3) = R(30) + 1360;
    R(5) = sp + 80;
    R(4) = 2;
    BL(0x80A390C0u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(2, sp + 124);
    R(3) = R(30) + 1360;
    LFS(1, sp + 108);
    R(5) = sp + 52;
    LFS(0, sp + 92);
    R(4) = 0;
    STFS(R(30) + 1440, 0);
    STFS(R(30) + 1444, 1);
    STFS(R(30) + 1448, 2);
    BL(0x80A390E8u, hle_fn_80168230);
    R(3) = 0x80AD0000u;
    LFS(1, sp + 56);
    LFS(0, JD_RO_1A24);
    R(3) = R(30) + 1360;
    STFS(R(30) + 1532, 31);
    R(4) = 0;
    FS(0, F(1) - F(0));
    STFS(R(30) + 1452, 0);
    BL(0x80A3910Cu, hle_calcWorld__Q23m3d5mdl_cFb);
    R(0) = gm_u32(R(30) + 1524);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 1620);
        R(3) = R(30) + 1620;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A3912Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A39150: (by use) calls GetResNode__Q34nw4r3g3d6ResMdlCFUl, strcmp, fn_80241A00 */
static void jd_f9150(GM_CTX) {
    I2_FN(0x80A39150u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(6);
    BL(0x80A39174u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    R(0) = gm_u32(R(3) + 8);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + R(0);
    } else {
        R(3) = 0;
    }
    R(4) = JD_DATA_3F28;
    BL(0x80A39198u, hle_strcmp);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(30) + 4);
        R(3) = 0x80AD0000u;
        LFS(0, JD_RO_1A18);
        R(3) = R(31);
        LFS(1, R(4) + 1528);
        R(4) = sp + 8;
        STFS(sp + 8, 1);
        STFS(sp + 12, 0);
        STFS(sp + 16, 0);
        BL(0x80A391C8u, fn_80241A00);
    }
}

/* 0x80A391E0: (by use) calls fn_80049A40 */
static void jd_f91E0(GM_CTX) {
    I2_FN(0x80A391E0u);
    gptr sp = gm_frame_sp;
    R(6) = JD_RO_1970;
    LFS(0, JD_RO_19B4);
    NV_R(31, 0);
    NV_R(30, R(5));
    NV_R(29, R(3));
    LFS(1, R(5) + AC_SPEED_Y);
    LFS(2, R(5) + AC_POS_Z);
    LFS(3, R(5) + AC_POS_Y);
    cr_fcmp(ctx, 0, F(1), F(0));
    LFS(4, R(5) + AC_POS_X);
    STFS(sp + 8, 4);
    STFS(sp + 12, 3);
    STFS(sp + 16, 2);
    if (CR_BIT(ctx, 0)) {
        LFS(0, R(3) + AC_POS_Y);
        LFS(4, R(4) + 40);
        LFS(2, JD_RO_1A24);
        FS(1, F(3) - F(0));
        LFS(0, JD_RO_1A28);
        FS(2, F(2) * F(4));
        FS(1, F(2) - F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(3) = R(30);
            BL(0x80A39260u, hle_fn_80049A40);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                LFS(0, R(29) + 1444);
                NV_R(31, 1);
                LFS(2, sp + 16);
                LFS(1, sp + 8);
                STFS(sp + 12, 0);
                STFS(R(30) + AC_POS_X, 1);
                STFS(R(30) + AC_POS_Y, 0);
                STFS(R(30) + AC_POS_Z, 2);
            }
        }
    }
    R(3) = R(31);
}

/* 0x80A392B0: (by use) referenced from 0x80AD1A10 (a callback); calls fn_8005E740; 2 calls to the row's own; 1 virtual / pointer call */
static void jd_callback_92B0(GM_CTX) {
    I2_FN(0x80A392B0u);
    gptr sp = gm_frame_sp;
    NV_R(29, gm_u32(R(4) + 4));
    NV_R(25, R(3));
    NV_R(28, gm_u32(R(3) + 4));
    R(0) = gm_u8(R(29) + 908);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (!CR_BIT(ctx, 2)) {
            R(11) = sp + 48;
            return;
        }
    }
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    NV_R(27, 1);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(4) + 45);
        NV_R(27, 2);
        cr_cmp_u(ctx, 0, R(0), 0xFu);
        if (CR_BIT(ctx, 2)) {
            R(11) = sp + 48;
            return;
        }
    }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A39314u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(26, gm_u8(R(3) + 0));
    R(3) = R(28);
    BL(0x80A39320u, hle_fn_3_96600);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = (uint32_t)(int8_t)R(26);
        NV_R(30, rotl32(R(0), 1) & 0xFFFFFFFEu);
        NV_R(31, R(28) + R(30));
        R(0) = gm_u16(R(31) + 1564);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u16(R(31) + 1554);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = R(28);
                R(4) = R(25);
                R(5) = R(29);
                BL(0x80A3935Cu, hle_fn_3_96410);
                R(0) = R(3) & 0xFFFFu;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    gm_set_u16(R(31) + 1564, R(27));
                    R(0) = (uint32_t)(int8_t)R(26);
                    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                    R(3) = 0x80AD0000u;
                    R(4) = R(28) + R(0);
                    LFS(0, R(29) + AC_POS_X);
                    STFS(R(4) + 1472, 0);
                    NV_R(31, 1);
                    LFS(0, JD_RO_19B4);
                    R(3) = R(29) + 3748;
                    LFS(1, R(28) + AC_POS_X);
                    STFS(R(4) + 1500, 1);
                    gm_set_u16(R(28) + 1580, R(31));
                    STFS(R(29) + 268, 0);
                    BL(0x80A393A0u, hle_fn_8005E740);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = R(28) + R(30);
                        gm_set_u16(R(3) + 1544, R(31));
                    }
                }
            }
        }
    }
    R(11) = sp + 48;
}

/* 0x80A393D0: (by use) 4 virtual / pointer calls */
static void jd_f93D0(GM_CTX) {
    I2_FN(0x80A393D0u);
    NV_R(31, 1);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A39400u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = JD_BSS_7118;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A39418u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A39434u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = JD_BSS_7158;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A3944Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            NV_R(31, 0);
        }
    }
    R(3) = R(31);
}

/* 0x80A39480: kill (vtable + 0x64) (dEn_c's slot: kill) */
static void jd_kill(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, JD_RO_1A24);
    STFS(R(3) + AC_SPEED_Y, 0);
}

/* 0x80A39490: (by use) no calls */
static void jd_f9490(GM_CTX) {
    R(0) = gm_u16(R(3) + 1580);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 1586);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = 17;
            gm_set_u8(R(3) + 1586, R(0));
        }
    }
    R(3) = 1;
}

/* 0x80A394C0: vf74 (vtable + 0x74) (dEn_c's slot: _vf74) */
static void jd_vf74(GM_CTX) {
    I2_FN(0x80A394C0u);
    R(0) = gm_u16(R(3) + 1580);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 1586);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(3) + 1585);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A39500u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = JD_BSS_7118;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A39518u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = 1;
                    return;
                }
            }
        }
    }
    R(3) = 0;
}

/* 0x80A39550: itemPickedUp (vtable + 0x78) (dEn_c's slot: itemPickedUp) */
static void jd_itemPickedUp(GM_CTX) {
    I2_FN(0x80A39550u);
    NV_R(31, R(3));
    R(3) = R(4);
    R(12) = gm_u32(R(4) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A39578u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(4) = 0x80B10000u;
    gm_set_u8(R(31) + 909, R(0));
    R(3) = R(31);
    R(4) = JD_BSS_7158;
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A3959Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A395B0: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, fn_8016A000 .. */
static void jd_f95B0(GM_CTX) {
    I2_FN(0x80A395B0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 1328;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80A395E4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = 0x80AF0000u;
    R(3) = gm_u32(D_8042A038);
    NV_R(31, 0x80AF0000u);
    R(5) = JD_DATA_3F34;
    R(4) = JD_DATA_3F48;
    R(3) = R(3) + 4;
    BL(0x80A39604u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1356, R(3));
    R(3) = R(30) + 1356;
    R(4) = JD_DATA_3F48;
    BL(0x80A39614u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1360;
    R(4) = sp + 8;
    R(5) = R(30) + 1328;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A39634u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1360;
    BL(0x80A3963Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1360;
    R(4) = R(30) + 1320;
    BL(0x80A39648u, hle_fn_8016A000);
    R(3) = R(30) + 1328;
    BL(0x80A39650u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A39670: (by use) no calls */
static void jd_f9670(GM_CTX) {
    R(0) = rotl32(R(4), 1) & 0xFFFFFFFEu;
    R(4) = 0;
    R(3) = R(3) + R(0);
    gm_set_u16(R(3) + 1572, R(4));
    R(0) = 8;
    gm_set_u16(R(3) + 1564, R(4));
    gm_set_u16(R(3) + 1544, R(4));
    gm_set_u16(R(3) + 1554, R(0));
}

/* 0x80A396A0: (by use) calls getPlayer, fn_80147B60, fn_80141F70, getLoopPosX, showFukidashi, checkRectangleOverlap ..; 2 virtual / pointer calls */
static void jd_f96A0(GM_CTX) {
    I2_FN(0x80A396A0u);
    gptr sp = gm_frame_sp;
    int skip_80A399B8 = 0;
    R(6) = 0x80430000u;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(6) = gm_u32(D_8042A1C8);
    R(6) = gm_u8(R(6) + 4621);
    R(0) = R(6) - 32;
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if (!CR_BIT(ctx, 1)) {
        R(3) = 0;
    } else {
        LFS(3, R(3) + AC_POS_Y);
        LFS(2, R(5) + 4);
        LFS(1, R(3) + AC_POS_X);
        FS(4, F(3) - F(2));
        LFS(0, R(5) + 0);
        LFS(5, R(3) + AC_POS_Z);
        FS(3, F(3) + F(2));
        FS(2, F(1) - F(0));
        STFS(sp + 148, 5);
        FS(0, F(1) + F(0));
        STFS(sp + 140, 2);
        STFS(sp + 144, 4);
        STFS(sp + 128, 0);
        STFS(sp + 132, 3);
        STFS(sp + 136, 5);
        R(0) = gm_u32(R(3) + 296);
        cr_cmp_u(ctx, 0, R(0), 0x3u);
        if (!CR_BIT(ctx, 1)) {
            R(5) = 0x80430000u;
            R(0) = (uint32_t)((int32_t)R(0) * 22);
            R(5) = gm_u32(D_80429F7C);
            R(0) = R(5) + R(0);
            R(4) = R(0) + R(4);
            R(0) = gm_u8(R(4) + 2814);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = -1;
                gm_set_u32(R(3) + 296, R(0));
            }
        }
        R(3) = gm_u32(R(3) + 296);
        cr_cmp_u(ctx, 0, R(3), 0x3u);
        if (!CR_BIT(ctx, 1)) {
            BL(0x80A39774u, hle_getPlayer__9daPyMng_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(28, R(3));
            if (!CR_BIT(ctx, 2)) {
                BL(0x80A39784u, hle_fn_80147B60);
                NV_R(29, R(3));
                R(3) = R(28);
                R(4) = sp + 112;
                BL(0x80A39794u, hle_fn_80141F70);
                LFS(3, sp + 116);
                LFS(2, R(28) + AC_POS_Y);
                LFS(1, sp + 112);
                LFS(0, R(28) + AC_POS_X);
                FS(31, F(3) + F(2));
                LFS(30, R(28) + AC_POS_Z);
                FS(1, F(1) + F(0));
                BL(0x80A397B4u, hle_getLoopPosX__10dScStage_cFf);
                F(4) = frsp(F(1));
                LFS(0, sp + 120);
                R(4) = 0x80AD0000u;
                LFS(5, sp + 124);
                LFS(2, JD_RO_1A24);
                R(3) = 0x80430000u;
                FS(3, F(4) - F(0));
                STFS(sp + 92, 30);
                FS(0, F(4) + F(0));
                R(4) = gm_u32(D_8042A320);
                FS(4, F(31) - F(5));
                STFS(sp + 80, 30);
                FS(3, F(3) - F(2));
                STFS(sp + 88, 4);
                FS(4, F(31) + F(5));
                FS(0, F(2) + F(0));
                STFS(sp + 84, 3);
                STFS(sp + 72, 0);
                STFS(sp + 76, 4);
                R(3) = gm_u32(R(30) + 296);
                STFS(sp + 96, 1);
                R(0) = (uint32_t)((int32_t)R(3) * 572);
                STFS(sp + 100, 31);
                R(4) = R(4) + R(0);
                STFS(sp + 104, 30);
                R(0) = gm_u8(R(4) + 897);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    R(4) = R(31);
                    BL(0x80A3982Cu, showFukidashi__8dGameComFii_800B3600);
                }
                R(4) = 0x80AD0000u;
                R(3) = sp + 140;
                LFS(1, JD_RO_19B4);
                R(4) = sp + 128;
                R(5) = sp + 84;
                R(6) = sp + 72;
                BL(0x80A39848u, checkRectangleOverlap__8dGameComFP7mVec3_cP7mVec3_cP7mVec3_cP7mVec3_cf_800B3100);
                cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
                if (!CR_BIT(ctx, 2)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = 0;
                        gm_set_u16(R(30) + 1588, R(0));
                        skip_80A399B8 = 1;
                    }
                }
                if (!skip_80A399B8) {
                    R(3) = gm_u16(R(30) + 1588);
                    cr_cmp_u(ctx, 0, R(3), 0x3Cu);
                    if (!CR_BIT(ctx, 1)) {
                        R(0) = R(3) + 1;
                        gm_set_u16(R(30) + 1588, R(0));
                    } else {
                        R(3) = gm_u32(R(30) + 296);
                        R(4) = R(31);
                        R(5) = 0;
                        BL(0x80A39874u, hideFukidashiTemporarily__8dGameComFiii_800B3750);
                        R(0) = -1;
                        gm_set_u32(R(30) + 296, R(0));
                    }
                }
            }
        } else {
            R(3) = R(30);
            R(4) = sp + 8;
            BL(0x80A398A4u, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(28, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(3) + 908);
                cr_cmp_u(ctx, 0, R(0), 0x1u);
                if (CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(3) + FB_VTABLE);
                    R(12) = gm_u32(R(12) + 108);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A398CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = gm_u8(R(3) + 0);
                    R(3) = 0x80430000u;
                    R(3) = gm_u32(D_80429F7C);
                    R(0) = (uint32_t)(int8_t)R(0);
                    R(0) = (uint32_t)((int32_t)R(0) * 22);
                    R(0) = R(3) + R(0);
                    R(3) = R(0) + R(31);
                    R(0) = gm_u8(R(3) + 2814);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(3) = R(28);
                        BL(0x80A398FCu, hle_fn_80147B60);
                        NV_R(31, R(3));
                        R(3) = R(28);
                        R(4) = sp + 56;
                        BL(0x80A3990Cu, hle_fn_80141F70);
                        LFS(3, sp + 60);
                        LFS(2, R(28) + AC_POS_Y);
                        LFS(1, sp + 56);
                        LFS(0, R(28) + AC_POS_X);
                        FS(30, F(3) + F(2));
                        LFS(31, R(28) + AC_POS_Z);
                        FS(1, F(1) + F(0));
                        BL(0x80A3992Cu, hle_getLoopPosX__10dScStage_cFf);
                        F(2) = frsp(F(1));
                        LFS(3, sp + 68);
                        LFS(0, sp + 64);
                        R(3) = 0x80AD0000u;
                        FS(5, F(30) - F(3));
                        STFS(sp + 40, 1);
                        FS(4, F(2) - F(0));
                        LFS(1, JD_RO_19B4);
                        FS(3, F(30) + F(3));
                        STFS(sp + 44, 30);
                        FS(0, F(2) + F(0));
                        R(3) = sp + 140;
                        STFS(sp + 48, 31);
                        R(4) = sp + 128;
                        R(5) = sp + 28;
                        R(6) = sp + 16;
                        STFS(sp + 28, 4);
                        STFS(sp + 32, 5);
                        STFS(sp + 36, 31);
                        STFS(sp + 16, 0);
                        STFS(sp + 20, 3);
                        STFS(sp + 24, 31);
                        BL(0x80A39988u, checkRectangleOverlap__8dGameComFP7mVec3_cP7mVec3_cP7mVec3_cP7mVec3_cf_800B3100);
                        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                        if (!CR_BIT(ctx, 2)) {
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            if (!CR_BIT(ctx, 2)) {
                                R(12) = gm_u32(R(28) + FB_VTABLE);
                                R(3) = R(28);
                                R(12) = gm_u32(R(12) + 108);
                                ctx->ctr = R(12);
                                { ctx->lr = 0x80A399ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
                                R(0) = gm_u8(R(3) + 0);
                                R(0) = (uint32_t)(int8_t)R(0);
                                gm_set_u32(R(30) + 296, R(0));
                            }
                        }
                    }
                }
            }
        }
        R(3) = 0;
    }
}

/* 0x80A399F0: (by use) calls hideFukidashiForLevel, hideFukidashiForSession, hideFukidashiTemporarily */
static void jd_f99F0(GM_CTX) {
    I2_FN(0x80A399F0u);
    R(6) = 0x80430000u;
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(3) = gm_u32(D_8042A1C8);
    R(3) = gm_u8(R(3) + 4621);
    R(0) = R(3) - 32;
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if (CR_BIT(ctx, 1)) {
        NV_R(31, 0);
        for (;;) {
            cr_cmp_s(ctx, 0, (int32_t)R(31), (int32_t)R(30));
            if (CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = R(29);
                R(5) = 0;
                BL(0x80A39A4Cu, hideFukidashiForLevel__8dGameComFiii_800B3720);
                R(3) = R(31);
                R(4) = R(29);
                BL(0x80A39A58u, hideFukidashiForSession__8dGameComFii_800B3780);
            } else {
                R(3) = R(31);
                R(4) = R(29);
                R(5) = 0;
                BL(0x80A39A6Cu, hideFukidashiTemporarily__8dGameComFiii_800B3750);
            }
            NV_R(31, R(31) + 1);
            cr_cmp_s(ctx, 0, (int32_t)R(31), 4);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        R(0) = -1;
        gm_set_u32(R(28) + 296, R(0));
    }
}

/* 0x80A39AA0: (by use) calls getPlayer, getYoshi, testFlag, fn_8005E6F0, cvtSndObjctPos, startSound ..; 1 call to the row's own; 2 virtual / pointer calls */
static void jd_f9AA0(GM_CTX) {
    I2_FN(0x80A39AA0u);
    gptr sp = gm_frame_sp;
    int skip_80A39B2C = 0;
    cr_cmp_u(ctx, 0, R(4), 0x1u);
    NV_R(31, 0x80AD0000u);
    NV_R(28, R(3));
    NV_R(29, R(5));
    NV_R(31, JD_RO_1970);
    if (CR_BIT(ctx, 2)) {
        R(3) = (uint32_t)(int8_t)R(5);
        BL(0x80A39AD4u, hle_getPlayer__9daPyMng_cFi);
        NV_R(30, R(3));
    } else {
        R(3) = (uint32_t)(int8_t)R(5);
        BL(0x80A39AE4u, hle_getYoshi__9daPyMng_cFi);
        NV_R(30, R(3));
    }
    R(0) = gm_u32(R(30) + 628);
    R(0) = R(0) & 0x3C000000u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = 4;
        BL(0x80A39B00u, hle_testFlag__10daPlBase_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = 6;
            BL(0x80A39B14u, hle_testFlag__10daPlBase_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) skip_80A39B2C = 1;
        }
    }
    if (!skip_80A39B2C) {
        R(3) = R(28);
        R(4) = (uint32_t)(int8_t)R(29);
        BL(0x80A39B28u, hle_fn_3_968A0);
        R(11) = sp + 192;
        return;
    }
    LFS(0, JD_RO_19B4);
    R(3) = R(30) + 3748;
    STFS(R(30) + 268, 0);
    NV_R(26, 0);
    BL(0x80A39B40u, hle_fn_8005E6F0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = (uint32_t)(int8_t)R(29);
        R(0) = rotl32(R(3), 1) & 0xFFFFFFFEu;
        R(6) = R(28) + R(0);
        R(0) = gm_u16(R(6) + 1572);
        cr_cmp_u(ctx, 0, R(0), 0x3u);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(28) + 1586);
            cr_cmp_u(ctx, 0, R(0), 0x6u);
            if (!CR_BIT(ctx, 1)) {
                LFS(1, R(30) + AC_POS_Y);
                R(3) = JD_RO_1A30;
                LFS(0, R(28) + 1452);
                R(0) = 16;
                R(5) = sp + 20;
                R(4) = JD_RO_1A2C;
                FS(0, F(1) - F(0));
                FU(0) = fctiw_bits(F(0), 1);
                { uint32_t ea_ = sp + 152; st64(base, ea_, FU(0)); }
                R(7) = gm_u32(sp + 156);
                ctx->ctr = R(0);
                for (;;) {
                    R(3) = gm_u32(R(4) + 4);
                    { uint32_t ea_ = R(4) + 8; R(0) = gm_u32(ea_); R(4) = ea_; }
                    gm_set_u32(R(5) + 4, R(3));
                    { uint32_t ea_ = R(5) + 8; st32(base, ea_, R(0)); R(5) = ea_; }
                    ctx->ctr--;
                    if (!(ctx->ctr != 0)) break;
                    GM_LOOP();
                }
                cr_cmp_s(ctx, 0, (int32_t)R(7), 32);
                if (CR_BIT(ctx, 0)) {
                    R(0) = (uint32_t)(int8_t)R(29);
                    R(4) = rotl32(R(7), 2) & 0xFFFFFFFCu;
                    R(3) = sp + 24;
                    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                    LFS(0, R(3) + R(4));
                    R(3) = R(28) + R(0);
                    STFS(R(3) + 1456, 0);
                } else {
                    R(0) = (uint32_t)(int8_t)R(29);
                    LFS(0, JD_RO_1AB0);
                    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                    R(3) = R(28) + R(0);
                    STFS(R(3) + 1456, 0);
                }
            } else {
                R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                LFS(0, JD_RO_1AB4);
                R(3) = R(28) + R(0);
                STFS(R(3) + 1456, 0);
            }
            R(0) = 1;
            gm_set_u16(R(6) + 1572, R(0));
            NV_R(26, 1);
        }
    } else {
        R(0) = gm_u8(R(28) + 1586);
        cr_cmp_u(ctx, 0, R(0), 0x6u);
        if (CR_BIT(ctx, 2)) {
            R(3) = (uint32_t)(int8_t)R(29);
            R(0) = rotl32(R(3), 1) & 0xFFFFFFFEu;
            R(4) = R(28) + R(0);
            R(0) = gm_u16(R(4) + 1572);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                LFS(0, JD_RO_1AB0);
                R(3) = R(28) + R(0);
                STFS(R(3) + 1456, 0);
                R(0) = 2;
                gm_set_u16(R(4) + 1572, R(0));
            }
            NV_R(26, 1);
        }
    }
    R(0) = gm_u8(R(28) + 1586);
    cr_cmp_u(ctx, 0, R(0), 0x6u);
    if (!CR_BIT(ctx, 1)) {
        cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = (uint32_t)(int8_t)R(29);
            LFS(0, JD_RO_19B4);
            R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
            STFS(R(30) + 268, 0);
            NV_R(27, R(28) + R(0));
            R(0) = gm_u16(R(27) + 1572);
            cr_cmp_u(ctx, 0, R(0), 0x2u);
            if (CR_BIT(ctx, 2)) {
                R(4) = 0x80430000u;
                R(3) = sp + 16;
                NV_R(27, gm_u32(D_80429D60));
                R(4) = R(28) + 172;
                BL(0x80A39C94u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(27);
                R(5) = sp + 16;
                R(4) = 663;
                R(6) = 0;
                BL(0x80A39CA8u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(0) = (uint32_t)(int8_t)R(29);
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 1020);
                R(5) = R(28) + R(0);
                LFS(1, R(5) + 1456);
                R(4) = 1;
                LFS(2, R(28) + 1516);
                R(5) = 2;
                R(6) = 0;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A39CDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                cr_cmp_u(ctx, 0, R(0), 0x1u);
                if (CR_BIT(ctx, 2)) {
                    R(4) = 0x80430000u;
                    R(3) = sp + 8;
                    NV_R(26, gm_u32(D_80429D60));
                    R(4) = R(28) + 172;
                    BL(0x80A39CFCu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                    R(3) = R(26);
                    R(5) = sp + 8;
                    R(4) = 664;
                    R(6) = 0;
                    BL(0x80A39D10u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                    R(12) = gm_u32(R(30) + FB_VTABLE);
                    R(0) = (uint32_t)(int8_t)R(29);
                    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 1020);
                    R(5) = R(28) + R(0);
                    LFS(1, R(5) + 1456);
                    R(4) = 1;
                    LFS(2, R(28) + 1516);
                    R(5) = 1;
                    R(6) = 0;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A39D44u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = 3;
                    gm_set_u16(R(27) + 1572, R(0));
                }
            }
        }
    }
    R(3) = (uint32_t)(int8_t)R(29);
    NV_R(26, rotl32(R(3), 1) & 0xFFFFFFFEu);
    NV_R(27, R(28) + R(26));
    R(0) = gm_u16(R(27) + 1572);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        LFS(2, R(28) + AC_POS_X);
        R(3) = R(28) + R(0);
        LFS(1, R(3) + 1500);
        LFS(0, R(3) + 1472);
        FS(1, F(2) - F(1));
        FS(0, F(0) + F(1));
        STFS(R(30) + AC_POS_X, 0);
    }
    LFS(1, R(30) + AC_POS_Y);
    LFS(0, R(28) + 1444);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(30) + AC_POS_Y, 0);
    }
    R(3) = R(30);
    R(4) = 134;
    BL(0x80A39DA4u, hle_setFlag__10daPlBase_cFi);
    R(0) = gm_u8(R(28) + 1586);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(5) = 0;
        gm_set_u16(R(27) + 1572, R(5));
        R(4) = R(28) + R(26);
        R(0) = (uint32_t)(int8_t)R(29);
        gm_set_u16(R(4) + 1564, R(5));
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(28) + R(0);
        LFS(0, JD_RO_19B4);
        gm_set_u16(R(4) + 1544, R(5));
        STFS(R(3) + 1456, 0);
    }
    R(11) = sp + 192;
}

/* 0x80A39DF0: (by use) calls SmoothRotation */
static void jd_f9DF0(GM_CTX) {
    I2_FN(0x80A39DF0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1540);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
        R(3) = sp + 8;
        gm_set_u16(sp + 8, R(0));
        R(4) = 0;
        R(5) = 2048;
        BL(0x80A39E28u, hle_SmoothRotation__FPsss);
        R(0) = (uint32_t)(int16_t)gm_u16(sp + 8);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u32(R(31) + 1540, R(0));
        }
    }
}

/* 0x80A39E60: (by use) 2 calls to the row's own */
static void jd_f9E60(GM_CTX) {
    I2_FN(0x80A39E60u);
    gptr sp = gm_frame_sp;
    NV_R(31, JD_RO_1970);
    NV_R(30, R(3));
    R(4) = gm_u8(R(3) + 1586);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u8(R(3) + 1586, R(0));
    }
    R(3) = R(30);
    BL(0x80A39EA4u, hle_fn_3_966C0);
    R(0) = gm_u8(R(30) + 1586);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        NV_R(29, R(30));
        NV_R(28, 0);
        for (;;) {
            R(4) = gm_u16(R(29) + 1564);
            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(30);
                R(5) = (uint32_t)(int8_t)R(28);
                BL(0x80A39ED0u, hle_fn_3_96CD0);
            }
            NV_R(28, R(28) + 1);
            NV_R(29, R(29) + 2);
            cr_cmp_s(ctx, 0, (int32_t)R(28), 4);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
    }
    R(0) = gm_u8(R(30) + 1586);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        R(0) = 4;
        gm_set_u16(R(30) + 1580, R(3));
        gm_set_u8(R(30) + 1585, R(0));
    }
    R(0) = gm_u8(R(30) + 1586);
    cr_cmp_u(ctx, 0, R(0), 0xCu);
    if (!CR_BIT(ctx, 0)) {
        { uint32_t a_ = R(0); R(0) = 0x11u - a_; ctx->xer_ca = 0x11u >= a_; }
        R(3) = 0x43300000u;
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 12, R(0));
        R(0) = 1;
        { uint32_t ea_ = JD_RO_1AC0; FU(3) = ld64(base, ea_); }
        gm_set_u32(sp + 8, R(3));
        LFS(1, JD_RO_1AB8);
        { uint32_t ea_ = sp + 8; FU(2) = ld64(base, ea_); }
        LFS(0, JD_RO_1A18);
        FS(2, F(2) - F(3));
        gm_set_u8(R(30) + 1584, R(0));
        FS(1, F(1) * F(2));
        FS(0, F(0) - F(1));
        STFS(R(30) + 1528, 0);
    } else {
        cr_cmp_u(ctx, 0, R(0), 0x7u);
        if (!CR_BIT(ctx, 0)) {
            LFS(0, JD_RO_1ABC);
            R(0) = 2;
            STFS(R(30) + 1528, 0);
            gm_set_u8(R(30) + 1584, R(0));
        } else {
            cr_cmp_u(ctx, 0, R(0), 0x4u);
            if (!CR_BIT(ctx, 0)) {
                { uint32_t a_ = R(0); R(0) = 0x7u - a_; ctx->xer_ca = 0x7u >= a_; }
                R(3) = 0x43300000u;
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 12, R(0));
                R(0) = 3;
                { uint32_t ea_ = JD_RO_1AC0; FU(2) = ld64(base, ea_); }
                gm_set_u32(sp + 8, R(3));
                LFS(1, JD_RO_1ABC);
                { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
                gm_set_u8(R(30) + 1584, R(0));
                FS(0, F(0) - F(2));
                FS(0, F(1) * F(0));
                FS(0, F(1) + F(0));
                STFS(R(30) + 1528, 0);
            } else {
                LFS(0, JD_RO_1A18);
                R(0) = 0;
                gm_set_u8(R(30) + 1584, R(0));
                STFS(R(30) + 1528, 0);
            }
        }
    }
    R(0) = gm_u8(R(30) + 1586);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 2)) {
            LFS(1, R(30) + 1488);
            LFS(0, R(30) + 1492);
            STFS(R(30) + 1428, 1);
            STFS(R(30) + 1436, 0);
        } else {
            LFS(2, JD_RO_1A24);
            LFS(1, R(30) + 1528);
            LFS(0, R(30) + 1488);
            FS(1, F(2) - F(1));
            FS(0, F(0) / F(1));
            STFS(R(30) + 1428, 0);
            STFS(R(30) + 1436, 0);
        }
        LFS(3, R(30) + 1424);
        LFS(2, R(30) + 1428);
        LFS(1, R(30) + 1432);
        LFS(0, R(30) + 1436);
        STFS(R(30) + 356, 3);
        STFS(R(30) + 360, 2);
        STFS(R(30) + 364, 1);
        STFS(R(30) + 368, 0);
    }
}

/* 0x80A3A040: initializeState_CarryUp (daEnJumpdai_c::StateID_CarryUp) */
static void jd_initializeState_CarryUp(GM_CTX) {
}

/* 0x80A3A050: finalizeState_CarryUp (daEnJumpdai_c::StateID_CarryUp) */
static void jd_finalizeState_CarryUp(GM_CTX) {
    I2_FN(0x80A3A050u);
    NV_R(31, R(3));
    R(3) = gm_u8(R(3) + 909);
    R(3) = (uint32_t)(int8_t)R(3);
    BL(0x80A3A070u, hle_getPlayer__9daPyMng_cFi);
    R(4) = R(31);
    BL(0x80A3A078u, hle_fn_8012E510);
    R(0) = gm_u32(R(31) + 300);
    R(3) = R(31) + 732;
    R(4) = 0;
    R(0) = R(0) & 0xFFFFFFFCu;
    gm_set_u32(R(31) + 300, R(0));
    BL(0x80A3A090u, setRide__5dRc_cFP11dRide_ctr_c_800D98F0);
    R(0) = 0;
    gm_set_u32(R(31) + 628, R(0));
}

/* 0x80A3A0B0: executeState_CarryUp (daEnJumpdai_c::StateID_CarryUp) */
static void jd_executeState_CarryUp(GM_CTX) {
    I2_FN(0x80A3A0B0u);
    int skip_80A3A138 = 0;
    int skip_80A3A150 = 0;
    NV_R(30, JD_RO_1970);
    NV_R(29, R(3));
    R(3) = gm_u8(R(3) + 909);
    R(3) = (uint32_t)(int8_t)R(3);
    BL(0x80A3A0E0u, hle_getPlayer__9daPyMng_cFi);
    R(4) = gm_u32(R(29) + 300);
    NV_R(31, R(3));
    R(0) = R(4) & 0x2u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = R(4) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(4) = 4;
            BL(0x80A3A100u, hle_testFlag__10daPlBase_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) skip_80A3A138 = 1;
        }
    }
    if (!skip_80A3A138) {
        R(0) = gm_u8(R(29) + 304);
        R(4) = 0x80B10000u;
        LFS(0, JD_RO_1AC8);
        R(3) = R(29);
        gm_set_u8(R(29) + 840, R(0));
        R(4) = JD_BSS_7198;
        STFS(R(29) + 276, 0);
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A3A134u; ppc_call_indirect(ctx, base, ctx->ctr); }
        skip_80A3A150 = 1;
    }
    if (!skip_80A3A150) {
        R(3) = R(31);
        BL(0x80A3A140u, hle_fn_80129910);
        R(0) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Y);
        R(3) = (uint32_t)(int16_t)R(3);
        R(0) = R(0) + R(3);
        gm_set_u16(R(29) + AC_ANGLE_Y, R(0));
    }
    LFS(0, JD_RO_19B4);
    R(3) = R(31);
    STFS(R(29) + 1516, 0);
    R(4) = 70;
    BL(0x80A3A164u, hle_testFlag__10daPlBase_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(29) + 492;
        R(4) = 0;
        BL(0x80A3A178u, checkHead__5dBc_cFUl_8006EF40);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(29) + 916);
            R(3) = R(29) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A3A194u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            NV_R(31, 0x80B10000u);
            R(4) = JD_BSS_7198;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A3A1ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(29) + FB_VTABLE);
                R(3) = R(29);
                R(4) = JD_BSS_7198;
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A3A1D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                LFS(1, JD_RO_19B4);
                LFS(0, JD_RO_1ACC);
                STFS(R(29) + AC_SPEED_X, 1);
                STFS(R(29) + AC_SPEED_Y, 0);
                STFS(R(29) + AC_SPEED_Z, 1);
            }
        }
    }
    R(3) = R(29);
    BL(0x80A3A1F0u, hle_fn_3_97090);
}

/* 0x80A3A210: initializeState_CarryUpThrow (daEnJumpdai_c::StateID_CarryUpThrow) */
static void jd_initializeState_CarryUpThrow(GM_CTX) {
    I2_FN(0x80A3A210u);
    int skip_80A3A2B4 = 0;
    NV_R(30, JD_RO_1970);
    NV_R(29, R(3));
    R(3) = gm_u8(R(3) + 909);
    R(3) = (uint32_t)(int8_t)R(3);
    BL(0x80A3A240u, hle_getPlayer__9daPyMng_cFi);
    R(0) = gm_u8(R(29) + 840);
    R(4) = JD_RO_1AD0;
    LFS(1, JD_RO_1AD8);
    NV_R(31, R(3));
    LFS(0, R(3) + AC_SPEED_X);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(2, R(4) + R(0));
    R(3) = R(3) + 492;
    FS(3, F(1) * F(0));
    LFS(1, JD_RO_1ADC);
    STFS(R(29) + AC_SPEED_Y, 1);
    LFS(0, JD_RO_19B4);
    FS(1, F(2) + F(3));
    STFS(R(29) + AC_SPEED_Z, 0);
    STFS(R(29) + AC_SPEED_X, 1);
    BL(0x80A3A280u, isFoot__5dBc_cFv_80070CB0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(31) + AC_SPEED_X);
        LFS(0, JD_RO_1AE0);
        FU(1) = FU(1) & ~0x8000000000000000ull;
        F(1) = frsp(F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = 1;
            gm_set_u16(R(29) + 1582, R(0));
            skip_80A3A2B4 = 1;
        }
    }
    if (!skip_80A3A2B4) {
        R(0) = 0;
        gm_set_u16(R(29) + 1582, R(0));
    }
    R(0) = 1;
    gm_set_u32(R(29) + 1540, R(0));
    R(3) = R(29);
    BL(0x80A3A2C4u, hle_fn_80096F60);
    R(4) = gm_u32(R(29) + 628);
    R(3) = R(29) + 492;
    BL(0x80A3A2D0u, checkHead__5dBc_cFUl_8006EF40);
    R(3) = R(29);
    BL(0x80A3A2D8u, hle_fn_80097050);
    NV_R(30, 0);
    for (;;) {
        R(3) = R(29);
        R(4) = R(30);
        BL(0x80A3A2E8u, hle_fn_3_968A0);
        NV_R(30, R(30) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    LFS(0, R(29) + 1536);
    STFS(R(29) + AC_POS_Z, 0);
}

/* 0x80A3A320: finalizeState_CarryUpThrow (daEnJumpdai_c::StateID_CarryUpThrow) */
static void jd_finalizeState_CarryUpThrow(GM_CTX) {
    R(4) = D_80A392B0;
    gm_set_u32(R(3) + 388, R(4));
}

/* 0x80A3A330: executeState_CarryUpThrow (daEnJumpdai_c::StateID_CarryUpThrow) */
static void jd_executeState_CarryUpThrow(GM_CTX) {
    I2_FN(0x80A3A330u);
    NV_R(31, JD_RO_1970);
    NV_R(30, R(3));
    BL(0x80A3A354u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80A3A35Cu, hle_doSpriteMovement);
    R(3) = R(30);
    BL(0x80A3A364u, hle_fn_3_97020);
    R(3) = R(30);
    BL(0x80A3A36Cu, hle_fn_80096F60);
    R(4) = gm_u32(R(30) + 628);
    R(3) = R(30) + 492;
    BL(0x80A3A378u, checkHead__5dBc_cFUl_8006EF40);
    R(3) = R(30);
    BL(0x80A3A380u, hle_fn_80097050);
    R(3) = R(30) + 492;
    BL(0x80A3A388u, isFoot__5dBc_cFv_80070CB0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u16(R(30) + 1582);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(0, JD_RO_19B4);
            R(0) = -1;
            STFS(R(30) + AC_SPEED_Y, 0);
            R(4) = 0x80B10000u;
            R(3) = R(30);
            STFS(R(30) + AC_SPEED_X, 0);
            R(4) = JD_BSS_7118;
            gm_set_u8(R(30) + 909, R(0));
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A3A3F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            LFS(2, R(30) + AC_SPEED_X);
            R(0) = R(3) + 1;
            LFS(1, JD_RO_1AE0);
            LFS(0, JD_RO_1A24);
            FS(1, F(2) * F(1));
            STFS(R(30) + AC_SPEED_Y, 0);
            STFS(R(30) + AC_SPEED_X, 1);
            gm_set_u16(R(30) + 1582, R(0));
        }
    } else {
        R(0) = gm_u32(R(30) + 628);
        R(0) = R(0) & 0x3C000000u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            LFS(0, JD_RO_1AE4);
            STFS(R(30) + AC_SPEED_Y, 0);
        }
    }
    R(4) = gm_u8(R(30) + 840);
    R(0) = 21;
    R(3) = gm_u32(R(30) + 628);
    { uint32_t s_ = R(4) & 63; R(0) = s_ > 31 ? 0 : R(0) << s_; }
    R(0) = R(3) &R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(30) + AC_SPEED_X);
        R(0) = R(4) ^ 0x1u;
        LFS(0, R(30) + 244);
        FU(1) = FU(1) ^ 0x8000000000000000ull;
        gm_set_u8(R(30) + 840, R(0));
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        STFS(R(30) + AC_SPEED_X, 1);
        STFS(R(30) + 244, 0);
    }
    LFS(1, JD_RO_1A18);
    R(3) = R(30);
    R(4) = R(30) + 172;
    BL(0x80A3A450u, hle_DoStuffAndMarkDead);
    R(3) = R(30);
    R(4) = 0;
    BL(0x80A3A45Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
}

/* 0x80A3A480: initializeState_Move (daEnJumpdai_c::StateID_Move) */
static void jd_initializeState_Move(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, JD_RO_1A1C);
    STFS(R(3) + 276, 0);
}

/* 0x80A3A490: finalizeState_Move (daEnJumpdai_c::StateID_Move) */
static void jd_finalizeState_Move(GM_CTX) {
    R(5) = gm_u8(R(3) + 909);
    R(4) = 18;
    R(5) = (uint32_t)(int8_t)R(5);
    hle_fn_3_96C20(ctx, base); return;
}

/* 0x80A3A4A0: executeState_Move (daEnJumpdai_c::StateID_Move) */
static void jd_executeState_Move(GM_CTX) {
    I2_FN(0x80A3A4A0u);
    gptr sp = gm_frame_sp;
    int skip_80A3A538 = 0;
    int skip_80A3A540 = 0;
    int skip_80A3A548 = 0;
    NV_R(31, JD_RO_1970);
    NV_R(30, R(3));
    BL(0x80A3A4C4u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80A3A4CCu, hle_doSpriteMovement);
    R(3) = R(30);
    BL(0x80A3A4D4u, hle_SomeStrangeModification);
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(30) + 1562);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) skip_80A3A548 = 1;
        if (!skip_80A3A548) {
            R(0) = gm_u16(R(30) + 1552);
            R(3) = 0;
            gm_set_u16(R(30) + 1562, R(3));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) skip_80A3A538 = 1;
            if (!skip_80A3A538) {
                LFS(0, R(30) + 1496);
                STFS(R(30) + AC_SPEED_X, 0);
                skip_80A3A540 = 1;
            }
        }
    }
    if (!skip_80A3A538 && !skip_80A3A540 && !skip_80A3A548) {
        LFS(1, JD_RO_19B4);
        R(3) = 1;
        LFS(0, R(30) + 1088);
        R(0) = 0;
        gm_set_u16(R(30) + 1562, R(3));
        cr_fcmp(ctx, 0, F(0), F(1));
        gm_set_u16(R(30) + 1552, R(0));
        STFS(R(30) + AC_SPEED_X, 1);
        if (CR_BIT(ctx, 2)) skip_80A3A548 = 1;
        if (!skip_80A3A548) {
            gm_set_u16(R(30) + 1552, R(3));
            STFS(R(30) + 1496, 0);
            skip_80A3A548 = 1;
        }
    }
    if (!skip_80A3A540 && !skip_80A3A548) {
        LFS(0, JD_RO_19B4);
        STFS(R(30) + AC_SPEED_X, 0);
    }
    if (!skip_80A3A548) {
        R(0) = 0;
        gm_set_u16(R(30) + 1552, R(0));
    }
    LFS(1, JD_RO_1A18);
    R(3) = R(30);
    R(4) = R(30) + 172;
    BL(0x80A3A558u, hle_DoStuffAndMarkDead);
    LFS(0, JD_RO_19B4);
    R(3) = R(30);
    STFS(R(30) + 1516, 0);
    BL(0x80A3A568u, hle_fn_3_97090);
    R(5) = 0x80B10000u;
    R(0) = gm_u8(JD_BSS_720C);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80B10000u;
        LFS(1, JD_RO_1AE8);
        R(3) = JD_BSS_7210;
        LFS(0, JD_RO_1A24);
        R(0) = 1;
        STFS(JD_BSS_7210, 1);
        STFS(JD_BSS_7214, 0);
        gm_set_u8(JD_BSS_720C, R(0));
    }
    R(5) = 0x80B10000u;
    R(3) = R(30);
    R(4) = JD_BSS_7210;
    LFS(1, JD_BSS_7210);
    LFS(0, JD_BSS_7214);
    R(5) = sp + 8;
    STFS(sp + 8, 1);
    R(4) = 18;
    STFS(sp + 12, 0);
    BL(0x80A3A5C0u, hle_fn_3_968D0);
}

/* 0x80A3A5E0: initializeState_EatOut (vtable + 0x1E4) */
static void jd_initializeState_EatOut(GM_CTX) {
    I2_FN(0x80A3A5E0u);
    NV_R(31, JD_RO_1970);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 872);
    BL(0x80A3A608u, hle_search__7fBase_cFUi);
    R(0) = gm_u8(R(30) + 840);
    R(4) = JD_RO_1AF0;
    LFS(0, R(3) + AC_SPEED_X);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(2, JD_RO_1A18);
    LFS(3, R(4) + R(0));
    LFS(1, JD_RO_19B4);
    FS(4, F(3) + F(0));
    STFS(R(30) + AC_SPEED_Y, 2);
    LFS(0, JD_RO_1AF0);
    STFS(R(30) + AC_SPEED_Z, 1);
    FU(2) = FU(4) & ~0x8000000000000000ull;
    STFS(R(30) + AC_SPEED_X, 4);
    F(1) = frsp(F(2));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(30) + AC_SPEED_X, 3);
    }
    R(0) = 0;
    R(3) = 3;
    gm_set_u16(R(30) + 1120, R(3));
    gm_set_u8(R(30) + 1122, R(0));
    gm_set_u32(R(30) + 388, R(0));
}

/* 0x80A3A680: finalizeState_EatOut (vtable + 0x1EC) */
static void jd_finalizeState_EatOut(GM_CTX) {
    R(4) = 0x80A40000u;
    R(0) = 0;
    R(4) = D_80A392B0;
    gm_set_u8(R(3) + 876, R(0));
    gm_set_u32(R(3) + 388, R(4));
}

/* 0x80A3A6A0: executeState_EatOut (vtable + 0x1E8) */
static void jd_executeState_EatOut(GM_CTX) {
    I2_FN(0x80A3A6A0u);
    NV_R(31, JD_RO_1970);
    NV_R(30, R(3));
    BL(0x80A3A6C4u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80A3A6CCu, hle_doSpriteMovement);
    R(3) = R(30) + 492;
    BL(0x80A3A6D4u, checkFootEnm__5dBc_cFv_80072BC0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = (uint32_t)gm_s16(R(30) + 1120);
        R(0) = R(3) - 1;
        gm_set_u16(R(30) + 1120, R(0));
        R(0) = (uint32_t)(int16_t)R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 1)) {
            LFS(1, R(30) + AC_SPEED_X);
            LFS(0, JD_RO_1B00);
            LFS(2, JD_RO_1AFC);
            FS(0, F(1) * F(0));
            STFS(R(30) + AC_SPEED_Y, 2);
            STFS(R(30) + AC_SPEED_X, 0);
        } else {
            LFS(0, JD_RO_19B4);
            R(4) = 0x80B10000u;
            STFS(R(30) + AC_SPEED_Y, 0);
            R(3) = R(30);
            R(4) = JD_BSS_7118;
            STFS(R(30) + AC_SPEED_X, 0);
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A3A734u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = R(30) + 492;
    R(4) = 0;
    BL(0x80A3A740u, checkWall__5dBc_cFPf_8006FA40);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(30) + AC_SPEED_X);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        STFS(R(30) + AC_SPEED_X, 0);
    }
}

/* 0x80A3A770: setDeathInfo_Quake (vtable + 0x144) */
static void jd_setDeathInfo_Quake(GM_CTX) {
}

/* 0x80A3A780: add2ToYSpeed (vtable + 0x214) (dEn_c's slot: add2ToYSpeed) */
static void jd_add2ToYSpeed(GM_CTX) {
}

/* 0x80A3A790: dtor (vtable + 0x48) */
static void jd_dtor(GM_CTX) {
    I2_FN(0x80A3A790u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1592;
        BL(0x80A3A7C0u, hle_fn_8016A780);
        R(3) = R(30) + 1360;
        R(4) = -1;
        BL(0x80A3A7CCu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1328;
        R(4) = -1;
        BL(0x80A3A7D8u, __dt__16dHeapAllocator_cFv_80069060);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x80A3A7ECu, hle___dt__5dEn_cFv);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A3A7FCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80A3A820: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, jumpdai_static_init_3a820: static initialiser of daEnJumpdai_c: its state objects Move 0x80B17118, CarryUp 0x80B17158, CarryUpThrow 0x80B17198 from the function table 0x80AF4240 and the virtual state EatOut 0x80B171D4 on the base state from fn_3_97E70, each with its name 0x80AF42D0.. and registered for destruction) */
static void jd_staticInit(GM_CTX) {
    I2_FN(0x80A3A820u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80AF0000u);
    NV_R(28, 0x80B10000u);
    NV_R(29, JD_PROFILE);
    R(3) = JD_PTMF;
    NV_R(27, gm_u32(JD_PTMF));
    R(6) = JD_PTMF + 12;
    R(5) = JD_PTMF + 24;
    R(12) = gm_u32(JD_PTMF + 4);
    NV_R(28, JD_BSS_7108);
    R(11) = gm_u32(JD_PTMF + 8);
    R(4) = JD_STR_MOVE;
    R(10) = gm_u32(JD_PTMF + 12);
    R(3) = JD_BSS_7118;
    R(9) = gm_u32(JD_PTMF + 16);
    R(8) = gm_u32(JD_PTMF + 20);
    R(7) = gm_u32(JD_PTMF + 24);
    R(6) = gm_u32(JD_PTMF + 28);
    R(0) = gm_u32(JD_PTMF + 32);
    gm_set_u32(sp + 116, R(27));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80A3A8A4u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80AF0000u);
    R(3) = JD_BSS_7118;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, JD_DATA_4384);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x80A40000u);
    R(11) = gm_u32(sp + 148);
    R(4) = D_80A3AB80;
    R(10) = gm_u32(sp + 128);
    R(5) = JD_BSS_7108;
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(JD_BSS_7118, R(30));
    gm_set_u32(JD_BSS_7124, R(27));
    gm_set_u32(JD_BSS_7128, R(12));
    gm_set_u32(JD_BSS_712C, R(11));
    gm_set_u32(JD_BSS_7130, R(10));
    gm_set_u32(JD_BSS_7134, R(9));
    gm_set_u32(JD_BSS_7138, R(8));
    gm_set_u32(JD_BSS_713C, R(7));
    gm_set_u32(JD_BSS_7140, R(6));
    gm_set_u32(JD_BSS_7144, R(0));
    BL(0x80A3A90Cu, __register_global_object_809A2E40);
    R(3) = JD_PTMF + 36;
    R(6) = JD_PTMF + 48;
    R(5) = JD_PTMF + 60;
    NV_R(27, gm_u32(JD_PTMF + 36));
    R(12) = gm_u32(JD_PTMF + 40);
    R(4) = JD_STR_CARRYUP;
    R(11) = gm_u32(JD_PTMF + 44);
    R(3) = JD_BSS_7158;
    R(10) = gm_u32(JD_PTMF + 48);
    R(9) = gm_u32(JD_PTMF + 52);
    R(8) = gm_u32(JD_PTMF + 56);
    R(7) = gm_u32(JD_PTMF + 60);
    R(6) = gm_u32(JD_PTMF + 64);
    R(0) = gm_u32(JD_PTMF + 68);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A3A96Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = JD_BSS_7158;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = D_80A3AB80;
    R(11) = gm_u32(sp + 112);
    R(5) = JD_BSS_7148;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(JD_BSS_7158, R(30));
    gm_set_u32(JD_BSS_7164, R(27));
    gm_set_u32(JD_BSS_7168, R(12));
    gm_set_u32(JD_BSS_716C, R(11));
    gm_set_u32(JD_BSS_7170, R(10));
    gm_set_u32(JD_BSS_7174, R(9));
    gm_set_u32(JD_BSS_7178, R(8));
    gm_set_u32(JD_BSS_717C, R(7));
    gm_set_u32(JD_BSS_7180, R(6));
    gm_set_u32(JD_BSS_7184, R(0));
    BL(0x80A3A9C8u, __register_global_object_809A2E40);
    R(3) = JD_PTMF + 72;
    R(6) = JD_PTMF + 84;
    R(5) = JD_PTMF + 96;
    NV_R(27, gm_u32(JD_PTMF + 72));
    R(12) = gm_u32(JD_PTMF + 76);
    R(4) = JD_STR_CARRYUPTHROW;
    R(11) = gm_u32(JD_PTMF + 80);
    R(3) = JD_BSS_7198;
    R(10) = gm_u32(JD_PTMF + 84);
    R(9) = gm_u32(JD_PTMF + 88);
    R(8) = gm_u32(JD_PTMF + 92);
    R(7) = gm_u32(JD_PTMF + 96);
    R(6) = gm_u32(JD_PTMF + 100);
    R(0) = gm_u32(JD_PTMF + 104);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A3AA28u, hle___ct__12dStateBase_cFPCc);
    R(3) = JD_BSS_7198;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80A3AB80;
    R(11) = gm_u32(sp + 76);
    R(5) = JD_BSS_7188;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(JD_BSS_7198, R(30));
    gm_set_u32(JD_BSS_71A4, R(27));
    gm_set_u32(JD_BSS_71A8, R(12));
    gm_set_u32(JD_BSS_71AC, R(11));
    gm_set_u32(JD_BSS_71B0, R(10));
    gm_set_u32(JD_BSS_71B4, R(9));
    gm_set_u32(JD_BSS_71B8, R(8));
    gm_set_u32(JD_BSS_71BC, R(7));
    gm_set_u32(JD_BSS_71C0, R(6));
    gm_set_u32(JD_BSS_71C4, R(0));
    BL(0x80A3AA84u, __register_global_object_809A2E40);
    R(5) = JD_DATA_42AC;
    R(4) = JD_DATA_42B8;
    R(3) = JD_DATA_42C4;
    R(11) = gm_u32(JD_DATA_42AC);
    R(10) = gm_u32(JD_DATA_42B0);
    NV_R(27, JD_STR_EATOUT);
    R(9) = gm_u32(JD_DATA_42B4);
    R(8) = gm_u32(JD_DATA_42B8);
    R(7) = gm_u32(JD_DATA_42BC);
    R(6) = gm_u32(JD_DATA_42C0);
    R(5) = gm_u32(JD_DATA_42C4);
    R(4) = gm_u32(JD_DATA_42C8);
    R(0) = gm_u32(JD_DATA_42CC);
    gm_set_u32(sp + 8, R(11));
    gm_set_u32(sp + 12, R(10));
    gm_set_u32(sp + 16, R(9));
    gm_set_u32(sp + 20, R(8));
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    gm_set_u32(sp + 36, R(4));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A3AAE0u, hle_fn_3_97E70);
    NV_R(31, R(3));
    R(4) = R(27);
    R(3) = JD_BSS_71D4;
    BL(0x80A3AAF0u, hle___ct__12dStateBase_cFPCc);
    R(3) = JD_BSS_71D4;
    NV_R(30, gm_u32(sp + 32));
    NV_R(29, gm_u32(sp + 36));
    R(6) = 0x80AF0000u;
    R(12) = gm_u32(sp + 40);
    R(6) = JD_DATA_4350;
    R(11) = gm_u32(sp + 20);
    R(4) = 0x80A40000u;
    R(10) = gm_u32(sp + 24);
    R(4) = D_80A3ABE0;
    R(9) = gm_u32(sp + 28);
    R(5) = JD_BSS_71C8;
    R(8) = gm_u32(sp + 8);
    R(7) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(JD_BSS_71E0, R(30));
    gm_set_u32(JD_BSS_71E4, R(29));
    gm_set_u32(JD_BSS_71E8, R(12));
    gm_set_u32(JD_BSS_71EC, R(11));
    gm_set_u32(JD_BSS_71F0, R(10));
    gm_set_u32(JD_BSS_71F4, R(9));
    gm_set_u32(JD_BSS_71F8, R(8));
    gm_set_u32(JD_BSS_71FC, R(7));
    gm_set_u32(JD_BSS_7200, R(0));
    gm_set_u32(JD_BSS_71D4, R(6));
    gm_set_u32(JD_BSS_7204, R(31));
    BL(0x80A3AB5Cu, __register_global_object_809A2E40);
    R(11) = sp + 176;
}

/* 0x80A3AC40: a state's base StateID (sFStateVirtualID_c: returns lbl_80358104, 0x80358104) - (gm_en_enemies.c, jumpdai_base_state_eatout_3ac40: returns the dEn_c state 0x80358104, the base of daEnJumpdai_c's StateID_EatOut) */
static void jd_superID_EatOut(GM_CTX) {
    R(3) = D_80358104;
}

/* ================================================================== daEnJumpPuku_c (jp, linked 0x80A3AF30-0x80A3D4DF) */

/* 0x80A3AF30: the profile's build (EN_JUMPPUKU): new daEnJumpPuku_c, its constructor inlined */
static void jp_build(GM_CTX) {
    I2_FN(0x80A3AF30u);
    R(3) = 1544;
    BL(0x80A3AF50u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A3AF60u, hle___ct__5dEn_cFv);
        R(4) = 0x80AF0000u;
        R(3) = R(30) + 1316;
        R(4) = JP_VTABLE;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80A3AF74u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80A3AF84u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1412);
        R(3) = R(29);
        BL(0x80A3AF90u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = 0x80AD0000u;
        R(4) = 0x80330000u;
        R(3) = JP_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(3));
        R(4) = D_803295D8;
        gm_set_u32(R(30) + 1468, R(31));
        R(3) = R(30) + 1484;
        gm_set_u32(R(30) + 1472, R(4));
        gm_set_u32(R(30) + 1476, R(31));
        gm_set_u32(R(30) + 1480, R(31));
        BL(0x80A3AFBCu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329548;
        gm_set_u32(R(30) + 1472, R(3));
        gm_set_u32(R(30) + 1512, R(31));
    }
    R(3) = R(30);
}

/* 0x80A3AFF0: create (vtable + 0x8) */
static void jp_create(GM_CTX) {
    I2_FN(0x80A3AFF0u);
    NV_R(31, JP_RO_1B20);
    NV_R(30, R(3));
    BL(0x80A3B014u, hle_fn_3_98B20);
    R(0) = gm_u32(R(30) + 4);
    LFS(0, JP_RO_1B90);
    R(0) = R(0) & 0xFu;
    CR0(ctx, R(0));
    STFS(R(30) + AC_SCALE_X, 0);
    gm_set_u32(R(30) + 1520, R(0));
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u8(R(30) + 840, R(0));
    } else {
        R(3) = R(30);
        R(4) = R(30) + 172;
        BL(0x80A3B04Cu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
        gm_set_u8(R(30) + 840, R(3));
    }
    R(0) = gm_u8(R(30) + 840);
    R(3) = 0x80430000u;
    LFS(0, JP_RO_1B94);
    R(3) = D_8042C1A4;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    STFS(R(30) + 208, 0);
    R(0) = (uint32_t)gm_s16(R(3) + R(0));
    R(4) = R(30);
    gm_set_u16(R(30) + AC_ANGLE_Y, R(0));
    R(3) = R(30) + 328;
    R(5) = JP_RO_1B30;
    STFS(R(30) + 212, 0);
    STFS(R(30) + 216, 0);
    STFS(R(30) + 800, 0);
    STFS(R(30) + 804, 0);
    BL(0x80A3B090u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 328;
    BL(0x80A3B098u, hle_ActivePhysics_AddToList);
    R(4) = R(30);
    R(3) = R(30) + 492;
    R(5) = JP_RO_1B54;
    R(7) = JP_RO_1B60;
    R(6) = 0;
    BL(0x80A3B0B0u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(0) = gm_u8(R(30) + 840);
    R(4) = 0x80B10000u;
    R(5) = JP_RO_1B88;
    R(3) = R(30);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = JP_BSS_7228;
    LFS(0, R(5) + R(0));
    STFS(R(30) + AC_SPEED_X, 0);
    STFS(R(30) + 244, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A3B0E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A3B100: execute (vtable + 0x20) */
static void jp_execute(GM_CTX) {
    I2_FN(0x80A3B100u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A3B128u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80A3B134u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
}

/* 0x80A3B150: draw (vtable + 0x2C) */
static void jp_draw(GM_CTX) {
    I2_FN(0x80A3B150u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, R(3));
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
    BL(0x80A3B1A4u, hle_fn_80064AF0);
    LFS(3, sp + 48);
    R(3) = R(31) + 124;
    LFS(2, sp + 44);
    LFS(1, sp + 40);
    BL(0x80A3B1B8u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 22);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A3B1CCu, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 20);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A3B1E0u, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A3B1F4u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80A3B200u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(2, R(31) + 1132);
    R(3) = R(31) + 1348;
    LFS(1, R(31) + 1128);
    R(4) = sp + 28;
    LFS(0, R(31) + 1124);
    STFS(sp + 28, 0);
    STFS(sp + 32, 1);
    STFS(sp + 36, 2);
    BL(0x80A3B224u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80A3B230u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A3B244u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A3B260: Normal_VsPlHitCheck (vtable + 0xF8) */
static void jp_Normal_VsPlHitCheck(GM_CTX) {
    I2_FN(0x80A3B260u);
    gptr sp = gm_frame_sp;
    int skip_80A3B304 = 0;
    R(12) = gm_u32(R(3) + 916);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    R(12) = gm_u32(R(12) + 40);
    NV_R(30, 0);
    NV_R(31, gm_u32(R(5) + 4));
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A3B29Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = JP_BSS_72E8;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A3B2B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(27);
        R(4) = R(28);
        R(5) = R(29);
        R(6) = 0;
        BL(0x80A3B2D8u, hle_usedForDeterminingStatePress_or_playerCollision);
        NV_R(30, R(3));
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 1);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(30), 3);
        if (!CR_BIT(ctx, 2)) skip_80A3B304 = 1;
    }
    if (!skip_80A3B304) {
        R(0) = 0;
        gm_set_u8(R(27) + 1536, R(0));
        R(3) = R(27);
        R(4) = R(31);
        BL(0x80A3B300u, hle_fn_3_98690);
        R(11) = sp + 32;
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 2);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80AD0000u;
        LFS(1, JP_RO_1B98);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1020);
        R(4) = 1;
        LFS(2, R(31) + 268);
        R(5) = 0;
        R(6) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A3B338u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 0x80AD0000u;
        LFS(1, R(27) + AC_SPEED_Y);
        LFS(0, JP_RO_1B94);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            R(11) = sp + 32;
            return;
        }
        STFS(R(27) + AC_SPEED_Y, 0);
        R(11) = sp + 32;
        return;
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(4) = R(27);
    R(5) = 0;
    R(12) = gm_u32(R(12) + 1012);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A3B370u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 32;
}

/* 0x80A3B390: Normal_VsYoshiHitCheck (vtable + 0xFC) */
static void jp_Normal_VsYoshiHitCheck(GM_CTX) {
    I2_FN(0x80A3B390u);
    gptr sp = gm_frame_sp;
    R(12) = gm_u32(R(3) + 916);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    R(12) = gm_u32(R(12) + 40);
    NV_R(30, 0);
    NV_R(31, gm_u32(R(5) + 4));
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A3B3CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = JP_BSS_72E8;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A3B3E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(27);
        R(4) = R(28);
        R(5) = R(29);
        R(6) = 0;
        BL(0x80A3B408u, hle_usedForDeterminingStatePress_or_playerCollision);
        NV_R(30, R(3));
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 1);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(27);
        R(4) = R(31);
        BL(0x80A3B420u, fn_800A0FB0);
    } else {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = R(27);
        R(5) = 0;
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A3B440u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(11) = sp + 32;
}

/* 0x80A3B460: (by use) 1 virtual / pointer call */
static void jp_fB460(GM_CTX) {
    I2_FN(0x80A3B460u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(4);
    NV_R(30, 0x80AD0000u);
    { uint32_t ea_ = JP_RO_1BA0; R(11) = gm_u32(ea_); R(30) = ea_; }
    R(5) = gm_u32(R(30) + 28);
    R(12) = gm_u32(R(4) + FB_VTABLE);
    R(4) = 0x80430000u;
    NV_R(29, gm_u8(R(31) + 840));
    R(4) = D_8042C1B0;
    gm_set_u32(sp + 36, R(5));
    R(0) = rotl32(R(29), 2) & 0xFFFFFFFCu;
    R(10) = gm_u32(R(30) + 4);
    R(9) = gm_u32(R(30) + 8);
    R(8) = gm_u32(R(30) + 12);
    R(7) = gm_u32(R(30) + 16);
    R(6) = gm_u32(R(30) + 20);
    R(5) = gm_u32(R(30) + 24);
    gm_set_u32(sp + 8, R(11));
    LFS(0, R(4) + R(0));
    R(12) = gm_u32(R(12) + 108);
    gm_set_u32(sp + 12, R(10));
    gm_set_u32(sp + 16, R(9));
    gm_set_u32(sp + 20, R(8));
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    STFS(sp + 8, 0);
    gm_set_u8(sp + 36, R(29));
    ctx->ctr = R(12);
    { ctx->lr = 0x80A3B4F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(7) = gm_u8(R(3) + 0);
    R(6) = 1;
    LFS(2, sp + 12);
    R(0) = R(29) & 0xFFu;
    LFS(3, sp + 8);
    LFS(1, sp + 16);
    LFS(0, sp + 20);
    R(5) = gm_u32(sp + 24);
    R(4) = gm_u32(sp + 28);
    R(3) = gm_u32(sp + 32);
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

/* 0x80A3B560: hitCallback_Slip (vtable + 0x104) */
static void jp_hitCallback_Slip(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 304);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A3B570: hitCallback_Fire (vtable + 0x130) */
static void jp_hitCallback_Fire(GM_CTX) {
    I2_FN(0x80A3B570u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(29, R(3));
    NV_R(30, gm_u32(R(5) + 4));
    NV_R(31, gm_u32(D_8042A050));
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A3B5ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(4) = 0x80430000u;
    R(3) = 0x80430000u;
    LFS(1, D_8042CC88);
    LFS(2, D_8042CC8C);
    R(3) = R(31);
    R(4) = R(29);
    R(6) = (uint32_t)(int8_t)R(0);
    R(5) = 1;
    BL(0x80A3B5D4u, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(D_80429D5C));
    R(4) = R(29) + 172;
    BL(0x80A3B5E8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 379;
    R(6) = 0;
    BL(0x80A3B5FCu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(0) = 1;
    gm_set_u8(R(29) + 1536, R(0));
    R(3) = R(29);
    R(4) = R(30);
    BL(0x80A3B610u, hle_fn_3_98690);
    R(3) = 1;
}

/* 0x80A3B630: hitCallback_HipAttk (vtable + 0x118) */
static void jp_hitCallback_HipAttk(GM_CTX) {
    I2_FN(0x80A3B630u);
    gptr sp = gm_frame_sp;
    NV_R(29, gm_u32(R(5) + 4));
    R(5) = 0x80430000u;
    LFS(1, R(3) + AC_POS_Z);
    NV_R(27, R(3));
    LFS(0, R(3) + 216);
    NV_R(28, R(4));
    R(12) = gm_u32(R(29) + FB_VTABLE);
    FS(4, F(1) + F(0));
    LFS(3, R(3) + AC_POS_Y);
    LFS(2, R(3) + 212);
    LFS(1, R(3) + AC_POS_X);
    LFS(0, R(3) + 208);
    FS(2, F(3) + F(2));
    R(12) = gm_u32(R(12) + 108);
    R(3) = R(29);
    FS(0, F(1) + F(0));
    STFS(sp + 28, 4);
    NV_R(30, gm_u32(D_8042A050));
    STFS(sp + 44, 0);
    STFS(sp + 12, 2);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A3B69Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(3) = R(29);
    NV_R(31, (uint32_t)(int8_t)R(0));
    BL(0x80A3B6ACu, calcPlFumiCnt__10dEnCombo_cFP8dActor_c_8009F5F0);
    R(5) = 0x80430000u;
    R(4) = 0x80430000u;
    LFS(1, D_8042CC88);
    R(5) = R(3);
    LFS(2, D_8042CC8C);
    R(3) = R(30);
    R(4) = R(27);
    R(6) = R(31);
    BL(0x80A3B6D0u, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
    R(4) = 0x80AD0000u;
    LFS(1, R(28) + 148);
    LFS(2, R(28) + 144);
    R(3) = 0x80AF0000u;
    LFS(0, JP_RO_1BC0);
    R(3) = JP_DATA_43C4;
    STFS(sp + 32, 2);
    R(5) = sp + 32;
    R(4) = 0;
    R(6) = 0;
    STFS(sp + 36, 1);
    R(7) = 0;
    STFS(sp + 40, 0);
    BL(0x80A3B708u, createEffect_change__3dEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8008F9F0);
    R(0) = 1;
    gm_set_u8(R(27) + 1536, R(0));
    R(3) = R(27);
    R(4) = R(29);
    BL(0x80A3B71Cu, hle_fn_3_98690);
    R(3) = 1;
    R(11) = sp + 80;
}

/* 0x80A3B740: hitCallback_YoshiHipAttk (vtable + 0x11C) */
static void jp_hitCallback_YoshiHipAttk(GM_CTX) {
    hle_fn_3_98860(ctx, base); return;
}

/* 0x80A3B750: hitCallback_Large (vtable + 0x108) */
static void jp_hitCallback_Large(GM_CTX) {
    I2_FN(0x80A3B750u);
    gptr sp = gm_frame_sp;
    NV_R(31, JP_RO_1B20);
    NV_R(29, R(3));
    NV_R(28, gm_u32(R(5) + 4));
    LFS(1, R(3) + AC_POS_X);
    LFS(0, R(3) + 208);
    LFS(3, R(28) + AC_POS_X);
    LFS(2, R(28) + 208);
    FS(1, F(1) + F(0));
    FS(2, F(3) + F(2));
    BL(0x80A3B798u, hle_fn_80064A30);
    R(12) = gm_u32(R(28) + FB_VTABLE);
    NV_R(30, R(3) & 0xFFu);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A3B7B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80430000u;
    R(0) = 0x43300000u;
    R(4) = D_8042C1A0;
    gm_set_u32(sp + 88, R(0));
    R(0) = gm_u8(R(4) + R(30));
    LFS(1, R(28) + AC_SPEED_X);
    R(0) = (uint32_t)(int8_t)R(0);
    LFS(0, R(29) + AC_SPEED_X);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 92, R(0));
    FS(1, F(1) - F(0));
    { uint32_t ea_ = JP_RO_1BF0; FU(3) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 88; FU(2) = ld64(base, ea_); }
    LFS(0, JP_RO_1BE8);
    FS(8, F(2) - F(3));
    NV_R(28, gm_u8(R(3) + 0));
    FS(8, F(8) + F(1));
    cr_fcmp(ctx, 0, F(8), F(0));
    if (CR_BIT(ctx, 1)) {
        FU(8) = FU(0);
    } else {
        LFS(0, JP_RO_1BEC);
        cr_fcmp(ctx, 0, F(8), F(0));
        if (CR_BIT(ctx, 0)) {
            FU(8) = FU(0);
        }
    }
    R(5) = JP_RO_1BC8;
    F(7) = frsp(F(8));
    R(11) = gm_u32(JP_RO_1BCC);
    R(4) = 1;
    R(10) = gm_u32(JP_RO_1BD0);
    R(0) = 2;
    R(9) = gm_u32(JP_RO_1BD4);
    R(8) = gm_u32(JP_RO_1BD8);
    R(3) = 1;
    R(7) = gm_u32(JP_RO_1BDC);
    R(6) = gm_u32(JP_RO_1BE0);
    gm_set_u32(sp + 60, R(11));
    R(5) = gm_u32(JP_RO_1BE4);
    gm_set_u32(sp + 84, R(5));
    LFS(6, sp + 60);
    gm_set_u32(sp + 64, R(10));
    R(12) = gm_u32(JP_RO_1BC8);
    gm_set_u32(sp + 68, R(9));
    LFS(1, sp + 64);
    LFS(0, sp + 68);
    LFS(3, R(29) + AC_POS_Z);
    LFS(4, R(29) + AC_POS_Y);
    LFS(5, R(29) + AC_POS_X);
    gm_set_u32(sp + 56, R(12));
    LFS(2, JP_RO_1BC0);
    gm_set_u8(R(29) + 1074, R(4));
    STFS(R(29) + 1044, 7);
    STFS(R(29) + 1048, 6);
    STFS(R(29) + 1052, 1);
    STFS(R(29) + 1056, 0);
    gm_set_u32(R(29) + 1060, R(8));
    gm_set_u32(R(29) + 1064, R(7));
    gm_set_u32(R(29) + 1068, R(6));
    gm_set_u8(R(29) + 1072, R(30));
    gm_set_u8(R(29) + 1073, R(28));
    gm_set_u8(R(29) + 1536, R(0));
    gm_set_u8(sp + 84, R(30));
    gm_set_u8(sp + 85, R(28));
    STFS(sp + 44, 5);
    STFS(sp + 12, 4);
    STFS(sp + 28, 3);
    STFS(sp + 40, 2);
    gm_set_u32(sp + 72, R(8));
    gm_set_u32(sp + 76, R(7));
    gm_set_u32(sp + 80, R(6));
    STFS(sp + 56, 8);
}

/* 0x80A3B8F0: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; 1 virtual / pointer call */
static void jp_fB8F0(GM_CTX) {
    I2_FN(0x80A3B8F0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    NV_R(28, 0x80AF0000u);
    NV_R(29, 0x80AD0000u);
    R(5) = gm_u32(D_80377C48);
    NV_R(27, R(3));
    NV_R(28, JP_PROFILE);
    NV_R(29, JP_RO_1B20);
    R(4) = -1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 1316;
    BL(0x80A3B934u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = JP_DATA_43D4;
    R(3) = gm_u32(D_8042A038);
    R(4) = JP_DATA_43E8;
    R(3) = R(3) + 4;
    BL(0x80A3B94Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(27) + 1344, R(3));
    R(3) = R(27) + 1344;
    R(4) = JP_DATA_43E8;
    BL(0x80A3B95Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(30, R(3));
    R(3) = R(27) + 1348;
    R(4) = sp + 24;
    R(5) = R(27) + 1316;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A3B980u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(27) + 1348;
    BL(0x80A3B988u, hle_sub_80064BD0);
    R(3) = R(27) + 1344;
    R(4) = JP_DATA_43F4;
    BL(0x80A3B994u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(27) + 1412;
    R(4) = sp + 20;
    gm_set_u32(sp + 20, R(30));
    R(5) = sp + 16;
    R(6) = R(27) + 1316;
    R(7) = 0;
    BL(0x80A3B9B8u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 32, R(31));
    R(3) = R(27) + 1412;
    R(4) = R(27) + 1348;
    R(5) = sp + 32;
    R(6) = 0;
    BL(0x80A3B9D0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, JP_RO_1B90);
    R(3) = R(27) + 1348;
    R(4) = R(27) + 1412;
    BL(0x80A3B9E0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, JP_RO_1BF8);
    R(3) = R(27) + 1412;
    BL(0x80A3B9ECu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(27) + 1344;
    R(4) = JP_DATA_43E8;
    BL(0x80A3B9F8u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(27) + 1468, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(27) + 1316;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(27) + 1472;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(30));
    BL(0x80A3BA20u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(0) = gm_u32(R(27) + 1468);
    R(3) = R(27) + 1472;
    gm_set_u32(sp + 28, R(0));
    R(4) = R(27) + 1348;
    R(5) = sp + 28;
    R(6) = 0;
    R(7) = 1;
    BL(0x80A3BA40u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(27) + 1348);
    R(3) = R(27) + 1348;
    R(4) = R(27) + 1472;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A3BA58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, JP_RO_1B94);
    R(3) = R(27) + 1472;
    R(4) = 0;
    BL(0x80A3BA68u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, JP_RO_1B94);
    R(3) = R(27) + 1472;
    R(4) = 0;
    BL(0x80A3BA78u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(27) + 1316;
    BL(0x80A3BA80u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(11) = sp + 64;
}

/* 0x80A3BAA0: (by use) no calls */
static void jp_fBAA0(GM_CTX) {
    R(4) = 0x80430000u;
    R(3) = 0x80430000u;
    R(4) = gm_u32(D_80429DD0);
    R(3) = gm_u32(D_80429E00);
    R(4) = R(4) + 0x90000u;
    LFS(0, R(4) - 344);
    LFS(1, R(3) + 56);
    FS(1, F(1) - F(0));
}

/* 0x80A3BAD0: (by use) no calls */
static void jp_fBAD0(GM_CTX) {
    GM_FRAME(48); GM_NV_KEEP;   /* (the PowerPC code makes its frame after the first loads: the same registers) */
    gptr sp = gm_frame_sp;
    R(6) = 0x80AD0000u;
    { uint32_t ea_ = JP_RO_1C00; R(5) = gm_u32(ea_); R(6) = ea_; }
    F(6) = frsp(F(2));
    R(9) = gm_u32(R(6) + 16);
    F(7) = frsp(F(1));
    R(8) = gm_u32(R(6) + 20);
    F(5) = frsp(F(3));
    R(7) = gm_u32(R(6) + 24);
    gm_set_u32(sp + 8, R(5));
    F(0) = frsp(F(4));
    R(12) = gm_u32(R(6) + 4);
    R(0) = 1;
    R(11) = gm_u32(R(6) + 8);
    R(10) = gm_u32(R(6) + 12);
    R(6) = gm_u32(R(6) + 28);
    gm_set_u32(sp + 36, R(6));
    R(5) = gm_u8(R(3) + 840);
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    STFS(sp + 8, 1);
    STFS(sp + 12, 2);
    STFS(sp + 16, 3);
    STFS(sp + 20, 4);
    gm_set_u8(sp + 36, R(5));
    gm_set_u8(sp + 37, R(4));
    gm_set_u8(R(3) + 1074, R(0));
    STFS(R(3) + 1044, 7);
    STFS(R(3) + 1048, 6);
    STFS(R(3) + 1052, 5);
    STFS(R(3) + 1056, 0);
    gm_set_u32(R(3) + 1060, R(9));
    gm_set_u32(R(3) + 1064, R(8));
    gm_set_u32(R(3) + 1068, R(7));
    gm_set_u8(R(3) + 1072, R(5));
    gm_set_u8(R(3) + 1073, R(4));
}

/* 0x80A3BB80: (by use) calls cvtSndObjctPos, startSound; 2 virtual / pointer calls */
static void jp_fBB80(GM_CTX) {
    I2_FN(0x80A3BB80u);
    gptr sp = gm_frame_sp;
    R(7) = 0x80AD0000u;
    R(5) = 0x80430000u;
    R(7) = JP_RO_1B20;
    LFS(1, JP_RO_1C20);
    NV_R(31, R(3));
    R(5) = gm_u32(D_80429DD0);
    LFS(0, R(3) + AC_POS_Y);
    R(5) = R(5) + 0x90000u;
    FS(0, F(1) + F(0));
    LFS(2, R(5) - 316);
    cr_fcmp(ctx, 0, F(0), F(2));
    if (CR_BIT(ctx, 0)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(3) + 1520);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0x80430000u;
                R(4) = gm_u32(D_8042A100);
                LFS(0, R(4) + 2240);
                STFS(R(3) + AC_SPEED_X, 0);
            } else {
                R(4) = gm_u16(R(3) + 1532);
                R(5) = JP_RO_1B70;
                R(0) = gm_u8(R(3) + 840);
                R(6) = rotl32(R(4), 3) & 0xFFFFFFF8u;
                R(4) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(0) = R(5) + R(6);
                LFS(0, R(4) + R(0));
                STFS(R(3) + AC_SPEED_X, 0);
            }
            LFS(0, JP_RO_1C24);
            R(4) = 0x80B10000u;
            STFS(R(3) + AC_SPEED_Y, 0);
            R(3) = R(31);
            R(4) = JP_BSS_7228;
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A3BC2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = 0x80430000u;
            LFS(0, R(31) + AC_POS_Z);
            R(4) = gm_u32(D_80429DD0);
            R(5) = 0x80430000u;
            LFS(1, R(31) + AC_POS_Y);
            R(3) = sp + 8;
            LFS(2, R(31) + AC_POS_X);
            R(6) = R(4) + 0x90000u;
            STFS(sp + 16, 2);
            R(4) = sp + 16;
            NV_R(31, gm_u32(D_80429D5C));
            STFS(sp + 20, 1);
            STFS(sp + 24, 0);
            LFS(0, R(6) - 316);
            STFS(sp + 20, 0);
            BL(0x80A3BC6Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(31);
            R(5) = sp + 8;
            R(4) = 476;
            R(6) = 0;
            BL(0x80A3BC80u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
        } else {
            R(12) = gm_u32(R(3) + FB_VTABLE);
            R(4) = JP_BSS_72A8;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A3BC9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x80A3BCC0: initializeState_HitSpin (vtable + 0x1F0) */
static void jp_initializeState_HitSpin(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, R(3) + AC_SPEED_X);
    R(4) = JP_RO_1B20;
    LFS(1, JP_RO_1B94);
    STFS(R(3) + AC_SPEED_Y, 1);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 0)) {
        LFS(0, JP_RO_1C28);
        STFS(R(3) + AC_SPEED_X, 0);
    } else {
        LFS(0, JP_RO_1C2C);
        STFS(R(3) + AC_SPEED_X, 0);
    }
    LFS(1, JP_RO_1B94);
    LFS(0, JP_RO_1C30);
    STFS(R(3) + 244, 1);
    STFS(R(3) + 284, 0);
}

/* 0x80A3BD10: finalizeState_HitSpin (vtable + 0x1F8) */
static void jp_finalizeState_HitSpin(GM_CTX) {
}

/* 0x80A3BD20: executeState_HitSpin (vtable + 0x1F4) */
static void jp_executeState_HitSpin(GM_CTX) {
    I2_FN(0x80A3BD20u);
    NV_R(31, R(3));
    BL(0x80A3BD38u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x80A3BD40u, hle_doSpriteMovement);
    R(3) = 0x80AD0000u;
    LFS(1, R(31) + AC_SPEED_X);
    LFS(0, JP_RO_1B94);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B10000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = JP_BSS_7228;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A3BD70u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A3BD90: initializeState_HitSpinDown (daEnJumpPuku_c::StateID_HitSpinDown) */
static void jp_initializeState_HitSpinDown(GM_CTX) {
    R(4) = JP_RO_1B20;
    LFS(2, JP_RO_1B94);
    LFS(1, JP_RO_1C2C);
    LFS(0, JP_RO_1C34);
    STFS(R(3) + AC_SPEED_X, 2);
    STFS(R(3) + AC_SPEED_Y, 2);
    STFS(R(3) + 248, 1);
    STFS(R(3) + 276, 0);
}

/* 0x80A3BDC0: finalizeState_HitSpinDown (daEnJumpPuku_c::StateID_HitSpinDown) */
static void jp_finalizeState_HitSpinDown(GM_CTX) {
}

/* 0x80A3BDD0: executeState_HitSpinDown (daEnJumpPuku_c::StateID_HitSpinDown) */
static void jp_executeState_HitSpinDown(GM_CTX) {
    I2_FN(0x80A3BDD0u);
    NV_R(31, R(3));
    BL(0x80A3BDE8u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A3BDF0u, hle_doSpriteMovement);
    R(3) = R(31);
    R(4) = 0;
    BL(0x80A3BDFCu, hle_fn_3_98DB0);
}

/* 0x80A3BE10: initializeState_Swim (daEnJumpPuku_c::StateID_Swim) */
static void jp_initializeState_Swim(GM_CTX) {
    R(4) = gm_u16(R(3) + 1532);
    R(6) = 0x80AD0000u;
    R(0) = gm_u32(R(3) + 1520);
    R(6) = JP_RO_1B20;
    R(5) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(4) = JP_RO_1C38;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(0, R(4) + R(5));
    STFS(R(3) + 284, 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        R(4) = gm_u32(D_8042A100);
        LFS(0, R(4) + 2240);
        STFS(R(3) + AC_SPEED_X, 0);
    } else {
        R(5) = gm_u8(R(3) + 840);
        R(4) = JP_RO_1B88;
        R(0) = gm_u16(R(3) + 1534);
        R(5) = rotl32(R(5), 2) & 0xFFFFFFFCu;
        LFS(1, R(4) + R(5));
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        STFS(R(3) + AC_SPEED_X, 1);
        if (!CR_BIT(ctx, 2)) {
            LFS(0, JP_RO_1C44);
            FS(0, F(1) * F(0));
            STFS(R(3) + AC_SPEED_X, 0);
        }
    }
    R(5) = gm_u8(R(3) + 840);
    R(4) = 0x80430000u;
    R(0) = gm_u16(R(3) + 1534);
    R(4) = D_8042C1A4;
    R(5) = rotl32(R(5), 1) & 0xFFFFFFFEu;
    LFS(0, R(3) + AC_SPEED_X);
    R(4) = (uint32_t)gm_s16(R(4) + R(5));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(R(3) + 244, 0);
    gm_set_u16(R(3) + AC_ANGLE_Y, R(4));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 45;
        gm_set_u32(R(3) + 1528, R(0));
        return;
    }
    R(0) = 10;
    gm_set_u32(R(3) + 1528, R(0));
}

/* 0x80A3BEC0: finalizeState_Swim (daEnJumpPuku_c::StateID_Swim) */
static void jp_finalizeState_Swim(GM_CTX) {
}

/* 0x80A3BED0: executeState_Swim (daEnJumpPuku_c::StateID_Swim) */
static void jp_executeState_Swim(GM_CTX) {
    I2_FN(0x80A3BED0u);
    gptr sp = gm_frame_sp;
    NV_R(31, JP_RO_1B20);
    NV_R(30, R(3));
    BL(0x80A3BEF4u, hle_HandleXSpeed);
    R(3) = R(30);
    BL(0x80A3BEFCu, hle_doSpriteMovement);
    R(3) = 0x80430000u;
    LFS(1, JP_RO_1C20);
    R(3) = gm_u32(D_80429DD0);
    LFS(0, R(30) + AC_POS_Y);
    R(3) = R(3) + 0x90000u;
    FS(0, F(1) + F(0));
    LFS(2, R(3) - 316);
    cr_fcmp(ctx, 0, F(0), F(2));
    if (CR_BIT(ctx, 0)) {
        LFS(2, R(30) + AC_SPEED_Y);
        LFS(1, JP_RO_1C48);
        LFS(0, JP_RO_1C4C);
        FS(1, F(2) + F(1));
        STFS(R(30) + AC_SPEED_Y, 1);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            STFS(R(30) + AC_SPEED_Y, 0);
        }
    } else {
        FS(1, F(2) - F(1));
        LFS(0, JP_RO_1B94);
        STFS(R(30) + AC_SPEED_Y, 0);
        STFS(R(30) + AC_POS_Y, 1);
    }
    LFS(3, R(30) + AC_SPEED_X);
    LFS(0, JP_RO_1C50);
    FU(1) = FU(3) & ~0x8000000000000000ull;
    F(1) = frsp(F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(3) = 0x80430000u;
        R(4) = gm_u8(R(30) + 840);
        R(3) = D_8042C1A0;
        R(0) = 0x43300000u;
        R(3) = gm_u8(R(3) + R(4));
        LFS(0, R(30) + AC_SPEED_Y);
        R(3) = (uint32_t)(int8_t)R(3);
        gm_set_u32(sp + 16, R(0));
        R(0) = R(3) ^ 0x80000000u;
        { uint32_t ea_ = JP_RO_1BF0; FU(2) = ld64(base, ea_); }
        gm_set_u32(sp + 20, R(0));
        FU(1) = FU(0) ^ 0x8000000000000000ull;
        { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(2));
        FS(2, F(3) * F(0));
        BL(0x80A3BFACu, hle_fn_801611C0);
        gm_set_u16(R(30) + AC_ANGLE_X, R(3));
        R(4) = (uint32_t)(int16_t)R(3);
        R(5) = 64;
        R(6) = 2048;
        gm_set_u16(sp + 8, R(3));
        R(3) = sp + 8;
        BL(0x80A3BFC8u, hle_fn_8015F2E0);
        R(0) = (uint32_t)(int16_t)gm_u16(sp + 8);
        gm_set_u16(R(30) + AC_ANGLE_X, R(0));
    }
    R(3) = gm_u32(R(30) + 1528);
    R(0) = 1;
    gm_set_u16(R(30) + 1534, R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(3) - 1;
        gm_set_u32(R(30) + 1528, R(0));
    }
    R(0) = gm_u32(R(30) + 1528);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = 0x80B10000u;
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = JP_BSS_7268;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A3C014u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A3C028u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A3C040: initializeState_JumpWait (daEnJumpPuku_c::StateID_JumpWait) */
static void jp_initializeState_JumpWait(GM_CTX) {
    I2_FN(0x80A3C040u);
    gptr sp = gm_frame_sp;
    NV_R(31, JP_RO_1B20);
    NV_R(30, R(3));
    LFS(0, JP_RO_1C54);
    STFS(R(3) + 276, 0);
    LFS(31, JP_RO_1BF8);
    BL(0x80A3C078u, hle_fn_3_98CD0);
    FU(0) = FU(1) & ~0x8000000000000000ull;
    R(0) = gm_u16(R(30) + 1534);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    F(1) = frsp(F(0));
    if (CR_BIT(ctx, 2)) {
        LFS(0, JP_RO_1C58);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            LFS(0, JP_RO_1C5C);
            cr_fcmp(ctx, 0, F(1), F(0));
        } else {
            LFS(31, JP_RO_1B90);
        }
    } else {
        LFS(0, JP_RO_1C5C);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            LFS(31, JP_RO_1B90);
        }
    }
    R(3) = 0x80430000u;
    R(4) = gm_u8(R(30) + 840);
    R(3) = D_8042C1A0;
    R(0) = 0x43300000u;
    R(3) = gm_u8(R(3) + R(4));
    LFS(0, JP_RO_1C60);
    R(3) = (uint32_t)(int8_t)R(3);
    gm_set_u32(sp + 8, R(0));
    R(0) = R(3) ^ 0x80000000u;
    { uint32_t ea_ = JP_RO_1BF0; FU(2) = ld64(base, ea_); }
    gm_set_u32(sp + 12, R(0));
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    STFS(R(30) + 280, 0);
    FS(0, F(1) - F(2));
    FS(0, F(31) * F(0));
    STFS(R(30) + AC_SPEED_X, 0);
    STFS(R(30) + 244, 0);
}

/* 0x80A3C130: finalizeState_JumpWait (daEnJumpPuku_c::StateID_JumpWait) */
static void jp_finalizeState_JumpWait(GM_CTX) {
}

/* 0x80A3C140: executeState_JumpWait (daEnJumpPuku_c::StateID_JumpWait) */
static void jp_executeState_JumpWait(GM_CTX) {
    I2_FN(0x80A3C140u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80A3C158u, hle_fn_8006CE70);
    R(3) = R(31);
    BL(0x80A3C160u, hle_doSpriteMovement);
    R(3) = R(31);
    R(4) = 1;
    BL(0x80A3C16Cu, hle_fn_3_98DB0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(31) + AC_SPEED_Y);
        LFS(0, R(31) + 280);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0x80AD0000u;
            LFS(0, JP_RO_1C64);
            STFS(R(31) + 280, 0);
        }
        R(3) = 0x80430000u;
        R(4) = gm_u8(R(31) + 840);
        R(3) = D_8042C1A0;
        R(0) = 0x43300000u;
        R(4) = gm_u8(R(3) + R(4));
        R(3) = 0x80AD0000u;
        LFS(0, R(31) + AC_SPEED_Y);
        R(4) = (uint32_t)(int8_t)R(4);
        gm_set_u32(sp + 16, R(0));
        R(0) = R(4) ^ 0x80000000u;
        FU(1) = FU(0) ^ 0x8000000000000000ull;
        gm_set_u32(sp + 20, R(0));
        { uint32_t ea_ = JP_RO_1BF0; FU(3) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 16; FU(2) = ld64(base, ea_); }
        LFS(0, R(31) + AC_SPEED_X);
        FS(2, F(2) - F(3));
        FS(2, F(0) * F(2));
        BL(0x80A3C1D8u, hle_fn_801611C0);
        gm_set_u16(R(31) + AC_ANGLE_X, R(3));
        R(4) = (uint32_t)(int16_t)R(3);
        R(5) = 16;
        R(6) = 4096;
        gm_set_u16(sp + 8, R(3));
        R(3) = sp + 8;
        BL(0x80A3C1F4u, hle_fn_8015F2E0);
        R(0) = (uint32_t)(int16_t)gm_u16(sp + 8);
        R(3) = R(31) + 1348;
        gm_set_u16(R(31) + AC_ANGLE_X, R(0));
        R(12) = gm_u32(R(31) + 1348);
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A3C210u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A3C230: initializeState_JumpReary (daEnJumpPuku_c::StateID_JumpReary) */
static void jp_initializeState_JumpReary(GM_CTX) {
    R(4) = 0x80AD0000u;
    R(0) = 10;
    LFS(0, JP_RO_1C68);
    STFS(R(3) + AC_SPEED_Y, 0);
    gm_set_u32(R(3) + 1528, R(0));
}

/* 0x80A3C250: finalizeState_JumpReary (daEnJumpPuku_c::StateID_JumpReary) */
static void jp_finalizeState_JumpReary(GM_CTX) {
}

/* 0x80A3C260: executeState_JumpReary (daEnJumpPuku_c::StateID_JumpReary) */
static void jp_executeState_JumpReary(GM_CTX) {
    I2_FN(0x80A3C260u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80A3C278u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = 0x80430000u;
    R(4) = gm_u8(R(31) + 840);
    R(3) = D_8042C1A0;
    R(0) = 0x43300000u;
    R(4) = gm_u8(R(3) + R(4));
    R(3) = 0x80AD0000u;
    gm_set_u32(sp + 16, R(0));
    R(5) = 0x80AD0000u;
    R(0) = (uint32_t)(int8_t)R(4);
    { uint32_t ea_ = JP_RO_1BF0; FU(3) = ld64(base, ea_); }
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(0));
    LFS(0, R(31) + AC_SPEED_X);
    { uint32_t ea_ = sp + 16; FU(2) = ld64(base, ea_); }
    LFS(1, JP_RO_1C6C);
    FS(2, F(2) - F(3));
    FS(2, F(0) * F(2));
    BL(0x80A3C2C0u, hle_fn_801611C0);
    R(0) = (uint32_t)gm_s16(R(31) + AC_ANGLE_X);
    R(4) = R(3);
    gm_set_u16(sp + 8, R(0));
    R(3) = sp + 8;
    R(4) = (uint32_t)(int16_t)R(4);
    R(5) = 12;
    R(6) = 20480;
    BL(0x80A3C2E0u, hle_fn_8015F2E0);
    R(3) = gm_u32(R(31) + 1528);
    R(0) = (uint32_t)(int16_t)gm_u16(sp + 8);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    gm_set_u16(R(31) + AC_ANGLE_X, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(3) - 1;
        gm_set_u32(R(31) + 1528, R(0));
    }
    R(0) = gm_u32(R(31) + 1528);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B10000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = JP_BSS_72E8;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A3C324u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A3C340: initializeState_Jump (daEnJumpPuku_c::StateID_Jump) */
static void jp_initializeState_Jump(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(5) = JP_RO_1B20;
    LFS(3, R(3) + AC_SPEED_X);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    LFS(2, JP_RO_1C6C);
    R(4) = JP_RO_1C70;
    LFS(1, JP_RO_1C74);
    R(4) = (uint32_t)gm_s16(R(4) + R(0));
    R(0) = 0;
    LFS(0, JP_RO_1C34);
    STFS(R(3) + 1516, 3);
    gm_set_u16(R(3) + AC_ANGLE_Y, R(4));
    STFS(R(3) + AC_SPEED_Y, 2);
    STFS(R(3) + 280, 1);
    STFS(R(3) + 276, 0);
    gm_set_u8(R(3) + 1537, R(0));
}

/* 0x80A3C390: finalizeState_Jump (daEnJumpPuku_c::StateID_Jump) */
static void jp_finalizeState_Jump(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(1, R(3) + 1516);
    LFS(0, JP_RO_1B94);
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + 280, 0);
    STFS(R(3) + 276, 0);
}

/* 0x80A3C3B0: executeState_Jump (daEnJumpPuku_c::StateID_Jump) */
static void jp_executeState_Jump(GM_CTX) {
    I2_FN(0x80A3C3B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80A3C3CCu, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(31);
    BL(0x80A3C3D4u, hle_fn_8006CE70);
    R(3) = 0x80430000u;
    R(4) = gm_u8(R(31) + 840);
    R(3) = D_8042C1A0;
    R(0) = 0x43300000u;
    R(4) = gm_u8(R(3) + R(4));
    R(3) = 0x80AD0000u;
    LFS(0, R(31) + AC_SPEED_Y);
    R(4) = (uint32_t)(int8_t)R(4);
    gm_set_u32(sp + 40, R(0));
    R(0) = R(4) ^ 0x80000000u;
    FU(1) = FU(0) ^ 0x8000000000000000ull;
    gm_set_u32(sp + 44, R(0));
    { uint32_t ea_ = JP_RO_1BF0; FU(3) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 40; FU(2) = ld64(base, ea_); }
    LFS(0, R(31) + AC_SPEED_X);
    FS(2, F(2) - F(3));
    FS(2, F(0) * F(2));
    BL(0x80A3C41Cu, hle_fn_801611C0);
    R(0) = (uint32_t)gm_s16(R(31) + AC_ANGLE_X);
    R(4) = R(3);
    gm_set_u16(sp + 8, R(0));
    R(3) = sp + 8;
    R(4) = (uint32_t)(int16_t)R(4);
    R(5) = 12;
    R(6) = 20480;
    BL(0x80A3C43Cu, hle_fn_8015F2E0);
    R(3) = 0x80AD0000u;
    R(0) = (uint32_t)(int16_t)gm_u16(sp + 8);
    LFS(1, R(31) + AC_SPEED_Y);
    LFS(0, JP_RO_1B94);
    gm_set_u16(R(31) + AC_ANGLE_X, R(0));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = R(31);
        R(4) = 0;
        BL(0x80A3C464u, hle_fn_3_98DB0);
    } else {
        R(4) = 0x80430000u;
        R(3) = 0x80AD0000u;
        R(4) = gm_u32(D_80429DD0);
        LFS(1, JP_RO_1C20);
        LFS(0, R(31) + AC_POS_Y);
        R(6) = R(4) + 0x90000u;
        LFS(2, R(6) - 316);
        FS(0, F(1) + F(0));
        cr_fcmp(ctx, 0, F(0), F(2));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(31) + 1537);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                LFS(0, R(31) + AC_POS_Z);
                R(5) = 0x80430000u;
                LFS(1, R(31) + AC_POS_Y);
                R(3) = sp + 16;
                LFS(2, R(31) + AC_POS_X);
                R(4) = sp + 24;
                STFS(sp + 24, 2);
                NV_R(30, gm_u32(D_80429D5C));
                STFS(sp + 28, 1);
                STFS(sp + 32, 0);
                LFS(0, R(6) - 316);
                STFS(sp + 28, 0);
                BL(0x80A3C4D4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(30);
                R(5) = sp + 16;
                R(4) = 475;
                R(6) = 0;
                BL(0x80A3C4E8u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
                R(0) = 1;
                gm_set_u8(R(31) + 1537, R(0));
            }
        }
    }
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A3C504u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A3C520: initializeState_DieOther (vtable + 0x1C0) */
static void jp_initializeState_DieOther(GM_CTX) {
    I2_FN(0x80A3C520u);
    NV_R(30, R(3));
    NV_R(31, (uint32_t)gm_s16(R(3) + AC_ANGLE_Y));
    BL(0x80A3C540u, hle_dieFall_Begin__5dEn_cFv);
    R(0) = gm_u8(R(30) + 1536);
    gm_set_u16(R(30) + AC_ANGLE_Y, R(31));
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(1, R(30) + AC_SPEED_Y);
        { uint32_t ea_ = JP_RO_1C78; FU(0) = ld64(base, ea_); }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        F(0) = F(1) * F(0);
        F(0) = frsp(F(0));
        STFS(R(30) + AC_SPEED_Y, 0);
        if (!CR_BIT(ctx, 0)) {
            R(0) = 16384;
            gm_set_u16(R(30) + AC_ANGLE_Y, R(0));
        } else {
            R(0) = -16384;
            gm_set_u16(R(30) + AC_ANGLE_Y, R(0));
        }
        R(3) = 0x80AD0000u;
        LFS(0, JP_RO_1B94);
        STFS(R(30) + AC_SPEED_X, 0);
    }
    R(0) = 0;
    gm_set_u16(R(30) + 1534, R(0));
}

/* 0x80A3C5B0: finalizeState_DieOther (vtable + 0x1C8) */
static void jp_finalizeState_DieOther(GM_CTX) {
}

/* 0x80A3C5C0: executeState_DieOther (vtable + 0x1C4) */
static void jp_executeState_DieOther(GM_CTX) {
    I2_FN(0x80A3C5C0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1536);
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if (CR_BIT(ctx, 2)) {
        BL(0x80A3C5E4u, hle_HandleXSpeed);
    }
    R(3) = R(31);
    BL(0x80A3C5ECu, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A3C5F4u, hle_doSpriteMovement);
    R(0) = gm_u8(R(31) + 1536);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = (uint32_t)gm_s16(R(31) + AC_ANGLE_X);
        R(0) = R(3) + 4096;
        gm_set_u16(R(31) + AC_ANGLE_X, R(0));
    } else {
        R(0) = gm_u16(R(31) + AC_ANGLE_Z);
        cr_cmp_u(ctx, 0, R(0), 0x8000u);
        if (!CR_BIT(ctx, 2)) {
            R(3) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Z);
            R(0) = R(3) + 4096;
            gm_set_u16(R(31) + AC_ANGLE_Z, R(0));
        }
        R(3) = (uint32_t)gm_s16(R(31) + AC_ANGLE_X);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            if (CR_BIT(ctx, 0)) {
                R(0) = R(3) + 4096;
                gm_set_u16(R(31) + AC_ANGLE_X, R(0));
                R(0) = (uint32_t)(int16_t)R(0);
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 0)) {
                    R(0) = 0;
                    gm_set_u16(R(31) + AC_ANGLE_X, R(0));
                }
            } else {
                R(0) = R(3) - 4096;
                gm_set_u16(R(31) + AC_ANGLE_X, R(0));
                R(0) = (uint32_t)(int16_t)R(0);
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 1)) {
                    R(0) = 0;
                    gm_set_u16(R(31) + AC_ANGLE_X, R(0));
                }
            }
        }
    }
    R(4) = 0x80430000u;
    R(3) = 0x80AD0000u;
    R(4) = gm_u32(D_80429DD0);
    LFS(1, JP_RO_1C80);
    LFS(0, R(31) + AC_POS_Y);
    R(3) = R(4) + 0x90000u;
    LFS(2, R(3) - 316);
    FS(0, F(1) + F(0));
    cr_fcmp(ctx, 0, F(0), F(2));
    if (CR_BIT(ctx, 0)) {
        R(0) = gm_u16(R(31) + 1534);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = 1;
            gm_set_u16(R(31) + 1534, R(0));
        }
    }
    R(4) = 0x80430000u;
    R(3) = 0x80AD0000u;
    R(4) = gm_u32(D_80429DD0);
    LFS(0, JP_RO_1C84);
    R(3) = R(4) + 0x90000u;
    LFS(1, R(31) + AC_POS_Y);
    LFS(2, R(3) - 316);
    FS(0, F(2) - F(0));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = R(31);
        R(4) = 1;
        BL(0x80A3C6DCu, hle_Delete__13dStageActor_cFUc);
    }
}

/* 0x80A3C6F0: initializeState_EatOut (vtable + 0x1E4) */
static void jp_initializeState_EatOut(GM_CTX) {
    I2_FN(0x80A3C6F0u);
    NV_R(31, JP_RO_1B20);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 872);
    BL(0x80A3C71Cu, hle_search__7fBase_cFUi);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    NV_R(29, R(3));
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A3C730u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(3) = 0x80430000u;
    gm_set_u8(R(30) + 909, R(0));
    LFS(1, JP_RO_1C20);
    R(3) = gm_u32(D_80429DD0);
    LFS(0, R(30) + AC_POS_Y);
    R(3) = R(3) + 0x90000u;
    FS(0, F(1) + F(0));
    LFS(1, R(3) - 316);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 0)) {
        R(0) = gm_u8(R(30) + 840);
        R(3) = JP_RO_1C90;
        LFS(2, R(29) + AC_SPEED_X);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(1, JP_RO_1B94);
        LFS(3, R(3) + R(0));
        STFS(R(30) + AC_SPEED_Y, 1);
        FS(2, F(3) + F(2));
        LFS(0, JP_RO_1C90);
        STFS(R(30) + AC_SPEED_Z, 1);
        STFS(R(30) + AC_SPEED_X, 2);
        FU(2) = FU(2) & ~0x8000000000000000ull;
        F(1) = frsp(F(2));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(30) + AC_SPEED_X, 3);
        }
    } else {
        R(0) = gm_u8(R(30) + 840);
        R(3) = JP_RO_1C88;
        LFS(0, R(29) + AC_SPEED_X);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(2, JP_RO_1B90);
        LFS(3, R(3) + R(0));
        LFS(1, JP_RO_1B94);
        FS(4, F(3) + F(0));
        STFS(R(30) + AC_SPEED_Y, 2);
        LFS(0, JP_RO_1C88);
        STFS(R(30) + AC_SPEED_Z, 1);
        FU(2) = FU(4) & ~0x8000000000000000ull;
        STFS(R(30) + AC_SPEED_X, 4);
        F(1) = frsp(F(2));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            STFS(R(30) + AC_SPEED_X, 3);
        }
    }
    R(0) = gm_u8(R(30) + 840);
    R(3) = 0x80430000u;
    LFS(1, JP_RO_1C2C);
    R(4) = 5;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(3) = D_8042C1A4;
    R(5) = (uint32_t)gm_s16(R(3) + R(0));
    R(3) = 0;
    LFS(0, JP_RO_1C34);
    R(0) = 60;
    gm_set_u16(R(30) + AC_ANGLE_Y, R(5));
    gm_set_u16(R(30) + 1120, R(4));
    gm_set_u8(R(30) + 1122, R(3));
    gm_set_u32(R(30) + 1524, R(0));
    STFS(R(30) + 248, 1);
    STFS(R(30) + 276, 0);
}

/* 0x80A3C840: finalizeState_EatOut (vtable + 0x1EC) */
static void jp_finalizeState_EatOut(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 876, R(0));
}

/* 0x80A3C850: executeState_EatOut (vtable + 0x1E8) */
static void jp_executeState_EatOut(GM_CTX) {
    I2_FN(0x80A3C850u);
    R(4) = 0x80430000u;
    NV_R(31, JP_RO_1B20);
    NV_R(30, R(3));
    LFS(1, JP_RO_1C20);
    NV_R(29, 0);
    R(4) = gm_u32(D_80429DD0);
    LFS(0, R(3) + AC_POS_Y);
    R(4) = R(4) + 0x90000u;
    FS(0, F(1) + F(0));
    LFS(2, R(4) - 316);
    cr_fcmp(ctx, 0, F(0), F(2));
    if (CR_BIT(ctx, 0)) {
        NV_R(29, 1);
    }
    R(4) = gm_u32(R(3) + 1524);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1524, R(0));
    }
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x80A3C8C4u, hle_HandleYSpeed);
        R(0) = gm_u8(R(30) + 1122);
        R(3) = JP_RO_1C98;
        R(4) = (uint32_t)gm_s16(R(30) + AC_ANGLE_X);
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(0) = (uint32_t)gm_s16(R(3) + R(0));
        R(0) = R(4) + R(0);
        gm_set_u16(R(30) + AC_ANGLE_X, R(0));
    } else {
        R(0) = gm_u8(R(3) + 1122);
        R(4) = JP_RO_1C9C;
        R(5) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(0) = (uint32_t)gm_s16(R(4) + R(0));
        R(0) = R(5) + R(0);
        gm_set_u16(R(3) + AC_ANGLE_X, R(0));
    }
    R(3) = R(30);
    BL(0x80A3C908u, hle_doSpriteMovement);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30) + 492;
        NV_R(29, 0);
        R(4) = 0;
        BL(0x80A3C920u, checkWall__5dBc_cFPf_8006FA40);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            NV_R(29, 1);
        }
        R(3) = R(30) + 492;
        BL(0x80A3C934u, checkFootEnm__5dBc_cFv_80072BC0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = (uint32_t)gm_s16(R(30) + 1120);
                R(0) = R(3) - 1;
                gm_set_u16(R(30) + 1120, R(0));
                R(0) = (uint32_t)(int16_t)R(0);
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 1)) {
                    LFS(1, R(30) + AC_SPEED_X);
                    LFS(0, JP_RO_1CA0);
                    LFS(2, JP_RO_1C58);
                    FS(0, F(1) * F(0));
                    STFS(R(30) + AC_SPEED_Y, 2);
                    STFS(R(30) + AC_SPEED_X, 0);
                } else {
                    NV_R(29, 1);
                }
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(30) + 840);
            R(4) = 0x80430000u;
            LFS(0, JP_RO_1B94);
            R(5) = 0;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(4) = D_8042C1B0;
            LFS(1, R(4) + R(0));
            R(3) = R(30);
            STFS(R(30) + AC_SPEED_Y, 0);
            LFS(2, JP_RO_1CA4);
            STFS(R(30) + AC_SPEED_X, 0);
            LFS(3, JP_RO_1C2C);
            gm_set_u16(R(30) + AC_ANGLE_X, R(5));
            LFS(4, JP_RO_1C34);
            R(4) = gm_u8(R(30) + 909);
            BL(0x80A3C9C0u, hle_fn_3_98D00);
        }
    } else {
        R(0) = gm_u32(R(30) + 1524);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u16(R(30) + AC_ANGLE_X, R(0));
            R(4) = 0x80B10000u;
            R(3) = R(30);
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(4) = JP_BSS_7228;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A3C9F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A3CA10: dtor (vtable + 0x48) */
static void jp_dtor(GM_CTX) {
    I2_FN(0x80A3CA10u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1472;
        BL(0x80A3CA40u, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A3CA50u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x80A3CA5Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80A3CA68u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80A3CA74u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A3CA84u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80A3CAA0: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, jumppuku_static_init_3caa0: static initialiser of daEnJumpPuku_c: its state objects Swim 0x80B17228, JumpWait 0x80B17268, JumpReary 0x80B172A8, Jump 0x80B172E8, HitSpinDown 0x80B17328, and the virtual states DieOther 0x80B17364, HitSpin 0x80B173A4, EatOut 0x80B173E4 on dEn_c's states, each named (0x80AF47B8..) and registered for destruction) */
static void jp_staticInit(GM_CTX) {
    I2_FN(0x80A3CAA0u);
    gptr sp = gm_frame_sp;
    NV_R(28, 0x80AF0000u);
    NV_R(29, 0x80B10000u);
    NV_R(28, JP_PROFILE);
    R(3) = JP_PTMF;
    NV_R(26, gm_u32(JP_PTMF));
    R(6) = JP_PTMF + 12;
    R(5) = JP_PTMF + 24;
    R(12) = gm_u32(JP_PTMF + 4);
    NV_R(29, JP_BSS_7218);
    R(11) = gm_u32(JP_PTMF + 8);
    R(4) = JP_STR_SWIM;
    R(10) = gm_u32(JP_PTMF + 12);
    R(3) = JP_BSS_7228;
    R(9) = gm_u32(JP_PTMF + 16);
    R(8) = gm_u32(JP_PTMF + 20);
    R(7) = gm_u32(JP_PTMF + 24);
    R(6) = gm_u32(JP_PTMF + 28);
    R(0) = gm_u32(JP_PTMF + 32);
    gm_set_u32(sp + 260, R(26));
    gm_set_u32(sp + 264, R(12));
    gm_set_u32(sp + 268, R(11));
    gm_set_u32(sp + 272, R(10));
    gm_set_u32(sp + 276, R(9));
    gm_set_u32(sp + 280, R(8));
    gm_set_u32(sp + 284, R(7));
    gm_set_u32(sp + 288, R(6));
    gm_set_u32(sp + 292, R(0));
    BL(0x80A3CB24u, hle___ct__12dStateBase_cFPCc);
    NV_R(31, 0x80AF0000u);
    R(3) = JP_BSS_7228;
    NV_R(26, gm_u32(sp + 284));
    NV_R(31, JP_DATA_48FC);
    R(12) = gm_u32(sp + 288);
    NV_R(30, 0x80A40000u);
    R(11) = gm_u32(sp + 292);
    R(4) = D_80A3D110;
    R(10) = gm_u32(sp + 272);
    R(5) = JP_BSS_7218;
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
    gm_set_u32(JP_BSS_7228, R(31));
    gm_set_u32(JP_BSS_7234, R(26));
    gm_set_u32(JP_BSS_7238, R(12));
    gm_set_u32(JP_BSS_723C, R(11));
    gm_set_u32(JP_BSS_7240, R(10));
    gm_set_u32(JP_BSS_7244, R(9));
    gm_set_u32(JP_BSS_7248, R(8));
    gm_set_u32(JP_BSS_724C, R(7));
    gm_set_u32(JP_BSS_7250, R(6));
    gm_set_u32(JP_BSS_7254, R(0));
    BL(0x80A3CB8Cu, __register_global_object_809A2E40);
    R(3) = JP_PTMF + 36;
    R(6) = JP_PTMF + 48;
    R(5) = JP_PTMF + 60;
    NV_R(26, gm_u32(JP_PTMF + 36));
    R(12) = gm_u32(JP_PTMF + 40);
    R(4) = JP_STR_JUMPWAIT;
    R(11) = gm_u32(JP_PTMF + 44);
    R(3) = JP_BSS_7268;
    R(10) = gm_u32(JP_PTMF + 48);
    R(9) = gm_u32(JP_PTMF + 52);
    R(8) = gm_u32(JP_PTMF + 56);
    R(7) = gm_u32(JP_PTMF + 60);
    R(6) = gm_u32(JP_PTMF + 64);
    R(0) = gm_u32(JP_PTMF + 68);
    gm_set_u32(sp + 224, R(26));
    gm_set_u32(sp + 228, R(12));
    gm_set_u32(sp + 232, R(11));
    gm_set_u32(sp + 236, R(10));
    gm_set_u32(sp + 240, R(9));
    gm_set_u32(sp + 244, R(8));
    gm_set_u32(sp + 248, R(7));
    gm_set_u32(sp + 252, R(6));
    gm_set_u32(sp + 256, R(0));
    BL(0x80A3CBECu, hle___ct__12dStateBase_cFPCc);
    R(3) = JP_BSS_7268;
    NV_R(26, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = D_80A3D110;
    R(11) = gm_u32(sp + 256);
    R(5) = JP_BSS_7258;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(JP_BSS_7268, R(31));
    gm_set_u32(JP_BSS_7274, R(26));
    gm_set_u32(JP_BSS_7278, R(12));
    gm_set_u32(JP_BSS_727C, R(11));
    gm_set_u32(JP_BSS_7280, R(10));
    gm_set_u32(JP_BSS_7284, R(9));
    gm_set_u32(JP_BSS_7288, R(8));
    gm_set_u32(JP_BSS_728C, R(7));
    gm_set_u32(JP_BSS_7290, R(6));
    gm_set_u32(JP_BSS_7294, R(0));
    BL(0x80A3CC48u, __register_global_object_809A2E40);
    R(3) = JP_PTMF + 72;
    R(6) = JP_PTMF + 84;
    R(5) = JP_PTMF + 96;
    NV_R(26, gm_u32(JP_PTMF + 72));
    R(12) = gm_u32(JP_PTMF + 76);
    R(4) = JP_STR_JUMPREARY;
    R(11) = gm_u32(JP_PTMF + 80);
    R(3) = JP_BSS_72A8;
    R(10) = gm_u32(JP_PTMF + 84);
    R(9) = gm_u32(JP_PTMF + 88);
    R(8) = gm_u32(JP_PTMF + 92);
    R(7) = gm_u32(JP_PTMF + 96);
    R(6) = gm_u32(JP_PTMF + 100);
    R(0) = gm_u32(JP_PTMF + 104);
    gm_set_u32(sp + 188, R(26));
    gm_set_u32(sp + 192, R(12));
    gm_set_u32(sp + 196, R(11));
    gm_set_u32(sp + 200, R(10));
    gm_set_u32(sp + 204, R(9));
    gm_set_u32(sp + 208, R(8));
    gm_set_u32(sp + 212, R(7));
    gm_set_u32(sp + 216, R(6));
    gm_set_u32(sp + 220, R(0));
    BL(0x80A3CCA8u, hle___ct__12dStateBase_cFPCc);
    R(3) = JP_BSS_72A8;
    NV_R(26, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = D_80A3D110;
    R(11) = gm_u32(sp + 220);
    R(5) = JP_BSS_7298;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(JP_BSS_72A8, R(31));
    gm_set_u32(JP_BSS_72B4, R(26));
    gm_set_u32(JP_BSS_72B8, R(12));
    gm_set_u32(JP_BSS_72BC, R(11));
    gm_set_u32(JP_BSS_72C0, R(10));
    gm_set_u32(JP_BSS_72C4, R(9));
    gm_set_u32(JP_BSS_72C8, R(8));
    gm_set_u32(JP_BSS_72CC, R(7));
    gm_set_u32(JP_BSS_72D0, R(6));
    gm_set_u32(JP_BSS_72D4, R(0));
    BL(0x80A3CD04u, __register_global_object_809A2E40);
    R(3) = JP_PTMF + 108;
    R(6) = JP_PTMF + 120;
    R(5) = JP_PTMF + 132;
    NV_R(26, gm_u32(JP_PTMF + 108));
    R(12) = gm_u32(JP_PTMF + 112);
    R(4) = JP_STR_JUMP;
    R(11) = gm_u32(JP_PTMF + 116);
    R(3) = JP_BSS_72E8;
    R(10) = gm_u32(JP_PTMF + 120);
    R(9) = gm_u32(JP_PTMF + 124);
    R(8) = gm_u32(JP_PTMF + 128);
    R(7) = gm_u32(JP_PTMF + 132);
    R(6) = gm_u32(JP_PTMF + 136);
    R(0) = gm_u32(JP_PTMF + 140);
    gm_set_u32(sp + 152, R(26));
    gm_set_u32(sp + 156, R(12));
    gm_set_u32(sp + 160, R(11));
    gm_set_u32(sp + 164, R(10));
    gm_set_u32(sp + 168, R(9));
    gm_set_u32(sp + 172, R(8));
    gm_set_u32(sp + 176, R(7));
    gm_set_u32(sp + 180, R(6));
    gm_set_u32(sp + 184, R(0));
    BL(0x80A3CD64u, hle___ct__12dStateBase_cFPCc);
    R(3) = JP_BSS_72E8;
    NV_R(26, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = D_80A3D110;
    R(11) = gm_u32(sp + 184);
    R(5) = JP_BSS_72D8;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(JP_BSS_72E8, R(31));
    gm_set_u32(JP_BSS_72F4, R(26));
    gm_set_u32(JP_BSS_72F8, R(12));
    gm_set_u32(JP_BSS_72FC, R(11));
    gm_set_u32(JP_BSS_7300, R(10));
    gm_set_u32(JP_BSS_7304, R(9));
    gm_set_u32(JP_BSS_7308, R(8));
    gm_set_u32(JP_BSS_730C, R(7));
    gm_set_u32(JP_BSS_7310, R(6));
    gm_set_u32(JP_BSS_7314, R(0));
    BL(0x80A3CDC0u, __register_global_object_809A2E40);
    R(3) = JP_PTMF + 144;
    R(6) = JP_PTMF + 156;
    R(5) = JP_PTMF + 168;
    NV_R(26, gm_u32(JP_PTMF + 144));
    R(12) = gm_u32(JP_PTMF + 148);
    R(4) = JP_STR_HITSPINDOWN;
    R(11) = gm_u32(JP_PTMF + 152);
    R(3) = JP_BSS_7328;
    R(10) = gm_u32(JP_PTMF + 156);
    R(9) = gm_u32(JP_PTMF + 160);
    R(8) = gm_u32(JP_PTMF + 164);
    R(7) = gm_u32(JP_PTMF + 168);
    R(6) = gm_u32(JP_PTMF + 172);
    R(0) = gm_u32(JP_PTMF + 176);
    gm_set_u32(sp + 116, R(26));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80A3CE20u, hle___ct__12dStateBase_cFPCc);
    R(3) = JP_BSS_7328;
    NV_R(26, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = D_80A3D110;
    R(11) = gm_u32(sp + 148);
    R(5) = JP_BSS_7318;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(JP_BSS_7328, R(31));
    gm_set_u32(JP_BSS_7334, R(26));
    gm_set_u32(JP_BSS_7338, R(12));
    gm_set_u32(JP_BSS_733C, R(11));
    gm_set_u32(JP_BSS_7340, R(10));
    gm_set_u32(JP_BSS_7344, R(9));
    gm_set_u32(JP_BSS_7348, R(8));
    gm_set_u32(JP_BSS_734C, R(7));
    gm_set_u32(JP_BSS_7350, R(6));
    gm_set_u32(JP_BSS_7354, R(0));
    BL(0x80A3CE7Cu, __register_global_object_809A2E40);
    R(5) = JP_DATA_474C;
    R(4) = JP_DATA_4758;
    R(3) = JP_DATA_4764;
    R(11) = gm_u32(JP_DATA_474C);
    R(10) = gm_u32(JP_DATA_4750);
    NV_R(26, JP_STR_DIEOTHER);
    R(9) = gm_u32(JP_DATA_4754);
    R(8) = gm_u32(JP_DATA_4758);
    R(7) = gm_u32(JP_DATA_475C);
    R(6) = gm_u32(JP_DATA_4760);
    R(5) = gm_u32(JP_DATA_4764);
    R(4) = gm_u32(JP_DATA_4768);
    R(0) = gm_u32(JP_DATA_476C);
    gm_set_u32(sp + 80, R(11));
    gm_set_u32(sp + 84, R(10));
    gm_set_u32(sp + 88, R(9));
    gm_set_u32(sp + 92, R(8));
    gm_set_u32(sp + 96, R(7));
    gm_set_u32(sp + 100, R(6));
    gm_set_u32(sp + 104, R(5));
    gm_set_u32(sp + 108, R(4));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A3CED8u, hle_fn_3_9A420);
    NV_R(27, R(3));
    R(4) = R(26);
    R(3) = JP_BSS_7364;
    BL(0x80A3CEE8u, hle___ct__12dStateBase_cFPCc);
    R(3) = JP_BSS_7364;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    NV_R(30, 0x80AF0000u);
    R(11) = gm_u32(sp + 112);
    NV_R(30, JP_DATA_48C8);
    R(10) = gm_u32(sp + 92);
    NV_R(31, 0x80A40000u);
    R(9) = gm_u32(sp + 96);
    R(4) = D_80A3D170;
    R(8) = gm_u32(sp + 100);
    R(5) = JP_BSS_7358;
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(JP_BSS_7370, R(26));
    gm_set_u32(JP_BSS_7374, R(12));
    gm_set_u32(JP_BSS_7378, R(11));
    gm_set_u32(JP_BSS_737C, R(10));
    gm_set_u32(JP_BSS_7380, R(9));
    gm_set_u32(JP_BSS_7384, R(8));
    gm_set_u32(JP_BSS_7388, R(7));
    gm_set_u32(JP_BSS_738C, R(6));
    gm_set_u32(JP_BSS_7390, R(0));
    gm_set_u32(JP_BSS_7364, R(30));
    gm_set_u32(JP_BSS_7394, R(27));
    BL(0x80A3CF54u, __register_global_object_809A2E40);
    R(5) = JP_DATA_4770;
    R(4) = JP_DATA_477C;
    R(3) = JP_DATA_4788;
    R(11) = gm_u32(JP_DATA_4770);
    R(10) = gm_u32(JP_DATA_4774);
    NV_R(27, JP_STR_HITSPIN);
    R(9) = gm_u32(JP_DATA_4778);
    R(8) = gm_u32(JP_DATA_477C);
    R(7) = gm_u32(JP_DATA_4780);
    R(6) = gm_u32(JP_DATA_4784);
    R(5) = gm_u32(JP_DATA_4788);
    R(4) = gm_u32(JP_DATA_478C);
    R(0) = gm_u32(JP_DATA_4790);
    gm_set_u32(sp + 44, R(11));
    gm_set_u32(sp + 48, R(10));
    gm_set_u32(sp + 52, R(9));
    gm_set_u32(sp + 56, R(8));
    gm_set_u32(sp + 60, R(7));
    gm_set_u32(sp + 64, R(6));
    gm_set_u32(sp + 68, R(5));
    gm_set_u32(sp + 72, R(4));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A3CFB0u, hle_fn_3_9A410);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = JP_BSS_73A4;
    BL(0x80A3CFC0u, hle___ct__12dStateBase_cFPCc);
    R(3) = JP_BSS_73A4;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80A3D170;
    R(11) = gm_u32(sp + 76);
    R(5) = JP_BSS_7398;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(JP_BSS_73B0, R(27));
    gm_set_u32(JP_BSS_73B4, R(12));
    gm_set_u32(JP_BSS_73B8, R(11));
    gm_set_u32(JP_BSS_73BC, R(10));
    gm_set_u32(JP_BSS_73C0, R(9));
    gm_set_u32(JP_BSS_73C4, R(8));
    gm_set_u32(JP_BSS_73C8, R(7));
    gm_set_u32(JP_BSS_73CC, R(6));
    gm_set_u32(JP_BSS_73D0, R(0));
    gm_set_u32(JP_BSS_73A4, R(30));
    gm_set_u32(JP_BSS_73D4, R(26));
    BL(0x80A3D020u, __register_global_object_809A2E40);
    R(5) = JP_DATA_4794;
    R(4) = JP_DATA_47A0;
    R(3) = JP_DATA_47AC;
    R(11) = gm_u32(JP_DATA_4794);
    R(10) = gm_u32(JP_DATA_4798);
    NV_R(27, JP_STR_EATOUT);
    R(9) = gm_u32(JP_DATA_479C);
    R(8) = gm_u32(JP_DATA_47A0);
    R(7) = gm_u32(JP_DATA_47A4);
    R(6) = gm_u32(JP_DATA_47A8);
    R(5) = gm_u32(JP_DATA_47AC);
    R(4) = gm_u32(JP_DATA_47B0);
    R(0) = gm_u32(JP_DATA_47B4);
    gm_set_u32(sp + 8, R(11));
    gm_set_u32(sp + 12, R(10));
    gm_set_u32(sp + 16, R(9));
    gm_set_u32(sp + 20, R(8));
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    gm_set_u32(sp + 36, R(4));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A3D07Cu, hle_fn_3_9A400);
    NV_R(28, R(3));
    R(4) = R(27);
    R(3) = JP_BSS_73E4;
    BL(0x80A3D08Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = JP_BSS_73E4;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = D_80A3D170;
    R(11) = gm_u32(sp + 40);
    R(5) = JP_BSS_73D8;
    R(10) = gm_u32(sp + 20);
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(JP_BSS_73F0, R(27));
    gm_set_u32(JP_BSS_73F4, R(12));
    gm_set_u32(JP_BSS_73F8, R(11));
    gm_set_u32(JP_BSS_73FC, R(10));
    gm_set_u32(JP_BSS_7400, R(9));
    gm_set_u32(JP_BSS_7404, R(8));
    gm_set_u32(JP_BSS_7408, R(7));
    gm_set_u32(JP_BSS_740C, R(6));
    gm_set_u32(JP_BSS_7410, R(0));
    gm_set_u32(JP_BSS_73E4, R(30));
    gm_set_u32(JP_BSS_7414, R(28));
    BL(0x80A3D0ECu, __register_global_object_809A2E40);
    R(11) = sp + 320;
}

/* 0x80A3D1D0: a state's base StateID (sFStateVirtualID_c: returns lbl_80358104, 0x80358104) - (gm_en_enemies.c, jumppuku_base_state_eatout_3d1d0: returns the dEn_c state 0x80358104, the base of daEnJumpPuku_c's StateID_EatOut) */
static void jp_superID_EatOut(GM_CTX) {
    R(3) = D_80358104;
}

/* 0x80A3D1E0: a state's base StateID (sFStateVirtualID_c: returns lbl_80358044, 0x80358044) - (gm_en_enemies.c, jumppuku_base_state_hitspin_3d1e0: returns the dEn_c state 0x80358044, the base of daEnJumpPuku_c's StateID_HitSpin) */
static void jp_superID_HitSpin(GM_CTX) {
    R(3) = D_80358044;
}

/* 0x80A3D1F0: a state's base StateID (sFStateVirtualID_c: returns StateID_DieOther__5dEn_c, 0x80357D74) - (gm_en_enemies.c, jumppuku_base_state_dieother_3d1f0: returns dEn_c::StateID_DieOther 0x80357D74) */
static void jp_superID_DieOther(GM_CTX) {
    R(3) = D_80357D74;
}

/* ================================================================== daEnKaitenHoudai_c (kth, linked 0x80A3D4E0-0x80A3E73F) */

/* 0x80A3D4E0: the profile's build (EN_KAITEN_HOUDAI): new daEnKaitenHoudai_c, its constructor inlined */
static void kth_build(GM_CTX) {
    I2_FN(0x80A3D4E0u);
    R(3) = 3216;
    BL(0x80A3D500u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A3D510u, hle___ct__5dEn_cFv);
        R(4) = 0x80AF0000u;
        R(3) = R(29) + 1316;
        R(4) = KTH_VTABLE;
        gm_set_u32(R(29) + FB_VTABLE, R(4));
        BL(0x80A3D524u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        R(4) = 0x80170000u;
        R(5) = 0x80170000u;
        gm_set_u32(R(29) + 1344, R(0));
        R(3) = R(29) + 1348;
        R(4) = D_80169CD0;
        R(5) = D_80169D20;
        R(6) = 64;
        R(7) = 8;
        BL(0x80A3D54Cu, __construct_array_802DC9A0);
        R(4) = 0x80A10000u;
        R(5) = 0x809A0000u;
        R(3) = R(29) + 1860;
        R(6) = 56;
        R(4) = D_80A09920;
        R(5) = D_809A3040;
        R(7) = 8;
        BL(0x80A3D56Cu, __construct_array_802DC9A0);
        R(3) = R(29) + 2308;
        BL(0x80A3D574u, hle___ct__9dBg_ctr_cFv);
        NV_R(30, 0x809D0000u);
        NV_R(31, 0x809A0000u);
        R(3) = R(29) + 2916;
        R(6) = 12;
        R(4) = D_809D2930;
        R(5) = D_809A2EE0;
        R(7) = 8;
        BL(0x80A3D594u, __construct_array_802DC9A0);
        R(3) = R(29) + 3012;
        R(4) = D_809D2930;
        R(5) = D_809A2EE0;
        R(6) = 12;
        R(7) = 8;
        BL(0x80A3D5ACu, __construct_array_802DC9A0);
    }
    R(3) = R(29);
}

/* 0x80A3D5D0: create (vtable + 0x8) */
static void kth_create(GM_CTX) {
    I2_FN(0x80A3D5D0u);
    gptr sp = gm_frame_sp;
    R(7) = gm_u32(R(3) + 4);
    NV_R(30, 0x80AF0000u);
    NV_R(31, 0x80AD0000u);
    gm_set_u8(R(3) + 840, R(7));
    R(0) = rotl32(R(7), 4) & 0x1u;
    CR0(ctx, R(0));
    R(4) = rotl32(R(7), 16) & 0x7u;
    R(6) = R(4) + 1;
    R(5) = rotl32(R(7), 24) & 0xFFu;
    R(4) = rotl32(R(7), 1) & 0x1u;
    R(0) = rotl32(R(7), 2) & 0x1u;
    gm_set_u8(R(3) + 3201, R(6));
    NV_R(29, R(3));
    NV_R(30, KTH_PROFILE);
    NV_R(31, KTH_RO_1CB8);
    gm_set_u8(R(3) + 3200, R(5));
    gm_set_u8(R(3) + 3203, R(4));
    gm_set_u8(R(3) + 3207, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 2;
        BL(0x80A3D634u, rndInt__8dGameComFUl_800B2EE0);
        R(4) = gm_u8(R(29) + 3201);
        R(5) = R(3) & 0xFFu;
        NV_R(28, 1);
        NV_R(26, R(4) - 1);
        for (;;) {                                  /* (entered at its test) */
            cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
            if (CR_BIT(ctx, 0)) break;
            GM_LOOP();
            R(0) = gm_u8(R(29) + 3200);
            { uint32_t s_ = R(26) & 63; R(27) = s_ > 31 ? 0 : R(28) << s_; }
            R(0) = R(0) &R(27);
            { uint32_t s_ = R(26) & 63; int32_t v_ = (int32_t)R(0); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(0) = res_; }
            R(0) = R(0) & 0xFFu;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = 2;
                BL(0x80A3D668u, rndInt__8dGameComFUl_800B2EE0);
                R(5) = R(3) & 0xFFu;
            }
            cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u8(R(29) + 3202);
                R(0) = R(27) & 0xFFu;
                R(0) = R(3) | R(0);
                gm_set_u8(R(29) + 3202, R(0));
            }
            NV_R(26, R(26) - 1);
        }
    } else {
        R(0) = rotl32(R(7), 12) & 0xFFu;
        gm_set_u8(R(3) + 3202, R(0));
    }
    R(4) = 0x80370000u;
    R(3) = R(29) + 1316;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    R(6) = 0;
    R(7) = 32;
    BL(0x80A3D6B8u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = KTH_DATA_4948;
    R(3) = gm_u32(D_8042A038);
    R(4) = KTH_DATA_4964;
    R(3) = R(3) + 4;
    BL(0x80A3D6D0u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29);
    BL(0x80A3D6DCu, hle_fn_3_9AF80);
    R(3) = R(29) + 1316;
    BL(0x80A3D6E4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(3) = gm_u8(R(29) + 3201);
    R(0) = 0x43300000u;
    gm_set_u32(sp + 28, R(3));
    R(10) = 0x80A40000u;
    LFS(7, KTH_RO_1CC0);
    R(9) = 0x80A40000u;
    gm_set_u32(sp + 24, R(0));
    R(10) = D_80A3DF90;
    { uint32_t ea_ = KTH_RO_1CE0; FU(2) = ld64(base, ea_); }
    R(9) = D_80A3DFC0;
    { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
    NV_R(28, 0);
    LFS(0, KTH_RO_1CD8);
    R(4) = R(29);
    FS(1, F(1) - F(2));
    LFS(6, KTH_RO_1CC4);
    LFS(5, KTH_RO_1CC8);
    R(3) = R(29) + 2308;
    LFS(4, KTH_RO_1CCC);
    R(5) = R(29) + 2536;
    FS(1, F(0) * F(1));
    LFS(3, KTH_RO_1CD0);
    LFS(2, KTH_RO_1CD4);
    R(8) = R(29) + 220;
    LFS(0, KTH_RO_1CDC);
    R(6) = 3;
    STFS(R(29) + AC_SCALE_X, 7);
    R(7) = gm_u8(R(29) + 911);
    STFS(R(29) + AC_SCALE_Y, 7);
    STFS(R(29) + AC_SCALE_Z, 7);
    STFS(R(29) + 800, 6);
    STFS(R(29) + 804, 5);
    STFS(R(29) + 792, 4);
    STFS(R(29) + 796, 3);
    STFS(R(29) + 2536, 2);
    STFS(R(29) + 2540, 1);
    STFS(R(29) + 2544, 0);
    STFS(R(29) + 2548, 6);
    gm_set_u32(R(29) + 2552, R(10));
    gm_set_u32(R(29) + 2556, R(28));
    gm_set_u32(R(29) + 2560, R(9));
    BL(0x80A3D78Cu, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(0) = gm_u32(R(29) + 2516);
    R(3) = R(29) + 2308;
    R(0) = R(0) | 0x40u;
    gm_set_u32(R(29) + 2516, R(0));
    BL(0x80A3D7A0u, hle_entry__9dBg_ctr_cFv);
    gm_set_u8(R(29) + 3206, R(28));
    NV_R(28, KTH_DATA_493C);
    NV_R(27, 0);
    NV_R(31, 1);
    for (;;) {                                  /* (entered at its test) */
        R(0) = gm_u8(R(29) + 3201);
        cr_cmp_s(ctx, 0, (int32_t)R(27), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        R(3) = R(29);
        R(4) = R(27);
        BL(0x80A3D7C0u, hle_fn_3_9AE60);
        R(7) = gm_u32(KTH_DATA_493C);
        R(3) = R(29);
        R(6) = gm_u32(KTH_DATA_4940);
        R(5) = R(27);
        R(0) = gm_u32(KTH_DATA_4944);
        R(4) = sp + 8;
        gm_set_u32(sp + 8, R(7));
        gm_set_u32(sp + 12, R(6));
        gm_set_u32(sp + 16, R(0));
        BL(0x80A3D7E8u, hle_fn_3_9B0C0);
        { uint32_t s_ = R(27) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
        R(3) = gm_u8(R(29) + 3206);
        R(0) = R(0) & 0xFFu;
        NV_R(27, R(27) + 1);
        R(0) = R(3) | R(0);
        gm_set_u8(R(29) + 3206, R(0));
    }
    R(0) = 0;
    gm_set_u32(R(29) + 3108, R(0));
    R(3) = 1;
    R(11) = sp + 64;
}

/* 0x80A3D830: execute (vtable + 0x20) */
static void kth_execute(GM_CTX) {
    I2_FN(0x80A3D830u);
    NV_R(31, 0);
    NV_R(30, R(3));
    for (;;) {                                  /* (entered at its test) */
        R(0) = gm_u8(R(30) + 3201);
        cr_cmp_s(ctx, 0, (int32_t)R(31), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        R(3) = R(30);
        R(4) = R(31);
        R(5) = 0;
        BL(0x80A3D860u, hle_fn_3_9AF00);
        R(3) = R(30);
        R(4) = R(31);
        R(5) = 1;
        BL(0x80A3D870u, hle_fn_3_9AF00);
        R(3) = R(30);
        R(4) = R(31);
        BL(0x80A3D87Cu, hle_fn_3_9B190);
        NV_R(31, R(31) + 1);
    }
    R(3) = R(30);
    BL(0x80A3D894u, hle_fn_3_9B220);
    R(0) = 0;
    gm_set_u8(R(30) + 3204, R(0));
    R(3) = R(30) + 2308;
    BL(0x80A3D8A4u, hle_calc__9dBg_ctr_cFv);
    R(0) = gm_u32(R(30) + 3108);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u8(R(30) + 3205);
        R(0) = gm_u8(R(30) + 3206);
        cr_cmp_u(ctx, 0, R(3), R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = 1;
            BL(0x80A3D8CCu, hle_Delete__13dStageActor_cFUc);
        }
    } else {
        R(3) = R(30);
        R(4) = 0;
        BL(0x80A3D8DCu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    }
    R(3) = 1;
}

/* 0x80A3D900: draw (vtable + 0x2C) */
static void kth_draw(GM_CTX) {
    I2_FN(0x80A3D900u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(3) + 3108);
    NV_R(31, 0x80AD0000u);
    NV_R(26, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(31, KTH_RO_1CB8);
    if (!CR_BIT(ctx, 2)) {
        NV_R(30, R(26));
        NV_R(29, R(26));
        NV_R(28, R(3) + 1348);
        NV_R(27, 0);
        NV_R(25, 0);
        NV_R(24, 1);
        for (;;) {                                  /* (entered at its test) */
            R(0) = gm_u8(R(26) + 3201);
            cr_cmp_s(ctx, 0, (int32_t)R(27), (int32_t)R(0));
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
            { uint32_t s_ = R(27) & 63; R(0) = s_ > 31 ? 0 : R(24) << s_; }
            R(3) = gm_u8(R(26) + 3205);
            R(0) = R(0) & 0xFFu;
            R(0) = R(3) &R(0);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                LFS(0, R(30) + 2916);
                R(3) = sp + 40;
                STFS(sp + 40, 0);
                R(4) = sp + 32;
                R(5) = 1;
                LFS(0, R(30) + 2920);
                STFS(sp + 44, 0);
                LFS(0, R(30) + 2924);
                STFS(sp + 48, 0);
                R(6) = (uint32_t)gm_s16(R(29) + 3128);
                R(0) = (uint32_t)gm_s16(R(29) + 3112);
                gm_set_u16(sp + 32, R(0));
                gm_set_u16(sp + 34, R(6));
                gm_set_u16(sp + 36, R(25));
                BL(0x80A3D9A8u, hle_fn_80064AF0);
                LFS(3, sp + 48);
                R(3) = R(26) + 124;
                LFS(2, sp + 44);
                LFS(1, sp + 40);
                BL(0x80A3D9BCu, PSMTXTrans_801C0BD0);
                R(0) = gm_u16(sp + 34);
                R(3) = R(26) + 124;
                gm_set_u16(sp + 28, R(0));
                R(4) = sp + 28;
                BL(0x80A3D9D0u, hle_applyRotationY__4mMtxFPs);
                LFS(1, KTH_RO_1CC4);
                R(3) = sp + 104;
                LFS(2, KTH_RO_1CDC);
                FU(3) = FU(1);
                BL(0x80A3D9E4u, PSMTXTrans_801C0BD0);
                R(3) = R(26) + 124;
                R(4) = sp + 104;
                R(5) = R(3);
                BL(0x80A3D9F4u, PSMTXConcat_801C0540);
                R(0) = gm_u16(sp + 32);
                R(3) = R(26) + 124;
                gm_set_u16(sp + 24, R(0));
                R(4) = sp + 24;
                BL(0x80A3DA08u, hle_applyRotationX__4mMtxFPs);
                LFS(1, KTH_RO_1CC4);
                R(3) = sp + 56;
                LFS(2, KTH_RO_1CD4);
                FU(3) = FU(1);
                BL(0x80A3DA1Cu, PSMTXTrans_801C0BD0);
                R(3) = R(26) + 124;
                R(4) = sp + 56;
                R(5) = R(3);
                BL(0x80A3DA2Cu, PSMTXConcat_801C0540);
                R(0) = gm_u16(sp + 36);
                R(3) = R(26) + 124;
                gm_set_u16(sp + 20, R(0));
                R(4) = sp + 20;
                BL(0x80A3DA40u, hle_applyRotationZ__4mMtxFPs);
                R(3) = R(28);
                R(4) = R(26) + 124;
                BL(0x80A3DA4Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
                R(3) = R(28);
                R(4) = R(26) + 220;
                BL(0x80A3DA58u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
                R(3) = R(28);
                R(4) = 0;
                BL(0x80A3DA64u, hle_calcWorld__Q23m3d5mdl_cFb);
                R(12) = gm_u32(R(28) + 0);
                R(3) = R(28);
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A3DA78u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            NV_R(30, R(30) + 12);
            NV_R(29, R(29) + 2);
            NV_R(28, R(28) + 64);
            NV_R(27, R(27) + 1);
        }
    } else {
        LFS(0, R(3) + AC_POS_X);
        NV_R(24, R(26));
        STFS(sp + 40, 0);
        NV_R(25, R(3) + 1348);
        { uint32_t ea_ = KTH_RO_1CE8; FU(30) = ld64(base, ea_); }
        NV_R(29, 0);
        LFS(0, R(3) + AC_POS_Y);
        NV_R(28, 0x43300000u);
        STFS(sp + 44, 0);
        NV_R(27, 0);
        LFS(31, KTH_RO_1CD8);
        LFS(0, R(3) + AC_POS_Z);
        STFS(sp + 48, 0);
        for (;;) {                                  /* (entered at its test) */
            R(0) = gm_u8(R(26) + 3201);
            cr_cmp_s(ctx, 0, (int32_t)R(29), (int32_t)R(0));
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
            R(0) = R(29) ^ 0x80000000u;
            gm_set_u32(sp + 156, R(0));
            LFS(0, R(26) + AC_POS_Y);
            R(3) = sp + 40;
            gm_set_u32(sp + 152, R(28));
            R(4) = sp + 32;
            R(5) = 1;
            { uint32_t ea_ = sp + 152; FU(1) = ld64(base, ea_); }
            FS(1, F(1) - F(30));
            FS(1, F(31) * F(1));
            FS(0, F(0) + F(1));
            STFS(sp + 44, 0);
            R(0) = (uint32_t)gm_s16(R(24) + 3128);
            gm_set_u16(sp + 34, R(0));
            gm_set_u16(sp + 32, R(27));
            gm_set_u16(sp + 36, R(27));
            BL(0x80A3DB14u, hle_fn_80064AF0);
            LFS(3, sp + 48);
            R(3) = R(26) + 124;
            LFS(2, sp + 44);
            LFS(1, sp + 40);
            BL(0x80A3DB28u, PSMTXTrans_801C0BD0);
            R(0) = gm_u16(sp + 36);
            R(3) = R(26) + 124;
            gm_set_u16(sp + 16, R(0));
            R(4) = sp + 16;
            BL(0x80A3DB3Cu, hle_applyRotationZ__4mMtxFPs);
            R(0) = gm_u16(sp + 32);
            R(3) = R(26) + 124;
            gm_set_u16(sp + 12, R(0));
            R(4) = sp + 12;
            BL(0x80A3DB50u, hle_applyRotationX__4mMtxFPs);
            R(0) = gm_u16(sp + 34);
            R(3) = R(26) + 124;
            gm_set_u16(sp + 8, R(0));
            R(4) = sp + 8;
            BL(0x80A3DB64u, hle_applyRotationY__4mMtxFPs);
            R(3) = R(25);
            R(4) = R(26) + 124;
            BL(0x80A3DB70u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
            R(3) = R(25);
            R(4) = R(26) + 220;
            BL(0x80A3DB7Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
            R(3) = R(25);
            R(4) = 0;
            BL(0x80A3DB88u, hle_calcWorld__Q23m3d5mdl_cFb);
            R(12) = gm_u32(R(25) + 0);
            R(3) = R(25);
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A3DB9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            NV_R(24, R(24) + 2);
            NV_R(25, R(25) + 64);
            NV_R(29, R(29) + 1);
        }
    }
    R(3) = 1;
    R(11) = sp + 192;
}

/* 0x80A3DBE0: doDelete (vtable + 0x14) */
static void kth_doDelete(GM_CTX) {
    I2_FN(0x80A3DBE0u);
    R(3) = R(3) + 2308;
    BL(0x80A3DBF4u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x80A3DC10: isOutOfView (vtable + 0x60) (dEn_c's slot: isOutOfView) */
static void kth_isOutOfView(GM_CTX) {
    R(0) = gm_u32(R(3) + 3108);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    hle_isOutOfView__13dStageActor_cFv(ctx, base); return;
}

/* 0x80A3DC28: (by use) no calls */
static void kth_fDC28(GM_CTX) {
}

/* 0x80A3DC30: (by use) no calls */
static void kth_fDC30(GM_CTX) {
    R(4) = rotl32(R(4), 5) & 0xFFFFFFE0u;
    R(0) = 0;
    R(3) = R(3) + R(4);
    gm_set_u32(R(3) + 2564, R(0));
    gm_set_u32(R(3) + 2568, R(0));
    gm_set_u32(R(3) + 2572, R(0));
    gm_set_u32(R(3) + 2576, R(0));
    gm_set_u32(R(3) + 2580, R(0));
    gm_set_u32(R(3) + 2584, R(0));
    gm_set_u32(R(3) + 2588, R(0));
    gm_set_u32(R(3) + 2592, R(0));
}

/* 0x80A3DC60: (by use) no calls */
static void kth_fDC60(GM_CTX) {
    R(0) = rotl32(R(4), 5) & 0xFFFFFFE0u;
    R(4) = rotl32(R(5), 2) & 0x3FCu;
    R(0) = R(3) + R(0);
    R(3) = R(4) + R(0);
    R(0) = gm_u32(R(3) + 2564);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(3) + 2572);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 1;
        return;
    }
    R(0) = gm_u32(R(3) + 2580);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 2;
        return;
    }
    R(0) = gm_u32(R(3) + 2588);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 3;
        return;
    }
    R(3) = -1;
}

/* 0x80A3DCD0: (by use) calls search */
static void kth_fDCD0(GM_CTX) {
    I2_FN(0x80A3DCD0u);
    R(0) = rotl32(R(4), 5) & 0xFFFFFFE0u;
    R(4) = rotl32(R(5), 2) & 0x3FCu;
    R(0) = R(3) + R(0);
    NV_R(31, 0);
    NV_R(30, R(4) + R(0));
    NV_R(29, 0);
    for (;;) {
        R(3) = gm_u32(R(30) + 2564);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            BL(0x80A3DD10u, hle_search__7fBase_cFUi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                gm_set_u32(R(30) + 2564, R(31));
            }
        }
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 8);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
}

/* 0x80A3DD50: (by use) calls GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb .. */
static void kth_fDD50(GM_CTX) {
    I2_FN(0x80A3DD50u);
    gptr sp = gm_frame_sp;
    NV_R(30, 0x80AF0000u);
    NV_R(26, R(3));
    NV_R(30, KTH_PROFILE);
    NV_R(29, R(3) + 1348);
    NV_R(28, R(3) + 1860);
    NV_R(27, 0);
    NV_R(31, 1);
    NV_R(24, 0x80AD0000u);
    for (;;) {                                  /* (entered at its test) */
        R(0) = gm_u8(R(26) + 3201);
        cr_cmp_s(ctx, 0, (int32_t)R(27), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        R(0) = gm_u8(R(26) + 3200);
        { uint32_t s_ = R(27) & 63; R(23) = s_ > 31 ? 0 : R(31) << s_; }
        R(0) = R(0) &R(23);
        { uint32_t s_ = R(27) & 63; int32_t v_ = (int32_t)R(0); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(0) = res_; }
        R(0) = R(0) & 0xFFu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(26) + 1344;
            R(4) = KTH_DATA_4978;
            BL(0x80A3DDACu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
            NV_R(25, R(3));
        } else {
            R(3) = R(26) + 1344;
            R(4) = KTH_DATA_498C;
            BL(0x80A3DDC0u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
            NV_R(25, R(3));
        }
        gm_set_u32(sp + 16, R(25));
        R(3) = R(29);
        R(4) = sp + 16;
        R(5) = R(26) + 1316;
        R(6) = 32;
        R(7) = 1;
        R(8) = 0;
        BL(0x80A3DDE4u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
        R(3) = R(29);
        BL(0x80A3DDECu, hle_sub_80064BD0);
        R(0) = gm_u8(R(26) + 3200);
        R(0) = R(0) &R(23);
        { uint32_t s_ = R(27) & 63; int32_t v_ = (int32_t)R(0); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(0) = res_; }
        R(0) = R(0) & 0xFFu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(26) + 1344;
            R(4) = KTH_DATA_49A0;
            BL(0x80A3DE0Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 8, R(3));
            NV_R(23, R(3));
            R(3) = R(28);
            R(4) = sp + 12;
            gm_set_u32(sp + 12, R(25));
            R(5) = sp + 8;
            R(6) = R(26) + 1316;
            R(7) = 0;
            BL(0x80A3DE30u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
            gm_set_u32(sp + 20, R(23));
            R(3) = R(28);
            R(4) = R(29);
            R(5) = sp + 20;
            R(6) = 1;
            BL(0x80A3DE48u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
            LFS(1, KTH_RO_1CC0);
            R(3) = R(29);
            R(4) = R(28);
            BL(0x80A3DE58u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        }
        NV_R(29, R(29) + 64);
        NV_R(28, R(28) + 56);
        NV_R(27, R(27) + 1);
    }
    R(11) = sp + 64;
}

/* 0x80A3DE90: (by use) calls __ptmf_cmpr, __ptmf_test, __ptmf_scall */
static void kth_fDE90(GM_CTX) {
    I2_FN(0x80A3DE90u);
    R(0) = (uint32_t)((int32_t)R(5) * 12);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(3) = R(3) + R(0);
    NV_R(31, R(3) + 2820);
    R(3) = R(31);
    BL(0x80A3DECCu, __ptmf_cmpr_802DCBC0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80A3DEDCu, __ptmf_test_802DCB90);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(28) + R(30);
            R(0) = -1;
            gm_set_u8(R(3) + 3208, R(0));
            R(3) = R(28);
            R(4) = R(30);
            R(12) = R(31);
            BL(0x80A3DF00u, __ptmf_scall_802DCBFC);
            R(0) = R(0) | 0x0u;
        }
        R(6) = gm_u32(R(29) + 4);
        R(5) = R(28) + R(30);
        R(3) = gm_u32(R(29) + 0);
        R(0) = 0;
        gm_set_u32(R(31) + 0, R(3));
        R(3) = R(28);
        R(4) = R(30);
        R(12) = R(31);
        gm_set_u32(R(31) + 4, R(6));
        R(6) = gm_u32(R(29) + 8);
        gm_set_u32(R(31) + 8, R(6));
        gm_set_u8(R(5) + 3208, R(0));
        BL(0x80A3DF38u, __ptmf_scall_802DCBFC);
        R(0) = R(0) | 0x0u;
    }
    R(3) = 1;
}

/* 0x80A3DF60: (by use) calls __ptmf_scall */
static void kth_fDF60(GM_CTX) {
    I2_FN(0x80A3DF60u);
    R(0) = (uint32_t)((int32_t)R(4) * 12);
    R(5) = R(3) + R(0);
    R(12) = R(5) + 2820;
    BL(0x80A3DF7Cu, __ptmf_scall_802DCBFC);
    R(0) = R(0) | 0x0u;
}

/* 0x80A3DF90: (by use) no calls */
static void kth_fDF90(GM_CTX) {
    R(5) = 0x80430000u;
    R(0) = gm_u8(D_80429CFA);
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) return;
    R(0) = gm_u8(R(4) + 908);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (!CR_BIT(ctx, 2)) return;
    }
    R(0) = 1;
    gm_set_u8(R(3) + 3204, R(0));
}

/* 0x80A3DFC0: (by use) no calls */
static void kth_fDFC0(GM_CTX) {
    R(5) = 0x80430000u;
    R(0) = gm_u8(D_80429CFA);
    R(0) = R(0) & 0x8u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) return;
    R(0) = gm_u8(R(4) + 908);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (!CR_BIT(ctx, 2)) return;
    }
    R(0) = 1;
    gm_set_u8(R(3) + 3204, R(0));
}

/* 0x80A3DFF0: (by use) calls isAnimationDone__Q23m3d6fanm_cFv, setCurrentFrame__Q23m3d6fanm_cFf; 1 virtual / pointer call */
static void kth_fDFF0(GM_CTX) {
    I2_FN(0x80A3DFF0u);
    gptr sp = gm_frame_sp;
    NV_R(25, R(3));
    NV_R(29, R(3) + 1348);
    NV_R(28, R(3) + 1860);
    NV_R(26, 0);
    NV_R(30, 0);
    NV_R(31, 0x80AD0000u);
    for (;;) {                                  /* (entered at its test) */
        R(0) = gm_u8(R(25) + 3201);
        cr_cmp_s(ctx, 0, (int32_t)R(26), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        NV_R(27, R(25) + R(26));
        R(0) = gm_u8(R(27) + 3160);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(29) + 0);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 28);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A3E044u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(28);
            BL(0x80A3E04Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                gm_set_u8(R(27) + 3160, R(30));
                R(3) = R(28);
                LFS(1, KTH_RO_1CC4);
                BL(0x80A3E064u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
            }
        }
        NV_R(29, R(29) + 64);
        NV_R(28, R(28) + 56);
        NV_R(26, R(26) + 1);
    }
    R(11) = sp + 48;
}

/* 0x80A3E0A0: (by use) referenced from 0x80AF4944 (a callback); calls rndInt, __ptmf_cmpr, fn_3_AA270, fn_80094490, cvtSndObjctPos, startSound ..; 4 calls to the row's own */
static void kth_callback_E0A0(GM_CTX) {
    I2_FN(0x80A3E0A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3) + R(4));
    NV_R(29, 0x80AF0000u);
    R(0) = gm_u8(R(31) + 3208);
    NV_R(30, 0x80AD0000u);
    NV_R(27, R(3));
    NV_R(28, R(4));
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    NV_R(29, KTH_PROFILE);
    NV_R(30, KTH_RO_1CB8);
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        R(5) = gm_u8(R(3) + 840);
        { uint32_t s_ = R(4) & 63; R(8) = s_ > 31 ? 0 : R(0) << s_; }
        R(6) = KTH_RO_1CBC;
        R(5) = R(5) &R(8);
        R(0) = rotl32(R(4), 1) & 0xFFFFFFFEu;
        { uint32_t s_ = R(4) & 63; int32_t v_ = (int32_t)R(5); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(7) = res_; }
        R(5) = R(3) + R(0);
        R(0) = rotl32(R(7), 1) & 0x1FEu;
        R(0) = (uint32_t)gm_s16(R(6) + R(0));
        gm_set_u16(R(5) + 3128, R(0));
        R(0) = gm_u8(R(3) + 3200);
        R(0) = R(0) &R(8);
        { uint32_t s_ = R(4) & 63; int32_t v_ = (int32_t)R(0); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(0) = res_; }
        R(0) = R(0) & 0xFFu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(3) + 4);
            R(0) = rotl32(R(0), 4) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = 6;
                BL(0x80A3E130u, rndInt__8dGameComFUl_800B2EE0);
                R(4) = rotl32(R(3), 5) & 0xFFFFFFE0u;
                R(0) = R(4) + 16;
                gm_set_u8(R(31) + 3144, R(0));
            } else {
                R(0) = 32;
                gm_set_u8(R(31) + 3144, R(0));
            }
        }
        R(3) = R(27) + R(28);
        R(0) = 64;
        gm_set_u8(R(3) + 3152, R(0));
        R(3) = gm_u8(R(31) + 3208);
        R(0) = R(3) + 1;
        gm_set_u8(R(31) + 3208, R(0));
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(0), -1);
        if (!CR_BIT(ctx, 2)) {
            R(5) = 1;
            R(7) = gm_u8(R(3) + 3200);
            { uint32_t s_ = R(4) & 63; R(8) = s_ > 31 ? 0 : R(5) << s_; }
            R(0) = R(7) &R(8);
            { uint32_t s_ = R(4) & 63; int32_t v_ = (int32_t)R(0); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(0) = res_; }
            R(0) = R(0) & 0xFFu;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(6) = gm_u8(R(3) + 3201);
                R(8) = R(4) + 1;
                R(0) = R(6) - R(8);
                ctx->ctr = R(0);
                cr_cmp_s(ctx, 0, (int32_t)R(8), (int32_t)R(6));
                if (CR_BIT(ctx, 0)) {
                    for (;;) {
                        { uint32_t s_ = R(8) & 63; R(0) = s_ > 31 ? 0 : R(5) << s_; }
                        R(0) = R(7) &R(0);
                        { uint32_t s_ = R(8) & 63; int32_t v_ = (int32_t)R(0); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(0) = res_; }
                        R(0) = R(0) & 0xFFu;
                        CR0(ctx, R(0));
                        if (CR_BIT(ctx, 2)) {
                            R(0) = (uint32_t)((int32_t)R(8) * 12);
                            R(5) = KTH_DATA_49A8;
                            R(6) = gm_u32(KTH_DATA_49AC);
                            R(4) = sp + 72;
                            R(7) = gm_u32(KTH_DATA_49A8);
                            R(5) = gm_u32(KTH_DATA_49B0);
                            R(3) = R(3) + R(0);
                            gm_set_u32(sp + 72, R(7));
                            R(3) = R(3) + 2820;
                            gm_set_u32(sp + 76, R(6));
                            gm_set_u32(sp + 80, R(5));
                            BL(0x80A3E1E4u, __ptmf_cmpr_802DCBC0);
                            R(0) = cntlzw(R(3));
                            R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                R(4) = KTH_DATA_49B4;
                                R(7) = gm_u32(KTH_DATA_49B4);
                                R(6) = gm_u32(KTH_DATA_49B8);
                                R(3) = R(27);
                                R(0) = gm_u32(KTH_DATA_49BC);
                                R(5) = R(28);
                                gm_set_u32(sp + 60, R(7));
                                R(4) = sp + 60;
                                gm_set_u32(sp + 64, R(6));
                                gm_set_u32(sp + 68, R(0));
                                BL(0x80A3E21Cu, hle_fn_3_9B0C0);
                            }
                            R(3) = 1;
                            R(11) = sp + 128;
                            return;
                        }
                        R(8) = R(8) + 1;
                        ctx->ctr--;
                        if (!(ctx->ctr != 0)) break;
                        GM_LOOP();
                    }
                }
                { uint32_t a_ = R(4); R(5) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(5) < a_; }
                CR0(ctx, R(5));
                R(4) = 1;
                R(0) = R(5) + 1;
                ctx->ctr = R(0);
                if (!CR_BIT(ctx, 0)) {
                    for (;;) {
                        { uint32_t s_ = R(5) & 63; R(0) = s_ > 31 ? 0 : R(4) << s_; }
                        R(0) = R(7) &R(0);
                        { uint32_t s_ = R(5) & 63; int32_t v_ = (int32_t)R(0); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(0) = res_; }
                        R(0) = R(0) & 0xFFu;
                        CR0(ctx, R(0));
                        if (CR_BIT(ctx, 2)) {
                            R(0) = (uint32_t)((int32_t)R(5) * 12);
                            R(5) = KTH_DATA_49C0;
                            R(6) = gm_u32(KTH_DATA_49C4);
                            R(4) = sp + 48;
                            R(7) = gm_u32(KTH_DATA_49C0);
                            R(5) = gm_u32(KTH_DATA_49C8);
                            R(3) = R(3) + R(0);
                            gm_set_u32(sp + 48, R(7));
                            R(3) = R(3) + 2820;
                            gm_set_u32(sp + 52, R(6));
                            gm_set_u32(sp + 56, R(5));
                            BL(0x80A3E284u, __ptmf_cmpr_802DCBC0);
                            R(0) = cntlzw(R(3));
                            R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                R(4) = KTH_DATA_49CC;
                                R(7) = gm_u32(KTH_DATA_49CC);
                                R(6) = gm_u32(KTH_DATA_49D0);
                                R(3) = R(27);
                                R(0) = gm_u32(KTH_DATA_49D4);
                                R(5) = R(28);
                                gm_set_u32(sp + 36, R(7));
                                R(4) = sp + 36;
                                gm_set_u32(sp + 40, R(6));
                                gm_set_u32(sp + 44, R(0));
                                BL(0x80A3E2BCu, hle_fn_3_9B0C0);
                            }
                            R(3) = 1;
                            R(11) = sp + 128;
                            return;
                        }
                        R(5) = R(5) - 1;
                        ctx->ctr--;
                        if (!(ctx->ctr != 0)) break;
                        GM_LOOP();
                    }
                }
            } else {
                R(5) = gm_u8(R(31) + 3144);
                cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = R(5) - 1;
                    gm_set_u8(R(31) + 3144, R(0));
                    R(0) = R(0) & 0xFFu;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(5) = R(4) ^ 0x80000000u;
                        R(0) = 0x43300000u;
                        gm_set_u32(sp + 100, R(5));
                        R(6) = 0x80430000u;
                        { uint32_t ea_ = KTH_RO_1CE8; FU(2) = ld64(base, ea_); }
                        R(5) = 0x80430000u;
                        gm_set_u32(sp + 96, R(0));
                        R(6) = gm_u32(D_80429E00);
                        { uint32_t ea_ = sp + 96; FU(1) = ld64(base, ea_); }
                        LFS(0, KTH_RO_1CD8);
                        FS(1, F(1) - F(2));
                        LFS(5, R(6) + 56);
                        LFS(2, R(6) + 64);
                        LFS(4, R(3) + AC_POS_X);
                        FS(0, F(0) * F(1));
                        STFS(sp + 84, 4);
                        LFS(3, KTH_RO_1CDC);
                        FS(6, F(5) + F(2));
                        LFS(1, R(3) + AC_POS_Y);
                        FS(2, F(3) + F(0));
                        LFS(0, KTH_RO_1CC4);
                        STFS(sp + 92, 0);
                        FS(2, F(1) + F(2));
                        R(5) = gm_u32(D_80429D40);
                        STFS(sp + 88, 2);
                        R(0) = gm_u32(R(5) + 36);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u8(R(3) + 3203);
                            R(5) = 0;
                            cr_cmp_u(ctx, 0, R(0), 0x1u);
                            if (CR_BIT(ctx, 2)) {
                                R(5) = 1;
                            } else {
                                LFS(1, KTH_RO_1CF0);
                                LFS(0, R(3) + 792);
                                FS(1, F(1) * F(0));
                                FS(0, F(4) + F(1));
                                cr_fcmp(ctx, 0, F(5), F(0));
                                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                                if (CR_BIT(ctx, 2)) {
                                    FS(0, F(4) - F(1));
                                    cr_fcmp(ctx, 0, F(6), F(0));
                                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                                    if (CR_BIT(ctx, 2)) {
                                        LFS(1, R(6) + 60);
                                        FS(0, F(3) + F(1));
                                        cr_fcmp(ctx, 0, F(2), F(0));
                                        if (CR_BIT(ctx, 0)) {
                                            LFS(0, R(6) + 68);
                                            FS(0, F(1) - F(0));
                                            FS(0, F(0) - F(3));
                                            cr_fcmp(ctx, 0, F(0), F(2));
                                            if (CR_BIT(ctx, 0)) {
                                                R(5) = 1;
                                            }
                                        }
                                    }
                                }
                            }
                            cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                            if (!CR_BIT(ctx, 2)) {
                                R(0) = gm_u8(R(3) + 840);
                                R(3) = R(27);
                                R(0) = R(0) &R(8);
                                { uint32_t s_ = R(4) & 63; int32_t v_ = (int32_t)R(0); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(0) = res_; }
                                R(4) = R(28);
                                NV_R(26, R(0) & 0xFFu);
                                R(5) = R(26);
                                BL(0x80A3E3F0u, hle_fn_3_9AE90);
                                cr_cmp_s(ctx, 0, (int32_t)R(3), -1);
                                NV_R(31, R(3));
                                if (!CR_BIT(ctx, 2)) {
                                    LFS(1, R(27) + AC_POS_Z);
                                    R(0) = rotl32(R(26), 4) & 0xFF0u;
                                    LFS(0, KTH_RO_1CD8);
                                    R(4) = R(0) | 0x2u;
                                    R(3) = rotl32(R(3), 8) & 0xFFFFFF00u;
                                    R(0) = 0;
                                    FS(0, F(1) - F(0));
                                    R(4) = R(4) | R(3);
                                    gm_set_u8(sp + 8, R(0));
                                    R(3) = sp + 84;
                                    R(5) = sp + 8;
                                    R(6) = 32;
                                    STFS(sp + 92, 0);
                                    { ctx->lr = 0x80A3E434u; ppc_call_indirect(ctx, base, 0x80A4D040u); }   /* (fn_3_AA270, in en-11: by address) */
                                    cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
                                    NV_R(29, R(3));
                                    if (!CR_BIT(ctx, 2)) {
                                        LFS(1, R(27) + AC_POS_X);
                                        LFS(0, KTH_RO_1CDC);
                                        FS(1, F(1) - F(0));
                                    } else {
                                        LFS(1, KTH_RO_1CDC);
                                        LFS(0, R(27) + AC_POS_X);
                                        FS(1, F(1) + F(0));
                                    }
                                    LFS(0, KTH_RO_1CF4);
                                    R(3) = sp + 84;
                                    STFS(sp + 84, 1);
                                    STFS(sp + 92, 0);
                                    BL(0x80A3E470u, fn_80094490);
                                    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
                                    if (!CR_BIT(ctx, 2)) {
                                        R(0) = rotl32(R(28), 5) & 0xFFFFFFE0u;
                                        R(3) = rotl32(R(31), 3) & 0xFFFFFFF8u;
                                        R(4) = R(27) + R(0);
                                        R(5) = 0x80430000u;
                                        R(3) = R(4) + R(3);
                                        R(0) = rotl32(R(26), 2) & 0x3FCu;
                                        R(4) = gm_u32(R(29) + 0);
                                        R(3) = R(3) + R(0);
                                        gm_set_u32(R(3) + 2564, R(4));
                                        R(3) = sp + 16;
                                        R(4) = R(27) + 172;
                                        NV_R(29, gm_u32(D_80429D60));
                                        BL(0x80A3E4ACu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                                        R(3) = R(29);
                                        R(5) = sp + 16;
                                        R(4) = 445;
                                        R(6) = 0;
                                        BL(0x80A3E4C0u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                                        R(0) = (uint32_t)((int32_t)R(28) * 56);
                                        R(3) = R(27) + R(28);
                                        R(4) = 1;
                                        gm_set_u8(R(3) + 3160, R(4));
                                        LFS(1, KTH_RO_1CC4);
                                        R(3) = R(27) + R(0);
                                        R(3) = R(3) + 1860;
                                        BL(0x80A3E4E0u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                                    }
                                }
                            }
                        }
                    }
                } else {
                    R(4) = gm_u8(R(31) + 3152);
                    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = R(4) - 1;
                        gm_set_u8(R(31) + 3152, R(0));
                        R(0) = R(0) & 0xFFu;
                        CR0(ctx, R(0));
                        if (CR_BIT(ctx, 2)) {
                            R(4) = KTH_DATA_49D8;
                            R(7) = gm_u32(KTH_DATA_49D8);
                            R(6) = gm_u32(KTH_DATA_49DC);
                            R(5) = R(28);
                            R(0) = gm_u32(KTH_DATA_49E0);
                            R(4) = sp + 24;
                            gm_set_u32(sp + 24, R(7));
                            gm_set_u32(sp + 28, R(6));
                            gm_set_u32(sp + 32, R(0));
                            BL(0x80A3E528u, hle_fn_3_9B0C0);
                            R(3) = 1;
                            R(11) = sp + 128;
                            return;
                        }
                    }
                }
            }
        }
    }
    R(3) = 1;
    R(11) = sp + 128;
}

/* 0x80A3E550: (by use) referenced from 0x80AF49B0 (a callback); 1 call to the row's own */
static void kth_callback_E550(GM_CTX) {
    I2_FN(0x80A3E550u);
    gptr sp = gm_frame_sp;
    R(6) = R(3) + R(4);
    R(0) = gm_u8(R(6) + 3208);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        R(7) = gm_u8(R(3) + 840);
        { uint32_t s_ = R(4) & 63; R(5) = s_ > 31 ? 0 : R(0) << s_; }
        R(0) = R(7) &R(5);
        { uint32_t s_ = R(4) & 63; int32_t v_ = (int32_t)R(0); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(0) = res_; }
        R(5) = R(7) & ~R(5);
        R(0) = R(0) & 0xFFu;
        R(0) = R(0) ^ 0x1u;
        { uint32_t s_ = R(4) & 63; R(0) = s_ > 31 ? 0 : R(0) << s_; }
        R(0) = R(5) | R(0);
        gm_set_u8(R(3) + 840, R(0));
        R(3) = gm_u8(R(6) + 3208);
        R(0) = R(3) + 1;
        gm_set_u8(R(6) + 3208, R(0));
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(0), -1);
        if (!CR_BIT(ctx, 2)) {
            R(5) = 1;
            R(0) = gm_u8(R(3) + 840);
            { uint32_t s_ = R(4) & 63; R(8) = s_ > 31 ? 0 : R(5) << s_; }
            R(6) = rotl32(R(4), 1) & 0xFFFFFFFEu;
            R(0) = R(0) &R(8);
            R(5) = 0x80AD0000u;
            { uint32_t s_ = R(4) & 63; int32_t v_ = (int32_t)R(0); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(0) = res_; }
            R(7) = R(3) + R(6);
            R(0) = rotl32(R(0), 1) & 0x1FEu;
            R(5) = KTH_RO_1CBC;
            R(6) = (uint32_t)gm_s16(R(7) + 3128);
            R(0) = (uint32_t)gm_s16(R(5) + R(0));
            cr_cmp_s(ctx, 0, (int32_t)R(6), (int32_t)R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(3) + 3204);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    R(8) = 0x80AF0000u;
                    { uint32_t ea_ = KTH_DATA_49E4; R(7) = gm_u32(ea_); R(8) = ea_; }
                    R(5) = R(4);
                    gm_set_u32(sp + 8, R(7));
                    R(6) = gm_u32(R(8) + 4);
                    R(4) = sp + 8;
                    R(0) = gm_u32(R(8) + 8);
                    gm_set_u32(sp + 12, R(6));
                    gm_set_u32(sp + 16, R(0));
                    BL(0x80A3E61Cu, hle_fn_3_9B0C0);
                }
                R(3) = 1;
                return;
            }
            R(0) = gm_u8(R(3) + 3202);
            R(3) = D_8042C1A8;
            R(0) = R(0) &R(8);
            { uint32_t s_ = R(4) & 63; int32_t v_ = (int32_t)R(0); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(0) = res_; }
            R(0) = rotl32(R(0), 1) & 0x1FEu;
            R(0) = (uint32_t)gm_s16(R(3) + R(0));
            R(0) = R(6) + R(0);
            gm_set_u16(R(7) + 3128, R(0));
        }
    }
    R(3) = 1;
}

/* 0x80A3E660: dtor (vtable + 0x48) */
static void kth_dtor(GM_CTX) {
    I2_FN(0x80A3E660u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, 0x809A0000u);
        R(5) = 12;
        R(4) = D_809A2EE0;
        R(6) = 8;
        R(3) = R(3) + 3012;
        BL(0x80A3E6A0u, __destroy_arr_802DCA98);
        R(3) = R(29) + 2916;
        R(4) = D_809A2EE0;
        R(5) = 12;
        R(6) = 8;
        BL(0x80A3E6B4u, __destroy_arr_802DCA98);
        R(3) = R(29) + 2308;
        R(4) = -1;
        BL(0x80A3E6C0u, hle___dt__9dBg_ctr_cFv);
        R(4) = 0x809A0000u;
        R(3) = R(29) + 1860;
        R(4) = D_809A3040;
        R(5) = 56;
        R(6) = 8;
        BL(0x80A3E6D8u, __destroy_arr_802DCA98);
        R(4) = 0x80170000u;
        R(3) = R(29) + 1348;
        R(4) = D_80169D20;
        R(5) = 64;
        R(6) = 8;
        BL(0x80A3E6F0u, __destroy_arr_802DCA98);
        R(3) = R(29) + 1316;
        R(4) = -1;
        BL(0x80A3E6FCu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x80A3E708u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80A3E718u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* ================================================================== daEnKanibo_c (knb, linked 0x80A3E740-0x80A4066F) */

/* 0x80A3E740: the profile's build (EN_KANIBO): new daEnKanibo_c, its constructor inlined */
static void knb_build(GM_CTX) {
    I2_FN(0x80A3E740u);
    R(3) = 1632;
    BL(0x80A3E75Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A3E76Cu, hle___ct__5dEn_cFv);
        R(4) = 0x80AF0000u;
        R(3) = R(31) + 1320;
        R(4) = KNB_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80A3E780u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1348, R(0));
        R(3) = R(31) + 1352;
        BL(0x80A3E790u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(31) + 1416;
        BL(0x80A3E798u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, R(31) + 1480);
        R(3) = R(30);
        BL(0x80A3E7A4u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = KNB_DATA_5DC0;
        gm_set_u32(R(30) + 0, R(3));
    }
    R(3) = R(31);
}

/* 0x80A3E7D0: create (vtable + 0x8) */
static void knb_create(GM_CTX) {
    I2_FN(0x80A3E7D0u);
    NV_R(31, KNB_RO_1D78);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(0) = R(0) & 0xFu;
    R(0) = R(0) ^ 0x1u;
    gm_set_u8(R(3) + 840, R(0));
    gm_set_u8(R(3) + 1624, R(0));
    BL(0x80A3E808u, hle_fn_3_9C230);
    R(6) = KNB_RO_1DA0;
    LFS(3, KNB_RO_1E0C);
    LFS(1, KNB_RO_1E14);
    R(4) = R(30);
    LFS(2, KNB_RO_1E10);
    R(3) = R(30) + 328;
    LFS(0, KNB_RO_1E18);
    R(5) = KNB_RO_1DD0;
    LFS(4, KNB_RO_1DB0);
    LFS(5, KNB_RO_1DAC);
    STFS(R(30) + 208, 3);
    STFS(R(30) + 212, 2);
    STFS(R(30) + 216, 3);
    STFS(R(30) + AC_SCALE_X, 1);
    STFS(R(30) + AC_SCALE_Y, 1);
    STFS(R(30) + AC_SCALE_Z, 1);
    STFS(R(30) + 244, 3);
    STFS(R(30) + 248, 0);
    STFS(R(30) + 252, 3);
    STFS(R(30) + 276, 4);
    STFS(R(30) + 284, 5);
    STFS(R(30) + 1576, 2);
    BL(0x80A3E864u, hle_ActivePhysics_InitWithStruct);
    LFS(0, KNB_RO_1E10);
    R(3) = R(30);
    STFS(R(30) + 1540, 0);
    R(4) = 1;
    STFS(R(30) + 1548, 0);
    BL(0x80A3E87Cu, hle_fn_3_9BF90);
    LFS(3, R(30) + 1536);
    R(3) = R(30) + 328;
    LFS(2, R(30) + 1540);
    LFS(1, R(30) + 1544);
    LFS(0, R(30) + 1548);
    STFS(R(30) + 356, 3);
    STFS(R(30) + 360, 2);
    STFS(R(30) + 364, 1);
    STFS(R(30) + 368, 0);
    BL(0x80A3E8A4u, hle_ActivePhysics_AddToList);
    R(3) = 0x80430000u;
    R(4) = R(30);
    R(0) = gm_u8(D_80429D28);
    R(3) = R(30) + 492;
    gm_set_u8(R(30) + 488, R(0));
    R(5) = KNB_RO_1DF4;
    R(7) = KNB_RO_1E00;
    R(6) = 0;
    BL(0x80A3E8C8u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(5) = KNB_RO_1DC0;
    LFS(3, KNB_RO_1DC0);
    LFS(2, KNB_RO_1DC4);
    R(4) = 0x80B10000u;
    LFS(0, KNB_RO_1DCC);
    R(3) = R(30);
    LFS(1, KNB_RO_1DC8);
    R(4) = KNB_BSS_7428;
    STFS(R(30) + 800, 3);
    STFS(R(30) + 804, 2);
    STFS(R(30) + 792, 1);
    STFS(R(30) + 796, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A3E908u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A3E930: execute (vtable + 0x20) */
static void knb_execute(GM_CTX) {
    I2_FN(0x80A3E930u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A3E958u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + 1568);
    R(3) = R(31);
    LFS(0, R(31) + AC_POS_Y);
    R(4) = 0;
    LFS(2, R(31) + 1536);
    FS(3, F(1) - F(0));
    LFS(1, R(31) + 1544);
    LFS(0, R(31) + 1548);
    STFS(R(31) + 1540, 3);
    STFS(R(31) + 356, 2);
    STFS(R(31) + 360, 3);
    STFS(R(31) + 364, 1);
    STFS(R(31) + 368, 0);
    BL(0x80A3E990u, hle_fn_3_9C680);
    R(3) = R(31);
    R(4) = 0;
    BL(0x80A3E99Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(4) = 0x80AD0000u;
    R(3) = 1;
    LFS(0, KNB_RO_1DA0);
    STFS(R(31) + AC_SCALE_X, 0);
    STFS(R(31) + AC_SCALE_Y, 0);
    STFS(R(31) + AC_SCALE_Z, 0);
}

/* 0x80A3E9D0: draw (vtable + 0x2C) */
static void knb_draw(GM_CTX) {
    I2_FN(0x80A3E9D0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x80A3E9F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 1592);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 1416);
        R(3) = R(31) + 1416;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A3EA18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80A3EA30: doDelete (vtable + 0x14) */
static void knb_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80A3EA40: vf5C (vtable + 0x5C) (dEn_c's slot: _vf5C) */
static void knb_vf5C(GM_CTX) {
    hle_fn_3_9BFE0(ctx, base); return;
}

/* 0x80A3EA50: Normal_VsPlHitCheck (vtable + 0xF8) */
static void knb_Normal_VsPlHitCheck(GM_CTX) {
    I2_FN(0x80A3EA50u);
    gptr sp = gm_frame_sp;
    R(6) = 0;
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    BL(0x80A3EA74u, hle_usedForDeterminingStatePress_or_playerCollision);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
        if (!CR_BIT(ctx, 2)) {
            LFS(0, R(30) + AC_SPEED_Y);
            R(6) = 0x80350000u;
            LFS(1, R(30) + AC_SPEED_X);
            R(3) = R(30);
            STFS(sp + 8, 1);
            R(4) = R(31);
            R(5) = sp + 8;
            R(6) = D_80357BB4;
            STFS(sp + 12, 0);
            R(7) = 1;
            BL(0x80A3EAB0u, hle_killWithSpecifiedState__5dEn_cFP13dStageActor_cP7Point2dP12dStateBase_cUi);
        }
    } else {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = R(30);
        R(5) = 0;
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A3EAD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A3EAF0: Normal_VsYoshiHitCheck (vtable + 0xFC) */
static void knb_Normal_VsYoshiHitCheck(GM_CTX) {
    I2_FN(0x80A3EAF0u);
    R(6) = 0;
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    BL(0x80A3EB14u, hle_usedForDeterminingStatePress_or_playerCollision);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = R(31);
        BL(0x80A3EB28u, fn_800A0FB0);
    } else {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = R(30);
        R(5) = 0;
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A3EB48u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A3EB60: vf8C (vtable + 0x8C) (dEn_c's slot: _vf8C) */
static void knb_vf8C(GM_CTX) {
    I2_FN(0x80A3EB60u);
    BL(0x80A3EB70u, _vf8C__5dEn_cFPv_80097D30);
    R(3) = 1;
}

/* 0x80A3EB90: CreateIceActors (vtable + 0x22C) (dEn_c's slot: CreateIceActors) */
static void knb_CreateIceActors(GM_CTX) {
    I2_FN(0x80A3EB90u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80AD0000u;
    R(5) = 1;
    R(6) = KNB_RO_1D78;
    LFS(2, KNB_RO_1E1C);
    R(0) = 0;
    R(4) = sp + 44;
    LFS(0, KNB_RO_1E24);
    LFS(5, R(3) + AC_POS_Z);
    LFS(3, R(3) + AC_POS_X);
    LFS(1, R(3) + AC_POS_Y);
    R(3) = R(3) + 1156;
    STFS(sp + 32, 2);
    FS(4, F(1) - F(0));
    LFS(1, KNB_RO_1E20);
    gm_set_u32(sp + 48, R(0));
    LFS(0, KNB_RO_1E0C);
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
    STFS(sp + 36, 2);
    STFS(sp + 40, 1);
    STFS(sp + 20, 3);
    STFS(sp + 24, 4);
    STFS(sp + 28, 5);
    gm_set_u32(sp + 44, R(0));
    STFS(sp + 48, 3);
    STFS(sp + 52, 4);
    STFS(sp + 56, 5);
    STFS(sp + 8, 2);
    STFS(sp + 12, 2);
    STFS(sp + 16, 1);
    STFS(sp + 60, 2);
    STFS(sp + 64, 2);
    STFS(sp + 68, 1);
    STFS(sp + 72, 0);
    STFS(sp + 76, 0);
    STFS(sp + 80, 0);
    STFS(sp + 84, 0);
    STFS(sp + 88, 0);
    STFS(sp + 92, 0);
    STFS(sp + 96, 0);
    STFS(sp + 100, 0);
    BL(0x80A3EC74u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    R(4) = 0x809B0000u;
    NV_R(31, R(3));
    R(3) = sp + 44;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x80A3EC90u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x80A3ECB0: vf230 (vtable + 0x230) (dEn_c's slot: _vf230) */
static void knb_vf230(GM_CTX) {
    I2_FN(0x80A3ECB0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1592);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u32(R(3) + 1588, R(0));
        R(4) = 1;
        BL(0x80A3ECE0u, hle_fn_3_9C680);
        R(0) = 0;
        gm_set_u32(R(31) + 1592, R(0));
    }
    R(4) = 0x80AD0000u;
    R(3) = R(31);
    LFS(1, KNB_RO_1E14);
    R(4) = 4;
    BL(0x80A3ECFCu, hle_fn_3_9C5A0);
    R(12) = gm_u32(R(31) + 1352);
    R(3) = R(31) + 1352;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A3ED10u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A3ED30: vf234 (vtable + 0x234) (dEn_c's slot: _vf234) */
static void knb_vf234(GM_CTX) {
    R(5) = 0x80AD0000u;
    R(4) = 0;
    LFS(1, KNB_RO_1E14);
    hle_fn_3_9C5A0(ctx, base); return;
}

/* 0x80A3ED40: vf238 (vtable + 0x238) (dEn_c's slot: _vf238) */
static void knb_vf238(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = KNB_BSS_7428;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A3ED60: (by use) no calls */
static void knb_fED60(GM_CTX) {
    int skip_80A3ED9C = 0;
    int skip_80A3EDA4 = 0;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(4) = KNB_RO_1D78;
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 840);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) skip_80A3ED9C = 1;
        if (!skip_80A3ED9C) {
            LFS(0, KNB_RO_1E18);
            STFS(R(3) + 1536, 0);
            skip_80A3EDA4 = 1;
        }
    }
    if (!skip_80A3ED9C && !skip_80A3EDA4) {
        LFS(1, KNB_RO_1E0C);
        LFS(0, KNB_RO_1E10);
        STFS(R(3) + 1536, 1);
        STFS(R(3) + 1544, 0);
        return;
    }
    if (!skip_80A3EDA4) {
        LFS(0, KNB_RO_1E28);
        STFS(R(3) + 1536, 0);
    }
    LFS(0, KNB_RO_1E2C);
    STFS(R(3) + 1544, 0);
}

/* 0x80A3EDB0: (by use) calls fn_80064AF0, PSMTXTrans, applyRotationY, PSMTXConcat, applyRotationX, applyRotationZ .. */
static void knb_fEDB0(GM_CTX) {
    I2_FN(0x80A3EDB0u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 32;
    NV_R(30, R(3));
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
    BL(0x80A3EE08u, hle_fn_80064AF0);
    LFS(3, sp + 48);
    R(3) = R(30) + 124;
    LFS(2, sp + 44);
    LFS(1, sp + 40);
    BL(0x80A3EE1Cu, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 34);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 28, R(0));
    R(4) = sp + 28;
    BL(0x80A3EE30u, hle_applyRotationY__4mMtxFPs);
    NV_R(31, 0x80AD0000u);
    LFS(2, R(30) + 1576);
    LFS(1, KNB_RO_1E0C);
    R(3) = sp + 104;
    FU(3) = FU(1);
    BL(0x80A3EE48u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 104;
    R(5) = R(3);
    BL(0x80A3EE58u, PSMTXConcat_801C0540);
    R(0) = gm_u16(sp + 32);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 24, R(0));
    R(4) = sp + 24;
    BL(0x80A3EE6Cu, hle_applyRotationX__4mMtxFPs);
    LFS(0, R(30) + 1576);
    R(3) = sp + 56;
    LFS(1, KNB_RO_1E0C);
    FU(2) = FU(0) ^ 0x8000000000000000ull;
    FU(3) = FU(1);
    BL(0x80A3EE84u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 56;
    R(5) = R(3);
    BL(0x80A3EE94u, PSMTXConcat_801C0540);
    R(0) = gm_u16(sp + 36);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 20, R(0));
    R(4) = sp + 20;
    BL(0x80A3EEA8u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1352;
    R(4) = R(30) + 124;
    BL(0x80A3EEB4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1352;
    R(4) = R(30) + 220;
    BL(0x80A3EEC0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1352;
    R(4) = 0;
    BL(0x80A3EECCu, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(30) + 1352;
    BL(0x80A3EED4u, hle_fn_80168400);
    R(3) = R(30) + 1352;
    R(5) = sp + 152;
    R(4) = 4;
    BL(0x80A3EEE4u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(2, sp + 196);
    R(3) = R(30) + 1352;
    LFS(1, sp + 180);
    R(5) = sp + 152;
    LFS(0, sp + 164);
    R(4) = 2;
    STFS(R(30) + 1552, 0);
    STFS(R(30) + 1556, 1);
    STFS(R(30) + 1560, 2);
    BL(0x80A3EF0Cu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(0) = gm_u32(R(30) + 1592);
    LFS(2, sp + 196);
    LFS(1, sp + 180);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    LFS(0, sp + 164);
    STFS(R(30) + 1564, 0);
    STFS(R(30) + 1568, 1);
    STFS(R(30) + 1572, 2);
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(30) + 1552);
        R(3) = sp + 40;
        STFS(sp + 40, 0);
        R(4) = sp + 32;
        R(5) = 1;
        LFS(0, R(30) + 1556);
        STFS(sp + 44, 0);
        LFS(0, R(30) + 1560);
        STFS(sp + 48, 0);
        R(0) = (uint32_t)gm_s16(R(30) + AC_ANGLE_X);
        gm_set_u16(sp + 32, R(0));
        R(0) = (uint32_t)gm_s16(R(30) + AC_ANGLE_Y);
        gm_set_u16(sp + 34, R(0));
        R(0) = (uint32_t)gm_s16(R(30) + AC_ANGLE_Z);
        gm_set_u16(sp + 36, R(0));
        BL(0x80A3EF70u, hle_fn_80064AF0);
        LFS(3, sp + 48);
        R(3) = R(30) + 124;
        LFS(2, sp + 44);
        LFS(1, sp + 40);
        BL(0x80A3EF84u, PSMTXTrans_801C0BD0);
        R(0) = gm_u16(sp + 34);
        R(3) = R(30) + 124;
        gm_set_u16(sp + 16, R(0));
        R(4) = sp + 16;
        BL(0x80A3EF98u, hle_applyRotationY__4mMtxFPs);
        R(0) = gm_u16(sp + 32);
        R(3) = R(30) + 124;
        gm_set_u16(sp + 12, R(0));
        R(4) = sp + 12;
        BL(0x80A3EFACu, hle_applyRotationX__4mMtxFPs);
        R(0) = gm_u16(sp + 36);
        R(3) = R(30) + 124;
        gm_set_u16(sp + 8, R(0));
        R(4) = sp + 8;
        BL(0x80A3EFC0u, hle_applyRotationZ__4mMtxFPs);
        R(3) = R(30) + 1416;
        R(4) = R(30) + 124;
        BL(0x80A3EFCCu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(30) + 1416;
        R(4) = R(30) + 220;
        BL(0x80A3EFD8u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        R(3) = R(30) + 1416;
        R(4) = 0;
        BL(0x80A3EFE4u, hle_calcWorld__Q23m3d5mdl_cFb);
    }
}

/* 0x80A3F000: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. */
static void knb_fF000(GM_CTX) {
    I2_FN(0x80A3F000u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, KNB_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1320;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80A3F040u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = KNB_DATA_4C94;
    R(3) = gm_u32(D_8042A038);
    R(4) = KNB_DATA_4CA8;
    R(3) = R(3) + 4;
    BL(0x80A3F058u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1348, R(3));
    R(3) = R(29) + 1348;
    R(4) = KNB_DATA_4CA8;
    BL(0x80A3F068u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    NV_R(30, R(3));
    R(3) = R(29) + 1352;
    R(4) = sp + 20;
    R(5) = R(29) + 1320;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A3F08Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1352;
    BL(0x80A3F094u, hle_sub_80064BD0);
    R(3) = R(29) + 1348;
    R(4) = KNB_DATA_4CB0;
    BL(0x80A3F0A0u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    R(3) = R(29) + 1416;
    R(4) = sp + 16;
    R(5) = R(29) + 1320;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A3F0C0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1416;
    BL(0x80A3F0C8u, hle_sub_80064BD0);
    R(0) = gm_u8(R(29) + 840);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(29) + 1348;
        R(4) = KNB_DATA_4CBC;
        BL(0x80A3F0E0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        NV_R(31, R(3));
    } else {
        R(3) = R(29) + 1348;
        R(4) = KNB_DATA_4CC4;
        BL(0x80A3F0F4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        NV_R(31, R(3));
    }
    gm_set_u32(sp + 8, R(31));
    R(3) = R(29) + 1480;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(30));
    R(6) = R(29) + 1320;
    R(7) = 0;
    BL(0x80A3F118u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 24, R(31));
    R(3) = R(29) + 1480;
    R(4) = R(29) + 1352;
    R(5) = sp + 24;
    R(6) = 0;
    BL(0x80A3F130u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80AD0000u;
    R(3) = R(29) + 1352;
    LFS(1, KNB_RO_1E14);
    R(4) = R(29) + 1480;
    BL(0x80A3F144u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(29) + 1320;
    BL(0x80A3F14Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A3F170: (by use) calls create */
static void knb_fF170(GM_CTX) {
    I2_FN(0x80A3F170u);
    gptr sp = gm_frame_sp;
    R(7) = 0x80AD0000u;
    R(6) = 0x80AD0000u;
    R(0) = rotl32(R(5), 4) & 0xFFFFFFF0u;
    LFS(1, KNB_RO_1E30);
    R(4) = 0x80430000u;
    LFS(2, R(3) + 1560);
    R(9) = R(3);
    LFS(3, R(3) + 1556);
    R(5) = sp + 8;
    LFS(0, R(3) + 1552);
    R(7) = 0;
    STFS(sp + 8, 0);
    LFS(0, KNB_RO_1E34);
    R(6) = 0;
    STFS(sp + 12, 3);
    FS(0, F(3) - F(0));
    STFS(sp + 16, 2);
    LFS(2, R(3) + AC_POS_Z);
    FS(1, F(2) - F(1));
    STFS(sp + 12, 0);
    STFS(sp + 16, 1);
    R(8) = gm_u8(R(3) + 911);
    R(3) = 287;
    gm_set_u8(D_80429D28, R(8));
    R(4) = gm_u8(R(9) + 840);
    R(4) = R(4) | R(0);
    BL(0x80A3F1E8u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
}

/* 0x80A3F200: (by use) calls CalculateDistanceFromActorsNextPosToFurthestPlayer */
static void knb_fF200(GM_CTX) {
    I2_FN(0x80A3F200u);
    gptr sp = gm_frame_sp;
    int skip_80A3F348 = 0;
    NV_R(31, KNB_RO_1D78);
    NV_R(30, R(4));
    R(4) = sp + 8;
    NV_R(29, R(3));
    BL(0x80A3F230u, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        LFS(3, R(3) + AC_POS_Z);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        LFS(4, R(3) + AC_POS_Y);
        LFS(5, R(3) + AC_POS_X);
        LFS(2, R(29) + AC_POS_Z);
        LFS(1, R(29) + AC_POS_Y);
        FS(6, F(3) - F(2));
        LFS(0, R(29) + AC_POS_X);
        FS(7, F(4) - F(1));
        LFS(1, R(29) + 216);
        FS(8, F(5) - F(0));
        LFS(0, R(29) + 212);
        LFS(2, R(29) + 208);
        STFS(sp + 64, 5);
        LFS(5, KNB_RO_1E38);
        STFS(sp + 68, 4);
        STFS(sp + 72, 3);
        STFS(sp + 52, 2);
        STFS(sp + 20, 0);
        STFS(sp + 36, 1);
        STFS(sp + 40, 8);
        STFS(sp + 44, 7);
        STFS(sp + 48, 6);
        if (!CR_BIT(ctx, 2)) {
            LFS(0, KNB_RO_1E3C);
            FS(5, F(5) - F(0));
        }
        LFS(1, sp + 44);
        LFS(0, KNB_RO_1E40);
        FU(1) = FU(1) & ~0x8000000000000000ull;
        F(1) = frsp(F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
        } else {
            R(0) = gm_u8(R(29) + 840);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                LFS(1, sp + 40);
                LFS(0, KNB_RO_1E0C);
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    R(3) = 1;
                    return;
                }
                cr_fcmp(ctx, 0, F(1), F(0));
                if (!CR_BIT(ctx, 0)) skip_80A3F348 = 1;
                if (!skip_80A3F348) {
                    FU(0) = FU(1) & ~0x8000000000000000ull;
                    F(0) = frsp(F(0));
                    cr_fcmp(ctx, 0, F(0), F(5));
                    if (!CR_BIT(ctx, 0)) skip_80A3F348 = 1;
                    if (!skip_80A3F348) {
                        R(3) = 1;
                        return;
                    }
                }
            }
            if (!skip_80A3F348) {
                LFS(1, sp + 40);
                LFS(0, KNB_RO_1E0C);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 0)) {
                    R(3) = 1;
                    return;
                }
                if (CR_BIT(ctx, 1)) {
                    FU(0) = FU(1) & ~0x8000000000000000ull;
                    F(0) = frsp(F(0));
                    cr_fcmp(ctx, 0, F(0), F(5));
                    if (CR_BIT(ctx, 0)) {
                        R(3) = 1;
                        return;
                    }
                }
            }
            R(3) = 0;
        }
    }
}

/* 0x80A3F370: (by use) calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf */
static void knb_fF370(GM_CTX) {
    I2_FN(0x80A3F370u);
    gptr sp = gm_frame_sp;
    FU(31) = FU(1);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 840);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(5) = 0x80AF0000u;
        NV_R(31, rotl32(R(4), 2) & 0xFFFFFFFCu);
        R(5) = KNB_DATA_4D00;
        R(3) = R(3) + 1348;
        R(4) = gm_u32(R(5) + R(31));
        BL(0x80A3F3C0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    } else {
        R(5) = 0x80AF0000u;
        NV_R(31, rotl32(R(4), 2) & 0xFFFFFFFCu);
        R(5) = KNB_DATA_4D48;
        R(3) = R(3) + 1348;
        R(4) = gm_u32(R(5) + R(31));
        BL(0x80A3F3DCu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    }
    R(4) = 0x80AD0000u;
    gm_set_u32(sp + 8, R(3));
    R(4) = KNB_RO_1E44;
    R(3) = R(29) + 1480;
    R(6) = gm_u32(R(4) + R(31));
    R(4) = R(29) + 1352;
    R(5) = sp + 8;
    BL(0x80A3F3FCu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FU(1) = FU(31);
    R(3) = R(29) + 1352;
    R(4) = R(29) + 1480;
    BL(0x80A3F40Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80AD0000u;
    R(3) = R(29) + 1480;
    LFS(1, KNB_RO_1E14);
    BL(0x80A3F41Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    gm_set_u32(R(29) + 1596, R(30));
}

/* 0x80A3F450: (by use) 1 call to the row's own */
static void knb_fF450(GM_CTX) {
    I2_FN(0x80A3F450u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1588);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(5) = R(4);
        R(4) = R(3) + 1552;
        BL(0x80A3F47Cu, hle_fn_3_9C3A0);
        R(0) = 0;
        gm_set_u32(R(31) + 1588, R(0));
    }
}

/* 0x80A3F4A0: (by use) calls getUnitType, getUnitKind */
static void knb_fF4A0(GM_CTX) {
    I2_FN(0x80A3F4A0u);
    FU(30) = FU(1);
    R(3) = 0;
    FU(31) = FU(2);
    BL(0x80A3F4C4u, hle_getUnitType__5dBc_cFffUc);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        FU(1) = FU(30);
        R(3) = 0;
        FU(2) = FU(31);
        BL(0x80A3F4DCu, hle_getUnitKind__5dBc_cFffUc);
        R(3) = R(3) & 0xFFu;
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(3) = rotl32(R(0), 1) & 0x1u;
    } else {
        R(3) = 1;
    }
}

/* 0x80A3F510: initializeState_Wait (daEnKanibo_c::StateID_Wait) */
static void knb_initializeState_Wait(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, KNB_RO_1E0C);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x80A3F530: finalizeState_Wait (daEnKanibo_c::StateID_Wait) */
static void knb_finalizeState_Wait(GM_CTX) {
}

/* 0x80A3F540: executeState_Wait (daEnKanibo_c::StateID_Wait) */
static void knb_executeState_Wait(GM_CTX) {
    I2_FN(0x80A3F540u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x80A3F568u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A3F570u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A3F578u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x80A3F580u, hle_SomeStrangeModification);
    R(0) = gm_u32(R(31) + 1596);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31) + 1480;
        BL(0x80A3F594u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80AD0000u;
            R(3) = R(31);
            LFS(1, KNB_RO_1E14);
            R(4) = 0;
            BL(0x80A3F5B0u, hle_fn_3_9C5A0);
        }
    }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80A3F5BCu, hle_fn_3_9C430);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(31) + 1620);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(3) - 1;
            gm_set_u32(R(31) + 1620, R(0));
        }
        R(0) = gm_u32(R(31) + 1620);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(5) = 0x80AD0000u;
            R(4) = 0x80B10000u;
            R(5) = KNB_RO_1DA0;
            R(3) = R(31);
            LFS(0, KNB_RO_1DBC);
            R(4) = KNB_BSS_7468;
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
            R(0) = gm_u32(sp + 12);
            gm_set_u32(R(31) + 1620, R(0));
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A3F61Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = 0x80AD0000u;
            R(3) = R(31);
            LFS(1, KNB_RO_1E14);
            R(4) = 1;
            BL(0x80A3F630u, hle_fn_3_9C5A0);
        }
    } else {
        R(0) = 0;
        gm_set_u32(R(31) + 1620, R(0));
    }
}

/* 0x80A3F650: initializeState_RockUp (daEnKanibo_c::StateID_RockUp) */
static void knb_initializeState_RockUp(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 1592, R(0));
    R(4) = 0;
    gm_set_u32(R(3) + 1588, R(0));
    hle_fn_3_9BF90(ctx, base); return;
}

/* 0x80A3F670: finalizeState_RockUp (daEnKanibo_c::StateID_RockUp) */
static void knb_finalizeState_RockUp(GM_CTX) {
}

/* 0x80A3F680: executeState_RockUp (daEnKanibo_c::StateID_RockUp) */
static void knb_executeState_RockUp(GM_CTX) {
    I2_FN(0x80A3F680u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x80A3F6A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A3F6B0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A3F6B8u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x80A3F6C0u, hle_SomeStrangeModification);
    R(0) = gm_u32(R(31) + 1592);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31) + 1480;
        BL(0x80A3F6D4u, hle_getCurrentFrame__Q23m3d6banm_cFv);
        R(3) = 0x80AD0000u;
        LFS(0, KNB_RO_1E5C);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            R(0) = 1;
            gm_set_u32(R(31) + 1592, R(0));
        }
    }
    R(0) = gm_u32(R(31) + 1592);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31) + 1480;
        BL(0x80A3F704u, hle_getCurrentFrame__Q23m3d6banm_cFv);
        R(3) = 0x80AD0000u;
        LFS(0, KNB_RO_1E60);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            R(0) = 1;
            gm_set_u32(R(31) + 1588, R(0));
            R(4) = 0x80B10000u;
            R(3) = R(31);
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = KNB_BSS_74A8;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A3F73Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A3F750: initializeState_Jump (daEnKanibo_c::StateID_Jump) */
static void knb_initializeState_Jump(GM_CTX) {
    R(4) = gm_u8(R(3) + 840);
    R(6) = KNB_RO_1D78;
    R(0) = 0;
    R(5) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    LFS(3, KNB_RO_1E0C);
    R(4) = KNB_RO_1E68;
    LFS(2, R(3) + AC_POS_X);
    LFS(0, R(4) + R(5));
    R(4) = KNB_RO_1DA0;
    LFS(1, KNB_RO_1DA4);
    FS(2, F(2) + F(0));
    LFS(4, KNB_RO_1DB0);
    LFS(0, R(3) + AC_POS_Y);
    STFS(R(3) + AC_SPEED_X, 3);
    STFS(R(3) + AC_SPEED_Z, 3);
    STFS(R(3) + 1580, 2);
    STFS(R(3) + AC_SPEED_Y, 1);
    STFS(R(3) + 276, 4);
    STFS(R(3) + 1584, 0);
    gm_set_u32(R(3) + 1608, R(0));
    gm_set_u8(R(3) + 1117, R(0));
}

/* 0x80A3F7B0: finalizeState_Jump (daEnKanibo_c::StateID_Jump) */
static void knb_finalizeState_Jump(GM_CTX) {
}

/* 0x80A3F7C0: executeState_Jump (daEnKanibo_c::StateID_Jump) */
static void knb_executeState_Jump(GM_CTX) {
    I2_FN(0x80A3F7C0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x80A3F7ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 1608);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 1;
        R(0) = 0;
        gm_set_u32(R(30) + 1608, R(3));
        R(5) = 0x80430000u;
        R(3) = sp + 8;
        R(4) = R(30) + 172;
        gm_set_u32(R(30) + 1592, R(0));
        NV_R(31, gm_u32(D_80429D5C));
        BL(0x80A3F81Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 535;
        R(6) = 0;
        BL(0x80A3F830u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
        R(3) = R(30);
        R(4) = 1;
        BL(0x80A3F83Cu, hle_fn_3_9BF90);
    }
    R(3) = R(30);
    BL(0x80A3F844u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80A3F84Cu, hle_doSpriteMovement);
    R(3) = R(30);
    BL(0x80A3F854u, hle_SomeStrangeModification);
    R(3) = 0x80AD0000u;
    LFS(1, R(30) + 1584);
    LFS(2, KNB_RO_1E58);
    LFS(0, R(30) + AC_POS_Y);
    FS(1, F(2) + F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = 0x80B10000u;
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = KNB_BSS_74E8;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A3F890u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A3F8B0: initializeState_BackMove (daEnKanibo_c::StateID_BackMove) */
static void knb_initializeState_BackMove(GM_CTX) {
    I2_FN(0x80A3F8B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, KNB_RO_1D78);
    NV_R(30, R(3));
    LFS(1, KNB_RO_1E70);
    LFS(0, R(3) + 1584);
    R(0) = gm_u8(R(3) + 840);
    FS(0, F(1) + F(0));
    LFS(2, R(3) + AC_POS_Z);
    LFS(3, R(3) + AC_POS_X);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(sp + 8, 3);
    STFS(sp + 16, 2);
    STFS(sp + 12, 0);
    if (CR_BIT(ctx, 2)) {
        LFS(0, KNB_RO_1E58);
        FS(0, F(3) - F(0));
        STFS(sp + 8, 0);
    } else {
        LFS(0, KNB_RO_1E58);
        FS(0, F(3) + F(0));
        STFS(sp + 8, 0);
    }
    LFS(1, sp + 8);
    R(3) = R(30);
    LFS(2, sp + 12);
    BL(0x80A3F928u, hle_fn_3_9C6D0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(30) + 840);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = KNB_RO_1DA0;
            LFS(0, KNB_RO_1DA8);
            FU(0) = FU(0) ^ 0x8000000000000000ull;
            STFS(R(30) + AC_SPEED_X, 0);
        } else {
            R(3) = KNB_RO_1DA0;
            LFS(0, KNB_RO_1DA8);
            STFS(R(30) + AC_SPEED_X, 0);
        }
        R(3) = KNB_RO_1DA0;
        LFS(0, KNB_RO_1DAC);
        STFS(R(30) + 284, 0);
    } else {
        LFS(0, KNB_RO_1E0C);
        STFS(R(30) + AC_SPEED_X, 0);
        STFS(R(30) + 284, 0);
    }
    R(3) = KNB_RO_1DA0;
    R(0) = 0;
    LFS(1, KNB_RO_1DB4);
    LFS(0, KNB_RO_1E18);
    gm_set_u32(R(30) + 1612, R(0));
    STFS(R(30) + 276, 1);
    STFS(R(30) + 248, 0);
    gm_set_u8(R(30) + 1117, R(0));
}

/* 0x80A3F9B0: finalizeState_BackMove (daEnKanibo_c::StateID_BackMove) */
static void knb_finalizeState_BackMove(GM_CTX) {
}

/* 0x80A3F9C0: executeState_BackMove (daEnKanibo_c::StateID_BackMove) */
static void knb_executeState_BackMove(GM_CTX) {
    I2_FN(0x80A3F9C0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x80A3F9E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A3F9F0u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x80A3F9F8u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A3FA00u, hle_doSpriteMovement);
    R(0) = gm_u8(R(31) + 840);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(31) + AC_POS_X);
        LFS(0, R(31) + 1580);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            STFS(R(31) + AC_POS_X, 0);
        }
    } else {
        LFS(1, R(31) + AC_POS_X);
        LFS(0, R(31) + 1580);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            STFS(R(31) + AC_POS_X, 0);
        }
    }
    R(3) = R(31);
    BL(0x80A3FA48u, hle_SomeStrangeModification);
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        R(5) = 0x80AD0000u;
        LFS(0, KNB_RO_1E0C);
        R(3) = R(31);
        STFS(R(31) + AC_SPEED_X, 0);
        R(4) = 2;
        LFS(1, KNB_RO_1E14);
        BL(0x80A3FA70u, hle_fn_3_9C5A0);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B10000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = KNB_BSS_7428;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A3FA8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 0x80AD0000u;
    LFS(2, R(31) + 1584);
    LFS(1, KNB_RO_1E14);
    LFS(0, R(31) + AC_POS_Y);
    FS(2, F(2) - F(1));
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 1)) {
        R(0) = gm_u32(R(31) + 1596);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x80A3FAC0u, hle_fn_3_9C5A0);
        }
    }
    R(4) = 0x80AD0000u;
    R(3) = R(31);
    LFS(1, KNB_RO_1E14);
    R(4) = R(31) + 172;
    BL(0x80A3FAD4u, hle_DoStuffAndMarkDead);
}

/* 0x80A3FAF0: initializeState_DieFumi (vtable + 0x16C) */
static void knb_initializeState_DieFumi(GM_CTX) {
    I2_FN(0x80A3FAF0u);
    R(5) = 0x80AD0000u;
    R(4) = 3;
    LFS(1, KNB_RO_1E14);
    NV_R(29, R(3));
    NV_R(31, gm_u8(R(3) + 840));
    R(0) = gm_u8(R(3) + 1624);
    gm_set_u8(R(3) + 840, R(0));
    BL(0x80A3FB28u, hle_fn_3_9C5A0);
    R(3) = 0x80430000u;
    R(0) = rotl32(R(31), 1) & 0x1FEu;
    R(3) = D_8042C1A4;
    NV_R(30, (uint32_t)gm_s16(R(29) + AC_ANGLE_Y));
    R(0) = (uint32_t)gm_s16(R(3) + R(0));
    R(3) = R(29);
    gm_set_u8(R(29) + 840, R(31));
    gm_set_u16(R(29) + AC_ANGLE_Y, R(0));
    BL(0x80A3FB4Cu, dieFumi_Begin__5dEn_cFv_800A1470);
    R(0) = gm_u32(R(29) + 1592);
    gm_set_u16(R(29) + AC_ANGLE_Y, R(30));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u32(R(29) + 1588, R(0));
        R(3) = R(29);
        R(4) = 1;
        BL(0x80A3FB70u, hle_fn_3_9C680);
        R(0) = 0;
        gm_set_u32(R(29) + 1592, R(0));
    }
}

/* 0x80A3FBA0: finalizeState_DieFumi (vtable + 0x174) */
static void knb_finalizeState_DieFumi(GM_CTX) {
    hle_fn_800A15F0(ctx, base); return;
}

/* 0x80A3FBB0: executeState_DieFumi (vtable + 0x170) */
static void knb_executeState_DieFumi(GM_CTX) {
    I2_FN(0x80A3FBB0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x80A3FBD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A3FBE0u, dieFumi_Execute__5dEn_cFv_800A1600);
}

/* 0x80A3FC00: initializeState_DieFall (vtable + 0x178) */
static void knb_initializeState_DieFall(GM_CTX) {
    I2_FN(0x80A3FC00u);
    R(5) = 0x80AD0000u;
    R(4) = 3;
    LFS(1, KNB_RO_1E14);
    NV_R(29, R(3));
    NV_R(31, gm_u8(R(3) + 840));
    R(0) = gm_u8(R(3) + 1624);
    gm_set_u8(R(3) + 840, R(0));
    BL(0x80A3FC38u, hle_fn_3_9C5A0);
    R(3) = 0x80430000u;
    R(0) = rotl32(R(31), 1) & 0x1FEu;
    R(3) = D_8042C1A4;
    NV_R(30, (uint32_t)gm_s16(R(29) + AC_ANGLE_Y));
    R(0) = (uint32_t)gm_s16(R(3) + R(0));
    R(3) = R(29);
    gm_set_u8(R(29) + 840, R(31));
    gm_set_u16(R(29) + AC_ANGLE_Y, R(0));
    BL(0x80A3FC5Cu, hle_dieFall_Begin__5dEn_cFv);
    R(0) = gm_u32(R(29) + 1592);
    gm_set_u16(R(29) + AC_ANGLE_Y, R(30));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u32(R(29) + 1588, R(0));
        R(3) = R(29);
        R(4) = 1;
        BL(0x80A3FC80u, hle_fn_3_9C680);
        R(0) = 0;
        gm_set_u32(R(29) + 1592, R(0));
    }
}

/* 0x80A3FCB0: finalizeState_DieFall (vtable + 0x180) */
static void knb_finalizeState_DieFall(GM_CTX) {
    hle_dieFumi_End__5dEn_cFv(ctx, base); return;
}

/* 0x80A3FCC0: executeState_DieFall (vtable + 0x17C) */
static void knb_executeState_DieFall(GM_CTX) {
    I2_FN(0x80A3FCC0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x80A3FCE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A3FCF0u, dieFall_Execute__5dEn_cFv_800A1830);
}

/* 0x80A3FD10: vf254 (vtable + 0x254) (dEn_c's slot: _vf254) */
static void knb_vf254(GM_CTX) {
    R(3) = R(4);
    LFS(2, R(4) + 268);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = 0x80AD0000u;
    LFS(1, KNB_RO_1E74);
    R(4) = 1;
    R(12) = gm_u32(R(12) + 1020);
    R(5) = 0;
    R(6) = 0;
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A3FD40: dtor (vtable + 0x48) */
static void knb_dtor(GM_CTX) {
    I2_FN(0x80A3FD40u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x5C8u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A3FD74u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1416;
        R(4) = -1;
        BL(0x80A3FD80u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1352;
        R(4) = -1;
        BL(0x80A3FD8Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1320;
        R(4) = -1;
        BL(0x80A3FD98u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80A3FDA4u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A3FDB4u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80A3FDD0: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, kanibo_static_init_3fdd0: static initialiser of daEnKanibo_c: its state objects Wait 0x80B17428, RockUp 0x80B17468, Jump 0x80B174A8, BackMove 0x80B174E8, and the virtual states DieFumi 0x80B17524 and DieFall 0x80B17564 on dEn_c's, each named (0x80AF50D0..) and registered for destruction) */
static void knb_staticInit(GM_CTX) {
    I2_FN(0x80A3FDD0u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80AF0000u);
    NV_R(28, 0x80B10000u);
    NV_R(29, KNB_PROFILE);
    R(3) = KNB_PTMF;
    NV_R(26, gm_u32(KNB_PTMF));
    R(6) = KNB_PTMF + 12;
    R(5) = KNB_PTMF + 24;
    R(12) = gm_u32(KNB_PTMF + 4);
    NV_R(28, KNB_BSS_7418);
    R(11) = gm_u32(KNB_PTMF + 8);
    R(4) = KNB_STR_WAIT;
    R(10) = gm_u32(KNB_PTMF + 12);
    R(3) = KNB_BSS_7428;
    R(9) = gm_u32(KNB_PTMF + 16);
    R(8) = gm_u32(KNB_PTMF + 20);
    R(7) = gm_u32(KNB_PTMF + 24);
    R(6) = gm_u32(KNB_PTMF + 28);
    R(0) = gm_u32(KNB_PTMF + 32);
    gm_set_u32(sp + 188, R(26));
    gm_set_u32(sp + 192, R(12));
    gm_set_u32(sp + 196, R(11));
    gm_set_u32(sp + 200, R(10));
    gm_set_u32(sp + 204, R(9));
    gm_set_u32(sp + 208, R(8));
    gm_set_u32(sp + 212, R(7));
    gm_set_u32(sp + 216, R(6));
    gm_set_u32(sp + 220, R(0));
    BL(0x80A3FE54u, hle___ct__12dStateBase_cFPCc);
    NV_R(31, 0x80AF0000u);
    R(3) = KNB_BSS_7428;
    NV_R(26, gm_u32(sp + 212));
    NV_R(31, KNB_DATA_51BC);
    R(12) = gm_u32(sp + 216);
    NV_R(30, 0x80A40000u);
    R(11) = gm_u32(sp + 220);
    R(4) = D_80A402B0;
    R(10) = gm_u32(sp + 200);
    R(5) = KNB_BSS_7418;
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(KNB_BSS_7428, R(31));
    gm_set_u32(KNB_BSS_7434, R(26));
    gm_set_u32(KNB_BSS_7438, R(12));
    gm_set_u32(KNB_BSS_743C, R(11));
    gm_set_u32(KNB_BSS_7440, R(10));
    gm_set_u32(KNB_BSS_7444, R(9));
    gm_set_u32(KNB_BSS_7448, R(8));
    gm_set_u32(KNB_BSS_744C, R(7));
    gm_set_u32(KNB_BSS_7450, R(6));
    gm_set_u32(KNB_BSS_7454, R(0));
    BL(0x80A3FEBCu, __register_global_object_809A2E40);
    R(3) = KNB_PTMF + 36;
    R(6) = KNB_PTMF + 48;
    R(5) = KNB_PTMF + 60;
    NV_R(26, gm_u32(KNB_PTMF + 36));
    R(12) = gm_u32(KNB_PTMF + 40);
    R(4) = KNB_STR_ROCKUP;
    R(11) = gm_u32(KNB_PTMF + 44);
    R(3) = KNB_BSS_7468;
    R(10) = gm_u32(KNB_PTMF + 48);
    R(9) = gm_u32(KNB_PTMF + 52);
    R(8) = gm_u32(KNB_PTMF + 56);
    R(7) = gm_u32(KNB_PTMF + 60);
    R(6) = gm_u32(KNB_PTMF + 64);
    R(0) = gm_u32(KNB_PTMF + 68);
    gm_set_u32(sp + 152, R(26));
    gm_set_u32(sp + 156, R(12));
    gm_set_u32(sp + 160, R(11));
    gm_set_u32(sp + 164, R(10));
    gm_set_u32(sp + 168, R(9));
    gm_set_u32(sp + 172, R(8));
    gm_set_u32(sp + 176, R(7));
    gm_set_u32(sp + 180, R(6));
    gm_set_u32(sp + 184, R(0));
    BL(0x80A3FF1Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = KNB_BSS_7468;
    NV_R(26, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = D_80A402B0;
    R(11) = gm_u32(sp + 184);
    R(5) = KNB_BSS_7458;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(KNB_BSS_7468, R(31));
    gm_set_u32(KNB_BSS_7474, R(26));
    gm_set_u32(KNB_BSS_7478, R(12));
    gm_set_u32(KNB_BSS_747C, R(11));
    gm_set_u32(KNB_BSS_7480, R(10));
    gm_set_u32(KNB_BSS_7484, R(9));
    gm_set_u32(KNB_BSS_7488, R(8));
    gm_set_u32(KNB_BSS_748C, R(7));
    gm_set_u32(KNB_BSS_7490, R(6));
    gm_set_u32(KNB_BSS_7494, R(0));
    BL(0x80A3FF78u, __register_global_object_809A2E40);
    R(3) = KNB_PTMF + 72;
    R(6) = KNB_PTMF + 84;
    R(5) = KNB_PTMF + 96;
    NV_R(26, gm_u32(KNB_PTMF + 72));
    R(12) = gm_u32(KNB_PTMF + 76);
    R(4) = KNB_STR_JUMP;
    R(11) = gm_u32(KNB_PTMF + 80);
    R(3) = KNB_BSS_74A8;
    R(10) = gm_u32(KNB_PTMF + 84);
    R(9) = gm_u32(KNB_PTMF + 88);
    R(8) = gm_u32(KNB_PTMF + 92);
    R(7) = gm_u32(KNB_PTMF + 96);
    R(6) = gm_u32(KNB_PTMF + 100);
    R(0) = gm_u32(KNB_PTMF + 104);
    gm_set_u32(sp + 116, R(26));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80A3FFD8u, hle___ct__12dStateBase_cFPCc);
    R(3) = KNB_BSS_74A8;
    NV_R(26, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = D_80A402B0;
    R(11) = gm_u32(sp + 148);
    R(5) = KNB_BSS_7498;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(KNB_BSS_74A8, R(31));
    gm_set_u32(KNB_BSS_74B4, R(26));
    gm_set_u32(KNB_BSS_74B8, R(12));
    gm_set_u32(KNB_BSS_74BC, R(11));
    gm_set_u32(KNB_BSS_74C0, R(10));
    gm_set_u32(KNB_BSS_74C4, R(9));
    gm_set_u32(KNB_BSS_74C8, R(8));
    gm_set_u32(KNB_BSS_74CC, R(7));
    gm_set_u32(KNB_BSS_74D0, R(6));
    gm_set_u32(KNB_BSS_74D4, R(0));
    BL(0x80A40034u, __register_global_object_809A2E40);
    R(3) = KNB_PTMF + 108;
    R(6) = KNB_PTMF + 120;
    R(5) = KNB_PTMF + 132;
    NV_R(26, gm_u32(KNB_PTMF + 108));
    R(12) = gm_u32(KNB_PTMF + 112);
    R(4) = KNB_STR_BACKMOVE;
    R(11) = gm_u32(KNB_PTMF + 116);
    R(3) = KNB_BSS_74E8;
    R(10) = gm_u32(KNB_PTMF + 120);
    R(9) = gm_u32(KNB_PTMF + 124);
    R(8) = gm_u32(KNB_PTMF + 128);
    R(7) = gm_u32(KNB_PTMF + 132);
    R(6) = gm_u32(KNB_PTMF + 136);
    R(0) = gm_u32(KNB_PTMF + 140);
    gm_set_u32(sp + 80, R(26));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A40094u, hle___ct__12dStateBase_cFPCc);
    R(3) = KNB_BSS_74E8;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = D_80A402B0;
    R(11) = gm_u32(sp + 112);
    R(5) = KNB_BSS_74D8;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(KNB_BSS_74E8, R(31));
    gm_set_u32(KNB_BSS_74F4, R(26));
    gm_set_u32(KNB_BSS_74F8, R(12));
    gm_set_u32(KNB_BSS_74FC, R(11));
    gm_set_u32(KNB_BSS_7500, R(10));
    gm_set_u32(KNB_BSS_7504, R(9));
    gm_set_u32(KNB_BSS_7508, R(8));
    gm_set_u32(KNB_BSS_750C, R(7));
    gm_set_u32(KNB_BSS_7510, R(6));
    gm_set_u32(KNB_BSS_7514, R(0));
    BL(0x80A400F0u, __register_global_object_809A2E40);
    R(5) = KNB_DATA_5088;
    R(4) = KNB_DATA_5094;
    R(3) = KNB_DATA_50A0;
    R(11) = gm_u32(KNB_DATA_5088);
    R(10) = gm_u32(KNB_DATA_508C);
    NV_R(27, KNB_STR_DIEFUMI);
    R(9) = gm_u32(KNB_DATA_5090);
    R(8) = gm_u32(KNB_DATA_5094);
    R(7) = gm_u32(KNB_DATA_5098);
    R(6) = gm_u32(KNB_DATA_509C);
    R(5) = gm_u32(KNB_DATA_50A0);
    R(4) = gm_u32(KNB_DATA_50A4);
    R(0) = gm_u32(KNB_DATA_50A8);
    gm_set_u32(sp + 44, R(11));
    gm_set_u32(sp + 48, R(10));
    gm_set_u32(sp + 52, R(9));
    gm_set_u32(sp + 56, R(8));
    gm_set_u32(sp + 60, R(7));
    gm_set_u32(sp + 64, R(6));
    gm_set_u32(sp + 68, R(5));
    gm_set_u32(sp + 72, R(4));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A4014Cu, hle_fn_3_9D5B0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = KNB_BSS_7524;
    BL(0x80A4015Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = KNB_BSS_7524;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    NV_R(30, 0x80AF0000u);
    R(11) = gm_u32(sp + 76);
    NV_R(30, KNB_DATA_5188);
    R(10) = gm_u32(sp + 56);
    NV_R(31, 0x80A40000u);
    R(9) = gm_u32(sp + 60);
    R(4) = D_80A40310;
    R(8) = gm_u32(sp + 64);
    R(5) = KNB_BSS_7518;
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(KNB_BSS_7530, R(27));
    gm_set_u32(KNB_BSS_7534, R(12));
    gm_set_u32(KNB_BSS_7538, R(11));
    gm_set_u32(KNB_BSS_753C, R(10));
    gm_set_u32(KNB_BSS_7540, R(9));
    gm_set_u32(KNB_BSS_7544, R(8));
    gm_set_u32(KNB_BSS_7548, R(7));
    gm_set_u32(KNB_BSS_754C, R(6));
    gm_set_u32(KNB_BSS_7550, R(0));
    gm_set_u32(KNB_BSS_7524, R(30));
    gm_set_u32(KNB_BSS_7554, R(26));
    BL(0x80A401C8u, __register_global_object_809A2E40);
    R(5) = KNB_DATA_50AC;
    R(4) = KNB_DATA_50B8;
    R(3) = KNB_DATA_50C4;
    R(11) = gm_u32(KNB_DATA_50AC);
    R(10) = gm_u32(KNB_DATA_50B0);
    NV_R(27, KNB_STR_DIEFALL);
    R(9) = gm_u32(KNB_DATA_50B4);
    R(8) = gm_u32(KNB_DATA_50B8);
    R(7) = gm_u32(KNB_DATA_50BC);
    R(6) = gm_u32(KNB_DATA_50C0);
    R(5) = gm_u32(KNB_DATA_50C4);
    R(4) = gm_u32(KNB_DATA_50C8);
    R(0) = gm_u32(KNB_DATA_50CC);
    gm_set_u32(sp + 8, R(11));
    gm_set_u32(sp + 12, R(10));
    gm_set_u32(sp + 16, R(9));
    gm_set_u32(sp + 20, R(8));
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    gm_set_u32(sp + 36, R(4));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A40224u, hle_fn_3_9D5A0);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = KNB_BSS_7564;
    BL(0x80A40234u, hle___ct__12dStateBase_cFPCc);
    R(3) = KNB_BSS_7564;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = D_80A40310;
    R(11) = gm_u32(sp + 40);
    R(5) = KNB_BSS_7558;
    R(10) = gm_u32(sp + 20);
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(KNB_BSS_7570, R(27));
    gm_set_u32(KNB_BSS_7574, R(12));
    gm_set_u32(KNB_BSS_7578, R(11));
    gm_set_u32(KNB_BSS_757C, R(10));
    gm_set_u32(KNB_BSS_7580, R(9));
    gm_set_u32(KNB_BSS_7584, R(8));
    gm_set_u32(KNB_BSS_7588, R(7));
    gm_set_u32(KNB_BSS_758C, R(6));
    gm_set_u32(KNB_BSS_7590, R(0));
    gm_set_u32(KNB_BSS_7564, R(30));
    gm_set_u32(KNB_BSS_7594, R(29));
    BL(0x80A40294u, __register_global_object_809A2E40);
    R(11) = sp + 256;
}

/* 0x80A40370: a state's base StateID (sFStateVirtualID_c: returns StateID_DieFall__5dEn_c, 0x80357BF4) - (gm_en_enemies.c, kanibo_base_state_diefall_40370: returns dEn_c::StateID_DieFall 0x80357BF4) */
static void knb_superID_DieFall(GM_CTX) {
    R(3) = D_80357BF4;
}

/* 0x80A40380: a state's base StateID (sFStateVirtualID_c: returns StateID_DieFumi__5dEn_c, 0x80357BB4) - (gm_en_enemies.c, kanibo_base_state_diefumi_40380: returns dEn_c::StateID_DieFumi 0x80357BB4) */
static void knb_superID_DieFumi(GM_CTX) {
    R(3) = D_80357BB4;
}

/* ================================================================== daEnKanitama_c (knt, linked 0x80A40670-0x80A4114F) */

/* 0x80A40670: the profile's build (EN_KANITAMA): new daEnKanitama_c, its constructor inlined */
static void knt_build(GM_CTX) {
    I2_FN(0x80A40670u);
    R(3) = 1456;
    BL(0x80A40688u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A40698u, hle___ct__5dEn_cFv);
        R(4) = 0x80AF0000u;
        R(3) = R(31) + 1316;
        R(4) = KNT_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80A406ACu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1344, R(0));
        R(3) = R(31) + 1348;
        BL(0x80A406BCu, hle___ct__Q23m3d5mdl_cFv);
    }
    R(3) = R(31);
}

/* 0x80A406E0: create (vtable + 0x8) */
static void knt_create(GM_CTX) {
    I2_FN(0x80A406E0u);
    NV_R(31, KNT_RO_1E80);
    NV_R(30, R(3));
    BL(0x80A40704u, hle_fn_3_9DDA0);
    R(3) = gm_u32(R(30) + 4);
    LFS(0, KNT_RO_1EE0);
    R(0) = rotl32(R(3), 28) & 0xFu;
    R(3) = R(3) & 0xFu;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    gm_set_u8(R(30) + 840, R(3));
    gm_set_u32(R(30) + 1452, R(0));
    STFS(R(30) + AC_SCALE_X, 0);
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    if (CR_BIT(ctx, 2)) {
        LFS(1, KNT_RO_1EE4);
        R(0) = 2;
        LFS(0, KNT_RO_1EE8);
        R(4) = R(30);
        STFS(R(30) + 276, 1);
        R(3) = R(30) + 492;
        R(5) = KNT_RO_1EB8;
        R(6) = 0;
        STFS(R(30) + 280, 0);
        R(7) = 0;
        gm_set_u32(R(30) + 1448, R(0));
        BL(0x80A40760u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    } else {
        R(4) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(3) = KNT_RO_1EC8;
        LFS(1, R(3) + R(4));
        R(6) = 0;
        R(0) = 4;
        LFS(0, KNT_RO_1EEC);
        gm_set_u32(R(30) + 1448, R(6));
        R(4) = R(30);
        R(3) = R(30) + 328;
        R(5) = KNT_RO_1E84;
        STFS(R(30) + AC_SPEED_X, 1);
        STFS(R(30) + AC_SPEED_Y, 0);
        STFS(R(30) + AC_SPEED_Z, 0);
        gm_set_u32(R(30) + 1416, R(6));
        gm_set_u32(R(30) + 1432, R(0));
        gm_set_u32(R(30) + 1420, R(6));
        gm_set_u32(R(30) + 1436, R(0));
        gm_set_u32(R(30) + 1424, R(6));
        gm_set_u32(R(30) + 1440, R(0));
        gm_set_u32(R(30) + 1428, R(6));
        gm_set_u32(R(30) + 1444, R(0));
        BL(0x80A407BCu, hle_ActivePhysics_InitWithStruct);
        R(3) = R(30) + 328;
        BL(0x80A407C4u, hle_ActivePhysics_AddToList);
        R(3) = 0x80430000u;
        R(4) = R(30);
        R(0) = gm_u8(D_80429D28);
        R(3) = R(30) + 492;
        gm_set_u8(R(30) + 488, R(0));
        R(5) = KNT_RO_1EB8;
        R(7) = KNT_RO_1EA8;
        R(6) = 0;
        BL(0x80A407E8u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    }
    R(3) = 0x80430000u;
    R(4) = 0x80430000u;
    R(3) = gm_u32(D_8042A1C8);
    R(4) = gm_u32(D_80429E98);
    R(0) = gm_u8(R(3) + 4622);
    R(0) = (uint32_t)((int32_t)R(0) * 944);
    R(3) = R(4) + R(0);
    R(0) = gm_u32(R(3) + 44);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    }
    R(4) = R(30) + 172;
    BL(0x80A40820u, hle_fn_8008E770);
    R(4) = KNT_RO_1ED0;
    LFS(3, KNT_RO_1ED0);
    LFS(2, KNT_RO_1ED4);
    LFS(0, KNT_RO_1EDC);
    LFS(1, KNT_RO_1ED8);
    gm_set_u8(R(30) + 841, R(3));
    R(3) = 1;
    STFS(R(30) + 800, 3);
    STFS(R(30) + 804, 2);
    STFS(R(30) + 792, 1);
    STFS(R(30) + 796, 0);
}

/* 0x80A40870: execute (vtable + 0x20) */
static void knt_execute(GM_CTX) {
    I2_FN(0x80A40870u);
    int skip_80A40A0C = 0;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1416);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1416, R(0));
    }
    R(4) = gm_u32(R(3) + 1432);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1432, R(0));
    }
    R(4) = gm_u32(R(3) + 1420);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1420, R(0));
    }
    R(4) = gm_u32(R(3) + 1436);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1436, R(0));
    }
    R(4) = gm_u32(R(3) + 1424);
    R(5) = R(3) + 8;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u32(R(5) + 1416, R(0));
    }
    R(4) = gm_u32(R(5) + 1432);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u32(R(5) + 1432, R(0));
    }
    R(4) = gm_u32(R(5) + 1420);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u32(R(5) + 1420, R(0));
    }
    R(4) = gm_u32(R(5) + 1436);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(4) - 1;
        gm_set_u32(R(5) + 1436, R(0));
    }
    R(0) = gm_u32(R(3) + 1448);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(3) + 328;
        BL(0x80A4093Cu, hle_removeFromList__13ActivePhysicsFv);
        R(0) = 2;
        gm_set_u32(R(31) + 1448, R(0));
    }
    R(0) = gm_u32(R(31) + 1448);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80A40958u, hle_HandleYSpeed);
    }
    R(3) = R(31);
    BL(0x80A40960u, hle_doSpriteMovement);
    R(4) = (uint32_t)gm_s16(R(31) + AC_ANGLE_X);
    R(3) = R(31) + 916;
    R(0) = R(4) - 2048;
    gm_set_u16(R(31) + AC_ANGLE_X, R(0));
    R(12) = gm_u32(R(31) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A40980u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80358084;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A40998u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A409BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_803580C4;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A409D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x80A409ECu, hle_SomeStrangeModification);
            R(0) = R(3) & 0x4u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = R(3) & 0x1u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) skip_80A40A0C = 1;
            }
            if (!skip_80A40A0C) {
                R(3) = R(31);
                BL(0x80A40A04u, hle_fn_3_9DE50);
                R(3) = 1;
                return;
            }
        }
    }
    R(3) = R(31);
    BL(0x80A40A14u, hle_fn_3_9DCC0);
    R(3) = R(31);
    R(4) = 2;
    BL(0x80A40A20u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80A40A30u, hle_Delete__7fBase_cFv);
    }
    R(3) = 1;
}

/* 0x80A40A50: draw (vtable + 0x2C) */
static void knt_draw(GM_CTX) {
    I2_FN(0x80A40A50u);
    { uint32_t ea_ = R(3) + 1348; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A40A6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A40A80: doDelete (vtable + 0x14) */
static void knt_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80A40A90: (by use) calls fn_80064AF0, PSMTXTrans, applyRotationY, applyRotationX, applyRotationZ, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf .. */
static void knt_f0A90(GM_CTX) {
    I2_FN(0x80A40A90u);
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
    BL(0x80A40AE4u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80A40AF8u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 22);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A40B0Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 20);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A40B20u, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A40B34u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80A40B40u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 220;
    BL(0x80A40B4Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80A40B58u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80A40B70: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, adjustFrmHeap */
static void knt_f0B70(GM_CTX) {
    I2_FN(0x80A40B70u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, KNT_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80A40BACu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = KNT_DATA_51FC;
    R(3) = gm_u32(D_8042A038);
    R(4) = KNT_DATA_5210;
    R(3) = R(3) + 4;
    BL(0x80A40BC4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(4) = KNT_DATA_5218;
    BL(0x80A40BD4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1348;
    R(4) = sp + 8;
    R(5) = R(30) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A40BF4u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1348;
    BL(0x80A40BFCu, hle_sub_80064BD0);
    R(3) = R(30) + 1316;
    BL(0x80A40C04u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A40C20: (by use) calls cvtSndObjctPos, startSound, createEffect, Delete */
static void knt_f0C20(GM_CTX) {
    I2_FN(0x80A40C20u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, KNT_PROFILE);
    NV_R(29, R(3));
    R(3) = sp + 8;
    NV_R(30, gm_u32(D_80429D60));
    R(4) = R(29) + 172;
    BL(0x80A40C58u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = sp + 8;
    R(4) = 711;
    R(6) = 0;
    BL(0x80A40C6Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(4) = 0x80AD0000u;
    LFS(1, R(29) + AC_POS_Z);
    LFS(0, KNT_RO_1EF0);
    R(3) = KNT_DATA_5224;
    LFS(2, R(29) + AC_POS_Y);
    R(5) = sp + 28;
    LFS(3, R(29) + AC_POS_X);
    R(7) = sp + 16;
    STFS(sp + 28, 3);
    R(4) = 0;
    R(6) = 0;
    STFS(sp + 32, 2);
    STFS(sp + 36, 1);
    STFS(sp + 16, 0);
    STFS(sp + 20, 0);
    STFS(sp + 24, 0);
    BL(0x80A40CB0u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = KNT_DATA_5238;
    R(5) = sp + 28;
    R(7) = sp + 16;
    R(4) = 0;
    R(6) = 0;
    BL(0x80A40CC8u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = KNT_DATA_524C;
    R(5) = sp + 28;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x80A40CE0u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = R(29);
    BL(0x80A40CE8u, hle_Delete__7fBase_cFv);
}

/* 0x80A40D10: vf8C (vtable + 0x8C) (dEn_c's slot: _vf8C) */
static void knt_vf8C(GM_CTX) {
    I2_FN(0x80A40D10u);
    NV_R(31, R(3));
    BL(0x80A40D28u, _vf8C__5dEn_cFPv_80097D30);
    R(0) = gm_u8(R(31) + 840);
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    R(3) = R(31);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = KNT_RO_1EF8;
    LFS(0, KNT_RO_1EEC);
    LFS(1, R(5) + R(0));
    STFS(R(31) + AC_SPEED_X, 1);
    STFS(R(31) + AC_SPEED_Y, 0);
    STFS(R(31) + AC_SPEED_Z, 0);
    BL(0x80A40D58u, hle_fn_3_9DFE0);
    R(3) = 1;
}

/* 0x80A40D70: vfA4 (vtable + 0xA4) (dEn_c's slot: _vfA4) */
static void knt_vfA4(GM_CTX) {
    I2_FN(0x80A40D70u);
    NV_R(31, R(3));
    BL(0x80A40D88u, _vfA4__13dStageActor_cFPv_80065970);
    R(3) = 0x80AD0000u;
    LFS(1, R(31) + AC_POS_Y);
    LFS(0, KNT_RO_1F00);
    FS(0, F(1) + F(0));
    STFS(R(31) + AC_POS_Y, 0);
}

/* 0x80A40DB0: (by use) calls fn_800646E0 */
static void knt_f0DB0(GM_CTX) {
    R(4) = 9;
    R(0) = 143;
    gm_set_u8(R(3) + 373, R(4));
    R(4) = 3;
    gm_set_u32(R(3) + 376, R(0));
    hle_fn_800646E0(ctx, base); return;
}

/* 0x80A40DD0: Normal_VsPlHitCheck (vtable + 0xF8) */
static void knt_Normal_VsPlHitCheck(GM_CTX) {
    I2_FN(0x80A40DD0u);
    R(6) = 0;
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    BL(0x80A40DF4u, hle_usedForDeterminingStatePress_or_playerCollision);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30);
            BL(0x80A40E0Cu, hle_fn_3_9DE50);
        }
    } else {
        R(3) = R(30);
        BL(0x80A40E18u, hle_fn_3_9DE50);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = R(30);
        R(5) = 0;
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A40E34u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A40E50: Normal_VsYoshiHitCheck (vtable + 0xFC) */
static void knt_Normal_VsYoshiHitCheck(GM_CTX) {
    I2_FN(0x80A40E50u);
    R(6) = 0;
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    BL(0x80A40E74u, hle_usedForDeterminingStatePress_or_playerCollision);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = R(30);
        R(5) = 0;
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A40E98u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(30);
    BL(0x80A40EA0u, hle_fn_3_9DE50);
}

/* 0x80A40EC0: hitCallback_Star (vtable + 0x100) */
static void knt_hitCallback_Star(GM_CTX) {
    I2_FN(0x80A40EC0u);
    BL(0x80A40ED0u, hle_fn_3_9DE50);
    R(3) = 1;
}

/* 0x80A40EF0: hitCallback_Shell (vtable + 0x12C) */
static void knt_hitCallback_Shell(GM_CTX) {
    I2_FN(0x80A40EF0u);
    BL(0x80A40F00u, hle_fn_3_9DE50);
    R(3) = 1;
}

/* 0x80A40F20: hitCallback_HipAttk (vtable + 0x118) */
static void knt_hitCallback_HipAttk(GM_CTX) {
    I2_FN(0x80A40F20u);
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    R(0) = gm_u8(R(31) + 908);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80A40F50u, hle_fn_80056BD0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = R(31);
            BL(0x80A40F64u, hle_bouncePlayerWhenJumpedOn__5dEn_cFPv);
            R(3) = R(30);
            R(4) = R(31);
            BL(0x80A40F70u, hle_addScoreWhenHit__5dEn_cFPv);
            R(3) = 1;
            return;
        }
    }
    R(3) = R(30);
    BL(0x80A40F80u, hle_fn_3_9DE50);
    R(3) = 1;
}

/* 0x80A40FA0: hitCallback_YoshiHipAttk (vtable + 0x11C) */
static void knt_hitCallback_YoshiHipAttk(GM_CTX) {
    I2_FN(0x80A40FA0u);
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 280);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A40FBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A40FD0: hitCallback_Spin (vtable + 0x10C) */
static void knt_hitCallback_Spin(GM_CTX) {
    I2_FN(0x80A40FD0u);
    BL(0x80A40FE0u, hle_fn_3_9DE50);
    R(3) = 1;
}

/* 0x80A41000: vf278 (vtable + 0x278) (dEn_c's slot: _vf278) */
static void knt_vf278(GM_CTX) {
}

/* 0x80A41010: vf268 (vtable + 0x268) (dEn_c's slot: _vf268) */
static void knt_vf268(GM_CTX) {
}

/* 0x80A41020: vf260 (vtable + 0x260) (dEn_c's slot: _vf260) */
static void knt_vf260(GM_CTX) {
}

/* 0x80A41030: addMyActivePhysics (vtable + 0x9C) (dEn_c's slot: addMyActivePhysics) */
static void knt_addMyActivePhysics(GM_CTX) {
    R(3) = R(3) + 328;
    hle_ActivePhysics_AddToList(ctx, base); return;
}

/* 0x80A41040: removeMyActivePhysics (vtable + 0x98) (dEn_c's slot: removeMyActivePhysics) */
static void knt_removeMyActivePhysics(GM_CTX) {
    R(3) = R(3) + 328;
    hle_removeFromList__13ActivePhysicsFv(ctx, base); return;
}

/* 0x80A41050: vf25C (vtable + 0x25C) (dEn_c's slot: _vf25C) */
static void knt_vf25C(GM_CTX) {
}

/* 0x80A41060: addScoreWhenHit (vtable + 0x250) (dEn_c's slot: addScoreWhenHit) */
static void knt_addScoreWhenHit(GM_CTX) {
}

/* 0x80A41070: hitCallback_Ice (vtable + 0x134) */
static void knt_hitCallback_Ice(GM_CTX) {
    I2_FN(0x80A41070u);
    BL(0x80A41080u, hle_fn_80097EA0);
    R(3) = 1;
}

/* 0x80A410A0: hitCallback_Fire (vtable + 0x130) */
static void knt_hitCallback_Fire(GM_CTX) {
    I2_FN(0x80A410A0u);
    BL(0x80A410B0u, fn_80097E50);
    R(3) = 1;
}

/* 0x80A410D0: dtor (vtable + 0x48) */
static void knt_dtor(GM_CTX) {
    I2_FN(0x80A410D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1348;
        BL(0x80A41100u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80A4110Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80A41118u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A41128u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* ================================================================== daEnKanon_c (kr, linked 0x80A41150-0x80A44C8F) */

/* 0x80A41150: the profile's build (EN_KARON): new daEnKanon_c, its constructor inlined */
static void kr_build(GM_CTX) {
    I2_FN(0x80A41150u);
    R(3) = 2176;
    BL(0x80A41174u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A41184u, hle___ct__5dEn_cFv);
        R(3) = 0x80AF0000u;
        R(4) = 0x80AF0000u;
        R(3) = KR_VTABLE;
        gm_set_u32(R(29) + FB_VTABLE, R(3));
        R(4) = KR_DATA_5878;
        gm_set_u32(R(29) + 1316, R(4));
        R(3) = R(29) + 1324;
        gm_set_u32(R(29) + 1320, R(29));
        BL(0x80A411A8u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(29) + 1352, R(0));
        R(3) = R(29) + 1356;
        BL(0x80A411B8u, hle___ct__Q23m3d5mdl_cFv);
        R(4) = 0x80170000u;
        R(5) = 0x80170000u;
        R(3) = R(29) + 1420;
        R(6) = 64;
        R(4) = D_80169CD0;
        R(5) = D_80169D20;
        R(7) = 6;
        BL(0x80A411D8u, __construct_array_802DC9A0);
        NV_R(28, R(29) + 1804);
        R(3) = R(28);
        BL(0x80A411E4u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = 0x80AD0000u;
        NV_R(30, 0x809D0000u);
        R(3) = KR_DATA_5DC0;
        NV_R(31, 0x809A0000u);
        gm_set_u32(R(28) + 0, R(3));
        R(3) = R(29) + 1896;
        R(4) = D_809D2930;
        R(5) = D_809A2EE0;
        R(6) = 12;
        R(7) = 6;
        BL(0x80A41210u, __construct_array_802DC9A0);
        R(3) = R(29) + 1968;
        R(4) = D_809D2930;
        R(5) = D_809A2EE0;
        R(6) = 12;
        R(7) = 6;
        BL(0x80A41228u, __construct_array_802DC9A0);
    }
    R(3) = R(29);
}

/* 0x80A41250: (by use) referenced from 0x80AF5880 (a callback); calls __dl */
static void kr_callback_1250(GM_CTX) {
    I2_FN(0x80A41250u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 1)) {
            BL(0x80A41278u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80A41290: the profile's build (EN_BIGKARON): new daEnKanon_c, its constructor inlined */
static void kr_buildBig(GM_CTX) {
    I2_FN(0x80A41290u);
    R(3) = 2176;
    BL(0x80A412B4u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A412C4u, hle___ct__5dEn_cFv);
        R(3) = 0x80AF0000u;
        R(4) = 0x80AF0000u;
        R(3) = KR_VTABLE;
        gm_set_u32(R(29) + FB_VTABLE, R(3));
        R(4) = KR_DATA_5878;
        gm_set_u32(R(29) + 1316, R(4));
        R(3) = R(29) + 1324;
        gm_set_u32(R(29) + 1320, R(29));
        BL(0x80A412E8u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(29) + 1352, R(0));
        R(3) = R(29) + 1356;
        BL(0x80A412F8u, hle___ct__Q23m3d5mdl_cFv);
        R(4) = 0x80170000u;
        R(5) = 0x80170000u;
        R(3) = R(29) + 1420;
        R(6) = 64;
        R(4) = D_80169CD0;
        R(5) = D_80169D20;
        R(7) = 6;
        BL(0x80A41318u, __construct_array_802DC9A0);
        NV_R(28, R(29) + 1804);
        R(3) = R(28);
        BL(0x80A41324u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = 0x80AD0000u;
        NV_R(30, 0x809D0000u);
        R(3) = KR_DATA_5DC0;
        NV_R(31, 0x809A0000u);
        gm_set_u32(R(28) + 0, R(3));
        R(3) = R(29) + 1896;
        R(4) = D_809D2930;
        R(5) = D_809A2EE0;
        R(6) = 12;
        R(7) = 6;
        BL(0x80A41350u, __construct_array_802DC9A0);
        R(3) = R(29) + 1968;
        R(4) = D_809D2930;
        R(5) = D_809A2EE0;
        R(6) = 12;
        R(7) = 6;
        BL(0x80A41368u, __construct_array_802DC9A0);
    }
    R(3) = R(29);
}

/* 0x80A41390: create (vtable + 0x8) */
static void kr_create(GM_CTX) {
    I2_FN(0x80A41390u);
    NV_R(30, KR_RO_1F08);
    NV_R(29, R(3));
    BL(0x80A413B8u, hle_fn_3_9FA00);
    R(0) = gm_u16(R(29) + FB_PROF_NAME);
    cr_cmp_u(ctx, 0, R(0), 0xA3u);
    if (CR_BIT(ctx, 2)) {
        LFS(0, KR_RO_1FC0);
        R(4) = R(29);
        STFS(R(29) + AC_SCALE_X, 0);
        R(3) = R(29) + 328;
        R(5) = KR_RO_1F78;
        STFS(R(29) + AC_SCALE_Y, 0);
        STFS(R(29) + AC_SCALE_Z, 0);
        BL(0x80A413E4u, hle_ActivePhysics_InitWithStruct);
        R(0) = 3;
        gm_set_u8(R(29) + 487, R(0));
        R(4) = R(29);
        R(3) = R(29) + 492;
        R(5) = KR_RO_1F48;
        R(7) = KR_RO_1F60;
        R(6) = 0;
        BL(0x80A41404u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
        R(3) = KR_RO_1F28;
        LFS(0, KR_RO_1FC4);
        LFS(3, KR_RO_1F2C);
        R(0) = 0;
        LFS(4, KR_RO_1F28);
        LFS(1, KR_RO_1F34);
        LFS(2, KR_RO_1F30);
        gm_set_u16(R(29) + 2162, R(0));
        STFS(R(29) + 2100, 0);
        STFS(R(29) + 800, 4);
        STFS(R(29) + 804, 3);
        STFS(R(29) + 792, 2);
        STFS(R(29) + 796, 1);
    } else {
        R(3) = R(29) + 1156;
        R(4) = 1;
        R(5) = 0;
        R(6) = 4;
        BL(0x80A41450u, setSomething__11freezeMgr_cFUiUiUi_800B86F0);
        LFS(0, KR_RO_1FC8);
        R(4) = R(29);
        STFS(R(29) + AC_SCALE_X, 0);
        R(3) = R(29) + 328;
        R(5) = KR_RO_1F9C;
        STFS(R(29) + AC_SCALE_Y, 0);
        STFS(R(29) + AC_SCALE_Z, 0);
        BL(0x80A41470u, hle_ActivePhysics_InitWithStruct);
        R(0) = 3;
        gm_set_u8(R(29) + 487, R(0));
        R(4) = R(29);
        R(3) = R(29) + 492;
        R(5) = KR_RO_1F48;
        R(7) = KR_RO_1F6C;
        R(6) = 0;
        BL(0x80A41490u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
        R(3) = KR_RO_1F38;
        LFS(0, KR_RO_1FCC);
        LFS(3, KR_RO_1F3C);
        R(0) = 1;
        LFS(4, KR_RO_1F38);
        LFS(1, KR_RO_1F44);
        LFS(2, KR_RO_1F40);
        gm_set_u16(R(29) + 2162, R(0));
        STFS(R(29) + 2100, 0);
        STFS(R(29) + 800, 4);
        STFS(R(29) + 804, 3);
        STFS(R(29) + 792, 2);
        STFS(R(29) + 796, 1);
    }
    LFS(0, R(29) + AC_POS_X);
    R(3) = R(29) + 328;
    STFS(R(29) + 568, 0);
    BL(0x80A414D4u, hle_ActivePhysics_AddToList);
    NV_R(31, 0);
    gm_set_u8(R(29) + 877, R(31));
    R(3) = R(29);
    R(4) = R(29) + 172;
    BL(0x80A414E8u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(6) = rotl32(R(3), 1) & 0x1FEu;
    R(5) = KR_RO_1F14;
    LFS(1, KR_RO_1FD4);
    R(0) = rotl32(R(3), 2) & 0x3FCu;
    R(4) = KR_RO_1F20;
    R(5) = (uint32_t)gm_s16(R(5) + R(6));
    LFS(3, R(4) + R(0));
    R(4) = 0x80B10000u;
    LFS(2, KR_RO_1FD0);
    R(4) = KR_BSS_75A8;
    LFS(0, KR_RO_1FD8);
    gm_set_u8(R(29) + 840, R(3));
    R(3) = R(29);
    gm_set_u16(R(29) + AC_ANGLE_Y, R(5));
    STFS(R(29) + 276, 2);
    gm_set_u16(R(29) + 2156, R(31));
    gm_set_u16(R(29) + 2152, R(31));
    STFS(R(29) + AC_SPEED_X, 3);
    STFS(R(29) + AC_SPEED_Y, 1);
    STFS(R(29) + AC_SPEED_Z, 1);
    STFS(R(29) + 244, 1);
    STFS(R(29) + 248, 0);
    STFS(R(29) + 252, 1);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A41554u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A41580: execute (vtable + 0x20) */
static void kr_execute(GM_CTX) {
    I2_FN(0x80A41580u);
    int skip_80A41698 = 0;
    NV_R(31, KR_BSS_7598);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A415B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = KR_BSS_7628;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A415C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A415ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = KR_BSS_7668;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A41600u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A41624u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = KR_BSS_76A8;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A41638u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(30) + 916);
                R(3) = R(30) + 916;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A4165Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = KR_BSS_76E8;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A41670u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) skip_80A41698 = 1;
            }
        }
    }
    if (!skip_80A41698) {
        R(3) = R(30);
        BL(0x80A41688u, hle_fn_3_9FCF0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = 1;
            return;
        }
    }
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A416ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80A416B4u, hle_fn_3_A0280);
    R(3) = R(30);
    BL(0x80A416BCu, hle_fn_3_A0360);
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A416D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = KR_BSS_7628;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A416E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A41708u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = KR_BSS_7668;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A4171Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A41740u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = KR_BSS_76A8;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A41754u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(30) + 916);
                R(3) = R(30) + 916;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A41778u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = KR_BSS_76E8;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A4178Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(30);
                    R(4) = 0;
                    BL(0x80A417A8u, hle_checkZoneBoundaries__13dStageActor_cFUi);
                }
            }
        }
    }
    R(3) = 1;
}

/* 0x80A417D0: draw (vtable + 0x2C) */
static void kr_draw(GM_CTX) {
    I2_FN(0x80A417D0u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A417FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = KR_BSS_77A4;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A41814u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, R(30) + 1420);
        NV_R(30, 0);
        for (;;) {
            R(12) = gm_u32(R(31) + 0);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A41840u; ppc_call_indirect(ctx, base, ctx->ctr); }
            NV_R(30, R(30) + 1);
            NV_R(31, R(31) + 64);
            cr_cmp_s(ctx, 0, (int32_t)R(30), 6);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
    } else {
        R(12) = gm_u32(R(30) + 1356);
        R(3) = R(30) + 1356;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A41868u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80A41890: doDelete (vtable + 0x14) */
static void kr_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80A418A0: vf5C (vtable + 0x5C) (dEn_c's slot: _vf5C) */
static void kr_vf5C(GM_CTX) {
    hle_fn_3_9EAE0(ctx, base); return;
}

/* 0x80A418B0: (by use) 2 calls to the row's own; 2 virtual / pointer calls */
static void kr_f18B0(GM_CTX) {
    I2_FN(0x80A418B0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A418D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = KR_BSS_77A4;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A418F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80A41908u, hle_fn_3_9ED10);
    } else {
        R(3) = R(31);
        BL(0x80A41914u, hle_fn_3_9EB60);
    }
}

/* 0x80A41930: (by use) calls fn_80064AF0, PSMTXTrans, applyRotationY, PSMTXConcat, applyRotationX, applyRotationZ .. */
static void kr_f1930(GM_CTX) {
    I2_FN(0x80A41930u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(30, R(3));
    LFS(0, R(3) + AC_POS_X);
    STFS(sp + 28, 0);
    LFS(0, R(3) + AC_POS_Y);
    STFS(sp + 32, 0);
    LFS(0, R(3) + AC_POS_Z);
    STFS(sp + 36, 0);
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
    gm_set_u16(sp + 20, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
    gm_set_u16(sp + 22, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    R(3) = sp + 28;
    gm_set_u16(sp + 24, R(0));
    BL(0x80A41988u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(30) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80A4199Cu, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 22);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A419B0u, hle_applyRotationY__4mMtxFPs);
    NV_R(31, 0x80AD0000u);
    LFS(2, R(30) + 2100);
    LFS(1, KR_RO_1FD4);
    R(3) = sp + 88;
    FU(3) = FU(1);
    BL(0x80A419C8u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 88;
    R(5) = R(3);
    BL(0x80A419D8u, PSMTXConcat_801C0540);
    R(0) = gm_u16(sp + 20);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A419ECu, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 24);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A41A00u, hle_applyRotationZ__4mMtxFPs);
    LFS(0, R(30) + 2100);
    R(3) = sp + 40;
    LFS(1, KR_RO_1FD4);
    FU(2) = FU(0) ^ 0x8000000000000000ull;
    FU(3) = FU(1);
    BL(0x80A41A18u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x80A41A28u, PSMTXConcat_801C0540);
    R(3) = R(30) + 1356;
    R(4) = R(30) + 124;
    BL(0x80A41A34u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1356;
    R(4) = R(30) + 220;
    BL(0x80A41A40u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1356;
    R(4) = 0;
    BL(0x80A41A4Cu, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(30) + 1356;
    R(5) = sp + 136;
    R(4) = 3;
    BL(0x80A41A5Cu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(2, sp + 180);
    R(3) = R(30) + 1356;
    LFS(1, sp + 164);
    R(5) = sp + 136;
    LFS(0, sp + 148);
    R(4) = 6;
    STFS(R(30) + 1884, 0);
    STFS(R(30) + 1888, 1);
    STFS(R(30) + 1892, 2);
    BL(0x80A41A84u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(2, sp + 180);
    R(3) = R(30) + 1356;
    LFS(1, sp + 164);
    R(5) = sp + 136;
    LFS(0, sp + 148);
    R(4) = 8;
    STFS(R(30) + 1860, 0);
    STFS(R(30) + 1864, 1);
    STFS(R(30) + 1868, 2);
    BL(0x80A41AACu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(2, sp + 180);
    LFS(1, sp + 164);
    LFS(0, sp + 148);
    STFS(R(30) + 1872, 0);
    STFS(R(30) + 1876, 1);
    STFS(R(30) + 1880, 2);
}

/* 0x80A41AE0: (by use) calls fn_80064AF0, PSMTXTrans, applyRotationY, applyRotationX, applyRotationZ, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf .. */
static void kr_f1AE0(GM_CTX) {
    I2_FN(0x80A41AE0u);
    gptr sp = gm_frame_sp;
    NV_R(26, R(3));
    NV_R(30, R(3) + 2040);
    NV_R(31, R(26));
    NV_R(28, R(3) + 1420);
    NV_R(29, R(26));
    NV_R(27, 0);
    for (;;) {
        LFS(0, R(31) + 1904);
        R(3) = sp + 28;
        LFS(1, R(31) + 1900);
        R(4) = sp + 20;
        LFS(2, R(31) + 1896);
        R(5) = 1;
        STFS(sp + 28, 2);
        STFS(sp + 32, 1);
        STFS(sp + 36, 0);
        R(0) = (uint32_t)gm_s16(R(30) + 0);
        gm_set_u16(sp + 20, R(0));
        R(0) = (uint32_t)gm_s16(R(29) + 2042);
        gm_set_u16(sp + 22, R(0));
        R(0) = (uint32_t)gm_s16(R(29) + 2044);
        gm_set_u16(sp + 24, R(0));
        BL(0x80A41B4Cu, hle_fn_80064AF0);
        LFS(3, sp + 36);
        R(3) = R(26) + 124;
        LFS(2, sp + 32);
        LFS(1, sp + 28);
        BL(0x80A41B60u, PSMTXTrans_801C0BD0);
        R(0) = gm_u16(sp + 22);
        R(3) = R(26) + 124;
        gm_set_u16(sp + 16, R(0));
        R(4) = sp + 16;
        BL(0x80A41B74u, hle_applyRotationY__4mMtxFPs);
        R(0) = gm_u16(sp + 20);
        R(3) = R(26) + 124;
        gm_set_u16(sp + 12, R(0));
        R(4) = sp + 12;
        BL(0x80A41B88u, hle_applyRotationX__4mMtxFPs);
        R(0) = gm_u16(sp + 24);
        R(3) = R(26) + 124;
        gm_set_u16(sp + 8, R(0));
        R(4) = sp + 8;
        BL(0x80A41B9Cu, hle_applyRotationZ__4mMtxFPs);
        R(3) = R(28);
        R(4) = R(26) + 124;
        BL(0x80A41BA8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(28);
        R(4) = R(26) + 220;
        BL(0x80A41BB4u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        R(3) = R(28);
        R(4) = 0;
        BL(0x80A41BC0u, hle_calcWorld__Q23m3d5mdl_cFb);
        NV_R(27, R(27) + 1);
        NV_R(30, R(30) + 6);
        cr_cmp_s(ctx, 0, (int32_t)R(27), 6);
        NV_R(29, R(29) + 6);
        NV_R(28, R(28) + 64);
        NV_R(31, R(31) + 12);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 64;
}

/* 0x80A41C00: Normal_VsEnHitCheck (vtable + 0xF4) */
static void kr_Normal_VsEnHitCheck(GM_CTX) {
    I2_FN(0x80A41C00u);
    gptr sp = gm_frame_sp;
    int skip_80A41C58 = 0;
    NV_R(31, R(3));
    R(4) = gm_u32(R(5) + 4);
    R(0) = gm_u16(R(4) + FB_PROF_NAME);
    cr_cmp_u(ctx, 0, R(0), 0x1BCu);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(3) + 420);
        R(0) = gm_u8(R(3) + 840);
        FU(0) = fctiw_bits(F(0), 1);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
        R(4) = gm_u32(sp + 12);
        if (CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
            if (CR_BIT(ctx, 1)) skip_80A41C58 = 1;
        }
        if (!skip_80A41C58) {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                return;
            }
            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
            if (!CR_BIT(ctx, 0)) {
                return;
            }
        }
        { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A41C68u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = KR_BSS_75A8;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A41C80u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = 0x80B10000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = KR_BSS_75E8;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A41CACu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A41CC0: (by use) calls usedForDeterminingStatePress_or_playerCollision; 2 virtual / pointer calls */
static void kr_f1CC0(GM_CTX) {
    I2_FN(0x80A41CC0u);
    R(6) = 0;
    NV_R(30, 0);
    NV_R(29, R(3));
    BL(0x80A41CE8u, hle_usedForDeterminingStatePress_or_playerCollision);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(29) + 916);
            R(3) = R(29) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A41D0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            gm_set_u32(R(29) + 2116, R(3));
            NV_R(31, 0);
            R(4) = 0x80B10000u;
            R(3) = R(29);
            gm_set_u8(R(29) + 2166, R(31));
            R(4) = KR_BSS_7668;
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A41D34u; ppc_call_indirect(ctx, base, ctx->ctr); }
            gm_set_u16(R(29) + 2152, R(31));
        }
    } else {
        NV_R(30, 1);
    }
    R(3) = R(30);
}

/* 0x80A41D60: (by use) calls fn_80064A30; 8 virtual / pointer calls */
static void kr_f1D60(GM_CTX) {
    I2_FN(0x80A41D60u);
    NV_R(31, R(3));
    NV_R(30, KR_BSS_7598);
    NV_R(29, R(4));
    R(0) = gm_u32(R(3) + 2120);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(4) + 4);
        R(4) = R(31);
        R(5) = 0;
        R(12) = gm_u32(R(3) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A41DB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A41DCCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = KR_BSS_76E8;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A41DE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(29) + 4);
                LFS(3, R(31) + AC_POS_X);
                LFS(2, R(31) + 208);
                LFS(1, R(3) + AC_POS_X);
                LFS(0, R(3) + 208);
                FS(2, F(3) + F(2));
                FS(1, F(1) + F(0));
                BL(0x80A41E10u, hle_fn_80064A30);
                gm_set_u8(R(31) + 840, R(3));
            }
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A41E28u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = KR_BSS_75E8;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A41E3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(4) = KR_BSS_75A8;
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A41E64u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A41E78u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = KR_BSS_76E8;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A41E8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(5) = gm_u8(R(31) + 840);
                R(4) = 0x80AD0000u;
                R(3) = 0x80AD0000u;
                R(0) = rotl32(R(5), 1) & 0xFFFFFFFEu;
                R(4) = KR_RO_1F14;
                R(4) = (uint32_t)gm_s16(R(4) + R(0));
                R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
                R(3) = KR_RO_1F20;
                gm_set_u16(R(31) + AC_ANGLE_Y, R(4));
                LFS(0, R(3) + R(0));
                STFS(R(31) + AC_SPEED_X, 0);
            }
        }
    }
}

/* 0x80A41EF0: Normal_VsPlHitCheck (vtable + 0xF8) */
static void kr_Normal_VsPlHitCheck(GM_CTX) {
    I2_FN(0x80A41EF0u);
    gptr sp = gm_frame_sp;
    NV_R(30, 0);
    NV_R(29, R(5));
    NV_R(28, R(3));
    R(0) = gm_u16(R(3) + 2162);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(6) = 0;
        BL(0x80A41F2Cu, hle_usedForDeterminingStatePress_or_playerCollision);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            NV_R(30, 1);
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
            if (!CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(28) + 916);
                R(3) = R(28) + 916;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A41F50u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                NV_R(31, 0x80B10000u);
                R(4) = KR_BSS_7628;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A41F68u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(28) + 916);
                    R(3) = R(28) + 916;
                    R(12) = gm_u32(R(12) + 40);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A41F8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    gm_set_u32(R(28) + 2116, R(3));
                    R(3) = R(28);
                    R(4) = KR_BSS_7628;
                    R(12) = gm_u32(R(28) + FB_VTABLE);
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A41FA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                } else {
                    R(4) = 0x80AD0000u;
                    R(3) = R(28) + 1804;
                    LFS(1, KR_RO_1FD4);
                    BL(0x80A41FBCu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                    R(0) = 0;
                    gm_set_u16(R(28) + 2164, R(0));
                }
                R(4) = 0x80430000u;
                R(3) = sp + 8;
                NV_R(31, gm_u32(D_80429D5C));
                R(4) = R(28) + 172;
                BL(0x80A41FD8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(31);
                R(5) = sp + 8;
                R(4) = 472;
                R(6) = 0;
                BL(0x80A41FECu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
            }
        }
    } else {
        BL(0x80A41FFCu, hle_fn_3_9EEF0);
        NV_R(30, R(3));
    }
    R(0) = R(30) & 0xFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(28);
        R(4) = R(29);
        BL(0x80A42014u, hle_fn_3_9EF90);
    }
}

/* 0x80A42040: Normal_VsYoshiHitCheck (vtable + 0xFC) */
static void kr_Normal_VsYoshiHitCheck(GM_CTX) {
    I2_FN(0x80A42040u);
    gptr sp = gm_frame_sp;
    NV_R(30, 0);
    NV_R(29, R(5));
    NV_R(28, R(3));
    R(0) = gm_u16(R(3) + 2162);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(6) = 2;
        BL(0x80A4207Cu, hle_usedForDeterminingStatePress_or_playerCollision);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            NV_R(30, 1);
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
            if (!CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(28) + 916);
                R(3) = R(28) + 916;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A420A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                gm_set_u32(R(28) + 2116, R(3));
                NV_R(31, 0);
                R(4) = 0x80B10000u;
                R(3) = R(28);
                gm_set_u8(R(28) + 2166, R(31));
                R(4) = KR_BSS_7668;
                R(12) = gm_u32(R(28) + FB_VTABLE);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A420C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                gm_set_u16(R(28) + 2152, R(31));
                R(4) = 0x80430000u;
                R(3) = sp + 8;
                NV_R(31, gm_u32(D_80429D5C));
                R(4) = R(28) + 172;
                BL(0x80A420E0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(31);
                R(5) = sp + 8;
                R(4) = 469;
                R(6) = 0;
                BL(0x80A420F4u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
            }
        }
    } else {
        BL(0x80A42104u, hle_fn_3_9EEF0);
        NV_R(30, R(3));
    }
    R(0) = R(30) & 0xFFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(28);
        R(4) = R(29);
        BL(0x80A4211Cu, hle_fn_3_9EF90);
    }
}

/* 0x80A42140: (by use) calls calcPlFumiCnt, calcPlComboCnt, ScoreSet, createEffect_change, cvtSndObjctPos, startSound; 2 virtual / pointer calls */
static void kr_f2140(GM_CTX) {
    I2_FN(0x80A42140u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(5) + 4);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(30, R(6));
    NV_R(31, -1);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(0);
        R(12) = gm_u32(R(3) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A42188u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, gm_u8(R(3) + 0));
        NV_R(31, (uint32_t)(int8_t)R(31));
    }
    LFS(0, R(27) + AC_POS_Z);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    LFS(1, R(27) + AC_POS_Y);
    LFS(2, R(27) + AC_POS_X);
    STFS(sp + 36, 2);
    STFS(sp + 40, 1);
    STFS(sp + 44, 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(29) + 4);
        BL(0x80A421B8u, calcPlFumiCnt__10dEnCombo_cFP8dActor_c_8009F5F0);
        R(5) = R(3);
    } else {
        R(3) = gm_u32(R(29) + 4);
        BL(0x80A421C8u, calcPlComboCnt__10dEnCombo_cFP8dActor_c_8009F690);
        R(5) = R(3);
    }
    R(3) = 0x80430000u;
    R(6) = 0x80430000u;
    R(4) = 0x80430000u;
    LFS(1, D_8042CC88);
    LFS(2, D_8042CC8C);
    R(4) = R(27);
    R(3) = gm_u32(D_8042A050);
    R(6) = R(31);
    BL(0x80A421F0u, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
    R(5) = 0x80AD0000u;
    R(3) = 0x80AF0000u;
    LFS(0, KR_RO_1FDC);
    R(4) = 0x80AD0000u;
    LFS(1, R(28) + 148);
    R(3) = KR_DATA_54F8;
    LFS(2, R(28) + 144);
    R(5) = sp + 24;
    FS(1, F(0) + F(1));
    LFS(0, KR_RO_1FE0);
    STFS(sp + 24, 2);
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    STFS(sp + 28, 1);
    STFS(sp + 32, 0);
    BL(0x80A42234u, createEffect_change__3dEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8008F9F0);
    LFS(1, sp + 36);
    R(3) = R(27) + 916;
    LFS(0, R(27) + 208);
    LFS(2, sp + 40);
    FS(0, F(1) + F(0));
    LFS(1, sp + 44);
    STFS(sp + 36, 0);
    LFS(0, R(27) + 212);
    FS(0, F(2) + F(0));
    STFS(sp + 40, 0);
    LFS(0, R(27) + 216);
    FS(0, F(1) + F(0));
    STFS(sp + 44, 0);
    R(12) = gm_u32(R(27) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A42278u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u16(R(27) + 2162);
    gm_set_u32(R(27) + 2116, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u16(R(27) + 2152, R(0));
    }
    R(0) = gm_u16(R(27) + 2162);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        R(3) = sp + 16;
        NV_R(31, gm_u32(D_80429D5C));
        R(4) = sp + 36;
        BL(0x80A422B0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 16;
        R(4) = 469;
        R(6) = 0;
        BL(0x80A422C4u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    } else {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(D_80429D5C));
        R(4) = sp + 36;
        BL(0x80A422DCu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 466;
        R(6) = 0;
        BL(0x80A422F0u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    }
    R(11) = sp + 80;
}

/* 0x80A42310: hitCallback_HipAttk (vtable + 0x118) */
static void kr_hitCallback_HipAttk(GM_CTX) {
    I2_FN(0x80A42310u);
    R(6) = 0;
    NV_R(31, R(3));
    BL(0x80A4232Cu, hle_fn_3_9F370);
    R(0) = 0;
    gm_set_u8(R(31) + 2166, R(0));
    R(4) = 0x80B10000u;
    R(3) = R(31);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(4) = KR_BSS_7668;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A42350u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A42370: hitCallback_YoshiHipAttk (vtable + 0x11C) */
static void kr_hitCallback_YoshiHipAttk(GM_CTX) {
    hle_fn_3_9F540(ctx, base); return;
}

/* 0x80A42380: hitCallback_Star (vtable + 0x100) */
static void kr_hitCallback_Star(GM_CTX) {
    collisionCat3_StarPower__5dEn_cFP13ActivePhysicsP13ActivePhysics_8009F840(ctx, base); return;
}

/* 0x80A42390: hitCallback_Spin (vtable + 0x10C) */
static void kr_hitCallback_Spin(GM_CTX) {
    hle_fn_3_9F540(ctx, base); return;
}

/* 0x80A423A0: hitCallback_Slip (vtable + 0x104) */
static void kr_hitCallback_Slip(GM_CTX) {
    I2_FN(0x80A423A0u);
    NV_R(31, R(3));
    R(6) = gm_u32(R(5) + 4);
    R(7) = gm_u32(R(4) + 4);
    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u8(R(3) + 2167, R(0));
        LFS(1, R(7) + AC_POS_X);
        LFS(0, R(6) + AC_POS_X);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = 1;
            gm_set_u8(R(3) + 2167, R(0));
        }
    }
    R(3) = R(31);
    R(6) = 1;
    BL(0x80A423F0u, hle_fn_3_9F370);
    R(0) = 1;
    gm_set_u8(R(31) + 2166, R(0));
    R(4) = 0x80B10000u;
    R(3) = R(31);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(4) = KR_BSS_7668;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A42414u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A42430: (by use) calls OneofManySoundPlayers */
static void kr_f2430(GM_CTX) {
    R(0) = gm_u8(R(4) + 4224);
    R(0) = (uint32_t)(int8_t)R(0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 7);
    if (CR_BIT(ctx, 0)) return;
    R(3) = 0x80430000u;
    R(3) = gm_u32(D_80429FB0);
    OneofManySoundPlayers_800CE8C0(ctx, base); return;
}

/* 0x80A4244C: (by use) no calls */
static void kr_f244C(GM_CTX) {
}

/* 0x80A42450: vf260 (vtable + 0x260) (dEn_c's slot: _vf260) */
static void kr_vf260(GM_CTX) {
    I2_FN(0x80A42450u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(0) = gm_u16(R(3) + 2162);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        BL(0x80A42478u, hle_fn_3_9F660);
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(D_80429D5C));
        R(4) = R(30) + 172;
        BL(0x80A4248Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 466;
        R(6) = 0;
        BL(0x80A424A0u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    }
}

/* 0x80A424C0: vf268 (vtable + 0x268) (dEn_c's slot: _vf268) */
static void kr_vf268(GM_CTX) {
    I2_FN(0x80A424C0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(0) = gm_u16(R(3) + 2162);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        BL(0x80A424E8u, hle_fn_3_9F660);
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(D_80429D5C));
        R(4) = R(30) + 172;
        BL(0x80A424FCu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 466;
        R(6) = 0;
        BL(0x80A42510u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    }
}

/* 0x80A42530: vf278 (vtable + 0x278) (dEn_c's slot: _vf278) */
static void kr_vf278(GM_CTX) {
    I2_FN(0x80A42530u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(0) = gm_u16(R(3) + 2162);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        BL(0x80A42558u, hle_fn_3_9F660);
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(D_80429D5C));
        R(4) = R(30) + 172;
        BL(0x80A4256Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 466;
        R(6) = 0;
        BL(0x80A42580u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    }
}

/* 0x80A425A0: CreateIceActors (vtable + 0x22C) (dEn_c's slot: CreateIceActors) */
static void kr_CreateIceActors(GM_CTX) {
    I2_FN(0x80A425A0u);
    gptr sp = gm_frame_sp;
    R(6) = KR_RO_1F08;
    R(0) = gm_u16(R(3) + 2162);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 840);
        R(4) = KR_RO_1FE8;
        LFS(5, R(3) + AC_POS_Z);
        R(7) = 1;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(2, KR_RO_1FFC);
        LFS(4, R(3) + AC_POS_Y);
        LFS(1, KR_RO_1FF8);
        LFS(3, R(3) + AC_POS_X);
        FS(4, F(4) - F(1));
        LFS(0, R(4) + R(0));
        LFS(1, KR_RO_2000);
        FS(3, F(3) + F(0));
        LFS(0, KR_RO_2004);
        STFS(sp + 36, 4);
        STFS(sp + 32, 3);
        STFS(sp + 40, 5);
        STFS(sp + 20, 2);
        STFS(sp + 24, 1);
        STFS(sp + 28, 0);
    } else {
        R(0) = gm_u8(R(3) + 840);
        R(4) = KR_RO_1FF0;
        LFS(1, KR_RO_200C);
        R(7) = 4;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(5, R(3) + AC_POS_Z);
        LFS(4, R(3) + AC_POS_Y);
        LFS(0, KR_RO_2008);
        LFS(3, R(3) + AC_POS_X);
        FS(4, F(4) - F(0));
        LFS(2, R(4) + R(0));
        LFS(0, KR_RO_2010);
        FS(2, F(3) + F(2));
        STFS(sp + 36, 4);
        STFS(sp + 32, 2);
        STFS(sp + 40, 5);
        STFS(sp + 20, 1);
        STFS(sp + 24, 0);
        STFS(sp + 28, 1);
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
    LFS(0, KR_RO_1FD4);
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
    BL(0x80A42714u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    R(4) = 0x809B0000u;
    NV_R(31, R(3));
    R(3) = sp + 44;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x80A42730u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x80A42750: vf230 (vtable + 0x230) (dEn_c's slot: _vf230) */
static void kr_vf230(GM_CTX) {
    I2_FN(0x80A42750u);
    R(0) = 1;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 2124);
    gm_set_u32(R(3) + 2136, R(0));
    R(0) = R(4) - 1;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 1)) {
        R(4) = 0;
        BL(0x80A42784u, hle_fn_3_9FC60);
    }
    R(4) = 0x80AD0000u;
    R(3) = R(31) + 1804;
    LFS(1, KR_RO_2014);
    BL(0x80A42794u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
}

/* 0x80A427B0: vf234 (vtable + 0x234) (dEn_c's slot: _vf234) */
static void kr_vf234(GM_CTX) {
    R(4) = 0;
    R(0) = 1;
    gm_set_u32(R(3) + 2136, R(4));
    gm_set_u32(R(3) + 2128, R(0));
}

/* 0x80A427D0: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, fn_8016A000 .. */
static void kr_f27D0(GM_CTX) {
    I2_FN(0x80A427D0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, KR_PROFILE);
    NV_R(28, R(3));
    R(3) = R(3) + 1324;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80A42814u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = KR_DATA_5580;
    R(3) = gm_u32(D_8042A038);
    R(4) = KR_DATA_5590;
    R(3) = R(3) + 4;
    BL(0x80A4282Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1352, R(3));
    R(3) = R(28) + 1352;
    R(4) = KR_DATA_5590;
    BL(0x80A4283Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 1356;
    R(4) = sp + 20;
    R(5) = R(28) + 1324;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A42860u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1356;
    BL(0x80A42868u, hle_sub_80064BD0);
    R(3) = R(28) + 1356;
    R(4) = R(28) + 1316;
    BL(0x80A42874u, hle_fn_8016A000);
    R(3) = R(28) + 1352;
    R(4) = KR_DATA_5598;
    BL(0x80A42880u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1804;
    R(4) = sp + 16;
    gm_set_u32(sp + 16, R(30));
    R(5) = sp + 12;
    R(6) = R(28) + 1324;
    R(7) = 0;
    BL(0x80A428A4u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 24, R(31));
    R(3) = R(28) + 1804;
    R(4) = R(28) + 1356;
    R(5) = sp + 24;
    R(6) = 0;
    BL(0x80A428BCu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80AD0000u;
    R(3) = R(28) + 1356;
    LFS(1, KR_RO_1FC0);
    R(4) = R(28) + 1804;
    BL(0x80A428D0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    NV_R(29, KR_DATA_5568);
    NV_R(30, R(28) + 1420);
    NV_R(31, 0);
    for (;;) {
        R(4) = gm_u32(R(29) + 0);
        R(3) = R(28) + 1352;
        BL(0x80A428E8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(30);
        R(4) = sp + 8;
        R(5) = R(28) + 1324;
        R(6) = 32;
        R(7) = 1;
        R(8) = 0;
        BL(0x80A42908u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
        R(3) = R(30);
        BL(0x80A42910u, hle_sub_80064BD0);
        NV_R(31, R(31) + 1);
        NV_R(30, R(30) + 64);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 6);
        NV_R(29, R(29) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = R(28) + 1324;
    BL(0x80A4292Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A42950: (by use) calls GetResNode__Q34nw4r3g3d6ResMdlCFUl, strcmp, fn_80241710, fn_80241AA0 */
static void kr_f2950(GM_CTX) {
    I2_FN(0x80A42950u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(6);
    BL(0x80A4297Cu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    R(0) = gm_u32(R(3) + 8);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + R(0);
    } else {
        R(3) = 0;
    }
    R(4) = KR_DATA_55A0;
    BL(0x80A429A0u, hle_strcmp);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(30) + 4);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 24, R(0));
        R(4) = 0x80AD0000u;
        R(0) = (uint32_t)gm_s16(R(3) + 2140);
        R(3) = R(31);
        { uint32_t ea_ = KR_RO_2018; FU(1) = ld64(base, ea_); }
        R(4) = sp + 8;
        R(0) = (uint32_t)-(int32_t)R(0);
        R(0) = (uint32_t)((int32_t)R(0) * 90);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3FFFu) != 0; R(0) = (uint32_t)(v_ >> 14); }
        { uint64_t t_ = (uint64_t)(uint32_t)(R(0)) + (uint32_t)(0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        FS(31, F(0) - F(1));
        BL(0x80A429ECu, hle_fn_80241710);
        LFS(0, sp + 8);
        R(3) = R(31);
        R(4) = sp + 8;
        FS(0, F(0) + F(31));
        STFS(sp + 8, 0);
        BL(0x80A42A04u, hle_fn_80241AA0);
    }
}

/* 0x80A42A30: (by use) calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf */
static void kr_f2A30(GM_CTX) {
    I2_FN(0x80A42A30u);
    gptr sp = gm_frame_sp;
    R(5) = KR_DATA_55D0;
    NV_R(31, rotl32(R(4), 2) & 0xFFFFFFFCu);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = R(3) + 1352;
    R(4) = gm_u32(R(5) + R(31));
    BL(0x80A42A68u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    R(4) = 0x80AD0000u;
    gm_set_u32(sp + 8, R(3));
    R(4) = KR_RO_2020;
    R(3) = R(29) + 1804;
    R(6) = gm_u32(R(4) + R(31));
    R(4) = R(29) + 1356;
    R(5) = sp + 8;
    BL(0x80A42A88u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80AD0000u;
    R(3) = R(29) + 1356;
    LFS(1, KR_RO_1FC0);
    R(4) = R(29) + 1804;
    BL(0x80A42A9Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    gm_set_u32(R(29) + 2124, R(30));
}

/* 0x80A42AC0: (by use) calls outOfZone, Delete */
static void kr_f2AC0(GM_CTX) {
    I2_FN(0x80A42AC0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    R(5) = sp + 8;
    LFS(1, KR_RO_2030);
    R(4) = R(3) + 172;
    NV_R(31, R(3));
    LFS(0, R(3) + 800);
    STFS(sp + 8, 0);
    LFS(0, R(3) + 804);
    STFS(sp + 12, 0);
    LFS(0, R(3) + 792);
    FS(0, F(1) * F(0));
    STFS(sp + 16, 0);
    LFS(0, R(3) + 796);
    FS(0, F(1) * F(0));
    STFS(sp + 20, 0);
    R(6) = gm_u8(R(3) + 841);
    BL(0x80A42B14u, hle_outOfZone__13dStageActor_cF7Point3dPfUc);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u8(R(31) + 912);
        R(3) = R(31);
        BL(0x80A42B28u, hle_Delete__13dStageActor_cFUc);
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x80A42B50: (by use) calls screenCullCheck, outOfZone */
static void kr_f2B50(GM_CTX) {
    I2_FN(0x80A42B50u);
    gptr sp = gm_frame_sp;
    int skip_80A42BE4 = 0;
    R(6) = KR_RO_1F08;
    LFS(3, KR_RO_1FD4);
    R(5) = sp + 8;
    NV_R(31, R(4));
    LFS(2, KR_RO_1FC0);
    R(4) = sp + 24;
    NV_R(30, R(3));
    LFS(1, KR_RO_2034);
    R(3) = R(31);
    LFS(0, KR_RO_1FDC);
    STFS(sp + 24, 3);
    STFS(sp + 28, 3);
    STFS(sp + 32, 2);
    STFS(sp + 36, 2);
    STFS(sp + 8, 1);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(sp + 20, 0);
    R(6) = gm_u8(R(30) + 841);
    BL(0x80A42BB8u, screenCullCheck__8dActor_cFRC7mVec3_cRC11sRangeDataF11sRangeDataFUc_800B56E0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(6) = gm_u8(R(30) + 841);
        R(3) = R(30);
        R(4) = R(31);
        R(5) = sp + 24;
        BL(0x80A42BD4u, hle_outOfZone__13dStageActor_cF7Point3dPfUc);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) skip_80A42BE4 = 1;
    }
    if (!skip_80A42BE4) {
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x80A42C00: (by use) calls fn_80096F60, isFoot, checkHead, checkWallEnm; 1 call to the row's own */
static void kr_f2C00(GM_CTX) {
    I2_FN(0x80A42C00u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0);
    NV_R(30, R(3));
    BL(0x80A42C28u, hle_fn_80096F60);
    R(3) = R(30) + 492;
    BL(0x80A42C30u, isFoot__5dBc_cFv_80070CB0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        NV_R(31, R(31) | 0x1u);
        LFS(0, KR_RO_1FD4);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(3) = R(30) + 492;
    R(4) = 0;
    BL(0x80A42C54u, checkHead__5dBc_cFUl_8006EF40);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, R(31) | 0x2u);
    }
    LFS(2, R(30) + 568);
    R(3) = 0x80AD0000u;
    LFS(1, R(30) + AC_POS_X);
    LFS(0, KR_RO_1FD4);
    FS(1, F(1) - F(2));
    cr_fcmp(ctx, 0, F(1), F(0));
    R(0) = ctx->cr;
    R(3) = 0x80430000u;
    NV_R(28, rotl32(R(0), 1) & 0x1u);
    R(0) = 0x43300000u;
    R(3) = D_8042C1A0;
    R(5) = 0x80AD0000u;
    R(6) = gm_u8(R(3) + R(28));
    R(3) = R(30) + 492;
    gm_set_u32(sp + 16, R(0));
    R(4) = sp + 8;
    R(0) = (uint32_t)(int8_t)R(6);
    { uint32_t ea_ = KR_RO_2018; FU(1) = ld64(base, ea_); }
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(0));
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    FS(0, F(0) - F(1));
    STFS(sp + 8, 0);
    BL(0x80A42CC0u, checkWallEnm__5dBc_cFPf_80072CB0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, R(31) | 0x4u);
    }
    R(3) = 0x80430000u;
    R(0) = 0x43300000u;
    R(5) = R(28) ^ 0x1u;
    R(4) = 0x80AD0000u;
    R(3) = D_8042C1A0;
    gm_set_u32(sp + 24, R(0));
    R(0) = gm_u8(R(3) + R(5));
    R(3) = R(30) + 492;
    { uint32_t ea_ = KR_RO_2018; FU(1) = ld64(base, ea_); }
    R(4) = sp + 8;
    R(0) = (uint32_t)(int8_t)R(0);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(0));
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    FS(0, F(0) - F(1));
    STFS(sp + 8, 0);
    BL(0x80A42D14u, checkWallEnm__5dBc_cFPf_80072CB0);
    R(5) = gm_u32(R(30) + 628);
    R(0) = R(29) | R(3);
    R(4) = 0x80AD0000u;
    R(3) = R(30);
    R(0) = R(5) | R(0);
    LFS(1, KR_RO_1FC0);
    gm_set_u32(R(30) + 628, R(0));
    R(4) = R(30) + 172;
    BL(0x80A42D38u, hle_fn_3_9FF90);
    R(3) = R(31);
}

/* 0x80A42D60: (by use) calls DoStuffAndMarkDead, checkLiquidImmersion */
static void kr_f2D60(GM_CTX) {
    R(0) = gm_u32(R(3) + 4);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        hle_DoStuffAndMarkDead(ctx, base); return;
    }
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 2)) return;
    hle_checkLiquidImmersion__5dEn_cFP7Point2df(ctx, base); return;
}

/* 0x80A42D7C: (by use) no calls */
static void kr_f2D7C(GM_CTX) {
}

/* 0x80A42D80: (by use) calls getCurrentFrame__Q23m3d6banm_cFv, createEffect; 1 call to the row's own */
static void kr_f2D80(GM_CTX) {
    I2_FN(0x80A42D80u);
    gptr sp = gm_frame_sp;
    int skip_80A42DFC = 0;
    int skip_80A42E40 = 0;
    NV_R(31, KR_RO_1F08);
    NV_R(29, R(3));
    R(0) = gm_u16(R(3) + 2162);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        NV_R(30, 0);
        R(3) = R(3) + 1804;
        BL(0x80A42DBCu, hle_getCurrentFrame__Q23m3d6banm_cFv);
        LFS(0, KR_RO_2038);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(29) + 1804;
            BL(0x80A42DD0u, hle_getCurrentFrame__Q23m3d6banm_cFv);
            LFS(0, KR_RO_203C);
            cr_fcmp(ctx, 0, F(0), F(1));
            if (!CR_BIT(ctx, 2)) skip_80A42DFC = 1;
        }
        if (!skip_80A42DFC) {
            LFS(0, R(29) + 1872);
            NV_R(30, 1);
            STFS(sp + 20, 0);
            LFS(0, R(29) + 1876);
            STFS(sp + 24, 0);
            LFS(0, R(29) + 1880);
            STFS(sp + 28, 0);
            skip_80A42E40 = 1;
        }
        if (!skip_80A42E40) {
            R(3) = R(29) + 1804;
            BL(0x80A42E04u, hle_getCurrentFrame__Q23m3d6banm_cFv);
            LFS(0, KR_RO_1FD4);
            cr_fcmp(ctx, 0, F(0), F(1));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(29) + 1804;
                BL(0x80A42E18u, hle_getCurrentFrame__Q23m3d6banm_cFv);
                LFS(0, KR_RO_2040);
                cr_fcmp(ctx, 0, F(0), F(1));
                if (!CR_BIT(ctx, 2)) skip_80A42E40 = 1;
            }
            if (!skip_80A42E40) {
                LFS(0, R(29) + 1860);
                NV_R(30, 1);
                STFS(sp + 20, 0);
                LFS(0, R(29) + 1864);
                STFS(sp + 24, 0);
                LFS(0, R(29) + 1868);
                STFS(sp + 28, 0);
            }
        }
        R(3) = R(29);
        R(4) = sp + 20;
        BL(0x80A42E4Cu, hle_fn_3_9FD80);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
            if (!CR_BIT(ctx, 2)) {
                LFS(0, KR_RO_2004);
                R(3) = 0x80AF0000u;
                STFS(sp + 8, 0);
                R(3) = KR_DATA_55E0;
                R(5) = sp + 20;
                R(7) = sp + 8;
                STFS(sp + 12, 0);
                R(4) = 0;
                R(6) = 0;
                STFS(sp + 16, 0);
                BL(0x80A42E88u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
            }
        }
    }
}

/* 0x80A42EB0: (by use) calls createEffect */
static void kr_f2EB0(GM_CTX) {
    I2_FN(0x80A42EB0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    LFS(0, KR_RO_1FE0);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 20, 2);
    STFS(sp + 24, 1);
    STFS(sp + 28, 0);
    R(0) = gm_u16(R(3) + 2162);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80AD0000u;
        R(3) = 0x80AF0000u;
        LFS(0, KR_RO_2044);
        R(3) = KR_DATA_55E0;
        STFS(sp + 8, 0);
        R(5) = sp + 20;
        R(7) = sp + 8;
        R(4) = 0;
        STFS(sp + 12, 0);
        R(6) = 0;
        STFS(sp + 16, 0);
        BL(0x80A42F14u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    } else {
        R(3) = 0x80AF0000u;
        R(5) = sp + 20;
        R(3) = KR_DATA_55E0;
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        BL(0x80A42F34u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    }
}

/* 0x80A42F50: (by use) no calls */
static void kr_f2F50(GM_CTX) {
    R(5) = (uint32_t)((int32_t)R(4) * 12);
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(4) = R(3) + R(0);
    R(5) = R(3) + R(5);
    LFS(1, R(4) + 2076);
    LFS(2, R(5) + 1968);
    cr_fcmp(ctx, 0, F(2), F(1));
    if (CR_BIT(ctx, 0)) {
        LFS(0, R(3) + 2108);
        FS(2, F(2) + F(0));
        cr_fcmp(ctx, 0, F(2), F(1));
        if (CR_BIT(ctx, 1)) {
            FU(2) = FU(1);
        }
    } else {
        if (CR_BIT(ctx, 1)) {
            LFS(0, R(3) + 2108);
            FS(2, F(2) - F(0));
            cr_fcmp(ctx, 0, F(2), F(1));
            if (CR_BIT(ctx, 0)) {
                FU(2) = FU(1);
            }
        }
    }
    STFS(R(5) + 1968, 2);
}

/* 0x80A42FB0: (by use) no calls */
static void kr_f2FB0(GM_CTX) {
    R(0) = (uint32_t)((int32_t)R(4) * 12);
    LFS(2, R(3) + 2112);
    LFS(0, R(3) + 280);
    R(3) = R(3) + R(0);
    LFS(1, R(3) + 1972);
    FS(1, F(2) + F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        FU(1) = FU(0);
    }
    STFS(R(3) + 1972, 1);
}

/* 0x80A42FE0: (by use) calls createChild */
static void kr_f2FE0(GM_CTX) {
    R(4) = R(3);
    R(3) = 165;
    R(0) = gm_u8(R(4) + 840);
    R(6) = R(4) + 1884;
    R(7) = gm_u8(R(4) + 2166);
    R(8) = 0;
    R(5) = gm_u16(R(4) + 2162);
    R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
    R(9) = rotl32(R(7), 8) & 0xFFFFFF00u;
    R(7) = 0;
    R(0) = R(5) | R(0);
    R(5) = R(9) | R(0);
    hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc(ctx, base); return;
}

/* 0x80A43020: (by use) calls fn_801625B0 */
static void kr_f3020(GM_CTX) {
    I2_FN(0x80A43020u);
    BL(0x80A43030u, hle_fn_801625B0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    }
}

/* 0x80A43050: (by use) calls fn_800665A0; 4 virtual / pointer calls */
static void kr_f3050(GM_CTX) {
    I2_FN(0x80A43050u);
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(3) = gm_u32(D_80429D40);
    BL(0x80A43070u, fn_800665A0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(31) + 2142);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A43098u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = KR_BSS_75A8;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A430B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(31) + 916);
                R(3) = R(31) + 916;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A430D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = KR_BSS_75E8;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A430ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    return;
                }
            }
            R(4) = 1;
            R(3) = 0;
            R(0) = 2048;
            gm_set_u16(R(31) + 2142, R(4));
            gm_set_u32(R(31) + 2144, R(3));
            gm_set_u32(R(31) + 2148, R(0));
        }
    }
}

/* 0x80A43130: (by use) no calls */
static void kr_f3130(GM_CTX) {
    R(0) = gm_u16(R(3) + 2142);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) return;
    R(4) = gm_u32(R(3) + 2148);
    R(0) = R(4) - 32;
    gm_set_u32(R(3) + 2148, R(0));
    cr_cmp_u(ctx, 0, R(0), 0x80u);
    if (!CR_BIT(ctx, 1)) {
        R(0) = 128;
        gm_set_u32(R(3) + 2148, R(0));
    }
    R(6) = gm_u32(R(3) + 2148);
    R(0) = 0x10000u;
    R(4) = gm_u32(R(3) + 2144);
    R(7) = (uint32_t)gm_s16(R(3) + 2140);
    R(5) = (uint32_t)(int16_t)R(6);
    R(4) = R(4) + R(6);
    gm_set_u32(R(3) + 2144, R(4));
    R(5) = R(7) + R(5);
    cr_cmp_u(ctx, 0, R(4), R(0));
    gm_set_u16(R(3) + 2140, R(5));
    if (CR_BIT(ctx, 0)) return;
    R(0) = 0;
    gm_set_u32(R(3) + 2144, R(0));
    gm_set_u16(R(3) + 2140, R(0));
    gm_set_u16(R(3) + 2142, R(0));
}

/* 0x80A431A0: initializeState_Walk (daEnKanon_c::StateID_Walk) */
static void kr_initializeState_Walk(GM_CTX) {
    I2_FN(0x80A431A0u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x80A431BCu, hle_fn_3_9FC60);
    R(0) = gm_u8(R(31) + 840);
    R(4) = 0x80AD0000u;
    R(3) = 0x80AD0000u;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = KR_RO_1F20;
    LFS(1, R(4) + R(0));
    LFS(0, KR_RO_1FD4);
    STFS(R(31) + AC_SPEED_X, 1);
    STFS(R(31) + 2104, 0);
}

/* 0x80A43200: finalizeState_Walk (daEnKanon_c::StateID_Walk) */
static void kr_finalizeState_Walk(GM_CTX) {
}

/* 0x80A43210: executeState_Walk (daEnKanon_c::StateID_Walk) */
static void kr_executeState_Walk(GM_CTX) {
    I2_FN(0x80A43210u);
    int skip_80A43308 = 0;
    int skip_80A43310 = 0;
    int skip_80A43318 = 0;
    NV_R(30, KR_RO_1F08);
    NV_R(29, R(3));
    BL(0x80A43240u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x80A43248u, hle_doSpriteMovement);
    LFS(1, R(29) + 568);
    R(3) = R(29);
    LFS(0, R(29) + AC_POS_X);
    FS(31, F(0) - F(1));
    BL(0x80A4325Cu, hle_fn_3_9FE30);
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    NV_R(31, R(3));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(29) + 2158);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) skip_80A43318 = 1;
        if (!skip_80A43318) {
            R(0) = gm_u16(R(29) + 2156);
            R(3) = 0;
            gm_set_u16(R(29) + 2158, R(3));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) skip_80A43308 = 1;
            if (!skip_80A43308) {
                LFS(0, R(29) + 184);
                R(3) = R(29) + 492;
                STFS(R(29) + AC_POS_X, 0);
                BL(0x80A432DCu, checkFootEnm__5dBc_cFv_80072BC0);
                R(0) = gm_u32(R(29) + 2128);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) skip_80A43310 = 1;
                if (!skip_80A43310) {
                    R(12) = gm_u32(R(29) + FB_VTABLE);
                    R(4) = 0x80B10000u;
                    R(3) = R(29);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = KR_BSS_75E8;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A43304u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    skip_80A43310 = 1;
                }
            }
        }
    }
    if (!skip_80A43308 && !skip_80A43310 && !skip_80A43318) {
        R(0) = gm_u8(R(29) + 840);
        R(4) = 0;
        LFS(1, R(29) + 1088);
        R(5) = 1;
        LFS(0, KR_RO_1FD4);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = KR_RO_1F20;
        gm_set_u16(R(29) + 2158, R(5));
        LFS(2, R(3) + R(0));
        cr_fcmp(ctx, 0, F(1), F(0));
        gm_set_u32(R(29) + 2128, R(4));
        gm_set_u16(R(29) + 2156, R(4));
        STFS(R(29) + AC_SPEED_X, 2);
        if (CR_BIT(ctx, 2)) skip_80A43318 = 1;
        if (!skip_80A43318) {
            gm_set_u16(R(29) + 2156, R(5));
            STFS(R(29) + 2104, 1);
            skip_80A43318 = 1;
        }
    }
    if (!skip_80A43310 && !skip_80A43318) {
        LFS(0, R(29) + 2104);
        STFS(R(29) + AC_SPEED_X, 0);
    }
    if (!skip_80A43318) {
        R(0) = 0;
        gm_set_u16(R(29) + 2156, R(0));
    }
    R(0) = R(31) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        FU(1) = FU(31) & ~0x8000000000000000ull;
        LFS(0, KR_RO_2048);
        F(1) = frsp(F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(4) = 0x80B10000u;
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 212);
            R(4) = KR_BSS_75E8;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A43354u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(12) = gm_u32(R(29) + 1356);
    R(3) = R(29) + 1356;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A43368u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x80A43370u, hle_fn_3_9FFB0);
}

/* 0x80A433A0: initializeState_Turn (daEnKanon_c::StateID_Turn) */
static void kr_initializeState_Turn(GM_CTX) {
    R(4) = 0x80430000u;
    R(0) = gm_u8(R(3) + 840);
    R(4) = D_8042C1A0;
    R(5) = 0x80AD0000u;
    R(4) = gm_u8(R(4) + R(0));
    R(0) = R(0) ^ 0x1u;
    LFS(0, KR_RO_1FD4);
    R(4) = (uint32_t)(int8_t)R(4);
    STFS(R(3) + AC_SPEED_X, 0);
    gm_set_u16(R(3) + AC_ANGLE_Y, R(4));
    gm_set_u8(R(3) + 840, R(0));
}

/* 0x80A433D0: finalizeState_Turn (daEnKanon_c::StateID_Turn) */
static void kr_finalizeState_Turn(GM_CTX) {
}

/* 0x80A433E0: executeState_Turn (daEnKanon_c::StateID_Turn) */
static void kr_executeState_Turn(GM_CTX) {
    I2_FN(0x80A433E0u);
    NV_R(31, R(3));
    BL(0x80A433F8u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A43400u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x80A43408u, hle_fn_3_9FE30);
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u16(R(31) + 2158, R(0));
    } else {
        R(0) = gm_u16(R(31) + 2158);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(0, R(31) + 184);
            R(0) = 0;
            gm_set_u16(R(31) + 2158, R(0));
            R(3) = R(31) + 492;
            STFS(R(31) + AC_POS_X, 0);
            BL(0x80A43440u, checkFootEnm__5dBc_cFv_80072BC0);
        }
    }
    R(4) = 0x80AD0000u;
    R(5) = 0x80AD0000u;
    R(3) = R(31);
    R(4) = KR_RO_1F14;
    R(5) = KR_RO_1F18;
    BL(0x80A43458u, hle_fn_80097B30);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B10000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = KR_BSS_75A8;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A4347Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(31) + 1356);
    R(3) = R(31) + 1356;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A43490u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A43498u, hle_fn_3_9FFB0);
}

/* 0x80A434B0: initializeState_FumiStop (daEnKanon_c::StateID_FumiStop) */
static void kr_initializeState_FumiStop(GM_CTX) {
    I2_FN(0x80A434B0u);
    R(4) = 0x80AD0000u;
    R(0) = 1;
    LFS(0, KR_RO_1FD4);
    R(4) = 3;
    NV_R(31, 0);
    NV_R(30, R(3));
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    gm_set_u8(R(3) + 2169, R(0));
    gm_set_u16(R(3) + 2164, R(31));
    BL(0x80A434F0u, hle_fn_3_9FC60);
    gm_set_u16(R(30) + 2140, R(31));
}

/* 0x80A43510: finalizeState_FumiStop (daEnKanon_c::StateID_FumiStop) */
static void kr_finalizeState_FumiStop(GM_CTX) {
}

/* 0x80A43520: executeState_FumiStop (daEnKanon_c::StateID_FumiStop) */
static void kr_executeState_FumiStop(GM_CTX) {
    I2_FN(0x80A43520u);
    R(4) = 0x80AD0000u;
    LFS(0, KR_RO_1FD4);
    NV_R(31, R(3));
    STFS(R(3) + AC_SPEED_X, 0);
    { uint32_t ea_ = R(3) + 1356; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A43550u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A43558u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A43560u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x80A43568u, hle_fn_3_9FE30);
    R(3) = R(31) + 1804;
    BL(0x80A43570u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = gm_u32(R(31) + 2116);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A43590u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = 0;
    gm_set_u16(R(31) + 2140, R(0));
}

/* 0x80A435B0: initializeState_Damage (daEnKanon_c::StateID_Damage) */
static void kr_initializeState_Damage(GM_CTX) {
    I2_FN(0x80A435B0u);
    R(4) = 0x80AD0000u;
    LFS(0, KR_RO_1FD4);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 2166);
    STFS(R(3) + AC_SPEED_X, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 2167);
        R(4) = KR_RO_2050;
        STFS(R(3) + AC_SPEED_Y, 0);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(1, R(4) + R(0));
        STFS(R(3) + AC_SPEED_X, 1);
        STFS(R(3) + AC_SPEED_Z, 0);
    }
    R(3) = R(31);
    R(4) = 1;
    BL(0x80A43610u, hle_fn_3_9FC60);
    R(3) = R(31) + 328;
    BL(0x80A43618u, hle_removeFromList__13ActivePhysicsFv);
    R(0) = 0;
    gm_set_u16(R(31) + 2140, R(0));
}

/* 0x80A43640: finalizeState_Damage (daEnKanon_c::StateID_Damage) */
static void kr_finalizeState_Damage(GM_CTX) {
}

/* 0x80A43650: executeState_Damage (daEnKanon_c::StateID_Damage) */
static void kr_executeState_Damage(GM_CTX) {
    I2_FN(0x80A43650u);
    NV_R(31, KR_RO_1F08);
    NV_R(30, R(3));
    BL(0x80A43674u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80A4367Cu, hle_doSpriteMovement);
    R(3) = R(30);
    BL(0x80A43684u, hle_fn_3_9FE30);
    R(0) = gm_u8(R(30) + 2166);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(1, KR_RO_1FD4);
        R(3) = R(30) + 232;
        LFS(2, KR_RO_2058);
        BL(0x80A436A0u, fn_8015F470);
        LFS(1, R(30) + AC_SPEED_X);
        LFS(0, KR_RO_2048);
        FU(1) = FU(1) & ~0x8000000000000000ull;
        F(1) = frsp(F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            LFS(0, KR_RO_1FD4);
            STFS(R(30) + AC_SPEED_X, 0);
        }
    }
    R(3) = R(30) + 1804;
    BL(0x80A436C8u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    LFS(0, KR_RO_205C);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x80A436DCu, hle_fn_3_A0210);
    }
    R(3) = R(30) + 1804;
    BL(0x80A436E4u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    LFS(0, KR_RO_1FC4);
    cr_fcmp(ctx, 0, F(0), F(1));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        BL(0x80A436F8u, hle_fn_3_A00E0);
    }
    R(3) = R(30) + 1804;
    BL(0x80A43700u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = 0x80B10000u;
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = KR_BSS_76A8;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A43724u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(30) + 1356);
    R(3) = R(30) + 1356;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A43738u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 0;
    gm_set_u16(R(30) + 2140, R(0));
}

/* 0x80A43760: initializeState_Wait (daEnKanon_c::StateID_Wait) */
static void kr_initializeState_Wait(GM_CTX) {
    R(0) = gm_u16(R(3) + 2152);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 192;
        gm_set_u16(R(3) + 2154, R(0));
        return;
    }
    R(0) = 128;
    gm_set_u16(R(3) + 2154, R(0));
}

/* 0x80A43790: finalizeState_Wait (daEnKanon_c::StateID_Wait) */
static void kr_finalizeState_Wait(GM_CTX) {
}

/* 0x80A437A0: executeState_Wait (daEnKanon_c::StateID_Wait) */
static void kr_executeState_Wait(GM_CTX) {
    I2_FN(0x80A437A0u);
    NV_R(31, KR_RO_1F08);
    NV_R(30, R(3));
    BL(0x80A437C4u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80A437CCu, hle_doSpriteMovement);
    R(3) = R(30);
    BL(0x80A437D4u, hle_fn_3_9FE30);
    R(0) = gm_u8(R(30) + 2166);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(1, KR_RO_1FD4);
        R(3) = R(30) + 232;
        LFS(2, KR_RO_2058);
        BL(0x80A437F0u, fn_8015F470);
        LFS(1, R(30) + AC_SPEED_X);
        LFS(0, KR_RO_2048);
        FU(1) = FU(1) & ~0x8000000000000000ull;
        F(1) = frsp(F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            LFS(0, KR_RO_1FD4);
            STFS(R(30) + AC_SPEED_X, 0);
        }
    }
    R(3) = gm_u16(R(30) + 2154);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(3) - 1;
        gm_set_u16(R(30) + 2154, R(0));
    } else {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = 0x80B10000u;
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = KR_BSS_76E8;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A43844u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(30) + 1356);
    R(3) = R(30) + 1356;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A43858u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A43870: initializeState_GetUp (daEnKanon_c::StateID_GetUp) */
static void kr_initializeState_GetUp(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 2168, R(0));
    gm_set_u16(R(3) + 2160, R(0));
    gm_set_u32(R(3) + 2132, R(0));
}

/* 0x80A43890: finalizeState_GetUp (daEnKanon_c::StateID_GetUp) */
static void kr_finalizeState_GetUp(GM_CTX) {
    I2_FN(0x80A43890u);
    R(4) = 0;
    NV_R(31, R(3));
    R(0) = gm_u16(R(3) + 2162);
    gm_set_u32(R(3) + 2120, R(4));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    gm_set_u16(R(3) + 2152, R(4));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(3) + 328;
        BL(0x80A438C4u, hle_ActivePhysics_AddToList);
    } else {
        R(0) = gm_u32(R(3) + 380);
        R(0) = R(0) | 0x4u;
        gm_set_u32(R(3) + 380, R(0));
    }
    R(3) = R(31);
    BL(0x80A438DCu, hle_fn_3_A0250);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A438E8u, hle_Delete__7fBase_cFv);
    }
}

/* 0x80A43900: executeState_GetUp (daEnKanon_c::StateID_GetUp) */
static void kr_executeState_GetUp(GM_CTX) {
    I2_FN(0x80A43900u);
    gptr sp = gm_frame_sp;
    int skip_80A43C08 = 0;
    int skip_80A43C20 = 0;
    NV_R(31, 0x80B10000u);
    NV_R(28, 0x80AD0000u);
    NV_R(30, R(3));
    NV_R(31, KR_BSS_7598);
    NV_R(28, KR_RO_1F08);
    BL(0x80A43934u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80A4393Cu, hle_doSpriteMovement);
    R(3) = R(30);
    BL(0x80A43944u, hle_fn_3_9FE30);
    R(3) = R(30);
    BL(0x80A4394Cu, hle_fn_3_A0250);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    LFS(31, KR_RO_1FD4);
    NV_R(29, R(3));
    NV_R(27, 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 916);
        LFS(1, R(30) + AC_POS_Y);
        LFS(0, R(3) + AC_POS_Y);
        R(12) = gm_u32(R(12) + 40);
        FS(31, F(1) - F(0));
        ctx->ctr = R(12);
        R(3) = R(3) + 916;
        { ctx->lr = 0x80A43980u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = KR_BSS_78E8;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A43998u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        NV_R(27, rotl32(R(0), 1) & 0x1u);
        CR0(ctx, R(27));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(30) + 2132);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u16(R(30) + 2162);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(30) + 328;
                    BL(0x80A439C8u, hle_ActivePhysics_AddToList);
                    R(3) = gm_u32(R(30) + 380);
                    R(0) = 1;
                    gm_set_u32(R(30) + 2120, R(0));
                    R(0) = R(3) & 0xFFFFFFFBu;
                    gm_set_u32(R(30) + 380, R(0));
                }
                R(0) = 1;
                gm_set_u32(R(30) + 2132, R(0));
            }
        }
    }
    LFS(0, KR_RO_2034);
    NV_R(26, 0);
    cr_fcmp(ctx, 0, F(31), F(0));
    if (CR_BIT(ctx, 0)) {
        cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(30) + 1804;
            BL(0x80A43A04u, hle_getCurrentFrame__Q23m3d6banm_cFv);
            LFS(0, KR_RO_2060);
            cr_fcmp(ctx, 0, F(0), F(1));
            if (CR_BIT(ctx, 2)) {
                NV_R(26, 1);
            }
        }
    } else {
        NV_R(26, 1);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(30) + 2160);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u16(R(30) + 2162);
            R(3) = 1;
            gm_set_u16(R(30) + 2160, R(3));
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            if (CR_BIT(ctx, 2)) {
                R(4) = 0x80430000u;
                R(3) = sp + 16;
                NV_R(27, gm_u32(D_80429D5C));
                R(4) = R(30) + 172;
                BL(0x80A43A58u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(27);
                R(5) = sp + 16;
                R(4) = 470;
                R(6) = 0;
                BL(0x80A43A6Cu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
            } else {
                R(4) = 0x80430000u;
                R(3) = sp + 8;
                NV_R(27, gm_u32(D_80429D5C));
                R(4) = R(30) + 172;
                BL(0x80A43A84u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(27);
                R(5) = sp + 8;
                R(4) = 467;
                R(6) = 0;
                BL(0x80A43A98u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
            }
            R(3) = R(30);
            R(4) = 2;
            BL(0x80A43AA4u, hle_fn_3_9FC60);
        }
    }
    R(3) = R(30) + 1804;
    BL(0x80A43AACu, hle_getCurrentFrame__Q23m3d6banm_cFv);
    LFS(0, KR_RO_2064);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u8(R(29) + 292, R(0));
            gm_set_u32(R(30) + 2120, R(0));
        }
    }
    R(0) = gm_u16(R(30) + 2160);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30) + 1804;
        BL(0x80A43AE4u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(30) + 2116);
            R(4) = KR_BSS_75E8;
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A43B04u; ppc_call_indirect(ctx, base, ctx->ctr); }
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(30) + 2116);
                R(4) = KR_BSS_7628;
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 16);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A43B40u; ppc_call_indirect(ctx, base, ctx->ctr); }
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(30);
                    R(4) = R(30) + 172;
                    BL(0x80A43BA4u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
                    R(0) = gm_u8(R(30) + 840);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(3));
                    if (!CR_BIT(ctx, 2)) skip_80A43C08 = 1;
                    if (!skip_80A43C08) {
                        R(3) = gm_u32(R(30) + 2116);
                        R(4) = KR_BSS_76E8;
                        R(12) = gm_u32(R(3) + 0);
                        R(12) = gm_u32(R(12) + 16);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80A43BC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(12) = gm_u32(R(30) + FB_VTABLE);
                            R(3) = R(30);
                            R(4) = gm_u32(R(30) + 2116);
                            R(12) = gm_u32(R(12) + 212);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x80A43C04u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            skip_80A43C20 = 1;
                        }
                        if (!skip_80A43C20) {
                            R(12) = gm_u32(R(30) + FB_VTABLE);
                            R(3) = R(30);
                            R(4) = KR_BSS_75A8;
                            R(12) = gm_u32(R(12) + 212);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x80A43BE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            skip_80A43C20 = 1;
                        }
                    }
                }
                if (!skip_80A43C08 && !skip_80A43C20) {
                    R(3) = R(30);
                    R(4) = R(30) + 172;
                    BL(0x80A43B54u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
                    R(0) = gm_u8(R(30) + 840);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(3));
                    if (!CR_BIT(ctx, 2)) {
                        R(12) = gm_u32(R(30) + FB_VTABLE);
                        R(3) = R(30);
                        R(4) = KR_BSS_75E8;
                        R(12) = gm_u32(R(12) + 212);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80A43B94u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        skip_80A43C20 = 1;
                    }
                    if (!skip_80A43C20) {
                        R(12) = gm_u32(R(30) + FB_VTABLE);
                        R(3) = R(30);
                        R(4) = KR_BSS_75A8;
                        R(12) = gm_u32(R(12) + 212);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80A43B78u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        skip_80A43C20 = 1;
                    }
                }
            }
            if (!skip_80A43C08 && !skip_80A43C20) {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(4) = gm_u32(R(30) + 2116);
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A43B24u; ppc_call_indirect(ctx, base, ctx->ctr); }
                skip_80A43C20 = 1;
            }
            if (!skip_80A43C20) {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(4) = KR_BSS_75E8;
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A43C20u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(30) + 2160);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + 1356);
            R(3) = R(30) + 1356;
            R(12) = gm_u32(R(12) + 28);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A43C48u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(11) = sp + 48;
}

/* 0x80A43C70: initializeState_SpinDie (daEnKanon_c::StateID_SpinDie) */
static void kr_initializeState_SpinDie(GM_CTX) {
    I2_FN(0x80A43C70u);
    gptr sp = gm_frame_sp;
    NV_R(31, KR_RO_1F08);
    NV_R(30, R(3));
    R(3) = R(3) + 328;
    BL(0x80A43C98u, hle_removeFromList__13ActivePhysicsFv);
    R(4) = KR_RO_2068;
    LFS(2, KR_RO_1FD4);
    R(5) = gm_u32(KR_RO_2068);
    R(3) = sp + 8;
    R(4) = gm_u32(KR_RO_206C);
    R(0) = gm_u8(R(30) + 2170);
    LFS(3, KR_RO_2070);
    LFS(1, KR_RO_1FD8);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, KR_RO_1FD0);
    gm_set_u32(sp + 8, R(5));
    gm_set_u32(sp + 12, R(4));
    LFS(4, R(3) + R(0));
    STFS(R(30) + AC_SPEED_X, 4);
    STFS(R(30) + AC_SPEED_Y, 3);
    STFS(R(30) + AC_SPEED_Z, 2);
    STFS(R(30) + 244, 2);
    STFS(R(30) + 248, 1);
    STFS(R(30) + 252, 2);
    STFS(R(30) + 276, 0);
}

/* 0x80A43D00: finalizeState_SpinDie (daEnKanon_c::StateID_SpinDie) */
static void kr_finalizeState_SpinDie(GM_CTX) {
}

/* 0x80A43D10: executeState_SpinDie (daEnKanon_c::StateID_SpinDie) */
static void kr_executeState_SpinDie(GM_CTX) {
    I2_FN(0x80A43D10u);
    NV_R(31, R(3));
    BL(0x80A43D28u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A43D30u, hle_doSpriteMovement);
    R(4) = 0x80AD0000u;
    R(3) = R(31);
    LFS(1, KR_RO_1FC0);
    R(4) = R(31) + 172;
    BL(0x80A43D44u, hle_fn_3_9FF90);
}

/* 0x80A43D60: initializeState_DieOther (vtable + 0x1C0) */
static void kr_initializeState_DieOther(GM_CTX) {
}

/* 0x80A43D70: finalizeState_DieOther (vtable + 0x1C8) */
static void kr_finalizeState_DieOther(GM_CTX) {
    hle_dieOther_End__5dEn_cFv(ctx, base); return;
}

/* 0x80A43D80: executeState_DieOther (vtable + 0x1C4) */
static void kr_executeState_DieOther(GM_CTX) {
}

/* 0x80A43D90: initializeState_DieFall (vtable + 0x178) */
static void kr_initializeState_DieFall(GM_CTX) {
    I2_FN(0x80A43D90u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, KR_RO_1F08);
    BL(0x80A43DB4u, hle_dieFall_Begin__5dEn_cFv);
    R(0) = 3;
    R(5) = R(31);
    R(7) = R(31);
    R(9) = R(31);
    R(6) = KR_RO_2078;
    R(8) = KR_RO_2090;
    LFS(3, KR_RO_1FDC);
    R(10) = 0;
    LFS(0, KR_RO_1FD4);
    R(4) = 0;
    R(3) = 16384;
    ctx->ctr = R(0);
    for (;;) {
        LFS(2, R(31) + AC_POS_X);
        STFS(R(5) + 1896, 2);
        LFS(1, R(6) + 0);
        LFS(2, R(31) + AC_POS_Y);
        STFS(R(5) + 1900, 2);
        FS(2, F(2) + F(3));
        LFS(4, R(31) + AC_POS_Z);
        STFS(R(5) + 1904, 4);
        STFS(R(5) + 1900, 2);
        STFS(R(5) + 1968, 1);
        R(0) = gm_u8(R(31) + 840);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(1, R(5) + 1968);
            FU(1) = FU(1) ^ 0x8000000000000000ull;
            STFS(R(5) + 1968, 1);
        }
        LFS(1, R(5) + 1968);
        STFS(R(7) + 2076, 1);
        LFS(1, R(8) + 0);
        STFS(R(5) + 1972, 1);
        LFS(1, R(6) + 4);
        STFS(R(5) + 1976, 0);
        gm_set_u16(R(9) + 2040, R(4));
        gm_set_u16(R(9) + 2042, R(3));
        gm_set_u16(R(9) + 2044, R(4));
        LFS(2, R(31) + AC_POS_X);
        STFS(R(5) + 1908, 2);
        LFS(2, R(31) + AC_POS_Y);
        STFS(R(5) + 1912, 2);
        FS(2, F(2) + F(3));
        LFS(4, R(31) + AC_POS_Z);
        STFS(R(5) + 1916, 4);
        STFS(R(5) + 1912, 2);
        STFS(R(5) + 1980, 1);
        R(0) = gm_u8(R(31) + 840);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(1, R(5) + 1980);
            FU(1) = FU(1) ^ 0x8000000000000000ull;
            STFS(R(5) + 1980, 1);
        }
        LFS(1, R(5) + 1980);
        R(6) = R(6) + 8;
        STFS(R(7) + 2080, 1);
        R(7) = R(7) + 8;
        LFS(1, R(8) + 4);
        R(8) = R(8) + 8;
        STFS(R(5) + 1984, 1);
        R(10) = R(10) + 1;
        STFS(R(5) + 1988, 0);
        R(5) = R(5) + 24;
        gm_set_u16(R(9) + 2046, R(4));
        gm_set_u16(R(9) + 2048, R(3));
        gm_set_u16(R(9) + 2050, R(4));
        R(9) = R(9) + 12;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(0) = gm_u16(R(31) + 2162);
    LFS(5, KR_RO_1FD0);
    LFS(4, KR_RO_1FD8);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    LFS(6, KR_RO_20A8);
    LFS(3, KR_RO_2008);
    LFS(2, KR_RO_1FD4);
    LFS(1, KR_RO_203C);
    LFS(0, KR_RO_20AC);
    STFS(R(31) + 2108, 6);
    STFS(R(31) + 2112, 5);
    STFS(R(31) + 280, 4);
    STFS(R(31) + 276, 5);
    STFS(R(31) + 248, 4);
    STFS(R(31) + AC_SPEED_Y, 3);
    STFS(R(31) + AC_SPEED_X, 2);
    STFS(R(31) + 792, 1);
    STFS(R(31) + 796, 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        R(3) = sp + 16;
        NV_R(30, gm_u32(D_80429D5C));
        R(4) = R(31) + 172;
        BL(0x80A43F20u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(30);
        R(5) = sp + 16;
        R(4) = 469;
        R(6) = 0;
        BL(0x80A43F34u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    } else {
        R(0) = gm_u32(R(31) + 2136);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(4) = 0x80430000u;
            R(3) = sp + 8;
            NV_R(30, gm_u32(D_80429D5C));
            R(4) = R(31) + 172;
            BL(0x80A43F58u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(30);
            R(5) = sp + 8;
            R(4) = 466;
            R(6) = 0;
            BL(0x80A43F6Cu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
        }
    }
}

/* 0x80A43F90: finalizeState_DieFall (vtable + 0x180) */
static void kr_finalizeState_DieFall(GM_CTX) {
    hle_dieFumi_End__5dEn_cFv(ctx, base); return;
}

/* 0x80A43FA0: executeState_DieFall (vtable + 0x17C) */
static void kr_executeState_DieFall(GM_CTX) {
    I2_FN(0x80A43FA0u);
    gptr sp = gm_frame_sp;
    NV_R(27, R(3));
    BL(0x80A43FC4u, hle_HandleYSpeed);
    R(3) = R(27);
    BL(0x80A43FCCu, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = 0x80AD0000u;
    NV_R(31, R(27));
    LFS(31, KR_RO_1FD4);
    NV_R(30, R(27));
    NV_R(29, R(27));
    NV_R(28, 0);
    for (;;) {
        R(5) = (uint32_t)gm_s16(R(31) + 2040);
        R(3) = R(27);
        R(4) = R(28);
        R(0) = R(5) + 2048;
        gm_set_u16(R(31) + 2040, R(0));
        R(5) = (uint32_t)gm_s16(R(31) + 2042);
        R(0) = R(5) + 1024;
        gm_set_u16(R(31) + 2042, R(0));
        BL(0x80A44008u, hle_fn_3_A01E0);
        R(3) = R(27);
        R(4) = R(28);
        BL(0x80A44014u, hle_fn_3_A0180);
        LFS(0, R(30) + 1972);
        cr_fcmp(ctx, 0, F(0), F(31));
        if (CR_BIT(ctx, 0)) {
            STFS(R(29) + 2076, 31);
        }
        LFS(1, R(30) + 1896);
        NV_R(28, R(28) + 1);
        LFS(0, R(30) + 1968);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 6);
        NV_R(31, R(31) + 6);
        NV_R(29, R(29) + 4);
        FS(0, F(1) + F(0));
        STFS(R(30) + 1896, 0);
        LFS(1, R(30) + 1900);
        LFS(0, R(30) + 1972);
        FS(0, F(1) + F(0));
        STFS(R(30) + 1900, 0);
        LFS(1, R(30) + 1904);
        LFS(0, R(30) + 1976);
        FS(0, F(1) + F(0));
        STFS(R(30) + 1904, 0);
        NV_R(30, R(30) + 12);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 32;
}

/* 0x80A44090: hitCallback_WireNet (vtable + 0x114) */
static void kr_hitCallback_WireNet(GM_CTX) {
    R(3) = 0;
}

/* 0x80A440A0: addScoreWhenHit (vtable + 0x250) (dEn_c's slot: addScoreWhenHit) */
static void kr_addScoreWhenHit(GM_CTX) {
    R(0) = gm_u16(R(3) + 2162);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) return;
    hle_addScoreWhenHit__5dEn_cFPv(ctx, base); return;
}

/* 0x80A440B0: (by use) no calls */
static void kr_f40B0(GM_CTX) {
}

/* 0x80A440C0: hitCallback_Fire (vtable + 0x130) */
static void kr_hitCallback_Fire(GM_CTX) {
    I2_FN(0x80A440C0u);
    BL(0x80A440D0u, fn_80097E50);
    R(3) = 1;
}

/* 0x80A440F0: dtor (vtable + 0x48) */
static void kr_dtor(GM_CTX) {
    I2_FN(0x80A440F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, 0x809A0000u);
        R(5) = 12;
        R(4) = D_809A2EE0;
        R(6) = 6;
        R(3) = R(3) + 1968;
        BL(0x80A44130u, __destroy_arr_802DCA98);
        R(3) = R(29) + 1896;
        R(4) = D_809A2EE0;
        R(5) = 12;
        R(6) = 6;
        BL(0x80A44144u, __destroy_arr_802DCA98);
        { uint32_t a_ = R(29); R(3) = a_ + 0x70Cu; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A44154u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(4) = 0x80170000u;
        R(3) = R(29) + 1420;
        R(4) = D_80169D20;
        R(5) = 64;
        R(6) = 6;
        BL(0x80A4416Cu, __destroy_arr_802DCA98);
        R(3) = R(29) + 1356;
        R(4) = -1;
        BL(0x80A44178u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1324;
        R(4) = -1;
        BL(0x80A44184u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x80A44190u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80A441A0u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80A441C0: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, kanon_static_init_441c0: static initialiser of daEnKanon_c: its state objects Walk 0x80B175A8, Turn 0x80B175E8, FumiStop 0x80B17628, Damage 0x80B17668, Wait 0x80B176A8, GetUp 0x80B176E8, SpinDie 0x80B17728, and the virtual states DieOther 0x80B17764 and DieFall 0x80B177A4 on dEn_c's, each named (0x80AF5A04..) and registered for destruction) */
static void kr_staticInit(GM_CTX) {
    I2_FN(0x80A441C0u);
    gptr sp = gm_frame_sp;
    NV_R(28, 0x80AF0000u);
    NV_R(29, 0x80B10000u);
    NV_R(28, KR_PROFILE);
    R(3) = KR_PTMF;
    NV_R(26, gm_u32(KR_PTMF));
    R(6) = KR_PTMF + 12;
    R(5) = KR_PTMF + 24;
    R(12) = gm_u32(KR_PTMF + 4);
    NV_R(29, KR_BSS_7598);
    R(11) = gm_u32(KR_PTMF + 8);
    R(4) = KR_STR_WALK;
    R(10) = gm_u32(KR_PTMF + 12);
    R(3) = KR_BSS_75A8;
    R(9) = gm_u32(KR_PTMF + 16);
    R(8) = gm_u32(KR_PTMF + 20);
    R(7) = gm_u32(KR_PTMF + 24);
    R(6) = gm_u32(KR_PTMF + 28);
    R(0) = gm_u32(KR_PTMF + 32);
    gm_set_u32(sp + 296, R(26));
    gm_set_u32(sp + 300, R(12));
    gm_set_u32(sp + 304, R(11));
    gm_set_u32(sp + 308, R(10));
    gm_set_u32(sp + 312, R(9));
    gm_set_u32(sp + 316, R(8));
    gm_set_u32(sp + 320, R(7));
    gm_set_u32(sp + 324, R(6));
    gm_set_u32(sp + 328, R(0));
    BL(0x80A44244u, hle___ct__12dStateBase_cFPCc);
    NV_R(31, 0x80AF0000u);
    R(3) = KR_BSS_75A8;
    NV_R(26, gm_u32(sp + 320));
    NV_R(31, KR_DATA_5B44);
    R(12) = gm_u32(sp + 324);
    NV_R(30, 0x80A40000u);
    R(11) = gm_u32(sp + 328);
    R(4) = D_80A448D0;
    R(10) = gm_u32(sp + 308);
    R(5) = KR_BSS_7598;
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
    gm_set_u32(KR_BSS_75A8, R(31));
    gm_set_u32(KR_BSS_75B4, R(26));
    gm_set_u32(KR_BSS_75B8, R(12));
    gm_set_u32(KR_BSS_75BC, R(11));
    gm_set_u32(KR_BSS_75C0, R(10));
    gm_set_u32(KR_BSS_75C4, R(9));
    gm_set_u32(KR_BSS_75C8, R(8));
    gm_set_u32(KR_BSS_75CC, R(7));
    gm_set_u32(KR_BSS_75D0, R(6));
    gm_set_u32(KR_BSS_75D4, R(0));
    BL(0x80A442ACu, __register_global_object_809A2E40);
    R(3) = KR_PTMF + 36;
    R(6) = KR_PTMF + 48;
    R(5) = KR_PTMF + 60;
    NV_R(26, gm_u32(KR_PTMF + 36));
    R(12) = gm_u32(KR_PTMF + 40);
    R(4) = KR_STR_TURN;
    R(11) = gm_u32(KR_PTMF + 44);
    R(3) = KR_BSS_75E8;
    R(10) = gm_u32(KR_PTMF + 48);
    R(9) = gm_u32(KR_PTMF + 52);
    R(8) = gm_u32(KR_PTMF + 56);
    R(7) = gm_u32(KR_PTMF + 60);
    R(6) = gm_u32(KR_PTMF + 64);
    R(0) = gm_u32(KR_PTMF + 68);
    gm_set_u32(sp + 260, R(26));
    gm_set_u32(sp + 264, R(12));
    gm_set_u32(sp + 268, R(11));
    gm_set_u32(sp + 272, R(10));
    gm_set_u32(sp + 276, R(9));
    gm_set_u32(sp + 280, R(8));
    gm_set_u32(sp + 284, R(7));
    gm_set_u32(sp + 288, R(6));
    gm_set_u32(sp + 292, R(0));
    BL(0x80A4430Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = KR_BSS_75E8;
    NV_R(26, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = D_80A448D0;
    R(11) = gm_u32(sp + 292);
    R(5) = KR_BSS_75D8;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
    gm_set_u32(KR_BSS_75E8, R(31));
    gm_set_u32(KR_BSS_75F4, R(26));
    gm_set_u32(KR_BSS_75F8, R(12));
    gm_set_u32(KR_BSS_75FC, R(11));
    gm_set_u32(KR_BSS_7600, R(10));
    gm_set_u32(KR_BSS_7604, R(9));
    gm_set_u32(KR_BSS_7608, R(8));
    gm_set_u32(KR_BSS_760C, R(7));
    gm_set_u32(KR_BSS_7610, R(6));
    gm_set_u32(KR_BSS_7614, R(0));
    BL(0x80A44368u, __register_global_object_809A2E40);
    R(3) = KR_PTMF + 72;
    R(6) = KR_PTMF + 84;
    R(5) = KR_PTMF + 96;
    NV_R(26, gm_u32(KR_PTMF + 72));
    R(12) = gm_u32(KR_PTMF + 76);
    R(4) = KR_STR_FUMISTOP;
    R(11) = gm_u32(KR_PTMF + 80);
    R(3) = KR_BSS_7628;
    R(10) = gm_u32(KR_PTMF + 84);
    R(9) = gm_u32(KR_PTMF + 88);
    R(8) = gm_u32(KR_PTMF + 92);
    R(7) = gm_u32(KR_PTMF + 96);
    R(6) = gm_u32(KR_PTMF + 100);
    R(0) = gm_u32(KR_PTMF + 104);
    gm_set_u32(sp + 224, R(26));
    gm_set_u32(sp + 228, R(12));
    gm_set_u32(sp + 232, R(11));
    gm_set_u32(sp + 236, R(10));
    gm_set_u32(sp + 240, R(9));
    gm_set_u32(sp + 244, R(8));
    gm_set_u32(sp + 248, R(7));
    gm_set_u32(sp + 252, R(6));
    gm_set_u32(sp + 256, R(0));
    BL(0x80A443C8u, hle___ct__12dStateBase_cFPCc);
    R(3) = KR_BSS_7628;
    NV_R(26, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = D_80A448D0;
    R(11) = gm_u32(sp + 256);
    R(5) = KR_BSS_7618;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(KR_BSS_7628, R(31));
    gm_set_u32(KR_BSS_7634, R(26));
    gm_set_u32(KR_BSS_7638, R(12));
    gm_set_u32(KR_BSS_763C, R(11));
    gm_set_u32(KR_BSS_7640, R(10));
    gm_set_u32(KR_BSS_7644, R(9));
    gm_set_u32(KR_BSS_7648, R(8));
    gm_set_u32(KR_BSS_764C, R(7));
    gm_set_u32(KR_BSS_7650, R(6));
    gm_set_u32(KR_BSS_7654, R(0));
    BL(0x80A44424u, __register_global_object_809A2E40);
    R(3) = KR_PTMF + 108;
    R(6) = KR_PTMF + 120;
    R(5) = KR_PTMF + 132;
    NV_R(26, gm_u32(KR_PTMF + 108));
    R(12) = gm_u32(KR_PTMF + 112);
    R(4) = KR_STR_DAMAGE;
    R(11) = gm_u32(KR_PTMF + 116);
    R(3) = KR_BSS_7668;
    R(10) = gm_u32(KR_PTMF + 120);
    R(9) = gm_u32(KR_PTMF + 124);
    R(8) = gm_u32(KR_PTMF + 128);
    R(7) = gm_u32(KR_PTMF + 132);
    R(6) = gm_u32(KR_PTMF + 136);
    R(0) = gm_u32(KR_PTMF + 140);
    gm_set_u32(sp + 188, R(26));
    gm_set_u32(sp + 192, R(12));
    gm_set_u32(sp + 196, R(11));
    gm_set_u32(sp + 200, R(10));
    gm_set_u32(sp + 204, R(9));
    gm_set_u32(sp + 208, R(8));
    gm_set_u32(sp + 212, R(7));
    gm_set_u32(sp + 216, R(6));
    gm_set_u32(sp + 220, R(0));
    BL(0x80A44484u, hle___ct__12dStateBase_cFPCc);
    R(3) = KR_BSS_7668;
    NV_R(26, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = D_80A448D0;
    R(11) = gm_u32(sp + 220);
    R(5) = KR_BSS_7658;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(KR_BSS_7668, R(31));
    gm_set_u32(KR_BSS_7674, R(26));
    gm_set_u32(KR_BSS_7678, R(12));
    gm_set_u32(KR_BSS_767C, R(11));
    gm_set_u32(KR_BSS_7680, R(10));
    gm_set_u32(KR_BSS_7684, R(9));
    gm_set_u32(KR_BSS_7688, R(8));
    gm_set_u32(KR_BSS_768C, R(7));
    gm_set_u32(KR_BSS_7690, R(6));
    gm_set_u32(KR_BSS_7694, R(0));
    BL(0x80A444E0u, __register_global_object_809A2E40);
    R(3) = KR_PTMF + 144;
    R(6) = KR_PTMF + 156;
    R(5) = KR_PTMF + 168;
    NV_R(26, gm_u32(KR_PTMF + 144));
    R(12) = gm_u32(KR_PTMF + 148);
    R(4) = KR_STR_WAIT;
    R(11) = gm_u32(KR_PTMF + 152);
    R(3) = KR_BSS_76A8;
    R(10) = gm_u32(KR_PTMF + 156);
    R(9) = gm_u32(KR_PTMF + 160);
    R(8) = gm_u32(KR_PTMF + 164);
    R(7) = gm_u32(KR_PTMF + 168);
    R(6) = gm_u32(KR_PTMF + 172);
    R(0) = gm_u32(KR_PTMF + 176);
    gm_set_u32(sp + 152, R(26));
    gm_set_u32(sp + 156, R(12));
    gm_set_u32(sp + 160, R(11));
    gm_set_u32(sp + 164, R(10));
    gm_set_u32(sp + 168, R(9));
    gm_set_u32(sp + 172, R(8));
    gm_set_u32(sp + 176, R(7));
    gm_set_u32(sp + 180, R(6));
    gm_set_u32(sp + 184, R(0));
    BL(0x80A44540u, hle___ct__12dStateBase_cFPCc);
    R(3) = KR_BSS_76A8;
    NV_R(26, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = D_80A448D0;
    R(11) = gm_u32(sp + 184);
    R(5) = KR_BSS_7698;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(KR_BSS_76A8, R(31));
    gm_set_u32(KR_BSS_76B4, R(26));
    gm_set_u32(KR_BSS_76B8, R(12));
    gm_set_u32(KR_BSS_76BC, R(11));
    gm_set_u32(KR_BSS_76C0, R(10));
    gm_set_u32(KR_BSS_76C4, R(9));
    gm_set_u32(KR_BSS_76C8, R(8));
    gm_set_u32(KR_BSS_76CC, R(7));
    gm_set_u32(KR_BSS_76D0, R(6));
    gm_set_u32(KR_BSS_76D4, R(0));
    BL(0x80A4459Cu, __register_global_object_809A2E40);
    R(3) = KR_PTMF + 180;
    R(6) = KR_PTMF + 192;
    R(5) = KR_PTMF + 204;
    NV_R(26, gm_u32(KR_PTMF + 180));
    R(12) = gm_u32(KR_PTMF + 184);
    R(4) = KR_STR_GETUP;
    R(11) = gm_u32(KR_PTMF + 188);
    R(3) = KR_BSS_76E8;
    R(10) = gm_u32(KR_PTMF + 192);
    R(9) = gm_u32(KR_PTMF + 196);
    R(8) = gm_u32(KR_PTMF + 200);
    R(7) = gm_u32(KR_PTMF + 204);
    R(6) = gm_u32(KR_PTMF + 208);
    R(0) = gm_u32(KR_PTMF + 212);
    gm_set_u32(sp + 116, R(26));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80A445FCu, hle___ct__12dStateBase_cFPCc);
    R(3) = KR_BSS_76E8;
    NV_R(26, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = D_80A448D0;
    R(11) = gm_u32(sp + 148);
    R(5) = KR_BSS_76D8;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(KR_BSS_76E8, R(31));
    gm_set_u32(KR_BSS_76F4, R(26));
    gm_set_u32(KR_BSS_76F8, R(12));
    gm_set_u32(KR_BSS_76FC, R(11));
    gm_set_u32(KR_BSS_7700, R(10));
    gm_set_u32(KR_BSS_7704, R(9));
    gm_set_u32(KR_BSS_7708, R(8));
    gm_set_u32(KR_BSS_770C, R(7));
    gm_set_u32(KR_BSS_7710, R(6));
    gm_set_u32(KR_BSS_7714, R(0));
    BL(0x80A44658u, __register_global_object_809A2E40);
    R(3) = KR_PTMF + 216;
    R(6) = KR_PTMF + 228;
    R(5) = KR_PTMF + 240;
    NV_R(26, gm_u32(KR_PTMF + 216));
    R(12) = gm_u32(KR_PTMF + 220);
    R(4) = KR_STR_SPINDIE;
    R(11) = gm_u32(KR_PTMF + 224);
    R(3) = KR_BSS_7728;
    R(10) = gm_u32(KR_PTMF + 228);
    R(9) = gm_u32(KR_PTMF + 232);
    R(8) = gm_u32(KR_PTMF + 236);
    R(7) = gm_u32(KR_PTMF + 240);
    R(6) = gm_u32(KR_PTMF + 244);
    R(0) = gm_u32(KR_PTMF + 248);
    gm_set_u32(sp + 80, R(26));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A446B8u, hle___ct__12dStateBase_cFPCc);
    R(3) = KR_BSS_7728;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = D_80A448D0;
    R(11) = gm_u32(sp + 112);
    R(5) = KR_BSS_7718;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(KR_BSS_7728, R(31));
    gm_set_u32(KR_BSS_7734, R(26));
    gm_set_u32(KR_BSS_7738, R(12));
    gm_set_u32(KR_BSS_773C, R(11));
    gm_set_u32(KR_BSS_7740, R(10));
    gm_set_u32(KR_BSS_7744, R(9));
    gm_set_u32(KR_BSS_7748, R(8));
    gm_set_u32(KR_BSS_774C, R(7));
    gm_set_u32(KR_BSS_7750, R(6));
    gm_set_u32(KR_BSS_7754, R(0));
    BL(0x80A44714u, __register_global_object_809A2E40);
    R(5) = KR_DATA_59BC;
    R(4) = KR_DATA_59C8;
    R(3) = KR_DATA_59D4;
    R(11) = gm_u32(KR_DATA_59BC);
    R(10) = gm_u32(KR_DATA_59C0);
    NV_R(27, KR_STR_DIEOTHER);
    R(9) = gm_u32(KR_DATA_59C4);
    R(8) = gm_u32(KR_DATA_59C8);
    R(7) = gm_u32(KR_DATA_59CC);
    R(6) = gm_u32(KR_DATA_59D0);
    R(5) = gm_u32(KR_DATA_59D4);
    R(4) = gm_u32(KR_DATA_59D8);
    R(0) = gm_u32(KR_DATA_59DC);
    gm_set_u32(sp + 44, R(11));
    gm_set_u32(sp + 48, R(10));
    gm_set_u32(sp + 52, R(9));
    gm_set_u32(sp + 56, R(8));
    gm_set_u32(sp + 60, R(7));
    gm_set_u32(sp + 64, R(6));
    gm_set_u32(sp + 68, R(5));
    gm_set_u32(sp + 72, R(4));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A44770u, hle_fn_3_A1BD0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = KR_BSS_7764;
    BL(0x80A44780u, hle___ct__12dStateBase_cFPCc);
    R(3) = KR_BSS_7764;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    NV_R(30, 0x80AF0000u);
    R(11) = gm_u32(sp + 76);
    NV_R(30, KR_DATA_5B10);
    R(10) = gm_u32(sp + 56);
    NV_R(31, 0x80A40000u);
    R(9) = gm_u32(sp + 60);
    R(4) = D_80A44930;
    R(8) = gm_u32(sp + 64);
    R(5) = KR_BSS_7758;
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(KR_BSS_7770, R(27));
    gm_set_u32(KR_BSS_7774, R(12));
    gm_set_u32(KR_BSS_7778, R(11));
    gm_set_u32(KR_BSS_777C, R(10));
    gm_set_u32(KR_BSS_7780, R(9));
    gm_set_u32(KR_BSS_7784, R(8));
    gm_set_u32(KR_BSS_7788, R(7));
    gm_set_u32(KR_BSS_778C, R(6));
    gm_set_u32(KR_BSS_7790, R(0));
    gm_set_u32(KR_BSS_7764, R(30));
    gm_set_u32(KR_BSS_7794, R(26));
    BL(0x80A447ECu, __register_global_object_809A2E40);
    R(5) = KR_DATA_59E0;
    R(4) = KR_DATA_59EC;
    R(3) = KR_DATA_59F8;
    R(11) = gm_u32(KR_DATA_59E0);
    R(10) = gm_u32(KR_DATA_59E4);
    NV_R(27, KR_STR_DIEFALL);
    R(9) = gm_u32(KR_DATA_59E8);
    R(8) = gm_u32(KR_DATA_59EC);
    R(7) = gm_u32(KR_DATA_59F0);
    R(6) = gm_u32(KR_DATA_59F4);
    R(5) = gm_u32(KR_DATA_59F8);
    R(4) = gm_u32(KR_DATA_59FC);
    R(0) = gm_u32(KR_DATA_5A00);
    gm_set_u32(sp + 8, R(11));
    gm_set_u32(sp + 12, R(10));
    gm_set_u32(sp + 16, R(9));
    gm_set_u32(sp + 20, R(8));
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    gm_set_u32(sp + 36, R(4));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A44848u, hle_fn_3_A1BC0);
    NV_R(28, R(3));
    R(4) = R(27);
    R(3) = KR_BSS_77A4;
    BL(0x80A44858u, hle___ct__12dStateBase_cFPCc);
    R(3) = KR_BSS_77A4;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = D_80A44930;
    R(11) = gm_u32(sp + 40);
    R(5) = KR_BSS_7798;
    R(10) = gm_u32(sp + 20);
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(KR_BSS_77B0, R(27));
    gm_set_u32(KR_BSS_77B4, R(12));
    gm_set_u32(KR_BSS_77B8, R(11));
    gm_set_u32(KR_BSS_77BC, R(10));
    gm_set_u32(KR_BSS_77C0, R(9));
    gm_set_u32(KR_BSS_77C4, R(8));
    gm_set_u32(KR_BSS_77C8, R(7));
    gm_set_u32(KR_BSS_77CC, R(6));
    gm_set_u32(KR_BSS_77D0, R(0));
    gm_set_u32(KR_BSS_77A4, R(30));
    gm_set_u32(KR_BSS_77D4, R(28));
    BL(0x80A448B8u, __register_global_object_809A2E40);
    R(11) = sp + 368;
}

/* 0x80A44990: a state's base StateID (sFStateVirtualID_c: returns StateID_DieFall__5dEn_c, 0x80357BF4) - (gm_en_enemies.c, kanon_base_state_diefall_44990: returns dEn_c::StateID_DieFall 0x80357BF4) */
static void kr_superID_DieFall(GM_CTX) {
    R(3) = D_80357BF4;
}

/* 0x80A449A0: a state's base StateID (sFStateVirtualID_c: returns StateID_DieOther__5dEn_c, 0x80357D74) - (gm_en_enemies.c, kanon_base_state_dieother_449a0: returns dEn_c::StateID_DieOther 0x80357D74) */
static void kr_superID_DieOther(GM_CTX) {
    R(3) = D_80357D74;
}

/* ================================================================== daEnKanonHead_c (krh, linked 0x80A44C90-0x80A45FEF) */

/* 0x80A44C90: the profile's build (EN_KARON_HEAD): new daEnKanonHead_c, its constructor inlined */
static void krh_build(GM_CTX) {
    I2_FN(0x80A44C90u);
    R(3) = 1504;
    BL(0x80A44CACu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A44CBCu, hle___ct__5dEn_cFv);
        R(4) = 0x80AF0000u;
        R(3) = R(31) + 1316;
        R(4) = KRH_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80A44CD0u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1344, R(0));
        R(3) = R(31) + 1348;
        BL(0x80A44CE0u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, R(31) + 1412);
        R(3) = R(30);
        BL(0x80A44CECu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = KRH_DATA_5DC0;
        gm_set_u32(R(30) + 0, R(3));
    }
    R(3) = R(31);
}

/* 0x80A44D20: create (vtable + 0x8) */
static void krh_create(GM_CTX) {
    I2_FN(0x80A44D20u);
    NV_R(31, KRH_RO_20C8);
    NV_R(30, R(3));
    BL(0x80A44D44u, hle_fn_3_A2220);
    R(3) = gm_u32(R(30) + 4);
    R(0) = R(3) & 0xFu;
    CR0(ctx, R(0));
    R(4) = rotl32(R(3), 24) & 0xFu;
    R(3) = rotl32(R(3), 28) & 0xFu;
    gm_set_u32(R(30) + 1488, R(4));
    gm_set_u8(R(30) + 840, R(3));
    gm_set_u32(R(30) + 1484, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(1, KRH_RO_2100);
        LFS(0, KRH_RO_2104);
        STFS(R(30) + AC_SCALE_X, 1);
        STFS(R(30) + AC_SCALE_Y, 1);
        STFS(R(30) + AC_SCALE_Z, 1);
        STFS(R(30) + 1480, 0);
    } else {
        LFS(1, KRH_RO_2108);
        LFS(0, KRH_RO_210C);
        STFS(R(30) + AC_SCALE_X, 1);
        STFS(R(30) + AC_SCALE_Y, 1);
        STFS(R(30) + AC_SCALE_Z, 1);
        STFS(R(30) + 1480, 0);
    }
    R(4) = R(30);
    R(3) = R(30) + 492;
    R(5) = KRH_RO_20DC;
    R(6) = KRH_RO_20E8;
    R(7) = KRH_RO_20F4;
    BL(0x80A44DB0u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    LFS(1, R(30) + 1480);
    R(5) = 0;
    LFS(0, KRH_RO_2114);
    R(0) = 1;
    FU(2) = FU(1) ^ 0x8000000000000000ull;
    LFS(1, KRH_RO_2110);
    R(4) = 0x80B10000u;
    STFS(R(30) + 800, 1);
    R(3) = R(30);
    STFS(R(30) + 804, 2);
    R(4) = KRH_BSS_7828;
    STFS(R(30) + 792, 0);
    STFS(R(30) + 796, 0);
    gm_set_u8(R(30) + 877, R(5));
    gm_set_u8(R(30) + 292, R(0));
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A44DFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A44E20: execute (vtable + 0x20) */
static void krh_execute(GM_CTX) {
    I2_FN(0x80A44E20u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A44E48u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A44E50u, hle_fn_3_A20F0);
    R(3) = 1;
}

/* 0x80A44E70: draw (vtable + 0x2C) */
static void krh_draw(GM_CTX) {
    I2_FN(0x80A44E70u);
    R(0) = gm_u8(R(3) + 292);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        { uint32_t ea_ = R(3) + 1348; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A44E98u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80A44EB0: doDelete (vtable + 0x14) */
static void krh_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80A44EC0: (by use) calls PSMTXTrans, applyRotationY, PSMTXConcat, applyRotationX, applyRotationZ, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf .. */
static void krh_f4EC0(GM_CTX) {
    I2_FN(0x80A44EC0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    LFS(0, KRH_RO_2118);
    NV_R(30, R(3));
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    FS(2, F(2) - F(0));
    LFS(1, R(3) + AC_POS_X);
    R(5) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
    R(4) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    R(3) = R(3) + 124;
    STFS(sp + 28, 1);
    STFS(sp + 36, 3);
    gm_set_u16(sp + 20, R(5));
    gm_set_u16(sp + 22, R(4));
    gm_set_u16(sp + 24, R(0));
    STFS(sp + 32, 2);
    BL(0x80A44F1Cu, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 22);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A44F30u, hle_applyRotationY__4mMtxFPs);
    NV_R(31, 0x80AD0000u);
    LFS(2, R(30) + 1480);
    LFS(1, KRH_RO_2110);
    R(3) = sp + 88;
    FU(3) = FU(1);
    BL(0x80A44F48u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 88;
    R(5) = R(3);
    BL(0x80A44F58u, PSMTXConcat_801C0540);
    R(0) = gm_u16(sp + 20);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A44F6Cu, hle_applyRotationX__4mMtxFPs);
    LFS(0, R(30) + 1480);
    R(3) = sp + 40;
    LFS(1, KRH_RO_2110);
    FU(2) = FU(0) ^ 0x8000000000000000ull;
    FU(3) = FU(1);
    BL(0x80A44F84u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x80A44F94u, PSMTXConcat_801C0540);
    R(0) = gm_u16(sp + 24);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A44FA8u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 124;
    BL(0x80A44FB4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 220;
    BL(0x80A44FC0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1348;
    R(4) = 0;
    BL(0x80A44FCCu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80A44FF0: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. */
static void krh_f4FF0(GM_CTX) {
    I2_FN(0x80A44FF0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, KRH_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80A45030u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = KRH_DATA_5B88;
    R(3) = gm_u32(D_8042A038);
    R(4) = KRH_DATA_5B98;
    R(3) = R(3) + 4;
    BL(0x80A45048u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = KRH_DATA_5BA0;
    BL(0x80A45058u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(30, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A4507Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x80A45084u, hle_sub_80064BD0);
    R(3) = R(29) + 1344;
    R(4) = KRH_DATA_5BAC;
    BL(0x80A45090u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(30));
    R(5) = sp + 8;
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80A450B4u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 20, R(31));
    R(3) = R(29) + 1412;
    R(4) = R(29) + 1348;
    R(5) = sp + 20;
    R(6) = 0;
    BL(0x80A450CCu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80AD0000u;
    R(3) = R(29) + 1348;
    LFS(1, KRH_RO_2100);
    R(4) = R(29) + 1412;
    BL(0x80A450E0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(29) + 1316;
    BL(0x80A450E8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A45110: setDeathInfo_Quake (vtable + 0x144) */
static void krh_setDeathInfo_Quake(GM_CTX) {
    I2_FN(0x80A45110u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(31, KRH_RO_20C8);
    NV_R(30, R(3));
    LFS(31, KRH_RO_2118);
    LFS(3, R(3) + AC_POS_Y);
    LFS(0, R(3) + 212);
    LFS(2, R(3) + AC_POS_X);
    LFS(1, R(3) + 208);
    FS(3, F(3) + F(0));
    LFS(0, KRH_RO_2140);
    FS(1, F(2) + F(1));
    STFS(sp + 12, 3);
    STFS(sp + 8, 1);
    STFS(sp + 16, 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = sp + 8;
        BL(0x80A45174u, SetVsHitEffect__15EffectManager_cFP7mVec3_c_800943D0);
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
        if (CR_BIT(ctx, 2)) {
            R(3) = sp + 8;
            BL(0x80A45188u, SetVsHitEffect__15EffectManager_cFP7mVec3_c_800943D0);
            LFS(31, KRH_RO_2144);
        }
    }
    R(3) = 0x80430000u;
    R(5) = R(30) + 172;
    R(3) = gm_u32(D_80429F10);
    R(4) = gm_u32(R(3) + 340);
    BL(0x80A451A0u, breakdownSE__11dEnemyMng_cFiRC7mVec3_c_800A7C60);
    R(11) = KRH_RO_2120;
    R(3) = gm_u32(KRH_RO_2120);
    R(0) = gm_u32(KRH_RO_213C);
    F(2) = frsp(F(31));
    gm_set_u32(sp + 24, R(3));
    R(6) = 0x80430000u;
    R(5) = 0x80430000u;
    R(9) = gm_u32(KRH_RO_2130);
    R(8) = gm_u32(KRH_RO_2134);
    R(7) = gm_u32(KRH_RO_2138);
    R(3) = 1;
    gm_set_u32(sp + 52, R(0));
    R(4) = gm_u8(R(30) + 840);
    R(0) = gm_u32(KRH_RO_212C);
    R(12) = gm_u32(KRH_RO_2124);
    LFS(1, D_8042C2D8);
    LFS(0, D_8042C2D0);
    gm_set_u32(sp + 36, R(0));
    LFS(3, sp + 24);
    R(0) = gm_u8(sp + 53);
    gm_set_u32(sp + 28, R(12));
    R(10) = gm_u32(KRH_RO_2128);
    gm_set_u32(sp + 32, R(10));
    gm_set_u8(R(30) + 1074, R(3));
    STFS(R(30) + 1044, 3);
    STFS(R(30) + 1048, 2);
    STFS(R(30) + 1052, 1);
    STFS(R(30) + 1056, 0);
    gm_set_u32(R(30) + 1060, R(9));
    gm_set_u32(R(30) + 1064, R(8));
    gm_set_u32(R(30) + 1068, R(7));
    gm_set_u8(R(30) + 1072, R(4));
    gm_set_u8(R(30) + 1073, R(0));
    STFS(sp + 28, 31);
    gm_set_u32(sp + 40, R(9));
    gm_set_u32(sp + 44, R(8));
    gm_set_u32(sp + 48, R(7));
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    gm_set_u8(sp + 52, R(4));
}

/* 0x80A45260: (by use) calls createEffect */
static void krh_f5260(GM_CTX) {
    I2_FN(0x80A45260u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    LFS(0, KRH_RO_2140);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 20, 2);
    STFS(sp + 24, 1);
    STFS(sp + 28, 0);
    R(0) = gm_u32(R(3) + 1484);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80AD0000u;
        R(3) = 0x80AF0000u;
        LFS(0, KRH_RO_2148);
        R(3) = KRH_DATA_5BB8;
        STFS(sp + 8, 0);
        R(5) = sp + 20;
        R(7) = sp + 8;
        R(4) = 0;
        STFS(sp + 12, 0);
        R(6) = 0;
        STFS(sp + 16, 0);
        BL(0x80A452C4u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    } else {
        R(3) = 0x80AF0000u;
        R(5) = sp + 20;
        R(3) = KRH_DATA_5BB8;
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        BL(0x80A452E4u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    }
}

/* 0x80A45300: (by use) calls cvtSndObjctPos, fn_80198660 */
static void krh_f5300(GM_CTX) {
    I2_FN(0x80A45300u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(0) = gm_u32(R(3) + 1484);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        NV_R(31, gm_u32(R(3) + 0));
        NV_R(30, gm_u32(D_80429D5C));
        R(3) = sp + 16;
        R(4) = R(5) + 172;
        BL(0x80A4533Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(30);
        R(5) = R(31);
        R(6) = sp + 16;
        R(4) = 471;
        R(7) = 0;
        BL(0x80A45354u, fn_80198660);
    } else {
        R(4) = 0x80430000u;
        NV_R(30, gm_u32(R(3) + 0));
        NV_R(31, gm_u32(D_80429D5C));
        R(3) = sp + 8;
        R(4) = R(5) + 172;
        BL(0x80A45370u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = R(30);
        R(6) = sp + 8;
        R(4) = 468;
        R(7) = 0;
        BL(0x80A45388u, fn_80198660);
    }
}

/* 0x80A453A0: (by use) calls HandleYSpeed, doSpriteMovement, checkFootEnm, checkWallEnm; 1 call to the row's own */
static void krh_f53A0(GM_CTX) {
    I2_FN(0x80A453A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80A453BCu, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A453C4u, hle_doSpriteMovement);
    LFS(1, R(31) + AC_POS_X);
    R(3) = R(31) + 492;
    LFS(0, R(31) + 1468);
    LFS(3, R(31) + AC_POS_Y);
    FS(4, F(1) + F(0));
    LFS(2, R(31) + 1472);
    LFS(1, R(31) + AC_POS_Z);
    LFS(0, R(31) + 1476);
    FS(2, F(3) + F(2));
    STFS(R(31) + AC_POS_X, 4);
    FS(0, F(1) + F(0));
    STFS(R(31) + AC_POS_Y, 2);
    STFS(R(31) + AC_POS_Z, 0);
    BL(0x80A453FCu, checkFootEnm__5dBc_cFv_80072BC0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(5) = gm_u32(R(31) + 1492);
        R(3) = 0x80AD0000u;
        LFS(0, KRH_RO_2110);
        cr_cmp_s(ctx, 0, (int32_t)R(5), 2);
        STFS(R(31) + AC_SPEED_Y, 0);
        if (CR_BIT(ctx, 0)) {
            R(3) = 0x80AD0000u;
            R(4) = (uint32_t)gm_s16(R(31) + 1500);
            LFS(0, KRH_RO_2100);
            R(0) = R(5) + 1;
            R(3) = R(4) - 256;
            gm_set_u16(R(31) + 1500, R(3));
            STFS(R(31) + AC_SPEED_Y, 0);
            gm_set_u32(R(31) + 1492, R(0));
        } else {
            R(0) = R(5) + 1;
            gm_set_u32(R(31) + 1492, R(0));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
            if (!CR_BIT(ctx, 0)) {
                R(0) = 4;
                gm_set_u32(R(31) + 1492, R(0));
            }
            R(3) = 0x80AD0000u;
            R(0) = 0;
            LFS(0, KRH_RO_2110);
            STFS(R(31) + AC_SPEED_X, 0);
            gm_set_u16(R(31) + 1500, R(0));
        }
        R(0) = gm_u32(R(31) + 1492);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
        if (!CR_BIT(ctx, 1)) {
            R(3) = R(31);
            BL(0x80A45480u, hle_fn_3_A2490);
        }
        LFS(2, R(31) + 524);
        LFS(1, R(31) + 528);
        LFS(0, R(31) + 532);
        STFS(R(31) + 1468, 2);
        STFS(R(31) + 1472, 1);
        STFS(R(31) + 1476, 0);
    } else {
        R(3) = 0x80AD0000u;
        LFS(0, KRH_RO_2110);
        STFS(R(31) + 1468, 0);
        STFS(R(31) + 1472, 0);
        STFS(R(31) + 1476, 0);
    }
    LFS(2, R(31) + 568);
    R(3) = 0x80AD0000u;
    LFS(1, R(31) + AC_POS_X);
    LFS(0, KRH_RO_2110);
    FS(1, F(1) - F(2));
    cr_fcmp(ctx, 0, F(1), F(0));
    R(0) = ctx->cr;
    NV_R(27, 0x80430000u);
    NV_R(30, rotl32(R(0), 1) & 0x1u);
    NV_R(29, 0x43300000u);
    NV_R(27, D_8042C1A0);
    NV_R(28, 0x80AD0000u);
    R(0) = gm_u8(R(27) + R(30));
    R(3) = R(31) + 492;
    gm_set_u32(sp + 16, R(29));
    R(4) = sp + 8;
    R(0) = (uint32_t)(int8_t)R(0);
    { uint32_t ea_ = KRH_RO_2150; FU(1) = ld64(base, ea_); }
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(0));
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    FS(0, F(0) - F(1));
    STFS(sp + 8, 0);
    BL(0x80A45510u, checkWallEnm__5dBc_cFPf_80072CB0);
    R(0) = R(30) ^ 0x1u;
    NV_R(30, R(3));
    R(0) = gm_u8(R(27) + R(0));
    R(3) = R(31) + 492;
    gm_set_u32(sp + 24, R(29));
    R(4) = sp + 8;
    R(0) = (uint32_t)(int8_t)R(0);
    { uint32_t ea_ = KRH_RO_2150; FU(1) = ld64(base, ea_); }
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(0));
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    FS(0, F(0) - F(1));
    STFS(sp + 8, 0);
    BL(0x80A45548u, checkWallEnm__5dBc_cFPf_80072CB0);
    R(4) = gm_u32(R(31) + 628);
    R(0) = R(30) | R(3);
    R(0) = R(4) | R(0);
    gm_set_u32(R(31) + 628, R(0));
    R(11) = sp + 64;
}

/* 0x80A45570: initializeState_DeadWait (daEnKanonHead_c::StateID_DeadWait) */
static void krh_initializeState_DeadWait(GM_CTX) {
}

/* 0x80A45580: finalizeState_DeadWait (daEnKanonHead_c::StateID_DeadWait) */
static void krh_finalizeState_DeadWait(GM_CTX) {
}

/* 0x80A45590: executeState_DeadWait (daEnKanonHead_c::StateID_DeadWait) */
static void krh_executeState_DeadWait(GM_CTX) {
}

/* 0x80A455A0: initializeState_Dead (daEnKanonHead_c::StateID_Dead) */
static void krh_initializeState_Dead(GM_CTX) {
    I2_FN(0x80A455A0u);
    NV_R(31, KRH_RO_20C8);
    NV_R(30, R(3));
    BL(0x80A455C4u, hle_GetObjectParent);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(2, R(3) + 1884);
        R(5) = KRH_RO_2158;
        STFS(R(30) + AC_POS_X, 2);
        R(4) = KRH_RO_2160;
        R(0) = gm_u8(R(30) + 840);
        LFS(3, R(3) + 1888);
        R(6) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(0, KRH_RO_2104);
        LFS(1, R(5) + R(6));
        R(0) = gm_u32(R(30) + 1488);
        FS(0, F(3) - F(0));
        STFS(R(30) + AC_POS_Y, 3);
        FS(1, F(2) + F(1));
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        LFS(4, R(4) + R(6));
        LFS(2, R(3) + 1892);
        STFS(R(30) + AC_POS_Z, 2);
        STFS(R(30) + AC_POS_X, 1);
        STFS(R(30) + AC_POS_Y, 0);
        if (!CR_BIT(ctx, 2)) {
            R(4) = KRH_RO_2168;
            LFS(4, R(4) + R(6));
        }
        LFS(2, KRH_RO_2110);
        R(4) = 0;
        LFS(3, KRH_RO_2118);
        R(0) = 1024;
        LFS(1, KRH_RO_2170);
        STFS(R(30) + AC_SPEED_X, 4);
        LFS(0, KRH_RO_2174);
        STFS(R(30) + AC_SPEED_Y, 3);
        STFS(R(30) + AC_SPEED_Z, 2);
        STFS(R(30) + 244, 2);
        STFS(R(30) + 248, 1);
        STFS(R(30) + 252, 2);
        R(3) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
        gm_set_u16(R(30) + AC_ANGLE_Y, R(3));
        gm_set_u32(R(30) + 1492, R(4));
        STFS(R(30) + 276, 0);
        gm_set_u16(R(30) + 1500, R(0));
    }
}

/* 0x80A45680: finalizeState_Dead (daEnKanonHead_c::StateID_Dead) */
static void krh_finalizeState_Dead(GM_CTX) {
}

/* 0x80A45690: executeState_Dead (daEnKanonHead_c::StateID_Dead) */
static void krh_executeState_Dead(GM_CTX) {
    I2_FN(0x80A45690u);
    NV_R(31, R(3));
    BL(0x80A456A8u, hle_fn_3_A25D0);
    R(4) = (uint32_t)gm_s16(R(31) + AC_ANGLE_X);
    R(3) = R(31);
    R(0) = (uint32_t)gm_s16(R(31) + 1500);
    R(0) = R(4) + R(0);
    gm_set_u16(R(31) + AC_ANGLE_X, R(0));
    BL(0x80A456C0u, hle_GetObjectParent);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A456D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = KRH_BSS_76E8;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A456F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = 0x80B10000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = KRH_BSS_7868;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A4571Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A45730: initializeState_Vibration (daEnKanonHead_c::StateID_Vibration) */
static void krh_initializeState_Vibration(GM_CTX) {
    R(4) = 0;
    R(0) = 32;
    gm_set_u8(R(3) + 1502, R(4));
    gm_set_u16(R(3) + 1280, R(0));
}

/* 0x80A45750: finalizeState_Vibration (daEnKanonHead_c::StateID_Vibration) */
static void krh_finalizeState_Vibration(GM_CTX) {
}

/* 0x80A45760: executeState_Vibration (daEnKanonHead_c::StateID_Vibration) */
static void krh_executeState_Vibration(GM_CTX) {
    I2_FN(0x80A45760u);
    NV_R(31, R(3));
    R(0) = gm_u16(R(3) + 1280);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A45784u, hle_fn_3_A25D0);
        R(3) = gm_u8(R(31) + 1502);
        R(4) = KRH_RO_20D8;
        R(5) = (uint32_t)gm_s16(R(31) + AC_ANGLE_X);
        R(0) = R(3) + 1;
        gm_set_u8(R(31) + 1502, R(0));
        R(0) = rotl32(R(0), 31) & 0x2u;
        R(3) = R(31);
        R(0) = (uint32_t)gm_s16(R(4) + R(0));
        R(0) = R(5) + R(0);
        gm_set_u16(R(31) + AC_ANGLE_X, R(0));
        BL(0x80A457B4u, hle_fn_3_A2530);
    } else {
        R(12) = gm_u32(R(3) + FB_VTABLE);
        R(4) = KRH_BSS_78A8;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A457D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A457E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A45800: initializeState_Search (daEnKanonHead_c::StateID_Search) */
static void krh_initializeState_Search(GM_CTX) {
}

/* 0x80A45810: finalizeState_Search (daEnKanonHead_c::StateID_Search) */
static void krh_finalizeState_Search(GM_CTX) {
}

/* 0x80A45820: executeState_Search (daEnKanonHead_c::StateID_Search) */
static void krh_executeState_Search(GM_CTX) {
    I2_FN(0x80A45820u);
    gptr sp = gm_frame_sp;
    NV_R(31, KRH_RO_20C8);
    NV_R(30, R(3));
    BL(0x80A45844u, hle_GetObjectParent);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(3, R(3) + 1888);
        LFS(4, R(3) + 1884);
        LFS(2, R(3) + 1892);
        R(3) = sp + 8;
        LFS(0, R(30) + AC_POS_Y);
        LFS(1, R(30) + AC_POS_X);
        FS(5, F(3) - F(0));
        LFS(0, KRH_RO_2110);
        FS(1, F(4) - F(1));
        STFS(sp + 20, 4);
        STFS(sp + 24, 3);
        STFS(sp + 28, 2);
        STFS(sp + 8, 1);
        STFS(sp + 12, 5);
        STFS(sp + 16, 0);
        BL(0x80A4588Cu, hle_fn_80170A00);
        LFS(2, sp + 8);
        LFS(3, KRH_RO_2118);
        LFS(1, sp + 12);
        FS(5, F(2) * F(3));
        LFS(0, sp + 16);
        FS(4, F(1) * F(3));
        LFS(2, sp + 20);
        FS(3, F(0) * F(3));
        STFS(sp + 8, 5);
        STFS(sp + 12, 4);
        LFS(1, sp + 24);
        STFS(sp + 16, 3);
        LFS(0, KRH_RO_2178);
        LFS(4, R(30) + AC_POS_X);
        LFS(3, R(30) + AC_POS_Y);
        FS(4, F(4) + F(5));
        STFS(R(30) + AC_POS_X, 4);
        FS(4, F(2) - F(4));
        LFS(2, sp + 12);
        FS(2, F(3) + F(2));
        FU(3) = FU(4) & ~0x8000000000000000ull;
        STFS(R(30) + AC_POS_Y, 2);
        FS(1, F(1) - F(2));
        F(2) = frsp(F(3));
        FU(1) = FU(1) & ~0x8000000000000000ull;
        cr_fcmp(ctx, 0, F(2), F(0));
        F(1) = frsp(F(1));
        if (CR_BIT(ctx, 0)) {
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 0)) {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(4) = 0x80B10000u;
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 212);
                R(4) = KRH_BSS_78E8;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A45920u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
        R(3) = R(30);
        BL(0x80A45928u, hle_fn_3_A2530);
        R(3) = (uint32_t)gm_s16(R(30) + AC_ANGLE_X);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(3) + 2048;
            gm_set_u16(R(30) + AC_ANGLE_X, R(0));
            R(3) = (uint32_t)(int16_t)R(0);
            R(0) = R(3) + 1024;
            cr_cmp_u(ctx, 0, R(0), 0x7FFu);
            if (!CR_BIT(ctx, 1)) {
                R(0) = 0;
                gm_set_u16(R(30) + AC_ANGLE_X, R(0));
            }
        }
    }
}

/* 0x80A45970: initializeState_SearchEnd (daEnKanonHead_c::StateID_SearchEnd) */
static void krh_initializeState_SearchEnd(GM_CTX) {
}

/* 0x80A45980: finalizeState_SearchEnd (daEnKanonHead_c::StateID_SearchEnd) */
static void krh_finalizeState_SearchEnd(GM_CTX) {
}

/* 0x80A45990: executeState_SearchEnd (daEnKanonHead_c::StateID_SearchEnd) */
static void krh_executeState_SearchEnd(GM_CTX) {
    I2_FN(0x80A45990u);
    NV_R(31, R(3));
    BL(0x80A459A8u, hle_GetObjectParent);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(3) + 1884);
        STFS(R(31) + AC_POS_X, 0);
        LFS(0, R(3) + 1888);
        STFS(R(31) + AC_POS_Y, 0);
        LFS(0, R(3) + 1892);
        STFS(R(31) + AC_POS_Z, 0);
    }
}

/* 0x80A459E0: dtor (vtable + 0x48) */
static void krh_dtor(GM_CTX) {
    I2_FN(0x80A459E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A45A14u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x80A45A20u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80A45A2Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80A45A38u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A45A48u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80A45A70: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, kanonhead_static_init_45a70: static initialiser of daEnKanonHead_c: its state objects DeadWait 0x80B177E8, Dead 0x80B17828, Vibration 0x80B17868, Search 0x80B178A8, SearchEnd 0x80B178E8, each named (0x80AF5F1C..) and registered for destruction) */
static void krh_staticInit(GM_CTX) {
    I2_FN(0x80A45A70u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80AF0000u);
    NV_R(28, 0x80B10000u);
    NV_R(29, KRH_PROFILE);
    R(3) = KRH_PTMF;
    NV_R(27, gm_u32(KRH_PTMF));
    R(6) = KRH_PTMF + 12;
    R(5) = KRH_PTMF + 24;
    R(12) = gm_u32(KRH_PTMF + 4);
    NV_R(28, KRH_BSS_77D8);
    R(11) = gm_u32(KRH_PTMF + 8);
    R(4) = KRH_STR_DEADWAIT;
    R(10) = gm_u32(KRH_PTMF + 12);
    R(3) = KRH_BSS_77E8;
    R(9) = gm_u32(KRH_PTMF + 16);
    R(8) = gm_u32(KRH_PTMF + 20);
    R(7) = gm_u32(KRH_PTMF + 24);
    R(6) = gm_u32(KRH_PTMF + 28);
    R(0) = gm_u32(KRH_PTMF + 32);
    gm_set_u32(sp + 152, R(27));
    gm_set_u32(sp + 156, R(12));
    gm_set_u32(sp + 160, R(11));
    gm_set_u32(sp + 164, R(10));
    gm_set_u32(sp + 168, R(9));
    gm_set_u32(sp + 172, R(8));
    gm_set_u32(sp + 176, R(7));
    gm_set_u32(sp + 180, R(6));
    gm_set_u32(sp + 184, R(0));
    BL(0x80A45AF4u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80AF0000u);
    R(3) = KRH_BSS_77E8;
    NV_R(27, gm_u32(sp + 176));
    NV_R(30, KRH_DATA_5FCC);
    R(12) = gm_u32(sp + 180);
    NV_R(31, 0x80A40000u);
    R(11) = gm_u32(sp + 184);
    R(4) = D_80A45E70;
    R(10) = gm_u32(sp + 164);
    R(5) = KRH_BSS_77D8;
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(KRH_BSS_77E8, R(30));
    gm_set_u32(KRH_BSS_77F4, R(27));
    gm_set_u32(KRH_BSS_77F8, R(12));
    gm_set_u32(KRH_BSS_77FC, R(11));
    gm_set_u32(KRH_BSS_7800, R(10));
    gm_set_u32(KRH_BSS_7804, R(9));
    gm_set_u32(KRH_BSS_7808, R(8));
    gm_set_u32(KRH_BSS_780C, R(7));
    gm_set_u32(KRH_BSS_7810, R(6));
    gm_set_u32(KRH_BSS_7814, R(0));
    BL(0x80A45B5Cu, __register_global_object_809A2E40);
    R(3) = KRH_PTMF + 36;
    R(6) = KRH_PTMF + 48;
    R(5) = KRH_PTMF + 60;
    NV_R(27, gm_u32(KRH_PTMF + 36));
    R(12) = gm_u32(KRH_PTMF + 40);
    R(4) = KRH_STR_DEAD;
    R(11) = gm_u32(KRH_PTMF + 44);
    R(3) = KRH_BSS_7828;
    R(10) = gm_u32(KRH_PTMF + 48);
    R(9) = gm_u32(KRH_PTMF + 52);
    R(8) = gm_u32(KRH_PTMF + 56);
    R(7) = gm_u32(KRH_PTMF + 60);
    R(6) = gm_u32(KRH_PTMF + 64);
    R(0) = gm_u32(KRH_PTMF + 68);
    gm_set_u32(sp + 116, R(27));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80A45BBCu, hle___ct__12dStateBase_cFPCc);
    R(3) = KRH_BSS_7828;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = D_80A45E70;
    R(11) = gm_u32(sp + 148);
    R(5) = KRH_BSS_7818;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(KRH_BSS_7828, R(30));
    gm_set_u32(KRH_BSS_7834, R(27));
    gm_set_u32(KRH_BSS_7838, R(12));
    gm_set_u32(KRH_BSS_783C, R(11));
    gm_set_u32(KRH_BSS_7840, R(10));
    gm_set_u32(KRH_BSS_7844, R(9));
    gm_set_u32(KRH_BSS_7848, R(8));
    gm_set_u32(KRH_BSS_784C, R(7));
    gm_set_u32(KRH_BSS_7850, R(6));
    gm_set_u32(KRH_BSS_7854, R(0));
    BL(0x80A45C18u, __register_global_object_809A2E40);
    R(3) = KRH_PTMF + 72;
    R(6) = KRH_PTMF + 84;
    R(5) = KRH_PTMF + 96;
    NV_R(27, gm_u32(KRH_PTMF + 72));
    R(12) = gm_u32(KRH_PTMF + 76);
    R(4) = KRH_STR_VIBRATION;
    R(11) = gm_u32(KRH_PTMF + 80);
    R(3) = KRH_BSS_7868;
    R(10) = gm_u32(KRH_PTMF + 84);
    R(9) = gm_u32(KRH_PTMF + 88);
    R(8) = gm_u32(KRH_PTMF + 92);
    R(7) = gm_u32(KRH_PTMF + 96);
    R(6) = gm_u32(KRH_PTMF + 100);
    R(0) = gm_u32(KRH_PTMF + 104);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A45C78u, hle___ct__12dStateBase_cFPCc);
    R(3) = KRH_BSS_7868;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = D_80A45E70;
    R(11) = gm_u32(sp + 112);
    R(5) = KRH_BSS_7858;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(KRH_BSS_7868, R(30));
    gm_set_u32(KRH_BSS_7874, R(27));
    gm_set_u32(KRH_BSS_7878, R(12));
    gm_set_u32(KRH_BSS_787C, R(11));
    gm_set_u32(KRH_BSS_7880, R(10));
    gm_set_u32(KRH_BSS_7884, R(9));
    gm_set_u32(KRH_BSS_7888, R(8));
    gm_set_u32(KRH_BSS_788C, R(7));
    gm_set_u32(KRH_BSS_7890, R(6));
    gm_set_u32(KRH_BSS_7894, R(0));
    BL(0x80A45CD4u, __register_global_object_809A2E40);
    R(3) = KRH_PTMF + 108;
    R(6) = KRH_PTMF + 120;
    R(5) = KRH_PTMF + 132;
    NV_R(27, gm_u32(KRH_PTMF + 108));
    R(12) = gm_u32(KRH_PTMF + 112);
    R(4) = KRH_STR_SEARCH;
    R(11) = gm_u32(KRH_PTMF + 116);
    R(3) = KRH_BSS_78A8;
    R(10) = gm_u32(KRH_PTMF + 120);
    R(9) = gm_u32(KRH_PTMF + 124);
    R(8) = gm_u32(KRH_PTMF + 128);
    R(7) = gm_u32(KRH_PTMF + 132);
    R(6) = gm_u32(KRH_PTMF + 136);
    R(0) = gm_u32(KRH_PTMF + 140);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A45D34u, hle___ct__12dStateBase_cFPCc);
    R(3) = KRH_BSS_78A8;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80A45E70;
    R(11) = gm_u32(sp + 76);
    R(5) = KRH_BSS_7898;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(KRH_BSS_78A8, R(30));
    gm_set_u32(KRH_BSS_78B4, R(27));
    gm_set_u32(KRH_BSS_78B8, R(12));
    gm_set_u32(KRH_BSS_78BC, R(11));
    gm_set_u32(KRH_BSS_78C0, R(10));
    gm_set_u32(KRH_BSS_78C4, R(9));
    gm_set_u32(KRH_BSS_78C8, R(8));
    gm_set_u32(KRH_BSS_78CC, R(7));
    gm_set_u32(KRH_BSS_78D0, R(6));
    gm_set_u32(KRH_BSS_78D4, R(0));
    BL(0x80A45D90u, __register_global_object_809A2E40);
    R(3) = KRH_PTMF + 144;
    R(6) = KRH_PTMF + 156;
    R(5) = KRH_PTMF + 168;
    NV_R(27, gm_u32(KRH_PTMF + 144));
    R(12) = gm_u32(KRH_PTMF + 148);
    R(4) = KRH_STR_SEARCHEND;
    R(11) = gm_u32(KRH_PTMF + 152);
    R(3) = KRH_BSS_78E8;
    R(10) = gm_u32(KRH_PTMF + 156);
    R(9) = gm_u32(KRH_PTMF + 160);
    R(8) = gm_u32(KRH_PTMF + 164);
    R(7) = gm_u32(KRH_PTMF + 168);
    R(6) = gm_u32(KRH_PTMF + 172);
    R(0) = gm_u32(KRH_PTMF + 176);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A45DF0u, hle___ct__12dStateBase_cFPCc);
    R(3) = KRH_BSS_78E8;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = D_80A45E70;
    R(10) = gm_u32(sp + 20);
    R(5) = KRH_BSS_78D8;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(KRH_BSS_78E8, R(30));
    gm_set_u32(KRH_BSS_78F4, R(29));
    gm_set_u32(KRH_BSS_78F8, R(12));
    gm_set_u32(KRH_BSS_78FC, R(11));
    gm_set_u32(KRH_BSS_7900, R(10));
    gm_set_u32(KRH_BSS_7904, R(9));
    gm_set_u32(KRH_BSS_7908, R(8));
    gm_set_u32(KRH_BSS_790C, R(7));
    gm_set_u32(KRH_BSS_7910, R(6));
    gm_set_u32(KRH_BSS_7914, R(0));
    BL(0x80A45E4Cu, __register_global_object_809A2E40);
    R(11) = sp + 224;
}

/* ================================================================== daEnKeronpa_c (krp, linked 0x80A45FF0-0x80A48F7F) */

/* 0x80A45FF0: the profile's build (EN_KERONPA): new daEnKeronpa_c, its constructor inlined */
static void krp_build(GM_CTX) {
    I2_FN(0x80A45FF0u);
    R(3) = 2648;
    BL(0x80A46004u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A46010u, hle_fn_3_A48B0);
    }
}

/* 0x80A46020: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; 1 virtual / pointer call */
static void krp_f6020(GM_CTX) {
    I2_FN(0x80A46020u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, KRP_PROFILE);
    NV_R(28, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80A46064u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = KRP_DATA_6040;
    R(3) = gm_u32(D_8042A038);
    R(4) = KRP_DATA_6058;
    R(3) = R(3) + 4;
    BL(0x80A4607Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1344, R(3));
    R(3) = R(28) + 1344;
    R(4) = KRP_DATA_6058;
    BL(0x80A4608Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 32, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 1348;
    R(4) = sp + 32;
    R(5) = R(28) + 1316;
    R(6) = 299;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A460B0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1348;
    BL(0x80A460B8u, hle_sub_80064BD0);
    R(4) = 0x80AD0000u;
    R(3) = R(28) + 1344;
    R(4) = gm_u32(KRP_RO_2188);
    BL(0x80A460C8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    R(3) = R(28) + 1412;
    R(4) = sp + 28;
    R(5) = sp + 24;
    gm_set_u32(sp + 28, R(30));
    R(6) = R(28) + 1316;
    R(7) = 0;
    BL(0x80A460E8u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(28) + 1344;
    R(4) = KRP_DATA_6058;
    BL(0x80A460F4u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1468;
    R(4) = sp + 20;
    gm_set_u32(sp + 20, R(30));
    R(5) = sp + 16;
    R(6) = R(28) + 1316;
    R(7) = 0;
    R(8) = 1;
    BL(0x80A4611Cu, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    gm_set_u32(sp + 36, R(31));
    R(3) = R(28) + 1468;
    R(4) = R(28) + 1348;
    R(5) = sp + 36;
    R(6) = 0;
    R(7) = 1;
    BL(0x80A46138u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(28) + 1348);
    R(3) = R(28) + 1348;
    R(4) = R(28) + 1468;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A46150u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80AD0000u;
    R(3) = R(28) + 1468;
    LFS(1, KRP_RO_220C);
    R(4) = 0;
    BL(0x80A46164u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(28) + 1344;
    R(4) = KRP_DATA_6060;
    BL(0x80A46170u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 1512;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(30));
    R(6) = R(28) + 1316;
    R(7) = 0;
    R(8) = 1;
    BL(0x80A46194u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    R(3) = R(28) + 1316;
    BL(0x80A4619Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A461C0: (by use) calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf */
static void krp_f61C0(GM_CTX) {
    I2_FN(0x80A461C0u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80AD0000u;
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(6) = KRP_RO_2188;
    FU(31) = FU(2);
    R(4) = gm_u32(R(6) + R(0));
    FU(30) = FU(1);
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x80A46204u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(6) = R(31);
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    BL(0x80A4621Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FU(1) = FU(30);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x80A4622Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    FU(1) = FU(31);
    R(3) = R(30) + 1412;
    BL(0x80A46238u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x80A46260: (by use) calls setFrameForEntry__Q23m3d11anmTexPat_cFfi; 1 call to the row's own */
static void krp_f6260(GM_CTX) {
    I2_FN(0x80A46260u);
    R(4) = 4;
    R(5) = 0;
    NV_R(31, KRP_RO_2188);
    NV_R(30, R(3));
    LFS(1, KRP_RO_21B0);
    LFS(2, KRP_RO_21AC);
    BL(0x80A46294u, hle_fn_3_A33F0);
    LFS(1, KRP_RO_2210);
    R(3) = R(30) + 1468;
    R(4) = 0;
    BL(0x80A462A4u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
}

/* 0x80A462C0: (by use) calls CalculateDistanceFromActorsNextPosToFurthestPlayer, Actor_GetVec3WithValuesAdded, fn_801611C0, SinFIdx__Q24nw4r4mathFf, CosFIdx__Q24nw4r4mathFf */
static void krp_f62C0(GM_CTX) {
    I2_FN(0x80A462C0u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 16;
    NV_R(30, KRP_RO_2188);
    NV_R(29, R(3));
    BL(0x80A462F4u, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(3);
        R(3) = sp + 36;
        BL(0x80A46308u, hle_Actor_GetVec3WithValuesAdded);
        R(4) = R(29);
        R(3) = sp + 24;
        BL(0x80A46314u, hle_Actor_GetVec3WithValuesAdded);
        LFS(3, sp + 36);
        LFS(2, sp + 24);
        LFS(1, sp + 40);
        LFS(0, sp + 28);
        FS(2, F(3) - F(2));
        FS(1, F(1) - F(0));
        BL(0x80A46330u, hle_fn_801611C0);
        gm_set_u16(R(29) + 2638, R(3));
        R(4) = sp + 10;
        NV_R(31, R(3));
        gm_set_u16(sp + 10, R(3));
        { uint32_t ea_ = R(4) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, KRP_RO_2214);
        FS(1, F(0) * F(1));
        BL(0x80A46350u, hle_SinFIdx__Q24nw4r4mathFf);
        gm_set_u16(sp + 8, R(31));
        R(3) = sp + 8;
        FU(31) = FU(1);
        { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, KRP_RO_2214);
        FS(1, F(0) * F(1));
        BL(0x80A4636Cu, hle_CosFIdx__Q24nw4r4mathFf);
        LFS(3, KRP_RO_21E0);
        LFS(2, R(29) + AC_SPEED_X);
        FS(4, F(3) * F(1));
        LFS(0, KRP_RO_2218);
        FS(2, F(2) + F(4));
        STFS(R(29) + AC_SPEED_X, 2);
        cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 1)) {
            STFS(R(29) + AC_SPEED_X, 0);
        } else {
            LFS(0, KRP_RO_221C);
            cr_fcmp(ctx, 0, F(2), F(0));
            if (CR_BIT(ctx, 0)) {
                STFS(R(29) + AC_SPEED_X, 0);
            }
        }
        FS(3, F(3) * F(31));
        LFS(2, R(29) + AC_SPEED_Y);
        LFS(0, KRP_RO_2218);
        FS(2, F(2) + F(3));
        STFS(R(29) + AC_SPEED_Y, 2);
        cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 1)) {
            STFS(R(29) + AC_SPEED_Y, 0);
        } else {
            LFS(0, KRP_RO_221C);
            cr_fcmp(ctx, 0, F(2), F(0));
            if (CR_BIT(ctx, 0)) {
                STFS(R(29) + AC_SPEED_Y, 0);
            }
        }
        R(3) = 4096;
        R(0) = 0x43300000u;
        R(3) = R(3) ^ 0x80000000u;
        gm_set_u32(sp + 52, R(3));
        { uint32_t ea_ = KRP_RO_2220; FU(3) = ld64(base, ea_); }
        gm_set_u32(sp + 48, R(0));
        { uint32_t ea_ = sp + 48; FU(0) = ld64(base, ea_); }
        gm_set_u32(sp + 68, R(3));
        FS(2, F(0) - F(3));
        gm_set_u32(sp + 64, R(0));
        { uint32_t ea_ = sp + 64; FU(0) = ld64(base, ea_); }
        FS(2, F(2) * F(31));
        FS(0, F(0) - F(3));
        FU(2) = fctiw_bits(F(2), 1);
        FS(0, F(0) * F(1));
        { uint32_t ea_ = sp + 56; st64(base, ea_, FU(2)); }
        R(0) = gm_u32(sp + 60);
        FU(0) = fctiw_bits(F(0), 1);
        R(0) = (uint32_t)-(int32_t)R(0);
        gm_set_u16(R(29) + AC_ANGLE_X, R(0));
        { uint32_t ea_ = sp + 72; st64(base, ea_, FU(0)); }
        R(0) = gm_u32(sp + 76);
        gm_set_u16(R(29) + AC_ANGLE_Y, R(0));
    }
}

/* 0x80A46460: (by use) no calls */
static void krp_f6460(GM_CTX) {
    R(4) = R(3) + 1556;
    R(0) = R(3) + 2068;
    for (;;) {
        LFS(0, R(3) + AC_POS_X);
        STFS(R(4) + 0, 0);
        LFS(0, R(3) + AC_POS_Y);
        STFS(R(4) + 4, 0);
        R(4) = R(4) + 8;
        cr_cmp_u(ctx, 0, R(4), R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
}

/* 0x80A46490: (by use) no calls */
static void krp_f6490(GM_CTX) {
    R(4) = gm_u8(R(3) + 2646);
    LFS(0, R(3) + AC_POS_X);
    R(0) = R(4) + 1;
    gm_set_u8(R(3) + 2646, R(0));
    R(0) = rotl32(R(0), 3) & 0x1F8u;
    R(4) = R(3) + R(0);
    STFS(R(4) + 1556, 0);
    LFS(0, R(3) + AC_POS_Y);
    STFS(R(4) + 1560, 0);
}

/* 0x80A464C0: (by use) calls CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf */
static void krp_f64C0(GM_CTX) {
    I2_FN(0x80A464C0u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(4) = (uint32_t)gm_s16(R(3) + 2638);
    R(0) = R(4) - 32768;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(30, (uint32_t)(int16_t)R(0));
    if (CR_BIT(ctx, 0)) {
        { uint32_t a_ = R(4); R(0) = 0xFFFF8000u - a_; ctx->xer_ca = 0xFFFF8000u >= a_; }
        NV_R(30, (uint32_t)(int16_t)R(0));
    }
    gm_set_u16(sp + 10, R(30));
    R(3) = sp + 10;
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    NV_R(31, 0x80AD0000u);
    LFS(0, KRP_RO_2214);
    FS(1, F(0) * F(1));
    BL(0x80A4651Cu, hle_CosFIdx__Q24nw4r4mathFf);
    gm_set_u16(sp + 8, R(30));
    R(3) = sp + 8;
    FU(31) = FU(1);
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, KRP_RO_2214);
    FS(1, F(0) * F(1));
    BL(0x80A46538u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(4, R(29) + AC_POS_Y);
    F(3) = frsp(F(31));
    LFS(0, R(29) + AC_POS_X);
    F(2) = frsp(F(1));
    STFS(sp + 24, 31);
    R(3) = R(29) + 2068;
    R(0) = R(29) + 2324;
    STFS(sp + 28, 1);
    STFS(sp + 16, 0);
    STFS(sp + 20, 4);
    for (;;) {
        LFS(1, sp + 16);
        LFS(0, sp + 20);
        FS(1, F(1) + F(3));
        FS(0, F(0) + F(2));
        STFS(R(3) + 0, 1);
        STFS(R(3) + 4, 0);
        R(3) = R(3) + 8;
        cr_cmp_u(ctx, 0, R(3), R(0));
        STFS(sp + 16, 1);
        STFS(sp + 20, 0);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
}

/* 0x80A465B0: (by use) calls fn_8015F140 */
static void krp_f65B0(GM_CTX) {
    I2_FN(0x80A465B0u);
    gptr sp = gm_frame_sp;
    NV_R(29, gm_u8(R(3) + 2646));
    NV_R(25, R(3));
    NV_R(28, R(3) + 2068);
    NV_R(27, R(3) + 2324);
    NV_R(30, 0x80AD0000u);
    NV_R(31, 0x80AD0000u);
    for (;;) {
        LFS(2, KRP_RO_2228);
        NV_R(29, R(29) - 1);
        R(0) = rotl32(R(29), 3) & 0x1F8u;
        LFS(1, R(28) + 0);
        R(3) = R(25) + R(0);
        FU(4) = FU(2);
        NV_R(26, R(3) + 1556);
        LFS(3, KRP_RO_2210);
        R(3) = R(26);
        BL(0x80A46604u, hle_fn_8015F140);
        LFS(2, KRP_RO_2228);
        R(3) = R(26) + 4;
        LFS(1, R(28) + 4);
        FU(4) = FU(2);
        LFS(3, KRP_RO_2210);
        BL(0x80A4661Cu, hle_fn_8015F140);
        NV_R(28, R(28) + 8);
        cr_cmp_u(ctx, 0, R(28), R(27));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
}

/* 0x80A46640: (by use) calls create */
static void krp_f6640(GM_CTX) {
    I2_FN(0x80A46640u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    R(6) = 0;
    R(5) = sp + 8;
    LFS(0, KRP_RO_222C);
    R(4) = 0;
    LFS(1, R(3) + AC_POS_Z);
    R(7) = 0;
    LFS(3, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    FS(0, F(1) - F(0));
    STFS(sp + 8, 2);
    R(3) = 225;
    STFS(sp + 12, 3);
    STFS(sp + 16, 0);
    BL(0x80A46688u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        R(3) = gm_u32(R(3) + 0);
    }
}

/* 0x80A466B0: (by use) calls search */
static void krp_f66B0(GM_CTX) {
    cr_cmp_u(ctx, 0, R(4), 0x4u);
    if (!CR_BIT(ctx, 0)) {
        R(3) = 0;
        return;
    }
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 2324);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    hle_search__7fBase_cFUi(ctx, base); return;
}

/* 0x80A466E0: (by use) no calls */
static void krp_f66E0(GM_CTX) {
}

/* 0x80A466F0: (by use) calls search, Delete */
static void krp_f66F0(GM_CTX) {
    I2_FN(0x80A466F0u);
    NV_R(31, 0);
    NV_R(30, R(3) + 2324);
    NV_R(29, R(3) + 2340);
    for (;;) {
        R(3) = gm_u32(R(30) + 0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            BL(0x80A46724u, hle_search__7fBase_cFUi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(3) + 1291);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    BL(0x80A4673Cu, hle_Delete__7fBase_cFv);
                }
            }
            gm_set_u32(R(30) + 0, R(31));
        }
        NV_R(30, R(30) + 4);
        cr_cmp_u(ctx, 0, R(30), R(29));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
}

/* 0x80A46770: (by use) calls search */
static void krp_f6770(GM_CTX) {
    I2_FN(0x80A46770u);
    R(4) = 0x80AD0000u;
    LFS(31, KRP_RO_222C);
    NV_R(31, R(3) + 2324);
    NV_R(28, R(3));
    R(0) = gm_u8(R(3) + 2643);
    NV_R(29, gm_u8(R(3) + 2646));
    R(5) = (uint32_t)(int8_t)R(0);
    LFS(30, R(3) + AC_POS_Z);
    R(0) = R(5) + 1;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(0);
    NV_R(30, R(3) + 2324);
    for (;;) {                                  /* (entered at its test) */
        cr_cmp_u(ctx, 0, R(31), R(30));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        R(3) = gm_u32(R(31) + 0);
        NV_R(29, R(29) - 8);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            BL(0x80A467E4u, hle_search__7fBase_cFUi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = rotl32(R(29), 3) & 0x1F8u;
                FS(30, F(30) - F(31));
                R(4) = R(28) + R(0);
                LFS(1, R(4) + 1560);
                LFS(0, R(4) + 1556);
                STFS(R(3) + AC_POS_X, 0);
                STFS(R(3) + AC_POS_Y, 1);
                STFS(R(3) + AC_POS_Z, 30);
            }
        }
        NV_R(31, R(31) + 4);
    }
}

/* 0x80A46850: (by use) calls search; 1 virtual / pointer call */
static void krp_f6850(GM_CTX) {
    I2_FN(0x80A46850u);
    NV_R(31, R(3) + 2324);
    NV_R(30, R(3) + 2340);
    for (;;) {
        R(3) = gm_u32(R(31) + 0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            BL(0x80A4687Cu, hle_search__7fBase_cFUi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(3) + 1291);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(3) + FB_VTABLE);
                    R(12) = gm_u32(R(12) + 152);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A468A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
        NV_R(31, R(31) + 4);
        cr_cmp_u(ctx, 0, R(31), R(30));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
}

/* 0x80A468D0: CreateIceActors (vtable + 0x22C) (dEn_c's slot: CreateIceActors) */
static void krp_CreateIceActors(GM_CTX) {
    I2_FN(0x80A468D0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    R(8) = 0x80B10000u;
    R(7) = KRP_BSS_7918;
    LFS(0, KRP_RO_2230);
    R(6) = 0x80AD0000u;
    R(0) = 0;
    R(4) = sp + 20;
    R(5) = 1;
    LFS(3, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_X);
    LFS(1, R(3) + AC_POS_Y);
    R(3) = R(3) + 1156;
    LFS(4, KRP_BSS_7920);
    FS(1, F(1) - F(0));
    gm_set_u32(sp + 24, R(0));
    LFS(5, KRP_BSS_791C);
    gm_set_u32(sp + 28, R(0));
    LFS(6, KRP_BSS_7918);
    gm_set_u32(sp + 32, R(0));
    LFS(0, KRP_RO_220C);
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
    STFS(sp + 8, 2);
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
    BL(0x80A469A8u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    R(4) = 0x809B0000u;
    NV_R(31, R(3));
    R(3) = sp + 20;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x80A469C4u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x80A469E0: vf230 (vtable + 0x230) (dEn_c's slot: _vf230) */
static void krp_vf230(GM_CTX) {
    I2_FN(0x80A469E0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A46A08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = KRP_BSS_7A30;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A46A20u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80AD0000u;
        R(3) = R(31) + 1412;
        LFS(1, KRP_RO_220C);
        BL(0x80A46A40u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    }
}

/* 0x80A46A60: eatIn (vtable + 0x80) (dEn_c's slot: eatIn) */
static void krp_eatIn(GM_CTX) {
    I2_FN(0x80A46A60u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x80A46A80u, hle_fn_3_A3920);
    R(3) = R(30);
    R(4) = R(31);
    BL(0x80A46A8Cu, hle_eatIn__5dEn_cFv);
}

/* 0x80A46AB0: disableEatIn (vtable + 0x84) (dEn_c's slot: disableEatIn) */
static void krp_disableEatIn(GM_CTX) {
    I2_FN(0x80A46AB0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 156);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A46AD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A46AE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A46AF0u, hle_fn_3_A3D40);
}

/* 0x80A46B10: (by use) 1 call to the row's own; 1 virtual / pointer call */
static void krp_f6B10(GM_CTX) {
    I2_FN(0x80A46B10u);
    NV_R(31, R(3) + 2324);
    NV_R(30, R(3) + 2340);
    NV_R(29, R(3));
    for (;;) {
        R(3) = R(29);
        BL(0x80A46B3Cu, hle_fn_3_A3870);
        gm_set_u32(R(31) + 0, R(3));
        NV_R(31, R(31) + 4);
        cr_cmp_u(ctx, 0, R(31), R(30));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = 0x80AD0000u;
    R(0) = 3;
    LFS(0, KRP_RO_220C);
    R(4) = 0x80B10000u;
    STFS(R(29) + AC_SPEED_X, 0);
    R(3) = R(29);
    R(4) = KRP_BSS_7930;
    STFS(R(29) + AC_SPEED_Y, 0);
    STFS(R(29) + AC_SPEED_Z, 0);
    gm_set_u8(R(29) + 2643, R(0));
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A46B84u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A46BA0: (by use) 1 call to the row's own; 1 virtual / pointer call */
static void krp_f6BA0(GM_CTX) {
    I2_FN(0x80A46BA0u);
    NV_R(29, R(3));
    R(4) = gm_u8(R(3) + 2643);
    R(4) = (uint32_t)(int8_t)R(4);
    { uint32_t a_ = R(4); R(0) = a_ + 0x1u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 1)) {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        NV_R(31, R(3) + 2324);
        R(3) = R(3) + R(0);
        NV_R(30, R(3) + 2324);
        for (;;) {
            R(3) = R(29);
            BL(0x80A46BE4u, hle_fn_3_A3870);
            gm_set_u32(R(31) + 0, R(3));
            NV_R(31, R(31) + 4);
            cr_cmp_u(ctx, 0, R(31), R(30));
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
    }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(4) = 0x80B10000u;
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 212);
    R(4) = KRP_BSS_7930;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A46C10u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A46C30: (by use) calls CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf */
static void krp_f6C30(GM_CTX) {
    I2_FN(0x80A46C30u);
    gptr sp = gm_frame_sp;
    R(5) = sp + 10;
    NV_R(30, KRP_RO_2188);
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(31, (uint32_t)gm_s16(R(3) + 2638));
    gm_set_u16(sp + 10, R(31));
    { uint32_t ea_ = R(5) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, KRP_RO_2214);
    FS(1, F(0) * F(1));
    BL(0x80A46C80u, hle_CosFIdx__Q24nw4r4mathFf);
    LFS(0, KRP_RO_2234);
    R(3) = sp + 8;
    gm_set_u16(sp + 8, R(31));
    FS(31, F(0) * F(1));
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, KRP_RO_2214);
    FS(1, F(0) * F(1));
    BL(0x80A46CA0u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(2, KRP_RO_2234);
    LFS(0, R(28) + AC_POS_X);
    FS(4, F(2) * F(1));
    LFS(1, R(28) + AC_POS_Y);
    FS(3, F(0) + F(31));
    LFS(0, R(28) + AC_POS_Z);
    LFS(2, KRP_RO_2238);
    FS(1, F(1) + F(4));
    FS(0, F(2) + F(0));
    STFS(R(29) + 0, 3);
    STFS(R(29) + 4, 1);
    STFS(R(29) + 8, 0);
}

/* 0x80A46D00: (by use) calls getUnitType */
static void krp_f6D00(GM_CTX) {
    I2_FN(0x80A46D00u);
    LFS(1, R(4) + 0);
    LFS(2, R(4) + 4);
    R(3) = gm_u8(R(3) + 911);
    BL(0x80A46D1Cu, hle_getUnitType__5dBc_cFffUc);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(0) = 0;
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(3), 0x2u);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(3), 0x2000u);
            if (!CR_BIT(ctx, 2)) {
                R(0) = 1;
            }
        }
    }
    R(3) = R(0);
}

/* 0x80A46D50: (by use) calls CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf; 5 calls to the row's own */
static void krp_f6D50(GM_CTX) {
    I2_FN(0x80A46D50u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 56;
    NV_R(30, KRP_RO_2188);
    NV_R(29, R(3));
    BL(0x80A46D7Cu, hle_fn_3_A3E60);
    NV_R(31, (uint32_t)gm_s16(R(29) + 2638));
    R(3) = sp + 10;
    gm_set_u16(sp + 10, R(31));
    LFS(1, sp + 60);
    LFS(0, sp + 56);
    STFS(sp + 48, 0);
    STFS(sp + 52, 1);
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, KRP_RO_2214);
    FS(1, F(0) * F(1));
    BL(0x80A46DA8u, hle_CosFIdx__Q24nw4r4mathFf);
    LFS(2, KRP_RO_223C);
    R(3) = sp + 8;
    LFS(0, sp + 48);
    FS(1, F(2) * F(1));
    gm_set_u16(sp + 8, R(31));
    FS(0, F(0) + F(1));
    STFS(sp + 48, 0);
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, KRP_RO_2214);
    FS(1, F(0) * F(1));
    BL(0x80A46DD4u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(0, KRP_RO_223C);
    LFS(2, sp + 52);
    FS(3, F(0) * F(1));
    LFS(1, sp + 48);
    LFS(0, sp + 56);
    FS(2, F(2) + F(3));
    cr_fcmp(ctx, 0, F(1), F(0));
    STFS(sp + 52, 2);
    if (CR_BIT(ctx, 0)) {
        STFS(sp + 40, 1);
        STFS(sp + 32, 0);
    } else {
        STFS(sp + 40, 0);
        STFS(sp + 32, 1);
    }
    LFS(1, sp + 52);
    LFS(0, sp + 60);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(sp + 44, 1);
        STFS(sp + 36, 0);
    } else {
        STFS(sp + 44, 0);
        STFS(sp + 36, 1);
    }
    LFS(0, sp + 40);
    R(3) = R(29);
    LFS(4, KRP_RO_2210);
    R(4) = sp + 40;
    LFS(2, sp + 44);
    FS(3, F(0) - F(4));
    LFS(1, sp + 32);
    LFS(0, sp + 36);
    FS(2, F(2) - F(4));
    FS(1, F(1) + F(4));
    STFS(sp + 40, 3);
    FS(0, F(0) + F(4));
    STFS(sp + 44, 2);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    BL(0x80A46E70u, hle_fn_3_A3F30);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 1;
    } else {
        R(3) = R(29);
        R(4) = sp + 32;
        BL(0x80A46E8Cu, hle_fn_3_A3F30);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = 1;
        } else {
            LFS(1, sp + 44);
            R(3) = R(29);
            LFS(0, sp + 32);
            R(4) = sp + 24;
            STFS(sp + 24, 0);
            STFS(sp + 28, 1);
            BL(0x80A46EB8u, hle_fn_3_A3F30);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = 1;
            } else {
                LFS(1, sp + 36);
                R(3) = R(29);
                LFS(0, sp + 40);
                R(4) = sp + 16;
                STFS(sp + 16, 0);
                STFS(sp + 20, 1);
                BL(0x80A46EE4u, hle_fn_3_A3F30);
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(3) = rotl32(R(0), 1) & 0x1u;
            }
        }
    }
}

/* 0x80A46F10: doSomethingWithHardHitAndSoftHitEffects (vtable + 0x20C) (dEn_c's slot: doSomethingWithHardHitAndSoftHitEffects) */
static void krp_doSomethingWithHardHitAndSoftHitEffects(GM_CTX) {
    R(3) = 0x80AF0000u;
    R(5) = R(4);
    R(3) = KRP_DATA_6068;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    createEffect_change__3dEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8008F9F0(ctx, base); return;
}

/* 0x80A46F30: create (vtable + 0x8) */
static void krp_create(GM_CTX) {
    I2_FN(0x80A46F30u);
    NV_R(31, KRP_RO_2188);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1276);
    R(0) = R(0) | 0x10000u;
    gm_set_u32(R(3) + 1276, R(0));
    BL(0x80A46F60u, hle_fn_3_A3250);
    LFS(1, KRP_RO_2210);
    R(4) = R(30);
    LFS(0, KRP_RO_220C);
    R(3) = R(30) + 328;
    STFS(R(30) + AC_SCALE_X, 1);
    R(5) = KRP_RO_21E8;
    STFS(R(30) + AC_SCALE_Y, 1);
    STFS(R(30) + AC_SCALE_Z, 1);
    STFS(R(30) + 208, 0);
    STFS(R(30) + 212, 0);
    STFS(R(30) + 216, 0);
    BL(0x80A46F90u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 328;
    BL(0x80A46F98u, hle_ActivePhysics_AddToList);
    R(3) = R(30);
    BL(0x80A46FA0u, hle_fn_3_A3690);
    R(4) = gm_u32(R(30) + 1276);
    R(0) = 4;
    LFS(0, KRP_RO_220C);
    R(3) = R(30);
    R(4) = R(4) | 0x2u;
    gm_set_u32(R(30) + 1276, R(4));
    STFS(R(30) + 276, 0);
    gm_set_u8(R(30) + 877, R(0));
    BL(0x80A46FC4u, hle_fn_3_A3D40);
    R(3) = 1;
}

/* 0x80A46FE0: execute (vtable + 0x20) */
static void krp_execute(GM_CTX) {
    I2_FN(0x80A46FE0u);
    R(4) = 0;
    NV_R(31, R(3));
    NV_R(30, KRP_BSS_7918);
    BL(0x80A47008u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 1;
    } else {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A4702Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(31) + 2643);
        R(0) = (uint32_t)(int8_t)R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 0)) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A4704Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = D_80358084;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A47064u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(31) + 916);
                R(3) = R(31) + 916;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A47088u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = KRP_BSS_7970;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A4709Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(31) + 916);
                    R(3) = R(31) + 916;
                    R(12) = gm_u32(R(12) + 40);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A470C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(12) = gm_u32(R(3) + 0);
                    R(4) = KRP_BSS_79B0;
                    R(12) = gm_u32(R(12) + 20);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A470D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = (uint32_t)-(int32_t)R(3);
                    R(0) = R(0) | R(3);
                    R(0) = rotl32(R(0), 1) & 0x1u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(12) = gm_u32(R(31) + 916);
                        R(3) = R(31) + 916;
                        R(12) = gm_u32(R(12) + 40);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80A470F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(12) = gm_u32(R(3) + 0);
                        R(4) = KRP_BSS_79F0;
                        R(12) = gm_u32(R(12) + 20);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80A4710Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(0) = (uint32_t)-(int32_t)R(3);
                        R(0) = R(0) | R(3);
                        R(0) = rotl32(R(0), 1) & 0x1u;
                        CR0(ctx, R(0));
                        if (CR_BIT(ctx, 2)) {
                            R(12) = gm_u32(R(31) + 916);
                            R(3) = R(31) + 916;
                            R(12) = gm_u32(R(12) + 40);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x80A47130u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            R(12) = gm_u32(R(3) + 0);
                            R(4) = KRP_BSS_7A30;
                            R(12) = gm_u32(R(12) + 20);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x80A47144u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            R(0) = (uint32_t)-(int32_t)R(3);
                            R(0) = R(0) | R(3);
                            R(0) = rotl32(R(0), 1) & 0x1u;
                            CR0(ctx, R(0));
                            if (CR_BIT(ctx, 2)) {
                                R(3) = R(31);
                                BL(0x80A4715Cu, hle_fn_3_A36C0);
                            }
                        }
                    }
                }
                R(3) = R(31);
                BL(0x80A47164u, hle_fn_3_A39A0);
            }
        }
        R(3) = 1;
    }
}

/* 0x80A47180: draw (vtable + 0x2C) */
static void krp_draw(GM_CTX) {
    I2_FN(0x80A47180u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A471A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = KRP_BSS_7A70;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A471C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 2645);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 1;
            return;
        }
    }
    LFS(0, R(31) + AC_POS_Z);
    R(3) = sp + 28;
    LFS(1, R(31) + AC_POS_Y);
    R(4) = sp + 20;
    LFS(2, R(31) + AC_POS_X);
    R(5) = 1;
    STFS(sp + 28, 2);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    R(0) = (uint32_t)gm_s16(R(31) + AC_ANGLE_X);
    gm_set_u16(sp + 20, R(0));
    R(0) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Y);
    gm_set_u16(sp + 22, R(0));
    R(0) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Z);
    gm_set_u16(sp + 24, R(0));
    BL(0x80A47224u, hle_fn_80064AF0);
    LFS(1, sp + 28);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(3, sp + 36);
    BL(0x80A47238u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 22);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A4724Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 20);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A47260u, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A47274u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80A47280u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 220;
    BL(0x80A4728Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A472A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A472C0: doDelete (vtable + 0x14) */
static void krp_doDelete(GM_CTX) {
    I2_FN(0x80A472C0u);
    BL(0x80A472D0u, hle_fn_3_A3920);
    R(3) = 1;
}

/* 0x80A472F0: Normal_VsPlHitCheck (vtable + 0xF8) */
static void krp_Normal_VsPlHitCheck(GM_CTX) {
    I2_FN(0x80A472F0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(12) = gm_u32(R(3) + 916);
    NV_R(31, gm_u32(R(5) + 4));
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A47330u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = KRP_BSS_7A70;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A47348u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(28) + 864);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 1008);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A47378u; ppc_call_indirect(ctx, base, ctx->ctr); }
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                return;
            }
            R(12) = gm_u32(R(28) + FB_VTABLE);
            R(3) = R(28);
            R(4) = R(31);
            R(12) = gm_u32(R(12) + 544);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A47398u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    R(3) = R(28);
    R(4) = R(29);
    R(5) = R(30);
    R(6) = 0;
    BL(0x80A473B0u, hle_usedForDeterminingStatePress_or_playerCollision);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(28);
        R(4) = R(29);
        R(5) = R(30);
        BL(0x80A473C8u, hle_playerCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics);
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
        if (!CR_BIT(ctx, 2)) {
            return;
        }
    }
    LFS(0, R(28) + AC_SPEED_Y);
    R(6) = 0x80350000u;
    LFS(1, R(28) + AC_SPEED_X);
    R(3) = R(28);
    STFS(sp + 8, 1);
    R(4) = R(31);
    R(5) = sp + 8;
    R(6) = D_80357BB4;
    STFS(sp + 12, 0);
    R(7) = 1;
    BL(0x80A47408u, hle_killWithSpecifiedState__5dEn_cFP13dStageActor_cP7Point2dP12dStateBase_cUi);
}

/* 0x80A47430: Normal_VsYoshiHitCheck (vtable + 0xFC) */
static void krp_Normal_VsYoshiHitCheck(GM_CTX) {
    I2_FN(0x80A47430u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(12) = gm_u32(R(3) + 916);
    NV_R(31, gm_u32(R(5) + 4));
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A47470u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = KRP_BSS_7A70;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A47488u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1008);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A474ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(28) + FB_VTABLE);
            R(3) = R(28);
            R(4) = R(31);
            R(12) = gm_u32(R(12) + 544);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A474CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    } else {
        R(3) = R(28);
        R(4) = R(29);
        R(5) = R(30);
        R(6) = 0;
        BL(0x80A474E4u, hle_usedForDeterminingStatePress_or_playerCollision);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(28);
            R(4) = R(29);
            R(5) = R(30);
            BL(0x80A474FCu, yoshiCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics_80095C80);
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
            if (CR_BIT(ctx, 2)) {
                LFS(0, R(28) + AC_SPEED_Y);
                R(6) = 0x80350000u;
                LFS(1, R(28) + AC_SPEED_X);
                R(3) = R(28);
                STFS(sp + 8, 1);
                R(4) = R(31);
                R(5) = sp + 8;
                R(6) = D_80357BB4;
                STFS(sp + 12, 0);
                R(7) = 1;
                BL(0x80A47534u, hle_killWithSpecifiedState__5dEn_cFP13dStageActor_cP7Point2dP12dStateBase_cUi);
            }
        }
    }
}

/* 0x80A47560: hitCallback_Ice (vtable + 0x134) */
static void krp_hitCallback_Ice(GM_CTX) {
    I2_FN(0x80A47560u);
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1168);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        BL(0x80A4758Cu, hle_fn_3_A3920);
        R(4) = 0x80AD0000u;
        R(3) = 0x80AD0000u;
        LFS(1, KRP_RO_220C);
        LFS(0, KRP_RO_222C);
        STFS(R(30) + 800, 1);
        STFS(R(30) + 804, 1);
        STFS(R(30) + 792, 0);
        STFS(R(30) + 796, 0);
        R(3) = gm_u32(R(31) + 4);
        LFS(0, R(3) + AC_SPEED_X);
        cr_fcmp(ctx, 0, F(0), F(1));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u8(R(30) + 1152, R(0));
        } else {
            R(0) = 1;
            gm_set_u8(R(30) + 1152, R(0));
        }
        R(12) = gm_u32(R(3) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A475E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(4) = 0x80360000u;
        R(3) = R(30);
        R(0) = (uint32_t)(int8_t)R(0);
        gm_set_u32(R(30) + 1204, R(0));
        R(4) = D_80358004;
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A4760Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80A47630: vf238 (vtable + 0x238) (dEn_c's slot: _vf238) */
static void krp_vf238(GM_CTX) {
    I2_FN(0x80A47630u);
    R(0) = -1;
    NV_R(31, R(3));
    gm_set_u8(R(3) + 909, R(0));
    BL(0x80A47650u, hle_fn_3_A3DD0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(4) = 0x80B10000u;
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = KRP_BSS_7930;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A4766Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A47680: (by use) calls __ct, __ct__Q23m3d5mdl_cFv, __ct__Q23m3d6fanm_cFv, __construct_array, __ct__Q23EGG6EffectFv */
static void krp_f7680(GM_CTX) {
    I2_FN(0x80A47680u);
    NV_R(28, R(3));
    BL(0x80A476A4u, hle___ct__5dEn_cFv);
    R(4) = 0x80AF0000u;
    R(3) = R(28) + 1316;
    R(4) = KRP_VTABLE;
    gm_set_u32(R(28) + FB_VTABLE, R(4));
    BL(0x80A476B8u, __ct__16dHeapAllocator_cFv_80069020);
    NV_R(29, 0);
    gm_set_u32(R(28) + 1344, R(29));
    R(3) = R(28) + 1348;
    BL(0x80A476C8u, hle___ct__Q23m3d5mdl_cFv);
    NV_R(31, R(28) + 1412);
    R(3) = R(31);
    BL(0x80A476D4u, hle___ct__Q23m3d6fanm_cFv);
    R(3) = 0x80AD0000u;
    NV_R(30, 0x80330000u);
    R(3) = KRP_DATA_5DC0;
    gm_set_u32(R(31) + 0, R(3));
    NV_R(30, D_803295D8);
    gm_set_u32(R(28) + 1468, R(30));
    R(3) = R(28) + 1480;
    gm_set_u32(R(28) + 1472, R(29));
    gm_set_u32(R(28) + 1476, R(29));
    BL(0x80A476FCu, hle___ct__12mAllocator_cFv);
    R(3) = 0x80330000u;
    gm_set_u32(R(28) + 1508, R(29));
    R(3) = D_80329548;
    gm_set_u32(R(28) + 1468, R(3));
    R(3) = R(28) + 1524;
    gm_set_u32(R(28) + 1512, R(30));
    gm_set_u32(R(28) + 1516, R(29));
    gm_set_u32(R(28) + 1520, R(29));
    BL(0x80A47720u, hle___ct__12mAllocator_cFv);
    R(3) = 0x80330000u;
    NV_R(30, 0x809D0000u);
    R(3) = D_80329518;
    NV_R(31, 0x809A0000u);
    gm_set_u32(R(28) + 1512, R(3));
    R(3) = R(28) + 1556;
    R(4) = D_809D2910;
    R(5) = D_809A2F20;
    gm_set_u32(R(28) + 1552, R(29));
    R(6) = 8;
    R(7) = 64;
    BL(0x80A47750u, __construct_array_802DC9A0);
    R(3) = R(28) + 2068;
    R(4) = D_809D2910;
    R(5) = D_809A2F20;
    R(6) = 8;
    R(7) = 32;
    BL(0x80A47768u, __construct_array_802DC9A0);
    NV_R(30, R(28) + 2340);
    R(3) = R(30);
    BL(0x80A47774u, hle___ct__Q23EGG6EffectFv);
    R(3) = 0x80330000u;
    R(0) = -1;
    R(3) = D_80329958;
    gm_set_u32(R(30) + 0, R(3));
    R(3) = R(28) + 2324;
    R(4) = R(30);
    gm_set_u32(R(30) + 276, R(29));
    gm_set_u32(R(30) + 280, R(29));
    gm_set_u8(R(30) + 284, R(29));
    gm_set_u8(R(30) + 285, R(29));
    gm_set_u32(R(30) + 288, R(29));
    gm_set_u32(R(30) + 292, R(29));
    gm_set_u8(R(28) + 2643, R(0));
    for (;;) {
        gm_set_u32(R(3) + 0, R(29));
        R(3) = R(3) + 4;
        cr_cmp_u(ctx, 0, R(3), R(4));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = R(28);
}

/* 0x80A477E0: initializeState_DieFumi (vtable + 0x16C) */
static void krp_initializeState_DieFumi(GM_CTX) {
    I2_FN(0x80A477E0u);
    R(0) = 0;
    NV_R(31, KRP_RO_2188);
    NV_R(30, R(3));
    gm_set_u8(R(3) + 1074, R(0));
    R(3) = R(3) + 328;
    BL(0x80A47810u, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(30);
    BL(0x80A47818u, hle_fn_3_A3A80);
    R(0) = gm_u8(R(30) + 913);
    LFS(3, KRP_RO_220C);
    LFS(2, KRP_RO_2244);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    LFS(1, KRP_RO_2240);
    LFS(0, KRP_RO_2248);
    STFS(R(30) + AC_SPEED_X, 3);
    STFS(R(30) + AC_SPEED_Y, 2);
    STFS(R(30) + AC_SPEED_Z, 3);
    STFS(R(30) + 244, 3);
    STFS(R(30) + 248, 1);
    STFS(R(30) + 252, 3);
    STFS(R(30) + 284, 3);
    STFS(R(30) + 276, 0);
    if (CR_BIT(ctx, 2)) {
        LFS(0, KRP_RO_224C);
        STFS(R(30) + AC_POS_Z, 0);
    } else {
        LFS(0, KRP_RO_2250);
        STFS(R(30) + AC_POS_Z, 0);
    }
    R(3) = R(30);
    BL(0x80A47870u, hle_fn_3_A3490);
}

/* 0x80A47890: finalizeState_DieFumi (vtable + 0x174) */
static void krp_finalizeState_DieFumi(GM_CTX) {
    hle_dieFumi_End__5dEn_cFv(ctx, base); return;
}

/* 0x80A478A0: executeState_DieFumi (vtable + 0x170) */
static void krp_executeState_DieFumi(GM_CTX) {
    I2_FN(0x80A478A0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A478C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A478D0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A478D8u, hle_doSpriteMovement);
}

/* 0x80A478F0: initializeState_DieFall (vtable + 0x178) */
static void krp_initializeState_DieFall(GM_CTX) {
    I2_FN(0x80A478F0u);
    R(0) = 0;
    NV_R(31, KRP_RO_2188);
    NV_R(30, R(3));
    gm_set_u8(R(3) + 1074, R(0));
    R(3) = R(3) + 328;
    BL(0x80A47920u, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(30);
    BL(0x80A47928u, hle_fn_3_A3A80);
    R(5) = gm_u32(R(30) + 1064);
    LFS(1, KRP_RO_220C);
    LFS(3, KRP_RO_2244);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    LFS(2, KRP_RO_2240);
    LFS(0, KRP_RO_2248);
    R(6) = gm_u8(R(30) + 1073);
    STFS(R(30) + AC_SPEED_X, 1);
    R(6) = (uint32_t)(int8_t)R(6);
    STFS(R(30) + AC_SPEED_Y, 3);
    STFS(R(30) + AC_SPEED_Z, 1);
    STFS(R(30) + 244, 1);
    STFS(R(30) + 248, 2);
    STFS(R(30) + 252, 1);
    STFS(R(30) + 284, 1);
    STFS(R(30) + 276, 0);
    if (!CR_BIT(ctx, 0)) {
        cr_cmp_u(ctx, 0, R(6), 0x3u);
        if (!CR_BIT(ctx, 1)) {
            R(3) = 0x80430000u;
            R(4) = 0x80430000u;
            R(7) = 0x80430000u;
            LFS(1, D_8042CC88);
            R(3) = gm_u32(D_8042A050);
            R(4) = R(30);
            LFS(2, D_8042CC8C);
            BL(0x80A47994u, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(6), 50);
            if (CR_BIT(ctx, 2)) {
                R(3) = 0x80430000u;
                LFS(2, KRP_RO_2254);
                R(3) = gm_u32(D_8042A050);
                R(4) = R(30);
                BL(0x80A479B4u, UnKnownScoreSet__11dScoreMng_cFP8dActor_cUlff_800E23C0);
            }
        }
    }
    R(0) = gm_u8(R(30) + 913);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        LFS(0, KRP_RO_224C);
        STFS(R(30) + AC_POS_Z, 0);
    } else {
        LFS(0, KRP_RO_2250);
        STFS(R(30) + AC_POS_Z, 0);
    }
    R(3) = R(30);
    BL(0x80A479DCu, hle_fn_3_A3490);
}

/* 0x80A47A00: finalizeState_DieFall (vtable + 0x180) */
static void krp_finalizeState_DieFall(GM_CTX) {
    hle_dieFumi_End__5dEn_cFv(ctx, base); return;
}

/* 0x80A47A10: executeState_DieFall (vtable + 0x17C) */
static void krp_executeState_DieFall(GM_CTX) {
    I2_FN(0x80A47A10u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A47A38u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A47A40u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A47A48u, hle_doSpriteMovement);
}

/* 0x80A47A60: initializeState_DieBigFall (vtable + 0x184) */
static void krp_initializeState_DieBigFall(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 376);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A47A70: finalizeState_DieBigFall (vtable + 0x18C) */
static void krp_finalizeState_DieBigFall(GM_CTX) {
    dieBigFall_End__5dEn_cFv_800A1920(ctx, base); return;
}

/* 0x80A47A80: executeState_DieBigFall (vtable + 0x188) */
static void krp_executeState_DieBigFall(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 380);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A47A90: initializeState_Move (daEnKeronpa_c::StateID_Move) */
static void krp_initializeState_Move(GM_CTX) {
    I2_FN(0x80A47A90u);
    gptr sp = gm_frame_sp;
    NV_R(31, KRP_RO_2188);
    NV_R(30, R(3));
    R(5) = gm_u8(R(3) + 2643);
    R(5) = (uint32_t)(int8_t)R(5);
    CR0(ctx, R(5));
    if (CR_BIT(ctx, 0)) {
        LFS(2, KRP_RO_222C);
        FU(3) = FU(2);
    } else {
        R(4) = R(5) + 1;
        R(0) = 0x43300000u;
        R(4) = rotl32(R(4), 4) & 0xFFFFFFF0u;
        gm_set_u32(sp + 16, R(0));
        R(0) = R(4) ^ 0x80000000u;
        { uint32_t ea_ = KRP_RO_2220; FU(3) = ld64(base, ea_); }
        gm_set_u32(sp + 20, R(0));
        LFS(1, KRP_RO_2218);
        { uint32_t ea_ = sp + 16; FU(2) = ld64(base, ea_); }
        LFS(0, KRP_RO_2238);
        FS(2, F(2) - F(3));
        FU(3) = FU(2);
        FS(2, F(2) * F(1));
        FS(3, F(3) * F(1));
        FS(2, F(2) + F(0));
        FS(3, F(3) + F(0));
    }
    LFS(0, KRP_RO_220C);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    STFS(R(3) + 800, 0);
    STFS(R(3) + 804, 0);
    STFS(R(3) + 792, 2);
    STFS(R(3) + 796, 3);
    if (CR_BIT(ctx, 0)) {
        R(3) = R(30);
        BL(0x80A47B2Cu, hle_fn_3_A3490);
        R(4) = 0x80AF0000u;
        R(3) = R(30) + 1344;
        R(4) = KRP_DATA_6060;
        BL(0x80A47B3Cu, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(30) + 1512;
        R(4) = R(30) + 1348;
        R(5) = sp + 8;
        R(6) = 0;
        R(7) = 0;
        BL(0x80A47B58u, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
        R(12) = gm_u32(R(30) + 1348);
        R(3) = R(30) + 1348;
        R(4) = R(30) + 1512;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A47B70u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(1, KRP_RO_220C);
        R(3) = R(30) + 1512;
        R(4) = 0;
        BL(0x80A47B80u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
        R(0) = 1;
        gm_set_u8(R(30) + 2642, R(0));
    } else {
        LFS(1, KRP_RO_21B0);
        R(3) = R(30);
        LFS(2, KRP_RO_21AC);
        R(4) = 0;
        R(5) = 0;
        BL(0x80A47BA4u, hle_fn_3_A33F0);
    }
    R(0) = 180;
    gm_set_u16(R(30) + 2640, R(0));
}

/* 0x80A47BD0: finalizeState_Move (daEnKeronpa_c::StateID_Move) */
static void krp_finalizeState_Move(GM_CTX) {
}

/* 0x80A47BE0: executeState_Move (daEnKeronpa_c::StateID_Move) */
static void krp_executeState_Move(GM_CTX) {
    I2_FN(0x80A47BE0u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A47C10u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(29) + 2642);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + 1512);
        R(3) = R(29) + 1512;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A47C30u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(29);
    BL(0x80A47C38u, hle_fn_3_A34F0);
    R(3) = R(29);
    BL(0x80A47C40u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(0) = gm_u8(R(29) + 2643);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = 0x80430000u;
        NV_R(31, gm_u32(R(29) + 0));
        NV_R(30, gm_u32(D_80429D5C));
        R(3) = sp + 8;
        R(4) = R(29) + 172;
        BL(0x80A47C64u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(30);
        R(5) = R(31);
        R(6) = sp + 8;
        R(4) = 458;
        R(7) = 0;
        BL(0x80A47C7Cu, fn_80198660);
        R(12) = gm_u32(R(29) + 2340);
        R(4) = 0x80AF0000u;
        R(3) = R(29) + 2340;
        R(6) = R(29) + 172;
        R(12) = gm_u32(R(12) + 160);
        R(4) = KRP_DATA_6078;
        R(5) = 0;
        R(7) = 0;
        R(8) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A47CA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = gm_u16(R(29) + 2640);
    R(0) = R(3) - 1;
    gm_set_u16(R(29) + 2640, R(0));
    R(0) = R(0) & 0xFFFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(29) + 2643);
        R(0) = (uint32_t)(int8_t)R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 0)) {
            R(3) = R(29);
            BL(0x80A47CD0u, hle_fn_3_A3F80);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = 90;
                gm_set_u16(R(29) + 2640, R(0));
            } else {
                R(12) = gm_u32(R(29) + FB_VTABLE);
                R(4) = 0x80B10000u;
                R(3) = R(29);
                R(12) = gm_u32(R(12) + 212);
                R(4) = KRP_BSS_7970;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A47D00u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        } else {
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(4) = 0x80B10000u;
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 212);
            R(4) = KRP_BSS_7A70;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A47D20u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A47D40: initializeState_AttackSt (daEnKeronpa_c::StateID_AttackSt) */
static void krp_initializeState_AttackSt(GM_CTX) {
    I2_FN(0x80A47D40u);
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(1, KRP_RO_21B0);
    R(5) = 1;
    NV_R(31, R(3));
    LFS(2, KRP_RO_21AC);
    R(4) = 1;
    BL(0x80A47D70u, hle_fn_3_A33F0);
    R(4) = gm_u8(R(31) + 2643);
    R(3) = R(31);
    R(4) = (uint32_t)(int8_t)R(4);
    BL(0x80A47D80u, hle_fn_3_A38E0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = (uint32_t)gm_s16(R(31) + 2638);
        gm_set_u16(R(3) + 1284, R(0));
    }
    R(3) = R(31);
    BL(0x80A47D98u, hle_fn_3_A36F0);
}

/* 0x80A47DB0: finalizeState_AttackSt (daEnKeronpa_c::StateID_AttackSt) */
static void krp_finalizeState_AttackSt(GM_CTX) {
}

/* 0x80A47DC0: executeState_AttackSt (daEnKeronpa_c::StateID_AttackSt) */
static void krp_executeState_AttackSt(GM_CTX) {
    I2_FN(0x80A47DC0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A47DE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A47DF0u, hle_fn_3_A37E0);
    R(3) = R(31) + 1412;
    BL(0x80A47DF8u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B10000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = KRP_BSS_79B0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A47E1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A47E30: initializeState_AttackMd (daEnKeronpa_c::StateID_AttackMd) */
static void krp_initializeState_AttackMd(GM_CTX) {
    I2_FN(0x80A47E30u);
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    R(0) = 16;
    LFS(1, KRP_RO_21B0);
    R(5) = 0;
    NV_R(31, R(3));
    LFS(2, KRP_RO_21AC);
    R(4) = 2;
    gm_set_u16(R(3) + 1280, R(0));
    BL(0x80A47E68u, hle_fn_3_A33F0);
    R(4) = gm_u8(R(31) + 2643);
    R(3) = R(31);
    R(4) = (uint32_t)(int8_t)R(4);
    BL(0x80A47E78u, hle_fn_3_A38E0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u8(R(3) + 1288, R(0));
    }
}

/* 0x80A47EA0: finalizeState_AttackMd (daEnKeronpa_c::StateID_AttackMd) */
static void krp_finalizeState_AttackMd(GM_CTX) {
}

/* 0x80A47EB0: executeState_AttackMd (daEnKeronpa_c::StateID_AttackMd) */
static void krp_executeState_AttackMd(GM_CTX) {
    I2_FN(0x80A47EB0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A47ED8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A47EE0u, hle_fn_3_A37E0);
    R(0) = gm_u16(R(31) + 1280);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u8(R(31) + 2643);
        R(3) = (uint32_t)(int8_t)R(3);
        { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 0)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = 0x80B10000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = KRP_BSS_7A30;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A47F18u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            gm_set_u8(R(31) + 2644, R(0));
            R(4) = 0x80B10000u;
            R(3) = R(31);
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = KRP_BSS_79F0;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A47F3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A47F50: initializeState_AttackMdBoyon (daEnKeronpa_c::StateID_AttackMdBoyon) */
static void krp_initializeState_AttackMdBoyon(GM_CTX) {
    I2_FN(0x80A47F50u);
    R(0) = 16;
    R(4) = gm_u8(R(3) + 2644);
    gm_set_u16(R(3) + 1280, R(0));
    R(4) = (uint32_t)(int8_t)R(4);
    BL(0x80A47F70u, hle_fn_3_A38E0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u8(R(3) + 1289, R(0));
    }
}

/* 0x80A47F90: finalizeState_AttackMdBoyon (daEnKeronpa_c::StateID_AttackMdBoyon) */
static void krp_finalizeState_AttackMdBoyon(GM_CTX) {
}

/* 0x80A47FA0: executeState_AttackMdBoyon (daEnKeronpa_c::StateID_AttackMdBoyon) */
static void krp_executeState_AttackMdBoyon(GM_CTX) {
    I2_FN(0x80A47FA0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A47FC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A47FD0u, hle_fn_3_A37E0);
    R(0) = gm_u16(R(31) + 1280);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u8(R(31) + 2644);
        R(3) = (uint32_t)(int8_t)R(3);
        { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 0)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = 0x80B10000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = KRP_BSS_7A30;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A48008u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            gm_set_u8(R(31) + 2644, R(0));
            R(4) = 0x80B10000u;
            R(3) = R(31);
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = KRP_BSS_79F0;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A4802Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A48040: initializeState_Attack (daEnKeronpa_c::StateID_Attack) */
static void krp_initializeState_Attack(GM_CTX) {
    R(4) = 0x80AD0000u;
    R(5) = 0x80AD0000u;
    LFS(1, KRP_RO_21B0);
    R(4) = 3;
    LFS(2, KRP_RO_21AC);
    R(5) = 1;
    hle_fn_3_A33F0(ctx, base); return;
}

/* 0x80A48060: finalizeState_Attack (daEnKeronpa_c::StateID_Attack) */
static void krp_finalizeState_Attack(GM_CTX) {
}

/* 0x80A48070: executeState_Attack (daEnKeronpa_c::StateID_Attack) */
static void krp_executeState_Attack(GM_CTX) {
    I2_FN(0x80A48070u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A480A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x80A480A8u, hle_fn_3_A37E0);
    R(3) = R(29) + 1412;
    BL(0x80A480B0u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(4) = 0x80B10000u;
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 212);
        R(4) = KRP_BSS_7930;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A480D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(3) = R(29) + 1412;
        BL(0x80A480E0u, hle_getCurrentFrame__Q23m3d6banm_cFv);
        R(3) = 0x80AD0000u;
        LFS(0, KRP_RO_223C);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (CR_BIT(ctx, 2)) {
            R(4) = gm_u8(R(29) + 2643);
            R(3) = R(29);
            R(0) = R(4) - 1;
            gm_set_u8(R(29) + 2643, R(0));
            R(4) = (uint32_t)(int8_t)R(4);
            BL(0x80A48108u, hle_fn_3_A38E0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(31, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0x80430000u;
                R(3) = sp + 8;
                NV_R(30, gm_u32(D_80429D5C));
                R(4) = R(29) + 172;
                BL(0x80A48128u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                R(3) = R(30);
                R(5) = sp + 8;
                R(4) = 457;
                R(6) = 0;
                BL(0x80A4813Cu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
                R(3) = R(29);
                R(4) = sp + 16;
                BL(0x80A48148u, hle_fn_3_A3E60);
                LFS(0, sp + 16);
                R(0) = 1;
                STFS(R(31) + AC_POS_X, 0);
                LFS(0, sp + 20);
                STFS(R(31) + AC_POS_Y, 0);
                LFS(0, sp + 24);
                STFS(R(31) + AC_POS_Z, 0);
                gm_set_u8(R(31) + 1291, R(0));
            }
        }
    }
}

/* 0x80A48190: initializeState_Explode (daEnKeronpa_c::StateID_Explode) */
static void krp_initializeState_Explode(GM_CTX) {
    R(4) = 64;
    R(0) = 1;
    gm_set_u8(R(3) + 2645, R(4));
    gm_set_u32(R(3) + 864, R(0));
}

/* 0x80A481B0: finalizeState_Explode (daEnKeronpa_c::StateID_Explode) */
static void krp_finalizeState_Explode(GM_CTX) {
}

/* 0x80A481C0: executeState_Explode (daEnKeronpa_c::StateID_Explode) */
static void krp_executeState_Explode(GM_CTX) {
    I2_FN(0x80A481C0u);
    gptr sp = gm_frame_sp;
    int skip_80A48334 = 0;
    NV_R(31, KRP_RO_2188);
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 864);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (CR_BIT(ctx, 2)) skip_80A48334 = 1;
        if (!skip_80A48334) {
            return;
        }
    }
    if (!skip_80A48334) {
        { uint32_t ea_ = R(3) + 1348; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A4820Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(29) + 2642);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(29) + 1512);
            R(3) = R(29) + 1512;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A4822Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = R(29);
        BL(0x80A48234u, hle_fn_3_A34F0);
        R(3) = R(29);
        BL(0x80A4823Cu, hle_UpdateObjectPosBasedOnSpeedValues_real);
        R(12) = gm_u32(R(29) + 2340);
        R(4) = 0x80AF0000u;
        R(3) = R(29) + 2340;
        R(6) = R(29) + 172;
        R(12) = gm_u32(R(12) + 160);
        R(4) = KRP_DATA_6078;
        R(5) = 0;
        R(7) = 0;
        R(8) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A48268u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u8(R(29) + 2645);
        R(0) = R(3) - 1;
        gm_set_u8(R(29) + 2645, R(0));
        R(0) = R(0) & 0xFFu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(4) = 0x80430000u;
            R(3) = sp + 16;
            NV_R(30, gm_u32(D_80429D5C));
            R(4) = R(29) + 172;
            BL(0x80A48290u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(30);
            R(5) = sp + 16;
            R(4) = 459;
            R(6) = 0;
            BL(0x80A482A4u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
            R(3) = 0x80AF0000u;
            R(5) = R(29) + 172;
            R(3) = KRP_DATA_6090;
            R(4) = 0;
            R(6) = 0;
            R(7) = 0;
            BL(0x80A482C0u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
            LFS(2, KRP_RO_220C);
            R(4) = 0;
            LFS(1, KRP_RO_2258);
            R(3) = 16;
            LFS(0, KRP_RO_225C);
            R(0) = 2;
            STFS(R(29) + 800, 2);
            STFS(R(29) + 804, 2);
            STFS(R(29) + 792, 1);
            STFS(R(29) + 796, 1);
            gm_set_u32(R(29) + 380, R(4));
            STFS(R(29) + 364, 0);
            STFS(R(29) + 368, 0);
            gm_set_u16(R(29) + 1280, R(3));
            gm_set_u32(R(29) + 864, R(0));
            return;
        }
        R(3) = 0x80430000u;
        NV_R(30, gm_u32(R(29) + 0));
        NV_R(31, gm_u32(D_80429D5C));
        R(3) = sp + 8;
        R(4) = R(29) + 172;
        BL(0x80A48318u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = R(30);
        R(6) = sp + 8;
        R(4) = 458;
        R(7) = 0;
        BL(0x80A48330u, fn_80198660);
        return;
    }
    R(0) = gm_u16(R(3) + 1280);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = 1;
        BL(0x80A48348u, hle_Delete__13dStageActor_cFUc);
    }
}

/* 0x80A48370: dtor (vtable + 0x48) */
static void krp_dtor(GM_CTX) {
    I2_FN(0x80A48370u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(31) = a_ + 0x924u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80330000u;
            R(3) = R(31);
            R(4) = D_80329958;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x80A483B4u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x80A483C8u, hle___dt__Q23EGG6EffectFv);
            }
        }
        NV_R(31, 0x809A0000u);
        R(3) = R(29) + 2068;
        R(4) = D_809A2F20;
        R(5) = 8;
        R(6) = 32;
        BL(0x80A483E0u, __destroy_arr_802DCA98);
        R(3) = R(29) + 1556;
        R(4) = D_809A2F20;
        R(5) = 8;
        R(6) = 64;
        BL(0x80A483F4u, __destroy_arr_802DCA98);
        R(3) = R(29) + 1512;
        R(4) = -1;
        BL(0x80A48400u, hle___dt__Q23m3d8anmClr_cFv);
        R(3) = R(29) + 1468;
        R(4) = -1;
        BL(0x80A4840Cu, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A4841Cu, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(29) + 1348;
        R(4) = -1;
        BL(0x80A48428u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1316;
        R(4) = -1;
        BL(0x80A48434u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x80A48440u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80A48450u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80A48470: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, keronpa_static_init_48470: static initialiser of daEnKeronpa_c: its state objects Move 0x80B17930, AttackSt 0x80B17970, AttackMd 0x80B179B0, AttackMdBoyon 0x80B179F0, Attack 0x80B17A30, Explode 0x80B17A70, and the virtual states DieFumi 0x80B17AAC, DieFall 0x80B17AEC, DieBigFall 0x80B17B2C on dEn_c's, each named (0x80AF647C..) and registered for destruction) */
static void krp_staticInit(GM_CTX) {
    I2_FN(0x80A48470u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80AF0000u);
    NV_R(28, 0x80B10000u);
    NV_R(29, KRP_PROFILE);
    R(3) = 0x80AD0000u;
    R(7) = KRP_PTMF;
    NV_R(28, KRP_BSS_7918);
    R(6) = KRP_PTMF + 12;
    LFS(0, KRP_RO_2218);
    NV_R(27, KRP_BSS_7918);
    R(5) = KRP_PTMF + 24;
    NV_R(26, gm_u32(KRP_PTMF));
    R(4) = KRP_STR_MOVE;
    R(12) = gm_u32(KRP_PTMF + 4);
    R(3) = KRP_BSS_7930;
    R(11) = gm_u32(KRP_PTMF + 8);
    R(10) = gm_u32(KRP_PTMF + 12);
    R(9) = gm_u32(KRP_PTMF + 16);
    R(8) = gm_u32(KRP_PTMF + 20);
    R(7) = gm_u32(KRP_PTMF + 24);
    R(6) = gm_u32(KRP_PTMF + 28);
    R(0) = gm_u32(KRP_PTMF + 32);
    STFS(KRP_BSS_7918, 0);
    STFS(KRP_BSS_791C, 0);
    STFS(KRP_BSS_7920, 0);
    gm_set_u32(sp + 296, R(26));
    gm_set_u32(sp + 300, R(12));
    gm_set_u32(sp + 304, R(11));
    gm_set_u32(sp + 308, R(10));
    gm_set_u32(sp + 312, R(9));
    gm_set_u32(sp + 316, R(8));
    gm_set_u32(sp + 320, R(7));
    gm_set_u32(sp + 324, R(6));
    gm_set_u32(sp + 328, R(0));
    BL(0x80A4850Cu, hle___ct__12dStateBase_cFPCc);
    NV_R(31, 0x80AF0000u);
    R(3) = KRP_BSS_7930;
    NV_R(26, gm_u32(sp + 320));
    NV_R(31, KRP_DATA_65D8);
    R(12) = gm_u32(sp + 324);
    NV_R(30, 0x80A50000u);
    R(11) = gm_u32(sp + 328);
    R(4) = D_80A48BB0;
    R(10) = gm_u32(sp + 308);
    R(5) = KRP_BSS_7924;
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
    gm_set_u32(KRP_BSS_7930, R(31));
    gm_set_u32(KRP_BSS_793C, R(26));
    gm_set_u32(KRP_BSS_7940, R(12));
    gm_set_u32(KRP_BSS_7944, R(11));
    gm_set_u32(KRP_BSS_7948, R(10));
    gm_set_u32(KRP_BSS_794C, R(9));
    gm_set_u32(KRP_BSS_7950, R(8));
    gm_set_u32(KRP_BSS_7954, R(7));
    gm_set_u32(KRP_BSS_7958, R(6));
    gm_set_u32(KRP_BSS_795C, R(0));
    BL(0x80A48574u, __register_global_object_809A2E40);
    R(3) = KRP_PTMF + 36;
    R(6) = KRP_PTMF + 48;
    R(5) = KRP_PTMF + 60;
    NV_R(26, gm_u32(KRP_PTMF + 36));
    R(12) = gm_u32(KRP_PTMF + 40);
    R(4) = KRP_STR_ATTACKST;
    R(11) = gm_u32(KRP_PTMF + 44);
    R(3) = KRP_BSS_7970;
    R(10) = gm_u32(KRP_PTMF + 48);
    R(9) = gm_u32(KRP_PTMF + 52);
    R(8) = gm_u32(KRP_PTMF + 56);
    R(7) = gm_u32(KRP_PTMF + 60);
    R(6) = gm_u32(KRP_PTMF + 64);
    R(0) = gm_u32(KRP_PTMF + 68);
    gm_set_u32(sp + 260, R(26));
    gm_set_u32(sp + 264, R(12));
    gm_set_u32(sp + 268, R(11));
    gm_set_u32(sp + 272, R(10));
    gm_set_u32(sp + 276, R(9));
    gm_set_u32(sp + 280, R(8));
    gm_set_u32(sp + 284, R(7));
    gm_set_u32(sp + 288, R(6));
    gm_set_u32(sp + 292, R(0));
    BL(0x80A485D4u, hle___ct__12dStateBase_cFPCc);
    R(3) = KRP_BSS_7970;
    NV_R(26, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = D_80A48BB0;
    R(11) = gm_u32(sp + 292);
    R(5) = KRP_BSS_7960;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
    gm_set_u32(KRP_BSS_7970, R(31));
    gm_set_u32(KRP_BSS_797C, R(26));
    gm_set_u32(KRP_BSS_7980, R(12));
    gm_set_u32(KRP_BSS_7984, R(11));
    gm_set_u32(KRP_BSS_7988, R(10));
    gm_set_u32(KRP_BSS_798C, R(9));
    gm_set_u32(KRP_BSS_7990, R(8));
    gm_set_u32(KRP_BSS_7994, R(7));
    gm_set_u32(KRP_BSS_7998, R(6));
    gm_set_u32(KRP_BSS_799C, R(0));
    BL(0x80A48630u, __register_global_object_809A2E40);
    R(3) = KRP_PTMF + 72;
    R(6) = KRP_PTMF + 84;
    R(5) = KRP_PTMF + 96;
    NV_R(26, gm_u32(KRP_PTMF + 72));
    R(12) = gm_u32(KRP_PTMF + 76);
    R(4) = KRP_STR_ATTACKMD;
    R(11) = gm_u32(KRP_PTMF + 80);
    R(3) = KRP_BSS_79B0;
    R(10) = gm_u32(KRP_PTMF + 84);
    R(9) = gm_u32(KRP_PTMF + 88);
    R(8) = gm_u32(KRP_PTMF + 92);
    R(7) = gm_u32(KRP_PTMF + 96);
    R(6) = gm_u32(KRP_PTMF + 100);
    R(0) = gm_u32(KRP_PTMF + 104);
    gm_set_u32(sp + 224, R(26));
    gm_set_u32(sp + 228, R(12));
    gm_set_u32(sp + 232, R(11));
    gm_set_u32(sp + 236, R(10));
    gm_set_u32(sp + 240, R(9));
    gm_set_u32(sp + 244, R(8));
    gm_set_u32(sp + 248, R(7));
    gm_set_u32(sp + 252, R(6));
    gm_set_u32(sp + 256, R(0));
    BL(0x80A48690u, hle___ct__12dStateBase_cFPCc);
    R(3) = KRP_BSS_79B0;
    NV_R(26, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = D_80A48BB0;
    R(11) = gm_u32(sp + 256);
    R(5) = KRP_BSS_79A0;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(KRP_BSS_79B0, R(31));
    gm_set_u32(KRP_BSS_79BC, R(26));
    gm_set_u32(KRP_BSS_79C0, R(12));
    gm_set_u32(KRP_BSS_79C4, R(11));
    gm_set_u32(KRP_BSS_79C8, R(10));
    gm_set_u32(KRP_BSS_79CC, R(9));
    gm_set_u32(KRP_BSS_79D0, R(8));
    gm_set_u32(KRP_BSS_79D4, R(7));
    gm_set_u32(KRP_BSS_79D8, R(6));
    gm_set_u32(KRP_BSS_79DC, R(0));
    BL(0x80A486ECu, __register_global_object_809A2E40);
    R(3) = KRP_PTMF + 108;
    R(6) = KRP_PTMF + 120;
    R(5) = KRP_PTMF + 132;
    NV_R(26, gm_u32(KRP_PTMF + 108));
    R(12) = gm_u32(KRP_PTMF + 112);
    R(4) = KRP_STR_ATTACKMDBOYON;
    R(11) = gm_u32(KRP_PTMF + 116);
    R(3) = KRP_BSS_79F0;
    R(10) = gm_u32(KRP_PTMF + 120);
    R(9) = gm_u32(KRP_PTMF + 124);
    R(8) = gm_u32(KRP_PTMF + 128);
    R(7) = gm_u32(KRP_PTMF + 132);
    R(6) = gm_u32(KRP_PTMF + 136);
    R(0) = gm_u32(KRP_PTMF + 140);
    gm_set_u32(sp + 188, R(26));
    gm_set_u32(sp + 192, R(12));
    gm_set_u32(sp + 196, R(11));
    gm_set_u32(sp + 200, R(10));
    gm_set_u32(sp + 204, R(9));
    gm_set_u32(sp + 208, R(8));
    gm_set_u32(sp + 212, R(7));
    gm_set_u32(sp + 216, R(6));
    gm_set_u32(sp + 220, R(0));
    BL(0x80A4874Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = KRP_BSS_79F0;
    NV_R(26, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = D_80A48BB0;
    R(11) = gm_u32(sp + 220);
    R(5) = KRP_BSS_79E0;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(KRP_BSS_79F0, R(31));
    gm_set_u32(KRP_BSS_79FC, R(26));
    gm_set_u32(KRP_BSS_7A00, R(12));
    gm_set_u32(KRP_BSS_7A04, R(11));
    gm_set_u32(KRP_BSS_7A08, R(10));
    gm_set_u32(KRP_BSS_7A0C, R(9));
    gm_set_u32(KRP_BSS_7A10, R(8));
    gm_set_u32(KRP_BSS_7A14, R(7));
    gm_set_u32(KRP_BSS_7A18, R(6));
    gm_set_u32(KRP_BSS_7A1C, R(0));
    BL(0x80A487A8u, __register_global_object_809A2E40);
    R(3) = KRP_PTMF + 144;
    R(6) = KRP_PTMF + 156;
    R(5) = KRP_PTMF + 168;
    NV_R(26, gm_u32(KRP_PTMF + 144));
    R(12) = gm_u32(KRP_PTMF + 148);
    R(4) = KRP_STR_ATTACK;
    R(11) = gm_u32(KRP_PTMF + 152);
    R(3) = KRP_BSS_7A30;
    R(10) = gm_u32(KRP_PTMF + 156);
    R(9) = gm_u32(KRP_PTMF + 160);
    R(8) = gm_u32(KRP_PTMF + 164);
    R(7) = gm_u32(KRP_PTMF + 168);
    R(6) = gm_u32(KRP_PTMF + 172);
    R(0) = gm_u32(KRP_PTMF + 176);
    gm_set_u32(sp + 152, R(26));
    gm_set_u32(sp + 156, R(12));
    gm_set_u32(sp + 160, R(11));
    gm_set_u32(sp + 164, R(10));
    gm_set_u32(sp + 168, R(9));
    gm_set_u32(sp + 172, R(8));
    gm_set_u32(sp + 176, R(7));
    gm_set_u32(sp + 180, R(6));
    gm_set_u32(sp + 184, R(0));
    BL(0x80A48808u, hle___ct__12dStateBase_cFPCc);
    R(3) = KRP_BSS_7A30;
    NV_R(26, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = D_80A48BB0;
    R(11) = gm_u32(sp + 184);
    R(5) = KRP_BSS_7A20;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(KRP_BSS_7A30, R(31));
    gm_set_u32(KRP_BSS_7A3C, R(26));
    gm_set_u32(KRP_BSS_7A40, R(12));
    gm_set_u32(KRP_BSS_7A44, R(11));
    gm_set_u32(KRP_BSS_7A48, R(10));
    gm_set_u32(KRP_BSS_7A4C, R(9));
    gm_set_u32(KRP_BSS_7A50, R(8));
    gm_set_u32(KRP_BSS_7A54, R(7));
    gm_set_u32(KRP_BSS_7A58, R(6));
    gm_set_u32(KRP_BSS_7A5C, R(0));
    BL(0x80A48864u, __register_global_object_809A2E40);
    R(3) = KRP_PTMF + 180;
    R(6) = KRP_PTMF + 192;
    R(5) = KRP_PTMF + 204;
    NV_R(26, gm_u32(KRP_PTMF + 180));
    R(12) = gm_u32(KRP_PTMF + 184);
    R(4) = KRP_STR_EXPLODE;
    R(11) = gm_u32(KRP_PTMF + 188);
    R(3) = KRP_BSS_7A70;
    R(10) = gm_u32(KRP_PTMF + 192);
    R(9) = gm_u32(KRP_PTMF + 196);
    R(8) = gm_u32(KRP_PTMF + 200);
    R(7) = gm_u32(KRP_PTMF + 204);
    R(6) = gm_u32(KRP_PTMF + 208);
    R(0) = gm_u32(KRP_PTMF + 212);
    gm_set_u32(sp + 116, R(26));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80A488C4u, hle___ct__12dStateBase_cFPCc);
    R(3) = KRP_BSS_7A70;
    NV_R(26, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = D_80A48BB0;
    R(11) = gm_u32(sp + 148);
    R(5) = KRP_BSS_7A60;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(KRP_BSS_7A70, R(31));
    gm_set_u32(KRP_BSS_7A7C, R(26));
    gm_set_u32(KRP_BSS_7A80, R(12));
    gm_set_u32(KRP_BSS_7A84, R(11));
    gm_set_u32(KRP_BSS_7A88, R(10));
    gm_set_u32(KRP_BSS_7A8C, R(9));
    gm_set_u32(KRP_BSS_7A90, R(8));
    gm_set_u32(KRP_BSS_7A94, R(7));
    gm_set_u32(KRP_BSS_7A98, R(6));
    gm_set_u32(KRP_BSS_7A9C, R(0));
    BL(0x80A48920u, __register_global_object_809A2E40);
    R(5) = KRP_DATA_6410;
    R(4) = KRP_DATA_641C;
    R(3) = KRP_DATA_6428;
    R(11) = gm_u32(KRP_DATA_6410);
    R(10) = gm_u32(KRP_DATA_6414);
    NV_R(26, KRP_STR_DIEFUMI);
    R(9) = gm_u32(KRP_DATA_6418);
    R(8) = gm_u32(KRP_DATA_641C);
    R(7) = gm_u32(KRP_DATA_6420);
    R(6) = gm_u32(KRP_DATA_6424);
    R(5) = gm_u32(KRP_DATA_6428);
    R(4) = gm_u32(KRP_DATA_642C);
    R(0) = gm_u32(KRP_DATA_6430);
    gm_set_u32(sp + 80, R(11));
    gm_set_u32(sp + 84, R(10));
    gm_set_u32(sp + 88, R(9));
    gm_set_u32(sp + 92, R(8));
    gm_set_u32(sp + 96, R(7));
    gm_set_u32(sp + 100, R(6));
    gm_set_u32(sp + 104, R(5));
    gm_set_u32(sp + 108, R(4));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A4897Cu, hle_fn_3_A5EC0);
    NV_R(27, R(3));
    R(4) = R(26);
    R(3) = KRP_BSS_7AAC;
    BL(0x80A4898Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = KRP_BSS_7AAC;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    NV_R(30, 0x80AF0000u);
    R(11) = gm_u32(sp + 112);
    NV_R(30, KRP_DATA_65A4);
    R(10) = gm_u32(sp + 92);
    NV_R(31, 0x80A50000u);
    R(9) = gm_u32(sp + 96);
    R(4) = D_80A48C10;
    R(8) = gm_u32(sp + 100);
    R(5) = KRP_BSS_7AA0;
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(KRP_BSS_7AB8, R(26));
    gm_set_u32(KRP_BSS_7ABC, R(12));
    gm_set_u32(KRP_BSS_7AC0, R(11));
    gm_set_u32(KRP_BSS_7AC4, R(10));
    gm_set_u32(KRP_BSS_7AC8, R(9));
    gm_set_u32(KRP_BSS_7ACC, R(8));
    gm_set_u32(KRP_BSS_7AD0, R(7));
    gm_set_u32(KRP_BSS_7AD4, R(6));
    gm_set_u32(KRP_BSS_7AD8, R(0));
    gm_set_u32(KRP_BSS_7AAC, R(30));
    gm_set_u32(KRP_BSS_7ADC, R(27));
    BL(0x80A489F8u, __register_global_object_809A2E40);
    R(5) = KRP_DATA_6434;
    R(4) = KRP_DATA_6440;
    R(3) = KRP_DATA_644C;
    R(11) = gm_u32(KRP_DATA_6434);
    R(10) = gm_u32(KRP_DATA_6438);
    NV_R(27, KRP_STR_DIEFALL);
    R(9) = gm_u32(KRP_DATA_643C);
    R(8) = gm_u32(KRP_DATA_6440);
    R(7) = gm_u32(KRP_DATA_6444);
    R(6) = gm_u32(KRP_DATA_6448);
    R(5) = gm_u32(KRP_DATA_644C);
    R(4) = gm_u32(KRP_DATA_6450);
    R(0) = gm_u32(KRP_DATA_6454);
    gm_set_u32(sp + 44, R(11));
    gm_set_u32(sp + 48, R(10));
    gm_set_u32(sp + 52, R(9));
    gm_set_u32(sp + 56, R(8));
    gm_set_u32(sp + 60, R(7));
    gm_set_u32(sp + 64, R(6));
    gm_set_u32(sp + 68, R(5));
    gm_set_u32(sp + 72, R(4));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A48A54u, hle_fn_3_A5EB0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = KRP_BSS_7AEC;
    BL(0x80A48A64u, hle___ct__12dStateBase_cFPCc);
    R(3) = KRP_BSS_7AEC;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80A48C10;
    R(11) = gm_u32(sp + 76);
    R(5) = KRP_BSS_7AE0;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(KRP_BSS_7AF8, R(27));
    gm_set_u32(KRP_BSS_7AFC, R(12));
    gm_set_u32(KRP_BSS_7B00, R(11));
    gm_set_u32(KRP_BSS_7B04, R(10));
    gm_set_u32(KRP_BSS_7B08, R(9));
    gm_set_u32(KRP_BSS_7B0C, R(8));
    gm_set_u32(KRP_BSS_7B10, R(7));
    gm_set_u32(KRP_BSS_7B14, R(6));
    gm_set_u32(KRP_BSS_7B18, R(0));
    gm_set_u32(KRP_BSS_7AEC, R(30));
    gm_set_u32(KRP_BSS_7B1C, R(26));
    BL(0x80A48AC4u, __register_global_object_809A2E40);
    R(5) = KRP_DATA_6458;
    R(4) = KRP_DATA_6464;
    R(3) = KRP_DATA_6470;
    R(11) = gm_u32(KRP_DATA_6458);
    R(10) = gm_u32(KRP_DATA_645C);
    NV_R(27, KRP_STR_DIEBIGFALL);
    R(9) = gm_u32(KRP_DATA_6460);
    R(8) = gm_u32(KRP_DATA_6464);
    R(7) = gm_u32(KRP_DATA_6468);
    R(6) = gm_u32(KRP_DATA_646C);
    R(5) = gm_u32(KRP_DATA_6470);
    R(4) = gm_u32(KRP_DATA_6474);
    R(0) = gm_u32(KRP_DATA_6478);
    gm_set_u32(sp + 8, R(11));
    gm_set_u32(sp + 12, R(10));
    gm_set_u32(sp + 16, R(9));
    gm_set_u32(sp + 20, R(8));
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    gm_set_u32(sp + 36, R(4));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A48B20u, hle_fn_3_A5EA0);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = KRP_BSS_7B2C;
    BL(0x80A48B30u, hle___ct__12dStateBase_cFPCc);
    R(3) = KRP_BSS_7B2C;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = D_80A48C10;
    R(11) = gm_u32(sp + 40);
    R(5) = KRP_BSS_7B20;
    R(10) = gm_u32(sp + 20);
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(KRP_BSS_7B38, R(27));
    gm_set_u32(KRP_BSS_7B3C, R(12));
    gm_set_u32(KRP_BSS_7B40, R(11));
    gm_set_u32(KRP_BSS_7B44, R(10));
    gm_set_u32(KRP_BSS_7B48, R(9));
    gm_set_u32(KRP_BSS_7B4C, R(8));
    gm_set_u32(KRP_BSS_7B50, R(7));
    gm_set_u32(KRP_BSS_7B54, R(6));
    gm_set_u32(KRP_BSS_7B58, R(0));
    gm_set_u32(KRP_BSS_7B2C, R(30));
    gm_set_u32(KRP_BSS_7B5C, R(29));
    BL(0x80A48B90u, __register_global_object_809A2E40);
    R(11) = sp + 368;
}

/* 0x80A48C70: a state's base StateID (sFStateVirtualID_c: returns StateID_DieBigFall__5dEn_c, 0x80357C34) - (gm_en_enemies.c, keronpa_base_state_diebigfall_48c70: returns dEn_c::StateID_DieBigFall 0x80357C34) */
static void krp_superID_DieBigFall(GM_CTX) {
    R(3) = D_80357C34;
}

/* 0x80A48C80: a state's base StateID (sFStateVirtualID_c: returns StateID_DieFall__5dEn_c, 0x80357BF4) - (gm_en_enemies.c, keronpa_base_state_diefall_48c80: returns dEn_c::StateID_DieFall 0x80357BF4) */
static void krp_superID_DieFall(GM_CTX) {
    R(3) = D_80357BF4;
}

/* 0x80A48C90: a state's base StateID (sFStateVirtualID_c: returns StateID_DieFumi__5dEn_c, 0x80357BB4) - (gm_en_enemies.c, keronpa_base_state_diefumi_48c90: returns dEn_c::StateID_DieFumi 0x80357BB4) */
static void krp_superID_DieFumi(GM_CTX) {
    R(3) = D_80357BB4;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void en10_test_hook(GM_CTX);   /* (below: RT_TEST_EN10, RT_GM_SELFTEST=en10) */
GM_HLE_INT (fn_3_95C70, A(0), JD_SIZE) { jd_build(GM_PASS); }
GM_HLE_VOID(fn_3_95CA0, A(0), JD_SIZE) { jd_f8A70(GM_PASS); }
GM_HLE_VOID(fn_3_95D40, A(0), JD_SIZE) { jd_f8B10(GM_PASS); }
GM_HLE_INT (fn_3_95D80, A(0), JD_SIZE) { jd_create(GM_PASS); }
GM_HLE_INT (fn_3_95F60, A(0), JD_SIZE) { en10_test_hook(GM_PASS); jd_execute(GM_PASS); }
GM_HLE_INT (fn_3_960C0, A(0), JD_SIZE) { jd_preDraw(GM_PASS); }
GM_HLE_INT (fn_3_96100, A(0), JD_SIZE) { jd_draw(GM_PASS); }
GM_HLE_INT (fn_3_96130, A(0), JD_SIZE) { jd_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_96140, A(0), JD_SIZE) { jd_f8F10(GM_PASS); }
GM_HLE_VOID(fn_3_96380, A(0), JD_SIZE) { jd_f9150(GM_PASS); }
GM_HLE_VOID(fn_3_96410, A(0), JD_SIZE) { jd_f91E0(GM_PASS); }
GM_HLE_VOID(fn_3_964E0, A(0), JD_SIZE) { jd_callback_92B0(GM_PASS); }
GM_HLE_VOID(fn_3_96600, A(0), JD_SIZE) { jd_f93D0(GM_PASS); }
GM_HLE_VOID(fn_3_966B0, A(0), JD_SIZE) { jd_kill(GM_PASS); }
GM_HLE_VOID(fn_3_966C0, A(0), JD_SIZE) { jd_f9490(GM_PASS); }
GM_HLE_VOID(fn_3_966F0, A(0), JD_SIZE) { jd_vf74(GM_PASS); }
GM_HLE_VOID(fn_3_96780, A(0), JD_SIZE) { jd_itemPickedUp(GM_PASS); }
GM_HLE_VOID(fn_3_967E0, A(0), JD_SIZE) { jd_f95B0(GM_PASS); }
GM_HLE_VOID(fn_3_968A0, A(0), JD_SIZE) { jd_f9670(GM_PASS); }
GM_HLE_VOID(fn_3_968D0, A(0), JD_SIZE) { jd_f96A0(GM_PASS); }
GM_HLE_VOID(fn_3_96C20, A(0), JD_SIZE) { jd_f99F0(GM_PASS); }
GM_HLE_VOID(fn_3_96CD0, A(0), JD_SIZE) { jd_f9AA0(GM_PASS); }
GM_HLE_VOID(fn_3_97020, A(0), JD_SIZE) { jd_f9DF0(GM_PASS); }
GM_HLE_VOID(fn_3_97090, A(0), JD_SIZE) { jd_f9E60(GM_PASS); }
GM_HLE_VOID(fn_3_97270, A(0), JD_SIZE) { jd_initializeState_CarryUp(GM_PASS); }
GM_HLE_VOID(fn_3_97280, A(0), JD_SIZE) { jd_finalizeState_CarryUp(GM_PASS); }
GM_HLE_VOID(fn_3_972E0, A(0), JD_SIZE) { jd_executeState_CarryUp(GM_PASS); }
GM_HLE_VOID(fn_3_97440, A(0), JD_SIZE) { jd_initializeState_CarryUpThrow(GM_PASS); }
GM_HLE_VOID(fn_3_97550, A(0), JD_SIZE) { jd_finalizeState_CarryUpThrow(GM_PASS); }
GM_HLE_VOID(fn_3_97560, A(0), JD_SIZE) { jd_executeState_CarryUpThrow(GM_PASS); }
GM_HLE_VOID(fn_3_976B0, A(0), JD_SIZE) { jd_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_976C0, A(0), JD_SIZE) { jd_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_976D0, A(0), JD_SIZE) { jd_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_97810, A(0), JD_SIZE) { jd_initializeState_EatOut(GM_PASS); }
GM_HLE_VOID(fn_3_978B0, A(0), JD_SIZE) { jd_finalizeState_EatOut(GM_PASS); }
GM_HLE_VOID(fn_3_978D0, A(0), JD_SIZE) { jd_executeState_EatOut(GM_PASS); }
GM_HLE_VOID(fn_3_979A0, A(0), JD_SIZE) { jd_setDeathInfo_Quake(GM_PASS); }
GM_HLE_VOID(fn_3_979B0, A(0), JD_SIZE) { jd_add2ToYSpeed(GM_PASS); }
GM_HLE_INT (fn_3_979C0, A(0), JD_SIZE) { jd_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_97A50, JD_SID_BASE, JD_SID_LEN) { jd_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_97E70, A(0), JD_SIZE) { jd_superID_EatOut(GM_PASS); }
GM_HLE_INT (fn_3_98160, A(0), JP_SIZE) { jp_build(GM_PASS); }
GM_HLE_INT (fn_3_98220, A(0), JP_SIZE) { jp_create(GM_PASS); }
GM_HLE_INT (fn_3_98330, A(0), JP_SIZE) { jp_execute(GM_PASS); }
GM_HLE_INT (fn_3_98380, A(0), JP_SIZE) { jp_draw(GM_PASS); }
GM_HLE_VOID(fn_3_98490, A(0), JP_SIZE) { jp_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_985C0, A(0), JP_SIZE) { jp_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_98690, A(0), JP_SIZE) { jp_fB460(GM_PASS); }
GM_HLE_INT (fn_3_98790, A(0), JP_SIZE) { jp_hitCallback_Slip(GM_PASS); }
GM_HLE_INT (fn_3_987A0, A(0), JP_SIZE) { jp_hitCallback_Fire(GM_PASS); }
GM_HLE_INT (fn_3_98860, A(0), JP_SIZE) { jp_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_3_98970, A(0), JP_SIZE) { jp_hitCallback_YoshiHipAttk(GM_PASS); }
GM_HLE_INT (fn_3_98980, A(0), JP_SIZE) { jp_hitCallback_Large(GM_PASS); }
GM_HLE_VOID(fn_3_98B20, A(0), JP_SIZE) { jp_fB8F0(GM_PASS); }
GM_HLE_VOID(fn_3_98CD0, A(0), JP_SIZE) { jp_fBAA0(GM_PASS); }
GM_HLE_VOID(fn_3_98D00, A(0), JP_SIZE) { jp_fBAD0(GM_PASS); }
GM_HLE_VOID(fn_3_98DB0, A(0), JP_SIZE) { jp_fBB80(GM_PASS); }
GM_HLE_VOID(fn_3_98EF0, A(0), JP_SIZE) { jp_initializeState_HitSpin(GM_PASS); }
GM_HLE_VOID(fn_3_98F40, A(0), JP_SIZE) { jp_finalizeState_HitSpin(GM_PASS); }
GM_HLE_VOID(fn_3_98F50, A(0), JP_SIZE) { jp_executeState_HitSpin(GM_PASS); }
GM_HLE_VOID(fn_3_98FC0, A(0), JP_SIZE) { jp_initializeState_HitSpinDown(GM_PASS); }
GM_HLE_VOID(fn_3_98FF0, A(0), JP_SIZE) { jp_finalizeState_HitSpinDown(GM_PASS); }
GM_HLE_VOID(fn_3_99000, A(0), JP_SIZE) { jp_executeState_HitSpinDown(GM_PASS); }
GM_HLE_VOID(fn_3_99040, A(0), JP_SIZE) { jp_initializeState_Swim(GM_PASS); }
GM_HLE_VOID(fn_3_990F0, A(0), JP_SIZE) { jp_finalizeState_Swim(GM_PASS); }
GM_HLE_VOID(fn_3_99100, A(0), JP_SIZE) { jp_executeState_Swim(GM_PASS); }
GM_HLE_VOID(fn_3_99270, A(0), JP_SIZE) { jp_initializeState_JumpWait(GM_PASS); }
GM_HLE_VOID(fn_3_99360, A(0), JP_SIZE) { jp_finalizeState_JumpWait(GM_PASS); }
GM_HLE_VOID(fn_3_99370, A(0), JP_SIZE) { jp_executeState_JumpWait(GM_PASS); }
GM_HLE_VOID(fn_3_99460, A(0), JP_SIZE) { jp_initializeState_JumpReary(GM_PASS); }
GM_HLE_VOID(fn_3_99480, A(0), JP_SIZE) { jp_finalizeState_JumpReary(GM_PASS); }
GM_HLE_VOID(fn_3_99490, A(0), JP_SIZE) { jp_executeState_JumpReary(GM_PASS); }
GM_HLE_VOID(fn_3_99570, A(0), JP_SIZE) { jp_initializeState_Jump(GM_PASS); }
GM_HLE_VOID(fn_3_995C0, A(0), JP_SIZE) { jp_finalizeState_Jump(GM_PASS); }
GM_HLE_VOID(fn_3_995E0, A(0), JP_SIZE) { jp_executeState_Jump(GM_PASS); }
GM_HLE_VOID(fn_3_99750, A(0), JP_SIZE) { jp_initializeState_DieOther(GM_PASS); }
GM_HLE_VOID(fn_3_997E0, A(0), JP_SIZE) { jp_finalizeState_DieOther(GM_PASS); }
GM_HLE_VOID(fn_3_997F0, A(0), JP_SIZE) { jp_executeState_DieOther(GM_PASS); }
GM_HLE_VOID(fn_3_99920, A(0), JP_SIZE) { jp_initializeState_EatOut(GM_PASS); }
GM_HLE_VOID(fn_3_99A70, A(0), JP_SIZE) { jp_finalizeState_EatOut(GM_PASS); }
GM_HLE_VOID(fn_3_99A80, A(0), JP_SIZE) { jp_executeState_EatOut(GM_PASS); }
GM_HLE_INT (fn_3_99C40, A(0), JP_SIZE) { jp_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_99CD0, JP_SID_BASE, JP_SID_LEN) { jp_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_9A400, A(0), JP_SIZE) { jp_superID_EatOut(GM_PASS); }
GM_HLE_INT (fn_3_9A410, A(0), JP_SIZE) { jp_superID_HitSpin(GM_PASS); }
GM_HLE_INT (fn_3_9A420, A(0), JP_SIZE) { jp_superID_DieOther(GM_PASS); }
GM_HLE_INT (fn_3_9A710, A(0), KTH_SIZE) { kth_build(GM_PASS); }
GM_HLE_INT (fn_3_9A800, A(0), KTH_SIZE) { kth_create(GM_PASS); }
GM_HLE_INT (fn_3_9AA60, A(0), KTH_SIZE) { kth_execute(GM_PASS); }
GM_HLE_INT (fn_3_9AB30, A(0), KTH_SIZE) { kth_draw(GM_PASS); }
GM_HLE_INT (fn_3_9AE10, A(0), KTH_SIZE) { kth_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_9AE40, A(0), KTH_SIZE) { kth_isOutOfView(GM_PASS); }
GM_HLE_VOID(fn_3_9AE58, A(0), KTH_SIZE) { kth_fDC28(GM_PASS); }
GM_HLE_VOID(fn_3_9AE60, A(0), KTH_SIZE) { kth_fDC30(GM_PASS); }
GM_HLE_VOID(fn_3_9AE90, A(0), KTH_SIZE) { kth_fDC60(GM_PASS); }
GM_HLE_VOID(fn_3_9AF00, A(0), KTH_SIZE) { kth_fDCD0(GM_PASS); }
GM_HLE_VOID(fn_3_9AF80, A(0), KTH_SIZE) { kth_fDD50(GM_PASS); }
GM_HLE_VOID(fn_3_9B0C0, A(0), KTH_SIZE) { kth_fDE90(GM_PASS); }
GM_HLE_VOID(fn_3_9B190, A(0), KTH_SIZE) { kth_fDF60(GM_PASS); }
GM_HLE_VOID(fn_3_9B1C0, A(0), KTH_SIZE) { kth_fDF90(GM_PASS); }
GM_HLE_VOID(fn_3_9B1F0, A(0), KTH_SIZE) { kth_fDFC0(GM_PASS); }
GM_HLE_VOID(fn_3_9B220, A(0), KTH_SIZE) { kth_fDFF0(GM_PASS); }
GM_HLE_VOID(fn_3_9B2D0, A(0), KTH_SIZE) { kth_callback_E0A0(GM_PASS); }
GM_HLE_VOID(fn_3_9B780, A(0), KTH_SIZE) { kth_callback_E550(GM_PASS); }
GM_HLE_INT (fn_3_9B890, A(0), KTH_SIZE) { kth_dtor(GM_PASS); }
GM_HLE_INT (fn_3_9B970, A(0), KNB_SIZE) { knb_build(GM_PASS); }
GM_HLE_INT (fn_3_9BA00, A(0), KNB_SIZE) { knb_create(GM_PASS); }
GM_HLE_INT (fn_3_9BB60, A(0), KNB_SIZE) { knb_execute(GM_PASS); }
GM_HLE_INT (fn_3_9BC00, A(0), KNB_SIZE) { knb_draw(GM_PASS); }
GM_HLE_INT (fn_3_9BC60, A(0), KNB_SIZE) { knb_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_9BC70, A(0), KNB_SIZE) { knb_vf5C(GM_PASS); }
GM_HLE_VOID(fn_3_9BC80, A(0), KNB_SIZE) { knb_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_9BD20, A(0), KNB_SIZE) { knb_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_9BD90, A(0), KNB_SIZE) { knb_vf8C(GM_PASS); }
GM_HLE_VOID(fn_3_9BDC0, A(0), KNB_SIZE) { knb_CreateIceActors(GM_PASS); }
GM_HLE_VOID(fn_3_9BEE0, A(0), KNB_SIZE) { knb_vf230(GM_PASS); }
GM_HLE_VOID(fn_3_9BF60, A(0), KNB_SIZE) { knb_vf234(GM_PASS); }
GM_HLE_VOID(fn_3_9BF70, A(0), KNB_SIZE) { knb_vf238(GM_PASS); }
GM_HLE_VOID(fn_3_9BF90, A(0), KNB_SIZE) { knb_fED60(GM_PASS); }
GM_HLE_VOID(fn_3_9BFE0, A(0), KNB_SIZE) { knb_fEDB0(GM_PASS); }
GM_HLE_VOID(fn_3_9C230, A(0), KNB_SIZE) { knb_fF000(GM_PASS); }
GM_HLE_VOID(fn_3_9C3A0, A(0), KNB_SIZE) { knb_fF170(GM_PASS); }
GM_HLE_VOID(fn_3_9C430, A(0), KNB_SIZE) { knb_fF200(GM_PASS); }
GM_HLE_VOID(fn_3_9C5A0, A(0), KNB_SIZE) { knb_fF370(GM_PASS); }
GM_HLE_VOID(fn_3_9C680, A(0), KNB_SIZE) { knb_fF450(GM_PASS); }
GM_HLE_VOID(fn_3_9C6D0, A(0), KNB_SIZE) { knb_fF4A0(GM_PASS); }
GM_HLE_VOID(fn_3_9C740, A(0), KNB_SIZE) { knb_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_9C760, A(0), KNB_SIZE) { knb_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_9C770, A(0), KNB_SIZE) { knb_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_9C880, A(0), KNB_SIZE) { knb_initializeState_RockUp(GM_PASS); }
GM_HLE_VOID(fn_3_9C8A0, A(0), KNB_SIZE) { knb_finalizeState_RockUp(GM_PASS); }
GM_HLE_VOID(fn_3_9C8B0, A(0), KNB_SIZE) { knb_executeState_RockUp(GM_PASS); }
GM_HLE_VOID(fn_3_9C980, A(0), KNB_SIZE) { knb_initializeState_Jump(GM_PASS); }
GM_HLE_VOID(fn_3_9C9E0, A(0), KNB_SIZE) { knb_finalizeState_Jump(GM_PASS); }
GM_HLE_VOID(fn_3_9C9F0, A(0), KNB_SIZE) { knb_executeState_Jump(GM_PASS); }
GM_HLE_VOID(fn_3_9CAE0, A(0), KNB_SIZE) { knb_initializeState_BackMove(GM_PASS); }
GM_HLE_VOID(fn_3_9CBE0, A(0), KNB_SIZE) { knb_finalizeState_BackMove(GM_PASS); }
GM_HLE_VOID(fn_3_9CBF0, A(0), KNB_SIZE) { knb_executeState_BackMove(GM_PASS); }
GM_HLE_VOID(fn_3_9CD20, A(0), KNB_SIZE) { knb_initializeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_9CDD0, A(0), KNB_SIZE) { knb_finalizeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_9CDE0, A(0), KNB_SIZE) { knb_executeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_9CE30, A(0), KNB_SIZE) { knb_initializeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_9CEE0, A(0), KNB_SIZE) { knb_finalizeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_9CEF0, A(0), KNB_SIZE) { knb_executeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_9CF40, A(0), KNB_SIZE) { knb_vf254(GM_PASS); }
GM_HLE_INT (fn_3_9CF70, A(0), KNB_SIZE) { knb_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_9D000, KNB_SID_BASE, KNB_SID_LEN) { knb_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_9D5A0, A(0), KNB_SIZE) { knb_superID_DieFall(GM_PASS); }
GM_HLE_INT (fn_3_9D5B0, A(0), KNB_SIZE) { knb_superID_DieFumi(GM_PASS); }
GM_HLE_INT (fn_3_9D8A0, A(0), KNT_SIZE) { knt_build(GM_PASS); }
GM_HLE_INT (fn_3_9D910, A(0), KNT_SIZE) { knt_create(GM_PASS); }
GM_HLE_INT (fn_3_9DAA0, A(0), KNT_SIZE) { knt_execute(GM_PASS); }
GM_HLE_INT (fn_3_9DC80, A(0), KNT_SIZE) { knt_draw(GM_PASS); }
GM_HLE_INT (fn_3_9DCB0, A(0), KNT_SIZE) { knt_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_9DCC0, A(0), KNT_SIZE) { knt_f0A90(GM_PASS); }
GM_HLE_VOID(fn_3_9DDA0, A(0), KNT_SIZE) { knt_f0B70(GM_PASS); }
GM_HLE_VOID(fn_3_9DE50, A(0), KNT_SIZE) { knt_f0C20(GM_PASS); }
GM_HLE_VOID(fn_3_9DF40, A(0), KNT_SIZE) { knt_vf8C(GM_PASS); }
GM_HLE_VOID(fn_3_9DFA0, A(0), KNT_SIZE) { knt_vfA4(GM_PASS); }
GM_HLE_VOID(fn_3_9DFE0, A(0), KNT_SIZE) { knt_f0DB0(GM_PASS); }
GM_HLE_VOID(fn_3_9E000, A(0), KNT_SIZE) { knt_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_9E080, A(0), KNT_SIZE) { knt_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_INT (fn_3_9E0F0, A(0), KNT_SIZE) { knt_hitCallback_Star(GM_PASS); }
GM_HLE_INT (fn_3_9E120, A(0), KNT_SIZE) { knt_hitCallback_Shell(GM_PASS); }
GM_HLE_INT (fn_3_9E150, A(0), KNT_SIZE) { knt_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_3_9E1D0, A(0), KNT_SIZE) { knt_hitCallback_YoshiHipAttk(GM_PASS); }
GM_HLE_INT (fn_3_9E200, A(0), KNT_SIZE) { knt_hitCallback_Spin(GM_PASS); }
GM_HLE_VOID(fn_3_9E230, A(0), KNT_SIZE) { knt_vf278(GM_PASS); }
GM_HLE_VOID(fn_3_9E240, A(0), KNT_SIZE) { knt_vf268(GM_PASS); }
GM_HLE_VOID(fn_3_9E250, A(0), KNT_SIZE) { knt_vf260(GM_PASS); }
GM_HLE_VOID(fn_3_9E260, A(0), KNT_SIZE) { knt_addMyActivePhysics(GM_PASS); }
GM_HLE_VOID(fn_3_9E270, A(0), KNT_SIZE) { knt_removeMyActivePhysics(GM_PASS); }
GM_HLE_VOID(fn_3_9E280, A(0), KNT_SIZE) { knt_vf25C(GM_PASS); }
GM_HLE_VOID(fn_3_9E290, A(0), KNT_SIZE) { knt_addScoreWhenHit(GM_PASS); }
GM_HLE_INT (fn_3_9E2A0, A(0), KNT_SIZE) { knt_hitCallback_Ice(GM_PASS); }
GM_HLE_INT (fn_3_9E2D0, A(0), KNT_SIZE) { knt_hitCallback_Fire(GM_PASS); }
GM_HLE_INT (fn_3_9E300, A(0), KNT_SIZE) { knt_dtor(GM_PASS); }
GM_HLE_INT (fn_3_9E380, A(0), KR_SIZE) { kr_build(GM_PASS); }
GM_HLE_VOID(fn_3_9E480, A(0), KR_SIZE) { kr_callback_1250(GM_PASS); }
GM_HLE_INT (fn_3_9E4C0, A(0), KR_SIZE) { kr_buildBig(GM_PASS); }
GM_HLE_INT (fn_3_9E5C0, A(0), KR_SIZE) { kr_create(GM_PASS); }
GM_HLE_INT (fn_3_9E7B0, A(0), KR_SIZE) { kr_execute(GM_PASS); }
GM_HLE_INT (fn_3_9EA00, A(0), KR_SIZE) { kr_draw(GM_PASS); }
GM_HLE_INT (fn_3_9EAC0, A(0), KR_SIZE) { kr_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_9EAD0, A(0), KR_SIZE) { kr_vf5C(GM_PASS); }
GM_HLE_VOID(fn_3_9EAE0, A(0), KR_SIZE) { kr_f18B0(GM_PASS); }
GM_HLE_VOID(fn_3_9EB60, A(0), KR_SIZE) { kr_f1930(GM_PASS); }
GM_HLE_VOID(fn_3_9ED10, A(0), KR_SIZE) { kr_f1AE0(GM_PASS); }
GM_HLE_VOID(fn_3_9EE30, A(0), KR_SIZE) { kr_Normal_VsEnHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_9EEF0, A(0), KR_SIZE) { kr_f1CC0(GM_PASS); }
GM_HLE_VOID(fn_3_9EF90, A(0), KR_SIZE) { kr_f1D60(GM_PASS); }
GM_HLE_VOID(fn_3_9F120, A(0), KR_SIZE) { kr_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_9F270, A(0), KR_SIZE) { kr_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_9F370, A(0), KR_SIZE) { kr_f2140(GM_PASS); }
GM_HLE_INT (fn_3_9F540, A(0), KR_SIZE) { kr_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_3_9F5A0, A(0), KR_SIZE) { kr_hitCallback_YoshiHipAttk(GM_PASS); }
GM_HLE_INT (fn_3_9F5B0, A(0), KR_SIZE) { kr_hitCallback_Star(GM_PASS); }
GM_HLE_INT (fn_3_9F5C0, A(0), KR_SIZE) { kr_hitCallback_Spin(GM_PASS); }
GM_HLE_INT (fn_3_9F5D0, A(0), KR_SIZE) { kr_hitCallback_Slip(GM_PASS); }
GM_HLE_VOID(fn_3_9F660, A(0), KR_SIZE) { kr_f2430(GM_PASS); }
GM_HLE_VOID(fn_3_9F67C, A(0), KR_SIZE) { kr_f244C(GM_PASS); }
GM_HLE_VOID(fn_3_9F680, A(0), KR_SIZE) { kr_vf260(GM_PASS); }
GM_HLE_VOID(fn_3_9F6F0, A(0), KR_SIZE) { kr_vf268(GM_PASS); }
GM_HLE_VOID(fn_3_9F760, A(0), KR_SIZE) { kr_vf278(GM_PASS); }
GM_HLE_VOID(fn_3_9F7D0, A(0), KR_SIZE) { kr_CreateIceActors(GM_PASS); }
GM_HLE_VOID(fn_3_9F980, A(0), KR_SIZE) { kr_vf230(GM_PASS); }
GM_HLE_VOID(fn_3_9F9E0, A(0), KR_SIZE) { kr_vf234(GM_PASS); }
GM_HLE_VOID(fn_3_9FA00, A(0), KR_SIZE) { kr_f27D0(GM_PASS); }
GM_HLE_VOID(fn_3_9FB80, A(0), KR_SIZE) { kr_f2950(GM_PASS); }
GM_HLE_VOID(fn_3_9FC60, A(0), KR_SIZE) { kr_f2A30(GM_PASS); }
GM_HLE_VOID(fn_3_9FCF0, A(0), KR_SIZE) { kr_f2AC0(GM_PASS); }
GM_HLE_VOID(fn_3_9FD80, A(0), KR_SIZE) { kr_f2B50(GM_PASS); }
GM_HLE_VOID(fn_3_9FE30, A(0), KR_SIZE) { kr_f2C00(GM_PASS); }
GM_HLE_VOID(fn_3_9FF90, A(0), KR_SIZE) { kr_f2D60(GM_PASS); }
GM_HLE_VOID(fn_3_9FFAC, A(0), KR_SIZE) { kr_f2D7C(GM_PASS); }
GM_HLE_VOID(fn_3_9FFB0, A(0), KR_SIZE) { kr_f2D80(GM_PASS); }
GM_HLE_VOID(fn_3_A00E0, A(0), KR_SIZE) { kr_f2EB0(GM_PASS); }
GM_HLE_VOID(fn_3_A0180, A(0), KR_SIZE) { kr_f2F50(GM_PASS); }
GM_HLE_VOID(fn_3_A01E0, A(0), KR_SIZE) { kr_f2FB0(GM_PASS); }
GM_HLE_VOID(fn_3_A0210, A(0), KR_SIZE) { kr_f2FE0(GM_PASS); }
GM_HLE_VOID(fn_3_A0250, A(0), KR_SIZE) { kr_f3020(GM_PASS); }
GM_HLE_VOID(fn_3_A0280, A(0), KR_SIZE) { kr_f3050(GM_PASS); }
GM_HLE_VOID(fn_3_A0360, A(0), KR_SIZE) { kr_f3130(GM_PASS); }
GM_HLE_VOID(fn_3_A03D0, A(0), KR_SIZE) { kr_initializeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_A0430, A(0), KR_SIZE) { kr_finalizeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_A0440, A(0), KR_SIZE) { kr_executeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_A05D0, A(0), KR_SIZE) { kr_initializeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_A0600, A(0), KR_SIZE) { kr_finalizeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_A0610, A(0), KR_SIZE) { kr_executeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_A06E0, A(0), KR_SIZE) { kr_initializeState_FumiStop(GM_PASS); }
GM_HLE_VOID(fn_3_A0740, A(0), KR_SIZE) { kr_finalizeState_FumiStop(GM_PASS); }
GM_HLE_VOID(fn_3_A0750, A(0), KR_SIZE) { kr_executeState_FumiStop(GM_PASS); }
GM_HLE_VOID(fn_3_A07E0, A(0), KR_SIZE) { kr_initializeState_Damage(GM_PASS); }
GM_HLE_VOID(fn_3_A0870, A(0), KR_SIZE) { kr_finalizeState_Damage(GM_PASS); }
GM_HLE_VOID(fn_3_A0880, A(0), KR_SIZE) { kr_executeState_Damage(GM_PASS); }
GM_HLE_VOID(fn_3_A0990, A(0), KR_SIZE) { kr_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_A09C0, A(0), KR_SIZE) { kr_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_A09D0, A(0), KR_SIZE) { kr_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_A0AA0, A(0), KR_SIZE) { kr_initializeState_GetUp(GM_PASS); }
GM_HLE_VOID(fn_3_A0AC0, A(0), KR_SIZE) { kr_finalizeState_GetUp(GM_PASS); }
GM_HLE_VOID(fn_3_A0B30, A(0), KR_SIZE) { kr_executeState_GetUp(GM_PASS); }
GM_HLE_VOID(fn_3_A0EA0, A(0), KR_SIZE) { kr_initializeState_SpinDie(GM_PASS); }
GM_HLE_VOID(fn_3_A0F30, A(0), KR_SIZE) { kr_finalizeState_SpinDie(GM_PASS); }
GM_HLE_VOID(fn_3_A0F40, A(0), KR_SIZE) { kr_executeState_SpinDie(GM_PASS); }
GM_HLE_VOID(fn_3_A0F90, A(0), KR_SIZE) { kr_initializeState_DieOther(GM_PASS); }
GM_HLE_VOID(fn_3_A0FA0, A(0), KR_SIZE) { kr_finalizeState_DieOther(GM_PASS); }
GM_HLE_VOID(fn_3_A0FB0, A(0), KR_SIZE) { kr_executeState_DieOther(GM_PASS); }
GM_HLE_VOID(fn_3_A0FC0, A(0), KR_SIZE) { kr_initializeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_A11C0, A(0), KR_SIZE) { kr_finalizeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_A11D0, A(0), KR_SIZE) { kr_executeState_DieFall(GM_PASS); }
GM_HLE_INT (fn_3_A12C0, A(0), KR_SIZE) { kr_hitCallback_WireNet(GM_PASS); }
GM_HLE_VOID(fn_3_A12D0, A(0), KR_SIZE) { kr_addScoreWhenHit(GM_PASS); }
GM_HLE_VOID(fn_3_A12E0, A(0), KR_SIZE) { kr_f40B0(GM_PASS); }
GM_HLE_INT (fn_3_A12F0, A(0), KR_SIZE) { kr_hitCallback_Fire(GM_PASS); }
GM_HLE_INT (fn_3_A1320, A(0), KR_SIZE) { kr_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_A13F0, KR_SID_BASE, KR_SID_LEN) { kr_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_A1BC0, A(0), KR_SIZE) { kr_superID_DieFall(GM_PASS); }
GM_HLE_INT (fn_3_A1BD0, A(0), KR_SIZE) { kr_superID_DieOther(GM_PASS); }
GM_HLE_INT (fn_3_A1EC0, A(0), KRH_SIZE) { krh_build(GM_PASS); }
GM_HLE_INT (fn_3_A1F50, A(0), KRH_SIZE) { krh_create(GM_PASS); }
GM_HLE_INT (fn_3_A2050, A(0), KRH_SIZE) { krh_execute(GM_PASS); }
GM_HLE_INT (fn_3_A20A0, A(0), KRH_SIZE) { krh_draw(GM_PASS); }
GM_HLE_INT (fn_3_A20E0, A(0), KRH_SIZE) { krh_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_A20F0, A(0), KRH_SIZE) { krh_f4EC0(GM_PASS); }
GM_HLE_VOID(fn_3_A2220, A(0), KRH_SIZE) { krh_f4FF0(GM_PASS); }
GM_HLE_VOID(fn_3_A2340, A(0), KRH_SIZE) { krh_setDeathInfo_Quake(GM_PASS); }
GM_HLE_VOID(fn_3_A2490, A(0), KRH_SIZE) { krh_f5260(GM_PASS); }
GM_HLE_VOID(fn_3_A2530, A(0), KRH_SIZE) { krh_f5300(GM_PASS); }
GM_HLE_VOID(fn_3_A25D0, A(0), KRH_SIZE) { krh_f53A0(GM_PASS); }
GM_HLE_VOID(fn_3_A27A0, A(0), KRH_SIZE) { krh_initializeState_DeadWait(GM_PASS); }
GM_HLE_VOID(fn_3_A27B0, A(0), KRH_SIZE) { krh_finalizeState_DeadWait(GM_PASS); }
GM_HLE_VOID(fn_3_A27C0, A(0), KRH_SIZE) { krh_executeState_DeadWait(GM_PASS); }
GM_HLE_VOID(fn_3_A27D0, A(0), KRH_SIZE) { krh_initializeState_Dead(GM_PASS); }
GM_HLE_VOID(fn_3_A28B0, A(0), KRH_SIZE) { krh_finalizeState_Dead(GM_PASS); }
GM_HLE_VOID(fn_3_A28C0, A(0), KRH_SIZE) { krh_executeState_Dead(GM_PASS); }
GM_HLE_VOID(fn_3_A2960, A(0), KRH_SIZE) { krh_initializeState_Vibration(GM_PASS); }
GM_HLE_VOID(fn_3_A2980, A(0), KRH_SIZE) { krh_finalizeState_Vibration(GM_PASS); }
GM_HLE_VOID(fn_3_A2990, A(0), KRH_SIZE) { krh_executeState_Vibration(GM_PASS); }
GM_HLE_VOID(fn_3_A2A30, A(0), KRH_SIZE) { krh_initializeState_Search(GM_PASS); }
GM_HLE_VOID(fn_3_A2A40, A(0), KRH_SIZE) { krh_finalizeState_Search(GM_PASS); }
GM_HLE_VOID(fn_3_A2A50, A(0), KRH_SIZE) { krh_executeState_Search(GM_PASS); }
GM_HLE_VOID(fn_3_A2BA0, A(0), KRH_SIZE) { krh_initializeState_SearchEnd(GM_PASS); }
GM_HLE_VOID(fn_3_A2BB0, A(0), KRH_SIZE) { krh_finalizeState_SearchEnd(GM_PASS); }
GM_HLE_VOID(fn_3_A2BC0, A(0), KRH_SIZE) { krh_executeState_SearchEnd(GM_PASS); }
GM_HLE_INT (fn_3_A2C10, A(0), KRH_SIZE) { krh_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_A2CA0, KRH_SID_BASE, KRH_SID_LEN) { krh_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_A3220, A(0), KRP_SIZE) { krp_build(GM_PASS); }
GM_HLE_VOID(fn_3_A3250, A(0), KRP_SIZE) { krp_f6020(GM_PASS); }
GM_HLE_VOID(fn_3_A33F0, A(0), KRP_SIZE) { krp_f61C0(GM_PASS); }
GM_HLE_VOID(fn_3_A3490, A(0), KRP_SIZE) { krp_f6260(GM_PASS); }
GM_HLE_VOID(fn_3_A34F0, A(0), KRP_SIZE) { krp_f62C0(GM_PASS); }
GM_HLE_VOID(fn_3_A3690, A(0), KRP_SIZE) { krp_f6460(GM_PASS); }
GM_HLE_VOID(fn_3_A36C0, A(0), KRP_SIZE) { krp_f6490(GM_PASS); }
GM_HLE_VOID(fn_3_A36F0, A(0), KRP_SIZE) { krp_f64C0(GM_PASS); }
GM_HLE_VOID(fn_3_A37E0, A(0), KRP_SIZE) { krp_f65B0(GM_PASS); }
GM_HLE_VOID(fn_3_A3870, A(0), KRP_SIZE) { krp_f6640(GM_PASS); }
GM_HLE_VOID(fn_3_A38E0, A(0), KRP_SIZE) { krp_f66B0(GM_PASS); }
GM_HLE_VOID(fn_3_A3910, A(0), KRP_SIZE) { krp_f66E0(GM_PASS); }
GM_HLE_VOID(fn_3_A3920, A(0), KRP_SIZE) { krp_f66F0(GM_PASS); }
GM_HLE_VOID(fn_3_A39A0, A(0), KRP_SIZE) { krp_f6770(GM_PASS); }
GM_HLE_VOID(fn_3_A3A80, A(0), KRP_SIZE) { krp_f6850(GM_PASS); }
GM_HLE_VOID(fn_3_A3B00, A(0), KRP_SIZE) { krp_CreateIceActors(GM_PASS); }
GM_HLE_VOID(fn_3_A3C10, A(0), KRP_SIZE) { krp_vf230(GM_PASS); }
GM_HLE_VOID(fn_3_A3C90, A(0), KRP_SIZE) { krp_eatIn(GM_PASS); }
GM_HLE_VOID(fn_3_A3CE0, A(0), KRP_SIZE) { krp_disableEatIn(GM_PASS); }
GM_HLE_VOID(fn_3_A3D40, A(0), KRP_SIZE) { krp_f6B10(GM_PASS); }
GM_HLE_VOID(fn_3_A3DD0, A(0), KRP_SIZE) { krp_f6BA0(GM_PASS); }
GM_HLE_VOID(fn_3_A3E60, A(0), KRP_SIZE) { krp_f6C30(GM_PASS); }
GM_HLE_VOID(fn_3_A3F30, A(0), KRP_SIZE) { krp_f6D00(GM_PASS); }
GM_HLE_VOID(fn_3_A3F80, A(0), KRP_SIZE) { krp_f6D50(GM_PASS); }
GM_HLE_VOID(fn_3_A4140, A(0), KRP_SIZE) { krp_doSomethingWithHardHitAndSoftHitEffects(GM_PASS); }
GM_HLE_INT (fn_3_A4160, A(0), KRP_SIZE) { krp_create(GM_PASS); }
GM_HLE_INT (fn_3_A4210, A(0), KRP_SIZE) { krp_execute(GM_PASS); }
GM_HLE_INT (fn_3_A43B0, A(0), KRP_SIZE) { krp_draw(GM_PASS); }
GM_HLE_INT (fn_3_A44F0, A(0), KRP_SIZE) { krp_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_A4520, A(0), KRP_SIZE) { krp_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_A4660, A(0), KRP_SIZE) { krp_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_INT (fn_3_A4790, A(0), KRP_SIZE) { krp_hitCallback_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_A4860, A(0), KRP_SIZE) { krp_vf238(GM_PASS); }
GM_HLE_VOID(fn_3_A48B0, A(0), KRP_SIZE) { krp_f7680(GM_PASS); }
GM_HLE_VOID(fn_3_A4A10, A(0), KRP_SIZE) { krp_initializeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_A4AC0, A(0), KRP_SIZE) { krp_finalizeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_A4AD0, A(0), KRP_SIZE) { krp_executeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_A4B20, A(0), KRP_SIZE) { krp_initializeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_A4C30, A(0), KRP_SIZE) { krp_finalizeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_A4C40, A(0), KRP_SIZE) { krp_executeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_A4C90, A(0), KRP_SIZE) { krp_initializeState_DieBigFall(GM_PASS); }
GM_HLE_VOID(fn_3_A4CA0, A(0), KRP_SIZE) { krp_finalizeState_DieBigFall(GM_PASS); }
GM_HLE_VOID(fn_3_A4CB0, A(0), KRP_SIZE) { krp_executeState_DieBigFall(GM_PASS); }
GM_HLE_VOID(fn_3_A4CC0, A(0), KRP_SIZE) { krp_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_A4E00, A(0), KRP_SIZE) { krp_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_A4E10, A(0), KRP_SIZE) { krp_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_A4F70, A(0), KRP_SIZE) { krp_initializeState_AttackSt(GM_PASS); }
GM_HLE_VOID(fn_3_A4FE0, A(0), KRP_SIZE) { krp_finalizeState_AttackSt(GM_PASS); }
GM_HLE_VOID(fn_3_A4FF0, A(0), KRP_SIZE) { krp_executeState_AttackSt(GM_PASS); }
GM_HLE_VOID(fn_3_A5060, A(0), KRP_SIZE) { krp_initializeState_AttackMd(GM_PASS); }
GM_HLE_VOID(fn_3_A50D0, A(0), KRP_SIZE) { krp_finalizeState_AttackMd(GM_PASS); }
GM_HLE_VOID(fn_3_A50E0, A(0), KRP_SIZE) { krp_executeState_AttackMd(GM_PASS); }
GM_HLE_VOID(fn_3_A5180, A(0), KRP_SIZE) { krp_initializeState_AttackMdBoyon(GM_PASS); }
GM_HLE_VOID(fn_3_A51C0, A(0), KRP_SIZE) { krp_finalizeState_AttackMdBoyon(GM_PASS); }
GM_HLE_VOID(fn_3_A51D0, A(0), KRP_SIZE) { krp_executeState_AttackMdBoyon(GM_PASS); }
GM_HLE_VOID(fn_3_A5270, A(0), KRP_SIZE) { krp_initializeState_Attack(GM_PASS); }
GM_HLE_VOID(fn_3_A5290, A(0), KRP_SIZE) { krp_finalizeState_Attack(GM_PASS); }
GM_HLE_VOID(fn_3_A52A0, A(0), KRP_SIZE) { krp_executeState_Attack(GM_PASS); }
GM_HLE_VOID(fn_3_A53C0, A(0), KRP_SIZE) { krp_initializeState_Explode(GM_PASS); }
GM_HLE_VOID(fn_3_A53E0, A(0), KRP_SIZE) { krp_finalizeState_Explode(GM_PASS); }
GM_HLE_VOID(fn_3_A53F0, A(0), KRP_SIZE) { krp_executeState_Explode(GM_PASS); }
GM_HLE_INT (fn_3_A55A0, A(0), KRP_SIZE) { krp_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_A56A0, KRP_SID_BASE, KRP_SID_LEN) { krp_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_A5EA0, A(0), KRP_SIZE) { krp_superID_DieBigFall(GM_PASS); }
GM_HLE_INT (fn_3_A5EB0, A(0), KRP_SIZE) { krp_superID_DieFall(GM_PASS); }
GM_HLE_INT (fn_3_A5EC0, A(0), KRP_SIZE) { krp_superID_DieFumi(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=en10)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included -, no loops, no addresses of the program: the empty ones, the states' small initializes /
   finalizes, the virtuals that return a constant, the small getters and setters; chosen by a script
   over the converted bodies) over a scratch object whose words are small numbers or pointers into
   the scratch (the low 128 KB, where a small number used as a pointer lands, compared and put back
   too); a further argument the body reads is a pointer into the scratch ('P'). Run once from
   the trampolines' execute (3-35: RT_WARP=2,34,0,0, from the start). Not here: what needs the
   models, the background, the players, the sounds and the state machines. */
#define E10_SCRATCH         0x80380000u
#define E10_SCRATCH_LEN     0x2000      /* (the classes are up to 0xC90 bytes) */
#define E10_S_PTR           (E10_SCRATCH + 0x1000)
#define E10_S_PTRS          0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define E10_LOWMEM          0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define E10_LOWMEM_LEN      0x20000
#define E10_ROUNDS          300
static const gm_test_t e10_tests[] = {
    GM_TEST(fn_3_96130, GMV_RET, ""), GM_TEST(fn_3_966C0, 0, ""), GM_TEST(fn_3_968A0, 0, "P"), GM_TEST(fn_3_97270, 0, ""),
    GM_TEST(fn_3_979A0, 0, ""), GM_TEST(fn_3_979B0, 0, ""), GM_TEST(fn_3_98F40, 0, ""), GM_TEST(fn_3_98FF0, 0, ""),
    GM_TEST(fn_3_990F0, 0, ""), GM_TEST(fn_3_99360, 0, ""), GM_TEST(fn_3_99480, 0, ""), GM_TEST(fn_3_997E0, 0, ""),
    GM_TEST(fn_3_99A70, 0, ""), GM_TEST(fn_3_9AE58, 0, ""), GM_TEST(fn_3_9AE60, 0, ""), GM_TEST(fn_3_9AE90, 0, "PP"),
    GM_TEST(fn_3_9BC60, GMV_RET, ""), GM_TEST(fn_3_9C760, 0, ""), GM_TEST(fn_3_9C8A0, 0, ""), GM_TEST(fn_3_9C9E0, 0, ""),
    GM_TEST(fn_3_9CBE0, 0, ""), GM_TEST(fn_3_9DCB0, GMV_RET, ""), GM_TEST(fn_3_9E230, 0, ""), GM_TEST(fn_3_9E240, 0, ""),
    GM_TEST(fn_3_9E250, 0, ""), GM_TEST(fn_3_9E280, 0, ""), GM_TEST(fn_3_9E290, 0, ""), GM_TEST(fn_3_9EAC0, GMV_RET, ""),
    GM_TEST(fn_3_9F67C, 0, ""), GM_TEST(fn_3_9F9E0, 0, ""), GM_TEST(fn_3_9FFAC, 0, ""), GM_TEST(fn_3_A0180, 0, "P"),
    GM_TEST(fn_3_A01E0, 0, "P"), GM_TEST(fn_3_A0360, 0, ""), GM_TEST(fn_3_A0430, 0, ""), GM_TEST(fn_3_A0600, 0, ""),
    GM_TEST(fn_3_A0740, 0, ""), GM_TEST(fn_3_A0870, 0, ""), GM_TEST(fn_3_A0990, 0, ""), GM_TEST(fn_3_A09C0, 0, ""),
    GM_TEST(fn_3_A0AA0, 0, ""), GM_TEST(fn_3_A0F30, 0, ""), GM_TEST(fn_3_A0F90, 0, ""), GM_TEST(fn_3_A0FB0, 0, ""),
    GM_TEST(fn_3_A12C0, GMV_RET, ""), GM_TEST(fn_3_A12E0, 0, ""), GM_TEST(fn_3_A20E0, GMV_RET, ""), GM_TEST(fn_3_A27A0, 0, ""),
    GM_TEST(fn_3_A27B0, 0, ""), GM_TEST(fn_3_A27C0, 0, ""), GM_TEST(fn_3_A28B0, 0, ""), GM_TEST(fn_3_A2960, 0, ""),
    GM_TEST(fn_3_A2980, 0, ""), GM_TEST(fn_3_A2A30, 0, ""), GM_TEST(fn_3_A2A40, 0, ""), GM_TEST(fn_3_A2BA0, 0, ""),
    GM_TEST(fn_3_A2BB0, 0, ""), GM_TEST(fn_3_A36C0, 0, ""), GM_TEST(fn_3_A3910, 0, ""), GM_TEST(fn_3_A4E00, 0, ""),
    GM_TEST(fn_3_A4FE0, 0, ""), GM_TEST(fn_3_A50D0, 0, ""), GM_TEST(fn_3_A51C0, 0, ""), GM_TEST(fn_3_A5290, 0, ""),
    GM_TEST(fn_3_A53C0, 0, ""), GM_TEST(fn_3_A53E0, 0, ""),
};
static void e10_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < E10_SCRATCH_LEN; a += 4)
        gm_set_u32(E10_SCRATCH + a, gm_rand() % 2 ? E10_SCRATCH + (gm_rand() % E10_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t e10_arg(char k) {
    if (k == 'P') return E10_S_PTR;
    return 0xDEADBEEFu;
}
static void e10_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("en10")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { E10_SCRATCH, E10_SCRATCH_LEN, E10_LOWMEM, E10_LOWMEM_LEN };
    const gm_selftest_t t = { "en10", e10_tests, (int)(sizeof e10_tests / sizeof *e10_tests), E10_ROUNDS, r, 2, e10_randomize, e10_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}

/* ================================================================== directed test (RT_TEST_EN10)
   RT_TEST_EN10="<frame>:<profile>:<param, hex>:<dx>:<dy>[:<arc>][;...]" (inert without the variable):
   actors of this row created beside player 1 once the game has shown <frame> frames, from
   the trampolines' execute (daEnJumpdai_c: so in 3-35, RT_WARP=2,34,0,0, every frame from the
   start, once per trampoline alive) - at
   player 1's position plus (dx, dy), layer 0, through dStageActor_c::create as a course's own
   actors are. <arc>: an Object archive the actor needs and the course does not load, queued first
   (dResMng_c's QueueArcLoad) and waited for. For the actors outside their own courses (and those of
   this row no stock input reaches). Its wrapper is daEnJumpdai_c's execute: leave fn_3_95F60 out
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
static void e10_spawn(GM_CTX) {
    static int n = -1;
    static ts_spawn_t t[TS_MAX];
    static uint32_t buf;
    if (n < 0) {
        n = 0;
        const char *e = getenv("RT_TEST_EN10");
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
            rt_log("test", "RT_TEST_EN10: the archive %s queued", s->arc);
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
        rt_log("test", "RT_TEST_EN10: profile %u (param %08X) created at %.1f, %.1f: %08X", s->prof, s->param,
               gm_f32(buf + TS_BUF_POS), gm_f32(buf + TS_BUF_POS + 4), a);
        s->state = TS_DONE;
    }
}
/* (daEnJumpdai_c's execute runs them first: the self-test once, the spawns every frame; the
   registers are put back for the execute) */
static void en10_test_hook(GM_CTX) {
    const ppc_context keep = *ctx;
    e10_selftest(GM_PASS);
    e10_spawn(GM_PASS);
    *ctx = keep;
}
