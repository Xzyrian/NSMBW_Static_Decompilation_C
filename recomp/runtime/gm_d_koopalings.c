/* gm_d_koopalings.c - the Koopalings' base class and the chain chomps' chains (track B, stage 6:
 * docs/DECOMP.md; STOCK.md stage 6; HANDOFF_dol-koopalings.md). 310 functions, recompiled only before.
 *
 *   0x800A8710-0x800B03DF  dEnTorideKokoopa_c: the Koopalings in the towers and the castles and Kamek
 *                          (the base of the classes in gm_boss_01.c - gm_boss_05.c)
 *   0x800B9050-0x800BAABF  dIggyWanKusari_c, the chain of Iggy's chain chomp (OBJ_IGGY_WANWAN)
 *   0x800E8300-0x800E8AAF  curves through keys (by use)
 *   0x800E8B30-0x800EA53F  dWanKusari_c, the chain chomp's chain (EN_WANWAN)
 *
 * mVideo::create (0x800E8AB0) lies between them and stays under the port's hook (rt_aspect.c); the
 * StateID template copies in these ranges are in gm_state_ids.c.
 *
 * Names from NSMBW-Decomp's headers and the symbol map where they exist (names only), the states' names
 * from the game's own strings, otherwise "(by use)". Converted from the recompiled bodies by a script
 * (structured, no gotos), then named. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other
 * natives. */
#include "gm_i2.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

/* ---- addresses: the constants (f32 / f64 in .sdata2), the game's variables and tables */
#define LEVEL_EFFECT_DTOR           0x80025F60u /* mEf::levelEffect_c::~levelEffect_c */
#define KK_EFFECT_CTOR              0x800A8AB0u /* kk_effect_ctor */
#define KK_STATE_DTOR               0x800B0440u /* a StateID's destructor */
#define IK_STATE_DTOR               0x800BAAC0u /* a StateID's destructor */
#define WK_STATE_DTOR               0x800EA540u /* a StateID's destructor */
#define KK_WAND_CC_DATA             0x802F08B8u /* sCcDatNewF: the wand's collider (kk_wandCb) */
#define KK_DEATH_FUMI               0x802F08E0u /* sDeathInfoData: StateID_DieFumi_St */
#define KK_DEATH_FIRE               0x802F0900u /* ... of dEnBoss_c: StateID_DieFire */
#define KK_DEATH_STAR               0x802F0920u /* ... StateID_DieStar (by use) */
#define KK_DEATH_QUAKE              0x802F0940u /* ... StateID_DieQuake (by use) */
#define KK_DEATH_SHELL              0x802F0960u /* ... StateID_DieShell (by use) */
#define KK_BOUND_SPEEDS             0x802F0980u /* f32 [4]: the shell's bounds, the last first */
#define M3D_ANM_CHR_C_VT            0x80303408u /* m3d::anmChr_c::__vt */
#define VT_KK                       0x80314060u /* dEnTorideKokoopa_c's vtable */
#define VT_KK_STATE                 0x80314F30u /* sFStateVirtualID_c<dEnTorideKokoopa_c>'s vtable */
#define VT_KK_FUMI_CHECK            0x80314F98u /* its stomp check (NonUniqueFumiCheck_c, by use) */
#define IK_TABLES                   0x80315928u /* its states' methods and names */
#define VT_IK_STATE                 0x80315AD0u /* sFStateID_c<dIggyWanKusari_c>'s vtable */
#define WK_TABLES                   0x8031B1B8u /* its states' methods and names */
#define VT_WK_STATE                 0x8031B344u /* sFStateID_c<dWanKusari_c>'s vtable */
#define VT_ANM_MAT_CLR              0x80329518u /* m3d::anmMatClr_c's vtable */
#define VT_ANM_TEX_PAT              0x80329548u /* m3d::anmTexPat_c's vtable */
#define VT_ANM_TEX_SRT              0x80329578u /* m3d::anmTexSrt_c's vtable */
#define VT_BANM                     0x803295D8u /* m3d::banm_c's vtable */
#define LEVEL_EFFECT_VT             0x80329958u /* mEf::levelEffect_c's vtable */
#define BOSS_STATE_DIE_FUMI         0x803576F4u /* dEnBoss_c: StateID_DieFumi (by use) */
#define KK_STATES                   0x80358138u /* its StateIDs' registrations (64 bytes each, the StateID at + 12) */
#define KK_STATE_JUMP_ST            0x80358144u /* dEnTorideKokoopa_c::StateID_Jump_St */
#define KK_STATE_JUMP               0x80358184u /* dEnTorideKokoopa_c::StateID_Jump */
#define KK_STATE_BIG_JUMP_ST        0x803581C4u /* dEnTorideKokoopa_c::StateID_BigJump_St */
#define KK_STATE_BIG_JUMP           0x80358204u /* dEnTorideKokoopa_c::StateID_BigJump */
#define KK_STATE_LAND_ON            0x80358244u /* dEnTorideKokoopa_c::StateID_LandOn */
#define KK_STATE_ATTACK_READY       0x80358284u /* dEnTorideKokoopa_c::StateID_AttackReady */
#define KK_STATE_ATTACK_BEGIN       0x803582C4u /* dEnTorideKokoopa_c::StateID_AttackBegin */
#define KK_STATE_ATTACK_SEARCH      0x80358304u /* dEnTorideKokoopa_c::StateID_AttackSearch */
#define KK_STATE_ATTACK             0x80358344u /* dEnTorideKokoopa_c::StateID_Attack */
#define KK_STATE_ATTACK_END         0x80358384u /* dEnTorideKokoopa_c::StateID_AttackEnd */
#define KK_STATE_FUMI_HIT           0x803583C4u /* dEnTorideKokoopa_c::StateID_FumiHit */
#define KK_STATE_FIRE_HIT           0x80358404u /* dEnTorideKokoopa_c::StateID_FireHit */
#define KK_STATE_STAR_HIT           0x80358444u /* dEnTorideKokoopa_c::StateID_StarHit */
#define KK_STATE_SLIDE_HIT          0x80358484u /* dEnTorideKokoopa_c::StateID_SlideHit */
#define KK_STATE_QUAKE_HIT          0x803584C4u /* dEnTorideKokoopa_c::StateID_QuakeHit */
#define KK_STATE_SHELL_HIT          0x80358504u /* dEnTorideKokoopa_c::StateID_ShellHit */
#define KK_STATE_SHELL_ATK_ST       0x80358544u /* dEnTorideKokoopa_c::StateID_ShellAtk_St */
#define KK_STATE_SHELL_ATK          0x80358584u /* dEnTorideKokoopa_c::StateID_ShellAtk */
#define KK_STATE_SHELL_OUT          0x803585C4u /* dEnTorideKokoopa_c::StateID_ShellOut */
#define KK_STATE_DIE_FUMI_ST        0x80358604u /* dEnTorideKokoopa_c::StateID_DieFumi_St */
#define KK_STATE_DEMO_AWAKE_WAIT    0x80358744u /* dEnTorideKokoopa_c::StateID_DemoAwake_Wait */
#define KK_STATE_DEMO_IKAKU_WAIT    0x803587C4u /* dEnTorideKokoopa_c::StateID_DemoIkaku_Wait */
#define IK_STATES                   0x80358BC8u /* its StateIDs' registrations (64 bytes each, the StateID at + 16) */
#define IK_STATE_READY              0x80358BD8u /* dIggyWanKusari_c::StateID_Ready */
#define IK_STATE_NORMAL             0x80358C18u /* dIggyWanKusari_c::StateID_Normal */
#define IK_STATE_DEAD               0x80358D18u /* dIggyWanKusari_c::StateID_Dead */
#define WK_STATES                   0x80371AF8u /* its StateIDs' registrations (64 bytes each, the StateID at + 16) */
#define WK_STATE_READY              0x80371B08u /* dWanKusari_c::StateID_Ready */
#define WK_STATE_NORMAL             0x80371B48u /* dWanKusari_c::StateID_Normal */
#define WK_STATE_DEAD               0x80371C48u /* dWanKusari_c::StateID_Dead */
#define DSTATEBASE_C_MNOSTATE       0x80377A04u /* dStateBase_c::mNoState */
#define MHEAP_GAMEHEAPS             0x80377C48u /* mHeap::gameHeaps */
#define DAPYMNG_C_MACTPLAYERINFO    0x80429CA8u /* daPyMng_c::mActPlayerInfo */
#define ACTORMNG_P                  0x80429D40u /* dActorMng_c::m_instance */
#define IK_TURN                     0x80429F70u /* s16 (by use): 16384 over the diagonal of a link: set by the static init */
#define SCOREMNG_P                  0x8042A050u /* dScoreMng_c::m_instance */
#define WK_TURN                     0x8042A0F8u /* s16 (by use): as IK_TURN */
#define SNDSCENEMGR_P               0x8042A4A8u /* SndSceneMgr::sInstance */
#define EN_MUKI                     0x8042C1A0u /* l_EnMuki (s8) */
#define KK_SHELL_SPEEDS             0x8042C408u /* f32 [2]: the shell's speed by the direction */
#define F_1_KK                      0x8042C410u /* 1f */
#define F_0                         0x8042C414u /* 0f */
#define F_18                        0x8042C418u /* 18f */
#define F_24                        0x8042C41Cu /* 24f */
#define F_4                         0x8042C420u /* 4f */
#define F_M1                        0x8042C424u /* -1f */
#define F_16                        0x8042C428u /* 16f */
#define F_64                        0x8042C42Cu /* 64f */
#define D_INT_BIAS_KK               0x8042C430u /* 2^52 + 2^31: s32 -> float */
#define F_0_9                       0x8042C438u /* 0.9f */
#define F_5500                      0x8042C43Cu /* 5500f */
#define F_10                        0x8042C440u /* 10f */
#define F_0_5                       0x8042C444u /* 0.5f */
#define KK_WALL_ANGLES              0x8042C448u /* s16 [2]: the effect at a wall, by the side */
#define F_8                         0x8042C44Cu /* 8f */
#define F_M0_1875                   0x8042C450u /* -0.1875f */
#define F_1_8                       0x8042C454u /* 1.8f */
#define F_1_2                       0x8042C458u /* 1.2f */
#define F_M0_275                    0x8042C45Cu /* -0.275f */
#define F_6_5                       0x8042C460u /* 6.5f */
#define F_2_75                      0x8042C464u /* 2.75f */
#define F_5_25                      0x8042C468u /* 5.25f */
#define F_6_25                      0x8042C46Cu /* 6.25f */
#define F_M4                        0x8042C470u /* -4f */
#define F_0_3                       0x8042C474u /* 0.3f */
#define F_32                        0x8042C478u /* 32f */
#define KK_SHELL_TILT               0x8042C47Cu /* s16 [2]: the shell leans, by the direction */
#define F_3_KK                      0x8042C480u /* 3f */
#define F_5                         0x8042C484u /* 5f */
#define F_0_5_IK                    0x8042C688u /* 0.5f */
#define F_0_IK                      0x8042C68Cu /* 0f */
#define D_INT_BIAS_IK               0x8042C690u /* 2^52 + 2^31: s32 -> float */
#define F_1_IK                      0x8042C698u /* 1f */
#define IK_STAKE_ANGLES             0x8042C69Cu /* s16 [2]: from the stake, by the side */
#define F_1436                      0x8042C6A0u /* 1436f */
#define F_0_00390625                0x8042C6A4u /* 0.00390625f */
#define F_0_5_IK2                   0x8042C6A8u /* 0.5f */
#define F_2_IK                      0x8042C6ACu /* 2f */
#define F_M0_5                      0x8042C6B0u /* -0.5f */
#define F_3_25                      0x8042C6B4u /* 3.25f */
#define F_M0_75                     0x8042C6B8u /* -0.75f */
#define IK_16384                    0x8042C6BCu /* 16384f */
#define IK_ROOT_2                   0x8042C6C0u /* 1.4121356f (not quite 1.4142136) */
#define F_6                         0x8042C6C8u /* 6f */
#define SCORE_OFS_X                 0x8042CC88u /* f32 dScoreMng_c::smc_SCORE_X */
#define SCORE_OFS_Y                 0x8042CC8Cu /* f32 dScoreMng_c::smc_SCORE_Y */
#define F_0_KC                      0x8042CD58u /* 0f */
#define F_1                         0x8042CD5Cu /* 1f */
#define F_2                         0x8042CD60u /* 2f */
#define F_3                         0x8042CD64u /* 3f */
#define F_M2                        0x8042CD68u /* -2f */
#define D_INT_BIAS                  0x8042CD70u /* 2^52 + 2^31: s32 -> float */
#define D_INT_BIAS_WK               0x8042CD88u /* 2^52 + 2^31: s32 -> float */
#define F_1_WK                      0x8042CD90u /* 1f */
#define WK_STAKE_ANGLES             0x8042CD94u /* s16 [2]: from the stake, by the side */
#define F_0_00390625_WK             0x8042CD98u /* 0.00390625f */
#define F_0_WK                      0x8042CD9Cu /* 0f */
#define F_0_5_WK                    0x8042CDA0u /* 0.5f */
#define F_M0_5_WK                   0x8042CDA4u /* -0.5f */
#define F_2_5                       0x8042CDA8u /* 2.5f */
#define F_M0_75_WK                  0x8042CDACu /* -0.75f */
#define WK_16384                    0x8042CDB0u /* 16384f */
#define WK_ROOT_2                   0x8042CDB4u /* 1.4121356f */
#define F_4_WK                      0x8042CDB8u /* 4f */
/* ---- a level effect (mEf::levelEffect_c: 296 bytes) */
#define EF_VTABLE                   0     /* u32 (by use) */
#define EF_LV_276                   276   /* u32 (by use) */
#define EF_LV_280                   280   /* u32 (by use) */
#define EF_LV_ON                    284   /* u8: it runs */
#define EF_LV_USED                  285   /* u8: ... was called this frame */
#define EF_LV_288                   288   /* u32 (by use) */
#define EF_LV_292                   292   /* u32 (by use) */
/*   its virtual functions (the slot in the vtable) */
#define VT_EF_CREATE_EFFECT         160
/* ---- a state manager (sFStateMgr_c) */
/*   its virtual functions (the slot in the vtable) */
#define VT_SM_EXECUTE_STATE         16
#define VT_SM_CHANGE_STATE          24
#define VT_SM_REFRESH_STATE         28
#define VT_SM_GET_STATE_ID          40
#define VT_SM_GET_OLD_STATE_ID      44
/* ---- a state ID (sStateID_c) */
/*   its virtual functions (the slot in the vtable) */
#define VT_SI_IS_EQUAL              20
#define VT_SI_IS_NOT_EQUAL          24
/* ---- a sound object (NMSndObject) */
/*   its virtual functions (the slot in the vtable) */
#define VT_SD_START_SOUND           48
#define VT_SD_HOLD_SOUND            52
/* ---- dBossLife_Common_c (8 bytes) */
#define LF_LIFE                     4     /* s32 mLife: in sections of 6 */
/*   its virtual functions (the slot in the vtable) */
#define VT_LF_IS_NON_DAMAGE         12
#define VT_LF_IS_ONE_DAMAGE         16
#define VT_LF_IS_TWO_DAMAGE         20
#define VT_LF_IS_DMG_SECTION        24
/* ---- dCc_c, the fields used here */
#define CC_OWNER                    4     /* the actor */
/* ---- m3d models (bmdl_c) */
/*   its virtual functions (the slot in the vtable) */
#define VT_M3_REMOVE                16
#define VT_M3_SET_ANM               24
#define VT_M3_PLAY                  28
/* ---- m3d animations (banm_c) */
#define BA_VTABLE                   0     /* u32 (by use) */
/*   its virtual functions (the slot in the vtable) */
#define VT_BA_REMOVE                16
#define VT_BA_PLAY                  20
/* ---- another actor (dActor_c / dEn_c) */
#define AC_VTABLE                   96    /* (by use) */
#define AC_POS                      172   /* mVec3_c: mPos */
#define AC_POS_Y                    176   /* f32 (by use) */
#define AC_POS_Z                    180   /* f32 (by use) */
#define AC_PLAYER_KIND              908   /* u8 (1 a player, 2 Yoshi) */
/*   its virtual functions (the slot in the vtable) */
#define VT_AC_GET_PLR_NO            108
#define VT_AC_IS_STAR               1008
#define VT_AC_SET_DAMAGE            1012
/* ---- dEnTorideKokoopa_c (3,696 bytes) */
#define KK_PROFILE                  8     /* u16 mProfName */
#define KK_VTABLE                   96    /* u32 (by use) */
#define KK_POS                      172   /* mVec3_c: mPos */
#define KK_POS_Y                    176   /* f32 (by use) */
#define KK_POS_Z                    180   /* f32 (by use) */
#define KK_SCALE                    220   /* mVec3_c: mScale */
#define KK_SCALE_Y                  224   /* f32 (by use) */
#define KK_SCALE_Z                  228   /* f32 (by use) */
#define KK_SPEED                    232   /* mVec3_c: mSpeed */
#define KK_SPEED_Y                  236   /* f32 (by use) */
#define KK_SPEED_Z                  240   /* f32 (by use) */
#define KK_SPEED_MAX                244   /* mVec3_c: mMaxSpeed */
#define KK_SPEED_MAX_Y              248   /* f32 (by use) */
#define KK_ANGLE_X                  256   /* mAng3_c: mAngle */
#define KK_ANGLE_Y                  258   /* s16/u16 (by use) */
#define KK_ANGLE_Z                  260   /* u16 (by use) */
#define KK_ACCEL_Y                  276   /* f32 mAccelY */
#define KK_ACCEL_X                  284   /* f32 */
#define KK_PROPERTIES               288   /* u32 mActorProperties */
#define KK_QUAKE_OK                 490   /* u8 (by use) */
#define KK_BC                       492   /* dBc_c */
#define KK_DIRECTION                840   /* u8 mDirection */
#define KK_STEP                     864   /* s32: the step in the state */
#define KK_BG_LAYER                 911   /* u8 mLayer */
#define KK_STATE_MNG                916   /* the state manager */
#define KK_DEATH_SPEED_X            1044  /* f32 mDeathInfo: the speed ... */
#define KK_DEATH_ACCEL_Y            1056  /* f32 (by use) */
#define KK_DEATH_STATE              1060  /* const sStateIDIf_c * */
#define KK_DEATH_SCORE              1064  /* s32 */
#define KK_DEATH_18                 1068  /* u32 (by use) */
#define KK_DEATH_DIR                1072  /* u8 */
#define KK_DEATH_KILLED_BY          1073  /* u8 */
#define KK_DEATH_SET                1074  /* u8 */
#define KK_TIMER                    1280  /* u16 */
#define KK_SCORE_TYPE               1304  /* s32 (by use) */
#define KK_FUMI_CHECK               1308  /* the stomp check, in dEnFumiCheck_c */
#define KK_SND                      1348  /* mSndObject */
#define KK_SND_ARG                  1520  /* s16: ... its argument (by use) */
#define KK_LIFE                     1528  /* mpBossLife */
#define KK_RES                      1536  /* ResFile */
#define KK_MDL                      1540  /* m3d::mdl_c: the body */
#define KK_ANM                      1604  /* m3d::anmChr_c */
#define KK_ANM_LAST                 1644  /* f32: its last frame */
#define KK_CLR                      1660  /* m3d::anmMatClr_c: the damage, the wand */
#define KK_CLR_HEAP                 1664  /* u32 (by use) */
#define KK_CLR_OBJ                  1668  /* u32 (by use) */
#define KK_CLR_ALLOCATOR            1672  /* (by use) */
#define KK_CLR_OBJS                 1700  /* the entries of CLR */
#define KK_PAT_RES                  1704  /* ResAnmTexPat */
#define KK_PAT                      1708  /* m3d::anmTexPat_c: the demo's face */
#define KK_PAT_HEAP                 1712  /* u32 (by use) */
#define KK_PAT_OBJ                  1716  /* u32 (by use) */
#define KK_PAT_ALLOCATOR            1720  /* (by use) */
#define KK_PAT_OBJS                 1748  /* u32 (by use) */
#define KK_SHELL_MDL                1752  /* m3d::mdl_c: the shell */
#define KK_SHELL_ANM                1816  /* m3d::anmChr_c */
#define KK_ANMS_WAIT                1872  /* names of the waiting */
#define KK_ANMS_JUMP                1876  /* names and speeds of the jumps */
#define KK_ANMS_ATTACK              1880  /* names of the attack */
#define KK_ANMS_DAMAGE              1884  /* names of the damage, the shell */
#define KK_ANMS_DEMO                1888  /* names of the demo */
#define KK_TARGET                   1892  /* s32: the nearest player */
#define KK_AIM_TIMER                1896  /* s32: frames to the shot */
#define KK_BULLET_ID                1904  /* u32: the shot at the wand */
#define KK_WAND                     1908  /* mVec3_c: the wand's end */
#define KK_WAND_Y                   1912  /* f32 (by use) */
#define KK_WAND_Z                   1916  /* f32 (by use) */
#define KK_ATTACK_MORE              1920  /* s32 */
#define KK_HEAD                     1924  /* mVec3_c: the head */
#define KK_HEAD_Y                   1928  /* f32 (by use) */
#define KK_HEAD_Z                   1932  /* f32 (by use) */
#define KK_HEAD_ANG                 1936  /* s16 */
#define KK_HEAD_ANG_TO              1938  /* s16: where it turns to */
#define KK_SHOW                     1940  /* u32: SHOW_BODY, SHOW_SHELL */
#define KK_SHOTS                    1944  /* s32: shots left in this attack */
#define KK_WAND_CC                  1948  /* dCc_c: the wand */
#define KK_LIMIT_R                  2112  /* f32 [2]: how far it goes, by the direction */
#define KK_LIMIT_L                  2116  /* f32 */
#define KK_JUMPS                    2120  /* s32: jumps left */
#define KK_FIRE_TIME                2124  /* s32: hit by a fireball, frames left */
#define KK_EF_BURN                  2128  /* levelEffect_c */
#define KK_EF_DAMAGE                2424  /* levelEffect_c */
#define KK_BOUNDS                   2720  /* s32: the shell's bounds left */
#define KK_SQUASH                   2724  /* mVec3_c: the size it starts from */
#define KK_SQUASH_Y                 2728  /* f32 (by use) */
#define KK_SQUASH_Z                 2732  /* f32 (by use) */
#define KK_SQUASH_STEP              2736  /* mVec3_c: ... each frame */
#define KK_SQUASH_STEP_Y            2740  /* f32 (by use) */
#define KK_SQUASH_STEP_Z            2744  /* f32 (by use) */
#define KK_SHELL_SPIN               2752  /* s16 */
#define KK_SHELL_TURN_X             2756  /* f32: where the shell turns back */
#define KK_SHELL_TURNS              2760  /* s32 */
#define KK_ANM_RATE                 2764  /* f32 */
#define KK_LIGHT_NO                 2768  /* s32 */
#define KK_SHELL_LIGHT_NO           2772  /* s32 */
#define KK_LIGHT_POS                2776  /* mVec3_c: the middle of the body */
#define KK_LIGHT_POS_Y              2780  /* f32 (by use) */
#define KK_LIGHT_POS_Z              2784  /* f32 (by use) */
#define KK_SHELL_LIGHT_POS          2788  /* mVec3_c: ... of the shell */
#define KK_SHELL_LIGHT_POS_Y        2792  /* f32 (by use) */
#define KK_SHELL_LIGHT_POS_Z        2796  /* f32 (by use) */
#define KK_EF_NAMES                 2800  /* char * [19]: the effects' names */
#define KK_EFS                      2804  /* levelEffect_c [3] */
#define KK_EF_SPIN                  3100  /* EFS + 1 */
#define KK_EF_SPIN_2                3396  /* EFS + 2 */
#define KK_VOICES                   3692  /* the voices: { the sound, its frame } [15] */
/*   its virtual functions (the slot in the vtable) */
#define VT_KK_REMOVE_CC             152
#define VT_KK_REVIVE_CC             156
#define VT_KK_CHANGE_STATE          212
#define VT_KK_SET_FUMI_DAMAGE       756
#define VT_KK_SET_FUMI_DEAD         760
#define VT_KK_SET_FIRE_DAMAGE       764
#define VT_KK_SET_FIRE_DEAD         768
#define VT_KK_SET_STAR_DAMAGE       788
#define VT_KK_SET_STAR_DEAD         792
#define VT_KK_SET_QUAKE_DAMAGE      796
#define VT_KK_SET_QUAKE_DEAD        800
#define VT_KK_SET_SHELL_DAMAGE      804
#define VT_KK_SET_SHELL_DEAD        808
#define VT_KK_DAMAGE_SVO            904
#define VT_KK_DAMAGE_LVO            908
#define VT_KK_INIT_STAR_HIT         1068
#define VT_KK_EXEC_STAR_HIT         1072
#define VT_KK_FIN_STAR_HIT          1076
#define VT_KK_TURN_TO_TARGET        1152
#define VT_KK_CALC_BODY             1156
#define VT_KK_CALC_SHELL            1160
#define VT_KK_DRAW_BODY             1164
#define VT_KK_DRAW_SHELL            1168
#define VT_KK_BATTLE                1172
#define VT_KK_CALC_HEAD             1176
#define VT_KK_ATTACK_TIME           1180
#define VT_KK_ATTACK_REST           1184
#define VT_KK_AIM_TIME_NORMAL       1188
#define VT_KK_AIM_TIME_LAST         1192
#define VT_KK_SET_SHOTS             1200
#define VT_KK_GRAVITY               1204
#define VT_KK_NORMAL_SCALE          1208
#define VT_KK_LAST_SECTION          1212
#define VT_KK_ATTACK_MORE           1216
#define VT_KK_TURN_SPEED            1220
#define VT_KK_SQUASH_TIME           1224
#define VT_KK_CREATE_BULLET         1228
#define VT_KK_WAND_JOINT            1232
#define VT_KK_WAND_OFFSET           1236
#define VT_KK_SHELL_OUT_INIT        1240
#define VT_KK_SHELL_IN_INIT         1244
#define VT_KK_JUMP_WIDTH            1248
#define VT_KK_GET_WAND              1252
#define VT_KK_SHOOT_EFFECT          1256
#define VT_KK_SHOOT_SE              1260
#define VT_KK_GET_HEAD              1264
#define VT_KK_CALC_BODY_LIGHT       1268
#define VT_KK_SHOOT                 1272
#define VT_KK_BODY_OUT_FRAME        1284
#define VT_KK_SHELL_OFF_FRAME       1288
#define VT_KK_IS_SHELL_OUT_FRAME    1292
#define VT_KK_AIM_FRAME             1296
#define VT_KK_SHOOT_FRAME           1300
#define VT_KK_SQUASH                1304
#define VT_KK_SQUASH_WAIT           1308
#define VT_KK_SIDE_ANGLE            1312
#define VT_KK_SHELL_IN_UP           1316
#define VT_KK_JUMP_EFFECT           1320
#define VT_KK_AIR_EFFECT            1324
#define VT_KK_LAND_EFFECT           1328
#define VT_KK_SHELL_LAND_EFFECT     1332
#define VT_KK_BURN_EFFECT           1336
#define VT_KK_DAMAGE_EFFECT         1340
#define VT_KK_SHELL_IN_EFFECT       1344
#define VT_KK_SHELL_SPIN_EFFECT     1348
#define VT_KK_SHELL_RUN_EFFECT      1352
#define VT_KK_DIE_SHELL_EFFECT      1364
#define VT_KK_IKAKU_EFFECT          1368
#define VT_KK_JUMP_SE               1372
#define VT_KK_LAND_SE               1376
#define VT_KK_SHELL_LAND_SE         1380
#define VT_KK_SHELL_IN_SE           1384
#define VT_KK_SHELL_OUT_SE          1388
#define VT_KK_SHELL_ROLL_SE         1392
#define VT_KK_SHELL_OUT_EVENT       1396
#define VT_KK_AIM_EFFECT            1400
#define VT_KK_AWAKE_VO              1404
#define VT_KK_IKAKU_VO              1408
#define VT_KK_ATTACK_VO             1420
#define VT_KK_SHELL_OUT_VO          1424
#define VT_KK_DEAD_VO               1428
#define VT_KK_DEMO_AWAKE            1500
#define VT_KK_DEMO_IKAKU            1504
/* ---- the entries of an animation: an object each (+ 4, 56 bytes) */
#define CE_BOUND                    4     /* the first: bound */
#define CE_BOUND_1                  60    /* the second */
/* ---- the waiting animations' names */
#define AW_TURN                     4     /* u32 (by use) */
/* ---- the jumps' animations and speeds */
#define AJ_JUMP_ST                  0     /* u32 (by use) */
#define AJ_JUMP                     4     /* u32 (by use) */
#define AJ_BIG_JUMP_ST              8     /* u32 (by use) */
#define AJ_BIG_JUMP                 12    /* u32 (by use) */
#define AJ_LAND                     16    /* u32 (by use) */
#define AJ_JUMP_VX                  20    /* f32: the speeds, then (+ 36) in the last section of its life */
#define AJ_JUMP_VY                  24    /* f32 (by use) */
#define AJ_BIG_JUMP_VX              28    /* f32 (by use) */
#define AJ_BIG_JUMP_VY              32    /* f32 (by use) */
#define AJ_JUMP_VX_LAST             36    /* f32 (by use) */
#define AJ_JUMP_VY_LAST             40    /* f32 (by use) */
#define AJ_BIG_JUMP_VX_LAST         44    /* f32 (by use) */
#define AJ_BIG_JUMP_VY_LAST         48    /* f32 (by use) */
/* ---- the attack's animations */
#define AA_BEGIN                    0     /* u32 (by use) */
#define AA_SEARCH                   4     /* u32 (by use) */
#define AA_ATTACK                   8     /* u32 (by use) */
#define AA_END                      12    /* u32 (by use) */
#define AA_CLR                      16    /* the wand's colours (or 0) */
/* ---- the damage's animations */
#define AD_HIT                      0     /* u32 (by use) */
#define AD_SQUASH                   4     /* u32 (by use) */
#define AD_SHELL_IN                 8     /* u32 (by use) */
#define AD_SHELL_OUT                12    /* u32 (by use) */
#define AD_SHELL_IN_2               16    /* u32 (by use) */
#define AD_SHELL_OUT_2              20    /* u32 (by use) */
/* ---- the demo's animations */
#define AE_WAIT                     0     /* u32 (by use) */
#define AE_AWAKE                    4     /* u32 (by use) */
#define AE_AWAKE_WAIT               8     /* u32 (by use) */
#define AE_IKAKU                    12    /* u32 (by use) */
#define AE_IKAKU_WAIT               16    /* u32 (by use) */
/* ---- the effects' names */
#define EN_SHELL_SPIN               0     /* u32 (by use) */
#define EN_JUMP                     4     /* u32 (by use) */
#define EN_FUMI                     8     /* u32 (by use) */
#define EN_BURN                     12    /* u32 (by use) */
#define EN_DAMAGE                   20    /* u32 (by use) */
#define EN_SHELL_IN                 24    /* u32 (by use) */
#define EN_AIR                      28    /* u32 (by use) */
#define EN_SHELL_LAND               32    /* u32 (by use) */
#define EN_SHELL_LAND_2             36    /* u32 (by use) */
#define EN_SHELL_RIGHT              40    /* u32 (by use) */
#define EN_SHELL_LEFT               44    /* u32 (by use) */
#define EN_TURN_RIGHT               48    /* u32 (by use) */
#define EN_TURN_LEFT                52    /* u32 (by use) */
#define EN_SHELL_RUN                56    /* u32 (by use) */
#define EN_DEAD_TOWER               60    /* u32 (by use) */
#define EN_DEAD_CASTLE              64    /* u32 (by use) */
#define EN_WALL                     68    /* u32 (by use) */
#define EN_AIR_2                    72    /* u32 (by use) */
/* ---- the voices: { u32 the sound, f32 its frame } [15] */
#define VO_SE_0                     0     /* u32 (by use) */
#define VO_FRAME_0                  4     /* f32 (by use) */
#define VO_SE_5                     40    /* u32 (by use) */
#define VO_SE_6                     48    /* u32 (by use) */
#define VO_SE_7                     56    /* u32 (by use) */
#define VO_FRAME_7                  60    /* f32 (by use) */
#define VO_SE_8                     64    /* u32 (by use) */
#define VO_SE_9                     72    /* u32 (by use) */
#define VO_SE_10                    80    /* u32 (by use) */
#define VO_SE_11                    88    /* u32 (by use) */
/* ---- FumiCheckBase_c */
/*   its virtual functions (the slot in the vtable) */
#define VT_FP_DTOR                  8
/* ---- dIggyWanKusari_c */
#define IK_HEAP_USED                20    /* dHeapAllocator_c (+ 0) */
#define IK_NUM                      28    /* s32: its links */
#define IK_FIRST                    32    /* the first link */
#define IK_OWNER                    36    /* daObjIggyWanwan_c */
#define IK_STATE_MNG                40    /* the state manager */
/* ---- a link of it (by use, 140 bytes) */
#define IL_RES                      0     /* ResFile */
#define IL_MDL                      4     /* m3d::smdl_c */
#define IL_U32_16                   16    /* u32 (by use) */
#define IL_SRT                      20    /* m3d::anmTexSrt_c */
#define IL_SRT_HEAP                 24    /* u32 (by use) */
#define IL_SRT_OBJ                  28    /* u32 (by use) */
#define IL_SRT_ALLOCATOR            32    /* (by use) */
#define IL_SRT_OBJS                 60    /* u32 (by use) */
#define IL_MODE                     64    /* u8 */
#define IL_POS                      68    /* mVec3_c */
#define IL_SPEED                    80    /* mVec3_c */
#define IL_ANG_X                    92    /* mAng3_c */
#define IL_ANG_Y                    94    /* u16 (by use) */
#define IL_ANG_Z                    96    /* u16 (by use) */
#define IL_NO                       100   /* s32 */
#define IL_END_A                    104   /* mVec3_c: its two ends */
#define IL_END_A_Y                  108   /* f32 (by use) */
#define IL_END_A_Z                  112   /* f32 (by use) */
#define IL_END_B                    116   /* mVec3_c */
#define IL_END_B_Y                  120   /* f32 (by use) */
#define IL_END_B_Z                  124   /* f32 (by use) */
#define IL_GONE                     128   /* s32 */
#define IL_PREV                     132   /* u32 (by use) */
#define IL_NEXT                     136   /* u32 (by use) */
/* ---- OBJ_IGGY_WANWAN, the fields used here (by use) */
#define IO_ANG_Y                    258   /* s16 */
#define IO_PULL                     1580  /* mVec3_c: the chain's end at the chain chomp */
#define IO_PULL_Y                   1584  /* f32 (by use) */
#define IO_PULL_Z                   1588  /* f32 (by use) */
#define IO_STAKE                    1592  /* mVec3_c: its other end */
#define IO_STAKE_Y                  1596  /* f32 (by use) */
#define IO_STAKE_Z                  1600  /* f32 (by use) */
#define IO_WAN                      1628  /* mVec3_c: the chain chomp */
#define IO_WAN_Y                    1632  /* f32 (by use) */
#define IO_WAN_Z                    1636  /* f32 (by use) */
#define IO_GROUND_Y                 1932  /* f32 */
/* ---- dWanKusari_c */
#define WK_HEAP_USED                20    /* dHeapAllocator_c (+ 0) */
#define WK_NUM_A                    28    /* s32: its links ... */
#define WK_NUM_B                    32    /* s32: ... and more of them */
#define WK_FIRST                    36    /* the first link */
#define WK_OWNER                    40    /* daEnWanWan_c */
#define WK_STATE_MNG                44    /* the state manager */
/* ---- a link of it (by use, 88 bytes) */
#define WL_RES                      0     /* ResFile */
#define WL_MDL                      4     /* m3d::smdl_c */
#define WL_ANG_Y                    42    /* s16 */
#define WL_NO                       48    /* s32 */
#define WL_END_A                    52    /* mVec3_c: its two ends */
#define WL_END_A_Y                  56    /* f32 (by use) */
#define WL_END_A_Z                  60    /* f32 (by use) */
#define WL_END_B                    64    /* mVec3_c */
#define WL_END_B_Y                  68    /* f32 (by use) */
#define WL_END_B_Z                  72    /* f32 (by use) */
#define WL_GONE                     76    /* s32 */
#define WL_PREV                     80    /* u32 (by use) */
#define WL_NEXT                     84    /* u32 (by use) */
/* ---- EN_WANWAN, the fields used here (by use) */
#define WO_ANG_Y                    258   /* s16 */
#define WO_PULL                     1564  /* mVec3_c: the chain's end at the chain chomp */
#define WO_PULL_Y                   1568  /* f32 (by use) */
#define WO_PULL_Z                   1572  /* f32 (by use) */
#define WO_STAKE                    1576  /* mVec3_c: its other end */
#define WO_STAKE_Y                  1580  /* f32 (by use) */
#define WO_STAKE_Z                  1584  /* f32 (by use) */
#define WO_WAN                      1612  /* mVec3_c: the chain chomp */
#define WO_WAN_Y                    1616  /* f32 (by use) */
#define WO_WAN_Z                    1620  /* f32 (by use) */
/* ---- a track: a list of keys (by use) */
#define KL_FIRST                    8     /* u32 (by use) */
#define KL_LAST                     16    /* u32 (by use) */
#define KL_COUNT                    24    /* u32 */
/* ---- a key (by use) */
#define KN_NEXT                     8     /* u32 (by use) */
#define KN_VALUE                    12    /* s32 or f32 */
#define KN_SLOPE                    16    /* f32/u32 (by use) */
#define KN_TIME                     20    /* f32 */
/* ---- a key of a vector track (by use) */
#define KV_VALUE                    12    /* mVec3_c */
#define KV_VALUE_Y                  16    /* f32 (by use) */
#define KV_VALUE_Z                  20    /* f32 (by use) */
#define KV_SLOPE                    24    /* mVec3_c */
#define KV_SLOPE_Y                  28    /* f32 (by use) */
#define KV_SLOPE_Z                  32    /* f32 (by use) */
#define KV_TIME                     36    /* f32 */
/* ---- a vector track (by use) */
#define KW_FIRST                    8     /* u32 (by use) */
#define EF_SIZE                     296   /* sizeof(a level effect) */
#define KK_SIZE                     3696  /* sizeof(dEnTorideKokoopa_c) */
/* ---- flags and buttons */
#define PROP_8                      0x8u
#define PROP_200                    0x200u
#define SHOW_BODY                   0x1u
#define SHOW_SHELL                  0x2u
#define WK_UNROLL           8
#define BIAS_HI             0x43300000u         /* an int as a double: 2^52 ... */
#define SIGN_BIT            0x80000000u         /* ... its low word (with the sign turned) */
#define SE_VOC_NO_SOUND     1097                /* (SOUND_e: no voice) */
/* sDeathInfoData: f32 [3] the speeds, the fastest fall; ... */
#define DI_ACCEL_Y          12                  /* f32 */
#define DI_SPEED_MAX_Y      8                   /* f32 */
#define DI_STATE            16                  /* const sStateIDIf_c * */
#define DI_SCORE            20                  /* s32 */
#define DI_18               24
#define DI_DIR              28                  /* u8 */
#define DI_KILLED_BY        29                  /* u8 */
/* profiles (f_profile_name): the bosses in the towers, and Kamek */
#define PROF_KAMECK         195                 /* EN_BOSS_KAMECK */
#define PROF_TOWER_FIRST    241                 /* EN_BOSS_LARRY ... EN_BOSS_LUDWIG */
#define PROF_TOWER_END      248
#define PROF_LEMMY_BALL     252                 /* (of the castles: the same answer as the rest) */
#define PROF_OBJ_LUDWIG     255
#define PROF_CASTLE_LUDWIG  256
#define AC_DIRECTION        840                 /* dActor_c: u8 mDirection */
#define VT_AC_KILLED_BOSS   284                 /* (by use) */
#define IL_SIZE             140                 /* a link of dIggyWanKusari_c */
#define WL_SIZE             88                  /* a link of dWanKusari_c */
#define KK_SLOT_FRAMES      40                  /* (800AA5D0, by use) */
#define KK_TURN_SPEED       2048                /* angle, each frame */
#define KK_SIDE_ANGLE       0x2000u             /* 45 degrees */
#define KK_AIM_FRAMES       50
#define KK_TENMETSU_FRAMES  24                  /* the damage colours */
#define KK_SQUASH_FRAMES    20
#define AM_GOAL             24                  /* dActorMng_c: the goal's actor (by use) */
#define VOICE_SIZE          8
#define UNIT_SOLID          1                   /* dBc_c::getUnitType's bits (by use) */
#define UNIT_8000           0x8000u
#define ENEMY_TOTAL_SCORE   5                   /* (SCORE_TYPE, by use) */
#define TURN_AIR            1024                /* angles: in the air, each frame */
#define TILT_STEP           128
#define SHELL_BOUNDS        4
#define SHELL_TURNS_MIN     5
#define SHELL_TURNS_MAX     6
#define DIE_FRAMES          60
#define BGM_2048            2048                /* SndSceneMgr: a jingle's bit (by use) */
#define HEAP_ALIGN          32
#define CHAIN_ANGLE         0x3A00u             /* the chain's slope from the stake */
/* SOUND_e */
#define SE_BOSS_CMN_JUMP_M          1286
#define SE_BOSS_CMN_SMART_LAND      1288
#define SE_BOSS_CMN_SHELL_IN        1291
#define SE_BOSS_CMN_SHELL_OUT       1292
#define SE_BOSS_CMN_SMART_SHELL_LAND 1293
#define SE_BOSS_CMN_SMART_SHELL_ROLL 1295
#define HEAD_TURN           768                 /* the angles: 0x10000 a turn */
#define HEAD_ANG_MAX        0x1800u
#define SHELL_SPIN_ADD      512
#define SHELL_SPIN_MAX      0x1800u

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
#define FABS(d, s)          (FU(d) = FU(s) & 0x7FFFFFFFFFFFFFFFull)
#define FCTIWZ(d, s)        (FU(d) = fctiw_bits(F(s), 1))
#define FILLF(dst, n, count)       ku_fillf(ctx, base, (dst), (n), (count))
#define CR_LT               CR_BIT(ctx, 0)                                  /* the last compare's result */
#define CR_GT               CR_BIT(ctx, 1)
#define CR_EQ               CR_BIT(ctx, 2)
#define FCMP(a, b)          cr_fcmp(ctx, 0, (a), (b))                       /* fcmpo */
#define FLT(a, b)           (FCMP(a, b), CR_LT)
#define FGT(a, b)           (FCMP(a, b), CR_GT)
#define FGE(a, b)           (FCMP(a, b), CR_SETBIT(ctx, 2, CR_GT | CR_EQ), CR_EQ)   /* fcmpo; cror eq, gt, eq */
#define FLE(a, b)           (FCMP(a, b), CR_SETBIT(ctx, 2, CR_LT | CR_EQ), CR_EQ)   /* fcmpo; cror eq, lt, eq */
#define ADDIC(d, a, k)      ku_addic(ctx, (d), (a), (k))                    /* (with CA) */
#define SRAWI(d, a, n)      ku_srawi(ctx, (d), (a), (n))
#define SLW(v, n)           (((n) & 63) > 31 ? 0u : (v) << ((n) & 63))
static inline void ku_copyf(GM_CTX, int n, gptr dst, gptr src, uint32_t count) { for (uint32_t i = 0; i < count; i++) { LFS(n, src + 4 * i); STFS(dst + 4 * i, n); } }
static inline void ku_fillf(GM_CTX, gptr dst, int n, uint32_t count) { for (uint32_t i = 0; i < count; i++) STFS(dst + 4 * i, n); }
static inline void ku_addic(ppc_context *ctx, int d, int a, uint32_t k) { const uint32_t v = R(a); R(d) = v + k; ctx->xer_ca = R(d) < v; }
static inline void ku_srawi(ppc_context *ctx, int d, int a, int n) {
    const int32_t v = (int32_t)R(a); ctx->xer_ca = v < 0 && ((uint32_t)v & ((1u << n) - 1)) != 0; R(d) = (uint32_t)(v >> n);
}
static inline void ku_addze(ppc_context *ctx, int d, int a) { const uint64_t t = (uint64_t)R(a) + ctx->xer_ca; R(d) = (uint32_t)t; ctx->xer_ca = (uint32_t)(t >> 32); }
static inline void ku_adde(ppc_context *ctx, int d, int a, int b) { const uint64_t t = (uint64_t)R(a) + R(b) + ctx->xer_ca; R(d) = (uint32_t)t; ctx->xer_ca = (uint32_t)(t >> 32); }
static inline void ku_subfc(ppc_context *ctx, int d, uint32_t a, uint32_t b) { R(d) = b - a; ctx->xer_ca = b >= a; }
/* a virtual call: the vtable (at obj + vt), the function through r12 and CTR; r3 is already the
   object. VTAIL: the tail call (LR stays the caller's) */
#define VCALL(ra, obj, vt, slot)  ku_vcall(ctx, base, (ra), (obj) + (vt), (slot))
#define VTAIL(obj, vt, slot)      ku_vtail(ctx, base, (obj) + (vt), (slot))
static inline void ku_vtail(GM_CTX, gptr p, uint32_t slot) {
    R(12) = gm_u32(p); R(12) = gm_u32(R(12) + slot); ctx->ctr = R(12); ppc_call_indirect(ctx, base, ctx->ctr);
}
static inline void ku_vcall(GM_CTX, uint32_t ra, gptr p, uint32_t slot) { ctx->lr = ra; ku_vtail(GM_PASS, p, slot); }
/* a framed native that saves through _savegpr: r11 ends as the epilogue leaves it (sp + off) */
typedef struct { ppc_context *c; uint32_t v; } ku_r11_t;
static inline void ku_r11_end(ku_r11_t *e) { e->c->r[11] = e->v; }
#define SAVEGPR_FN(a, off)  I2_FN(a); ku_r11_t ku_r11_ __attribute__((cleanup(ku_r11_end))) = { ctx, gm_frame_sp + (off) }

/* ================================================================== dEnTorideKokoopa_c, the Koopalings in the towers and the castles, and Kamek */
/* ---- pieces the compiler repeats (the registers end as it leaves them) */
/* words through registers: every one loaded, then every one stored */
static inline void ku_copy_words(GM_CTX, gptr dst, gptr src, const uint8_t *regs, int n) {
    for (int k = 0; k < n; k++) R(regs[k]) = gm_u32(src + 4 * k);
    for (int k = 0; k < n; k++) gm_set_u32(dst + 4 * k, R(regs[k]));
}
/* a StateID's three methods (pointers to members, read from the stack at sp) into it */
#define STATE_ID_SIZE       64
#define STATE_TABLE_SIZE    36                  /* three pointers to members: finalize, execute, initialize */
static void ku_state_methods(GM_CTX, gptr sp) {
    static const struct { uint8_t r, from; } out[8] = { {12, 7}, {11, 8}, {10, 3}, {9, 4}, {8, 5}, {7, 0}, {6, 1}, {0, 2} };
    for (int i = 0; i < 8; i++) R(out[i].r) = gm_u32(sp + 4 * out[i].from);
}
static void ku_set_methods(GM_CTX, gptr id, uint32_t first) {
    static const uint8_t in[8] = { 12, 11, 10, 9, 8, 7, 6, 0 };
    gm_set_u32(id + 12, first);
    for (int i = 0; i < 8; i++) gm_set_u32(id + 16 + 4 * i, R(in[i]));
}

/* a vector's three floats, through the registers given */
#define LFV(a, x, y, z)     do { const gptr v_ = (a); LFS(x, v_); LFS(y, v_ + 4); LFS(z, v_ + 8); } while (0)
#define STFV(a, x, y, z)    do { const gptr v_ = (a); STFS(v_, x); STFS(v_ + 4, y); STFS(v_ + 8, z); } while (0)
/* 0x800A8710: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void kk_baseID_0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800A8720: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void kk_baseID_1(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800A8730: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void kk_baseID_2(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800A8740: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void kk_baseID_3(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800A8750: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void kk_baseID_4(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800A8760: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void kk_baseID_5(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800A8770: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void kk_baseID_6(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800A8780: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void kk_baseID_7(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800A8790: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void kk_baseID_8(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800A87A0: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void kk_baseID_9(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800A87B0: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void kk_baseID_10(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800A87C0: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void kk_baseID_11(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800A87D0: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void kk_baseID_12(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800A87E0: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void kk_baseID_13(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800A87F0: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void kk_baseID_14(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800A8800: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void kk_baseID_15(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800A8810: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void kk_baseID_16(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800A8820: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void kk_baseID_17(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800A8830: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void kk_baseID_18(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800A8840: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void kk_baseID_19(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800A8850: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void kk_baseID_20(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800A8860: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void kk_baseID_21(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800A8870: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void kk_baseID_22(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800A8880: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void kk_baseID_23(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x800A8890: (by use) a state's baseID: none (dStateBase_c::mNoState) */
static void kk_baseID_24(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* an animation by its name (r4) on a model: the resource (kept at tmp), bound (once: one time only), on
   the model with a blend, at a rate. ra: the return addresses */
static void kk_set_anm(GM_CTX, const uint32_t *ra, gptr res, gptr mdl, gptr anm, gptr tmp, uint32_t once, gptr blend, gptr rate) {
    R(3) = res; BL(ra[0], hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(tmp, R(3));
    R(3) = anm; R(4) = mdl; R(5) = tmp; R(6) = once; BL(ra[1], hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, blend);
    R(3) = mdl; R(4) = anm; BL(ra[2], hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, rate);
    R(3) = anm; BL(ra[3], hle_setUpdateRate__Q23m3d6banm_cFf);
}
#define KK_ANIM(o, part, tmp, once, blend, rate, ...) do { const uint32_t ra_[4] = { __VA_ARGS__ }; \
    kk_set_anm(GM_PASS, ra_, (o) + KK_RES, (o) + KK_##part##MDL, (o) + KK_##part##ANM, (tmp), (once), (blend), (rate)); } while (0)
/* ... and the demo's face of the same name (r4, with the body's model) */
static void kk_set_pat(GM_CTX, const uint32_t *ra, gptr o, gptr tmp, uint32_t once) {
    R(3) = o + KK_RES; BL(ra[0], hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(o + KK_PAT_RES, R(3));
    R(4) = o + KK_MDL; R(5) = tmp; R(6) = 0;
    gm_set_u32(tmp, R(3));
    R(3) = o + KK_PAT; R(7) = once; BL(ra[1], hle_bindEntry__Q23m3d11anmTexPat_cFv);
    LFS(1, F_0);
    R(3) = o + KK_MDL; R(4) = o + KK_PAT; BL(ra[2], hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, F_1);
    R(3) = o + KK_PAT; R(4) = 0; BL(ra[3], hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
}
/* fall and move; stand on the ground */
static void kk_move(GM_CTX, gptr o, uint32_t ra_speed, uint32_t ra_move) {
    R(3) = o; BL(ra_speed, hle_HandleYSpeed);
    R(3) = o; BL(ra_move, hle_doSpriteMovement);
}
static void kk_stand(GM_CTX, gptr o, uint32_t ra) {
    R(3) = o + KK_BC; BL(ra, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) { LFS(0, F_0); STFS(o + KK_SPEED_Y, 0); }
}
/* is it in a state (r0: 1 or 0), by the state manager's ID now */
static int kk_in_state(GM_CTX, gptr o, gptr state, uint32_t ra_id, uint32_t ra_equal) {
    R(3) = o + KK_STATE_MNG; VCALL(ra_id, o, KK_STATE_MNG, VT_SM_GET_STATE_ID);
    R(4) = state; VCALL(ra_equal, R(3), 0, VT_SI_IS_EQUAL);
    R(0) = 0u - R(3); R(0) = R(0) | R(3); R(0) = R(0) >> 31;
    return CMPS(R(0), 0) != 0;
}
#define KK_CHANGE_STATE(o, state, ra)  do { R(3) = (o); R(4) = (state); VCALL((ra), (o), KK_VTABLE, VT_KK_CHANGE_STATE); } while (0)
/* 0x800A88A0: dEnTorideKokoopa_c::dEnTorideKokoopa_c */
static void kk_ctor(GM_CTX) {
    SAVEGPR_FN(0x800A88A0u, 32);
    NV_R(27, R(3));
    BL(0x800A88BCu, hle_fn_800983C0);
    NV_R(29, 0);
    R(3) = VT_KK;
    gm_set_u32(R(27) + KK_VTABLE, R(3));
    R(3) = R(27) + KK_MDL;
    gm_set_u32(R(27) + KK_RES, R(29));
    BL(0x800A88D8u, hle___ct__Q23m3d5mdl_cFv);
    NV_R(28, R(27) + KK_ANM);
    R(3) = R(28); BL(0x800A88E4u, hle___ct__Q23m3d6fanm_cFv);
    NV_R(30, M3D_ANM_CHR_C_VT);
    gm_set_u32(R(28) + BA_VTABLE, R(30));
    NV_R(31, VT_BANM);
    R(3) = R(27) + KK_CLR_ALLOCATOR;
    gm_set_u32(R(27) + KK_CLR, R(31));
    gm_set_u32(R(27) + KK_CLR_HEAP, R(29));
    gm_set_u32(R(27) + KK_CLR_OBJ, R(29));
    BL(0x800A890Cu, hle___ct__12mAllocator_cFv);
    gm_set_u32(R(27) + KK_CLR_OBJS, R(29));
    R(3) = VT_ANM_MAT_CLR;
    gm_set_u32(R(27) + KK_CLR, R(3));
    R(3) = R(27) + KK_PAT_ALLOCATOR;
    gm_set_u32(R(27) + KK_PAT_RES, R(29));
    gm_set_u32(R(27) + KK_PAT, R(31));
    gm_set_u32(R(27) + KK_PAT_HEAP, R(29));
    gm_set_u32(R(27) + KK_PAT_OBJ, R(29));
    BL(0x800A8934u, hle___ct__12mAllocator_cFv);
    gm_set_u32(R(27) + KK_PAT_OBJS, R(29));
    R(3) = VT_ANM_TEX_PAT;
    gm_set_u32(R(27) + KK_PAT, R(3));
    R(3) = R(27) + KK_SHELL_MDL; BL(0x800A894Cu, hle___ct__Q23m3d5mdl_cFv);
    NV_R(28, R(27) + KK_SHELL_ANM);
    R(3) = R(28); BL(0x800A8958u, hle___ct__Q23m3d6fanm_cFv);
    R(0) = 1;
    gm_set_u32(R(28) + BA_VTABLE, R(30));
    R(3) = R(27) + KK_WAND_CC;
    gm_set_u32(R(27) + KK_ANMS_WAIT, R(29));
    gm_set_u32(R(27) + KK_ANMS_JUMP, R(29));
    gm_set_u32(R(27) + KK_ANMS_ATTACK, R(29));
    gm_set_u32(R(27) + KK_ANMS_DAMAGE, R(29));
    gm_set_u32(R(27) + KK_ANMS_DEMO, R(29));
    gm_set_u32(R(27) + KK_BULLET_ID, R(29));
    gm_set_u32(R(27) + KK_ATTACK_MORE, R(29));
    gm_set_u16(R(27) + KK_HEAD_ANG, (uint16_t)R(29));
    gm_set_u16(R(27) + KK_HEAD_ANG_TO, (uint16_t)R(29));
    gm_set_u32(R(27) + KK_SHOW, R(0));
    BL(0x800A8990u, hle___ct__13ActivePhysicsFv);
    NV_R(28, R(27) + KK_EF_BURN);
    R(3) = R(28); BL(0x800A899Cu, hle___ct__Q23EGG6EffectFv);
    NV_R(30, R(27) + KK_EF_DAMAGE);
    NV_R(31, LEVEL_EFFECT_VT);
    gm_set_u32(R(28) + EF_VTABLE, R(31));
    R(3) = R(30);
    gm_set_u32(R(28) + EF_LV_276, R(29));
    gm_set_u32(R(28) + EF_LV_280, R(29));
    gm_set_u8(R(28) + EF_LV_ON, (uint8_t)R(29));
    gm_set_u8(R(28) + EF_LV_USED, (uint8_t)R(29));
    gm_set_u32(R(28) + EF_LV_288, R(29));
    gm_set_u32(R(28) + EF_LV_292, R(29));
    BL(0x800A89CCu, hle___ct__Q23EGG6EffectFv);
    LFS(0, F_1_KK);
    R(0) = (uint32_t)-1;
    gm_set_u32(R(30) + EF_VTABLE, R(31));
    R(3) = R(27) + KK_EFS;
    R(4) = KK_EFFECT_CTOR;
    R(5) = LEVEL_EFFECT_DTOR;
    gm_set_u32(R(30) + EF_LV_276, R(29));
    R(6) = EF_SIZE;
    R(7) = 3;
    gm_set_u32(R(30) + EF_LV_280, R(29));
    gm_set_u8(R(30) + EF_LV_ON, (uint8_t)R(29));
    gm_set_u8(R(30) + EF_LV_USED, (uint8_t)R(29));
    gm_set_u32(R(30) + EF_LV_288, R(29));
    gm_set_u32(R(30) + EF_LV_292, R(29));
    STFS(R(27) + KK_ANM_RATE, 0);
    gm_set_u32(R(27) + KK_LIGHT_NO, R(0));
    gm_set_u32(R(27) + KK_SHELL_LIGHT_NO, R(0));
    gm_set_u32(R(27) + KK_EF_NAMES, R(29));
    BL(0x800A8A20u, __construct_array_802DC9A0);
    LFS(2, R(27) + KK_POS);
    R(0) = ENEMY_TOTAL_SCORE;
    LFS(1, R(27) + KK_POS_Y);
    R(3) = 4;
    LFS(0, R(27) + KK_POS_Z);
    gm_set_u32(R(27) + KK_VOICES, R(29));
    STFV(R(27) + KK_HEAD, 2, 1, 0);
    gm_set_u32(R(27) + KK_SCORE_TYPE, R(0));
    BL(0x800A8A4Cu, hle___nw__FUl);
    NV_R(28, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(4) = VT_KK_FUMI_CHECK;
        gm_set_u32(R(3), R(4));
    }
    R(3) = gm_u32(R(27) + KK_FUMI_CHECK);
    if (CMPS(R(3), 0) != 0) {
        R(4) = 1; VCALL(0x800A8A84u, R(3), 0, VT_FP_DTOR);
    }
    gm_set_u32(R(27) + KK_FUMI_CHECK, R(28));
    R(3) = R(27);
}

/* 0x800A8AB0: mEf::levelEffect_c::levelEffect_c */
static void kk_effect_ctor(GM_CTX) {
    I2_FN(0x800A8AB0u);
    NV_R(31, R(3));
    BL(0x800A8AC8u, hle___ct__Q23EGG6EffectFv);
    R(0) = 0;
    R(3) = LEVEL_EFFECT_VT;
    gm_set_u32(R(31) + EF_VTABLE, R(3));
    R(3) = R(31);
    gm_set_u32(R(31) + EF_LV_276, R(0));
    gm_set_u32(R(31) + EF_LV_280, R(0));
    gm_set_u8(R(31) + EF_LV_ON, (uint8_t)R(0));
    gm_set_u8(R(31) + EF_LV_USED, (uint8_t)R(0));
    gm_set_u32(R(31) + EF_LV_288, R(0));
    gm_set_u32(R(31) + EF_LV_292, R(0));
}

/* 0x800A8B10: dEnTorideKokoopa_c::~dEnTorideKokoopa_c (deleting) */
static void kk_dtor(GM_CTX) {
    I2_FN(0x800A8B10u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CMPS(R(3), 0) != 0) {
        R(4) = VT_KK;
        gm_set_u32(R(3) + KK_VTABLE, R(4));
        R(3) = R(3) + KK_WAND_CC; BL(0x800A8B4Cu, hle_removeFromList__13ActivePhysicsFv);
        R(3) = R(29) + KK_EFS; R(4) = LEVEL_EFFECT_DTOR; R(5) = EF_SIZE; R(6) = 3; BL(0x800A8B64u, __destroy_arr_802DCA98);
        ADDIC(31, 29, KK_EF_DAMAGE);
        if (CMPS(R(31), 0) != 0 &&
            (R(3) = R(31), R(4) = LEVEL_EFFECT_VT, gm_set_u32(R(31), R(4)), BL(0x800A8B80u, hle_cleanup__Q23mEf13levelEffect_cFv), CMPS(R(31), 0) != 0)) {
            R(3) = R(31); R(4) = 0; BL(0x800A8B94u, hle___dt__Q23EGG6EffectFv);
        }
        ADDIC(31, 29, KK_EF_BURN);
        if (CMPS(R(31), 0) != 0 &&
            (R(3) = R(31), R(4) = LEVEL_EFFECT_VT, gm_set_u32(R(31), R(4)), BL(0x800A8BB0u, hle_cleanup__Q23mEf13levelEffect_cFv), CMPS(R(31), 0) != 0)) {
            R(3) = R(31); R(4) = 0; BL(0x800A8BC4u, hle___dt__Q23EGG6EffectFv);
        }
        R(3) = R(29) + KK_WAND_CC; R(4) = (uint32_t)-1; BL(0x800A8BD0u, hle___dt__13ActivePhysicsFv);
        ADDIC(3, 29, KK_SHELL_ANM);
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0; BL(0x800A8BE0u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(29) + KK_SHELL_MDL; R(4) = (uint32_t)-1; BL(0x800A8BECu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + KK_PAT; R(4) = (uint32_t)-1; BL(0x800A8BF8u, hle___dt__Q23m3d11anmTexPat_cFv);
        R(3) = R(29) + KK_CLR; R(4) = (uint32_t)-1; BL(0x800A8C04u, hle___dt__Q23m3d8anmClr_cFv);
        ADDIC(3, 29, KK_ANM);
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0; BL(0x800A8C14u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(29) + KK_MDL; R(4) = (uint32_t)-1; BL(0x800A8C20u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29); R(4) = 0; BL(0x800A8C2Cu, hle_fn_800985B0);
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29); BL(0x800A8C3Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x800A8C60: dEnTorideKokoopa_c::preExecute: the head turns while it lives */
static void kk_preExecute(GM_CTX) {
    I2_FN(0x800A8C60u);
    NV_R(31, R(3));
    BL(0x800A8C78u, hle_fn_80098830);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    if (!kk_in_state(GM_PASS, R(31), KK_STATE_FUMI_HIT, 0x800A8C9Cu, 0x800A8CB4u)) {
        if (!kk_in_state(GM_PASS, R(31), KK_STATE_DIE_FUMI_ST, 0x800A8CD8u, 0x800A8CF0u)) {
            R(3) = R(31); VCALL(0x800A8D14u, R(31), KK_VTABLE, VT_KK_NORMAL_SCALE);
            FILLF(R(31) + KK_SCALE, 1, 3);
        }
    }
    R(3) = R(31); VCALL(0x800A8D34u, R(31), KK_VTABLE, VT_KK_CALC_HEAD);
    R(3) = gm_u32(R(31) + KK_LIFE);
    R(0) = gm_u32(R(3) + LF_LIFE);
    if (CMPS(R(0), 0) > 0) {
        R(4) = (uint32_t)(int32_t)gm_s16(R(31) + KK_HEAD_ANG_TO);
        R(3) = R(31) + KK_HEAD_ANG; R(5) = HEAD_TURN; BL(0x800A8D54u, hle_SmoothRotation__FPsss);
    }
    R(3) = 1;
}

/* 0x800A8D70: (by use) 1 */
static void kk_normalScale(GM_CTX) {
    LFS(1, F_1_KK);
}

/* 0x800A8D80: (by use) (empty) */
static void kk_calcHead(GM_CTX) { }

/* 0x800A8D90: dEnTorideKokoopa_c::postExecute: the burn, the wand's collider */
static void kk_postExecute(GM_CTX) {
    I2_FN(0x800A8D90u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(4), 2) == 0) {
        R(4) = gm_u32(R(3) + KK_FIRE_TIME);
        if (CMPS(R(4), 0) > 0) {
            R(0) = R(4) - 1;
            gm_set_u32(R(3) + KK_FIRE_TIME, R(0));
            VCALL(0x800A8DD8u, R(3), KK_VTABLE, VT_KK_BURN_EFFECT);
        }
        R(3) = R(30) + KK_WAND_CC; BL(0x800A8DE0u, hle_clear__13ActivePhysicsFv);
    }
    R(3) = R(30); R(4) = R(31); BL(0x800A8DECu, hle_fn_80098900);
}

/* 0x800A8E10: dEnTorideKokoopa_c::draw: the body and the shell that show */
static void kk_draw(GM_CTX) {
    I2_FN(0x800A8E10u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + KK_SHOW);
    R(0) = R(0) & SHOW_BODY;
    if (CMPS(R(0), 0) != 0) {
        VCALL(0x800A8E40u, R(3), KK_VTABLE, VT_KK_DRAW_BODY);
    }
    R(0) = gm_u32(R(31) + KK_SHOW);
    R(0) = R(0) & SHOW_SHELL;
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31); VCALL(0x800A8E60u, R(31), KK_VTABLE, VT_KK_DRAW_SHELL);
    }
    R(3) = 1;
}

/* 0x800A8E80: (by use) (empty) */
static void kk_drawBody(GM_CTX) { }

/* 0x800A8E90: (by use) (empty) */
static void kk_drawShell(GM_CTX) { }

/* 0x800A8EA0: dEnTorideKokoopa_c::finalUpdate: the matrices, the wand, the head, the light */
static void kk_finalUpdate(GM_CTX) {
    I2_FN(0x800A8EA0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + KK_SHOW);
    R(0) = R(0) & SHOW_BODY;
    if (CMPS(R(0), 0) != 0) {
        VCALL(0x800A8ED0u, R(3), KK_VTABLE, VT_KK_CALC_BODY);
        R(4) = R(31); R(3) = sp + 20; VCALL(0x800A8EE8u, R(31), KK_VTABLE, VT_KK_GET_WAND);
        LFS(0, sp + 20);
        R(4) = R(31);
        STFS(R(31) + KK_WAND, 0);
        R(3) = sp + 8;
        LFS(0, sp + 24);
        STFS(R(31) + KK_WAND_Y, 0);
        LFS(0, sp + 28);
        STFS(R(31) + KK_WAND_Z, 0);
        VCALL(0x800A8F18u, R(31), KK_VTABLE, VT_KK_GET_HEAD);
        LFS(0, sp + 8);
        R(3) = R(31);
        STFS(R(31) + KK_HEAD, 0);
        LFS(0, sp + 12);
        STFS(R(31) + KK_HEAD_Y, 0);
        LFS(0, sp + 16);
        STFS(R(31) + KK_HEAD_Z, 0);
        VCALL(0x800A8F44u, R(31), KK_VTABLE, VT_KK_CALC_BODY_LIGHT);
        R(3) = R(31); BL(0x800A8F4Cu, hle_fn_800AA770);
    }
    R(0) = gm_u32(R(31) + KK_SHOW);
    R(0) = R(0) & SHOW_SHELL;
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31); VCALL(0x800A8F6Cu, R(31), KK_VTABLE, VT_KK_CALC_SHELL);
        R(3) = R(31); BL(0x800A8F74u, hle_fn_800AA7B0);
    }
}

/* 0x800A8F90: (by use) (empty) */
static void kk_calcBody(GM_CTX) { }

/* 0x800A8FA0: (by use) the head: its position */
static void kk_getHead(GM_CTX) {
    LFV(R(4) + KK_POS, 2, 1, 0);
    STFV(R(3), 2, 1, 0);
}

/* 0x800A8FC0: (by use) (empty) */
static void kk_calcBodyLight(GM_CTX) { }

/* 0x800A8FD0: (by use) (empty) */
static void kk_calcShell(GM_CTX) { }

/* 0x800A8FE0: (by use) the wand's end: an offset from its joint */
static void kk_getWand(GM_CTX) {
    I2_FN(0x800A8FE0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(4) + KK_MDL; BL(0x800A9004u, hle_fn_80168400);
    R(3) = R(31); VCALL(0x800A9018u, R(31), KK_VTABLE, VT_KK_WAND_JOINT);
    BL(0x800A901Cu, __cvt_fp2unsigned_802DCC4C);
    R(4) = R(3); R(3) = R(31) + KK_MDL; R(5) = sp + 24; BL(0x800A902Cu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(4) = R(31); R(3) = sp + 8; VCALL(0x800A9044u, R(31), KK_VTABLE, VT_KK_WAND_OFFSET);
    R(5) = R(30); R(3) = sp + 24; R(4) = sp + 8; BL(0x800A9054u, PSMTXMultVec_801C1160);
}

/* 0x800A9070: (by use) 0, 18, 0 */
static void kk_wandOffset(GM_CTX) {
    LFS(1, F_0);
    LFS(0, F_18);
    STFV(R(3), 1, 1, 0);
}

/* 0x800A9090: dEnTorideKokoopa_c::isQuakeDamage: on the ground, not in its shell */
static void kk_isQuakeDamage(GM_CTX) {
    I2_FN(0x800A9090u);
    NV_R(31, R(3));
    BL(0x800A90A8u, hle_fn_80098AD0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u8(R(31) + KK_QUAKE_OK);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(31) + KK_SHOW);
    R(0) = R(0) & SHOW_SHELL;
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0;
    } else {
        R(3) = R(31) + KK_STATE_MNG; VCALL(0x800A90F4u, R(31), KK_STATE_MNG, VT_SM_GET_STATE_ID);
        R(4) = KK_STATE_SHELL_OUT; VCALL(0x800A910Cu, R(3), 0, VT_SI_IS_EQUAL);
        R(0) = 0u - R(3);
        R(0) = R(0) | R(3);
        R(0) = R(0) >> 31;
        R(0) = cntlzw(R(0));
        R(3) = R(0) >> 5;
    }
}

/* 0x800A9140: dEnTorideKokoopa_c::hitCallback_PenguinSlide: the player is hurt */
static void kk_hitCallback_PenguinSlide(GM_CTX) {
    I2_FN(0x800A9140u);
    R(4) = R(3);
    R(0) = gm_u32(R(3) + KK_SHOW);
    R(3) = gm_u32(R(5) + CC_OWNER);
    R(5) = 3;
    R(0) = R(0) & SHOW_SHELL;
    if (CMPS(R(0), 0) != 0) {
        R(5) = 2;
    }
    VCALL(0x800A9178u, R(3), AC_VTABLE, VT_AC_SET_DAMAGE);
    R(3) = 1;
}

/* ---- hit: the pieces of set...Damage and set...Dead */
#define PLAYER_MAX          3
#define SCORE_HIT           5
#define SCORE_LAST          6
#define KK_FIRE_FRAMES      60
static void kk_clr_start(GM_CTX, gptr o, uint32_t ra) {                     /* the damage colours from their start */
    LFS(1, F_0);
    R(3) = o + KK_CLR; R(4) = 1; BL(ra, hle_setFrameForEntry__Q23m3d8anmClrFfi);
}
static void kk_score(GM_CTX, gptr o, uint32_t kind, uint32_t ra) {          /* (the player's number: r3 points at it) */
    R(6) = gm_u8(R(3));
    R(6) = (uint32_t)(int32_t)(int8_t)R(6);
    if (CMPU(R(6), PLAYER_MAX) <= 0) {
        LFS(1, SCORE_OFS_X); LFS(2, SCORE_OFS_Y);
        R(3) = gm_u32(SCOREMNG_P); R(4) = o; R(5) = kind; BL(ra, hle_ScoreSet__11dScoreMng_cFP8dActor_cUliff);
    }
}
static void kk_drop_bullet(GM_CTX, gptr o, uint32_t ra_search, uint32_t ra_delete) {
    R(3) = gm_u32(o + KK_BULLET_ID);
    if (CMPS(R(3), 0) != 0) BL(ra_search, hle_search__7fBase_cFUi); else R(3) = 0;
    if (CMPS(R(3), 0) != 0) BL(ra_delete, hle_Delete__7fBase_cFv);
}
/* how it falls: mDeathInfo from a sDeathInfoData (info, also in r10; copied to the stack), away from the player
   (r29) to the side in r30, with the player's number */
static void kk_set_death(GM_CTX, gptr sp, gptr info, uint32_t ra) {
    static const uint8_t regs[7] = { 9, 8, 7, 6, 5, 4, 0 };
    const gptr tmp = sp + 8, o = R(31);
    R(0) = gm_u32(info + DI_DIR); gm_set_u32(tmp + DI_DIR, R(0));
    ku_copy_words(GM_PASS, tmp, info, regs, 7);
    gm_set_u8(tmp + DI_DIR, (uint8_t)R(30));
    VCALL(ra, R(29), AC_VTABLE, VT_AC_GET_PLR_NO);
    R(7) = gm_u8(R(3)); R(6) = 1; R(0) = R(30) & 0xFFu;
    LFV(tmp, 3, 2, 1); LFS(0, tmp + DI_ACCEL_Y);
    R(5) = gm_u32(tmp + DI_STATE); R(4) = gm_u32(tmp + DI_SCORE); R(3) = gm_u32(tmp + DI_18);
    gm_set_u8(o + KK_DEATH_SET, (uint8_t)R(6));
    STFV(o + KK_DEATH_SPEED_X, 3, 2, 1); STFS(o + KK_DEATH_ACCEL_Y, 0);
    gm_set_u32(o + KK_DEATH_STATE, R(5)); gm_set_u32(o + KK_DEATH_SCORE, R(4)); gm_set_u32(o + KK_DEATH_18, R(3));
    gm_set_u8(o + KK_DEATH_DIR, (uint8_t)R(0)); gm_set_u8(o + KK_DEATH_KILLED_BY, (uint8_t)R(7));
    gm_set_u8(tmp + DI_KILLED_BY, (uint8_t)R(7));
}

/* hit: the colours, no collision, the score, its shot gone; on to a state */
static void kk_damage(GM_CTX, const uint32_t *ra, gptr state) {
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(5) = gm_u32(R(3) + KK_CLR_OBJS);
    R(0) = gm_u32(R(5) + CE_BOUND_1);
    if (CMPS(R(0), 0) != 0) {
        kk_clr_start(GM_PASS, R(3), ra[0]);
    }
    R(3) = R(30); VCALL(ra[1], R(30), KK_VTABLE, VT_KK_REMOVE_CC);
    R(3) = R(30) + KK_WAND_CC; BL(ra[2], hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(31); VCALL(ra[3], R(31), AC_VTABLE, VT_AC_GET_PLR_NO);
    kk_score(GM_PASS, R(30), SCORE_HIT, ra[4]);
    kk_drop_bullet(GM_PASS, R(30), ra[5], ra[6]);
    KK_CHANGE_STATE(R(30), state, ra[7]);
}
/* 0x800A9190: dEnTorideKokoopa_c::setFumiDamage */
static void kk_setFumiDamage(GM_CTX) {
    static const uint32_t ra[] = { 0x800A91CCu, 0x800A91E0u, 0x800A91E8u, 0x800A91FCu, 0x800A9224u, 0x800A923Cu, 0x800A9248u, 0x800A9264u };
    I2_FN(0x800A9190u);
    kk_damage(GM_PASS, ra, KK_STATE_FUMI_HIT);
}

/* the last hit: the same, the head straight; how it falls (a sDeathInfoData) */
static void kk_dead(GM_CTX, gptr sp, const uint32_t *ra, gptr info) {
    NV_R(31, R(3));
    NV_R(29, R(4));
    LFS(1, R(3) + KK_POS);
    LFS(0, R(4) + AC_POS);
    FCMP(F(1), F(0));
    R(0) = ctx->cr;
    R(4) = gm_u32(R(3) + KK_CLR_OBJS);
    R(0) = R(0) >> 31;
    R(5) = cntlzw(R(0));
    R(0) = gm_u32(R(4) + CE_BOUND_1);
    NV_R(30, (R(5) >> 5) & 0xFFu);
    if (CMPS(R(0), 0) != 0) {
        kk_clr_start(GM_PASS, R(3), ra[0]);
    }
    R(3) = R(31); VCALL(ra[1], R(31), KK_VTABLE, VT_KK_REMOVE_CC);
    R(3) = R(31) + KK_WAND_CC; BL(ra[2], hle_removeFromList__13ActivePhysicsFv);
    R(0) = 0;
    gm_set_u16(R(31) + KK_HEAD_ANG_TO, (uint16_t)R(0));
    R(3) = R(29);
    gm_set_u16(R(31) + KK_HEAD_ANG, (uint16_t)R(0));
    VCALL(ra[3], R(29), AC_VTABLE, VT_AC_GET_PLR_NO);
    kk_score(GM_PASS, R(31), SCORE_LAST, ra[4]);
    kk_drop_bullet(GM_PASS, R(31), ra[5], ra[6]);
    R(0) = gm_u32(R(31) + KK_PROPERTIES);
    R(10) = info;
    R(3) = R(29);
    R(0) = R(0) & ~PROP_8;
    gm_set_u32(R(31) + KK_PROPERTIES, R(0));
    kk_set_death(GM_PASS, sp, info, ra[7]);
}
/* 0x800A9280: dEnTorideKokoopa_c::setFumiDead */
static void kk_setFumiDead(GM_CTX) {
    static const uint32_t ra[] = { 0x800A92DCu, 0x800A92F0u, 0x800A92F8u, 0x800A9318u, 0x800A9340u, 0x800A9358u, 0x800A9364u, 0x800A93D0u };
    I2_FN(0x800A9280u);
    kk_dead(GM_PASS, gm_frame_sp, ra, KK_DEATH_FUMI);
}

/* 0x800A9440: dEnTorideKokoopa_c::setFireDamage: at the end of a section of its life */
static void kk_setFireDamage(GM_CTX) {
    I2_FN(0x800A9440u);
    R(0) = KK_FIRE_FRAMES;
    NV_R(31, R(4));
    NV_R(30, R(3));
    gm_set_u32(R(3) + KK_FIRE_TIME, R(0));
    R(3) = gm_u32(R(3) + KK_LIFE); VCALL(0x800A9478u, R(3), 0, VT_LF_IS_DMG_SECTION);
    if (CMPS(R(3), 0) == 0) return;
    R(3) = gm_u32(R(30) + KK_CLR_OBJS);
    R(0) = gm_u32(R(3) + CE_BOUND_1);
    if (CMPS(R(0), 0) != 0) {
        kk_clr_start(GM_PASS, R(30), 0x800A94A0u);
    }
    R(3) = R(30); VCALL(0x800A94B4u, R(30), KK_VTABLE, VT_KK_REMOVE_CC);
    R(3) = R(30) + KK_WAND_CC; BL(0x800A94BCu, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(31); VCALL(0x800A94D0u, R(31), AC_VTABLE, VT_AC_GET_PLR_NO);
    kk_score(GM_PASS, R(30), SCORE_HIT, 0x800A94F8u);
    kk_drop_bullet(GM_PASS, R(30), 0x800A9510u, 0x800A951Cu);
    KK_CHANGE_STATE(R(30), KK_STATE_FIRE_HIT, 0x800A9538u);
}

/* 0x800A9550: dEnTorideKokoopa_c::setFireDead */
static void kk_setFireDead(GM_CTX) {
    I2_FN(0x800A9550u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(29, R(4));
    LFS(1, R(3) + KK_POS);
    LFS(0, R(4) + AC_POS);
    FCMP(F(1), F(0));
    R(0) = ctx->cr;
    R(0) = R(0) >> 31;
    R(0) = cntlzw(R(0));
    NV_R(30, (R(0) >> 5) & 0xFFu);
    VCALL(0x800A959Cu, R(3), KK_VTABLE, VT_KK_REMOVE_CC);
    R(3) = R(31) + KK_WAND_CC; BL(0x800A95A4u, hle_removeFromList__13ActivePhysicsFv);
    R(0) = 0;
    gm_set_u16(R(31) + KK_HEAD_ANG_TO, (uint16_t)R(0));
    R(3) = R(29);
    gm_set_u16(R(31) + KK_HEAD_ANG, (uint16_t)R(0));
    VCALL(0x800A95C4u, R(29), AC_VTABLE, VT_AC_GET_PLR_NO);
    kk_score(GM_PASS, R(31), SCORE_LAST, 0x800A95ECu);
    kk_drop_bullet(GM_PASS, R(31), 0x800A9604u, 0x800A9610u);
    R(3) = gm_u32(R(31) + KK_CLR_OBJS);
    R(0) = gm_u32(R(3) + CE_BOUND_1);
    if (CMPS(R(0), 0) != 0) {
        kk_clr_start(GM_PASS, R(31), 0x800A9630u);
    }
    R(0) = gm_u32(R(31) + KK_PROPERTIES);
    R(3) = KK_FIRE_FRAMES;
    gm_set_u32(R(31) + KK_FIRE_TIME, R(3));
    R(0) = R(0) & ~PROP_8;
    R(3) = R(29);
    gm_set_u32(R(31) + KK_PROPERTIES, R(0));
    R(10) = KK_DEATH_FIRE;
    kk_set_death(GM_PASS, sp, KK_DEATH_FIRE, 0x800A96A4u);
}

/* 0x800A9720: dEnTorideKokoopa_c::setStarDamage */
static void kk_setStarDamage(GM_CTX) {
    static const uint32_t ra[] = { 0x800A975Cu, 0x800A9770u, 0x800A9778u, 0x800A978Cu, 0x800A97B4u, 0x800A97CCu, 0x800A97D8u, 0x800A97F4u };
    I2_FN(0x800A9720u);
    kk_damage(GM_PASS, ra, KK_STATE_STAR_HIT);
}

/* 0x800A9810: dEnTorideKokoopa_c::setStarDead */
static void kk_setStarDead(GM_CTX) {
    static const uint32_t ra[] = { 0x800A986Cu, 0x800A9880u, 0x800A9888u, 0x800A98A8u, 0x800A98D0u, 0x800A98E8u, 0x800A98F4u, 0x800A9960u };
    I2_FN(0x800A9810u);
    kk_dead(GM_PASS, gm_frame_sp, ra, KK_DEATH_STAR);
}

/* 0x800A99D0: dEnTorideKokoopa_c::setQuakeDamage */
static void kk_setQuakeDamage(GM_CTX) {
    I2_FN(0x800A99D0u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + KK_CLR_OBJS);
    R(0) = gm_u32(R(4) + CE_BOUND_1);
    if (CMPS(R(0), 0) != 0) {
        kk_clr_start(GM_PASS, R(3), 0x800A9A04u);
    }
    R(3) = R(31); VCALL(0x800A9A18u, R(31), KK_VTABLE, VT_KK_REMOVE_CC);
    R(3) = R(31) + KK_WAND_CC; BL(0x800A9A20u, hle_removeFromList__13ActivePhysicsFv);
    R(3) = gm_u32(SCOREMNG_P);
    R(4) = R(31);
    LFS(1, F_0);
    R(5) = SCORE_HIT;
    LFS(2, F_24);
    BL(0x800A9A38u, hle_UnKnownScoreSet__11dScoreMng_cFP8dActor_cUlff);
    kk_drop_bullet(GM_PASS, R(31), 0x800A9A50u, 0x800A9A5Cu);
    KK_CHANGE_STATE(R(31), KK_STATE_QUAKE_HIT, 0x800A9A78u);
}

/* 0x800A9A90: dEnTorideKokoopa_c::setQuakeDead */
static void kk_setQuakeDead(GM_CTX) {
    I2_FN(0x800A9A90u);
    const gptr sp = gm_frame_sp;
    R(4) = R(3) + KK_POS;
    NV_R(30, R(3));
    BL(0x800A9AB0u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(4) = gm_u32(R(30) + KK_CLR_OBJS);
    NV_R(31, R(3) & 0xFFu);
    R(0) = gm_u32(R(4) + CE_BOUND_1);
    if (CMPS(R(0), 0) != 0) {
        kk_clr_start(GM_PASS, R(30), 0x800A9AD4u);
    }
    R(3) = R(30); VCALL(0x800A9AE8u, R(30), KK_VTABLE, VT_KK_REMOVE_CC);
    R(3) = R(30) + KK_WAND_CC; BL(0x800A9AF0u, hle_removeFromList__13ActivePhysicsFv);
    R(0) = 0;
    gm_set_u16(R(30) + KK_HEAD_ANG_TO, (uint16_t)R(0));
    LFS(1, F_0);
    R(4) = R(30);
    gm_set_u16(R(30) + KK_HEAD_ANG, (uint16_t)R(0));
    R(5) = SCORE_LAST;
    LFS(2, F_24);
    R(3) = gm_u32(SCOREMNG_P); BL(0x800A9B14u, hle_UnKnownScoreSet__11dScoreMng_cFP8dActor_cUlff);
    kk_drop_bullet(GM_PASS, R(30), 0x800A9B2Cu, 0x800A9B38u);
    R(11) = KK_DEATH_QUAKE;
    R(10) = gm_u32(KK_DEATH_QUAKE);
    R(0) = gm_u32(R(30) + KK_PROPERTIES);
    R(3) = 1;
    R(9) = gm_u32(R(11) + 4);
    R(12) = R(0) & ~PROP_8;
    R(8) = gm_u32(R(11) + DI_SPEED_MAX_Y);
    R(7) = gm_u32(R(11) + DI_ACCEL_Y);
    R(6) = gm_u32(R(11) + DI_STATE);
    R(5) = gm_u32(R(11) + DI_SCORE);
    R(4) = gm_u32(R(11) + DI_18);
    R(0) = gm_u32(R(11) + DI_DIR);
    gm_set_u32(sp + 36, R(0));
    gm_set_u32(sp + 8, R(10));
    R(0) = gm_u8(sp + 37);
    gm_set_u32(sp + 12, R(9));
    LFS(3, sp + 8);
    gm_set_u32(sp + 16, R(8));
    LFS(2, sp + 12);
    gm_set_u32(sp + 20, R(7));
    LFS(1, sp + 16);
    LFS(0, sp + 20);
    gm_set_u32(R(30) + KK_PROPERTIES, R(12));
    gm_set_u8(R(30) + KK_DEATH_SET, (uint8_t)R(3));
    STFV(R(30) + KK_DEATH_SPEED_X, 3, 2, 1);
    STFS(R(30) + KK_DEATH_ACCEL_Y, 0);
    gm_set_u32(R(30) + KK_DEATH_STATE, R(6));
    gm_set_u32(R(30) + KK_DEATH_SCORE, R(5));
    gm_set_u32(R(30) + KK_DEATH_18, R(4));
    gm_set_u8(R(30) + KK_DEATH_DIR, (uint8_t)R(31));
    gm_set_u8(R(30) + KK_DEATH_KILLED_BY, (uint8_t)R(0));
    gm_set_u8(sp + 36, (uint8_t)R(31));
    gm_set_u32(sp + 24, R(6));
    gm_set_u32(sp + 28, R(5));
    gm_set_u32(sp + 32, R(4));
}

/* 0x800A9BF0: dEnTorideKokoopa_c::setShellDamage: at the end of a section of its life */
static void kk_setShellDamage(GM_CTX) {
    I2_FN(0x800A9BF0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + KK_LIFE); VCALL(0x800A9C20u, R(3), 0, VT_LF_IS_DMG_SECTION);
    if (CMPS(R(3), 0) == 0) return;
    R(3) = gm_u32(R(30) + KK_CLR_OBJS);
    R(0) = gm_u32(R(3) + CE_BOUND_1);
    if (CMPS(R(0), 0) != 0) {
        kk_clr_start(GM_PASS, R(30), 0x800A9C48u);
    }
    R(3) = R(30); VCALL(0x800A9C5Cu, R(30), KK_VTABLE, VT_KK_REMOVE_CC);
    R(3) = R(30) + KK_WAND_CC; BL(0x800A9C64u, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(31); VCALL(0x800A9C78u, R(31), AC_VTABLE, VT_AC_GET_PLR_NO);
    kk_score(GM_PASS, R(30), SCORE_HIT, 0x800A9CA0u);
    kk_drop_bullet(GM_PASS, R(30), 0x800A9CB8u, 0x800A9CC4u);
    KK_CHANGE_STATE(R(30), KK_STATE_SHELL_HIT, 0x800A9CE0u);
}

/* 0x800A9D00: dEnTorideKokoopa_c::setShellDead */
static void kk_setShellDead(GM_CTX) {
    I2_FN(0x800A9D00u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(29, R(4));
    LFS(1, R(3) + KK_POS);
    LFS(0, R(4) + AC_POS);
    FCMP(F(1), F(0));
    R(0) = ctx->cr;
    R(0) = R(0) >> 31;
    R(0) = cntlzw(R(0));
    NV_R(30, (R(0) >> 5) & 0xFFu);
    VCALL(0x800A9D4Cu, R(3), KK_VTABLE, VT_KK_REMOVE_CC);
    R(3) = R(31) + KK_WAND_CC; BL(0x800A9D54u, hle_removeFromList__13ActivePhysicsFv);
    R(0) = 0;
    gm_set_u16(R(31) + KK_HEAD_ANG_TO, (uint16_t)R(0));
    R(3) = R(29);
    gm_set_u16(R(31) + KK_HEAD_ANG, (uint16_t)R(0));
    VCALL(0x800A9D74u, R(29), AC_VTABLE, VT_AC_GET_PLR_NO);
    kk_score(GM_PASS, R(31), SCORE_LAST, 0x800A9D9Cu);
    kk_drop_bullet(GM_PASS, R(31), 0x800A9DB4u, 0x800A9DC0u);
    R(3) = gm_u32(R(31) + KK_CLR_OBJS);
    R(0) = gm_u32(R(3) + CE_BOUND_1);
    if (CMPS(R(0), 0) != 0) {
        kk_clr_start(GM_PASS, R(31), 0x800A9DE0u);
    }
    R(0) = gm_u32(R(31) + KK_PROPERTIES);
    R(10) = KK_DEATH_SHELL;
    R(3) = R(29);
    R(0) = R(0) & ~PROP_8;
    gm_set_u32(R(31) + KK_PROPERTIES, R(0));
    kk_set_death(GM_PASS, sp, KK_DEATH_SHELL, 0x800A9E4Cu);
}

/* 0x800A9EC0: dEnTorideKokoopa_c::damageProc: its voice */
static void kk_damageProc(GM_CTX) {
    I2_FN(0x800A9EC0u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + KK_LIFE); VCALL(0x800A9EE8u, R(3), 0, VT_LF_IS_DMG_SECTION);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31); VCALL(0x800A9F1Cu, R(31), KK_VTABLE, VT_KK_DAMAGE_SVO);
    } else {
        R(3) = R(31); VCALL(0x800A9F04u, R(31), KK_VTABLE, VT_KK_DAMAGE_LVO);
    }
    R(3) = gm_u32(R(31) + KK_LIFE); VCALL(0x800A9F30u, R(3), 0, VT_LF_IS_TWO_DAMAGE);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31); VCALL(0x800A9F4Cu, R(31), KK_VTABLE, VT_KK_LAST_SECTION);
    }
}

/* 0x800A9F60: (by use) the last section of its life begins (empty) */
static void kk_lastSection(GM_CTX) { }

/* 0x800A9F70: dEnTorideKokoopa_c::deadProc: its voice, the goal actor */
static void kk_deadProc(GM_CTX) {
    I2_FN(0x800A9F70u);
    VCALL(0x800A9F8Cu, R(3), KK_VTABLE, VT_KK_DEAD_VO);
    R(3) = gm_u32(ACTORMNG_P);
    R(3) = gm_u32(R(3) + AM_GOAL);
    if (CMPS(R(3), 0) != 0) {
        VCALL(0x800A9FACu, R(3), AC_VTABLE, VT_AC_KILLED_BOSS);
    }
}

/* 0x800A9FC0: (by use) how much of the jump fits before the edge (-1: all) */
static void kk_jumpRate(GM_CTX) {
    I2_FN(0x800A9FC0u);
    NV_R(31, R(3));
    VCALL(0x800A9FF4u, R(3), KK_VTABLE, VT_KK_JUMP_WIDTH);
    LFS(0, F_4);
    FMR(31, 1);
    LFS(30, F_1_KK);
    R(3) = R(31);
    FS(1, F(0) + F(1));
    BL(0x800AA00Cu, hle_fn_800AA090);
    if (CMPS(R(3), 0) != 0) {
        BL(0x800AA018u, hle_fn_800B30C0);
        R(0) = gm_u8(R(31) + KK_DIRECTION);
        LFS(2, R(31) + KK_POS);
        R(0) = R(0) << 2;
        LFS(0, F_16);
        R(3) = R(31) + R(0);
        LFS(3, R(3) + KK_LIMIT_R);
        FS(1, F(3) + F(1));
        FS(1, F(1) - F(2));
        FABS(1, 1);
        F(1) = frsp(F(1));
        if (!FLT(F(1), F(0))) {
            FS(30, F(1) / F(31));
        } else {
            LFS(30, F_M1);
        }
    }
    FMR(1, 30);
}

/* 0x800AA080: (by use) 64 */
static void kk_jumpWidth(GM_CTX) {
    LFS(1, F_64);
}

/* 0x800AA090: (by use) would it go over its edge, this far */
static void kk_isOver(GM_CTX) {
    I2_FN(0x800AA090u);
    const gptr sp = gm_frame_sp;
    FU(3) = ld64(base, D_INT_BIAS_KK);
    R(0) = BIAS_HI;
    R(4) = EN_MUKI;
    NV_R(31, R(3));
    R(5) = gm_u8(R(3) + KK_DIRECTION);
    gm_set_u32(sp + 8, R(0));
    R(4) = gm_u8(R(4) + R(5));
    LFS(0, R(3) + KK_POS);
    R(0) = (uint32_t)(int32_t)(int8_t)R(4);
    R(0) = R(0) ^ SIGN_BIT;
    gm_set_u32(sp + 12, R(0));
    FU(2) = ld64(base, sp + 8);
    FS(2, F(2) - F(3));
    FS(1, F(2) * F(1));
    FS(31, F(0) + F(1));
    BL(0x800AA0ECu, hle_fn_800B30C0);
    R(4) = gm_u8(R(31) + KK_DIRECTION);
    R(3) = 0;
    R(0) = R(4) << 2;
    const int c1 = CMPS(R(4), 0);
    R(4) = R(31) + R(0);
    LFS(0, R(4) + KK_LIMIT_R);
    FS(0, F(0) + F(1));
    if (c1 != 0) {
        if (FLE(F(31), F(0))) {
            R(3) = 1;
        }
    } else if (FGE(F(31), F(0))) {
        R(3) = 1;
    }
}

/* 0x800AA150: (by use) no further than its edge */
static void kk_clampX(GM_CTX) {
    I2_FN(0x800AA150u);
    const gptr sp = gm_frame_sp;
    LFS(0, F_0);
    NV_R(30, R(3));
    LFS(1, R(3) + KK_SPEED);
    if (!FGT(F(1), F(0))) {
        LFS(2, F_M1);
    } else {
        LFS(2, F_1_KK);
    }
    LFS(0, F_0_9);
    LFS(1, F_0);
    FS(2, F(0) - F(2));
    LFS(0, R(3) + KK_SPEED);
    FCMP(F(1), F(0));
    FCTIWZ(0, 2);
    st64(base, sp + 8, FU(0));
    NV_R(31, gm_u32(sp + 12));
    if (CR_EQ) {
        NV_R(31, 0);
    }
    BL(0x800AA1B0u, hle_fn_800B30C0);
    R(0) = (R(31) << 2) & 0x3FCu;
    LFS(2, R(30) + KK_SPEED);
    R(3) = R(30) + R(0);
    LFS(0, F_0);
    LFS(3, R(3) + KK_LIMIT_R);
    FCMP(F(2), F(0));
    FS(2, F(3) + F(1));
    CR_SETBIT(ctx, 2, CR_BIT(ctx, 1) | CR_BIT(ctx, 2));
    if (!CR_EQ) {
        LFS(0, F_1_KK);
        LFS(1, R(30) + KK_POS);
        FS(0, F(0) + F(2));
        if (FLT(F(1), F(0))) {
            STFS(R(30) + KK_POS, 0);
        }
    } else {
        LFS(0, F_1_KK);
        LFS(1, R(30) + KK_POS);
        FS(0, F(2) - F(0));
        if (FGT(F(1), F(0))) {
            STFS(R(30) + KK_POS, 0);
        }
    }
}

/* 0x800AA220: (by use) the wand's collider: it hurts a player */
static void kk_wandCb(GM_CTX) {
    I2_FN(0x800AA220u);
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(4) + CC_OWNER));
    R(0) = gm_u8(R(31) + AC_PLAYER_KIND);
    if (CMPU(R(0), 1) != 0) return;
    R(3) = R(31); VCALL(0x800AA25Cu, R(31), AC_VTABLE, VT_AC_IS_STAR);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31); R(4) = gm_u32(R(30) + CC_OWNER); R(5) = 0; VCALL(0x800AA280u, R(31), AC_VTABLE, VT_AC_SET_DAMAGE);
    }
}

/* 0x800AA2A0: (by use) the number of the nearest player */
static void kk_nearestPlayer(GM_CTX) {
    SAVEGPR_FN(0x800AA2A0u, 32);
    NV_R(27, R(3));
    NV_R(29, 0);
    NV_R(28, 1);
    NV_R(31, 1);
    for (;;) {
        R(3) = R(29); BL(0x800AA2CCu, hle_getPlayer__9daPyMng_cFi);
        NV_R(30, R(3));
        R(3) = R(28); BL(0x800AA2D8u, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0 &&
            (R(0) = R(28) & 0xFFu, R(4) = gm_u8(DAPYMNG_C_MACTPLAYERINFO), R(0) = SLW(R(31), R(0)), R(0) = R(4) & R(0), CMPS(R(0), 0) != 0)) {
            if (CMPS(R(30), 0) == 0 || (R(0) = R(29) & 0xFFu, R(0) = SLW(R(31), R(0)), R(0) = R(4) & R(0), CMPS(R(0), 0) == 0)) {
                NV_R(29, R(28));
            } else {
                LFS(2, R(27) + KK_POS);
                LFS(1, R(30) + 172);
                LFS(0, R(3) + 172);
                FS(1, F(2) - F(1));
                FS(0, F(2) - F(0));
                FABS(1, 1);
                FABS(2, 0);
                F(0) = frsp(F(1));
                F(1) = frsp(F(2));
                if (FLT(F(1), F(0))) {
                    NV_R(29, R(28));
                }
            }
        }
        NV_R(28, R(28) + 1);
        if (CMPS(R(28), 4) >= 0) {
            R(3) = R(29);
            return;
        }
        GM_LOOP();
    }
}

/* 0x800AA370: (by use) turn to the nearest player */
static void kk_turnToTarget(GM_CTX) {
    I2_FN(0x800AA370u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + KK_TARGET); BL(0x800AA38Cu, hle_getPlayer__9daPyMng_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    LFS(1, R(3) + 172);
    LFS(0, R(31) + KK_POS);
    if (!FGE(F(1), F(0))) {
        R(0) = 1;
        gm_set_u8(R(31) + KK_DIRECTION, (uint8_t)R(0));
    } else {
        R(0) = 0;
        gm_set_u8(R(31) + KK_DIRECTION, (uint8_t)R(0));
    }
    R(3) = R(31); VCALL(0x800AA3D8u, R(31), KK_VTABLE, VT_KK_TURN_SPEED);
    R(0) = R(3);
    R(3) = R(31); R(4) = (uint32_t)(int32_t)(int16_t)R(0); BL(0x800AA3E8u, hle_fn_800AA620);
}

/* 0x800AA400: (by use) the head: the angle to the nearest player */
static void kk_aimHead(GM_CTX) {
    I2_FN(0x800AA400u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + KK_TARGET); BL(0x800AA41Cu, hle_getPlayer__9daPyMng_cFi);
    LFS(2, R(3) + 172);
    LFS(0, R(31) + KK_HEAD);
    LFS(1, R(3) + 176);
    FS(2, F(2) - F(0));
    LFS(0, R(31) + KK_HEAD_Y);
    FS(1, F(1) - F(0));
    FABS(0, 2);
    F(2) = frsp(F(0));
    BL(0x800AA440u, hle_fn_801611C0);
    R(0) = (uint32_t)(int32_t)(int16_t)R(3);
    gm_set_u16(R(31) + KK_HEAD_ANG_TO, (uint16_t)R(3));
    if (CMPS(R(0), 0) < 0) {
        R(0) = 0;
        gm_set_u16(R(31) + KK_HEAD_ANG_TO, (uint16_t)R(0));
    } else if (CMPS(R(0), HEAD_ANG_MAX) > 0) {
        R(0) = HEAD_ANG_MAX;
        gm_set_u16(R(31) + KK_HEAD_ANG_TO, (uint16_t)R(0));
    }
}

/* 0x800AA480: (by use) into the shell: the jingle, no angle */
static void kk_goShell(GM_CTX) {
    I2_FN(0x800AA480u);
    NV_R(31, R(3));
    VCALL(0x800AA4A4u, R(3), KK_VTABLE, VT_KK_SHELL_IN_INIT);
    R(3) = R(31); VCALL(0x800AA4B8u, R(31), KK_VTABLE, VT_KK_SHELL_IN_EFFECT);
    R(0) = 0;
    gm_set_u16(R(31) + KK_ANGLE_X, (uint16_t)R(0));
}

/* 0x800AA4E0: (by use) (empty) */
static void kk_shellInInit(GM_CTX) { }

/* 0x800AA4F0: (by use) out of the shell */
static void kk_goBody(GM_CTX) {
    I2_FN(0x800AA4F0u);
    NV_R(31, R(3));
    VCALL(0x800AA514u, R(3), KK_VTABLE, VT_KK_SHELL_OUT_INIT);
    R(0) = 0;
    gm_set_u16(R(31) + KK_ANGLE_X, (uint16_t)R(0));
}

/* 0x800AA530: (by use) (empty) */
static void kk_shellOutInit(GM_CTX) { }

/* 0x800AA540: (by use) the shots of this attack: 1, in the last section 2 */
static void kk_setShots(GM_CTX) {
    I2_FN(0x800AA540u);
    NV_R(31, 1);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + KK_LIFE); VCALL(0x800AA570u, R(3), 0, VT_LF_IS_NON_DAMAGE);
    if (CMPS(R(3), 0) == 0 &&
        (R(3) = gm_u32(R(30) + KK_LIFE), VCALL(0x800AA58Cu, R(3), 0, VT_LF_IS_ONE_DAMAGE), CMPS(R(3), 0) == 0)) {
        NV_R(31, 0);
    }
    if (CMPS(R(31), 0) == 0) {
        R(0) = 2;
        gm_set_u32(R(30) + KK_SHOTS, R(0));
    } else {
        R(0) = 1;
        gm_set_u32(R(30) + KK_SHOTS, R(0));
    }
}

/* 0x800AA5D0: (by use) 40 */
static void kk_slot_800AA5D0(GM_CTX) {
    R(3) = KK_SLOT_FRAMES;
}

/* 0x800AA5E0: (by use) 2048 */
static void kk_turnSpeed(GM_CTX) {
    I2_FN(0x800AA5E0u);
    R(3) = gm_u32(R(3) + KK_LIFE); VCALL(0x800AA600u, R(3), 0, VT_LF_IS_TWO_DAMAGE);
    R(3) = KK_TURN_SPEED;
}

/* 0x800AA620: (by use) turn to its direction at a speed */
static void kk_turn(GM_CTX) {
    I2_FN(0x800AA620u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    VCALL(0x800AA64Cu, R(3), KK_VTABLE, VT_KK_SIDE_ANGLE);
    R(0) = gm_u8(R(30) + KK_DIRECTION);
    R(4) = EN_MUKI;
    R(5) = R(31);
    R(0) = gm_u8(R(4) + R(0));
    R(0) = (uint32_t)(int32_t)(int8_t)R(0);
    R(0) = (uint32_t)((int32_t)R(0) * (int32_t)R(3));
    R(3) = R(30) + KK_ANGLE_Y; R(4) = (uint32_t)(int32_t)(int16_t)R(0); BL(0x800AA674u, hle_SmoothRotation__FPsss);
}

/* 0x800AA690: (by use) 0x2000 */
static void kk_sideAngle(GM_CTX) {
    R(3) = KK_SIDE_ANGLE;
}

/* 0x800AA6A0: (by use) the shot stays at the wand */
static void kk_holdBullet(GM_CTX) {
    I2_FN(0x800AA6A0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CMPS(R(4), 0) == 0) return;
    VCALL(0x800AA6D4u, R(3), KK_VTABLE, VT_KK_CALC_BODY);
    R(4) = R(30); R(3) = sp + 8; VCALL(0x800AA6ECu, R(30), KK_VTABLE, VT_KK_GET_WAND);
    LFS(1, sp + 8);
    STFS(R(30) + KK_WAND, 1);
    LFS(0, sp + 12);
    STFS(R(30) + KK_WAND_Y, 0);
    LFS(0, sp + 16);
    STFS(R(30) + KK_WAND_Z, 0);
    STFS(R(31) + AC_POS, 1);
    LFS(0, R(30) + KK_WAND_Y);
    STFS(R(31) + AC_POS_Y, 0);
    LFS(0, R(30) + KK_WAND_Z);
    STFS(R(31) + AC_POS_Z, 0);
}

/* 0x800AA730: (by use) 50 */
static void kk_aimTime(GM_CTX) {
    R(3) = KK_AIM_FRAMES;
}

/* 0x800AA740: (by use) 4 */
static void kk_squashTime(GM_CTX) {
    R(3) = 4;
}

/* 0x800AA750: dEnTorideKokoopa_c::getTenmetsuTime_Fire: 24 */
static void kk_getTenmetsuTime_Fire(GM_CTX) {
    R(3) = KK_TENMETSU_FRAMES;
}

/* 0x800AA760: dEnTorideKokoopa_c::getTenmetsuTime_Press: 24 */
static void kk_getTenmetsuTime_Press(GM_CTX) {
    R(3) = KK_TENMETSU_FRAMES;
}

/* 0x800AA770: (by use) the light on the body */
static void kk_bodyLight(GM_CTX) {
    I2_FN(0x800AA770u);
    R(5) = R(3) + KK_LIGHT_POS;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + KK_LIGHT_NO); R(3) = R(3) + KK_MDL; BL(0x800AA794u, hle_fn_80168230);
    LFS(0, F_5500);
    STFS(R(31) + KK_LIGHT_POS_Z, 0);
}

/* 0x800AA7B0: (by use) ... on the shell */
static void kk_shellLight(GM_CTX) {
    I2_FN(0x800AA7B0u);
    R(5) = R(3) + KK_SHELL_LIGHT_POS;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + KK_SHELL_LIGHT_NO); R(3) = R(3) + KK_SHELL_MDL; BL(0x800AA7D4u, hle_fn_80168230);
    LFS(0, F_5500);
    STFS(R(31) + KK_SHELL_LIGHT_POS_Z, 0);
}

/* 0x800AA7F0: (by use) by the profile number: is it in a tower (or Kamek), not in a castle */
static void kk_isTower(GM_CTX) {
    R(0) = gm_u16(R(3) + KK_PROFILE);
    if (CMPS(R(0), PROF_LEMMY_BALL) == 0) {
        R(3) = 0;
        return;
    }
    if (CR_LT) {
        if (CMPS(R(0), PROF_TOWER_FIRST) >= 0) {
            if (CMPS(R(0), PROF_TOWER_END) >= 0) {
                R(3) = 0;
                return;
            }
        } else if (CMPS(R(0), PROF_KAMECK) != 0) {
            R(3) = 0;
            return;
        }
        R(3) = 1;
        return;
    }
    if (CMPS(R(0), PROF_CASTLE_LUDWIG) != 0) {
        if (!CR_LT) {
            R(3) = 0;
            return;
        }
        if (CMPS(R(0), PROF_OBJ_LUDWIG) >= 0) {
            R(3) = 0;
            return;
        }
    }
    R(3) = 0;
}

/* an effect at its feet */
static void kk_jump_effect(GM_CTX, gptr sp, const uint32_t *ra) {
    R(8) = gm_u32(R(3) + KK_EF_NAMES);
    R(0) = gm_u32(R(8) + EN_JUMP);
    if (CMPS(R(0), 0) == 0) return;
    LFS(2, R(3) + KK_POS_Y);
    R(5) = sp + 8;
    LFS(1, R(3) + KK_POS);
    R(4) = 0;
    LFS(0, F_5500);
    R(6) = 0;
    STFS(sp + 8, 1);
    R(7) = 0;
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
    R(3) = gm_u32(R(8) + EN_JUMP); BL(ra[0], createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8016C890);
}
/* 0x800AA850: (by use) the jump */
static void kk_jumpEffect(GM_CTX) {
    static const uint32_t ra[] = { 0x800AA89Cu };
    I2_FN(0x800AA850u);
    kk_jump_effect(GM_PASS, gm_frame_sp, ra);
}

/* an effect at its middle that goes on */
static void kk_air_effect(GM_CTX, gptr sp, const uint32_t *ra, uint32_t name) {
    R(4) = gm_u32(R(3) + KK_EF_NAMES);
    R(0) = gm_u32(R(4) + name);
    if (CMPS(R(0), 0) == 0) return;
    LFS(0, R(3) + KK_LIGHT_POS);
    R(6) = sp + 8;
    STFS(sp + 8, 0);
    R(5) = 0;
    LFS(0, F_64);
    R(7) = 0;
    LFS(1, R(3) + KK_LIGHT_POS_Y);
    R(8) = 0;
    STFS(sp + 12, 1);
    LFS(1, R(3) + KK_POS_Z);
    FS(0, F(1) - F(0));
    STFS(sp + 16, 0);
    R(3) = R(3) + KK_EFS; R(4) = gm_u32(R(4) + name); VCALL(ra[0], R(3), 0, VT_EF_CREATE_EFFECT);
}
/* 0x800AA8B0: (by use) in the air, each frame */
static void kk_airEffect(GM_CTX) {
    static const uint32_t ra[] = { 0x800AA910u };
    I2_FN(0x800AA8B0u);
    kk_air_effect(GM_PASS, gm_frame_sp, ra, EN_AIR);
}

/* 0x800AA920: (by use) the landing */
static void kk_landEffect(GM_CTX) {
    static const uint32_t ra[] = { 0x800AA96Cu };
    I2_FN(0x800AA920u);
    kk_jump_effect(GM_PASS, gm_frame_sp, ra);
}

/* 0x800AA980: (by use) the shell bounds: two */
static void kk_shellLandEffect(GM_CTX) {
    I2_FN(0x800AA980u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(0, R(3) + KK_POS);
    STFS(sp + 8, 0);
    LFS(0, F_5500);
    LFS(1, R(3) + KK_POS_Y);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    R(3) = gm_u32(R(3) + KK_EF_NAMES);
    R(3) = gm_u32(R(3) + EN_SHELL_LAND);
    if (CMPS(R(3), 0) != 0) {
        R(5) = sp + 8;
        R(4) = 0; R(6) = 0; R(7) = 0; BL(0x800AA9D0u, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8016C890);
    }
    R(3) = gm_u32(R(31) + KK_EF_NAMES);
    R(3) = gm_u32(R(3) + EN_SHELL_LAND_2);
    if (CMPS(R(3), 0) != 0) {
        R(5) = sp + 8;
        R(4) = 0; R(6) = 0; R(7) = 0; BL(0x800AA9F4u, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8016C890);
    }
}

/* an effect at the light */
static void kk_level_effect(GM_CTX, gptr sp, const uint32_t *ra, uint32_t name, uint32_t ef) {
    R(4) = gm_u32(R(3) + KK_EF_NAMES);
    R(0) = gm_u32(R(4) + name);
    if (CMPS(R(0), 0) == 0) return;
    LFS(0, R(3) + KK_LIGHT_POS);
    R(6) = sp + 8;
    STFS(sp + 8, 0);
    R(5) = 0;
    LFS(0, F_5500);
    R(7) = 0;
    LFS(1, R(3) + KK_LIGHT_POS_Y);
    R(8) = 0;
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    R(3) = R(3) + ef; R(4) = gm_u32(R(4) + name); VCALL(ra[0], R(3), 0, VT_EF_CREATE_EFFECT);
}
/* 0x800AAA10: (by use) burnt, while FIRE_TIME runs */
static void kk_burnEffect(GM_CTX) {
    static const uint32_t ra[] = { 0x800AAA68u };
    I2_FN(0x800AAA10u);
    kk_level_effect(GM_PASS, gm_frame_sp, ra, EN_BURN, KK_EF_BURN);
}

/* 0x800AAA80: (by use) hit */
static void kk_damageEffect(GM_CTX) {
    static const uint32_t ra[] = { 0x800AAAD8u };
    I2_FN(0x800AAA80u);
    kk_level_effect(GM_PASS, gm_frame_sp, ra, EN_DAMAGE, KK_EF_DAMAGE);
}

/* 0x800AAAF0: (by use) into the shell */
static void kk_shellInEffect(GM_CTX) {
    I2_FN(0x800AAAF0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + KK_EF_NAMES);
    R(0) = gm_u32(R(4) + EN_SHELL_IN);
    if (CMPS(R(0), 0) == 0) return;
    LFS(0, R(3) + KK_SHELL_LIGHT_POS);
    STFS(sp + 8, 0);
    VCALL(0x800AAB2Cu, R(3), KK_VTABLE, VT_KK_SHELL_IN_UP);
    LFS(2, R(31) + KK_SHELL_LIGHT_POS_Y);
    R(5) = sp + 8;
    LFS(0, F_5500);
    R(4) = 0;
    FS(1, F(2) + F(1));
    STFS(sp + 16, 0);
    R(6) = 0;
    R(7) = 0;
    STFS(sp + 12, 1);
    R(3) = gm_u32(R(31) + KK_EF_NAMES);
    R(3) = gm_u32(R(3) + EN_SHELL_IN); BL(0x800AAB5Cu, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8016C890);
}

/* 0x800AAB70: (by use) 10: ... how far above */
static void kk_shellInUp(GM_CTX) {
    LFS(1, F_10);
}

/* 0x800AAB80: (by use) the shell spins */
static void kk_shellSpinEffect(GM_CTX) {
    I2_FN(0x800AAB80u);
    const gptr sp = gm_frame_sp;
    R(4) = gm_u32(R(3) + KK_EF_NAMES);
    R(4) = gm_u32(R(4) + EN_SHELL_SPIN);
    if (CMPS(R(4), 0) == 0) return;
    R(6) = R(3) + KK_SHELL_LIGHT_POS;
    LFS(2, R(3) + KK_SHELL_LIGHT_POS);
    R(5) = 0;
    R(7) = 0;
    LFS(1, R(3) + KK_SHELL_LIGHT_POS_Y);
    R(8) = 0;
    LFS(0, F_5500);
    STFS(sp + 32, 2);
    STFS(sp + 12, 1);
    STFS(sp + 28, 0);
    R(3) = R(3) + KK_EFS; VCALL(0x800AABD8u, R(3), 0, VT_EF_CREATE_EFFECT);
}

/* 0x800AABF0: (by use) the shell runs: the side, the turn, the wind */
static void kk_shellRunEffect(GM_CTX) {
    I2_FN(0x800AABF0u);
    const gptr sp = gm_frame_sp;
    LFS(0, F_0);
    NV_R(31, R(3));
    LFS(1, R(3) + KK_SPEED);
    LFS(3, R(3) + KK_SHELL_LIGHT_POS);
    LFS(2, R(3) + KK_SHELL_LIGHT_POS_Y);
    FCMP(F(1), F(0));
    LFS(0, F_5500);
    STFS(sp + 32, 3);
    STFS(sp + 12, 2);
    STFS(sp + 28, 0);
    if (!CR_GT) {
        if (CR_LT && (R(4) = gm_u32(R(3) + KK_EF_NAMES), R(0) = gm_u32(R(4) + EN_SHELL_RIGHT), CMPS(R(0), 0) != 0)) {
            R(6) = R(3) + KK_SHELL_LIGHT_POS;
            R(4) = gm_u32(R(4) + EN_SHELL_LEFT);
            R(5) = 0; R(7) = 0; R(8) = 0; R(3) = R(3) + KK_EF_SPIN; VCALL(0x800AACA0u, R(3), 0, VT_EF_CREATE_EFFECT);
        }
    } else {
        R(4) = gm_u32(R(3) + KK_EF_NAMES);
        R(4) = gm_u32(R(4) + EN_SHELL_RIGHT);
        if (CMPS(R(4), 0) != 0) {
            R(6) = R(3) + KK_SHELL_LIGHT_POS;
            R(5) = 0; R(7) = 0; R(8) = 0; R(3) = R(3) + KK_EF_SPIN; VCALL(0x800AAC60u, R(3), 0, VT_EF_CREATE_EFFECT);
        }
    }
    LFS(0, R(31) + KK_SPEED);
    LFS(1, F_0_5);
    FABS(2, 0);
    LFS(0, R(31) + KK_ACCEL_X);
    FS(0, F(1) * F(0));
    F(1) = frsp(F(2));
    if (FLT(F(1), F(0))) {
        LFS(1, R(31) + KK_SPEED_MAX);
        LFS(0, F_0);
        if (!FGE(F(1), F(0))) {
            R(3) = gm_u32(R(31) + KK_EF_NAMES);
            R(3) = gm_u32(R(3) + EN_TURN_LEFT);
            if (CMPS(R(3), 0) != 0) {
                R(5) = R(31) + KK_SHELL_LIGHT_POS;
                R(4) = 0; R(6) = 0; R(7) = 0; BL(0x800AAD20u, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8016C890);
            }
        } else {
            R(3) = gm_u32(R(31) + KK_EF_NAMES);
            R(3) = gm_u32(R(3) + EN_TURN_RIGHT);
            if (CMPS(R(3), 0) != 0) {
                R(5) = R(31) + KK_SHELL_LIGHT_POS;
                R(4) = 0; R(6) = 0; R(7) = 0; BL(0x800AACF8u, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8016C890);
            }
        }
    }
    R(3) = gm_u32(R(31) + KK_EF_NAMES);
    R(4) = gm_u32(R(3) + EN_SHELL_RUN);
    if (CMPS(R(4), 0) != 0) {
        R(3) = R(31) + KK_EF_SPIN_2;
        R(6) = R(31) + KK_SHELL_LIGHT_POS;
        R(5) = 0; R(7) = 0; R(8) = 0; VCALL(0x800AAD54u, R(31), KK_EF_SPIN_2, VT_EF_CREATE_EFFECT);
    }
}

/* 0x800AAD70: (by use) as airEffect, with another name */
static void kk_airEffect2(GM_CTX) {
    static const uint32_t ra[] = { 0x800AADD0u };
    I2_FN(0x800AAD70u);
    kk_air_effect(GM_PASS, gm_frame_sp, ra, EN_AIR_2);
}

/* 0x800AADE0: (by use) as shellLandEffect, with a size */
static void kk_shellLandEffect2(GM_CTX) {
    I2_FN(0x800AADE0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(0, R(3) + KK_POS);
    STFS(sp + 20, 0);
    LFS(0, F_5500);
    LFS(2, R(3) + KK_POS_Y);
    STFS(sp + 24, 2);
    STFS(sp + 28, 0);
    FILLF(sp + 8, 1, 3);
    R(3) = gm_u32(R(3) + KK_EF_NAMES);
    R(3) = gm_u32(R(3) + EN_SHELL_LAND);
    if (CMPS(R(3), 0) != 0) {
        R(5) = sp + 20;
        R(7) = sp + 8; R(4) = 0; R(6) = 0; BL(0x800AAE3Cu, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8016C890);
    }
    R(3) = gm_u32(R(31) + KK_EF_NAMES);
    R(3) = gm_u32(R(3) + EN_SHELL_LAND_2);
    if (CMPS(R(3), 0) != 0) {
        R(5) = sp + 20;
        R(7) = sp + 8; R(4) = 0; R(6) = 0; BL(0x800AAE60u, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8016C890);
    }
}

/* 0x800AAE80: dEnTorideKokoopa_c::fumidmgEffect */
static void kk_fumidmgEffect(GM_CTX) {
    I2_FN(0x800AAE80u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + KK_EF_NAMES);
    R(0) = gm_u32(R(4) + EN_FUMI);
    if (CMPS(R(0), 0) == 0) return;
    R(4) = R(31); R(3) = sp + 8; BL(0x800AAEB0u, hle_Actor_GetVec3WithValuesAdded);
    LFS(0, F_5500);
    R(5) = sp + 8;
    STFS(sp + 16, 0);
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    R(3) = gm_u32(R(31) + KK_EF_NAMES);
    R(3) = gm_u32(R(3) + EN_FUMI); BL(0x800AAED4u, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8016C890);
}

/* 0x800AAEF0: dEnTorideKokoopa_c::fumideadEffect */
static void kk_fumideadEffect(GM_CTX) {
    I2_FN(0x800AAEF0u);
    const gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x800AAF0Cu, hle_fn_800AA7F0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = gm_u32(R(30) + KK_EF_NAMES);
        NV_R(31, gm_u32(R(3) + EN_DEAD_CASTLE));
    } else {
        R(3) = gm_u32(R(30) + KK_EF_NAMES);
        NV_R(31, gm_u32(R(3) + EN_DEAD_TOWER));
    }
    if (CMPS(R(31), 0) == 0) return;
    R(4) = R(30); R(3) = sp + 8; BL(0x800AAF3Cu, hle_Actor_GetVec3WithValuesAdded);
    LFS(0, F_5500);
    R(3) = R(31);
    STFS(sp + 16, 0);
    R(5) = sp + 8; R(4) = 0; R(6) = 0; R(7) = 0; BL(0x800AAF5Cu, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8016C890);
}

/* 0x800AAF80: (by use) at the wall beside it */
static void kk_wallEffect(GM_CTX) {
    I2_FN(0x800AAF80u);
    const gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + KK_EF_NAMES);
    R(0) = gm_u32(R(4) + EN_WALL);
    if (CMPS(R(0), 0) == 0) return;
    LFS(1, R(3) + KK_SPEED);
    LFS(0, F_0);
    FGE(F(1), F(0));
    R(0) = ctx->cr;
    R(4) = sp + 44;
    R(0) = (R(0) >> 29) & 0x1u;
    R(5) = 0;
    R(0) = cntlzw(R(0));
    R(3) = R(3) + KK_BC;
    NV_R(31, (R(0) >> 5) & 0xFFu);
    BL(0x800AAFD8u, hle_fn_80073070);
    LFS(1, R(30) + KK_POS_Y);
    LFS(0, sp + 48);
    R(0) = BIAS_HI;
    LFS(4, R(30) + KK_POS_Z);
    R(6) = EN_MUKI;
    LFS(3, R(30) + KK_POS);
    FS(1, F(1) + F(0));
    STFS(sp + 32, 3);
    R(3) = sp + 32;
    FU(2) = ld64(base, D_INT_BIAS_KK);
    R(4) = sp + 20;
    STFS(sp + 36, 1);
    LFS(0, F_24);
    R(5) = sp + 8;
    STFS(sp + 40, 4);
    R(7) = 1;
    R(8) = 0;
    R(9) = gm_u8(R(30) + KK_DIRECTION);
    gm_set_u32(sp + 56, R(0));
    R(0) = gm_u8(R(6) + R(9));
    STFS(sp + 24, 1);
    R(0) = (uint32_t)(int32_t)(int8_t)R(0);
    R(0) = R(0) ^ SIGN_BIT;
    gm_set_u32(sp + 60, R(0));
    FU(1) = ld64(base, sp + 56);
    STFS(sp + 28, 4);
    FS(1, F(1) - F(2));
    FS(0, F(0) * F(1));
    FS(0, F(3) + F(0));
    STFS(sp + 20, 0);
    R(6) = gm_u8(R(30) + KK_BG_LAYER); BL(0x800AB05Cu, hle_checkWall__5dBc_cFPC7mVec3_cPC7mVec3_cPfUcUcPP8dActor_c);
    R(0) = (R(31) << 1) & 0x1FEu;
    R(3) = KK_WALL_ANGLES;
    LFS(1, sp + 8);
    R(8) = 0;
    LFS(0, F_5500);
    R(5) = sp + 32;
    R(0) = (uint32_t)(int32_t)gm_s16(R(3) + R(0));
    R(6) = sp + 12;
    STFS(sp + 32, 1);
    R(4) = 0;
    R(7) = 0;
    STFS(sp + 40, 0);
    gm_set_u16(sp + 12, (uint16_t)R(8));
    gm_set_u16(sp + 14, (uint16_t)R(0));
    gm_set_u16(sp + 16, (uint16_t)R(8));
    R(3) = gm_u32(R(30) + KK_EF_NAMES);
    R(3) = gm_u32(R(3) + EN_WALL); BL(0x800AB0A4u, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c_8016C890);
}

/* 0x800AB0C0: (by use) a voice at its frame: 0 */
static void kk_awakeVo(GM_CTX) {
    I2_FN(0x800AB0C0u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + KK_ANMS_DEMO);
    R(0) = gm_u32(R(4) + AE_AWAKE);
    if (CMPS(R(0), 0) == 0) return;
    R(4) = gm_u32(R(3) + KK_VOICES);
    if (CMPS(R(4), 0) == 0) return;
    R(0) = gm_u32(R(4) + VO_SE_0);
    if (CMPU(R(0), SE_VOC_NO_SOUND) == 0) return;
    LFS(1, R(4) + VO_FRAME_0);
    R(3) = R(3) + KK_ANM; BL(0x800AB108u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31) + KK_SND;
        R(4) = gm_u32(R(31) + KK_VOICES);
        R(6) = 0;
        R(4) = gm_u32(R(4) + VO_SE_0);
        R(5) = (uint32_t)(int32_t)gm_s16(R(31) + KK_SND_ARG);
        VCALL(0x800AB134u, R(31), KK_SND, VT_SD_START_SOUND);
    }
}

/* 0x800AB150: (by use) ... 1 and 2 */
static void kk_ikakuVo(GM_CTX) {
    I2_FN(0x800AB150u);
    NV_R(29, R(3));
    R(4) = gm_u32(R(3) + KK_ANMS_DEMO);
    R(0) = gm_u32(R(4) + AE_IKAKU);
    if (CMPS(R(0), 0) == 0) return;
    R(0) = gm_u32(R(3) + KK_VOICES);
    if (CMPS(R(0), 0) == 0) return;
    NV_R(30, 1);
    NV_R(31, VOICE_SIZE);
    for (;;) {
        R(0) = gm_u32(R(29) + KK_VOICES);
        R(3) = R(0) + R(31);
        R(0) = gm_u32(R(31) + R(0));
        if (CMPU(R(0), SE_VOC_NO_SOUND) != 0 &&
            (LFS(1, R(3) + VO_FRAME_0), R(3) = R(29) + KK_ANM, BL(0x800AB1B0u, hle_querySomething__Q23m3d6fanm_cFv), CMPS(R(3), 0) != 0)) {
            R(3) = R(29) + KK_SND;
            R(4) = gm_u32(R(29) + KK_VOICES);
            R(6) = 0;
            R(4) = gm_u32(R(4) + R(31));
            R(5) = (uint32_t)(int32_t)gm_s16(R(29) + KK_SND_ARG);
            VCALL(0x800AB1DCu, R(29), KK_SND, VT_SD_START_SOUND);
        }
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + VOICE_SIZE);
        if (CMPS(R(30), 2) > 0) break;
        GM_LOOP();
    }
}

/* some voices, each at its frame */
static void kk_voices(GM_CTX, const uint32_t *ra, uint32_t first, uint32_t ofs, uint32_t last) {
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + KK_VOICES);
    if (CMPS(R(0), 0) == 0) return;
    NV_R(30, first);
    NV_R(31, ofs);
    for (;;) {
        R(0) = gm_u32(R(29) + KK_VOICES);
        R(3) = R(0) + R(31);
        R(0) = gm_u32(R(31) + R(0));
        if (CMPU(R(0), SE_VOC_NO_SOUND) != 0 &&
            (LFS(1, R(3) + VO_FRAME_0), R(3) = R(29) + KK_ANM, BL(ra[0], hle_querySomething__Q23m3d6fanm_cFv), CMPS(R(3), 0) != 0)) {
            R(3) = R(29) + KK_SND;
            R(4) = gm_u32(R(29) + KK_VOICES);
            R(6) = 0;
            R(4) = gm_u32(R(4) + R(31));
            R(5) = (uint32_t)(int32_t)gm_s16(R(29) + KK_SND_ARG);
            VCALL(ra[1], R(29), KK_SND, VT_SD_START_SOUND);
        }
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + VOICE_SIZE);
        if (CMPS(R(30), last) > 0) break;
        GM_LOOP();
    }
}
/* 0x800AB210: (by use) ... 3 and 4 */
static void kk_vo3(GM_CTX) {
    static const uint32_t ra[] = { 0x800AB260u, 0x800AB28Cu };
    I2_FN(0x800AB210u);
    kk_voices(GM_PASS, ra, 3, 3 * VOICE_SIZE, 4);
}

/* a voice, now */
static void kk_voice(GM_CTX, uint32_t voice) {
    R(4) = gm_u32(R(3) + KK_VOICES);
    if (CMPS(R(4), 0) == 0) return;
    R(4) = gm_u32(R(4) + voice);
    if (CMPU(R(4), SE_VOC_NO_SOUND) != 0) {
        R(6) = 0;
        R(5) = (uint32_t)(int32_t)gm_s16(R(3) + KK_SND_ARG);
        R(3) = R(3) + KK_SND; VTAIL(R(3), 0, VT_SD_START_SOUND);
    }
}
/* 0x800AB2C0: (by use) ... 5, now */
static void kk_vo5(GM_CTX) {
    kk_voice(GM_PASS, VO_SE_5);
}

/* 0x800AB300: (by use) ... 6, now */
static void kk_attackVo(GM_CTX) {
    kk_voice(GM_PASS, VO_SE_6);
}

/* 0x800AB340: (by use) ... 7 */
static void kk_shellOutVo(GM_CTX) {
    I2_FN(0x800AB340u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + KK_VOICES);
    if (CMPS(R(4), 0) == 0) return;
    R(0) = gm_u32(R(4) + VO_SE_7);
    if (CMPU(R(0), SE_VOC_NO_SOUND) == 0) return;
    LFS(1, R(4) + VO_FRAME_7);
    R(3) = R(3) + KK_ANM; BL(0x800AB378u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31) + KK_SND;
        R(4) = gm_u32(R(31) + KK_VOICES);
        R(6) = 0;
        R(4) = gm_u32(R(4) + VO_SE_7);
        R(5) = (uint32_t)(int32_t)gm_s16(R(31) + KK_SND_ARG);
        VCALL(0x800AB3A4u, R(31), KK_SND, VT_SD_START_SOUND);
    }
}

/* 0x800AB3C0: dEnTorideKokoopa_c::damageSVo: the voice 8 */
static void kk_damageSVo(GM_CTX) {
    kk_voice(GM_PASS, VO_SE_8);
}

/* 0x800AB400: dEnTorideKokoopa_c::damageLVo: the voice 9 */
static void kk_damageLVo(GM_CTX) {
    kk_voice(GM_PASS, VO_SE_9);
}

/* 0x800AB440: (by use) ... 10, or 9 */
static void kk_deadVo(GM_CTX) {
    R(5) = gm_u32(R(3) + KK_VOICES);
    if (CMPS(R(5), 0) == 0) return;
    R(4) = gm_u32(R(5) + VO_SE_10);
    if (CMPU(R(4), SE_VOC_NO_SOUND) != 0) {
        R(6) = 0;
        R(5) = (uint32_t)(int32_t)gm_s16(R(3) + KK_SND_ARG);
        R(3) = R(3) + KK_SND; VTAIL(R(3), 0, VT_SD_START_SOUND);
        return;
    }
    R(4) = gm_u32(R(5) + VO_SE_9);
    if (CMPU(R(4), SE_VOC_NO_SOUND) != 0) {
        R(6) = 0;
        R(5) = (uint32_t)(int32_t)gm_s16(R(3) + KK_SND_ARG);
        R(3) = R(3) + KK_SND; VTAIL(R(3), 0, VT_SD_START_SOUND);
    }
}

/* 0x800AB4A0: (by use) ... 11, now */
static void kk_vo11(GM_CTX) {
    kk_voice(GM_PASS, VO_SE_11);
}

/* 0x800AB4E0: (by use) ... 12 to 14 */
static void kk_vo12(GM_CTX) {
    static const uint32_t ra[] = { 0x800AB530u, 0x800AB55Cu };
    I2_FN(0x800AB4E0u);
    kk_voices(GM_PASS, ra, 12, 12 * VOICE_SIZE, 14);
}

/* 0x800AB590: (by use) a block above, two tiles up */
static void kk_isCeiling(GM_CTX) {
    I2_FN(0x800AB590u);
    LFS(0, F_8);
    LFS(31, F_16);
    NV_R(31, 0);
    NV_R(30, R(3));
    LFS(1, R(3) + KK_POS_Y);
    LFS(30, R(3) + KK_POS);
    FS(29, F(1) - F(0));
    for (;;) {
        FMR(1, 30);
        R(3) = gm_u8(R(30) + KK_BG_LAYER);
        FMR(2, 29);
        BL(0x800AB5E8u, hle_getUnitType__5dBc_cFffUc);
        if (CMPU(R(3), UNIT_SOLID) == 0 || CMPU(R(3), UNIT_8000) == 0) {
            R(3) = 1;
            break;
        }
        NV_R(31, R(31) + 1);
        FS(29, F(29) - F(31));
        if (CMPS(R(31), 2) >= 0) {
            R(3) = 0;
            break;
        }
        GM_LOOP();
    }
}

/* 0x800AB650: (by use) AttackSearch: at the frame when the shot appears */
static void kk_isAimFrame(GM_CTX) {
    I2_FN(0x800AB650u);
    NV_R(31, R(3));
    R(3) = R(3) + KK_STATE_MNG; VCALL(0x800AB678u, R(3), 0, VT_SM_GET_STATE_ID);
    R(4) = KK_STATE_ATTACK_SEARCH; VCALL(0x800AB690u, R(3), 0, VT_SI_IS_EQUAL);
    R(0) = 0u - R(3);
    R(0) = R(0) | R(3);
    R(0) = R(0) >> 31;
    if (CMPS(R(0), 0) == 0 ||
        (R(3) = R(31), VCALL(0x800AB6B4u, R(31), KK_VTABLE, VT_KK_AIM_FRAME), R(3) = R(31) + KK_ANM, BL(0x800AB6BCu, hle_querySomething__Q23m3d6fanm_cFv), CMPS(R(3), 0) == 0)) {
        R(3) = 0;
    } else {
        R(3) = 1;
    }
}

/* 0x800AB6F0: (by use) 0 */
static void kk_aimFrame(GM_CTX) {
    LFS(1, F_0);
}

/* 0x800AB700: (by use) Attack: at the frame of the shot */
static void kk_isShootFrame(GM_CTX) {
    I2_FN(0x800AB700u);
    NV_R(31, R(3));
    R(3) = R(3) + KK_STATE_MNG; VCALL(0x800AB728u, R(3), 0, VT_SM_GET_STATE_ID);
    R(4) = KK_STATE_ATTACK; VCALL(0x800AB740u, R(3), 0, VT_SI_IS_EQUAL);
    R(0) = 0u - R(3);
    R(0) = R(0) | R(3);
    R(0) = R(0) >> 31;
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(31); VCALL(0x800AB764u, R(31), KK_VTABLE, VT_KK_SHOOT_FRAME);
        LFS(0, R(31) + KK_ANM_LAST);
        if (FGT(F(1), F(0))) {
            FMR(1, 0);
        }
        R(3) = R(31) + KK_ANM; BL(0x800AB77Cu, hle_querySomething__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x800AB7B0: (by use) 0 */
static void kk_shootFrame(GM_CTX) {
    LFS(1, F_0);
}

/* 0x800AB7C0: (by use) one to three jumps, the last a big one */
static void kk_battle(GM_CTX) {
    I2_FN(0x800AB7C0u);
    NV_R(31, R(3));
    R(3) = 3; BL(0x800AB7DCu, hle_rndInt__8dGameComFUl);
    R(0) = R(3) + 1;
    gm_set_u32(R(31) + KK_JUMPS, R(0));
    R(3) = R(31); VCALL(0x800AB7F8u, R(31), KK_VTABLE, VT_KK_GRAVITY);
    R(0) = gm_u32(R(31) + KK_JUMPS);
    STFS(R(31) + KK_ACCEL_Y, 1);
    if (CMPS(R(0), 1) <= 0) {
        KK_CHANGE_STATE(R(31), KK_STATE_BIG_JUMP_ST, 0x800AB844u);
    } else {
        KK_CHANGE_STATE(R(31), KK_STATE_JUMP_ST, 0x800AB824u);
    }
}

/* 0x800AB860: (by use) -0.1875 */
static void kk_gravity(GM_CTX) {
    LFS(1, F_M0_1875);
}

/* before a jump: its animation, still, towards a player */
static void kk_init_jump_st(GM_CTX, gptr sp, const uint32_t *ra, uint32_t name) {
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + KK_ANMS_JUMP);
    R(4) = gm_u32(R(4) + name);
    if (CMPS(R(4), 0) != 0) {
        KK_ANIM(R(31), , sp + 8, 1, F_0, R(31) + KK_ANM_RATE, ra[0], ra[1], ra[2], ra[3]);
    }
    LFS(0, F_0);
    R(3) = R(31);
    STFS(R(31) + KK_SPEED, 0);
    R(4) = R(31) + KK_POS;
    STFS(R(31) + KK_SPEED_Y, 0);
    STFS(R(31) + KK_SPEED_Z, 0);
    BL(ra[4], hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(31) + KK_DIRECTION, (uint8_t)R(3));
}
/* 0x800AB870: dEnTorideKokoopa_c::initializeState_Jump_St */
static void kk_initializeState_Jump_St(GM_CTX) {
    static const uint32_t ra[] = { 0x800AB89Cu, 0x800AB8B4u, 0x800AB8C4u, 0x800AB8D0u, 0x800AB8ECu };
    I2_FN(0x800AB870u);
    kk_init_jump_st(GM_PASS, gm_frame_sp, ra, AJ_JUMP_ST);
}

/* 0x800AB910: dEnTorideKokoopa_c::finalizeState_Jump_St */
static void kk_finalizeState_Jump_St(GM_CTX) { }

/* ... turn; then jump */
static void kk_exec_jump_st(GM_CTX, const uint32_t *ra, gptr next) {
    NV_R(30, R(3));
    R(3) = R(3) + KK_MDL; VCALL(ra[0], R(3), 0, VT_M3_PLAY);
    kk_move(GM_PASS, R(30), ra[1], ra[2]);
    kk_stand(GM_PASS, R(30), ra[3]);
    R(3) = R(30); VCALL(ra[4], R(30), KK_VTABLE, VT_KK_TURN_SPEED);
    R(0) = R(3);
    R(3) = R(30); R(4) = (uint32_t)(int32_t)(int16_t)R(0); BL(ra[5], hle_fn_800AA620);
    NV_R(31, R(3));
    R(3) = R(30) + KK_ANM; BL(ra[6], hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0 && CMPS(R(31), 0) != 0) {
        KK_CHANGE_STATE(R(30), next, ra[7]);
    }
}
/* 0x800AB920: dEnTorideKokoopa_c::executeState_Jump_St */
static void kk_executeState_Jump_St(GM_CTX) {
    static const uint32_t ra[] = { 0x800AB94Cu, 0x800AB954u, 0x800AB95Cu, 0x800AB964u, 0x800AB988u, 0x800AB998u, 0x800AB9A4u, 0x800AB9D0u };
    I2_FN(0x800AB920u);
    kk_exec_jump_st(GM_PASS, ra, KK_STATE_JUMP);
}

/* a jump: its speeds, by its life; no further than the edge */
static void kk_init_jump(GM_CTX, gptr sp, const uint32_t *ra, uint32_t name, uint32_t vx, uint32_t vx_last, uint32_t vy, uint32_t vy_last) {
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + KK_ANMS_JUMP);
    R(4) = gm_u32(R(4) + name);
    if (CMPS(R(4), 0) != 0) {
        KK_ANIM(R(30), , sp + 8, 1, F_0, F_1_KK, ra[0], ra[1], ra[2], ra[3]);
    }
    R(3) = gm_u32(R(30) + KK_LIFE);
    NV_R(31, 1);
    VCALL(ra[4], R(3), 0, VT_LF_IS_NON_DAMAGE);
    if (CMPS(R(3), 0) == 0 &&
        (R(3) = gm_u32(R(30) + KK_LIFE), VCALL(ra[5], R(3), 0, VT_LF_IS_ONE_DAMAGE), CMPS(R(3), 0) == 0)) {
        NV_R(31, 0);
    }
    if (CMPS(R(31), 0) == 0) {
        R(3) = gm_u32(R(30) + KK_ANMS_JUMP);
        LFS(1, R(3) + vx_last);
        LFS(0, R(3) + vy_last);
        STFS(sp + 16, 1);
        STFS(sp + 20, 0);
    } else {
        R(3) = gm_u32(R(30) + KK_ANMS_JUMP);
        LFS(1, R(3) + vx);
        LFS(0, R(3) + vy);
        STFS(sp + 16, 1);
        STFS(sp + 20, 0);
    }
    R(3) = R(30); BL(ra[6], hle_fn_800A9FC0);
    R(4) = gm_u8(R(30) + KK_DIRECTION);
    R(3) = EN_MUKI;
    R(0) = BIAS_HI;
    R(4) = gm_u8(R(3) + R(4));
    R(3) = R(30);
    LFS(0, sp + 20);
    R(4) = (uint32_t)(int32_t)(int8_t)R(4);
    gm_set_u32(sp + 24, R(0));
    R(0) = R(4) ^ SIGN_BIT;
    FU(4) = ld64(base, D_INT_BIAS_KK);
    gm_set_u32(sp + 28, R(0));
    LFS(2, sp + 16);
    FU(3) = ld64(base, sp + 24);
    STFS(R(30) + KK_SPEED_Y, 0);
    FS(0, F(3) - F(4));
    FS(0, F(0) * F(1));
    FS(0, F(0) * F(2));
    STFS(R(30) + KK_SPEED, 0);
    VCALL(ra[7], R(30), KK_VTABLE, VT_KK_JUMP_EFFECT);
    R(3) = R(30); VCALL(ra[8], R(30), KK_VTABLE, VT_KK_JUMP_SE);
}
/* 0x800AB9F0: dEnTorideKokoopa_c::initializeState_Jump */
static void kk_initializeState_Jump(GM_CTX) {
    static const uint32_t ra[] = { 0x800ABA20u, 0x800ABA38u, 0x800ABA48u, 0x800ABA54u, 0x800ABA6Cu, 0x800ABA88u, 0x800ABAD0u, 0x800ABB2Cu, 0x800ABB40u };
    I2_FN(0x800AB9F0u);
    kk_init_jump(GM_PASS, gm_frame_sp, ra, AJ_JUMP, AJ_JUMP_VX, AJ_JUMP_VX_LAST, AJ_JUMP_VY, AJ_JUMP_VY_LAST);
}

/* 0x800ABB60: (by use) SE_BOSS_CMN_JUMP_M */
static void kk_jumpSE(GM_CTX) {
    R(4) = SE_BOSS_CMN_JUMP_M;
    R(5) = (uint32_t)(int32_t)gm_s16(R(3) + KK_SND_ARG);
    R(6) = 0; R(3) = R(3) + KK_SND; VTAIL(R(3), 0, VT_SD_START_SOUND);
}

/* 0x800ABB80: dEnTorideKokoopa_c::finalizeState_Jump */
static void kk_finalizeState_Jump(GM_CTX) { }

/* ... until it lands */
static void kk_exec_jump(GM_CTX, const uint32_t *ra) {
    NV_R(31, R(3));
    R(3) = R(3) + KK_MDL; VCALL(ra[0], R(3), 0, VT_M3_PLAY);
    kk_move(GM_PASS, R(31), ra[1], ra[2]);
    R(3) = R(31); VCALL(ra[3], R(31), KK_VTABLE, VT_KK_AIR_EFFECT);
    R(3) = R(31); BL(ra[4], hle_fn_800AA150);
    R(3) = R(31); R(4) = TURN_AIR; BL(ra[5], hle_fn_800AA620);
    R(3) = R(31) + KK_BC; BL(ra[6], hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        KK_CHANGE_STATE(R(31), KK_STATE_LAND_ON, ra[7]);
    }
}
/* 0x800ABB90: dEnTorideKokoopa_c::executeState_Jump */
static void kk_executeState_Jump(GM_CTX) {
    static const uint32_t ra[] = { 0x800ABBB8u, 0x800ABBC0u, 0x800ABBC8u, 0x800ABBDCu, 0x800ABBE4u, 0x800ABBF0u, 0x800ABBF8u, 0x800ABC1Cu };
    I2_FN(0x800ABB90u);
    kk_exec_jump(GM_PASS, ra);
}

/* 0x800ABC30: dEnTorideKokoopa_c::initializeState_BigJump_St */
static void kk_initializeState_BigJump_St(GM_CTX) {
    static const uint32_t ra[] = { 0x800ABC5Cu, 0x800ABC74u, 0x800ABC84u, 0x800ABC90u, 0x800ABCACu };
    I2_FN(0x800ABC30u);
    kk_init_jump_st(GM_PASS, gm_frame_sp, ra, AJ_BIG_JUMP_ST);
}

/* 0x800ABCD0: dEnTorideKokoopa_c::finalizeState_BigJump_St */
static void kk_finalizeState_BigJump_St(GM_CTX) { }

/* 0x800ABCE0: dEnTorideKokoopa_c::executeState_BigJump_St */
static void kk_executeState_BigJump_St(GM_CTX) {
    static const uint32_t ra[] = { 0x800ABD0Cu, 0x800ABD14u, 0x800ABD1Cu, 0x800ABD24u, 0x800ABD48u, 0x800ABD58u, 0x800ABD64u, 0x800ABD90u };
    I2_FN(0x800ABCE0u);
    kk_exec_jump_st(GM_PASS, ra, KK_STATE_BIG_JUMP);
}

/* 0x800ABDB0: dEnTorideKokoopa_c::initializeState_BigJump */
static void kk_initializeState_BigJump(GM_CTX) {
    static const uint32_t ra[] = { 0x800ABDE0u, 0x800ABDF8u, 0x800ABE08u, 0x800ABE14u, 0x800ABE2Cu, 0x800ABE48u, 0x800ABE90u, 0x800ABEECu, 0x800ABF00u };
    I2_FN(0x800ABDB0u);
    kk_init_jump(GM_PASS, gm_frame_sp, ra, AJ_BIG_JUMP, AJ_BIG_JUMP_VX, AJ_BIG_JUMP_VX_LAST, AJ_BIG_JUMP_VY, AJ_BIG_JUMP_VY_LAST);
}

/* 0x800ABF20: dEnTorideKokoopa_c::finalizeState_BigJump */
static void kk_finalizeState_BigJump(GM_CTX) { }

/* 0x800ABF30: dEnTorideKokoopa_c::executeState_BigJump */
static void kk_executeState_BigJump(GM_CTX) {
    static const uint32_t ra[] = { 0x800ABF58u, 0x800ABF60u, 0x800ABF68u, 0x800ABF7Cu, 0x800ABF84u, 0x800ABF90u, 0x800ABF98u, 0x800ABFBCu };
    I2_FN(0x800ABF30u);
    kk_exec_jump(GM_PASS, ra);
}

/* 0x800ABFD0: dEnTorideKokoopa_c::initializeState_LandOn */
static void kk_initializeState_LandOn(GM_CTX) {
    I2_FN(0x800ABFD0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + KK_ANMS_JUMP);
    R(4) = gm_u32(R(4) + AJ_LAND);
    if (CMPS(R(4), 0) != 0) {
        KK_ANIM(R(31), , sp + 8, 1, F_0, R(31) + KK_ANM_RATE, 0x800ABFFCu, 0x800AC014u, 0x800AC024u, 0x800AC030u);
    }
    LFS(0, F_0);
    R(3) = R(31);
    FILLF(R(31) + KK_SPEED, 0, 3);
    VCALL(0x800AC054u, R(31), KK_VTABLE, VT_KK_LAND_EFFECT);
    R(3) = R(31); VCALL(0x800AC068u, R(31), KK_VTABLE, VT_KK_LAND_SE);
}

/* 0x800AC080: (by use) SE_BOSS_CMN_SMART_LAND */
static void kk_landSE(GM_CTX) {
    R(4) = SE_BOSS_CMN_SMART_LAND;
    R(5) = (uint32_t)(int32_t)gm_s16(R(3) + KK_SND_ARG);
    R(6) = 0; R(3) = R(3) + KK_SND; VTAIL(R(3), 0, VT_SD_START_SOUND);
}

/* 0x800AC0A0: dEnTorideKokoopa_c::finalizeState_LandOn */
static void kk_finalizeState_LandOn(GM_CTX) { }

/* 0x800AC0B0: dEnTorideKokoopa_c::executeState_LandOn */
static void kk_executeState_LandOn(GM_CTX) {
    I2_FN(0x800AC0B0u);
    NV_R(31, KK_STATES);
    NV_R(30, R(3));
    R(3) = R(3) + KK_MDL; VCALL(0x800AC0E4u, R(3), 0, VT_M3_PLAY);
    kk_move(GM_PASS, R(30), 0x800AC0ECu, 0x800AC0F4u);
    kk_stand(GM_PASS, R(30), 0x800AC0FCu);
    R(3) = R(30) + KK_ANM; BL(0x800AC114u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) == 0) return;
    R(3) = gm_u32(R(30) + KK_JUMPS);
    R(0) = R(3) - 1;
    gm_set_u32(R(30) + KK_JUMPS, R(0));
    if (CMPS(R(0), 1) > 0) {
        KK_CHANGE_STATE(R(30), KK_STATE_JUMP_ST, 0x800AC148u);
    } else if (!CR_EQ) {
        KK_CHANGE_STATE(R(30), KK_STATE_ATTACK_READY, 0x800AC184u);
    } else {
        KK_CHANGE_STATE(R(30), KK_STATE_BIG_JUMP_ST, 0x800AC168u);
    }
}

/* 0x800AC1A0: dEnTorideKokoopa_c::initializeState_AttackReady */
static void kk_initializeState_AttackReady(GM_CTX) {
    I2_FN(0x800AC1A0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + KK_ANMS_WAIT);
    R(4) = gm_u32(R(4) + AW_TURN);
    if (CMPS(R(4), 0) != 0) {
        KK_ANIM(R(31), , sp + 8, 0, F_0, R(31) + KK_ANM_RATE, 0x800AC1CCu, 0x800AC1E4u, 0x800AC1F4u, 0x800AC200u);
    }
    LFS(0, F_0);
    FILLF(R(31) + KK_SPEED, 0, 3);
}

/* 0x800AC230: dEnTorideKokoopa_c::finalizeState_AttackReady */
static void kk_finalizeState_AttackReady(GM_CTX) { }

/* 0x800AC240: dEnTorideKokoopa_c::executeState_AttackReady */
static void kk_executeState_AttackReady(GM_CTX) {
    I2_FN(0x800AC240u);
    NV_R(31, R(3));
    R(3) = R(3) + KK_MDL; VCALL(0x800AC268u, R(3), 0, VT_M3_PLAY);
    kk_move(GM_PASS, R(31), 0x800AC270u, 0x800AC278u);
    kk_stand(GM_PASS, R(31), 0x800AC280u);
    R(3) = R(31); R(4) = R(31) + KK_POS; BL(0x800AC29Cu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(31) + KK_DIRECTION, (uint8_t)R(3));
    R(3) = R(31); VCALL(0x800AC2B4u, R(31), KK_VTABLE, VT_KK_TURN_SPEED);
    R(0) = R(3);
    R(3) = R(31); R(4) = (uint32_t)(int32_t)(int16_t)R(0); BL(0x800AC2C4u, hle_fn_800AA620);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31); VCALL(0x800AC2E0u, R(31), KK_VTABLE, VT_KK_SET_SHOTS);
        KK_CHANGE_STATE(R(31), KK_STATE_ATTACK_BEGIN, 0x800AC2FCu);
    }
}

/* 0x800AC310: dEnTorideKokoopa_c::initializeState_AttackBegin */
static void kk_initializeState_AttackBegin(GM_CTX) {
    I2_FN(0x800AC310u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + KK_ANMS_ATTACK);
    R(4) = gm_u32(R(4) + AA_BEGIN);
    if (CMPS(R(4), 0) == 0) return;
    KK_ANIM(R(31), , sp + 8, 1, F_0, R(31) + KK_ANM_RATE, 0x800AC33Cu, 0x800AC354u, 0x800AC364u, 0x800AC370u);
}

/* 0x800AC390: dEnTorideKokoopa_c::finalizeState_AttackBegin */
static void kk_finalizeState_AttackBegin(GM_CTX) { }

/* 0x800AC3A0: dEnTorideKokoopa_c::executeState_AttackBegin */
static void kk_executeState_AttackBegin(GM_CTX) {
    I2_FN(0x800AC3A0u);
    NV_R(31, R(3));
    R(3) = R(3) + KK_MDL; VCALL(0x800AC3C8u, R(3), 0, VT_M3_PLAY);
    kk_move(GM_PASS, R(31), 0x800AC3D0u, 0x800AC3D8u);
    kk_stand(GM_PASS, R(31), 0x800AC3E0u);
    R(3) = R(31); BL(0x800AC3F8u, hle_fn_800AA2A0);
    gm_set_u32(R(31) + KK_TARGET, R(3));
    R(3) = R(31); VCALL(0x800AC410u, R(31), KK_VTABLE, VT_KK_TURN_TO_TARGET);
    R(3) = R(31); BL(0x800AC418u, hle_fn_800AA400);
    R(3) = R(31) + KK_ANM; BL(0x800AC420u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0 || (R(3) = gm_u32(R(31) + KK_ANMS_ATTACK), R(0) = gm_u32(R(3) + AA_BEGIN), CMPS(R(0), 0) == 0)) {
        KK_CHANGE_STATE(R(31), KK_STATE_ATTACK_SEARCH, 0x800AC454u);
    }
}

/* 0x800AC470: dEnTorideKokoopa_c::initializeState_AttackSearch */
static void kk_initializeState_AttackSearch(GM_CTX) {
    I2_FN(0x800AC470u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + KK_ANMS_ATTACK);
    R(4) = gm_u32(R(4) + AA_SEARCH);
    if (CMPS(R(4), 0) != 0) {
        KK_ANIM(R(31), , sp + 12, 0, F_0, R(31) + KK_ANM_RATE, 0x800AC49Cu, 0x800AC4B4u, 0x800AC4C4u, 0x800AC4D0u);
    }
    R(3) = gm_u32(R(31) + KK_ANMS_ATTACK);
    R(4) = gm_u32(R(3) + AA_CLR);
    if (CMPS(R(4), 0) != 0) {
        R(3) = R(31) + KK_RES; BL(0x800AC4E8u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(31) + KK_CLR;
        R(4) = R(31) + KK_MDL;
        R(5) = sp + 8; R(6) = 1; R(7) = 1; BL(0x800AC504u, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
        R(3) = R(31) + KK_MDL; R(4) = R(31) + KK_CLR; VCALL(0x800AC51Cu, R(31), KK_MDL, VT_M3_SET_ANM);
        kk_clr_start(GM_PASS, R(31), 0x800AC52Cu);
    }
    R(3) = R(31) + KK_WAND_CC; BL(0x800AC534u, hle_removeFromList__13ActivePhysicsFv);
    R(0) = 1;
    gm_set_u32(R(31) + KK_STEP, R(0));
}

/* 0x800AC550: dEnTorideKokoopa_c::finalizeState_AttackSearch */
static void kk_finalizeState_AttackSearch(GM_CTX) { }

/* 0x800AC560: dEnTorideKokoopa_c::executeState_AttackSearch */
static void kk_executeState_AttackSearch(GM_CTX) {
    I2_FN(0x800AC560u);
    const gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(3) = R(3) + KK_MDL; VCALL(0x800AC58Cu, R(3), 0, VT_M3_PLAY);
    R(3) = gm_u32(R(30) + KK_ANMS_ATTACK);
    R(0) = gm_u32(R(3) + AA_CLR);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(30) + KK_CLR; R(4) = 1; BL(0x800AC5A8u, hle_fn_80166280);
    }
    kk_move(GM_PASS, R(30), 0x800AC5B0u, 0x800AC5B8u);
    kk_stand(GM_PASS, R(30), 0x800AC5C0u);
    R(3) = R(30); BL(0x800AC5D8u, hle_fn_800AA2A0);
    gm_set_u32(R(30) + KK_TARGET, R(3));
    R(3) = R(30); VCALL(0x800AC5F0u, R(30), KK_VTABLE, VT_KK_TURN_TO_TARGET);
    NV_R(31, R(3));
    R(3) = R(30); BL(0x800AC5FCu, hle_fn_800AA400);
    R(3) = R(30); VCALL(0x800AC610u, R(30), KK_VTABLE, VT_KK_AIM_EFFECT);
    R(0) = gm_u32(R(30) + KK_STEP);
    if (CMPS(R(0), 1) == 0) {
        R(3) = R(30); BL(0x800AC630u, hle_fn_800AB650);
        if (CMPS(R(3), 0) == 0) return;
        R(3) = R(30); VCALL(0x800AC64Cu, R(30), KK_VTABLE, VT_KK_CREATE_BULLET);
        gm_set_u32(R(30) + KK_BULLET_ID, R(3));
        R(3) = gm_u32(R(30) + KK_LIFE); VCALL(0x800AC664u, R(3), 0, VT_LF_IS_TWO_DAMAGE);
        if (CMPS(R(3), 0) != 0 && (R(0) = gm_u32(R(30) + KK_SHOTS), CMPS(R(0), 1) == 0)) {
            R(3) = R(30); VCALL(0x800AC68Cu, R(30), KK_VTABLE, VT_KK_AIM_TIME_LAST);
            R(0) = (uint32_t)(int32_t)(int16_t)R(3);
            gm_set_u32(R(30) + KK_AIM_TIMER, R(0));
        } else {
            R(3) = R(30); VCALL(0x800AC6ACu, R(30), KK_VTABLE, VT_KK_AIM_TIME_NORMAL);
            R(3) = (uint32_t)(int32_t)(int16_t)R(3);
            R(0) = BIAS_HI;
            R(3) = R(3) ^ SIGN_BIT;
            gm_set_u32(sp + 12, R(3));
            FU(2) = ld64(base, D_INT_BIAS_KK);
            gm_set_u32(sp + 8, R(0));
            LFS(0, R(30) + KK_ANM_RATE);
            FU(1) = ld64(base, sp + 8);
            FS(1, F(1) - F(2));
            FS(0, F(1) / F(0));
            FCTIWZ(0, 0);
            st64(base, sp + 16, FU(0));
            R(0) = gm_u32(sp + 20);
            gm_set_u32(R(30) + KK_AIM_TIMER, R(0));
        }
        R(0) = 2;
        gm_set_u32(R(30) + KK_STEP, R(0));
    } else {
        if (CMPS(R(0), 2) != 0) return;
        R(3) = gm_u32(R(30) + KK_BULLET_ID);
        if (CMPS(R(3), 0) == 0) {
            R(4) = 0;
        } else {
            BL(0x800AC708u, hle_search__7fBase_cFUi);
            R(4) = R(3);
        }
        R(3) = R(30); BL(0x800AC714u, hle_fn_800AA6A0);
        R(3) = gm_u32(R(30) + KK_AIM_TIMER);
        ADDIC(0, 3, (uint32_t)-1);
        gm_set_u32(R(30) + KK_AIM_TIMER, R(0));
        if (CMPS(R(0), 0) <= 0 && CMPS(R(31), 0) != 0) {
            KK_CHANGE_STATE(R(30), KK_STATE_ATTACK, 0x800AC748u);
        }
    }
}

/* 0x800AC760: (by use) (empty) */
static void kk_aimEffect(GM_CTX) { }

/* 0x800AC770: (by use) no shot: 0 */
static void kk_createBullet(GM_CTX) {
    R(3) = 0;
}

/* 0x800AC780: (by use) 0 */
static void kk_aimTimeLast(GM_CTX) {
    R(3) = 0;
}

/* 0x800AC790: (by use) 0 */
static void kk_aimTimeNormal(GM_CTX) {
    R(3) = 0;
}

/* 0x800AC7A0: dEnTorideKokoopa_c::initializeState_Attack */
static void kk_initializeState_Attack(GM_CTX) {
    I2_FN(0x800AC7A0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + KK_ANMS_ATTACK);
    R(4) = gm_u32(R(4) + AA_ATTACK);
    if (CMPS(R(4), 0) != 0) {
        KK_ANIM(R(31), , sp + 8, 1, F_0, R(31) + KK_ANM_RATE, 0x800AC7CCu, 0x800AC7E4u, 0x800AC7F4u, 0x800AC800u);
    }
    R(4) = R(31); R(3) = R(31) + KK_WAND_CC; R(5) = KK_WAND_CC_DATA; BL(0x800AC814u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(31) + KK_WAND_CC; BL(0x800AC81Cu, hle_ActivePhysics_AddToList);
    R(0) = 1;
    gm_set_u32(R(31) + KK_STEP, R(0));
}

/* 0x800AC840: dEnTorideKokoopa_c::finalizeState_Attack */
static void kk_finalizeState_Attack(GM_CTX) { }

/* 0x800AC850: dEnTorideKokoopa_c::executeState_Attack */
static void kk_executeState_Attack(GM_CTX) {
    I2_FN(0x800AC850u);
    NV_R(30, R(3));
    R(3) = R(3) + KK_MDL; VCALL(0x800AC87Cu, R(3), 0, VT_M3_PLAY);
    kk_move(GM_PASS, R(30), 0x800AC884u, 0x800AC88Cu);
    kk_stand(GM_PASS, R(30), 0x800AC894u);
    R(3) = gm_u32(R(30) + KK_BULLET_ID);
    if (CMPS(R(3), 0) == 0) {
        NV_R(31, 0);
    } else {
        BL(0x800AC8BCu, hle_search__7fBase_cFUi);
        NV_R(31, R(3));
    }
    if (CMPS(R(31), 0) == 0) {
        R(0) = 2;
        gm_set_u32(R(30) + KK_STEP, R(0));
    }
    R(0) = gm_u32(R(30) + KK_STEP);
    if (CMPS(R(0), 1) == 0) {
        R(3) = R(30); R(4) = R(31); BL(0x800AC8F4u, hle_fn_800AA6A0);
        R(3) = R(30); BL(0x800AC8FCu, hle_fn_800AB700);
        if (CMPS(R(3), 0) == 0) return;
        R(0) = gm_u8(R(30) + KK_DIRECTION);
        R(3) = R(30);
        gm_set_u8(R(31) + AC_DIRECTION, (uint8_t)R(0));
        VCALL(0x800AC920u, R(30), KK_VTABLE, VT_KK_SHOOT);
        R(3) = R(30); VCALL(0x800AC934u, R(30), KK_VTABLE, VT_KK_SHOOT_SE);
        R(3) = R(30); VCALL(0x800AC948u, R(30), KK_VTABLE, VT_KK_SHOOT_EFFECT);
        R(3) = R(30); VCALL(0x800AC95Cu, R(30), KK_VTABLE, VT_KK_ATTACK_VO);
        R(0) = 0;
        gm_set_u32(R(30) + KK_BULLET_ID, R(0));
        R(3) = gm_u32(R(30) + KK_ANMS_ATTACK);
        R(0) = gm_u32(R(3) + AA_CLR);
        if (CMPS(R(0), 0) != 0) {
            kk_clr_start(GM_PASS, R(30), 0x800AC984u);
        }
        R(0) = 2;
        gm_set_u32(R(30) + KK_STEP, R(0));
    } else {
        if (CMPS(R(0), 2) != 0) return;
        R(3) = R(30) + KK_ANM; BL(0x800AC998u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) return;
        R(3) = gm_u32(R(30) + KK_SHOTS);
        ADDIC(0, 3, (uint32_t)-1);
        gm_set_u32(R(30) + KK_SHOTS, R(0));
        if (CMPS(R(0), 0) <= 0) {
            KK_CHANGE_STATE(R(30), KK_STATE_ATTACK_END, 0x800AC9ECu);
        } else {
            KK_CHANGE_STATE(R(30), KK_STATE_ATTACK_BEGIN, 0x800AC9CCu);
        }
    }
}

/* 0x800ACA10: (by use) (empty) */
static void kk_shoot(GM_CTX) { }

/* 0x800ACA20: (by use) (empty) */
static void kk_shootSE(GM_CTX) { }

/* 0x800ACA30: (by use) (empty) */
static void kk_shootEffect(GM_CTX) { }

/* 0x800ACA40: dEnTorideKokoopa_c::initializeState_AttackEnd */
static void kk_initializeState_AttackEnd(GM_CTX) {
    I2_FN(0x800ACA40u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + KK_ANMS_ATTACK);
    R(4) = gm_u32(R(4) + AA_END);
    if (CMPS(R(4), 0) != 0) {
        KK_ANIM(R(31), , sp + 8, 0, F_0, R(31) + KK_ANM_RATE, 0x800ACA6Cu, 0x800ACA84u, 0x800ACA94u, 0x800ACAA0u);
    }
    R(0) = 0;
    gm_set_u32(R(31) + KK_ATTACK_MORE, R(0));
    R(3) = R(31); VCALL(0x800ACABCu, R(31), KK_VTABLE, VT_KK_ATTACK_TIME);
    R(0) = 1;
    gm_set_u16(R(31) + KK_TIMER, (uint16_t)R(3));
    gm_set_u32(R(31) + KK_STEP, R(0));
}

/* 0x800ACAE0: (by use) 0 */
static void kk_attackTime(GM_CTX) {
    R(3) = 0;
}

/* 0x800ACAF0: dEnTorideKokoopa_c::finalizeState_AttackEnd */
static void kk_finalizeState_AttackEnd(GM_CTX) {
    R(3) = R(3) + KK_WAND_CC; hle_removeFromList__13ActivePhysicsFv(ctx, base);
}

/* 0x800ACB00: dEnTorideKokoopa_c::executeState_AttackEnd */
static void kk_executeState_AttackEnd(GM_CTX) {
    I2_FN(0x800ACB00u);
    NV_R(31, R(3));
    R(3) = R(3) + KK_MDL; VCALL(0x800ACB28u, R(3), 0, VT_M3_PLAY);
    kk_move(GM_PASS, R(31), 0x800ACB30u, 0x800ACB38u);
    kk_stand(GM_PASS, R(31), 0x800ACB40u);
    R(0) = gm_u32(R(31) + KK_ATTACK_MORE);
    if (CMPS(R(0), 0) != 0 && (R(3) = R(31), VCALL(0x800ACB70u, R(31), KK_VTABLE, VT_KK_ATTACK_MORE), CMPS(R(3), 0) != 0)) return;
    R(0) = gm_u32(R(31) + KK_STEP);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(0) = gm_u16(R(31) + KK_TIMER);
            if (CMPS(R(0), 0) == 0) {
                R(3) = R(31); VCALL(0x800ACBE8u, R(31), KK_VTABLE, VT_KK_BATTLE);
            }
        }
    } else {
        R(0) = gm_u16(R(31) + KK_TIMER);
        if (CMPS(R(0), 0) != 0) return;
        R(3) = R(31); VCALL(0x800ACBB0u, R(31), KK_VTABLE, VT_KK_ATTACK_REST);
        R(4) = 0;
        R(0) = 2;
        gm_set_u16(R(31) + KK_TIMER, (uint16_t)R(3));
        gm_set_u16(R(31) + KK_HEAD_ANG_TO, (uint16_t)R(4));
        gm_set_u32(R(31) + KK_STEP, R(0));
    }
}

/* 0x800ACC00: (by use) 0 */
static void kk_attackMore(GM_CTX) {
    R(3) = 0;
}

/* 0x800ACC10: (by use) 0 */
static void kk_attackRest(GM_CTX) {
    R(3) = 0;
}

/* stomped flat: it stands still, the size SQUASH, for squashWait's frames */
static void kk_start_squash(GM_CTX, gptr sp, uint32_t ra_size, uint32_t ra_wait) {
    LFS(0, F_0);
    R(0) = 0;
    STFS(R(31) + KK_SPEED, 0);
    R(4) = R(31);
    R(3) = sp + 12;
    STFS(R(31) + KK_SPEED_Y, 0);
    STFS(R(31) + KK_SPEED_Z, 0);
    gm_set_u16(R(31) + KK_ANGLE_X, (uint16_t)R(0));
    gm_set_u16(R(31) + KK_ANGLE_Y, (uint16_t)R(0));
    VCALL(ra_size, R(31), KK_VTABLE, VT_KK_SQUASH);
    LFS(2, sp + 12);
    R(3) = R(31);
    STFS(R(31) + KK_SQUASH, 2);
    LFS(1, sp + 16);
    STFS(R(31) + KK_SQUASH_Y, 1);
    LFS(0, sp + 20);
    STFS(R(31) + KK_SQUASH_Z, 0);
    STFV(R(31) + KK_SCALE, 2, 1, 0);
    VCALL(ra_wait, R(31), KK_VTABLE, VT_KK_SQUASH_WAIT);
    R(0) = 1;
    gm_set_u16(R(31) + KK_TIMER, (uint16_t)R(3));
    gm_set_u32(R(31) + KK_STEP, R(0));
}
/* 0x800ACC20: dEnTorideKokoopa_c::initializeState_FumiHit */
static void kk_initializeState_FumiHit(GM_CTX) {
    I2_FN(0x800ACC20u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + KK_ANMS_DAMAGE);
    R(4) = gm_u32(R(4) + AD_SQUASH);
    if (CMPS(R(4), 0) != 0) {
        KK_ANIM(R(31), , sp + 8, 0, F_0, F_1_KK, 0x800ACC4Cu, 0x800ACC64u, 0x800ACC74u, 0x800ACC80u);
    }
    R(3) = R(31); VCALL(0x800ACC94u, R(31), KK_VTABLE, VT_KK_REMOVE_CC);
    R(3) = R(31) + KK_WAND_CC; BL(0x800ACC9Cu, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(31) + KK_WAND_CC; BL(0x800ACCA4u, hle_removeFromList__13ActivePhysicsFv);
    kk_start_squash(GM_PASS, sp, 0x800ACCD8u, 0x800ACD10u);
}

/* 0x800ACD30: (by use) 1.8, 1, 1.2 */
static void kk_squash(GM_CTX) {
    LFS(2, F_1_8);
    LFS(1, F_1_KK);
    LFS(0, F_1_2);
    STFV(R(3), 2, 1, 0);
}

/* 0x800ACD50: (by use) 20 */
static void kk_squashWait(GM_CTX) {
    R(3) = KK_SQUASH_FRAMES;
}

/* 0x800ACD60: dEnTorideKokoopa_c::finalizeState_FumiHit */
static void kk_finalizeState_FumiHit(GM_CTX) { }

/* ... then back to the normal size in squashTime's frames (STEP 1, 2); 1: there */
static int kk_unsquash(GM_CTX, gptr sp, const uint32_t *ra) {
    R(3) = R(3) + KK_MDL; VCALL(ra[0], R(3), 0, VT_M3_PLAY);
    R(3) = R(31) + KK_BC; BL(ra[1], hle_checkFootEnm__5dBc_cFv);
    R(3) = R(31); VCALL(ra[2], R(31), KK_VTABLE, VT_KK_NORMAL_SCALE);
    R(0) = gm_u32(R(31) + KK_STEP);
    if (CMPS(R(0), 1) == 0) {
        R(0) = gm_u16(R(31) + KK_TIMER);
        if (CMPS(R(0), 0) != 0) return 0;
        LFS(3, R(31) + KK_SQUASH_Z);
        R(3) = R(31);
        LFS(2, R(31) + KK_SQUASH_Y);
        LFS(0, R(31) + KK_SQUASH);
        FS(3, F(1) - F(3));
        FS(2, F(1) - F(2));
        FS(0, F(1) - F(0));
        STFV(sp + 20, 0, 2, 3);
        VCALL(ra[3], R(31), KK_VTABLE, VT_KK_SQUASH_TIME);
        if (CMPS(R(3), 0) <= 0) {
            LFV(sp + 20, 2, 1, 0);
            STFV(R(31) + KK_SQUASH_STEP, 2, 1, 0);
        } else {
            R(3) = R(3) ^ SIGN_BIT;
            R(0) = BIAS_HI;
            gm_set_u32(sp + 36, R(3));
            FU(1) = ld64(base, D_INT_BIAS_KK);
            gm_set_u32(sp + 32, R(0));
            LFS(3, F_1_KK);
            FU(0) = ld64(base, sp + 32);
            LFS(2, sp + 28);
            FS(4, F(0) - F(1));
            LFS(1, sp + 24);
            LFS(0, sp + 20);
            FS(3, F(3) / F(4));
            FS(2, F(2) * F(3));
            FS(1, F(1) * F(3));
            FS(0, F(0) * F(3));
            STFV(sp + 8, 0, 1, 2);
            STFV(R(31) + KK_SQUASH_STEP, 0, 1, 2);
        }
        R(0) = 2;
        gm_set_u32(R(31) + KK_STEP, R(0));
    } else {
        if (CMPS(R(0), 2) != 0) return 0;
        LFS(2, R(31) + KK_SCALE_Y);
        LFS(0, R(31) + KK_SQUASH_STEP_Y);
        LFS(5, R(31) + KK_SCALE);
        FS(3, F(2) + F(0));
        LFS(4, R(31) + KK_SQUASH_STEP);
        LFS(2, R(31) + KK_SCALE_Z);
        LFS(0, R(31) + KK_SQUASH_STEP_Z);
        FS(4, F(5) + F(4));
        FCMP(F(3), F(1));
        FS(0, F(2) + F(0));
        STFV(R(31) + KK_SCALE, 4, 3, 0);
        CR_SETBIT(ctx, 2, CR_BIT(ctx, 1) | CR_BIT(ctx, 2));
        if (!CR_EQ) return 0;
        return 1;
    }
    return 0;
}
/* 0x800ACD70: dEnTorideKokoopa_c::executeState_FumiHit */
static void kk_executeState_FumiHit(GM_CTX) {
    static const uint32_t ra[] = { 0x800ACD98u, 0x800ACDA0u, 0x800ACDB4u, 0x800ACE10u };
    I2_FN(0x800ACD70u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    if (!kk_unsquash(GM_PASS, sp, ra)) return;
    STFS(R(31) + KK_SCALE, 1);
    R(3) = R(31);
    STFS(R(31) + KK_SCALE_Y, 1);
    R(4) = KK_STATE_SHELL_ATK_ST;
    STFS(R(31) + KK_SCALE_Z, 1);
    VCALL(0x800ACEF8u, R(31), KK_VTABLE, VT_KK_CHANGE_STATE);
    R(3) = R(31) + KK_STATE_MNG; VCALL(0x800ACF0Cu, R(31), KK_STATE_MNG, VT_SM_REFRESH_STATE);
}

/* 0x800ACF20: dEnTorideKokoopa_c::initializeState_FireHit */
static void kk_initializeState_FireHit(GM_CTX) {
    I2_FN(0x800ACF20u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + KK_ANMS_DAMAGE);
    R(0) = gm_u32(R(4) + AD_SQUASH);
    if (CMPS(R(0), 0) != 0) {
        R(4) = gm_u32(R(4) + AD_HIT); R(3) = R(3) + KK_RES; BL(0x800ACF50u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(31) + KK_ANM;
        R(4) = R(31) + KK_MDL;
        R(5) = sp + 8; R(6) = 0; BL(0x800ACF68u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, F_0);
        R(3) = R(31) + KK_MDL; R(4) = R(31) + KK_ANM; BL(0x800ACF78u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, F_1_KK);
        R(3) = R(31) + KK_ANM; BL(0x800ACF84u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    R(3) = R(31); VCALL(0x800ACF98u, R(31), KK_VTABLE, VT_KK_REMOVE_CC);
    R(3) = R(31) + KK_WAND_CC; BL(0x800ACFA0u, hle_removeFromList__13ActivePhysicsFv);
    R(3) = gm_u32(R(31) + KK_PROPERTIES);
    R(0) = 0;
    LFS(1, F_0);
    LFS(2, F_M0_275);
    R(3) = R(3) & ~PROP_8;
    LFS(0, F_6_5);
    STFS(R(31) + KK_ACCEL_Y, 2);
    STFV(R(31) + KK_SPEED, 1, 0, 1);
    gm_set_u32(R(31) + KK_PROPERTIES, R(3));
    gm_set_u16(R(31) + KK_ANGLE_X, (uint16_t)R(0));
}

/* 0x800ACFF0: dEnTorideKokoopa_c::finalizeState_FireHit */
static void kk_finalizeState_FireHit(GM_CTX) { }

/* 0x800AD000: dEnTorideKokoopa_c::executeState_FireHit */
static void kk_executeState_FireHit(GM_CTX) {
    I2_FN(0x800AD000u);
    NV_R(31, R(3));
    R(3) = R(3) + KK_MDL; VCALL(0x800AD028u, R(3), 0, VT_M3_PLAY);
    kk_move(GM_PASS, R(31), 0x800AD030u, 0x800AD038u);
    R(3) = R(31); VCALL(0x800AD04Cu, R(31), KK_VTABLE, VT_KK_DAMAGE_EFFECT);
    LFS(1, R(31) + KK_SPEED_Y);
    LFS(0, F_2_75);
    if (FLE(F(1), F(0))) {
        KK_CHANGE_STATE(R(31), KK_STATE_SHELL_ATK_ST, 0x800AD07Cu);
    }
}

/* hit: its animation, no collision, thrown up */
static void kk_init_hit(GM_CTX, gptr sp, const uint32_t *ra) {
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + KK_ANMS_DAMAGE);
    R(0) = gm_u32(R(4) + AD_SQUASH);
    if (CMPS(R(0), 0) != 0) {
        R(4) = gm_u32(R(4) + AD_HIT); R(3) = R(3) + KK_RES; BL(ra[0], hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(31) + KK_ANM;
        R(4) = R(31) + KK_MDL;
        R(5) = sp + 8; R(6) = 0; BL(ra[1], hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, F_0);
        R(3) = R(31) + KK_MDL; R(4) = R(31) + KK_ANM; BL(ra[2], hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, F_1_KK);
        R(3) = R(31) + KK_ANM; BL(ra[3], hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    R(3) = R(31); VCALL(ra[4], R(31), KK_VTABLE, VT_KK_REMOVE_CC);
    R(3) = R(31) + KK_WAND_CC; BL(ra[5], hle_removeFromList__13ActivePhysicsFv);
    R(0) = gm_u32(R(31) + KK_PROPERTIES);
    LFS(1, F_0);
    LFS(2, F_M0_275);
    R(0) = R(0) & ~PROP_8;
    LFS(0, F_6_5);
    STFS(R(31) + KK_ACCEL_Y, 2);
    STFV(R(31) + KK_SPEED, 1, 0, 1);
    gm_set_u32(R(31) + KK_PROPERTIES, R(0));
}
/* 0x800AD090: dEnTorideKokoopa_c::initializeState_StarHit */
static void kk_initializeState_StarHit(GM_CTX) {
    static const uint32_t ra[] = { 0x800AD0C0u, 0x800AD0D8u, 0x800AD0E8u, 0x800AD0F4u, 0x800AD108u, 0x800AD110u };
    I2_FN(0x800AD090u);
    kk_init_hit(GM_PASS, gm_frame_sp, ra);
}

/* 0x800AD150: dEnTorideKokoopa_c::finalizeState_StarHit */
static void kk_finalizeState_StarHit(GM_CTX) { }

/* ... then into its shell */
static void kk_exec_hit(GM_CTX, const uint32_t *ra) {
    NV_R(31, R(3));
    R(3) = R(3) + KK_MDL; VCALL(ra[0], R(3), 0, VT_M3_PLAY);
    kk_move(GM_PASS, R(31), ra[1], ra[2]);
    LFS(1, R(31) + KK_SPEED_Y);
    LFS(0, F_2_75);
    if (FLE(F(1), F(0))) {
        KK_CHANGE_STATE(R(31), KK_STATE_SHELL_ATK_ST, ra[3]);
    }
}
/* 0x800AD160: dEnTorideKokoopa_c::executeState_StarHit */
static void kk_executeState_StarHit(GM_CTX) {
    static const uint32_t ra[] = { 0x800AD188u, 0x800AD190u, 0x800AD198u, 0x800AD1C8u };
    I2_FN(0x800AD160u);
    kk_exec_hit(GM_PASS, ra);
}

/* 0x800AD1E0: dEnTorideKokoopa_c::initializeState_QuakeHit */
static void kk_initializeState_QuakeHit(GM_CTX) {
    I2_FN(0x800AD1E0u);
    NV_R(31, R(3));
    VCALL(0x800AD204u, R(3), KK_VTABLE, VT_KK_INIT_STAR_HIT);
    LFS(1, F_0);
    LFS(0, F_5_25);
    STFV(R(31) + KK_SPEED, 1, 0, 1);
}

/* 0x800AD230: dEnTorideKokoopa_c::finalizeState_QuakeHit */
static void kk_finalizeState_QuakeHit(GM_CTX) {
    VTAIL(R(3), KK_VTABLE, VT_KK_FIN_STAR_HIT);
}

/* 0x800AD240: dEnTorideKokoopa_c::executeState_QuakeHit */
static void kk_executeState_QuakeHit(GM_CTX) {
    VTAIL(R(3), KK_VTABLE, VT_KK_EXEC_STAR_HIT);
}

/* 0x800AD250: dEnTorideKokoopa_c::initializeState_SlideHit */
static void kk_initializeState_SlideHit(GM_CTX) {
    static const uint32_t ra[] = { 0x800AD280u, 0x800AD298u, 0x800AD2A8u, 0x800AD2B4u, 0x800AD2C8u, 0x800AD2D0u };
    I2_FN(0x800AD250u);
    kk_init_hit(GM_PASS, gm_frame_sp, ra);
}

/* 0x800AD310: dEnTorideKokoopa_c::finalizeState_SlideHit */
static void kk_finalizeState_SlideHit(GM_CTX) { }

/* 0x800AD320: dEnTorideKokoopa_c::executeState_SlideHit */
static void kk_executeState_SlideHit(GM_CTX) {
    static const uint32_t ra[] = { 0x800AD348u, 0x800AD350u, 0x800AD358u, 0x800AD388u };
    I2_FN(0x800AD320u);
    kk_exec_hit(GM_PASS, ra);
}

/* 0x800AD3A0: dEnTorideKokoopa_c::initializeState_ShellHit */
static void kk_initializeState_ShellHit(GM_CTX) {
    static const uint32_t ra[] = { 0x800AD3D0u, 0x800AD3E8u, 0x800AD3F8u, 0x800AD404u, 0x800AD418u, 0x800AD420u };
    I2_FN(0x800AD3A0u);
    kk_init_hit(GM_PASS, gm_frame_sp, ra);
}

/* 0x800AD460: dEnTorideKokoopa_c::finalizeState_ShellHit */
static void kk_finalizeState_ShellHit(GM_CTX) { }

/* 0x800AD470: dEnTorideKokoopa_c::executeState_ShellHit */
static void kk_executeState_ShellHit(GM_CTX) {
    static const uint32_t ra[] = { 0x800AD498u, 0x800AD4A0u, 0x800AD4A8u, 0x800AD4D8u };
    I2_FN(0x800AD470u);
    kk_exec_hit(GM_PASS, ra);
}

/* 0x800AD4F0: dEnTorideKokoopa_c::initializeState_ShellAtk_St */
static void kk_initializeState_ShellAtk_St(GM_CTX) {
    I2_FN(0x800AD4F0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, KK_STATES);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + KK_SHOW);
    if (CMPS(R(0), SHOW_BODY) == 0) {
        R(4) = gm_u32(R(3) + KK_ANMS_DAMAGE);
        R(4) = gm_u32(R(4) + AD_SHELL_IN);
        if (CMPS(R(4), 0) != 0) {
            KK_ANIM(R(30), , sp + 12, 1, F_4, F_1_KK, 0x800AD534u, 0x800AD54Cu, 0x800AD55Cu, 0x800AD568u);
        }
        R(3) = gm_u32(R(30) + KK_ANMS_DAMAGE);
        R(4) = gm_u32(R(3) + AD_SHELL_IN_2);
        if (CMPS(R(4), 0) != 0) {
            R(3) = R(30) + KK_RES; BL(0x800AD580u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
            gm_set_u32(sp + 8, R(3));
            R(3) = R(30) + KK_SHELL_ANM;
            R(4) = R(30) + KK_SHELL_MDL;
            R(5) = sp + 8; R(6) = 1; BL(0x800AD598u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
            LFS(1, F_0);
            R(3) = R(30) + KK_SHELL_MDL;
            R(4) = R(30) + KK_SHELL_ANM; BL(0x800AD5A8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
            LFS(1, F_1_KK);
            R(3) = R(30) + KK_SHELL_ANM; BL(0x800AD5B4u, hle_setUpdateRate__Q23m3d6banm_cFf);
        }
    }
    R(3) = R(30) + KK_STATE_MNG; VCALL(0x800AD5C8u, R(30), KK_STATE_MNG, VT_SM_GET_OLD_STATE_ID);
    R(4) = KK_STATE_FIRE_HIT; VCALL(0x800AD5DCu, R(3), 0, VT_SI_IS_NOT_EQUAL);
    if (CMPS(R(3), 0) != 0 &&
        (R(3) = R(30) + KK_STATE_MNG, VCALL(0x800AD5F8u, R(30), KK_STATE_MNG, VT_SM_GET_OLD_STATE_ID), R(4) = KK_STATE_SLIDE_HIT, VCALL(0x800AD60Cu, R(3), 0, VT_SI_IS_NOT_EQUAL), CMPS(R(3), 0) != 0) &&
        (R(3) = R(30) + KK_STATE_MNG, VCALL(0x800AD628u, R(30), KK_STATE_MNG, VT_SM_GET_OLD_STATE_ID), R(4) = KK_STATE_STAR_HIT, VCALL(0x800AD63Cu, R(3), 0, VT_SI_IS_NOT_EQUAL), CMPS(R(3), 0) != 0)) {
        LFS(0, F_M0_275);
        R(3) = R(30);
        STFS(R(30) + KK_ACCEL_Y, 0);
        BL(0x800AD654u, hle_fn_800AB590);
        if (CMPS(R(3), 0) == 0) {
            LFS(1, F_0);
            LFS(0, F_5_25);
            STFV(R(30) + KK_SPEED, 1, 0, 1);
        } else {
            LFS(1, F_0);
            LFS(0, F_6_25);
            STFV(R(30) + KK_SPEED, 1, 0, 1);
        }
        LFS(0, F_M4);
        STFS(R(30) + KK_SPEED_MAX_Y, 0);
    }
    R(3) = gm_u32(R(30) + KK_SHOW);
    R(7) = SHELL_SPIN_ADD;
    R(0) = gm_u32(R(30) + KK_PROPERTIES);
    R(6) = 0;
    R(4) = R(3) | SHOW_SHELL;
    R(5) = SHELL_BOUNDS;
    R(0) = R(0) & ~PROP_8;
    gm_set_u16(R(30) + KK_SHELL_SPIN, (uint16_t)R(7));
    R(3) = R(30);
    gm_set_u16(R(30) + KK_HEAD_ANG_TO, (uint16_t)R(6));
    gm_set_u32(R(30) + KK_BOUNDS, R(5));
    gm_set_u32(R(30) + KK_SHOW, R(4));
    gm_set_u32(R(30) + KK_PROPERTIES, R(0));
    VCALL(0x800AD6D4u, R(30), KK_VTABLE, VT_KK_SHELL_IN_SE);
}

/* 0x800AD6F0: (by use) SE_BOSS_CMN_SHELL_IN */
static void kk_shellInSE(GM_CTX) {
    R(4) = SE_BOSS_CMN_SHELL_IN;
    R(5) = (uint32_t)(int32_t)gm_s16(R(3) + KK_SND_ARG);
    R(6) = 0; R(3) = R(3) + KK_SND; VTAIL(R(3), 0, VT_SD_START_SOUND);
}

/* 0x800AD710: dEnTorideKokoopa_c::finalizeState_ShellAtk_St */
static void kk_finalizeState_ShellAtk_St(GM_CTX) {
    VTAIL(R(3), KK_VTABLE, VT_KK_REVIVE_CC);
}

/* 0x800AD720: dEnTorideKokoopa_c::executeState_ShellAtk_St */
static void kk_executeState_ShellAtk_St(GM_CTX) {
    I2_FN(0x800AD720u);
    NV_R(31, R(3));
    NV_R(30, KK_STATES);
    R(3) = R(3) + KK_MDL; VCALL(0x800AD754u, R(3), 0, VT_M3_PLAY);
    R(3) = R(31) + KK_SHELL_MDL; VCALL(0x800AD768u, R(31), KK_SHELL_MDL, VT_M3_PLAY);
    R(3) = R(31) + KK_ANM; BL(0x800AD770u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0 && (R(0) = gm_u32(R(31) + KK_SHOW), CMPS(R(0), SHOW_SHELL) != 0)) {
        R(3) = R(31); BL(0x800AD78Cu, hle_fn_800AA480);
        R(0) = SHOW_SHELL;
        gm_set_u32(R(31) + KK_SHOW, R(0));
    }
    R(3) = R(31) + KK_STATE_MNG; VCALL(0x800AD7A8u, R(31), KK_STATE_MNG, VT_SM_GET_OLD_STATE_ID);
    R(4) = KK_STATE_FIRE_HIT; VCALL(0x800AD7BCu, R(3), 0, VT_SI_IS_EQUAL);
    if (CMPS(R(3), 0) == 0 &&
        (R(3) = R(31) + KK_STATE_MNG, VCALL(0x800AD7D8u, R(31), KK_STATE_MNG, VT_SM_GET_OLD_STATE_ID), R(4) = KK_STATE_SLIDE_HIT, VCALL(0x800AD7ECu, R(3), 0, VT_SI_IS_EQUAL), CMPS(R(3), 0) == 0)) {
        kk_move(GM_PASS, R(31), 0x800AD830u, 0x800AD838u);
    } else {
        LFS(1, R(31) + KK_SPEED_Y);
        LFS(0, F_0);
        if (FGE(F(1), F(0)) || (R(0) = gm_u32(R(31) + KK_SHOW), CMPS(R(0), SHOW_SHELL) == 0)) {
            kk_move(GM_PASS, R(31), 0x800AD81Cu, 0x800AD824u);
        }
    }
    R(0) = gm_u32(R(31) + KK_SHOW);
    if (CMPS(R(0), SHOW_SHELL) != 0) {
        R(3) = R(31) + KK_STATE_MNG; VCALL(0x800AD8B4u, R(31), KK_STATE_MNG, VT_SM_GET_OLD_STATE_ID);
        R(4) = KK_STATE_FIRE_HIT; VCALL(0x800AD8C8u, R(3), 0, VT_SI_IS_EQUAL);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31); VCALL(0x800AD8E4u, R(31), KK_VTABLE, VT_KK_DAMAGE_EFFECT);
        }
    } else {
        R(3) = (uint32_t)(int32_t)gm_s16(R(31) + KK_SHELL_SPIN);
        R(0) = R(3) + SHELL_SPIN_ADD;
        gm_set_u16(R(31) + KK_SHELL_SPIN, (uint16_t)R(0));
        R(0) = (uint32_t)(int32_t)(int16_t)R(0);
        if (CMPS(R(0), SHELL_SPIN_MAX) > 0) {
            R(0) = SHELL_SPIN_MAX;
            gm_set_u16(R(31) + KK_SHELL_SPIN, (uint16_t)R(0));
        }
        R(4) = (uint32_t)(int32_t)gm_s16(R(31) + KK_ANGLE_Y);
        R(3) = R(31);
        R(0) = (uint32_t)(int32_t)gm_s16(R(31) + KK_SHELL_SPIN);
        R(0) = R(4) + R(0);
        gm_set_u16(R(31) + KK_ANGLE_Y, (uint16_t)R(0));
        VCALL(0x800AD888u, R(31), KK_VTABLE, VT_KK_SHELL_ROLL_SE);
        R(3) = R(31); VCALL(0x800AD89Cu, R(31), KK_VTABLE, VT_KK_SHELL_SPIN_EFFECT);
    }
    R(0) = 0;
    gm_set_u16(R(31) + KK_ANGLE_Z, (uint16_t)R(0));
    R(3) = R(31) + KK_BC; BL(0x800AD8F4u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) == 0) return;
    R(3) = R(31); VCALL(0x800AD910u, R(31), KK_VTABLE, VT_KK_SHELL_LAND_SE);
    R(3) = R(31); VCALL(0x800AD924u, R(31), KK_VTABLE, VT_KK_SHELL_LAND_EFFECT);
    R(3) = gm_u32(R(31) + KK_BOUNDS);
    ADDIC(0, 3, (uint32_t)-1);
    gm_set_u32(R(31) + KK_BOUNDS, R(0));
    if (CMPS(R(0), 0) <= 0) {
        LFS(0, F_0);
        R(3) = R(31);
        STFS(R(31) + KK_SPEED_Y, 0);
        R(4) = KK_STATE_SHELL_ATK; VCALL(0x800AD96Cu, R(31), KK_VTABLE, VT_KK_CHANGE_STATE);
    } else {
        R(0) = R(0) << 2;
        R(3) = KK_BOUND_SPEEDS;
        LFS(0, R(3) + R(0));
        STFS(R(31) + KK_SPEED_Y, 0);
    }
}

/* 0x800AD990: (by use) SE_BOSS_CMN_SMART_SHELL_ROLL, held */
static void kk_shellRollSE(GM_CTX) {
    R(4) = SE_BOSS_CMN_SMART_SHELL_ROLL;
    R(5) = (uint32_t)(int32_t)gm_s16(R(3) + KK_SND_ARG);
    R(6) = 0; R(3) = R(3) + KK_SND; VTAIL(R(3), 0, VT_SD_HOLD_SOUND);
}

/* 0x800AD9B0: (by use) SE_BOSS_CMN_SMART_SHELL_LAND */
static void kk_shellLandSE(GM_CTX) {
    R(4) = SE_BOSS_CMN_SMART_SHELL_LAND;
    R(5) = (uint32_t)(int32_t)gm_s16(R(3) + KK_SND_ARG);
    R(6) = 0; R(3) = R(3) + KK_SND; VTAIL(R(3), 0, VT_SD_START_SOUND);
}

/* 0x800AD9D0: dEnTorideKokoopa_c::initializeState_ShellAtk */
static void kk_initializeState_ShellAtk(GM_CTX) {
    I2_FN(0x800AD9D0u);
    NV_R(31, R(3));
    BL(0x800AD9F0u, hle_fn_800B30C0);
    LFS(0, R(31) + KK_LIMIT_R);
    FS(31, F(0) + F(1));
    BL(0x800AD9FCu, hle_fn_800B30C0);
    LFS(0, R(31) + KK_LIMIT_L);
    LFS(2, F_0_5);
    FS(5, F(0) + F(1));
    LFS(0, R(31) + KK_POS);
    FS(1, F(31) + F(5));
    FS(1, F(2) * F(1));
    if (!FGE(F(0), F(1))) {
        R(0) = 0;
        gm_set_u8(R(31) + KK_DIRECTION, (uint8_t)R(0));
    } else {
        R(0) = 1;
        gm_set_u8(R(31) + KK_DIRECTION, (uint8_t)R(0));
    }
    LFS(2, R(31) + KK_POS);
    R(5) = SHELL_TURNS_MIN;
    LFS(1, F_32);
    R(3) = KK_SHELL_SPEEDS;
    R(4) = gm_u8(R(31) + KK_DIRECTION);
    FS(0, F(2) - F(1));
    LFS(4, F_0_3);
    R(0) = R(4) << 2;
    R(6) = gm_u32(R(31) + KK_PROPERTIES);
    LFS(3, R(3) + R(0));
    R(0) = R(6) & ~PROP_200;
    gm_set_u32(R(31) + KK_PROPERTIES, R(0));
    gm_set_u32(R(31) + KK_SHELL_TURNS, R(5));
    STFS(R(31) + KK_ACCEL_X, 4);
    STFS(R(31) + KK_SPEED, 3);
    if (FLT(F(0), F(5))) {
        FS(0, F(1) + F(5));
        R(0) = SHELL_TURNS_MAX;
        STFS(R(31) + KK_SPEED_MAX, 3);
        STFS(R(31) + KK_SHELL_TURN_X, 0);
        gm_set_u32(R(31) + KK_SHELL_TURNS, R(0));
    } else {
        FS(0, F(1) + F(2));
        if (!FGT(F(0), F(31))) {
            R(0) = R(4) ^ 0x1u;
            STFS(R(31) + KK_SHELL_TURN_X, 2);
            R(0) = R(0) << 2;
            LFS(0, R(3) + R(0));
            STFS(R(31) + KK_SPEED_MAX, 0);
        } else {
            FS(0, F(31) - F(1));
            R(0) = SHELL_TURNS_MAX;
            STFS(R(31) + KK_SPEED_MAX, 3);
            STFS(R(31) + KK_SHELL_TURN_X, 0);
            gm_set_u32(R(31) + KK_SHELL_TURNS, R(0));
        }
    }
}

/* 0x800ADAF0: dEnTorideKokoopa_c::finalizeState_ShellAtk */
static void kk_finalizeState_ShellAtk(GM_CTX) {
    R(0) = gm_u32(R(3) + KK_PROPERTIES);
    R(0) = R(0) | PROP_200;
    gm_set_u32(R(3) + KK_PROPERTIES, R(0));
}

/* 0x800ADB00: dEnTorideKokoopa_c::executeState_ShellAtk */
static void kk_executeState_ShellAtk(GM_CTX) {
    I2_FN(0x800ADB00u);
    NV_R(31, R(3));
    BL(0x800ADB20u, hle_HandleXSpeed);
    R(3) = R(31); BL(0x800ADB28u, hle_HandleYSpeed);
    LFS(31, R(31) + KK_POS);
    R(3) = R(31); BL(0x800ADB34u, hle_doSpriteMovement);
    kk_stand(GM_PASS, R(31), 0x800ADB3Cu);
    LFS(1, R(31) + KK_SPEED);
    LFS(0, F_0);
    if (!FGE(F(1), F(0))) {
        R(0) = 1;
        gm_set_u8(R(31) + KK_DIRECTION, (uint8_t)R(0));
    } else {
        R(0) = 0;
        gm_set_u8(R(31) + KK_DIRECTION, (uint8_t)R(0));
    }
    R(0) = gm_u32(R(31) + KK_SHELL_TURNS);
    R(4) = 0;
    R(5) = (uint32_t)(int32_t)gm_s16(R(31) + KK_ANGLE_Y);
    R(3) = (uint32_t)(int32_t)gm_s16(R(31) + KK_SHELL_SPIN);
    const int c1 = CMPS(R(0), 1);
    R(0) = R(5) + R(3);
    gm_set_u16(R(31) + KK_ANGLE_Y, (uint16_t)R(0));
    if (c1 > 0) {
        R(0) = gm_u8(R(31) + KK_DIRECTION);
        R(3) = KK_SHELL_TILT;
        R(0) = R(0) << 1;
        R(0) = (uint32_t)(int32_t)gm_s16(R(3) + R(0));
        R(0) = 0u - R(0);
        R(4) = (uint32_t)(int32_t)(int16_t)R(0);
    }
    R(3) = R(31) + KK_ANGLE_Z; R(5) = TILT_STEP; BL(0x800ADBB8u, hle_SmoothRotation__FPsss);
    R(3) = R(31); VCALL(0x800ADBCCu, R(31), KK_VTABLE, VT_KK_SHELL_ROLL_SE);
    R(3) = R(31); VCALL(0x800ADBE0u, R(31), KK_VTABLE, VT_KK_SHELL_SPIN_EFFECT);
    R(3) = R(31); VCALL(0x800ADBF4u, R(31), KK_VTABLE, VT_KK_SHELL_RUN_EFFECT);
    LFS(1, R(31) + KK_SHELL_TURN_X);
    if (!FLT(F(31), F(1)) || (LFS(0, R(31) + KK_POS), !FGE(F(0), F(1)))) {
        LFS(1, R(31) + KK_SHELL_TURN_X);
        if (!FGT(F(31), F(1))) return;
        LFS(0, R(31) + KK_POS);
        if (!FLE(F(0), F(1))) return;
    }
    R(3) = gm_u32(R(31) + KK_SHELL_TURNS);
    ADDIC(0, 3, (uint32_t)-1);
    gm_set_u32(R(31) + KK_SHELL_TURNS, R(0));
    if (CMPS(R(0), 0) > 0) {
        LFS(0, R(31) + KK_SPEED_MAX);
        FNEG(0, 0);
        STFS(R(31) + KK_SPEED_MAX, 0);
        return;
    }
    LFS(0, F_0);
    R(3) = R(31);
    STFS(R(31) + KK_SPEED, 0);
    R(4) = R(31) + KK_POS; BL(0x800ADC60u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(31) + KK_DIRECTION, (uint8_t)R(3));
    R(3) = R(31); VCALL(0x800ADC78u, R(31), KK_VTABLE, VT_KK_SIDE_ANGLE);
    R(5) = gm_u8(R(31) + KK_DIRECTION);
    R(4) = EN_MUKI;
    R(0) = 0;
    R(5) = gm_u8(R(4) + R(5));
    gm_set_u16(R(31) + KK_ANGLE_Z, (uint16_t)R(0));
    R(4) = KK_STATE_SHELL_OUT;
    R(0) = (uint32_t)(int32_t)(int8_t)R(5);
    R(0) = (uint32_t)((int32_t)R(0) * (int32_t)R(3));
    R(3) = R(31);
    gm_set_u16(R(31) + KK_ANGLE_Y, (uint16_t)R(0));
    VCALL(0x800ADCB8u, R(31), KK_VTABLE, VT_KK_CHANGE_STATE);
}

/* 0x800ADCE0: dEnTorideKokoopa_c::initializeState_ShellOut */
static void kk_initializeState_ShellOut(GM_CTX) {
    I2_FN(0x800ADCE0u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + KK_ANMS_DAMAGE);
    R(4) = gm_u32(R(4) + AD_SHELL_OUT);
    if (CMPS(R(4), 0) != 0) {
        KK_ANIM(R(31), , sp + 12, 1, F_1_KK, F_1_KK, 0x800ADD0Cu, 0x800ADD24u, 0x800ADD34u, 0x800ADD40u);
    }
    R(3) = gm_u32(R(31) + KK_ANMS_DAMAGE);
    R(4) = gm_u32(R(3) + AD_SHELL_OUT_2);
    if (CMPS(R(4), 0) != 0) {
        KK_ANIM(R(31), SHELL_, sp + 8, 1, F_1_KK, F_1_KK, 0x800ADD58u, 0x800ADD70u, 0x800ADD80u, 0x800ADD8Cu);
    }
    R(0) = gm_u32(R(31) + KK_PROPERTIES);
    R(3) = R(31);
    LFS(0, F_0);
    R(0) = R(0) | PROP_8;
    STFS(R(31) + KK_SPEED_MAX, 0);
    STFS(R(31) + KK_ACCEL_X, 0);
    FILLF(R(31) + KK_SPEED, 0, 3);
    gm_set_u32(R(31) + KK_PROPERTIES, R(0));
    VCALL(0x800ADDC4u, R(31), KK_VTABLE, VT_KK_SHELL_OUT_SE);
    R(3) = R(31); VCALL(0x800ADDD8u, R(31), KK_VTABLE, VT_KK_SHELL_OUT_VO);
    R(3) = gm_u32(R(31) + KK_LIFE); VCALL(0x800ADDECu, R(3), 0, VT_LF_IS_TWO_DAMAGE);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(SNDSCENEMGR_P); R(4) = BGM_2048; BL(0x800ADE00u, hle_fn_8019bd90__11SndSceneMgrFi);
    }
    R(0) = 1;
    gm_set_u32(R(31) + KK_STEP, R(0));
}

/* 0x800ADE20: (by use) SE_BOSS_CMN_SHELL_OUT */
static void kk_shellOutSE(GM_CTX) {
    R(4) = SE_BOSS_CMN_SHELL_OUT;
    R(5) = (uint32_t)(int32_t)gm_s16(R(3) + KK_SND_ARG);
    R(6) = 0; R(3) = R(3) + KK_SND; VTAIL(R(3), 0, VT_SD_START_SOUND);
}

/* 0x800ADE40: dEnTorideKokoopa_c::finalizeState_ShellOut */
static void kk_finalizeState_ShellOut(GM_CTX) { }

/* 0x800ADE50: dEnTorideKokoopa_c::executeState_ShellOut */
static void kk_executeState_ShellOut(GM_CTX) {
    I2_FN(0x800ADE50u);
    NV_R(31, R(3));
    R(3) = R(3) + KK_MDL; VCALL(0x800ADE78u, R(3), 0, VT_M3_PLAY);
    R(3) = R(31) + KK_SHELL_MDL; VCALL(0x800ADE8Cu, R(31), KK_SHELL_MDL, VT_M3_PLAY);
    kk_move(GM_PASS, R(31), 0x800ADE94u, 0x800ADE9Cu);
    kk_stand(GM_PASS, R(31), 0x800ADEA4u);
    R(3) = R(31); VCALL(0x800ADEC8u, R(31), KK_VTABLE, VT_KK_IS_SHELL_OUT_FRAME);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31); VCALL(0x800ADEE4u, R(31), KK_VTABLE, VT_KK_SHELL_OUT_EVENT);
    }
    R(3) = R(31); VCALL(0x800ADEF8u, R(31), KK_VTABLE, VT_KK_SHELL_OUT_VO);
    R(0) = gm_u32(R(31) + KK_STEP);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = R(31) + KK_ANM; BL(0x800ADFB0u, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(31); VCALL(0x800ADFCCu, R(31), KK_VTABLE, VT_KK_BATTLE);
            }
        }
        return;
    }
    R(0) = gm_u32(R(31) + KK_SHOW);
    R(0) = R(0) & SHOW_BODY;
    if (CMPS(R(0), 0) == 0 &&
        (R(3) = R(31), VCALL(0x800ADF30u, R(31), KK_VTABLE, VT_KK_BODY_OUT_FRAME), R(3) = R(31) + KK_ANM, BL(0x800ADF38u, hle_querySomething__Q23m3d6fanm_cFv), CMPS(R(3), 0) != 0)) {
        R(0) = gm_u32(R(31) + KK_SHOW);
        R(0) = R(0) | SHOW_BODY;
        gm_set_u32(R(31) + KK_SHOW, R(0));
    }
    R(0) = gm_u32(R(31) + KK_SHOW);
    R(0) = R(0) & SHOW_SHELL;
    if (CMPS(R(0), 0) != 0 &&
        (R(3) = R(31), VCALL(0x800ADF6Cu, R(31), KK_VTABLE, VT_KK_SHELL_OFF_FRAME), R(3) = R(31) + KK_ANM, BL(0x800ADF74u, hle_querySomething__Q23m3d6fanm_cFv), CMPS(R(3), 0) != 0)) {
        R(0) = gm_u32(R(31) + KK_SHOW);
        R(0) = R(0) & ~SHOW_SHELL;
        gm_set_u32(R(31) + KK_SHOW, R(0));
    }
    R(0) = gm_u32(R(31) + KK_SHOW);
    if (CMPS(R(0), SHOW_BODY) == 0) {
        R(3) = R(31); BL(0x800ADF9Cu, hle_fn_800AA4F0);
        R(0) = 2;
        gm_set_u32(R(31) + KK_STEP, R(0));
    }
}

/* 0x800ADFE0: (by use) 0 */
static void kk_isShellOutFrame(GM_CTX) {
    R(3) = 0;
}

/* 0x800ADFF0: (by use) (empty) */
static void kk_shellOutEvent(GM_CTX) { }

/* 0x800AE000: (by use) 0 */
static void kk_bodyOutFrame(GM_CTX) {
    LFS(1, F_0);
}

/* 0x800AE010: (by use) 0 */
static void kk_shellOffFrame(GM_CTX) {
    LFS(1, F_0);
}

/* 0x800AE020: dEnTorideKokoopa_c::initializeState_DieFumi_St */
static void kk_initializeState_DieFumi_St(GM_CTX) {
    I2_FN(0x800AE020u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + KK_ANMS_DAMAGE);
    R(4) = gm_u32(R(4) + AD_SQUASH);
    if (CMPS(R(4), 0) != 0) {
        KK_ANIM(R(31), , sp + 8, 0, F_3_KK, F_1_KK, 0x800AE04Cu, 0x800AE064u, 0x800AE074u, 0x800AE080u);
    }
    R(3) = R(31); VCALL(0x800AE094u, R(31), KK_VTABLE, VT_KK_REMOVE_CC);
    kk_start_squash(GM_PASS, sp, 0x800AE0C8u, 0x800AE100u);
}

/* 0x800AE120: dEnTorideKokoopa_c::finalizeState_DieFumi_St */
static void kk_finalizeState_DieFumi_St(GM_CTX) { }

/* 0x800AE130: dEnTorideKokoopa_c::executeState_DieFumi_St */
static void kk_executeState_DieFumi_St(GM_CTX) {
    static const uint32_t ra[] = { 0x800AE158u, 0x800AE160u, 0x800AE174u, 0x800AE1D0u };
    I2_FN(0x800AE130u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    if (!kk_unsquash(GM_PASS, sp, ra)) return;
    STFS(R(31) + KK_SCALE, 1);
    R(3) = R(31);
    STFS(R(31) + KK_SCALE_Y, 1);
    R(4) = BOSS_STATE_DIE_FUMI;
    STFS(R(31) + KK_SCALE_Z, 1);
    VCALL(0x800AE2B8u, R(31), KK_VTABLE, VT_KK_CHANGE_STATE);
}

/* 0x800AE2D0: dEnTorideKokoopa_c::initializeState_DieFire */
static void kk_initializeState_DieFire(GM_CTX) {
    I2_FN(0x800AE2D0u);
    NV_R(31, R(3));
    BL(0x800AE2E8u, hle_fn_80099F80);
    R(0) = DIE_FRAMES;
    gm_set_u16(R(31) + KK_TIMER, (uint16_t)R(0));
}

/* 0x800AE310: dEnTorideKokoopa_c::finalizeState_DieFire */
static void kk_finalizeState_DieFire(GM_CTX) { }

/* 0x800AE320: dEnTorideKokoopa_c::executeState_DieFire */
static void kk_executeState_DieFire(GM_CTX) {
    I2_FN(0x800AE320u);
    NV_R(31, R(3));
    R(0) = gm_u16(R(3) + KK_TIMER);
    if (CMPS(R(0), 0) != 0) {
        VCALL(0x800AE350u, R(3), KK_VTABLE, VT_KK_DAMAGE_EFFECT);
    }
    R(3) = R(31); BL(0x800AE358u, hle_fn_80099FA0);
}

/* 0x800AE370: dEnTorideKokoopa_c::initializeState_DieShell */
static void kk_initializeState_DieShell(GM_CTX) {
    I2_FN(0x800AE370u);
    NV_R(31, R(3));
    BL(0x800AE388u, hle_fn_80099FE0);
    R(0) = DIE_FRAMES;
    gm_set_u16(R(31) + KK_TIMER, (uint16_t)R(0));
}

/* 0x800AE3B0: dEnTorideKokoopa_c::finalizeState_DieShell */
static void kk_finalizeState_DieShell(GM_CTX) { }

/* 0x800AE3C0: dEnTorideKokoopa_c::executeState_DieShell */
static void kk_executeState_DieShell(GM_CTX) {
    I2_FN(0x800AE3C0u);
    NV_R(31, R(3));
    R(0) = gm_u16(R(3) + KK_TIMER);
    if (CMPS(R(0), 0) != 0) {
        VCALL(0x800AE3F0u, R(3), KK_VTABLE, VT_KK_DIE_SHELL_EFFECT);
    }
    R(3) = R(31); BL(0x800AE3F8u, hle_fn_8009A000);
}

/* 0x800AE410: (by use) (empty) */
static void kk_dieShellEffect(GM_CTX) { }

/* 0x800AE420: dEnTorideKokoopa_c::initializeState_DemoWait */
static void kk_initializeState_DemoWait(GM_CTX) {
    I2_FN(0x800AE420u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + KK_ANMS_DEMO);
    if (CMPS(R(4), 0) != 0 && (R(4) = gm_u32(R(4) + AE_WAIT), CMPS(R(4), 0) != 0)) {
        KK_ANIM(R(31), , sp + 8, 0, F_0, F_1_KK, 0x800AE454u, 0x800AE46Cu, 0x800AE47Cu, 0x800AE488u);
    }
    LFS(0, F_0);
    R(3) = R(31);
    STFS(R(31) + KK_SPEED, 0);
    R(4) = R(31) + KK_POS;
    STFS(R(31) + KK_SPEED_Y, 0);
    STFS(R(31) + KK_SPEED_Z, 0);
    BL(0x800AE4A4u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(31) + KK_DIRECTION, (uint8_t)R(3));
    R(3) = R(31); VCALL(0x800AE4BCu, R(31), KK_VTABLE, VT_KK_SIDE_ANGLE);
    R(5) = gm_u8(R(31) + KK_DIRECTION);
    R(4) = EN_MUKI;
    R(0) = 1;
    R(4) = gm_u8(R(4) + R(5));
    gm_set_u32(R(31) + KK_SHOW, R(0));
    R(0) = (uint32_t)(int32_t)(int8_t)R(4);
    R(0) = (uint32_t)((int32_t)R(0) * (int32_t)R(3));
    gm_set_u16(R(31) + KK_ANGLE_Y, (uint16_t)R(0));
}

/* 0x800AE500: dEnTorideKokoopa_c::finalizeState_DemoWait */
static void kk_finalizeState_DemoWait(GM_CTX) { }

/* 0x800AE510: dEnTorideKokoopa_c::executeState_DemoWait */
static void kk_executeState_DemoWait(GM_CTX) {
    I2_FN(0x800AE510u);
    NV_R(31, R(3));
    R(3) = R(3) + KK_MDL; VCALL(0x800AE538u, R(3), 0, VT_M3_PLAY);
    kk_move(GM_PASS, R(31), 0x800AE540u, 0x800AE548u);
    kk_stand(GM_PASS, R(31), 0x800AE550u);
}

/* a demo: an animation, its face, its voice */
static void kk_init_demo(GM_CTX, gptr sp, const uint32_t *ra, uint32_t name, gptr blend, uint32_t voice) {
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + KK_ANMS_DEMO);
    R(4) = gm_u32(R(4) + name);
    if (CMPS(R(4), 0) != 0) {
        KK_ANIM(R(31), , sp + 12, 1, blend, F_1_KK, ra[0], ra[1], ra[2], ra[3]);
        R(4) = gm_u32(R(31) + KK_ANMS_DEMO);
        R(3) = R(31) + KK_RES; R(4) = gm_u32(R(4) + name); BL(ra[4], hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(R(31) + KK_PAT_RES, R(3));
        R(4) = R(31) + KK_MDL;
        R(5) = sp + 8;
        R(6) = 0;
        gm_set_u32(sp + 8, R(3));
        R(3) = R(31) + KK_PAT; R(7) = 1; BL(ra[5], hle_bindEntry__Q23m3d11anmTexPat_cFv);
        LFS(1, F_0);
        R(3) = R(31) + KK_MDL; R(4) = R(31) + KK_PAT; BL(ra[6], hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, F_1_KK);
        R(3) = R(31) + KK_PAT; R(4) = 0; BL(ra[7], hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    }
    R(3) = R(31); VCALL(ra[8], R(31), KK_VTABLE, voice);
}
/* 0x800AE580: dEnTorideKokoopa_c::initializeState_DemoAwake */
static void kk_initializeState_DemoAwake(GM_CTX) {
    static const uint32_t ra[] = { 0x800AE5ACu, 0x800AE5C4u, 0x800AE5D4u, 0x800AE5E0u, 0x800AE5F0u, 0x800AE610u, 0x800AE620u, 0x800AE630u, 0x800AE644u };
    I2_FN(0x800AE580u);
    kk_init_demo(GM_PASS, gm_frame_sp, ra, AE_AWAKE, F_5, VT_KK_AWAKE_VO);
}

/* 0x800AE660: dEnTorideKokoopa_c::finalizeState_DemoAwake */
static void kk_finalizeState_DemoAwake(GM_CTX) { }

/* 0x800AE670: dEnTorideKokoopa_c::executeState_DemoAwake */
static void kk_executeState_DemoAwake(GM_CTX) {
    I2_FN(0x800AE670u);
    NV_R(31, R(3));
    R(3) = R(3) + KK_MDL; VCALL(0x800AE698u, R(3), 0, VT_M3_PLAY);
    R(3) = R(31) + KK_PAT; VCALL(0x800AE6ACu, R(31), KK_PAT, VT_BA_PLAY);
    R(3) = R(31); VCALL(0x800AE6C0u, R(31), KK_VTABLE, VT_KK_DEMO_AWAKE);
    kk_move(GM_PASS, R(31), 0x800AE6C8u, 0x800AE6D0u);
    R(3) = R(31); VCALL(0x800AE6E4u, R(31), KK_VTABLE, VT_KK_AWAKE_VO);
    kk_stand(GM_PASS, R(31), 0x800AE6ECu);
    R(3) = R(31) + KK_ANM; BL(0x800AE704u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        KK_CHANGE_STATE(R(31), KK_STATE_DEMO_AWAKE_WAIT, 0x800AE728u);
    }
}

/* 0x800AE740: (by use) (empty) */
static void kk_demoAwake(GM_CTX) { }

/* a demo: an animation that goes on, with its face */
static void kk_init_demo_wait(GM_CTX, gptr sp, const uint32_t *ra, uint32_t name) {
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + KK_ANMS_DEMO);
    R(4) = gm_u32(R(4) + name);
    if (CMPS(R(4), 0) == 0) return;
    KK_ANIM(R(31), , sp + 12, 0, F_0, F_1_KK, ra[0], ra[1], ra[2], ra[3]);
    R(4) = gm_u32(R(31) + KK_ANMS_DEMO);
    R(3) = R(31) + KK_RES; R(4) = gm_u32(R(4) + name); BL(ra[4], hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(31) + KK_PAT_RES, R(3));
    R(4) = R(31) + KK_MDL;
    R(5) = sp + 8;
    R(6) = 0;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + KK_PAT; R(7) = 0; BL(ra[5], hle_bindEntry__Q23m3d11anmTexPat_cFv);
    LFS(1, F_0);
    R(3) = R(31) + KK_MDL; R(4) = R(31) + KK_PAT; BL(ra[6], hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, F_1_KK);
    R(3) = R(31) + KK_PAT; R(4) = 0; BL(ra[7], hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
}
/* 0x800AE750: dEnTorideKokoopa_c::initializeState_DemoAwake_Wait */
static void kk_initializeState_DemoAwake_Wait(GM_CTX) {
    static const uint32_t ra[] = { 0x800AE77Cu, 0x800AE794u, 0x800AE7A4u, 0x800AE7B0u, 0x800AE7C0u, 0x800AE7E0u, 0x800AE7F0u, 0x800AE800u };
    I2_FN(0x800AE750u);
    kk_init_demo_wait(GM_PASS, gm_frame_sp, ra, AE_AWAKE_WAIT);
}

/* 0x800AE820: dEnTorideKokoopa_c::finalizeState_DemoAwake_Wait */
static void kk_finalizeState_DemoAwake_Wait(GM_CTX) { }

/* a demo goes on */
static void kk_exec_demo_wait(GM_CTX, const uint32_t *ra) {
    NV_R(31, R(3));
    R(3) = R(3) + KK_MDL; VCALL(ra[0], R(3), 0, VT_M3_PLAY);
    R(3) = R(31) + KK_PAT; VCALL(ra[1], R(31), KK_PAT, VT_BA_PLAY);
    kk_move(GM_PASS, R(31), ra[2], ra[3]);
    kk_stand(GM_PASS, R(31), ra[4]);
}
/* 0x800AE830: dEnTorideKokoopa_c::executeState_DemoAwake_Wait */
static void kk_executeState_DemoAwake_Wait(GM_CTX) {
    static const uint32_t ra[] = { 0x800AE858u, 0x800AE86Cu, 0x800AE874u, 0x800AE87Cu, 0x800AE884u };
    I2_FN(0x800AE830u);
    kk_exec_demo_wait(GM_PASS, ra);
}

/* 0x800AE8B0: dEnTorideKokoopa_c::initializeState_DemoIkaku */
static void kk_initializeState_DemoIkaku(GM_CTX) {
    static const uint32_t ra[] = { 0x800AE8DCu, 0x800AE8F4u, 0x800AE904u, 0x800AE910u, 0x800AE920u, 0x800AE940u, 0x800AE950u, 0x800AE960u, 0x800AE974u };
    I2_FN(0x800AE8B0u);
    kk_init_demo(GM_PASS, gm_frame_sp, ra, AE_IKAKU, F_0, VT_KK_IKAKU_VO);
}

/* 0x800AE990: dEnTorideKokoopa_c::finalizeState_DemoIkaku */
static void kk_finalizeState_DemoIkaku(GM_CTX) { }

/* 0x800AE9A0: dEnTorideKokoopa_c::executeState_DemoIkaku */
static void kk_executeState_DemoIkaku(GM_CTX) {
    I2_FN(0x800AE9A0u);
    NV_R(31, R(3));
    R(3) = R(3) + KK_MDL; VCALL(0x800AE9C8u, R(3), 0, VT_M3_PLAY);
    R(3) = R(31) + KK_PAT; VCALL(0x800AE9DCu, R(31), KK_PAT, VT_BA_PLAY);
    R(3) = R(31); VCALL(0x800AE9F0u, R(31), KK_VTABLE, VT_KK_DEMO_IKAKU);
    R(3) = R(31); VCALL(0x800AEA04u, R(31), KK_VTABLE, VT_KK_IKAKU_EFFECT);
    R(3) = R(31); VCALL(0x800AEA18u, R(31), KK_VTABLE, VT_KK_IKAKU_VO);
    kk_move(GM_PASS, R(31), 0x800AEA20u, 0x800AEA28u);
    kk_stand(GM_PASS, R(31), 0x800AEA30u);
    R(3) = R(31) + KK_ANM; BL(0x800AEA48u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        KK_CHANGE_STATE(R(31), KK_STATE_DEMO_IKAKU_WAIT, 0x800AEA6Cu);
    }
}

/* 0x800AEA80: (by use) (empty) */
static void kk_demoIkaku(GM_CTX) { }

/* 0x800AEA90: (by use) (empty) */
static void kk_ikakuEffect(GM_CTX) { }

/* 0x800AEAA0: dEnTorideKokoopa_c::initializeState_DemoIkaku_Wait */
static void kk_initializeState_DemoIkaku_Wait(GM_CTX) {
    static const uint32_t ra[] = { 0x800AEACCu, 0x800AEAE4u, 0x800AEAF4u, 0x800AEB00u, 0x800AEB10u, 0x800AEB30u, 0x800AEB40u, 0x800AEB50u };
    I2_FN(0x800AEAA0u);
    kk_init_demo_wait(GM_PASS, gm_frame_sp, ra, AE_IKAKU_WAIT);
}

/* 0x800AEB70: dEnTorideKokoopa_c::finalizeState_DemoIkaku_Wait */
static void kk_finalizeState_DemoIkaku_Wait(GM_CTX) { }

/* 0x800AEB80: dEnTorideKokoopa_c::executeState_DemoIkaku_Wait */
static void kk_executeState_DemoIkaku_Wait(GM_CTX) {
    static const uint32_t ra[] = { 0x800AEBA8u, 0x800AEBBCu, 0x800AEBC4u, 0x800AEBCCu, 0x800AEBD4u };
    I2_FN(0x800AEB80u);
    kk_exec_demo_wait(GM_PASS, ra);
}

/* 0x800AEC00: dEnTorideKokoopa_c::initializeState_DemoEscape_St */
static void kk_initializeState_DemoEscape_St(GM_CTX) { }

/* 0x800AEC10: dEnTorideKokoopa_c::finalizeState_DemoEscape_St */
static void kk_finalizeState_DemoEscape_St(GM_CTX) { }

/* 0x800AEC20: dEnTorideKokoopa_c::executeState_DemoEscape_St */
static void kk_executeState_DemoEscape_St(GM_CTX) { }

/* 0x800AEC30: dEnTorideKokoopa_c::setBattleReady: the attack first */
static void kk_setBattleReady(GM_CTX) {
    I2_FN(0x800AEC30u);
    NV_R(31, R(3));
    VCALL(0x800AEC54u, R(3), KK_VTABLE, VT_KK_SET_SHOTS);
    KK_CHANGE_STATE(R(31), KK_STATE_ATTACK_BEGIN, 0x800AEC70u);
}

/* 0x800AEC90: dEnTorideKokoopa_c::tenmetsuFin: the damage colours at their first frame */
static void kk_tenmetsuFin(GM_CTX) {
    R(4) = gm_u32(R(3) + KK_CLR_OBJS);
    R(0) = gm_u32(R(4) + CE_BOUND);
    if (CMPS(R(0), 0) != 0) {
        LFS(1, F_0);
        R(4) = 0; R(3) = R(3) + KK_CLR; hle_setFrameForEntry__Q23m3d8anmClrFfi(ctx, base);
    }
}

/* 0x800AECC0: dEnTorideKokoopa_c::tenmetsuProc: the damage colours run */
static void kk_tenmetsuProc(GM_CTX) {
    R(4) = 0; R(3) = R(3) + KK_CLR; hle_fn_80166280(ctx, base);
}

/* 0x800AECD0: (by use) 0 */
static void kk_bodyInFrame(GM_CTX) {
    LFS(1, F_0);
}

/* 0x800AECE0: (by use) 0 */
static void kk_shellInFrame(GM_CTX) {
    LFS(1, F_0);
}

/* 0x800AECF0: dEnTorideKokoopa_c::isStarInvalid: in its shell */
static void kk_isStarInvalid(GM_CTX) {
    R(0) = gm_u32(R(3) + KK_SHOW);
    R(3) = R(0) & SHOW_SHELL;
}

/* 0x800AED00: dEnTorideKokoopa_c::isFireInvalid: in its shell */
static void kk_isFireInvalid(GM_CTX) {
    R(0) = gm_u32(R(3) + KK_SHOW);
    R(3) = R(0) & SHOW_SHELL;
}

/* 0x800AED10: dEnTorideKokoopa_c::isFumiInvalid: in its shell */
static void kk_isFumiInvalid(GM_CTX) {
    R(0) = gm_u32(R(3) + KK_SHOW);
    R(3) = R(0) & SHOW_SHELL;
}

/* 0x800AED20: dEnTorideKokoopa_c::getLookatPos: the head */
static void kk_getLookatPos(GM_CTX) {
    LFS(1, R(4) + KK_HEAD_Y);
    LFS(0, R(4) + KK_HEAD);
    STFS(R(3), 0);
    STFS(R(3) + 4, 1);
}

/* a StateID with a base (sFStateVirtualID_c): its methods' table through the stack, the base's StateID,
   dStateBase_c's constructor, the methods, the vtable, the destructor's registration. rn, rb, rw: the
   registers for the name, the base's StateID and the first method's first word */
typedef struct { uint32_t ra[3]; ppc_func base_id; uint16_t name; uint8_t rn, rb, rw; } kk_state_t;
#define KK_STATE_TABLES     1680                /* (from the vtable: the tables, then the names) */
static void kk_state_id(GM_CTX, gptr sp, const kk_state_t *t, int k) {
    static const uint8_t in[9] = { 11, 10, 9, 8, 7, 6, 5, 4, 0 };
    const gptr tab = R(28) + KK_STATE_TABLES + STATE_TABLE_SIZE * k, id = R(29) + STATE_ID_SIZE * k;
    R(3) = tab + 24; NV_R(t->rn, R(28) + t->name);
    ku_copy_words(GM_PASS, sp, tab, in, 9);
    BL(t->ra[0], t->base_id);
    NV_R(t->rb, R(3));
    R(4) = R(t->rn); R(3) = id + 12; BL(t->ra[1], hle___ct__12dStateBase_cFPCc);
    R(3) = id + 12;
    NV_R(t->rw, gm_u32(sp + 24));
    ku_state_methods(GM_PASS, sp);
    if (k == 0) { NV_R(30, VT_KK_STATE); NV_R(31, HA(KK_STATE_DTOR)); }
    R(4) = KK_STATE_DTOR; R(5) = id;
    ku_set_methods(GM_PASS, R(3), R(t->rw));
    gm_set_u32(id + 12, R(30));
    gm_set_u32(R(3) + 48, R(t->rb));
    BL(t->ra[2], __register_global_object_802DC780);
}
/* 0x800AED40: dEnTorideKokoopa_c's static init: its 28 StateIDs */
static void kk_sinit(GM_CTX) {
    static const kk_state_t states[] = {          /* return addresses, the base's StateID, the name (from the vtable) */
        { { 0x800AEDC0u, 0x800AEDD0u, 0x800AEE3Cu }, hle_fn_800A8710, 2688, 25, 26, 25 },   /* Jump_St */
        { { 0x800AEE98u, 0x800AEEA8u, 0x800AEF08u }, hle_fn_800A8720, 2724, 27, 26, 25 },   /* Jump */
        { { 0x800AEF64u, 0x800AEF74u, 0x800AEFD4u }, hle_fn_800A8730, 2760, 27, 26, 25 },   /* BigJump_St */
        { { 0x800AF030u, 0x800AF040u, 0x800AF0A0u }, hle_fn_800A8740, 2800, 27, 26, 25 },   /* BigJump */
        { { 0x800AF0FCu, 0x800AF10Cu, 0x800AF16Cu }, hle_fn_800A8750, 2836, 27, 26, 25 },   /* LandOn */
        { { 0x800AF1C8u, 0x800AF1D8u, 0x800AF238u }, hle_fn_800A8760, 2872, 27, 26, 25 },   /* AttackReady */
        { { 0x800AF294u, 0x800AF2A4u, 0x800AF304u }, hle_fn_800A8770, 2912, 27, 26, 25 },   /* AttackBegin */
        { { 0x800AF360u, 0x800AF370u, 0x800AF3D0u }, hle_fn_800A8780, 2952, 27, 26, 25 },   /* AttackSearch */
        { { 0x800AF42Cu, 0x800AF43Cu, 0x800AF49Cu }, hle_fn_800A8790, 2996, 27, 26, 25 },   /* Attack */
        { { 0x800AF4F8u, 0x800AF508u, 0x800AF568u }, hle_fn_800A87A0, 3032, 27, 26, 25 },   /* AttackEnd */
        { { 0x800AF5C4u, 0x800AF5D4u, 0x800AF634u }, hle_fn_800A87B0, 3072, 27, 26, 25 },   /* FumiHit */
        { { 0x800AF690u, 0x800AF6A0u, 0x800AF700u }, hle_fn_800A87C0, 3108, 27, 26, 25 },   /* FireHit */
        { { 0x800AF75Cu, 0x800AF76Cu, 0x800AF7CCu }, hle_fn_800A87D0, 3144, 27, 26, 25 },   /* StarHit */
        { { 0x800AF828u, 0x800AF838u, 0x800AF898u }, hle_fn_800A87E0, 3180, 27, 26, 25 },   /* SlideHit */
        { { 0x800AF8F4u, 0x800AF904u, 0x800AF964u }, hle_fn_800A87F0, 3220, 27, 26, 25 },   /* QuakeHit */
        { { 0x800AF9C0u, 0x800AF9D0u, 0x800AFA30u }, hle_fn_800A8800, 3260, 27, 26, 25 },   /* ShellHit */
        { { 0x800AFA8Cu, 0x800AFA9Cu, 0x800AFAFCu }, hle_fn_800A8810, 3304, 27, 26, 25 },   /* ShellAtk_St */
        { { 0x800AFB58u, 0x800AFB68u, 0x800AFBC8u }, hle_fn_800A8820, 3344, 27, 26, 25 },   /* ShellAtk */
        { { 0x800AFC24u, 0x800AFC34u, 0x800AFC94u }, hle_fn_800A8830, 3384, 27, 26, 25 },   /* ShellOut */
        { { 0x800AFCF0u, 0x800AFD00u, 0x800AFD60u }, hle_fn_800A8840, 3424, 27, 26, 25 },   /* DieFumi_St */
        { { 0x800AFDBCu, 0x800AFDCCu, 0x800AFE2Cu }, hle_fn_800B04C0, 3464, 27, 26, 25 },   /* DieFire */
        { { 0x800AFE88u, 0x800AFE98u, 0x800AFEF8u }, hle_fn_800B04B0, 3500, 27, 26, 25 },   /* DieShell */
        { { 0x800AFF54u, 0x800AFF64u, 0x800AFFC4u }, hle_fn_800B04A0, 3540, 27, 26, 25 },   /* DemoWait */
        { { 0x800B0020u, 0x800B0030u, 0x800B0090u }, hle_fn_800A8850, 3580, 27, 26, 25 },   /* DemoAwake */
        { { 0x800B00ECu, 0x800B00FCu, 0x800B015Cu }, hle_fn_800A8860, 3620, 27, 26, 25 },   /* DemoAwake_Wait */
        { { 0x800B01B8u, 0x800B01C8u, 0x800B0228u }, hle_fn_800A8870, 3664, 27, 25, 26 },   /* DemoIkaku */
        { { 0x800B0284u, 0x800B0294u, 0x800B02F4u }, hle_fn_800A8880, 3704, 27, 26, 27 },   /* DemoIkaku_Wait */
        { { 0x800B0350u, 0x800B0360u, 0x800B03C0u }, hle_fn_800A8890, 3748, 27, 28, 27 },   /* DemoEscape_St */
    };
    SAVEGPR_FN(0x800AED40u, 1056);
    const gptr sp = gm_frame_sp;
    NV_R(28, VT_KK); NV_R(29, KK_STATES);
    for (int k = 0; k < 28; k++) kk_state_id(GM_PASS, sp + 980 - STATE_TABLE_SIZE * k, &states[k], k);
}

/* ================================================================== dIggyWanKusari_c, the chain of Iggy's chain chomp (OBJ_IGGY_WANWAN) */
/* 0x800B9050: (by use) the links, Ready */
static void ik_create(GM_CTX) {
    I2_FN(0x800B9050u);
    R(0) = R(4) + 2;
    NV_R(31, R(3));
    gm_set_u32(R(3) + IK_NUM, R(0));
    BL(0x800B9070u, hle_fn_800B90C0);
    R(3) = R(31); BL(0x800B9078u, hle_fn_800B9530);
    R(3) = R(31) + IK_STATE_MNG; R(4) = IK_STATE_READY; VCALL(0x800B9094u, R(31), IK_STATE_MNG, VT_SM_CHANGE_STATE);
    R(3) = R(31) + IK_STATE_MNG; VCALL(0x800B90A8u, R(31), IK_STATE_MNG, VT_SM_REFRESH_STATE);
}

/* 0x800B90C0: (by use) the links in a heap of their own */
static void ik_createLinks(GM_CTX) {
    I2_FN(0x800B90C0u);
    R(4) = HA(MHEAP_GAMEHEAPS);
    R(6) = 0;
    R(7) = HEAP_ALIGN;
    R(8) = 0;
    NV_R(31, R(3));
    R(5) = gm_u32(MHEAP_GAMEHEAPS); R(4) = (uint32_t)-1; BL(0x800B90F0u, hle_fn_8016A960);
    R(3) = R(31); BL(0x800B90F8u, hle_fn_800B9300);
    R(3) = R(31); BL(0x800B9100u, hle_fn_800B94C0);
    R(3) = R(31); BL(0x800B9108u, hle_fn_8016A9B0);
}

/* 0x800B9120: (by use) the state, the links */
static void ik_execute(GM_CTX) {
    I2_FN(0x800B9120u);
    NV_R(31, R(3));
    R(3) = R(3) + IK_STATE_MNG; VCALL(0x800B9148u, R(3), 0, VT_SM_EXECUTE_STATE);
    R(3) = R(31); BL(0x800B9150u, hle_fn_800B9170);
}

/* 0x800B9170: (by use) every link's matrix */
static void ik_calc(GM_CTX) {
    I2_FN(0x800B9170u);
    NV_R(30, 0);
    NV_R(29, R(3));
    NV_R(31, gm_u32(R(3) + IK_FIRST));
    for (;;) {
        R(0) = gm_u32(R(29) + IK_NUM);
        if (CMPS(R(30), R(0)) >= 0) return;
        GM_LOOP();
        R(3) = R(31); BL(0x800B91A0u, hle_fn_800BACD0);
        NV_R(31, gm_u32(R(31) + IL_NEXT));
        NV_R(30, R(30) + 1);
    }
}

/* 0x800B91D0: (by use) every link */
static void ik_draw(GM_CTX) {
    I2_FN(0x800B91D0u);
    NV_R(30, 0);
    NV_R(29, R(3));
    NV_R(31, gm_u32(R(3) + IK_FIRST));
    for (;;) {
        R(0) = gm_u32(R(29) + IK_NUM);
        if (CMPS(R(30), R(0)) >= 0) return;
        GM_LOOP();
        R(3) = R(31); BL(0x800B9200u, hle_fn_800BADC0);
        NV_R(31, gm_u32(R(31) + IL_NEXT));
        NV_R(30, R(30) + 1);
    }
}

/* 0x800B9230: (by use) the links go */
static void ik_remove(GM_CTX) {
    I2_FN(0x800B9230u);
    NV_R(28, R(3));
    BL(0x800B9254u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(28) + IK_HEAP_USED);
    if (CMPU(R(0), R(3)) == 0) return;
    NV_R(31, gm_u32(R(28) + IK_FIRST));
    NV_R(30, 0);
    for (;;) {
        R(0) = gm_u32(R(28) + IK_NUM);
        if (CMPS(R(30), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = R(31) + IL_MDL; VCALL(0x800B9280u, R(31), IL_MDL, VT_M3_REMOVE);
        R(3) = R(31) + IL_SRT; VCALL(0x800B9294u, R(31), IL_SRT, VT_BA_REMOVE);
        NV_R(29, R(31));
        NV_R(31, gm_u32(R(31) + IL_NEXT));
        if (CMPS(R(29), 0) != 0) {
            R(3) = R(29) + IL_SRT; R(4) = (uint32_t)-1; BL(0x800B92B0u, hle___dt__Q23m3d11anmTexSrt_cFv);
            R(3) = R(29) + IL_MDL; R(4) = (uint32_t)-1; BL(0x800B92BCu, hle_fn_8016A340);
            R(3) = R(29); BL(0x800B92C4u, hle___dl__FPv);
        }
        NV_R(30, R(30) + 1);
    }
}

/* 0x800B9300: (by use) the links, each after the one before */
static void ik_newLinks(GM_CTX) {
    SAVEGPR_FN(0x800B9300u, 48);
    NV_R(25, R(3));
    R(3) = IL_SIZE; BL(0x800B9328u, hle___nw__FUl);
    NV_R(27, R(3));
    if (CMPS(R(3), 0) != 0) {
        NV_R(29, 0);
        gm_set_u32(R(3) + IL_RES, R(29));
        R(3) = R(3) + IL_MDL; BL(0x800B9344u, hle_fn_8016A2F0);
        gm_set_u32(R(27) + IL_U32_16, R(29));
        R(3) = VT_BANM;
        gm_set_u32(R(27) + IL_SRT, R(3));
        R(3) = R(27) + IL_SRT_ALLOCATOR;
        gm_set_u32(R(27) + IL_SRT_HEAP, R(29));
        gm_set_u32(R(27) + IL_SRT_OBJ, R(29));
        BL(0x800B9364u, hle___ct__12mAllocator_cFv);
        LFS(0, F_0_IK);
        R(3) = VT_ANM_TEX_SRT;
        gm_set_u32(R(27) + IL_SRT, R(3));
        gm_set_u32(R(27) + IL_SRT_OBJS, R(29));
        gm_set_u8(R(27) + IL_MODE, (uint8_t)R(29));
        gm_set_u32(R(27) + IL_NO, R(29));
        gm_set_u32(R(27) + IL_GONE, R(29));
        gm_set_u32(R(27) + IL_PREV, R(29));
        gm_set_u32(R(27) + IL_NEXT, R(29));
        STFV(R(27) + IL_POS, 0, 0, 0);
        STFV(R(27) + IL_SPEED, 0, 0, 0);
        gm_set_u16(R(27) + IL_ANG_X, (uint16_t)R(29));
        gm_set_u16(R(27) + IL_ANG_Y, (uint16_t)R(29));
        gm_set_u16(R(27) + IL_ANG_Z, (uint16_t)R(29));
        STFV(R(27) + IL_END_A, 0, 0, 0);
        STFV(R(27) + IL_END_B, 0, 0, 0);
    }
    gm_set_u32(R(25) + IK_FIRST, R(27));
    NV_R(30, VT_BANM);
    LFS(31, F_0_IK);
    NV_R(31, VT_ANM_TEX_SRT);
    NV_R(26, 1);
    NV_R(29, 0);
    for (;;) {
        R(0) = gm_u32(R(25) + IK_NUM);
        if (CMPS(R(26), R(0)) >= 0) return;
        GM_LOOP();
        R(3) = IL_SIZE; BL(0x800B93F4u, hle___nw__FUl);
        NV_R(28, R(3));
        if (CMPS(R(3), 0) != 0) {
            gm_set_u32(R(3) + IL_RES, R(29));
            R(3) = R(3) + IL_MDL; BL(0x800B940Cu, hle_fn_8016A2F0);
            gm_set_u32(R(28) + IL_U32_16, R(29));
            R(3) = R(28) + IL_SRT_ALLOCATOR;
            gm_set_u32(R(28) + IL_SRT, R(30));
            gm_set_u32(R(28) + IL_SRT_HEAP, R(29));
            gm_set_u32(R(28) + IL_SRT_OBJ, R(29));
            BL(0x800B9424u, hle___ct__12mAllocator_cFv);
            gm_set_u32(R(28) + IL_SRT, R(31));
            gm_set_u32(R(28) + IL_SRT_OBJS, R(29));
            gm_set_u8(R(28) + IL_MODE, (uint8_t)R(29));
            gm_set_u32(R(28) + IL_NO, R(26));
            gm_set_u32(R(28) + IL_GONE, R(29));
            gm_set_u32(R(28) + IL_PREV, R(29));
            gm_set_u32(R(28) + IL_NEXT, R(29));
            STFV(R(28) + IL_POS, 31, 31, 31);
            STFV(R(28) + IL_SPEED, 31, 31, 31);
            gm_set_u16(R(28) + IL_ANG_X, (uint16_t)R(29));
            gm_set_u16(R(28) + IL_ANG_Y, (uint16_t)R(29));
            gm_set_u16(R(28) + IL_ANG_Z, (uint16_t)R(29));
            STFV(R(28) + IL_END_A, 31, 31, 31);
            STFV(R(28) + IL_END_B, 31, 31, 31);
        }
        gm_set_u32(R(27) + IL_NEXT, R(28));
        NV_R(26, R(26) + 1);
        gm_set_u32(R(28) + IL_PREV, R(27));
        NV_R(27, R(28));
    }
}

/* 0x800B94C0: (by use) every link's model */
static void ik_createMdl(GM_CTX) {
    I2_FN(0x800B94C0u);
    NV_R(30, 0);
    NV_R(29, R(3));
    NV_R(31, gm_u32(R(3) + IK_FIRST));
    for (;;) {
        R(0) = gm_u32(R(29) + IK_NUM);
        if (CMPS(R(30), R(0)) >= 0) return;
        GM_LOOP();
        R(3) = R(31); R(4) = R(29); BL(0x800B94F4u, hle_fn_800BABB0);
        NV_R(31, gm_u32(R(31) + IL_NEXT));
        NV_R(30, R(30) + 1);
    }
}

/* 0x800B9530: (by use) the owner's angle to every link */
static void ik_setAngle(GM_CTX) {
    R(5) = gm_u32(R(3) + IK_FIRST);
    R(6) = 0;
    for (;;) {
        R(0) = gm_u32(R(3) + IK_NUM);
        if (CMPS(R(6), R(0)) >= 0) return;
        GM_LOOP();
        R(4) = gm_u32(R(3) + IK_OWNER);
        R(6) = R(6) + 1;
        R(0) = (uint32_t)(int32_t)gm_s16(R(4) + IO_ANG_Y);
        gm_set_u16(R(5) + IL_ANG_Y, (uint16_t)R(0));
        R(5) = gm_u32(R(5) + IL_NEXT);
    }
}

/* 0x800B9570: (by use) the whole length: 6 a link, less two */
static void ik_length(GM_CTX) {
    GM_FN(0x800B9570u); GM_NV_KEEP;
    const gptr sp = gm_frame_sp;
    R(0) = BIAS_HI;
    FU(2) = ld64(base, D_INT_BIAS_IK);
    R(3) = gm_u32(R(3) + IK_NUM);
    gm_set_u32(sp + 8, R(0));
    R(0) = R(3) - 2;
    LFS(0, F_6);
    R(0) = R(0) ^ SIGN_BIT;
    gm_set_u32(sp + 12, R(0));
    FU(1) = ld64(base, sp + 8);
    FS(1, F(1) - F(2));
    FS(1, F(1) * F(0));
}

/* 0x800B95B0: (by use) a number to every link (by use) */
static void ik_setMode(GM_CTX) {
    R(5) = gm_u32(R(3) + IK_FIRST);
    R(6) = 0;
    for (;;) {
        R(0) = gm_u32(R(3) + IK_NUM);
        if (CMPS(R(6), R(0)) >= 0) return;
        GM_LOOP();
        gm_set_u8(R(5) + IL_MODE, (uint8_t)R(4));
        R(6) = R(6) + 1;
        R(5) = gm_u32(R(5) + IL_NEXT);
    }
}

/* 0x800B95E0: (by use) how tight it is: the distance over the length, 1 at most */
static void ik_pullRate(GM_CTX) {
    I2_FN(0x800B95E0u);
    const gptr sp = gm_frame_sp;
    LFS(1, F_0_IK);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + IK_OWNER);
    R(3) = sp + 8;
    LFS(4, R(4) + IO_PULL_Y);
    LFS(7, R(4) + IO_STAKE_Y);
    LFS(3, R(4) + IO_PULL);
    LFS(6, R(4) + IO_STAKE);
    FS(0, F(7) - F(4));
    LFS(5, R(4) + IO_PULL_Z);
    LFS(8, R(4) + IO_STAKE_Z);
    FS(2, F(6) - F(3));
    STFV(sp + 32, 3, 4, 5);
    STFV(sp + 20, 6, 7, 8);
    STFV(sp + 8, 2, 0, 1);
    BL(0x800B9650u, PSVECMag_801C14C0);
    FMR(31, 1);
    R(3) = R(31); BL(0x800B965Cu, hle_fn_800B9570);
    FS(1, F(31) / F(1));
    LFS(2, F_0_5_IK);
    LFS(0, F_1_IK);
    FS(1, F(1) + F(2));
    if (FGT(F(1), F(0))) {
        FMR(1, 0);
    }
}

/* 0x800B96A0: (by use) loose, from the stake: down in a curve to the ground, then to and fro on it. On the stack: + 96
   the stake, + 84 the other end, + 72 the next step, + 60 and + 48 the ends of the link */
static void ik_slack(GM_CTX) {
    SAVEGPR_FN(0x800B96A0u, 336);
    const gptr sp = gm_frame_sp;
    R(4) = gm_u32(R(3) + IK_OWNER);
    NV_R(25, R(3));
    LFS(27, F_1436);
    LFS(0, R(4) + IO_STAKE);
    LFS(3, R(4) + IO_PULL);
    LFS(2, R(4) + IO_STAKE_Z);
    FCMP(F(0), F(3));
    LFS(1, R(4) + IO_STAKE_Y);
    LFS(5, R(4) + IO_PULL_Z);
    LFS(4, R(4) + IO_PULL_Y);
    STFV(sp + 96, 0, 1, 2);
    STFV(sp + 84, 3, 4, 5);
    CR_SETBIT(ctx, 2, CR_BIT(ctx, 1) | CR_BIT(ctx, 2));
    R(0) = ctx->cr;
    NV_R(31, CHAIN_ANGLE);
    R(0) = (R(0) >> 29) & 0x1u;
    gm_set_u16(sp + 10, (uint16_t)R(31));
    R(0) = cntlzw(R(0));
    R(3) = sp + 10;
    NV_R(30, R(0) >> 5);
    psq_l(ctx, base, 1, R(3), 1, 3);
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x800B975Cu, hle_SinFIdx__Q24nw4r4mathFf);
    gm_set_u16(sp + 8, (uint16_t)R(31));
    R(3) = sp + 8;
    FMR(28, 1);
    psq_l(ctx, base, 1, R(3), 1, 3);
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x800B9778u, hle_CosFIdx__Q24nw4r4mathFf);
    R(0) = R(30) << 1;
    R(3) = IK_STAKE_ANGLES;
    NV_R(31, (uint32_t)(int32_t)gm_s16(R(3) + R(0)));
    FMR(26, 1);
    gm_set_u16(sp + 20, (uint16_t)R(31));
    R(3) = sp + 256; R(4) = sp + 20; BL(0x800B9798u, hle_rotationY__4mMtxFPs);
    LFS(0, F_6);
    R(3) = sp + 208;
    LFS(1, F_0_IK);
    FNEG(0, 0);
    FS(2, F(0) * F(28));
    FS(3, F(0) * F(26));
    BL(0x800B97B4u, PSMTXTrans_801C0BD0);
    R(3) = sp + 256; R(4) = sp + 208; R(5) = R(3); BL(0x800B97C4u, hle_PSMTXConcat);
    R(3) = sp + 256; R(4) = sp + 72; BL(0x800B97D0u, hle_fn_8016F130);
    LFS(0, sp + 104);
    NV_R(29, 0);
    LFS(1, sp + 100);
    NV_R(28, 0);
    LFS(2, sp + 96);
    NV_R(26, 0);
    STFS(sp + 60, 2);
    NV_R(27, gm_u32(R(25) + IK_FIRST));
    STFS(sp + 64, 1);
    LFS(28, F_0_5_IK2);
    STFS(sp + 68, 0);
    LFS(29, F_6);
    LFS(30, F_1_IK);
    LFS(31, F_0_IK);
    for (;;) {
        R(0) = gm_u32(R(25) + IK_NUM);
        if (CMPS(R(26), R(0)) >= 0) return;
        GM_LOOP();
        if (CMPS(R(28), 0) == 0) {
            if (CMPS(R(29), 0) != 0 || (LFS(2, sp + 64), LFS(1, sp + 76), LFS(0, sp + 88), FS(1, F(2) + F(1)), !FLT(F(1), F(0)))) {
                LFS(1, sp + 68);
                LFS(0, sp + 80);
                LFS(2, sp + 64);
                FS(3, F(1) + F(0));
                LFS(0, sp + 76);
                LFS(1, sp + 60);
                FS(2, F(2) + F(0));
                LFS(0, sp + 72);
                STFS(sp + 32, 3);
                FS(0, F(1) + F(0));
                STFS(sp + 28, 2);
                STFS(sp + 24, 0);
                STFV(sp + 48, 0, 2, 3);
            } else {
                FS(0, F(2) - F(0));
                FS(25, F(0) / F(29));
                FS(0, F(25) * F(25));
                FS(1, F(30) - F(0));
                if (FLE(F(1), F(31))) {
                    FMR(26, 31);
                } else {
                    BL(0x800B98A8u, hle_FrSqrt__Q24nw4r4mathFf);
                    FS(0, F(25) * F(25));
                    FS(0, F(30) - F(0));
                    FS(26, F(0) * F(1));
                }
                gm_set_u16(sp + 16, (uint16_t)R(31));
                R(3) = sp + 256; R(4) = sp + 16; BL(0x800B98C4u, hle_rotationY__4mMtxFPs);
                FNEG(0, 29);
                LFS(1, F_0_IK);
                R(3) = sp + 160;
                FS(2, F(0) * F(25));
                FS(3, F(0) * F(26));
                BL(0x800B98DCu, PSMTXTrans_801C0BD0);
                R(3) = sp + 256; R(4) = sp + 160; R(5) = R(3); BL(0x800B98ECu, hle_PSMTXConcat);
                R(3) = sp + 256; R(4) = sp + 72; BL(0x800B98F8u, hle_fn_8016F130);
                LFS(1, sp + 68);
                R(3) = sp + 256;
                LFS(0, sp + 80);
                R(4) = sp + 12;
                LFS(2, sp + 64);
                FS(3, F(1) + F(0));
                LFS(0, sp + 76);
                LFS(1, sp + 60);
                FS(2, F(2) + F(0));
                LFS(0, sp + 72);
                STFS(sp + 44, 3);
                FS(0, F(1) + F(0));
                STFS(sp + 40, 2);
                STFS(sp + 36, 0);
                STFV(sp + 48, 0, 2, 3);
                gm_set_u16(sp + 12, (uint16_t)R(31));
                BL(0x800B9944u, hle_rotationY__4mMtxFPs);
                LFS(1, F_0_IK);
                FNEG(3, 29);
                R(3) = sp + 112;
                FMR(2, 1);
                BL(0x800B9958u, PSMTXTrans_801C0BD0);
                R(3) = sp + 256; R(4) = sp + 112; R(5) = R(3); BL(0x800B9968u, hle_PSMTXConcat);
                R(3) = sp + 256; R(4) = sp + 72; BL(0x800B9974u, hle_fn_8016F130);
                NV_R(29, 1);
            }
            LFS(1, sp + 60);
            LFS(2, sp + 84);
            LFS(0, sp + 48);
            FS(1, F(1) - F(2));
            FS(0, F(0) - F(2));
            FS(0, F(1) * F(0));
            if (FLT(F(0), F(31))) {
                NV_R(28, 1);
            }
        } else {
            if (CMPS(R(30), 0) != 0) {
                FS(2, F(28) * F(29));
                LFS(0, sp + 84);
                FS(1, F(0) - F(2));
                FS(0, F(0) + F(2));
                STFS(sp + 60, 1);
                STFS(sp + 48, 0);
            } else {
                FS(2, F(28) * F(29));
                LFS(0, sp + 84);
                FS(1, F(0) + F(2));
                FS(0, F(0) - F(2));
                STFS(sp + 60, 1);
                STFS(sp + 48, 0);
            }
            LFS(0, sp + 88);
            STFS(sp + 64, 0);
            STFS(sp + 52, 0);
        }
        LFS(0, sp + 60);
        R(3) = R(27);
        STFS(R(27) + IL_END_A, 0);
        LFS(0, sp + 64);
        STFS(R(27) + IL_END_A_Y, 0);
        LFS(1, sp + 48);
        STFS(R(27) + IL_END_A_Z, 27);
        LFS(0, sp + 52);
        STFV(R(27) + IL_END_B, 1, 0, 27);
        R(4) = gm_u32(R(25) + IK_OWNER);
        STFS(sp + 56, 27);
        BL(0x800B9A14u, hle_fn_800BAE60);
        F(0) = frsp(F(27));
        LFS(2, sp + 48);
        LFS(1, sp + 52);
        NV_R(26, R(26) + 1);
        STFS(sp + 60, 2);
        NV_R(27, gm_u32(R(27) + IL_NEXT));
        STFS(sp + 64, 1);
        STFS(sp + 68, 0);
    }
}

/* 0x800B9A90: (by use) the links from the stake, each with half of its last movement and some gravity, not under the
   ground; the tighter, the more of the last ones go to the chain chomp. On the stack: + 152 the point reached, + 92
   where the link would end, + 80 the way there, + 164 the other end */
static void ik_follow(GM_CTX) {
    I2_FN(0x800B9A90u);
    const gptr sp = gm_frame_sp;
    LFS(0, F_2_IK);
    LFS(27, F_1436);
    NV_R(28, R(3));
    R(4) = gm_u32(R(3) + IK_OWNER);
    LFS(3, R(4) + IO_GROUND_Y);
    LFS(2, R(4) + IO_STAKE_Z);
    FS(28, F(0) + F(3));
    LFS(1, R(4) + IO_STAKE_Y);
    LFS(0, R(4) + IO_STAKE);
    LFV(R(4) + IO_PULL, 3, 4, 5);
    STFV(sp + 188, 0, 1, 2);
    STFV(sp + 176, 3, 4, 5);
    BL(0x800B9B38u, hle_fn_800B95E0);
    R(4) = gm_u32(R(28) + IK_NUM);
    R(0) = BIAS_HI;
    LFS(4, sp + 180);
    NV_R(29, 0);
    R(3) = R(4) ^ SIGN_BIT;
    gm_set_u32(sp + 204, R(3));
    LFS(3, sp + 176);
    gm_set_u32(sp + 200, R(0));
    FU(2) = ld64(base, D_INT_BIAS_IK);
    FU(0) = ld64(base, sp + 200);
    LFS(5, sp + 196);
    FS(0, F(0) - F(2));
    LFS(6, sp + 192);
    LFS(7, sp + 188);
    gm_set_u32(sp + 216, R(0));
    FS(0, F(0) * F(1));
    LFS(29, F_1_IK);
    STFS(sp + 164, 3);
    LFS(26, F_0_IK);
    FCTIWZ(0, 0);
    STFS(sp + 168, 4);
    NV_R(30, gm_u32(R(28) + IK_FIRST));
    st64(base, sp + 208, FU(0));
    NV_R(31, gm_u32(sp + 212));
    STFS(sp + 172, 27);
    R(0) = R(31) ^ SIGN_BIT;
    gm_set_u32(sp + 220, R(0));
    FU(0) = ld64(base, sp + 216);
    STFS(sp + 152, 7);
    FS(0, F(0) - F(2));
    STFS(sp + 156, 6);
    FS(25, F(29) / F(0));
    STFS(sp + 160, 5);
    if (CMPS(R(4), 0) <= 0) return;
    LFS(30, F_M0_5);
    LFS(31, F_3_25);
    LFS(24, F_6);
    for (;;) {
        R(0) = gm_u32(R(28) + IK_NUM);
        if (CMPS(R(29), R(0)) >= 0) break;
        GM_LOOP();
        LFS(4, R(30) + IL_END_A_Y);
        LFS(0, sp + 156);
        LFS(5, R(30) + IL_END_A_Z);
        FS(10, F(0) - F(4));
        LFS(3, R(30) + IL_END_A);
        LFS(7, R(30) + IL_END_B_Y);
        LFS(2, sp + 160);
        LFS(1, sp + 152);
        FS(0, F(30) * F(10));
        FS(9, F(2) - F(5));
        LFS(8, R(30) + IL_END_B_Z);
        FS(11, F(1) - F(3));
        LFS(6, R(30) + IL_END_B);
        FS(1, F(7) + F(0));
        FS(0, F(30) * F(9));
        FS(2, F(30) * F(11));
        STFS(sp + 68, 3);
        FS(1, F(1) - F(31));
        FS(0, F(8) + F(0));
        STFS(sp + 72, 4);
        FS(2, F(6) + F(2));
        STFS(sp + 76, 5);
        STFV(sp + 128, 3, 4, 5);
        STFV(sp + 56, 6, 7, 8);
        STFV(sp + 116, 6, 7, 8);
        STFV(sp + 44, 11, 10, 9);
        STFV(sp + 104, 11, 10, 9);
        STFV(sp + 92, 2, 1, 0);
        if (FLT(F(1), F(28))) {
            STFS(sp + 96, 28);
        }
        LFS(0, sp + 100);
        if (FLT(F(0), F(27))) {
            STFS(sp + 100, 27);
        }
        R(0) = R(0) - R(31);
        if (CMPS(R(29), R(0)) >= 0) {
            FS(26, F(26) + F(25));
            LFV(sp + 164, 0, 3, 1);
            FS(5, F(29) - F(26));
            LFS(4, sp + 92);
            LFS(2, sp + 96);
            FS(6, F(26) * F(0));
            LFS(0, sp + 100);
            FS(3, F(26) * F(3));
            FS(4, F(5) * F(4));
            FS(2, F(5) * F(2));
            FS(1, F(26) * F(1));
            FS(0, F(5) * F(0));
            FS(4, F(6) + F(4));
            FS(2, F(3) + F(2));
            FS(0, F(1) + F(0));
            STFV(sp + 92, 4, 2, 0);
        }
        LFS(1, sp + 100);
        R(3) = sp + 80;
        LFS(0, sp + 160);
        LFS(2, sp + 96);
        FS(3, F(1) - F(0));
        LFS(0, sp + 156);
        LFS(1, sp + 92);
        FS(2, F(2) - F(0));
        LFS(0, sp + 152);
        STFS(sp + 40, 3);
        FS(0, F(1) - F(0));
        STFS(sp + 36, 2);
        STFS(sp + 32, 0);
        STFV(sp + 80, 0, 2, 3);
        BL(0x800B9D30u, PSVECMag_801C14C0);
        FS(4, F(24) / F(1));
        LFS(3, sp + 88);
        LFS(2, sp + 84);
        R(3) = R(30);
        LFS(1, sp + 80);
        LFS(0, sp + 152);
        FS(6, F(1) * F(4));
        STFS(R(30) + IL_END_A, 0);
        FS(5, F(2) * F(4));
        LFS(1, sp + 156);
        FS(3, F(3) * F(4));
        STFS(R(30) + IL_END_A_Y, 1);
        FS(4, F(0) + F(6));
        LFS(2, sp + 160);
        FS(1, F(1) + F(5));
        STFS(R(30) + IL_END_A_Z, 2);
        FS(0, F(2) + F(3));
        STFV(R(30) + IL_END_B, 4, 1, 0);
        STFS(sp + 20, 6);
        R(4) = gm_u32(R(28) + IK_OWNER);
        STFS(sp + 24, 5);
        STFS(sp + 28, 3);
        STFV(sp + 8, 4, 1, 0);
        STFV(sp + 140, 4, 1, 0);
        BL(0x800B9DACu, hle_fn_800BAE60);
        LFS(2, sp + 140);
        NV_R(29, R(29) + 1);
        LFS(1, sp + 144);
        LFS(0, sp + 148);
        STFS(sp + 152, 2);
        NV_R(30, gm_u32(R(30) + IL_NEXT));
        STFS(sp + 156, 1);
        STFS(sp + 160, 0);
    }
}

/* 0x800B9E40: (by use) the links in a line. On the stack: + 44 the point reached, + 56 a step */
static void ik_straight(GM_CTX) {
    I2_FN(0x800B9E40u);
    const gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(4) = gm_u32(R(3) + IK_OWNER);
    R(3) = sp + 56;
    LFS(2, R(4) + IO_WAN_Z);
    LFS(4, R(4) + IO_STAKE_Y);
    LFS(6, R(4) + IO_PULL_Y);
    FS(7, F(2) - F(2));
    LFS(3, R(4) + IO_STAKE);
    LFS(5, R(4) + IO_PULL);
    FS(8, F(6) - F(4));
    LFS(1, R(4) + IO_WAN_Y);
    LFS(0, R(4) + IO_WAN);
    FS(9, F(5) - F(3));
    STFV(sp + 20, 0, 1, 2);
    STFS(sp + 80, 3);
    STFS(sp + 84, 4);
    STFS(sp + 68, 5);
    STFS(sp + 72, 6);
    STFS(sp + 88, 2);
    STFS(sp + 76, 2);
    STFV(sp + 56, 9, 8, 7);
    BL(0x800B9EC0u, hle_fn_80170980);
    LFS(3, F_6);
    NV_R(30, 0);
    LFV(sp + 56, 2, 1, 0);
    FS(2, F(2) * F(3));
    FS(1, F(1) * F(3));
    LFS(4, sp + 88);
    FS(0, F(0) * F(3));
    STFS(sp + 56, 2);
    LFS(2, sp + 84);
    STFS(sp + 60, 1);
    LFS(1, sp + 80);
    STFS(sp + 64, 0);
    R(0) = gm_u32(R(29) + IK_NUM);
    STFS(sp + 44, 1);
    NV_R(31, gm_u32(R(29) + IK_FIRST));
    STFS(sp + 48, 2);
    STFS(sp + 52, 4);
    if (CMPS(R(0), 0) <= 0) return;
    for (;;) {
        R(0) = gm_u32(R(29) + IK_NUM);
        if (CMPS(R(30), R(0)) >= 0) break;
        GM_LOOP();
        LFS(4, sp + 64);
        R(3) = R(31);
        LFS(2, sp + 60);
        LFS(0, sp + 56);
        LFS(1, sp + 44);
        LFS(3, sp + 48);
        FS(5, F(1) + F(0));
        STFS(R(31) + IL_END_A, 1);
        LFS(0, sp + 52);
        FS(2, F(3) + F(2));
        STFS(R(31) + IL_END_A_Y, 3);
        FS(1, F(0) + F(4));
        STFS(R(31) + IL_END_A_Z, 0);
        STFV(R(31) + IL_END_B, 5, 2, 1);
        STFS(sp + 8, 5);
        R(4) = gm_u32(R(29) + IK_OWNER);
        STFS(sp + 12, 2);
        STFS(sp + 16, 1);
        STFV(sp + 32, 5, 2, 1);
        BL(0x800B9F78u, hle_fn_800BAE60);
        LFS(2, sp + 32);
        NV_R(30, R(30) + 1);
        LFS(1, sp + 36);
        LFS(0, sp + 40);
        STFS(sp + 44, 2);
        NV_R(31, gm_u32(R(31) + IL_NEXT));
        STFS(sp + 48, 1);
        STFS(sp + 52, 0);
    }
}

/* 0x800B9FC0: (by use) free from the stake: each link keeps three quarters of its way. On the stack: + 188 the point
   reached, + 116 the way of the link */
static void ik_trail(GM_CTX) {
    I2_FN(0x800B9FC0u);
    const gptr sp = gm_frame_sp;
    NV_R(30, 0);
    NV_R(29, R(3));
    R(4) = gm_u32(R(3) + IK_OWNER);
    R(0) = gm_u32(R(3) + IK_NUM);
    LFV(R(4) + IO_STAKE, 0, 1, 2);
    LFV(R(4) + IO_PULL, 3, 4, 5);
    LFV(R(4) + IO_WAN, 6, 7, 8);
    STFS(sp + 212, 0);
    NV_R(31, gm_u32(R(3) + IK_FIRST));
    STFS(sp + 216, 1);
    STFS(sp + 220, 2);
    STFS(sp + 200, 3);
    STFS(sp + 12, 4);
    STFS(sp + 28, 5);
    STFV(sp + 104, 6, 7, 8);
    STFV(sp + 188, 0, 1, 2);
    if (CMPS(R(0), 0) <= 0) return;
    LFS(30, F_M0_75);
    LFS(31, F_6);
    for (;;) {
        R(0) = gm_u32(R(29) + IK_NUM);
        if (CMPS(R(30), R(0)) >= 0) break;
        GM_LOOP();
        LFS(8, R(31) + IL_END_A_Z);
        R(3) = sp + 116;
        LFS(7, R(31) + IL_END_A_Y);
        LFS(6, R(31) + IL_END_A);
        LFS(5, sp + 196);
        LFS(4, sp + 192);
        FS(12, F(5) - F(8));
        LFS(3, sp + 188);
        FS(13, F(4) - F(7));
        LFS(11, R(31) + IL_END_B_Z);
        FS(29, F(3) - F(6));
        LFS(10, R(31) + IL_END_B_Y);
        LFS(9, R(31) + IL_END_B);
        FS(1, F(30) * F(13));
        FS(2, F(30) * F(29));
        STFS(sp + 92, 6);
        FS(0, F(30) * F(12));
        FS(1, F(10) + F(1));
        STFS(sp + 96, 7);
        FS(2, F(9) + F(2));
        FS(0, F(11) + F(0));
        STFS(sp + 100, 8);
        FS(4, F(1) - F(4));
        FS(28, F(2) - F(3));
        STFS(sp + 164, 6);
        FS(3, F(0) - F(5));
        STFS(sp + 168, 7);
        STFS(sp + 172, 8);
        STFV(sp + 80, 9, 10, 11);
        STFV(sp + 152, 9, 10, 11);
        STFV(sp + 68, 29, 13, 12);
        STFV(sp + 140, 29, 13, 12);
        STFV(sp + 128, 2, 1, 0);
        STFV(sp + 56, 28, 4, 3);
        STFV(sp + 116, 28, 4, 3);
        BL(0x800BA13Cu, PSVECMag_801C14C0);
        FS(4, F(31) / F(1));
        LFS(3, sp + 124);
        LFS(2, sp + 120);
        R(3) = R(31);
        LFS(1, sp + 116);
        LFS(0, sp + 188);
        FS(6, F(1) * F(4));
        STFS(R(31) + IL_END_A, 0);
        FS(5, F(2) * F(4));
        LFS(1, sp + 192);
        FS(3, F(3) * F(4));
        STFS(R(31) + IL_END_A_Y, 1);
        FS(4, F(0) + F(6));
        LFS(2, sp + 196);
        FS(1, F(1) + F(5));
        STFS(R(31) + IL_END_A_Z, 2);
        FS(0, F(2) + F(3));
        STFV(R(31) + IL_END_B, 4, 1, 0);
        STFS(sp + 44, 6);
        R(4) = gm_u32(R(29) + IK_OWNER);
        STFS(sp + 48, 5);
        STFS(sp + 52, 3);
        STFV(sp + 32, 4, 1, 0);
        STFV(sp + 176, 4, 1, 0);
        BL(0x800BA1B8u, hle_fn_800BAE60);
        LFS(2, sp + 176);
        NV_R(30, R(30) + 1);
        LFS(1, sp + 180);
        LFS(0, sp + 184);
        STFS(sp + 188, 2);
        NV_R(31, gm_u32(R(31) + IL_NEXT));
        STFS(sp + 192, 1);
        STFS(sp + 196, 0);
    }
}

/* 0x800BA220: dIggyWanKusari_c::initializeState_Ready */
static void ik_initializeState_Ready(GM_CTX) { }

/* 0x800BA230: dIggyWanKusari_c::finalizeState_Ready */
static void ik_finalizeState_Ready(GM_CTX) { }

/* 0x800BA240: dIggyWanKusari_c::executeState_Ready */
static void ik_executeState_Ready(GM_CTX) {
    I2_FN(0x800BA240u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + IK_OWNER);
    R(3) = sp + 8;
    LFV(R(4) + IO_STAKE, 0, 1, 2);
    STFV(sp + 8, 0, 1, 2);
    BL(0x800BA278u, PSVECMag_801C14C0);
    LFS(0, F_0_IK);
    if (FGT(F(1), F(0))) {
        R(3) = R(31); BL(0x800BA28Cu, hle_fn_800B96A0);
        R(3) = R(31) + IK_STATE_MNG; R(4) = IK_STATE_NORMAL; VCALL(0x800BA2A8u, R(31), IK_STATE_MNG, VT_SM_CHANGE_STATE);
    }
}

/* 0x800BA2C0: dIggyWanKusari_c::initializeState_Normal */
static void ik_initializeState_Normal(GM_CTX) { }

/* 0x800BA2D0: dIggyWanKusari_c::finalizeState_Normal */
static void ik_finalizeState_Normal(GM_CTX) { }

/* 0x800BA2E0: dIggyWanKusari_c::executeState_Normal */
static void ik_executeState_Normal(GM_CTX) {
    I2_FN(0x800BA2E0u);
    NV_R(30, 0);
    NV_R(29, R(3));
    NV_R(31, gm_u32(R(3) + IK_FIRST));
    for (;;) {
        R(0) = gm_u32(R(29) + IK_NUM);
        if (CMPS(R(30), R(0)) >= 0) {
            R(3) = R(29); BL(0x800BA32Cu, hle_fn_800B9A90);
            return;
        }
        GM_LOOP();
        R(3) = R(31); BL(0x800BA310u, hle_fn_800BAE50);
        NV_R(31, gm_u32(R(31) + IL_NEXT));
        NV_R(30, R(30) + 1);
    }
}

/* 0x800BA350: dIggyWanKusari_c::initializeState_Tight */
static void ik_initializeState_Tight(GM_CTX) { }

/* 0x800BA360: dIggyWanKusari_c::finalizeState_Tight */
static void ik_finalizeState_Tight(GM_CTX) { }

/* 0x800BA370: dIggyWanKusari_c::executeState_Tight */
static void ik_executeState_Tight(GM_CTX) {
    hle_fn_800B9E40(ctx, base);
}

/* 0x800BA380: dIggyWanKusari_c::initializeState_Release */
static void ik_initializeState_Release(GM_CTX) { }

/* 0x800BA390: dIggyWanKusari_c::finalizeState_Release */
static void ik_finalizeState_Release(GM_CTX) { }

/* 0x800BA3A0: dIggyWanKusari_c::executeState_Release */
static void ik_executeState_Release(GM_CTX) {
    hle_fn_800B9FC0(ctx, base);
}

/* 0x800BA3B0: dIggyWanKusari_c::initializeState_Collapse */
static void ik_initializeState_Collapse(GM_CTX) {
    I2_FN(0x800BA3B0u);
    const gptr sp = gm_frame_sp;
    NV_R(28, R(3));
    R(4) = gm_u32(R(3) + IK_OWNER);
    LFS(0, R(4) + IO_STAKE);
    LFS(3, R(4) + IO_PULL);
    LFS(2, R(4) + IO_STAKE_Z);
    FCMP(F(0), F(3));
    LFS(1, R(4) + IO_STAKE_Y);
    LFS(5, R(4) + IO_PULL_Z);
    LFS(4, R(4) + IO_PULL_Y);
    STFV(sp + 20, 0, 1, 2);
    STFV(sp + 8, 3, 4, 5);
    CR_SETBIT(ctx, 2, CR_BIT(ctx, 1) | CR_BIT(ctx, 2));
    R(31) = ctx->cr;
    NV_R(30, gm_u32(R(3) + IK_FIRST));
    NV_R(31, (R(31) >> 29) & 0x1u);
    NV_R(29, 0);
    for (;;) {
        R(0) = gm_u32(R(28) + IK_NUM);
        if (CMPS(R(29), R(0)) >= 0) return;
        GM_LOOP();
        R(3) = R(30); R(4) = R(31); BL(0x800BA42Cu, hle_fn_800BB010);
        NV_R(30, gm_u32(R(30) + IL_NEXT));
        NV_R(31, R(31) ^ 0x1u);
        NV_R(29, R(29) + 1);
    }
}

/* 0x800BA470: dIggyWanKusari_c::finalizeState_Collapse */
static void ik_finalizeState_Collapse(GM_CTX) { }

/* 0x800BA480: dIggyWanKusari_c::executeState_Collapse */
static void ik_executeState_Collapse(GM_CTX) {
    I2_FN(0x800BA480u);
    NV_R(29, 0);
    NV_R(28, R(3));
    NV_R(31, gm_u32(R(3) + IK_NUM));
    NV_R(30, gm_u32(R(3) + IK_FIRST));
    for (;;) {
        R(0) = gm_u32(R(28) + IK_NUM);
        if (CMPS(R(29), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = R(30); BL(0x800BA4B8u, hle_fn_800BAF50);
        if (CMPS(R(3), 0) != 0) {
            NV_R(31, R(31) - 1);
        }
        NV_R(30, gm_u32(R(30) + IL_NEXT));
        NV_R(29, R(29) + 1);
    }
    if (CMPS(R(31), 0) <= 0) {
        R(3) = R(28) + IK_STATE_MNG; R(4) = IK_STATE_DEAD; VCALL(0x800BA4FCu, R(28), IK_STATE_MNG, VT_SM_CHANGE_STATE);
    }
}

/* 0x800BA520: dIggyWanKusari_c::initializeState_Dead */
static void ik_initializeState_Dead(GM_CTX) { }

/* 0x800BA530: dIggyWanKusari_c::finalizeState_Dead */
static void ik_finalizeState_Dead(GM_CTX) { }

/* 0x800BA540: dIggyWanKusari_c::executeState_Dead */
static void ik_executeState_Dead(GM_CTX) { }

/* the static init of a chain's class: how far a link may turn (a half turn over ... its length, by use),
   then its StateIDs (sFStateID_c: no base). ra: two return addresses each; names: from the tables */
#define KU_STATES           6
static void ku_state_ids(GM_CTX, gptr sp, const uint32_t *ra, const uint16_t *names, gptr tables, gptr ids, gptr vt, gptr dtor, gptr turn, gptr root2, gptr len, gptr half) {
    static const uint8_t in[9] = { 27, 12, 11, 10, 9, 8, 7, 6, 0 };
    LFS(1, root2); LFS(0, len); FS(1, F(1) * F(0)); LFS(0, half); FS(0, F(0) / F(1)); FCTIWZ(0, 0);
    st64(base, sp + 224, FU(0));
    NV_R(30, gm_u32(sp + 228));
    NV_R(29, tables); NV_R(28, ids);
    gm_set_u16(turn, (uint16_t)R(30));
    for (int k = 0; k < KU_STATES; k++) {
        const gptr tab = tables + STATE_TABLE_SIZE * k, id = ids + STATE_ID_SIZE * k, tmp = sp + 188 - STATE_TABLE_SIZE * k;
        const int last = k == KU_STATES - 1;
        ku_copy_words(GM_PASS, tmp, tab, in, 9);
        R(3) = id + 16; R(4) = tables + names[k]; R(5) = tab + 24; BL(ra[2 * k], hle___ct__12dStateBase_cFPCc);
        R(3) = id + 16;
        NV_R(last ? 29 : 27, gm_u32(tmp + 24));
        ku_state_methods(GM_PASS, tmp);
        if (k == 0) { NV_R(30, vt); NV_R(31, HA(dtor)); }
        R(4) = dtor; R(5) = id;
        gm_set_u32(id + 16, R(30));
        ku_set_methods(GM_PASS, R(3), R(last ? 29 : 27));
        BL(ra[2 * k + 1], __register_global_object_802DC780);
    }
}
/* 0x800BA5E0: dIggyWanKusari_c's static init: an angle, its six StateIDs */
static void ik_sinit(GM_CTX) {
    static const uint32_t ra[] = { 0x800BA688u, 0x800BA6F0u, 0x800BA750u, 0x800BA7ACu, 0x800BA80Cu, 0x800BA868u,
                                   0x800BA8C8u, 0x800BA924u, 0x800BA984u, 0x800BA9E0u, 0x800BAA40u, 0x800BAA9Cu };
    static const uint16_t names[KU_STATES] = { 216, 248, 288, 320, 356, 392 };      /* Ready, Normal, Tight, Release, Collapse, Dead */
    SAVEGPR_FN(0x800BA5E0u, 256);
    ku_state_ids(GM_PASS, gm_frame_sp, ra, names, IK_TABLES, IK_STATES, VT_IK_STATE, IK_STATE_DTOR, IK_TURN, IK_ROOT_2, F_6, IK_16384);
}

/* ================================================================== curves through keys (by use): the moving objects' int, float and vector tracks */
/* 0x800E8300: (by use) 0, 0, 0 */
static void kc_v3_zero(GM_CTX) {
    LFS(0, F_0_KC);
    FILLF(R(3), 0, 3);
}

/* 0x800E8320: (by use) nothing yet */
static void kc_key_ctor(GM_CTX) {
    LFS(0, F_0_KC);
    R(0) = 0;
    gm_set_u32(R(3), R(0));
    gm_set_u32(R(3) + 4, R(0));
    STFS(R(3) + 8, 0);
}

/* 0x800E8340: (by use) seven zeros */
static void kc_key7_ctor(GM_CTX) {
    LFS(0, F_0_KC);
    FILLF(R(3), 0, 7);
}

/* find a time (fp1) in a track: the first key's (KC_FIRST: r7 + d) or the last one's (KC_LAST: r4 + d),
   or the two keys around it (r4 + d, r7 + d), halving the number of the keys. The track is in r3 + d
   (d: 0, or 1 where r3 is the result); time: where a key has its time */
enum { KC_FIRST, KC_LAST, KC_BETWEEN };
static void kc_walk(GM_CTX, int d, int key, int count, int to) {            /* a key, so many after the first */
    R(count) = 0;
    while (CMPS(R(count), R(to)) < 0 && (R(0) = gm_u32(R(3 + d) + KL_COUNT), CMPU(R(count), R(0)) < 0)) {
        GM_LOOP();
        R(key) = gm_u32(R(key) + KN_NEXT);
        R(count) = R(count) + 1;
    }
}
static int kc_find(GM_CTX, int d, uint32_t time) {
    const int track = 3 + d, key = 4 + d, mid = 5 + d, count = 6 + d, first = 7 + d, lo = 8 + d, hi = 9 + d;
    R(mid) = gm_u32(R(track) + KL_COUNT);
    if (CMPS(R(mid), 1) == 0 || (R(first) = gm_u32(R(track) + KL_FIRST), LFS(0, R(first) + time), FLE(F(1), F(0)))) return KC_FIRST;
    R(key) = gm_u32(R(track) + KL_LAST);
    LFS(0, R(key) + time);
    if (FGE(F(1), F(0))) return KC_LAST;
    R(hi) = R(mid) - 1; R(lo) = 0;
    for (;;) {
        R(0) = R(hi) - 1;
        if (CMPS(R(lo), R(0)) == 0 || CMPS(R(lo), R(hi)) == 0) break;
        GM_LOOP();
        R(mid) = R(lo) + R(hi);
        R(key) = R(first);
        R(0) = (R(mid) >> 31) + R(mid); SRAWI(mid, 0, 1);
        kc_walk(GM_PASS, d, key, count, mid);
        LFS(0, R(key) + time);
        FLE(F(1), F(0));
        R(0) = (ctx->cr >> 29) & 0x1u;
        if (CMPS(R(0), 0) != 0) R(hi) = R(mid);
        if (CMPS(R(0), 0) == 0) R(lo) = R(mid);
    }
    R(key) = R(first);
    kc_walk(GM_PASS, d, key, mid, lo);
    kc_walk(GM_PASS, d, first, mid, hi);
    return KC_BETWEEN;
}
/* 0x800E8370: (by use) an integer track at a time: the value, curved by the keys' slopes (Hermite) */
static void kc_int(GM_CTX) {
    GM_FN(0x800E8370u); GM_NV_KEEP;
    const gptr sp = gm_frame_sp;
    R(0) = BIAS_HI;
    gm_set_u32(sp + 8, R(0)); gm_set_u32(sp + 16, R(0));
    switch (kc_find(GM_PASS, 0, KN_TIME)) {
    case KC_FIRST: R(3) = gm_u32(R(3) + KL_FIRST); R(3) = gm_u32(R(3) + KN_VALUE); return;
    case KC_LAST:  R(3) = gm_u32(R(4) + KN_VALUE); return;
    }
    LFS(2, R(4) + KN_TIME);
    LFS(0, R(7) + KN_TIME);
    R(3) = gm_u32(R(7) + KN_SLOPE);
    FS(11, F(1) - F(2));
    FS(0, F(0) - F(2));
    LFS(10, F_1);
    R(0) = gm_u32(R(4) + KN_SLOPE);
    R(3) = R(3) ^ SIGN_BIT;
    gm_set_u32(sp + 12, R(3));
    FS(12, F(10) / F(0));
    R(0) = R(0) ^ SIGN_BIT;
    gm_set_u32(sp + 20, R(0));
    R(3) = gm_u32(R(4) + KN_VALUE);
    R(0) = gm_u32(R(7) + KN_VALUE);
    LFS(6, F_2);
    FS(0, F(11) * F(11));
    LFS(2, F_3);
    FU(8) = ld64(base, sp + 8);
    R(3) = R(3) ^ SIGN_BIT;
    FU(1) = ld64(base, sp + 16);
    R(0) = R(0) ^ SIGN_BIT;
    FS(13, F(12) * F(0));
    FU(9) = ld64(base, D_INT_BIAS);
    gm_set_u32(sp + 12, R(3));
    LFS(0, F_M2);
    FS(7, F(1) - F(9));
    FS(3, F(13) * F(12));
    gm_set_u32(sp + 20, R(0));
    FS(5, F(6) * F(13));
    FU(4) = ld64(base, sp + 8);
    FS(31, F(11) * F(3));
    FU(1) = ld64(base, sp + 16);
    FS(3, F(2) * F(3));
    FS(4, F(4) - F(9));
    FS(12, F(31) * F(12));
    FS(5, F(31) - F(5));
    FS(1, F(1) - F(9));
    FS(2, F(6) * F(12));
    FS(0, F(0) * F(12));
    FS(5, F(11) + F(5));
    FS(2, F(2) - F(3));
    FS(0, F(0) + F(3));
    FS(6, F(8) - F(9));
    FS(3, F(31) - F(13));
    FS(2, F(10) + F(2));
    FS(0, F(1) * F(0));
    FS(3, F(6) * F(3));
    FS(1, F(4) * F(2));
    FS(2, F(7) * F(5));
    FS(0, F(1) + F(0));
    FS(0, F(2) + F(0));
    FS(0, F(3) + F(0));
    FCTIWZ(0, 0);
    st64(base, sp + 24, FU(0));
    R(3) = gm_u32(sp + 28);
}

/* 0x800E85A0: (by use) a float track at a time */
static void kc_float(GM_CTX) {
    GM_FN(0x800E85A0u); GM_NV_KEEP;
    switch (kc_find(GM_PASS, 0, KN_TIME)) {
    case KC_FIRST: R(3) = gm_u32(R(3) + KL_FIRST); LFS(1, R(3) + KN_VALUE); return;
    case KC_LAST:  LFS(1, R(4) + KN_VALUE); return;
    }
    LFS(2, R(4) + KN_TIME);
    LFS(0, R(7) + KN_TIME);
    FS(7, F(1) - F(2));
    LFS(6, F_1);
    FS(0, F(0) - F(2));
    LFS(4, F_2);
    LFS(1, F_3);
    FS(2, F(7) * F(7));
    FS(5, F(6) / F(0));
    LFS(0, F_M2);
    LFS(8, R(4) + KN_VALUE);
    LFS(9, R(7) + KN_VALUE);
    LFS(10, R(4) + KN_SLOPE);
    LFS(11, R(7) + KN_SLOPE);
    FS(12, F(5) * F(2));
    FS(2, F(12) * F(5));
    FS(3, F(4) * F(12));
    FS(13, F(7) * F(2));
    FS(2, F(1) * F(2));
    FS(31, F(13) * F(5));
    FS(3, F(13) - F(3));
    FS(5, F(13) - F(12));
    FS(1, F(4) * F(31));
    FS(0, F(0) * F(31));
    FS(3, F(7) + F(3));
    FS(1, F(1) - F(2));
    FS(0, F(0) + F(2));
    FS(2, F(10) * F(3));
    FS(1, F(6) + F(1));
    FS(0, F(9) * F(0));
    FS(3, F(11) * F(5));
    FS(1, F(8) * F(1));
    FS(0, F(1) + F(0));
    FS(0, F(2) + F(0));
    FS(1, F(3) + F(0));
}

/* 0x800E8770: (by use) a vector track at a time */
static void kc_vec(GM_CTX) {
    GM_FN(0x800E8770u); GM_NV_KEEP;
    const gptr sp = gm_frame_sp;
    switch (kc_find(GM_PASS, 1, KV_TIME)) {
    case KC_FIRST:
        R(4) = gm_u32(R(4) + KW_FIRST);
        LFV(R(4) + KV_VALUE, 2, 1, 0); STFV(R(3), 2, 1, 0);
        return;
    case KC_LAST:
        LFV(R(5) + KV_VALUE, 2, 1, 0); STFV(R(3), 2, 1, 0);
        return;
    }
    LFS(2, R(5) + KV_TIME);
    LFS(0, R(8) + KV_TIME);
    LFS(6, R(5) + KV_VALUE_Z);
    FS(27, F(1) - F(2));
    FS(0, F(0) - F(2));
    LFS(5, F_1);
    LFS(7, R(5) + KV_VALUE_Y);
    LFS(8, R(5) + KV_VALUE);
    FS(26, F(5) / F(0));
    LFV(R(8) + KV_VALUE, 11, 10, 9);
    LFS(12, R(5) + KV_SLOPE_Z);
    LFS(13, R(5) + KV_SLOPE_Y);
    FS(0, F(27) * F(27));
    LFS(31, R(5) + KV_SLOPE);
    LFS(30, R(8) + KV_SLOPE_Z);
    LFS(29, R(8) + KV_SLOPE_Y);
    FS(25, F(26) * F(0));
    LFS(3, F_2);
    LFS(28, R(8) + KV_SLOPE);
    LFS(0, F_3);
    FS(4, F(25) * F(26));
    LFS(2, F_M2);
    FS(1, F(3) * F(25));
    STFS(sp + 108, 10);
    FS(24, F(27) * F(4));
    STFS(sp + 112, 9);
    FS(4, F(0) * F(4));
    STFS(sp + 116, 8);
    FS(26, F(24) * F(26));
    FS(1, F(24) - F(1));
    STFS(sp + 120, 7);
    FS(0, F(24) - F(25));
    FS(3, F(3) * F(26));
    STFS(sp + 124, 6);
    FS(2, F(2) * F(26));
    FS(1, F(27) + F(1));
    STFS(sp + 104, 11);
    FS(3, F(3) - F(4));
    FS(2, F(2) + F(4));
    STFS(sp + 96, 13);
    FS(27, F(12) * F(1));
    FS(3, F(5) + F(3));
    STFS(sp + 100, 12);
    FS(9, F(9) * F(2));
    FS(10, F(10) * F(2));
    STFS(sp + 80, 28);
    FS(4, F(6) * F(3));
    FS(5, F(7) * F(3));
    STFS(sp + 60, 10);
    FS(2, F(11) * F(2));
    FS(11, F(13) * F(1));
    STFS(sp + 72, 5);
    FS(3, F(8) * F(3));
    FS(7, F(5) + F(10));
    STFS(sp + 76, 4);
    FS(6, F(4) + F(9));
    FS(8, F(3) + F(2));
    STFS(sp + 68, 3);
    FS(1, F(31) * F(1));
    FS(3, F(6) + F(27));
    STFS(sp + 56, 2);
    FS(12, F(30) * F(0));
    FS(13, F(29) * F(0));
    STFS(sp + 92, 31);
    FS(5, F(7) + F(11));
    FS(4, F(8) + F(1));
    STFS(sp + 84, 29);
    FS(0, F(28) * F(0));
    FS(2, F(3) + F(12));
    STFS(sp + 88, 30);
    FS(10, F(5) + F(13));
    FS(28, F(4) + F(0));
    STFS(sp + 64, 9);
    STFV(sp + 44, 8, 7, 6);
    STFV(sp + 32, 1, 11, 27);
    STFV(sp + 20, 4, 5, 3);
    STFV(sp + 8, 0, 13, 12);
    STFV(R(3), 28, 10, 2);
}

/* ================================================================== dWanKusari_c, the chain chomp's chain (EN_WANWAN) */
/* 0x800E8B30: (by use) the links, Ready */
static void wk_create(GM_CTX) {
    I2_FN(0x800E8B30u);
    NV_R(31, R(3));
    gm_set_u32(R(3) + WK_NUM_B, R(5));
    gm_set_u32(R(3) + WK_NUM_A, R(4));
    BL(0x800E8B50u, hle_fn_800E8BA0);
    R(3) = R(31); BL(0x800E8B58u, hle_fn_800E8F10);
    R(3) = R(31) + WK_STATE_MNG; R(4) = WK_STATE_READY; VCALL(0x800E8B74u, R(31), WK_STATE_MNG, VT_SM_CHANGE_STATE);
    R(3) = R(31) + WK_STATE_MNG; VCALL(0x800E8B88u, R(31), WK_STATE_MNG, VT_SM_REFRESH_STATE);
}

/* 0x800E8BA0: (by use) the links in a heap of their own */
static void wk_createLinks(GM_CTX) {
    I2_FN(0x800E8BA0u);
    R(4) = HA(MHEAP_GAMEHEAPS);
    R(6) = 0;
    R(7) = HEAP_ALIGN;
    R(8) = 0;
    NV_R(31, R(3));
    R(5) = gm_u32(MHEAP_GAMEHEAPS); R(4) = (uint32_t)-1; BL(0x800E8BD0u, hle_fn_8016A960);
    R(3) = R(31); BL(0x800E8BD8u, hle_fn_800E8DC0);
    R(3) = R(31); BL(0x800E8BE0u, hle_fn_800E8E90);
    R(3) = R(31); BL(0x800E8BE8u, hle_fn_8016A9B0);
}

/* 0x800E8C00: (by use) the state, the links */
static void wk_execute(GM_CTX) {
    I2_FN(0x800E8C00u);
    NV_R(31, R(3));
    R(3) = R(3) + WK_STATE_MNG; VCALL(0x800E8C28u, R(3), 0, VT_SM_EXECUTE_STATE);
    R(3) = R(31); BL(0x800E8C30u, hle_fn_800E8CC0);
}

/* 0x800E8C50: (by use) every link */
static void wk_draw(GM_CTX) {
    I2_FN(0x800E8C50u);
    NV_R(29, 0);
    R(4) = gm_u32(R(3) + WK_NUM_A);
    R(0) = gm_u32(R(3) + WK_NUM_B);
    NV_R(30, gm_u32(R(3) + WK_FIRST));
    NV_R(31, R(4) + R(0));
    for (;;) {
        if (CMPS(R(29), R(31)) >= 0) return;
        GM_LOOP();
        R(3) = R(30); BL(0x800E8C88u, hle_fn_800EA6D0);
        NV_R(30, gm_u32(R(30) + WL_NEXT));
        NV_R(29, R(29) + 1);
    }
}

/* 0x800E8CC0: (by use) every link's matrix */
static void wk_calcLinks(GM_CTX) {
    I2_FN(0x800E8CC0u);
    NV_R(29, 0);
    R(4) = gm_u32(R(3) + WK_NUM_A);
    R(0) = gm_u32(R(3) + WK_NUM_B);
    NV_R(30, gm_u32(R(3) + WK_FIRST));
    NV_R(31, R(4) + R(0));
    for (;;) {
        if (CMPS(R(29), R(31)) >= 0) return;
        GM_LOOP();
        R(3) = R(30); BL(0x800E8CF8u, hle_fn_800EA6F0);
        NV_R(30, gm_u32(R(30) + WL_NEXT));
        NV_R(29, R(29) + 1);
    }
}

/* 0x800E8D30: (by use) the links go */
static void wk_remove(GM_CTX) {
    I2_FN(0x800E8D30u);
    NV_R(30, R(3));
    BL(0x800E8D50u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(30) + WK_HEAP_USED);
    if (CMPU(R(0), R(3)) == 0) return;
    R(3) = gm_u32(R(30) + WK_NUM_A);
    NV_R(29, 0);
    R(0) = gm_u32(R(30) + WK_NUM_B);
    NV_R(30, gm_u32(R(30) + WK_FIRST));
    NV_R(31, R(3) + R(0));
    for (;;) {
        if (CMPS(R(29), R(31)) >= 0) break;
        GM_LOOP();
        R(3) = R(30) + WL_MDL; VCALL(0x800E8D88u, R(30), WL_MDL, VT_M3_REMOVE);
        NV_R(30, gm_u32(R(30) + WL_NEXT));
        NV_R(29, R(29) + 1);
    }
}

/* 0x800E8DC0: (by use) the links, each after the one before */
static void wk_newLinks(GM_CTX) {
    SAVEGPR_FN(0x800E8DC0u, 32);
    NV_R(29, R(3));
    R(3) = WL_SIZE; BL(0x800E8DE0u, hle___nw__FUl);
    NV_R(28, R(3));
    if (CMPS(R(3), 0) != 0) {
        NV_R(31, 0);
        gm_set_u32(R(3) + WL_RES, R(31));
        R(3) = R(3) + WL_MDL; BL(0x800E8DFCu, hle_fn_8016A2F0);
        gm_set_u32(R(28) + WL_NO, R(31));
        gm_set_u32(R(28) + WL_GONE, R(31));
        gm_set_u32(R(28) + WL_PREV, R(31));
        gm_set_u32(R(28) + WL_NEXT, R(31));
    }
    R(3) = gm_u32(R(29) + WK_NUM_A);
    NV_R(27, 1);
    R(0) = gm_u32(R(29) + WK_NUM_B);
    NV_R(31, 0);
    gm_set_u32(R(29) + WK_FIRST, R(28));
    NV_R(29, R(3) + R(0));
    for (;;) {
        if (CMPS(R(27), R(29)) >= 0) return;
        GM_LOOP();
        R(3) = WL_SIZE; BL(0x800E8E30u, hle___nw__FUl);
        NV_R(30, R(3));
        if (CMPS(R(3), 0) != 0) {
            gm_set_u32(R(3) + WL_RES, R(31));
            R(3) = R(3) + WL_MDL; BL(0x800E8E48u, hle_fn_8016A2F0);
            gm_set_u32(R(30) + WL_NO, R(27));
            gm_set_u32(R(30) + WL_GONE, R(31));
            gm_set_u32(R(30) + WL_PREV, R(31));
            gm_set_u32(R(30) + WL_NEXT, R(31));
        }
        gm_set_u32(R(28) + WL_NEXT, R(30));
        NV_R(27, R(27) + 1);
        gm_set_u32(R(30) + WL_PREV, R(28));
        NV_R(28, R(30));
    }
}

/* 0x800E8E90: (by use) every link's model */
static void wk_createMdl(GM_CTX) {
    I2_FN(0x800E8E90u);
    NV_R(29, 0);
    NV_R(28, R(3));
    R(4) = gm_u32(R(3) + WK_NUM_A);
    R(0) = gm_u32(R(3) + WK_NUM_B);
    NV_R(30, gm_u32(R(3) + WK_FIRST));
    NV_R(31, R(4) + R(0));
    for (;;) {
        if (CMPS(R(29), R(31)) >= 0) return;
        GM_LOOP();
        R(3) = R(30); R(4) = R(28); BL(0x800E8ED4u, hle_fn_800EA630);
        NV_R(30, gm_u32(R(30) + WL_NEXT));
        NV_R(29, R(29) + 1);
    }
}

/* 0x800E8F10: (by use) the owner's angle to every link */
static void wk_setAngle(GM_CTX) {
    /* (the compiler's loop, eight links at a time, then the rest) */
    R(4) = gm_u32(R(3) + WK_NUM_A); R(5) = 0;
    R(0) = gm_u32(R(3) + WK_NUM_B); R(9) = gm_u32(R(3) + WK_FIRST);
    R(4) = R(4) + R(0);
    cr_cmp_s(ctx, 1, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 5)) return;
    R(7) = R(4) - WK_UNROLL;
    if (CMPS(R(4), WK_UNROLL) > 0) {
        R(8) = 0;
        if (!CR_BIT(ctx, 4)) {
            R(6) = 0x80000000u; R(0) = R(6) - 2;
            if (CMPS(R(4), R(0)) <= 0) R(8) = 1;
        }
        if (CMPS(R(8), 0) != 0) {
            R(0) = (R(7) + WK_UNROLL - 1) >> 3; ctx->ctr = R(0);
            if (CMPS(R(7), 0) > 0) for (;;) {
                R(5) = R(5) + WK_UNROLL;
                for (int k = 0; k < WK_UNROLL; k++) {
                    const int r = k ? 7 : 9;
                    R(6) = gm_u32(R(3) + WK_OWNER);
                    if (k) R(7) = gm_u32(R(k > 1 ? 7 : 9) + WL_NEXT);
                    R(0) = (uint32_t)(int32_t)gm_s16(R(6) + WO_ANG_Y); gm_set_u16(R(r) + WL_ANG_Y, (uint16_t)R(0));
                }
                R(9) = gm_u32(R(7) + WL_NEXT);
                if (--ctx->ctr == 0) break;
                GM_LOOP();
            }
        }
    }
    R(0) = R(4) - R(5); ctx->ctr = R(0);
    if (CMPS(R(5), R(4)) >= 0) return;
    for (;;) {
        R(4) = gm_u32(R(3) + WK_OWNER);
        R(0) = (uint32_t)(int32_t)gm_s16(R(4) + WO_ANG_Y); gm_set_u16(R(9) + WL_ANG_Y, (uint16_t)R(0));
        R(9) = gm_u32(R(9) + WL_NEXT);
        if (--ctx->ctr == 0) return;
        GM_LOOP();
    }
}

/* 0x800E9020: (by use) the whole length: 4 a link */
static void wk_length(GM_CTX) {
    GM_FN(0x800E9020u); GM_NV_KEEP;
    const gptr sp = gm_frame_sp;
    R(0) = BIAS_HI;
    FU(2) = ld64(base, D_INT_BIAS_WK);
    R(3) = gm_u32(R(3) + WK_NUM_A);
    gm_set_u32(sp + 8, R(0));
    R(0) = R(3) ^ SIGN_BIT;
    LFS(0, F_4_WK);
    gm_set_u32(sp + 12, R(0));
    FU(1) = ld64(base, sp + 8);
    FS(1, F(1) - F(2));
    FS(1, F(1) * F(0));
}

/* 0x800E9060: (by use) how tight it is: the distance over the length, 1 at most */
static void wk_pullRate(GM_CTX) {
    I2_FN(0x800E9060u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + WK_OWNER);
    R(3) = sp + 20;
    LFS(4, R(4) + WO_PULL_Y);
    LFS(7, R(4) + WO_STAKE_Y);
    LFS(3, R(4) + WO_PULL);
    LFS(6, R(4) + WO_STAKE);
    FS(1, F(7) - F(4));
    LFS(8, R(4) + WO_STAKE_Z);
    LFS(11, R(4) + WO_WAN_Z);
    FS(2, F(6) - F(3));
    LFS(5, R(4) + WO_PULL_Z);
    LFS(10, R(4) + WO_WAN_Y);
    FS(0, F(8) - F(11));
    LFS(9, R(4) + WO_WAN);
    STFV(sp + 44, 3, 4, 5);
    STFV(sp + 32, 6, 7, 8);
    STFV(sp + 8, 9, 10, 11);
    STFV(sp + 20, 2, 1, 0);
    BL(0x800E90E8u, PSVECMag_801C14C0);
    FMR(31, 1);
    R(3) = R(31); BL(0x800E90F4u, hle_fn_800E9020);
    FS(1, F(31) / F(1));
    LFS(0, F_1_WK);
    if (FGT(F(1), F(0))) {
        FMR(1, 0);
    }
}

/* 0x800E9130: (by use) loose, from the stake: down in a curve to the ground, then to and fro on it. On the stack: + 108
   the stake, + 96 the other end, + 84 the next step, + 72 and + 60 the ends of the link */
static void wk_slack(GM_CTX) {
    SAVEGPR_FN(0x800E9130u, 352);
    const gptr sp = gm_frame_sp;
    R(4) = gm_u32(R(3) + WK_OWNER);
    NV_R(31, R(3));
    LFS(0, R(4) + WO_STAKE);
    LFS(3, R(4) + WO_PULL);
    LFS(2, R(4) + WO_STAKE_Z);
    FCMP(F(0), F(3));
    LFS(1, R(4) + WO_STAKE_Y);
    LFS(5, R(4) + WO_PULL_Z);
    LFS(4, R(4) + WO_PULL_Y);
    LFV(R(4) + WO_WAN, 6, 7, 27);
    STFV(sp + 108, 0, 1, 2);
    STFV(sp + 96, 3, 4, 5);
    STFV(sp + 48, 6, 7, 27);
    CR_SETBIT(ctx, 2, CR_BIT(ctx, 1) | CR_BIT(ctx, 2));
    R(0) = ctx->cr;
    NV_R(30, CHAIN_ANGLE);
    R(0) = (R(0) >> 29) & 0x1u;
    gm_set_u16(sp + 10, (uint16_t)R(30));
    R(0) = cntlzw(R(0));
    R(3) = sp + 10;
    NV_R(29, R(0) >> 5);
    psq_l(ctx, base, 1, R(3), 1, 3);
    LFS(0, F_0_00390625_WK);
    FS(1, F(0) * F(1));
    BL(0x800E9200u, hle_SinFIdx__Q24nw4r4mathFf);
    gm_set_u16(sp + 8, (uint16_t)R(30));
    R(3) = sp + 8;
    FMR(28, 1);
    psq_l(ctx, base, 1, R(3), 1, 3);
    LFS(0, F_0_00390625_WK);
    FS(1, F(0) * F(1));
    BL(0x800E921Cu, hle_CosFIdx__Q24nw4r4mathFf);
    R(0) = R(29) << 1;
    R(3) = WK_STAKE_ANGLES;
    NV_R(30, (uint32_t)(int32_t)gm_s16(R(3) + R(0)));
    FMR(26, 1);
    gm_set_u16(sp + 20, (uint16_t)R(30));
    R(3) = sp + 264; R(4) = sp + 20; BL(0x800E923Cu, hle_rotationY__4mMtxFPs);
    LFS(0, F_4_WK);
    R(3) = sp + 216;
    LFS(1, F_0_WK);
    FNEG(0, 0);
    FS(2, F(0) * F(28));
    FS(3, F(0) * F(26));
    BL(0x800E9258u, PSMTXTrans_801C0BD0);
    R(3) = sp + 264; R(4) = sp + 216; R(5) = R(3); BL(0x800E9268u, hle_PSMTXConcat);
    R(3) = sp + 264; R(4) = sp + 84; BL(0x800E9274u, hle_fn_8016F130);
    LFS(0, sp + 116);
    NV_R(28, 0);
    LFS(1, sp + 112);
    NV_R(27, 0);
    LFS(2, sp + 108);
    NV_R(24, 0);
    R(3) = gm_u32(R(31) + WK_NUM_A);
    R(0) = gm_u32(R(31) + WK_NUM_B);
    STFS(sp + 72, 2);
    NV_R(25, gm_u32(R(31) + WK_FIRST));
    NV_R(26, R(3) + R(0));
    STFS(sp + 76, 1);
    LFS(28, F_0_5_WK);
    STFS(sp + 80, 0);
    LFS(29, F_4_WK);
    LFS(30, F_1_WK);
    LFS(31, F_0_WK);
    for (;;) {
        if (CMPS(R(24), R(26)) >= 0) return;
        GM_LOOP();
        if (CMPS(R(27), 0) == 0) {
            if (CMPS(R(28), 0) != 0 || (LFS(2, sp + 76), LFS(1, sp + 88), LFS(0, sp + 100), FS(1, F(2) + F(1)), !FLT(F(1), F(0)))) {
                LFS(1, sp + 80);
                LFS(0, sp + 92);
                LFS(2, sp + 76);
                FS(3, F(1) + F(0));
                LFS(0, sp + 88);
                LFS(1, sp + 72);
                FS(2, F(2) + F(0));
                LFS(0, sp + 84);
                STFS(sp + 32, 3);
                FS(0, F(1) + F(0));
                STFS(sp + 28, 2);
                STFS(sp + 24, 0);
                STFV(sp + 60, 0, 2, 3);
            } else {
                FS(0, F(2) - F(0));
                FS(25, F(0) / F(29));
                FS(0, F(25) * F(25));
                FS(1, F(30) - F(0));
                if (FLE(F(1), F(31))) {
                    FMR(26, 31);
                } else {
                    BL(0x800E9358u, hle_FrSqrt__Q24nw4r4mathFf);
                    FS(0, F(25) * F(25));
                    FS(0, F(30) - F(0));
                    FS(26, F(0) * F(1));
                }
                gm_set_u16(sp + 16, (uint16_t)R(30));
                R(3) = sp + 264; R(4) = sp + 16; BL(0x800E9374u, hle_rotationY__4mMtxFPs);
                FNEG(0, 29);
                LFS(1, F_0_WK);
                R(3) = sp + 168;
                FS(2, F(0) * F(25));
                FS(3, F(0) * F(26));
                BL(0x800E938Cu, PSMTXTrans_801C0BD0);
                R(3) = sp + 264; R(4) = sp + 168; R(5) = R(3); BL(0x800E939Cu, hle_PSMTXConcat);
                R(3) = sp + 264; R(4) = sp + 84; BL(0x800E93A8u, hle_fn_8016F130);
                LFS(1, sp + 80);
                R(3) = sp + 264;
                LFS(0, sp + 92);
                R(4) = sp + 12;
                LFS(2, sp + 76);
                FS(3, F(1) + F(0));
                LFS(0, sp + 88);
                LFS(1, sp + 72);
                FS(2, F(2) + F(0));
                LFS(0, sp + 84);
                STFS(sp + 44, 3);
                FS(0, F(1) + F(0));
                STFS(sp + 40, 2);
                STFS(sp + 36, 0);
                STFV(sp + 60, 0, 2, 3);
                gm_set_u16(sp + 12, (uint16_t)R(30));
                BL(0x800E93F4u, hle_rotationY__4mMtxFPs);
                LFS(1, F_0_WK);
                FNEG(3, 29);
                R(3) = sp + 120;
                FMR(2, 1);
                BL(0x800E9408u, PSMTXTrans_801C0BD0);
                R(3) = sp + 264; R(4) = sp + 120; R(5) = R(3); BL(0x800E9418u, hle_PSMTXConcat);
                R(3) = sp + 264; R(4) = sp + 84; BL(0x800E9424u, hle_fn_8016F130);
                NV_R(28, 1);
            }
            LFS(1, sp + 72);
            LFS(2, sp + 96);
            LFS(0, sp + 60);
            FS(1, F(1) - F(2));
            FS(0, F(0) - F(2));
            FS(0, F(1) * F(0));
            if (FLT(F(0), F(31))) {
                NV_R(27, 1);
            }
        } else {
            if (CMPS(R(29), 0) != 0) {
                FS(2, F(28) * F(29));
                LFS(0, sp + 96);
                FS(1, F(0) - F(2));
                FS(0, F(0) + F(2));
                STFS(sp + 72, 1);
                STFS(sp + 60, 0);
            } else {
                FS(2, F(28) * F(29));
                LFS(0, sp + 96);
                FS(1, F(0) + F(2));
                FS(0, F(0) - F(2));
                STFS(sp + 72, 1);
                STFS(sp + 60, 0);
            }
            LFS(0, sp + 100);
            STFS(sp + 76, 0);
            STFS(sp + 64, 0);
        }
        LFS(0, sp + 72);
        R(3) = R(25);
        STFS(R(25) + WL_END_A, 0);
        LFS(0, sp + 76);
        STFS(R(25) + WL_END_A_Y, 0);
        LFS(1, sp + 60);
        STFS(R(25) + WL_END_A_Z, 27);
        LFS(0, sp + 64);
        STFV(R(25) + WL_END_B, 1, 0, 27);
        R(4) = gm_u32(R(31) + WK_OWNER);
        STFS(sp + 68, 27);
        BL(0x800E94C4u, hle_fn_800EA7D0);
        F(0) = frsp(F(27));
        LFS(2, sp + 60);
        LFS(1, sp + 64);
        NV_R(24, R(24) + 1);
        STFS(sp + 72, 2);
        NV_R(25, gm_u32(R(25) + WL_NEXT));
        STFS(sp + 76, 1);
        STFS(sp + 80, 0);
    }
}

/* 0x800E9540: (by use) the links from the stake, each with half of its last movement and some gravity, not under the
   ground; the tighter, the more of the last ones go to the chain chomp. On the stack: + 164 the point reached, + 104
   where the link would end, + 92 the way there, + 176 the other end */
static void wk_follow(GM_CTX) {
    SAVEGPR_FN(0x800E9540u, 272);
    const gptr sp = gm_frame_sp;
    R(4) = gm_u32(R(3) + WK_OWNER);
    NV_R(27, R(3));
    LFV(R(4) + WO_STAKE, 0, 1, 2);
    LFV(R(4) + WO_PULL, 3, 4, 5);
    LFV(R(4) + WO_WAN, 6, 7, 28);
    STFV(sp + 200, 0, 1, 2);
    STFV(sp + 188, 3, 4, 5);
    STFV(sp + 80, 6, 7, 28);
    BL(0x800E95E8u, hle_fn_800E9060);
    R(5) = gm_u32(R(27) + WK_NUM_A);
    R(3) = BIAS_HI;
    R(0) = gm_u32(R(27) + WK_NUM_B);
    NV_R(28, 0);
    R(4) = R(5) ^ SIGN_BIT;
    gm_set_u32(sp + 220, R(4));
    LFS(27, sp + 192);
    NV_R(30, R(5) + R(0));
    gm_set_u32(sp + 216, R(3));
    FU(2) = ld64(base, D_INT_BIAS_WK);
    FU(0) = ld64(base, sp + 216);
    LFS(3, sp + 188);
    FS(0, F(0) - F(2));
    LFV(sp + 200, 6, 5, 4);
    FS(0, F(0) * F(1));
    gm_set_u32(sp + 232, R(3));
    LFS(29, F_1_WK);
    STFS(sp + 176, 3);
    FCTIWZ(0, 0);
    LFS(26, F_0_WK);
    STFS(sp + 180, 27);
    NV_R(29, gm_u32(R(27) + WK_FIRST));
    st64(base, sp + 224, FU(0));
    NV_R(31, gm_u32(sp + 228));
    STFS(sp + 184, 28);
    R(0) = R(31) ^ SIGN_BIT;
    gm_set_u32(sp + 236, R(0));
    FU(0) = ld64(base, sp + 232);
    STFS(sp + 164, 6);
    FS(0, F(0) - F(2));
    STFS(sp + 168, 5);
    FS(25, F(29) / F(0));
    STFS(sp + 172, 4);
    if (CMPS(R(30), 0) <= 0) return;
    LFS(30, F_M0_5_WK);
    LFS(31, F_2_5);
    LFS(24, F_4_WK);
    for (;;) {
        if (CMPS(R(28), R(30)) >= 0) break;
        GM_LOOP();
        LFS(4, R(29) + WL_END_A_Y);
        LFS(0, sp + 168);
        LFS(5, R(29) + WL_END_A_Z);
        FS(10, F(0) - F(4));
        LFS(3, R(29) + WL_END_A);
        LFS(7, R(29) + WL_END_B_Y);
        LFS(2, sp + 172);
        LFS(1, sp + 164);
        FS(0, F(30) * F(10));
        FS(9, F(2) - F(5));
        LFS(8, R(29) + WL_END_B_Z);
        FS(11, F(1) - F(3));
        LFS(6, R(29) + WL_END_B);
        FS(1, F(7) + F(0));
        FS(0, F(30) * F(9));
        FS(2, F(30) * F(11));
        STFS(sp + 68, 3);
        FS(1, F(1) - F(31));
        FS(0, F(8) + F(0));
        STFS(sp + 72, 4);
        FS(2, F(6) + F(2));
        STFS(sp + 76, 5);
        STFV(sp + 140, 3, 4, 5);
        STFV(sp + 56, 6, 7, 8);
        STFV(sp + 128, 6, 7, 8);
        STFV(sp + 44, 11, 10, 9);
        STFV(sp + 116, 11, 10, 9);
        STFV(sp + 104, 2, 1, 0);
        if (FLT(F(1), F(27))) {
            STFS(sp + 108, 27);
        }
        LFS(0, sp + 112);
        if (FLT(F(0), F(28))) {
            STFS(sp + 112, 28);
        }
        R(0) = gm_u32(R(27) + WK_NUM_A);
        R(0) = R(0) - R(31);
        if (CMPS(R(28), R(0)) >= 0) {
            FS(26, F(26) + F(25));
            LFV(sp + 176, 0, 3, 1);
            FS(5, F(29) - F(26));
            LFS(4, sp + 104);
            LFS(2, sp + 108);
            FS(6, F(26) * F(0));
            LFS(0, sp + 112);
            FS(3, F(26) * F(3));
            FS(4, F(5) * F(4));
            FS(2, F(5) * F(2));
            FS(1, F(26) * F(1));
            FS(0, F(5) * F(0));
            FS(4, F(6) + F(4));
            FS(2, F(3) + F(2));
            FS(0, F(1) + F(0));
            STFV(sp + 104, 4, 2, 0);
        }
        LFS(1, sp + 112);
        R(3) = sp + 92;
        LFS(0, sp + 172);
        LFS(2, sp + 108);
        FS(3, F(1) - F(0));
        LFS(0, sp + 168);
        LFS(1, sp + 104);
        FS(2, F(2) - F(0));
        LFS(0, sp + 164);
        STFS(sp + 40, 3);
        FS(0, F(1) - F(0));
        STFS(sp + 36, 2);
        STFS(sp + 32, 0);
        STFV(sp + 92, 0, 2, 3);
        BL(0x800E97E8u, PSVECMag_801C14C0);
        FS(4, F(24) / F(1));
        LFS(3, sp + 100);
        LFS(2, sp + 96);
        R(3) = R(29);
        LFS(1, sp + 92);
        LFS(0, sp + 164);
        FS(6, F(1) * F(4));
        STFS(R(29) + WL_END_A, 0);
        FS(5, F(2) * F(4));
        LFS(1, sp + 168);
        FS(3, F(3) * F(4));
        STFS(R(29) + WL_END_A_Y, 1);
        FS(4, F(0) + F(6));
        LFS(2, sp + 172);
        FS(1, F(1) + F(5));
        STFS(R(29) + WL_END_A_Z, 2);
        FS(0, F(2) + F(3));
        STFV(R(29) + WL_END_B, 4, 1, 0);
        STFS(sp + 20, 6);
        R(4) = gm_u32(R(27) + WK_OWNER);
        STFS(sp + 24, 5);
        STFS(sp + 28, 3);
        STFV(sp + 8, 4, 1, 0);
        STFV(sp + 152, 4, 1, 0);
        BL(0x800E9864u, hle_fn_800EA7D0);
        LFS(2, sp + 152);
        NV_R(28, R(28) + 1);
        LFS(1, sp + 156);
        LFS(0, sp + 160);
        STFS(sp + 164, 2);
        NV_R(29, gm_u32(R(29) + WL_NEXT));
        STFS(sp + 168, 1);
        STFS(sp + 172, 0);
    }
}

/* 0x800E98F0: (by use) the links in a line. On the stack: + 44 the point reached, + 56 a step */
static void wk_straight(GM_CTX) {
    I2_FN(0x800E98F0u);
    const gptr sp = gm_frame_sp;
    NV_R(28, R(3));
    R(4) = gm_u32(R(3) + WK_OWNER);
    R(3) = sp + 56;
    LFS(2, R(4) + WO_WAN_Z);
    LFS(4, R(4) + WO_STAKE_Y);
    LFS(6, R(4) + WO_PULL_Y);
    FS(7, F(2) - F(2));
    LFS(3, R(4) + WO_STAKE);
    LFS(5, R(4) + WO_PULL);
    FS(8, F(6) - F(4));
    LFS(1, R(4) + WO_WAN_Y);
    LFS(0, R(4) + WO_WAN);
    FS(9, F(5) - F(3));
    STFV(sp + 20, 0, 1, 2);
    STFS(sp + 80, 3);
    STFS(sp + 84, 4);
    STFS(sp + 68, 5);
    STFS(sp + 72, 6);
    STFS(sp + 88, 2);
    STFS(sp + 76, 2);
    STFV(sp + 56, 9, 8, 7);
    BL(0x800E9974u, hle_fn_80170980);
    LFS(3, F_4_WK);
    NV_R(29, 0);
    LFV(sp + 56, 2, 1, 0);
    FS(2, F(2) * F(3));
    FS(1, F(1) * F(3));
    LFS(4, sp + 88);
    FS(0, F(0) * F(3));
    STFS(sp + 56, 2);
    LFS(2, sp + 84);
    STFS(sp + 60, 1);
    LFS(1, sp + 80);
    STFS(sp + 64, 0);
    R(3) = gm_u32(R(28) + WK_NUM_A);
    R(0) = gm_u32(R(28) + WK_NUM_B);
    STFS(sp + 44, 1);
    NV_R(31, R(3) + R(0));
    NV_R(30, gm_u32(R(28) + WK_FIRST));
    STFS(sp + 48, 2);
    STFS(sp + 52, 4);
    if (CMPS(R(31), 0) <= 0) return;
    for (;;) {
        if (CMPS(R(29), R(31)) >= 0) break;
        GM_LOOP();
        LFS(4, sp + 64);
        R(3) = R(30);
        LFS(2, sp + 60);
        LFS(0, sp + 56);
        LFS(1, sp + 44);
        LFS(3, sp + 48);
        FS(5, F(1) + F(0));
        STFS(R(30) + WL_END_A, 1);
        LFS(0, sp + 52);
        FS(2, F(3) + F(2));
        STFS(R(30) + WL_END_A_Y, 3);
        FS(1, F(0) + F(4));
        STFS(R(30) + WL_END_A_Z, 0);
        STFV(R(30) + WL_END_B, 5, 2, 1);
        STFS(sp + 8, 5);
        R(4) = gm_u32(R(28) + WK_OWNER);
        STFS(sp + 12, 2);
        STFS(sp + 16, 1);
        STFV(sp + 32, 5, 2, 1);
        BL(0x800E9A30u, hle_fn_800EA7D0);
        LFS(2, sp + 32);
        NV_R(29, R(29) + 1);
        LFS(1, sp + 36);
        LFS(0, sp + 40);
        STFS(sp + 44, 2);
        NV_R(30, gm_u32(R(30) + WL_NEXT));
        STFS(sp + 48, 1);
        STFS(sp + 52, 0);
    }
}

/* 0x800E9A80: (by use) free from the stake: each link keeps three quarters of its way. On the stack: + 188 the point
   reached, + 116 the way of the link */
static void wk_trail(GM_CTX) {
    I2_FN(0x800E9A80u);
    const gptr sp = gm_frame_sp;
    NV_R(29, 0);
    NV_R(28, R(3));
    R(5) = gm_u32(R(3) + WK_OWNER);
    R(4) = gm_u32(R(3) + WK_NUM_A);
    LFV(R(5) + WO_STAKE, 0, 1, 2);
    R(0) = gm_u32(R(3) + WK_NUM_B);
    LFS(5, R(5) + WO_PULL_Z);
    LFS(4, R(5) + WO_PULL_Y);
    NV_R(31, R(4) + R(0));
    LFS(3, R(5) + WO_PULL);
    LFV(R(5) + WO_WAN, 6, 7, 8);
    STFS(sp + 212, 0);
    NV_R(30, gm_u32(R(3) + WK_FIRST));
    STFS(sp + 216, 1);
    STFS(sp + 220, 2);
    STFS(sp + 200, 3);
    STFS(sp + 12, 4);
    STFS(sp + 28, 5);
    STFV(sp + 104, 6, 7, 8);
    STFV(sp + 188, 0, 1, 2);
    if (CMPS(R(31), 0) <= 0) return;
    LFS(30, F_M0_75_WK);
    LFS(31, F_4_WK);
    for (;;) {
        if (CMPS(R(29), R(31)) >= 0) break;
        GM_LOOP();
        LFS(8, R(30) + WL_END_A_Z);
        R(3) = sp + 116;
        LFS(7, R(30) + WL_END_A_Y);
        LFS(6, R(30) + WL_END_A);
        LFS(5, sp + 196);
        LFS(4, sp + 192);
        FS(12, F(5) - F(8));
        LFS(3, sp + 188);
        FS(13, F(4) - F(7));
        LFS(11, R(30) + WL_END_B_Z);
        FS(29, F(3) - F(6));
        LFS(10, R(30) + WL_END_B_Y);
        LFS(9, R(30) + WL_END_B);
        FS(1, F(30) * F(13));
        FS(2, F(30) * F(29));
        STFS(sp + 92, 6);
        FS(0, F(30) * F(12));
        FS(1, F(10) + F(1));
        STFS(sp + 96, 7);
        FS(2, F(9) + F(2));
        FS(0, F(11) + F(0));
        STFS(sp + 100, 8);
        FS(4, F(1) - F(4));
        FS(28, F(2) - F(3));
        STFS(sp + 164, 6);
        FS(3, F(0) - F(5));
        STFS(sp + 168, 7);
        STFS(sp + 172, 8);
        STFV(sp + 80, 9, 10, 11);
        STFV(sp + 152, 9, 10, 11);
        STFV(sp + 68, 29, 13, 12);
        STFV(sp + 140, 29, 13, 12);
        STFV(sp + 128, 2, 1, 0);
        STFV(sp + 56, 28, 4, 3);
        STFV(sp + 116, 28, 4, 3);
        BL(0x800E9C04u, PSVECMag_801C14C0);
        FS(4, F(31) / F(1));
        LFS(3, sp + 124);
        LFS(2, sp + 120);
        R(3) = R(30);
        LFS(1, sp + 116);
        LFS(0, sp + 188);
        FS(6, F(1) * F(4));
        STFS(R(30) + WL_END_A, 0);
        FS(5, F(2) * F(4));
        LFS(1, sp + 192);
        FS(3, F(3) * F(4));
        STFS(R(30) + WL_END_A_Y, 1);
        FS(4, F(0) + F(6));
        LFS(2, sp + 196);
        FS(1, F(1) + F(5));
        STFS(R(30) + WL_END_A_Z, 2);
        FS(0, F(2) + F(3));
        STFV(R(30) + WL_END_B, 4, 1, 0);
        STFS(sp + 44, 6);
        R(4) = gm_u32(R(28) + WK_OWNER);
        STFS(sp + 48, 5);
        STFS(sp + 52, 3);
        STFV(sp + 32, 4, 1, 0);
        STFV(sp + 176, 4, 1, 0);
        BL(0x800E9C80u, hle_fn_800EA7D0);
        LFS(2, sp + 176);
        NV_R(29, R(29) + 1);
        LFS(1, sp + 180);
        LFS(0, sp + 184);
        STFS(sp + 188, 2);
        NV_R(30, gm_u32(R(30) + WL_NEXT));
        STFS(sp + 192, 1);
        STFS(sp + 196, 0);
    }
}

/* 0x800E9CF0: dWanKusari_c::initializeState_Ready */
static void wk_initializeState_Ready(GM_CTX) { }

/* 0x800E9D00: dWanKusari_c::finalizeState_Ready */
static void wk_finalizeState_Ready(GM_CTX) { }

/* 0x800E9D10: dWanKusari_c::executeState_Ready */
static void wk_executeState_Ready(GM_CTX) {
    I2_FN(0x800E9D10u);
    const gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + WK_OWNER);
    R(3) = sp + 8;
    LFV(R(4) + WO_STAKE, 0, 1, 2);
    STFV(sp + 8, 0, 1, 2);
    BL(0x800E9D48u, PSVECMag_801C14C0);
    LFS(0, F_0_WK);
    if (FGT(F(1), F(0))) {
        R(3) = R(31); BL(0x800E9D5Cu, hle_fn_800E9130);
        R(3) = R(31) + WK_STATE_MNG; R(4) = WK_STATE_NORMAL; VCALL(0x800E9D78u, R(31), WK_STATE_MNG, VT_SM_CHANGE_STATE);
    }
}

/* 0x800E9D90: dWanKusari_c::initializeState_Normal */
static void wk_initializeState_Normal(GM_CTX) { }

/* 0x800E9DA0: dWanKusari_c::finalizeState_Normal */
static void wk_finalizeState_Normal(GM_CTX) { }

/* 0x800E9DB0: dWanKusari_c::executeState_Normal */
static void wk_executeState_Normal(GM_CTX) {
    hle_fn_800E9540(ctx, base);
}

/* 0x800E9DC0: dWanKusari_c::initializeState_Tight */
static void wk_initializeState_Tight(GM_CTX) { }

/* 0x800E9DD0: dWanKusari_c::finalizeState_Tight */
static void wk_finalizeState_Tight(GM_CTX) { }

/* 0x800E9DE0: dWanKusari_c::executeState_Tight */
static void wk_executeState_Tight(GM_CTX) {
    hle_fn_800E98F0(ctx, base);
}

/* 0x800E9DF0: dWanKusari_c::initializeState_Release */
static void wk_initializeState_Release(GM_CTX) { }

/* 0x800E9E00: dWanKusari_c::finalizeState_Release */
static void wk_finalizeState_Release(GM_CTX) { }

/* 0x800E9E10: dWanKusari_c::executeState_Release */
static void wk_executeState_Release(GM_CTX) {
    hle_fn_800E9A80(ctx, base);
}

/* 0x800E9E20: dWanKusari_c::initializeState_Collapse */
static void wk_initializeState_Collapse(GM_CTX) {
    I2_FN(0x800E9E20u);
    const gptr sp = gm_frame_sp;
    R(4) = gm_u32(R(3) + WK_OWNER);
    LFS(0, R(4) + WO_STAKE);
    LFS(3, R(4) + WO_PULL);
    LFS(2, R(4) + WO_STAKE_Z);
    FCMP(F(0), F(3));
    LFS(1, R(4) + WO_STAKE_Y);
    LFS(5, R(4) + WO_PULL_Z);
    LFS(4, R(4) + WO_PULL_Y);
    STFV(sp + 20, 0, 1, 2);
    STFV(sp + 8, 3, 4, 5);
    CR_SETBIT(ctx, 2, CR_BIT(ctx, 1) | CR_BIT(ctx, 2));
    R(31) = ctx->cr;
    R(4) = gm_u32(R(3) + WK_NUM_A);
    R(0) = gm_u32(R(3) + WK_NUM_B);
    NV_R(31, (R(31) >> 29) & 0x1u);
    NV_R(29, gm_u32(R(3) + WK_FIRST));
    NV_R(28, 0);
    NV_R(30, R(4) + R(0));
    for (;;) {
        if (CMPS(R(28), R(30)) >= 0) return;
        GM_LOOP();
        R(3) = R(29); R(4) = R(31); BL(0x800E9EA4u, hle_fn_800EA980);
        NV_R(29, gm_u32(R(29) + WL_NEXT));
        NV_R(31, R(31) ^ 0x1u);
        NV_R(28, R(28) + 1);
    }
}

/* 0x800E9EE0: dWanKusari_c::finalizeState_Collapse */
static void wk_finalizeState_Collapse(GM_CTX) { }

/* 0x800E9EF0: dWanKusari_c::executeState_Collapse */
static void wk_executeState_Collapse(GM_CTX) {
    I2_FN(0x800E9EF0u);
    NV_R(29, 0);
    NV_R(28, R(3));
    R(4) = gm_u32(R(3) + WK_NUM_A);
    R(0) = gm_u32(R(3) + WK_NUM_B);
    NV_R(30, gm_u32(R(3) + WK_FIRST));
    NV_R(31, R(4) + R(0));
    for (;;) {
        R(0) = gm_u32(R(28) + WK_NUM_A);
        if (CMPS(R(29), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = R(30); BL(0x800E9F30u, hle_fn_800EA8D0);
        if (CMPS(R(3), 0) != 0) {
            NV_R(31, R(31) - 1);
        }
        NV_R(30, gm_u32(R(30) + WL_NEXT));
        NV_R(29, R(29) + 1);
    }
    if (CMPS(R(31), 0) <= 0) {
        R(3) = R(28) + WK_STATE_MNG; R(4) = WK_STATE_DEAD; VCALL(0x800E9F74u, R(28), WK_STATE_MNG, VT_SM_CHANGE_STATE);
    }
}

/* 0x800E9FA0: dWanKusari_c::initializeState_Dead */
static void wk_initializeState_Dead(GM_CTX) { }

/* 0x800E9FB0: dWanKusari_c::finalizeState_Dead */
static void wk_finalizeState_Dead(GM_CTX) { }

/* 0x800E9FC0: dWanKusari_c::executeState_Dead */
static void wk_executeState_Dead(GM_CTX) { }

/* 0x800EA060: dWanKusari_c's static init: an angle, its six StateIDs */
static void wk_sinit(GM_CTX) {
    static const uint32_t ra[] = { 0x800EA108u, 0x800EA170u, 0x800EA1D0u, 0x800EA22Cu, 0x800EA28Cu, 0x800EA2E8u,
                                   0x800EA348u, 0x800EA3A4u, 0x800EA404u, 0x800EA460u, 0x800EA4C0u, 0x800EA51Cu };
    static const uint16_t names[KU_STATES] = { 216, 244, 276, 304, 336, 368 };      /* Ready, Normal, Tight, Release, Collapse, Dead */
    SAVEGPR_FN(0x800EA060u, 256);
    ku_state_ids(GM_PASS, gm_frame_sp, ra, names, WK_TABLES, WK_STATES, VT_WK_STATE, WK_STATE_DTOR, WK_TURN, WK_ROOT_2, F_4_WK, WK_16384);
}

/* ================================================================== the entry points */
static void kkt_hook(GM_CTX);                   /* (the self-test and the directed test, at the end) */
static void kkt_hook_chain(GM_CTX);
static void kkt_hook_iggy(GM_CTX);
GM_HLE_INT(fn_800A8710, 0, 0) { kk_baseID_0(GM_PASS); }
GM_HLE_INT(fn_800A8720, 0, 0) { kk_baseID_1(GM_PASS); }
GM_HLE_INT(fn_800A8730, 0, 0) { kk_baseID_2(GM_PASS); }
GM_HLE_INT(fn_800A8740, 0, 0) { kk_baseID_3(GM_PASS); }
GM_HLE_INT(fn_800A8750, 0, 0) { kk_baseID_4(GM_PASS); }
GM_HLE_INT(fn_800A8760, 0, 0) { kk_baseID_5(GM_PASS); }
GM_HLE_INT(fn_800A8770, 0, 0) { kk_baseID_6(GM_PASS); }
GM_HLE_INT(fn_800A8780, 0, 0) { kk_baseID_7(GM_PASS); }
GM_HLE_INT(fn_800A8790, 0, 0) { kk_baseID_8(GM_PASS); }
GM_HLE_INT(fn_800A87A0, 0, 0) { kk_baseID_9(GM_PASS); }
GM_HLE_INT(fn_800A87B0, 0, 0) { kk_baseID_10(GM_PASS); }
GM_HLE_INT(fn_800A87C0, 0, 0) { kk_baseID_11(GM_PASS); }
GM_HLE_INT(fn_800A87D0, 0, 0) { kk_baseID_12(GM_PASS); }
GM_HLE_INT(fn_800A87E0, 0, 0) { kk_baseID_13(GM_PASS); }
GM_HLE_INT(fn_800A87F0, 0, 0) { kk_baseID_14(GM_PASS); }
GM_HLE_INT(fn_800A8800, 0, 0) { kk_baseID_15(GM_PASS); }
GM_HLE_INT(fn_800A8810, 0, 0) { kk_baseID_16(GM_PASS); }
GM_HLE_INT(fn_800A8820, 0, 0) { kk_baseID_17(GM_PASS); }
GM_HLE_INT(fn_800A8830, 0, 0) { kk_baseID_18(GM_PASS); }
GM_HLE_INT(fn_800A8840, 0, 0) { kk_baseID_19(GM_PASS); }
GM_HLE_INT(fn_800A8850, 0, 0) { kk_baseID_20(GM_PASS); }
GM_HLE_INT(fn_800A8860, 0, 0) { kk_baseID_21(GM_PASS); }
GM_HLE_INT(fn_800A8870, 0, 0) { kk_baseID_22(GM_PASS); }
GM_HLE_INT(fn_800A8880, 0, 0) { kk_baseID_23(GM_PASS); }
GM_HLE_INT(fn_800A8890, 0, 0) { kk_baseID_24(GM_PASS); }
GM_HLE_INT(fn_800A88A0, A(0), KK_SIZE) { kk_ctor(GM_PASS); }
GM_HLE_INT(fn_800A8AB0, A(0), EF_SIZE) { kk_effect_ctor(GM_PASS); }
GM_HLE_INT(fn_800A8B10, A(0), KK_SIZE) { kk_dtor(GM_PASS); }
GM_HLE_INT(fn_800A8C60, A(0), KK_SIZE) { kkt_hook(GM_PASS); kk_preExecute(GM_PASS); }
GM_HLE_INT(fn_800A8D70, A(0), KK_SIZE) { kk_normalScale(GM_PASS); }
GM_HLE_INT(fn_800A8D80, A(0), KK_SIZE) { kk_calcHead(GM_PASS); }
GM_HLE_INT(fn_800A8D90, A(0), KK_SIZE) { kk_postExecute(GM_PASS); }
GM_HLE_INT(fn_800A8E10, A(0), KK_SIZE) { kk_draw(GM_PASS); }
GM_HLE_INT(fn_800A8E80, A(0), KK_SIZE) { kk_drawBody(GM_PASS); }
GM_HLE_INT(fn_800A8E90, A(0), KK_SIZE) { kk_drawShell(GM_PASS); }
GM_HLE_INT(fn_800A8EA0, A(0), KK_SIZE) { kk_finalUpdate(GM_PASS); }
GM_HLE_INT(fn_800A8F90, A(0), KK_SIZE) { kk_calcBody(GM_PASS); }
GM_HLE_INT(fn_800A8FA0, 0, 0) { kk_getHead(GM_PASS); }
GM_HLE_INT(fn_800A8FC0, A(0), KK_SIZE) { kk_calcBodyLight(GM_PASS); }
GM_HLE_INT(fn_800A8FD0, A(0), KK_SIZE) { kk_calcShell(GM_PASS); }
GM_HLE_INT(fn_800A8FE0, 0, 0) { kk_getWand(GM_PASS); }
GM_HLE_INT(fn_800A9070, 0, 0) { kk_wandOffset(GM_PASS); }
GM_HLE_INT(fn_800A9090, A(0), KK_SIZE) { kk_isQuakeDamage(GM_PASS); }
GM_HLE_INT(fn_800A9140, A(0), KK_SIZE) { kk_hitCallback_PenguinSlide(GM_PASS); }
GM_HLE_INT(fn_800A9190, A(0), KK_SIZE) { kk_setFumiDamage(GM_PASS); }
GM_HLE_INT(fn_800A9280, A(0), KK_SIZE) { kk_setFumiDead(GM_PASS); }
GM_HLE_INT(fn_800A9440, A(0), KK_SIZE) { kk_setFireDamage(GM_PASS); }
GM_HLE_INT(fn_800A9550, A(0), KK_SIZE) { kk_setFireDead(GM_PASS); }
GM_HLE_INT(fn_800A9720, A(0), KK_SIZE) { kk_setStarDamage(GM_PASS); }
GM_HLE_INT(fn_800A9810, A(0), KK_SIZE) { kk_setStarDead(GM_PASS); }
GM_HLE_INT(fn_800A99D0, A(0), KK_SIZE) { kk_setQuakeDamage(GM_PASS); }
GM_HLE_INT(fn_800A9A90, A(0), KK_SIZE) { kk_setQuakeDead(GM_PASS); }
GM_HLE_INT(fn_800A9BF0, A(0), KK_SIZE) { kk_setShellDamage(GM_PASS); }
GM_HLE_INT(fn_800A9D00, A(0), KK_SIZE) { kk_setShellDead(GM_PASS); }
GM_HLE_INT(fn_800A9EC0, A(0), KK_SIZE) { kk_damageProc(GM_PASS); }
GM_HLE_INT(fn_800A9F60, A(0), KK_SIZE) { kk_lastSection(GM_PASS); }
GM_HLE_INT(fn_800A9F70, A(0), KK_SIZE) { kk_deadProc(GM_PASS); }
GM_HLE_INT(fn_800A9FC0, A(0), KK_SIZE) { kk_jumpRate(GM_PASS); }
GM_HLE_INT(fn_800AA080, A(0), KK_SIZE) { kk_jumpWidth(GM_PASS); }
GM_HLE_INT(fn_800AA090, A(0), KK_SIZE) { kk_isOver(GM_PASS); }
GM_HLE_INT(fn_800AA150, A(0), KK_SIZE) { kk_clampX(GM_PASS); }
GM_HLE_INT(fn_800AA220, 0, 0) { kk_wandCb(GM_PASS); }
GM_HLE_INT(fn_800AA2A0, A(0), KK_SIZE) { kk_nearestPlayer(GM_PASS); }
GM_HLE_INT(fn_800AA370, A(0), KK_SIZE) { kk_turnToTarget(GM_PASS); }
GM_HLE_INT(fn_800AA400, A(0), KK_SIZE) { kk_aimHead(GM_PASS); }
GM_HLE_INT(fn_800AA480, A(0), KK_SIZE) { kk_goShell(GM_PASS); }
GM_HLE_INT(fn_800AA4E0, A(0), KK_SIZE) { kk_shellInInit(GM_PASS); }
GM_HLE_INT(fn_800AA4F0, A(0), KK_SIZE) { kk_goBody(GM_PASS); }
GM_HLE_INT(fn_800AA530, A(0), KK_SIZE) { kk_shellOutInit(GM_PASS); }
GM_HLE_INT(fn_800AA540, A(0), KK_SIZE) { kk_setShots(GM_PASS); }
GM_HLE_INT(fn_800AA5D0, A(0), KK_SIZE) { kk_slot_800AA5D0(GM_PASS); }
GM_HLE_INT(fn_800AA5E0, A(0), KK_SIZE) { kk_turnSpeed(GM_PASS); }
GM_HLE_INT(fn_800AA620, A(0), KK_SIZE) { kk_turn(GM_PASS); }
GM_HLE_INT(fn_800AA690, A(0), KK_SIZE) { kk_sideAngle(GM_PASS); }
GM_HLE_INT(fn_800AA6A0, A(0), KK_SIZE) { kk_holdBullet(GM_PASS); }
GM_HLE_INT(fn_800AA730, A(0), KK_SIZE) { kk_aimTime(GM_PASS); }
GM_HLE_INT(fn_800AA740, A(0), KK_SIZE) { kk_squashTime(GM_PASS); }
GM_HLE_INT(fn_800AA750, A(0), KK_SIZE) { kk_getTenmetsuTime_Fire(GM_PASS); }
GM_HLE_INT(fn_800AA760, A(0), KK_SIZE) { kk_getTenmetsuTime_Press(GM_PASS); }
GM_HLE_INT(fn_800AA770, A(0), KK_SIZE) { kk_bodyLight(GM_PASS); }
GM_HLE_INT(fn_800AA7B0, A(0), KK_SIZE) { kk_shellLight(GM_PASS); }
GM_HLE_INT(fn_800AA7F0, A(0), KK_SIZE) { kk_isTower(GM_PASS); }
GM_HLE_INT(fn_800AA850, A(0), KK_SIZE) { kk_jumpEffect(GM_PASS); }
GM_HLE_INT(fn_800AA8B0, A(0), KK_SIZE) { kk_airEffect(GM_PASS); }
GM_HLE_INT(fn_800AA920, A(0), KK_SIZE) { kk_landEffect(GM_PASS); }
GM_HLE_INT(fn_800AA980, A(0), KK_SIZE) { kk_shellLandEffect(GM_PASS); }
GM_HLE_INT(fn_800AAA10, A(0), KK_SIZE) { kk_burnEffect(GM_PASS); }
GM_HLE_INT(fn_800AAA80, A(0), KK_SIZE) { kk_damageEffect(GM_PASS); }
GM_HLE_INT(fn_800AAAF0, A(0), KK_SIZE) { kk_shellInEffect(GM_PASS); }
GM_HLE_INT(fn_800AAB70, A(0), KK_SIZE) { kk_shellInUp(GM_PASS); }
GM_HLE_INT(fn_800AAB80, A(0), KK_SIZE) { kk_shellSpinEffect(GM_PASS); }
GM_HLE_INT(fn_800AABF0, A(0), KK_SIZE) { kk_shellRunEffect(GM_PASS); }
GM_HLE_INT(fn_800AAD70, A(0), KK_SIZE) { kk_airEffect2(GM_PASS); }
GM_HLE_INT(fn_800AADE0, A(0), KK_SIZE) { kk_shellLandEffect2(GM_PASS); }
GM_HLE_INT(fn_800AAE80, A(0), KK_SIZE) { kk_fumidmgEffect(GM_PASS); }
GM_HLE_INT(fn_800AAEF0, A(0), KK_SIZE) { kk_fumideadEffect(GM_PASS); }
GM_HLE_INT(fn_800AAF80, A(0), KK_SIZE) { kk_wallEffect(GM_PASS); }
GM_HLE_INT(fn_800AB0C0, A(0), KK_SIZE) { kk_awakeVo(GM_PASS); }
GM_HLE_INT(fn_800AB150, A(0), KK_SIZE) { kk_ikakuVo(GM_PASS); }
GM_HLE_INT(fn_800AB210, A(0), KK_SIZE) { kk_vo3(GM_PASS); }
GM_HLE_INT(fn_800AB2C0, A(0), KK_SIZE) { kk_vo5(GM_PASS); }
GM_HLE_INT(fn_800AB300, A(0), KK_SIZE) { kk_attackVo(GM_PASS); }
GM_HLE_INT(fn_800AB340, A(0), KK_SIZE) { kk_shellOutVo(GM_PASS); }
GM_HLE_INT(fn_800AB3C0, A(0), KK_SIZE) { kk_damageSVo(GM_PASS); }
GM_HLE_INT(fn_800AB400, A(0), KK_SIZE) { kk_damageLVo(GM_PASS); }
GM_HLE_INT(fn_800AB440, A(0), KK_SIZE) { kk_deadVo(GM_PASS); }
GM_HLE_INT(fn_800AB4A0, A(0), KK_SIZE) { kk_vo11(GM_PASS); }
GM_HLE_INT(fn_800AB4E0, A(0), KK_SIZE) { kk_vo12(GM_PASS); }
GM_HLE_INT(fn_800AB590, A(0), KK_SIZE) { kk_isCeiling(GM_PASS); }
GM_HLE_INT(fn_800AB650, A(0), KK_SIZE) { kk_isAimFrame(GM_PASS); }
GM_HLE_INT(fn_800AB6F0, A(0), KK_SIZE) { kk_aimFrame(GM_PASS); }
GM_HLE_INT(fn_800AB700, A(0), KK_SIZE) { kk_isShootFrame(GM_PASS); }
GM_HLE_INT(fn_800AB7B0, A(0), KK_SIZE) { kk_shootFrame(GM_PASS); }
GM_HLE_INT(fn_800AB7C0, A(0), KK_SIZE) { kk_battle(GM_PASS); }
GM_HLE_INT(fn_800AB860, A(0), KK_SIZE) { kk_gravity(GM_PASS); }
GM_HLE_INT(fn_800AB870, A(0), KK_SIZE) { kk_initializeState_Jump_St(GM_PASS); }
GM_HLE_INT(fn_800AB910, A(0), KK_SIZE) { kk_finalizeState_Jump_St(GM_PASS); }
GM_HLE_INT(fn_800AB920, A(0), KK_SIZE) { kk_executeState_Jump_St(GM_PASS); }
GM_HLE_INT(fn_800AB9F0, A(0), KK_SIZE) { kk_initializeState_Jump(GM_PASS); }
GM_HLE_INT(fn_800ABB60, A(0), KK_SIZE) { kk_jumpSE(GM_PASS); }
GM_HLE_INT(fn_800ABB80, A(0), KK_SIZE) { kk_finalizeState_Jump(GM_PASS); }
GM_HLE_INT(fn_800ABB90, A(0), KK_SIZE) { kk_executeState_Jump(GM_PASS); }
GM_HLE_INT(fn_800ABC30, A(0), KK_SIZE) { kk_initializeState_BigJump_St(GM_PASS); }
GM_HLE_INT(fn_800ABCD0, A(0), KK_SIZE) { kk_finalizeState_BigJump_St(GM_PASS); }
GM_HLE_INT(fn_800ABCE0, A(0), KK_SIZE) { kk_executeState_BigJump_St(GM_PASS); }
GM_HLE_INT(fn_800ABDB0, A(0), KK_SIZE) { kk_initializeState_BigJump(GM_PASS); }
GM_HLE_INT(fn_800ABF20, A(0), KK_SIZE) { kk_finalizeState_BigJump(GM_PASS); }
GM_HLE_INT(fn_800ABF30, A(0), KK_SIZE) { kk_executeState_BigJump(GM_PASS); }
GM_HLE_INT(fn_800ABFD0, A(0), KK_SIZE) { kk_initializeState_LandOn(GM_PASS); }
GM_HLE_INT(fn_800AC080, A(0), KK_SIZE) { kk_landSE(GM_PASS); }
GM_HLE_INT(fn_800AC0A0, A(0), KK_SIZE) { kk_finalizeState_LandOn(GM_PASS); }
GM_HLE_INT(fn_800AC0B0, A(0), KK_SIZE) { kk_executeState_LandOn(GM_PASS); }
GM_HLE_INT(fn_800AC1A0, A(0), KK_SIZE) { kk_initializeState_AttackReady(GM_PASS); }
GM_HLE_INT(fn_800AC230, A(0), KK_SIZE) { kk_finalizeState_AttackReady(GM_PASS); }
GM_HLE_INT(fn_800AC240, A(0), KK_SIZE) { kk_executeState_AttackReady(GM_PASS); }
GM_HLE_INT(fn_800AC310, A(0), KK_SIZE) { kk_initializeState_AttackBegin(GM_PASS); }
GM_HLE_INT(fn_800AC390, A(0), KK_SIZE) { kk_finalizeState_AttackBegin(GM_PASS); }
GM_HLE_INT(fn_800AC3A0, A(0), KK_SIZE) { kk_executeState_AttackBegin(GM_PASS); }
GM_HLE_INT(fn_800AC470, A(0), KK_SIZE) { kk_initializeState_AttackSearch(GM_PASS); }
GM_HLE_INT(fn_800AC550, A(0), KK_SIZE) { kk_finalizeState_AttackSearch(GM_PASS); }
GM_HLE_INT(fn_800AC560, A(0), KK_SIZE) { kk_executeState_AttackSearch(GM_PASS); }
GM_HLE_INT(fn_800AC760, A(0), KK_SIZE) { kk_aimEffect(GM_PASS); }
GM_HLE_INT(fn_800AC770, A(0), KK_SIZE) { kk_createBullet(GM_PASS); }
GM_HLE_INT(fn_800AC780, A(0), KK_SIZE) { kk_aimTimeLast(GM_PASS); }
GM_HLE_INT(fn_800AC790, A(0), KK_SIZE) { kk_aimTimeNormal(GM_PASS); }
GM_HLE_INT(fn_800AC7A0, A(0), KK_SIZE) { kk_initializeState_Attack(GM_PASS); }
GM_HLE_INT(fn_800AC840, A(0), KK_SIZE) { kk_finalizeState_Attack(GM_PASS); }
GM_HLE_INT(fn_800AC850, A(0), KK_SIZE) { kk_executeState_Attack(GM_PASS); }
GM_HLE_INT(fn_800ACA10, A(0), KK_SIZE) { kk_shoot(GM_PASS); }
GM_HLE_INT(fn_800ACA20, A(0), KK_SIZE) { kk_shootSE(GM_PASS); }
GM_HLE_INT(fn_800ACA30, A(0), KK_SIZE) { kk_shootEffect(GM_PASS); }
GM_HLE_INT(fn_800ACA40, A(0), KK_SIZE) { kk_initializeState_AttackEnd(GM_PASS); }
GM_HLE_INT(fn_800ACAE0, A(0), KK_SIZE) { kk_attackTime(GM_PASS); }
GM_HLE_INT(fn_800ACAF0, A(0), KK_SIZE) { kk_finalizeState_AttackEnd(GM_PASS); }
GM_HLE_INT(fn_800ACB00, A(0), KK_SIZE) { kk_executeState_AttackEnd(GM_PASS); }
GM_HLE_INT(fn_800ACC00, A(0), KK_SIZE) { kk_attackMore(GM_PASS); }
GM_HLE_INT(fn_800ACC10, A(0), KK_SIZE) { kk_attackRest(GM_PASS); }
GM_HLE_INT(fn_800ACC20, A(0), KK_SIZE) { kk_initializeState_FumiHit(GM_PASS); }
GM_HLE_INT(fn_800ACD30, 0, 0) { kk_squash(GM_PASS); }
GM_HLE_INT(fn_800ACD50, A(0), KK_SIZE) { kk_squashWait(GM_PASS); }
GM_HLE_INT(fn_800ACD60, A(0), KK_SIZE) { kk_finalizeState_FumiHit(GM_PASS); }
GM_HLE_INT(fn_800ACD70, A(0), KK_SIZE) { kk_executeState_FumiHit(GM_PASS); }
GM_HLE_INT(fn_800ACF20, A(0), KK_SIZE) { kk_initializeState_FireHit(GM_PASS); }
GM_HLE_INT(fn_800ACFF0, A(0), KK_SIZE) { kk_finalizeState_FireHit(GM_PASS); }
GM_HLE_INT(fn_800AD000, A(0), KK_SIZE) { kk_executeState_FireHit(GM_PASS); }
GM_HLE_INT(fn_800AD090, A(0), KK_SIZE) { kk_initializeState_StarHit(GM_PASS); }
GM_HLE_INT(fn_800AD150, A(0), KK_SIZE) { kk_finalizeState_StarHit(GM_PASS); }
GM_HLE_INT(fn_800AD160, A(0), KK_SIZE) { kk_executeState_StarHit(GM_PASS); }
GM_HLE_INT(fn_800AD1E0, A(0), KK_SIZE) { kk_initializeState_QuakeHit(GM_PASS); }
GM_HLE_INT(fn_800AD230, A(0), KK_SIZE) { kk_finalizeState_QuakeHit(GM_PASS); }
GM_HLE_INT(fn_800AD240, A(0), KK_SIZE) { kk_executeState_QuakeHit(GM_PASS); }
GM_HLE_INT(fn_800AD250, A(0), KK_SIZE) { kk_initializeState_SlideHit(GM_PASS); }
GM_HLE_INT(fn_800AD310, A(0), KK_SIZE) { kk_finalizeState_SlideHit(GM_PASS); }
GM_HLE_INT(fn_800AD320, A(0), KK_SIZE) { kk_executeState_SlideHit(GM_PASS); }
GM_HLE_INT(fn_800AD3A0, A(0), KK_SIZE) { kk_initializeState_ShellHit(GM_PASS); }
GM_HLE_INT(fn_800AD460, A(0), KK_SIZE) { kk_finalizeState_ShellHit(GM_PASS); }
GM_HLE_INT(fn_800AD470, A(0), KK_SIZE) { kk_executeState_ShellHit(GM_PASS); }
GM_HLE_INT(fn_800AD4F0, A(0), KK_SIZE) { kk_initializeState_ShellAtk_St(GM_PASS); }
GM_HLE_INT(fn_800AD6F0, A(0), KK_SIZE) { kk_shellInSE(GM_PASS); }
GM_HLE_INT(fn_800AD710, A(0), KK_SIZE) { kk_finalizeState_ShellAtk_St(GM_PASS); }
GM_HLE_INT(fn_800AD720, A(0), KK_SIZE) { kk_executeState_ShellAtk_St(GM_PASS); }
GM_HLE_INT(fn_800AD990, A(0), KK_SIZE) { kk_shellRollSE(GM_PASS); }
GM_HLE_INT(fn_800AD9B0, A(0), KK_SIZE) { kk_shellLandSE(GM_PASS); }
GM_HLE_INT(fn_800AD9D0, A(0), KK_SIZE) { kk_initializeState_ShellAtk(GM_PASS); }
GM_HLE_INT(dGeomEnable, A(0), KK_SIZE) { kk_finalizeState_ShellAtk(GM_PASS); }
GM_HLE_INT(fn_800ADB00, A(0), KK_SIZE) { kk_executeState_ShellAtk(GM_PASS); }
GM_HLE_INT(fn_800ADCE0, A(0), KK_SIZE) { kk_initializeState_ShellOut(GM_PASS); }
GM_HLE_INT(fn_800ADE20, A(0), KK_SIZE) { kk_shellOutSE(GM_PASS); }
GM_HLE_INT(fn_800ADE40, A(0), KK_SIZE) { kk_finalizeState_ShellOut(GM_PASS); }
GM_HLE_INT(fn_800ADE50, A(0), KK_SIZE) { kk_executeState_ShellOut(GM_PASS); }
GM_HLE_INT(fn_800ADFE0, A(0), KK_SIZE) { kk_isShellOutFrame(GM_PASS); }
GM_HLE_INT(fn_800ADFF0, A(0), KK_SIZE) { kk_shellOutEvent(GM_PASS); }
GM_HLE_INT(fn_800AE000, A(0), KK_SIZE) { kk_bodyOutFrame(GM_PASS); }
GM_HLE_INT(fn_800AE010, A(0), KK_SIZE) { kk_shellOffFrame(GM_PASS); }
GM_HLE_INT(fn_800AE020, A(0), KK_SIZE) { kk_initializeState_DieFumi_St(GM_PASS); }
GM_HLE_INT(fn_800AE120, A(0), KK_SIZE) { kk_finalizeState_DieFumi_St(GM_PASS); }
GM_HLE_INT(fn_800AE130, A(0), KK_SIZE) { kk_executeState_DieFumi_St(GM_PASS); }
GM_HLE_INT(fn_800AE2D0, A(0), KK_SIZE) { kk_initializeState_DieFire(GM_PASS); }
GM_HLE_INT(fn_800AE310, A(0), KK_SIZE) { kk_finalizeState_DieFire(GM_PASS); }
GM_HLE_INT(fn_800AE320, A(0), KK_SIZE) { kk_executeState_DieFire(GM_PASS); }
GM_HLE_INT(fn_800AE370, A(0), KK_SIZE) { kk_initializeState_DieShell(GM_PASS); }
GM_HLE_INT(fn_800AE3B0, A(0), KK_SIZE) { kk_finalizeState_DieShell(GM_PASS); }
GM_HLE_INT(fn_800AE3C0, A(0), KK_SIZE) { kk_executeState_DieShell(GM_PASS); }
GM_HLE_INT(fn_800AE410, A(0), KK_SIZE) { kk_dieShellEffect(GM_PASS); }
GM_HLE_INT(fn_800AE420, A(0), KK_SIZE) { kk_initializeState_DemoWait(GM_PASS); }
GM_HLE_INT(fn_800AE500, A(0), KK_SIZE) { kk_finalizeState_DemoWait(GM_PASS); }
GM_HLE_INT(fn_800AE510, A(0), KK_SIZE) { kk_executeState_DemoWait(GM_PASS); }
GM_HLE_INT(fn_800AE580, A(0), KK_SIZE) { kk_initializeState_DemoAwake(GM_PASS); }
GM_HLE_INT(fn_800AE660, A(0), KK_SIZE) { kk_finalizeState_DemoAwake(GM_PASS); }
GM_HLE_INT(fn_800AE670, A(0), KK_SIZE) { kk_executeState_DemoAwake(GM_PASS); }
GM_HLE_INT(fn_800AE740, A(0), KK_SIZE) { kk_demoAwake(GM_PASS); }
GM_HLE_INT(fn_800AE750, A(0), KK_SIZE) { kk_initializeState_DemoAwake_Wait(GM_PASS); }
GM_HLE_INT(fn_800AE820, A(0), KK_SIZE) { kk_finalizeState_DemoAwake_Wait(GM_PASS); }
GM_HLE_INT(fn_800AE830, A(0), KK_SIZE) { kk_executeState_DemoAwake_Wait(GM_PASS); }
GM_HLE_INT(fn_800AE8B0, A(0), KK_SIZE) { kk_initializeState_DemoIkaku(GM_PASS); }
GM_HLE_INT(fn_800AE990, A(0), KK_SIZE) { kk_finalizeState_DemoIkaku(GM_PASS); }
GM_HLE_INT(fn_800AE9A0, A(0), KK_SIZE) { kk_executeState_DemoIkaku(GM_PASS); }
GM_HLE_INT(fn_800AEA80, A(0), KK_SIZE) { kk_demoIkaku(GM_PASS); }
GM_HLE_INT(fn_800AEA90, A(0), KK_SIZE) { kk_ikakuEffect(GM_PASS); }
GM_HLE_INT(fn_800AEAA0, A(0), KK_SIZE) { kk_initializeState_DemoIkaku_Wait(GM_PASS); }
GM_HLE_INT(fn_800AEB70, A(0), KK_SIZE) { kk_finalizeState_DemoIkaku_Wait(GM_PASS); }
GM_HLE_INT(fn_800AEB80, A(0), KK_SIZE) { kk_executeState_DemoIkaku_Wait(GM_PASS); }
GM_HLE_INT(fn_800AEC00, A(0), KK_SIZE) { kk_initializeState_DemoEscape_St(GM_PASS); }
GM_HLE_INT(fn_800AEC10, A(0), KK_SIZE) { kk_finalizeState_DemoEscape_St(GM_PASS); }
GM_HLE_INT(fn_800AEC20, A(0), KK_SIZE) { kk_executeState_DemoEscape_St(GM_PASS); }
GM_HLE_INT(fn_800AEC30, A(0), KK_SIZE) { kk_setBattleReady(GM_PASS); }
GM_HLE_INT(fn_800AEC90, A(0), KK_SIZE) { kk_tenmetsuFin(GM_PASS); }
GM_HLE_INT(fn_800AECC0, A(0), KK_SIZE) { kk_tenmetsuProc(GM_PASS); }
GM_HLE_INT(fn_800AECD0, A(0), KK_SIZE) { kk_bodyInFrame(GM_PASS); }
GM_HLE_INT(fn_800AECE0, A(0), KK_SIZE) { kk_shellInFrame(GM_PASS); }
GM_HLE_INT(GXGetTexObjWrapT, A(0), KK_SIZE) { kk_isStarInvalid(GM_PASS); }
GM_HLE_INT(fn_800AED00, A(0), KK_SIZE) { kk_isFireInvalid(GM_PASS); }
GM_HLE_INT(fn_800AED10, A(0), KK_SIZE) { kk_isFumiInvalid(GM_PASS); }
GM_HLE_INT(fn_800AED20, 0, 0) { kk_getLookatPos(GM_PASS); }
GM_HLE_INT(fn_800AED40, 0, 0) { kk_sinit(GM_PASS); }
GM_HLE_INT(fn_800B9050, 0, 0) { ik_create(GM_PASS); }
GM_HLE_INT(fn_800B90C0, 0, 0) { ik_createLinks(GM_PASS); }
GM_HLE_INT(fn_800B9120, 0, 0) { kkt_hook_iggy(GM_PASS); ik_execute(GM_PASS); }
GM_HLE_INT(fn_800B9170, 0, 0) { ik_calc(GM_PASS); }
GM_HLE_INT(fn_800B91D0, 0, 0) { ik_draw(GM_PASS); }
GM_HLE_INT(fn_800B9230, 0, 0) { ik_remove(GM_PASS); }
GM_HLE_INT(fn_800B9300, 0, 0) { ik_newLinks(GM_PASS); }
GM_HLE_INT(fn_800B94C0, 0, 0) { ik_createMdl(GM_PASS); }
GM_HLE_INT(fn_800B9530, 0, 0) { ik_setAngle(GM_PASS); }
GM_HLE_INT(fn_800B9570, 0, 0) { ik_length(GM_PASS); }
GM_HLE_INT(fn_800B95B0, 0, 0) { ik_setMode(GM_PASS); }
GM_HLE_INT(fn_800B95E0, 0, 0) { ik_pullRate(GM_PASS); }
GM_HLE_INT(fn_800B96A0, 0, 0) { ik_slack(GM_PASS); }
GM_HLE_INT(fn_800B9A90, 0, 0) { ik_follow(GM_PASS); }
GM_HLE_INT(fn_800B9E40, 0, 0) { ik_straight(GM_PASS); }
GM_HLE_INT(fn_800B9FC0, 0, 0) { ik_trail(GM_PASS); }
GM_HLE_INT(fn_800BA220, 0, 0) { ik_initializeState_Ready(GM_PASS); }
GM_HLE_INT(fn_800BA230, 0, 0) { ik_finalizeState_Ready(GM_PASS); }
GM_HLE_INT(fn_800BA240, 0, 0) { ik_executeState_Ready(GM_PASS); }
GM_HLE_INT(fn_800BA2C0, 0, 0) { ik_initializeState_Normal(GM_PASS); }
GM_HLE_INT(fn_800BA2D0, 0, 0) { ik_finalizeState_Normal(GM_PASS); }
GM_HLE_INT(fn_800BA2E0, 0, 0) { ik_executeState_Normal(GM_PASS); }
GM_HLE_INT(fn_800BA350, 0, 0) { ik_initializeState_Tight(GM_PASS); }
GM_HLE_INT(fn_800BA360, 0, 0) { ik_finalizeState_Tight(GM_PASS); }
GM_HLE_INT(fn_800BA370, 0, 0) { ik_executeState_Tight(GM_PASS); }
GM_HLE_INT(fn_800BA380, 0, 0) { ik_initializeState_Release(GM_PASS); }
GM_HLE_INT(fn_800BA390, 0, 0) { ik_finalizeState_Release(GM_PASS); }
GM_HLE_INT(fn_800BA3A0, 0, 0) { ik_executeState_Release(GM_PASS); }
GM_HLE_INT(fn_800BA3B0, 0, 0) { ik_initializeState_Collapse(GM_PASS); }
GM_HLE_INT(fn_800BA470, 0, 0) { ik_finalizeState_Collapse(GM_PASS); }
GM_HLE_INT(fn_800BA480, 0, 0) { ik_executeState_Collapse(GM_PASS); }
GM_HLE_INT(fn_800BA520, 0, 0) { ik_initializeState_Dead(GM_PASS); }
GM_HLE_INT(fn_800BA530, 0, 0) { ik_finalizeState_Dead(GM_PASS); }
GM_HLE_INT(fn_800BA540, 0, 0) { ik_executeState_Dead(GM_PASS); }
GM_HLE_INT(fn_800BA5E0, 0, 0) { ik_sinit(GM_PASS); }
GM_HLE_INT(fn_800E8300, 0, 0) { kc_v3_zero(GM_PASS); }
GM_HLE_INT(fn_800E8320, 0, 0) { kc_key_ctor(GM_PASS); }
GM_HLE_INT(fn_800E8340, 0, 0) { kc_key7_ctor(GM_PASS); }
GM_HLE_INT(fn_800E8370, 0, 0) { kc_int(GM_PASS); }
GM_HLE_INT(fn_800E85A0, 0, 0) { kc_float(GM_PASS); }
GM_HLE_INT(fn_800E8770, 0, 0) { kc_vec(GM_PASS); }
GM_HLE_INT(fn_800E8B30, 0, 0) { wk_create(GM_PASS); }
GM_HLE_INT(fn_800E8BA0, 0, 0) { wk_createLinks(GM_PASS); }
GM_HLE_INT(fn_800E8C00, 0, 0) { kkt_hook_chain(GM_PASS); wk_execute(GM_PASS); }
GM_HLE_INT(fn_800E8C50, 0, 0) { wk_draw(GM_PASS); }
GM_HLE_INT(fn_800E8CC0, 0, 0) { wk_calcLinks(GM_PASS); }
GM_HLE_INT(fn_800E8D30, 0, 0) { wk_remove(GM_PASS); }
GM_HLE_INT(fn_800E8DC0, 0, 0) { wk_newLinks(GM_PASS); }
GM_HLE_INT(fn_800E8E90, 0, 0) { wk_createMdl(GM_PASS); }
GM_HLE_INT(fn_800E8F10, 0, 0) { wk_setAngle(GM_PASS); }
GM_HLE_INT(fn_800E9020, 0, 0) { wk_length(GM_PASS); }
GM_HLE_INT(fn_800E9060, 0, 0) { wk_pullRate(GM_PASS); }
GM_HLE_INT(fn_800E9130, 0, 0) { wk_slack(GM_PASS); }
GM_HLE_INT(fn_800E9540, 0, 0) { wk_follow(GM_PASS); }
GM_HLE_INT(fn_800E98F0, 0, 0) { wk_straight(GM_PASS); }
GM_HLE_INT(fn_800E9A80, 0, 0) { wk_trail(GM_PASS); }
GM_HLE_INT(fn_800E9CF0, 0, 0) { wk_initializeState_Ready(GM_PASS); }
GM_HLE_INT(fn_800E9D00, 0, 0) { wk_finalizeState_Ready(GM_PASS); }
GM_HLE_INT(fn_800E9D10, 0, 0) { wk_executeState_Ready(GM_PASS); }
GM_HLE_INT(fn_800E9D90, 0, 0) { wk_initializeState_Normal(GM_PASS); }
GM_HLE_INT(fn_800E9DA0, 0, 0) { wk_finalizeState_Normal(GM_PASS); }
GM_HLE_INT(fn_800E9DB0, 0, 0) { wk_executeState_Normal(GM_PASS); }
GM_HLE_INT(fn_800E9DC0, 0, 0) { wk_initializeState_Tight(GM_PASS); }
GM_HLE_INT(fn_800E9DD0, 0, 0) { wk_finalizeState_Tight(GM_PASS); }
GM_HLE_INT(fn_800E9DE0, 0, 0) { wk_executeState_Tight(GM_PASS); }
GM_HLE_INT(fn_800E9DF0, 0, 0) { wk_initializeState_Release(GM_PASS); }
GM_HLE_INT(fn_800E9E00, 0, 0) { wk_finalizeState_Release(GM_PASS); }
GM_HLE_INT(fn_800E9E10, 0, 0) { wk_executeState_Release(GM_PASS); }
GM_HLE_INT(fn_800E9E20, 0, 0) { wk_initializeState_Collapse(GM_PASS); }
GM_HLE_INT(fn_800E9EE0, 0, 0) { wk_finalizeState_Collapse(GM_PASS); }
GM_HLE_INT(fn_800E9EF0, 0, 0) { wk_executeState_Collapse(GM_PASS); }
GM_HLE_INT(fn_800E9FA0, 0, 0) { wk_initializeState_Dead(GM_PASS); }
GM_HLE_INT(fn_800E9FB0, 0, 0) { wk_finalizeState_Dead(GM_PASS); }
GM_HLE_INT(fn_800E9FC0, 0, 0) { wk_executeState_Dead(GM_PASS); }
GM_HLE_INT(fn_800EA060, 0, 0) { wk_sinit(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=koopa)
   57 functions that work on their object alone: over a scratch memory filled with random words, with a boss,
   a collider, the two chains of links, their owner and a track of keys in it, compared, and put back. Runs
   once, from a Koopaling's preExecute or a chain chomp's chain, whichever comes first. */
#define KKT_SCRATCH         0x80380000u         /* (as the other self-tests): the boss */
#define KKT_SIZE            0x2800
#define KKT_P               (KKT_SCRATCH + 0x0C00)      /* what a pointer argument points at */
#define KKT_CC              (KKT_SCRATCH + 0x0C80)      /* a collider */
#define KKT_IK              (KKT_SCRATCH + 0x0D00)      /* dIggyWanKusari_c */
#define KKT_WK              (KKT_SCRATCH + 0x0D80)      /* dWanKusari_c */
#define KKT_TRACK           (KKT_SCRATCH + 0x0E00)      /* a track, of integers */
#define KKT_TRACK_F         (KKT_SCRATCH + 0x0E80)      /* a track, of numbers */
#define KKT_TRACK_V         (KKT_SCRATCH + 0x0E40)      /* a track, of vectors */
#define KKT_OWNER           (KKT_SCRATCH + 0x1000)      /* the chain chomp */
#define KKT_LINKS           (KKT_SCRATCH + 0x1800)      /* the links, KKT_LINK_SIZE each */
#define KKT_LINK_SIZE       0x90
#define KKT_MAX_LINKS       12
#define KKT_KEYS            (KKT_SCRATCH + 0x2000)      /* the keys, KKT_KEY_SIZE each */
#define KKT_KEYS_F          (KKT_SCRATCH + 0x2200)      /* ... of the track of numbers, */
#define KKT_KEYS_V          (KKT_SCRATCH + 0x2400)      /* ... of vectors (apart: an integer read as a number can be a NaN) */
#define KKT_KEY_SIZE        0x40
#define KKT_MAX_KEYS        8
#define KKT_ROUNDS          400
#define KKT_INF             0x7F800000u         /* an f32's exponent, infinity and the NaNs */
#define KKT_NAN_OFF         0x40000000u
static const gm_test_t kkt_tests[] = {
    GM_TEST(fn_800A8D70, 0, ""), GM_TEST(fn_800A8D80, 0, ""), GM_TEST(fn_800A8FA0, 0, "!PO"), GM_TEST(fn_800A9070, 0, "!P"),
    GM_TEST(fn_800A9F60, 0, ""), GM_TEST(fn_800AA080, 0, ""), GM_TEST(fn_800AA150, 0, ""), GM_TEST(fn_800AA5D0, 0, ""),
    GM_TEST(fn_800AA690, 0, ""), GM_TEST(fn_800AA730, 0, ""), GM_TEST(fn_800AA740, 0, ""), GM_TEST(fn_800AA750, 0, ""),
    GM_TEST(fn_800AA760, 0, ""), GM_TEST(fn_800AA7F0, 0, ""), GM_TEST(fn_800AAB70, 0, ""), GM_TEST(fn_800AB6F0, 0, ""),
    GM_TEST(fn_800AB7B0, 0, ""), GM_TEST(fn_800AB860, 0, ""), GM_TEST(fn_800AC770, 0, ""), GM_TEST(fn_800AC780, 0, ""),
    GM_TEST(fn_800AC790, 0, ""), GM_TEST(fn_800ACAE0, 0, ""), GM_TEST(fn_800ACC00, 0, ""), GM_TEST(fn_800ACC10, 0, ""),
    GM_TEST(fn_800ACD30, 0, "!P"), GM_TEST(fn_800ACD50, 0, ""), GM_TEST(fn_800AD9D0, 0, ""), GM_TEST(fn_800ADFE0, 0, ""),
    GM_TEST(fn_800AE000, 0, ""), GM_TEST(fn_800AE010, 0, ""), GM_TEST(fn_800AECD0, 0, ""), GM_TEST(fn_800AECE0, 0, ""),
    GM_TEST(GXGetTexObjWrapT, 0, ""), GM_TEST(fn_800AED00, 0, ""), GM_TEST(fn_800AED10, 0, ""),
    GM_TEST(fn_800AED20, 0, "!PO"), GM_TEST(fn_800B9530, 0, "!I"), GM_TEST(fn_800B9570, 0, "!I"),
    GM_TEST(fn_800B95B0, 0, "!Ib"), GM_TEST(fn_800B95E0, 0, "!I"), GM_TEST(fn_800B96A0, 0, "!I"),
    GM_TEST(fn_800B9A90, 0, "!I"), GM_TEST(fn_800B9E40, 0, "!I"), GM_TEST(fn_800B9FC0, 0, "!I"),
    GM_TEST(fn_800E8F10, 0, "!W"), GM_TEST(fn_800E9020, 0, "!W"), GM_TEST(fn_800E9060, 0, "!W"),
    GM_TEST(fn_800E9130, 0, "!W"), GM_TEST(fn_800E9540, 0, "!W"), GM_TEST(fn_800E98F0, 0, "!W"),
    GM_TEST(fn_800E9A80, 0, "!W"), GM_TEST(fn_800E8300, 0, "!P"), GM_TEST(fn_800E8320, 0, "!P"),
    GM_TEST(fn_800E8340, 0, "!P"), GM_TEST(fn_800E8370, 0, "!T"), GM_TEST(fn_800E85A0, 0, "!F"),
    GM_TEST(fn_800E8770, 0, "!PV"),
};
static float kkt_f(int range) { return ((float)(gm_rand() % (uint32_t)(range * 32)) - (float)(range * 16)) / 16.0f; }
static void kkt_randomize(GM_CTX, int round) {
    for (uint32_t a = 0; a < KKT_SIZE; a += 4) {
        const uint32_t r = gm_rand();
        if (r % 4 == 0) { const uint32_t v = gm_rand(); gm_set_u32(KKT_SCRATCH + a, (v & KKT_INF) == KKT_INF ? v ^ KKT_NAN_OFF : v); }     /* (no NaN: its bits depend on the compiler) */
        else if (r % 4 == 1) gm_set_u32(KKT_SCRATCH + a, gm_rand() % 4);
        else gm_set_f32(KKT_SCRATCH + a, kkt_f(128));
    }
    gm_set_u16(KKT_SCRATCH + KK_PROFILE, (uint16_t)(PROF_KAMECK + gm_rand() % (PROF_CASTLE_LUDWIG + 2 - PROF_KAMECK)));    /* (the profile number) */
    gm_set_u32(KKT_CC + CC_OWNER, KKT_SCRATCH);
    /* the links, for both kinds of chain (each has its own place for the next one) */
    const uint32_t n = 1 + gm_rand() % KKT_MAX_LINKS, na = gm_rand() % (n + 1);
    gm_set_u32(KKT_IK + IK_NUM, n); gm_set_u32(KKT_IK + IK_FIRST, KKT_LINKS); gm_set_u32(KKT_IK + IK_OWNER, KKT_OWNER);
    gm_set_u32(KKT_WK + WK_NUM_A, na); gm_set_u32(KKT_WK + WK_NUM_B, n - na); gm_set_u32(KKT_WK + WK_FIRST, KKT_LINKS); gm_set_u32(KKT_WK + WK_OWNER, KKT_OWNER);
    const float x = kkt_f(512), y = kkt_f(512);
    const int io[] = { IO_PULL, IO_STAKE, IO_WAN, WO_PULL, WO_STAKE, WO_WAN };       /* (the stake no further than the chain reaches, mostly) */
    for (int k = 0; k < 6; k++) { gm_set_f32(KKT_OWNER + io[k], x + kkt_f(round % 4 ? 48 : 8)); gm_set_f32(KKT_OWNER + io[k] + 4, y + kkt_f(round % 4 ? 24 : 8)); gm_set_f32(KKT_OWNER + io[k] + 8, 100.0f); }
    gm_set_f32(KKT_OWNER + IO_GROUND_Y, y - (float)(gm_rand() % 32));
    for (uint32_t k = 0; k < KKT_MAX_LINKS; k++) {
        const gptr l = KKT_LINKS + k * KKT_LINK_SIZE, next = KKT_LINKS + (k + 1) % KKT_MAX_LINKS * KKT_LINK_SIZE;
        gm_set_u32(l + IL_NEXT, next); gm_set_u32(l + WL_NEXT, next);
        const int ends[] = { IL_END_A, IL_END_B, WL_END_A, WL_END_B };
        for (int e = 0; e < 4; e++) { gm_set_f32(l + ends[e], x + kkt_f(32)); gm_set_f32(l + ends[e] + 4, y + kkt_f(32)); gm_set_f32(l + ends[e] + 8, 100.0f); }
    }
    /* the keys, in the order of their times */
    const uint32_t keys = 1 + gm_rand() % KKT_MAX_KEYS;
    float t = kkt_f(16);
    const gptr tracks[] = { KKT_TRACK, KKT_TRACK_F, KKT_TRACK_V }, firsts[] = { KKT_KEYS, KKT_KEYS_F, KKT_KEYS_V };
    for (int k = 0; k < 3; k++) { const gptr first = firsts[k]; gm_set_u32(tracks[k] + KL_FIRST, first); gm_set_u32(tracks[k] + KL_LAST, first + (keys - 1) * KKT_KEY_SIZE); gm_set_u32(tracks[k] + KL_COUNT, keys); }
    for (uint32_t k = 0; k < KKT_MAX_KEYS; k++) {
        for (int f = 0; f < 3; f++) {
            const gptr key = firsts[f] + k * KKT_KEY_SIZE;
            for (int w = 0; w < KKT_KEY_SIZE; w += 4) gm_set_f32(key + w, kkt_f(64));
            if (f == 0 && round % 2) { gm_set_u32(key + KN_VALUE, gm_rand() % 2000 - 1000); gm_set_u32(key + KN_SLOPE, gm_rand() % 64 - 32); }
            gm_set_u32(key + KN_NEXT, firsts[f] + (k + 1) % KKT_MAX_KEYS * KKT_KEY_SIZE);
            gm_set_f32(key + (f == 2 ? KV_TIME : KN_TIME), t);
        }
        t += (float)(1 + gm_rand() % 64) / 4.0f;
    }
    ctx->f[1].d = ctx->ps1[1] = gm_rand() % 8 == 0 ? gm_f32(KKT_KEYS + gm_rand() % keys * KKT_KEY_SIZE + KN_TIME) : gm_f32(KKT_KEYS + KN_TIME) + (double)kkt_f(64);
}
static uint32_t kkt_arg(char k) {
    switch (k) {
    case 'P': return KKT_P;
    case 'O': return KKT_SCRATCH;
    case 'C': return KKT_CC;
    case 'I': return KKT_IK;
    case 'W': return KKT_WK;
    case 'T': return KKT_TRACK;
    case 'F': return KKT_TRACK_F;
    case 'V': return KKT_TRACK_V;
    }
    return 0xDEADBEEFu;
}

/* ================================================================== the directed test (RT_TEST_KOOPA, inert without it)
   RT_TEST_KOOPA="<frame>:<what>[:<n>][;...]": to the Koopaling (or Kamek) of the course, once the game has shown
   <frame> frames, what no input reaches by itself. It runs from the preExecute of the Koopaling and the
   execute of the chains: leave fn_800A8C60, fn_800E8C00 and fn_800B9120 out of an orig: list. <what>:
     state <n>    its state n, in the order of KK_STATES (0 Jump_St ... 27 DemoEscape_St)
     set <n>      a hit by player 1: kkt_sets n (0-4 a stomp, fire, the star, a quake, a shell; 5-9 the same as the last hit)
     hit <n>      its collision callback n with player 1's collider (KKT_HITCHECK + 4 n: 0 the touch, 2 the star,
                  8 a hip attack, 14 a fireball)
     guard <n>    player 1 takes no damage for n frames (the time after a hit), so that a fight lasts
     chain <n>    the first chain chomp's chain: its state n (0 Ready, Normal, Tight, Release, Collapse, 5 Dead)
     iggy <n>     ... that of Iggy's chain chomp */
#include <stdio.h>
#define KKT_GET_PLAYER      0x8005F900u         /* daPyMng_c::getPlayer(i) */
#define KKT_HITCHECK        248                 /* dEn_c's Normal_VsPlHitCheck, then VsYoshi, hitCallback_Star, ... _Fire (slots) */
#define KKT_HITCHECKS       15
#define KKT_STATE_SIZE      64                  /* a StateID's registration */
#define KKT_STATES          28
#define KKT_STATE_ID        12
#define KKT_CHAIN_STATE_ID  16
#define KKT_CHAIN_STATES    6
#define KKT_EN_CC           328                 /* dEn_c's collider */
#define KKT_MAX             64
#define PL_DAMAGE_INVULN    4212                /* dAcPy_c: frames without damage after a hit */
static const int kkt_sets[] = {
    VT_KK_SET_FUMI_DAMAGE, VT_KK_SET_FIRE_DAMAGE, VT_KK_SET_STAR_DAMAGE, VT_KK_SET_QUAKE_DAMAGE, VT_KK_SET_SHELL_DAMAGE, VT_KK_SET_FUMI_DEAD, VT_KK_SET_FIRE_DEAD, VT_KK_SET_STAR_DEAD, VT_KK_SET_QUAKE_DEAD, VT_KK_SET_SHELL_DEAD };
enum { KKT_STATE, KKT_SET, KKT_HIT, KKT_GUARD, KKT_CHAIN, KKT_IGGY, KKT_KINDS };
typedef struct { unsigned long long frame; int what; uint32_t n; int done; } kkt_action_t;
static void kkt_run(GM_CTX, const kkt_action_t *a, gptr self, gptr pl) {
    if (a->what == KKT_CHAIN || a->what == KKT_IGGY) {
        const int iggy = a->what == KKT_IGGY;
        const gptr mng = self + (iggy ? IK_STATE_MNG : WK_STATE_MNG);
        rt_gcall(ctx, base, gm_u32(gm_u32(mng) + VT_SM_CHANGE_STATE), 2, mng, (iggy ? IK_STATES : WK_STATES) + a->n % KKT_CHAIN_STATES * KKT_STATE_SIZE + KKT_CHAIN_STATE_ID);
        return;
    }
    const gptr vt = gm_u32(self + KK_VTABLE);
    switch (a->what) {
    case KKT_STATE: rt_gcall(ctx, base, gm_u32(vt + VT_KK_CHANGE_STATE), 3, self, KK_STATES + a->n % KKT_STATES * KKT_STATE_SIZE + KKT_STATE_ID, 0); break;
    case KKT_SET:   rt_gcall(ctx, base, gm_u32(vt + kkt_sets[a->n % 10]), 2, self, pl); break;
    case KKT_GUARD: gm_set_u32(pl + PL_DAMAGE_INVULN, a->n); break;
    case KKT_HIT:   rt_gcall(ctx, base, gm_u32(vt + KKT_HITCHECK + 4 * (a->n % KKT_HITCHECKS)), 3, self, self + KKT_EN_CC, pl + KKT_EN_CC); break;
    }
}
/* from: the kind of object that runs it (KKT_STATE a Koopaling, KKT_CHAIN, KKT_IGGY) */
static void kkt_directed(GM_CTX, gptr self, int from) {
    static const char *const names[KKT_KINDS] = { "state", "set", "hit", "guard", "chain", "iggy" };
    static kkt_action_t t[KKT_MAX];
    static int n = -1;
    if (n < 0) {
        n = 0;
        const char *e = getenv("RT_TEST_KOOPA");
        while (e && *e && n < KKT_MAX) {
            char what[16] = ""; kkt_action_t *a = &t[n]; memset(a, 0, sizeof *a);
            if (sscanf(e, "%llu:%15[a-z]:%u", &a->frame, what, &a->n) >= 2)
                for (int k = 0; k < KKT_KINDS; k++) if (!strcmp(what, names[k])) { a->what = k; n++; break; }
            e = strchr(e, ';');
            if (e) e++;
        }
    }
    for (int i = 0; i < n; i++) {
        kkt_action_t *a = &t[i];
        if (a->done || (a->what < KKT_CHAIN ? KKT_STATE : a->what) != from || g_frames_presented < a->frame) continue;
        const gptr pl = rt_gcall(ctx, base, KKT_GET_PLAYER, 1, 0);
        if (!pl) continue;
        a->done = 1;
        rt_log("test", "RT_TEST_KOOPA: %s %u", names[a->what], a->n);
        kkt_run(GM_PASS, a, self, pl);
    }
}
static void kkt_both(GM_CTX, int from) {
    static int tested, off = -1;
    if (off < 0) off = !getenv("RT_TEST_KOOPA") && !gm_selftest_wanted("koopa");
    if (off) return;
    const ppc_context keep = *ctx;
    if (!tested) {
        tested = 1;
        const gptr r[] = { KKT_SCRATCH, KKT_SIZE };
        const gm_selftest_t t = { "koopa", kkt_tests, (int)(sizeof kkt_tests / sizeof *kkt_tests), KKT_ROUNDS, r, 1, kkt_randomize, kkt_arg };
        if (gm_selftest_wanted("koopa")) gm_selftest(GM_PASS, &t);
        *ctx = keep;
    }
    kkt_directed(GM_PASS, R(3), from);
    *ctx = keep;
}
static void kkt_hook(GM_CTX)       { kkt_both(GM_PASS, KKT_STATE); }
static void kkt_hook_chain(GM_CTX) { kkt_both(GM_PASS, KKT_CHAIN); }
static void kkt_hook_iggy(GM_CTX)  { kkt_both(GM_PASS, KKT_IGGY); }
