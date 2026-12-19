/* gm_d_enemy_boss_effects.c - Bowser Jr.'s fights and the effects in the main program (track B, stage 6:
 * docs/DECOMP.md; STOCK.md stage 6; HANDOFF_dol-enemy-boss-effects.md). 347 functions, recompiled only before.
 *
 *   0x8008F920-0x8008FE2F  dEf (the rest): the effects' names by the number of players, dLevelEffect_c
 *   0x8008FE30-0x80092BFF  dEffectBreakMgr_c / dEffActorMng_c and its effect actors (by use): the pieces of blocks,
 *                          tiles, ice and chains, the splashes on water
 *   0x80092C00-0x80092F0F  BGGMEffectRenderer and the other effect renderer (by use)
 *   0x80092F10-0x80094E7F  EffectManager_c
 *   0x8009ACA0-0x8009E66F  dEnBossKoopaJrBase_c, Bowser Jr. (the base of EN_BOSS_KOOPA_JR_A / B / C: gm_boss_04.c)
 *   0x800A2870-0x800A2B6F  dEnFumiProc_c, the stomp check
 *   0x800A2B70-0x800A70AF  dEnJrClownBase_c, the Junior Clown Car
 *
 * Not here: the StateID template copies in these ranges (gm_state_ids.c).
 *
 * Names from NSMBW-Decomp's headers and the symbol map where they exist (names only), otherwise "(by use)".
 * Converted from the recompiled bodies by a script (structured, no gotos), then named. Register-exact
 * (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_i2.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

/* ---- addresses: the constants (f32 / f64 in .sdata2), the game's variables and tables */
#define MVEC_DTOR                   0x8000FBF0u /* mVec3_c::~mVec3_c */
#define TILE_CTOR                   0x800145B0u /* TileRenderer::TileRenderer */
#define TILE_DTOR                   0x800145F0u /* TileRenderer::~TileRenderer */
#define MVEC_CTOR                   0x80015E30u /* mVec3_c::mVec3_c */
#define LEVEL_EFFECT_DTOR_2         0x80032A30u
#define EFFECT_DTOR                 0x80046410u /* mEf::effect_c::~effect_c */
#define COPY_TEX_DTOR               0x80088FD0u
#define DDVD_LOADER_C_CT            0x8008F140u /* dDvdLoader_c::dDvdLoader_c */
#define DDVD_LOADER_C_DT            0x8008F170u /* dDvdLoader_c::~dDvdLoader_c */
#define BB_PIECE_DTOR               0x800908B0u /* bb_piece_dtor */
#define TB_BGREF_DTOR               0x80091040u /* tb_bgref_dtor */
#define TB_PIECE_DTOR               0x800910C0u /* tb_piece_dtor */
#define PIECE_CTOR                  0x80092700u /* em_piece_ctor */
#define BGREF_CTOR                  0x80092710u /* em_bgref_ctor */
#define CLR_CTOR                    0x80092970u /* em_clr_ctor */
#define PIECE_CTOR_2                0x800929E0u /* em_piece_ctor_2 */
#define FX_EFFECT_DTOR              0x80094DE0u /* fx_effect_dtor */
#define BREFFS_DTOR                 0x80094E40u /* fx_breffs_dtor */
#define BREFTS_DTOR                 0x80094E60u /* fx_brefts_dtor */
#define EFFECT_CTOR                 0x8009AEC0u /* jr_effect_ctor */
#define JR_STATE_DTOR               0x8009E6D0u /* a StateID's destructor */
#define CL_STATE_DTOR               0x800A7110u /* a StateID's destructor */
#define CLR_DTOR                    0x80165E70u /* m3d::anmMatClr_c::~anmMatClr_c */
#define MDL_CTOR                    0x80169CD0u /* m3d::mdl_c::mdl_c */
#define MDL_DTOR                    0x80169D20u /* m3d::mdl_c::~mdl_c */
#define SMDL_CTOR                   0x8016A2F0u /* m3d::smdl_c::smdl_c */
#define SMDL_DTOR                   0x8016A340u /* m3d::smdl_c::~smdl_c */
#define BB_MDL_HEAPS                0x802F0130u /* u32 [9]: the size of a model by the kind */
#define TB_TILE_NOS                 0x802F03D8u /* u16 [9][4]: the tiles of the pieces by the colour */
#define EFFECT_BREFFS               0x802F0420u /* char * [14] */
#define EFFECT_BREFTS               0x802F0458u /* char * [14] */
#define JR_PARAM                    0x802F04C0u /* Bowser Jr.'s parameters */
#define FUMI_SPEEDS                 0x802F07C0u /* f32 [2][9]: the speed for a stomp by the kind */
#define CL_PARAM                    0x802F0808u /* the car's parameters */
#define NW4R_G3D_SCNMDL_TYPE_NAME   0x802F8FF0u /* nw4r::g3d::ScnMdl::TYPE_NAME (rodata) */
#define VT_ANM_CHR                  0x80303408u /* m3d::anmChr_c's vtable */
#define VT_EFFECT                   0x80308A80u /* mEf::effect_c's vtable */
#define VT_COPY_TEX                 0x80310A78u
#define VT_DEF_DLEVELEFFECT_C       0x80310ED8u /* __vt__Q23dEf14dLevelEffect_c */
#define BB_NAMES                    0x80310F98u /* the blocks' names [9], archives (+ 96, + 288), models (+ 720) */
#define VT_BB                       0x80311320u /* the breaking blocks' vtable */
#define VT_EA                       0x8031133Cu /* the base's vtable */
#define TB_PATTERNS                 0x80311358u /* the pieces' places and speeds [2] */
#define VT_TB                       0x80311368u
#define IP_NAMES                    0x80311388u /* the ice's names, archives (+ 24, + 88), models (+ 240) */
#define VT_IP                       0x803114A8u
#define STR_WANWAN_BRRES            0x80311500u /* "g3d/wanwan.brres" */
#define VT_WC                       0x80311514u
#define WATER_EFFECTS               0x803115C8u /* char * [8]: the splashes by the kind */
#define VT_WS                       0x803115E8u
#define FX_STRINGS                  0x80311650u /* the effect files' names and the shared effects' (+ 992 coin, + 1008 blue coin, + 1028 ice miss, + 1048 players' hit) */
#define FX_GROUP_DRAWS              0x80311A74u /* the jump table by the group [15] */
#define STR_QUICKSAND               0x80311AB0u /* "Wm_en_quicksand" */
#define STR_KILLERSMOKE             0x80311AC0u /* "Wm_en_killersmoke" */
#define STR_KILLERSHOT              0x80311AD4u /* "Wm_en_killershot" */
#define STR_ICICLE                  0x80311AE8u /* "Wm_ob_icicle" */
#define STR_FIREBALL_B              0x80311AF8u /* "Wm_mr_fireball_b" */
#define STR_FIREBALL_A              0x80311B0Cu /* "Wm_mr_fireball_a" */
#define STR_ICEBALL_B               0x80311B20u /* "Wm_mr_iceball_b" */
#define STR_ICEBALL_A               0x80311B30u /* "Wm_mr_iceball_a" */
#define STR_FALLSMOKE_S             0x80311B40u /* "Wm_ob_fallsmoke_s" */
#define STR_FALLSMOKE               0x80311B58u /* "Wm_ob_fallsmoke" */
#define STR_FALLSMOKE_BIG           0x80311B68u /* "Wm_ob_fallsmoke_big" */
#define VT_FX_CREATOR               0x80311B7Cu /* EffectManager_c's emitter creator */
#define STR_JR_BRRES                0x80312640u /* "g3d/koopaJr.brres" */
#define STR_DAMAGE_S                0x80312654u /* "damage_s" */
#define STR_JR_DAMAGE               0x80312660u /* "Wm_jr_damage" */
#define STR_JR_DAMAGESPIN02         0x80312670u /* "Wm_jr_damagespin02" */
#define STR_JR_DAMAGESPIN01         0x80312684u /* "Wm_jr_damagespin01" */
#define STR_JR_LANDSMOKE            0x80312698u /* "Wm_jr_landsmoke" */
#define STR_JR_JUMPSTART            0x803126A8u /* "Wm_jr_jumpstart" */
#define STR_JR_SWEAT                0x803126B8u /* "Wm_jr_sweat" */
#define STR_JR_BREAKSMOKE           0x803126C4u /* "Wm_jr_breaksmoke" */
#define STR_CLOWN_DAMAGE_S          0x803126D8u /* "clown_damage_s" */
#define STR_CLOWN_DAMAGE_DOWN       0x803126E8u /* "clown_damage_down" */
#define STR_CLOWN_DAMAGE_UP         0x80312700u /* "clown_damage_up" */
#define STR_CLOWN_SQUAT             0x80312710u /* "clown_squat" */
#define STR_CLOWN_FIRE              0x8031271Cu /* "clown_fire" */
#define STR_CLOWN_WAIT              0x80312728u /* "clown_wait" */
#define STR_JR_ALL_ROOT             0x80312734u /* "koopaJr_all_root" */
#define VT_JR                       0x80312748u /* dEnBossKoopaJrBase_c's vtable */
#define VT_JR_CB                    0x80312B78u
#define VT_JR_LIFE                  0x80312B90u
#define VT_JR_STATE                 0x80313088u /* sFStateVirtualID_c<dEnBossKoopaJrBase_c>'s vtable */
#define STR_CLOWN_BRRES             0x80313700u /* "g3d/koopaJr_clown.brres" */
#define STR_CLOWN                   0x80313718u /* "koopaJr_clown" */
#define STR_JR_PROPELLER            0x80313728u /* "Wm_jr_propeller" */
#define STR_JR_PLAYERSPIN           0x80313738u /* "Wm_jr_playerspin" */
#define STR_CL_BREAKSMOKE           0x8031374Cu /* "Wm_jr_breaksmoke" */
#define VT_CL                       0x80313760u /* dEnJrClownBase_c's vtable */
#define VT_CL_CB                    0x80313B18u
#define VT_ANM_VIS                  0x80313BE8u /* m3d::anmVis_c's vtable */
#define VT_CL_STATE                 0x80313E68u
#define VT_ANM_MAT_CLR              0x80329518u /* m3d::anmMatClr_c's vtable */
#define VT_ANM_TEX_PAT              0x80329548u /* m3d::anmTexPat_c's vtable */
#define VT_ANM_TEX_SRT              0x80329578u /* m3d::anmTexSrt_c's vtable */
#define VT_BANM                     0x803295D8u /* m3d::banm_c's vtable */
#define VT_FX_EFFECT                0x803297F8u /* the shared effects' vtable */
#define VT_FX_EFFECT_2              0x8032989Cu /* ... of those that are created each time */
#define LEVEL_EFFECT_VT             0x80329958u /* mEf::levelEffect_c's vtable */
#define BB_OFS                      0x80356000u /* f32 [4][2]: the pieces' places (made at the first call) */
#define BB_SPEEDS                   0x80356020u /* f32 [2][4][2]: their speeds (likewise) */
#define IP_SPEEDS                   0x80356060u /* f32 [2][4][2] (likewise) */
#define WC_SPEEDS                   0x803560A0u /* f32 [6][2] (likewise) */
#define FX_BSS                      0x803560D0u /* EffectManager_c's .bss: the effects and their destructors' registrations */
#define FX_COIN                     0x803560DCu
#define FX_BLUE_COIN                0x803561FCu
#define FX_ICE_MISS                 0x8035631Cu
#define FX_QUICKSAND                0x80356440u
#define FX_KILLER_SMOKE             0x80356588u
#define FX_KILLER_SHOT              0x803566D0u
#define FX_ICICLE                   0x80356818u
#define FX_VS_HIT                   0x8035695Cu
#define FX_FALL_SMOKE_S             0x80356A80u
#define FX_FALL_SMOKE               0x80356BC8u
#define FX_FALL_SMOKE_BIG           0x80356D10u
#define FX_FIREBALL_B               0x80356E58u
#define FX_FIREBALL_A               0x80356FA0u
#define FX_ICEBALL_B                0x803570E8u
#define FX_ICEBALL_A                0x80357230u
#define FX_RESOURCES                0x80357368u /* the file slots [14] */
#define FX_BREFF_LOADERS            0x803573B0u /* dDvdLoader_c [14] */
#define FX_BREFT_LOADERS            0x803574D8u /* dDvdLoader_c [14] */
#define FX_COPY_TEX                 0x803575FCu /* the copied screen's texture (m3d::capTexture, by use) */
#define JR_STATES                   0x80357868u /* the StateIDs' registrations (64 bytes each, the StateID at + 12) */
#define JR_STATE_MOVE               0x803578F4u /* dEnBossKoopaJrBase_c::StateID_Move */
#define JR_STATE_DEFAULT_HIT_ROT    0x80357934u /* dEnBossKoopaJrBase_c::StateID_DefaultHitRot */
#define JR_STATE_FUMI_HIT_ROT       0x80357974u /* dEnBossKoopaJrBase_c::StateID_FumiHitRot */
#define JR_STATE_FUMI_HIT_ROT_DAMP  0x803579B4u /* dEnBossKoopaJrBase_c::StateID_FumiHitRotDamp */
#define JR_STATE_FUMI_HIT_ROT_END   0x803579F4u /* dEnBossKoopaJrBase_c::StateID_FumiHitRotEnd */
#define JR_STATE_FIRE               0x80357A34u /* dEnBossKoopaJrBase_c::StateID_Fire */
#define JR_STATE_DIE_FALL           0x80357AB4u /* dEnBossKoopaJrBase_c::StateID_DieFall */
#define CL_STATES                   0x80357DD0u
#define CL_STATE_DEMO_WAIT          0x80357DDCu /* dEnJrClownBase_c::StateID_DemoWait */
#define CL_STATE_MOVE               0x80357E5Cu /* dEnJrClownBase_c::StateID_Move */
#define CL_STATE_DAMAGED            0x80357E9Cu /* dEnJrClownBase_c::StateID_Damaged */
#define CL_STATE_FUMI_HIT           0x80357EDCu /* dEnJrClownBase_c::StateID_FumiHit */
#define CL_STATE_FIRE               0x80357F5Cu /* dEnJrClownBase_c::StateID_Fire */
#define CL_STATE_DIE_FALL           0x80357F9Cu /* dEnJrClownBase_c::StateID_DieFall */
#define DSTATEBASE_C_MNOSTATE       0x80377A04u /* dStateBase_c::mNoState */
#define MHEAP_GAMEHEAPS             0x80377C48u /* mHeap::gameHeaps */
#define STR_WM_01                   0x80427A10u /* "Wm_01_" */
#define STR_WM_02                   0x80427A18u /* "Wm_02_" */
#define STR_WM_03                   0x80427A20u /* "Wm_03_" */
#define EF_PLAYER_NO                0x80427A38u /* s32 (sdata, r13 -31816, by use): the player whose effect is being made, -1 none */
#define WC_MDL_NAMES                0x80427A28u /* char * [2]: "wanwan_chainA", "wanwan_chainB" */
#define STR_WANWAN                  0x80427A30u /* "wanwan" */
#define FX_PLAYER                   0x80427A38u /* s32: the player the next emitters are for (-1: none) */
#define STR_KOOPA_JR                0x80427A40u /* "koopaJr" */
#define STR_WAIT                    0x80427A48u /* "wait" */
#define STR_FACE_1                  0x80427A50u /* "face_1" */
#define STR_ARM_L1                  0x80427A58u /* "arm_l1" */
#define STR_ARM_R1                  0x80427A60u /* "arm_r1" */
#define STR_LEG_L1                  0x80427A68u /* "leg_l1" */
#define STR_LEG_R1                  0x80427A70u /* "leg_r1" */
#define STR_GETIN                   0x80427A78u /* "getin" */
#define STR_FACE                    0x80427A80u /* "face" */
#define STR_DAMAGE                  0x80427A88u /* "damage" */
#define STR_WINK                    0x80427A90u /* "wink" */
#define STR_HIT                     0x80427A98u /* "hit" */
#define TIMESTOPFLAG                0x80429CFAu /* TimeStopFlag (sbss) */
#define ACTORMNG_P                  0x80429D40u /* dActorMng_c::m_instance */
#define DAUDIO_G_PSNDOBJEMY         0x80429D5Cu /* dAudio::g_pSndObjEmy */
#define DBG_C_M_BG_P                0x80429DD0u /* dBg_c::m_bg_p */
#define DBGPARAMETER_C_MS_INSTANCE_P 0x80429E00u /* dBgParameter_c::ms_Instance_p */
#define BB_OFS_INIT                 0x80429ED0u /* u8 */
#define BB_SPEEDS_INIT              0x80429ED1u /* u8 */
#define IP_SPEEDS_INIT              0x80429ED8u /* u8 */
#define WC_SPEEDS_INIT              0x80429EE0u /* u8 */
#define DEFFACTORMNG_C_M_INSTANCE   0x80429EE8u /* dEffActorMng_c::m_instance (sbss) */
#define EA_LIST                     0x80429EF0u /* the effect actors: first, last */
#define FX_COPY_VTX                 0x80429EF8u /* the copied screen's GX slot */
#define FX_FIRST_CALC               0x80429EF9u /* u8 EffectManager_c::m_firstCalc */
#define ENEMYMNG_P                  0x80429F10u /* dEnemyMng_c::m_instance */
#define INFO_P                      0x80429F7Cu /* dInfo_c::m_instance */
#define FREE_MODE_P                 0x80429FB0u /* (by use) the free mode's counters */
#define TS_RES_MNG_P                0x8042A038u /* (the dResMng_c pointer: the archives) */
#define SCOREMNG_P                  0x8042A050u /* dScoreMng_c::m_instance */
#define SCSTAGE_P                   0x8042A1C8u /* dScStage_c::m_instance */
#define DSCSTAGE_C_M_ISSTAFFCREDIT  0x8042A21Fu /* dScStage_c::m_isStaffCredit */
#define FADER_P                     0x8042A440u /* mFader_c::mFader */
#define MVIDEO_M_VIDEO              0x8042A480u /* mVideo::m_video (sbss) */
#define SNDSCENEMGR_P               0x8042A4A8u /* SndSceneMgr::sInstance */
#define SCREEN_P                    0x8042AED0u /* (by use) + 8 / + 12 its half size, + 40 / + 44 the scale */
#define EGG_EFFECT_MANAGER_S_EFFECT_MANAGER 0x8042AFD0u /* EGG::EffectManager::sEffectManager */
#define F_M0_1875                   0x8042C050u /* -0.1875f */
#define F_0                         0x8042C054u /* 0f */
#define F_M4                        0x8042C058u /* -4f */
#define F_0_8                       0x8042C05Cu /* 0.8f */
#define F_1                         0x8042C060u /* 1f */
#define F_5500                      0x8042C064u /* 5500f */
#define F_16                        0x8042C068u /* 16f */
#define F_M8                        0x8042C06Cu /* -8f */
#define F_8                         0x8042C070u /* 8f */
#define F_M1                        0x8042C074u /* -1f */
#define F_2_5                       0x8042C078u /* 2.5f */
#define F_M0_5                      0x8042C07Cu /* -0.5f */
#define F_4_5                       0x8042C080u /* 4.5f */
#define F_0_75                      0x8042C084u /* 0.75f */
#define F_3_5                       0x8042C088u /* 3.5f */
#define F_1_25                      0x8042C08Cu /* 1.25f */
#define F_2                         0x8042C090u /* 2f */
#define F_M2                        0x8042C094u /* -2f */
#define F_4                         0x8042C098u /* 4f */
#define F_3                         0x8042C09Cu /* 3f */
#define F_0_5                       0x8042C0A0u /* 0.5f */
#define F_0_9                       0x8042C0A4u /* 0.9f */
#define F_M0_1875_TB                0x8042C0A8u /* -0.1875f */
#define F_0_TB                      0x8042C0ACu /* 0f */
#define F_M4_TB                     0x8042C0B0u /* -4f */
#define F_1_TB                      0x8042C0B4u /* 1f */
#define F_5500_TB                   0x8042C0B8u /* 5500f */
#define F_8_TB                      0x8042C0BCu /* 8f */
#define F_0_8_TB                    0x8042C0C0u /* 0.8f */
#define F_0_5_TB                    0x8042C0C4u /* 0.5f */
#define F_1_IP                      0x8042C0C8u /* 1f */
#define F_M0_1875_IP                0x8042C0CCu /* -0.1875f */
#define F_M4_IP                     0x8042C0D0u /* -4f */
#define F_M1_IP                     0x8042C0D4u /* -1f */
#define F_2_5_IP                    0x8042C0D8u /* 2.5f */
#define F_M0_5_IP                   0x8042C0DCu /* -0.5f */
#define F_4_5_IP                    0x8042C0E0u /* 4.5f */
#define F_0_75_IP                   0x8042C0E4u /* 0.75f */
#define F_3_5_IP                    0x8042C0E8u /* 3.5f */
#define F_1_25_IP                   0x8042C0ECu /* 1.25f */
#define F_2_IP                      0x8042C0F0u /* 2f */
#define F_M2_IP                     0x8042C0F4u /* -2f */
#define F_4_IP                      0x8042C0F8u /* 4f */
#define F_3_IP                      0x8042C0FCu /* 3f */
#define F_0_5_IP                    0x8042C100u /* 0.5f */
#define IP_ZERO                     0x8042C104u /* 0f */
#define F_1_5                       0x8042C108u /* 1.5f */
#define F_M0_1875_WC                0x8042C10Cu /* -0.1875f */
#define F_M4_WC                     0x8042C110u /* -4f */
#define WC_Z                        0x8042C114u /* 3250f */
#define F_M1_WC                     0x8042C118u /* -1f */
#define F_1_75                      0x8042C11Cu /* 1.75f */
#define F_M0_5_WC                   0x8042C120u /* -0.5f */
#define F_2_75                      0x8042C124u /* 2.75f */
#define F_M0_25                     0x8042C128u /* -0.25f */
#define F_2_25                      0x8042C12Cu /* 2.25f */
#define F_0_33                      0x8042C130u /* 0.33f */
#define F_0_5_WC                    0x8042C134u /* 0.5f */
#define F_0_85                      0x8042C138u /* 0.85f */
#define F_2_WC                      0x8042C13Cu /* 2f */
#define WC_ZERO                     0x8042C140u /* 0f */
#define F_0_6                       0x8042C148u /* 0.6f */
#define F_0_WS                      0x8042C14Cu /* 0f */
#define F_8_WS                      0x8042C150u /* 8f */
#define F_4_WS                      0x8042C154u /* 4f */
#define FX_F_0                      0x8042C168u /* 0f */
#define FX_F_1                      0x8042C16Cu /* 1f */
#define FX_F_320                    0x8042C170u /* 320f */
#define FX_F_228                    0x8042C174u /* 228f */
#define FX_F_416                    0x8042C178u /* 416f */
#define FX_F_0_5                    0x8042C17Cu /* 0.5f */
#define FX_F_M0_5                   0x8042C180u /* -0.5f */
#define FX_F_1000                   0x8042C184u /* 1000f */
#define FX_F_M1000                  0x8042C188u /* -1000f */
#define FX_F_2                      0x8042C18Cu /* 2f */
#define F_0_114035085               0x8042C190u /* 0.114035085f */
#define D_UINT_BIAS                 0x8042C198u /* 2^52: u32 -> float */
#define EN_MUKI                     0x8042C1A0u /* l_EnMuki (s8) */
#define BASE_ANGLE_Y                0x8042C1A4u /* l_base_angleY */
#define FALL_SPEED_X                0x8042C1B0u /* l_base_fall_speed_x[2] */
#define F_1_JR                      0x8042C234u /* 1f */
#define JR_F_0                      0x8042C238u /* 0f */
#define F_16_JR                     0x8042C23Cu /* 16f */
#define F_M16                       0x8042C240u /* -16f */
#define F_M6488                     0x8042C244u /* -6488f */
#define F_83                        0x8042C248u /* 83f */
#define F_5500_JR                   0x8042C24Cu /* 5500f */
#define F_64                        0x8042C250u /* 64f */
#define F_12                        0x8042C254u /* 12f */
#define F_0_4                       0x8042C258u /* 0.4f */
#define JR_F_0_01                   0x8042C25Cu /* 0.01f */
#define F_0_09                      0x8042C260u /* 0.09f */
#define F_0_1                       0x8042C264u /* 0.1f */
#define F_3_JR                      0x8042C268u /* 3f */
#define JR_INT_BIAS                 0x8042C270u /* 2^52 + 2^31: s32 -> float */
#define F_1_4                       0x8042C278u /* 1.4f */
#define F_0_7                       0x8042C27Cu /* 0.7f */
#define F_2_JR                      0x8042C280u /* 2f */
#define F_84                        0x8042C284u /* 84f */
#define F_1500                      0x8042C288u /* 1500f */
#define F_M0_15                     0x8042C28Cu /* -0.15f */
#define JR_F_0_001                  0x8042C290u /* 0.001f */
#define F_0_FP                      0x8042C328u /* 0f */
#define F_2_FP                      0x8042C32Cu /* 2f */
#define F_16_CL                     0x8042C330u /* 16f */
#define F_1_CL                      0x8042C334u /* 1f */
#define F_2_CL                      0x8042C338u /* 2f */
#define F_0_CL                      0x8042C33Cu /* 0f */
#define D_INT_BIAS                  0x8042C340u /* 2^52 + 2^31: s32 -> float */
#define F_180                       0x8042C348u /* 180f */
#define D_UINT_BIAS_CL              0x8042C350u /* 2^52: u32 -> float */
#define F_4096                      0x8042C358u /* 4096f */
#define F_1_5_CL                    0x8042C35Cu /* 1.5f */
#define F_M1_5                      0x8042C360u /* -1.5f */
#define F_M1_CL                     0x8042C364u /* -1f */
#define F_8192                      0x8042C368u /* 8192f */
#define F_0_9_CL                    0x8042C36Cu /* 0.9f */
#define F_0_75_CL                   0x8042C370u /* 0.75f */
#define F_0_05                      0x8042C374u /* 0.05f */
#define F_0_100000009               0x8042C378u /* 0.100000009f */
#define F_M32                       0x8042C37Cu /* -32f */
#define F_3064                      0x8042C380u /* 3064f */
#define F_M0_185                    0x8042C384u /* -0.185f */
#define F_0_01                      0x8042C388u /* 0.01f */
#define F_0_1_CL                    0x8042C38Cu /* 0.1f */
#define F_45                        0x8042C390u /* 45f */
#define F_0_6_CL                    0x8042C394u /* 0.6f */
#define F_256                       0x8042C398u /* 256f */
#define F_0_2                       0x8042C39Cu /* 0.2f */
#define F_0_99                      0x8042C3A0u /* 0.99f */
#define F_32                        0x8042C3A4u /* 32f */
#define F_M0_15_CL                  0x8042C3A8u /* -0.15f */
#define F_3_CL                      0x8042C3ACu /* 3f */
#define F_M5                        0x8042C3B0u /* -5f */
#define F_4500                      0x8042C3B4u /* 4500f */
#define F_0_15                      0x8042C3B8u /* 0.15f */
#define SCORE_OFS_X                 0x8042CC88u /* f32 dScoreMng_c::smc_SCORE_X */
#define SCORE_OFS_Y                 0x8042CC8Cu /* f32 dScoreMng_c::smc_SCORE_Y */
/* ---- an effect actor (by use, 96 bytes) */
#define EA_VTABLE                   0     /* u32 (by use) */
#define EA_POS                      4     /* mVec3_c */
#define EA_POS_Y                    8     /* f32 (by use) */
#define EA_POS_Z                    12    /* f32 (by use) */
#define EA_SPEED_Y                  20    /* f32 (by use) */
#define EA_SPEED_MIN_Y              32    /* f32 (by use) */
#define EA_GRAVITY                  60    /* f32 */
#define EA_PARAM                    68    /* u32: the kind and its options */
#define EA_LAYER                    76    /* s8 */
#define EA_DEAD                     80    /* s32: the manager deletes it */
#define EA_NODE                     84    /* the list: previous, next, owner */
/*   its virtual functions (the slot in the vtable) */
#define VT_EA_DTOR                  8
#define VT_EA_CREATE                12
#define VT_EA_EXECUTE               16
#define VT_EA_DRAW                  20
#define VT_EA_DESTROY               24
/* ---- a breaking block's pieces (by use, 732 bytes) */
#define BB_VTABLE                   0     /* u32 (by use) */
#define BB_POS                      4     /* mVec3_c */
#define BB_POS_Y                    8     /* f32 (by use) */
#define BB_POS_Z                    12    /* f32 (by use) */
#define BB_SPEED                    16    /* mVec3_c */
#define BB_SPEED_Y                  20    /* f32 (by use) */
#define BB_SPEED_Z                  24    /* f32 (by use) */
#define BB_SPEED_MIN                28    /* mVec3_c: y: the fastest fall */
#define BB_SPEED_MIN_Y              32    /* f32 (by use) */
#define BB_SPEED_MIN_Z              36    /* f32 (by use) */
#define BB_SCALE                    40    /* mVec3_c */
#define BB_ANGLE_X                  52    /* mAng3_c */
#define BB_ANGLE_Y                  54    /* u16 (by use) */
#define BB_ANGLE_Z                  56    /* s16/u16 (by use) */
#define BB_GRAVITY                  60    /* f32 */
#define BB_PARAM                    68    /* u32: the kind and its options */
#define BB_TIMER                    72    /* u16: frames left */
#define BB_DEAD                     80    /* s32: the manager deletes it */
#define BB_NODE                     84    /* the list: previous, next, owner */
#define BB_NODE_NEXT                88    /* u32 (by use) */
#define BB_NODE_OWNER               92    /* u32 (by use) */
#define BB_HEAP                     96    /* dHeapAllocator_c */
#define BB_RES                      124   /* nw4r::g3d::ResFile */
#define BB_MDLS                     128   /* m3d::mdl_c [4] */
#define BB_CLRS                     384   /* m3d::anmMatClr_c [4] */
#define BB_PIECES                   560   /* the pieces [4] */
#define BB_JOINTS                   672   /* mVec3_c [4]: their joints */
#define BB_JOINTS_Y                 676   /* (by use) */
#define BB_JOINTS_Z                 680   /* (by use) */
#define BB_PIECE_NUM                720   /* s32 */
#define BB_KIND                     728   /* s32 (BBK_*) */
/* ---- a tile's pieces (by use, 396 bytes) */
#define TB_VTABLE                   0     /* u32 (by use) */
#define TB_POS                      4     /* mVec3_c */
#define TB_POS_Y                    8     /* f32 (by use) */
#define TB_POS_Z                    12    /* f32 (by use) */
#define TB_SPEED                    16    /* mVec3_c */
#define TB_SPEED_Y                  20    /* f32 (by use) */
#define TB_SPEED_Z                  24    /* f32 (by use) */
#define TB_SPEED_MIN                28    /* mVec3_c: y: the fastest fall */
#define TB_SPEED_MIN_Y              32    /* f32 (by use) */
#define TB_SPEED_MIN_Z              36    /* f32 (by use) */
#define TB_SCALE                    40    /* mVec3_c */
#define TB_ANGLE_X                  52    /* mAng3_c */
#define TB_ANGLE_Y                  54    /* s16/u16 (by use) */
#define TB_ANGLE_Z                  56    /* u16 (by use) */
#define TB_GRAVITY                  60    /* f32 */
#define TB_PARAM                    68    /* u32: the kind and its options */
#define TB_TIMER                    72    /* u16: frames left */
#define TB_DEAD                     80    /* s32: the manager deletes it */
#define TB_NODE                     84    /* the list: previous, next, owner */
#define TB_NODE_NEXT                88    /* u32 (by use) */
#define TB_NODE_OWNER               92    /* u32 (by use) */
#define TB_TILES                    96    /* TileRenderer [4] */
#define TB_PIECES                   240   /* the pieces [4] */
#define TB_PIECE_NUM                352   /* s32 */
#define TB_TURN                     356   /* s32: counts to 8 */
#define TB_KIND                     360   /* s32: the tile colour */
#define TB_BG                       364   /* references to dBgGm_c [4] */
/* ---- the pieces of ice (by use, 296 bytes) */
#define IP_VTABLE                   0     /* u32 (by use) */
#define IP_POS                      4     /* mVec3_c */
#define IP_POS_Y                    8     /* (by use) */
#define IP_POS_Z                    12    /* (by use) */
#define IP_SPEED_MIN_Y              32    /* f32 (by use) */
#define IP_SCALE                    40    /* mVec3_c */
#define IP_GRAVITY                  60    /* f32 */
#define IP_PARAM                    68    /* u32: the kind and its options */
#define IP_TIMER                    72    /* u16: frames left */
#define IP_DEAD                     80    /* s32: the manager deletes it */
#define IP_NODE                     84    /* the list: previous, next, owner */
#define IP_NODE_NEXT                88    /* u32 (by use) */
#define IP_NODE_OWNER               92    /* u32 (by use) */
#define IP_HEAP                     96    /* dHeapAllocator_c */
#define IP_HEAP_USED                116   /* u32 (by use) */
#define IP_RES                      124   /* ResFile */
#define IP_MDLS                     128   /* m3d::smdl_c [4] */
#define IP_POS_0X                   176   /* (by use) */
#define IP_SPD_0X                   224   /* f32 (by use) */
#define IP_SPD_0Y                   228   /* f32 (by use) */
#define IP_SPD_0Z                   232   /* f32 (by use) */
#define IP_SPD_1X                   236   /* f32 (by use) */
#define IP_ANG_0X                   272   /* (by use) */
#define IP_ANG_0Y                   274   /* (by use) */
#define IP_ANG_0Z                   276   /* (by use) */
/* ---- the links of a chain (by use, 380 bytes) */
#define WC_VTABLE                   0     /* u32 (by use) */
#define WC_POS                      4     /* mVec3_c */
#define WC_POS_Y                    8     /* (by use) */
#define WC_SPEED_MIN_Y              32    /* f32 (by use) */
#define WC_SCALE                    40    /* mVec3_c */
#define WC_GRAVITY                  60    /* f32 */
#define WC_TIMER                    72    /* u16: frames left */
#define WC_DEAD                     80    /* s32: the manager deletes it */
#define WC_NODE                     84    /* the list: previous, next, owner */
#define WC_NODE_NEXT                88    /* u32 (by use) */
#define WC_NODE_OWNER               92    /* u32 (by use) */
#define WC_HEAP                     96    /* dHeapAllocator_c */
#define WC_RES                      124   /* ResFile */
#define WC_MDLS                     128   /* m3d::smdl_c [6] */
#define WC_POS_0X                   200   /* (by use) */
#define WC_SPD_0X                   272   /* f32 (by use) */
#define WC_ANG_0X                   344   /* (by use) */
#define WC_ANG_0Y                   346   /* (by use) */
#define WC_ANG_0Z                   348   /* (by use) */
/* ---- a splash (by use, 380 bytes) */
#define WS_VTABLE                   0     /* u32 (by use) */
#define WS_POS                      4     /* mVec3_c */
#define WS_POS_Y                    8     /* f32 (by use) */
#define WS_POS_Z                    12    /* f32 (by use) */
#define WS_SCALE                    40    /* mVec3_c */
#define WS_SCALE_Y                  44    /* f32 (by use) */
#define WS_SCALE_Z                  48    /* f32 (by use) */
#define WS_PARAM                    68    /* u32: the kind and its options */
#define WS_DEAD                     80    /* s32: the manager deletes it */
#define WS_NODE                     84    /* the list: previous, next, owner */
#define WS_NODE_NEXT                88    /* u32 (by use) */
#define WS_NODE_OWNER               92    /* u32 (by use) */
#define WS_KIND                     96    /* s32: WATER_EFFECTS */
#define WS_BG_LAYER                 100   /* s32: the layer of the water */
#define WS_EFFECT                   104   /* mEf::effect_c */
/* ---- a piece (by use, 28 bytes) */
#define PI_POS                      0     /* mVec3_c */
#define PI_POS_Y                    4     /* f32 (by use) */
#define PI_POS_Z                    8     /* f32 (by use) */
#define PI_SPEED                    12    /* mVec3_c */
#define PI_SPEED_Y                  16    /* f32 (by use) */
#define PI_SPEED_Z                  20    /* f32 (by use) */
#define PI_NO                       25    /* u8: its number, or its frame */
/* ---- dEffActorMng_c */
#define EM_TILE_NUM                 0     /* u16: tiles breaking now */
/* ---- an effect (EGG::Effect / mEf::effect_c: 276 bytes; levelEffect_c: 296) */
#define EF_VTABLE                   0     /* u32 (by use) */
#define EF_LV_276                   276   /* u32 (by use) */
#define EF_LV_280                   280   /* u32 (by use) */
#define EF_LV_ON                    284   /* u8: a level effect runs */
#define EF_LV_USED                  285   /* u8: ... was called this frame */
#define EF_LV_288                   288   /* u32 (by use) */
#define EF_LV_292                   292   /* u32 (by use) */
/*   its virtual functions (the slot in the vtable) */
#define VT_EF_KILL                  20
#define VT_EF_SET_EMIT_RATIO        44
#define VT_EF_SET_EMIT_INTERVAL     48
#define VT_EF_RESET                 152
#define VT_EF_CREATE_EFFECT         160
#define VT_EF_FOLLOW                176
/* ---- the renderers (m3d::scnLeaf_c) */
#define RN_GROUP                    8     /* s32: the effects' group */
/* ---- a state manager (sFStateMgr_c) */
/*   its virtual functions (the slot in the vtable) */
#define VT_SM_EXECUTE_STATE         16
#define VT_SM_GET_STATE_ID          40
/* ---- a state ID (sStateID_c) */
/*   its virtual functions (the slot in the vtable) */
#define VT_SI_IS_EQUAL              20
/* ---- a sound object (NMSndObject) */
/*   its virtual functions (the slot in the vtable) */
#define VT_SD_START_SOUND           36
/* ---- mFader_c */
/*   its virtual functions (the slot in the vtable) */
#define VT_FD_GET_STATUS            16
/* ---- m3d models (bmdl_c) */
/*   its virtual functions (the slot in the vtable) */
#define VT_M3_REMOVE                16
#define VT_M3_ENTRY                 20
#define VT_M3_SET_ANM               24
#define VT_M3_PLAY                  28
/* ---- m3d animations (banm_c) */
#define BA_0                        0     /* u32 (by use) */
/*   its virtual functions (the slot in the vtable) */
#define VT_BA_REMOVE                16
#define VT_BA_PLAY                  20
/* ---- a scene object (nw4r::g3d::ScnObj) */
/*   its virtual functions (the slot in the vtable) */
#define VT_GO_IS_DERIVED_FROM       8
/* ---- dBossLife_Common_c (8 bytes) */
#define LF_VTABLE                   0     /* u32 (by use) */
#define LF_LIFE                     4     /* s32 mLife: in sections of 6 */
/*   its virtual functions (the slot in the vtable) */
#define VT_LF_IS_NON_DAMAGE         12
#define VT_LF_IS_ONE_DAMAGE         16
#define VT_LF_IS_TWO_DAMAGE         20
#define VT_LF_IS_DMG_SECTION        24
/* ---- another actor (dActor_c / dEn_c) */
#define AC_VTABLE                   96    /* (by use) */
#define AC_POS                      172   /* mVec3_c: mPos */
#define AC_POS_Y                    176   /* f32 (by use) */
#define AC_SPEED_Y                  236   /* f32 (by use) */
#define AC_BC                       492   /* dBc_c */
#define AC_PLAYER_KIND              908   /* u8 (1 a player, 2 Yoshi) */
#define AC_POWERUP                  4240  /* s32 mPowerup */
#define AC_YOSHI_5412               5412  /* u32 (by use) */
/*   its virtual functions (the slot in the vtable) */
#define VT_AC_PLAYER_NO             108
#define VT_AC_SET_JUMP              1020
/* ---- dEnBossKoopaJrBase_c (3,128 bytes) */
#define JR_8                        8     /* u16 (by use) */
#define JR_VTABLE                   96    /* u32 (by use) */
#define JR_MATRIX                   124   /* mMtx_c mMatrix */
#define JR_POS                      172   /* mVec3_c: mPos */
#define JR_POS_Y                    176   /* f32 (by use) */
#define JR_POS_Z                    180   /* f32 (by use) */
#define JR_SCALE                    220   /* mVec3_c: mScale */
#define JR_SCALE_Y                  224   /* f32 (by use) */
#define JR_SCALE_Z                  228   /* f32 (by use) */
#define JR_SPEED                    232   /* mVec3_c: mSpeed */
#define JR_SPEED_Y                  236   /* f32 (by use) */
#define JR_SPEED_Z                  240   /* f32 (by use) */
#define JR_ANGLE_X                  256   /* mAng3_c: mAngle */
#define JR_ANGLE_Y                  258   /* s16/u16 (by use) */
#define JR_ANGLE_Z                  260   /* s16/u16 (by use) */
#define JR_ACCEL_Y                  276   /* f32 mAccelY */
#define JR_PROPERTIES               288   /* u32 mActorProperties */
#define JR_CC                       328   /* dCc_c: the collider */
#define JR_CC_OFS_X                 356   /* f32: the collider's centre */
#define JR_CC_OFS_Y                 360   /* f32 */
#define JR_BC                       492   /* dBc_c */
#define JR_DIRECTION                840   /* u8 mDirection */
#define JR_STEP                     864   /* s32: the step in the state */
#define JR_S32_896                  896   /* u32 (by use) */
#define JR_STATE_MNG                916   /* the state manager */
#define JR_TIMER                    1280  /* u16 */
#define JR_HEAP                     1316  /* dHeapAllocator_c */
#define JR_NO_HIT                   1344  /* s32: frames without a collision */
#define JR_SND                      1348  /* the boss's sound */
#define JR_LIFE                     1528  /* its life */
#define JR_RES                      1536  /* ResFile */
#define JR_MDL                      1540  /* m3d::mdl_c */
#define JR_MDL_OBJ                  1544  /* its ScnObj */
#define JR_ANM                      1604  /* m3d::anmChr_c */
#define JR_HIT_CLR                  1660  /* m3d::anmMatClr_c: the damage */
#define JR_1664                     1664  /* u32 (by use) */
#define JR_1668                     1668  /* u32 (by use) */
#define JR_1672                     1672  /* (by use) */
#define JR_HIT_CLR_OBJ              1700  /* u32 (by use) */
#define JR_AURA_ARC                 1704  /* char *: the aura's archive ... */
#define JR_AURA_MDL_NAME            1708  /* char * */
#define JR_AURA_SRT_NAME            1712  /* char * */
#define JR_AURA_CLR_NAME            1716  /* char * */
#define JR_AURA_RES                 1720  /* ResFile */
#define JR_AURA_SRT_RES             1724  /* ResAnmTexSrt */
#define JR_AURA_MDL                 1728  /* m3d::mdl_c */
#define JR_AURA_SRT                 1792  /* m3d::anmTexSrt_c */
#define JR_1796                     1796  /* u32 (by use) */
#define JR_1800                     1800  /* u32 (by use) */
#define JR_1804                     1804  /* (by use) */
#define JR_1832                     1832  /* u32 (by use) */
#define JR_AURA_CLR                 1836  /* m3d::anmMatClr_c */
#define JR_1840                     1840  /* u32 (by use) */
#define JR_1844                     1844  /* u32 (by use) */
#define JR_1848                     1848  /* (by use) */
#define JR_1876                     1876  /* u32 (by use) */
#define JR_FACE_ANG_X               1880  /* mAng3_c: the head joint */
#define JR_FACE_ANG_Y               1882  /* u16 (by use) */
#define JR_FACE_ANG_Z               1884  /* u16 (by use) */
#define JR_FACE_TO_X                1886  /* mAng3_c: where it turns to */
#define JR_FACE_TO_Y                1888  /* s16/u16 (by use) */
#define JR_FACE_TO_Z                1890  /* s16/u16 (by use) */
#define JR_MOUTH                    1892  /* mVec3_c: the mouth joint */
#define JR_MOUTH_Y                  1896  /* f32 (by use) */
#define JR_MOUTH_Z                  1900  /* f32 (by use) */
#define JR_SCALE_STEP               1904  /* mVec3_c */
#define JR_SCALE_STEP_Y             1908  /* f32 (by use) */
#define JR_SCALE_STEP_Z             1912  /* f32 (by use) */
#define JR_HOME                     1916  /* mVec3_c: where it was made */
#define JR_HOME_Y                   1920  /* f32 (by use) */
#define JR_HOME_Z                   1924  /* f32 (by use) */
#define JR_AURA_POS                 1928  /* mVec3_c */
#define JR_AURA_POS_Y               1932  /* f32 (by use) */
#define JR_AURA_POS_Z               1936  /* f32 (by use) */
#define JR_LIGHT_POS                1940  /* mVec3_c */
#define JR_LIGHT_POS_Y              1944  /* f32 (by use) */
#define JR_LIGHT_POS_Z              1948  /* f32 (by use) */
#define JR_LAND_Y                   1952  /* f32 */
#define JR_TARGET                   1956  /* s32: a player, -1 none */
#define JR_CLOWN                    1960  /* dEnJrClownBase_c * */
#define JR_SQUAT_LOCK               1964  /* s32 */
#define JR_FIRE_ID                  1968  /* u32: the fireball in the mouth */
#define JR_SHOW_LEGS                1972  /* u8 */
#define JR_SHOW_ARMS                1973  /* u8 */
#define JR_SHOW_BODY                1974  /* u8 */
#define JR_FIRED                    1975  /* u8 */
#define JR_JUMP_EF                  1976  /* levelEffect_c */
#define JR_SWEAT_EF                 2272  /* levelEffect_c */
#define JR_HIT_EFS                  2568  /* mEf::effect_c [2] */
#define JR_HIT_EF_2                 2844  /* (by use) */
#define JR_JOINT_CB                 3120  /* the joints' callback: its vtable */
#define JR_JOINT_CB_OWNER           3124  /* u32 (by use) */
/*   its virtual functions (the slot in the vtable) */
#define VT_JR_CHANGE_STATE          212
#define VT_JR_INIT_DIE_FALL         376
#define VT_JR_EXEC_DIE_FALL         380
#define VT_JR_FIN_DIE_FALL          384
#define VT_JR_TENMETSU_PROC         732
#define VT_JR_TENMETSU_FIN          736
#define VT_JR_SET_FUMI_DAMAGE       756
#define VT_JR_SET_FUMI_DEAD         760
#define VT_JR_SET_FIRE_DAMAGE       764
#define VT_JR_SET_FIRE_DEAD         768
#define VT_JR_SET_STAR_DAMAGE       788
#define VT_JR_SET_STAR_DEAD         792
#define VT_JR_SET_SHELL_DAMAGE      804
#define VT_JR_SET_SHELL_DEAD        808
#define VT_JR_GET_CLOWN_2           1012
#define VT_JR_CALC_MDL              1016
#define VT_JR_CALC_CC               1020
#define VT_JR_FACE_LIMIT            1024
#define VT_JR_SIDE_ANGLE            1028
#define VT_JR_ANGLE_TO              1032
#define VT_JR_TURN_SPEED            1036
#define VT_JR_NORMAL_SCALE          1048
#define VT_JR_HIT_SCALE             1052
#define VT_JR_HIT_TIME              1056
#define VT_JR_HIT_SCALE_TIME        1060
#define VT_JR_STOP_TIMER            1064
/* ---- dEnJrClownBase_c (3,400 bytes) */
#define CL_0                        0     /* u32 (by use) */
#define CL_VTABLE                   96    /* u32 (by use) */
#define CL_MATRIX                   124   /* mMtx_c mMatrix */
#define CL_POS                      172   /* mVec3_c: mPos */
#define CL_POS_Y                    176   /* f32 (by use) */
#define CL_POS_Z                    180   /* f32 (by use) */
#define CL_SCALE                    220   /* mVec3_c: mScale */
#define CL_SPEED                    232   /* mVec3_c: mSpeed */
#define CL_SPEED_Y                  236   /* f32 (by use) */
#define CL_SPEED_MAX                244   /* mVec3_c: mMaxSpeed */
#define CL_SPEED_MAX_Y              248   /* f32 (by use) */
#define CL_ANGLE_X                  256   /* mAng3_c: mAngle */
#define CL_ANGLE_Y                  258   /* s16/u16 (by use) */
#define CL_ANGLE_Z                  260   /* s16/u16 (by use) */
#define CL_ACCEL_Y                  276   /* f32 mAccelY */
#define CL_ACCEL_X                  284   /* f32 */
#define CL_CC                       328   /* dCc_c: the collider */
#define CL_BC                       492   /* dBc_c */
#define CL_U32_628                  628   /* u32 (by use) */
#define CL_DIRECTION                840   /* u8 mDirection */
#define CL_STEP                     864   /* s32: the step in the state */
#define CL_STATE_MNG                916   /* the state manager */
#define CL_HEAP                     1316  /* dHeapAllocator_c */
#define CL_HEAP_USED                1336  /* u32 (by use) */
#define CL_RES                      1344  /* ResFile */
#define CL_MDL                      1348  /* m3d::mdl_c */
#define CL_MDL_OBJ                  1352  /* its ScnObj */
#define CL_ANM                      1412  /* m3d::anmChr_c */
#define CL_HIT_CLR                  1468  /* m3d::anmMatClr_c: the damage */
#define CL_1472                     1472  /* u32 (by use) */
#define CL_1476                     1476  /* u32 (by use) */
#define CL_1480                     1480  /* (by use) */
#define CL_1508                     1508  /* u32 (by use) */
#define CL_FACE_RES                 1512  /* ResAnmTexPat */
#define CL_FACE_PAT                 1516  /* m3d::anmTexPat_c: the car's face */
#define CL_1520                     1520  /* u32 (by use) */
#define CL_1524                     1524  /* u32 (by use) */
#define CL_1528                     1528  /* (by use) */
#define CL_1556                     1556  /* u32 (by use) */
#define CL_FACE_VIS_RES             1560  /* ResAnmVis */
#define CL_FACE_VIS                 1564  /* m3d::anmVis_c */
#define CL_BG_CTR                   1620  /* dBg_ctr_c */
#define CL_JR                       1848  /* dEnBossKoopaJrBase_c * */
#define CL_PROP_ANG                 1852  /* f32: the propeller's angle, degrees */
#define CL_PROP_SPEED               1856  /* f32 */
#define CL_TILT                     1860  /* s16 */
#define CL_TIMER_2                  1864  /* s32 */
#define CL_STUN                     1868  /* s32: frames without control */
#define CL_CENTER_X                 1872  /* f32: the arena's */
#define CL_LIMIT_Y                  1876  /* f32: its lowest height */
#define CL_F32_1880                 1880  /* f32 (by use) */
#define CL_HOME                     1884  /* mVec3_c: where it was made */
#define CL_HOME_Y                   1888  /* f32 (by use) */
#define CL_HOME_Z                   1892  /* f32 (by use) */
#define CL_TO                       1896  /* mVec3_c */
#define CL_TO_Y                     1900  /* f32 (by use) */
#define CL_TO_Z                     1904  /* f32 (by use) */
#define CL_PIVOT_Y                  1908  /* f32: it turns around this height */
#define CL_RIGHT_X                  1912  /* f32 */
#define CL_LEFT_X                   1916  /* f32 */
#define CL_WINK_TIMER               1920  /* s32 */
#define CL_WINK                     1924  /* u8 */
#define CL_SPINNING                 1928  /* s32 */
#define CL_SPIN_EF_NO               1932  /* s32: the next of the two */
#define CL_PROP_EF_NO               1936  /* s32 */
#define CL_NO_SPIN                  1940  /* u8 */
#define CL_SPIN_EFS                 1944  /* mEf::effect_c [2] */
#define CL_PROP_EFS                 2496  /* mEf::effect_c [2] */
#define CL_PROP_EF_HANDLE           2612  /* (by use) */
#define CL_SMOKE_EF                 3048  /* levelEffect_c */
#define CL_RIDER                    3344  /* s32: the player in it, -1 none */
#define CL_SPIN                     3348  /* s16: the turn each frame */
#define CL_HIT_TIMER                3352  /* s32 */
#define CL_HIT_WAIT                 3356  /* s32 */
#define CL_FIRE_TIMER               3360  /* s32 */
#define CL_HIT_KIND                 3364  /* s32 (0 a stomp, 1 fire, 2 the star) */
#define CL_KNOCKED                  3368  /* u8 */
#define CL_SPIN_NOW                 3369  /* u8 */
#define CL_SPIN_WAIT                3372  /* s32 */
#define CL_IN_SPIN                  3376  /* u8 [5]: the input */
#define CL_IN_LEFT                  3377  /* u8 */
#define CL_IN_RIGHT                 3378  /* u8 */
#define CL_IN_UP                    3379  /* u8 */
#define CL_IN_DOWN                  3380  /* u8 */
#define CL_SPIN_STEP                3384  /* s32 */
#define CL_SPIN_TIMER               3388  /* s32 */
#define CL_JOINT_CB                 3392  /* the joints' callback: its vtable */
#define CL_JOINT_CB_OWNER           3396  /* u32 (by use) */
/*   its virtual functions (the slot in the vtable) */
#define VT_CL_CHANGE_STATE          212
#define VT_CL_GET_JR_2              728
#define VT_CL_GET_JR                732
#define VT_CL_ACCEL_Y               736
#define VT_CL_ACCEL_X               740
#define VT_CL_SEAT_Y                760
#define VT_CL_PROP_EF_DOWN          764
#define VT_CL_PROP_EF_FORWARD       768
#define VT_CL_FIRE_WAIT             780
#define VT_CL_START_MOVE            784
#define VT_CL_SMOKE_DOWN            788
#define VT_CL_LIMIT_OFS             792
#define VT_CL_CREATE_MODEL          804
#define VT_CL_INIT                  812
#define VT_CL_CALC_MDL              816
#define VT_CL_PROP_EFFECT           820
#define VT_CL_FOLLOW_PROP_EFFECT    824
#define VT_CL_TURN_PROP             828
#define VT_CL_CALC_TILT             832
#define VT_CL_DAMP                  836
#define VT_CL_FALL_ACCEL            844
#define VT_CL_FALL_ACCEL_STEP       848
#define VT_CL_SIDE_ACCEL            852
#define VT_CL_SIDE_ACCEL_STEP       856
#define VT_CL_WEIGHT                860
#define VT_CL_PROP_START            872
#define VT_CL_SIDE_ANGLE            876
#define VT_CL_ANGLE_TO              880
#define VT_CL_TURN_SPEED            884
#define VT_CL_SET_FACE              888
#define VT_CL_WINK                  892
#define VT_CL_PLAY_FACE             896
#define VT_CL_PIVOT_Y               900
#define VT_CL_FALL_TURN             904
#define VT_CL_START_HIT_CLR         912
#define VT_CL_STOP_HIT_CLR          916
#define VT_CL_SPIN_EF_INTERVAL      936
#define VT_CL_SPIN_EF_SIZE          940
#define VT_CL_MOVE_SOUND            944
/* ---- the car's input (dEnJrClownBase_c + 3376) */
#define IN_SPIN                     0     /* u8 (by use) */
#define IN_LEFT                     1     /* u8 (by use) */
#define IN_RIGHT                    2     /* u8 (by use) */
#define IN_UP                       3     /* u8 (by use) */
#define IN_DOWN                     4     /* u8 (by use) */
/* ---- a joint callback: vtable, owner */
#define CB_OWNER                    4     /* (by use) */
/* ---- the car's joint callback */
#define CC2_OWNER                   4     /* u32 (by use) */
/* ---- the car's parameters (f32) */
#define CP_SPEED_DAMP               4     /* f32 (by use) */
#define CP_TILT_DAMP                8     /* f32 (by use) */
#define CP_PROP_ACCEL_Y             12    /* f32 (by use) */
#define CP_PROP_ACCEL_X             16    /* f32 (by use) */
#define CP_PROP_MAX                 20    /* f32 (by use) */
#define CP_PROP_STOP                24    /* f32 (by use) */
#define CP_PROP_DAMP                28    /* f32 (by use) */
#define CP_PROP_EF_DOWN             36    /* f32 (by use) */
#define CP_PROP_EF_FORWARD          40    /* f32 (by use) */
#define CP_PROP_EF_MIN              44    /* f32 (by use) */
#define CP_PROP_EF_RATE             48    /* f32 (by use) */
#define CP_PROP_START               52    /* f32 (by use) */
#define CP_SEAT_Y                   60    /* f32 (by use) */
#define CP_SPEED_MAX                64    /* f32 (by use) */
#define CP_PIVOT_Y                  76    /* f32 (by use) */
#define CP_FIRE_WAIT                84    /* f32 (by use) */
#define CP_FIRE_RND                 88    /* f32 (by use) */
#define CP_LAST_FIRE_WAIT           92    /* in the last section of his life */
#define CP_LAST_FIRE_RND            96    /* f32 (by use) */
#define CP_LIMIT_OFS                100   /* f32 (by use) */
#define CP_RIDE_ACCEL_Y             104   /* f32 (by use) */
#define CP_RIDE_SPEED               108   /* f32 (by use) */
#define CP_RIDE_ACCEL_X             112   /* f32 (by use) */
#define CP_120                      120   /* f32 (by use) */
/* ---- Bowser Jr.'s parameters (f32) */
#define JP_HIT_EF_UP                24    /* the second hit effect, above */
#define JP_FIRE_END                 28    /* frames: the fire has left the mouth */
/* ---- FumiCcInfo_c */
#define FC_SELF                     4     /* dCc_c * mCc1: the enemy's */
#define FC_OTHER                    8     /* dCc_c * mCc2: who hits */
/* ---- dEnFumiCheck_c (dEnFumiProc_c holds it at + 0) */
#define FPR_KIND                    4     /* s32: FUMI_SPEEDS */
#define FPR_CHECK                   8     /* FumiCheckBase_c * mpFumiCheck: a check of its own, first */
#define FPR_OWNER                   12    /* dEn_c * mpOwner */
/* ---- a node of the list (nw4r::ut style: previous, next, the actor) */
#define ND_NEXT                     4     /* u32 (by use) */
#define ND_ACTOR                    8     /* u32 (by use) */
/* ---- dCc_c, the fields used here */
#define CC_OWNER                    4     /* the actor */
/* ---- an animation object's binding (by use) */
#define CO_BOUND                    4     /* u32 (by use) */
/* ---- dInfo_c, the fields used here */
#define IF_MODE_2812                2812  /* u8: the effects are sorted by the player (by use) */
/* ---- the screen (by use) */
#define SZ_SIZE_X                   8     /* f32 */
#define SZ_SIZE_Y                   12    /* f32 */
#define SZ_SCALE_X                  40    /* f32 */
#define SZ_SCALE_Y                  44    /* f32 */
#define EA_SIZE                     96    /* sizeof(an effect actor) */
#define BB_SIZE                     732   /* sizeof(a breaking block's pieces) */
#define TB_SIZE                     396   /* sizeof(a tile's pieces) */
#define IP_SIZE                     296   /* sizeof(the pieces of ice) */
#define WC_SIZE                     380   /* sizeof(the links of a chain) */
#define WS_SIZE                     380   /* sizeof(a splash) */
#define PI_SIZE                     28    /* sizeof(a piece) */
#define EM_SIZE                     4     /* sizeof(dEffActorMng_c) */
#define EF_SIZE                     276   /* sizeof(an effect) */
#define RN_SIZE                     12    /* sizeof(the renderers) */
#define LF_SIZE                     8     /* sizeof(dBossLife_Common_c) */
#define JR_SIZE                     3128  /* sizeof(dEnBossKoopaJrBase_c) */
#define CL_SIZE                     3400  /* sizeof(dEnJrClownBase_c) */
#define IN_SIZE                     5     /* sizeof(the car's input) */
#define CB_SIZE                     8     /* sizeof(a joint callback: vtable) */
#define CC2_SIZE                    8     /* sizeof(the car's joint callback) */
#define FPR_SIZE                    16    /* sizeof(dEnFumiCheck_c) */
/* ---- flags and buttons */
#define PROP_8                      0x8u
#define FX_FILES            14
#define TB_BGREF_SIZE       8                   /* (a reference to the background: object, node) */
#define TILE_SIZE           36                  /* sizeof(TileRenderer) */
#define TILE_NO             8                   /* u16: TileRenderer's tile */
#define BB_CLR_SIZE         44                  /* sizeof(m3d::anmMatClr_c) */
#define BG_TILE_LISTS       100                 /* dBgGm_c: the list of its references */
#define TBP_SPEED_0         8                   /* TB_PATTERNS: f32 [2] the place, then [4][2] the speeds by the kind & 3 */
#define TBP_SPEED_1         16
#define TBP_SPEED_2         24
#define TBP_SPEED_3         32
#define TBP_SIZE            40
#define PLACE_SIZE          8                   /* f32 [2] */
#define BBN_ARCS            96                  /* BB_NAMES: char * [9]: the archives, the files, the models [9][4], the animation */
#define BBN_FILES           288
#define BBN_MDLS            720
#define BBN_ANM             880
#define IPN_ARCS            24                  /* IP_NAMES, likewise */
#define IPN_FILES           88
#define IPN_MDLS            240
#define TS_RES_MNG          4                   /* dResMng_c: mRes */
#define HALF_TURN           0x8000              /* (a random number's end: 0x8000 values) */
#define BLOCK_TURN          0x800
#define STAGE_WORLD         4620                /* u8 dScStage_c::mCurrWorld */
#define STAGE_COURSE        4621                /* u8 mCurrCourse */
#define RM_FB_WIDTH         4                   /* u16 GXRenderModeObj::fbWidth */
#define RM_EFB_HEIGHT       6                   /* u16 efbHeight */
#define CTEX_TEX            36                  /* EGG::CpuTexture * of the screen copy */
#define FR_BREFF            16                  /* a file slot (EGG::EffectResource): its data, its textures */
#define FR_BREFT            20
#define FXS_COIN            992                 /* FX_STRINGS: the shared effects' names */
#define FXS_BLUE_COIN       1008
#define FXS_ICE_MISS        1028
#define FXS_VS_HIT          1048
#define AM_GOAL             24                  /* dActorMng_c: the goal's actor (by use) */
#define GOAL_STOP           980                 /* u32 (by use): it waits for him */
#define EMNG_MODE           312                 /* dEnemyMng_c, u32 (by use): every fall is a stomp */
#define BP_SCREEN_W         64                  /* dBgParameter_c: f32 the screen */
#define BP_SCREEN_H         68
#define ANM_HEAP            4                   /* m3d::banm_c */
#define ANM_OBJ             8
#define ANM_ALLOC           12
#define CLR_ENTRIES         40                  /* m3d::anmMatClr_c */
#define VT_AC_KILLED_BOSS   284                 /* (the goal actor's slot, by use) */
#define FX_LOADER_SIZE      20                  /* sizeof(dDvdLoader_c) */
#define CTX_MTX_WORDS       12                  /* a 3 x 4 matrix */
#define INFO_MAP_STOP       916                 /* dInfo_c: u8 the world map stands still (by use) */
#define PLAYERS             4
#define BB_MDL_SIZE         64                  /* sizeof(m3d::mdl_c) */
#define SMDL_SIZE           12                  /* sizeof(m3d::smdl_c) */
#define VEC_SIZE            12
#define ANG_SIZE            6
#define BBK_CANDLE          4                   /* the kinds 4 and 5 smoke from their joints */
#define PIECE_TURN          1536                /* a piece's turn each frame */
/* daPlBase_c::Status_e */
#define PL_HIP_ATTACK_FALL  28
#define PL_SPIN             43
#define PL_STATUS_45        69
#define PL_STATUS_4F        79
/* the sounds, by use */
#define SE_JR_DAMAGE        1258
#define SE_JR_DAMAGE_LAST   1259
#define SE_JR_DEATH         1260
#define SE_JR_RECOVER       1261
#define SE_JR_FIRE_READY    1263
#define SE_CLOWN_HIT_SPIN   1452
#define SE_JR_GETIN         1455
#define SE_JR_FIRE          1456
#define SE_CLOWN_MOVE       1462
#define BIAS_HI             0x43300000u         /* an int as a double: 2^52 ... */
#define SIGN_BIT            0x80000000u         /* ... its low word (with the sign turned) */
#define PROP_EF_PITCH       1536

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
#define FCTIWZ(d, s)        (FU(d) = fctiw_bits(F(s), 1))
#define COPYF(n, dst, src, count)  eb_copyf(ctx, base, (n), (dst), (src), (count))   /* floats through fn */
#define FILLF(dst, n, count)       eb_fillf(ctx, base, (dst), (n), (count))
#define CR_LT               CR_BIT(ctx, 0)                                  /* the last compare's result */
#define CR_GT               CR_BIT(ctx, 1)
#define CR_EQ               CR_BIT(ctx, 2)
#define FCMP(a, b)          cr_fcmp(ctx, 0, (a), (b))                       /* fcmpo */
#define FLT(a, b)           (FCMP(a, b), CR_LT)
#define FGT(a, b)           (FCMP(a, b), CR_GT)
#define FEQ(a, b)           (FCMP(a, b), CR_EQ)
#define FGE(a, b)           (FCMP(a, b), CR_SETBIT(ctx, 2, CR_GT | CR_EQ), CR_EQ)   /* fcmpo; cror eq, gt, eq */
#define ADDIC(d, a, k)      eb_addic(ctx, (d), (a), (k))                    /* (with CA) */
#define SRAWI(d, a, n)      eb_srawi(ctx, (d), (a), (n))
#define ADDZE(d, a)         eb_addze(ctx, (d), (a))
#define ADDE(d, a, b)       eb_adde(ctx, (d), (a), (b))
#define SUBFIC(d, a, k)     eb_subfc(ctx, (d), R(a), (k))                   /* k - rA */
#define SUBFC(d, a, b)      eb_subfc(ctx, (d), R(a), R(b))                  /* rB - rA */
#define MULHW(a, b)         ((uint32_t)(((int64_t)(int32_t)(a) * (int32_t)(b)) >> 32))
#define SLW(v, n)           (((n) & 63) > 31 ? 0u : (v) << ((n) & 63))
static inline void eb_copyf(GM_CTX, int n, gptr dst, gptr src, uint32_t count) { for (uint32_t i = 0; i < count; i++) { LFS(n, src + 4 * i); STFS(dst + 4 * i, n); } }
static inline void eb_fillf(GM_CTX, gptr dst, int n, uint32_t count) { for (uint32_t i = 0; i < count; i++) STFS(dst + 4 * i, n); }
static inline void eb_addic(ppc_context *ctx, int d, int a, uint32_t k) { const uint32_t v = R(a); R(d) = v + k; ctx->xer_ca = R(d) < v; }
static inline void eb_srawi(ppc_context *ctx, int d, int a, int n) {
    const int32_t v = (int32_t)R(a); ctx->xer_ca = v < 0 && ((uint32_t)v & ((1u << n) - 1)) != 0; R(d) = (uint32_t)(v >> n);
}
static inline void eb_addze(ppc_context *ctx, int d, int a) { const uint64_t t = (uint64_t)R(a) + ctx->xer_ca; R(d) = (uint32_t)t; ctx->xer_ca = (uint32_t)(t >> 32); }
static inline void eb_adde(ppc_context *ctx, int d, int a, int b) { const uint64_t t = (uint64_t)R(a) + R(b) + ctx->xer_ca; R(d) = (uint32_t)t; ctx->xer_ca = (uint32_t)(t >> 32); }
static inline void eb_subfc(ppc_context *ctx, int d, uint32_t a, uint32_t b) { R(d) = b - a; ctx->xer_ca = b >= a; }
/* a virtual call: the vtable (at obj + vt), the function through r12 and CTR; r3 is already the
   object. VTAIL: the tail call (LR stays the caller's) */
#define VCALL(ra, obj, vt, slot)  eb_vcall(ctx, base, (ra), (obj) + (vt), (slot))
#define VTAIL(obj, vt, slot)      eb_vtail(ctx, base, (obj) + (vt), (slot))
static inline void eb_vtail(GM_CTX, gptr p, uint32_t slot) {
    R(12) = gm_u32(p); R(12) = gm_u32(R(12) + slot); ctx->ctr = R(12); ppc_call_indirect(ctx, base, ctx->ctr);
}
static inline void eb_vcall(GM_CTX, uint32_t ra, gptr p, uint32_t slot) { ctx->lr = ra; eb_vtail(GM_PASS, p, slot); }
/* a framed native that saves through _savegpr: r11 ends as the epilogue leaves it (sp + off) */
typedef struct { ppc_context *c; uint32_t v; } eb_r11_t;
static inline void eb_r11_end(eb_r11_t *e) { e->c->r[11] = e->v; }
#define SAVEGPR_FN(a, off)  I2_FN(a); eb_r11_t eb_r11_ __attribute__((cleanup(eb_r11_end))) = { ctx, gm_frame_sp + (off) }

/* ================================================================== dEf: the players' effects by the number of players, dLevelEffect_c */
/* words through registers: every one loaded, then every one stored (how the compiler copies a matrix
   or a table; the registers keep the words) */
static inline void eb_copy_words(GM_CTX, gptr dst, gptr src, const uint8_t *regs, int n) {
    for (int k = 0; k < n; k++) R(regs[k]) = gm_u32(src + 4 * k);
    for (int k = 0; k < n; k++) gm_set_u32(dst + 4 * k, R(regs[k]));
}
/* a StateID made by a static init: the three methods (pointers to members, the table tab[9]) through the
   stack, the base's StateID, dStateBase_c's constructor, the methods, the vtable, the destructor's
   registration. rb, rw: the registers for the base's StateID and the first method's first word */
typedef struct { uint32_t ra[3]; ppc_func base_id; uint16_t name; uint8_t rn, rb, rw; } eb_state_t;
static void eb_state_id(GM_CTX, gptr sp, const eb_state_t *t, int k, uint32_t tabs, gptr vt, gptr dtor) {
    static const uint8_t in[9] = { 11, 10, 9, 8, 7, 6, 5, 4, 0 };
    static const struct { uint8_t r, from; } out[8] = { {12, 7}, {11, 8}, {10, 3}, {9, 4}, {8, 5}, {7, 0}, {6, 1}, {0, 2} };
    const gptr tab = R(29) + tabs + 36 * k, reg = R(28) + 64 * k;
    R(3) = tab + 24; NV_R(t->rn, R(29) + t->name);
    eb_copy_words(GM_PASS, sp, tab, in, 9);
    BL(t->ra[0], t->base_id);
    NV_R(t->rb, R(3));
    R(4) = R(t->rn); R(3) = reg + 12; BL(t->ra[1], hle___ct__12dStateBase_cFPCc);
    R(3) = reg + 12;
    NV_R(t->rw, gm_u32(sp + 24));
    for (int i = 0; i < 8; i++) R(out[i].r) = gm_u32(sp + 4 * out[i].from);
    if (k == 0) { NV_R(30, vt); NV_R(31, HA(dtor)); }
    R(4) = dtor; R(5) = reg;
    gm_set_u32(R(3) + 12, R(t->rw));
    for (int i = 0; i < 8; i++) gm_set_u32(R(3) + 16 + 4 * i, R(out[i].r));
    gm_set_u32(reg + 12, R(30));
    gm_set_u32(R(3) + 48, R(t->rb));
    BL(t->ra[2], __register_global_object_802DC780);
}

/* floats in a row from / to memory, through the registers given */
#define EB_LFS(a, ...)      do { static const uint8_t f_[] = { __VA_ARGS__ }; for (uint32_t k_ = 0; k_ < sizeof f_; k_++) LFS(f_[k_], (a) + 4 * k_); } while (0)
#define EB_STFS(a, ...)     do { static const uint8_t f_[] = { __VA_ARGS__ }; for (uint32_t k_ = 0; k_ < sizeof f_; k_++) STFS((a) + 4 * k_, f_[k_]); } while (0)
/* 0x8008F920: (by use) an effect's name with 2, 3 or 4 players: Wm_mr_... -> Wm_01_ / 02_ / 03_... */
static void def_effectName(GM_CTX) {
    I2_FN(0x8008F920u);
    R(5) = 30;
    NV_R(31, 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = R(30); R(4) = R(29); BL(0x8008F954u, strncpy_802E19F8);
    BL(0x8008F958u, hle_getEntryNum__9daPyMng_cFv);
    if (CMPS(R(3), 2) == 0) {
        R(3) = R(30); R(4) = STR_WM_01; R(5) = 6; BL(0x8008F984u, hle_memcpy);
        NV_R(31, 1);
    } else if (CMPS(R(3), 3) == 0) {
        R(3) = R(30); R(4) = STR_WM_02; R(5) = 6; BL(0x8008F99Cu, hle_memcpy);
        NV_R(31, 1);
    } else if (CMPS(R(3), 4) == 0) {
        R(3) = R(30); R(4) = STR_WM_03; R(5) = 6; BL(0x8008F9B4u, hle_memcpy);
        NV_R(31, 1);
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(30) + 6; R(4) = R(29) + 3; R(5) = 24; BL(0x8008F9D0u, hle_memcpy);
    }
}

/* 0x8008F9F0: dEf::createEffect_change: the name by the number of players */
static void def_createEffect_change(GM_CTX) {
    I2_FN(0x8008F9F0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(7));
    NV_R(30, R(6));
    NV_R(29, R(5));
    NV_R(28, R(4));
    R(4) = sp + 8; BL(0x8008FA24u, hle_fn_8008F920);
    R(4) = R(28);
    R(5) = R(29);
    R(6) = R(30); R(7) = R(31); R(3) = sp + 8; BL(0x8008FA3Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x8008FA60: (by use) mEf::effect_c::createEffect with the name changed */
static void def_effect_change(GM_CTX) {
    SAVEGPR_FN(0x8008FA60u, 64);
    const gptr sp = gm_frame_sp;
    NV_R(27, R(3));
    R(3) = R(4);
    NV_R(28, R(5));
    NV_R(29, R(6));
    NV_R(30, R(7));
    NV_R(31, R(8));
    R(4) = sp + 8; BL(0x8008FA94u, hle_fn_8008F920);
    R(3) = R(27);
    R(5) = R(28); R(6) = R(29); R(7) = R(30); R(8) = R(31); R(4) = sp + 8; VCALL(0x8008FABCu, R(27), 0, VT_EF_CREATE_EFFECT);
}

/* 0x8008FAE0: (by use) mEf::levelEffect_c::createEffect ... */
static void def_levelEffect_change(GM_CTX) {
    SAVEGPR_FN(0x8008FAE0u, 64);
    const gptr sp = gm_frame_sp;
    NV_R(27, R(3));
    R(3) = R(4);
    NV_R(28, R(5));
    NV_R(29, R(6));
    NV_R(30, R(7));
    NV_R(31, R(8));
    R(4) = sp + 8; BL(0x8008FB14u, hle_fn_8008F920);
    R(3) = R(27);
    R(5) = R(28); R(6) = R(29); R(7) = R(30); R(8) = R(31); R(4) = sp + 8; VCALL(0x8008FB3Cu, R(27), 0, VT_EF_CREATE_EFFECT);
}

/* dEf::createPlayerEffect / createPlayerEffect_change (0x8008FB60-0x8008FD1F): an effect made as player
 * `no`'s (r3) - the number is kept at EF_PLAYER_NO while it is made (the effect manager reads it), -1
 * after; the other arguments move down one register. With an effect object (levelEffect_c /
 * followEffect_c) its createEffect is the virtual one (_change: the name by the number of players) */
/* (the caller's frame: I2_FN in each entry) */
static void def_player_effect(GM_CTX, uint32_t ra, void (*make)(GM_CTX), int with_effect) {
    gm_set_u32(EF_PLAYER_NO, R(3));
    R(3) = R(4);
    R(4) = R(5);
    R(5) = R(6);
    R(6) = R(7);
    R(7) = R(8);
    if (with_effect)
        R(8) = R(9);
    if (make)
        BL(ra, make);
    else
        VCALL(ra, R(3), EF_VTABLE, VT_EF_CREATE_EFFECT);
    R(0) = -1;
    gm_set_u32(EF_PLAYER_NO, R(0));
}

/* 0x8008FD20: dEf::dLevelEffect_c::isActive: called already, or its emitter waits while the time stands still */
static void def_dLevelEffect_isActive(GM_CTX) {
    I2_FN(0x8008FD20u);
    R(0) = gm_u8(R(3) + EF_LV_USED);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
        return;
    }
    BL(0x8008FD44u, hle_getEffect__Q23EGG6EffectCFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(0) = gm_u8(TIMESTOPFLAG);
        R(4) = 0;
        R(0) = R(0) & 0x1u;
        if (CMPS(R(0), 0) != 0) {
            R(5) = gm_u32(R(3) + 64);
            R(3) = 0;
            if (CMPU(R(5), 5) <= 0 && (R(0) = 1, R(0) = SLW(R(0), R(5)), R(0) = R(0) & 0x23u, CMPS(R(0), 0) != 0)) {
                R(3) = 1;
            }
            if (CMPS(R(3), 0) != 0) {
                R(4) = 1;
            }
        }
        R(3) = R(4);
    }
}

/* 0x8008FDB0: dEf::dLevelEffect_c::~dLevelEffect_c (deleting) */
static void def_dLevelEffect_dtor(GM_CTX) {
    I2_FN(0x8008FDB0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        if (!CR_EQ &&
            (R(4) = LEVEL_EFFECT_VT, gm_set_u32(R(3) + EF_VTABLE, R(4)), BL(0x8008FDE8u, hle_cleanup__Q23mEf13levelEffect_cFv), CMPS(R(30), 0) != 0)) {
            R(3) = R(30); R(4) = 0; BL(0x8008FDFCu, hle___dt__Q23EGG6EffectFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30); BL(0x8008FE0Cu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* ================================================================== the pieces of a breaking block (by use: big brick, wooden box, icicle, volcanic rock, candlestick, Kamek's block) */
/* 0x8008FE30: (by use) (slot 12) kind, size, speeds: four pieces */
static void bb_create(GM_CTX) {
    SAVEGPR_FN(0x8008FE30u, 48);
    R(0) = gm_u32(R(3) + BB_PARAM);
    R(6) = 0;
    LFS(1, F_0);
    R(5) = 240;
    R(0) = (R(0) >> 8) & 0xFFu;
    LFS(2, F_M0_1875);
    LFS(0, F_M4);
    R(4) = 4;
    STFS(R(3) + BB_GRAVITY, 2);
    NV_R(30, R(3));
    STFS(R(3) + BB_SPEED_MIN, 1);
    STFS(R(3) + BB_SPEED_MIN_Y, 0);
    STFS(R(3) + BB_SPEED_MIN_Z, 1);
    gm_set_u16(R(3) + BB_ANGLE_X, (uint16_t)R(6));
    gm_set_u16(R(3) + BB_ANGLE_Y, (uint16_t)R(6));
    gm_set_u16(R(3) + BB_ANGLE_Z, (uint16_t)R(6));
    gm_set_u16(R(3) + BB_TIMER, (uint16_t)R(5));
    gm_set_u32(R(3) + BB_PIECE_NUM, R(4));
    gm_set_u32(R(3) + BB_KIND, R(0));
    if (CMPS(R(0), 2) == 0 || CMPS(R(0), 7) == 0 || CMPS(R(0), 8) == 0 || CMPS(R(0), 4) == 0) {
        LFS(0, F_0_8);
        FILLF(R(3) + BB_SCALE, 0, 3);
    } else {
        LFS(0, F_1);
        FILLF(R(3) + BB_SCALE, 0, 3);
    }
    R(3) = R(30); BL(0x8008FF64u, hle_fn_80090600);
    R(0) = gm_u32(R(30) + BB_KIND);
    NV_R(31, R(30) + BB_PIECES);
    R(3) = gm_u32(R(30) + BB_PARAM);
    const int c1 = CMPS(R(0), 6);
    R(0) = R(3) & 0x3u;
    if (c1 != 0) {
        LFS(0, F_5500);
        STFS(R(30) + BB_POS_Z, 0);
    }
    NV_R(25, HA(BB_OFS));
    NV_R(26, HA(BB_SPEEDS));
    NV_R(24, BB_OFS);
    R(0) = R(0) << 5;
    NV_R(27, BB_SPEEDS);
    LFS(16, F_M8);
    LFS(17, F_8);
    NV_R(28, R(24));
    LFS(15, F_16);
    NV_R(23, R(27) + R(0));
    LFS(18, F_M1);
    NV_R(22, 0);
    LFS(19, F_2_5);
    NV_R(29, 1);
    LFS(20, F_M0_5);
    LFS(21, F_4_5);
    LFS(22, F_0_75);
    LFS(23, F_3_5);
    LFS(24, F_1_25);
    LFS(25, F_2);
    LFS(26, F_M2);
    LFS(27, F_4);
    LFS(28, F_3);
    LFS(29, F_0_5);
    LFS(30, F_0);
    LFS(31, F_0_9);
    for (;;) {
        R(0) = gm_u32(R(30) + BB_PIECE_NUM);
        if (CMPS(R(22), R(0)) >= 0) return;
        GM_LOOP();
        LFS(0, R(30) + BB_POS);
        STFS(R(31) + PI_POS, 0);
        LFS(0, R(30) + BB_POS_Y);
        STFS(R(31) + PI_POS_Y, 0);
        FS(0, F(0) + F(15));
        LFS(1, R(30) + BB_POS_Z);
        STFS(R(31) + PI_POS_Z, 1);
        STFS(R(31) + PI_POS_Y, 0);
        R(0) = gm_u8(BB_OFS_INIT);
        R(0) = (uint32_t)(int32_t)(int8_t)R(0);
        if (CMPS(R(0), 0) == 0) {
            STFS(BB_OFS, 16);
            EB_STFS(R(28) + 4, 17, 16, 16, 17, 17, 17, 16);
            gm_set_u8(BB_OFS_INIT, (uint8_t)R(29));
        }
        LFS(2, R(31) + PI_POS);
        LFS(1, R(24));
        LFS(0, R(24) + 4);
        FS(1, F(2) + F(1));
        STFS(R(31) + PI_POS, 1);
        LFS(1, R(31) + PI_POS_Y);
        FS(0, F(1) + F(0));
        STFS(R(31) + PI_POS_Y, 0);
        R(0) = gm_u8(BB_SPEEDS_INIT);
        R(0) = (uint32_t)(int32_t)(int8_t)R(0);
        if (CMPS(R(0), 0) == 0) {
            STFS(BB_SPEEDS, 18);
            EB_STFS(R(27) + 4, 19, 20, 21, 22, 23, 24, 25, 26, 27, 18, 28, 29, 21, 24, 19);
            gm_set_u8(BB_SPEEDS_INIT, (uint8_t)R(29));
        }
        LFS(0, R(23));
        STFS(R(31) + PI_SPEED, 0);
        LFS(0, R(23) + 4);
        STFS(R(31) + PI_SPEED_Y, 0);
        LFS(1, F_1);
        BL(0x800900C8u, hle_fn_800B2F10);
        LFS(0, R(31) + PI_SPEED_Y);
        FS(0, F(0) + F(1));
        STFS(R(31) + PI_SPEED_Y, 0);
        STFS(R(31) + PI_SPEED_Z, 30);
        gm_set_u8(R(31) + PI_NO, (uint8_t)R(22));
        R(0) = gm_u32(R(30) + BB_KIND);
        if (CMPS(R(0), 3) == 0) {
            LFS(0, R(31) + PI_SPEED);
            FS(0, F(0) * F(22));
            STFS(R(31) + PI_SPEED, 0);
            LFS(0, R(31) + PI_SPEED_Y);
            FS(0, F(0) * F(22));
            STFS(R(31) + PI_SPEED_Y, 0);
        } else if (CMPS(R(0), 2) == 0 || CMPS(R(0), 4) == 0) {
            LFS(0, R(31) + PI_SPEED);
            FS(0, F(0) * F(31));
            STFS(R(31) + PI_SPEED, 0);
            LFS(0, R(31) + PI_SPEED_Y);
            FS(0, F(0) * F(31));
            STFS(R(31) + PI_SPEED_Y, 0);
        } else if (CMPS(R(0), 8) == 0) {
            LFS(0, R(31) + PI_SPEED);
            FS(0, F(0) * F(31));
            STFS(R(31) + PI_SPEED, 0);
            LFS(0, R(31) + PI_SPEED_Y);
            FS(0, F(0) * F(31));
            STFS(R(31) + PI_SPEED_Y, 0);
        } else if (CMPS(R(0), 7) == 0) {
            LFS(0, R(31) + PI_SPEED);
            FS(0, F(0) * F(22));
            STFS(R(31) + PI_SPEED, 0);
            LFS(0, R(31) + PI_SPEED_Y);
            FS(0, F(0) * F(22));
            STFS(R(31) + PI_SPEED_Y, 0);
        }
        NV_R(31, R(31) + PI_SIZE);
        NV_R(24, R(24) + PLACE_SIZE);
        NV_R(23, R(23) + PLACE_SIZE);
        NV_R(22, R(22) + 1);
    }
}

/* 0x80090230: (by use) (slot 16) every piece falls; dead at the end of the timer */
static void bb_execute(GM_CTX) {
    I2_FN(0x80090230u);
    const gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(4) = gm_u16(R(3) + BB_TIMER);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u16(R(3) + BB_TIMER, (uint16_t)R(0));
    }
    R(0) = gm_u16(R(3) + BB_TIMER);
    if (CMPS(R(0), 0) == 0) {
        R(0) = 1;
        gm_set_u32(R(3) + BB_DEAD, R(0));
        return;
    }
    R(0) = gm_u32(R(3) + BB_PIECE_NUM);
    NV_R(31, R(3) + BB_PIECES);
    R(4) = (uint32_t)(int32_t)gm_s16(R(3) + BB_ANGLE_Z);
    NV_R(30, 0);
    const int c1 = CMPS(R(0), 0);
    R(0) = R(4) + BLOCK_TURN;
    gm_set_u16(R(3) + BB_ANGLE_Z, (uint16_t)R(0));
    if (c1 > 0) {
        LFS(31, F_0_5);
        for (;;) {
            R(0) = gm_u32(R(29) + BB_PIECE_NUM);
            if (CMPS(R(30), R(0)) >= 0) break;
            GM_LOOP();
            LFS(0, R(31) + PI_POS);
            R(3) = R(29);
            STFS(R(29) + BB_POS, 0);
            COPYF(0, R(29) + BB_POS_Y, R(31) + PI_POS_Y, 5);
            BL(0x800902E0u, hle_fn_800922D0);
            R(0) = gm_u32(R(29) + BB_PARAM);
            LFS(0, R(29) + BB_SPEED_Z);
            LFS(1, R(29) + BB_SPEED_Y);
            R(0) = (R(0) >> 4) & 0x1u;
            LFS(2, R(29) + BB_SPEED);
            STFS(sp + 20, 2);
            STFS(sp + 24, 1);
            STFS(sp + 28, 0);
            if (CMPS(R(0), 0) != 0) {
                FS(2, F(2) * F(31));
                FS(1, F(1) * F(31));
                FS(0, F(0) * F(31));
                STFS(sp + 20, 2);
                STFS(sp + 24, 1);
                STFS(sp + 28, 0);
            }
            LFS(0, sp + 28);
            R(3) = R(29);
            LFS(1, sp + 24);
            R(4) = sp + 8;
            LFS(2, sp + 20);
            STFS(sp + 8, 2);
            STFS(sp + 12, 1);
            STFS(sp + 16, 0);
            BL(0x80090340u, hle_fn_80092290);
            LFS(0, R(29) + BB_SPEED);
            NV_R(30, R(30) + 1);
            STFS(R(31) + PI_SPEED, 0);
            LFS(0, R(29) + BB_SPEED_Y);
            STFS(R(31) + PI_SPEED_Y, 0);
            LFS(0, R(29) + BB_SPEED_Z);
            STFS(R(31) + PI_SPEED_Z, 0);
            COPYF(0, R(31) + PI_POS, R(29) + BB_POS, 3);
            NV_R(31, R(31) + PI_SIZE);
        }
    }
    R(3) = R(29); BL(0x8009038Cu, hle_fn_80090440);
    R(3) = R(29); BL(0x80090394u, hle_fn_80090590);
}

/* 0x800903C0: (by use) (slot 20) */
static void bb_draw(GM_CTX) {
    I2_FN(0x800903C0u);
    NV_R(31, R(3) + BB_MDLS);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(0) = gm_u32(R(29) + BB_PIECE_NUM);
        if (CMPS(R(30), R(0)) >= 0) return;
        GM_LOOP();
        R(3) = R(31); VCALL(0x800903FCu, R(31), 0, 20);
        NV_R(31, R(31) + 64);
        NV_R(30, R(30) + 1);
    }
}

/* 0x80090430: (by use) (slot 24, empty) */
static void bb_destroy(GM_CTX) { }

/* a piece's model: its matrix at mtx from the position pos and the angles (through the stack at sp + 8 ..
   + 36; fn_80064AF0: a looping course's shift), its scale, calcWorld */
static void ea_piece_mdl(GM_CTX, gptr sp, const uint32_t *ra, gptr mtx, gptr pos, const gptr *ang, gptr mdl, gptr scale) {
    R(3) = sp + 28;
    R(4) = sp + 20; R(5) = 1;
    COPYF(0, sp + 28, pos, 3);
    for (int k = 0; k < 3; k++) { R(0) = (uint32_t)(int32_t)gm_s16(ang[k]); gm_set_u16(sp + 20 + 2 * k, (uint16_t)R(0)); }
    BL(ra[0], hle_fn_80064AF0);
    LFS(3, sp + 36); LFS(2, sp + 32); LFS(1, sp + 28);
    R(3) = mtx; BL(ra[1], PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 22); gm_set_u16(sp + 16, (uint16_t)R(0));
    R(3) = mtx; R(4) = sp + 16; BL(ra[2], hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 20); gm_set_u16(sp + 12, (uint16_t)R(0));
    R(3) = mtx; R(4) = sp + 12; BL(ra[3], hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 24); gm_set_u16(sp + 8, (uint16_t)R(0));
    R(3) = mtx; R(4) = sp + 8; BL(ra[4], hle_applyRotationZ__4mMtxFPs);
    R(3) = mdl; R(4) = mtx; BL(ra[5], hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = mdl; R(4) = scale; BL(ra[6], hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = mdl; R(4) = 0; BL(ra[7], hle_calcWorld__Q23m3d5mdl_cFb);
}
/* 0x80090440: (by use) the pieces' matrices; the joints of the kinds 4 and 5 */
static void bb_calcMdl(GM_CTX) {
    static const uint32_t ra[8] = { 0x800904ACu, 0x800904C0u, 0x800904D4u, 0x800904E8u, 0x800904FCu, 0x80090508u, 0x80090514u, 0x80090520u };
    SAVEGPR_FN(0x80090440u, 160);
    const gptr sp = gm_frame_sp;
    NV_R(27, R(3));
    NV_R(29, R(3) + BB_PIECES); NV_R(30, R(27)); NV_R(31, R(3) + BB_MDLS);
    for (NV_R(28, 0);;) {
        R(0) = gm_u32(R(27) + BB_PIECE_NUM);
        if (CMPS(R(28), R(0)) >= 0) return;
        GM_LOOP();
        const gptr ang[3] = { R(27) + BB_ANGLE_X, R(27) + BB_ANGLE_Y, R(27) + BB_ANGLE_Z };
        ea_piece_mdl(GM_PASS, sp, ra, sp + 88, R(29) + PI_POS, ang, R(31), R(27) + BB_SCALE);
        R(3) = gm_u32(R(27) + BB_KIND);
        R(0) = R(3) - BBK_CANDLE;
        if (CMPU(R(0), 1) <= 0) {
            R(3) = R(31); R(5) = sp + 40; R(4) = 0; BL(0x80090540u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
            LFS(2, sp + 84); LFS(1, sp + 68); LFS(0, sp + 52);      /* the translation */
            STFS(R(30) + BB_JOINTS, 0); STFS(R(30) + BB_JOINTS_Y, 1); STFS(R(30) + BB_JOINTS_Z, 2);
        }
        NV_R(29, R(29) + PI_SIZE);
        NV_R(31, R(31) + BB_MDL_SIZE);
        NV_R(30, R(30) + VEC_SIZE);
        NV_R(28, R(28) + 1);
    }
}

/* 0x80090590: (by use) the smoke of the kinds 4 and 5 */
static void bb_smoke(GM_CTX) {
    I2_FN(0x80090590u);
    NV_R(29, R(3));
    R(4) = gm_u32(R(3) + BB_KIND);
    R(0) = R(4) - 4;
    if (CMPU(R(0), 1) > 0) return;
    NV_R(31, R(3) + BB_JOINTS);
    NV_R(30, 0);
    for (;;) {
        R(0) = gm_u32(R(29) + BB_PIECE_NUM);
        if (CMPS(R(30), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = R(31); BL(0x800905D0u, hle_fn_800945D0);
        NV_R(31, R(31) + SMDL_SIZE);
        NV_R(30, R(30) + 1);
    }
}

/* 0x80090600: (by use) the kind's archive, models and colours */
static void bb_createMdl(GM_CTX) {
    SAVEGPR_FN(0x80090600u, 80);
    const gptr sp = gm_frame_sp;
    R(4) = HA(MHEAP_GAMEHEAPS);
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    NV_R(29, R(3));
    NV_R(31, BB_NAMES);
    R(4) = (uint32_t)-1;
    R(6) = 0; R(7) = 32; R(3) = R(3) + BB_HEAP; BL(0x8009063Cu, hle_createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl);
    R(0) = gm_u32(R(29) + BB_KIND);
    R(3) = R(31) + BBN_ARCS;
    R(6) = gm_u32(TS_RES_MNG_P);
    R(5) = R(31) + BBN_FILES;
    R(0) = R(0) << 2;
    R(4) = gm_u32(R(3) + R(0));
    R(3) = R(6) + TS_RES_MNG; R(5) = gm_u32(R(5) + R(0)); BL(0x80090660u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + BB_RES, R(3));
    NV_R(23, R(31) + BBN_MDLS);
    NV_R(30, 0);
    NV_R(25, BB_MDL_HEAPS);
    NV_R(28, 0);
    NV_R(27, 0);
    NV_R(26, 0);
    for (;;) {
        R(0) = gm_u32(R(29) + BB_PIECE_NUM);
        if (CMPS(R(30), R(0)) >= 0) {
            R(3) = R(29) + BB_HEAP; BL(0x800907B8u, hle_adjustFrmHeap__16dHeapAllocator_cFv);
            return;
        }
        GM_LOOP();
        R(0) = gm_u32(R(29) + BB_KIND);
        R(3) = R(29) + BB_RES;
        R(0) = R(0) << 4;
        R(0) = R(23) + R(0);
        R(4) = gm_u32(R(26) + R(0)); BL(0x8009069Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
        R(0) = gm_u32(R(29) + BB_KIND);
        R(4) = R(29) + R(28);
        NV_R(21, R(4) + BB_MDLS);
        NV_R(24, R(3));
        R(0) = R(0) << 2;
        gm_set_u32(sp + 16, R(3));
        R(6) = gm_u32(R(25) + R(0));
        R(3) = R(21);
        R(4) = sp + 16;
        R(5) = R(29) + BB_HEAP; R(7) = 1; R(8) = 0; BL(0x800906D0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
        R(3) = R(21); BL(0x800906D8u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
        R(3) = gm_u32(R(29) + BB_KIND);
        R(0) = R(3) - 7;
        if (CMPU(R(0), 2) <= 0) {
            R(3) = R(29) + BB_RES; R(4) = R(31) + BBN_ANM; BL(0x800906F4u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
            R(4) = R(29) + R(27);
            gm_set_u32(sp + 8, R(3));
            NV_R(22, R(4) + BB_CLRS);
            R(5) = sp + 8;
            gm_set_u32(sp + 12, R(24));
            R(4) = sp + 12;
            R(3) = R(22);
            R(6) = R(29) + BB_HEAP;
            R(7) = 0;
            R(8) = 1; BL(0x80090720u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
            R(3) = R(21); R(4) = R(22); VCALL(0x80090738u, R(21), 0, VT_M3_SET_ANM);
            R(3) = R(22); R(4) = 1; R(5) = 0; BL(0x80090748u, hle_setEntryByte34__Q23m3d8anmClrFUci);
            R(0) = gm_u32(R(29) + BB_KIND);
            if (CMPS(R(0), 7) == 0) {
                LFS(1, F_2);
                R(3) = R(22); R(4) = 0; BL(0x80090764u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
            } else if (CMPS(R(0), 8) != 0) {
                LFS(1, F_0);
                R(3) = R(22); R(4) = 0; BL(0x80090794u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
            } else {
                LFS(1, F_1);
                R(3) = R(22); R(4) = 0; BL(0x80090780u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
            }
        }
        NV_R(30, R(30) + 1);
        NV_R(28, R(28) + BB_MDL_SIZE);
        NV_R(27, R(27) + BB_CLR_SIZE);
        NV_R(26, R(26) + 4);
    }
}

/* 0x800907D0: (by use) (deleting) */
static void bb_dtor(GM_CTX) {
    I2_FN(0x800907D0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(5) = 12; R(4) = MVEC_DTOR; R(6) = 4; R(3) = R(3) + BB_JOINTS; BL(0x8009080Cu, __destroy_arr_802DCA98);
        R(3) = R(30) + BB_PIECES; R(4) = BB_PIECE_DTOR; R(5) = 28; R(6) = 4; BL(0x80090824u, __destroy_arr_802DCA98);
        R(3) = R(30) + BB_CLRS; R(4) = CLR_DTOR; R(5) = 44; R(6) = 4; BL(0x8009083Cu, __destroy_arr_802DCA98);
        R(3) = R(30) + BB_MDLS; R(4) = MDL_DTOR; R(5) = 64; R(6) = 4; BL(0x80090854u, __destroy_arr_802DCA98);
        R(3) = R(30) + BB_HEAP; R(4) = (uint32_t)-1; BL(0x80090860u, hle___dt__16dHeapAllocator_cFv);
        if (CMPS(R(30), 0) != 0) {
            R(4) = R(30) + BB_NODE;
            R(3) = VT_EA;
            gm_set_u32(R(30) + BB_VTABLE, R(3));
            R(3) = EA_LIST; BL(0x80090880u, hle_fn_80160F60);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30); BL(0x80090890u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x800908B0: (by use) a piece's destructor (deleting) */
static void bb_piece_dtor(GM_CTX) {
    I2_FN(0x800908B0u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0 && CMPS(R(4), 0) > 0) {
        BL(0x800908D8u, hle___dl__FPv);
    }
    R(3) = R(31);
}

/* ================================================================== the effect actor, the base of them all (by use) */
/* 0x800908F0: (by use) the base: (deleting) */
static void ea_dtor(GM_CTX) {
    I2_FN(0x800908F0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(4) = R(30) + EA_NODE;
        R(5) = VT_EA;
        gm_set_u32(R(3) + EA_VTABLE, R(5));
        R(3) = EA_LIST; BL(0x8009092Cu, hle_fn_80160F60);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30); BL(0x8009093Cu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x80090960: (by use) (slot 24, empty) */
static void ea_destroy(GM_CTX) { }

/* 0x80090970: (by use) (slot 20, empty) */
static void ea_draw(GM_CTX) { }

/* 0x80090980: (by use) (slot 16, empty) */
static void ea_execute(GM_CTX) { }

/* 0x80090990: (by use) (slot 12, empty) */
static void ea_create(GM_CTX) { }

/* ================================================================== the pieces of a background tile (by use: dEffectBreakMgr_c::spawnTile) */
/* 0x800909A0: (by use) (slot 12) fewer pieces the more tiles break; the tile renderers into the background's list */
static void tb_create(GM_CTX) {
    SAVEGPR_FN(0x800909A0u, 64);
    R(0) = gm_u32(R(3) + TB_PARAM);
    NV_R(27, R(3));
    NV_R(31, (R(0) >> 8) & 0xFu);
    if (CMPU(R(31), 9) >= 0) {
        NV_R(31, 0);
    }
    LFS(0, F_1_TB);
    R(0) = 0;
    LFS(2, F_0_TB);
    LFS(3, F_M0_1875_TB);
    LFS(1, F_M4_TB);
    gm_set_u32(R(3) + TB_KIND, R(31));
    gm_set_u32(R(3) + TB_TURN, R(0));
    STFS(R(3) + TB_GRAVITY, 3);
    STFS(R(3) + TB_SPEED_MIN, 2);
    STFS(R(3) + TB_SPEED_MIN_Y, 1);
    STFS(R(3) + TB_SPEED_MIN_Z, 2);
    gm_set_u16(R(3) + TB_ANGLE_X, (uint16_t)R(0));
    gm_set_u16(R(3) + TB_ANGLE_Y, (uint16_t)R(0));
    gm_set_u16(R(3) + TB_ANGLE_Z, (uint16_t)R(0));
    FILLF(R(3) + TB_SCALE, 0, 3);
    R(5) = gm_u32(DEFFACTORMNG_C_M_INSTANCE);
    R(4) = gm_u16(R(5));
    R(0) = R(4) + 1;
    gm_set_u16(R(5), (uint16_t)R(0));
    R(4) = gm_u32(DEFFACTORMNG_C_M_INSTANCE);
    R(0) = gm_u16(R(4));
    if (CMPU(R(0), 16) >= 0) {
        R(4) = 64;
        R(0) = 2;
        gm_set_u16(R(3) + TB_TIMER, (uint16_t)R(4));
        gm_set_u32(R(3) + TB_PIECE_NUM, R(0));
    } else if (CMPU(R(0), 12) < 0) {
        R(4) = 128;
        R(0) = 4;
        gm_set_u16(R(3) + TB_TIMER, (uint16_t)R(4));
        gm_set_u32(R(3) + TB_PIECE_NUM, R(0));
    } else {
        R(4) = 96;
        R(0) = 3;
        gm_set_u16(R(3) + TB_TIMER, (uint16_t)R(4));
        gm_set_u32(R(3) + TB_PIECE_NUM, R(0));
    }
    R(3) = 0x10000u;
    NV_R(21, 0);
    R(3) = R(3) - HALF_TURN; BL(0x80090A98u, hle_rndInt__8dGameComFUl);
    R(0) = R(3) & 0x1u;
    if (CMPS(R(0), 0) != 0) {
        NV_R(21, 1);
    }
    R(4) = gm_u32(R(27) + TB_PARAM);
    R(0) = (R(21) << 2) & 0x3FCu;
    R(5) = TB_PATTERNS;
    LFS(0, F_5500_TB);
    NV_R(30, gm_u32(R(5) + R(0)));
    R(0) = R(31) << 3;
    R(3) = TB_TILE_NOS;
    LFS(31, F_8_TB);
    STFS(R(27) + TB_POS_Z, 0);
    NV_R(24, R(27));
    LFS(29, F_0_8_TB);
    NV_R(31, R(27));
    LFS(30, F_0_TB);
    NV_R(29, R(4) & 0x3u);
    NV_R(28, R(27) + TB_PIECES);
    NV_R(23, R(27) + TB_BG);
    NV_R(22, R(27) + TB_TILES);
    NV_R(21, R(3) + R(0));
    NV_R(20, 0);
    NV_R(26, 0x10000u);
    for (;;) {
        R(0) = gm_u32(R(27) + TB_PIECE_NUM);
        if (CMPS(R(20), R(0)) >= 0) return;
        GM_LOOP();
        LFS(0, R(27) + TB_POS);
        STFS(R(28) + PI_POS, 0);
        FS(2, F(0) - F(31));
        LFS(0, R(27) + TB_POS_Y);
        STFS(R(28) + PI_POS_Y, 0);
        FS(1, F(0) + F(31));
        LFS(0, R(27) + TB_POS_Z);
        STFS(R(28) + PI_POS_Z, 0);
        STFS(R(28) + PI_POS, 2);
        STFS(R(28) + PI_POS_Y, 1);
        LFS(0, R(30));
        FS(0, F(2) + F(0));
        STFS(R(28) + PI_POS, 0);
        LFS(0, R(30) + 4);
        FS(0, F(1) + F(0));
        STFS(R(28) + PI_POS_Y, 0);
        if (CMPS(R(29), 0) == 0) {
            LFS(0, R(30) + TBP_SPEED_0);
            STFS(R(28) + PI_SPEED, 0);
            LFS(0, R(30) + TBP_SPEED_0 + 4);
            STFS(R(28) + PI_SPEED_Y, 0);
        } else if (CMPU(R(29), 1) == 0) {
            LFS(0, R(30) + TBP_SPEED_1);
            STFS(R(28) + PI_SPEED, 0);
            LFS(0, R(30) + TBP_SPEED_1 + 4);
            STFS(R(28) + PI_SPEED_Y, 0);
        } else if (CMPU(R(29), 2) != 0) {
            if (CMPU(R(29), 3) == 0) {
                LFS(0, R(30) + TBP_SPEED_3);
                STFS(R(28) + PI_SPEED, 0);
                LFS(0, R(30) + TBP_SPEED_3 + 4);
                STFS(R(28) + PI_SPEED_Y, 0);
            }
        } else {
            LFS(0, R(30) + TBP_SPEED_2);
            STFS(R(28) + PI_SPEED, 0);
            LFS(0, R(30) + TBP_SPEED_2 + 4);
            FS(0, F(29) + F(0));
            STFS(R(28) + PI_SPEED_Y, 0);
        }
        R(3) = R(26) - HALF_TURN; BL(0x80090BB8u, hle_rndInt__8dGameComFUl);
        R(0) = R(3) & 0x1u;
        if (CMPS(R(0), 0) == 0) {
            LFS(1, F_0_5_TB);
            BL(0x80090BE0u, hle_fn_800B2F10);
            LFS(0, R(28) + PI_SPEED);
            FS(0, F(0) - F(1));
            STFS(R(28) + PI_SPEED, 0);
        } else {
            LFS(1, F_0_5_TB);
            BL(0x80090BC8u, hle_fn_800B2F10);
            LFS(0, R(28) + PI_SPEED);
            FS(0, F(0) + F(1));
            STFS(R(28) + PI_SPEED, 0);
        }
        LFS(1, F_1_TB);
        BL(0x80090BF4u, hle_fn_800B2F10);
        LFS(0, R(28) + PI_SPEED_Y);
        R(0) = (R(20) << 1) & 0x2u;
        FS(0, F(0) + F(1));
        STFS(R(28) + PI_SPEED_Y, 0);
        STFS(R(28) + PI_SPEED_Z, 30);
        gm_set_u8(R(28) + PI_NO, (uint8_t)R(0));
        NV_R(25, gm_u32(DBG_C_M_BG_P));
        R(3) = gm_u32(R(24) + TB_BG);
        if (CMPU(R(25), R(3)) != 0) {
            if (CMPS(R(3), 0) != 0) {
                ADDIC(5, 3, BG_TILE_LISTS);
                if (CMPS(R(5), 0) != 0) {
                    R(5) = R(5) - BG_TILE_LISTS;
                }
                R(4) = R(23); R(3) = R(3) + BG_TILE_LISTS; BL(0x80090C3Cu, hle_fn_80161800);
            }
            if (CMPS(R(25), 0) != 0) {
                ADDIC(5, 25, BG_TILE_LISTS);
                if (CMPS(R(5), 0) != 0) {
                    R(5) = R(5) - BG_TILE_LISTS;
                }
                R(4) = R(23); R(3) = R(25) + BG_TILE_LISTS; BL(0x80090C5Cu, hle_fn_80161750);
            }
        }
        R(3) = gm_u32(R(24) + TB_BG); R(4) = 0; BL(0x80090C68u, hle_getTileRendererList__7dBgGm_cFi);
        R(4) = R(22); BL(0x80090C70u, hle_add__Q212TileRenderer4ListFP12TileRenderer);
        R(0) = gm_u16(R(21));
        R(3) = R(22);
        gm_set_u16(R(31) + TB_TILES + TILE_NO, (uint16_t)R(0));
        LFS(0, R(28) + PI_POS_Y);
        LFS(1, R(28) + PI_POS);
        FNEG(2, 0);
        LFS(3, R(27) + TB_POS_Z);
        BL(0x80090C90u, hle_setPosition__12TileRendererFfff);
        NV_R(21, R(21) + 2);
        NV_R(28, R(28) + PI_SIZE);
        NV_R(30, R(30) + TBP_SIZE);
        NV_R(24, R(24) + TB_BGREF_SIZE);
        NV_R(23, R(23) + TB_BGREF_SIZE);
        NV_R(22, R(22) + TILE_SIZE);
        NV_R(31, R(31) + TILE_SIZE);
        NV_R(20, R(20) + 1);
    }
}

/* 0x80090CF0: (by use) (slot 16) */
static void tb_execute(GM_CTX) {
    I2_FN(0x80090CF0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u16(R(3) + TB_TIMER);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u16(R(3) + TB_TIMER, (uint16_t)R(0));
    }
    R(0) = gm_u16(R(3) + TB_TIMER);
    if (CMPS(R(0), 0) == 0) {
        R(0) = 1;
        gm_set_u32(R(3) + TB_DEAD, R(0));
        return;
    }
    R(4) = gm_u32(R(3) + TB_TURN);
    NV_R(29, R(3) + TB_PIECES);
    R(0) = gm_u32(R(3) + TB_PIECE_NUM);
    NV_R(28, 0);
    R(4) = R(4) + 1;
    R(5) = (uint32_t)(int32_t)gm_s16(R(3) + TB_ANGLE_Y);
    const int c1 = CMPS(R(0), 0);
    R(4) = R(4) & 0x7u;
    R(0) = R(5) + BLOCK_TURN;
    gm_set_u16(R(3) + TB_ANGLE_Y, (uint16_t)R(0));
    gm_set_u32(R(3) + TB_TURN, R(4));
    if (c1 <= 0) return;
    LFS(31, F_0_5_TB);
    NV_R(30, R(3) + TB_TILES);
    for (;;) {
        R(0) = gm_u32(R(31) + TB_PIECE_NUM);
        if (CMPS(R(28), R(0)) >= 0) break;
        GM_LOOP();
        LFS(0, R(29) + PI_POS);
        R(3) = R(31);
        STFS(R(31) + TB_POS, 0);
        COPYF(0, R(31) + TB_POS_Y, R(29) + PI_POS_Y, 5);
        BL(0x80090DB8u, hle_fn_800922D0);
        R(0) = gm_u32(R(31) + TB_PARAM);
        LFS(0, R(31) + TB_SPEED_Z);
        LFS(1, R(31) + TB_SPEED_Y);
        R(0) = (R(0) >> 4) & 0x1u;
        LFS(2, R(31) + TB_SPEED);
        STFS(sp + 20, 2);
        STFS(sp + 24, 1);
        STFS(sp + 28, 0);
        if (CMPS(R(0), 0) != 0) {
            FS(2, F(2) * F(31));
            FS(1, F(1) * F(31));
            FS(0, F(0) * F(31));
            STFS(sp + 20, 2);
            STFS(sp + 24, 1);
            STFS(sp + 28, 0);
        }
        LFS(0, sp + 28);
        R(3) = R(31);
        LFS(1, sp + 24);
        R(4) = sp + 8;
        LFS(2, sp + 20);
        STFS(sp + 8, 2);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
        BL(0x80090E18u, hle_fn_80092290);
        LFS(0, R(31) + TB_SPEED);
        R(3) = R(30);
        STFS(R(29) + PI_SPEED, 0);
        LFS(0, R(31) + TB_SPEED_Y);
        STFS(R(29) + PI_SPEED_Y, 0);
        LFS(0, R(31) + TB_SPEED_Z);
        STFS(R(29) + PI_SPEED_Z, 0);
        LFS(1, R(31) + TB_POS);
        STFS(R(29) + PI_POS, 1);
        LFS(0, R(31) + TB_POS_Y);
        STFS(R(29) + PI_POS_Y, 0);
        FNEG(2, 0);
        LFS(0, R(31) + TB_POS_Z);
        STFS(R(29) + PI_POS_Z, 0);
        LFS(3, R(31) + TB_POS_Z);
        BL(0x80090E58u, hle_setPosition__12TileRendererFfff);
        LFS(1, R(31) + TB_SCALE);
        R(3) = R(30);
        R(4) = (uint32_t)(int32_t)gm_s16(R(31) + TB_ANGLE_Y);
        BL(0x80090E68u, hle_fn_800146F0);
        R(0) = gm_u32(R(31) + TB_TURN);
        if (CMPS(R(0), 0) == 0) {
            R(3) = gm_u8(R(29) + PI_NO);
            R(0) = R(3) + 1;
            R(0) = R(0) & 0x3u;
            gm_set_u8(R(29) + PI_NO, (uint8_t)R(0));
        }
        NV_R(29, R(29) + PI_SIZE);
        NV_R(30, R(30) + TILE_SIZE);
        NV_R(28, R(28) + 1);
    }
}

/* 0x80090ED0: (by use) (slot 20, empty: the background draws them) */
static void tb_draw(GM_CTX) { }

/* 0x80090EE0: (by use) (slot 24) out of the list */
static void tb_destroy(GM_CTX) {
    I2_FN(0x80090EE0u);
    NV_R(30, R(3) + TB_TILES);
    NV_R(29, 0);
    NV_R(28, R(3));
    NV_R(31, R(28));
    for (;;) {
        R(0) = gm_u32(R(28) + TB_PIECE_NUM);
        if (CMPS(R(29), R(0)) >= 0) {
            R(4) = gm_u32(DEFFACTORMNG_C_M_INSTANCE);
            R(3) = gm_u16(R(4));
            R(0) = R(3) - 1;
            gm_set_u16(R(4), (uint16_t)R(0));
            return;
        }
        GM_LOOP();
        R(3) = gm_u32(R(31) + TB_BG);
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0; BL(0x80090F24u, hle_getTileRendererList__7dBgGm_cFi);
            R(4) = R(30); BL(0x80090F2Cu, hle_remove__Q212TileRenderer4ListFP12TileRenderer);
        }
        NV_R(31, R(31) + TB_BGREF_SIZE);
        NV_R(30, R(30) + TILE_SIZE);
        NV_R(29, R(29) + 1);
    }
}

/* 0x80090F80: (by use) (deleting) */
static void tb_dtor(GM_CTX) {
    I2_FN(0x80090F80u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(5) = 8; R(4) = TB_BGREF_DTOR; R(6) = 4; R(3) = R(3) + TB_BG; BL(0x80090FBCu, __destroy_arr_802DCA98);
        R(3) = R(30) + TB_PIECES; R(4) = TB_PIECE_DTOR; R(5) = 28; R(6) = 4; BL(0x80090FD4u, __destroy_arr_802DCA98);
        R(3) = R(30) + TB_TILES; R(4) = TILE_DTOR; R(5) = 36; R(6) = 4; BL(0x80090FECu, __destroy_arr_802DCA98);
        if (CMPS(R(30), 0) != 0) {
            R(4) = R(30) + TB_NODE;
            R(3) = VT_EA;
            gm_set_u32(R(30) + TB_VTABLE, R(3));
            R(3) = EA_LIST; BL(0x8009100Cu, hle_fn_80160F60);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30); BL(0x8009101Cu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x80091040: (by use) a reference to the background actor: its destructor (deleting) */
static void tb_bgref_dtor(GM_CTX) {
    I2_FN(0x80091040u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(3));
        if (CMPS(R(3), 0) != 0) {
            ADDIC(5, 3, BG_TILE_LISTS);
            if (CMPS(R(5), 0) != 0) {
                R(5) = R(5) - BG_TILE_LISTS;
            }
            R(4) = R(30); R(3) = R(3) + BG_TILE_LISTS; BL(0x80091088u, hle_fn_80161800);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30); BL(0x80091098u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x800910C0: (by use) a piece's destructor (deleting) */
static void tb_piece_dtor(GM_CTX) {
    I2_FN(0x800910C0u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0 && CMPS(R(4), 0) > 0) {
        BL(0x800910E8u, hle___dl__FPv);
    }
    R(3) = R(31);
}

/* ================================================================== the pieces of ice (by use: ice_piece, lift_icebox) */
/* 0x80091100: (by use) (slot 12) */
static void ip_create(GM_CTX) {
    I2_FN(0x80091100u);
    NV_R(31, R(3));
    BL(0x80091118u, hle_fn_800912A0);
    LFS(2, F_1_IP);
    R(0) = 240;
    LFS(1, F_M0_1875_IP);
    R(3) = R(31);
    LFS(0, F_M4_IP);
    FILLF(R(31) + IP_SCALE, 2, 3);
    gm_set_u16(R(31) + IP_TIMER, (uint16_t)R(0));
    STFS(R(31) + IP_GRAVITY, 1);
    STFS(R(31) + IP_SPEED_MIN_Y, 0);
    BL(0x80091148u, hle_fn_800914C0);
    R(3) = R(31); BL(0x80091150u, hle_fn_80091520);
    R(3) = R(31); BL(0x80091158u, hle_fn_80091620);
}

/* 0x80091170: (by use) (slot 16) */
static void ip_execute(GM_CTX) {
    I2_FN(0x80091170u);
    NV_R(31, R(3));
    BL(0x80091188u, hle_fn_80091660);
    R(3) = gm_u16(R(31) + IP_TIMER);
    R(0) = R(3) - 1;
    gm_set_u16(R(31) + IP_TIMER, (uint16_t)R(0));
    R(0) = R(0) & 0xFFFFu;
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31); BL(0x800911B0u, hle_fn_800913A0);
    } else {
        R(0) = 1;
        gm_set_u32(R(31) + IP_DEAD, R(0));
    }
}

/* 0x800911D0: (by use) (slot 20) */
static void ip_draw(GM_CTX) {
    I2_FN(0x800911D0u);
    NV_R(31, R(3) + IP_MDLS);
    NV_R(30, 0);
    for (;;) {
        R(3) = R(31); VCALL(0x80091200u, R(31), 0, 20);
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + SMDL_SIZE);
        if (CMPS(R(30), 4) >= 0) return;
        GM_LOOP();
    }
}

/* 0x80091230: (by use) (slot 24) */
static void ip_destroy(GM_CTX) {
    I2_FN(0x80091230u);
    NV_R(30, R(3));
    BL(0x8009124Cu, hle_fn_8016A5D0);
    R(0) = gm_u32(R(30) + IP_HEAP_USED);
    if (CMPU(R(0), R(3)) == 0) return;
    NV_R(31, R(30) + IP_MDLS);
    NV_R(30, 0);
    for (;;) {
        R(3) = R(31); VCALL(0x80091274u, R(31), 0, 16);
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + SMDL_SIZE);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x800912A0: (by use) the heap, the file, the models */
static void ip_createMdl(GM_CTX) {
    SAVEGPR_FN(0x800912A0u, 48);
    const gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(3) + IP_PARAM);
    R(4) = HA(MHEAP_GAMEHEAPS);
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    NV_R(31, R(3));
    NV_R(28, (R(0) >> 4) & 0x3u);
    NV_R(30, IP_NAMES);
    R(4) = (uint32_t)-1;
    R(6) = 0; R(7) = 32; R(3) = R(3) + IP_HEAP; BL(0x800912E4u, hle_createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl);
    R(6) = gm_u32(TS_RES_MNG_P);
    R(0) = R(28) << 2;
    R(3) = R(30) + IPN_ARCS;
    R(5) = R(30) + IPN_FILES;
    R(4) = gm_u32(R(3) + R(0));
    R(3) = R(6) + TS_RES_MNG; R(5) = gm_u32(R(5) + R(0)); BL(0x80091304u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(5) = (uint32_t)((int32_t)R(28) * 12);
    R(0) = R(30) + IPN_MDLS;
    R(4) = 0x55550000u;
    gm_set_u32(R(31) + IP_RES, R(3));
    NV_R(29, R(31) + IP_MDLS);
    NV_R(28, R(0) + R(5));
    NV_R(30, R(4) + 21846);
    NV_R(27, 0);
    for (;;) {
        R(4) = MULHW(R(30), R(27));
        R(3) = R(31) + IP_RES;
        R(0) = R(4) >> 31;
        R(0) = R(4) + R(0);
        R(0) = (uint32_t)((int32_t)R(0) * 3);
        R(0) = R(27) - R(0);
        R(0) = R(0) << 2;
        R(4) = gm_u32(R(28) + R(0)); BL(0x80091348u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(29); R(4) = sp + 8; R(5) = R(31) + IP_HEAP; R(6) = 32; R(7) = 1; R(8) = 0; BL(0x80091368u, hle_fn_8016A3A0);
        R(3) = R(29); BL(0x80091370u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
        NV_R(27, R(27) + 1);
        NV_R(29, R(29) + SMDL_SIZE);
        if (CMPS(R(27), 4) >= 0) {
            R(3) = R(31) + IP_HEAP; BL(0x80091388u, hle_adjustFrmHeap__16dHeapAllocator_cFv);
            return;
        }
        GM_LOOP();
    }
}

/* 0x800913A0: (by use) the matrices */
static void ip_calcMdl(GM_CTX) {
    static const uint32_t ra[8] = { 0x8009140Cu, 0x80091420u, 0x80091434u, 0x80091448u, 0x8009145Cu, 0x80091468u, 0x80091474u, 0x80091480u };
    SAVEGPR_FN(0x800913A0u, 112);
    const gptr sp = gm_frame_sp;
    NV_R(26, R(3));
    NV_R(30, R(3) + IP_ANG_0X); NV_R(31, R(26)); NV_R(28, R(3) + IP_MDLS); NV_R(29, R(26));
    for (NV_R(27, 0);;) {
        const gptr ang[3] = { R(30), R(29) + IP_ANG_0Y, R(29) + IP_ANG_0Z };
        ea_piece_mdl(GM_PASS, sp, ra, sp + 40, R(31) + IP_POS_0X, ang, R(28), R(26) + IP_SCALE);
        NV_R(27, R(27) + 1);
        NV_R(30, R(30) + ANG_SIZE); NV_R(29, R(29) + ANG_SIZE); NV_R(28, R(28) + SMDL_SIZE); NV_R(31, R(31) + VEC_SIZE);
        if (CMPS(R(27), 4) >= 0) return;
        GM_LOOP();
    }
}

/* a falling piece: the gravity (no faster than SPEED_MIN_Y), the position, a turn to the side it flies to;
   pos, spd, ang_z: the piece's fields */
static void ea_piece_move(GM_CTX, gptr pos, gptr spd, gptr ang_z) {
    LFS(2, spd + 4); LFS(1, R(3) + EA_GRAVITY);
    FS(2, F(2) + F(1));
    STFS(spd + 4, 2);
    LFS(1, R(3) + EA_SPEED_MIN_Y);
    if (FLT(F(2), F(1))) STFS(spd + 4, 1);
    for (int k = 0; k < 3; k++) { LFS(2, pos + 4 * k); LFS(1, spd + 4 * k); FS(1, F(2) + F(1)); STFS(pos + 4 * k, 1); }
    LFS(1, spd);
    const int left = !FGE(F(1), F(0));
    R(4) = (uint32_t)(int32_t)gm_s16(ang_z);
    R(0) = left ? R(4) + PIECE_TURN : R(4) - PIECE_TURN;
    gm_set_u16(ang_z, (uint16_t)R(0));
}
/* n pieces, unrolled by two: r5 steps over the vectors, r6 over the angles */
static void ea_pieces_move(GM_CTX, int n, gptr zero, uint32_t pos, uint32_t spd, uint32_t ang_z) {
    R(0) = (uint32_t)n / 2; R(5) = R(3); LFS(0, zero); R(6) = R(3); R(7) = 0;
    ctx->ctr = R(0);
    for (;;) {
        for (uint32_t k = 0; k < 2; k++) ea_piece_move(GM_PASS, R(5) + pos + VEC_SIZE * k, R(5) + spd + VEC_SIZE * k, R(6) + ang_z + ANG_SIZE * k);
        R(5) = R(5) + 2 * VEC_SIZE; R(6) = R(6) + 2 * ANG_SIZE; R(7) = R(7) + 1;
        if (--ctx->ctr == 0) return;
        GM_LOOP();
    }
}
/* n positions from the one at sp + 8 (x, y, z in fp2, fp1, fp0) */
static void ea_pieces_pos(GM_CTX, gptr sp, gptr pos, int n) {
    STFS(sp + 8, 2); STFS(sp + 12, 1); STFS(sp + 16, 0);
    for (int k = 0; k < n; k++, pos += VEC_SIZE) { STFS(pos, 2); STFS(pos + 4, 1); STFS(pos + 8, 0); }
}
/* 0x800914C0: (by use) the positions */
static void ip_initPos(GM_CTX) {
    GM_FN(0x800914C0u); GM_NV_KEEP;
    LFS(0, R(3) + IP_POS_Z); LFS(1, R(3) + IP_POS_Y); LFS(2, R(3) + IP_POS);
    ea_pieces_pos(GM_PASS, gm_frame_sp, R(3) + IP_POS_0X, 4);
}

/* 0x80091520: (by use) the speeds, from a table made at the first call */
static void ip_initSpeed(GM_CTX) {
    R(0) = gm_u8(IP_SPEEDS_INIT);
    R(0) = (uint32_t)(int32_t)(int8_t)R(0);
    if (CMPS(R(0), 0) == 0) {
        R(5) = HA(IP_SPEEDS);
        LFS(11, F_M1_IP);
        R(4) = IP_SPEEDS;
        LFS(10, F_2_5_IP);
        LFS(8, F_4_5_IP);
        R(0) = 1;
        LFS(5, F_1_25_IP);
        LFS(9, F_M0_5_IP);
        LFS(7, F_0_75_IP);
        LFS(6, F_3_5_IP);
        LFS(4, F_2_IP);
        LFS(3, F_M2_IP);
        LFS(2, F_4_IP);
        LFS(1, F_3_IP);
        LFS(0, F_0_5_IP);
        STFS(IP_SPEEDS, 11);
        EB_STFS(R(4) + 4, 10, 9, 8, 7, 6, 5, 4, 3, 2, 11, 1, 0, 8, 5, 10);
        gm_set_u8(IP_SPEEDS_INIT, (uint8_t)R(0));
    }
    R(0) = gm_u32(R(3) + IP_PARAM);
    LFS(6, IP_ZERO);
    R(4) = IP_SPEEDS;
    R(0) = (R(0) << 5) & 0x20u;
    STFS(R(3) + IP_SPD_0Z, 6);
    R(4) = R(4) + R(0);
    LFS(8, R(4));
    STFS(R(3) + IP_SPD_0X, 8);
    EB_LFS(R(4) + 4, 7, 5, 4, 3, 2, 1, 0);
    STFS(R(3) + IP_SPD_0Y, 7);
    EB_STFS(R(3) + IP_SPD_1X, 5, 4, 6, 3, 2, 6, 1, 0, 6);
}

/* 0x80091620: (by use) the angles */
static void ip_initAngle(GM_CTX) {
    R(0) = 0;
    for (uint32_t k = 0; k < 4 * 3; k++) gm_set_u16(R(3) + IP_ANG_0X + 2 * k, (uint16_t)R(0));
}

/* 0x80091660: (by use) the gravity, the positions, the turns */
static void ip_move(GM_CTX) {
    ea_pieces_move(GM_PASS, 4, IP_ZERO, IP_POS_0X, IP_SPD_0X, IP_ANG_0Z);
}

/* 0x80091790: (by use) (deleting) */
static void ip_dtor(GM_CTX) {
    I2_FN(0x80091790u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CMPS(R(3), 0) != 0) {
        NV_R(31, HA(MVEC_DTOR));
        R(5) = 12; R(4) = MVEC_DTOR; R(6) = 4; R(3) = R(3) + IP_SPD_0X; BL(0x800917D0u, __destroy_arr_802DCA98);
        R(3) = R(29) + IP_POS_0X; R(4) = MVEC_DTOR; R(5) = 12; R(6) = 4; BL(0x800917E4u, __destroy_arr_802DCA98);
        R(3) = R(29) + IP_MDLS; R(4) = SMDL_DTOR; R(5) = 12; R(6) = 4; BL(0x800917FCu, __destroy_arr_802DCA98);
        R(3) = R(29) + IP_HEAP; R(4) = (uint32_t)-1; BL(0x80091808u, hle___dt__16dHeapAllocator_cFv);
        if (CMPS(R(29), 0) != 0) {
            R(4) = R(29) + IP_NODE;
            R(3) = VT_EA;
            gm_set_u32(R(29) + IP_VTABLE, R(3));
            R(3) = EA_LIST; BL(0x80091828u, hle_fn_80160F60);
        }
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29); BL(0x80091838u, hle___dl__FPv);
        }
    }
    R(3) = R(29);
}

/* ================================================================== the links of a broken chain (by use: wanwan_chainA / B) */
/* 0x80091860: (by use) (slot 12) */
static void wc_create(GM_CTX) {
    I2_FN(0x80091860u);
    NV_R(31, R(3));
    BL(0x80091878u, hle_fn_800919A0);
    LFS(2, F_1_5);
    R(0) = 240;
    LFS(1, F_M0_1875_WC);
    R(3) = R(31);
    LFS(0, F_M4_WC);
    FILLF(R(31) + WC_SCALE, 2, 3);
    gm_set_u16(R(31) + WC_TIMER, (uint16_t)R(0));
    STFS(R(31) + WC_GRAVITY, 1);
    STFS(R(31) + WC_SPEED_MIN_Y, 0);
    BL(0x800918A8u, hle_fn_80091BA0);
    R(3) = R(31); BL(0x800918B0u, hle_fn_80091C10);
    R(3) = R(31); BL(0x800918B8u, hle_fn_80091D10);
}

/* 0x800918D0: (by use) (slot 16) */
static void wc_execute(GM_CTX) {
    I2_FN(0x800918D0u);
    NV_R(31, R(3));
    BL(0x800918E8u, hle_fn_80091D60);
    R(3) = gm_u16(R(31) + WC_TIMER);
    R(0) = R(3) - 1;
    gm_set_u16(R(31) + WC_TIMER, (uint16_t)R(0));
    R(0) = R(0) & 0xFFFFu;
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31); BL(0x80091910u, hle_fn_80091A80);
    } else {
        R(0) = 1;
        gm_set_u32(R(31) + WC_DEAD, R(0));
    }
}

/* 0x80091930: (by use) (slot 20) */
static void wc_draw(GM_CTX) {
    I2_FN(0x80091930u);
    NV_R(31, R(3) + WC_MDLS);
    NV_R(30, 0);
    for (;;) {
        R(3) = R(31); VCALL(0x80091960u, R(31), 0, 20);
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + SMDL_SIZE);
        if (CMPS(R(30), 6) >= 0) return;
        GM_LOOP();
    }
}

/* 0x80091990: (by use) (slot 24, empty) */
static void wc_destroy(GM_CTX) { }

/* 0x800919A0: (by use) the heap, the file, the models */
static void wc_createMdl(GM_CTX) {
    I2_FN(0x800919A0u);
    const gptr sp = gm_frame_sp;
    R(4) = HA(MHEAP_GAMEHEAPS);
    R(6) = 0;
    R(7) = 32;
    NV_R(28, R(3));
    R(3) = R(3) + WC_HEAP;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = (uint32_t)-1; BL(0x800919DCu, hle_createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl);
    R(3) = gm_u32(TS_RES_MNG_P);
    R(5) = STR_WANWAN_BRRES; R(4) = STR_WANWAN; R(3) = R(3) + TS_RES_MNG; BL(0x800919F4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + WC_RES, R(3));
    NV_R(30, R(28) + WC_MDLS);
    NV_R(29, 0);
    NV_R(31, WC_MDL_NAMES);
    for (;;) {
        R(0) = (R(29) << 2) & 0x4u;
        R(3) = R(28) + WC_RES; R(4) = gm_u32(R(31) + R(0)); BL(0x80091A14u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(30); R(4) = sp + 8; R(5) = R(28) + WC_HEAP; R(6) = 32; R(7) = 1; R(8) = 0; BL(0x80091A34u, hle_fn_8016A3A0);
        R(3) = R(30); BL(0x80091A3Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + SMDL_SIZE);
        if (CMPS(R(29), 6) >= 0) {
            R(3) = R(28) + WC_HEAP; BL(0x80091A54u, hle_adjustFrmHeap__16dHeapAllocator_cFv);
            return;
        }
        GM_LOOP();
    }
}

/* 0x80091A80: (by use) the matrices */
static void wc_calcMdl(GM_CTX) {
    static const uint32_t ra[8] = { 0x80091AECu, 0x80091B00u, 0x80091B14u, 0x80091B28u, 0x80091B3Cu, 0x80091B48u, 0x80091B54u, 0x80091B60u };
    SAVEGPR_FN(0x80091A80u, 112);
    const gptr sp = gm_frame_sp;
    NV_R(26, R(3));
    NV_R(30, R(3) + WC_ANG_0X); NV_R(31, R(26)); NV_R(28, R(3) + WC_MDLS); NV_R(29, R(26));
    for (NV_R(27, 0);;) {
        const gptr ang[3] = { R(30), R(29) + WC_ANG_0Y, R(29) + WC_ANG_0Z };
        ea_piece_mdl(GM_PASS, sp, ra, sp + 40, R(31) + WC_POS_0X, ang, R(28), R(26) + WC_SCALE);
        NV_R(27, R(27) + 1);
        NV_R(30, R(30) + ANG_SIZE); NV_R(29, R(29) + ANG_SIZE); NV_R(28, R(28) + SMDL_SIZE); NV_R(31, R(31) + VEC_SIZE);
        if (CMPS(R(27), 6) >= 0) return;
        GM_LOOP();
    }
}

/* 0x80091BA0: (by use) the positions */
static void wc_initPos(GM_CTX) {
    GM_FN(0x80091BA0u); GM_NV_KEEP;
    LFS(0, WC_Z); LFS(1, R(3) + WC_POS_Y); LFS(2, R(3) + WC_POS);
    ea_pieces_pos(GM_PASS, gm_frame_sp, R(3) + WC_POS_0X, 6);
}

/* 0x80091C10: (by use) the speeds, from a table made at the first call */
static void wc_initSpeed(GM_CTX) {
    R(0) = gm_u8(WC_SPEEDS_INIT);
    R(0) = (uint32_t)(int32_t)(int8_t)R(0);
    if (CMPS(R(0), 0) == 0) {
        R(5) = HA(WC_SPEEDS);
        LFS(8, F_M1_WC);
        R(4) = WC_SPEEDS;
        LFS(7, F_1_75);
        LFS(5, F_2_75);
        R(0) = 1;
        LFS(3, F_2_25);
        LFS(6, F_M0_5_WC);
        LFS(4, F_M0_25);
        LFS(2, F_0_33);
        LFS(1, F_0_5_WC);
        LFS(0, F_0_85);
        STFS(WC_SPEEDS, 8);
        EB_STFS(R(4) + 4, 7, 6, 5, 4, 3, 2, 5, 1, 7, 0, 3);
        gm_set_u8(WC_SPEEDS_INIT, (uint8_t)R(0));
    }
    R(5) = HA(WC_SPEEDS);
    LFS(10, F_2_WC);
    R(4) = WC_SPEEDS;
    LFS(12, WC_SPEEDS);
    EB_LFS(R(4) + 4, 11, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0);
    EB_STFS(R(3) + WC_SPD_0X, 12, 11, 10, 9, 8, 10, 7, 6, 10, 5, 4, 10, 3, 2, 10, 1, 0, 10);
}

/* 0x80091D10: (by use) the angles */
static void wc_initAngle(GM_CTX) {
    R(0) = 0;
    for (uint32_t k = 0; k < 6 * 3; k++) gm_set_u16(R(3) + WC_ANG_0X + 2 * k, (uint16_t)R(0));
}

/* 0x80091D60: (by use) the gravity, the positions, the turns */
static void wc_move(GM_CTX) {
    ea_pieces_move(GM_PASS, 6, WC_ZERO, WC_POS_0X, WC_SPD_0X, WC_ANG_0Z);
}

/* 0x80091E90: (by use) (deleting) */
static void wc_dtor(GM_CTX) {
    I2_FN(0x80091E90u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CMPS(R(3), 0) != 0) {
        NV_R(31, HA(MVEC_DTOR));
        R(5) = 12; R(4) = MVEC_DTOR; R(6) = 6; R(3) = R(3) + WC_SPD_0X; BL(0x80091ED0u, __destroy_arr_802DCA98);
        R(3) = R(29) + WC_POS_0X; R(4) = MVEC_DTOR; R(5) = 12; R(6) = 6; BL(0x80091EE4u, __destroy_arr_802DCA98);
        R(3) = R(29) + WC_MDLS; R(4) = SMDL_DTOR; R(5) = 12; R(6) = 6; BL(0x80091EFCu, __destroy_arr_802DCA98);
        R(3) = R(29) + WC_HEAP; R(4) = (uint32_t)-1; BL(0x80091F08u, hle___dt__16dHeapAllocator_cFv);
        if (CMPS(R(29), 0) != 0) {
            R(4) = R(29) + WC_NODE;
            R(3) = VT_EA;
            gm_set_u32(R(29) + WC_VTABLE, R(3));
            R(3) = EA_LIST; BL(0x80091F28u, hle_fn_80160F60);
        }
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29); BL(0x80091F38u, hle___dl__FPv);
        }
    }
    R(3) = R(29);
}

/* ================================================================== the splashes on water, lava and poison (by use: dEffActorMng_c::createWaterSplashEff) */
/* 0x80091F60: (by use) (slot 12) */
static void ws_create(GM_CTX) {
    I2_FN(0x80091F60u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + WS_PARAM);
    R(4) = R(0) & 0xFu;
    R(0) = (R(0) >> 16) & 0x1u;
    gm_set_u32(R(3) + WS_KIND, R(4));
    gm_set_u32(R(3) + WS_BG_LAYER, R(0));
    BL(0x80091F8Cu, hle_fn_80092030);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 1;
        gm_set_u32(R(31) + WS_DEAD, R(0));
    }
}

/* 0x80091FB0: (by use) (slot 16) on the surface, until the effect ends */
static void ws_execute(GM_CTX) {
    I2_FN(0x80091FB0u);
    NV_R(31, R(3));
    BL(0x80091FC8u, hle_fn_80092150);
    R(3) = R(31) + WS_EFFECT;
    R(4) = R(31) + WS_POS; R(6) = R(31) + WS_SCALE; R(5) = 0; VCALL(0x80091FE8u, R(31), WS_EFFECT, VT_EF_FOLLOW);
    R(0) = cntlzw(R(3));
    R(0) = R(0) >> 5;
    if (CMPS(R(0), 0) != 0) {
        R(0) = 1;
        gm_set_u32(R(31) + WS_DEAD, R(0));
    }
}

/* 0x80092010: (by use) (slot 20, empty) */
static void ws_draw(GM_CTX) { }

/* 0x80092020: (by use) (slot 24, empty) */
static void ws_destroy(GM_CTX) { }

/* 0x80092030: (by use) the effect of the kind (the waves, 6 and 7, by themselves: 1) */
static void ws_start(GM_CTX) {
    I2_FN(0x80092030u);
    const gptr sp = gm_frame_sp;
    LFS(0, R(3) + WS_POS_Z);
    LFS(1, R(3) + WS_POS_Y);
    LFS(2, R(3) + WS_POS);
    R(4) = gm_u32(SCSTAGE_P);
    STFS(sp + 20, 2);
    STFS(sp + 24, 1);
    STFS(sp + 28, 0);
    LFS(3, R(3) + WS_SCALE_Z);
    LFS(1, R(3) + WS_SCALE_Y);
    LFS(2, R(3) + WS_SCALE);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 3);
    if (CMPS(R(4), 0) != 0 &&
        (R(0) = gm_u8(R(4) + STAGE_WORLD), CMPU(R(0), 7) == 0) &&
        (R(0) = gm_u8(R(4) + STAGE_COURSE), CMPU(R(0), 2) == 0)) {
        R(0) = gm_u32(R(3) + WS_KIND);
        if (CMPS(R(0), 4) == 0) {
            LFS(0, F_0_6);
            FS(2, F(2) * F(0));
            FS(1, F(1) * F(0));
            FS(0, F(3) * F(0));
            STFS(sp + 8, 2);
            STFS(sp + 12, 1);
            STFS(sp + 16, 0);
        }
        R(0) = gm_u32(R(3) + WS_KIND);
        if (CMPS(R(0), 5) == 0) {
            R(0) = 4;
            gm_set_u32(R(3) + WS_KIND, R(0));
        }
    }
    R(5) = gm_u32(R(3) + WS_KIND);
    R(0) = R(5) - 6;
    if (CMPU(R(0), 1) > 0) {
        R(3) = R(3) + WS_EFFECT;
        R(0) = R(5) << 2;
        R(6) = sp + 20;
        R(4) = WATER_EFFECTS;
        R(8) = sp + 8; R(4) = gm_u32(R(4) + R(0)); R(5) = 0; R(7) = 0; VCALL(0x80092138u, R(3), 0, VT_EF_CREATE_EFFECT);
        R(3) = 0;
    } else {
        R(0) = R(5) << 2;
        R(3) = WATER_EFFECTS;
        R(5) = sp + 20;
        R(3) = gm_u32(R(3) + R(0));
        R(7) = sp + 8; R(4) = 0; R(6) = 0; BL(0x80092100u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        R(3) = 1;
    }
}

/* 0x80092150: (by use) look for the surface, five steps up */
static void ws_surface(GM_CTX) {
    I2_FN(0x80092150u);
    const gptr sp = gm_frame_sp;
    LFS(0, F_0_WS);
    LFS(31, F_4_WS);
    NV_R(31, 0);
    NV_R(30, R(3));
    STFS(sp + 8, 0);
    LFS(0, F_8_WS);
    LFS(1, R(3) + WS_POS_Y);
    FS(30, F(1) - F(0));
    for (;;) {
        R(0) = gm_u32(R(30) + WS_BG_LAYER);
        FMR(2, 30);
        LFS(1, R(30) + WS_POS);
        R(4) = sp + 8; R(3) = R(0) & 0xFFu; BL(0x800921ACu, hle_checkWater__5dBc_cFffUcPf);
        if (CMPS(R(3), 0) != 0) break;
        NV_R(31, R(31) + 1);
        FS(30, F(30) + F(31));
        if (CMPS(R(31), 5) >= 0) return;
        GM_LOOP();
    }
    if (CMPS(R(3), 2) != 0) {
        LFS(0, sp + 8);
        STFS(R(30) + WS_POS_Y, 0);
    }
}

/* 0x80092200: (by use) (deleting) */
static void ws_dtor(GM_CTX) {
    I2_FN(0x80092200u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        ADDIC(3, 3, 104);
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0; BL(0x80092238u, hle___dt__Q23EGG6EffectFv);
        }
        if (CMPS(R(30), 0) != 0) {
            R(4) = R(30) + WS_NODE;
            R(3) = VT_EA;
            gm_set_u32(R(30) + WS_VTABLE, R(3));
            R(3) = EA_LIST; BL(0x80092258u, hle_fn_80160F60);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30); BL(0x80092268u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* ================================================================== the effect actor, the base of them all (by use) */
/* 0x80092290: (by use) the position by a speed */
static void ea_move(GM_CTX) {
    LFS(1, R(3) + EA_POS);
    LFS(0, R(4));
    LFS(2, R(3) + EA_POS_Y);
    FS(0, F(1) + F(0));
    LFS(1, R(3) + EA_POS_Z);
    STFS(R(3) + EA_POS, 0);
    LFS(0, R(4) + 4);
    FS(0, F(2) + F(0));
    STFS(R(3) + EA_POS_Y, 0);
    LFS(0, R(4) + 8);
    FS(0, F(1) + F(0));
    STFS(R(3) + EA_POS_Z, 0);
}

/* 0x800922D0: (by use) the gravity, no faster than SPEED_MIN_Y */
static void ea_fall(GM_CTX) {
    LFS(2, R(3) + EA_SPEED_Y);
    LFS(1, R(3) + EA_GRAVITY);
    LFS(0, R(3) + EA_SPEED_MIN_Y);
    FS(1, F(2) + F(1));
    STFS(R(3) + EA_SPEED_Y, 1);
    if (FLT(F(1), F(0))) {
        STFS(R(3) + EA_SPEED_Y, 0);
    }
}

/* ================================================================== dEffectBreakMgr_c / dEffActorMng_c, the effect actors' manager */
/* 0x80092300: (by use) dEffActorMng_c::dEffActorMng_c */
static void em_ctor(GM_CTX) {
    R(0) = 0;
    gm_set_u16(R(3) + EM_TILE_NUM, (uint16_t)R(0));
    gm_set_u32(DEFFACTORMNG_C_M_INSTANCE, R(3));
}

/* 0x80092310: (by use) dEffActorMng_c::~dEffActorMng_c (deleting) */
static void em_dtor(GM_CTX) {
    I2_FN(0x80092310u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        BL(0x80092338u, hle_fn_80092570);
        R(0) = 0;
        gm_set_u32(DEFFACTORMNG_C_M_INSTANCE, R(0));
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30); BL(0x80092350u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x80092370: (by use) position, parameter, layer, then its create */
static void em_entry(GM_CTX) {
    I2_FN(0x80092370u);
    R(3) = R(4);
    COPYF(0, R(4) + EA_POS, R(5), 3);
    gm_set_u32(R(4) + EA_PARAM, R(6));
    gm_set_u8(R(4) + EA_LAYER, (uint8_t)R(7));
    VCALL(0x800923B0u, R(4), 0, VT_EA_CREATE);
    R(3) = 1;
}

/* 0x800923D0: (by use) the dead ones out, then every one - not in a pause */
static void em_execute(GM_CTX) {
    I2_FN(0x800923D0u);
    NV_R(31, R(3));
    R(0) = gm_u8(DSCSTAGE_C_M_ISSTAFFCREDIT);
    if (CMPS(R(0), 0) == 0) {
        R(3) = gm_u32(FADER_P); VCALL(0x80092404u, R(3), 0, VT_FD_GET_STATUS);
        R(0) = R(3) - 1;
        R(0) = cntlzw(R(0));
        R(0) = R(0) >> 5;
        if (CMPS(R(0), 0) == 0) return;
        R(3) = (uint32_t)-1; BL(0x8009241Cu, hle_isGameStop__8dGameComFUl);
        if (CMPS(R(3), 0) != 0) return;
        R(3) = gm_u8(TIMESTOPFLAG);
        R(0) = R(3) & 0xFu;
        if (CMPS(R(0), 0) != 0) return;
        R(0) = R(3) & 0x1u;
        if (CMPS(R(0), 0) != 0) return;
    }
    R(3) = R(31); BL(0x80092444u, hle_fn_800924E0);
    NV_R(31, gm_u32(EA_LIST));
    for (;;) {
        if (CMPS(R(31), 0) == 0) break;
        GM_LOOP();
        R(3) = gm_u32(R(31) + ND_ACTOR);
        NV_R(31, gm_u32(R(31) + ND_NEXT));
        VCALL(0x80092464u, R(3), 0, VT_EA_EXECUTE);
    }
}

/* 0x80092480: (by use) every one */
static void em_draw(GM_CTX) {
    I2_FN(0x80092480u);
    NV_R(31, gm_u32(EA_LIST));
    for (;;) {
        if (CMPS(R(31), 0) == 0) return;
        GM_LOOP();
        R(3) = gm_u32(R(31) + ND_ACTOR);
        NV_R(31, gm_u32(R(31) + ND_NEXT));
        R(0) = gm_u32(R(3) + EA_DEAD);
        if (CMPS(R(0), 0) == 0) {
            VCALL(0x800924BCu, R(3), 0, VT_EA_DRAW);
        }
    }
}

/* 0x800924E0: (by use) delete the dead ones */
static void em_deleteDead(GM_CTX) {
    I2_FN(0x800924E0u);
    NV_R(30, gm_u32(EA_LIST));
    for (;;) {
        if (CMPS(R(30), 0) == 0) return;
        GM_LOOP();
        NV_R(31, gm_u32(R(30) + ND_ACTOR));
        NV_R(30, gm_u32(R(30) + ND_NEXT));
        R(0) = gm_u32(R(31) + EA_DEAD);
        if (CMPS(R(0), 0) != 0 && (R(3) = R(31), VCALL(0x80092524u, R(31), 0, VT_EA_DESTROY), CMPS(R(31), 0) != 0)) {
            R(3) = R(31); R(4) = 1; VCALL(0x80092544u, R(31), 0, VT_EA_DTOR);
        }
    }
}

/* 0x80092570: (by use) delete every one */
static void em_deleteAll(GM_CTX) {
    I2_FN(0x80092570u);
    NV_R(30, gm_u32(EA_LIST));
    for (;;) {
        if (CMPS(R(30), 0) == 0) return;
        GM_LOOP();
        NV_R(31, gm_u32(R(30) + ND_ACTOR));
        NV_R(30, gm_u32(R(30) + ND_NEXT));
        R(3) = R(31); VCALL(0x800925A8u, R(31), 0, VT_EA_DESTROY);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31); R(4) = 1; VCALL(0x800925C8u, R(31), 0, VT_EA_DTOR);
        }
    }
}

/* 0x800925F0: dEffectBreakMgr_c::spawnTile(position, parameter, layer): a background tile breaks */
static void em_spawnTile(GM_CTX) {
    SAVEGPR_FN(0x800925F0u, 32);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(30, R(6));
    R(3) = TB_SIZE; BL(0x8009261Cu, hle___nw__FUl);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(0) = 0;
        R(4) = VT_EA;
        gm_set_u32(R(3) + TB_VTABLE, R(4));
        R(4) = R(31) + TB_NODE;
        gm_set_u32(R(3) + TB_NODE, R(0));
        gm_set_u32(R(3) + TB_NODE_NEXT, R(0));
        gm_set_u32(R(3) + TB_NODE_OWNER, R(3));
        gm_set_u32(R(3) + TB_DEAD, R(0));
        R(3) = EA_LIST; BL(0x80092654u, hle_fn_80160FE0);
        R(3) = VT_TB;
        gm_set_u32(R(31) + TB_VTABLE, R(3));
        R(3) = R(31) + TB_TILES;
        R(4) = TILE_CTOR; R(5) = TILE_DTOR; R(6) = TILE_SIZE; R(7) = 4; BL(0x80092680u, __construct_array_802DC9A0);
        R(3) = R(31) + TB_PIECES;
        R(6) = PI_SIZE; R(4) = PIECE_CTOR; R(5) = TB_PIECE_DTOR; R(7) = 4; BL(0x800926A0u, __construct_array_802DC9A0);
        R(3) = R(31) + TB_BG;
        R(6) = TB_BGREF_SIZE; R(4) = BGREF_CTOR; R(5) = TB_BGREF_DTOR; R(7) = 4; BL(0x800926C0u, __construct_array_802DC9A0);
    }
    R(3) = R(27);
    R(4) = R(31); R(5) = R(28); R(6) = R(29); R(7) = (uint32_t)(int32_t)(int8_t)R(30); BL(0x800926D8u, hle_fn_80092370);
    R(0) = 0u - R(3);
    R(0) = R(0) | R(3);
    R(3) = R(0) >> 31;
}

/* 0x80092700: (by use) a piece's constructor (empty) */
static void em_piece_ctor(GM_CTX) { }

/* 0x80092710: (by use) a reference: empty */
static void em_bgref_ctor(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3), R(0));
    gm_set_u32(R(3) + 4, R(0));
}

/* 0x80092720: (by use) the pieces of ice */
static void em_spawnIce(GM_CTX) {
    SAVEGPR_FN(0x80092720u, 48);
    NV_R(25, R(3));
    NV_R(26, R(4));
    NV_R(27, R(5));
    NV_R(28, R(6));
    R(3) = IP_SIZE; BL(0x8009274Cu, hle___nw__FUl);
    NV_R(29, R(3));
    if (CMPS(R(3), 0) != 0) {
        NV_R(30, 0);
        R(4) = VT_EA;
        gm_set_u32(R(3) + IP_VTABLE, R(4));
        R(4) = R(29) + IP_NODE;
        gm_set_u32(R(3) + IP_NODE, R(30));
        gm_set_u32(R(3) + IP_NODE_NEXT, R(30));
        gm_set_u32(R(3) + IP_NODE_OWNER, R(3));
        gm_set_u32(R(3) + IP_DEAD, R(30));
        R(3) = EA_LIST; BL(0x80092784u, hle_fn_80160FE0);
        R(3) = R(29) + IP_HEAP;
        R(4) = VT_IP;
        gm_set_u32(R(29) + IP_VTABLE, R(4));
        BL(0x80092798u, hle___ct__16dHeapAllocator_cFv);
        gm_set_u32(R(29) + IP_RES, R(30));
        R(3) = R(29) + IP_MDLS;
        R(4) = SMDL_CTOR; R(5) = SMDL_DTOR; R(6) = SMDL_SIZE; R(7) = 4; BL(0x800927BCu, __construct_array_802DC9A0);
        NV_R(30, HA(MVEC_CTOR));
        NV_R(31, HA(MVEC_DTOR));
        R(3) = R(29) + IP_POS_0X;
        R(6) = VEC_SIZE; R(4) = MVEC_CTOR; R(5) = MVEC_DTOR; R(7) = 4; BL(0x800927DCu, __construct_array_802DC9A0);
        R(3) = R(29) + IP_SPD_0X;
        R(4) = MVEC_CTOR; R(5) = MVEC_DTOR; R(6) = VEC_SIZE; R(7) = 4; BL(0x800927F4u, __construct_array_802DC9A0);
    }
    R(3) = R(25);
    R(4) = R(29); R(5) = R(26); R(6) = R(27); R(7) = (uint32_t)(int32_t)(int8_t)R(28); BL(0x8009280Cu, hle_fn_80092370);
    R(0) = 0u - R(3);
    R(0) = R(0) | R(3);
    R(3) = R(0) >> 31;
}

/* 0x80092830: (by use) a block's pieces (kind) */
static void em_spawnBlock(GM_CTX) {
    SAVEGPR_FN(0x80092830u, 32);
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(28, R(6));
    NV_R(29, R(5) << 8);
    R(3) = BB_SIZE; BL(0x8009285Cu, hle___nw__FUl);
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        NV_R(31, 0);
        R(4) = VT_EA;
        gm_set_u32(R(3) + BB_VTABLE, R(4));
        R(4) = R(30) + BB_NODE;
        gm_set_u32(R(3) + BB_NODE, R(31));
        gm_set_u32(R(3) + BB_NODE_NEXT, R(31));
        gm_set_u32(R(3) + BB_NODE_OWNER, R(3));
        gm_set_u32(R(3) + BB_DEAD, R(31));
        R(3) = EA_LIST; BL(0x80092894u, hle_fn_80160FE0);
        R(3) = R(30) + BB_HEAP;
        R(4) = VT_BB;
        gm_set_u32(R(30) + BB_VTABLE, R(4));
        BL(0x800928A8u, hle___ct__16dHeapAllocator_cFv);
        gm_set_u32(R(30) + BB_RES, R(31));
        R(3) = R(30) + BB_MDLS;
        R(4) = MDL_CTOR; R(5) = MDL_DTOR; R(6) = BB_MDL_SIZE; R(7) = 4; BL(0x800928CCu, __construct_array_802DC9A0);
        R(3) = R(30) + BB_CLRS;
        R(6) = BB_CLR_SIZE; R(4) = CLR_CTOR; R(5) = CLR_DTOR; R(7) = 4; BL(0x800928ECu, __construct_array_802DC9A0);
        R(3) = R(30) + BB_PIECES;
        R(6) = PI_SIZE; R(4) = PIECE_CTOR_2; R(5) = BB_PIECE_DTOR; R(7) = 4; BL(0x8009290Cu, __construct_array_802DC9A0);
        R(3) = R(30) + BB_JOINTS;
        R(6) = VEC_SIZE; R(4) = MVEC_CTOR; R(5) = MVEC_DTOR; R(7) = 4; BL(0x8009292Cu, __construct_array_802DC9A0);
    }
    R(3) = R(26);
    R(4) = R(30); R(5) = R(27); R(6) = R(29); R(7) = (uint32_t)(int32_t)(int8_t)R(28); BL(0x80092944u, hle_fn_80092370);
    R(0) = 0u - R(3);
    R(0) = R(0) | R(3);
    R(3) = R(0) >> 31;
}

/* 0x80092970: m3d::anmMatClr_c::anmMatClr_c */
static void em_clr_ctor(GM_CTX) {
    I2_FN(0x80092970u);
    R(4) = VT_BANM;
    NV_R(31, 0);
    NV_R(30, R(3));
    gm_set_u32(R(3), R(4));
    gm_set_u32(R(3) + ANM_HEAP, R(31));
    gm_set_u32(R(3) + ANM_OBJ, R(31));
    R(3) = R(3) + ANM_ALLOC; BL(0x800929A8u, hle___ct__12mAllocator_cFv);
    gm_set_u32(R(30) + CLR_ENTRIES, R(31));
    R(3) = VT_ANM_MAT_CLR;
    gm_set_u32(R(30), R(3));
    R(3) = R(30);
}

/* 0x800929E0: (by use) a piece's constructor (empty) */
static void em_piece_ctor_2(GM_CTX) { }

/* 0x800929F0: dEffActorMng_c::createWaterSplashEff(position, kind, layer, scale) */
static void em_createWaterSplashEff(GM_CTX) {
    SAVEGPR_FN(0x800929F0u, 48);
    NV_R(25, R(3));
    NV_R(26, R(4));
    NV_R(27, R(5));
    NV_R(28, R(6));
    NV_R(29, R(7));
    R(3) = WS_SIZE; BL(0x80092A20u, hle___nw__FUl);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(0) = 0;
        R(4) = VT_EA;
        gm_set_u32(R(3) + WS_VTABLE, R(4));
        R(4) = R(31) + WS_NODE;
        gm_set_u32(R(3) + WS_NODE, R(0));
        gm_set_u32(R(3) + WS_NODE_NEXT, R(0));
        gm_set_u32(R(3) + WS_NODE_OWNER, R(3));
        gm_set_u32(R(3) + WS_DEAD, R(0));
        R(3) = EA_LIST; BL(0x80092A58u, hle_fn_80160FE0);
        NV_R(30, R(31) + WS_EFFECT);
        R(3) = VT_WS;
        gm_set_u32(R(31) + WS_VTABLE, R(3));
        R(3) = R(30); BL(0x80092A70u, hle___ct__Q23EGG6EffectFv);
        R(3) = VT_EFFECT;
        gm_set_u32(R(30) + EF_VTABLE, R(3));
    }
    LFS(0, R(29));
    R(3) = R(25);
    STFS(R(31) + WS_SCALE, 0);
    R(4) = R(31);
    R(5) = R(26);
    R(6) = R(27);
    LFS(0, R(29) + 4);
    R(7) = (uint32_t)(int32_t)(int8_t)R(28);
    STFS(R(31) + WS_SCALE_Y, 0);
    LFS(0, R(29) + 8);
    STFS(R(31) + WS_SCALE_Z, 0);
    BL(0x80092AACu, hle_fn_80092370);
    R(0) = 0u - R(3);
    R(0) = R(0) | R(3);
    R(3) = R(0) >> 31;
}

/* 0x80092AD0: (by use) a chain's links */
static void em_spawnChain(GM_CTX) {
    SAVEGPR_FN(0x80092AD0u, 48);
    NV_R(25, R(3));
    NV_R(26, R(4));
    NV_R(27, R(5));
    NV_R(28, R(6));
    R(3) = WC_SIZE; BL(0x80092AFCu, hle___nw__FUl);
    NV_R(29, R(3));
    if (CMPS(R(3), 0) != 0) {
        NV_R(30, 0);
        R(4) = VT_EA;
        gm_set_u32(R(3) + WC_VTABLE, R(4));
        R(4) = R(29) + WC_NODE;
        gm_set_u32(R(3) + WC_NODE, R(30));
        gm_set_u32(R(3) + WC_NODE_NEXT, R(30));
        gm_set_u32(R(3) + WC_NODE_OWNER, R(3));
        gm_set_u32(R(3) + WC_DEAD, R(30));
        R(3) = EA_LIST; BL(0x80092B34u, hle_fn_80160FE0);
        R(3) = R(29) + WC_HEAP;
        R(4) = VT_WC;
        gm_set_u32(R(29) + WC_VTABLE, R(4));
        BL(0x80092B48u, hle___ct__16dHeapAllocator_cFv);
        gm_set_u32(R(29) + WC_RES, R(30));
        R(3) = R(29) + WC_MDLS;
        R(4) = SMDL_CTOR; R(5) = SMDL_DTOR; R(6) = 12; R(7) = 6; BL(0x80092B6Cu, __construct_array_802DC9A0);
        NV_R(30, HA(MVEC_CTOR));
        NV_R(31, HA(MVEC_DTOR));
        R(3) = R(29) + WC_POS_0X;
        R(6) = VEC_SIZE; R(4) = MVEC_CTOR; R(5) = MVEC_DTOR; R(7) = 6; BL(0x80092B8Cu, __construct_array_802DC9A0);
        R(3) = R(29) + WC_SPD_0X;
        R(4) = MVEC_CTOR; R(5) = MVEC_DTOR; R(6) = VEC_SIZE; R(7) = 6; BL(0x80092BA4u, __construct_array_802DC9A0);
    }
    R(3) = R(25);
    R(4) = R(29); R(5) = R(26); R(6) = R(27); R(7) = (uint32_t)(int32_t)(int8_t)R(28); BL(0x80092BBCu, hle_fn_80092370);
    R(0) = 0u - R(3);
    R(0) = R(0) | R(3);
    R(3) = R(0) >> 31;
}

/* ================================================================== dEffectBreakMgr_c / dEffActorMng_c, the effect actors' manager */
/* 0x80092BE0: (by use) the unit's static init: the list */
static void em_sinit(GM_CTX) {
    R(3) = EA_LIST;
    R(0) = 0;
    gm_set_u32(EA_LIST, R(0));
    gm_set_u32(R(3) + 4, R(0));
}

/* ================================================================== BGGMEffectRenderer and the group renderer (by use): the effects as scene leaves */
/* 0x80092C00: (by use) its leaf, with a priority each (or the usual 6 and 7) */
static void rn_create(GM_CTX) {
    I2_FN(0x80092C00u);
    NV_R(31, R(6));
    NV_R(30, R(5));
    R(5) = 0;
    NV_R(29, R(3));
    BL(0x80092C2Cu, hle_fn_80007510);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = R(29); R(4) = R(30); R(5) = R(31); BL(0x80092C4Cu, hle_fn_8016A2A0);
    if (CMPS(R(30), 0) < 0) {
        R(3) = R(29); R(4) = 6; R(5) = 1; BL(0x80092C64u, hle_fn_8016A0F0);
    }
    if (CMPS(R(31), 0) < 0) {
        R(3) = R(29); R(4) = 7; R(5) = 1; BL(0x80092C7Cu, hle_fn_8016A0F0);
    }
    R(3) = 1;
}

/* 0x80092CA0: (by use) (empty) */
static void rn_all_drawOpa(GM_CTX) { }

/* 0x80092CB0: (by use) the groups 1, 0, 4, 5 (not in the mode INFO_P + 2812) */
static void rn_all_drawXlu(GM_CTX) {
    I2_FN(0x80092CB0u);
    const gptr sp = gm_frame_sp;
    R(3) = sp + 8; BL(0x80092CC8u, hle_fn_80014330);
    R(3) = sp + 8; R(4) = 511; BL(0x80092CD4u, hle_fn_80014380);
    BL(0x80092CD8u, hle_DisableIndirectTexturing__3m3dFv);
    R(3) = 2047; BL(0x80092CE0u, hle_Invalidate__Q34nw4r3g3d8G3DStateFUl);
    R(3) = gm_u32(INFO_P);
    R(0) = gm_u8(R(3) + IF_MODE_2812);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0; R(4) = 1; BL(0x80092CFCu, hle_RenderEffects__Fii);
        R(3) = 0; R(4) = 0; BL(0x80092D08u, hle_RenderEffects__Fii);
        R(3) = 0; R(4) = 4; BL(0x80092D14u, hle_RenderEffects__Fii);
        R(3) = 0; R(4) = 5; BL(0x80092D20u, hle_RenderEffects__Fii);
    }
    NV_R(31, sp + 8);
    R(3) = R(31); BL(0x80092D2Cu, hle_fn_80014480);
    R(3) = R(31); R(4) = 0; BL(0x80092D38u, hle_fn_80014340);
}

/* 0x80092D50: BGGMEffectRenderer (by use): create it for a group */
static void rn_group_create(GM_CTX) {
    I2_FN(0x80092D50u);
    NV_R(31, R(7));
    R(7) = (uint32_t)-1;
    NV_R(30, R(3));
    BL(0x80092D74u, hle_fn_80092C00);
    gm_set_u32(R(30) + RN_GROUP, R(31));
    R(3) = 1;
}

/* 0x80092DA0: BGGMEffectRenderer (slot 24) */
static void rn_group_drawXlu(GM_CTX) {
    R(4) = gm_u32(R(3) + RN_GROUP); hle_fn_80092DC0(ctx, base);
}

/* 0x80092DB0: BGGMEffectRenderer (slot 28) */
static void rn_group_drawOpa(GM_CTX) {
    R(4) = gm_u32(R(3) + RN_GROUP); hle_fn_80092DC0(ctx, base);
}

/* 0x80092DC0: (by use) the GX state, a group's effects, the GX state back */
static void rn_drawGroup(GM_CTX) {
    I2_FN(0x80092DC0u);
    const gptr sp = gm_frame_sp;
    R(3) = sp + 8;
    NV_R(31, R(4));
    BL(0x80092DDCu, hle_fn_80014330);
    R(3) = sp + 8; R(4) = 511; BL(0x80092DE8u, hle_fn_80014380);
    BL(0x80092DECu, hle_DisableIndirectTexturing__3m3dFv);
    R(3) = 2047; BL(0x80092DF4u, hle_Invalidate__Q34nw4r3g3d8G3DStateFUl);
    R(4) = R(31); R(3) = 0; BL(0x80092E00u, hle_RenderEffects__Fii);
    NV_R(31, sp + 8);
    R(3) = R(31); BL(0x80092E0Cu, hle_fn_80014480);
    R(3) = R(31); R(4) = 0; BL(0x80092E18u, hle_fn_80014340);
}

/* 0x80092E30: BGGMEffectRenderer::~BGGMEffectRenderer (deleting) */
static void rn_group_dtor(GM_CTX) {
    I2_FN(0x80092E30u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0; BL(0x80092E68u, hle___dt__Q23m3d9scnLeaf_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30); BL(0x80092E78u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x80092EA0: (by use) (deleting) */
static void rn_all_dtor(GM_CTX) {
    I2_FN(0x80092EA0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0; BL(0x80092ED8u, hle___dt__Q23m3d9scnLeaf_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30); BL(0x80092EE8u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* ================================================================== EffectManager_c: the effect system, its resources, the groups' matrices, the shared effects */
/* 0x80092F10: (by use) EffectManager_c's creator (slot 12): an emitter's group by its draw flags */
static void fx_creator_group(GM_CTX) {
    I2_FN(0x80092F10u);
    NV_R(31, R(4));
    BL(0x80092F28u, hle_fn_802D89E0);
    R(4) = gm_u32(INFO_P);
    R(0) = gm_u8(R(4) + IF_MODE_2812);
    if (CMPS(R(0), 0) != 0) {
        R(4) = gm_u32(FX_PLAYER);
        if (CMPS(R(4), -1) == 0) {
            R(3) = 7;
        } else {
            const int c1 = CMPS(R(3), 1);
            R(3) = R(4) + 7;
            if (c1 == 0) {
                R(3) = R(4) + 11;
            }
        }
    } else {
        R(0) = R(31) & 0x4000u;
        if (CMPS(R(0), 0) != 0) {
            R(3) = 6;
        } else {
            R(0) = R(31) & 0x800u;
            if (CMPS(R(0), 0) != 0) {
                R(3) = 5;
            } else {
                R(0) = R(31) & 0x1000u;
                if (CMPS(R(0), 0) != 0) {
                    R(3) = 4;
                } else {
                    R(4) = gm_u32(FX_PLAYER);
                    if (CMPS(R(4), -1) != 0) {
                        if (CMPS(R(3), 0) == 0) {
                            R(3) = R(4) + 7;
                        } else if (CMPS(R(3), 1) == 0) {
                            R(3) = R(4) + 11;
                        }
                    }
                }
            }
        }
    }
}

/* ask for effect file n of a list (the list copied to the stack first) */
static void fx_request(GM_CTX, gptr sp, uint32_t ra, gptr names, gptr loaders) {
    static const uint8_t regs[FX_FILES] = { 24, 25, 26, 27, 28, 29, 30, 31, 12, 11, 10, 9, 8, 4 };
    const uint32_t n = R(3);
    NV_R(23, names); R(6) = R(5); R(5) = R(4);
    eb_copy_words(GM_PASS, sp + 8, names, regs, FX_FILES);
    R(0) = n << 2; R(7) = sp + 8;
    R(3) = loaders + n * FX_LOADER_SIZE; R(4) = gm_u32(R(7) + R(0)); BL(ra, hle_request__Q24dDvd8loader_cFPCcUcPQ23EGG4Heap);
}
/* 0x80092FD0: (by use) ask for effect file n (EFFECT_BREFFS) */
static void fx_loadBreff(GM_CTX) {
    SAVEGPR_FN(0x80092FD0u, 112);
    fx_request(GM_PASS, gm_frame_sp, 0x80093080u, EFFECT_BREFFS, FX_BREFF_LOADERS);
}

/* 0x800930A0: (by use) ... and its textures (EFFECT_BREFTS) */
static void fx_loadBreft(GM_CTX) {
    SAVEGPR_FN(0x800930A0u, 112);
    fx_request(GM_PASS, gm_frame_sp, 0x80093150u, EFFECT_BREFTS, FX_BREFT_LOADERS);
}

/* 0x80093170: FreeBreff(n) */
static void fx_FreeBreff(GM_CTX) {
    I2_FN(0x80093170u);
    R(0) = (uint32_t)((int32_t)R(3) * FX_LOADER_SIZE);
    R(3) = FX_BREFF_LOADERS; R(3) = R(3) + R(0); BL(0x80093190u, hle_unload__12dDvdLoader_cFv);
    R(0) = 0u - R(3);
    R(0) = R(0) | R(3);
    R(3) = R(0) >> 31;
}

/* 0x800931B0: FreeBreft(n) */
static void fx_FreeBreft(GM_CTX) {
    I2_FN(0x800931B0u);
    R(0) = (uint32_t)((int32_t)R(3) * FX_LOADER_SIZE);
    R(3) = FX_BREFT_LOADERS; R(3) = R(3) + R(0); BL(0x800931D0u, hle_unload__12dDvdLoader_cFv);
    R(0) = 0u - R(3);
    R(0) = R(0) | R(3);
    R(3) = R(0) >> 31;
}

/* 0x800931F0: EffectManager_c::create(heap, heap): the managers, the file slots, the shared coin, ice and hit effects, the screen copy */
static void fx_create(GM_CTX) {
    SAVEGPR_FN(0x800931F0u, 64);
    const gptr sp = gm_frame_sp;
    NV_R(26, R(4));
    NV_R(25, R(3));
    NV_R(30, FX_STRINGS);
    NV_R(31, FX_BSS);
    R(4) = 150; R(5) = 250; R(6) = 300; R(7) = 1500; R(8) = 1; R(9) = 15; BL(0x80093238u, hle_fn_80093320);
    NV_R(28, R(3));
    if (CMPS(R(3), 0) == 0) return;
    NV_R(29, FX_RESOURCES);
    NV_R(27, 0);
    for (;;) {
        R(4) = R(25); R(3) = 32; R(5) = 4; BL(0x80093260u, hle___nw__FUlPQ23EGG4Heapi);
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0; R(5) = 0; BL(0x80093274u, hle_fn_802DA310);
        }
        NV_R(27, R(27) + 1);
        gm_set_u32(R(29), R(3));
        NV_R(29, R(29) + 4);
        if (CMPS(R(27), 14) >= 0) break;
        GM_LOOP();
    }
    R(3) = FX_COIN; R(4) = R(30) + FXS_COIN; BL(0x80093294u, hle_fn_8016DA50);
    R(3) = FX_BLUE_COIN; R(4) = R(30) + FXS_BLUE_COIN; BL(0x800932A0u, hle_fn_8016DA50);
    R(3) = FX_ICE_MISS; R(4) = R(30) + FXS_ICE_MISS; BL(0x800932ACu, hle_fn_8016DA50);
    R(3) = FX_VS_HIT; R(4) = R(30) + FXS_VS_HIT; BL(0x800932B8u, hle_fn_8016DA50);
    BL(0x800932BCu, hle_fn_800E28A0);
    gm_set_u32(sp + 12, R(4));
    R(4) = R(26);
    R(5) = gm_u32(MVIDEO_M_VIDEO);
    R(7) = 4;
    LFS(0, sp + 12);
    R(8) = 0;
    R(5) = gm_u32(R(5));
    R(9) = 1;
    FCTIWZ(0, 0);
    gm_set_u32(sp + 8, R(3));
    R(5) = gm_u16(R(5) + RM_FB_WIDTH);
    R(3) = FX_COPY_TEX;
    st64(base, sp + 16, FU(0));
    R(6) = gm_u32(sp + 20); R(6) = R(6) & 0xFFFFu; BL(0x800932FCu, hle_fn_80169290);
    R(0) = 0;
    gm_set_u8(FX_FIRST_CALC, (uint8_t)R(0));
    R(3) = R(28);
}

/* 0x80093320: (by use) the nw4r effect system and its emitter creators */
static void fx_createMng(GM_CTX) {
    SAVEGPR_FN(0x80093320u, 32);
    NV_R(27, R(3));
    NV_R(28, R(8));
    BL(0x80093340u, hle_fn_8016C400);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    NV_R(29, 0);
    NV_R(31, VT_FX_CREATOR);
    for (;;) {
        if (CMPS(R(29), R(28)) >= 0) {
            R(3) = 1;
            break;
        }
        GM_LOOP();
        R(4) = R(27); R(3) = 24; R(5) = 4; BL(0x80093370u, hle___nw__FUlPQ23EGG4Heapi);
        NV_R(30, R(3));
        if (CMPS(R(3), 0) != 0) {
            R(4) = R(29); BL(0x80093384u, hle_fn_802D88D0);
            gm_set_u32(R(30), R(31));
        }
        R(3) = gm_u32(EGG_EFFECT_MANAGER_S_EFFECT_MANAGER);
        R(4) = R(30); R(5) = R(29); BL(0x80093398u, hle_fn_802D94D0);
        NV_R(29, R(29) + 1);
    }
}

/* 0x800933C0: EffectManager_c::setResource(breff, breft): the common files, the indirect texture's size */
static void fx_setResource(GM_CTX) {
    I2_FN(0x800933C0u);
    const gptr sp = gm_frame_sp;
    BL(0x800933D0u, hle_fn_8016C5A0);
    R(6) = 4;
    R(3) = 608;
    R(0) = 456;
    gm_set_u16(sp + 10, (uint16_t)R(3));
    R(7) = gm_u32(MVIDEO_M_VIDEO);
    gm_set_u16(sp + 12, (uint16_t)R(0));
    R(4) = FX_COPY_TEX;
    R(3) = gm_u32(EGG_EFFECT_MANAGER_S_EFFECT_MANAGER);
    R(5) = sp + 8;
    gm_set_u8(sp + 8, (uint8_t)R(6));
    R(4) = gm_u32(R(4) + CTEX_TEX);
    R(6) = gm_u32(R(7));
    R(0) = gm_u16(R(6) + RM_FB_WIDTH);
    R(0) = (R(0) >> 1) & 0xFFFFu;
    gm_set_u16(sp + 10, (uint16_t)R(0));
    R(6) = gm_u32(R(7));
    R(0) = gm_u16(R(6) + RM_EFB_HEIGHT);
    R(0) = (R(0) >> 1) & 0xFFFFu;
    gm_set_u16(sp + 12, (uint16_t)R(0));
    BL(0x80093424u, hle_fn_802D9670);
}

/* 0x80093440: (by use) ... of the file slot n */
static void fx_setExtraResource(GM_CTX) {
    I2_FN(0x80093440u);
    const gptr sp = gm_frame_sp;
    R(0) = R(3) << 2;
    R(6) = FX_RESOURCES; R(3) = gm_u32(R(6) + R(0)); VCALL(0x8009346Cu, R(3), 0, 12);
    R(6) = 4;
    R(3) = 608;
    R(0) = 456;
    gm_set_u16(sp + 10, (uint16_t)R(3));
    R(7) = gm_u32(MVIDEO_M_VIDEO);
    gm_set_u16(sp + 12, (uint16_t)R(0));
    R(4) = FX_COPY_TEX;
    R(3) = gm_u32(EGG_EFFECT_MANAGER_S_EFFECT_MANAGER);
    R(5) = sp + 8;
    gm_set_u8(sp + 8, (uint8_t)R(6));
    R(4) = gm_u32(R(4) + CTEX_TEX);
    R(6) = gm_u32(R(7));
    R(0) = gm_u16(R(6) + RM_FB_WIDTH);
    R(0) = (R(0) >> 1) & 0xFFFFu;
    gm_set_u16(sp + 10, (uint16_t)R(0));
    R(6) = gm_u32(R(7));
    R(0) = gm_u16(R(6) + RM_EFB_HEIGHT);
    R(0) = (R(0) >> 1) & 0xFFFFu;
    gm_set_u16(sp + 12, (uint16_t)R(0));
    BL(0x800934C0u, hle_fn_802D9670);
}

/* 0x800934D0: FreeEffects(n) */
static void fx_FreeEffects(GM_CTX) {
    R(0) = R(3) << 2;
    R(5) = FX_RESOURCES;
    R(4) = 0;
    R(3) = gm_u32(R(5) + R(0));
    R(0) = gm_u32(R(3) + FR_BREFF);
    if (CMPS(R(0), 0) != 0 && (R(0) = gm_u32(R(3) + FR_BREFT), CMPS(R(0), 0) != 0)) {
        R(4) = 1;
    }
    if (CMPS(R(4), 0) != 0) {
        VTAIL(R(3), 0, 16);
    }
}

/* 0x80093520: CleanUpEffectThings() */
static void fx_CleanUp(GM_CTX) {
    hle_fn_8016C4A0(ctx, base);
}

/* one effect group's calc: the camera's matrix (cam + 0, its position + 32) with this group's projection
   data, then mEf's calc of the group from the eye (eye), the near and the far (sp + 28, sp + 24) */
static void fx_calc_group(GM_CTX, gptr sp, uint32_t ra_mtx, uint32_t ra_calc, gptr cam, gptr eye, gptr pos, gptr mtx, uint32_t group) {
    LFS(1, eye + 8);
    R(3) = mtx;
    LFS(2, eye + 4); LFS(0, eye);
    STFS(pos, 0); LFS(0, cam + 32); STFS(pos + 4, 2); STFS(pos + 8, 1);
    STFS(sp + 8, 0); COPYF(0, sp + 12, cam + 36, 3);
    for (int k = 1; k <= 8; k++) LFS(k, cam + 4 * (k - 1));
    BL(ra_mtx, hle_fn_802BE580);
    LFS(1, sp + 28); LFS(2, sp + 24);
    R(3) = pos; R(4) = mtx; R(5) = group; BL(ra_calc, hle_fn_8016C830);
}
/* the current camera: its matrix and the eye, the projection (sp + 24 .. + 44) */
static void fx_camera(GM_CTX, gptr sp, const uint32_t *ra, gptr cam, gptr eye) {
    BL(ra[0], hle_fn_80164B30);
    gm_set_u32(sp + 48, R(3));
    R(3) = sp + 48; R(4) = eye; BL(ra[1], hle_fn_80253990);
    R(3) = sp + 48; R(4) = cam; BL(ra[2], hle_GetCameraMtx__Q34nw4r3g3d6CameraCFPQ34nw4r4math5MTX34);
    R(3) = sp + 48; R(4) = sp + 44; R(5) = sp + 40; R(6) = sp + 36; R(7) = sp + 32; R(8) = sp + 28; R(9) = sp + 24; BL(ra[3], hle_fn_80253E60);
}
#define FX_GROUP(ra1, ra2, pos, mtx, n)  fx_calc_group(GM_PASS, sp, (ra1), (ra2), cam, eye, sp + (pos), sp + (mtx), (n))
#define FX_TIME_STOPPED()   (R(0) = gm_u8(TIMESTOPFLAG), R(0) = R(0) & 0x1u, CMPS(R(0), 0) != 0)
#define FX_MAP_STOPPED()    (R(3) = gm_u32(INFO_P), R(0) = gm_u8(R(3) + INFO_MAP_STOP), CMPS(R(0), 0) != 0)
/* 0x80093530: EffectManager_c::calcGroup: every group from the course camera (some stand still in a pause) */
static void fx_calcGroup(GM_CTX) {
    I2_FN(0x80093530u);
    const gptr sp = gm_frame_sp, eye = sp + 160, cam = sp + 608;
    static const uint32_t ra[4] = { 0x80093554u, 0x80093564u, 0x80093570u, 0x80093590u };
    R(3) = (uint32_t)-1; BL(0x80093548u, hle_isGameStop__8dGameComFUl);
    if (CMPS(R(3), 0) != 0) return;
    fx_camera(GM_PASS, sp, ra, cam, eye);
    BL(0x80093594u, hle_fn_8016C7F0);
    FX_GROUP(0x800935F4u, 0x8009360Cu, 148, 560, 3);
    FX_GROUP(0x8009366Cu, 0x80093684u, 136, 512, 2);
    FX_GROUP(0x800936E4u, 0x800936FCu, 124, 464, 6);
    if (!FX_TIME_STOPPED()) FX_GROUP(0x80093768u, 0x80093780u, 112, 416, 1);
    for (NV_R(31, 0);;) {                                       /* a player's effects stand still with the player */
        R(3) = R(31); BL(0x8009378Cu, hle_fn_80061080);
        if (CMPS(R(3), 0) == 0) FX_GROUP(0x800937F4u, 0x8009380Cu, 100, 368, R(31) + 11);
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), PLAYERS) >= 0) break;
        GM_LOOP();
    }
    if (!FX_TIME_STOPPED()) FX_GROUP(0x80093884u, 0x8009389Cu, 88, 320, 0);
    for (NV_R(31, 0);;) {
        R(3) = R(31); BL(0x800938A8u, hle_fn_80061080);
        if (CMPS(R(3), 0) == 0) FX_GROUP(0x80093910u, 0x80093928u, 76, 272, R(31) + 7);
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), PLAYERS) >= 0) break;
        GM_LOOP();
    }
    if (!FX_TIME_STOPPED()) FX_GROUP(0x800939A0u, 0x800939B8u, 64, 224, 5);
    FX_GROUP(0x80093A18u, 0x80093A30u, 52, 176, 4);
    BL(0x80093A34u, hle_fn_8016C820);
    R(0) = 1;
    gm_set_u8(FX_FIRST_CALC, (uint8_t)R(0));
}

/* 0x80093A50: EffectManager_c::calcGroupForWm: ... from the world map's */
static void fx_calcGroupForWm(GM_CTX) {
    I2_FN(0x80093A50u);
    const gptr sp = gm_frame_sp, eye = sp + 136, cam = sp + 488;
    static const uint32_t ra[4] = { 0x80093A64u, 0x80093A74u, 0x80093A80u, 0x80093AA0u };
    fx_camera(GM_PASS, sp, ra, cam, eye);
    BL(0x80093AA4u, hle_fn_8016C7F0);
    FX_GROUP(0x80093B04u, 0x80093B1Cu, 124, 440, 3);
    FX_GROUP(0x80093B7Cu, 0x80093B94u, 112, 392, 2);
    if (!FX_MAP_STOPPED()) FX_GROUP(0x80093C04u, 0x80093C1Cu, 100, 344, 1);
    for (NV_R(31, 0);;) {
        FX_GROUP(0x80093C80u, 0x80093C98u, 88, 296, R(31) + 11);
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), PLAYERS) >= 0) break;
        GM_LOOP();
    }
    if (!FX_MAP_STOPPED()) FX_GROUP(0x80093D14u, 0x80093D2Cu, 76, 248, 0);
    for (NV_R(31, 0);;) {
        FX_GROUP(0x80093D90u, 0x80093DA8u, 64, 200, R(31) + 7);
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), PLAYERS) >= 0) break;
        GM_LOOP();
    }
    FX_GROUP(0x80093E14u, 0x80093E2Cu, 52, 152, 4);
    BL(0x80093E30u, hle_fn_8016C820);
    R(0) = 1;
    gm_set_u8(FX_FIRST_CALC, (uint8_t)R(0));
}

/* 0x80093E50: (by use) the effects of group n through a given camera */
static void fx_drawGroup(GM_CTX) {
    I2_FN(0x80093E50u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x80093E78u, hle_fn_80286630);
    R(4) = R(31); BL(0x80093E80u, hle_fn_80286B50);
    if (CMPS(R(3), 0) == 0) return;
    R(0) = gm_u8(FX_FIRST_CALC);
    if (CMPS(R(0), 0) == 0) return;
    R(0) = R(31) - 11;
    if (CMPU(R(0), 3) <= 0 || CMPS(R(31), 1) == 0) {
        BL(0x80093EACu, hle_CalculateSomethingElseAboutRatio__Fv);
        FCTIWZ(0, 1);
        R(3) = FX_COPY_TEX;
        R(4) = 0;
        st64(base, sp + 8, FU(0));
        R(6) = 0;
        R(0) = gm_u32(sp + 12);
        R(5) = R(0) & 0xFFFFu; BL(0x80093ED0u, hle_fn_801693F0);
        BL(0x80093ED4u, GXPixModeSync_801C4F70);
        BL(0x80093ED8u, GXInvalidateTexAll_801C76C0);
        R(4) = R(29); R(3) = FX_COPY_VTX; BL(0x80093EE4u, hle_fn_80094660);
    }
    R(3) = R(29); R(4) = R(30); R(5) = R(31); BL(0x80093EF4u, hle_fn_8016C850);
}

/* how a group is drawn (its jump table): with the course camera, with the camera and the screen copied
   first (the players' and the group 1: they bend it), or in 2D */
enum { FXD_CAMERA = 0x80093FFCu, FXD_CAMERA_COPY = 0x80094078u, FXD_2D = 0x80094124u };
#define FX_GROUPS           15
#define FX_GROUP_2D_COPY    3                   /* the 2D group that copies the screen too */
#define SCR_ORTHO           0                   /* EGG::Screen: s32 the projection type */
#define SCR_CANVAS          4
#define SCR_SIZE_X          8
#define SCR_SIZE_Y          12
#define SCR_NEAR            24
#define SCR_FAR             28
#define SCR_FLAGS           52                  /* u16 (1: to be calculated) */
#define SCR_DIRTY           1
/* the copied screen into the texture: the alpha from the aspect ratio's width */
static void fx_copy_screen(GM_CTX, gptr tmp, uint32_t ra_ratio, uint32_t ra_copy, uint32_t ra_sync, uint32_t ra_inval) {
    BL(ra_ratio, hle_CalculateSomethingElseAboutRatio__Fv);
    FCTIWZ(0, 1);
    R(3) = FX_COPY_TEX; R(4) = 0; R(6) = 0;
    st64(base, tmp, FU(0));
    R(0) = gm_u32(tmp + 4); R(5) = R(0) & 0xFFFFu; BL(ra_copy, hle_fn_801693F0);
    BL(ra_sync, GXPixModeSync_801C4F70);
    BL(ra_inval, GXInvalidateTexAll_801C76C0);
}
/* the drawing state's defaults (nw4r::ef::DrawInfo by use, at info: two matrices before it) */
static void fx_draw_info(GM_CTX, gptr info) {
    LFS(1, FX_F_0); LFS(0, FX_F_1);
    R(4) = 0; R(0) = 255; R(3) = 1;
    gm_set_u8(info, (uint8_t)R(4)); gm_set_u32(info + 4, R(4)); gm_set_u32(info + 8, R(4)); gm_set_u8(info + 12, (uint8_t)R(3)); gm_set_u32(info + 16, R(4));
    STFS(info + 20, 1); STFS(info + 24, 0); STFS(info + 28, 1); STFS(info + 32, 0); FILLF(info + 40, 1, 4);
    for (uint32_t k = 0; k < 4; k++) gm_set_u8(info + 56 + k, (uint8_t)R(0));
    for (uint32_t k = 0; k < 3; k++) gm_set_u8(info + 60 + k, (uint8_t)R(4));
    gm_set_u8(info + 63, (uint8_t)R(0));
}
static void fx_render_2d(GM_CTX, gptr sp) {
    static const uint8_t regs[CTX_MTX_WORDS] = { 29, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 0 };
    const gptr mtx = sp + 136, screen = sp + 184, ortho = sp + 88, proj = sp + 24;
    R(3) = mtx; BL(0x8009412Cu, PSMTXIdentity_801C04D0);
    LFS(1, FX_F_0);
    STFS(sp + 12, 1); STFS(sp + 16, 1); STFS(sp + 20, 1);
    R(3) = mtx; R(4) = R(3); FMR(2, 1); FMR(3, 1); BL(0x80094150u, PSMTXTransApply_801C0C10);
    eb_copy_words(GM_PASS, sp + 320, mtx, regs, CTX_MTX_WORDS);
    BL(0x800941B4u, hle_GetAspectRatio__8dGameComFv);
    R(0) = R(3) & 0xFFu;
    LFS(31, CMPS(R(0), 0) == 0 ? FX_F_320 : FX_F_416); LFS(30, FX_F_228);                                      /* half the screen */
    LFS(5, FX_F_0_5); LFS(6, FX_F_M0_5);
    FMR(1, 30); FMR(4, 31); FMR(7, 5); FMR(8, 5); FNEG(2, 30); FNEG(3, 31);
    R(3) = ortho; BL(0x800941F8u, fn_801C10D0);
    eb_copy_words(GM_PASS, sp + 368, ortho, regs, CTX_MTX_WORDS);
    BL(0x8009425Cu, hle_GetAspectRatio__8dGameComFv);
    R(0) = R(3) & 0xFFu;
    if (CMPS(R(0), 0) == 0) {
        R(3) = proj; BL(0x8009426Cu, PSMTXIdentity_801C04D0);
        LFS(5, FX_F_1000); LFS(6, FX_F_M1000);
        FMR(1, 30); FMR(4, 31); FNEG(2, 30); FNEG(3, 31);
        R(3) = proj; BL(0x8009428Cu, C_MTXOrtho_801C1350);
        R(3) = proj; R(4) = 1; BL(0x80094298u, hle_GXSetProjection);
        return;
    }
    R(3) = screen; BL(0x800942A4u, hle___ct__Q23EGG6ScreenFv);
    R(0) = gm_u32(screen + SCR_CANVAS);
    R(3) = 0;
    gm_set_u32(screen + SCR_ORTHO, R(3));
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u16(screen + SCR_FLAGS);
        gm_set_u32(screen + SCR_CANVAS, R(3));
        R(0) = R(0) | SCR_DIRTY;
        gm_set_u16(screen + SCR_FLAGS, (uint16_t)R(0));
    }
    LFS(0, FX_F_2); LFS(3, FX_F_1000); LFS(2, FX_F_M1000);
    FS(1, F(0) * F(31)); FS(0, F(0) * F(30));
    R(3) = screen;
    R(0) = gm_u16(screen + SCR_FLAGS); R(0) = R(0) | SCR_DIRTY;
    STFS(screen + SCR_NEAR, 3); STFS(screen + SCR_FAR, 2); STFS(screen + SCR_SIZE_X, 1); gm_set_u16(screen + SCR_FLAGS, (uint16_t)R(0)); STFS(screen + SCR_SIZE_Y, 0);
    BL(0x80094300u, hle_SetProjectionGX__Q23EGG6ScreenCFv);
}
static void fx_camera_mtx(GM_CTX, gptr sp, uint32_t ra_mtx, uint32_t ra_tex, const uint8_t *regs) {
    R(3) = sp + 8; R(4) = sp + 136; BL(ra_mtx, hle_GetCameraMtx__Q34nw4r3g3d6CameraCFPQ34nw4r4math5MTX34);
    eb_copy_words(GM_PASS, sp + 320, sp + 136, regs, CTX_MTX_WORDS);
    R(4) = sp + 320; R(3) = FX_COPY_VTX; BL(ra_tex, hle_fn_80094660);
}
/* 0x80093F10: RenderEffects(scene, group): the course, the screen copy or a 2D projection */
static void fx_RenderEffects(GM_CTX) {
    static const uint8_t regs_cam[CTX_MTX_WORDS] = { 29, 28, 27, 12, 11, 10, 9, 8, 7, 6, 5, 0 }, regs_copy[CTX_MTX_WORDS] = { 27, 28, 29, 12, 11, 10, 9, 8, 7, 6, 5, 0 };
    SAVEGPR_FN(0x80093F10u, 512);
    const gptr sp = gm_frame_sp;
    NV_R(30, R(3)); NV_R(31, R(4));
    BL(0x80093F40u, hle_fn_80286630);
    R(4) = R(31); BL(0x80093F48u, hle_fn_80286B50);
    if (CMPS(R(3), 0) == 0) return;
    R(0) = gm_u8(FX_FIRST_CALC);
    if (CMPS(R(0), 0) == 0) return;
    R(3) = sp + 320; BL(0x80093F64u, PSMTXIdentity_801C04D0);
    R(3) = sp + 368; BL(0x80093F6Cu, PSMTXIdentity_801C04D0);
    fx_draw_info(GM_PASS, sp + 416);
    BL(0x80093FD8u, hle_fn_80164B30);
    CMPU(R(31), FX_GROUPS - 1);
    gm_set_u32(sp + 8, R(3));
    if (!CR_GT) {
        R(0) = R(31) << 2;
        R(3) = gm_u32(FX_GROUP_DRAWS + R(0));
        ctx->ctr = R(3);
        switch (ctx->ctr) {
        case FXD_CAMERA:
            fx_camera_mtx(GM_PASS, sp, 0x80094008u, 0x80094074u, regs_cam);
            break;
        case FXD_CAMERA_COPY:
            fx_camera_mtx(GM_PASS, sp, 0x80094084u, 0x800940F0u, regs_copy);
            fx_copy_screen(GM_PASS, sp + 480, 0x800940F4u, 0x80094118u, 0x8009411Cu, 0x80094120u);
            break;
        case FXD_2D:
            fx_render_2d(GM_PASS, sp);
            if (CMPS(R(31), FX_GROUP_2D_COPY) == 0) fx_copy_screen(GM_PASS, sp + 480, 0x8009430Cu, 0x80094330u, 0x80094334u, 0x80094338u);
            break;
        }
    }
    R(4) = R(30); R(5) = R(31); R(3) = sp + 320; BL(0x80094348u, hle_fn_8016C850);
}

/* 0x80094370: (by use): Wm_ob_coinkira at a position */
static void fx_coin(GM_CTX) {
    R(4) = HA(FX_COIN); R(5) = R(3); R(3) = FX_COIN; R(6) = 0; R(4) = 0; R(7) = 0; hle_fn_8016D8E0(ctx, base);
}

/* 0x80094390: (by use): Wm_ob_bluecoinkira at a position */
static void fx_blueCoin(GM_CTX) {
    R(4) = HA(FX_BLUE_COIN); R(5) = R(3); R(3) = FX_BLUE_COIN; R(6) = 0; R(4) = 0; R(7) = 0; hle_fn_8016D8E0(ctx, base);
}

/* 0x800943B0: EffectManager_c::SetIceBallMissshitEffect: Wm_ob_icemisshit at a position */
static void fx_SetIceBallMissshitEffect(GM_CTX) {
    R(4) = HA(FX_ICE_MISS); R(5) = R(3); R(3) = FX_ICE_MISS; R(6) = 0; R(4) = 0; R(7) = 0; hle_fn_8016D8E0(ctx, base);
}

/* 0x800943D0: EffectManager_c::SetVsHitEffect: Wm_en_vshit at a position */
static void fx_SetVsHitEffect(GM_CTX) {
    R(4) = HA(FX_VS_HIT); R(5) = R(3); R(3) = FX_VS_HIT; R(6) = 0; R(4) = 0; R(7) = 0; hle_fn_8016D8E0(ctx, base);
}

/* 0x800943F0: (by use): Wm_en_quicksand at a position */
static void fx_quicksand(GM_CTX) {
    R(7) = HA(FX_QUICKSAND);
    R(6) = R(3); R(5) = 0; R(3) = FX_QUICKSAND; R(4) = STR_QUICKSAND; R(7) = 0; R(8) = 0; hle_fn_8016D640(ctx, base);
}

/* 0x80094420: (by use): Wm_en_killersmoke, at a rate at a position */
static void fx_killerSmoke(GM_CTX) {
    I2_FN(0x80094420u);
    R(6) = R(3);
    R(4) = STR_KILLERSMOKE;
    R(5) = 0;
    R(7) = 0;
    FMR(31, 1);
    R(8) = 0;
    NV_R(31, HA(FX_KILLER_SMOKE));
    R(3) = FX_KILLER_SMOKE; BL(0x8009445Cu, hle_fn_8016D640);
    R(3) = FX_KILLER_SMOKE;
    FMR(1, 31);
    R(4) = 3; VCALL(0x80094478u, R(3), 0, 44);
}

/* 0x80094490: (by use): Wm_en_killershot at a position */
static void fx_killerShot(GM_CTX) {
    R(7) = HA(FX_KILLER_SHOT);
    R(6) = R(3); R(5) = 0; R(3) = FX_KILLER_SHOT; R(4) = STR_KILLERSHOT; R(7) = 0; R(8) = 0; hle_fn_8016D640(ctx, base);
}

/* 0x800944C0: (by use): Wm_ob_icicle at a position */
static void fx_icicle(GM_CTX) {
    R(7) = HA(FX_ICICLE);
    R(6) = R(3); R(5) = 0; R(3) = FX_ICICLE; R(4) = STR_ICICLE; R(7) = 0; R(8) = 0; hle_fn_8016D640(ctx, base);
}

/* 0x800944F0: (by use): Wm_mr_fireball_b / _a at a position */
static void fx_fireball(GM_CTX) {
    I2_FN(0x800944F0u);
    R(5) = 0;
    R(4) = STR_FIREBALL_B;
    R(7) = 0;
    R(8) = 0;
    NV_R(31, R(3));
    R(6) = R(31); R(3) = FX_FIREBALL_B; BL(0x80094528u, hle_fn_8016D640);
    R(6) = R(31); R(5) = 0; R(3) = FX_FIREBALL_A; R(4) = STR_FIREBALL_A; R(7) = 0; R(8) = 0; BL(0x8009454Cu, hle_fn_8016D640);
}

/* 0x80094560: EffectManager_c::SetIceBallEffect: Wm_mr_iceball_b / _a at a position */
static void fx_SetIceBallEffect(GM_CTX) {
    I2_FN(0x80094560u);
    R(5) = 0;
    R(4) = STR_ICEBALL_B;
    R(7) = 0;
    R(8) = 0;
    NV_R(31, R(3));
    R(6) = R(31); R(3) = FX_ICEBALL_B; BL(0x80094598u, hle_fn_8016D640);
    R(6) = R(31); R(5) = 0; R(3) = FX_ICEBALL_A; R(4) = STR_ICEBALL_A; R(7) = 0; R(8) = 0; BL(0x800945BCu, hle_fn_8016D640);
}

/* 0x800945D0: (by use): Wm_ob_fallsmoke_s at a position */
static void fx_fallSmokeS(GM_CTX) {
    R(7) = HA(FX_FALL_SMOKE_S);
    R(6) = R(3); R(5) = 0; R(3) = FX_FALL_SMOKE_S; R(4) = STR_FALLSMOKE_S; R(7) = 0; R(8) = 0; hle_fn_8016D640(ctx, base);
}

/* 0x80094600: (by use): Wm_ob_fallsmoke at a position */
static void fx_fallSmoke(GM_CTX) {
    R(7) = HA(FX_FALL_SMOKE);
    R(6) = R(3); R(5) = 0; R(3) = FX_FALL_SMOKE; R(4) = STR_FALLSMOKE; R(7) = 0; R(8) = 0; hle_fn_8016D640(ctx, base);
}

/* 0x80094630: (by use): Wm_ob_fallsmoke_big at a position */
static void fx_fallSmokeBig(GM_CTX) {
    R(7) = HA(FX_FALL_SMOKE_BIG);
    R(6) = R(3); R(5) = 0; R(3) = FX_FALL_SMOKE_BIG; R(4) = STR_FALLSMOKE_BIG; R(7) = 0; R(8) = 0; hle_fn_8016D640(ctx, base);
}

/* a matrix copied two words at a time */
static void fx_copy_mtx(GM_CTX, gptr dst, gptr src) {
    for (uint32_t k = 0; k < 4 * CTX_MTX_WORDS; k += 8) { R(3) = gm_u32(src + k); R(0) = gm_u32(src + k + 4); gm_set_u32(dst + k + 4, R(0)); gm_set_u32(dst + k, R(3)); }
}
/* 0x80094660: (by use) the texture matrix of the copied screen */
static void fx_screenTexMtx(GM_CTX) {
    I2_FN(0x80094660u);
    const gptr sp = gm_frame_sp;
    R(0) = BIAS_HI;
    NV_R(31, R(4));
    NV_R(30, gm_u32(DBGPARAMETER_C_MS_INSTANCE_P));
    gm_set_u32(sp + 120, R(0));
    gm_set_u32(sp + 128, R(0));
    if (CMPS(R(30), 0) == 0) {
        R(4) = gm_u32(MVIDEO_M_VIDEO);
        R(3) = sp + 24;
        LFS(5, FX_F_0_5);
        R(4) = gm_u32(R(4));
        FU(9) = ld64(base, D_UINT_BIAS);
        FMR(7, 5);
        R(0) = gm_u16(R(4) + RM_EFB_HEIGHT);
        FMR(8, 5);
        gm_set_u32(sp + 124, R(0));
        R(4) = gm_u16(R(4) + RM_FB_WIDTH);
        FU(0) = ld64(base, sp + 120);
        gm_set_u32(sp + 132, R(0));
        FS(1, F(0) - F(9));
        LFS(6, FX_F_M0_5);
        FU(0) = ld64(base, sp + 128);
        gm_set_u32(sp + 124, R(4));
        FS(3, F(0) - F(9));
        FU(0) = ld64(base, sp + 120);
        FS(1, F(5) * F(1));
        gm_set_u32(sp + 132, R(4));
        FS(2, F(0) - F(9));
        FU(0) = ld64(base, sp + 128);
        FS(4, F(5) * F(3));
        FS(3, F(5) * F(2));
        FS(0, F(0) - F(9));
        FNEG(2, 4);
        FNEG(3, 3);
        FS(4, F(5) * F(0));
        BL(0x80094858u, fn_801C10D0);
        fx_copy_mtx(GM_PASS, R(31) + 48, sp + 24);
    } else {
        LFS(30, FX_F_0_5);
        LFS(31, FX_F_M0_5);
        FMR(29, 30);
        BL(0x800946B8u, hle_GetAspectRatio__8dGameComFv);
        R(0) = R(3) & 0xFFu;
        if (CMPS(R(0), 0) != 0) {
            R(3) = sp + 20; R(4) = sp + 16; R(5) = sp + 12; R(6) = sp + 8; BL(0x80094700u, hle_fn_802D1280);
            R(3) = gm_u32(SCREEN_P);
            LFS(10, FX_F_0_5);
            LFS(2, R(3) + SZ_SIZE_Y);
            LFS(11, R(3) + SZ_SIZE_X);
            FNEG(1, 2);
            LFS(9, sp + 8);
            FNEG(0, 11);
            LFS(7, sp + 16);
            FS(8, F(10) * F(2));
            LFS(6, R(3) + SZ_SCALE_Y);
            FS(4, F(10) * F(1));
            LFS(5, sp + 12);
            FS(3, F(10) * F(0));
            LFS(2, sp + 20);
            FS(0, F(10) * F(11));
            LFS(1, R(3) + SZ_SCALE_X);
            FS(7, F(7) * F(6));
            FS(6, F(4) + F(9));
            FS(4, F(2) * F(1));
            FS(8, F(8) + F(9));
            FS(3, F(3) + F(5));
            FS(0, F(0) + F(5));
            FS(1, F(8) * F(7));
            FS(3, F(3) * F(4));
            FS(2, F(6) * F(7));
            FS(4, F(0) * F(4));
        } else {
            LFS(1, R(30) + BP_SCREEN_H);
            LFS(2, FX_F_0_5);
            LFS(3, R(30) + BP_SCREEN_W);
            LFS(0, F_0_114035085);
            FS(1, F(2) * F(1));
            FS(4, F(2) * F(3));
            FS(31, F(31) + F(0));
            FNEG(2, 1);
            FNEG(3, 4);
            FS(29, F(30) - F(0));
        }
        FMR(5, 30);
        R(3) = sp + 72;
        FMR(6, 31);
        FMR(7, 30);
        FMR(8, 29);
        BL(0x80094780u, fn_801C10D0);
        fx_copy_mtx(GM_PASS, R(31) + 48, sp + 72);
    }
}

/* 0x800948F0: (by use) (deleting) */
static void fx_creator_dtor(GM_CTX) {
    I2_FN(0x800948F0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0; BL(0x8009491Cu, hle_fn_802D8950);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30); BL(0x8009492Cu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* a shared effect: EGG::Effect's constructor, the vtable; the kind that is created again each time also
   its follow data cleared and reset (slot 152); then its destructor for the exit */
typedef struct { uint16_t ofs; uint8_t reg, again; uint32_t ra[3]; } fx_shared_t;
static void fx_shared_effect(GM_CTX, const fx_shared_t *t, int first, int first_again) {
    const gptr ef = R(30) + t->ofs;
    R(3) = ef; BL(t->ra[0], hle___ct__Q23EGG6EffectFv);
    if (!t->again) {
        if (first) { NV_R(26, HA(FX_EFFECT_DTOR)); NV_R(25, VT_FX_EFFECT); }
        gm_set_u32(ef, R(25));
        R(3) = ef; R(4) = FX_EFFECT_DTOR; R(5) = ef - t->reg; BL(t->ra[2], __register_global_object_802DC780);
        return;
    }
    NV_R(28, ef); R(3) = ef;
    if (first_again) { NV_R(31, 0); NV_R(27, VT_FX_EFFECT_2); }
    gm_set_u32(ef, R(27));
    gm_set_u32(ef + EF_LV_276, R(31)); gm_set_u32(ef + EF_LV_280, R(31)); gm_set_u8(ef + EF_LV_ON, (uint8_t)R(31)); gm_set_u8(ef + EF_LV_USED, (uint8_t)R(31));
    gm_set_u32(ef + EF_LV_288, R(31)); gm_set_u32(ef + EF_LV_292, R(31));
    VCALL(t->ra[1], R(28), 0, VT_EF_RESET);
    if (first_again) NV_R(29, HA(LEVEL_EFFECT_DTOR_2));
    R(3) = R(28); R(4) = LEVEL_EFFECT_DTOR_2; R(5) = ef - t->reg; BL(t->ra[2], __register_global_object_802DC780);
}
/* 0x80094950: EffectManager_c's static init: the shared effects, the file loaders, the copy texture */
static void fx_sinit(GM_CTX) {
    static const fx_shared_t effects[] = {       /* where, its registration before it, created again each time, the return addresses */
        { 12, 12, 0, { 0x80094974u, 0, 0x80094994u } },   /* coin */
        { 300, 12, 0, { 0x8009499Cu, 0, 0x800949B0u } },   /* blue coin */
        { 588, 12, 0, { 0x800949B8u, 0, 0x800949CCu } },   /* ice miss */
        { 880, 16, 1, { 0x800949D4u, 0x80094A14u, 0x80094A28u } },   /* quicksand */
        { 1208, 16, 1, { 0x80094A30u, 0x80094A64u, 0x80094A74u } },   /* killer smoke */
        { 1536, 16, 1, { 0x80094A7Cu, 0x80094AB0u, 0x80094AC0u } },   /* killer shot */
        { 1864, 16, 1, { 0x80094AC8u, 0x80094AFCu, 0x80094B0Cu } },   /* icicle */
        { 2188, 12, 0, { 0x80094B14u, 0, 0x80094B28u } },   /* players' hit */
        { 2480, 16, 1, { 0x80094B30u, 0x80094B64u, 0x80094B74u } },   /* fall smoke s */
        { 2808, 16, 1, { 0x80094B7Cu, 0x80094BB0u, 0x80094BC0u } },   /* fall smoke */
        { 3136, 16, 1, { 0x80094BC8u, 0x80094BFCu, 0x80094C0Cu } },   /* fall smoke big */
        { 3464, 16, 1, { 0x80094C14u, 0x80094C48u, 0x80094C58u } },   /* fireball b */
        { 3792, 16, 1, { 0x80094C60u, 0x80094C94u, 0x80094CA4u } },   /* fireball a */
        { 4120, 16, 1, { 0x80094CACu, 0x80094CE0u, 0x80094CF0u } },   /* iceball b */
        { 4448, 16, 1, { 0x80094CF8u, 0x80094D2Cu, 0x80094D3Cu } },   /* iceball a */
    };
    SAVEGPR_FN(0x80094950u, 48);
    NV_R(30, FX_BSS);
    for (int k = 0; k < (int)(sizeof effects / sizeof *effects); k++) fx_shared_effect(GM_PASS, &effects[k], k == 0, k == 3);
    NV_R(28, HA(DDVD_LOADER_C_CT)); NV_R(29, HA(DDVD_LOADER_C_DT));
    R(3) = FX_BREFF_LOADERS; R(6) = FX_LOADER_SIZE; R(4) = DDVD_LOADER_C_CT; R(5) = DDVD_LOADER_C_DT; R(7) = FX_FILES; BL(0x80094D5Cu, __construct_array_802DC9A0);
    R(5) = FX_BREFF_LOADERS - 16; R(4) = BREFFS_DTOR; R(3) = 0; BL(0x80094D70u, __register_global_object_802DC780);
    R(3) = FX_BREFT_LOADERS; R(4) = DDVD_LOADER_C_CT; R(5) = DDVD_LOADER_C_DT; R(6) = FX_LOADER_SIZE; R(7) = FX_FILES; BL(0x80094D88u, __construct_array_802DC9A0);
    R(5) = FX_BREFT_LOADERS - 16; R(4) = BREFTS_DTOR; R(3) = 0; BL(0x80094D9Cu, __register_global_object_802DC780);
    R(3) = FX_COPY_TEX;
    gm_set_u32(FX_COPY_TEX, VT_COPY_TEX);
    R(4) = COPY_TEX_DTOR; R(5) = FX_COPY_TEX - 12;
    gm_set_u32(FX_COPY_TEX + 36, R(31)); gm_set_u32(FX_COPY_TEX + 40, R(31));
    BL(0x80094DC4u, __register_global_object_802DC780);
}

/* 0x80094DE0: (by use) (deleting) */
static void fx_effect_dtor(GM_CTX) {
    I2_FN(0x80094DE0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0; BL(0x80094E0Cu, hle___dt__Q23EGG6EffectFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30); BL(0x80094E1Cu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x80094E40: (by use) the file loaders' destructors */
static void fx_breffs_dtor(GM_CTX) {
    R(3) = FX_BREFF_LOADERS;
    R(5) = 20;
    R(4) = DDVD_LOADER_C_DT;
    R(6) = 14;
    __destroy_arr_802DCA98(ctx, base);
}

/* 0x80094E60: (by use) (static) ... for the 14 .breft loaders */
static void fx_brefts_dtor(GM_CTX) {
    R(3) = FX_BREFT_LOADERS;
    R(5) = 20;
    R(4) = DDVD_LOADER_C_DT;
    R(6) = 14;
    __destroy_arr_802DCA98(ctx, base);
}

/* ================================================================== dEnBossKoopaJrBase_c, Bowser Jr. in his fights */
/* 0x8009ACA0: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void jr_baseID_0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8009ACB0: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void jr_baseID_1(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8009ACC0: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void jr_baseID_2(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8009ACD0: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void jr_baseID_3(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8009ACE0: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void jr_baseID_4(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8009ACF0: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void jr_baseID_5(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8009AD00: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void jr_baseID_6(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8009AD10: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void jr_baseID_7(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8009AD20: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void jr_baseID_8(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* a model's animation by its name (Bowser Jr., the car): the resource (kept at tmp), bound (once: one
   time only), on the model with a blend, at a rate. ra: the return addresses */
static void eb_set_anm(GM_CTX, const uint32_t *ra, gptr res, gptr mdl, gptr anm, gptr tmp, gptr name, uint32_t once, gptr blend, gptr rate) {
    R(3) = res; R(4) = name; BL(ra[0], hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(tmp, R(3));
    R(3) = anm; R(4) = mdl; R(5) = tmp; R(6) = once; BL(ra[1], hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, blend);
    R(3) = mdl; R(4) = anm; BL(ra[2], hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, rate);
    R(3) = anm; BL(ra[3], hle_setUpdateRate__Q23m3d6banm_cFf);
}
#define EB_ANM(obj, o, tmp, name, once, blend, rate, ...) do { static const uint32_t ra_[4] = { __VA_ARGS__ }; \
    eb_set_anm(GM_PASS, ra_, (obj) + o##_RES, (obj) + o##_MDL, (obj) + o##_ANM, (tmp), (name), (once), (blend), (rate)); } while (0)
/* the damage colours from their start, on the model */
static void jr_start_hit_clr(GM_CTX, const uint32_t *ra, gptr obj, gptr tmp) {
    R(3) = obj + JR_RES; R(4) = STR_DAMAGE_S; BL(ra[0], hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(tmp, R(3));
    R(3) = obj + JR_HIT_CLR; R(4) = obj + JR_MDL; R(5) = tmp; R(6) = 0; R(7) = 0; BL(ra[1], hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
    R(3) = obj + JR_MDL; R(4) = obj + JR_HIT_CLR; VCALL(ra[2], obj, JR_MDL, VT_M3_SET_ANM);
}
/* 0x8009AD30: dEnBossKoopaJrBase_c::dEnBossKoopaJrBase_c */
static void jr_ctor(GM_CTX) {
    SAVEGPR_FN(0x8009AD30u, 32);
    NV_R(27, R(3));
    BL(0x8009AD4Cu, hle_fn_800983C0);
    NV_R(29, 0);
    R(3) = VT_JR;
    gm_set_u32(R(27) + JR_VTABLE, R(3));
    R(3) = R(27) + JR_MDL;
    gm_set_u32(R(27) + JR_RES, R(29));
    BL(0x8009AD68u, hle___ct__Q23m3d5mdl_cFv);
    NV_R(31, R(27) + JR_ANM);
    R(3) = R(31); BL(0x8009AD74u, hle___ct__Q23m3d6fanm_cFv);
    R(3) = VT_ANM_CHR;
    gm_set_u32(R(31) + BA_0, R(3));
    NV_R(30, VT_BANM);
    gm_set_u32(R(27) + JR_HIT_CLR, R(30));
    R(3) = R(27) + JR_1672;
    gm_set_u32(R(27) + JR_1664, R(29));
    gm_set_u32(R(27) + JR_1668, R(29));
    BL(0x8009AD9Cu, hle___ct__12mAllocator_cFv);
    gm_set_u32(R(27) + JR_HIT_CLR_OBJ, R(29));
    NV_R(31, VT_ANM_MAT_CLR);
    R(3) = R(27) + JR_AURA_MDL;
    gm_set_u32(R(27) + JR_HIT_CLR, R(31));
    gm_set_u32(R(27) + JR_AURA_ARC, R(29));
    gm_set_u32(R(27) + JR_AURA_MDL_NAME, R(29));
    gm_set_u32(R(27) + JR_AURA_SRT_NAME, R(29));
    gm_set_u32(R(27) + JR_AURA_CLR_NAME, R(29));
    gm_set_u32(R(27) + JR_AURA_RES, R(29));
    gm_set_u32(R(27) + JR_AURA_SRT_RES, R(29));
    BL(0x8009ADCCu, hle___ct__Q23m3d5mdl_cFv);
    gm_set_u32(R(27) + JR_AURA_SRT, R(30));
    R(3) = R(27) + JR_1804;
    gm_set_u32(R(27) + JR_1796, R(29));
    gm_set_u32(R(27) + JR_1800, R(29));
    BL(0x8009ADE0u, hle___ct__12mAllocator_cFv);
    gm_set_u32(R(27) + JR_1832, R(29));
    R(3) = VT_ANM_TEX_SRT;
    gm_set_u32(R(27) + JR_AURA_SRT, R(3));
    R(3) = R(27) + JR_1848;
    gm_set_u32(R(27) + JR_AURA_CLR, R(30));
    gm_set_u32(R(27) + JR_1840, R(29));
    gm_set_u32(R(27) + JR_1844, R(29));
    BL(0x8009AE04u, hle___ct__12mAllocator_cFv);
    NV_R(30, R(27) + JR_JUMP_EF);
    gm_set_u32(R(27) + JR_AURA_CLR, R(31));
    R(3) = R(30);
    gm_set_u32(R(27) + JR_1876, R(29));
    gm_set_u32(R(27) + JR_TARGET, R(29));
    gm_set_u32(R(27) + JR_CLOWN, R(29));
    BL(0x8009AE20u, hle___ct__Q23EGG6EffectFv);
    NV_R(28, R(27) + JR_SWEAT_EF);
    NV_R(31, VT_DEF_DLEVELEFFECT_C);
    gm_set_u32(R(30) + EF_LV_276, R(29));
    R(3) = R(28);
    gm_set_u32(R(30) + EF_LV_280, R(29));
    gm_set_u8(R(30) + EF_LV_ON, (uint8_t)R(29));
    gm_set_u8(R(30) + EF_LV_USED, (uint8_t)R(29));
    gm_set_u32(R(30) + EF_LV_288, R(29));
    gm_set_u32(R(30) + EF_LV_292, R(29));
    gm_set_u32(R(30) + EF_VTABLE, R(31));
    BL(0x8009AE50u, hle___ct__Q23EGG6EffectFv);
    gm_set_u32(R(28) + EF_LV_276, R(29));
    R(3) = R(27) + JR_HIT_EFS;
    R(4) = EFFECT_CTOR;
    R(5) = EFFECT_DTOR;
    gm_set_u32(R(28) + EF_LV_280, R(29));
    R(6) = 276;
    R(7) = 2;
    gm_set_u8(R(28) + EF_LV_ON, (uint8_t)R(29));
    gm_set_u8(R(28) + EF_LV_USED, (uint8_t)R(29));
    gm_set_u32(R(28) + EF_LV_288, R(29));
    gm_set_u32(R(28) + EF_LV_292, R(29));
    gm_set_u32(R(28) + EF_VTABLE, R(31));
    BL(0x8009AE8Cu, __construct_array_802DC9A0);
    gm_set_u32(R(27) + JR_JOINT_CB_OWNER, R(27));
    R(4) = VT_JR_CB;
    R(3) = R(27);
    gm_set_u32(R(27) + JR_JOINT_CB, R(4));
    BL(0x8009AEA4u, hle_fn_8009BA50);
    R(3) = R(27);
}

/* 0x8009AEC0: mEf::effect_c::effect_c */
static void jr_effect_ctor(GM_CTX) {
    I2_FN(0x8009AEC0u);
    NV_R(31, R(3));
    BL(0x8009AED8u, hle___ct__Q23EGG6EffectFv);
    R(3) = R(31);
    R(4) = VT_EFFECT;
    gm_set_u32(R(31) + EF_VTABLE, R(4));
}

/* 0x8009AF00: (by use) the joint callback's destructor (deleting) */
static void jr_cb_dtor(GM_CTX) {
    I2_FN(0x8009AF00u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0 && CMPS(R(4), 0) > 0) {
        BL(0x8009AF28u, hle___dl__FPv);
    }
    R(3) = R(31);
}

/* 0x8009AF40: dEnBossKoopaJrBase_c::~dEnBossKoopaJrBase_c (deleting) */
static void jr_dtor(GM_CTX) {
    I2_FN(0x8009AF40u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(5) = 276; R(4) = EFFECT_DTOR; R(6) = 2; R(3) = R(3) + JR_HIT_EFS; BL(0x8009AF80u, __destroy_arr_802DCA98);
        ADDIC(31, 29, 2272);
        if (CMPS(R(31), 0) != 0 &&
            (R(3) = R(31), R(4) = LEVEL_EFFECT_VT, gm_set_u32(R(31), R(4)), BL(0x8009AFA0u, hle_cleanup__Q23mEf13levelEffect_cFv), CMPS(R(31), 0) != 0)) {
            R(3) = R(31); R(4) = 0; BL(0x8009AFB4u, hle___dt__Q23EGG6EffectFv);
        }
        ADDIC(31, 29, 1976);
        if (CMPS(R(31), 0) != 0 &&
            (R(3) = R(31), R(4) = LEVEL_EFFECT_VT, gm_set_u32(R(31), R(4)), BL(0x8009AFD4u, hle_cleanup__Q23mEf13levelEffect_cFv), CMPS(R(31), 0) != 0)) {
            R(3) = R(31); R(4) = 0; BL(0x8009AFE8u, hle___dt__Q23EGG6EffectFv);
        }
        R(3) = R(29) + JR_AURA_CLR; R(4) = (uint32_t)-1; BL(0x8009AFF4u, hle___dt__Q23m3d8anmClr_cFv);
        R(3) = R(29) + JR_AURA_SRT; R(4) = (uint32_t)-1; BL(0x8009B000u, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(29) + JR_AURA_MDL; R(4) = (uint32_t)-1; BL(0x8009B00Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + JR_HIT_CLR; R(4) = (uint32_t)-1; BL(0x8009B018u, hle___dt__Q23m3d8anmClr_cFv);
        ADDIC(3, 29, 1604);
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0; BL(0x8009B028u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(29) + JR_MDL; R(4) = (uint32_t)-1; BL(0x8009B034u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29); R(4) = 0; BL(0x8009B040u, hle_fn_800985B0);
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29); BL(0x8009B050u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x8009B070: dEnBossKoopaJrBase_c::createModel: the model, its wait and damage animations, the aura with its two animations */
static void jr_createModel(GM_CTX) {
    I2_FN(0x8009B070u);
    const gptr sp = gm_frame_sp;
    R(4) = STR_KOOPA_JR;
    R(5) = STR_JR_BRRES;
    NV_R(28, R(3));
    R(6) = gm_u32(TS_RES_MNG_P); R(3) = R(6) + TS_RES_MNG; BL(0x8009B0A8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + JR_RES, R(3));
    R(3) = R(28) + JR_RES; R(4) = STR_KOOPA_JR; BL(0x8009B0B8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 40, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + JR_MDL;
    R(4) = sp + 40;
    R(5) = R(28) + JR_HEAP; R(6) = 363; R(7) = 1; R(8) = 0; BL(0x8009B0DCu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    NV_R(30, gm_u32(R(28) + JR_MDL_OBJ));
    NV_R(29, 0);
    if (CMPS(R(30), 0) != 0) {
        R(3) = R(30);
        R(4) = NW4R_G3D_SCNMDL_TYPE_NAME;
        gm_set_u32(sp + 36, R(4));
        R(4) = sp + 36; VCALL(0x8009B110u, R(30), 0, VT_GO_IS_DERIVED_FROM);
        if (CMPS(R(3), 0) != 0) {
            NV_R(29, 1);
        }
    }
    if (CMPS(R(29), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = R(30);
    }
    R(4) = 0x30000u; R(4) = R(4) + 1; R(5) = 0; VCALL(0x8009B14Cu, R(3), 0, 32);
    R(3) = R(28) + JR_MDL; R(4) = 3; R(5) = 0; BL(0x8009B15Cu, hle_fn_8000D660);
    R(3) = R(28) + JR_MDL; BL(0x8009B164u, hle_fn_80064C00);
    R(3) = R(28) + JR_MDL; R(4) = R(28) + JR_JOINT_CB; BL(0x8009B170u, hle_fn_8016A000);
    R(3) = R(28) + JR_RES; R(4) = STR_WAIT; BL(0x8009B17Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 28, R(3));
    R(3) = R(28) + JR_ANM;
    R(4) = sp + 32;
    R(5) = sp + 28;
    gm_set_u32(sp + 32, R(31));
    R(6) = R(28) + JR_HEAP;
    R(7) = 0; BL(0x8009B19Cu, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(28) + JR_RES; R(4) = STR_DAMAGE_S; BL(0x8009B1ACu, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + JR_HIT_CLR;
    R(4) = sp + 24;
    gm_set_u32(sp + 24, R(31));
    R(5) = sp + 20;
    R(6) = R(28) + JR_HEAP;
    R(7) = 0; R(8) = 1; BL(0x8009B1D4u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    gm_set_u32(sp + 60, R(30));
    R(3) = R(28) + JR_HIT_CLR;
    R(4) = R(28) + JR_MDL;
    R(5) = sp + 60; R(6) = 0; R(7) = 0; BL(0x8009B1F0u, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
    R(3) = R(28) + JR_MDL; R(4) = R(28) + JR_HIT_CLR; VCALL(0x8009B208u, R(28), JR_MDL, VT_M3_SET_ANM);
    LFS(1, F_1_JR);
    R(3) = R(28) + JR_HIT_CLR; R(4) = 0; BL(0x8009B218u, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
    R(3) = R(28); VCALL(0x8009B22Cu, R(28), JR_VTABLE, VT_JR_TENMETSU_FIN);
    R(3) = R(28); BL(0x8009B234u, hle_fn_8009BCE0);
    if (CMPS(R(3), 0) == 0) return;
    R(3) = gm_u32(TS_RES_MNG_P);
    R(4) = gm_u32(R(28) + JR_AURA_MDL_NAME);
    R(5) = gm_u32(R(28) + JR_AURA_ARC); R(3) = R(3) + TS_RES_MNG; BL(0x8009B250u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + JR_AURA_RES, R(3));
    R(3) = R(28) + JR_AURA_RES;
    R(4) = gm_u32(R(28) + JR_AURA_MDL_NAME); BL(0x8009B260u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + JR_AURA_MDL;
    R(4) = sp + 16;
    R(5) = R(28) + JR_HEAP; R(6) = 96; R(7) = 1; R(8) = 0; BL(0x8009B284u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + JR_AURA_MDL; BL(0x8009B28Cu, hle_fn_80064BE0);
    R(4) = gm_u32(R(28) + JR_AURA_CLR_NAME);
    if (CMPS(R(4), 0) != 0) {
        R(3) = R(28) + JR_AURA_RES; BL(0x8009B2A0u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        NV_R(31, R(3));
        R(3) = R(28) + JR_AURA_CLR;
        R(4) = sp + 12;
        gm_set_u32(sp + 12, R(30));
        R(5) = sp + 8;
        R(6) = R(28) + JR_HEAP;
        R(7) = 0;
        R(8) = 2; BL(0x8009B2C8u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
        NV_R(29, 0);
        for (;;) {
            gm_set_u32(sp + 56, R(31));
            R(6) = R(29);
            R(3) = R(28) + JR_AURA_CLR;
            R(4) = R(28) + JR_AURA_MDL;
            R(5) = sp + 56; R(7) = 0; BL(0x8009B2E8u, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
            NV_R(29, R(29) + 1);
            if (CMPS(R(29), 2) >= 0) break;
            GM_LOOP();
        }
        R(3) = R(28) + JR_AURA_MDL; R(4) = R(28) + JR_AURA_CLR; VCALL(0x8009B30Cu, R(28), JR_AURA_MDL, VT_M3_SET_ANM);
        LFS(1, F_1_JR);
        R(3) = R(28) + JR_AURA_CLR; R(4) = 0; BL(0x8009B31Cu, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
    }
    R(4) = gm_u32(R(28) + JR_AURA_SRT_NAME);
    if (CMPS(R(4), 0) == 0) return;
    R(3) = R(28) + JR_AURA_RES; BL(0x8009B330u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(28) + JR_AURA_SRT_RES, R(3));
    R(4) = sp + 52;
    R(5) = sp + 48;
    R(6) = R(28) + JR_HEAP;
    gm_set_u32(sp + 48, R(3));
    R(3) = R(28) + JR_AURA_SRT;
    R(7) = 0;
    R(8) = 2;
    gm_set_u32(sp + 52, R(30));
    BL(0x8009B358u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    NV_R(29, 0);
    for (;;) {
        R(0) = gm_u32(R(28) + JR_AURA_SRT_RES);
        R(6) = R(29);
        gm_set_u32(sp + 44, R(0));
        R(3) = R(28) + JR_AURA_SRT;
        R(4) = R(28) + JR_AURA_MDL;
        R(5) = sp + 44; R(7) = 0; BL(0x8009B37Cu, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
        NV_R(29, R(29) + 1);
        if (CMPS(R(29), 2) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(28) + JR_AURA_MDL; R(4) = R(28) + JR_AURA_SRT; VCALL(0x8009B3A0u, R(28), JR_AURA_MDL, VT_M3_SET_ANM);
    LFS(1, F_1_JR);
    R(3) = R(28) + JR_AURA_SRT; R(4) = 0; BL(0x8009B3B0u, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
}

/* 0x8009B3D0: dEnBossKoopaJrBase_c::tenmetsuFin: the damage colours at their first frame */
static void jr_tenmetsuFin(GM_CTX) {
    R(4) = gm_u32(R(3) + JR_HIT_CLR_OBJ);
    R(0) = gm_u32(R(4) + CO_BOUND);
    if (CMPS(R(0), 0) != 0) {
        LFS(1, JR_F_0);
        R(4) = 0; R(3) = R(3) + JR_HIT_CLR; hle_setFrameForEntry__Q23m3d8anmClrFfi(ctx, base);
    }
}

/* 0x8009B400: dEnBossKoopaJrBase_c::createInit: its variables */
static void jr_createInit(GM_CTX) {
    I2_FN(0x8009B400u);
    LFS(0, JR_F_0);
    R(6) = 0;
    R(0) = 1;
    R(7) = BASE_ANGLE_Y;
    R(4) = gm_u32(R(3) + JR_PROPERTIES);
    LFS(3, R(3) + JR_POS);
    R(5) = R(4) | PROP_8;
    LFS(2, R(3) + JR_POS_Y);
    LFS(1, R(3) + JR_POS_Z);
    R(4) = 2;
    R(7) = (uint32_t)(int32_t)gm_s16(R(7) + 2);
    STFS(R(3) + JR_HOME, 3);
    STFS(R(3) + JR_HOME_Y, 2);
    STFS(R(3) + JR_HOME_Z, 1);
    gm_set_u16(R(3) + JR_ANGLE_Y, (uint16_t)R(7));
    gm_set_u16(R(3) + JR_FACE_ANG_X, (uint16_t)R(6));
    gm_set_u16(R(3) + JR_FACE_ANG_Y, (uint16_t)R(6));
    gm_set_u16(R(3) + JR_FACE_ANG_Z, (uint16_t)R(6));
    gm_set_u16(R(3) + JR_FACE_TO_X, (uint16_t)R(6));
    gm_set_u16(R(3) + JR_FACE_TO_Y, (uint16_t)R(6));
    gm_set_u16(R(3) + JR_FACE_TO_Z, (uint16_t)R(6));
    STFS(R(3) + JR_MOUTH_Z, 0);
    STFS(R(3) + JR_MOUTH_Y, 0);
    STFS(R(3) + JR_MOUTH, 0);
    STFS(R(3) + JR_SCALE_STEP_Z, 0);
    STFS(R(3) + JR_SCALE_STEP_Y, 0);
    STFS(R(3) + JR_SCALE_STEP, 0);
    STFS(R(3) + JR_AURA_POS_Z, 0);
    STFS(R(3) + JR_AURA_POS_Y, 0);
    STFS(R(3) + JR_AURA_POS, 0);
    STFS(R(3) + JR_LIGHT_POS_Z, 0);
    STFS(R(3) + JR_LIGHT_POS_Y, 0);
    STFS(R(3) + JR_LIGHT_POS, 0);
    STFS(R(3) + JR_LAND_Y, 0);
    gm_set_u32(R(3) + JR_SQUAT_LOCK, R(6));
    gm_set_u32(R(3) + JR_FIRE_ID, R(6));
    gm_set_u8(R(3) + JR_FIRED, (uint8_t)R(6));
    gm_set_u32(R(3) + JR_PROPERTIES, R(5));
    gm_set_u32(R(3) + JR_S32_896, R(4));
    gm_set_u8(R(3) + JR_SHOW_LEGS, (uint8_t)R(0));
    gm_set_u8(R(3) + JR_SHOW_ARMS, (uint8_t)R(0));
    gm_set_u8(R(3) + JR_SHOW_BODY, (uint8_t)R(0));
    VCALL(0x8009B4C8u, R(3), JR_VTABLE, VT_JR_CALC_MDL);
    R(3) = 1;
}

/* 0x8009B4E0: dEnBossKoopaJrBase_c::preExecute: the head turns while it lives */
static void jr_preExecute(GM_CTX) {
    I2_FN(0x8009B4E0u);
    NV_R(31, R(3));
    BL(0x8009B4F8u, hle_fn_80098830);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = gm_u32(R(31) + JR_LIFE);
        R(0) = gm_u32(R(3) + LF_LIFE);
        if (CMPS(R(0), 0) > 0) {
            R(3) = R(31); BL(0x8009B520u, hle_fn_8009BA70);
        }
        R(3) = R(31); BL(0x8009B528u, hle_fn_8009BF60);
        R(3) = 1;
    }
}

/* 0x8009B540: dEnBossKoopaJrBase_c::execute: the state, the collider */
static void jr_execute(GM_CTX) {
    I2_FN(0x8009B540u);
    NV_R(31, R(3));
    R(3) = R(3) + JR_STATE_MNG; VCALL(0x8009B568u, R(3), 0, VT_SM_EXECUTE_STATE);
    R(3) = R(31); VCALL(0x8009B57Cu, R(31), JR_VTABLE, VT_JR_CALC_CC);
    R(3) = 1;
}

/* 0x8009B5A0: (by use) the matrices: turned around 16 above the feet */
static void jr_calcMdl(GM_CTX) {
    I2_FN(0x8009B5A0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(1, R(3) + JR_POS);
    LFS(2, R(3) + JR_POS_Y);
    LFS(3, R(3) + JR_POS_Z);
    R(3) = R(3) + JR_MATRIX; BL(0x8009B5C8u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(R(31) + JR_ANGLE_Y);
    R(3) = R(31) + JR_MATRIX;
    gm_set_u16(sp + 16, (uint16_t)R(0));
    R(4) = sp + 16; BL(0x8009B5DCu, hle_applyRotationY__4mMtxFPs);
    LFS(1, JR_F_0);
    R(3) = sp + 96;
    LFS(2, F_16_JR);
    FMR(3, 1);
    BL(0x8009B5F0u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + JR_MATRIX; R(4) = sp + 96; R(5) = R(3); BL(0x8009B600u, hle_PSMTXConcat);
    R(0) = gm_u16(R(31) + JR_ANGLE_X);
    R(3) = R(31) + JR_MATRIX;
    gm_set_u16(sp + 12, (uint16_t)R(0));
    R(4) = sp + 12; BL(0x8009B614u, hle_applyRotationX__4mMtxFPs);
    LFS(1, JR_F_0);
    R(3) = sp + 48;
    LFS(2, F_M16);
    FMR(3, 1);
    BL(0x8009B628u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + JR_MATRIX; R(4) = sp + 48; R(5) = R(3); BL(0x8009B638u, hle_PSMTXConcat);
    R(0) = gm_u16(R(31) + JR_ANGLE_Z);
    R(3) = R(31) + JR_MATRIX;
    gm_set_u16(sp + 8, (uint16_t)R(0));
    R(4) = sp + 8; BL(0x8009B64Cu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + JR_MDL; R(4) = R(31) + JR_MATRIX; BL(0x8009B658u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + JR_MDL; R(4) = R(31) + JR_SCALE; BL(0x8009B664u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + JR_MDL; R(4) = 0; BL(0x8009B670u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(31); BL(0x8009B678u, hle_fn_8009BCE0);
    if (CMPS(R(3), 0) != 0) {
        LFS(2, R(31) + JR_AURA_POS_Y);
        R(3) = sp + 144;
        LFS(1, R(31) + JR_AURA_POS);
        LFS(0, F_1_JR);
        LFS(3, F_M6488);
        STFS(sp + 32, 1);
        STFS(sp + 36, 2);
        STFS(sp + 40, 3);
        FILLF(sp + 20, 0, 3);
        BL(0x8009B6B0u, PSMTXTrans_801C0BD0);
        R(3) = R(31) + JR_AURA_MDL; R(4) = sp + 144; BL(0x8009B6BCu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(31) + JR_AURA_MDL; R(4) = sp + 20; BL(0x8009B6C8u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    }
    R(3) = R(31); BL(0x8009B6D0u, hle_fn_8009BEB0);
}

/* 0x8009B6F0: dEnBossKoopaJrBase_c::postExecute */
static void jr_postExecute(GM_CTX) {
    I2_FN(0x8009B6F0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(4), 2) == 0) {
        VCALL(0x8009B724u, R(3), JR_VTABLE, VT_JR_CALC_MDL);
        R(4) = R(30); R(3) = sp + 8; BL(0x8009B730u, hle_fn_8009BC90);
        COPYF(0, R(30) + JR_MOUTH, sp + 8, 3);
    }
    R(3) = R(30); R(4) = R(31); BL(0x8009B754u, hle_fn_80098900);
}

/* 0x8009B770: dEnBossKoopaJrBase_c::doDelete */
static void jr_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x8009B780: dEnBossKoopaJrBase_c::draw: it and the aura */
static void jr_draw(GM_CTX) {
    I2_FN(0x8009B780u);
    NV_R(31, R(3));
    R(3) = R(3) + JR_MDL; VCALL(0x8009B7A8u, R(3), 0, VT_M3_ENTRY);
    R(3) = R(31); BL(0x8009B7B0u, hle_fn_8009BCE0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31) + JR_AURA_MDL; VCALL(0x8009B7CCu, R(31), JR_AURA_MDL, VT_M3_ENTRY);
    }
    R(3) = 1;
}

/* 0x8009B7F0: dEnBossKoopaJrBase_c::createBossLife: 18, three sections of 6 */
static void jr_createBossLife(GM_CTX) {
    I2_FN(0x8009B7F0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + JR_LIFE);
    if (CMPS(R(0), 0) != 0) return;
    R(3) = 8; BL(0x8009B818u, hle___nw__FUl);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 18;
        gm_set_u32(R(3) + LF_LIFE, R(0));
        R(4) = VT_JR_LIFE;
        gm_set_u32(R(3) + LF_VTABLE, R(4));
    }
    gm_set_u32(R(31) + JR_LIFE, R(3));
}

/* 0x8009B850: (by use) the collider on joint 11 */
static void jr_calcCc(GM_CTX) {
    I2_FN(0x8009B850u);
    const gptr sp = gm_frame_sp;
    R(4) = 11;
    R(5) = sp + 48;
    NV_R(31, R(3));
    R(3) = R(3) + JR_MDL; BL(0x8009B874u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 48; R(4) = sp + 32; BL(0x8009B880u, hle_fn_8016F130);
    LFS(1, sp + 40);
    LFS(0, R(31) + JR_POS_Z);
    LFS(2, sp + 36);
    FS(3, F(1) - F(0));
    LFS(0, R(31) + JR_POS_Y);
    LFS(1, sp + 32);
    FS(2, F(2) - F(0));
    LFS(0, R(31) + JR_POS);
    STFS(sp + 16, 3);
    FS(0, F(1) - F(0));
    STFS(R(31) + JR_CC_OFS_Y, 2);
    STFS(R(31) + JR_CC_OFS_X, 0);
    STFS(sp + 12, 2);
    STFS(sp + 8, 0);
    STFS(sp + 20, 0);
    STFS(sp + 24, 2);
    STFS(sp + 28, 3);
}

/* 0x8009B8E0: (by use) how far the head goes down (further while it fires) */
static void jr_faceLimit(GM_CTX) {
    I2_FN(0x8009B8E0u);
    NV_R(31, R(3));
    R(3) = R(3) + JR_STATE_MNG; VCALL(0x8009B908u, R(3), 0, VT_SM_GET_STATE_ID);
    R(4) = JR_STATE_FIRE; VCALL(0x8009B920u, R(3), 0, VT_SI_IS_EQUAL);
    if (CMPS(R(3), 0) == 0 ||
        (R(3) = R(31) + JR_ANM, BL(0x8009B930u, hle_getCurrentFrame__Q23m3d6banm_cFv), R(3) = JR_PARAM, LFS(0, R(3) + JP_FIRE_END), !FLT(F(0), F(1))) ||
        (R(3) = R(31) + JR_ANM, BL(0x8009B94Cu, hle_getCurrentFrame__Q23m3d6banm_cFv), LFS(0, F_83), !FLT(F(1), F(0)))) {
        R(3) = 0xFFFFF000u;
    } else {
        R(3) = 0xFFFFD000u;
    }
}

/* 0x8009B980: (by use) turn at a speed */
static void jr_turn(GM_CTX) {
    I2_FN(0x8009B980u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    VCALL(0x8009B9ACu, R(3), JR_VTABLE, VT_JR_ANGLE_TO);
    R(0) = R(3);
    R(5) = R(31);
    R(3) = R(30) + JR_ANGLE_Y; R(4) = (uint32_t)(int32_t)(int16_t)R(0); BL(0x8009B9C0u, hle_SmoothRotation__FPsss);
}

/* 0x8009B9E0: (by use) the angle of its direction */
static void jr_angleTo(GM_CTX) {
    I2_FN(0x8009B9E0u);
    NV_R(31, R(3));
    VCALL(0x8009BA04u, R(3), JR_VTABLE, VT_JR_SIDE_ANGLE);
    R(0) = gm_u8(R(31) + JR_DIRECTION);
    R(4) = EN_MUKI;
    R(0) = gm_u8(R(4) + R(0));
    R(0) = (uint32_t)(int32_t)(int8_t)R(0);
    R(0) = (uint32_t)((int32_t)R(0) * (int32_t)R(3));
    R(3) = (uint32_t)(int32_t)(int16_t)R(0);
}

/* 0x8009BA40: (by use) 0x2000 */
static void jr_sideAngle(GM_CTX) {
    R(3) = 0x2000u;
}

/* 0x8009BA50: (by use) the head straight */
static void jr_clearFace(GM_CTX) {
    R(0) = 0;
    gm_set_u16(R(3) + JR_FACE_ANG_X, (uint16_t)R(0));
    gm_set_u16(R(3) + JR_FACE_ANG_Y, (uint16_t)R(0));
    gm_set_u16(R(3) + JR_FACE_ANG_Z, (uint16_t)R(0));
    gm_set_u16(R(3) + JR_FACE_TO_X, (uint16_t)R(0));
    gm_set_u16(R(3) + JR_FACE_TO_Y, (uint16_t)R(0));
    gm_set_u16(R(3) + JR_FACE_TO_Z, (uint16_t)R(0));
}

/* 0x8009BA70: (by use) the head towards FACE_TO */
static void jr_turnFace(GM_CTX) {
    I2_FN(0x8009BA70u);
    R(5) = 512;
    NV_R(31, R(3));
    R(4) = (uint32_t)(int32_t)gm_s16(R(3) + JR_FACE_TO_Z);
    R(3) = R(3) + JR_FACE_ANG_Z; BL(0x8009BA94u, hle_SmoothRotation__FPsss);
    R(4) = (uint32_t)(int32_t)gm_s16(R(31) + JR_FACE_TO_Y);
    R(3) = R(31) + JR_FACE_ANG_Y; R(5) = 1024; BL(0x8009BAA4u, hle_SmoothRotation__FPsss);
    R(4) = (uint32_t)(int32_t)gm_s16(R(31) + JR_FACE_TO_X);
    R(3) = R(31) + JR_FACE_ANG_X; R(5) = 768; BL(0x8009BAB4u, hle_SmoothRotation__FPsss);
}

/* 0x8009BAD0: (by use) FACE_TO from the target player, between its limits */
static void jr_lookAtPlayer(GM_CTX) {
    I2_FN(0x8009BAD0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + JR_TARGET); BL(0x8009BAF0u, hle_getPlayer__9daPyMng_cFi);
    NV_R(30, R(3));
    R(3) = sp + 24; R(4) = R(30); VCALL(0x8009BB0Cu, R(30), 96, 112);
    R(4) = R(30); R(3) = sp + 16; VCALL(0x8009BB24u, R(30), 96, 112);
    LFS(1, sp + 24);
    LFS(0, R(31) + JR_MOUTH);
    LFS(2, JR_F_0);
    FS(1, F(1) - F(0));
    LFS(4, sp + 20);
    LFS(3, R(31) + JR_MOUTH_Y);
    FS(0, F(2) * F(2));
    STFS(sp + 32, 1);
    FS(1, F(1) * F(1));
    FS(3, F(4) - F(3));
    STFS(sp + 40, 2);
    FS(1, F(1) + F(0));
    STFS(sp + 36, 3);
    BL(0x8009BB5Cu, sqrt__Q23EGG7Math_f_Ff_802BE470);
    FMR(2, 1);
    LFS(1, sp + 36);
    BL(0x8009BB68u, hle_fn_801611C0);
    gm_set_u16(R(31) + JR_FACE_TO_Z, (uint16_t)R(3));
    R(0) = (uint32_t)(int32_t)(int16_t)R(3);
    R(4) = gm_u32(R(31) + JR_CLOWN);
    R(3) = R(31);
    R(5) = (uint32_t)(int32_t)gm_s16(R(31) + JR_ANGLE_Z);
    R(4) = (uint32_t)(int32_t)gm_s16(R(4) + CL_ANGLE_Z);
    R(4) = R(5) + R(4);
    R(4) = (uint32_t)(int32_t)(int16_t)R(4);
    R(0) = R(0) - R(4);
    gm_set_u16(R(31) + JR_FACE_TO_Z, (uint16_t)R(0));
    NV_R(30, (uint32_t)(int32_t)(int16_t)R(0));
    VCALL(0x8009BBA4u, R(31), JR_VTABLE, VT_JR_FACE_LIMIT);
    R(0) = (uint32_t)(int32_t)(int16_t)R(3);
    if (CMPS(R(30), R(0)) >= 0) {
        if (CMPS(R(30), 8192) > 0) {
            R(0) = 0x2000u;
            gm_set_u16(R(31) + JR_FACE_TO_Z, (uint16_t)R(0));
        }
    } else {
        R(3) = R(31); VCALL(0x8009BBC4u, R(31), JR_VTABLE, VT_JR_FACE_LIMIT);
        gm_set_u16(R(31) + JR_FACE_TO_Z, (uint16_t)R(3));
    }
    LFS(1, sp + 32);
    LFS(2, sp + 40);
    BL(0x8009BBE8u, hle_fn_801611C0);
    gm_set_u16(R(31) + JR_FACE_TO_Y, (uint16_t)R(3));
    R(4) = HA(EN_MUKI);
    R(8) = gm_u32(R(31) + JR_CLOWN);
    R(7) = 0xFFFFD000u;
    R(9) = (uint32_t)(int32_t)gm_s16(R(31) + JR_ANGLE_Y);
    R(5) = EN_MUKI;
    R(6) = gm_u8(EN_MUKI);
    R(4) = 0x3000u;
    R(0) = gm_u8(R(31) + JR_DIRECTION);
    R(3) = (uint32_t)(int32_t)(int16_t)R(3);
    R(6) = (uint32_t)(int32_t)(int8_t)R(6);
    R(8) = (uint32_t)(int32_t)gm_s16(R(8) + CL_ANGLE_Y);
    gm_set_u16(sp + 12, (uint16_t)R(7));
    R(10) = R(0) << 1;
    R(0) = gm_u8(R(5) + 1);
    R(7) = R(9) + R(8);
    R(5) = (uint32_t)(int32_t)(int16_t)R(7);
    gm_set_u16(sp + 14, (uint16_t)R(6));
    R(5) = R(3) - R(5);
    R(3) = sp + 12;
    R(0) = (uint32_t)(int32_t)(int8_t)R(0);
    R(3) = (uint32_t)(int32_t)gm_s16(R(3) + R(10));
    R(6) = (uint32_t)(int32_t)(int16_t)R(5);
    gm_set_u16(R(31) + JR_FACE_TO_Y, (uint16_t)R(5));
    gm_set_u16(sp + 8, (uint16_t)R(0));
    gm_set_u16(sp + 10, (uint16_t)R(4));
    if (CMPS(R(6), R(3)) < 0) {
        gm_set_u16(R(31) + JR_FACE_TO_Y, (uint16_t)R(3));
    } else {
        R(3) = sp + 8;
        R(0) = (uint32_t)(int32_t)gm_s16(R(3) + R(10));
        if (CMPS(R(6), R(0)) > 0) {
            gm_set_u16(R(31) + JR_FACE_TO_Y, (uint16_t)R(0));
        }
    }
}

/* 0x8009BC90: (by use) the position of joint 30 */
static void jr_getMouth(GM_CTX) {
    I2_FN(0x8009BC90u);
    const gptr sp = gm_frame_sp;
    R(5) = sp + 8;
    NV_R(31, R(3));
    R(3) = R(4) + JR_MDL; R(4) = 30; BL(0x8009BCB4u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(4) = R(31); R(3) = sp + 8; BL(0x8009BCC0u, hle_fn_8016F130);
}

/* 0x8009BCE0: (by use) is it one of the two profiles with an aura (by the profile number) */
static void jr_hasAura(GM_CTX) {
    R(4) = gm_u16(R(3) + JR_8);
    R(3) = 2;
    R(4) = R(4) + 65536;
    R(0) = R(4) - 305;
    R(4) = R(0) & 0xFFFFu;
    SUBFIC(0, 4, 2);
    R(3) = R(3) | ~R(4);
    R(0) = R(0) >> 1;
    R(0) = R(3) - R(0);
    R(3) = R(0) >> 31;
}

/* 0x8009BD10: (by use) the direction of the target player */
static void jr_playerSide(GM_CTX) {
    I2_FN(0x8009BD10u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + JR_TARGET);
    if (CMPS(R(0), 0) < 0) {
        R(3) = 0;
    } else {
        R(3) = R(0); BL(0x8009BD40u, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
        } else {
            LFS(1, R(31) + JR_POS);
            LFS(0, R(3) + AC_POS);
            if (!FLT(F(1), F(0))) {
                R(3) = 1;
            } else {
                R(3) = 0;
            }
        }
    }
}

/* 0x8009BD80: dEnBossKoopaJrBase_c::damageProc: his voice, and the effect at the end of a section */
static void jr_damageProc(GM_CTX) {
    I2_FN(0x8009BD80u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + JR_LIFE); VCALL(0x8009BDA8u, R(3), 0, VT_LF_IS_DMG_SECTION);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31) + JR_SND; R(4) = SE_JR_DAMAGE; R(5) = 0; VCALL(0x8009BDECu, R(31), JR_SND, VT_SD_START_SOUND);
    } else {
        R(3) = R(31) + JR_SND; R(4) = SE_JR_DAMAGE_LAST; R(5) = 0; VCALL(0x8009BDCCu, R(31), JR_SND, VT_SD_START_SOUND);
    }
    R(3) = gm_u32(R(31) + JR_LIFE); VCALL(0x8009BE00u, R(3), 0, VT_LF_IS_DMG_SECTION);
    if (CMPS(R(3), 0) == 0) return;
    R(5) = R(31) + JR_POS;
    R(3) = STR_JR_DAMAGE;
    R(4) = 0; R(6) = 0; R(7) = 0; BL(0x8009BE24u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x8009BE40: dEnBossKoopaJrBase_c::deadProc: every enemy dies, his voice */
static void jr_deadProc(GM_CTX) {
    I2_FN(0x8009BE40u);
    NV_R(31, R(3));
    R(4) = gm_u32(ACTORMNG_P);
    R(3) = gm_u32(R(4) + AM_GOAL);
    if (CMPS(R(3), 0) != 0) {
        VCALL(0x8009BE74u, R(3), AC_VTABLE, VT_AC_KILLED_BOSS);
    }
    R(3) = gm_u32(ACTORMNG_P); R(4) = 0; BL(0x8009BE80u, hle_allEnemyDeath__11dActorMng_cFi);
    R(3) = R(31) + JR_SND; R(4) = SE_JR_DEATH; R(5) = 0; VCALL(0x8009BE9Cu, R(31), JR_SND, VT_SD_START_SOUND);
}

/* 0x8009BEB0: (by use) the model by LIGHT_POS */
static void jr_setLight(GM_CTX) {
    R(5) = R(3) + JR_LIGHT_POS; R(4) = 1; R(3) = R(3) + JR_MDL; hle_fn_80168230(ctx, base);
}

/* 0x8009BEC0: (by use) tell the goal actor (ACTORMNG_P + 24) */
static void jr_stopTimer(GM_CTX) {
    R(3) = gm_u32(ACTORMNG_P);
    R(3) = gm_u32(R(3) + AM_GOAL);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 1;
        gm_set_u32(R(3) + GOAL_STOP, R(0));
    }
}

/* 0x8009BEE0: (by use) the score for a hit by a player */
static void jr_addScore5(GM_CTX) {
    R(0) = R(3);
    R(6) = R(4);
    if (CMPU(R(4), 4) >= 0) {
        FMR(2, 1);
        R(3) = gm_u32(SCOREMNG_P);
        LFS(1, JR_F_0);
        R(4) = R(0); R(5) = 5; hle_UnKnownScoreSet__11dScoreMng_cFP8dActor_cUlff(ctx, base);
    } else {
        FMR(2, 1);
        R(3) = gm_u32(SCOREMNG_P);
        LFS(1, JR_F_0);
        R(4) = R(0); R(5) = 5; hle_ScoreSet__11dScoreMng_cFP8dActor_cUliff(ctx, base);
    }
}

/* 0x8009BF20: (by use) ... for the last one */
static void jr_addScore6(GM_CTX) {
    R(0) = R(3);
    R(6) = R(4);
    if (CMPU(R(4), 4) >= 0) {
        FMR(2, 1);
        R(3) = gm_u32(SCOREMNG_P);
        LFS(1, JR_F_0);
        R(4) = R(0); R(5) = 6; hle_UnKnownScoreSet__11dScoreMng_cFP8dActor_cUlff(ctx, base);
    } else {
        FMR(2, 1);
        R(3) = gm_u32(SCOREMNG_P);
        LFS(1, JR_F_0);
        R(4) = R(0); R(5) = 6; hle_ScoreSet__11dScoreMng_cFP8dActor_cUliff(ctx, base);
    }
}

/* 0x8009BF60: (by use) the aura's animations */
static void jr_playAura(GM_CTX) {
    I2_FN(0x8009BF60u);
    NV_R(31, 0);
    NV_R(30, R(3));
    for (;;) {
        R(0) = gm_u32(R(30) + JR_AURA_CLR_NAME);
        if (CMPS(R(0), 0) != 0) {
            R(4) = R(31); R(3) = R(30) + JR_AURA_CLR; BL(0x8009BF94u, hle_fn_80166280);
        }
        R(0) = gm_u32(R(30) + JR_AURA_SRT_NAME);
        if (CMPS(R(0), 0) != 0) {
            R(4) = R(31); R(3) = R(30) + JR_AURA_SRT; BL(0x8009BFACu, hle_processOneEntry__Q23m3d11anmTexSrt_cFi);
        }
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 2) >= 0) return;
        GM_LOOP();
    }
}

/* 0x8009BFD0: (by use) SHOW_LEGS */
static void jr_showLegs(GM_CTX) {
    gm_set_u8(R(3) + JR_SHOW_LEGS, (uint8_t)R(4));
}

/* 0x8009BFE0: (by use) SHOW_BODY */
static void jr_showBody(GM_CTX) {
    gm_set_u8(R(3) + JR_SHOW_BODY, (uint8_t)R(4));
}

/* 0x8009BFF0: dEnBossKoopaJrBase_c::Normal_VsPlHitCheck: a player touches him */
static void jr_Normal_VsPlHitCheck(GM_CTX) {
    I2_FN(0x8009BFF0u);
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + JR_NO_HIT);
    if (CMPS(R(0), 0) <= 0) {
        R(6) = 2; BL(0x8009C020u, hle_usedForDeterminingStatePress_or_playerCollision);
        if (CMPS(R(3), 1) == 0 || CMPS(R(3), 3) == 0) {
            R(4) = gm_u32(R(31) + 4); R(3) = R(30); BL(0x8009C03Cu, hle_fn_80098D90);
        }
    }
}

/* a player hits him: no collision from now, the score (by the player's number), the fireball he holds
   gone, the car goes the other way (kind: 0 a stomp, 1 fire, 2 the star). ra: the return
   addresses; death: the last hit (the player's number also to the free mode's counter, PROP_8 off) */
#define PLAYER_MAX          3
#define SCORE_HIT           5
#define SCORE_LAST          6
static void jr_hit_by(GM_CTX, const uint32_t *ra, int kind, int death) {
    const int rn = death ? 31 : 6;                              /* (the register of the player's number) */
    BL(*ra++, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(31); VCALL(*ra++, R(31), AC_VTABLE, VT_AC_PLAYER_NO);
    R(rn) = gm_u8(R(3));
    R(rn) = (uint32_t)(int32_t)(int8_t)R(rn);
    if (CMPU(R(rn), PLAYER_MAX) <= 0) {
        LFS(1, SCORE_OFS_X); LFS(2, SCORE_OFS_Y);
        R(3) = gm_u32(SCOREMNG_P); R(4) = R(30); R(6) = R(rn); R(5) = death ? SCORE_LAST : SCORE_HIT; BL(*ra, hle_ScoreSet__11dScoreMng_cFP8dActor_cUliff);
        if (death) { R(3) = gm_u32(FREE_MODE_P); R(4) = R(31); BL(ra[1], hle_fn_800CEA20); }
    }
    ra += death ? 2 : 1;
    R(3) = gm_u32(R(30) + JR_FIRE_ID);
    if (CMPS(R(3), 0) != 0) BL(*ra, hle_search__7fBase_cFUi); else R(3) = 0;
    ra++;
    if (CMPS(R(3), 0) != 0) BL(*ra, hle_Delete__7fBase_cFv);
    ra++;
    if (death) {
        LFS(1, R(30) + JR_POS); LFS(0, R(30) + JR_AURA_POS);
        R(0) = gm_u32(R(30) + JR_PROPERTIES);
        FS(1, F(1) - F(0));
        LFS(0, JR_F_0);
        R(0) = R(0) & ~PROP_8;
        gm_set_u32(R(30) + JR_PROPERTIES, R(0));
    } else {
        LFS(2, R(30) + JR_POS); LFS(1, R(30) + JR_AURA_POS); LFS(0, JR_F_0);
        FS(1, F(2) - F(1));
    }
    NV_R(31, !FLT(F(1), F(0)));
    R(3) = R(30); VCALL(*ra++, R(30), JR_VTABLE, VT_JR_GET_CLOWN_2);
    R(4) = R(31); R(5) = (uint32_t)kind; BL(*ra, hle_fn_800A4C40);
}
/* 0x8009C060: dEnBossKoopaJrBase_c::setFireDamage: a fireball (kind 1), at the end of a section of his life */
static void jr_setFireDamage(GM_CTX) {
    static const uint32_t ra[] = { 0x8009C0A0u, 0x8009C0B4u, 0x8009C0DCu, 0x8009C0F4u, 0x8009C100u, 0x8009C138u, 0x8009C144u };
    I2_FN(0x8009C060u);
    NV_R(31, R(4)); NV_R(30, R(3));
    R(3) = gm_u32(R(3) + JR_LIFE); VCALL(0x8009C090u, R(3), 0, VT_LF_IS_DMG_SECTION);
    if (CMPS(R(3), 0) == 0) return;
    R(3) = R(30) + JR_CC;
    jr_hit_by(GM_PASS, ra, 1, 0);
}

/* 0x8009C160: (by use) the car */
static void jr_getClown_2(GM_CTX) {
    R(3) = gm_u32(R(3) + JR_CLOWN);
}

/* 0x8009C170: dEnBossKoopaJrBase_c::setFireDead */
static void jr_setFireDead(GM_CTX) {
    static const uint32_t ra[] = { 0x8009C194u, 0x8009C1A8u, 0x8009C1D4u, 0x8009C1E0u, 0x8009C1F8u, 0x8009C204u, 0x8009C248u, 0x8009C254u };
    I2_FN(0x8009C170u);
    NV_R(31, R(4)); NV_R(30, R(3));
    R(3) = R(3) + JR_CC;
    jr_hit_by(GM_PASS, ra, 1, 1);
}

/* 0x8009C270: dEnBossKoopaJrBase_c::setStarDamage: the star (kind 2) */
static void jr_setStarDamage(GM_CTX) {
    static const uint32_t ra[] = { 0x8009C294u, 0x8009C2A8u, 0x8009C2D0u, 0x8009C2E8u, 0x8009C2F4u, 0x8009C32Cu, 0x8009C338u };
    I2_FN(0x8009C270u);
    NV_R(31, R(4)); NV_R(30, R(3));
    R(3) = R(3) + JR_CC;
    jr_hit_by(GM_PASS, ra, 2, 0);
}

/* 0x8009C350: dEnBossKoopaJrBase_c::setStarDead */
static void jr_setStarDead(GM_CTX) {
    static const uint32_t ra[] = { 0x8009C374u, 0x8009C388u, 0x8009C3B4u, 0x8009C3C0u, 0x8009C3D8u, 0x8009C3E4u, 0x8009C428u, 0x8009C434u };
    I2_FN(0x8009C350u);
    NV_R(31, R(4)); NV_R(30, R(3));
    R(3) = R(3) + JR_CC;
    jr_hit_by(GM_PASS, ra, 2, 1);
}

/* 0x8009C450: dEnBossKoopaJrBase_c::setFumiDamage: stomped (kind 0) */
static void jr_setFumiDamage(GM_CTX) {
    static const uint32_t ra[] = { 0x8009C474u, 0x8009C488u, 0x8009C4B0u, 0x8009C4C8u, 0x8009C4D4u, 0x8009C50Cu, 0x8009C518u };
    I2_FN(0x8009C450u);
    NV_R(31, R(4)); NV_R(30, R(3));
    R(3) = R(3) + JR_CC;
    jr_hit_by(GM_PASS, ra, 0, 0);
}

/* 0x8009C530: dEnBossKoopaJrBase_c::setFumiDead */
static void jr_setFumiDead(GM_CTX) {
    static const uint32_t ra[] = { 0x8009C554u, 0x8009C568u, 0x8009C594u, 0x8009C5A0u, 0x8009C5B8u, 0x8009C5C4u, 0x8009C608u, 0x8009C614u };
    I2_FN(0x8009C530u);
    NV_R(31, R(4)); NV_R(30, R(3));
    R(3) = R(3) + JR_CC;
    jr_hit_by(GM_PASS, ra, 0, 1);
}

/* 0x8009C630: dEnBossKoopaJrBase_c::setShellDamage: as the star */
static void jr_setShellDamage(GM_CTX) {
    VTAIL(R(3), JR_VTABLE, VT_JR_SET_STAR_DAMAGE);
}

/* 0x8009C640: dEnBossKoopaJrBase_c::setShellDead: as the star */
static void jr_setShellDead(GM_CTX) {
    VTAIL(R(3), JR_VTABLE, VT_JR_SET_STAR_DEAD);
}

/* 0x8009C650: (by use) Wm_jr_damagespin02 and 01 */
static void jr_startHitEffect(GM_CTX) {
    I2_FN(0x8009C650u);
    const gptr sp = gm_frame_sp;
    R(5) = 0;
    R(4) = STR_JR_DAMAGESPIN02;
    R(6) = sp + 20;
    R(8) = sp + 8;
    NV_R(31, R(3));
    R(7) = 0;
    LFS(0, R(3) + JR_POS);
    STFS(sp + 20, 0);
    LFS(0, F_1_JR);
    LFS(1, R(3) + JR_POS_Y);
    STFS(sp + 24, 1);
    LFS(1, R(3) + JR_POS_Z);
    STFS(sp + 28, 1);
    FILLF(sp + 8, 0, 3);
    R(3) = R(3) + JR_HIT_EF_2; VCALL(0x8009C6B4u, R(3), 0, VT_EF_CREATE_EFFECT);
    R(3) = JR_PARAM;
    LFS(1, sp + 24);
    LFS(0, R(3) + JP_HIT_EF_UP);
    R(3) = R(31) + JR_HIT_EFS;
    R(4) = STR_JR_DAMAGESPIN01;
    R(6) = sp + 20;
    FS(0, F(1) + F(0));
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    STFS(sp + 24, 0);
    VCALL(0x8009C6F8u, R(31), JR_HIT_EFS, VT_EF_CREATE_EFFECT);
}

/* 0x8009C710: (by use) the hit effects stay at his place */
static void jr_followHitEffect(GM_CTX) {
    I2_FN(0x8009C710u);
    const gptr sp = gm_frame_sp;
    R(5) = 0;
    R(4) = sp + 20;
    R(6) = sp + 8;
    NV_R(31, R(3));
    LFS(0, R(3) + JR_POS);
    STFS(sp + 20, 0);
    LFS(0, F_1_JR);
    LFS(1, R(3) + JR_POS_Y);
    STFS(sp + 24, 1);
    LFS(1, R(3) + JR_POS_Z);
    STFS(sp + 28, 1);
    FILLF(sp + 8, 0, 3);
    R(3) = R(3) + JR_HIT_EF_2; VCALL(0x8009C768u, R(3), 0, VT_EF_FOLLOW);
    LFS(1, sp + 24);
    R(4) = JR_PARAM;
    R(3) = R(31) + JR_HIT_EFS;
    LFS(0, R(4) + JP_HIT_EF_UP);
    R(4) = sp + 20;
    R(5) = 0;
    R(6) = 0;
    FS(0, F(1) + F(0));
    STFS(sp + 24, 0);
    VCALL(0x8009C7A0u, R(31), JR_HIT_EFS, VT_EF_FOLLOW);
}

/* 0x8009C7C0: (by use) the hit effects end */
static void jr_endHitEffect(GM_CTX) {
    I2_FN(0x8009C7C0u);
    NV_R(31, R(3));
    R(3) = R(3) + JR_HIT_EFS; VCALL(0x8009C7E8u, R(3), 0, VT_EF_KILL);
    R(3) = R(31) + JR_HIT_EF_2; VCALL(0x8009C7FCu, R(31), JR_HIT_EF_2, VT_EF_KILL);
}

/* 0x8009C810: (by use) Wm_jr_landsmoke */
static void jr_landSmoke(GM_CTX) {
    I2_FN(0x8009C810u);
    const gptr sp = gm_frame_sp;
    LFS(0, F_5500_JR);
    R(4) = HA(STR_JR_LANDSMOKE);
    R(5) = sp + 8;
    R(6) = 0;
    R(7) = 0;
    LFS(2, R(3) + JR_POS_Y);
    LFS(1, R(3) + JR_POS);
    R(3) = STR_JR_LANDSMOKE;
    STFS(sp + 8, 1);
    R(4) = 0;
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
    BL(0x8009C850u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x8009C860: (by use) Wm_jr_jumpstart */
static void jr_jumpStart(GM_CTX) {
    I2_FN(0x8009C860u);
    const gptr sp = gm_frame_sp;
    R(5) = 0;
    R(4) = STR_JR_JUMPSTART;
    R(6) = sp + 8;
    R(7) = 0;
    LFS(0, R(3) + JR_LIGHT_POS);
    R(8) = 0;
    STFS(sp + 8, 0);
    LFS(0, F_64);
    LFS(1, R(3) + JR_LIGHT_POS_Y);
    STFS(sp + 12, 1);
    LFS(1, R(3) + JR_POS_Z);
    FS(0, F(1) - F(0));
    STFS(sp + 16, 0);
    R(3) = R(3) + JR_JUMP_EF; VCALL(0x8009C8B4u, R(3), 0, VT_EF_CREATE_EFFECT);
}

/* 0x8009C8D0: (by use) Wm_jr_sweat: at a height above the ground */
static void jr_sweat(GM_CTX) {
    I2_FN(0x8009C8D0u);
    const gptr sp = gm_frame_sp;
    R(4) = 25;
    R(5) = sp + 80;
    FMR(31, 1);
    NV_R(31, R(3));
    R(3) = R(3) + JR_MDL; BL(0x8009C900u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(0, sp + 84);
    R(3) = sp + 68;
    LFS(1, sp + 100);
    LFS(2, sp + 116);
    LFS(3, sp + 92);
    LFS(4, sp + 108);
    LFS(5, sp + 124);
    STFS(sp + 32, 0);
    STFS(sp + 36, 1);
    STFS(sp + 40, 2);
    STFS(sp + 68, 0);
    STFS(sp + 72, 1);
    STFS(sp + 76, 2);
    STFS(sp + 20, 3);
    STFS(sp + 24, 4);
    STFS(sp + 28, 5);
    STFS(sp + 56, 3);
    STFS(sp + 60, 4);
    STFS(sp + 64, 5);
    BL(0x8009C950u, hle_fn_80170980);
    LFS(3, sp + 76);
    LFS(2, F_12);
    LFS(1, sp + 72);
    FS(4, F(3) * F(2));
    LFS(0, sp + 68);
    FS(5, F(1) * F(2));
    LFS(3, sp + 64);
    FS(6, F(0) * F(2));
    LFS(1, sp + 60);
    LFS(0, sp + 56);
    FS(3, F(3) + F(4));
    LFS(2, F_0_4);
    FS(1, F(1) + F(5));
    FS(0, F(0) + F(6));
    STFS(sp + 8, 6);
    STFS(sp + 12, 5);
    STFS(sp + 16, 4);
    STFS(sp + 44, 0);
    STFS(sp + 48, 1);
    STFS(sp + 52, 3);
    if (!FLT(F(31), F(2))) return;
    FS(0, F(2) - F(31));
    LFS(1, F_0_09);
    R(3) = R(31) + JR_SWEAT_EF;
    FS(2, F(0) / F(2));
    LFS(0, JR_F_0_01);
    R(4) = STR_JR_SWEAT;
    R(6) = sp + 44;
    R(5) = 0;
    R(7) = 0;
    FS(1, F(1) * F(2));
    R(8) = 0;
    FS(31, F(0) + F(1));
    VCALL(0x8009C9ECu, R(31), JR_SWEAT_EF, VT_EF_CREATE_EFFECT);
    FMR(1, 31);
    R(3) = R(31) + JR_SWEAT_EF; R(4) = 3; VCALL(0x8009CA08u, R(31), JR_SWEAT_EF, VT_EF_SET_EMIT_RATIO);
}

/* 0x8009CA30: (by use) Wm_jr_breaksmoke */
static void jr_breakSmoke(GM_CTX) {
    I2_FN(0x8009CA30u);
    const gptr sp = gm_frame_sp;
    R(5) = 0;
    R(4) = STR_JR_BREAKSMOKE;
    R(6) = sp + 8;
    R(7) = 0;
    NV_R(31, R(3));
    R(8) = 0;
    LFS(0, R(3) + JR_LIGHT_POS);
    STFS(sp + 8, 0);
    LFS(0, F_64);
    LFS(1, R(3) + JR_LIGHT_POS_Y);
    STFS(sp + 12, 1);
    LFS(1, R(3) + JR_POS_Z);
    FS(0, F(1) - F(0));
    STFS(sp + 16, 0);
    R(3) = R(3) + JR_JUMP_EF; VCALL(0x8009CA8Cu, R(3), 0, VT_EF_CREATE_EFFECT);
    R(3) = R(31) + JR_JUMP_EF;
    LFS(1, F_0_1);
    R(4) = 3; VCALL(0x8009CAA8u, R(31), JR_JUMP_EF, VT_EF_SET_EMIT_RATIO);
}

/* 0x8009CAC0: dEnBossKoopaJrBase_c::initializeState_DemoWait */
static void jr_initializeState_DemoWait(GM_CTX) {
    I2_FN(0x8009CAC0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    EB_ANM(R(31), JR, sp + 8, STR_WAIT, 0, JR_F_0, F_1_JR, 0x8009CAE0u, 0x8009CAF8u, 0x8009CB08u, 0x8009CB14u);
}

/* 0x8009CB30: dEnBossKoopaJrBase_c::finalizeState_DemoWait */
static void jr_finalizeState_DemoWait(GM_CTX) { }

/* 0x8009CB40: dEnBossKoopaJrBase_c::executeState_DemoWait */
static void jr_executeState_DemoWait(GM_CTX) {
    I2_FN(0x8009CB40u);
    NV_R(31, R(3));
    R(3) = R(3) + JR_MDL; VCALL(0x8009CB68u, R(3), 0, VT_M3_PLAY);
    R(3) = R(31); BL(0x8009CB70u, hle_HandleYSpeed);
    R(3) = R(31); BL(0x8009CB78u, hle_doSpriteMovement);
    R(3) = R(31) + JR_BC; BL(0x8009CB80u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, JR_F_0);
        STFS(R(31) + JR_SPEED_Y, 0);
    }
    R(3) = R(31); R(4) = R(31) + JR_POS; BL(0x8009CB9Cu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(31) + JR_DIRECTION, (uint8_t)R(3));
    R(3) = R(31); VCALL(0x8009CBB4u, R(31), JR_VTABLE, VT_JR_TURN_SPEED);
    R(0) = R(3);
    R(3) = R(31); R(4) = (uint32_t)(int32_t)(int16_t)R(0); BL(0x8009CBC4u, hle_fn_8009B980);
}

/* 0x8009CBE0: (by use) 2048 */
static void jr_turnSpeed(GM_CTX) {
    R(3) = 2048;
}

/* 0x8009CBF0: dEnBossKoopaJrBase_c::initializeState_DemoAwake */
static void jr_initializeState_DemoAwake(GM_CTX) { }

/* 0x8009CC00: dEnBossKoopaJrBase_c::finalizeState_DemoAwake */
static void jr_finalizeState_DemoAwake(GM_CTX) { }

/* 0x8009CC10: dEnBossKoopaJrBase_c::executeState_DemoAwake */
static void jr_executeState_DemoAwake(GM_CTX) { }

/* 0x8009CC20: dEnBossKoopaJrBase_c::initializeState_FumiHitRot */
static void jr_initializeState_FumiHitRot(GM_CTX) {
    I2_FN(0x8009CC20u);
    const gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    EB_ANM(R(29), JR, sp + 12, STR_CLOWN_DAMAGE_S, 0, F_3_JR, F_1_JR, 0x8009CC4Cu, 0x8009CC64u, 0x8009CC74u, 0x8009CC80u);
    { static const uint32_t ra[3] = { 0x8009CC90u, 0x8009CCACu, 0x8009CCC4u }; jr_start_hit_clr(GM_PASS, ra, R(29), sp + 8); }
    LFS(1, F_1_JR);
    R(3) = R(29) + JR_HIT_CLR; R(4) = 0; BL(0x8009CCD4u, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
    R(3) = R(29) + JR_CC; BL(0x8009CCDCu, hle_removeFromList__13ActivePhysicsFv);
    R(0) = 0;
    gm_set_u16(R(29) + JR_ANGLE_Y, (uint16_t)R(0));
    R(4) = R(29); R(3) = sp + 52; VCALL(0x8009CCFCu, R(29), JR_VTABLE, VT_JR_HIT_SCALE);
    LFS(0, sp + 52);
    R(3) = R(29);
    STFS(R(29) + JR_SCALE, 0);
    LFS(0, sp + 56);
    STFS(R(29) + JR_SCALE_Y, 0);
    LFS(0, sp + 60);
    STFS(R(29) + JR_SCALE_Z, 0);
    VCALL(0x8009CD28u, R(29), JR_VTABLE, VT_JR_HIT_TIME);
    gm_set_u16(R(29) + JR_TIMER, (uint16_t)R(3));
    R(3) = R(29); VCALL(0x8009CD40u, R(29), JR_VTABLE, VT_JR_HIT_SCALE_TIME);
    NV_R(30, R(3));
    R(4) = R(29); R(3) = sp + 40; VCALL(0x8009CD5Cu, R(29), JR_VTABLE, VT_JR_HIT_SCALE);
    R(3) = R(29); VCALL(0x8009CD70u, R(29), JR_VTABLE, VT_JR_NORMAL_SCALE);
    R(0) = R(30) ^ SIGN_BIT;
    NV_R(31, BIAS_HI);
    LFS(0, sp + 40);
    R(4) = R(29);
    gm_set_u32(sp + 68, R(0));
    R(3) = sp + 28;
    FU(2) = ld64(base, JR_INT_BIAS);
    FS(1, F(1) - F(0));
    gm_set_u32(sp + 64, R(31));
    FU(0) = ld64(base, sp + 64);
    FS(0, F(0) - F(2));
    FS(0, F(1) / F(0));
    STFS(R(29) + JR_SCALE_STEP, 0);
    VCALL(0x8009CDB4u, R(29), JR_VTABLE, VT_JR_HIT_SCALE);
    R(3) = R(29); VCALL(0x8009CDC8u, R(29), JR_VTABLE, VT_JR_NORMAL_SCALE);
    R(0) = R(30) ^ SIGN_BIT;
    LFS(0, sp + 32);
    gm_set_u32(sp + 76, R(0));
    R(4) = R(29);
    FU(2) = ld64(base, JR_INT_BIAS);
    FS(1, F(1) - F(0));
    gm_set_u32(sp + 72, R(31));
    R(3) = sp + 16;
    FU(0) = ld64(base, sp + 72);
    FS(0, F(0) - F(2));
    FS(0, F(1) / F(0));
    STFS(R(29) + JR_SCALE_STEP_Y, 0);
    VCALL(0x8009CE08u, R(29), JR_VTABLE, VT_JR_HIT_SCALE);
    R(3) = R(29); VCALL(0x8009CE1Cu, R(29), JR_VTABLE, VT_JR_NORMAL_SCALE);
    R(0) = R(30) ^ SIGN_BIT;
    LFS(0, sp + 24);
    gm_set_u32(sp + 84, R(0));
    R(3) = R(29);
    FU(2) = ld64(base, JR_INT_BIAS);
    FS(1, F(1) - F(0));
    gm_set_u32(sp + 80, R(31));
    FU(0) = ld64(base, sp + 80);
    FS(0, F(0) - F(2));
    FS(0, F(1) / F(0));
    STFS(R(29) + JR_SCALE_STEP_Z, 0);
    BL(0x8009CE4Cu, hle_fn_8009BA50);
    R(0) = 1;
    gm_set_u32(R(29) + JR_STEP, R(0));
}

/* 0x8009CE70: (by use) the size of the squeeze */
static void jr_hitScale(GM_CTX) {
    LFS(1, F_1_4);
    LFS(0, F_0_7);
    STFS(R(3), 1);
    STFS(R(3) + 4, 0);
    STFS(R(3) + 8, 1);
}

/* 0x8009CE90: (by use) 30 frames */
static void jr_hitTime(GM_CTX) {
    R(3) = 30;
}

/* 0x8009CEA0: (by use) 6 frames */
static void jr_hitScaleTime(GM_CTX) {
    R(3) = 6;
}

/* 0x8009CEB0: (by use) 1 */
static void jr_normalScale(GM_CTX) {
    LFS(1, F_1_JR);
}

/* 0x8009CEC0: dEnBossKoopaJrBase_c::finalizeState_FumiHitRot */
static void jr_finalizeState_FumiHitRot(GM_CTX) {
    hle_fn_8009C7C0(ctx, base);
}

/* 0x8009CED0: dEnBossKoopaJrBase_c::executeState_FumiHitRot */
static void jr_executeState_FumiHitRot(GM_CTX) {
    I2_FN(0x8009CED0u);
    NV_R(31, R(3));
    R(3) = R(3) + JR_MDL; VCALL(0x8009CEF8u, R(3), 0, VT_M3_PLAY);
    R(3) = R(31); VCALL(0x8009CF0Cu, R(31), JR_VTABLE, VT_JR_TENMETSU_PROC);
    R(3) = gm_u32(R(31) + JR_STEP);
    if (CMPS(R(3), 1) == 0) {
        R(0) = gm_u16(R(31) + JR_TIMER);
        if (CMPS(R(0), 0) == 0) {
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + JR_STEP, R(0));
        }
        return;
    }
    if (CMPS(R(3), 2) != 0) {
        if (CMPS(R(3), 3) == 0) {
            R(3) = R(31); BL(0x8009CFD8u, hle_fn_8009C710);
        }
        return;
    }
    LFS(1, R(31) + JR_SCALE);
    R(3) = R(31);
    LFS(0, R(31) + JR_SCALE_STEP);
    LFS(3, R(31) + JR_SCALE_Y);
    FS(4, F(1) + F(0));
    LFS(2, R(31) + JR_SCALE_STEP_Y);
    LFS(1, R(31) + JR_SCALE_Z);
    LFS(0, R(31) + JR_SCALE_STEP_Z);
    FS(2, F(3) + F(2));
    STFS(R(31) + JR_SCALE, 4);
    FS(0, F(1) + F(0));
    STFS(R(31) + JR_SCALE_Y, 2);
    STFS(R(31) + JR_SCALE_Z, 0);
    VCALL(0x8009CF88u, R(31), JR_VTABLE, VT_JR_NORMAL_SCALE);
    LFS(0, R(31) + JR_SCALE_Y);
    if (!FGE(F(0), F(1))) return;
    R(3) = R(31); VCALL(0x8009CFACu, R(31), JR_VTABLE, VT_JR_NORMAL_SCALE);
    STFS(R(31) + JR_SCALE, 1);
    R(3) = R(31);
    STFS(R(31) + JR_SCALE_Y, 1);
    STFS(R(31) + JR_SCALE_Z, 1);
    BL(0x8009CFC0u, hle_fn_8009C650);
    R(3) = gm_u32(R(31) + JR_STEP);
    R(0) = R(3) + 1;
    gm_set_u32(R(31) + JR_STEP, R(0));
}

/* 0x8009CFF0: dEnBossKoopaJrBase_c::tenmetsuProc: the damage colours run */
static void jr_tenmetsuProc(GM_CTX) {
    R(4) = gm_u32(R(3) + JR_HIT_CLR_OBJ);
    R(0) = gm_u32(R(4) + CO_BOUND);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 0; R(3) = R(3) + JR_HIT_CLR; hle_fn_80166280(ctx, base);
    }
}

/* 0x8009D010: dEnBossKoopaJrBase_c::initializeState_FumiHitRotDamp */
static void jr_initializeState_FumiHitRotDamp(GM_CTX) {
    I2_FN(0x8009D010u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    EB_ANM(R(31), JR, sp + 8, STR_CLOWN_DAMAGE_DOWN, 1, F_3_JR, F_1_JR, 0x8009D034u, 0x8009D04Cu, 0x8009D05Cu, 0x8009D068u);
    R(3) = R(31); BL(0x8009D070u, hle_fn_8009BA50);
    R(0) = 1;
    gm_set_u32(R(31) + JR_STEP, R(0));
}

/* 0x8009D090: dEnBossKoopaJrBase_c::finalizeState_FumiHitRotDamp */
static void jr_finalizeState_FumiHitRotDamp(GM_CTX) { }

/* 0x8009D0A0: dEnBossKoopaJrBase_c::executeState_FumiHitRotDamp */
static void jr_executeState_FumiHitRotDamp(GM_CTX) {
    I2_FN(0x8009D0A0u);
    NV_R(31, R(3));
    R(3) = R(3) + JR_MDL; VCALL(0x8009D0C8u, R(3), 0, VT_M3_PLAY);
    R(3) = R(31); VCALL(0x8009D0DCu, R(31), JR_VTABLE, VT_JR_TENMETSU_PROC);
    R(0) = gm_u32(R(31) + JR_STEP);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(0) = gm_u16(R(31) + JR_TIMER);
            if (CMPS(R(0), 0) == 0) {
                R(3) = R(31); R(4) = JR_STATE_FUMI_HIT_ROT_END; VCALL(0x8009D174u, R(31), JR_VTABLE, VT_JR_CHANGE_STATE);
            }
        }
    } else {
        R(3) = R(31) + JR_ANM; BL(0x8009D0FCu, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) return;
        R(3) = gm_u32(R(31) + JR_CLOWN); BL(0x8009D10Cu, hle_fn_800A47B0);
        R(3) = R(31) + JR_SND; R(4) = SE_JR_GETIN; R(5) = 0; VCALL(0x8009D128u, R(31), JR_SND, VT_SD_START_SOUND);
        R(3) = R(31); R(4) = 0; BL(0x8009D134u, hle_fn_8009BFE0);
        R(3) = gm_u32(R(31) + JR_STEP);
        R(0) = 30;
        gm_set_u16(R(31) + JR_TIMER, (uint16_t)R(0));
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + JR_STEP, R(0));
    }
}

/* 0x8009D190: dEnBossKoopaJrBase_c::initializeState_FumiHitRotEnd */
static void jr_initializeState_FumiHitRotEnd(GM_CTX) {
    I2_FN(0x8009D190u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    EB_ANM(R(31), JR, sp + 8, STR_CLOWN_DAMAGE_UP, 1, F_3_JR, F_1_JR, 0x8009D1B4u, 0x8009D1CCu, 0x8009D1DCu, 0x8009D1E8u);
    R(3) = R(31); BL(0x8009D1F0u, hle_fn_8009BA50);
    R(3) = R(31) + JR_CC; BL(0x8009D1F8u, hle_ActivePhysics_AddToList);
    R(3) = R(31); VCALL(0x8009D20Cu, R(31), JR_VTABLE, VT_JR_TENMETSU_FIN);
}

/* 0x8009D220: dEnBossKoopaJrBase_c::finalizeState_FumiHitRotEnd */
static void jr_finalizeState_FumiHitRotEnd(GM_CTX) { }

/* 0x8009D230: dEnBossKoopaJrBase_c::executeState_FumiHitRotEnd */
static void jr_executeState_FumiHitRotEnd(GM_CTX) {
    I2_FN(0x8009D230u);
    NV_R(31, R(3));
    R(3) = R(3) + JR_MDL; VCALL(0x8009D258u, R(3), 0, VT_M3_PLAY);
    LFS(1, F_2_JR);
    R(3) = R(31) + JR_ANM; BL(0x8009D264u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) == 0) return;
    R(3) = R(31) + JR_SND; R(4) = SE_JR_RECOVER; R(5) = 0; VCALL(0x8009D288u, R(31), JR_SND, VT_SD_START_SOUND);
    R(3) = R(31); R(4) = 1; BL(0x8009D294u, hle_fn_8009BFE0);
}

/* 0x8009D2B0: dEnBossKoopaJrBase_c::initializeState_DefaultHitRot */
static void jr_initializeState_DefaultHitRot(GM_CTX) {
    I2_FN(0x8009D2B0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    EB_ANM(R(31), JR, sp + 12, STR_CLOWN_DAMAGE_S, 0, F_3_JR, F_1_JR, 0x8009D2D4u, 0x8009D2ECu, 0x8009D2FCu, 0x8009D308u);
    { static const uint32_t ra[3] = { 0x8009D318u, 0x8009D334u, 0x8009D34Cu }; jr_start_hit_clr(GM_PASS, ra, R(31), sp + 8); }
    LFS(1, F_1_JR);
    R(3) = R(31) + JR_HIT_CLR; R(4) = 0; BL(0x8009D35Cu, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
    R(3) = R(31) + JR_CC; BL(0x8009D364u, hle_removeFromList__13ActivePhysicsFv);
    R(0) = 0;
    gm_set_u16(R(31) + JR_ANGLE_Y, (uint16_t)R(0));
    R(3) = R(31); VCALL(0x8009D380u, R(31), JR_VTABLE, VT_JR_HIT_TIME);
    gm_set_u16(R(31) + JR_TIMER, (uint16_t)R(3));
    R(3) = R(31); BL(0x8009D38Cu, hle_fn_8009BA50);
    R(0) = 1;
    gm_set_u32(R(31) + JR_STEP, R(0));
}

/* 0x8009D3B0: dEnBossKoopaJrBase_c::finalizeState_DefaultHitRot */
static void jr_finalizeState_DefaultHitRot(GM_CTX) {
    hle_fn_8009C7C0(ctx, base);
}

/* 0x8009D3C0: dEnBossKoopaJrBase_c::executeState_DefaultHitRot */
static void jr_executeState_DefaultHitRot(GM_CTX) {
    I2_FN(0x8009D3C0u);
    NV_R(31, R(3));
    R(3) = R(3) + JR_MDL; VCALL(0x8009D3E8u, R(3), 0, VT_M3_PLAY);
    R(3) = R(31); VCALL(0x8009D3FCu, R(31), JR_VTABLE, VT_JR_TENMETSU_PROC);
    R(3) = gm_u32(R(31) + JR_STEP);
    if (CMPS(R(3), 1) != 0) {
        if (CMPS(R(3), 2) == 0) {
            R(3) = R(31); BL(0x8009D43Cu, hle_fn_8009C710);
        }
    } else {
        R(0) = gm_u16(R(31) + JR_TIMER);
        if (CMPS(R(0), 0) == 0) {
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + JR_STEP, R(0));
            R(3) = R(31); BL(0x8009D430u, hle_fn_8009C650);
        }
    }
}

/* 0x8009D450: dEnBossKoopaJrBase_c::initializeState_Stoop */
static void jr_initializeState_Stoop(GM_CTX) {
    I2_FN(0x8009D450u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    EB_ANM(R(31), JR, sp + 8, STR_CLOWN_SQUAT, 1, F_3_JR, F_1_JR, 0x8009D474u, 0x8009D48Cu, 0x8009D49Cu, 0x8009D4A8u);
    R(3) = R(31); BL(0x8009D4B0u, hle_fn_8009BA50);
}

/* 0x8009D4D0: dEnBossKoopaJrBase_c::finalizeState_Stoop */
static void jr_finalizeState_Stoop(GM_CTX) { }

/* 0x8009D4E0: dEnBossKoopaJrBase_c::executeState_Stoop */
static void jr_executeState_Stoop(GM_CTX) {
    I2_FN(0x8009D4E0u);
    NV_R(31, R(3));
    R(3) = R(3) + JR_MDL; VCALL(0x8009D508u, R(3), 0, VT_M3_PLAY);
    R(3) = R(31); VCALL(0x8009D51Cu, R(31), JR_VTABLE, VT_JR_TURN_SPEED);
    R(0) = R(3);
    R(3) = R(31); R(4) = (uint32_t)(int32_t)(int16_t)R(0); BL(0x8009D52Cu, hle_fn_8009B980);
}

/* 0x8009D540: dEnBossKoopaJrBase_c::initializeState_Fire */
static void jr_initializeState_Fire(GM_CTX) {
    I2_FN(0x8009D540u);
    const gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    EB_ANM(R(30), JR, sp + 8, STR_CLOWN_FIRE, 1, F_3_JR, F_1_JR, 0x8009D568u, 0x8009D580u, 0x8009D590u, 0x8009D59Cu);
    R(3) = R(30) + JR_SND; R(4) = SE_JR_FIRE_READY; R(5) = 0; VCALL(0x8009D5B8u, R(30), JR_SND, VT_SD_START_SOUND);
    NV_R(31, 1);
    gm_set_u32(R(30) + JR_SQUAT_LOCK, R(31));
    R(3) = R(30); BL(0x8009D5C8u, hle_fn_8009BD10);
    R(0) = 0;
    gm_set_u8(R(30) + JR_DIRECTION, (uint8_t)R(3));
    gm_set_u32(R(30) + JR_STEP, R(31));
    gm_set_u8(R(30) + JR_FIRED, (uint8_t)R(0));
}

/* 0x8009D5F0: dEnBossKoopaJrBase_c::finalizeState_Fire */
static void jr_finalizeState_Fire(GM_CTX) { }

/* 0x8009D600: dEnBossKoopaJrBase_c::executeState_Fire */
static void jr_executeState_Fire(GM_CTX) {
    I2_FN(0x8009D600u);
    NV_R(31, R(3));
    R(3) = R(3) + JR_MDL; VCALL(0x8009D628u, R(3), 0, VT_M3_PLAY);
    R(3) = R(31); BL(0x8009D630u, hle_fn_8009BD10);
    R(0) = gm_u32(R(31) + JR_STEP);
    gm_set_u8(R(31) + JR_DIRECTION, (uint8_t)R(3));
    if (CMPS(R(0), 1) == 0) {
        R(3) = R(31); VCALL(0x8009D668u, R(31), JR_VTABLE, VT_JR_TURN_SPEED);
        R(0) = R(3);
        R(3) = R(31); R(4) = (uint32_t)(int32_t)(int16_t)R(0); BL(0x8009D678u, hle_fn_8009B980);
        R(3) = R(31); BL(0x8009D680u, hle_fn_8009BAD0);
        LFS(1, F_84);
        R(3) = R(31) + JR_ANM; BL(0x8009D68Cu, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) return;
        R(3) = R(31); VCALL(0x8009D6A8u, R(31), JR_VTABLE, 1044);
        R(3) = R(31) + JR_SND; R(4) = SE_JR_FIRE; R(5) = 0; VCALL(0x8009D6C4u, R(31), JR_SND, VT_SD_START_SOUND);
        R(3) = gm_u32(R(31) + JR_STEP);
        R(0) = 1;
        R(4) = 0;
        gm_set_u8(R(31) + JR_FIRED, (uint8_t)R(0));
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + JR_FIRE_ID, R(4));
        gm_set_u32(R(31) + JR_STEP, R(0));
    } else if (CMPS(R(0), 2) == 0) {
        R(3) = R(31) + JR_ANM; BL(0x8009D6ECu, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(R(31) + JR_STEP);
            R(0) = 60;
            gm_set_u16(R(31) + JR_TIMER, (uint16_t)R(0));
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + JR_STEP, R(0));
        }
    } else {
        if (CMPS(R(0), 3) != 0) return;
        R(0) = gm_u16(R(31) + JR_TIMER);
        if (CMPS(R(0), 0) != 0) return;
        R(3) = R(31); VCALL(0x8009D72Cu, R(31), JR_VTABLE, VT_JR_GET_CLOWN_2);
        VCALL(0x8009D73Cu, R(3), CL_VTABLE, VT_CL_START_MOVE);
        R(3) = R(31); R(4) = JR_STATE_MOVE; VCALL(0x8009D758u, R(31), JR_VTABLE, VT_JR_CHANGE_STATE);
    }
}

/* 0x8009D770: (by use) (empty) */
static void jr_8009D770(GM_CTX) { }

/* 0x8009D780: dEnBossKoopaJrBase_c::initializeState_Move */
static void jr_initializeState_Move(GM_CTX) {
    I2_FN(0x8009D780u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    EB_ANM(R(31), JR, sp + 8, STR_CLOWN_WAIT, 0, F_3_JR, F_1_JR, 0x8009D7A4u, 0x8009D7BCu, 0x8009D7CCu, 0x8009D7D8u);
    LFS(0, F_1500);
    R(0) = 1;
    STFS(R(31) + JR_POS_Z, 0);
    gm_set_u32(R(31) + JR_SQUAT_LOCK, R(0));
}

/* 0x8009D800: dEnBossKoopaJrBase_c::finalizeState_Move */
static void jr_finalizeState_Move(GM_CTX) { }

/* 0x8009D810: dEnBossKoopaJrBase_c::executeState_Move */
static void jr_executeState_Move(GM_CTX) {
    I2_FN(0x8009D810u);
    NV_R(31, R(3));
    R(3) = R(3) + JR_MDL; VCALL(0x8009D838u, R(3), 0, VT_M3_PLAY);
    R(3) = R(31); BL(0x8009D840u, hle_fn_8009BAD0);
    R(3) = R(31); VCALL(0x8009D854u, R(31), JR_VTABLE, VT_JR_TURN_SPEED);
    R(0) = R(3);
    R(3) = R(31); R(4) = (uint32_t)(int32_t)(int16_t)R(0); BL(0x8009D864u, hle_fn_8009B980);
}

/* 0x8009D880: dEnBossKoopaJrBase_c::initializeState_DieFall */
static void jr_initializeState_DieFall(GM_CTX) {
    I2_FN(0x8009D880u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    EB_ANM(R(31), JR, sp + 12, STR_CLOWN_DAMAGE_S, 0, F_3_JR, F_1_JR, 0x8009D8A4u, 0x8009D8BCu, 0x8009D8CCu, 0x8009D8D8u);
    { static const uint32_t ra[3] = { 0x8009D8E8u, 0x8009D904u, 0x8009D91Cu }; jr_start_hit_clr(GM_PASS, ra, R(31), sp + 8); }
    R(3) = R(31) + JR_CC; BL(0x8009D924u, hle_removeFromList__13ActivePhysicsFv);
    LFS(2, JR_F_0);
    R(3) = 0;
    LFS(1, F_3_JR);
    R(0) = 1;
    LFS(0, F_M0_15);
    STFS(R(31) + JR_SPEED, 2);
    STFS(R(31) + JR_SPEED_Y, 1);
    STFS(R(31) + JR_SPEED_Z, 2);
    STFS(R(31) + JR_ACCEL_Y, 0);
    gm_set_u16(R(31) + JR_ANGLE_X, (uint16_t)R(3));
    gm_set_u16(R(31) + JR_ANGLE_Y, (uint16_t)R(3));
    gm_set_u32(R(31) + JR_SQUAT_LOCK, R(3));
    gm_set_u32(R(31) + JR_STEP, R(0));
}

/* 0x8009D970: dEnBossKoopaJrBase_c::finalizeState_DieFall */
static void jr_finalizeState_DieFall(GM_CTX) { }

/* 0x8009D980: dEnBossKoopaJrBase_c::executeState_DieFall */
static void jr_executeState_DieFall(GM_CTX) {
    I2_FN(0x8009D980u);
    NV_R(31, R(3));
    R(3) = R(3) + JR_MDL; VCALL(0x8009D9A8u, R(3), 0, VT_M3_PLAY);
    R(3) = R(31); VCALL(0x8009D9BCu, R(31), JR_VTABLE, VT_JR_TENMETSU_PROC);
    R(3) = R(31); BL(0x8009D9C4u, hle_fn_8009CA30);
    R(3) = R(31); BL(0x8009D9CCu, hle_fn_8009C710);
    R(0) = gm_u32(R(31) + JR_STEP);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = R(31); BL(0x8009DA28u, hle_isOutOfView__13dStageActor_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u32(R(31) + JR_PROPERTIES);
                R(0) = R(0) & ~PROP_8;
                gm_set_u32(R(31) + JR_PROPERTIES, R(0));
            }
        }
    } else {
        LFS(1, R(31) + JR_POS_Y);
        LFS(0, R(31) + JR_LAND_Y);
        if (!FLT(F(1), F(0))) return;
        R(0) = 30;
        gm_set_u16(R(31) + JR_TIMER, (uint16_t)R(0));
        R(3) = R(31); VCALL(0x8009DA10u, R(31), JR_VTABLE, VT_JR_STOP_TIMER);
        R(3) = gm_u32(R(31) + JR_STEP);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + JR_STEP, R(0));
    }
}

/* 0x8009DA50: dEnBossKoopaJrBase_c::initializeState_DieFumi */
static void jr_initializeState_DieFumi(GM_CTX) {
    VTAIL(R(3), JR_VTABLE, VT_JR_INIT_DIE_FALL);
}

/* 0x8009DA60: dEnBossKoopaJrBase_c::finalizeState_DieFumi */
static void jr_finalizeState_DieFumi(GM_CTX) {
    VTAIL(R(3), JR_VTABLE, VT_JR_FIN_DIE_FALL);
}

/* 0x8009DA70: dEnBossKoopaJrBase_c::executeState_DieFumi */
static void jr_executeState_DieFumi(GM_CTX) {
    VTAIL(R(3), JR_VTABLE, VT_JR_EXEC_DIE_FALL);
}

/* a joint's name (its ResNodeData, the offset of the name at + 8; 0: none) against a string */
#define NODE_NAME           8
static int jr_is_joint(GM_CTX, uint32_t ra, gptr node, uint32_t ofs, gptr name) {
    R(3) = CMPS(ofs, 0) == 0 ? 0 : node + ofs;
    R(4) = name; BL(ra, hle_strcmp);
    return CMPS(R(3), 0) == 0;
}
/* hide the joint: its scale to fp0 */
static void jr_hide_joint(GM_CTX, uint32_t ra, gptr vec, gptr scale) {
    LFS(0, scale);
    FILLF(vec, 0, 3);
    R(3) = R(31); R(4) = vec; BL(ra, hle_fn_80241A00);
}
/* 0x8009DA80: (by use) the joints' callback: turn the face, hide the arms, the legs, the body */
static void jr_cb_timingA(GM_CTX) {
    I2_FN(0x8009DA80u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(5)); NV_R(28, R(3));
    R(3) = R(6); BL(0x8009DABCu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    NV_R(29, gm_u32(R(3) + NODE_NAME)); NV_R(30, R(3));
    if (jr_is_joint(GM_PASS, 0x8009DAE0u, R(30), R(29), STR_FACE_1)) {
        /* the face: FACE_ANG's Z and Y added to the joint's rotation (degrees) */
        const gptr rot = sp + 44;
        R(7) = gm_u32(R(28) + CB_OWNER);
        R(5) = BIAS_HI;
        gm_set_u32(sp + 56, R(5)); gm_set_u32(sp + 64, R(5));
        R(6) = (uint32_t)(int32_t)gm_s16(R(7) + JR_FACE_ANG_Z); R(0) = (uint32_t)(int32_t)gm_s16(R(7) + JR_FACE_ANG_Y);
        FU(1) = ld64(base, JR_INT_BIAS);
        R(6) = (uint32_t)((int32_t)R(6) * 90); SRAWI(5, 6, 14); ADDZE(5, 5);                    /* 0x4000: 90 degrees */
        R(5) = R(5) ^ SIGN_BIT; gm_set_u32(sp + 60, R(5));
        R(0) = (uint32_t)((int32_t)R(0) * 90); SRAWI(0, 0, 14); ADDZE(0, 0);
        R(0) = R(0) ^ SIGN_BIT; gm_set_u32(sp + 68, R(0));
        FU(0) = ld64(base, sp + 56); FS(31, F(0) - F(1));
        FU(0) = ld64(base, sp + 64); FS(30, F(0) - F(1));
        R(3) = R(31); R(4) = rot; BL(0x8009DB48u, hle_fn_80241710);
        LFS(1, rot + 8); LFS(0, rot + 4);
        FS(1, F(1) + F(31)); FS(0, F(0) + F(30));
        STFS(rot + 8, 1); STFS(rot + 4, 0);
        R(3) = R(31); R(4) = rot; BL(0x8009DB6Cu, hle_fn_80241AA0);
        return;
    }
    R(3) = gm_u32(R(28) + CB_OWNER);
    R(0) = gm_u8(R(3) + JR_SHOW_ARMS);
    if (CMPS(R(0), 0) == 0) {
        if (jr_is_joint(GM_PASS, 0x8009DB9Cu, R(30), R(29), STR_ARM_L1) || jr_is_joint(GM_PASS, 0x8009DBC0u, R(30), R(29), STR_ARM_R1)) jr_hide_joint(GM_PASS, 0x8009DBE4u, sp + 32, JR_F_0_001);
    }
    R(3) = gm_u32(R(28) + CB_OWNER);
    R(0) = gm_u8(R(3) + JR_SHOW_LEGS);
    if (CMPS(R(0), 0) == 0) {
        NV_R(29, gm_u32(R(30) + NODE_NAME));
        if (jr_is_joint(GM_PASS, 0x8009DC14u, R(30), R(29), STR_LEG_L1) || jr_is_joint(GM_PASS, 0x8009DC38u, R(30), R(29), STR_LEG_R1)) jr_hide_joint(GM_PASS, 0x8009DC5Cu, sp + 20, JR_F_0_001);
    }
    R(3) = gm_u32(R(28) + CB_OWNER);
    R(0) = gm_u8(R(3) + JR_SHOW_BODY);
    if (CMPS(R(0), 0) != 0) return;
    R(0) = gm_u32(R(30) + NODE_NAME);
    if (jr_is_joint(GM_PASS, 0x8009DC90u, R(30), R(0), STR_JR_ALL_ROOT)) jr_hide_joint(GM_PASS, 0x8009DCB4u, sp + 8, JR_F_0_01);
}

/* 0x8009DCF0: (by use) 0 */
static void jr_slot_1040(GM_CTX) {
    R(3) = 0;
}

/* 0x8009DD00: (by use) 0 */
static void jr_slot_336(GM_CTX) {
    R(3) = 0;
}

/* 0x8009DD10: (by use) the car */
static void jr_getClown(GM_CTX) {
    R(3) = gm_u32(R(3) + JR_CLOWN);
}

/* 0x8009DD20: (by use) the life's destructor (deleting) */
static void jr_life_dtor(GM_CTX) {
    I2_FN(0x8009DD20u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0 && CMPS(R(4), 0) > 0) {
        BL(0x8009DD48u, hle___dl__FPv);
    }
    R(3) = R(31);
}

/* 0x8009DD60: dEnBossKoopaJrBase_c's static init: its eleven StateIDs */
static void jr_sinit(GM_CTX) {
    static const eb_state_t states[11] = {        /* return addresses, the base's StateID, the name (from STR_JR_BRRES) */
        { { 0x8009DDE0u, 0x8009DDF0u, 0x8009DE5Cu }, hle_fn_8009E740, 2180, 25, 26, 25 },   /* StateID_DemoWait */
        { { 0x8009DEB8u, 0x8009DEC8u, 0x8009DF28u }, hle_fn_8009ACA0, 2224, 27, 26, 25 },   /* StateID_DemoAwake */
        { { 0x8009DF84u, 0x8009DF94u, 0x8009DFF4u }, hle_fn_8009ACB0, 2264, 27, 26, 25 },   /* StateID_Move */
        { { 0x8009E050u, 0x8009E060u, 0x8009E0C0u }, hle_fn_8009ACC0, 2300, 27, 26, 25 },   /* StateID_DefaultHitRot */
        { { 0x8009E11Cu, 0x8009E12Cu, 0x8009E18Cu }, hle_fn_8009ACD0, 2344, 27, 26, 25 },   /* StateID_FumiHitRot */
        { { 0x8009E1E8u, 0x8009E1F8u, 0x8009E258u }, hle_fn_8009ACE0, 2388, 27, 26, 25 },   /* StateID_FumiHitRotDamp */
        { { 0x8009E2B4u, 0x8009E2C4u, 0x8009E324u }, hle_fn_8009ACF0, 2436, 27, 26, 25 },   /* StateID_FumiHitRotEnd */
        { { 0x8009E380u, 0x8009E390u, 0x8009E3F0u }, hle_fn_8009AD00, 2480, 27, 26, 25 },   /* StateID_Fire */
        { { 0x8009E44Cu, 0x8009E45Cu, 0x8009E4BCu }, hle_fn_8009AD10, 2516, 27, 25, 26 },   /* StateID_Stoop */
        { { 0x8009E518u, 0x8009E528u, 0x8009E588u }, hle_fn_8009AD20, 2552, 27, 26, 27 },   /* StateID_DieFall */
        { { 0x8009E5E4u, 0x8009E5F4u, 0x8009E654u }, hle_fn_8009E730, 2592, 27, 29, 27 },   /* StateID_DieFumi */
    };
    SAVEGPR_FN(0x8009DD60u, 448);
    const gptr sp = gm_frame_sp;
    NV_R(29, STR_JR_BRRES);
    NV_R(28, JR_STATES);
    for (int k = 0; k < 11; k++) eb_state_id(GM_PASS, sp + 368 - 36 * k, &states[k], k, 1784, VT_JR_STATE, JR_STATE_DTOR);
}

/* ================================================================== dEnFumiProc_c: is it a stomp */
/* 0x800A2870: dEnFumiCheck_c (by use): above it, and fast enough by the angle (FUMI_SPEEDS) */
static void fp_check(GM_CTX) {
    SAVEGPR_FN(0x800A2870u, 48);
    const gptr sp = gm_frame_sp;
    NV_R(26, R(3));
    R(3) = gm_u32(R(3) + FPR_CHECK);
    NV_R(27, R(4));
    NV_R(28, R(5));
    R(6) = R(27); R(4) = sp + 8; R(5) = gm_u32(R(26) + FPR_OWNER); VCALL(0x800A28B0u, R(3), 0, 12);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(sp + 8);
        return;
    }
    R(4) = gm_u32(R(27) + FC_OTHER);
    R(3) = gm_u32(R(27) + FC_SELF);
    NV_R(31, gm_u32(R(4) + CC_OWNER));
    R(4) = gm_u32(R(3) + CC_OWNER);
    NV_R(29, R(31) + AC_BC);
    R(3) = R(29);
    NV_R(30, R(4) + AC_BC);
    BL(0x800A28E0u, hle_isFoot__5dBc_cFv);
    if (CMPS(R(3), 0) != 0 &&
        (R(3) = R(30), BL(0x800A28F0u, hle_isFoot__5dBc_cFv), CMPS(R(3), 0) != 0) &&
        (R(3) = R(29), BL(0x800A2900u, hle_getSakaType__5dBc_cFv), CMPS(R(3), 0) != 0)) {
        R(3) = 0;
        return;
    }
    LFS(1, R(31) + AC_SPEED_Y);
    LFS(0, F_0_FP);
    FCMP(F(1), F(0));
    R(0) = ctx->cr;
    R(0) = (R(0) >> 30) & 0x1u;
    R(0) = cntlzw(R(0));
    NV_R(29, (R(0) >> 5) & 0xFFu);
    if (CMPS(R(28), 0) == 0 && CMPS(R(29), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(3) = gm_u32(ENEMYMNG_P);
    R(0) = gm_u32(R(3) + EMNG_MODE);
    if (CMPS(R(0), 0) != 0) {
        NV_R(29, 1);
    }
    R(3) = R(27); BL(0x800A2960u, hle_fn_800B07B0);
    LFS(0, F_0_FP);
    if (FLT(F(1), F(0))) {
        FNEG(1, 1);
        R(5) = (uint32_t)((int32_t)R(29) * 36);
        LFS(0, F_2_FP);
        R(0) = gm_u32(R(26) + FPR_KIND);
        R(4) = FUMI_SPEEDS;
        R(3) = R(0) << 2;
        FS(1, F(0) * F(1));
        R(0) = R(4) + R(5);
        LFS(0, R(3) + R(0));
        if (FLT(F(1), F(0))) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x800A29C0: dEnFumiProc_c::operate(info, what): a player or Yoshi */
static void fp_operate(GM_CTX) {
    I2_FN(0x800A29C0u);
    R(7) = 0;
    R(6) = gm_u32(R(4) + FC_OTHER);
    R(6) = gm_u32(R(6) + CC_OWNER);
    R(0) = gm_u8(R(6) + AC_PLAYER_KIND);
    if (CMPU(R(0), 1) == 0) {
        BL(0x800A29E8u, hle_fn_800A2A20);
        R(7) = R(3);
    } else if (CMPU(R(0), 2) == 0) {
        BL(0x800A29FCu, hle_fn_800A2B20);
        R(7) = R(3);
    }
    R(3) = R(7);
}

/* 0x800A2A20: (by use) a player: 0 no, 1 a stomp, 2 the mini's, 3 in a spin */
static void fp_player(GM_CTX) {
    SAVEGPR_FN(0x800A2A20u, 32);
    R(6) = gm_u32(R(4) + FC_OTHER);
    NV_R(28, R(4));
    NV_R(27, R(3));
    NV_R(29, R(5));
    NV_R(31, gm_u32(R(6) + CC_OWNER));
    R(4) = PL_STATUS_45; R(3) = R(31); BL(0x800A2A54u, hle_testFlag__10daPlBase_cFi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(31) + AC_POWERUP);
    NV_R(30, 0);
    if (CMPS(R(0), 3) != 0) {
        R(3) = R(27); R(4) = R(28); R(5) = R(29); BL(0x800A2AD8u, hle_fn_800A2870);
        if (CMPS(R(3), 0) != 0 &&
            (R(3) = R(31), R(4) = PL_SPIN, BL(0x800A2AECu, hle_testFlag__10daPlBase_cFi), NV_R(30, 1), CMPS(R(3), 0) != 0)) {
            NV_R(30, 3);
        }
    } else {
        R(3) = R(31); R(4) = PL_HIP_ATTACK_FALL; BL(0x800A2A80u, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) != 0) {
            NV_R(30, 1);
        } else {
            R(3) = R(27); R(4) = R(28); R(5) = R(29); BL(0x800A2AA0u, hle_fn_800A2870);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(31); BL(0x800A2AB0u, hle_fn_80056BD0);
                if (CMPS(R(3), 0) == 0) {
                    NV_R(30, 1);
                } else {
                    NV_R(30, 2);
                }
            }
        }
    }
    R(3) = R(30);
}

/* 0x800A2B20: (by use) a Yoshi with a rider */
static void fp_yoshi(GM_CTX) {
    I2_FN(0x800A2B20u);
    NV_R(31, 0);
    R(6) = gm_u32(R(4) + FC_OTHER);
    R(6) = gm_u32(R(6) + CC_OWNER);
    R(0) = gm_u32(R(6) + AC_YOSHI_5412);
    if (CMPS(R(0), 0) != 0) {
        BL(0x800A2B4Cu, hle_fn_800A2870);
        if (CMPS(R(3), 0) != 0) {
            NV_R(31, 1);
        }
    }
    R(3) = R(31);
}

/* 0x800A2B70: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void fp_baseID_0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800A2B80: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void fp_baseID_1(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800A2B90: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void fp_baseID_2(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800A2BA0: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void fp_baseID_3(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800A2BB0: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void fp_baseID_4(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800A2BC0: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void fp_baseID_5(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800A2BD0: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void fp_baseID_6(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800A2BE0: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void fp_baseID_7(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* ================================================================== dEnJrClownBase_c, the Junior Clown Car */
/* 0x800A2BF0: (by use) the car's collider: push the player away */
static void cl_boundCb(GM_CTX) {
    I2_FN(0x800A2BF0u);
    const gptr sp = gm_frame_sp;
    NV_R(30, gm_u32(R(4) + CC_OWNER));
    NV_R(31, gm_u32(R(3) + CC_OWNER));
    R(0) = gm_u8(R(30) + AC_PLAYER_KIND);
    if (CMPU(R(0), 1) != 0) return;
    LFS(1, R(30) + AC_POS);
    R(3) = sp + 16;
    LFS(0, R(31) + AC_POS);
    FS(0, F(1) - F(0));
    STFS(sp + 16, 0);
    LFS(1, R(30) + AC_POS_Y);
    LFS(0, R(31) + AC_POS_Y);
    FS(0, F(1) - F(0));
    STFS(sp + 20, 0);
    BL(0x800A2C40u, hle_normalise__Q23EGG8Vector2fFv);
    R(3) = R(31);
    LFS(2, sp + 20);
    LFS(1, F_1_CL);
    LFS(0, sp + 16);
    FS(2, F(2) * F(1));
    FS(0, F(0) * F(1));
    STFS(sp + 12, 2);
    STFS(sp + 8, 0);
    STFS(sp + 24, 0);
    STFS(sp + 28, 2);
    VCALL(0x800A2C78u, R(31), AC_VTABLE, 772);
    LFS(0, sp + 24);
    R(3) = R(31);
    FS(0, F(0) * F(1));
    STFS(sp + 24, 0);
    VCALL(0x800A2C98u, R(31), AC_VTABLE, 776);
    LFS(0, sp + 28);
    R(3) = R(30);
    R(4) = PL_STATUS_4F;
    FS(0, F(0) * F(1));
    STFS(sp + 28, 0);
    BL(0x800A2CB0u, hle_testFlag__10daPlBase_cFi);
    if (CMPS(R(3), 0) != 0) return;
    R(3) = R(30);
    LFS(1, sp + 28);
    R(4) = 1;
    R(5) = 0;
    LFS(2, sp + 24);
    R(6) = 0; VCALL(0x800A2CE0u, R(30), AC_VTABLE, VT_AC_SET_JUMP);
}

/* 0x800A2D00: (by use) 2 */
static void cl_boundX(GM_CTX) {
    LFS(1, F_2_CL);
}

/* 0x800A2D10: (by use) 1 */
static void cl_boundY(GM_CTX) {
    LFS(1, F_1_CL);
}

/* 0x800A2D20: dEnJrClownBase_c::dEnJrClownBase_c */
static void cl_ctor(GM_CTX) {
    I2_FN(0x800A2D20u);
    NV_R(28, R(3));
    BL(0x800A2D44u, hle___ct__5dEn_cFv);
    R(3) = R(28) + CL_HEAP;
    R(4) = VT_CL;
    gm_set_u32(R(28) + CL_VTABLE, R(4));
    BL(0x800A2D58u, hle___ct__16dHeapAllocator_cFv);
    NV_R(29, 0);
    gm_set_u32(R(28) + CL_RES, R(29));
    R(3) = R(28) + CL_MDL; BL(0x800A2D68u, hle___ct__Q23m3d5mdl_cFv);
    NV_R(31, R(28) + CL_ANM);
    R(3) = R(31); BL(0x800A2D74u, hle___ct__Q23m3d6fanm_cFv);
    R(3) = VT_ANM_CHR;
    gm_set_u32(R(31) + BA_0, R(3));
    NV_R(30, VT_BANM);
    gm_set_u32(R(28) + CL_HIT_CLR, R(30));
    R(3) = R(28) + CL_1480;
    gm_set_u32(R(28) + CL_1472, R(29));
    gm_set_u32(R(28) + CL_1476, R(29));
    BL(0x800A2D9Cu, hle___ct__12mAllocator_cFv);
    gm_set_u32(R(28) + CL_1508, R(29));
    R(3) = VT_ANM_MAT_CLR;
    gm_set_u32(R(28) + CL_HIT_CLR, R(3));
    R(3) = R(28) + CL_1528;
    gm_set_u32(R(28) + CL_FACE_RES, R(29));
    gm_set_u32(R(28) + CL_FACE_PAT, R(30));
    gm_set_u32(R(28) + CL_1520, R(29));
    gm_set_u32(R(28) + CL_1524, R(29));
    BL(0x800A2DC4u, hle___ct__12mAllocator_cFv);
    NV_R(30, R(28) + CL_FACE_VIS);
    R(3) = VT_ANM_TEX_PAT;
    gm_set_u32(R(28) + CL_FACE_PAT, R(3));
    R(3) = R(30);
    gm_set_u32(R(28) + CL_1556, R(29));
    gm_set_u32(R(28) + CL_FACE_VIS_RES, R(29));
    BL(0x800A2DE4u, hle___ct__Q23m3d6fanm_cFv);
    R(3) = R(28) + CL_BG_CTR;
    R(4) = VT_ANM_VIS;
    gm_set_u32(R(30) + BA_0, R(4));
    BL(0x800A2DF8u, hle___ct__9dBg_ctr_cFv);
    NV_R(30, HA(EFFECT_CTOR));
    NV_R(31, HA(EFFECT_DTOR));
    gm_set_u32(R(28) + CL_JR, R(29));
    R(3) = R(28) + CL_SPIN_EFS;
    R(4) = EFFECT_CTOR; R(5) = EFFECT_DTOR; R(6) = 276; R(7) = 2; BL(0x800A2E1Cu, __construct_array_802DC9A0);
    R(3) = R(28) + CL_PROP_EFS;
    R(4) = EFFECT_CTOR; R(5) = EFFECT_DTOR; R(6) = 276; R(7) = 2; BL(0x800A2E34u, __construct_array_802DC9A0);
    NV_R(30, R(28) + CL_SMOKE_EF);
    R(3) = R(30); BL(0x800A2E40u, hle___ct__Q23EGG6EffectFv);
    gm_set_u32(R(30) + EF_LV_276, R(29));
    R(4) = VT_DEF_DLEVELEFFECT_C;
    R(3) = R(28) + CL_IN_SPIN;
    gm_set_u32(R(30) + EF_LV_280, R(29));
    gm_set_u8(R(30) + EF_LV_ON, (uint8_t)R(29));
    gm_set_u8(R(30) + EF_LV_USED, (uint8_t)R(29));
    gm_set_u32(R(30) + EF_LV_288, R(29));
    gm_set_u32(R(30) + EF_LV_292, R(29));
    gm_set_u32(R(30) + EF_VTABLE, R(4));
    BL(0x800A2E6Cu, hle_fn_800A3060);
    gm_set_u32(R(28) + CL_JOINT_CB_OWNER, R(28));
    R(4) = VT_CL_CB;
    R(3) = R(28);
    gm_set_u32(R(28) + CL_JOINT_CB, R(4));
}

/* 0x800A2EA0: m3d::anmVis_c::~anmVis_c (deleting) */
static void cl_vis_dtor(GM_CTX) {
    I2_FN(0x800A2EA0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0; BL(0x800A2ECCu, hle___dt__Q23m3d6fanm_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30); BL(0x800A2EDCu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x800A2F00: (by use) the joint callback's destructor (deleting) */
static void cl_cb_dtor(GM_CTX) {
    I2_FN(0x800A2F00u);
    NV_R(31, R(3));
    if (CMPS(R(3), 0) != 0 && CMPS(R(4), 0) > 0) {
        BL(0x800A2F28u, hle___dl__FPv);
    }
    R(3) = R(31);
}

/* 0x800A2F40: dEnJrClownBase_c::~dEnJrClownBase_c (deleting) */
static void cl_dtor(GM_CTX) {
    I2_FN(0x800A2F40u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CMPS(R(3), 0) != 0) {
        ADDIC(31, 3, 3048);
        if (CMPS(R(31), 0) != 0 &&
            (R(3) = R(31), R(4) = LEVEL_EFFECT_VT, gm_set_u32(R(31), R(4)), BL(0x800A2F88u, hle_cleanup__Q23mEf13levelEffect_cFv), CMPS(R(31), 0) != 0)) {
            R(3) = R(31); R(4) = 0; BL(0x800A2F9Cu, hle___dt__Q23EGG6EffectFv);
        }
        NV_R(31, HA(EFFECT_DTOR));
        R(3) = R(29) + CL_PROP_EFS; R(4) = EFFECT_DTOR; R(5) = 276; R(6) = 2; BL(0x800A2FB4u, __destroy_arr_802DCA98);
        R(3) = R(29) + CL_SPIN_EFS; R(4) = EFFECT_DTOR; R(5) = 276; R(6) = 2; BL(0x800A2FC8u, __destroy_arr_802DCA98);
        R(3) = R(29) + CL_BG_CTR; R(4) = (uint32_t)-1; BL(0x800A2FD4u, hle___dt__9dBg_ctr_cFv);
        ADDIC(3, 29, 1564);
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0; BL(0x800A2FE4u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(29) + CL_FACE_PAT; R(4) = (uint32_t)-1; BL(0x800A2FF0u, hle___dt__Q23m3d11anmTexPat_cFv);
        R(3) = R(29) + CL_HIT_CLR; R(4) = (uint32_t)-1; BL(0x800A2FFCu, hle___dt__Q23m3d8anmClr_cFv);
        ADDIC(3, 29, 1412);
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0; BL(0x800A300Cu, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(29) + CL_MDL; R(4) = (uint32_t)-1; BL(0x800A3018u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + CL_HEAP; R(4) = (uint32_t)-1; BL(0x800A3024u, hle___dt__16dHeapAllocator_cFv);
        R(3) = R(29); R(4) = 0; BL(0x800A3030u, hle___dt__5dEn_cFv);
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29); BL(0x800A3040u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x800A3060: (by use) no input */
static void cl_clearInput(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + IN_SPIN, (uint8_t)R(0));
    gm_set_u8(R(3) + IN_LEFT, (uint8_t)R(0));
    gm_set_u8(R(3) + IN_RIGHT, (uint8_t)R(0));
    gm_set_u8(R(3) + IN_UP, (uint8_t)R(0));
    gm_set_u8(R(3) + IN_DOWN, (uint8_t)R(0));
}

/* 0x800A3080: dEnJrClownBase_c::create */
static void cl_create(GM_CTX) {
    I2_FN(0x800A3080u);
    NV_R(31, R(3));
    VCALL(0x800A30A4u, R(3), CL_VTABLE, VT_CL_CREATE_MODEL);
    R(3) = R(31); VCALL(0x800A30B8u, R(31), CL_VTABLE, VT_CL_INIT);
    R(3) = R(31); R(4) = CL_STATE_DEMO_WAIT; VCALL(0x800A30D4u, R(31), CL_VTABLE, VT_CL_CHANGE_STATE);
    R(3) = R(31) + CL_STATE_MNG; VCALL(0x800A30E8u, R(31), CL_STATE_MNG, 28);
    R(3) = 1;
}

/* 0x800A3100: (by use) the model and its four animations */
static void cl_createModel(GM_CTX) {
    I2_FN(0x800A3100u);
    const gptr sp = gm_frame_sp;
    R(4) = HA(MHEAP_GAMEHEAPS);
    R(6) = 0;
    R(7) = 32;
    NV_R(28, R(3));
    R(3) = R(3) + CL_HEAP;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = (uint32_t)-1; BL(0x800A313Cu, hle_createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl);
    R(3) = gm_u32(TS_RES_MNG_P);
    NV_R(30, HA(STR_CLOWN));
    R(5) = STR_CLOWN_BRRES; R(3) = R(3) + TS_RES_MNG; R(4) = STR_CLOWN; BL(0x800A3158u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + CL_RES, R(3));
    R(3) = R(28) + CL_RES; R(4) = STR_CLOWN; BL(0x800A3168u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 28, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + CL_MDL;
    R(4) = sp + 28;
    R(5) = R(28) + CL_HEAP; R(6) = 363; R(7) = 1; R(8) = 0; BL(0x800A318Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    NV_R(31, gm_u32(R(28) + CL_MDL_OBJ));
    NV_R(29, 0);
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(31);
        R(4) = NW4R_G3D_SCNMDL_TYPE_NAME;
        gm_set_u32(sp + 24, R(4));
        R(4) = sp + 24; VCALL(0x800A31C0u, R(31), 0, VT_GO_IS_DERIVED_FROM);
        if (CMPS(R(3), 0) != 0) {
            NV_R(29, 1);
        }
    }
    if (CMPS(R(29), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = R(31);
    }
    R(4) = 0x30000u; R(4) = R(4) + 1; R(5) = 0; VCALL(0x800A31FCu, R(3), 0, 32);
    R(3) = R(28) + CL_MDL; BL(0x800A3204u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(28) + CL_MDL; R(4) = R(28) + CL_JOINT_CB; BL(0x800A3210u, hle_fn_8016A000);
    R(3) = R(28) + CL_RES; R(4) = STR_GETIN; BL(0x800A321Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + CL_ANM;
    R(4) = sp + 20;
    gm_set_u32(sp + 20, R(30));
    R(5) = sp + 16;
    R(6) = R(28) + CL_HEAP;
    R(7) = 0; BL(0x800A3240u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 60, R(31));
    R(3) = R(28) + CL_ANM;
    R(4) = R(28) + CL_MDL;
    R(5) = sp + 60; R(6) = 1; BL(0x800A3258u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, F_0_CL);
    R(3) = R(28) + CL_MDL; R(4) = R(28) + CL_ANM; BL(0x800A3268u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, F_0_CL);
    R(3) = R(28) + CL_ANM; BL(0x800A3274u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(28) + CL_RES; R(4) = STR_FACE; BL(0x800A3280u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(28) + CL_FACE_RES, R(3));
    R(4) = sp + 56;
    R(5) = sp + 52;
    R(6) = R(28) + CL_HEAP;
    gm_set_u32(sp + 52, R(3));
    R(3) = R(28) + CL_FACE_PAT;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 56, R(30));
    BL(0x800A32A8u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(0) = gm_u32(R(28) + CL_FACE_RES);
    R(3) = R(28) + CL_FACE_PAT;
    gm_set_u32(sp + 48, R(0));
    R(4) = R(28) + CL_MDL; R(5) = sp + 48; R(6) = 0; R(7) = 1; BL(0x800A32C8u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(3) = R(28) + CL_MDL; R(4) = R(28) + CL_FACE_PAT; VCALL(0x800A32E0u, R(28), CL_MDL, VT_M3_SET_ANM);
    LFS(1, F_0_CL);
    R(3) = R(28) + CL_FACE_PAT; R(4) = 0; BL(0x800A32F0u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, F_0_CL);
    R(3) = R(28) + CL_FACE_PAT; R(4) = 0; BL(0x800A3300u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(28) + CL_RES; R(4) = STR_FACE; BL(0x800A330Cu, hle_GetResAnmVis);
    gm_set_u32(R(28) + CL_FACE_VIS_RES, R(3));
    R(4) = sp + 44;
    R(5) = sp + 40;
    R(6) = R(28) + CL_HEAP;
    gm_set_u32(sp + 40, R(3));
    R(3) = R(28) + CL_FACE_VIS;
    R(7) = 0;
    gm_set_u32(sp + 44, R(30));
    BL(0x800A3330u, hle_setup__Q23m3d8anmVis_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmVisP12mAllocator_cPUi);
    R(0) = gm_u32(R(28) + CL_FACE_VIS_RES);
    R(3) = R(28) + CL_FACE_VIS;
    gm_set_u32(sp + 36, R(0));
    R(4) = R(28) + CL_MDL;
    R(5) = sp + 36; R(6) = 1; BL(0x800A334Cu, hle_bind__Q23m3d8anmVis_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmVisb);
    R(3) = R(28) + CL_MDL; R(4) = R(28) + CL_FACE_VIS; VCALL(0x800A3364u, R(28), CL_MDL, VT_M3_SET_ANM);
    LFS(1, F_0_CL);
    R(3) = R(28) + CL_FACE_VIS; BL(0x800A3370u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, F_0_CL);
    R(3) = R(28) + CL_FACE_VIS; BL(0x800A337Cu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(3) = R(28) + CL_RES; R(4) = STR_DAMAGE; BL(0x800A3388u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + CL_HIT_CLR;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(30));
    R(5) = sp + 8;
    R(6) = R(28) + CL_HEAP;
    R(7) = 0; R(8) = 1; BL(0x800A33B0u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    R(3) = R(28) + CL_MDL; R(4) = R(28) + CL_HIT_CLR; VCALL(0x800A33C8u, R(28), CL_MDL, VT_M3_SET_ANM);
    gm_set_u32(sp + 32, R(31));
    R(3) = R(28) + CL_HIT_CLR;
    R(4) = R(28) + CL_MDL;
    R(5) = sp + 32; R(6) = 0; R(7) = 1; BL(0x800A33E4u, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
    LFS(1, F_0_CL);
    R(3) = R(28) + CL_HIT_CLR; R(4) = 0; BL(0x800A33F4u, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
    LFS(1, F_0_CL);
    R(3) = R(28) + CL_HIT_CLR; R(4) = 0; BL(0x800A3404u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
    R(3) = R(28) + CL_HEAP; BL(0x800A340Cu, hle_adjustFrmHeap__16dHeapAllocator_cFv);
}

/* 0x800A3430: (by use) its variables */
static void cl_init(GM_CTX) {
    I2_FN(0x800A3430u);
    const gptr sp = gm_frame_sp;
    LFS(0, F_0_CL);
    NV_R(31, 0);
    NV_R(30, R(3));
    LFS(3, R(3) + CL_POS);
    LFS(2, R(3) + CL_POS_Y);
    LFS(1, R(3) + CL_POS_Z);
    STFS(R(3) + CL_HOME, 3);
    STFS(R(3) + CL_HOME_Y, 2);
    STFS(R(3) + CL_HOME_Z, 1);
    STFS(R(3) + CL_PROP_ANG, 0);
    gm_set_u16(R(3) + CL_TILT, (uint16_t)R(31));
    gm_set_u32(R(3) + CL_WINK_TIMER, R(31));
    gm_set_u8(R(3) + CL_WINK, (uint8_t)R(31));
    gm_set_u32(R(3) + CL_SPINNING, R(31));
    gm_set_u8(R(3) + CL_KNOCKED, (uint8_t)R(31));
    gm_set_u32(R(3) + CL_SPIN_EF_NO, R(31));
    gm_set_u32(R(3) + CL_PROP_EF_NO, R(31));
    gm_set_u32(R(3) + CL_TIMER_2, R(31));
    gm_set_u32(R(3) + CL_STUN, R(31));
    STFS(R(3) + CL_F32_1880, 0);
    STFS(R(3) + CL_LIMIT_Y, 0);
    STFS(R(3) + CL_CENTER_X, 0);
    STFS(R(3) + CL_TO_Z, 0);
    STFS(R(3) + CL_TO_Y, 0);
    STFS(R(3) + CL_TO, 0);
    STFS(R(3) + CL_RIGHT_X, 0);
    STFS(R(3) + CL_LEFT_X, 0);
    gm_set_u8(R(3) + CL_DIRECTION, (uint8_t)R(31));
    VCALL(0x800A34C4u, R(3), CL_VTABLE, VT_CL_ANGLE_TO);
    gm_set_u16(R(30) + CL_ANGLE_Y, (uint16_t)R(3));
    R(3) = R(30); VCALL(0x800A34DCu, R(30), CL_VTABLE, VT_CL_PROP_START);
    R(3) = (uint32_t)(int32_t)(int16_t)R(3);
    R(0) = (uint32_t)-1;
    R(4) = R(3) ^ SIGN_BIT;
    gm_set_u32(sp + 12, R(4));
    R(3) = BIAS_HI;
    LFS(0, F_0_CL);
    gm_set_u32(sp + 8, R(3));
    R(4) = 2;
    FU(2) = ld64(base, D_INT_BIAS);
    R(3) = 1;
    FU(1) = ld64(base, sp + 8);
    STFS(R(30) + CL_PROP_SPEED, 0);
    FS(0, F(1) - F(2));
    gm_set_u32(R(30) + CL_SPIN_STEP, R(4));
    STFS(R(30) + CL_PIVOT_Y, 0);
    gm_set_u32(R(30) + CL_SPIN_TIMER, R(31));
    gm_set_u32(R(30) + CL_SPIN_WAIT, R(31));
    gm_set_u32(R(30) + CL_RIDER, R(0));
    gm_set_u16(R(30) + CL_SPIN, (uint16_t)R(31));
    gm_set_u32(R(30) + CL_HIT_TIMER, R(31));
    gm_set_u32(R(30) + CL_HIT_WAIT, R(31));
    gm_set_u32(R(30) + CL_FIRE_TIMER, R(31));
    gm_set_u32(R(30) + CL_HIT_KIND, R(0));
    gm_set_u8(R(30) + CL_KNOCKED, (uint8_t)R(31));
    gm_set_u8(R(30) + CL_SPIN_NOW, (uint8_t)R(31));
}

/* 0x800A3560: (by use) the angle of its direction */
static void cl_angleTo(GM_CTX) {
    I2_FN(0x800A3560u);
    NV_R(31, R(3));
    VCALL(0x800A3584u, R(3), CL_VTABLE, VT_CL_SIDE_ANGLE);
    R(0) = gm_u8(R(31) + CL_DIRECTION);
    R(4) = EN_MUKI;
    R(0) = gm_u8(R(4) + R(0));
    R(0) = (uint32_t)(int32_t)(int8_t)R(0);
    R(0) = (uint32_t)((int32_t)R(0) * (int32_t)R(3));
    R(3) = (uint32_t)(int32_t)(int16_t)R(0);
}

/* 0x800A35C0: (by use) 2048 */
static void cl_sideAngle(GM_CTX) {
    R(3) = 2048;
}

/* 0x800A35D0: (by use) the propeller's first speed */
static void cl_propStart(GM_CTX) {
    GM_FRAME(16);
    const gptr sp = gm_frame_sp;
    R(3) = CL_PARAM;
    LFS(0, R(3) + CP_PROP_START);
    FCTIWZ(0, 0);
    st64(base, sp + 8, FU(0));
    R(3) = gm_u32(sp + 12);
}

/* 0x800A3600: dEnJrClownBase_c::execute */
static void cl_execute(GM_CTX) {
    I2_FN(0x800A3600u);
    R(0) = 1;
    NV_R(31, R(3));
    gm_set_u8(R(3) + CL_NO_SPIN, (uint8_t)R(0));
    VCALL(0x800A362Cu, R(3), CL_VTABLE, 808);
    R(3) = R(31) + CL_STATE_MNG; VCALL(0x800A3640u, R(31), CL_STATE_MNG, VT_SM_EXECUTE_STATE);
    R(3) = R(31); VCALL(0x800A3654u, R(31), CL_VTABLE, VT_CL_CALC_MDL);
    R(3) = R(31) + CL_STATE_MNG; VCALL(0x800A3668u, R(31), CL_STATE_MNG, VT_SM_GET_STATE_ID);
    R(4) = CL_STATE_DIE_FALL; VCALL(0x800A3680u, R(3), 0, 24);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31); VCALL(0x800A369Cu, R(31), CL_VTABLE, VT_CL_PROP_EFFECT);
    }
    R(3) = gm_u32(R(31) + CL_TIMER_2);
    if (CMPS(R(3), 0) > 0) {
        R(0) = R(3) - 1;
        gm_set_u32(R(31) + CL_TIMER_2, R(0));
    }
    R(3) = gm_u32(R(31) + CL_STUN);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) - 1;
        gm_set_u32(R(31) + CL_STUN, R(0));
    }
    R(0) = gm_u8(R(31) + CL_NO_SPIN);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31); BL(0x800A36D8u, hle_fn_800A5440);
    }
    R(0) = 0;
    gm_set_u8(R(31) + CL_KNOCKED, (uint8_t)R(0));
    R(3) = 1;
}

/* 0x800A3700: (by use) (empty) */
static void cl_slot_808(GM_CTX) { }

/* 0x800A3710: (by use) the matrices: turned around PIVOT_Y */
static void cl_calcMdl(GM_CTX) {
    I2_FN(0x800A3710u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(1, R(3) + CL_POS);
    LFS(2, R(3) + CL_POS_Y);
    LFS(3, R(3) + CL_POS_Z);
    R(3) = R(3) + CL_MATRIX; BL(0x800A3738u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(R(31) + CL_ANGLE_X);
    R(3) = R(31) + CL_MATRIX;
    gm_set_u16(sp + 16, (uint16_t)R(0));
    R(4) = sp + 16; BL(0x800A374Cu, hle_applyRotationX__4mMtxFPs);
    LFS(1, F_0_CL);
    R(3) = sp + 72;
    LFS(2, R(31) + CL_PIVOT_Y);
    FMR(3, 1);
    BL(0x800A3760u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + CL_MATRIX; R(4) = sp + 72; R(5) = R(3); BL(0x800A3770u, hle_PSMTXConcat);
    R(0) = gm_u16(R(31) + CL_ANGLE_Z);
    R(3) = R(31) + CL_MATRIX;
    gm_set_u16(sp + 12, (uint16_t)R(0));
    R(4) = sp + 12; BL(0x800A3784u, hle_applyRotationZ__4mMtxFPs);
    LFS(0, R(31) + CL_PIVOT_Y);
    R(3) = sp + 24;
    LFS(1, F_0_CL);
    FNEG(2, 0);
    FMR(3, 1);
    BL(0x800A379Cu, PSMTXTrans_801C0BD0);
    R(3) = R(31) + CL_MATRIX; R(4) = sp + 24; R(5) = R(3); BL(0x800A37ACu, hle_PSMTXConcat);
    R(0) = gm_u16(R(31) + CL_ANGLE_Y);
    R(3) = R(31) + CL_MATRIX;
    gm_set_u16(sp + 8, (uint16_t)R(0));
    R(4) = sp + 8; BL(0x800A37C0u, hle_applyRotationY__4mMtxFPs);
    R(3) = R(31) + CL_MDL; R(4) = R(31) + CL_MATRIX; BL(0x800A37CCu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + CL_MDL; R(4) = R(31) + CL_SCALE; BL(0x800A37D8u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
}

/* where the propeller blows: the joint's up axis (sp + 76, normalised), the angles (sp + 8), the place
   (sp + 64): the position, down the axis by the two distances. r: the register of the car */
static void cl_prop_place(GM_CTX, gptr sp, const uint32_t *ra, int r) {
    const gptr mtx = sp + 88, axis = sp + 76, pos = sp + 64, ang = sp + 8;
    R(3) = R(r) + CL_MDL; R(4) = 0; BL(ra[0], hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(r) + CL_MDL; R(5) = mtx; R(4) = 0; BL(ra[1], hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(0, mtx + 4); LFS(1, mtx + 20); LFS(2, mtx + 36);
    STFS(sp + 40, 0); STFS(sp + 44, 1); STFS(sp + 48, 2);
    STFS(axis, 0); STFS(axis + 4, 1); STFS(axis + 8, 2);
    R(3) = axis; BL(ra[2], hle_fn_80170980);
    LFS(0, axis + 8); LFS(1, axis + 4);
    FNEG(3, 0);
    LFS(0, axis);
    FNEG(4, 1); FNEG(5, 0);
    F(1) = frsp(F(4)); F(2) = frsp(F(5)); F(0) = frsp(F(3));
    STFS(axis + 4, 1); STFS(axis, 2); STFS(axis + 8, 0);
    R(3) = PROP_EF_PITCH; gm_set_u16(ang, (uint16_t)R(3));
    R(0) = 0; gm_set_u16(ang + 2, (uint16_t)R(0));
    R(0) = (uint32_t)(int32_t)gm_s16(R(r) + CL_ANGLE_Z); gm_set_u16(ang + 4, (uint16_t)R(0));
    LFS(0, R(r) + CL_POS_Z); LFS(1, R(r) + CL_POS_Y); LFS(2, R(r) + CL_POS);
    STFS(pos, 2); STFS(pos + 4, 1); STFS(pos + 8, 0);
    STFS(sp + 28, 5); STFS(sp + 32, 4); STFS(sp + 36, 3);
    R(3) = R(r); VCALL(ra[3], R(r), CL_VTABLE, VT_CL_PROP_EF_DOWN);
    LFS(3, axis + 8); LFS(2, axis + 4);
    FS(4, F(3) * F(1));
    LFS(0, axis);
    FS(5, F(2) * F(1));
    LFS(2, pos + 4);
    FS(6, F(0) * F(1));
    LFS(0, pos + 8);
    FS(1, F(2) + F(5));
    LFS(3, pos);
    FS(0, F(0) + F(4)); FS(2, F(3) + F(6));
    STFS(sp + 16, 6); STFS(sp + 20, 5); STFS(sp + 24, 4);
    STFS(pos + 4, 1); STFS(pos, 2); STFS(pos + 8, 0);
    R(3) = R(r); VCALL(ra[4], R(r), CL_VTABLE, VT_CL_PROP_EF_FORWARD);
}
/* 0x800A37F0: (by use) the propeller's wind, by its speed */
static void cl_propEffect(GM_CTX) {
    I2_FN(0x800A37F0u);
    const gptr sp = gm_frame_sp;
    static const uint32_t ra[5] = { 0x800A3820u, 0x800A3830u, 0x800A385Cu, 0x800A38DCu, 0x800A3938u };
    NV_R(31, R(3));
    cl_prop_place(GM_PASS, sp, ra, 31);
    STFS(sp + 52, 1);
    LFS(0, F_0_CL);
    STFS(sp + 56, 1);
    STFS(sp + 60, 1);
    LFS(2, R(31) + CL_PROP_SPEED);
    if (!FGT(F(2), F(0))) {
        FNEG(2, 2);
    }
    R(3) = CL_PARAM;
    LFS(0, R(3) + CP_PROP_MAX);
    LFS(1, R(3) + CP_PROP_EF_RATE);
    FS(2, F(2) / F(0));
    LFS(0, R(3) + CP_PROP_EF_MIN);
    FS(31, F(1) * F(2));
    if (!FGT(F(31), F(0))) {
        R(0) = gm_u32(R(31) + CL_PROP_EF_NO);
        R(0) = (uint32_t)((int32_t)R(0) * EF_SIZE);
        R(3) = R(31) + R(0); R(3) = R(3) + CL_PROP_EFS; VCALL(0x800A3A1Cu, R(3), 0, VT_EF_KILL);
        R(3) = gm_u32(R(31) + CL_PROP_EF_NO);
        R(0) = R(3) + 1;
        R(3) = R(0) >> 31;
        R(0) = R(0) & 0x1u;
        R(0) = R(0) ^ R(3);
        R(0) = R(0) - R(3);
        gm_set_u32(R(31) + CL_PROP_EF_NO, R(0));
    } else {
        R(0) = gm_u32(R(31) + CL_PROP_EF_NO);
        R(0) = (uint32_t)((int32_t)R(0) * EF_SIZE);
        R(3) = R(31) + R(0); R(3) = R(3) + CL_PROP_EF_HANDLE; BL(0x800A3994u, hle_fn_802967E0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(R(3) + 12);
        } else {
            R(3) = 0;
        }
        R(0) = 0;
        if (CMPS(R(3), 1) == 0 || CMPS(R(3), 2) == 0) {
            R(0) = 1;
        }
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u32(R(31) + CL_PROP_EF_NO);
            R(4) = STR_JR_PROPELLER;
            R(6) = sp + 64;
            R(0) = (uint32_t)((int32_t)R(0) * EF_SIZE);
            R(7) = sp + 8;
            R(8) = sp + 52;
            R(5) = 0; R(3) = R(31) + R(0); R(3) = R(3) + CL_PROP_EFS; VCALL(0x800A39FCu, R(3), 0, VT_EF_CREATE_EFFECT);
        }
    }
    NV_R(30, R(31) + CL_PROP_EFS);
    NV_R(29, 0);
    for (;;) {
        R(3) = R(30); R(4) = sp + 64; R(5) = sp + 8; R(6) = sp + 52; VCALL(0x800A3A60u, R(30), 0, VT_EF_FOLLOW);
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + EF_LV_276);
        if (CMPS(R(29), 2) >= 0) break;
        GM_LOOP();
    }
    R(0) = gm_u32(R(31) + CL_PROP_EF_NO);
    FMR(1, 31);
    R(4) = 3;
    R(0) = (uint32_t)((int32_t)R(0) * EF_SIZE);
    R(3) = R(31) + R(0); R(3) = R(3) + CL_PROP_EFS; VCALL(0x800A3A94u, R(3), 0, VT_EF_SET_EMIT_RATIO);
}

/* 0x800A3AC0: (by use) how far down the wind is */
static void cl_propEfDown(GM_CTX) {
    R(3) = CL_PARAM;
    LFS(1, R(3) + CP_PROP_EF_DOWN);
}

/* 0x800A3AD0: (by use) how far towards the viewer */
static void cl_propEfForward(GM_CTX) {
    R(3) = CL_PARAM;
    LFS(1, R(3) + CP_PROP_EF_FORWARD);
}

/* 0x800A3AE0: (by use) the wind without a new one */
static void cl_followPropEffect(GM_CTX) {
    I2_FN(0x800A3AE0u);
    const gptr sp = gm_frame_sp;
    static const uint32_t ra[5] = { 0x800A3B04u, 0x800A3B14u, 0x800A3B40u, 0x800A3BC0u, 0x800A3C1Cu };
    NV_R(30, R(3));
    cl_prop_place(GM_PASS, sp, ra, 30);
    STFS(sp + 52, 1);
    NV_R(31, R(30) + CL_PROP_EFS);
    NV_R(30, 0);
    STFS(sp + 56, 1);
    STFS(sp + 60, 1);
    for (;;) {
        R(3) = R(31); R(4) = sp + 64; R(5) = sp + 8; R(6) = sp + 52; VCALL(0x800A3C50u, R(31), 0, VT_EF_FOLLOW);
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + EF_LV_276);
        if (CMPS(R(30), 2) >= 0) return;
        GM_LOOP();
    }
}

/* 0x800A3C80: dEnJrClownBase_c::doDelete */
static void cl_doDelete(GM_CTX) {
    I2_FN(0x800A3C80u);
    NV_R(31, R(3));
    BL(0x800A3C98u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + CL_HEAP_USED);
    if (CMPU(R(0), R(3)) != 0) {
        R(3) = R(31) + CL_FACE_PAT; VCALL(0x800A3CB8u, R(31), CL_FACE_PAT, VT_BA_REMOVE);
        R(3) = R(31) + CL_FACE_VIS; VCALL(0x800A3CCCu, R(31), CL_FACE_VIS, VT_BA_REMOVE);
        R(3) = R(31) + CL_MDL; VCALL(0x800A3CE0u, R(31), CL_MDL, VT_M3_REMOVE);
    }
    R(3) = 1;
}

/* 0x800A3D00: dEnJrClownBase_c::draw */
static void cl_draw(GM_CTX) {
    I2_FN(0x800A3D00u);
    R(3) = R(3) + CL_MDL; VCALL(0x800A3D1Cu, R(3), 0, VT_M3_ENTRY);
    R(3) = 1;
}

/* 0x800A3D30: (by use) the propeller turns and slows down, and stops at a half turn */
static void cl_turnProp(GM_CTX) {
    I2_FN(0x800A3D30u);
    const gptr sp = gm_frame_sp;
    LFS(0, F_0_CL);
    R(4) = CL_PARAM;
    LFS(1, R(4) + CP_PROP_STOP);
    if (!FGE(F(1), F(0))) {
        FCTIWZ(0, 1);
        st64(base, sp + 16, FU(0));
        R(7) = gm_u32(sp + 20);
    } else {
        FCTIWZ(0, 1);
        st64(base, sp + 8, FU(0));
        R(4) = gm_u32(sp + 12);
        R(7) = R(4) + 1;
    }
    LFS(1, R(3) + CL_PROP_ANG);
    LFS(0, F_0_CL);
    if (!FGT(F(1), F(0))) {
        FNEG(1, 1);
    }
    FCTIWZ(0, 1);
    R(5) = 0xB60B0000u;
    LFS(1, R(3) + CL_PROP_SPEED);
    st64(base, sp + 16, FU(0));
    R(4) = CL_PARAM;
    R(6) = gm_u32(sp + 20);
    R(0) = 0xB60B60B7u;
    LFS(0, F_0_CL);
    R(0) = MULHW(R(0), R(6));
    LFS(2, R(4) + CP_PROP_STOP);
    R(0) = R(0) + R(6);
    SRAWI(0, 0, 7);
    R(4) = R(0) >> 31;
    R(0) = R(0) + R(4);
    R(0) = (uint32_t)((int32_t)R(0) * 180);
    R(0) = R(6) - R(0);
    R(0) = R(7) ^ R(0);
    SRAWI(4, 0, 1);
    R(0) = R(0) & R(7);
    R(0) = R(4) - R(0);
    R(0) = R(0) >> 31;
    if (!FGT(F(1), F(0))) {
        FNEG(1, 1);
    }
    if (!FGT(F(1), F(2))) {
        if (CMPS(R(0), 0) != 0) return;
        LFS(3, R(3) + CL_PROP_ANG);
        LFS(1, F_180);
        LFS(0, F_0_CL);
        FS(1, F(3) / F(1));
        if (FGE(F(1), F(0))) {
            FCTIWZ(0, 1);
            st64(base, sp + 16, FU(0));
            R(4) = gm_u32(sp + 20);
        } else {
            FCTIWZ(0, 1);
            st64(base, sp + 8, FU(0));
            R(4) = gm_u32(sp + 12);
            R(4) = R(4) - 1;
        }
        R(4) = R(4) + 1;
        R(0) = BIAS_HI;
        R(4) = R(4) ^ SIGN_BIT;
        gm_set_u32(sp + 28, R(4));
        FU(3) = ld64(base, D_INT_BIAS);
        R(3) = R(3) + CL_PROP_ANG;
        gm_set_u32(sp + 24, R(0));
        LFS(0, F_180);
        FU(1) = ld64(base, sp + 24);
        FS(1, F(1) - F(3));
        FS(1, F(0) * F(1));
        BL(0x800A3E9Cu, hle_fn_8015F470);
    } else {
        LFS(1, R(3) + CL_PROP_ANG);
        R(4) = CL_PARAM;
        LFS(2, R(3) + CL_PROP_SPEED);
        LFS(0, R(4) + CP_PROP_DAMP);
        FS(1, F(1) + F(2));
        FS(0, F(2) * F(0));
        STFS(R(3) + CL_PROP_ANG, 1);
        STFS(R(3) + CL_PROP_SPEED, 0);
    }
}

/* 0x800A3EB0: (by use) the roll towards TILT */
static void cl_calcTilt(GM_CTX) {
    I2_FN(0x800A3EB0u);
    const gptr sp = gm_frame_sp;
    R(5) = BIAS_HI;
    FU(1) = ld64(base, D_INT_BIAS);
    R(0) = 0xFFFFE000u;
    R(0) = R(0) ^ SIGN_BIT;
    R(6) = 0x2000u;
    R(4) = (uint32_t)(int32_t)gm_s16(R(3) + CL_TILT);
    gm_set_u32(sp + 16, R(5));
    R(4) = R(4) ^ SIGN_BIT;
    gm_set_u32(sp + 20, R(4));
    R(4) = R(6) ^ SIGN_BIT;
    FU(0) = ld64(base, sp + 16);
    gm_set_u32(sp + 28, R(0));
    FS(3, F(0) - F(1));
    gm_set_u32(sp + 24, R(5));
    FU(0) = ld64(base, sp + 24);
    gm_set_u32(sp + 12, R(4));
    FS(2, F(0) - F(1));
    gm_set_u32(sp + 8, R(5));
    FU(0) = ld64(base, sp + 8);
    FS(0, F(0) - F(1));
    if (FLT(F(3), F(2))) {
        FMR(3, 2);
    } else if (FGT(F(3), F(0))) {
        FMR(3, 0);
    }
    FCTIWZ(0, 3);
    R(5) = 512;
    st64(base, sp + 24, FU(0));
    R(0) = gm_u32(sp + 28);
    gm_set_u16(R(3) + CL_TILT, (uint16_t)R(0));
    R(3) = R(3) + CL_ANGLE_Z; R(4) = (uint32_t)(int32_t)(int16_t)R(0); BL(0x800A3F48u, hle_SmoothRotation__FPsss);
}

/* 0x800A3F60: (by use) Bowser Jr. */
static void cl_getJr(GM_CTX) {
    R(3) = gm_u32(R(3) + CL_JR);
}

/* 0x800A3F70: (by use) Bowser Jr. */
static void cl_getJr_2(GM_CTX) {
    R(3) = gm_u32(R(3) + CL_JR);
}

/* 0x800A3F80: (by use) up or down, by the propeller */
static void cl_accelY(GM_CTX) {
    GM_FN(0x800A3F80u); GM_NV_KEEP;
    const gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(3) + CL_STUN);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0;
        return;
    }
    LFS(0, F_0_CL);
    STFS(R(3) + CL_ACCEL_Y, 1);
    if (!FGT(F(1), F(0))) {
        FNEG(1, 1);
    }
    R(5) = gm_u8(R(3) + CL_DIRECTION);
    R(4) = EN_MUKI;
    R(0) = BIAS_HI;
    R(5) = gm_u8(R(4) + R(5));
    R(4) = CL_PARAM;
    gm_set_u32(sp + 8, R(0));
    R(0) = (uint32_t)(int32_t)(int8_t)R(5);
    LFS(5, R(4) + CP_PROP_MAX);
    R(0) = R(0) ^ SIGN_BIT;
    gm_set_u32(sp + 12, R(0));
    FU(3) = ld64(base, D_INT_BIAS);
    FNEG(4, 5);
    FU(0) = ld64(base, sp + 8);
    LFS(2, R(4) + CP_PROP_ACCEL_Y);
    FS(3, F(0) - F(3));
    LFS(0, R(3) + CL_PROP_SPEED);
    FS(1, F(3) * F(1));
    FS(1, F(1) * F(2));
    FS(0, F(0) + F(1));
    STFS(R(3) + CL_PROP_SPEED, 0);
    if (FLT(F(0), F(4))) {
        FMR(0, 4);
    } else if (FGT(F(0), F(5))) {
        FMR(0, 5);
    }
    STFS(R(3) + CL_PROP_SPEED, 0);
    R(3) = 1;
}

/* 0x800A4040: (by use) ... to the side */
static void cl_accelX(GM_CTX) {
    GM_FN(0x800A4040u); GM_NV_KEEP;
    const gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(3) + CL_STUN);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0;
        return;
    }
    LFS(0, F_0_CL);
    if (FEQ(F(0), F(1))) {
        R(3) = 0;
        return;
    }
    if (!FGT(F(2), F(0))) {
        FNEG(2, 2);
    }
    R(0) = BIAS_HI;
    R(5) = EN_MUKI;
    LFS(0, F_0_CL);
    R(5) = gm_u8(R(5) + R(4));
    gm_set_u32(sp + 8, R(0));
    R(4) = CL_PARAM;
    R(0) = (uint32_t)(int32_t)(int8_t)R(5);
    FU(3) = ld64(base, D_INT_BIAS);
    R(0) = R(0) ^ SIGN_BIT;
    gm_set_u32(sp + 12, R(0));
    FCMP(F(1), F(0));
    LFS(4, R(4) + CP_SPEED_MAX);
    FU(0) = ld64(base, sp + 8);
    FS(0, F(0) - F(3));
    FS(0, F(0) * F(2));
    STFS(R(3) + CL_SPEED_MAX, 0);
    if (!CR_GT) {
        FNEG(1, 1);
    }
    if (FGT(F(1), F(4))) {
        FMR(1, 4);
    }
    R(4) = (uint32_t)(int32_t)(int8_t)R(5);
    R(0) = BIAS_HI;
    R(4) = R(4) ^ SIGN_BIT;
    gm_set_u32(sp + 12, R(4));
    FU(3) = ld64(base, D_INT_BIAS);
    gm_set_u32(sp + 8, R(0));
    R(4) = CL_PARAM;
    LFS(5, R(4) + CP_PROP_MAX);
    FU(0) = ld64(base, sp + 8);
    LFS(2, R(4) + CP_PROP_ACCEL_X);
    FNEG(4, 5);
    FS(3, F(0) - F(3));
    STFS(R(3) + CL_ACCEL_X, 1);
    LFS(0, R(3) + CL_PROP_SPEED);
    FS(1, F(3) * F(2));
    FS(0, F(0) + F(1));
    STFS(R(3) + CL_PROP_SPEED, 0);
    if (FLT(F(0), F(4))) {
        FMR(0, 4);
    } else if (FGT(F(0), F(5))) {
        FMR(0, 5);
    }
    STFS(R(3) + CL_PROP_SPEED, 0);
    R(3) = 1;
}

/* 0x800A4150: (by use) a speed from a hit */
static void cl_knock(GM_CTX) {
    I2_FN(0x800A4150u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    VCALL(0x800A417Cu, R(3), CL_VTABLE, VT_CL_WEIGHT);
    LFS(0, R(31));
    R(3) = R(30);
    FS(0, F(0) / F(1));
    STFS(R(30) + CL_SPEED, 0);
    VCALL(0x800A419Cu, R(30), CL_VTABLE, VT_CL_WEIGHT);
    LFS(0, R(31) + 4);
    R(3) = R(30);
    FS(0, F(0) / F(1));
    STFS(R(30) + CL_SPEED_Y, 0);
    VCALL(0x800A41BCu, R(30), CL_VTABLE, VT_CL_WINK);
    R(3) = R(30); BL(0x800A41C4u, hle_fn_800A4740);
    R(0) = 1;
    gm_set_u8(R(30) + CL_KNOCKED, (uint8_t)R(0));
}

/* 0x800A41F0: (by use) 1 */
static void cl_weight(GM_CTX) {
    LFS(1, F_1_CL);
}

/* 0x800A4200: (by use) pushed to the side by a speed, and a wink */
static void cl_knockX(GM_CTX) {
    I2_FN(0x800A4200u);
    FMR(31, 1);
    NV_R(31, R(3));
    VCALL(0x800A4230u, R(3), CL_VTABLE, VT_CL_WEIGHT);
    FS(0, F(31) / F(1));
    R(3) = R(31);
    STFS(R(31) + CL_SPEED, 0);
    VCALL(0x800A424Cu, R(31), CL_VTABLE, VT_CL_WINK);
    R(0) = 1;
    gm_set_u8(R(31) + CL_KNOCKED, (uint8_t)R(0));
}

/* 0x800A4270: (by use) the seat's position */
static void cl_getSeat(GM_CTX) {
    I2_FN(0x800A4270u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = sp + 8; BL(0x800A428Cu, hle_fn_800A42B0);
    R(4) = R(31); R(3) = sp + 8; BL(0x800A4298u, hle_fn_8016F130);
}

/* 0x800A42B0: (by use) the seat's matrix */
static void cl_getSeatMtx(GM_CTX) {
    I2_FN(0x800A42B0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31); VCALL(0x800A42E0u, R(31), CL_VTABLE, VT_CL_SEAT_Y);
    LFS(0, F_0_CL);
    R(3) = R(30);
    STFS(sp + 24, 1);
    LFS(1, R(31) + CL_POS);
    STFS(sp + 20, 0);
    LFS(2, R(31) + CL_POS_Y);
    STFS(sp + 28, 0);
    LFS(3, R(31) + CL_POS_Z);
    BL(0x800A4304u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(R(31) + CL_ANGLE_X);
    R(3) = R(30);
    gm_set_u16(sp + 16, (uint16_t)R(0));
    R(4) = sp + 16; BL(0x800A4318u, hle_applyRotationX__4mMtxFPs);
    LFS(1, F_0_CL);
    R(3) = sp + 128;
    LFS(2, R(31) + CL_PIVOT_Y);
    FMR(3, 1);
    BL(0x800A432Cu, PSMTXTrans_801C0BD0);
    R(3) = R(30); R(5) = R(30); R(4) = sp + 128; BL(0x800A433Cu, hle_PSMTXConcat);
    R(0) = gm_u16(R(31) + CL_ANGLE_Z);
    R(3) = R(30);
    gm_set_u16(sp + 12, (uint16_t)R(0));
    R(4) = sp + 12; BL(0x800A4350u, hle_applyRotationZ__4mMtxFPs);
    LFS(0, R(31) + CL_PIVOT_Y);
    R(3) = sp + 80;
    LFS(1, F_0_CL);
    FNEG(2, 0);
    FMR(3, 1);
    BL(0x800A4368u, PSMTXTrans_801C0BD0);
    R(3) = R(30); R(5) = R(30); R(4) = sp + 80; BL(0x800A4378u, hle_PSMTXConcat);
    R(0) = gm_u16(R(31) + CL_ANGLE_Y);
    R(3) = R(30);
    gm_set_u16(sp + 8, (uint16_t)R(0));
    R(4) = sp + 8; BL(0x800A438Cu, hle_applyRotationY__4mMtxFPs);
    LFS(1, sp + 20);
    R(3) = sp + 32;
    LFS(2, sp + 24);
    LFS(3, sp + 28);
    BL(0x800A43A0u, PSMTXTrans_801C0BD0);
    R(3) = R(30); R(5) = R(30); R(4) = sp + 32; BL(0x800A43B0u, hle_PSMTXConcat);
}

/* 0x800A43D0: (by use) the seat's height */
static void cl_seatY(GM_CTX) {
    R(3) = CL_PARAM;
    LFS(1, R(3) + CP_SEAT_Y);
}

/* 0x800A43E0: (by use) the speed and the tilt die down */
static void cl_damp(GM_CTX) {
    GM_FN(0x800A43E0u); GM_NV_KEEP;
    const gptr sp = gm_frame_sp;
    R(4) = CL_PARAM;
    LFS(0, F_0_CL);
    LFS(2, R(3) + CL_SPEED);
    LFS(3, R(4) + CP_SPEED_DAMP);
    LFS(1, R(3) + CL_SPEED_Y);
    FS(2, F(2) * F(3));
    STFS(R(3) + CL_SPEED, 2);
    if (FGT(F(1), F(0))) {
        FS(0, F(1) * F(3));
        STFS(R(3) + CL_SPEED_Y, 0);
    }
    R(4) = (uint32_t)(int32_t)gm_s16(R(3) + CL_TILT);
    R(0) = BIAS_HI;
    gm_set_u32(sp + 8, R(0));
    R(0) = R(4) ^ SIGN_BIT;
    FU(1) = ld64(base, D_INT_BIAS);
    gm_set_u32(sp + 12, R(0));
    R(5) = CL_PARAM;
    LFS(2, R(5) + CP_TILT_DAMP);
    FU(0) = ld64(base, sp + 8);
    FS(0, F(0) - F(1));
    FS(0, F(0) * F(2));
    FCTIWZ(0, 0);
    st64(base, sp + 16, FU(0));
    R(0) = gm_u32(sp + 20);
    gm_set_u16(R(3) + CL_TILT, (uint16_t)R(0));
}

/* 0x800A4460: (by use) no speed */
static void cl_stop(GM_CTX) {
    LFS(0, F_0_CL);
    STFS(R(3) + CL_SPEED_Y, 0);
    STFS(R(3) + CL_SPEED, 0);
    STFS(R(3) + CL_ACCEL_X, 0);
}

/* 0x800A4480: (by use) turn at a speed */
static void cl_turn(GM_CTX) {
    I2_FN(0x800A4480u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    VCALL(0x800A44ACu, R(3), CL_VTABLE, VT_CL_ANGLE_TO);
    R(0) = R(3);
    R(5) = R(31);
    R(3) = R(30) + CL_ANGLE_Y; R(4) = (uint32_t)(int32_t)(int16_t)R(0); BL(0x800A44C0u, hle_SmoothRotation__FPsss);
}

/* 0x800A44E0: (by use) the car's face n */
static void cl_setFace(GM_CTX) {
    I2_FN(0x800A44E0u);
    const gptr sp = gm_frame_sp;
    NV_R(30, R(4));
    R(4) = STR_FACE;
    NV_R(29, R(3));
    R(3) = R(3) + CL_RES; BL(0x800A450Cu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + CL_FACE_RES, R(3));
    R(4) = R(29) + CL_MDL;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + CL_FACE_PAT; R(7) = 1; BL(0x800A452Cu, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(0) = R(30) ^ SIGN_BIT;
    NV_R(31, BIAS_HI);
    gm_set_u32(sp + 20, R(0));
    R(3) = R(29) + CL_FACE_PAT;
    FU(1) = ld64(base, D_INT_BIAS);
    R(4) = 0;
    gm_set_u32(sp + 16, R(31));
    FU(0) = ld64(base, sp + 16);
    FS(1, F(0) - F(1));
    BL(0x800A4554u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, F_0_CL);
    R(3) = R(29) + CL_FACE_PAT; R(4) = 0; BL(0x800A4564u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(0) = R(30) ^ SIGN_BIT;
    gm_set_u32(sp + 28, R(0));
    FU(1) = ld64(base, D_INT_BIAS);
    R(3) = R(29) + CL_FACE_VIS;
    gm_set_u32(sp + 24, R(31));
    FU(0) = ld64(base, sp + 24);
    FS(1, F(0) - F(1));
    BL(0x800A4584u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    LFS(1, F_0_CL);
    R(3) = R(29) + CL_FACE_VIS; BL(0x800A4590u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x800A45B0: (by use) a wink */
static void cl_wink(GM_CTX) {
    I2_FN(0x800A45B0u);
    const gptr sp = gm_frame_sp;
    R(4) = STR_WINK;
    NV_R(31, R(3));
    R(3) = R(3) + CL_RES; BL(0x800A45D0u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(31) + CL_FACE_RES, R(3));
    R(4) = R(31) + CL_MDL;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + CL_FACE_PAT; R(7) = 1; BL(0x800A45F0u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(3) = R(31) + CL_MDL; R(4) = R(31) + CL_FACE_PAT; VCALL(0x800A4608u, R(31), CL_MDL, VT_M3_SET_ANM);
    LFS(1, F_0_CL);
    R(3) = R(31) + CL_FACE_PAT; R(4) = 0; BL(0x800A4618u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, F_1_CL);
    R(3) = R(31) + CL_FACE_PAT; R(4) = 0; BL(0x800A4628u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(0) = 1;
    gm_set_u8(R(31) + CL_WINK, (uint8_t)R(0));
}

/* 0x800A4650: (by use) a wink now and then */
static void cl_playFace(GM_CTX) {
    I2_FN(0x800A4650u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + CL_WINK_TIMER);
    if (CMPS(R(4), 0) > 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + CL_WINK_TIMER, R(0));
    }
    R(4) = gm_u8(R(3) + CL_WINK);
    if (CMPS(R(4), 0) == 0 && (R(0) = gm_u32(R(3) + CL_WINK_TIMER), CMPS(R(0), 0) == 0)) {
        R(3) = R(31); VCALL(0x800A46A4u, R(31), CL_VTABLE, VT_CL_WINK);
    } else if (CMPS(R(4), 0) != 0) {
        R(4) = 0; R(3) = R(3) + CL_FACE_PAT; BL(0x800A46BCu, hle_isEntryAnimationDone__Q23m3d11anmTexPat_cFv);
        if (CMPS(R(3), 0) != 0 ||
            (R(3) = R(31) + CL_FACE_PAT, R(4) = 0, BL(0x800A46D0u, hle_getUpdateRateForEntry__Q23m3d11anmTexPat_cFv), LFS(0, F_0_CL), FEQ(F(0), F(1)))) {
            R(3) = R(31); R(4) = 0; VCALL(0x800A46F4u, R(31), CL_VTABLE, VT_CL_SET_FACE);
            R(3) = 300; BL(0x800A46FCu, hle_rndInt__8dGameComFUl);
            R(3) = R(3) + 3;
            R(0) = 0;
            gm_set_u32(R(31) + CL_WINK_TIMER, R(3));
            gm_set_u8(R(31) + CL_WINK, (uint8_t)R(0));
        }
    }
    R(3) = R(31) + CL_FACE_PAT; VCALL(0x800A4720u, R(31), CL_FACE_PAT, VT_BA_PLAY);
}

/* 0x800A4740: (by use) "hit" */
static void cl_setHitAnm(GM_CTX) {
    I2_FN(0x800A4740u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    EB_ANM(R(31), CL, sp + 8, STR_HIT, 1, F_0_CL, F_1_CL, 0x800A4760u, 0x800A4778u, 0x800A4788u, 0x800A4794u);
}

/* 0x800A47B0: (by use) "getin" */
static void cl_setGetinAnm(GM_CTX) {
    I2_FN(0x800A47B0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    EB_ANM(R(31), CL, sp + 8, STR_GETIN, 1, F_0_CL, F_1_CL, 0x800A47D0u, 0x800A47E8u, 0x800A47F8u, 0x800A4804u);
}

/* 0x800A4820: (by use) the frames to the next fire: at random, by the life left */
static void cl_fireWait(GM_CTX) {
    I2_FN(0x800A4820u);
    const gptr sp = gm_frame_sp;
    VCALL(0x800A4844u, R(3), CL_VTABLE, VT_CL_GET_JR);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + JR_LIFE);
    NV_R(30, 1);
    VCALL(0x800A4860u, R(3), 0, VT_LF_IS_NON_DAMAGE);
    if (CMPS(R(3), 0) == 0 &&
        (R(3) = gm_u32(R(31) + JR_LIFE), VCALL(0x800A487Cu, R(3), 0, VT_LF_IS_ONE_DAMAGE), CMPS(R(3), 0) == 0)) {
        NV_R(30, 0);
    }
    if (CMPS(R(30), 0) == 0) {
        NV_R(31, CL_PARAM);
        LFS(1, R(31) + CP_LAST_FIRE_RND);
        BL(0x800A48E4u, __cvt_fp2unsigned_802DCC4C);
        BL(0x800A48E8u, hle_rndInt__8dGameComFUl);
        R(0) = BIAS_HI;
        gm_set_u32(sp + 28, R(3));
        FU(2) = ld64(base, D_UINT_BIAS_CL);
        gm_set_u32(sp + 24, R(0));
        LFS(0, R(31) + CP_LAST_FIRE_WAIT);
        FU(1) = ld64(base, sp + 24);
        FS(1, F(1) - F(2));
        FS(0, F(0) + F(1));
        FCTIWZ(0, 0);
        st64(base, sp + 32, FU(0));
        R(3) = gm_u32(sp + 36);
    } else {
        NV_R(31, CL_PARAM);
        LFS(1, R(31) + CP_FIRE_RND);
        BL(0x800A48A0u, __cvt_fp2unsigned_802DCC4C);
        BL(0x800A48A4u, hle_rndInt__8dGameComFUl);
        R(0) = BIAS_HI;
        gm_set_u32(sp + 12, R(3));
        FU(2) = ld64(base, D_UINT_BIAS_CL);
        gm_set_u32(sp + 8, R(0));
        LFS(0, R(31) + CP_FIRE_WAIT);
        FU(1) = ld64(base, sp + 8);
        FS(1, F(1) - F(2));
        FS(0, F(0) + F(1));
        FCTIWZ(0, 0);
        st64(base, sp + 16, FU(0));
        R(3) = gm_u32(sp + 20);
    }
}

/* 0x800A4930: (by use) on to Move */
static void cl_startMove(GM_CTX) {
    I2_FN(0x800A4930u);
    NV_R(31, R(3));
    VCALL(0x800A4954u, R(3), CL_VTABLE, VT_CL_FIRE_WAIT);
    gm_set_u32(R(31) + CL_FIRE_TIMER, R(3));
    R(3) = R(31); R(4) = CL_STATE_MOVE; VCALL(0x800A4974u, R(31), CL_VTABLE, VT_CL_CHANGE_STATE);
}

/* 0x800A4990: (by use) Wm_jr_playerspin */
static void cl_startSpinEffect(GM_CTX) {
    I2_FN(0x800A4990u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    COPYF(0, sp + 28, R(3) + CL_POS, 3);
    VCALL(0x800A49CCu, R(3), CL_VTABLE, VT_CL_SPIN_EF_SIZE);
    R(0) = 0;
    STFS(sp + 16, 1);
    R(3) = R(31);
    STFS(sp + 20, 1);
    STFS(sp + 24, 1);
    gm_set_u16(sp + 8, (uint16_t)R(0));
    gm_set_u16(sp + 10, (uint16_t)R(0));
    R(0) = (uint32_t)(int32_t)gm_s16(R(31) + CL_ANGLE_Z);
    gm_set_u16(sp + 12, (uint16_t)R(0));
    BL(0x800A49F4u, hle_fn_800A4AC0);
    R(0) = gm_u32(R(31) + CL_SPIN_EF_NO);
    R(4) = STR_JR_PLAYERSPIN;
    R(6) = sp + 28;
    R(0) = (uint32_t)((int32_t)R(0) * EF_SIZE);
    R(7) = sp + 8;
    R(8) = sp + 16; R(5) = 0; R(3) = R(31) + R(0); R(3) = R(3) + CL_SPIN_EFS; VCALL(0x800A4A28u, R(3), 0, VT_EF_CREATE_EFFECT);
    R(3) = R(31); VCALL(0x800A4A3Cu, R(31), CL_VTABLE, VT_CL_SPIN_EF_INTERVAL);
    R(0) = gm_u32(R(31) + CL_SPIN_EF_NO);
    R(4) = R(3) & 0xFFFFu;
    R(5) = 3;
    R(0) = (uint32_t)((int32_t)R(0) * EF_SIZE);
    R(3) = R(31) + R(0); R(3) = R(3) + CL_SPIN_EFS; VCALL(0x800A4A60u, R(3), 0, VT_EF_SET_EMIT_INTERVAL);
}

/* 0x800A4A80: (by use) 1 */
static void cl_spinEfSize(GM_CTX) {
    LFS(1, F_1_CL);
}

/* 0x800A4A90: (by use) 15 - rnd(3) */
static void cl_spinEfInterval(GM_CTX) {
    I2_FN(0x800A4A90u);
    R(3) = 3; BL(0x800A4AA4u, hle_rndInt__8dGameComFUl);
    SUBFIC(3, 3, 15);
}

/* 0x800A4AC0: (by use) the spin effect ends, the other one is next */
static void cl_endSpinEffect(GM_CTX) {
    I2_FN(0x800A4AC0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + CL_SPIN_EF_NO);
    R(0) = (uint32_t)((int32_t)R(0) * EF_SIZE);
    R(3) = R(3) + R(0); R(3) = R(3) + CL_SPIN_EFS; VCALL(0x800A4AF0u, R(3), 0, VT_EF_KILL);
    R(3) = gm_u32(R(31) + CL_SPIN_EF_NO);
    R(0) = R(3) + 1;
    R(3) = R(0) >> 31;
    R(0) = R(0) & 0x1u;
    R(0) = R(0) ^ R(3);
    R(0) = R(0) - R(3);
    gm_set_u32(R(31) + CL_SPIN_EF_NO, R(0));
}

/* 0x800A4B20: (by use) the spin effects stay at its place */
static void cl_followSpinEffect(GM_CTX) {
    I2_FN(0x800A4B20u);
    const gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    COPYF(0, sp + 28, R(3) + CL_POS, 3);
    VCALL(0x800A4B64u, R(3), CL_VTABLE, VT_CL_SPIN_EF_SIZE);
    R(0) = 0;
    STFS(sp + 16, 1);
    NV_R(31, R(29) + CL_SPIN_EFS);
    NV_R(30, 0);
    STFS(sp + 20, 1);
    STFS(sp + 24, 1);
    gm_set_u16(sp + 8, (uint16_t)R(0));
    gm_set_u16(sp + 10, (uint16_t)R(0));
    R(0) = (uint32_t)(int32_t)gm_s16(R(29) + CL_ANGLE_Z);
    gm_set_u16(sp + 12, (uint16_t)R(0));
    for (;;) {
        R(3) = R(31); R(4) = sp + 28; R(5) = sp + 8; R(6) = sp + 16; VCALL(0x800A4BACu, R(31), 0, VT_EF_FOLLOW);
        R(3) = R(29); VCALL(0x800A4BC0u, R(29), CL_VTABLE, VT_CL_SPIN_EF_INTERVAL);
        R(4) = R(3) & 0xFFFFu; R(3) = R(31); R(5) = 3; VCALL(0x800A4BDCu, R(31), 0, VT_EF_SET_EMIT_INTERVAL);
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + EF_LV_276);
        if (CMPS(R(30), 2) >= 0) return;
        GM_LOOP();
    }
}

/* 0x800A4C10: (by use) can the player in it spin */
static void cl_canSpin(GM_CTX) {
    R(0) = gm_u32(R(3) + CL_SPIN_WAIT);
    R(4) = 0;
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(R(3) + CL_STUN);
        if (CMPS(R(0), 0) == 0) {
            R(4) = 1;
        }
    }
    R(3) = R(4);
}

/* 0x800A4C40: (by use) a hit from Bowser Jr.: the side, the kind; FumiHit */
static void cl_hit(GM_CTX) {
    I2_FN(0x800A4C40u);
    const gptr sp = gm_frame_sp;
    FU(3) = ld64(base, D_INT_BIAS);
    R(6) = EN_MUKI;
    R(6) = gm_u8(R(6) + R(4));
    R(0) = BIAS_HI;
    gm_set_u32(sp + 16, R(0));
    R(6) = (uint32_t)(int32_t)(int8_t)R(6);
    LFS(0, F_4096);
    R(6) = R(6) ^ SIGN_BIT;
    gm_set_u32(sp + 20, R(6));
    LFS(2, F_1_5_CL);
    R(4) = CL_STATE_FUMI_HIT;
    FU(1) = ld64(base, sp + 16);
    gm_set_u32(sp + 12, R(6));
    FS(1, F(1) - F(3));
    gm_set_u32(sp + 8, R(0));
    FS(4, F(1) * F(0));
    FU(0) = ld64(base, sp + 8);
    gm_set_u32(R(3) + CL_HIT_KIND, R(5));
    FS(1, F(0) - F(3));
    FCTIWZ(0, 4);
    st64(base, sp + 24, FU(0));
    FS(0, F(2) * F(1));
    R(0) = gm_u32(sp + 28);
    STFS(R(3) + CL_SPEED, 0);
    gm_set_u16(R(3) + CL_SPIN, (uint16_t)R(0));
    VCALL(0x800A4CC8u, R(3), CL_VTABLE, VT_CL_CHANGE_STATE);
}

/* 0x800A4CE0: (by use) the damage colours */
static void cl_startHitClr(GM_CTX) {
    I2_FN(0x800A4CE0u);
    const gptr sp = gm_frame_sp;
    R(4) = STR_DAMAGE;
    NV_R(31, R(3));
    R(3) = R(3) + CL_RES; BL(0x800A4D00u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + CL_HIT_CLR;
    R(4) = R(31) + CL_MDL;
    R(5) = sp + 8; R(6) = 0; R(7) = 0; BL(0x800A4D1Cu, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
    R(3) = R(31) + CL_MDL; R(4) = R(31) + CL_HIT_CLR; VCALL(0x800A4D34u, R(31), CL_MDL, VT_M3_SET_ANM);
    LFS(1, F_1_CL);
    R(3) = R(31) + CL_HIT_CLR; R(4) = 0; BL(0x800A4D44u, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
}

/* 0x800A4D60: (by use) the damage colours end */
static void cl_stopHitClr(GM_CTX) {
    R(4) = 0;
    R(3) = R(3) + CL_HIT_CLR;
    fn_80166110(ctx, base);
}

/* 0x800A4D70: (by use) which player is nearest */
static void cl_findRider(GM_CTX) {
    I2_FN(0x800A4D70u);
    const gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(31, R(3));
    LFS(1, R(3) + CL_POS_Y);
    LFS(0, R(3) + CL_POS);
    R(3) = sp + 16;
    STFS(sp + 8, 0);
    STFS(sp + 12, 1);
    BL(0x800A4DA0u, hle_fn_80064790);
    if (CMPS(R(3), 0) == 0) {
        R(0) = (uint32_t)-1;
        gm_set_u32(R(31) + CL_RIDER, R(0));
    } else {
        VCALL(0x800A4DC4u, R(3), 96, 108);
        R(0) = gm_u8(R(3));
        R(0) = (uint32_t)(int32_t)(int8_t)R(0);
        gm_set_u32(R(31) + CL_RIDER, R(0));
    }
}

/* 0x800A4DF0: (by use) the direction of that player */
static void cl_riderSide(GM_CTX) {
    I2_FN(0x800A4DF0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + CL_RIDER);
    if (CMPS(R(0), 0) < 0) {
        R(3) = 0;
    } else {
        R(3) = R(0); BL(0x800A4E20u, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
        } else {
            LFS(1, R(31) + CL_POS);
            LFS(0, R(3) + AC_POS);
            if (!FLT(F(1), F(0))) {
                R(3) = 1;
            } else {
                R(3) = 0;
            }
        }
    }
}

/* 0x800A4E60: (by use) between the two sides */
static void cl_isInside(GM_CTX) {
    LFS(0, R(3) + CL_LEFT_X);
    R(0) = 0;
    LFS(1, R(3) + CL_POS);
    if (FLT(F(0), F(1))) {
        LFS(0, R(3) + CL_RIGHT_X);
        if (FLT(F(1), F(0))) {
            R(0) = 1;
        }
    }
    R(3) = R(0);
}

/* 0x800A4E90: (by use) a player drives it: up, down, the sides, the spin */
static void cl_control(GM_CTX) {
    I2_FN(0x800A4E90u);
    const gptr sp = gm_frame_sp;
    R(6) = BIAS_HI;
    R(5) = CL_PARAM;
    R(0) = 0;
    LFS(31, R(5) + CP_RIDE_SPEED);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + CL_SPIN_WAIT);
    gm_set_u32(sp + 24, R(6));
    gm_set_u32(sp + 32, R(6));
    gm_set_u8(R(3) + CL_SPIN_NOW, (uint8_t)R(0));
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + CL_SPIN_WAIT, R(0));
    }
    R(3) = R(31); BL(0x800A4EE8u, hle_fn_800A4C10);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(31) + CL_IN_SPIN);
        gm_set_u8(R(31) + CL_SPIN_NOW, (uint8_t)R(0));
    }
    R(0) = gm_u8(R(31) + CL_IN_UP);
    if (CMPS(R(0), 0) != 0 && (LFS(1, R(31) + CL_SPEED_Y), LFS(0, F_1_5_CL), FLT(F(1), F(0)))) {
        R(4) = CL_PARAM;
        R(3) = R(31);
        LFS(1, R(4) + CP_RIDE_ACCEL_Y);
        VCALL(0x800A4F34u, R(31), CL_VTABLE, VT_CL_ACCEL_Y);
    }
    R(0) = gm_u8(R(31) + CL_IN_DOWN);
    if (CMPS(R(0), 0) != 0 && (LFS(1, R(31) + CL_SPEED_Y), LFS(0, F_M1_5), FGT(F(1), F(0)))) {
        R(4) = CL_PARAM;
        R(3) = R(31);
        LFS(0, R(4) + CP_RIDE_ACCEL_Y);
        FNEG(1, 0);
        VCALL(0x800A4F74u, R(31), CL_VTABLE, VT_CL_ACCEL_Y);
    }
    R(0) = gm_u8(R(31) + CL_SPIN_NOW);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u8(R(31) + CL_IN_LEFT);
        R(3) = CL_PARAM;
        LFS(3, R(3) + CP_RIDE_ACCEL_X);
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u8(R(31) + CL_IN_RIGHT);
            if (CMPS(R(0), 0) != 0) {
                R(3) = (uint32_t)(int32_t)gm_s16(R(31) + CL_TILT);
                R(0) = 0x2000u;
                R(0) = R(0) ^ SIGN_BIT;
                gm_set_u32(sp + 28, R(0));
                R(0) = R(3) - 512;
                R(3) = 0;
                R(0) = R(0) ^ SIGN_BIT;
                gm_set_u32(sp + 36, R(0));
                FU(2) = ld64(base, D_INT_BIAS);
                FU(1) = ld64(base, sp + 24);
                FU(0) = ld64(base, sp + 32);
                FS(1, F(1) - F(2));
                gm_set_u8(R(31) + CL_DIRECTION, (uint8_t)R(3));
                FS(0, F(0) - F(2));
                if (FGT(F(0), F(1))) {
                    FMR(0, 1);
                }
                FCTIWZ(2, 0);
                LFS(1, R(31) + CL_SPEED_MAX);
                LFS(0, F_0_CL);
                st64(base, sp + 40, FU(2));
                R(0) = gm_u32(sp + 44);
                gm_set_u16(R(31) + CL_TILT, (uint16_t)R(0));
                if (!FGT(F(1), F(0))) {
                    LFS(0, R(31) + CL_ACCEL_X);
                    FS(1, F(0) - F(3));
                } else {
                    LFS(0, R(31) + CL_ACCEL_X);
                    FS(1, F(0) + F(3));
                }
                FMR(2, 31);
                R(3) = R(31); R(4) = 0; VCALL(0x800A5198u, R(31), CL_VTABLE, VT_CL_ACCEL_X);
            }
        } else {
            R(3) = (uint32_t)(int32_t)gm_s16(R(31) + CL_TILT);
            R(0) = 0xFFFFE000u;
            R(0) = R(0) ^ SIGN_BIT;
            gm_set_u32(sp + 28, R(0));
            R(0) = R(3) + 512;
            R(3) = 1;
            R(0) = R(0) ^ SIGN_BIT;
            gm_set_u32(sp + 36, R(0));
            FU(2) = ld64(base, D_INT_BIAS);
            FU(1) = ld64(base, sp + 24);
            FU(0) = ld64(base, sp + 32);
            FS(1, F(1) - F(2));
            gm_set_u8(R(31) + CL_DIRECTION, (uint8_t)R(3));
            FS(0, F(0) - F(2));
            if (FLT(F(0), F(1))) {
                FMR(0, 1);
            }
            FCTIWZ(2, 0);
            LFS(1, R(31) + CL_SPEED_MAX);
            LFS(0, F_0_CL);
            st64(base, sp + 40, FU(2));
            R(0) = gm_u32(sp + 44);
            gm_set_u16(R(31) + CL_TILT, (uint16_t)R(0));
            if (!FLT(F(1), F(0))) {
                LFS(0, R(31) + CL_ACCEL_X);
                FS(1, F(0) - F(3));
            } else {
                LFS(0, R(31) + CL_ACCEL_X);
                FS(1, F(0) + F(3));
            }
            FMR(2, 31);
            R(3) = R(31); R(4) = 1; VCALL(0x800A50F4u, R(31), CL_VTABLE, VT_CL_ACCEL_X);
        }
    } else {
        R(3) = R(31); VCALL(0x800A4F94u, R(31), CL_VTABLE, VT_CL_MOVE_SOUND);
        R(0) = 25;
        gm_set_u32(R(31) + CL_SPIN_WAIT, R(0));
        LFS(0, F_0_CL);
        FILLF(sp + 8, 0, 3);
        R(0) = gm_u8(R(31) + CL_IN_LEFT);
        if (CMPS(R(0), 0) != 0) {
            LFS(0, F_M1_CL);
            STFS(sp + 8, 0);
        } else {
            R(0) = gm_u8(R(31) + CL_IN_RIGHT);
            if (CMPS(R(0), 0) == 0) {
                LFS(0, F_1_CL);
                STFS(sp + 12, 0);
            } else {
                LFS(0, F_1_CL);
                STFS(sp + 8, 0);
            }
        }
        R(0) = gm_u8(R(31) + CL_IN_UP);
        if (CMPS(R(0), 0) != 0) {
            LFS(0, F_1_CL);
            STFS(sp + 12, 0);
        } else {
            R(0) = gm_u8(R(31) + CL_IN_DOWN);
            if (CMPS(R(0), 0) != 0) {
                LFS(0, F_M1_CL);
                STFS(sp + 12, 0);
            }
        }
        R(3) = sp + 8; BL(0x800A5018u, hle_fn_80170980);
        R(3) = CL_PARAM;
        LFS(0, R(3) + CP_PROP_MAX);
        STFS(R(31) + CL_PROP_SPEED, 0);
        LFS(1, R(3) + CP_120);
        LFS(0, sp + 12);
        FS(0, F(0) * F(1));
        STFS(R(31) + CL_SPEED_Y, 0);
        LFS(0, sp + 8);
        FS(0, F(0) * F(1));
        STFS(R(31) + CL_SPEED, 0);
    }
    R(3) = R(31); BL(0x800A51A0u, hle_fn_800A5210);
}

/* 0x800A51C0: (by use) its sound while it moves */
static void cl_moveSound(GM_CTX) {
    I2_FN(0x800A51C0u);
    const gptr sp = gm_frame_sp;
    R(4) = R(3);
    R(3) = sp + 8;
    R(4) = R(4) + CL_POS;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    BL(0x800A51E4u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(31);
    R(5) = sp + 8; R(4) = SE_CLOWN_MOVE; R(6) = 0; BL(0x800A51F8u, hle_startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul);
}

/* 0x800A5210: (by use) the spin attack: faster, slower, back */
static void cl_spin(GM_CTX) {
    I2_FN(0x800A5210u);
    const gptr sp = gm_frame_sp;
    R(4) = BIAS_HI;
    R(5) = 0;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + CL_SPIN_NOW);
    gm_set_u32(sp + 8, R(4));
    gm_set_u32(sp + 16, R(4));
    gm_set_u8(R(3) + CL_NO_SPIN, (uint8_t)R(5));
    if (CMPS(R(0), 0) != 0) {
        R(4) = 30;
        R(0) = 1;
        gm_set_u32(R(3) + CL_SPIN_STEP, R(5));
        gm_set_u32(R(3) + CL_SPIN_TIMER, R(4));
        gm_set_u32(R(3) + CL_SPINNING, R(0));
        BL(0x800A5264u, hle_fn_800A4990);
    }
    R(5) = gm_u32(R(31) + CL_SPIN_STEP);
    if (CMPS(R(5), 0) == 0) {
        R(0) = gm_u8(R(31) + CL_DIRECTION);
        R(3) = EN_MUKI;
        R(4) = gm_u32(R(31) + CL_SPIN_TIMER);
        R(0) = gm_u8(R(3) + R(0));
        ADDIC(4, 4, (uint32_t)-1);
        FU(2) = ld64(base, D_INT_BIAS);
        R(0) = (uint32_t)(int32_t)(int8_t)R(0);
        LFS(0, F_8192);
        R(0) = R(0) ^ SIGN_BIT;
        gm_set_u32(sp + 12, R(0));
        R(3) = gm_u16(R(31) + CL_SPIN);
        FU(1) = ld64(base, sp + 8);
        R(0) = (uint32_t)(int32_t)(int16_t)R(3);
        R(3) = (uint32_t)(int32_t)gm_s16(R(31) + CL_ANGLE_Y);
        FS(1, F(1) - F(2));
        gm_set_u32(R(31) + CL_SPIN_TIMER, R(4));
        R(0) = R(3) + R(0);
        gm_set_u16(R(31) + CL_ANGLE_Y, (uint16_t)R(0));
        FS(0, F(1) * F(0));
        FCTIWZ(0, 0);
        st64(base, sp + 24, FU(0));
        R(0) = gm_u32(sp + 28);
        gm_set_u16(R(31) + CL_SPIN, (uint16_t)R(0));
        if (CMPS(R(4), 0) <= 0) {
            R(0) = R(5) + 1;
            gm_set_u32(R(31) + CL_SPIN_STEP, R(0));
        }
    } else if (CMPS(R(5), 1) != 0) {
        R(3) = 1;
        R(0) = 0;
        gm_set_u8(R(31) + CL_NO_SPIN, (uint8_t)R(3));
        gm_set_u32(R(31) + CL_SPINNING, R(0));
    } else {
        R(0) = (uint32_t)(int32_t)gm_s16(R(31) + CL_SPIN);
        FU(3) = ld64(base, D_INT_BIAS);
        R(0) = R(0) ^ SIGN_BIT;
        gm_set_u32(sp + 20, R(0));
        LFS(1, F_0_9_CL);
        FU(2) = ld64(base, sp + 16);
        LFS(0, F_0_CL);
        FS(2, F(2) - F(3));
        FS(1, F(2) * F(1));
        FCTIWZ(1, 1);
        st64(base, sp + 24, FU(1));
        R(0) = gm_u32(sp + 28);
        gm_set_u16(R(31) + CL_SPIN, (uint16_t)R(0));
        R(0) = (uint32_t)(int32_t)(int16_t)R(0);
        R(0) = R(0) ^ SIGN_BIT;
        gm_set_u32(sp + 12, R(0));
        FU(1) = ld64(base, sp + 8);
        FS(31, F(1) - F(3));
        if (!FGT(F(31), F(0))) {
            FNEG(31, 31);
        }
        R(3) = R(31); VCALL(0x800A5358u, R(31), CL_VTABLE, VT_CL_TURN_SPEED);
        R(0) = (uint32_t)(int32_t)(int16_t)R(3);
        FU(1) = ld64(base, D_INT_BIAS);
        R(0) = R(0) ^ SIGN_BIT;
        gm_set_u32(sp + 20, R(0));
        FU(0) = ld64(base, sp + 16);
        FS(3, F(0) - F(1));
        if (FLT(F(3), F(31))) {
            FMR(3, 31);
        }
        R(0) = (uint32_t)(int32_t)gm_s16(R(31) + CL_SPIN);
        FU(2) = ld64(base, D_INT_BIAS);
        R(0) = R(0) ^ SIGN_BIT;
        gm_set_u32(sp + 12, R(0));
        LFS(0, F_0_CL);
        FU(1) = ld64(base, sp + 8);
        FS(1, F(1) - F(2));
        if (!FGT(F(1), F(0))) {
            LFS(0, F_M1_CL);
        } else {
            LFS(0, F_1_CL);
        }
        FS(0, F(0) * F(3));
        R(3) = R(31);
        FCTIWZ(0, 0);
        st64(base, sp + 24, FU(0));
        R(0) = gm_u32(sp + 28);
        gm_set_u16(R(31) + CL_SPIN, (uint16_t)R(0));
        VCALL(0x800A53D4u, R(31), CL_VTABLE, VT_CL_ANGLE_TO);
        R(0) = (uint32_t)(int32_t)gm_s16(R(31) + CL_SPIN);
        if (CMPS(R(0), 2816) <= 0) {
            R(3) = gm_u32(R(31) + CL_SPIN_STEP);
            R(0) = R(3) + 1;
            gm_set_u32(R(31) + CL_SPIN_STEP, R(0));
        }
    }
    R(3) = R(31); BL(0x800A5408u, hle_fn_800A4B20);
}

/* 0x800A5430: (by use) 512 */
static void cl_turnSpeed(GM_CTX) {
    R(3) = 512;
}

/* 0x800A5440: (by use) the spin ends */
static void cl_endSpin(GM_CTX) {
    R(4) = 2;
    R(0) = 0;
    gm_set_u32(R(3) + CL_SPIN_STEP, R(4));
    gm_set_u32(R(3) + CL_SPINNING, R(0));
    hle_fn_800A4AC0(ctx, base);
}

/* 0x800A5460: (by use) Wm_jr_breaksmoke at the propeller */
static void cl_smoke(GM_CTX) {
    I2_FN(0x800A5460u);
    const gptr sp = gm_frame_sp;
    LFS(0, F_0_75_CL);
    FMR(31, 1);
    NV_R(31, R(3));
    if (!FLT(F(1), F(0))) return;
    R(5) = sp + 56; R(4) = 0; R(3) = R(3) + CL_MDL; BL(0x800A549Cu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(0, sp + 60);
    R(3) = sp + 44;
    LFS(1, sp + 76);
    LFS(2, sp + 92);
    STFS(sp + 20, 0);
    STFS(sp + 24, 1);
    STFS(sp + 28, 2);
    STFS(sp + 44, 0);
    STFS(sp + 48, 1);
    STFS(sp + 52, 2);
    BL(0x800A54C8u, hle_fn_80170980);
    R(3) = R(31); VCALL(0x800A54DCu, R(31), CL_VTABLE, VT_CL_SMOKE_DOWN);
    LFS(2, F_0_75_CL);
    LFS(8, sp + 52);
    R(3) = R(31) + CL_SMOKE_EF;
    FS(0, F(2) - F(31));
    LFS(7, sp + 48);
    FS(9, F(2) * F(1));
    LFS(6, sp + 44);
    LFS(5, R(31) + CL_POS_Z);
    R(4) = STR_CL_BREAKSMOKE;
    FS(2, F(0) / F(2));
    LFS(1, F_0_100000009);
    LFS(4, R(31) + CL_POS_Y);
    R(6) = sp + 32;
    LFS(3, R(31) + CL_POS);
    R(5) = 0;
    FS(8, F(8) * F(9));
    LFS(0, F_0_05);
    FS(7, F(7) * F(9));
    R(7) = 0;
    FS(6, F(6) * F(9));
    STFS(sp + 16, 8);
    FS(5, F(5) + F(8));
    STFS(sp + 8, 6);
    FS(4, F(4) + F(7));
    R(8) = 0;
    FS(3, F(3) + F(6));
    STFS(sp + 40, 5);
    FS(1, F(1) * F(2));
    STFS(sp + 32, 3);
    STFS(sp + 36, 4);
    FS(31, F(0) + F(1));
    STFS(sp + 12, 7);
    VCALL(0x800A5570u, R(31), CL_SMOKE_EF, VT_EF_CREATE_EFFECT);
    FMR(1, 31);
    R(3) = R(31) + CL_SMOKE_EF; R(4) = 3; VCALL(0x800A558Cu, R(31), CL_SMOKE_EF, VT_EF_SET_EMIT_RATIO);
}

/* 0x800A55B0: (by use) 16 */
static void cl_smokeDown(GM_CTX) {
    LFS(1, F_16_CL);
}

/* 0x800A55C0: dEnJrClownBase_c::initializeState_DemoWait */
static void cl_initializeState_DemoWait(GM_CTX) {
    I2_FN(0x800A55C0u);
    R(4) = 3;
    NV_R(31, R(3));
    VCALL(0x800A55E8u, R(3), CL_VTABLE, VT_CL_SET_FACE);
    LFS(0, F_M32);
    STFS(R(31) + CL_POS_Z, 0);
}

/* 0x800A5610: dEnJrClownBase_c::finalizeState_DemoWait */
static void cl_finalizeState_DemoWait(GM_CTX) {
    LFS(0, F_3064);
    STFS(R(3) + CL_POS_Z, 0);
}

/* 0x800A5620: dEnJrClownBase_c::executeState_DemoWait */
static void cl_executeState_DemoWait(GM_CTX) {
    I2_FN(0x800A5620u);
    NV_R(31, R(3));
    BL(0x800A5638u, hle_HandleYSpeed);
    R(3) = R(31); BL(0x800A5640u, hle_doSpriteMovement);
    R(3) = R(31) + CL_BC; BL(0x800A5648u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, F_0_CL);
        STFS(R(31) + CL_SPEED_Y, 0);
    }
}

/* 0x800A5670: dEnJrClownBase_c::initializeState_DemoAwake */
static void cl_initializeState_DemoAwake(GM_CTX) {
    I2_FN(0x800A5670u);
    R(4) = 1;
    NV_R(31, R(3));
    R(3) = gm_u32(SNDSCENEMGR_P); BL(0x800A5690u, hle_fn_8019bd90__11SndSceneMgrFi);
    R(3) = R(31); R(4) = 0; VCALL(0x800A56A8u, R(31), CL_VTABLE, VT_CL_SET_FACE);
}

/* 0x800A56C0: dEnJrClownBase_c::finalizeState_DemoAwake */
static void cl_finalizeState_DemoAwake(GM_CTX) {
    LFS(0, F_3064);
    STFS(R(3) + CL_POS_Z, 0);
}

/* 0x800A56D0: dEnJrClownBase_c::executeState_DemoAwake */
static void cl_executeState_DemoAwake(GM_CTX) {
    I2_FN(0x800A56D0u);
    NV_R(31, R(3));
    VCALL(0x800A56FCu, R(3), CL_VTABLE, VT_CL_TURN_PROP);
    R(3) = R(31); VCALL(0x800A5710u, R(31), CL_VTABLE, VT_CL_CALC_TILT);
    R(3) = R(31); BL(0x800A5718u, hle_HandleXSpeed);
    R(3) = R(31); BL(0x800A5720u, hle_HandleYSpeed);
    R(3) = R(31); BL(0x800A5728u, hle_doSpriteMovement);
    R(3) = R(31); VCALL(0x800A573Cu, R(31), CL_VTABLE, VT_CL_FALL_ACCEL_STEP);
    FMR(31, 1);
    R(3) = R(31); VCALL(0x800A5754u, R(31), CL_VTABLE, VT_CL_FALL_ACCEL);
    FMR(2, 31);
    R(3) = R(31) + CL_ACCEL_Y; BL(0x800A5760u, hle_fn_8015F470);
    R(3) = R(31); VCALL(0x800A5774u, R(31), CL_VTABLE, VT_CL_SIDE_ACCEL_STEP);
    FMR(31, 1);
    R(3) = R(31); VCALL(0x800A578Cu, R(31), CL_VTABLE, VT_CL_SIDE_ACCEL);
    FMR(2, 31);
    R(3) = R(31) + CL_ACCEL_X; BL(0x800A5798u, hle_fn_8015F470);
    R(3) = R(31); VCALL(0x800A57ACu, R(31), CL_VTABLE, VT_CL_DAMP);
    R(3) = R(31) + CL_BC; BL(0x800A57B4u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31); R(4) = CL_STATE_MOVE; VCALL(0x800A57D8u, R(31), CL_VTABLE, VT_CL_CHANGE_STATE);
    }
    R(3) = R(31) + CL_BC; R(4) = 0; BL(0x800A57E4u, hle_checkHead__5dBc_cFUl);
    if (CMPS(R(3), 0) != 0 && (LFS(1, R(31) + CL_SPEED_Y), LFS(0, F_0_CL), FGT(F(1), F(0)))) {
        STFS(R(31) + CL_SPEED_Y, 0);
    }
    R(3) = R(31) + CL_BC; R(4) = 0; BL(0x800A580Cu, hle_checkWall__5dBc_cFPf);
    R(3) = R(31); VCALL(0x800A5820u, R(31), CL_VTABLE, VT_CL_TURN_SPEED);
    R(0) = R(3);
    R(3) = R(31); R(4) = (uint32_t)(int32_t)(int16_t)R(0); BL(0x800A5830u, hle_fn_800A4480);
}

/* 0x800A5850: (by use) -0.185 */
static void cl_fallAccel(GM_CTX) {
    LFS(1, F_M0_185);
}

/* 0x800A5860: (by use) 0.01 */
static void cl_fallAccelStep(GM_CTX) {
    LFS(1, F_0_01);
}

/* 0x800A5870: (by use) 0 */
static void cl_sideAccel(GM_CTX) {
    LFS(1, F_0_CL);
}

/* 0x800A5880: (by use) 0.1 */
static void cl_sideAccelStep(GM_CTX) {
    LFS(1, F_0_1_CL);
}

/* 0x800A5890: dEnJrClownBase_c::initializeState_Move */
static void cl_initializeState_Move(GM_CTX) {
    LFS(0, F_0_CL);
    STFS(R(3) + CL_ACCEL_X, 0);
}

/* 0x800A58A0: dEnJrClownBase_c::finalizeState_Move */
static void cl_finalizeState_Move(GM_CTX) { }

/* 0x800A58B0: dEnJrClownBase_c::executeState_Move */
static void cl_executeState_Move(GM_CTX) {
    I2_FN(0x800A58B0u);
    NV_R(31, R(3));
    VCALL(0x800A58D8u, R(3), CL_VTABLE, VT_CL_TURN_PROP);
    R(3) = R(31); VCALL(0x800A58ECu, R(31), CL_VTABLE, VT_CL_CALC_TILT);
    R(3) = R(31); BL(0x800A58F4u, hle_HandleXSpeed);
    R(3) = R(31); BL(0x800A58FCu, hle_HandleYSpeed);
    R(3) = R(31); BL(0x800A5904u, hle_doSpriteMovement);
    R(3) = R(31); VCALL(0x800A5918u, R(31), CL_VTABLE, VT_CL_FALL_ACCEL_STEP);
    FMR(31, 1);
    R(3) = R(31); VCALL(0x800A5930u, R(31), CL_VTABLE, VT_CL_FALL_ACCEL);
    FMR(2, 31);
    R(3) = R(31) + CL_ACCEL_Y; BL(0x800A593Cu, hle_fn_8015F470);
    R(3) = R(31); VCALL(0x800A5950u, R(31), CL_VTABLE, VT_CL_SIDE_ACCEL_STEP);
    FMR(31, 1);
    R(3) = R(31); VCALL(0x800A5968u, R(31), CL_VTABLE, VT_CL_SIDE_ACCEL);
    FMR(2, 31);
    R(3) = R(31) + CL_ACCEL_X; BL(0x800A5974u, hle_fn_8015F470);
    R(3) = R(31); VCALL(0x800A5988u, R(31), CL_VTABLE, VT_CL_DAMP);
    R(3) = R(31); VCALL(0x800A599Cu, R(31), CL_VTABLE, VT_CL_TURN_SPEED);
    R(0) = R(3);
    R(3) = R(31); R(4) = (uint32_t)(int32_t)(int16_t)R(0); BL(0x800A59ACu, hle_fn_800A4480);
}

/* 0x800A59D0: dEnJrClownBase_c::initializeState_Damaged */
static void cl_initializeState_Damaged(GM_CTX) { }

/* 0x800A59E0: dEnJrClownBase_c::finalizeState_Damaged */
static void cl_finalizeState_Damaged(GM_CTX) { }

/* 0x800A59F0: dEnJrClownBase_c::executeState_Damaged */
static void cl_executeState_Damaged(GM_CTX) { }

/* 0x800A5A00: dEnJrClownBase_c::initializeState_FumiHit */
static void cl_initializeState_FumiHit(GM_CTX) {
    I2_FN(0x800A5A00u);
    R(4) = 2;
    NV_R(31, R(3));
    VCALL(0x800A5A28u, R(3), CL_VTABLE, VT_CL_SET_FACE);
    R(3) = R(31); VCALL(0x800A5A3Cu, R(31), CL_VTABLE, VT_CL_START_HIT_CLR);
    LFS(1, R(31) + CL_POS);
    R(5) = 0;
    LFS(0, R(31) + CL_CENTER_X);
    R(4) = 120;
    LFS(2, F_0_CL);
    R(3) = 40;
    R(0) = 1;
    STFS(R(31) + CL_ACCEL_X, 2);
    STFS(R(31) + CL_ACCEL_Y, 2);
    gm_set_u16(R(31) + CL_TILT, (uint16_t)R(5));
    STFS(R(31) + CL_SPEED_Y, 2);
    gm_set_u32(R(31) + CL_HIT_TIMER, R(4));
    gm_set_u32(R(31) + CL_HIT_WAIT, R(3));
    gm_set_u32(R(31) + CL_STEP, R(0));
    if (!FLT(F(1), F(0))) {
        R(5) = R(0);
    }
    R(0) = gm_u32(R(31) + CL_HIT_KIND);
    gm_set_u8(R(31) + CL_DIRECTION, (uint8_t)R(5));
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31); VCALL(0x800A5ABCu, R(31), CL_VTABLE, VT_CL_GET_JR);
        R(4) = JR_STATE_FUMI_HIT_ROT; VCALL(0x800A5AD4u, R(3), JR_VTABLE, VT_JR_CHANGE_STATE);
    } else if (CMPS(R(0), 2) == 0) {
        R(3) = R(31); VCALL(0x800A5AECu, R(31), CL_VTABLE, VT_CL_GET_JR);
        R(4) = JR_STATE_DEFAULT_HIT_ROT; VCALL(0x800A5B04u, R(3), JR_VTABLE, VT_JR_CHANGE_STATE);
    } else if (CMPS(R(0), 1) == 0) {
        R(3) = R(31); VCALL(0x800A5B1Cu, R(31), CL_VTABLE, VT_CL_GET_JR);
        R(4) = JR_STATE_DEFAULT_HIT_ROT; VCALL(0x800A5B34u, R(3), JR_VTABLE, VT_JR_CHANGE_STATE);
    }
}

/* 0x800A5B50: dEnJrClownBase_c::finalizeState_FumiHit */
static void cl_finalizeState_FumiHit(GM_CTX) {
    I2_FN(0x800A5B50u);
    VCALL(0x800A5B6Cu, R(3), CL_VTABLE, VT_CL_GET_JR_2);
    R(3) = gm_u32(R(3) + JR_LIFE); VCALL(0x800A5B80u, R(3), 0, VT_LF_IS_TWO_DAMAGE);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(SNDSCENEMGR_P); R(4) = 2048; BL(0x800A5B94u, hle_fn_8019bd90__11SndSceneMgrFi);
    }
}

/* 0x800A5BB0: dEnJrClownBase_c::executeState_FumiHit */
static void cl_executeState_FumiHit(GM_CTX) {
    I2_FN(0x800A5BB0u);
    const gptr sp = gm_frame_sp;
    R(0) = BIAS_HI;
    NV_R(31, R(3));
    R(3) = R(3) + CL_MDL;
    gm_set_u32(sp + 24, R(0));
    gm_set_u32(sp + 32, R(0));
    VCALL(0x800A5BE8u, R(3), 0, VT_M3_PLAY);
    R(3) = R(31) + CL_HIT_CLR; R(4) = 0; BL(0x800A5BF4u, hle_fn_80166280);
    R(3) = R(31); VCALL(0x800A5C08u, R(31), CL_VTABLE, VT_CL_TURN_PROP);
    R(3) = R(31); VCALL(0x800A5C1Cu, R(31), CL_VTABLE, VT_CL_CALC_TILT);
    R(0) = gm_u32(R(31) + CL_STEP);
    if (CMPS(R(0), 1) == 0) {
        R(3) = R(31) + CL_ANGLE_Y; R(4) = 0; R(5) = 0x1000u; BL(0x800A5C54u, hle_SmoothRotation__FPsss);
        R(0) = gm_u32(R(31) + CL_HIT_WAIT);
        ADDIC(0, 0, (uint32_t)-1);
        gm_set_u32(R(31) + CL_HIT_WAIT, R(0));
        if (CMPS(R(0), 0) != 0) return;
        R(4) = gm_u32(R(31) + CL_STEP);
        R(3) = R(31);
        R(0) = R(4) + 1;
        gm_set_u32(R(31) + CL_STEP, R(0));
        VCALL(0x800A5C84u, R(31), CL_VTABLE, VT_CL_GET_JR);
        R(3) = gm_u32(R(3) + JR_LIFE);
        R(0) = gm_u32(R(3) + LF_LIFE);
        if (CMPS(R(0), 0) > 0) return;
        R(3) = R(31); VCALL(0x800A5CA8u, R(31), CL_VTABLE, VT_CL_GET_JR);
        R(4) = JR_STATE_DIE_FALL; VCALL(0x800A5CC0u, R(3), JR_VTABLE, VT_JR_CHANGE_STATE);
        R(3) = R(31); R(4) = CL_STATE_DIE_FALL; VCALL(0x800A5CDCu, R(31), CL_VTABLE, VT_CL_CHANGE_STATE);
    } else if (CMPS(R(0), 2) == 0) {
        R(0) = gm_u16(R(31) + CL_SPIN);
        R(3) = R(31);
        R(4) = (uint32_t)(int32_t)gm_s16(R(31) + CL_ANGLE_Y);
        R(0) = (uint32_t)(int32_t)(int16_t)R(0);
        R(0) = R(4) + R(0);
        gm_set_u16(R(31) + CL_ANGLE_Y, (uint16_t)R(0));
        BL(0x800A5CFCu, hle_doSpriteMovement);
        NV_R(29, gm_u32(R(31) + CL_0));
        R(3) = sp + 16;
        NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
        R(4) = R(31) + CL_POS; BL(0x800A5D10u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
        R(3) = R(30); R(5) = R(29); R(6) = sp + 16; R(4) = SE_CLOWN_HIT_SPIN; R(7) = 0; BL(0x800A5D28u, hle_fn_80198660);
        R(3) = gm_u32(R(31) + CL_HIT_TIMER);
        FU(1) = ld64(base, D_INT_BIAS);
        R(0) = R(3) ^ SIGN_BIT;
        gm_set_u32(sp + 28, R(0));
        LFS(2, F_45);
        FU(0) = ld64(base, sp + 24);
        FS(0, F(0) - F(1));
        if (!FEQ(F(0), F(2))) {
            R(0) = R(3) - 1;
            gm_set_u32(R(31) + CL_HIT_TIMER, R(0));
            return;
        }
        R(0) = (uint32_t)(int32_t)gm_s16(R(31) + CL_ANGLE_Y);
        if (CMPS(R(0), -24576) < 0 || CMPS(R(0), 24576) > 0) return;
        R(3) = R(31); VCALL(0x800A5D74u, R(31), CL_VTABLE, VT_CL_GET_JR);
        R(4) = JR_STATE_FUMI_HIT_ROT_DAMP; VCALL(0x800A5D8Cu, R(3), JR_VTABLE, VT_JR_CHANGE_STATE);
        R(0) = gm_u8(R(31) + CL_DIRECTION);
        R(4) = EN_MUKI;
        R(3) = gm_u32(R(31) + CL_STEP);
        R(4) = gm_u8(R(4) + R(0));
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + CL_STEP, R(0));
        R(0) = (uint32_t)(int32_t)(int8_t)R(4);
        R(0) = R(0) << 11;
        gm_set_u16(R(31) + CL_SPIN, (uint16_t)R(0));
    } else if (CMPS(R(0), 3) == 0) {
        R(0) = gm_u16(R(31) + CL_SPIN);
        R(3) = R(31);
        R(4) = (uint32_t)(int32_t)gm_s16(R(31) + CL_ANGLE_Y);
        R(0) = (uint32_t)(int32_t)(int16_t)R(0);
        R(0) = R(4) + R(0);
        gm_set_u16(R(31) + CL_ANGLE_Y, (uint16_t)R(0));
        BL(0x800A5DE0u, hle_doSpriteMovement);
        NV_R(30, gm_u32(R(31) + CL_0));
        R(3) = sp + 8;
        NV_R(29, gm_u32(DAUDIO_G_PSNDOBJEMY));
        R(4) = R(31) + CL_POS; BL(0x800A5DF4u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
        R(3) = R(29); R(5) = R(30); R(6) = sp + 8; R(4) = SE_CLOWN_HIT_SPIN; R(7) = 0; BL(0x800A5E0Cu, hle_fn_80198660);
        R(0) = (uint32_t)(int32_t)gm_s16(R(31) + CL_SPIN);
        FU(3) = ld64(base, D_INT_BIAS);
        R(0) = R(0) ^ SIGN_BIT;
        gm_set_u32(sp + 36, R(0));
        LFS(1, F_0_6_CL);
        FU(2) = ld64(base, sp + 32);
        LFS(0, F_0_CL);
        FS(2, F(2) - F(3));
        FS(1, F(2) * F(1));
        FCTIWZ(1, 1);
        st64(base, sp + 40, FU(1));
        R(0) = gm_u32(sp + 44);
        gm_set_u16(R(31) + CL_SPIN, (uint16_t)R(0));
        R(3) = (uint32_t)(int32_t)(int16_t)R(0);
        R(0) = R(3) ^ SIGN_BIT;
        gm_set_u32(sp + 28, R(0));
        FU(1) = ld64(base, sp + 24);
        FS(1, F(1) - F(3));
        if (!FGT(F(1), F(0))) {
            FNEG(1, 1);
        }
        LFS(3, F_256);
        if (FLT(F(3), F(1))) {
            FMR(3, 1);
        }
        R(0) = R(3) ^ SIGN_BIT;
        gm_set_u32(sp + 36, R(0));
        FU(2) = ld64(base, D_INT_BIAS);
        FU(1) = ld64(base, sp + 32);
        LFS(0, F_0_CL);
        FS(1, F(1) - F(2));
        if (!FGT(F(1), F(0))) {
            LFS(0, F_M1_CL);
        } else {
            LFS(0, F_1_CL);
        }
        FS(2, F(0) * F(3));
        R(0) = (uint32_t)(int32_t)gm_s16(R(31) + CL_ANGLE_Y);
        LFS(1, R(31) + CL_SPEED);
        R(3) = R(31);
        LFS(0, F_0_6_CL);
        SRAWI(4, 0, 31);
        FCTIWZ(2, 2);
        R(0) = R(4) ^ R(0);
        FS(0, F(1) * F(0));
        NV_R(29, R(0) - R(4));
        st64(base, sp + 40, FU(2));
        R(0) = gm_u32(sp + 44);
        gm_set_u16(R(31) + CL_SPIN, (uint16_t)R(0));
        STFS(R(31) + CL_SPEED, 0);
        VCALL(0x800A5EE8u, R(31), CL_VTABLE, VT_CL_TURN_SPEED);
        LFS(1, R(31) + CL_SPEED);
        R(0) = (uint32_t)(int32_t)(int16_t)R(3);
        LFS(0, F_0_CL);
        SRAWI(4, 0, 31);
        R(3) = R(29) >> 31;
        SUBFC(0, 29, 0);
        ADDE(0, 4, 3);
        if (!FGT(F(1), F(0))) {
            FNEG(1, 1);
        }
        LFS(0, F_2_CL);
        if (!FLT(F(1), F(0)) || CMPS(R(0), 0) == 0) return;
        LFS(0, F_0_CL);
        R(0) = 0;
        STFS(R(31) + CL_SPEED, 0);
        R(3) = R(31);
        gm_set_u16(R(31) + CL_SPIN, (uint16_t)R(0));
        gm_set_u16(R(31) + CL_ANGLE_Y, (uint16_t)R(0));
        VCALL(0x800A5F50u, R(31), CL_VTABLE, VT_CL_STOP_HIT_CLR);
        R(3) = gm_u32(R(31) + CL_STEP);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + CL_STEP, R(0));
    } else {
        if (CMPS(R(0), 4) != 0) return;
        R(3) = R(31); VCALL(0x800A5F74u, R(31), CL_VTABLE, VT_CL_GET_JR);
        R(3) = R(3) + JR_STATE_MNG; VCALL(0x800A5F84u, R(3), 0, VT_SM_GET_STATE_ID);
        R(4) = JR_STATE_FUMI_HIT_ROT_END; VCALL(0x800A5F9Cu, R(3), 0, VT_SI_IS_EQUAL);
        if (CMPS(R(3), 0) == 0) return;
        R(3) = R(31); VCALL(0x800A5FB8u, R(31), CL_VTABLE, VT_CL_GET_JR);
        R(3) = R(3) + JR_ANM; BL(0x800A5FC0u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) return;
        R(3) = R(31); R(4) = CL_STATE_MOVE; VCALL(0x800A5FE4u, R(31), CL_VTABLE, VT_CL_CHANGE_STATE);
        R(3) = R(31); VCALL(0x800A5FF8u, R(31), CL_VTABLE, VT_CL_GET_JR);
        R(4) = JR_STATE_MOVE; VCALL(0x800A6010u, R(3), JR_VTABLE, VT_JR_CHANGE_STATE);
    }
}

/* 0x800A6030: dEnJrClownBase_c::initializeState_FireReady */
static void cl_initializeState_FireReady(GM_CTX) {
    I2_FN(0x800A6030u);
    LFS(0, F_0_CL);
    NV_R(31, R(3));
    STFS(R(3) + CL_ACCEL_X, 0);
    VCALL(0x800A605Cu, R(3), CL_VTABLE, VT_CL_GET_JR);
    R(3) = gm_u32(R(3) + JR_LIFE); VCALL(0x800A6070u, R(3), 0, VT_LF_IS_TWO_DAMAGE);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31); R(4) = 0; VCALL(0x800A60ACu, R(31), CL_VTABLE, VT_CL_SET_FACE);
    } else {
        R(3) = R(31); R(4) = 1; VCALL(0x800A6090u, R(31), CL_VTABLE, VT_CL_SET_FACE);
    }
    R(0) = 0;
    gm_set_u16(R(31) + CL_TILT, (uint16_t)R(0));
    R(3) = R(31); R(4) = R(31) + CL_POS; BL(0x800A60C0u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(31) + CL_DIRECTION, (uint8_t)R(3));
}

/* 0x800A60E0: dEnJrClownBase_c::finalizeState_FireReady */
static void cl_finalizeState_FireReady(GM_CTX) { }

/* 0x800A60F0: dEnJrClownBase_c::executeState_FireReady */
static void cl_executeState_FireReady(GM_CTX) {
    I2_FN(0x800A60F0u);
    NV_R(29, R(3));
    VCALL(0x800A6124u, R(3), CL_VTABLE, VT_CL_GET_JR);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + JR_LIFE);
    NV_R(30, 1);
    VCALL(0x800A6140u, R(3), 0, VT_LF_IS_NON_DAMAGE);
    if (CMPS(R(3), 0) == 0 &&
        (R(3) = gm_u32(R(31) + JR_LIFE), VCALL(0x800A615Cu, R(3), 0, VT_LF_IS_ONE_DAMAGE), CMPS(R(3), 0) == 0)) {
        NV_R(30, 0);
    }
    if (CMPS(R(30), 0) != 0) {
        R(3) = R(29); VCALL(0x800A6184u, R(29), CL_VTABLE, VT_CL_PLAY_FACE);
    }
    LFS(1, R(29) + CL_SPEED_Y);
    LFS(0, F_0_CL);
    if (FLT(F(1), F(0)) &&
        (R(3) = R(29), VCALL(0x800A61A8u, R(29), CL_VTABLE, VT_CL_LIMIT_OFS), LFS(2, R(29) + CL_LIMIT_Y), LFS(0, R(29) + CL_POS_Y), FS(1, F(2) + F(1)), FLT(F(0), F(1)))) {
        LFS(0, R(29) + CL_SPEED_Y);
        R(3) = R(29);
        FNEG(1, 0);
        LFS(0, F_0_2);
        FS(1, F(0) * F(1));
        VCALL(0x800A61E0u, R(29), CL_VTABLE, VT_CL_ACCEL_Y);
    }
    R(3) = R(29); VCALL(0x800A61F4u, R(29), CL_VTABLE, VT_CL_FALL_ACCEL_STEP);
    FMR(31, 1);
    R(3) = R(29); VCALL(0x800A620Cu, R(29), CL_VTABLE, VT_CL_FALL_ACCEL);
    FMR(2, 31);
    R(3) = R(29) + CL_ACCEL_Y; BL(0x800A6218u, hle_fn_8015F470);
    LFS(1, R(29) + CL_SPEED_Y);
    R(3) = R(29);
    LFS(0, F_0_99);
    FS(0, F(1) * F(0));
    STFS(R(29) + CL_SPEED_Y, 0);
    VCALL(0x800A623Cu, R(29), CL_VTABLE, VT_CL_DAMP);
    R(3) = R(29); VCALL(0x800A6250u, R(29), CL_VTABLE, VT_CL_TURN_PROP);
    R(3) = R(29); VCALL(0x800A6264u, R(29), CL_VTABLE, VT_CL_CALC_TILT);
    R(3) = R(29); BL(0x800A626Cu, hle_HandleXSpeed);
    R(3) = R(29); BL(0x800A6274u, hle_HandleYSpeed);
    R(3) = R(29); BL(0x800A627Cu, hle_doSpriteMovement);
    R(3) = R(29); VCALL(0x800A6290u, R(29), CL_VTABLE, VT_CL_TURN_SPEED);
    R(0) = R(3);
    R(3) = R(29); R(4) = (uint32_t)(int32_t)(int16_t)R(0); BL(0x800A62A0u, hle_fn_800A4480);
    R(3) = R(29); R(4) = CL_STATE_FIRE; VCALL(0x800A62BCu, R(29), CL_VTABLE, VT_CL_CHANGE_STATE);
}

/* 0x800A62E0: (by use) how far from the sides it stays */
static void cl_limitOfs(GM_CTX) {
    R(3) = CL_PARAM;
    LFS(1, R(3) + CP_LIMIT_OFS);
}

/* 0x800A62F0: dEnJrClownBase_c::initializeState_Fire */
static void cl_initializeState_Fire(GM_CTX) {
    I2_FN(0x800A62F0u);
    LFS(0, F_0_CL);
    NV_R(31, R(3));
    STFS(R(3) + CL_ACCEL_X, 0);
    VCALL(0x800A631Cu, R(3), CL_VTABLE, VT_CL_GET_JR);
    R(3) = gm_u32(R(3) + JR_LIFE); VCALL(0x800A6330u, R(3), 0, VT_LF_IS_TWO_DAMAGE);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31); R(4) = 0; VCALL(0x800A636Cu, R(31), CL_VTABLE, VT_CL_SET_FACE);
    } else {
        R(3) = R(31); R(4) = 1; VCALL(0x800A6350u, R(31), CL_VTABLE, VT_CL_SET_FACE);
    }
    LFS(1, F_32);
    R(3) = R(31);
    LFS(0, R(31) + CL_LIMIT_Y);
    FS(0, F(1) + F(0));
    STFS(R(31) + CL_TO_Y, 0);
    VCALL(0x800A6390u, R(31), CL_VTABLE, VT_CL_GET_JR);
    R(4) = JR_STATE_FIRE; VCALL(0x800A63A8u, R(3), JR_VTABLE, VT_JR_CHANGE_STATE);
    R(3) = R(31); BL(0x800A63B0u, hle_fn_800A4DF0);
    gm_set_u8(R(31) + CL_DIRECTION, (uint8_t)R(3));
}

/* 0x800A63D0: dEnJrClownBase_c::finalizeState_Fire */
static void cl_finalizeState_Fire(GM_CTX) { }

/* 0x800A63E0: dEnJrClownBase_c::executeState_Fire */
static void cl_executeState_Fire(GM_CTX) {
    I2_FN(0x800A63E0u);
    NV_R(29, R(3));
    VCALL(0x800A6414u, R(3), CL_VTABLE, VT_CL_GET_JR);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + JR_LIFE);
    NV_R(30, 1);
    VCALL(0x800A6430u, R(3), 0, VT_LF_IS_NON_DAMAGE);
    if (CMPS(R(3), 0) == 0 &&
        (R(3) = gm_u32(R(31) + JR_LIFE), VCALL(0x800A644Cu, R(3), 0, VT_LF_IS_ONE_DAMAGE), CMPS(R(3), 0) == 0)) {
        NV_R(30, 0);
    }
    if (CMPS(R(30), 0) != 0) {
        R(3) = R(29); VCALL(0x800A6474u, R(29), CL_VTABLE, VT_CL_PLAY_FACE);
    }
    R(3) = R(29); VCALL(0x800A6488u, R(29), CL_VTABLE, VT_CL_GET_JR);
    R(0) = gm_u8(R(3) + JR_FIRED);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(29); BL(0x800A649Cu, hle_fn_800A4DF0);
        gm_set_u8(R(29) + CL_DIRECTION, (uint8_t)R(3));
        R(3) = R(29); VCALL(0x800A64B4u, R(29), CL_VTABLE, VT_CL_TURN_SPEED);
        R(0) = R(3);
        R(3) = R(29); R(4) = (uint32_t)(int32_t)(int16_t)R(0); BL(0x800A64C4u, hle_fn_800A4480);
    }
    LFS(1, R(29) + CL_SPEED_Y);
    LFS(0, F_0_CL);
    if (FLT(F(1), F(0)) &&
        (R(3) = R(29), VCALL(0x800A64E8u, R(29), CL_VTABLE, VT_CL_LIMIT_OFS), LFS(2, R(29) + CL_LIMIT_Y), LFS(0, R(29) + CL_POS_Y), FS(1, F(2) + F(1)), FLT(F(0), F(1)))) {
        LFS(0, R(29) + CL_SPEED_Y);
        R(3) = R(29);
        FNEG(1, 0);
        LFS(0, F_0_2);
        FS(1, F(0) * F(1));
        VCALL(0x800A6520u, R(29), CL_VTABLE, VT_CL_ACCEL_Y);
    }
    R(3) = R(29); VCALL(0x800A6534u, R(29), CL_VTABLE, VT_CL_FALL_ACCEL_STEP);
    FMR(31, 1);
    R(3) = R(29); VCALL(0x800A654Cu, R(29), CL_VTABLE, VT_CL_FALL_ACCEL);
    FMR(2, 31);
    R(3) = R(29) + CL_ACCEL_Y; BL(0x800A6558u, hle_fn_8015F470);
    LFS(1, R(29) + CL_SPEED_Y);
    R(3) = R(29);
    LFS(0, F_0_99);
    FS(0, F(1) * F(0));
    STFS(R(29) + CL_SPEED_Y, 0);
    VCALL(0x800A657Cu, R(29), CL_VTABLE, VT_CL_DAMP);
    R(3) = R(29); VCALL(0x800A6590u, R(29), CL_VTABLE, VT_CL_TURN_PROP);
    R(3) = R(29); VCALL(0x800A65A4u, R(29), CL_VTABLE, VT_CL_CALC_TILT);
    R(3) = R(29); BL(0x800A65ACu, hle_HandleXSpeed);
    R(3) = R(29); BL(0x800A65B4u, hle_HandleYSpeed);
    R(3) = R(29); BL(0x800A65BCu, hle_doSpriteMovement);
}

/* 0x800A65E0: dEnJrClownBase_c::initializeState_DieFall */
static void cl_initializeState_DieFall(GM_CTX) {
    I2_FN(0x800A65E0u);
    LFS(2, F_M0_15_CL);
    LFS(1, F_3_CL);
    LFS(0, F_M5);
    NV_R(29, R(3));
    STFS(R(3) + CL_ACCEL_Y, 2);
    STFS(R(3) + CL_SPEED_Y, 1);
    STFS(R(3) + CL_SPEED_MAX_Y, 0);
    VCALL(0x800A6624u, R(3), CL_VTABLE, VT_CL_PIVOT_Y);
    LFS(2, R(29) + CL_POS);
    LFS(0, R(29) + CL_CENTER_X);
    STFS(R(29) + CL_PIVOT_Y, 1);
    if (!FLT(F(2), F(0))) {
        R(4) = 1;
    } else {
        R(4) = 0;
    }
    R(0) = (R(4) << 2) & 0x3FCu;
    R(3) = FALL_SPEED_X;
    gm_set_u8(R(29) + CL_DIRECTION, (uint8_t)R(4));
    LFS(0, R(3) + R(0));
    R(3) = R(29) + CL_CC;
    STFS(R(29) + CL_SPEED, 0);
    BL(0x800A6664u, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(29) + CL_BG_CTR; BL(0x800A666Cu, hle_release__9dBg_ctr_cFv);
    LFS(0, F_4500);
    NV_R(31, R(29) + CL_SPIN_EFS);
    STFS(R(29) + CL_POS_Z, 0);
    NV_R(30, 0);
    for (;;) {
        R(3) = R(31); VCALL(0x800A6690u, R(31), 0, VT_EF_KILL);
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + EF_LV_276);
        if (CMPS(R(30), 2) >= 0) break;
        GM_LOOP();
    }
    NV_R(31, R(29) + CL_PROP_EFS);
    NV_R(30, 0);
    for (;;) {
        R(3) = R(31); VCALL(0x800A66BCu, R(31), 0, VT_EF_KILL);
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + EF_LV_276);
        if (CMPS(R(30), 2) >= 0) {
            R(3) = R(29); VCALL(0x800A66E0u, R(29), CL_VTABLE, VT_CL_STOP_HIT_CLR);
            R(0) = 1;
            gm_set_u32(R(29) + CL_STEP, R(0));
            return;
        }
        GM_LOOP();
    }
}

/* 0x800A6710: (by use) what it tilts around, above its position */
static void cl_pivotY(GM_CTX) {
    R(3) = CL_PARAM;
    LFS(1, R(3) + CP_PIVOT_Y);
}

/* 0x800A6720: dEnJrClownBase_c::finalizeState_DieFall */
static void cl_finalizeState_DieFall(GM_CTX) { }

/* 0x800A6730: dEnJrClownBase_c::executeState_DieFall */
static void cl_executeState_DieFall(GM_CTX) {
    I2_FN(0x800A6730u);
    NV_R(31, R(3));
    R(3) = R(3) + CL_MDL; VCALL(0x800A6758u, R(3), 0, VT_M3_PLAY);
    R(3) = R(31); VCALL(0x800A676Cu, R(31), CL_VTABLE, VT_CL_FOLLOW_PROP_EFFECT);
    R(3) = R(31); BL(0x800A6774u, hle_fn_800A4B20);
    R(0) = 0;
    gm_set_u32(R(31) + CL_U32_628, R(0));
    R(3) = R(31); R(4) = 2; BL(0x800A6788u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    if (CMPS(R(3), 0) != 0) return;
    R(3) = R(31); BL(0x800A6798u, hle_HandleYSpeed);
    R(3) = R(31); BL(0x800A67A0u, hle_doSpriteMovement);
    R(3) = R(31); VCALL(0x800A67B4u, R(31), CL_VTABLE, VT_CL_FALL_TURN);
    R(0) = gm_u8(R(31) + CL_DIRECTION);
    R(4) = EN_MUKI;
    R(5) = (uint32_t)(int32_t)(int16_t)R(3);
    R(0) = gm_u8(R(4) + R(0));
    R(3) = (uint32_t)(int32_t)gm_s16(R(31) + CL_ANGLE_Z);
    R(0) = (uint32_t)(int32_t)(int8_t)R(0);
    R(0) = (uint32_t)((int32_t)R(0) * (int32_t)R(5));
    R(0) = (uint32_t)(int32_t)(int16_t)R(0);
    R(0) = R(3) + R(0);
    gm_set_u16(R(31) + CL_ANGLE_Z, (uint16_t)R(0));
}

/* 0x800A6800: (by use) 2048 */
static void cl_fallTurn(GM_CTX) {
    R(3) = 2048;
}

/* 0x800A6810: (by use) the joints' callback: the propeller's angle */
static void cl_cb_timingB(GM_CTX) {
    I2_FN(0x800A6810u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    if (CMPU(R(4), 8) != 0) return;
    R(3) = R(31); R(4) = sp + 8; BL(0x800A6840u, hle_fn_80241710);
    R(5) = gm_u32(R(30) + CC2_OWNER);
    R(3) = R(31);
    R(4) = sp + 8;
    LFS(0, R(5) + CL_PROP_ANG);
    STFS(sp + 8, 0);
    BL(0x800A6858u, hle_fn_80241AA0);
}

/* 0x800A6870: (by use) (empty) */
static void cl_800A6870(GM_CTX) { }

/* 0x800A6880: (by use) KNOCKED */
static void cl_isKnocked(GM_CTX) {
    R(3) = gm_u8(R(3) + CL_KNOCKED);
}

/* 0x800A6890: (by use) 0 */
static void cl_slot_336(GM_CTX) {
    R(3) = 0;
}

/* 0x800A68A0: (by use) 20 */
static void cl_slot_924(GM_CTX) {
    R(3) = 20;
}

/* 0x800A68B0: (by use) 0.15 */
static void cl_slot_920(GM_CTX) {
    LFS(1, F_0_15);
}

/* 0x800A68C0: (by use) 7 */
static void cl_slot_908(GM_CTX) {
    R(3) = 7;
}

/* 0x800A68D0: (by use) the model's fn_8000D660(3, n) */
static void cl_setLight3(GM_CTX) {
    R(5) = R(4); R(4) = 3; R(3) = R(3) + CL_MDL; hle_fn_8000D660(ctx, base);
}

/* 0x800A68E0: (by use) ... (2, n) */
static void cl_setLight2(GM_CTX) {
    R(5) = R(4); R(4) = 2; R(3) = R(3) + CL_MDL; hle_fn_8000D660(ctx, base);
}

/* 0x800A68F0: (by use) -1 */
static void cl_slot_800(GM_CTX) {
    R(3) = (uint32_t)-1;
}

/* 0x800A6900: (by use) is it spinning */
static void cl_isSpinning(GM_CTX) {
    R(3) = gm_u32(R(3) + CL_SPINNING);
    R(0) = 0u - R(3);
    R(0) = R(0) | R(3);
    R(3) = R(0) >> 31;
}

/* 0x800A6920: (by use) SPEED_Y */
static void cl_setSpeedY(GM_CTX) {
    STFS(R(3) + CL_SPEED_Y, 1);
}

/* 0x800A6930: (by use) SPEED_Y (another slot) */
static void cl_setSpeedY_2(GM_CTX) {
    STFS(R(3) + CL_SPEED_Y, 1);
}

/* 0x800A6940: (by use) in Damaged or FumiHit */
static void cl_isDamaged(GM_CTX) {
    I2_FN(0x800A6940u);
    NV_R(31, 1);
    NV_R(30, R(3));
    R(3) = R(3) + CL_STATE_MNG; VCALL(0x800A6970u, R(3), 0, VT_SM_GET_STATE_ID);
    R(4) = CL_STATE_DAMAGED; VCALL(0x800A6988u, R(3), 0, VT_SI_IS_EQUAL);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30) + CL_STATE_MNG; VCALL(0x800A69A4u, R(30), CL_STATE_MNG, VT_SM_GET_STATE_ID);
        R(4) = CL_STATE_FUMI_HIT; VCALL(0x800A69BCu, R(3), 0, 20);
        if (CMPS(R(3), 0) == 0) {
            NV_R(31, 0);
        }
    }
    R(3) = R(31);
}

/* 0x800A69F0: m3d::anmVis_c::getType */
static void cl_vis_getType(GM_CTX) {
    R(3) = 1;
}

/* 0x800A6A00: dEnJrClownBase_c's static init: its eight StateIDs */
static void cl_sinit(GM_CTX) {
    static const eb_state_t states[8] = {        /* return addresses, the base's StateID, the name (from STR_CLOWN_BRRES) */
        { { 0x800A6A80u, 0x800A6A90u, 0x800A6AFCu }, hle_fn_800A2B70, 1616, 25, 26, 25 },   /* StateID_DemoWait */
        { { 0x800A6B58u, 0x800A6B68u, 0x800A6BC8u }, hle_fn_800A2B80, 1652, 27, 26, 25 },   /* StateID_DemoAwake */
        { { 0x800A6C24u, 0x800A6C34u, 0x800A6C94u }, hle_fn_800A2B90, 1688, 27, 26, 25 },   /* StateID_Move */
        { { 0x800A6CF0u, 0x800A6D00u, 0x800A6D60u }, hle_fn_800A2BA0, 1720, 27, 26, 25 },   /* StateID_Damaged */
        { { 0x800A6DBCu, 0x800A6DCCu, 0x800A6E2Cu }, hle_fn_800A2BB0, 1756, 27, 26, 25 },   /* StateID_FumiHit */
        { { 0x800A6E88u, 0x800A6E98u, 0x800A6EF8u }, hle_fn_800A2BC0, 1792, 27, 25, 26 },   /* StateID_FireReady */
        { { 0x800A6F54u, 0x800A6F64u, 0x800A6FC4u }, hle_fn_800A2BD0, 1828, 27, 26, 27 },   /* StateID_Fire */
        { { 0x800A7020u, 0x800A7030u, 0x800A7090u }, hle_fn_800A2BE0, 1860, 27, 29, 27 },   /* StateID_DieFall */
    };
    SAVEGPR_FN(0x800A6A00u, 336);
    const gptr sp = gm_frame_sp;
    NV_R(29, STR_CLOWN_BRRES);
    NV_R(28, CL_STATES);
    for (int k = 0; k < 8; k++) eb_state_id(GM_PASS, sp + 260 - 36 * k, &states[k], k, 1328, VT_CL_STATE, CL_STATE_DTOR);
}

/* ================================================================== the entry points */
static void ebt_hook(GM_CTX);                   /* (the self-test and the directed test, at the end) */
GM_HLE_INT(fn_8008F920, 0, 0) { def_effectName(GM_PASS); }
GM_HLE_INT(createEffect_change__3dEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, 0, 0) { def_createEffect_change(GM_PASS); }
GM_HLE_INT(fn_8008FA60, A(0), EF_SIZE) { def_effect_change(GM_PASS); }
GM_HLE_INT(fn_8008FAE0, A(0), EF_SIZE) { def_levelEffect_change(GM_PASS); }
GM_HLE_INT(createPlayerEffect__3dEfFiPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, EF_PLAYER_NO, 4) {
    I2_FN(0x8008FB60u); def_player_effect(GM_PASS, 0x8008FB88u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, 0); }
GM_HLE_INT(createPlayerEffect__3dEfFiPQ23mEf13levelEffect_cPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, EF_PLAYER_NO, 4, A(1), EF_SIZE) {
    I2_FN(0x8008FBA0u); def_player_effect(GM_PASS, 0x8008FBD8u, 0, 1); }
GM_HLE_INT(createPlayerEffect__3dEfFiPQ23dEf14followEffect_cPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, EF_PLAYER_NO, 4, A(1), EF_SIZE) {
    I2_FN(0x8008FBF0u); def_player_effect(GM_PASS, 0x8008FC28u, 0, 1); }
GM_HLE_INT(createPlayerEffect_change__3dEfFiPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, EF_PLAYER_NO, 4) {
    I2_FN(0x8008FC40u); def_player_effect(GM_PASS, 0x8008FC68u, hle_createEffect_change__3dEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, 0); }
GM_HLE_INT(createPlayerEffect_change__3dEfFiPQ23mEf13levelEffect_cPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, EF_PLAYER_NO, 4, A(1), EF_SIZE) {
    I2_FN(0x8008FC80u); def_player_effect(GM_PASS, 0x8008FCACu, hle_fn_8008FA60, 1); }
GM_HLE_INT(createPlayerEffect_change__3dEfFiPQ23dEf14followEffect_cPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c, EF_PLAYER_NO, 4, A(1), EF_SIZE) {
    I2_FN(0x8008FCD0u); def_player_effect(GM_PASS, 0x8008FCFCu, hle_fn_8008FAE0, 1); }
GM_HLE_INT(fn_8008FD20, A(0), EF_SIZE) { def_dLevelEffect_isActive(GM_PASS); }
GM_HLE_INT(fn_8008FDB0, A(0), EF_SIZE) { def_dLevelEffect_dtor(GM_PASS); }
GM_HLE_INT(fn_8008FE30, A(0), BB_SIZE) { bb_create(GM_PASS); }
GM_HLE_INT(fn_80090230, A(0), BB_SIZE) { bb_execute(GM_PASS); }
GM_HLE_INT(fn_800903C0, A(0), BB_SIZE) { bb_draw(GM_PASS); }
GM_HLE_INT(fn_80090430, A(0), BB_SIZE) { bb_destroy(GM_PASS); }
GM_HLE_INT(fn_80090440, A(0), BB_SIZE) { bb_calcMdl(GM_PASS); }
GM_HLE_INT(fn_80090590, A(0), BB_SIZE) { bb_smoke(GM_PASS); }
GM_HLE_INT(fn_80090600, A(0), BB_SIZE) { bb_createMdl(GM_PASS); }
GM_HLE_INT(fn_800907D0, A(0), BB_SIZE) { bb_dtor(GM_PASS); }
GM_HLE_INT(fn_800908B0, 0, 0) { bb_piece_dtor(GM_PASS); }
GM_HLE_INT(fn_800908F0, A(0), EA_SIZE) { ea_dtor(GM_PASS); }
GM_HLE_INT(fn_80090960, A(0), EA_SIZE) { ea_destroy(GM_PASS); }
GM_HLE_INT(fn_80090970, A(0), EA_SIZE) { ea_draw(GM_PASS); }
GM_HLE_INT(fn_80090980, A(0), EA_SIZE) { ea_execute(GM_PASS); }
GM_HLE_INT(fn_80090990, A(0), EA_SIZE) { ea_create(GM_PASS); }
GM_HLE_INT(fn_800909A0, A(0), TB_SIZE) { tb_create(GM_PASS); }
GM_HLE_INT(fn_80090CF0, A(0), TB_SIZE) { tb_execute(GM_PASS); }
GM_HLE_INT(fn_80090ED0, A(0), TB_SIZE) { tb_draw(GM_PASS); }
GM_HLE_INT(fn_80090EE0, A(0), TB_SIZE) { tb_destroy(GM_PASS); }
GM_HLE_INT(fn_80090F80, A(0), TB_SIZE) { tb_dtor(GM_PASS); }
GM_HLE_INT(fn_80091040, 0, 0) { tb_bgref_dtor(GM_PASS); }
GM_HLE_INT(fn_800910C0, 0, 0) { tb_piece_dtor(GM_PASS); }
GM_HLE_INT(fn_80091100, A(0), IP_SIZE) { ip_create(GM_PASS); }
GM_HLE_INT(fn_80091170, A(0), IP_SIZE) { ip_execute(GM_PASS); }
GM_HLE_INT(fn_800911D0, A(0), IP_SIZE) { ip_draw(GM_PASS); }
GM_HLE_INT(fn_80091230, A(0), IP_SIZE) { ip_destroy(GM_PASS); }
GM_HLE_INT(fn_800912A0, A(0), IP_SIZE) { ip_createMdl(GM_PASS); }
GM_HLE_INT(fn_800913A0, A(0), IP_SIZE) { ip_calcMdl(GM_PASS); }
GM_HLE_INT(fn_800914C0, A(0), IP_SIZE) { ip_initPos(GM_PASS); }
GM_HLE_INT(fn_80091520, A(0), IP_SIZE) { ip_initSpeed(GM_PASS); }
GM_HLE_INT(fn_80091620, A(0), IP_SIZE) { ip_initAngle(GM_PASS); }
GM_HLE_INT(fn_80091660, A(0), IP_SIZE) { ip_move(GM_PASS); }
GM_HLE_INT(fn_80091790, A(0), IP_SIZE) { ip_dtor(GM_PASS); }
GM_HLE_INT(fn_80091860, A(0), WC_SIZE) { wc_create(GM_PASS); }
GM_HLE_INT(fn_800918D0, A(0), WC_SIZE) { wc_execute(GM_PASS); }
GM_HLE_INT(fn_80091930, A(0), WC_SIZE) { wc_draw(GM_PASS); }
GM_HLE_INT(fn_80091990, A(0), WC_SIZE) { wc_destroy(GM_PASS); }
GM_HLE_INT(fn_800919A0, A(0), WC_SIZE) { wc_createMdl(GM_PASS); }
GM_HLE_INT(fn_80091A80, A(0), WC_SIZE) { wc_calcMdl(GM_PASS); }
GM_HLE_INT(fn_80091BA0, A(0), WC_SIZE) { wc_initPos(GM_PASS); }
GM_HLE_INT(fn_80091C10, A(0), WC_SIZE) { wc_initSpeed(GM_PASS); }
GM_HLE_INT(fn_80091D10, A(0), WC_SIZE) { wc_initAngle(GM_PASS); }
GM_HLE_INT(fn_80091D60, A(0), WC_SIZE) { wc_move(GM_PASS); }
GM_HLE_INT(fn_80091E90, A(0), WC_SIZE) { wc_dtor(GM_PASS); }
GM_HLE_INT(fn_80091F60, A(0), WS_SIZE) { ws_create(GM_PASS); }
GM_HLE_INT(fn_80091FB0, A(0), WS_SIZE) { ws_execute(GM_PASS); }
GM_HLE_INT(fn_80092010, A(0), WS_SIZE) { ws_draw(GM_PASS); }
GM_HLE_INT(fn_80092020, A(0), WS_SIZE) { ws_destroy(GM_PASS); }
GM_HLE_INT(fn_80092030, A(0), WS_SIZE) { ws_start(GM_PASS); }
GM_HLE_INT(fn_80092150, A(0), WS_SIZE) { ws_surface(GM_PASS); }
GM_HLE_INT(fn_80092200, A(0), WS_SIZE) { ws_dtor(GM_PASS); }
GM_HLE_INT(fn_80092290, A(0), EA_SIZE) { ea_move(GM_PASS); }
GM_HLE_INT(fn_800922D0, A(0), EA_SIZE) { ea_fall(GM_PASS); }
GM_HLE_INT(fn_80092300, A(0), EM_SIZE) { em_ctor(GM_PASS); }
GM_HLE_INT(fn_80092310, A(0), EM_SIZE) { em_dtor(GM_PASS); }
GM_HLE_INT(fn_80092370, 0, 0) { em_entry(GM_PASS); }
GM_HLE_INT(fn_800923D0, 0, 0) { ebt_hook(GM_PASS); em_execute(GM_PASS); }
GM_HLE_INT(fn_80092480, 0, 0) { em_draw(GM_PASS); }
GM_HLE_INT(fn_800924E0, 0, 0) { em_deleteDead(GM_PASS); }
GM_HLE_INT(fn_80092570, 0, 0) { em_deleteAll(GM_PASS); }
GM_HLE_INT(spawnTile__17dEffectBreakMgr_cFP7Point3dUic, 0, 0) { em_spawnTile(GM_PASS); }
GM_HLE_INT(fn_80092700, 0, 0) { em_piece_ctor(GM_PASS); }
GM_HLE_INT(fn_80092710, 0, 0) { em_bgref_ctor(GM_PASS); }
GM_HLE_INT(fn_80092720, 0, 0) { em_spawnIce(GM_PASS); }
GM_HLE_INT(fn_80092830, 0, 0) { em_spawnBlock(GM_PASS); }
GM_HLE_INT(fn_80092970, 0, 0) { em_clr_ctor(GM_PASS); }
GM_HLE_INT(fn_800929E0, 0, 0) { em_piece_ctor_2(GM_PASS); }
GM_HLE_INT(createWaterSplashEff__14dEffActorMng_cFR7mVec3_cUlSc7mVec3_c, 0, 0) { em_createWaterSplashEff(GM_PASS); }
GM_HLE_INT(fn_80092AD0, 0, 0) { em_spawnChain(GM_PASS); }
GM_HLE_INT(fn_80092BE0, 0, 0) { em_sinit(GM_PASS); }
GM_HLE_INT(fn_80092C00, A(0), RN_SIZE) { rn_create(GM_PASS); }
GM_HLE_INT(fn_80092CA0, A(0), RN_SIZE) { rn_all_drawOpa(GM_PASS); }
GM_HLE_INT(fn_80092CB0, A(0), RN_SIZE) { rn_all_drawXlu(GM_PASS); }
GM_HLE_INT(fn_80092D50, A(0), RN_SIZE) { rn_group_create(GM_PASS); }
GM_HLE_INT(fn_80092DA0, A(0), RN_SIZE) { rn_group_drawXlu(GM_PASS); }
GM_HLE_INT(fn_80092DB0, A(0), RN_SIZE) { rn_group_drawOpa(GM_PASS); }
GM_HLE_INT(fn_80092DC0, 0, 0) { rn_drawGroup(GM_PASS); }
GM_HLE_INT(__dt__18BGGMEffectRendererFv, A(0), RN_SIZE) { rn_group_dtor(GM_PASS); }
GM_HLE_INT(fn_80092EA0, A(0), RN_SIZE) { rn_all_dtor(GM_PASS); }
GM_HLE_INT(fn_80092F10, 0, 0) { fx_creator_group(GM_PASS); }
GM_HLE_INT(fn_80092FD0, 0, 0) { fx_loadBreff(GM_PASS); }
GM_HLE_INT(fn_800930A0, 0, 0) { fx_loadBreft(GM_PASS); }
GM_HLE_INT(FreeBreff__Fi, 0, 0) { fx_FreeBreff(GM_PASS); }
GM_HLE_INT(FreeBreft__Fi, 0, 0) { fx_FreeBreft(GM_PASS); }
GM_HLE_INT(create__15EffectManager_cFPQ23EGG4HeapPQ23EGG4Heap, 0, 0) { fx_create(GM_PASS); }
GM_HLE_INT(fn_80093320, 0, 0) { fx_createMng(GM_PASS); }
GM_HLE_INT(setResource__15EffectManager_cFPvPv, 0, 0) { fx_setResource(GM_PASS); }
GM_HLE_INT(fn_80093440, 0, 0) { fx_setExtraResource(GM_PASS); }
GM_HLE_INT(FreeEffects__Fi, 0, 0) { fx_FreeEffects(GM_PASS); }
GM_HLE_INT(CleanUpEffectThings__Fv, 0, 0) { fx_CleanUp(GM_PASS); }
GM_HLE_INT(calcGroup__15EffectManager_cFv, 0, 0) { fx_calcGroup(GM_PASS); }
GM_HLE_INT(calcGroupForWm__15EffectManager_cFv, 0, 0) { fx_calcGroupForWm(GM_PASS); }
GM_HLE_INT(fn_80093E50, 0, 0) { fx_drawGroup(GM_PASS); }
GM_HLE_INT(RenderEffects__Fii, 0, 0) { fx_RenderEffects(GM_PASS); }
GM_HLE_INT(fn_80094370, 0, 0) { fx_coin(GM_PASS); }
GM_HLE_INT(fn_80094390, 0, 0) { fx_blueCoin(GM_PASS); }
GM_HLE_INT(SetIceBallMissshitEffect__15EffectManager_cFP7mVec3_c, 0, 0) { fx_SetIceBallMissshitEffect(GM_PASS); }
GM_HLE_INT(SetVsHitEffect__15EffectManager_cFP7mVec3_c, 0, 0) { fx_SetVsHitEffect(GM_PASS); }
GM_HLE_INT(fn_800943F0, 0, 0) { fx_quicksand(GM_PASS); }
GM_HLE_INT(fn_80094420, 0, 0) { fx_killerSmoke(GM_PASS); }
GM_HLE_INT(fn_80094490, 0, 0) { fx_killerShot(GM_PASS); }
GM_HLE_INT(fn_800944C0, 0, 0) { fx_icicle(GM_PASS); }
GM_HLE_INT(fn_800944F0, 0, 0) { fx_fireball(GM_PASS); }
GM_HLE_INT(SetIceBallEffect__15EffectManager_cFP7mVec3_c, 0, 0) { fx_SetIceBallEffect(GM_PASS); }
GM_HLE_INT(fn_800945D0, 0, 0) { fx_fallSmokeS(GM_PASS); }
GM_HLE_INT(fn_80094600, 0, 0) { fx_fallSmoke(GM_PASS); }
GM_HLE_INT(fn_80094630, 0, 0) { fx_fallSmokeBig(GM_PASS); }
GM_HLE_INT(fn_80094660, 0, 0) { fx_screenTexMtx(GM_PASS); }
GM_HLE_INT(fn_800948F0, 0, 0) { fx_creator_dtor(GM_PASS); }
GM_HLE_INT(fn_80094950, 0, 0) { fx_sinit(GM_PASS); }
GM_HLE_INT(fn_80094DE0, 0, 0) { fx_effect_dtor(GM_PASS); }
GM_HLE_INT(fn_80094E40, 0, 0) { fx_breffs_dtor(GM_PASS); }
GM_HLE_INT(fn_80094E60, 0, 0) { fx_brefts_dtor(GM_PASS); }
GM_HLE_INT(fn_8009ACA0, 0, 0) { jr_baseID_0(GM_PASS); }
GM_HLE_INT(fn_8009ACB0, 0, 0) { jr_baseID_1(GM_PASS); }
GM_HLE_INT(fn_8009ACC0, 0, 0) { jr_baseID_2(GM_PASS); }
GM_HLE_INT(fn_8009ACD0, 0, 0) { jr_baseID_3(GM_PASS); }
GM_HLE_INT(fn_8009ACE0, 0, 0) { jr_baseID_4(GM_PASS); }
GM_HLE_INT(fn_8009ACF0, 0, 0) { jr_baseID_5(GM_PASS); }
GM_HLE_INT(fn_8009AD00, 0, 0) { jr_baseID_6(GM_PASS); }
GM_HLE_INT(fn_8009AD10, 0, 0) { jr_baseID_7(GM_PASS); }
GM_HLE_INT(fn_8009AD20, 0, 0) { jr_baseID_8(GM_PASS); }
GM_HLE_INT(fn_8009AD30, A(0), JR_SIZE) { jr_ctor(GM_PASS); }
GM_HLE_INT(fn_8009AEC0, A(0), EF_SIZE) { jr_effect_ctor(GM_PASS); }
GM_HLE_INT(fn_8009AF00, A(0), CB_SIZE) { jr_cb_dtor(GM_PASS); }
GM_HLE_INT(fn_8009AF40, A(0), JR_SIZE) { jr_dtor(GM_PASS); }
GM_HLE_INT(fn_8009B070, A(0), JR_SIZE) { jr_createModel(GM_PASS); }
GM_HLE_INT(fn_8009B3D0, A(0), JR_SIZE) { jr_tenmetsuFin(GM_PASS); }
GM_HLE_INT(fn_8009B400, A(0), JR_SIZE) { jr_createInit(GM_PASS); }
GM_HLE_INT(fn_8009B4E0, A(0), JR_SIZE) { jr_preExecute(GM_PASS); }
GM_HLE_INT(fn_8009B540, A(0), JR_SIZE) { jr_execute(GM_PASS); }
GM_HLE_INT(fn_8009B5A0, A(0), JR_SIZE) { jr_calcMdl(GM_PASS); }
GM_HLE_INT(fn_8009B6F0, A(0), JR_SIZE) { jr_postExecute(GM_PASS); }
GM_HLE_INT(fn_8009B770, A(0), JR_SIZE) { jr_doDelete(GM_PASS); }
GM_HLE_INT(fn_8009B780, A(0), JR_SIZE) { jr_draw(GM_PASS); }
GM_HLE_INT(fn_8009B7F0, A(0), JR_SIZE) { jr_createBossLife(GM_PASS); }
GM_HLE_INT(fn_8009B850, A(0), JR_SIZE) { jr_calcCc(GM_PASS); }
GM_HLE_INT(fn_8009B8E0, A(0), JR_SIZE) { jr_faceLimit(GM_PASS); }
GM_HLE_INT(fn_8009B980, A(0), JR_SIZE) { jr_turn(GM_PASS); }
GM_HLE_INT(fn_8009B9E0, A(0), JR_SIZE) { jr_angleTo(GM_PASS); }
GM_HLE_INT(fn_8009BA40, A(0), JR_SIZE) { jr_sideAngle(GM_PASS); }
GM_HLE_INT(fn_8009BA50, A(0), JR_SIZE) { jr_clearFace(GM_PASS); }
GM_HLE_INT(fn_8009BA70, A(0), JR_SIZE) { jr_turnFace(GM_PASS); }
GM_HLE_INT(fn_8009BAD0, A(0), JR_SIZE) { jr_lookAtPlayer(GM_PASS); }
GM_HLE_INT(fn_8009BC90, 0, 0) { jr_getMouth(GM_PASS); }
GM_HLE_INT(fn_8009BCE0, A(0), JR_SIZE) { jr_hasAura(GM_PASS); }
GM_HLE_INT(fn_8009BD10, A(0), JR_SIZE) { jr_playerSide(GM_PASS); }
GM_HLE_INT(fn_8009BD80, A(0), JR_SIZE) { jr_damageProc(GM_PASS); }
GM_HLE_INT(fn_8009BE40, A(0), JR_SIZE) { jr_deadProc(GM_PASS); }
GM_HLE_INT(fn_8009BEB0, A(0), JR_SIZE) { jr_setLight(GM_PASS); }
GM_HLE_INT(fn_8009BEC0, 0, 0) { jr_stopTimer(GM_PASS); }
GM_HLE_INT(fn_8009BEE0, 0, 0) { jr_addScore5(GM_PASS); }
GM_HLE_INT(fn_8009BF20, 0, 0) { jr_addScore6(GM_PASS); }
GM_HLE_INT(fn_8009BF60, A(0), JR_SIZE) { jr_playAura(GM_PASS); }
GM_HLE_INT(fn_8009BFD0, A(0), JR_SIZE) { jr_showLegs(GM_PASS); }
GM_HLE_INT(fn_8009BFE0, A(0), JR_SIZE) { jr_showBody(GM_PASS); }
GM_HLE_INT(fn_8009BFF0, A(0), JR_SIZE) { jr_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_INT(fn_8009C060, A(0), JR_SIZE) { jr_setFireDamage(GM_PASS); }
GM_HLE_INT(fn_8009C160, A(0), JR_SIZE) { jr_getClown_2(GM_PASS); }
GM_HLE_INT(fn_8009C170, A(0), JR_SIZE) { jr_setFireDead(GM_PASS); }
GM_HLE_INT(fn_8009C270, A(0), JR_SIZE) { jr_setStarDamage(GM_PASS); }
GM_HLE_INT(fn_8009C350, A(0), JR_SIZE) { jr_setStarDead(GM_PASS); }
GM_HLE_INT(fn_8009C450, A(0), JR_SIZE) { jr_setFumiDamage(GM_PASS); }
GM_HLE_INT(fn_8009C530, A(0), JR_SIZE) { jr_setFumiDead(GM_PASS); }
GM_HLE_INT(fn_8009C630, A(0), JR_SIZE) { jr_setShellDamage(GM_PASS); }
GM_HLE_INT(fn_8009C640, A(0), JR_SIZE) { jr_setShellDead(GM_PASS); }
GM_HLE_INT(fn_8009C650, A(0), JR_SIZE) { jr_startHitEffect(GM_PASS); }
GM_HLE_INT(fn_8009C710, A(0), JR_SIZE) { jr_followHitEffect(GM_PASS); }
GM_HLE_INT(fn_8009C7C0, A(0), JR_SIZE) { jr_endHitEffect(GM_PASS); }
GM_HLE_INT(fn_8009C810, A(0), JR_SIZE) { jr_landSmoke(GM_PASS); }
GM_HLE_INT(fn_8009C860, A(0), JR_SIZE) { jr_jumpStart(GM_PASS); }
GM_HLE_INT(fn_8009C8D0, A(0), JR_SIZE) { jr_sweat(GM_PASS); }
GM_HLE_INT(fn_8009CA30, A(0), JR_SIZE) { jr_breakSmoke(GM_PASS); }
GM_HLE_INT(fn_8009CAC0, A(0), JR_SIZE) { jr_initializeState_DemoWait(GM_PASS); }
GM_HLE_INT(fn_8009CB30, A(0), JR_SIZE) { jr_finalizeState_DemoWait(GM_PASS); }
GM_HLE_INT(fn_8009CB40, A(0), JR_SIZE) { jr_executeState_DemoWait(GM_PASS); }
GM_HLE_INT(fn_8009CBE0, A(0), JR_SIZE) { jr_turnSpeed(GM_PASS); }
GM_HLE_INT(fn_8009CBF0, A(0), JR_SIZE) { jr_initializeState_DemoAwake(GM_PASS); }
GM_HLE_INT(fn_8009CC00, A(0), JR_SIZE) { jr_finalizeState_DemoAwake(GM_PASS); }
GM_HLE_INT(fn_8009CC10, A(0), JR_SIZE) { jr_executeState_DemoAwake(GM_PASS); }
GM_HLE_INT(fn_8009CC20, A(0), JR_SIZE) { jr_initializeState_FumiHitRot(GM_PASS); }
GM_HLE_INT(fn_8009CE70, 0, 0) { jr_hitScale(GM_PASS); }
GM_HLE_INT(fn_8009CE90, A(0), JR_SIZE) { jr_hitTime(GM_PASS); }
GM_HLE_INT(fn_8009CEA0, A(0), JR_SIZE) { jr_hitScaleTime(GM_PASS); }
GM_HLE_INT(fn_8009CEB0, A(0), JR_SIZE) { jr_normalScale(GM_PASS); }
GM_HLE_INT(fn_8009CEC0, A(0), JR_SIZE) { jr_finalizeState_FumiHitRot(GM_PASS); }
GM_HLE_INT(fn_8009CED0, A(0), JR_SIZE) { jr_executeState_FumiHitRot(GM_PASS); }
GM_HLE_INT(fn_8009CFF0, A(0), JR_SIZE) { jr_tenmetsuProc(GM_PASS); }
GM_HLE_INT(fn_8009D010, A(0), JR_SIZE) { jr_initializeState_FumiHitRotDamp(GM_PASS); }
GM_HLE_INT(fn_8009D090, A(0), JR_SIZE) { jr_finalizeState_FumiHitRotDamp(GM_PASS); }
GM_HLE_INT(fn_8009D0A0, A(0), JR_SIZE) { jr_executeState_FumiHitRotDamp(GM_PASS); }
GM_HLE_INT(fn_8009D190, A(0), JR_SIZE) { jr_initializeState_FumiHitRotEnd(GM_PASS); }
GM_HLE_INT(fn_8009D220, A(0), JR_SIZE) { jr_finalizeState_FumiHitRotEnd(GM_PASS); }
GM_HLE_INT(fn_8009D230, A(0), JR_SIZE) { jr_executeState_FumiHitRotEnd(GM_PASS); }
GM_HLE_INT(fn_8009D2B0, A(0), JR_SIZE) { jr_initializeState_DefaultHitRot(GM_PASS); }
GM_HLE_INT(fn_8009D3B0, A(0), JR_SIZE) { jr_finalizeState_DefaultHitRot(GM_PASS); }
GM_HLE_INT(fn_8009D3C0, A(0), JR_SIZE) { jr_executeState_DefaultHitRot(GM_PASS); }
GM_HLE_INT(fn_8009D450, A(0), JR_SIZE) { jr_initializeState_Stoop(GM_PASS); }
GM_HLE_INT(fn_8009D4D0, A(0), JR_SIZE) { jr_finalizeState_Stoop(GM_PASS); }
GM_HLE_INT(fn_8009D4E0, A(0), JR_SIZE) { jr_executeState_Stoop(GM_PASS); }
GM_HLE_INT(fn_8009D540, A(0), JR_SIZE) { jr_initializeState_Fire(GM_PASS); }
GM_HLE_INT(fn_8009D5F0, A(0), JR_SIZE) { jr_finalizeState_Fire(GM_PASS); }
GM_HLE_INT(fn_8009D600, A(0), JR_SIZE) { jr_executeState_Fire(GM_PASS); }
GM_HLE_INT(fn_8009D770, A(0), JR_SIZE) { jr_8009D770(GM_PASS); }
GM_HLE_INT(fn_8009D780, A(0), JR_SIZE) { jr_initializeState_Move(GM_PASS); }
GM_HLE_INT(fn_8009D800, A(0), JR_SIZE) { jr_finalizeState_Move(GM_PASS); }
GM_HLE_INT(fn_8009D810, A(0), JR_SIZE) { jr_executeState_Move(GM_PASS); }
GM_HLE_INT(fn_8009D880, A(0), JR_SIZE) { jr_initializeState_DieFall(GM_PASS); }
GM_HLE_INT(fn_8009D970, A(0), JR_SIZE) { jr_finalizeState_DieFall(GM_PASS); }
GM_HLE_INT(fn_8009D980, A(0), JR_SIZE) { jr_executeState_DieFall(GM_PASS); }
GM_HLE_INT(fn_8009DA50, A(0), JR_SIZE) { jr_initializeState_DieFumi(GM_PASS); }
GM_HLE_INT(fn_8009DA60, A(0), JR_SIZE) { jr_finalizeState_DieFumi(GM_PASS); }
GM_HLE_INT(fn_8009DA70, A(0), JR_SIZE) { jr_executeState_DieFumi(GM_PASS); }
GM_HLE_INT(fn_8009DA80, A(0), CB_SIZE) { jr_cb_timingA(GM_PASS); }
GM_HLE_INT(fn_8009DCF0, A(0), JR_SIZE) { jr_slot_1040(GM_PASS); }
GM_HLE_INT(fn_8009DD00, A(0), JR_SIZE) { jr_slot_336(GM_PASS); }
GM_HLE_INT(fn_8009DD10, A(0), JR_SIZE) { jr_getClown(GM_PASS); }
GM_HLE_INT(fn_8009DD20, A(0), LF_SIZE) { jr_life_dtor(GM_PASS); }
GM_HLE_INT(fn_8009DD60, 0, 0) { jr_sinit(GM_PASS); }
GM_HLE_INT(fn_800A2870, A(0), FPR_SIZE) { fp_check(GM_PASS); }
GM_HLE_INT(operate__13dEnFumiProc_cFR12FumiCcInfo_ci, A(0), FPR_SIZE) { fp_operate(GM_PASS); }
GM_HLE_INT(fn_800A2A20, A(0), FPR_SIZE) { fp_player(GM_PASS); }
GM_HLE_INT(fn_800A2B20, A(0), FPR_SIZE) { fp_yoshi(GM_PASS); }
GM_HLE_INT(fn_800A2B70, 0, 0) { fp_baseID_0(GM_PASS); }
GM_HLE_INT(fn_800A2B80, 0, 0) { fp_baseID_1(GM_PASS); }
GM_HLE_INT(fn_800A2B90, 0, 0) { fp_baseID_2(GM_PASS); }
GM_HLE_INT(fn_800A2BA0, 0, 0) { fp_baseID_3(GM_PASS); }
GM_HLE_INT(fn_800A2BB0, 0, 0) { fp_baseID_4(GM_PASS); }
GM_HLE_INT(fn_800A2BC0, 0, 0) { fp_baseID_5(GM_PASS); }
GM_HLE_INT(fn_800A2BD0, 0, 0) { fp_baseID_6(GM_PASS); }
GM_HLE_INT(fn_800A2BE0, 0, 0) { fp_baseID_7(GM_PASS); }
GM_HLE_INT(fn_800A2BF0, 0, 0) { cl_boundCb(GM_PASS); }
GM_HLE_INT(fn_800A2D00, A(0), CL_SIZE) { cl_boundX(GM_PASS); }
GM_HLE_INT(fn_800A2D10, A(0), CL_SIZE) { cl_boundY(GM_PASS); }
GM_HLE_INT(fn_800A2D20, A(0), CL_SIZE) { cl_ctor(GM_PASS); }
GM_HLE_INT(fn_800A2EA0, 0, 0) { cl_vis_dtor(GM_PASS); }
GM_HLE_INT(fn_800A2F00, A(0), CC2_SIZE) { cl_cb_dtor(GM_PASS); }
GM_HLE_INT(fn_800A2F40, A(0), CL_SIZE) { cl_dtor(GM_PASS); }
GM_HLE_INT(fn_800A3060, A(0), IN_SIZE) { cl_clearInput(GM_PASS); }
GM_HLE_INT(fn_800A3080, A(0), CL_SIZE) { cl_create(GM_PASS); }
GM_HLE_INT(fn_800A3100, A(0), CL_SIZE) { cl_createModel(GM_PASS); }
GM_HLE_INT(fn_800A3430, A(0), CL_SIZE) { cl_init(GM_PASS); }
GM_HLE_INT(fn_800A3560, A(0), CL_SIZE) { cl_angleTo(GM_PASS); }
GM_HLE_INT(fn_800A35C0, A(0), CL_SIZE) { cl_sideAngle(GM_PASS); }
GM_HLE_INT(fn_800A35D0, A(0), CL_SIZE) { cl_propStart(GM_PASS); }
GM_HLE_INT(PClownCarExecute, A(0), CL_SIZE) { cl_execute(GM_PASS); }
GM_HLE_INT(fn_800A3700, A(0), CL_SIZE) { cl_slot_808(GM_PASS); }
GM_HLE_INT(fn_800A3710, A(0), CL_SIZE) { cl_calcMdl(GM_PASS); }
GM_HLE_INT(fn_800A37F0, A(0), CL_SIZE) { cl_propEffect(GM_PASS); }
GM_HLE_INT(fn_800A3AC0, A(0), CL_SIZE) { cl_propEfDown(GM_PASS); }
GM_HLE_INT(fn_800A3AD0, A(0), CL_SIZE) { cl_propEfForward(GM_PASS); }
GM_HLE_INT(fn_800A3AE0, A(0), CL_SIZE) { cl_followPropEffect(GM_PASS); }
GM_HLE_INT(fn_800A3C80, A(0), CL_SIZE) { cl_doDelete(GM_PASS); }
GM_HLE_INT(fn_800A3D00, A(0), CL_SIZE) { cl_draw(GM_PASS); }
GM_HLE_INT(fn_800A3D30, A(0), CL_SIZE) { cl_turnProp(GM_PASS); }
GM_HLE_INT(fn_800A3EB0, A(0), CL_SIZE) { cl_calcTilt(GM_PASS); }
GM_HLE_INT(fn_800A3F60, A(0), CL_SIZE) { cl_getJr(GM_PASS); }
GM_HLE_INT(fn_800A3F70, A(0), CL_SIZE) { cl_getJr_2(GM_PASS); }
GM_HLE_INT(fn_800A3F80, A(0), CL_SIZE) { cl_accelY(GM_PASS); }
GM_HLE_INT(fn_800A4040, A(0), CL_SIZE) { cl_accelX(GM_PASS); }
GM_HLE_INT(fn_800A4150, A(0), CL_SIZE) { cl_knock(GM_PASS); }
GM_HLE_INT(fn_800A41F0, A(0), CL_SIZE) { cl_weight(GM_PASS); }
GM_HLE_INT(fn_800A4200, A(0), CL_SIZE) { cl_knockX(GM_PASS); }
GM_HLE_INT(fn_800A4270, 0, 0) { cl_getSeat(GM_PASS); }
GM_HLE_INT(fn_800A42B0, 0, 0) { cl_getSeatMtx(GM_PASS); }
GM_HLE_INT(fn_800A43D0, A(0), CL_SIZE) { cl_seatY(GM_PASS); }
GM_HLE_INT(fn_800A43E0, A(0), CL_SIZE) { cl_damp(GM_PASS); }
GM_HLE_INT(fn_800A4460, A(0), CL_SIZE) { cl_stop(GM_PASS); }
GM_HLE_INT(fn_800A4480, A(0), CL_SIZE) { cl_turn(GM_PASS); }
GM_HLE_INT(fn_800A44E0, A(0), CL_SIZE) { cl_setFace(GM_PASS); }
GM_HLE_INT(fn_800A45B0, A(0), CL_SIZE) { cl_wink(GM_PASS); }
GM_HLE_INT(fn_800A4650, A(0), CL_SIZE) { cl_playFace(GM_PASS); }
GM_HLE_INT(fn_800A4740, A(0), CL_SIZE) { cl_setHitAnm(GM_PASS); }
GM_HLE_INT(fn_800A47B0, A(0), CL_SIZE) { cl_setGetinAnm(GM_PASS); }
GM_HLE_INT(fn_800A4820, A(0), CL_SIZE) { cl_fireWait(GM_PASS); }
GM_HLE_INT(fn_800A4930, A(0), CL_SIZE) { cl_startMove(GM_PASS); }
GM_HLE_INT(fn_800A4990, A(0), CL_SIZE) { cl_startSpinEffect(GM_PASS); }
GM_HLE_INT(fn_800A4A80, A(0), CL_SIZE) { cl_spinEfSize(GM_PASS); }
GM_HLE_INT(fn_800A4A90, A(0), CL_SIZE) { cl_spinEfInterval(GM_PASS); }
GM_HLE_INT(fn_800A4AC0, A(0), CL_SIZE) { cl_endSpinEffect(GM_PASS); }
GM_HLE_INT(fn_800A4B20, A(0), CL_SIZE) { cl_followSpinEffect(GM_PASS); }
GM_HLE_INT(fn_800A4C10, A(0), CL_SIZE) { cl_canSpin(GM_PASS); }
GM_HLE_INT(fn_800A4C40, A(0), CL_SIZE) { cl_hit(GM_PASS); }
GM_HLE_INT(fn_800A4CE0, A(0), CL_SIZE) { cl_startHitClr(GM_PASS); }
GM_HLE_INT(fn_800A4D60, A(0), CL_SIZE) { cl_stopHitClr(GM_PASS); }
GM_HLE_INT(fn_800A4D70, A(0), CL_SIZE) { cl_findRider(GM_PASS); }
GM_HLE_INT(fn_800A4DF0, A(0), CL_SIZE) { cl_riderSide(GM_PASS); }
GM_HLE_INT(fn_800A4E60, A(0), CL_SIZE) { cl_isInside(GM_PASS); }
GM_HLE_INT(fn_800A4E90, A(0), CL_SIZE) { cl_control(GM_PASS); }
GM_HLE_INT(fn_800A51C0, A(0), CL_SIZE) { cl_moveSound(GM_PASS); }
GM_HLE_INT(fn_800A5210, A(0), CL_SIZE) { cl_spin(GM_PASS); }
GM_HLE_INT(fn_800A5430, A(0), CL_SIZE) { cl_turnSpeed(GM_PASS); }
GM_HLE_INT(fn_800A5440, A(0), CL_SIZE) { cl_endSpin(GM_PASS); }
GM_HLE_INT(fn_800A5460, A(0), CL_SIZE) { cl_smoke(GM_PASS); }
GM_HLE_INT(fn_800A55B0, A(0), CL_SIZE) { cl_smokeDown(GM_PASS); }
GM_HLE_INT(fn_800A55C0, A(0), CL_SIZE) { cl_initializeState_DemoWait(GM_PASS); }
GM_HLE_INT(fn_800A5610, A(0), CL_SIZE) { cl_finalizeState_DemoWait(GM_PASS); }
GM_HLE_INT(fn_800A5620, A(0), CL_SIZE) { cl_executeState_DemoWait(GM_PASS); }
GM_HLE_INT(fn_800A5670, A(0), CL_SIZE) { cl_initializeState_DemoAwake(GM_PASS); }
GM_HLE_INT(fn_800A56C0, A(0), CL_SIZE) { cl_finalizeState_DemoAwake(GM_PASS); }
GM_HLE_INT(fn_800A56D0, A(0), CL_SIZE) { cl_executeState_DemoAwake(GM_PASS); }
GM_HLE_INT(fn_800A5850, A(0), CL_SIZE) { cl_fallAccel(GM_PASS); }
GM_HLE_INT(fn_800A5860, A(0), CL_SIZE) { cl_fallAccelStep(GM_PASS); }
GM_HLE_INT(fn_800A5870, A(0), CL_SIZE) { cl_sideAccel(GM_PASS); }
GM_HLE_INT(fn_800A5880, A(0), CL_SIZE) { cl_sideAccelStep(GM_PASS); }
GM_HLE_INT(fn_800A5890, A(0), CL_SIZE) { cl_initializeState_Move(GM_PASS); }
GM_HLE_INT(fn_800A58A0, A(0), CL_SIZE) { cl_finalizeState_Move(GM_PASS); }
GM_HLE_INT(fn_800A58B0, A(0), CL_SIZE) { cl_executeState_Move(GM_PASS); }
GM_HLE_INT(fn_800A59D0, A(0), CL_SIZE) { cl_initializeState_Damaged(GM_PASS); }
GM_HLE_INT(fn_800A59E0, A(0), CL_SIZE) { cl_finalizeState_Damaged(GM_PASS); }
GM_HLE_INT(fn_800A59F0, A(0), CL_SIZE) { cl_executeState_Damaged(GM_PASS); }
GM_HLE_INT(fn_800A5A00, A(0), CL_SIZE) { cl_initializeState_FumiHit(GM_PASS); }
GM_HLE_INT(fn_800A5B50, A(0), CL_SIZE) { cl_finalizeState_FumiHit(GM_PASS); }
GM_HLE_INT(fn_800A5BB0, A(0), CL_SIZE) { cl_executeState_FumiHit(GM_PASS); }
GM_HLE_INT(fn_800A6030, A(0), CL_SIZE) { cl_initializeState_FireReady(GM_PASS); }
GM_HLE_INT(fn_800A60E0, A(0), CL_SIZE) { cl_finalizeState_FireReady(GM_PASS); }
GM_HLE_INT(fn_800A60F0, A(0), CL_SIZE) { cl_executeState_FireReady(GM_PASS); }
GM_HLE_INT(fn_800A62E0, A(0), CL_SIZE) { cl_limitOfs(GM_PASS); }
GM_HLE_INT(fn_800A62F0, A(0), CL_SIZE) { cl_initializeState_Fire(GM_PASS); }
GM_HLE_INT(fn_800A63D0, A(0), CL_SIZE) { cl_finalizeState_Fire(GM_PASS); }
GM_HLE_INT(fn_800A63E0, A(0), CL_SIZE) { cl_executeState_Fire(GM_PASS); }
GM_HLE_INT(fn_800A65E0, A(0), CL_SIZE) { cl_initializeState_DieFall(GM_PASS); }
GM_HLE_INT(fn_800A6710, A(0), CL_SIZE) { cl_pivotY(GM_PASS); }
GM_HLE_INT(fn_800A6720, A(0), CL_SIZE) { cl_finalizeState_DieFall(GM_PASS); }
GM_HLE_INT(fn_800A6730, A(0), CL_SIZE) { cl_executeState_DieFall(GM_PASS); }
GM_HLE_INT(fn_800A6800, A(0), CL_SIZE) { cl_fallTurn(GM_PASS); }
GM_HLE_INT(fn_800A6810, A(0), CC2_SIZE) { cl_cb_timingB(GM_PASS); }
GM_HLE_INT(fn_800A6870, A(0), CL_SIZE) { cl_800A6870(GM_PASS); }
GM_HLE_INT(fn_800A6880, A(0), CL_SIZE) { cl_isKnocked(GM_PASS); }
GM_HLE_INT(fn_800A6890, A(0), CL_SIZE) { cl_slot_336(GM_PASS); }
GM_HLE_INT(fn_800A68A0, A(0), CL_SIZE) { cl_slot_924(GM_PASS); }
GM_HLE_INT(fn_800A68B0, A(0), CL_SIZE) { cl_slot_920(GM_PASS); }
GM_HLE_INT(fn_800A68C0, A(0), CL_SIZE) { cl_slot_908(GM_PASS); }
GM_HLE_INT(fn_800A68D0, A(0), CL_SIZE) { cl_setLight3(GM_PASS); }
GM_HLE_INT(fn_800A68E0, A(0), CL_SIZE) { cl_setLight2(GM_PASS); }
GM_HLE_INT(fn_800A68F0, A(0), CL_SIZE) { cl_slot_800(GM_PASS); }
GM_HLE_INT(fn_800A6900, A(0), CL_SIZE) { cl_isSpinning(GM_PASS); }
GM_HLE_INT(fn_800A6920, A(0), CL_SIZE) { cl_setSpeedY(GM_PASS); }
GM_HLE_INT(fn_800A6930, A(0), CL_SIZE) { cl_setSpeedY_2(GM_PASS); }
GM_HLE_INT(fn_800A6940, A(0), CL_SIZE) { cl_isDamaged(GM_PASS); }
GM_HLE_INT(getType__Q23m3d8anmVis_cCFv, 0, 0) { cl_vis_getType(GM_PASS); }
GM_HLE_INT(fn_800A6A00, 0, 0) { cl_sinit(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=ebfx)
   67 functions that work on their object alone (no effects, no model): over a scratch object filled
   with random words, compared, and put back. Runs once, from dEffActorMng_c's execute (every course). */
#define EBT_SCRATCH         0x80380000u         /* (as the other self-tests) */
#define EBT_SIZE            4096
#define EBT_ARG_P           (EBT_SCRATCH + 3600) /* what a pointer argument points at */
#define EBT_ROUNDS          300
static const gm_test_t ebt_tests[] = {
    GM_TEST(fn_800914C0, 0, ""), GM_TEST(fn_80091520, 0, ""), GM_TEST(fn_80091620, 0, ""), GM_TEST(fn_80091660, 0, ""),
    GM_TEST(fn_80091BA0, 0, ""), GM_TEST(fn_80091C10, 0, ""), GM_TEST(fn_80091D10, 0, ""), GM_TEST(fn_80091D60, 0, ""),
    GM_TEST(fn_80092290, 0, "P"), GM_TEST(fn_800922D0, 0, ""), GM_TEST(fn_80092700, 0, ""), GM_TEST(fn_80092710, 0, ""),
    GM_TEST(fn_800929E0, 0, ""), GM_TEST(fn_8009ACA0, 0, ""), GM_TEST(fn_8009BA40, 0, ""), GM_TEST(fn_8009BA50, 0, ""),
    GM_TEST(fn_8009BCE0, 0, ""), GM_TEST(fn_8009BFD0, 0, "b"), GM_TEST(fn_8009BFE0, 0, "b"), GM_TEST(fn_8009C160, 0, ""),
    GM_TEST(fn_8009CBE0, 0, ""), GM_TEST(fn_8009CE70, 0, ""), GM_TEST(fn_8009CE90, 0, ""), GM_TEST(fn_8009CEA0, 0, ""),
    GM_TEST(fn_8009CEB0, 0, ""), GM_TEST(fn_8009DCF0, 0, ""), GM_TEST(fn_8009DD00, 0, ""), GM_TEST(fn_8009DD10, 0, ""),
    GM_TEST(fn_800A2B70, 0, ""), GM_TEST(fn_800A2D00, 0, ""), GM_TEST(fn_800A2D10, 0, ""), GM_TEST(fn_800A3060, 0, ""),
    GM_TEST(fn_800A35C0, 0, ""), GM_TEST(fn_800A35D0, 0, ""), GM_TEST(fn_800A3AC0, 0, ""), GM_TEST(fn_800A3AD0, 0, ""),
    GM_TEST(fn_800A3F60, 0, ""), GM_TEST(fn_800A3F70, 0, ""), GM_TEST(fn_800A41F0, 0, ""), GM_TEST(fn_800A43D0, 0, ""),
    GM_TEST(fn_800A43E0, 0, ""), GM_TEST(fn_800A4460, 0, ""), GM_TEST(fn_800A4A80, 0, ""), GM_TEST(fn_800A4C10, 0, ""),
    GM_TEST(fn_800A4E60, 0, ""), GM_TEST(fn_800A5430, 0, ""), GM_TEST(fn_800A55B0, 0, ""), GM_TEST(fn_800A5610, 0, ""),
    GM_TEST(fn_800A56C0, 0, ""), GM_TEST(fn_800A5850, 0, ""), GM_TEST(fn_800A5860, 0, ""), GM_TEST(fn_800A5870, 0, ""),
    GM_TEST(fn_800A5880, 0, ""), GM_TEST(fn_800A5890, 0, ""), GM_TEST(fn_800A62E0, 0, ""), GM_TEST(fn_800A6710, 0, ""),
    GM_TEST(fn_800A6800, 0, ""), GM_TEST(fn_800A6880, 0, ""), GM_TEST(fn_800A6890, 0, ""), GM_TEST(fn_800A68A0, 0, ""),
    GM_TEST(fn_800A68B0, 0, ""), GM_TEST(fn_800A68C0, 0, ""), GM_TEST(fn_800A68F0, 0, ""), GM_TEST(fn_800A6900, 0, ""),
    GM_TEST(fn_800A6920, 0, ""), GM_TEST(fn_800A6930, 0, ""), GM_TEST(getType__Q23m3d8anmVis_cCFv, 0, ""),
};
static void ebt_randomize(GM_CTX, int round) {
    (void)round; (void)ctx;
    for (uint32_t a = 0; a < EBT_SIZE; a += 4) {
        const uint32_t r = gm_rand();
        if (r % 4 == 0) gm_set_u32(EBT_SCRATCH + a, gm_rand());
        else if (r % 4 == 1) gm_set_u32(EBT_SCRATCH + a, gm_rand() % 4);
        else gm_set_f32(EBT_SCRATCH + a, ((float)(gm_rand() % 4096) - 2048.0f) / 16.0f);
    }
}
static uint32_t ebt_arg(char k) {
    if (k == 'P') return EBT_ARG_P;
    return 0xDEADBEEFu;
}

/* ================================================================== the directed test (RT_TEST_EBFX, inert without it)
   RT_TEST_EBFX="<frame>:<what>[:<n>][;...]": at player 1, once the game has shown <frame> frames (in a
   course, from dEffActorMng_c's execute: leave fn_800923D0 out of an orig: list) - what no input
   reaches by itself. <what>:
     tile <n>     dEffectBreakMgr_c::spawnTile with the parameter n (bits 8-11 the colour)
     ice <n>      the pieces of ice, parameter n
     block <n>    a breaking block's pieces, kind n (BB_NAMES; its archive must be loaded: else a log line)
     chain <n>    a chain's links (the chain chomp's archive, likewise)
     splash <n>   createWaterSplashEff, kind n (WATER_EFFECTS)
     shared <n>   the shared effect n (EBT_SHARED) at the player
     jr <n>       Bowser Jr. hit by player 1: EBT_JR_HITS n
     hit <n>      his collision callback n with player 1's collider (EBT_JR_HITCHECK + 4 n: 0 the touch, 2 the
                  star, 8 a hip attack, 14 a fireball): the whole way through his life, to his end */
#include <stdio.h>
#define EBT_GET_PLAYER      0x8005F900u         /* daPyMng_c::getPlayer(i) */
#define EBT_SEARCH          0x80162D50u         /* fManager_c::searchBaseByProfName(profile, parent) */
#define EBT_GET_FILE        0x800DF180u         /* (a loaded archive's file: 0 without it) */
#define EBT_ACTOR_SCALE     220                 /* dActor_c: mVec3_c mScale */
#define EBT_PROF_JR_A       305                 /* EN_BOSS_KOOPA_JR_A, _B, _C */
#define EBT_PROF_JR_C       307
#define EBT_JR_HITCHECK     248                 /* dEn_c's Normal_VsPlHitCheck, then VsYoshi, hitCallback_Star, ... _Fire (slots) */
#define EBT_HITCHECKS       15
#define EBT_BLOCKS          9
#define EBT_MAX             64
static const uint32_t ebt_shared[] = {          /* EBT_SHARED: fx_coin ... fx_fallSmokeBig */
    0x80094370u, 0x80094390u, 0x800943B0u, 0x800943D0u, 0x800943F0u, 0x80094420u, 0x80094490u, 0x800944C0u, 0x800944F0u, 0x80094560u, 0x800945D0u, 0x80094600u, 0x80094630u };
static const int ebt_jr_hits[] = {              /* EBT_JR_HITS: 0-3 hits, 4-7 the last hit: a stomp, fire, the star, a shell */
    VT_JR_SET_FUMI_DAMAGE, VT_JR_SET_FIRE_DAMAGE, VT_JR_SET_STAR_DAMAGE, VT_JR_SET_SHELL_DAMAGE, VT_JR_SET_FUMI_DEAD, VT_JR_SET_FIRE_DEAD, VT_JR_SET_STAR_DEAD, VT_JR_SET_SHELL_DEAD };
enum { EBT_TILE, EBT_ICE, EBT_BLOCK, EBT_CHAIN, EBT_SPLASH, EBT_SHARED, EBT_JR, EBT_HIT, EBT_KINDS };
typedef struct { unsigned long long frame; int what; uint32_t n; int done; } ebt_action_t;
static void ebt_run(GM_CTX, const ebt_action_t *a, gptr pl) {
    const gptr mgr = gm_u32(DEFFACTORMNG_C_M_INSTANCE), pos = pl + AC_POS, res = gm_u32(TS_RES_MNG_P) + TS_RES_MNG;
    switch (a->what) {
    case EBT_TILE:   rt_gcall(ctx, base, 0x800925F0u, 4, mgr, pos, a->n, 0); break;
    case EBT_ICE:    rt_gcall(ctx, base, 0x80092720u, 4, mgr, pos, a->n, 0); break;
    case EBT_BLOCK:
    case EBT_CHAIN: {
        const uint32_t k = a->n % EBT_BLOCKS; const int chain = a->what == EBT_CHAIN;
        if (!rt_gcall(ctx, base, EBT_GET_FILE, 3, res, chain ? STR_WANWAN : gm_u32(BB_NAMES + BBN_ARCS + 4 * k), chain ? STR_WANWAN_BRRES : gm_u32(BB_NAMES + BBN_FILES + 4 * k))) {
            rt_log("test", "RT_TEST_EBFX: its archive is not loaded here"); break;
        }
        if (chain) rt_gcall(ctx, base, 0x80092AD0u, 4, mgr, pos, a->n, 0);
        else rt_gcall(ctx, base, 0x80092830u, 4, mgr, pos, k, 0);
        break;
    }
    case EBT_SPLASH: rt_gcall(ctx, base, 0x800929F0u, 5, mgr, pos, a->n % 8, 0, pl + EBT_ACTOR_SCALE); break;
    case EBT_SHARED: ctx->f[1].d = ctx->ps1[1] = 1.0; rt_gcall(ctx, base, ebt_shared[a->n % (sizeof ebt_shared / sizeof *ebt_shared)], 1, pos); break;
    case EBT_JR:
    case EBT_HIT:
        for (int p = EBT_PROF_JR_A; p <= EBT_PROF_JR_C; p++) {
            const gptr jr = rt_gcall(ctx, base, EBT_SEARCH, 2, p, 0);
            if (!jr) continue;
            const gptr vt = gm_u32(jr + JR_VTABLE);
            if (a->what == EBT_JR) rt_gcall(ctx, base, gm_u32(vt + ebt_jr_hits[a->n % 8]), 2, jr, pl);
            else rt_gcall(ctx, base, gm_u32(vt + EBT_JR_HITCHECK + 4 * (a->n % EBT_HITCHECKS)), 3, jr, jr + JR_CC, pl + JR_CC);
            return;
        }
        rt_log("test", "RT_TEST_EBFX: no Bowser Jr. here");
        break;
    }
}
static void ebt_directed(GM_CTX) {
    static const char *const names[EBT_KINDS] = { "tile", "ice", "block", "chain", "splash", "shared", "jr", "hit" };
    static ebt_action_t t[EBT_MAX];
    static int n = -1;
    if (n < 0) {
        n = 0;
        const char *e = getenv("RT_TEST_EBFX");
        while (e && *e && n < EBT_MAX) {
            char what[16] = ""; ebt_action_t *a = &t[n]; memset(a, 0, sizeof *a);
            if (sscanf(e, "%llu:%15[a-z]:%u", &a->frame, what, &a->n) >= 2)
                for (int k = 0; k < EBT_KINDS; k++) if (!strcmp(what, names[k])) { a->what = k; n++; break; }
            e = strchr(e, ';');
            if (e) e++;
        }
    }
    for (int i = 0; i < n; i++) {
        ebt_action_t *a = &t[i];
        if (a->done || g_frames_presented < a->frame) continue;
        const gptr pl = rt_gcall(ctx, base, EBT_GET_PLAYER, 1, 0);
        if (!pl) continue;
        a->done = 1;
        rt_log("test", "RT_TEST_EBFX: %s %u", names[a->what], a->n);
        ebt_run(GM_PASS, a, pl);
    }
}
static void ebt_hook(GM_CTX) {
    static int tested, off = -1;
    if (off < 0) off = !getenv("RT_TEST_EBFX") && !gm_selftest_wanted("ebfx");
    if (off) return;
    const ppc_context keep = *ctx;
    if (!tested) {
        tested = 1;
        const gptr r[] = { EBT_SCRATCH, EBT_SIZE, IP_SPEEDS, 64, IP_SPEEDS_INIT, 1, WC_SPEEDS, 48, WC_SPEEDS_INIT, 1 };   /* (the two tables made at the first call too) */
        const gm_selftest_t t = { "ebfx", ebt_tests, (int)(sizeof ebt_tests / sizeof *ebt_tests), EBT_ROUNDS, r, 5, ebt_randomize, ebt_arg };
        if (gm_selftest_wanted("ebfx")) gm_selftest(GM_PASS, &t);
    }
    ebt_directed(GM_PASS);
    *ctx = keep;
}
