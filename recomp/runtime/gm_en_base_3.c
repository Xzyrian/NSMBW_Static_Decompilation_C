/* gm_en_base_3.c - the enemy and object base classes in the main program (3/3): daEnNetNoko_c,
 * daEnObjCoinBlock_c, daEnShell_c, daEnSuperBigPile_c, daEnTogezoBase_c, daLiftDownOnBase_c,
 * daNetEnemy_c and the pipe base (by use), E2 0x80035320-0x80040920, 0x80041860-0x80043430 and
 * 0x80044940-0x800460D0 - the game's own code (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6;
 * HANDOFF_dol-en-base-3.md). 369 functions, all recompiled only before. Not here: the StateID
 * template copies in the ranges (sFStateVirtualID_c<...> / sFStateID_c<...>: gm_state_ids.c, 61).
 *
 * Names: the classes from their StateIDs' name strings; the virtuals from the class vtables, slot by
 * slot against NSMBW-Decomp's headers (reference only, nothing copied); the states from the
 * StateIDs' member pointers and their names; in the two units NSMBW-Decomp has the source of
 * (d_a_en_shell.cpp, d_a_en_togezo_base.cpp) the other functions by its definition order; the
 * units' static initialisers from .ctors; the rest by address (<unit>_<5 hex>), each with what it
 * calls. Data addresses are #defines named from the symbol map, the vtables by their functions'
 * class, the strings by their text, the rest D_<address>; float constants from the DOL as F_<value>
 * (D_ for doubles). Field offsets stay numbers.
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (no
 * PowerPC-branch gotos: if / else, switch for the jump tables, for (;;) loops with GM_LOOP() on
 * every edge the PowerPC code branches back on, do { } while (0) blocks for merge points, a skip
 * flag where a jump leaves two constructs at once). Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1),
 * as the other natives. */
#include "gm_i2.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define F(n)        ctx->f[n].d
#define LFS(n, a)   (F(n) = ctx->ps1[n] = ldfs(base, (a)))      /* lfs: both halves */
#define STFS(a, n)  stfs(base, (a), F(n))
#define FS(n, v)    (F(n) = ctx->ps1[n] = frsp(v))              /* single-precision arithmetic: both halves */
#define GM_HA(a)    (((a) + 0x8000u) & 0xFFFF0000u)               /* lis: an address's high half (addi's low half signed) */

/* ---- addresses: functions, vtables, strings, data */
#define FN_DA_EN_BLOCK_MAIN_C_OPHYSICS_CALLBACK1 0x80020BF0u /* daEnBlockMain_c::OPhysicsCallback1 (a function) */
#define FN_DA_EN_BLOCK_MAIN_C_OPHYSICS_CALLBACK2 0x80020E70u /* daEnBlockMain_c::OPhysicsCallback2 (a function) */
#define FN_800210F0                          0x800210F0u /* fn_800210F0 (a function) */
#define FN_D_ICE_INFO_DT                     0x80024C20u /* dIceInfo::__dt (a function) */
#define FN_800365D0                          0x800365D0u /* fn_800365D0 (a function) */
#define FN_80037D20                          0x80037D20u /* fn_80037D20 (a function) */
#define FN_8003C690                          0x8003C690u /* fn_8003C690 (a function) */
#define FN_8003D890                          0x8003D890u /* fn_8003D890 (a function) */
#define FN_80040540                          0x80040540u /* fn_80040540 (a function) */
#define FN_800405A0                          0x800405A0u /* fn_800405A0 (a function) */
#define FN_LIFTDOWN_42480                    0x80042480u /* fn_80042480 (by use) (a function) */
#define FN_LIFTDOWN_42500                    0x80042500u /* fn_80042500 (by use) (a function) */
#define FN_LIFTDOWN_42550                    0x80042550u /* fn_80042550 (by use) (a function) */
#define FN_LIFTDOWN_425D0                    0x800425D0u /* fn_800425D0 (by use) (a function) */
#define FN_LIFTDOWN_425F0                    0x800425F0u /* fn_800425F0 (by use) (a function) */
#define FN_LIFTDOWN_42610                    0x80042610u /* fn_80042610 (by use) (a function) */
#define FN_80043490                          0x80043490u /* fn_80043490 (a function) */
#define FN_80044EB0                          0x80044EB0u /* fn_80044EB0 (a function) */
#define FN_DOKAN_451F0                       0x800451F0u /* fn_800451F0 (by use) (a function) */
#define FN_DOKAN_45270                       0x80045270u /* fn_80045270 (by use) (a function) */
#define FN_DOKAN_452E0                       0x800452E0u /* fn_800452E0 (by use) (a function) */
#define FN_DOKAN_45380                       0x80045380u /* fn_80045380 (by use) (a function) */
#define FN_DOKAN_453B0                       0x800453B0u /* fn_800453B0 (by use) (a function) */
#define FN_DOKAN_453E0                       0x800453E0u /* fn_800453E0 (by use) (a function) */
#define FN_DOKAN_45D20                       0x80045D20u /* fn_80045D20 (by use) (a function) */
#define FN_DOKAN_45D80                       0x80045D80u /* fn_80045D80 (by use) (a function) */
#define FN_DOKAN_45DE0                       0x80045DE0u /* fn_80045DE0 (by use) (a function) */
#define FN_DOKAN_45E70                       0x80045E70u /* fn_80045E70 (by use) (a function) */
#define FN_DOKAN_45E90                       0x80045E90u /* fn_80045E90 (by use) (a function) */
#define FN_DOKAN_45EB0                       0x80045EB0u /* fn_80045EB0 (by use) (a function) */
#define FN_D_EN_C_COLLISION_CALLBACK         0x80095950u /* dEn_c::collisionCallback (a function) */
#define FN_M3D_ANM_TEX_PAT_C_DT              0x80166A70u /* m3d::anmTexPat_c::__dt (a function) */
#define FN_M3D_ANM_TEX_SRT_C_DT              0x801676A0u /* m3d::anmTexSrt_c::__dt (a function) */
#define FN_M3D_MDL_C_DT                      0x80169D20u /* m3d::mdl_c::__dt (a function) */
#define FN_8016A340                          0x8016A340u /* fn_8016A340 (a function) */
#define D_802EE6B8                           0x802EE6B8u /* (.rodata) */
#define D_802EE700                           0x802EE700u /* (.rodata) */
#define D_802EE710                           0x802EE710u /* (.rodata) */
#define D_802EE730                           0x802EE730u /* (.rodata) */
#define D_802EE750                           0x802EE750u /* (.rodata) */
#define D_802EE770                           0x802EE770u /* (.rodata) */
#define D_802EE790                           0x802EE790u /* (.rodata) */
#define D_802EE7D0                           0x802EE7D0u /* (.rodata) */
#define D_802EE834                           0x802EE834u /* (.rodata) */
#define D_802EE878                           0x802EE878u /* (.rodata) */
#define D_802EE948                           0x802EE948u /* (.rodata) */
#define M3D_ANM_CHR_C_VT                     0x80303408u /* m3d::anmChr_c::__vt */
#define STR_80305310                         0x80305310u /* "g3d/nokonokoB.brres" */
#define VT_DSTATEBASE_C                      0x80305670u /* the vtable of dStateBase_c (by its functions) */
#define D_803056D8                           0x803056D8u /* (.data) */
#define VT_DSTATEBASE_C_8030590C             0x8030590Cu /* the vtable of dStateBase_c (by its functions) */
#define STR_80305940                         0x80305940u /* "revival_shell" */
#define VT_DEN_C                             0x80305950u /* the vtable of dEn_c (by its functions) */
#define VT_80305C50                          0x80305C50u /* a vtable (its functions unnamed) */
#define VT_DSTATEBASE_C_80305E58             0x80305E58u /* the vtable of dStateBase_c (by its functions) */
#define STR_80305EC0                         0x80305EC0u /* "Wm_mr_kickhit" */
#define STR_80305ED0                         0x80305ED0u /* "g3d/daikonbou.brres" */
#define STR_80305F00                         0x80305F00u /* "Wm_ob_cmnspark" */
#define VT_DSTATEBASE_C_8030631C             0x8030631Cu /* the vtable of dStateBase_c (by its functions) */
#define STR_80306388                         0x80306388u /* "g3d/togezo.brres" */
#define STR_8030639C                         0x8030639Cu /* "togezo_shell" */
#define STR_803063B0                         0x803063B0u /* "g3d/paipo.brres" */
#define STR_803063C0                         0x803063C0u /* "Wm_en_quicksand" */
#define STR_803063D0                         0x803063D0u /* "Wm_en_sndlandsmk_s" */
#define STR_803063E4                         0x803063E4u /* "Wm_en_landsmoke_s" */
#define VT_DSTATEBASE_C_80306990             0x80306990u /* the vtable of dStateBase_c (by its functions) */
#define VT_DSTATEBASE_C_803069C4             0x803069C4u /* the vtable of dStateBase_c (by its functions) */
#define STR_80306CE0                         0x80306CE0u /* "obj_dokan_A" */
#define STR_80306F4C                         0x80306F4Cu /* "g3d/lift_ice_ashiba.brres" */
#define STR_80306F68                         0x80306F68u /* "lift_ice_ashiba" */
#define VT_DSTAGEACTOR_C                     0x80307068u /* the vtable of dStageActor_c (by its functions) */
#define VT_DSTATEBASE_C_80307354             0x80307354u /* the vtable of dStateBase_c (by its functions) */
#define VT_DEN_C_80307580                    0x80307580u /* the vtable of dEn_c (by its functions) */
#define VT_DSTATEBASE_C_803078A8             0x803078A8u /* the vtable of dStateBase_c (by its functions) */
#define STR_80307A38                         0x80307A38u /* "g3d/obj_dokan.brres" */
#define MUGEN_COMBO_FUMI_CHECK_C_VT          0x80314FA8u /* MugenComboFumiCheck_c::__vt */
#define M3D_ANM_TEX_PAT_C_VT                 0x80329548u /* m3d::anmTexPat_c::__vt */
#define M3D_BANM_C_VT                        0x803295D8u /* m3d::banm_c::__vt */
#define M_EF_LEVEL_EFFECT_C_VT               0x80329958u /* mEf::levelEffect_c::__vt */
#define DA_EN_BLOCK_MAIN_C_STATE_ID_UP_MOVE_DIFF 0x80352AF4u /* daEnBlockMain_c::StateID_UpMove_Diff */
#define DA_EN_BLOCK_MAIN_C_STATE_ID_DOWN_MOVE_DIFF 0x80352B34u /* daEnBlockMain_c::StateID_DownMove_Diff */
#define D_80352DB4                           0x80352DB4u /* (.bss) */
#define D_80353760                           0x80353760u /* (.bss) */
#define D_803537E0                           0x803537E0u /* (.bss) */
#define D_80353930                           0x80353930u /* (.bss) */
#define D_80353970                           0x80353970u /* (.bss) */
#define D_803539A0                           0x803539A0u /* (.bss) */
#define D_803539BC                           0x803539BCu /* (.bss) */
#define D_803539D8                           0x803539D8u /* (.bss) */
#define D_803539E4                           0x803539E4u /* (.bss) */
#define D_80353A24                           0x80353A24u /* (.bss) */
#define D_80353A64                           0x80353A64u /* (.bss) */
#define D_80353AA4                           0x80353AA4u /* (.bss) */
#define D_80353AE4                           0x80353AE4u /* (.bss) */
#define D_80353B24                           0x80353B24u /* (.bss) */
#define D_80353B64                           0x80353B64u /* (.bss) */
#define D_80353B98                           0x80353B98u /* (.bss) */
#define D_80353BA4                           0x80353BA4u /* (.bss) */
#define D_80353BE4                           0x80353BE4u /* (.bss) */
#define D_80353C64                           0x80353C64u /* (.bss) */
#define D_80353C98                           0x80353C98u /* (.bss) */
#define D_80353CA8                           0x80353CA8u /* (.bss) */
#define D_80353CE8                           0x80353CE8u /* (.bss) */
#define D_80353D68                           0x80353D68u /* (.bss) */
#define D_80353DA8                           0x80353DA8u /* (.bss) */
#define D_80353E24                           0x80353E24u /* (.bss) */
#define D_80353ED8                           0x80353ED8u /* (.bss) */
#define D_80354000                           0x80354000u /* (.bss) */
#define D_8035400C                           0x8035400Cu /* (.bss) */
#define D_8035404C                           0x8035404Cu /* (.bss) */
#define D_8035408C                           0x8035408Cu /* (.bss) */
#define D_8035410C                           0x8035410Cu /* (.bss) */
#define D_80354180                           0x80354180u /* (.bss) */
#define D_8035418C                           0x8035418Cu /* (.bss) */
#define D_803541CC                           0x803541CCu /* (.bss) */
#define D_80354200                           0x80354200u /* (.bss) */
#define D_EN_C_STATE_ID_DIE_FUMI             0x80357BB4u /* dEn_c::StateID_DieFumi */
#define D_EN_C_STATE_ID_DIE_FALL             0x80357BF4u /* dEn_c::StateID_DieFall */
#define D_80358004                           0x80358004u /* (.bss) */
#define D_STATE_BASE_C_M_NO_STATE            0x80377A04u /* dStateBase_c::mNoState */
#define M_HEAP_GAME_HEAPS                    0x80377C48u /* mHeap::gameHeaps */
#define STR_804278C8                         0x804278C8u /* "damage" */
#define STR_804278D0                         0x804278D0u /* "togezo" */
#define STR_804278D8                         0x804278D8u /* "walk" */
#define STR_804278E0                         0x804278E0u /* "paipo" */
#define D_80429C70                           0x80429C70u /* (.sbss) */
#define D_80429C80                           0x80429C80u /* (.sbss) */
#define D_AUDIO_G_P_SND_OBJ_EMY              0x80429D5Cu /* dAudio::g_pSndObjEmy */
#define D_AUDIO_G_P_SND_OBJ_MAP              0x80429D60u /* dAudio::g_pSndObjMap */
#define D_BG_C_M_BG_P                        0x80429DD0u /* dBg_c::m_bg_p */
#define D_BG_PARAMETER_C_MS_INSTANCE_P       0x80429E00u /* dBgParameter_c::ms_Instance_p */
#define D_80429E18                           0x80429E18u /* (.sbss) */
#define D_ENEMY_MNG_C_M_INSTANCE             0x80429F10u /* dEnemyMng_c::m_instance */
#define D_80429FC8                           0x80429FC8u /* (.sbss) */
#define D_8042A000                           0x8042A000u /* (.sbss) */
#define D_QUAKE_C_M_INSTANCE                 0x8042A008u /* dQuake_c::m_instance */
#define DVDCLASS                             0x8042A038u /* DVDClass */
#define D_SCORE_MNG_C_M_INSTANCE             0x8042A050u /* dScoreMng_c::m_instance */
#define D_SC_STAGE_C_M_INSTANCE              0x8042A1C8u /* dScStage_c::m_instance */
#define D_8042B540                           0x8042B540u /* (.sdata2) */
#define D_8042B568                           0x8042B568u /* (.sdata2) */
#define D_8042B578                           0x8042B578u /* (.sdata2) */
#define STR_8042B5A0                         0x8042B5A0u /* "@ " */
#define STR_8042B5A8                         0x8042B5A8u /* "@@" */
#define D_8042B5F0                           0x8042B5F0u /* (.sdata2) */
#define D_8042B638                           0x8042B638u /* (.sdata2) */
#define D_8042B650                           0x8042B650u /* (.sdata2) */
#define D_8042B678                           0x8042B678u /* (.sdata2) */
#define D_8042B694                           0x8042B694u /* (.sdata2) */
#define D_8042B6B0                           0x8042B6B0u /* (.sdata2) */
#define D_8042B6B8                           0x8042B6B8u /* (.sdata2) */
#define D_8042B6BC                           0x8042B6BCu /* (.sdata2) */
#define D_8042B6F0                           0x8042B6F0u /* (.sdata2) */
#define D_8042BB18                           0x8042BB18u /* (.sdata2) */
#define D_8042BB20                           0x8042BB20u /* (.sdata2) */
#define D_8042C1A0                           0x8042C1A0u /* (.sdata2) */
#define D_8042C1A4                           0x8042C1A4u /* (.sdata2) */
#define D_8042C1B0                           0x8042C1B0u /* (.sdata2) */
#define D_8042C2DC                           0x8042C2DCu /* (.sdata2) */
#define D_FB63FBFF                           0xFB63FBFFu /* (by use) */
#define D_FF63FBFF                           0xFF63FBFFu /* (by use) */

/* ---- float constants (.sdata2) */
#define D_8042A310                           0x8042A310u /* None */
#define F_1_B544                             0x8042B544u /* 1.0 */
#define F_0_B548                             0x8042B548u /* 0.0 */
#define F_16_B54C                            0x8042B54Cu /* 16.0 */
#define F_M16                                0x8042B550u /* -16.0 */
#define F_0_2815_B560                        0x8042B560u /* 0.2815000116825104 */
#define F_0_8125_B564                        0x8042B564u /* 0.8125 */
#define F_0_75                               0x8042B56Cu /* 0.75 */
#define F_M0_25                              0x8042B570u /* -0.25 */
#define F_0_25_B574                          0x8042B574u /* 0.25 */
#define F_0_0015                             0x8042B57Cu /* 0.001500000013038516 */
#define F_0_1_B580                           0x8042B580u /* 0.10000000149011612 */
#define F_8_B588                             0x8042B588u /* 8.0 */
#define F_1_B58C                             0x8042B58Cu /* 1.0 */
#define F_M8_B590                            0x8042B590u /* -8.0 */
#define F_16_B594                            0x8042B594u /* 16.0 */
#define F_0_B598                             0x8042B598u /* 0.0 */
#define F_M7_B59C                            0x8042B59Cu /* -7.0 */
#define F_0_B5B0                             0x8042B5B0u /* 0.0 */
#define F_3248                               0x8042B5B4u /* 3248.0 */
#define F_16_B5B8                            0x8042B5B8u /* 16.0 */
#define F_7                                  0x8042B5BCu /* 7.0 */
#define F_M7_B5C0                            0x8042B5C0u /* -7.0 */
#define F_1_B5C4                             0x8042B5C4u /* 1.0 */
#define F_M5                                 0x8042B5C8u /* -5.0 */
#define F_6_B5CC                             0x8042B5CCu /* 6.0 */
#define F_0_1_B5D0                           0x8042B5D0u /* 0.10000000149011612 */
#define F_0_2815_B5E0                        0x8042B5E0u /* 0.2815000116825104 */
#define F_0_7                                0x8042B5E4u /* 0.699999988079071 */
#define F_5500_B5E8                          0x8042B5E8u /* 5500.0 */
#define F_4                                  0x8042B5F8u /* 4.0 */
#define F_1_5                                0x8042B5FCu /* 1.5 */
#define F_8_B600                             0x8042B600u /* 8.0 */
#define F_10                                 0x8042B604u /* 10.0 */
#define F_14                                 0x8042B608u /* 14.0 */
#define F_15                                 0x8042B60Cu /* 15.0 */
#define F_4_5                                0x8042B610u /* 4.5 */
#define F_0_5_B614                           0x8042B614u /* 0.5 */
#define F_160                                0x8042B618u /* 160.0 */
#define F_256_B61C                           0x8042B61Cu /* 256.0 */
#define F_64                                 0x8042B620u /* 64.0 */
#define F_3_5_B624                           0x8042B624u /* 3.5 */
#define F_0_35                               0x8042B628u /* 0.3499999940395355 */
#define F_0_2                                0x8042B62Cu /* 0.20000000298023224 */
#define F_2_5_B630                           0x8042B630u /* 2.5 */
#define F_0_0625_B640                        0x8042B640u /* 0.0625 */
#define F_1_4                                0x8042B644u /* 1.399999976158142 */
#define F_M0_09375                           0x8042B648u /* -0.09375 */
#define F_0_00390625_B658                    0x8042B658u /* 0.00390625 */
#define F_2560                               0x8042B65Cu /* 2560.0 */
#define F_M4_B660                            0x8042B660u /* -4.0 */
#define F_M0_1875_B664                       0x8042B664u /* -0.1875 */
#define F_0_1875_B668                        0x8042B668u /* 0.1875 */
#define F_5                                  0x8042B66Cu /* 5.0 */
#define F_9                                  0x8042B670u /* 9.0 */
#define F_0_000976562                        0x8042B674u /* 0.0009765625 */
#define F_0_15                               0x8042B680u /* 0.15000000596046448 */
#define F_0_25_B684                          0x8042B684u /* 0.25 */
#define F_M0_625                             0x8042B688u /* -0.625 */
#define F_0_8125_B68C                        0x8042B68Cu /* 0.8125 */
#define F_3                                  0x8042B690u /* 3.0 */
#define F_1_B698                             0x8042B698u /* 1.0 */
#define F_0_B69C                             0x8042B69Cu /* 0.0 */
#define F_5500_B6A8                          0x8042B6A8u /* 5500.0 */
#define F_0_B6C0                             0x8042B6C0u /* 0.0 */
#define F_8_B6C4                             0x8042B6C4u /* 8.0 */
#define F_16_B6C8                            0x8042B6C8u /* 16.0 */
#define F_6_B6CC                             0x8042B6CCu /* 6.0 */
#define F_M4_B6D0                            0x8042B6D0u /* -4.0 */
#define F_1_B6D4                             0x8042B6D4u /* 1.0 */
#define F_M6                                 0x8042B6D8u /* -6.0 */
#define F_5500_B6DC                          0x8042B6DCu /* 5500.0 */
#define F_1_15                               0x8042B6E0u /* 1.149999976158142 */
#define F_0_5_B6E4                           0x8042B6E4u /* 0.5 */
#define F_4096                               0x8042B6E8u /* 4096.0 */
#define F_3_5_B6EC                           0x8042B6ECu /* 3.5 */
#define F_M1                                 0x8042B700u /* -1.0 */
#define F_M0_1875_B704                       0x8042B704u /* -0.1875 */
#define F_M0_5                               0x8042B708u /* -0.5 */
#define F_0_1875_B70C                        0x8042B70Cu /* 0.1875 */
#define F_0_875                              0x8042B710u /* 0.875 */
#define F_0_25_B714                          0x8042B714u /* 0.25 */
#define F_M8_B718                            0x8042B718u /* -8.0 */
#define F_2_B71C                             0x8042B71Cu /* 2.0 */
#define F_1_85                               0x8042B720u /* 1.850000023841858 */
#define F_2_5_B724                           0x8042B724u /* 2.5 */
#define F_8_B754                             0x8042B754u /* 8.0 */
#define F_2_B758                             0x8042B758u /* 2.0 */
#define F_1_B75C                             0x8042B75Cu /* 1.0 */
#define F_16_B760                            0x8042B760u /* 16.0 */
#define F_0_B764                             0x8042B764u /* 0.0 */
#define F_48                                 0x8042B768u /* 48.0 */
#define F_128                                0x8042B76Cu /* 128.0 */
#define F_0_00390625_B770                    0x8042B770u /* 0.00390625 */
#define F_0_5_B774                           0x8042B774u /* 0.5 */
#define F_0_B780                             0x8042B780u /* 0.0 */
#define F_0_5_B784                           0x8042B784u /* 0.5 */
#define F_80_B788                            0x8042B788u /* 80.0 */
#define F_0_125                              0x8042B790u /* 0.125 */
#define F_0_B794                             0x8042B794u /* 0.0 */
#define F_0_25_B7A0                          0x8042B7A0u /* 0.25 */
#define F_0_B808                             0x8042B808u /* 0.0 */
#define F_16_B810                            0x8042B810u /* 16.0 */
#define F_0_0625_B820                        0x8042B820u /* 0.0625 */
#define F_1_B824                             0x8042B824u /* 1.0 */
#define F_16_B828                            0x8042B828u /* 16.0 */
#define F_0_B82C                             0x8042B82Cu /* 0.0 */
#define F_0_5_B830                           0x8042B830u /* 0.5 */
#define F_0_B838                             0x8042B838u /* 0.0 */
#define F_80_BB08                            0x8042BB08u /* 80.0 */
#define F_256_BB0C                           0x8042BB0Cu /* 256.0 */
#define F_0_5_C1C4                           0x8042C1C4u /* 0.5 */
#define F_M0_24375                           0x8042C2D0u /* -0.24374999105930328 */
#define F_3_9                                0x8042C2D4u /* 3.9000000953674316 */
#define F_M4_C2D8                            0x8042C2D8u /* -4.0 */
#define F_0_CC88                             0x8042CC88u /* 0.0 */
#define F_24                                 0x8042CC8Cu /* 24.0 */

/* ---- double constants (.sdata2) */
#define D_I2F_SIGNED_B558                    0x8042B558u /* the int -> double magic (0x4330000080000000) */
#define D_I2F_SIGNED_B5D8                    0x8042B5D8u /* the int -> double magic (0x4330000080000000) */
#define D_I2F_SIGNED_B6A0                    0x8042B6A0u /* the int -> double magic (0x4330000080000000) */
#define D_I2F_SIGNED_B6F8                    0x8042B6F8u /* the int -> double magic (0x4330000080000000) */
#define D_I2F_SIGNED_B778                    0x8042B778u /* the int -> double magic (0x4330000080000000) */
#define D_I2F_UNSIGNED_B798                  0x8042B798u /* the uint -> double magic (0x4330000000000000) */
#define D_I2F_UNSIGNED_B818                  0x8042B818u /* the uint -> double magic (0x4330000000000000) */

/* ================================================================== daEnNetNoko_c: the climbing Koopa on a fence (by its StateIDs) */

/* 0x800353E0 daEnNetNoko_c: a StateID base getter (returns &StateID_DieFall__5dEn_c, 0x80357BF4)
 * (its body): a leaf */
static void netnoko_stateBase_353e0(GM_CTX) {
    R(3) = GM_HA(D_EN_C_STATE_ID_DIE_FALL);
    R(3) = D_EN_C_STATE_ID_DIE_FALL;
}

/* 0x800356D0 daEnNetNoko_c::create (vtable slot 0 (fBase_c's, NSMBW-Decomp's order)): calls
 * fn_80035820, freezeMgr_c::setSomething, dBc_c::set, ActivePhysics_InitWithStruct,
 * ActivePhysics_AddToList, fn_80035B10; virtual calls; a 16-byte frame */
static void netnoko_create(GM_CTX) {
    I2_FN(0x800356D0u);
    NV_R(31, GM_HA(D_802EE6B8));
    NV_R(31, D_802EE6B8);
    NV_R(30, R(3));
    BL(0x800356F4u, hle_fn_80035820);
    R(0) = gm_u32(R(30) + 4);
    R(3) = R(30) + 1156;
    R(4) = 0;
    R(5) = 3;
    R(0) = R(0) & 0x1u;
    gm_set_u32(R(30) + 1520, R(0));
    R(6) = 3;
    BL(0x80035714u, setSomething__11freezeMgr_cFUiUiUi_800B86F0);
    LFS(2, F_1_B544);
    R(4) = R(30);
    LFS(1, F_0_B548);
    R(3) = R(30) + 492;
    LFS(0, F_16_B54C);
    R(5) = R(31) + 48;
    STFS(R(30) + 220, 2);
    R(6) = R(31) + 36;
    R(7) = R(31) + 60;
    STFS(R(30) + 224, 2);
    STFS(R(30) + 228, 2);
    STFS(R(30) + 208, 1);
    STFS(R(30) + 212, 0);
    STFS(R(30) + 216, 1);
    STFS(R(30) + 800, 1);
    STFS(R(30) + 804, 0);
    BL(0x80035758u, hle_set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c);
    R(4) = R(30);
    R(3) = R(30) + 328;
    R(5) = R(31) + 0;
    BL(0x80035768u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 328;
    BL(0x80035770u, hle_ActivePhysics_AddToList);
    R(6) = gm_u32(R(30) + 4);
    R(7) = 3;
    R(0) = 1;
    R(3) = gm_u32(R(30) + 1276);
    R(5) = rotl32(R(6), 29) & 0x2u;
    R(4) = D_8042B540;
    R(5) = (uint32_t)(int16_t)gm_u16(R(4) + R(5));
    R(4) = R(3) | 0x2u;
    R(6) = rotl32(R(6), 28) & 0x1u;
    gm_set_u32(R(30) + 1304, R(7));
    R(3) = R(30);
    gm_set_u8(R(30) + 913, R(6));
    gm_set_u16(R(30) + 258, R(5));
    gm_set_u32(R(30) + 1276, R(4));
    gm_set_u8(R(30) + 877, R(0));
    BL(0x800357B0u, hle_fn_80035B10);
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 672);
    ctx->ctr = R(12);
    ctx->lr = 0x800357C4u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = 6;
    gm_set_u32(R(30) + 1276, R(0));
    R(3) = R(30);
    R(12) = gm_u32(R(30) + 96);
    R(12) = gm_u32(R(12) + 676);
    ctx->ctr = R(12);
    ctx->lr = 0x800357E0u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = 1;
}

/* 0x80035800 daEnNetNoko_c::vf2A0 (vtable slot 166: the class's own virtual (by use)): a leaf */
static void netnoko_vf2A0(GM_CTX) {

}

/* 0x80035810 daEnNetNoko_c::vf2A4 (vtable slot 167: the class's own virtual (by use)): a leaf */
static void netnoko_vf2A4(GM_CTX) {

}

/* 0x80035820 (by use): calls dHeapAllocator_c::createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_,
 * nw4r::g3d::ResFile::GetResMdl, m3d::mdl_c::setup, sub, nw4r::g3d::ResFile::GetResAnmChr,
 * m3d::anmChr_c::setup, nw4r::g3d::ResFile::GetResAnmTexPat, m3d::anmTexPat_c::setup,
 * m3d::anmTexPat_c::bindEntry, dHeapAllocator_c::adjustFrmHeap; a 48-byte frame */
static void netnoko_35820(GM_CTX) {
    I2_FN(0x80035820u);
    R(4) = GM_HA(M_HEAP_GAME_HEAPS);
    R(6) = 0;
    R(7) = 32;
    NV_R(30, GM_HA(STR_80305310));
    NV_R(30, STR_80305310);
    NV_R(29, R(3));
    R(3) = R(3) + 1320;
    R(5) = gm_u32(M_HEAP_GAME_HEAPS);
    R(4) = -1;
    BL(0x80035860u, hle_createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl);
    R(3) = gm_u32(DVDCLASS);
    R(5) = R(30) + 0;
    R(4) = R(30) + 20;
    R(3) = R(3) + 4;
    BL(0x80035874u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1348, R(3));
    R(3) = R(29) + 1348;
    R(4) = R(30) + 20;
    BL(0x80035884u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 24, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1352;
    R(4) = R(1) + 24;
    R(5) = R(29) + 1320;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x800358A8u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1352;
    BL(0x800358B0u, hle_sub_80064BD0);
    R(3) = R(29) + 1348;
    R(4) = R(30) + 32;
    BL(0x800358BCu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 16, R(3));
    R(3) = R(29) + 1416;
    R(4) = R(1) + 20;
    R(5) = R(1) + 16;
    gm_set_u32(R(1) + 20, R(31));
    R(6) = R(29) + 1320;
    R(7) = 0;
    BL(0x800358DCu, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1348;
    R(4) = R(30) + 20;
    BL(0x800358E8u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1472, R(3));
    R(4) = R(1) + 12;
    R(5) = R(1) + 8;
    R(6) = R(29) + 1320;
    gm_set_u32(R(1) + 8, R(3));
    R(3) = R(29) + 1476;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(R(1) + 12, R(31));
    BL(0x80035910u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(0) = gm_u32(R(29) + 1472);
    R(3) = R(29) + 1476;
    gm_set_u32(R(1) + 28, R(0));
    R(4) = R(29) + 1352;
    R(5) = R(1) + 28;
    R(6) = 0;
    R(7) = 1;
    BL(0x80035930u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(3) = R(29) + 1320;
    BL(0x80035938u, hle_adjustFrmHeap__16dHeapAllocator_cFv);
}

/* 0x80035960 daEnNetNoko_c::draw (vtable slot 9 (fBase_c's, NSMBW-Decomp's order)): virtual calls;
 * a 16-byte frame */
static void netnoko_draw(GM_CTX) {
    I2_FN(0x80035960u);
    { uint32_t ea_ = R(3) + 1352; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x8003597Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = 1;
}

/* 0x80035990 daEnNetNoko_c::deleteReady (vtable slot 12 (fBase_c's, NSMBW-Decomp's order)): a leaf
 * */
static void netnoko_deleteReady(GM_CTX) {

}

/* 0x800359A0 daEnNetNoko_c::doDelete (vtable slot 3 (fBase_c's, NSMBW-Decomp's order)): virtual
 * calls; a 16-byte frame */
static void netnoko_doDelete(GM_CTX) {
    I2_FN(0x800359A0u);
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 680);
    ctx->ctr = R(12);
    ctx->lr = 0x800359BCu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = 1;
}

/* 0x800359D0 daEnNetNoko_c::vf2A8 (vtable slot 168: the class's own virtual (by use)): a leaf */
static void netnoko_vf2A8(GM_CTX) {

}

/* 0x800359E0 daEnNetNoko_c::vf29C (vtable slot 165: the class's own virtual (by use)): calls
 * fn_80064AF0, PSMTXTrans, mMtx::applyRotationY, PSMTXConcat, mMtx::applyRotationX,
 * mMtx::applyRotationZ, m3d::mdl_c::setDrawMatrix, m3d::mdl_c::setScale, m3d::mdl_c::calcWorld; a
 * 144-byte frame */
static void netnoko_vf29C(GM_CTX) {
    I2_FN(0x800359E0u);
    R(5) = 1;
    R(4) = R(1) + 20;
    NV_R(31, R(3));
    LFS(0, R(3) + 180);
    LFS(1, R(3) + 176);
    LFS(2, R(3) + 172);
    STFS(R(1) + 28, 2);
    STFS(R(1) + 32, 1);
    STFS(R(1) + 36, 0);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 256);
    gm_set_u16(R(1) + 20, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
    gm_set_u16(R(1) + 22, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 260);
    R(3) = R(1) + 28;
    gm_set_u16(R(1) + 24, R(0));
    BL(0x80035A34u, hle_fn_80064AF0);
    LFS(3, R(1) + 36);
    R(3) = R(31) + 124;
    LFS(2, R(1) + 32);
    LFS(1, R(1) + 28);
    BL(0x80035A48u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(R(1) + 22);
    R(3) = R(31) + 124;
    gm_set_u16(R(1) + 16, R(0));
    R(4) = R(1) + 16;
    BL(0x80035A5Cu, hle_applyRotationY__4mMtxFPs);
    LFS(1, F_0_B548);
    R(3) = R(1) + 88;
    LFS(2, F_16_B54C);
    ctx->f[3].u = ctx->f[1].u;
    BL(0x80035A70u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 124;
    R(4) = R(1) + 88;
    R(5) = R(3);
    BL(0x80035A80u, PSMTXConcat_801C0540);
    R(0) = gm_u16(R(1) + 20);
    R(3) = R(31) + 124;
    gm_set_u16(R(1) + 12, R(0));
    R(4) = R(1) + 12;
    BL(0x80035A94u, hle_applyRotationX__4mMtxFPs);
    LFS(1, F_0_B548);
    R(3) = R(1) + 40;
    LFS(2, F_M16);
    ctx->f[3].u = ctx->f[1].u;
    BL(0x80035AA8u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 124;
    R(4) = R(1) + 40;
    R(5) = R(3);
    BL(0x80035AB8u, PSMTXConcat_801C0540);
    R(0) = gm_u16(R(1) + 24);
    R(3) = R(31) + 124;
    gm_set_u16(R(1) + 8, R(0));
    R(4) = R(1) + 8;
    BL(0x80035ACCu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1352;
    R(4) = R(31) + 124;
    BL(0x80035AD8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1352;
    R(4) = R(31) + 220;
    BL(0x80035AE4u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1352;
    R(4) = 0;
    BL(0x80035AF0u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80035B10 (by use): calls m3d::anmTexPat_c::setEntryByte34, m3d::mdl_c::bindAnim,
 * m3d::anmTexPat_c::setFrameForEntry, m3d::anmTexPat_c::setUpdateRateForEntry; a 48-byte frame */
static void netnoko_35b10(GM_CTX) {
    I2_FN(0x80035B10u);
    { uint32_t ea_ = D_I2F_SIGNED_B558; ctx->f[1].u = ld64(base, ea_); }
    R(5) = 0;
    R(0) = 0x43300000u;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1520);
    R(3) = R(3) + 1476;
    gm_set_u32(R(1) + 8, R(0));
    R(0) = R(4) ^ 0x80000000u;
    R(4) = 1;
    gm_set_u32(R(1) + 12, R(0));
    { uint32_t ea_ = (R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
    FS(31, F(0) - F(1));
    BL(0x80035B5Cu, hle_setEntryByte34__Q23m3d11anmTexPat_cFUci);
    LFS(1, F_0_B548);
    R(3) = R(31) + 1352;
    R(4) = R(31) + 1476;
    BL(0x80035B6Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    ctx->f[1].u = ctx->f[31].u;
    R(3) = R(31) + 1476;
    R(4) = 0;
    BL(0x80035B7Cu, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, F_0_B548);
    R(3) = R(31) + 1476;
    R(4) = 0;
    BL(0x80035B8Cu, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
}

/* 0x80035BB0 (by use): calls Actor_GetVec3WithValuesAdded, dBc_c::getUnitType, dBc_c::getUnitKind;
 * a 64-byte frame */
static void netnoko_35bb0(GM_CTX) {
    I2_FN(0x80035BB0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(4) = R(30);
    R(3) = R(1) + 8;
    BL(0x80035BE8u, hle_Actor_GetVec3WithValuesAdded);
    LFS(3, R(1) + 8);
    LFS(2, R(31) + 0);
    LFS(1, R(1) + 12);
    LFS(0, R(31) + 4);
    FS(31, F(3) + F(2));
    R(3) = gm_u8(R(30) + 911);
    FS(30, F(1) + F(0));
    ctx->f[1].u = ctx->f[31].u;
    ctx->f[2].u = ctx->f[30].u;
    BL(0x80035C10u, hle_getUnitType__5dBc_cFffUc);
    R(0) = R(3) & 0x400u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        ctx->f[1].u = ctx->f[31].u;
        R(3) = gm_u8(R(30) + 911);
        ctx->f[2].u = ctx->f[30].u;
        BL(0x80035C28u, hle_getUnitKind__5dBc_cFffUc);
        R(3) = R(3) & 0xFFu;
        if (CMPU(R(3), 0x2u) >= 0) {
            return;
        }
    }
    R(3) = -1;
}

/* 0x80035C70 daEnNetNoko_c::PlDamageCheck (vtable slot 56 (dEn_c's, NSMBW-Decomp's order)): calls
 * dEn_c::prePlayerCollision */
static void netnoko_PlDamageCheck(GM_CTX) {
    R(0) = gm_u8(R(5) + 45);
    if (CMPU(R(0), 0x8u) != 0) {
        R(6) = gm_u32(R(5) + 4);
        R(7) = gm_u8(R(4) + 159);
        R(0) = gm_u8(R(6) + 4149);
        R(0) = R(7) &R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = 1;
            return;
        }
    }
    hle_prePlayerCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics(ctx, base);
}

/* 0x80035CA0 daEnNetNoko_c::setEatSpitOut (vtable slot 33 (dEn_c's, NSMBW-Decomp's order)): calls
 * dStageActor_c::create, fBase_c::Delete; virtual calls; a 32-byte frame */
static void netnoko_setEatSpitOut(GM_CTX) {
    I2_FN(0x80035CA0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 164);
    ctx->ctr = R(12);
    ctx->lr = 0x80035CCCu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    ctx->lr = 0x80035CE0u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = gm_u8(R(3) + 0);
    R(5) = R(1) + 8;
    LFS(0, R(30) + 180);
    R(3) = 54;
    R(0) = rotl32(R(0), 24) & 0xFF000000u;
    LFS(1, R(30) + 176);
    LFS(2, R(30) + 172);
    R(4) = R(0) | 0x20000000u;
    STFS(R(1) + 8, 2);
    R(6) = 0;
    R(7) = 0;
    STFS(R(1) + 12, 1);
    STFS(R(1) + 16, 0);
    BL(0x80035D18u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(31) + 840);
        gm_set_u8(R(3) + 840, R(0));
        R(0) = gm_u32(R(30) + 872);
        gm_set_u32(R(3) + 872, R(0));
    }
    R(3) = R(30);
    BL(0x80035D38u, hle_Delete__7fBase_cFv);
    R(3) = 1;
}

/* 0x80035D60 daEnNetNoko_c::MameFumiJumpSet (vtable slot 147 (dEn_c's, NSMBW-Decomp's order)):
 * virtual calls; a 16-byte frame */
static void netnoko_MameFumiJumpSet(GM_CTX) {
    I2_FN(0x80035D60u);
    LFS(1, F_0_2815_B560);
    R(3) = R(4);
    R(5) = 0;
    LFS(0, D_8042A310);
    R(6) = 2;
    R(12) = gm_u32(R(3) + 96);
    FS(1, F(1) + F(0));
    LFS(0, F_0_8125_B564);
    R(12) = gm_u32(R(12) + 1024);
    LFS(2, R(4) + 268);
    R(4) = 1;
    FS(1, F(1) * F(0));
    ctx->ctr = R(12);
    ctx->lr = 0x80035DA4u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = gm_u32(D_ENEMY_MNG_C_M_INSTANCE);
    R(0) = 1;
    gm_set_u32(R(3) + 312, R(0));
}

/* 0x80035DC0 daEnNetNoko_c::Normal_VsPlHitCheck (vtable slot 60 (dEn_c's, NSMBW-Decomp's order)):
 * calls usedForDeterminingStatePress_or_playerCollision, dEn_c::playerCollision,
 * dEn_c::killWithSpecifiedState, dEn_c::killByDieFall; a 32-byte frame */
static void netnoko_Normal_VsPlHitCheck(GM_CTX) {
    I2_FN(0x80035DC0u);
    R(6) = 0;
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    BL(0x80035DF4u, hle_usedForDeterminingStatePress_or_playerCollision);
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(3), 1) != 0) {
            if (CMPS(R(3), 3) == 0) {
                R(3) = R(28);
                R(4) = R(31);
                R(5) = 1;
                BL(0x80035E5Cu, hle_killByDieFall__5dEn_cFP13dStageActor_c);
            }
        } else {
            LFS(0, F_0_B548);
            R(6) = GM_HA(D_EN_C_STATE_ID_DIE_FUMI);
            STFS(R(1) + 8, 0);
            R(3) = R(28);
            R(4) = R(31);
            R(5) = R(1) + 8;
            STFS(R(1) + 12, 0);
            R(6) = D_EN_C_STATE_ID_DIE_FUMI;
            R(7) = 1;
            BL(0x80035E40u, hle_killWithSpecifiedState__5dEn_cFP13dStageActor_cP7Point2dP12dStateBase_cUi);
        }
    } else {
        R(3) = R(28);
        R(4) = R(29);
        R(5) = R(30);
        BL(0x80035E0Cu, hle_playerCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics);
    }
}

/* 0x80035E80 daEnNetNoko_c::Normal_VsYoshiHitCheck (vtable slot 61 (dEn_c's, NSMBW-Decomp's
 * order)): calls usedForDeterminingStatePress_or_playerCollision, dEn_c::yoshiCollision,
 * fn_800A0FB0; a 32-byte frame */
static void netnoko_Normal_VsYoshiHitCheck(GM_CTX) {
    I2_FN(0x80035E80u);
    R(6) = 0;
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    BL(0x80035EB4u, hle_usedForDeterminingStatePress_or_playerCollision);
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(3), 1) == 0) {
            R(3) = R(28);
            R(4) = R(31);
            BL(0x80035EE4u, hle_fn_800A0FB0);
        }
    } else {
        R(3) = R(28);
        R(4) = R(29);
        R(5) = R(30);
        BL(0x80035ECCu, hle_yoshiCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics);
    }
}

/* 0x80035F10 daEnNetNoko_c::initializeState_DieFumi (vtable slot 89, its StateID): calls
 * nw4r::g3d::ResFile::GetResAnmChr, m3d::anmChr_c::bind, m3d::mdl_c::bindAnim,
 * dEn_c::dieFall_Begin; a 32-byte frame */
static void netnoko_initializeState_DieFumi(GM_CTX) {
    I2_FN(0x80035F10u);
    R(4) = STR_804278C8;
    NV_R(30, R(3));
    R(3) = R(3) + 1348;
    BL(0x80035F34u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 8, R(3));
    R(3) = R(30) + 1416;
    R(4) = R(30) + 1352;
    R(5) = R(1) + 8;
    R(6) = 0;
    BL(0x80035F4Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, F_1_B544);
    R(3) = R(30) + 1352;
    R(4) = R(30) + 1416;
    BL(0x80035F5Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    NV_R(31, (uint32_t)(int16_t)gm_u16(R(30) + 258));
    R(3) = R(30);
    BL(0x80035F68u, hle_dieFall_Begin__5dEn_cFv);
    gm_set_u16(R(30) + 258, R(31));
}

/* 0x80035F90 daEnNetNoko_c::finalizeState_DieFumi (vtable slot 91, its StateID): a leaf */
static void netnoko_finalizeState_DieFumi(GM_CTX) {

}

/* 0x80035FA0 daEnNetNoko_c::executeState_DieFumi (vtable slot 90, its StateID): calls HandleYSpeed,
 * doSpriteMovement, DoStuffAndMarkDead; virtual calls; a 16-byte frame */
static void netnoko_executeState_DieFumi(GM_CTX) {
    I2_FN(0x80035FA0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    ctx->lr = 0x80035FC8u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(4) = gm_u8(R(31) + 1113);
    R(0) = gm_u8(R(31) + 840);
    R(3) = (uint32_t)(int16_t)gm_u16(R(31) + 256);
    cr_cmp_u(ctx, 0, R(0), R(4));
    R(0) = R(3) - 768;
    gm_set_u16(R(31) + 256, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(4), 1) & 0x1FEu;
        R(3) = D_8042B568;
        R(4) = (uint32_t)(int16_t)gm_u16(R(31) + 258);
        R(0) = (uint32_t)(int16_t)gm_u16(R(3) + R(0));
        R(0) = R(4) + R(0);
        gm_set_u16(R(31) + 258, R(0));
    } else {
        R(0) = rotl32(R(4), 1) & 0x1FEu;
        R(3) = D_8042B568;
        R(3) = (uint32_t)(int16_t)gm_u16(R(3) + R(0));
        R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 258);
        R(0) = R(0) - R(3);
        gm_set_u16(R(31) + 258, R(0));
    }
    R(3) = R(31);
    BL(0x80036020u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80036028u, hle_doSpriteMovement);
    R(0) = gm_u8(R(31) + 913);
    if (CMPS(R(0), 0) == 0) {
        LFS(1, F_1_B544);
        R(3) = R(31);
        R(4) = R(31) + 172;
        BL(0x80036044u, hle_DoStuffAndMarkDead);
    }
}

/* 0x80036060 daEnNetNoko_c::initializeState_DieFall (vtable slot 92, its StateID): calls
 * nw4r::g3d::ResFile::GetResAnmChr, m3d::anmChr_c::bind, m3d::mdl_c::bindAnim,
 * dEn_c::dieFall_Begin; a 32-byte frame */
static void netnoko_initializeState_DieFall(GM_CTX) {
    I2_FN(0x80036060u);
    R(4) = STR_804278C8;
    NV_R(30, R(3));
    R(3) = R(3) + 1348;
    BL(0x80036084u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 8, R(3));
    R(3) = R(30) + 1416;
    R(4) = R(30) + 1352;
    R(5) = R(1) + 8;
    R(6) = 0;
    BL(0x8003609Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, F_1_B544);
    R(3) = R(30) + 1352;
    R(4) = R(30) + 1416;
    BL(0x800360ACu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    NV_R(31, (uint32_t)(int16_t)gm_u16(R(30) + 258));
    R(3) = R(30);
    BL(0x800360B8u, hle_dieFall_Begin__5dEn_cFv);
    LFS(1, R(30) + 232);
    LFS(0, F_0_75);
    R(0) = gm_u8(R(30) + 913);
    FS(0, F(1) * F(0));
    gm_set_u16(R(30) + 258, R(31));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    STFS(R(30) + 232, 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, F_0_25_B574);
        STFS(R(30) + 240, 0);
    } else {
        LFS(0, F_M0_25);
        STFS(R(30) + 240, 0);
    }
}

/* 0x80036110 daEnNetNoko_c::finalizeState_DieFall (vtable slot 94, its StateID): a leaf */
static void netnoko_finalizeState_DieFall(GM_CTX) {

}

/* 0x80036120 daEnNetNoko_c::executeState_DieFall (vtable slot 93, its StateID): calls HandleYSpeed,
 * UpdateObjectPosBasedOnSpeedValues_real, DoStuffAndMarkDead; virtual calls; a 16-byte frame */
static void netnoko_executeState_DieFall(GM_CTX) {
    I2_FN(0x80036120u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    ctx->lr = 0x80036148u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(4) = gm_u8(R(31) + 1113);
    R(0) = gm_u8(R(31) + 840);
    R(3) = (uint32_t)(int16_t)gm_u16(R(31) + 256);
    cr_cmp_u(ctx, 0, R(0), R(4));
    R(0) = R(3) - 1536;
    gm_set_u16(R(31) + 256, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(4), 1) & 0x1FEu;
        R(3) = D_8042B578;
        R(4) = (uint32_t)(int16_t)gm_u16(R(31) + 258);
        R(0) = (uint32_t)(int16_t)gm_u16(R(3) + R(0));
        R(0) = R(4) + R(0);
        gm_set_u16(R(31) + 258, R(0));
    } else {
        R(0) = rotl32(R(4), 1) & 0x1FEu;
        R(3) = D_8042B578;
        R(3) = (uint32_t)(int16_t)gm_u16(R(3) + R(0));
        R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 258);
        R(0) = R(0) - R(3);
        gm_set_u16(R(31) + 258, R(0));
    }
    R(0) = gm_u8(R(31) + 913);
    LFS(4, F_0_0015);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    LFS(5, F_0_1_B580);
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(31) + 220);
        LFS(0, F_1_B544);
        FS(3, F(1) + F(4));
        LFS(2, R(31) + 224);
        FS(0, F(0) + F(5));
        LFS(1, R(31) + 228);
        FS(2, F(2) + F(4));
        STFS(R(31) + 220, 3);
        FS(1, F(1) + F(4));
        STFS(R(31) + 224, 2);
        cr_fcmp(ctx, 0, F(3), F(0));
        STFS(R(31) + 228, 1);
        if (CR_BIT(ctx, 1)) {
            STFS(R(31) + 220, 0);
            STFS(R(31) + 224, 0);
            STFS(R(31) + 228, 0);
        }
    } else {
        LFS(1, R(31) + 220);
        LFS(0, F_1_B544);
        FS(3, F(1) - F(4));
        LFS(2, R(31) + 224);
        FS(0, F(0) - F(5));
        LFS(1, R(31) + 228);
        FS(2, F(2) - F(4));
        STFS(R(31) + 220, 3);
        FS(1, F(1) - F(4));
        STFS(R(31) + 224, 2);
        cr_fcmp(ctx, 0, F(3), F(0));
        STFS(R(31) + 228, 1);
        if (CR_BIT(ctx, 0)) {
            STFS(R(31) + 220, 0);
            STFS(R(31) + 224, 0);
            STFS(R(31) + 228, 0);
        }
    }
    R(3) = R(31);
    BL(0x80036238u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80036240u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(0) = gm_u8(R(31) + 913);
    if (CMPS(R(0), 0) == 0) {
        LFS(1, F_1_B544);
        R(3) = R(31);
        R(4) = R(31) + 172;
        BL(0x8003625Cu, hle_DoStuffAndMarkDead);
    }
}

/* 0x80036270 daEnNetNoko_c::vf298 (vtable slot 164: the class's own virtual (by use)): virtual
 * calls */
static void netnoko_vf298(GM_CTX) {
    { uint32_t ea_ = R(3) + 1352; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x80036280 daEnNetNoko_c::isQuakeDamage (vtable slot 82 (dEn_c's, NSMBW-Decomp's order)): a leaf
 * */
static void netnoko_isQuakeDamage(GM_CTX) {
    R(3) = 1;
}

/* 0x80036290 daEnNetNoko_c::~daEnNetNoko_c (vtable slot 16 (dEn_c's, NSMBW-Decomp's order)): calls
 * m3d::anmTexPat_c::__dt, m3d::fanm_c::__dt, m3d::mdl_c::__dt, dHeapAllocator_c::__dt, dEn_c::__dt,
 * _Z17FreeFromGameHeap1Pv; a 16-byte frame */
static void netnoko_dtor_daEnNetNoko_c(GM_CTX) {
    I2_FN(0x80036290u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1476;
        BL(0x800362C0u, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x588u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x800362D0u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1352;
        R(4) = -1;
        BL(0x800362DCu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1320;
        R(4) = -1;
        BL(0x800362E8u, hle___dt__16dHeapAllocator_cFv);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x800362FCu, hle___dt__5dEn_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8003630Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80036330 daEnNetNoko_c::~daEnNetNoko_c (vtable slot 16 (dEn_c's, NSMBW-Decomp's order)): calls
 * dEn_c::__dt, _Z17FreeFromGameHeap1Pv; a 16-byte frame */
static void netnoko_dtor_daEnNetNoko_c_36330(GM_CTX) {
    I2_FN(0x80036330u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8003635Cu, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8003636Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80036390 (daEnNetNoko_c's static init: its StateIDs) (.ctors): calls daEnObjCoinBlock_c: a
 * StateID base getter (returns &StateID_DieFumi__5dEn_c, 0x80357BB4), dStateBase_c::__ct,
 * __register_global_object, daEnObjCoinBlock_c: a StateID base getter (returns
 * &StateID_DieFall__5dEn_c, 0x80357BF4); a 112-byte frame */
static void netnoko_sinit(GM_CTX) {
    I2_FN(0x80036390u);
    NV_R(29, GM_HA(STR_80305310));
    NV_R(28, GM_HA(D_80353760));
    NV_R(29, STR_80305310);
    R(5) = R(29) + 728;
    R(11) = gm_u32(R(29) + 728);
    R(4) = R(29) + 740;
    R(3) = R(29) + 752;
    R(10) = gm_u32(R(5) + 4);
    NV_R(28, D_80353760);
    R(9) = gm_u32(R(5) + 8);
    NV_R(27, R(29) + 800);
    R(8) = gm_u32(R(29) + 740);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 752);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(R(1) + 44, R(11));
    gm_set_u32(R(1) + 48, R(10));
    gm_set_u32(R(1) + 52, R(9));
    gm_set_u32(R(1) + 56, R(8));
    gm_set_u32(R(1) + 60, R(7));
    gm_set_u32(R(1) + 64, R(6));
    gm_set_u32(R(1) + 68, R(5));
    gm_set_u32(R(1) + 72, R(4));
    gm_set_u32(R(1) + 76, R(0));
    BL(0x80036410u, hle_fn_80036640);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 12;
    BL(0x80036420u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    NV_R(27, gm_u32(R(1) + 68));
    R(12) = gm_u32(R(1) + 72);
    NV_R(30, GM_HA(VT_DSTATEBASE_C));
    R(11) = gm_u32(R(1) + 76);
    NV_R(30, VT_DSTATEBASE_C);
    R(10) = gm_u32(R(1) + 56);
    NV_R(31, GM_HA(FN_800365D0));
    R(9) = gm_u32(R(1) + 60);
    R(4) = FN_800365D0;
    R(8) = gm_u32(R(1) + 64);
    R(5) = R(28) + 0;
    R(7) = gm_u32(R(1) + 44);
    R(6) = gm_u32(R(1) + 48);
    R(0) = gm_u32(R(1) + 52);
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 12, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x8003648Cu, __register_global_object_802DC780);
    R(5) = R(29) + 764;
    R(4) = R(29) + 776;
    R(3) = R(29) + 788;
    R(11) = gm_u32(R(29) + 764);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 832);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 776);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 788);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(R(1) + 8, R(11));
    gm_set_u32(R(1) + 12, R(10));
    gm_set_u32(R(1) + 16, R(9));
    gm_set_u32(R(1) + 20, R(8));
    gm_set_u32(R(1) + 24, R(7));
    gm_set_u32(R(1) + 28, R(6));
    gm_set_u32(R(1) + 32, R(5));
    gm_set_u32(R(1) + 36, R(4));
    gm_set_u32(R(1) + 40, R(0));
    BL(0x800364E8u, hle_fn_80036630);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 76;
    BL(0x800364F8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 76;
    NV_R(27, gm_u32(R(1) + 32));
    R(12) = gm_u32(R(1) + 36);
    R(4) = R(31) + 26064;
    R(11) = gm_u32(R(1) + 40);
    R(5) = R(28) + 64;
    R(10) = gm_u32(R(1) + 20);
    R(9) = gm_u32(R(1) + 24);
    R(8) = gm_u32(R(1) + 28);
    R(7) = gm_u32(R(1) + 8);
    R(6) = gm_u32(R(1) + 12);
    R(0) = gm_u32(R(1) + 16);
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 76, R(30));
    gm_set_u32(R(3) + 48, R(29));
    BL(0x80036558u, __register_global_object_802DC780);
    R(11) = R(1) + 112;
}

/* ================================================================== daEnObjCoinBlock_c: the coin that turns into a block (by its StateIDs) */

/* 0x80036630 daEnObjCoinBlock_c: a StateID base getter (returns &StateID_DieFall__5dEn_c,
 * 0x80357BF4) (its body): a leaf */
static void coinblk_stateBase_36630(GM_CTX) {
    R(3) = GM_HA(D_EN_C_STATE_ID_DIE_FALL);
    R(3) = D_EN_C_STATE_ID_DIE_FALL;
}

/* 0x80036640 daEnObjCoinBlock_c: a StateID base getter (returns &StateID_DieFumi__5dEn_c,
 * 0x80357BB4) (its body): a leaf */
static void coinblk_stateBase_36640(GM_CTX) {
    R(3) = GM_HA(D_EN_C_STATE_ID_DIE_FUMI);
    R(3) = D_EN_C_STATE_ID_DIE_FUMI;
}

/* 0x80036930 (by use): calls fBase_c::search; a 16-byte frame */
static void coinblk_36930(GM_CTX) {
    I2_FN(0x80036930u);
    R(4) = 0;
    NV_R(31, R(3));
    for (;;) {
        R(3) = 592;
        BL(0x80036974u, hle_search__7fBase_cF6ActorsP7fBase_c);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(4) = R(3);
        if (!CR_BIT(ctx, 2)) {
            GM_LOOP();
            R(5) = gm_u32(R(31) + 1828);
            R(0) = gm_u32(R(3) + 976);
            if (CMPS(R(5), R(0)) == 0) {
                R(4) = gm_u32(R(3) + 996);
                R(0) = R(4) + 1;
                gm_set_u32(R(3) + 996, R(0));
                return;
            }
        } else {
            R(4) = 0;
            for (;;) {
                R(3) = 593;
                BL(0x800369B0u, hle_search__7fBase_cF6ActorsP7fBase_c);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                R(4) = R(3);
                if (!CR_BIT(ctx, 2)) {
                    GM_LOOP();
                    R(5) = gm_u32(R(31) + 1828);
                    R(0) = gm_u32(R(3) + 976);
                    if (CMPS(R(5), R(0)) == 0) {
                        R(4) = gm_u32(R(3) + 996);
                        R(0) = R(4) + 1;
                        gm_set_u32(R(3) + 996, R(0));
                        return;
                    }
                } else {
                    return;
                }
            }
        }
    }
}

/* 0x800369D0 (by use): calls fn_800D0470, dBg_c::CoinGetBitSet, fn_80036930; a 32-byte frame */
static void coinblk_369d0(GM_CTX) {
    I2_FN(0x800369D0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1808);
    if (CMPS(R(0), 1) != 0) {
        LFS(0, R(31) + 1772);
        LFS(1, R(31) + 1768);
        ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
        R(3) = gm_u32(D_BG_C_M_BG_P);
        ctx->f[1].u = fctiw_bits(F(1), 1);
        R(6) = gm_u8(R(31) + 911);
        ctx->f[0].u = fctiw_bits(F(0), 1);
        { uint32_t ea_ = (R(1) + 8); st64(base, ea_, ctx->f[1].u); }
        { uint32_t ea_ = (R(1) + 16); st64(base, ea_, ctx->f[0].u); }
        R(4) = gm_u32(R(1) + 12);
        R(5) = gm_u32(R(1) + 20);
        R(4) = R(4) & 0xFFFFu;
        R(5) = R(5) & 0xFFFFu;
        BL(0x80036A48u, hle_CoinGetBitSet__5dBg_cFUsUsi);
        R(0) = gm_u32(R(31) + 1816);
        if (CMPU(R(0), 0x8u) == 0) {
            R(3) = R(31);
            BL(0x80036A5Cu, hle_fn_80036930);
        }
    } else {
        R(5) = gm_u32(D_SC_STAGE_C_M_INSTANCE);
        R(4) = R(31) + 1768;
        R(3) = gm_u32(D_80429FC8);
        R(6) = 3;
        R(5) = gm_u8(R(5) + 4622);
        R(7) = 2;
        BL(0x80036A0Cu, hle_fn_800D0470);
    }
}

/* 0x80036A70 (by use): calls fBase_c::Delete, dBg_ctr_c::entry; a 16-byte frame */
static void coinblk_36a70(GM_CTX) {
    I2_FN(0x80036A70u);
    R(0) = gm_u32(R(3) + 1548);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(3) + 1332;
        BL(0x80036A9Cu, hle_entry__9dBg_ctr_cFv);
        R(3) = 0;
    } else {
        BL(0x80036A8Cu, hle_Delete__7fBase_cFv);
        R(3) = 1;
    }
}

/* 0x80036AB0 (by use): calls daEnBlockMain_c::blockResult, daPyMng_c::getPlayer, fn_80087F40,
 * fn_800369D0, dBg_ctr_c::release, dStageActor_c::Delete; virtual calls; a 32-byte frame */
static void coinblk_36ab0(GM_CTX) {
    I2_FN(0x80036AB0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    ctx->lr = 0x80036ADCu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(3) + 0);
    R(4) = GM_HA(D_80353970);
    R(4) = D_80353970;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x80036AF4u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80036B0Cu, hle_blockResult__15daEnBlockMain_cFv);
        R(0) = R(3) & 0xFFu;
        CR0(ctx, R(0));
        NV_R(30, R(3));
        if (!CR_BIT(ctx, 2)) {
            do {
                R(3) = gm_u8(R(31) + 1684);
                R(3) = (uint32_t)(int8_t)R(3);
                BL(0x80036B24u, hle_getPlayer__9daPyMng_cFi);
                R(0) = R(30) & 0xFFu;
                R(4) = 0;
                if (CMPU(R(0), 0x3u) == 0) {
                    R(4) = 1;
                } else {
                    R(0) = gm_u32(R(3) + 4240);
                    R(3) = (uint32_t)(int8_t)R(0);
                    if (CMPS(R(3), 1) != 0) {
                        if (CMPS(R(3), 2) != 0) {
                            R(0) = R(3) - 4;
                            R(0) = R(0) & 0xFFu;
                            if (CMPU(R(0), 0x2u) > 0) {
                                break;
                            }
                        }
                    }
                    R(4) = 1;
                }
            } while (0);
            if (CMPS(R(4), 0) == 0) {
                R(0) = R(30) & 0xFFu;
                if (CMPU(R(0), 0x1u) != 0) {
                    R(12) = gm_u32(R(31) + 96);
                    R(4) = GM_HA(DA_EN_BLOCK_MAIN_C_STATE_ID_DOWN_MOVE_DIFF);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = DA_EN_BLOCK_MAIN_C_STATE_ID_DOWN_MOVE_DIFF;
                    ctx->ctr = R(12);
                    ctx->lr = 0x80036C6Cu; ppc_call_indirect(ctx, base, ctx->ctr);
                    R(0) = 1;
                    gm_set_u8(R(31) + 1674, R(0));
                    gm_set_u8(R(31) + 1673, R(0));
                } else {
                    R(12) = gm_u32(R(31) + 96);
                    R(4) = GM_HA(DA_EN_BLOCK_MAIN_C_STATE_ID_UP_MOVE_DIFF);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = DA_EN_BLOCK_MAIN_C_STATE_ID_UP_MOVE_DIFF;
                    ctx->ctr = R(12);
                    ctx->lr = 0x80036C3Cu; ppc_call_indirect(ctx, base, ctx->ctr);
                    R(3) = 2;
                    R(0) = 0;
                    gm_set_u8(R(31) + 1674, R(3));
                    gm_set_u8(R(31) + 1673, R(0));
                }
            } else {
                do {
                    LFS(1, R(31) + 172);
                    R(0) = 1;
                    LFS(2, F_8_B588);
                    LFS(0, R(31) + 1572);
                    FS(1, F(1) - F(2));
                    FS(0, F(1) + F(0));
                    STFS(R(1) + 8, 0);
                    LFS(1, R(31) + 176);
                    LFS(0, R(31) + 1576);
                    FS(1, F(2) + F(1));
                    FS(0, F(1) + F(0));
                    STFS(R(1) + 12, 0);
                    R(3) = gm_u8(R(31) + 1677);
                    gm_set_u8(R(1) + 16, R(3));
                    gm_set_u8(R(1) + 17, R(0));
                    gm_set_u8(R(1) + 18, R(0));
                    R(0) = gm_u32(R(31) + 1612);
                    if (CMPS(R(0), 0) != 0) {
                        R(0) = gm_u8(R(31) + 1652);
                        R(0) = (uint32_t)(int8_t)R(0);
                        if (CMPS(R(0), -1) == 0) {
                            R(0) = -1;
                            gm_set_u8(R(1) + 19, R(0));
                            break;
                        }
                    }
                    R(0) = gm_u8(R(31) + 1684);
                    gm_set_u8(R(1) + 19, R(0));
                } while (0);
                R(0) = 0;
                gm_set_u16(R(1) + 20, R(0));
                R(3) = gm_u32(D_80429E18);
                R(4) = R(1) + 8;
                BL(0x80036BF4u, hle_fn_80087F40);
                R(3) = R(31);
                BL(0x80036BFCu, hle_fn_800369D0);
                R(3) = R(31) + 1332;
                BL(0x80036C04u, hle_release__9dBg_ctr_cFv);
                R(3) = R(31);
                R(4) = 1;
                BL(0x80036C10u, hle_Delete__13dStageActor_cFUc);
            }
        }
    }
}

/* 0x80036C90 (by use): calls Physics::setup; a 32-byte frame */
static void coinblk_36c90(GM_CTX) {
    I2_FN(0x80036C90u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 1808);
    if (CMPS(R(0), 1) != 0) {
        R(5) = GM_HA(D_803539A0);
        R(4) = R(29);
        R(5) = D_803539A0;
        R(6) = 1;
        R(7) = 0;
        R(8) = 0;
        R(3) = R(3) + 1332;
        BL(0x80036D04u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    } else {
        R(5) = GM_HA(D_803539BC);
        R(4) = R(29);
        R(5) = D_803539BC;
        R(6) = 1;
        R(7) = 0;
        R(8) = 0;
        R(3) = R(3) + 1332;
        BL(0x80036CE0u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    }
    R(3) = 5;
    R(0) = 0;
    gm_set_u8(R(29) + 1553, R(30));
    gm_set_u8(R(29) + 1554, R(31));
    gm_set_u32(R(29) + 1536, R(3));
    gm_set_u32(R(29) + 1540, R(0));
}

/* 0x80036D40 (by use): calls Physics::setup; a 16-byte frame */
static void coinblk_36d40(GM_CTX) {
    I2_FN(0x80036D40u);
    LFS(0, F_1_B58C);
    R(8) = R(4);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1808);
    STFS(R(3) + 1756, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    STFS(R(3) + 1760, 0);
    STFS(R(3) + 1764, 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(1, F_8_B588);
        LFS(2, F_M8_B590);
        LFS(0, F_M7_B59C);
        STFS(R(3) + 1728, 2);
        STFS(R(3) + 1732, 1);
        STFS(R(3) + 1736, 1);
        STFS(R(3) + 1740, 0);
    } else {
        LFS(3, F_M8_B590);
        LFS(2, F_16_B594);
        LFS(1, F_8_B588);
        LFS(0, F_0_B598);
        STFS(R(3) + 1728, 3);
        STFS(R(3) + 1732, 2);
        STFS(R(3) + 1736, 1);
        STFS(R(3) + 1740, 0);
    }
    R(7) = GM_HA(FN_DA_EN_BLOCK_MAIN_C_OPHYSICS_CALLBACK1);
    R(6) = GM_HA(FN_DA_EN_BLOCK_MAIN_C_OPHYSICS_CALLBACK2);
    R(9) = GM_HA(FN_800210F0);
    R(4) = R(31);
    R(7) = FN_DA_EN_BLOCK_MAIN_C_OPHYSICS_CALLBACK1;
    R(6) = FN_DA_EN_BLOCK_MAIN_C_OPHYSICS_CALLBACK2;
    R(9) = FN_800210F0;
    gm_set_u32(R(3) + 1744, R(7));
    R(7) = R(5);
    R(5) = R(3) + 1728;
    gm_set_u32(R(3) + 1748, R(6));
    R(6) = R(8) & 0xFFu;
    R(8) = R(3) + 1756;
    gm_set_u32(R(3) + 1752, R(9));
    R(3) = R(3) + 1332;
    BL(0x80036DF4u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(3) = 0;
    R(0) = 224;
    gm_set_u32(R(31) + 1536, R(3));
    gm_set_u32(R(31) + 1540, R(0));
}

/* 0x80036E20 (by use): calls fn_800D87B0, fn_80036C90, fn_80036D40; virtual calls; a 16-byte frame
 * */
static void coinblk_36e20(GM_CTX) {
    I2_FN(0x80036E20u);
    R(4) = 0;
    NV_R(31, R(3));
    R(3) = gm_u32(D_8042A000);
    BL(0x80036E40u, hle_fn_800D87B0);
    R(0) = gm_u32(R(31) + 1812);
    if (CMPS(R(0), 0) != 0) {
        if (CMPS(R(3), 0) == 0) {
            R(0) = gm_u32(R(31) + 1808);
            if (CMPS(R(0), 1) != 0) {
                R(12) = gm_u32(R(31) + 916);
                R(3) = R(31) + 916;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                ctx->lr = 0x80036FE4u; ppc_call_indirect(ctx, base, ctx->ctr);
                R(12) = gm_u32(R(3) + 0);
                R(4) = GM_HA(D_80353970);
                R(4) = D_80353970;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                ctx->lr = 0x80036FFCu; ppc_call_indirect(ctx, base, ctx->ctr);
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) |R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = 0;
                    gm_set_u32(R(31) + 1812, R(0));
                    R(4) = gm_u32(R(31) + 1680);
                    R(3) = R(31);
                    R(5) = gm_u8(R(31) + 911);
                    BL(0x80037024u, hle_fn_80036C90);
                    R(12) = gm_u32(R(31) + 96);
                    R(4) = GM_HA(D_80353930);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = D_80353930;
                    ctx->ctr = R(12);
                    ctx->lr = 0x80037040u; ppc_call_indirect(ctx, base, ctx->ctr);
                }
            } else {
                R(12) = gm_u32(R(31) + 916);
                R(3) = R(31) + 916;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                ctx->lr = 0x80036F70u; ppc_call_indirect(ctx, base, ctx->ctr);
                R(12) = gm_u32(R(3) + 0);
                R(4) = GM_HA(D_80353930);
                R(4) = D_80353930;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                ctx->lr = 0x80036F88u; ppc_call_indirect(ctx, base, ctx->ctr);
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) |R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = 0;
                    gm_set_u32(R(31) + 1812, R(0));
                    R(4) = gm_u32(R(31) + 1680);
                    R(3) = R(31);
                    R(5) = gm_u8(R(31) + 911);
                    BL(0x80036FB0u, hle_fn_80036D40);
                    R(12) = gm_u32(R(31) + 96);
                    R(4) = GM_HA(D_80353970);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = D_80353970;
                    ctx->ctr = R(12);
                    ctx->lr = 0x80036FCCu; ppc_call_indirect(ctx, base, ctx->ctr);
                }
            }
        }
    } else {
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(31) + 1808);
            if (CMPS(R(0), 1) != 0) {
                R(12) = gm_u32(R(31) + 916);
                R(3) = R(31) + 916;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                ctx->lr = 0x80036EE8u; ppc_call_indirect(ctx, base, ctx->ctr);
                R(12) = gm_u32(R(3) + 0);
                R(4) = GM_HA(D_80353930);
                R(4) = D_80353930;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                ctx->lr = 0x80036F00u; ppc_call_indirect(ctx, base, ctx->ctr);
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) |R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = 1;
                    gm_set_u32(R(31) + 1812, R(0));
                    R(4) = gm_u32(R(31) + 1680);
                    R(3) = R(31);
                    R(5) = gm_u8(R(31) + 911);
                    BL(0x80036F28u, hle_fn_80036D40);
                    R(12) = gm_u32(R(31) + 96);
                    R(4) = GM_HA(D_80353970);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = D_80353970;
                    ctx->ctr = R(12);
                    ctx->lr = 0x80036F44u; ppc_call_indirect(ctx, base, ctx->ctr);
                }
            } else {
                R(12) = gm_u32(R(31) + 916);
                R(3) = R(31) + 916;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                ctx->lr = 0x80036E74u; ppc_call_indirect(ctx, base, ctx->ctr);
                R(12) = gm_u32(R(3) + 0);
                R(4) = GM_HA(D_80353970);
                R(4) = D_80353970;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                ctx->lr = 0x80036E8Cu; ppc_call_indirect(ctx, base, ctx->ctr);
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) |R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = 1;
                    gm_set_u32(R(31) + 1812, R(0));
                    R(4) = gm_u32(R(31) + 1680);
                    R(3) = R(31);
                    R(5) = gm_u8(R(31) + 911);
                    BL(0x80036EB4u, hle_fn_80036C90);
                    R(12) = gm_u32(R(31) + 96);
                    R(4) = GM_HA(D_80353930);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = D_80353930;
                    ctx->ctr = R(12);
                    ctx->lr = 0x80036ED0u; ppc_call_indirect(ctx, base, ctx->ctr);
                }
            }
        }
    }
}

/* 0x80037060 (by use): calls fBase_c::search; a 32-byte frame */
static void coinblk_37060(GM_CTX) {
    I2_FN(0x80037060u);
    R(4) = 0;
    NV_R(31, R(3));
    for (;;) {
        R(3) = 489;
        BL(0x80037080u, hle_search__7fBase_cF6ActorsP7fBase_c);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(3) + 4);
            R(4) = gm_u32(R(31) + 1820);
            R(0) = rotl32(R(0), 28) & 0xFu;
            if (CMPU(R(4), R(0)) == 0) {
                R(0) = gm_u32(R(3) + 0);
                gm_set_u32(R(31) + 1724, R(0));
                LFS(3, R(31) + 1788);
                LFS(0, R(3) + 1012);
                LFS(2, R(31) + 1784);
                FS(3, F(3) - F(0));
                LFS(1, R(3) + 1008);
                LFS(0, R(3) + 1004);
                R(3) = 1;
                FS(2, F(2) - F(1));
                LFS(1, R(31) + 1780);
                FS(0, F(1) - F(0));
                STFS(R(1) + 16, 3);
                STFS(R(1) + 12, 2);
                STFS(R(1) + 8, 0);
                STFS(R(31) + 1792, 0);
                STFS(R(31) + 1796, 2);
                STFS(R(31) + 1800, 3);
                return;
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(4) = R(3);
        if (!CR_BIT(ctx, 2)) {
            GM_LOOP();
        } else {
            R(3) = 0;
            return;
        }
    }
}

/* 0x80037110 (by use): calls fBase_c::search; a 16-byte frame */
static void coinblk_37110(GM_CTX) {
    I2_FN(0x80037110u);
    R(4) = 0;
    NV_R(31, R(3));
    for (;;) {
        R(3) = 448;
        BL(0x80037130u, hle_search__7fBase_cF6ActorsP7fBase_c);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(3) + 4);
            R(4) = gm_u32(R(31) + 1820);
            R(0) = rotl32(R(0), 8) & 0xFFu;
            if (CMPU(R(4), R(0)) == 0) {
                R(0) = gm_u32(R(3) + 0);
                gm_set_u32(R(31) + 1724, R(0));
                LFS(0, R(3) + 1316);
                STFS(R(31) + 1804, 0);
                R(0) = gm_u8(R(3) + 1441);
                R(3) = 1;
                gm_set_u32(R(31) + 1824, R(0));
                return;
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(4) = R(3);
        if (!CR_BIT(ctx, 2)) {
            GM_LOOP();
        } else {
            R(3) = 0;
            return;
        }
    }
}

/* 0x80037190 (by use): calls fBase_c::search; a 16-byte frame */
static void coinblk_37190(GM_CTX) {
    I2_FN(0x80037190u);
    R(4) = 0;
    NV_R(31, R(3));
    for (;;) {
        R(3) = 606;
        BL(0x800371B0u, hle_search__7fBase_cF6ActorsP7fBase_c);
        if (CMPS(R(3), 0) != 0) {
            R(4) = gm_u32(R(31) + 1820);
            R(0) = gm_u32(R(3) + 1196);
            if (CMPU(R(4), R(0)) == 0) {
                R(0) = gm_u32(R(3) + 0);
                gm_set_u32(R(31) + 1724, R(0));
                LFS(0, R(3) + 1136);
                STFS(R(31) + 1792, 0);
                LFS(0, R(3) + 1140);
                STFS(R(31) + 1796, 0);
                LFS(0, R(3) + 1144);
                R(3) = 1;
                STFS(R(31) + 1800, 0);
                return;
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(4) = R(3);
        if (!CR_BIT(ctx, 2)) {
            GM_LOOP();
        } else {
            R(3) = 0;
            return;
        }
    }
}

/* 0x80037220 (by use): calls fBase_c::search; a 16-byte frame */
static void coinblk_37220(GM_CTX) {
    I2_FN(0x80037220u);
    R(4) = 0;
    NV_R(31, R(3));
    for (;;) {
        R(3) = 503;
        BL(0x80037240u, hle_search__7fBase_cF6ActorsP7fBase_c);
        if (CMPS(R(3), 0) != 0) {
            R(4) = gm_u32(R(31) + 1820);
            R(0) = gm_u32(R(3) + 1784);
            if (CMPU(R(4), R(0)) == 0) {
                R(0) = gm_u32(R(3) + 0);
                gm_set_u32(R(31) + 1724, R(0));
                LFS(0, R(3) + 1580);
                STFS(R(31) + 1792, 0);
                LFS(0, R(3) + 1584);
                STFS(R(31) + 1796, 0);
                LFS(0, R(3) + 1588);
                R(3) = 1;
                STFS(R(31) + 1800, 0);
                return;
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(4) = R(3);
        if (!CR_BIT(ctx, 2)) {
            GM_LOOP();
        } else {
            R(3) = 0;
            return;
        }
    }
}

/* 0x800372B0 (by use): calls fBase_c::search; a 16-byte frame */
static void coinblk_372b0(GM_CTX) {
    I2_FN(0x800372B0u);
    R(4) = 0;
    NV_R(31, R(3));
    for (;;) {
        R(3) = 504;
        BL(0x800372D0u, hle_search__7fBase_cF6ActorsP7fBase_c);
        if (CMPS(R(3), 0) != 0) {
            R(4) = gm_u32(R(31) + 1820);
            R(0) = gm_u32(R(3) + 1788);
            if (CMPU(R(4), R(0)) == 0) {
                R(0) = gm_u32(R(3) + 0);
                gm_set_u32(R(31) + 1724, R(0));
                LFS(0, R(3) + 1580);
                STFS(R(31) + 1792, 0);
                LFS(0, R(3) + 1584);
                STFS(R(31) + 1796, 0);
                LFS(0, R(3) + 1588);
                R(3) = 1;
                STFS(R(31) + 1800, 0);
                return;
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(4) = R(3);
        if (!CR_BIT(ctx, 2)) {
            GM_LOOP();
        } else {
            R(3) = 0;
            return;
        }
    }
}

/* 0x80037340 (by use): a leaf */
static void coinblk_37340(GM_CTX) {

}

/* 0x80037350 (by use): a leaf */
static void coinblk_37350(GM_CTX) {

}

/* 0x80037360 (by use): calls fn_80037060; virtual calls; a 16-byte frame */
static void coinblk_37360(GM_CTX) {
    I2_FN(0x80037360u);
    NV_R(31, R(3));
    BL(0x80037378u, hle_fn_80037060);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + 1808);
        if (CMPS(R(0), 1) != 0) {
            R(12) = gm_u32(R(31) + 96);
            R(4) = GM_HA(D_80353930);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = D_80353930;
            ctx->ctr = R(12);
            ctx->lr = 0x800373C8u; ppc_call_indirect(ctx, base, ctx->ctr);
        } else {
            R(12) = gm_u32(R(31) + 96);
            R(4) = GM_HA(D_80353970);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = D_80353970;
            ctx->ctr = R(12);
            ctx->lr = 0x800373A8u; ppc_call_indirect(ctx, base, ctx->ctr);
        }
    }
}

/* 0x800373E0 (by use): a leaf */
static void coinblk_373e0(GM_CTX) {

}

/* 0x800373F0 (by use): a leaf */
static void coinblk_373f0(GM_CTX) {

}

/* 0x80037400 (by use): calls fn_80037110; virtual calls; a 16-byte frame */
static void coinblk_37400(GM_CTX) {
    I2_FN(0x80037400u);
    NV_R(31, R(3));
    BL(0x80037418u, hle_fn_80037110);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + 1808);
        if (CMPS(R(0), 1) != 0) {
            R(12) = gm_u32(R(31) + 96);
            R(4) = GM_HA(D_80353930);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = D_80353930;
            ctx->ctr = R(12);
            ctx->lr = 0x80037468u; ppc_call_indirect(ctx, base, ctx->ctr);
        } else {
            R(12) = gm_u32(R(31) + 96);
            R(4) = GM_HA(D_80353970);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = D_80353970;
            ctx->ctr = R(12);
            ctx->lr = 0x80037448u; ppc_call_indirect(ctx, base, ctx->ctr);
        }
    }
}

/* 0x80037480 (by use): a leaf */
static void coinblk_37480(GM_CTX) {

}

/* 0x80037490 (by use): a leaf */
static void coinblk_37490(GM_CTX) {

}

/* 0x800374A0 (by use): calls fn_80037190; virtual calls; a 16-byte frame */
static void coinblk_374a0(GM_CTX) {
    I2_FN(0x800374A0u);
    NV_R(31, R(3));
    BL(0x800374B8u, hle_fn_80037190);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + 1808);
        if (CMPS(R(0), 1) != 0) {
            R(12) = gm_u32(R(31) + 96);
            R(4) = GM_HA(D_80353930);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = D_80353930;
            ctx->ctr = R(12);
            ctx->lr = 0x80037508u; ppc_call_indirect(ctx, base, ctx->ctr);
        } else {
            R(12) = gm_u32(R(31) + 96);
            R(4) = GM_HA(D_80353970);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = D_80353970;
            ctx->ctr = R(12);
            ctx->lr = 0x800374E8u; ppc_call_indirect(ctx, base, ctx->ctr);
        }
    }
}

/* 0x80037520 (by use): a leaf */
static void coinblk_37520(GM_CTX) {

}

/* 0x80037530 (by use): a leaf */
static void coinblk_37530(GM_CTX) {

}

/* 0x80037540 (by use): calls fn_80037220; virtual calls; a 16-byte frame */
static void coinblk_37540(GM_CTX) {
    I2_FN(0x80037540u);
    NV_R(31, R(3));
    BL(0x80037558u, hle_fn_80037220);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + 1808);
        if (CMPS(R(0), 1) != 0) {
            R(12) = gm_u32(R(31) + 96);
            R(4) = GM_HA(D_80353930);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = D_80353930;
            ctx->ctr = R(12);
            ctx->lr = 0x800375A8u; ppc_call_indirect(ctx, base, ctx->ctr);
        } else {
            R(12) = gm_u32(R(31) + 96);
            R(4) = GM_HA(D_80353970);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = D_80353970;
            ctx->ctr = R(12);
            ctx->lr = 0x80037588u; ppc_call_indirect(ctx, base, ctx->ctr);
        }
    }
}

/* 0x800375C0 (by use): a leaf */
static void coinblk_375c0(GM_CTX) {

}

/* 0x800375D0 (by use): a leaf */
static void coinblk_375d0(GM_CTX) {

}

/* 0x800375E0 (by use): calls fn_800372B0; virtual calls; a 16-byte frame */
static void coinblk_375e0(GM_CTX) {
    I2_FN(0x800375E0u);
    NV_R(31, R(3));
    BL(0x800375F8u, hle_fn_800372B0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + 1808);
        if (CMPS(R(0), 1) != 0) {
            R(12) = gm_u32(R(31) + 96);
            R(4) = GM_HA(D_80353930);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = D_80353930;
            ctx->ctr = R(12);
            ctx->lr = 0x80037648u; ppc_call_indirect(ctx, base, ctx->ctr);
        } else {
            R(12) = gm_u32(R(31) + 96);
            R(4) = GM_HA(D_80353970);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = D_80353970;
            ctx->ctr = R(12);
            ctx->lr = 0x80037628u; ppc_call_indirect(ctx, base, ctx->ctr);
        }
    }
}

/* 0x80037660 (by use): calls dBc_c::set */
static void coinblk_37660(GM_CTX) {
    R(4) = R(3);
    R(5) = 0;
    R(6) = 0;
    R(7) = 0;
    R(3) = R(3) + 492;
    hle_set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c(ctx, base);
}

/* 0x80037680 (by use): a leaf */
static void coinblk_37680(GM_CTX) {

}

/* 0x80037690 (by use): calls fn_80036A70, fn_800369D0, fn_80036E20; a 16-byte frame */
static void coinblk_37690(GM_CTX) {
    I2_FN(0x80037690u);
    NV_R(31, R(3));
    BL(0x800376A8u, hle_fn_80036A70);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        BL(0x800376C4u, hle_fn_80036E20);
    } else {
        R(3) = R(31);
        BL(0x800376B8u, hle_fn_800369D0);
    }
}

/* 0x800376E0 (by use): calls fn_80021740 */
static void coinblk_376e0(GM_CTX) {
    hle_fn_80021740(ctx, base);
}

/* 0x800376F0 (by use): a leaf */
static void coinblk_376f0(GM_CTX) {

}

/* 0x80037700 (by use): calls fn_80036AB0, fn_80036E20, dBg_ctr_c::entry, fn_80021780; a 16-byte
 * frame */
static void coinblk_37700(GM_CTX) {
    I2_FN(0x80037700u);
    NV_R(31, R(3));
    BL(0x80037718u, hle_fn_80036AB0);
    R(3) = R(31);
    BL(0x80037720u, hle_fn_80036E20);
    R(0) = gm_u32(R(31) + 1808);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31) + 1332;
        BL(0x80037734u, hle_entry__9dBg_ctr_cFv);
    }
    R(3) = R(31);
    BL(0x8003773Cu, hle_fn_80021780);
}

/* 0x80037750 (daEnObjCoinBlock_c's static init: its StateIDs) (.ctors): calls dStateBase_c::__ct,
 * __register_global_object; a 320-byte frame */
static void coinblk_sinit(GM_CTX) {
    I2_FN(0x80037750u);
    NV_R(29, GM_HA(D_803056D8));
    NV_R(28, GM_HA(D_803537E0));
    NV_R(29, D_803056D8);
    R(3) = R(29) + 0;
    NV_R(27, gm_u32(R(29) + 0));
    R(6) = R(29) + 12;
    R(5) = R(29) + 24;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, D_803537E0);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 256;
    R(10) = gm_u32(R(29) + 12);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 24);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(1) + 256, R(27));
    gm_set_u32(R(1) + 260, R(12));
    gm_set_u32(R(1) + 264, R(11));
    gm_set_u32(R(1) + 268, R(10));
    gm_set_u32(R(1) + 272, R(9));
    gm_set_u32(R(1) + 276, R(8));
    gm_set_u32(R(1) + 280, R(7));
    gm_set_u32(R(1) + 284, R(6));
    gm_set_u32(R(1) + 288, R(0));
    BL(0x800377D4u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, GM_HA(VT_DSTATEBASE_C_8030590C));
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(R(1) + 280));
    NV_R(30, VT_DSTATEBASE_C_8030590C);
    R(12) = gm_u32(R(1) + 284);
    NV_R(31, GM_HA(FN_80037D20));
    R(11) = gm_u32(R(1) + 288);
    R(4) = FN_80037D20;
    R(10) = gm_u32(R(1) + 268);
    R(5) = R(28) + 0;
    R(9) = gm_u32(R(1) + 272);
    R(8) = gm_u32(R(1) + 276);
    R(7) = gm_u32(R(1) + 256);
    R(6) = gm_u32(R(1) + 260);
    R(0) = gm_u32(R(1) + 264);
    gm_set_u32(R(28) + 16, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8003783Cu, __register_global_object_802DC780);
    R(3) = R(29) + 36;
    R(6) = R(29) + 48;
    R(5) = R(29) + 60;
    NV_R(27, gm_u32(R(29) + 36));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 296;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 48);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 60);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(1) + 220, R(27));
    gm_set_u32(R(1) + 224, R(12));
    gm_set_u32(R(1) + 228, R(11));
    gm_set_u32(R(1) + 232, R(10));
    gm_set_u32(R(1) + 236, R(9));
    gm_set_u32(R(1) + 240, R(8));
    gm_set_u32(R(1) + 244, R(7));
    gm_set_u32(R(1) + 248, R(6));
    gm_set_u32(R(1) + 252, R(0));
    BL(0x8003789Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(R(1) + 244));
    R(12) = gm_u32(R(1) + 248);
    R(4) = R(31) + 32032;
    R(11) = gm_u32(R(1) + 252);
    R(5) = R(28) + 64;
    R(10) = gm_u32(R(1) + 232);
    R(9) = gm_u32(R(1) + 236);
    R(8) = gm_u32(R(1) + 240);
    R(7) = gm_u32(R(1) + 220);
    R(6) = gm_u32(R(1) + 224);
    R(0) = gm_u32(R(1) + 228);
    gm_set_u32(R(28) + 80, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x800378F8u, __register_global_object_802DC780);
    R(3) = R(29) + 72;
    R(6) = R(29) + 84;
    R(5) = R(29) + 96;
    NV_R(27, gm_u32(R(29) + 72));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 340;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 84);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 96);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(1) + 184, R(27));
    gm_set_u32(R(1) + 188, R(12));
    gm_set_u32(R(1) + 192, R(11));
    gm_set_u32(R(1) + 196, R(10));
    gm_set_u32(R(1) + 200, R(9));
    gm_set_u32(R(1) + 204, R(8));
    gm_set_u32(R(1) + 208, R(7));
    gm_set_u32(R(1) + 212, R(6));
    gm_set_u32(R(1) + 216, R(0));
    BL(0x80037958u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(R(1) + 208));
    R(12) = gm_u32(R(1) + 212);
    R(4) = R(31) + 32032;
    R(11) = gm_u32(R(1) + 216);
    R(5) = R(28) + 128;
    R(10) = gm_u32(R(1) + 196);
    R(9) = gm_u32(R(1) + 200);
    R(8) = gm_u32(R(1) + 204);
    R(7) = gm_u32(R(1) + 184);
    R(6) = gm_u32(R(1) + 188);
    R(0) = gm_u32(R(1) + 192);
    gm_set_u32(R(28) + 144, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x800379B4u, __register_global_object_802DC780);
    R(3) = R(29) + 108;
    R(6) = R(29) + 120;
    R(5) = R(29) + 132;
    NV_R(27, gm_u32(R(29) + 108));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 388;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 120);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 132);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(1) + 148, R(27));
    gm_set_u32(R(1) + 152, R(12));
    gm_set_u32(R(1) + 156, R(11));
    gm_set_u32(R(1) + 160, R(10));
    gm_set_u32(R(1) + 164, R(9));
    gm_set_u32(R(1) + 168, R(8));
    gm_set_u32(R(1) + 172, R(7));
    gm_set_u32(R(1) + 176, R(6));
    gm_set_u32(R(1) + 180, R(0));
    BL(0x80037A14u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(R(1) + 172));
    R(12) = gm_u32(R(1) + 176);
    R(4) = R(31) + 32032;
    R(11) = gm_u32(R(1) + 180);
    R(5) = R(28) + 192;
    R(10) = gm_u32(R(1) + 160);
    R(9) = gm_u32(R(1) + 164);
    R(8) = gm_u32(R(1) + 168);
    R(7) = gm_u32(R(1) + 148);
    R(6) = gm_u32(R(1) + 152);
    R(0) = gm_u32(R(1) + 156);
    gm_set_u32(R(28) + 208, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80037A70u, __register_global_object_802DC780);
    R(3) = R(29) + 144;
    R(6) = R(29) + 156;
    R(5) = R(29) + 168;
    NV_R(27, gm_u32(R(29) + 144));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 432;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 156);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 168);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(1) + 112, R(27));
    gm_set_u32(R(1) + 116, R(12));
    gm_set_u32(R(1) + 120, R(11));
    gm_set_u32(R(1) + 124, R(10));
    gm_set_u32(R(1) + 128, R(9));
    gm_set_u32(R(1) + 132, R(8));
    gm_set_u32(R(1) + 136, R(7));
    gm_set_u32(R(1) + 140, R(6));
    gm_set_u32(R(1) + 144, R(0));
    BL(0x80037AD0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(27, gm_u32(R(1) + 136));
    R(12) = gm_u32(R(1) + 140);
    R(4) = R(31) + 32032;
    R(11) = gm_u32(R(1) + 144);
    R(5) = R(28) + 256;
    R(10) = gm_u32(R(1) + 124);
    R(9) = gm_u32(R(1) + 128);
    R(8) = gm_u32(R(1) + 132);
    R(7) = gm_u32(R(1) + 112);
    R(6) = gm_u32(R(1) + 116);
    R(0) = gm_u32(R(1) + 120);
    gm_set_u32(R(28) + 272, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80037B2Cu, __register_global_object_802DC780);
    R(3) = R(29) + 180;
    R(6) = R(29) + 192;
    R(5) = R(29) + 204;
    NV_R(27, gm_u32(R(29) + 180));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 484;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(29) + 192);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 204);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(1) + 76, R(27));
    gm_set_u32(R(1) + 80, R(12));
    gm_set_u32(R(1) + 84, R(11));
    gm_set_u32(R(1) + 88, R(10));
    gm_set_u32(R(1) + 92, R(9));
    gm_set_u32(R(1) + 96, R(8));
    gm_set_u32(R(1) + 100, R(7));
    gm_set_u32(R(1) + 104, R(6));
    gm_set_u32(R(1) + 108, R(0));
    BL(0x80037B8Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(27, gm_u32(R(1) + 100));
    R(12) = gm_u32(R(1) + 104);
    R(4) = R(31) + 32032;
    R(11) = gm_u32(R(1) + 108);
    R(5) = R(28) + 320;
    R(10) = gm_u32(R(1) + 88);
    R(9) = gm_u32(R(1) + 92);
    R(8) = gm_u32(R(1) + 96);
    R(7) = gm_u32(R(1) + 76);
    R(6) = gm_u32(R(1) + 80);
    R(0) = gm_u32(R(1) + 84);
    gm_set_u32(R(28) + 336, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80037BE8u, __register_global_object_802DC780);
    R(3) = R(29) + 216;
    R(6) = R(29) + 228;
    R(5) = R(29) + 240;
    NV_R(27, gm_u32(R(29) + 216));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 524;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 400;
    R(10) = gm_u32(R(29) + 228);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 240);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(1) + 40, R(27));
    gm_set_u32(R(1) + 44, R(12));
    gm_set_u32(R(1) + 48, R(11));
    gm_set_u32(R(1) + 52, R(10));
    gm_set_u32(R(1) + 56, R(9));
    gm_set_u32(R(1) + 60, R(8));
    gm_set_u32(R(1) + 64, R(7));
    gm_set_u32(R(1) + 68, R(6));
    gm_set_u32(R(1) + 72, R(0));
    BL(0x80037C48u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 400;
    NV_R(29, gm_u32(R(1) + 64));
    R(12) = gm_u32(R(1) + 68);
    R(7) = R(27);
    R(11) = gm_u32(R(1) + 72);
    R(4) = R(31) + 32032;
    R(10) = gm_u32(R(1) + 52);
    R(5) = R(28) + 384;
    R(9) = gm_u32(R(1) + 56);
    R(8) = gm_u32(R(1) + 60);
    R(6) = gm_u32(R(1) + 44);
    R(0) = gm_u32(R(1) + 48);
    gm_set_u32(R(28) + 400, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80037CA4u, __register_global_object_802DC780);
    LFS(4, F_M8_B590);
    R(4) = R(28) + 448;
    LFS(3, F_8_B588);
    R(3) = R(28) + 476;
    LFS(2, F_M7_B59C);
    R(11) = R(1) + 320;
    LFS(1, F_16_B594);
    LFS(0, F_0_B598);
    STFS(R(28) + 448, 4);
    STFS(R(4) + 4, 3);
    STFS(R(4) + 8, 3);
    STFS(R(4) + 12, 2);
    STFS(R(28) + 476, 4);
    STFS(R(3) + 4, 1);
    STFS(R(3) + 8, 3);
    STFS(R(3) + 12, 0);
    STFS(R(1) + 32, 4);
    STFS(R(1) + 36, 3);
    STFS(R(1) + 24, 3);
    STFS(R(1) + 28, 2);
    STFS(R(1) + 16, 4);
    STFS(R(1) + 20, 1);
    STFS(R(1) + 8, 3);
    STFS(R(1) + 12, 0);
    BL(0x80037D08u, __restore_gpr_entry_802DCDC0);
}

/* ================================================================== daEnShell_c (NSMBW-Decomp's d_a_en_shell.cpp): the shell enemies' base */

/* 0x80037EA0 daEnShell_c: a StateID base getter (returns &mNoState__12dStateBase_c, 0x80377A04)
 * (its body): a leaf */
static void shell_stateBase_37ea0(GM_CTX) {
    R(3) = GM_HA(D_STATE_BASE_C_M_NO_STATE);
    R(3) = D_STATE_BASE_C_M_NO_STATE;
}

/* 0x80037EB0 daEnShell_c: a StateID base getter (returns &mNoState__12dStateBase_c, 0x80377A04)
 * (its body): a leaf */
static void shell_stateBase_37eb0(GM_CTX) {
    R(3) = GM_HA(D_STATE_BASE_C_M_NO_STATE);
    R(3) = D_STATE_BASE_C_M_NO_STATE;
}

/* 0x80037EC0 daEnShell_c: a StateID base getter (returns &mNoState__12dStateBase_c, 0x80377A04)
 * (its body): a leaf */
static void shell_stateBase_37ec0(GM_CTX) {
    R(3) = GM_HA(D_STATE_BASE_C_M_NO_STATE);
    R(3) = D_STATE_BASE_C_M_NO_STATE;
}

/* 0x80037ED0 daEnShell_c: a StateID base getter (returns &mNoState__12dStateBase_c, 0x80377A04)
 * (its body): a leaf */
static void shell_stateBase_37ed0(GM_CTX) {
    R(3) = GM_HA(D_STATE_BASE_C_M_NO_STATE);
    R(3) = D_STATE_BASE_C_M_NO_STATE;
}

/* 0x80037EE0 daEnShell_c: a StateID base getter (returns &mNoState__12dStateBase_c, 0x80377A04)
 * (its body): a leaf */
static void shell_stateBase_37ee0(GM_CTX) {
    R(3) = GM_HA(D_STATE_BASE_C_M_NO_STATE);
    R(3) = D_STATE_BASE_C_M_NO_STATE;
}

/* 0x80037EF0 daEnShell_c::daEnShell_c (NSMBW-Decomp's definition order (the constructor, before
 * DUMMY_UNUSED's inlined copy)): calls dEn_c::__ct, dHeapAllocator_c::__ct, m3d::mdl_c::__ct,
 * m3d::fanm_c::__ct, mAllocator_c::__ct, EGG::Effect::__ct, __nw__FUl; virtual calls; a 32-byte
 * frame */
static void shell_ctor(GM_CTX) {
    I2_FN(0x80037EF0u);
    NV_R(29, R(3));
    BL(0x80037F10u, hle___ct__5dEn_cFv);
    R(4) = GM_HA(VT_DEN_C);
    R(3) = R(29) + 1320;
    R(4) = VT_DEN_C;
    gm_set_u32(R(29) + 96, R(4));
    BL(0x80037F24u, hle___ct__16dHeapAllocator_cFv);
    NV_R(31, 0);
    gm_set_u32(R(29) + 1348, R(31));
    R(3) = R(29) + 1352;
    BL(0x80037F34u, hle___ct__Q23m3d5mdl_cFv);
    NV_R(30, R(29) + 1416);
    R(3) = R(30);
    BL(0x80037F40u, hle___ct__Q23m3d6fanm_cFv);
    R(3) = GM_HA(M3D_ANM_CHR_C_VT);
    R(4) = GM_HA(M3D_BANM_C_VT);
    R(3) = M3D_ANM_CHR_C_VT;
    gm_set_u32(R(30) + 0, R(3));
    R(4) = M3D_BANM_C_VT;
    gm_set_u32(R(29) + 1472, R(31));
    R(3) = R(29) + 1488;
    gm_set_u32(R(29) + 1476, R(4));
    gm_set_u32(R(29) + 1480, R(31));
    gm_set_u32(R(29) + 1484, R(31));
    BL(0x80037F6Cu, hle___ct__12mAllocator_cFv);
    R(3) = GM_HA(M3D_ANM_TEX_PAT_C_VT);
    NV_R(30, R(29) + 1616);
    R(3) = M3D_ANM_TEX_PAT_C_VT;
    gm_set_u32(R(29) + 1476, R(3));
    R(3) = R(30);
    gm_set_u32(R(29) + 1516, R(31));
    BL(0x80037F88u, hle___ct__Q23EGG6EffectFv);
    LFS(0, F_0_B5B0);
    R(3) = GM_HA(M_EF_LEVEL_EFFECT_C_VT);
    R(3) = M_EF_LEVEL_EFFECT_C_VT;
    gm_set_u32(R(30) + 0, R(3));
    R(3) = 4;
    gm_set_u32(R(30) + 276, R(31));
    gm_set_u32(R(30) + 280, R(31));
    gm_set_u8(R(30) + 284, R(31));
    gm_set_u8(R(30) + 285, R(31));
    gm_set_u32(R(30) + 288, R(31));
    gm_set_u32(R(30) + 292, R(31));
    gm_set_u32(R(29) + 1912, R(31));
    gm_set_u32(R(29) + 1968, R(31));
    gm_set_u32(R(29) + 1996, R(31));
    STFS(R(29) + 2000, 0);
    BL(0x80037FC8u, hle___nw__FUl);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = GM_HA(VT_80305C50);
        R(4) = VT_80305C50;
        gm_set_u32(R(3) + 0, R(4));
    }
    R(3) = gm_u32(R(29) + 1308);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 0);
        R(4) = 1;
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        ctx->lr = 0x80038000u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
    R(4) = 1;
    R(0) = 3;
    gm_set_u32(R(29) + 1308, R(30));
    R(3) = R(29);
    gm_set_u8(R(29) + 877, R(4));
    gm_set_u32(R(29) + 1276, R(0));
}

/* 0x80038040 (by use): calls __dl__FPv; a 16-byte frame */
static void shell_38040(GM_CTX) {
    I2_FN(0x80038040u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x80038068u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x80038080 daEnShell_c::~daEnShell_c (vtable slot 16 (daEnShell_c's, NSMBW-Decomp's order)):
 * calls daPyMng_c::getPlayer, fBase_c::search, fn_8012E510, mEf::levelEffect_c::cleanup,
 * EGG::Effect::__dt, m3d::anmTexPat_c::__dt, m3d::fanm_c::__dt, m3d::mdl_c::__dt,
 * dHeapAllocator_c::__dt, dEn_c::__dt, _Z17FreeFromGameHeap1Pv; a 32-byte frame */
static void shell_dtor_daEnShell_c(GM_CTX) {
    I2_FN(0x80038080u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = GM_HA(VT_DEN_C);
        NV_R(31, 0);
        R(4) = VT_DEN_C;
        gm_set_u32(R(3) + 96, R(4));
        for (;;) {
            R(3) = R(31);
            BL(0x800380C4u, hle_getPlayer__9daPyMng_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(30, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(3) + 10872);
                BL(0x800380D8u, hle_search__7fBase_cFUi);
                if (CMPU(R(3), R(28)) == 0) {
                    R(3) = R(30);
                    R(4) = R(28);
                    BL(0x800380ECu, hle_fn_8012E510);
                }
            }
            NV_R(31, R(31) + 1);
            if (CMPS(R(31), 4) < 0) {
                GM_LOOP();
            } else {
                break;
            }
        }
        { uint32_t a_ = R(28); R(31) = a_ + 0x650u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(4) = GM_HA(M_EF_LEVEL_EFFECT_C_VT);
            R(3) = R(31);
            R(4) = M_EF_LEVEL_EFFECT_C_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x80038114u, hle_cleanup__Q23mEf13levelEffect_cFv);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x80038128u, hle___dt__Q23EGG6EffectFv);
            }
        }
        R(3) = R(28) + 1476;
        R(4) = -1;
        BL(0x80038134u, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(28); R(3) = a_ + 0x588u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80038144u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(28) + 1352;
        R(4) = -1;
        BL(0x80038150u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(28) + 1320;
        R(4) = -1;
        BL(0x8003815Cu, hle___dt__16dHeapAllocator_cFv);
        if (CMPS(R(28), 0) != 0) {
            R(3) = R(28);
            R(4) = 0;
            BL(0x80038170u, hle___dt__5dEn_cFv);
        }
        if (CMPS(R(29), 0) > 0) {
            R(3) = R(28);
            BL(0x80038180u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(28);
}

/* 0x800381B0 daEnShell_c::createShell (NSMBW-Decomp's definition order): calls
 * dHeapAllocator_c::createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, nw4r::g3d::ResFile::GetResMdl,
 * m3d::mdl_c::setup, sub, nw4r::g3d::ResFile::GetResAnmChr, m3d::anmChr_c::setup,
 * nw4r::g3d::ResFile::GetResAnmTexPat, m3d::anmTexPat_c::setup, m3d::anmTexPat_c::bindEntry,
 * m3d::anmTexPat_c::setFrameForEntry, m3d::anmTexPat_c::setUpdateRateForEntry,
 * dHeapAllocator_c::adjustFrmHeap; virtual calls; a 80-byte frame */
static void shell_createShell(GM_CTX) {
    I2_FN(0x800381B0u);
    ctx->f[31].u = ctx->f[1].u;
    R(8) = GM_HA(M_HEAP_GAME_HEAPS);
    NV_R(29, R(5));
    R(5) = gm_u32(M_HEAP_GAME_HEAPS);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(31, R(6));
    NV_R(30, R(7));
    R(4) = -1;
    R(6) = 0;
    R(7) = 32;
    R(3) = R(3) + 1320;
    BL(0x80038200u, hle_createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl);
    R(3) = gm_u32(DVDCLASS);
    R(4) = R(28);
    R(5) = R(29);
    R(3) = R(3) + 4;
    BL(0x80038214u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(27) + 1348, R(3));
    R(4) = R(31);
    R(3) = R(27) + 1348;
    BL(0x80038224u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 24, R(3));
    NV_R(31, R(3));
    R(3) = R(27) + 1352;
    R(4) = R(1) + 24;
    R(5) = R(27) + 1320;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x80038248u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(27) + 1352;
    BL(0x80038250u, hle_sub_80064BD0);
    R(3) = gm_u16(R(27) + 8);
    R(3) = R(3) + 0x10000u;
    R(0) = R(3) - 54;
    R(0) = R(0) & 0xFFFFu;
    if (CMPU(R(0), 0x1u) <= 0) {
        R(4) = GM_HA(STR_80305940);
        R(3) = R(27) + 1348;
        R(4) = STR_80305940;
        BL(0x80038278u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(R(1) + 16, R(3));
        R(3) = R(27) + 1416;
        R(4) = R(1) + 20;
        R(5) = R(1) + 16;
        gm_set_u32(R(1) + 20, R(31));
        R(6) = R(27) + 1320;
        R(7) = 0;
        BL(0x80038298u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    }
    if (CMPS(R(30), 0) != 0) {
        R(4) = R(30);
        R(3) = R(27) + 1348;
        BL(0x800382ACu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(R(27) + 1472, R(3));
        R(4) = R(1) + 12;
        R(5) = R(1) + 8;
        R(6) = R(27) + 1320;
        gm_set_u32(R(1) + 8, R(3));
        R(3) = R(27) + 1476;
        R(7) = 0;
        R(8) = 1;
        gm_set_u32(R(1) + 12, R(31));
        BL(0x800382D4u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
        R(0) = gm_u32(R(27) + 1472);
        R(3) = R(27) + 1476;
        gm_set_u32(R(1) + 28, R(0));
        R(4) = R(27) + 1352;
        R(5) = R(1) + 28;
        R(6) = 0;
        R(7) = 1;
        BL(0x800382F4u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
        R(12) = gm_u32(R(27) + 1352);
        R(3) = R(27) + 1352;
        R(4) = R(27) + 1476;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        ctx->lr = 0x8003830Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        ctx->f[1].u = ctx->f[31].u;
        R(3) = R(27) + 1476;
        R(4) = 0;
        BL(0x8003831Cu, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
        LFS(1, F_0_B5B0);
        R(3) = R(27) + 1476;
        R(4) = 0;
        BL(0x8003832Cu, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    }
    R(3) = R(27) + 1320;
    BL(0x80038334u, hle_adjustFrmHeap__16dHeapAllocator_cFv);
    R(11) = R(1) + 64;
    BL(0x80038344u, __restore_gpr_entry_802DCDC0);
}

/* 0x80038360 daEnShell_c::calcShellMdl (NSMBW-Decomp's definition order): calls fn_80097A20,
 * fn_80064AF0, PSMTXTrans, mMtx::applyRotationY, PSMTXConcat, mMtx::applyRotationX,
 * mMtx::applyRotationZ, m3d::mdl_c::setDrawMatrix, m3d::mdl_c::setScale, m3d::mdl_c::calcWorld;
 * virtual calls; a 304-byte frame */
static void shell_calcShellMdl(GM_CTX) {
    I2_FN(0x80038360u);
    NV_R(31, R(3));
    LFS(0, R(3) + 180);
    LFS(1, R(3) + 176);
    LFS(2, R(3) + 172);
    STFS(R(1) + 64, 2);
    STFS(R(1) + 68, 1);
    STFS(R(1) + 72, 0);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 256);
    gm_set_u16(R(1) + 32, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
    gm_set_u16(R(1) + 34, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 260);
    gm_set_u16(R(1) + 36, R(0));
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ctx->lr = 0x800383C0u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(3) + 0);
    R(4) = GM_HA(D_80352DB4);
    R(4) = D_80352DB4;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x800383D8u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 1944);
        if (CMPS(R(0), 0) != 0) {
            LFS(0, F_3248);
            STFS(R(1) + 72, 0);
        }
    } else {
        R(4) = R(31);
        R(3) = R(1) + 52;
        R(5) = R(31) + 1932;
        BL(0x800383F8u, hle_fn_80097A20);
        LFS(1, R(1) + 56);
        LFS(0, R(1) + 60);
        LFS(2, R(1) + 52);
        STFS(R(1) + 68, 1);
        STFS(R(1) + 72, 0);
        STFS(R(1) + 64, 2);
        STFS(R(31) + 172, 2);
        LFS(0, R(1) + 68);
        STFS(R(31) + 176, 0);
    }
    R(3) = R(1) + 64;
    R(4) = R(1) + 32;
    R(5) = 1;
    BL(0x80038444u, hle_fn_80064AF0);
    R(0) = gm_u16(R(31) + 1984);
    LFS(31, F_0_B5B0);
    if (CMPU(R(0), 0x60u) < 0) {
        if (CMPS(R(0), 0) != 0) {
            LFS(0, R(31) + 236);
            cr_fcmp(ctx, 0, F(31), F(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(31) + 1988);
                if (CMPS(R(0), 0) != 0) {
                    LFS(31, F_16_B5B8);
                }
            }
        }
    }
    R(0) = gm_u8(R(31) + 1988);
    if (CMPS(R(0), 0) != 0) {
        R(4) = (uint32_t)(int16_t)gm_u16(R(1) + 34);
        if (CMPS(R(4), 0) < 0) {
            { uint32_t a_ = R(4); R(0) = 0xFFFF8000u - a_; ctx->xer_ca = 0xFFFF8000u >= a_; }
            gm_set_u16(R(1) + 34, R(0));
        } else {
            R(3) = 0x10000u;
            R(0) = R(3) - 32768;
            R(0) = R(0) - R(4);
            gm_set_u16(R(1) + 34, R(0));
        }
    }
    LFS(3, R(1) + 72);
    R(3) = R(31) + 124;
    LFS(2, R(1) + 68);
    LFS(1, R(1) + 64);
    BL(0x800384C0u, PSMTXTrans_801C0BD0);
    NV_R(30, GM_HA(D_8042C1A0));
    R(0) = gm_u8(R(31) + 840);
    NV_R(30, D_8042C1A0);
    R(3) = R(31) + 124;
    R(0) = gm_u8(R(30) + R(0));
    R(4) = R(1) + 28;
    R(0) = (uint32_t)(int8_t)R(0);
    R(0) = rotl32(R(0), 14) & 0xFFFFC000u;
    gm_set_u16(R(1) + 28, R(0));
    BL(0x800384E8u, hle_applyRotationY__4mMtxFPs);
    LFS(1, F_0_B5B0);
    R(3) = R(1) + 224;
    LFS(2, F_7);
    ctx->f[3].u = ctx->f[1].u;
    BL(0x800384FCu, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 124;
    R(4) = R(1) + 224;
    R(5) = R(3);
    BL(0x8003850Cu, PSMTXConcat_801C0540);
    R(0) = gm_u16(R(1) + 32);
    R(3) = R(31) + 124;
    gm_set_u16(R(1) + 24, R(0));
    R(4) = R(1) + 24;
    BL(0x80038520u, hle_applyRotationX__4mMtxFPs);
    LFS(1, F_0_B5B0);
    R(3) = R(1) + 176;
    LFS(2, F_M7_B5C0);
    ctx->f[3].u = ctx->f[1].u;
    BL(0x80038534u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 124;
    R(4) = R(1) + 176;
    R(5) = R(3);
    BL(0x80038544u, PSMTXConcat_801C0540);
    LFS(1, F_0_B5B0);
    ctx->f[2].u = ctx->f[31].u;
    R(3) = R(1) + 128;
    ctx->f[3].u = ctx->f[1].u;
    BL(0x80038558u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 124;
    R(4) = R(1) + 128;
    R(5) = R(3);
    BL(0x80038568u, PSMTXConcat_801C0540);
    R(0) = gm_u16(R(31) + 1978);
    R(3) = R(31) + 124;
    gm_set_u16(R(1) + 20, R(0));
    R(4) = R(1) + 20;
    BL(0x8003857Cu, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(R(31) + 1982);
    R(3) = R(31) + 124;
    gm_set_u16(R(1) + 16, R(0));
    R(4) = R(1) + 16;
    BL(0x80038590u, hle_applyRotationZ__4mMtxFPs);
    LFS(1, F_0_B5B0);
    ctx->f[2].u = ctx->f[31].u ^ 0x8000000000000000ull;
    R(3) = R(1) + 80;
    ctx->f[3].u = ctx->f[1].u;
    BL(0x800385A4u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 124;
    R(4) = R(1) + 80;
    R(5) = R(3);
    BL(0x800385B4u, PSMTXConcat_801C0540);
    R(0) = gm_u8(R(31) + 840);
    R(3) = R(31) + 124;
    R(4) = R(1) + 12;
    R(0) = R(0) ^ 0x1u;
    R(0) = gm_u8(R(30) + R(0));
    R(0) = (uint32_t)(int8_t)R(0);
    R(0) = rotl32(R(0), 14) & 0xFFFFC000u;
    gm_set_u16(R(1) + 12, R(0));
    BL(0x800385D8u, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(R(1) + 34);
    R(3) = R(31) + 124;
    gm_set_u16(R(1) + 8, R(0));
    R(4) = R(1) + 8;
    BL(0x800385ECu, hle_applyRotationY__4mMtxFPs);
    R(3) = R(31) + 1352;
    R(4) = R(31) + 124;
    BL(0x800385F8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(2, R(31) + 1132);
    R(3) = R(31) + 1352;
    LFS(1, R(31) + 1128);
    R(4) = R(1) + 40;
    LFS(0, R(31) + 1124);
    STFS(R(1) + 40, 0);
    STFS(R(1) + 44, 1);
    STFS(R(1) + 48, 2);
    BL(0x8003861Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1352;
    R(4) = 0;
    BL(0x80038628u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 756);
    ctx->ctr = R(12);
    ctx->lr = 0x8003863Cu; ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x80038660 daEnShell_c::calcShellEffectPos (vtable slot 187 (daEnShell_c's, NSMBW-Decomp's
 * order)): a leaf */
static void shell_calcShellEffectPos(GM_CTX) {

}

/* 0x80038670 daEnShell_c::postExecute (vtable slot 8 (daEnShell_c's, NSMBW-Decomp's order)): calls
 * daEnShell_c::hasamiCheck, daEnShell_c::setDeathInfo_Hasami, Actor_GetVec3WithValuesAdded,
 * DoStuffAndMarkDead, dBc_c::isFoot, fBase_c::search, dEn_c::afterExecute; virtual calls; a 48-byte
 * frame */
static void shell_postExecute(GM_CTX) {
    I2_FN(0x80038670u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        ctx->lr = 0x800386A4u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(3) + 0);
        R(4) = GM_HA(D_80358004);
        R(4) = D_80358004;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        ctx->lr = 0x800386BCu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) |R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(30) + 912);
            if (CMPS(R(0), 0) == 0) {
                R(3) = R(30);
                BL(0x800386E0u, hle_fn_8003AC00);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = R(30);
                    BL(0x800386F0u, hle_fn_8003ACD0);
                }
            }
            LFS(0, R(30) + 180);
            LFS(1, R(30) + 176);
            LFS(2, R(30) + 172);
            STFS(R(1) + 20, 2);
            STFS(R(1) + 24, 1);
            STFS(R(1) + 28, 0);
            R(0) = gm_u32(R(30) + 1916);
            if (CMPS(R(0), 0) == 0) {
                R(4) = R(30);
                R(3) = R(1) + 8;
                BL(0x80038720u, hle_Actor_GetVec3WithValuesAdded);
                LFS(2, R(1) + 8);
                LFS(1, R(1) + 12);
                LFS(0, R(1) + 16);
                STFS(R(1) + 20, 2);
                STFS(R(1) + 24, 1);
                STFS(R(1) + 28, 0);
            }
            LFS(1, F_1_B5C4);
            R(3) = R(30);
            R(4) = R(1) + 20;
            BL(0x80038748u, hle_DoStuffAndMarkDead);
            R(0) = gm_u32(R(30) + 1944);
            if (CMPS(R(0), 0) != 0) {
                R(3) = R(30) + 492;
                BL(0x8003875Cu, hle_isFoot__5dBc_cFv);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = 0;
                    gm_set_u32(R(30) + 1944, R(0));
                }
            }
        }
        R(0) = gm_u32(R(30) + 1972);
        if (CMPS(R(0), 0) > 0) {
            { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            gm_set_u32(R(30) + 1972, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(30) + 1968);
                BL(0x8003878Cu, hle_search__7fBase_cFUi);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = 0;
                    gm_set_u32(R(3) + 336, R(0));
                }
                R(0) = 0;
                gm_set_u32(R(30) + 1968, R(0));
            }
        }
    }
    R(3) = R(30);
    R(4) = R(31);
    BL(0x800387B0u, hle_afterExecute__5dEn_cFi);
}

/* 0x800387D0 daEnShell_c::drawShell (NSMBW-Decomp's definition order): virtual calls; a 16-byte
 * frame */
static void shell_drawShell(GM_CTX) {
    I2_FN(0x800387D0u);
    { uint32_t ea_ = R(3) + 1352; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x800387ECu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = 1;
}

/* 0x80038800 daEnShell_c::EtcDamageCheck (vtable slot 58 (daEnShell_c's, NSMBW-Decomp's order)):
 * calls dEn_c::stageActorCollision */
static void shell_EtcDamageCheck(GM_CTX) {
    R(6) = gm_u32(R(5) + 4);
    R(7) = gm_u32(R(3) + 1968);
    R(0) = gm_u32(R(6) + 0);
    if (CMPS(R(7), R(0)) != 0) {
        hle_stageActorCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics(ctx, base);
    } else {
        R(3) = 0;
    }
}

/* 0x80038830 daEnShell_c::Normal_VsEnHitCheck (vtable slot 59 (daEnShell_c's, NSMBW-Decomp's
 * order)): virtual calls; a 32-byte frame */
static void shell_Normal_VsEnHitCheck(GM_CTX) {
    I2_FN(0x80038830u);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(12) = gm_u32(R(3) + 916);
    NV_R(31, gm_u32(R(5) + 4));
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    ctx->lr = 0x80038870u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(3) + 0);
    R(4) = GM_HA(D_80352DB4);
    R(4) = D_80352DB4;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x80038888u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + 52);
        R(0) = R(0) & 0x200u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u16(R(31) + 8);
            if (CMPU(R(0), 0xDDu) != 0) {
                R(12) = gm_u32(R(28) + 96);
                R(3) = R(28);
                R(4) = R(29);
                R(5) = R(30);
                R(12) = gm_u32(R(12) + 300);
                ctx->ctr = R(12);
                ctx->lr = 0x800388CCu; ppc_call_indirect(ctx, base, ctx->ctr);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = gm_u8(R(30) + 161);
                    R(0) = R(0) | 0x2u;
                    gm_set_u8(R(30) + 161, R(0));
                    return;
                }
            }
        }
    }
    R(12) = gm_u32(R(28) + 916);
    R(3) = R(28) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ctx->lr = 0x800388F8u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(3) + 0);
    R(4) = GM_HA(D_80353A64);
    R(4) = D_80353A64;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x80038910u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(30) + 56);
        R(0) = R(0) & 0x100u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(28) + 96);
            R(3) = R(28);
            R(4) = R(29);
            R(5) = R(30);
            R(12) = gm_u32(R(12) + 300);
            ctx->ctr = R(12);
            ctx->lr = 0x80038948u; ppc_call_indirect(ctx, base, ctx->ctr);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u8(R(29) + 161);
                R(0) = R(0) | 0x2u;
                gm_set_u8(R(29) + 161, R(0));
                return;
            }
        }
    }
    do {
        R(0) = gm_u8(R(28) + 840);
        LFS(1, R(28) + 420);
        if (CMPU(R(0), 0x1u) == 0) {
            LFS(0, F_0_B5B0);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                break;
            }
        }
        if (CMPS(R(0), 0) != 0) {
            return;
        } else {
            LFS(0, F_0_B5B0);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 0)) {
                return;
            }
        }
    } while (0);
    R(12) = gm_u32(R(28) + 96);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 720);
    ctx->ctr = R(12);
    ctx->lr = 0x800389A4u; ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800389D0 daEnShell_c::setEnemyTurn (vtable slot 178 (daEnShell_c's, NSMBW-Decomp's order)): a
 * leaf */
static void shell_setEnemyTurn(GM_CTX) {

}

/* 0x800389E0 daEnShell_c::Normal_VsPlHitCheck (vtable slot 60 (daEnShell_c's, NSMBW-Decomp's
 * order)): calls fBase_c::search, daPlBase_c::testFlag, fn_80096330, dEnCombo_c::calcPlFumiCnt,
 * dScoreMng_c::ScoreSet, daEnShell_c::setKickSlide,
 * usedForDeterminingStatePress_or_playerCollision, daEnShell_c::setDeathInfo_CarryBgIn,
 * dEn_c::playerCollision, dEn_c::killByDieFall, daEnShell_c::isSlideTowards; virtual calls; a
 * 48-byte frame */
static void shell_Normal_VsPlHitCheck(GM_CTX) {
    I2_FN(0x800389E0u);
    NV_R(30, gm_u32(R(5) + 4));
    NV_R(27, R(3));
    NV_R(31, GM_HA(D_803539D8));
    NV_R(28, R(4));
    R(3) = gm_u32(R(30) + 10872);
    NV_R(29, R(5));
    NV_R(31, D_803539D8);
    BL(0x80038A14u, hle_search__7fBase_cFUi);
    if (CMPU(R(3), R(27)) != 0) {
        R(3) = R(30);
        R(4) = 43;
        BL(0x80038A28u, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(27) + 916);
            R(3) = R(27) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            ctx->lr = 0x80038A44u; ppc_call_indirect(ctx, base, ctx->ctr);
            R(12) = gm_u32(R(3) + 0);
            R(4) = R(31) + 12;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            ctx->lr = 0x80038A58u; ppc_call_indirect(ctx, base, ctx->ctr);
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) |R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(27);
                R(4) = R(30);
                BL(0x80038A74u, hle_fn_80096330);
                if (CMPS(R(3), 0) == 0) {
                    R(12) = gm_u32(R(30) + 96);
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 224);
                    ctx->ctr = R(12);
                    ctx->lr = 0x80038AD0u; ppc_call_indirect(ctx, base, ctx->ctr);
                    if (CMPS(R(3), 0) == 0) {
                        R(3) = R(30);
                        BL(0x80038AE0u, hle_calcPlFumiCnt__10dEnCombo_cFP8dActor_c);
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
                        NV_R(29, R(3));
                        if (CR_BIT(ctx, 0)) {
                            NV_R(29, 1);
                        }
                        R(12) = gm_u32(R(30) + 96);
                        R(3) = R(30);
                        NV_R(26, gm_u32(D_SCORE_MNG_C_M_INSTANCE));
                        R(12) = gm_u32(R(12) + 108);
                        ctx->ctr = R(12);
                        ctx->lr = 0x80038B08u; ppc_call_indirect(ctx, base, ctx->ctr);
                        R(0) = gm_u8(R(3) + 0);
                        R(3) = R(26);
                        LFS(1, F_0_CC88);
                        R(4) = R(27);
                        LFS(2, F_24);
                        R(5) = R(29);
                        R(6) = (uint32_t)(int8_t)R(0);
                        BL(0x80038B28u, hle_ScoreSet__11dScoreMng_cFP8dActor_cUliff);
                    }
                    R(3) = gm_u32(R(30) + 10872);
                    BL(0x80038B30u, hle_search__7fBase_cFUi);
                    if (CMPS(R(3), 0) != 0) {
                        R(0) = gm_u8(R(3) + 908);
                        if (CMPU(R(0), 0x1u) != 0) {
                            gm_set_u32(R(3) + 336, R(27));
                            R(0) = 12;
                            R(3) = gm_u32(R(3) + 0);
                            gm_set_u32(R(27) + 1968, R(3));
                            gm_set_u32(R(27) + 1972, R(0));
                        } else {
                            R(12) = gm_u32(R(3) + 96);
                            NV_R(26, 10);
                            R(12) = gm_u32(R(12) + 108);
                            ctx->ctr = R(12);
                            ctx->lr = 0x80038B58u; ppc_call_indirect(ctx, base, ctx->ctr);
                            R(0) = gm_u8(R(3) + 0);
                            R(0) = (uint32_t)(int8_t)R(0);
                            R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                            R(3) = R(27) + R(0);
                            gm_set_u16(R(3) + 1284, R(26));
                        }
                    }
                    R(0) = gm_u8(R(27) + 1117);
                    if (CMPS(R(0), 0) != 0) {
                        R(12) = gm_u32(R(30) + 96);
                        R(3) = R(30);
                        NV_R(26, 16);
                        R(12) = gm_u32(R(12) + 108);
                        ctx->ctr = R(12);
                        ctx->lr = 0x80038BA8u; ppc_call_indirect(ctx, base, ctx->ctr);
                        R(0) = gm_u8(R(3) + 0);
                        R(0) = (uint32_t)(int8_t)R(0);
                        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                        R(3) = R(27) + R(0);
                        gm_set_u16(R(3) + 1284, R(26));
                    }
                    R(3) = R(27);
                    R(4) = R(28);
                    R(5) = R(30);
                    BL(0x80038BCCu, hle_fn_800396A0);
                    R(12) = gm_u32(R(27) + 96);
                    R(3) = R(27);
                    R(4) = R(31) + 140;
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    ctx->lr = 0x80038BE4u; ppc_call_indirect(ctx, base, ctx->ctr);
                    R(11) = R(1) + 48;
                    return;
                } else {
                    R(0) = gm_u8(R(27) + 909);
                    R(3) = R(27);
                    LFS(2, F_0_B5B0);
                    R(4) = R(31) + 76;
                    LFS(1, F_M5);
                    R(0) = (uint32_t)(int8_t)R(0);
                    LFS(0, F_6_B5CC);
                    gm_set_u32(R(27) + 1992, R(0));
                    STFS(R(27) + 1932, 2);
                    STFS(R(27) + 1936, 1);
                    STFS(R(27) + 1940, 0);
                    R(12) = gm_u32(R(27) + 96);
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    ctx->lr = 0x80038AB8u; ppc_call_indirect(ctx, base, ctx->ctr);
                    R(11) = R(1) + 48;
                    return;
                }
            }
        }
        R(12) = gm_u32(R(27) + 96);
        R(3) = R(27);
        R(12) = gm_u32(R(12) + 732);
        ctx->ctr = R(12);
        ctx->lr = 0x80038BFCu; ppc_call_indirect(ctx, base, ctx->ctr);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(26, R(3));
        R(6) = 0;
        if (!CR_BIT(ctx, 2)) {
            R(6) = 2;
        }
        R(3) = R(27);
        R(4) = R(28);
        R(5) = R(29);
        BL(0x80038C20u, hle_usedForDeterminingStatePress_or_playerCollision);
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(27) + 916);
            R(3) = R(27) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            ctx->lr = 0x80038D60u; ppc_call_indirect(ctx, base, ctx->ctr);
            R(12) = gm_u32(R(3) + 0);
            R(4) = R(31) + 12;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            ctx->lr = 0x80038D74u; ppc_call_indirect(ctx, base, ctx->ctr);
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) |R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(27) + 916);
                R(3) = R(27) + 916;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                ctx->lr = 0x80038E8Cu; ppc_call_indirect(ctx, base, ctx->ctr);
                R(12) = gm_u32(R(3) + 0);
                R(4) = GM_HA(D_80352DB4);
                R(4) = D_80352DB4;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                ctx->lr = 0x80038EA4u; ppc_call_indirect(ctx, base, ctx->ctr);
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) |R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(30) + 96);
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 1008);
                    ctx->ctr = R(12);
                    ctx->lr = 0x80038EC8u; ppc_call_indirect(ctx, base, ctx->ctr);
                    if (CMPS(R(3), 0) == 0) {
                        R(12) = gm_u32(R(27) + 916);
                        R(3) = R(27) + 916;
                        R(12) = gm_u32(R(12) + 40);
                        ctx->ctr = R(12);
                        ctx->lr = 0x80038EE4u; ppc_call_indirect(ctx, base, ctx->ctr);
                        R(12) = gm_u32(R(3) + 0);
                        R(4) = R(31) + 140;
                        R(12) = gm_u32(R(12) + 20);
                        ctx->ctr = R(12);
                        ctx->lr = 0x80038EF8u; ppc_call_indirect(ctx, base, ctx->ctr);
                        R(0) = (uint32_t)-(int32_t)R(3);
                        R(0) = R(0) |R(3);
                        R(0) = rotl32(R(0), 1) & 0x1u;
                        CR0(ctx, R(0));
                        if (!CR_BIT(ctx, 2)) {
                            R(3) = R(27);
                            R(4) = R(30);
                            BL(0x80038F14u, hle_fn_800397B0);
                            if (CMPS(R(3), 0) != 0) {
                                R(0) = gm_u32(R(27) + 1996);
                                if (CMPS(R(0), 0) != 0) {
                                    R(11) = R(1) + 48;
                                    return;
                                } else {
                                    R(3) = R(27);
                                    R(4) = R(28);
                                    R(5) = R(30);
                                    BL(0x80038F38u, hle_fn_800396A0);
                                    R(0) = gm_u8(R(27) + 1117);
                                    if (CMPS(R(0), 0) == 0) {
                                        R(11) = R(1) + 48;
                                        return;
                                    } else {
                                        R(4) = gm_u8(R(27) + 909);
                                        R(3) = GM_HA(D_8042C1A0);
                                        R(0) = 0x43300000u;
                                        R(5) = 24;
                                        R(4) = (uint32_t)(int8_t)R(4);
                                        gm_set_u32(R(1) + 8, R(0));
                                        R(4) = rotl32(R(4), 1) & 0xFFFFFFFEu;
                                        R(3) = D_8042C1A0;
                                        R(4) = R(27) + R(4);
                                        LFS(1, F_0_1_B5D0);
                                        gm_set_u16(R(4) + 1284, R(5));
                                        { uint32_t ea_ = D_I2F_SIGNED_B5D8; ctx->f[2].u = ld64(base, ea_); }
                                        R(0) = gm_u8(R(27) + 840);
                                        STFS(R(27) + 284, 1);
                                        R(0) = gm_u8(R(3) + R(0));
                                        LFS(0, F_7);
                                        R(0) = (uint32_t)(int8_t)R(0);
                                        R(0) = R(0) ^ 0x80000000u;
                                        gm_set_u32(R(1) + 12, R(0));
                                        { uint32_t ea_ = (R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
                                        FS(1, F(1) - F(2));
                                        FS(0, F(0) * F(1));
                                        STFS(R(27) + 232, 0);
                                        R(11) = R(1) + 48;
                                        return;
                                    }
                                }
                            }
                        }
                        R(3) = R(27);
                        R(4) = R(28);
                        R(5) = R(29);
                        BL(0x80038FB4u, hle_playerCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics);
                    }
                }
            } else {
                R(12) = gm_u32(R(30) + 96);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 224);
                ctx->ctr = R(12);
                ctx->lr = 0x80038D98u; ppc_call_indirect(ctx, base, ctx->ctr);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = R(30);
                    BL(0x80038DA8u, hle_calcPlFumiCnt__10dEnCombo_cFP8dActor_c);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
                    NV_R(29, R(3));
                    if (CR_BIT(ctx, 0)) {
                        NV_R(29, 1);
                    }
                    R(12) = gm_u32(R(30) + 96);
                    R(3) = R(30);
                    NV_R(26, gm_u32(D_SCORE_MNG_C_M_INSTANCE));
                    R(12) = gm_u32(R(12) + 108);
                    ctx->ctr = R(12);
                    ctx->lr = 0x80038DD0u; ppc_call_indirect(ctx, base, ctx->ctr);
                    R(0) = gm_u8(R(3) + 0);
                    R(3) = R(26);
                    LFS(1, F_0_CC88);
                    R(4) = R(27);
                    LFS(2, F_24);
                    R(5) = R(29);
                    R(6) = (uint32_t)(int8_t)R(0);
                    BL(0x80038DF0u, hle_ScoreSet__11dScoreMng_cFP8dActor_cUliff);
                }
                R(3) = gm_u32(R(30) + 10872);
                BL(0x80038DF8u, hle_search__7fBase_cFUi);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = gm_u8(R(3) + 908);
                    if (CMPU(R(0), 0x1u) != 0) {
                        gm_set_u32(R(3) + 336, R(27));
                        R(0) = 12;
                        R(3) = gm_u32(R(3) + 0);
                        gm_set_u32(R(27) + 1968, R(3));
                        gm_set_u32(R(27) + 1972, R(0));
                    } else {
                        R(12) = gm_u32(R(3) + 96);
                        NV_R(29, 10);
                        R(12) = gm_u32(R(12) + 108);
                        ctx->ctr = R(12);
                        ctx->lr = 0x80038E20u; ppc_call_indirect(ctx, base, ctx->ctr);
                        R(0) = gm_u8(R(3) + 0);
                        R(0) = (uint32_t)(int8_t)R(0);
                        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                        R(3) = R(27) + R(0);
                        gm_set_u16(R(3) + 1284, R(29));
                    }
                }
                R(3) = R(27);
                R(4) = R(28);
                R(5) = R(30);
                BL(0x80038E5Cu, hle_fn_800396A0);
                R(12) = gm_u32(R(27) + 96);
                R(3) = R(27);
                R(4) = R(31) + 140;
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                ctx->lr = 0x80038E74u; ppc_call_indirect(ctx, base, ctx->ctr);
            }
        } else {
            if (CMPS(R(3), 1) != 0) {
                if (CMPS(R(3), 3) != 0) {
                    if (CMPS(R(3), 2) == 0) {
                        if (CMPS(R(26), 0) != 0) {
                            R(3) = R(27);
                            R(4) = R(28);
                            R(5) = R(29);
                            BL(0x80038D48u, hle_playerCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics);
                        }
                    }
                } else {
                    if (CMPS(R(26), 0) == 0) {
                        R(3) = R(27);
                        R(4) = R(30);
                        R(5) = 1;
                        BL(0x80038D24u, hle_killByDieFall__5dEn_cFP13dStageActor_c);
                    } else {
                        R(3) = R(27);
                        R(4) = R(28);
                        R(5) = R(29);
                        BL(0x80038D10u, hle_playerCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics);
                    }
                }
            } else {
                LFS(0, F_0_B5B0);
                R(3) = R(27) + 916;
                STFS(R(27) + 236, 0);
                R(12) = gm_u32(R(27) + 916);
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                ctx->lr = 0x80038C4Cu; ppc_call_indirect(ctx, base, ctx->ctr);
                R(12) = gm_u32(R(3) + 0);
                R(4) = GM_HA(D_80352DB4);
                R(4) = D_80352DB4;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                ctx->lr = 0x80038C64u; ppc_call_indirect(ctx, base, ctx->ctr);
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) |R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(27) + 96);
                    R(3) = R(27);
                    R(4) = R(30);
                    R(12) = gm_u32(R(12) + 724);
                    ctx->ctr = R(12);
                    ctx->lr = 0x80038C9Cu; ppc_call_indirect(ctx, base, ctx->ctr);
                    if (CMPS(R(3), 0) == 0) {
                        R(0) = gm_u32(R(27) + 1996);
                        LFS(0, F_0_B5B0);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        STFS(R(27) + 232, 0);
                        STFS(R(27) + 236, 0);
                        STFS(R(27) + 240, 0);
                        STFS(R(27) + 1088, 0);
                        STFS(R(27) + 1092, 0);
                        STFS(R(27) + 1096, 0);
                        if (!CR_BIT(ctx, 2)) {
                            LFS(0, R(27) + 2004);
                            STFS(R(27) + 172, 0);
                        }
                        R(12) = gm_u32(R(27) + 96);
                        R(3) = R(27);
                        R(4) = R(31) + 12;
                        R(12) = gm_u32(R(12) + 212);
                        ctx->ctr = R(12);
                        ctx->lr = 0x80038CECu; ppc_call_indirect(ctx, base, ctx->ctr);
                    }
                } else {
                    R(3) = R(27);
                    R(4) = R(30);
                    BL(0x80038C80u, hle_fn_8003A490);
                }
            }
        }
    }
    R(11) = R(1) + 48;
}

/* 0x80038FD0 (by use): a leaf */
static void shell_38fd0(GM_CTX) {
    R(3) = gm_u32(R(3) + 5336);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80038FF0 daEnShell_c::isFumiInvalid (vtable slot 181 (daEnShell_c's, NSMBW-Decomp's order)): a
 * leaf */
static void shell_isFumiInvalid(GM_CTX) {
    R(3) = 0;
}

/* 0x80039000 daEnShell_c::specialFumiProc (vtable slot 179 (daEnShell_c's, NSMBW-Decomp's order)):
 * a leaf */
static void shell_specialFumiProc(GM_CTX) {
    R(3) = 0;
}

/* 0x80039010 daEnShell_c::Normal_VsYoshiHitCheck (vtable slot 61 (daEnShell_c's, NSMBW-Decomp's
 * order)): calls usedForDeterminingStatePress_or_playerCollision,
 * daEnShell_c::setDeathInfo_CarryBgIn, fn_800A0FB0, dEnCombo_c::calcPlFumiCnt,
 * dScoreMng_c::ScoreSet, daEnShell_c::setKickSlide, daEnShell_c::isSlideTowards,
 * dEn_c::yoshiCollision; virtual calls; a 32-byte frame */
static void shell_Normal_VsYoshiHitCheck(GM_CTX) {
    I2_FN(0x80039010u);
    R(12) = gm_u32(R(3) + 96);
    NV_R(29, R(3));
    NV_R(30, R(4));
    NV_R(27, R(5));
    R(12) = gm_u32(R(12) + 732);
    NV_R(31, gm_u32(R(5) + 4));
    ctx->ctr = R(12);
    ctx->lr = 0x80039044u; ppc_call_indirect(ctx, base, ctx->ctr);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(6) = 0;
    if (!CR_BIT(ctx, 2)) {
        R(6) = 1;
    }
    R(3) = R(29);
    R(4) = R(30);
    R(5) = R(27);
    BL(0x80039064u, hle_usedForDeterminingStatePress_or_playerCollision);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        ctx->lr = 0x8003910Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(3) + 0);
        R(4) = GM_HA(D_803539E4);
        R(4) = D_803539E4;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        ctx->lr = 0x80039124u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) |R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(29) + 1912);
            if (CMPS(R(0), 0) == 0) {
                R(12) = gm_u32(R(29) + 916);
                R(3) = R(29) + 916;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                ctx->lr = 0x800391D4u; ppc_call_indirect(ctx, base, ctx->ctr);
                R(12) = gm_u32(R(3) + 0);
                R(4) = GM_HA(D_80352DB4);
                R(4) = D_80352DB4;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                ctx->lr = 0x800391ECu; ppc_call_indirect(ctx, base, ctx->ctr);
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) |R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(11) = R(1) + 32;
                    return;
                } else {
                    R(12) = gm_u32(R(31) + 96);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 1008);
                    ctx->ctr = R(12);
                    ctx->lr = 0x80039210u; ppc_call_indirect(ctx, base, ctx->ctr);
                    if (CMPS(R(3), 0) != 0) {
                        R(11) = R(1) + 32;
                        return;
                    } else {
                        R(12) = gm_u32(R(29) + 916);
                        R(3) = R(29) + 916;
                        R(12) = gm_u32(R(12) + 40);
                        ctx->ctr = R(12);
                        ctx->lr = 0x8003922Cu; ppc_call_indirect(ctx, base, ctx->ctr);
                        R(12) = gm_u32(R(3) + 0);
                        R(4) = GM_HA(D_80353A64);
                        R(4) = D_80353A64;
                        R(12) = gm_u32(R(12) + 20);
                        ctx->ctr = R(12);
                        ctx->lr = 0x80039244u; ppc_call_indirect(ctx, base, ctx->ctr);
                        R(0) = (uint32_t)-(int32_t)R(3);
                        R(0) = R(0) |R(3);
                        R(0) = rotl32(R(0), 1) & 0x1u;
                        CR0(ctx, R(0));
                        if (!CR_BIT(ctx, 2)) {
                            R(3) = R(29);
                            R(4) = R(31);
                            BL(0x80039260u, hle_fn_800397B0);
                            if (CMPS(R(3), 0) != 0) {
                                R(0) = gm_u32(R(29) + 1996);
                                if (CMPS(R(0), 0) != 0) {
                                    R(11) = R(1) + 32;
                                    return;
                                } else {
                                    R(3) = R(29);
                                    R(4) = R(30);
                                    R(5) = R(31);
                                    BL(0x80039284u, hle_fn_800396A0);
                                    R(11) = R(1) + 32;
                                    return;
                                }
                            }
                        }
                        R(3) = R(29);
                        R(4) = R(30);
                        R(5) = R(27);
                        BL(0x80039298u, hle_yoshiCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics);
                        R(11) = R(1) + 32;
                        return;
                    }
                }
            }
        }
        R(3) = R(31);
        BL(0x80039148u, hle_calcPlFumiCnt__10dEnCombo_cFP8dActor_c);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
        NV_R(27, R(3));
        if (CR_BIT(ctx, 0)) {
            NV_R(27, 1);
        }
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        NV_R(28, gm_u32(D_SCORE_MNG_C_M_INSTANCE));
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        ctx->lr = 0x80039170u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(0) = gm_u8(R(3) + 0);
        R(3) = R(28);
        LFS(1, F_0_CC88);
        R(4) = R(29);
        LFS(2, F_24);
        R(5) = R(27);
        R(6) = (uint32_t)(int8_t)R(0);
        BL(0x80039190u, hle_ScoreSet__11dScoreMng_cFP8dActor_cUliff);
        R(3) = R(29);
        R(4) = R(30);
        R(5) = R(31);
        BL(0x800391A0u, hle_fn_800396A0);
        R(12) = gm_u32(R(29) + 96);
        R(4) = GM_HA(D_80353A64);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_80353A64;
        ctx->ctr = R(12);
        ctx->lr = 0x800391BCu; ppc_call_indirect(ctx, base, ctx->ctr);
    } else {
        if (CMPS(R(3), 1) == 0) {
            LFS(0, F_0_B5B0);
            R(3) = R(29) + 916;
            STFS(R(29) + 236, 0);
            R(12) = gm_u32(R(29) + 916);
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            ctx->lr = 0x80039090u; ppc_call_indirect(ctx, base, ctx->ctr);
            R(12) = gm_u32(R(3) + 0);
            R(4) = GM_HA(D_80352DB4);
            R(4) = D_80352DB4;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            ctx->lr = 0x800390A8u; ppc_call_indirect(ctx, base, ctx->ctr);
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) |R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(29) + 96);
                R(3) = R(29);
                R(4) = R(31);
                R(12) = gm_u32(R(12) + 728);
                ctx->ctr = R(12);
                ctx->lr = 0x800390E0u; ppc_call_indirect(ctx, base, ctx->ctr);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = R(29);
                    R(4) = R(31);
                    BL(0x800390F4u, hle_fn_800A0FB0);
                }
            } else {
                R(3) = R(29);
                R(4) = R(31);
                BL(0x800390C4u, hle_fn_8003A490);
            }
        }
    }
    R(11) = R(1) + 32;
}

/* 0x800392B0 daEnShell_c::specialFumiProc_Yoshi (vtable slot 180 (daEnShell_c's, NSMBW-Decomp's
 * order)): virtual calls */
static void shell_specialFumiProc_Yoshi(GM_CTX) {
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 724);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800392C0 daEnShell_c::checkComboClap (vtable slot 144 (daEnShell_c's, NSMBW-Decomp's order)):
 * calls dEn_c::_vf248 */
static void shell_checkComboClap(GM_CTX) {
    R(0) = gm_u32(R(3) + 1996);
    if (CMPS(R(0), 0) == 0) {
        hle__vf248__5dEn_cFi(ctx, base);
    } else {
        { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(3) = (uint32_t)(v_ >> 31); }
        R(0) = 8;
        { uint64_t t_ = (uint64_t)(uint32_t)(~R(0)) + (uint32_t)(R(4)) + 1; R(0) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
        R(0) = 0;
        { uint64_t t_ = (uint64_t)(uint32_t)(R(3)) + (uint32_t)(R(0)) + ctx->xer_ca; R(3) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
    }
}

/* 0x800392F0 daEnShell_c::FumiJumpSet (vtable slot 145 (daEnShell_c's, NSMBW-Decomp's order)):
 * virtual calls; a 16-byte frame */
static void shell_FumiJumpSet(GM_CTX) {
    I2_FN(0x800392F0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    ctx->lr = 0x8003931Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u32(R(30) + 1996);
        LFS(1, F_0_2815_B5E0);
        LFS(0, D_8042A310);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        LFS(2, R(31) + 268);
        FS(1, F(1) + F(0));
        if (!CR_BIT(ctx, 2)) {
            ctx->f[3].u = ctx->f[2].u & ~0x8000000000000000ull;
            LFS(0, F_1_B5C4);
            F(3) = frsp(F(3));
            cr_fcmp(ctx, 0, F(3), F(0));
            if (CR_BIT(ctx, 0)) {
                LFS(2, F_0_B5B0);
            }
        }
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(4) = 1;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 1020);
        R(6) = 2;
        ctx->ctr = R(12);
        ctx->lr = 0x80039378u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(3) = gm_u32(D_ENEMY_MNG_C_M_INSTANCE);
        R(0) = 1;
        gm_set_u32(R(3) + 312, R(0));
    }
}

/* 0x800393A0 daEnShell_c::hitCallback_Shell (vtable slot 73 (daEnShell_c's, NSMBW-Decomp's order)):
 * calls fn_80064A30, fn_80026C00, fn_80026CA0, dAudio::cvtSndObjctPos, SndObjctCmnEmy::startSound,
 * fn_80065B80, dEnCombo_c::getComboScore; virtual calls; a 96-byte frame */
static void shell_hitCallback_Shell(GM_CTX) {
    I2_FN(0x800393A0u);
    NV_R(27, gm_u32(R(5) + 4));
    NV_R(28, R(3));
    LFS(1, R(3) + 172);
    NV_R(29, R(4));
    LFS(0, R(3) + 208);
    LFS(3, R(27) + 172);
    LFS(2, R(27) + 208);
    FS(1, F(1) + F(0));
    FS(2, F(3) + F(2));
    BL(0x800393E4u, hle_fn_80064A30);
    NV_R(30, R(3) & 0xFFu);
    R(3) = R(28);
    R(4) = R(27);
    BL(0x800393F4u, hle_fn_80026C00);
    NV_R(31, R(3));
    R(3) = R(28);
    R(4) = R(29);
    R(5) = R(27);
    BL(0x80039408u, hle_fn_80026CA0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    NV_R(29, -1);
    if (!CR_BIT(ctx, 0)) {
        R(4) = gm_u32(R(27) + 308);
        R(3) = R(27);
        R(5) = 0;
        BL(0x8003944Cu, hle_fn_80065B80);
        R(3) = gm_u32(R(27) + 308);
        R(0) = R(3) + 1;
        gm_set_u32(R(27) + 308, R(0));
        if (CMPS(R(0), 8) >= 0) {
            R(0) = 8;
            gm_set_u32(R(27) + 308, R(0));
        }
        R(4) = gm_u32(R(27) + 308);
        R(3) = R(28) + 1296;
        BL(0x80039474u, hle_getComboScore__10dEnCombo_cFi);
        NV_R(29, R(3));
    } else {
        NV_R(27, gm_u32(D_AUDIO_G_P_SND_OBJ_EMY));
        R(3) = R(1) + 8;
        R(4) = R(28) + 172;
        BL(0x80039424u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
        R(3) = R(27);
        R(5) = R(1) + 8;
        R(4) = 379;
        R(6) = 0;
        BL(0x80039438u, hle_startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul);
    }
    R(12) = gm_u32(R(28) + 916);
    R(3) = R(28) + 916;
    LFS(31, F_1_B5C4);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ctx->lr = 0x80039490u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(3) + 0);
    R(4) = GM_HA(D_80352DB4);
    R(4) = D_80352DB4;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x800394A8u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(31, F_0_7);
    }
    R(3) = GM_HA(D_8042C1B0);
    R(4) = GM_HA(D_802EE710);
    R(0) = rotl32(R(30), 2) & 0x3FCu;
    { uint32_t ea_ = D_802EE710; R(10) = ld32(base, ea_); R(4) = ea_; }
    R(3) = D_8042C1B0;
    LFS(2, F_3_9);
    LFS(0, R(3) + R(0));
    R(0) = 1;
    R(6) = gm_u32(R(4) + 16);
    R(3) = 1;
    FS(3, F(31) * F(0));
    R(5) = gm_u32(R(4) + 24);
    LFS(1, F_M4_C2D8);
    LFS(0, F_M0_24375);
    R(9) = gm_u32(R(4) + 4);
    R(8) = gm_u32(R(4) + 8);
    R(7) = gm_u32(R(4) + 12);
    R(4) = gm_u32(R(4) + 28);
    gm_set_u32(R(1) + 44, R(4));
    gm_set_u32(R(1) + 16, R(10));
    gm_set_u32(R(1) + 20, R(9));
    gm_set_u32(R(1) + 24, R(8));
    gm_set_u32(R(1) + 28, R(7));
    gm_set_u8(R(28) + 1074, R(0));
    STFS(R(28) + 1044, 3);
    STFS(R(28) + 1048, 2);
    STFS(R(28) + 1052, 1);
    STFS(R(28) + 1056, 0);
    gm_set_u32(R(28) + 1060, R(6));
    gm_set_u32(R(28) + 1064, R(29));
    gm_set_u32(R(28) + 1068, R(5));
    gm_set_u8(R(28) + 1072, R(30));
    gm_set_u8(R(28) + 1073, R(31));
    R(11) = R(1) + 80;
    gm_set_u32(R(1) + 32, R(6));
    gm_set_u32(R(1) + 40, R(5));
    STFS(R(1) + 16, 3);
    STFS(R(1) + 20, 2);
    STFS(R(1) + 24, 1);
    STFS(R(1) + 28, 0);
    gm_set_u32(R(1) + 36, R(29));
    gm_set_u8(R(1) + 44, R(30));
    gm_set_u8(R(1) + 45, R(31));
    BL(0x80039574u, __restore_gpr_entry_802DCDC0);
}

/* 0x80039590 daEnShell_c::FumiScoreSet (vtable slot 146 (daEnShell_c's, NSMBW-Decomp's order)):
 * calls dEn_c::addScoreWhenHit; virtual calls; a 16-byte frame */
static void shell_FumiScoreSet(GM_CTX) {
    I2_FN(0x80039590u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    ctx->lr = 0x800395BCu; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u32(R(30) + 1996);
        if (CMPS(R(0), 0) != 0) {
            LFS(1, R(31) + 236);
            LFS(0, F_0_B5B0);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                return;
            }
        }
        R(3) = R(30);
        R(4) = R(31);
        BL(0x800395ECu, hle_addScoreWhenHit__5dEn_cFPv);
    }
}

/* 0x80039610 daEnShell_c::setCarryFall (vtable slot 29 (daEnShell_c's, NSMBW-Decomp's order)):
 * virtual calls; a 16-byte frame */
static void shell_setCarryFall(GM_CTX) {
    I2_FN(0x80039610u);
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(4);
    R(12) = gm_u32(R(4) + 96);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    ctx->lr = 0x80039640u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = gm_u8(R(3) + 0);
    R(0) = (uint32_t)(int8_t)R(0);
    if (CMPU(R(0), 0x3u) <= 0) {
        R(3) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(0) = 1;
        R(3) = R(30) + R(3);
        gm_set_u16(R(3) + 1284, R(31));
        gm_set_u32(R(30) + 1944, R(0));
    }
}

/* 0x80039680 daEnShell_c::setDamage (vtable slot 134 (daEnShell_c's, NSMBW-Decomp's order)):
 * virtual calls */
static void shell_setDamage(GM_CTX) {
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 712);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x80039690 daEnShell_c::setPlayerDamage (vtable slot 176 (daEnShell_c's, NSMBW-Decomp's order)):
 * a leaf */
static void shell_setPlayerDamage(GM_CTX) {
    R(3) = 1;
}

/* 0x800396A0 daEnShell_c::setKickSlide (NSMBW-Decomp's definition order): calls fn_80064A30,
 * daEnShell_c::setSlideKickSpeed; virtual calls; a 48-byte frame */
static void shell_setKickSlide(GM_CTX) {
    I2_FN(0x800396A0u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 96);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    ctx->lr = 0x800396D8u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = gm_u8(R(3) + 0);
    gm_set_u8(R(29) + 909, R(0));
    LFS(1, R(29) + 172);
    LFS(0, R(29) + 208);
    LFS(3, R(31) + 172);
    LFS(2, R(31) + 208);
    FS(1, F(1) + F(0));
    FS(2, F(3) + F(2));
    BL(0x800396FCu, hle_fn_80064A30);
    R(0) = gm_u8(R(29) + 909);
    R(6) = 4;
    gm_set_u8(R(29) + 840, R(3));
    R(3) = R(29);
    R(0) = (uint32_t)(int8_t)R(0);
    R(4) = R(31);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(5) = R(29) + R(0);
    gm_set_u16(R(5) + 1284, R(6));
    BL(0x80039724u, hle_fn_8003A360);
    R(12) = gm_u32(R(29) + 96);
    R(3) = R(29);
    R(4) = gm_u8(R(29) + 909);
    R(12) = gm_u32(R(12) + 744);
    R(4) = (uint32_t)(int8_t)R(4);
    ctx->ctr = R(12);
    ctx->lr = 0x80039740u; ppc_call_indirect(ctx, base, ctx->ctr);
    LFS(1, R(30) + 148);
    R(3) = R(29);
    LFS(2, R(30) + 144);
    R(4) = R(1) + 8;
    LFS(0, F_5500_B5E8);
    STFS(R(1) + 8, 2);
    STFS(R(1) + 12, 1);
    STFS(R(1) + 16, 0);
    R(12) = gm_u32(R(29) + 96);
    R(12) = gm_u32(R(12) + 748);
    ctx->ctr = R(12);
    ctx->lr = 0x80039770u; ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x80039790 daEnShell_c::kickEffect (vtable slot 185 (daEnShell_c's, NSMBW-Decomp's order)): calls
 * dEf::createEffect_change */
static void shell_kickEffect(GM_CTX) {
    R(3) = GM_HA(STR_80305EC0);
    R(5) = R(4);
    R(3) = STR_80305EC0;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    createEffect_change__3dEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8008F9F0(ctx, base);
}

/* 0x800397B0 daEnShell_c::isSlideTowards (NSMBW-Decomp's definition order): calls dBc_c::isFoot; a
 * 16-byte frame */
static void shell_isSlideTowards(GM_CTX) {
    I2_FN(0x800397B0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 909);
    R(0) = (uint32_t)(int8_t)R(0);
    if (CMPS(R(0), -1) != 0) {
        R(3) = R(3) + 492;
        BL(0x800397ECu, hle_isFoot__5dBc_cFv);
        if (CMPS(R(3), 0) == 0) {
            LFS(1, F_4);
            LFS(0, R(31) + 176);
            LFS(2, R(30) + 176);
            FS(0, F(1) + F(0));
            cr_fcmp(ctx, 0, F(2), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(3) = 0;
                return;
            }
        }
        LFS(1, R(31) + 172);
        LFS(0, R(30) + 172);
        cr_fcmp(ctx, 0, F(1), F(0));
        R(0) = ctx->cr;
        R(3) = D_8042B5F0;
        R(0) = rotl32(R(0), 1) & 0x1u;
        LFS(2, R(30) + 232);
        R(0) = cntlzw(R(0));
        LFS(0, F_0_B5B0);
        R(0) = rotl32(R(0), 29) & 0x3FCu;
        LFS(1, R(3) + R(0));
        FS(1, F(2) * F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            R(3) = 0;
        } else {
            R(3) = 1;
        }
    } else {
        R(3) = 0;
    }
}

/* 0x80039880 daEnShell_c::checkMugenCombo (NSMBW-Decomp's definition order): calls
 * dBc_c::checkGround, Actor_GetVec3WithValuesAdded, dBc_c::checkBg, dBc_c::checkWall; a 96-byte
 * frame */
static void shell_checkMugenCombo(GM_CTX) {
    I2_FN(0x80039880u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(0) = rotl32(R(0), 12) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(4) + 4308);
        R(0) = R(0) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            LFS(0, R(4) + 236);
            LFS(1, F_0_B5B0);
            cr_fcmp(ctx, 0, F(0), F(1));
            if (!CR_BIT(ctx, 1)) {
                LFS(3, R(4) + 180);
                R(5) = GM_HA(D_8042C1A0);
                LFS(0, R(4) + 176);
                R(0) = 0x43300000u;
                LFS(4, R(4) + 172);
                R(5) = D_8042C1A0;
                STFS(R(1) + 52, 4);
                R(4) = R(1) + 12;
                { uint32_t ea_ = D_I2F_SIGNED_B5D8; ctx->f[2].u = ld64(base, ea_); }
                R(6) = 1;
                STFS(R(1) + 56, 0);
                R(7) = -1;
                LFS(0, F_1_5);
                STFS(R(1) + 60, 3);
                R(8) = gm_u8(R(3) + 840);
                R(3) = R(1) + 52;
                gm_set_u32(R(1) + 64, R(0));
                R(0) = gm_u8(R(5) + R(8));
                STFS(R(1) + 12, 1);
                R(0) = (uint32_t)(int8_t)R(0);
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(R(1) + 68, R(0));
                { uint32_t ea_ = (R(1) + 64); ctx->f[1].u = ld64(base, ea_); }
                FS(1, F(1) - F(2));
                FS(0, F(0) * F(1));
                FS(0, F(4) + F(0));
                STFS(R(1) + 52, 0);
                R(5) = gm_u8(R(31) + 911);
                BL(0x80039958u, hle_checkGround__5dBc_cFPC7mVec3_cPfUcUcSc);
                if (CMPS(R(3), 0) != 0) {
                    LFS(1, F_16_B5B8);
                    LFS(0, R(1) + 12);
                    LFS(2, R(31) + 176);
                    FS(0, F(1) + F(0));
                    cr_fcmp(ctx, 0, F(2), F(0));
                    if (CR_BIT(ctx, 0)) {
                        R(3) = 0;
                        return;
                    }
                }
                R(4) = R(30);
                R(3) = R(1) + 40;
                BL(0x8003998Cu, hle_Actor_GetVec3WithValuesAdded);
                R(0) = gm_u8(R(30) + 840);
                NV_R(28, GM_HA(D_8042C1A0));
                NV_R(29, 0x43300000u);
                LFS(4, R(1) + 48);
                R(0) = R(0) ^ 0x1u;
                NV_R(28, D_8042C1A0);
                R(0) = gm_u8(R(28) + R(0));
                R(4) = 3;
                gm_set_u32(R(1) + 64, R(29));
                R(5) = 2073;
                R(0) = (uint32_t)(int8_t)R(0);
                { uint32_t ea_ = D_I2F_SIGNED_B5D8; ctx->f[1].u = ld64(base, ea_); }
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(R(1) + 68, R(0));
                LFS(3, F_16_B5B8);
                { uint32_t ea_ = (R(1) + 64); ctx->f[0].u = ld64(base, ea_); }
                LFS(2, R(1) + 44);
                FS(1, F(0) - F(1));
                LFS(0, R(1) + 40);
                FS(2, F(2) - F(3));
                STFS(R(1) + 36, 4);
                R(3) = gm_u8(R(30) + 911);
                FS(1, F(3) * F(1));
                STFS(R(1) + 32, 2);
                FS(1, F(0) + F(1));
                STFS(R(1) + 28, 1);
                BL(0x800399F8u, hle_checkBg__5dBc_cFffUcUcUl);
                if (CMPS(R(3), 0) == 0) {
                    R(0) = gm_u8(R(30) + 840);
                    R(3) = R(1) + 40;
                    LFS(0, F_0_B5B0);
                    R(4) = R(1) + 16;
                    R(0) = gm_u8(R(28) + R(0));
                    R(5) = R(1) + 8;
                    LFS(6, R(1) + 48);
                    R(7) = 1;
                    R(0) = (uint32_t)(int8_t)R(0);
                    LFS(5, R(1) + 44);
                    R(0) = R(0) ^ 0x80000000u;
                    gm_set_u32(R(1) + 68, R(0));
                    { uint32_t ea_ = D_I2F_SIGNED_B5D8; ctx->f[4].u = ld64(base, ea_); }
                    R(8) = 0;
                    gm_set_u32(R(1) + 64, R(29));
                    LFS(2, F_16_B5B8);
                    { uint32_t ea_ = (R(1) + 64); ctx->f[3].u = ld64(base, ea_); }
                    LFS(1, R(1) + 40);
                    FS(3, F(3) - F(4));
                    STFS(R(1) + 8, 0);
                    STFS(R(1) + 20, 5);
                    FS(2, F(2) * F(3));
                    STFS(R(1) + 24, 6);
                    FS(0, F(1) + F(2));
                    STFS(R(1) + 16, 0);
                    R(6) = gm_u8(R(30) + 911);
                    BL(0x80039A74u, hle_checkWall__5dBc_cFPC7mVec3_cPC7mVec3_cPfUcUcPP8dActor_c);
                    if (CMPS(R(3), 0) != 0) {
                        LFS(1, R(1) + 8);
                        LFS(0, R(1) + 40);
                        R(0) = gm_u8(R(31) + 4224);
                        FS(0, F(1) - F(0));
                        LFS(2, F_8_B600);
                        R(0) = (uint32_t)(int8_t)R(0);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
                        ctx->f[0].u = ctx->f[0].u & ~0x8000000000000000ull;
                        F(1) = frsp(F(0));
                        if (CR_BIT(ctx, 0)) {
                            LFS(2, F_10);
                        }
                        cr_fcmp(ctx, 0, F(1), F(2));
                        if (!CR_BIT(ctx, 0)) {
                            LFS(0, F_16_B5B8);
                            cr_fcmp(ctx, 0, F(1), F(0));
                            if (!CR_BIT(ctx, 1)) {
                                R(0) = gm_u8(R(30) + 840);
                                if (CMPS(R(0), 0) != 0) {
                                    LFS(2, F_14);
                                    LFS(0, R(1) + 8);
                                    LFS(1, F_15);
                                    FS(0, F(2) + F(0));
                                    STFS(R(30) + 2004, 0);
                                    LFS(0, R(1) + 8);
                                    FS(0, F(1) + F(0));
                                    STFS(R(30) + 172, 0);
                                } else {
                                    LFS(2, R(1) + 8);
                                    LFS(1, F_14);
                                    LFS(0, F_15);
                                    FS(1, F(2) - F(1));
                                    STFS(R(30) + 2004, 1);
                                    LFS(1, R(1) + 8);
                                    FS(0, F(1) - F(0));
                                    STFS(R(30) + 172, 0);
                                }
                                R(3) = 1;
                                return;
                            }
                        }
                        R(3) = 0;
                    } else {
                        R(3) = 0;
                    }
                } else {
                    R(3) = 0;
                }
            } else {
                R(3) = 0;
            }
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
}

/* 0x80039B40 daEnShell_c::hitCallback_Spin (vtable slot 65 (daEnShell_c's, NSMBW-Decomp's order)):
 * calls fn_80096790, dEn_c::killByDieFall; virtual calls; a 16-byte frame */
static void shell_hitCallback_Spin(GM_CTX) {
    I2_FN(0x80039B40u);
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    ctx->lr = 0x80039B6Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        NV_R(31, gm_u32(R(31) + 4));
        R(12) = gm_u32(R(12) + 344);
        ctx->ctr = R(12);
        ctx->lr = 0x80039B8Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(4) = R(31) + 172;
        R(12) = gm_u32(R(12) + 524);
        ctx->ctr = R(12);
        ctx->lr = 0x80039BA4u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(3) = R(30);
        R(4) = R(31);
        BL(0x80039BB0u, hle_fn_80096790);
        R(3) = R(30);
        R(4) = R(31);
        R(5) = 1;
        BL(0x80039BC0u, hle_killByDieFall__5dEn_cFP13dStageActor_c);
        R(3) = 1;
    }
}

/* 0x80039BF0 daEnShell_c::hitCallback_HipAttk (vtable slot 68 (daEnShell_c's, NSMBW-Decomp's
 * order)): calls fn_80096790, fn_80064A30; virtual calls; a 64-byte frame */
static void shell_hitCallback_HipAttk(GM_CTX) {
    I2_FN(0x80039BF0u);
    NV_R(29, R(5));
    NV_R(28, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    ctx->lr = 0x80039C24u; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(28) + 96);
        R(3) = R(28);
        NV_R(30, gm_u32(R(29) + 4));
        R(12) = gm_u32(R(12) + 344);
        ctx->ctr = R(12);
        ctx->lr = 0x80039C4Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(28) + 96);
        R(3) = R(28);
        R(4) = R(30) + 172;
        R(12) = gm_u32(R(12) + 524);
        ctx->ctr = R(12);
        ctx->lr = 0x80039C64u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(3) = R(28);
        R(4) = R(30);
        BL(0x80039C70u, hle_fn_80096790);
        LFS(3, R(30) + 172);
        LFS(2, R(30) + 208);
        LFS(1, R(28) + 172);
        LFS(0, R(28) + 208);
        FS(2, F(3) + F(2));
        FS(1, F(1) + F(0));
        BL(0x80039C8Cu, hle_fn_80064A30);
        R(12) = gm_u32(R(30) + 96);
        NV_R(29, R(3) & 0xFFu);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        ctx->lr = 0x80039CA4u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(6) = GM_HA(D_802EE730);
        { uint32_t ea_ = D_802EE730; R(31) = ld32(base, ea_); R(6) = ea_; }
        NV_R(30, gm_u8(R(3) + 0));
        R(4) = GM_HA(D_8042C1B0);
        R(9) = gm_u32(R(6) + 16);
        R(0) = 1;
        R(8) = gm_u32(R(6) + 20);
        R(5) = rotl32(R(29), 2) & 0x3FCu;
        R(7) = gm_u32(R(6) + 24);
        R(4) = D_8042C1B0;
        R(12) = gm_u32(R(6) + 4);
        R(3) = 1;
        R(11) = gm_u32(R(6) + 8);
        R(10) = gm_u32(R(6) + 12);
        R(6) = gm_u32(R(6) + 28);
        gm_set_u32(R(1) + 36, R(6));
        LFS(3, R(4) + R(5));
        gm_set_u32(R(1) + 8, R(31));
        LFS(2, F_3_9);
        gm_set_u32(R(1) + 12, R(12));
        LFS(1, F_M4_C2D8);
        gm_set_u32(R(1) + 16, R(11));
        LFS(0, F_M0_24375);
        gm_set_u32(R(1) + 20, R(10));
        gm_set_u32(R(1) + 24, R(9));
        gm_set_u32(R(1) + 28, R(8));
        gm_set_u32(R(1) + 32, R(7));
        STFS(R(1) + 8, 3);
        STFS(R(1) + 12, 2);
        STFS(R(1) + 16, 1);
        STFS(R(1) + 20, 0);
        gm_set_u8(R(1) + 36, R(29));
        gm_set_u8(R(1) + 37, R(30));
        gm_set_u8(R(28) + 1074, R(0));
        STFS(R(28) + 1044, 3);
        STFS(R(28) + 1048, 2);
        STFS(R(28) + 1052, 1);
        STFS(R(28) + 1056, 0);
        gm_set_u32(R(28) + 1060, R(9));
        gm_set_u32(R(28) + 1064, R(8));
        gm_set_u32(R(28) + 1068, R(7));
        gm_set_u8(R(28) + 1072, R(29));
        gm_set_u8(R(28) + 1073, R(30));
    } else {
        R(3) = 0;
    }
}

/* 0x80039D70 daEnShell_c::hitCallback_YoshiHipAttk (vtable slot 69 (daEnShell_c's, NSMBW-Decomp's
 * order)): calls fn_80096D00, dEn_c::collisionCat7_GroundPoundYoshi; virtual calls; a 32-byte frame
 * */
static void shell_hitCallback_YoshiHipAttk(GM_CTX) {
    I2_FN(0x80039D70u);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(12) = gm_u32(R(3) + 96);
    NV_R(31, gm_u32(R(5) + 4));
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    ctx->lr = 0x80039DACu; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(28);
        R(4) = R(29);
        R(5) = R(30);
        BL(0x80039E28u, hle_collisionCat7_GroundPoundYoshi__5dEn_cFP13ActivePhysicsP13ActivePhysics);
    } else {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        LFS(2, F_0_B5B0);
        R(4) = 1;
        R(12) = gm_u32(R(12) + 1020);
        R(5) = 0;
        LFS(1, F_4_5);
        R(6) = 2;
        ctx->ctr = R(12);
        ctx->lr = 0x80039DDCu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(3) = R(28);
        R(4) = R(31);
        BL(0x80039DE8u, hle_fn_80096D00);
        R(3) = R(31);
        NV_R(31, 5);
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        ctx->lr = 0x80039E00u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(0) = gm_u8(R(3) + 0);
        R(0) = (uint32_t)(int8_t)R(0);
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(3) = R(28) + R(0);
        gm_set_u16(R(3) + 1284, R(31));
    }
    R(3) = 1;
}

/* 0x80039E50 daEnShell_c::cullCheck (NSMBW-Decomp's definition order): calls
 * daEnShell_c::cullCheck_Shell, dStageActor_c::Delete, dStageActor_c::checkZoneBoundaries; virtual
 * calls; a 16-byte frame */
static void shell_cullCheck(GM_CTX) {
    I2_FN(0x80039E50u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    ctx->lr = 0x80039E78u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(3) + 0);
    R(4) = GM_HA(D_80353A64);
    R(4) = D_80353A64;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x80039E90u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80039EA8u, hle_fn_80039EF0);
        if (CMPS(R(3), 0) != 0) {
            R(4) = gm_u8(R(31) + 912);
            R(3) = R(31);
            BL(0x80039EBCu, hle_Delete__13dStageActor_cFUc);
            R(3) = 1;
            return;
        }
    }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80039ED0u, hle_checkZoneBoundaries__13dStageActor_cFUi);
}

/* 0x80039EF0 daEnShell_c::cullCheck_Shell (NSMBW-Decomp's definition order): calls dRc_c::getRide;
 * a 64-byte frame */
static void shell_cullCheck_Shell(GM_CTX) {
    I2_FN(0x80039EF0u);
    LFS(2, F_0_5_B614);
    R(4) = gm_u32(D_BG_PARAMETER_C_MS_INSTANCE_P);
    LFS(0, R(3) + 792);
    LFS(3, R(4) + 56);
    FS(5, F(2) * F(0));
    LFS(1, F_160);
    LFS(4, R(3) + 172);
    LFS(2, R(4) + 64);
    FS(0, F(3) - F(1));
    FS(9, F(4) + F(5));
    FS(8, F(3) + F(2));
    LFS(6, R(4) + 60);
    LFS(7, R(4) + 68);
    FS(4, F(4) - F(5));
    LFS(3, R(3) + 176);
    LFS(2, R(3) + 796);
    cr_fcmp(ctx, 0, F(9), F(0));
    FS(31, F(6) - F(7));
    FS(30, F(3) + F(2));
    if (!CR_BIT(ctx, 0)) {
        FS(0, F(1) + F(8));
        cr_fcmp(ctx, 0, F(4), F(0));
        if (!CR_BIT(ctx, 1)) {
            LFS(29, F_256_B61C);
            FS(0, F(29) + F(6));
            cr_fcmp(ctx, 0, F(3), F(0));
            if (!CR_BIT(ctx, 1)) {
                R(0) = gm_u32(R(3) + 628);
                R(0) = R(0) & 0x8000u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(3) + 732;
                    BL(0x80039FACu, hle_getRide__5dRc_cCFv);
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = gm_u32(R(3) + 4);
                        if (CMPS(R(3), 0) != 0) {
                            R(0) = gm_u16(R(3) + 8);
                            if (CMPU(R(0), 0x261u) == 0) {
                                LFS(29, F_64);
                            }
                        }
                    }
                }
                FS(0, F(31) - F(29));
                cr_fcmp(ctx, 0, F(30), F(0));
                R(3) = ctx->cr;
                R(3) = rotl32(R(3), 1) & 0x1u;
            } else {
                R(3) = 1;
            }
        } else {
            R(3) = 1;
        }
    } else {
        R(3) = 1;
    }
}

/* 0x8003A010 daEnShell_c::ActorDrawCullCheck (vtable slot 22 (daEnShell_c's, NSMBW-Decomp's
 * order)): calls dStageActor_c::isOutOfView; virtual calls; a 16-byte frame */
static void shell_ActorDrawCullCheck(GM_CTX) {
    I2_FN(0x8003A010u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    ctx->lr = 0x8003A038u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(3) + 0);
    R(4) = GM_HA(D_80352DB4);
    R(4) = D_80352DB4;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x8003A050u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        ctx->lr = 0x8003A074u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(3) + 0);
        R(4) = GM_HA(D_80353A64);
        R(4) = D_80353A64;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        ctx->lr = 0x8003A08Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) |R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x8003A0ACu, hle_isOutOfView__13dStageActor_cFv);
            return;
        }
    }
    R(3) = 0;
}

/* 0x8003A0C0 daEnShell_c::block_hit_init (vtable slot 23 (daEnShell_c's, NSMBW-Decomp's order)):
 * calls dEn_c::kill, fn_800954D0, dAudio::cvtSndObjctPos, SndObjctCmnEmy::startSound; virtual
 * calls; a 48-byte frame */
static void shell_block_hit_init(GM_CTX) {
    I2_FN(0x8003A0C0u);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 1112);
    gm_set_u8(R(3) + 840, R(0));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 764);
    ctx->ctr = R(12);
    ctx->lr = 0x8003A0F0u; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(3), 0) == 0) {
        LFS(2, R(30) + 176);
        R(3) = R(30);
        LFS(1, R(30) + 172);
        R(4) = R(1) + 24;
        LFS(0, F_5500_B5E8);
        STFS(R(1) + 16, 1);
        STFS(R(1) + 20, 2);
        STFS(R(1) + 24, 1);
        STFS(R(1) + 28, 2);
        STFS(R(1) + 32, 0);
        BL(0x8003A130u, hle_fn_800954D0);
        NV_R(31, gm_u32(D_AUDIO_G_P_SND_OBJ_EMY));
        R(3) = R(1) + 8;
        R(4) = R(30) + 172;
        BL(0x8003A140u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
        R(3) = R(31);
        R(5) = R(1) + 8;
        R(4) = 379;
        R(6) = 0;
        BL(0x8003A154u, hle_startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul);
        R(0) = gm_u8(R(30) + 840);
        R(4) = GM_HA(D_8042C1B0);
        LFS(1, F_3_5_B624);
        R(5) = 1;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = D_8042C1B0;
        LFS(3, F_0_5_B614);
        R(3) = R(30) + 916;
        LFS(2, R(4) + R(0));
        LFS(0, F_0_B5B0);
        FS(2, F(3) * F(2));
        gm_set_u8(R(30) + 1988, R(5));
        STFS(R(30) + 232, 2);
        STFS(R(30) + 236, 1);
        STFS(R(30) + 240, 0);
        R(12) = gm_u32(R(30) + 916);
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        ctx->lr = 0x8003A1A0u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(3) + 0);
        NV_R(31, GM_HA(D_803539E4));
        R(4) = D_803539E4;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        ctx->lr = 0x8003A1B8u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) |R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + 96);
            R(3) = R(30);
            R(4) = R(31) + 14820;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            ctx->lr = 0x8003A1F8u; ppc_call_indirect(ctx, base, ctx->ctr);
        } else {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 12);
            ctx->ctr = R(12);
            ctx->lr = 0x8003A1DCu; ppc_call_indirect(ctx, base, ctx->ctr);
        }
    } else {
        R(3) = R(30);
        BL(0x8003A100u, hle_kill__5dEn_cFv);
    }
}

/* 0x8003A210 daEnShell_c::isBlockHitDeath (vtable slot 189 (daEnShell_c's, NSMBW-Decomp's order)):
 * a leaf */
static void shell_isBlockHitDeath(GM_CTX) {
    R(3) = 0;
}

/* 0x8003A220 (by use): virtual calls */
static void shell_3a220(GM_CTX) {
    R(3) = gm_u32(R(3) + 124);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x8003A240 daEnShell_c::setSlideThrowSpeed (NSMBW-Decomp's definition order): virtual calls; a
 * 32-byte frame */
static void shell_setSlideThrowSpeed(GM_CTX) {
    I2_FN(0x8003A240u);
    LFS(0, F_0_B5B0);
    R(5) = STR_8042B5A0;
    NV_R(31, R(4));
    NV_R(30, R(3));
    LFS(1, R(4) + 232);
    R(6) = gm_u8(R(3) + 840);
    cr_fcmp(ctx, 0, F(1), F(0));
    R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    LFS(31, R(5) + R(0));
    R(0) = ctx->cr;
    R(0) = rotl32(R(0), 1) & 0x1u;
    if (CMPU(R(6), R(0)) == 0) {
        LFS(0, F_0_35);
        FS(0, F(0) * F(1));
        FS(31, F(31) + F(0));
    }
    R(0) = 0;
    gm_set_u32(R(3) + 336, R(0));
    R(0) = gm_u8(R(4) + 908);
    if (CMPU(R(0), 0x1u) != 0) {
        if (CMPU(R(0), 0x2u) == 0) {
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 980);
            ctx->ctr = R(12);
            ctx->lr = 0x8003A2E0u; ppc_call_indirect(ctx, base, ctx->ctr);
            if (CMPS(R(3), 0) != 0) {
                gm_set_u32(R(30) + 336, R(31));
            }
        }
    } else {
        R(0) = gm_u32(R(4) + 10208);
        if (CMPS(R(0), 0) == 0) {
            gm_set_u32(R(3) + 336, R(4));
        }
    }
    LFS(0, R(30) + 244);
    cr_fcmp(ctx, 0, F(31), F(0));
    if (!CR_BIT(ctx, 0)) {
        if (CR_BIT(ctx, 1)) {
            if (!CR_BIT(ctx, 0)) {
                ctx->f[0].u = ctx->f[31].u;
            }
            ctx->f[31].u = ctx->f[0].u;
        }
    } else {
        if (!CR_BIT(ctx, 1)) {
            ctx->f[0].u = ctx->f[31].u;
        }
        ctx->f[31].u = ctx->f[0].u;
    }
    LFS(1, F_0_2);
    LFS(0, F_0_B5B0);
    STFS(R(30) + 232, 31);
    STFS(R(30) + 236, 1);
    STFS(R(30) + 240, 0);
}

/* 0x8003A360 daEnShell_c::setSlideKickSpeed (NSMBW-Decomp's definition order): a leaf */
static void shell_setSlideKickSpeed(GM_CTX) {
    LFS(1, R(4) + 232);
    R(4) = STR_8042B5A0;
    LFS(0, F_0_B5B0);
    R(5) = gm_u8(R(3) + 840);
    cr_fcmp(ctx, 0, F(1), F(0));
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    LFS(2, R(4) + R(0));
    R(0) = ctx->cr;
    R(0) = rotl32(R(0), 1) & 0x1u;
    if (CMPU(R(5), R(0)) == 0) {
        LFS(0, F_0_5_B614);
        FS(0, F(0) * F(1));
        FS(2, F(2) + F(0));
    }
    STFS(R(3) + 232, 2);
}

/* 0x8003A3A0 daEnShell_c::slideSpin (NSMBW-Decomp's definition order): a leaf; a 32-byte frame */
static void shell_slideSpin(GM_CTX) {
    GM_FN(0x8003A3A0u); GM_NV_KEEP;
    R(0) = 3072;
    R(5) = R(0) ^ 0x80000000u;
    R(4) = 0x43300000u;
    LFS(0, R(3) + 232);
    R(0) = gm_u8(R(3) + 840);
    ctx->f[1].u = ctx->f[0].u & ~0x8000000000000000ull;
    LFS(0, F_2_5_B630);
    gm_set_u32(R(1) + 12, R(5));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    F(2) = frsp(F(1));
    gm_set_u32(R(1) + 8, R(4));
    { uint32_t ea_ = D_I2F_SIGNED_B5D8; ctx->f[1].u = ld64(base, ea_); }
    FS(2, F(2) / F(0));
    { uint32_t ea_ = (R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
    FS(0, F(0) - F(1));
    FS(0, F(2) * F(0));
    ctx->f[0].u = fctiw_bits(F(0), 1);
    { uint32_t ea_ = (R(1) + 16); st64(base, ea_, ctx->f[0].u); }
    R(4) = gm_u32(R(1) + 20);
    if (CR_BIT(ctx, 2)) {
        R(0) = (uint32_t)-(int32_t)R(4);
        R(4) = (uint32_t)(int16_t)R(0);
    }
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
    R(0) = R(0) + R(4);
    gm_set_u16(R(3) + 258, R(0));
}

/* 0x8003A410 daEnShell_c::kickSE (vtable slot 184 (daEnShell_c's, NSMBW-Decomp's order)): calls
 * Actor_GetVec3WithValuesAdded, dAudio::getRemotePlayer, dAudio::cvtSndObjctPos,
 * SndObjctCmnEmy::startSound; a 48-byte frame */
static void shell_kickSE(GM_CTX) {
    I2_FN(0x8003A410u);
    cr_cmp_u(ctx, 0, R(4), 0x3u);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 1)) {
        R(4) = R(30);
        R(3) = R(1) + 16;
        BL(0x8003A43Cu, hle_Actor_GetVec3WithValuesAdded);
        R(3) = gm_u8(R(30) + 909);
        R(3) = (uint32_t)(int8_t)R(3);
        BL(0x8003A448u, hle_getRemotePlayer__6dAudioFi);
        NV_R(30, gm_u32(D_AUDIO_G_P_SND_OBJ_EMY));
        NV_R(31, R(3));
        R(3) = R(1) + 8;
        R(4) = R(1) + 16;
        BL(0x8003A45Cu, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
        R(3) = R(30);
        R(6) = R(31);
        R(5) = R(1) + 8;
        R(4) = 405;
        BL(0x8003A470u, hle_startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul);
    }
}

/* 0x8003A490 daEnShell_c::setDeathInfo_CarryBgIn (NSMBW-Decomp's definition order): virtual calls;
 * a 48-byte frame */
static void shell_setDeathInfo_CarryBgIn(GM_CTX) {
    I2_FN(0x8003A490u);
    R(11) = GM_HA(D_802EE750);
    R(11) = D_802EE750;
    R(10) = gm_u32(R(11) + 0);
    NV_R(31, R(3));
    R(9) = gm_u32(R(11) + 4);
    R(3) = R(4);
    R(12) = gm_u32(R(4) + 96);
    R(4) = gm_u32(R(11) + 28);
    gm_set_u32(R(1) + 36, R(4));
    R(0) = gm_u8(R(31) + 840);
    R(8) = gm_u32(R(11) + 8);
    R(7) = gm_u32(R(11) + 12);
    R(6) = gm_u32(R(11) + 16);
    R(5) = gm_u32(R(11) + 20);
    R(4) = gm_u32(R(11) + 24);
    R(12) = gm_u32(R(12) + 108);
    gm_set_u32(R(1) + 8, R(10));
    gm_set_u32(R(1) + 12, R(9));
    gm_set_u32(R(1) + 16, R(8));
    gm_set_u32(R(1) + 20, R(7));
    gm_set_u32(R(1) + 24, R(6));
    gm_set_u32(R(1) + 28, R(5));
    gm_set_u32(R(1) + 32, R(4));
    gm_set_u8(R(1) + 36, R(0));
    ctx->ctr = R(12);
    ctx->lr = 0x8003A508u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(7) = gm_u8(R(3) + 0);
    R(6) = 1;
    LFS(2, R(1) + 12);
    LFS(3, R(1) + 8);
    LFS(1, R(1) + 16);
    LFS(0, R(1) + 20);
    R(5) = gm_u32(R(1) + 24);
    R(4) = gm_u32(R(1) + 28);
    R(3) = gm_u32(R(1) + 32);
    R(0) = gm_u8(R(1) + 36);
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
    gm_set_u8(R(1) + 37, R(7));
}

/* 0x8003A570 daEnShell_c::setEatTongue (vtable slot 30 (daEnShell_c's, NSMBW-Decomp's order)):
 * calls dEn_c::eatIn; virtual calls; a 16-byte frame */
static void shell_setEatTongue(GM_CTX) {
    I2_FN(0x8003A570u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x8003A590u, hle_eatIn__5dEn_cFv);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    ctx->lr = 0x8003A5A4u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = gm_u8(R(3) + 0);
    gm_set_u8(R(30) + 909, R(0));
}

/* 0x8003A5D0 daEnShell_c::setEatSpitOut (vtable slot 33 (daEnShell_c's, NSMBW-Decomp's order)):
 * calls dBc_c::getUnitType, dBc_c::checkWallEnm, daEnShell_c::setSlideThrowSpeed,
 * daPlBase_c::testFlag; virtual calls; a 48-byte frame */
static void shell_setEatSpitOut(GM_CTX) {
    I2_FN(0x8003A5D0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 164);
    ctx->ctr = R(12);
    ctx->lr = 0x8003A600u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 156);
    ctx->ctr = R(12);
    ctx->lr = 0x8003A614u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    ctx->lr = 0x8003A628u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = 0;
    gm_set_u8(R(30) + 876, R(0));
    R(3) = R(31);
    R(0) = gm_u8(R(31) + 840);
    gm_set_u8(R(30) + 840, R(0));
    R(12) = gm_u32(R(31) + 96);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    ctx->lr = 0x8003A64Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = gm_u8(R(3) + 0);
    gm_set_u8(R(30) + 909, R(0));
    LFS(1, R(30) + 172);
    LFS(2, R(30) + 176);
    R(3) = gm_u8(R(30) + 911);
    BL(0x8003A664u, hle_getUnitType__5dBc_cFffUc);
    LFS(2, F_16_B5B8);
    NV_R(29, R(3));
    LFS(0, R(30) + 176);
    LFS(1, R(30) + 172);
    FS(2, F(2) + F(0));
    R(3) = gm_u8(R(30) + 911);
    BL(0x8003A680u, hle_getUnitType__5dBc_cFffUc);
    R(4) = 0x10000u;
    R(5) = 0;
    R(4) = R(4) + 29;
    R(0) = R(29) &R(4);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(3) &R(4);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            LFS(1, R(30) + 176);
            R(0) = 0x43300000u;
            LFS(0, F_0_0625_B640);
            R(5) = 1;
            gm_set_u32(R(1) + 16, R(0));
            FS(1, F(1) * F(0));
            { uint32_t ea_ = D_I2F_SIGNED_B5D8; ctx->f[2].u = ld64(base, ea_); }
            LFS(0, F_16_B5B8);
            ctx->f[1].u = fctiw_bits(F(1), 1);
            { uint32_t ea_ = (R(1) + 8); st64(base, ea_, ctx->f[1].u); }
            R(0) = gm_u32(R(1) + 12);
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(R(1) + 20, R(0));
            { uint32_t ea_ = (R(1) + 16); ctx->f[1].u = ld64(base, ea_); }
            FS(1, F(1) - F(2));
            FS(0, F(0) * F(1));
            STFS(R(30) + 176, 0);
        }
    }
    if (CMPS(R(5), 0) == 0) {
        R(3) = R(30) + 492;
        R(4) = 0;
        BL(0x8003A6F4u, hle_checkWallEnm__5dBc_cFPf);
        if (CMPS(R(3), 0) != 0) {
            LFS(0, R(31) + 172);
            STFS(R(30) + 172, 0);
        }
    }
    R(0) = gm_u8(R(30) + 909);
    R(6) = 16;
    R(3) = R(30);
    R(4) = R(31);
    R(0) = (uint32_t)(int8_t)R(0);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(5) = R(30) + R(0);
    gm_set_u16(R(5) + 1284, R(6));
    BL(0x8003A728u, hle_fn_8003A240);
    LFS(1, F_1_4);
    R(3) = R(31);
    LFS(0, F_M0_09375);
    R(4) = 48;
    STFS(R(30) + 236, 1);
    STFS(R(30) + 276, 0);
    BL(0x8003A744u, hle_testFlag__10daPlBase_cFi);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(30) + 840);
        R(3) = D_8042B638;
        LFS(1, R(30) + 172);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(0, R(3) + R(0));
        FS(0, F(1) + F(0));
        STFS(R(30) + 172, 0);
    }
    R(12) = gm_u32(R(30) + 96);
    R(4) = GM_HA(D_80353A64);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = D_80353A64;
    ctx->ctr = R(12);
    ctx->lr = 0x8003A784u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = 1;
}

/* 0x8003A7B0 daEnShell_c::hitCallback_Ice (vtable slot 75 (daEnShell_c's, NSMBW-Decomp's order)):
 * calls daPyMng_c::getPlayer, fBase_c::search, fn_8012E510,
 * dEn_c::collisionCat2_IceBall_15_YoshiIce; virtual calls; a 32-byte frame */
static void shell_hitCallback_Ice(GM_CTX) {
    I2_FN(0x8003A7B0u);
    R(0) = gm_u32(R(3) + 1168);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    if (CMPS(R(0), 0) == 0) {
        R(4) = gm_u32(R(5) + 4);
        LFS(0, F_0_B5B0);
        LFS(1, R(4) + 232);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            R(0) = 1;
            gm_set_u8(R(3) + 1152, R(0));
        } else {
            R(0) = 0;
            gm_set_u8(R(3) + 1152, R(0));
        }
        NV_R(31, 0);
        for (;;) {
            R(3) = R(31);
            BL(0x8003A81Cu, hle_getPlayer__9daPyMng_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(30, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(3) + 10872);
                BL(0x8003A830u, hle_search__7fBase_cFUi);
                if (CMPU(R(3), R(27)) == 0) {
                    R(3) = R(30);
                    R(4) = R(27);
                    BL(0x8003A844u, hle_fn_8012E510);
                    break;
                }
            }
            NV_R(31, R(31) + 1);
            if (CMPS(R(31), 4) < 0) {
                GM_LOOP();
            } else {
                break;
            }
        }
        R(0) = gm_u32(R(27) + 1916);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(27);
            R(4) = R(28);
            R(5) = R(29);
            BL(0x8003A898u, hle_collisionCat2_IceBall_15_YoshiIce__5dEn_cFP13ActivePhysicsP13ActivePhysics);
        } else {
            R(12) = gm_u32(R(27) + 96);
            R(4) = GM_HA(D_80358004);
            R(3) = R(27);
            R(12) = gm_u32(R(12) + 212);
            R(4) = D_80358004;
            ctx->ctr = R(12);
            ctx->lr = 0x8003A87Cu; ppc_call_indirect(ctx, base, ctx->ctr);
            R(0) = -1;
            gm_set_u8(R(27) + 909, R(0));
        }
        R(3) = 1;
    } else {
        R(3) = 1;
    }
    R(11) = R(1) + 32;
}

/* 0x8003A8C0 daEnShell_c::returnState_Ice (vtable slot 140 (daEnShell_c's, NSMBW-Decomp's order)):
 * calls dEn_c::_vf238; virtual calls */
static void shell_returnState_Ice(GM_CTX) {
    R(0) = gm_u32(R(3) + 1916);
    if (CMPS(R(0), 0) != 0) {
        hle__vf238__5dEn_cFv(ctx, base);
    } else {
        LFS(0, F_0_B5B0);
        R(0) = -1;
        gm_set_u8(R(3) + 909, R(0));
        R(4) = GM_HA(D_803539E4);
        R(4) = D_803539E4;
        STFS(R(3) + 232, 0);
        STFS(R(3) + 236, 0);
        STFS(R(3) + 240, 0);
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x8003A900 daEnShell_c::adjustCarryCc (NSMBW-Decomp's definition order): calls
 * Actor_GetVec3WithValuesAdded, dBc_c::checkWall; a 96-byte frame */
static void shell_adjustCarryCc(GM_CTX) {
    I2_FN(0x8003A900u);
    NV_R(30, R(3));
    R(4) = R(30);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
    R(3) = R(1) + 36;
    NV_R(31, rotl32(R(0), 1) & 0x1u);
    BL(0x8003A92Cu, hle_Actor_GetVec3WithValuesAdded);
    R(4) = R(30);
    R(3) = R(1) + 24;
    BL(0x8003A938u, hle_Actor_GetVec3WithValuesAdded);
    R(4) = R(30);
    R(3) = R(1) + 12;
    BL(0x8003A944u, hle_Actor_GetVec3WithValuesAdded);
    R(3) = GM_HA(D_8042C1A0);
    LFS(5, R(1) + 20);
    R(3) = D_8042C1A0;
    LFS(4, R(1) + 28);
    R(3) = gm_u8(R(3) + R(31));
    R(0) = 0x43300000u;
    gm_set_u32(R(1) + 72, R(0));
    R(6) = rotl32(R(31), 2) & 0xFFFFFFFCu;
    R(0) = (uint32_t)(int8_t)R(3);
    R(5) = D_8042B650;
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(R(1) + 76, R(0));
    LFS(3, R(5) + R(6));
    R(3) = R(1) + 60;
    { uint32_t ea_ = D_I2F_SIGNED_B5D8; ctx->f[1].u = ld64(base, ea_); }
    R(4) = R(1) + 48;
    { uint32_t ea_ = (R(1) + 72); ctx->f[0].u = ld64(base, ea_); }
    R(5) = R(1) + 8;
    LFS(2, R(1) + 36);
    R(7) = 1;
    FS(1, F(0) - F(1));
    LFS(0, F_16_B5B8);
    FS(2, F(3) + F(2));
    STFS(R(1) + 64, 4);
    R(8) = 0;
    FS(1, F(0) * F(1));
    STFS(R(1) + 60, 2);
    LFS(0, F_0_B5B0);
    FS(1, F(2) + F(1));
    STFS(R(1) + 68, 5);
    STFS(R(1) + 52, 4);
    STFS(R(1) + 48, 1);
    STFS(R(1) + 56, 5);
    LFS(2, R(30) + 1956);
    LFS(1, R(30) + 1952);
    LFS(4, R(30) + 1964);
    LFS(3, R(30) + 1960);
    STFS(R(30) + 356, 1);
    STFS(R(30) + 360, 2);
    STFS(R(30) + 364, 3);
    STFS(R(30) + 368, 4);
    STFS(R(1) + 8, 0);
    R(6) = gm_u8(R(30) + 911);
    BL(0x8003A9F4u, hle_checkWall__5dBc_cFPC7mVec3_cPC7mVec3_cPfUcUcPP8dActor_c);
    if (CMPS(R(3), 0) != 0) {
        LFS(4, R(1) + 60);
        LFS(1, R(1) + 8);
        LFS(0, F_8_B600);
        FS(2, F(4) - F(1));
        LFS(3, F_0_5_B614);
        FS(4, F(4) + F(1));
        LFS(1, R(30) + 172);
        STFS(R(30) + 360, 0);
        FS(2, F(3) * F(2));
        FS(3, F(3) * F(4));
        STFS(R(30) + 368, 0);
        ctx->f[2].u = ctx->f[2].u & ~0x8000000000000000ull;
        FS(0, F(3) - F(1));
        F(1) = frsp(F(2));
        STFS(R(30) + 356, 0);
        STFS(R(30) + 364, 1);
    }
}

/* 0x8003AA60 daEnShell_c::checkSleep (vtable slot 177 (daEnShell_c's, NSMBW-Decomp's order)): calls
 * nw4r::math::SinFIdx, nw4r::math::CosFIdx; virtual calls; a 64-byte frame */
static void shell_checkSleep(GM_CTX) {
    I2_FN(0x8003AA60u);
    NV_R(31, R(3));
    R(4) = gm_u16(R(3) + 1986);
    if (CMPS(R(4), 0) == 0) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 580);
        ctx->ctr = R(12);
        ctx->lr = 0x8003AAA8u; ppc_call_indirect(ctx, base, ctx->ctr);
        if (CMPS(R(3), 0) == 0) {
            R(3) = gm_u16(R(31) + 1984);
            R(0) = R(3) - 1;
            gm_set_u16(R(31) + 1984, R(0));
            R(0) = R(0) & 0xFFFFu;
            if (CMPU(R(0), 0x60u) < 0) {
                R(3) = (uint32_t)(int16_t)gm_u16(R(31) + 1976);
                R(4) = R(1) + 10;
                R(0) = R(3) + 7424;
                gm_set_u16(R(31) + 1976, R(0));
                gm_set_u16(R(1) + 10, R(0));
                { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
                LFS(0, F_0_00390625_B658);
                FS(1, F(0) * F(1));
                BL(0x8003AAF4u, hle_SinFIdx__Q24nw4r4mathFf);
                R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 1976);
                R(3) = R(1) + 8;
                gm_set_u16(R(1) + 8, R(0));
                ctx->f[31].u = ctx->f[1].u;
                { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
                LFS(0, F_0_00390625_B658);
                FS(1, F(0) * F(1));
                BL(0x8003AB14u, hle_CosFIdx__Q24nw4r4mathFf);
                LFS(0, F_2560);
                R(0) = gm_u16(R(31) + 1984);
                FS(2, F(0) * F(31));
                FS(0, F(0) * F(1));
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                ctx->f[1].u = fctiw_bits(F(2), 1);
                ctx->f[0].u = fctiw_bits(F(0), 1);
                { uint32_t ea_ = (R(1) + 16); st64(base, ea_, ctx->f[1].u); }
                { uint32_t ea_ = (R(1) + 24); st64(base, ea_, ctx->f[0].u); }
                R(3) = gm_u32(R(1) + 20);
                R(0) = gm_u32(R(1) + 28);
                gm_set_u16(R(31) + 1978, R(3));
                gm_set_u16(R(31) + 1982, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = 0;
                    gm_set_u16(R(31) + 1978, R(0));
                    R(3) = 1;
                    gm_set_u16(R(31) + 1982, R(0));
                    return;
                }
            }
            R(3) = 0;
        } else {
            R(3) = 0;
        }
    } else {
        R(0) = R(4) - 1;
        gm_set_u16(R(3) + 1986, R(0));
        R(3) = 0;
    }
}

/* 0x8003AB80 daEnShell_c::setSpinLiftUpActor (vtable slot 28 (daEnShell_c's, NSMBW-Decomp's
 * order)): virtual calls; a 16-byte frame */
static void shell_setSpinLiftUpActor(GM_CTX) {
    I2_FN(0x8003AB80u);
    NV_R(31, R(3));
    R(3) = R(4);
    R(12) = gm_u32(R(4) + 96);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    ctx->lr = 0x8003ABA8u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = gm_u8(R(3) + 0);
    R(4) = GM_HA(D_80353A24);
    LFS(0, F_0_B5B0);
    R(3) = R(31);
    R(0) = (uint32_t)(int8_t)R(0);
    gm_set_u32(R(31) + 1992, R(0));
    R(4) = D_80353A24;
    gm_set_u8(R(31) + 909, R(0));
    STFS(R(31) + 1932, 0);
    STFS(R(31) + 1936, 0);
    STFS(R(31) + 1940, 0);
    R(12) = gm_u32(R(31) + 96);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    ctx->lr = 0x8003ABE4u; ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x8003AC00 daEnShell_c::hasamiCheck (NSMBW-Decomp's definition order): calls dBc_c::isFoot; a
 * 16-byte frame */
static void shell_hasamiCheck(GM_CTX) {
    I2_FN(0x8003AC00u);
    NV_R(31, R(3));
    R(4) = gm_u8(R(3) + 842);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(5) = gm_u32(R(3) + 628);
            R(0) = R(5) & 0x15u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(5) & 0x100u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(3) = 1;
                    return;
                }
            }
        }
        R(0) = R(4) & 0x2u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(5) = gm_u32(R(3) + 628);
            R(0) = R(5) & 0x2Au;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(5) & 0x100u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(3) = 1;
                    return;
                }
            }
        }
        R(0) = R(4) & 0x8u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(3) + 492;
            BL(0x8003AC78u, hle_isFoot__5dBc_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(3) = 1;
                return;
            }
        }
        R(0) = gm_u8(R(31) + 842);
        R(0) = R(0) & 0x4u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + 628);
            R(0) = R(0) & 0x3C000000u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(31) + 628);
                R(0) = R(0) & 0x40000000u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(3) = 1;
                    return;
                }
            }
        }
    }
    R(3) = 0;
}

/* 0x8003ACD0 daEnShell_c::setDeathInfo_Hasami (NSMBW-Decomp's definition order): calls fn_800954D0,
 * dAudio::cvtSndObjctPos, SndObjctCmnEmy::startSound; virtual calls; a 96-byte frame */
static void shell_setDeathInfo_Hasami(GM_CTX) {
    I2_FN(0x8003ACD0u);
    LFS(0, F_0_B5B0);
    NV_R(31, R(3));
    LFS(3, R(3) + 172);
    LFS(1, R(3) + 184);
    FS(1, F(3) - F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    LFS(2, R(3) + 176);
    LFS(1, R(3) + 212);
    R(0) = rotl32(R(0), 3) & 0x1u;
    LFS(0, F_5500_B5E8);
    R(0) = cntlzw(R(0));
    FS(1, F(2) + F(1));
    STFS(R(1) + 16, 3);
    NV_R(29, rotl32(R(0), 27) & 0xFFu);
    R(4) = R(1) + 24;
    STFS(R(1) + 20, 1);
    STFS(R(1) + 24, 3);
    STFS(R(1) + 28, 1);
    STFS(R(1) + 32, 0);
    BL(0x8003AD40u, hle_fn_800954D0);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    ctx->lr = 0x8003AD54u; ppc_call_indirect(ctx, base, ctx->ctr);
    NV_R(30, gm_u32(D_AUDIO_G_P_SND_OBJ_EMY));
    R(3) = R(1) + 8;
    R(4) = R(31) + 172;
    BL(0x8003AD64u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(30);
    R(5) = R(1) + 8;
    R(4) = 379;
    R(6) = 0;
    BL(0x8003AD78u, hle_startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul);
    R(8) = GM_HA(D_802EE770);
    R(4) = GM_HA(D_8042C1B0);
    R(8) = D_802EE770;
    LFS(2, F_3_9);
    R(0) = gm_u32(R(8) + 28);
    R(3) = 1;
    gm_set_u32(R(1) + 68, R(0));
    R(0) = rotl32(R(29), 2) & 0x3FCu;
    R(4) = D_8042C1B0;
    R(7) = gm_u32(R(8) + 16);
    R(6) = gm_u32(R(8) + 20);
    R(5) = gm_u32(R(8) + 24);
    LFS(3, R(4) + R(0));
    LFS(1, F_M4_C2D8);
    LFS(0, F_M0_24375);
    R(0) = gm_u8(R(1) + 69);
    R(11) = gm_u32(R(8) + 0);
    R(10) = gm_u32(R(8) + 4);
    R(9) = gm_u32(R(8) + 8);
    R(8) = gm_u32(R(8) + 12);
    gm_set_u32(R(1) + 44, R(10));
    gm_set_u32(R(1) + 40, R(11));
    gm_set_u32(R(1) + 48, R(9));
    gm_set_u32(R(1) + 52, R(8));
    gm_set_u8(R(31) + 1074, R(3));
    STFS(R(31) + 1044, 3);
    STFS(R(31) + 1048, 2);
    STFS(R(31) + 1052, 1);
    STFS(R(31) + 1056, 0);
    gm_set_u32(R(31) + 1060, R(7));
    gm_set_u32(R(31) + 1064, R(6));
    gm_set_u32(R(31) + 1068, R(5));
    gm_set_u8(R(31) + 1072, R(29));
    gm_set_u8(R(31) + 1073, R(0));
    gm_set_u8(R(1) + 68, R(29));
    gm_set_u32(R(1) + 56, R(7));
    gm_set_u32(R(1) + 60, R(6));
    gm_set_u32(R(1) + 64, R(5));
    STFS(R(1) + 40, 3);
    STFS(R(1) + 44, 2);
    STFS(R(1) + 48, 1);
    STFS(R(1) + 52, 0);
}

/* 0x8003AE40 daEnShell_c::initializeState_Sleep (vtable slot 161, its StateID): calls fn_80065CB0;
 * a 16-byte frame */
static void shell_initializeState_Sleep(GM_CTX) {
    I2_FN(0x8003AE40u);
    LFS(1, F_M4_B660);
    R(0) = 511;
    LFS(0, F_M0_1875_B664);
    NV_R(31, R(3));
    gm_set_u16(R(3) + 1984, R(0));
    STFS(R(3) + 248, 1);
    STFS(R(3) + 276, 0);
    BL(0x8003AE70u, hle_fn_80065CB0);
    R(0) = gm_u32(R(31) + 380);
    R(3) = 0;
    gm_set_u32(R(31) + 1916, R(3));
    R(0) = R(0) | 0x40000u;
    gm_set_u32(R(31) + 380, R(0));
    gm_set_u16(R(31) + 1976, R(3));
    gm_set_u16(R(31) + 1978, R(3));
    gm_set_u16(R(31) + 1980, R(3));
    gm_set_u16(R(31) + 1982, R(3));
}

/* 0x8003AEB0 daEnShell_c::finalizeState_Sleep (vtable slot 163, its StateID): a leaf */
static void shell_finalizeState_Sleep(GM_CTX) {
    R(5) = gm_u32(R(3) + 380);
    R(0) = 0;
    R(4) = gm_u32(R(3) + 288);
    R(5) = R(5) & 0xFFFBFFFFu;
    gm_set_u32(R(3) + 380, R(5));
    R(4) = R(4) & 0xFFFFFFFBu;
    gm_set_u32(R(3) + 288, R(4));
    gm_set_u32(R(3) + 308, R(0));
}

/* 0x8003AEE0 daEnShell_c::executeState_Sleep (vtable slot 162, its StateID): calls HandleYSpeed,
 * doSpriteMovement, SomeStrangeModification, dEn_c::stuffRelatingToCollisions; virtual calls; a
 * 16-byte frame */
static void shell_executeState_Sleep(GM_CTX) {
    I2_FN(0x8003AEE0u);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 1988);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 840);
        R(4) = gm_u16(R(3) + 256);
        if (CMPS(R(0), 0) == 0) {
            R(4) = R(4) + 2048;
            R(0) = R(4) & 0xFFFFu;
            if (CMPU(R(0), 0x8000u) > 0) {
                R(4) = 0x10000u;
                R(4) = R(4) - 32768;
            }
        } else {
            R(4) = R(4) - 2048;
            R(0) = R(4) & 0xFFFFu;
            if (CMPU(R(0), 0x8000u) < 0) {
                R(4) = 0x10000u;
                R(4) = R(4) - 32768;
            }
        }
        gm_set_u16(R(3) + 256, R(4));
    }
    R(3) = R(30);
    BL(0x8003AF54u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x8003AF5Cu, hle_doSpriteMovement);
    R(3) = R(30);
    BL(0x8003AF64u, hle_SomeStrangeModification);
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        LFS(2, F_0_5_B614);
        R(3) = R(30);
        LFS(1, F_0_1875_B668);
        ctx->f[3].u = ctx->f[2].u;
        BL(0x8003AF84u, hle_stuffRelatingToCollisions__5dEn_cFfff);
    }
    R(0) = R(31) & 0x2u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, F_0_B5B0);
        STFS(R(30) + 236, 0);
    }
    R(0) = R(31) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, F_0_B5B0);
        STFS(R(30) + 232, 0);
    }
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 716);
    ctx->ctr = R(12);
    ctx->lr = 0x8003AFB8u; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(30) + 1988);
        if (CMPS(R(0), 0) == 0) {
            R(12) = gm_u32(R(30) + 96);
            R(4) = GM_HA(D_80353AA4);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = D_80353AA4;
            ctx->ctr = R(12);
            ctx->lr = 0x8003B008u; ppc_call_indirect(ctx, base, ctx->ctr);
        } else {
            R(12) = gm_u32(R(30) + 96);
            R(4) = GM_HA(D_80353AE4);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = D_80353AE4;
            ctx->ctr = R(12);
            ctx->lr = 0x8003AFE8u; ppc_call_indirect(ctx, base, ctx->ctr);
        }
    }
}

/* 0x8003B020 daEnShell_c::initializeState_Carry (vtable slot 158, its StateID): calls
 * daPyMng_c::getPlayer, dRc_c::setRide; a 16-byte frame */
static void shell_initializeState_Carry(GM_CTX) {
    I2_FN(0x8003B020u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1992);
    gm_set_u8(R(3) + 909, R(0));
    R(3) = R(0) & 0xFFu;
    R(3) = (uint32_t)(int8_t)R(3);
    BL(0x8003B048u, hle_getPlayer__9daPyMng_cFi);
    R(0) = gm_u8(R(3) + 4149);
    if (CMPU(R(0), 0x1u) != 0) {
        R(0) = 1;
        gm_set_u8(R(31) + 913, R(0));
    } else {
        R(0) = 0;
        gm_set_u8(R(31) + 913, R(0));
    }
    R(4) = GM_HA(D_8042BB18);
    R(0) = gm_u8(R(31) + 913);
    R(4) = D_8042BB18;
    LFS(0, R(31) + 356);
    R(0) = gm_u8(R(4) + R(0));
    LFS(1, R(31) + 360);
    LFS(2, R(31) + 364);
    LFS(3, R(31) + 368);
    gm_set_u8(R(31) + 487, R(0));
    gm_set_u8(R(31) + 721, R(0));
    STFS(R(31) + 1952, 0);
    STFS(R(31) + 1956, 1);
    STFS(R(31) + 1960, 2);
    STFS(R(31) + 1964, 3);
    R(0) = gm_u32(R(3) + 4240);
    if (CMPS(R(0), 3) != 0) {
        if (CMPS(R(0), 0) != 0) {
            LFS(3, F_0_B5B0);
            LFS(2, F_5);
            LFS(1, F_7);
            LFS(0, F_9);
            STFS(R(31) + 356, 3);
            STFS(R(31) + 360, 2);
            STFS(R(31) + 364, 1);
            STFS(R(31) + 368, 0);
        }
    }
    R(4) = gm_u32(R(31) + 376);
    R(0) = 9;
    gm_set_u8(R(31) + 373, R(0));
    R(3) = R(31) + 732;
    R(0) = R(4) | 0x80u;
    R(4) = 0;
    gm_set_u32(R(31) + 376, R(0));
    BL(0x8003B0F4u, hle_setRide__5dRc_cFP11dRide_ctr_c);
    R(0) = gm_u16(R(31) + 1984);
    if (CMPU(R(0), 0x60u) > 0) {
        gm_set_u16(R(31) + 1986, R(0));
    }
    R(0) = 0;
    gm_set_u32(R(31) + 1916, R(0));
    gm_set_u16(R(31) + 1976, R(0));
    gm_set_u16(R(31) + 1978, R(0));
    gm_set_u16(R(31) + 1980, R(0));
    gm_set_u16(R(31) + 1982, R(0));
    gm_set_u8(R(31) + 1116, R(0));
}

/* 0x8003B140 daEnShell_c::finalizeState_Carry (vtable slot 160, its StateID): calls
 * daPyMng_c::getPlayer, fn_8012E510, dRc_c::setRide; a 16-byte frame */
static void shell_finalizeState_Carry(GM_CTX) {
    I2_FN(0x8003B140u);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1992);
    BL(0x8003B160u, hle_getPlayer__9daPyMng_cFi);
    R(4) = R(30);
    BL(0x8003B168u, hle_fn_8012E510);
    R(0) = gm_u32(R(30) + 376);
    NV_R(31, 0);
    LFS(1, R(30) + 1956);
    R(3) = R(30) + 732;
    LFS(0, R(30) + 1952);
    R(0) = R(0) & 0xFFFFFF7Fu;
    LFS(3, R(30) + 1964);
    R(4) = 0;
    LFS(2, R(30) + 1960);
    STFS(R(30) + 356, 0);
    STFS(R(30) + 360, 1);
    STFS(R(30) + 364, 2);
    STFS(R(30) + 368, 3);
    gm_set_u32(R(30) + 376, R(0));
    gm_set_u8(R(30) + 373, R(31));
    BL(0x8003B1A8u, hle_setRide__5dRc_cFP11dRide_ctr_c);
    LFS(1, R(30) + 180);
    LFS(0, F_0_B5B0);
    R(0) = gm_u32(R(30) + 300);
    cr_fcmp(ctx, 0, F(1), F(0));
    gm_set_u32(R(30) + 628, R(31));
    R(0) = R(0) & 0xFFFFFFFCu;
    gm_set_u32(R(30) + 300, R(0));
    gm_set_u16(R(30) + 1986, R(31));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u8(R(30) + 913, R(0));
    } else {
        gm_set_u8(R(30) + 913, R(31));
    }
}

/* 0x8003B200 daEnShell_c::executeState_Carry (vtable slot 159, its StateID): calls
 * daPyMng_c::getPlayer, fn_800963B0, daEnShell_c::setDeathInfo_CarryBgIn,
 * daEnShell_c::setSlideThrowSpeed, daEnShell_c::adjustCarryCc; virtual calls; a 32-byte frame */
static void shell_executeState_Carry(GM_CTX) {
    I2_FN(0x8003B200u);
    NV_R(31, GM_HA(D_803539D8));
    NV_R(31, D_803539D8);
    NV_R(29, R(3));
    R(3) = gm_u32(R(3) + 1992);
    BL(0x8003B22Cu, hle_getPlayer__9daPyMng_cFi);
    R(0) = gm_u32(R(29) + 300);
    NV_R(30, R(3));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 716);
        ctx->ctr = R(12);
        ctx->lr = 0x8003B334u; ppc_call_indirect(ctx, base, ctx->ctr);
        if (CMPS(R(3), 0) == 0) {
            R(0) = (uint32_t)(int16_t)gm_u16(R(30) + 258);
            R(3) = R(29);
            gm_set_u16(R(29) + 258, R(0));
            BL(0x8003B3B8u, hle_fn_8003A900);
        } else {
            R(0) = gm_u8(R(30) + 840);
            R(3) = R(29);
            gm_set_u8(R(29) + 840, R(0));
            BL(0x8003B34Cu, hle_fn_800963B0);
            if (CMPS(R(3), 0) == 0) {
                R(0) = gm_u8(R(29) + 1988);
                if (CMPS(R(0), 0) == 0) {
                    R(12) = gm_u32(R(29) + 96);
                    R(3) = R(29);
                    R(4) = R(31) + 204;
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    ctx->lr = 0x8003B3A4u; ppc_call_indirect(ctx, base, ctx->ctr);
                } else {
                    R(12) = gm_u32(R(29) + 96);
                    R(3) = R(29);
                    R(4) = R(31) + 268;
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    ctx->lr = 0x8003B388u; ppc_call_indirect(ctx, base, ctx->ctr);
                }
            } else {
                R(3) = R(29);
                R(4) = R(30);
                BL(0x8003B360u, hle_fn_8003A490);
            }
        }
    } else {
        R(0) = gm_u8(R(29) + 304);
        R(4) = GM_HA(D_8042C1A4);
        gm_set_u8(R(29) + 840, R(0));
        R(4) = D_8042C1A4;
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(3) = R(29);
        R(0) = (uint32_t)(int16_t)gm_u16(R(4) + R(0));
        gm_set_u16(R(29) + 258, R(0));
        BL(0x8003B260u, hle_fn_800963B0);
        if (CMPS(R(3), 0) == 0) {
            R(4) = gm_u8(R(29) + 840);
            R(0) = 21;
            R(3) = gm_u32(R(29) + 628);
            { uint32_t s_ = R(4) & 63; R(0) = s_ > 31 ? 0 : R(0) << s_; }
            R(0) = R(3) &R(0);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = GM_HA(D_8042C1A0);
                R(0) = 0x43300000u;
                R(3) = D_8042C1A0;
                gm_set_u32(R(1) + 8, R(0));
                R(0) = gm_u8(R(3) + R(4));
                { uint32_t ea_ = D_I2F_SIGNED_B5D8; ctx->f[3].u = ld64(base, ea_); }
                R(0) = (uint32_t)(int8_t)R(0);
                LFS(1, F_6_B5CC);
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(R(1) + 12, R(0));
                LFS(0, R(29) + 172);
                { uint32_t ea_ = (R(1) + 8); ctx->f[2].u = ld64(base, ea_); }
                FS(2, F(2) - F(3));
                FS(1, F(1) * F(2));
                FS(0, F(0) + F(1));
                STFS(R(29) + 172, 0);
            }
            R(0) = gm_u32(R(29) + 300);
            R(0) = R(0) & 0x2u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(29) + 96);
                R(3) = R(29);
                R(4) = R(31) + 12;
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                ctx->lr = 0x8003B31Cu; ppc_call_indirect(ctx, base, ctx->ctr);
            } else {
                R(3) = R(29);
                R(4) = R(30);
                BL(0x8003B2E8u, hle_fn_8003A240);
                R(12) = gm_u32(R(29) + 96);
                R(3) = R(29);
                R(4) = R(31) + 140;
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                ctx->lr = 0x8003B300u; ppc_call_indirect(ctx, base, ctx->ctr);
            }
        } else {
            R(3) = R(29);
            R(4) = R(30);
            BL(0x8003B274u, hle_fn_8003A490);
        }
    }
}

/* 0x8003B3E0 daEnShell_c::initializeState_Slide (vtable slot 164, its StateID): calls
 * daPyMng_c::getPlayer, daEnShell_c::checkMugenCombo, __nw__FUl, dBc_c::isFoot, dBc_c::set; virtual
 * calls; a 32-byte frame */
static void shell_initializeState_Slide(GM_CTX) {
    I2_FN(0x8003B3E0u);
    R(6) = 1;
    R(5) = -12288;
    R(4) = 8192;
    R(0) = 0;
    NV_R(31, R(3));
    R(7) = gm_u8(R(3) + 909);
    gm_set_u32(R(3) + 1600, R(6));
    cr_cmp_u(ctx, 0, R(7), 0x3u);
    gm_set_u32(R(3) + 1604, R(5));
    gm_set_u32(R(3) + 1608, R(4));
    gm_set_u32(R(3) + 1612, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(3) = (uint32_t)(int8_t)R(7);
        BL(0x8003B42Cu, hle_getPlayer__9daPyMng_cFi);
        R(0) = gm_u8(R(3) + 487);
        NV_R(30, R(3));
        gm_set_u8(R(31) + 487, R(0));
        R(4) = R(30);
        R(0) = gm_u8(R(3) + 487);
        R(3) = R(31);
        gm_set_u8(R(31) + 721, R(0));
        BL(0x8003B44Cu, hle_fn_80039880);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        gm_set_u32(R(31) + 1996, R(3));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(30) + 492;
            BL(0x8003B560u, hle_isFoot__5dBc_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u8(R(31) + 909);
                R(4) = 10;
                R(0) = (uint32_t)(int8_t)R(0);
                R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                R(3) = R(31) + R(0);
                gm_set_u16(R(3) + 1284, R(4));
            } else {
                R(0) = gm_u8(R(31) + 909);
                R(4) = 18;
                R(0) = (uint32_t)(int8_t)R(0);
                R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                R(3) = R(31) + R(0);
                gm_set_u16(R(3) + 1284, R(4));
            }
        } else {
            LFS(0, F_0_B5B0);
            STFS(R(31) + 2000, 0);
            R(0) = gm_u32(R(30) + 4240);
            if (CMPS(R(0), 0) != 0) {
                R(3) = GM_HA(D_8042C1A0);
                R(4) = gm_u8(R(31) + 840);
                R(3) = D_8042C1A0;
                R(0) = 0x43300000u;
                R(4) = gm_u8(R(3) + R(4));
                R(3) = GM_HA(D_802EE700);
                gm_set_u32(R(1) + 8, R(0));
                R(3) = D_802EE700;
                R(0) = (uint32_t)(int8_t)R(4);
                { uint32_t ea_ = D_I2F_SIGNED_B5D8; ctx->f[2].u = ld64(base, ea_); }
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(R(1) + 12, R(0));
                LFS(0, R(3) + 4);
                { uint32_t ea_ = (R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
                FS(1, F(1) - F(2));
                FS(0, F(1) * F(0));
                STFS(R(31) + 232, 0);
            } else {
                R(3) = GM_HA(D_8042C1A0);
                R(4) = gm_u8(R(31) + 840);
                R(3) = D_8042C1A0;
                R(0) = 0x43300000u;
                R(4) = gm_u8(R(3) + R(4));
                R(3) = GM_HA(D_802EE700);
                gm_set_u32(R(1) + 8, R(0));
                R(3) = D_802EE700;
                R(0) = (uint32_t)(int8_t)R(4);
                { uint32_t ea_ = D_I2F_SIGNED_B5D8; ctx->f[2].u = ld64(base, ea_); }
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(R(1) + 12, R(0));
                LFS(0, R(3) + 8);
                { uint32_t ea_ = (R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
                FS(1, F(1) - F(2));
                FS(0, F(1) * F(0));
                STFS(R(31) + 232, 0);
            }
            R(0) = gm_u8(R(31) + 909);
            R(5) = 3;
            R(3) = 4;
            R(0) = (uint32_t)(int8_t)R(0);
            R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
            R(4) = R(31) + R(0);
            gm_set_u16(R(4) + 1284, R(5));
            BL(0x8003B518u, hle___nw__FUl);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(30, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = GM_HA(MUGEN_COMBO_FUMI_CHECK_C_VT);
                R(4) = MUGEN_COMBO_FUMI_CHECK_C_VT;
                gm_set_u32(R(3) + 0, R(4));
            }
            R(3) = gm_u32(R(31) + 1308);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(3) + 0);
                R(4) = 1;
                R(12) = gm_u32(R(12) + 8);
                ctx->ctr = R(12);
                ctx->lr = 0x8003B550u; ppc_call_indirect(ctx, base, ctx->ctr);
            }
            gm_set_u32(R(31) + 1308, R(30));
        }
        R(0) = gm_u32(R(31) + 1556);
        R(4) = gm_u32(R(31) + 1568);
        R(5) = R(0) | 0xC0000u;
        R(3) = gm_u32(R(31) + 1584);
        R(0) = gm_u32(R(31) + 1600);
        R(4) = R(4) | 0xC0000u;
        R(3) = R(3) | 0xC0000u;
        gm_set_u32(R(31) + 1556, R(5));
        R(0) = R(0) | 0xC0000u;
        gm_set_u32(R(31) + 1568, R(4));
        gm_set_u32(R(31) + 1584, R(3));
        gm_set_u32(R(31) + 1600, R(0));
    }
    R(0) = 0;
    gm_set_u32(R(31) + 1948, R(0));
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(31) + 916);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    ctx->lr = 0x8003B5E8u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(3) + 0);
    R(4) = GM_HA(D_80353A24);
    R(4) = D_80353A24;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x8003B600u; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 1;
        gm_set_u32(R(31) + 1948, R(0));
    }
    R(0) = gm_u32(R(31) + 1968);
    R(5) = 9;
    R(6) = gm_u32(R(31) + 376);
    R(4) = 0;
    R(3) = gm_u32(R(31) + 1556);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(0) = gm_u32(R(31) + 1584);
    R(6) = R(6) | 0xB0u;
    LFS(3, F_0_000976562);
    R(3) = R(3) | 0x900000u;
    LFS(2, F_M0_1875_B664);
    R(0) = R(0) | 0x900000u;
    LFS(4, R(31) + 232);
    LFS(1, F_M4_B660);
    LFS(0, F_0_B5B0);
    gm_set_u32(R(31) + 376, R(6));
    gm_set_u8(R(31) + 373, R(5));
    gm_set_u32(R(31) + 1916, R(4));
    STFS(R(31) + 284, 3);
    STFS(R(31) + 276, 2);
    STFS(R(31) + 244, 4);
    STFS(R(31) + 248, 1);
    STFS(R(31) + 252, 0);
    gm_set_u32(R(31) + 1556, R(3));
    gm_set_u32(R(31) + 1584, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) | 0x400u;
        R(0) = R(0) | 0x400u;
        gm_set_u32(R(31) + 1556, R(3));
        gm_set_u32(R(31) + 1584, R(0));
    }
    R(4) = R(31);
    R(3) = R(31) + 492;
    R(5) = R(31) + 1600;
    R(6) = R(31) + 1556;
    R(7) = R(31) + 1584;
    BL(0x8003B6A0u, hle_set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c);
    R(0) = gm_u8(R(31) + 1988);
    R(3) = 0;
    R(4) = gm_u8(R(31) + 909);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    gm_set_u8(R(31) + 644, R(4));
    gm_set_u16(R(31) + 1976, R(3));
    gm_set_u16(R(31) + 1978, R(3));
    gm_set_u16(R(31) + 1980, R(3));
    gm_set_u16(R(31) + 1982, R(3));
    if (CR_BIT(ctx, 2)) {
        gm_set_u16(R(31) + 256, R(3));
    } else {
        R(0) = -32768;
        gm_set_u16(R(31) + 256, R(0));
    }
}

/* 0x8003B6F0 daEnShell_c::finalizeState_Slide (vtable slot 166, its StateID): calls __nw__FUl,
 * fn_80065CB0, dBc_c::set; virtual calls; a 16-byte frame */
static void shell_finalizeState_Slide(GM_CTX) {
    I2_FN(0x8003B6F0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1996);
    if (CMPS(R(0), 0) == 0) {
        BL(0x8003B774u, hle_fn_80065CB0);
    } else {
        R(0) = gm_u8(R(3) + 840);
        R(4) = D_8042B678;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(0, R(4) + R(0));
        STFS(R(3) + 232, 0);
        R(3) = 4;
        BL(0x8003B730u, hle___nw__FUl);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = GM_HA(VT_80305C50);
            R(4) = VT_80305C50;
            gm_set_u32(R(3) + 0, R(4));
        }
        R(3) = gm_u32(R(31) + 1308);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(3) + 0);
            R(4) = 1;
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            ctx->lr = 0x8003B768u; ppc_call_indirect(ctx, base, ctx->ctr);
        }
        gm_set_u32(R(31) + 1308, R(30));
    }
    R(4) = gm_u32(R(31) + 1568);
    R(11) = 0;
    LFS(1, F_0_B5B0);
    R(5) = GM_HA(D_FB63FBFF);
    R(9) = R(4) & 0xFFF3FFFFu;
    R(3) = GM_HA(D_FF63FBFF);
    R(0) = gm_u32(R(31) + 1600);
    R(7) = -177;
    R(8) = gm_u32(R(31) + 376);
    R(5) = D_FB63FBFF;
    R(6) = gm_u32(R(31) + 1556);
    R(0) = R(0) & 0xFFF3FFFFu;
    LFS(0, F_M4_B660);
    R(7) = R(8) &R(7);
    R(10) = R(6) &R(5);
    gm_set_u32(R(31) + 376, R(7));
    R(4) = gm_u32(R(31) + 1584);
    R(3) = D_FF63FBFF;
    gm_set_u32(R(31) + 1996, R(11));
    R(5) = R(31) + 1568;
    R(8) = R(4) &R(3);
    R(4) = R(31);
    gm_set_u8(R(31) + 373, R(11));
    R(3) = R(31) + 492;
    R(6) = R(31) + 1556;
    R(7) = R(31) + 1584;
    STFS(R(31) + 284, 1);
    STFS(R(31) + 244, 1);
    STFS(R(31) + 248, 0);
    STFS(R(31) + 252, 1);
    gm_set_u32(R(31) + 1556, R(10));
    gm_set_u32(R(31) + 1568, R(9));
    gm_set_u32(R(31) + 1584, R(8));
    gm_set_u32(R(31) + 1600, R(0));
    BL(0x8003B800u, hle_set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c);
    R(0) = -1;
    gm_set_u8(R(31) + 644, R(0));
    gm_set_u8(R(31) + 909, R(0));
}

/* 0x8003B830 daEnShell_c::executeState_Slide (vtable slot 165, its StateID): calls HandleXSpeed,
 * HandleYSpeed, doSpriteMovement, daEnShell_c::slideSpin, fn_80097050, fn_80096F60,
 * dBc_c::checkHead, daPyMng_c::getPlayer, dBc_c::isFoot, dBc_c::getFootAttr,
 * ActivePhysics::removeFromList, dBc_c::checkGround, dBc_c::getUnitKind,
 * Actor_GetVec3WithValuesAdded, dAudio::cvtSndObjctPos, SndObjctCmnEmy::startSound; virtual calls;
 * a 64-byte frame */
static void shell_executeState_Slide(GM_CTX) {
    I2_FN(0x8003B830u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 780);
    R(0) = R(0) & 0xF7u;
    CR0(ctx, R(0));
    gm_set_u8(R(3) + 780, R(0));
    BL(0x8003B854u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x8003B85Cu, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x8003B864u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x8003B86Cu, hle_fn_8003A3A0);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 760);
    ctx->ctr = R(12);
    ctx->lr = 0x8003B880u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = gm_u32(R(31) + 1972);
    if (CMPS(R(0), 0) == 0) {
        R(3) = gm_u32(R(31) + 1556);
        R(0) = gm_u32(R(31) + 1584);
        R(3) = R(3) & 0xFFFFFBFFu;
        gm_set_u32(R(31) + 1556, R(3));
        R(0) = R(0) & 0xFFFFFBFFu;
        gm_set_u32(R(31) + 1584, R(0));
    }
    R(3) = R(31);
    BL(0x8003B8ACu, hle_fn_80097050);
    R(3) = R(31);
    BL(0x8003B8B4u, hle_fn_80096F60);
    R(4) = gm_u32(R(31) + 628);
    R(3) = R(31) + 492;
    BL(0x8003B8C0u, hle_checkHead__5dBc_cFUl);
    R(0) = gm_u32(R(31) + 1996);
    if (CMPS(R(0), 0) != 0) {
        LFS(1, R(31) + 232);
        LFS(0, R(31) + 2000);
        ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
        LFS(2, F_14);
        F(1) = frsp(F(1));
        FS(0, F(0) + F(1));
        STFS(R(31) + 2000, 0);
        ctx->f[0].u = ctx->f[0].u & ~0x8000000000000000ull;
        F(0) = frsp(F(0));
        cr_fcmp(ctx, 0, F(0), F(2));
        if (!CR_BIT(ctx, 1)) {
            R(3) = gm_u8(R(31) + 909);
            R(3) = (uint32_t)(int8_t)R(3);
            BL(0x8003B944u, hle_getPlayer__9daPyMng_cFi);
            R(0) = gm_u32(R(3) + 4308);
            R(0) = R(0) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(5) = gm_u8(R(31) + 840);
                R(4) = 0;
                R(0) = gm_u8(R(31) + 909);
                R(3) = STR_8042B5A8;
                R(5) = rotl32(R(5), 2) & 0xFFFFFFFCu;
                LFS(1, F_0_15);
                R(0) = (uint32_t)(int8_t)R(0);
                LFS(0, R(3) + R(5));
                R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                STFS(R(31) + 284, 1);
                R(3) = R(31) + R(0);
                STFS(R(31) + 244, 0);
                R(0) = 16;
                gm_set_u32(R(31) + 1996, R(4));
                gm_set_u16(R(3) + 1284, R(0));
            }
        } else {
            R(0) = gm_u8(R(31) + 909);
            R(5) = 16;
            LFS(0, F_0_15);
            R(3) = STR_8042B5A8;
            R(0) = (uint32_t)(int8_t)R(0);
            STFS(R(31) + 284, 0);
            R(4) = rotl32(R(0), 1) & 0xFFFFFFFEu;
            R(4) = R(31) + R(4);
            R(0) = 0;
            gm_set_u16(R(4) + 1284, R(5));
            R(4) = gm_u8(R(31) + 840);
            gm_set_u32(R(31) + 1996, R(0));
            R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            LFS(0, R(3) + R(0));
            STFS(R(31) + 244, 0);
        }
    }
    R(3) = R(31) + 492;
    BL(0x8003B994u, hle_isFoot__5dBc_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u32(R(31) + 1948);
        if (CMPS(R(0), 0) != 0) {
            LFS(1, F_6_B5CC);
            R(3) = R(1) + 36;
            LFS(0, R(31) + 176);
            R(4) = R(1) + 8;
            LFS(3, R(31) + 180);
            R(6) = 1;
            LFS(2, R(31) + 172);
            FS(0, F(1) + F(0));
            STFS(R(1) + 36, 2);
            R(7) = -1;
            STFS(R(1) + 40, 0);
            STFS(R(1) + 44, 3);
            R(5) = gm_u8(R(31) + 911);
            BL(0x8003BA2Cu, hle_checkGround__5dBc_cFPC7mVec3_cPfUcUcSc);
            if (CMPS(R(3), 0) != 0) {
                LFS(1, R(31) + 176);
                LFS(0, R(1) + 8);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 0)) {
                    LFS(0, F_1_B5C4);
                    R(0) = 0;
                    gm_set_u32(R(31) + 1948, R(0));
                    FS(2, F(1) - F(0));
                    LFS(1, R(31) + 172);
                    gm_set_u32(R(31) + 336, R(0));
                    R(3) = gm_u8(R(31) + 911);
                    BL(0x8003BA64u, hle_getUnitKind__5dBc_cFffUc);
                    R(0) = rotl32(R(3), 16) & 0xFFu;
                    if (CMPU(R(0), 0x8u) != 0) {
                        LFS(1, R(1) + 8);
                        LFS(0, R(1) + 40);
                        cr_fcmp(ctx, 0, F(1), F(0));
                        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                        if (CR_BIT(ctx, 2)) {
                            STFS(R(31) + 176, 1);
                        }
                    }
                }
            }
        }
        R(0) = gm_u32(R(31) + 628);
        R(0) = R(0) & 0x3C000000u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            LFS(0, F_M0_625);
            STFS(R(31) + 236, 0);
        }
    } else {
        LFS(1, F_M0_1875_B664);
        R(0) = 0;
        LFS(0, F_0_B5B0);
        R(3) = R(31) + 492;
        STFS(R(31) + 276, 1);
        STFS(R(31) + 236, 0);
        gm_set_u32(R(31) + 1948, R(0));
        gm_set_u32(R(31) + 336, R(0));
        BL(0x8003B9C0u, hle_getFootAttr__5dBc_cFv);
        R(0) = R(3) & 0xFFFFu;
        if (CMPU(R(0), 0x3u) == 0) {
            R(3) = R(31) + 328;
            BL(0x8003B9D4u, hle_removeFromList__13ActivePhysicsFv);
            LFS(1, R(31) + 176);
            LFS(0, F_0_25_B684);
            FS(0, F(1) - F(0));
            STFS(R(31) + 176, 0);
        }
    }
    R(3) = gm_u8(R(31) + 840);
    R(0) = 21;
    R(4) = gm_u32(R(31) + 628);
    { uint32_t s_ = R(3) & 63; R(0) = s_ > 31 ? 0 : R(0) << s_; }
    R(0) = R(4) &R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 232);
        R(0) = R(3) ^ 0x1u;
        LFS(2, R(31) + 244);
        R(4) = R(31);
        ctx->f[3].u = ctx->f[0].u ^ 0x8000000000000000ull;
        LFS(1, R(31) + 236);
        LFS(0, F_0_8125_B68C);
        ctx->f[2].u = ctx->f[2].u ^ 0x8000000000000000ull;
        gm_set_u8(R(31) + 840, R(0));
        R(3) = R(1) + 24;
        FS(0, F(1) - F(0));
        STFS(R(31) + 232, 3);
        STFS(R(31) + 244, 2);
        STFS(R(31) + 236, 0);
        BL(0x8003BAF0u, hle_Actor_GetVec3WithValuesAdded);
        NV_R(31, gm_u32(D_AUDIO_G_P_SND_OBJ_EMY));
        R(3) = R(1) + 16;
        R(4) = R(1) + 24;
        BL(0x8003BB00u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
        R(3) = R(31);
        R(5) = R(1) + 16;
        R(4) = 647;
        R(6) = 0;
        BL(0x8003BB14u, hle_startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul);
    }
}

/* 0x8003BB30 daEnShell_c::slideEffect (vtable slot 188 (daEnShell_c's, NSMBW-Decomp's order)): a
 * leaf */
static void shell_slideEffect(GM_CTX) {

}

/* 0x8003BB40 daEnShell_c::initializeState_Wakeup (vtable slot 167, its StateID): calls
 * dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3; a 16-byte frame */
static void shell_initializeState_Wakeup(GM_CTX) {
    I2_FN(0x8003BB40u);
    R(4) = R(3) + 172;
    NV_R(31, R(3));
    BL(0x8003BB5Cu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    LFS(1, F_0_B5B0);
    R(0) = 0;
    LFS(0, F_M4_B660);
    gm_set_u8(R(31) + 840, R(3));
    gm_set_u8(R(31) + 1988, R(0));
    gm_set_u16(R(31) + 256, R(0));
    STFS(R(31) + 232, 1);
    STFS(R(31) + 236, 1);
    STFS(R(31) + 240, 1);
    STFS(R(31) + 244, 1);
    STFS(R(31) + 248, 0);
    STFS(R(31) + 252, 1);
}

/* 0x8003BBA0 daEnShell_c::finalizeState_Wakeup (vtable slot 169, its StateID): a leaf */
static void shell_finalizeState_Wakeup(GM_CTX) {

}

/* 0x8003BBB0 daEnShell_c::executeState_Wakeup (vtable slot 168, its StateID): calls HandleYSpeed,
 * doSpriteMovement, SomeStrangeModification; virtual calls; a 16-byte frame */
static void shell_executeState_Wakeup(GM_CTX) {
    I2_FN(0x8003BBB0u);
    NV_R(31, R(3));
    BL(0x8003BBC8u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x8003BBD0u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x8003BBD8u, hle_SomeStrangeModification);
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, F_0_B5B0);
        STFS(R(31) + 236, 0);
    }
    R(0) = R(3) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, F_0_B5B0);
        STFS(R(31) + 232, 0);
    }
    R(12) = gm_u32(R(31) + 96);
    R(4) = GM_HA(D_80353B24);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = D_80353B24;
    ctx->ctr = R(12);
    ctx->lr = 0x8003BC14u; ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x8003BC30 daEnShell_c::initializeState_WakeupTurn (vtable slot 173, its StateID): calls
 * dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3; a 16-byte frame */
static void shell_initializeState_WakeupTurn(GM_CTX) {
    I2_FN(0x8003BC30u);
    R(4) = R(3) + 172;
    NV_R(31, R(3));
    BL(0x8003BC4Cu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(31) + 840, R(3));
}

/* 0x8003BC70 daEnShell_c::finalizeState_WakeupTurn (vtable slot 175, its StateID): a leaf */
static void shell_finalizeState_WakeupTurn(GM_CTX) {

}

/* 0x8003BC80 daEnShell_c::executeState_WakeupTurn (vtable slot 174, its StateID): calls
 * HandleYSpeed, doSpriteMovement, SomeStrangeModification; virtual calls; a 16-byte frame */
static void shell_executeState_WakeupTurn(GM_CTX) {
    I2_FN(0x8003BC80u);
    NV_R(31, R(3));
    BL(0x8003BC98u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x8003BCA0u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x8003BCA8u, hle_SomeStrangeModification);
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, F_0_B5B0);
        STFS(R(31) + 236, 0);
    }
    R(0) = R(3) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, F_0_B5B0);
        STFS(R(31) + 232, 0);
    }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 740);
    ctx->ctr = R(12);
    ctx->lr = 0x8003BCDCu; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 736);
        ctx->ctr = R(12);
        ctx->lr = 0x8003BCF8u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x8003BD10 daEnShell_c::turnProc (vtable slot 183 (daEnShell_c's, NSMBW-Decomp's order)): a leaf
 * */
static void shell_turnProc(GM_CTX) {
    R(3) = 0;
}

/* 0x8003BD20 daEnShell_c::setAfterSleepState (vtable slot 182 (daEnShell_c's, NSMBW-Decomp's
 * order)): a leaf */
static void shell_setAfterSleepState(GM_CTX) {

}

/* 0x8003BD30 daEnShell_c::initializeState_WakeupReverse (vtable slot 170, its StateID): a leaf */
static void shell_initializeState_WakeupReverse(GM_CTX) {
    LFS(1, F_0_B5B0);
    LFS(0, F_3);
    STFS(R(3) + 232, 1);
    STFS(R(3) + 236, 0);
    STFS(R(3) + 240, 1);
}

/* 0x8003BD50 daEnShell_c::finalizeState_WakeupReverse (vtable slot 172, its StateID): a leaf */
static void shell_finalizeState_WakeupReverse(GM_CTX) {

}

/* 0x8003BD60 daEnShell_c::executeState_WakeupReverse (vtable slot 171, its StateID): calls
 * HandleYSpeed, doSpriteMovement, SomeStrangeModification, dBc_c::isFoot; virtual calls; a 16-byte
 * frame */
static void shell_executeState_WakeupReverse(GM_CTX) {
    I2_FN(0x8003BD60u);
    NV_R(31, R(3));
    BL(0x8003BD78u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x8003BD80u, hle_doSpriteMovement);
    R(4) = (uint32_t)(int16_t)gm_u16(R(31) + 256);
    R(3) = R(31);
    R(0) = R(4) + 1024;
    gm_set_u16(R(31) + 256, R(0));
    BL(0x8003BD94u, hle_SomeStrangeModification);
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, F_0_B5B0);
        STFS(R(31) + 236, 0);
    }
    R(0) = R(3) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, F_0_B5B0);
        STFS(R(31) + 232, 0);
    }
    R(3) = R(31) + 492;
    BL(0x8003BDBCu, hle_isFoot__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 96);
        R(4) = GM_HA(D_80353AA4);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_80353AA4;
        ctx->ctr = R(12);
        ctx->lr = 0x8003BDE0u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x8003BE00 daEnShell_c::initializeState_DieFall (vtable slot 92, its StateID): calls
 * dEn_c::dieFall_Begin; virtual calls; a 16-byte frame */
static void shell_initializeState_DieFall(GM_CTX) {
    I2_FN(0x8003BE00u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 752);
    ctx->ctr = R(12);
    ctx->lr = 0x8003BE24u; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 0;
        gm_set_u32(R(31) + 1916, R(0));
    }
    R(0) = 0;
    gm_set_u8(R(31) + 1116, R(0));
    R(3) = R(31);
    BL(0x8003BE44u, hle_dieFall_Begin__5dEn_cFv);
}

/* 0x8003BE60 daEnShell_c::isDieShell (vtable slot 186 (daEnShell_c's, NSMBW-Decomp's order)): a
 * leaf */
static void shell_isDieShell(GM_CTX) {
    R(3) = 1;
}

/* 0x8003BE70 daEnShell_c::finalizeState_DieFall (vtable slot 94, its StateID): calls
 * dEn_c::dieFumi_End */
static void shell_finalizeState_DieFall(GM_CTX) {
    hle_dieFumi_End__5dEn_cFv(ctx, base);
}

/* 0x8003BE80 daEnShell_c::executeState_DieFall (vtable slot 93, its StateID): calls HandleYSpeed,
 * doSpriteMovement; a 48-byte frame */
static void shell_executeState_DieFall(GM_CTX) {
    I2_FN(0x8003BE80u);
    NV_R(31, R(3));
    R(4) = gm_u8(R(3) + 1113);
    R(0) = gm_u8(R(3) + 840);
    if (CMPU(R(0), R(4)) != 0) {
        R(5) = (uint32_t)(int16_t)gm_u16(D_8042C2DC);
        R(0) = rotl32(R(4), 1) & 0x1FEu;
        R(4) = D_8042B694;
        R(6) = (uint32_t)(int16_t)gm_u16(R(4) + R(0));
        R(0) = (uint32_t)-(int32_t)R(5);
        R(5) = (uint32_t)(int16_t)R(0);
    } else {
        R(0) = rotl32(R(4), 1) & 0x1FEu;
        R(4) = D_8042B694;
        R(0) = (uint32_t)(int16_t)gm_u16(R(4) + R(0));
        R(5) = (uint32_t)(int16_t)gm_u16(D_8042C2DC);
        R(0) = (uint32_t)-(int32_t)R(0);
        R(6) = (uint32_t)(int16_t)R(0);
    }
    R(0) = gm_u8(R(3) + 1117);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 0x43300000u;
        R(5) = R(5) ^ 0x80000000u;
        R(0) = (uint32_t)(int16_t)R(6);
        gm_set_u32(R(1) + 12, R(5));
        R(0) = R(0) ^ 0x80000000u;
        { uint32_t ea_ = D_I2F_SIGNED_B5D8; ctx->f[3].u = ld64(base, ea_); }
        gm_set_u32(R(1) + 8, R(4));
        LFS(2, F_0_5_C1C4);
        { uint32_t ea_ = (R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
        gm_set_u32(R(1) + 28, R(0));
        FS(1, F(0) - F(3));
        gm_set_u32(R(1) + 24, R(4));
        { uint32_t ea_ = (R(1) + 24); ctx->f[0].u = ld64(base, ea_); }
        FS(1, F(1) * F(2));
        FS(0, F(0) - F(3));
        ctx->f[1].u = fctiw_bits(F(1), 1);
        FS(0, F(0) * F(2));
        { uint32_t ea_ = (R(1) + 16); st64(base, ea_, ctx->f[1].u); }
        R(5) = gm_u32(R(1) + 20);
        ctx->f[0].u = fctiw_bits(F(0), 1);
        { uint32_t ea_ = (R(1) + 32); st64(base, ea_, ctx->f[0].u); }
        R(6) = gm_u32(R(1) + 36);
    }
    R(4) = (uint32_t)(int16_t)gm_u16(R(3) + 256);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
    R(4) = R(4) + R(5);
    gm_set_u16(R(3) + 256, R(4));
    R(0) = R(0) + R(6);
    gm_set_u16(R(3) + 258, R(0));
    R(3) = R(31);
    BL(0x8003BF5Cu, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x8003BF64u, hle_doSpriteMovement);
}

/* 0x8003BF80 daEnShell_c::YoshiFumiScoreSet (vtable slot 149 (daEnShell_c's, NSMBW-Decomp's
 * order)): calls daEnShell_c::FumiScoreSet */
static void shell_YoshiFumiScoreSet(GM_CTX) {
    hle_fn_80039590(ctx, base);
}

/* 0x8003BF90 daEnShell_c::isSpinLiftUpEnable (vtable slot 27 (daEnShell_c's, NSMBW-Decomp's
 * order)): virtual calls; a 16-byte frame */
static void shell_isSpinLiftUpEnable(GM_CTX) {
    I2_FN(0x8003BF90u);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ctx->lr = 0x8003BFACu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(3) + 0);
    R(4) = GM_HA(D_803539E4);
    R(4) = D_803539E4;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x8003BFC4u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x8003BFF0 daEnShell_c::boyonBegin (vtable slot 135 (daEnShell_c's, NSMBW-Decomp's order)): a
 * leaf */
static void shell_boyonBegin(GM_CTX) {

}

/* 0x8003C000 (by use): a leaf */
static void shell_3c000(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(4) + 0, R(0));
    R(3) = 0;
}

/* 0x8003C010 daEnShell_c: a member's deleting destructor (by use: __dl when r4 > 0) (its body):
 * calls __dl__FPv; a 16-byte frame */
static void shell_dtor_3c010(GM_CTX) {
    I2_FN(0x8003C010u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8003C038u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8003C050 (daEnShell_c's static init: its StateIDs) (.ctors): calls daEnShell_c: a StateID base
 * getter (returns &mNoState__12dStateBase_c, 0x80377A04), dStateBase_c::__ct,
 * __register_global_object, daEnShell_c: a StateID base getter (returns &0x80352DB4), daEnShell_c:
 * a StateID base getter (returns &mNoState__12dStateBase_c, 0x80377A04), daEnShell_c: a StateID
 * base getter (returns &mNoState__12dStateBase_c, 0x80377A04), daEnShell_c: a StateID base getter
 * (returns &mNoState__12dStateBase_c, 0x80377A04), daEnShell_c: a StateID base getter (returns
 * &mNoState__12dStateBase_c, 0x80377A04), daEnShell_c: a StateID base getter (returns
 * &StateID_DieFall__5dEn_c, 0x80357BF4); a 304-byte frame */
static void shell_sinit(GM_CTX) {
    I2_FN(0x8003C050u);
    NV_R(28, GM_HA(STR_80305940));
    NV_R(29, GM_HA(D_803539D8));
    NV_R(28, STR_80305940);
    R(5) = R(28) + 840;
    R(11) = gm_u32(R(28) + 840);
    R(4) = R(28) + 852;
    R(3) = R(28) + 864;
    R(10) = gm_u32(R(5) + 4);
    NV_R(29, D_803539D8);
    R(9) = gm_u32(R(5) + 8);
    NV_R(25, R(28) + 1092);
    R(8) = gm_u32(R(28) + 852);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 864);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(R(1) + 224, R(11));
    gm_set_u32(R(1) + 228, R(10));
    gm_set_u32(R(1) + 232, R(9));
    gm_set_u32(R(1) + 236, R(8));
    gm_set_u32(R(1) + 240, R(7));
    gm_set_u32(R(1) + 244, R(6));
    gm_set_u32(R(1) + 248, R(5));
    gm_set_u32(R(1) + 252, R(4));
    gm_set_u32(R(1) + 256, R(0));
    BL(0x8003C0D0u, hle_fn_80037EA0);
    NV_R(26, R(3));
    R(4) = R(25);
    R(3) = R(29) + 12;
    BL(0x8003C0E0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 12;
    NV_R(25, gm_u32(R(1) + 248));
    R(12) = gm_u32(R(1) + 252);
    NV_R(30, GM_HA(VT_DSTATEBASE_C_80305E58));
    R(11) = gm_u32(R(1) + 256);
    NV_R(30, VT_DSTATEBASE_C_80305E58);
    R(10) = gm_u32(R(1) + 236);
    NV_R(31, GM_HA(FN_8003C690));
    R(9) = gm_u32(R(1) + 240);
    R(4) = FN_8003C690;
    R(8) = gm_u32(R(1) + 244);
    R(5) = R(29) + 0;
    R(7) = gm_u32(R(1) + 224);
    R(6) = gm_u32(R(1) + 228);
    R(0) = gm_u32(R(1) + 232);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(29) + 12, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x8003C14Cu, __register_global_object_802DC780);
    R(5) = R(28) + 876;
    R(4) = R(28) + 888;
    R(3) = R(28) + 900;
    R(11) = gm_u32(R(28) + 876);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(28) + 1120);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 888);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 900);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(R(1) + 188, R(11));
    gm_set_u32(R(1) + 192, R(10));
    gm_set_u32(R(1) + 196, R(9));
    gm_set_u32(R(1) + 200, R(8));
    gm_set_u32(R(1) + 204, R(7));
    gm_set_u32(R(1) + 208, R(6));
    gm_set_u32(R(1) + 212, R(5));
    gm_set_u32(R(1) + 216, R(4));
    gm_set_u32(R(1) + 220, R(0));
    BL(0x8003C1A8u, hle_fn_8003C700);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(29) + 76;
    BL(0x8003C1B8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 76;
    NV_R(25, gm_u32(R(1) + 212));
    R(12) = gm_u32(R(1) + 216);
    R(4) = R(31) - 14704;
    R(11) = gm_u32(R(1) + 220);
    R(5) = R(29) + 64;
    R(10) = gm_u32(R(1) + 200);
    R(9) = gm_u32(R(1) + 204);
    R(8) = gm_u32(R(1) + 208);
    R(7) = gm_u32(R(1) + 188);
    R(6) = gm_u32(R(1) + 192);
    R(0) = gm_u32(R(1) + 196);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(29) + 76, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x8003C218u, __register_global_object_802DC780);
    R(5) = R(28) + 912;
    R(4) = R(28) + 924;
    R(3) = R(28) + 936;
    R(11) = gm_u32(R(28) + 912);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(28) + 1148);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 924);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 936);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(R(1) + 152, R(11));
    gm_set_u32(R(1) + 156, R(10));
    gm_set_u32(R(1) + 160, R(9));
    gm_set_u32(R(1) + 164, R(8));
    gm_set_u32(R(1) + 168, R(7));
    gm_set_u32(R(1) + 172, R(6));
    gm_set_u32(R(1) + 176, R(5));
    gm_set_u32(R(1) + 180, R(4));
    gm_set_u32(R(1) + 184, R(0));
    BL(0x8003C274u, hle_fn_80037EB0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(29) + 140;
    BL(0x8003C284u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 140;
    NV_R(25, gm_u32(R(1) + 176));
    R(12) = gm_u32(R(1) + 180);
    R(4) = R(31) - 14704;
    R(11) = gm_u32(R(1) + 184);
    R(5) = R(29) + 128;
    R(10) = gm_u32(R(1) + 164);
    R(9) = gm_u32(R(1) + 168);
    R(8) = gm_u32(R(1) + 172);
    R(7) = gm_u32(R(1) + 152);
    R(6) = gm_u32(R(1) + 156);
    R(0) = gm_u32(R(1) + 160);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(29) + 140, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x8003C2E4u, __register_global_object_802DC780);
    R(5) = R(28) + 948;
    R(4) = R(28) + 960;
    R(3) = R(28) + 972;
    R(11) = gm_u32(R(28) + 948);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(28) + 1176);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 960);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 972);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(R(1) + 116, R(11));
    gm_set_u32(R(1) + 120, R(10));
    gm_set_u32(R(1) + 124, R(9));
    gm_set_u32(R(1) + 128, R(8));
    gm_set_u32(R(1) + 132, R(7));
    gm_set_u32(R(1) + 136, R(6));
    gm_set_u32(R(1) + 140, R(5));
    gm_set_u32(R(1) + 144, R(4));
    gm_set_u32(R(1) + 148, R(0));
    BL(0x8003C340u, hle_fn_80037EC0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(29) + 204;
    BL(0x8003C350u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 204;
    NV_R(25, gm_u32(R(1) + 140));
    R(12) = gm_u32(R(1) + 144);
    R(4) = R(31) - 14704;
    R(11) = gm_u32(R(1) + 148);
    R(5) = R(29) + 192;
    R(10) = gm_u32(R(1) + 128);
    R(9) = gm_u32(R(1) + 132);
    R(8) = gm_u32(R(1) + 136);
    R(7) = gm_u32(R(1) + 116);
    R(6) = gm_u32(R(1) + 120);
    R(0) = gm_u32(R(1) + 124);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(29) + 204, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x8003C3B0u, __register_global_object_802DC780);
    R(5) = R(28) + 984;
    R(4) = R(28) + 996;
    R(3) = R(28) + 1008;
    R(11) = gm_u32(R(28) + 984);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(28) + 1204);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 996);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 1008);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(R(1) + 80, R(11));
    gm_set_u32(R(1) + 84, R(10));
    gm_set_u32(R(1) + 88, R(9));
    gm_set_u32(R(1) + 92, R(8));
    gm_set_u32(R(1) + 96, R(7));
    gm_set_u32(R(1) + 100, R(6));
    gm_set_u32(R(1) + 104, R(5));
    gm_set_u32(R(1) + 108, R(4));
    gm_set_u32(R(1) + 112, R(0));
    BL(0x8003C40Cu, hle_fn_80037ED0);
    NV_R(25, R(3));
    R(4) = R(27);
    R(3) = R(29) + 268;
    BL(0x8003C41Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 268;
    NV_R(26, gm_u32(R(1) + 104));
    R(12) = gm_u32(R(1) + 108);
    R(4) = R(31) - 14704;
    R(11) = gm_u32(R(1) + 112);
    R(5) = R(29) + 256;
    R(10) = gm_u32(R(1) + 92);
    R(9) = gm_u32(R(1) + 96);
    R(8) = gm_u32(R(1) + 100);
    R(7) = gm_u32(R(1) + 80);
    R(6) = gm_u32(R(1) + 84);
    R(0) = gm_u32(R(1) + 88);
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(29) + 268, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x8003C47Cu, __register_global_object_802DC780);
    R(5) = R(28) + 1020;
    R(4) = R(28) + 1032;
    R(3) = R(28) + 1044;
    R(11) = gm_u32(R(28) + 1020);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(28) + 1240);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 1032);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 1044);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(R(1) + 44, R(11));
    gm_set_u32(R(1) + 48, R(10));
    gm_set_u32(R(1) + 52, R(9));
    gm_set_u32(R(1) + 56, R(8));
    gm_set_u32(R(1) + 60, R(7));
    gm_set_u32(R(1) + 64, R(6));
    gm_set_u32(R(1) + 68, R(5));
    gm_set_u32(R(1) + 72, R(4));
    gm_set_u32(R(1) + 76, R(0));
    BL(0x8003C4D8u, hle_fn_80037EE0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(29) + 332;
    BL(0x8003C4E8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 332;
    NV_R(27, gm_u32(R(1) + 68));
    R(12) = gm_u32(R(1) + 72);
    R(4) = R(31) - 14704;
    R(11) = gm_u32(R(1) + 76);
    R(5) = R(29) + 320;
    R(10) = gm_u32(R(1) + 56);
    R(9) = gm_u32(R(1) + 60);
    R(8) = gm_u32(R(1) + 64);
    R(7) = gm_u32(R(1) + 44);
    R(6) = gm_u32(R(1) + 48);
    R(0) = gm_u32(R(1) + 52);
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(29) + 332, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x8003C548u, __register_global_object_802DC780);
    R(5) = R(28) + 1056;
    R(4) = R(28) + 1068;
    R(3) = R(28) + 1080;
    R(11) = gm_u32(R(28) + 1056);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(28) + 1272);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 1068);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 1080);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(R(1) + 8, R(11));
    gm_set_u32(R(1) + 12, R(10));
    gm_set_u32(R(1) + 16, R(9));
    gm_set_u32(R(1) + 20, R(8));
    gm_set_u32(R(1) + 24, R(7));
    gm_set_u32(R(1) + 28, R(6));
    gm_set_u32(R(1) + 32, R(5));
    gm_set_u32(R(1) + 36, R(4));
    gm_set_u32(R(1) + 40, R(0));
    BL(0x8003C5A4u, hle_fn_8003C6F0);
    NV_R(28, R(3));
    R(4) = R(27);
    R(3) = R(29) + 396;
    BL(0x8003C5B4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 396;
    NV_R(27, gm_u32(R(1) + 32));
    R(12) = gm_u32(R(1) + 36);
    R(4) = R(31) - 14704;
    R(11) = gm_u32(R(1) + 40);
    R(5) = R(29) + 384;
    R(10) = gm_u32(R(1) + 20);
    R(9) = gm_u32(R(1) + 24);
    R(8) = gm_u32(R(1) + 28);
    R(7) = gm_u32(R(1) + 8);
    R(6) = gm_u32(R(1) + 12);
    R(0) = gm_u32(R(1) + 16);
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(29) + 396, R(30));
    gm_set_u32(R(3) + 48, R(28));
    BL(0x8003C614u, __register_global_object_802DC780);
    R(11) = R(1) + 304;
}

/* ================================================================== daEnShell_c: the StateID base getters after d_a_en_shell.cpp (by use) */

/* 0x8003C6F0 daEnShell_c: a StateID base getter (returns &StateID_DieFall__5dEn_c, 0x80357BF4) (its
 * body): a leaf */
static void shell_stateBase_3c6f0(GM_CTX) {
    R(3) = GM_HA(D_EN_C_STATE_ID_DIE_FALL);
    R(3) = D_EN_C_STATE_ID_DIE_FALL;
}

/* 0x8003C700 daEnShell_c: a StateID base getter (returns &0x80352DB4) (its body): a leaf */
static void shell_stateBase_3c700(GM_CTX) {
    R(3) = GM_HA(D_80352DB4);
    R(3) = D_80352DB4;
}

/* ================================================================== daEnSuperBigPile_c: the giant pillar that pushes out and back (by its StateIDs) */

/* 0x8003C9F0 daEnSuperBigPile_c: a StateID base getter (returns &mNoState__12dStateBase_c,
 * 0x80377A04) (its body): a leaf */
static void sbpile_stateBase_3c9f0(GM_CTX) {
    R(3) = GM_HA(D_STATE_BASE_C_M_NO_STATE);
    R(3) = D_STATE_BASE_C_M_NO_STATE;
}

/* 0x8003CA00 daEnSuperBigPile_c: a StateID base getter (returns &mNoState__12dStateBase_c,
 * 0x80377A04) (its body): a leaf */
static void sbpile_stateBase_3ca00(GM_CTX) {
    R(3) = GM_HA(D_STATE_BASE_C_M_NO_STATE);
    R(3) = D_STATE_BASE_C_M_NO_STATE;
}

/* 0x8003CA10 daEnSuperBigPile_c: a StateID base getter (returns &mNoState__12dStateBase_c,
 * 0x80377A04) (its body): a leaf */
static void sbpile_stateBase_3ca10(GM_CTX) {
    R(3) = GM_HA(D_STATE_BASE_C_M_NO_STATE);
    R(3) = D_STATE_BASE_C_M_NO_STATE;
}

/* 0x8003CA20 daEnSuperBigPile_c: a StateID base getter (returns &mNoState__12dStateBase_c,
 * 0x80377A04) (its body): a leaf */
static void sbpile_stateBase_3ca20(GM_CTX) {
    R(3) = GM_HA(D_STATE_BASE_C_M_NO_STATE);
    R(3) = D_STATE_BASE_C_M_NO_STATE;
}

/* 0x8003CA30 daEnSuperBigPile_c::create (vtable slot 0 (fBase_c's, NSMBW-Decomp's order)): virtual
 * calls; a 16-byte frame */
static void sbpile_create(GM_CTX) {
    I2_FN(0x8003CA30u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 700);
    ctx->ctr = R(12);
    ctx->lr = 0x8003CA54u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = gm_u32(R(31) + 4);
    LFS(3, F_1_B698);
    R(3) = rotl32(R(0), 4) & 0xFF0u;
    CR0(ctx, R(3));
    LFS(2, R(31) + 172);
    LFS(1, R(31) + 176);
    R(0) = rotl32(R(0), 28) & 0xFF0u;
    LFS(0, R(31) + 180);
    STFS(R(31) + 220, 3);
    STFS(R(31) + 224, 3);
    STFS(R(31) + 228, 3);
    STFS(R(31) + 1508, 2);
    STFS(R(31) + 1512, 1);
    STFS(R(31) + 1516, 0);
    gm_set_u32(R(31) + 1688, R(3));
    gm_set_u32(R(31) + 1692, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 64;
        gm_set_u32(R(31) + 1688, R(0));
    }
    R(0) = gm_u32(R(31) + 1692);
    if (CMPS(R(0), 0) == 0) {
        R(0) = 112;
        gm_set_u32(R(31) + 1692, R(0));
    }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 708);
    ctx->ctr = R(12);
    ctx->lr = 0x8003CAC4u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = 60;
    gm_set_u16(R(31) + 1280, R(0));
    R(4) = GM_HA(D_80353BA4);
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 96);
    R(4) = D_80353BA4;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    ctx->lr = 0x8003CAE8u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = 1;
}

/* 0x8003CB00 daEnSuperBigPile_c::vf2C4 (vtable slot 175: the class's own virtual (by use)): a leaf
 * */
static void sbpile_vf2C4(GM_CTX) {

}

/* 0x8003CB10 daEnSuperBigPile_c::vf2BC (vtable slot 173: the class's own virtual (by use)): calls
 * dHeapAllocator_c::createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, nw4r::g3d::ResFile::GetResMdl,
 * m3d::mdl_c::setup, m3d::mdl_c::sub_80064BF0, nw4r::g3d::ResFile::GetResAnmTexPat,
 * m3d::anmTexPat_c::setup, m3d::mdl_c::bindAnim, m3d::anmTexPat_c::bindEntry,
 * m3d::anmTexPat_c::setFrameForEntry, nw4r::g3d::ResFile::GetResAnmTexSrt, m3d::anmTexSrt_c::setup,
 * m3d::anmTexSrt_c::setEntryByte34, m3d::anmTexSrt_c::setFrameForEntry,
 * dHeapAllocator_c::adjustFrmHeap; a 48-byte frame */
static void sbpile_vf2BC(GM_CTX) {
    I2_FN(0x8003CB10u);
    R(4) = GM_HA(M_HEAP_GAME_HEAPS);
    R(6) = 0;
    R(7) = 32;
    NV_R(30, GM_HA(STR_80305ED0));
    NV_R(30, STR_80305ED0);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(M_HEAP_GAME_HEAPS);
    R(4) = -1;
    BL(0x8003CB50u, hle_createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl);
    R(3) = gm_u32(DVDCLASS);
    R(5) = R(30) + 0;
    R(4) = R(30) + 20;
    R(3) = R(3) + 4;
    BL(0x8003CB64u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = R(30) + 32;
    BL(0x8003CB74u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 24, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1348;
    R(4) = R(1) + 24;
    R(5) = R(29) + 1316;
    R(6) = 548;
    R(7) = 1;
    R(8) = 0;
    BL(0x8003CB98u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x8003CBA0u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 20;
    BL(0x8003CBACu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1460, R(3));
    R(4) = R(1) + 20;
    R(5) = R(1) + 16;
    R(6) = R(29) + 1316;
    gm_set_u32(R(1) + 16, R(3));
    R(3) = R(29) + 1464;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(R(1) + 20, R(31));
    BL(0x8003CBD4u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    LFS(1, F_1_B698);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1464;
    BL(0x8003CBE4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(0) = gm_u32(R(29) + 1460);
    R(3) = R(29) + 1464;
    gm_set_u32(R(1) + 28, R(0));
    R(4) = R(29) + 1348;
    R(5) = R(1) + 28;
    R(6) = 0;
    R(7) = 1;
    BL(0x8003CC04u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(0) = gm_u32(R(29) + 4);
    R(0) = rotl32(R(0), 15) & 0x1u;
    if (CMPU(R(0), 0x1u) != 0) {
        LFS(1, F_0_B69C);
        R(3) = R(29) + 1464;
        R(4) = 0;
        BL(0x8003CC38u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    } else {
        LFS(1, F_1_B698);
        R(3) = R(29) + 1464;
        R(4) = 0;
        BL(0x8003CC24u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    }
    R(3) = R(29) + 1344;
    R(4) = R(30) + 20;
    BL(0x8003CC44u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1412, R(3));
    R(4) = R(1) + 12;
    R(5) = R(1) + 8;
    R(6) = R(29) + 1316;
    gm_set_u32(R(1) + 8, R(3));
    R(3) = R(29) + 1416;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(R(1) + 12, R(31));
    BL(0x8003CC6Cu, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(3) = R(29) + 1416;
    R(4) = 0;
    R(5) = 0;
    BL(0x8003CC7Cu, hle_setEntryByte34__Q23m3d11anmTexSrt_cFUci);
    LFS(1, F_1_B698);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1416;
    BL(0x8003CC8Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, F_0_B69C);
    R(3) = R(29) + 1416;
    R(4) = 0;
    BL(0x8003CC9Cu, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
    R(3) = R(29) + 1316;
    BL(0x8003CCA4u, hle_adjustFrmHeap__16dHeapAllocator_cFv);
}

/* 0x8003CCC0 daEnSuperBigPile_c::execute (vtable slot 6 (fBase_c's, NSMBW-Decomp's order)): calls
 * fn_8003CF40, fn_8003CE20; virtual calls; a 16-byte frame */
static void sbpile_execute(GM_CTX) {
    I2_FN(0x8003CCC0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 736);
    ctx->ctr = R(12);
    ctx->lr = 0x8003CCE4u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(31) + 1684, R(3));
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(31) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ctx->lr = 0x8003CCFCu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(31);
    BL(0x8003CD04u, hle_fn_8003CF40);
    R(3) = R(31);
    BL(0x8003CD0Cu, hle_fn_8003CE20);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 716);
    ctx->ctr = R(12);
    ctx->lr = 0x8003CD20u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = 1;
}

/* 0x8003CD40 daEnSuperBigPile_c::vf2E0 (vtable slot 182: the class's own virtual (by use)): a leaf
 * */
static void sbpile_vf2E0(GM_CTX) {
    R(3) = 1;
}

/* 0x8003CD50 daEnSuperBigPile_c::vf2CC (vtable slot 177: the class's own virtual (by use)): a leaf
 * */
static void sbpile_vf2CC(GM_CTX) {

}

/* 0x8003CD60 daEnSuperBigPile_c::draw (vtable slot 9 (fBase_c's, NSMBW-Decomp's order)): virtual
 * calls; a 16-byte frame */
static void sbpile_draw(GM_CTX) {
    I2_FN(0x8003CD60u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x8003CD7Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = 1;
}

/* 0x8003CD90 daEnSuperBigPile_c::deleteReady (vtable slot 12 (fBase_c's, NSMBW-Decomp's order)): a
 * leaf */
static void sbpile_deleteReady(GM_CTX) {

}

/* 0x8003CDA0 daEnSuperBigPile_c::doDelete (vtable slot 3 (fBase_c's, NSMBW-Decomp's order)): calls
 * ActivePhysics::removeFromList; a 16-byte frame */
static void sbpile_doDelete(GM_CTX) {
    I2_FN(0x8003CDA0u);
    R(3) = R(3) + 1520;
    BL(0x8003CDB4u, hle_removeFromList__13ActivePhysicsFv);
    R(3) = 1;
}

/* 0x8003CDD0 daEnSuperBigPile_c::postExecute (vtable slot 8 (dEn_c's, NSMBW-Decomp's order)): calls
 * ActivePhysics::clear, dEn_c::afterExecute; a 16-byte frame */
static void sbpile_postExecute(GM_CTX) {
    I2_FN(0x8003CDD0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(3) + 1520;
        BL(0x8003CDFCu, hle_clear__13ActivePhysicsFv);
    }
    R(3) = R(30);
    R(4) = R(31);
    BL(0x8003CE08u, hle_afterExecute__5dEn_cFi);
}

/* 0x8003CE20 (by use): calls fn_80064AF0, PSMTXTrans, mMtx::applyRotationZ, mMtx::applyRotationY,
 * mMtx::applyRotationX, m3d::mdl_c::setDrawMatrix, m3d::mdl_c::setScale, m3d::mdl_c::calcWorld;
 * virtual calls; a 48-byte frame */
static void sbpile_3ce20(GM_CTX) {
    I2_FN(0x8003CE20u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 704);
    ctx->ctr = R(12);
    ctx->lr = 0x8003CE44u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(31) + 96);
    R(4) = R(31);
    R(3) = R(1) + 28;
    R(12) = gm_u32(R(12) + 720);
    ctx->ctr = R(12);
    ctx->lr = 0x8003CE5Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 256);
    R(3) = R(1) + 28;
    gm_set_u16(R(1) + 20, R(0));
    R(4) = R(1) + 20;
    R(5) = 1;
    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 258);
    gm_set_u16(R(1) + 22, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 260);
    gm_set_u16(R(1) + 24, R(0));
    BL(0x8003CE84u, hle_fn_80064AF0);
    LFS(3, R(1) + 36);
    R(3) = R(31) + 124;
    LFS(2, R(1) + 32);
    LFS(1, R(1) + 28);
    BL(0x8003CE98u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(R(1) + 24);
    R(3) = R(31) + 124;
    gm_set_u16(R(1) + 16, R(0));
    R(4) = R(1) + 16;
    BL(0x8003CEACu, hle_applyRotationZ__4mMtxFPs);
    R(0) = gm_u16(R(1) + 22);
    R(3) = R(31) + 124;
    gm_set_u16(R(1) + 12, R(0));
    R(4) = R(1) + 12;
    BL(0x8003CEC0u, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(R(1) + 20);
    R(3) = R(31) + 124;
    gm_set_u16(R(1) + 8, R(0));
    R(4) = R(1) + 8;
    BL(0x8003CED4u, hle_applyRotationX__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x8003CEE0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 220;
    BL(0x8003CEECu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x8003CEF8u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x8003CF10 daEnSuperBigPile_c::vf2C0 (vtable slot 174: the class's own virtual (by use)): a leaf
 * */
static void sbpile_vf2C0(GM_CTX) {

}

/* 0x8003CF20 daEnSuperBigPile_c::vf2D0 (vtable slot 178: the class's own virtual (by use)): a leaf
 * */
static void sbpile_vf2D0(GM_CTX) {
    LFS(0, R(4) + 180);
    LFS(1, R(4) + 176);
    LFS(2, R(4) + 172);
    STFS(R(3) + 0, 2);
    STFS(R(3) + 4, 1);
    STFS(R(3) + 8, 0);
}

/* 0x8003CF40 (by use): virtual calls; a 48-byte frame */
static void sbpile_3cf40(GM_CTX) {
    I2_FN(0x8003CF40u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 712);
    ctx->ctr = R(12);
    ctx->lr = 0x8003CF6Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(31) + 96);
    ctx->f[31].u = ctx->f[1].u;
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 740);
    ctx->ctr = R(12);
    ctx->lr = 0x8003CF84u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = (uint32_t)(int16_t)R(3);
    R(0) = 0x43300000u;
    R(3) = R(3) ^ 0x80000000u;
    gm_set_u32(R(1) + 12, R(3));
    { uint32_t ea_ = D_I2F_SIGNED_B6A0; ctx->f[1].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 8, R(0));
    { uint32_t ea_ = (R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
    FS(0, F(0) - F(1));
    FS(0, F(31) * F(0));
    ctx->f[0].u = fctiw_bits(F(0), 1);
    { uint32_t ea_ = (R(1) + 16); st64(base, ea_, ctx->f[0].u); }
    R(3) = gm_u32(R(1) + 20);
    R(0) = (uint32_t)(int16_t)R(3);
    if (CMPS(R(0), 2560) > 0) {
        R(3) = 2560;
    }
    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 258);
    R(0) = R(0) + R(3);
    gm_set_u16(R(31) + 258, R(0));
}

/* 0x8003CFF0 daEnSuperBigPile_c::vf2C8 (vtable slot 176: the class's own virtual (by use)): a leaf
 * */
static void sbpile_vf2C8(GM_CTX) {
    LFS(1, F_0_B69C);
}

/* 0x8003D000 daEnSuperBigPile_c::vf2E4 (vtable slot 183: the class's own virtual (by use)): a leaf
 * */
static void sbpile_vf2E4(GM_CTX) {
    R(3) = 160;
}

/* 0x8003D010 daEnSuperBigPile_c::vf2B4 (vtable slot 171: the class's own virtual (by use)): calls
 * fn_8015F470 */
static void sbpile_vf2B4(GM_CTX) {
    R(5) = GM_HA(D_802EE790);
    R(3) = R(3) + 268;
    R(4) = D_802EE790;
    LFS(2, D_802EE790);
    LFS(1, R(4) + 4);
    hle_fn_8015F470(ctx, base);
}

/* 0x8003D030 daEnSuperBigPile_c::vf2B8 (vtable slot 172: the class's own virtual (by use)): calls
 * fn_8015F470 */
static void sbpile_vf2B8(GM_CTX) {
    R(4) = GM_HA(D_802EE790);
    R(3) = R(3) + 268;
    R(4) = D_802EE790;
    LFS(1, R(4) + 12);
    LFS(2, R(4) + 8);
    hle_fn_8015F470(ctx, base);
}

/* 0x8003D050 daEnSuperBigPile_c::PlDamageCheck (vtable slot 56 (dEn_c's, NSMBW-Decomp's order)): a
 * leaf */
static void sbpile_PlDamageCheck(GM_CTX) {
    R(3) = 0;
}

/* 0x8003D060 daEnSuperBigPile_c::EtcDamageCheck (vtable slot 58 (dEn_c's, NSMBW-Decomp's order)):
 * virtual calls; a 32-byte frame */
static void sbpile_EtcDamageCheck(GM_CTX) {
    I2_FN(0x8003D060u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = gm_u8(R(5) + 45);
    if (CMPU(R(0), 0x1u) == 0) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 304);
        ctx->ctr = R(12);
        ctx->lr = 0x8003D0A0u; ppc_call_indirect(ctx, base, ctx->ctr);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 1;
            return;
        }
    }
    R(0) = gm_u8(R(31) + 45);
    if (CMPU(R(0), 0x2u) == 0) {
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(4) = R(30);
        R(5) = R(31);
        R(12) = gm_u32(R(12) + 308);
        ctx->ctr = R(12);
        ctx->lr = 0x8003D0D8u; ppc_call_indirect(ctx, base, ctx->ctr);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x8003D110 daEnSuperBigPile_c::hitCallback_Fire (vtable slot 74 (dEn_c's, NSMBW-Decomp's order)):
 * calls fn_80097E50; a 16-byte frame */
static void sbpile_hitCallback_Fire(GM_CTX) {
    I2_FN(0x8003D110u);
    BL(0x8003D120u, hle_fn_80097E50);
    R(3) = 0;
}

/* 0x8003D140 daEnSuperBigPile_c::hitCallback_Ice (vtable slot 75 (dEn_c's, NSMBW-Decomp's order)):
 * calls fn_80097EA0; a 16-byte frame */
static void sbpile_hitCallback_Ice(GM_CTX) {
    I2_FN(0x8003D140u);
    BL(0x8003D150u, hle_fn_80097EA0);
    R(3) = 0;
}

/* 0x8003D170 daEnSuperBigPile_c::vf2D4 (vtable slot 179: the class's own virtual (by use)): calls
 * dQuake_c::startShockAll */
static void sbpile_vf2D4(GM_CTX) {
    R(3) = gm_u32(D_QUAKE_C_M_INSTANCE);
    R(4) = 2;
    R(5) = 1;
    R(6) = 0;
    R(7) = 0;
    hle_startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib(ctx, base);
}

/* 0x8003D190 daEnSuperBigPile_c::vf2D8 (vtable slot 180: the class's own virtual (by use)): calls
 * fn_800B30C0, dGameCom::getDispCenterY, dAudio::cvtSndObjctPos, SndObjctCmnMap::startSound; a
 * 48-byte frame */
static void sbpile_vf2D8(GM_CTX) {
    I2_FN(0x8003D190u);
    NV_R(30, R(3));
    BL(0x8003D1ACu, hle_fn_800B30C0);
    STFS(R(1) + 16, 1);
    BL(0x8003D1B4u, hle_getDispCenterY__8dGameComFv);
    STFS(R(1) + 20, 1);
    R(3) = R(1) + 8;
    NV_R(31, gm_u32(D_AUDIO_G_P_SND_OBJ_MAP));
    R(4) = R(1) + 16;
    LFS(0, R(30) + 180);
    STFS(R(1) + 24, 0);
    BL(0x8003D1D0u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(31);
    R(5) = R(1) + 8;
    R(4) = 733;
    R(6) = 0;
    BL(0x8003D1E4u, hle_startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul);
}

/* 0x8003D200 daEnSuperBigPile_c::vf2E8 (vtable slot 184: the class's own virtual (by use)): calls
 * mEf::createEffect; a 32-byte frame */
static void sbpile_vf2E8(GM_CTX) {
    I2_FN(0x8003D200u);
    LFS(0, F_5500_B6A8);
    R(4) = GM_HA(STR_80305F00);
    R(5) = R(1) + 8;
    R(6) = 0;
    R(7) = 0;
    LFS(2, R(3) + 176);
    LFS(1, R(3) + 172);
    R(3) = STR_80305F00;
    STFS(R(1) + 8, 1);
    R(4) = 0;
    STFS(R(1) + 12, 2);
    STFS(R(1) + 16, 0);
    BL(0x8003D240u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x8003D250 daEnSuperBigPile_c::initializeState_GoWait (vtable slot 158, its StateID): virtual
 * calls */
static void sbpile_initializeState_GoWait(GM_CTX) {
    R(0) = gm_u32(R(3) + 1684);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 732);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x8003D270 daEnSuperBigPile_c::vf2DC (vtable slot 181: the class's own virtual (by use)): a leaf
 * */
static void sbpile_vf2DC(GM_CTX) {

}

/* 0x8003D280 daEnSuperBigPile_c::finalizeState_GoWait (vtable slot 160, its StateID): a leaf */
static void sbpile_finalizeState_GoWait(GM_CTX) {

}

/* 0x8003D290 daEnSuperBigPile_c::executeState_GoWait (vtable slot 159, its StateID): virtual calls
 * */
static void sbpile_executeState_GoWait(GM_CTX) {
    R(0) = gm_u16(R(3) + 1280);
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = GM_HA(D_80353BE4);
        R(4) = D_80353BE4;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x8003D2C0 daEnSuperBigPile_c::initializeState_GoMove (vtable slot 161, its StateID): a leaf */
static void sbpile_initializeState_GoMove(GM_CTX) {

}

/* 0x8003D2D0 daEnSuperBigPile_c::finalizeState_GoMove (vtable slot 163, its StateID): a leaf */
static void sbpile_finalizeState_GoMove(GM_CTX) {

}

/* 0x8003D2E0 daEnSuperBigPile_c::executeState_GoMove (vtable slot 162, its StateID): a leaf */
static void sbpile_executeState_GoMove(GM_CTX) {

}

/* 0x8003D2F0 daEnSuperBigPile_c::initializeState_RetWait (vtable slot 164, its StateID): virtual
 * calls; a 16-byte frame */
static void sbpile_initializeState_RetWait(GM_CTX) {
    I2_FN(0x8003D2F0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1684);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 728);
        ctx->ctr = R(12);
        ctx->lr = 0x8003D320u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 724);
        ctx->ctr = R(12);
        ctx->lr = 0x8003D334u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(0) = gm_u32(R(31) + 4);
        R(0) = rotl32(R(0), 16) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 744);
            ctx->ctr = R(12);
            ctx->lr = 0x8003D354u; ppc_call_indirect(ctx, base, ctx->ctr);
        }
    }
}

/* 0x8003D370 daEnSuperBigPile_c::finalizeState_RetWait (vtable slot 166, its StateID): a leaf */
static void sbpile_finalizeState_RetWait(GM_CTX) {

}

/* 0x8003D380 daEnSuperBigPile_c::executeState_RetWait (vtable slot 165, its StateID): virtual calls
 * */
static void sbpile_executeState_RetWait(GM_CTX) {
    R(0) = gm_u16(R(3) + 1280);
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = GM_HA(D_80353C64);
        R(4) = D_80353C64;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x8003D3B0 daEnSuperBigPile_c::initializeState_RetMove (vtable slot 167, its StateID): a leaf */
static void sbpile_initializeState_RetMove(GM_CTX) {

}

/* 0x8003D3C0 daEnSuperBigPile_c::finalizeState_RetMove (vtable slot 169, its StateID): a leaf */
static void sbpile_finalizeState_RetMove(GM_CTX) {

}

/* 0x8003D3D0 daEnSuperBigPile_c::executeState_RetMove (vtable slot 168, its StateID): a leaf */
static void sbpile_executeState_RetMove(GM_CTX) {

}

/* 0x8003D3E0 daEnSuperBigPile_c::vf2B0 (vtable slot 170: the class's own virtual (by use)): a leaf
 * */
static void sbpile_vf2B0(GM_CTX) {
    LFS(1, F_0_B69C);
}

/* 0x8003D3F0 daEnSuperBigPile_c::YoshiDamageCheck (vtable slot 57 (dEn_c's, NSMBW-Decomp's order)):
 * a leaf */
static void sbpile_YoshiDamageCheck(GM_CTX) {
    R(3) = 0;
}

/* 0x8003D400 daEnSuperBigPile_c::EnDamageCheck (vtable slot 55 (dEn_c's, NSMBW-Decomp's order)): a
 * leaf */
static void sbpile_EnDamageCheck(GM_CTX) {
    R(3) = 0;
}

/* 0x8003D410 daEnSuperBigPile_c::~daEnSuperBigPile_c (vtable slot 16 (dEn_c's, NSMBW-Decomp's
 * order)): calls ActivePhysics::__dt, m3d::anmTexPat_c::__dt, m3d::anmTexSrt_c::__dt,
 * m3d::mdl_c::__dt, dHeapAllocator_c::__dt, dEn_c::__dt, _Z17FreeFromGameHeap1Pv; a 16-byte frame
 * */
static void sbpile_dtor_daEnSuperBigPile_c(GM_CTX) {
    I2_FN(0x8003D410u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1520;
        BL(0x8003D440u, hle___dt__13ActivePhysicsFv);
        R(3) = R(30) + 1464;
        R(4) = -1;
        BL(0x8003D44Cu, hle___dt__Q23m3d11anmTexPat_cFv);
        R(3) = R(30) + 1416;
        R(4) = -1;
        BL(0x8003D458u, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x8003D464u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x8003D470u, hle___dt__16dHeapAllocator_cFv);
        R(3) = R(30);
        R(4) = 0;
        BL(0x8003D47Cu, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8003D48Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8003D4B0 (daEnSuperBigPile_c's static init: its StateIDs) (.ctors): calls daEnSuperBigPile_c: a
 * StateID base getter (returns &mNoState__12dStateBase_c, 0x80377A04), dStateBase_c::__ct,
 * __register_global_object, daEnSuperBigPile_c: a StateID base getter (returns
 * &mNoState__12dStateBase_c, 0x80377A04), daEnSuperBigPile_c: a StateID base getter (returns
 * &mNoState__12dStateBase_c, 0x80377A04), daEnSuperBigPile_c: a StateID base getter (returns
 * &mNoState__12dStateBase_c, 0x80377A04); a 192-byte frame */
static void sbpile_sinit(GM_CTX) {
    I2_FN(0x8003D4B0u);
    NV_R(29, GM_HA(STR_80305ED0));
    NV_R(28, GM_HA(D_80353B98));
    NV_R(29, STR_80305ED0);
    R(5) = R(29) + 812;
    R(11) = gm_u32(R(29) + 812);
    R(4) = R(29) + 824;
    R(3) = R(29) + 836;
    R(10) = gm_u32(R(5) + 4);
    NV_R(28, D_80353B98);
    R(9) = gm_u32(R(5) + 8);
    NV_R(25, R(29) + 956);
    R(8) = gm_u32(R(29) + 824);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 836);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(R(1) + 116, R(11));
    gm_set_u32(R(1) + 120, R(10));
    gm_set_u32(R(1) + 124, R(9));
    gm_set_u32(R(1) + 128, R(8));
    gm_set_u32(R(1) + 132, R(7));
    gm_set_u32(R(1) + 136, R(6));
    gm_set_u32(R(1) + 140, R(5));
    gm_set_u32(R(1) + 144, R(4));
    gm_set_u32(R(1) + 148, R(0));
    BL(0x8003D530u, hle_fn_8003C9F0);
    NV_R(26, R(3));
    R(4) = R(25);
    R(3) = R(28) + 12;
    BL(0x8003D540u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    NV_R(25, gm_u32(R(1) + 140));
    R(12) = gm_u32(R(1) + 144);
    NV_R(30, GM_HA(VT_DSTATEBASE_C_8030631C));
    R(11) = gm_u32(R(1) + 148);
    NV_R(30, VT_DSTATEBASE_C_8030631C);
    R(10) = gm_u32(R(1) + 128);
    NV_R(31, GM_HA(FN_8003D890));
    R(9) = gm_u32(R(1) + 132);
    R(4) = FN_8003D890;
    R(8) = gm_u32(R(1) + 136);
    R(5) = R(28) + 0;
    R(7) = gm_u32(R(1) + 116);
    R(6) = gm_u32(R(1) + 120);
    R(0) = gm_u32(R(1) + 124);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 12, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x8003D5ACu, __register_global_object_802DC780);
    R(5) = R(29) + 848;
    R(4) = R(29) + 860;
    R(3) = R(29) + 872;
    R(11) = gm_u32(R(29) + 848);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 992);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 860);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 872);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(R(1) + 80, R(11));
    gm_set_u32(R(1) + 84, R(10));
    gm_set_u32(R(1) + 88, R(9));
    gm_set_u32(R(1) + 92, R(8));
    gm_set_u32(R(1) + 96, R(7));
    gm_set_u32(R(1) + 100, R(6));
    gm_set_u32(R(1) + 104, R(5));
    gm_set_u32(R(1) + 108, R(4));
    gm_set_u32(R(1) + 112, R(0));
    BL(0x8003D608u, hle_fn_8003CA00);
    NV_R(25, R(3));
    R(4) = R(27);
    R(3) = R(28) + 76;
    BL(0x8003D618u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 76;
    NV_R(26, gm_u32(R(1) + 104));
    R(12) = gm_u32(R(1) + 108);
    R(4) = R(31) - 10096;
    R(11) = gm_u32(R(1) + 112);
    R(5) = R(28) + 64;
    R(10) = gm_u32(R(1) + 92);
    R(9) = gm_u32(R(1) + 96);
    R(8) = gm_u32(R(1) + 100);
    R(7) = gm_u32(R(1) + 80);
    R(6) = gm_u32(R(1) + 84);
    R(0) = gm_u32(R(1) + 88);
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 76, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x8003D678u, __register_global_object_802DC780);
    R(5) = R(29) + 884;
    R(4) = R(29) + 896;
    R(3) = R(29) + 908;
    R(11) = gm_u32(R(29) + 884);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1028);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 896);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 908);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(R(1) + 44, R(11));
    gm_set_u32(R(1) + 48, R(10));
    gm_set_u32(R(1) + 52, R(9));
    gm_set_u32(R(1) + 56, R(8));
    gm_set_u32(R(1) + 60, R(7));
    gm_set_u32(R(1) + 64, R(6));
    gm_set_u32(R(1) + 68, R(5));
    gm_set_u32(R(1) + 72, R(4));
    gm_set_u32(R(1) + 76, R(0));
    BL(0x8003D6D4u, hle_fn_8003CA10);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 140;
    BL(0x8003D6E4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 140;
    NV_R(27, gm_u32(R(1) + 68));
    R(12) = gm_u32(R(1) + 72);
    R(4) = R(31) - 10096;
    R(11) = gm_u32(R(1) + 76);
    R(5) = R(28) + 128;
    R(10) = gm_u32(R(1) + 56);
    R(9) = gm_u32(R(1) + 60);
    R(8) = gm_u32(R(1) + 64);
    R(7) = gm_u32(R(1) + 44);
    R(6) = gm_u32(R(1) + 48);
    R(0) = gm_u32(R(1) + 52);
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 140, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x8003D744u, __register_global_object_802DC780);
    R(5) = R(29) + 920;
    R(4) = R(29) + 932;
    R(3) = R(29) + 944;
    R(11) = gm_u32(R(29) + 920);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1064);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 932);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 944);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(R(1) + 8, R(11));
    gm_set_u32(R(1) + 12, R(10));
    gm_set_u32(R(1) + 16, R(9));
    gm_set_u32(R(1) + 20, R(8));
    gm_set_u32(R(1) + 24, R(7));
    gm_set_u32(R(1) + 28, R(6));
    gm_set_u32(R(1) + 32, R(5));
    gm_set_u32(R(1) + 36, R(4));
    gm_set_u32(R(1) + 40, R(0));
    BL(0x8003D7A0u, hle_fn_8003CA20);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 204;
    BL(0x8003D7B0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 204;
    NV_R(27, gm_u32(R(1) + 32));
    R(12) = gm_u32(R(1) + 36);
    R(4) = R(31) - 10096;
    R(11) = gm_u32(R(1) + 40);
    R(5) = R(28) + 192;
    R(10) = gm_u32(R(1) + 20);
    R(9) = gm_u32(R(1) + 24);
    R(8) = gm_u32(R(1) + 28);
    R(7) = gm_u32(R(1) + 8);
    R(6) = gm_u32(R(1) + 12);
    R(0) = gm_u32(R(1) + 16);
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 204, R(30));
    gm_set_u32(R(3) + 48, R(29));
    BL(0x8003D810u, __register_global_object_802DC780);
    R(11) = R(1) + 192;
}

/* ================================================================== daEnTogezoBase_c (NSMBW-Decomp's d_a_en_togezo_base.cpp): the Spiny's base */

/* 0x8003DBD0 daEnTogezoBase_c::create (vtable slot 0 (daEnTogezoBase_c's, NSMBW-Decomp's order)):
 * calls daEnTogezoBase_c::createModel, daEnShell_c::createShell; virtual calls; a 16-byte frame */
static void togezo_create(GM_CTX) {
    I2_FN(0x8003DBD0u);
    NV_R(31, R(3));
    BL(0x8003DBE8u, hle_fn_8003DCD0);
    R(5) = GM_HA(STR_80306388);
    R(6) = GM_HA(STR_8030639C);
    LFS(1, F_0_B6C0);
    R(3) = R(31);
    R(5) = STR_80306388;
    R(6) = STR_8030639C;
    R(4) = STR_804278D0;
    R(7) = 0;
    BL(0x8003DC0Cu, hle_fn_800381B0);
    R(3) = gm_u8(R(31) + 840);
    R(4) = 8;
    LFS(5, F_0_B6C0);
    R(0) = 2;
    R(7) = gm_u32(R(31) + 288);
    R(6) = rotl32(R(3), 1) & 0xFFFFFFFEu;
    LFS(0, F_1_B6D4);
    R(5) = D_8042B6BC;
    LFS(3, F_16_B6C8);
    R(7) = R(7) | 0x200u;
    LFS(4, F_8_B6C4);
    R(3) = R(31);
    LFS(2, F_6_B6CC);
    LFS(1, F_M4_B6D0);
    R(5) = (uint32_t)(int16_t)gm_u16(R(5) + R(6));
    STFS(R(31) + 800, 5);
    STFS(R(31) + 804, 4);
    STFS(R(31) + 792, 3);
    STFS(R(31) + 796, 3);
    gm_set_u32(R(31) + 288, R(7));
    STFS(R(31) + 208, 5);
    STFS(R(31) + 212, 2);
    STFS(R(31) + 216, 5);
    STFS(R(31) + 244, 5);
    STFS(R(31) + 248, 1);
    STFS(R(31) + 252, 5);
    STFS(R(31) + 220, 0);
    STFS(R(31) + 224, 0);
    STFS(R(31) + 228, 0);
    gm_set_u16(R(31) + 258, R(5));
    gm_set_u32(R(31) + 1304, R(4));
    gm_set_u16(R(31) + 2196, R(0));
    R(12) = gm_u32(R(31) + 96);
    R(12) = gm_u32(R(12) + 768);
    ctx->ctr = R(12);
    ctx->lr = 0x8003DC9Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = 1;
}

/* 0x8003DCC0 daEnTogezoBase_c::initialize (vtable slot 190 (daEnTogezoBase_c's, NSMBW-Decomp's
 * order)): a leaf */
static void togezo_initialize(GM_CTX) {

}

/* 0x8003DCD0 daEnTogezoBase_c::createModel (NSMBW-Decomp's definition order): calls
 * dHeapAllocator_c::createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, nw4r::g3d::ResFile::GetResMdl,
 * m3d::mdl_c::setup, sub, nw4r::g3d::ResFile::GetResAnmChr, m3d::anmChr_c::setup, fn_8016A3A0,
 * dHeapAllocator_c::adjustFrmHeap; a 32-byte frame */
static void togezo_createModel(GM_CTX) {
    I2_FN(0x8003DCD0u);
    R(4) = GM_HA(M_HEAP_GAME_HEAPS);
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 2012;
    R(5) = gm_u32(M_HEAP_GAME_HEAPS);
    R(4) = -1;
    BL(0x8003DD04u, hle_createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl);
    R(3) = gm_u32(DVDCLASS);
    R(5) = GM_HA(STR_80306388);
    R(5) = STR_80306388;
    R(4) = STR_804278D0;
    R(3) = R(3) + 4;
    BL(0x8003DD1Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 2040, R(3));
    R(3) = R(30) + 2040;
    R(4) = STR_804278D0;
    BL(0x8003DD2Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 20, R(3));
    NV_R(31, R(3));
    R(3) = R(30) + 2044;
    R(4) = R(1) + 20;
    R(5) = R(30) + 2012;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x8003DD50u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 2044;
    BL(0x8003DD58u, hle_sub_80064BD0);
    R(3) = R(30) + 2040;
    R(4) = STR_804278D8;
    BL(0x8003DD64u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 12, R(3));
    R(3) = R(30) + 2108;
    R(4) = R(1) + 16;
    R(5) = R(1) + 12;
    gm_set_u32(R(1) + 16, R(31));
    R(6) = R(30) + 2012;
    R(7) = 0;
    BL(0x8003DD84u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = gm_u32(DVDCLASS);
    R(5) = GM_HA(STR_803063B0);
    R(5) = STR_803063B0;
    R(4) = STR_804278E0;
    R(3) = R(3) + 4;
    BL(0x8003DD9Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 2164, R(3));
    R(3) = R(30) + 2164;
    R(4) = STR_804278E0;
    BL(0x8003DDACu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 8, R(3));
    R(3) = R(30) + 2168;
    R(4) = R(1) + 8;
    R(5) = R(30) + 2012;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x8003DDCCu, hle_fn_8016A3A0);
    R(3) = R(30) + 2168;
    BL(0x8003DDD4u, hle_sub_80064BD0);
    R(3) = R(30) + 2012;
    BL(0x8003DDDCu, hle_adjustFrmHeap__16dHeapAllocator_cFv);
}

/* 0x8003DE00 daEnTogezoBase_c::execute (vtable slot 6 (daEnTogezoBase_c's, NSMBW-Decomp's order)):
 * calls fn_80065110, fn_800A0DC0, daEnTogezoBase_c::checkRyusa, daEnTogezoBase_c::ryusaEffect,
 * daEnShell_c::cullCheck; virtual calls; a 16-byte frame */
static void togezo_execute(GM_CTX) {
    I2_FN(0x8003DE00u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    ctx->lr = 0x8003DE28u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(31);
    BL(0x8003DE30u, hle_fn_80065110);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u8(R(31) + 912);
        if (CMPS(R(0), 0) == 0) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            ctx->lr = 0x8003DE6Cu; ppc_call_indirect(ctx, base, ctx->ctr);
            R(12) = gm_u32(R(3) + 0);
            R(4) = GM_HA(D_80358004);
            R(4) = D_80358004;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            ctx->lr = 0x8003DE84u; ppc_call_indirect(ctx, base, ctx->ctr);
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) |R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = R(31);
                BL(0x8003DE9Cu, hle_fn_8003E350);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = R(31);
                    BL(0x8003DEACu, hle_fn_8003E3E0);
                }
            }
        }
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 772);
        ctx->ctr = R(12);
        ctx->lr = 0x8003DEC0u; ppc_call_indirect(ctx, base, ctx->ctr);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31);
            BL(0x8003DED0u, hle_fn_80039E50);
        }
        R(3) = 1;
    } else {
        R(3) = R(31);
        R(4) = 0;
        BL(0x8003DE44u, hle_fn_800A0DC0);
        R(3) = 1;
    }
}

/* 0x8003DEF0 daEnTogezoBase_c::isCullCheckOk (vtable slot 191 (daEnTogezoBase_c's, NSMBW-Decomp's
 * order)): a leaf */
static void togezo_isCullCheckOk(GM_CTX) {
    R(3) = 1;
}

/* 0x8003DF00 daEnTogezoBase_c::draw (vtable slot 9 (daEnTogezoBase_c's, NSMBW-Decomp's order)):
 * calls daEnTogezoBase_c::drawPaipo, daEnShell_c::drawShell, daEnTogezoBase_c::drawTogezo; a
 * 16-byte frame */
static void togezo_draw(GM_CTX) {
    I2_FN(0x8003DF00u);
    R(0) = gm_u32(R(3) + 1916);
    if (CMPS(R(0), 2) != 0) {
        if (CMPS(R(0), 0) != 0) {
            BL(0x8003DF34u, hle_fn_8003E210);
        } else {
            BL(0x8003DF2Cu, hle_fn_800387D0);
        }
    } else {
        BL(0x8003DF1Cu, hle_fn_8003E220);
    }
    R(3) = 1;
}

/* 0x8003DF50 daEnTogezoBase_c::calcMdl (NSMBW-Decomp's definition order): calls
 * daEnTogezoBase_c::calcPaipoMdl, daEnShell_c::calcShellMdl, daEnTogezoBase_c::calcTogezoMdl;
 * virtual calls; a 16-byte frame */
static void togezo_calcMdl(GM_CTX) {
    I2_FN(0x8003DF50u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 776);
    ctx->ctr = R(12);
    ctx->lr = 0x8003DF74u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = gm_u32(R(31) + 1916);
    if (CMPS(R(0), 2) != 0) {
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(31);
            BL(0x8003DFA8u, hle_fn_8003E0D0);
        } else {
            R(3) = R(31);
            BL(0x8003DF9Cu, hle_fn_80038360);
        }
    } else {
        R(3) = R(31);
        BL(0x8003DF88u, hle_fn_8003DFD0);
    }
}

/* 0x8003DFC0 daEnTogezoBase_c::calcCatchPos (vtable slot 192 (daEnTogezoBase_c's, NSMBW-Decomp's
 * order)): a leaf */
static void togezo_calcCatchPos(GM_CTX) {

}

/* 0x8003DFD0 daEnTogezoBase_c::calcPaipoMdl (NSMBW-Decomp's definition order): calls fn_80064AF0,
 * PSMTXTrans, mMtx::applyRotationY, mMtx::applyRotationX, mMtx::applyRotationZ,
 * m3d::mdl_c::setDrawMatrix, m3d::mdl_c::setScale, m3d::mdl_c::calcWorld; a 64-byte frame */
static void togezo_calcPaipoMdl(GM_CTX) {
    I2_FN(0x8003DFD0u);
    R(5) = 1;
    R(4) = R(1) + 20;
    NV_R(31, R(3));
    LFS(0, R(3) + 180);
    LFS(1, R(3) + 176);
    LFS(2, R(3) + 172);
    STFS(R(1) + 40, 2);
    STFS(R(1) + 44, 1);
    STFS(R(1) + 48, 0);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 256);
    gm_set_u16(R(1) + 20, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
    gm_set_u16(R(1) + 22, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 260);
    R(3) = R(1) + 40;
    gm_set_u16(R(1) + 24, R(0));
    BL(0x8003E024u, hle_fn_80064AF0);
    LFS(3, R(1) + 48);
    R(3) = R(31) + 124;
    LFS(2, R(1) + 44);
    LFS(1, R(1) + 40);
    BL(0x8003E038u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(R(1) + 22);
    R(3) = R(31) + 124;
    gm_set_u16(R(1) + 16, R(0));
    R(4) = R(1) + 16;
    BL(0x8003E04Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(R(1) + 20);
    R(3) = R(31) + 124;
    gm_set_u16(R(1) + 12, R(0));
    R(4) = R(1) + 12;
    BL(0x8003E060u, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(R(1) + 24);
    R(3) = R(31) + 124;
    gm_set_u16(R(1) + 8, R(0));
    R(4) = R(1) + 8;
    BL(0x8003E074u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 2168;
    R(4) = R(31) + 124;
    BL(0x8003E080u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(2, R(31) + 1132);
    R(3) = R(31) + 2168;
    LFS(1, R(31) + 1128);
    R(4) = R(1) + 28;
    LFS(0, R(31) + 1124);
    STFS(R(1) + 28, 0);
    STFS(R(1) + 32, 1);
    STFS(R(1) + 36, 2);
    BL(0x8003E0A4u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 2168;
    R(4) = 0;
    BL(0x8003E0B0u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x8003E0D0 daEnTogezoBase_c::calcTogezoMdl (NSMBW-Decomp's definition order): calls fn_80064AF0,
 * PSMTXTrans, mMtx::applyRotationY, mMtx::applyRotationZ, PSMTXConcat, mMtx::applyRotationX,
 * m3d::mdl_c::setDrawMatrix, m3d::mdl_c::setScale, m3d::mdl_c::calcWorld; a 160-byte frame */
static void togezo_calcTogezoMdl(GM_CTX) {
    I2_FN(0x8003E0D0u);
    R(5) = 1;
    R(4) = R(1) + 20;
    NV_R(31, R(3));
    LFS(0, R(3) + 180);
    LFS(1, R(3) + 176);
    LFS(2, R(3) + 172);
    STFS(R(1) + 40, 2);
    STFS(R(1) + 44, 1);
    STFS(R(1) + 48, 0);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 256);
    gm_set_u16(R(1) + 20, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
    gm_set_u16(R(1) + 22, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 260);
    R(3) = R(1) + 40;
    gm_set_u16(R(1) + 24, R(0));
    BL(0x8003E124u, hle_fn_80064AF0);
    LFS(3, R(1) + 48);
    R(3) = R(31) + 124;
    LFS(2, R(1) + 44);
    LFS(1, R(1) + 40);
    BL(0x8003E138u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(R(1) + 22);
    R(3) = R(31) + 124;
    gm_set_u16(R(1) + 16, R(0));
    R(4) = R(1) + 16;
    BL(0x8003E14Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(R(1) + 24);
    R(3) = R(31) + 124;
    gm_set_u16(R(1) + 12, R(0));
    R(4) = R(1) + 12;
    BL(0x8003E160u, hle_applyRotationZ__4mMtxFPs);
    LFS(1, F_0_B6C0);
    R(3) = R(1) + 104;
    LFS(2, F_6_B6CC);
    ctx->f[3].u = ctx->f[1].u;
    BL(0x8003E174u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 124;
    R(4) = R(1) + 104;
    R(5) = R(3);
    BL(0x8003E184u, PSMTXConcat_801C0540);
    R(0) = gm_u16(R(1) + 20);
    R(3) = R(31) + 124;
    gm_set_u16(R(1) + 8, R(0));
    R(4) = R(1) + 8;
    BL(0x8003E198u, hle_applyRotationX__4mMtxFPs);
    LFS(1, F_0_B6C0);
    R(3) = R(1) + 56;
    LFS(2, F_M6);
    ctx->f[3].u = ctx->f[1].u;
    BL(0x8003E1ACu, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 124;
    R(4) = R(1) + 56;
    R(5) = R(3);
    BL(0x8003E1BCu, PSMTXConcat_801C0540);
    R(3) = R(31) + 2044;
    R(4) = R(31) + 124;
    BL(0x8003E1C8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(2, R(31) + 1132);
    R(3) = R(31) + 2044;
    LFS(1, R(31) + 1128);
    R(4) = R(1) + 28;
    LFS(0, R(31) + 1124);
    STFS(R(1) + 28, 0);
    STFS(R(1) + 32, 1);
    STFS(R(1) + 36, 2);
    BL(0x8003E1ECu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 2044;
    R(4) = 0;
    BL(0x8003E1F8u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x8003E210 daEnTogezoBase_c::drawTogezo (NSMBW-Decomp's definition order): virtual calls */
static void togezo_drawTogezo(GM_CTX) {
    { uint32_t ea_ = R(3) + 2044; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x8003E220 daEnTogezoBase_c::drawPaipo (NSMBW-Decomp's definition order): virtual calls */
static void togezo_drawPaipo(GM_CTX) {
    { uint32_t ea_ = R(3) + 2168; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x8003E230 daEnTogezoBase_c::deleteReady (vtable slot 12 (daEnTogezoBase_c's, NSMBW-Decomp's
 * order)): a leaf */
static void togezo_deleteReady(GM_CTX) {

}

/* 0x8003E240 daEnTogezoBase_c::doDelete (vtable slot 3 (daEnTogezoBase_c's, NSMBW-Decomp's order)):
 * calls fn_8016A5D0; virtual calls; a 16-byte frame */
static void togezo_doDelete(GM_CTX) {
    I2_FN(0x8003E240u);
    NV_R(31, R(3));
    BL(0x8003E258u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 2032);
    if (CMPU(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(31) + 2108);
        R(3) = R(31) + 2108;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ctx->lr = 0x8003E278u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(31) + 2044);
        R(3) = R(31) + 2044;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ctx->lr = 0x8003E28Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(31) + 2168);
        R(3) = R(31) + 2168;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ctx->lr = 0x8003E2A0u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
    R(3) = 1;
}

/* 0x8003E2C0 daEnTogezoBase_c::setAfterSleepState (vtable slot 182 (daEnTogezoBase_c's,
 * NSMBW-Decomp's order)): virtual calls */
static void togezo_setAfterSleepState(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(4) = GM_HA(D_80353CA8);
    R(5) = D_8042B6B0;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = D_80353CA8;
    LFS(0, R(5) + R(0));
    STFS(R(3) + 232, 0);
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x8003E2F0 daEnTogezoBase_c::specialFumiProc (vtable slot 179 (daEnTogezoBase_c's, NSMBW-Decomp's
 * order)): virtual calls; a 16-byte frame */
static void togezo_specialFumiProc(GM_CTX) {
    I2_FN(0x8003E2F0u);
    R(0) = gm_u8(R(3) + 1988);
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 544);
        ctx->ctr = R(12);
        ctx->lr = 0x8003E320u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x8003E340 daEnTogezoBase_c::specialFumiProc_Yoshi (vtable slot 180 (daEnTogezoBase_c's,
 * NSMBW-Decomp's order)): a leaf */
static void togezo_specialFumiProc_Yoshi(GM_CTX) {
    R(0) = gm_u8(R(3) + 1988);
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x8003E350 daEnTogezoBase_c::checkRyusa (NSMBW-Decomp's definition order): calls dBc_c::isFoot,
 * Actor_GetVec3WithValuesAdded, dBc_c::getUnitType, dBc_c::getUnitKind; a 32-byte frame */
static void togezo_checkRyusa(GM_CTX) {
    I2_FN(0x8003E350u);
    NV_R(30, R(3));
    R(3) = R(3) + 492;
    BL(0x8003E370u, hle_isFoot__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(4) = R(30);
        R(3) = R(1) + 8;
        BL(0x8003E384u, hle_Actor_GetVec3WithValuesAdded);
        LFS(1, R(1) + 8);
        LFS(2, R(1) + 12);
        R(3) = gm_u8(R(30) + 911);
        BL(0x8003E394u, hle_getUnitType__5dBc_cFffUc);
        NV_R(31, R(3));
        LFS(1, R(1) + 8);
        LFS(2, R(1) + 12);
        R(3) = gm_u8(R(30) + 911);
        BL(0x8003E3A8u, hle_getUnitKind__5dBc_cFffUc);
        R(0) = R(31) & 0x8000u;
        CR0(ctx, R(0));
        R(0) = rotl32(R(3), 16) & 0xFFu;
        if (!CR_BIT(ctx, 2)) {
            if (CMPU(R(0), 0x3u) == 0) {
                R(3) = 1;
                return;
            }
        }
    }
    R(3) = 0;
}

/* 0x8003E3E0 daEnTogezoBase_c::ryusaEffect (NSMBW-Decomp's definition order): calls
 * Actor_GetVec3WithValuesAdded; virtual calls; a 48-byte frame */
static void togezo_ryusaEffect(GM_CTX) {
    I2_FN(0x8003E3E0u);
    NV_R(31, R(3));
    R(3) = R(1) + 20;
    R(4) = R(31);
    BL(0x8003E400u, hle_Actor_GetVec3WithValuesAdded);
    LFS(2, R(1) + 24);
    R(4) = GM_HA(STR_803063C0);
    LFS(1, R(1) + 20);
    R(3) = R(31) + 2204;
    LFS(0, F_5500_B6DC);
    R(4) = STR_803063C0;
    STFS(R(1) + 8, 1);
    R(6) = R(1) + 8;
    R(5) = 0;
    R(7) = 0;
    STFS(R(1) + 12, 2);
    R(8) = 0;
    STFS(R(1) + 16, 0);
    R(12) = gm_u32(R(31) + 2204);
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    ctx->lr = 0x8003E444u; ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x8003E460 daEnTogezoBase_c::setPlayerDamage (vtable slot 176 (daEnTogezoBase_c's, NSMBW-Decomp's
 * order)): calls fn_80064A30; virtual calls; a 16-byte frame */
static void togezo_setPlayerDamage(GM_CTX) {
    I2_FN(0x8003E460u);
    R(5) = 0;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 96);
    R(4) = R(30);
    R(12) = gm_u32(R(12) + 1012);
    ctx->ctr = R(12);
    ctx->lr = 0x8003E498u; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(0) = gm_u32(R(30) + 1916);
        if (CMPS(R(0), 0) != 0) {
            LFS(3, R(30) + 172);
            LFS(2, R(30) + 208);
            LFS(1, R(31) + 172);
            LFS(0, R(31) + 208);
            FS(2, F(3) + F(2));
            FS(1, F(1) + F(0));
            BL(0x8003E4C8u, hle_fn_80064A30);
            R(0) = gm_u8(R(30) + 840);
            R(4) = R(3) & 0xFFu;
            if (CMPU(R(0), R(4)) != 0) {
                LFS(1, R(30) + 232);
                R(0) = rotl32(R(4), 1) & 0x1FEu;
                LFS(0, R(30) + 244);
                R(3) = D_8042B6BC;
                ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
                R(0) = (uint32_t)(int16_t)gm_u16(R(3) + R(0));
                ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
                gm_set_u8(R(30) + 840, R(4));
                gm_set_u16(R(30) + 258, R(0));
                STFS(R(30) + 232, 1);
                STFS(R(30) + 244, 0);
            }
        }
        R(3) = 1;
    }
}

/* 0x8003E530 daEnTogezoBase_c::turnProc (vtable slot 183 (daEnTogezoBase_c's, NSMBW-Decomp's
 * order)): calls abs; a 32-byte frame */
static void togezo_turnProc(GM_CTX) {
    I2_FN(0x8003E530u);
    R(5) = D_8042B6B8;
    R(4) = D_8042B6BC;
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + 840);
    R(7) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
    R(6) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = (uint32_t)(int16_t)gm_u16(R(5) + R(6));
    NV_R(30, (uint32_t)(int16_t)gm_u16(R(4) + R(6)));
    R(0) = R(7) + R(0);
    gm_set_u16(R(3) + 258, R(0));
    R(3) = R(30);
    BL(0x8003E578u, abs_802DE514);
    NV_R(31, R(3));
    R(3) = (uint32_t)(int16_t)gm_u16(R(29) + 258);
    BL(0x8003E584u, abs_802DE514);
    if (CMPS(R(3), R(31)) < 0) {
        R(3) = 0;
    } else {
        gm_set_u16(R(29) + 258, R(30));
        R(3) = 1;
    }
}

/* 0x8003E5C0 daEnTogezoBase_c::setEatSpitOut (vtable slot 33 (daEnTogezoBase_c's, NSMBW-Decomp's
 * order)): calls daEnShell_c::setSlideThrowSpeed; virtual calls; a 16-byte frame */
static void togezo_setEatSpitOut(GM_CTX) {
    I2_FN(0x8003E5C0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 164);
    ctx->ctr = R(12);
    ctx->lr = 0x8003E5ECu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = gm_u8(R(31) + 840);
    R(3) = R(31);
    gm_set_u8(R(30) + 840, R(0));
    R(12) = gm_u32(R(31) + 96);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    ctx->lr = 0x8003E608u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = gm_u8(R(3) + 0);
    R(3) = R(30);
    gm_set_u8(R(30) + 909, R(0));
    R(4) = R(31);
    BL(0x8003E61Cu, hle_fn_8003A240);
    NV_R(31, 1);
    gm_set_u8(R(30) + 1988, R(31));
    R(3) = R(30);
    R(12) = gm_u32(R(30) + 96);
    R(12) = gm_u32(R(12) + 156);
    ctx->ctr = R(12);
    ctx->lr = 0x8003E638u; ppc_call_indirect(ctx, base, ctx->ctr);
    LFS(2, F_1_B6D4);
    R(3) = 0x10000u;
    R(10) = 0;
    LFS(1, F_0_B6C0);
    LFS(0, F_6_B6CC);
    R(9) = R(3) - 16384;
    R(0) = R(3) - 32768;
    R(8) = -16384;
    R(7) = 16384;
    R(6) = 28672;
    R(5) = 20480;
    STFS(R(30) + 220, 2);
    R(4) = GM_HA(D_80353A64);
    R(3) = R(30);
    STFS(R(30) + 224, 2);
    R(4) = D_80353A64;
    STFS(R(30) + 228, 2);
    gm_set_u32(R(30) + 1556, R(10));
    gm_set_u32(R(30) + 1560, R(10));
    gm_set_u32(R(30) + 1564, R(9));
    gm_set_u32(R(30) + 1568, R(31));
    gm_set_u32(R(30) + 1572, R(8));
    gm_set_u32(R(30) + 1576, R(7));
    gm_set_u32(R(30) + 1580, R(10));
    gm_set_u32(R(30) + 1584, R(31));
    gm_set_u32(R(30) + 1588, R(6));
    gm_set_u32(R(30) + 1592, R(5));
    gm_set_u32(R(30) + 1596, R(0));
    STFS(R(30) + 208, 1);
    STFS(R(30) + 212, 0);
    STFS(R(30) + 216, 1);
    R(12) = gm_u32(R(30) + 96);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    ctx->lr = 0x8003E6C4u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = 1;
}

/* 0x8003E6E0 daEnTogezoBase_c::createIceActor (vtable slot 137 (daEnTogezoBase_c's, NSMBW-Decomp's
 * order)): calls dIceMng_c::createIce, __destroy_arr; a 96-byte frame */
static void togezo_createIceActor(GM_CTX) {
    I2_FN(0x8003E6E0u);
    R(0) = gm_u8(D_80429C70);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(5) = GM_HA(D_80353ED8);
        LFS(1, F_1_15);
        R(4) = D_80353ED8;
        LFS(0, F_1_B6D4);
        R(0) = 1;
        STFS(D_80353ED8, 1);
        STFS(R(4) + 4, 1);
        STFS(R(4) + 8, 1);
        STFS(R(4) + 12, 1);
        STFS(R(4) + 16, 1);
        STFS(R(4) + 20, 1);
        STFS(R(4) + 24, 0);
        STFS(R(4) + 28, 0);
        STFS(R(4) + 32, 0);
        gm_set_u8(D_80429C70, R(0));
    }
    R(0) = gm_u32(R(3) + 1916);
    R(5) = GM_HA(D_802EE834);
    LFS(3, R(3) + 180);
    R(4) = GM_HA(D_80353ED8);
    R(7) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = D_802EE834;
    LFS(2, R(3) + 172);
    R(0) = (int32_t)R(0) * 12;
    LFS(1, R(3) + 176);
    R(4) = D_80353ED8;
    R(6) = 0;
    LFS(0, R(5) + R(7));
    R(7) = R(4) + R(0);
    FS(1, F(1) - F(0));
    gm_set_u32(R(1) + 24, R(6));
    LFS(4, R(7) + 8);
    R(4) = R(1) + 20;
    gm_set_u32(R(1) + 28, R(6));
    R(5) = 1;
    gm_set_u32(R(1) + 32, R(6));
    R(3) = R(3) + 1156;
    LFS(5, R(7) + 4);
    gm_set_u32(R(1) + 40, R(6));
    LFS(6, R(7) + 0);
    gm_set_u32(R(1) + 36, R(6));
    LFS(0, F_0_B6C0);
    gm_set_u32(R(1) + 44, R(6));
    gm_set_u32(R(1) + 48, R(6));
    gm_set_u32(R(1) + 52, R(6));
    gm_set_u32(R(1) + 56, R(6));
    gm_set_u32(R(1) + 60, R(6));
    gm_set_u32(R(1) + 64, R(6));
    gm_set_u32(R(1) + 68, R(6));
    gm_set_u32(R(1) + 72, R(6));
    gm_set_u32(R(1) + 76, R(6));
    STFS(R(1) + 8, 2);
    STFS(R(1) + 12, 1);
    STFS(R(1) + 16, 3);
    gm_set_u32(R(1) + 20, R(6));
    STFS(R(1) + 24, 2);
    STFS(R(1) + 28, 1);
    STFS(R(1) + 32, 3);
    STFS(R(1) + 36, 6);
    STFS(R(1) + 40, 5);
    STFS(R(1) + 44, 4);
    STFS(R(1) + 48, 0);
    STFS(R(1) + 52, 0);
    STFS(R(1) + 56, 0);
    STFS(R(1) + 60, 0);
    STFS(R(1) + 64, 0);
    STFS(R(1) + 68, 0);
    STFS(R(1) + 72, 0);
    STFS(R(1) + 76, 0);
    BL(0x8003E810u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    R(4) = GM_HA(FN_D_ICE_INFO_DT);
    NV_R(31, R(3));
    R(3) = R(1) + 20;
    R(5) = 60;
    R(4) = FN_D_ICE_INFO_DT;
    R(6) = 1;
    BL(0x8003E82Cu, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x8003E850 daEnTogezoBase_c::pipoRolling (NSMBW-Decomp's definition order): calls abs; a 32-byte
 * frame */
static void togezo_pipoRolling(GM_CTX) {
    I2_FN(0x8003E850u);
    LFS(2, F_0_5_B6E4);
    LFS(0, F_4096);
    NV_R(29, R(3));
    LFS(1, R(3) + 232);
    FS(1, F(2) * F(1));
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    F(1) = frsp(F(1));
    FS(0, F(0) * F(1));
    ctx->f[0].u = fctiw_bits(F(0), 1);
    { uint32_t ea_ = (R(1) + 8); st64(base, ea_, ctx->f[0].u); }
    NV_R(30, gm_u32(R(1) + 12));
    if (CMPS(R(30), 1024) > 0) {
        NV_R(30, 1024);
    }
    NV_R(31, (uint32_t)(int16_t)gm_u16(R(3) + 2188));
    R(3) = R(31);
    BL(0x8003E8ACu, abs_802DE514);
    if (CMPS(R(3), R(30)) <= 0) {
        R(0) = 0;
        gm_set_u16(R(29) + 2188, R(0));
    } else {
        R(3) = (uint32_t)(int16_t)gm_u16(R(29) + 2188);
        NV_R(30, R(31));
        R(0) = R(3) + 32;
        gm_set_u16(R(29) + 2188, R(0));
    }
    R(3) = (uint32_t)(int16_t)gm_u16(R(29) + 256);
    R(0) = (uint32_t)(int16_t)R(30);
    R(0) = R(3) + R(0);
    gm_set_u16(R(29) + 256, R(0));
}

/* 0x8003E900 daEnTogezoBase_c::pipoWallBound (NSMBW-Decomp's definition order): a leaf */
static void togezo_pipoWallBound(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(4) = D_8042B6BC;
    LFS(1, R(3) + 244);
    R(5) = R(0) ^ 0x1u;
    LFS(0, R(3) + 232);
    R(0) = rotl32(R(5), 1) & 0xFFFFFFFEu;
    ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
    R(0) = (uint32_t)(int16_t)gm_u16(R(4) + R(0));
    gm_set_u8(R(3) + 840, R(5));
    gm_set_u16(R(3) + 258, R(0));
    STFS(R(3) + 244, 1);
    STFS(R(3) + 232, 0);
}

/* 0x8003E940 daEnTogezoBase_c::block_hit_init (vtable slot 23 (daEnTogezoBase_c's, NSMBW-Decomp's
 * order)): calls dEn_c::kill, fn_800954D0, dAudio::cvtSndObjctPos, SndObjctCmnEmy::startSound,
 * dBc_c::set; virtual calls; a 48-byte frame */
static void togezo_block_hit_init(GM_CTX) {
    I2_FN(0x8003E940u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1112);
    gm_set_u8(R(3) + 840, R(0));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 764);
    ctx->ctr = R(12);
    ctx->lr = 0x8003E970u; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(3), 0) == 0) {
        LFS(2, R(31) + 176);
        R(3) = R(31);
        LFS(1, R(31) + 172);
        R(4) = R(1) + 24;
        LFS(0, F_5500_B6DC);
        STFS(R(1) + 16, 1);
        STFS(R(1) + 20, 2);
        STFS(R(1) + 24, 1);
        STFS(R(1) + 28, 2);
        STFS(R(1) + 32, 0);
        BL(0x8003E9B0u, hle_fn_800954D0);
        NV_R(30, gm_u32(D_AUDIO_G_P_SND_OBJ_EMY));
        R(3) = R(1) + 8;
        R(4) = R(31) + 172;
        BL(0x8003E9C0u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
        R(3) = R(30);
        R(5) = R(1) + 8;
        R(4) = 379;
        R(6) = 0;
        BL(0x8003E9D4u, hle_startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul);
        R(0) = gm_u8(R(31) + 840);
        R(4) = GM_HA(D_8042C1B0);
        LFS(1, F_0_B6C0);
        R(5) = 1;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = D_8042C1B0;
        LFS(3, F_0_5_B6E4);
        R(3) = R(31) + 916;
        LFS(0, R(4) + R(0));
        LFS(2, F_3_5_B6EC);
        FS(3, F(3) * F(0));
        LFS(0, F_6_B6CC);
        gm_set_u8(R(31) + 1988, R(5));
        STFS(R(31) + 232, 3);
        STFS(R(31) + 236, 2);
        STFS(R(31) + 240, 1);
        STFS(R(31) + 208, 1);
        STFS(R(31) + 212, 0);
        STFS(R(31) + 216, 1);
        R(12) = gm_u32(R(31) + 916);
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        ctx->lr = 0x8003EA30u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(3) + 0);
        NV_R(30, GM_HA(D_803539E4));
        R(4) = D_803539E4;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        ctx->lr = 0x8003EA48u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) |R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(4) = R(30) + 14820;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            ctx->lr = 0x8003EA88u; ppc_call_indirect(ctx, base, ctx->ctr);
        } else {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 12);
            ctx->ctr = R(12);
            ctx->lr = 0x8003EA6Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        }
        R(3) = 0x10000u;
        R(6) = 0;
        R(11) = R(3) - 16384;
        R(10) = 1;
        R(0) = R(3) - 32768;
        R(9) = 28672;
        R(8) = 20480;
        R(5) = GM_HA(D_802EE7D0);
        gm_set_u32(R(31) + 1556, R(6));
        R(4) = R(31);
        R(3) = R(31) + 492;
        R(5) = D_802EE7D0;
        gm_set_u32(R(31) + 1560, R(6));
        R(6) = R(31) + 1556;
        R(7) = R(31) + 1584;
        gm_set_u32(R(31) + 1564, R(11));
        gm_set_u32(R(31) + 1584, R(10));
        gm_set_u32(R(31) + 1588, R(9));
        gm_set_u32(R(31) + 1592, R(8));
        gm_set_u32(R(31) + 1596, R(0));
        BL(0x8003EADCu, hle_set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c);
    } else {
        R(3) = R(31);
        BL(0x8003E980u, hle_kill__5dEn_cFv);
    }
}

/* 0x8003EB00 daEnTogezoBase_c::isBlockHitDeath (vtable slot 189 (daEnShell_c's, NSMBW-Decomp's
 * order)): a leaf */
static void togezo_isBlockHitDeath(GM_CTX) {
    R(0) = gm_u32(R(3) + 1916);
    R(4) = 0;
    if (CMPS(R(0), 2) == 0) {
        R(0) = gm_u32(R(3) + 4);
        R(0) = rotl32(R(0), 28) & 0x1u;
        if (CMPU(R(0), 0x1u) == 0) {
            R(4) = 1;
        }
    }
    R(3) = R(4);
}

/* 0x8003EB30 daEnTogezoBase_c::isDieShell (vtable slot 186 (daEnTogezoBase_c's, NSMBW-Decomp's
 * order)): a leaf */
static void togezo_isDieShell(GM_CTX) {
    R(4) = gm_u32(R(3) + 1916);
    { uint32_t a_ = R(4); R(3) = 0x2u - a_; ctx->xer_ca = 0x2u >= a_; }
    R(0) = R(4) - 2;
    R(0) = R(3) |R(0);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x8003EB50 daEnTogezoBase_c::landonEffect (NSMBW-Decomp's definition order): calls
 * dBc_c::getUnitType, dBc_c::getUnitKind, dBc_c::getFootAttr, mEf::createEffect; a 48-byte frame */
static void togezo_landonEffect(GM_CTX) {
    I2_FN(0x8003EB50u);
    do {
        LFS(3, F_5500_B6DC);
        NV_R(29, R(3));
        LFS(0, R(3) + 176);
        LFS(2, R(3) + 172);
        FS(4, F(0) + F(1));
        LFS(0, F_8_B6C4);
        STFS(R(1) + 8, 2);
        ctx->f[1].u = ctx->f[2].u;
        STFS(R(1) + 12, 4);
        FS(2, F(4) - F(0));
        STFS(R(1) + 16, 3);
        R(3) = gm_u8(R(3) + 911);
        BL(0x8003EB9Cu, hle_getUnitType__5dBc_cFffUc);
        LFS(2, R(1) + 12);
        NV_R(30, R(3));
        LFS(0, F_8_B6C4);
        LFS(1, R(1) + 8);
        FS(2, F(2) - F(0));
        R(3) = gm_u8(R(29) + 911);
        BL(0x8003EBB8u, hle_getUnitKind__5dBc_cFffUc);
        NV_R(31, rotl32(R(3), 16) & 0xFFu);
        R(3) = R(29) + 492;
        BL(0x8003EBC4u, hle_getFootAttr__5dBc_cFv);
        R(0) = R(3) & 0xFFFFu;
        if (CMPU(R(0), 0xCu) != 0) {
            R(0) = R(30) & 0x8000u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                if (CMPU(R(31), 0x3u) == 0) {
                    break;
                }
            }
            R(3) = GM_HA(STR_803063E4);
            R(5) = R(1) + 8;
            R(3) = STR_803063E4;
            R(4) = 0;
            R(6) = 0;
            R(7) = 0;
            BL(0x8003EC1Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
            return;
        }
    } while (0);
    R(3) = GM_HA(STR_803063D0);
    R(5) = R(1) + 8;
    R(3) = STR_803063D0;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x8003EBFCu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x8003EC40 daEnTogezoBase_c::initializeState_DieFall (vtable slot 92, its StateID): calls
 * daEnShell_c::initializeState_DieFall; a 16-byte frame */
static void togezo_initializeState_DieFall(GM_CTX) {
    I2_FN(0x8003EC40u);
    NV_R(31, R(3));
    BL(0x8003EC58u, hle_fn_8003BE00);
    R(0) = gm_u32(R(31) + 1916);
    if (CMPS(R(0), 2) == 0) {
        R(0) = 0;
        gm_set_u16(R(31) + 258, R(0));
    }
}

/* 0x8003EC80 daEnTogezoBase_c::finalizeState_DieFall (vtable slot 94, its StateID): calls
 * daEnShell_c::finalizeState_DieFall */
static void togezo_finalizeState_DieFall(GM_CTX) {
    hle_fn_8003BE70(ctx, base);
}

/* 0x8003EC90 daEnTogezoBase_c::executeState_DieFall (vtable slot 93, its StateID): calls
 * HandleYSpeed, doSpriteMovement, daEnShell_c::executeState_DieFall; a 48-byte frame */
static void togezo_executeState_DieFall(GM_CTX) {
    I2_FN(0x8003EC90u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1916);
    if (CMPS(R(0), 2) != 0) {
        BL(0x8003ED54u, hle_fn_8003BE80);
    } else {
        R(5) = gm_u8(R(3) + 1113);
        R(4) = D_8042B6F0;
        R(0) = gm_u8(R(3) + 1117);
        R(5) = rotl32(R(5), 1) & 0xFFFFFFFEu;
        R(6) = (uint32_t)(int16_t)gm_u16(D_8042C2DC);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        R(7) = (uint32_t)(int16_t)gm_u16(R(4) + R(5));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x43300000u;
            R(5) = R(6) ^ 0x80000000u;
            gm_set_u32(R(1) + 12, R(5));
            R(0) = R(7) ^ 0x80000000u;
            { uint32_t ea_ = D_I2F_SIGNED_B6F8; ctx->f[3].u = ld64(base, ea_); }
            gm_set_u32(R(1) + 8, R(4));
            LFS(2, F_0_5_C1C4);
            { uint32_t ea_ = (R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
            gm_set_u32(R(1) + 28, R(0));
            FS(1, F(0) - F(3));
            gm_set_u32(R(1) + 24, R(4));
            { uint32_t ea_ = (R(1) + 24); ctx->f[0].u = ld64(base, ea_); }
            FS(1, F(1) * F(2));
            FS(0, F(0) - F(3));
            ctx->f[1].u = fctiw_bits(F(1), 1);
            FS(0, F(0) * F(2));
            { uint32_t ea_ = (R(1) + 16); st64(base, ea_, ctx->f[1].u); }
            R(6) = gm_u32(R(1) + 20);
            ctx->f[0].u = fctiw_bits(F(0), 1);
            { uint32_t ea_ = (R(1) + 32); st64(base, ea_, ctx->f[0].u); }
            R(7) = gm_u32(R(1) + 36);
        }
        R(4) = (uint32_t)(int16_t)gm_u16(R(3) + 256);
        R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
        R(4) = R(4) + R(6);
        gm_set_u16(R(3) + 256, R(4));
        R(0) = R(0) + R(7);
        gm_set_u16(R(3) + 258, R(0));
        R(3) = R(31);
        BL(0x8003ED44u, hle_HandleYSpeed);
        R(3) = R(31);
        BL(0x8003ED4Cu, hle_doSpriteMovement);
    }
}

/* 0x8003ED70 daEnTogezoBase_c::initializeState_Pipo (NSMBW-Decomp's definition order): a leaf */
static void togezo_initializeState_Pipo(GM_CTX) {
    LFS(1, F_0_B6C0);
    R(4) = 2;
    LFS(0, F_M4_B6D0);
    R(0) = 0;
    LFS(2, F_M1);
    STFS(R(3) + 232, 2);
    gm_set_u32(R(3) + 1916, R(4));
    STFS(R(3) + 208, 1);
    STFS(R(3) + 212, 1);
    STFS(R(3) + 216, 1);
    STFS(R(3) + 360, 1);
    STFS(R(3) + 248, 0);
    STFS(R(3) + 280, 0);
    gm_set_u32(R(3) + 2200, R(0));
}

/* 0x8003EDB0 daEnTogezoBase_c::finalizeState_Pipo (NSMBW-Decomp's definition order): a leaf */
static void togezo_finalizeState_Pipo(GM_CTX) {
    LFS(1, F_0_B6C0);
    LFS(0, F_M0_1875_B704);
    STFS(R(3) + 284, 1);
    STFS(R(3) + 276, 0);
}

/* 0x8003EDD0 daEnTogezoBase_c::executeState_Pipo (NSMBW-Decomp's definition order): calls
 * HandleXSpeed, fn_8006CE70, doSpriteMovement, daEnTogezoBase_c::pipoRolling, fn_80096F60,
 * dBc_c::checkHead, fn_80097050, dBc_c::set, daEnTogezoBase_c::pipoWallBound, dBc_c::isFoot,
 * dEn_c::stuffRelatingToCollisions, daEnTogezoBase_c::landonEffect, dBc_c::getFootAttr,
 * dAudio::cvtSndObjctPos, SndObjctCmnEmy::startSound,
 * dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3; virtual calls; a 32-byte frame */
static void togezo_executeState_Pipo(GM_CTX) {
    I2_FN(0x8003EDD0u);
    NV_R(31, R(3));
    BL(0x8003EDECu, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x8003EDF4u, hle_fn_8006CE70);
    R(3) = R(31);
    BL(0x8003EDFCu, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x8003EE04u, hle_fn_8003E850);
    R(3) = R(31);
    BL(0x8003EE0Cu, hle_fn_80096F60);
    R(4) = gm_u32(R(31) + 628);
    R(3) = R(31) + 492;
    BL(0x8003EE18u, hle_checkHead__5dBc_cFUl);
    R(3) = R(31);
    BL(0x8003EE20u, hle_fn_80097050);
    R(4) = gm_u32(R(31) + 1556);
    R(0) = R(4) & 0x80000000u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 628);
        if (CMPS(R(0), 0) == 0) {
            R(3) = gm_u32(R(31) + 1568);
            R(6) = R(4) & 0x7FFFFFFFu;
            R(0) = gm_u32(R(31) + 1584);
            R(4) = R(31);
            R(5) = R(3) & 0x7FFFFFFFu;
            gm_set_u32(R(31) + 1556, R(6));
            R(0) = R(0) & 0x7FFFFFFFu;
            R(3) = R(31) + 492;
            gm_set_u32(R(31) + 1568, R(5));
            R(5) = R(31) + 1568;
            R(6) = R(31) + 1556;
            R(7) = R(31) + 1584;
            gm_set_u32(R(31) + 1584, R(0));
            BL(0x8003EE7Cu, hle_set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c);
        } else {
            R(0) = 0;
            gm_set_u32(R(31) + 628, R(0));
        }
    }
    R(0) = gm_u32(R(31) + 628);
    R(0) = R(0) & 0x3C000000u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, F_0_B6C0);
        STFS(R(31) + 236, 0);
    }
    R(0) = gm_u8(R(31) + 840);
    R(3) = 21;
    R(4) = gm_u32(R(31) + 628);
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
    R(0) = R(4) &R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x8003EEB0u, hle_fn_8003E900);
        R(3) = R(31) + 492;
        BL(0x8003EEB8u, hle_isFoot__5dBc_cFv);
        if (CMPS(R(3), 0) == 0) {
            LFS(1, R(31) + 232);
            LFS(0, F_M0_5);
            R(0) = gm_u8(R(31) + 840);
            FS(0, F(1) * F(0));
            R(0) = R(0) ^ 0x1u;
            gm_set_u8(R(31) + 840, R(0));
            STFS(R(31) + 232, 0);
        }
    }
    R(3) = R(31) + 492;
    BL(0x8003EEE4u, hle_isFoot__5dBc_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 12;
        gm_set_u16(R(31) + 1280, R(0));
    } else {
        LFS(1, F_0_1875_B70C);
        R(3) = R(31);
        LFS(2, F_0_875);
        LFS(3, F_0_5_B6E4);
        BL(0x8003EF00u, hle_stuffRelatingToCollisions__5dEn_cFfff);
        LFS(1, R(31) + 236);
        LFS(0, F_0_25_B714);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            LFS(1, F_M8_B718);
            R(3) = R(31);
            BL(0x8003EF1Cu, hle_fn_8003EB50);
            R(3) = R(31) + 492;
            BL(0x8003EF24u, hle_getFootAttr__5dBc_cFv);
            R(0) = R(3) & 0xFFFFu;
            if (CMPU(R(0), 0x3u) == 0) {
                LFS(0, F_0_B6C0);
                STFS(R(31) + 236, 0);
            }
        }
        R(0) = gm_u32(R(31) + 2200);
        if (CMPS(R(0), 0) != 0) {
            LFS(1, F_0_B6C0);
            LFS(0, R(31) + 236);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u16(R(31) + 1280);
                if (CMPS(R(0), 0) == 0) {
                    R(0) = gm_u8(R(31) + 840);
                    R(4) = GM_HA(D_80353D68);
                    R(5) = D_8042B6BC;
                    R(3) = R(31);
                    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
                    R(4) = D_80353D68;
                    R(0) = (uint32_t)(int16_t)gm_u16(R(5) + R(0));
                    gm_set_u16(R(31) + 258, R(0));
                    R(12) = gm_u32(R(31) + 96);
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    ctx->lr = 0x8003EFE4u; ppc_call_indirect(ctx, base, ctx->ctr);
                }
            }
        } else {
            R(0) = 1;
            gm_set_u32(R(31) + 2200, R(0));
            R(3) = R(1) + 8;
            R(4) = R(31) + 172;
            NV_R(30, gm_u32(D_AUDIO_G_P_SND_OBJ_EMY));
            BL(0x8003EF5Cu, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
            R(3) = R(30);
            R(5) = R(1) + 8;
            R(4) = 442;
            R(6) = 0;
            BL(0x8003EF70u, hle_startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul);
            R(0) = gm_u8(R(31) + 840);
            R(5) = D_8042B6BC;
            R(3) = R(31);
            R(4) = R(31) + 172;
            R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
            R(0) = (uint32_t)(int16_t)gm_u16(R(5) + R(0));
            gm_set_u16(R(31) + 258, R(0));
            BL(0x8003EF90u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
            gm_set_u8(R(31) + 2186, R(3));
        }
    }
}

/* 0x8003F010 daEnTogezoBase_c::initializeState_Walk (NSMBW-Decomp's definition order): calls
 * nw4r::g3d::ResFile::GetResAnmChr, m3d::anmChr_c::bind, m3d::mdl_c::bindAnim,
 * m3d::banm_c::setUpdateRate; virtual calls; a 32-byte frame */
static void togezo_initializeState_Walk(GM_CTX) {
    I2_FN(0x8003F010u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    ctx->lr = 0x8003F038u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(3) + 0);
    R(4) = GM_HA(D_80353DA8);
    R(4) = D_80353DA8;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ctx->lr = 0x8003F050u; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 44);
        ctx->ctr = R(12);
        ctx->lr = 0x8003F06Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(3) + 0);
        R(4) = GM_HA(D_80353B24);
        R(4) = D_80353B24;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        ctx->lr = 0x8003F084u; ppc_call_indirect(ctx, base, ctx->ctr);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 44);
            ctx->ctr = R(12);
            ctx->lr = 0x8003F0A0u; ppc_call_indirect(ctx, base, ctx->ctr);
            R(12) = gm_u32(R(3) + 0);
            R(4) = GM_HA(D_80353AE4);
            R(4) = D_80353AE4;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            ctx->lr = 0x8003F0B8u; ppc_call_indirect(ctx, base, ctx->ctr);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(31) + 2040;
                R(4) = STR_804278D8;
                BL(0x8003F0CCu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
                gm_set_u32(R(1) + 8, R(3));
                R(3) = R(31) + 2108;
                R(4) = R(31) + 2044;
                R(5) = R(1) + 8;
                R(6) = 0;
                BL(0x8003F0E4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
                LFS(1, F_2_B71C);
                R(3) = R(31) + 2044;
                R(4) = R(31) + 2108;
                BL(0x8003F0F4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
                LFS(1, F_1_B6D4);
                R(3) = R(31) + 2108;
                BL(0x8003F100u, hle_setUpdateRate__Q23m3d6banm_cFf);
            }
        }
    }
    R(6) = gm_u8(R(31) + 840);
    R(7) = 1;
    LFS(3, F_M0_1875_B704);
    R(3) = 0;
    R(0) = rotl32(R(6), 1) & 0xFFFFFFFEu;
    R(4) = D_8042B6BC;
    R(5) = (uint32_t)(int16_t)gm_u16(R(4) + R(0));
    R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
    R(4) = D_8042B6B0;
    LFS(1, F_0_B6C0);
    LFS(2, R(4) + R(0));
    R(0) = 2;
    LFS(0, F_M4_B6D0);
    gm_set_u32(R(31) + 1916, R(7));
    STFS(R(31) + 276, 3);
    gm_set_u16(R(31) + 258, R(5));
    STFS(R(31) + 232, 2);
    STFS(R(31) + 240, 1);
    STFS(R(31) + 248, 0);
    gm_set_u32(R(31) + 2200, R(3));
    gm_set_u16(R(31) + 2196, R(0));
}

/* 0x8003F170 daEnTogezoBase_c::finalizeState_Walk (NSMBW-Decomp's definition order): a leaf */
static void togezo_finalizeState_Walk(GM_CTX) {

}

/* 0x8003F180 daEnTogezoBase_c::executeState_Walk (NSMBW-Decomp's definition order): calls
 * HandleYSpeed, doSpriteMovement, dBc_c::isFoot, fn_80096F60, dBc_c::checkHead, fn_80097050,
 * daEnTogezoBase_c::landonEffect, dAudio::isBgmAccentSign; virtual calls; a 16-byte frame */
static void togezo_executeState_Walk(GM_CTX) {
    I2_FN(0x8003F180u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 2044);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 2044;
    ctx->lr = 0x8003F1ACu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = gm_u8(R(30) + 1117);
    if (CMPS(R(0), 0) == 0) {
        LFS(1, F_0_B6C0);
        LFS(2, F_M0_1875_B704);
        LFS(0, F_M4_B6D0);
        STFS(R(30) + 276, 2);
        STFS(R(30) + 244, 1);
        STFS(R(30) + 248, 0);
        STFS(R(30) + 252, 1);
    }
    R(3) = R(30);
    BL(0x8003F1DCu, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x8003F1E4u, hle_doSpriteMovement);
    R(3) = R(30) + 492;
    BL(0x8003F1ECu, hle_isFoot__5dBc_cFv);
    NV_R(31, R(3));
    R(3) = R(30);
    BL(0x8003F1F8u, hle_fn_80096F60);
    R(4) = gm_u32(R(30) + 628);
    R(3) = R(30) + 492;
    BL(0x8003F204u, hle_checkHead__5dBc_cFUl);
    R(3) = R(30);
    BL(0x8003F20Cu, hle_fn_80097050);
    R(3) = R(30) + 492;
    BL(0x8003F214u, hle_isFoot__5dBc_cFv);
    if (CMPS(R(3), 0) == 0) {
        if (CMPS(R(31), 0) != 0) {
            R(0) = gm_u8(R(30) + 1117);
            if (CMPS(R(0), 0) == 0) {
                LFS(1, R(30) + 236);
                LFS(0, F_0_B6C0);
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    LFS(1, R(30) + 1100);
                    LFS(0, R(30) + 784);
                    FS(0, F(1) + F(0));
                    STFS(R(30) + 1100, 0);
                }
            }
        }
    } else {
        LFS(0, F_0_B6C0);
        R(3) = R(30) + 916;
        STFS(R(30) + 236, 0);
        R(12) = gm_u32(R(30) + 916);
        R(12) = gm_u32(R(12) + 44);
        ctx->ctr = R(12);
        ctx->lr = 0x8003F238u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(3) + 0);
        R(4) = GM_HA(D_80353D68);
        R(4) = D_80353D68;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        ctx->lr = 0x8003F250u; ppc_call_indirect(ctx, base, ctx->ctr);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u32(R(30) + 2200);
            if (CMPS(R(0), 0) == 0) {
                LFS(1, F_0_B6C0);
                R(3) = R(30);
                BL(0x8003F270u, hle_fn_8003EB50);
            }
            R(3) = gm_u8(R(30) + 840);
            R(0) = gm_u8(R(30) + 2186);
            if (CMPU(R(3), R(0)) != 0) {
                R(12) = gm_u32(R(30) + 96);
                R(4) = GM_HA(D_80353DA8);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 212);
                R(4) = D_80353DA8;
                ctx->ctr = R(12);
                ctx->lr = 0x8003F2B0u; ppc_call_indirect(ctx, base, ctx->ctr);
                return;
            } else {
                R(0) = rotl32(R(3), 2) & 0x3FCu;
                R(3) = D_8042B6B0;
                LFS(0, R(3) + R(0));
                STFS(R(30) + 232, 0);
            }
        }
        R(3) = 1;
        BL(0x8003F2BCu, hle_isBgmAccentSign__6dAudioFUc);
        if (CMPS(R(3), 0) != 0) {
            LFS(0, F_1_85);
            STFS(R(30) + 236, 0);
        }
        R(0) = 1;
        gm_set_u32(R(30) + 2200, R(0));
    }
    R(0) = gm_u8(R(30) + 840);
    R(3) = 21;
    R(4) = gm_u32(R(30) + 628);
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
    R(0) = R(4) &R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 96);
        R(4) = GM_HA(D_80353DA8);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_80353DA8;
        ctx->ctr = R(12);
        ctx->lr = 0x8003F344u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x8003F360 daEnTogezoBase_c::initializeState_Turn (NSMBW-Decomp's definition order): calls
 * nw4r::g3d::ResFile::GetResAnmChr, m3d::anmChr_c::bind, m3d::mdl_c::bindAnim,
 * m3d::banm_c::setUpdateRate; virtual calls; a 32-byte frame */
static void togezo_initializeState_Turn(GM_CTX) {
    I2_FN(0x8003F360u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    ctx->lr = 0x8003F388u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(3) + 0);
    R(4) = GM_HA(D_80353E24);
    R(4) = D_80353E24;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x8003F3A0u; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31) + 2040;
        R(4) = STR_804278D8;
        BL(0x8003F3B4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(R(1) + 8, R(3));
        R(3) = R(31) + 2108;
        R(4) = R(31) + 2044;
        R(5) = R(1) + 8;
        R(6) = 0;
        BL(0x8003F3CCu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, F_2_B71C);
        R(3) = R(31) + 2044;
        R(4) = R(31) + 2108;
        BL(0x8003F3DCu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, F_1_B6D4);
        R(3) = R(31) + 2108;
        BL(0x8003F3E8u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    R(0) = gm_u8(R(31) + 840);
    LFS(0, F_0_B6C0);
    R(0) = R(0) ^ 0x1u;
    STFS(R(31) + 232, 0);
    STFS(R(31) + 240, 0);
    gm_set_u8(R(31) + 840, R(0));
}

/* 0x8003F420 daEnTogezoBase_c::finalizeState_Turn (NSMBW-Decomp's definition order): a leaf */
static void togezo_finalizeState_Turn(GM_CTX) {

}

/* 0x8003F430 daEnTogezoBase_c::executeState_Turn (NSMBW-Decomp's definition order): calls
 * HandleYSpeed, doSpriteMovement, fn_80096F60, dBc_c::checkHead, fn_80097050, dBc_c::isFoot,
 * dAudio::isBgmAccentSign; virtual calls; a 16-byte frame */
static void togezo_executeState_Turn(GM_CTX) {
    I2_FN(0x8003F430u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 2044);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 2044;
    ctx->lr = 0x8003F458u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = gm_u8(R(31) + 1117);
    if (CMPS(R(0), 0) == 0) {
        LFS(1, F_0_B6C0);
        LFS(2, F_M0_1875_B704);
        LFS(0, F_M4_B6D0);
        STFS(R(31) + 276, 2);
        STFS(R(31) + 244, 1);
        STFS(R(31) + 248, 0);
        STFS(R(31) + 252, 1);
    }
    R(3) = R(31);
    BL(0x8003F488u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x8003F490u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x8003F498u, hle_fn_80096F60);
    R(4) = gm_u32(R(31) + 628);
    R(3) = R(31) + 492;
    BL(0x8003F4A4u, hle_checkHead__5dBc_cFUl);
    R(3) = R(31);
    BL(0x8003F4ACu, hle_fn_80097050);
    R(3) = R(31) + 492;
    BL(0x8003F4B4u, hle_isFoot__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
        BL(0x8003F4C4u, hle_isBgmAccentSign__6dAudioFUc);
        if (CMPS(R(3), 0) == 0) {
            LFS(0, F_0_B6C0);
            STFS(R(31) + 236, 0);
        } else {
            LFS(0, F_1_85);
            STFS(R(31) + 236, 0);
        }
    }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 740);
    ctx->ctr = R(12);
    ctx->lr = 0x8003F4F4u; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 96);
        R(4) = GM_HA(D_80353CA8);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_80353CA8;
        ctx->ctr = R(12);
        ctx->lr = 0x8003F518u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x8003F530 daEnTogezoBase_c::initializeState_Change_Pipo (NSMBW-Decomp's definition order): a
 * leaf */
static void togezo_initializeState_Change_Pipo(GM_CTX) {
    LFS(0, F_0_B6C0);
    R(4) = 0x10000u;
    R(0) = R(4) - 32768;
    gm_set_u32(R(3) + 2180, R(0));
    STFS(R(3) + 244, 0);
}

/* 0x8003F550 daEnTogezoBase_c::finalizeState_Change_Pipo (NSMBW-Decomp's definition order): a leaf
 * */
static void togezo_finalizeState_Change_Pipo(GM_CTX) {
    R(0) = gm_u32(R(3) + 1916);
    if (CMPS(R(0), 2) != 0) {
        R(0) = gm_u8(R(3) + 840);
        R(10) = 0;
        R(9) = 24576;
        R(8) = 1;
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(4) = D_8042B6BC;
        R(11) = (uint32_t)(int16_t)gm_u16(R(4) + R(0));
        R(12) = 2;
        LFS(0, F_6_B6CC);
        R(7) = -12288;
        R(6) = 12288;
        R(5) = -24576;
        R(4) = 8192;
        R(0) = -8192;
        gm_set_u32(R(3) + 1916, R(12));
        gm_set_u16(R(3) + 258, R(11));
        gm_set_u32(R(3) + 1556, R(10));
        gm_set_u32(R(3) + 1560, R(10));
        gm_set_u32(R(3) + 1564, R(9));
        gm_set_u32(R(3) + 1568, R(8));
        gm_set_u32(R(3) + 1572, R(7));
        gm_set_u32(R(3) + 1576, R(6));
        gm_set_u32(R(3) + 1580, R(5));
        gm_set_u32(R(3) + 1584, R(8));
        gm_set_u32(R(3) + 1588, R(4));
        gm_set_u32(R(3) + 1592, R(0));
        gm_set_u32(R(3) + 1596, R(9));
        STFS(R(3) + 364, 0);
    }
    LFS(0, F_0_B6C0);
    STFS(R(3) + 284, 0);
}

/* 0x8003F5E0 daEnTogezoBase_c::executeState_Change_Pipo (NSMBW-Decomp's definition order): calls
 * HandleXSpeed, fn_8006CE70, doSpriteMovement, fn_80096F60, dBc_c::checkHead, fn_80097050,
 * dEn_c::stuffRelatingToCollisions, daEnTogezoBase_c::pipoWallBound; virtual calls; a 16-byte frame
 * */
static void togezo_executeState_Change_Pipo(GM_CTX) {
    I2_FN(0x8003F5E0u);
    NV_R(31, R(3));
    BL(0x8003F5F8u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x8003F600u, hle_fn_8006CE70);
    R(3) = R(31);
    BL(0x8003F608u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x8003F610u, hle_fn_80096F60);
    R(4) = gm_u32(R(31) + 628);
    R(3) = R(31) + 492;
    BL(0x8003F61Cu, hle_checkHead__5dBc_cFUl);
    R(3) = R(31);
    BL(0x8003F624u, hle_fn_80097050);
    LFS(1, F_0_1875_B70C);
    R(3) = R(31);
    LFS(2, F_1_B6D4);
    LFS(3, F_0_5_B6E4);
    BL(0x8003F638u, hle_stuffRelatingToCollisions__5dEn_cFfff);
    R(0) = gm_u32(R(31) + 628);
    R(0) = R(0) & 0x3C000000u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, F_0_B6C0);
        STFS(R(31) + 236, 0);
    }
    R(0) = gm_u32(R(31) + 628);
    R(0) = R(0) & 0x3Fu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x8003F660u, hle_fn_8003E900);
    }
    R(0) = gm_u32(R(31) + 2180);
    R(3) = gm_u16(R(31) + 256);
    { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFF800u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(31) + 2180, R(0));
    R(0) = R(3) - 2048;
    gm_set_u16(R(31) + 256, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 96);
        R(4) = GM_HA(D_80353CE8);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_80353CE8;
        ctx->ctr = R(12);
        ctx->lr = 0x8003F698u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x8003F6B0 daEnTogezoBase_c::initializeState_Change_Togezo (NSMBW-Decomp's definition order):
 * calls dAudio::cvtSndObjctPos, SndObjctCmnEmy::startSound, dBc_c::set; a 48-byte frame */
static void togezo_initializeState_Change_Togezo(GM_CTX) {
    I2_FN(0x8003F6B0u);
    LFS(2, F_2_B71C);
    NV_R(30, 0x10000u);
    LFS(1, F_0_B6C0);
    R(0) = R(30) - 32768;
    LFS(0, F_M4_B6D0);
    NV_R(29, 0);
    R(5) = -32768;
    NV_R(31, 1);
    NV_R(27, R(3));
    gm_set_u8(R(3) + 1988, R(29));
    R(4) = R(27) + 172;
    STFS(R(3) + 236, 2);
    gm_set_u16(R(3) + 256, R(5));
    gm_set_u32(R(3) + 2180, R(0));
    STFS(R(3) + 244, 1);
    STFS(R(3) + 280, 0);
    gm_set_u32(R(3) + 1916, R(31));
    R(3) = R(1) + 8;
    NV_R(28, gm_u32(D_AUDIO_G_P_SND_OBJ_EMY));
    BL(0x8003F714u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(28);
    R(5) = R(1) + 8;
    R(4) = 443;
    R(6) = 0;
    BL(0x8003F728u, hle_startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul);
    R(6) = R(30) - 16384;
    R(0) = R(30) - 32768;
    R(11) = -16384;
    R(10) = 16384;
    R(9) = 28672;
    R(8) = 20480;
    gm_set_u32(R(27) + 1564, R(6));
    R(4) = R(27);
    R(3) = R(27) + 492;
    R(5) = R(27) + 1568;
    gm_set_u32(R(27) + 1556, R(29));
    R(6) = R(27) + 1556;
    R(7) = R(27) + 1584;
    gm_set_u32(R(27) + 1560, R(29));
    gm_set_u32(R(27) + 1568, R(31));
    gm_set_u32(R(27) + 1572, R(11));
    gm_set_u32(R(27) + 1576, R(10));
    gm_set_u32(R(27) + 1580, R(29));
    gm_set_u32(R(27) + 1584, R(31));
    gm_set_u32(R(27) + 1588, R(9));
    gm_set_u32(R(27) + 1592, R(8));
    gm_set_u32(R(27) + 1596, R(0));
    BL(0x8003F784u, hle_set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c);
    LFS(1, F_6_B6CC);
    R(11) = R(1) + 48;
    LFS(0, F_8_B6C4);
    STFS(R(27) + 360, 1);
    STFS(R(27) + 364, 0);
    BL(0x8003F79Cu, __restore_gpr_entry_802DCDC0);
}

/* 0x8003F7B0 daEnTogezoBase_c::finalizeState_Change_Togezo (NSMBW-Decomp's definition order): a
 * leaf */
static void togezo_finalizeState_Change_Togezo(GM_CTX) {
    LFS(1, F_0_B6C0);
    LFS(0, F_6_B6CC);
    STFS(R(3) + 208, 1);
    STFS(R(3) + 212, 0);
    STFS(R(3) + 216, 1);
    STFS(R(3) + 284, 1);
}

/* 0x8003F7D0 daEnTogezoBase_c::executeState_Change_Togezo (NSMBW-Decomp's definition order): calls
 * fn_8006CE70, doSpriteMovement, fn_80096F60, dBc_c::checkHead, fn_80097050,
 * dEn_c::stuffRelatingToCollisions, dBc_c::isFoot, daEnTogezoBase_c::pipoWallBound; virtual calls;
 * a 16-byte frame */
static void togezo_executeState_Change_Togezo(GM_CTX) {
    I2_FN(0x8003F7D0u);
    NV_R(31, R(3));
    BL(0x8003F7E8u, hle_fn_8006CE70);
    R(3) = R(31);
    BL(0x8003F7F0u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x8003F7F8u, hle_fn_80096F60);
    R(4) = gm_u32(R(31) + 628);
    R(3) = R(31) + 492;
    BL(0x8003F804u, hle_checkHead__5dBc_cFUl);
    R(3) = R(31);
    BL(0x8003F80Cu, hle_fn_80097050);
    LFS(1, F_0_1875_B70C);
    R(3) = R(31);
    LFS(2, F_1_B6D4);
    LFS(3, F_0_5_B6E4);
    BL(0x8003F820u, hle_stuffRelatingToCollisions__5dEn_cFfff);
    R(0) = gm_u32(R(31) + 628);
    R(0) = R(0) & 0x3C000000u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, F_0_B6C0);
        STFS(R(31) + 236, 0);
    }
    R(3) = R(31) + 492;
    BL(0x8003F83Cu, hle_isFoot__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, F_0_B6C0);
        STFS(R(31) + 236, 0);
    }
    R(0) = gm_u32(R(31) + 628);
    R(0) = R(0) & 0x3Fu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x8003F860u, hle_fn_8003E900);
    }
    R(3) = gm_u32(R(31) + 2180);
    R(4) = gm_u16(R(31) + 256);
    R(0) = R(3) - 3072;
    gm_set_u32(R(31) + 2180, R(0));
    cr_cmp_u(ctx, 0, R(0), 0x8000u);
    R(0) = R(4) + 3072;
    gm_set_u16(R(31) + 256, R(0));
    if (CR_BIT(ctx, 1)) {
        R(12) = gm_u32(R(31) + 96);
        R(4) = GM_HA(D_80353CA8);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_80353CA8;
        ctx->ctr = R(12);
        ctx->lr = 0x8003F89Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x8003F8B0 daEnTogezoBase_c::initializeState_Wakeup (vtable slot 167, its StateID): calls
 * daEnShell_c::initializeState_Wakeup */
static void togezo_initializeState_Wakeup(GM_CTX) {
    R(0) = 1;
    gm_set_u32(R(3) + 1916, R(0));
    hle_fn_8003BB40(ctx, base);
}

/* 0x8003F8C0 daEnTogezoBase_c::finalizeState_Wakeup (vtable slot 169, its StateID): calls
 * daEnShell_c::finalizeState_Wakeup */
static void togezo_finalizeState_Wakeup(GM_CTX) {
    hle_fn_8003BBA0(ctx, base);
}

/* 0x8003F8D0 daEnTogezoBase_c::executeState_Wakeup (vtable slot 168, its StateID): calls
 * daEnShell_c::executeState_Wakeup; virtual calls; a 16-byte frame */
static void togezo_executeState_Wakeup(GM_CTX) {
    I2_FN(0x8003F8D0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 2044);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 2044;
    ctx->lr = 0x8003F8F8u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(31);
    BL(0x8003F900u, hle_fn_8003BBB0);
}

/* 0x8003F920 daEnTogezoBase_c::initializeState_WakeupTurn (vtable slot 173, its StateID): calls
 * nw4r::g3d::ResFile::GetResAnmChr, m3d::anmChr_c::bind, m3d::mdl_c::bindAnim,
 * m3d::banm_c::setUpdateRate, daEnShell_c::initializeState_WakeupTurn; a 32-byte frame */
static void togezo_initializeState_WakeupTurn(GM_CTX) {
    I2_FN(0x8003F920u);
    R(4) = STR_804278D8;
    NV_R(31, R(3));
    R(3) = R(3) + 2040;
    BL(0x8003F940u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 8, R(3));
    R(3) = R(31) + 2108;
    R(4) = R(31) + 2044;
    R(5) = R(1) + 8;
    R(6) = 0;
    BL(0x8003F958u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, F_2_B71C);
    R(3) = R(31) + 2044;
    R(4) = R(31) + 2108;
    BL(0x8003F968u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, F_1_B6D4);
    R(3) = R(31) + 2108;
    BL(0x8003F974u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(31);
    BL(0x8003F97Cu, hle_fn_8003BC30);
}

/* 0x8003F990 daEnTogezoBase_c::finalizeState_WakeupTurn (vtable slot 175, its StateID): calls
 * daEnShell_c::finalizeState_WakeupTurn */
static void togezo_finalizeState_WakeupTurn(GM_CTX) {
    hle_fn_8003BC70(ctx, base);
}

/* 0x8003F9A0 daEnTogezoBase_c::executeState_WakeupTurn (vtable slot 174, its StateID): calls
 * daEnShell_c::executeState_WakeupTurn; virtual calls; a 16-byte frame */
static void togezo_executeState_WakeupTurn(GM_CTX) {
    I2_FN(0x8003F9A0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 2044);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 2044;
    ctx->lr = 0x8003F9C8u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(31);
    BL(0x8003F9D0u, hle_fn_8003BC80);
}

/* 0x8003F9F0 daEnTogezoBase_c::initializeState_WakeupReverse (vtable slot 170, its StateID): calls
 * nw4r::g3d::ResFile::GetResAnmChr, m3d::anmChr_c::bind, m3d::mdl_c::bindAnim,
 * m3d::banm_c::setUpdateRate, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3, dBc_c::set; a
 * 32-byte frame */
static void togezo_initializeState_WakeupReverse(GM_CTX) {
    I2_FN(0x8003F9F0u);
    R(4) = STR_804278D8;
    NV_R(30, R(3));
    R(3) = R(3) + 2040;
    BL(0x8003FA14u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 8, R(3));
    R(3) = R(30) + 2108;
    R(4) = R(30) + 2044;
    R(5) = R(1) + 8;
    R(6) = 0;
    BL(0x8003FA2Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, F_2_B71C);
    R(3) = R(30) + 2044;
    R(4) = R(30) + 2108;
    BL(0x8003FA3Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, F_1_B6D4);
    R(3) = R(30) + 2108;
    BL(0x8003FA48u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, F_0_B6C0);
    NV_R(31, 1);
    LFS(0, F_2_5_B724);
    R(3) = R(30);
    gm_set_u32(R(30) + 1916, R(31));
    R(4) = R(30) + 172;
    STFS(R(30) + 232, 1);
    STFS(R(30) + 236, 0);
    STFS(R(30) + 240, 1);
    BL(0x8003FA70u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(4) = 0x10000u;
    R(11) = 0;
    gm_set_u8(R(30) + 840, R(3));
    R(10) = R(4) - 16384;
    R(0) = R(4) - 32768;
    R(3) = -16384;
    R(7) = 16384;
    R(9) = 28672;
    R(8) = 20480;
    gm_set_u32(R(30) + 1572, R(3));
    R(4) = R(30);
    R(3) = R(30) + 492;
    gm_set_u32(R(30) + 1576, R(7));
    R(5) = R(30) + 1568;
    R(6) = R(30) + 1556;
    R(7) = R(30) + 1584;
    gm_set_u32(R(30) + 1568, R(31));
    gm_set_u32(R(30) + 1580, R(11));
    gm_set_u32(R(30) + 1556, R(11));
    gm_set_u32(R(30) + 1560, R(11));
    gm_set_u32(R(30) + 1564, R(10));
    gm_set_u32(R(30) + 1584, R(31));
    gm_set_u32(R(30) + 1588, R(9));
    gm_set_u32(R(30) + 1592, R(8));
    gm_set_u32(R(30) + 1596, R(0));
    BL(0x8003FAD8u, hle_set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c);
    gm_set_u32(R(30) + 864, R(31));
}

/* 0x8003FB00 daEnTogezoBase_c::finalizeState_WakeupReverse (vtable slot 172, its StateID): a leaf
 * */
static void togezo_finalizeState_WakeupReverse(GM_CTX) {

}

/* 0x8003FB10 daEnTogezoBase_c::executeState_WakeupReverse (vtable slot 171, its StateID): calls
 * HandleYSpeed, doSpriteMovement, fn_80096F60, dBc_c::checkHead, fn_80097050, dBc_c::isFoot;
 * virtual calls; a 16-byte frame */
static void togezo_executeState_WakeupReverse(GM_CTX) {
    I2_FN(0x8003FB10u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 2044);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 2044;
    ctx->lr = 0x8003FB3Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(31);
    BL(0x8003FB44u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x8003FB4Cu, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x8003FB54u, hle_fn_80096F60);
    R(4) = gm_u32(R(31) + 628);
    R(3) = R(31) + 492;
    BL(0x8003FB60u, hle_checkHead__5dBc_cFUl);
    R(3) = R(31);
    BL(0x8003FB68u, hle_fn_80097050);
    R(3) = R(31) + 492;
    NV_R(30, 0);
    BL(0x8003FB74u, hle_isFoot__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, F_0_B6C0);
        NV_R(30, 1);
        STFS(R(31) + 236, 0);
    }
    R(0) = gm_u8(R(31) + 840);
    R(3) = D_8042B6BC;
    R(4) = (uint32_t)(int16_t)gm_u16(R(31) + 258);
    R(5) = 0;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(3) = (uint32_t)(int16_t)gm_u16(R(3) + R(0));
    if (CMPS(R(4), R(3)) <= 0) {
        if (!CR_BIT(ctx, 0)) {
            R(5) = 1;
        } else {
            R(0) = R(4) + 1024;
            gm_set_u16(R(31) + 258, R(0));
            R(0) = (uint32_t)(int16_t)R(0);
            if (CMPS(R(0), R(3)) >= 0) {
                gm_set_u16(R(31) + 258, R(3));
                R(5) = 1;
            }
        }
    } else {
        R(0) = R(4) - 1024;
        gm_set_u16(R(31) + 258, R(0));
        R(0) = (uint32_t)(int16_t)R(0);
        if (CMPS(R(0), R(3)) <= 0) {
            gm_set_u16(R(31) + 258, R(3));
            R(5) = 1;
        }
    }
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) == 0) {
        R(3) = (uint32_t)(int16_t)gm_u16(R(31) + 256);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(0) = R(3) + 3072;
        gm_set_u16(R(31) + 256, R(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = (uint32_t)(int16_t)R(0);
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 0)) {
                R(3) = 0;
                R(0) = 2;
                gm_set_u16(R(31) + 256, R(3));
                gm_set_u32(R(31) + 864, R(0));
            }
        }
    } else {
        if (CMPS(R(0), 2) == 0) {
            if (CMPS(R(30), 0) != 0) {
                if (CMPS(R(5), 0) != 0) {
                    R(0) = 0;
                    gm_set_u8(R(31) + 1988, R(0));
                    R(4) = GM_HA(D_80353CA8);
                    R(3) = R(31);
                    R(12) = gm_u32(R(31) + 96);
                    R(4) = D_80353CA8;
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    ctx->lr = 0x8003FC6Cu; ppc_call_indirect(ctx, base, ctx->ctr);
                }
            }
        }
    }
}

/* 0x8003FC90 daEnTogezoBase_c::setEnemyTurn (vtable slot 178 (daEnTogezoBase_c's, NSMBW-Decomp's
 * order)): virtual calls; a 16-byte frame */
static void togezo_setEnemyTurn(GM_CTX) {
    I2_FN(0x8003FC90u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    ctx->lr = 0x8003FCB8u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(3) + 0);
    R(4) = GM_HA(D_80353CA8);
    R(4) = D_80353CA8;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x8003FCD0u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 96);
        R(4) = GM_HA(D_80353DA8);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_80353DA8;
        ctx->ctr = R(12);
        ctx->lr = 0x8003FCFCu; ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x8003FD10 daEnTogezoBase_c::isFumiInvalid (vtable slot 181 (daEnTogezoBase_c's, NSMBW-Decomp's
 * order)): a leaf */
static void togezo_isFumiInvalid(GM_CTX) {
    R(0) = gm_u8(R(3) + 1988);
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x8003FD20 daEnTogezoBase_c::finalUpdate (vtable slot 21 (daEnTogezoBase_c's, NSMBW-Decomp's
 * order)): calls daEnTogezoBase_c::calcMdl */
static void togezo_finalUpdate(GM_CTX) {
    hle_fn_8003DF50(ctx, base);
}

/* 0x8003FD30 daEnTogezoBase_c::hitCallback_Slip (vtable slot 63 (daEnTogezoBase_c's, NSMBW-Decomp's
 * order)): a leaf */
static void togezo_hitCallback_Slip(GM_CTX) {
    R(3) = 0;
}

/* 0x8003FD40 daEnTogezoBase_c::~daEnTogezoBase_c (vtable slot 16 (daEnTogezoBase_c's,
 * NSMBW-Decomp's order)): calls mEf::levelEffect_c::cleanup, EGG::Effect::__dt, fn_8016A340,
 * m3d::fanm_c::__dt, m3d::mdl_c::__dt, dHeapAllocator_c::__dt, daEnShell_c::~daEnShell_c,
 * _Z17FreeFromGameHeap1Pv; a 32-byte frame */
static void togezo_dtor_daEnTogezoBase_c(GM_CTX) {
    I2_FN(0x8003FD40u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(31) = a_ + 0x89Cu; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                R(4) = GM_HA(M_EF_LEVEL_EFFECT_C_VT);
                R(3) = R(31);
                R(4) = M_EF_LEVEL_EFFECT_C_VT;
                gm_set_u32(R(31) + 0, R(4));
                BL(0x8003FD88u, hle_cleanup__Q23mEf13levelEffect_cFv);
                if (CMPS(R(31), 0) != 0) {
                    R(3) = R(31);
                    R(4) = 0;
                    BL(0x8003FD9Cu, hle___dt__Q23EGG6EffectFv);
                }
            }
        }
        R(3) = R(29) + 2168;
        R(4) = -1;
        BL(0x8003FDA8u, hle_fn_8016A340);
        { uint32_t a_ = R(29); R(3) = a_ + 0x83Cu; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8003FDB8u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(29) + 2044;
        R(4) = -1;
        BL(0x8003FDC4u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 2012;
        R(4) = -1;
        BL(0x8003FDD0u, hle___dt__16dHeapAllocator_cFv);
        R(3) = R(29);
        R(4) = 0;
        BL(0x8003FDDCu, hle_fn_80038080);
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x8003FDECu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x8003FE10 (daEnTogezoBase_c's static init: its StateIDs) (.ctors): calls dStateBase_c::__ct,
 * __register_global_object, daEnTogezoBase_c: a StateID base getter (returns &0x80353B64),
 * daEnTogezoBase_c: a StateID base getter (returns &0x80353AA4), daEnTogezoBase_c: a StateID base
 * getter (returns &0x80353B24), daEnTogezoBase_c: a StateID base getter (returns &0x80353AE4); a
 * 368-byte frame */
static void togezo_sinit(GM_CTX) {
    I2_FN(0x8003FE10u);
    NV_R(29, GM_HA(STR_80306388));
    NV_R(28, GM_HA(D_80353C98));
    NV_R(29, STR_80306388);
    R(3) = R(29) + 892;
    NV_R(25, gm_u32(R(29) + 892));
    R(6) = R(29) + 904;
    R(5) = R(29) + 916;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, D_80353C98);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 1216;
    R(10) = gm_u32(R(29) + 904);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 916);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(1) + 296, R(25));
    gm_set_u32(R(1) + 300, R(12));
    gm_set_u32(R(1) + 304, R(11));
    gm_set_u32(R(1) + 308, R(10));
    gm_set_u32(R(1) + 312, R(9));
    gm_set_u32(R(1) + 316, R(8));
    gm_set_u32(R(1) + 320, R(7));
    gm_set_u32(R(1) + 324, R(6));
    gm_set_u32(R(1) + 328, R(0));
    BL(0x8003FE94u, hle___ct__12dStateBase_cFPCc);
    NV_R(31, GM_HA(VT_DSTATEBASE_C_803069C4));
    R(3) = R(28) + 16;
    NV_R(25, gm_u32(R(1) + 320));
    NV_R(31, VT_DSTATEBASE_C_803069C4);
    R(12) = gm_u32(R(1) + 324);
    NV_R(30, GM_HA(FN_80040540));
    R(11) = gm_u32(R(1) + 328);
    R(4) = FN_80040540;
    R(10) = gm_u32(R(1) + 308);
    R(5) = R(28) + 0;
    R(9) = gm_u32(R(1) + 312);
    R(8) = gm_u32(R(1) + 316);
    R(7) = gm_u32(R(1) + 296);
    R(6) = gm_u32(R(1) + 300);
    R(0) = gm_u32(R(1) + 304);
    gm_set_u32(R(28) + 16, R(31));
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8003FEFCu, __register_global_object_802DC780);
    R(3) = R(29) + 928;
    R(6) = R(29) + 940;
    R(5) = R(29) + 952;
    NV_R(25, gm_u32(R(29) + 928));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1248;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 940);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 952);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(1) + 260, R(25));
    gm_set_u32(R(1) + 264, R(12));
    gm_set_u32(R(1) + 268, R(11));
    gm_set_u32(R(1) + 272, R(10));
    gm_set_u32(R(1) + 276, R(9));
    gm_set_u32(R(1) + 280, R(8));
    gm_set_u32(R(1) + 284, R(7));
    gm_set_u32(R(1) + 288, R(6));
    gm_set_u32(R(1) + 292, R(0));
    BL(0x8003FF5Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(25, gm_u32(R(1) + 284));
    R(12) = gm_u32(R(1) + 288);
    R(4) = R(30) + 1344;
    R(11) = gm_u32(R(1) + 292);
    R(5) = R(28) + 64;
    R(10) = gm_u32(R(1) + 272);
    R(9) = gm_u32(R(1) + 276);
    R(8) = gm_u32(R(1) + 280);
    R(7) = gm_u32(R(1) + 260);
    R(6) = gm_u32(R(1) + 264);
    R(0) = gm_u32(R(1) + 268);
    gm_set_u32(R(28) + 80, R(31));
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8003FFB8u, __register_global_object_802DC780);
    R(3) = R(29) + 964;
    R(6) = R(29) + 976;
    R(5) = R(29) + 988;
    NV_R(25, gm_u32(R(29) + 964));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1280;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 976);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 988);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(1) + 224, R(25));
    gm_set_u32(R(1) + 228, R(12));
    gm_set_u32(R(1) + 232, R(11));
    gm_set_u32(R(1) + 236, R(10));
    gm_set_u32(R(1) + 240, R(9));
    gm_set_u32(R(1) + 244, R(8));
    gm_set_u32(R(1) + 248, R(7));
    gm_set_u32(R(1) + 252, R(6));
    gm_set_u32(R(1) + 256, R(0));
    BL(0x80040018u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(25, gm_u32(R(1) + 248));
    R(12) = gm_u32(R(1) + 252);
    R(4) = R(30) + 1344;
    R(11) = gm_u32(R(1) + 256);
    R(5) = R(28) + 128;
    R(10) = gm_u32(R(1) + 236);
    R(9) = gm_u32(R(1) + 240);
    R(8) = gm_u32(R(1) + 244);
    R(7) = gm_u32(R(1) + 224);
    R(6) = gm_u32(R(1) + 228);
    R(0) = gm_u32(R(1) + 232);
    gm_set_u32(R(28) + 144, R(31));
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80040074u, __register_global_object_802DC780);
    R(3) = R(29) + 1000;
    R(6) = R(29) + 1012;
    R(5) = R(29) + 1024;
    NV_R(25, gm_u32(R(29) + 1000));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1320;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 1012);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1024);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(1) + 188, R(25));
    gm_set_u32(R(1) + 192, R(12));
    gm_set_u32(R(1) + 196, R(11));
    gm_set_u32(R(1) + 200, R(10));
    gm_set_u32(R(1) + 204, R(9));
    gm_set_u32(R(1) + 208, R(8));
    gm_set_u32(R(1) + 212, R(7));
    gm_set_u32(R(1) + 216, R(6));
    gm_set_u32(R(1) + 220, R(0));
    BL(0x800400D4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(25, gm_u32(R(1) + 212));
    R(12) = gm_u32(R(1) + 216);
    R(4) = R(30) + 1344;
    R(11) = gm_u32(R(1) + 220);
    R(5) = R(28) + 192;
    R(10) = gm_u32(R(1) + 200);
    R(9) = gm_u32(R(1) + 204);
    R(8) = gm_u32(R(1) + 208);
    R(7) = gm_u32(R(1) + 188);
    R(6) = gm_u32(R(1) + 192);
    R(0) = gm_u32(R(1) + 196);
    gm_set_u32(R(28) + 208, R(31));
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80040130u, __register_global_object_802DC780);
    R(3) = R(29) + 1036;
    R(6) = R(29) + 1048;
    R(5) = R(29) + 1060;
    NV_R(25, gm_u32(R(29) + 1036));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1360;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 1048);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1060);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(1) + 152, R(25));
    gm_set_u32(R(1) + 156, R(12));
    gm_set_u32(R(1) + 160, R(11));
    gm_set_u32(R(1) + 164, R(10));
    gm_set_u32(R(1) + 168, R(9));
    gm_set_u32(R(1) + 172, R(8));
    gm_set_u32(R(1) + 176, R(7));
    gm_set_u32(R(1) + 180, R(6));
    gm_set_u32(R(1) + 184, R(0));
    BL(0x80040190u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(25, gm_u32(R(1) + 176));
    R(12) = gm_u32(R(1) + 180);
    R(4) = R(30) + 1344;
    R(11) = gm_u32(R(1) + 184);
    R(5) = R(28) + 256;
    R(10) = gm_u32(R(1) + 164);
    R(9) = gm_u32(R(1) + 168);
    R(8) = gm_u32(R(1) + 172);
    R(7) = gm_u32(R(1) + 152);
    R(6) = gm_u32(R(1) + 156);
    R(0) = gm_u32(R(1) + 160);
    gm_set_u32(R(28) + 272, R(31));
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x800401ECu, __register_global_object_802DC780);
    R(5) = R(29) + 1072;
    R(4) = R(29) + 1084;
    R(3) = R(29) + 1096;
    R(11) = gm_u32(R(29) + 1072);
    R(10) = gm_u32(R(5) + 4);
    NV_R(25, R(29) + 1392);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1084);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1096);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(R(1) + 116, R(11));
    gm_set_u32(R(1) + 120, R(10));
    gm_set_u32(R(1) + 124, R(9));
    gm_set_u32(R(1) + 128, R(8));
    gm_set_u32(R(1) + 132, R(7));
    gm_set_u32(R(1) + 136, R(6));
    gm_set_u32(R(1) + 140, R(5));
    gm_set_u32(R(1) + 144, R(4));
    gm_set_u32(R(1) + 148, R(0));
    BL(0x80040248u, hle_fn_80040630);
    NV_R(26, R(3));
    R(4) = R(25);
    R(3) = R(28) + 332;
    BL(0x80040258u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 332;
    NV_R(25, gm_u32(R(1) + 140));
    R(12) = gm_u32(R(1) + 144);
    NV_R(30, GM_HA(VT_DSTATEBASE_C_80306990));
    R(11) = gm_u32(R(1) + 148);
    NV_R(30, VT_DSTATEBASE_C_80306990);
    R(10) = gm_u32(R(1) + 128);
    NV_R(31, GM_HA(FN_800405A0));
    R(9) = gm_u32(R(1) + 132);
    R(4) = FN_800405A0;
    R(8) = gm_u32(R(1) + 136);
    R(5) = R(28) + 320;
    R(7) = gm_u32(R(1) + 116);
    R(6) = gm_u32(R(1) + 120);
    R(0) = gm_u32(R(1) + 124);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 332, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x800402C4u, __register_global_object_802DC780);
    R(5) = R(29) + 1108;
    R(4) = R(29) + 1120;
    R(3) = R(29) + 1132;
    R(11) = gm_u32(R(29) + 1108);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1428);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1120);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1132);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(R(1) + 80, R(11));
    gm_set_u32(R(1) + 84, R(10));
    gm_set_u32(R(1) + 88, R(9));
    gm_set_u32(R(1) + 92, R(8));
    gm_set_u32(R(1) + 96, R(7));
    gm_set_u32(R(1) + 100, R(6));
    gm_set_u32(R(1) + 104, R(5));
    gm_set_u32(R(1) + 108, R(4));
    gm_set_u32(R(1) + 112, R(0));
    BL(0x80040320u, hle_fn_80040620);
    NV_R(25, R(3));
    R(4) = R(27);
    R(3) = R(28) + 396;
    BL(0x80040330u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 396;
    NV_R(26, gm_u32(R(1) + 104));
    R(12) = gm_u32(R(1) + 108);
    R(4) = R(31) + 1440;
    R(11) = gm_u32(R(1) + 112);
    R(5) = R(28) + 384;
    R(10) = gm_u32(R(1) + 92);
    R(9) = gm_u32(R(1) + 96);
    R(8) = gm_u32(R(1) + 100);
    R(7) = gm_u32(R(1) + 80);
    R(6) = gm_u32(R(1) + 84);
    R(0) = gm_u32(R(1) + 88);
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 396, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80040390u, __register_global_object_802DC780);
    R(5) = R(29) + 1144;
    R(4) = R(29) + 1156;
    R(3) = R(29) + 1168;
    R(11) = gm_u32(R(29) + 1144);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1464);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1156);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1168);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(R(1) + 44, R(11));
    gm_set_u32(R(1) + 48, R(10));
    gm_set_u32(R(1) + 52, R(9));
    gm_set_u32(R(1) + 56, R(8));
    gm_set_u32(R(1) + 60, R(7));
    gm_set_u32(R(1) + 64, R(6));
    gm_set_u32(R(1) + 68, R(5));
    gm_set_u32(R(1) + 72, R(4));
    gm_set_u32(R(1) + 76, R(0));
    BL(0x800403ECu, hle_fn_80040610);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 460;
    BL(0x800403FCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 460;
    NV_R(27, gm_u32(R(1) + 68));
    R(12) = gm_u32(R(1) + 72);
    R(4) = R(31) + 1440;
    R(11) = gm_u32(R(1) + 76);
    R(5) = R(28) + 448;
    R(10) = gm_u32(R(1) + 56);
    R(9) = gm_u32(R(1) + 60);
    R(8) = gm_u32(R(1) + 64);
    R(7) = gm_u32(R(1) + 44);
    R(6) = gm_u32(R(1) + 48);
    R(0) = gm_u32(R(1) + 52);
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 460, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x8004045Cu, __register_global_object_802DC780);
    R(5) = R(29) + 1180;
    R(4) = R(29) + 1192;
    R(3) = R(29) + 1204;
    R(11) = gm_u32(R(29) + 1180);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1504);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1192);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1204);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(R(1) + 8, R(11));
    gm_set_u32(R(1) + 12, R(10));
    gm_set_u32(R(1) + 16, R(9));
    gm_set_u32(R(1) + 20, R(8));
    gm_set_u32(R(1) + 24, R(7));
    gm_set_u32(R(1) + 28, R(6));
    gm_set_u32(R(1) + 32, R(5));
    gm_set_u32(R(1) + 36, R(4));
    gm_set_u32(R(1) + 40, R(0));
    BL(0x800404B8u, hle_fn_80040600);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 524;
    BL(0x800404C8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 524;
    NV_R(27, gm_u32(R(1) + 32));
    R(12) = gm_u32(R(1) + 36);
    R(4) = R(31) + 1440;
    R(11) = gm_u32(R(1) + 40);
    R(5) = R(28) + 512;
    R(10) = gm_u32(R(1) + 20);
    R(9) = gm_u32(R(1) + 24);
    R(8) = gm_u32(R(1) + 28);
    R(7) = gm_u32(R(1) + 8);
    R(6) = gm_u32(R(1) + 12);
    R(0) = gm_u32(R(1) + 16);
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 524, R(30));
    gm_set_u32(R(3) + 48, R(29));
    BL(0x80040528u, __register_global_object_802DC780);
    R(11) = R(1) + 368;
}

/* ================================================================== daEnTogezoBase_c: the StateID base getters after d_a_en_togezo_base.cpp (by use) */

/* 0x80040600 daEnTogezoBase_c: a StateID base getter (returns &0x80353AE4) (its body): a leaf */
static void togezo_stateBase_40600(GM_CTX) {
    R(3) = GM_HA(D_80353AE4);
    R(3) = D_80353AE4;
}

/* 0x80040610 daEnTogezoBase_c: a StateID base getter (returns &0x80353B24) (its body): a leaf */
static void togezo_stateBase_40610(GM_CTX) {
    R(3) = GM_HA(D_80353B24);
    R(3) = D_80353B24;
}

/* 0x80040620 daEnTogezoBase_c: a StateID base getter (returns &0x80353AA4) (its body): a leaf */
static void togezo_stateBase_40620(GM_CTX) {
    R(3) = GM_HA(D_80353AA4);
    R(3) = D_80353AA4;
}

/* 0x80040630 daEnTogezoBase_c: a StateID base getter (returns &0x80353B64) (its body): a leaf */
static void togezo_stateBase_40630(GM_CTX) {
    R(3) = GM_HA(D_80353B64);
    R(3) = D_80353B64;
}

/* ================================================================== daLiftDownOnBase_c: the lifts that sink when stood on (by its StateIDs) */

/* 0x80041C00 daLiftDownOnBase_c::create (vtable slot 0 (fBase_c's, NSMBW-Decomp's order)): calls
 * fn_80041D40, dAudio::cvtSndObjctPos, SndObjctCmnMap::startSound; virtual calls; a 32-byte frame
 * */
static void liftdown_create(GM_CTX) {
    I2_FN(0x80041C00u);
    do {
        NV_R(30, R(3));
        R(0) = gm_u32(R(3) + 4);
        R(4) = rotl32(R(0), 28) & 0x3u;
        R(0) = rotl32(R(0), 20) & 0x3u;
        gm_set_u32(R(3) + 1368, R(4));
        gm_set_u8(R(3) + 909, R(0));
        BL(0x80041C30u, hle_fn_80041D40);
        R(0) = gm_u32(R(30) + 4);
        R(0) = rotl32(R(0), 16) & 0xFFu;
        if (CMPU(R(0), 0x1u) <= 0) {
            R(0) = gm_u32(R(30) + 1368);
            if (CMPS(R(0), 1) == 0) {
                LFS(0, F_1_B75C);
                LFS(2, F_8_B754);
                LFS(1, F_2_B758);
                STFS(R(30) + 1364, 2);
                STFS(R(30) + 220, 1);
                STFS(R(30) + 224, 0);
                STFS(R(30) + 228, 0);
                break;
            }
        }
        LFS(0, F_1_B75C);
        LFS(1, F_16_B760);
        STFS(R(30) + 1364, 1);
        STFS(R(30) + 220, 0);
        STFS(R(30) + 224, 0);
        STFS(R(30) + 228, 0);
    } while (0);
    LFS(2, F_128);
    R(3) = R(30);
    LFS(4, F_0_B764);
    LFS(3, F_48);
    LFS(1, F_80_BB08);
    LFS(0, F_256_BB0C);
    STFS(R(30) + 800, 4);
    STFS(R(30) + 804, 3);
    STFS(R(30) + 792, 2);
    STFS(R(30) + 796, 2);
    STFS(R(30) + 808, 1);
    STFS(R(30) + 812, 0);
    R(12) = gm_u32(R(30) + 96);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    ctx->lr = 0x80041CC4u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = (uint32_t)(int16_t)gm_u16(R(30) + 260);
    R(3) = R(1) + 8;
    gm_set_u16(R(30) + 1356, R(0));
    R(4) = R(30) + 172;
    NV_R(31, gm_u32(D_AUDIO_G_P_SND_OBJ_MAP));
    BL(0x80041CDCu, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(31);
    R(5) = R(1) + 8;
    R(4) = 1806;
    R(6) = 0;
    BL(0x80041CF0u, hle_startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul);
    R(0) = gm_u32(R(30) + 1368);
    if (CMPS(R(0), 2) != 0) {
        R(0) = (uint32_t)(int16_t)gm_u16(R(30) + 260);
        gm_set_u16(R(30) + 1358, R(0));
    } else {
        R(3) = (uint32_t)(int16_t)gm_u16(R(30) + 260);
        R(3) = R(3) + 0x10000u;
        R(0) = R(3) - 32768;
        gm_set_u16(R(30) + 1358, R(0));
    }
    R(3) = 1;
}

/* 0x80041D40 (by use): calls dHeapAllocator_c::createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_,
 * nw4r::g3d::ResFile::GetResMdl, fn_8016A3A0, m3d::mdl_c::sub_80064BF0,
 * dHeapAllocator_c::adjustFrmHeap; a 48-byte frame */
static void liftdown_41d40(GM_CTX) {
    I2_FN(0x80041D40u);
    do {
        R(4) = GM_HA(M_HEAP_GAME_HEAPS);
        R(6) = 0;
        R(7) = 32;
        NV_R(31, GM_HA(STR_80306CE0));
        NV_R(31, STR_80306CE0);
        NV_R(28, R(3));
        R(3) = R(3) + 916;
        R(5) = gm_u32(M_HEAP_GAME_HEAPS);
        R(4) = -1;
        BL(0x80041D84u, hle_createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl);
        R(3) = gm_u32(DVDCLASS);
        R(5) = R(31) + 68;
        R(4) = R(31) + 88;
        R(3) = R(3) + 4;
        BL(0x80041D98u, hle__Z19RetrieveFileFromArcPvPcS0_);
        R(0) = gm_u32(R(28) + 4);
        gm_set_u32(R(28) + 944, R(3));
        R(0) = rotl32(R(0), 16) & 0xFFu;
        if (CMPU(R(0), 0x1u) <= 0) {
            R(0) = gm_u32(R(28) + 1368);
            if (CMPS(R(0), 1) != 0) {
                R(3) = R(28) + 944;
                R(4) = R(31) + 100;
                BL(0x80041DC4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
                break;
            }
        }
        R(0) = gm_u32(R(28) + 1368);
        R(4) = R(31) + 28;
        R(3) = R(28) + 944;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = gm_u32(R(4) + R(0));
        BL(0x80041DE0u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    } while (0);
    gm_set_u32(R(1) + 16, R(3));
    R(3) = R(28) + 948;
    R(4) = R(1) + 16;
    R(5) = R(28) + 916;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80041E00u, hle_fn_8016A3A0);
    R(3) = R(28) + 948;
    BL(0x80041E08u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    NV_R(30, R(28) + 960);
    NV_R(29, 0);
    for (;;) {
        R(3) = R(28) + 944;
        R(4) = R(31) + 112;
        BL(0x80041E1Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(R(1) + 12, R(3));
        R(3) = R(30);
        R(4) = R(1) + 12;
        R(5) = R(28) + 916;
        R(6) = 32;
        R(7) = 1;
        R(8) = 0;
        BL(0x80041E3Cu, hle_fn_8016A3A0);
        R(3) = R(30);
        BL(0x80041E44u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 12);
        if (CMPS(R(29), 32) < 0) {
            GM_LOOP();
        } else {
            break;
        }
    }
    R(0) = gm_u32(R(28) + 1368);
    R(4) = R(31) + 56;
    R(3) = R(28) + 944;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x80041E6Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 8, R(3));
    R(3) = R(28) + 1344;
    R(4) = R(1) + 8;
    R(5) = R(28) + 916;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80041E8Cu, hle_fn_8016A3A0);
    R(3) = R(28) + 1344;
    BL(0x80041E94u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(28) + 916;
    BL(0x80041E9Cu, hle_adjustFrmHeap__16dHeapAllocator_cFv);
}

/* 0x80041EC0 daLiftDownOnBase_c::execute (vtable slot 6 (fBase_c's, NSMBW-Decomp's order)): calls
 * fn_80042350, dStageActor_c::checkZoneBoundaries; a 16-byte frame */
static void liftdown_execute(GM_CTX) {
    I2_FN(0x80041EC0u);
    NV_R(31, R(3));
    BL(0x80041ED8u, hle_fn_80042350);
    R(3) = R(31);
    R(4) = 0;
    BL(0x80041EE4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
}

/* 0x80041F00 daLiftDownOnBase_c::draw (vtable slot 9 (fBase_c's, NSMBW-Decomp's order)): calls
 * nw4r::math::CosFIdx, nw4r::math::SinFIdx, fn_80064AF0, PSMTXTrans, mMtx::applyRotationZ,
 * m3d::mdl_c::setDrawMatrix, m3d::mdl_c::setScale, m3d::mdl_c::calcWorld; virtual calls; a 176-byte
 * frame */
static void liftdown_draw(GM_CTX) {
    I2_FN(0x80041F00u);
    R(5) = R(1) + 10;
    NV_R(31, R(3));
    R(4) = (uint32_t)(int16_t)gm_u16(R(3) + 260);
    R(0) = R(4) + 16384;
    gm_set_u16(R(1) + 10, R(0));
    { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, F_0_00390625_B770);
    FS(1, F(0) * F(1));
    BL(0x80041F70u, hle_CosFIdx__Q24nw4r4mathFf);
    R(3) = (uint32_t)(int16_t)gm_u16(R(31) + 260);
    R(4) = R(1) + 8;
    ctx->f[30].u = ctx->f[1].u;
    R(0) = R(3) + 16384;
    gm_set_u16(R(1) + 8, R(0));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, F_0_00390625_B770);
    FS(1, F(0) * F(1));
    BL(0x80041F94u, hle_SinFIdx__Q24nw4r4mathFf);
    R(3) = gm_u32(R(31) + 4);
    R(0) = 0x43300000u;
    ctx->f[31].u = ctx->f[1].u;
    gm_set_u32(R(1) + 48, R(0));
    NV_R(30, rotl32(R(3), 16) & 0xFFu);
    { uint32_t ea_ = D_I2F_SIGNED_B778; ctx->f[1].u = ld64(base, ea_); }
    R(0) = R(30) ^ 0x80000000u;
    gm_set_u32(R(1) + 52, R(0));
    { uint32_t ea_ = (R(1) + 48); ctx->f[0].u = ld64(base, ea_); }
    R(3) = R(1) + 32;
    LFS(3, F_16_B760);
    R(4) = R(1) + 24;
    FS(4, F(0) - F(1));
    LFS(2, F_0_5_B774);
    LFS(1, R(31) + 1364);
    R(5) = 1;
    LFS(0, R(31) + 172);
    FS(29, F(3) * F(4));
    LFS(27, R(31) + 180);
    FS(28, F(2) * F(29));
    FS(29, F(29) - F(1));
    FS(1, F(29) - F(28));
    FS(2, F(30) * F(1));
    FS(1, F(31) * F(1));
    FS(0, F(0) + F(2));
    STFS(R(1) + 32, 0);
    LFS(0, R(31) + 176);
    FS(0, F(0) + F(1));
    STFS(R(1) + 40, 27);
    STFS(R(1) + 36, 0);
    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 256);
    gm_set_u16(R(1) + 24, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 258);
    gm_set_u16(R(1) + 26, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 260);
    gm_set_u16(R(1) + 28, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 1356);
    gm_set_u16(R(1) + 28, R(0));
    BL(0x80042030u, hle_fn_80064AF0);
    LFS(3, R(1) + 40);
    R(3) = R(31) + 124;
    LFS(2, R(1) + 36);
    LFS(1, R(1) + 32);
    BL(0x80042044u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(R(1) + 28);
    R(3) = R(31) + 124;
    gm_set_u16(R(1) + 20, R(0));
    R(4) = R(1) + 20;
    BL(0x80042058u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 948;
    R(4) = R(31) + 124;
    BL(0x80042064u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 948;
    R(4) = R(31) + 220;
    BL(0x80042070u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 948;
    R(4) = 0;
    BL(0x8004207Cu, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 948);
    R(3) = R(31) + 948;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x80042090u; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(30), 1) <= 0) {
        R(0) = gm_u32(R(31) + 1368);
        if (CMPS(R(0), 1) != 0) {
            R(3) = 1;
            return;
        }
    }
    LFS(0, F_8_B754);
    NV_R(29, R(31) + 960);
    LFS(26, F_16_B760);
    NV_R(30, R(30) - 2);
    FS(29, F(29) - F(0));
    NV_R(28, 0);
    for (;;) {
        if (CMPS(R(28), R(30)) < 0) {
            GM_LOOP();
            FS(1, F(29) - F(28));
            LFS(0, R(31) + 172);
            R(3) = R(1) + 32;
            R(4) = R(1) + 24;
            R(5) = 1;
            FS(2, F(30) * F(1));
            FS(1, F(31) * F(1));
            FS(0, F(0) + F(2));
            STFS(R(1) + 32, 0);
            LFS(0, R(31) + 176);
            FS(0, F(0) + F(1));
            STFS(R(1) + 40, 27);
            STFS(R(1) + 36, 0);
            R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 256);
            gm_set_u16(R(1) + 24, R(0));
            R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 258);
            gm_set_u16(R(1) + 26, R(0));
            R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 260);
            gm_set_u16(R(1) + 28, R(0));
            BL(0x80042118u, hle_fn_80064AF0);
            LFS(3, R(1) + 40);
            R(3) = R(31) + 124;
            LFS(2, R(1) + 36);
            LFS(1, R(1) + 32);
            BL(0x8004212Cu, PSMTXTrans_801C0BD0);
            R(0) = gm_u16(R(1) + 28);
            R(3) = R(31) + 124;
            gm_set_u16(R(1) + 16, R(0));
            R(4) = R(1) + 16;
            BL(0x80042140u, hle_applyRotationZ__4mMtxFPs);
            R(3) = R(29);
            R(4) = R(31) + 124;
            BL(0x8004214Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
            R(3) = R(29);
            R(4) = R(31) + 220;
            BL(0x80042158u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
            R(3) = R(29);
            R(4) = 0;
            BL(0x80042164u, hle_calcWorld__Q23m3d5mdl_cFb);
            R(12) = gm_u32(R(29) + 0);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            ctx->lr = 0x80042178u; ppc_call_indirect(ctx, base, ctx->ctr);
            FS(29, F(29) - F(26));
            NV_R(29, R(29) + 12);
            NV_R(28, R(28) + 1);
        } else {
            break;
        }
    }
    LFS(1, R(31) + 1364);
    R(3) = R(1) + 32;
    LFS(0, R(31) + 172);
    R(4) = R(1) + 24;
    FS(1, F(1) - F(28));
    R(5) = 1;
    FS(2, F(30) * F(1));
    FS(1, F(31) * F(1));
    FS(0, F(0) + F(2));
    STFS(R(1) + 32, 0);
    LFS(0, R(31) + 176);
    FS(0, F(0) + F(1));
    STFS(R(1) + 40, 27);
    STFS(R(1) + 36, 0);
    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 256);
    gm_set_u16(R(1) + 24, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 258);
    gm_set_u16(R(1) + 26, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 260);
    gm_set_u16(R(1) + 28, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 1358);
    gm_set_u16(R(1) + 28, R(0));
    BL(0x800421E8u, hle_fn_80064AF0);
    LFS(3, R(1) + 40);
    R(3) = R(31) + 124;
    LFS(2, R(1) + 36);
    LFS(1, R(1) + 32);
    BL(0x800421FCu, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(R(1) + 28);
    R(3) = R(31) + 124;
    gm_set_u16(R(1) + 12, R(0));
    R(4) = R(1) + 12;
    BL(0x80042210u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1344;
    R(4) = R(31) + 124;
    BL(0x8004221Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1344;
    R(4) = R(31) + 220;
    BL(0x80042228u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1344;
    R(4) = 0;
    BL(0x80042234u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1344);
    R(3) = R(31) + 1344;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x80042248u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = 1;
}

/* 0x800422A0 daLiftDownOnBase_c::deleteReady (vtable slot 12 (fBase_c's, NSMBW-Decomp's order)): a
 * leaf */
static void liftdown_deleteReady(GM_CTX) {

}

/* 0x800422B0 daLiftDownOnBase_c::doDelete (vtable slot 3 (fBase_c's, NSMBW-Decomp's order)): calls
 * fn_8016A5D0; virtual calls; a 32-byte frame */
static void liftdown_doDelete(GM_CTX) {
    I2_FN(0x800422B0u);
    NV_R(29, R(3));
    BL(0x800422D0u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(29) + 936);
    if (CMPU(R(0), R(3)) != 0) {
        NV_R(31, R(29) + 960);
        NV_R(30, 0);
        for (;;) {
            R(12) = gm_u32(R(31) + 0);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            ctx->lr = 0x800422F8u; ppc_call_indirect(ctx, base, ctx->ctr);
            NV_R(30, R(30) + 1);
            NV_R(31, R(31) + 12);
            if (CMPS(R(30), 32) < 0) {
                GM_LOOP();
            } else {
                break;
            }
        }
        R(12) = gm_u32(R(29) + 948);
        R(3) = R(29) + 948;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ctx->lr = 0x8004231Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(29) + 1344);
        R(3) = R(29) + 1344;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ctx->lr = 0x80042330u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
    R(3) = 1;
}

/* 0x80042350 (by use): calls UpdateObjectPosBasedOnSpeedValues_real; virtual calls; a 16-byte frame
 * */
static void liftdown_42350(GM_CTX) {
    I2_FN(0x80042350u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 220);
    ctx->ctr = R(12);
    ctx->lr = 0x80042374u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(31);
    BL(0x8004237Cu, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(4) = (uint32_t)(int16_t)gm_u16(R(31) + 260);
    R(5) = (uint32_t)(int16_t)gm_u16(R(31) + 1360);
    R(3) = (uint32_t)(int16_t)gm_u16(R(31) + 1356);
    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 1358);
    R(4) = R(4) + R(5);
    R(3) = R(3) + R(5);
    gm_set_u16(R(31) + 260, R(4));
    R(0) = R(0) + R(5);
    gm_set_u16(R(31) + 1356, R(3));
    gm_set_u16(R(31) + 1358, R(0));
}

/* 0x800423C0 (by use): a leaf */
static void liftdown_423c0(GM_CTX) {

}

/* 0x800423D0 (by use): a leaf */
static void liftdown_423d0(GM_CTX) {

}

/* 0x800423E0 daLiftDownOnBase_c::~daLiftDownOnBase_c (vtable slot 16 (dBaseActor_c's,
 * NSMBW-Decomp's order)): calls fn_8016A340, __destroy_arr, dHeapAllocator_c::__dt,
 * dStageActor_c::__dt, _Z17FreeFromGameHeap1Pv; a 16-byte frame */
static void liftdown_dtor_daLiftDownOnBase_c(GM_CTX) {
    I2_FN(0x800423E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1344;
        BL(0x80042410u, hle_fn_8016A340);
        R(4) = GM_HA(FN_8016A340);
        R(3) = R(30) + 960;
        R(4) = FN_8016A340;
        R(5) = 12;
        R(6) = 32;
        BL(0x80042428u, __destroy_arr_802DCA98);
        R(3) = R(30) + 948;
        R(4) = -1;
        BL(0x80042434u, hle_fn_8016A340);
        R(3) = R(30) + 916;
        R(4) = -1;
        BL(0x80042440u, hle___dt__16dHeapAllocator_cFv);
        R(3) = R(30);
        R(4) = 0;
        BL(0x8004244Cu, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8004245Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80042480 (by use): calls fn_80056980, HurtMarioBecauseOfBeingSquashed; a 16-byte frame */
static void liftdown_42480(GM_CTX) {
    I2_FN(0x80042480u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u8(R(4) + 908);
    if (CMPU(R(0), 0x1u) == 0) {
        LFS(1, R(30) + 196);
        R(3) = R(31);
        BL(0x800424B4u, hle_fn_80056980);
        LFS(1, R(30) + 200);
        LFS(0, F_0_B780);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            R(3) = R(31);
            R(4) = R(30);
            R(5) = 9;
            BL(0x800424E8u, hle_HurtMarioBecauseOfBeingSquashed);
        } else {
            R(3) = R(31);
            R(4) = R(30);
            R(5) = 1;
            BL(0x800424D4u, hle_HurtMarioBecauseOfBeingSquashed);
        }
    }
}

/* 0x80042500 (by use): calls HurtMarioBecauseOfBeingSquashed */
static void liftdown_42500(GM_CTX) {
    R(0) = gm_u8(R(4) + 908);
    R(5) = R(3);
    if (CMPU(R(0), 0x1u) == 0) {
        LFS(1, R(3) + 200);
        LFS(0, F_0_B780);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            R(3) = R(4);
            R(4) = R(5);
            R(5) = 10;
            hle_HurtMarioBecauseOfBeingSquashed(ctx, base);
        } else {
            R(3) = R(4);
            R(4) = R(5);
            R(5) = 2;
            hle_HurtMarioBecauseOfBeingSquashed(ctx, base);
        }
    }
}

/* 0x80042550 (by use): calls HurtMarioBecauseOfBeingSquashed */
static void liftdown_42550(GM_CTX) {
    R(0) = gm_u8(R(4) + 908);
    R(6) = R(3);
    if (CMPU(R(0), 0x1u) == 0) {
        if (CMPS(R(5), 0) == 0) {
            LFS(1, R(3) + 196);
            LFS(0, F_0_B780);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 0)) {
                R(3) = R(4);
                R(4) = R(6);
                R(5) = 11;
                hle_HurtMarioBecauseOfBeingSquashed(ctx, base);
            } else {
                R(3) = R(4);
                R(4) = R(6);
                R(5) = 5;
                hle_HurtMarioBecauseOfBeingSquashed(ctx, base);
            }
        } else {
            LFS(1, R(3) + 196);
            LFS(0, F_0_B780);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 1)) {
                R(3) = R(4);
                R(4) = R(6);
                R(5) = 12;
                hle_HurtMarioBecauseOfBeingSquashed(ctx, base);
            } else {
                R(3) = R(4);
                R(4) = R(6);
                R(5) = 6;
                hle_HurtMarioBecauseOfBeingSquashed(ctx, base);
            }
        }
    }
}

/* 0x800425D0 (by use): a leaf */
static void liftdown_425d0(GM_CTX) {
    LFS(1, R(3) + 200);
    LFS(0, F_0_B780);
    cr_fcmp(ctx, 0, F(1), F(0));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 2) & 0x1u;
}

/* 0x800425F0 (by use): a leaf */
static void liftdown_425f0(GM_CTX) {
    LFS(1, R(3) + 200);
    LFS(0, F_0_B780);
    cr_fcmp(ctx, 0, F(1), F(0));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 1) & 0x1u;
}

/* 0x80042610 (by use): a leaf */
static void liftdown_42610(GM_CTX) {
    if (CMPS(R(5), 0) == 0) {
        LFS(1, R(3) + 196);
        LFS(0, F_0_B780);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(3) = 1;
            return;
        }
    } else {
        LFS(1, R(3) + 196);
        LFS(0, F_0_B780);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80042650 (by use): calls dHeapAllocator_c::createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_,
 * nw4r::g3d::ResFile::GetResMdl, fn_8016A3A0, dHeapAllocator_c::adjustFrmHeap; a 32-byte frame */
static void liftdown_42650(GM_CTX) {
    I2_FN(0x80042650u);
    R(5) = GM_HA(M_HEAP_GAME_HEAPS);
    R(6) = 0;
    R(7) = 32;
    NV_R(31, R(4));
    R(4) = -1;
    NV_R(30, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(M_HEAP_GAME_HEAPS);
    BL(0x80042688u, hle_createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl);
    R(3) = gm_u32(DVDCLASS);
    R(5) = GM_HA(STR_80306F4C);
    R(4) = GM_HA(STR_80306F68);
    R(5) = STR_80306F4C;
    R(3) = R(3) + 4;
    R(4) = STR_80306F68;
    BL(0x800426A4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1004, R(3));
    R(4) = R(31);
    R(3) = R(30) + 1004;
    BL(0x800426B4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 8, R(3));
    R(3) = R(30) + 1008;
    R(4) = R(1) + 8;
    R(5) = R(30) + 976;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x800426D4u, hle_fn_8016A3A0);
    R(3) = R(30) + 976;
    BL(0x800426DCu, hle_adjustFrmHeap__16dHeapAllocator_cFv);
}

/* 0x80042700 daLiftDownOnBase_c::create (vtable slot 0 (fBase_c's, NSMBW-Decomp's order)): calls
 * fn_80042650, dBg_ctr_c::set, dBg_ctr_c::entry; virtual calls; a 48-byte frame */
static void liftdown_create_42700(GM_CTX) {
    I2_FN(0x80042700u);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(0) = R(0) & 0xFu;
    if (CMPU(R(0), 0xDu) >= 0) {
        R(0) = 0;
    }
    R(4) = GM_HA(D_802EE878);
    LFS(0, F_80_B788);
    R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
    LFS(1, F_0_B780);
    R(4) = D_802EE878;
    LFS(4, F_0_5_B784);
    LFS(31, R(4) + R(0));
    NV_R(31, R(4) + R(0));
    LFS(30, R(31) + 4);
    FS(3, F(4) * F(31));
    LFS(2, R(3) + 172);
    STFS(R(3) + 180, 0);
    FS(0, F(4) * F(30));
    R(4) = gm_u32(R(31) + 8);
    STFS(R(3) + 800, 1);
    FS(1, F(2) + F(3));
    STFS(R(3) + 804, 0);
    STFS(R(3) + 172, 1);
    STFS(R(3) + 792, 31);
    STFS(R(3) + 796, 30);
    R(3) = R(30);
    BL(0x80042794u, hle_fn_80042650);
    ctx->f[1].u = ctx->f[31].u ^ 0x8000000000000000ull;
    LFS(0, F_0_5_B784);
    R(5) = GM_HA(FN_LIFTDOWN_42480);
    R(6) = GM_HA(FN_LIFTDOWN_42500);
    R(7) = GM_HA(FN_LIFTDOWN_42550);
    ctx->f[2].u = ctx->f[30].u;
    FS(1, F(0) * F(1));
    LFS(4, F_0_B780);
    FS(3, F(0) * F(31));
    R(4) = R(30);
    R(3) = R(30) + 1020;
    R(5) = FN_LIFTDOWN_42480;
    R(6) = FN_LIFTDOWN_42500;
    R(7) = FN_LIFTDOWN_42550;
    R(8) = 3;
    R(9) = 0;
    R(10) = 0;
    BL(0x800427DCu, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    R(0) = gm_u32(R(30) + 1228);
    R(3) = GM_HA(FN_LIFTDOWN_425D0);
    R(5) = GM_HA(FN_LIFTDOWN_425F0);
    R(4) = GM_HA(FN_LIFTDOWN_42610);
    R(0) = R(0) | 0x400000u;
    R(3) = FN_LIFTDOWN_425D0;
    R(5) = FN_LIFTDOWN_425F0;
    R(4) = FN_LIFTDOWN_42610;
    R(0) = R(0) | 0x4u;
    gm_set_u32(R(30) + 1096, R(3));
    R(3) = R(30) + 1020;
    gm_set_u32(R(30) + 1100, R(5));
    gm_set_u32(R(30) + 1104, R(4));
    gm_set_u32(R(30) + 1228, R(0));
    BL(0x80042818u, hle_entry__9dBg_ctr_cFv);
    R(0) = gm_u8(R(31) + 12);
    ctx->f[1].u = ctx->f[31].u;
    gm_set_u8(R(30) + 1248, R(0));
    ctx->f[2].u = ctx->f[30].u;
    R(3) = R(30);
    R(12) = gm_u32(R(30) + 96);
    R(12) = gm_u32(R(12) + 224);
    ctx->ctr = R(12);
    ctx->lr = 0x8004283Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = 1;
}

/* 0x80042870 daLiftDownOnBase_c::execute (vtable slot 6 (fBase_c's, NSMBW-Decomp's order)): calls
 * dBg_ctr_c::calc; virtual calls; a 16-byte frame */
static void liftdown_execute_42870(GM_CTX) {
    I2_FN(0x80042870u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 228);
    ctx->ctr = R(12);
    ctx->lr = 0x80042894u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(31) + 1020;
    BL(0x8004289Cu, hle_calc__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x800428C0 daLiftDownOnBase_c::draw (vtable slot 9 (fBase_c's, NSMBW-Decomp's order)): calls
 * PSMTXTrans, mMtx::applyRotationY, mMtx::applyRotationX, mMtx::applyRotationZ,
 * m3d::mdl_c::setDrawMatrix, m3d::mdl_c::setScale; virtual calls; a 32-byte frame */
static void liftdown_draw_428c0(GM_CTX) {
    I2_FN(0x800428C0u);
    NV_R(31, R(3));
    LFS(1, R(3) + 172);
    LFS(2, R(3) + 176);
    LFS(3, R(3) + 180);
    R(3) = R(3) + 124;
    BL(0x800428E8u, PSMTXTrans_801C0BD0);
    R(5) = (uint32_t)(int16_t)gm_u16(R(31) + 258);
    R(3) = R(31) + 124;
    R(0) = gm_u8(R(31) + 1248);
    R(4) = R(1) + 16;
    { uint32_t s_ = R(0) & 63; int32_t v_ = (int32_t)R(5); uint32_t res_ = s_ > 31 ? (uint32_t)(v_ >> 31) : (uint32_t)(v_ >> s_); ctx->xer_ca = v_ < 0 && s_ != 0 && (s_ > 31 || ((uint32_t)v_ & ((1u << s_) - 1)) != 0); R(0) = res_; }
    gm_set_u16(R(1) + 16, R(0));
    BL(0x80042904u, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(R(31) + 256);
    R(3) = R(31) + 124;
    gm_set_u16(R(1) + 12, R(0));
    R(4) = R(1) + 12;
    BL(0x80042918u, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(R(31) + 260);
    R(3) = R(31) + 124;
    gm_set_u16(R(1) + 8, R(0));
    R(4) = R(1) + 8;
    BL(0x8004292Cu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x80042938u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 220;
    BL(0x80042944u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(12) = gm_u32(R(31) + 1008);
    R(3) = R(31) + 1008;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x80042958u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = 1;
}

/* 0x80042970 daLiftDownOnBase_c::doDelete (vtable slot 3 (fBase_c's, NSMBW-Decomp's order)): calls
 * dBg_ctr_c::release; virtual calls; a 16-byte frame */
static void liftdown_doDelete_42970(GM_CTX) {
    I2_FN(0x80042970u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 232);
    ctx->ctr = R(12);
    ctx->lr = 0x80042994u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(31) + 1020;
    BL(0x8004299Cu, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x800429C0 daLiftDownOnBase_c::initializeState_Wait (vtable slot 54, its StateID): a leaf */
static void liftdown_initializeState_Wait(GM_CTX) {

}

/* 0x800429D0 daLiftDownOnBase_c::executeState_Wait (vtable slot 55, its StateID): a leaf */
static void liftdown_executeState_Wait(GM_CTX) {

}

/* 0x800429E0 daLiftDownOnBase_c::finalizeState_Wait (vtable slot 56, its StateID): a leaf */
static void liftdown_finalizeState_Wait(GM_CTX) {

}

/* 0x800429F0 daLiftDownOnBase_c::~daLiftDownOnBase_c (vtable slot 16 (dBaseActor_c's,
 * NSMBW-Decomp's order)): calls dBg_ctr_c::__dt, fn_8016A340, dHeapAllocator_c::__dt,
 * dActorState_c::__dt, _Z17FreeFromGameHeap1Pv; a 16-byte frame */
static void liftdown_dtor_daLiftDownOnBase_c_429f0(GM_CTX) {
    I2_FN(0x800429F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1020;
        BL(0x80042A20u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30) + 1008;
        R(4) = -1;
        BL(0x80042A2Cu, hle_fn_8016A340);
        R(3) = R(30) + 976;
        R(4) = -1;
        BL(0x80042A38u, hle___dt__16dHeapAllocator_cFv);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80042A44u, hle___dt__13dActorState_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80042A54u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80042A70 (by use): calls fBase_c::Delete; a 16-byte frame */
static void liftdown_42a70(GM_CTX) {
    I2_FN(0x80042A70u);
    BL(0x80042A80u, hle_Delete__7fBase_cFv);
    R(3) = 0;
}

/* 0x80042AA0 (by use): a leaf */
static void liftdown_42aa0(GM_CTX) {
    R(3) = 1;
}

/* 0x80042AB0 (by use): a leaf */
static void liftdown_42ab0(GM_CTX) {
    R(3) = 1;
}

/* 0x80042AC0 (by use): a leaf */
static void liftdown_42ac0(GM_CTX) {

}

/* 0x80042AD0 (by use): a leaf */
static void liftdown_42ad0(GM_CTX) {
    R(3) = 1;
}

/* 0x80042AE0 daLiftDownOnBase_c: a StateID base getter (returns &mNoState__12dStateBase_c,
 * 0x80377A04) (its body): a leaf */
static void liftdown_stateBase_42ae0(GM_CTX) {
    R(3) = GM_HA(D_STATE_BASE_C_M_NO_STATE);
    R(3) = D_STATE_BASE_C_M_NO_STATE;
}

/* 0x80042AF0 daLiftDownOnBase_c: a StateID base getter (returns &mNoState__12dStateBase_c,
 * 0x80377A04) (its body): a leaf */
static void liftdown_stateBase_42af0(GM_CTX) {
    R(3) = GM_HA(D_STATE_BASE_C_M_NO_STATE);
    R(3) = D_STATE_BASE_C_M_NO_STATE;
}

/* 0x80042B00 daLiftDownOnBase_c: a StateID base getter (returns &mNoState__12dStateBase_c,
 * 0x80377A04) (its body): a leaf */
static void liftdown_stateBase_42b00(GM_CTX) {
    R(3) = GM_HA(D_STATE_BASE_C_M_NO_STATE);
    R(3) = D_STATE_BASE_C_M_NO_STATE;
}

/* 0x80042B10 daLiftDownOnBase_c: a StateID base getter (returns &mNoState__12dStateBase_c,
 * 0x80377A04) (its body): a leaf */
static void liftdown_stateBase_42b10(GM_CTX) {
    R(3) = GM_HA(D_STATE_BASE_C_M_NO_STATE);
    R(3) = D_STATE_BASE_C_M_NO_STATE;
}

/* 0x80042B20 daLiftDownOnBase_c: a StateID base getter (returns &mNoState__12dStateBase_c,
 * 0x80377A04) (its body): a leaf */
static void liftdown_stateBase_42b20(GM_CTX) {
    R(3) = GM_HA(D_STATE_BASE_C_M_NO_STATE);
    R(3) = D_STATE_BASE_C_M_NO_STATE;
}

/* 0x80042B30 daLiftDownOnBase_c: a StateID base getter (returns &mNoState__12dStateBase_c,
 * 0x80377A04) (its body): a leaf */
static void liftdown_stateBase_42b30(GM_CTX) {
    R(3) = GM_HA(D_STATE_BASE_C_M_NO_STATE);
    R(3) = D_STATE_BASE_C_M_NO_STATE;
}

/* 0x80042B40 daLiftDownOnBase_c::create (vtable slot 0 (fBase_c's, NSMBW-Decomp's order)): virtual
 * calls; a 16-byte frame */
static void liftdown_create_42b40(GM_CTX) {
    I2_FN(0x80042B40u);
    R(5) = GM_HA(D_80354000);
    R(5) = D_80354000;
    R(6) = gm_u32(R(3) + 4);
    R(7) = rotl32(R(6), 12) & 0x7u;
    if (CMPU(R(7), 0x4u) >= 0) {
        R(0) = 1;
        gm_set_u8(R(3) + 984, R(0));
        R(4) = R(5) + 332;
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        ctx->lr = 0x80042C5Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    } else {
        R(4) = rotl32(R(6), 16) & 0xFu;
        R(0) = 0x43300000u;
        R(4) = R(4) + 1;
        gm_set_u32(R(1) + 12, R(4));
        LFS(3, R(3) + 172);
        cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
        gm_set_u32(R(1) + 8, R(0));
        { uint32_t ea_ = D_I2F_UNSIGNED_B798; ctx->f[2].u = ld64(base, ea_); }
        { uint32_t ea_ = (R(1) + 8); ctx->f[1].u = ld64(base, ea_); }
        LFS(0, F_0_125);
        FS(1, F(1) - F(2));
        LFS(2, R(3) + 176);
        STFS(R(3) + 976, 3);
        FS(1, F(0) * F(1));
        STFS(R(3) + 980, 2);
        gm_set_u8(R(3) + 840, R(7));
        if (CR_BIT(ctx, 2)) {
            LFS(0, F_0_B794);
            STFS(R(3) + 232, 1);
            STFS(R(3) + 236, 0);
        } else {
            if (CMPU(R(7), 0x1u) == 0) {
                ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
                LFS(0, F_0_B794);
                STFS(R(3) + 236, 0);
                STFS(R(3) + 232, 1);
            } else {
                if (CMPU(R(7), 0x2u) == 0) {
                    LFS(0, F_0_B794);
                    STFS(R(3) + 232, 0);
                    STFS(R(3) + 236, 1);
                } else {
                    ctx->f[0].u = ctx->f[1].u ^ 0x8000000000000000ull;
                    LFS(1, F_0_B794);
                    STFS(R(3) + 232, 1);
                    STFS(R(3) + 236, 0);
                }
            }
        }
        R(0) = R(6) & 0x100u;
        CR0(ctx, R(0));
        R(0) = rotl32(R(6), 28) & 0xFu;
        gm_set_u8(R(3) + 985, R(0));
        if (CR_BIT(ctx, 2)) {
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(4) = R(5) + 12;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            ctx->lr = 0x80042C3Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        } else {
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(4) = R(5) + 204;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            ctx->lr = 0x80042C24u; ppc_call_indirect(ctx, base, ctx->ctr);
        }
    }
    R(3) = 1;
}

/* 0x80042C70 daLiftDownOnBase_c::initializeState_Wait (vtable slot 54, its StateID): a leaf */
static void liftdown_initializeState_Wait_42c70(GM_CTX) {

}

/* 0x80042C80 daLiftDownOnBase_c::finalizeState_Wait (vtable slot 56, its StateID): a leaf */
static void liftdown_finalizeState_Wait_42c80(GM_CTX) {

}

/* 0x80042C90 daLiftDownOnBase_c::executeState_Wait (vtable slot 55, its StateID): virtual calls */
static void liftdown_executeState_Wait_42c90(GM_CTX) {
    R(4) = gm_u8(R(3) + 986);
    R(0) = gm_u8(R(3) + 985);
    if (CMPU(R(4), R(0)) > 0) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = GM_HA(D_8035404C);
        R(4) = D_8035404C;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x80042CC0 daLiftDownOnBase_c::initializeState_Go (vtable slot 57, its StateID): a leaf */
static void liftdown_initializeState_Go(GM_CTX) {

}

/* 0x80042CD0 daLiftDownOnBase_c::finalizeState_Go (vtable slot 59, its StateID): a leaf */
static void liftdown_finalizeState_Go(GM_CTX) {

}

/* 0x80042CE0 daLiftDownOnBase_c::executeState_Go (vtable slot 58, its StateID): calls
 * UpdateObjectPosBasedOnSpeedValues_real; virtual calls; a 16-byte frame */
static void liftdown_executeState_Go(GM_CTX) {
    I2_FN(0x80042CE0u);
    NV_R(31, R(3));
    BL(0x80042CF8u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = gm_u8(R(31) + 986);
    R(0) = gm_u8(R(31) + 985);
    if (CMPU(R(3), R(0)) <= 0) {
        R(12) = gm_u32(R(31) + 916);
        R(4) = GM_HA(D_8035408C);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = D_8035408C;
        ctx->ctr = R(12);
        ctx->lr = 0x80042D24u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x80042D40 daLiftDownOnBase_c::initializeState_Return (vtable slot 60, its StateID): a leaf */
static void liftdown_initializeState_Return(GM_CTX) {

}

/* 0x80042D50 daLiftDownOnBase_c::finalizeState_Return (vtable slot 62, its StateID): a leaf */
static void liftdown_finalizeState_Return(GM_CTX) {

}

/* 0x80042D60 daLiftDownOnBase_c::executeState_Return (vtable slot 61, its StateID): calls
 * fn_8015F470; virtual calls; a 16-byte frame */
static void liftdown_executeState_Return(GM_CTX) {
    I2_FN(0x80042D60u);
    LFS(2, F_0_25_B7A0);
    NV_R(30, R(3));
    LFS(1, R(3) + 976);
    R(3) = R(3) + 172;
    BL(0x80042D88u, hle_fn_8015F470);
    LFS(1, R(30) + 980);
    NV_R(31, R(3));
    LFS(2, F_0_25_B7A0);
    R(3) = R(30) + 176;
    BL(0x80042D9Cu, hle_fn_8015F470);
    R(4) = gm_u8(R(30) + 986);
    R(0) = gm_u8(R(30) + 985);
    if (CMPU(R(4), R(0)) <= 0) {
        if (CMPS(R(31), 0) != 0) {
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(30) + 916);
                R(4) = GM_HA(D_8035400C);
                R(3) = R(30) + 916;
                R(12) = gm_u32(R(12) + 24);
                R(4) = D_8035400C;
                ctx->ctr = R(12);
                ctx->lr = 0x80042DF8u; ppc_call_indirect(ctx, base, ctx->ctr);
            }
        }
    } else {
        R(12) = gm_u32(R(30) + 916);
        R(4) = GM_HA(D_8035404C);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = D_8035404C;
        ctx->ctr = R(12);
        ctx->lr = 0x80042DC8u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x80042E10 daLiftDownOnBase_c::initializeState_WaitMoveForever (vtable slot 63, its StateID): a
 * leaf */
static void liftdown_initializeState_WaitMoveForever(GM_CTX) {

}

/* 0x80042E20 daLiftDownOnBase_c::finalizeState_WaitMoveForever (vtable slot 65, its StateID): a
 * leaf */
static void liftdown_finalizeState_WaitMoveForever(GM_CTX) {

}

/* 0x80042E30 daLiftDownOnBase_c::executeState_WaitMoveForever (vtable slot 64, its StateID):
 * virtual calls */
static void liftdown_executeState_WaitMoveForever(GM_CTX) {
    R(4) = gm_u8(R(3) + 986);
    R(0) = gm_u8(R(3) + 985);
    if (CMPU(R(4), R(0)) > 0) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = GM_HA(D_8035410C);
        R(4) = D_8035410C;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x80042E60 daLiftDownOnBase_c::initializeState_MoveForever (vtable slot 66, its StateID): a leaf
 * */
static void liftdown_initializeState_MoveForever(GM_CTX) {

}

/* 0x80042E70 daLiftDownOnBase_c::finalizeState_MoveForever (vtable slot 68, its StateID): a leaf */
static void liftdown_finalizeState_MoveForever(GM_CTX) {

}

/* 0x80042E80 daLiftDownOnBase_c::executeState_MoveForever (vtable slot 67, its StateID): calls
 * UpdateObjectPosBasedOnSpeedValues_real */
static void liftdown_executeState_MoveForever(GM_CTX) {
    hle_UpdateObjectPosBasedOnSpeedValues_real(ctx, base);
}

/* 0x80042E90 daLiftDownOnBase_c::initializeState_StillForever (vtable slot 69, its StateID): a leaf
 * */
static void liftdown_initializeState_StillForever(GM_CTX) {

}

/* 0x80042EA0 daLiftDownOnBase_c::finalizeState_StillForever (vtable slot 71, its StateID): a leaf
 * */
static void liftdown_finalizeState_StillForever(GM_CTX) {

}

/* 0x80042EB0 daLiftDownOnBase_c::executeState_StillForever (vtable slot 70, its StateID): a leaf */
static void liftdown_executeState_StillForever(GM_CTX) {

}

/* 0x80042EC0 daLiftDownOnBase_c::~daLiftDownOnBase_c (vtable slot 16 (dBaseActor_c's,
 * NSMBW-Decomp's order)): calls dActorState_c::__dt, _Z17FreeFromGameHeap1Pv; a 16-byte frame */
static void liftdown_dtor_daLiftDownOnBase_c_42ec0(GM_CTX) {
    I2_FN(0x80042EC0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x80042EECu, hle___dt__13dActorState_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80042EFCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80042F20 (daLiftDownOnBase_c's static init: its StateIDs) (.ctors): calls daLiftDownOnBase_c: a
 * StateID base getter (returns &mNoState__12dStateBase_c, 0x80377A04), dStateBase_c::__ct,
 * __register_global_object, daLiftDownOnBase_c: a StateID base getter (returns
 * &mNoState__12dStateBase_c, 0x80377A04), daLiftDownOnBase_c: a StateID base getter (returns
 * &mNoState__12dStateBase_c, 0x80377A04), daLiftDownOnBase_c: a StateID base getter (returns
 * &mNoState__12dStateBase_c, 0x80377A04), daLiftDownOnBase_c: a StateID base getter (returns
 * &mNoState__12dStateBase_c, 0x80377A04), daLiftDownOnBase_c: a StateID base getter (returns
 * &mNoState__12dStateBase_c, 0x80377A04); a 256-byte frame */
static void liftdown_sinit(GM_CTX) {
    I2_FN(0x80042F20u);
    NV_R(28, GM_HA(VT_DSTAGEACTOR_C));
    NV_R(29, GM_HA(D_80354000));
    NV_R(28, VT_DSTAGEACTOR_C);
    R(5) = R(28) + 296;
    R(11) = gm_u32(R(28) + 296);
    R(4) = R(28) + 308;
    R(3) = R(28) + 320;
    R(10) = gm_u32(R(5) + 4);
    NV_R(29, D_80354000);
    R(9) = gm_u32(R(5) + 8);
    NV_R(25, R(28) + 512);
    R(8) = gm_u32(R(28) + 308);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 320);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(R(1) + 188, R(11));
    gm_set_u32(R(1) + 192, R(10));
    gm_set_u32(R(1) + 196, R(9));
    gm_set_u32(R(1) + 200, R(8));
    gm_set_u32(R(1) + 204, R(7));
    gm_set_u32(R(1) + 208, R(6));
    gm_set_u32(R(1) + 212, R(5));
    gm_set_u32(R(1) + 216, R(4));
    gm_set_u32(R(1) + 220, R(0));
    BL(0x80042FA0u, hle_fn_80042AE0);
    NV_R(26, R(3));
    R(4) = R(25);
    R(3) = R(29) + 12;
    BL(0x80042FB0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 12;
    NV_R(25, gm_u32(R(1) + 212));
    R(12) = gm_u32(R(1) + 216);
    NV_R(30, GM_HA(VT_DSTATEBASE_C_80307354));
    R(11) = gm_u32(R(1) + 220);
    NV_R(30, VT_DSTATEBASE_C_80307354);
    R(10) = gm_u32(R(1) + 200);
    NV_R(31, GM_HA(FN_80043490));
    R(9) = gm_u32(R(1) + 204);
    R(4) = FN_80043490;
    R(8) = gm_u32(R(1) + 208);
    R(5) = R(29) + 0;
    R(7) = gm_u32(R(1) + 188);
    R(6) = gm_u32(R(1) + 192);
    R(0) = gm_u32(R(1) + 196);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(29) + 12, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x8004301Cu, __register_global_object_802DC780);
    R(5) = R(28) + 332;
    R(4) = R(28) + 344;
    R(3) = R(28) + 356;
    R(11) = gm_u32(R(28) + 332);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(28) + 548);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 344);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 356);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(R(1) + 152, R(11));
    gm_set_u32(R(1) + 156, R(10));
    gm_set_u32(R(1) + 160, R(9));
    gm_set_u32(R(1) + 164, R(8));
    gm_set_u32(R(1) + 168, R(7));
    gm_set_u32(R(1) + 172, R(6));
    gm_set_u32(R(1) + 176, R(5));
    gm_set_u32(R(1) + 180, R(4));
    gm_set_u32(R(1) + 184, R(0));
    BL(0x80043078u, hle_fn_80042AF0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(29) + 76;
    BL(0x80043088u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 76;
    NV_R(25, gm_u32(R(1) + 176));
    R(12) = gm_u32(R(1) + 180);
    R(4) = R(31) + 13456;
    R(11) = gm_u32(R(1) + 184);
    R(5) = R(29) + 64;
    R(10) = gm_u32(R(1) + 164);
    R(9) = gm_u32(R(1) + 168);
    R(8) = gm_u32(R(1) + 172);
    R(7) = gm_u32(R(1) + 152);
    R(6) = gm_u32(R(1) + 156);
    R(0) = gm_u32(R(1) + 160);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(29) + 76, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x800430E8u, __register_global_object_802DC780);
    R(5) = R(28) + 368;
    R(4) = R(28) + 380;
    R(3) = R(28) + 392;
    R(11) = gm_u32(R(28) + 368);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(28) + 580);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 380);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 392);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(R(1) + 116, R(11));
    gm_set_u32(R(1) + 120, R(10));
    gm_set_u32(R(1) + 124, R(9));
    gm_set_u32(R(1) + 128, R(8));
    gm_set_u32(R(1) + 132, R(7));
    gm_set_u32(R(1) + 136, R(6));
    gm_set_u32(R(1) + 140, R(5));
    gm_set_u32(R(1) + 144, R(4));
    gm_set_u32(R(1) + 148, R(0));
    BL(0x80043144u, hle_fn_80042B00);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(29) + 140;
    BL(0x80043154u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 140;
    NV_R(25, gm_u32(R(1) + 140));
    R(12) = gm_u32(R(1) + 144);
    R(4) = R(31) + 13456;
    R(11) = gm_u32(R(1) + 148);
    R(5) = R(29) + 128;
    R(10) = gm_u32(R(1) + 128);
    R(9) = gm_u32(R(1) + 132);
    R(8) = gm_u32(R(1) + 136);
    R(7) = gm_u32(R(1) + 116);
    R(6) = gm_u32(R(1) + 120);
    R(0) = gm_u32(R(1) + 124);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(29) + 140, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x800431B4u, __register_global_object_802DC780);
    R(5) = R(28) + 404;
    R(4) = R(28) + 416;
    R(3) = R(28) + 428;
    R(11) = gm_u32(R(28) + 404);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(28) + 616);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 416);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 428);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(R(1) + 80, R(11));
    gm_set_u32(R(1) + 84, R(10));
    gm_set_u32(R(1) + 88, R(9));
    gm_set_u32(R(1) + 92, R(8));
    gm_set_u32(R(1) + 96, R(7));
    gm_set_u32(R(1) + 100, R(6));
    gm_set_u32(R(1) + 104, R(5));
    gm_set_u32(R(1) + 108, R(4));
    gm_set_u32(R(1) + 112, R(0));
    BL(0x80043210u, hle_fn_80042B10);
    NV_R(25, R(3));
    R(4) = R(27);
    R(3) = R(29) + 204;
    BL(0x80043220u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 204;
    NV_R(26, gm_u32(R(1) + 104));
    R(12) = gm_u32(R(1) + 108);
    R(4) = R(31) + 13456;
    R(11) = gm_u32(R(1) + 112);
    R(5) = R(29) + 192;
    R(10) = gm_u32(R(1) + 92);
    R(9) = gm_u32(R(1) + 96);
    R(8) = gm_u32(R(1) + 100);
    R(7) = gm_u32(R(1) + 80);
    R(6) = gm_u32(R(1) + 84);
    R(0) = gm_u32(R(1) + 88);
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(29) + 204, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80043280u, __register_global_object_802DC780);
    R(5) = R(28) + 440;
    R(4) = R(28) + 452;
    R(3) = R(28) + 464;
    R(11) = gm_u32(R(28) + 440);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(28) + 664);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 452);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 464);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(R(1) + 44, R(11));
    gm_set_u32(R(1) + 48, R(10));
    gm_set_u32(R(1) + 52, R(9));
    gm_set_u32(R(1) + 56, R(8));
    gm_set_u32(R(1) + 60, R(7));
    gm_set_u32(R(1) + 64, R(6));
    gm_set_u32(R(1) + 68, R(5));
    gm_set_u32(R(1) + 72, R(4));
    gm_set_u32(R(1) + 76, R(0));
    BL(0x800432DCu, hle_fn_80042B20);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(29) + 268;
    BL(0x800432ECu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 268;
    NV_R(27, gm_u32(R(1) + 68));
    R(12) = gm_u32(R(1) + 72);
    R(4) = R(31) + 13456;
    R(11) = gm_u32(R(1) + 76);
    R(5) = R(29) + 256;
    R(10) = gm_u32(R(1) + 56);
    R(9) = gm_u32(R(1) + 60);
    R(8) = gm_u32(R(1) + 64);
    R(7) = gm_u32(R(1) + 44);
    R(6) = gm_u32(R(1) + 48);
    R(0) = gm_u32(R(1) + 52);
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(29) + 268, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x8004334Cu, __register_global_object_802DC780);
    R(5) = R(28) + 476;
    R(4) = R(28) + 488;
    R(3) = R(28) + 500;
    R(11) = gm_u32(R(28) + 476);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(28) + 704);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 488);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 500);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(R(1) + 8, R(11));
    gm_set_u32(R(1) + 12, R(10));
    gm_set_u32(R(1) + 16, R(9));
    gm_set_u32(R(1) + 20, R(8));
    gm_set_u32(R(1) + 24, R(7));
    gm_set_u32(R(1) + 28, R(6));
    gm_set_u32(R(1) + 32, R(5));
    gm_set_u32(R(1) + 36, R(4));
    gm_set_u32(R(1) + 40, R(0));
    BL(0x800433A8u, hle_fn_80042B30);
    NV_R(28, R(3));
    R(4) = R(27);
    R(3) = R(29) + 332;
    BL(0x800433B8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 332;
    NV_R(27, gm_u32(R(1) + 32));
    R(12) = gm_u32(R(1) + 36);
    R(4) = R(31) + 13456;
    R(11) = gm_u32(R(1) + 40);
    R(5) = R(29) + 320;
    R(10) = gm_u32(R(1) + 20);
    R(9) = gm_u32(R(1) + 24);
    R(8) = gm_u32(R(1) + 28);
    R(7) = gm_u32(R(1) + 8);
    R(6) = gm_u32(R(1) + 12);
    R(0) = gm_u32(R(1) + 16);
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(29) + 332, R(30));
    gm_set_u32(R(3) + 48, R(28));
    BL(0x80043418u, __register_global_object_802DC780);
    R(11) = R(1) + 256;
}

/* ================================================================== daNetEnemy_c: the enemies on a climbing fence (by its StateIDs) */

/* 0x80044940 daNetEnemy_c: a StateID base getter (returns &mNoState__12dStateBase_c, 0x80377A04)
 * (its body): a leaf */
static void netenemy_stateBase_44940(GM_CTX) {
    R(3) = GM_HA(D_STATE_BASE_C_M_NO_STATE);
    R(3) = D_STATE_BASE_C_M_NO_STATE;
}

/* 0x80044950 daNetEnemy_c: a StateID base getter (returns &mNoState__12dStateBase_c, 0x80377A04)
 * (its body): a leaf */
static void netenemy_stateBase_44950(GM_CTX) {
    R(3) = GM_HA(D_STATE_BASE_C_M_NO_STATE);
    R(3) = D_STATE_BASE_C_M_NO_STATE;
}

/* 0x80044960 daNetEnemy_c::execute (vtable slot 6 (fBase_c's, NSMBW-Decomp's order)): calls
 * dStageActor_c::checkZoneBoundaries; virtual calls; a 16-byte frame */
static void netenemy_execute(GM_CTX) {
    I2_FN(0x80044960u);
    NV_R(30, R(3));
    R(4) = gm_u32(D_ENEMY_MNG_C_M_INSTANCE);
    R(0) = gm_u32(R(4) + 356);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u8(R(3) + 912);
        if (CMPS(R(0), 0) == 0) {
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            NV_R(31, 1);
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            ctx->lr = 0x800449A8u; ppc_call_indirect(ctx, base, ctx->ctr);
            R(12) = gm_u32(R(3) + 0);
            R(4) = GM_HA(D_8035418C);
            R(4) = D_8035418C;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            ctx->lr = 0x800449C0u; ppc_call_indirect(ctx, base, ctx->ctr);
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) |R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(30) + 916);
                R(3) = R(30) + 916;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                ctx->lr = 0x800449E4u; ppc_call_indirect(ctx, base, ctx->ctr);
                R(12) = gm_u32(R(3) + 0);
                R(4) = GM_HA(D_803541CC);
                R(4) = D_803541CC;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                ctx->lr = 0x800449FCu; ppc_call_indirect(ctx, base, ctx->ctr);
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) |R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    NV_R(31, 0);
                }
            }
            if (CMPS(R(31), 0) == 0) {
                R(0) = gm_u32(R(30) + 1316);
                if (CMPS(R(0), 0) == 0) {
                    R(12) = gm_u32(R(30) + 96);
                    R(4) = GM_HA(D_8035418C);
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = D_8035418C;
                    ctx->ctr = R(12);
                    ctx->lr = 0x80044A60u; ppc_call_indirect(ctx, base, ctx->ctr);
                } else {
                    R(12) = gm_u32(R(30) + 96);
                    R(4) = GM_HA(D_803541CC);
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = D_803541CC;
                    ctx->ctr = R(12);
                    ctx->lr = 0x80044A40u; ppc_call_indirect(ctx, base, ctx->ctr);
                }
            }
        }
    }
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ctx->lr = 0x80044A74u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 668);
    ctx->ctr = R(12);
    ctx->lr = 0x80044A88u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(30);
    R(4) = 0;
    BL(0x80044A94u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
}

/* 0x80044AB0 daNetEnemy_c::vf29C (vtable slot 165: the class's own virtual (by use)): a leaf */
static void netenemy_vf29C(GM_CTX) {

}

/* 0x80044AC0 (by use): a leaf */
static void netenemy_44ac0(GM_CTX) {
    R(4) = gm_u32(D_ENEMY_MNG_C_M_INSTANCE);
    gm_set_u32(R(4) + 356, R(3));
}

/* 0x80044AD0 daNetEnemy_c::initializeState_NetWait (vtable slot 158, its StateID): a leaf */
static void netenemy_initializeState_NetWait(GM_CTX) {

}

/* 0x80044AE0 daNetEnemy_c::finalizeState_NetWait (vtable slot 160, its StateID): a leaf */
static void netenemy_finalizeState_NetWait(GM_CTX) {

}

/* 0x80044AF0 daNetEnemy_c::executeState_NetWait (vtable slot 159, its StateID): virtual calls; a
 * 16-byte frame */
static void netenemy_executeState_NetWait(GM_CTX) {
    I2_FN(0x80044AF0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 664);
    ctx->ctr = R(12);
    ctx->lr = 0x80044B14u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = gm_u32(D_ENEMY_MNG_C_M_INSTANCE);
    R(0) = gm_u32(R(3) + 356);
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 44);
        ctx->ctr = R(12);
        ctx->lr = 0x80044B38u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(31) + 96);
        R(4) = R(3);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        ctx->lr = 0x80044B50u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x80044B70 daNetEnemy_c::vf298 (vtable slot 164: the class's own virtual (by use)): a leaf */
static void netenemy_vf298(GM_CTX) {

}

/* 0x80044B80 daNetEnemy_c::initializeState_NetMove (vtable slot 161, its StateID): a leaf */
static void netenemy_initializeState_NetMove(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 388, R(0));
}

/* 0x80044B90 daNetEnemy_c::finalizeState_NetMove (vtable slot 163, its StateID): a leaf */
static void netenemy_finalizeState_NetMove(GM_CTX) {
    R(0) = gm_u8(R(3) + 913);
    R(5) = GM_HA(D_8042BB20);
    LFS(0, R(3) + 232);
    R(4) = GM_HA(D_8042BB18);
    R(6) = gm_u8(R(3) + 840);
    R(8) = R(0) ^ 0x1u;
    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
    R(4) = D_8042BB18;
    R(0) = gm_u8(R(4) + R(8));
    R(7) = R(6) ^ 0x1u;
    R(4) = GM_HA(FN_D_EN_C_COLLISION_CALLBACK);
    R(6) = rotl32(R(8), 2) & 0xFFFFFFFCu;
    R(5) = D_8042BB20;
    R(4) = FN_D_EN_C_COLLISION_CALLBACK;
    LFS(1, R(5) + R(6));
    gm_set_u8(R(3) + 913, R(8));
    gm_set_u8(R(3) + 840, R(7));
    STFS(R(3) + 180, 1);
    STFS(R(3) + 232, 0);
    gm_set_u8(R(3) + 487, R(0));
    gm_set_u32(R(3) + 388, R(4));
    gm_set_u8(R(3) + 721, R(0));
}

/* 0x80044BF0 daNetEnemy_c::executeState_NetMove (vtable slot 162, its StateID): virtual calls; a
 * 16-byte frame */
static void netenemy_executeState_NetMove(GM_CTX) {
    I2_FN(0x80044BF0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 664);
    ctx->ctr = R(12);
    ctx->lr = 0x80044C14u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = gm_u32(D_ENEMY_MNG_C_M_INSTANCE);
    R(0) = gm_u32(R(3) + 356);
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 44);
        ctx->ctr = R(12);
        ctx->lr = 0x80044C38u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(31) + 96);
        R(4) = R(3);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        ctx->lr = 0x80044C50u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x80044C70 (daNetEnemy_c's static init: its StateIDs) (.ctors): calls daNetEnemy_c: a StateID
 * base getter (returns &mNoState__12dStateBase_c, 0x80377A04), dStateBase_c::__ct,
 * __register_global_object, daNetEnemy_c: a StateID base getter (returns &mNoState__12dStateBase_c,
 * 0x80377A04); a 112-byte frame */
static void netenemy_sinit(GM_CTX) {
    I2_FN(0x80044C70u);
    NV_R(29, GM_HA(VT_DEN_C_80307580));
    NV_R(28, GM_HA(D_80354180));
    NV_R(29, VT_DEN_C_80307580);
    R(5) = R(29) + 672;
    R(11) = gm_u32(R(29) + 672);
    R(4) = R(29) + 684;
    R(3) = R(29) + 696;
    R(10) = gm_u32(R(5) + 4);
    NV_R(28, D_80354180);
    R(9) = gm_u32(R(5) + 8);
    NV_R(27, R(29) + 744);
    R(8) = gm_u32(R(29) + 684);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 696);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(R(1) + 44, R(11));
    gm_set_u32(R(1) + 48, R(10));
    gm_set_u32(R(1) + 52, R(9));
    gm_set_u32(R(1) + 56, R(8));
    gm_set_u32(R(1) + 60, R(7));
    gm_set_u32(R(1) + 64, R(6));
    gm_set_u32(R(1) + 68, R(5));
    gm_set_u32(R(1) + 72, R(4));
    gm_set_u32(R(1) + 76, R(0));
    BL(0x80044CF0u, hle_fn_80044940);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 12;
    BL(0x80044D00u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    NV_R(27, gm_u32(R(1) + 68));
    R(12) = gm_u32(R(1) + 72);
    NV_R(30, GM_HA(VT_DSTATEBASE_C_803078A8));
    R(11) = gm_u32(R(1) + 76);
    NV_R(30, VT_DSTATEBASE_C_803078A8);
    R(10) = gm_u32(R(1) + 56);
    NV_R(31, GM_HA(FN_80044EB0));
    R(9) = gm_u32(R(1) + 60);
    R(4) = FN_80044EB0;
    R(8) = gm_u32(R(1) + 64);
    R(5) = R(28) + 0;
    R(7) = gm_u32(R(1) + 44);
    R(6) = gm_u32(R(1) + 48);
    R(0) = gm_u32(R(1) + 52);
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 12, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80044D6Cu, __register_global_object_802DC780);
    R(5) = R(29) + 708;
    R(4) = R(29) + 720;
    R(3) = R(29) + 732;
    R(11) = gm_u32(R(29) + 708);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 776);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 720);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 732);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(R(1) + 8, R(11));
    gm_set_u32(R(1) + 12, R(10));
    gm_set_u32(R(1) + 16, R(9));
    gm_set_u32(R(1) + 20, R(8));
    gm_set_u32(R(1) + 24, R(7));
    gm_set_u32(R(1) + 28, R(6));
    gm_set_u32(R(1) + 32, R(5));
    gm_set_u32(R(1) + 36, R(4));
    gm_set_u32(R(1) + 40, R(0));
    BL(0x80044DC8u, hle_fn_80044950);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 76;
    BL(0x80044DD8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 76;
    NV_R(27, gm_u32(R(1) + 32));
    R(12) = gm_u32(R(1) + 36);
    R(4) = R(31) + 20144;
    R(11) = gm_u32(R(1) + 40);
    R(5) = R(28) + 64;
    R(10) = gm_u32(R(1) + 20);
    R(9) = gm_u32(R(1) + 24);
    R(8) = gm_u32(R(1) + 28);
    R(7) = gm_u32(R(1) + 8);
    R(6) = gm_u32(R(1) + 12);
    R(0) = gm_u32(R(1) + 16);
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 76, R(30));
    gm_set_u32(R(3) + 48, R(29));
    BL(0x80044E38u, __register_global_object_802DC780);
    R(11) = R(1) + 112;
}

/* ================================================================== the pipe base (by use: obj_dokan_A / obj_dokan_B's resources) */

/* 0x800451F0 (by use): calls HurtMarioBecauseOfBeingSquashed */
static void dokan_451f0(GM_CTX) {
    R(5) = gm_u8(R(3) + 986);
    R(6) = R(3);
    R(5) = R(5) + 1;
    if (CMPU(R(5), 0xFFu) > 0) {
        R(5) = 255;
    }
    gm_set_u8(R(3) + 986, R(5));
    R(5) = gm_u8(R(4) + 908);
    if (CMPU(R(5), 0x3u) != 0) {
        R(0) = gm_u8(R(3) + 984);
        if (CMPS(R(0), 0) == 0) {
            if (CMPU(R(5), 0x1u) == 0) {
                R(0) = gm_u8(R(3) + 840);
                if (CMPU(R(0), 0x1u) > 0) {
                    LFS(1, R(3) + 200);
                    LFS(0, F_0_B808);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (!CR_BIT(ctx, 1)) {
                        R(3) = R(4);
                        R(4) = R(6);
                        R(5) = 9;
                        hle_HurtMarioBecauseOfBeingSquashed(ctx, base);
                    } else {
                        R(3) = R(4);
                        R(4) = R(6);
                        R(5) = 1;
                        hle_HurtMarioBecauseOfBeingSquashed(ctx, base);
                    }
                }
            }
        }
    }
}

/* 0x80045270 (by use): calls HurtMarioBecauseOfBeingSquashed */
static void dokan_45270(GM_CTX) {
    R(5) = gm_u8(R(4) + 908);
    R(6) = R(3);
    if (CMPU(R(5), 0x3u) != 0) {
        R(0) = gm_u8(R(3) + 984);
        if (CMPS(R(0), 0) == 0) {
            if (CMPU(R(5), 0x1u) == 0) {
                R(0) = gm_u8(R(3) + 840);
                if (CMPU(R(0), 0x1u) > 0) {
                    LFS(1, R(3) + 200);
                    LFS(0, F_0_B808);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (!CR_BIT(ctx, 0)) {
                        R(3) = R(4);
                        R(4) = R(6);
                        R(5) = 10;
                        hle_HurtMarioBecauseOfBeingSquashed(ctx, base);
                    } else {
                        R(3) = R(4);
                        R(4) = R(6);
                        R(5) = 2;
                        hle_HurtMarioBecauseOfBeingSquashed(ctx, base);
                    }
                }
            }
        }
    }
}

/* 0x800452E0 (by use): calls HurtMarioBecauseOfBeingSquashed */
static void dokan_452e0(GM_CTX) {
    R(6) = gm_u8(R(4) + 908);
    R(7) = R(3);
    if (CMPU(R(6), 0x3u) != 0) {
        R(0) = gm_u8(R(3) + 984);
        if (CMPS(R(0), 0) == 0) {
            if (CMPU(R(6), 0x1u) == 0) {
                R(0) = gm_u8(R(3) + 840);
                if (CMPU(R(0), 0x1u) <= 0) {
                    if (CMPS(R(5), 0) == 0) {
                        LFS(1, R(3) + 196);
                        LFS(0, F_0_B808);
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (!CR_BIT(ctx, 0)) {
                            R(3) = R(4);
                            R(4) = R(7);
                            R(5) = 11;
                            hle_HurtMarioBecauseOfBeingSquashed(ctx, base);
                        } else {
                            R(3) = R(4);
                            R(4) = R(7);
                            R(5) = 5;
                            hle_HurtMarioBecauseOfBeingSquashed(ctx, base);
                        }
                    } else {
                        LFS(1, R(3) + 196);
                        LFS(0, F_0_B808);
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (!CR_BIT(ctx, 1)) {
                            R(3) = R(4);
                            R(4) = R(7);
                            R(5) = 12;
                            hle_HurtMarioBecauseOfBeingSquashed(ctx, base);
                        } else {
                            R(3) = R(4);
                            R(4) = R(7);
                            R(5) = 6;
                            hle_HurtMarioBecauseOfBeingSquashed(ctx, base);
                        }
                    }
                }
            }
        }
    }
}

/* 0x80045380 (by use): a leaf */
static void dokan_45380(GM_CTX) {
    R(0) = gm_u8(R(3) + 984);
    if (CMPS(R(0), 0) == 0) {
        LFS(1, R(3) + 200);
        LFS(0, F_0_B808);
        cr_fcmp(ctx, 0, F(1), F(0));
        R(3) = ctx->cr;
        R(3) = rotl32(R(3), 2) & 0x1u;
    } else {
        R(3) = 0;
    }
}

/* 0x800453B0 (by use): a leaf */
static void dokan_453b0(GM_CTX) {
    R(0) = gm_u8(R(3) + 984);
    if (CMPS(R(0), 0) == 0) {
        LFS(1, R(3) + 200);
        LFS(0, F_0_B808);
        cr_fcmp(ctx, 0, F(1), F(0));
        R(3) = ctx->cr;
        R(3) = rotl32(R(3), 1) & 0x1u;
    } else {
        R(3) = 0;
    }
}

/* 0x800453E0 (by use): a leaf */
static void dokan_453e0(GM_CTX) {
    R(0) = gm_u8(R(3) + 984);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u8(R(3) + 840);
        if (CMPU(R(0), 0x1u) <= 0) {
            if (CMPS(R(5), 0) == 0) {
                LFS(1, R(3) + 196);
                LFS(0, F_0_B808);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 0)) {
                    R(3) = 1;
                    return;
                }
            } else {
                LFS(1, R(3) + 196);
                LFS(0, F_0_B808);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 1)) {
                    R(3) = 1;
                    return;
                }
            }
            R(3) = 0;
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
}

/* 0x80045450 daObjDokan_c::execute (vtable slot 6 (fBase_c's, NSMBW-Decomp's order)): calls
 * dBg_ctr_c::calc; a 16-byte frame */
static void dokan_execute(GM_CTX) {
    I2_FN(0x80045450u);
    NV_R(31, R(3));
    R(3) = R(3) + 988;
    BL(0x8004546Cu, hle_calc__9dBg_ctr_cFv);
    R(0) = 0;
    gm_set_u8(R(31) + 986, R(0));
    R(3) = 1;
}

/* 0x80045490 daObjDokan_c::doDelete (vtable slot 3 (fBase_c's, NSMBW-Decomp's order)): calls
 * dBg_ctr_c::release; a 16-byte frame */
static void dokan_doDelete(GM_CTX) {
    I2_FN(0x80045490u);
    R(3) = R(3) + 988;
    BL(0x800454A4u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x800454C0 (by use): a leaf */
static void dokan_454c0(GM_CTX) {
    R(6) = GM_HA(FN_DOKAN_451F0);
    R(5) = GM_HA(FN_DOKAN_45270);
    R(4) = GM_HA(FN_DOKAN_452E0);
    R(6) = FN_DOKAN_451F0;
    R(5) = FN_DOKAN_45270;
    R(4) = FN_DOKAN_452E0;
    gm_set_u32(R(3) + 16, R(6));
    gm_set_u32(R(3) + 20, R(5));
    gm_set_u32(R(3) + 24, R(4));
}

/* 0x800454F0 (by use): a leaf */
static void dokan_454f0(GM_CTX) {
    R(6) = GM_HA(FN_DOKAN_45380);
    R(5) = GM_HA(FN_DOKAN_453B0);
    R(4) = GM_HA(FN_DOKAN_453E0);
    R(6) = FN_DOKAN_45380;
    R(5) = FN_DOKAN_453B0;
    R(4) = FN_DOKAN_453E0;
    gm_set_u32(R(3) + 1064, R(6));
    gm_set_u32(R(3) + 1068, R(5));
    gm_set_u32(R(3) + 1072, R(4));
}

/* 0x80045520 daObjDokan_c::~daObjDokan_c (vtable slot 16 (dBaseActor_c's, NSMBW-Decomp's order)):
 * calls dBg_ctr_c::__dt, dActorState_c::__dt, _Z17FreeFromGameHeap1Pv; a 16-byte frame */
static void dokan_dtor_daObjDokan_c(GM_CTX) {
    I2_FN(0x80045520u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 988;
        BL(0x80045550u, hle___dt__9dBg_ctr_cFv);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x80045564u, hle___dt__13dActorState_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80045574u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80045590 (by use): calls fn_80045A10; a 32-byte frame */
static void dokan_45590(GM_CTX) {
    I2_FN(0x80045590u);
    R(8) = 0x43300000u;
    R(7) = R(6);
    R(6) = R(5);
    { uint32_t ea_ = D_I2F_UNSIGNED_B818; ctx->f[2].u = ld64(base, ea_); }
    R(5) = 0;
    R(9) = gm_u32(R(3) + 4);
    gm_set_u32(R(1) + 8, R(8));
    R(0) = R(9) & 0xFu;
    LFS(3, F_16_B810);
    gm_set_u32(R(1) + 12, R(0));
    R(0) = rotl32(R(9), 28) & 0x3u;
    { uint32_t ea_ = (R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 20, R(0));
    FS(1, F(0) - F(2));
    gm_set_u32(R(1) + 16, R(8));
    FS(1, F(1) * F(3));
    { uint32_t ea_ = (R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
    FS(2, F(0) - F(2));
    FS(1, F(1) + F(3));
    BL(0x800455ECu, hle_fn_80045A10);
}

/* 0x80045600 (by use): calls dStageActor_c::checkZoneBoundaries, daObjDokan_c::execute; a 16-byte
 * frame */
static void dokan_45600(GM_CTX) {
    I2_FN(0x80045600u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x8004561Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        BL(0x80045634u, hle_fn_80045B10);
    } else {
        R(3) = 1;
    }
}

/* 0x80045650 daObjDokan_c::~daObjDokan_c (vtable slot 16 (dBaseActor_c's, NSMBW-Decomp's order)):
 * calls dBg_ctr_c::__dt, __destroy_arr, dHeapAllocator_c::__dt, dStageActor_c::__dt,
 * _Z17FreeFromGameHeap1Pv; a 16-byte frame */
static void dokan_dtor_daObjDokan_c_45650(GM_CTX) {
    I2_FN(0x80045650u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1252;
        BL(0x80045680u, hle___dt__9dBg_ctr_cFv);
        R(4) = GM_HA(FN_M3D_ANM_TEX_SRT_C_DT);
        R(3) = R(30) + 1164;
        R(4) = FN_M3D_ANM_TEX_SRT_C_DT;
        R(5) = 44;
        R(6) = 2;
        BL(0x80045698u, __destroy_arr_802DCA98);
        R(4) = GM_HA(FN_M3D_ANM_TEX_PAT_C_DT);
        R(3) = R(30) + 1076;
        R(4) = FN_M3D_ANM_TEX_PAT_C_DT;
        R(5) = 44;
        R(6) = 2;
        BL(0x800456B0u, __destroy_arr_802DCA98);
        R(4) = GM_HA(FN_M3D_MDL_C_DT);
        R(3) = R(30) + 948;
        R(4) = FN_M3D_MDL_C_DT;
        R(5) = 64;
        R(6) = 2;
        BL(0x800456C8u, __destroy_arr_802DCA98);
        R(3) = R(30) + 916;
        R(4) = -1;
        BL(0x800456D4u, hle___dt__16dHeapAllocator_cFv);
        R(3) = R(30);
        R(4) = 0;
        BL(0x800456E0u, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x800456F0u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80045710 (by use): calls dHeapAllocator_c::createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_,
 * nw4r::g3d::ResFile::GetResMdl, m3d::mdl_c::setup, m3d::mdl_c::sub_80064BF0,
 * nw4r::g3d::ResFile::GetResAnmTexPat, m3d::anmTexPat_c::setup, m3d::anmTexPat_c::bindEntry,
 * m3d::anmTexPat_c::setFrameForEntry, nw4r::g3d::ResFile::GetResAnmTexSrt, m3d::anmTexSrt_c::setup,
 * m3d::anmTexSrt_c::bindEntry, m3d::anmTexSrt_c::setFrameForEntry, dHeapAllocator_c::adjustFrmHeap;
 * virtual calls; a 96-byte frame */
static void dokan_45710(GM_CTX) {
    I2_FN(0x80045710u);
    R(4) = GM_HA(M_HEAP_GAME_HEAPS);
    R(6) = 0;
    R(7) = 32;
    ctx->f[31].u = ctx->f[1].u;
    NV_R(29, GM_HA(STR_80307A38));
    NV_R(29, STR_80307A38);
    NV_R(28, R(3));
    R(3) = R(3) + 916;
    R(5) = gm_u32(M_HEAP_GAME_HEAPS);
    R(4) = -1;
    BL(0x8004575Cu, hle_createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl);
    R(3) = gm_u32(DVDCLASS);
    R(5) = R(29) + 0;
    R(4) = R(29) + 20;
    R(3) = R(3) + 4;
    BL(0x80045770u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 944, R(3));
    R(3) = R(28) + 944;
    R(4) = R(29) + 32;
    BL(0x80045780u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 44, R(3));
    R(3) = R(28) + 948;
    R(4) = R(1) + 44;
    R(5) = R(28) + 916;
    R(6) = 551;
    R(7) = 1;
    R(8) = 0;
    BL(0x800457A0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 948;
    BL(0x800457A8u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(28) + 944;
    R(4) = R(29) + 44;
    BL(0x800457B4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 40, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 1012;
    R(4) = R(1) + 40;
    R(5) = R(28) + 916;
    R(6) = 551;
    R(7) = 1;
    R(8) = 0;
    BL(0x800457D8u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1012;
    BL(0x800457E0u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(28) + 944;
    R(4) = R(29) + 32;
    BL(0x800457ECu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 32, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1076;
    R(4) = R(1) + 36;
    gm_set_u32(R(1) + 36, R(30));
    R(5) = R(1) + 32;
    R(6) = R(28) + 916;
    R(7) = 0;
    R(8) = 1;
    BL(0x80045814u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    gm_set_u32(R(1) + 60, R(31));
    R(3) = R(28) + 1076;
    R(4) = R(28) + 948;
    R(5) = R(1) + 60;
    R(6) = 0;
    R(7) = 1;
    BL(0x80045830u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(28) + 948);
    R(3) = R(28) + 948;
    R(4) = R(28) + 1076;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ctx->lr = 0x80045848u; ppc_call_indirect(ctx, base, ctx->ctr);
    ctx->f[1].u = ctx->f[31].u;
    R(3) = R(28) + 1076;
    R(4) = 0;
    BL(0x80045858u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(28) + 944;
    R(4) = R(29) + 44;
    BL(0x80045864u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 24, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1120;
    R(4) = R(1) + 28;
    gm_set_u32(R(1) + 28, R(30));
    R(5) = R(1) + 24;
    R(6) = R(28) + 916;
    R(7) = 0;
    R(8) = 1;
    BL(0x8004588Cu, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    gm_set_u32(R(1) + 56, R(31));
    R(3) = R(28) + 1120;
    R(4) = R(28) + 1012;
    R(5) = R(1) + 56;
    R(6) = 0;
    R(7) = 1;
    BL(0x800458A8u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(28) + 1012);
    R(3) = R(28) + 1012;
    R(4) = R(28) + 1120;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ctx->lr = 0x800458C0u; ppc_call_indirect(ctx, base, ctx->ctr);
    ctx->f[1].u = ctx->f[31].u;
    R(3) = R(28) + 1120;
    R(4) = 0;
    BL(0x800458D0u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(28) + 944;
    R(4) = R(29) + 32;
    BL(0x800458DCu, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1164;
    R(4) = R(1) + 20;
    gm_set_u32(R(1) + 20, R(30));
    R(5) = R(1) + 16;
    R(6) = R(28) + 916;
    R(7) = 0;
    R(8) = 1;
    BL(0x80045904u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    gm_set_u32(R(1) + 52, R(31));
    R(3) = R(28) + 1164;
    R(4) = R(28) + 948;
    R(5) = R(1) + 52;
    R(6) = 0;
    R(7) = 1;
    BL(0x80045920u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(12) = gm_u32(R(28) + 948);
    R(3) = R(28) + 948;
    R(4) = R(28) + 1164;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ctx->lr = 0x80045938u; ppc_call_indirect(ctx, base, ctx->ctr);
    ctx->f[1].u = ctx->f[31].u;
    R(3) = R(28) + 1164;
    R(4) = 0;
    BL(0x80045948u, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
    R(3) = R(28) + 944;
    R(4) = R(29) + 44;
    BL(0x80045954u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1208;
    R(4) = R(1) + 12;
    gm_set_u32(R(1) + 12, R(30));
    R(5) = R(1) + 8;
    R(6) = R(28) + 916;
    R(7) = 0;
    R(8) = 1;
    BL(0x8004597Cu, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    gm_set_u32(R(1) + 48, R(31));
    R(3) = R(28) + 1208;
    R(4) = R(28) + 1012;
    R(5) = R(1) + 48;
    R(6) = 0;
    R(7) = 1;
    BL(0x80045998u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(12) = gm_u32(R(28) + 1012);
    R(3) = R(28) + 1012;
    R(4) = R(28) + 1208;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ctx->lr = 0x800459B0u; ppc_call_indirect(ctx, base, ctx->ctr);
    ctx->f[1].u = ctx->f[31].u;
    R(3) = R(28) + 1208;
    R(4) = 0;
    BL(0x800459C0u, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
    R(3) = R(28) + 916;
    BL(0x800459C8u, hle_adjustFrmHeap__16dHeapAllocator_cFv);
}

/* 0x800459F0 (by use): a leaf */
static void dokan_459f0(GM_CTX) {
    LFS(1, F_0_0625_B820);
    LFS(0, R(3) + 1480);
    FS(0, F(1) * F(0));
    STFS(R(3) + 224, 0);
}

/* 0x80045A10 (by use): calls dBg_ctr_c::set, dBg_ctr_c::entry, fn_80045710, fn_800459F0; a 48-byte
 * frame */
static void dokan_45a10(GM_CTX) {
    I2_FN(0x80045A10u);
    LFS(0, F_16_B828);
    R(8) = 3;
    R(0) = (int32_t)R(4) * 12;
    R(4) = GM_HA(D_802EE948);
    LFS(5, F_1_B824);
    R(9) = 0;
    R(4) = D_802EE948;
    ctx->f[31].u = ctx->f[2].u;
    FS(2, F(0) + F(1));
    LFS(4, F_0_B82C);
    NV_R(31, R(4) + R(0));
    LFS(3, R(31) + 4);
    NV_R(30, R(6));
    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 8);
    NV_R(29, R(5));
    R(5) = R(7);
    R(6) = 0;
    NV_R(28, R(3));
    R(4) = R(28);
    R(7) = 0;
    STFS(R(3) + 1480, 1);
    ctx->f[1].u = ctx->f[3].u ^ 0x8000000000000000ull;
    R(10) = 0;
    STFS(R(3) + 220, 5);
    STFS(R(3) + 224, 5);
    STFS(R(3) + 228, 5);
    gm_set_u16(R(3) + 260, R(0));
    R(3) = R(3) + 1252;
    BL(0x80045AA8u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    gm_set_u32(R(28) + 1456, R(30));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u32(R(28) + 1460, R(0));
    }
    R(3) = R(28) + 1252;
    BL(0x80045AC4u, hle_entry__9dBg_ctr_cFv);
    LFS(1, R(31) + 0);
    R(3) = R(28);
    FS(1, F(1) + F(31));
    BL(0x80045AD4u, hle_fn_80045710);
    R(3) = R(28);
    BL(0x80045ADCu, hle_fn_800459F0);
}

/* 0x80045B10 daObjDokan_c::execute (vtable slot 6 (fBase_c's, NSMBW-Decomp's order)): calls
 * dBg_ctr_c::calc, fn_800459F0; a 16-byte frame */
static void dokan_execute_45b10(GM_CTX) {
    I2_FN(0x80045B10u);
    NV_R(31, R(3));
    R(3) = R(3) + 1252;
    BL(0x80045B2Cu, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x80045B34u, hle_fn_800459F0);
    R(3) = 1;
}

/* 0x80045B50 daObjDokan_c::draw (vtable slot 9 (fBase_c's, NSMBW-Decomp's order)): calls
 * PSMTXTrans, mMtx::applyRotationZ, PSMTXConcat, m3d::mdl_c::setDrawMatrix, m3d::mdl_c::setScale;
 * virtual calls; a 144-byte frame */
static void dokan_draw(GM_CTX) {
    I2_FN(0x80045B50u);
    NV_R(29, R(3));
    LFS(31, R(3) + 1480);
    NV_R(31, (uint32_t)(int16_t)gm_u16(R(3) + 260));
    LFS(1, R(3) + 172);
    LFS(2, R(3) + 176);
    LFS(3, R(3) + 180);
    R(3) = R(3) + 124;
    BL(0x80045B90u, PSMTXTrans_801C0BD0);
    gm_set_u16(R(1) + 12, R(31));
    R(3) = R(29) + 124;
    R(4) = R(1) + 12;
    BL(0x80045BA0u, hle_applyRotationZ__4mMtxFPs);
    LFS(1, F_0_B82C);
    R(3) = R(1) + 64;
    LFS(0, F_0_5_B830);
    ctx->f[3].u = ctx->f[1].u;
    FS(2, F(0) * F(31));
    BL(0x80045BB8u, PSMTXTrans_801C0BD0);
    R(3) = R(29) + 124;
    R(4) = R(1) + 64;
    R(5) = R(3);
    BL(0x80045BC8u, PSMTXConcat_801C0540);
    NV_R(30, R(29) + 1012);
    R(4) = R(29) + 124;
    R(3) = R(30);
    BL(0x80045BD8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30);
    R(4) = R(29) + 220;
    BL(0x80045BE4u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(12) = gm_u32(R(30) + 0);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x80045BF8u; ppc_call_indirect(ctx, base, ctx->ctr);
    LFS(1, R(29) + 172);
    R(3) = R(29) + 124;
    LFS(2, R(29) + 176);
    LFS(3, R(29) + 180);
    BL(0x80045C0Cu, PSMTXTrans_801C0BD0);
    gm_set_u16(R(1) + 8, R(31));
    R(3) = R(29) + 124;
    R(4) = R(1) + 8;
    BL(0x80045C1Cu, hle_applyRotationZ__4mMtxFPs);
    LFS(1, F_0_B82C);
    ctx->f[2].u = ctx->f[31].u;
    R(3) = R(1) + 16;
    ctx->f[3].u = ctx->f[1].u;
    BL(0x80045C30u, PSMTXTrans_801C0BD0);
    R(3) = R(29) + 124;
    R(4) = R(1) + 16;
    R(5) = R(3);
    BL(0x80045C40u, PSMTXConcat_801C0540);
    NV_R(30, R(29) + 948);
    R(4) = R(29) + 124;
    R(3) = R(30);
    BL(0x80045C50u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(0) = gm_u8(D_80429C80);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = GM_HA(D_80354200);
        LFS(0, F_1_B824);
        R(3) = D_80354200;
        R(0) = 1;
        STFS(D_80354200, 0);
        STFS(R(3) + 4, 0);
        STFS(R(3) + 8, 0);
        gm_set_u8(D_80429C80, R(0));
    }
    R(4) = GM_HA(D_80354200);
    R(3) = R(30);
    R(4) = D_80354200;
    BL(0x80045C8Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(12) = gm_u32(R(30) + 0);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x80045CA0u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = 1;
}

/* 0x80045CD0 daObjDokan_c::doDelete (vtable slot 3 (fBase_c's, NSMBW-Decomp's order)): calls
 * dBg_ctr_c::release; a 16-byte frame */
static void dokan_doDelete_45cd0(GM_CTX) {
    I2_FN(0x80045CD0u);
    R(3) = R(3) + 1252;
    BL(0x80045CE4u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x80045D00 (by use): calls fn_8007FD10 */
static void dokan_45d00(GM_CTX) {
    LFS(0, F_16_B828);
    STFS(R(3) + 1480, 1);
    R(3) = R(3) + 1252;
    FS(1, F(0) + F(1));
    hle_fn_8007FD10(ctx, base);
}

/* 0x80045D20 (by use): calls HurtMarioBecauseOfBeingSquashed */
static void dokan_45d20(GM_CTX) {
    R(0) = gm_u8(R(4) + 908);
    R(5) = R(3);
    if (CMPU(R(0), 0x3u) != 0) {
        if (CMPU(R(0), 0x1u) == 0) {
            R(0) = gm_u8(R(3) + 989);
            if (CMPU(R(0), 0x1u) > 0) {
                LFS(1, R(3) + 200);
                LFS(0, F_0_B838);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (!CR_BIT(ctx, 1)) {
                    R(3) = R(4);
                    R(4) = R(5);
                    R(5) = 9;
                    hle_HurtMarioBecauseOfBeingSquashed(ctx, base);
                } else {
                    R(3) = R(4);
                    R(4) = R(5);
                    R(5) = 1;
                    hle_HurtMarioBecauseOfBeingSquashed(ctx, base);
                }
            }
        }
    }
}

/* 0x80045D80 (by use): calls HurtMarioBecauseOfBeingSquashed */
static void dokan_45d80(GM_CTX) {
    R(0) = gm_u8(R(4) + 908);
    R(5) = R(3);
    if (CMPU(R(0), 0x3u) != 0) {
        if (CMPU(R(0), 0x1u) == 0) {
            R(0) = gm_u8(R(3) + 989);
            if (CMPU(R(0), 0x1u) > 0) {
                LFS(1, R(3) + 200);
                LFS(0, F_0_B838);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (!CR_BIT(ctx, 0)) {
                    R(3) = R(4);
                    R(4) = R(5);
                    R(5) = 10;
                    hle_HurtMarioBecauseOfBeingSquashed(ctx, base);
                } else {
                    R(3) = R(4);
                    R(4) = R(5);
                    R(5) = 2;
                    hle_HurtMarioBecauseOfBeingSquashed(ctx, base);
                }
            }
        }
    }
}

/* 0x80045DE0 (by use): calls HurtMarioBecauseOfBeingSquashed */
static void dokan_45de0(GM_CTX) {
    R(0) = gm_u8(R(4) + 908);
    R(6) = R(3);
    if (CMPU(R(0), 0x3u) != 0) {
        if (CMPU(R(0), 0x1u) == 0) {
            R(0) = gm_u8(R(3) + 989);
            if (CMPU(R(0), 0x1u) <= 0) {
                if (CMPS(R(5), 0) == 0) {
                    LFS(1, R(3) + 196);
                    LFS(0, F_0_B838);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (!CR_BIT(ctx, 0)) {
                        R(3) = R(4);
                        R(4) = R(6);
                        R(5) = 11;
                        hle_HurtMarioBecauseOfBeingSquashed(ctx, base);
                    } else {
                        R(3) = R(4);
                        R(4) = R(6);
                        R(5) = 5;
                        hle_HurtMarioBecauseOfBeingSquashed(ctx, base);
                    }
                } else {
                    LFS(1, R(3) + 196);
                    LFS(0, F_0_B838);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (!CR_BIT(ctx, 1)) {
                        R(3) = R(4);
                        R(4) = R(6);
                        R(5) = 12;
                        hle_HurtMarioBecauseOfBeingSquashed(ctx, base);
                    } else {
                        R(3) = R(4);
                        R(4) = R(6);
                        R(5) = 6;
                        hle_HurtMarioBecauseOfBeingSquashed(ctx, base);
                    }
                }
            }
        }
    }
}

/* 0x80045E70 (by use): a leaf */
static void dokan_45e70(GM_CTX) {
    LFS(1, R(3) + 200);
    LFS(0, F_0_B838);
    cr_fcmp(ctx, 0, F(1), F(0));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 2) & 0x1u;
}

/* 0x80045E90 (by use): a leaf */
static void dokan_45e90(GM_CTX) {
    LFS(1, R(3) + 200);
    LFS(0, F_0_B838);
    cr_fcmp(ctx, 0, F(1), F(0));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 1) & 0x1u;
}

/* 0x80045EB0 (by use): a leaf */
static void dokan_45eb0(GM_CTX) {
    if (CMPS(R(5), 0) == 0) {
        LFS(1, R(3) + 196);
        LFS(0, F_0_B838);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(3) = 1;
            return;
        }
    } else {
        LFS(1, R(3) + 196);
        LFS(0, F_0_B838);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80045EF0 daObjDokan_c::doDelete (vtable slot 3 (fBase_c's, NSMBW-Decomp's order)): calls
 * dBg_ctr_c::release; a 16-byte frame */
static void dokan_doDelete_45ef0(GM_CTX) {
    I2_FN(0x80045EF0u);
    R(3) = R(3) + 992;
    BL(0x80045F04u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x80045F20 (by use): calls dBg_ctr_c::entry */
static void dokan_45f20(GM_CTX) {
    R(3) = R(3) + 992;
    hle_entry__9dBg_ctr_cFv(ctx, base);
}

/* 0x80045F30 (by use): calls dBg_ctr_c::calc */
static void dokan_45f30(GM_CTX) {
    R(3) = R(3) + 992;
    hle_calc__9dBg_ctr_cFv(ctx, base);
}

/* 0x80045F40 (by use): calls fn_8007FAD0; a 48-byte frame */
static void dokan_45f40(GM_CTX) {
    I2_FN(0x80045F40u);
    R(7) = GM_HA(FN_DOKAN_45D20);
    R(8) = GM_HA(FN_DOKAN_45D80);
    R(9) = GM_HA(FN_DOKAN_45DE0);
    LFS(0, R(4) + 4);
    R(0) = 0;
    NV_R(31, R(3));
    LFS(1, R(4) + 0);
    R(4) = R(31);
    LFS(2, R(5) + 4);
    R(6) = R(1) + 16;
    LFS(3, R(5) + 0);
    R(5) = R(1) + 24;
    STFS(R(1) + 24, 1);
    R(7) = FN_DOKAN_45D20;
    R(8) = FN_DOKAN_45D80;
    R(9) = FN_DOKAN_45DE0;
    STFS(R(1) + 28, 0);
    R(10) = 3;
    R(3) = R(3) + 992;
    STFS(R(1) + 16, 3);
    STFS(R(1) + 20, 2);
    gm_set_u32(R(1) + 8, R(0));
    gm_set_u32(R(1) + 12, R(0));
    BL(0x80045FB0u, hle_fn_8007FAD0);
    R(6) = GM_HA(FN_DOKAN_45E70);
    R(5) = GM_HA(FN_DOKAN_45E90);
    R(4) = GM_HA(FN_DOKAN_45EB0);
    R(3) = 0x380000u;
    R(6) = FN_DOKAN_45E70;
    R(5) = FN_DOKAN_45E90;
    R(4) = FN_DOKAN_45EB0;
    R(0) = R(3) + 1;
    gm_set_u32(R(31) + 1068, R(6));
    gm_set_u32(R(31) + 1072, R(5));
    gm_set_u32(R(31) + 1076, R(4));
    gm_set_u32(R(31) + 1200, R(0));
}

/* 0x80046000 daObjDokan_c::~daObjDokan_c (vtable slot 16 (dBaseActor_c's, NSMBW-Decomp's order)):
 * calls dBg_ctr_c::__dt, dActorState_c::__dt, _Z17FreeFromGameHeap1Pv; a 16-byte frame */
static void dokan_dtor_daObjDokan_c_46000(GM_CTX) {
    I2_FN(0x80046000u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 992;
        BL(0x80046030u, hle___dt__9dBg_ctr_cFv);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x80046044u, hle___dt__13dActorState_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80046054u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80046070 daObjDokan_c::~daObjDokan_c (vtable slot 16 (dBaseActor_c's, NSMBW-Decomp's order)):
 * calls dActorState_c::__dt, _Z17FreeFromGameHeap1Pv; a 16-byte frame */
static void dokan_dtor_daObjDokan_c_46070(GM_CTX) {
    I2_FN(0x80046070u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8004609Cu, hle___dt__13dActorState_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x800460ACu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void enb3_selftest(GM_CTX);
GM_HLE_INT (fn_800353E0, A(0), 4) { netnoko_stateBase_353e0(GM_PASS); }
GM_HLE_INT (fn_800356D0, A(0), 1524) { netnoko_create(GM_PASS); }
GM_HLE_INT (fn_80035800, A(0), 4) { netnoko_vf2A0(GM_PASS); }
GM_HLE_INT (fn_80035810, A(0), 4) { netnoko_vf2A4(GM_PASS); }
GM_HLE_INT (fn_80035820, A(0), 1476) { netnoko_35820(GM_PASS); }
GM_HLE_INT (fn_80035960, A(0), 4) { netnoko_draw(GM_PASS); }
GM_HLE_INT (fn_80035990, A(0), 4) { netnoko_deleteReady(GM_PASS); }
GM_HLE_INT (fn_800359A0, A(0), 4) { netnoko_doDelete(GM_PASS); }
GM_HLE_INT (fn_800359D0, A(0), 4) { netnoko_vf2A8(GM_PASS); }
GM_HLE_INT (fn_800359E0, A(0), 4) { netnoko_vf29C(GM_PASS); }
GM_HLE_INT (fn_80035B10, A(0), 4) { netnoko_35b10(GM_PASS); }
GM_HLE_INT (fn_80035BB0, A(0), 4) { netnoko_35bb0(GM_PASS); }
GM_HLE_INT (fn_80035C70, A(0), 4) { netnoko_PlDamageCheck(GM_PASS); }
GM_HLE_INT (fn_80035CA0, A(0), 4) { netnoko_setEatSpitOut(GM_PASS); }
GM_HLE_INT (fn_80035D60, A(0), 4) { netnoko_MameFumiJumpSet(GM_PASS); }
GM_HLE_INT (fn_80035DC0, A(0), 4) { netnoko_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_INT (fn_80035E80, A(0), 4) { netnoko_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_INT (fn_80035F10, A(0), 260) { netnoko_initializeState_DieFumi(GM_PASS); }
GM_HLE_INT (fn_80035F90, A(0), 4) { netnoko_finalizeState_DieFumi(GM_PASS); }
GM_HLE_INT (fn_80035FA0, A(0), 260) { netnoko_executeState_DieFumi(GM_PASS); }
GM_HLE_INT (fn_80036060, A(0), 260) { netnoko_initializeState_DieFall(GM_PASS); }
GM_HLE_INT (fn_80036110, A(0), 4) { netnoko_finalizeState_DieFall(GM_PASS); }
GM_HLE_INT (fn_80036120, A(0), 260) { netnoko_executeState_DieFall(GM_PASS); }
GM_HLE_INT (fn_80036270, A(0), 4) { netnoko_vf298(GM_PASS); }
GM_HLE_INT (fn_80036280, A(0), 4) { netnoko_isQuakeDamage(GM_PASS); }
GM_HLE_INT (fn_80036290, A(0), 4) { netnoko_dtor_daEnNetNoko_c(GM_PASS); }
GM_HLE_INT (fn_80036330, A(0), 4) { netnoko_dtor_daEnNetNoko_c_36330(GM_PASS); }
GM_HLE_INT (fn_80036390, A(0), 4) { netnoko_sinit(GM_PASS); }
GM_HLE_INT (fn_80036630, A(0), 4) { coinblk_stateBase_36630(GM_PASS); }
GM_HLE_INT (fn_80036640, A(0), 4) { coinblk_stateBase_36640(GM_PASS); }
GM_HLE_INT (fn_80036930, A(0), 1000) { coinblk_36930(GM_PASS); }
GM_HLE_INT (fn_800369D0, A(0), 4) { coinblk_369d0(GM_PASS); }
GM_HLE_INT (fn_80036A70, A(0), 4) { enb3_selftest(GM_PASS); coinblk_36a70(GM_PASS); }
GM_HLE_INT (fn_80036AB0, A(0), 1675) { coinblk_36ab0(GM_PASS); }
GM_HLE_INT (fn_80036C90, A(0), 1555) { coinblk_36c90(GM_PASS); }
GM_HLE_INT (fn_80036D40, A(0), 1768) { coinblk_36d40(GM_PASS); }
GM_HLE_INT (fn_80036E20, A(0), 1816) { coinblk_36e20(GM_PASS); }
GM_HLE_INT (fn_80037060, A(0), 1804) { coinblk_37060(GM_PASS); }
GM_HLE_INT (fn_80037110, A(0), 1828) { coinblk_37110(GM_PASS); }
GM_HLE_INT (fn_80037190, A(0), 1804) { coinblk_37190(GM_PASS); }
GM_HLE_INT (fn_80037220, A(0), 1804) { coinblk_37220(GM_PASS); }
GM_HLE_INT (fn_800372B0, A(0), 1804) { coinblk_372b0(GM_PASS); }
GM_HLE_INT (fn_80037340, A(0), 4) { coinblk_37340(GM_PASS); }
GM_HLE_INT (fn_80037350, A(0), 4) { coinblk_37350(GM_PASS); }
GM_HLE_INT (fn_80037360, A(0), 4) { coinblk_37360(GM_PASS); }
GM_HLE_INT (fn_800373E0, A(0), 4) { coinblk_373e0(GM_PASS); }
GM_HLE_INT (fn_800373F0, A(0), 4) { coinblk_373f0(GM_PASS); }
GM_HLE_INT (fn_80037400, A(0), 4) { coinblk_37400(GM_PASS); }
GM_HLE_INT (fn_80037480, A(0), 4) { coinblk_37480(GM_PASS); }
GM_HLE_INT (fn_80037490, A(0), 4) { coinblk_37490(GM_PASS); }
GM_HLE_INT (fn_800374A0, A(0), 4) { coinblk_374a0(GM_PASS); }
GM_HLE_INT (fn_80037520, A(0), 4) { coinblk_37520(GM_PASS); }
GM_HLE_INT (fn_80037530, A(0), 4) { coinblk_37530(GM_PASS); }
GM_HLE_INT (fn_80037540, A(0), 4) { coinblk_37540(GM_PASS); }
GM_HLE_INT (fn_800375C0, A(0), 4) { coinblk_375c0(GM_PASS); }
GM_HLE_INT (fn_800375D0, A(0), 4) { coinblk_375d0(GM_PASS); }
GM_HLE_INT (fn_800375E0, A(0), 4) { coinblk_375e0(GM_PASS); }
GM_HLE_INT (fn_80037660, A(0), 4) { coinblk_37660(GM_PASS); }
GM_HLE_INT (fn_80037680, A(0), 4) { coinblk_37680(GM_PASS); }
GM_HLE_INT (fn_80037690, A(0), 4) { coinblk_37690(GM_PASS); }
GM_HLE_INT (fn_800376E0, A(0), 4) { coinblk_376e0(GM_PASS); }
GM_HLE_INT (fn_800376F0, A(0), 4) { coinblk_376f0(GM_PASS); }
GM_HLE_INT (fn_80037700, A(0), 4) { coinblk_37700(GM_PASS); }
GM_HLE_INT (fn_80037750, A(0), 4) { coinblk_sinit(GM_PASS); }
GM_HLE_INT (fn_80037EA0, A(0), 4) { shell_stateBase_37ea0(GM_PASS); }
GM_HLE_INT (fn_80037EB0, A(0), 4) { shell_stateBase_37eb0(GM_PASS); }
GM_HLE_INT (fn_80037EC0, A(0), 4) { shell_stateBase_37ec0(GM_PASS); }
GM_HLE_INT (fn_80037ED0, A(0), 4) { shell_stateBase_37ed0(GM_PASS); }
GM_HLE_INT (fn_80037EE0, A(0), 4) { shell_stateBase_37ee0(GM_PASS); }
GM_HLE_INT (fn_80037EF0, A(0), 2004) { shell_ctor(GM_PASS); }
GM_HLE_INT (fn_80038040, A(0), 4) { shell_38040(GM_PASS); }
GM_HLE_INT (fn_80038080, A(0), 100) { shell_dtor_daEnShell_c(GM_PASS); }
GM_HLE_INT (fn_800381B0, A(0), 4) { shell_createShell(GM_PASS); }
GM_HLE_INT (fn_80038360, A(0), 180) { shell_calcShellMdl(GM_PASS); }
GM_HLE_INT (fn_80038660, A(0), 4) { shell_calcShellEffectPos(GM_PASS); }
GM_HLE_INT (fn_80038670, A(0), 1976) { shell_postExecute(GM_PASS); }
GM_HLE_INT (fn_800387D0, A(0), 4) { shell_drawShell(GM_PASS); }
GM_HLE_INT (fn_80038800, A(0), 4) { shell_EtcDamageCheck(GM_PASS); }
GM_HLE_INT (fn_80038830, A(0), 4) { shell_Normal_VsEnHitCheck(GM_PASS); }
GM_HLE_INT (fn_800389D0, A(0), 4) { shell_setEnemyTurn(GM_PASS); }
GM_HLE_INT (fn_800389E0, A(0), 4) { shell_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_INT (fn_80038FD0, A(0), 4) { shell_38fd0(GM_PASS); }
GM_HLE_INT (fn_80038FF0, A(0), 4) { shell_isFumiInvalid(GM_PASS); }
GM_HLE_INT (fn_80039000, A(0), 4) { shell_specialFumiProc(GM_PASS); }
GM_HLE_INT (fn_80039010, A(0), 4) { shell_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_INT (fn_800392B0, A(0), 4) { shell_specialFumiProc_Yoshi(GM_PASS); }
GM_HLE_INT (fn_800392C0, A(0), 4) { shell_checkComboClap(GM_PASS); }
GM_HLE_INT (fn_800392F0, A(0), 4) { shell_FumiJumpSet(GM_PASS); }
GM_HLE_INT (fn_800393A0, A(0), 4) { shell_hitCallback_Shell(GM_PASS); }
GM_HLE_INT (fn_80039590, A(0), 4) { shell_FumiScoreSet(GM_PASS); }
GM_HLE_INT (fn_80039610, A(0), 1948) { shell_setCarryFall(GM_PASS); }
GM_HLE_INT (fn_80039680, A(0), 4) { shell_setDamage(GM_PASS); }
GM_HLE_INT (fn_80039690, A(0), 4) { shell_setPlayerDamage(GM_PASS); }
GM_HLE_INT (fn_800396A0, A(0), 910) { shell_setKickSlide(GM_PASS); }
GM_HLE_INT (fn_80039790, A(0), 4) { shell_kickEffect(GM_PASS); }
GM_HLE_INT (fn_800397B0, A(0), 4) { shell_isSlideTowards(GM_PASS); }
GM_HLE_INT (fn_80039880, A(0), 2008) { shell_checkMugenCombo(GM_PASS); }
GM_HLE_INT (fn_80039B40, A(0), 4) { shell_hitCallback_Spin(GM_PASS); }
GM_HLE_INT (fn_80039BF0, A(0), 1075) { shell_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_80039D70, A(0), 4) { shell_hitCallback_YoshiHipAttk(GM_PASS); }
GM_HLE_INT (fn_80039E50, A(0), 4) { shell_cullCheck(GM_PASS); }
GM_HLE_INT (fn_80039EF0, A(0), 4) { shell_cullCheck_Shell(GM_PASS); }
GM_HLE_INT (fn_8003A010, A(0), 4) { shell_ActorDrawCullCheck(GM_PASS); }
GM_HLE_INT (fn_8003A0C0, A(0), 1989) { shell_block_hit_init(GM_PASS); }
GM_HLE_INT (fn_8003A210, A(0), 4) { shell_isBlockHitDeath(GM_PASS); }
GM_HLE_INT (fn_8003A220, A(0), 4) { shell_3a220(GM_PASS); }
GM_HLE_INT (fn_8003A240, A(0), 340) { shell_setSlideThrowSpeed(GM_PASS); }
GM_HLE_INT (fn_8003A360, A(0), 236) { shell_setSlideKickSpeed(GM_PASS); }
GM_HLE_INT (fn_8003A3A0, A(0), 260) { shell_slideSpin(GM_PASS); }
GM_HLE_INT (fn_8003A410, A(0), 4) { shell_kickSE(GM_PASS); }
GM_HLE_INT (fn_8003A490, A(0), 1075) { shell_setDeathInfo_CarryBgIn(GM_PASS); }
GM_HLE_INT (fn_8003A570, A(0), 910) { shell_setEatTongue(GM_PASS); }
GM_HLE_INT (fn_8003A5D0, A(0), 910) { shell_setEatSpitOut(GM_PASS); }
GM_HLE_INT (fn_8003A7B0, A(0), 4) { shell_hitCallback_Ice(GM_PASS); }
GM_HLE_INT (fn_8003A8C0, A(0), 910) { shell_returnState_Ice(GM_PASS); }
GM_HLE_INT (fn_8003A900, A(0), 372) { shell_adjustCarryCc(GM_PASS); }
GM_HLE_INT (fn_8003AA60, A(0), 1988) { shell_checkSleep(GM_PASS); }
GM_HLE_INT (fn_8003AB80, A(0), 1996) { shell_setSpinLiftUpActor(GM_PASS); }
GM_HLE_INT (fn_8003AC00, A(0), 4) { shell_hasamiCheck(GM_PASS); }
GM_HLE_INT (fn_8003ACD0, A(0), 1075) { shell_setDeathInfo_Hasami(GM_PASS); }
GM_HLE_INT (fn_8003AE40, A(0), 1986) { shell_initializeState_Sleep(GM_PASS); }
GM_HLE_INT (fn_8003AEB0, A(0), 384) { shell_finalizeState_Sleep(GM_PASS); }
GM_HLE_INT (fn_8003AEE0, A(0), 258) { shell_executeState_Sleep(GM_PASS); }
GM_HLE_INT (fn_8003B020, A(0), 1988) { shell_initializeState_Carry(GM_PASS); }
GM_HLE_INT (fn_8003B140, A(0), 1988) { shell_finalizeState_Carry(GM_PASS); }
GM_HLE_INT (fn_8003B200, A(0), 841) { shell_executeState_Carry(GM_PASS); }
GM_HLE_INT (fn_8003B3E0, A(0), 2004) { shell_initializeState_Slide(GM_PASS); }
GM_HLE_INT (fn_8003B6F0, A(0), 2000) { shell_finalizeState_Slide(GM_PASS); }
GM_HLE_INT (fn_8003B830, A(0), 2004) { shell_executeState_Slide(GM_PASS); }
GM_HLE_INT (fn_8003BB30, A(0), 4) { shell_slideEffect(GM_PASS); }
GM_HLE_INT (fn_8003BB40, A(0), 1989) { shell_initializeState_Wakeup(GM_PASS); }
GM_HLE_INT (fn_8003BBA0, A(0), 4) { shell_finalizeState_Wakeup(GM_PASS); }
GM_HLE_INT (fn_8003BBB0, A(0), 240) { shell_executeState_Wakeup(GM_PASS); }
GM_HLE_INT (fn_8003BC30, A(0), 841) { shell_initializeState_WakeupTurn(GM_PASS); }
GM_HLE_INT (fn_8003BC70, A(0), 4) { shell_finalizeState_WakeupTurn(GM_PASS); }
GM_HLE_INT (fn_8003BC80, A(0), 240) { shell_executeState_WakeupTurn(GM_PASS); }
GM_HLE_INT (fn_8003BD10, A(0), 4) { shell_turnProc(GM_PASS); }
GM_HLE_INT (fn_8003BD20, A(0), 4) { shell_setAfterSleepState(GM_PASS); }
GM_HLE_INT (fn_8003BD30, A(0), 244) { shell_initializeState_WakeupReverse(GM_PASS); }
GM_HLE_INT (fn_8003BD50, A(0), 4) { shell_finalizeState_WakeupReverse(GM_PASS); }
GM_HLE_INT (fn_8003BD60, A(0), 258) { shell_executeState_WakeupReverse(GM_PASS); }
GM_HLE_INT (fn_8003BE00, A(0), 1920) { shell_initializeState_DieFall(GM_PASS); }
GM_HLE_INT (fn_8003BE60, A(0), 4) { shell_isDieShell(GM_PASS); }
GM_HLE_INT (fn_8003BE70, A(0), 4) { shell_finalizeState_DieFall(GM_PASS); }
GM_HLE_INT (fn_8003BE80, A(0), 260) { shell_executeState_DieFall(GM_PASS); }
GM_HLE_INT (fn_8003BF80, A(0), 4) { shell_YoshiFumiScoreSet(GM_PASS); }
GM_HLE_INT (fn_8003BF90, A(0), 4) { shell_isSpinLiftUpEnable(GM_PASS); }
GM_HLE_INT (fn_8003BFF0, A(0), 4) { shell_boyonBegin(GM_PASS); }
GM_HLE_INT (fn_8003C000, A(0), 4) { shell_3c000(GM_PASS); }
GM_HLE_INT (fn_8003C010, A(0), 4) { shell_dtor_3c010(GM_PASS); }
GM_HLE_INT (fn_8003C050, A(0), 4) { shell_sinit(GM_PASS); }
GM_HLE_INT (fn_8003C6F0, A(0), 4) { shell_stateBase_3c6f0(GM_PASS); }
GM_HLE_INT (fn_8003C700, A(0), 4) { shell_stateBase_3c700(GM_PASS); }
GM_HLE_INT (fn_8003C9F0, A(0), 4) { sbpile_stateBase_3c9f0(GM_PASS); }
GM_HLE_INT (fn_8003CA00, A(0), 4) { sbpile_stateBase_3ca00(GM_PASS); }
GM_HLE_INT (fn_8003CA10, A(0), 4) { sbpile_stateBase_3ca10(GM_PASS); }
GM_HLE_INT (fn_8003CA20, A(0), 4) { sbpile_stateBase_3ca20(GM_PASS); }
GM_HLE_INT (fn_8003CA30, A(0), 1696) { sbpile_create(GM_PASS); }
GM_HLE_INT (fn_8003CB00, A(0), 4) { sbpile_vf2C4(GM_PASS); }
GM_HLE_INT (fn_8003CB10, A(0), 1464) { sbpile_vf2BC(GM_PASS); }
GM_HLE_INT (fn_8003CCC0, A(0), 1688) { sbpile_execute(GM_PASS); }
GM_HLE_INT (fn_8003CD40, A(0), 4) { sbpile_vf2E0(GM_PASS); }
GM_HLE_INT (fn_8003CD50, A(0), 4) { sbpile_vf2CC(GM_PASS); }
GM_HLE_INT (fn_8003CD60, A(0), 4) { sbpile_draw(GM_PASS); }
GM_HLE_INT (fn_8003CD90, A(0), 4) { sbpile_deleteReady(GM_PASS); }
GM_HLE_INT (fn_8003CDA0, A(0), 4) { sbpile_doDelete(GM_PASS); }
GM_HLE_INT (fn_8003CDD0, A(0), 4) { sbpile_postExecute(GM_PASS); }
GM_HLE_INT (fn_8003CE20, A(0), 4) { sbpile_3ce20(GM_PASS); }
GM_HLE_INT (fn_8003CF10, A(0), 4) { sbpile_vf2C0(GM_PASS); }
GM_HLE_INT (fn_8003CF20, A(0), 12) { sbpile_vf2D0(GM_PASS); }
GM_HLE_INT (fn_8003CF40, A(0), 260) { sbpile_3cf40(GM_PASS); }
GM_HLE_INT (fn_8003CFF0, A(0), 4) { sbpile_vf2C8(GM_PASS); }
GM_HLE_INT (fn_8003D000, A(0), 4) { sbpile_vf2E4(GM_PASS); }
GM_HLE_INT (fn_8003D010, A(0), 4) { sbpile_vf2B4(GM_PASS); }
GM_HLE_INT (fn_8003D030, A(0), 4) { sbpile_vf2B8(GM_PASS); }
GM_HLE_INT (fn_8003D050, A(0), 4) { sbpile_PlDamageCheck(GM_PASS); }
GM_HLE_INT (fn_8003D060, A(0), 4) { sbpile_EtcDamageCheck(GM_PASS); }
GM_HLE_INT (fn_8003D110, A(0), 4) { sbpile_hitCallback_Fire(GM_PASS); }
GM_HLE_INT (fn_8003D140, A(0), 4) { sbpile_hitCallback_Ice(GM_PASS); }
GM_HLE_INT (fn_8003D170, A(0), 4) { sbpile_vf2D4(GM_PASS); }
GM_HLE_INT (fn_8003D190, A(0), 4) { sbpile_vf2D8(GM_PASS); }
GM_HLE_INT (fn_8003D200, A(0), 4) { sbpile_vf2E8(GM_PASS); }
GM_HLE_INT (fn_8003D250, A(0), 4) { sbpile_initializeState_GoWait(GM_PASS); }
GM_HLE_INT (fn_8003D270, A(0), 4) { sbpile_vf2DC(GM_PASS); }
GM_HLE_INT (fn_8003D280, A(0), 4) { sbpile_finalizeState_GoWait(GM_PASS); }
GM_HLE_INT (fn_8003D290, A(0), 4) { sbpile_executeState_GoWait(GM_PASS); }
GM_HLE_INT (fn_8003D2C0, A(0), 4) { sbpile_initializeState_GoMove(GM_PASS); }
GM_HLE_INT (fn_8003D2D0, A(0), 4) { sbpile_finalizeState_GoMove(GM_PASS); }
GM_HLE_INT (fn_8003D2E0, A(0), 4) { sbpile_executeState_GoMove(GM_PASS); }
GM_HLE_INT (fn_8003D2F0, A(0), 4) { sbpile_initializeState_RetWait(GM_PASS); }
GM_HLE_INT (fn_8003D370, A(0), 4) { sbpile_finalizeState_RetWait(GM_PASS); }
GM_HLE_INT (fn_8003D380, A(0), 4) { sbpile_executeState_RetWait(GM_PASS); }
GM_HLE_INT (fn_8003D3B0, A(0), 4) { sbpile_initializeState_RetMove(GM_PASS); }
GM_HLE_INT (fn_8003D3C0, A(0), 4) { sbpile_finalizeState_RetMove(GM_PASS); }
GM_HLE_INT (fn_8003D3D0, A(0), 4) { sbpile_executeState_RetMove(GM_PASS); }
GM_HLE_INT (fn_8003D3E0, A(0), 4) { sbpile_vf2B0(GM_PASS); }
GM_HLE_INT (fn_8003D3F0, A(0), 4) { sbpile_YoshiDamageCheck(GM_PASS); }
GM_HLE_INT (fn_8003D400, A(0), 4) { sbpile_EnDamageCheck(GM_PASS); }
GM_HLE_INT (fn_8003D410, A(0), 4) { sbpile_dtor_daEnSuperBigPile_c(GM_PASS); }
GM_HLE_INT (fn_8003D4B0, A(0), 4) { sbpile_sinit(GM_PASS); }
GM_HLE_INT (fn_8003DBD0, A(0), 2198) { togezo_create(GM_PASS); }
GM_HLE_INT (fn_8003DCC0, A(0), 4) { togezo_initialize(GM_PASS); }
GM_HLE_INT (fn_8003DCD0, A(0), 2168) { togezo_createModel(GM_PASS); }
GM_HLE_INT (fn_8003DE00, A(0), 4) { togezo_execute(GM_PASS); }
GM_HLE_INT (fn_8003DEF0, A(0), 4) { togezo_isCullCheckOk(GM_PASS); }
GM_HLE_INT (fn_8003DF00, A(0), 4) { togezo_draw(GM_PASS); }
GM_HLE_INT (fn_8003DF50, A(0), 4) { togezo_calcMdl(GM_PASS); }
GM_HLE_INT (fn_8003DFC0, A(0), 4) { togezo_calcCatchPos(GM_PASS); }
GM_HLE_INT (fn_8003DFD0, A(0), 4) { togezo_calcPaipoMdl(GM_PASS); }
GM_HLE_INT (fn_8003E0D0, A(0), 4) { togezo_calcTogezoMdl(GM_PASS); }
GM_HLE_INT (fn_8003E210, A(0), 4) { togezo_drawTogezo(GM_PASS); }
GM_HLE_INT (fn_8003E220, A(0), 4) { togezo_drawPaipo(GM_PASS); }
GM_HLE_INT (fn_8003E230, A(0), 4) { togezo_deleteReady(GM_PASS); }
GM_HLE_INT (fn_8003E240, A(0), 4) { togezo_doDelete(GM_PASS); }
GM_HLE_INT (fn_8003E2C0, A(0), 236) { togezo_setAfterSleepState(GM_PASS); }
GM_HLE_INT (fn_8003E2F0, A(0), 4) { togezo_specialFumiProc(GM_PASS); }
GM_HLE_INT (fn_8003E340, A(0), 4) { togezo_specialFumiProc_Yoshi(GM_PASS); }
GM_HLE_INT (fn_8003E350, A(0), 4) { togezo_checkRyusa(GM_PASS); }
GM_HLE_INT (fn_8003E3E0, A(0), 4) { togezo_ryusaEffect(GM_PASS); }
GM_HLE_INT (fn_8003E460, A(0), 841) { togezo_setPlayerDamage(GM_PASS); }
GM_HLE_INT (fn_8003E530, A(0), 260) { togezo_turnProc(GM_PASS); }
GM_HLE_INT (fn_8003E5C0, A(0), 1989) { togezo_setEatSpitOut(GM_PASS); }
GM_HLE_INT (fn_8003E6E0, A(0), 4, 0x80429C70u, 4) { togezo_createIceActor(GM_PASS); }
GM_HLE_INT (fn_8003E850, A(0), 2190) { togezo_pipoRolling(GM_PASS); }
GM_HLE_INT (fn_8003E900, A(0), 841) { togezo_pipoWallBound(GM_PASS); }
GM_HLE_INT (fn_8003E940, A(0), 1989) { togezo_block_hit_init(GM_PASS); }
GM_HLE_INT (fn_8003EB00, A(0), 4) { togezo_isBlockHitDeath(GM_PASS); }
GM_HLE_INT (fn_8003EB30, A(0), 4) { togezo_isDieShell(GM_PASS); }
GM_HLE_INT (fn_8003EB50, A(0), 4) { togezo_landonEffect(GM_PASS); }
GM_HLE_INT (fn_8003EC40, A(0), 260) { togezo_initializeState_DieFall(GM_PASS); }
GM_HLE_INT (fn_8003EC80, A(0), 4) { togezo_finalizeState_DieFall(GM_PASS); }
GM_HLE_INT (fn_8003EC90, A(0), 260) { togezo_executeState_DieFall(GM_PASS); }
GM_HLE_INT (fn_8003ED70, A(0), 2204) { togezo_initializeState_Pipo(GM_PASS); }
GM_HLE_INT (fn_8003EDB0, A(0), 288) { togezo_finalizeState_Pipo(GM_PASS); }
GM_HLE_INT (fn_8003EDD0, A(0), 2204) { togezo_executeState_Pipo(GM_PASS); }
GM_HLE_INT (fn_8003F010, A(0), 2204) { togezo_initializeState_Walk(GM_PASS); }
GM_HLE_INT (fn_8003F170, A(0), 4) { togezo_finalizeState_Walk(GM_PASS); }
GM_HLE_INT (fn_8003F180, A(0), 2204) { togezo_executeState_Walk(GM_PASS); }
GM_HLE_INT (fn_8003F360, A(0), 841) { togezo_initializeState_Turn(GM_PASS); }
GM_HLE_INT (fn_8003F420, A(0), 4) { togezo_finalizeState_Turn(GM_PASS); }
GM_HLE_INT (fn_8003F430, A(0), 280) { togezo_executeState_Turn(GM_PASS); }
GM_HLE_INT (fn_8003F530, A(0), 2184) { togezo_initializeState_Change_Pipo(GM_PASS); }
GM_HLE_INT (fn_8003F550, A(0), 1920) { togezo_finalizeState_Change_Pipo(GM_PASS); }
GM_HLE_INT (fn_8003F5E0, A(0), 2184) { togezo_executeState_Change_Pipo(GM_PASS); }
GM_HLE_INT (fn_8003F6B0, A(0), 4) { togezo_initializeState_Change_Togezo(GM_PASS); }
GM_HLE_INT (fn_8003F7B0, A(0), 288) { togezo_finalizeState_Change_Togezo(GM_PASS); }
GM_HLE_INT (fn_8003F7D0, A(0), 2184) { togezo_executeState_Change_Togezo(GM_PASS); }
GM_HLE_INT (fn_8003F8B0, A(0), 1920) { togezo_initializeState_Wakeup(GM_PASS); }
GM_HLE_INT (fn_8003F8C0, A(0), 4) { togezo_finalizeState_Wakeup(GM_PASS); }
GM_HLE_INT (fn_8003F8D0, A(0), 4) { togezo_executeState_Wakeup(GM_PASS); }
GM_HLE_INT (fn_8003F920, A(0), 4) { togezo_initializeState_WakeupTurn(GM_PASS); }
GM_HLE_INT (fn_8003F990, A(0), 4) { togezo_finalizeState_WakeupTurn(GM_PASS); }
GM_HLE_INT (fn_8003F9A0, A(0), 4) { togezo_executeState_WakeupTurn(GM_PASS); }
GM_HLE_INT (fn_8003F9F0, A(0), 1920) { togezo_initializeState_WakeupReverse(GM_PASS); }
GM_HLE_INT (fn_8003FB00, A(0), 4) { togezo_finalizeState_WakeupReverse(GM_PASS); }
GM_HLE_INT (fn_8003FB10, A(0), 1989) { togezo_executeState_WakeupReverse(GM_PASS); }
GM_HLE_INT (fn_8003FC90, A(0), 4) { togezo_setEnemyTurn(GM_PASS); }
GM_HLE_INT (fn_8003FD10, A(0), 4) { togezo_isFumiInvalid(GM_PASS); }
GM_HLE_INT (fn_8003FD20, A(0), 4) { togezo_finalUpdate(GM_PASS); }
GM_HLE_INT (fn_8003FD30, A(0), 4) { togezo_hitCallback_Slip(GM_PASS); }
GM_HLE_INT (fn_8003FD40, A(0), 4) { togezo_dtor_daEnTogezoBase_c(GM_PASS); }
GM_HLE_INT (fn_8003FE10, A(0), 4) { togezo_sinit(GM_PASS); }
GM_HLE_INT (fn_80040600, A(0), 4) { togezo_stateBase_40600(GM_PASS); }
GM_HLE_INT (fn_80040610, A(0), 4) { togezo_stateBase_40610(GM_PASS); }
GM_HLE_INT (fn_80040620, A(0), 4) { togezo_stateBase_40620(GM_PASS); }
GM_HLE_INT (fn_80040630, A(0), 4) { togezo_stateBase_40630(GM_PASS); }
GM_HLE_INT (fn_80041C00, A(0), 1372) { liftdown_create(GM_PASS); }
GM_HLE_INT (fn_80041D40, A(0), 948) { liftdown_41d40(GM_PASS); }
GM_HLE_INT (fn_80041EC0, A(0), 4) { liftdown_execute(GM_PASS); }
GM_HLE_INT (fn_80041F00, A(0), 4) { liftdown_draw(GM_PASS); }
GM_HLE_INT (fn_800422A0, A(0), 4) { liftdown_deleteReady(GM_PASS); }
GM_HLE_INT (fn_800422B0, A(0), 4) { liftdown_doDelete(GM_PASS); }
GM_HLE_INT (fn_80042350, A(0), 1360) { liftdown_42350(GM_PASS); }
GM_HLE_INT (fn_800423C0, A(0), 4) { liftdown_423c0(GM_PASS); }
GM_HLE_INT (fn_800423D0, A(0), 4) { liftdown_423d0(GM_PASS); }
GM_HLE_INT (fn_800423E0, A(0), 4) { liftdown_dtor_daLiftDownOnBase_c(GM_PASS); }
GM_HLE_INT (fn_80042480, A(0), 4) { liftdown_42480(GM_PASS); }
GM_HLE_INT (fn_80042500, A(0), 4) { liftdown_42500(GM_PASS); }
GM_HLE_INT (fn_80042550, A(0), 4) { liftdown_42550(GM_PASS); }
GM_HLE_INT (fn_800425D0, A(0), 4) { liftdown_425d0(GM_PASS); }
GM_HLE_INT (fn_800425F0, A(0), 4) { liftdown_425f0(GM_PASS); }
GM_HLE_INT (fn_80042610, A(0), 4) { liftdown_42610(GM_PASS); }
GM_HLE_INT (fn_80042650, A(0), 1008) { liftdown_42650(GM_PASS); }
GM_HLE_INT (fn_80042700, A(0), 1249) { liftdown_create_42700(GM_PASS); }
GM_HLE_INT (fn_80042870, A(0), 4) { liftdown_execute_42870(GM_PASS); }
GM_HLE_INT (fn_800428C0, A(0), 4) { liftdown_draw_428c0(GM_PASS); }
GM_HLE_INT (fn_80042970, A(0), 4) { liftdown_doDelete_42970(GM_PASS); }
GM_HLE_INT (fn_800429C0, A(0), 4) { liftdown_initializeState_Wait(GM_PASS); }
GM_HLE_INT (fn_800429D0, A(0), 4) { liftdown_executeState_Wait(GM_PASS); }
GM_HLE_INT (fn_800429E0, A(0), 4) { liftdown_finalizeState_Wait(GM_PASS); }
GM_HLE_INT (fn_800429F0, A(0), 4) { liftdown_dtor_daLiftDownOnBase_c_429f0(GM_PASS); }
GM_HLE_INT (fn_80042A70, A(0), 4) { liftdown_42a70(GM_PASS); }
GM_HLE_INT (fn_80042AA0, A(0), 4) { liftdown_42aa0(GM_PASS); }
GM_HLE_INT (fn_80042AB0, A(0), 4) { liftdown_42ab0(GM_PASS); }
GM_HLE_INT (fn_80042AC0, A(0), 4) { liftdown_42ac0(GM_PASS); }
GM_HLE_INT (fn_80042AD0, A(0), 4) { liftdown_42ad0(GM_PASS); }
GM_HLE_INT (fn_80042AE0, A(0), 4) { liftdown_stateBase_42ae0(GM_PASS); }
GM_HLE_INT (fn_80042AF0, A(0), 4) { liftdown_stateBase_42af0(GM_PASS); }
GM_HLE_INT (fn_80042B00, A(0), 4) { liftdown_stateBase_42b00(GM_PASS); }
GM_HLE_INT (fn_80042B10, A(0), 4) { liftdown_stateBase_42b10(GM_PASS); }
GM_HLE_INT (fn_80042B20, A(0), 4) { liftdown_stateBase_42b20(GM_PASS); }
GM_HLE_INT (fn_80042B30, A(0), 4) { liftdown_stateBase_42b30(GM_PASS); }
GM_HLE_INT (fn_80042B40, A(0), 986) { liftdown_create_42b40(GM_PASS); }
GM_HLE_INT (fn_80042C70, A(0), 4) { liftdown_initializeState_Wait_42c70(GM_PASS); }
GM_HLE_INT (fn_80042C80, A(0), 4) { liftdown_finalizeState_Wait_42c80(GM_PASS); }
GM_HLE_INT (fn_80042C90, A(0), 4) { liftdown_executeState_Wait_42c90(GM_PASS); }
GM_HLE_INT (fn_80042CC0, A(0), 4) { liftdown_initializeState_Go(GM_PASS); }
GM_HLE_INT (fn_80042CD0, A(0), 4) { liftdown_finalizeState_Go(GM_PASS); }
GM_HLE_INT (fn_80042CE0, A(0), 4) { liftdown_executeState_Go(GM_PASS); }
GM_HLE_INT (fn_80042D40, A(0), 4) { liftdown_initializeState_Return(GM_PASS); }
GM_HLE_INT (fn_80042D50, A(0), 4) { liftdown_finalizeState_Return(GM_PASS); }
GM_HLE_INT (fn_80042D60, A(0), 4) { liftdown_executeState_Return(GM_PASS); }
GM_HLE_INT (fn_80042E10, A(0), 4) { liftdown_initializeState_WaitMoveForever(GM_PASS); }
GM_HLE_INT (fn_80042E20, A(0), 4) { liftdown_finalizeState_WaitMoveForever(GM_PASS); }
GM_HLE_INT (fn_80042E30, A(0), 4) { liftdown_executeState_WaitMoveForever(GM_PASS); }
GM_HLE_INT (fn_80042E60, A(0), 4) { liftdown_initializeState_MoveForever(GM_PASS); }
GM_HLE_INT (fn_80042E70, A(0), 4) { liftdown_finalizeState_MoveForever(GM_PASS); }
GM_HLE_INT (fn_80042E80, A(0), 4) { liftdown_executeState_MoveForever(GM_PASS); }
GM_HLE_INT (fn_80042E90, A(0), 4) { liftdown_initializeState_StillForever(GM_PASS); }
GM_HLE_INT (fn_80042EA0, A(0), 4) { liftdown_finalizeState_StillForever(GM_PASS); }
GM_HLE_INT (fn_80042EB0, A(0), 4) { liftdown_executeState_StillForever(GM_PASS); }
GM_HLE_INT (fn_80042EC0, A(0), 4) { liftdown_dtor_daLiftDownOnBase_c_42ec0(GM_PASS); }
GM_HLE_INT (fn_80042F20, A(0), 4) { liftdown_sinit(GM_PASS); }
GM_HLE_INT (fn_80044940, A(0), 4) { netenemy_stateBase_44940(GM_PASS); }
GM_HLE_INT (fn_80044950, A(0), 4) { netenemy_stateBase_44950(GM_PASS); }
GM_HLE_INT (fn_80044960, A(0), 4) { netenemy_execute(GM_PASS); }
GM_HLE_INT (fn_80044AB0, A(0), 4) { netenemy_vf29C(GM_PASS); }
GM_HLE_INT (fn_80044AC0, A(0), 4) { netenemy_44ac0(GM_PASS); }
GM_HLE_INT (fn_80044AD0, A(0), 4) { netenemy_initializeState_NetWait(GM_PASS); }
GM_HLE_INT (fn_80044AE0, A(0), 4) { netenemy_finalizeState_NetWait(GM_PASS); }
GM_HLE_INT (fn_80044AF0, A(0), 4) { netenemy_executeState_NetWait(GM_PASS); }
GM_HLE_INT (fn_80044B70, A(0), 4) { netenemy_vf298(GM_PASS); }
GM_HLE_INT (fn_80044B80, A(0), 392) { netenemy_initializeState_NetMove(GM_PASS); }
GM_HLE_INT (fn_80044B90, A(0), 914) { netenemy_finalizeState_NetMove(GM_PASS); }
GM_HLE_INT (fn_80044BF0, A(0), 4) { netenemy_executeState_NetMove(GM_PASS); }
GM_HLE_INT (fn_80044C70, A(0), 4) { netenemy_sinit(GM_PASS); }
GM_HLE_INT (fn_800451F0, A(0), 987) { dokan_451f0(GM_PASS); }
GM_HLE_INT (fn_80045270, A(0), 4) { dokan_45270(GM_PASS); }
GM_HLE_INT (fn_800452E0, A(0), 4) { dokan_452e0(GM_PASS); }
GM_HLE_INT (fn_80045380, A(0), 4) { dokan_45380(GM_PASS); }
GM_HLE_INT (fn_800453B0, A(0), 4) { dokan_453b0(GM_PASS); }
GM_HLE_INT (fn_800453E0, A(0), 4) { dokan_453e0(GM_PASS); }
GM_HLE_INT (fn_80045450, A(0), 987) { dokan_execute(GM_PASS); }
GM_HLE_INT (fn_80045490, A(0), 4) { dokan_doDelete(GM_PASS); }
GM_HLE_INT (fn_800454C0, A(0), 28) { dokan_454c0(GM_PASS); }
GM_HLE_INT (fn_800454F0, A(0), 1076) { dokan_454f0(GM_PASS); }
GM_HLE_INT (fn_80045520, A(0), 4) { dokan_dtor_daObjDokan_c(GM_PASS); }
GM_HLE_INT (fn_80045590, A(0), 4) { dokan_45590(GM_PASS); }
GM_HLE_INT (fn_80045600, A(0), 4) { dokan_45600(GM_PASS); }
GM_HLE_INT (fn_80045650, A(0), 4) { dokan_dtor_daObjDokan_c_45650(GM_PASS); }
GM_HLE_INT (fn_80045710, A(0), 948) { dokan_45710(GM_PASS); }
GM_HLE_INT (fn_800459F0, A(0), 228) { dokan_459f0(GM_PASS); }
GM_HLE_INT (fn_80045A10, A(0), 1484) { dokan_45a10(GM_PASS); }
GM_HLE_INT (fn_80045B10, A(0), 4) { dokan_execute_45b10(GM_PASS); }
GM_HLE_INT (fn_80045B50, A(0), 4, 0x80429C80u, 4) { dokan_draw(GM_PASS); }
GM_HLE_INT (fn_80045CD0, A(0), 4) { dokan_doDelete_45cd0(GM_PASS); }
GM_HLE_INT (fn_80045D00, A(0), 1484) { dokan_45d00(GM_PASS); }
GM_HLE_INT (fn_80045D20, A(0), 4) { dokan_45d20(GM_PASS); }
GM_HLE_INT (fn_80045D80, A(0), 4) { dokan_45d80(GM_PASS); }
GM_HLE_INT (fn_80045DE0, A(0), 4) { dokan_45de0(GM_PASS); }
GM_HLE_INT (fn_80045E70, A(0), 4) { dokan_45e70(GM_PASS); }
GM_HLE_INT (fn_80045E90, A(0), 4) { dokan_45e90(GM_PASS); }
GM_HLE_INT (fn_80045EB0, A(0), 4) { dokan_45eb0(GM_PASS); }
GM_HLE_INT (fn_80045EF0, A(0), 4) { dokan_doDelete_45ef0(GM_PASS); }
GM_HLE_INT (fn_80045F20, A(0), 4) { dokan_45f20(GM_PASS); }
GM_HLE_INT (fn_80045F30, A(0), 4) { dokan_45f30(GM_PASS); }
GM_HLE_INT (fn_80045F40, A(0), 1204) { dokan_45f40(GM_PASS); }
GM_HLE_INT (fn_80046000, A(0), 4) { dokan_dtor_daObjDokan_c_46000(GM_PASS); }
GM_HLE_INT (fn_80046070, A(0), 4) { dokan_dtor_daObjDokan_c_46070(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=enbase3)
   The leaves that work on their arguments alone (no calls, no loops, no fixed addresses stored, no
   float arguments) over a scratch object whose words are small numbers or pointers into the scratch
   (the low 128 KB, where a small number used as a pointer lands, compared and put back too); run once,
   from fn_80036A70. */
#define ENB3_SCRATCH          0x80380000u
#define ENB3_SCRATCH_LEN      0x2000
#define ENB3_S_PTR            (ENB3_SCRATCH + 0x1000)   /* (the object: its fields to +0x1000 in the scratch) */
#define ENB3_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define ENB3_LOWMEM           0x80000000u /* (a small number taken as a pointer lands here: compared too, and put back) */
#define ENB3_LOWMEM_LEN       0x20000
static const gm_test_t enb3_tests[] = {
    GM_TEST(fn_800353E0, 0, "!"), GM_TEST(fn_80035800, 0, "!"), GM_TEST(fn_80035810, 0, "!"),
    GM_TEST(fn_80035990, 0, "!"), GM_TEST(fn_800359D0, 0, "!"), GM_TEST(fn_80035F90, 0, "!"),
    GM_TEST(fn_80036110, 0, "!"), GM_TEST(fn_80036280, 0, "!"), GM_TEST(fn_80036630, 0, "!"),
    GM_TEST(fn_80036640, 0, "!"), GM_TEST(fn_80037340, 0, "!"), GM_TEST(fn_80037350, 0, "!"),
    GM_TEST(fn_800373E0, 0, "!"), GM_TEST(fn_800373F0, 0, "!"), GM_TEST(fn_80037480, 0, "!"),
    GM_TEST(fn_80037490, 0, "!"), GM_TEST(fn_80037520, 0, "!"), GM_TEST(fn_80037530, 0, "!"),
    GM_TEST(fn_800375C0, 0, "!"), GM_TEST(fn_800375D0, 0, "!"), GM_TEST(fn_80037680, 0, "!"),
    GM_TEST(fn_800376F0, 0, "!"), GM_TEST(fn_80037EA0, 0, "!"), GM_TEST(fn_80037EB0, 0, "!"),
    GM_TEST(fn_80037EC0, 0, "!"), GM_TEST(fn_80037ED0, 0, "!"), GM_TEST(fn_80037EE0, 0, "!"),
    GM_TEST(fn_80038660, 0, "!"), GM_TEST(fn_800389D0, 0, "!"), GM_TEST(fn_80038FD0, 0, ""),
    GM_TEST(fn_80038FF0, 0, "!"), GM_TEST(fn_80039000, 0, "!"), GM_TEST(fn_80039690, 0, "!"),
    GM_TEST(fn_8003A210, 0, "!"), GM_TEST(fn_8003A360, 0, "i"), GM_TEST(fn_8003A3A0, 0, ""),
    GM_TEST(fn_8003AEB0, 0, ""), GM_TEST(fn_8003BB30, 0, "!"), GM_TEST(fn_8003BBA0, 0, "!"),
    GM_TEST(fn_8003BC70, 0, "!"), GM_TEST(fn_8003BD10, 0, "!"), GM_TEST(fn_8003BD20, 0, "!"),
    GM_TEST(fn_8003BD30, 0, "!i"), GM_TEST(fn_8003BD50, 0, "!"), GM_TEST(fn_8003BE60, 0, "!"),
    GM_TEST(fn_8003BFF0, 0, "!"), GM_TEST(fn_8003C000, 0, "!ii"), GM_TEST(fn_8003C6F0, 0, "!"),
    GM_TEST(fn_8003C700, 0, "!"), GM_TEST(fn_8003C9F0, 0, "!"), GM_TEST(fn_8003CA00, 0, "!"),
    GM_TEST(fn_8003CA10, 0, "!"), GM_TEST(fn_8003CA20, 0, "!"), GM_TEST(fn_8003CB00, 0, "!"),
    GM_TEST(fn_8003CD40, 0, "!"), GM_TEST(fn_8003CD50, 0, "!"), GM_TEST(fn_8003CD90, 0, "!"),
    GM_TEST(fn_8003CF10, 0, "!"), GM_TEST(fn_8003CF20, 0, "!ii"), GM_TEST(fn_8003CFF0, 0, "!"),
    GM_TEST(fn_8003D000, 0, "!"), GM_TEST(fn_8003D050, 0, "!"), GM_TEST(fn_8003D270, 0, "!"),
    GM_TEST(fn_8003D280, 0, "!"), GM_TEST(fn_8003D2C0, 0, "!"), GM_TEST(fn_8003D2D0, 0, "!"),
    GM_TEST(fn_8003D2E0, 0, "!"), GM_TEST(fn_8003D370, 0, "!"), GM_TEST(fn_8003D3B0, 0, "!"),
    GM_TEST(fn_8003D3C0, 0, "!"), GM_TEST(fn_8003D3D0, 0, "!"), GM_TEST(fn_8003D3E0, 0, "!"),
    GM_TEST(fn_8003D3F0, 0, "!"), GM_TEST(fn_8003D400, 0, "!"), GM_TEST(fn_8003DCC0, 0, "!"),
    GM_TEST(fn_8003DEF0, 0, "!"), GM_TEST(fn_8003DFC0, 0, "!"), GM_TEST(fn_8003E230, 0, "!"),
    GM_TEST(fn_8003E340, 0, ""), GM_TEST(fn_8003E900, 0, ""), GM_TEST(fn_8003EB00, 0, ""),
    GM_TEST(fn_8003EB30, 0, ""), GM_TEST(fn_8003ED70, 0, "!i"), GM_TEST(fn_8003EDB0, 0, "!i"),
    GM_TEST(fn_8003F170, 0, "!"), GM_TEST(fn_8003F420, 0, "!"), GM_TEST(fn_8003F530, 0, "!i"),
    GM_TEST(fn_8003F550, 0, ""), GM_TEST(fn_8003F7B0, 0, "!i"), GM_TEST(fn_8003FB00, 0, "!"),
    GM_TEST(fn_8003FD10, 0, ""), GM_TEST(fn_8003FD30, 0, "!"), GM_TEST(fn_80040600, 0, "!"),
    GM_TEST(fn_80040610, 0, "!"), GM_TEST(fn_80040620, 0, "!"), GM_TEST(fn_80040630, 0, "!"),
    GM_TEST(fn_800422A0, 0, "!"), GM_TEST(fn_800423C0, 0, "!"), GM_TEST(fn_800423D0, 0, "!"),
    GM_TEST(fn_800425D0, 0, ""), GM_TEST(fn_800425F0, 0, ""), GM_TEST(fn_80042610, 0, "ii"),
    GM_TEST(fn_800429C0, 0, "!"), GM_TEST(fn_800429D0, 0, "!"), GM_TEST(fn_800429E0, 0, "!"),
    GM_TEST(fn_80042AA0, 0, "!"), GM_TEST(fn_80042AB0, 0, "!"), GM_TEST(fn_80042AC0, 0, "!"),
    GM_TEST(fn_80042AD0, 0, "!"), GM_TEST(fn_80042AE0, 0, "!"), GM_TEST(fn_80042AF0, 0, "!"),
    GM_TEST(fn_80042B00, 0, "!"), GM_TEST(fn_80042B10, 0, "!"), GM_TEST(fn_80042B20, 0, "!"),
    GM_TEST(fn_80042B30, 0, "!"), GM_TEST(fn_80042C70, 0, "!"), GM_TEST(fn_80042C80, 0, "!"),
    GM_TEST(fn_80042CC0, 0, "!"), GM_TEST(fn_80042CD0, 0, "!"), GM_TEST(fn_80042D40, 0, "!"),
    GM_TEST(fn_80042D50, 0, "!"), GM_TEST(fn_80042E10, 0, "!"), GM_TEST(fn_80042E20, 0, "!"),
    GM_TEST(fn_80042E60, 0, "!"), GM_TEST(fn_80042E70, 0, "!"), GM_TEST(fn_80042E90, 0, "!"),
    GM_TEST(fn_80042EA0, 0, "!"), GM_TEST(fn_80042EB0, 0, "!"), GM_TEST(fn_80044940, 0, "!"),
    GM_TEST(fn_80044950, 0, "!"), GM_TEST(fn_80044AB0, 0, "!"), GM_TEST(fn_80044AC0, 0, "!i"),
    GM_TEST(fn_80044AD0, 0, "!"), GM_TEST(fn_80044AE0, 0, "!"), GM_TEST(fn_80044B70, 0, "!"),
    GM_TEST(fn_80044B80, 0, "!i"), GM_TEST(fn_80044B90, 0, ""), GM_TEST(fn_80045380, 0, ""),
    GM_TEST(fn_800453B0, 0, ""), GM_TEST(fn_800453E0, 0, "ii"), GM_TEST(fn_800454C0, 0, "!i"),
    GM_TEST(fn_800454F0, 0, "!i"), GM_TEST(fn_800459F0, 0, ""), GM_TEST(fn_80045E70, 0, ""),
    GM_TEST(fn_80045E90, 0, ""), GM_TEST(fn_80045EB0, 0, "ii"),
};
static void enb3_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < ENB3_SCRATCH_LEN; a += 4)
        gm_set_u32(ENB3_SCRATCH + a, gm_rand() % 2 ? ENB3_SCRATCH + (gm_rand() % ENB3_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t enb3_arg(char k) {
    if (k == 'P') return ENB3_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void enb3_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("enbase3")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { ENB3_S_PTR, ENB3_SCRATCH_LEN - 0x1000, ENB3_SCRATCH, 0x1000, ENB3_LOWMEM, ENB3_LOWMEM_LEN };
    const gm_selftest_t t = { "enbase3", enb3_tests, (int)(sizeof enb3_tests / sizeof *enb3_tests), 300, r, 3, enb3_randomize, enb3_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
