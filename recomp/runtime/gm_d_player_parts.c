/* gm_d_player_parts.c - the player's parts in the main program: the game's own code (track B, gm.h,
 * docs/DECOMP.md; STOCK.md stage 6; HANDOFF_dol-player-parts.md). 377 functions: 164 moved from
 * gm_pf_family.c (the transliteration), 213 recompiled only.
 *
 *   0x8005D7E0-0x8005E99F  the HIO tables (dAcPy_HIO_Speed_c, dPyMdlBase_HIO_c) and dAcPyKey_c, the input
 *   0x80061310             daPyMng_c's static init (the rest of the class: gm_py_mng.c)
 *   0x800CA060-0x800CD19F  dMarioMdl_c; the light masks' shapes and passes (daMask_c's lights)
 *   0x800D0910-0x800D14FF  PauseManager_c
 *   0x800D1500-0x800D2DCF  dPc_c / dPole_ctr_c (a player on a pole), dPyEffect_c / dPyEffectMng_c
 *   0x800D2DD0-0x800D709F  dPlayerMdl_c (by use), dPyMdlBase_c, dPyMdlMng_c
 *   0x800D70A0-0x800D90BF  dPlayerOrchestra_c, dPosGoAndComeExeFrm_c, dPropelParts_c, the P switches' timers, dQuake_c
 *   0x8014A6F0-0x8014B2BF  daPlyIce_c (PLAYER_ICE)
 *
 * Not here: fn_8005D7C0 (gm_py_demo.c); five StateID template copies are in gm_state_ids.c.
 *
 * Names from NSMBW-Decomp's headers where they exist (names only), otherwise "(by use)". Converted from
 * the recompiled bodies by a script (structured, no gotos), then named. Register-exact (gm_i2.h,
 * RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_i2.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

/* ---- addresses: the constants (f32 / f64 in .sdata2), the game's variables and tables */
#define MVEC_DTOR                   0x8000FBF0u /* mVec3_c::~mVec3_c */
#define MVEC_CTOR                   0x80015E30u /* mVec3_c::mVec3_c */
#define ANM_CHR_DTOR                0x800260C0u /* m3d::anmChr_c::~anmChr_c */
#define PYM_DTOR_1                  0x8005B3E0u
#define MH_DTOR                     0x8005DBE0u /* dPyMdlBase_HIO_c::~dPyMdlBase_HIO_c (hio_mdl_dtor) */
#define PYM_DTOR_3                  0x80069110u
#define PYM_DTOR_2                  0x800CE820u
#define OBJ_DTOR                    0x800D0940u /* obj_dtor */
#define EF_CTOR                     0x800D29F0u /* pef_ctor */
#define EF_DTOR                     0x800D2A50u /* pef_dtor */
#define EM_DTOR                     0x800D2C80u /* pef_mng_dtor */
#define PM_PAIR_CTOR                0x800D3030u /* pm_pair_ctor */
#define PM_PAIR_DTOR                0x800D3070u /* pm_pair_dtor */
#define MB_ANM_CTOR                 0x800D54A0u /* mb_anm_ctor */
#define GC_STATE_DTOR               0x800D7FC0u /* gc_state_dtor */
#define ICE_RIDE_CB_F               0x8014B000u /* ice_ride_cb_f */
#define ICE_RIDE_CB_H               0x8014B020u /* ice_ride_cb_h */
#define ICE_RIDE_CB_W               0x8014B040u /* ice_ride_cb_w */
#define SMDL_CTOR                   0x8016A2F0u /* m3d::smdl_c::smdl_c */
#define SMDL_DTOR                   0x8016A340u /* m3d::smdl_c::~smdl_c */
#define HIO_DATA                    0x802EEE00u /* the HIO tables' defaults: the speeds (480 bytes), the models */
#define MAR_NAMES                   0x802F1080u /* the resource names of Mario and Luigi (56 bytes each), then the body scales */
#define MAR_CAP_NAMES               0x802F10F0u /* char * [2][2]: the cap models */
#define PAUSE_STATES                0x802F1198u /* the states' methods [7] (pointers to members) */
#define PC_CHECK                    0x802F11F0u /* the poles' checks by type [4] */
#define PC_MOVE                     0x802F1220u /* the poles' moves by type [4] */
#define HEAD_TEX_ANMS               0x802F1250u /* the head texture animations [7]: name, play mode, rate, frame */
#define MDL_NO_OF_MODE              0x802F1330u /* s32 [7]: the model by the player mode */
#define PLAYER_ANIM_STATES          0x802F1350u /* the animations [177] x 36 bytes */
#define CARRY_WAIT_ANMS             0x802F2C38u /* s32 [2][2]: the carrying body animations (left / right) */
#define GC_SPEEDS                   0x802F2C48u /* f32 [4] */
#define GC_INIT_STEPS               0x802F2C58u /* the states' start checks [4] (pointers to members) */
#define QUAKE_DIRS                  0x802F2E58u /* mVec2_c [5]: the directions */
#define SCNMDL_TYPE                 0x802F8FF0u /* nw4r::g3d::ScnMdl's type object */
#define VT_ANM_CHR_BLEND            0x803033F0u /* m3d::anmChrBlend_c's vtable */
#define VT_ANM_CHR                  0x80303408u /* m3d::anmChr_c's vtable */
#define VT_EFFECT                   0x80308A80u /* mEf::effect_c's vtable */
#define START_GAME_INFO             0x80315B90u /* dInfo_c::m_startGameInfo */
#define MAR_STRINGS                 0x80317468u /* the strings */
#define STR_PB_SWITCH               0x80317558u /* "PB_switch" */
#define STR_PC_SWITCH               0x80317564u /* "PC_switch" */
#define VT_MARIO_MDL                0x803175E0u /* dMarioMdl_c's vtable */
#define MASK_TEX_NAMES              0x80317708u /* char * [7]: cave, cave_small, dark, dark_player, deep_sea, flashlightA, flashlightB (.bti) */
#define VT_LIGHT_OPA                0x80317728u /* the opaque leaf (lm_opa_*) */
#define VT_LIGHT_XLU                0x80317748u /* the transparent leaf (lm_xlu_*) */
#define VT_LIGHT_PASSES             0x80317768u
#define VT_PASS_DARK                0x80317774u /* lm_pass_dark_before */
#define VT_PASS_EQUAL               0x80317798u /* lm_pass_equal_before */
#define VT_PASS_DEPTH               0x803177BCu /* lm_pass_depth_before */
#define VT_LIGHT_CIRCLE             0x803177E0u
#define VT_LIGHT_QUAD               0x803177FCu
#define STR_MASK_HEAP               0x80317818u /* "daMask_c::m_allocator" */
#define VT_LIGHT_BEAM               0x80317830u
#define VT_PAUSE                    0x80317A60u /* PauseManager_c's vtable */
#define PY_EFFECT_NAMES             0x80317ADCu /* char * [5]: by Type_e */
#define VT_PY_EFFECT_MNG            0x80317AF0u
#define VT_PY_EFFECT                0x80317AFCu
#define PM_STRINGS                  0x80317B08u /* the strings */
#define STAR_BODY_NAMES             0x80317B38u /* char * [3]: by the scene */
#define STAR_HEAD_NAMES             0x80317B64u /* char * [3] */
#define STR_PL_LOW_WALK_START       0x80317CC8u /* "PL_low_walk_start" */
#define STR_PL_LOW_WALK             0x80317CDCu /* "PL_low_walk" */
#define STR_STAR_2D                 0x80317D0Cu /* "Wm_2d_mrstarkira" */
#define STR_STAR_TAIL               0x80317D20u /* "Wm_mr_startail" */
#define VT_PLAYER_MDL               0x80317D30u /* dPlayerMdl_c's vtable */
#define VT_HEAD_CB                  0x80317DF0u
#define VT_BODY_CB                  0x80317E08u
#define JUMP_ANM_NAMES              0x80317E38u /* char * [3][9]: the jumps' names by JUMP_RND */
#define VT_PY_MDL_BASE              0x803189A0u /* dPyMdlBase_c's vtable */
#define VT_PY_MDL_MNG               0x80318A80u /* dPyMdlMng_c's vtable */
#define VT_ORCHESTRA                0x80318A90u /* dPlayerOrchestra_c's vtable */
#define GC_STATES                   0x80318AA0u /* the StateIDs [4], then their methods (pointers to members) and names */
#define VT_GC_STATE                 0x80318BD8u /* sFStateID_c<dPosGoAndComeExeFrm_c>'s vtable */
#define STR_SPINJUMP                0x80318C10u /* "Wm_mr_spinjump" */
#define VT_PROPEL_PARTS             0x80318C20u /* dPropelParts_c's vtable */
#define VT_PSW_MNG                  0x80318C30u
#define SHOCK_RUMBLES               0x80318C78u /* the shocks' rumbles [9]: strength, length */
#define SHOCK_DATA                  0x80318CD8u /* the shocks' screen motions [9] */
#define QUAKE_DATA                  0x80318D38u /* the quakes' screen motions [6] */
#define QUAKE_RUMBLES               0x80318D58u /* the quakes' rumbles [6] */
#define VT_ICE_EF_7                 0x803240C0u /* the ice effects' vtables */
#define VT_ICE_EF_6                 0x803240D0u
#define VT_ICE_EF_5                 0x803240E0u
#define VT_ICE_EF_4                 0x803240F0u
#define VT_ICE_EF_3                 0x80324100u
#define VT_ICE_EF_2                 0x80324110u
#define VT_ICE_EF_1                 0x80324120u
#define VT_ICE_EF_0                 0x80324130u
#define STR_ICE_BRRES               0x80326624u /* "g3d/ice.brres" */
#define VT_PLY_ICE                  0x80326634u /* daPlyIce_c's vtable */
#define VT_ANM_MAT_CLR              0x80329518u /* m3d::anmMatClr_c's vtable */
#define VT_ANM_TEX_PAT              0x80329548u /* m3d::anmTexPat_c's vtable */
#define VT_ANM_TEX_SRT              0x80329578u /* m3d::anmTexSrt_c's vtable */
#define VT_BANM                     0x803295D8u /* m3d::banm_c's vtable */
#define VT_LEVEL_EFFECT             0x80329958u /* mEf::levelEffect_c's vtable */
#define SPEED_DATA                  0x80354C30u /* the speeds by model [2] x 240 bytes */
#define PYM_BSS                     0x80354E10u /* the unit's .bss */
#define PY_PLAYER_TYPE              0x80354E60u /* daPyMng_c::mPlayerType[4] */
#define SND_OBJ_PLY                 0x80355EF8u /* dAudio: the players' sound objects [4] */
#define ICE_EXTENT                  0x80358B6Cu /* mVec3_c: the ice's size (by use) */
#define QUAD_POS                    0x80359C50u /* mVec3_c [4]: a unit quad (lm_sinit) */
#define OBJS                        0x80370D10u /* the four objects */
#define PY_MDL_HIO_REG              0x80370D90u /* its destructor's registration */
#define PY_MDL_HIO                  0x80370DA0u /* dPyMdlMng_c::m_hio */
#define ORC_SOUNDS_1                0x803716F0u /* s32 [4]: 1's sounds by the direction */
#define ORC_SOUNDS_2                0x80371700u /* s32 [4]: 2's */
#define GC_STATE_REG                0x80371710u /* the StateIDs' registrations (64 bytes each, the StateID at + 16) */
#define GC_STATE_ACCEL              0x80371720u /* StateID_Accel */
#define GC_STATE_MOVE               0x80371760u /* StateID_Move */
#define GC_STATE_DECEL              0x803717A0u /* StateID_Decel */
#define GC_STATE_WAIT               0x803717E0u /* StateID_Wait */
#define GAME_HEAPS                  0x80377C48u /* mHeap::g_gameHeaps */
#define PAD_CORES                   0x80377C88u /* mPad::g_core[] */
#define VEC_ZERO                    0x80377DC8u /* mVec3_c::Zero */
#define STR_PH_WAIT_M               0x80427C28u /* "PH_wait" */
#define STR_LB_WAIT                 0x80427C30u /* "LB_wait" */
#define STR_LB_WALK                 0x80427C38u /* "LB_walk" */
#define STR_LB_RUN                  0x80427C40u /* "LB_run" */
#define STR_MASK                    0x80427C48u /* "Mask" */
#define STR_WAIT                    0x80427C88u /* "wait" */
#define STR_PH_WAIT                 0x80427C90u /* "PH_wait" */
#define STR_P_RSEAT                 0x80427CB0u /* "P_RSeat" */
#define STR_P_JUMP                  0x80427CB8u /* "P_jump" */
#define STR_FACE_1                  0x80427CC0u /* "face_1" */
#define STAR_EF_NAMES               0x80427CC8u /* char * [2]: the sparkles, large and small */
#define RUMBLE_PATTERNS             0x80427F68u /* the pattern rumbles */
#define SCENE_NEXT                  0x80428730u /* u16 dScene_c: the next scene (750: none) */
#define ICE_MDL_NAMES               0x80429398u /* char * [1]: "BBice" */
#define ICE_ANM_NAMES               0x8042939Cu /* char * [1]: "Bice" */
#define STR_ICE                     0x804293A0u /* "ice" */
#define SPEED_HIO_COUNT             0x80429C98u /* s32: the dAcPy_HIO_Speed_c made */
#define PY_BONUS_NO_CAP             0x80429CE8u /* daPyMng_c::mBonusNoCap */
#define EXEC_STOP                   0x80429CFAu /* u8 dActor_c::mExecStop */
#define STAGE_ACTOR_MNG_P           0x80429D48u /* (by use: + 3019 u8) */
#define SND_MAP_P                   0x80429D60u /* dAudio::g_pSndObjMap */
#define BG_PARAM_P                  0x80429E00u /* dBgParameter_c::ms_Instance_p */
#define ENEMYMNG_P                  0x80429F10u /* dEnemyMng_c::m_instance */
#define GAMEKEY_P                   0x80429F50u /* dGameKey_c::m_instance */
#define INFO_P                      0x80429F7Cu /* dInfo_c::m_instance */
#define GAME_FLAG                   0x80429F80u /* dInfo_c::mGameFlag */
#define PAUSE_P                     0x80429FD8u /* PauseManager_c::m_instance */
#define GUIDE_P                     0x80429FDCu /* (by use) the control guide's window */
#define PAUSE_STOP                  0x80429FE0u /* u8: the game is stopped */
#define PAUSE_ENABLE                0x80429FE1u /* u8: pausing is possible */
#define PAUSE_VS                    0x80429FE2u /* u8: the coin battle */
#define POLES                       0x80429FE8u /* the first pole */
#define POLES_END                   0x80429FECu /* the last pole */
#define PY_EFFECT_MNG_P             0x80429FF0u /* dPyEffectMng_c::mspInstance */
#define ORC_INIT_1                  0x80429FF8u /* u8: the first table is filled */
#define ORC_INIT_2                  0x80429FF9u /* u8 */
#define PSW_MNG_P                   0x8042A000u /* the P switches' timers */
#define QUAKE_P                     0x8042A008u /* dQuake_c::m_instance */
#define REMOCON_P                   0x8042A028u /* dRemoconMng_c::m_instance */
#define RES_MNG_P                   0x8042A038u /* dResMng_c::m_instance */
#define STAGE_P                     0x8042A1C8u /* dScStage_c::m_instance */
#define EXE_FRAME                   0x8042A200u /* dScStage_c::m_exeFrame */
#define GAME_MODE                   0x8042A204u /* dScStage_c::m_gameMode */
#define STAFF_CREDIT                0x8042A21Fu /* dScStage_c::m_isStaffCredit */
#define PAUSEWINDOW_P               0x8042A33Cu /* Pausewindow_c * */
#define FADER_P                     0x8042A440u /* mFader_c::mFader */
#define SND_AUDIO_MGR_P             0x8042A488u /* SndAudioMgr::sInstance */
#define SND_SCENE_MGR_P             0x8042A4A8u /* SndSceneMgr::sInstance */
#define CURRENT_HEAP                0x8042AE10u /* EGG::Heap::sCurrentHeap */
#define F_M1                        0x8042BA48u /* -1f */
#define F_1                         0x8042BA4Cu /* 1f */
#define F_0_6                       0x8042BA50u /* 0.6f */
#define F_0                         0x8042BA54u /* 0f */
#define F_2                         0x8042BA58u /* 2f */
#define F_1_4                       0x8042BA5Cu /* 1.4f */
#define F_10                        0x8042BA60u /* 10f */
#define F_4                         0x8042BA64u /* 4f */
#define F_0_MAR                     0x8042C938u /* 0f */
#define F_1_MAR                     0x8042C93Cu /* 1f */
#define F_2_MAR                     0x8042C940u /* 2f */
#define F_0_LM                      0x8042C948u /* 0f */
#define F_360                       0x8042C94Cu /* 360f */
#define F_0_5                       0x8042C950u /* 0.5f */
#define F_0_7111111                 0x8042C954u /* 0.7111111f */
#define D_INT_BIAS                  0x8042C958u /* 2^52 + 2^31: s32 -> float */
#define F_1_LM                      0x8042C960u /* 1f */
#define F_0_05                      0x8042C964u /* 0.05f */
#define F_2_LM                      0x8042C968u /* 2f */
#define F_0_2                       0x8042C96Cu /* 0.2f */
#define F_1_1920929EM07             0x8042C970u /* 1.1920929e-07f */
#define F_M100                      0x8042C974u /* -100f */
#define F_0_5_LM                    0x8042C978u /* 0.5f */
#define F_0_LM2                     0x8042C97Cu /* 0f */
#define F_1_LM2                     0x8042C980u /* 1f */
#define F_324_8                     0x8042C984u /* 324.8f */
#define F_252                       0x8042C988u /* 252f */
#define F_0_OBJ                     0x8042C9E4u /* 0f */
#define F_2_PC                      0x8042C9E8u /* 2f */
#define F_0_5_PC                    0x8042C9ECu /* 0.5f */
#define F_M4                        0x8042C9F0u /* -4f */
#define F_4_PC                      0x8042C9F4u /* 4f */
#define F_3                         0x8042C9F8u /* 3f */
#define F_0_00390625                0x8042C9FCu /* 0.00390625f */
#define F_0_PC                      0x8042CA00u /* 0f */
#define F_8                         0x8042CA04u /* 8f */
#define F_16                        0x8042CA08u /* 16f */
#define F_5                         0x8042CA0Cu /* 5f */
#define F_6                         0x8042CA10u /* 6f */
#define D_INT_BIAS_PC               0x8042CA18u /* 2^52 + 2^31: s32 -> float */
#define POLE_KINDS                  0x8042CA20u /* u8 [4]: the type by the kind */
#define F_10_PEF                    0x8042CA28u /* 10f */
#define PROPEL_IDLE_SPEED           0x8042CA30u /* s32: the roll speed at rest */
#define F_1_PM                      0x8042CA34u /* 1f */
#define F_0_PM                      0x8042CA38u /* 0f */
#define F_3_PM                      0x8042CA3Cu /* 3f */
#define F_60                        0x8042CA40u /* 60f */
#define D_INT_BIAS_PM               0x8042CA48u /* 2^52 + 2^31: s32 -> float */
#define F_255                       0x8042CA50u /* 255f */
#define D_UINT_BIAS                 0x8042CA58u /* 2^52: u32 -> float */
#define F_100                       0x8042CA60u /* 100f */
#define F_0_8                       0x8042CA64u /* 0.8f */
#define F_0_5_PM                    0x8042CA68u /* 0.5f */
#define F_0_MB                      0x8042CA78u /* 0f */
#define F_1_MB                      0x8042CA7Cu /* 1f */
#define F_8_MB                      0x8042CA80u /* 8f */
#define F_5_MB                      0x8042CA84u /* 5f */
#define F_M1_MB                     0x8042CA88u /* -1f */
#define F_4_MB                      0x8042CA8Cu /* 4f */
#define F_0_2_MB                    0x8042CA90u /* 0.2f */
#define F_6_MB                      0x8042CA94u /* 6f */
#define F_9                         0x8042CA98u /* 9f */
#define D_UINT_BIAS_MB              0x8042CAA0u /* 2^52: u32 -> float */
#define D_INT_BIAS_MB               0x8042CAA8u /* 2^52 + 2^31: s32 -> float */
#define CARRY_ANMS                  0x8042CAB0u /* s32 [2]: the carrying body animations */
#define F_1_2                       0x8042CAB8u /* 1.2f */
#define F_34                        0x8042CABCu /* 34f */
#define F_3_MB                      0x8042CAC0u /* 3f */
#define F_18                        0x8042CAC4u /* 18f */
#define F_30                        0x8042CAC8u /* 30f */
#define F_15                        0x8042CACCu /* 15f */
#define F_45                        0x8042CAD0u /* 45f */
#define GC_FIRST_ENDS               0x8042CAD8u /* u8 [4]: the end by the direction */
#define F_M16                       0x8042CADCu /* -16f */
#define F_16_GC                     0x8042CAE0u /* 16f */
#define F_0_GC                      0x8042CAE4u /* 0f */
#define F_0_0625                    0x8042CAE8u /* 0.0625f */
#define D_UINT_BIAS_GC              0x8042CAF0u /* 2^52: u32 -> float */
#define F_0_5_GC                    0x8042CAF8u /* 0.5f */
#define GC_OTHER_END                0x8042CB00u /* u32 [2] */
#define F_0_SWG                     0x8042CB08u /* 0f */
#define F_1_PRP                     0x8042CB10u /* 1f */
#define F_0_5_PRP                   0x8042CB14u /* 0.5f */
#define F_1_4_PRP                   0x8042CB18u /* 1.4f */
#define F_0_1                       0x8042CB1Cu /* 0.1f */
#define F_0_02                      0x8042CB20u /* 0.02f */
#define F_0_35                      0x8042CB24u /* 0.35f */
#define F_2_QK                      0x8042CC10u /* 2f */
#define F_0_QK                      0x8042CC14u /* 0f */
#define F_0_5_QK                    0x8042CC18u /* 0.5f */
#define F_180                       0x8042D9E8u /* 180f */
#define F_90                        0x8042D9ECu /* 90f */
#define F_30_ICE                    0x8042D9F0u /* 30f */
#define F_1_ICE                     0x8042D9F4u /* 1f */
#define F_1_1                       0x8042D9F8u /* 1.1f */
#define F_0_5_ICE                   0x8042D9FCu /* 0.5f */
#define F_0_ICE                     0x8042DA00u /* 0f */
#define F_M4_ICE                    0x8042DA04u /* -4f */
#define F_1_5                       0x8042DA08u /* 1.5f */
#define D_INT_BIAS_ICE              0x8042DA10u /* 2^52 + 2^31: s32 -> float */
#define GX_FIFO                     0xCC008000u /* GX's write-gather pipe */
/* ---- dAcPy_HIO_Speed_c (240 bytes: sSpeedData normal + star) */
#define SPD_STAR                    120   /* f32 (by use) */
/* ---- dPyMdlBase_HIO_c (2,416 bytes) */
#define MH_ON_0                     0     /* u8 (by use) */
#define MH_ON_1                     1     /* u8 (by use) */
#define MH_Y_OFS                    4     /* f32 added to the height (MF2_HIO_Y) */
#define MH_SCALE                    8     /* f32 [7]: the scale by the player mode */
#define MH_20                       20    /* f32 (by use) */
#define MH_24                       24    /* f32 (by use) */
#define MH_PLAYER_NO                36    /* u8 (by use) */
#define MH_ANM                      40    /* dPyAnm_HIO_c [177] */
#define MH_ANM_RATE                 44    /* f32: its rate */
#define MH_MODEL                    2164  /* dPyModel_HIO_c [3]: Mario, Luigi, Toad */
#define MH_MODEL_STOOP_Y            2168  /* f32 [4]: the crouch heights */
#define MH_YOSHI                    2368  /* dYoshiModel_HIO_c */
/* ---- dPyAnm_HIO_c (12 bytes) */
#define AH_ID                       0     /* u8 */
#define AH_RATE                     4     /* f32 */
#define AH_BLEND                    8     /* f32: the blend duration */
#define AH_TABLE_END                2124  /* the end of the 177 */
/* ---- dPyModel_HIO_c (68 bytes) */
#define PH_TYPE                     0     /* the model type */
#define PH_STOOP_Y                  4     /* f32 [4]: the crouch height by the model (0-3) */
#define PH_STOOP_Y1                 8     /* f32 (by use) */
#define PH_STOOP_Y2                 12    /* f32 (by use) */
#define PH_STOOP_Y3                 16    /* f32 (by use) */
#define PH_DATA0                    20    /* dPyModelData_s [3]: a value by the power-up (+ 0 others, + 4 small, + 8 mini, + 12 penguin) */
#define PH_24                       24    /* f32 (by use) */
#define PH_28                       28    /* f32 (by use) */
#define PH_32                       32    /* f32 (by use) */
#define PH_36                       36    /* f32 (by use) */
#define PH_40                       40    /* f32 (by use) */
#define PH_44                       44    /* f32 (by use) */
#define PH_48                       48    /* f32 (by use) */
#define PH_52                       52    /* f32 (by use) */
#define PH_56                       56    /* f32 (by use) */
#define PH_60                       60    /* f32 (by use) */
#define PH_64                       64    /* f32 (by use) */
/* ---- dYoshiModel_HIO_c (16 bytes) */
#define YH_SIZE_0                   0     /* f32 (by use) */
#define YH_SIZE_1                   4     /* f32 (by use) */
#define YH_SIZE_2                   8     /* f32 (by use) */
#define YH_SIZE_3                   12    /* f32 (by use) */
/* ---- PlayerAnimStates (36 bytes an animation) */
#define AS_BODY                     0     /* char *: the body animation */
#define AS_FACE                     4     /* char *: the whole animation */
#define AS_P_BODY                   12    /* char *: the penguin suit's */
#define AS_PLAY_MODE                16    /* m3d::playMode_e */
#define AS_RATE                     20    /* f32 */
#define AS_BLEND                    24    /* f32 */
#define AS_TEX                      28    /* s32: the head texture animation */
#define AS_FLAGS                    32    /* u32 (AF_*) */
/* ---- dAcPyKey_c (356 bytes) */
#define KEY_REMOCON                 0     /* s32 mRemoconID (-1: none) */
#define KEY_DOWN                    4     /* u16 mDownButtons */
#define KEY_TRIG                    6     /* u16 mTriggeredButtons */
#define KEY_OLD_DOWN                8     /* u16 mPrevDownButtons */
#define KEY_OLD_TRIG                10    /* u16 mPrevTriggeredButtons */
#define KEY_DEMO_DOWN               12    /* u16 mDownButtonsDemo */
#define KEY_DEMO_TRIG               14    /* u16 mTriggeredButtonsDemo */
#define KEY_DEMO_SHAKE              16    /* u16 mDemoDoShake */
#define KEY_STATUS                  18    /* u16 mStatus (KS_*) */
#define KEY_HIPAT_COUNT             20    /* u8 mHipAtkHoldCount */
#define KEY_HIPAT_READ              21    /* u8 mHipAtkRead */
#define KEY_HIPAT_HOLD              22    /* u8 mHipAtkHoldStart */
#define KEY_SHAKE_TRIG              23    /* u8 mTriggerShakeJump */
#define KEY_SHAKE                   24    /* u8 mActiveShakeJump */
#define KEY_ACTION                  25    /* u8 mActionTriggered */
#define KEY_SHAKE_WAIT              28    /* s32 mShakeCooldown */
#define KEY_JUMP_TRIG_LOG           36    /* s32 mJumpTriggeredHistory[4][10] */
#define KEY_JUMP_LOG                196   /* s32 mJumpButtonHistory[4][10] */
/* ---- the actor (dBaseActor_c / dActor_c / daPlBase_c; gm_d_acpy.c's names) */
#define AC_VTABLE                   96    /* (by use) */
#define AC_POS                      172   /* mVec3_c mPos */
#define AC_POS_Y                    176   /* f32 (by use) */
#define AC_POS_Z                    180   /* f32 (by use) */
#define AC_LAST_POS                 184   /* mVec3_c mLastPos */
#define AC_LAST_POS_Y               188   /* f32 (by use) */
#define AC_DELTA_X                  196   /* mPosDelta */
#define AC_DELTA_Y                  200   /* f32 (by use) */
#define AC_CENTER_X                 208   /* mCenterOffs */
#define AC_CENTER_Y                 212   /* f32 (by use) */
#define AC_SPEED_F                  268   /* f32 mSpeedF */
#define AC_PLAYER_KIND              908   /* u8 (1: a player) */
#define AC_POWERUP                  4240  /* s32 mPowerup */
/*   its virtual functions (the slot in the vtable) */
#define VT_AC_PLAYER_NO             108
/* ---- dPyMdlBase_c (524 bytes) */
#define MB_VTABLE                   0     /* u32 (by use) */
#define MB_HEAP                     4     /* dHeapAllocator_c */
#define MB_OWNER                    32    /* dAcPy_c * mpOwner */
#define MB_LINK_MDL                 36    /* dPyMdlBase_c * mpSpinLiftParentMdl */
#define MB_ANM                      40    /* m3d::anmChr_c mAnm */
#define MB_ANM_PLAY_MODE            92    /* u8 */
#define MB_ANM_BODY                 96    /* m3d::anmChr_c: the upper body */
#define MB_ANM_BLEND                152   /* m3d::anmChrBlend_c */
#define MB_156                      156   /* u32 (by use) */
#define MB_160                      160   /* u32 (by use) */
#define MB_164                      164   /* (by use) */
#define MB_HAT_TOP                  192   /* mVec3_c */
#define MB_HAT_TOP_Y                196   /* f32 (by use) */
#define MB_DRAW_MTX                 216   /* mMtx_c: the model */
#define MB_MTX                      264   /* mMtx_c mMtx: the rotation and scale */
#define MB_HEAD_OFS                 312   /* mVec3_c: added to the head joint */
#define MB_SCALE                    324   /* mVec3_c mScale */
#define MB_PLAYER_NO                336   /* u8 */
#define MB_TYPE                     337   /* u8 m_151: the model type */
#define MB_MODE                     338   /* u8 m_152: the player mode (power-up) */
#define MB_COLOR                    339   /* u8: the colour type set */
#define MB_ANM_ID                   340   /* s32 mCurrAnmID */
#define MB_BODY_ANM_ID              344   /* s32 (-1: the same) */
#define MB_NEXT_ANM_ID              348   /* s32: the animation asked for */
#define MB_FLAGS                    352   /* u32 mFlags: the animation's (AF_*) */
#define MB_BODY_FLAGS               356   /* u32: the body animation's (AF_*) */
#define MB_JUMP_RND                 360   /* s32: the jump animation picked (0-2) */
#define MB_OLD_JUMP_RND             364   /* u32 (by use) */
#define MB_TEX_ANM                  368   /* s32: the head texture animation */
#define MB_BLINK_TIMER              372   /* s32 */
#define MB_U8_376                   376   /* u8 (by use) */
#define MB_FLAGS2                   380   /* u32 m_17c (MF2_*) */
#define MB_SCENE                    384   /* s32 SceneType_e (0: a course) */
#define MB_Y_OFS                    388   /* f32: the height, now */
#define MB_Y_OFS_TO                 392   /* f32: ... its target */
#define MB_Y_OFS_TIMER              396   /* s32: ... frames left */
#define MB_VECS                     400   /* mVec3_c [6] */
#define MB_FACE_ANG_X               508   /* s16 m_1fc (the face follows a target) */
#define MB_FACE_ANG_Y               510   /* s16 */
#define MB_FACE_ANG_Z               512   /* s16 */
#define MB_FACE_MODE                516   /* s32 m_204 (1, 2: the face turns) */
#define MB_CALC_STEP                520   /* s32 m_208 */
/*   its virtual functions (the slot in the vtable) */
#define VT_MB_CREATE_MODEL          16
#define VT_MB_INITIALIZE            20
#define VT_MB_PLAY                  24
#define VT_MB_CALC                  28
#define VT_MB_CALC2                 32
#define VT_MB_BODY_MDL              40
#define VT_MB_ANM_RES               44
#define VT_MB_SET_PLAYER_MODE       48
#define VT_MB_JOINT_MTX             80
#define VT_MB_SET_ANM               92
#define VT_MB_PERSONAL_ANM          96
#define VT_MB_SET_BODY_ANM          100
#define VT_MB_RELEASE_BODY_ANM      104
#define VT_MB_SET_FOOT_ANM          112
#define VT_MB_SET_BODY_ANM_RES      116
#define VT_MB_ANM_BIND              120
#define VT_MB_PERSONAL_RIDE_ANM     124
#define VT_MB_TEX_ANM               128
#define VT_MB_SET_FRAME             132
#define VT_MB_SET_BODY_FRAME        136
#define VT_MB_SET_RATE              140
#define VT_MB_SET_BODY_RATE         144
/* ---- dPlayerMdl_c (by use; a dPyMdlBase_c, its fields again) and dMarioMdl_c (+ 2084 on: 2,164 bytes) */
#define PM_VTABLE                   0     /* u32 (by use) */
#define PM_HEAP                     4     /* dHeapAllocator_c */
#define PM_ANM                      40    /* m3d::anmChr_c mAnm */
#define PM_ANM_OBJ                  44    /* its nw4r animation object */
#define PM_ANM_BODY                 96    /* m3d::anmChr_c: the upper body */
#define PM_ANM_BODY_OBJ             100   /* u32 (by use) */
#define PM_ANM_BLEND                152   /* m3d::anmChrBlend_c */
#define PM_HAT_TOP                  192   /* mVec3_c */
#define PM_HEAD_POS                 204   /* mVec3_c mHatPosMaybe */
#define PM_DRAW_MTX                 216   /* mMtx_c: the model */
#define PM_HEAD_OFS                 312   /* mVec3_c: added to the head joint */
#define PM_HEAD_OFS_Y               316   /* f32 (by use) */
#define PM_HEAD_OFS_Z               320   /* f32 (by use) */
#define PM_SCALE                    324   /* mVec3_c mScale */
#define PM_SCALE_Y                  328   /* f32 (by use) */
#define PM_SCALE_Z                  332   /* f32 (by use) */
#define PM_PLAYER_NO                336   /* u8 */
#define PM_TYPE                     337   /* u8 m_151: the model type */
#define PM_MODE                     338   /* u8 m_152: the player mode (power-up) */
#define PM_COLOR                    339   /* u8: the colour type set */
#define PM_ANM_ID                   340   /* s32 mCurrAnmID */
#define PM_NEXT_ANM_ID              348   /* s32: the animation asked for */
#define PM_FLAGS                    352   /* u32 mFlags: the animation's (AF_*) */
#define PM_BODY_FLAGS               356   /* u32: the body animation's (AF_*) */
#define PM_JUMP_RND                 360   /* s32: the jump animation picked (0-2) */
#define PM_TEX_ANM                  368   /* s32: the head texture animation */
#define PM_BLINK_TIMER              372   /* s32 */
#define PM_FLAGS2                   380   /* u32 m_17c (MF2_*) */
#define PM_SCENE                    384   /* s32 SceneType_e (0: a course) */
#define PM_Y_OFS_TO                 392   /* f32: ... its target */
#define PM_Y_OFS_TIMER              396   /* s32: ... frames left */
#define PM_FACE_ANG_X               508   /* s16 m_1fc (the face follows a target) */
#define PM_FACE_ANG_Y               510   /* s16 */
#define PM_FACE_ANG_Z               512   /* s16 */
#define PM_FACE_MODE                516   /* s32 m_204 (1, 2: the face turns) */
#define PM_CALC_STEP                520   /* s32 m_208 */
#define PM_RES_MDL                  524   /* nw4r::g3d::ResFile: the model */
#define PM_RES_ANM                  528   /* ResFile: the animations */
#define PM_RES_ANM_P                532   /* ResFile: the personal animations */
#define PM_STAR_EF                  536   /* mEf::levelEffect_c: the sparkles */
#define PM_STAR_TAIL_EF             832   /* mEf::levelEffect_c: the trail */
#define PM_MODELS                   1128  /* four models (PM_MDL_SIZE each): + 0 the body, + 64 the head (m3d::mdl_c) */
#define PM_HEADS                    1192  /* the heads (PM_MODELS + 64) */
#define PM_HEAD_2                   1448  /* the mini model's head */
#define PM_BODY_TEX                 1640  /* m3d::anmTexPat_c */
#define PM_1644                     1644  /* u32 (by use) */
#define PM_1648                     1648  /* u32 (by use) */
#define PM_1652                     1652  /* (by use) */
#define PM_1680                     1680  /* u32 (by use) */
#define PM_BODY_CLR                 1684  /* m3d::anmMatClr_c: the star colours */
#define PM_1688                     1688  /* u32 (by use) */
#define PM_1692                     1692  /* u32 (by use) */
#define PM_1696                     1696  /* (by use) */
#define PM_1724                     1724  /* u32 (by use) */
#define PM_HEAD_TEX                 1728  /* m3d::anmTexPat_c: the face (models 0, 1) */
#define PM_1732                     1732  /* u32 (by use) */
#define PM_1736                     1736  /* u32 (by use) */
#define PM_1740                     1740  /* (by use) */
#define PM_1768                     1768  /* u32 (by use) */
#define PM_HEAD_TEX_2               1772  /* ... model 2 */
#define PM_1776                     1776  /* u32 (by use) */
#define PM_1780                     1780  /* u32 (by use) */
#define PM_1784                     1784  /* (by use) */
#define PM_1812                     1812  /* u32 (by use) */
#define PM_HEAD_TEX_3               1816  /* ... model 3 */
#define PM_1820                     1820  /* u32 (by use) */
#define PM_1824                     1824  /* u32 (by use) */
#define PM_1828                     1828  /* (by use) */
#define PM_1856                     1856  /* u32 (by use) */
#define PM_HEAD_CLR                 1860  /* m3d::anmMatClr_c */
#define PM_1864                     1864  /* u32 (by use) */
#define PM_1868                     1868  /* u32 (by use) */
#define PM_1872                     1872  /* (by use) */
#define PM_1900                     1900  /* u32 (by use) */
#define PM_MDL_NO                   1904  /* s32: the model shown (0 normal, 1 propeller, 2 mini, 3 penguin) */
#define PM_OLD_MDL_NO               1908  /* s32 */
#define PM_NAMES                    1912  /* the type's resource names */
#define PM_HEAD_JOINT               1916  /* s32: the head joint */
#define PM_PROPEL_ANG               1920  /* s16 */
#define PM_PROPEL_SPEED             1922  /* s16 */
#define PM_PROPEL_SCALE             1924  /* f32 */
#define PM_BODY_SCALE               1928  /* f32: the joints' scale */
#define PM_BODY_SCALE_TO            1932  /* f32 */
#define PM_BODY_SCALE_FROM          1936  /* f32 */
#define PM_BODY_CB                  1940  /* the body joints' callback: its vtable */
#define PM_BODY_CB_MDL              1944  /* ... and the model */
#define PM_HEAD_CB                  1948  /* model 2's head callback: its vtable */
#define PM_HEAD_CB_MDL              1952  /* u32 (by use) */
#define PM_ARM_LEN                  1956  /* f32 [4][4]: joint lengths by model */
#define PM_ARM_LEN1                 1960  /* f32 (by use) */
#define PM_ARM_LEN2                 1964  /* f32 (by use) */
#define PM_ARM_LEN3                 1968  /* f32 (by use) */
#define PM_LEG_LEN                  2020  /* f32 [4][4] */
#define PM_LEG_LEN1                 2024  /* f32 (by use) */
#define PM_LEG_LEN2                 2028  /* f32 (by use) */
#define PM_LEG_LEN3                 2032  /* f32 (by use) */
#define PM_S_2084                   2084  /* u32 (by use) */
#define PM_CAPS                     2088  /* m3d::smdl_c [2]: the caps in the hand */
#define PM_CAP_TEX                  2112  /* m3d::anmTexPat_c */
#define PM_2116                     2116  /* u32 (by use) */
#define PM_2120                     2120  /* u32 (by use) */
#define PM_2124                     2124  /* (by use) */
#define PM_S_2152                   2152  /* u32 (by use) */
#define PM_HEAD_TYPE                2156  /* s32 HeadType_e */
#define PM_CAP_NO                   2160  /* s32: the cap model */
/*   its virtual functions (the slot in the vtable) */
#define VT_PM_CALC                  28
#define VT_PM_BODY_MDL              40
#define VT_PM_SET_COLOR             52
#define VT_PM_JOINT_MTX             80
#define VT_PM_ANM_NAME              88
#define VT_PM_COPY_ANM              108
#define VT_PM_TEX_ANM               128
#define VT_PM_PROPEL_ANGLE          160
#define VT_PM_CHANGE_MODEL          176
#define VT_PM_JOINT_CB              180
#define VT_PM_BODY_SCALE            184
#define VT_PM_CREATE_ANM            188
/* ---- a model type's resource names (by model no: + 4 x n) */
#define RN_BODY                     8     /* char * [4]: the body models */
#define RN_HEAD                     24    /* char * [4]: the head models */
#define RN_HEAD_M                   32    /* u32 (by use) */
#define RN_HEAD_P                   36    /* u32 (by use) */
#define RN_HAT_LEN                  40    /* f32 [4]: from the head joint to the top of the cap */
/* ---- the joints' callbacks: vtable, the model */
#define CB_MDL                      4     /* u32 (by use) */
/* ---- dPyMdlMng_c (12 bytes) */
#define MG_VTABLE                   0     /* u32 (by use) */
#define MG_MDL                      4     /* dPyMdlBase_c * mpMdl */
#define MG_CALCED                   8     /* s32: a calc was made */
/* ---- a light mask's quad (52 bytes) */
#define LQ_VTABLE                   0     /* u32 (by use) */
#define LQ_POS                      4     /* mVec3_c [4] */
#define LQ_8                        8     /* f32 (by use) */
#define LQ_12                       12    /* f32 (by use) */
#define LQ_16                       16    /* f32 (by use) */
#define LQ_20                       20    /* f32 (by use) */
#define LQ_24                       24    /* f32 (by use) */
#define LQ_28                       28    /* f32 (by use) */
#define LQ_32                       32    /* f32 (by use) */
#define LQ_36                       36    /* f32 (by use) */
#define LQ_40                       40    /* f32 (by use) */
#define LQ_44                       44    /* f32 (by use) */
#define LQ_48                       48    /* f32 (by use) */
/* ---- a light mask's circle (108 bytes) */
#define LC_VTABLE                   0     /* u32 (by use) */
#define LC_FAN                      4     /* the triangle fan (d_game_common: hle_fn_800E2AD0) */
#define LC_CENTER                   8     /* mVec3_c */
#define LC_CENTER_Y                 12    /* f32 (by use) */
#define LC_CENTER_Z                 16    /* f32 (by use) */
#define LC_RADIUS_TO                20    /* f32 [10]: the radii to reach */
#define LC_24                       24    /* f32 (by use) */
#define LC_28                       28    /* f32 (by use) */
#define LC_32                       32    /* f32 (by use) */
#define LC_36                       36    /* f32 (by use) */
#define LC_40                       40    /* f32 (by use) */
#define LC_44                       44    /* f32 (by use) */
#define LC_48                       48    /* f32 (by use) */
#define LC_52                       52    /* f32 (by use) */
#define LC_56                       56    /* f32 (by use) */
#define LC_RADIUS                   60    /* f32 [10]: the radii now */
#define LC_64                       64    /* f32 (by use) */
#define LC_68                       68    /* f32 (by use) */
#define LC_72                       72    /* f32 (by use) */
#define LC_76                       76    /* f32 (by use) */
#define LC_80                       80    /* f32 (by use) */
#define LC_84                       84    /* f32 (by use) */
#define LC_88                       88    /* f32 (by use) */
#define LC_92                       92    /* f32 (by use) */
#define LC_96                       96    /* f32 (by use) */
#define LC_MIN                      100   /* f32 */
#define LC_MAX                      104   /* f32 */
/* ---- a drawing pass (m3d::scnLeaf_c, 24 bytes) */
#define LP_VTABLE                   0     /* u32 (by use) */
#define LP_TEX                      8     /* ResTIMG *: the mask texture */
#define LP_SHAPE                    12    /* the shape (its vtable: + 12 draw) */
#define LP_Z                        16    /* f32 */
#define LP_FLAG                     20    /* u8: drawn with texture coordinates from the positions */
/* ---- a mask's passes (12 bytes) */
#define LH_VTABLE                   0     /* u32 (by use) */
#define LH_PASS_A                   4     /* u32 (by use) */
#define LH_PASS_B                   8     /* u32 (by use) */
/* ---- a square light (StageActorLight) */
#define SL_POS                      4     /* mVec3_c */
#define SL_POS_Y                    8     /* f32 (by use) */
#define SL_POS_Z                    12    /* f32 (by use) */
#define SL_WIDTH                    16    /* f32 */
#define SL_PASSES                   20    /* u32 (by use) */
#define SL_SHAPE                    24    /* u32 (by use) */
/* ---- a round light (by use) */
#define CL_POS                      4     /* mVec3_c */
#define CL_MIN                      16    /* f32 */
#define CL_MAX                      20    /* f32 */
#define CL_PASSES                   24    /* u32 (by use) */
#define CL_SHAPE                    28    /* u32 (by use) */
/* ---- a beam of light (by use, 56 bytes) */
#define BL_VTABLE                   0     /* u32 (by use) */
#define BL_POS                      4     /* mVec3_c */
#define BL_POS_Y                    8     /* f32 (by use) */
#define BL_POS_Z                    12    /* f32 (by use) */
#define BL_OFS                      16    /* mVec3_c */
#define BL_OFS_Y                    20    /* f32 (by use) */
#define BL_OFS_Z                    24    /* f32 (by use) */
#define BL_ANG_Y                    28    /* s16 */
#define BL_ANG_Z                    30    /* s16 */
#define BL_SCALE_X                  32    /* f32 */
#define BL_SCALE_Y                  36    /* f32 */
#define BL_PASSES                   40    /* u32 (by use) */
#define BL_PASSES_2                 44    /* u32 (by use) */
#define BL_SHAPE                    48    /* u32 (by use) */
#define BL_SHAPE_2                  52    /* u32 (by use) */
/* ---- PauseManager_c (32 bytes) */
#define PA_VTABLE                   0     /* u32 (by use) */
#define PA_STATE                    4     /* s32 (PAUSE_STATES: 0 none, 1 open, 2 wait, 3 select, 4 close ...) */
#define PA_SELECT                   8     /* s32: the menu's line */
#define PA_PLAYER                   12    /* s32: who paused */
#define PA_S_16                     16    /* u32 (by use) */
#define PA_YES_NO                   20    /* s32: the question's answer */
#define PA_FLAGS                    24    /* u8 (PF_*) */
#define PA_LEAVE                    25    /* u8: leave the course */
#define PA_CLOSED                   26    /* u8 */
#define PA_REQUEST                  27    /* u8 */
#define PA_GUIDE                    28    /* u8 */
#define PA_LOCK                     29    /* u8 */
/* ---- Pausewindow_c (PAUSEWINDOW), the fields used here */
#define PW_SELECT                   644   /* s32 */
#define PW_PLAYER                   652   /* s32 */
#define PW_OPEN                     657   /* u8 */
#define PW_CANCEL                   658   /* u8 */
#define PW_DECIDE                   659   /* u8 */
#define PW_BUSY                     660   /* u8 */
/* ---- dYesNoWindow_c (dScStage_c + 4612), the fields used here (by use) */
#define YN_SELECT                   644   /* s32 (1: no) */
#define YN_MSG                      652   /* s32: the question */
#define YN_OPEN                     661   /* u8 */
#define YN_DECIDE                   662   /* u8 */
#define YN_BUSY                     663   /* u8 */
#define YN_YES                      664   /* u8 */
#define YN_CANCEL                   665   /* u8 */
/* ---- the control guide's window (0x80429FDC, by use) */
#define OG_OPEN                     617   /* u8 */
#define OG_SHOWN                    621   /* u8 */
/* ---- dScStage_c, the fields used here */
#define ST_YES_NO                   4612  /* the yes / no window */
/* ---- dPc_c (52 bytes) */
#define PC_OWNER                    4     /* dActor_c * mpOwner */
#define PC_NEXT                     8     /* the next one on the pole */
#define PC_POLE                     12    /* dPole_ctr_c * mpCtr: the pole held */
#define PC_OLD_POLE                 16    /* dPole_ctr_c * mpCtr2: ... until the timer ends */
#define PC_POS_X                    20    /* mVec2_c m_14: the place on the body */
#define PC_POS_Y                    24    /* f32 (by use) */
#define PC_LENGTH                   28    /* f32: the place along the pole */
#define PC_REST                     32    /* f32: ... in its segment */
#define PC_SPEED                    36    /* f32: the owner's speed at the grip */
#define PC_WAIT                     40    /* s16: before the next segment */
#define PC_RESULT                   42    /* u8 m_2a: the last move */
#define PC_MASK                     43    /* u8: the kinds of pole it takes */
#define PC_LOW_SEG                  44    /* u8: the feet's segment */
#define PC_TIMER                    45    /* u8 m_2d */
#define PC_SEG                      46    /* u8: the segment */
#define PC_OLD_SEG                  47    /* u8 */
/* ---- dPole_ctr_c (a polyline: vines, ropes) */
#define PL_OWNER                    4     /* dActor_c * */
#define PL_PREV                     8     /* mpPrev */
#define PL_NEXT                     12    /* mpNext */
#define PL_PCS                      16    /* dPc_c *: who holds it */
#define PL_LENGTH                   20    /* f32 */
#define PL_SPEED                    24    /* f32: a grip's speed */
#define PL_S_30                     30    /* s16 */
#define PL_TYPE                     32    /* u8 m_20 (0: straight) */
#define PL_LINKED                   33    /* u8 m_21 */
#define PL_MASK                     34    /* u8: its kind */
#define PL_FLAGS                    35    /* u8 (PO_*) */
#define PL_POINTS                   40    /* mVec2_c * */
#define PL_LENGTHS                  44    /* f32 *: by segment */
#define PL_ANGLES                   48    /* s16 *: by segment */
#define PL_ANGLES_OLD               52    /* s16 [4] m_34 */
#define PL_SEGMENTS                 60    /* u8 */
/*   its virtual functions (the slot in the vtable) */
#define VT_PL_ANGLE                 12
/* ---- dPole_ctr_c (a straight pole: type 0) */
#define PS_PCS                      16    /* dPc_c *: who holds it */
#define PS_LENGTH                   20    /* f32 */
#define PS_MASK                     34    /* u8: its kind */
#define PS_FLAGS                    35    /* u8 (PO_*) */
#define PS_POS_X                    48    /* f32: its foot */
#define PS_POS_Y                    52    /* f32 */
#define PS_ANGLE                    76    /* s16 */
/*   its virtual functions (the slot in the vtable) */
#define VT_PS_ANGLE                 12
/* ---- dPyEffect_c (316 bytes) */
#define EF_VTABLE                   0     /* u32 (by use) */
#define EF_EFFECT                   4     /* mEf::effect_c (an EGG::Effect) */
#define EF_POS                      280   /* mVec3_c */
#define EF_POS_Y                    284   /* f32 (by use) */
#define EF_SCALE                    292   /* mVec3_c */
#define EF_LAYER                    304   /* u8 */
#define EF_TYPE                     308   /* s32 Type_e */
#define EF_STATE                    312   /* s32 (1: playing) */
/* ---- dPyEffectMng_c (3,164 bytes) */
#define EM_VTABLE                   0     /* u32 (by use) */
#define EM_EFFECTS                  4     /* dPyEffect_c [10] */
/* ---- dPlayerOrchestra_c (20 bytes) */
#define OR_VTABLE                   0     /* u32 (by use) */
#define OR_DIR                      4     /* s32: up, down, left, right */
#define OR_PLAYER                   8     /* s32 */
#define OR_DOWN                     12    /* u16 */
#define OR_TRIG                     14    /* u16 */
#define OR_OLD_DOWN                 16    /* u16 */
#define OR_OLD_TRIG                 18    /* u16 */
/* ---- dPosGoAndComeExeFrm_c (120 bytes) */
#define GC_END                      60    /* f32: the two ends, GC_END_SIZE each */
#define GC_ACCEL                    64    /* f32 */
#define GC_SPEED                    68    /* f32 */
#define GC_WAIT                     72    /* s32: frames */
#define GC_END_1                    76    /* the second end */
#define GC_ACCEL_1                  80    /* f32 (by use) */
#define GC_SPEED_1                  84    /* f32 (by use) */
#define GC_WAIT_1                   88    /* u32 (by use) */
#define GC_POS                      92    /* f32: now */
#define GC_NOW_SPEED                96    /* f32 */
#define GC_TIMER                    100   /* s32: frames left in the state */
#define GC_MOVE_FRAMES              104   /* s32 */
#define GC_ACCEL_FRAMES             108   /* s32 */
#define GC_EXE_FRAME                112   /* u32: the stage's frame last run */
#define GC_TO                       116   /* u8: the end it goes to */
#define GC_DIR                      117   /* u8 */
/*   its virtual functions (the slot in the vtable) */
#define VT_GC_EXECUTE_STATE         16
#define VT_GC_CHANGE_STATE          24
/* ---- a damped swing (by use, 24 bytes) */
#define SWG_POS                     0     /* f32 */
#define SWG_SPEED                   4     /* f32 */
#define SWG_SPRING                  8     /* f32 */
#define SWG_FRICTION                12    /* f32 */
#define SWG_STOP                    16    /* f32 */
#define SWG_MAX                     20    /* f32 */
/* ---- dPropelParts_c (320 bytes) */
#define PRP_VTABLE                  0     /* u32 (by use) */
#define PRP_OWNER                   4     /* dActor_c * */
#define PRP_MODE                    8     /* s32 mMode */
#define PRP_ROLL_SPEED              12    /* s16 mRollSpeed */
#define PRP_SCALE                   16    /* f32 mScale */
#define PRP_EFFECT                  20    /* mEf::levelEffect_c mLevelEf */
#define PRP_EF_SCALE                316   /* f32 */
/* ---- the P switches' timers (20 bytes, by use) */
#define PSW_VTABLE                  0     /* u32 (by use) */
#define PSW_ON                      4     /* u32: a bit per switch */
#define PSW_TIMER                   8     /* u32 [3]: frames */
#define PSW_TIMER_1                 12    /* u32 (by use) */
#define PSW_TIMER_2                 16    /* u32 (by use) */
/* ---- dBgParameter_c, the fields used here */
#define BP_PSW_ON                   132   /* the P switches', kept over an area change */
#define BP_PSW_TIMER                136   /* u32 (by use) */
#define BP_PSW_TIMER_1              140   /* u32 (by use) */
#define BP_PSW_TIMER_2              144   /* u32 (by use) */
/* ---- dQuake_c (72 bytes) */
#define QK_SPEED                    0     /* f32 mSpeed: the shock (startShock) */
#define QK_RESULT                   4     /* f32 mResult */
#define QK_MULT                     8     /* f32 mMultiplier */
#define QK_ACCEL                    12    /* f32 mAccel */
#define QK_MIN                      16    /* f32 mMin */
#define QK_SPEED2                   20    /* f32 mSpeed2: the quake (setQuake) */
#define QK_RESULT2                  24    /* f32 */
#define QK_MULT2                    28    /* f32 */
#define QK_ACCEL2                   32    /* f32 */
#define QK_MIN2                     36    /* f32 */
#define QK_SCREEN_X                 40    /* mVec2_c mScreenOffset */
#define QK_SCREEN_Y                 44    /* f32 (by use) */
#define QK_FLAGS                    48    /* u32 mFlags (QF_*) */
#define QK_MODE                     52    /* u32 m_34 (4: half the width) */
#define QK_ON                       56    /* u8 mQuakeOn */
#define QK_PLAYER                   57    /* s8 mPlayerId (-1: all) */
#define QK_POW                      60    /* s32 mPOWLength */
#define QK_MPGP                     64    /* s32 mMPGPLength */
/* ---- daPlyIce_c (3,440 bytes) */
#define ICE_VTABLE                  96    /* u32 (by use) */
#define ICE_MATRIX                  124   /* mMtx_c */
#define ICE_POS                     172   /* mVec3_c */
#define ICE_POS_Y                   176   /* f32 (by use) */
#define ICE_POS_Z                   180   /* f32 (by use) */
#define ICE_CENTER_X                208   /* mCenterOffs */
#define ICE_CENTER_Y                212   /* f32 (by use) */
#define ICE_CENTER_Z                216   /* f32 (by use) */
#define ICE_ANGLE_X                 256   /* mAng3_c */
#define ICE_ANGLE_Y                 258   /* u16 (by use) */
#define ICE_ANGLE_Z                 260   /* u16 (by use) */
#define ICE_LAYER                   911   /* u8 */
#define ICE_HEAP                    916   /* dHeapAllocator_c */
#define ICE_RES_FILE                944   /* nw4r::g3d::ResFile */
#define ICE_MDL                     948   /* m3d::mdl_c */
#define ICE_RES_ANM                 1012  /* ResAnmTexSrt */
#define ICE_TEX_SRT                 1016  /* m3d::anmTexSrt_c */
#define ICE_1020                    1020  /* u32 (by use) */
#define ICE_1024                    1024  /* u32 (by use) */
#define ICE_1028                    1028  /* (by use) */
#define ICE_1056                    1056  /* u32 (by use) */
#define ICE_BG_CTR                  1060  /* dBg_ctr_c: it can be stood on */
#define ICE_BG_FLAGS                1268  /* mBgCtr + 208 */
#define ICE_BG_HIT                  1276  /* mBgCtr + 216 */
#define ICE_SCALE                   1288  /* mVec3_c */
#define ICE_SCALE_Y                 1292  /* f32 (by use) */
#define ICE_SCALE_Z                 1296  /* f32 (by use) */
#define ICE_TIMER                   1300  /* s32: frames until it breaks */
#define ICE_SHAKES                  1304  /* s32: the shakes so far */
#define ICE_SHAKE_TIMER             1308  /* s32 */
#define ICE_EF_MNG                  1312  /* dIceEfMng_c (by use): its flags */
#define ICE_EF_0                    1320  /* eight effects: vtable, scale, the EGG::Effect at + 16 */
#define ICE_EF_1                    1612  /* u32 (by use) */
#define ICE_EF_2                    1924  /* u32 (by use) */
#define ICE_EF_3                    2216  /* u32 (by use) */
#define ICE_EF_4                    2508  /* u32 (by use) */
#define ICE_EF_5                    2800  /* u32 (by use) */
#define ICE_EF_6                    3092  /* u32 (by use) */
#define ICE_EF_7                    3384  /* (no effect object) */
#define ICE_3388                    3388  /* f32 (by use) */
#define ICE_3392                    3392  /* f32 (by use) */
#define ICE_3396                    3396  /* f32 (by use) */
#define ICE_EF_P                    3400  /* the effects [8] */
#define ICE_3404                    3404  /* u32 (by use) */
#define ICE_3408                    3408  /* u32 (by use) */
#define ICE_3412                    3412  /* u32 (by use) */
#define ICE_3416                    3416  /* u32 (by use) */
#define ICE_3420                    3420  /* u32 (by use) */
#define ICE_3424                    3424  /* u32 (by use) */
#define ICE_3428                    3428  /* u32 (by use) */
#define ICE_EF_OWNER                3432  /* u32 (by use) */
/* ---- dRemoconMng_c */
#define RM_CONNECT                  4     /* dConnect_c * [4] */
/* ---- dRemoconMng_c::dConnect_c, the fields used here */
#define RC_CHANNEL                  4     /* s32 */
#define RC_RUMBLE                   85    /* u8: the rumble is allowed */
/* ---- dGameKey_c */
#define GK_CORE                     4     /* dGameKeyCore_c * [4] */
/* ---- dGameKeyCore_c, the fields used here */
#define GKC_EXT                     8     /* s32: the attachment (1: Nunchuk) */
#define GKC_DOWN                    20    /* u32 */
#define GKC_TRIG                    28    /* u32 */
#define GKC_SHAKE                   140   /* u8 */
/* ---- m3d (mdl_c, the animations) */
#define M3_40                       40    /* f32 (by use) */
/*   its virtual functions (the slot in the vtable) */
#define VT_M3_PLAY                  20
#define VT_M3_SET_ANM               24
#define VT_M3_ENTRY                 28
#define SPD_SIZE                    240   /* sizeof(dAcPy_HIO_Speed_c) */
#define MH_SIZE                     2416  /* sizeof(dPyMdlBase_HIO_c) */
#define AH_SIZE                     12    /* sizeof(dPyAnm_HIO_c) */
#define PH_SIZE                     68    /* sizeof(dPyModel_HIO_c) */
#define YH_SIZE                     16    /* sizeof(dYoshiModel_HIO_c) */
#define KEY_SIZE                    356   /* sizeof(dAcPyKey_c) */
#define MB_SIZE                     524   /* sizeof(dPyMdlBase_c) */
#define PM_SIZE                     2164  /* sizeof(dPlayerMdl_c) */
#define CB_SIZE                     8     /* sizeof(the joints' callbacks: vtable) */
#define MG_SIZE                     12    /* sizeof(dPyMdlMng_c) */
#define LQ_SIZE                     52    /* sizeof(a light mask's quad) */
#define LC_SIZE                     108   /* sizeof(a light mask's circle) */
#define LP_SIZE                     24    /* sizeof(a drawing pass) */
#define LH_SIZE                     12    /* sizeof(a mask's passes) */
#define SL_SIZE                     28    /* sizeof(a square light) */
#define CL_SIZE                     32    /* sizeof(a round light) */
#define BL_SIZE                     56    /* sizeof(a beam of light) */
#define PA_SIZE                     32    /* sizeof(PauseManager_c) */
#define PC_SIZE                     52    /* sizeof(dPc_c) */
#define PL_SIZE                     64    /* sizeof(dPole_ctr_c) */
#define PS_SIZE                     80    /* sizeof(dPole_ctr_c) */
#define EF_SIZE                     316   /* sizeof(dPyEffect_c) */
#define EM_SIZE                     3164  /* sizeof(dPyEffectMng_c) */
#define OR_SIZE                     20    /* sizeof(dPlayerOrchestra_c) */
#define GC_SIZE                     120   /* sizeof(dPosGoAndComeExeFrm_c) */
#define SWG_SIZE                    24    /* sizeof(a damped swing) */
#define PRP_SIZE                    320   /* sizeof(dPropelParts_c) */
#define PSW_SIZE                    20    /* sizeof(the P switches' timers) */
#define QK_SIZE                     72    /* sizeof(dQuake_c) */
#define ICE_SIZE                    3440  /* sizeof(daPlyIce_c) */
/* ---- flags and buttons */
#define AF_STOOP                    0x1u
#define AF_NO_BODY                  0x2u
#define AF_PROPEL                   0x8u
#define AF_JUMP_RND                 0x200u
#define AF_SLOPE_WAIT               0x1000u
#define AF_CARRY_R                  0x4000u
#define AF_CARRY_ANY                0xC000u
#define AF_PERSONAL                 0x200000u
#define AF_PENGUIN                  0x800000u
#define AF_MINI                     0x1000000u
#define BTN_DOWN                    0x1u
#define BTN_UP                      0x2u
#define BTN_RIGHT                   0x4u
#define BTN_LEFT                    0x8u
#define BTN_LR                      0xCu
#define BTN_CROSS                   0xFu
#define BTN_PLUS                    0x10u
#define BTN_2                       0x100u
#define BTN_1                       0x200u
#define BTN_B                       0x400u
#define BTN_A                       0x800u
#define KS_NO_INPUT                 0x1u
#define KS_NO_LR                    0x2u
#define KS_FORCE_JUMP               0x8u
#define KS_NO_JUMP                  0x10u
#define KS_SHAKE_WAIT               0x40u
#define KS_DEMO                     0x80u
#define KS_FORCE_RIGHT              0x100u
#define MF2_CAP_OFF                 0x1u
#define MF2_CARRY_LIGHT             0x4u
#define MF2_CARRY_ANY               0x6u
#define MF2_NO_LINK                 0x80u
#define MF2_STAR_ANM                0x100u
#define MF2_STAR_EFFECT             0x200u
#define MF2_HIO_Y                   0x400u
#define PF_PAUSED                   0x1u
#define PF_DISABLED                 0x2u
#define PF_OPENING                  0x4u
#define PO_NO_OUT                   0x1u
#define PO_FIXED                    0x2u
#define QF_POW                      0x2u
#define QF_MPGP                     0x4u
#define SPEED_MODELS        2
#define KEY_LOG_FRAMES      10
/* dAcPyKey_c::STATUS_e */
#define ST_NO_INPUT         0
#define ST_NO_LR            1
#define ST_FORCE_JUMP       3
#define ST_NO_JUMP          4
#define ST_DEMO             7
/* the animations used by number (AnmID_e) */
#define ANM_WAIT            0
#define ANM_WALK            1
#define ANM_RUN             2
#define ANM_HIP_TO_STOOP    19
#define ANM_STOOP_START     21
#define ANM_SLIP_TO_STOOP   24
#define ANM_TREE_START      43
#define ANM_NET_WAIT        52
#define ANM_RS_EAT          102
#define ANM_RS_EAT_OUT      103
#define ANM_RS_EAT_FAIL     105
#define ANM_RS_EAT_SUCCESSB 106
#define ANM_S_JUMP          118
#define ANM_S_JUMPED        120
#define ANM_ROPE_SWING      126
#define ANM_SHOOT           127
#define ANM_WAIT_L          135
#define ANM_WAIT_R          136
#define ANM_WAIT_R_2        144
#define ANM_WAIT_L_2        145
#define ANM_WAIT_L3         147
#define ANM_SLOPE_WAIT_L2   152
#define ANM_SLOPE_WAIT_R2   153
#define ANM_ENDING_WAIT     175
#define MDL_LUIGI           1                   /* dPyMdlMng_c::ModelType_e */
#define MDL_NO_PENGUIN      3                   /* PM_MDL_NO */
#define PM_MDL_SIZE         128                 /* a model of dPlayerMdl_c: body, head */
#define NODE_TRANS          56                  /* nw4r::g3d::ResNodeData's translation */
#define JOINT_LEG_A         3                   /* (the measured joints, by use) */
#define JOINT_LEG_B         4
#define JOINT_ARM_A         6
#define JOINT_ARM_B         7
#define GC_STATE_SIZE       64
#define ICE_EF_OFS(k)       (292 * (k) + ((k) > 1 ? 20 : 0))   /* daPlyIce_c's effects (the second, a level effect, is larger) */

#define A(n)                GM_ARG(n)
/* ---- the PowerPC instructions (registers and condition register as they leave them) */
#define HA(a)               (((a) + 0x8000u) & 0xFFFF0000u)                 /* lis rX, a@ha */
#define F(n)                ctx->f[n].d
#define FU(n)               ctx->f[n].u
#define LFS(n, a)           (F(n) = ctx->ps1[n] = ldfs(base, (a)))          /* lfs: both halves */
#define STFS(a, n)          stfs(base, (a), F(n))
#define FS(n, v)            (F(n) = ctx->ps1[n] = frsp(v))                  /* single arithmetic: both halves */
#define FMR(d, s)           (FU(d) = FU(s))                                 /* fmr, fneg, fabs: ps0 only */
#define FNEG(d, s)          (FU(d) = FU(s) ^ 0x8000000000000000ull)
#define FABS(d, s)          (FU(d) = FU(s) & ~0x8000000000000000ull)
#define FCTIWZ(d, s)        (FU(d) = fctiw_bits(F(s), 1))
#define COPYF(n, dst, src, count)  pp_copyf(ctx, base, (n), (dst), (src), (count))   /* floats through fn */
#define FILLF(dst, n, count)       pp_fillf(ctx, base, (dst), (n), (count))
#define CR_LT               CR_BIT(ctx, 0)                                  /* the last compare's result */
#define CR_GT               CR_BIT(ctx, 1)
#define CR_EQ               CR_BIT(ctx, 2)
#define FCMP(a, b)          cr_fcmp(ctx, 0, (a), (b))                       /* fcmpo */
#define FLT(a, b)           (FCMP(a, b), CR_LT)
#define FGT(a, b)           (FCMP(a, b), CR_GT)
#define FEQ(a, b)           (FCMP(a, b), CR_EQ)
#define FLE(a, b)           (FCMP(a, b), CR_SETBIT(ctx, 2, CR_LT | CR_EQ), CR_EQ)   /* fcmpo; cror eq, lt, eq */
#define FGE(a, b)           (FCMP(a, b), CR_SETBIT(ctx, 2, CR_GT | CR_EQ), CR_EQ)   /* fcmpo; cror eq, gt, eq */
#define ADDIC(d, a, k)      pp_addic(ctx, (d), (a), (k))                    /* (with CA) */
#define SRAWI(d, a, n)      pp_srawi(ctx, (d), (a), (n))
#define ADDZE(d, a)         pp_addze(ctx, (d), (a))
#define SLW(v, n)           (((n) & 63) > 31 ? 0u : (v) << ((n) & 63))
static inline void pp_copyf(GM_CTX, int n, gptr dst, gptr src, uint32_t count) { for (uint32_t i = 0; i < count; i++) { LFS(n, src + 4 * i); STFS(dst + 4 * i, n); } }
static inline void pp_fillf(GM_CTX, gptr dst, int n, uint32_t count) { for (uint32_t i = 0; i < count; i++) STFS(dst + 4 * i, n); }
static inline void pp_addic(ppc_context *ctx, int d, int a, uint32_t k) { const uint32_t v = R(a); R(d) = v + k; ctx->xer_ca = R(d) < v; }
static inline void pp_srawi(ppc_context *ctx, int d, int a, int n) {
    const int32_t v = (int32_t)R(a); ctx->xer_ca = v < 0 && ((uint32_t)v & ((1u << n) - 1)) != 0; R(d) = (uint32_t)(v >> n);
}
static inline void pp_addze(ppc_context *ctx, int d, int a) { const uint64_t t = (uint64_t)R(a) + ctx->xer_ca; R(d) = (uint32_t)t; ctx->xer_ca = (uint32_t)(t >> 32); }
/* a virtual call: the vtable (at obj + vt), the function through r12 and CTR; r3 is already the
   object. VTAIL: the tail call (LR stays the caller's) */
#define VCALL(ra, obj, vt, slot)  pp_vcall(ctx, base, (ra), (obj) + (vt), (slot))
#define VTAIL(obj, vt, slot)      pp_vtail(ctx, base, (obj) + (vt), (slot))
static inline void pp_vtail(GM_CTX, gptr p, uint32_t slot) {
    R(12) = gm_u32(p); R(12) = gm_u32(R(12) + slot); ctx->ctr = R(12); ppc_call_indirect(ctx, base, ctx->ctr);
}
static inline void pp_vcall(GM_CTX, uint32_t ra, gptr p, uint32_t slot) { ctx->lr = ra; pp_vtail(GM_PASS, p, slot); }
/* a framed native that saves through _savegpr: r11 ends as the epilogue leaves it (sp + off) */
typedef struct { ppc_context *c; uint32_t v; } pp_r11_t;
static inline void pp_r11_end(pp_r11_t *e) { e->c->r[11] = e->v; }
#define SAVEGPR_FN(a, off)  I2_FN(a); pp_r11_t pp_r11_ __attribute__((cleanup(pp_r11_end))) = { ctx, gm_frame_sp + (off) }

/* ================================================================== the HIO tables: dAcPy_HIO_Speed_c, dPyMdlBase_HIO_c */
/* 0x8005D7E0: dAcPy_HIO_Speed_c::dAcPy_HIO_Speed_c: the next model's speeds */
static void hio_speed_ctor(GM_CTX) {
    I2_FN(0x8005D7E0u);
    NV_R(31, R(3));
    R(4) = gm_u32(SPEED_HIO_COUNT);
    if (CMPS(R(4), 2) < 0) {
        BL(0x8005D804u, hle_fn_8005D880);
    }
    R(4) = gm_u32(SPEED_HIO_COUNT);
    R(3) = R(31);
    R(0) = R(4) + 1;
    gm_set_u32(SPEED_HIO_COUNT, R(0));
}

/* 0x8005D830: dAcPy_HIO_Speed_c::~dAcPy_HIO_Speed_c (deleting) */
static void hio_speed_dtor(GM_CTX) {
    I2_FN(0x8005D830u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(5) = gm_u32(SPEED_HIO_COUNT);
        R(0) = R(5) - 1;
        gm_set_u32(SPEED_HIO_COUNT, R(0));
        if (CMPS(R(4), 0) > 0) {
            BL(0x8005D864u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x8005D880: (by use) copy a model's speeds (0 Mario, 1 the others; 240 bytes) */
static void hio_speed_init(GM_CTX) {
    SAVEGPR_FN(0x8005D880u, 128);
    const gptr sp = gm_frame_sp, dst = R(3);
    static const struct { int f; uint32_t off; } fl[6] = { {5, 0}, {4, 4}, {3, 8}, {2, 120}, {1, 124}, {0, 128} };
    if (CMPS(R(4), SPEED_MODELS) >= 0) return;
    R(0) = (uint32_t)((int32_t)R(4) * SPD_SIZE);
    R(4) = SPEED_DATA;
    const gptr src = R(4) + R(0);
    /* (the PowerPC code copies through every register it has, and these words through the stack) */
    for (uint32_t k = 0; k < 9; k++) gm_set_u32(sp + 8 + 4 * k, gm_u32(src + 132 + 4 * k));
    gm_set_u32(sp + 44, gm_u32(src + 116));
    for (uint32_t a = 0; a < SPD_SIZE; a += 4)
        if (a > 8 && (a < 120 || a > 128)) gm_set_u32(dst + a, gm_u32(src + a));
    for (int k = 0; k < 6; k++) { LFS(fl[k].f, src + fl[k].off); STFS(dst + fl[k].off, fl[k].f); }
    for (int r = 4; r <= 10; r++) R(r) = gm_u32(src + 248 - 4 * r);      /* (+ 232 .. + 208) */
    R(12) = gm_u32(src + 200);
}

/* 0x8005DB00: dPyMdlBase_HIO_c::dPyMdlBase_HIO_c */
static void hio_mdl_ctor(GM_CTX) {
    I2_FN(0x8005DB00u);
    NV_R(29, R(3));
    R(3) = R(3) + MH_ANM; BL(0x8005DB24u, hle_fn_8005DCD0);
    NV_R(30, R(29) + MH_MODEL);
    NV_R(31, R(29) + MH_YOSHI);
    for (;;) {
        R(3) = R(30); BL(0x8005DB34u, hle_fn_8005DD80);
        NV_R(30, R(30) + 68);
        if (CMPU(R(30), R(31)) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(31); BL(0x8005DB48u, hle_fn_8005DEA0);
    LFS(1, F_1);
    R(4) = 1;
    LFS(2, F_M1);
    R(0) = 255;
    LFS(0, F_0_6);
    R(3) = R(29) + MH_ANM;
    gm_set_u8(R(29) + MH_ON_0, (uint8_t)R(4));
    gm_set_u8(R(29) + MH_ON_1, (uint8_t)R(4));
    STFS(R(29) + MH_Y_OFS, 2);
    FILLF(R(29) + MH_SCALE, 1, 3);
    STFS(R(29) + MH_20, 0);
    FILLF(R(29) + MH_24, 1, 3);
    gm_set_u8(R(29) + MH_PLAYER_NO, (uint8_t)R(0));
    BL(0x8005DB90u, hle_fn_8005DD30);
    NV_R(30, R(29) + MH_MODEL);
    NV_R(31, 0);
    for (;;) {
        R(3) = R(30); R(4) = R(31); BL(0x8005DBA4u, hle_fn_8005DDC0);
        NV_R(31, R(31) + 1);
        NV_R(30, R(30) + 68);
        if (CMPS(R(31), 3) >= 0) {
            R(3) = R(29) + MH_YOSHI; BL(0x8005DBBCu, hle_fn_8005DED0);
            R(3) = R(29);
            return;
        }
        GM_LOOP();
    }
}

/* 0x8005DBE0: dPyMdlBase_HIO_c::~dPyMdlBase_HIO_c (deleting) */
static void hio_mdl_dtor(GM_CTX) {
    I2_FN(0x8005DBE0u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0 && CMPS(R(4), 0) > 0) {
        BL(0x8005DC08u, hle___dl__FPv);
    }
    R(3) = R(31);
}

/* 0x8005DC20: dPyMdlBase_HIO_c::changeHioType(type): the Toads share type 2 */
static void hio_changeHioType(GM_CTX) {
    if (CMPU(R(4), 3) >= 0) {
        R(4) = 2;
    }
    R(3) = R(4);
}

/* 0x8005DC40: dPyMdlBase_HIO_c::getValue(data, powerup): penguin, small, mini, others */
static void hio_getValue(GM_CTX) {
    if (CMPS(R(5), 3) == 0) {
        LFS(1, R(4) + 8);
    } else if (CMPS(R(5), 0) == 0) {
        LFS(1, R(4) + 4);
    } else if (CMPS(R(5), 5) == 0) {
        LFS(1, R(4) + 12);
    } else {
        LFS(1, R(4));
    }
}

/* 0x8005DC80: dPyAnm_HIO_c::dPyAnm_HIO_c */
static void hio_anm_ctor(GM_CTX) {
    LFS(0, F_0);
    R(0) = 0;
    gm_set_u8(R(3) + AH_ID, (uint8_t)R(0));
    STFS(R(3) + AH_RATE, 0);
    STFS(R(3) + AH_BLEND, 0);
}

/* 0x8005DCA0: (by use) an animation's rate and blend from PlayerAnimStates */
static void hio_anm_init(GM_CTX) {
    R(0) = (uint32_t)((int32_t)R(4) * 36);
    gm_set_u8(R(3) + AH_ID, (uint8_t)R(4));
    R(5) = PLAYER_ANIM_STATES;
    R(4) = R(5) + R(0);
    LFS(1, R(4) + AS_RATE);
    LFS(0, R(4) + AS_BLEND);
    STFS(R(3) + AH_RATE, 1);
    STFS(R(3) + AH_BLEND, 0);
}

/* 0x8005DCD0: dPyAnmMain_HIO_c::dPyAnmMain_HIO_c */
static void hio_anm_main_ctor(GM_CTX) {
    I2_FN(0x8005DCD0u);
    NV_R(31, R(3) + AH_TABLE_END);
    NV_R(29, R(3));
    NV_R(30, R(29));
    for (;;) {
        R(3) = R(30); BL(0x8005DCFCu, hle_fn_8005DC80);
        NV_R(30, R(30) + 12);
        if (CMPU(R(30), R(31)) >= 0) {
            R(3) = R(29); BL(0x8005DD10u, hle_fn_8005DD30);
            R(3) = R(29);
            return;
        }
        GM_LOOP();
    }
}

/* 0x8005DD30: (by use) all 177 animations */
static void hio_anm_main_init(GM_CTX) {
    I2_FN(0x8005DD30u);
    NV_R(31, R(3));
    NV_R(30, 0);
    for (;;) {
        R(3) = R(31); R(4) = R(30); BL(0x8005DD58u, hle_fn_8005DCA0);
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 12);
        if (CMPS(R(30), 177) >= 0) return;
        GM_LOOP();
    }
}

/* 0x8005DD80: dPyModel_HIO_c::dPyModel_HIO_c */
static void hio_model_ctor(GM_CTX) {
    I2_FN(0x8005DD80u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x8005DD9Cu, hle_fn_8005DDC0);
    R(3) = R(31);
}

/* 0x8005DDC0: (by use) a model type's values from HIO_DATA */
static void hio_model_init(GM_CTX) {
    GM_FN(0x8005DDC0u); GM_NV_KEEP;
    R(7) = R(4) << 4;
    R(8) = HIO_DATA;
    R(5) = R(4) << 5;
    R(0) = R(8) + 840;
    gm_set_u32(R(3) + PH_TYPE, R(4));
    R(9) = R(0) + R(7);
    R(6) = R(8) + 696;
    R(0) = R(8) + 744;
    LFS(30, R(6) + R(7));
    R(5) = R(5) + R(0);
    LFS(7, R(5));
    R(4) = R(6) + R(7);
    LFS(31, R(4) + 4);
    LFS(13, R(4) + 8);
    LFS(12, R(4) + 12);
    LFS(11, R(9));
    LFS(10, R(9) + 4);
    LFS(9, R(9) + 8);
    LFS(8, R(9) + 12);
    LFS(6, R(5) + 4);
    LFS(5, R(5) + 8);
    LFS(4, R(5) + 12);
    LFS(3, R(5) + 16);
    LFS(2, R(5) + 20);
    LFS(1, R(5) + 24);
    LFS(0, R(5) + 28);
    STFS(R(3) + PH_STOOP_Y, 30);
    STFS(R(3) + PH_STOOP_Y1, 31);
    STFS(R(3) + PH_STOOP_Y2, 13);
    STFS(R(3) + PH_STOOP_Y3, 12);
    STFS(R(3) + PH_52, 11);
    STFS(R(3) + PH_56, 10);
    STFS(R(3) + PH_60, 9);
    STFS(R(3) + PH_64, 8);
    STFS(R(3) + PH_DATA0, 7);
    STFS(R(3) + PH_24, 6);
    STFS(R(3) + PH_28, 5);
    STFS(R(3) + PH_32, 4);
    STFS(R(3) + PH_36, 3);
    STFS(R(3) + PH_40, 2);
    STFS(R(3) + PH_44, 1);
    STFS(R(3) + PH_48, 0);
}

/* 0x8005DEA0: dYoshiModel_HIO_c::dYoshiModel_HIO_c */
static void hio_yoshi_ctor(GM_CTX) {
    I2_FN(0x8005DEA0u);
    NV_R(31, R(3));
    BL(0x8005DEB8u, hle_fn_8005DED0);
    R(3) = R(31);
}

/* 0x8005DED0: (by use) */
static void hio_yoshi_init(GM_CTX) {
    LFS(3, F_2);
    LFS(2, F_1_4);
    LFS(1, F_10);
    LFS(0, F_4);
    STFS(R(3) + YH_SIZE_0, 3);
    STFS(R(3) + YH_SIZE_1, 2);
    STFS(R(3) + YH_SIZE_2, 1);
    STFS(R(3) + YH_SIZE_3, 0);
}

/* 15 pairs of words (lwzu / stwu) */
static void hio_copy_speed(GM_CTX, gptr dst, gptr src) {
    R(3) = src; R(0) = SPD_STAR / 8; R(5) = dst - 4; R(4) = R(3) - 4; ctx->ctr = R(0);
    for (;;) {
        R(3) = gm_u32(R(4) + 4); R(4) += 8; R(0) = gm_u32(R(4));
        gm_set_u32(R(5) + 4, R(3)); R(5) += 8; gm_set_u32(R(5), R(0));
        if (--ctx->ctr == 0) break;
        GM_LOOP();
    }
}
/* 0x8005DF00: the unit's static init: the speeds (normal, star) of both models into SPEED_DATA */
static void hio_sinit(GM_CTX) {
    R(6) = HIO_DATA;
    for (uint32_t k = 0; k < 2 * SPEED_MODELS; k++) hio_copy_speed(GM_PASS, SPEED_DATA + SPD_STAR * k, HIO_DATA + SPD_STAR * k);
}

/* ================================================================== dAcPyKey_c, the player's input (d_ac_py_key.cpp; dPlayerInput_c in Newer's names) */
/* 0x8005DFD0: dAcPyKey_c::dAcPyKey_c() */
static void key_ctor(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + KEY_REMOCON, R(0));
    gm_set_u16(R(3) + KEY_DOWN, (uint16_t)R(0));
    gm_set_u16(R(3) + KEY_TRIG, (uint16_t)R(0));
    gm_set_u16(R(3) + KEY_DEMO_DOWN, (uint16_t)R(0));
    gm_set_u16(R(3) + KEY_DEMO_TRIG, (uint16_t)R(0));
    gm_set_u16(R(3) + KEY_DEMO_SHAKE, (uint16_t)R(0));
}

/* 0x8005DFF0: dAcPyKey_c::~dAcPyKey_c() (deleting) */
static void key_dtor(GM_CTX) {
    I2_FN(0x8005DFF0u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0 && CMPS(R(4), 0) > 0) {
        BL(0x8005E018u, hle___dl__FPv);
    }
    R(3) = R(31);
}

/* 0x8005E030: dAcPyKey_c::init() */
static void key_init(GM_CTX) {
    R(0) = (uint32_t)-1;
    gm_set_u32(R(3) + KEY_REMOCON, R(0));
}

/* 0x8005E040: dAcPyKey_c::update(): the buttons and the shake of this frame, the jump logs */
static void key_update(GM_CTX) {
    I2_FN(0x8005E040u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + KEY_REMOCON);
    R(5) = gm_u16(R(3) + KEY_DOWN);
    R(0) = gm_u16(R(3) + KEY_TRIG);
    gm_set_u16(R(3) + KEY_OLD_DOWN, (uint16_t)R(5));
    gm_set_u16(R(3) + KEY_OLD_TRIG, (uint16_t)R(0));
    if (CMPS(R(4), -1) == 0) {
        R(0) = 0;
        gm_set_u16(R(3) + KEY_DOWN, (uint16_t)R(0));
        gm_set_u16(R(3) + KEY_TRIG, (uint16_t)R(0));
        return;
    }
    R(6) = gm_u16(R(3) + KEY_STATUS);
    R(0) = R(6) & KS_NO_INPUT;
    if (CMPS(R(0), 0) != 0) {
        R(0) = 0;
        gm_set_u16(R(3) + KEY_DOWN, (uint16_t)R(0));
        gm_set_u16(R(3) + KEY_TRIG, (uint16_t)R(0));
    } else {
        R(0) = R(6) & KS_DEMO;
        if (CMPS(R(0), 0) != 0) {
            R(4) = gm_u16(R(3) + KEY_DEMO_DOWN);
            R(0) = gm_u16(R(3) + KEY_DEMO_TRIG);
            R(0) = R(4) | R(0);
            gm_set_u16(R(3) + KEY_DOWN, (uint16_t)R(0));
            R(0) = R(0) & ~R(5);
            gm_set_u16(R(3) + KEY_TRIG, (uint16_t)R(0));
        } else {
            R(0) = R(6) & KS_FORCE_RIGHT;
            if (CMPS(R(0), 0) != 0) {
                R(4) = 4;
                R(0) = 0;
                gm_set_u16(R(3) + KEY_DOWN, (uint16_t)R(4));
                gm_set_u16(R(3) + KEY_TRIG, (uint16_t)R(0));
            } else {
                R(5) = gm_u32(GAMEKEY_P);
                R(4) = R(4) << 2;
                R(0) = R(6) & KS_NO_LR;
                const int c1 = CMPS(R(0), 0);
                R(5) = R(5) + R(4);
                R(4) = gm_u32(R(5) + GK_CORE);
                R(0) = gm_u32(R(4) + GKC_DOWN);
                gm_set_u16(R(3) + KEY_DOWN, (uint16_t)R(0));
                R(4) = gm_u32(R(5) + GK_CORE);
                R(0) = gm_u32(R(4) + GKC_TRIG);
                gm_set_u16(R(3) + KEY_TRIG, (uint16_t)R(0));
                if (c1 != 0) {
                    BL(0x8005E114u, hle_fn_8005E4A0);
                }
            }
        }
    }
    R(0) = gm_u16(R(31) + KEY_STATUS);
    R(0) = R(0) & KS_SHAKE_WAIT;
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31); R(4) = 6; BL(0x8005E12Cu, hle_fn_8005E460);
        R(0) = 10;
        gm_set_u32(R(31) + KEY_SHAKE_WAIT, R(0));
    }
    R(3) = gm_u32(R(31) + KEY_SHAKE_WAIT);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) - 1;
        gm_set_u32(R(31) + KEY_SHAKE_WAIT, R(0));
    }
    R(4) = gm_u16(R(31) + KEY_STATUS);
    R(3) = 0;
    gm_set_u8(R(31) + KEY_SHAKE, (uint8_t)R(3));
    R(0) = R(4) & KS_NO_INPUT;
    gm_set_u8(R(31) + KEY_SHAKE_TRIG, (uint8_t)R(3));
    if (CMPS(R(0), 0) == 0 && (R(0) = R(4) & KS_FORCE_RIGHT, CMPS(R(0), 0) == 0)) {
        R(0) = R(4) & KS_DEMO;
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u16(R(31) + KEY_DEMO_SHAKE);
            gm_set_u8(R(31) + KEY_SHAKE, (uint8_t)R(0));
            gm_set_u8(R(31) + KEY_SHAKE_TRIG, (uint8_t)R(0));
        } else {
            R(0) = gm_u32(R(31) + KEY_SHAKE_WAIT);
            if (CMPS(R(0), 0) == 0) {
                R(0) = gm_u32(R(31) + KEY_REMOCON);
                R(3) = gm_u32(GAMEKEY_P);
                R(0) = R(0) << 2;
                R(3) = R(3) + R(0);
                R(3) = gm_u32(R(3) + GK_CORE);
                R(0) = gm_u8(R(3) + GKC_SHAKE);
                if (CMPS(R(0), 0) != 0) {
                    R(0) = 1;
                    gm_set_u8(R(31) + KEY_SHAKE, (uint8_t)R(0));
                    gm_set_u8(R(31) + KEY_SHAKE_TRIG, (uint8_t)R(0));
                }
            }
        }
    }
    R(0) = gm_u8(R(31) + KEY_HIPAT_READ);
    if (CMPS(R(0), 0) == 0) {
        R(0) = 0;
        gm_set_u8(R(31) + KEY_HIPAT_HOLD, (uint8_t)R(0));
        gm_set_u8(R(31) + KEY_HIPAT_COUNT, (uint8_t)R(0));
    }
    R(0) = gm_u32(R(31) + KEY_REMOCON);
    NV_R(29, 0);
    gm_set_u8(R(31) + KEY_HIPAT_READ, (uint8_t)R(29));
    R(3) = R(31);
    R(0) = (uint32_t)((int32_t)R(0) * 40);
    NV_R(30, R(31) + R(0));
    /* the jump logs, one frame on */
    for (int k = KEY_LOG_FRAMES - 2; k >= 0; k--) {
        R(0) = gm_u32(R(30) + KEY_JUMP_TRIG_LOG + 4 * k); gm_set_u32(R(30) + KEY_JUMP_TRIG_LOG + 4 * k + 4, R(0));
        R(0) = gm_u32(R(30) + KEY_JUMP_LOG + 4 * k);      gm_set_u32(R(30) + KEY_JUMP_LOG + 4 * k + 4, R(0));
    }
    BL(0x8005E27Cu, hle_fn_8005E6E0);
    gm_set_u32(R(30) + KEY_JUMP_TRIG_LOG, R(3));
    R(3) = R(31); BL(0x8005E288u, hle_fn_8005E740);
    gm_set_u32(R(30) + KEY_JUMP_LOG, R(3));
    gm_set_u16(R(31) + KEY_DEMO_TRIG, (uint16_t)R(29));
    gm_set_u16(R(31) + KEY_DEMO_SHAKE, (uint16_t)R(29));
}

/* 0x8005E2B0: dAcPyKey_c::updateEnd(): the buttons again at the end of the frame */
static void key_updateEnd(GM_CTX) {
    R(4) = gm_u32(R(3) + KEY_REMOCON);
    R(0) = 0;
    gm_set_u8(R(3) + KEY_ACTION, (uint8_t)R(0));
    if (CMPS(R(4), -1) == 0) return;
    R(0) = gm_u16(R(3) + KEY_STATUS);
    R(0) = R(0) & KS_DEMO;
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u32(GAMEKEY_P);
    R(5) = R(4) << 2;
    R(4) = R(0) + R(5);
    R(4) = gm_u32(R(4) + GK_CORE);
    R(0) = gm_u32(R(4) + GKC_DOWN);
    gm_set_u16(R(3) + KEY_DOWN, (uint16_t)R(0));
    R(0) = gm_u32(GAMEKEY_P);
    R(4) = R(0) + R(5);
    R(4) = gm_u32(R(4) + GK_CORE);
    R(0) = gm_u32(R(4) + GKC_TRIG);
    gm_set_u16(R(3) + KEY_TRIG, (uint16_t)R(0));
}

/* 0x8005E300: dAcPyKey_c::checkHipAttack(): down held alone for 4 frames */
static void key_checkHipAttack(GM_CTX) {
    I2_FN(0x8005E300u);
    NV_R(31, 1);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + KEY_HIPAT_HOLD);
    gm_set_u8(R(3) + KEY_HIPAT_READ, (uint8_t)R(31));
    if (CMPS(R(0), 0) == 0) {
        BL(0x8005E330u, hle_fn_8005E540);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 0;
            gm_set_u8(R(30) + KEY_HIPAT_HOLD, (uint8_t)R(31));
            gm_set_u8(R(30) + KEY_HIPAT_COUNT, (uint8_t)R(0));
        }
    } else {
        BL(0x8005E34Cu, hle_fn_8005E500);
        if (CMPS(R(3), 0) == 0) {
            R(0) = 0;
            gm_set_u8(R(30) + KEY_HIPAT_HOLD, (uint8_t)R(0));
        } else {
            R(3) = R(30); BL(0x8005E35Cu, hle_fn_8005E840);
            if (CMPS(R(3), 0) != 0 &&
                (R(3) = gm_u8(R(30) + KEY_HIPAT_COUNT), R(0) = R(3) + 1, gm_set_u8(R(30) + KEY_HIPAT_COUNT, (uint8_t)R(0)), R(0) = R(0) & 0xFFu, CMPU(R(0), 4) >= 0)) {
                R(3) = 1;
                return;
            }
        }
    }
    R(3) = 0;
}

/* 0x8005E3B0: dAcPyKey_c::onStatus(status) */
static void key_onStatus(GM_CTX) {
    I2_FN(0x8005E3B0u);
    R(0) = R(4) - ST_DEMO;
    NV_R(31, R(4)); NV_R(30, R(3));
    if (CMPU(R(0), 1) <= 0) {                                   /* the demo, right held */
        R(3) = R(30); BL(0x8005E41Cu, hle_fn_8005E480);
    } else if (CMPS(R(4), ST_FORCE_JUMP) == 0) {
        R(4) = ST_NO_JUMP; BL(0x8005E404u, hle_fn_8005E460);
    } else if (CMPS(R(4), ST_NO_JUMP) == 0) {
        R(4) = ST_FORCE_JUMP; BL(0x8005E410u, hle_fn_8005E460);
    } else if (CMPS(R(4), ST_NO_INPUT) == 0) {
        R(3) = R(30); BL(0x8005E41Cu, hle_fn_8005E480);
    } else if (CMPS(R(4), ST_NO_LR) == 0) {
        BL(0x8005E424u, hle_fn_8005E4A0);
    }
    R(0) = 1;
    R(3) = gm_u16(R(30) + KEY_STATUS);
    R(0) = SLW(R(0), R(31));
    R(0) = R(0) & 0xFFFFu;
    R(0) = R(3) | R(0);
    gm_set_u16(R(30) + KEY_STATUS, (uint16_t)R(0));
}

/* 0x8005E460: dAcPyKey_c::offStatus(status) */
static void key_offStatus(GM_CTX) {
    R(0) = 1;
    R(5) = gm_u16(R(3) + KEY_STATUS);
    R(0) = SLW(R(0), R(4));
    R(0) = ~R(0);
    R(0) = R(0) & 0xFFFFu;
    R(0) = R(5) & R(0);
    gm_set_u16(R(3) + KEY_STATUS, (uint16_t)R(0));
}

/* 0x8005E480: dAcPyKey_c::clearAllKey() */
static void key_clearAllKey(GM_CTX) {
    R(0) = 0;
    gm_set_u16(R(3) + KEY_DOWN, (uint16_t)R(0));
    gm_set_u16(R(3) + KEY_TRIG, (uint16_t)R(0));
    gm_set_u16(R(3) + KEY_DEMO_DOWN, (uint16_t)R(0));
    gm_set_u16(R(3) + KEY_DEMO_TRIG, (uint16_t)R(0));
    gm_set_u8(R(3) + KEY_SHAKE, (uint8_t)R(0));
    gm_set_u8(R(3) + KEY_SHAKE_TRIG, (uint8_t)R(0));
}

/* 0x8005E4A0: dAcPyKey_c::clearCrossKey() */
static void key_clearCrossKey(GM_CTX) {
    R(4) = gm_u16(R(3) + KEY_DOWN);
    R(0) = gm_u16(R(3) + KEY_TRIG);
    R(4) = R(4) & 0xFFF3u;
    CMPS(R(4), 0);
    R(0) = R(0) & 0xFFF3u;
    CMPS(R(0), 0);
    gm_set_u16(R(3) + KEY_DOWN, (uint16_t)R(4));
    gm_set_u16(R(3) + KEY_TRIG, (uint16_t)R(0));
}

/* 0x8005E4C0: dAcPyKey_c::triggerA() */
static void key_triggerA(GM_CTX) {
    R(0) = gm_u16(R(3) + KEY_TRIG);
    R(3) = R(0) & BTN_A;
}

/* 0x8005E4D0: dAcPyKey_c::buttonCross() */
static void key_buttonCross(GM_CTX) {
    R(0) = gm_u16(R(3) + KEY_DOWN);
    R(3) = R(0) & BTN_CROSS;
}

/* 0x8005E4E0: dAcPyKey_c::triggerCross() */
static void key_triggerCross(GM_CTX) {
    R(0) = gm_u16(R(3) + KEY_TRIG);
    R(3) = R(0) & BTN_CROSS;
}

/* 0x8005E4F0: dAcPyKey_c::buttonUp() */
static void key_buttonUp(GM_CTX) {
    R(0) = gm_u16(R(3) + KEY_DOWN);
    R(3) = R(0) & BTN_UP;
}

/* 0x8005E500: dAcPyKey_c::buttonDown() */
static void key_buttonDown(GM_CTX) {
    R(0) = gm_u16(R(3) + KEY_DOWN);
    R(3) = R(0) & BTN_DOWN;
}

/* 0x8005E510: dAcPyKey_c::buttonLeft() */
static void key_buttonLeft(GM_CTX) {
    R(0) = gm_u16(R(3) + KEY_DOWN);
    R(3) = R(0) & BTN_LEFT;
}

/* 0x8005E520: dAcPyKey_c::buttonRight() */
static void key_buttonRight(GM_CTX) {
    R(0) = gm_u16(R(3) + KEY_DOWN);
    R(3) = R(0) & BTN_RIGHT;
}

/* 0x8005E530: dAcPyKey_c::triggerUp() */
static void key_triggerUp(GM_CTX) {
    R(0) = gm_u16(R(3) + KEY_TRIG);
    R(3) = R(0) & BTN_UP;
}

/* 0x8005E540: dAcPyKey_c::triggerDown() */
static void key_triggerDown(GM_CTX) {
    R(0) = gm_u16(R(3) + KEY_TRIG);
    R(3) = R(0) & BTN_DOWN;
}

/* 0x8005E550: dAcPyKey_c::triggerLeft() */
static void key_triggerLeft(GM_CTX) {
    R(0) = gm_u16(R(3) + KEY_TRIG);
    R(3) = R(0) & BTN_LEFT;
}

/* 0x8005E560: dAcPyKey_c::triggerRight() */
static void key_triggerRight(GM_CTX) {
    R(0) = gm_u16(R(3) + KEY_TRIG);
    R(3) = R(0) & BTN_RIGHT;
}

/* 0x8005E570: dAcPyKey_c::triggerTwo() */
static void key_triggerTwo(GM_CTX) {
    R(0) = gm_u16(R(3) + KEY_TRIG);
    R(3) = R(0) & BTN_2;
}

/* 0x8005E580: dAcPyKey_c::buttonTwo() */
static void key_buttonTwo(GM_CTX) {
    R(0) = gm_u16(R(3) + KEY_DOWN);
    R(3) = R(0) & BTN_2;
}

/* 0x8005E590: dAcPyKey_c::triggerOne(): 1, or B with a Nunchuk */
static void key_triggerOne(GM_CTX) {
    R(0) = gm_u32(R(3) + KEY_REMOCON);
    R(4) = gm_u32(GAMEKEY_P);
    R(0) = R(0) << 2;
    R(4) = R(4) + R(0);
    R(4) = gm_u32(R(4) + GK_CORE);
    R(0) = gm_u32(R(4) + GKC_EXT);
    if (CMPS(R(0), 1) != 0) {
        R(0) = gm_u16(R(3) + KEY_TRIG);
        R(3) = R(0) & BTN_1;
    } else {
        R(0) = gm_u16(R(3) + KEY_TRIG);
        R(3) = R(0) & BTN_B;
    }
}

/* 0x8005E5D0: dAcPyKey_c::buttonOne(): 1, or B with a Nunchuk */
static void key_buttonOne(GM_CTX) {
    R(0) = gm_u32(R(3) + KEY_REMOCON);
    R(4) = gm_u32(GAMEKEY_P);
    R(0) = R(0) << 2;
    R(4) = R(4) + R(0);
    R(4) = gm_u32(R(4) + GK_CORE);
    R(0) = gm_u32(R(4) + GKC_EXT);
    if (CMPS(R(0), 1) != 0) {
        R(0) = gm_u16(R(3) + KEY_DOWN);
        R(3) = R(0) & BTN_1;
    } else {
        R(0) = gm_u16(R(3) + KEY_DOWN);
        R(3) = R(0) & BTN_B;
    }
}

/* 0x8005E610: dAcPyKey_c::buttonDush() */
static void key_buttonDush(GM_CTX) {
    R(0) = gm_u16(R(3) + KEY_DOWN);
    R(3) = R(0) & BTN_1;
}

/* 0x8005E620: dAcPyKey_c::triggerAttack() */
static void key_triggerAttack(GM_CTX) {
    hle_fn_8005E590(ctx, base);
}

/* 0x8005E630: dAcPyKey_c::triggerEat() */
static void key_triggerEat(GM_CTX) {
    I2_FN(0x8005E630u);
    NV_R(31, R(3));
    BL(0x8005E648u, hle_fn_8005E590);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(0) = 1;
        gm_set_u8(R(31) + KEY_ACTION, (uint8_t)R(0));
        R(3) = 1;
    }
}

/* 0x8005E680: dAcPyKey_c::buttonCarry() */
static void key_buttonCarry(GM_CTX) {
    hle_fn_8005E5D0(ctx, base);
}

/* 0x8005E690: dAcPyKey_c::triggerFire() */
static void key_triggerFire(GM_CTX) {
    I2_FN(0x8005E690u);
    NV_R(31, R(3));
    BL(0x8005E6A8u, hle_fn_8005E590);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(0) = 1;
        gm_set_u8(R(31) + KEY_ACTION, (uint8_t)R(0));
        R(3) = 1;
    }
}

/* 0x8005E6E0: dAcPyKey_c::triggerJumpBase() */
static void key_triggerJumpBase(GM_CTX) {
    hle_fn_8005E570(ctx, base);
}

/* 0x8005E6F0: dAcPyKey_c::triggerJump() */
static void key_triggerJump(GM_CTX) {
    I2_FN(0x8005E6F0u);
    NV_R(31, R(3));
    BL(0x8005E708u, hle_fn_8005E6E0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(0) = 1;
        gm_set_u8(R(31) + KEY_ACTION, (uint8_t)R(0));
        R(3) = 1;
    }
}

/* 0x8005E740: dAcPyKey_c::buttonJump(): forced on or off by the status */
static void key_buttonJump(GM_CTX) {
    R(4) = gm_u16(R(3) + KEY_STATUS);
    R(0) = R(4) & KS_FORCE_JUMP;
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
    } else {
        R(0) = R(4) & KS_NO_JUMP;
        if (CMPS(R(0), 0) == 0) {
            hle_fn_8005E580(ctx, base);
        } else {
            R(3) = 0;
        }
    }
}

/* 0x8005E770: dAcPyKey_c::buttonYoshiJump() */
static void key_buttonYoshiJump(GM_CTX) {
    hle_fn_8005E580(ctx, base);
}

/* ---- the addresses the functions below use (names from the symbols; constants by value) */
#define D_80427C80                  0x80427C80u /* (sdata, by use) (r13 -31232) */

/* 0x8005E780: (by use) dAcPyKey_c: its byte at + 23 */
static void key_u8_23(GM_CTX) {
    R(3) = gm_u8(R(3) + 23);
}

/* 0x8005E790: dAcPyKey_c::clearShakeJump() */
static void key_clearShakeJump(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + KEY_SHAKE_TRIG, (uint8_t)R(0));
    gm_set_u8(R(3) + KEY_SHAKE, (uint8_t)R(0));
}

/* 0x8005E7A0: dAcPyKey_c::buttonWalk(direction): 0 right, 1 left */
static void key_buttonWalk(GM_CTX) {
    I2_FN(0x8005E7A0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x8005E7C0u, hle_fn_8005E520);
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(31), 0) != 0) {
            R(0) = 0;
            gm_set_u32(R(31), R(0));
        }
        R(3) = 1;
    } else {
        R(3) = R(30); BL(0x8005E7E8u, hle_fn_8005E510);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
        } else {
            if (CMPS(R(31), 0) != 0) {
                R(0) = 1;
                gm_set_u32(R(31), R(0));
            }
            R(3) = 1;
        }
    }
}

/* 0x8005E830: dAcPyKey_c::buttonCrouch() */
static void key_buttonCrouch(GM_CTX) {
    hle_fn_8005E500(ctx, base);
}

/* 0x8005E840: dAcPyKey_c::buttonHipAttack() */
static void key_buttonHipAttack(GM_CTX) {
    I2_FN(0x8005E840u);
    NV_R(31, R(3));
    BL(0x8005E858u, hle_fn_8005E4D0);
    R(0) = R(3) & 0xEu;
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0;
    } else {
        R(3) = R(31); BL(0x8005E870u, hle_fn_8005E500);
    }
}

/* 0x8005E890: dAcPyKey_c::buttonDoor() */
static void key_buttonDoor(GM_CTX) {
    R(0) = gm_u16(R(3) + KEY_DOWN);
    R(0) = R(0) & BTN_LR;
    if (CMPS(R(0), 0) == 0) {
        hle_fn_8005E4F0(ctx, base);
    } else {
        R(3) = 0;
    }
}

/* 0x8005E8B0: dAcPyKey_c::triggerJumpBuf(n): a jump press in the last n frames */
static void key_triggerJumpBuf(GM_CTX) {
    R(0) = gm_u32(R(3) + KEY_REMOCON);
    if (CMPS(R(0), -1) == 0) {
        R(3) = 0;
        return;
    }
    if (CMPS(R(4), 10) > 0) {
        R(4) = 10;
    }
    R(0) = (uint32_t)((int32_t)R(0) * 40);
    R(3) = R(3) + R(0);
    R(3) = R(3) + KEY_JUMP_TRIG_LOG;
    ctx->ctr = R(4);
    if (CMPS(R(4), 0) > 0) {
        for (;;) {
            R(0) = gm_u32(R(3));
            if (CMPS(R(0), 0) != 0) {
                R(3) = 1;
                return;
            }
            R(3) = R(3) + 4;
            if (--ctx->ctr == 0) break;
            GM_LOOP();
        }
    }
    R(3) = 0;
}

/* 0x8005E910: dAcPyKey_c::onDemoButton(buttons) */
static void key_onDemoButton(GM_CTX) {
    R(0) = gm_u16(R(3) + KEY_STATUS);
    R(0) = R(0) & KS_DEMO;
    if (CMPS(R(0), 0) != 0) {
        R(5) = gm_u16(R(3) + KEY_DEMO_DOWN);
        R(0) = R(4) & 0xFFFFu;
        R(0) = R(5) | R(0);
        gm_set_u16(R(3) + KEY_DEMO_DOWN, (uint16_t)R(0));
    }
}

/* 0x8005E930: dAcPyKey_c::offDemoButton(buttons) */
static void key_offDemoButton(GM_CTX) {
    R(0) = gm_u16(R(3) + KEY_STATUS);
    R(0) = R(0) & KS_DEMO;
    if (CMPS(R(0), 0) != 0) {
        R(0) = ~R(4);
        R(4) = gm_u16(R(3) + KEY_DEMO_DOWN);
        R(0) = R(0) & 0xFFFFu;
        R(0) = R(4) & R(0);
        gm_set_u16(R(3) + KEY_DEMO_DOWN, (uint16_t)R(0));
    }
}

/* 0x8005E960: dAcPyKey_c::onDemoTrigger(buttons) */
static void key_onDemoTrigger(GM_CTX) {
    R(0) = gm_u16(R(3) + KEY_STATUS);
    R(0) = R(0) & KS_DEMO;
    if (CMPS(R(0), 0) != 0) {
        R(5) = gm_u16(R(3) + KEY_DEMO_TRIG);
        R(0) = R(4) & 0xFFFFu;
        R(0) = R(5) | R(0);
        gm_set_u16(R(3) + KEY_DEMO_TRIG, (uint16_t)R(0));
    }
}

/* 0x8005E980: dAcPyKey_c::onDemoShake() */
static void key_onDemoShake(GM_CTX) {
    R(0) = gm_u16(R(3) + KEY_STATUS);
    R(0) = R(0) & KS_DEMO;
    if (CMPS(R(0), 0) != 0) {
        R(0) = 1;
        gm_set_u16(R(3) + KEY_DEMO_SHAKE, (uint16_t)R(0));
    }
}

/* ================================================================== daPyMng_c's unit: its static init */
/* 0x80061310: daPyMng_c's static init: four static objects of its .bss and their destructors (the last: dPyEffectMng_c) */
static void pym_sinit(GM_CTX) {
    I2_FN(0x80061310u);
    NV_R(31, PYM_BSS);
    R(3) = R(31) + 208; BL(0x80061330u, hle_fn_8005B3A0);
    R(3) = R(31) + 208; R(4) = PYM_DTOR_1; R(5) = R(31) + 192; BL(0x80061344u, __register_global_object_802DC780);
    R(3) = R(31) + 372; BL(0x8006134Cu, hle_fn_800CE800);
    R(3) = R(31) + 372; R(4) = PYM_DTOR_2; R(5) = R(31) + 360; BL(0x80061360u, __register_global_object_802DC780);
    R(3) = R(31) + 480; BL(0x80061368u, hle_fn_800690F0);
    R(3) = R(31) + 480; R(4) = PYM_DTOR_3; R(5) = R(31) + 464; BL(0x8006137Cu, __register_global_object_802DC780);
    R(3) = R(31) + 580; BL(0x80061384u, hle_fn_800D2C20);
    R(3) = R(31) + 580; R(4) = EM_DTOR; R(5) = R(31) + 568; BL(0x80061398u, __register_global_object_802DC780);
}

/* ================================================================== dMarioMdl_c, Mario's and Luigi's model */
/* 0x800CA060: dMarioMdl_c::dMarioMdl_c(type) */
static void mar_ctor(GM_CTX) {
    I2_FN(0x800CA060u);
    NV_R(30, R(3));
    BL(0x800CA07Cu, hle_fn_800D2DD0);
    NV_R(31, 0);
    R(3) = VT_MARIO_MDL;
    gm_set_u32(R(30) + PM_VTABLE, R(3));
    R(3) = R(30) + PM_CAPS;
    R(4) = SMDL_CTOR;
    gm_set_u32(R(30) + PM_S_2084, R(31));
    R(5) = SMDL_DTOR; R(6) = 12; R(7) = 2; BL(0x800CA0B0u, __construct_array_802DC9A0);
    gm_set_u32(R(30) + PM_2116, R(31));
    R(3) = VT_BANM;
    gm_set_u32(R(30) + PM_CAP_TEX, R(3));
    R(3) = R(30) + PM_2124;
    gm_set_u32(R(30) + PM_2120, R(31));
    BL(0x800CA0CCu, hle___ct__12mAllocator_cFv);
    R(4) = gm_u8(R(30) + PM_TYPE);
    R(0) = 16;
    R(4) = (uint32_t)((int32_t)R(4) * 56);
    R(3) = MAR_NAMES;
    R(5) = VT_ANM_TEX_PAT;
    gm_set_u32(R(30) + PM_CAP_TEX, R(5));
    R(4) = R(3) + R(4);
    gm_set_u32(R(30) + PM_S_2152, R(31));
    R(3) = R(30);
    gm_set_u32(R(30) + PM_HEAD_TYPE, R(31));
    gm_set_u32(R(30) + PM_CAP_NO, R(31));
    gm_set_u32(R(30) + PM_NAMES, R(4));
    gm_set_u32(R(30) + PM_HEAD_JOINT, R(0));
}

/* 0x800CA120: dMarioMdl_c::~dMarioMdl_c (deleting) */
static void mar_dtor(GM_CTX) {
    I2_FN(0x800CA120u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(4) = (uint32_t)-1; R(3) = R(3) + PM_CAP_TEX; BL(0x800CA150u, hle___dt__Q23m3d11anmTexPat_cFv);
        R(3) = R(30) + PM_CAPS; R(4) = SMDL_DTOR; R(5) = 12; R(6) = 2; BL(0x800CA168u, __destroy_arr_802DCA98);
        R(3) = R(30); R(4) = 0; BL(0x800CA174u, hle_fn_800D30E0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30); BL(0x800CA184u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x800CA1A0: dMarioMdl_c::initialize */
static void mar_initialize(GM_CTX) {
    I2_FN(0x800CA1A0u);
    NV_R(31, R(3));
    BL(0x800CA1B8u, hle_fn_800D3280);
    R(3) = R(31); R(4) = 0; BL(0x800CA1C4u, hle_setHeadID__11dMarioMdl_cFQ211dMarioMdl_c10HeadType_e);
}

/* 0x800CA1E0: dMarioMdl_c::(slot 188): the head's, the body's and the cap's texture animations, the caps */
static void mar_createAnm(GM_CTX) {
    SAVEGPR_FN(0x800CA1E0u, 80);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x800CA1FCu, hle_fn_800D3380);
    R(3) = R(31) + PM_RES_MDL; R(4) = STR_PH_WAIT_M; BL(0x800CA208u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    R(4) = gm_u32(R(31) + PM_NAMES);
    NV_R(30, R(3));
    R(3) = R(31) + PM_RES_MDL; R(4) = gm_u32(R(4) + RN_HEAD); BL(0x800CA21Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 48, R(3));
    R(3) = R(31) + PM_HEAD_TEX;
    R(4) = sp + 48;
    R(5) = sp + 44;
    gm_set_u32(sp + 44, R(30));
    R(6) = R(31) + PM_HEAP;
    R(7) = 0;
    R(8) = 2; BL(0x800CA240u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(4) = gm_u32(R(31) + PM_NAMES);
    R(3) = R(31) + PM_RES_MDL; R(4) = gm_u32(R(4) + RN_HEAD_P); BL(0x800CA250u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 40, R(3));
    R(3) = R(31) + PM_HEAD_TEX_3;
    R(4) = sp + 40;
    R(5) = sp + 36;
    gm_set_u32(sp + 36, R(30));
    R(6) = R(31) + PM_HEAP;
    R(7) = 0;
    R(8) = 2; BL(0x800CA274u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(4) = gm_u32(R(31) + PM_NAMES);
    R(3) = R(31) + PM_RES_MDL; R(4) = gm_u32(R(4) + RN_HEAD_M); BL(0x800CA284u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 32, R(3));
    R(3) = R(31) + PM_HEAD_TEX_2;
    R(4) = sp + 32;
    R(5) = sp + 28;
    gm_set_u32(sp + 28, R(30));
    R(6) = R(31) + PM_HEAP;
    R(7) = 0;
    R(8) = 2; BL(0x800CA2A8u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(4) = gm_u32(R(31) + PM_NAMES);
    R(3) = R(31) + PM_RES_MDL; R(4) = gm_u32(R(4) + RN_BODY); BL(0x800CA2B8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    NV_R(30, R(3));
    R(3) = R(31) + PM_RES_MDL; R(4) = STR_PB_SWITCH; BL(0x800CA2CCu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    R(3) = R(31) + PM_BODY_TEX;
    R(4) = sp + 24;
    R(5) = sp + 20;
    gm_set_u32(sp + 24, R(30));
    R(6) = R(31) + PM_HEAP;
    R(7) = 0;
    R(8) = 1; BL(0x800CA2F0u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    NV_R(28, R(31) + PM_CAPS);
    NV_R(30, MAR_CAP_NAMES);
    NV_R(27, 0);
    NV_R(29, 0);
    for (;;) {
        R(0) = gm_u8(R(31) + PM_TYPE);
        R(3) = R(31) + PM_RES_MDL;
        R(0) = R(0) << 3;
        R(0) = R(29) + R(0);
        R(4) = gm_u32(R(30) + R(0)); BL(0x800CA31Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 16, R(3));
        R(3) = R(28); R(4) = sp + 16; R(5) = R(31) + PM_HEAP; R(6) = 2147; R(7) = 1; R(8) = 0; BL(0x800CA33Cu, hle_fn_8016A3A0);
        R(3) = R(31); R(4) = R(28); BL(0x800CA348u, hle_fn_800D5B90);
        NV_R(27, R(27) + 1);
        NV_R(28, R(28) + 12);
        NV_R(29, R(29) + 4);
        if (CMPS(R(27), 2) >= 0) break;
        GM_LOOP();
    }
    R(0) = gm_u32(R(31) + PM_MDL_NO);
    R(3) = 0;
    if (CMPS(R(0), 1) == 0) {
        R(3) = 1;
    }
    R(0) = gm_u8(R(31) + PM_TYPE);
    R(4) = R(3) << 2;
    R(3) = R(31) + PM_RES_MDL;
    R(5) = MAR_CAP_NAMES;
    R(0) = R(0) << 3;
    R(0) = R(5) + R(0);
    R(4) = gm_u32(R(4) + R(0)); BL(0x800CA394u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    NV_R(30, R(3));
    R(3) = R(31) + PM_RES_MDL; R(4) = STR_PC_SWITCH; BL(0x800CA3A8u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + PM_CAP_TEX;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(30));
    R(6) = R(31) + PM_HEAP;
    R(7) = 0;
    R(8) = 1; BL(0x800CA3CCu, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
}

/* 0x800CA3F0: dMarioMdl_c::_calc: the base's, the cap in the hand (which side of the head is drawn by the head type) */
static void mar_calc(GM_CTX) {
    I2_FN(0x800CA3F0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x800CA408u, hle_fn_800D36E0);
    R(3) = gm_u32(R(31) + PM_MDL_NO);
    if (CMPS(R(3), 0) == 0 || CMPS(R(3), 1) == 0) {
        R(0) = gm_u32(R(31) + PM_HEAD_TYPE);
        if (CMPS(R(0), 0) != 0) {
            R(0) = R(3) << 7;
            R(4) = 2;
            R(3) = R(31) + R(0);
            R(5) = 2; R(3) = R(3) + PM_HEADS; BL(0x800CA478u, hle_SetCullModeForMaterial__FPQ23m3d5mdl_ciUi);
            R(0) = gm_u32(R(31) + PM_MDL_NO);
            R(4) = 3;
            R(5) = 3;
            R(0) = R(0) << 7;
            R(3) = R(31) + R(0); R(3) = R(3) + PM_HEADS; BL(0x800CA494u, hle_SetCullModeForMaterial__FPQ23m3d5mdl_ciUi);
        } else {
            R(0) = R(3) << 7;
            R(4) = 2;
            R(3) = R(31) + R(0);
            R(5) = 3; R(3) = R(3) + PM_HEADS; BL(0x800CA440u, hle_SetCullModeForMaterial__FPQ23m3d5mdl_ciUi);
            R(0) = gm_u32(R(31) + PM_MDL_NO);
            R(4) = 3;
            R(5) = 2;
            R(0) = R(0) << 7;
            R(3) = R(31) + R(0); R(3) = R(3) + PM_HEADS; BL(0x800CA45Cu, hle_SetCullModeForMaterial__FPQ23m3d5mdl_ciUi);
        }
    }
    R(3) = R(31); R(4) = sp + 8; R(5) = 15; VCALL(0x800CA4B0u, R(31), 0, VT_PM_JOINT_MTX);
    R(0) = gm_u32(R(31) + PM_CAP_NO);
    R(4) = sp + 8;
    R(0) = (uint32_t)((int32_t)R(0) * 12);
    R(3) = R(31) + R(0); R(3) = R(3) + PM_CAPS; BL(0x800CA4C8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(0) = gm_u32(R(31) + PM_CAP_NO);
    R(4) = 0;
    R(0) = (uint32_t)((int32_t)R(0) * 12);
    R(3) = R(31) + R(0); R(3) = R(3) + PM_CAPS; BL(0x800CA4E0u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x800CA500: dMarioMdl_c::play */
static void mar_play(GM_CTX) {
    I2_FN(0x800CA500u);
    NV_R(31, R(3));
    BL(0x800CA518u, hle_fn_800D38A0);
    R(0) = gm_u32(R(31) + PM_CAP_NO);
    R(0) = (uint32_t)((int32_t)R(0) * 12);
    R(3) = R(31) + R(0); R(3) = R(3) + PM_CAPS; VCALL(0x800CA534u, R(3), 0, VT_M3_ENTRY);
}

/* 0x800CA550: dMarioMdl_c::draw: the cap when it is off the head */
static void mar_draw(GM_CTX) {
    I2_FN(0x800CA550u);
    NV_R(31, R(3));
    BL(0x800CA568u, hle_fn_800D3A30);
    R(0) = gm_u32(R(31) + PM_FLAGS2);
    R(0) = R(0) & MF2_CAP_OFF;
    if (CMPS(R(0), 0) == 0) return;
    R(0) = gm_u32(R(31) + PM_CAP_NO);
    R(0) = (uint32_t)((int32_t)R(0) * 12);
    R(3) = R(31) + R(0); R(3) = R(3) + PM_CAPS; VCALL(0x800CA590u, R(3), 0, VT_M3_PLAY);
    R(0) = gm_u32(R(31) + PM_CAP_NO);
    R(3) = R(31);
    R(0) = (uint32_t)((int32_t)R(0) * 12);
    R(4) = R(31) + R(0); R(4) = R(4) + PM_CAPS; BL(0x800CA5A8u, hle_fn_800D5B90);
}

/* 0x800CA5C0: dMarioMdl_c::setColorType: the switch textures of the head, the body and the cap */
static void mar_setColorType(GM_CTX) {
    I2_FN(0x800CA5C0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, MAR_STRINGS);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + PM_COLOR);
    if (CMPU(R(0), R(4)) == 0) return;
    R(0) = gm_u32(R(3) + PM_MDL_NO);
    if (CMPS(R(0), 0) != 0 && CMPS(R(0), 1) != 0) return;
    gm_set_u8(R(3) + PM_COLOR, (uint8_t)R(4));
    LFS(31, F_0_MAR);
    if (CMPU(R(4), 1) == 0) {
        LFS(31, F_1_MAR);
    } else if (CMPU(R(4), 2) == 0) {
        LFS(31, F_2_MAR);
    }
    R(3) = R(3) + PM_RES_MDL; R(4) = R(31) + 264; BL(0x800CA638u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    R(3) = R(30) + PM_HEAD_TEX;
    R(4) = R(30) + PM_HEADS; R(5) = sp + 16; R(6) = 0; R(7) = 4; BL(0x800CA654u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    LFS(1, F_0_MAR);
    R(3) = R(30) + PM_HEAD_TEX; R(4) = 0; BL(0x800CA664u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    FMR(1, 31);
    R(3) = R(30) + PM_HEAD_TEX; R(4) = 0; BL(0x800CA674u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(30) + PM_HEADS; R(4) = R(30) + PM_HEAD_TEX; VCALL(0x800CA68Cu, R(30), PM_HEADS, VT_M3_SET_ANM);
    R(3) = R(30) + PM_RES_MDL; R(4) = STR_PB_SWITCH; BL(0x800CA698u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(30); VCALL(0x800CA6B0u, R(30), 0, VT_PM_BODY_MDL);
    R(4) = R(3);
    R(3) = R(30) + PM_BODY_TEX; R(5) = sp + 12; R(6) = 0; R(7) = 4; BL(0x800CA6C8u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    LFS(1, F_0_MAR);
    R(3) = R(30) + PM_BODY_TEX; R(4) = 0; BL(0x800CA6D8u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    FMR(1, 31);
    R(3) = R(30) + PM_BODY_TEX; R(4) = 0; BL(0x800CA6E8u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(30); VCALL(0x800CA6FCu, R(30), 0, VT_PM_BODY_MDL);
    R(4) = R(30) + PM_BODY_TEX; VCALL(0x800CA710u, R(3), 0, VT_M3_SET_ANM);
    R(3) = R(30) + PM_RES_MDL; R(4) = STR_PC_SWITCH; BL(0x800CA71Cu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + PM_CAP_TEX;
    R(4) = R(30) + PM_CAPS; R(5) = sp + 8; R(6) = 0; R(7) = 4; BL(0x800CA738u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    LFS(1, F_0_MAR);
    R(3) = R(30) + PM_CAP_TEX; R(4) = 0; BL(0x800CA748u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    FMR(1, 31);
    R(3) = R(30) + PM_CAP_TEX; R(4) = 0; BL(0x800CA758u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(30) + PM_CAPS; R(4) = R(30) + PM_CAP_TEX; VCALL(0x800CA770u, R(30), PM_CAPS, VT_M3_SET_ANM);
}

/* 0x800CA790: dMarioMdl_c::(slot 128): the base's */
static void mar_setTexAnm(GM_CTX) {
    hle_fn_800D3BF0(ctx, base);
}

/* Luigi's own animations: the name by the animation (an index into mar_lb_anms, -1: none), the
   compares as the compiler ordered them */
enum { LB_WAIT, LB_WALK, LB_RUN, LB_WAIT_L, LB_WAIT_R, LB_WAIT_R3, LB_WAIT_L3, LB_SLOPE_L2, LB_SLOPE_R2, LB_ENDING };
static const struct { uint32_t ra; gptr name; } mar_lb_anms[] = {
    { 0x800CA880u, STR_LB_WAIT }, { 0x800CA898u, STR_LB_WALK }, { 0x800CA8B0u, STR_LB_RUN },
    { 0x800CA8C8u, MAR_STRINGS + 276 }, { 0x800CA8E0u, MAR_STRINGS + 288 }, { 0x800CA8F8u, MAR_STRINGS + 300 },   /* LB_waitL, LB_waitR, LB_waitR3 */
    { 0x800CA910u, MAR_STRINGS + 312 }, { 0x800CA928u, MAR_STRINGS + 328 }, { 0x800CA940u, MAR_STRINGS + 344 },   /* LB_waitL3, LB_slope_waitL2, LB_slope_waitR2 */
    { 0x800CA958u, MAR_STRINGS + 360 },                                                                           /* LB_ending_wait */
};
static int mar_lb_anm(GM_CTX, uint32_t id) {
    if (CMPS(id, ANM_WAIT_L_2) == 0) return LB_WAIT_L;
    if (CR_LT) {
        if (CMPS(id, ANM_WAIT_L) == 0) return LB_WAIT_L;
        if (CR_GT) return CMPS(id, ANM_WAIT_R_2) >= 0 || CMPS(id, ANM_WAIT_R + 1) < 0 ? LB_WAIT_R : -1;
        if (CMPS(id, ANM_WALK) == 0) return LB_WALK;
        if (CR_GT) return CMPS(id, ANM_RUN + 1) < 0 ? LB_RUN : -1;
        return CMPS(id, ANM_WAIT) >= 0 ? LB_WAIT : -1;
    }
    if (CMPS(id, ANM_SLOPE_WAIT_R2) == 0) return LB_SLOPE_R2;
    if (CR_GT) return CMPS(id, ANM_ENDING_WAIT) == 0 ? LB_ENDING : -1;
    if (CMPS(id, ANM_WAIT_L3) == 0) return LB_WAIT_L3;
    if (CR_LT) return LB_WAIT_R3;
    return CMPS(id, ANM_SLOPE_WAIT_L2) >= 0 ? LB_SLOPE_L2 : -1;
}
/* 0x800CA7A0: dMarioMdl_c::setPersonalAnm: Luigi's own animations (LB_*) */
static void mar_setPersonalAnm(GM_CTX) {
    SAVEGPR_FN(0x800CA7A0u, 64);
    const gptr sp = gm_frame_sp;
    NV_R(27, R(3)); NV_R(28, R(4)); NV_R(29, R(5)); NV_R(30, R(6)); NV_R(31, MAR_STRINGS);
    BL(0x800CA7D0u, hle_fn_800D3EF0);                           /* (the base's) */
    if (CMPS(R(3), 0) != 0) { R(3) = 1; return; }
    R(0) = gm_u8(R(27) + PM_TYPE);
    R(3) = 0;
    if (CMPU(R(0), MDL_LUIGI) != 0) { R(3) = 0; return; }
    const int k = mar_lb_anm(GM_PASS, R(28));
    if (k >= 0) { R(3) = sp + 8; R(4) = mar_lb_anms[k].name; R(5) = 32; BL(mar_lb_anms[k].ra, strncpy_802E19F8); R(3) = 1; }
    if (CMPS(R(3), 0) == 0) { R(3) = 0; return; }
    R(3) = R(27) + PM_RES_ANM_P; R(4) = sp + 8; BL(0x800CA970u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29), R(3));
    if (CMPS(R(30), 0) == 0) {
        R(0) = gm_u32(R(27) + PM_FLAGS);
        R(0) = R(0) | AF_PERSONAL;
        gm_set_u32(R(27) + PM_FLAGS, R(0));
    }
    R(0) = gm_u32(R(27) + PM_BODY_FLAGS);
    R(3) = 1;
    R(0) = R(0) | AF_PERSONAL;
    gm_set_u32(R(27) + PM_BODY_FLAGS, R(0));
}

/* 0x800CA9C0: dMarioMdl_c::(slot 176): the cap of the model */
static void mar_changeModel(GM_CTX) {
    I2_FN(0x800CA9C0u);
    NV_R(31, R(3));
    BL(0x800CA9D8u, hle_fn_800D4660);
    R(0) = gm_u32(R(31) + PM_MDL_NO);
    if (CMPS(R(0), 1) != 0) {
        R(0) = 0;
        gm_set_u32(R(31) + PM_CAP_NO, R(0));
    } else {
        R(0) = 1;
        gm_set_u32(R(31) + PM_CAP_NO, R(0));
    }
}

/* 0x800CAA10: dMarioMdl_c::setHeadID(type): the cap on or off */
static void mar_setHeadID(GM_CTX) {
    R(0) = gm_u32(PY_BONUS_NO_CAP);
    if (CMPS(R(0), 0) != 0 && (R(0) = gm_u8(R(3) + PM_TYPE), CMPS(R(0), 0) == 0)) {
        R(0) = gm_u32(R(3) + PM_FLAGS2);
        R(4) = 1;
        gm_set_u32(R(3) + PM_HEAD_TYPE, R(4));
        R(0) = R(0) & ~MF2_CAP_OFF;
        gm_set_u32(R(3) + PM_FLAGS2, R(0));
    } else {
        gm_set_u32(R(3) + PM_HEAD_TYPE, R(4));
        if (CMPS(R(4), 1) != 0) {
            R(0) = gm_u32(R(3) + PM_FLAGS2);
            R(0) = R(0) & ~MF2_CAP_OFF;
            gm_set_u32(R(3) + PM_FLAGS2, R(0));
        } else {
            R(0) = gm_u32(R(3) + PM_FLAGS2);
            R(0) = R(0) | MF2_CAP_OFF;
            gm_set_u32(R(3) + PM_FLAGS2, R(0));
        }
    }
}

/* 0x800CAA70: dMarioMdl_c::(slot 184): the joints' scale by the type, the model and the animation */
static void mar_getBodyScale(GM_CTX) {
    R(5) = gm_u32(R(3) + PM_FLAGS);
    R(6) = gm_u32(R(3) + PM_MDL_NO);
    R(4) = MAR_NAMES;
    R(0) = R(5) & AF_PENGUIN;
    if (CMPS(R(0), 0) != 0 || (R(0) = R(5) & AF_MINI, CMPS(R(0), 0) != 0)) {
        R(6) = 0;
    }
    R(0) = gm_u8(R(3) + PM_TYPE);
    if (CMPS(R(0), 0) != 0) {
        R(0) = R(5) & AF_PERSONAL;
        if (CMPS(R(0), 0) == 0) {
            R(6) = R(6) << 2;
            R(3) = R(4) + 160;
            LFS(1, R(3) + R(6));
        } else {
            R(6) = R(6) << 2;
            R(3) = R(4) + 176;
            LFS(1, R(3) + R(6));
        }
        R(0) = R(5) & AF_PROPEL;
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(4) + 192;
            LFS(0, R(3) + R(6));
            FS(1, F(1) + F(0));
        }
    } else {
        R(0) = R(5) & AF_PROPEL;
        const int c1 = CMPS(R(0), 0);
        R(3) = R(4) + 128;
        R(0) = R(6) << 2;
        LFS(1, R(3) + R(0));
        if (c1 != 0) {
            R(3) = R(4) + 144;
            LFS(0, R(3) + R(0));
            FS(1, F(1) + F(0));
        }
    }
}

/* 0x800CAB00: dMarioMdl_c::updateBonusCap */
static void mar_updateBonusCap(GM_CTX) {
    R(4) = 0; hle_setHeadID__11dMarioMdl_cFQ211dMarioMdl_c10HeadType_e(ctx, base);
}

/* ================================================================== the light masks' shapes (daMask_c): quad, circle, beam (StageActorLight in Newer's names) */
/* 0x800CAB10: (by use) a mask texture by its number */
static void lm_get_tex(GM_CTX) {
    R(6) = gm_u32(RES_MNG_P);
    R(0) = R(3) << 2;
    R(4) = STR_MASK;
    R(5) = MASK_TEX_NAMES; R(3) = R(6) + 4; R(5) = gm_u32(R(5) + R(0)); hle__Z19RetrieveFileFromArcPvPcS0_(ctx, base);
}

/* 0x800CAB30: (by use) the triangle fan of a circle: center, points, texture coordinates */
static void lm_fan_draw(GM_CTX) {
    SAVEGPR_FN(0x800CAB30u, 64);
    const gptr sp = gm_frame_sp;
    R(7) = R(5) ^ 0x80000000u;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 24, R(0));
    NV_R(26, R(3));
    FU(2) = ld64(base, D_INT_BIAS);
    NV_R(27, R(4));
    gm_set_u32(sp + 28, R(7));
    R(0) = R(5) + 1;
    NV_R(28, R(5));
    LFS(0, F_360);
    FU(1) = ld64(base, sp + 24);
    NV_R(29, R(6));
    LFS(31, F_0_LM);
    R(5) = R(0) & 0xFFFFu;
    FS(1, F(1) - F(2));
    LFS(30, F_0_5);
    R(3) = 160;
    R(4) = 0;
    FS(27, F(0) / F(1));
    BL(0x800CABBCu, GXBegin_801C5570);
    LFS(2, R(26) + 8);
    R(3) = 0xCC010000u;
    LFS(1, R(26) + 4);
    LFS(0, R(26));
    STFS(GX_FIFO, 0);
    STFS(GX_FIFO, 1);
    STFS(GX_FIFO, 2);
    if (CMPS(R(29), 0) != 0) {
        LFS(0, F_0_5);
        STFS(GX_FIFO, 0);
        LFS(0, F_0_5);
        STFS(GX_FIFO, 0);
    }
    LFS(28, F_0_7111111);
    NV_R(30, 0);
    LFS(29, F_0_5);
    NV_R(31, 0xCC010000u);
    for (;;) {
        if (CMPS(R(30), R(28)) >= 0) return;
        GM_LOOP();
        LFS(1, R(26) + 8);
        LFS(0, R(27));
        STFS(GX_FIFO, 0);
        LFS(0, R(27) + 4);
        STFS(GX_FIFO, 0);
        STFS(GX_FIFO, 1);
        if (CMPS(R(29), 0) != 0) {
            FS(1, F(28) * F(31));
            BL(0x800CAC2Cu, hle_CosFIdx__Q24nw4r4mathFf);
            FS(0, F(30) * F(1));
            FS(1, F(28) * F(31));
            FS(0, F(29) + F(0));
            STFS(sp + 8, 0);
            BL(0x800CAC40u, hle_SinFIdx__Q24nw4r4mathFf);
            FS(0, F(30) * F(1));
            LFS(1, sp + 8);
            STFS(GX_FIFO, 1);
            FS(31, F(31) + F(27));
            FS(0, F(29) + F(0));
            STFS(sp + 12, 0);
            STFS(GX_FIFO, 0);
        }
        NV_R(27, R(27) + 12);
        NV_R(30, R(30) + 1);
    }
}

/* 0x800CACB0: (by use) ... of a fan object's current list */
static void lm_fan_draw_list(GM_CTX) {
    I2_FN(0x800CACB0u);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    BL(0x800CACDCu, hle_fn_800E2D30);
    NV_R(31, R(3));
    R(3) = R(28); R(4) = 0; BL(0x800CACECu, hle_fn_800E2D60);
    R(4) = R(3); R(3) = R(29); R(5) = R(31); R(6) = R(30); BL(0x800CAD00u, hle_fn_800CAB30);
}

/* 0x800CAD20: (by use) the four corners (x, y) at a given z */
static void lm_quad_draw_xy(GM_CTX) {
    I2_FN(0x800CAD20u);
    R(5) = 4;
    FMR(31, 1);
    NV_R(31, R(4));
    R(4) = 0;
    NV_R(30, R(3));
    R(3) = 128; BL(0x800CAD58u, GXBegin_801C5570);
    if (CMPS(R(31), 0) != 0) {
        LFS(1, R(30) + 4);
        R(3) = 0xCC010000u;
        LFS(0, R(30));
        STFS(GX_FIFO, 0);
        STFS(GX_FIFO, 1);
        STFS(GX_FIFO, 31);
        LFS(0, F_0_LM);
        STFS(GX_FIFO, 0);
        LFS(0, F_0_LM);
        STFS(GX_FIFO, 0);
        LFS(1, R(30) + 16);
        LFS(0, R(30) + 12);
        STFS(GX_FIFO, 0);
        STFS(GX_FIFO, 1);
        STFS(GX_FIFO, 31);
        LFS(0, F_0_LM);
        STFS(GX_FIFO, 0);
        LFS(0, F_1_LM);
        STFS(GX_FIFO, 0);
        LFS(1, R(30) + 28);
        LFS(0, R(30) + 24);
        STFS(GX_FIFO, 0);
        STFS(GX_FIFO, 1);
        STFS(GX_FIFO, 31);
        LFS(0, F_1_LM);
        STFS(GX_FIFO, 0);
        LFS(0, F_1_LM);
        STFS(GX_FIFO, 0);
        LFS(1, R(30) + 40);
        LFS(0, R(30) + 36);
        STFS(GX_FIFO, 0);
        STFS(GX_FIFO, 1);
        STFS(GX_FIFO, 31);
        LFS(0, F_1_LM);
        STFS(GX_FIFO, 0);
        LFS(0, F_0_LM);
        STFS(GX_FIFO, 0);
    } else {
        LFS(1, R(30) + 4);
        R(3) = 0xCC010000u;
        LFS(0, R(30));
        STFS(GX_FIFO, 0);
        STFS(GX_FIFO, 1);
        STFS(GX_FIFO, 31);
        LFS(0, R(30) + 16);
        LFS(1, R(30) + 12);
        STFS(GX_FIFO, 1);
        STFS(GX_FIFO, 0);
        STFS(GX_FIFO, 31);
        LFS(0, R(30) + 28);
        LFS(1, R(30) + 24);
        STFS(GX_FIFO, 1);
        STFS(GX_FIFO, 0);
        STFS(GX_FIFO, 31);
        LFS(0, R(30) + 40);
        LFS(1, R(30) + 36);
        STFS(GX_FIFO, 1);
        STFS(GX_FIFO, 0);
        STFS(GX_FIFO, 31);
    }
}

/* 0x800CAE70: (by use) the four corners */
static void lm_quad_draw_xyz(GM_CTX) {
    I2_FN(0x800CAE70u);
    R(5) = 4;
    NV_R(31, R(4));
    R(4) = 0;
    NV_R(30, R(3));
    R(3) = 128; BL(0x800CAE9Cu, GXBegin_801C5570);
    if (CMPS(R(31), 0) != 0) {
        LFS(2, R(30) + 8);
        R(3) = 0xCC010000u;
        LFS(1, R(30) + 4);
        LFS(0, R(30));
        STFS(GX_FIFO, 0);
        STFS(GX_FIFO, 1);
        STFS(GX_FIFO, 2);
        LFS(0, F_0_LM);
        STFS(GX_FIFO, 0);
        LFS(0, F_0_LM);
        STFS(GX_FIFO, 0);
        LFS(2, R(30) + 20);
        LFS(1, R(30) + 16);
        LFS(0, R(30) + 12);
        STFS(GX_FIFO, 0);
        STFS(GX_FIFO, 1);
        STFS(GX_FIFO, 2);
        LFS(0, F_0_LM);
        STFS(GX_FIFO, 0);
        LFS(0, F_1_LM);
        STFS(GX_FIFO, 0);
        LFS(2, R(30) + 32);
        LFS(1, R(30) + 28);
        LFS(0, R(30) + 24);
        STFS(GX_FIFO, 0);
        STFS(GX_FIFO, 1);
        STFS(GX_FIFO, 2);
        LFS(0, F_1_LM);
        STFS(GX_FIFO, 0);
        LFS(0, F_1_LM);
        STFS(GX_FIFO, 0);
        LFS(2, R(30) + 44);
        LFS(1, R(30) + 40);
        LFS(0, R(30) + 36);
        STFS(GX_FIFO, 0);
        STFS(GX_FIFO, 1);
        STFS(GX_FIFO, 2);
        LFS(0, F_1_LM);
        STFS(GX_FIFO, 0);
        LFS(0, F_0_LM);
        STFS(GX_FIFO, 0);
    } else {
        LFS(2, R(30) + 8);
        R(3) = 0xCC010000u;
        LFS(1, R(30) + 4);
        LFS(0, R(30));
        STFS(GX_FIFO, 0);
        STFS(GX_FIFO, 1);
        STFS(GX_FIFO, 2);
        LFS(0, R(30) + 20);
        LFS(1, R(30) + 16);
        LFS(2, R(30) + 12);
        STFS(GX_FIFO, 2);
        STFS(GX_FIFO, 1);
        STFS(GX_FIFO, 0);
        LFS(0, R(30) + 32);
        LFS(1, R(30) + 28);
        LFS(2, R(30) + 24);
        STFS(GX_FIFO, 2);
        STFS(GX_FIFO, 1);
        STFS(GX_FIFO, 0);
        LFS(0, R(30) + 44);
        LFS(1, R(30) + 40);
        LFS(2, R(30) + 36);
        STFS(GX_FIFO, 2);
        STFS(GX_FIFO, 1);
        STFS(GX_FIFO, 0);
    }
}

/* 0x800CAFD0: (by use) the quad's constructor (corners or 0) */
static void lm_quad_ctor(GM_CTX) {
    I2_FN(0x800CAFD0u);
    R(6) = VT_LIGHT_QUAD;
    R(5) = MVEC_DTOR;
    R(7) = 4;
    NV_R(31, R(4));
    NV_R(30, R(3));
    gm_set_u32(R(3) + LQ_VTABLE, R(6));
    R(6) = HA(MVEC_CTOR); R(4) = MVEC_CTOR; R(3) = R(3) + LQ_POS; R(6) = 12; BL(0x800CB018u, __construct_array_802DC9A0);
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(30); R(4) = R(31); BL(0x800CB02Cu, hle_fn_800CB080);
    }
    R(3) = R(30);
}

/* 0x800CB050: (by use) the quad's draw (texcoords, z, own z) */
static void lm_quad_draw(GM_CTX) {
    if (CMPS(R(5), 0) == 0) {
        R(3) = R(3) + LQ_POS; hle_fn_800CAD20(ctx, base);
    } else {
        R(3) = R(3) + LQ_POS; hle_fn_800CAE70(ctx, base);
    }
}

/* 0x800CB070: (by use) (empty) */
static void lm_quad_update(GM_CTX) { }

/* 0x800CB080: (by use) set the corners */
static void lm_quad_set(GM_CTX) {
    LFS(11, R(4));
    LFS(10, R(4) + 4);
    LFS(9, R(4) + 8);
    LFS(8, R(4) + 12);
    LFS(7, R(4) + 16);
    LFS(6, R(4) + 20);
    LFS(5, R(4) + 24);
    LFS(4, R(4) + 28);
    LFS(3, R(4) + 32);
    LFS(2, R(4) + 36);
    LFS(1, R(4) + 40);
    LFS(0, R(4) + 44);
    STFS(R(3) + LQ_POS, 11);
    STFS(R(3) + LQ_8, 10);
    STFS(R(3) + LQ_12, 9);
    STFS(R(3) + LQ_16, 8);
    STFS(R(3) + LQ_20, 7);
    STFS(R(3) + LQ_24, 6);
    STFS(R(3) + LQ_28, 5);
    STFS(R(3) + LQ_32, 4);
    STFS(R(3) + LQ_36, 3);
    STFS(R(3) + LQ_40, 2);
    STFS(R(3) + LQ_44, 1);
    STFS(R(3) + LQ_48, 0);
}

/* 0x800CB0F0: (by use) the circle's constructor (center, min, max) */
static void lm_circle_ctor(GM_CTX) {
    I2_FN(0x800CB0F0u);
    R(5) = VT_LIGHT_CIRCLE;
    NV_R(31, R(3));
    gm_set_u32(R(3) + LC_VTABLE, R(5));
    COPYF(0, R(3) + LC_CENTER, R(4), 3);
    STFS(R(3) + LC_MIN, 1);
    STFS(R(3) + LC_MAX, 2);
    R(3) = 16; BL(0x800CB138u, hle___nw__FUl);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 10; R(5) = 8; R(6) = 0; BL(0x800CB150u, hle_fn_800E2AD0);
    }
    gm_set_u32(R(31) + LC_FAN, R(3));
    R(3) = R(31);
    LFS(0, F_0_LM);
    STFS(R(31) + LC_RADIUS, 0);
    STFS(R(31) + LC_RADIUS_TO, 0);
    STFS(R(31) + LC_64, 0);
    STFS(R(31) + LC_24, 0);
    STFS(R(31) + LC_68, 0);
    STFS(R(31) + LC_28, 0);
    STFS(R(31) + LC_72, 0);
    STFS(R(31) + LC_32, 0);
    STFS(R(31) + LC_76, 0);
    STFS(R(31) + LC_36, 0);
    STFS(R(31) + LC_80, 0);
    STFS(R(31) + LC_40, 0);
    STFS(R(31) + LC_84, 0);
    STFS(R(31) + LC_44, 0);
    STFS(R(31) + LC_88, 0);
    STFS(R(31) + LC_48, 0);
    STFS(R(31) + LC_92, 0);
    STFS(R(31) + LC_52, 0);
    STFS(R(31) + LC_96, 0);
    STFS(R(31) + LC_56, 0);
}

/* 0x800CB1C0: (by use) the circle's draw at a given z */
static void lm_circle_draw(GM_CTX) {
    I2_FN(0x800CB1C0u);
    R(5) = R(4);
    NV_R(31, R(3));
    R(4) = R(31) + LC_CENTER;
    LFS(31, R(3) + LC_CENTER_Z);
    STFS(R(3) + LC_CENTER_Z, 1);
    R(3) = gm_u32(R(3) + LC_FAN); BL(0x800CB1F4u, hle_fn_800CACB0);
    STFS(R(31) + LC_CENTER_Z, 31);
}

/* 0x800CB220: (by use) (empty) */
static void lm_circle_update_2(GM_CTX) { }

/* 0x800CB230: (by use) the circle's outline: ten radii move to random targets between min and max */
static void lm_circle_update(GM_CTX) {
    I2_FN(0x800CB230u);
    const gptr sp = gm_frame_sp;
    R(4) = MVEC_CTOR;
    R(5) = MVEC_DTOR;
    R(6) = 12;
    R(7) = 10;
    NV_R(28, R(3));
    R(3) = sp + 8; BL(0x800CB290u, __construct_array_802DC9A0);
    R(3) = 10;
    R(0) = 0x43300000u;
    R(3) = R(3) ^ 0x80000000u;
    gm_set_u32(sp + 132, R(3));
    FU(2) = ld64(base, D_INT_BIAS);
    NV_R(30, R(28));
    gm_set_u32(sp + 128, R(0));
    NV_R(31, R(28) + LC_RADIUS);
    LFS(0, F_360);
    NV_R(29, 0);
    FU(1) = ld64(base, sp + 128);
    LFS(30, F_0_LM);
    FS(1, F(1) - F(2));
    LFS(29, F_0_5);
    LFS(28, F_1_1920929EM07);
    FS(31, F(0) / F(1));
    for (;;) {
        LFS(1, R(30) + 20);
        R(3) = R(31);
        LFS(2, F_0_05);
        LFS(3, F_2_LM);
        LFS(4, F_0_2);
        BL(0x800CB2E8u, hle_fn_8015F140);
        FABS(0, 1);
        F(0) = frsp(F(0));
        FLE(F(0), F(28));
        R(0) = ctx->cr;
        R(0) = (R(0) >> 29) & 0x1u;
        if (CMPS(R(0), 0) != 0) {
            LFS(1, R(28) + LC_MIN);
            LFS(3, R(28) + LC_MAX);
            LFS(0, R(30) + 60);
            FS(2, F(1) + F(3));
            FS(2, F(29) * F(2));
            if (FGT(F(0), F(2))) {
                BL(0x800CB324u, hle_fn_800CB430);
                STFS(R(30) + 20, 1);
            } else {
                FMR(1, 2);
                FMR(2, 3);
                BL(0x800CB338u, hle_fn_800CB430);
                STFS(R(30) + 20, 1);
            }
        }
        NV_R(29, R(29) + 1);
        NV_R(31, R(31) + 4);
        NV_R(30, R(30) + 4);
        if (CMPS(R(29), 10) >= 0) break;
        GM_LOOP();
    }
    LFS(29, F_0_7111111);
    NV_R(31, R(28));
    NV_R(30, sp + 8);
    NV_R(29, 0);
    for (;;) {
        FS(1, F(29) * F(30));
        BL(0x800CB368u, hle_CosFIdx__Q24nw4r4mathFf);
        LFS(2, R(31) + 60);
        LFS(0, R(28) + LC_CENTER);
        FS(2, F(2) * F(1));
        FS(1, F(29) * F(30));
        FS(0, F(0) + F(2));
        STFS(R(30), 0);
        BL(0x800CB384u, hle_SinFIdx__Q24nw4r4mathFf);
        LFS(2, R(31) + 60);
        FS(30, F(30) + F(31));
        LFS(0, R(28) + LC_CENTER_Y);
        R(4) = R(29);
        FS(1, F(2) * F(1));
        R(5) = R(30);
        FS(0, F(0) + F(1));
        STFS(R(30) + 4, 0);
        LFS(0, R(28) + LC_CENTER_Z);
        STFS(R(30) + 8, 0);
        R(3) = gm_u32(R(28) + LC_FAN); BL(0x800CB3B4u, hle_fn_800E2D00);
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 12);
        NV_R(31, R(31) + 4);
        if (CMPS(R(29), 10) >= 0) break;
        GM_LOOP();
    }
    R(3) = gm_u32(R(28) + LC_FAN); BL(0x800CB3D0u, hle_fn_800E2C70);
    R(3) = sp + 8; R(4) = MVEC_DTOR; R(5) = 12; R(6) = 10; BL(0x800CB3E8u, __destroy_arr_802DCA98);
}

/* 0x800CB430: (by use) min + cM::rndF(max - min) */
static void lm_rnd_range(GM_CTX) {
    I2_FN(0x800CB430u);
    FMR(31, 1);
    FS(1, F(2) - F(1));
    BL(0x800CB450u, hle_fn_80161400);
    FS(1, F(31) + F(1));
}

/* 0x800CB470: (by use) a mask's passes */
static void lm_passes_ctor(GM_CTX) {
    R(0) = 0;
    R(4) = VT_LIGHT_PASSES;
    gm_set_u32(R(3) + LH_VTABLE, R(4));
    gm_set_u32(R(3) + LH_PASS_A, R(0));
    gm_set_u32(R(3) + LH_PASS_B, R(0));
}

/* 0x800CB490: (by use) make the passes: kind 0 depth + equal, 1 one blended */
static void lm_passes_create(GM_CTX) {
    SAVEGPR_FN(0x800CB490u, 32);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(31, R(6));
    R(3) = R(7); BL(0x800CB4BCu, hle_fn_800CAB10);
    NV_R(30, R(3));
    if (CMPS(R(31), 0) == 0) {
        R(3) = 24; BL(0x800CB4DCu, hle___nw__FUl);
        NV_R(31, R(3));
        if (CMPS(R(3), 0) != 0) {
            BL(0x800CB4ECu, hle___ct__Q23m3d9scnLeaf_cFv);
            R(3) = VT_PASS_DEPTH;
            gm_set_u32(R(31), R(3));
        }
        gm_set_u32(R(27) + LH_PASS_A, R(31));
        R(3) = R(31); R(4) = R(28); R(5) = R(29); R(6) = R(30); BL(0x800CB510u, hle_fn_800CB740);
        R(3) = 24; BL(0x800CB518u, hle___nw__FUl);
        NV_R(31, R(3));
        if (CMPS(R(3), 0) != 0) {
            BL(0x800CB528u, hle___ct__Q23m3d9scnLeaf_cFv);
            R(3) = VT_PASS_EQUAL;
            gm_set_u32(R(31), R(3));
        }
        gm_set_u32(R(27) + LH_PASS_B, R(31));
        R(3) = R(31); R(4) = R(28); R(5) = R(29); R(6) = R(30); BL(0x800CB54Cu, hle_fn_800CB760);
    } else if (CMPS(R(31), 1) == 0) {
        R(3) = 24; BL(0x800CB558u, hle___nw__FUl);
        NV_R(31, R(3));
        if (CMPS(R(3), 0) != 0) {
            BL(0x800CB568u, hle___ct__Q23m3d9scnLeaf_cFv);
            R(3) = VT_PASS_DARK;
            gm_set_u32(R(31), R(3));
        }
        gm_set_u32(R(27) + LH_PASS_A, R(31));
        R(3) = R(31); R(4) = R(28); R(5) = R(29); R(6) = R(30); BL(0x800CB58Cu, hle_fn_800CB780);
    }
    R(3) = 1;
}

/* 0x800CB5B0: (by use) the shape's update */
static void lm_passes_update(GM_CTX) {
    R(3) = gm_u32(R(3) + LH_PASS_A); R(3) = gm_u32(R(3) + LP_SHAPE); VTAIL(R(3), 0, 8);
}

/* 0x800CB5D0: (by use) enter the passes */
static void lm_passes_entry(GM_CTX) {
    I2_FN(0x800CB5D0u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + LH_PASS_A); VCALL(0x800CB5F8u, R(3), 0, 20);
    R(3) = gm_u32(R(31) + LH_PASS_B);
    if (CMPS(R(3), 0) != 0) {
        VCALL(0x800CB614u, R(3), 0, 20);
    }
}

/* 0x800CB630: (by use) another mask texture */
static void lm_passes_set_tex(GM_CTX) {
    I2_FN(0x800CB630u);
    NV_R(31, R(3));
    R(3) = R(4); BL(0x800CB64Cu, hle_fn_800CAB10);
    R(4) = gm_u32(R(31) + LH_PASS_A);
    gm_set_u32(R(4) + LP_TEX, R(3));
}

/* 0x800CB670: (by use) a pass: shape, texture, z, the draw priorities */
static void lm_pass_create(GM_CTX) {
    SAVEGPR_FN(0x800CB670u, 40);
    FMR(31, 1);
    NV_R(28, R(5));
    NV_R(27, R(3));
    NV_R(29, R(6));
    NV_R(30, R(7));
    NV_R(31, R(8));
    R(5) = 0; BL(0x800CB6A8u, hle_fn_80007510);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = 0;
    gm_set_u32(R(27) + LP_SHAPE, R(28));
    gm_set_u32(R(27) + LP_TEX, R(31));
    STFS(R(27) + LP_Z, 31);
    gm_set_u8(R(27) + LP_FLAG, (uint8_t)R(0));
    if (CMPS(R(29), 0) < 0) {
        R(3) = R(27); R(4) = 6; R(5) = 1; BL(0x800CB6E4u, hle_fn_8016A0F0);
        NV_R(29, 0);
    }
    if (CMPS(R(30), 0) < 0) {
        R(3) = R(27); R(4) = 7; R(5) = 1; BL(0x800CB700u, hle_fn_8016A0F0);
        NV_R(30, 0);
    }
    R(3) = R(27); R(4) = R(29); R(5) = R(30); BL(0x800CB714u, hle_fn_8016A2A0);
    R(3) = 1;
}

/* 0x800CB740: (by use) */
static void lm_pass_depth_create(GM_CTX) {
    LFS(1, F_0_LM);
    R(8) = R(6); R(6) = 4; R(7) = (uint32_t)-1; hle_fn_800CB670(ctx, base);
}

/* 0x800CB760: (by use) */
static void lm_pass_equal_create(GM_CTX) {
    LFS(1, F_M100);
    R(8) = R(6); R(6) = 8; R(7) = (uint32_t)-1; hle_fn_800CB670(ctx, base);
}

/* 0x800CB780: (by use) */
static void lm_pass_dark_create(GM_CTX) {
    I2_FN(0x800CB780u);
    R(8) = R(6);
    LFS(1, F_0_LM);
    R(6) = (uint32_t)-1;
    R(7) = 137;
    NV_R(31, R(3));
    BL(0x800CB7A8u, hle_fn_800CB670);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(0) = 1;
        gm_set_u8(R(31) + LP_FLAG, (uint8_t)R(0));
        R(3) = 1;
    }
}

/* 0x800CB7E0: (by use) */
static void lm_pass_depth_draw(GM_CTX) {
    hle_fn_800CB810(ctx, base);
}

/* 0x800CB7F0: (by use) */
static void lm_pass_equal_draw(GM_CTX) {
    hle_fn_800CB810(ctx, base);
}

/* 0x800CB800: (by use) */
static void lm_pass_dark_draw(GM_CTX) {
    hle_fn_800CB810(ctx, base);
}

/* 0x800CB810: (by use) a pass: its GX state, the shape in the alpha channel */
static void lm_pass_draw(GM_CTX) {
    I2_FN(0x800CB810u);
    NV_R(29, R(3));
    VCALL(0x800CB83Cu, R(3), 0, 32);
    R(3) = 0; BL(0x800CB844u, hle_ChangeColorUpdate__Fb);
    NV_R(31, R(3));
    R(3) = 1; BL(0x800CB850u, hle_ChangeAlphaUpdate__Fb);
    NV_R(30, R(3));
    R(3) = gm_u32(R(29) + LP_SHAPE);
    LFS(1, R(29) + LP_Z);
    R(4) = 1; R(5) = gm_u8(R(29) + LP_FLAG); VCALL(0x800CB874u, R(3), 0, 12);
    R(3) = R(30) & 0xFFu; BL(0x800CB87Cu, hle_ChangeAlphaUpdate__Fb);
    R(3) = R(31) & 0xFFu; BL(0x800CB884u, hle_ChangeColorUpdate__Fb);
}

/* 0x800CB8A0: (by use) GX: the mask into the depth buffer (always) */
static void lm_pass_depth_before(GM_CTX) {
    I2_FN(0x800CB8A0u);
    const gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x800CB8BCu, GXClearVtxDesc_801C4070);
    R(3) = 9; R(4) = 1; BL(0x800CB8C8u, GXSetVtxDesc_801C37C0);
    R(3) = 0; R(4) = 9; R(5) = 1; R(6) = 4; R(7) = 0; BL(0x800CB8E0u, GXSetVtxAttrFmt_801C40B0);
    R(3) = 13; R(4) = 1; BL(0x800CB8ECu, GXSetVtxDesc_801C37C0);
    R(3) = 0; R(4) = 13; R(5) = 1; R(6) = 4; R(7) = 0; BL(0x800CB904u, GXSetVtxAttrFmt_801C40B0);
    R(3) = gm_u32(R(30) + LP_TEX); R(4) = 0; BL(0x800CB910u, hle_fn_802C22C0);
    R(3) = 1; BL(0x800CB918u, GXSetNumChans_801C6AC0);
    R(3) = 1; BL(0x800CB920u, GXSetNumTexGens_801C4A20);
    R(3) = 0; BL(0x800CB928u, GXSetNumIndStages_801C8110);
    R(3) = 1; BL(0x800CB930u, GXSetNumTevStages_801C88F0);
    R(3) = 0; BL(0x800CB938u, GXSetTevDirect_801C8130);
    R(3) = 4; R(4) = 0; R(5) = 0; R(6) = 0; R(7) = 1; R(8) = 2; R(9) = 2; BL(0x800CB958u, GXSetChanCtrl_801C6AF0);
    R(3) = 0; R(4) = 0; R(5) = 1; R(6) = 2; R(7) = 3; BL(0x800CB970u, GXSetTevSwapModeTable_801C8640);
    R(3) = 0; R(4) = 0; R(5) = 0; R(6) = 4; BL(0x800CB984u, GXSetTevOrder_801C8790);
    R(3) = 0; R(4) = 1; R(5) = 4; R(6) = 60; R(7) = 0; R(8) = 125; BL(0x800CB9A0u, GXSetTexCoordGen2_801C47D0);
    R(3) = 0; R(4) = 15; R(5) = 15; R(6) = 15; R(7) = 15; BL(0x800CB9B8u, GXSetTevColorIn_801C82F0);
    R(3) = 0; R(4) = 0; R(5) = 0; R(6) = 0; R(7) = 1; R(8) = 0; BL(0x800CB9D4u, GXSetTevColorOp_801C8370);
    R(3) = 0; R(4) = 7; R(5) = 7; R(6) = 7; R(7) = 4; BL(0x800CB9ECu, GXSetTevAlphaIn_801C8330);
    R(3) = 0; R(4) = 0; R(5) = 0; R(6) = 0; R(7) = 1; R(8) = 0; BL(0x800CBA08u, GXSetTevAlphaOp_801C83D0);
    R(3) = 1; BL(0x800CBA10u, GXSetZCompLoc_801C8EB0);
    R(3) = 1; R(4) = 7; R(5) = 0; BL(0x800CBA20u, GXSetZMode_801C8E70);
    R(3) = 1; R(4) = 0; R(5) = 5; R(6) = 15; BL(0x800CBA34u, GXSetBlendMode_801C8DC0);
    R(3) = 7; R(4) = 0; R(5) = 0; R(6) = 7; R(7) = 0; BL(0x800CBA4Cu, GXSetAlphaCompare_801C86C0);
    NV_R(31, 0);
    gm_set_u32(sp + 12, R(31));
    R(4) = sp + 12; R(3) = 1; BL(0x800CBA60u, GXSetTevColor_801C8430);
    LFS(1, F_0_LM);
    R(4) = sp + 8;
    gm_set_u32(sp + 8, R(31));
    R(3) = 0;
    FMR(2, 1);
    FMR(3, 1);
    FMR(4, 1);
    BL(0x800CBA80u, GXSetFog_801C8920);
    R(3) = 0; R(4) = 0; R(5) = 0; BL(0x800CBA90u, GXSetFogRangeAdj_801C8CB0);
    R(3) = 0; BL(0x800CBA98u, GXSetCullMode_801C5860);
    R(3) = 1; BL(0x800CBAA0u, GXSetDither_801C8F90);
    R(3) = 0; BL(0x800CBAA8u, GXSetClipMode_801C9D60);
    R(3) = R(30); R(4) = sp + 16; BL(0x800CBAB4u, hle_getViewMatrix__Q23m3d9scnLeaf_cFPA3_A4_f);
    R(3) = sp + 16; R(4) = 0; BL(0x800CBAC0u, GXLoadPosMtxImm_801C9940);
    R(3) = 0; BL(0x800CBAC8u, GXSetCurrentMtx_801C9A60);
}

/* 0x800CBAE0: (by use) GX: added where the depth lets it */
static void lm_pass_equal_before(GM_CTX) {
    I2_FN(0x800CBAE0u);
    const gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x800CBAFCu, GXClearVtxDesc_801C4070);
    R(3) = 9; R(4) = 1; BL(0x800CBB08u, GXSetVtxDesc_801C37C0);
    R(3) = 0; R(4) = 9; R(5) = 1; R(6) = 4; R(7) = 0; BL(0x800CBB20u, GXSetVtxAttrFmt_801C40B0);
    R(3) = 13; R(4) = 1; BL(0x800CBB2Cu, GXSetVtxDesc_801C37C0);
    R(3) = 0; R(4) = 13; R(5) = 1; R(6) = 4; R(7) = 0; BL(0x800CBB44u, GXSetVtxAttrFmt_801C40B0);
    R(3) = gm_u32(R(30) + LP_TEX); R(4) = 0; BL(0x800CBB50u, hle_fn_802C22C0);
    R(3) = 1; BL(0x800CBB58u, GXSetNumChans_801C6AC0);
    R(3) = 1; BL(0x800CBB60u, GXSetNumTexGens_801C4A20);
    R(3) = 0; BL(0x800CBB68u, GXSetNumIndStages_801C8110);
    R(3) = 1; BL(0x800CBB70u, GXSetNumTevStages_801C88F0);
    R(3) = 0; BL(0x800CBB78u, GXSetTevDirect_801C8130);
    R(3) = 4; R(4) = 0; R(5) = 0; R(6) = 0; R(7) = 1; R(8) = 2; R(9) = 2; BL(0x800CBB98u, GXSetChanCtrl_801C6AF0);
    R(3) = 0; R(4) = 0; R(5) = 1; R(6) = 2; R(7) = 3; BL(0x800CBBB0u, GXSetTevSwapModeTable_801C8640);
    R(3) = 0; R(4) = 0; R(5) = 0; R(6) = 4; BL(0x800CBBC4u, GXSetTevOrder_801C8790);
    R(3) = 0; R(4) = 1; R(5) = 4; R(6) = 60; R(7) = 0; R(8) = 125; BL(0x800CBBE0u, GXSetTexCoordGen2_801C47D0);
    R(3) = 0; R(4) = 15; R(5) = 15; R(6) = 15; R(7) = 15; BL(0x800CBBF8u, GXSetTevColorIn_801C82F0);
    R(3) = 0; R(4) = 0; R(5) = 0; R(6) = 0; R(7) = 1; R(8) = 0; BL(0x800CBC14u, GXSetTevColorOp_801C8370);
    R(3) = 0; R(4) = 7; R(5) = 7; R(6) = 7; R(7) = 4; BL(0x800CBC2Cu, GXSetTevAlphaIn_801C8330);
    R(3) = 0; R(4) = 0; R(5) = 0; R(6) = 0; R(7) = 1; R(8) = 0; BL(0x800CBC48u, GXSetTevAlphaOp_801C83D0);
    R(3) = 1; BL(0x800CBC50u, GXSetZCompLoc_801C8EB0);
    R(3) = 1; R(4) = 4; R(5) = 0; BL(0x800CBC60u, GXSetZMode_801C8E70);
    R(3) = 1; R(4) = 1; R(5) = 1; R(6) = 15; BL(0x800CBC74u, GXSetBlendMode_801C8DC0);
    R(3) = 4; R(4) = 0; R(5) = 0; R(6) = 7; R(7) = 0; BL(0x800CBC8Cu, GXSetAlphaCompare_801C86C0);
    NV_R(31, 0);
    gm_set_u32(sp + 12, R(31));
    R(4) = sp + 12; R(3) = 1; BL(0x800CBCA0u, GXSetTevColor_801C8430);
    LFS(1, F_0_LM);
    R(4) = sp + 8;
    gm_set_u32(sp + 8, R(31));
    R(3) = 0;
    FMR(2, 1);
    FMR(3, 1);
    FMR(4, 1);
    BL(0x800CBCC0u, GXSetFog_801C8920);
    R(3) = 0; R(4) = 0; R(5) = 0; BL(0x800CBCD0u, GXSetFogRangeAdj_801C8CB0);
    R(3) = 0; BL(0x800CBCD8u, GXSetCullMode_801C5860);
    R(3) = 1; BL(0x800CBCE0u, GXSetDither_801C8F90);
    R(3) = 0; BL(0x800CBCE8u, GXSetClipMode_801C9D60);
    R(3) = R(30); R(4) = sp + 16; BL(0x800CBCF4u, hle_getViewMatrix__Q23m3d9scnLeaf_cFPA3_A4_f);
    R(3) = sp + 16; R(4) = 0; BL(0x800CBD00u, GXLoadPosMtxImm_801C9940);
    R(3) = 0; BL(0x800CBD08u, GXSetCurrentMtx_801C9A60);
}

/* 0x800CBD20: (by use) GX: added */
static void lm_pass_dark_before(GM_CTX) {
    I2_FN(0x800CBD20u);
    const gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x800CBD3Cu, GXClearVtxDesc_801C4070);
    R(3) = 9; R(4) = 1; BL(0x800CBD48u, GXSetVtxDesc_801C37C0);
    R(3) = 0; R(4) = 9; R(5) = 1; R(6) = 4; R(7) = 0; BL(0x800CBD60u, GXSetVtxAttrFmt_801C40B0);
    R(3) = 13; R(4) = 1; BL(0x800CBD6Cu, GXSetVtxDesc_801C37C0);
    R(3) = 0; R(4) = 13; R(5) = 1; R(6) = 4; R(7) = 0; BL(0x800CBD84u, GXSetVtxAttrFmt_801C40B0);
    R(3) = gm_u32(R(30) + LP_TEX); R(4) = 0; BL(0x800CBD90u, hle_fn_802C22C0);
    R(3) = 1; BL(0x800CBD98u, GXSetNumChans_801C6AC0);
    R(3) = 1; BL(0x800CBDA0u, GXSetNumTexGens_801C4A20);
    R(3) = 0; BL(0x800CBDA8u, GXSetNumIndStages_801C8110);
    R(3) = 1; BL(0x800CBDB0u, GXSetNumTevStages_801C88F0);
    R(3) = 0; BL(0x800CBDB8u, GXSetTevDirect_801C8130);
    R(3) = 4; R(4) = 0; R(5) = 0; R(6) = 0; R(7) = 1; R(8) = 2; R(9) = 2; BL(0x800CBDD8u, GXSetChanCtrl_801C6AF0);
    R(3) = 0; R(4) = 1; R(5) = 4; R(6) = 60; R(7) = 0; R(8) = 125; BL(0x800CBDF4u, GXSetTexCoordGen2_801C47D0);
    R(3) = 0; R(4) = 0; R(5) = 1; R(6) = 2; R(7) = 3; BL(0x800CBE0Cu, GXSetTevSwapModeTable_801C8640);
    R(3) = 0; R(4) = 0; R(5) = 0; R(6) = 4; BL(0x800CBE20u, GXSetTevOrder_801C8790);
    R(3) = 0; R(4) = 15; R(5) = 15; R(6) = 15; R(7) = 2; BL(0x800CBE38u, GXSetTevColorIn_801C82F0);
    R(3) = 0; R(4) = 0; R(5) = 0; R(6) = 0; R(7) = 1; R(8) = 0; BL(0x800CBE54u, GXSetTevColorOp_801C8370);
    R(3) = 0; R(4) = 7; R(5) = 7; R(6) = 7; R(7) = 4; BL(0x800CBE6Cu, GXSetTevAlphaIn_801C8330);
    R(3) = 0; R(4) = 0; R(5) = 0; R(6) = 0; R(7) = 1; R(8) = 0; BL(0x800CBE88u, GXSetTevAlphaOp_801C83D0);
    R(3) = 1; BL(0x800CBE90u, GXSetZCompLoc_801C8EB0);
    R(3) = 1; R(4) = 1; R(5) = 1; R(6) = 15; BL(0x800CBEA4u, GXSetBlendMode_801C8DC0);
    R(3) = 1; R(4) = 7; R(5) = 0; BL(0x800CBEB4u, GXSetZMode_801C8E70);
    R(3) = 7; R(4) = 0; R(5) = 0; R(6) = 7; R(7) = 0; BL(0x800CBECCu, GXSetAlphaCompare_801C86C0);
    NV_R(31, 0);
    gm_set_u32(sp + 12, R(31));
    R(4) = sp + 12; R(3) = 1; BL(0x800CBEE0u, GXSetTevColor_801C8430);
    LFS(1, F_0_LM);
    R(4) = sp + 8;
    gm_set_u32(sp + 8, R(31));
    R(3) = 0;
    FMR(2, 1);
    FMR(3, 1);
    FMR(4, 1);
    BL(0x800CBF00u, GXSetFog_801C8920);
    R(3) = 0; R(4) = 0; R(5) = 0; BL(0x800CBF10u, GXSetFogRangeAdj_801C8CB0);
    R(3) = 0; BL(0x800CBF18u, GXSetCullMode_801C5860);
    R(3) = 1; BL(0x800CBF20u, GXSetDither_801C8F90);
    R(3) = 0; BL(0x800CBF28u, GXSetClipMode_801C9D60);
    R(3) = R(30); R(4) = sp + 16; BL(0x800CBF34u, hle_getViewMatrix__Q23m3d9scnLeaf_cFPA3_A4_f);
    R(3) = sp + 16; R(4) = 0; BL(0x800CBF40u, GXLoadPosMtxImm_801C9940);
    R(3) = 0; BL(0x800CBF48u, GXSetCurrentMtx_801C9A60);
}

/* 0x800CBF60: (by use) the mask's full-screen leaf */
static void lm_opa_ctor(GM_CTX) {
    I2_FN(0x800CBF60u);
    NV_R(31, R(3));
    BL(0x800CBF78u, hle___ct__Q23m3d9scnLeaf_cFv);
    R(3) = R(31);
    R(4) = VT_LIGHT_XLU;
    gm_set_u32(R(31) + LP_VTABLE, R(4));
}

/* 0x800CBFA0: (by use) */
static void lm_opa_create(GM_CTX) {
    I2_FN(0x800CBFA0u);
    NV_R(31, R(6));
    NV_R(30, R(5));
    R(5) = 0;
    NV_R(29, R(3));
    BL(0x800CBFCCu, hle_fn_80007510);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    if (CMPS(R(30), 0) < 0) {
        R(3) = R(29); R(4) = 6; R(5) = 1; BL(0x800CBFF4u, hle_fn_8016A0F0);
        NV_R(30, 0);
    }
    if (CMPS(R(31), 0) < 0) {
        R(3) = R(29); R(4) = 7; R(5) = 1; BL(0x800CC010u, hle_fn_8016A0F0);
        NV_R(31, 0);
    }
    R(3) = R(29); R(4) = R(30); R(5) = R(31); BL(0x800CC024u, hle_fn_8016A2A0);
    R(3) = 1;
}

/* 0x800CC050: (by use) darken the screen by the alpha channel */
static void lm_opa_draw(GM_CTX) {
    I2_FN(0x800CC050u);
    NV_R(31, R(3));
    BL(0x800CC068u, hle_fn_800CC090);
    LFS(1, R(31) + LP_Z);
    R(3) = 0; R(4) = 0; BL(0x800CC078u, hle_fn_8000EDF0);
}

/* 0x800CC090: (by use) GX: multiply by the destination alpha */
static void lm_opa_before(GM_CTX) {
    I2_FN(0x800CC090u);
    const gptr sp = gm_frame_sp;
    R(3) = 1; BL(0x800CC0A8u, GXSetNumChans_801C6AC0);
    R(3) = 4; R(4) = 0; R(5) = 0; R(6) = 0; R(7) = 0; R(8) = 2; R(9) = 2; BL(0x800CC0C8u, GXSetChanCtrl_801C6AF0);
    R(3) = 0; BL(0x800CC0D0u, GXSetNumTexGens_801C4A20);
    R(3) = 0; BL(0x800CC0D8u, GXSetNumIndStages_801C8110);
    R(3) = 1; BL(0x800CC0E0u, GXSetNumTevStages_801C88F0);
    R(3) = 0; BL(0x800CC0E8u, GXSetTevDirect_801C8130);
    R(3) = 0; R(4) = 0; R(5) = 1; R(6) = 2; R(7) = 3; BL(0x800CC100u, GXSetTevSwapModeTable_801C8640);
    R(3) = 0; R(4) = 255; R(5) = 255; R(6) = 4; BL(0x800CC114u, GXSetTevOrder_801C8790);
    R(3) = 0; R(4) = 15; R(5) = 15; R(6) = 15; R(7) = 15; BL(0x800CC12Cu, GXSetTevColorIn_801C82F0);
    R(3) = 0; R(4) = 0; R(5) = 0; R(6) = 0; R(7) = 1; R(8) = 0; BL(0x800CC148u, GXSetTevColorOp_801C8370);
    R(3) = 0; R(4) = 7; R(5) = 7; R(6) = 7; R(7) = 7; BL(0x800CC160u, GXSetTevAlphaIn_801C8330);
    R(3) = 0; R(4) = 0; R(5) = 0; R(6) = 0; R(7) = 1; R(8) = 0; BL(0x800CC17Cu, GXSetTevAlphaOp_801C83D0);
    R(3) = 1; R(4) = 6; R(5) = 6; R(6) = 15; BL(0x800CC190u, GXSetBlendMode_801C8DC0);
    NV_R(31, 0);
    gm_set_u32(sp + 12, R(31));
    R(4) = sp + 12; R(3) = 1; BL(0x800CC1A4u, GXSetTevColor_801C8430);
    R(3) = 0; BL(0x800CC1ACu, GXSetZCompLoc_801C8EB0);
    R(3) = 1; R(4) = 3; R(5) = 0; BL(0x800CC1BCu, GXSetZMode_801C8E70);
    R(3) = 7; R(4) = 0; R(5) = 0; R(6) = 7; R(7) = 0; BL(0x800CC1D4u, GXSetAlphaCompare_801C86C0);
    R(3) = 0; BL(0x800CC1DCu, hle_ChangeAlphaUpdate__Fb);
    R(3) = 1; BL(0x800CC1E4u, hle_ChangeColorUpdate__Fb);
    LFS(1, F_0_LM);
    R(4) = sp + 8;
    gm_set_u32(sp + 8, R(31));
    R(3) = 0;
    FMR(2, 1);
    FMR(3, 1);
    FMR(4, 1);
    BL(0x800CC204u, GXSetFog_801C8920);
    R(3) = 0; R(4) = 0; R(5) = 0; BL(0x800CC214u, GXSetFogRangeAdj_801C8CB0);
    R(3) = 0; BL(0x800CC21Cu, GXSetCullMode_801C5860);
    R(3) = 1; BL(0x800CC224u, GXSetDither_801C8F90);
    R(3) = 0; BL(0x800CC22Cu, GXSetClipMode_801C9D60);
    R(3) = 0; BL(0x800CC234u, GXSetCurrentMtx_801C9A60);
}

/* 0x800CC250: (by use) the leaf that clears the alpha channel */
static void lm_clear_ctor(GM_CTX) {
    I2_FN(0x800CC250u);
    NV_R(31, R(3));
    BL(0x800CC268u, hle___ct__Q23m3d9scnLeaf_cFv);
    R(0) = 0;
    R(3) = VT_LIGHT_OPA;
    gm_set_u32(R(31) + LP_VTABLE, R(3));
    R(3) = R(31);
    gm_set_u8(R(31) + LP_FLAG, (uint8_t)R(0));
}

/* 0x800CC2A0: (by use) */
static void lm_clear_create(GM_CTX) {
    I2_FN(0x800CC2A0u);
    NV_R(31, R(6));
    NV_R(30, R(5));
    R(5) = 0;
    NV_R(29, R(3));
    BL(0x800CC2CCu, hle_fn_80007510);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    if (CMPS(R(30), 0) < 0) {
        R(3) = R(29); R(4) = 6; R(5) = 1; BL(0x800CC2F4u, hle_fn_8016A0F0);
        NV_R(30, 0);
    }
    if (CMPS(R(31), 0) < 0) {
        R(3) = R(29); R(4) = 7; R(5) = 1; BL(0x800CC310u, hle_fn_8016A0F0);
        NV_R(31, 0);
    }
    R(3) = R(29); R(4) = R(30); R(5) = R(31); BL(0x800CC324u, hle_fn_8016A2A0);
    R(3) = 1;
}

/* 0x800CC350: (by use) fill the alpha channel */
static void lm_clear_draw(GM_CTX) {
    I2_FN(0x800CC350u);
    NV_R(31, R(3));
    BL(0x800CC368u, hle_fn_800CC390);
    LFS(1, R(31) + LP_Z);
    R(3) = 0; R(4) = 0; BL(0x800CC378u, hle_fn_8000EDF0);
}

/* 0x800CC390: (by use) GX: write the alpha only */
static void lm_clear_before(GM_CTX) {
    I2_FN(0x800CC390u);
    const gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(3) = 1; BL(0x800CC3B0u, GXSetNumChans_801C6AC0);
    R(3) = 4; R(4) = 0; R(5) = 0; R(6) = 0; R(7) = 0; R(8) = 2; R(9) = 2; BL(0x800CC3D0u, GXSetChanCtrl_801C6AF0);
    R(3) = 0; BL(0x800CC3D8u, GXSetNumTexGens_801C4A20);
    R(3) = 0; BL(0x800CC3E0u, GXSetNumIndStages_801C8110);
    R(3) = 1; BL(0x800CC3E8u, GXSetNumTevStages_801C88F0);
    R(3) = 0; BL(0x800CC3F0u, GXSetTevDirect_801C8130);
    R(3) = 0; R(4) = 0; R(5) = 1; R(6) = 2; R(7) = 3; BL(0x800CC408u, GXSetTevSwapModeTable_801C8640);
    R(3) = 0; R(4) = 255; R(5) = 255; R(6) = 4; BL(0x800CC41Cu, GXSetTevOrder_801C8790);
    R(3) = 0; R(4) = 15; R(5) = 15; R(6) = 15; R(7) = 15; BL(0x800CC434u, GXSetTevColorIn_801C82F0);
    R(3) = 0; R(4) = 0; R(5) = 0; R(6) = 0; R(7) = 1; R(8) = 0; BL(0x800CC450u, GXSetTevColorOp_801C8370);
    R(3) = 0; R(4) = 7; R(5) = 7; R(6) = 7; R(7) = 1; BL(0x800CC468u, GXSetTevAlphaIn_801C8330);
    R(3) = 0; R(4) = 0; R(5) = 0; R(6) = 0; R(7) = 1; R(8) = 0; BL(0x800CC484u, GXSetTevAlphaOp_801C83D0);
    R(3) = 1; R(4) = 1; R(5) = 0; R(6) = 0; BL(0x800CC498u, GXSetBlendMode_801C8DC0);
    NV_R(31, 0);
    gm_set_u32(sp + 12, R(31));
    R(0) = gm_u8(R(30) + LP_FLAG);
    R(4) = sp + 16;
    gm_set_u8(sp + 15, (uint8_t)R(0));
    R(3) = 1;
    R(0) = gm_u32(sp + 12);
    gm_set_u32(sp + 16, R(0));
    BL(0x800CC4BCu, GXSetTevColor_801C8430);
    R(3) = 0; BL(0x800CC4C4u, GXSetZCompLoc_801C8EB0);
    R(3) = 0; R(4) = 3; R(5) = 0; BL(0x800CC4D4u, GXSetZMode_801C8E70);
    R(3) = 7; R(4) = 0; R(5) = 0; R(6) = 7; R(7) = 0; BL(0x800CC4ECu, GXSetAlphaCompare_801C86C0);
    R(3) = 1; BL(0x800CC4F4u, hle_ChangeAlphaUpdate__Fb);
    R(3) = 0; BL(0x800CC4FCu, hle_ChangeColorUpdate__Fb);
    LFS(1, F_0_LM);
    R(4) = sp + 8;
    gm_set_u32(sp + 8, R(31));
    R(3) = 0;
    FMR(2, 1);
    FMR(3, 1);
    FMR(4, 1);
    BL(0x800CC51Cu, GXSetFog_801C8920);
    R(3) = 0; R(4) = 0; R(5) = 0; BL(0x800CC52Cu, GXSetFogRangeAdj_801C8CB0);
    R(3) = 0; BL(0x800CC534u, GXSetCullMode_801C5860);
    R(3) = 1; BL(0x800CC53Cu, GXSetDither_801C8F90);
    R(3) = 0; BL(0x800CC544u, GXSetClipMode_801C9D60);
    R(3) = 0; BL(0x800CC54Cu, GXSetCurrentMtx_801C9A60);
}

/* 0x800CC570: (by use) (empty) */
static void lm_clear_draw_xlu(GM_CTX) { }

/* 0x800CC580: (by use) (deleting) */
static void lm_clear_dtor(GM_CTX) {
    I2_FN(0x800CC580u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0; BL(0x800CC5B4u, hle___dt__Q23m3d9scnLeaf_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30); BL(0x800CC5C4u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x800CC5E0: (by use) (empty) */
static void lm_opa_draw_xlu(GM_CTX) { }

/* 0x800CC5F0: (by use) (deleting) */
static void lm_opa_dtor(GM_CTX) {
    I2_FN(0x800CC5F0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0; BL(0x800CC624u, hle___dt__Q23m3d9scnLeaf_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30); BL(0x800CC634u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x800CC650: (by use) (deleting) */
static void lm_passes_dtor(GM_CTX) {
    I2_FN(0x800CC650u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0 && CMPS(R(4), 0) > 0) {
        BL(0x800CC678u, hle___dl__FPv);
    }
    R(3) = R(31);
}

/* 0x800CC690: (by use) (empty) */
static void lm_pass_dark_draw_xlu(GM_CTX) { }

/* 0x800CC6A0: (by use) (deleting) */
static void lm_pass_dark_dtor(GM_CTX) {
    I2_FN(0x800CC6A0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0; BL(0x800CC6D8u, hle___dt__Q23m3d9scnLeaf_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30); BL(0x800CC6E8u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x800CC710: (by use) (empty) */
static void lm_pass_equal_draw_xlu(GM_CTX) { }

/* 0x800CC720: (by use) (deleting) */
static void lm_pass_equal_dtor(GM_CTX) {
    I2_FN(0x800CC720u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0; BL(0x800CC758u, hle___dt__Q23m3d9scnLeaf_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30); BL(0x800CC768u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x800CC790: (by use) (deleting) */
static void lm_pass_depth_dtor(GM_CTX) {
    I2_FN(0x800CC790u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0; BL(0x800CC7C8u, hle___dt__Q23m3d9scnLeaf_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30); BL(0x800CC7D8u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x800CC800: (by use) the shape's kind: 1 */
static void lm_kind_circle(GM_CTX) {
    R(3) = 1;
}

/* 0x800CC810: (by use) (deleting) */
static void lm_circle_dtor(GM_CTX) {
    I2_FN(0x800CC810u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0 && CMPS(R(4), 0) > 0) {
        BL(0x800CC838u, hle___dl__FPv);
    }
    R(3) = R(31);
}

/* 0x800CC850: (by use) the shape's kind: 3 */
static void lm_kind_quad(GM_CTX) {
    R(3) = 3;
}

/* 0x800CC860: (by use) (empty) */
static void lm_quad_update_2(GM_CTX) { }

/* 0x800CC870: (by use) (deleting) */
static void lm_quad_dtor(GM_CTX) {
    I2_FN(0x800CC870u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(5) = 12; R(4) = MVEC_DTOR; R(6) = 4; R(3) = R(3) + LQ_POS; BL(0x800CC8ACu, __destroy_arr_802DCA98);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30); BL(0x800CC8BCu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x800CC8E0: (by use) the screen mask's square light: heap, quad, passes (kind 0) */
static void lm_mask_create(GM_CTX) {
    I2_FN(0x800CC8E0u);
    R(7) = 32;
    R(6) = STR_MASK_HEAP;
    R(8) = 0;
    NV_R(31, R(5));
    NV_R(30, R(4));
    R(4) = 2048;
    NV_R(29, R(3));
    R(3) = R(30); R(5) = gm_u32(CURRENT_HEAP); BL(0x800CC924u, hle_fn_8016A960);
    R(3) = 52; BL(0x800CC92Cu, hle___nw__FUl);
    if (CMPS(R(3), 0) != 0) {
        R(4) = QUAD_POS; BL(0x800CC940u, hle_fn_800CAFD0);
    }
    gm_set_u32(R(29) + SL_SHAPE, R(3));
    R(3) = 12; BL(0x800CC94Cu, hle___nw__FUl);
    if (CMPS(R(3), 0) != 0) {
        BL(0x800CC958u, hle_fn_800CB470);
    }
    gm_set_u32(R(29) + SL_PASSES, R(3));
    R(4) = R(30); R(5) = gm_u32(R(29) + SL_SHAPE); R(7) = R(31); R(6) = 0; BL(0x800CC970u, hle_fn_800CB490);
    R(3) = R(30); BL(0x800CC978u, hle_fn_8016A9B0);
    R(3) = 1;
}

/* 0x800CC9A0: (by use) the quad around the position */
static void lm_mask_execute(GM_CTX) {
    I2_FN(0x800CC9A0u);
    const gptr sp = gm_frame_sp;
    LFS(2, F_0_5_LM);
    R(4) = sp + 8;
    NV_R(31, R(3));
    LFS(1, R(3) + SL_WIDTH);
    LFS(0, R(3) + SL_POS);
    FS(2, F(2) * F(1));
    FS(4, F(0) - F(2));
    FS(0, F(0) + F(2));
    STFS(sp + 8, 4);
    LFS(1, R(3) + SL_POS_Y);
    FS(3, F(1) + F(2));
    FS(1, F(1) - F(2));
    STFS(sp + 12, 3);
    LFS(2, R(3) + SL_POS_Z);
    STFS(sp + 16, 2);
    STFS(sp + 20, 4);
    STFS(sp + 24, 1);
    STFS(sp + 28, 2);
    STFS(sp + 32, 0);
    STFS(sp + 36, 1);
    STFS(sp + 40, 2);
    STFS(sp + 44, 0);
    STFS(sp + 48, 3);
    STFS(sp + 52, 2);
    R(3) = gm_u32(R(3) + SL_SHAPE); BL(0x800CCA18u, hle_fn_800CB080);
    R(3) = gm_u32(R(31) + SL_PASSES); BL(0x800CCA20u, hle_fn_800CB5B0);
    R(3) = 1;
}

/* 0x800CCA40: (by use; named after another unit's function in the symbols) */
static void lm_mask_draw(GM_CTX) {
    I2_FN(0x800CCA40u);
    R(3) = gm_u32(R(3) + SL_PASSES); BL(0x800CCA54u, hle_fn_800CB5D0);
    R(3) = 1;
}

/* 0x800CCA70: (by use) */
static void lm_mask_set_tex(GM_CTX) {
    R(3) = gm_u32(R(3) + SL_PASSES); hle_fn_800CB630(ctx, base);
}

/* 0x800CCA80: StageActorLight::init: heap, quad, passes (kind 1) */
static void lm_square_create(GM_CTX) {
    I2_FN(0x800CCA80u);
    R(7) = 32;
    R(6) = STR_MASK_HEAP;
    R(8) = 0;
    NV_R(31, R(5));
    NV_R(30, R(4));
    R(4) = 2048;
    NV_R(29, R(3));
    R(3) = R(30); R(5) = gm_u32(CURRENT_HEAP); BL(0x800CCAC4u, hle_fn_8016A960);
    R(3) = 52; BL(0x800CCACCu, hle___nw__FUl);
    if (CMPS(R(3), 0) != 0) {
        R(4) = QUAD_POS; BL(0x800CCAE0u, hle_fn_800CAFD0);
    }
    gm_set_u32(R(29) + SL_SHAPE, R(3));
    R(3) = 12; BL(0x800CCAECu, hle___nw__FUl);
    if (CMPS(R(3), 0) != 0) {
        BL(0x800CCAF8u, hle_fn_800CB470);
    }
    gm_set_u32(R(29) + SL_PASSES, R(3));
    R(4) = R(30); R(5) = gm_u32(R(29) + SL_SHAPE); R(7) = R(31); R(6) = 1; BL(0x800CCB10u, hle_fn_800CB490);
    R(3) = R(30); BL(0x800CCB18u, hle_fn_8016A9B0);
    R(3) = 1;
}

/* 0x800CCB40: StageActorLight::update: only in the dark (hle_fn_800CD250) */
static void lm_square_execute(GM_CTX) {
    I2_FN(0x800CCB40u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x800CCB58u, hle_fn_800CD250);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 1;
        return;
    }
    LFS(2, F_0_5_LM);
    R(4) = sp + 8;
    LFS(1, R(31) + SL_WIDTH);
    LFS(0, R(31) + SL_POS);
    FS(2, F(2) * F(1));
    FS(4, F(0) - F(2));
    FS(0, F(0) + F(2));
    STFS(sp + 8, 4);
    LFS(1, R(31) + SL_POS_Y);
    FS(3, F(1) + F(2));
    FS(1, F(1) - F(2));
    STFS(sp + 12, 3);
    LFS(2, R(31) + SL_POS_Z);
    STFS(sp + 16, 2);
    STFS(sp + 20, 4);
    STFS(sp + 24, 1);
    STFS(sp + 28, 2);
    STFS(sp + 32, 0);
    STFS(sp + 36, 1);
    STFS(sp + 40, 2);
    STFS(sp + 44, 0);
    STFS(sp + 48, 3);
    STFS(sp + 52, 2);
    R(3) = gm_u32(R(31) + SL_SHAPE); BL(0x800CCBCCu, hle_fn_800CB080);
    R(3) = gm_u32(R(31) + SL_PASSES); BL(0x800CCBD4u, hle_fn_800CB5B0);
    R(3) = 1;
}

/* 0x800CCBF0: StageActorLight::draw */
static void lm_square_draw(GM_CTX) {
    I2_FN(0x800CCBF0u);
    NV_R(31, R(3));
    BL(0x800CCC08u, hle_fn_800CD250);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 1;
    } else {
        R(3) = gm_u32(R(31) + SL_PASSES); BL(0x800CCC20u, hle_fn_800CB5D0);
        R(3) = 1;
    }
}

/* 0x800CCC40: (by use) the round light: heap, circle, passes */
static void lm_round_create(GM_CTX) {
    I2_FN(0x800CCC40u);
    R(7) = 32;
    R(6) = STR_MASK_HEAP;
    R(8) = 0;
    NV_R(31, R(5));
    NV_R(30, R(4));
    R(4) = 2048;
    NV_R(29, R(3));
    R(3) = R(30); R(5) = gm_u32(CURRENT_HEAP); BL(0x800CCC84u, hle_fn_8016A960);
    R(3) = 108; BL(0x800CCC8Cu, hle___nw__FUl);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, F_0_LM2);
        R(4) = R(29) + CL_POS;
        FMR(2, 1);
        BL(0x800CCCA4u, hle_fn_800CB0F0);
    }
    gm_set_u32(R(29) + CL_SHAPE, R(3));
    R(3) = 12; BL(0x800CCCB0u, hle___nw__FUl);
    if (CMPS(R(3), 0) != 0) {
        BL(0x800CCCBCu, hle_fn_800CB470);
    }
    gm_set_u32(R(29) + CL_PASSES, R(3));
    R(4) = R(30); R(5) = gm_u32(R(29) + CL_SHAPE); R(7) = R(31); R(6) = 1; BL(0x800CCCD4u, hle_fn_800CB490);
    R(3) = R(30); BL(0x800CCCDCu, hle_fn_8016A9B0);
    R(3) = 1;
}

/* 0x800CCD00: (by use) */
static void lm_round_execute(GM_CTX) {
    I2_FN(0x800CCD00u);
    LFS(1, R(3) + CL_MAX);
    R(4) = gm_u32(R(3) + CL_SHAPE);
    LFS(0, R(3) + CL_MIN);
    STFS(R(4) + LC_MIN, 0);
    STFS(R(4) + LC_MAX, 1);
    R(4) = gm_u32(R(3) + CL_SHAPE);
    COPYF(0, R(4) + LC_CENTER, R(3) + CL_POS, 3);
    R(3) = gm_u32(R(3) + CL_PASSES); BL(0x800CCD44u, hle_fn_800CB5B0);
    R(3) = 1;
}

/* 0x800CCD60: (by use) */
static void lm_round_draw(GM_CTX) {
    I2_FN(0x800CCD60u);
    R(3) = gm_u32(R(3) + CL_PASSES); BL(0x800CCD74u, hle_fn_800CB5D0);
    R(3) = 1;
}

/* 0x800CCD90: (by use) the beam's constructor */
static void lm_beam_ctor(GM_CTX) {
    R(5) = HA(VEC_ZERO);
    R(4) = VT_LIGHT_BEAM;
    gm_set_u32(R(3) + BL_VTABLE, R(4));
    R(4) = VEC_ZERO;
    LFS(0, F_1_LM2);
    LFS(1, R(4) + 8);
    R(0) = 0;
    LFS(2, R(4) + 4);
    LFS(3, VEC_ZERO);
    STFS(R(3) + BL_POS, 3);
    STFS(R(3) + BL_POS_Y, 2);
    STFS(R(3) + BL_POS_Z, 1);
    LFS(1, R(4) + 8);
    LFS(2, R(4) + 4);
    LFS(3, VEC_ZERO);
    STFS(R(3) + BL_OFS, 3);
    STFS(R(3) + BL_OFS_Y, 2);
    STFS(R(3) + BL_OFS_Z, 1);
    gm_set_u16(R(3) + BL_ANG_Y, (uint16_t)R(0));
    gm_set_u16(R(3) + BL_ANG_Z, (uint16_t)R(0));
    STFS(R(3) + BL_SCALE_X, 0);
    STFS(R(3) + BL_SCALE_Y, 0);
    gm_set_u32(R(3) + BL_PASSES, R(0));
    gm_set_u32(R(3) + BL_SHAPE, R(0));
    gm_set_u32(R(3) + BL_PASSES_2, R(0));
    gm_set_u32(R(3) + BL_SHAPE_2, R(0));
}

/* 0x800CCE00: (by use) the beam: heap, quad, passes (the flashlight texture) */
static void lm_beam_create(GM_CTX) {
    I2_FN(0x800CCE00u);
    R(7) = 32;
    R(6) = STR_MASK_HEAP;
    R(8) = 0;
    NV_R(31, R(4));
    R(4) = 2048;
    NV_R(30, R(3));
    R(3) = R(31); R(5) = gm_u32(CURRENT_HEAP); BL(0x800CCE3Cu, hle_fn_8016A960);
    R(3) = 52; BL(0x800CCE44u, hle___nw__FUl);
    if (CMPS(R(3), 0) != 0) {
        R(4) = QUAD_POS; BL(0x800CCE58u, hle_fn_800CAFD0);
    }
    gm_set_u32(R(30) + BL_SHAPE, R(3));
    R(3) = 12; BL(0x800CCE64u, hle___nw__FUl);
    if (CMPS(R(3), 0) != 0) {
        BL(0x800CCE70u, hle_fn_800CB470);
    }
    gm_set_u32(R(30) + BL_PASSES, R(3));
    R(4) = R(31); R(5) = gm_u32(R(30) + BL_SHAPE); R(6) = 1; R(7) = 5; BL(0x800CCE88u, hle_fn_800CB490);
    R(3) = R(31); BL(0x800CCE90u, hle_fn_8016A9B0);
    R(3) = 1;
}

/* 0x800CCEB0: (by use) the beam's quad: turned, moved and scaled */
static void lm_beam_execute(GM_CTX) {
    I2_FN(0x800CCEB0u);
    const gptr sp = gm_frame_sp;
    LFS(4, F_0_LM2);
    R(4) = sp + 20;
    LFS(1, F_324_8);
    LFS(5, F_252);
    NV_R(28, R(3));
    LFS(0, R(3) + BL_SCALE_X);
    LFS(2, R(3) + BL_SCALE_Y);
    FS(3, F(1) * F(0));
    STFS(sp + 44, 4);
    FS(2, F(5) * F(2));
    FS(1, F(5) * F(0));
    LFS(0, F_0_5_LM);
    STFS(sp + 96, 4);
    FS(31, F(0) * F(2));
    FILLF(sp + 100, 4, 3);
    STFS(sp + 112, 2);
    STFS(sp + 116, 4);
    STFS(sp + 120, 3);
    STFS(sp + 124, 2);
    STFS(sp + 128, 4);
    STFS(sp + 132, 3);
    STFS(sp + 136, 4);
    STFS(sp + 140, 4);
    R(0) = (uint32_t)(int32_t)gm_s16(R(3) + BL_ANG_Z);
    R(3) = sp + 144;
    STFS(sp + 32, 4);
    R(0) = 0u - R(0);
    STFS(sp + 36, 3);
    STFS(sp + 40, 2);
    STFS(sp + 24, 1);
    STFS(sp + 28, 2);
    gm_set_u16(sp + 20, (uint16_t)R(0));
    BL(0x800CCF60u, hle_rotationZ__4mMtxFPs);
    R(7) = 0;
    gm_set_u16(sp + 8, (uint16_t)R(7));
    R(3) = sp + 144;
    R(4) = sp + 16;
    R(0) = (uint32_t)(int32_t)gm_s16(R(28) + BL_ANG_Y);
    R(5) = sp + 12;
    gm_set_u16(sp + 12, (uint16_t)R(0));
    R(6) = sp + 8;
    gm_set_u16(sp + 16, (uint16_t)R(7));
    BL(0x800CCF88u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    LFS(1, R(28) + BL_OFS);
    R(3) = sp + 48;
    LFS(2, R(28) + BL_OFS_Y);
    LFS(3, R(28) + BL_OFS_Z);
    BL(0x800CCF9Cu, PSMTXTrans_801C0BD0);
    R(3) = sp + 144; R(4) = sp + 48; R(5) = R(3); BL(0x800CCFACu, hle_PSMTXConcat);
    NV_R(31, sp + 96);
    NV_R(29, 0);
    NV_R(30, R(31));
    for (;;) {
        LFS(0, R(31) + 4);
        R(4) = R(30);
        R(5) = R(31);
        R(3) = sp + 144;
        FS(0, F(0) - F(31));
        STFS(R(31) + 4, 0);
        BL(0x800CCFD4u, PSMTXMultVec_801C1160);
        LFS(1, R(31));
        NV_R(29, R(29) + 1);
        LFS(0, R(28) + BL_POS);
        NV_R(30, R(30) + 12);
        FS(0, F(1) + F(0));
        STFS(R(31), 0);
        LFS(1, R(31) + 4);
        LFS(0, R(28) + BL_POS_Y);
        FS(0, F(1) + F(0));
        STFS(R(31) + 4, 0);
        LFS(1, R(31) + 8);
        LFS(0, R(28) + BL_POS_Z);
        FS(0, F(1) + F(0));
        STFS(R(31) + 8, 0);
        NV_R(31, R(31) + 12);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = gm_u32(R(28) + BL_SHAPE); R(4) = sp + 96; BL(0x800CD024u, hle_fn_800CB080);
    R(3) = gm_u32(R(28) + BL_PASSES); BL(0x800CD02Cu, hle_fn_800CB5B0);
    R(3) = 1;
}

/* 0x800CD060: (by use) */
static void lm_beam_draw(GM_CTX) {
    I2_FN(0x800CD060u);
    R(3) = gm_u32(R(3) + BL_PASSES); BL(0x800CD074u, hle_fn_800CB5D0);
    R(3) = 1;
}

/* 0x800CD090: (by use) a light's destructor (deleting) */
static void lm_dtor_1(GM_CTX) {
    I2_FN(0x800CD090u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0 && CMPS(R(4), 0) > 0) {
        BL(0x800CD0B8u, hle___dl__FPv);
    }
    R(3) = R(31);
}

/* 0x800CD0D0: (by use) (deleting) */
static void lm_dtor_2(GM_CTX) {
    I2_FN(0x800CD0D0u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0 && CMPS(R(4), 0) > 0) {
        BL(0x800CD0F8u, hle___dl__FPv);
    }
    R(3) = R(31);
}

/* 0x800CD110: (by use) (deleting) */
static void lm_dtor_3(GM_CTX) {
    I2_FN(0x800CD110u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0 && CMPS(R(4), 0) > 0) {
        BL(0x800CD138u, hle___dl__FPv);
    }
    R(3) = R(31);
}

/* 0x800CD150: the unit's static init: the unit quad */
static void lm_sinit(GM_CTX) {
    R(4) = HA(QUAD_POS);
    LFS(1, F_0_LM2);
    R(3) = QUAD_POS;
    LFS(0, F_1_LM2);
    STFS(QUAD_POS, 1);
    FILLF(R(3) + 4, 1, 3);
    STFS(R(3) + 16, 0);
    STFS(R(3) + 20, 1);
    STFS(R(3) + 24, 0);
    STFS(R(3) + 28, 0);
    STFS(R(3) + 32, 1);
    STFS(R(3) + 36, 0);
    STFS(R(3) + 40, 1);
    STFS(R(3) + 44, 1);
}

/* ================================================================== four static objects of 32 bytes */
/* 0x800D0910: (by use) clear it */
static void obj_ctor(GM_CTX) {
    LFS(0, F_0_OBJ);
    R(0) = 0;
    FILLF(R(3), 0, 7);
    gm_set_u16(R(3) + 28, (uint16_t)R(0));
}

/* 0x800D0940: (by use) (deleting) */
static void obj_dtor(GM_CTX) {
    I2_FN(0x800D0940u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0 && CMPS(R(4), 0) > 0) {
        BL(0x800D0968u, hle___dl__FPv);
    }
    R(3) = R(31);
}

/* 0x800D0980: (by use) the static array's destructor */
static void obj_array_dtor(GM_CTX) {
    R(3) = OBJS;
    R(5) = 32;
    R(4) = OBJ_DTOR;
    R(6) = 4;
    __destroy_arr_802DCA98(ctx, base);
}

/* ================================================================== PauseManager_c, the pause (StageC4 in Newer's names) */
/* 0x800D09A0: PauseManager_c::PauseManager_c */
static void pause_ctor(GM_CTX) {
    R(0) = 0;
    R(4) = VT_PAUSE;
    gm_set_u32(R(3) + PA_VTABLE, R(4));
    gm_set_u8(R(3) + PA_FLAGS, (uint8_t)R(0));
    gm_set_u32(PAUSE_P, R(3));
    gm_set_u8(PAUSE_STOP, (uint8_t)R(0));
    gm_set_u8(R(3) + PA_CLOSED, (uint8_t)R(0));
}

/* 0x800D09D0: PauseManager_c::~PauseManager_c (deleting) */
static void pause_dtor(GM_CTX) {
    I2_FN(0x800D09D0u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(0) = 0;
        gm_set_u32(PAUSE_P, R(0));
        gm_set_u8(PAUSE_ENABLE, (uint8_t)R(0));
        if (CMPS(R(4), 0) > 0) {
            BL(0x800D0A04u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x800D0A20: (by use) whether it is the coin battle */
static void pause_init_mode(GM_CTX) {
    R(4) = gm_u32(GAME_MODE);
    R(0) = 0;
    R(4) = R(4) - 1;
    R(4) = cntlzw(R(4));
    R(4) = R(4) >> 5;
    gm_set_u8(PAUSE_VS, (uint8_t)R(4));
    gm_set_u8(R(3) + PA_LOCK, (uint8_t)R(0));
}

/* 0x800D0A40: (by use) nothing paused */
static void pause_init(GM_CTX) {
    R(4) = 0;
    gm_set_u8(R(3) + PA_FLAGS, (uint8_t)R(4));
    R(0) = 1;
    gm_set_u32(R(3) + PA_STATE, R(4));
    gm_set_u32(R(3) + PA_SELECT, R(4));
    gm_set_u8(R(3) + PA_LEAVE, (uint8_t)R(4));
    gm_set_u8(PAUSE_ENABLE, (uint8_t)R(0));
    gm_set_u8(PAUSE_STOP, (uint8_t)R(4));
    gm_set_u8(R(3) + PA_REQUEST, (uint8_t)R(4));
    gm_set_u8(R(3) + PA_GUIDE, (uint8_t)R(4));
}

/* 0x800D0A70: (by use) run the state (PAUSE_STATES) */
static void pause_execute(GM_CTX) {
    I2_FN(0x800D0A70u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x800D0A88u, hle_fn_800B3B20);
    if (CMPS(R(3), 0) != 0) return;
    R(0) = gm_u8(R(31) + PA_FLAGS);
    R(0) = R(0) & PF_OPENING;
    if (CMPS(R(0), 0) != 0) {
        R(3) = gm_u8(R(31) + PA_FLAGS);
        R(0) = 1;
        R(3) = R(3) | PF_PAUSED;
        gm_set_u8(PAUSE_STOP, (uint8_t)R(0));
        R(0) = R(3) & 0xFBu;
        CMPS(R(0), 0);
        gm_set_u8(R(31) + PA_FLAGS, (uint8_t)R(0));
    }
    R(0) = gm_u32(R(31) + PA_STATE);
    R(4) = PAUSE_STATES;
    R(3) = sp + 8;
    R(0) = (uint32_t)((int32_t)R(0) * 12);
    R(6) = R(4) + R(0);
    R(5) = gm_u32(R(4) + R(0));
    R(4) = gm_u32(R(6) + 4);
    R(0) = gm_u32(R(6) + 8);
    gm_set_u32(sp + 8, R(5));
    gm_set_u32(sp + 12, R(4));
    gm_set_u32(sp + 16, R(0));
    BL(0x800D0AE8u, __ptmf_test_802DCB90);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        R(12) = sp + 8;
        BL(0x800D0AFCu, __ptmf_scall_802DCBFC);
    }
}

/* 0x800D0B20: PauseManager_c::setPauseEnable(enable) */
static void pause_setPauseEnable(GM_CTX) {
    if (CMPS(R(4), 0) == 0) {
        R(0) = gm_u8(R(3) + PA_FLAGS);
        R(0) = R(0) | PF_DISABLED;
        gm_set_u8(R(3) + PA_FLAGS, (uint8_t)R(0));
    } else {
        R(0) = gm_u8(R(3) + PA_FLAGS);
        R(0) = R(0) & 0xFDu;
        CMPS(R(0), 0);
        gm_set_u8(R(3) + PA_FLAGS, (uint8_t)R(0));
    }
}

/* 0x800D0B50: (by use; named after GXGetTexObjMipMap, the same code, in the symbols) */
static void pause_isDisabled(GM_CTX) {
    R(0) = gm_u8(R(3) + PA_FLAGS);
    R(3) = (R(0) >> 1) & 0x1u;
}

/* 0x800D0B60: (by use) state 0: open the window when asked */
static void pause_state_none(GM_CTX) {
    I2_FN(0x800D0B60u);
    NV_R(31, 0);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + PA_REQUEST);
    gm_set_u8(R(3) + PA_CLOSED, (uint8_t)R(31));
    if (CMPS(R(0), 0) == 0) return;
    BL(0x800D0B90u, hle_fn_80101960);
    R(0) = gm_u8(R(30) + PA_FLAGS);
    R(6) = 1;
    gm_set_u32(R(30) + PA_STATE, R(6));
    R(0) = R(0) | PF_PAUSED;
    gm_set_u8(R(30) + PA_FLAGS, (uint8_t)R(0));
    R(5) = PY_PLAYER_TYPE;
    gm_set_u32(R(30) + PA_SELECT, R(31));
    gm_set_u32(R(30) + PA_S_16, R(31));
    gm_set_u8(R(30) + PA_LEAVE, (uint8_t)R(31));
    R(4) = gm_u32(PAUSEWINDOW_P);
    gm_set_u8(R(4) + PW_OPEN, (uint8_t)R(6));
    R(0) = gm_u32(R(30) + PA_PLAYER);
    R(4) = gm_u32(PAUSEWINDOW_P);
    R(0) = R(0) << 2;
    R(0) = gm_u32(R(5) + R(0));
    gm_set_u32(R(4) + PW_PLAYER, R(0));
    gm_set_u32(R(3) + 1080, R(6));
}

/* 0x800D0BF0: (by use) state 1 */
static void pause_state_open(GM_CTX) {
    R(0) = 2;
    gm_set_u32(R(3) + PA_STATE, R(0));
}

/* 0x800D0C00: (by use) move the line */
static void pause_setSelect(GM_CTX) {
    I2_FN(0x800D0C00u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(4), 0) < 0) {
        NV_R(31, 0);
    }
    if (CMPS(R(31), 2) >= 0) {
        NV_R(31, 1);
    }
    R(0) = gm_u32(R(3) + PA_SELECT);
    if (CMPS(R(0), R(31)) == 0 ||
        (CMPS(R(31), 1) == 0 && (BL(0x800D0C4Cu, hle_isNowCourseClear__8dGameComFv), CMPS(R(3), 0) == 0) && (R(3) = START_GAME_INFO, R(0) = gm_u8(R(3) + 13), CMPU(R(0), 35) != 0))) {
        return;
    }
    R(3) = START_GAME_INFO;
    R(3) = gm_u8(R(3) + 13);
    R(0) = R(3) + 224;
    R(0) = R(0) & 0xFFu;
    if (CMPU(R(0), 2) > 0) {
        R(3) = gm_u32(PAUSEWINDOW_P);
        gm_set_u32(R(3) + PW_SELECT, R(31));
        gm_set_u32(R(30) + PA_SELECT, R(31));
    }
}

/* 0x800D0CB0: (by use) the pausing player's buttons and HOME / Plus */
static void pause_control(GM_CTX) {
    SAVEGPR_FN(0x800D0CB0u, 32);
    NV_R(31, R(3));
    R(3) = (uint32_t)-6; BL(0x800D0CD0u, hle_isGameStop__8dGameComFUl);
    if (CMPS(R(3), 0) != 0) return;
    NV_R(26, gm_u32(R(31) + PA_PLAYER));
    NV_R(27, gm_u32(R(31) + PA_SELECT));
    R(3) = R(26); BL(0x800D0CE8u, hle_getPlayer__9daPyMng_cFi);
    if (CMPS(R(3), 0) == 0) return;
    R(3) = gm_u32(PAUSEWINDOW_P);
    if (CMPS(R(3), 0) == 0) return;
    R(0) = gm_u8(R(3) + PW_BUSY);
    if (CMPS(R(0), 0) != 0) return;
    NV_R(28, R(26) << 2);
    R(3) = PAD_CORES;
    NV_R(29, gm_u32(GAMEKEY_P));
    R(3) = gm_u32(R(3) + R(28)); R(4) = 2304; VCALL(0x800D0D34u, R(3), 0, 32);
    NV_R(30, R(3));
    R(3) = R(26); BL(0x800D0D40u, hle__Z47CheckIfMenuShouldBeCancelledForSpecifiedWiimotei);
    R(4) = R(29) + R(28);
    R(4) = gm_u32(R(4) + GK_CORE);
    R(0) = gm_u32(R(4) + GKC_TRIG);
    R(0) = R(0) & BTN_PLUS;
    if (CMPS(R(0), 0) != 0 || CMPS(R(3), 0) != 0 || CMPS(R(30), 0) != 0) {
        if (CMPS(R(0), 0) != 0 || CMPS(R(3), 0) != 0) {
            R(3) = R(31); BL(0x800D0D7Cu, hle_fn_800D0E90);
        }
        if (CMPS(R(30), 0) == 0) {
            R(3) = gm_u32(SND_AUDIO_MGR_P); R(4) = 122; R(5) = 1; BL(0x800D0DECu, hle_startSystemSe__11SndAudioMgrFUiUl);
            R(3) = gm_u32(PAUSEWINDOW_P);
            R(0) = 1;
            gm_set_u8(R(3) + PW_CANCEL, (uint8_t)R(0));
        } else {
            R(0) = gm_u32(R(31) + PA_SELECT);
            if (CMPS(R(0), 1) == 0 &&
                (BL(0x800D0D94u, hle_isNowCourseClear__8dGameComFv), CMPS(R(3), 0) == 0) &&
                (R(3) = START_GAME_INFO, R(0) = gm_u8(R(3) + 13), CMPU(R(0), 35) != 0)) {
                return;
            }
            R(3) = R(31); BL(0x800D0DB8u, hle_fn_800D0E90);
            R(3) = gm_u32(PAUSEWINDOW_P);
            R(0) = 1;
            R(4) = 121;
            R(5) = 1;
            gm_set_u8(R(3) + PW_DECIDE, (uint8_t)R(0));
            gm_set_u8(R(31) + PA_LEAVE, (uint8_t)R(0));
            R(3) = gm_u32(SND_AUDIO_MGR_P); BL(0x800D0DD8u, hle_startSystemSe__11SndAudioMgrFUiUl);
        }
    } else {
        R(3) = gm_u32(R(4) + GKC_TRIG);
        R(0) = R(3) & BTN_DOWN;
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(31); R(4) = R(27) + 1; BL(0x800D0E14u, hle_fn_800D0C00);
        } else {
            R(0) = R(3) & BTN_UP;
            if (CMPS(R(0), 0) != 0) {
                R(3) = R(31); R(4) = R(27) - 1; BL(0x800D0E2Cu, hle_fn_800D0C00);
            }
        }
    }
}

/* 0x800D0E50: (by use) state 2 */
static void pause_state_select(GM_CTX) {
    I2_FN(0x800D0E50u);
    NV_R(31, R(3));
    BL(0x800D0E68u, hle_fn_80101960);
    R(3) = R(31); BL(0x800D0E70u, hle_fn_800D0CB0);
}

/* 0x800D0E90: (by use) close the window */
static void pause_close(GM_CTX) {
    I2_FN(0x800D0E90u);
    NV_R(29, R(3));
    BL(0x800D0EB0u, hle_fn_80101960);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 1;
        gm_set_u32(R(3) + 1088, R(0));
    }
    R(3) = gm_u8(R(29) + PA_FLAGS);
    R(4) = 3;
    R(0) = 0;
    gm_set_u32(R(29) + PA_STATE, R(4));
    R(3) = R(3) & 0xFBu;
    CMPS(R(3), 0);
    NV_R(30, 0);
    gm_set_u8(R(29) + PA_REQUEST, (uint8_t)R(0));
    NV_R(31, 0);
    gm_set_u8(R(29) + PA_FLAGS, (uint8_t)R(3));
    for (;;) {
        R(0) = gm_u32(REMOCON_P);
        R(3) = R(0) + R(31); R(3) = gm_u32(R(3) + RM_CONNECT); BL(0x800D0EF4u, hle_fn_800DC990);
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 4);
        if (CMPS(R(30), 4) >= 0) return;
        GM_LOOP();
    }
}

/* 0x800D0F20: (by use) state 3: closed - on with the game, or the question before leaving */
static void pause_state_close(GM_CTX) {
    R(4) = gm_u32(PAUSEWINDOW_P);
    R(0) = gm_u8(R(4) + PW_OPEN);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u8(R(3) + PA_LEAVE);
    R(4) = 0;
    R(5) = 1;
    gm_set_u32(R(3) + PA_STATE, R(4));
    gm_set_u8(R(3) + PA_CLOSED, (uint8_t)R(5));
    if (CMPS(R(0), 0) == 0 || (R(0) = gm_u32(R(3) + PA_SELECT), gm_set_u8(R(3) + PA_LEAVE, (uint8_t)R(4)), CMPS(R(0), 1) != 0)) {
        R(0) = 0;
        gm_set_u8(PAUSE_STOP, (uint8_t)R(0));
        R(0) = gm_u8(R(3) + PA_FLAGS);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + PA_FLAGS, (uint8_t)R(0));
        return;
    }
    R(4) = gm_u32(STAGE_P);
    R(6) = gm_u32(R(4) + ST_YES_NO);
    gm_set_u8(R(6) + YN_OPEN, (uint8_t)R(5));
    R(0) = gm_u32(GAME_FLAG);
    R(0) = R(0) & 0x10u;
    if (CMPS(R(0), 0) != 0) {
        R(0) = 13;
        gm_set_u32(R(6) + YN_MSG, R(0));
    } else {
        R(4) = START_GAME_INFO;
        R(0) = gm_u8(R(4) + 13);
        if (CMPU(R(0), 40) != 0) {
            R(0) = 12;
            gm_set_u32(R(6) + YN_MSG, R(0));
        } else {
            R(0) = 26;
            gm_set_u32(R(6) + YN_MSG, R(0));
        }
    }
    R(4) = 1;
    R(0) = 5;
    gm_set_u32(R(3) + PA_YES_NO, R(4));
    gm_set_u32(R(3) + PA_STATE, R(0));
}

/* 0x800D0FE0: (by use) state 5: the question's answer */
static void pause_state_ask(GM_CTX) {
    SAVEGPR_FN(0x800D0FE0u, 32);
    R(4) = gm_u32(STAGE_P);
    NV_R(31, R(3));
    NV_R(30, gm_u32(R(4) + ST_YES_NO));
    R(0) = gm_u8(R(30) + YN_BUSY);
    if (CMPS(R(0), 0) != 0) return;
    NV_R(28, gm_u32(R(3) + PA_YES_NO));
    NV_R(29, gm_u32(GAMEKEY_P));
    R(3) = gm_u32(R(3) + PA_PLAYER); BL(0x800D101Cu, hle_getPlayer__9daPyMng_cFi);
    if (CMPS(R(3), 0) == 0) return;
    NV_R(27, gm_u32(R(31) + PA_PLAYER));
    R(5) = R(27) << 2;
    R(3) = R(29) + R(5);
    R(3) = gm_u32(R(3) + GK_CORE);
    R(3) = gm_u32(R(3) + GKC_TRIG);
    R(0) = R(3) & BTN_RIGHT;
    if (CMPS(R(0), 0) != 0 && CMPS(R(28), 1) == 0) {
        NV_R(28, 0);
    }
    R(0) = R(3) & BTN_LEFT;
    if (CMPS(R(0), 0) != 0 && CMPS(R(28), 0) == 0) {
        NV_R(28, 1);
    }
    R(0) = gm_u32(R(31) + PA_YES_NO);
    if (CMPS(R(28), R(0)) != 0) {
        gm_set_u32(R(31) + PA_YES_NO, R(28));
        gm_set_u32(R(30) + YN_SELECT, R(28));
        return;
    }
    R(4) = 2304; R(3) = PAD_CORES; R(3) = gm_u32(R(3) + R(5)); VCALL(0x800D1098u, R(3), 0, 32);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(30) + YN_DECIDE, (uint8_t)R(0));
        if (CMPS(R(28), 0) == 0) {
            gm_set_u8(R(30) + YN_YES, (uint8_t)R(0));
        }
        R(0) = 6;
        gm_set_u32(R(31) + PA_STATE, R(0));
    } else {
        R(3) = R(27); BL(0x800D10C8u, hle__Z47CheckIfMenuShouldBeCancelledForSpecifiedWiimotei);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 1;
            gm_set_u8(R(30) + YN_CANCEL, (uint8_t)R(3));
            R(0) = 6;
            gm_set_u32(R(30) + YN_SELECT, R(3));
            gm_set_u32(R(31) + PA_STATE, R(0));
        }
    }
}

/* 0x800D1100: (by use) state 6: back to the window, or leave the course (or the title) */
static void pause_state_answer(GM_CTX) {
    I2_FN(0x800D1100u);
    R(4) = gm_u32(STAGE_P);
    R(4) = gm_u32(R(4) + ST_YES_NO);
    R(0) = gm_u8(R(4) + YN_BUSY);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u32(R(4) + YN_SELECT);
    if (CMPS(R(0), 1) == 0) {
        R(4) = 1;
        gm_set_u8(R(3) + PA_REQUEST, (uint8_t)R(4));
        R(0) = 0;
        gm_set_u8(PAUSE_STOP, (uint8_t)R(4));
        gm_set_u32(R(3) + PA_STATE, R(0));
        return;
    }
    R(0) = gm_u32(GAME_FLAG);
    R(0) = R(0) & 0x10u;
    if (CMPS(R(0), 0) == 0) {
        R(3) = 3;
        R(4) = 0;
        R(5) = 2; R(6) = 5; BL(0x800D1180u, hle_setNextScene__10dScStage_cFUsiQ210dScStage_c6Exit_eQ28dFader_c12fader_type_e);
    } else {
        R(3) = 5; BL(0x800D1158u, hle_setFader__8dFader_cFQ28dFader_c12fader_type_e);
        R(3) = 11; R(4) = 0; R(5) = 0; BL(0x800D1168u, hle_DoSceneChange__FUsUiUi);
    }
}

/* 0x800D1190: (by use) state 4: the control guide */
static void pause_state_guide(GM_CTX) {
    R(4) = gm_u32(GUIDE_P);
    R(0) = gm_u8(R(4) + OG_OPEN);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u8(R(3) + PA_GUIDE);
    if (CMPS(R(0), 0) == 0) {
        R(0) = 1;
        gm_set_u8(R(3) + PA_REQUEST, (uint8_t)R(0));
        gm_set_u8(PAUSE_STOP, (uint8_t)R(0));
    } else {
        R(0) = 0;
        gm_set_u8(R(3) + PA_GUIDE, (uint8_t)R(0));
        gm_set_u8(R(3) + PA_REQUEST, (uint8_t)R(0));
        gm_set_u8(PAUSE_STOP, (uint8_t)R(0));
        R(0) = gm_u8(R(3) + PA_FLAGS);
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + PA_FLAGS, (uint8_t)R(0));
    }
    R(0) = 0;
    gm_set_u32(R(3) + PA_STATE, R(0));
}

/* 0x800D11F0: (by use) player n pauses */
static void pause_request(GM_CTX) {
    I2_FN(0x800D11F0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31); BL(0x800D1214u, hle_getPlayer__9daPyMng_cFi);
    R(0) = 1;
    gm_set_u8(R(30) + PA_REQUEST, (uint8_t)R(0));
    R(4) = 124;
    R(5) = 1;
    gm_set_u8(PAUSE_STOP, (uint8_t)R(0));
    gm_set_u32(R(30) + PA_PLAYER, R(31));
    R(3) = gm_u32(SND_AUDIO_MGR_P); BL(0x800D1234u, hle_startSystemSe__11SndAudioMgrFUiUl);
    R(3) = 1; BL(0x800D123Cu, VIEnableDimming_801BE2F0);
}

/* 0x800D1260: (by use) may someone pause now, and does someone */
static void pause_check(GM_CTX) {
    I2_FN(0x800D1260u);
    NV_R(31, R(3));
    BL(0x800D1280u, hle_GXGetTexObjMipMap);
    if (CMPS(R(3), 0) != 0) return;
    R(0) = gm_u8(R(31) + PA_LOCK);
    if (CMPS(R(0), 0) != 0) return;
    R(3) = (uint32_t)-2; BL(0x800D12A0u, hle_isGameStop__8dGameComFUl);
    if (CMPS(R(3), 0) != 0) return;
    BL(0x800D12ACu, hle_fn_80101960);
    R(0) = gm_u32(R(3) + 1084);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u8(R(31) + PA_FLAGS);
    R(0) = R(0) & PF_PAUSED;
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u8(PAUSE_STOP);
    if (CMPS(R(0), 0) != 0) return;
    R(3) = gm_u32(GAME_MODE);
    if (CMPS(R(3), 2) == 0) return;
    R(0) = gm_u8(STAFF_CREDIT);
    if (CMPS(R(0), 0) != 0 ||
        (CMPS(R(3), 0) == 0 && (R(3) = gm_u32(GUIDE_P), R(0) = gm_u8(R(3) + OG_SHOWN), CMPS(R(0), 0) != 0))) {
        return;
    }
    R(3) = gm_u32(FADER_P); VCALL(0x800D1318u, R(3), 0, 16);
    R(0) = R(3) - 1;
    R(0) = cntlzw(R(0));
    R(0) = R(0) >> 5;
    if (CMPS(R(0), 0) == 0) return;
    R(3) = gm_u32(STAGE_ACTOR_MNG_P);
    if (CMPS(R(3), 0) != 0 && (R(0) = gm_u8(R(3) + 3019), CMPS(R(0), 0) != 0)) return;
    R(0) = gm_u16(SCENE_NEXT);
    if (CMPU(R(0), 750) != 0) return;
    R(0) = gm_u32(GAME_MODE);
    NV_R(30, gm_u32(GAMEKEY_P));
    if (CMPS(R(0), 1) == 0 || CMPS(R(0), 4) == 0 || (R(0) = gm_u8(R(31) + PA_GUIDE), CMPS(R(0), 0) != 0)) {
        R(3) = gm_u32(INFO_P);
        R(0) = gm_u8(R(3) + 2906);
        if (CMPS(R(0), 0) != 0) return;
        R(3) = 0; BL(0x800D1388u, hle_fn_8005F880);
        if (CMPS(R(3), 0) != 0 && (R(3) = gm_u32(R(30) + GK_CORE), R(4) = 16, BL(0x800D139Cu, hle_fn_800B63A0), CMPS(R(3), 0) != 0)) {
            R(0) = gm_u32(GAME_MODE);
            if (CMPS(R(0), 1) != 0) {
                R(0) = 1;
                gm_set_u8(PAUSE_STOP, (uint8_t)R(0));
            } else {
                R(3) = R(31); R(4) = 0; BL(0x800D13BCu, hle_fn_800D11F0);
                R(3) = gm_u8(R(31) + PA_FLAGS);
                R(4) = 0;
                R(0) = 4;
                gm_set_u8(R(31) + PA_REQUEST, (uint8_t)R(4));
                R(3) = R(3) | PF_PAUSED;
                gm_set_u8(R(31) + PA_FLAGS, (uint8_t)R(3));
                gm_set_u32(R(31) + PA_STATE, R(0));
            }
            R(3) = gm_u32(GUIDE_P);
            R(0) = 1;
            gm_set_u8(R(3) + OG_OPEN, (uint8_t)R(0));
            return;
        }
    }
    NV_R(29, 0);
    for (;;) {
        R(3) = R(29); BL(0x800D1400u, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0 &&
            (R(3) = gm_u32(R(30) + 4), R(0) = gm_u32(R(3) + 28), R(0) = R(0) & 0x10u, CMPS(R(0), 0) != 0) &&
            (R(3) = (uint32_t)(int32_t)(int8_t)R(29), BL(0x800D1420u, hle_fn_8005F880), CMPS(R(3), 0) != 0)) {
            R(3) = R(31); R(4) = R(29); BL(0x800D1434u, hle_fn_800D11F0);
        }
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 4);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
    R(0) = gm_u8(PAUSE_ENABLE);
    R(3) = 0;
    if (CMPS(R(0), 0) != 0 && (R(0) = gm_u8(PAUSE_STOP), CMPS(R(0), 0) != 0)) {
        R(3) = 1;
    }
    if (CMPS(R(3), 0) == 0) return;
    NV_R(29, 0);
    NV_R(31, 0);
    for (;;) {
        R(0) = gm_u32(REMOCON_P);
        R(3) = R(0) + R(31); R(3) = gm_u32(R(3) + RM_CONNECT); BL(0x800D1484u, hle_fn_800DC9A0);
        NV_R(29, R(29) + 1);
        NV_R(31, R(31) + 4);
        if (CMPS(R(29), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x800D14B0: (by use) show the control guide */
static void pause_openGuide(GM_CTX) {
    R(3) = gm_u32(GUIDE_P);
    R(4) = 1;
    gm_set_u8(R(3) + OG_OPEN, (uint8_t)R(4));
    R(0) = gm_u32(GAME_MODE);
    if (CMPS(R(0), 0) == 0) {
        R(3) = gm_u32(GUIDE_P);
        gm_set_u8(R(3) + OG_SHOWN, (uint8_t)R(4));
    }
}

/* 0x800D14E0: (by use) */
static void pause_isGuide(GM_CTX) {
    R(3) = gm_u32(GUIDE_P);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u8(R(3) + OG_SHOWN);
    } else {
        R(3) = 0;
    }
}

/* ================================================================== dPc_c, a player on a pole */
/* 0x800D1500: dPc_c::set(owner, mask) */
static void pc_set(GM_CTX) {
    gm_set_u32(R(3) + PC_OWNER, R(4));
    gm_set_u8(R(3) + PC_MASK, (uint8_t)R(5));
}

/* 0x800D1510: dPc_c::check(kind): grip the first pole in reach */
static void pc_check(GM_CTX) {
    I2_FN(0x800D1510u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + PC_POLE);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0;
        return;
    }
    NV_R(31, gm_u32(POLES));
    for (;;) {
        if (CMPS(R(31), 0) == 0) {
            R(3) = 0;
            return;
        }
        GM_LOOP();
        R(0) = gm_u32(R(29) + PC_OLD_POLE);
        if (CMPU(R(0), R(31)) != 0 &&
            (R(3) = R(29), R(4) = R(31), R(5) = R(30), BL(0x800D1560u, hle_fn_800D16B0), CMPS(R(3), 0) != 0)) {
            break;
        }
        NV_R(31, gm_u32(R(31) + PL_PREV));
    }
    gm_set_u32(R(29) + PC_POLE, R(31));
    R(3) = gm_u32(R(29) + PC_OWNER);
    gm_set_u32(R(29) + PC_OLD_POLE, R(31));
    LFS(2, F_0_5_PC);
    LFS(0, R(3) + AC_SPEED_F);
    STFS(R(29) + PC_SPEED, 0);
    LFS(1, F_2_PC);
    LFS(0, R(3) + AC_DELTA_Y);
    LFS(3, R(3) + AC_DELTA_X);
    FS(2, F(2) * F(0));
    LFS(0, F_M4);
    STFS(R(29) + PC_POS_X, 3);
    FS(1, F(1) + F(2));
    STFS(R(29) + PC_POS_Y, 1);
    if (FLT(F(3), F(0))) {
        STFS(R(29) + PC_POS_X, 0);
    } else {
        LFS(0, F_4_PC);
        if (FGT(F(3), F(0))) {
            STFS(R(29) + PC_POS_X, 0);
        }
    }
    LFS(1, R(29) + PC_POS_Y);
    LFS(0, F_2_PC);
    if (FLT(F(1), F(0))) {
        STFS(R(29) + PC_POS_Y, 0);
    } else {
        LFS(0, F_3);
        if (FGT(F(1), F(0))) {
            STFS(R(29) + PC_POS_Y, 0);
        }
    }
    R(5) = 0;
    R(0) = 30;
    gm_set_u16(R(29) + PC_WAIT, (uint16_t)R(5));
    R(3) = 1;
    R(4) = gm_u32(R(29) + PC_OWNER);
    gm_set_u8(R(29) + PC_TIMER, (uint8_t)R(0));
    gm_set_u8(R(29) + PC_RESULT, (uint8_t)R(5));
    LFS(0, R(4) + AC_SPEED_F);
    STFS(R(31) + PL_SPEED, 0);
}

/* 0x800D1640: dPc_c::chkTimer */
static void pc_chkTimer(GM_CTX) {
    R(4) = gm_u8(R(3) + PC_TIMER);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u8(R(3) + PC_TIMER, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(3) + PC_TIMER);
    if (CMPS(R(0), 0) == 0) {
        R(0) = 0;
        gm_set_u32(R(3) + PC_OLD_POLE, R(0));
    }
    R(0) = gm_u32(R(3) + PC_POLE);
    if (CMPS(R(0), 0) == 0) return;
    R(4) = (uint32_t)(int32_t)gm_s16(R(3) + PC_WAIT);
    if (CMPS(R(4), 0) > 0) {
        R(0) = R(4) - 1;
        gm_set_u16(R(3) + PC_WAIT, (uint16_t)R(0));
        return;
    }
    R(4) = gm_u8(R(3) + PC_SEG);
    R(0) = gm_u8(R(3) + PC_OLD_SEG);
    if (CMPU(R(4), R(0)) != 0) {
        R(0) = 2;
        gm_set_u16(R(3) + PC_WAIT, (uint16_t)R(0));
    }
}

/* 0x800D16B0: (by use) a pole's check by its type */
static void pc_check_pole(GM_CTX) {
    I2_FN(0x800D16B0u);
    R(6) = PC_CHECK;
    R(0) = gm_u8(R(4) + PL_TYPE);
    R(0) = (uint32_t)((int32_t)R(0) * 12);
    R(12) = R(6) + R(0);
    BL(0x800D16D4u, __ptmf_scall_802DCBFC);
}

/* 0x800D16F0: (by use) the straight pole: a point of it, every 8 units, in reach of the player */
static void pc_check_straight(GM_CTX) {
    I2_FN(0x800D16F0u);
    const gptr sp = gm_frame_sp;
    NV_R(30, R(4));
    NV_R(29, 1);
    NV_R(28, R(3));
    R(5) = gm_u8(R(3) + PC_MASK);
    R(0) = gm_u8(R(4) + PS_MASK);
    R(0) = R(5) & R(0);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = R(30); VCALL(0x800D179Cu, R(30), 0, VT_PS_ANGLE);
    gm_set_u16(sp + 10, (uint16_t)R(3));
    R(4) = sp + 10;
    NV_R(31, R(3));
    psq_l(ctx, base, 1, R(4), 1, 3);
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x800D17B8u, hle_SinFIdx__Q24nw4r4mathFf);
    gm_set_u16(sp + 8, (uint16_t)R(31));
    R(3) = sp + 8;
    FMR(28, 1);
    psq_l(ctx, base, 1, R(3), 1, 3);
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x800D17D4u, hle_CosFIdx__Q24nw4r4mathFf);
    R(3) = gm_u32(R(28) + PC_OWNER);
    FMR(29, 1);
    LFS(27, F_4_PC);
    R(0) = (uint32_t)(int32_t)(int16_t)R(31);
    LFS(24, R(3) + AC_CENTER_Y);
    NV_R(31, 0u - R(0));
    LFS(30, F_2_PC);
    LFS(1, R(30) + PS_LENGTH);
    FMR(31, 27);
    FS(0, F(30) * F(24));
    LFS(22, R(3) + AC_POS_Y);
    FS(26, F(1) - F(27));
    LFS(25, R(3) + AC_CENTER_X);
    LFS(23, R(3) + AC_POS);
    FS(21, F(22) + F(0));
    LFS(20, F_8);
    for (;;) {
        if (!FLE(F(27), F(26))) {
            R(3) = 0;
            return;
        }
        GM_LOOP();
        FS(1, F(27) * F(28));
        LFS(2, R(30) + PS_POS_X);
        FS(0, F(27) * F(29));
        LFS(3, R(30) + PS_POS_Y);
        FS(1, F(2) - F(1));
        FS(2, F(0) + F(3));
        FS(0, F(23) - F(1));
        FABS(0, 0);
        F(0) = frsp(F(0));
        if (FLE(F(0), F(31)) &&
            (FS(0, F(21) - F(2)), FABS(0, 0), F(0) = frsp(F(0)), FLE(F(0), F(31)) || (FS(0, F(22) - F(2)), FABS(0, 0), F(0) = frsp(F(0)), FLE(F(0), F(31))))) {
            R(5) = gm_u32(R(28) + PC_OWNER);
            R(3) = sp + 16;
            LFS(2, R(30) + PS_POS_X);
            R(4) = (uint32_t)(int32_t)(int16_t)R(31);
            LFS(1, R(5) + AC_POS);
            LFS(0, R(5) + AC_POS_Y);
            FS(1, F(25) + F(1));
            LFS(3, R(30) + PS_POS_Y);
            FS(0, F(24) + F(0));
            FS(1, F(1) - F(2));
            FS(2, F(0) - F(3));
            STFS(sp + 24, 1);
            STFS(sp + 28, 2);
            BL(0x800D18B0u, hle_fn_800B3000);
            LFS(2, sp + 20);
            FS(0, F(30) * F(24));
            LFS(3, sp + 16);
            FS(1, F(2) - F(24));
            STFS(sp + 28, 2);
            STFS(R(28) + PC_LENGTH, 1);
            R(0) = gm_u8(R(30) + PS_FLAGS);
            LFS(1, R(30) + PS_LENGTH);
            R(0) = R(0) & PO_NO_OUT;
            STFS(sp + 24, 3);
            FS(2, F(1) - F(0));
            if (CMPS(R(0), 0) == 0) {
                FNEG(1, 24);
            } else {
                LFS(1, F_0_PC);
            }
            LFS(0, R(28) + PC_LENGTH);
            if (FLE(F(0), F(2)) && FGE(F(0), F(1))) break;
        }
        FS(27, F(27) + F(20));
    }
    R(0) = gm_u32(R(30) + PS_PCS);
    R(3) = R(0);
    for (;;) {
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
        if (CMPU(R(3), R(28)) == 0) {
            NV_R(29, 0);
            break;
        }
        R(3) = gm_u32(R(3) + PC_NEXT);
    }
    if (CMPS(R(29), 0) != 0) {
        gm_set_u32(R(28) + PC_NEXT, R(0));
        gm_set_u32(R(30) + PS_PCS, R(28));
    }
    R(3) = 1;
}

/* 0x800D19E0: (by use) the polyline: ... along its segments */
static void pc_check_line(GM_CTX) {
    SAVEGPR_FN(0x800D19E0u, 80);
    const gptr sp = gm_frame_sp;
    NV_R(28, R(3));
    NV_R(29, R(4));
    if (CMPS(R(5), 0) == 0) {
        LFS(28, F_4_PC);
    } else {
        LFS(28, F_16);
    }
    R(3) = gm_u8(R(3) + PC_MASK);
    NV_R(31, 1);
    R(0) = gm_u8(R(4) + PL_MASK);
    R(0) = R(3) & R(0);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = gm_u32(R(4) + PL_ANGLES);
    R(4) = sp + 14;
    NV_R(27, (uint32_t)(int32_t)gm_s16(R(3)));
    gm_set_u16(sp + 14, (uint16_t)R(27));
    psq_l(ctx, base, 1, R(4), 1, 3);
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x800D1ABCu, hle_SinFIdx__Q24nw4r4mathFf);
    gm_set_u16(sp + 12, (uint16_t)R(27));
    R(3) = sp + 12;
    psq_l(ctx, base, 1, R(3), 1, 3);
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x800D1AD4u, hle_CosFIdx__Q24nw4r4mathFf);
    R(3) = gm_u32(R(28) + PC_OWNER);
    NV_R(26, sp + 10);
    LFS(27, F_4_PC);
    NV_R(25, sp + 8);
    LFS(24, R(3) + AC_CENTER_Y);
    NV_R(30, 0);
    LFS(29, F_2_PC);
    FMR(19, 27);
    LFS(1, R(29) + PL_LENGTH);
    FMR(31, 27);
    FS(0, F(29) * F(24));
    LFS(22, R(3) + AC_POS_Y);
    FS(26, F(1) - F(27));
    LFS(25, R(3) + AC_CENTER_X);
    NV_R(24, 0);
    FS(21, F(22) + F(0));
    LFS(23, R(3) + AC_POS);
    NV_R(23, 0);
    LFS(20, F_0_PC);
    NV_R(22, 0);
    LFS(30, F_0_00390625);
    LFS(18, F_8);
    for (;;) {
        if (!FLE(F(19), F(26))) {
            R(3) = 0;
            return;
        }
        GM_LOOP();
        R(3) = gm_u32(R(29) + PL_LENGTHS);
        LFS(0, R(3) + R(24));
        if (FGE(F(27), F(0))) {
            FS(27, F(27) - F(0));
            NV_R(23, R(23) + 2);
            FS(20, F(20) + F(0));
            NV_R(22, R(22) + 8);
            NV_R(30, R(30) + 1);
            NV_R(24, R(24) + 4);
        }
        R(3) = gm_u32(R(29) + PL_ANGLES);
        NV_R(27, (uint32_t)(int32_t)gm_s16(R(3) + R(23)));
        gm_set_u16(sp + 10, (uint16_t)R(27));
        psq_l(ctx, base, 0, R(26), 1, 3);
        FS(1, F(30) * F(0));
        BL(0x800D1B74u, hle_SinFIdx__Q24nw4r4mathFf);
        gm_set_u16(sp + 8, (uint16_t)R(27));
        FMR(17, 1);
        psq_l(ctx, base, 0, R(25), 1, 3);
        FS(1, F(30) * F(0));
        BL(0x800D1B88u, hle_CosFIdx__Q24nw4r4mathFf);
        R(0) = gm_u32(R(29) + PL_POINTS);
        FS(0, F(27) * F(1));
        FS(2, F(27) * F(17));
        LFS(1, R(22) + R(0));
        R(6) = R(0) + R(22);
        LFS(3, R(6) + 4);
        FS(1, F(2) + F(1));
        FS(2, F(3) - F(0));
        FS(0, F(23) - F(1));
        FABS(0, 0);
        F(0) = frsp(F(0));
        if (FLE(F(0), F(28)) &&
            (FS(0, F(21) - F(2)), FABS(0, 0), F(0) = frsp(F(0)), FLE(F(0), F(31)) || (FS(0, F(22) - F(2)), FABS(0, 0), F(0) = frsp(F(0)), FLE(F(0), F(31))))) {
            R(5) = gm_u32(R(28) + PC_OWNER);
            R(0) = 0u - R(27);
            LFS(2, R(6));
            R(3) = sp + 16;
            LFS(1, R(5) + AC_POS);
            R(4) = (uint32_t)(int32_t)(int16_t)R(0);
            LFS(3, R(6) + 4);
            LFS(0, R(5) + AC_POS_Y);
            FS(1, F(2) - F(1));
            FS(0, F(3) - F(0));
            FS(1, F(25) + F(1));
            FS(2, F(24) + F(0));
            STFS(sp + 24, 1);
            STFS(sp + 28, 2);
            BL(0x800D1C2Cu, hle_fn_800B3000);
            LFS(1, sp + 20);
            FS(3, F(29) * F(24));
            LFS(2, sp + 16);
            FS(0, F(1) - F(24));
            STFS(sp + 24, 2);
            STFS(sp + 28, 1);
            FS(0, F(20) + F(0));
            STFS(R(28) + PC_LENGTH, 0);
            R(0) = gm_u8(R(29) + PL_FLAGS);
            LFS(1, R(29) + PL_LENGTH);
            R(0) = R(0) & PO_NO_OUT;
            if (CMPS(R(0), 0) == 0) {
                FS(1, F(1) + F(24));
            }
            if (FGE(F(0), F(3)) && FLE(F(0), F(1))) break;
        }
        FS(19, F(19) + F(18));
        FS(27, F(27) + F(18));
    }
    R(0) = gm_u32(R(29) + PL_PCS);
    R(3) = R(0);
    for (;;) {
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
        if (CMPU(R(3), R(28)) == 0) {
            NV_R(31, 0);
            break;
        }
        R(3) = gm_u32(R(3) + PC_NEXT);
    }
    if (CMPS(R(31), 0) != 0) {
        gm_set_u32(R(28) + PC_NEXT, R(0));
        gm_set_u32(R(29) + PL_PCS, R(28));
    }
    gm_set_u8(R(28) + PC_LOW_SEG, (uint8_t)R(30));
    FS(1, F(0) - F(24));
    R(5) = 0;
    R(4) = 0;
    R(3) = gm_u8(R(29) + PL_SEGMENTS);
    R(0) = R(3) - 1;
    ctx->ctr = R(0);
    if (CMPU(R(0), 0) > 0) {
        for (;;) {
            R(3) = gm_u32(R(29) + PL_LENGTHS);
            LFS(0, R(3) + R(4));
            if (FLE(F(1), F(0)) || (FS(1, F(1) - F(0)), R(4) = R(4) + 4, R(5) = R(5) + 1, --ctx->ctr == 0)) break;
            GM_LOOP();
        }
    }
    gm_set_u8(R(28) + PC_SEG, (uint8_t)R(5));
    R(3) = 1;
    STFS(R(28) + PC_REST, 1);
}

/* 0x800D1DC0: (by use) the hanging line: its top first */
static void pc_check_hang(GM_CTX) {
    if (CMPS(R(5), 0) == 0) {
        LFS(1, F_4_PC);
    } else {
        LFS(1, F_16);
    }
    R(6) = gm_u8(R(3) + PC_MASK);
    R(0) = gm_u8(R(4) + PL_MASK);
    R(0) = R(6) & R(0);
    if (CMPS(R(0), 0) != 0) {
        R(7) = gm_u32(R(3) + PC_OWNER);
        R(6) = gm_u32(R(4) + PL_POINTS);
        LFS(2, R(7) + AC_POS);
        LFS(0, R(6));
        FS(0, F(2) - F(0));
        FABS(0, 0);
        F(0) = frsp(F(0));
        if (FLE(F(0), F(1))) {
            LFS(2, R(6) + 4);
            LFS(1, F_4_PC);
            LFS(3, R(7) + AC_POS_Y);
            FS(0, F(2) - F(1));
            if (FGE(F(3), F(0))) {
                FS(0, F(1) + F(2));
                if (FLE(F(3), F(0))) {
                    LFS(1, R(7) + AC_CENTER_Y);
                    LFS(0, F_2_PC);
                    FS(0, F(0) * F(1));
                    STFS(R(3) + PC_LENGTH, 0);
                    R(0) = gm_u8(R(4) + PL_FLAGS);
                    LFS(2, R(4) + PL_LENGTH);
                    R(0) = R(0) & PO_NO_OUT;
                    if (CMPS(R(0), 0) == 0) {
                        FS(2, F(2) + F(1));
                    }
                    if (FLE(F(0), F(2))) {
                        R(0) = gm_u32(R(4) + PL_PCS);
                        R(5) = 1;
                        R(6) = R(0);
                        for (;;) {
                            if (CMPS(R(6), 0) == 0) break;
                            GM_LOOP();
                            if (CMPU(R(6), R(3)) == 0) {
                                R(5) = 0;
                                break;
                            }
                            R(6) = gm_u32(R(6) + PC_NEXT);
                        }
                        if (CMPS(R(5), 0) != 0) {
                            gm_set_u32(R(3) + PC_NEXT, R(0));
                            gm_set_u32(R(4) + PL_PCS, R(3));
                        }
                        R(0) = 0;
                        gm_set_u8(R(3) + PC_LOW_SEG, (uint8_t)R(0));
                        FS(1, F(0) - F(1));
                        R(7) = 0;
                        R(5) = gm_u8(R(4) + PL_SEGMENTS);
                        R(6) = 0;
                        R(0) = R(5) - 1;
                        ctx->ctr = R(0);
                        if (CMPU(R(0), 0) > 0) {
                            for (;;) {
                                R(5) = gm_u32(R(4) + PL_LENGTHS);
                                LFS(0, R(5) + R(6));
                                if (FLE(F(1), F(0))) break;
                                FS(1, F(1) - F(0));
                                R(6) = R(6) + 4;
                                R(7) = R(7) + 1;
                                if (--ctx->ctr == 0) break;
                                GM_LOOP();
                            }
                        }
                        gm_set_u8(R(3) + PC_SEG, (uint8_t)R(7));
                        STFS(R(3) + PC_REST, 1);
                        R(3) = 1;
                        return;
                    }
                }
            }
        }
    }
    hle_fn_800D19E0(ctx, base);
}

/* 0x800D1F10: dPc_c::move(distance): along the pole, by its type */
static void pc_move(GM_CTX) {
    I2_FN(0x800D1F10u);
    NV_R(31, R(3));
    R(5) = gm_u32(R(3) + PC_POLE);
    if (CMPS(R(5), 0) == 0) {
        R(3) = 1;
    } else {
        R(0) = gm_u8(R(3) + PC_SEG);
        R(4) = 30;
        gm_set_u8(R(3) + PC_TIMER, (uint8_t)R(4));
        R(4) = PC_MOVE;
        gm_set_u8(R(3) + PC_OLD_SEG, (uint8_t)R(0));
        R(0) = gm_u8(R(5) + PL_TYPE);
        R(0) = (uint32_t)((int32_t)R(0) * 12);
        R(12) = R(4) + R(0);
        BL(0x800D1F60u, __ptmf_scall_802DCBFC);
        gm_set_u8(R(31) + PC_RESULT, (uint8_t)R(3));
    }
}

/* 0x800D1F80: (by use) (6 fixed, 2 the foot, 4 the top, 1 left it) */
static void pc_move_straight(GM_CTX) {
    I2_FN(0x800D1F80u);
    NV_R(31, R(3));
    LFS(0, R(3) + PC_LENGTH);
    R(6) = gm_u32(R(3) + PC_POLE);
    FS(0, F(0) + F(1));
    STFS(R(3) + PC_LENGTH, 0);
    R(5) = gm_u8(R(6) + PL_FLAGS);
    R(0) = R(5) & PO_FIXED;
    if (CMPS(R(0), 0) != 0) {
        R(3) = 6;
        return;
    }
    R(4) = gm_u32(R(3) + PC_OWNER);
    R(0) = R(5) & PO_NO_OUT;
    LFS(0, F_2_PC);
    LFS(2, R(4) + AC_CENTER_Y);
    LFS(1, R(6) + PL_LENGTH);
    FS(0, F(0) * F(2));
    FS(1, F(1) - F(0));
    if (CMPS(R(0), 0) == 0) {
        FNEG(2, 2);
    } else {
        LFS(2, F_0_PC);
    }
    LFS(0, R(3) + PC_LENGTH);
    R(4) = 0;
    if (FGE(F(0), F(1))) {
        STFS(R(3) + PC_LENGTH, 1);
        R(4) = 2;
    } else if (FLE(F(0), F(2))) {
        if (CMPS(R(0), 0) != 0) {
            STFS(R(3) + PC_LENGTH, 2);
            R(4) = 4;
        } else {
            R(3) = R(6); R(4) = R(31); BL(0x800D2030u, hle_fn_800D2460);
            R(3) = R(31); BL(0x800D2038u, hle_release__5dPc_cFv);
            R(4) = 1;
        }
    }
    R(3) = R(4);
}

/* 0x800D2060: (by use) ... and the segments of the hands and the feet */
static void pc_move_line(GM_CTX) {
    I2_FN(0x800D2060u);
    NV_R(31, R(3));
    LFS(0, R(3) + PC_LENGTH);
    NV_R(30, gm_u32(R(3) + PC_POLE));
    FS(0, F(0) - F(1));
    STFS(R(3) + PC_LENGTH, 0);
    R(4) = gm_u8(R(30) + PL_FLAGS);
    R(0) = R(4) & PO_FIXED;
    if (CMPS(R(0), 0) != 0) {
        R(3) = 6;
        return;
    }
    R(5) = gm_u32(R(3) + PC_OWNER);
    R(0) = gm_u8(R(5) + AC_PLAYER_KIND);
    LFS(31, R(5) + AC_CENTER_Y);
    if (CMPU(R(0), 1) == 0) {
        R(0) = gm_u32(R(5) + AC_POWERUP);
        if (CMPS(R(0), 0) == 0) {
            LFS(0, F_5);
            FS(31, F(31) + F(0));
        } else if (CMPS(R(0), 3) == 0) {
            LFS(0, F_6);
            FS(31, F(31) + F(0));
        }
    }
    LFS(0, F_2_PC);
    R(0) = R(4) & PO_NO_OUT;
    LFS(2, R(30) + PL_LENGTH);
    FS(1, F(0) * F(31));
    if (CMPS(R(0), 0) == 0) {
        FS(2, F(2) + F(31));
    }
    LFS(0, R(3) + PC_LENGTH);
    R(6) = 0;
    if (FLE(F(0), F(1))) {
        STFS(R(3) + PC_LENGTH, 1);
        R(6) = 2;
    } else if (FGE(F(0), F(2))) {
        if (CMPS(R(0), 0) != 0) {
            STFS(R(3) + PC_LENGTH, 2);
            R(6) = 4;
        } else {
            R(3) = R(31); BL(0x800D2144u, hle_release__5dPc_cFv);
            R(6) = 1;
        }
    }
    R(7) = gm_u8(R(30) + PL_SEGMENTS);
    R(5) = 0;
    LFS(1, R(31) + PC_LENGTH);
    R(4) = 0;
    R(0) = R(7) - 1;
    ctx->ctr = R(0);
    if (CMPU(R(0), 0) > 0) {
        for (;;) {
            R(3) = gm_u32(R(30) + PL_LENGTHS);
            LFS(0, R(3) + R(4));
            if (FLE(F(1), F(0)) || (FS(1, F(1) - F(0)), R(4) = R(4) + 4, R(5) = R(5) + 1, --ctx->ctr == 0)) break;
            GM_LOOP();
        }
    }
    LFS(0, R(31) + PC_LENGTH);
    R(0) = R(7) - 1;
    gm_set_u8(R(31) + PC_LOW_SEG, (uint8_t)R(5));
    R(5) = 0;
    FS(1, F(0) - F(31));
    R(4) = 0;
    ctx->ctr = R(0);
    if (CMPU(R(0), 0) > 0) {
        for (;;) {
            R(3) = gm_u32(R(30) + PL_LENGTHS);
            LFS(0, R(3) + R(4));
            if (FLE(F(1), F(0)) || (FS(1, F(1) - F(0)), R(4) = R(4) + 4, R(5) = R(5) + 1, --ctx->ctr == 0)) break;
            GM_LOOP();
        }
    }
    gm_set_u8(R(31) + PC_SEG, (uint8_t)R(5));
    R(3) = R(6);
    STFS(R(31) + PC_REST, 1);
}

/* 0x800D2200: dPc_c::release: out of the pole's list */
static void pc_release(GM_CTX) {
    R(5) = gm_u32(R(3) + PC_POLE);
    if (CMPS(R(5), 0) == 0) return;
    R(4) = gm_u32(R(5) + PL_PCS);
    if (CMPU(R(4), R(3)) == 0) {
        R(4) = gm_u32(R(3) + PC_NEXT);
        R(0) = 0;
        gm_set_u32(R(5) + PL_PCS, R(4));
        gm_set_u32(R(3) + PC_POLE, R(0));
        return;
    }
    for (;;) {
        if (CMPS(R(4), 0) == 0) break;
        GM_LOOP();
        R(0) = gm_u32(R(4) + PC_NEXT);
        R(5) = R(4);
        R(4) = R(0);
        if (CMPU(R(0), R(3)) == 0) {
            R(4) = gm_u32(R(3) + PC_NEXT);
            R(0) = 0;
            gm_set_u32(R(5) + PC_NEXT, R(4));
            gm_set_u32(R(3) + PC_POLE, R(0));
            return;
        }
    }
}

/* 0x800D2270: dPc_c::getAngle: the pole's angle here, between two segments */
static void pc_getAngle(GM_CTX) {
    I2_FN(0x800D2270u);
    const gptr sp = gm_frame_sp;
    R(5) = gm_u32(R(3) + PC_POLE);
    if (CMPS(R(5), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(4) = gm_u8(R(5) + PL_TYPE);
    R(6) = 0;
    R(0) = R(4) - 1;
    if (CMPU(R(0), 2) > 0) {
        if (CMPS(R(4), 0) == 0) {
            R(3) = R(5); VCALL(0x800D22C0u, R(5), 0, VT_PL_ANGLE);
            R(6) = R(3);
        }
    } else {
        R(6) = gm_u8(R(3) + PC_SEG);
        R(4) = gm_u32(R(5) + PL_LENGTHS);
        R(0) = R(6) << 2;
        LFS(0, F_0_PC);
        R(4) = R(4) + R(0);
        for (;;) {
            LFS(1, R(4));
            if (!FEQ(F(0), F(1))) break;
            GM_LOOP();
            if (CMPS(R(6), 0) == 0) break;
            R(4) = R(4) - 4;
            R(6) = R(6) - 1;
        }
        R(4) = gm_u32(R(5) + PL_LENGTHS);
        R(0) = R(6) << 2;
        LFS(0, R(3) + PC_REST);
        LFS(1, R(4) + R(0));
        FS(2, F(0) / F(1));
        if (CMPS(R(6), 0) == 0) {
            R(3) = gm_u32(R(5) + PL_ANGLES);
            R(0) = R(6) << 1;
            R(6) = (uint32_t)(int32_t)gm_s16(R(3) + R(0));
        } else {
            R(0) = R(6) - 1;
            R(4) = gm_u32(R(5) + PL_ANGLES);
            R(0) = R(0) << 1;
            R(3) = R(6) << 1;
            R(5) = (uint32_t)(int32_t)gm_s16(R(4) + R(0));
            R(0) = 0x43300000u;
            R(3) = (uint32_t)(int32_t)gm_s16(R(4) + R(3));
            gm_set_u32(sp + 8, R(0));
            R(0) = R(3) - R(5);
            FU(1) = ld64(base, D_INT_BIAS_PC);
            R(0) = (uint32_t)(int32_t)(int16_t)R(0);
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 12, R(0));
            FU(0) = ld64(base, sp + 8);
            FS(0, F(0) - F(1));
            FS(0, F(0) * F(2));
            FCTIWZ(0, 0);
            st64(base, sp + 16, FU(0));
            R(0) = gm_u32(sp + 20);
            R(0) = R(0) + R(5);
            R(6) = (uint32_t)(int32_t)(int16_t)R(0);
        }
    }
    R(3) = R(6);
}

/* ================================================================== dPole_ctr_c, the poles */
/* 0x800D2390: dPole_ctr_c: out of every list */
static void pole_clear(GM_CTX) {
    R(4) = 0;
    R(0) = (uint32_t)-1;
    gm_set_u32(R(3) + PL_PREV, R(4));
    gm_set_u32(R(3) + PL_NEXT, R(4));
    gm_set_u32(R(3) + PL_PCS, R(4));
    gm_set_u8(R(3) + PL_LINKED, (uint8_t)R(4));
    gm_set_u16(R(3) + PL_S_30, (uint16_t)R(0));
}

/* 0x800D23B0: dPole_ctr_c::entry: first in the list */
static void pole_entry(GM_CTX) {
    R(0) = gm_u8(R(3) + PL_LINKED);
    if (CMPS(R(0), 0) != 0) return;
    R(4) = gm_u32(POLES);
    gm_set_u32(R(3) + PL_PREV, R(4));
    gm_set_u32(POLES, R(3));
    if (CMPS(R(4), 0) != 0) {
        R(0) = gm_u32(R(4) + PL_NEXT);
        gm_set_u32(R(3) + PL_NEXT, R(0));
        gm_set_u32(R(4) + PL_NEXT, R(3));
    } else {
        R(0) = gm_u32(POLES_END);
        gm_set_u32(R(3) + PL_NEXT, R(0));
        gm_set_u32(POLES_END, R(3));
    }
    R(0) = 1;
    gm_set_u8(R(3) + PL_LINKED, (uint8_t)R(0));
}

/* 0x800D2400: dPole_ctr_c::release */
static void pole_release(GM_CTX) {
    R(0) = gm_u8(R(3) + PL_LINKED);
    if (CMPS(R(0), 0) == 0) return;
    R(4) = gm_u32(R(3) + PL_PREV);
    if (CMPS(R(4), 0) == 0) {
        R(0) = gm_u32(R(3) + PL_NEXT);
        gm_set_u32(POLES_END, R(0));
    } else {
        R(0) = gm_u32(R(3) + PL_NEXT);
        gm_set_u32(R(4) + PL_NEXT, R(0));
    }
    R(4) = gm_u32(R(3) + PL_NEXT);
    if (CMPS(R(4), 0) == 0) {
        R(0) = gm_u32(R(3) + PL_PREV);
        gm_set_u32(POLES, R(0));
    } else {
        R(0) = gm_u32(R(3) + PL_PREV);
        gm_set_u32(R(4) + PL_PREV, R(0));
    }
    hle_fn_800D2390(ctx, base);
}

/* 0x800D2460: (by use) the owner's position at the end it leaves */
static void pole_leave(GM_CTX) {
    I2_FN(0x800D2460u);
    const gptr sp = gm_frame_sp;
    R(5) = sp + 10;
    NV_R(31, (uint32_t)(int32_t)gm_s16(R(3) + PS_ANGLE));
    NV_R(30, R(4));
    NV_R(29, R(3));
    gm_set_u16(sp + 10, (uint16_t)R(31));
    psq_l(ctx, base, 1, R(5), 1, 3);
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x800D24A4u, hle_SinFIdx__Q24nw4r4mathFf);
    gm_set_u16(sp + 8, (uint16_t)R(31));
    R(3) = sp + 8;
    FMR(31, 1);
    psq_l(ctx, base, 1, R(3), 1, 3);
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x800D24C0u, hle_CosFIdx__Q24nw4r4mathFf);
    LFS(0, R(30) + PC_LENGTH);
    LFS(2, R(29) + PS_POS_X);
    FS(3, F(0) * F(31));
    R(3) = gm_u32(R(30) + PC_OWNER);
    FS(4, F(0) * F(1));
    LFS(0, R(29) + PS_POS_Y);
    FNEG(1, 3);
    FS(0, F(0) + F(4));
    FS(1, F(2) + F(1));
    STFS(R(3) + AC_POS, 1);
    STFS(R(3) + AC_POS_Y, 0);
}

/* 0x800D2510: (by use) the sum of the segments' lengths */
static void pole_calcLength(GM_CTX) {
    R(0) = gm_u8(R(3) + PL_SEGMENTS);
    R(8) = gm_u32(R(3) + PL_LENGTHS);
    R(0) = R(0) << 2;
    LFS(6, F_0_PC);
    R(9) = R(8) + R(0);
    cr_cmp_u(ctx, 1, R(8), R(9));
    if (CR_BIT(ctx, 4)) {
        R(5) = R(9) - R(8);
        R(6) = R(9) - 32;
        R(4) = R(5) + 3;
        SRAWI(0, 4, 2);
        ADDZE(0, 0);
        if (CMPS(R(0), 8) > 0) {
            R(7) = 0;
            if (!CR_BIT(ctx, 5)) {
                R(0) = R(5) & 0x80000000u;
                R(5) = 1;
                if (CMPS(R(0), 0) == 0 && (R(0) = R(4) & 0x80000000u, CMPS(R(0), 0) != 0)) {
                    R(5) = 0;
                }
                if (CMPS(R(5), 0) != 0) {
                    R(7) = 1;
                }
            }
            if (CMPS(R(7), 0) != 0 && (R(0) = R(6) + 31, R(0) = R(0) - R(8), R(0) = R(0) >> 5, ctx->ctr = R(0), CMPU(R(8), R(6)) < 0)) {
                for (;;) {
                    LFS(1, R(8));
                    LFS(0, R(8) + 4);
                    FS(6, F(6) + F(1));
                    LFS(5, R(8) + 8);
                    LFS(4, R(8) + 12);
                    LFS(3, R(8) + 16);
                    FS(6, F(6) + F(0));
                    LFS(2, R(8) + 20);
                    LFS(1, R(8) + 24);
                    LFS(0, R(8) + 28);
                    R(8) = R(8) + 32;
                    FS(6, F(6) + F(5));
                    FS(6, F(6) + F(4));
                    FS(6, F(6) + F(3));
                    FS(6, F(6) + F(2));
                    FS(6, F(6) + F(1));
                    FS(6, F(6) + F(0));
                    if (--ctx->ctr == 0) break;
                    GM_LOOP();
                }
            }
        }
        R(0) = R(9) + 3;
        R(0) = R(0) - R(8);
        R(0) = R(0) >> 2;
        ctx->ctr = R(0);
        if (CMPU(R(8), R(9)) < 0) {
            for (;;) {
                LFS(0, R(8));
                R(8) = R(8) + 4;
                FS(6, F(6) + F(0));
                if (--ctx->ctr == 0) break;
                GM_LOOP();
            }
        }
    }
    STFS(R(3) + PL_LENGTH, 6);
}

/* 0x800D2610: (by use) owner, segments, points, lengths, angles, kind, mask, flags */
static void pole_set(GM_CTX) {
    I2_FN(0x800D2610u);
    const gptr sp = gm_frame_sp;
    R(11) = POLE_KINDS;
    R(12) = gm_u8(sp + 27);
    NV_R(31, R(5));
    R(0) = gm_u8(R(11) + R(9));
    R(5) = 8;
    NV_R(30, R(3));
    gm_set_u32(R(3) + PL_OWNER, R(4));
    R(4) = 0;
    gm_set_u8(R(3) + PL_TYPE, (uint8_t)R(0));
    gm_set_u8(R(3) + PL_MASK, (uint8_t)R(10));
    gm_set_u8(R(3) + PL_FLAGS, (uint8_t)R(12));
    gm_set_u32(R(3) + PL_POINTS, R(6));
    gm_set_u32(R(3) + PL_LENGTHS, R(7));
    gm_set_u32(R(3) + PL_ANGLES, R(8));
    R(3) = R(3) + PL_ANGLES_OLD; BL(0x800D2664u, hle_fn_80160AD0);
    gm_set_u8(R(30) + PL_SEGMENTS, (uint8_t)R(31));
    R(3) = R(30); BL(0x800D2670u, hle_fn_800D2510);
    R(3) = R(30); BL(0x800D2678u, hle_fn_800D2690);
}

/* 0x800D2690: (by use) the points from the segments' angles, then the players */
static void pole_calcPoints(GM_CTX) {
    SAVEGPR_FN(0x800D2690u, 64);
    const gptr sp = gm_frame_sp;
    R(5) = gm_u32(R(3) + PL_OWNER);
    NV_R(23, R(3));
    R(4) = gm_u32(R(3) + PL_POINTS);
    NV_R(24, 0);
    LFS(0, R(5) + AC_POS);
    STFS(R(4), 0);
    R(4) = gm_u32(R(3) + PL_POINTS);
    LFS(0, R(5) + AC_POS_Y);
    STFS(R(4) + 4, 0);
    NV_R(27, gm_u8(R(3) + PL_SEGMENTS));
    NV_R(26, gm_u32(R(3) + PL_ANGLES));
    NV_R(25, gm_u32(R(3) + PL_LENGTHS));
    if (CMPS(R(27), 0) != 0) {
        LFS(30, F_0_00390625);
        NV_R(30, sp + 10);
        NV_R(29, sp + 8);
        NV_R(28, 0);
        for (;;) {
            if (CMPU(R(24), R(27)) >= 0) break;
            GM_LOOP();
            NV_R(31, (uint32_t)(int32_t)gm_s16(R(26)));
            gm_set_u16(sp + 10, (uint16_t)R(31));
            psq_l(ctx, base, 0, R(30), 1, 3);
            FS(1, F(30) * F(0));
            BL(0x800D2714u, hle_SinFIdx__Q24nw4r4mathFf);
            gm_set_u16(sp + 8, (uint16_t)R(31));
            FMR(31, 1);
            psq_l(ctx, base, 0, R(29), 1, 3);
            FS(1, F(30) * F(0));
            BL(0x800D2728u, hle_CosFIdx__Q24nw4r4mathFf);
            LFS(0, R(25));
            NV_R(26, R(26) + 2);
            R(0) = gm_u32(R(23) + PL_POINTS);
            NV_R(25, R(25) + 4);
            FS(2, F(0) * F(31));
            NV_R(24, R(24) + 1);
            FS(1, F(0) * F(1));
            LFS(0, R(28) + R(0));
            R(3) = R(0) + R(28);
            FS(0, F(0) + F(2));
            STFS(R(3) + 8, 0);
            R(0) = gm_u32(R(23) + PL_POINTS);
            R(3) = R(0) + R(28);
            NV_R(28, R(28) + 8);
            LFS(0, R(3) + 4);
            FS(0, F(0) - F(1));
            STFS(R(3) + 12, 0);
        }
    }
    R(3) = R(23); BL(0x800D277Cu, hle_fn_800D27B0);
}

/* 0x800D27B0: (by use) move whoever holds it */
static void pole_movePlayers(GM_CTX) {
    SAVEGPR_FN(0x800D27B0u, 80);
    const gptr sp = gm_frame_sp;
    NV_R(27, gm_u32(R(3) + PL_PCS));
    NV_R(25, R(3));
    if (CMPS(R(27), 0) == 0) return;
    LFS(30, F_0_PC);
    NV_R(30, sp + 10);
    LFS(31, F_0_00390625);
    NV_R(29, sp + 8);
    LFS(25, F_0_5_PC);
    LFS(26, F_2_PC);
    LFS(27, F_M4);
    LFS(28, F_4_PC);
    LFS(29, F_3);
    for (;;) {
        if (CMPS(R(27), 0) == 0) break;
        GM_LOOP();
        NV_R(26, gm_u8(R(27) + PC_SEG));
        R(3) = gm_u32(R(25) + PL_LENGTHS);
        R(0) = R(26) << 2;
        LFS(23, R(27) + PC_REST);
        R(3) = R(3) + R(0);
        for (;;) {
            LFS(0, R(3));
            if (!FEQ(F(30), F(0))) break;
            GM_LOOP();
            if (CMPS(R(26), 0) == 0) break;
            LFS(23, R(27) + PC_LENGTH);
            R(3) = R(3) - 4;
            NV_R(26, R(26) - 1);
        }
        NV_R(28, gm_u32(R(27) + PC_OWNER));
        R(0) = R(26) << 1;
        R(3) = gm_u32(R(25) + PL_ANGLES);
        LFS(0, R(28) + AC_CENTER_Y);
        NV_R(31, (uint32_t)(int32_t)gm_s16(R(3) + R(0)));
        gm_set_u16(sp + 10, (uint16_t)R(31));
        FS(23, F(23) + F(0));
        psq_l(ctx, base, 0, R(30), 1, 3);
        FS(1, F(31) * F(0));
        BL(0x800D28A8u, hle_SinFIdx__Q24nw4r4mathFf);
        gm_set_u16(sp + 8, (uint16_t)R(31));
        FMR(24, 1);
        psq_l(ctx, base, 0, R(29), 1, 3);
        FS(1, F(31) * F(0));
        BL(0x800D28BCu, hle_CosFIdx__Q24nw4r4mathFf);
        FS(0, F(23) * F(1));
        LFS(2, R(28) + AC_POS_Z);
        R(3) = gm_u32(R(25) + PL_POINTS);
        R(0) = R(26) << 3;
        FS(5, F(23) * F(24));
        LFS(1, R(28) + AC_LAST_POS_Y);
        R(3) = R(3) + R(0);
        FNEG(3, 0);
        LFS(0, R(3) + 4);
        LFS(4, R(3));
        FS(3, F(3) + F(0));
        LFS(0, R(28) + AC_LAST_POS);
        FS(4, F(5) + F(4));
        STFS(sp + 32, 2);
        FS(1, F(3) - F(1));
        STFS(sp + 24, 4);
        FS(2, F(4) - F(0));
        STFS(sp + 28, 3);
        FS(0, F(25) * F(1));
        STFS(sp + 16, 2);
        FS(0, F(26) + F(0));
        STFS(sp + 20, 0);
        if (FLT(F(2), F(27))) {
            STFS(sp + 16, 27);
        } else if (FGT(F(2), F(28))) {
            STFS(sp + 16, 28);
        }
        LFS(0, sp + 20);
        if (FLT(F(0), F(26))) {
            STFS(sp + 20, 26);
        } else if (FGT(F(0), F(29))) {
            STFS(sp + 20, 29);
        }
        LFS(0, sp + 16);
        STFS(R(27) + PC_POS_X, 0);
        LFS(0, sp + 20);
        STFS(R(27) + PC_POS_Y, 0);
        COPYF(0, R(28) + AC_POS, sp + 24, 3);
        NV_R(27, gm_u32(R(27) + PC_NEXT));
    }
}

/* ================================================================== dPyEffect_c / dPyEffectMng_c, the players' water effects */
/* 0x800D29F0: dPyEffect_c::dPyEffect_c */
static void pef_ctor(GM_CTX) {
    I2_FN(0x800D29F0u);
    R(4) = VT_PY_EFFECT;
    NV_R(31, R(3) + EF_EFFECT);
    NV_R(30, R(3));
    gm_set_u32(R(3) + EF_VTABLE, R(4));
    R(3) = R(31); BL(0x800D2A20u, hle___ct__Q23EGG6EffectFv);
    R(0) = 0;
    R(3) = VT_EFFECT;
    gm_set_u32(R(31), R(3));
    R(3) = R(30);
    gm_set_u32(R(30) + EF_STATE, R(0));
}

/* 0x800D2A50: dPyEffect_c::~dPyEffect_c (deleting) */
static void pef_dtor(GM_CTX) {
    I2_FN(0x800D2A50u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        ADDIC(3, 3, 4);
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0; BL(0x800D2A88u, hle___dt__Q23EGG6EffectFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30); BL(0x800D2A98u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x800D2AC0: dPyEffect_c: start it (type, position, scale, layer); 0 when it is in use */
static void pef_create(GM_CTX) {
    I2_FN(0x800D2AC0u);
    R(0) = gm_u32(R(3) + EF_STATE);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0;
        return;
    }
    R(0) = 1;
    gm_set_u32(R(3) + EF_TYPE, R(4));
    gm_set_u32(R(3) + EF_STATE, R(0));
    COPYF(0, R(3) + EF_POS, R(5), 3);
    FILLF(R(3) + EF_SCALE, 1, 3);
    gm_set_u8(R(3) + EF_LAYER, (uint8_t)R(6));
    if (CMPS(R(4), 4) != 0) {
        R(0) = R(4) << 2;
        R(5) = PY_EFFECT_NAMES;
        R(6) = R(3) + EF_POS;
        R(4) = gm_u32(R(5) + R(0));
        R(8) = R(3) + EF_SCALE; R(5) = 0; R(7) = 0; R(3) = R(3) + EF_EFFECT; BL(0x800D2B7Cu, hle_fn_8008FAE0);
    } else {
        R(12) = gm_u32(R(3) + EF_EFFECT);
        R(0) = R(4) << 2;
        R(6) = R(3) + EF_POS;
        R(12) = gm_u32(R(12) + 160);
        R(5) = PY_EFFECT_NAMES;
        R(4) = gm_u32(R(5) + R(0));
        R(8) = R(3) + EF_SCALE;
        R(5) = 0;
        R(7) = 0;
        ctx->ctr = R(12);
        R(3) = R(3) + EF_EFFECT;
        ctx->lr = 0x800D2B50u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
    R(3) = 1;
}

/* 0x800D2B90: dPyEffect_c: follow the water, end */
static void pef_execute(GM_CTX) {
    I2_FN(0x800D2B90u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + EF_STATE);
    if (CMPS(R(0), 1) != 0) return;
    LFS(2, R(3) + EF_POS_Y);
    R(4) = sp + 8;
    LFS(0, F_10_PEF);
    LFS(1, R(3) + EF_POS);
    FS(2, F(2) - F(0));
    R(3) = gm_u8(R(3) + EF_LAYER); BL(0x800D2BCCu, hle_checkWater__5dBc_cFffUcPf);
    if (CMPS(R(3), 1) == 0) {
        LFS(0, sp + 8);
        STFS(R(31) + EF_POS_Y, 0);
    }
    R(3) = R(31) + EF_EFFECT;
    R(4) = R(31) + EF_POS; R(6) = R(31) + EF_SCALE; R(5) = 0; VCALL(0x800D2BFCu, R(31), EF_EFFECT, 176);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 0;
        gm_set_u32(R(31) + EF_STATE, R(0));
    }
}

/* 0x800D2C20: dPyEffectMng_c::dPyEffectMng_c */
static void pef_mng_ctor(GM_CTX) {
    I2_FN(0x800D2C20u);
    R(6) = VT_PY_EFFECT_MNG;
    R(4) = EF_CTOR;
    NV_R(31, R(3));
    R(5) = EF_DTOR;
    R(7) = 10;
    gm_set_u32(R(3) + EM_VTABLE, R(6));
    R(6) = 316; R(3) = R(3) + EM_EFFECTS; BL(0x800D2C60u, __construct_array_802DC9A0);
    gm_set_u32(PY_EFFECT_MNG_P, R(31));
    R(3) = R(31);
}

/* 0x800D2C80: dPyEffectMng_c::~dPyEffectMng_c (deleting) */
static void pef_mng_dtor(GM_CTX) {
    I2_FN(0x800D2C80u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(5) = 316; R(4) = EF_DTOR; R(6) = 10; R(3) = R(3) + EM_EFFECTS; BL(0x800D2CBCu, __destroy_arr_802DCA98);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30); BL(0x800D2CCCu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x800D2CF0: dPyEffectMng_c::setEffect: in the first free one */
static void pef_mng_setEffect(GM_CTX) {
    SAVEGPR_FN(0x800D2CF0u, 40);
    FMR(31, 1);
    NV_R(27, R(4));
    NV_R(28, R(5));
    NV_R(29, R(6));
    NV_R(31, R(3) + EM_EFFECTS);
    NV_R(30, 0);
    for (;;) {
        FMR(1, 31);
        R(3) = R(31); R(4) = R(27); R(5) = R(28); R(6) = R(29); BL(0x800D2D38u, hle_fn_800D2AC0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 1;
            break;
        }
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 316);
        if (CMPS(R(30), 10) >= 0) {
            R(3) = 0;
            break;
        }
        GM_LOOP();
    }
}

/* 0x800D2D80: dPyEffectMng_c::update */
static void pef_mng_update(GM_CTX) {
    I2_FN(0x800D2D80u);
    NV_R(31, R(3) + EM_EFFECTS);
    NV_R(30, 0);
    for (;;) {
        R(3) = R(31); BL(0x800D2DA4u, hle_fn_800D2B90);
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 316);
        if (CMPS(R(30), 10) >= 0) return;
        GM_LOOP();
    }
}

/* ================================================================== dPlayerMdl_c (by use), the players' model: body, head, animations, star and cap colours */
/* 0x800D2DD0: dPlayerMdl_c::dPlayerMdl_c(type) */
static void pm_ctor(GM_CTX) {
    SAVEGPR_FN(0x800D2DD0u, 32);
    NV_R(27, R(3));
    BL(0x800D2DECu, hle_fn_800D5330);
    NV_R(28, 0);
    R(3) = VT_PLAYER_MDL;
    NV_R(30, R(27) + PM_STAR_EF);
    gm_set_u32(R(27) + PM_VTABLE, R(3));
    R(3) = R(30);
    gm_set_u32(R(27) + PM_RES_MDL, R(28));
    gm_set_u32(R(27) + PM_RES_ANM, R(28));
    gm_set_u32(R(27) + PM_RES_ANM_P, R(28));
    BL(0x800D2E14u, hle___ct__Q23EGG6EffectFv);
    NV_R(31, R(27) + PM_STAR_TAIL_EF);
    NV_R(29, VT_LEVEL_EFFECT);
    gm_set_u32(R(30), R(29));
    R(3) = R(31);
    gm_set_u32(R(30) + 276, R(28));
    gm_set_u32(R(30) + 280, R(28));
    gm_set_u8(R(30) + 284, (uint8_t)R(28));
    gm_set_u8(R(30) + 285, (uint8_t)R(28));
    gm_set_u32(R(30) + 288, R(28));
    gm_set_u32(R(30) + 292, R(28));
    BL(0x800D2E44u, hle___ct__Q23EGG6EffectFv);
    gm_set_u32(R(31), R(29));
    R(3) = R(27) + PM_MODELS;
    R(4) = PM_PAIR_CTOR;
    R(5) = PM_PAIR_DTOR;
    gm_set_u32(R(31) + 276, R(28));
    R(6) = 128;
    R(7) = 4;
    gm_set_u32(R(31) + 280, R(28));
    gm_set_u8(R(31) + 284, (uint8_t)R(28));
    gm_set_u8(R(31) + 285, (uint8_t)R(28));
    gm_set_u32(R(31) + 288, R(28));
    gm_set_u32(R(31) + 292, R(28));
    BL(0x800D2E80u, __construct_array_802DC9A0);
    gm_set_u32(R(27) + PM_1644, R(28));
    NV_R(29, VT_BANM);
    R(3) = R(27) + PM_1652;
    gm_set_u32(R(27) + PM_BODY_TEX, R(29));
    gm_set_u32(R(27) + PM_1648, R(28));
    BL(0x800D2E9Cu, hle___ct__12mAllocator_cFv);
    gm_set_u32(R(27) + PM_1680, R(28));
    NV_R(30, VT_ANM_TEX_PAT);
    R(3) = R(27) + PM_1696;
    gm_set_u32(R(27) + PM_BODY_TEX, R(30));
    gm_set_u32(R(27) + PM_BODY_CLR, R(29));
    gm_set_u32(R(27) + PM_1688, R(28));
    gm_set_u32(R(27) + PM_1692, R(28));
    BL(0x800D2EC0u, hle___ct__12mAllocator_cFv);
    gm_set_u32(R(27) + PM_1724, R(28));
    NV_R(31, VT_ANM_MAT_CLR);
    R(3) = R(27) + PM_1740;
    gm_set_u32(R(27) + PM_BODY_CLR, R(31));
    gm_set_u32(R(27) + PM_HEAD_TEX, R(29));
    gm_set_u32(R(27) + PM_1732, R(28));
    gm_set_u32(R(27) + PM_1736, R(28));
    BL(0x800D2EE4u, hle___ct__12mAllocator_cFv);
    gm_set_u32(R(27) + PM_HEAD_TEX, R(30));
    R(3) = R(27) + PM_1784;
    gm_set_u32(R(27) + PM_1768, R(28));
    gm_set_u32(R(27) + PM_HEAD_TEX_2, R(29));
    gm_set_u32(R(27) + PM_1776, R(28));
    gm_set_u32(R(27) + PM_1780, R(28));
    BL(0x800D2F00u, hle___ct__12mAllocator_cFv);
    gm_set_u32(R(27) + PM_HEAD_TEX_2, R(30));
    R(3) = R(27) + PM_1828;
    gm_set_u32(R(27) + PM_1812, R(28));
    gm_set_u32(R(27) + PM_HEAD_TEX_3, R(29));
    gm_set_u32(R(27) + PM_1820, R(28));
    gm_set_u32(R(27) + PM_1824, R(28));
    BL(0x800D2F1Cu, hle___ct__12mAllocator_cFv);
    gm_set_u32(R(27) + PM_HEAD_TEX_3, R(30));
    R(3) = R(27) + PM_1872;
    gm_set_u32(R(27) + PM_1856, R(28));
    gm_set_u32(R(27) + PM_HEAD_CLR, R(29));
    gm_set_u32(R(27) + PM_1864, R(28));
    gm_set_u32(R(27) + PM_1868, R(28));
    BL(0x800D2F38u, hle___ct__12mAllocator_cFv);
    LFS(0, F_1_PM);
    R(0) = 1024;
    R(5) = VT_BODY_CB;
    gm_set_u32(R(27) + PM_HEAD_CLR, R(31));
    R(4) = VT_HEAD_CB;
    gm_set_u32(R(27) + PM_1900, R(28));
    R(3) = R(27);
    gm_set_u32(R(27) + PM_MDL_NO, R(28));
    gm_set_u32(R(27) + PM_OLD_MDL_NO, R(28));
    gm_set_u32(R(27) + PM_HEAD_JOINT, R(28));
    gm_set_u16(R(27) + PM_PROPEL_ANG, (uint16_t)R(28));
    gm_set_u16(R(27) + PM_PROPEL_SPEED, (uint16_t)R(0));
    FILLF(R(27) + PM_PROPEL_SCALE, 0, 4);
    gm_set_u32(R(27) + PM_BODY_CB, R(5));
    gm_set_u32(R(27) + PM_BODY_CB_MDL, R(27));
    gm_set_u32(R(27) + PM_HEAD_CB, R(4));
    gm_set_u32(R(27) + PM_HEAD_CB_MDL, R(27));
}

/* 0x800D2FB0: (by use) the body callback's destructor (deleting) */
static void pm_body_cb_dtor(GM_CTX) {
    I2_FN(0x800D2FB0u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0 && CMPS(R(4), 0) > 0) {
        BL(0x800D2FD8u, hle___dl__FPv);
    }
    R(3) = R(31);
}

/* 0x800D2FF0: (by use) the head callback's destructor (deleting) */
static void pm_head_cb_dtor(GM_CTX) {
    I2_FN(0x800D2FF0u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0 && CMPS(R(4), 0) > 0) {
        BL(0x800D3018u, hle___dl__FPv);
    }
    R(3) = R(31);
}

/* 0x800D3030: (by use) a model: body and head */
static void pm_pair_ctor(GM_CTX) {
    I2_FN(0x800D3030u);
    NV_R(31, R(3));
    BL(0x800D3048u, hle___ct__Q23m3d5mdl_cFv);
    R(3) = R(31) + 64; BL(0x800D3050u, hle___ct__Q23m3d5mdl_cFv);
    R(3) = R(31);
}

/* 0x800D3070: (by use) (deleting) */
static void pm_pair_dtor(GM_CTX) {
    I2_FN(0x800D3070u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(4) = (uint32_t)-1; R(3) = R(3) + 64; BL(0x800D30A0u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30); R(4) = (uint32_t)-1; BL(0x800D30ACu, hle___dt__Q23m3d5mdl_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30); BL(0x800D30BCu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x800D30E0: dPlayerMdl_c::~dPlayerMdl_c (deleting) */
static void pm_dtor(GM_CTX) {
    I2_FN(0x800D30E0u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(4) = (uint32_t)-1; R(3) = R(3) + PM_HEAD_CLR; BL(0x800D3114u, hle___dt__Q23m3d8anmClr_cFv);
        R(3) = R(29) + PM_HEAD_TEX_3; R(4) = (uint32_t)-1; BL(0x800D3120u, hle___dt__Q23m3d11anmTexPat_cFv);
        R(3) = R(29) + PM_HEAD_TEX_2; R(4) = (uint32_t)-1; BL(0x800D312Cu, hle___dt__Q23m3d11anmTexPat_cFv);
        R(3) = R(29) + PM_HEAD_TEX; R(4) = (uint32_t)-1; BL(0x800D3138u, hle___dt__Q23m3d11anmTexPat_cFv);
        R(3) = R(29) + PM_BODY_CLR; R(4) = (uint32_t)-1; BL(0x800D3144u, hle___dt__Q23m3d8anmClr_cFv);
        R(3) = R(29) + PM_BODY_TEX; R(4) = (uint32_t)-1; BL(0x800D3150u, hle___dt__Q23m3d11anmTexPat_cFv);
        R(3) = R(29) + PM_MODELS; R(4) = PM_PAIR_DTOR; R(5) = 128; R(6) = 4; BL(0x800D3168u, __destroy_arr_802DCA98);
        ADDIC(31, 29, 832);
        if (CMPS(R(31), 0) != 0 &&
            (R(3) = R(31), R(4) = VT_LEVEL_EFFECT, gm_set_u32(R(31), R(4)), BL(0x800D3184u, hle_cleanup__Q23mEf13levelEffect_cFv), CMPS(R(31), 0) != 0)) {
            R(3) = R(31); R(4) = 0; BL(0x800D3198u, hle___dt__Q23EGG6EffectFv);
        }
        ADDIC(31, 29, 536);
        if (CMPS(R(31), 0) != 0 &&
            (R(3) = R(31), R(4) = VT_LEVEL_EFFECT, gm_set_u32(R(31), R(4)), BL(0x800D31B4u, hle_cleanup__Q23mEf13levelEffect_cFv), CMPS(R(31), 0) != 0)) {
            R(3) = R(31); R(4) = 0; BL(0x800D31C8u, hle___dt__Q23EGG6EffectFv);
        }
        R(3) = R(29); R(4) = 0; BL(0x800D31D4u, hle_fn_800D54E0);
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29); BL(0x800D31E4u, hle___dl__FPv);
        }
    }
    R(3) = R(29);
}

/* 0x800D3210: dPlayerMdl_c::createModel: the files, the models, the animations */
static void pm_createModel(GM_CTX) {
    I2_FN(0x800D3210u);
    NV_R(31, R(3));
    BL(0x800D3228u, hle_fn_800D32F0);
    R(3) = R(31); VCALL(0x800D323Cu, R(31), 0, VT_PM_CREATE_ANM);
    R(3) = R(31); VCALL(0x800D3250u, R(31), 0, VT_PM_BODY_SCALE);
    STFS(R(31) + PM_BODY_SCALE_FROM, 1);
    STFS(R(31) + PM_BODY_SCALE_TO, 1);
    STFS(R(31) + PM_BODY_SCALE, 1);
}

/* 0x800D3270: dPlayerMdl_c::(slot 184): the joints' scale: 1 */
static void pm_getBodyScale(GM_CTX) {
    LFS(1, F_1_PM);
}

/* 0x800D3280: dPlayerMdl_c::initialize: the callbacks, the face */
static void pm_initialize(GM_CTX) {
    I2_FN(0x800D3280u);
    NV_R(31, R(3) + PM_MODELS);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(3) = R(31); R(4) = R(29) + PM_BODY_CB; BL(0x800D32B0u, hle_fn_8016A000);
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 128);
        if (CMPS(R(30), 4) >= 0) {
            R(3) = R(29) + PM_HEAD_2; R(4) = R(29) + PM_HEAD_CB; BL(0x800D32CCu, hle_fn_8016A000);
            R(3) = R(29); BL(0x800D32D4u, hle_fn_800D3AD0);
            return;
        }
        GM_LOOP();
    }
}

/* a joint's distance from its parent (its ResNodeData translation, through sp + 56) and its square */
static void pm_joint_length(GM_CTX, gptr sp, uint32_t ra_node, uint32_t ra_mag, uint32_t node, gptr len, gptr len_sq) {
    R(3) = sp + 52; R(4) = node; BL(ra_node, hle_GetResNode__Q34nw4r3g3d6ResMdlCFi);
    COPYF(0, sp + 56, R(3) + NODE_TRANS, 3);
    R(3) = sp + 56; BL(ra_mag, PSVECMag_801C14C0);
    STFS(len, 1);
    R(3) = sp + 52;
    psq_l(ctx, base, 0, R(30), 0, 0); LFS(1, sp + 64);          /* x, y; z */
    F(0) = frsp(F(0) * F(0)); ctx->ps1[0] = frsp(ctx->ps1[0] * ctx->ps1[0]);                                     /* ps_mul */
    F(1) = frsp(F(1) * F(1) + F(0)); ctx->ps1[1] = frsp(ctx->ps1[1] * ctx->ps1[1] + ctx->ps1[0]);                /* ps_madd */
    F(1) = frsp(F(1) + ctx->ps1[0]); ctx->ps1[1] = frsp(ctx->ps1[0]);                                            /* ps_sum0 */
    STFS(len_sq, 1);
}
/* 0x800D32F0: dPlayerMdl_c: (by use) the model's files from its archive (the body's, the head's, the shared ones: g3d/model.brres) */
static void pm_getFiles(GM_CTX) {
    I2_FN(0x800D32F0u);
    NV_R(31, 0x80310000u);
    R(5) = PM_STRINGS;
    NV_R(30, R(3));
    R(4) = gm_u32(R(30) + 1912);
    R(3) = gm_u32(RES_MNG_P);
    R(4) = gm_u32(R(4));
    R(3) = R(3) + 4;
    BL(0x800D3324u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 524, R(3));
    R(5) = PM_STRINGS;
    R(4) = D_80427C80;
    R(3) = gm_u32(RES_MNG_P);
    R(3) = R(3) + 4;
    BL(0x800D333Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 528, R(3));
    R(5) = PM_STRINGS;
    R(3) = gm_u32(R(30) + 1912);
    R(6) = gm_u32(RES_MNG_P);
    R(4) = gm_u32(R(3) + 4);
    R(3) = R(6) + 4;
    BL(0x800D3358u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 532, R(3));
}

/* 0x800D3380: dPlayerMdl_c::(slot 188): the four models (their joints' lengths), the body animations and their blend, the star colours */
static void pm_createAnm(GM_CTX) {
    SAVEGPR_FN(0x800D3380u, 112);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = 0;
    gm_set_u32(sp + 52, R(0));
    NV_R(26, R(31));
    NV_R(30, sp + 56);
    NV_R(28, R(3) + PM_HEADS);
    NV_R(27, R(3) + PM_MODELS);
    NV_R(25, 0);
    NV_R(29, 0);
    for (;;) {
        R(0) = gm_u32(R(31) + PM_NAMES);
        R(3) = R(31) + PM_RES_MDL;
        R(4) = R(0) + R(29); R(4) = gm_u32(R(4) + RN_HEAD); BL(0x800D33CCu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 48, R(3));
        R(3) = R(28);
        R(4) = sp + 48;
        R(5) = R(31) + PM_HEAP;
        R(6) = 2427; R(7) = 1; R(8) = 0; BL(0x800D33ECu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
        R(3) = R(31); R(4) = R(28); BL(0x800D33F8u, hle_fn_800D5B90);
        R(0) = gm_u32(R(31) + PM_NAMES);
        R(3) = R(31) + PM_RES_MDL;
        R(4) = R(0) + R(29); R(4) = gm_u32(R(4) + RN_BODY); BL(0x800D340Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 52, R(3));
        R(4) = sp + 44;
        R(5) = R(31) + PM_HEAP;
        R(6) = 2363;
        gm_set_u32(sp + 44, R(3));
        R(3) = R(27); R(7) = 1; R(8) = 0; BL(0x800D3430u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
        R(3) = R(31); R(4) = R(27); BL(0x800D343Cu, hle_fn_800D5B90);
        pm_joint_length(GM_PASS, sp, 0x800D3448u, 0x800D3468u, JOINT_LEG_A, R(26) + PM_LEG_LEN, R(26) + PM_LEG_LEN2);
        pm_joint_length(GM_PASS, sp, 0x800D3490u, 0x800D34B0u, JOINT_LEG_B, R(26) + PM_LEG_LEN1, R(26) + PM_LEG_LEN3);
        pm_joint_length(GM_PASS, sp, 0x800D34D8u, 0x800D34F8u, JOINT_ARM_A, R(26) + PM_ARM_LEN, R(26) + PM_ARM_LEN2);
        pm_joint_length(GM_PASS, sp, 0x800D3520u, 0x800D3540u, JOINT_ARM_B, R(26) + PM_ARM_LEN1, R(26) + PM_ARM_LEN3);
        NV_R(25, R(25) + 1);
        NV_R(29, R(29) + 4);
        NV_R(28, R(28) + PM_MDL_SIZE);
        NV_R(27, R(27) + PM_MDL_SIZE);
        NV_R(26, R(26) + 16);
        if (CMPS(R(25), 4) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(31) + PM_RES_ANM; R(4) = STR_WAIT; BL(0x800D3584u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    R(0) = gm_u32(sp + 52);
    NV_R(30, R(3));
    gm_set_u32(sp + 36, R(3));
    R(3) = R(31) + PM_ANM;
    R(4) = sp + 40;
    R(5) = sp + 36;
    gm_set_u32(sp + 40, R(0));
    R(6) = R(31) + PM_HEAP;
    R(7) = 0; BL(0x800D35ACu, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(0) = gm_u32(sp + 52);
    R(3) = R(31) + PM_ANM_BODY;
    gm_set_u32(sp + 28, R(30));
    R(4) = sp + 32;
    R(5) = sp + 28;
    R(6) = R(31) + PM_HEAP;
    gm_set_u32(sp + 32, R(0));
    R(7) = 0; BL(0x800D35D0u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(0) = gm_u32(sp + 52);
    R(3) = R(31) + PM_ANM_BLEND;
    gm_set_u32(sp + 24, R(0));
    R(4) = sp + 24; R(6) = R(31) + PM_HEAP; R(5) = 2; R(7) = 0; BL(0x800D35F0u, hle_fn_80165520);
    LFS(1, F_1_PM);
    R(3) = R(31) + PM_ANM_BLEND; R(5) = R(31) + PM_ANM; R(4) = 0; BL(0x800D3604u, hle_fn_801656C0);
    LFS(1, F_1_PM);
    R(3) = R(31) + PM_ANM_BLEND; R(5) = R(31) + PM_ANM_BODY; R(4) = 1; BL(0x800D3618u, hle_fn_801656C0);
    R(4) = gm_u32(R(31) + PM_NAMES);
    R(3) = R(31) + PM_RES_MDL; R(4) = gm_u32(R(4) + RN_BODY); BL(0x800D3628u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 52, R(3));
    R(4) = STAR_BODY_NAMES;
    R(3) = R(31) + PM_RES_ANM;
    R(0) = gm_u32(R(31) + PM_SCENE);
    R(0) = R(0) << 2;
    R(4) = gm_u32(R(4) + R(0)); BL(0x800D3648u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    R(0) = gm_u32(sp + 52);
    R(4) = sp + 20;
    gm_set_u32(sp + 16, R(3));
    R(3) = R(31) + PM_BODY_CLR;
    R(5) = sp + 16;
    R(6) = R(31) + PM_HEAP;
    gm_set_u32(sp + 20, R(0));
    R(7) = 0; R(8) = 1; BL(0x800D3670u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    R(4) = gm_u32(R(31) + PM_NAMES);
    R(3) = R(31) + PM_RES_MDL; R(4) = gm_u32(R(4) + RN_HEAD); BL(0x800D3680u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    R(0) = gm_u32(R(31) + PM_SCENE);
    NV_R(30, R(3));
    R(3) = R(31) + PM_RES_ANM;
    R(0) = R(0) << 2;
    R(4) = STAR_HEAD_NAMES; R(4) = gm_u32(R(4) + R(0)); BL(0x800D36A0u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + PM_HEAD_CLR;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(30));
    R(6) = R(31) + PM_HEAP;
    R(7) = 0; R(8) = 1; BL(0x800D36C4u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
}

/* 0x800D36E0: dPlayerMdl_c::_calc: the body, the head on its joint, the head and hat positions */
static void pm_calc(GM_CTX) {
    I2_FN(0x800D36E0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x800D36F8u, hle_fn_800D4CD0);
    R(0) = 0;
    gm_set_u32(R(31) + PM_CALC_STEP, R(0));
    R(3) = R(31); VCALL(0x800D3714u, R(31), 0, VT_PM_BODY_MDL);
    R(4) = R(31) + PM_DRAW_MTX; BL(0x800D371Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31); VCALL(0x800D3730u, R(31), 0, VT_PM_BODY_MDL);
    R(4) = 0; BL(0x800D3738u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(31); R(4) = sp + 152; R(5) = gm_u32(R(31) + PM_HEAD_JOINT); VCALL(0x800D3754u, R(31), 0, VT_PM_JOINT_MTX);
    LFS(1, R(31) + PM_HEAD_OFS);
    R(3) = sp + 56;
    LFS(2, R(31) + PM_HEAD_OFS_Y);
    LFS(3, R(31) + PM_HEAD_OFS_Z);
    BL(0x800D3768u, PSMTXTrans_801C0BD0);
    R(3) = sp + 152; R(4) = sp + 56; R(5) = R(3); BL(0x800D3778u, hle_PSMTXConcat);
    R(0) = gm_u32(R(31) + PM_MDL_NO);
    R(4) = sp + 152;
    R(0) = R(0) << 7;
    R(3) = R(31) + R(0); R(3) = R(3) + PM_HEADS; BL(0x800D3790u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(0) = gm_u32(R(31) + PM_MDL_NO);
    R(4) = 0;
    R(0) = R(0) << 7;
    R(3) = R(31) + R(0); R(3) = R(3) + PM_HEADS; BL(0x800D37A8u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(31); R(4) = sp + 104; R(5) = gm_u32(R(31) + PM_HEAD_JOINT); VCALL(0x800D37C4u, R(31), 0, VT_PM_JOINT_MTX);
    R(3) = sp + 104; R(4) = R(31) + PM_HEAD_POS; BL(0x800D37D0u, hle_fn_8016F130);
    R(0) = gm_u32(R(31) + PM_MDL_NO);
    R(3) = sp + 8;
    R(4) = gm_u32(R(31) + PM_NAMES);
    R(0) = R(0) << 2;
    LFS(1, F_0_PM);
    R(4) = R(4) + R(0);
    LFS(0, R(4) + RN_HAT_LEN);
    FMR(3, 1);
    FNEG(2, 0);
    BL(0x800D37F8u, PSMTXTrans_801C0BD0);
    R(3) = sp + 104; R(4) = sp + 8; R(5) = R(3); BL(0x800D3808u, hle_PSMTXConcat);
    R(3) = sp + 104; R(4) = R(31) + PM_HAT_TOP; BL(0x800D3814u, hle_fn_8016F130);
}

/* 0x800D3830: dPlayerMdl_c::calc2: the body only */
static void pm_calc2(GM_CTX) {
    I2_FN(0x800D3830u);
    R(0) = 2;
    NV_R(31, R(3));
    gm_set_u32(R(3) + PM_CALC_STEP, R(0));
    VCALL(0x800D385Cu, R(3), 0, VT_PM_BODY_MDL);
    R(4) = R(31) + PM_DRAW_MTX; BL(0x800D3864u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31); VCALL(0x800D3878u, R(31), 0, VT_PM_BODY_MDL);
    R(4) = 0; BL(0x800D3880u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x800D38A0: dPlayerMdl_c::play: the animations, the blink at random, the propeller */
static void pm_play(GM_CTX) {
    I2_FN(0x800D38A0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x800D38B8u, hle_fn_800D5170);
    R(3) = R(31); BL(0x800D38C0u, hle_fn_800D6A30);
    R(3) = R(31) + PM_ANM; VCALL(0x800D38D4u, R(31), PM_ANM, VT_M3_PLAY);
    R(3) = R(31) + PM_ANM_BODY; VCALL(0x800D38E8u, R(31), PM_ANM_BODY, VT_M3_PLAY);
    R(3) = R(31) + PM_HEAD_CLR; VCALL(0x800D38FCu, R(31), PM_HEAD_CLR, VT_M3_PLAY);
    R(3) = R(31) + PM_BODY_CLR; VCALL(0x800D3910u, R(31), PM_BODY_CLR, VT_M3_PLAY);
    R(3) = R(31); VCALL(0x800D3924u, R(31), 0, VT_PM_BODY_MDL);
    VCALL(0x800D3934u, R(3), 0, VT_M3_ENTRY);
    R(0) = gm_u32(R(31) + PM_MDL_NO);
    R(0) = R(0) << 7;
    R(3) = R(31) + R(0); R(3) = R(3) + PM_HEADS; VCALL(0x800D3950u, R(3), 0, VT_M3_ENTRY);
    R(0) = gm_u32(R(31) + PM_TEX_ANM);
    if (CMPS(R(0), 1) == 0) {
        R(0) = gm_u32(R(31) + PM_BLINK_TIMER);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(31); BL(0x800D3970u, hle_fn_800D3CB0);
            LFS(1, F_0_PM);
            R(4) = 1; BL(0x800D397Cu, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
            R(3) = gm_u32(R(31) + PM_BLINK_TIMER);
            R(0) = R(3) - 1;
            gm_set_u32(R(31) + PM_BLINK_TIMER, R(0));
        } else {
            R(3) = R(31); BL(0x800D3994u, hle_fn_800D3CB0);
            LFS(1, F_1_PM);
            R(4) = 1; BL(0x800D39A0u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
            R(3) = R(31); BL(0x800D39A8u, hle_fn_800D3CB0);
            LFS(1, F_0_PM);
            R(4) = 1; BL(0x800D39B4u, hle_queryEntrySomething__Q23m3d11anmTexPat_cFv);
            if (CMPS(R(3), 0) != 0) {
                LFS(1, F_60);
                BL(0x800D39C4u, hle_fn_80161400);
                LFS(0, F_3_PM);
                FS(0, F(0) + F(1));
                FCTIWZ(0, 0);
                st64(base, sp + 8, FU(0));
                R(0) = gm_u32(sp + 12);
                gm_set_u32(R(31) + PM_BLINK_TIMER, R(0));
            }
        }
    }
    R(3) = R(31); BL(0x800D39E4u, hle_fn_800D3CB0);
    R(4) = 1; BL(0x800D39ECu, hle_processOneEntry__Q23m3d11anmTexPat_cFv);
    R(3) = R(31) + PM_BODY_TEX; VCALL(0x800D3A00u, R(31), PM_BODY_TEX, VT_M3_PLAY);
    R(3) = (uint32_t)(int32_t)gm_s16(R(31) + PM_PROPEL_SPEED);
    R(0) = (uint32_t)(int32_t)gm_s16(R(31) + PM_PROPEL_ANG);
    R(0) = R(0) - R(3);
    gm_set_u16(R(31) + PM_PROPEL_ANG, (uint16_t)R(0));
}

/* 0x800D3A30: dPlayerMdl_c::draw */
static void pm_draw(GM_CTX) {
    I2_FN(0x800D3A30u);
    NV_R(31, R(3));
    VCALL(0x800D3A54u, R(3), 0, VT_PM_BODY_MDL);
    VCALL(0x800D3A64u, R(3), 0, VT_M3_PLAY);
    R(0) = gm_u32(R(31) + PM_MDL_NO);
    R(0) = R(0) << 7;
    R(3) = R(31) + R(0); R(3) = R(3) + PM_HEADS; VCALL(0x800D3A80u, R(3), 0, VT_M3_PLAY);
    R(3) = R(31); VCALL(0x800D3A94u, R(31), 0, VT_PM_BODY_MDL);
    R(4) = R(3); R(3) = R(31); BL(0x800D3AA0u, hle_fn_800D5B90);
    R(0) = gm_u32(R(31) + PM_MDL_NO);
    R(3) = R(31);
    R(0) = R(0) << 7;
    R(4) = R(31) + R(0); R(4) = R(4) + PM_HEADS; BL(0x800D3AB8u, hle_fn_800D5B90);
}

/* 0x800D3AD0: (by use) the face at rest */
static void pm_resetHeadTex(GM_CTX) {
    I2_FN(0x800D3AD0u);
    const gptr sp = gm_frame_sp;
    R(4) = STR_PH_WAIT;
    NV_R(31, R(3));
    R(3) = R(3) + PM_RES_MDL; BL(0x800D3AF0u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    LFS(1, F_0_PM);
    R(4) = sp + 8;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31);
    FMR(2, 1);
    R(5) = 0; BL(0x800D3B0Cu, hle_fn_800D3B20);
}

/* 0x800D3B20: (by use) a face animation (rate, frame) */
static void pm_setHeadTex(GM_CTX) {
    I2_FN(0x800D3B20u);
    const gptr sp = gm_frame_sp;
    FMR(31, 2);
    FMR(30, 1);
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(0) = gm_u32(R(4));
    gm_set_u32(sp + 8, R(0));
    BL(0x800D3B58u, hle_fn_800D3CB0);
    R(0) = gm_u32(R(30) + PM_MDL_NO);
    R(7) = R(31);
    R(5) = sp + 8;
    R(6) = 1;
    R(0) = R(0) << 7;
    R(4) = R(30) + R(0); R(4) = R(4) + PM_HEADS; BL(0x800D3B78u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(3) = R(30); BL(0x800D3B80u, hle_fn_800D3CB0);
    FMR(1, 30);
    R(4) = 1; BL(0x800D3B8Cu, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(30); BL(0x800D3B94u, hle_fn_800D3CB0);
    FMR(1, 31);
    R(4) = 1; BL(0x800D3BA0u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    R(0) = gm_u32(R(30) + PM_MDL_NO);
    R(3) = R(30);
    R(0) = R(0) << 7;
    R(4) = R(30) + R(0);
    NV_R(31, R(4) + PM_HEADS);
    BL(0x800D3BB8u, hle_fn_800D3CB0);
    R(4) = R(3); R(3) = R(31); VCALL(0x800D3BD0u, R(31), 0, VT_M3_SET_ANM);
}

/* 0x800D3BF0: dPlayerMdl_c::(slot 128): the face animation n (HEAD_TEX_ANMS) */
static void pm_setTexAnm(GM_CTX) {
    I2_FN(0x800D3BF0u);
    const gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + PM_TEX_ANM);
    if (CMPS(R(0), R(4)) == 0) return;
    gm_set_u32(R(3) + PM_TEX_ANM, R(4));
    R(0) = R(4) << 4;
    R(3) = R(3) + PM_RES_MDL;
    R(5) = HEAD_TEX_ANMS;
    R(4) = gm_u32(R(5) + R(0));
    NV_R(31, R(5) + R(0));
    BL(0x800D3C34u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30);
    R(5) = gm_u32(R(31) + 4);
    R(4) = sp + 8;
    LFS(1, R(31) + 8);
    LFS(2, R(31) + 12);
    BL(0x800D3C50u, hle_fn_800D3B20);
    R(0) = gm_u32(R(30) + PM_TEX_ANM);
    if (CMPS(R(0), 0) == 0) {
        R(0) = 0;
        gm_set_u32(R(30) + PM_BLINK_TIMER, R(0));
    }
}

/* 0x800D3C80: (by use) the face again (another model) */
static void pm_restartHeadTex(GM_CTX) {
    R(4) = gm_u32(R(3) + PM_TEX_ANM);
    if (CMPS(R(4), 0) == 0) {
        hle_fn_800D3AD0(ctx, base);
    } else {
        R(0) = 0;
        gm_set_u32(R(3) + PM_TEX_ANM, R(0));
        VTAIL(R(3), 0, VT_PM_TEX_ANM);
    }
}

/* 0x800D3CB0: (by use) the shown model's face animation */
static void pm_getHeadTex(GM_CTX) {
    R(0) = gm_u32(R(3) + PM_MDL_NO);
    if (CMPS(R(0), 2) == 0) {
        R(3) = R(3) + PM_HEAD_TEX_2;
    } else if (CMPS(R(0), 3) != 0) {
        R(3) = R(3) + PM_HEAD_TEX;
    } else {
        R(3) = R(3) + PM_HEAD_TEX_3;
    }
}

/* the penguin suit's riding animations: an index into pm_p_anms by the animation, -1: none (the
   compares as the compiler ordered them) */
enum { P_HIP_TO_STOOP, P_STOOP, P_STOOP_START, P_SLIP_TO_STOOP, P_EAT, P_EAT_OUT, P_EAT_SUCCESS, P_EAT_FAIL, P_EAT_SUCCESSB, P_S_JUMP, P_S_JUMP2, P_S_JUMPED };
static const struct { uint32_t ra; gptr name; } pm_p_anms[] = {
    { 0x800D3D94u, PM_STRINGS + 280 }, { 0x800D3DACu, PM_STRINGS + 296 }, { 0x800D3DC4u, PM_STRINGS + 308 },      /* P_Rhip_to_stoop, P_Rstoop, P_Rstoop_start */
    { 0x800D3DDCu, PM_STRINGS + 324 }, { 0x800D3DF4u, STR_P_RSEAT },      { 0x800D3E0Cu, PM_STRINGS + 344 },      /* P_Rslip_to_stoop, P_RSeat, P_RSeat_out */
    { 0x800D3E24u, PM_STRINGS + 360 }, { 0x800D3E3Cu, PM_STRINGS + 376 }, { 0x800D3E54u, PM_STRINGS + 392 },      /* P_RSeat_success, P_RSeat_fail, P_RSeat_successB */
    { 0x800D3E6Cu, PM_STRINGS + 412 }, { 0x800D3E84u, PM_STRINGS + 424 }, { 0x800D3E9Cu, PM_STRINGS + 436 },      /* P_Rsjump, P_RSjump2, P_RSjumped */
};
static int pm_p_anm(GM_CTX, uint32_t id) {
    if (CMPS(id, ANM_RS_EAT_OUT) == 0) return P_EAT_OUT;
    if (CR_LT) {
        if (CMPS(id, ANM_STOOP_START) == 0) return P_STOOP_START;
        if (CR_GT) {
            if (CMPS(id, ANM_SLIP_TO_STOOP) == 0) return P_SLIP_TO_STOOP;
            return CR_GT && CMPS(id, ANM_RS_EAT) >= 0 ? P_EAT : -1;
        }
        if (CMPS(id, ANM_HIP_TO_STOOP) == 0) return P_HIP_TO_STOOP;
        return CR_GT ? P_STOOP : -1;
    }
    if (CMPS(id, ANM_S_JUMP) == 0) return P_S_JUMP;
    if (CR_GT) {
        if (CMPS(id, ANM_S_JUMPED) == 0) return P_S_JUMPED;
        return CR_LT ? P_S_JUMP2 : -1;
    }
    if (CMPS(id, ANM_RS_EAT_SUCCESSB) == 0) return P_EAT_SUCCESSB;
    if (CR_GT) return -1;
    return CMPS(id, ANM_RS_EAT_FAIL) >= 0 ? P_EAT_FAIL : P_EAT_SUCCESS;
}
/* 0x800D3CE0: dPlayerMdl_c::setPersonalRideAnm: the penguin suit's (P_R*) */
static void pm_setPersonalRideAnm(GM_CTX) {
    I2_FN(0x800D3CE0u);
    R(6) = PM_STRINGS;
    NV_R(31, R(5)); NV_R(30, R(3));
    R(0) = gm_u32(R(3) + PM_MDL_NO);
    if (CMPS(R(0), MDL_NO_PENGUIN) != 0) { R(3) = 0; return; }
    R(0) = 0;
    const int k = pm_p_anm(GM_PASS, R(4));
    if (k >= 0) {
        R(3) = R(3) + PM_RES_ANM; R(4) = pm_p_anms[k].name; BL(pm_p_anms[k].ra, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(R(31), R(3));
        R(0) = 1;
    }
    if (CMPS(R(0), 0) == 0) { R(3) = 0; return; }
    R(4) = gm_u32(R(30) + PM_FLAGS);
    R(3) = 1;
    R(0) = gm_u32(R(30) + PM_BODY_FLAGS);
    R(4) = R(4) | AF_PENGUIN;
    gm_set_u32(R(30) + PM_FLAGS, R(4));
    R(0) = R(0) | AF_PENGUIN;
    gm_set_u32(R(30) + PM_BODY_FLAGS, R(0));
}

/* 0x800D3EF0: dPlayerMdl_c::setPersonalAnm: the jump's pick, the mini's and the penguin suit's */
static void pm_setPersonalAnm(GM_CTX) {
    I2_FN(0x800D3EF0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(6));
    NV_R(30, R(5));
    R(5) = sp + 8;
    NV_R(29, R(4));
    NV_R(28, R(3));
    VCALL(0x800D3F30u, R(3), 0, VT_PM_ANM_NAME);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(28) + PM_RES_ANM; R(4) = sp + 8; BL(0x800D3F44u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(R(30), R(3));
        R(3) = 1;
        return;
    }
    R(0) = gm_u32(R(28) + PM_MDL_NO);
    if (CMPS(R(0), 2) != 0) {
        if (CMPS(R(0), 3) == 0 &&
            (R(0) = (uint32_t)((int32_t)R(29) * 36), R(3) = PLAYER_ANIM_STATES, R(3) = R(3) + R(0), R(4) = gm_u32(R(3) + AS_P_BODY), CMPS(R(4), 0) != 0)) {
            R(3) = R(28) + PM_RES_ANM; BL(0x800D4004u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(R(30), R(3));
            if (CMPS(R(31), 0) == 0) {
                R(0) = gm_u32(R(28) + PM_FLAGS);
                R(0) = R(0) | AF_PENGUIN;
                gm_set_u32(R(28) + PM_FLAGS, R(0));
            }
            R(0) = gm_u32(R(28) + PM_BODY_FLAGS);
            R(3) = 1;
            R(0) = R(0) | AF_PENGUIN;
            gm_set_u32(R(28) + PM_BODY_FLAGS, R(0));
            return;
        }
    } else {
        R(0) = 0;
        if (CMPS(R(29), 130) == 0) {
            R(3) = R(28) + PM_RES_ANM;
            R(4) = STR_PL_LOW_WALK_START; BL(0x800D3F84u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(R(30), R(3));
            R(0) = 1;
        } else if (CMPS(R(29), 131) == 0) {
            R(3) = R(28) + PM_RES_ANM; R(4) = STR_PL_LOW_WALK; BL(0x800D3FA0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(R(30), R(3));
            R(0) = 1;
        }
        if (CMPS(R(0), 0) != 0) {
            if (CMPS(R(31), 0) == 0) {
                R(0) = gm_u32(R(28) + PM_FLAGS);
                R(0) = R(0) | AF_MINI;
                gm_set_u32(R(28) + PM_FLAGS, R(0));
            }
            R(0) = gm_u32(R(28) + PM_BODY_FLAGS);
            R(3) = 1;
            R(0) = R(0) | AF_MINI;
            gm_set_u32(R(28) + PM_BODY_FLAGS, R(0));
            return;
        }
    }
    R(3) = 0;
}

/* 0x800D4060: dPlayerMdl_c::(slot 88): the jump's animation name */
static void pm_getAnmName(GM_CTX) {
    I2_FN(0x800D4060u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x800D4088u, hle_fn_800D6840);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(0) = gm_u32(R(29) + PM_MDL_NO);
        if (CMPS(R(0), 3) == 0 && CMPS(R(30), 5) == 0 && (R(0) = gm_u32(R(29) + PM_JUMP_RND), CMPS(R(0), 0) == 0)) {
            R(3) = R(31); R(4) = STR_P_JUMP; R(5) = 32; BL(0x800D40C0u, strncpy_802E19F8);
        }
        R(3) = 1;
    }
}

/* 0x800D40F0: dPlayerMdl_c::copyAnm: the animations to another model */
static void pm_copyAnm(GM_CTX) {
    SAVEGPR_FN(0x800D40F0u, 32);
    R(4) = gm_u32(R(3) + PM_OLD_MDL_NO);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + PM_MDL_NO);
    R(4) = (uint32_t)(int32_t)(int8_t)R(4);
    NV_R(27, (uint32_t)(int32_t)(int8_t)R(0));
    if (CMPS(R(4), R(27)) != 0) {
        NV_R(30, R(4) << 7);
        R(4) = 0;
        R(3) = R(3) + R(30);
        NV_R(29, R(3) + PM_MODELS);
        R(3) = R(29); BL(0x800D4140u, hle_fn_80168520);
        NV_R(27, R(27) << 7);
        R(4) = R(31) + PM_ANM_BLEND;
        R(3) = R(31) + R(27);
        NV_R(28, R(3) + PM_MODELS);
        R(3) = R(28); VCALL(0x800D4164u, R(28), 0, 24);
        R(3) = R(31) + R(30);
        R(4) = 3;
        NV_R(30, R(3) + PM_HEADS);
        R(3) = R(30); BL(0x800D4178u, hle_fn_80168520);
        R(3) = R(29); R(4) = 3; BL(0x800D4184u, hle_fn_80168520);
        R(0) = gm_u32(R(31) + PM_FLAGS2);
        R(0) = R(0) & MF2_STAR_ANM;
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(31); R(4) = R(30); BL(0x800D419Cu, hle_fn_800D4C70);
            R(3) = R(31); R(4) = R(29); BL(0x800D41A8u, hle_fn_800D4C70);
            R(4) = R(31) + R(27);
            R(3) = R(31); R(4) = R(4) + PM_HEADS; R(5) = R(31) + PM_HEAD_CLR; BL(0x800D41BCu, hle_fn_800D4C10);
            R(3) = R(31); R(4) = R(28); R(5) = R(31) + PM_BODY_CLR; BL(0x800D41CCu, hle_fn_800D4C10);
        }
    }
    R(0) = gm_u32(R(31) + PM_NEXT_ANM_ID);
    if (CMPS(R(0), -1) != 0) return;
    NV_R(27, gm_u32(R(31) + PM_ANM_ID));
    if (CMPS(R(27), 0) < 0) {
        NV_R(27, 0);
    }
    R(0) = (uint32_t)-1;
    gm_set_u32(R(31) + PM_ANM_ID, R(0));
    R(3) = R(31) + PM_ANM; BL(0x800D41F8u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    FMR(31, 1);
    R(3) = R(31) + PM_ANM; BL(0x800D4204u, hle_getUpdateRate__Q23m3d6banm_cFv);
    FMR(3, 31);
    LFS(2, F_0_PM);
    R(3) = R(31); R(4) = R(27); BL(0x800D4218u, hle_StartAnimOrig);
}

/* 0x800D4240: dPlayerMdl_c::_setFootAnm: the whole body, and the crouch height */
static void pm_setFootAnm(GM_CTX) {
    I2_FN(0x800D4240u);
    const gptr sp = gm_frame_sp;
    FMR(31, 3);
    FMR(30, 2);
    FMR(29, 1);
    NV_R(31, R(3));
    NV_R(30, R(5));
    NV_R(28, R(4));
    R(0) = gm_u32(R(3) + PM_MDL_NO);
    R(6) = gm_u32(R(3) + PM_NAMES);
    R(3) = R(3) + PM_RES_MDL;
    R(0) = R(0) << 2;
    R(6) = R(6) + R(0); R(4) = gm_u32(R(6) + RN_BODY); BL(0x800D42A8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    R(0) = gm_u32(R(28));
    R(3) = R(31);
    gm_set_u32(sp + 8, R(0));
    NV_R(29, R(31) + PM_ANM);
    VCALL(0x800D42C8u, R(31), 0, VT_PM_BODY_MDL);
    R(4) = R(3);
    R(3) = R(29); R(6) = R(30); R(5) = sp + 8; BL(0x800D42DCu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FMR(1, 29);
    R(3) = R(29); BL(0x800D42E8u, hle_setUpdateRate__Q23m3d6banm_cFf);
    FMR(1, 30);
    R(3) = R(29); BL(0x800D42F4u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(3) = gm_u32(R(28));
    R(0) = 0x43300000u;
    gm_set_u32(sp + 16, R(0));
    R(0) = gm_u16(R(3) + 32);
    FU(1) = ld64(base, D_INT_BIAS_PM);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(0));
    FU(0) = ld64(base, sp + 16);
    FS(0, F(0) - F(1));
    FGE(F(30), F(0));
    R(3) = R(31); VCALL(0x800D4334u, R(31), 0, VT_PM_BODY_MDL);
    FMR(1, 31);
    R(4) = R(31) + PM_ANM_BLEND; BL(0x800D4340u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    FCTIWZ(0, 31);
    R(0) = gm_u32(R(31) + PM_FLAGS);
    st64(base, sp + 24, FU(0));
    R(0) = R(0) & AF_STOOP;
    const int c1 = CMPS(R(0), 0);
    R(0) = gm_u32(sp + 28);
    gm_set_u32(R(31) + PM_Y_OFS_TIMER, R(0));
    if (c1 == 0) {
        LFS(0, F_0_PM);
        STFS(R(31) + PM_Y_OFS_TO, 0);
    } else {
        R(0) = gm_u32(R(31) + PM_MDL_NO);
        NV_R(30, HA(PY_MDL_HIO));
        R(4) = gm_u8(R(31) + PM_TYPE);
        R(3) = PY_MDL_HIO;
        NV_R(29, R(0) & 0xFFu);
        BL(0x800D4374u, hle_changeHioType__16dPyMdlBase_HIO_cFUc);
        R(0) = R(3) & 0xFFu;
        R(4) = PY_MDL_HIO;
        R(3) = (uint32_t)((int32_t)R(0) * 68);
        R(0) = (R(29) << 2) & 0x3FCu;
        R(3) = R(4) + R(3);
        R(3) = R(3) + R(0);
        LFS(0, R(3) + MH_MODEL_STOOP_Y);
        STFS(R(31) + PM_Y_OFS_TO, 0);
    }
    R(3) = R(31); BL(0x800D43A8u, hle_fn_800D6A30);
}

/* 0x800D43E0: dPlayerMdl_c::_setBodyAnm: the upper body */
static void pm_setBodyAnm(GM_CTX) {
    I2_FN(0x800D43E0u);
    const gptr sp = gm_frame_sp;
    FMR(31, 3);
    FMR(30, 2);
    FMR(29, 1);
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(0) = gm_u32(R(3) + PM_MDL_NO);
    R(6) = gm_u32(R(3) + PM_NAMES);
    R(3) = R(3) + PM_RES_MDL;
    R(0) = R(0) << 2;
    R(6) = R(6) + R(0); R(4) = gm_u32(R(6) + RN_BODY); BL(0x800D4448u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    R(0) = gm_u32(R(29));
    R(3) = R(28);
    gm_set_u32(sp + 8, R(0));
    NV_R(31, R(28) + PM_ANM_BODY);
    VCALL(0x800D4468u, R(28), 0, VT_PM_BODY_MDL);
    R(4) = R(3);
    R(3) = R(31); R(6) = R(30); R(5) = sp + 8; BL(0x800D447Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FMR(1, 29);
    R(3) = R(31); BL(0x800D4488u, hle_setUpdateRate__Q23m3d6banm_cFf);
    FMR(1, 30);
    R(3) = R(31); BL(0x800D4494u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(3) = gm_u32(R(29));
    R(0) = 0x43300000u;
    gm_set_u32(sp + 16, R(0));
    R(0) = gm_u16(R(3) + 32);
    FU(1) = ld64(base, D_INT_BIAS_PM);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(0));
    FU(0) = ld64(base, sp + 16);
    FS(0, F(0) - F(1));
    FGE(F(30), F(0));
    R(3) = R(28); VCALL(0x800D44D4u, R(28), 0, VT_PM_BODY_MDL);
    FMR(1, 31);
    R(4) = R(28) + PM_ANM_BLEND; BL(0x800D44E0u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
}

/* 0x800D4520: dPlayerMdl_c::setAnmBind: which joints each animation moves */
static void pm_setAnmBind(GM_CTX) {
    I2_FN(0x800D4520u);
    const gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + PM_MDL_NO);
    R(4) = gm_u32(R(3) + PM_NAMES);
    R(3) = R(3) + PM_RES_MDL;
    R(0) = R(0) << 2;
    R(4) = R(4) + R(0); R(4) = gm_u32(R(4) + RN_BODY); BL(0x800D4558u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    NV_R(30, gm_u32(R(29) + PM_ANM_OBJ));
    NV_R(31, R(3));
    R(3) = R(30); VCALL(0x800D4574u, R(30), 0, 52);
    NV_R(29, gm_u32(R(29) + PM_ANM_BODY_OBJ));
    R(3) = R(29); VCALL(0x800D458Cu, R(29), 0, 52);
    gm_set_u32(sp + 24, R(31));
    R(3) = R(30); R(4) = sp + 24; R(5) = 5; R(6) = 1; VCALL(0x800D45B0u, R(30), 0, 80);
    gm_set_u32(sp + 20, R(31));
    R(3) = R(30); R(4) = sp + 20; R(5) = 2; R(6) = 1; VCALL(0x800D45D4u, R(30), 0, 80);
    gm_set_u32(sp + 16, R(31));
    R(3) = R(30); R(4) = sp + 16; R(5) = 1; R(6) = 0; VCALL(0x800D45F8u, R(30), 0, 80);
    gm_set_u32(sp + 12, R(31));
    R(3) = R(30); R(4) = sp + 12; R(5) = 0; R(6) = 0; VCALL(0x800D461Cu, R(30), 0, 80);
    gm_set_u32(sp + 8, R(31));
    R(3) = R(29); R(4) = sp + 8; R(5) = 8; R(6) = 1; VCALL(0x800D4640u, R(29), 0, 80);
}

/* 0x800D4660: dPlayerMdl_c::(slot 176): the model shown */
static void pm_changeModel(GM_CTX) {
    R(0) = gm_u32(R(3) + PM_MDL_NO);
    gm_set_u32(R(3) + PM_OLD_MDL_NO, R(0));
    gm_set_u32(R(3) + PM_MDL_NO, R(4));
}

/* 0x800D4670: dPlayerMdl_c::setPlayerMode: the mode's model and colours */
static void pm_setPlayerMode(GM_CTX) {
    I2_FN(0x800D4670u);
    R(0) = R(4) << 2;
    R(5) = MDL_NO_OF_MODE;
    NV_R(31, R(3));
    gm_set_u8(R(3) + PM_MODE, (uint8_t)R(4));
    R(4) = gm_u32(R(5) + R(0)); VCALL(0x800D46A8u, R(3), 0, VT_PM_CHANGE_MODEL);
    R(3) = gm_u32(R(31) + PM_OLD_MDL_NO);
    R(0) = gm_u32(R(31) + PM_MDL_NO);
    if (CMPS(R(3), R(0)) != 0) {
        R(3) = R(31); VCALL(0x800D46CCu, R(31), 0, VT_PM_COPY_ANM);
        R(3) = R(31); BL(0x800D46D4u, hle_fn_800D4CD0);
        R(3) = R(31); BL(0x800D46DCu, hle_fn_800D3C80);
        R(0) = 255;
        gm_set_u8(R(31) + PM_COLOR, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(31) + PM_MODE);
    if (CMPS(R(0), 2) == 0) {
        R(3) = R(31); R(4) = 1; VCALL(0x800D4714u, R(31), 0, VT_PM_SET_COLOR);
    } else if (CMPS(R(0), 6) == 0) {
        R(3) = R(31); R(4) = 2; VCALL(0x800D4730u, R(31), 0, VT_PM_SET_COLOR);
    } else {
        R(3) = R(31); R(4) = 0; VCALL(0x800D474Cu, R(31), 0, VT_PM_SET_COLOR);
    }
    R(3) = R(31); VCALL(0x800D4760u, R(31), 0, VT_PM_CALC);
}

/* 0x800D4780: dPlayerMdl_c::setColorType (empty) */
static void pm_setColorType(GM_CTX) { }

/* 0x800D4790: dPlayerMdl_c::setDark(n): darken the materials by n / 255 */
static void pm_setDark(GM_CTX) {
    I2_FN(0x800D4790u);
    const gptr sp = gm_frame_sp;
    FU(3) = ld64(base, D_INT_BIAS_PM);
    R(6) = 0;
    R(0) = R(4) ^ 0x80000000u;
    LFS(2, F_255);
    R(5) = sp + 24;
    R(4) = 1;
    LFS(0, F_1_PM);
    NV_R(31, 0x43300000u);
    gm_set_u32(sp + 44, R(0));
    gm_set_u32(sp + 40, R(31));
    FU(1) = ld64(base, sp + 40);
    NV_R(30, R(3));
    FS(1, F(1) - F(3));
    FS(1, F(1) / F(2));
    FS(30, F(0) - F(1));
    FS(0, F(2) * F(30));
    FCTIWZ(0, 0);
    st64(base, sp + 48, FU(0));
    NV_R(28, gm_u32(sp + 52));
    gm_set_u8(sp + 20, (uint8_t)R(28));
    gm_set_u8(sp + 21, (uint8_t)R(28));
    gm_set_u8(sp + 22, (uint8_t)R(28));
    gm_set_u8(sp + 23, (uint8_t)R(28));
    R(0) = gm_u32(sp + 20);
    gm_set_u32(sp + 24, R(0));
    R(0) = gm_u32(R(3) + PM_MDL_NO);
    R(0) = R(0) << 7;
    R(3) = R(3) + R(0); R(3) = R(3) + PM_HEADS; BL(0x800D4834u, hle_fn_80168710);
    gm_set_u8(sp + 12, (uint8_t)R(28));
    R(3) = R(30);
    NV_R(29, sp + 16);
    gm_set_u8(sp + 13, (uint8_t)R(28));
    gm_set_u8(sp + 14, (uint8_t)R(28));
    gm_set_u8(sp + 15, (uint8_t)R(28));
    R(0) = gm_u32(sp + 12);
    gm_set_u32(sp + 16, R(0));
    VCALL(0x800D4864u, R(30), 0, VT_PM_BODY_MDL);
    R(5) = R(29); R(4) = 1; R(6) = 0; BL(0x800D4874u, hle_fn_80168710);
    R(0) = gm_u32(R(30) + PM_MDL_NO);
    R(0) = R(0) << 7;
    R(3) = R(30) + R(0); R(3) = R(3) + PM_HEADS; BL(0x800D4888u, hle_fn_80168400);
    R(0) = 0;
    gm_set_u32(sp + 36, R(3));
    FU(31) = ld64(base, D_UINT_BIAS);
    NV_R(28, 0);
    gm_set_u32(sp + 32, R(0));
    for (;;) {
        R(3) = sp + 36; BL(0x800D493Cu, hle_GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv);
        if (CMPU(R(28), R(3)) >= 0) return;
        GM_LOOP();
        R(4) = R(28); R(3) = sp + 36; BL(0x800D48ACu, hle_GetResMat__Q34nw4r3g3d6ResMdlCFUl);
        R(0) = gm_u32(R(3) + 60);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0;
        } else {
            R(3) = R(3) + R(0);
        }
        R(0) = R(3) + 32;
        gm_set_u32(sp + 32, R(0));
        R(3) = sp + 32; R(5) = sp + 28; R(4) = 2; BL(0x800D48DCu, hle_fn_8023D300);
        R(0) = gm_u8(sp + 31);
        R(4) = R(28);
        gm_set_u32(sp + 52, R(0));
        R(6) = sp + 8;
        R(5) = 2;
        R(7) = 0;
        gm_set_u32(sp + 48, R(31));
        FU(0) = ld64(base, sp + 48);
        FS(0, F(0) - F(31));
        FS(0, F(0) * F(30));
        FCTIWZ(0, 0);
        st64(base, sp + 40, FU(0));
        R(0) = gm_u32(sp + 44);
        gm_set_u8(sp + 31, (uint8_t)R(0));
        R(0) = gm_u32(sp + 28);
        gm_set_u32(sp + 8, R(0));
        R(0) = gm_u32(R(30) + PM_MDL_NO);
        R(0) = R(0) << 7;
        R(3) = R(30) + R(0); R(3) = R(3) + PM_HEADS; BL(0x800D4930u, hle_fn_801685E0);
        NV_R(28, R(28) + 1);
    }
}

/* 0x800D4980: dPlayerMdl_c::getHeadPropelJointMtx: the mini's propeller */
static void pm_getHeadPropelJointMtx(GM_CTX) {
    I2_FN(0x800D4980u);
    R(0) = gm_u32(R(3) + PM_MDL_NO);
    if (CMPS(R(0), 2) != 0) {
        R(3) = 0;
    } else {
        R(0) = R(0) << 7;
        R(5) = R(4);
        R(3) = R(3) + R(0); R(4) = 1; R(3) = R(3) + PM_HEADS; BL(0x800D49B0u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
        R(3) = 1;
    }
}

/* 0x800D49D0: dPlayerMdl_c::onStarAnm */
static void pm_onStarAnm(GM_CTX) {
    I2_FN(0x800D49D0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + PM_FLAGS2);
    R(0) = R(0) & MF2_STAR_ANM;
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u32(R(3) + PM_MDL_NO);
    R(5) = R(3) + PM_HEAD_CLR;
    R(4) = gm_u32(R(3) + PM_FLAGS2);
    R(0) = R(0) << 7;
    R(4) = R(4) | MF2_STAR_ANM;
    gm_set_u32(R(3) + PM_FLAGS2, R(4));
    R(4) = R(3) + R(0); R(4) = R(4) + PM_HEADS; BL(0x800D4A14u, hle_fn_800D4C10);
    R(3) = R(31); VCALL(0x800D4A28u, R(31), 0, VT_PM_BODY_MDL);
    R(4) = R(3); R(3) = R(31); R(5) = R(31) + PM_BODY_CLR; BL(0x800D4A38u, hle_fn_800D4C10);
}

/* 0x800D4A50: dPlayerMdl_c::offStarAnm */
static void pm_offStarAnm(GM_CTX) {
    I2_FN(0x800D4A50u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + PM_FLAGS2);
    R(0) = R(0) & MF2_STAR_ANM;
    if (CMPS(R(0), 0) == 0) return;
    R(0) = gm_u32(R(3) + PM_MDL_NO);
    R(4) = gm_u32(R(3) + PM_FLAGS2);
    R(0) = R(0) << 7;
    R(4) = R(4) & ~MF2_STAR_ANM;
    gm_set_u32(R(3) + PM_FLAGS2, R(4));
    R(4) = R(3) + R(0); R(4) = R(4) + PM_HEADS; BL(0x800D4A90u, hle_fn_800D4C70);
    R(3) = R(31); VCALL(0x800D4AA4u, R(31), 0, VT_PM_BODY_MDL);
    R(4) = R(3); R(3) = R(31); BL(0x800D4AB0u, hle_fn_800D4C70);
}

/* 0x800D4AD0: (by use) the star colours' stages of every material */
static void pm_setStarCull(GM_CTX) {
    I2_FN(0x800D4AD0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    R(3) = R(31);
    NV_R(29, R(5));
    BL(0x800D4AF8u, hle_fn_80168400);
    gm_set_u32(sp + 32, R(3));
    NV_R(30, 0);
    NV_R(31, gm_u32(R(31) + 4));
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(31);
        R(4) = SCNMDL_TYPE;
        gm_set_u32(sp + 8, R(4));
        R(4) = sp + 8; VCALL(0x800D4B30u, R(31), 0, 8);
        if (CMPS(R(3), 0) != 0) {
            NV_R(30, 1);
        }
    }
    if (CMPS(R(30), 0) == 0) {
        NV_R(31, 0);
    }
    if (CMPS(R(31), 0) == 0) return;
    NV_R(30, 0);
    for (;;) {
        R(3) = sp + 32; BL(0x800D4BE8u, hle_GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv);
        if (CMPU(R(30), R(3)) >= 0) break;
        GM_LOOP();
        R(4) = R(31);
        R(5) = R(30); R(3) = sp + 36; BL(0x800D4B6Cu, hle___ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl);
        R(3) = sp + 36; R(4) = 0; BL(0x800D4B78u, hle_fn_8025C420);
        gm_set_u32(sp + 28, R(3));
        R(4) = R(29); R(3) = sp + 28; BL(0x800D4B88u, hle_fn_8023CCC0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = sp + 36; R(4) = 0; BL(0x800D4B9Cu, hle_fn_8025C5B0);
            gm_set_u32(sp + 24, R(3));
            R(3) = sp + 24; R(5) = sp + 20; R(6) = sp + 16; R(7) = sp + 12; R(4) = 1; BL(0x800D4BB8u, hle_fn_8023C760);
            R(5) = gm_u32(sp + 20);
            R(6) = R(29); R(7) = gm_u32(sp + 12); R(3) = sp + 24; R(4) = 1; BL(0x800D4BD0u, hle_fn_8023C830);
            R(3) = sp + 24; R(4) = 0; BL(0x800D4BDCu, hle_fn_8023CA20);
        }
        NV_R(30, R(30) + 1);
    }
}

/* 0x800D4C10: (by use) a model's star colours */
static void pm_setStarClr(GM_CTX) {
    I2_FN(0x800D4C10u);
    NV_R(31, R(5));
    R(5) = 3;
    NV_R(30, R(4));
    BL(0x800D4C34u, hle_fn_800D4AD0);
    R(3) = R(30); R(4) = R(31); VCALL(0x800D4C4Cu, R(30), 0, 24);
}

/* 0x800D4C70: (by use) ... and back */
static void pm_resetStarClr(GM_CTX) {
    I2_FN(0x800D4C70u);
    R(5) = 2;
    NV_R(31, R(4));
    BL(0x800D4C8Cu, hle_fn_800D4AD0);
    R(3) = R(31); R(4) = 2; BL(0x800D4C98u, hle_fn_80168520);
    R(3) = R(31); R(4) = 1; R(5) = 0; BL(0x800D4CA8u, hle_fn_8000D260);
    R(3) = R(31); R(4) = 3; R(5) = 0; BL(0x800D4CB8u, hle_fn_8000D3B0);
}

/* 0x800D4CD0: (by use) the joints' scale, blended with the animation */
static void pm_calcBodyScale(GM_CTX) {
    I2_FN(0x800D4CD0u);
    NV_R(31, R(3));
    VCALL(0x800D4CFCu, R(3), 0, VT_PM_BODY_MDL);
    LFS(31, R(3) + M3_40);
    R(3) = R(31); VCALL(0x800D4D14u, R(31), 0, VT_PM_BODY_SCALE);
    LFS(0, F_1_PM);
    if (FEQ(F(0), F(31))) {
        STFS(R(31) + PM_BODY_SCALE_FROM, 1);
        STFS(R(31) + PM_BODY_SCALE_TO, 1);
        STFS(R(31) + PM_BODY_SCALE, 1);
    } else {
        LFS(0, R(31) + PM_BODY_SCALE_TO);
        if (!FEQ(F(0), F(1))) {
            STFS(R(31) + PM_BODY_SCALE_FROM, 0);
            STFS(R(31) + PM_BODY_SCALE_TO, 1);
        }
        LFS(2, F_1_PM);
        FS(3, F(1) * F(31));
        LFS(0, R(31) + PM_BODY_SCALE_FROM);
        FS(1, F(2) - F(31));
        FS(0, F(0) * F(1));
        FS(0, F(3) + F(0));
        STFS(R(31) + PM_BODY_SCALE, 0);
    }
}

/* 0x800D4D80: dPlayerMdl_c::(slot 180): scale the joints; the penguin suit's feet */
static void pm_jointCallback(GM_CTX) {
    I2_FN(0x800D4D80u);
    const gptr sp = gm_frame_sp;
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(6) = gm_u32(R(5));
    if (CMPS(R(6), 0) == 0) {
        NV_R(31, 0);
    } else {
        NV_R(31, gm_u32(R(6) + 12));
    }
    if (CMPS(R(31), 0) == 0) return;
    if (CMPS(R(31), 1) != 0) {
        R(3) = R(29); R(4) = R(6) + 56; BL(0x800D4E20u, hle_fn_80241BE0);
        if (CMPS(R(31), 11) != 0 && CMPS(R(31), 14) != 0) return;
        R(0) = gm_u32(R(28) + PM_MDL_NO);
        if (CMPS(R(0), 3) != 0) return;
        R(0) = gm_u32(R(28) + PM_BODY_FLAGS);
        R(0) = R(0) & AF_PENGUIN;
        if (CMPS(R(0), 0) != 0) return;
        R(4) = gm_u32(R(30)); R(3) = R(29); R(4) = R(4) + 44; BL(0x800D4E58u, hle_fn_80241AA0);
        R(4) = gm_u32(R(30)); R(3) = R(29); R(4) = R(4) + 32; BL(0x800D4E68u, hle_fn_80241A00);
    } else {
        R(3) = R(29); R(4) = sp + 8; BL(0x800D4DDCu, hle_fn_802418B0);
        LFS(3, R(28) + PM_BODY_SCALE);
        R(3) = R(29);
        LFS(2, sp + 8);
        R(4) = sp + 8;
        LFS(1, sp + 12);
        LFS(0, sp + 16);
        FS(2, F(2) * F(3));
        FS(1, F(1) * F(3));
        FS(0, F(0) * F(3));
        STFS(sp + 8, 2);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
        BL(0x800D4E10u, hle_fn_80241BE0);
    }
}

/* 0x800D4E90: (by use) the body callback: to the model (slot 180) */
static void pm_body_cb_timing_a(GM_CTX) {
    I2_FN(0x800D4E90u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(6); BL(0x800D4EB4u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    gm_set_u32(sp + 8, R(3));
    R(4) = R(31); R(5) = sp + 8; R(3) = gm_u32(R(30) + CB_MDL); VCALL(0x800D4ED4u, R(3), 0, VT_PM_JOINT_CB);
}

/* 0x800D4EF0: (by use) turn the face joint to FACE_ANG */
static void pm_body_cb_timing_b(GM_CTX) {
    I2_FN(0x800D4EF0u);
    const gptr sp = gm_frame_sp;
    NV_R(29, R(5));
    NV_R(28, R(3));
    R(3) = R(6); BL(0x800D4F1Cu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = R(3) + R(0);
    }
    R(4) = STR_FACE_1; BL(0x800D4F3Cu, hle_strcmp);
    if (CMPS(R(3), 0) != 0) return;
    R(3) = gm_u32(R(28) + CB_MDL);
    NV_R(30, gm_u32(R(3) + PM_FACE_MODE));
    R(0) = R(30) - 1;
    if (CMPU(R(0), 1) > 0) return;
    ADDIC(4, 1, 104);
    if (CMPS(R(4), 0) != 0) {
        R(3) = gm_u32(R(29)); BL(0x800D4F68u, hle_PSMTXCopy);
    }
    R(3) = sp + 104; R(4) = sp + 44; BL(0x800D4F74u, hle_fn_8016F130);
    LFS(2, F_0_PM);
    R(3) = sp + 56;
    LFS(1, F_100);
    FMR(3, 2);
    BL(0x800D4F88u, PSMTXTrans_801C0BD0);
    R(3) = sp + 104; R(4) = sp + 56; R(5) = R(3); BL(0x800D4F98u, hle_PSMTXConcat);
    R(3) = sp + 104; R(4) = sp + 32; BL(0x800D4FA4u, hle_fn_8016F130);
    R(3) = sp + 44; R(4) = sp + 32; BL(0x800D4FB0u, hle_fn_80160EA0);
    R(3) = sp + 44; R(4) = sp + 32; BL(0x800D4FBCu, hle_targetAngleY__4cLibFRC7mVec3_cRC7mVec3_c);
    ADDIC(4, 1, 104);
    NV_R(31, R(3));
    if (CMPS(R(4), 0) != 0) {
        R(3) = gm_u32(R(29)); BL(0x800D4FD0u, hle_PSMTXCopy);
    }
    if (CMPS(R(30), 2) == 0) {
        R(5) = gm_u32(R(28) + CB_MDL);
        R(3) = sp + 104;
        R(4) = sp + 12;
        R(6) = (uint32_t)(int32_t)gm_s16(R(5) + PM_FACE_ANG_Y);
        R(7) = (uint32_t)(int32_t)gm_s16(R(5) + PM_FACE_ANG_X);
        R(5) = (uint32_t)(int32_t)gm_s16(R(5) + PM_FACE_ANG_Z);
        R(0) = R(31) - R(6);
        gm_set_u16(sp + 24, (uint16_t)R(7));
        gm_set_u16(sp + 26, (uint16_t)R(6));
        gm_set_u16(sp + 28, (uint16_t)R(5));
        gm_set_u16(sp + 12, (uint16_t)R(0));
        BL(0x800D5008u, hle_applyRotationY__4mMtxFPs);
    }
    R(7) = gm_u32(R(28) + CB_MDL);
    R(3) = sp + 104;
    R(4) = sp + 8;
    R(6) = (uint32_t)(int32_t)gm_s16(R(7) + PM_FACE_ANG_X);
    R(5) = (uint32_t)(int32_t)gm_s16(R(7) + PM_FACE_ANG_Y);
    R(0) = (uint32_t)(int32_t)gm_s16(R(7) + PM_FACE_ANG_Z);
    gm_set_u16(sp + 16, (uint16_t)R(6));
    gm_set_u16(sp + 18, (uint16_t)R(5));
    gm_set_u16(sp + 20, (uint16_t)R(0));
    gm_set_u16(sp + 8, (uint16_t)R(0));
    BL(0x800D5034u, hle_applyRotationZ__4mMtxFPs);
    R(4) = gm_u32(R(29)); R(3) = sp + 104; BL(0x800D5040u, hle_PSMTXCopy);
}

/* 0x800D5060: (by use) (empty) */
static void pm_head_cb_timing_a(GM_CTX) { }

/* 0x800D5070: (by use) turn and scale the mini's propeller */
static void pm_head_cb_timing_b(GM_CTX) {
    I2_FN(0x800D5070u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    if (CMPU(R(4), 1) != 0) return;
    ADDIC(4, 1, 24);
    if (CMPS(R(4), 0) != 0) {
        R(3) = gm_u32(R(5)); BL(0x800D50A4u, hle_PSMTXCopy);
    }
    R(3) = gm_u32(R(30) + CB_MDL); VCALL(0x800D50B8u, R(3), 0, VT_PM_PROPEL_ANGLE);
    gm_set_u16(sp + 8, (uint16_t)R(3));
    R(3) = sp + 24; R(4) = sp + 8; BL(0x800D50C8u, hle_applyRotationY__4mMtxFPs);
    R(4) = gm_u32(R(31)); R(3) = sp + 24; BL(0x800D50D4u, hle_PSMTXCopy);
    ADDIC(0, 1, 12);
    if (CMPS(R(0), 0) != 0) {
        R(3) = gm_u32(R(31) + 4);
        COPYF(0, sp + 12, R(3), 3);
    }
    R(3) = gm_u32(R(30) + CB_MDL);
    ADDIC(0, 1, 12);
    LFS(1, sp + 12);
    LFS(3, R(3) + PM_PROPEL_SCALE);
    LFS(2, sp + 16);
    FS(1, F(1) * F(3));
    LFS(0, sp + 20);
    FS(2, F(2) * F(3));
    FS(3, F(0) * F(3));
    STFS(sp + 12, 1);
    STFS(sp + 16, 2);
    STFS(sp + 20, 3);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31); BL(0x800D5134u, hle_fn_80250DF0);
    } else {
        LFS(1, F_1_PM);
        R(3) = R(31);
        FMR(2, 1);
        FMR(3, 1);
        BL(0x800D514Cu, hle_fn_80250DF0);
    }
}

/* 0x800D5170: (by use) the star's sparkles and trail */
static void pm_starEffect(GM_CTX) {
    I2_FN(0x800D5170u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + PM_FLAGS2);
    R(0) = R(0) & MF2_STAR_EFFECT;
    if (CMPS(R(0), 0) == 0) return;
    R(0) = gm_u8(R(3) + PM_MODE);
    LFS(31, F_1_PM);
    if (CMPS(R(0), 0) == 0) {
        LFS(31, F_0_8);
    } else if (CMPS(R(0), 3) == 0) {
        LFS(31, F_0_5_PM);
    }
    LFS(2, R(3) + PM_SCALE_Z);
    R(4) = sp + 32;
    LFS(1, R(3) + PM_SCALE_Y);
    LFS(0, R(3) + PM_SCALE);
    FS(2, F(2) * F(31));
    FS(1, F(1) * F(31));
    R(3) = R(3) + PM_DRAW_MTX;
    FS(0, F(0) * F(31));
    STFS(sp + 52, 2);
    STFS(sp + 44, 0);
    STFS(sp + 48, 1);
    BL(0x800D51F0u, hle_fn_8016F130);
    R(0) = gm_u32(R(31) + PM_SCENE);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u8(R(31) + PM_MODE);
        R(3) = 0;
        if (CMPS(R(0), 0) == 0 || CMPS(R(0), 3) == 0) {
            R(3) = 1;
        }
        R(0) = R(3) << 2;
        R(5) = STAR_EF_NAMES;
        R(3) = gm_u8(R(31) + PM_PLAYER_NO);
        R(4) = R(31) + PM_STAR_EF;
        R(5) = gm_u32(R(5) + R(0));
        R(7) = sp + 32;
        R(9) = R(31) + PM_SCALE;
        R(6) = 0;
        R(8) = 0;
        BL(0x800D5254u, hle_createPlayerEffect_change__3dEfFiPQ23mEf13levelEffect_cPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    } else if (CMPS(R(0), 1) == 0) {
        R(3) = R(31) + PM_STAR_EF;
        R(6) = sp + 32; R(4) = STR_STAR_2D; R(8) = sp + 44; R(5) = 0; R(7) = 0; VCALL(0x800D5284u, R(31), PM_STAR_EF, 160);
    } else if (CMPS(R(0), 2) == 0) {
        R(3) = gm_u8(R(31) + PM_PLAYER_NO);
        R(4) = R(31) + PM_STAR_EF;
        R(7) = sp + 32;
        R(5) = STR_STAR_2D;
        R(9) = sp + 44;
        R(6) = 0;
        R(8) = 0; BL(0x800D52ACu, hle_createPlayerEffect__3dEfFiPQ23mEf13levelEffect_cPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    }
    R(0) = gm_u32(R(31) + PM_SCENE);
    if (CMPS(R(0), 0) != 0) return;
    LFS(2, R(31) + PM_SCALE_Z);
    R(3) = R(31);
    LFS(1, R(31) + PM_SCALE_Y);
    R(4) = sp + 8;
    LFS(0, R(31) + PM_SCALE);
    FS(2, F(2) * F(31));
    FS(1, F(1) * F(31));
    R(5) = 8;
    FS(0, F(0) * F(31));
    STFS(sp + 28, 2);
    STFS(sp + 20, 0);
    STFS(sp + 24, 1);
    BL(0x800D52ECu, hle_getJointPos__12dPyMdlBase_cFP7mVec3_ci);
    R(3) = gm_u8(R(31) + PM_PLAYER_NO);
    R(4) = R(31) + PM_STAR_TAIL_EF;
    R(7) = sp + 8;
    R(5) = STR_STAR_TAIL;
    R(9) = sp + 20;
    R(6) = 0;
    R(8) = 0; BL(0x800D5310u, hle_createPlayerEffect__3dEfFiPQ23mEf13levelEffect_cPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* ================================================================== dPyMdlBase_c, the base of the players', Yoshis' and Toads' models */
/* 0x800D5330: dPyMdlBase_c::dPyMdlBase_c(type) */
static void mb_ctor(GM_CTX) {
    I2_FN(0x800D5330u);
    R(5) = VT_PY_MDL_BASE;
    NV_R(30, R(4));
    NV_R(29, R(3));
    gm_set_u32(R(3) + MB_VTABLE, R(5));
    R(3) = R(3) + MB_HEAP; BL(0x800D5364u, hle___ct__16dHeapAllocator_cFv);
    NV_R(31, 0);
    gm_set_u32(R(29) + MB_OWNER, R(31));
    R(3) = R(29) + MB_ANM;
    R(4) = MB_ANM_CTOR;
    gm_set_u32(R(29) + MB_LINK_MDL, R(31));
    R(5) = ANM_CHR_DTOR; R(6) = 56; R(7) = 2; BL(0x800D5390u, __construct_array_802DC9A0);
    gm_set_u32(R(29) + MB_156, R(31));
    R(3) = VT_BANM;
    gm_set_u32(R(29) + MB_ANM_BLEND, R(3));
    R(3) = R(29) + MB_164;
    gm_set_u32(R(29) + MB_160, R(31));
    BL(0x800D53ACu, hle___ct__12mAllocator_cFv);
    LFS(1, F_0_MB);
    LFS(0, F_1_MB);
    R(0) = (uint32_t)-1;
    R(3) = VT_ANM_CHR_BLEND;
    R(8) = 255;
    gm_set_u32(R(29) + MB_ANM_BLEND, R(3));
    R(3) = R(29) + MB_VECS;
    R(4) = MVEC_CTOR;
    R(5) = MVEC_DTOR;
    STFS(R(29) + MB_HAT_TOP, 1);
    R(6) = 12;
    R(7) = 6;
    FILLF(R(29) + MB_HAT_TOP_Y, 1, 5);
    FILLF(R(29) + MB_HEAD_OFS, 1, 3);
    FILLF(R(29) + MB_SCALE, 0, 3);
    gm_set_u8(R(29) + MB_PLAYER_NO, (uint8_t)R(31));
    gm_set_u8(R(29) + MB_TYPE, (uint8_t)R(30));
    gm_set_u8(R(29) + MB_MODE, (uint8_t)R(31));
    gm_set_u8(R(29) + MB_COLOR, (uint8_t)R(8));
    gm_set_u32(R(29) + MB_ANM_ID, R(0));
    gm_set_u32(R(29) + MB_BODY_ANM_ID, R(0));
    gm_set_u32(R(29) + MB_NEXT_ANM_ID, R(0));
    gm_set_u32(R(29) + MB_JUMP_RND, R(31));
    gm_set_u32(R(29) + MB_OLD_JUMP_RND, R(31));
    gm_set_u32(R(29) + MB_TEX_ANM, R(31));
    gm_set_u32(R(29) + MB_BLINK_TIMER, R(31));
    gm_set_u8(R(29) + MB_U8_376, (uint8_t)R(31));
    gm_set_u32(R(29) + MB_FLAGS2, R(31));
    gm_set_u32(R(29) + MB_SCENE, R(31));
    STFS(R(29) + MB_Y_OFS, 1);
    STFS(R(29) + MB_Y_OFS_TO, 1);
    gm_set_u32(R(29) + MB_Y_OFS_TIMER, R(31));
    BL(0x800D545Cu, __construct_array_802DC9A0);
    gm_set_u16(R(29) + MB_FACE_ANG_X, (uint16_t)R(31));
    R(3) = R(29);
    gm_set_u16(R(29) + MB_FACE_ANG_Y, (uint16_t)R(31));
    gm_set_u16(R(29) + MB_FACE_ANG_Z, (uint16_t)R(31));
    gm_set_u32(R(29) + MB_FACE_MODE, R(31));
    gm_set_u32(R(29) + MB_CALC_STEP, R(31));
    gm_set_u32(R(29) + MB_FLAGS, R(31));
    gm_set_u32(R(29) + MB_BODY_FLAGS, R(31));
}

/* 0x800D54A0: m3d::anmChr_c::anmChr_c */
static void mb_anm_ctor(GM_CTX) {
    I2_FN(0x800D54A0u);
    NV_R(31, R(3));
    BL(0x800D54B8u, hle___ct__Q23m3d6fanm_cFv);
    R(3) = R(31);
    R(4) = VT_ANM_CHR;
    gm_set_u32(R(31), R(4));
}

/* 0x800D54E0: dPyMdlBase_c::~dPyMdlBase_c (deleting) */
static void mb_dtor(GM_CTX) {
    I2_FN(0x800D54E0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(5) = 12; R(4) = MVEC_DTOR; R(6) = 6; R(3) = R(3) + MB_VECS; BL(0x800D551Cu, __destroy_arr_802DCA98);
        ADDIC(3, 30, 152);
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0; BL(0x800D552Cu, hle___dt__Q23m3d6banm_cFv);
        }
        R(3) = R(30) + MB_ANM; R(4) = ANM_CHR_DTOR; R(5) = 56; R(6) = 2; BL(0x800D5544u, __destroy_arr_802DCA98);
        R(3) = R(30) + MB_HEAP; R(4) = (uint32_t)-1; BL(0x800D5550u, hle___dt__16dHeapAllocator_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30); BL(0x800D5560u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x800D5580: dPyMdlBase_c: create(player, mode, scene): the heap, the model, the mode */
static void mb_create(GM_CTX) {
    I2_FN(0x800D5580u);
    R(7) = 32;
    NV_R(31, R(5));
    R(5) = 0x10000u;
    NV_R(30, R(3));
    gm_set_u32(R(3) + MB_SCENE, R(6));
    R(6) = HA(GAME_HEAPS);
    gm_set_u8(R(3) + MB_PLAYER_NO, (uint8_t)R(4));
    R(4) = R(5) - 16384;
    R(3) = R(3) + MB_HEAP;
    R(5) = gm_u32(GAME_HEAPS); R(6) = 0; BL(0x800D55C4u, hle_createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl);
    R(3) = R(30); VCALL(0x800D55D8u, R(30), 0, VT_MB_CREATE_MODEL);
    R(3) = R(30) + MB_HEAP; BL(0x800D55E0u, hle_adjustFrmHeap__16dHeapAllocator_cFv);
    R(3) = R(30); R(4) = R(31); VCALL(0x800D55F8u, R(30), 0, VT_MB_SET_PLAYER_MODE);
    R(3) = R(30); VCALL(0x800D560Cu, R(30), 0, VT_MB_INITIALIZE);
    R(3) = 0;
}

/* 0x800D5630: dPyMdlBase_c::createModel (empty) */
static void mb_createModel(GM_CTX) { }

/* 0x800D5640: dPyMdlBase_c::setPlayerMode */
static void mb_setPlayerMode(GM_CTX) {
    gm_set_u8(R(3) + MB_MODE, (uint8_t)R(4));
}

/* 0x800D5650: dPyMdlBase_c::initialize (empty) */
static void mb_initialize(GM_CTX) { }

/* 0x800D5660: dPyMdlBase_c::play (empty) */
static void mb_play(GM_CTX) { }

/* 0x800D5670: dPyMdlBase_c::_calc (empty) */
static void mb_calc_empty(GM_CTX) { }

/* 0x800D5680: dPyMdlBase_c: calc(matrix) */
static void mb_calc_mtx(GM_CTX) {
    COPYF(0, R(3) + MB_DRAW_MTX, R(4), 12);
    VTAIL(R(3), 0, VT_MB_CALC);
}

/* 0x800D56F0: dPyMdlBase_c: calc(position, angle, scale) */
static void mb_calc_pos(GM_CTX) {
    I2_FN(0x800D56F0u);
    NV_R(31, R(3));
    BL(0x800D5708u, hle_fn_800D57F0);
    R(3) = R(31); VCALL(0x800D571Cu, R(31), 0, VT_MB_CALC);
}

/* 0x800D5730: dPyMdlBase_c::getJointMtx(matrix, joint) */
static void mb_getJointMtx(GM_CTX) {
    I2_FN(0x800D5730u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    VCALL(0x800D575Cu, R(3), 0, VT_MB_BODY_MDL);
    R(4) = R(31); R(5) = R(30); BL(0x800D5768u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
}

/* 0x800D5780: dPyMdlBase_c::getBodyMdl: none */
static void mb_getBodyMdl(GM_CTX) {
    R(3) = 0;
}

/* 0x800D5790: dPyMdlBase_c::getJointPos(position, joint) */
static void mb_getJointPos(GM_CTX) {
    I2_FN(0x800D5790u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    R(4) = sp + 24; VCALL(0x800D57B8u, R(3), 0, VT_MB_JOINT_MTX);
    LFS(0, sp + 36);
    LFS(1, sp + 52);
    LFS(2, sp + 68);
    STFS(R(31) + 8, 2);
    STFS(R(31), 0);
    STFS(R(31) + 4, 1);
    STFS(sp + 8, 0);
    STFS(sp + 12, 1);
    STFS(sp + 16, 2);
}

/* 0x800D57F0: (by use) the matrix: turned around the body's middle (by the animation), the height, the scale */
static void mb_calcMtx(GM_CTX) {
    I2_FN(0x800D57F0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, R(6));
    NV_R(29, R(5));
    NV_R(28, R(4));
    R(0) = gm_u32(R(3) + MB_SCENE);
    if (CMPS(R(0), 0) != 0) {
        COPYF(0, R(3) + MB_SCALE, R(6), 3);
    }
    R(4) = gm_u32(R(3) + MB_ANM_ID);
    LFS(0, F_8_MB);
    LFS(1, R(6) + 4);
    R(0) = R(4) - ANM_TREE_START;
    LFS(31, F_0_MB);
    FS(30, F(0) * F(1));
    /* the point it turns around: the feet on a pole or a rope, in front of a net, the middle */
    if (CMPU(R(0), 3) <= 0) {
        LFS(30, F_0_MB);
    } else if (R(0) = R(4) - ANM_NET_WAIT, CMPU(R(0), 3) <= 0) {
        R(0) = gm_u8(R(3) + MB_MODE);
        CMPS(R(0), 0);
        LFS(31, F_M1_MB);
    } else if (CMPS(R(4), ANM_ROPE_SWING) == 0) {
        LFS(30, F_0_MB);
    } else if (CMPS(R(4), ANM_SHOOT) == 0) {
        LFS(0, F_5_MB);
        FS(30, F(0) * F(1));
    }
    LFS(1, F_8_MB);
    R(3) = sp + 320;
    LFS(0, R(6) + 4);
    R(4) = sp + 16;
    R(0) = gm_u16(R(5) + 2);
    FS(29, F(1) * F(0));
    gm_set_u16(sp + 16, (uint16_t)R(0));
    BL(0x800D58D8u, hle_rotationY__4mMtxFPs);
    FMR(2, 30);
    LFS(1, F_0_MB);
    FMR(3, 31);
    R(3) = sp + 224; BL(0x800D58ECu, PSMTXTrans_801C0BD0);
    R(3) = sp + 320; R(4) = sp + 224; R(5) = R(3); BL(0x800D58FCu, hle_PSMTXConcat);
    R(0) = (uint32_t)(int32_t)gm_s16(R(29));
    R(3) = sp + 320;
    R(4) = sp + 12;
    R(0) = 0u - R(0);
    gm_set_u16(sp + 12, (uint16_t)R(0));
    BL(0x800D5914u, hle_applyRotationX__4mMtxFPs);
    LFS(1, F_0_MB);
    FNEG(2, 30);
    R(3) = sp + 176;
    FMR(3, 1);
    BL(0x800D5928u, PSMTXTrans_801C0BD0);
    R(3) = sp + 320; R(4) = sp + 176; R(5) = R(3); BL(0x800D5938u, hle_PSMTXConcat);
    LFS(1, F_0_MB);
    FMR(2, 29);
    R(3) = sp + 128;
    FMR(3, 1);
    BL(0x800D594Cu, PSMTXTrans_801C0BD0);
    R(3) = sp + 320; R(4) = sp + 128; R(5) = R(3); BL(0x800D595Cu, hle_PSMTXConcat);
    R(0) = gm_u16(R(29) + 4);
    R(3) = sp + 320;
    gm_set_u16(sp + 8, (uint16_t)R(0));
    R(4) = sp + 8; BL(0x800D5970u, hle_applyRotationZ__4mMtxFPs);
    LFS(1, F_0_MB);
    FNEG(2, 29);
    R(3) = sp + 80;
    FMR(3, 1);
    BL(0x800D5984u, PSMTXTrans_801C0BD0);
    R(3) = sp + 320; R(4) = sp + 80; R(5) = R(3); BL(0x800D5994u, hle_PSMTXConcat);
    LFS(1, R(30));
    R(3) = sp + 32;
    LFS(2, R(30) + 4);
    LFS(3, R(30) + 8);
    BL(0x800D59A8u, PSMTXScale_801C0C60);
    R(3) = sp + 320; R(4) = sp + 32; R(5) = R(3); BL(0x800D59B8u, hle_PSMTXConcat);
    COPYF(0, R(31) + MB_MTX, sp + 320, 12);
    LFS(0, R(28) + 8);
    LFS(1, R(28) + 4);
    LFS(2, R(28));
    STFS(sp + 20, 2);
    STFS(sp + 24, 1);
    STFS(sp + 28, 0);
    R(3) = gm_u32(R(31) + MB_ANM_ID);
    R(0) = R(3) - 130;
    if (CMPU(R(0), 1) <= 0) {
        LFS(0, F_4_MB);
        FS(0, F(1) + F(0));
        STFS(sp + 24, 0);
    } else if (CMPS(R(3), 133) != 0) {
        LFS(0, F_0_2_MB);
        FS(0, F(1) - F(0));
        STFS(sp + 24, 0);
    } else {
        LFS(0, F_1_MB);
        FS(0, F(1) + F(0));
        STFS(sp + 24, 0);
    }
    LFS(1, sp + 24);
    LFS(0, R(31) + MB_Y_OFS);
    FS(0, F(1) + F(0));
    STFS(sp + 24, 0);
    R(0) = gm_u32(R(31) + MB_FLAGS2);
    R(0) = R(0) & MF2_HIO_Y;
    if (CMPS(R(0), 0) != 0) {
        R(3) = PY_MDL_HIO;
        LFS(1, R(3) + MH_Y_OFS);
        FS(0, F(0) + F(1));
        STFS(sp + 24, 0);
    }
    R(0) = gm_u32(R(31) + MB_SCENE);
    if (CMPS(R(0), 0) == 0) {
        R(3) = sp + 20; R(4) = 0; R(5) = 1; BL(0x800D5AC0u, hle_fn_80064AF0);
    }
    LFS(1, sp + 20);
    R(3) = sp + 272;
    LFS(2, sp + 24);
    LFS(3, sp + 28);
    BL(0x800D5AD4u, PSMTXTrans_801C0BD0);
    R(3) = sp + 272; R(4) = sp + 320; R(5) = R(3); BL(0x800D5AE4u, hle_PSMTXConcat);
    COPYF(0, R(31) + MB_DRAW_MTX, sp + 272, 12);
}

/* 0x800D5B80: dPyMdlBase_c::draw (empty) */
static void mb_draw(GM_CTX) { }

/* 0x800D5B90: (by use) a model's light by the scene */
static void mb_setSoftLight(GM_CTX) {
    R(0) = gm_u32(R(3) + MB_SCENE);
    if (CMPU(R(0), 1) <= 0) {
        R(3) = R(4);
        R(4) = 0;
        hle_SetSoftLight_Player__8dGameComFRQ23m3d6bmdl_ci(ctx, base);
    } else if (CMPS(R(0), 2) == 0) {
        R(3) = R(4);
        R(4) = 1;
        hle_SetSoftLight_Player__8dGameComFRQ23m3d6bmdl_ci(ctx, base);
    }
}

/* 0x800D5BD0: dPyMdlBase_c::setColorType (empty) */
static void mb_setColorType(GM_CTX) { }

/* 0x800D5BE0: (by use) the upper body has an animation of its own */
static void mb_isBodyAnm(GM_CTX) {
    R(4) = gm_u32(R(3) + MB_BODY_ANM_ID);
    if (CMPS(R(4), -1) == 0 || (R(0) = gm_u32(R(3) + MB_ANM_ID), CMPS(R(4), R(0)) == 0)) {
        R(3) = 0;
    } else {
        R(3) = 1;
    }
}

/* 0x800D5C10: dPyMdlBase_c::setFrame */
static void mb_setFrame(GM_CTX) {
    I2_FN(0x800D5C10u);
    FMR(31, 1);
    NV_R(31, R(3));
    R(3) = R(3) + MB_ANM; BL(0x800D5C34u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(3) = R(31); BL(0x800D5C3Cu, hle_fn_800D5BE0);
    if (CMPS(R(3), 0) == 0) {
        FMR(1, 31);
        R(3) = R(31); VCALL(0x800D5C5Cu, R(31), 0, VT_MB_SET_BODY_FRAME);
    }
}

/* 0x800D5C80: dPyMdlBase_c::setBodyFrame */
static void mb_setBodyFrame(GM_CTX) {
    R(3) = R(3) + MB_ANM_BODY; hle_setCurrentFrame__Q23m3d6fanm_cFf(ctx, base);
}

/* 0x800D5C90: dPyMdlBase_c::setRate */
static void mb_setRate(GM_CTX) {
    I2_FN(0x800D5C90u);
    FMR(31, 1);
    NV_R(31, R(3));
    R(3) = R(3) + MB_ANM; BL(0x800D5CB4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(31); BL(0x800D5CBCu, hle_fn_800D5BE0);
    if (CMPS(R(3), 0) == 0) {
        FMR(1, 31);
        R(3) = R(31); VCALL(0x800D5CDCu, R(31), 0, VT_MB_SET_BODY_RATE);
    }
}

/* 0x800D5D00: dPyMdlBase_c::setBodyRate */
static void mb_setBodyRate(GM_CTX) {
    R(3) = R(3) + MB_ANM_BODY; hle_setUpdateRate__Q23m3d6banm_cFf(ctx, base);
}

/* 0x800D5D10: dPyMdlBase_c::setJumpAnmRand(type): 1 in 3, or 6 : 3 : 1 */
static void mb_setJumpAnmRand(GM_CTX) {
    I2_FN(0x800D5D10u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    if (CMPS(R(4), 0) == 0) {
        R(3) = 3; BL(0x800D5D40u, hle_rndInt__8dGameComFUl);
        gm_set_u32(R(31) + MB_JUMP_RND, R(3));
    } else if (CMPS(R(4), 1) == 0) {
        R(3) = 10; BL(0x800D5D50u, hle_rndInt__8dGameComFUl);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 12, R(3));
        FU(2) = ld64(base, D_UINT_BIAS_MB);
        gm_set_u32(sp + 8, R(0));
        LFS(0, F_6_MB);
        FU(1) = ld64(base, sp + 8);
        FS(1, F(1) - F(2));
        if (FLT(F(1), F(0))) {
            R(0) = 0;
            gm_set_u32(R(31) + MB_JUMP_RND, R(0));
        } else {
            LFS(0, F_9);
            if (!FLT(F(1), F(0))) {
                R(0) = 2;
                gm_set_u32(R(31) + MB_JUMP_RND, R(0));
            } else {
                R(0) = 1;
                gm_set_u32(R(31) + MB_JUMP_RND, R(0));
            }
        }
    }
    R(0) = gm_u32(R(31) + MB_JUMP_RND);
    if (CMPU(R(0), 2) > 0) {
        R(0) = 0;
        gm_set_u32(R(31) + MB_JUMP_RND, R(0));
    }
}

/* 0x800D5DD0: dPyMdlBase_c::setAnm(id, rate, blend, frame) (StartAnimOrig): the animation from PlayerAnimStates - the frame kept, the upper body's, the mode's */
static void mb_setAnm(GM_CTX) {
    I2_FN(0x800D5DD0u);
    gptr sp = gm_frame_sp;
    FU(30) = FU(3);
    FU(29) = FU(2);
    FU(28) = FU(1);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = gm_u8(R(3) + MB_MODE);
    if (CMPU(R(0), 0x3u) == 0) {
        if (CMPS(R(4), 6) == 0) {
            R(12) = gm_u32(R(3));
            R(5) = PY_MDL_HIO;
            R(4) = 13;
            R(12) = gm_u32(R(12) + VT_MB_SET_ANM);
            LFS(1, R(5) + 200);
            ctx->ctr = R(12);
            { ctx->lr = 0x800D5E54u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    NV_R(28, gm_u32(R(3) + MB_ANM_ID));
    R(0) = (uint32_t)((int32_t)R(4) * 36);
    R(6) = -1;
    cr_cmp_s(ctx, 0, (int32_t)R(28), (int32_t)R(4));
    gm_set_u32(R(3) + MB_NEXT_ANM_ID, R(6));
    R(5) = PLAYER_ANIM_STATES;
    gm_set_u32(R(3) + MB_ANM_ID, R(4));
    NV_R(31, R(5) + R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + AS_FLAGS);
        gm_set_u32(R(3) + MB_BODY_FLAGS, R(0));
        gm_set_u32(R(3) + MB_FLAGS, R(0));
        R(3) = R(29);
        R(12) = gm_u32(R(29));
        R(12) = gm_u32(R(12) + VT_MB_ANM_RES);
        ctx->ctr = R(12);
        { ctx->lr = 0x800D5EE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = gm_u32(R(31));
        BL(0x800D5EF0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(29);
        R(5) = sp + 8;
        R(6) = 0;
        R(12) = gm_u32(R(29));
        R(4) = gm_u32(R(29) + MB_ANM_ID);
        R(12) = gm_u32(R(12) + VT_MB_PERSONAL_ANM);
        ctx->ctr = R(12);
        { ctx->lr = 0x800D5F14u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(31, F_0_MB);
        cr_fcmp(ctx, 0, F(30), F(31));
        if (CR_BIT(ctx, 2)) {
            cr_fcmp(ctx, 0, F(28), F(31));
            if (CR_BIT(ctx, 0)) {
                R(3) = gm_u32(sp + 8);
                R(0) = 0x43300000u;
                gm_set_u32(sp + 16, R(0));
                R(0) = gm_u16(R(3) + 32);
                { uint32_t ea_ = D_INT_BIAS_MB; FU(2) = ld64(base, ea_); }
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 20, R(0));
                LFS(0, F_1_MB);
                { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
                FS(1, F(1) - F(2));
                FS(31, F(1) - F(0));
            }
            R(0) = gm_u32(R(29) + MB_FLAGS);
            R(0) = R(0) & 0x40u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = (uint32_t)((int32_t)R(28) * 36);
                R(3) = PLAYER_ANIM_STATES;
                R(3) = R(3) + R(0);
                R(0) = gm_u32(R(3) + 32);
                R(0) = R(0) & 0x40u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(29) + 40;
                    BL(0x800D5F8Cu, hle_getCurrentFrame__Q23m3d6banm_cFv);
                    FU(31) = FU(1);
                }
            }
        } else {
            FU(31) = FU(30);
        }
        R(3) = gm_u32(sp + 8);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 16, R(0));
        R(3) = gm_u16(R(3) + 32);
        { uint32_t ea_ = D_INT_BIAS_MB; FU(2) = ld64(base, ea_); }
        R(3) = R(3) ^ 0x80000000u;
        gm_set_u32(sp + 20, R(3));
        { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(2));
        cr_fcmp(ctx, 0, F(31), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            gm_set_u32(sp + 28, R(3));
            LFS(0, F_1_MB);
            gm_set_u32(sp + 24, R(0));
            { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
            FS(1, F(1) - F(2));
            FS(31, F(1) - F(0));
        }
        R(3) = gm_u32(R(29) + MB_FLAGS2);
        R(0) = R(3) & 0x6u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(3) & 0x4u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                FU(1) = FU(28);
                R(3) = R(29);
                FU(2) = FU(29);
                R(4) = R(30);
                FU(3) = FU(31);
                BL(0x800D6004u, hle_fn_800D69B0);
            }
            R(0) = gm_u32(R(29) + MB_BODY_FLAGS);
            R(0) = R(0) & 0x2u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(29));
                FU(1) = FU(28);
                FU(2) = FU(31);
                R(3) = R(29);
                R(12) = gm_u32(R(12) + VT_MB_SET_FOOT_ANM);
                FU(3) = FU(29);
                R(4) = sp + 8;
                R(5) = gm_u32(R(31) + AS_PLAY_MODE);
                ctx->ctr = R(12);
                { ctx->lr = 0x800D6038u; ppc_call_indirect(ctx, base, ctx->ctr); }
                FU(1) = FU(29);
                R(3) = R(29);
                BL(0x800D6044u, hle_fn_800D6460);
                return;
            }
        }
        R(3) = gm_u32(R(29) + MB_FLAGS2);
        R(0) = R(3) & 0x8u;
        CR0(ctx, R(0));
        if (R(0) == 0) {
            R(0) = R(3) & 0x10u;
            CR0(ctx, R(0));
        }
        if (R(0) != 0) {
            R(0) = gm_u32(R(29) + MB_BODY_ANM_ID);
            if (CMPS(R(0), -1) != 0) {
                R(0) = gm_u32(R(29) + MB_BODY_FLAGS);
                R(0) = R(0) & 0x20u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(29));
                    FU(1) = FU(28);
                    FU(2) = FU(31);
                    R(3) = R(29);
                    R(12) = gm_u32(R(12) + VT_MB_SET_FOOT_ANM);
                    R(4) = sp + 8;
                    R(5) = gm_u32(R(31) + AS_PLAY_MODE);
                    LFS(3, F_0_MB);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x800D609Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    NV_R(30, R(29) + MB_ANM_BODY);
                    R(3) = R(30);
                    BL(0x800D60A8u, hle_getCurrentFrame__Q23m3d6banm_cFv);
                    FU(31) = FU(1);
                    R(3) = R(30);
                    BL(0x800D60B4u, hle_getUpdateRate__Q23m3d6banm_cFv);
                    R(12) = gm_u32(R(29));
                    FU(2) = FU(31);
                    R(3) = R(29);
                    R(4) = gm_u32(R(29) + MB_BODY_ANM_ID);
                    R(12) = gm_u32(R(12) + VT_MB_SET_BODY_ANM);
                    LFS(3, F_0_MB);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x800D60D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    return;
                }
            }
        }
        R(0) = gm_u32(R(29) + MB_BODY_FLAGS);
        R(0) = R(0) & 0x1000u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(29));
            FU(1) = FU(28);
            FU(2) = FU(31);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + VT_MB_SET_FOOT_ANM);
            FU(3) = FU(29);
            R(4) = sp + 8;
            R(5) = gm_u32(R(31) + AS_PLAY_MODE);
            ctx->ctr = R(12);
            { ctx->lr = 0x800D6144u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = -1;
            gm_set_u32(R(29) + MB_BODY_ANM_ID, R(0));
            FU(1) = FU(28);
            R(3) = R(29);
            R(12) = gm_u32(R(29));
            FU(2) = FU(31);
            FU(3) = FU(29);
            R(4) = sp + 8;
            R(12) = gm_u32(R(12) + VT_MB_SET_BODY_ANM_RES);
            R(5) = gm_u32(R(31) + AS_PLAY_MODE);
            ctx->ctr = R(12);
            { ctx->lr = 0x800D6174u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(29));
            R(3) = R(29);
            R(12) = gm_u32(R(12) + VT_MB_ANM_BIND);
            ctx->ctr = R(12);
            { ctx->lr = 0x800D6188u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(29));
            R(3) = R(29);
            R(4) = gm_u32(R(31) + AS_TEX);
            R(12) = gm_u32(R(12) + VT_MB_TEX_ANM);
            ctx->ctr = R(12);
            { ctx->lr = 0x800D61A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        } else {
            R(12) = gm_u32(R(29));
            FU(1) = FU(28);
            FU(2) = FU(31);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + VT_MB_SET_FOOT_ANM);
            FU(3) = FU(29);
            R(4) = sp + 8;
            R(5) = gm_u32(R(31) + AS_PLAY_MODE);
            ctx->ctr = R(12);
            { ctx->lr = 0x800D610Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            FU(1) = FU(29);
            R(3) = R(29);
            BL(0x800D6118u, hle_fn_800D6550);
            return;
        }
    } else {
        R(0) = gm_u32(R(31) + AS_PLAY_MODE);
        FU(1) = FU(28);
        gm_set_u8(R(3) + MB_ANM_PLAY_MODE, R(0));
        R(3) = R(29);
        R(12) = gm_u32(R(29));
        R(12) = gm_u32(R(12) + VT_MB_SET_RATE);
        ctx->ctr = R(12);
        { ctx->lr = 0x800D5EA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(0, F_0_MB);
        cr_fcmp(ctx, 0, F(0), F(30));
        if (CR_BIT(ctx, 2)) {
            return;
        } else {
            R(12) = gm_u32(R(29));
            FU(1) = FU(30);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + VT_MB_SET_FRAME);
            ctx->ctr = R(12);
            { ctx->lr = 0x800D5EC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
}

/* 0x800D61E0: dPyMdlBase_c::getAnmResFile: none */
static void mb_getAnmResFile(GM_CTX) {
    R(3) = 0;
}

/* 0x800D61F0: dPyMdlBase_c::copyAnm (empty) */
static void mb_copyAnm(GM_CTX) { }

/* 0x800D6200: dPyMdlBase_c::setBodyAnm(id, rate, blend, frame) */
static void mb_setBodyAnm(GM_CTX) {
    I2_FN(0x800D6200u);
    const gptr sp = gm_frame_sp;
    R(0) = (uint32_t)((int32_t)R(4) * 36);
    R(5) = PLAYER_ANIM_STATES;
    FMR(31, 3);
    FMR(30, 2);
    FMR(29, 1);
    NV_R(31, R(5) + R(0));
    R(0) = gm_u32(R(31) + AS_FLAGS);
    NV_R(30, R(3));
    gm_set_u32(R(3) + MB_BODY_ANM_ID, R(4));
    gm_set_u32(R(3) + MB_BODY_FLAGS, R(0));
    VCALL(0x800D625Cu, R(3), 0, VT_MB_ANM_RES);
    R(4) = gm_u32(R(31) + AS_BODY); BL(0x800D6264u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30);
    R(5) = sp + 8; R(6) = 1; R(4) = gm_u32(R(30) + MB_BODY_ANM_ID); VCALL(0x800D6288u, R(30), 0, VT_MB_PERSONAL_ANM);
    FMR(1, 29);
    FMR(2, 30);
    R(3) = R(30);
    FMR(3, 31);
    R(4) = sp + 8; R(5) = gm_u32(R(31) + AS_PLAY_MODE); VCALL(0x800D62B0u, R(30), 0, VT_MB_SET_BODY_ANM_RES);
    R(3) = R(30); VCALL(0x800D62C4u, R(30), 0, VT_MB_ANM_BIND);
}

/* 0x800D62F0: dPyMdlBase_c::releaseBodyAnm(blend): the upper body back to the whole's */
static void mb_releaseBodyAnm(GM_CTX) {
    I2_FN(0x800D62F0u);
    const gptr sp = gm_frame_sp;
    R(5) = (uint32_t)-1;
    R(4) = PLAYER_ANIM_STATES;
    FMR(30, 1);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + MB_ANM_ID);
    gm_set_u32(R(3) + MB_BODY_ANM_ID, R(5));
    R(0) = (uint32_t)((int32_t)R(0) * 36);
    NV_R(31, R(4) + R(0));
    R(0) = gm_u32(R(31) + AS_FLAGS);
    gm_set_u32(R(3) + MB_BODY_FLAGS, R(0));
    VCALL(0x800D6350u, R(3), 0, VT_MB_ANM_RES);
    R(4) = gm_u32(R(31) + AS_BODY); BL(0x800D6358u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30); R(5) = sp + 8; R(6) = 1; R(4) = gm_u32(R(30) + MB_ANM_ID); VCALL(0x800D637Cu, R(30), 0, VT_MB_PERSONAL_ANM);
    R(0) = gm_u32(R(30) + MB_FLAGS2);
    R(0) = R(0) & MF2_CARRY_ANY;
    if (CMPS(R(0), 0) != 0 && (R(0) = gm_u32(R(30) + MB_BODY_FLAGS), R(0) = R(0) & AF_NO_BODY, CMPS(R(0), 0) == 0)) {
        FMR(1, 30);
        R(3) = R(30); BL(0x800D63A0u, hle_fn_800D6460);
        return;
    }
    R(0) = gm_u32(R(30) + MB_BODY_FLAGS);
    R(0) = R(0) & AF_SLOPE_WAIT;
    if (CMPS(R(0), 0) != 0) {
        FMR(1, 30);
        R(3) = R(30); BL(0x800D63BCu, hle_fn_800D6550);
        return;
    }
    R(3) = R(30) + MB_ANM; BL(0x800D63C8u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    R(3) = gm_u32(sp + 8);
    R(0) = 0x43300000u;
    gm_set_u32(sp + 16, R(0));
    FMR(31, 1);
    R(0) = gm_u16(R(3) + 32);
    FU(2) = ld64(base, D_INT_BIAS_MB);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(0));
    FU(0) = ld64(base, sp + 16);
    FS(2, F(0) - F(2));
    if (FGE(F(1), F(2))) {
        LFS(0, F_1_MB);
        FS(31, F(2) - F(0));
    }
    R(3) = R(30) + MB_ANM; BL(0x800D640Cu, hle_getUpdateRate__Q23m3d6banm_cFv);
    FMR(2, 31);
    FMR(3, 30);
    R(3) = R(30); R(4) = sp + 8; R(5) = gm_u8(R(30) + MB_ANM_PLAY_MODE); VCALL(0x800D6430u, R(30), 0, VT_MB_SET_BODY_ANM_RES);
}

/* 0x800D6460: (by use) ... to the carrying arms */
static void mb_carryBodyAnm(GM_CTX) {
    I2_FN(0x800D6460u);
    FMR(31, 1);
    NV_R(31, 0);
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + MB_FLAGS2);
    R(0) = R(0) & MF2_CARRY_LIGHT;
    if (CMPS(R(0), 0) != 0) {
        NV_R(31, 1);
    }
    R(4) = gm_u32(R(3) + MB_FLAGS);
    R(0) = R(4) & AF_CARRY_ANY;
    if (CMPS(R(0), 0) == 0) {
        FMR(3, 31);
        R(0) = R(31) << 2;
        R(4) = CARRY_ANMS;
        R(3) = R(29);
        LFS(1, F_1_2);
        R(4) = gm_u32(R(4) + R(0));
        LFS(2, F_0_MB);
        VCALL(0x800D6528u, R(29), 0, VT_MB_SET_BODY_ANM);
    } else {
        R(0) = R(4) & AF_CARRY_R;
        NV_R(30, 0);
        if (CMPS(R(0), 0) != 0) {
            NV_R(30, 1);
        }
        R(3) = R(3) + MB_ANM; BL(0x800D64C0u, hle_getCurrentFrame__Q23m3d6banm_cFv);
        FMR(2, 1);
        R(0) = R(30) << 3;
        R(5) = CARRY_WAIT_ANMS;
        FMR(3, 31);
        R(4) = R(31) << 2;
        R(0) = R(5) + R(0);
        R(3) = R(29);
        LFS(1, F_1_2);
        R(4) = gm_u32(R(4) + R(0)); VCALL(0x800D64F8u, R(29), 0, VT_MB_SET_BODY_ANM);
    }
}

/* 0x800D6550: (by use) ... to the arms of the wait on a slope */
static void mb_slopeBodyAnm(GM_CTX) {
    R(4) = gm_u32(R(3) + MB_ANM_ID);
    R(5) = PY_MDL_HIO;
    R(0) = R(4) - 151;
    FMR(3, 1);
    R(0) = cntlzw(R(0));
    R(4) = R(0) >> 5;
    LFS(2, F_0_MB);
    R(4) = R(4) + 152;
    R(0) = R(4) & 0xFFu;
    R(0) = (uint32_t)((int32_t)R(0) * 12);
    R(5) = R(5) + R(0);
    LFS(1, R(5) + MH_ANM_RATE);
    VTAIL(R(3), 0, VT_MB_SET_BODY_ANM);
}

/* 0x800D65A0: dPyMdlBase_c::_setFootAnm (empty) */
static void mb_setFootAnm(GM_CTX) { }

/* 0x800D65B0: dPyMdlBase_c::_setBodyAnm (empty) */
static void mb_setBodyAnmRes(GM_CTX) { }

/* 0x800D65C0: dPyMdlBase_c::setAnmBind (empty) */
static void mb_setAnmBind(GM_CTX) { }

/* 0x800D65D0: dPyMdlBase_c::setPersonalRideAnm: no */
static void mb_setPersonalRideAnm(GM_CTX) {
    R(3) = 0;
}

/* 0x800D65E0: (by use) an animation that replaces both, without the body's (Yoshi) */
static void mb_setRideAnm(GM_CTX) {
    I2_FN(0x800D65E0u);
    const gptr sp = gm_frame_sp;
    R(5) = (uint32_t)-1;
    R(0) = (uint32_t)((int32_t)R(4) * 36);
    FMR(30, 3);
    FMR(29, 2);
    FMR(28, 1);
    NV_R(31, PLAYER_ANIM_STATES);
    NV_R(30, R(31) + R(0));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(6) = gm_u32(R(3) + MB_NEXT_ANM_ID);
    gm_set_u32(R(3) + MB_ANM_ID, R(5));
    gm_set_u32(R(3) + MB_NEXT_ANM_ID, R(4));
    if (CMPS(R(6), R(4)) == 0) {
        R(0) = gm_u32(R(30) + AS_PLAY_MODE);
        gm_set_u8(R(3) + MB_ANM_PLAY_MODE, (uint8_t)R(0));
        VCALL(0x800D6670u, R(3), 0, VT_MB_SET_RATE);
        LFS(0, F_0_MB);
        if (!FEQ(F(30), F(0))) {
            FMR(1, 30);
            R(3) = R(28); VCALL(0x800D6694u, R(28), 0, VT_MB_SET_FRAME);
        }
    } else {
        R(0) = 0;
        gm_set_u32(R(3) + MB_BODY_FLAGS, R(0));
        gm_set_u32(R(3) + MB_FLAGS, R(0));
        VCALL(0x800D66B4u, R(3), 0, VT_MB_ANM_RES);
        R(4) = gm_u32(R(31) + AS_FACE); BL(0x800D66BCu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        NV_R(31, gm_u32(R(30) + AS_FACE));
        gm_set_u32(sp + 8, R(3));
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(28); VCALL(0x800D66E0u, R(28), 0, VT_MB_ANM_RES);
            R(4) = R(31); BL(0x800D66E8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 8, R(3));
            R(3) = R(28); R(4) = R(29); R(5) = sp + 8; VCALL(0x800D6708u, R(28), 0, VT_MB_PERSONAL_RIDE_ANM);
        }
        LFS(31, F_0_MB);
        if (FEQ(F(30), F(31))) {
            if (FLT(F(28), F(31))) {
                R(3) = gm_u32(sp + 8);
                R(0) = 0x43300000u;
                gm_set_u32(sp + 16, R(0));
                R(0) = gm_u16(R(3) + 32);
                FU(2) = ld64(base, D_INT_BIAS_MB);
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 20, R(0));
                LFS(0, F_1_MB);
                FU(1) = ld64(base, sp + 16);
                FS(1, F(1) - F(2));
                FS(31, F(1) - F(0));
            }
        } else {
            R(3) = gm_u32(sp + 8);
            R(0) = 0x43300000u;
            gm_set_u32(sp + 16, R(0));
            R(0) = gm_u16(R(3) + 32);
            FU(1) = ld64(base, D_INT_BIAS_MB);
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 20, R(0));
            FU(0) = ld64(base, sp + 16);
            FS(0, F(0) - F(1));
            if (FLT(F(30), F(0))) {
                FMR(31, 30);
            }
        }
        FMR(1, 28);
        FMR(2, 31);
        R(3) = R(28);
        FMR(3, 29);
        R(4) = sp + 8; R(5) = gm_u32(R(30) + AS_PLAY_MODE); VCALL(0x800D67A4u, R(28), 0, VT_MB_SET_FOOT_ANM);
        FMR(1, 28);
        FMR(2, 31);
        R(3) = R(28);
        FMR(3, 29);
        R(4) = sp + 8; R(5) = gm_u32(R(30) + AS_PLAY_MODE); VCALL(0x800D67CCu, R(28), 0, VT_MB_SET_BODY_ANM_RES);
        R(3) = R(28); R(4) = gm_u32(R(30) + AS_TEX); VCALL(0x800D67E4u, R(28), 0, VT_MB_TEX_ANM);
    }
}

/* 0x800D6830: dPyMdlBase_c::setPersonalAnm: no */
static void mb_setPersonalAnm(GM_CTX) {
    R(3) = 0;
}

/* 0x800D6840: dPyMdlBase_c::(slot 88): the jump picked by JUMP_RND */
static void mb_getAnmName(GM_CTX) {
    I2_FN(0x800D6840u);
    const int c1 = CMPS(R(6), 1);
    R(6) = JUMP_ANM_NAMES;
    R(7) = 0;
    if (c1 != 0) {
        R(0) = gm_u32(R(3) + MB_FLAGS);
        R(0) = R(0) & AF_JUMP_RND;
        if (CMPS(R(0), 0) != 0) {
            R(7) = 1;
        }
    } else {
        R(0) = gm_u32(R(3) + MB_BODY_FLAGS);
        R(0) = R(0) & AF_JUMP_RND;
        if (CMPS(R(0), 0) != 0) {
            R(7) = 1;
        }
    }
    if (CMPS(R(7), 0) == 0) {
        R(4) = gm_u32(R(3) + MB_JUMP_RND);
        R(0) = 0;
        gm_set_u32(R(3) + MB_OLD_JUMP_RND, R(4));
        gm_set_u32(R(3) + MB_JUMP_RND, R(0));
        R(3) = 0;
        return;
    }
    if (CMPS(R(4), 5) == 0) {
        R(0) = gm_u32(R(3) + MB_JUMP_RND);
        R(3) = R(5);
        R(4) = JUMP_ANM_NAMES;
        R(5) = 32;
        R(0) = R(0) << 2;
        R(4) = gm_u32(R(4) + R(0)); BL(0x800D68C4u, strncpy_802E19F8);
    } else if (CMPS(R(4), 8) == 0) {
        R(0) = gm_u32(R(3) + MB_JUMP_RND);
        R(3) = R(5);
        R(4) = R(6) + 36;
        R(5) = 32;
        R(0) = R(0) << 2;
        R(4) = gm_u32(R(4) + R(0)); BL(0x800D68E4u, strncpy_802E19F8);
    } else if (CMPS(R(4), 9) == 0) {
        R(0) = gm_u32(R(3) + MB_JUMP_RND);
        R(3) = R(5);
        R(4) = R(6) + 72;
        R(5) = 32;
        R(0) = R(0) << 2;
        R(4) = gm_u32(R(4) + R(0)); BL(0x800D6904u, strncpy_802E19F8);
    }
    R(3) = 1;
}

/* 0x800D6930: dPyMdlBase_c::(slot 128) (empty) */
static void mb_setTexAnm(GM_CTX) { }

/* 0x800D6940: dPyMdlBase_c::copyLinkAnm(blend) */
static void mb_copyLinkAnm(GM_CTX) {
    I2_FN(0x800D6940u);
    FMR(30, 1);
    NV_R(31, R(3));
    R(3) = R(3) + MB_ANM; BL(0x800D6968u, hle_getCurrentFrame__Q23m3d6banm_cFv);
    FMR(31, 1);
    R(3) = R(31) + MB_ANM; BL(0x800D6974u, hle_getUpdateRate__Q23m3d6banm_cFv);
    FMR(2, 30);
    R(4) = gm_u32(R(31) + MB_ANM_ID);
    FMR(3, 31);
    R(3) = R(31); BL(0x800D6988u, hle_fn_800D69B0);
}

/* 0x800D69B0: (by use) the linked model's body animation (frame, rate, blend) */
static void mb_setLinkAnm(GM_CTX) {
    R(5) = gm_u32(R(3) + MB_LINK_MDL);
    FMR(0, 2);
    if (CMPS(R(5), 0) == 0) return;
    R(0) = gm_u32(R(5) + MB_FLAGS2);
    R(0) = R(0) & MF2_NO_LINK;
    if (CMPS(R(0), 0) != 0) return;
    R(6) = gm_u32(R(3) + MB_FLAGS);
    R(0) = R(6) & AF_NO_BODY;
    if (CMPS(R(0), 0) == 0) {
        R(0) = R(6) & 0x10u;
        if (CMPS(R(0), 0) == 0) {
            R(0) = R(6) & AF_CARRY_ANY;
            if (CMPS(R(0), 0) == 0) {
                R(0) = gm_u32(R(3) + MB_JUMP_RND);
                FMR(2, 3);
                gm_set_u32(R(5) + MB_JUMP_RND, R(0));
                FMR(3, 0);
                R(3) = gm_u32(R(3) + MB_LINK_MDL); VTAIL(R(3), 0, VT_MB_SET_BODY_ANM);
                return;
            }
        }
    }
    FMR(1, 0);
    R(3) = R(5); VTAIL(R(5), 0, VT_MB_RELEASE_BODY_ANM);
}

/* 0x800D6A30: (by use) the height to its target */
static void mb_calcYOfs(GM_CTX) {
    I2_FN(0x800D6A30u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + MB_Y_OFS_TIMER);
    if (CMPS(R(0), 0) == 0) {
        LFS(0, R(3) + MB_Y_OFS_TO);
        STFS(R(3) + MB_Y_OFS, 0);
        return;
    }
    R(4) = R(0) ^ 0x80000000u;
    R(0) = 0x43300000u;
    LFS(1, R(3) + MB_Y_OFS_TO);
    R(3) = R(3) + MB_Y_OFS;
    LFS(0, R(3));
    gm_set_u32(sp + 12, R(4));
    FU(2) = ld64(base, D_INT_BIAS_MB);
    FS(3, F(0) - F(1));
    gm_set_u32(sp + 8, R(0));
    FU(0) = ld64(base, sp + 8);
    FS(0, F(0) - F(2));
    FS(2, F(3) / F(0));
    BL(0x800D6A80u, hle_fn_8015F470);
    R(3) = gm_u32(R(31) + MB_Y_OFS_TIMER);
    R(0) = R(3) - 1;
    gm_set_u32(R(31) + MB_Y_OFS_TIMER, R(0));
}

/* 0x800D6AB0: dPyMdlBase_c::isFootStepTiming */
static void mb_isFootStepTiming(GM_CTX) {
    I2_FN(0x800D6AB0u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + MB_ANM_ID);
    R(0) = R(4) - 1;
    if (CMPU(R(0), 3) <= 0 || CMPS(R(4), 26) == 0 || CMPS(R(4), 110) == 0) {
        LFS(1, F_4_MB);
        R(3) = R(3) + MB_ANM; BL(0x800D6B0Cu, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0 ||
            (LFS(1, F_34), R(3) = R(31) + MB_ANM, BL(0x800D6B20u, hle_querySomething__Q23m3d6fanm_cFv), CMPS(R(3), 0) != 0)) {
            R(3) = 1;
            return;
        }
    } else if (CMPS(R(4), 133) == 0) {
        LFS(1, F_3_MB);
        R(3) = R(3) + MB_ANM; BL(0x800D6B3Cu, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0 ||
            (LFS(1, F_18), R(3) = R(31) + MB_ANM, BL(0x800D6B50u, hle_querySomething__Q23m3d6fanm_cFv), CMPS(R(3), 0) != 0)) {
            R(3) = 1;
            return;
        }
    } else if (CMPS(R(4), 131) != 0) {
        if (CMPS(R(4), 142) == 0 &&
            (LFS(1, F_0_MB), R(3) = R(3) + MB_ANM, BL(0x800D6B9Cu, hle_querySomething__Q23m3d6fanm_cFv), CMPS(R(3), 0) != 0 || (LFS(1, F_15), R(3) = R(31) + MB_ANM, BL(0x800D6BB0u, hle_querySomething__Q23m3d6fanm_cFv), CMPS(R(3), 0) != 0) || (LFS(1, F_30), R(3) = R(31) + MB_ANM, BL(0x800D6BC4u, hle_querySomething__Q23m3d6fanm_cFv), CMPS(R(3), 0) != 0) || (LFS(1, F_45), R(3) = R(31) + MB_ANM, BL(0x800D6BD8u, hle_querySomething__Q23m3d6fanm_cFv), CMPS(R(3), 0) != 0))) {
            R(3) = 1;
            return;
        }
    } else {
        LFS(1, F_0_MB);
        R(3) = R(3) + MB_ANM; BL(0x800D6B6Cu, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0 ||
            (LFS(1, F_30), R(3) = R(31) + MB_ANM, BL(0x800D6B80u, hle_querySomething__Q23m3d6fanm_cFv), CMPS(R(3), 0) != 0)) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x800D6C00: dPyMdlBase_c::getLegLengthP: none */
static void mb_slot168(GM_CTX) {
    R(3) = 0;
}

/* 0x800D6C10: dPyMdlBase_c::setPropelScale (empty) */
static void mb_slot164(GM_CTX) { }

/* 0x800D6C20: dPyMdlBase_c::getPropelRollAngle: 0 */
static void mb_slot160(GM_CTX) {
    R(3) = 0;
}

/* 0x800D6C30: dPyMdlBase_c::setPropelRollAngle (empty) */
static void mb_slot156(GM_CTX) { }

/* 0x800D6C40: dPyMdlBase_c::getPropelRollSpeed: 0 */
static void mb_slot152(GM_CTX) {
    R(3) = 0;
}

/* 0x800D6C50: dPyMdlBase_c::setPropelRollSpeed (empty) */
static void mb_slot148(GM_CTX) { }

/* 0x800D6C60: dPyMdlBase_c::getHeadPropelJointMtx: no */
static void mb_getHeadPropelJointMtx(GM_CTX) {
    R(3) = 0;
}

/* 0x800D6C70: dPyMdlBase_c::offStarAnm */
static void mb_offStarAnm(GM_CTX) {
    R(0) = gm_u32(R(3) + MB_FLAGS2);
    R(0) = R(0) & ~MF2_STAR_ANM;
    gm_set_u32(R(3) + MB_FLAGS2, R(0));
}

/* 0x800D6C80: dPyMdlBase_c::onStarAnm */
static void mb_onStarAnm(GM_CTX) {
    R(0) = gm_u32(R(3) + MB_FLAGS2);
    R(0) = R(0) | MF2_STAR_ANM;
    gm_set_u32(R(3) + MB_FLAGS2, R(0));
}

/* 0x800D6C90: dPyMdlBase_c::setDark (empty) */
static void mb_setDark(GM_CTX) { }

/* 0x800D6CA0: dPyMdlBase_c::calc2 (empty) */
static void mb_calc2(GM_CTX) { }

/* 0x800D6CB0: dPyMdlBase_c::getFaceJointIdx: 0 */
static void mb_getFaceJointIdx(GM_CTX) {
    R(3) = 0;
}

/* ================================================================== dPyMdlMng_c, the model manager */
/* 0x800D6CC0: dPyMdlMng_c::dPyMdlMng_c(type) */
static void mng_ctor(GM_CTX) {
    I2_FN(0x800D6CC0u);
    R(4) = R(4) & 0xFFu;
    R(0) = 0;
    R(5) = VT_PY_MDL_MNG;
    NV_R(31, R(3));
    gm_set_u32(R(3) + MG_VTABLE, R(5));
    gm_set_u32(R(3) + MG_MDL, R(0));
    gm_set_u32(R(3) + MG_CALCED, R(0));
    BL(0x800D6CF4u, hle_fn_800D6D10);
    R(3) = R(31);
}

/* 0x800D6D10: dPyMdlMng_c: (by use) the model by the player type (Mario / Luigi: dPlayerMdl_c, the Toads: the class at 0x800BCB80, 5: the class at 0x800FE1D0) on the game heap */
static void mm_createMdl(GM_CTX) {
    I2_FN(0x800D6D10u);
    R(0) = R(4) - 2;
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 1)) {
        R(3) = 2172;
        R(4) = gm_u32(GAME_HEAPS);
        R(5) = 4;
        BL(0x800D6D8Cu, hle___nw__FUlPQ23EGG4Heapi);
        if (CMPS(R(3), 0) != 0) {
            R(4) = R(31);
            BL(0x800D6D9Cu, hle_fn_800BCB80);
        }
        gm_set_u32(R(30) + 4, R(3));
        return;
    } else {
        cr_cmp_u(ctx, 0, R(4), 0x1u);
        if (!CR_BIT(ctx, 1)) {
            R(3) = 2164;
            R(4) = gm_u32(GAME_HEAPS);
            R(5) = 4;
            BL(0x800D6D60u, hle___nw__FUlPQ23EGG4Heapi);
            if (CMPS(R(3), 0) != 0) {
                R(4) = R(31);
                BL(0x800D6D70u, hle_fn_800CA060);
            }
            gm_set_u32(R(30) + 4, R(3));
            return;
        } else {
            if (CMPS(R(4), 5) == 0) {
                R(3) = 1028;
                R(4) = gm_u32(GAME_HEAPS);
                R(5) = 4;
                BL(0x800D6DB8u, hle___nw__FUlPQ23EGG4Heapi);
                if (CMPS(R(3), 0) != 0) {
                    R(4) = R(31);
                    BL(0x800D6DC8u, hle_fn_800FE1D0);
                }
                gm_set_u32(R(30) + 4, R(3));
                return;
            } else {
                return;
            }
        }
    }
}

/* 0x800D6DF0: dPyMdlMng_c::create(player, mode, scene) */
static void mng_create(GM_CTX) {
    R(3) = gm_u32(R(3) + MG_MDL); hle_fn_800D5580(ctx, base);
}

/* 0x800D6E00: dPyMdlMng_c::~dPyMdlMng_c: its model deleted (deleting) */
static void mm_dtor(GM_CTX) {
    I2_FN(0x800D6E00u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 4);
        R(4) = VT_PY_MDL_MNG;
        gm_set_u32(R(3), R(4));
        if (CMPS(R(0), 0) != 0) {
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(0);
                R(4) = 1;
                R(12) = gm_u32(R(3));
                R(12) = gm_u32(R(12) + 8);
                ctx->ctr = R(12);
                { ctx->lr = 0x800D6E58u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x800D6E68u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x800D6E90: dPyMdlMng_c::play */
static void mng_play(GM_CTX) {
    R(3) = gm_u32(R(3) + MG_MDL); VTAIL(R(3), 0, VT_MB_PLAY);
}

/* 0x800D6EB0: dPyMdlMng_c::calc(matrix): with the mode's scale */
static void mng_calc_mtx(GM_CTX) {
    I2_FN(0x800D6EB0u);
    const gptr sp = gm_frame_sp;
    R(0) = 1;
    R(6) = PY_MDL_HIO;
    NV_R(31, R(4));
    NV_R(30, R(3));
    gm_set_u32(R(3) + MG_CALCED, R(0));
    R(5) = gm_u32(R(3) + MG_MDL);
    R(3) = sp + 8;
    R(0) = gm_u8(R(5) + MB_MODE);
    R(0) = R(0) << 2;
    R(4) = R(6) + R(0);
    LFS(1, R(4) + MH_SCALE);
    FMR(2, 1);
    FMR(3, 1);
    BL(0x800D6F00u, PSMTXScale_801C0C60);
    R(3) = R(31); R(5) = R(31); R(4) = sp + 8; BL(0x800D6F10u, hle_PSMTXConcat);
    R(3) = gm_u32(R(30) + MG_MDL); R(4) = R(31); BL(0x800D6F1Cu, hle_fn_800D5680);
}

/* 0x800D6F40: dPyMdlMng_c::calc(position, angle, scale) */
static void mng_calc_pos(GM_CTX) {
    I2_FN(0x800D6F40u);
    const gptr sp = gm_frame_sp;
    R(0) = 1;
    R(8) = PY_MDL_HIO;
    gm_set_u32(R(3) + MG_CALCED, R(0));
    R(7) = gm_u32(R(3) + MG_MDL);
    LFS(2, R(6));
    R(0) = gm_u8(R(7) + MB_MODE);
    LFS(1, R(6) + 4);
    R(0) = R(0) << 2;
    LFS(0, R(6) + 8);
    R(7) = R(8) + R(0);
    LFS(3, R(7) + MH_SCALE);
    FS(2, F(2) * F(3));
    FS(1, F(1) * F(3));
    FS(0, F(0) * F(3));
    STFS(R(6), 2);
    STFS(R(6) + 4, 1);
    STFS(R(6) + 8, 0);
    R(6) = sp + 16;
    LFS(3, R(4) + 8);
    LFS(4, R(4) + 4);
    LFS(5, R(4));
    R(4) = sp + 28;
    STFS(sp + 28, 5);
    STFS(sp + 32, 4);
    STFS(sp + 36, 3);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    R(0) = (uint32_t)(int32_t)gm_s16(R(5));
    gm_set_u16(sp + 8, (uint16_t)R(0));
    R(0) = (uint32_t)(int32_t)gm_s16(R(5) + 2);
    gm_set_u16(sp + 10, (uint16_t)R(0));
    R(0) = (uint32_t)(int32_t)gm_s16(R(5) + 4);
    R(5) = sp + 8;
    gm_set_u16(sp + 12, (uint16_t)R(0));
    R(3) = gm_u32(R(3) + MG_MDL); BL(0x800D6FE4u, hle_fn_800D56F0);
}

/* 0x800D7000: dPyMdlMng_c::calc2 */
static void mng_calc2(GM_CTX) {
    R(3) = gm_u32(R(3) + MG_MDL); VTAIL(R(3), 0, VT_MB_CALC2);
}

/* 0x800D7020: dPyMdlMng_c::draw: the model's (with a model and + 8 set) */
static void mm_draw(GM_CTX) {
    R(0) = gm_u32(R(3) + 8);
    if (CMPS(R(0), 0) == 0) {
        return;
    } else {
        R(3) = gm_u32(R(3) + 4);
        R(12) = gm_u32(R(3));
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
        return;
    }
}

/* 0x800D7050: the unit's static init: m_hio */
static void mng_sinit(GM_CTX) {
    I2_FN(0x800D7050u);
    NV_R(31, HA(PY_MDL_HIO));
    R(3) = PY_MDL_HIO; BL(0x800D706Cu, hle_fn_8005DB00);
    R(3) = PY_MDL_HIO; R(4) = MH_DTOR; R(5) = PY_MDL_HIO_REG; BL(0x800D7084u, __register_global_object_802DC780);
}

/* ================================================================== dPlayerOrchestra_c, the Wii Remote as an instrument */
/* 0x800D70A0: dPlayerOrchestra_c::dPlayerOrchestra_c */
static void orc_ctor(GM_CTX) {
    R(0) = 3;
    R(4) = VT_ORCHESTRA;
    gm_set_u32(R(3) + OR_VTABLE, R(4));
    gm_set_u32(R(3) + OR_DIR, R(0));
}

/* 0x800D70C0: dPlayerOrchestra_c::init(player) */
static void orc_init(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + OR_PLAYER, R(4));
    gm_set_u16(R(3) + OR_OLD_DOWN, (uint16_t)R(0));
    gm_set_u16(R(3) + OR_OLD_TRIG, (uint16_t)R(0));
    gm_set_u16(R(3) + OR_DOWN, (uint16_t)R(0));
    gm_set_u16(R(3) + OR_TRIG, (uint16_t)R(0));
}

/* 0x800D70E0: dPlayerOrchestra_c::update: a sound by the direction on 1, on 2 and when 2 is let go */
static void orc_update(GM_CTX) {
    I2_FN(0x800D70E0u);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + OR_PLAYER); BL(0x800D7100u, hle_getRemotePlayer__6dAudioFi);
    R(4) = gm_u16(R(30) + OR_DOWN);
    NV_R(31, R(3));
    R(0) = gm_u16(R(30) + OR_TRIG);
    gm_set_u16(R(30) + OR_OLD_DOWN, (uint16_t)R(4));
    R(3) = gm_u32(R(30) + OR_PLAYER);
    gm_set_u16(R(30) + OR_OLD_TRIG, (uint16_t)R(0));
    R(4) = R(3) << 2;
    R(0) = gm_u32(GAMEKEY_P);
    R(3) = R(0) + R(4);
    R(3) = gm_u32(R(3) + GK_CORE);
    R(3) = gm_u32(R(3) + GKC_DOWN);
    gm_set_u16(R(30) + OR_DOWN, (uint16_t)R(3));
    R(0) = R(3) & BTN_UP;
    const int c1 = CMPS(R(0), 0);
    R(5) = R(3) & 0xFFFFu;
    R(0) = gm_u32(GAMEKEY_P);
    R(3) = R(0) + R(4);
    R(3) = gm_u32(R(3) + GK_CORE);
    R(0) = gm_u32(R(3) + GKC_TRIG);
    gm_set_u16(R(30) + OR_TRIG, (uint16_t)R(0));
    if (c1 != 0) {
        R(0) = 0;
        gm_set_u32(R(30) + OR_DIR, R(0));
    } else {
        R(0) = R(5) & 0x1u;
        if (CMPS(R(0), 0) != 0) {
            R(0) = 1;
            gm_set_u32(R(30) + OR_DIR, R(0));
        } else {
            R(0) = R(5) & 0x8u;
            if (CMPS(R(0), 0) != 0) {
                R(0) = 2;
                gm_set_u32(R(30) + OR_DIR, R(0));
            } else {
                R(0) = R(5) & 0x4u;
                if (CMPS(R(0), 0) != 0) {
                    R(0) = 3;
                    gm_set_u32(R(30) + OR_DIR, R(0));
                }
            }
        }
    }
    R(0) = gm_u8(ORC_INIT_1);
    R(0) = (uint32_t)(int32_t)(int8_t)R(0);
    if (CMPS(R(0), 0) == 0) {
        R(7) = HA(ORC_SOUNDS_1);
        R(8) = 1968;
        R(5) = ORC_SOUNDS_1;
        R(6) = 1974;
        R(4) = 1976;
        R(3) = 1970;
        R(0) = 1;
        gm_set_u32(ORC_SOUNDS_1, R(8));
        gm_set_u32(R(5) + 4, R(6));
        gm_set_u32(R(5) + 8, R(4));
        gm_set_u32(R(5) + 12, R(3));
        gm_set_u8(ORC_INIT_1, (uint8_t)R(0));
    }
    R(0) = gm_u16(R(30) + OR_TRIG);
    R(0) = R(0) & BTN_1;
    if (CMPS(R(0), 0) != 0) {
        R(5) = gm_u32(R(30) + OR_PLAYER);
        R(0) = gm_u32(R(30) + OR_DIR);
        R(5) = R(5) << 2;
        R(3) = SND_OBJ_PLY;
        R(3) = gm_u32(R(3) + R(5));
        R(0) = R(0) << 2;
        R(4) = ORC_SOUNDS_1; R(5) = R(31); R(4) = gm_u32(R(4) + R(0)); VCALL(0x800D7218u, R(3), 0, 32);
    }
    R(0) = gm_u8(ORC_INIT_2);
    R(0) = (uint32_t)(int32_t)(int8_t)R(0);
    if (CMPS(R(0), 0) == 0) {
        R(7) = HA(ORC_SOUNDS_2);
        R(8) = 1969;
        R(5) = ORC_SOUNDS_2;
        R(6) = 1975;
        R(4) = 1977;
        R(3) = 1972;
        R(0) = 1;
        gm_set_u32(ORC_SOUNDS_2, R(8));
        gm_set_u32(R(5) + 4, R(6));
        gm_set_u32(R(5) + 8, R(4));
        gm_set_u32(R(5) + 12, R(3));
        gm_set_u8(ORC_INIT_2, (uint8_t)R(0));
    }
    R(0) = gm_u16(R(30) + OR_TRIG);
    R(0) = R(0) & BTN_2;
    if (CMPS(R(0), 0) != 0) {
        R(5) = gm_u32(R(30) + OR_PLAYER);
        R(0) = gm_u32(R(30) + OR_DIR);
        R(5) = R(5) << 2;
        R(3) = SND_OBJ_PLY;
        R(3) = gm_u32(R(3) + R(5));
        R(0) = R(0) << 2;
        R(4) = ORC_SOUNDS_2; R(5) = R(31); R(4) = gm_u32(R(4) + R(0)); VCALL(0x800D729Cu, R(3), 0, 32);
    }
    R(0) = gm_u32(R(30) + OR_DIR);
    if (CMPS(R(0), 3) != 0) return;
    R(0) = gm_u16(R(30) + OR_OLD_DOWN);
    R(0) = R(0) & BTN_2;
    if (CMPS(R(0), 0) == 0) return;
    R(0) = gm_u16(R(30) + OR_DOWN);
    R(0) = R(0) & BTN_2;
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u32(R(30) + OR_PLAYER);
    R(3) = SND_OBJ_PLY;
    R(5) = R(31);
    R(0) = R(0) << 2;
    R(4) = 1973; R(3) = gm_u32(R(3) + R(0)); VCALL(0x800D72ECu, R(3), 0, 32);
}

/* 0x800D7310: dPlayerOrchestra_c::~dPlayerOrchestra_c (deleting) */
static void orc_dtor(GM_CTX) {
    I2_FN(0x800D7310u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0 && CMPS(R(4), 0) > 0) {
        BL(0x800D7338u, hle___dl__FPv);
    }
    R(3) = R(31);
}

/* ================================================================== dPosGoAndComeExeFrm_c, a position that goes and comes by the stage's frames */
/* 0x800D7350: (by use) set(length, direction, waits, speed): the ends, the speeds, the frames */
static void gc_set(GM_CTX) {
    GM_FRAME(32);
    const gptr sp = gm_frame_sp;
    if (CMPU(R(5), 1) == 0 || CMPU(R(5), 3) == 0) {
        R(0) = 0x43300000u;
        gm_set_u32(sp + 12, R(4));
        FU(2) = ld64(base, D_UINT_BIAS_GC);
        gm_set_u32(sp + 8, R(0));
        LFS(0, F_M16);
        FU(1) = ld64(base, sp + 8);
        FS(1, F(1) - F(2));
        FS(1, F(0) * F(1));
    } else {
        R(0) = 0x43300000u;
        gm_set_u32(sp + 12, R(4));
        FU(2) = ld64(base, D_UINT_BIAS_GC);
        gm_set_u32(sp + 8, R(0));
        LFS(0, F_16_GC);
        FU(1) = ld64(base, sp + 8);
        FS(1, F(1) - F(2));
        FS(1, F(0) * F(1));
    }
    LFS(0, F_0_GC);
    R(6) = R(6) + 1;
    R(0) = R(7) + 1;
    STFS(R(3) + GC_END, 1);
    R(6) = R(6) << 4;
    R(0) = R(0) << 4;
    STFS(R(3) + GC_END_1, 0);
    if (CMPU(R(5), 1) == 0 || CMPU(R(5), 3) == 0) {
        gm_set_u32(R(3) + GC_WAIT_1, R(6));
        gm_set_u32(R(3) + GC_WAIT, R(0));
    } else {
        gm_set_u32(R(3) + GC_WAIT, R(6));
        gm_set_u32(R(3) + GC_WAIT_1, R(0));
    }
    R(0) = R(8) << 2;
    R(6) = GC_SPEEDS;
    LFS(0, F_16_GC);
    LFS(3, R(6) + R(0));
    LFS(1, F_0_0625);
    FS(0, F(0) / F(3));
    FCTIWZ(0, 0);
    FS(2, F(3) * F(3));
    st64(base, sp + 8, FU(0));
    st64(base, sp + 16, FU(0));
    FS(2, F(2) * F(1));
    R(6) = gm_u32(sp + 12);
    R(7) = gm_u32(sp + 20);
    if (CMPU(R(5), 1) == 0 || CMPU(R(5), 3) == 0) {
        FNEG(1, 3);
        STFS(R(3) + GC_SPEED_1, 3);
        FNEG(0, 2);
        STFS(R(3) + GC_SPEED, 1);
        STFS(R(3) + GC_ACCEL, 0);
        STFS(R(3) + GC_ACCEL_1, 2);
    } else {
        FNEG(1, 3);
        STFS(R(3) + GC_SPEED, 3);
        FNEG(0, 2);
        STFS(R(3) + GC_ACCEL, 2);
        STFS(R(3) + GC_SPEED_1, 1);
        STFS(R(3) + GC_ACCEL_1, 0);
    }
    R(0) = R(4) - 1;
    gm_set_u32(R(3) + GC_ACCEL_FRAMES, R(6));
    R(0) = (uint32_t)((int32_t)R(0) * (int32_t)R(7));
    gm_set_u32(R(3) + GC_MOVE_FRAMES, R(0));
}

/* 0x800D7480: (by use) between the ends */
static void gc_clamp(GM_CTX) {
    LFS(0, R(3) + GC_END_1);
    LFS(1, R(3) + GC_END);
    FMR(2, 0);
    if (FLT(F(0), F(1))) {
        FMR(2, 1);
        FMR(1, 0);
    }
    LFS(0, R(3) + GC_POS);
    if (FLT(F(0), F(1))) {
        STFS(R(3) + GC_POS, 1);
    } else if (FGT(F(0), F(2))) {
        STFS(R(3) + GC_POS, 2);
    }
}

/* 0x800D74C0: (by use) is the frame in the acceleration? the position and speed then */
static void gc_start_accel(GM_CTX) {
    GM_FN(0x800D74C0u); GM_NV_KEEP;
    const gptr sp = gm_frame_sp;
    R(8) = 0x43300000u;
    R(0) = R(7) << 4;
    R(10) = gm_u32(R(5));
    R(7) = R(3) + R(0);
    R(9) = gm_u32(R(3) + GC_ACCEL_FRAMES);
    gm_set_u32(sp + 8, R(8));
    R(0) = R(10) + R(9);
    LFS(6, R(7) + GC_ACCEL);
    const int c1 = CMPU(R(6), R(0));
    gm_set_u32(sp + 16, R(8));
    R(6) = R(6) - R(10);
    if (c1 < 0) {
        gm_set_u32(sp + 12, R(6));
        R(0) = R(9) - R(6);
        FU(5) = ld64(base, D_UINT_BIAS_GC);
        FU(0) = ld64(base, sp + 8);
        gm_set_u32(sp + 20, R(6));
        FS(3, F(0) - F(5));
        LFS(1, F_0_5_GC);
        gm_set_u32(sp + 12, R(6));
        FU(2) = ld64(base, sp + 16);
        FU(0) = ld64(base, sp + 8);
        FS(4, F(6) * F(3));
        FS(3, F(2) - F(5));
        FS(2, F(0) - F(5));
        STFS(R(3) + GC_NOW_SPEED, 4);
        LFS(0, R(4));
        FS(2, F(6) * F(2));
        gm_set_u32(R(3) + GC_TIMER, R(0));
        FS(2, F(3) * F(2));
        FS(1, F(1) * F(2));
        FS(0, F(0) + F(1));
        STFS(R(3) + GC_POS, 0);
        R(3) = 1;
    } else {
        gm_set_u32(sp + 20, R(9));
        R(3) = 0;
        FU(4) = ld64(base, D_UINT_BIAS_GC);
        FU(0) = ld64(base, sp + 16);
        gm_set_u32(sp + 12, R(9));
        FS(2, F(0) - F(4));
        LFS(1, F_0_5_GC);
        FU(3) = ld64(base, sp + 8);
        LFS(0, R(4));
        FS(3, F(3) - F(4));
        FS(2, F(6) * F(2));
        FS(2, F(3) * F(2));
        FS(1, F(1) * F(2));
        FS(0, F(0) + F(1));
        STFS(R(4), 0);
        gm_set_u32(R(5), R(0));
    }
}

/* 0x800D75A0: (by use) ... in the move */
static void gc_start_move(GM_CTX) {
    GM_FN(0x800D75A0u); GM_NV_KEEP;
    const gptr sp = gm_frame_sp;
    R(8) = gm_u32(R(3) + GC_MOVE_FRAMES);
    if (CMPS(R(8), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(9) = gm_u32(R(5));
    R(0) = R(7) << 4;
    R(7) = R(3) + R(0);
    R(10) = R(9) + R(8);
    LFS(3, R(7) + GC_SPEED);
    R(0) = R(6) - R(9);
    if (CMPU(R(6), R(10)) < 0) {
        R(5) = 0x43300000u;
        gm_set_u32(sp + 12, R(0));
        FU(1) = ld64(base, D_UINT_BIAS_GC);
        R(0) = R(8) - R(0);
        gm_set_u32(sp + 8, R(5));
        FU(0) = ld64(base, sp + 8);
        STFS(R(3) + GC_NOW_SPEED, 3);
        FS(1, F(0) - F(1));
        LFS(0, R(4));
        FS(1, F(3) * F(1));
        gm_set_u32(R(3) + GC_TIMER, R(0));
        FS(0, F(0) + F(1));
        STFS(R(3) + GC_POS, 0);
        R(3) = 1;
    } else {
        R(0) = 0x43300000u;
        gm_set_u32(sp + 12, R(8));
        FU(2) = ld64(base, D_UINT_BIAS_GC);
        R(3) = 0;
        gm_set_u32(sp + 8, R(0));
        LFS(0, R(4));
        FU(1) = ld64(base, sp + 8);
        FS(1, F(1) - F(2));
        FS(1, F(3) * F(1));
        FS(0, F(0) + F(1));
        STFS(R(4), 0);
        gm_set_u32(R(5), R(10));
    }
}

/* 0x800D7650: (by use) ... in the deceleration */
static void gc_start_decel(GM_CTX) {
    GM_FN(0x800D7650u); GM_NV_KEEP;
    const gptr sp = gm_frame_sp;
    R(8) = 0x43300000u;
    R(7) = R(7) << 4;
    R(9) = gm_u32(R(5));
    R(7) = R(3) + R(7);
    R(0) = gm_u32(R(3) + GC_ACCEL_FRAMES);
    gm_set_u32(sp + 8, R(8));
    R(10) = R(9) + R(0);
    LFS(6, R(7) + GC_ACCEL);
    const int c1 = CMPU(R(6), R(10));
    gm_set_u32(sp + 16, R(8));
    LFS(7, R(7) + GC_SPEED);
    R(6) = R(6) - R(9);
    if (c1 >= 0) {
        LFS(0, R(7) + GC_END);
        R(3) = 0;
        STFS(R(4), 0);
        gm_set_u32(R(5), R(10));
        return;
    }
    gm_set_u32(sp + 20, R(6));
    R(0) = R(0) - R(6);
    FU(5) = ld64(base, D_UINT_BIAS_GC);
    FU(0) = ld64(base, sp + 16);
    gm_set_u32(sp + 12, R(6));
    FS(2, F(0) - F(5));
    LFS(1, F_0_5_GC);
    FU(0) = ld64(base, sp + 8);
    gm_set_u32(sp + 20, R(6));
    FS(4, F(0) - F(5));
    FU(0) = ld64(base, sp + 16);
    FS(3, F(7) * F(2));
    gm_set_u32(sp + 12, R(6));
    FS(0, F(0) - F(5));
    FU(2) = ld64(base, sp + 8);
    FS(4, F(6) * F(4));
    FS(2, F(2) - F(5));
    FS(0, F(6) * F(0));
    FS(4, F(7) - F(4));
    FS(2, F(2) * F(0));
    STFS(R(3) + GC_NOW_SPEED, 4);
    LFS(0, R(4));
    FS(1, F(1) * F(2));
    gm_set_u32(R(3) + GC_TIMER, R(0));
    FS(1, F(3) - F(1));
    FS(0, F(0) + F(1));
    STFS(R(3) + GC_POS, 0);
    R(3) = 1;
}

/* 0x800D7720: (by use) ... in the wait */
static void gc_start_wait(GM_CTX) {
    R(0) = R(7) << 4;
    R(8) = gm_u32(R(5));
    R(7) = R(3) + R(0);
    R(0) = gm_u32(R(7) + GC_WAIT);
    R(9) = R(6) - R(8);
    R(0) = R(8) + R(0);
    if (CMPU(R(6), R(0)) >= 0) {
        LFS(0, R(7) + GC_END);
        R(3) = 0;
        STFS(R(4), 0);
        gm_set_u32(R(5), R(0));
    } else {
        LFS(0, F_0_GC);
        STFS(R(3) + GC_NOW_SPEED, 0);
        LFS(0, R(7) + GC_END);
        STFS(R(3) + GC_POS, 0);
        R(0) = gm_u32(R(7) + GC_WAIT);
        R(0) = R(0) - R(9);
        gm_set_u32(R(3) + GC_TIMER, R(0));
        R(3) = 1;
    }
}

/* 0x800D7780: (by use) the stage's frame in the cycle */
static void gc_getFrame(GM_CTX) {
    R(4) = gm_u32(R(3) + GC_MOVE_FRAMES);
    R(6) = 0;
    R(0) = gm_u32(R(3) + GC_ACCEL_FRAMES);
    R(7) = R(4) << 1;
    R(4) = gm_u32(R(3) + GC_WAIT);
    R(5) = R(0) << 2;
    R(0) = gm_u32(R(3) + GC_WAIT_1);
    R(7) = R(7) + R(5);
    R(3) = gm_u32(EXE_FRAME);
    R(7) = R(7) + R(4);
    R(7) = R(7) + R(0);
    if (CMPS(R(7), 0) != 0) {
        R(0) = divwu(R(3), R(7));
        R(0) = (uint32_t)((int32_t)R(0) * (int32_t)R(7));
        R(6) = R(3) - R(0);
    }
    R(3) = R(6);
}

/* 0x800D77D0: (by use) init(length, direction, ...): from the first end */
static void gc_init(GM_CTX) {
    I2_FN(0x800D77D0u);
    R(9) = GC_FIRST_ENDS;
    LFS(0, F_0_GC);
    R(0) = gm_u8(R(9) + R(5));
    NV_R(31, R(3));
    STFS(R(3) + GC_POS, 0);
    gm_set_u8(R(3) + GC_DIR, (uint8_t)R(0));
    BL(0x800D77FCu, hle_fn_800D7350);
    R(0) = gm_u32(EXE_FRAME);
    R(3) = R(31);
    gm_set_u32(R(31) + GC_EXE_FRAME, R(0));
    BL(0x800D780Cu, hle_fn_800D79B0);
}

/* 0x800D7820: (by use) once a stage frame */
static void gc_execute(GM_CTX) {
    I2_FN(0x800D7820u);
    NV_R(30, R(3));
    NV_R(31, gm_u32(EXE_FRAME));
    R(0) = gm_u32(R(3) + GC_EXE_FRAME);
    if (CMPU(R(31), R(0)) != 0) {
        VCALL(0x800D7858u, R(3), 0, VT_GC_EXECUTE_STATE);
        gm_set_u32(R(30) + GC_EXE_FRAME, R(31));
    }
    R(3) = R(30); BL(0x800D7864u, hle_fn_800D7480);
}

/* 0x800D7880: (by use) start where the stage's frame puts it */
static void gc_init_frame(GM_CTX) {
    SAVEGPR_FN(0x800D7880u, 48);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x800D789Cu, hle_fn_800D7780);
    LFS(0, F_0_GC);
    R(0) = 0;
    STFS(sp + 12, 0);
    NV_R(28, R(3));
    NV_R(25, 0);
    gm_set_u32(sp + 8, R(0));
    NV_R(30, GC_INIT_STEPS);
    NV_R(29, GC_OTHER_END);
    for (;;) {
        R(0) = R(25) << 30;
        R(5) = R(25) >> 31;
        R(3) = R(0) - R(5);
        R(6) = R(28);
        R(4) = rotl32(R(3), 2);
        SRAWI(0, 25, 2);
        NV_R(27, R(4) + R(5));
        R(3) = R(31);
        ADDZE(0, 0);
        R(5) = sp + 8;
        R(4) = R(0) << 2;
        NV_R(26, gm_u32(R(29) + R(4)));
        R(0) = (uint32_t)((int32_t)R(27) * 12);
        R(4) = sp + 12;
        R(7) = R(26);
        R(12) = R(30) + R(0);
        BL(0x800D7904u, __ptmf_scall_802DCBFC);
        if (CMPS(R(3), 0) != 0) break;
        NV_R(25, R(25) + 1);
        if (CMPS(R(25), 8) >= 0) {
            R(3) = R(31); BL(0x800D7960u, hle_fn_800D7480);
            return;
        }
        GM_LOOP();
    }
    R(0) = gm_u32(EXE_FRAME);
    gm_set_u32(R(31) + GC_EXE_FRAME, R(0));
    R(0) = R(27) << 2;
    R(4) = GC_STATES;
    R(3) = R(31);
    gm_set_u8(R(31) + GC_TO, (uint8_t)R(26));
    R(4) = gm_u32(R(4) + R(0)); VCALL(0x800D7940u, R(31), 0, VT_GC_CHANGE_STATE);
    R(3) = R(31); BL(0x800D7948u, hle_fn_800D7480);
}

/* 0x800D7980: (by use) start waiting */
static void gc_init_wait(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + GC_TO, (uint8_t)R(0));
    R(0) = gm_u32(R(3) + GC_WAIT_1);
    R(4) = GC_STATE_WAIT;
    gm_set_u32(R(3) + GC_TIMER, R(0));
    VTAIL(R(3), 0, VT_GC_CHANGE_STATE);
}

/* 0x800D79B0: (by use) start moving */
static void gc_init_accel(GM_CTX) {
    R(0) = gm_u32(R(3) + GC_ACCEL_FRAMES);
    R(4) = 0;
    gm_set_u8(R(3) + GC_TO, (uint8_t)R(4));
    R(4) = GC_STATE_ACCEL;
    gm_set_u32(R(3) + GC_TIMER, R(0));
    VTAIL(R(3), 0, VT_GC_CHANGE_STATE);
}

/* 0x800D79E0: dPosGoAndComeExeFrm_c::initializeState_Accel */
static void gc_initializeState_Accel(GM_CTX) { }

/* 0x800D79F0: dPosGoAndComeExeFrm_c::finalizeState_Accel */
static void gc_finalizeState_Accel(GM_CTX) { }

/* 0x800D7A00: dPosGoAndComeExeFrm_c::executeState_Accel: then Move, or Decel when there is none */
static void gc_executeState_Accel(GM_CTX) {
    R(4) = gm_u8(R(3) + GC_TO);
    R(0) = gm_u32(R(3) + GC_TIMER);
    R(4) = R(4) << 4;
    LFS(1, R(3) + GC_NOW_SPEED);
    R(4) = R(3) + R(4);
    LFS(0, R(3) + GC_POS);
    LFS(2, R(4) + GC_ACCEL);
    ADDIC(0, 0, (uint32_t)-1);
    FS(1, F(1) + F(2));
    gm_set_u32(R(3) + GC_TIMER, R(0));
    STFS(R(3) + GC_NOW_SPEED, 1);
    FS(0, F(0) + F(1));
    STFS(R(3) + GC_POS, 0);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u32(R(3) + GC_MOVE_FRAMES);
    if (CMPS(R(0), 0) != 0) {
        gm_set_u32(R(3) + GC_TIMER, R(0));
        R(4) = GC_STATE_MOVE; VTAIL(R(3), 0, VT_GC_CHANGE_STATE);
    } else {
        R(0) = gm_u32(R(3) + GC_ACCEL_FRAMES);
        gm_set_u32(R(3) + GC_TIMER, R(0));
        R(4) = GC_STATE_DECEL; VTAIL(R(3), 0, VT_GC_CHANGE_STATE);
    }
}

/* 0x800D7A90: dPosGoAndComeExeFrm_c::initializeState_Move */
static void gc_initializeState_Move(GM_CTX) { }

/* 0x800D7AA0: dPosGoAndComeExeFrm_c::finalizeState_Move */
static void gc_finalizeState_Move(GM_CTX) { }

/* 0x800D7AB0: dPosGoAndComeExeFrm_c::executeState_Move */
static void gc_executeState_Move(GM_CTX) {
    R(0) = gm_u32(R(3) + GC_TIMER);
    LFS(1, R(3) + GC_POS);
    LFS(0, R(3) + GC_NOW_SPEED);
    ADDIC(0, 0, (uint32_t)-1);
    FS(0, F(1) + F(0));
    gm_set_u32(R(3) + GC_TIMER, R(0));
    STFS(R(3) + GC_POS, 0);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(R(3) + GC_ACCEL_FRAMES);
        gm_set_u32(R(3) + GC_TIMER, R(0));
        R(4) = GC_STATE_DECEL; VTAIL(R(3), 0, VT_GC_CHANGE_STATE);
    }
}

/* 0x800D7B00: dPosGoAndComeExeFrm_c::initializeState_Decel */
static void gc_initializeState_Decel(GM_CTX) { }

/* 0x800D7B10: dPosGoAndComeExeFrm_c::finalizeState_Decel */
static void gc_finalizeState_Decel(GM_CTX) { }

/* 0x800D7B20: dPosGoAndComeExeFrm_c::executeState_Decel */
static void gc_executeState_Decel(GM_CTX) {
    R(4) = gm_u8(R(3) + GC_TO);
    R(0) = gm_u32(R(3) + GC_TIMER);
    R(4) = R(4) << 4;
    LFS(1, R(3) + GC_NOW_SPEED);
    R(4) = R(3) + R(4);
    LFS(0, R(3) + GC_POS);
    LFS(2, R(4) + GC_ACCEL);
    ADDIC(0, 0, (uint32_t)-1);
    FS(1, F(1) - F(2));
    gm_set_u32(R(3) + GC_TIMER, R(0));
    STFS(R(3) + GC_NOW_SPEED, 1);
    FS(0, F(0) + F(1));
    STFS(R(3) + GC_POS, 0);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(R(4) + GC_WAIT);
        gm_set_u32(R(3) + GC_TIMER, R(0));
        R(4) = GC_STATE_WAIT; VTAIL(R(3), 0, VT_GC_CHANGE_STATE);
    }
}

/* 0x800D7B80: dPosGoAndComeExeFrm_c::initializeState_Wait: at the end */
static void gc_initializeState_Wait(GM_CTX) {
    R(0) = gm_u8(R(3) + GC_TO);
    LFS(0, F_0_GC);
    R(0) = R(0) << 4;
    STFS(R(3) + GC_NOW_SPEED, 0);
    R(4) = R(3) + R(0);
    LFS(0, R(4) + GC_END);
    STFS(R(3) + GC_POS, 0);
}

/* 0x800D7BA0: dPosGoAndComeExeFrm_c::finalizeState_Wait: to the other end */
static void gc_finalizeState_Wait(GM_CTX) {
    R(0) = gm_u8(R(3) + GC_TO);
    R(0) = R(0) ^ 0x1u;
    gm_set_u8(R(3) + GC_TO, (uint8_t)R(0));
}

/* 0x800D7BB0: dPosGoAndComeExeFrm_c::executeState_Wait */
static void gc_executeState_Wait(GM_CTX) {
    R(0) = gm_u32(R(3) + GC_TIMER);
    ADDIC(0, 0, (uint32_t)-1);
    gm_set_u32(R(3) + GC_TIMER, R(0));
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(R(3) + GC_ACCEL_FRAMES);
        gm_set_u32(R(3) + GC_TIMER, R(0));
        R(4) = GC_STATE_ACCEL; VTAIL(R(3), 0, VT_GC_CHANGE_STATE);
    }
}

/* 0x800D7C80: the unit's static init: the four StateIDs (name, initialize, execute, finalize) */
static void gc_sinit(GM_CTX) {
    SAVEGPR_FN(0x800D7C80u, 176);
    const gptr sp = gm_frame_sp;
    static const uint32_t names[4] = { 160, 200, 236, 276 };    /* (the StateIDs' names, from GC_STATES) */
    static const uint32_t ra_ct[4] = { 0x800D7D04u, 0x800D7DCCu, 0x800D7E88u, 0x800D7F44u }, ra_reg[4] = { 0x800D7D6Cu, 0x800D7E28u, 0x800D7EE4u, 0x800D7FA0u };
    NV_R(29, GC_STATES);
    NV_R(28, GC_STATE_REG);
    for (uint32_t i = 0; i < 4; i++) {                          /* (unrolled in the PowerPC code: no polls) */
        /* its methods (finalize, execute, initialize: pointers to members, 12 bytes each), through the stack */
        const gptr ptmfs = GC_STATES + 16 + 36 * i, id = GC_STATE_REG + 16 + GC_STATE_SIZE * i;
        NV_R(27, gm_u32(ptmfs)); R(12) = gm_u32(ptmfs + 4); R(11) = gm_u32(ptmfs + 8);
        R(10) = gm_u32(ptmfs + 12); R(9) = gm_u32(ptmfs + 16); R(8) = gm_u32(ptmfs + 20);
        R(7) = gm_u32(ptmfs + 24); R(6) = gm_u32(ptmfs + 28); R(0) = gm_u32(ptmfs + 32);
        const uint32_t w[9] = { R(27), R(12), R(11), R(10), R(9), R(8), R(7), R(6), R(0) };
        for (uint32_t k = 0; k < 9; k++) gm_set_u32(sp + 116 - 36 * i + 4 * k, w[k]);
        R(3) = id; R(4) = GC_STATES + names[i]; R(5) = ptmfs + 24; BL(ra_ct[i], hle___ct__12dStateBase_cFPCc);
        if (i == 0) { NV_R(30, VT_GC_STATE); NV_R(31, HA(GC_STATE_DTOR)); }
        NV_R(i < 3 ? 27 : 29, w[6]); R(12) = w[7]; R(11) = w[8];
        R(10) = w[3]; R(9) = w[4]; R(8) = w[5]; R(7) = w[0]; R(6) = w[1]; R(0) = w[2];
        gm_set_u32(id, R(30));
        for (uint32_t k = 0; k < 3; k++) {
            gm_set_u32(id + 12 + 4 * k, w[6 + k]);              /* initialize */
            gm_set_u32(id + 24 + 4 * k, w[3 + k]);              /* execute */
            gm_set_u32(id + 36 + 4 * k, w[k]);                  /* finalize */
        }
        R(3) = id; R(4) = GC_STATE_DTOR; R(5) = id - 16; BL(ra_reg[i], __register_global_object_802DC780);
    }
}

/* ================================================================== a damped swing (by use) */
/* 0x800D80B0: (by use) spring, friction, limit, position, speed, stop */
static void swg_set(GM_CTX) {
    STFS(R(3) + SWG_SPRING, 1);
    STFS(R(3) + SWG_FRICTION, 2);
    STFS(R(3) + SWG_MAX, 3);
    STFS(R(3) + SWG_POS, 4);
    STFS(R(3) + SWG_SPEED, 5);
    STFS(R(3) + SWG_STOP, 6);
}

/* 0x800D80D0: (by use) back to 0: the spring, the friction, the stop */
static void swg_execute(GM_CTX) {
    LFS(1, R(3) + SWG_POS);
    LFS(0, R(3) + SWG_SPRING);
    LFS(3, R(3) + SWG_SPEED);
    FS(0, F(1) * F(0));
    LFS(2, F_0_SWG);
    FS(3, F(3) - F(0));
    if (!FLT(F(3), F(2))) {
        LFS(0, R(3) + SWG_FRICTION);
        FS(3, F(3) - F(0));
        if (FLE(F(3), F(2))) {
            FMR(3, 2);
        }
    } else {
        LFS(0, R(3) + SWG_FRICTION);
        FS(3, F(3) + F(0));
        if (FGE(F(3), F(2))) {
            FMR(3, 2);
        }
    }
    LFS(0, R(3) + SWG_MAX);
    if (FGE(F(3), F(0))) {
        FMR(3, 0);
    } else {
        FNEG(0, 0);
        if (FLE(F(3), F(0))) {
            FMR(3, 0);
        }
    }
    LFS(2, R(3) + SWG_STOP);
    FNEG(0, 2);
    if (!FGE(F(3), F(0)) || !FLE(F(3), F(2))) {
        FS(1, F(1) + F(3));
    } else {
        LFS(0, F_0_SWG);
        if (!FLT(F(1), F(0))) {
            FS(1, F(1) - F(2));
            if (FLE(F(1), F(0))) {
                FMR(1, 0);
                FMR(3, 0);
            }
        } else {
            FS(1, F(1) + F(2));
            if (FGE(F(1), F(0))) {
                FMR(1, 0);
                FMR(3, 0);
            }
        }
    }
    STFS(R(3) + SWG_POS, 1);
    STFS(R(3) + SWG_SPEED, 3);
}

/* 0x800D81D0: (by use) push it */
static void swg_add(GM_CTX) {
    LFS(0, R(3) + SWG_SPEED);
    FS(0, F(0) + F(1));
    STFS(R(3) + SWG_SPEED, 0);
}

/* ================================================================== dPropelParts_c, the propeller */
/* 0x800D81E0: dPropelParts_c::dPropelParts_c */
static void prp_ctor(GM_CTX) {
    I2_FN(0x800D81E0u);
    LFS(0, F_1_PRP);
    R(5) = VT_PROPEL_PARTS;
    R(0) = gm_u32(PROPEL_IDLE_SPEED);
    R(4) = 4;
    NV_R(31, 0);
    NV_R(30, R(3) + PRP_EFFECT);
    NV_R(29, R(3));
    gm_set_u32(R(3) + PRP_VTABLE, R(5));
    gm_set_u32(R(3) + PRP_OWNER, R(31));
    gm_set_u32(R(3) + PRP_MODE, R(4));
    gm_set_u16(R(3) + PRP_ROLL_SPEED, (uint16_t)R(0));
    STFS(R(3) + PRP_SCALE, 0);
    R(3) = R(30); BL(0x800D8234u, hle___ct__Q23EGG6EffectFv);
    LFS(0, F_0_5_PRP);
    R(3) = VT_LEVEL_EFFECT;
    gm_set_u32(R(30), R(3));
    R(3) = R(29);
    gm_set_u32(R(30) + 276, R(31));
    gm_set_u32(R(30) + 280, R(31));
    gm_set_u8(R(30) + 284, (uint8_t)R(31));
    gm_set_u8(R(30) + 285, (uint8_t)R(31));
    gm_set_u32(R(30) + 288, R(31));
    gm_set_u32(R(30) + 292, R(31));
    STFS(R(29) + PRP_EF_SCALE, 0);
}

/* 0x800D8280: dPropelParts_c::create(owner) */
static void prp_create(GM_CTX) {
    if (CMPS(R(4), 0) != 0) {
        gm_set_u32(R(3) + PRP_OWNER, R(4));
        gm_set_u32(R(4) + 904, R(3));
    }
    R(0) = 4;
    gm_set_u32(R(3) + PRP_MODE, R(0));
}

/* 0x800D82A0: dPropelParts_c::update(matrix): the roll speed and the scale of the mode */
static void prp_update(GM_CTX) {
    I2_FN(0x800D82A0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + PRP_MODE);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0x4000u; R(5) = 2048; R(3) = R(3) + PRP_ROLL_SPEED; BL(0x800D8304u, hle_fn_8015F340);
        LFS(1, F_1_4_PRP);
        R(3) = R(30) + PRP_SCALE;
        LFS(2, F_0_1);
        BL(0x800D8314u, hle_fn_8015F470);
        LFS(1, F_1_PRP);
        R(3) = R(30) + PRP_EF_SCALE;
        LFS(2, F_0_02);
        BL(0x800D8324u, hle_fn_8015F470);
    } else if (CMPS(R(0), 1) == 0) {
        R(4) = 0x2000u; R(5) = 256; R(3) = R(3) + PRP_ROLL_SPEED; BL(0x800D8338u, hle_fn_8015F340);
        LFS(1, F_1_PRP);
        R(3) = R(30) + PRP_SCALE;
        LFS(2, F_0_02);
        BL(0x800D8348u, hle_fn_8015F470);
        LFS(1, F_0_35);
        R(3) = R(30) + PRP_EF_SCALE;
        LFS(2, F_0_02);
        BL(0x800D8358u, hle_fn_8015F470);
    } else if (CMPS(R(0), 2) == 0) {
        R(4) = 0x4000u; R(5) = 2048; R(3) = R(3) + PRP_ROLL_SPEED; BL(0x800D836Cu, hle_fn_8015F340);
        LFS(1, F_1_4_PRP);
        R(3) = R(30) + PRP_SCALE;
        LFS(2, F_0_1);
        BL(0x800D837Cu, hle_fn_8015F470);
        LFS(1, F_0_5_PRP);
        R(3) = R(30) + PRP_EF_SCALE;
        LFS(2, F_0_02);
        BL(0x800D838Cu, hle_fn_8015F470);
    } else if (CMPS(R(0), 3) == 0) {
        LFS(1, F_1_PRP);
        R(0) = 0;
        LFS(0, F_0_5_PRP);
        gm_set_u16(R(3) + PRP_ROLL_SPEED, (uint16_t)R(0));
        STFS(R(3) + PRP_SCALE, 1);
        STFS(R(3) + PRP_EF_SCALE, 0);
    } else if (CMPS(R(0), 4) == 0) {
        R(0) = gm_u32(PROPEL_IDLE_SPEED);
        R(5) = 128; R(3) = R(3) + PRP_ROLL_SPEED; R(4) = (uint32_t)(int32_t)(int16_t)R(0); BL(0x800D83C0u, hle_fn_8015F340);
        LFS(1, F_1_PRP);
        LFS(0, F_0_5_PRP);
        STFS(R(30) + PRP_SCALE, 1);
        STFS(R(30) + PRP_EF_SCALE, 0);
    } else if (CMPS(R(0), 5) == 0) {
        R(4) = 0x4000u; R(5) = 2048; R(3) = R(3) + PRP_ROLL_SPEED; BL(0x800D83E4u, hle_fn_8015F340);
        LFS(1, F_1_PRP);
        LFS(0, F_0_5_PRP);
        STFS(R(30) + PRP_SCALE, 1);
        STFS(R(30) + PRP_EF_SCALE, 0);
    }
    R(3) = R(30); R(4) = R(31); BL(0x800D8400u, hle_fn_800D8420);
}

/* 0x800D8420: (by use) the wind effect (modes 0-2) */
static void prp_effect(GM_CTX) {
    I2_FN(0x800D8420u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + PRP_MODE);
    if (CMPU(R(0), 2) > 0) return;
    R(3) = R(4); R(4) = sp + 20; BL(0x800D844Cu, hle_fn_8016F130);
    LFS(0, R(31) + PRP_EF_SCALE);
    FILLF(sp + 8, 0, 3);
    R(3) = gm_u32(R(31) + PRP_OWNER);
    if (CMPS(R(3), 0) == 0 || (R(0) = gm_u8(R(3) + AC_PLAYER_KIND), CMPU(R(0), 1) != 0)) {
        R(3) = R(31) + PRP_EFFECT;
        R(6) = sp + 20; R(4) = STR_SPINJUMP; R(8) = sp + 8; R(5) = 0; R(7) = 0; VCALL(0x800D84DCu, R(31), PRP_EFFECT, 160);
    } else {
        VCALL(0x800D8484u, R(3), AC_VTABLE, VT_AC_PLAYER_NO);
        R(0) = gm_u8(R(3));
        R(4) = R(31) + PRP_EFFECT;
        R(7) = sp + 20;
        R(3) = (uint32_t)(int32_t)(int8_t)R(0);
        R(5) = STR_SPINJUMP;
        R(9) = sp + 8;
        R(6) = 0;
        R(8) = 0; BL(0x800D84ACu, hle_createPlayerEffect__3dEfFiPQ23mEf13levelEffect_cPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    }
}

/* 0x800D84F0: dPropelParts_c::isMode(mode) */
static void prp_isMode(GM_CTX) {
    R(0) = gm_u32(R(3) + PRP_MODE);
    R(0) = R(4) - R(0);
    R(0) = cntlzw(R(0));
    R(3) = R(0) >> 5;
}

/* 0x800D8510: dPropelParts_c::finalizePropelFly(brake) */
static void prp_finalizePropelFly(GM_CTX) {
    R(0) = (uint32_t)(int32_t)gm_s16(R(3) + PRP_ROLL_SPEED);
    R(0) = R(0) - R(4);
    gm_set_u16(R(3) + PRP_ROLL_SPEED, (uint16_t)R(0));
    R(0) = (uint32_t)(int32_t)(int16_t)R(0);
    if (CMPS(R(0), 0) < 0) {
        R(0) = 0;
        gm_set_u16(R(3) + PRP_ROLL_SPEED, (uint16_t)R(0));
    }
    R(0) = 4;
    gm_set_u32(R(3) + PRP_MODE, R(0));
}

/* 0x800D8540: dPropelParts_c::~dPropelParts_c (deleting) */
static void prp_dtor(GM_CTX) {
    I2_FN(0x800D8540u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CMPS(R(3), 0) != 0) {
        ADDIC(31, 3, 20);
        if (CMPS(R(31), 0) != 0 &&
            (R(3) = R(31), R(4) = VT_LEVEL_EFFECT, gm_set_u32(R(31), R(4)), BL(0x800D8584u, hle_cleanup__Q23mEf13levelEffect_cFv), CMPS(R(31), 0) != 0)) {
            R(3) = R(31); R(4) = 0; BL(0x800D8598u, hle___dt__Q23EGG6EffectFv);
        }
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29); BL(0x800D85A8u, hle___dl__FPv);
        }
    }
    R(3) = R(29);
}

/* ================================================================== the P switches' timers (by use: 0x8042A000) */
/* 0x800D85D0: (by use) the constructor */
static void psw_ctor(GM_CTX) {
    R(4) = VT_PSW_MNG;
    gm_set_u32(R(3) + PSW_VTABLE, R(4));
    gm_set_u32(PSW_MNG_P, R(3));
}

/* 0x800D85F0: (by use) the destructor (deleting) */
static void psw_dtor(GM_CTX) {
    I2_FN(0x800D85F0u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(0) = 0;
        gm_set_u32(PSW_MNG_P, R(0));
        if (CMPS(R(4), 0) > 0) {
            BL(0x800D8620u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x800D8640: (by use) what dBgParameter_c kept */
static void psw_load(GM_CTX) {
    R(5) = gm_u32(BG_PARAM_P);
    R(0) = gm_u32(R(5) + BP_PSW_ON);
    gm_set_u32(R(3) + PSW_ON, R(0));
    R(4) = gm_u32(R(5) + BP_PSW_TIMER);
    R(0) = gm_u32(R(5) + BP_PSW_TIMER_1);
    gm_set_u32(R(3) + PSW_TIMER_1, R(0));
    gm_set_u32(R(3) + PSW_TIMER, R(4));
    R(0) = gm_u32(R(5) + BP_PSW_TIMER_2);
    gm_set_u32(R(3) + PSW_TIMER_2, R(0));
}

/* 0x800D8670: (by use) */
static void psw_execute(GM_CTX) {
    hle_fn_800D8680(ctx, base);
}

/* 0x800D8680: (by use) each running switch: the ticking once a second (faster near the end), the end */
static void psw_count(GM_CTX) {
    I2_FN(0x800D8680u);
    NV_R(31, 0x88890000u);
    NV_R(30, 0);
    NV_R(28, R(3));
    for (;;) {
        R(3) = R(28); R(4) = R(30); BL(0x800D86B4u, hle_fn_800D87B0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(28); R(4) = R(30); BL(0x800D86C8u, hle_fn_800D87F0);
            NV_R(29, R(3));
            if (CMPS(R(3), 0) != 0) {
                NV_R(29, R(3) - 1);
            }
            R(0) = 0x88888889u;
            R(0) = (uint32_t)(((uint64_t)R(0) * R(29)) >> 32);
            R(0) = R(0) >> 5;
            R(0) = (uint32_t)((int32_t)R(0) * 60);
            R(0) = R(29) - R(0);
            if (CMPS(R(0), 0) == 0) {
                if (CMPU(R(29), 180) > 0) {
                    R(3) = gm_u32(SND_AUDIO_MGR_P);
                    R(4) = 170; R(5) = 1; BL(0x800D8708u, hle_startSystemSe__11SndAudioMgrFUiUl);
                } else if (CMPS(R(29), 0) != 0) {
                    R(3) = gm_u32(SND_AUDIO_MGR_P);
                    R(4) = 171; R(5) = 1; BL(0x800D8724u, hle_startSystemSe__11SndAudioMgrFUiUl);
                }
            }
            if (CMPS(R(29), 0) == 0) {
                R(3) = gm_u32(SND_SCENE_MGR_P); R(4) = 8; BL(0x800D8738u, hle_fn_8019be60__11SndSceneMgrFi);
                R(3) = R(28); R(4) = R(30); BL(0x800D8744u, hle_fn_800D8820);
            }
            R(3) = R(28); R(4) = R(30); R(5) = R(29); BL(0x800D8754u, hle_fn_800D8840);
        }
        NV_R(30, R(30) + 1);
        if (CMPS(R(30), 3) >= 0) return;
        GM_LOOP();
    }
}

/* 0x800D8780: (by use) ... into dBgParameter_c */
static void psw_save(GM_CTX) {
    R(5) = gm_u32(BG_PARAM_P);
    R(0) = gm_u32(R(3) + PSW_ON);
    gm_set_u32(R(5) + BP_PSW_ON, R(0));
    R(0) = gm_u32(R(3) + PSW_TIMER_1);
    R(4) = gm_u32(R(3) + PSW_TIMER);
    gm_set_u32(R(5) + BP_PSW_TIMER, R(4));
    gm_set_u32(R(5) + BP_PSW_TIMER_1, R(0));
    R(0) = gm_u32(R(3) + PSW_TIMER_2);
    gm_set_u32(R(5) + BP_PSW_TIMER_2, R(0));
}

/* 0x800D87B0: (by use) is switch n on */
static void psw_isOn(GM_CTX) {
    R(0) = 1;
    R(3) = gm_u32(R(3) + PSW_ON);
    R(0) = SLW(R(0), R(4));
    R(3) = R(3) & R(0);
}

/* 0x800D87D0: (by use) */
static void psw_isAnyOn(GM_CTX) {
    R(3) = gm_u32(R(3) + PSW_ON);
    R(0) = 0u - R(3);
    R(0) = R(0) | R(3);
    R(3) = R(0) >> 31;
}

/* 0x800D87F0: (by use) */
static void psw_getTimer(GM_CTX) {
    R(0) = R(4) << 2;
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + PSW_TIMER);
}

/* 0x800D8800: (by use) start(n, frames) */
static void psw_start(GM_CTX) {
    R(0) = 1;
    R(6) = gm_u32(R(3) + PSW_ON);
    R(0) = SLW(R(0), R(4));
    R(0) = R(6) | R(0);
    gm_set_u32(R(3) + PSW_ON, R(0));
    hle_fn_800D8840(ctx, base);
}

/* 0x800D8820: (by use) */
static void psw_stop(GM_CTX) {
    R(0) = 1;
    R(5) = gm_u32(R(3) + PSW_ON);
    R(0) = SLW(R(0), R(4));
    R(0) = R(5) & ~R(0);
    gm_set_u32(R(3) + PSW_ON, R(0));
}

/* 0x800D8840: (by use) */
static void psw_setTimer(GM_CTX) {
    R(0) = R(4) << 2;
    R(3) = R(3) + R(0);
    gm_set_u32(R(3) + PSW_TIMER, R(5));
}

/* ================================================================== dQuake_c, the screen shake and the rumble */
/* 0x800D8850: (by use) the long quake: type, what (1 the screen, 2 player n's rumble) */
static void qk_setQuake(GM_CTX) {
    I2_FN(0x800D8850u);
    R(0) = R(6) & 0x2u;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    NV_R(28, R(6));
    if (CMPS(R(0), 0) != 0 && (R(0) = R(4) & 0xFFu, CMPU(R(0), 3) <= 0)) {
        R(0) = (uint32_t)(int32_t)(int8_t)R(4);
        R(3) = gm_u32(REMOCON_P);
        R(0) = R(0) << 2;
        R(3) = R(3) + R(0);
        R(3) = gm_u32(R(3) + RM_CONNECT);
        R(0) = R(5) << 2;
        R(4) = QUAKE_RUMBLES;
        R(5) = gm_u32(R(4) + R(0));
        R(0) = gm_u8(R(3) + RC_RUMBLE);
        R(4) = gm_u32(R(5) + 4);
        LFS(1, R(5));
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u32(R(3) + RC_CHANNEL);
            R(3) = PAD_CORES;
            R(5) = R(7);
            R(0) = R(0) << 2;
            R(3) = gm_u32(R(3) + R(0)); BL(0x800D88E4u, hle_fn_802BC9A0);
        }
    }
    R(0) = R(28) & 0x1u;
    if (CMPS(R(0), 0) != 0) {
        R(0) = R(31) << 2;
        R(3) = QUAKE_DATA;
        LFS(0, F_2_QK);
        R(3) = gm_u32(R(3) + R(0));
        R(0) = 1;
        LFS(1, R(3));
        STFS(R(29) + QK_SPEED2, 1);
        LFS(1, R(3) + 4);
        STFS(R(29) + QK_RESULT2, 1);
        FS(0, F(1) * F(0));
        COPYF(1, R(29) + QK_MULT2, R(3) + 8, 3);
        STFS(R(29) + QK_RESULT2, 0);
        gm_set_u8(R(29) + QK_ON, (uint8_t)R(0));
    }
    gm_set_u8(R(29) + QK_PLAYER, (uint8_t)R(30));
}

/* 0x800D8960: (by use) ... for every player */
static void qk_setQuakeAll(GM_CTX) {
    SAVEGPR_FN(0x800D8960u, 48);
    R(0) = R(5) & 0x2u;
    NV_R(30, R(3));
    NV_R(31, R(4));
    NV_R(23, R(5));
    NV_R(24, R(6));
    if (CMPS(R(0), 0) != 0) {
        NV_R(27, R(4) << 2);
        NV_R(25, 0);
        NV_R(28, QUAKE_RUMBLES);
        NV_R(29, PAD_CORES);
        NV_R(26, 0);
        for (;;) {
            R(3) = R(25); BL(0x800D89B0u, hle_fn_800610E0);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u32(REMOCON_P);
                R(5) = gm_u32(R(28) + R(27));
                R(3) = R(0) + R(26);
                R(3) = gm_u32(R(3) + RM_CONNECT);
                R(4) = gm_u32(R(5) + 4);
                R(0) = gm_u8(R(3) + RC_RUMBLE);
                LFS(1, R(5));
                if (CMPS(R(0), 0) != 0) {
                    R(0) = gm_u32(R(3) + RC_CHANNEL);
                    R(5) = R(24);
                    R(0) = R(0) << 2;
                    R(3) = gm_u32(R(29) + R(0)); BL(0x800D89F0u, hle_fn_802BC9A0);
                }
            }
            NV_R(25, R(25) + 1);
            NV_R(26, R(26) + 4);
            if (CMPS(R(25), 4) >= 0) break;
            GM_LOOP();
        }
    }
    R(0) = R(23) & 0x1u;
    if (CMPS(R(0), 0) != 0) {
        R(0) = R(31) << 2;
        R(3) = QUAKE_DATA;
        LFS(0, F_2_QK);
        R(3) = gm_u32(R(3) + R(0));
        R(0) = 1;
        LFS(1, R(3));
        STFS(R(30) + QK_SPEED2, 1);
        LFS(1, R(3) + 4);
        STFS(R(30) + QK_RESULT2, 1);
        FS(0, F(1) * F(0));
        COPYF(1, R(30) + QK_MULT2, R(3) + 8, 3);
        STFS(R(30) + QK_RESULT2, 0);
        gm_set_u8(R(30) + QK_ON, (uint8_t)R(0));
    }
    R(0) = (uint32_t)-1;
    gm_set_u8(R(30) + QK_PLAYER, (uint8_t)R(0));
}

/* 0x800D8A80: (by use) ... and its end */
static void qk_stopQuake(GM_CTX) {
    I2_FN(0x800D8A80u);
    LFS(0, F_0_QK);
    NV_R(31, PAD_CORES);
    NV_R(30, 0);
    NV_R(29, 0);
    STFS(R(3) + QK_SPEED2, 0);
    for (;;) {
        R(0) = gm_u32(REMOCON_P);
        R(3) = R(0) + R(30);
        R(3) = gm_u32(R(3) + RM_CONNECT);
        R(0) = gm_u32(R(3) + RC_CHANNEL);
        R(0) = R(0) << 2;
        R(3) = gm_u32(R(31) + R(0)); BL(0x800D8ACCu, hle_fn_802BC9C0);
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 4);
        if (CMPS(R(29), 4) >= 0) return;
        GM_LOOP();
    }
}

/* 0x800D8B00: dQuake_c::startShock(player, type, what, flags, flag) */
static void qk_startShock(GM_CTX) {
    SAVEGPR_FN(0x800D8B00u, 32);
    R(0) = R(6) & 0x2u;
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(30, R(6));
    NV_R(31, R(7));
    if (CMPS(R(0), 0) != 0) {
        R(6) = R(31);
        R(7) = R(8);
        R(4) = (uint32_t)(int32_t)(int8_t)R(4); BL(0x800D8B40u, hle_shockMotor__8dQuake_cFScQ28dQuake_c12TYPE_SHOCK_eib);
    }
    R(0) = R(30) & 0x1u;
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(27); R(5) = R(29); R(6) = R(31); R(4) = (uint32_t)(int32_t)(int8_t)R(28); BL(0x800D8B5Cu, hle_fn_800D8E40);
    }
    R(0) = R(31) & 0x2u;
    if (CMPS(R(0), 0) != 0) {
        R(3) = gm_u32(ENEMYMNG_P); BL(0x800D8B6Cu, hle_fn_800A7BF0);
        R(0) = 4;
        gm_set_u32(R(27) + QK_POW, R(0));
    }
    R(0) = R(31) & 0x4u;
    if (CMPS(R(0), 0) != 0) {
        R(3) = gm_u32(ENEMYMNG_P); BL(0x800D8B84u, hle_fn_800A7BF0);
        R(0) = 4;
        gm_set_u32(R(27) + QK_MPGP, R(0));
    }
}

/* 0x800D8BB0: dQuake_c::shockMotor: a player's rumble */
static void qk_shockMotor(GM_CTX) {
    I2_FN(0x800D8BB0u);
    R(0) = R(4) & 0xFFu;
    NV_R(31, R(3));
    NV_R(30, R(6));
    NV_R(29, R(4));
    if (CMPU(R(0), 3) <= 0) {
        R(0) = (uint32_t)(int32_t)(int8_t)R(4);
        R(3) = gm_u32(REMOCON_P);
        R(0) = R(0) << 2;
        R(3) = R(3) + R(0);
        R(3) = gm_u32(R(3) + RM_CONNECT);
        R(0) = R(5) << 2;
        R(4) = SHOCK_RUMBLES;
        R(5) = gm_u32(R(4) + R(0));
        R(0) = gm_u8(R(3) + RC_RUMBLE);
        R(4) = gm_u32(R(5) + 4);
        LFS(1, R(5));
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u32(R(3) + RC_CHANNEL);
            R(3) = PAD_CORES;
            R(5) = R(7);
            R(0) = R(0) << 2;
            R(3) = gm_u32(R(3) + R(0)); BL(0x800D8C34u, hle_fn_802BC9A0);
        }
    }
    R(0) = gm_u32(R(31) + QK_FLAGS);
    gm_set_u8(R(31) + QK_PLAYER, (uint8_t)R(29));
    R(0) = R(0) | R(30);
    gm_set_u32(R(31) + QK_FLAGS, R(0));
}

/* 0x800D8C60: dQuake_c::startShockAll */
static void qk_startShockAll(GM_CTX) {
    SAVEGPR_FN(0x800D8C60u, 32);
    R(0) = R(5) & 0x2u;
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(28, R(5));
    NV_R(29, R(6));
    NV_R(30, R(7));
    if (CMPS(R(0), 0) != 0) {
        NV_R(31, 0);
        for (;;) {
            R(3) = R(31); BL(0x800D8C9Cu, hle_fn_800610E0);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(26);
                R(5) = R(27);
                R(6) = R(29);
                R(7) = R(30);
                R(4) = (uint32_t)(int32_t)(int8_t)R(31);
                BL(0x800D8CBCu, hle_shockMotor__8dQuake_cFScQ28dQuake_c12TYPE_SHOCK_eib);
            }
            NV_R(31, R(31) + 1);
            if (CMPS(R(31), 4) >= 0) break;
            GM_LOOP();
        }
    }
    R(0) = R(28) & 0x1u;
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(26); R(5) = R(27); R(6) = R(29); R(4) = (uint32_t)-1; BL(0x800D8CE4u, hle_fn_800D8E40);
    }
    R(0) = R(29) & 0x2u;
    if (CMPS(R(0), 0) != 0) {
        R(3) = gm_u32(ENEMYMNG_P); BL(0x800D8CF4u, hle_fn_800A7BF0);
        R(0) = 4;
        gm_set_u32(R(26) + QK_POW, R(0));
    }
    R(0) = R(29) & 0x4u;
    if (CMPS(R(0), 0) != 0) {
        R(3) = gm_u32(ENEMYMNG_P); BL(0x800D8D0Cu, hle_fn_800A7BF0);
        R(0) = 4;
        gm_set_u32(R(26) + QK_MPGP, R(0));
    }
}

/* 0x800D8D30: (by use) a rumble pattern (player -1: all) */
static void qk_startPattern(GM_CTX) {
    SAVEGPR_FN(0x800D8D30u, 48);
    R(0) = (uint32_t)(int32_t)(int8_t)R(4);
    NV_R(28, R(3));
    NV_R(29, R(4));
    NV_R(30, R(6));
    NV_R(31, R(7));
    if (CMPS(R(0), 0) >= 0) {
        R(3) = gm_u32(REMOCON_P);
        R(0) = R(0) << 2;
        R(5) = R(5) << 2;
        R(4) = RUMBLE_PATTERNS;
        R(3) = R(3) + R(0);
        R(4) = gm_u32(R(4) + R(5));
        R(3) = gm_u32(R(3) + RM_CONNECT);
        R(5) = gm_u32(R(4));
        R(0) = gm_u8(R(3) + RC_RUMBLE);
        R(4) = gm_u32(R(4) + 4);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u32(R(3) + RC_CHANNEL);
            R(3) = PAD_CORES;
            R(6) = R(31);
            R(0) = R(0) << 2;
            R(3) = gm_u32(R(3) + R(0)); BL(0x800D8E0Cu, hle_startPatternRumble__Q23EGG14CoreControllerFPCcib);
        }
    } else {
        NV_R(25, R(5) << 2);
        NV_R(27, PAD_CORES);
        NV_R(23, 0);
        NV_R(24, 0);
        NV_R(26, RUMBLE_PATTERNS);
        for (;;) {
            R(0) = gm_u32(REMOCON_P);
            R(4) = gm_u32(R(26) + R(25));
            R(3) = R(0) + R(24);
            R(3) = gm_u32(R(3) + RM_CONNECT);
            R(5) = gm_u32(R(4));
            R(0) = gm_u8(R(3) + RC_RUMBLE);
            R(4) = gm_u32(R(4) + 4);
            if (CMPS(R(0), 0) != 0) {
                R(0) = gm_u32(R(3) + RC_CHANNEL);
                R(6) = R(31);
                R(0) = R(0) << 2;
                R(3) = gm_u32(R(27) + R(0)); BL(0x800D8DACu, hle_startPatternRumble__Q23EGG14CoreControllerFPCcib);
            }
            NV_R(23, R(23) + 1);
            NV_R(24, R(24) + 4);
            if (CMPS(R(23), 4) >= 0) break;
            GM_LOOP();
        }
    }
    R(0) = gm_u32(R(28) + QK_FLAGS);
    gm_set_u8(R(28) + QK_PLAYER, (uint8_t)R(29));
    R(0) = R(0) | R(30);
    gm_set_u32(R(28) + QK_FLAGS, R(0));
}

/* 0x800D8E40: (by use) the screen's shock */
static void qk_shockScreen(GM_CTX) {
    R(0) = gm_u32(R(3) + QK_FLAGS);
    R(8) = R(5) << 2;
    LFS(0, F_2_QK);
    R(5) = R(0) | R(6);
    R(7) = SHOCK_DATA;
    R(6) = gm_u32(R(7) + R(8));
    R(0) = 1;
    LFS(1, R(6));
    STFS(R(3) + QK_SPEED, 1);
    LFS(1, R(6) + 4);
    STFS(R(3) + QK_RESULT, 1);
    FS(0, F(1) * F(0));
    COPYF(1, R(3) + QK_MULT, R(6) + 8, 3);
    STFS(R(3) + QK_RESULT, 0);
    gm_set_u8(R(3) + QK_PLAYER, (uint8_t)R(4));
    gm_set_u32(R(3) + QK_FLAGS, R(5));
    gm_set_u8(R(3) + QK_ON, (uint8_t)R(0));
}

/* 0x800D8EA0: (by use) the two motions into the screen's offset, the POW's and the Mini-Game's lengths */
static void qk_execute(GM_CTX) {
    I2_FN(0x800D8EA0u);
    const gptr sp = gm_frame_sp;
    LFS(1, F_0_QK);
    NV_R(31, R(3));
    LFS(0, R(3) + QK_RESULT2);
    STFS(sp + 8, 1);
    STFS(sp + 12, 1);
    if (!FEQ(F(0), F(1))) {
        R(3) = 5; BL(0x800D8ED8u, hle_rndInt__8dGameComFUl);
        LFS(1, R(31) + QK_SPEED2);
        NV_R(30, R(3));
        LFS(2, R(31) + QK_MULT2);
        R(3) = R(31) + QK_RESULT2;
        LFS(3, R(31) + QK_ACCEL2);
        LFS(4, R(31) + QK_MIN2);
        BL(0x800D8EF4u, hle_fn_8015F140);
        LFS(2, F_0_QK);
        if (FEQ(F(1), F(2)) && (LFS(0, R(31) + QK_SPEED2), FEQ(F(0), F(2)))) {
            R(0) = 0;
            STFS(sp + 8, 2);
            STFS(sp + 12, 2);
            gm_set_u32(R(31) + QK_FLAGS, R(0));
            gm_set_u8(R(31) + QK_ON, (uint8_t)R(0));
        } else {
            R(0) = gm_u32(R(31) + QK_MODE);
            R(4) = R(30) << 3;
            LFS(3, R(31) + QK_RESULT2);
            R(3) = QUAKE_DIRS;
            LFS(1, F_0_5_QK);
            LFS(0, R(3) + R(4));
            R(3) = R(3) + R(4);
            LFS(2, R(3) + 4);
            R(0) = R(0) & 0x4u;
            FS(0, F(3) * F(0));
            FS(2, F(3) * F(2));
            FS(0, F(0) * F(1));
            STFS(sp + 12, 2);
            STFS(sp + 8, 0);
            if (CMPS(R(0), 0) != 0) {
                FS(0, F(0) * F(1));
                STFS(sp + 8, 0);
            }
        }
    }
    LFS(1, R(31) + QK_RESULT);
    LFS(0, F_0_QK);
    if (!FEQ(F(1), F(0))) {
        R(3) = 5; BL(0x800D8F84u, hle_rndInt__8dGameComFUl);
        LFS(1, R(31) + QK_SPEED);
        NV_R(30, R(3));
        LFS(2, R(31) + QK_MULT);
        R(3) = R(31) + QK_RESULT;
        LFS(3, R(31) + QK_ACCEL);
        LFS(4, R(31) + QK_MIN);
        BL(0x800D8FA0u, hle_fn_8015F140);
        LFS(2, F_0_QK);
        if (FEQ(F(1), F(2)) && (LFS(0, R(31) + QK_SPEED), FEQ(F(0), F(2)))) {
            R(0) = 0;
            STFS(sp + 8, 2);
            STFS(sp + 12, 2);
            gm_set_u32(R(31) + QK_FLAGS, R(0));
            gm_set_u8(R(31) + QK_ON, (uint8_t)R(0));
        } else {
            R(0) = gm_u32(R(31) + QK_MODE);
            R(4) = R(30) << 3;
            LFS(2, R(31) + QK_RESULT);
            R(3) = QUAKE_DIRS;
            LFS(3, sp + 8);
            LFS(1, R(3) + R(4));
            R(3) = R(3) + R(4);
            LFS(0, R(3) + 4);
            R(0) = R(0) & 0x4u;
            FS(4, F(2) * F(1));
            LFS(1, F_0_5_QK);
            FS(2, F(2) * F(0));
            LFS(0, sp + 12);
            FS(3, F(3) + F(4));
            FS(2, F(0) + F(2));
            FS(0, F(3) * F(1));
            STFS(sp + 12, 2);
            STFS(sp + 8, 0);
            if (CMPS(R(0), 0) != 0) {
                FS(0, F(0) * F(1));
                STFS(sp + 8, 0);
            }
        }
    }
    R(4) = gm_u32(R(31) + QK_POW);
    if (CMPS(R(4), 0) > 0 &&
        (R(0) = gm_u32(R(31) + QK_FLAGS), R(3) = R(0) | QF_POW, gm_set_u32(R(31) + QK_FLAGS, R(3)), R(0) = gm_u8(EXEC_STOP), R(0) = R(0) & 0x8u, CMPS(R(0), 0) == 0) &&
        (ADDIC(0, 4, (uint32_t)-1), gm_set_u32(R(31) + QK_POW, R(0)), CMPS(R(0), 0) == 0)) {
        R(0) = R(3) & 0xFFFFFFFDu;
        gm_set_u32(R(31) + QK_FLAGS, R(0));
    }
    R(4) = gm_u32(R(31) + QK_MPGP);
    if (CMPS(R(4), 0) > 0 &&
        (R(0) = gm_u32(R(31) + QK_FLAGS), R(3) = R(0) | QF_MPGP, gm_set_u32(R(31) + QK_FLAGS, R(3)), R(0) = gm_u8(EXEC_STOP), R(0) = R(0) & 0x8u, CMPS(R(0), 0) == 0) &&
        (ADDIC(0, 4, (uint32_t)-1), gm_set_u32(R(31) + QK_MPGP, R(0)), CMPS(R(0), 0) == 0)) {
        R(0) = R(3) & 0xFFFFFFFBu;
        gm_set_u32(R(31) + QK_FLAGS, R(0));
    }
    LFS(1, sp + 8);
    LFS(0, sp + 12);
    STFS(R(31) + QK_SCREEN_X, 1);
    STFS(R(31) + QK_SCREEN_Y, 0);
}

/* ================================================================== daPlyIce_c (PLAYER_ICE), the ice around a frozen player */
/* 0x8014A6F0: daPlyIce_c's build function: new daPlyIce_c (with its eight effects) */
static void ice_classInit(GM_CTX) {
    SAVEGPR_FN(0x8014A6F0u, 32);
    R(3) = 3440; BL(0x8014A70Cu, hle_AllocateMemoryBlock);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0) {
        BL(0x8014A71Cu, hle___ct__13dStageActor_cFv);
        R(3) = R(31) + ICE_HEAP;
        R(4) = VT_PLY_ICE;
        gm_set_u32(R(31) + ICE_VTABLE, R(4));
        BL(0x8014A730u, hle___ct__16dHeapAllocator_cFv);
        NV_R(29, 0);
        gm_set_u32(R(31) + ICE_RES_FILE, R(29));
        R(3) = R(31) + ICE_MDL; BL(0x8014A740u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(31) + ICE_RES_ANM, R(29));
        R(3) = VT_BANM;
        gm_set_u32(R(31) + ICE_TEX_SRT, R(3));
        R(3) = R(31) + ICE_1028;
        gm_set_u32(R(31) + ICE_1020, R(29));
        gm_set_u32(R(31) + ICE_1024, R(29));
        BL(0x8014A760u, hle___ct__12mAllocator_cFv);
        R(3) = VT_ANM_TEX_SRT;
        gm_set_u32(R(31) + ICE_TEX_SRT, R(3));
        R(3) = R(31) + ICE_BG_CTR;
        gm_set_u32(R(31) + ICE_1056, R(29));
        BL(0x8014A778u, hle___ct__9dBg_ctr_cFv);
        gm_set_u32(R(31) + ICE_EF_MNG, R(29));
        /* the effects: vtable, scale (1, 1, 1), an EGG::Effect (the second: a level effect); the eighth has none */
        static const gptr vts[7] = { VT_ICE_EF_0, VT_ICE_EF_1, VT_ICE_EF_2, VT_ICE_EF_3, VT_ICE_EF_4, VT_ICE_EF_5, VT_ICE_EF_6 };
        static const uint32_t ras[7] = { 0x8014A7B0u, 0x8014A7E4u, 0x8014A830u, 0x8014A85Cu, 0x8014A888u, 0x8014A8B4u, 0x8014A8E0u };
        for (uint32_t k = 0; k < 7; k++) {                      /* (unrolled in the PowerPC code: no polls) */
            const gptr e = R(31) + ICE_EF_0 + ICE_EF_OFS(k);
            NV_R(k < 2 ? 28 : 27, e + 16);
            LFS(0, F_1_ICE);
            R(4) = vts[k];
            FILLF(e + 4, 0, 3);
            gm_set_u32(e, R(4));
            R(3) = e + 16; BL(ras[k], hle___ct__Q23EGG6EffectFv);
            if (k == 0) NV_R(30, VT_EFFECT);
            if (k != 1) { gm_set_u32(e + 16, R(30)); continue; }
            gm_set_u32(e + 16, VT_LEVEL_EFFECT);
            for (uint32_t a = 276; a <= 292; a += 4) if (a != 284) gm_set_u32(e + 16 + a, R(29));
            gm_set_u8(e + 16 + 284, 0); gm_set_u8(e + 16 + 285, 0);
        }
        LFS(0, F_1_ICE);
        R(9) = VT_ICE_EF_7;
        STFS(R(31) + ICE_3388, 0);
        R(8) = R(31) + ICE_EF_0;
        R(7) = R(31) + ICE_EF_1;
        R(6) = R(31) + ICE_EF_2;
        STFS(R(31) + ICE_3392, 0);
        R(5) = R(31) + ICE_EF_3;
        R(4) = R(31) + ICE_EF_4;
        R(3) = R(31) + ICE_EF_5;
        STFS(R(31) + ICE_3396, 0);
        R(0) = R(31) + ICE_EF_6;
        R(10) = R(31) + ICE_EF_7;
        gm_set_u32(R(31) + ICE_EF_7, R(9));
        gm_set_u32(R(31) + ICE_EF_OWNER, R(31));
        gm_set_u32(R(31) + ICE_EF_P, R(8));
        gm_set_u32(R(31) + ICE_3404, R(7));
        gm_set_u32(R(31) + ICE_3408, R(6));
        gm_set_u32(R(31) + ICE_3412, R(5));
        gm_set_u32(R(31) + ICE_3416, R(4));
        gm_set_u32(R(31) + ICE_3420, R(3));
        gm_set_u32(R(31) + ICE_3424, R(0));
        gm_set_u32(R(31) + ICE_3428, R(10));
    }
    R(3) = R(31);
}

/* 0x8014A960: daPlyIce_c::create */
static void ice_create(GM_CTX) {
    I2_FN(0x8014A960u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x8014A978u, hle_fn_8014AAF0);
    R(3) = R(31); BL(0x8014A980u, hle_GetObjectParent);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31); BL(0x8014A990u, hle_Delete__7fBase_cFv);
        R(3) = 1;
        return;
    }
    LFS(1, F_1_1);
    R(6) = HA(ICE_EXTENT);
    STFS(R(31) + ICE_SCALE, 1);
    R(10) = ICE_EXTENT;
    STFS(R(31) + ICE_SCALE_Y, 1);
    LFS(3, F_0_5_ICE);
    R(0) = 0;
    STFS(R(31) + ICE_SCALE_Z, 1);
    R(4) = R(31);
    LFS(0, F_M4_ICE);
    R(3) = R(31) + ICE_BG_CTR;
    LFS(7, ICE_EXTENT);
    R(5) = sp + 24;
    LFS(6, R(10) + 4);
    R(6) = sp + 16;
    LFS(5, R(10) + 8);
    FS(4, F(7) * F(1));
    FS(2, F(6) * F(1));
    LFS(1, F_0_ICE);
    STFS(R(31) + ICE_CENTER_X, 1);
    R(7) = ICE_RIDE_CB_F;
    FS(4, F(4) * F(3));
    FS(3, F(2) * F(3));
    STFS(R(31) + ICE_CENTER_Z, 1);
    R(8) = ICE_RIDE_CB_H;
    FNEG(1, 4);
    R(9) = ICE_RIDE_CB_W;
    FS(2, F(0) + F(3));
    FNEG(0, 3);
    STFS(sp + 48, 7);
    R(10) = 1;
    STFS(R(31) + ICE_CENTER_Y, 2);
    FS(3, F(3) + F(2));
    FS(0, F(0) + F(2));
    F(2) = frsp(F(1));
    STFS(sp + 16, 4);
    STFS(sp + 28, 3);
    STFS(sp + 24, 2);
    STFS(sp + 20, 0);
    R(11) = gm_u8(R(31) + ICE_LAYER);
    gm_set_u32(sp + 8, R(11));
    STFS(sp + 52, 6);
    STFS(sp + 56, 5);
    STFS(sp + 40, 1);
    STFS(sp + 44, 3);
    STFS(sp + 32, 4);
    STFS(sp + 36, 0);
    gm_set_u32(sp + 12, R(0));
    BL(0x8014AA68u, hle_fn_8007FAD0);
    R(0) = 1384;
    gm_set_u32(R(31) + ICE_BG_FLAGS, R(0));
    R(3) = R(31) + ICE_BG_CTR; BL(0x8014AA78u, hle_entry__9dBg_ctr_cFv);
    R(3) = R(31) + ICE_TEX_SRT; R(4) = 0; R(5) = 0; BL(0x8014AA88u, hle_setEntryByte34__Q23m3d11anmTexSrt_cFUci);
    LFS(1, F_1_ICE);
    R(3) = R(31) + ICE_MDL; R(4) = R(31) + ICE_TEX_SRT; BL(0x8014AA98u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(31) + ICE_EF_MNG; R(4) = 1; R(5) = 0; BL(0x8014AAA8u, hle_fn_800B80E0);
    R(3) = R(31) + ICE_EF_MNG; R(4) = 0; BL(0x8014AAB4u, hle_fn_800B8250);
    R(3) = R(31) + ICE_EF_MNG; R(4) = 1; BL(0x8014AAC0u, hle_fn_800B8250);
    LFS(0, F_180);
    R(3) = 1;
    FCTIWZ(0, 0);
    st64(base, sp + 64, FU(0));
    R(0) = gm_u32(sp + 68);
    gm_set_u32(R(31) + ICE_TIMER, R(0));
}

/* 0x8014AAF0: (by use) the model and its texture animation */
static void ice_createModel(GM_CTX) {
    I2_FN(0x8014AAF0u);
    const gptr sp = gm_frame_sp;
    R(4) = HA(GAME_HEAPS);
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + ICE_HEAP;
    R(5) = gm_u32(GAME_HEAPS);
    R(4) = (uint32_t)-1; BL(0x8014AB24u, hle_createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl);
    R(3) = gm_u32(RES_MNG_P);
    R(5) = STR_ICE_BRRES; R(4) = STR_ICE; R(3) = R(3) + 4; BL(0x8014AB3Cu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + ICE_RES_FILE, R(3));
    R(3) = R(30) + ICE_RES_FILE; R(4) = gm_u32(ICE_MDL_NAMES); BL(0x8014AB4Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(30) + ICE_MDL;
    R(4) = sp + 16;
    R(5) = R(30) + ICE_HEAP; R(6) = 32; R(7) = 1; R(8) = 0; BL(0x8014AB70u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + ICE_MDL; BL(0x8014AB78u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(4) = gm_u32(ICE_ANM_NAMES); R(3) = R(30) + ICE_RES_FILE; BL(0x8014AB84u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(30) + ICE_RES_ANM, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(30) + ICE_HEAP;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + ICE_TEX_SRT;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(31));
    BL(0x8014ABACu, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(0) = gm_u32(R(30) + ICE_RES_ANM);
    R(3) = R(30) + ICE_TEX_SRT;
    gm_set_u32(sp + 20, R(0));
    R(4) = R(30) + ICE_MDL;
    R(5) = sp + 20;
    R(6) = 0; R(7) = 0; BL(0x8014ABCCu, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(3) = R(30) + ICE_HEAP; BL(0x8014ABD4u, hle_adjustFrmHeap__16dHeapAllocator_cFv);
}

/* 0x8014ABF0: daPlyIce_c::(slot 56) (empty) */
static void ice_deleteReady(GM_CTX) { }

/* 0x8014AC00: daPlyIce_c::doDelete: 1 */
static void ice_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x8014AC10: (by use) shake with the player's shakes, break after three or at the end */
static void ice_shake(GM_CTX) {
    I2_FN(0x8014AC10u);
    const gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    BL(0x8014AC38u, hle_GetObjectParent);
    NV_R(30, R(3));
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(29); BL(0x8014AC4Cu, hle_Delete__7fBase_cFv);
        return;
    }
    R(5) = gm_u32(R(29) + ICE_TIMER);
    R(0) = 0x43300000u;
    gm_set_u32(sp + 24, R(0));
    R(4) = R(5) ^ 0x80000000u;
    FU(2) = ld64(base, D_INT_BIAS_ICE);
    gm_set_u32(sp + 28, R(4));
    LFS(0, F_30_ICE);
    FU(1) = ld64(base, sp + 24);
    LFS(31, F_0_ICE);
    FS(1, F(1) - F(2));
    if (FLT(F(1), F(0))) {
        LFS(31, F_1_ICE);
    } else {
        gm_set_u32(sp + 28, R(4));
        LFS(0, F_90);
        gm_set_u32(sp + 24, R(0));
        FU(1) = ld64(base, sp + 24);
        FS(1, F(1) - F(2));
        if (FLT(F(1), F(0))) {
            LFS(31, F_0_5_ICE);
        }
    }
    if (CMPS(R(5), 0) == 0) {
        R(3) = R(29); BL(0x8014ACB8u, hle_setRevivalBreakIce__10daPlyIce_cFv);
        return;
    }
    R(3) = R(3) + 3748; BL(0x8014ACC4u, hle_fn_8005E780);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(29) + ICE_SHAKE_TIMER);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(30);
            NV_R(31, gm_u32(QUAKE_P));
            VCALL(0x8014ACF0u, R(30), 96, 108);
            R(4) = R(3);
            R(3) = R(31);
            R(0) = gm_u8(R(4));
            R(5) = 6;
            R(6) = 0;
            R(7) = 0;
            R(4) = (uint32_t)(int32_t)(int8_t)R(0); BL(0x8014AD10u, hle_shockMotor__8dQuake_cFScQ28dQuake_c12TYPE_SHOCK_eib);
        }
        R(3) = gm_u32(R(29) + ICE_SHAKES);
        R(0) = 10;
        gm_set_u32(R(29) + ICE_SHAKE_TIMER, R(0));
        R(0) = R(3) + 1;
        gm_set_u32(R(29) + ICE_SHAKES, R(0));
        if (CMPS(R(0), 3) >= 0) {
            R(3) = R(29); BL(0x8014AD34u, hle_setRevivalBreakIce__10daPlyIce_cFv);
            return;
        }
    }
    R(0) = gm_u32(R(29) + ICE_SHAKE_TIMER);
    if (CMPS(R(0), 0) != 0) {
        LFS(31, F_1_5);
    }
    R(0) = gm_u32(R(29) + ICE_TIMER);
    R(0) = R(0) & 0x2u;
    if (CMPS(R(0), 0) != 0) {
        FNEG(31, 31);
    }
    FMR(1, 31);
    R(3) = R(30); BL(0x8014AD64u, hle_fn_801393D0);
    R(4) = R(30); R(3) = sp + 8; BL(0x8014AD70u, hle_fn_80139420);
    COPYF(0, R(29) + ICE_POS, sp + 8, 3);
}

/* 0x8014ADB0: daPlyIce_c::execute */
static void ice_execute(GM_CTX) {
    I2_FN(0x8014ADB0u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + ICE_TIMER);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + ICE_TIMER, R(0));
    }
    R(4) = gm_u32(R(3) + ICE_SHAKE_TIMER);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + ICE_SHAKE_TIMER, R(0));
    }
    R(3) = R(31); BL(0x8014ADF4u, hle_fn_8014AC10);
    R(3) = R(31) + ICE_EF_MNG; BL(0x8014ADFCu, hle_fn_800B8110);
    R(3) = R(31) + ICE_TEX_SRT; VCALL(0x8014AE10u, R(31), ICE_TEX_SRT, VT_M3_PLAY);
    R(3) = R(31) + ICE_BG_CTR; BL(0x8014AE18u, hle_calc__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x8014AE30: (by use) break: rumble, sound, effect */
static void ice_breakIce(GM_CTX) {
    I2_FN(0x8014AE30u);
    const gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x8014AE4Cu, hle_GetObjectParent);
    if (CMPS(R(3), 0) != 0) {
        NV_R(31, gm_u32(QUAKE_P));
        VCALL(0x8014AE68u, R(3), 96, 108);
        R(4) = R(3);
        R(3) = R(31);
        R(0) = gm_u8(R(4));
        R(5) = 4;
        R(6) = 0;
        R(7) = 0;
        R(4) = (uint32_t)(int32_t)(int8_t)R(0); BL(0x8014AE88u, hle_shockMotor__8dQuake_cFScQ28dQuake_c12TYPE_SHOCK_eib);
    }
    NV_R(31, gm_u32(SND_MAP_P));
    R(3) = sp + 8; R(4) = R(30) + ICE_POS; BL(0x8014AE98u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(31);
    R(5) = sp + 8; R(4) = 620; R(6) = 0; BL(0x8014AEACu, hle_startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul);
    R(0) = gm_u32(R(30) + ICE_EF_MNG);
    R(3) = R(30) + ICE_EF_MNG;
    R(4) = 2;
    R(0) = R(0) & 0xFFFFFFFDu;
    gm_set_u32(R(30) + ICE_EF_MNG, R(0));
    BL(0x8014AEC4u, hle_fn_800B8250);
    R(3) = R(30) + ICE_EF_MNG; BL(0x8014AECCu, hle_fn_800B82D0);
    R(3) = R(30); BL(0x8014AED4u, hle_Delete__7fBase_cFv);
}

/* 0x8014AEF0: daPlyIce_c::setRevivalBreakIce: break and the player is free */
static void ice_setRevivalBreakIce(GM_CTX) {
    I2_FN(0x8014AEF0u);
    const gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x8014AF0Cu, hle_GetObjectParent);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0) {
        BL(0x8014AF1Cu, hle_fn_80139460);
        R(3) = R(31);
        NV_R(31, gm_u32(QUAKE_P));
        VCALL(0x8014AF34u, R(3), 96, 108);
        R(4) = R(3);
        R(3) = R(31);
        R(0) = gm_u8(R(4));
        R(5) = 4;
        R(6) = 0;
        R(7) = 0;
        R(4) = (uint32_t)(int32_t)(int8_t)R(0); BL(0x8014AF54u, hle_shockMotor__8dQuake_cFScQ28dQuake_c12TYPE_SHOCK_eib);
    }
    NV_R(31, gm_u32(SND_MAP_P));
    R(3) = sp + 8; R(4) = R(30) + ICE_POS; BL(0x8014AF64u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(31);
    R(5) = sp + 8; R(4) = 620; R(6) = 0; BL(0x8014AF78u, hle_startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul);
    R(0) = gm_u32(R(30) + ICE_EF_MNG);
    R(3) = R(30) + ICE_EF_MNG;
    R(4) = 2;
    R(0) = R(0) & 0xFFFFFFFDu;
    gm_set_u32(R(30) + ICE_EF_MNG, R(0));
    BL(0x8014AF90u, hle_fn_800B8250);
    R(3) = R(30) + ICE_EF_MNG; BL(0x8014AF98u, hle_fn_800B82D0);
    R(3) = R(30); BL(0x8014AFA0u, hle_Delete__7fBase_cFv);
}

/* 0x8014AFC0: (by use) hit from a side: break */
static void ice_checkBreak(GM_CTX) {
    I2_FN(0x8014AFC0u);
    R(0) = gm_u32(R(3) + ICE_BG_HIT);
    R(0) = R(0) & 0xEu;
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    } else {
        BL(0x8014AFDCu, hle_fn_8014AE30);
        R(3) = 1;
    }
}

/* 0x8014B000: (by use) its dBg_ctr_c's callbacks */
static void ice_ride_cb_f(GM_CTX) {
    I2_FN(0x8014B000u);
    BL(0x8014B010u, hle_fn_8014AFC0);
}

/* 0x8014B020: (by use) */
static void ice_ride_cb_h(GM_CTX) {
    I2_FN(0x8014B020u);
    BL(0x8014B030u, hle_fn_8014AFC0);
}

/* 0x8014B040: (by use) */
static void ice_ride_cb_w(GM_CTX) {
    I2_FN(0x8014B040u);
    BL(0x8014B050u, hle_fn_8014AFC0);
}

/* 0x8014B060: daPlyIce_c::draw */
static void ice_draw(GM_CTX) {
    I2_FN(0x8014B060u);
    const gptr sp = gm_frame_sp;
    R(4) = R(3) + ICE_ANGLE_X;
    R(5) = 1;
    NV_R(31, R(3));
    R(3) = R(3) + ICE_POS; BL(0x8014B084u, hle_fn_80064AF0);
    LFS(1, F_M4_ICE);
    R(3) = R(31) + ICE_MATRIX;
    LFS(0, R(31) + ICE_POS_Y);
    LFS(3, R(31) + ICE_POS_Z);
    FS(2, F(1) + F(0));
    LFS(1, R(31) + ICE_POS);
    BL(0x8014B0A0u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(R(31) + ICE_ANGLE_Y);
    R(3) = R(31) + ICE_MATRIX;
    gm_set_u16(sp + 16, (uint16_t)R(0));
    R(4) = sp + 16; BL(0x8014B0B4u, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(R(31) + ICE_ANGLE_X);
    R(3) = R(31) + ICE_MATRIX;
    gm_set_u16(sp + 12, (uint16_t)R(0));
    R(4) = sp + 12; BL(0x8014B0C8u, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(R(31) + ICE_ANGLE_Z);
    R(3) = R(31) + ICE_MATRIX;
    gm_set_u16(sp + 8, (uint16_t)R(0));
    R(4) = sp + 8; BL(0x8014B0DCu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + ICE_MDL; R(4) = R(31) + ICE_MATRIX; BL(0x8014B0E8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + ICE_MDL; R(4) = R(31) + ICE_SCALE; BL(0x8014B0F4u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + ICE_MDL; R(4) = 0; BL(0x8014B100u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(31) + ICE_MDL; VCALL(0x8014B114u, R(31), ICE_MDL, VT_M3_PLAY);
    R(3) = 1;
}

/* one of the effects' destructors (r31: the effects' manager, ofs: the effect in it) */
static void ice_effect_dtor(GM_CTX, uint32_t ofs, uint32_t ra) {
    ADDIC(3, 31, ofs);
    if (CMPS(R(3), 0) == 0) return;
    ADDIC(3, 3, 16);
    if (CMPS(R(3), 0) == 0) return;
    R(4) = 0; BL(ra, hle___dt__Q23EGG6EffectFv);
}
/* 0x8014B130: daPlyIce_c::~daPlyIce_c (deleting) */
static void ice_dtor(GM_CTX) {
    I2_FN(0x8014B130u);
    NV_R(29, R(4)); NV_R(28, R(3));
    if (CMPS(R(3), 0) != 0) {
        ADDIC(31, 3, ICE_EF_MNG);
        if (CMPS(R(31), 0) != 0) {
            static const uint32_t ras[7] = { 0x8014B244u, 0, 0x8014B1F0u, 0x8014B1D4u, 0x8014B1B8u, 0x8014B19Cu, 0x8014B180u };
            for (uint32_t k = 6; k >= 2; k--) ice_effect_dtor(GM_PASS, 8 + ICE_EF_OFS(k), ras[k]);   /* (unrolled: no polls) */
            ADDIC(0, 31, 8 + ICE_EF_OFS(1));
            if (CMPS(R(0), 0) != 0) {                           /* the level effect */
                ADDIC(30, 0, 16);
                if (CMPS(R(30), 0) != 0) {
                    R(3) = R(30); R(4) = VT_LEVEL_EFFECT; gm_set_u32(R(30), R(4)); BL(0x8014B214u, hle_cleanup__Q23mEf13levelEffect_cFv);
                    if (CMPS(R(30), 0) != 0) { R(3) = R(30); R(4) = 0; BL(0x8014B228u, hle___dt__Q23EGG6EffectFv); }
                }
            }
            ice_effect_dtor(GM_PASS, 8, ras[0]);
        }
        R(3) = R(28) + ICE_BG_CTR; R(4) = (uint32_t)-1; BL(0x8014B250u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(28) + ICE_TEX_SRT; R(4) = (uint32_t)-1; BL(0x8014B25Cu, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(28) + ICE_MDL; R(4) = (uint32_t)-1; BL(0x8014B268u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(28) + ICE_HEAP; R(4) = (uint32_t)-1; BL(0x8014B274u, hle___dt__16dHeapAllocator_cFv);
        R(3) = R(28); R(4) = 0; BL(0x8014B280u, hle___dt__13dStageActor_cFv);
        if (CMPS(R(29), 0) > 0) { R(3) = R(28); BL(0x8014B290u, hle__Z17FreeFromGameHeap1Pv); }
    }
    R(3) = R(28);
}

/* ================================================================== the entry points */
static void pt_selftest(GM_CTX);             /* (RT_GM_SELFTEST=plparts) */
static void pd_directed(GM_CTX);             /* (RT_TEST_PLPARTS) */
GM_HLE_INT(__ct__17dAcPy_HIO_Speed_cFv, A(0), SPD_SIZE) { hio_speed_ctor(GM_PASS); }
GM_HLE_INT(__dt__17dAcPy_HIO_Speed_cFv, A(0), SPD_SIZE) { hio_speed_dtor(GM_PASS); }
GM_HLE_INT(fn_8005D880, A(0), SPD_SIZE) { hio_speed_init(GM_PASS); }
GM_HLE_INT(fn_8005DB00, A(0), MH_SIZE) { hio_mdl_ctor(GM_PASS); }
GM_HLE_INT(fn_8005DBE0, A(0), MH_SIZE) { hio_mdl_dtor(GM_PASS); }
GM_HLE_INT(changeHioType__16dPyMdlBase_HIO_cFUc, A(0), MH_SIZE) { hio_changeHioType(GM_PASS); }
GM_HLE_INT(getValue__16dPyMdlBase_HIO_cF14dPyModelData_sUc, A(0), MH_SIZE) { hio_getValue(GM_PASS); }
GM_HLE_INT(fn_8005DC80, A(0), AH_SIZE) { hio_anm_ctor(GM_PASS); }
GM_HLE_INT(fn_8005DCA0, A(0), AH_SIZE) { hio_anm_init(GM_PASS); }
GM_HLE_INT(fn_8005DCD0, A(0), AH_SIZE) { hio_anm_main_ctor(GM_PASS); }
GM_HLE_INT(fn_8005DD30, A(0), AH_SIZE) { hio_anm_main_init(GM_PASS); }
GM_HLE_INT(fn_8005DD80, A(0), PH_SIZE) { hio_model_ctor(GM_PASS); }
GM_HLE_INT(fn_8005DDC0, A(0), PH_SIZE) { hio_model_init(GM_PASS); }
GM_HLE_INT(fn_8005DEA0, A(0), YH_SIZE) { hio_yoshi_ctor(GM_PASS); }
GM_HLE_INT(fn_8005DED0, A(0), YH_SIZE) { hio_yoshi_init(GM_PASS); }
GM_HLE_INT(fn_8005DF00, 0, 0) { hio_sinit(GM_PASS); }
GM_HLE_INT(fn_8005DFD0, A(0), KEY_SIZE) { key_ctor(GM_PASS); }
GM_HLE_INT(fn_8005DFF0, A(0), KEY_SIZE) { key_dtor(GM_PASS); }
GM_HLE_INT(fn_8005E030, A(0), KEY_SIZE) { key_init(GM_PASS); }
GM_HLE_INT(fn_8005E040, A(0), KEY_SIZE) { key_update(GM_PASS); }
GM_HLE_INT(fn_8005E2B0, A(0), KEY_SIZE) { key_updateEnd(GM_PASS); }
GM_HLE_INT(fn_8005E300, A(0), KEY_SIZE) { key_checkHipAttack(GM_PASS); }
GM_HLE_INT(setFlag__14dPlayerInput_cFQ214dPlayerInput_c5Flags, A(0), KEY_SIZE) { key_onStatus(GM_PASS); }
GM_HLE_INT(fn_8005E460, A(0), KEY_SIZE) { key_offStatus(GM_PASS); }
GM_HLE_INT(fn_8005E480, A(0), KEY_SIZE) { key_clearAllKey(GM_PASS); }
GM_HLE_INT(fn_8005E4A0, A(0), KEY_SIZE) { key_clearCrossKey(GM_PASS); }
GM_HLE_INT(fn_8005E4C0, A(0), KEY_SIZE) { key_triggerA(GM_PASS); }
GM_HLE_INT(fn_8005E4D0, A(0), KEY_SIZE) { key_buttonCross(GM_PASS); }
GM_HLE_INT(fn_8005E4E0, A(0), KEY_SIZE) { key_triggerCross(GM_PASS); }
GM_HLE_INT(fn_8005E4F0, A(0), KEY_SIZE) { key_buttonUp(GM_PASS); }
GM_HLE_INT(fn_8005E500, A(0), KEY_SIZE) { key_buttonDown(GM_PASS); }
GM_HLE_INT(fn_8005E510, A(0), KEY_SIZE) { key_buttonLeft(GM_PASS); }
GM_HLE_INT(fn_8005E520, A(0), KEY_SIZE) { key_buttonRight(GM_PASS); }
GM_HLE_INT(fn_8005E530, A(0), KEY_SIZE) { key_triggerUp(GM_PASS); }
GM_HLE_INT(fn_8005E540, A(0), KEY_SIZE) { key_triggerDown(GM_PASS); }
GM_HLE_INT(fn_8005E550, A(0), KEY_SIZE) { key_triggerLeft(GM_PASS); }
GM_HLE_INT(fn_8005E560, A(0), KEY_SIZE) { key_triggerRight(GM_PASS); }
GM_HLE_INT(fn_8005E570, A(0), KEY_SIZE) { key_triggerTwo(GM_PASS); }
GM_HLE_INT(fn_8005E580, A(0), KEY_SIZE) { key_buttonTwo(GM_PASS); }
GM_HLE_INT(fn_8005E590, A(0), KEY_SIZE) { key_triggerOne(GM_PASS); }
GM_HLE_INT(fn_8005E5D0, A(0), KEY_SIZE) { key_buttonOne(GM_PASS); }
GM_HLE_INT(fn_8005E610, A(0), KEY_SIZE) { key_buttonDush(GM_PASS); }
GM_HLE_INT(fn_8005E620, A(0), KEY_SIZE) { key_triggerAttack(GM_PASS); }
GM_HLE_INT(fn_8005E630, A(0), KEY_SIZE) { key_triggerEat(GM_PASS); }
GM_HLE_INT(fn_8005E680, A(0), KEY_SIZE) { key_buttonCarry(GM_PASS); }
GM_HLE_INT(fn_8005E690, A(0), KEY_SIZE) { key_triggerFire(GM_PASS); }
GM_HLE_INT(fn_8005E6E0, A(0), KEY_SIZE) { key_triggerJumpBase(GM_PASS); }
GM_HLE_INT(fn_8005E6F0, A(0), KEY_SIZE) { key_triggerJump(GM_PASS); }
GM_HLE_INT(fn_8005E740, A(0), KEY_SIZE) { key_buttonJump(GM_PASS); }
GM_HLE_INT(fn_8005E770, A(0), KEY_SIZE) { key_buttonYoshiJump(GM_PASS); }
GM_HLE_INT(fn_8005E790, A(0), KEY_SIZE) { key_clearShakeJump(GM_PASS); }
GM_HLE_INT(fn_8005E7A0, A(0), KEY_SIZE) { key_buttonWalk(GM_PASS); }
GM_HLE_INT(fn_8005E830, A(0), KEY_SIZE) { key_buttonCrouch(GM_PASS); }
GM_HLE_INT(fn_8005E840, A(0), KEY_SIZE) { key_buttonHipAttack(GM_PASS); }
GM_HLE_INT(fn_8005E890, A(0), KEY_SIZE) { key_buttonDoor(GM_PASS); }
GM_HLE_INT(fn_8005E8B0, A(0), KEY_SIZE) { key_triggerJumpBuf(GM_PASS); }
GM_HLE_INT(setPermanentForcedButtons__14dPlayerInput_cFUi, A(0), KEY_SIZE) { key_onDemoButton(GM_PASS); }
GM_HLE_INT(unsetPermanentForcedButtons__14dPlayerInput_cFUi, A(0), KEY_SIZE) { key_offDemoButton(GM_PASS); }
GM_HLE_INT(setTransientForcedButtons__14dPlayerInput_cFUi, A(0), KEY_SIZE) { key_onDemoTrigger(GM_PASS); }
GM_HLE_INT(fn_8005E980, A(0), KEY_SIZE) { key_onDemoShake(GM_PASS); }
GM_HLE_INT(fn_80061310, 0, 0) { pym_sinit(GM_PASS); }
GM_HLE_INT(fn_800CA060, A(0), PM_SIZE) { mar_ctor(GM_PASS); }
GM_HLE_INT(fn_800CA120, A(0), PM_SIZE) { mar_dtor(GM_PASS); }
GM_HLE_INT(fn_800CA1A0, A(0), PM_SIZE) { mar_initialize(GM_PASS); }
GM_HLE_INT(fn_800CA1E0, A(0), PM_SIZE) { mar_createAnm(GM_PASS); }
GM_HLE_INT(fn_800CA3F0, A(0), PM_SIZE) { mar_calc(GM_PASS); }
GM_HLE_INT(fn_800CA500, A(0), PM_SIZE) { mar_play(GM_PASS); }
GM_HLE_INT(fn_800CA550, A(0), PM_SIZE) { mar_draw(GM_PASS); }
GM_HLE_INT(fn_800CA5C0, A(0), PM_SIZE) { mar_setColorType(GM_PASS); }
GM_HLE_INT(fn_800CA790, A(0), PM_SIZE) { mar_setTexAnm(GM_PASS); }
GM_HLE_INT(fn_800CA7A0, A(0), PM_SIZE) { mar_setPersonalAnm(GM_PASS); }
GM_HLE_INT(fn_800CA9C0, A(0), PM_SIZE) { mar_changeModel(GM_PASS); }
GM_HLE_INT(setHeadID__11dMarioMdl_cFQ211dMarioMdl_c10HeadType_e, A(0), PM_SIZE) { mar_setHeadID(GM_PASS); }
GM_HLE_INT(fn_800CAA70, A(0), PM_SIZE) { mar_getBodyScale(GM_PASS); }
GM_HLE_INT(fn_800CAB00, A(0), PM_SIZE) { mar_updateBonusCap(GM_PASS); }
GM_HLE_INT(fn_800CAB10, 0, 0) { lm_get_tex(GM_PASS); }
GM_HLE_INT(fn_800CAB30, 0, 0) { lm_fan_draw(GM_PASS); }
GM_HLE_INT(fn_800CACB0, 0, 0) { lm_fan_draw_list(GM_PASS); }
GM_HLE_INT(fn_800CAD20, 0, 0) { lm_quad_draw_xy(GM_PASS); }
GM_HLE_INT(fn_800CAE70, 0, 0) { lm_quad_draw_xyz(GM_PASS); }
GM_HLE_INT(fn_800CAFD0, A(0), LQ_SIZE) { lm_quad_ctor(GM_PASS); }
GM_HLE_INT(fn_800CB050, A(0), LQ_SIZE) { lm_quad_draw(GM_PASS); }
GM_HLE_INT(fn_800CB070, A(0), LQ_SIZE) { lm_quad_update(GM_PASS); }
GM_HLE_INT(fn_800CB080, A(0), LQ_SIZE) { lm_quad_set(GM_PASS); }
GM_HLE_INT(fn_800CB0F0, A(0), LC_SIZE) { lm_circle_ctor(GM_PASS); }
GM_HLE_INT(fn_800CB1C0, A(0), LC_SIZE) { lm_circle_draw(GM_PASS); }
GM_HLE_INT(fn_800CB220, A(0), LC_SIZE) { lm_circle_update_2(GM_PASS); }
GM_HLE_INT(fn_800CB230, A(0), LC_SIZE) { lm_circle_update(GM_PASS); }
GM_HLE_INT(fn_800CB430, 0, 0) { lm_rnd_range(GM_PASS); }
GM_HLE_INT(fn_800CB470, A(0), LH_SIZE) { lm_passes_ctor(GM_PASS); }
GM_HLE_INT(fn_800CB490, A(0), LH_SIZE) { lm_passes_create(GM_PASS); }
GM_HLE_INT(fn_800CB5B0, A(0), LH_SIZE) { lm_passes_update(GM_PASS); }
GM_HLE_INT(fn_800CB5D0, A(0), LH_SIZE) { lm_passes_entry(GM_PASS); }
GM_HLE_INT(fn_800CB630, A(0), LH_SIZE) { lm_passes_set_tex(GM_PASS); }
GM_HLE_INT(fn_800CB670, A(0), LP_SIZE) { lm_pass_create(GM_PASS); }
GM_HLE_INT(fn_800CB740, A(0), LP_SIZE) { lm_pass_depth_create(GM_PASS); }
GM_HLE_INT(fn_800CB760, A(0), LP_SIZE) { lm_pass_equal_create(GM_PASS); }
GM_HLE_INT(fn_800CB780, A(0), LP_SIZE) { lm_pass_dark_create(GM_PASS); }
GM_HLE_INT(fn_800CB7E0, A(0), LP_SIZE) { lm_pass_depth_draw(GM_PASS); }
GM_HLE_INT(fn_800CB7F0, A(0), LP_SIZE) { lm_pass_equal_draw(GM_PASS); }
GM_HLE_INT(fn_800CB800, A(0), LP_SIZE) { lm_pass_dark_draw(GM_PASS); }
GM_HLE_INT(fn_800CB810, A(0), LP_SIZE) { lm_pass_draw(GM_PASS); }
GM_HLE_INT(fn_800CB8A0, A(0), LP_SIZE) { lm_pass_depth_before(GM_PASS); }
GM_HLE_INT(fn_800CBAE0, A(0), LP_SIZE) { lm_pass_equal_before(GM_PASS); }
GM_HLE_INT(fn_800CBD20, A(0), LP_SIZE) { lm_pass_dark_before(GM_PASS); }
GM_HLE_INT(fn_800CBF60, A(0), LP_SIZE) { lm_opa_ctor(GM_PASS); }
GM_HLE_INT(fn_800CBFA0, A(0), LP_SIZE) { lm_opa_create(GM_PASS); }
GM_HLE_INT(fn_800CC050, A(0), LP_SIZE) { lm_opa_draw(GM_PASS); }
GM_HLE_INT(fn_800CC090, 0, 0) { lm_opa_before(GM_PASS); }
GM_HLE_INT(fn_800CC250, A(0), LP_SIZE) { lm_clear_ctor(GM_PASS); }
GM_HLE_INT(fn_800CC2A0, A(0), LP_SIZE) { lm_clear_create(GM_PASS); }
GM_HLE_INT(fn_800CC350, A(0), LP_SIZE) { lm_clear_draw(GM_PASS); }
GM_HLE_INT(fn_800CC390, A(0), LP_SIZE) { lm_clear_before(GM_PASS); }
GM_HLE_INT(fn_800CC570, A(0), LP_SIZE) { lm_clear_draw_xlu(GM_PASS); }
GM_HLE_INT(fn_800CC580, A(0), LP_SIZE) { lm_clear_dtor(GM_PASS); }
GM_HLE_INT(fn_800CC5E0, A(0), LP_SIZE) { lm_opa_draw_xlu(GM_PASS); }
GM_HLE_INT(fn_800CC5F0, A(0), LP_SIZE) { lm_opa_dtor(GM_PASS); }
GM_HLE_INT(fn_800CC650, A(0), LH_SIZE) { lm_passes_dtor(GM_PASS); }
GM_HLE_INT(fn_800CC690, A(0), LP_SIZE) { lm_pass_dark_draw_xlu(GM_PASS); }
GM_HLE_INT(fn_800CC6A0, A(0), LP_SIZE) { lm_pass_dark_dtor(GM_PASS); }
GM_HLE_INT(fn_800CC710, A(0), LP_SIZE) { lm_pass_equal_draw_xlu(GM_PASS); }
GM_HLE_INT(fn_800CC720, A(0), LP_SIZE) { lm_pass_equal_dtor(GM_PASS); }
GM_HLE_INT(fn_800CC790, A(0), LP_SIZE) { lm_pass_depth_dtor(GM_PASS); }
GM_HLE_INT(fn_800CC800, 0, 0) { lm_kind_circle(GM_PASS); }
GM_HLE_INT(fn_800CC810, A(0), LC_SIZE) { lm_circle_dtor(GM_PASS); }
GM_HLE_INT(fn_800CC850, 0, 0) { lm_kind_quad(GM_PASS); }
GM_HLE_INT(fn_800CC860, A(0), LQ_SIZE) { lm_quad_update_2(GM_PASS); }
GM_HLE_INT(fn_800CC870, A(0), LQ_SIZE) { lm_quad_dtor(GM_PASS); }
GM_HLE_INT(fn_800CC8E0, A(0), SL_SIZE) { lm_mask_create(GM_PASS); }
GM_HLE_INT(fn_800CC9A0, A(0), SL_SIZE) { lm_mask_execute(GM_PASS); }
GM_HLE_INT(sndAuxCallbackShutdownChorus, A(0), SL_SIZE) { lm_mask_draw(GM_PASS); }
GM_HLE_INT(fn_800CCA70, A(0), SL_SIZE) { lm_mask_set_tex(GM_PASS); }
GM_HLE_INT(init__15StageActorLight_FPvi, A(0), SL_SIZE) { lm_square_create(GM_PASS); }
GM_HLE_INT(update__15StageActorLight, A(0), SL_SIZE) { lm_square_execute(GM_PASS); }
GM_HLE_INT(draw__15StageActorLight, A(0), SL_SIZE) { lm_square_draw(GM_PASS); }
GM_HLE_INT(fn_800CCC40, A(0), CL_SIZE) { lm_round_create(GM_PASS); }
GM_HLE_INT(fn_800CCD00, A(0), CL_SIZE) { lm_round_execute(GM_PASS); }
GM_HLE_INT(fn_800CCD60, A(0), CL_SIZE) { lm_round_draw(GM_PASS); }
GM_HLE_INT(fn_800CCD90, A(0), BL_SIZE) { lm_beam_ctor(GM_PASS); }
GM_HLE_INT(fn_800CCE00, A(0), BL_SIZE) { lm_beam_create(GM_PASS); }
GM_HLE_INT(fn_800CCEB0, A(0), BL_SIZE) { lm_beam_execute(GM_PASS); }
GM_HLE_INT(fn_800CD060, A(0), BL_SIZE) { lm_beam_draw(GM_PASS); }
GM_HLE_INT(fn_800CD090, 0, 0) { lm_dtor_1(GM_PASS); }
GM_HLE_INT(fn_800CD0D0, 0, 0) { lm_dtor_2(GM_PASS); }
GM_HLE_INT(fn_800CD110, 0, 0) { lm_dtor_3(GM_PASS); }
GM_HLE_INT(fn_800CD150, 0, 0) { lm_sinit(GM_PASS); }
GM_HLE_INT(fn_800D0910, 0, 0) { obj_ctor(GM_PASS); }
GM_HLE_INT(fn_800D0940, 0, 0) { obj_dtor(GM_PASS); }
GM_HLE_INT(fn_800D0980, 0, 0) { obj_array_dtor(GM_PASS); }
GM_HLE_INT(fn_800D09A0, A(0), PA_SIZE) { pause_ctor(GM_PASS); }
GM_HLE_INT(fn_800D09D0, A(0), PA_SIZE) { pause_dtor(GM_PASS); }
GM_HLE_INT(fn_800D0A20, A(0), PA_SIZE) { pause_init_mode(GM_PASS); }
GM_HLE_INT(fn_800D0A40, A(0), PA_SIZE) { pause_init(GM_PASS); }
GM_HLE_INT(fn_800D0A70, A(0), PA_SIZE) { pause_execute(GM_PASS); }
GM_HLE_INT(fn_800D0B20, A(0), PA_SIZE) { pause_setPauseEnable(GM_PASS); }
GM_HLE_INT(GXGetTexObjMipMap, A(0), PA_SIZE) { pause_isDisabled(GM_PASS); }
GM_HLE_INT(fn_800D0B60, A(0), PA_SIZE) { pause_state_none(GM_PASS); }
GM_HLE_INT(fn_800D0BF0, A(0), PA_SIZE) { pause_state_open(GM_PASS); }
GM_HLE_INT(fn_800D0C00, A(0), PA_SIZE) { pause_setSelect(GM_PASS); }
GM_HLE_INT(fn_800D0CB0, A(0), PA_SIZE) { pause_control(GM_PASS); }
GM_HLE_INT(fn_800D0E50, A(0), PA_SIZE) { pause_state_select(GM_PASS); }
GM_HLE_INT(fn_800D0E90, A(0), PA_SIZE) { pause_close(GM_PASS); }
GM_HLE_INT(fn_800D0F20, A(0), PA_SIZE) { pause_state_close(GM_PASS); }
GM_HLE_INT(fn_800D0FE0, A(0), PA_SIZE) { pause_state_ask(GM_PASS); }
GM_HLE_INT(fn_800D1100, A(0), PA_SIZE) { pause_state_answer(GM_PASS); }
GM_HLE_INT(fn_800D1190, A(0), PA_SIZE) { pause_state_guide(GM_PASS); }
GM_HLE_INT(fn_800D11F0, A(0), PA_SIZE) { pause_request(GM_PASS); }
GM_HLE_INT(fn_800D1260, A(0), PA_SIZE) { pause_check(GM_PASS); }
GM_HLE_INT(fn_800D14B0, 0, 0) { pause_openGuide(GM_PASS); }
GM_HLE_INT(fn_800D14E0, A(0), PA_SIZE) { pause_isGuide(GM_PASS); }
GM_HLE_INT(set__5dPc_cFP8dActor_cUc, A(0), PC_SIZE) { pc_set(GM_PASS); }
GM_HLE_INT(check__5dPc_cFi, A(0), PC_SIZE) { pc_check(GM_PASS); }
GM_HLE_INT(chkTimer__5dPc_cFv, A(0), PC_SIZE) { pc_chkTimer(GM_PASS); }
GM_HLE_INT(fn_800D16B0, A(0), PC_SIZE) { pc_check_pole(GM_PASS); }
GM_HLE_INT(fn_800D16F0, A(0), PC_SIZE) { pc_check_straight(GM_PASS); }
GM_HLE_INT(fn_800D19E0, A(0), PC_SIZE) { pc_check_line(GM_PASS); }
GM_HLE_INT(fn_800D1DC0, A(0), PC_SIZE) { pc_check_hang(GM_PASS); }
GM_HLE_INT(move__5dPc_cFf, A(0), PC_SIZE) { pc_move(GM_PASS); }
GM_HLE_INT(fn_800D1F80, A(0), PC_SIZE) { pc_move_straight(GM_PASS); }
GM_HLE_INT(fn_800D2060, A(0), PC_SIZE) { pc_move_line(GM_PASS); }
GM_HLE_INT(release__5dPc_cFv, A(0), PC_SIZE) { pc_release(GM_PASS); }
GM_HLE_INT(getAngle__5dPc_cCFv, A(0), PC_SIZE) { pc_getAngle(GM_PASS); }
GM_HLE_INT(fn_800D2390, A(0), PL_SIZE) { pole_clear(GM_PASS); }
GM_HLE_INT(fn_800D23B0, A(0), PL_SIZE) { pole_entry(GM_PASS); }
GM_HLE_INT(fn_800D2400, A(0), PL_SIZE) { pole_release(GM_PASS); }
GM_HLE_INT(fn_800D2460, A(0), PS_SIZE) { pole_leave(GM_PASS); }
GM_HLE_INT(fn_800D2510, A(0), PL_SIZE) { pole_calcLength(GM_PASS); }
GM_HLE_INT(fn_800D2610, A(0), PL_SIZE) { pole_set(GM_PASS); }
GM_HLE_INT(fn_800D2690, A(0), PL_SIZE) { pole_calcPoints(GM_PASS); }
GM_HLE_INT(fn_800D27B0, A(0), PL_SIZE) { pole_movePlayers(GM_PASS); }
GM_HLE_INT(fn_800D29F0, A(0), EF_SIZE) { pef_ctor(GM_PASS); }
GM_HLE_INT(fn_800D2A50, A(0), EF_SIZE) { pef_dtor(GM_PASS); }
GM_HLE_INT(fn_800D2AC0, A(0), EF_SIZE) { pef_create(GM_PASS); }
GM_HLE_INT(fn_800D2B90, A(0), EF_SIZE) { pef_execute(GM_PASS); }
GM_HLE_INT(fn_800D2C20, A(0), EM_SIZE) { pef_mng_ctor(GM_PASS); }
GM_HLE_INT(fn_800D2C80, A(0), EM_SIZE) { pef_mng_dtor(GM_PASS); }
GM_HLE_INT(setEffect__14dPyEffectMng_cFQ211dPyEffect_c6Type_eR7mVec3_cfUc, A(0), EM_SIZE) { pef_mng_setEffect(GM_PASS); }
GM_HLE_INT(fn_800D2D80, A(0), EM_SIZE) { pef_mng_update(GM_PASS); }
GM_HLE_INT(fn_800D2DD0, A(0), PM_SIZE) { pm_ctor(GM_PASS); }
GM_HLE_INT(fn_800D2FB0, A(0), CB_SIZE) { pm_body_cb_dtor(GM_PASS); }
GM_HLE_INT(fn_800D2FF0, A(0), CB_SIZE) { pm_head_cb_dtor(GM_PASS); }
GM_HLE_INT(fn_800D3030, 0, 0) { pm_pair_ctor(GM_PASS); }
GM_HLE_INT(fn_800D3070, 0, 0) { pm_pair_dtor(GM_PASS); }
GM_HLE_INT(fn_800D30E0, A(0), PM_SIZE) { pm_dtor(GM_PASS); }
GM_HLE_INT(fn_800D3210, A(0), PM_SIZE) { pm_createModel(GM_PASS); }
GM_HLE_INT(fn_800D3270, A(0), PM_SIZE) { pm_getBodyScale(GM_PASS); }
GM_HLE_INT(fn_800D3280, A(0), PM_SIZE) { pm_initialize(GM_PASS); }
GM_HLE_INT(fn_800D3380, A(0), PM_SIZE) { pm_createAnm(GM_PASS); }
GM_HLE_INT(fn_800D36E0, A(0), PM_SIZE) { pm_calc(GM_PASS); }
GM_HLE_INT(fn_800D3830, A(0), PM_SIZE) { pm_calc2(GM_PASS); }
GM_HLE_INT(fn_800D38A0, A(0), PM_SIZE) { pm_play(GM_PASS); }
GM_HLE_INT(fn_800D3A30, A(0), PM_SIZE) { pm_draw(GM_PASS); }
GM_HLE_INT(fn_800D3AD0, A(0), PM_SIZE) { pm_resetHeadTex(GM_PASS); }
GM_HLE_INT(fn_800D3B20, A(0), PM_SIZE) { pm_setHeadTex(GM_PASS); }
GM_HLE_INT(fn_800D3BF0, A(0), PM_SIZE) { pm_setTexAnm(GM_PASS); }
GM_HLE_INT(fn_800D3C80, A(0), PM_SIZE) { pm_restartHeadTex(GM_PASS); }
GM_HLE_INT(fn_800D3CB0, A(0), PM_SIZE) { pm_getHeadTex(GM_PASS); }
GM_HLE_INT(fn_800D3CE0, A(0), PM_SIZE) { pm_setPersonalRideAnm(GM_PASS); }
GM_HLE_INT(fn_800D3EF0, A(0), PM_SIZE) { pm_setPersonalAnm(GM_PASS); }
GM_HLE_INT(fn_800D4060, A(0), PM_SIZE) { pm_getAnmName(GM_PASS); }
GM_HLE_INT(fn_800D40F0, A(0), PM_SIZE) { pm_copyAnm(GM_PASS); }
GM_HLE_INT(fn_800D4240, A(0), PM_SIZE) { pm_setFootAnm(GM_PASS); }
GM_HLE_INT(fn_800D43E0, A(0), PM_SIZE) { pm_setBodyAnm(GM_PASS); }
GM_HLE_INT(fn_800D4520, A(0), PM_SIZE) { pm_setAnmBind(GM_PASS); }
GM_HLE_INT(fn_800D4660, A(0), PM_SIZE) { pm_changeModel(GM_PASS); }
GM_HLE_INT(fn_800D4670, A(0), PM_SIZE) { pm_setPlayerMode(GM_PASS); }
GM_HLE_INT(fn_800D4780, A(0), PM_SIZE) { pm_setColorType(GM_PASS); }
GM_HLE_INT(fn_800D4790, A(0), PM_SIZE) { pm_setDark(GM_PASS); }
GM_HLE_INT(fn_800D4980, A(0), PM_SIZE) { pm_getHeadPropelJointMtx(GM_PASS); }
GM_HLE_INT(fn_800D49D0, A(0), PM_SIZE) { pm_onStarAnm(GM_PASS); }
GM_HLE_INT(fn_800D4A50, A(0), PM_SIZE) { pm_offStarAnm(GM_PASS); }
GM_HLE_INT(fn_800D4AD0, A(0), PM_SIZE) { pm_setStarCull(GM_PASS); }
GM_HLE_INT(fn_800D4C10, A(0), PM_SIZE) { pm_setStarClr(GM_PASS); }
GM_HLE_INT(fn_800D4C70, A(0), PM_SIZE) { pm_resetStarClr(GM_PASS); }
GM_HLE_INT(fn_800D4CD0, A(0), PM_SIZE) { pm_calcBodyScale(GM_PASS); }
GM_HLE_INT(fn_800D4D80, A(0), PM_SIZE) { pm_jointCallback(GM_PASS); }
GM_HLE_INT(fn_800D4E90, A(0), CB_SIZE) { pm_body_cb_timing_a(GM_PASS); }
GM_HLE_INT(fn_800D4EF0, A(0), CB_SIZE) { pm_body_cb_timing_b(GM_PASS); }
GM_HLE_INT(fn_800D5060, A(0), CB_SIZE) { pm_head_cb_timing_a(GM_PASS); }
GM_HLE_INT(fn_800D5070, A(0), CB_SIZE) { pm_head_cb_timing_b(GM_PASS); }
GM_HLE_INT(fn_800D5170, A(0), PM_SIZE) { pm_starEffect(GM_PASS); }
GM_HLE_INT(fn_800D5330, A(0), MB_SIZE) { mb_ctor(GM_PASS); }
GM_HLE_INT(fn_800D54A0, 0, 0) { mb_anm_ctor(GM_PASS); }
GM_HLE_INT(fn_800D54E0, A(0), MB_SIZE) { mb_dtor(GM_PASS); }
GM_HLE_INT(fn_800D5580, A(0), MB_SIZE) { mb_create(GM_PASS); }
GM_HLE_INT(fn_800D5630, A(0), MB_SIZE) { mb_createModel(GM_PASS); }
GM_HLE_INT(fn_800D5640, A(0), MB_SIZE) { mb_setPlayerMode(GM_PASS); }
GM_HLE_INT(fn_800D5650, A(0), MB_SIZE) { mb_initialize(GM_PASS); }
GM_HLE_INT(fn_800D5660, A(0), MB_SIZE) { mb_play(GM_PASS); }
GM_HLE_INT(fn_800D5670, A(0), MB_SIZE) { mb_calc_empty(GM_PASS); }
GM_HLE_INT(fn_800D5680, A(0), MB_SIZE) { mb_calc_mtx(GM_PASS); }
GM_HLE_INT(fn_800D56F0, A(0), MB_SIZE) { mb_calc_pos(GM_PASS); }
GM_HLE_INT(fn_800D5730, A(0), MB_SIZE) { mb_getJointMtx(GM_PASS); }
GM_HLE_INT(fn_800D5780, A(0), MB_SIZE) { mb_getBodyMdl(GM_PASS); }
GM_HLE_INT(getJointPos__12dPyMdlBase_cFP7mVec3_ci, A(0), MB_SIZE) { mb_getJointPos(GM_PASS); }
GM_HLE_INT(fn_800D57F0, A(0), MB_SIZE) { mb_calcMtx(GM_PASS); }
GM_HLE_INT(fn_800D5B80, A(0), MB_SIZE) { mb_draw(GM_PASS); }
GM_HLE_INT(fn_800D5B90, A(0), MB_SIZE) { mb_setSoftLight(GM_PASS); }
GM_HLE_INT(fn_800D5BD0, A(0), MB_SIZE) { mb_setColorType(GM_PASS); }
GM_HLE_INT(fn_800D5BE0, A(0), MB_SIZE) { mb_isBodyAnm(GM_PASS); }
GM_HLE_INT(fn_800D5C10, A(0), MB_SIZE) { mb_setFrame(GM_PASS); }
GM_HLE_INT(fn_800D5C80, A(0), MB_SIZE) { mb_setBodyFrame(GM_PASS); }
GM_HLE_INT(fn_800D5C90, A(0), MB_SIZE) { mb_setRate(GM_PASS); }
GM_HLE_INT(fn_800D5D00, A(0), MB_SIZE) { mb_setBodyRate(GM_PASS); }
GM_HLE_INT(setJumpAnmRand__12dPyMdlBase_cFQ212dPyMdlBase_c9RndType_e, A(0), MB_SIZE) { mb_setJumpAnmRand(GM_PASS); }
GM_HLE_INT(fn_800D61E0, A(0), MB_SIZE) { mb_getAnmResFile(GM_PASS); }
GM_HLE_INT(fn_800D61F0, A(0), MB_SIZE) { mb_copyAnm(GM_PASS); }
GM_HLE_INT(fn_800D6200, A(0), MB_SIZE) { mb_setBodyAnm(GM_PASS); }
GM_HLE_INT(fn_800D62F0, A(0), MB_SIZE) { mb_releaseBodyAnm(GM_PASS); }
GM_HLE_INT(fn_800D6460, A(0), MB_SIZE) { mb_carryBodyAnm(GM_PASS); }
GM_HLE_INT(fn_800D6550, A(0), MB_SIZE) { mb_slopeBodyAnm(GM_PASS); }
GM_HLE_INT(fn_800D65A0, A(0), MB_SIZE) { mb_setFootAnm(GM_PASS); }
GM_HLE_INT(fn_800D65B0, A(0), MB_SIZE) { mb_setBodyAnmRes(GM_PASS); }
GM_HLE_INT(fn_800D65C0, A(0), MB_SIZE) { mb_setAnmBind(GM_PASS); }
GM_HLE_INT(fn_800D65D0, A(0), MB_SIZE) { mb_setPersonalRideAnm(GM_PASS); }
GM_HLE_INT(fn_800D65E0, A(0), MB_SIZE) { mb_setRideAnm(GM_PASS); }
GM_HLE_INT(fn_800D6830, A(0), MB_SIZE) { mb_setPersonalAnm(GM_PASS); }
GM_HLE_INT(fn_800D6840, A(0), MB_SIZE) { mb_getAnmName(GM_PASS); }
GM_HLE_INT(fn_800D6930, A(0), MB_SIZE) { mb_setTexAnm(GM_PASS); }
GM_HLE_INT(copyLinkAnm__12dPyMdlBase_cFf, A(0), MB_SIZE) { mb_copyLinkAnm(GM_PASS); }
GM_HLE_INT(fn_800D69B0, A(0), MB_SIZE) { mb_setLinkAnm(GM_PASS); }
GM_HLE_INT(fn_800D6A30, A(0), MB_SIZE) { mb_calcYOfs(GM_PASS); }
GM_HLE_INT(isFootStepTiming__12dPyMdlBase_cFv, A(0), MB_SIZE) { mb_isFootStepTiming(GM_PASS); }
GM_HLE_INT(fn_800D6C00, A(0), MB_SIZE) { mb_slot168(GM_PASS); }
GM_HLE_INT(fn_800D6C10, A(0), MB_SIZE) { mb_slot164(GM_PASS); }
GM_HLE_INT(fn_800D6C20, A(0), MB_SIZE) { mb_slot160(GM_PASS); }
GM_HLE_INT(fn_800D6C30, A(0), MB_SIZE) { mb_slot156(GM_PASS); }
GM_HLE_INT(fn_800D6C40, A(0), MB_SIZE) { mb_slot152(GM_PASS); }
GM_HLE_INT(fn_800D6C50, A(0), MB_SIZE) { mb_slot148(GM_PASS); }
GM_HLE_INT(fn_800D6C60, A(0), MB_SIZE) { mb_getHeadPropelJointMtx(GM_PASS); }
GM_HLE_INT(fn_800D6C70, A(0), MB_SIZE) { mb_offStarAnm(GM_PASS); }
GM_HLE_INT(fn_800D6C80, A(0), MB_SIZE) { mb_onStarAnm(GM_PASS); }
GM_HLE_INT(fn_800D6C90, A(0), MB_SIZE) { mb_setDark(GM_PASS); }
GM_HLE_INT(fn_800D6CA0, A(0), MB_SIZE) { mb_calc2(GM_PASS); }
GM_HLE_INT(fn_800D6CB0, A(0), MB_SIZE) { mb_getFaceJointIdx(GM_PASS); }
GM_HLE_INT(__ct__11dPyMdlMng_cFQ211dPyMdlMng_c11ModelType_e, A(0), MG_SIZE) { mng_ctor(GM_PASS); }
GM_HLE_INT(create__11dPyMdlMng_cFUcUcQ211dPyMdlMng_c11SceneType_e, A(0), MG_SIZE) { mng_create(GM_PASS); }
GM_HLE_INT(play__11dPyMdlMng_cFv, A(0), MG_SIZE) { mng_play(GM_PASS); }
GM_HLE_INT(calc__11dPyMdlMng_cFR6mMtx_c, A(0), MG_SIZE) { mng_calc_mtx(GM_PASS); }
GM_HLE_INT(calc__11dPyMdlMng_cF7mVec3_c7mAng3_c7mVec3_c, A(0), MG_SIZE) { mng_calc_pos(GM_PASS); }
GM_HLE_INT(calc2__11dPyMdlMng_cFv, A(0), MG_SIZE) { mng_calc2(GM_PASS); }
GM_HLE_INT(fn_800D7050, 0, 0) { mng_sinit(GM_PASS); }
GM_HLE_INT(__ct__18dPlayerOrchestra_cFv, A(0), OR_SIZE) { orc_ctor(GM_PASS); }
GM_HLE_INT(init__18dPlayerOrchestra_cFi, A(0), OR_SIZE) { orc_init(GM_PASS); }
GM_HLE_INT(update__18dPlayerOrchestra_cFv, A(0), OR_SIZE) { orc_update(GM_PASS); }
GM_HLE_INT(fn_800D7310, A(0), OR_SIZE) { orc_dtor(GM_PASS); }
GM_HLE_INT(fn_800D7350, A(0), GC_SIZE) { gc_set(GM_PASS); }
GM_HLE_INT(fn_800D7480, A(0), GC_SIZE) { gc_clamp(GM_PASS); }
GM_HLE_INT(fn_800D74C0, A(0), GC_SIZE) { gc_start_accel(GM_PASS); }
GM_HLE_INT(fn_800D75A0, A(0), GC_SIZE) { gc_start_move(GM_PASS); }
GM_HLE_INT(fn_800D7650, A(0), GC_SIZE) { gc_start_decel(GM_PASS); }
GM_HLE_INT(fn_800D7720, A(0), GC_SIZE) { gc_start_wait(GM_PASS); }
GM_HLE_INT(fn_800D7780, A(0), GC_SIZE) { gc_getFrame(GM_PASS); }
GM_HLE_INT(fn_800D77D0, A(0), GC_SIZE) { gc_init(GM_PASS); }
GM_HLE_INT(fn_800D7820, A(0), GC_SIZE) { gc_execute(GM_PASS); }
GM_HLE_INT(fn_800D7880, A(0), GC_SIZE) { gc_init_frame(GM_PASS); }
GM_HLE_INT(fn_800D7980, A(0), GC_SIZE) { gc_init_wait(GM_PASS); }
GM_HLE_INT(fn_800D79B0, A(0), GC_SIZE) { gc_init_accel(GM_PASS); }
GM_HLE_INT(fn_800D79E0, A(0), GC_SIZE) { gc_initializeState_Accel(GM_PASS); }
GM_HLE_INT(fn_800D79F0, A(0), GC_SIZE) { gc_finalizeState_Accel(GM_PASS); }
GM_HLE_INT(fn_800D7A00, A(0), GC_SIZE) { gc_executeState_Accel(GM_PASS); }
GM_HLE_INT(fn_800D7A90, A(0), GC_SIZE) { gc_initializeState_Move(GM_PASS); }
GM_HLE_INT(fn_800D7AA0, A(0), GC_SIZE) { gc_finalizeState_Move(GM_PASS); }
GM_HLE_INT(fn_800D7AB0, A(0), GC_SIZE) { gc_executeState_Move(GM_PASS); }
GM_HLE_INT(fn_800D7B00, A(0), GC_SIZE) { gc_initializeState_Decel(GM_PASS); }
GM_HLE_INT(fn_800D7B10, A(0), GC_SIZE) { gc_finalizeState_Decel(GM_PASS); }
GM_HLE_INT(fn_800D7B20, A(0), GC_SIZE) { gc_executeState_Decel(GM_PASS); }
GM_HLE_INT(fn_800D7B80, A(0), GC_SIZE) { gc_initializeState_Wait(GM_PASS); }
GM_HLE_INT(fn_800D7BA0, A(0), GC_SIZE) { gc_finalizeState_Wait(GM_PASS); }
GM_HLE_INT(fn_800D7BB0, A(0), GC_SIZE) { gc_executeState_Wait(GM_PASS); }
GM_HLE_INT(fn_800D7C80, 0, 0) { gc_sinit(GM_PASS); }
GM_HLE_INT(fn_800D80B0, A(0), SWG_SIZE) { swg_set(GM_PASS); }
GM_HLE_INT(fn_800D80D0, A(0), SWG_SIZE) { swg_execute(GM_PASS); }
GM_HLE_INT(fn_800D81D0, A(0), SWG_SIZE) { swg_add(GM_PASS); }
GM_HLE_INT(__ct__14dPropelParts_cFv, A(0), PRP_SIZE) { prp_ctor(GM_PASS); }
GM_HLE_INT(create__14dPropelParts_cFP8dActor_c, A(0), PRP_SIZE) { prp_create(GM_PASS); }
GM_HLE_INT(update__14dPropelParts_cFRC6mMtx_c, A(0), PRP_SIZE) { prp_update(GM_PASS); }
GM_HLE_INT(fn_800D8420, A(0), PRP_SIZE) { prp_effect(GM_PASS); }
GM_HLE_INT(isMode__14dPropelParts_cFQ214dPropelParts_c6Mode_e, A(0), PRP_SIZE) { prp_isMode(GM_PASS); }
GM_HLE_INT(finalizePropelFly__14dPropelParts_cFs, A(0), PRP_SIZE) { prp_finalizePropelFly(GM_PASS); }
GM_HLE_INT(fn_800D8540, A(0), PRP_SIZE) { prp_dtor(GM_PASS); }
GM_HLE_INT(fn_800D85D0, A(0), PSW_SIZE) { psw_ctor(GM_PASS); }
GM_HLE_INT(fn_800D85F0, A(0), PSW_SIZE) { psw_dtor(GM_PASS); }
GM_HLE_INT(fn_800D8640, A(0), PSW_SIZE) { psw_load(GM_PASS); }
GM_HLE_INT(fn_800D8670, A(0), PSW_SIZE) { psw_execute(GM_PASS); }
GM_HLE_INT(fn_800D8680, A(0), PSW_SIZE) { psw_count(GM_PASS); }
GM_HLE_INT(fn_800D8780, A(0), PSW_SIZE) { psw_save(GM_PASS); }
GM_HLE_INT(fn_800D87B0, A(0), PSW_SIZE) { psw_isOn(GM_PASS); }
GM_HLE_INT(fn_800D87D0, A(0), PSW_SIZE) { psw_isAnyOn(GM_PASS); }
GM_HLE_INT(fn_800D87F0, A(0), PSW_SIZE) { psw_getTimer(GM_PASS); }
GM_HLE_INT(fn_800D8800, A(0), PSW_SIZE) { psw_start(GM_PASS); }
GM_HLE_INT(fn_800D8820, A(0), PSW_SIZE) { psw_stop(GM_PASS); }
GM_HLE_INT(fn_800D8840, A(0), PSW_SIZE) { psw_setTimer(GM_PASS); }
GM_HLE_INT(fn_800D8850, A(0), QK_SIZE) { qk_setQuake(GM_PASS); }
GM_HLE_INT(fn_800D8960, A(0), QK_SIZE) { qk_setQuakeAll(GM_PASS); }
GM_HLE_INT(fn_800D8A80, A(0), QK_SIZE) { qk_stopQuake(GM_PASS); }
GM_HLE_INT(fn_800D8B00, A(0), QK_SIZE) { qk_startShock(GM_PASS); }
GM_HLE_INT(shockMotor__8dQuake_cFScQ28dQuake_c12TYPE_SHOCK_eib, A(0), QK_SIZE) { qk_shockMotor(GM_PASS); }
GM_HLE_INT(startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib, A(0), QK_SIZE) { qk_startShockAll(GM_PASS); }
GM_HLE_INT(fn_800D8D30, A(0), QK_SIZE) { qk_startPattern(GM_PASS); }
GM_HLE_INT(fn_800D8E40, A(0), QK_SIZE) { qk_shockScreen(GM_PASS); }
GM_HLE_INT(fn_800D8EA0, A(0), QK_SIZE) { pt_selftest(GM_PASS); pd_directed(GM_PASS); qk_execute(GM_PASS); }
GM_HLE_INT(fn_8014A6F0, 0, 0) { ice_classInit(GM_PASS); }
GM_HLE_INT(fn_8014A960, A(0), ICE_SIZE) { ice_create(GM_PASS); }
GM_HLE_INT(fn_8014AAF0, A(0), ICE_SIZE) { ice_createModel(GM_PASS); }
GM_HLE_INT(fn_8014ABF0, A(0), ICE_SIZE) { ice_deleteReady(GM_PASS); }
GM_HLE_INT(fn_8014AC00, A(0), ICE_SIZE) { ice_doDelete(GM_PASS); }
GM_HLE_INT(fn_8014AC10, A(0), ICE_SIZE) { ice_shake(GM_PASS); }
GM_HLE_INT(fn_8014ADB0, A(0), ICE_SIZE) { ice_execute(GM_PASS); }
GM_HLE_INT(fn_8014AE30, A(0), ICE_SIZE) { ice_breakIce(GM_PASS); }
GM_HLE_INT(setRevivalBreakIce__10daPlyIce_cFv, A(0), ICE_SIZE) { ice_setRevivalBreakIce(GM_PASS); }
GM_HLE_INT(fn_8014AFC0, A(0), ICE_SIZE) { ice_checkBreak(GM_PASS); }
GM_HLE_INT(fn_8014B000, 0, 0) { ice_ride_cb_f(GM_PASS); }
GM_HLE_INT(fn_8014B020, 0, 0) { ice_ride_cb_h(GM_PASS); }
GM_HLE_INT(fn_8014B040, 0, 0) { ice_ride_cb_w(GM_PASS); }
GM_HLE_INT(fn_8014B060, A(0), ICE_SIZE) { ice_draw(GM_PASS); }
GM_HLE_INT(fn_8014B130, A(0), ICE_SIZE) { ice_dtor(GM_PASS); }
GM_HLE_INT(fn_8005E780, A(0), KEY_SIZE) { key_u8_23(GM_PASS); }
GM_HLE_INT(fn_800D32F0, A(0), PM_SIZE) { pm_getFiles(GM_PASS); }
GM_HLE_INT(StartAnimOrig, A(0), MB_SIZE) { mb_setAnm(GM_PASS); }
GM_HLE_INT(fn_800D6D10, A(0), MG_SIZE) { mm_createMdl(GM_PASS); }
GM_HLE_INT(__dt__11dPyMdlMng_cFv, A(0), MG_SIZE) { mm_dtor(GM_PASS); }
GM_HLE_INT(draw__11dPyMdlMng_cFv, A(0), MG_SIZE) { mm_draw(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=plparts)
   124 functions that work on their object alone (no effects, no model): over a scratch object filled
   with random words (PT_WORDS: indices and counters kept in range), compared, and put back. Runs once,
   from dQuake_c::execute's entry (every course). */
#define PT_SCRATCH          0x80380000u         /* (as the other self-tests) */
#define PT_SIZE             4096
#define PT_ARG_P            (PT_SCRATCH + 3072) /* what pointer arguments point at */
#define PT_ARG_Q            (PT_SCRATCH + 3200)
#define PT_ROUNDS           300
#define PT_ANMS             177
#define PT_SHOCKS           9
static const gm_test_t pt_tests[] = {
    GM_TEST(fn_8005DFD0, 0, ""), GM_TEST(fn_8005E030, 0, ""),
    GM_TEST(setFlag__14dPlayerInput_cFQ214dPlayerInput_c5Flags, 0, "k"), GM_TEST(fn_8005E460, 0, "k"),
    GM_TEST(fn_8005E480, 0, ""), GM_TEST(fn_8005E4A0, 0, ""), GM_TEST(fn_8005E4C0, 0, ""), GM_TEST(fn_8005E4D0, 0, ""),
    GM_TEST(fn_8005E4E0, 0, ""), GM_TEST(fn_8005E4F0, 0, ""), GM_TEST(fn_8005E500, 0, ""), GM_TEST(fn_8005E510, 0, ""),
    GM_TEST(fn_8005E520, 0, ""), GM_TEST(fn_8005E530, 0, ""), GM_TEST(fn_8005E540, 0, ""), GM_TEST(fn_8005E550, 0, ""),
    GM_TEST(fn_8005E560, 0, ""), GM_TEST(fn_8005E570, 0, ""), GM_TEST(fn_8005E580, 0, ""), GM_TEST(fn_8005E590, 0, ""),
    GM_TEST(fn_8005E5D0, 0, ""), GM_TEST(fn_8005E610, 0, ""), GM_TEST(fn_8005E620, 0, ""), GM_TEST(fn_8005E630, 0, ""),
    GM_TEST(fn_8005E680, 0, ""), GM_TEST(fn_8005E690, 0, ""), GM_TEST(fn_8005E6E0, 0, ""), GM_TEST(fn_8005E6F0, 0, ""),
    GM_TEST(fn_8005E740, 0, ""), GM_TEST(fn_8005E770, 0, ""), GM_TEST(fn_8005E780, 0, ""), GM_TEST(fn_8005E790, 0, ""),
    GM_TEST(fn_8005E7A0, 0, "P"),
    GM_TEST(fn_8005E830, 0, ""), GM_TEST(fn_8005E840, 0, ""), GM_TEST(fn_8005E890, 0, ""), GM_TEST(fn_8005E8B0, 0, "n"),
    GM_TEST(setPermanentForcedButtons__14dPlayerInput_cFUi, 0, "v"),
    GM_TEST(unsetPermanentForcedButtons__14dPlayerInput_cFUi, 0, "v"),
    GM_TEST(setTransientForcedButtons__14dPlayerInput_cFUi, 0, "v"), GM_TEST(fn_8005E980, 0, ""),
    GM_TEST(changeHioType__16dPyMdlBase_HIO_cFUc, 0, "k"), GM_TEST(getValue__16dPyMdlBase_HIO_cF14dPyModelData_sUc, 0, "Pk"),
    GM_TEST(fn_8005DC80, 0, ""), GM_TEST(fn_8005DCA0, 0, "a"), GM_TEST(fn_8005DDC0, 0, "S"), GM_TEST(fn_8005DED0, 0, ""),
    GM_TEST(fn_8005D880, 0, "b"), GM_TEST(setHeadID__11dMarioMdl_cFQ211dMarioMdl_c10HeadType_e, 0, "b"),
    GM_TEST(fn_800CAA70, 0, ""), GM_TEST(fn_800CB080, 0, "P"), GM_TEST(fn_800CB470, 0, ""), GM_TEST(fn_800CCD90, 0, ""),
    GM_TEST(fn_800D0910, 0, ""), GM_TEST(fn_800D0B20, 0, "b"), GM_TEST(GXGetTexObjMipMap, 0, ""), GM_TEST(fn_800D0BF0, 0, ""),
    GM_TEST(set__5dPc_cFP8dActor_cUc, 0, "Pk"), GM_TEST(chkTimer__5dPc_cFv, 0, ""), GM_TEST(fn_800D2390, 0, ""),
    GM_TEST(fn_800D3CB0, 0, ""), GM_TEST(fn_800D4660, 0, "e"), GM_TEST(fn_800D5640, 0, "i"), GM_TEST(fn_800D5BE0, 0, ""),
    GM_TEST(fn_800D6C70, 0, ""), GM_TEST(fn_800D6C80, 0, ""), GM_TEST(fn_800D6A30, 0, ""),
    GM_TEST(__ct__18dPlayerOrchestra_cFv, 0, ""), GM_TEST(init__18dPlayerOrchestra_cFi, 0, "p"),
    GM_TEST(fn_800D7350, 0, "kekke"), GM_TEST(fn_800D7480, 0, ""), GM_TEST(fn_800D74C0, 0, "PQnb"),
    GM_TEST(fn_800D75A0, 0, "PQnb"), GM_TEST(fn_800D7650, 0, "PQnb"), GM_TEST(fn_800D7720, 0, "PQnb"),
    GM_TEST(fn_800D7780, 0, ""), GM_TEST(fn_800D7B80, 0, ""), GM_TEST(fn_800D7BA0, 0, ""), GM_TEST(fn_800D80B0, 0, ""),
    GM_TEST(fn_800D80D0, 0, ""), GM_TEST(fn_800D81D0, 0, ""),
    GM_TEST(isMode__14dPropelParts_cFQ214dPropelParts_c6Mode_e, 0, "k"),
    GM_TEST(finalizePropelFly__14dPropelParts_cFs, 0, "h"), GM_TEST(fn_800D87B0, 0, "e"), GM_TEST(fn_800D87D0, 0, ""),
    GM_TEST(fn_800D87F0, 0, "S"), GM_TEST(fn_800D8800, 0, "Sv"), GM_TEST(fn_800D8820, 0, "S"), GM_TEST(fn_800D8840, 0, "Sv"),
    GM_TEST(fn_800D8E40, 0, "pqk"), GM_TEST(fn_800CB070, 0, "PQ"), GM_TEST(fn_800CB220, 0, "PQ"),
    GM_TEST(fn_800CC570, 0, "PQ"), GM_TEST(fn_800CC5E0, 0, "PQ"), GM_TEST(fn_800CC690, 0, "PQ"),
    GM_TEST(fn_800CC710, 0, "PQ"), GM_TEST(fn_800CC800, 0, "PQ"), GM_TEST(fn_800CC850, 0, "PQ"),
    GM_TEST(fn_800D3270, 0, "PQ"), GM_TEST(fn_800D4780, 0, "PQ"), GM_TEST(fn_800D5630, 0, "PQ"),
    GM_TEST(fn_800D5650, 0, "PQ"), GM_TEST(fn_800D5660, 0, "PQ"), GM_TEST(fn_800D5670, 0, "PQ"),
    GM_TEST(fn_800D5780, 0, "PQ"), GM_TEST(fn_800D5B80, 0, "PQ"), GM_TEST(fn_800D5BD0, 0, "PQ"),
    GM_TEST(fn_800D61E0, 0, "PQ"), GM_TEST(fn_800D61F0, 0, "PQ"), GM_TEST(fn_800D65A0, 0, "PQ"),
    GM_TEST(fn_800D65B0, 0, "PQ"), GM_TEST(fn_800D65C0, 0, "PQ"), GM_TEST(fn_800D65D0, 0, "PQ"),
    GM_TEST(fn_800D6830, 0, "PQ"), GM_TEST(fn_800D6C00, 0, "PQ"), GM_TEST(fn_800D6C10, 0, "PQ"),
    GM_TEST(fn_800D6C20, 0, "PQ"), GM_TEST(fn_800D6C30, 0, "PQ"), GM_TEST(fn_800D6C40, 0, "PQ"),
    GM_TEST(fn_800D6C50, 0, "PQ"), GM_TEST(fn_800D6C60, 0, "PQ"), GM_TEST(fn_800D6C90, 0, "PQ"),
    GM_TEST(fn_800D6CA0, 0, "PQ"), GM_TEST(fn_800D6CB0, 0, "PQ"),
};
static void pt_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < PT_SIZE; a += 4) {
        const uint32_t r = gm_rand();
        if (r % 4 == 0) gm_set_u32(PT_SCRATCH + a, gm_rand());
        else if (r % 4 == 1) gm_set_u32(PT_SCRATCH + a, gm_rand() % 64);
        else gm_set_f32(PT_SCRATCH + a, ((float)(gm_rand() % 4096) - 2048.0f) / 16.0f);
    }
    gm_set_u32(PT_SCRATCH + KEY_REMOCON, gm_rand() % 5 - 1);     /* (a remote or none; a vtable for the others: not used) */
    gm_set_u32(PT_SCRATCH + PM_MDL_NO, gm_rand() % 4);
    gm_set_u8(PT_SCRATCH + GC_TO, (uint8_t)(gm_rand() & 1));
}
static uint32_t pt_arg(char k) {
    if (k == 'P') return PT_ARG_P;
    if (k == 'Q') return PT_ARG_Q;
    if (k == 'a') return gm_rand() % PT_ANMS;
    if (k == 'q') return gm_rand() % PT_SHOCKS;
    return 0xDEADBEEFu;
}
static void pt_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("plparts")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { PT_SCRATCH, PT_SIZE };
    const gm_selftest_t t = { "plparts", pt_tests, (int)(sizeof pt_tests / sizeof *pt_tests), PT_ROUNDS, r, 1, pt_randomize, pt_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}

/* ================================================================== the directed test (RT_TEST_PLPARTS, inert without it)
   RT_TEST_PLPARTS="<frame>:<what>[:<n>][;...]": on player 1, once the game has shown <frame> frames (in
   a course, from dQuake_c::execute's entry: leave fn_800D8EA0 out of an orig: list) - what no input
   reaches by itself. <what>:
     mode <n>     the power-up n (dAcPy_c::setPowerup: 0 small, 1 super, 2 fire, 3 mini, 4 propeller,
                  5 penguin, 6 ice) - each model, its animations and the propeller
     star <n>     the star for n frames (PD_STAR_FRAMES): its colours and effects
     freeze       frozen in ice (dAcPy_c::setDamage2, the ice hit): daPlyIce_c
     quake <n>    dQuake_c's long quake n for everyone;  stop: its end
     shock <n>    startShockAll(n), the POW's and the Mini-Game's lengths;  pattern <n>: a rumble pattern
     pswitch <n>  P switch n runs for PD_PSW_FRAMES frames
     orchestra    a dPlayerOrchestra_c of its own for player 1, updated every frame from then on */
#include <stdio.h>
#define PD_SET_POWERUP      0x801467B0u         /* dAcPy_c::setPowerup(this, powerup) */
#define PD_SET_STAR         0x80145BD0u         /* dAcPy_c::setStarBase(this, 0, timer) */
#define PD_SET_DAMAGE2      0x801462A0u         /* dAcPy_c::setDamage2(this, actor, type) */
#define PD_DAMAGE_FREEZE    16              /* straight into StateID_IceDamage (NSMBW-Decomp: DAMAGE_10) */
#define PD_GET_PLAYER       0x8005F900u         /* daPyMng_c::getPlayer(i) */
#define PD_ALLOC            0x801628C0u         /* AllocateMemoryBlock(size): the game heap */
#define PD_PSW_FRAMES       200
#define PD_STAR_FRAMES      300
#define PD_MAX              32
enum { PD_MODE, PD_STAR, PD_FREEZE, PD_QUAKE, PD_STOP, PD_SHOCK, PD_PATTERN, PD_PSWITCH, PD_ORCHESTRA, PD_KINDS };
typedef struct { unsigned long long frame; int what; uint32_t n; int done; } pd_action_t;
static void pd_directed(GM_CTX) {
    static const char *const names[PD_KINDS] = { "mode", "star", "freeze", "quake", "stop", "shock", "pattern", "pswitch", "orchestra" };
    static pd_action_t t[PD_MAX];
    static int n = -1;
    static uint32_t orc;
    if (n < 0) {
        n = 0;
        const char *e = getenv("RT_TEST_PLPARTS");
        while (e && *e && n < PD_MAX) {
            char what[16] = ""; pd_action_t *a = &t[n]; memset(a, 0, sizeof *a);
            if (sscanf(e, "%llu:%15[a-z]:%u", &a->frame, what, &a->n) >= 2)
                for (int k = 0; k < PD_KINDS; k++) if (!strcmp(what, names[k])) { a->what = k; n++; break; }
            e = strchr(e, ';');
            if (e) e++;
        }
    }
    if (!n) return;
    const ppc_context keep = *ctx;
    const gptr quake = gm_u32(QUAKE_P);
    for (int i = 0; i < n; i++) {
        pd_action_t *a = &t[i];
        if (a->done || g_frames_presented < a->frame) continue;
        const gptr pl = rt_gcall(ctx, base, PD_GET_PLAYER, 1, 0);
        if (!pl) continue;
        a->done = 1;
        rt_log("test", "RT_TEST_PLPARTS: %s %u", names[a->what], a->n);
        switch (a->what) {
        case PD_MODE:    rt_gcall(ctx, base, PD_SET_POWERUP, 2, pl, a->n); break;
        case PD_STAR:    rt_gcall(ctx, base, PD_SET_STAR, 3, pl, 0, a->n ? a->n : PD_STAR_FRAMES); break;
        case PD_FREEZE:  rt_gcall(ctx, base, PD_SET_DAMAGE2, 3, pl, pl, PD_DAMAGE_FREEZE); break;
        case PD_QUAKE:   rt_gcall(ctx, base, 0x800D8960u, 4, quake, a->n, 3, 0); rt_gcall(ctx, base, 0x800D8850u, 5, quake, 0, a->n, 3, 0); break;
        case PD_STOP:    rt_gcall(ctx, base, 0x800D8A80u, 1, quake); break;
        case PD_SHOCK:   rt_gcall(ctx, base, 0x800D8C60u, 5, quake, a->n, 3, QF_POW | QF_MPGP, 0); rt_gcall(ctx, base, 0x800D8B00u, 6, quake, 0, a->n, 3, 0, 0); break;
        case PD_PATTERN: rt_gcall(ctx, base, 0x800D8D30u, 5, quake, 0, 0, 0, 0); rt_gcall(ctx, base, 0x800D8D30u, 5, quake, (uint32_t)-1, 0, 0, 0); break;
        case PD_PSWITCH: if (gm_u32(PSW_MNG_P)) rt_gcall(ctx, base, 0x800D8800u, 3, gm_u32(PSW_MNG_P), a->n % 3, PD_PSW_FRAMES); break;
        case PD_ORCHESTRA:
            orc = rt_gcall(ctx, base, PD_ALLOC, 1, OR_SIZE);
            if (orc) { rt_gcall(ctx, base, 0x800D70A0u, 1, orc); rt_gcall(ctx, base, 0x800D70C0u, 2, orc, 0); }
            break;
        }
    }
    if (orc) rt_gcall(ctx, base, 0x800D70E0u, 1, orc);
    *ctx = keep;
}
