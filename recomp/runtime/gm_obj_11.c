/* gm_obj_11.c - d_basesNP's stage-object units (linked 0x8084E8D0-0x8085CD2F), the profiles built
 * at 0x8084E8D0-0x8085BDD0: daLiftTorideRoll_c (LIFT_TORIDE_ROLL), daWakilift_c (AC_WAKILIFT),
 * daWakiliftStep_c (AC_WAKILIFT_STEP), daLiftWaterWheel_c (AC_LIFT_WATERWHEEL), daEnLw_c
 * (EN_LIFT_WHEEL), daLiftZenHammer_c (LIFT_ZEN_HAMMER), daLiftZenKaitenKanaami_c
 * (LIFT_ZEN_KAITEN_KANAAMI), daLiftZenKaihei_c (LIFT_ZEN_KAIHEI), daLiftZenShiro_c
 * (LIFT_ZEN_SHIRO), daLiftZenShiroYogan_c (LIFT_ZEN_SHIRO_YOGAN), daLiftZenSuisya_c
 * (LIFT_ZEN_SUISYA), daLightBlock_c (AC_LIGHT_BLOCK), daLineKinokoBlock_c (LINE_KINOKO_BLOCK),
 * daLineSpinLift_c (LINE_SPIN_LIFT), daLineTrain_c (LINE_TRAIN), daCastleLudwigBlitz_c
 * (CASTLE_LUDWIG_BLITZ), daLudwigFire_c (CASTLE_LUDWIG_BLITZ_MGR): the game's own code (track B,
 * gm.h, docs/DECOMP.md; STOCK.md stage 6; HANDOFF_obj-11.md). Functions that were in gm_bs_bases.c
 * (the module's transliteration) or recompiled only moved here.
 *
 * Names: the classes' from the StateID names their static inits register, or made from their
 * profiles (daWakilift_c, daWakiliftStep_c, daLiftZenHammer_c, daLiftZenKaitenKanaami_c,
 * daLiftZenSuisya_c, daCastleLudwigBlitz_c); the virtuals by their vtable slots (fBase_c ..
 * dActor_c, NSMBW-Decomp's headers; dEn_c's from its d_enemy.hpp); the rest by use (a name whose
 * comment starts "probably" is a reading of its calls and fields, not of every branch; "not read
 * further" lists what a function calls and reads). Not here: the StateID template copies
 * (gm_state_ids.c).
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (no
 * PowerPC-branch gotos), then named. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other
 * natives. */
#include "gm_wm_actors.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define LTR_SIZE            1080        /* daLiftTorideRoll_c */
#define WA_SIZE             936         /* daWakilift_c */
#define WS_SIZE             1408        /* daWakiliftStep_c */
#define LW_SIZE             2256        /* daLiftWaterWheel_c */
#define ELW_SIZE            1912        /* daEnLw_c */
#define LZH_SIZE            1504        /* daLiftZenHammer_c */
#define LZKK_SIZE           1280        /* daLiftZenKaitenKanaami_c */
#define LZK_SIZE            1424        /* daLiftZenKaihei_c */
#define LZS_SIZE            1432        /* daLiftZenShiro_c */
#define LZSY_SIZE           1376        /* daLiftZenShiroYogan_c */
#define LI_SIZE             2192        /* daLiftZenSuisya_c */
#define LB_SIZE             1776        /* daLightBlock_c */
#define LKB_SIZE            1496        /* daLineKinokoBlock_c */
#define LSL_SIZE            1792        /* daLineSpinLift_c */
#define LT_SIZE             5016        /* daLineTrain_c */
#define CLB_SIZE            1784        /* daCastleLudwigBlitz_c */
#define CLBM_SIZE           960         /* daLudwigFire_c */
/* the fields (fBase_c's; the classes' layouts and state machines, by use) */
#define FB_PARAM            4           /* u32 fBase_c::mParam */
#define FB_PROF_NAME        8           /* u16 fBase_c::mProfName */
#define FB_VTABLE           96          /* (fBase_c's vtable pointer) */
#define AC_POS_X            172         /* dBaseActor_c: mVec3_c dBaseActor_c::mPos (x, y + 4, z + 8) (NSMBW-Decomp's member order) */
#define AC_POS_Y            176         /* dBaseActor_c: mPos.y (NSMBW-Decomp's member order) */
#define AC_POS_Z            180         /* dBaseActor_c: mPos.z (NSMBW-Decomp's member order) */
#define AC_LAST_POS_X       184         /* dBaseActor_c: mVec3_c mLastPos (NSMBW-Decomp's member order) */
#define AC_SCALE_X          220         /* dBaseActor_c: mVec3_c mScale (NSMBW-Decomp's member order) */
#define AC_SCALE_Y          224         /* dBaseActor_c: mScale.y (NSMBW-Decomp's member order) */
#define AC_SCALE_Z          228         /* dBaseActor_c: mScale.z (NSMBW-Decomp's member order) */
#define AC_SPEED_X          232         /* dBaseActor_c: mVec3_c mSpeed (NSMBW-Decomp's member order) */
#define AC_SPEED_Y          236         /* dBaseActor_c: mSpeed.y (NSMBW-Decomp's member order) */
#define AC_SPEED_Z          240         /* dBaseActor_c: mSpeed.z (NSMBW-Decomp's member order) */
#define AC_SPEED_MAX_X      244         /* dBaseActor_c: mVec3_c mSpeedMax (NSMBW-Decomp's member order) */
#define AC_SPEED_MAX_Y      248         /* dBaseActor_c: mSpeedMax.y (NSMBW-Decomp's member order) */
#define AC_ANGLE_X          256         /* dBaseActor_c: mAng3_c mAngle (s16 x, y + 2, z + 4) (NSMBW-Decomp's member order) */
#define AC_ANGLE_Y          258         /* dBaseActor_c: mAngle.y (NSMBW-Decomp's member order) */
#define AC_ANGLE_Z          260         /* dBaseActor_c: mAngle.z (NSMBW-Decomp's member order) */
#define AC_ACCEL_Y          276         /* dBaseActor_c: float mAccelY (NSMBW-Decomp's member order) */
#define AC_VISIBLE          292         /* dBaseActor_c: bool mVisible (NSMBW-Decomp's member order) */
/* the constants (r2), addresses and fields the bodies use */
#define CLBM_BSS_AA6C       0x8099AA6Cu /* (daLudwigFire_c's bss, by use) */
#define CLBM_BSS_C700       0x8099C700u /* (daLudwigFire_c's bss, by use) */
#define CLBM_DATA_C0F4      0x8096C0F4u /* (daLudwigFire_c's data, by use) */
#define CLBM_VTABLE         0x8096BE70u /* daLudwigFire_c's vtable */
#define CLB_DATA_5418       0x80965418u /* (daCastleLudwigBlitz_c's data, by use) */
#define CLB_PROFILE         0x8096BE58u /* the profile CASTLE_LUDWIG_BLITZ (its build first) and the unit's data after it */
#define CLB_VTABLE          0x8096BF48u /* daCastleLudwigBlitz_c's vtable */
#define DAPYMNG_C_MACTPLAYERINFO 0x80429CA8u /* daPyMng_c::mActPlayerInfo */
#define DAPYMNG_C_MNUM      0x80429CA0u /* daPyMng_c::mNum */
#define DAUDIO_G_PSNDOBJEMY 0x80429D5Cu /* dAudio::g_pSndObjEmy */
#define DAUDIO_G_PSNDOBJMAP 0x80429D60u /* dAudio::g_pSndObjMap */
#define DBG_CTR_C___CT      0x8007F7A0u /* dBg_ctr_c::__ct */
#define DBG_CTR_C___DT      0x8007F810u /* dBg_ctr_c::__dt */
#define DCIRCLELIGHTMASK_C___VT 0x80317860u /* dCircleLightMask_c::__vt */
#define DSTATEBASE_C_MNOSTATE 0x80377A04u /* dStateBase_c::mNoState */
#define D_80169CD0          0x80169CD0u /* (by use) */
#define D_80169D20          0x80169D20u /* (by use) */
#define D_8016A740          0x8016A740u /* (by use) */
#define D_8016A780          0x8016A780u /* (by use) */
#define D_80329518          0x80329518u /* (by use) */
#define D_80329578          0x80329578u /* (by use) */
#define D_803295D8          0x803295D8u /* (by use) */
#define D_80358104          0x80358104u /* (by use) */
#define D_80358E50          0x80358E50u /* (by use) */
#define D_803717E0          0x803717E0u /* (by use) */
#define D_80429D08          0x80429D08u /* (by use) */
#define D_80429D28          0x80429D28u /* (by use) */
#define D_8042A038          0x8042A038u /* (by use) */
#define D_8076F390          0x8076F390u /* (by use) */
#define D_8076F3D0          0x8076F3D0u /* (by use) */
#define D_8076F520          0x8076F520u /* (by use) */
#define D_807D6330          0x807D6330u /* (by use) */
#define D_807D6860          0x807D6860u /* (by use) */
#define D_80801F80          0x80801F80u /* (by use) */
#define D_808519C0          0x808519C0u /* (by use) */
#define D_80857150          0x80857150u /* (by use) */
#define D_8085C9E0          0x8085C9E0u /* (by use) */
#define ELW_BSS_C058        0x8099C058u /* (daEnLw_c's bss, by use) */
#define ELW_DATA_A468       0x8096A468u /* (daEnLw_c's data, by use) */
#define ELW_DATA_A5A8       0x8096A5A8u /* (daEnLw_c's data, by use) */
#define ELW_PROFILE         0x8096A450u /* the profile EN_LIFT_WHEEL (its build first) and the unit's data after it */
#define ELW_RO_92A0         0x809392A0u /* (daEnLw_c's rodata, by use) */
#define ELW_SID_MOVE        0x8099C068u /* daEnLw_c StateID_Move (sFStateID_c, its static init) */
#define ELW_VTABLE          0x8096A488u /* daEnLw_c's vtable */
#define FN_LI_552D0         0x808552D0u /* li_552d0 (a function pointer) */
#define FN_LT_595A0         0x808595A0u /* lt_595a0 (a function pointer) */
#define FN_LT_59620         0x80859620u /* lt_59620 (a function pointer) */
#define FN_LW_4F740         0x8084F740u /* lw_4f740 (a function pointer) */
#define FN_LW_4F790         0x8084F790u /* lw_4f790 (a function pointer) */
#define FN_LZH_51EB0        0x80851EB0u /* lzh_51eb0 (a function pointer) */
#define FN_LZKK_52220       0x80852220u /* lzkk_52220 (a function pointer) */
#define FN_LZK_52350        0x80852350u /* lzk_52350 (a function pointer) */
#define FN_LZK_523A0        0x808523A0u /* lzk_523a0 (a function pointer) */
#define FN_LZK_523F0        0x808523F0u /* lzk_523f0 (a function pointer) */
#define FN_LZK_52410        0x80852410u /* lzk_52410 (a function pointer) */
#define FN_LZSY_54380       0x80854380u /* lzsy_54380 (a function pointer) */
#define FN_LZSY_543E0       0x808543E0u /* lzsy_543e0 (a function pointer) */
#define FN_LZSY_54440       0x80854440u /* lzsy_54440 (a function pointer) */
#define FN_LZSY_544D0       0x808544D0u /* lzsy_544d0 (a function pointer) */
#define FN_LZSY_54500       0x80854500u /* lzsy_54500 (a function pointer) */
#define FN_LZSY_54530       0x80854530u /* lzsy_54530 (a function pointer) */
#define FN_LZS_531E0        0x808531E0u /* lzs_531e0 (a function pointer) */
#define FN_LZS_53240        0x80853240u /* lzs_53240 (a function pointer) */
#define FN_LZS_532A0        0x808532A0u /* lzs_532a0 (a function pointer) */
#define FN_LZS_53330        0x80853330u /* lzs_53330 (a function pointer) */
#define FN_LZS_53360        0x80853360u /* lzs_53360 (a function pointer) */
#define FN_LZS_53390        0x80853390u /* lzs_53390 (a function pointer) */
#define F_0                 0x80939260u /* 0f */
#define F_0_00390625        0x80939270u /* 0.00390625f */
#define F_0_00390625_92D8   0x809392D8u /* 0.00390625f */
#define F_0_00390625_95D4   0x809395D4u /* 0.00390625f */
#define F_0_00390625_9658   0x80939658u /* 0.00390625f */
#define F_0_125             0x809395C8u /* 0.125f */
#define F_0_25              0x8093927Cu /* 0.25f */
#define F_0_5               0x80939484u /* 0.5f */
#define F_0_5_960C          0x8093960Cu /* 0.5f */
#define F_0_9318            0x80939318u /* 0f */
#define F_0_9334            0x80939334u /* 0f */
#define F_0_93B0            0x809393B0u /* 0f */
#define F_0_93E8            0x809393E8u /* 0f */
#define F_0_944C            0x8093944Cu /* 0f */
#define F_0_9528            0x80939528u /* 0f */
#define F_0_95BC            0x809395BCu /* 0f */
#define F_0_965C            0x8093965Cu /* 0f */
#define F_1                 0x80939188u /* 1f */
#define F_1024              0x80939610u /* 1024f */
#define F_112               0x8093953Cu /* 112f */
#define F_12                0x809395CCu /* 12f */
#define F_128               0x80939190u /* 128f */
#define F_16384             0x809395C4u /* 16384f */
#define F_1_5               0x8042C1BCu /* 1.5f */
#define F_1_9280            0x80939280u /* 1f */
#define F_1_93B4            0x809393B4u /* 1f */
#define F_1_948C            0x8093948Cu /* 1f */
#define F_1_9560            0x80939560u /* 1f */
#define F_1_95B8            0x809395B8u /* 1f */
#define F_1_95D0            0x809395D0u /* 1f */
#define F_1_BB90            0x8042BB90u /* 1f */
#define F_2                 0x80939488u /* 2f */
#define F_20                0x809395D8u /* 20f */
#define F_24                0x80939278u /* 24f */
#define F_256               0x809393DCu /* 256f */
#define F_266               0x8096B26Cu /* 266f */
#define F_35                0x80939338u /* 35f */
#define F_384               0x8093931Cu /* 384f */
#define F_4                 0x80939660u /* 4f */
#define F_48                0x80939274u /* 48f */
#define F_64                0x80939194u /* 64f */
#define F_8                 0x80939264u /* 8f */
#define F_80                0x8042BB08u /* 80f */
#define F_80_93E0           0x809393E0u /* 80f */
#define F_8_9474            0x80939474u /* 8f */
#define F_8_952C            0x8093952Cu /* 8f */
#define F_8_B270            0x8096B270u /* 8f */
#define F_8_B7A8            0x8042B7A8u /* 8f */
#define F_96                0x809392DCu /* 96f */
#define F_M0_0625           0x8042C1B8u /* -0.0625f */
#define F_M0_0625_9564      0x80939564u /* -0.0625f */
#define F_M0_1875           0x80939494u /* -0.1875f */
#define F_M1                0x80939490u /* -1f */
#define F_M16384            0x809395C0u /* -16384f */
#define F_M1_5              0x8042C1C0u /* -1.5f */
#define F_M20               0x809395DCu /* -20f */
#define LB_BSS_C320         0x8099C320u /* (daLightBlock_c's bss, by use) */
#define LB_DATA_B274        0x8096B274u /* (daLightBlock_c's data, by use) */
#define LB_DATA_B290        0x8096B290u /* (daLightBlock_c's data, by use) */
#define LB_DATA_B6A0        0x8096B6A0u /* (daLightBlock_c's data, by use) */
#define LB_DATA_B6D4        0x8096B6D4u /* (daLightBlock_c's data, by use) */
#define LB_PROFILE          0x8096B260u /* the profile AC_LIGHT_BLOCK (its build first) and the unit's data after it */
#define LB_RO_9440          0x80939440u /* (daLightBlock_c's rodata, by use) */
#define LB_SID_CARRY        0x8099C370u /* daLightBlock_c StateID_Carry (sFStateID_c, its static init) */
#define LB_SID_DOWN         0x8099C3F0u /* daLightBlock_c StateID_Down (sFStateID_c, its static init) */
#define LB_SID_THROW        0x8099C3B0u /* daLightBlock_c StateID_Throw (sFStateID_c, its static init) */
#define LB_SID_WAIT         0x8099C330u /* daLightBlock_c StateID_Wait (sFStateID_c, its static init) */
#define LB_VTABLE           0x8096B2B8u /* daLightBlock_c's vtable */
#define LEVEL_EFFECT_VT     0x80329958u /* mEf::levelEffect_c's vtable */
#define LI_BSS_C2C0         0x8099C2C0u /* (daLiftZenSuisya_c's bss, by use) */
#define LI_BSS_C2D0         0x8099C2D0u /* (daLiftZenSuisya_c's bss, by use) */
#define LI_DATA_B12C        0x8096B12Cu /* (daLiftZenSuisya_c's data, by use) */
#define LI_RO_9418          0x80939418u /* (daLiftZenSuisya_c's rodata, by use) */
#define LI_VTABLE           0x8096B158u /* daLiftZenSuisya_c's vtable */
#define LKB_BSS_C460        0x8099C460u /* (daLineKinokoBlock_c's bss, by use) */
#define LKB_DATA_B900       0x8096B900u /* (daLineKinokoBlock_c's data, by use) */
#define LKB_PROFILE         0x8096B708u /* the profile LINE_KINOKO_BLOCK (its build first) and the unit's data after it */
#define LKB_RO_94C0         0x809394C0u /* (daLineKinokoBlock_c's rodata, by use) */
#define LKB_SID_FALL        0x8099C470u /* daLineKinokoBlock_c StateID_Fall (sFStateID_c, its static init) */
#define LKB_SID_MOVE        0x8099C4F0u /* daLineKinokoBlock_c StateID_Move (sFStateID_c, its static init) */
#define LKB_SID_WAIT        0x8099C4B0u /* daLineKinokoBlock_c StateID_Wait (sFStateID_c, its static init) */
#define LKB_VTABLE          0x8096B748u /* daLineKinokoBlock_c's vtable */
#define LSL_BSS_C520        0x8099C520u /* (daLineSpinLift_c's bss, by use) */
#define LSL_BSS_C5F0        0x8099C5F0u /* (daLineSpinLift_c's bss, by use) */
#define LSL_BSS_C5F4        0x8099C5F4u /* (daLineSpinLift_c's bss, by use) */
#define LSL_DATA_B944       0x8096B944u /* (daLineSpinLift_c's data, by use) */
#define LSL_DATA_BB0C       0x8096BB0Cu /* (daLineSpinLift_c's data, by use) */
#define LSL_PROFILE         0x8096B938u /* the profile LINE_SPIN_LIFT (its build first) and the unit's data after it */
#define LSL_RO_9500         0x80939500u /* (daLineSpinLift_c's rodata, by use) */
#define LSL_SID_MOVE        0x8099C5B0u /* daLineSpinLift_c StateID_Move (sFStateID_c, its static init) */
#define LSL_SID_WAIT        0x8099C570u /* daLineSpinLift_c StateID_Wait (sFStateID_c, its static init) */
#define LSL_VTABLE          0x8096B95Cu /* daLineSpinLift_c's vtable */
#define LTR_BSS_BF40        0x8099BF40u /* (daLiftTorideRoll_c's bss, by use) */
#define LTR_DATA_A008       0x8096A008u /* (daLiftTorideRoll_c's data, by use) */
#define LTR_PROFILE         0x80969E88u /* the profile LIFT_TORIDE_ROLL (its build first) and the unit's data after it */
#define LTR_VTABLE          0x80969E98u /* daLiftTorideRoll_c's vtable */
#define LT_BSS_C600         0x8099C600u /* (daLineTrain_c's bss, by use) */
#define LT_DATA_1528        0x80951528u /* (daLineTrain_c's data, by use) */
#define LT_DATA_BBA4        0x8096BBA4u /* (daLineTrain_c's data, by use) */
#define LT_DATA_BBBC        0x8096BBBCu /* (daLineTrain_c's data, by use) */
#define LT_DATA_BCEC        0x8096BCECu /* (daLineTrain_c's data, by use) */
#define LT_DATA_BE24        0x8096BE24u /* (daLineTrain_c's data, by use) */
#define LT_MEMBER_VT_BCB0   0x8096BCB0u /* a member's vtable (its destructor, then 2 of this unit's functions) (by use) */
#define LT_MEMBER_VT_BCC4   0x8096BCC4u /* a member's vtable (its destructor, then 2 of this unit's functions) (by use) */
#define LT_MEMBER_VT_BCD8   0x8096BCD8u /* a member's vtable (its destructor, then 2 of this unit's functions) (by use) */
#define LT_PROFILE          0x8096BB40u /* the profile LINE_TRAIN (its build first) and the unit's data after it */
#define LT_RO_9570          0x80939570u /* (daLineTrain_c's rodata, by use) */
#define LT_RO_9580          0x80939580u /* (daLineTrain_c's rodata, by use) */
#define LT_SID_MOVE         0x8099C6D0u /* daLineTrain_c StateID_Move (sFStateID_c, its static init) */
#define LT_SID_SEARCH       0x8099C650u /* daLineTrain_c StateID_Search (sFStateID_c, its static init) */
#define LT_SID_WAIT         0x8099C610u /* daLineTrain_c StateID_Wait (sFStateID_c, its static init) */
#define LT_SID_WAITPARENT   0x8099C690u /* daLineTrain_c StateID_WaitParent (sFStateID_c, its static init) */
#define LT_VTABLE           0x8096BBD0u /* daLineTrain_c's vtable */
#define LW_BSS_BFC8         0x8099BFC8u /* (daLiftWaterWheel_c's bss, by use) */
#define LW_BSS_C048         0x8099C048u /* (daLiftWaterWheel_c's bss, by use) */
#define LW_BSS_C04C         0x8099C04Cu /* (daLiftWaterWheel_c's bss, by use) */
#define LW_DATA_A418        0x8096A418u /* (daLiftWaterWheel_c's data, by use) */
#define LW_PROFILE          0x8096A238u /* the profile AC_LIFT_WATERWHEEL (its build first) and the unit's data after it */
#define LW_RO_9228          0x80939228u /* (daLiftWaterWheel_c's rodata, by use) */
#define LW_SID_MOVE         0x8099C018u /* daLiftWaterWheel_c StateID_Move (sFStateID_c, its static init) */
#define LW_SID_NODISP       0x8099BFD8u /* daLiftWaterWheel_c StateID_NoDisp (sFStateID_c, its static init) */
#define LW_VTABLE           0x8096A2A8u /* daLiftWaterWheel_c's vtable */
#define LZH_BSS_C098        0x8099C098u /* (daLiftZenHammer_c's bss, by use) */
#define LZH_BSS_C0A8        0x8099C0A8u /* (daLiftZenHammer_c's bss, by use) */
#define LZH_DATA_A5EC       0x8096A5ECu /* (daLiftZenHammer_c's data, by use) */
#define LZH_RO_92F0         0x809392F0u /* (daLiftZenHammer_c's rodata, by use) */
#define LZH_VTABLE          0x8096A618u /* daLiftZenHammer_c's vtable */
#define LZKK_BSS_C0C8       0x8099C0C8u /* (daLiftZenKaitenKanaami_c's bss, by use) */
#define LZKK_BSS_C0D8       0x8099C0D8u /* (daLiftZenKaitenKanaami_c's bss, by use) */
#define LZKK_DATA_A72C      0x8096A72Cu /* (daLiftZenKaitenKanaami_c's data, by use) */
#define LZKK_RO_9318        0x80939318u /* (daLiftZenKaitenKanaami_c's rodata, by use) */
#define LZKK_VTABLE         0x8096A768u /* daLiftZenKaitenKanaami_c's vtable */
#define LZK_BSS_C0E8        0x8099C0E8u /* (daLiftZenKaihei_c's bss, by use) */
#define LZK_DATA_6B38       0x80966B38u /* (daLiftZenKaihei_c's data, by use) */
#define LZK_DATA_6B68       0x80966B68u /* (daLiftZenKaihei_c's data, by use) */
#define LZK_DATA_6B98       0x80966B98u /* (daLiftZenKaihei_c's data, by use) */
#define LZK_DATA_6BB0       0x80966BB0u /* (daLiftZenKaihei_c's data, by use) */
#define LZK_DATA_A87C       0x8096A87Cu /* (daLiftZenKaihei_c's data, by use) */
#define LZK_DATA_AB2C       0x8096AB2Cu /* (daLiftZenKaihei_c's data, by use) */
#define LZK_PROFILE         0x8096A870u /* the profile LIFT_ZEN_KAIHEI (its build first) and the unit's data after it */
#define LZK_RO_9330         0x80939330u /* (daLiftZenKaihei_c's rodata, by use) */
#define LZK_SID_MOVENORMAL  0x8099C138u /* daLiftZenKaihei_c StateID_MoveNormal (sFStateID_c, its static init) */
#define LZK_SID_STILL       0x8099C0F8u /* daLiftZenKaihei_c StateID_Still (sFStateID_c, its static init) */
#define LZK_VTABLE          0x8096A8A8u /* daLiftZenKaihei_c's vtable */
#define LZSY_BSS_C240       0x8099C240u /* (daLiftZenShiroYogan_c's bss, by use) */
#define LZSY_DATA_6B38      0x80966B38u /* (daLiftZenShiroYogan_c's data, by use) */
#define LZSY_DATA_6B68      0x80966B68u /* (daLiftZenShiroYogan_c's data, by use) */
#define LZSY_DATA_6B98      0x80966B98u /* (daLiftZenShiroYogan_c's data, by use) */
#define LZSY_DATA_6BB0      0x80966BB0u /* (daLiftZenShiroYogan_c's data, by use) */
#define LZSY_DATA_AE24      0x8096AE24u /* (daLiftZenShiroYogan_c's data, by use) */
#define LZSY_DATA_B0EC      0x8096B0ECu /* (daLiftZenShiroYogan_c's data, by use) */
#define LZSY_PROFILE        0x8096AE18u /* the profile LIFT_ZEN_SHIRO_YOGAN (its build first) and the unit's data after it */
#define LZSY_RO_93E8        0x809393E8u /* (daLiftZenShiroYogan_c's rodata, by use) */
#define LZSY_SID_MOVENORMAL 0x8099C290u /* daLiftZenShiroYogan_c StateID_MoveNormal (sFStateID_c, its static init) */
#define LZSY_SID_STILL      0x8099C250u /* daLiftZenShiroYogan_c StateID_Still (sFStateID_c, its static init) */
#define LZSY_VTABLE         0x8096AE60u /* daLiftZenShiroYogan_c's vtable */
#define LZS_BSS_9AC8        0x80B19AC8u /* (daLiftZenShiro_c's bss, by use) */
#define LZS_BSS_C168        0x8099C168u /* (daLiftZenShiro_c's bss, by use) */
#define LZS_BSS_C228        0x8099C228u /* (daLiftZenShiro_c's bss, by use) */
#define LZS_BSS_C230        0x8099C230u /* (daLiftZenShiro_c's bss, by use) */
#define LZS_DATA_1528       0x80951528u /* (daLiftZenShiro_c's data, by use) */
#define LZS_DATA_ABBC       0x8096ABBCu /* (daLiftZenShiro_c's data, by use) */
#define LZS_DATA_ABD8       0x8096ABD8u /* (daLiftZenShiro_c's data, by use) */
#define LZS_DATA_ADE0       0x8096ADE0u /* (daLiftZenShiro_c's data, by use) */
#define LZS_PROFILE         0x8096AB60u /* the profile LIFT_ZEN_SHIRO (its build first) and the unit's data after it */
#define LZS_RO_9368         0x80939368u /* (daLiftZenShiro_c's rodata, by use) */
#define LZS_RO_93D8         0x809393D8u /* (daLiftZenShiro_c's rodata, by use) */
#define LZS_SID_MOVE        0x8099C1B8u /* daLiftZenShiro_c StateID_Move (sFStateID_c, its static init) */
#define LZS_SID_SEARCHPARENT 0x8099C178u /* daLiftZenShiro_c StateID_Searchparent (sFStateID_c, its static init) */
#define LZS_SID_VANISH      0x8099C1F8u /* daLiftZenShiro_c StateID_Vanish (sFStateID_c, its static init) */
#define LZS_VTABLE          0x8096AC10u /* daLiftZenShiro_c's vtable */
#define MHEAP_GAMEHEAPS     0x80377C48u /* mHeap::gameHeaps */
#define RIDEABLEACTORCOLLIDER___CT 0x800DB450u /* RideableActorCollider::__ct */
#define STANDONTOPCOLLIDER___CT 0x800DB130u /* StandOnTopCollider::__ct */
#define STATE_ID_CHK_VT     0x8093E6A8u /* sStateIDChk_c's vtable (gm_char_change.c's unit) */
#define SWITCHFLAGMNG_P     0x8042A078u /* dSwitchFlagMng_c::m_instance */
#define WA_BSS_BFC0         0x8099BFC0u /* (daWakilift_c's bss, by use) */
#define WA_DATA_A050        0x8096A050u /* (daWakilift_c's data, by use) */
#define WA_RO_91A8          0x809391A8u /* (daWakilift_c's rodata, by use) */
#define WA_VTABLE           0x8096A070u /* daWakilift_c's vtable */
#define WS_RO_9198          0x80939198u /* (daWakiliftStep_c's rodata, by use) */
#define WS_VTABLE           0x8096A154u /* daWakiliftStep_c's vtable */

/* 0x8084E8D0: the profile's build (LIFT_TORIDE_ROLL): new daLiftTorideRoll_c, its constructor inlined (the vtable 0x80969E98) */
static void ltr_build(GM_CTX) {
    I2_FN(0x8084E8D0u);
    R(3) = 1080;
    BL(0x8084E8E8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8084E8F8u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 976;
        R(4) = LTR_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x8084E90Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1004, R(0));
        R(3) = R(31) + 1008;
        BL(0x8084E91Cu, hle___ct__Q23m3d5mdl_cFv);
    }
    R(3) = R(31);
}

/* 0x8084E940: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void ltr_createModel_e940(GM_CTX) {
    I2_FN(0x8084E940u);
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x8084E970u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = R(31) + 976;
    BL(0x8084E978u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x8084E990: daLiftTorideRoll_c::create (vtable 0x80969E98 + 0x8) */
static void ltr_create(GM_CTX) {
    I2_FN(0x8084E990u);
    R(4) = 0x80940000u;
    LFS(0, F_1);
    STFS(R(3) + AC_SCALE_X, 0);
    STFS(R(3) + AC_SCALE_Y, 0);
    STFS(R(3) + AC_SCALE_Z, 0);
    BL(0x8084E9B4u, hle_fn_2_E1190);
    R(3) = 1;
}

/* 0x8084E9D0: daLiftTorideRoll_c::execute (vtable 0x80969E98 + 0x20) */
static void ltr_execute(GM_CTX) {
    R(3) = 1;
}

/* 0x8084E9E0: daLiftTorideRoll_c::draw (vtable 0x80969E98 + 0x2C) */
static void ltr_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x8084E9F0: daLiftTorideRoll_c::initializeState_Search (its StateID's, sinit) */
static void ltr_initializeState_Search(GM_CTX) {
    return;
}

/* 0x8084EA00: daLiftTorideRoll_c::finalizeState_Search (its StateID's, sinit) */
static void ltr_finalizeState_Search(GM_CTX) {
    return;
}

/* 0x8084EA10: daLiftTorideRoll_c::executeState_Search (its StateID's, sinit) */
static void ltr_executeState_Search(GM_CTX) {
    return;
}

/* 0x8084EA20: daLiftTorideRoll_c::initializeState_Move (its StateID's, sinit) */
static void ltr_initializeState_Move(GM_CTX) {
    return;
}

/* 0x8084EA30: daLiftTorideRoll_c::finalizeState_Move (its StateID's, sinit) */
static void ltr_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x8084EA40: daLiftTorideRoll_c::executeState_Move (its StateID's, sinit) */
static void ltr_executeState_Move(GM_CTX) {
    return;
}

/* 0x8084EA50: daLiftTorideRoll_c::dtor (vtable 0x80969E98 + 0x48) */
static void ltr_dtor(GM_CTX) {
    I2_FN(0x8084EA50u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1008;
        BL(0x8084EA80u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 976;
        R(4) = -1;
        BL(0x8084EA8Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x8084EA98u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8084EAA8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8084EAD0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ltr_sinit(GM_CTX) {
    I2_FN(0x8084EAD0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, LTR_PROFILE);
    R(3) = R(29) + 240;
    NV_R(27, gm_u32(R(29) + 240));
    R(6) = R(29) + 252;
    R(5) = R(29) + 264;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, LTR_BSS_BF40);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 312;
    R(10) = gm_u32(R(29) + 252);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 264);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x8084EB54u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, LTR_DATA_A008);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x80850000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) - 4976;
    R(10) = gm_u32(sp + 56);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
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
    BL(0x8084EBBCu, __register_global_object_8076D820);
    R(3) = R(29) + 276;
    R(6) = R(29) + 288;
    R(5) = R(29) + 300;
    NV_R(27, gm_u32(R(29) + 276));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 348;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 288);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 300);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x8084EC1Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 4976;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 64;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 80, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8084EC78u, __register_global_object_8076D820);
    R(11) = sp + 112;
}

/* 0x8084EE10: the profile's build (AC_WAKILIFT): new daWakilift_c, its constructor inlined (the vtable 0x8096A070) */
static void wa_build(GM_CTX) {
    I2_FN(0x8084EE10u);
    R(3) = 936;
    BL(0x8084EE28u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8084EE38u, hle___ct__13dStageActor_cFv);
        R(3) = WA_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x8084EE60: daWakilift_c::create (vtable 0x8096A070 + 0x8) */
static void wa_create(GM_CTX) {
    I2_FN(0x8084EE60u);
    gptr sp = gm_frame_sp;
    R(9) = 0;
    R(8) = 0x809A0000u;
    NV_R(31, R(3));
    R(10) = gm_u32(R(3) + FB_PARAM);
    gm_set_u8(R(3) + AC_VISIBLE, (uint8_t)R(9));
    R(0) = rotl32(R(10), 4) & 0x1u;
    gm_set_u8(R(3) + 928, (uint8_t)R(0));
    R(0) = gm_u8(WA_BSS_BFC0);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(7) = 0x80970000u;
        R(6) = 1;
        R(5) = R(7) - 24496;
        R(4) = 3;
        R(0) = 2;
        gm_set_u32(WA_DATA_A050, R(9));
        gm_set_u32(R(5) + 8, R(6));
        gm_set_u32(R(5) + 16, R(4));
        gm_set_u32(R(5) + 24, R(0));
        gm_set_u8(R(8) - 16448, (uint8_t)R(6));
    }
    R(0) = rotl32(R(10), 19) & 0x18u;
    R(4) = 0x80940000u;
    R(6) = WA_DATA_A050;
    R(9) = rotl32(R(10), 16) & 0x3u;
    R(8) = R(6) + R(0);
    R(0) = R(10) & 0x1u;
    CR0(ctx, R(0));
    R(6) = gm_u8(R(8) + 4);
    R(5) = WA_RO_91A8;
    R(7) = gm_u8(R(3) + 928);
    R(0) = rotl32(R(6), 4) & 0xFFFFFFF0u;
    R(8) = gm_u32(R(8) + 0);
    R(6) = rotl32(R(7), 28) & 0xF0000000u;
    LFS(2, F_128);
    R(7) = R(5) + R(0);
    R(5) = R(10) & 0xF0u;
    R(0) = R(8) | R(6);
    LFS(1, R(7) + 8);
    LFS(0, R(7) + 12);
    R(6) = 128;
    R(0) = R(5) | R(0);
    FS(31, F(2) * F(1));
    FS(30, F(2) * F(0));
    gm_set_u8(R(3) + 840, (uint8_t)R(9));
    LFS(1, R(3) + 180);
    st16(base, (R(3) + 920), R(6));
    LFS(0, R(3) + 176);
    gm_set_u32(R(3) + 916, R(0));
    LFS(2, R(3) + 172);
    STFS(sp + 8, 2);
    STFS(sp + 12, 0);
    STFS(sp + 16, 1);
    if (CR_BIT(ctx, 2)) {
        NV_R(30, 0);
        for (;;) {
            R(5) = gm_u32(R(31) + 916);
            R(4) = R(31);
            R(6) = sp + 8;
            R(3) = 472;
            R(7) = 0;
            R(8) = 0;
            BL(0x8084EF7Cu, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
            LFS(1, sp + 8);
            NV_R(30, R(30) + 1);
            LFS(0, sp + 12);
            cr_cmp_s(ctx, 0, (int32_t)R(30), 4);
            FS(1, F(1) + F(31));
            FS(0, F(0) + F(30));
            STFS(sp + 8, 1);
            STFS(sp + 12, 0);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
    } else {
        R(0) = 2;
        st16(base, (R(3) + 920), R(0));
    }
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = 1;
}

/* 0x8084EFE0: daWakilift_c::execute (vtable 0x8096A070 + 0x20) */
static void wa_execute(GM_CTX) {
    I2_FN(0x8084EFE0u);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 928);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0;
        BL(0x8084F014u, hle_checkZoneBoundaries__13dStageActor_cFUi);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 1;
            return;
        }
    }
    R(3) = ld16(base, (R(30) + 920));
    R(0) = R(3) - 1;
    st16(base, (R(30) + 920), R(0));
    R(0) = R(0) & 0xFFFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 128;
        st16(base, (R(30) + 920), R(0));
        R(5) = gm_u32(R(30) + 916);
        R(4) = R(30);
        R(6) = R(30) + 172;
        R(3) = 472;
        R(7) = 0;
        R(8) = 0;
        BL(0x8084F05Cu, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    }
    R(0) = gm_u8(R(30) + 840);
    if (CMPU(R(0), 0x2u) == 0) {
        R(4) = 0x80430000u;
        R(3) = R(30);
        R(4) = gm_u32(R(4) - 25088);
        LFS(0, R(4) + 64);
        LFS(1, R(4) + 56);
        FS(31, F(1) + F(0));
        BL(0x8084F084u, hle_fn_801625B0);
        R(4) = 0x80940000u;
        NV_R(30, R(3));
        LFS(0, F_64);
        FS(31, F(0) + F(31));
        for (;;) {
            if (CMPS(R(30), 0) == 0) break;
            GM_LOOP();
            LFS(0, R(30) + 172);
            if (wm_fle(GM_PASS, 31, 0)) {
                R(3) = R(30);
                BL(0x8084F0B0u, hle_Delete__7fBase_cFv);
            }
            R(3) = R(30);
            BL(0x8084F0B8u, hle_fn_801625D0);
            NV_R(30, R(3));
        }
        R(3) = 1;
        return;
    }
    if (CMPU(R(0), 0x3u) == 0) {
        R(3) = R(30);
        BL(0x8084F0D8u, hle_fn_801625B0);
        R(4) = 0x80940000u;
        NV_R(30, R(3));
        LFS(31, F_64);
        NV_R(31, 0x80430000u);
        for (;;) {
            if (CMPS(R(30), 0) == 0) break;
            GM_LOOP();
            R(3) = gm_u32(R(31) - 25088);
            LFS(0, R(30) + 172);
            LFS(1, R(3) + 56);
            FS(1, F(1) - F(31));
            if (wm_fge(GM_PASS, 1, 0)) {
                R(3) = R(30);
                BL(0x8084F110u, hle_Delete__7fBase_cFv);
            }
            R(3) = R(30);
            BL(0x8084F118u, hle_fn_801625D0);
            NV_R(30, R(3));
        }
    }
    R(3) = 1;
}

/* 0x8084F150: daWakilift_c::dtor (vtable 0x8096A070 + 0x48) */
static void wa_dtor(GM_CTX) {
    I2_FN(0x8084F150u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8084F17Cu, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8084F18Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8084F1B0: the profile's build (AC_WAKILIFT_STEP): new daWakiliftStep_c, its constructor inlined (the vtable 0x8096A154) */
static void ws_build(GM_CTX) {
    I2_FN(0x8084F1B0u);
    R(3) = 1408;
    BL(0x8084F1D0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8084F1E0u, __ct__13dActorState_cFv_80066FC0);
        NV_R(31, 0);
        gm_set_u8(R(30) + 976, (uint8_t)R(31));
        NV_R(29, R(30) + 980);
        R(3) = WS_VTABLE;
        gm_set_u32(R(30) + 96, R(3));
        R(3) = R(29);
        BL(0x8084F200u, __ct__16dHeapAllocator_cFv_80069020);
        gm_set_u32(R(29) + 28, R(31));
        R(3) = R(29) + 32;
        R(4) = D_80169CD0;
        R(5) = D_80169D20;
        R(6) = 64;
        R(7) = 3;
        BL(0x8084F224u, __construct_array_802DC9A0);
        R(3) = R(30) + 1288;
        BL(0x8084F22Cu, __ct__18StandOnTopColliderFv_800DB130);
    }
    R(3) = R(30);
}

/* 0x8084F250: daWakiliftStep_c::create (vtable 0x8096A154 + 0x8) */
static void ws_create(GM_CTX) {
    I2_FN(0x8084F250u);
    gptr sp = gm_frame_sp;
    NV_R(31, WS_RO_9198);
    NV_R(29, R(3));
    R(3) = R(3) + AC_SCALE_X;
    R(4) = R(29) + AC_POS_Z;
    BL(0x8084F280u, fn_800437D0);
    R(8) = gm_u32(R(29) + FB_PARAM);
    R(0) = rotl32(R(8), 28) & 0xFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 4;
        gm_set_u32(R(29) + 1396, R(0));
    } else {
        gm_set_u32(R(29) + 1396, R(0));
    }
    R(7) = gm_u32(R(29) + 1396);
    R(0) = 0;
    LFS(0, R(31) + 100);
    R(3) = 0x43300000u;
    R(4) = R(7) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(4));
    LFS(1, R(31) + 96);
    R(6) = R(8) & 0x3u;
    gm_set_u32(sp + 24, R(3));
    R(5) = rotl32(R(8), 4) & 0x1u;
    { uint32_t ea_ = (R(31) + 120); FU(4) = ld64(base, ea_); }
    R(4) = rotl32(R(8), 4) & 0x30u;
    { uint32_t ea_ = sp + 24; FU(3) = ld64(base, ea_); }
    R(3) = R(31) + 16;
    LFS(2, R(31) + 80);
    NV_R(30, R(3) + R(4));
    FS(3, F(3) - F(4));
    LFS(4, R(31) + 88);
    LFS(6, R(29) + AC_POS_X);
    R(3) = R(29) + 980;
    LFS(5, R(31) + 84);
    FS(9, F(2) * F(3));
    LFS(2, R(30) + 0);
    LFS(7, R(29) + AC_POS_Y);
    FS(8, F(6) + F(2));
    LFS(6, R(30) + 4);
    FS(2, F(4) * F(9));
    LFS(3, R(31) + 92);
    FS(6, F(7) + F(6));
    STFS(R(29) + 1392, 9);
    gm_set_u8(R(29) + 840, (uint8_t)R(6));
    gm_set_u8(R(29) + 1400, (uint8_t)R(5));
    STFS(R(29) + AC_POS_X, 8);
    STFS(R(29) + AC_POS_Y, 6);
    STFS(R(29) + AC_SCALE_X, 5);
    STFS(R(29) + AC_SCALE_Y, 4);
    STFS(R(29) + AC_SCALE_Z, 3);
    STFS(R(29) + 1384, 2);
    STFS(R(29) + 1388, 1);
    STFS(sp + 8, 0);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    gm_set_u32(R(29) + 1280, R(7));
    STFS(R(29) + 1228, 0);
    STFS(R(29) + 1232, 1);
    STFS(R(29) + 1236, 0);
    gm_set_u32(R(29) + 1284, R(0));
    st16(base, (R(29) + 1264), R(0));
    st16(base, (R(29) + 1266), R(0));
    st16(base, (R(29) + 1268), R(0));
    BL(0x8084F368u, fn_800C06C0);
    LFS(8, R(29) + 1392);
    R(8) = 0x80430000u;
    LFS(0, R(31) + 88);
    R(4) = R(29);
    LFS(1, R(31) + 100);
    R(3) = R(29) + 1288;
    FS(4, F(0) * F(8));
    LFS(7, R(31) + 104);
    LFS(6, R(31) + 108);
    FU(2) = FU(1);
    LFS(0, R(31) + 112);
    FU(3) = FU(1);
    STFS(R(29) + 800, 4);
    FS(4, F(0) + F(8));
    LFS(5, R(31) + 116);
    R(5) = 0;
    STFS(R(29) + 804, 7);
    R(6) = 1;
    R(7) = 0;
    STFS(R(29) + 792, 8);
    STFS(R(29) + 796, 6);
    R(0) = gm_u8(D_80429D28);
    gm_set_u8(R(29) + 1362, (uint8_t)R(0));
    BL(0x8084F3C8u, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    R(3) = R(29) + 1288;
    BL(0x8084F3D0u, addToList__13BasicColliderFv_800DAE80);
    LFS(0, R(31) + 100);
    R(3) = R(29) + 980;
    LFS(3, R(30) + 12);
    R(4) = R(29) + AC_POS_X;
    LFS(2, R(30) + 8);
    STFS(R(29) + AC_SPEED_X, 2);
    LFS(1, R(29) + 1392);
    STFS(R(29) + AC_SPEED_Y, 3);
    STFS(R(29) + AC_SPEED_Z, 0);
    STFS(R(29) + AC_SPEED_MAX_X, 2);
    STFS(R(29) + AC_SPEED_MAX_Y, 3);
    STFS(R(29) + 252, 0);
    STFS(R(29) + AC_ACCEL_Y, 0);
    BL(0x8084F408u, fn_800C0750);
    NV_R(31, gm_u32(sp + 44));
    R(3) = 1;
}

/* 0x8084F430: daWakiliftStep_c::execute (vtable 0x8096A154 + 0x20) */
static void ws_execute(GM_CTX) {
    I2_FN(0x8084F430u);
    gptr sp = gm_frame_sp;
    NV_R(31, WS_RO_9198);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 1400);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u8(R(3) + 840);
        if (CMPU(R(0), 0x1u) <= 0) {
            R(4) = 0;
            BL(0x8084F470u, hle_checkZoneBoundaries__13dStageActor_cFUi);
            if (CMPS(R(3), 0) != 0) {
                R(3) = 1;
                return;
            }
        }
    }
    R(3) = R(30);
    BL(0x8084F488u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x8084F490u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(12) = gm_u32(R(30) + 1288);
    R(3) = R(30) + 1288;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8084F4A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(30) + AC_SPEED_Y);
    LFS(0, R(31) + 100);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(3) = 0x80430000u;
        LFS(2, R(31) + 128);
        R(3) = gm_u32(R(3) - 25136);
        R(3) = R(3) + 0x90000u;
        LFS(0, R(3) + 56);
        cr_fcmp(ctx, 0, F(0), F(2));
        if (CR_BIT(ctx, 0)) {
            FU(2) = FU(0);
        }
        LFS(1, R(31) + 132);
        LFS(0, R(30) + AC_POS_Y);
        FS(2, F(2) + F(1));
        if (wm_fge(GM_PASS, 0, 2)) {
            R(3) = R(30);
            BL(0x8084F4F4u, hle_Delete__7fBase_cFv);
            R(3) = 1;
            return;
        }
    }
    R(0) = gm_u8(R(30) + 840);
    if (CMPU(R(0), 0x1u) <= 0) {
        LFS(0, R(30) + 800);
        R(3) = R(30) + AC_POS_X;
        STFS(sp + 24, 0);
        R(4) = sp + 24;
        LFS(3, R(31) + 88);
        R(5) = sp + 8;
        LFS(0, R(30) + 804);
        STFS(sp + 28, 0);
        LFS(2, R(31) + 104);
        LFS(0, R(30) + 1392);
        LFS(1, R(31) + 136);
        FS(3, F(3) * F(0));
        LFS(0, R(31) + 140);
        STFS(sp + 36, 2);
        STFS(sp + 32, 3);
        STFS(sp + 8, 1);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
        STFS(sp + 20, 0);
        R(6) = gm_u8(R(30) + 841);
        BL(0x8084F55Cu, screenCullCheck__8dActor_cFRC7mVec3_cRC11sRangeDataF11sRangeDataFUc_800B56E0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30);
            BL(0x8084F56Cu, hle_Delete__7fBase_cFv);
        }
    }
    LFS(1, R(30) + 1392);
    R(3) = R(30) + 980;
    R(4) = R(30) + AC_POS_X;
    BL(0x8084F57Cu, fn_800C0750);
    R(3) = 1;
}

/* 0x8084F5A0: daWakiliftStep_c::draw (vtable 0x8096A154 + 0x2C) */
static void ws_draw(GM_CTX) {
    I2_FN(0x8084F5A0u);
    R(3) = R(3) + 980;
    BL(0x8084F5B4u, fn_800C07B0);
    R(3) = 1;
}

/* 0x8084F5D0: daWakiliftStep_c::doDelete (vtable 0x8096A154 + 0x14) */
static void ws_doDelete(GM_CTX) {
    I2_FN(0x8084F5D0u);
    R(3) = R(3) + 1288;
    BL(0x8084F5E4u, fn_800DAED0);
    R(3) = 1;
}

/* 0x8084F600: daWakiliftStep_c::dtor (vtable 0x8096A154 + 0x48) */
static void ws_dtor(GM_CTX) {
    I2_FN(0x8084F600u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x508u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8084F638u, __dt__13BasicColliderFv_800DAE00);
        }
        { uint32_t a_ = R(29); R(31) = a_ + 0x3D4u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31) + 32;
            R(4) = D_80169D20;
            R(5) = 64;
            R(6) = 3;
            BL(0x8084F658u, __destroy_arr_802DCA98);
            R(3) = R(31);
            R(4) = -1;
            BL(0x8084F664u, __dt__16dHeapAllocator_cFv_80069060);
        }
        if (CMPS(R(29), 0) != 0) {
            R(3) = R(29);
            R(4) = 0;
            BL(0x8084F678u, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x8084F688u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x8084F6B0: the profile's build (AC_LIFT_WATERWHEEL): new daLiftWaterWheel_c, its constructor inlined (the vtable 0x8096A2A8) */
static void lw_build(GM_CTX) {
    I2_FN(0x8084F6B0u);
    R(3) = 2256;
    BL(0x8084F6C8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8084F6D8u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 976;
        R(4) = LW_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x8084F6ECu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1004, R(0));
        R(3) = R(31) + 1008;
        BL(0x8084F6FCu, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(31) + 1072;
        R(6) = 224;
        R(4) = FN_LW_4F740;
        R(5) = FN_LW_4F790;
        R(7) = 4;
        BL(0x8084F71Cu, __construct_array_802DC9A0);
        R(3) = R(31) + 1980;
        BL(0x8084F724u, fn_800C0D70);
    }
    R(3) = R(31);
}

/* 0x8084F740: not read further (by use): calls __ct__16dHeapAllocator_cFv, __ct__Q23m3d5mdl_cFv, __ct__18StandOnTopColliderFv */
static void lw_4f740(GM_CTX) {
    I2_FN(0x8084F740u);
    NV_R(31, R(3));
    BL(0x8084F758u, __ct__16dHeapAllocator_cFv_80069020);
    R(0) = 0;
    gm_set_u32(R(31) + 28, R(0));
    R(3) = R(31) + 32;
    BL(0x8084F768u, hle___ct__Q23m3d5mdl_cFv);
    R(3) = R(31) + 108;
    BL(0x8084F770u, __ct__18StandOnTopColliderFv_800DB130);
    R(3) = R(31);
}

/* 0x8084F790: not read further (by use): calls __dt__13BasicColliderFv, __dt__Q23m3d5mdl_cFv, __dt__16dHeapAllocator_cFv, __dl__FPv */
static void lw_4f790(GM_CTX) {
    I2_FN(0x8084F790u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x6Cu; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8084F7C4u, __dt__13BasicColliderFv_800DAE00);
        }
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 32;
            R(4) = -1;
            BL(0x8084F7D8u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30);
            R(4) = -1;
            BL(0x8084F7E4u, __dt__16dHeapAllocator_cFv_80069060);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8084F7F4u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x8084F810: daLiftWaterWheel_c::create (vtable 0x8096A2A8 + 0x8) */
static void lw_create(GM_CTX) {
    I2_FN(0x8084F810u);
    NV_R(31, R(3));
    BL(0x8084F828u, hle_fn_2_E2200);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 25272);
    BL(0x8084F834u, hle_fn_80068CE0);
    F(0) = frsp(F(1));
    LFS(3, R(31) + AC_POS_X);
    LFS(2, R(31) + AC_POS_Y);
    R(4) = -4096;
    R(0) = 0;
    STFS(R(31) + AC_POS_Z, 1);
    STFS(R(31) + 2216, 3);
    R(3) = R(31);
    STFS(R(31) + 2220, 2);
    STFS(R(31) + 2224, 0);
    st16(base, (R(31) + 2244), R(4));
    st16(base, (R(31) + 2246), R(0));
    BL(0x8084F868u, hle_fn_2_E2340);
    R(3) = R(31);
    BL(0x8084F870u, hle_fn_2_E2590);
    R(3) = R(31);
    BL(0x8084F878u, hle_fn_2_E2680);
    R(0) = gm_u32(R(31) + FB_PARAM);
    R(3) = rotl32(R(0), 4) & 0x1u;
    CR0(ctx, R(3));
    R(0) = rotl32(R(0), 12) & 0x1u;
    gm_set_u8(R(31) + 2248, (uint8_t)R(0));
    gm_set_u32(R(31) + 2236, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LW_SID_NODISP;
        ctx->ctr = R(12);
        { ctx->lr = 0x8084F8ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LW_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x8084F8CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
    BL(0x8084F8D4u, hle_fn_2_E2440);
    R(4) = 0x80940000u;
    R(3) = 1;
    LFS(0, F_0);
    STFS(R(31) + 800, 0);
    STFS(R(31) + 804, 0);
}

/* 0x8084F900: daLiftWaterWheel_c::execute (vtable 0x8096A2A8 + 0x20) */
static void lw_execute(GM_CTX) {
    I2_FN(0x8084F900u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x8084F928u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x8084F930u, hle_fn_2_E24B0);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8084F950: daLiftWaterWheel_c::draw (vtable 0x8096A2A8 + 0x2C) */
static void lw_draw(GM_CTX) {
    I2_FN(0x8084F950u);
    R(12) = R(3) + 1968;
    BL(0x8084F964u, __ptmf_scall_802DCBFC);
    R(3) = 1;
}

/* 0x8084F980: daLiftWaterWheel_c::doDelete (vtable 0x8096A2A8 + 0x14) */
static void lw_doDelete(GM_CTX) {
    I2_FN(0x8084F980u);
    BL(0x8084F990u, hle_fn_2_E23F0);
    R(3) = 1;
}

/* 0x8084F9B0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv .. (by use) */
static void lw_createModel_f9b0(GM_CTX) {
    I2_FN(0x8084F9B0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, LW_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x8084F9ECu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 36;
    R(3) = R(3) + 4;
    BL(0x8084FA04u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1004, R(3));
    R(3) = R(30) + 1004;
    R(4) = R(31) + 48;
    BL(0x8084FA14u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1008;
    R(4) = sp + 8;
    R(5) = R(30) + 976;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x8084FA34u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1008;
    BL(0x8084FA3Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 976;
    BL(0x8084FA44u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(3) = R(30);
    BL(0x8084FA4Cu, hle_fn_2_E22C0);
}

/* 0x8084FA70: not read further (by use): calls lw_thunk_50a00 */
static void lw_4fa70(GM_CTX) {
    I2_FN(0x8084FA70u);
    NV_R(31, R(3) + 1072);
    NV_R(30, R(3) + 1968);
    for (;;) {
        R(3) = R(31);
        BL(0x8084FA94u, hle_fn_2_E3250);
        NV_R(31, R(31) + 224);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x8084FAC0: not read further (by use): calls getUnitType__5dBc_cFffUc */
static void lw_4fac0(GM_CTX) {
    I2_FN(0x8084FAC0u);
    LFS(1, R(4) + 0);
    R(3) = 0;
    LFS(2, R(4) + 4);
    BL(0x8084FADCu, hle_getUnitType__5dBc_cFffUc);
    R(3) = R(3) & 0x1u;
}

/* 0x8084FAF0: not read further (by use): calls init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d; fields + 172, + 176 */
static void lw_4faf0(GM_CTX) {
    I2_FN(0x8084FAF0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(26, R(3));
    NV_R(29, LW_RO_9228);
    NV_R(28, R(3) + 1072);
    NV_R(27, R(3) + 1968);
    NV_R(31, 0);
    NV_R(30, 0x80430000u);
    for (;;) {
        LFS(1, R(29) + 56);
        R(4) = R(26);
        R(0) = gm_u8(R(30) - 25304);
        R(3) = R(28) + 108;
        FU(2) = FU(1);
        gm_set_u8(R(28) + 182, (uint8_t)R(0));
        LFS(3, R(29) + 60);
        R(5) = 0;
        LFS(4, R(29) + 64);
        R(6) = 1;
        LFS(5, R(29) + 68);
        R(7) = 0;
        BL(0x8084FB54u, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
        LFS(1, R(26) + AC_POS_Y);
        LFS(0, R(26) + AC_POS_X);
        STFS(R(28) + 204, 0);
        STFS(R(28) + 208, 1);
        STFS(R(28) + 212, 0);
        STFS(R(28) + 216, 1);
        st16(base, (R(28) + 220), R(31));
        NV_R(28, R(28) + 224);
        if (CMPU(R(28), R(27)) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 32;
}

/* 0x8084FBA0: not read further (by use): calls fn_800DAED0 */
static void lw_4fba0(GM_CTX) {
    I2_FN(0x8084FBA0u);
    NV_R(31, R(3) + 1072);
    NV_R(30, R(3) + 1968);
    for (;;) {
        R(3) = R(31) + 108;
        BL(0x8084FBC4u, fn_800DAED0);
        NV_R(31, R(31) + 224);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x8084FBF0: not read further (by use): calls lw_50a10; fields + 180 */
static void lw_4fbf0(GM_CTX) {
    I2_FN(0x8084FBF0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3) + 1072);
    NV_R(30, R(3) + 1968);
    NV_R(29, R(3));
    for (;;) {
        LFS(2, R(29) + AC_POS_Z);
        R(3) = R(31);
        LFS(1, R(31) + 208);
        R(4) = sp + 8;
        LFS(0, R(31) + 204);
        STFS(sp + 8, 0);
        STFS(sp + 12, 1);
        STFS(sp + 16, 2);
        BL(0x8084FC38u, hle_fn_2_E3260);
        NV_R(31, R(31) + 224);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x8084FC60: not read further (by use): calls lw_50a10; fields + 180 */
static void lw_4fc60(GM_CTX) {
    I2_FN(0x8084FC60u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3) + 1072);
    NV_R(30, R(3) + 1968);
    NV_R(29, R(3));
    for (;;) {
        R(12) = gm_u32(R(31) + 108);
        R(3) = R(31) + 108;
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        { ctx->lr = 0x8084FC98u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(2, R(29) + AC_POS_Z);
        R(3) = R(31);
        LFS(1, R(31) + 208);
        R(4) = sp + 8;
        LFS(0, R(31) + 204);
        STFS(sp + 8, 0);
        STFS(sp + 12, 1);
        STFS(sp + 16, 2);
        BL(0x8084FCBCu, hle_fn_2_E3260);
        NV_R(31, R(31) + 224);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x8084FCF0: not read further (by use): calls lw_50a30 */
static void lw_4fcf0(GM_CTX) {
    I2_FN(0x8084FCF0u);
    NV_R(31, R(3) + 1072);
    NV_R(30, R(3) + 1968);
    for (;;) {
        R(3) = R(31);
        BL(0x8084FD14u, hle_fn_2_E3280);
        NV_R(31, R(31) + 224);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x8084FD40: not read further (by use): calls CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf; fields + 172, + 176, + 2244 */
static void lw_4fd40(GM_CTX) {
    I2_FN(0x8084FD40u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(4) = 0x80940000u;
    R(5) = 0x80940000u;
    NV_R(29, ld16(base, (R(3) + 2244)));
    NV_R(26, R(3));
    LFS(31, F_48);
    NV_R(28, R(3) + 1072);
    LFS(30, F_0_00390625);
    NV_R(27, R(3) + 1968);
    NV_R(31, sp + 10);
    NV_R(30, sp + 8);
    for (;;) {
        st16(base, sp + 10, R(29));
        { uint32_t ea_ = (R(31) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
        FS(1, F(30) * F(0));
        BL(0x8084FD9Cu, hle_CosFIdx__Q24nw4r4mathFf);
        FS(0, F(1) * F(31));
        STFS(R(28) + 204, 0);
        st16(base, sp + 8, R(29));
        { uint32_t ea_ = (R(30) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
        FS(1, F(30) * F(0));
        BL(0x8084FDB4u, hle_SinFIdx__Q24nw4r4mathFf);
        FS(0, F(1) * F(31));
        STFS(R(28) + 208, 0);
        F(2) = frsp(F(0));
        LFS(0, R(28) + 204);
        STFS(R(28) + 184, 0);
        STFS(R(28) + 188, 2);
        LFS(1, R(28) + 204);
        LFS(0, R(26) + AC_POS_X);
        FS(0, F(1) + F(0));
        STFS(R(28) + 204, 0);
        LFS(0, R(26) + AC_POS_Y);
        FS(0, F(2) + F(0));
        STFS(R(28) + 208, 0);
        st16(base, (R(28) + 220), R(29));
        NV_R(28, R(28) + 224);
        cr_cmp_u(ctx, 0, R(28), R(27));
        NV_R(29, R(29) + 16384);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
}

/* 0x8084FE30: not read further (by use): no calls */
static void lw_4fe30(GM_CTX) {
    R(4) = R(3) + 1072;
    R(0) = R(3) + 1968;
    for (;;) {
        LFS(0, R(4) + 204);
        STFS(R(4) + 212, 0);
        LFS(0, R(4) + 208);
        STFS(R(4) + 216, 0);
        R(4) = R(4) + 224;
        if (CMPU(R(4), R(0)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x8084FE60: not read further (by use): no calls */
static void lw_4fe60(GM_CTX) {
    if (CMPU(R(4), 0x3556u) < 0) {
        R(3) = 1;
        return;
    }
    if (CMPU(R(4), 0x4AAAu) < 0) {
        R(3) = 0;
        return;
    }
    if (CMPU(R(4), 0xB556u) < 0) {
        R(3) = -1;
        return;
    }
    R(3) = 0x10000u;
    R(0) = R(3) - 13654;
    R(3) = R(0) & 0xFFFFu;
    R(0) = R(4) - R(3);
    R(3) = R(4) | ~R(3);
    R(0) = rotl32(R(0), 31) & 0x7FFFFFFFu;
    R(0) = R(3) - R(0);
    R(0) = rotl32(R(0), 1) & 0x1u;
    R(3) = (int8_t)R(0);
}

/* 0x8084FEC0: not read further (by use): no calls */
static void lw_4fec0(GM_CTX) {
    R(0) = gm_u8(R(4) + 0);
    R(3) = 0;
    if (CMPS(R(0), 0) != 0) {
        R(3) = 1;
    }
    R(0) = gm_u8(R(4) + 1);
    if (CMPS(R(0), 0) != 0) {
        R(0) = R(3) + 1;
        R(3) = R(0) & 0xFFu;
    }
    R(0) = gm_u8(R(4) + 2);
    if (CMPS(R(0), 0) != 0) {
        R(0) = R(3) + 1;
        R(3) = R(0) & 0xFFu;
    }
    R(0) = gm_u8(R(4) + 3);
    if (CMPS(R(0), 0) == 0) return;
    R(0) = R(3) + 1;
    R(3) = R(0) & 0xFFu;
}

/* 0x8084FF20: not read further (by use): no calls */
static void lw_4ff20(GM_CTX) {
    R(0) = 2;
    R(3) = (int8_t)R(7);
    R(7) = 0;
    ctx->ctr = R(0);
    for (;;) {
        R(0) = gm_u8(R(4) + 0);
        if (CMPS(R(0), 0) != 0) {
            if (CMPS(R(3), 0) < 0) {
                R(0) = gm_u8(R(6) + 0);
                R(0) = (int8_t)R(0);
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 0)) {
                    R(3) = (int16_t)ld16(base, (R(5) + 0));
                    return;
                }
            }
            if (CMPS(R(3), 0) > 0) {
                R(0) = gm_u8(R(6) + 0);
                R(0) = (int8_t)R(0);
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 1)) {
                    R(3) = (int16_t)ld16(base, (R(5) + 0));
                    return;
                }
            }
        }
        R(0) = gm_u8(R(4) + 1);
        if (CMPS(R(0), 0) != 0) {
            if (CMPS(R(3), 0) < 0) {
                R(0) = gm_u8(R(6) + 1);
                R(0) = (int8_t)R(0);
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 0)) {
                    R(3) = (int16_t)ld16(base, (R(5) + 2));
                    return;
                }
            }
            if (CMPS(R(3), 0) > 0) {
                R(0) = gm_u8(R(6) + 1);
                R(0) = (int8_t)R(0);
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 1)) {
                    R(3) = (int16_t)ld16(base, (R(5) + 2));
                    return;
                }
            }
        }
        R(4) = R(4) + 2;
        R(5) = R(5) + 4;
        R(6) = R(6) + 2;
        R(7) = R(7) + 1;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) break;
        GM_LOOP();
    }
    R(3) = 0;
}

/* 0x8084FFE0: not read further (by use): calls lw_4fe60, lw_4fec0, lw_4ff20 */
static void lw_4ffe0(GM_CTX) {
    I2_FN(0x8084FFE0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    NV_R(30, R(3));
    NV_R(31, R(4));
    NV_R(23, R(3) + 1072);
    NV_R(22, R(3) + 1968);
    NV_R(26, sp + 12);
    NV_R(25, sp + 16);
    NV_R(24, sp + 8);
    NV_R(29, sp + 16);
    NV_R(28, 1);
    NV_R(27, 0);
    for (;;) {
        gm_set_u8(R(26) + 0, (uint8_t)R(27));
        st16(base, (R(25) + 0), R(27));
        gm_set_u8(R(24) + 0, (uint8_t)R(27));
        NV_R(21, gm_u32(R(23) + 124));
        for (;;) {
            if (CMPS(R(21), 0) == 0) break;
            GM_LOOP();
            R(3) = gm_u32(R(21) + 4);
            R(0) = gm_u8(R(3) + 908);
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            int skip_1 = 0;
            if (!CR_BIT(ctx, 2)) {
                if (CMPU(R(0), 0x2u) != 0) skip_1 = 1;
            }
            if (!skip_1) {
                R(0) = (int16_t)ld16(base, (R(23) + 220));
                R(3) = R(30);
                st16(base, (R(29) + 0), R(0));
                gm_set_u8(R(26) + 0, (uint8_t)R(28));
                R(4) = ld16(base, (R(29) + 0));
                BL(0x80850060u, hle_fn_2_E26B0);
                gm_set_u8(R(24) + 0, (uint8_t)R(3));
            }
            NV_R(21, gm_u32(R(21) + 12));
        }
        NV_R(23, R(23) + 224);
        NV_R(25, R(25) + 2);
        cr_cmp_u(ctx, 0, R(23), R(22));
        NV_R(24, R(24) + 1);
        NV_R(29, R(29) + 2);
        NV_R(26, R(26) + 1);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = R(30);
    R(4) = sp + 12;
    BL(0x80850098u, hle_fn_2_E2710);
    R(0) = R(3) & 0xFFu;
    if (CMPU(R(0), 0x1u) == 0) {
        R(0) = 4;
        R(3) = sp + 12;
        R(4) = 0;
        ctx->ctr = R(0);
        for (;;) {
            R(0) = gm_u8(R(3) + 0);
            if (CMPS(R(0), 0) != 0) {
                R(0) = rotl32(R(4), 1) & 0xFFFFFFFEu;
                R(3) = sp + 16;
                R(0) = (int16_t)ld16(base, (R(3) + R(0)));
                R(3) = 1;
                st16(base, (R(31) + 0), R(0));
                R(11) = sp + 80;
                return;
            }
            R(3) = R(3) + 1;
            R(4) = R(4) + 1;
            ctx->ctr--;
            if (!(ctx->ctr != 0)) break;
            GM_LOOP();
        }
    } else {
        if (CMPU(R(0), 0x2u) >= 0) {
            R(0) = gm_u8(sp + 12);
            R(7) = 0;
            if (CMPS(R(0), 0) != 0) {
                R(0) = gm_u8(sp + 8);
                R(7) = (int8_t)R(0);
            }
            R(0) = gm_u8(sp + 13);
            if (CMPS(R(0), 0) != 0) {
                R(0) = gm_u8(sp + 9);
                R(0) = R(7) + R(0);
                R(7) = (int8_t)R(0);
            }
            R(0) = gm_u8(sp + 14);
            if (CMPS(R(0), 0) != 0) {
                R(0) = gm_u8(sp + 10);
                R(0) = R(7) + R(0);
                R(7) = (int8_t)R(0);
            }
            R(0) = gm_u8(sp + 15);
            if (CMPS(R(0), 0) != 0) {
                R(0) = gm_u8(sp + 11);
                R(0) = R(7) + R(0);
                R(7) = (int8_t)R(0);
            }
            if (CMPS(R(7), 0) != 0) {
                R(3) = R(30);
                R(4) = sp + 12;
                R(5) = sp + 16;
                R(6) = sp + 8;
                BL(0x80850170u, hle_fn_2_E2770);
                st16(base, (R(31) + 0), R(3));
                R(3) = 1;
                R(11) = sp + 80;
                return;
            }
        }
    }
    R(3) = 0;
    R(11) = sp + 80;
}

/* 0x808501A0: not read further (by use): calls lw_4fac0 */
static void lw_501a0(GM_CTX) {
    I2_FN(0x808501A0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    R(5) = 0x80940000u;
    LFS(31, F_48);
    LFS(30, F_24);
    NV_R(31, R(3) + 1072);
    NV_R(30, R(3) + 1968);
    NV_R(29, R(3));
    for (;;) {
        LFS(0, R(31) + 204);
        R(3) = R(29);
        LFS(1, R(31) + 208);
        R(4) = sp + 8;
        FS(0, F(0) - F(30));
        STFS(sp + 12, 1);
        STFS(sp + 8, 0);
        BL(0x80850204u, hle_fn_2_E2310);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 1;
            return;
        }
        LFS(0, sp + 8);
        R(3) = R(29);
        R(4) = sp + 8;
        FS(0, F(0) + F(31));
        STFS(sp + 8, 0);
        BL(0x8085022Cu, hle_fn_2_E2310);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 1;
            return;
        }
        NV_R(31, R(31) + 224);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
    R(3) = 0;
}

/* 0x80850280: not read further (by use): no calls; fields + 180 */
static void lw_50280(GM_CTX) {
    GM_FRAME(80); GM_NV_KEEP;   /* (the PowerPC code makes its 80-byte frame after its first instructions: GM_FN made none - fix/stage6-regressions, tools/gm_check_frames.py) */
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    LFS(2, F_8);
    R(5) = R(3) + 1072;
    R(0) = R(3) + 1968;
    for (;;) {
        LFS(1, R(5) + 208);
        LFS(0, R(5) + 216);
        LFS(3, R(5) + 204);
        FS(1, F(2) + F(1));
        LFS(4, R(5) + 212);
        R(5) = R(5) + 224;
        cr_cmp_u(ctx, 0, R(5), R(0));
        FS(0, F(2) + F(0));
        LFS(5, R(3) + 180);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    STFS(sp + 28, 5);
    STFS(sp + 12, 0);
    STFS(sp + 56, 4);
    STFS(sp + 52, 5);
    STFS(sp + 36, 1);
    STFS(sp + 68, 3);
}

/* 0x808502E0: not read further (by use): calls fn_800DAED0 */
static void lw_502e0(GM_CTX) {
    I2_FN(0x808502E0u);
    NV_R(31, R(3) + 1072);
    NV_R(30, R(3) + 1968);
    for (;;) {
        R(3) = R(31) + 108;
        BL(0x80850304u, fn_800DAED0);
        NV_R(31, R(31) + 224);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x80850330: not read further (by use): calls addToList__13BasicColliderFv */
static void lw_50330(GM_CTX) {
    I2_FN(0x80850330u);
    NV_R(31, R(3) + 1072);
    NV_R(30, R(3) + 1968);
    for (;;) {
        R(3) = R(31) + 108;
        BL(0x80850354u, addToList__13BasicColliderFv_800DAE80);
        NV_R(31, R(31) + 224);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x80850380: (empty; no StateID or vtable here refers to it) (by use) */
static void lw_noop_50380(GM_CTX) {
    return;
}

/* 0x80850390: probably the model's matrix (setDrawMatrix / calcWorld); calls lw_4fcf0, PSMTXTrans_801C0BD0, applyRotationX__4mMtxFPs, applyRotationY__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; fields + 172, + 176, + 180, + 256, + 258, + 1008, + 2244 (by use) */
static void lw_calcModel_390(GM_CTX) {
    I2_FN(0x80850390u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x808503A8u, hle_fn_2_E2540);
    R(3) = 0x80430000u;
    R(4) = 0x80940000u;
    LFS(1, F_1_BB90);
    R(3) = R(31) + 124;
    LFS(0, F_0_25);
    LFS(2, R(31) + AC_POS_Y);
    FS(0, F(1) * F(0));
    LFS(3, R(31) + AC_POS_Z);
    LFS(1, R(31) + AC_POS_X);
    STFS(sp + 20, 1);
    FS(3, F(3) - F(0));
    STFS(sp + 24, 2);
    STFS(sp + 28, 3);
    BL(0x808503E0u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, (R(31) + AC_ANGLE_X));
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x808503F4u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Y));
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80850408u, hle_applyRotationY__4mMtxFPs);
    R(0) = (int16_t)ld16(base, (R(31) + 2244));
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x8085041Cu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x80850428u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(5) = 0x809A0000u;
    R(0) = gm_u8(LW_BSS_C048);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80940000u;
        R(4) = 0x809A0000u;
        LFS(0, F_1_9280);
        R(3) = R(4) - 16308;
        R(0) = 1;
        STFS(LW_BSS_C04C, 0);
        STFS(R(3) + 4, 0);
        STFS(R(3) + 8, 0);
        gm_set_u8(R(5) - 16312, (uint8_t)R(0));
    }
    R(3) = R(31) + 1008;
    R(4) = LW_BSS_C04C;
    BL(0x8085046Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1008;
    R(4) = 0;
    BL(0x80850478u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1008);
    R(3) = R(31) + 1008;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8085048Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808504A0: not read further (by use): no calls; fields + 2246 */
static void lw_504a0(GM_CTX) {
    R(4) = (int16_t)ld16(base, (R(3) + 2246));
    if (CMPS(R(4), 0) < 0) {
        { uint32_t a_ = R(4); R(0) = a_ + 0x4u; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 1)) {
            st16(base, (R(3) + 2246), R(0));
            return;
        }
        R(0) = 0;
        st16(base, (R(3) + 2246), R(0));
        return;
    }
    { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFCu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 0)) {
        R(0) = 0;
    }
    st16(base, (R(3) + 2246), R(0));
}

/* 0x808504D0: not read further (by use): calls lw_4ffe0, lw_504a0; fields + 2246 */
static void lw_504d0(GM_CTX) {
    I2_FN(0x808504D0u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(31, R(3));
    BL(0x808504ECu, hle_fn_2_E2830);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        BL(0x808505CCu, hle_fn_2_E2CF0);
        return;
    }
    R(3) = (int16_t)ld16(base, sp + 8);
    R(0) = R(3) + 16384;
    st16(base, sp + 8, R(0));
    R(4) = (int16_t)R(0);
    R(0) = R(4) + 32255;
    R(0) = R(0) & 0xFFFFu;
    if (CMPU(R(0), 0x7BFEu) <= 0) {
        R(4) = (int16_t)ld16(base, (R(31) + 2246));
        R(3) = R(31);
        R(0) = R(4) + 12;
        st16(base, (R(31) + 2246), R(0));
        BL(0x80850528u, hle_fn_2_E2CF0);
        return;
    }
    R(0) = R(4) - 513;
    R(0) = R(0) & 0xFFFFu;
    if (CMPU(R(0), 0x7BFEu) <= 0) {
        R(4) = (int16_t)ld16(base, (R(31) + 2246));
        R(3) = R(31);
        R(0) = R(4) - 12;
        st16(base, (R(31) + 2246), R(0));
        BL(0x80850550u, hle_fn_2_E2CF0);
        return;
    }
    R(0) = R(4) - 32256;
    R(0) = R(0) & 0xFFFFu;
    if (CMPU(R(0), 0x400u) <= 0) {
        R(3) = R(31);
        BL(0x8085056Cu, hle_fn_2_E2CF0);
        return;
    }
    R(3) = (int16_t)ld16(base, (R(31) + 2246));
    R(0) = R(3) + 72;
    R(0) = R(0) & 0xFFFFu;
    if (CMPU(R(0), 0x90u) > 0) {
        return;
    }
    if (CMPS(R(4), 0) < 0) {
        R(0) = R(4) + 72;
        R(3) = 72;
        R(0) = (int16_t)R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 1)) {
            st16(base, (R(31) + 2246), R(3));
            return;
        }
        { uint32_t a_ = R(0); R(3) = 0x48u - a_; ctx->xer_ca = 0x48u >= a_; }
        st16(base, (R(31) + 2246), R(3));
        return;
    }
    R(0) = R(4) - 72;
    R(3) = -72;
    R(0) = (int16_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 0)) {
        { uint32_t a_ = R(0); R(0) = 0xFFFFFFB8u - a_; ctx->xer_ca = 0xFFFFFFB8u >= a_; }
        R(3) = (int16_t)R(0);
    }
    st16(base, (R(31) + 2246), R(3));
}

/* 0x808505E0: daLiftWaterWheel_c::initializeState_NoDisp (its StateID's, sinit) */
static void lw_initializeState_NoDisp(GM_CTX) {
    R(5) = 0x80970000u;
    { uint32_t ea_ = R(5) - 23940; R(4) = ld32(base, ea_); R(5) = ea_; }
    R(0) = gm_u32(R(5) + 4);
    gm_set_u32(R(3) + 1972, R(0));
    gm_set_u32(R(3) + 1968, R(4));
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(3) + 1976, R(0));
    hle_fn_2_E2B30(ctx, base); return;
}

/* 0x80850600: daLiftWaterWheel_c::finalizeState_NoDisp (its StateID's, sinit) */
static void lw_finalizeState_NoDisp(GM_CTX) {
    return;
}

/* 0x80850610: daLiftWaterWheel_c::executeState_NoDisp (its StateID's, sinit) */
static void lw_executeState_NoDisp(GM_CTX) {
    R(4) = 0x80430000u;
    R(0) = gm_u32(R(3) + 856);
    R(6) = gm_u32(SWITCHFLAGMNG_P);
    R(4) = gm_u32(R(3) + 860);
    R(5) = gm_u32(R(6) + 0);
    R(6) = gm_u32(R(6) + 4);
    R(0) = R(5) & R(0);
    R(4) = R(6) & R(4);
    R(0) = R(4) | R(0);
    CR0(ctx, R(0));
    if ((CR_BIT(ctx, 2))) return;
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = LW_SID_MOVE;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80850650: (empty; no StateID or vtable here refers to it) (by use) */
static void lw_noop_50650(GM_CTX) {
    return;
}

/* 0x80850660: daLiftWaterWheel_c::initializeState_Move (its StateID's, sinit) */
static void lw_initializeState_Move(GM_CTX) {
    I2_FN(0x80850660u);
    gptr sp = gm_frame_sp;
    R(5) = -4096;
    R(4) = 0;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 2248);
    LFS(1, R(3) + 2216);
    LFS(2, R(3) + 2220);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(0, R(3) + 2224);
    STFS(R(3) + AC_POS_X, 1);
    STFS(R(3) + AC_POS_Y, 2);
    STFS(R(3) + AC_POS_Z, 0);
    st16(base, (R(3) + 2244), R(5));
    st16(base, (R(3) + 2246), R(4));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80940000u;
        STFS(sp + 8, 1);
        LFS(1, F_0);
        R(4) = sp + 8;
        STFS(sp + 12, 2);
        R(5) = 1;
        R(6) = 0;
        R(3) = R(3) + 1980;
        BL(0x808506CCu, fn_800C10F0);
        R(3) = R(31) + 1980;
        BL(0x808506D4u, fn_800C1580);
    }
    R(3) = R(31);
    BL(0x808506DCu, hle_fn_2_E2B80);
    R(4) = 0x80970000u;
    { uint32_t ea_ = R(4) - 23928; R(3) = ld32(base, ea_); R(4) = ea_; }
    R(0) = gm_u32(R(4) + 4);
    gm_set_u32(R(31) + 1972, R(0));
    gm_set_u32(R(31) + 1968, R(3));
    R(0) = gm_u32(R(4) + 8);
    gm_set_u32(R(31) + 1976, R(0));
}

/* 0x80850710: daLiftWaterWheel_c::finalizeState_Move (its StateID's, sinit) */
static void lw_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x80850720: daLiftWaterWheel_c::executeState_Move (its StateID's, sinit) */
static void lw_executeState_Move(GM_CTX) {
    I2_FN(0x80850720u);
    gptr sp = gm_frame_sp;
    NV_R(31, LW_RO_9228);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 2236);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 0x80430000u;
        R(0) = gm_u32(R(3) + 856);
        R(6) = gm_u32(SWITCHFLAGMNG_P);
        R(4) = gm_u32(R(3) + 860);
        R(5) = gm_u32(R(6) + 0);
        R(6) = gm_u32(R(6) + 4);
        R(0) = R(5) & R(0);
        R(4) = R(6) & R(4);
        R(0) = R(4) | R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(4) = LW_SID_NODISP;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80850794u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    LFS(0, R(3) + 180);
    LFS(1, R(3) + 176);
    LFS(2, R(3) + 172);
    STFS(sp + 40, 2);
    NV_R(28, (int16_t)ld16(base, (R(3) + 2244)));
    NV_R(29, gm_u8(R(3) + 2248));
    R(3) = R(30);
    STFS(sp + 44, 1);
    STFS(sp + 48, 0);
    BL(0x808507C0u, hle_fn_2_E2D20);
    R(0) = (int16_t)ld16(base, (R(30) + 2246));
    if (CMPS(R(0), -256) < 0) {
        R(0) = -256;
        st16(base, (R(30) + 2246), R(0));
    } else {
        if (CMPS(R(0), 256) > 0) {
            R(0) = 256;
            st16(base, (R(30) + 2246), R(0));
        }
    }
    R(4) = (int16_t)ld16(base, (R(30) + 2246));
    R(0) = 0x43300000u;
    gm_set_u32(sp + 56, R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    R(3) = (uint32_t)-(int32_t)R(4);
    { uint32_t ea_ = (R(31) + 104); FU(1) = ld64(base, ea_); }
    R(0) = R(3) ^ 0x80000000u;
    gm_set_u32(sp + 60, R(0));
    R(5) = (int16_t)ld16(base, (R(30) + 2244));
    { uint32_t ea_ = sp + 56; FU(0) = ld64(base, ea_); }
    R(3) = R(5) + R(4);
    LFS(2, R(31) + 60);
    FS(3, F(0) - F(1));
    LFS(1, R(31) + 92);
    LFS(0, R(31) + 96);
    st16(base, (R(30) + 2244), R(3));
    FS(2, F(2) * F(3));
    FS(1, F(1) * F(2));
    FS(1, F(1) / F(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30) + 1980;
        BL(0x80850840u, fn_800C1510);
        R(3) = R(30) + 1980;
        BL(0x80850848u, fn_800C1230);
        R(3) = sp + 32;
        R(4) = R(30) + 1980;
        BL(0x80850854u, fn_800C12B0);
        LFS(0, sp + 32);
        STFS(R(30) + AC_POS_X, 0);
        LFS(0, sp + 36);
        STFS(R(30) + AC_POS_Y, 0);
    } else {
        LFS(0, R(30) + AC_POS_X);
        FS(0, F(0) + F(1));
        STFS(R(30) + AC_POS_X, 0);
    }
    R(3) = gm_u32(R(30) + 2240);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(3) - 1;
        gm_set_u32(R(30) + 2240, R(0));
    }
    R(3) = R(30);
    BL(0x80850890u, hle_fn_2_E2590);
    R(3) = R(30);
    BL(0x80850898u, hle_fn_2_E29F0);
    if (CMPS(R(3), 0) != 0) {
        LFS(2, sp + 40);
        R(0) = 0;
        LFS(1, sp + 44);
        R(3) = R(30);
        LFS(0, sp + 48);
        st16(base, (R(30) + 2244), R(28));
        st16(base, (R(30) + 2246), R(0));
        STFS(R(30) + AC_POS_X, 2);
        STFS(R(30) + AC_POS_Y, 1);
        STFS(R(30) + AC_POS_Z, 0);
        BL(0x808508CCu, hle_fn_2_E2590);
        if (CMPS(R(29), 0) != 0) {
            LFS(1, sp + 44);
            R(3) = R(30) + 1980;
            LFS(0, sp + 40);
            R(4) = sp + 24;
            STFS(sp + 24, 0);
            STFS(sp + 28, 1);
            BL(0x808508F0u, fn_800C12D0);
        }
        R(0) = gm_u32(R(30) + 2240);
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u32(R(30) + 2232);
            if (CMPS(R(0), 0) == 0) {
                LFS(1, R(30) + 2228);
                LFS(0, R(31) + 56);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = 16;
                    gm_set_u32(R(30) + 2240, R(0));
                    R(4) = 0x80430000u;
                    R(3) = sp + 16;
                    NV_R(29, gm_u32(DAUDIO_G_PSNDOBJMAP));
                    R(4) = R(30) + AC_POS_X;
                    BL(0x80850934u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
                    R(3) = R(29);
                    R(5) = sp + 16;
                    R(4) = 692;
                    R(6) = 0;
                    BL(0x80850948u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
                }
            }
        }
        R(0) = 1;
        gm_set_u32(R(30) + 2232, R(0));
    } else {
        R(0) = 0;
        gm_set_u32(R(30) + 2232, R(0));
    }
    NV_R(29, (int16_t)ld16(base, (R(30) + 2246)));
    R(0) = 0x43300000u;
    gm_set_u32(sp + 56, R(0));
    R(0) = R(29) ^ 0x80000000u;
    { uint32_t ea_ = (R(31) + 104); FU(1) = ld64(base, ea_); }
    gm_set_u32(sp + 60, R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    { uint32_t ea_ = sp + 56; FU(0) = ld64(base, ea_); }
    FS(0, F(0) - F(1));
    STFS(R(30) + 2228, 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + 2232);
        if (CMPS(R(0), 0) == 0) {
            R(3) = 0x80430000u;
            NV_R(31, gm_u32(R(30) + 0));
            NV_R(28, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(3) = sp + 8;
            R(4) = R(30) + AC_POS_X;
            BL(0x808509ACu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(28);
            R(5) = R(31);
            R(7) = R(29);
            R(6) = sp + 8;
            R(4) = 691;
            R(8) = 0;
            BL(0x808509C8u, fn_801995A0);
        }
    }
    R(3) = R(30);
    BL(0x808509D0u, hle_fn_2_E2AD0);
    R(3) = R(30);
    BL(0x808509D8u, hle_fn_2_E2680);
}

/* 0x80850A00: a tail call to fn_2_E3360_80850B10 (no StateID or vtable here refers to it) (by use) */
static void lw_thunk_50a00(GM_CTX) {
    hle_fn_2_E3360(ctx, base); return;
}

/* 0x80850A10: not read further (by use): no calls */
static void lw_50a10(GM_CTX) {
    LFS(2, R(4) + 0);
    LFS(1, R(4) + 4);
    LFS(0, R(4) + 8);
    STFS(R(3) + FB_VTABLE, 2);
    STFS(R(3) + 100, 1);
    STFS(R(3) + 104, 0);
}

/* 0x80850A30: probably the model's matrix (setDrawMatrix / calcWorld); calls PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d ..; fields + 32, + 96, + 100, + 104 (by use) */
static void lw_calcModel_a30(GM_CTX) {
    I2_FN(0x80850A30u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    R(0) = 0;
    LFS(0, F_1_9280);
    NV_R(31, R(3));
    LFS(3, R(3) + 104);
    LFS(2, R(3) + 100);
    LFS(1, R(3) + FB_VTABLE);
    R(3) = sp + 56;
    STFS(sp + 40, 1);
    STFS(sp + 44, 2);
    STFS(sp + 48, 3);
    st16(base, sp + 20, R(0));
    st16(base, sp + 22, R(0));
    st16(base, sp + 24, R(0));
    STFS(sp + 28, 0);
    STFS(sp + 32, 0);
    STFS(sp + 36, 0);
    BL(0x80850A88u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = sp + 56;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80850A9Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = sp + 56;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80850AB0u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = sp + 56;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80850AC4u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 32;
    R(4) = sp + 56;
    BL(0x80850AD0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 32;
    R(4) = sp + 28;
    BL(0x80850ADCu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 32;
    R(4) = 0;
    BL(0x80850AE8u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 32);
    R(3) = R(31) + 32;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80850AFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80850B10: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void lw_createModel_b10(GM_CTX) {
    I2_FN(0x80850B10u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, LW_PROFILE);
    NV_R(30, R(3));
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80850B48u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 36;
    R(3) = R(3) + 4;
    BL(0x80850B60u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 28, R(3));
    R(3) = R(30) + 28;
    R(4) = R(31) + 92;
    BL(0x80850B70u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(5) = R(30);
    R(3) = R(30) + 32;
    R(4) = sp + 8;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80850B90u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 32;
    BL(0x80850B98u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30);
    BL(0x80850BA0u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80850BC0: daLiftWaterWheel_c::dtor (vtable 0x8096A2A8 + 0x48) */
static void lw_dtor(GM_CTX) {
    I2_FN(0x80850BC0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(28);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x7BCu; ctx->xer_ca = R(31) < a_; }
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
                            BL(0x80850C1Cu, hle___dt__15dStateMgrBase_cFv);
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
                            BL(0x80850C38u, hle___dt__15dStateMgrBase_cFv);
                        }
                    }
                }
            }
        }
        R(3) = R(31);
        R(4) = D_8076F3D0;
        R(5) = 8;
        R(6) = 7;
        BL(0x80850C50u, __destroy_arr_802DCA98);
    }
    R(3) = R(28) + 1072;
    R(4) = FN_LW_4F790;
    R(5) = 224;
    R(6) = 4;
    BL(0x80850C68u, __destroy_arr_802DCA98);
    R(3) = R(28) + 1008;
    R(4) = -1;
    BL(0x80850C74u, hle___dt__Q23m3d5mdl_cFv);
    R(3) = R(28) + 976;
    R(4) = -1;
    BL(0x80850C80u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(28);
    R(4) = 0;
    BL(0x80850C8Cu, __dt__13dActorState_cFv_800671B0);
    if (CMPS(R(29), 0) > 0) {
        R(3) = R(28);
        BL(0x80850C9Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(28);
}

/* 0x80850CC0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void lw_sinit(GM_CTX) {
    I2_FN(0x80850CC0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, LW_PROFILE);
    R(3) = R(29) + 336;
    NV_R(27, gm_u32(R(29) + 336));
    R(6) = R(29) + 348;
    R(5) = R(29) + 360;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, LW_BSS_BFC8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 408;
    R(10) = gm_u32(R(29) + 348);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 360);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80850D44u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, LW_DATA_A418);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x80850000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) + 3712;
    R(10) = gm_u32(sp + 56);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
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
    BL(0x80850DACu, __register_global_object_8076D820);
    R(3) = R(29) + 372;
    R(6) = R(29) + 384;
    R(5) = R(29) + 396;
    NV_R(27, gm_u32(R(29) + 372));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 444;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 384);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 396);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80850E0Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 3712;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 64;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 80, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80850E68u, __register_global_object_8076D820);
    R(11) = sp + 112;
}

/* 0x80851000: the profile's build (EN_LIFT_WHEEL): new daEnLw_c, its constructor inlined (the vtable 0x8096A488) */
static void elw_build(GM_CTX) {
    I2_FN(0x80851000u);
    R(3) = 1912;
    BL(0x8085101Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    BL(0x8085102Cu, __ct__13dActorState_cFv_80066FC0);
    NV_R(31, 0);
    gm_set_u8(R(30) + 976, (uint8_t)R(31));
    R(3) = R(30) + 980;
    R(4) = ELW_VTABLE;
    gm_set_u32(R(30) + 96, R(4));
    BL(0x80851048u, __ct__16dHeapAllocator_cFv_80069020);
    gm_set_u32(R(30) + 1008, R(31));
    R(3) = R(30) + 1012;
    BL(0x80851054u, hle___ct__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1076;
    R(6) = 28;
    R(4) = D_8016A740;
    R(5) = D_8016A780;
    R(7) = 4;
    BL(0x80851074u, __construct_array_802DC9A0);
    R(4) = R(30) + 1192;
    R(3) = R(30) + 1204;
    cr_cmp_u(ctx, 0, R(4), R(3));
    gm_set_u32(R(30) + 1188, R(31));
    if (CR_BIT(ctx, 0)) {
        R(0) = R(3) + 3;
        R(0) = R(0) - R(4);
        R(0) = rotl32(R(0), 30) & 0x3FFFFFFFu;
        ctx->ctr = R(0);
        if (CR_BIT(ctx, 0)) {
            for (;;) {
                gm_set_u32(R(4) + 0, R(31));
                R(4) = R(4) + 4;
                ctx->ctr--;
                if (!(ctx->ctr != 0)) break;
                GM_LOOP();
            }
        }
    }
    R(3) = R(30) + 1204;
    R(6) = 64;
    R(4) = D_80169CD0;
    R(5) = D_80169D20;
    R(7) = 4;
    BL(0x808510C8u, __construct_array_802DC9A0);
    R(3) = R(30) + 1460;
    R(6) = 12;
    R(4) = D_8076F520;
    R(5) = D_8076F390;
    R(7) = 4;
    BL(0x808510E8u, __construct_array_802DC9A0);
    R(3) = R(30) + 1520;
    R(6) = 96;
    R(4) = STANDONTOPCOLLIDER___CT;
    R(5) = D_807D6860;
    R(7) = 4;
    BL(0x80851108u, __construct_array_802DC9A0);
    R(3) = R(30);
}

/* 0x80851130: daEnLw_c::create (vtable 0x8096A488 + 0x8) */
static void elw_create(GM_CTX) {
    I2_FN(0x80851130u);
    NV_R(31, ELW_RO_92A0);
    NV_R(30, R(3));
    BL(0x80851154u, hle_fn_2_E3EA0);
    LFS(0, R(31) + 32);
    R(0) = 0;
    STFS(R(30) + AC_SCALE_X, 0);
    R(3) = R(30);
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    st16(base, (R(30) + AC_ANGLE_Z), R(0));
    BL(0x80851174u, hle_fn_2_E3B30);
    R(3) = R(30);
    BL(0x8085117Cu, hle_fn_2_E3D90);
    R(0) = gm_u32(R(30) + FB_PARAM);
    R(5) = R(31) + 28;
    R(3) = R(30) + 916;
    R(0) = rotl32(R(0), 17) & 0x2u;
    R(4) = ELW_SID_MOVE;
    R(0) = (int16_t)ld16(base, (R(5) + R(0)));
    st16(base, (R(30) + 1908), R(0));
    R(12) = gm_u32(R(30) + 916);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808511ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(6) = 0x80970000u;
    { uint32_t ea_ = R(6) - 23460; R(5) = ld32(base, ea_); R(6) = ea_; }
    R(4) = 0x80430000u;
    LFS(1, R(31) + 40);
    R(0) = gm_u32(R(6) + 4);
    R(3) = 1;
    LFS(0, F_80);
    gm_set_u32(R(30) + 1508, R(5));
    FS(0, F(1) + F(0));
    LFS(1, R(31) + 36);
    gm_set_u32(R(30) + 1512, R(0));
    R(0) = gm_u32(R(6) + 8);
    gm_set_u32(R(30) + 1516, R(0));
    STFS(R(30) + 800, 1);
    STFS(R(30) + 804, 1);
    STFS(R(30) + 832, 0);
    STFS(R(30) + 836, 0);
}

/* 0x80851210: daEnLw_c::execute (vtable 0x8096A488 + 0x20) */
static void elw_execute(GM_CTX) {
    I2_FN(0x80851210u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x8085122Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
    } else {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80851250u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31);
        BL(0x80851258u, hle_fn_2_E3C60);
        R(3) = 1;
    }
}

/* 0x80851270: daEnLw_c::draw (vtable 0x8096A488 + 0x2C) */
static void elw_draw(GM_CTX) {
    I2_FN(0x80851270u);
    R(12) = R(3) + 1508;
    BL(0x80851284u, __ptmf_scall_802DCBFC);
    R(3) = 1;
}

/* 0x808512A0: daEnLw_c::doDelete (vtable 0x8096A488 + 0x14) */
static void elw_doDelete(GM_CTX) {
    I2_FN(0x808512A0u);
    BL(0x808512B0u, hle_fn_2_E3BC0);
    R(3) = 1;
}

/* 0x808512D0: a tail call to fn_2_E3CC0_80851470 (no StateID or vtable here refers to it) (by use) */
static void elw_thunk_512d0(GM_CTX) {
    hle_fn_2_E3CC0(ctx, base); return;
}

/* 0x808512E0: not read further (by use): calls init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d */
static void elw_512e0(GM_CTX) {
    I2_FN(0x808512E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(29, R(3) + 1520);
    NV_R(27, R(3));
    NV_R(31, 0x80430000u);
    NV_R(30, ELW_RO_92A0);
    NV_R(28, R(29) + 384);
    for (;;) {
        LFS(1, R(30) + 36);
        R(3) = R(29);
        R(0) = gm_u8(R(31) - 25304);
        R(4) = R(27);
        FU(2) = FU(1);
        gm_set_u8(R(29) + 74, (uint8_t)R(0));
        LFS(3, R(30) + 44);
        R(5) = 0;
        LFS(4, R(30) + 48);
        R(6) = 1;
        LFS(5, R(30) + 52);
        R(7) = 0;
        BL(0x80851340u, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
        NV_R(29, R(29) + 96);
        if (CMPU(R(29), R(28)) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 32;
}

/* 0x80851370: not read further (by use): calls fn_8016A5D0, fn_800DAED0 */
static void elw_51370(GM_CTX) {
    I2_FN(0x80851370u);
    NV_R(30, R(3) + 1204);
    NV_R(29, 0);
    NV_R(28, R(3));
    NV_R(31, R(28));
    for (;;) {
        BL(0x808513A0u, hle_fn_8016A5D0);
        R(0) = gm_u32(R(31) + 1096);
        if (CMPU(R(0), R(3)) != 0) {
            R(12) = gm_u32(R(30) + 0);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x808513C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 64);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 4);
        NV_R(31, R(31) + 28);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    NV_R(29, R(28) + 1520);
    NV_R(30, R(29) + 384);
    for (;;) {
        R(3) = R(29);
        BL(0x808513E4u, fn_800DAED0);
        NV_R(29, R(29) + 96);
        if (CMPU(R(29), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x80851410: not read further (by use): no calls */
static void elw_51410(GM_CTX) {
    I2_FN(0x80851410u);
    NV_R(31, R(3) + 1520);
    NV_R(30, R(31) + 384);
    for (;;) {
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        { ctx->lr = 0x80851440u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, R(31) + 96);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x80851470: probably the model's matrix (setDrawMatrix / calcWorld); calls PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d, calcWorld__Q23m3d5mdl_cFb; fields + 172, + 176, + 180, + 258 (by use) */
static void elw_calcModel_1470(GM_CTX) {
    I2_FN(0x80851470u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(29, R(3) + 1520);
    NV_R(27, R(3));
    NV_R(28, R(29) + 384);
    NV_R(31, R(3) + 1204);
    NV_R(30, R(3) + 1460);
    for (;;) {
        LFS(0, R(27) + AC_POS_Y);
        R(3) = R(27) + 124;
        LFS(2, R(29) + 80);
        LFS(1, R(27) + AC_POS_X);
        FS(2, F(0) + F(2));
        LFS(0, R(29) + 76);
        LFS(3, R(27) + AC_POS_Z);
        FS(1, F(1) + F(0));
        STFS(sp + 20, 3);
        STFS(sp + 16, 2);
        STFS(sp + 12, 1);
        BL(0x808514C8u, PSMTXTrans_801C0BD0);
        R(0) = ld16(base, (R(27) + AC_ANGLE_Y));
        R(3) = R(27) + 124;
        st16(base, sp + 8, R(0));
        R(4) = sp + 8;
        BL(0x808514DCu, hle_applyRotationY__4mMtxFPs);
        R(3) = R(31);
        R(4) = R(27) + 124;
        BL(0x808514E8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(31);
        R(4) = R(30);
        BL(0x808514F4u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        R(3) = R(31);
        R(4) = 0;
        BL(0x80851500u, hle_calcWorld__Q23m3d5mdl_cFb);
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80851514u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(29, R(29) + 96);
        NV_R(30, R(30) + 12);
        cr_cmp_u(ctx, 0, R(29), R(28));
        NV_R(31, R(31) + 64);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
}

/* 0x80851540: not read further (by use): calls CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf; fields + 260 */
static void elw_51540(GM_CTX) {
    I2_FN(0x80851540u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(4) = 0x80940000u;
    R(5) = 0x80940000u;
    NV_R(28, R(3) + 1520);
    NV_R(29, (int16_t)ld16(base, (R(3) + AC_ANGLE_Z)));
    LFS(31, F_96);
    NV_R(27, R(28) + 384);
    LFS(30, F_0_00390625_92D8);
    NV_R(31, sp + 10);
    NV_R(30, sp + 8);
    for (;;) {
        st16(base, sp + 10, R(29));
        { uint32_t ea_ = (R(31) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
        FS(1, F(30) * F(0));
        BL(0x80851598u, hle_CosFIdx__Q24nw4r4mathFf);
        FS(0, F(1) * F(31));
        st16(base, sp + 8, R(29));
        STFS(sp + 16, 0);
        { uint32_t ea_ = (R(30) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
        FS(1, F(30) * F(0));
        BL(0x808515B0u, hle_SinFIdx__Q24nw4r4mathFf);
        LFS(0, sp + 16);
        FS(1, F(1) * F(31));
        STFS(R(28) + 76, 0);
        NV_R(29, R(29) + 16384);
        STFS(R(28) + 80, 1);
        NV_R(28, R(28) + 96);
        cr_cmp_u(ctx, 0, R(28), R(27));
        STFS(sp + 20, 1);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
}

/* 0x80851600: not read further (by use): calls addToList__13BasicColliderFv */
static void elw_51600(GM_CTX) {
    I2_FN(0x80851600u);
    NV_R(31, R(3) + 1520);
    NV_R(30, R(31) + 384);
    for (;;) {
        R(3) = R(31);
        BL(0x80851624u, addToList__13BasicColliderFv_800DAE80);
        NV_R(31, R(31) + 96);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x80851650: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls fn_8016A7F0, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, fn_8016A8E0 (by use) */
static void elw_createModel_1650(GM_CTX) {
    I2_FN(0x80851650u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(4) = ELW_RO_92A0;
    NV_R(29, 0x80970000u);
    LFS(29, R(4) + 64);
    NV_R(26, R(3));
    LFS(30, R(4) + 68);
    NV_R(24, R(3));
    LFS(31, R(4) + 72);
    NV_R(27, ELW_DATA_A468);
    NV_R(28, R(29) - 23428);
    NV_R(25, R(3) + 1076);
    NV_R(23, R(3) + 1188);
    NV_R(22, R(3) + 1204);
    NV_R(21, 0);
    NV_R(30, 0x80370000u);
    NV_R(31, 0x80430000u);
    for (;;) {
        STFS(R(26) + 1460, 29);
        R(3) = R(25);
        R(4) = -1;
        R(6) = 0;
        STFS(R(26) + 1464, 30);
        R(7) = 32;
        R(8) = 0;
        STFS(R(26) + 1468, 31);
        R(5) = gm_u32(R(30) + 31816);
        BL(0x808516E8u, hle_fn_8016A7F0);
        R(3) = gm_u32(R(31) - 24520);
        R(4) = R(28);
        R(5) = R(27);
        R(3) = R(3) + 4;
        BL(0x808516FCu, hle__Z19RetrieveFileFromArcPvPcS0_);
        gm_set_u32(R(24) + 1188, R(3));
        R(3) = R(23);
        R(4) = R(29) - 23428;
        BL(0x8085170Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(22);
        R(5) = R(25);
        R(4) = sp + 8;
        R(6) = 32;
        R(7) = 1;
        R(8) = 0;
        BL(0x8085172Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
        R(3) = R(22);
        BL(0x80851734u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
        R(3) = R(25);
        BL(0x8085173Cu, hle_fn_8016A8E0);
        NV_R(21, R(21) + 1);
        NV_R(25, R(25) + 28);
        cr_cmp_s(ctx, 0, (int32_t)R(21), 4);
        NV_R(24, R(24) + 4);
        NV_R(23, R(23) + 4);
        NV_R(22, R(22) + 64);
        NV_R(26, R(26) + 12);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 64;
}

/* 0x80851790: daEnLw_c::initializeState_Move (its StateID's, sinit) */
static void elw_initializeState_Move(GM_CTX) {
    R(0) = 0;
    st16(base, (R(3) + AC_ANGLE_Z), R(0));
    hle_fn_2_E3E50(ctx, base); return;
}

/* 0x808517A0: daEnLw_c::finalizeState_Move (its StateID's, sinit) */
static void elw_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x808517B0: daEnLw_c::executeState_Move (its StateID's, sinit) */
static void elw_executeState_Move(GM_CTX) {
    R(4) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(0) = (int16_t)ld16(base, (R(3) + 1908));
    R(0) = R(4) + R(0);
    st16(base, (R(3) + AC_ANGLE_Z), R(0));
    hle_fn_2_E3D90(ctx, base); return;
}

/* 0x808517D0: daEnLw_c::dtor (vtable 0x8096A488 + 0x48) */
static void elw_dtor(GM_CTX) {
    I2_FN(0x808517D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 96;
        R(4) = D_807D6860;
        R(6) = 4;
        R(3) = R(3) + 1520;
        BL(0x8085180Cu, __destroy_arr_802DCA98);
        R(3) = R(30) + 1460;
        R(4) = D_8076F390;
        R(5) = 12;
        R(6) = 4;
        BL(0x80851824u, __destroy_arr_802DCA98);
        R(3) = R(30) + 1204;
        R(4) = D_80169D20;
        R(5) = 64;
        R(6) = 4;
        BL(0x8085183Cu, __destroy_arr_802DCA98);
        R(3) = R(30) + 1076;
        R(4) = D_8016A780;
        R(5) = 28;
        R(6) = 4;
        BL(0x80851854u, __destroy_arr_802DCA98);
        R(3) = R(30) + 1012;
        R(4) = -1;
        BL(0x80851860u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 980;
        R(4) = -1;
        BL(0x8085186Cu, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x80851880u, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80851890u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808518B0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void elw_sinit(GM_CTX) {
    I2_FN(0x808518B0u);
    gptr sp = gm_frame_sp;
    R(7) = ELW_PROFILE;
    R(3) = R(7) + 284;
    R(6) = R(7) + 296;
    R(5) = R(7) + 308;
    R(4) = R(7) + 320;
    NV_R(29, 0x809A0000u);
    NV_R(30, gm_u32(R(7) + 284));
    R(10) = gm_u32(R(7) + 296);
    R(12) = gm_u32(R(3) + 4);
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) - 16280;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(7) + 308);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 8, R(30));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80851934u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) - 16280;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, ELW_DATA_A5A8);
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(10) = gm_u32(sp + 20);
    R(4) = D_808519C0;
    R(9) = gm_u32(sp + 24);
    R(5) = ELW_BSS_C058;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) - 16280, R(30));
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808519A0u, __register_global_object_8076D820);
}

/* 0x80851B40: the profile's build (LIFT_ZEN_HAMMER): new daLiftZenHammer_c, its constructor inlined (the vtable 0x8096A618) */
static void lzh_build(GM_CTX) {
    I2_FN(0x80851B40u);
    R(3) = 1504;
    BL(0x80851B58u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80851B68u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 1004;
        R(4) = LZH_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x80851B7Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1032, R(0));
        R(3) = R(31) + 1036;
        BL(0x80851B8Cu, hle_fn_8016A2F0);
        R(3) = R(31) + 1048;
        R(6) = 228;
        R(4) = DBG_CTR_C___CT;
        R(5) = DBG_CTR_C___DT;
        R(7) = 2;
        BL(0x80851BACu, __construct_array_802DC9A0);
    }
    R(3) = R(31);
}

/* 0x80851BD0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void lzh_createModel_1bd0(GM_CTX) {
    I2_FN(0x80851BD0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 1004;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80851C04u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80970000u);
    R(5) = LZH_DATA_A5EC;
    R(4) = R(31) - 23032;
    R(3) = R(3) + 4;
    BL(0x80851C24u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1032, R(3));
    R(3) = R(30) + 1032;
    R(4) = R(31) - 23032;
    BL(0x80851C34u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1036;
    R(4) = sp + 8;
    R(5) = R(30) + 1004;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80851C54u, hle_fn_8016A3A0);
    R(3) = R(30) + 1036;
    BL(0x80851C5Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1004;
    BL(0x80851C64u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80851C80: daLiftZenHammer_c::draw (vtable 0x8096A618 + 0x2C) */
static void lzh_draw(GM_CTX) {
    I2_FN(0x80851C80u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    R(3) = R(3) + 124;
    BL(0x80851CA8u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80851CBCu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1036;
    R(4) = R(31) + 124;
    BL(0x80851CC8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1036;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x80851CD4u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(12) = gm_u32(R(31) + 1036);
    R(3) = R(31) + 1036;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80851CE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80851D00: not read further (by use): calls lzh_createModel_1bd0, fn_80062600 */
static void lzh_51d00(GM_CTX) {
    I2_FN(0x80851D00u);
    gptr sp = gm_frame_sp;
    R(4) = LZH_RO_92F0;
    LFS(3, R(4) + 0);
    NV_R(31, R(3));
    LFS(2, R(4) + 4);
    LFS(1, R(4) + 8);
    LFS(0, R(4) + 12);
    STFS(R(3) + 800, 3);
    STFS(R(3) + 804, 2);
    STFS(R(3) + 792, 1);
    STFS(R(3) + 796, 0);
    BL(0x80851D40u, hle_fn_2_E4420);
    R(3) = R(31);
    R(4) = R(31) + 1048;
    R(5) = R(31) + 1504;
    R(6) = LZH_BSS_C0A8;
    BL(0x80851D58u, fn_80062600);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80851D70: daLiftZenHammer_c::dtor (vtable 0x8096A618 + 0x48) */
static void lzh_dtor(GM_CTX) {
    I2_FN(0x80851D70u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 228;
        R(4) = DBG_CTR_C___DT;
        R(6) = 2;
        R(3) = R(3) + 1048;
        BL(0x80851DACu, __destroy_arr_802DCA98);
        R(3) = R(30) + 1036;
        R(4) = -1;
        BL(0x80851DB8u, hle_fn_8016A340);
        R(3) = R(30) + 1004;
        R(4) = -1;
        BL(0x80851DC4u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x80851DD8u, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80851DE8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80851E10: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void lzh_sinit(GM_CTX) {
    I2_FN(0x80851E10u);
    gptr sp = gm_frame_sp;
    R(7) = 0x809A0000u;
    R(8) = LZH_RO_92F0;
    LFS(6, R(8) + 16);
    R(6) = R(7) - 16216;
    LFS(5, R(8) + 20);
    LFS(4, R(8) + 24);
    LFS(3, R(8) + 28);
    R(4) = FN_LZH_51EB0;
    LFS(2, R(8) + 4);
    R(5) = LZH_BSS_C098;
    LFS(1, R(8) + 32);
    R(3) = 0;
    LFS(0, R(8) + 36);
    STFS(sp + 32, 6);
    STFS(sp + 36, 5);
    STFS(LZH_BSS_C0A8, 6);
    STFS(R(6) + 4, 5);
    STFS(sp + 24, 5);
    STFS(sp + 28, 4);
    STFS(R(6) + 8, 5);
    STFS(R(6) + 12, 4);
    STFS(sp + 16, 3);
    STFS(sp + 20, 2);
    STFS(R(6) + 16, 3);
    STFS(R(6) + 20, 2);
    STFS(sp + 8, 1);
    STFS(sp + 12, 0);
    STFS(R(6) + 24, 1);
    STFS(R(6) + 28, 0);
    BL(0x80851EA0u, __register_global_object_8076D820);
}

/* 0x80851EB0: not read further (by use): calls __destroy_arr */
static void lzh_51eb0(GM_CTX) {
    R(3) = LZH_BSS_C0A8;
    R(5) = 16;
    R(4) = D_807D6330;
    R(6) = 2;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* 0x80851ED0: the profile's build (LIFT_ZEN_KAITEN_KANAAMI): new daLiftZenKaitenKanaami_c, its constructor inlined (the vtable 0x8096A768) */
static void lzkk_build(GM_CTX) {
    I2_FN(0x80851ED0u);
    R(3) = 1280;
    BL(0x80851EE8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80851EF8u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 1004;
        R(4) = LZKK_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x80851F0Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1032, R(0));
        R(3) = R(31) + 1036;
        BL(0x80851F1Cu, hle_fn_8016A2F0);
        R(3) = R(31) + 1048;
        R(6) = 228;
        R(4) = DBG_CTR_C___CT;
        R(5) = DBG_CTR_C___DT;
        R(7) = 1;
        BL(0x80851F3Cu, __construct_array_802DC9A0);
    }
    R(3) = R(31);
}

/* 0x80851F60: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void lzkk_createModel_1f60(GM_CTX) {
    I2_FN(0x80851F60u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 1004;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80851F94u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80970000u);
    R(5) = LZKK_DATA_A72C;
    R(4) = R(31) - 22704;
    R(3) = R(3) + 4;
    BL(0x80851FB4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1032, R(3));
    R(3) = R(30) + 1032;
    R(4) = R(31) - 22704;
    BL(0x80851FC4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1036;
    R(4) = sp + 8;
    R(5) = R(30) + 1004;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80851FE4u, hle_fn_8016A3A0);
    R(3) = R(30) + 1036;
    BL(0x80851FECu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1004;
    BL(0x80851FF4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80852010: daLiftZenKaitenKanaami_c::draw (vtable 0x8096A768 + 0x2C) */
static void lzkk_draw(GM_CTX) {
    I2_FN(0x80852010u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    R(3) = R(3) + 124;
    BL(0x80852038u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x8085204Cu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1036;
    R(4) = R(31) + 124;
    BL(0x80852058u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1036;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x80852064u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(12) = gm_u32(R(31) + 1036);
    R(3) = R(31) + 1036;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80852078u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80852090: not read further (by use): calls lzkk_createModel_1f60, fn_80062600 */
static void lzkk_52090(GM_CTX) {
    I2_FN(0x80852090u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(4) = 0x80940000u;
    LFS(1, F_0_9318);
    NV_R(31, R(3));
    LFS(0, F_384);
    STFS(R(3) + 800, 1);
    STFS(R(3) + 804, 1);
    STFS(R(3) + 792, 0);
    STFS(R(3) + 796, 0);
    BL(0x808520C8u, hle_fn_2_E47B0);
    R(3) = R(31);
    R(4) = R(31) + 1048;
    R(5) = R(31) + 1276;
    R(6) = LZKK_BSS_C0D8;
    BL(0x808520E0u, fn_80062600);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80852100: daLiftZenKaitenKanaami_c::dtor (vtable 0x8096A768 + 0x48) */
static void lzkk_dtor(GM_CTX) {
    I2_FN(0x80852100u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 228;
        R(4) = DBG_CTR_C___DT;
        R(6) = 1;
        R(3) = R(3) + 1048;
        BL(0x8085213Cu, __destroy_arr_802DCA98);
        R(3) = R(30) + 1036;
        R(4) = -1;
        BL(0x80852148u, hle_fn_8016A340);
        R(3) = R(30) + 1004;
        R(4) = -1;
        BL(0x80852154u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x80852168u, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80852178u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808521A0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void lzkk_sinit(GM_CTX) {
    I2_FN(0x808521A0u);
    gptr sp = gm_frame_sp;
    R(7) = 0x809A0000u;
    R(3) = LZKK_RO_9318;
    LFS(3, R(3) + 8);
    R(6) = R(7) - 16168;
    LFS(2, R(3) + 12);
    LFS(1, R(3) + 16);
    LFS(0, R(3) + 20);
    R(4) = FN_LZKK_52220;
    STFS(sp + 16, 3);
    R(5) = LZKK_BSS_C0C8;
    R(3) = 0;
    STFS(sp + 20, 2);
    STFS(LZKK_BSS_C0D8, 3);
    STFS(R(6) + 4, 2);
    STFS(sp + 8, 1);
    STFS(sp + 12, 0);
    STFS(R(6) + 8, 1);
    STFS(R(6) + 12, 0);
    BL(0x80852204u, __register_global_object_8076D820);
}

/* 0x80852220: not read further (by use): calls __destroy_arr */
static void lzkk_52220(GM_CTX) {
    R(3) = LZKK_BSS_C0D8;
    R(5) = 16;
    R(4) = D_807D6330;
    R(6) = 1;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* 0x80852240: the profile's build (LIFT_ZEN_KAIHEI): new daLiftZenKaihei_c, its constructor inlined (the vtable 0x8096A8A8) */
static void lzk_build(GM_CTX) {
    I2_FN(0x80852240u);
    R(3) = 1424;
    BL(0x80852260u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80852270u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(30) + 976;
        R(4) = LZK_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x80852284u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1004, R(31));
        R(3) = R(30) + 1008;
        BL(0x80852294u, hle_fn_8016A2F0);
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 1020, R(3));
        R(3) = R(30) + 1032;
        gm_set_u32(R(30) + 1024, R(31));
        gm_set_u32(R(30) + 1028, R(31));
        BL(0x808522B0u, hle___ct__12mAllocator_cFv);
        NV_R(29, R(30) + 1064);
        R(3) = D_80329518;
        gm_set_u32(R(30) + 1020, R(3));
        gm_set_u32(R(30) + 1060, R(31));
        R(3) = LZK_DATA_6B68;
        R(6) = STATE_ID_CHK_VT;
        gm_set_u32(R(30) + 1064, R(3));
        R(7) = LZK_DATA_6B98;
        R(4) = R(29) + 4;
        gm_set_u32(R(30) + 1068, R(6));
        R(3) = LZK_DATA_6BB0;
        R(5) = R(29) + 8;
        gm_set_u32(R(30) + 1072, R(7));
        R(6) = DSTATEBASE_C_MNOSTATE;
        gm_set_u32(R(30) + 1076, R(3));
        R(3) = R(29) + 24;
        gm_set_u32(R(29) + 16, R(29));
        gm_set_u32(R(30) + 1084, R(31));
        BL(0x80852314u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
        R(3) = R(30) + 1184;
        R(4) = LZK_DATA_6B38;
        gm_set_u32(R(29) + 0, R(4));
        BL(0x80852328u, hle___ct__9dBg_ctr_cFv);
    }
    R(3) = R(30);
}

/* 0x80852350: not read further (by use): calls HurtMarioBecauseOfBeingSquashed, HurtMarioBecauseOfBeingSquashed; fields + 1160 */
static void lzk_52350(GM_CTX) {
    R(0) = gm_u8(R(4) + 908);
    R(6) = R(3);
    if (CMPU(R(0), 0x1u) != 0) return;
    R(5) = 0x80940000u;
    LFS(1, R(3) + 1160);
    LFS(0, F_0_9334);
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

/* 0x80852394: (empty; no StateID or vtable here refers to it) (by use) */
static void lzk_noop_52394(GM_CTX) {
    return;
}

/* 0x808523A0: not read further (by use): calls HurtMarioBecauseOfBeingSquashed, HurtMarioBecauseOfBeingSquashed; fields + 1160 */
static void lzk_523a0(GM_CTX) {
    R(0) = gm_u8(R(4) + 908);
    R(6) = R(3);
    if (CMPU(R(0), 0x1u) != 0) return;
    R(5) = 0x80940000u;
    LFS(1, R(3) + 1160);
    LFS(0, F_0_9334);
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

/* 0x808523E4: (empty; no StateID or vtable here refers to it) (by use) */
static void lzk_noop_523e4(GM_CTX) {
    return;
}

/* 0x808523F0: not read further (by use): no calls; fields + 1160 */
static void lzk_523f0(GM_CTX) {
    R(4) = 0x80940000u;
    LFS(1, R(3) + 1160);
    LFS(0, F_0_9334);
    cr_fcmp(ctx, 0, F(1), F(0));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 2) & 0x1u;
}

/* 0x80852410: not read further (by use): no calls; fields + 1160 */
static void lzk_52410(GM_CTX) {
    R(4) = 0x80940000u;
    LFS(1, R(3) + 1160);
    LFS(0, F_0_9334);
    cr_fcmp(ctx, 0, F(1), F(0));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 1) & 0x1u;
}

/* 0x80852430: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc .. (by use) */
static void lzk_createModel_2430(GM_CTX) {
    I2_FN(0x80852430u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80852468u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(30, 0x80970000u);
    R(5) = LZK_DATA_A87C;
    R(4) = R(30) - 22376;
    R(3) = R(3) + 4;
    BL(0x80852488u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1004, R(3));
    R(3) = R(29) + 1004;
    R(4) = R(30) - 22376;
    BL(0x80852498u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1008;
    R(4) = sp + 16;
    R(5) = R(29) + 976;
    R(6) = 296;
    R(7) = 1;
    R(8) = 0;
    BL(0x808524BCu, hle_fn_8016A3A0);
    R(3) = R(29) + 1008;
    BL(0x808524C4u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1004;
    R(4) = R(30) - 22376;
    BL(0x808524D0u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1020;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 976;
    R(7) = 0;
    R(8) = 1;
    BL(0x808524F4u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    R(3) = R(29) + 976;
    BL(0x808524FCu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80852520: probably an animation bound (bind / bindAnim); calls GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii; fields + 1008 (by use) */
static void lzk_setAnim_2520(GM_CTX) {
    I2_FN(0x80852520u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80970000u;
    NV_R(31, R(4));
    R(4) = R(5) - 22376;
    NV_R(30, R(3));
    R(3) = R(3) + 1004;
    BL(0x8085254Cu, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(7) = R(31);
    R(3) = R(30) + 1020;
    R(4) = R(30) + 1008;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80852568u, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
    R(12) = gm_u32(R(30) + 1008);
    R(3) = R(30) + 1008;
    R(4) = R(30) + 1020;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80852580u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808525A0: not read further (by use): no calls; fields + 1416 */
static void lzk_525a0(GM_CTX) {
    R(0) = gm_u8(R(3) + 1416);
    if (CMPS(R(0), 0) == 0) return;
    { uint32_t ea_ = R(3) + 1020; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808525BC: (empty; no StateID or vtable here refers to it) (by use) */
static void lzk_noop_525bc(GM_CTX) {
    return;
}

/* 0x808525C0: not read further (by use): calls fn_80166380, getEntryField28__Q23m3d8anmClrFv, lzk_setAnim_2520, setFrameForEntry__Q23m3d8anmClrFfi; fields + 1064, + 1164, + 1180, + 1416 */
static void lzk_525c0(GM_CTX) {
    I2_FN(0x808525C0u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    NV_R(31, R(3));
    NV_R(30, gm_u8(R(3) + 1416));
    R(3) = R(3) + 1020;
    BL(0x80852608u, fn_80166380);
    FU(31) = FU(1);
    R(3) = R(31) + 1020;
    R(4) = 0;
    BL(0x80852618u, getEntryField28__Q23m3d8anmClrFv_80166360);
    cr_cmp_u(ctx, 0, R(30), 0x1u);
    FS(29, F(1) - F(31));
    FU(30) = FU(1);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 1064);
        R(3) = R(31) + 1064;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x8085263Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_803717E0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80852654u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(0) = gm_u8(R(31) + 1180);
        if (CMPS(R(0), 0) != 0) {
            return;
        }
        R(3) = gm_u32(R(31) + 1164);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 12, R(3));
        R(3) = 0x80940000u;
        { uint32_t ea_ = (R(3) - 27840); FU(1) = ld64(base, ea_); }
        gm_set_u32(sp + 8, R(0));
        { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
        FS(30, F(0) - F(1));
        cr_fcmp(ctx, 0, F(30), F(29));
        if (!CR_BIT(ctx, 0)) {
            return;
        }
        R(3) = R(31);
        R(4) = 3;
        BL(0x808526A4u, hle_fn_2_E4D70);
        FS(1, F(30) + F(31));
        R(3) = R(31) + 1020;
        R(4) = 0;
        BL(0x808526B4u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
        R(0) = 2;
        gm_set_u8(R(31) + 1416, (uint8_t)R(0));
        return;
    }
    if (CMPU(R(30), 0x2u) == 0) {
        R(12) = gm_u32(R(31) + 1064);
        R(3) = R(31) + 1064;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x808526DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_803717E0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x808526F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(0) = gm_u8(R(31) + 1180);
        if (CMPU(R(0), 0x1u) != 0) {
            return;
        }
        R(3) = gm_u32(R(31) + 1164);
        R(0) = 0x43300000u;
        gm_set_u32(sp + 12, R(3));
        R(4) = 0x80940000u;
        R(3) = 0x80940000u;
        { uint32_t ea_ = (R(4) - 27840); FU(2) = ld64(base, ea_); }
        gm_set_u32(sp + 8, R(0));
        LFS(0, R(3) - 27848);
        { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
        FS(1, F(1) - F(2));
        if (!wm_fle(GM_PASS, 1, 0)) {
            return;
        }
        FS(29, F(0) - F(1));
        R(3) = R(31);
        R(4) = 1;
        FS(29, F(29) + F(31));
        BL(0x80852758u, hle_fn_2_E4D70);
        FU(1) = FU(29);
        R(3) = R(31) + 1020;
        R(4) = 0;
        BL(0x80852768u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
        R(0) = 1;
        gm_set_u8(R(31) + 1416, (uint8_t)R(0));
        return;
    }
    R(12) = gm_u32(R(31) + 1064);
    R(3) = R(31) + 1064;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80852788u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_803717E0;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808527A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 1164);
        R(3) = 0x43300000u;
        gm_set_u32(sp + 12, R(0));
        R(4) = 0x80940000u;
        R(0) = gm_u8(R(31) + 1180);
        gm_set_u32(sp + 8, R(3));
        { uint32_t ea_ = (R(4) - 27840); FU(1) = ld64(base, ea_); }
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
        FS(28, F(0) - F(1));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0x80940000u;
            LFS(0, F_35);
            if (wm_fle(GM_PASS, 28, 0)) {
                FS(28, F(0) - F(28));
                R(3) = R(31);
                R(4) = 1;
                FS(28, F(28) + F(31));
                BL(0x80852804u, hle_fn_2_E4D70);
                FU(1) = FU(28);
                R(3) = R(31) + 1020;
                R(4) = 0;
                BL(0x80852814u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
                R(0) = 1;
                gm_set_u8(R(31) + 1416, (uint8_t)R(0));
                return;
            }
            R(3) = R(31);
            R(4) = 3;
            BL(0x8085282Cu, hle_fn_2_E4D70);
            FU(1) = FU(31);
            R(3) = R(31) + 1020;
            R(4) = 0;
            BL(0x8085283Cu, hle_setFrameForEntry__Q23m3d8anmClrFfi);
            R(0) = 2;
            gm_set_u8(R(31) + 1416, (uint8_t)R(0));
            return;
        }
        cr_fcmp(ctx, 0, F(28), F(29));
        if (CR_BIT(ctx, 0)) {
            R(3) = R(31);
            R(4) = 3;
            BL(0x8085285Cu, hle_fn_2_E4D70);
            FS(1, F(28) + F(31));
            R(3) = R(31) + 1020;
            R(4) = 0;
            BL(0x8085286Cu, hle_setFrameForEntry__Q23m3d8anmClrFfi);
            R(0) = 2;
            gm_set_u8(R(31) + 1416, (uint8_t)R(0));
            return;
        }
        R(3) = R(31);
        R(4) = 1;
        BL(0x80852884u, hle_fn_2_E4D70);
        FU(1) = FU(30);
        R(3) = R(31) + 1020;
        R(4) = 0;
        BL(0x80852894u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
        R(0) = 1;
        gm_set_u8(R(31) + 1416, (uint8_t)R(0));
        return;
    }
    R(0) = gm_u8(R(31) + 1180);
    if (CMPU(R(0), 0x1u) == 0) {
        R(3) = R(31);
        R(4) = 3;
        BL(0x808528B8u, hle_fn_2_E4D70);
        FU(1) = FU(31);
        R(3) = R(31) + 1020;
        R(4) = 0;
        BL(0x808528C8u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
        R(0) = 2;
        gm_set_u8(R(31) + 1416, (uint8_t)R(0));
        return;
    }
    R(3) = R(31);
    R(4) = 1;
    BL(0x808528E0u, hle_fn_2_E4D70);
    FU(1) = FU(30);
    R(3) = R(31) + 1020;
    R(4) = 0;
    BL(0x808528F0u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
    R(0) = 1;
    gm_set_u8(R(31) + 1416, (uint8_t)R(0));
}

/* 0x80852930: not read further (by use): no calls; fields + 172, + 176, + 1181 */
static void lzk_52930(GM_CTX) {
    R(0) = gm_u8(R(3) + 1181);
    if (CMPS(R(0), 0) == 0) {
        LFS(0, R(3) + 172);
        STFS(R(3) + 1412, 0);
        return;
    }
    LFS(0, R(3) + 176);
    STFS(R(3) + 1412, 0);
}

/* 0x80852960: not read further (by use): no calls; fields + 1156, + 1181, + 1412 */
static void lzk_52960(GM_CTX) {
    R(0) = gm_u8(R(3) + 1181);
    LFS(1, R(3) + 1156);
    LFS(0, R(3) + 1412);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    FS(0, F(0) + F(1));
    if (CR_BIT(ctx, 2)) {
        STFS(R(3) + 172, 0);
        return;
    }
    STFS(R(3) + 176, 0);
}

/* 0x80852990: not read further (by use): calls fn_800D7880; fields + 916 */
static void lzk_52990(GM_CTX) {
    I2_FN(0x80852990u);
    R(0) = rotl32(R(4), 20) & 0xFu;
    CR0(ctx, R(0));
    NV_R(31, R(3));
    if (CR_BIT(ctx, 2)) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = LZK_SID_STILL;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808529C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(3) = R(3) + 1064;
        BL(0x808529D0u, hle_fn_800D7880);
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LZK_SID_MOVENORMAL;
        ctx->ctr = R(12);
        { ctx->lr = 0x808529ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80852A00: daLiftZenKaihei_c::create (vtable 0x8096A8A8 + 0x8) */
static void lzk_create(GM_CTX) {
    I2_FN(0x80852A00u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    NV_R(30, gm_u32(R(3) + FB_PARAM));
    NV_R(27, R(3));
    R(3) = R(3) + 1064;
    NV_R(29, rotl32(R(30), 20) & 0xFu);
    NV_R(28, rotl32(R(30), 8) & 0x1u);
    R(4) = R(29);
    NV_R(31, LZK_RO_9330);
    R(5) = R(28) + 2;
    R(6) = rotl32(R(30), 16) & 0xFu;
    R(7) = rotl32(R(30), 12) & 0xFu;
    R(8) = rotl32(R(30), 24) & 0x3u;
    BL(0x80852A48u, hle_fn_800D77D0);
    R(3) = R(27);
    BL(0x80852A50u, hle_fn_2_E5180);
    if (CMPS(R(28), 0) == 0) {
        R(0) = 0x43300000u;
        gm_set_u32(sp + 12, R(29));
        { uint32_t ea_ = (R(31) + 16); FU(3) = ld64(base, ea_); }
        gm_set_u32(sp + 8, R(0));
        LFS(1, R(31) + 28);
        { uint32_t ea_ = sp + 8; FU(2) = ld64(base, ea_); }
        LFS(0, R(31) + 24);
        FS(2, F(2) - F(3));
        FS(1, F(1) * F(2));
        FS(6, F(0) - F(1));
    } else {
        R(0) = 0x43300000u;
        gm_set_u32(sp + 20, R(29));
        { uint32_t ea_ = (R(31) + 16); FU(3) = ld64(base, ea_); }
        gm_set_u32(sp + 16, R(0));
        LFS(1, R(31) + 28);
        { uint32_t ea_ = sp + 16; FU(2) = ld64(base, ea_); }
        LFS(0, R(31) + 24);
        FS(2, F(2) - F(3));
        FS(1, F(1) * F(2));
        FS(6, F(0) + F(1));
    }
    R(0) = 0x43300000u;
    gm_set_u32(sp + 28, R(29));
    LFS(5, R(31) + 32);
    R(3) = R(27);
    gm_set_u32(sp + 24, R(0));
    { uint32_t ea_ = (R(31) + 16); FU(2) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
    LFS(0, R(31) + 44);
    FS(3, F(1) - F(2));
    LFS(4, R(31) + 36);
    LFS(1, R(31) + 24);
    LFS(2, R(31) + 40);
    FS(3, F(0) * F(3));
    LFS(0, R(31) + 4);
    STFS(R(27) + 800, 5);
    FS(2, F(2) + F(3));
    STFS(R(27) + 804, 6);
    STFS(R(27) + 792, 4);
    STFS(R(27) + 796, 2);
    STFS(R(27) + 208, 5);
    STFS(R(27) + 212, 1);
    STFS(R(27) + 216, 0);
    BL(0x80852B08u, hle_fn_2_E4C80);
    LFS(1, R(31) + 4);
    LFS(3, R(31) + 36);
    FU(2) = FU(1);
    LFS(4, R(31) + 48);
    R(4) = R(27);
    R(3) = R(27) + 1184;
    R(5) = FN_LZK_52350;
    R(6) = FN_LZK_523A0;
    R(7) = 0;
    R(8) = 3;
    R(9) = 0;
    R(10) = 0;
    BL(0x80852B44u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    R(3) = FN_LZK_523F0;
    R(4) = 0;
    R(5) = FN_LZK_52410;
    R(0) = 1;
    gm_set_u32(R(27) + 1260, R(3));
    R(3) = R(27) + 1184;
    gm_set_u32(R(27) + 1264, R(5));
    gm_set_u32(R(27) + 1268, R(4));
    gm_set_u32(R(27) + 1392, R(0));
    BL(0x80852B74u, hle_entry__9dBg_ctr_cFv);
    R(3) = R(27);
    R(4) = R(30);
    BL(0x80852B80u, hle_fn_2_E51E0);
    R(3) = R(27);
    BL(0x80852B88u, hle_fn_2_E51B0);
    R(11) = sp + 64;
    R(3) = 1;
}

/* 0x80852BB0: daLiftZenKaihei_c::execute (vtable 0x8096A8A8 + 0x20) */
static void lzk_execute(GM_CTX) {
    I2_FN(0x80852BB0u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x80852BCCu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
    } else {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80852BF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31) + 1184;
        BL(0x80852BF8u, hle_calc__9dBg_ctr_cFv);
        R(3) = 1;
    }
}

/* 0x80852C10: daLiftZenKaihei_c::draw (vtable 0x8096A8A8 + 0x2C) */
static void lzk_draw(GM_CTX) {
    I2_FN(0x80852C10u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = sp + 8;
    R(4) = R(31);
    BL(0x80852C30u, hle_Actor_GetVec3WithValuesAdded);
    LFS(1, sp + 8);
    R(3) = R(31) + 124;
    LFS(2, sp + 12);
    LFS(3, sp + 16);
    BL(0x80852C44u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x80852C50u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x80852C5Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(12) = gm_u32(R(31) + 1008);
    R(3) = R(31) + 1008;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80852C70u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80852C90: daLiftZenKaihei_c::doDelete (vtable 0x8096A8A8 + 0x14) */
static void lzk_doDelete(GM_CTX) {
    I2_FN(0x80852C90u);
    R(3) = R(3) + 1184;
    BL(0x80852CA4u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x80852CC0: daLiftZenKaihei_c::initializeState_Still (its StateID's, sinit) */
static void lzk_initializeState_Still(GM_CTX) {
    return;
}

/* 0x80852CD0: daLiftZenKaihei_c::finalizeState_Still (its StateID's, sinit) */
static void lzk_finalizeState_Still(GM_CTX) {
    return;
}

/* 0x80852CE0: daLiftZenKaihei_c::executeState_Still (its StateID's, sinit) */
static void lzk_executeState_Still(GM_CTX) {
    return;
}

/* 0x80852CF0: daLiftZenKaihei_c::initializeState_MoveNormal (its StateID's, sinit) */
static void lzk_initializeState_MoveNormal(GM_CTX) {
    hle_fn_2_E4E10(ctx, base); return;
}

/* 0x80852D00: daLiftZenKaihei_c::finalizeState_MoveNormal (its StateID's, sinit) */
static void lzk_finalizeState_MoveNormal(GM_CTX) {
    return;
}

/* 0x80852D10: daLiftZenKaihei_c::executeState_MoveNormal (its StateID's, sinit) */
static void lzk_executeState_MoveNormal(GM_CTX) {
    I2_FN(0x80852D10u);
    NV_R(31, R(3));
    BL(0x80852D28u, hle_fn_2_E4DF0);
    R(3) = R(31) + 1064;
    BL(0x80852D30u, hle_fn_800D7820);
    R(3) = R(31);
    BL(0x80852D38u, hle_fn_2_E4E10);
    R(3) = R(31);
    BL(0x80852D40u, hle_fn_2_E51B0);
}

/* 0x80852D60: daLiftZenKaihei_c::dtor (vtable 0x8096A8A8 + 0x48) */
static void lzk_dtor(GM_CTX) {
    I2_FN(0x80852D60u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    R(4) = -1;
    R(3) = R(3) + 1184;
    BL(0x80852D90u, hle___dt__9dBg_ctr_cFv);
    { uint32_t a_ = R(30); R(0) = a_ + 0x428u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                CR0(ctx, R(3));
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0;
                    BL(0x80852DB0u, hle___dt__15dStateMgrBase_cFv);
                }
            }
        }
    }
    R(3) = R(30) + 1020;
    R(4) = -1;
    BL(0x80852DBCu, hle___dt__Q23m3d8anmClr_cFv);
    R(3) = R(30) + 1008;
    R(4) = -1;
    BL(0x80852DC8u, hle_fn_8016A340);
    R(3) = R(30) + 976;
    R(4) = -1;
    BL(0x80852DD4u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(30);
    R(4) = 0;
    BL(0x80852DE0u, __dt__13dActorState_cFv_800671B0);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80852DF0u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x80852E10: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void lzk_sinit(GM_CTX) {
    I2_FN(0x80852E10u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, LZK_PROFILE);
    R(3) = R(29) + 552;
    NV_R(27, gm_u32(R(29) + 552));
    R(6) = R(29) + 564;
    R(5) = R(29) + 576;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, LZK_BSS_C0E8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 624;
    R(10) = gm_u32(R(29) + 564);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 576);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80852E94u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, LZK_DATA_AB2C);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x80850000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) + 12240;
    R(10) = gm_u32(sp + 56);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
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
    BL(0x80852EFCu, __register_global_object_8076D820);
    R(3) = R(29) + 588;
    R(6) = R(29) + 600;
    R(5) = R(29) + 612;
    NV_R(27, gm_u32(R(29) + 588));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 660;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 600);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 612);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80852F5Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 12240;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 64;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 80, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80852FB8u, __register_global_object_8076D820);
    R(11) = sp + 112;
}

/* 0x80853150: the profile's build (LIFT_ZEN_SHIRO): new daLiftZenShiro_c, its constructor inlined (the vtable 0x8096AC10) */
static void lzs_build(GM_CTX) {
    I2_FN(0x80853150u);
    R(3) = 1432;
    BL(0x8085316Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8085317Cu, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 976;
        R(4) = LZS_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x80853190u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1004, R(0));
        R(3) = R(31) + 1008;
        BL(0x808531A0u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, R(31) + 1072);
        R(3) = R(30);
        BL(0x808531ACu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = R(31) + 1132;
        R(4) = LZS_DATA_1528;
        gm_set_u32(R(30) + 0, R(4));
        BL(0x808531C0u, hle___ct__9dBg_ctr_cFv);
    }
    R(3) = R(31);
}

/* 0x808531E0: not read further (by use): calls HurtMarioBecauseOfBeingSquashed, HurtMarioBecauseOfBeingSquashed; fields + 1404, + 1427 */
static void lzs_531e0(GM_CTX) {
    R(0) = gm_u8(R(4) + 908);
    R(6) = R(3);
    if (CMPU(R(0), 0x1u) != 0) return;
    R(0) = gm_u8(R(3) + 1427);
    if (CMPS(R(0), 0) == 0) return;
    R(5) = 0x80940000u;
    LFS(1, R(3) + 1404);
    LFS(0, F_0_93B0);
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

/* 0x80853230: (empty; no StateID or vtable here refers to it) (by use) */
static void lzs_noop_53230(GM_CTX) {
    return;
}

/* 0x80853240: not read further (by use): calls HurtMarioBecauseOfBeingSquashed, HurtMarioBecauseOfBeingSquashed; fields + 1404, + 1427 */
static void lzs_53240(GM_CTX) {
    R(0) = gm_u8(R(4) + 908);
    R(6) = R(3);
    if (CMPU(R(0), 0x1u) != 0) return;
    R(0) = gm_u8(R(3) + 1427);
    if (CMPS(R(0), 0) == 0) return;
    R(5) = 0x80940000u;
    LFS(1, R(3) + 1404);
    LFS(0, F_0_93B0);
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

/* 0x80853290: (empty; no StateID or vtable here refers to it) (by use) */
static void lzs_noop_53290(GM_CTX) {
    return;
}

/* 0x808532A0: not read further (by use): calls HurtMarioBecauseOfBeingSquashed, HurtMarioBecauseOfBeingSquashed, HurtMarioBecauseOfBeingSquashed, HurtMarioBecauseOfBeingSquashed; fields + 1404, + 1427 */
static void lzs_532a0(GM_CTX) {
    R(0) = gm_u8(R(4) + 908);
    R(6) = R(3);
    if (CMPU(R(0), 0x1u) != 0) return;
    R(0) = gm_u8(R(3) + 1427);
    if (CMPU(R(0), 0x1u) == 0) return;
    if (CMPS(R(5), 0) != 0) {
        R(5) = 0x80940000u;
        LFS(1, R(3) + 1404);
        LFS(0, F_0_93B0);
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
    R(5) = 0x80940000u;
    LFS(1, R(3) + 1404);
    LFS(0, F_0_93B0);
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

/* 0x8085332C: (empty; no StateID or vtable here refers to it) (by use) */
static void lzs_noop_5332c(GM_CTX) {
    return;
}

/* 0x80853330: not read further (by use): no calls; fields + 1427 */
static void lzs_53330(GM_CTX) {
    R(0) = gm_u8(R(3) + 1427);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(4) = 0x80940000u;
    LFS(1, R(3) + 1404);
    LFS(0, F_0_93B0);
    cr_fcmp(ctx, 0, F(1), F(0));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 2) & 0x1u;
}

/* 0x80853360: not read further (by use): no calls; fields + 1427 */
static void lzs_53360(GM_CTX) {
    R(0) = gm_u8(R(3) + 1427);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(4) = 0x80940000u;
    LFS(1, R(3) + 1404);
    LFS(0, F_0_93B0);
    cr_fcmp(ctx, 0, F(1), F(0));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 1) & 0x1u;
}

/* 0x80853390: not read further (by use): no calls; fields + 1427 */
static void lzs_53390(GM_CTX) {
    R(0) = gm_u8(R(3) + 1427);
    if (CMPU(R(0), 0x1u) == 0) {
        R(3) = 0;
        return;
    }
    if (CMPS(R(5), 0) != 0) {
        R(4) = 0x80940000u;
        LFS(1, R(3) + 1404);
        LFS(0, F_0_93B0);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            R(3) = 0;
            return;
        }
        R(3) = 1;
        return;
    }
    R(4) = 0x80940000u;
    LFS(1, R(3) + 1404);
    LFS(0, F_0_93B0);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x808533F0: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c; fields + 1426 */
static void lzs_533f0(GM_CTX) {
    I2_FN(0x808533F0u);
    NV_R(31, R(3));
    R(3) = 0;
    for (;;) {
        R(4) = R(3);
        R(3) = 448;
        BL(0x80853430u, hle_search__7fBase_cF6ActorsP7fBase_c);
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
        R(0) = gm_u32(R(3) + 4);
        R(4) = gm_u8(R(31) + 1426);
        R(0) = rotl32(R(0), 8) & 0xFFu;
        if (CMPU(R(4), R(0)) == 0) {
            return;
        }
    }
    R(3) = 0;
}

/* 0x80853450: not read further (by use): no calls */
static void lzs_53450(GM_CTX) {
    R(7) = gm_u32(R(4) + 0);
    LFS(0, R(4) + 1320);
    R(6) = gm_u8(R(4) + 1441);
    R(0) = gm_u32(R(4) + 4);
    gm_set_u32(R(3) + 1128, R(7));
    R(0) = rotl32(R(0), 28) & 0xFu;
    STFS(R(3) + 1404, 0);
    gm_set_u8(R(3) + 1427, (uint8_t)R(6));
    gm_set_u32(R(5) + 0, R(0));
}

/* 0x80853480: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. (by use) */
static void lzs_createModel_3480(GM_CTX) {
    I2_FN(0x80853480u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80370000u;
    R(7) = 32;
    NV_R(31, R(5));
    NV_R(30, R(4));
    R(4) = -1;
    NV_R(29, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(6) = 0;
    BL(0x808534C0u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    R(5) = LZS_DATA_ABBC;
    R(4) = LZS_DATA_ABD8;
    R(3) = R(3) + 4;
    BL(0x808534E0u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1004, R(3));
    R(4) = R(30);
    R(3) = R(29) + 1004;
    BL(0x808534F0u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(30, R(3));
    R(3) = R(29) + 1008;
    R(4) = sp + 16;
    R(5) = R(29) + 976;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80853514u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1008;
    BL(0x8085351Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    if (CMPS(R(31), 0) != 0) {
        R(4) = R(31);
        R(3) = R(29) + 1004;
        BL(0x80853530u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        NV_R(31, R(3));
        R(3) = R(29) + 1072;
        R(4) = sp + 12;
        gm_set_u32(sp + 12, R(30));
        R(5) = sp + 8;
        R(6) = R(29) + 976;
        R(7) = 0;
        BL(0x80853554u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
        gm_set_u32(sp + 20, R(31));
        R(3) = R(29) + 1072;
        R(4) = R(29) + 1008;
        R(5) = sp + 20;
        R(6) = 0;
        BL(0x8085356Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        R(4) = 0x80940000u;
        R(3) = R(29) + 1008;
        LFS(1, F_0_93B0);
        R(4) = R(29) + 1072;
        BL(0x80853580u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        R(4) = 0x80940000u;
        R(3) = R(29) + 1072;
        LFS(1, F_1_93B4);
        BL(0x80853590u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    R(3) = R(29) + 976;
    BL(0x80853598u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808535C0: probably the model's matrix (setDrawMatrix / calcWorld); calls Actor_GetVec3WithValuesAdded, PSMTXTrans_801C0BD0, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d; fields + 1008, + 1424 (by use) */
static void lzs_calcModel_35c0(GM_CTX) {
    I2_FN(0x808535C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = sp + 12;
    R(4) = R(31);
    BL(0x808535E0u, hle_Actor_GetVec3WithValuesAdded);
    LFS(1, sp + 12);
    R(3) = R(31) + 124;
    LFS(2, sp + 16);
    LFS(3, sp + 20);
    BL(0x808535F4u, PSMTXTrans_801C0BD0);
    R(0) = (int16_t)ld16(base, (R(31) + 1424));
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80853608u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x80853614u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x80853620u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(12) = gm_u32(R(31) + 1008);
    R(3) = R(31) + 1008;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80853634u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80853650: not read further (by use): no calls */
static void lzs_53650(GM_CTX) {
    FU(0) = FU(2) ^ 0x8000000000000000ull;
    R(4) = 0x80940000u;
    LFS(2, F_0_93B0);
    STFS(R(3) + 1388, 2);
    STFS(R(3) + 1392, 2);
    STFS(R(3) + 1396, 1);
    STFS(R(3) + 1400, 0);
}

/* 0x80853670: not read further (by use): no calls; fields + 1427 */
static void lzs_53670(GM_CTX) {
    GM_FRAME(16); GM_NV_KEEP;   /* (the PowerPC code makes its 16-byte frame after its first instructions: GM_FN made none - fix/stage6-regressions, tools/gm_check_frames.py) */
    gptr sp = gm_frame_sp;
    R(5) = LZS_RO_9368;
    FU(0) = FU(2) ^ 0x8000000000000000ull;
    LFS(5, R(5) + 80);
    R(0) = gm_u8(R(3) + 1427);
    FS(4, F(5) * F(1));
    FS(3, F(5) * F(0));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    FS(0, F(5) * F(2));
    STFS(R(3) + 1360, 4);
    STFS(R(3) + 1364, 3);
    STFS(R(3) + 1368, 4);
    STFS(R(3) + 1372, 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = 0x43300000u;
        gm_set_u32(sp + 12, R(4));
        LFS(7, R(5) + 84);
        gm_set_u32(sp + 8, R(0));
        { uint32_t ea_ = (R(5) + 104); FU(3) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
        LFS(4, R(5) + 96);
        FS(5, F(0) - F(3));
        LFS(6, R(5) + 88);
        LFS(0, R(5) + 100);
        LFS(3, R(5) + 92);
        FS(4, F(4) * F(5));
        STFS(R(3) + 800, 7);
        STFS(R(3) + 804, 6);
        FS(3, F(3) + F(4));
        STFS(R(3) + 796, 0);
        STFS(R(3) + 792, 3);
    } else {
        R(0) = 0x43300000u;
        gm_set_u32(sp + 12, R(4));
        LFS(7, R(5) + 84);
        gm_set_u32(sp + 8, R(0));
        { uint32_t ea_ = (R(5) + 104); FU(4) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
        LFS(3, R(5) + 96);
        FS(4, F(0) - F(4));
        LFS(6, R(5) + 88);
        LFS(5, R(5) + 92);
        LFS(0, R(5) + 100);
        FS(3, F(3) * F(4));
        STFS(R(3) + 800, 7);
        STFS(R(3) + 804, 6);
        FS(0, F(0) + F(3));
        STFS(R(3) + 792, 5);
        STFS(R(3) + 796, 0);
    }
    FU(2) = FU(2) ^ 0x8000000000000000ull;
    LFS(3, R(5) + 80);
    LFS(0, R(5) + 72);
    FS(1, F(3) * F(1));
    STFS(R(3) + 216, 0);
    FS(0, F(3) * F(2));
    STFS(R(3) + 208, 1);
    STFS(R(3) + 212, 0);
}

/* 0x80853760: not read further (by use): calls set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c, entry__9dBg_ctr_cFv; fields + 1388, + 1392, + 1396, + 1400 */
static void lzs_53760(GM_CTX) {
    I2_FN(0x80853760u);
    R(5) = FN_LZS_531E0;
    R(6) = FN_LZS_53240;
    NV_R(31, R(3));
    R(4) = R(31);
    R(7) = FN_LZS_532A0;
    LFS(1, R(3) + 1388);
    R(8) = 3;
    LFS(3, R(3) + 1396);
    R(9) = 0;
    LFS(2, R(3) + 1392);
    R(10) = 0;
    LFS(4, R(3) + 1400);
    R(3) = R(3) + 1132;
    BL(0x808537B4u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    R(0) = 1;
    R(3) = FN_LZS_53330;
    R(5) = FN_LZS_53360;
    R(4) = FN_LZS_53390;
    gm_set_u32(R(31) + 1208, R(3));
    R(3) = R(31) + 1132;
    gm_set_u32(R(31) + 1212, R(5));
    gm_set_u32(R(31) + 1216, R(4));
    gm_set_u32(R(31) + 1340, R(0));
    BL(0x808537E8u, hle_entry__9dBg_ctr_cFv);
}

/* 0x80853800: daLiftZenShiro_c::create (vtable 0x8096AC10 + 0x8) */
static void lzs_create(GM_CTX) {
    I2_FN(0x80853800u);
    gptr sp = gm_frame_sp;
    R(5) = LZS_RO_9368;
    R(4) = LZS_RO_93D8;
    R(6) = 0;
    NV_R(29, R(3));
    NV_R(31, gm_u32(R(3) + FB_PARAM));
    LFS(2, R(3) + AC_POS_X);
    R(0) = rotl32(R(31), 4) & 0x30u;
    LFS(1, R(3) + AC_POS_Y);
    NV_R(30, R(5) + R(0));
    LFS(0, R(3) + AC_POS_Z);
    R(0) = rotl32(R(31), 29) & 0x2u;
    STFS(R(3) + 1376, 2);
    R(0) = (int16_t)ld16(base, (R(4) + R(0)));
    R(4) = gm_u32(R(30) + 8);
    STFS(R(3) + 1380, 1);
    R(5) = gm_u32(R(30) + 12);
    STFS(R(3) + 1384, 0);
    gm_set_u32(R(3) + 1128, R(6));
    gm_set_u32(R(3) + 1408, R(30));
    st16(base, (R(3) + 1424), R(0));
    BL(0x80853884u, hle_fn_2_E5CD0);
    LFS(31, R(30) + 0);
    R(3) = R(29);
    LFS(30, R(30) + 4);
    FU(1) = FU(31);
    FU(2) = FU(30);
    BL(0x8085389Cu, hle_fn_2_E5EA0);
    R(0) = rotl32(R(31), 8) & 0xFFu;
    gm_set_u8(R(29) + 1426, (uint8_t)R(0));
    R(3) = R(29);
    BL(0x808538ACu, hle_fn_2_E5C40);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LZS_SID_SEARCHPARENT;
        ctx->ctr = R(12);
        { ctx->lr = 0x808538D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(3) = R(29);
        R(5) = sp + 8;
        BL(0x808538E4u, hle_fn_2_E5CA0);
        FU(1) = FU(31);
        R(4) = gm_u32(sp + 8);
        FU(2) = FU(30);
        R(3) = R(29);
        BL(0x808538F8u, hle_fn_2_E5EC0);
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LZS_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x80853914u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = 1;
}

/* 0x80853950: daLiftZenShiro_c::execute (vtable 0x8096AC10 + 0x20) */
static void lzs_execute(GM_CTX) {
    I2_FN(0x80853950u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1128);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 0;
        BL(0x80853978u, hle_checkZoneBoundaries__13dStageActor_cFUi);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 1;
            return;
        }
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x8085399Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808539C0: daLiftZenShiro_c::draw (vtable 0x8096AC10 + 0x2C) */
static void lzs_draw(GM_CTX) {
    I2_FN(0x808539C0u);
    R(12) = R(3) + 1412;
    BL(0x808539D4u, __ptmf_scall_802DCBFC);
    R(3) = 1;
}

/* 0x808539F0: daLiftZenShiro_c::doDelete (vtable 0x8096AC10 + 0x14) */
static void lzs_doDelete(GM_CTX) {
    I2_FN(0x808539F0u);
    R(0) = gm_u32(R(3) + 1128);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 1;
    } else {
        R(3) = R(3) + 1132;
        BL(0x80853A18u, hle_release__9dBg_ctr_cFv);
        R(3) = 1;
    }
}

/* 0x80853A30: daLiftZenShiro_c::ActorDrawCullCheck (vtable 0x8096AC10 + 0x60) */
static void lzs_ActorDrawCullCheck(GM_CTX) {
    R(0) = gm_u32(R(3) + 1128);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 1;
        return;
    }
    R(7) = 0x809A0000u;
    R(0) = gm_u8(LZS_BSS_C228);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(5) = 0x80940000u;
        R(4) = 0x80940000u;
        R(6) = 0x809A0000u;
        LFS(1, F_256);
        R(5) = R(6) - 15824;
        LFS(0, F_80_93E0);
        R(0) = 1;
        STFS(LZS_BSS_C230, 1);
        STFS(R(5) + 4, 1);
        STFS(R(5) + 8, 0);
        STFS(R(5) + 12, 0);
        gm_set_u8(R(7) - 15832, (uint8_t)R(0));
    }
    R(6) = gm_u8(R(3) + 841);
    R(4) = R(3) + 1360;
    R(3) = R(3) + 172;
    R(5) = LZS_BSS_C230;
    screenCullCheck__8dActor_cFRC7mVec3_cRC11sRangeDataF11sRangeDataFUc_800B56E0(ctx, base); return;
}

/* 0x80853A9C: (empty; no StateID or vtable here refers to it) (by use) */
static void lzs_noop_53a9c(GM_CTX) {
    return;
}

/* 0x80853AA0: daLiftZenShiro_c::initializeState_Searchparent (its StateID's, sinit) */
static void lzs_initializeState_Searchparent(GM_CTX) {
    R(5) = 0x80970000u;
    { uint32_t ea_ = R(5) - 21528; R(4) = ld32(base, ea_); R(5) = ea_; }
    R(0) = gm_u32(R(5) + 4);
    gm_set_u32(R(3) + 1416, R(0));
    gm_set_u32(R(3) + 1412, R(4));
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(3) + 1420, R(0));
}

/* 0x80853AC0: (empty; no StateID or vtable here refers to it) (by use) */
static void lzs_noop_53ac0(GM_CTX) {
    return;
}

/* 0x80853AD0: daLiftZenShiro_c::finalizeState_Searchparent (its StateID's, sinit) */
static void lzs_finalizeState_Searchparent(GM_CTX) {
    return;
}

/* 0x80853AE0: daLiftZenShiro_c::executeState_Searchparent (its StateID's, sinit) */
static void lzs_executeState_Searchparent(GM_CTX) {
    I2_FN(0x80853AE0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80853AF8u, hle_fn_2_E5C40);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(5) = sp + 8;
        BL(0x80853B10u, hle_fn_2_E5CA0);
        R(5) = gm_u32(R(31) + 1408);
        R(3) = R(31);
        R(4) = gm_u32(sp + 8);
        LFS(1, R(5) + 0);
        LFS(2, R(5) + 4);
        BL(0x80853B28u, hle_fn_2_E5EC0);
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LZS_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x80853B44u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31) + 1132;
        BL(0x80853B4Cu, hle_calc__9dBg_ctr_cFv);
    }
}

/* 0x80853B60: daLiftZenShiro_c::initializeState_Move (its StateID's, sinit) */
static void lzs_initializeState_Move(GM_CTX) {
    I2_FN(0x80853B60u);
    NV_R(31, R(3));
    BL(0x80853B78u, hle_fn_2_E5FB0);
    R(4) = 0x80970000u;
    { uint32_t ea_ = R(4) - 21516; R(3) = ld32(base, ea_); R(4) = ea_; }
    R(0) = gm_u32(R(4) + 4);
    gm_set_u32(R(31) + 1416, R(0));
    gm_set_u32(R(31) + 1412, R(3));
    R(0) = gm_u32(R(4) + 8);
    gm_set_u32(R(31) + 1420, R(0));
}

/* 0x80853BB0: daLiftZenShiro_c::finalizeState_Move (its StateID's, sinit) */
static void lzs_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x80853BC0: daLiftZenShiro_c::executeState_Move (its StateID's, sinit) */
static void lzs_executeState_Move(GM_CTX) {
    I2_FN(0x80853BC0u);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1128);
    BL(0x80853BE0u, hle_search__7fBase_cFUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = 1;
        BL(0x80853BF8u, hle_Delete__13dStageActor_cFUc);
        return;
    }
    R(3) = gm_u32(R(30) + 1408);
    R(0) = gm_u32(R(3) + 12);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(30) + 1008);
        R(3) = R(30) + 1008;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80853C20u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = gm_u8(R(30) + 1427);
    LFS(1, R(31) + 1316);
    if (CMPS(R(0), 0) == 0) {
        LFS(0, R(30) + 1376);
        FS(0, F(0) + F(1));
        STFS(R(30) + AC_POS_X, 0);
    } else {
        LFS(0, R(30) + 1380);
        FS(0, F(0) + F(1));
        STFS(R(30) + AC_POS_Y, 0);
    }
    LFS(0, R(31) + 1320);
    R(3) = R(31) + 916;
    STFS(R(30) + 1404, 0);
    R(12) = gm_u32(R(31) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80853C68u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = LZS_BSS_9AC8;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80853C80u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LZS_SID_VANISH;
        ctx->ctr = R(12);
        { ctx->lr = 0x80853CACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(30) + 1132;
    BL(0x80853CB4u, hle_calc__9dBg_ctr_cFv);
}

/* 0x80853CD0: daLiftZenShiro_c::initializeState_Vanish (its StateID's, sinit) */
static void lzs_initializeState_Vanish(GM_CTX) {
    I2_FN(0x80853CD0u);
    NV_R(31, R(3));
    R(3) = R(3) + 1132;
    BL(0x80853CECu, hle_release__9dBg_ctr_cFv);
    R(4) = 0x80970000u;
    { uint32_t ea_ = R(4) - 21504; R(3) = ld32(base, ea_); R(4) = ea_; }
    R(0) = gm_u32(R(4) + 4);
    gm_set_u32(R(31) + 1416, R(0));
    gm_set_u32(R(31) + 1412, R(3));
    R(0) = gm_u32(R(4) + 8);
    gm_set_u32(R(31) + 1420, R(0));
}

/* 0x80853D20: daLiftZenShiro_c::finalizeState_Vanish (its StateID's, sinit) */
static void lzs_finalizeState_Vanish(GM_CTX) {
    return;
}

/* 0x80853D30: daLiftZenShiro_c::executeState_Vanish (its StateID's, sinit) */
static void lzs_executeState_Vanish(GM_CTX) {
    I2_FN(0x80853D30u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1128);
    BL(0x80853D4Cu, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        R(4) = 1;
        BL(0x80853D60u, hle_Delete__13dStageActor_cFUc);
        return;
    }
    R(0) = gm_u8(R(31) + 1427);
    LFS(1, R(3) + 1316);
    if (CMPS(R(0), 0) == 0) {
        LFS(0, R(31) + 1376);
        FS(0, F(0) + F(1));
        STFS(R(31) + AC_POS_X, 0);
    } else {
        LFS(0, R(31) + 1380);
        FS(0, F(0) + F(1));
        STFS(R(31) + AC_POS_Y, 0);
    }
    LFS(0, R(3) + 1320);
    STFS(R(31) + 1404, 0);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80853DA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = LZS_BSS_9AC8;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80853DC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LZS_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x80853DECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31) + 1132;
    BL(0x80853DF4u, hle_calc__9dBg_ctr_cFv);
}

/* 0x80853E10: daLiftZenShiro_c::dtor (vtable 0x8096AC10 + 0x48) */
static void lzs_dtor(GM_CTX) {
    I2_FN(0x80853E10u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1132;
        BL(0x80853E40u, hle___dt__9dBg_ctr_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x430u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80853E50u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1008;
        R(4) = -1;
        BL(0x80853E5Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 976;
        R(4) = -1;
        BL(0x80853E68u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80853E74u, __dt__13dActorState_cFv_800671B0);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80853E84u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80853EA0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void lzs_sinit(GM_CTX) {
    I2_FN(0x80853EA0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(29, LZS_PROFILE);
    R(3) = R(29) + 424;
    NV_R(27, gm_u32(R(29) + 424));
    R(6) = R(29) + 436;
    R(5) = R(29) + 448;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, LZS_BSS_C168);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 532;
    R(10) = gm_u32(R(29) + 436);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 448);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80853F24u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, LZS_DATA_ADE0);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x80850000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) + 16672;
    R(10) = gm_u32(sp + 92);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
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
    BL(0x80853F8Cu, __register_global_object_8076D820);
    R(3) = R(29) + 460;
    R(6) = R(29) + 472;
    R(5) = R(29) + 484;
    NV_R(27, gm_u32(R(29) + 460));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 572;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 472);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 484);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80853FECu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 16672;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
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
    BL(0x80854048u, __register_global_object_8076D820);
    R(3) = R(29) + 496;
    R(6) = R(29) + 508;
    R(5) = R(29) + 520;
    NV_R(27, gm_u32(R(29) + 496));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 604;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 508);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 520);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x808540A8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 16672;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 128;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 144, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80854104u, __register_global_object_8076D820);
    R(11) = sp + 144;
}

/* 0x808542A0: the profile's build (LIFT_ZEN_SHIRO_YOGAN): new daLiftZenShiroYogan_c, its constructor inlined (the vtable 0x8096AE60) */
static void lzsy_build(GM_CTX) {
    I2_FN(0x808542A0u);
    R(3) = 1376;
    BL(0x808542C0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808542D0u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(30) + 976;
        R(4) = LZSY_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x808542E4u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1004, R(31));
        R(3) = R(30) + 1008;
        BL(0x808542F4u, hle_fn_8016A2F0);
        NV_R(29, R(30) + 1020);
        R(3) = LZSY_DATA_6B68;
        gm_set_u32(R(30) + 1020, R(3));
        R(3) = STATE_ID_CHK_VT;
        gm_set_u32(R(30) + 1024, R(3));
        R(4) = R(29) + 4;
        R(3) = LZSY_DATA_6B98;
        gm_set_u32(R(30) + 1028, R(3));
        R(5) = R(29) + 8;
        R(3) = LZSY_DATA_6BB0;
        gm_set_u32(R(30) + 1032, R(3));
        R(3) = R(29) + 24;
        R(6) = DSTATEBASE_C_MNOSTATE;
        gm_set_u32(R(29) + 16, R(29));
        gm_set_u32(R(30) + 1040, R(31));
        BL(0x80854348u, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
        R(3) = R(30) + 1140;
        R(4) = LZSY_DATA_6B38;
        gm_set_u32(R(29) + 0, R(4));
        BL(0x8085435Cu, hle___ct__9dBg_ctr_cFv);
    }
    R(3) = R(30);
}

/* 0x80854380: not read further (by use): calls HurtMarioBecauseOfBeingSquashed, HurtMarioBecauseOfBeingSquashed; fields + 1116, + 1137 */
static void lzsy_54380(GM_CTX) {
    R(0) = gm_u8(R(4) + 908);
    R(6) = R(3);
    if (CMPU(R(0), 0x1u) != 0) return;
    R(0) = gm_u8(R(3) + 1137);
    if (CMPS(R(0), 0) == 0) return;
    R(5) = 0x80940000u;
    LFS(1, R(3) + 1116);
    LFS(0, F_0_93E8);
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

/* 0x808543D0: (empty; no StateID or vtable here refers to it) (by use) */
static void lzsy_noop_543d0(GM_CTX) {
    return;
}

/* 0x808543E0: not read further (by use): calls HurtMarioBecauseOfBeingSquashed, HurtMarioBecauseOfBeingSquashed; fields + 1116, + 1137 */
static void lzsy_543e0(GM_CTX) {
    R(0) = gm_u8(R(4) + 908);
    R(6) = R(3);
    if (CMPU(R(0), 0x1u) != 0) return;
    R(0) = gm_u8(R(3) + 1137);
    if (CMPS(R(0), 0) == 0) return;
    R(5) = 0x80940000u;
    LFS(1, R(3) + 1116);
    LFS(0, F_0_93E8);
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

/* 0x80854430: (empty; no StateID or vtable here refers to it) (by use) */
static void lzsy_noop_54430(GM_CTX) {
    return;
}

/* 0x80854440: not read further (by use): calls HurtMarioBecauseOfBeingSquashed, HurtMarioBecauseOfBeingSquashed, HurtMarioBecauseOfBeingSquashed, HurtMarioBecauseOfBeingSquashed; fields + 1116, + 1137 */
static void lzsy_54440(GM_CTX) {
    R(0) = gm_u8(R(4) + 908);
    R(6) = R(3);
    if (CMPU(R(0), 0x1u) != 0) return;
    R(0) = gm_u8(R(3) + 1137);
    if (CMPU(R(0), 0x1u) == 0) return;
    if (CMPS(R(5), 0) != 0) {
        R(5) = 0x80940000u;
        LFS(1, R(3) + 1116);
        LFS(0, F_0_93E8);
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
    R(5) = 0x80940000u;
    LFS(1, R(3) + 1116);
    LFS(0, F_0_93E8);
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

/* 0x808544CC: (empty; no StateID or vtable here refers to it) (by use) */
static void lzsy_noop_544cc(GM_CTX) {
    return;
}

/* 0x808544D0: not read further (by use): no calls; fields + 1137 */
static void lzsy_544d0(GM_CTX) {
    R(0) = gm_u8(R(3) + 1137);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(4) = 0x80940000u;
    LFS(1, R(3) + 1116);
    LFS(0, F_0_93E8);
    cr_fcmp(ctx, 0, F(1), F(0));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 2) & 0x1u;
}

/* 0x80854500: not read further (by use): no calls; fields + 1137 */
static void lzsy_54500(GM_CTX) {
    R(0) = gm_u8(R(3) + 1137);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(4) = 0x80940000u;
    LFS(1, R(3) + 1116);
    LFS(0, F_0_93E8);
    cr_fcmp(ctx, 0, F(1), F(0));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 1) & 0x1u;
}

/* 0x80854530: not read further (by use): no calls; fields + 1137 */
static void lzsy_54530(GM_CTX) {
    R(0) = gm_u8(R(3) + 1137);
    if (CMPU(R(0), 0x1u) == 0) {
        R(3) = 0;
        return;
    }
    if (CMPS(R(5), 0) != 0) {
        R(4) = 0x80940000u;
        LFS(1, R(3) + 1116);
        LFS(0, F_0_93E8);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            R(3) = 0;
            return;
        }
        R(3) = 1;
        return;
    }
    R(4) = 0x80940000u;
    LFS(1, R(3) + 1116);
    LFS(0, F_0_93E8);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x80854590: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void lzsy_createModel_4590(GM_CTX) {
    I2_FN(0x80854590u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x808545C4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80970000u);
    R(5) = LZSY_DATA_AE24;
    R(4) = R(31) - 20924;
    R(3) = R(3) + 4;
    BL(0x808545E4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1004, R(3));
    R(3) = R(30) + 1004;
    R(4) = R(31) - 20924;
    BL(0x808545F4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1008;
    R(4) = sp + 8;
    R(5) = R(30) + 976;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80854614u, hle_fn_8016A3A0);
    R(3) = R(30) + 1008;
    BL(0x8085461Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 976;
    BL(0x80854624u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80854640: not read further (by use): no calls; fields + 172, + 176, + 1137 */
static void lzsy_54640(GM_CTX) {
    R(0) = gm_u8(R(3) + 1137);
    if (CMPS(R(0), 0) == 0) {
        LFS(0, R(3) + 172);
        STFS(R(3) + 1368, 0);
        return;
    }
    LFS(0, R(3) + 176);
    STFS(R(3) + 1368, 0);
}

/* 0x80854670: not read further (by use): no calls; fields + 1112, + 1137, + 1368 */
static void lzsy_54670(GM_CTX) {
    R(0) = gm_u8(R(3) + 1137);
    LFS(1, R(3) + 1112);
    LFS(0, R(3) + 1368);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    FS(0, F(0) + F(1));
    if (CR_BIT(ctx, 2)) {
        STFS(R(3) + 172, 0);
        return;
    }
    STFS(R(3) + 176, 0);
}

/* 0x808546A0: not read further (by use): calls fn_800D7880; fields + 916 */
static void lzsy_546a0(GM_CTX) {
    I2_FN(0x808546A0u);
    R(0) = rotl32(R(4), 20) & 0xFu;
    CR0(ctx, R(0));
    NV_R(31, R(3));
    if (CR_BIT(ctx, 2)) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = LZSY_SID_STILL;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x808546D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(3) = R(3) + 1020;
        BL(0x808546E0u, hle_fn_800D7880);
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LZSY_SID_MOVENORMAL;
        ctx->ctr = R(12);
        { ctx->lr = 0x808546FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80854710: daLiftZenShiroYogan_c::create (vtable 0x8096AE60 + 0x8) */
static void lzsy_create(GM_CTX) {
    I2_FN(0x80854710u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(30, gm_u32(R(3) + FB_PARAM));
    R(0) = 0x43300000u;
    NV_R(27, R(3));
    NV_R(29, rotl32(R(30), 20) & 0xFu);
    NV_R(28, rotl32(R(30), 8) & 0x3u);
    gm_set_u32(sp + 8, R(0));
    R(4) = R(29);
    R(5) = R(28);
    NV_R(31, LZSY_RO_93E8);
    gm_set_u32(sp + 16, R(0));
    R(6) = rotl32(R(30), 16) & 0xFu;
    R(7) = rotl32(R(30), 12) & 0xFu;
    R(8) = rotl32(R(30), 24) & 0x3u;
    R(3) = R(3) + 1020;
    BL(0x80854764u, hle_fn_800D77D0);
    R(3) = R(27);
    BL(0x8085476Cu, hle_fn_2_E6E90);
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    int skip_2 = 0;
    int skip_3 = 0;
    int skip_4 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPU(R(28), 0x1u) == 0) {
            skip_2 = 1;
        }
        if (!skip_2) {
            if (CMPU(R(28), 0x2u) == 0) {
                skip_3 = 1;
            }
            if (!skip_3) skip_4 = 1;
        }
    }
    int skip_5 = 0;
    if (!skip_4) {
        if (!skip_3) {
            if (!skip_2) {
                gm_set_u32(sp + 12, R(29));
                { uint32_t ea_ = (R(31) + 40); FU(2) = ld64(base, ea_); }
                gm_set_u32(sp + 20, R(29));
                { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
                { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
                FS(4, F(1) - F(2));
                LFS(3, R(31) + 8);
                FS(1, F(0) - F(2));
                LFS(0, R(31) + 20);
                LFS(2, R(31) + 4);
                FS(3, F(3) * F(4));
                FS(1, F(0) * F(1));
                LFS(0, R(31) + 16);
                LFS(5, R(31) + 12);
                FS(4, F(2) - F(3));
                LFS(6, R(31) + 24);
                FS(3, F(0) + F(1));
                skip_5 = 1;
            }
            if (!skip_5) {
                gm_set_u32(sp + 12, R(29));
                { uint32_t ea_ = (R(31) + 40); FU(2) = ld64(base, ea_); }
                gm_set_u32(sp + 20, R(29));
                { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
                { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
                FS(4, F(1) - F(2));
                LFS(3, R(31) + 8);
                FS(1, F(0) - F(2));
                LFS(0, R(31) + 20);
                LFS(2, R(31) + 4);
                FS(3, F(3) * F(4));
                FS(1, F(0) * F(1));
                LFS(0, R(31) + 16);
                LFS(5, R(31) + 12);
                FS(4, F(2) + F(3));
                LFS(6, R(31) + 24);
                FS(3, F(0) + F(1));
                skip_5 = 1;
            }
        }
        if (!skip_5) {
            gm_set_u32(sp + 12, R(29));
            { uint32_t ea_ = (R(31) + 40); FU(2) = ld64(base, ea_); }
            gm_set_u32(sp + 20, R(29));
            { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
            { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
            FS(4, F(1) - F(2));
            LFS(3, R(31) + 8);
            FS(1, F(0) - F(2));
            LFS(0, R(31) + 20);
            LFS(2, R(31) + 12);
            FS(3, F(3) * F(4));
            FS(1, F(0) * F(1));
            LFS(0, R(31) + 24);
            LFS(4, R(31) + 4);
            FS(5, F(2) - F(3));
            LFS(3, R(31) + 16);
            FS(6, F(0) + F(1));
            skip_5 = 1;
        }
    }
    if (!skip_5) {
        gm_set_u32(sp + 12, R(29));
        { uint32_t ea_ = (R(31) + 40); FU(2) = ld64(base, ea_); }
        gm_set_u32(sp + 20, R(29));
        { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
        FS(4, F(1) - F(2));
        LFS(3, R(31) + 8);
        FS(1, F(0) - F(2));
        LFS(0, R(31) + 20);
        LFS(2, R(31) + 12);
        FS(3, F(3) * F(4));
        FS(1, F(0) * F(1));
        LFS(0, R(31) + 24);
        LFS(4, R(31) + 4);
        FS(5, F(2) + F(3));
        LFS(3, R(31) + 16);
        FS(6, F(0) + F(1));
    }
    LFS(2, R(31) + 4);
    R(3) = R(27);
    LFS(1, R(31) + 12);
    LFS(0, R(31) + 0);
    STFS(R(27) + 800, 4);
    STFS(R(27) + 804, 5);
    STFS(R(27) + 792, 3);
    STFS(R(27) + 796, 6);
    STFS(R(27) + 208, 2);
    STFS(R(27) + 212, 1);
    STFS(R(27) + 216, 0);
    BL(0x808548D4u, hle_fn_2_E6DE0);
    LFS(1, R(31) + 0);
    FU(2) = FU(1);
    LFS(3, R(31) + 28);
    LFS(4, R(31) + 32);
    R(4) = R(27);
    R(3) = R(27) + 1140;
    R(5) = FN_LZSY_54380;
    R(6) = FN_LZSY_543E0;
    R(7) = FN_LZSY_54440;
    R(8) = 3;
    R(9) = 0;
    R(10) = 0;
    BL(0x80854914u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    R(0) = 1;
    R(3) = FN_LZSY_544D0;
    R(5) = FN_LZSY_54500;
    R(4) = FN_LZSY_54530;
    gm_set_u32(R(27) + 1216, R(3));
    R(3) = R(27) + 1140;
    gm_set_u32(R(27) + 1220, R(5));
    gm_set_u32(R(27) + 1224, R(4));
    gm_set_u32(R(27) + 1348, R(0));
    BL(0x80854948u, hle_entry__9dBg_ctr_cFv);
    R(3) = R(27);
    R(4) = R(30);
    BL(0x80854954u, hle_fn_2_E6EF0);
    R(3) = R(27);
    BL(0x8085495Cu, hle_fn_2_E6EC0);
    R(11) = sp + 48;
    R(3) = 1;
}

/* 0x80854980: daLiftZenShiroYogan_c::execute (vtable 0x8096AE60 + 0x20) */
static void lzsy_execute(GM_CTX) {
    I2_FN(0x80854980u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x8085499Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
    } else {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x808549C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31) + 1140;
        BL(0x808549C8u, hle_calc__9dBg_ctr_cFv);
        R(3) = 1;
    }
}

/* 0x808549E0: daLiftZenShiroYogan_c::draw (vtable 0x8096AE60 + 0x2C) */
static void lzsy_draw(GM_CTX) {
    I2_FN(0x808549E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = sp + 8;
    R(4) = R(31);
    BL(0x80854A00u, hle_Actor_GetVec3WithValuesAdded);
    LFS(1, sp + 8);
    R(3) = R(31) + 124;
    LFS(2, sp + 12);
    LFS(3, sp + 16);
    BL(0x80854A14u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x80854A20u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x80854A2Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(12) = gm_u32(R(31) + 1008);
    R(3) = R(31) + 1008;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80854A40u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80854A60: daLiftZenShiroYogan_c::doDelete (vtable 0x8096AE60 + 0x14) */
static void lzsy_doDelete(GM_CTX) {
    I2_FN(0x80854A60u);
    R(3) = R(3) + 1140;
    BL(0x80854A74u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x80854A90: daLiftZenShiroYogan_c::initializeState_Still (its StateID's, sinit) */
static void lzsy_initializeState_Still(GM_CTX) {
    return;
}

/* 0x80854AA0: daLiftZenShiroYogan_c::finalizeState_Still (its StateID's, sinit) */
static void lzsy_finalizeState_Still(GM_CTX) {
    return;
}

/* 0x80854AB0: daLiftZenShiroYogan_c::executeState_Still (its StateID's, sinit) */
static void lzsy_executeState_Still(GM_CTX) {
    return;
}

/* 0x80854AC0: daLiftZenShiroYogan_c::initializeState_MoveNormal (its StateID's, sinit) */
static void lzsy_initializeState_MoveNormal(GM_CTX) {
    return;
}

/* 0x80854AD0: daLiftZenShiroYogan_c::finalizeState_MoveNormal (its StateID's, sinit) */
static void lzsy_finalizeState_MoveNormal(GM_CTX) {
    return;
}

/* 0x80854AE0: daLiftZenShiroYogan_c::executeState_MoveNormal (its StateID's, sinit) */
static void lzsy_executeState_MoveNormal(GM_CTX) {
    I2_FN(0x80854AE0u);
    NV_R(31, R(3));
    R(3) = R(3) + 1020;
    BL(0x80854AFCu, hle_fn_800D7820);
    R(3) = R(31);
    BL(0x80854B04u, hle_fn_2_E6EC0);
}

/* 0x80854B20: daLiftZenShiroYogan_c::dtor (vtable 0x8096AE60 + 0x48) */
static void lzsy_dtor(GM_CTX) {
    I2_FN(0x80854B20u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    R(4) = -1;
    R(3) = R(3) + 1140;
    BL(0x80854B50u, hle___dt__9dBg_ctr_cFv);
    { uint32_t a_ = R(30); R(0) = a_ + 0x3FCu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                CR0(ctx, R(3));
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0;
                    BL(0x80854B70u, hle___dt__15dStateMgrBase_cFv);
                }
            }
        }
    }
    R(3) = R(30) + 1008;
    R(4) = -1;
    BL(0x80854B7Cu, hle_fn_8016A340);
    R(3) = R(30) + 976;
    R(4) = -1;
    BL(0x80854B88u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(30);
    R(4) = 0;
    BL(0x80854B94u, __dt__13dActorState_cFv_800671B0);
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80854BA4u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x80854BC0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void lzsy_sinit(GM_CTX) {
    I2_FN(0x80854BC0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(29, LZSY_PROFILE);
    R(3) = R(29) + 568;
    NV_R(27, gm_u32(R(29) + 568));
    R(6) = R(29) + 580;
    R(5) = R(29) + 592;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, LZSY_BSS_C240);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 640;
    R(10) = gm_u32(R(29) + 580);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 592);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80854C44u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, LZSY_DATA_B0EC);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x80850000u);
    R(11) = gm_u32(sp + 76);
    R(4) = R(31) + 19840;
    R(10) = gm_u32(sp + 56);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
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
    BL(0x80854CACu, __register_global_object_8076D820);
    R(3) = R(29) + 604;
    R(6) = R(29) + 616;
    R(5) = R(29) + 628;
    NV_R(27, gm_u32(R(29) + 604));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 680;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 616);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 628);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80854D0Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 19840;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 64;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 80, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80854D68u, __register_global_object_8076D820);
    R(11) = sp + 112;
}

/* 0x80854F00: the profile's build (LIFT_ZEN_SUISYA): new daLiftZenSuisya_c, its constructor inlined (the vtable 0x8096B158) */
static void li_build(GM_CTX) {
    I2_FN(0x80854F00u);
    R(3) = 2192;
    BL(0x80854F18u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80854F28u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 1004;
        R(4) = LI_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x80854F3Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1032, R(0));
        R(3) = R(31) + 1036;
        BL(0x80854F4Cu, hle_fn_8016A2F0);
        R(3) = R(31) + 1048;
        R(6) = 228;
        R(4) = DBG_CTR_C___CT;
        R(5) = DBG_CTR_C___DT;
        R(7) = 5;
        BL(0x80854F6Cu, __construct_array_802DC9A0);
    }
    R(3) = R(31);
}

/* 0x80854F90: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void li_createModel_4f90(GM_CTX) {
    I2_FN(0x80854F90u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 1004;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80854FC4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80970000u);
    R(5) = LI_DATA_B12C;
    R(4) = R(31) - 20152;
    R(3) = R(3) + 4;
    BL(0x80854FE4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1032, R(3));
    R(3) = R(30) + 1032;
    R(4) = R(31) - 20152;
    BL(0x80854FF4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1036;
    R(4) = sp + 8;
    R(5) = R(30) + 1004;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80855014u, hle_fn_8016A3A0);
    R(3) = R(30) + 1036;
    BL(0x8085501Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1004;
    BL(0x80855024u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80855040: daLiftZenSuisya_c::draw (vtable 0x8096B158 + 0x2C) */
static void li_draw(GM_CTX) {
    I2_FN(0x80855040u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    R(3) = R(3) + 124;
    BL(0x80855068u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x8085507Cu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1036;
    R(4) = R(31) + 124;
    BL(0x80855088u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1036;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x80855094u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(12) = gm_u32(R(31) + 1036);
    R(3) = R(31) + 1036;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808550A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x808550C0: not read further (by use): calls li_createModel_4f90, fn_80062600 */
static void li_550c0(GM_CTX) {
    I2_FN(0x808550C0u);
    gptr sp = gm_frame_sp;
    R(4) = LI_RO_9418;
    LFS(1, R(4) + 8);
    NV_R(31, R(3));
    LFS(0, R(4) + 12);
    LFS(2, R(4) + 4);
    STFS(R(3) + AC_POS_Z, 2);
    STFS(R(3) + 800, 1);
    STFS(R(3) + 804, 1);
    STFS(R(3) + 792, 0);
    STFS(R(3) + 796, 0);
    BL(0x80855100u, hle_fn_2_E77E0);
    R(3) = R(31);
    R(4) = R(31) + 1048;
    R(5) = R(31) + 2188;
    R(6) = LI_BSS_C2D0;
    BL(0x80855118u, fn_80062600);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80855130: daLiftZenSuisya_c::dtor (vtable 0x8096B158 + 0x48) */
static void li_dtor(GM_CTX) {
    I2_FN(0x80855130u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 228;
        R(4) = DBG_CTR_C___DT;
        R(6) = 5;
        R(3) = R(3) + 1048;
        BL(0x8085516Cu, __destroy_arr_802DCA98);
        R(3) = R(30) + 1036;
        R(4) = -1;
        BL(0x80855178u, hle_fn_8016A340);
        R(3) = R(30) + 1004;
        R(4) = -1;
        BL(0x80855184u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x80855198u, __dt__13dActorState_cFv_800671B0);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808551A8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808551D0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void li_sinit(GM_CTX) {
    I2_FN(0x808551D0u);
    gptr sp = gm_frame_sp;
    R(7) = 0x809A0000u;
    R(8) = LI_RO_9418;
    LFS(4, R(8) + 8);
    R(6) = R(7) - 15664;
    LFS(3, R(8) + 24);
    LFS(1, R(8) + 32);
    LFS(6, R(8) + 16);
    R(4) = FN_LI_552D0;
    LFS(5, R(8) + 20);
    R(5) = LI_BSS_C2C0;
    LFS(2, R(8) + 28);
    R(3) = 0;
    LFS(0, R(8) + 36);
    STFS(sp + 80, 6);
    STFS(sp + 84, 5);
    STFS(LI_BSS_C2D0, 6);
    STFS(R(6) + 4, 5);
    STFS(sp + 72, 5);
    STFS(sp + 76, 6);
    STFS(R(6) + 8, 5);
    STFS(R(6) + 12, 6);
    STFS(sp + 64, 4);
    STFS(sp + 68, 3);
    STFS(R(6) + 16, 4);
    STFS(R(6) + 20, 3);
    STFS(sp + 56, 2);
    STFS(sp + 60, 1);
    STFS(R(6) + 24, 2);
    STFS(R(6) + 28, 1);
    STFS(sp + 48, 1);
    STFS(sp + 52, 2);
    STFS(R(6) + 32, 1);
    STFS(R(6) + 36, 2);
    STFS(sp + 40, 3);
    STFS(sp + 44, 4);
    STFS(R(6) + 40, 3);
    STFS(R(6) + 44, 4);
    STFS(sp + 32, 0);
    STFS(sp + 36, 3);
    STFS(R(6) + 48, 0);
    STFS(R(6) + 52, 3);
    STFS(sp + 24, 4);
    STFS(sp + 28, 1);
    STFS(R(6) + 56, 4);
    STFS(R(6) + 60, 1);
    STFS(sp + 16, 1);
    STFS(sp + 20, 4);
    STFS(R(6) + 64, 1);
    STFS(R(6) + 68, 4);
    STFS(sp + 8, 3);
    STFS(sp + 12, 0);
    STFS(R(6) + 72, 3);
    STFS(R(6) + 76, 0);
    BL(0x808552C0u, __register_global_object_8076D820);
}

/* 0x808552D0: not read further (by use): calls __destroy_arr */
static void li_552d0(GM_CTX) {
    R(3) = LI_BSS_C2D0;
    R(5) = 16;
    R(4) = D_807D6330;
    R(6) = 5;
    __destroy_arr_802DCA98(ctx, base); return;
}

/* 0x808552F0: the profile's build (AC_LIGHT_BLOCK): new daLightBlock_c, its constructor inlined (the vtable 0x8096B2B8) */
static void lb_build(GM_CTX) {
    I2_FN(0x808552F0u);
    R(3) = 1776;
    BL(0x8085530Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8085531Cu, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1316;
        R(4) = LB_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x80855330u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80855340u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1452;
        BL(0x80855348u, hle___ct__9dBg_ctr_cFv);
        R(3) = R(30) + 1716;
        BL(0x80855350u, hle_fn_8016A740);
        R(3) = 0x80940000u;
        R(4) = DCIRCLELIGHTMASK_C___VT;
        gm_set_u32(R(30) + 1744, R(4));
        LFS(0, F_0_944C);
        STFS(R(30) + 1760, 0);
        gm_set_u32(R(30) + 1764, R(31));
        gm_set_u32(R(30) + 1768, R(31));
    }
    R(3) = R(30);
}

/* 0x80855390: daLightBlock_c::create (vtable 0x8096B2B8 + 0x8) */
static void lb_create(GM_CTX) {
    I2_FN(0x80855390u);
    gptr sp = gm_frame_sp;
    NV_R(30, LB_RO_9440);
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    LFS(0, R(3) + AC_POS_Z);
    R(0) = R(0) & 0xFu;
    gm_set_u32(R(3) + 1700, R(0));
    STFS(R(3) + 1712, 0);
    BL(0x808553CCu, hle_fn_2_E8020);
    R(12) = gm_u32(R(29) + 1744);
    R(3) = R(29) + 1744;
    R(4) = R(29) + 1716;
    R(5) = 2;
    R(12) = gm_u32(R(12) + 8);
    ctx->ctr = R(12);
    { ctx->lr = 0x808553E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(30) + 12);
    R(4) = R(29);
    LFS(0, R(30) + 52);
    R(3) = R(29) + 328;
    STFS(R(29) + 208, 1);
    R(5) = R(30) + 16;
    STFS(R(29) + 212, 0);
    STFS(R(29) + 216, 1);
    BL(0x8085540Cu, hle_ActivePhysics_InitWithStruct);
    R(3) = R(29) + 328;
    BL(0x80855414u, hle_ActivePhysics_AddToList);
    R(10) = 0x10000u;
    NV_R(30, 0);
    R(8) = R(10) - 12288;
    NV_R(31, 1);
    R(0) = R(10) - 32768;
    R(9) = 12288;
    gm_set_u32(R(29) + 1412, R(30));
    R(4) = R(29);
    R(3) = R(29) + 492;
    R(5) = R(29) + 1412;
    gm_set_u32(R(29) + 1416, R(30));
    R(6) = R(29) + 1424;
    R(7) = R(29) + 1436;
    gm_set_u32(R(29) + 1420, R(30));
    gm_set_u32(R(29) + 1424, R(30));
    gm_set_u32(R(29) + 1428, R(30));
    gm_set_u32(R(29) + 1432, R(10));
    gm_set_u32(R(29) + 1436, R(31));
    gm_set_u32(R(29) + 1440, R(9));
    gm_set_u32(R(29) + 1444, R(8));
    gm_set_u32(R(29) + 1448, R(0));
    BL(0x8085546Cu, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    gm_set_u8(R(29) + 877, (uint8_t)R(31));
    R(3) = R(29);
    R(4) = 0;
    gm_set_u32(R(29) + 1708, R(30));
    BL(0x80855480u, hle_fn_2_E8880);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 212);
    R(4) = LB_SID_WAIT;
    ctx->ctr = R(12);
    { ctx->lr = 0x8085549Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x808554C0: daLightBlock_c::execute (vtable 0x8096B2B8 + 0x20) */
static void lb_execute(GM_CTX) {
    I2_FN(0x808554C0u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 1692);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1692, R(0));
    }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x808554F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80855500u, hle_fn_2_E80D0);
    R(0) = gm_u32(R(31) + 1700);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31);
        R(4) = 0;
        BL(0x80855518u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    }
    R(0) = 0;
    gm_set_u32(R(31) + 1704, R(0));
    R(3) = 1;
}

/* 0x80855540: daLightBlock_c::preDraw (vtable 0x8096B2B8 + 0x30) */
static void lb_preDraw(GM_CTX) {
    I2_FN(0x80855540u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80855558u, hle_fn_2_E7ED0);
    R(3) = R(31);
    BL(0x80855560u, hle_AlwaysDrawFlag);
    R(0) = (uint32_t)-(int32_t)R(3);
    NV_R(31, gm_u32(sp + 12));
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80855580: daLightBlock_c::draw (vtable 0x8096B2B8 + 0x2C) */
static void lb_draw(GM_CTX) {
    I2_FN(0x80855580u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8085559Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808555B0: daLightBlock_c::doDelete (vtable 0x8096B2B8 + 0x14) */
static void lb_doDelete(GM_CTX) {
    I2_FN(0x808555B0u);
    R(3) = R(3) + 1452;
    BL(0x808555C4u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x808555E0: not read further (by use): calls getPlayer__9daPyMng_cFi, testFlag__10daPlBase_cFi, fn_8012DE80, PSMTXTrans_801C0BD0, fn_80056E30, PSMTXConcat_801C0540 ..; fields + 909 */
static void lb_555e0(GM_CTX) {
    I2_FN(0x808555E0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(3) = gm_u8(R(3) + 909);
    R(3) = (int8_t)R(3);
    BL(0x80855604u, hle_getPlayer__9daPyMng_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 4;
        BL(0x80855618u, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) == 0) {
            R(4) = R(31);
            R(3) = sp + 8;
            BL(0x8085562Cu, hle_fn_8012DE80);
            LFS(1, sp + 8);
            R(3) = sp + 24;
            LFS(2, sp + 12);
            LFS(3, sp + 16);
            BL(0x80855640u, PSMTXTrans_801C0BD0);
            R(3) = R(31);
            BL(0x80855648u, hle_fn_80056E30);
            R(4) = R(3);
            R(3) = sp + 24;
            R(5) = R(3);
            R(4) = R(4) + 264;
            BL(0x8085565Cu, PSMTXConcat_801C0540);
            R(3) = sp + 24;
            R(4) = R(30) + AC_POS_X;
            BL(0x80855668u, hle_fn_8016F130);
        }
    }
}

/* 0x80855680: probably the model's matrix (setDrawMatrix / calcWorld); calls lb_555e0, fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs ..; fields + 172, + 176, + 180, + 256, + 258, + 260, + 916, + 1744 (by use) */
static void lb_calcModel_5680(GM_CTX) {
    I2_FN(0x80855680u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x808556A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = LB_SID_CARRY;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808556C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x808556D8u, hle_fn_2_E7E30);
    }
    LFS(1, R(31) + AC_POS_Z);
    R(6) = 0x80940000u;
    LFS(2, R(31) + AC_POS_Y);
    R(3) = sp + 28;
    LFS(0, R(31) + AC_POS_X);
    R(4) = sp + 20;
    STFS(sp + 28, 0);
    R(5) = 1;
    LFS(0, F_8_9474);
    STFS(sp + 32, 2);
    FS(0, F(2) + F(0));
    STFS(sp + 36, 1);
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_X));
    st16(base, sp + 20, R(0));
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    st16(base, sp + 22, R(0));
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    st16(base, sp + 24, R(0));
    STFS(sp + 32, 0);
    BL(0x80855728u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x8085573Cu, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80855750u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80855764u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80855778u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80855784u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x80855790u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x8085579Cu, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1744);
    R(3) = R(31) + 1744;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x808557B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808557D0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void lb_createModel_57d0(GM_CTX) {
    I2_FN(0x808557D0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80855804u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80970000u);
    R(5) = LB_DATA_B290;
    R(4) = R(31) - 19800;
    R(3) = R(3) + 4;
    BL(0x80855824u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(4) = R(31) - 19800;
    BL(0x80855834u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1348;
    R(4) = sp + 8;
    R(5) = R(30) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80855854u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1348;
    BL(0x8085585Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1316;
    BL(0x80855864u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80855880: not read further (by use): no calls; fields + 172, + 176, + 180 */
static void lb_55880(GM_CTX) {
    I2_FN(0x80855880u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80970000u;
    R(4) = 0x80970000u;
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, F_8_B270);
    LFS(3, F_266);
    FS(0, F(1) + F(0));
    LFS(1, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_X);
    STFS(R(3) + 1748, 2);
    STFS(R(3) + 1752, 0);
    STFS(R(3) + 1756, 1);
    STFS(R(3) + 1760, 3);
    { uint32_t ea_ = R(3) + 1744; R(12) = ld32(base, ea_); R(3) = ea_; }
    STFS(sp + 8, 2);
    R(12) = gm_u32(R(12) + 12);
    STFS(sp + 16, 1);
    STFS(sp + 12, 0);
    ctx->ctr = R(12);
    { ctx->lr = 0x808558D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808558F0: a member (vtable 0x8096B27C)'s destructor (this, flags; vtable 0x8096B27C) (by use) */
static void lb_mvtB27C_dtor(GM_CTX) {
    I2_FN(0x808558F0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(4) + 908);
    if (CMPU(R(0), 0x1u) != 0) {
        if (CMPU(R(0), 0x2u) != 0) {
            if (CMPU(R(0), 0x3u) == 0) {
                R(5) = ld16(base, (R(4) + 8));
                R(4) = R(5) + 0x10000u;
                R(0) = R(4) - 72;
                R(0) = R(0) & 0xFFFFu;
                if (CMPU(R(0), 0x2u) > 0) {
                    if (CMPU(R(5), 0x1F1u) != 0) {
                        return;
                    }
                }
                { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x80855978u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = LB_SID_CARRY;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x80855990u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(31) + 96);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = LB_SID_DOWN;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x808559BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
            return;
        }
    }
    if (CMPS(R(4), 0) == 0) {
        return;
    }
    R(0) = gm_u32(R(4) + 628);
    R(0) = R(0) & 0x3C000000u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(3) = R(4);
    R(4) = R(31);
    R(5) = 30;
    BL(0x8085593Cu, hle_fn_800542C0);
}

/* 0x808559D0: a member's virtual (its vtable 0x8096B27C + 0xC) (by use) */
static void lb_mvtB27C_C(GM_CTX) {
    I2_FN(0x808559D0u);
    NV_R(31, LB_RO_9440);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = gm_u8(R(4) + 908);
    if (CMPU(R(0), 0x1u) != 0) {
        if (CMPU(R(0), 0x2u) != 0) {
            if (CMPU(R(0), 0x3u) == 0) {
                R(3) = ld16(base, (R(4) + 8));
                R(3) = R(3) + 0x10000u;
                R(0) = R(3) - 412;
                R(0) = R(0) & 0xFFFFu;
                if (CMPU(R(0), 0x1u) <= 0) {
                    R(3) = 2;
                    BL(0x80855AB4u, rndInt__8dGameComFUl_800B2EE0);
                    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                    R(3) = R(31) + 56;
                    LFS(1, R(3) + R(0));
                    R(0) = 0;
                    LFS(0, R(31) + 64);
                    gm_set_u32(R(29) + 1684, R(0));
                    STFS(R(29) + 232, 1);
                    STFS(R(29) + 236, 0);
                }
            }
            return;
        }
    }
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(3) + 492;
        BL(0x80855A1Cu, isFoot__5dBc_cFv_80070CB0);
        if (CMPS(R(3), 0) != 0) {
            return;
        }
    }
    R(3) = 2;
    BL(0x80855A2Cu, rndInt__8dGameComFUl_800B2EE0);
    R(0) = gm_u8(R(29) + 1117);
    R(4) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(3) = R(31) + 56;
    R(5) = 0;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    gm_set_u32(R(29) + 1684, R(5));
    LFS(1, R(3) + R(4));
    LFS(2, R(31) + 64);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 68);
        FS(1, F(1) * F(0));
        FS(2, F(2) * F(0));
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    STFS(R(29) + 232, 1);
    STFS(R(29) + 236, 2);
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(4) = R(29);
    R(5) = 17;
    R(12) = gm_u32(R(12) + 1012);
    ctx->ctr = R(12);
    { ctx->lr = 0x80855A88u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80855AF0: a member's virtual (its vtable 0x8096B27C + 0x10) (by use) */
static void lb_mvtB27C_10(GM_CTX) {
    R(0) = gm_u8(R(4) + 908);
    if (CMPU(R(0), 0x1u) != 0) {
        if (CMPU(R(0), 0x2u) != 0) return;
    }
    LFS(0, R(3) + 232);
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    STFS(R(3) + 232, 0);
}

/* 0x80855B20: not read further (by use): no calls; fields + 4 */
static void lb_55b20(GM_CTX) {
    I2_FN(0x80855B20u);
    R(4) = gm_u32(R(4) + 4);
    NV_R(31, gm_u32(R(3) + FB_PARAM));
    R(0) = gm_u8(R(4) + 908);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    int skip_6 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPU(R(0), 0x2u) != 0) skip_6 = 1;
    }
    if (!skip_6) {
        R(0) = 1;
        gm_set_u32(R(31) + 1704, R(0));
        return;
    }
    if (CMPU(R(0), 0x3u) != 0) {
        return;
    }
    R(0) = ld16(base, (R(4) + 8));
    if (CMPU(R(0), 0x200u) == 0) {
        return;
    }
    int skip_8 = 0;
    if (!CR_BIT(ctx, 0)) {
        skip_8 = 1;
    }
    int skip_10 = 0;
    if (!skip_8) {
        if (CMPU(R(0), 0x171u) == 0) {
            return;
        }
        if (CR_BIT(ctx, 0)) {
            if (CMPU(R(0), 0xB2u) < 0) {
                if (CMPU(R(0), 0x3Bu) == 0) {
                    return;
                }
                if (CR_BIT(ctx, 0)) {
                    skip_10 = 1;
                }
                if (!skip_10) {
                    if (CMPU(R(0), 0xB0u) >= 0) {
                        return;
                    }
                    skip_10 = 1;
                }
            }
            if (!skip_10) {
                if (CMPU(R(0), 0xDDu) == 0) {
                    return;
                }
                skip_10 = 1;
            }
        }
        if (!skip_10) {
            if (CMPU(R(0), 0x1F1u) == 0) {
                return;
            }
            if (!CR_BIT(ctx, 0)) {
                skip_10 = 1;
            }
            if (!skip_10) {
                if (CMPU(R(0), 0x19Eu) >= 0) {
                    skip_10 = 1;
                }
                if (!skip_10) {
                    if (CMPU(R(0), 0x19Cu) >= 0) {
                        return;
                    }
                    skip_10 = 1;
                }
            }
        }
    }
    if (!skip_10) {
        if (CMPU(R(0), 0x214u) < 0) {
            if (CMPU(R(0), 0x207u) == 0) {
                skip_10 = 1;
            }
            if (!skip_10) {
                if (CR_BIT(ctx, 0)) {
                    if (CMPU(R(0), 0x204u) == 0) {
                        skip_10 = 1;
                    }
                    if (!skip_10) {
                        if (!CR_BIT(ctx, 0)) {
                            return;
                        }
                        if (CMPU(R(0), 0x202u) >= 0) {
                            return;
                        }
                        skip_10 = 1;
                    }
                }
                if (!skip_10) {
                    if (CMPU(R(0), 0x209u) >= 0) {
                        skip_10 = 1;
                    }
                    if (!skip_10) {
                        return;
                    }
                }
            }
        }
        if (!skip_10) {
            if (CMPU(R(0), 0x22Fu) == 0) {
                return;
            }
            if (CR_BIT(ctx, 0)) {
                if (CMPU(R(0), 0x216u) >= 0) {
                    skip_10 = 1;
                }
                if (!skip_10) {
                    return;
                }
            }
            if (!skip_10) {
                if (CMPU(R(0), 0x233u) == 0) {
                    return;
                }
            }
        }
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80855C34u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = LB_SID_CARRY;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80855C4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = LB_SID_DOWN;
        ctx->ctr = R(12);
        { ctx->lr = 0x80855C78u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80855C90: daLightBlock_c::block_hit_init (vtable 0x8096B2B8 + 0x64) */
static void lb_block_hit_init(GM_CTX) {
    I2_FN(0x80855C90u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80855CB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = LB_SID_WAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80855CD0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80940000u;
        LFS(1, R(31) + AC_SPEED_Y);
        LFS(0, F_0_944C);
        if (wm_fle(GM_PASS, 1, 0)) {
            R(3) = 0x80940000u;
            LFS(0, F_2);
            STFS(R(31) + AC_SPEED_Y, 0);
        }
    }
}

/* 0x80855D20: daLightBlock_c::setDeathInfo_Quake (vtable 0x8096B2B8 + 0x144; the slot's name from NSMBW-Decomp's dEn_c) */
static void lb_setDeathInfo_Quake(GM_CTX) {
    I2_FN(0x80855D20u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80855D48u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = LB_SID_WAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80855D60u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80940000u;
        LFS(1, R(31) + AC_SPEED_Y);
        LFS(0, F_0_944C);
        if (wm_fle(GM_PASS, 1, 0)) {
            R(0) = gm_u32(R(31) + 1692);
            if (CMPS(R(0), 0) == 0) {
                R(3) = 0x80940000u;
                R(0) = 70;
                LFS(0, F_2);
                STFS(R(31) + AC_SPEED_Y, 0);
                gm_set_u32(R(31) + 1692, R(0));
            }
        }
    }
}

/* 0x80855DC0: daLightBlock_c::setEatTongue (vtable 0x8096B2B8 + 0x80) */
static void lb_setEatTongue(GM_CTX) {
    I2_FN(0x80855DC0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(3) + 1452;
    BL(0x80855DE4u, hle_release__9dBg_ctr_cFv);
    R(0) = 0;
    gm_set_u32(R(30) + 1708, R(0));
    R(3) = R(30);
    R(4) = R(31);
    BL(0x80855DF8u, hle_eatIn__5dEn_cFv);
}

/* 0x80855E10: daLightBlock_c::isSpinLiftUpEnable (vtable 0x8096B2B8 + 0x74) */
static void lb_isSpinLiftUpEnable(GM_CTX) {
    I2_FN(0x80855E10u);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80855E2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = LB_SID_WAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80855E44u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80855E60: daLightBlock_c::setSpinLiftUpActor (vtable 0x8096B2B8 + 0x78) */
static void lb_setSpinLiftUpActor(GM_CTX) {
    I2_FN(0x80855E60u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 96);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80855E90u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    gm_set_u8(R(30) + 909, (uint8_t)R(0));
    R(3) = R(30);
    R(4) = LB_SID_CARRY;
    gm_set_u32(R(30) + 1508, R(31));
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80855EB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80855ED0: not read further (by use): calls SmoothRotation__FPsss; fields + 258, + 1688 */
static void lb_55ed0(GM_CTX) {
    I2_FN(0x80855ED0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1688);
    if (CMPS(R(0), 0) != 0) {
        R(0) = (int16_t)ld16(base, (R(3) + 258));
        R(3) = sp + 8;
        st16(base, sp + 8, R(0));
        R(4) = 0;
        R(5) = 2048;
        BL(0x80855F08u, hle_SmoothRotation__FPsss);
        R(0) = (int16_t)ld16(base, sp + 8);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        st16(base, (R(31) + AC_ANGLE_Y), R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u32(R(31) + 1688, R(0));
        }
    }
}

/* 0x80855F40: daLightBlock_c::setWaterSpeed (vtable 0x8096B2B8 + 0x21C; the slot's name from NSMBW-Decomp's dEn_c) */
static void lb_setWaterSpeed(GM_CTX) {
    R(5) = 0x80940000u;
    R(4) = 0x80430000u;
    LFS(3, F_0_5);
    R(5) = 0x80430000u;
    LFS(0, F_M1_5);
    LFS(2, F_M0_0625);
    FS(0, F(3) * F(0));
    LFS(1, R(3) + AC_SPEED_MAX_Y);
    FS(2, F(3) * F(2));
    cr_fcmp(ctx, 0, F(1), F(0));
    STFS(R(3) + AC_ACCEL_Y, 2);
    if (CR_BIT(ctx, 0)) {
        STFS(R(3) + 248, 0);
    } else {
        R(4) = 0x80430000u;
        LFS(0, F_1_5);
        FS(0, F(3) * F(0));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            STFS(R(3) + 248, 0);
        }
    }
    R(5) = 0x80940000u;
    R(4) = 0x80430000u;
    LFS(1, F_0_5);
    LFS(0, F_M1_5);
    LFS(2, R(3) + 280);
    FS(0, F(1) * F(0));
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(3) + 280, 0);
    } else {
        R(4) = 0x80430000u;
        LFS(0, F_1_5);
        FS(0, F(1) * F(0));
        cr_fcmp(ctx, 0, F(2), F(0));
        if (CR_BIT(ctx, 1)) {
            STFS(R(3) + 280, 0);
        }
    }
    R(5) = 0x80940000u;
    R(4) = 0x80430000u;
    LFS(1, F_0_5);
    LFS(0, F_M1_5);
    LFS(2, R(3) + 236);
    FS(0, F(1) * F(0));
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(3) + 236, 0);
        return;
    }
    R(4) = 0x80430000u;
    LFS(0, F_1_5);
    FS(0, F(1) * F(0));
    cr_fcmp(ctx, 0, F(2), F(0));
    if ((!CR_BIT(ctx, 1))) return;
    STFS(R(3) + 236, 0);
}

/* 0x80856020: not read further (by use): calls DoStuffAndMarkDead */
static void lb_56020(GM_CTX) {
    R(5) = 0x80940000u;
    R(4) = R(3) + AC_POS_X;
    LFS(1, F_1_948C);
    hle_DoStuffAndMarkDead(ctx, base); return;
}

/* 0x80856030: not read further (by use): calls setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d, entry__9dBg_ctr_cFv; fields + 911, + 1708 */
static void lb_56030(GM_CTX) {
    I2_FN(0x80856030u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1708);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0x80940000u;
        LFS(0, F_1_948C);
        R(4) = R(30);
        STFS(sp + 8, 0);
        R(5) = LB_DATA_B274;
        R(8) = sp + 8;
        R(6) = 3;
        STFS(sp + 12, 0);
        STFS(sp + 16, 0);
        R(7) = gm_u8(R(3) + 911);
        R(3) = R(3) + 1452;
        BL(0x8085608Cu, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
        R(0) = 2048;
        gm_set_u32(R(30) + 1660, R(0));
        R(3) = R(30) + 1452;
        BL(0x8085609Cu, hle_entry__9dBg_ctr_cFv);
        R(0) = 1;
        gm_set_u32(R(30) + 1508, R(31));
        gm_set_u32(R(30) + 1708, R(0));
    }
}

/* 0x808560C0: not read further (by use): calls getPlayer__9daPyMng_cFi, checkFootEnm__5dBc_cFv, checkHead__5dBc_cFUl, checkWallEnm__5dBc_cFPf; fields + 172, + 176, + 180, + 628, + 909, + 1412, + 1424, + 1436 */
static void lb_560c0(GM_CTX) {
    I2_FN(0x808560C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    R(3) = gm_u8(R(3) + 909);
    STFS(sp + 12, 2);
    R(3) = (int8_t)R(3);
    STFS(sp + 16, 1);
    STFS(sp + 20, 0);
    BL(0x80856100u, hle_getPlayer__9daPyMng_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        LFS(2, R(3) + 172);
        LFS(1, R(3) + 176);
        LFS(0, R(3) + 180);
        STFS(sp + 12, 2);
        STFS(sp + 16, 1);
        STFS(sp + 20, 0);
    }
    R(5) = gm_u32(R(31) + 1412);
    R(3) = R(31) + 492;
    R(4) = gm_u32(R(31) + 1424);
    NV_R(29, 0);
    R(0) = gm_u32(R(31) + 1436);
    R(5) = R(5) | 0x80000000u;
    R(4) = R(4) | 0x80000000u;
    gm_set_u32(R(31) + 1412, R(5));
    R(0) = R(0) | 0x80000000u;
    gm_set_u32(R(31) + 1424, R(4));
    gm_set_u32(R(31) + 1436, R(0));
    BL(0x80856154u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        NV_R(29, R(29) | 0x1u);
    }
    R(4) = gm_u32(R(31) + 628);
    R(3) = R(31) + 492;
    BL(0x8085616Cu, checkHead__5dBc_cFUl_8006EF40);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(29) | 0x2u;
        NV_R(29, R(0) & 0xFFu);
    }
    R(4) = 0x80940000u;
    R(3) = R(31) + 492;
    LFS(0, F_M1);
    R(4) = sp + 8;
    STFS(sp + 8, 0);
    BL(0x80856194u, checkWallEnm__5dBc_cFPf_80072CB0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(29) | 0x4u;
        NV_R(29, R(0) & 0xFFu);
    }
    R(4) = 0x80940000u;
    R(3) = R(31) + 492;
    LFS(0, F_1_948C);
    R(4) = sp + 8;
    STFS(sp + 8, 0);
    BL(0x808561BCu, checkWallEnm__5dBc_cFPf_80072CB0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(29) | 0x8u;
        NV_R(29, R(0) & 0xFFu);
    }
    R(0) = R(29) & 0x1u;
    CR0(ctx, R(0));
    R(3) = R(29) & 0xFFu;
    R(4) = 0;
    if (!CR_BIT(ctx, 2)) {
        R(4) = 1;
    }
    R(0) = R(3) & 0x2u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(4) + 1;
    }
    R(0) = R(3) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(4) + 1;
    }
    R(0) = R(3) & 0x8u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(4) + 1;
    }
    if (CMPS(R(4), 2) >= 0) {
        R(3) = 0x80940000u;
        LFS(2, sp + 12);
        LFS(1, F_1_948C);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        LFS(0, sp + 16);
        STFS(R(31) + AC_POS_X, 2);
        FS(0, F(1) + F(0));
        STFS(R(31) + AC_POS_Y, 0);
        if (!CR_BIT(ctx, 2)) {
            gm_set_u32(R(31) + 1508, R(30));
        }
    }
    R(4) = gm_u32(R(31) + 1412);
    R(3) = gm_u32(R(31) + 1424);
    R(0) = gm_u32(R(31) + 1436);
    R(4) = R(4) & 0x7FFFFFFFu;
    R(3) = R(3) & 0x7FFFFFFFu;
    gm_set_u32(R(31) + 1412, R(4));
    R(0) = R(0) & 0x7FFFFFFFu;
    gm_set_u32(R(31) + 1424, R(3));
    gm_set_u32(R(31) + 1436, R(0));
}

/* 0x80856280: daLightBlock_c::initializeState_Wait (its StateID's, sinit) */
static void lb_initializeState_Wait(GM_CTX) {
    R(0) = 1;
    R(4) = LB_RO_9440;
    gm_set_u32(R(3) + 1684, R(0));
    LFS(2, R(4) + 12);
    LFS(1, R(4) + 84);
    LFS(0, R(4) + 88);
    STFS(R(3) + AC_SPEED_X, 2);
    STFS(R(3) + AC_SPEED_Y, 2);
    STFS(R(3) + AC_SPEED_Z, 2);
    STFS(R(3) + AC_ACCEL_Y, 1);
    STFS(R(3) + AC_SPEED_MAX_Y, 0);
}

/* 0x808562C0: daLightBlock_c::finalizeState_Wait (its StateID's, sinit) */
static void lb_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x808562D0: daLightBlock_c::executeState_Wait (its StateID's, sinit) */
static void lb_executeState_Wait(GM_CTX) {
    I2_FN(0x808562D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, LB_RO_9440);
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 1704);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0;
        BL(0x80856308u, hle_fn_2_E8880);
    }
    R(3) = R(29);
    BL(0x80856310u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x80856318u, hle_doSpriteMovement);
    R(0) = gm_u32(R(29) + 1708);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(29) + 1452;
        BL(0x8085632Cu, hle_calc__9dBg_ctr_cFv);
    }
    R(3) = R(29) + 492;
    NV_R(30, 0);
    BL(0x80856338u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(29) + 1684);
        LFS(0, R(31) + 12);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
        STFS(R(29) + AC_SPEED_Y, 0);
        if (CR_BIT(ctx, 0)) {
            LFS(0, R(29) + AC_SPEED_X);
            LFS(2, R(31) + 68);
            R(0) = gm_u8(R(29) + 1117);
            FS(1, F(0) * F(2));
            LFS(0, R(31) + 72);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            STFS(R(29) + AC_SPEED_Y, 0);
            STFS(R(29) + AC_SPEED_X, 1);
            if (!CR_BIT(ctx, 2)) {
                FS(0, F(0) * F(2));
                STFS(R(29) + AC_SPEED_Y, 0);
            }
            R(3) = gm_u32(R(29) + 1684);
            R(0) = R(3) + 1;
            gm_set_u32(R(29) + 1684, R(0));
        } else {
            NV_R(30, 1);
            STFS(R(29) + AC_SPEED_X, 0);
        }
    }
    R(4) = gm_u32(R(29) + 628);
    R(3) = R(29) + 492;
    BL(0x808563A4u, checkHead__5dBc_cFUl_8006EF40);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 92);
        STFS(R(29) + AC_SPEED_Y, 0);
    }
    LFS(0, R(31) + 76);
    R(3) = R(29) + 492;
    STFS(sp + 8, 0);
    R(4) = sp + 8;
    BL(0x808563C8u, checkWallEnm__5dBc_cFPf_80072CB0);
    LFS(0, R(31) + 80);
    NV_R(31, R(3));
    STFS(sp + 8, 0);
    R(3) = R(29) + 492;
    R(4) = sp + 8;
    BL(0x808563E0u, checkWallEnm__5dBc_cFPf_80072CB0);
    R(4) = gm_u32(R(29) + 628);
    R(0) = R(31) | R(3);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    R(0) = R(4) | R(0);
    gm_set_u32(R(29) + 628, R(0));
    int skip_11 = 0;
    if (CR_BIT(ctx, 2)) {
        if (CMPS(R(3), 0) == 0) skip_11 = 1;
    }
    if (!skip_11) {
        LFS(1, R(29) + AC_SPEED_X);
        LFS(0, R(29) + AC_LAST_POS_X);
        FU(1) = FU(1) ^ 0x8000000000000000ull;
        STFS(R(29) + AC_POS_X, 0);
        STFS(R(29) + AC_SPEED_X, 1);
    }
    if (CMPS(R(30), 0) != 0) {
        R(5) = 0x80430000u;
        R(3) = R(29);
        R(4) = R(5) - 25336;
        LFS(1, D_80429D08);
        LFS(0, R(4) + 4);
        R(5) = sp + 16;
        STFS(sp + 16, 1);
        R(4) = 4;
        STFS(sp + 20, 0);
        BL(0x80856444u, fn_800651C0);
    }
    R(3) = R(29);
    BL(0x8085644Cu, hle_fn_2_E8720);
    R(3) = R(29);
    BL(0x80856454u, hle_fn_2_E8870);
}

/* 0x80856470: daLightBlock_c::initializeState_Carry (its StateID's, sinit) */
static void lb_initializeState_Carry(GM_CTX) {
    I2_FN(0x80856470u);
    R(4) = 4;
    R(0) = 9;
    NV_R(31, R(3));
    R(5) = gm_u8(R(3) + 909);
    gm_set_u8(R(3) + 373, (uint8_t)R(0));
    R(5) = (int8_t)R(5);
    BL(0x8085649Cu, fn_80065480);
    R(0) = 0;
    gm_set_u32(R(31) + 1708, R(0));
}

/* 0x808564C0: daLightBlock_c::finalizeState_Carry (its StateID's, sinit) */
static void lb_finalizeState_Carry(GM_CTX) {
    I2_FN(0x808564C0u);
    NV_R(31, R(3));
    R(3) = gm_u8(R(3) + 909);
    R(3) = (int8_t)R(3);
    BL(0x808564E0u, hle_getPlayer__9daPyMng_cFi);
    R(4) = R(31);
    BL(0x808564E8u, hle_fn_8012E510);
    R(0) = gm_u32(R(31) + 300);
    R(0) = R(0) & 0xFFFFFFFCu;
    gm_set_u32(R(31) + 300, R(0));
}

/* 0x80856510: daLightBlock_c::executeState_Carry (its StateID's, sinit) */
static void lb_executeState_Carry(GM_CTX) {
    I2_FN(0x80856510u);
    NV_R(31, R(3));
    R(3) = gm_u8(R(3) + 909);
    R(3) = (int8_t)R(3);
    BL(0x80856534u, hle_getPlayer__9daPyMng_cFi);
    NV_R(30, R(3));
    R(4) = 70;
    BL(0x80856540u, hle_testFlag__10daPlBase_cFi);
    if (CMPS(R(3), 0) == 0) {
        R(0) = 0;
        gm_set_u8(R(31) + 373, (uint8_t)R(0));
    } else {
        R(3) = R(31);
        R(4) = R(30);
        BL(0x80856560u, hle_fn_2_E8880);
    }
    R(3) = gm_u32(R(31) + 300);
    R(0) = R(3) & 0x2u;
    CR0(ctx, R(0));
    int skip_12 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = R(3) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = 4;
            BL(0x80856580u, hle_testFlag__10daPlBase_cFi);
            if (CMPS(R(3), 0) == 0) skip_12 = 1;
        }
    }
    int skip_13 = 0;
    if (!skip_12) {
        R(0) = gm_u32(R(31) + 300);
        NV_R(30, 0);
        R(0) = R(0) & 0x2u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            NV_R(30, 1);
        } else {
            R(4) = gm_u32(R(31) + 1424);
            R(3) = gm_u32(R(31) + 1436);
            R(0) = gm_u8(R(31) + 909);
            R(4) = R(4) | 0x900000u;
            R(3) = R(3) | 0x900000u;
            gm_set_u32(R(31) + 1424, R(4));
            gm_set_u32(R(31) + 1436, R(3));
            gm_set_u8(R(31) + 644, (uint8_t)R(0));
        }
        R(3) = 0x80940000u;
        R(0) = gm_u8(R(31) + 304);
        LFS(0, F_M0_1875);
        gm_set_u8(R(31) + 840, (uint8_t)R(0));
        R(3) = R(31);
        R(4) = LB_SID_THROW;
        STFS(R(31) + AC_ACCEL_Y, 0);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x808565F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(30), 0) == 0) {
            skip_13 = 1;
        }
        if (!skip_13) {
            R(3) = 0x80940000u;
            LFS(0, F_0_944C);
            STFS(R(31) + AC_SPEED_X, 0);
            skip_13 = 1;
        }
    }
    if (!skip_13) {
        R(3) = R(30);
        BL(0x80856610u, hle_fn_80129910);
        R(0) = (int16_t)ld16(base, (R(30) + 258));
        R(3) = (int16_t)R(3);
        R(0) = R(0) + R(3);
        st16(base, (R(31) + AC_ANGLE_Y), R(0));
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x8085662Cu, checkHead__5dBc_cFUl_8006EF40);
    R(3) = R(31);
    BL(0x80856634u, hle_fn_2_E7E30);
    R(3) = R(31) + 1452;
    BL(0x8085663Cu, hle_calc__9dBg_ctr_cFv);
}

/* 0x80856660: daLightBlock_c::initializeState_Throw (its StateID's, sinit) */
static void lb_initializeState_Throw(GM_CTX) {
    I2_FN(0x80856660u);
    NV_R(31, LB_RO_9440);
    NV_R(30, R(3));
    R(3) = gm_u8(R(3) + 909);
    R(3) = (int8_t)R(3);
    BL(0x8085668Cu, hle_getPlayer__9daPyMng_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    LFS(2, R(31) + 12);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(30) + 840);
        R(4) = R(31) + 96;
        LFS(2, R(31) + 104);
        LFS(1, R(3) + 232);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(0, R(4) + R(0));
        FS(1, F(2) * F(1));
        FS(2, F(0) + F(1));
    }
    LFS(1, R(31) + 108);
    R(3) = R(30);
    LFS(0, R(31) + 12);
    STFS(R(30) + AC_SPEED_X, 2);
    STFS(R(30) + AC_SPEED_Y, 1);
    STFS(R(30) + AC_SPEED_Z, 0);
    BL(0x808566D4u, hle_fn_2_E8910);
    R(0) = 1;
    R(3) = 18;
    NV_R(31, 0);
    gm_set_u32(R(30) + 1680, R(3));
    R(3) = R(30) + 1452;
    gm_set_u32(R(30) + 1684, R(31));
    gm_set_u32(R(30) + 1688, R(0));
    gm_set_u32(R(30) + 1696, R(0));
    BL(0x808566F8u, hle_release__9dBg_ctr_cFv);
    LFS(0, R(30) + 1712);
    R(0) = 9;
    gm_set_u32(R(30) + 1708, R(31));
    gm_set_u8(R(30) + 373, (uint8_t)R(0));
    STFS(R(30) + AC_POS_Z, 0);
}

/* 0x80856730: daLightBlock_c::finalizeState_Throw (its StateID's, sinit) */
static void lb_finalizeState_Throw(GM_CTX) {
    R(0) = gm_u32(R(3) + 1660);
    R(4) = 0xFF700000u;
    R(8) = R(4) - 1;
    R(7) = gm_u32(R(3) + 1424);
    R(5) = R(0) & 0xFFFFEFFFu;
    R(6) = gm_u32(R(3) + 1436);
    R(7) = R(7) & R(8);
    R(4) = -1;
    R(6) = R(6) & R(8);
    R(0) = 0;
    gm_set_u32(R(3) + 1424, R(7));
    gm_set_u32(R(3) + 1436, R(6));
    gm_set_u32(R(3) + 1660, R(5));
    gm_set_u8(R(3) + 644, (uint8_t)R(4));
    gm_set_u8(R(3) + 373, (uint8_t)R(0));
    hle_fn_80065CB0(ctx, base); return;
}

/* 0x80856770: daLightBlock_c::executeState_Throw (its StateID's, sinit) */
static void lb_executeState_Throw(GM_CTX) {
    I2_FN(0x80856770u);
    NV_R(31, LB_RO_9440);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 1680);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 1680, R(0));
    }
    R(0) = gm_u32(R(3) + 1680);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(R(3) + 1704);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x808567C8u, hle_fn_2_E8880);
            R(0) = 4096;
            gm_set_u32(R(30) + 1660, R(0));
        }
    }
    R(3) = R(30);
    BL(0x808567D8u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x808567E0u, hle_doSpriteMovement);
    R(3) = R(30);
    BL(0x808567E8u, hle_fn_2_E8720);
    R(3) = R(30) + 492;
    BL(0x808567F0u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(30) + 1684);
        if (CMPS(R(0), 0) == 0) {
            LFS(0, R(30) + AC_SPEED_X);
            LFS(2, R(31) + 68);
            R(0) = gm_u8(R(30) + 1117);
            FS(1, F(0) * F(2));
            LFS(0, R(31) + 72);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            STFS(R(30) + AC_SPEED_Y, 0);
            STFS(R(30) + AC_SPEED_X, 1);
            if (!CR_BIT(ctx, 2)) {
                FS(0, F(0) * F(2));
                STFS(R(30) + AC_SPEED_Y, 0);
            }
            R(3) = gm_u32(R(30) + 1684);
            R(0) = R(3) + 1;
            gm_set_u32(R(30) + 1684, R(0));
        } else {
            LFS(0, R(31) + 12);
            R(0) = 0;
            STFS(R(30) + AC_SPEED_Y, 0);
            R(3) = R(30);
            gm_set_u32(R(30) + 1696, R(0));
            R(4) = LB_SID_WAIT;
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x8085686Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(4) = gm_u32(R(30) + 628);
    R(3) = R(30) + 492;
    BL(0x80856878u, checkHead__5dBc_cFUl_8006EF40);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(31) + 92);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(3) = R(30);
    BL(0x80856890u, hle_fn_80097050);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(30) + AC_SPEED_X);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        STFS(R(30) + AC_SPEED_X, 0);
    }
    R(0) = gm_u32(R(30) + 1708);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(30) + 1452;
        BL(0x808568B8u, hle_calc__9dBg_ctr_cFv);
    }
    R(3) = R(30);
    BL(0x808568C0u, hle_fn_2_E8870);
}

/* 0x808568E0: daLightBlock_c::initializeState_Down (its StateID's, sinit) */
static void lb_initializeState_Down(GM_CTX) {
    I2_FN(0x808568E0u);
    R(4) = 0x80940000u;
    LFS(0, F_0_944C);
    NV_R(30, R(3));
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
    BL(0x80856910u, hle_fn_2_E8910);
    R(0) = 1;
    R(3) = 18;
    NV_R(31, 0);
    gm_set_u32(R(30) + 1680, R(3));
    R(3) = R(30) + 1452;
    gm_set_u32(R(30) + 1684, R(31));
    gm_set_u32(R(30) + 1688, R(0));
    gm_set_u32(R(30) + 1696, R(0));
    BL(0x80856934u, hle_release__9dBg_ctr_cFv);
    LFS(0, R(30) + 1712);
    gm_set_u32(R(30) + 1708, R(31));
    STFS(R(30) + AC_POS_Z, 0);
}

/* 0x80856960: daLightBlock_c::finalizeState_Down (its StateID's, sinit) */
static void lb_finalizeState_Down(GM_CTX) {
    hle_fn_2_E8F80(ctx, base); return;
}

/* 0x80856970: daLightBlock_c::executeState_Down (its StateID's, sinit) */
static void lb_executeState_Down(GM_CTX) {
    hle_fn_2_E8FC0(ctx, base); return;
}

/* 0x80856980: daLightBlock_c::initializeState_EatOut (vtable 0x8096B2B8 + 0x1E4; the slot's name from NSMBW-Decomp's dEn_c) */
static void lb_initializeState_EatOut(GM_CTX) {
    I2_FN(0x80856980u);
    gptr sp = gm_frame_sp;
    NV_R(31, LB_RO_9440);
    NV_R(29, R(3));
    R(3) = gm_u32(R(3) + 872);
    BL(0x808569B8u, hle_search__7fBase_cFUi);
    LFS(0, R(29) + AC_POS_Z);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    LFS(1, R(29) + AC_POS_Y);
    NV_R(30, R(3));
    LFS(2, R(29) + AC_POS_X);
    STFS(sp + 12, 2);
    LFS(31, R(31) + 12);
    STFS(sp + 16, 1);
    STFS(sp + 20, 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(29) + 840);
        R(4) = R(31) + 112;
        R(12) = gm_u32(R(3) + 96);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(2, R(3) + 172);
        LFS(4, R(4) + R(0));
        LFS(3, R(3) + 232);
        LFS(1, R(3) + 176);
        LFS(0, R(3) + 180);
        FS(31, F(4) + F(3));
        R(12) = gm_u32(R(12) + 108);
        STFS(sp + 12, 2);
        STFS(sp + 16, 1);
        STFS(sp + 20, 0);
        ctx->ctr = R(12);
        { ctx->lr = 0x80856A20u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        gm_set_u8(R(29) + 909, (uint8_t)R(0));
    }
    F(1) = frsp(F(31));
    LFS(5, R(31) + 76);
    LFS(0, R(29) + AC_POS_Y);
    LFS(3, R(29) + 1712);
    FU(4) = FU(1) & ~0x8000000000000000ull;
    STFS(R(29) + AC_POS_Z, 3);
    FS(2, F(0) + F(5));
    LFS(1, R(31) + 12);
    LFS(0, R(31) + 112);
    F(3) = frsp(F(4));
    STFS(R(29) + AC_POS_Y, 2);
    cr_fcmp(ctx, 0, F(3), F(0));
    STFS(R(29) + AC_SPEED_X, 31);
    STFS(R(29) + AC_SPEED_Y, 5);
    STFS(R(29) + AC_SPEED_Z, 1);
    if (CR_BIT(ctx, 0)) {
        R(0) = gm_u8(R(29) + 840);
        R(3) = R(31) + 112;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(0, R(3) + R(0));
        STFS(R(29) + AC_SPEED_X, 0);
    }
    R(0) = gm_u32(R(29) + 380);
    R(3) = R(29) + 328;
    R(0) = R(0) | 0x8000u;
    gm_set_u32(R(29) + 380, R(0));
    BL(0x80856A90u, hle_ActivePhysics_AddToList);
    R(5) = gm_u32(R(29) + 1412);
    R(6) = 9;
    R(4) = gm_u32(R(29) + 1424);
    R(3) = R(29) + 492;
    R(0) = gm_u32(R(29) + 1436);
    R(5) = R(5) | 0x80000000u;
    R(4) = R(4) | 0x80000000u;
    gm_set_u8(R(29) + 373, (uint8_t)R(6));
    R(0) = R(0) | 0x80000000u;
    NV_R(28, 0);
    gm_set_u32(R(29) + 1412, R(5));
    gm_set_u32(R(29) + 1424, R(4));
    gm_set_u32(R(29) + 1436, R(0));
    BL(0x80856AC8u, checkFootEnm__5dBc_cFv_80072BC0);
    if (CMPS(R(3), 0) != 0) {
        NV_R(28, R(28) | 0x1u);
    }
    R(4) = gm_u32(R(29) + 628);
    R(3) = R(29) + 492;
    BL(0x80856AE0u, checkHead__5dBc_cFUl_8006EF40);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(28) | 0x2u;
        NV_R(28, R(0) & 0xFFu);
    }
    LFS(0, R(31) + 80);
    R(3) = R(29) + 492;
    STFS(sp + 8, 0);
    R(4) = sp + 8;
    BL(0x80856B04u, checkWallEnm__5dBc_cFPf_80072CB0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(28) | 0x4u;
        NV_R(28, R(0) & 0xFFu);
    }
    LFS(0, R(31) + 76);
    R(3) = R(29) + 492;
    STFS(sp + 8, 0);
    R(4) = sp + 8;
    BL(0x80856B28u, checkWallEnm__5dBc_cFPf_80072CB0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(28) | 0x8u;
        NV_R(28, R(0) & 0xFFu);
    }
    R(0) = R(28) & 0x1u;
    CR0(ctx, R(0));
    R(3) = R(28) & 0xFFu;
    R(4) = 0;
    if (!CR_BIT(ctx, 2)) {
        R(4) = 1;
    }
    R(0) = R(3) & 0x2u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(4) + 1;
    }
    R(0) = R(3) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(4) + 1;
    }
    R(0) = R(3) & 0x8u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(4) + 1;
    }
    if (CMPS(R(4), 2) >= 0) {
        LFS(1, R(31) + 76);
        R(0) = 18;
        LFS(0, sp + 16);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        LFS(2, sp + 12);
        FS(0, F(1) + F(0));
        STFS(R(29) + AC_POS_X, 2);
        STFS(R(29) + AC_POS_Y, 0);
        gm_set_u32(R(29) + 1680, R(0));
        if (!CR_BIT(ctx, 2)) {
            gm_set_u32(R(29) + 1508, R(30));
        }
    }
    R(4) = gm_u32(R(29) + 1412);
    R(3) = gm_u32(R(29) + 1424);
    R(0) = gm_u32(R(29) + 1436);
    R(4) = R(4) & 0x7FFFFFFFu;
    R(3) = R(3) & 0x7FFFFFFFu;
    gm_set_u32(R(29) + 1412, R(4));
    R(0) = R(0) & 0x7FFFFFFFu;
    gm_set_u32(R(29) + 1424, R(3));
    gm_set_u32(R(29) + 1436, R(0));
}

/* 0x80856BF0: daLightBlock_c::finalizeState_EatOut (vtable 0x8096B2B8 + 0x1EC; the slot's name from NSMBW-Decomp's dEn_c) */
static void lb_finalizeState_EatOut(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 876, (uint8_t)R(0));
    gm_set_u8(R(3) + 373, (uint8_t)R(0));
    hle_fn_80065CB0(ctx, base); return;
}

/* 0x80856C00: daLightBlock_c::executeState_EatOut (vtable 0x8096B2B8 + 0x1E8; the slot's name from NSMBW-Decomp's dEn_c) */
static void lb_executeState_EatOut(GM_CTX) {
    hle_fn_2_E8FC0(ctx, base); return;
}

/* 0x80856C10: daLightBlock_c::dtor (vtable 0x8096B2B8 + 0x48) */
static void lb_dtor(GM_CTX) {
    I2_FN(0x80856C10u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1716;
        BL(0x80856C40u, hle_fn_8016A780);
        R(3) = R(30) + 1452;
        R(4) = -1;
        BL(0x80856C4Cu, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x80856C58u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80856C64u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80856C70u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80856C80u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80856CA0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void lb_sinit(GM_CTX) {
    I2_FN(0x80856CA0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 240;
    NV_R(28, LB_PROFILE);
    R(3) = R(28) + 748;
    NV_R(26, gm_u32(R(28) + 748));
    R(6) = R(28) + 760;
    R(5) = R(28) + 772;
    R(12) = gm_u32(R(3) + 4);
    NV_R(27, LB_BSS_C320);
    R(11) = gm_u32(R(3) + 8);
    NV_R(29, LB_RO_9440);
    R(10) = gm_u32(R(28) + 760);
    R(4) = R(28) + 928;
    R(9) = gm_u32(R(6) + 4);
    R(3) = R(27) + 16;
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 772);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 168, R(26));
    gm_set_u32(sp + 172, R(12));
    gm_set_u32(sp + 176, R(11));
    gm_set_u32(sp + 180, R(10));
    gm_set_u32(sp + 184, R(9));
    gm_set_u32(sp + 188, R(8));
    gm_set_u32(sp + 192, R(7));
    gm_set_u32(sp + 196, R(6));
    gm_set_u32(sp + 200, R(0));
    BL(0x80856D2Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 16;
    NV_R(26, gm_u32(sp + 192));
    NV_R(30, LB_DATA_B6D4);
    R(12) = gm_u32(sp + 196);
    NV_R(31, 0x80850000u);
    R(11) = gm_u32(sp + 200);
    R(4) = R(31) + 28912;
    R(10) = gm_u32(sp + 180);
    R(5) = R(27) + 0;
    R(9) = gm_u32(sp + 184);
    R(8) = gm_u32(sp + 188);
    R(7) = gm_u32(sp + 168);
    R(6) = gm_u32(sp + 172);
    R(0) = gm_u32(sp + 176);
    gm_set_u32(R(27) + 16, R(30));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80856D94u, __register_global_object_8076D820);
    R(3) = R(28) + 784;
    R(6) = R(28) + 796;
    R(5) = R(28) + 808;
    NV_R(26, gm_u32(R(28) + 784));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 960;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(27) + 80;
    R(10) = gm_u32(R(28) + 796);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 808);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 132, R(26));
    gm_set_u32(sp + 136, R(12));
    gm_set_u32(sp + 140, R(11));
    gm_set_u32(sp + 144, R(10));
    gm_set_u32(sp + 148, R(9));
    gm_set_u32(sp + 152, R(8));
    gm_set_u32(sp + 156, R(7));
    gm_set_u32(sp + 160, R(6));
    gm_set_u32(sp + 164, R(0));
    BL(0x80856DF4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 80;
    NV_R(26, gm_u32(sp + 156));
    R(12) = gm_u32(sp + 160);
    R(4) = R(31) + 28912;
    R(11) = gm_u32(sp + 164);
    R(5) = R(27) + 64;
    R(10) = gm_u32(sp + 144);
    R(9) = gm_u32(sp + 148);
    R(8) = gm_u32(sp + 152);
    R(7) = gm_u32(sp + 132);
    R(6) = gm_u32(sp + 136);
    R(0) = gm_u32(sp + 140);
    gm_set_u32(R(27) + 80, R(30));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80856E50u, __register_global_object_8076D820);
    R(3) = R(28) + 820;
    R(6) = R(28) + 832;
    R(5) = R(28) + 844;
    NV_R(26, gm_u32(R(28) + 820));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 992;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(27) + 144;
    R(10) = gm_u32(R(28) + 832);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 844);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 96, R(26));
    gm_set_u32(sp + 100, R(12));
    gm_set_u32(sp + 104, R(11));
    gm_set_u32(sp + 108, R(10));
    gm_set_u32(sp + 112, R(9));
    gm_set_u32(sp + 116, R(8));
    gm_set_u32(sp + 120, R(7));
    gm_set_u32(sp + 124, R(6));
    gm_set_u32(sp + 128, R(0));
    BL(0x80856EB0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 144;
    NV_R(26, gm_u32(sp + 120));
    R(12) = gm_u32(sp + 124);
    R(4) = R(31) + 28912;
    R(11) = gm_u32(sp + 128);
    R(5) = R(27) + 128;
    R(10) = gm_u32(sp + 108);
    R(9) = gm_u32(sp + 112);
    R(8) = gm_u32(sp + 116);
    R(7) = gm_u32(sp + 96);
    R(6) = gm_u32(sp + 100);
    R(0) = gm_u32(sp + 104);
    gm_set_u32(R(27) + 144, R(30));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80856F0Cu, __register_global_object_8076D820);
    R(3) = R(28) + 856;
    R(6) = R(28) + 868;
    R(5) = R(28) + 880;
    NV_R(26, gm_u32(R(28) + 856));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1024;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(27) + 208;
    R(10) = gm_u32(R(28) + 868);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 880);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 60, R(26));
    gm_set_u32(sp + 64, R(12));
    gm_set_u32(sp + 68, R(11));
    gm_set_u32(sp + 72, R(10));
    gm_set_u32(sp + 76, R(9));
    gm_set_u32(sp + 80, R(8));
    gm_set_u32(sp + 84, R(7));
    gm_set_u32(sp + 88, R(6));
    gm_set_u32(sp + 92, R(0));
    BL(0x80856F6Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 208;
    NV_R(26, gm_u32(sp + 84));
    R(12) = gm_u32(sp + 88);
    R(4) = R(31) + 28912;
    R(11) = gm_u32(sp + 92);
    R(5) = R(27) + 192;
    R(10) = gm_u32(sp + 72);
    R(9) = gm_u32(sp + 76);
    R(8) = gm_u32(sp + 80);
    R(7) = gm_u32(sp + 60);
    R(6) = gm_u32(sp + 64);
    R(0) = gm_u32(sp + 68);
    gm_set_u32(R(27) + 208, R(30));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80856FC8u, __register_global_object_8076D820);
    R(5) = R(28) + 892;
    R(4) = R(28) + 904;
    R(3) = R(28) + 916;
    R(11) = gm_u32(R(28) + 892);
    R(10) = gm_u32(R(5) + 4);
    NV_R(30, R(28) + 1056);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 904);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 916);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 24, R(11));
    gm_set_u32(sp + 28, R(10));
    gm_set_u32(sp + 32, R(9));
    gm_set_u32(sp + 36, R(8));
    gm_set_u32(sp + 40, R(7));
    gm_set_u32(sp + 44, R(6));
    gm_set_u32(sp + 48, R(5));
    gm_set_u32(sp + 52, R(4));
    gm_set_u32(sp + 56, R(0));
    BL(0x80857024u, hle_fn_2_E9A00);
    NV_R(26, R(3));
    R(4) = R(30);
    R(3) = R(27) + 268;
    BL(0x80857034u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 268;
    NV_R(31, gm_u32(sp + 48));
    NV_R(30, gm_u32(sp + 52));
    R(12) = gm_u32(sp + 56);
    R(6) = LB_DATA_B6A0;
    R(11) = gm_u32(sp + 36);
    R(10) = gm_u32(sp + 40);
    R(4) = D_80857150;
    R(9) = gm_u32(sp + 44);
    R(5) = R(27) + 256;
    R(8) = gm_u32(sp + 24);
    R(7) = gm_u32(sp + 28);
    R(0) = gm_u32(sp + 32);
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 16, R(30));
    gm_set_u32(R(3) + 20, R(12));
    gm_set_u32(R(3) + 24, R(11));
    gm_set_u32(R(3) + 28, R(10));
    gm_set_u32(R(3) + 32, R(9));
    gm_set_u32(R(3) + 36, R(8));
    gm_set_u32(R(3) + 40, R(7));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(27) + 268, R(6));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x808570A0u, __register_global_object_8076D820);
    LFS(3, R(29) + 120);
    R(3) = R(28) + 20;
    LFS(2, R(29) + 124);
    R(11) = sp + 240;
    LFS(1, R(29) + 52);
    LFS(0, R(29) + 12);
    STFS(R(28) + 20, 3);
    STFS(R(3) + 4, 2);
    STFS(R(3) + 8, 1);
    STFS(R(3) + 12, 0);
    STFS(sp + 16, 3);
    STFS(sp + 20, 2);
    STFS(sp + 8, 1);
    STFS(sp + 12, 0);
}

/* 0x808571B0: not read further (by use): no calls */
static void lb_571b0(GM_CTX) {
    R(3) = D_80358104;
}

/* 0x808574A0: the profile's build (LINE_KINOKO_BLOCK): new daLineKinokoBlock_c, its constructor inlined (the vtable 0x8096B748) */
static void lkb_build(GM_CTX) {
    I2_FN(0x808574A0u);
    R(3) = 1496;
    BL(0x808574B8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808574C8u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 976;
        R(4) = LKB_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x808574DCu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1004, R(0));
        R(3) = R(31) + 1008;
        BL(0x808574ECu, hle_fn_8016A2F0);
        R(3) = R(31) + 1020;
        BL(0x808574F4u, hle___ct__9dBg_ctr_cFv);
        R(3) = R(31) + 1248;
        BL(0x808574FCu, fn_800C0D70);
    }
    R(3) = R(31);
}

/* 0x80857520: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void lkb_createModel_7520(GM_CTX) {
    I2_FN(0x80857520u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, LKB_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 976;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x8085755Cu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 36;
    R(3) = R(3) + 4;
    BL(0x80857574u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1004, R(3));
    R(3) = R(30) + 1004;
    R(4) = R(31) + 48;
    BL(0x80857584u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1008;
    R(4) = sp + 8;
    R(5) = R(30) + 976;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808575A4u, hle_fn_8016A3A0);
    R(3) = R(30) + 1008;
    BL(0x808575ACu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 976;
    BL(0x808575B4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808575D0: not read further (by use): calls fn_8012DBE0 */
static void lkb_575d0(GM_CTX) {
    I2_FN(0x808575D0u);
    gptr sp = gm_frame_sp;
    NV_R(29, gm_u32(R(4) + 4));
    NV_R(28, 0);
    if (CMPS(R(29), 0) != 0) {
        R(0) = gm_u8(R(29) + 908);
        if (CMPU(R(0), 0x1u) == 0) {
            R(12) = gm_u32(R(29) + 96);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x8085761Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = gm_u8(R(3) + 0);
            R(4) = (int8_t)R(4);
            if (CMPU(R(4), 0x4u) < 0) {
                NV_R(30, 0x80430000u);
                R(0) = R(4) & 0xFFu;
                NV_R(31, 1);
                R(3) = gm_u8(DAPYMNG_C_MACTPLAYERINFO);
                { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
                R(0) = R(3) & R(0);
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(29);
                    { uint32_t s_ = R(4) & 63; R(28) = s_ > 31 ? 0 : R(31) << s_; }
                    BL(0x80857654u, hle_fn_8012DBE0);
                    if (CMPS(R(3), 0) != 0) {
                        R(12) = gm_u32(R(3) + 96);
                        R(12) = gm_u32(R(12) + 108);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8085766Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(4) = gm_u8(R(3) + 0);
                        R(4) = (int8_t)R(4);
                        if (CMPU(R(4), 0x4u) < 0) {
                            R(0) = R(4) & 0xFFu;
                            R(3) = gm_u8(R(30) - 25432);
                            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
                            R(0) = R(3) & R(0);
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                { uint32_t s_ = R(4) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
                                NV_R(28, R(28) | R(0));
                            }
                        }
                    }
                }
            }
        }
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(28);
}

/* 0x808576C0: not read further (by use): calls lkb_575d0, fn_80075230; fields + 1032, + 1036, + 1040 */
static void lkb_576c0(GM_CTX) {
    I2_FN(0x808576C0u);
    NV_R(31, 0);
    NV_R(29, R(3));
    NV_R(30, gm_u32(R(3) + 1032));
    for (;;) {
        if (CMPS(R(30), 0) == 0) break;
        GM_LOOP();
        R(3) = R(29);
        R(4) = R(30);
        BL(0x808576F4u, hle_fn_2_E9E20);
        NV_R(31, R(31) | R(3));
        NV_R(30, gm_u32(R(30) + 108));
    }
    NV_R(30, gm_u32(R(29) + 1036));
    for (;;) {
        if (CMPS(R(30), 0) == 0) break;
        GM_LOOP();
        R(3) = R(29);
        R(4) = R(30);
        BL(0x80857718u, hle_fn_2_E9E20);
        NV_R(31, R(31) | R(3));
        NV_R(30, gm_u32(R(30) + 112));
    }
    NV_R(30, gm_u32(R(29) + 1040));
    for (;;) {
        if (CMPS(R(30), 0) == 0) break;
        GM_LOOP();
        R(3) = R(29);
        R(4) = R(30);
        BL(0x8085773Cu, hle_fn_2_E9E20);
        NV_R(31, R(31) | R(3));
        R(3) = R(30);
        R(4) = R(29) + 1020;
        BL(0x8085774Cu, fn_80075230);
        NV_R(30, R(3));
    }
    R(3) = R(31);
}

/* 0x80857780: not read further (by use): no calls */
static void lkb_57780(GM_CTX) {
    R(4) = R(3) & 0x1u;
    R(0) = rotl32(R(3), 31) & 0x1u;
    R(4) = R(4) + R(0);
    R(0) = rotl32(R(3), 30) & 0x1u;
    R(4) = R(4) + R(0);
    R(0) = rotl32(R(3), 29) & 0x1u;
    R(3) = R(4) + R(0);
}

/* 0x808577A0: daLineKinokoBlock_c::create (vtable 0x8096B748 + 0x8) */
static void lkb_create(GM_CTX) {
    I2_FN(0x808577A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, LKB_RO_94C0);
    LFS(31, R(31) + 20);
    LFS(2, R(31) + 24);
    NV_R(29, R(3));
    LFS(0, R(31) + 36);
    FS(3, F(2) * F(31));
    LFS(1, R(31) + 28);
    STFS(R(3) + 208, 3);
    FS(2, F(1) * F(31));
    LFS(1, R(31) + 32);
    STFS(R(3) + 216, 1);
    STFS(R(3) + 212, 2);
    STFS(R(3) + AC_SCALE_X, 0);
    STFS(R(3) + AC_SCALE_Y, 0);
    STFS(R(3) + AC_SCALE_Z, 0);
    BL(0x80857804u, hle_fn_2_E9D70);
    FU(6) = FU(31);
    LFS(0, R(31) + 40);
    LFS(1, R(31) + 32);
    FU(3) = FU(31);
    LFS(5, R(31) + 44);
    FU(4) = FU(31) ^ 0x8000000000000000ull;
    FS(6, F(6) * F(0));
    LFS(0, R(31) + 48);
    FU(2) = FU(1);
    STFS(R(29) + 800, 5);
    R(4) = R(29);
    R(3) = R(29) + 1020;
    STFS(R(29) + 804, 0);
    R(5) = 0;
    R(6) = 0;
    R(7) = 0;
    STFS(R(29) + 792, 6);
    R(8) = 3;
    R(9) = 0;
    R(10) = 0;
    STFS(R(29) + 796, 6);
    BL(0x8085785Cu, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    R(0) = 1;
    gm_set_u32(R(29) + 1228, R(0));
    R(3) = R(29) + 1020;
    BL(0x8085786Cu, hle_entry__9dBg_ctr_cFv);
    NV_R(30, gm_u32(R(29) + FB_PARAM));
    R(0) = 0x43300000u;
    gm_set_u32(sp + 16, R(0));
    R(5) = R(31) + 8;
    R(3) = rotl32(R(30), 24) & 0xFu;
    R(0) = rotl32(R(30), 18) & 0x4u;
    R(3) = R(3) + 1;
    { uint32_t ea_ = (R(31) + 56); FU(1) = ld64(base, ea_); }
    R(3) = R(3) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(3));
    LFS(4, R(31) + 52);
    R(3) = R(29) + 1248;
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    R(4) = sp + 8;
    LFS(3, R(29) + AC_POS_Y);
    R(6) = 0;
    FS(5, F(0) - F(1));
    LFS(2, R(29) + 212);
    LFS(1, R(29) + AC_POS_X);
    LFS(0, R(29) + 208);
    FS(3, F(3) + F(2));
    FS(2, F(4) * F(5));
    FS(0, F(1) + F(0));
    LFS(1, R(31) + 32);
    STFS(R(29) + 1484, 2);
    R(5) = gm_u32(R(5) + R(0));
    STFS(sp + 8, 0);
    STFS(sp + 12, 3);
    BL(0x808578E0u, fn_800C10F0);
    R(0) = R(30) & 0x1u;
    R(3) = R(31) + 16;
    R(0) = gm_u8(R(3) + R(0));
    R(5) = rotl32(R(30), 20) & 0xFu;
    R(3) = R(29) + 916;
    R(0) = (int8_t)R(0);
    R(5) = R(5) + 1;
    R(5) = ((int32_t)R(5) * (int32_t)R(0));
    R(4) = LKB_SID_FALL;
    st16(base, (R(29) + 1488), R(5));
    R(12) = gm_u32(R(29) + 916);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8085791Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = 1;
}

/* 0x80857950: daLineKinokoBlock_c::execute (vtable 0x8096B748 + 0x20) */
static void lkb_execute(GM_CTX) {
    I2_FN(0x80857950u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x8085796Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
    } else {
        R(4) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
        R(3) = R(31) + 916;
        R(0) = (int16_t)ld16(base, (R(31) + 1488));
        R(0) = R(4) + R(0);
        st16(base, (R(31) + AC_ANGLE_Z), R(0));
        R(12) = gm_u32(R(31) + 916);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x808579A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31) + 1020;
        BL(0x808579A8u, hle_calc__9dBg_ctr_cFv);
        R(3) = 1;
    }
}

/* 0x808579C0: daLineKinokoBlock_c::draw (vtable 0x8096B748 + 0x2C) */
static void lkb_draw(GM_CTX) {
    I2_FN(0x808579C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = sp + 12;
    R(4) = R(31);
    BL(0x808579E0u, hle_Actor_GetVec3WithValuesAdded);
    LFS(1, sp + 12);
    R(3) = R(31) + 124;
    LFS(2, sp + 16);
    LFS(3, sp + 20);
    BL(0x808579F4u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80857A08u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x80857A14u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x80857A20u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(12) = gm_u32(R(31) + 1008);
    R(3) = R(31) + 1008;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80857A34u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80857A50: daLineKinokoBlock_c::doDelete (vtable 0x8096B748 + 0x14) */
static void lkb_doDelete(GM_CTX) {
    I2_FN(0x80857A50u);
    R(3) = R(3) + 1020;
    BL(0x80857A64u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x80857A80: daLineKinokoBlock_c::initializeState_Fall (its StateID's, sinit) */
static void lkb_initializeState_Fall(GM_CTX) {
    R(3) = R(3) + 1248;
    fn_800C1580(ctx, base); return;
}

/* 0x80857A90: daLineKinokoBlock_c::finalizeState_Fall (its StateID's, sinit) */
static void lkb_finalizeState_Fall(GM_CTX) {
    return;
}

/* 0x80857AA0: daLineKinokoBlock_c::executeState_Fall (its StateID's, sinit) */
static void lkb_executeState_Fall(GM_CTX) {
    I2_FN(0x80857AA0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1248;
    BL(0x80857ABCu, fn_800C1230);
    R(3) = sp + 8;
    R(4) = R(31) + 1248;
    BL(0x80857AC8u, fn_800C12B0);
    LFS(2, sp + 8);
    R(3) = R(31) + 1356;
    LFS(1, R(31) + 208);
    LFS(0, R(31) + 212);
    FS(1, F(2) - F(1));
    STFS(R(31) + AC_POS_X, 1);
    LFS(1, sp + 12);
    FS(0, F(1) - F(0));
    STFS(R(31) + AC_POS_Y, 0);
    R(12) = gm_u32(R(31) + 1356);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80857AFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80358E50;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80857B14u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LKB_SID_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80857B38u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80857B50: daLineKinokoBlock_c::initializeState_Wait (its StateID's, sinit) */
static void lkb_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x80857B60: daLineKinokoBlock_c::finalizeState_Wait (its StateID's, sinit) */
static void lkb_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x80857B70: daLineKinokoBlock_c::executeState_Wait (its StateID's, sinit) */
static void lkb_executeState_Wait(GM_CTX) {
    I2_FN(0x80857B70u);
    NV_R(31, R(3));
    BL(0x80857B88u, hle_fn_2_E9F10);
    BL(0x80857B8Cu, hle_fn_2_E9FD0);
    R(4) = 0x80430000u;
    R(0) = gm_u32(DAPYMNG_C_MNUM);
    if (CMPS(R(0), 0) != 0) {
        if (CMPU(R(3), R(0)) >= 0) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = LKB_SID_MOVE;
            ctx->ctr = R(12);
            { ctx->lr = 0x80857BC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80857BE0: daLineKinokoBlock_c::initializeState_Move (its StateID's, sinit) */
static void lkb_initializeState_Move(GM_CTX) {
    I2_FN(0x80857BE0u);
    R(5) = 0;
    R(6) = 1;
    R(7) = 0;
    R(8) = 0;
    R(9) = 0;
    NV_R(31, R(3));
    R(3) = 0x80430000u;
    R(4) = gm_u8(R(31) + 853);
    R(3) = gm_u32(R(3) - 24456);
    R(0) = R(4) - 1;
    R(4) = R(0) & 0xFFu;
    BL(0x80857C20u, set__10dFlagMgr_cFUcibbbUi_800E41C0);
    LFS(1, R(31) + 1484);
    R(3) = R(31) + 1248;
    BL(0x80857C2Cu, fn_800C1510);
}

/* 0x80857C40: daLineKinokoBlock_c::finalizeState_Move (its StateID's, sinit) */
static void lkb_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x80857C50: daLineKinokoBlock_c::executeState_Move (its StateID's, sinit) */
static void lkb_executeState_Move(GM_CTX) {
    I2_FN(0x80857C50u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1248;
    BL(0x80857C6Cu, fn_800C1230);
    R(3) = sp + 8;
    R(4) = R(31) + 1248;
    BL(0x80857C78u, fn_800C12B0);
    LFS(2, sp + 8);
    LFS(1, R(31) + 208);
    LFS(0, R(31) + 212);
    FS(1, F(2) - F(1));
    STFS(R(31) + AC_POS_X, 1);
    LFS(1, sp + 12);
    FS(0, F(1) - F(0));
    STFS(R(31) + AC_POS_Y, 0);
}

/* 0x80857CB0: daLineKinokoBlock_c::dtor (vtable 0x8096B748 + 0x48) */
static void lkb_dtor(GM_CTX) {
    I2_FN(0x80857CB0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(28);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x4E0u; ctx->xer_ca = R(31) < a_; }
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
                            BL(0x80857D0Cu, hle___dt__15dStateMgrBase_cFv);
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
                            BL(0x80857D28u, hle___dt__15dStateMgrBase_cFv);
                        }
                    }
                }
            }
        }
        R(3) = R(31);
        R(4) = D_8076F3D0;
        R(5) = 8;
        R(6) = 7;
        BL(0x80857D40u, __destroy_arr_802DCA98);
    }
    R(3) = R(28) + 1020;
    R(4) = -1;
    BL(0x80857D4Cu, hle___dt__9dBg_ctr_cFv);
    R(3) = R(28) + 1008;
    R(4) = -1;
    BL(0x80857D58u, hle_fn_8016A340);
    R(3) = R(28) + 976;
    R(4) = -1;
    BL(0x80857D64u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(28);
    R(4) = 0;
    BL(0x80857D70u, __dt__13dActorState_cFv_800671B0);
    if (CMPS(R(29), 0) > 0) {
        R(3) = R(28);
        BL(0x80857D80u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(28);
}

/* 0x80857DB0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void lkb_sinit(GM_CTX) {
    I2_FN(0x80857DB0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(29, LKB_PROFILE);
    R(3) = R(29) + 288;
    NV_R(27, gm_u32(R(29) + 288));
    R(6) = R(29) + 300;
    R(5) = R(29) + 312;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, LKB_BSS_C460);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 396;
    R(10) = gm_u32(R(29) + 300);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 312);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80857E34u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, LKB_DATA_B900);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x80860000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) - 32720;
    R(10) = gm_u32(sp + 92);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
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
    BL(0x80857E9Cu, __register_global_object_8076D820);
    R(3) = R(29) + 324;
    R(6) = R(29) + 336;
    R(5) = R(29) + 348;
    NV_R(27, gm_u32(R(29) + 324));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 432;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 336);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 348);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80857EFCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 32720;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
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
    BL(0x80857F58u, __register_global_object_8076D820);
    R(3) = R(29) + 360;
    R(6) = R(29) + 372;
    R(5) = R(29) + 384;
    NV_R(27, gm_u32(R(29) + 360));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 468;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 372);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 384);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80857FB8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 32720;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 128;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 144, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80858014u, __register_global_object_8076D820);
    R(11) = sp + 144;
}

/* 0x808581B0: the profile's build (LINE_SPIN_LIFT): new daLineSpinLift_c, its constructor inlined (the vtable 0x8096B95C) */
static void lsl_build(GM_CTX) {
    I2_FN(0x808581B0u);
    R(3) = 1792;
    BL(0x808581D0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808581E0u, __ct__13dActorState_cFv_80066FC0);
        NV_R(31, 0);
        gm_set_u8(R(30) + 976, (uint8_t)R(31));
        NV_R(29, R(30) + 980);
        R(3) = LSL_VTABLE;
        gm_set_u32(R(30) + 96, R(3));
        R(3) = R(29);
        BL(0x80858200u, __ct__16dHeapAllocator_cFv_80069020);
        gm_set_u32(R(29) + 28, R(31));
        R(3) = R(29) + 32;
        R(4) = D_80169CD0;
        R(5) = D_80169D20;
        R(6) = 64;
        R(7) = 3;
        BL(0x80858224u, __construct_array_802DC9A0);
        R(3) = R(30) + 1288;
        BL(0x8085822Cu, hle_fn_8016A740);
        gm_set_u32(R(30) + 1316, R(31));
        R(3) = R(30) + 1320;
        BL(0x80858238u, hle_fn_8016A2F0);
        R(3) = R(30) + 1332;
        R(6) = 96;
        R(4) = STANDONTOPCOLLIDER___CT;
        R(5) = D_807D6860;
        R(7) = 2;
        BL(0x80858258u, __construct_array_802DC9A0);
        R(3) = R(30) + 1540;
        BL(0x80858260u, fn_800C0D70);
    }
    R(3) = R(30);
}

/* 0x80858280: not read further (by use): calls showFukidashi__8dGameComFii; fields + 2 */
static void lsl_58280(GM_CTX) {
    I2_FN(0x80858280u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 2);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(4);
        R(4) = 16;
        BL(0x808582ACu, showFukidashi__8dGameComFii_800B3600);
        R(0) = 1;
        gm_set_u8(R(31) + 2, (uint8_t)R(0));
    }
}

/* 0x808582D0: not read further (by use): calls hideFukidashiTemporarily__8dGameComFiii; fields + 2 */
static void lsl_582d0(GM_CTX) {
    I2_FN(0x808582D0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 2);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(4);
        R(4) = 16;
        BL(0x808582FCu, hideFukidashiTemporarily__8dGameComFiii_800B3750);
        R(0) = 0;
        gm_set_u8(R(31) + 2, (uint8_t)R(0));
    }
}

/* 0x80858320: not read further (by use): no calls */
static void lsl_58320(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 0, (uint8_t)R(0));
    gm_set_u8(R(3) + 1, (uint8_t)R(0));
    gm_set_u8(R(3) + 2, (uint8_t)R(0));
    gm_set_u8(R(3) + 3, (uint8_t)R(0));
}

/* 0x80858340: not read further (by use): calls hideFukidashiForLevel__8dGameComFiii, lsl_58280, lsl_582d0; fields + 1, + 3 */
static void lsl_58340(GM_CTX) {
    I2_FN(0x80858340u);
    NV_R(31, R(6));
    NV_R(30, R(5));
    NV_R(29, R(3));
    R(7) = gm_u8(R(3) + 3);
    if (CMPU(R(7), 0x2u) >= 0) {
        return;
    }
    if (CMPS(R(6), 0) != 0) {
        R(0) = gm_u8(R(3) + 1);
        if (CMPS(R(0), 0) == 0) {
            R(0) = R(7) + 1;
            gm_set_u8(R(3) + 3, (uint8_t)R(0));
            if (CMPU(R(0), 0x2u) >= 0) {
                R(3) = R(4);
                R(4) = 16;
                R(5) = 0;
                BL(0x808583A4u, hideFukidashiForLevel__8dGameComFiii_800B3720);
                R(0) = 0;
                gm_set_u8(R(29) + 2, (uint8_t)R(0));
                return;
            }
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    int skip_14 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 0);
        if (CMPS(R(0), 0) != 0) {
            skip_14 = 1;
        }
        if (!skip_14) {
            R(3) = R(29);
            BL(0x808583D0u, hle_fn_2_EAAD0);
            skip_14 = 1;
        }
    }
    if (!skip_14) {
        R(0) = gm_u8(R(3) + 0);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(29);
            R(5) = 60;
            BL(0x808583ECu, hle_fn_2_EAB20);
        }
    }
    R(3) = (uint32_t)-(int32_t)R(30);
    R(0) = (uint32_t)-(int32_t)R(31);
    R(3) = R(3) | R(30);
    R(0) = R(0) | R(31);
    R(3) = rotl32(R(3), 1) & 0x1u;
    gm_set_u8(R(29) + 0, (uint8_t)R(3));
    R(0) = rotl32(R(0), 1) & 0x1u;
    gm_set_u8(R(29) + 1, (uint8_t)R(0));
}

/* 0x80858430: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls fn_8016A7F0, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BF0__Q23m3d5mdl_cFv, fn_8016A8E0 (by use) */
static void lsl_createModel_8430(GM_CTX) {
    I2_FN(0x80858430u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    R(8) = 0;
    NV_R(30, R(3));
    R(3) = R(3) + 1288;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80858468u, hle_fn_8016A7F0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80970000u);
    R(5) = LSL_DATA_B944;
    R(4) = R(31) - 18092;
    R(3) = R(3) + 4;
    BL(0x80858488u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1316, R(3));
    R(3) = R(30) + 1316;
    R(4) = R(31) - 18092;
    BL(0x80858498u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1320;
    R(4) = sp + 8;
    R(5) = R(30) + 1288;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808584B8u, hle_fn_8016A3A0);
    R(3) = R(30) + 1320;
    BL(0x808584C0u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1288;
    BL(0x808584C8u, hle_fn_8016A8E0);
}

/* 0x808584E0: not read further (by use): calls testFlag__10daPlBase_cFi, fn_80128E60, abs_802DE514; fields + 172, + 1444 */
static void lsl_584e0(GM_CTX) {
    I2_FN(0x808584E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(22, gm_u32(R(3) + 1444));
    NV_R(28, R(3));
    NV_R(29, R(4));
    NV_R(30, R(5));
    NV_R(31, R(6));
    NV_R(25, 0);
    NV_R(23, 0);
    NV_R(26, 1);
    for (;;) {
        if (CMPS(R(22), 0) == 0) break;
        GM_LOOP();
        NV_R(27, gm_u32(R(22) + 4));
        R(0) = gm_u8(R(27) + 908);
        if (CMPU(R(0), 0x1u) == 0) {
            R(12) = gm_u32(R(27) + 96);
            R(3) = R(27);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x8085853Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            NV_R(24, gm_u8(R(3) + 0));
            NV_R(24, (int8_t)R(24));
            if (CMPU(R(24), 0x4u) < 0) {
                R(3) = R(27);
                R(4) = 50;
                BL(0x80858558u, hle_testFlag__10daPlBase_cFi);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = R(27);
                    R(4) = 69;
                    BL(0x8085856Cu, hle_testFlag__10daPlBase_cFi);
                    if (CMPS(R(3), 0) == 0) {
                        R(0) = gm_u32(R(30) + 0);
                        { uint32_t s_ = R(24) & 63; R(24) = s_ > 31 ? 0 : R(26) << s_; }
                        R(3) = R(27);
                        R(0) = R(0) | R(24);
                        gm_set_u32(R(30) + 0, R(0));
                        LFS(1, R(28) + AC_POS_X);
                        BL(0x80858590u, hle_fn_80128E60);
                        R(3) = R(27);
                        R(4) = 43;
                        BL(0x8085859Cu, hle_testFlag__10daPlBase_cFi);
                        if (CMPS(R(3), 0) != 0) {
                            NV_R(25, (int16_t)ld16(base, (R(27) + 9504)));
                            R(3) = (int16_t)R(23);
                            BL(0x808585B0u, abs_802DE514);
                            NV_R(27, R(3));
                            R(3) = R(25);
                            BL(0x808585BCu, abs_802DE514);
                            if (CMPS(R(3), R(27)) >= 0) {
                                NV_R(23, R(25));
                            }
                            R(0) = gm_u32(R(31) + 0);
                            NV_R(25, 2);
                            R(0) = R(0) | R(24);
                            gm_set_u32(R(31) + 0, R(0));
                        }
                        if (CMPS(R(25), 0) == 0) {
                            NV_R(25, 1);
                        }
                    }
                }
            }
        }
        NV_R(22, gm_u32(R(22) + 12));
    }
    st16(base, (R(29) + 0), R(23));
    R(11) = sp + 48;
    R(3) = R(25);
}

/* 0x80858610: not read further (by use): calls HurtMarioBecauseOfBeingSquashed */
static void lsl_58610(GM_CTX) {
    I2_FN(0x80858610u);
    NV_R(31, R(3) + 1332);
    NV_R(30, R(3) + 1524);
    NV_R(28, R(3));
    for (;;) {
        NV_R(29, gm_u32(R(31) + 16));
        for (;;) {
            if (CMPS(R(29), 0) == 0) break;
            GM_LOOP();
            R(3) = gm_u32(R(29) + 4);
            R(0) = gm_u8(R(3) + 908);
            if (CMPU(R(0), 0x1u) == 0) {
                R(4) = R(28);
                R(5) = 9;
                BL(0x8085865Cu, hle_HurtMarioBecauseOfBeingSquashed);
            }
            NV_R(29, gm_u32(R(29) + 12));
        }
        NV_R(31, R(31) + 96);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x808586A0: not read further (by use): calls lsl_58320 */
static void lsl_586a0(GM_CTX) {
    I2_FN(0x808586A0u);
    NV_R(31, R(3) + 1524);
    NV_R(30, R(3) + 1540);
    for (;;) {
        R(3) = R(31);
        BL(0x808586C4u, hle_fn_2_EAB70);
        NV_R(31, R(31) + 4);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x808586F0: not read further (by use): calls lsl_58340 */
static void lsl_586f0(GM_CTX) {
    I2_FN(0x808586F0u);
    NV_R(31, R(3) + 1524);
    NV_R(30, 0);
    NV_R(29, R(5));
    NV_R(28, R(4));
    for (;;) {
        R(3) = R(31);
        R(4) = R(30);
        R(5) = R(28) & 0x1u;
        R(6) = R(29) & 0x1u;
        BL(0x80858730u, hle_fn_2_EAB90);
        NV_R(30, R(30) + 1);
        NV_R(28, rotl32(R(28), 31) & 0x7FFFFFFFu);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 4);
        NV_R(29, rotl32(R(29), 31) & 0x7FFFFFFFu);
        NV_R(31, R(31) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
}

/* 0x80858770: not read further (by use): calls lsl_582d0 */
static void lsl_58770(GM_CTX) {
    I2_FN(0x80858770u);
    NV_R(31, R(3) + 1524);
    NV_R(30, 0);
    for (;;) {
        R(3) = R(31);
        R(4) = R(30);
        R(5) = 60;
        BL(0x8085879Cu, hle_fn_2_EAB20);
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 4);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x808587D0: daLineSpinLift_c::create (vtable 0x8096B95C + 0x8) */
static void lsl_create(GM_CTX) {
    I2_FN(0x808587D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(29, R(3));
    NV_R(30, LSL_BSS_C520);
    NV_R(31, LSL_RO_9500);
    BL(0x808587FCu, hle_fn_2_EAC80);
    R(3) = R(29) + AC_SCALE_X;
    R(4) = R(29) + AC_POS_Z;
    BL(0x80858808u, fn_800437D0);
    LFS(3, R(31) + 40);
    LFS(2, R(31) + 44);
    LFS(1, R(31) + 48);
    LFS(0, R(31) + 52);
    STFS(R(29) + 800, 3);
    STFS(R(29) + 804, 2);
    STFS(R(29) + 792, 1);
    STFS(R(29) + 796, 0);
    R(0) = gm_u8(R(30) + 192);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30) + 196;
        LFS(0, R(31) + 56);
        R(0) = 1;
        STFS(R(30) + 196, 0);
        STFS(R(3) + 4, 3);
        STFS(R(3) + 8, 3);
        gm_set_u8(R(30) + 192, (uint8_t)R(0));
    }
    R(3) = R(30) + 196;
    R(0) = 0;
    LFS(2, R(30) + 196);
    R(5) = 7;
    LFS(1, R(3) + 4);
    R(4) = 3;
    LFS(0, R(3) + 8);
    R(3) = R(29) + 980;
    gm_set_u32(R(29) + 1280, R(5));
    STFS(R(29) + 1228, 2);
    STFS(R(29) + 1232, 1);
    STFS(R(29) + 1236, 0);
    gm_set_u32(R(29) + 1284, R(4));
    st16(base, (R(29) + 1264), R(0));
    st16(base, (R(29) + 1266), R(0));
    st16(base, (R(29) + 1268), R(0));
    BL(0x80858894u, fn_800C06C0);
    LFS(1, R(31) + 60);
    R(3) = R(29) + 980;
    R(4) = R(29) + AC_POS_X;
    BL(0x808588A4u, fn_800C0750);
    LFS(0, R(31) + 64);
    NV_R(28, 0x80430000u);
    LFS(4, R(31) + 68);
    NV_R(26, R(29) + 1332);
    LFS(1, R(31) + 40);
    NV_R(27, 0x80430000u);
    STFS(R(29) + AC_SCALE_X, 0);
    FU(5) = FU(4) ^ 0x8000000000000000ull;
    FU(2) = FU(1);
    LFS(3, F_8_B7A8);
    R(0) = gm_u8(D_80429D28);
    R(3) = R(26);
    gm_set_u8(R(29) + 1406, (uint8_t)R(0));
    R(4) = R(29);
    R(5) = 0;
    R(6) = 1;
    R(7) = 0;
    BL(0x808588ECu, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    R(0) = 4;
    gm_set_u32(R(26) + 60, R(0));
    R(3) = R(26);
    BL(0x808588FCu, addToList__13BasicColliderFv_800DAE80);
    LFS(1, R(31) + 40);
    R(4) = R(29);
    LFS(4, R(31) + 72);
    R(3) = R(26) + 96;
    LFS(0, R(28) - 18520);
    FU(2) = FU(1);
    R(0) = gm_u8(R(27) - 25304);
    R(5) = 0;
    FS(3, F(4) + F(0));
    gm_set_u8(R(26) + 170, (uint8_t)R(0));
    LFS(5, R(31) + 76);
    R(6) = 1;
    R(7) = 0;
    BL(0x80858934u, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    R(3) = R(26) + 96;
    BL(0x8085893Cu, addToList__13BasicColliderFv_800DAE80);
    R(3) = R(29);
    BL(0x80858944u, hle_fn_2_EAEF0);
    LFS(2, R(29) + AC_POS_Y);
    R(3) = R(29) + 1540;
    LFS(0, R(29) + AC_POS_X);
    R(4) = sp + 8;
    STFS(sp + 8, 0);
    R(5) = 1;
    LFS(1, R(31) + 40);
    R(6) = 0;
    STFS(sp + 12, 2);
    BL(0x8085896Cu, fn_800C10F0);
    R(4) = gm_u32(R(29) + FB_PARAM);
    R(0) = 0x43300000u;
    gm_set_u32(sp + 16, R(0));
    R(3) = R(29) + 916;
    R(0) = R(4) & 0xFu;
    { uint32_t ea_ = (R(31) + 88); FU(3) = ld64(base, ea_); }
    gm_set_u32(sp + 20, R(0));
    R(4) = R(30) + 16;
    LFS(1, R(31) + 80);
    { uint32_t ea_ = sp + 16; FU(2) = ld64(base, ea_); }
    LFS(0, R(31) + 84);
    FS(2, F(2) - F(3));
    FS(1, F(1) * F(2));
    STFS(R(29) + 1780, 1);
    FS(0, F(0) * F(1));
    STFS(R(29) + 1784, 0);
    R(12) = gm_u32(R(29) + 916);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808589BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 48;
    R(3) = 1;
}

/* 0x808589E0: daLineSpinLift_c::execute (vtable 0x8096B95C + 0x20) */
static void lsl_execute(GM_CTX) {
    I2_FN(0x808589E0u);
    R(4) = 0;
    NV_R(30, R(3));
    BL(0x80858A00u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
    } else {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80858A24u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(30);
        BL(0x80858A2Cu, hle_fn_2_EAE60);
        NV_R(31, R(30) + 1332);
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        { ctx->lr = 0x80858A44u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31) + 96;
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        { ctx->lr = 0x80858A58u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = 0x80940000u;
        R(3) = R(30) + 980;
        LFS(1, F_112);
        R(4) = R(30) + AC_POS_X;
        BL(0x80858A6Cu, fn_800C0750);
        R(3) = 1;
    }
}

/* 0x80858A90: daLineSpinLift_c::draw (vtable 0x8096B95C + 0x2C) */
static void lsl_draw(GM_CTX) {
    I2_FN(0x80858A90u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 980;
    BL(0x80858AACu, fn_800C07B0);
    R(3) = 0x80940000u;
    LFS(0, R(31) + AC_POS_Y);
    LFS(2, F_8_952C);
    R(3) = R(31) + 124;
    LFS(3, R(31) + AC_POS_Z);
    FS(2, F(2) + F(0));
    LFS(1, R(31) + AC_POS_X);
    BL(0x80858ACCu, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Y));
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80858AE0u, hle_applyRotationY__4mMtxFPs);
    R(3) = R(31) + 1320;
    R(4) = R(31) + 124;
    BL(0x80858AECu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(5) = 0x809A0000u;
    R(0) = gm_u8(LSL_BSS_C5F0);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80940000u;
        R(4) = 0x809A0000u;
        LFS(0, F_1_9560);
        R(3) = R(4) - 14860;
        R(0) = 1;
        STFS(LSL_BSS_C5F4, 0);
        STFS(R(3) + 4, 0);
        STFS(R(3) + 8, 0);
        gm_set_u8(R(5) - 14864, (uint8_t)R(0));
    }
    R(3) = R(31) + 1320;
    R(4) = LSL_BSS_C5F4;
    BL(0x80858B30u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(12) = gm_u32(R(31) + 1320);
    R(3) = R(31) + 1320;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80858B44u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80858B60: daLineSpinLift_c::doDelete (vtable 0x8096B95C + 0x14) */
static void lsl_doDelete(GM_CTX) {
    I2_FN(0x80858B60u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80858B78u, hle_fn_2_EAFC0);
    NV_R(31, R(31) + 1332);
    R(3) = R(31);
    BL(0x80858B84u, fn_800DAED0);
    R(3) = R(31) + 96;
    BL(0x80858B8Cu, fn_800DAED0);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80858BB0: daLineSpinLift_c::initializeState_Fall (its StateID's, sinit) */
static void lsl_initializeState_Fall(GM_CTX) {
    R(3) = R(3) + 1540;
    fn_800C1580(ctx, base); return;
}

/* 0x80858BC0: daLineSpinLift_c::finalizeState_Fall (its StateID's, sinit) */
static void lsl_finalizeState_Fall(GM_CTX) {
    return;
}

/* 0x80858BD0: daLineSpinLift_c::executeState_Fall (its StateID's, sinit) */
static void lsl_executeState_Fall(GM_CTX) {
    I2_FN(0x80858BD0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1540;
    BL(0x80858BECu, fn_800C1230);
    R(3) = sp + 8;
    R(4) = R(31) + 1540;
    BL(0x80858BF8u, fn_800C12B0);
    LFS(0, sp + 8);
    R(3) = R(31) + 1648;
    STFS(R(31) + AC_POS_X, 0);
    LFS(0, sp + 12);
    STFS(R(31) + AC_POS_Y, 0);
    R(12) = gm_u32(R(31) + 1648);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80858C1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80358E50;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80858C34u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LSL_SID_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x80858C58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80858C70: daLineSpinLift_c::initializeState_Wait (its StateID's, sinit) */
static void lsl_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x80858C80: daLineSpinLift_c::finalizeState_Wait (its StateID's, sinit) */
static void lsl_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x80858C90: daLineSpinLift_c::executeState_Wait (its StateID's, sinit) */
static void lsl_executeState_Wait(GM_CTX) {
    I2_FN(0x80858C90u);
    gptr sp = gm_frame_sp;
    R(0) = 0;
    R(4) = sp + 8;
    R(5) = sp + 16;
    R(6) = sp + 12;
    NV_R(30, R(3));
    gm_set_u32(sp + 16, R(0));
    gm_set_u32(sp + 12, R(0));
    BL(0x80858CC4u, hle_fn_2_EAD30);
    R(4) = gm_u32(sp + 16);
    NV_R(31, R(3));
    R(5) = gm_u32(sp + 12);
    R(3) = R(30);
    BL(0x80858CD8u, hle_fn_2_EAF40);
    if (CMPS(R(31), 2) == 0) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LSL_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x80858CFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80858D20: daLineSpinLift_c::initializeState_Move (its StateID's, sinit) */
static void lsl_initializeState_Move(GM_CTX) {
    LFS(0, R(3) + 1784);
    STFS(R(3) + 1776, 0);
}

/* 0x80858D30: daLineSpinLift_c::finalizeState_Move (its StateID's, sinit) */
static void lsl_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x80858D40: daLineSpinLift_c::executeState_Move (its StateID's, sinit) */
static void lsl_executeState_Move(GM_CTX) {
    I2_FN(0x80858D40u);
    gptr sp = gm_frame_sp;
    R(0) = 0;
    R(4) = sp + 8;
    R(5) = sp + 16;
    R(6) = sp + 12;
    NV_R(31, R(3));
    NV_R(29, gm_u8(R(3) + 1646));
    gm_set_u32(sp + 16, R(0));
    gm_set_u32(sp + 12, R(0));
    BL(0x80858D84u, hle_fn_2_EAD30);
    R(4) = gm_u32(sp + 16);
    NV_R(30, R(3));
    R(5) = gm_u32(sp + 12);
    R(3) = R(31);
    BL(0x80858D98u, hle_fn_2_EAF40);
    if (CMPS(R(30), 2) == 0) {
        LFS(31, R(31) + 1780);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        STFS(R(31) + 1776, 31);
        if (CR_BIT(ctx, 2)) {
            R(6) = (int16_t)ld16(base, sp + 8);
            R(5) = 0x80430000u;
            R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
            R(3) = sp + 32;
            NV_R(30, gm_u32(R(31) + 0));
            R(4) = R(31) + AC_POS_X;
            R(0) = R(0) - R(6);
            st16(base, (R(31) + AC_ANGLE_Y), R(0));
            NV_R(29, gm_u32(DAUDIO_G_PSNDOBJMAP));
            BL(0x80858DD8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(29);
            R(5) = R(30);
            R(6) = sp + 32;
            R(4) = 702;
            R(7) = 0;
            BL(0x80858DF0u, fn_80199390);
        }
        FU(1) = FU(31);
        R(0) = 0;
        gm_set_u8(R(31) + 1646, (uint8_t)R(0));
        R(3) = R(31) + 1540;
        BL(0x80858E04u, fn_800C1510);
        R(3) = R(31) + 1540;
        BL(0x80858E0Cu, fn_800C1230);
        R(3) = sp + 48;
        R(4) = R(31) + 1540;
        BL(0x80858E18u, fn_800C12B0);
        LFS(0, sp + 48);
        STFS(R(31) + AC_POS_X, 0);
        LFS(0, sp + 52);
        STFS(R(31) + AC_POS_Y, 0);
        return;
    }
    R(3) = 0x80940000u;
    LFS(31, R(31) + 1776);
    LFS(0, F_M0_0625_9564);
    LFS(1, R(31) + 1784);
    FS(31, F(31) + F(0));
    if (wm_fle(GM_PASS, 31, 1)) {
        FU(31) = FU(1);
    }
    if (CMPS(R(29), 0) == 0) {
        R(4) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
        R(5) = 0x80430000u;
        NV_R(29, gm_u32(R(31) + 0));
        R(3) = sp + 24;
        R(0) = R(4) - 819;
        st16(base, (R(31) + AC_ANGLE_Y), R(0));
        R(4) = R(31) + AC_POS_X;
        NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
        BL(0x80858E7Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(30);
        R(5) = R(29);
        R(6) = sp + 24;
        R(4) = 703;
        R(7) = 0;
        BL(0x80858E94u, fn_80199390);
    } else {
        R(3) = 0x80940000u;
        LFS(0, F_0_9528);
        if (wm_fge(GM_PASS, 31, 0)) {
            FU(31) = FU(0);
        }
    }
    FU(1) = FU(31);
    R(0) = 0;
    STFS(R(31) + 1776, 31);
    R(3) = R(31) + 1540;
    gm_set_u8(R(31) + 1646, (uint8_t)R(0));
    BL(0x80858EC8u, fn_800C1510);
    R(3) = R(31) + 1540;
    BL(0x80858ED0u, fn_800C1230);
    R(3) = sp + 40;
    R(4) = R(31) + 1540;
    BL(0x80858EDCu, fn_800C12B0);
    LFS(0, sp + 40);
    STFS(R(31) + AC_POS_X, 0);
    LFS(0, sp + 44);
    STFS(R(31) + AC_POS_Y, 0);
}

/* 0x80858F10: daLineSpinLift_c::dtor (vtable 0x8096B95C + 0x48) */
static void lsl_dtor(GM_CTX) {
    I2_FN(0x80858F10u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(28);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x604u; ctx->xer_ca = R(31) < a_; }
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
                            BL(0x80858F6Cu, hle___dt__15dStateMgrBase_cFv);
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
                            BL(0x80858F88u, hle___dt__15dStateMgrBase_cFv);
                        }
                    }
                }
            }
        }
        R(3) = R(31);
        R(4) = D_8076F3D0;
        R(5) = 8;
        R(6) = 7;
        BL(0x80858FA0u, __destroy_arr_802DCA98);
    }
    R(3) = R(28) + 1332;
    R(4) = D_807D6860;
    R(5) = 96;
    R(6) = 2;
    BL(0x80858FB8u, __destroy_arr_802DCA98);
    R(3) = R(28) + 1320;
    R(4) = -1;
    BL(0x80858FC4u, hle_fn_8016A340);
    R(3) = R(28) + 1288;
    R(4) = -1;
    BL(0x80858FD0u, hle_fn_8016A780);
    { uint32_t a_ = R(28); R(30) = a_ + 0x3D4u; ctx->xer_ca = R(30) < a_; }
    CR0(ctx, R(30));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30) + 32;
        R(4) = D_80169D20;
        R(5) = 64;
        R(6) = 3;
        BL(0x80858FF0u, __destroy_arr_802DCA98);
        R(3) = R(30);
        R(4) = -1;
        BL(0x80858FFCu, __dt__16dHeapAllocator_cFv_80069060);
    }
    if (CMPS(R(28), 0) != 0) {
        R(3) = R(28);
        R(4) = 0;
        BL(0x80859010u, __dt__13dActorState_cFv_800671B0);
    }
    if (CMPS(R(29), 0) > 0) {
        R(3) = R(28);
        BL(0x80859020u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(28);
}

/* 0x80859050: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void lsl_sinit(GM_CTX) {
    I2_FN(0x80859050u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    NV_R(28, LSL_PROFILE);
    R(3) = R(28) + 264;
    NV_R(27, gm_u32(R(28) + 264));
    R(6) = R(28) + 276;
    R(5) = R(28) + 288;
    R(12) = gm_u32(R(3) + 4);
    NV_R(29, LSL_BSS_C520);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(28) + 372;
    R(10) = gm_u32(R(28) + 276);
    R(3) = R(29) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 288);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x808590D4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 16;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, LSL_DATA_BB0C);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x80860000u);
    R(11) = gm_u32(sp + 112);
    R(4) = R(31) - 27952;
    R(10) = gm_u32(sp + 92);
    R(5) = R(29) + 0;
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(29) + 16, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8085913Cu, __register_global_object_8076D820);
    R(3) = R(28) + 300;
    R(6) = R(28) + 312;
    R(5) = R(28) + 324;
    NV_R(27, gm_u32(R(28) + 300));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 404;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 80;
    R(10) = gm_u32(R(28) + 312);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 324);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x8085919Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 80;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 27952;
    R(11) = gm_u32(sp + 76);
    R(5) = R(29) + 64;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(29) + 80, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808591F8u, __register_global_object_8076D820);
    R(3) = R(28) + 336;
    R(6) = R(28) + 348;
    R(5) = R(28) + 360;
    NV_R(27, gm_u32(R(28) + 336));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 436;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 144;
    R(10) = gm_u32(R(28) + 348);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 360);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80859258u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 144;
    NV_R(28, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 27952;
    R(10) = gm_u32(sp + 20);
    R(5) = R(29) + 128;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 144, R(30));
    gm_set_u32(R(3) + 12, R(28));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808592B4u, __register_global_object_8076D820);
    R(11) = sp + 144;
}

/* 0x80859450: the profile's build (LINE_TRAIN): new daLineTrain_c, its constructor inlined (the vtable 0x8096BBD0) */
static void lt_build(GM_CTX) {
    I2_FN(0x80859450u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 5016;
    BL(0x8085946Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8085947Cu, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(28) + 980;
        R(4) = LT_VTABLE;
        gm_set_u32(R(28) + 96, R(4));
        BL(0x80859490u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        NV_R(29, LT_DATA_BCEC);
        gm_set_u32(R(28) + 1008, R(29));
        R(3) = R(28) + 1016;
        gm_set_u32(R(28) + 1012, R(30));
        BL(0x808594ACu, hle___ct__Q23m3d5mdl_cFv);
        NV_R(27, R(28) + 1080);
        R(3) = R(27);
        BL(0x808594B8u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = R(28) + 1136;
        NV_R(31, LT_DATA_1528);
        gm_set_u32(R(27) + 0, R(31));
        BL(0x808594CCu, fn_800C0D70);
        NV_R(27, R(28) + 1392);
        R(3) = LT_MEMBER_VT_BCD8;
        gm_set_u32(R(28) + 1008, R(3));
        R(3) = D_803295D8;
        gm_set_u32(R(28) + 1392, R(3));
        R(3) = R(27) + 12;
        gm_set_u32(R(28) + 1396, R(30));
        gm_set_u32(R(28) + 1400, R(30));
        BL(0x808594F8u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329518;
        gm_set_u32(R(27) + 0, R(3));
        R(4) = FN_LT_595A0;
        gm_set_u32(R(27) + 40, R(30));
        R(3) = R(28) + 1444;
        R(5) = FN_LT_59620;
        R(6) = 384;
        R(7) = 6;
        BL(0x80859528u, __construct_array_802DC9A0);
        gm_set_u32(R(28) + 3748, R(29));
        R(3) = R(28) + 3756;
        gm_set_u32(R(28) + 3752, R(30));
        BL(0x80859538u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(28) + 3820);
        R(3) = R(29);
        BL(0x80859544u, hle___ct__Q23m3d6fanm_cFv);
        gm_set_u32(R(29) + 0, R(31));
        R(3) = R(28) + 3876;
        BL(0x80859550u, fn_800C0D70);
        R(3) = LT_MEMBER_VT_BCB0;
        gm_set_u32(R(28) + 3748, R(3));
        R(3) = R(28) + 4164;
        R(4) = RIDEABLEACTORCOLLIDER___CT;
        R(5) = D_80801F80;
        R(6) = 92;
        R(7) = 9;
        BL(0x8085957Cu, __construct_array_802DC9A0);
    }
    R(11) = sp + 32;
    R(3) = R(28);
}

/* 0x808595A0: not read further (by use): calls __ct__Q23m3d5mdl_cFv, __ct__Q23m3d6fanm_cFv, fn_800C0D70 */
static void lt_595a0(GM_CTX) {
    I2_FN(0x808595A0u);
    R(0) = 0;
    R(4) = LT_DATA_BCEC;
    NV_R(30, R(3));
    gm_set_u32(R(3) + 0, R(4));
    gm_set_u32(R(3) + FB_PARAM, R(0));
    R(3) = R(3) + FB_PROF_NAME;
    BL(0x808595D4u, hle___ct__Q23m3d5mdl_cFv);
    NV_R(31, R(30) + 72);
    R(3) = R(31);
    BL(0x808595E0u, hle___ct__Q23m3d6fanm_cFv);
    R(3) = R(30) + 128;
    R(4) = LT_DATA_1528;
    gm_set_u32(R(31) + 0, R(4));
    BL(0x808595F4u, fn_800C0D70);
    R(3) = R(30);
    R(4) = LT_MEMBER_VT_BCC4;
    gm_set_u32(R(30) + 0, R(4));
}

/* 0x80859620: not read further (by use): calls __dt__15dStateMgrBase_cFv, __destroy_arr, __dt__Q23m3d6fanm_cFv, __dt__Q23m3d5mdl_cFv, __dl__FPv */
static void lt_59620(GM_CTX) {
    I2_FN(0x80859620u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(28);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(30) = a_ + 0x80u; ctx->xer_ca = R(30) < a_; }
        CR0(ctx, R(30));
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(30); R(31) = a_ + 0x6Cu; ctx->xer_ca = R(31) < a_; }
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
                                BL(0x80859680u, hle___dt__15dStateMgrBase_cFv);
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
                                BL(0x8085969Cu, hle___dt__15dStateMgrBase_cFv);
                            }
                        }
                    }
                }
            }
            R(3) = R(30);
            R(4) = D_8076F3D0;
            R(5) = 8;
            R(6) = 7;
            BL(0x808596B4u, __destroy_arr_802DCA98);
        }
        { uint32_t a_ = R(28); R(3) = a_ + 0x48u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x808596C4u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(28) + FB_PROF_NAME;
        R(4) = -1;
        BL(0x808596D0u, hle___dt__Q23m3d5mdl_cFv);
    }
    if (CMPS(R(29), 0) > 0) {
        R(3) = R(28);
        BL(0x808596E0u, __dl__FPv_802B9280);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(28);
}

/* 0x80859710: not read further (by use): calls _Z19RetrieveFileFromArcPvPcS0_ */
static void lt_59710(GM_CTX) {
    I2_FN(0x80859710u);
    R(4) = 0x80430000u;
    R(5) = LT_DATA_BBA4;
    NV_R(31, R(3));
    R(6) = gm_u32(D_8042A038);
    R(4) = LT_DATA_BBBC;
    R(3) = R(6) + 4;
    BL(0x80859744u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(31) + FB_PARAM, R(3));
}

/* 0x80859760: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf (by use) */
static void lt_setAnim_9760(GM_CTX) {
    I2_FN(0x80859760u);
    gptr sp = gm_frame_sp;
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(6) = LT_RO_9580;
    FU(31) = FU(2);
    R(4) = gm_u32(R(6) + R(0));
    FU(30) = FU(1);
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(3) + FB_PARAM;
    BL(0x808597A4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(6) = R(31);
    R(3) = R(30) + 72;
    R(4) = R(30) + FB_PROF_NAME;
    R(5) = sp + 8;
    BL(0x808597BCu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FU(1) = FU(30);
    R(3) = R(30) + FB_PROF_NAME;
    R(4) = R(30) + 72;
    BL(0x808597CCu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    FU(1) = FU(31);
    R(3) = R(30) + 72;
    BL(0x808597D8u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x80859800: a member's virtual (its vtable 0x8096BCB0 + 0xC) (by use) */
static void lt_mvtBCB0_C(GM_CTX) {
    R(0) = gm_u8(R(3) + 378);
    if (CMPS(R(0), 0) == 0) return;
    { uint32_t ea_ = R(3) + 8; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8085981C: (empty; no StateID or vtable here refers to it) (by use) */
static void lt_noop_5981c(GM_CTX) {
    return;
}

/* 0x80859820: a member's virtual (its vtable 0x8096BCB0 + 0x10) (by use) */
static void lt_mvtBCB0_10(GM_CTX) {
    I2_FN(0x80859820u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 382);
    if (CMPS(R(0), 0) != 0) {
        R(4) = 0x80940000u;
        R(5) = 0x80940000u;
        LFS(1, F_0_95BC);
        R(4) = 1;
        LFS(2, F_1_95B8);
        R(5) = 1;
        BL(0x80859860u, hle_fn_2_EBFB0);
        R(0) = 1;
        gm_set_u8(R(30) + 378, (uint8_t)R(0));
        R(5) = 0x80430000u;
        R(3) = sp + 8;
        gm_set_u8(R(30) + 379, (uint8_t)R(0));
        R(4) = R(30) + 364;
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
        BL(0x80859880u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 565;
        R(6) = 0;
        BL(0x80859894u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    }
    R(0) = gm_u8(R(30) + 379);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(30) + 72;
        BL(0x808598A8u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
        R(0) = gm_u8(R(30) + 380);
        if (CMPS(R(0), 0) != 0) {
            R(3) = 0x80940000u;
            R(4) = 0x80940000u;
            LFS(1, F_0_95BC);
            R(3) = R(30);
            LFS(2, F_1_95B8);
            R(4) = 0;
            R(5) = 0;
            BL(0x808598DCu, hle_fn_2_EBFB0);
        }
        R(0) = 0;
        gm_set_u8(R(30) + 379, (uint8_t)R(0));
        return;
    }
    R(0) = gm_u8(R(30) + 381);
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0x80940000u;
        R(4) = 0x80940000u;
        LFS(1, F_0_95BC);
        R(3) = R(30);
        LFS(2, F_1_95B8);
        R(4) = 0;
        R(5) = 0;
        BL(0x80859914u, hle_fn_2_EBFB0);
        R(0) = 1;
        gm_set_u8(R(30) + 378, (uint8_t)R(0));
    }
}

/* 0x80859940: not read further (by use): calls lt_59710, fn_800C10F0, fn_800C1580; fields + 0, + 364, + 368, + 376 */
static void lt_59940(GM_CTX) {
    I2_FN(0x80859940u);
    gptr sp = gm_frame_sp;
    LFS(2, R(4) + 0);
    LFS(0, R(4) + 8);
    FU(31) = FU(1);
    LFS(1, R(4) + 4);
    NV_R(31, R(6));
    NV_R(30, R(3));
    STFS(R(3) + 364, 2);
    STFS(R(3) + 368, 1);
    STFS(R(3) + 372, 0);
    st16(base, (R(3) + 376), R(7));
    BL(0x80859988u, hle_fn_2_EBF60);
    R(12) = gm_u32(R(30) + 0);
    R(3) = R(30);
    R(4) = R(31);
    R(12) = gm_u32(R(12) + 8);
    ctx->ctr = R(12);
    { ctx->lr = 0x808599A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(2, R(30) + 368);
    FU(1) = FU(31);
    LFS(0, R(30) + 364);
    R(3) = R(30) + 128;
    STFS(sp + 8, 0);
    R(4) = sp + 8;
    R(5) = 1;
    STFS(sp + 12, 2);
    R(6) = 0;
    BL(0x808599C8u, fn_800C10F0);
    R(3) = R(30) + 128;
    BL(0x808599D0u, fn_800C1580);
    R(0) = 0;
    gm_set_u8(R(30) + 378, (uint8_t)R(0));
    gm_set_u8(R(30) + 379, (uint8_t)R(0));
    gm_set_u8(R(30) + 380, (uint8_t)R(0));
    gm_set_u8(R(30) + 381, (uint8_t)R(0));
    gm_set_u8(R(30) + 382, (uint8_t)R(0));
}

/* 0x80859A10: not read further (by use): calls fn_800C12B0, fn_800C1510, fn_800C1230 */
static void lt_59a10(GM_CTX) {
    I2_FN(0x80859A10u);
    gptr sp = gm_frame_sp;
    FU(31) = FU(1);
    NV_R(31, R(3));
    R(3) = sp + 8;
    R(4) = R(31) + 128;
    BL(0x80859A3Cu, fn_800C12B0);
    R(3) = 0x80940000u;
    LFS(0, sp + 8);
    LFS(2, F_M16384);
    cr_fcmp(ctx, 0, F(0), F(2));
    if (!CR_BIT(ctx, 0)) {
        R(3) = 0x80940000u;
        LFS(1, F_16384);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (!CR_BIT(ctx, 1)) {
            LFS(0, sp + 12);
            cr_fcmp(ctx, 0, F(0), F(2));
            if (!CR_BIT(ctx, 0)) {
                cr_fcmp(ctx, 0, F(0), F(1));
                if (!CR_BIT(ctx, 1)) {
                    FU(1) = FU(31);
                    R(3) = R(31) + 128;
                    BL(0x80859A80u, fn_800C1510);
                    R(3) = R(31) + 128;
                    BL(0x80859A88u, fn_800C1230);
                }
            }
        }
    }
}

/* 0x80859AB0: not read further (by use): calls fn_800C12B0, fn_8015F140 */
static void lt_59ab0(GM_CTX) {
    I2_FN(0x80859AB0u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(3) = sp + 8;
    R(4) = R(29) + 128;
    BL(0x80859AD8u, fn_800C12B0);
    NV_R(30, 0x80940000u);
    NV_R(31, 0x80940000u);
    LFS(2, F_0_125);
    R(3) = R(29) + 364;
    LFS(1, sp + 8);
    FU(4) = FU(2);
    LFS(3, F_12);
    BL(0x80859AF8u, hle_fn_8015F140);
    LFS(2, R(30) - 27192);
    R(3) = R(29) + 368;
    LFS(1, sp + 12);
    FU(4) = FU(2);
    LFS(3, R(31) - 27188);
    BL(0x80859B10u, hle_fn_8015F140);
}

/* 0x80859B30: not read further (by use): calls fn_800C1530, SmoothRotation__FPsss; fields + 0, + 236, + 381 */
static void lt_59b30(GM_CTX) {
    I2_FN(0x80859B30u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80859B54u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(31) + 381);
    if (CMPS(R(0), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(31) + 380, (uint8_t)R(0));
    }
    R(12) = gm_u32(R(31) + 0);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80859B7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + AC_SPEED_Y);
    R(3) = R(31) + AC_SPEED_Y;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80859B90u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80358E50;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80859BA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(4) = 0;
    } else {
        R(3) = R(31) + 128;
        BL(0x80859BC0u, fn_800C1530);
        R(4) = (int16_t)R(3);
    }
    R(3) = R(31) + 376;
    R(5) = 512;
    BL(0x80859BD0u, hle_SmoothRotation__FPsss);
    R(0) = 0;
    gm_set_u8(R(31) + 381, (uint8_t)R(0));
    gm_set_u8(R(31) + 382, (uint8_t)R(0));
}

/* 0x80859BF0: probably the model's matrix (setDrawMatrix / calcWorld); calls PSMTXTrans_801C0BD0, applyRotationZ__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFfff; fields + 8, + 364, + 368, + 372, + 376 (by use) */
static void lt_calcModel_9bf0(GM_CTX) {
    I2_FN(0x80859BF0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = sp + 16;
    LFS(1, R(31) + 364);
    LFS(2, R(31) + 368);
    LFS(3, R(31) + 372);
    BL(0x80859C18u, PSMTXTrans_801C0BD0);
    R(0) = (int16_t)ld16(base, (R(31) + 376));
    R(3) = sp + 16;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80859C2Cu, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + FB_PROF_NAME;
    R(4) = sp + 16;
    BL(0x80859C38u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(4) = 0x80940000u;
    R(3) = R(31) + FB_PROF_NAME;
    LFS(1, F_1_95D0);
    FU(2) = FU(1);
    FU(3) = FU(1);
    BL(0x80859C50u, hle_setScale__Q23m3d5mdl_cFfff);
    R(12) = gm_u32(R(31) + FB_PROF_NAME);
    R(3) = R(31) + FB_PROF_NAME;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80859C64u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80859C80: not read further (by use): calls SinFIdx__Q24nw4r4mathFf, CosFIdx__Q24nw4r4mathFf; fields + 364, + 368, + 376 */
static void lt_59c80(GM_CTX) {
    I2_FN(0x80859C80u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80430000u;
    R(6) = sp + 10;
    LFS(30, F_8_B7A8);
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(30, (int16_t)ld16(base, (R(3) + 376)));
    st16(base, sp + 10, R(30));
    { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    NV_R(31, 0x80940000u);
    LFS(0, F_0_00390625_95D4);
    FS(1, F(0) * F(1));
    BL(0x80859CDCu, hle_SinFIdx__Q24nw4r4mathFf);
    st16(base, sp + 8, R(30));
    R(3) = sp + 8;
    FU(31) = FU(1);
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) - 27180);
    FS(1, F(0) * F(1));
    BL(0x80859CF8u, hle_CosFIdx__Q24nw4r4mathFf);
    FU(2) = FU(31) ^ 0x8000000000000000ull;
    F(0) = frsp(F(1));
    F(2) = frsp(F(2));
    FS(1, F(0) * F(30));
    FS(2, F(2) * F(30));
    STFS(R(29) + 4, 1);
    STFS(R(29) + 0, 2);
    LFS(0, R(28) + 364);
    FS(0, F(2) + F(0));
    STFS(R(29) + 0, 0);
    LFS(0, R(28) + 368);
    FS(0, F(1) + F(0));
    STFS(R(29) + 4, 0);
}

/* 0x80859D60: not read further (by use): calls lt_59c80, CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf; fields + 376 */
static void lt_59d60(GM_CTX) {
    I2_FN(0x80859D60u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    NV_R(28, R(4));
    BL(0x80859D88u, hle_fn_2_EC4D0);
    NV_R(29, (int16_t)ld16(base, (R(29) + 376)));
    R(3) = sp + 10;
    st16(base, sp + 10, R(29));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    NV_R(30, 0x80940000u);
    LFS(0, F_0_00390625_95D4);
    FS(1, F(0) * F(1));
    BL(0x80859DA8u, hle_CosFIdx__Q24nw4r4mathFf);
    NV_R(31, 0x80940000u);
    LFS(0, R(28) + 0);
    LFS(2, F_20);
    R(3) = sp + 8;
    FS(1, F(2) * F(1));
    FS(0, F(0) + F(1));
    STFS(R(28) + 0, 0);
    st16(base, sp + 8, R(29));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(30) - 27180);
    FS(1, F(0) * F(1));
    BL(0x80859DD8u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(2, R(31) - 27176);
    LFS(0, R(28) + 4);
    FS(1, F(2) * F(1));
    FS(0, F(0) + F(1));
    STFS(R(28) + 4, 0);
}

/* 0x80859E10: not read further (by use): calls lt_59c80, CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf; fields + 376 */
static void lt_59e10(GM_CTX) {
    I2_FN(0x80859E10u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    NV_R(28, R(4));
    BL(0x80859E38u, hle_fn_2_EC4D0);
    NV_R(29, (int16_t)ld16(base, (R(29) + 376)));
    R(3) = sp + 10;
    st16(base, sp + 10, R(29));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    NV_R(30, 0x80940000u);
    LFS(0, F_0_00390625_95D4);
    FS(1, F(0) * F(1));
    BL(0x80859E58u, hle_CosFIdx__Q24nw4r4mathFf);
    NV_R(31, 0x80940000u);
    LFS(0, R(28) + 0);
    LFS(2, F_M20);
    R(3) = sp + 8;
    FS(1, F(2) * F(1));
    FS(0, F(0) + F(1));
    STFS(R(28) + 0, 0);
    st16(base, sp + 8, R(29));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(30) - 27180);
    FS(1, F(0) * F(1));
    BL(0x80859E88u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(2, R(31) - 27172);
    LFS(0, R(28) + 4);
    FS(1, F(2) * F(1));
    FS(0, F(0) + F(1));
    STFS(R(28) + 4, 0);
}

/* 0x80859EC0: probably an animation bound (bind / bindAnim); calls GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii; fields + 8 (by use) */
static void lt_setAnim_9ec0(GM_CTX) {
    I2_FN(0x80859EC0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    NV_R(31, R(4));
    R(4) = gm_u32(LT_RO_9570);
    NV_R(30, R(3));
    R(3) = R(3) + FB_PARAM;
    BL(0x80859EECu, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(7) = R(31);
    R(3) = R(30) + 384;
    R(4) = R(30) + FB_PROF_NAME;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80859F08u, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
    R(12) = gm_u32(R(30) + FB_PROF_NAME);
    R(3) = R(30) + FB_PROF_NAME;
    R(4) = R(30) + 384;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80859F20u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80859F40: probably a sound at a position (startSound / holdSound); calls lt_setAnim_9760, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul (by use) */
static void lt_playSound_9f40(GM_CTX) {
    I2_FN(0x80859F40u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(4) = 0x80940000u;
    LFS(1, F_0_95BC);
    R(5) = 1;
    LFS(2, F_1_95B8);
    R(4) = 3;
    NV_R(30, R(3));
    BL(0x80859F74u, hle_fn_2_EBFB0);
    R(0) = 3;
    gm_set_u8(R(30) + 433, (uint8_t)R(0));
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(30) + 364;
    BL(0x80859F90u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 563;
    R(6) = 0;
    BL(0x80859FA4u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x80859FC0: not read further (by use): calls checkWater__5dBc_cFffUcPf, createWaterSplashEff__14dEffActorMng_cFR7mVec3_cUlSc7mVec3_c, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, setWaterInWave__5dBg_cFffUc; fields + 364, + 368, + 432, + 435 */
static void lt_59fc0(GM_CTX) {
    I2_FN(0x80859FC0u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(31, LT_RO_9570);
    LFS(0, R(31) + 112);
    NV_R(29, R(3));
    STFS(sp + 8, 0);
    LFS(1, R(3) + 364);
    LFS(2, R(3) + 368);
    R(3) = gm_u8(R(3) + 435);
    BL(0x8085A000u, checkWater__5dBc_cFffUcPf_80075270);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
    NV_R(30, 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(29) + 432);
        NV_R(30, 1);
        if (CMPS(R(0), 0) == 0) {
            LFS(2, R(29) + 368);
            R(3) = 0x80430000u;
            LFS(0, R(29) + 364);
            R(4) = sp + 36;
            LFS(1, R(31) + 116);
            R(7) = sp + 24;
            STFS(sp + 36, 0);
            R(6) = -1;
            LFS(0, R(31) + 96);
            STFS(sp + 40, 2);
            R(3) = gm_u32(R(3) - 24856);
            STFS(sp + 44, 1);
            R(0) = gm_u8(R(29) + 435);
            R(0) = rotl32(R(0), 16) & 0xFFFF0000u;
            STFS(sp + 24, 0);
            R(5) = R(0) | 0x4u;
            STFS(sp + 28, 0);
            STFS(sp + 32, 0);
            BL(0x8085A068u, createWaterSplashEff__14dEffActorMng_cFR7mVec3_cUlSc7mVec3_c_800929F0);
            R(4) = 0x80430000u;
            R(3) = sp + 16;
            NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
            R(4) = sp + 36;
            BL(0x8085A07Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(31);
            R(5) = sp + 16;
            R(4) = 644;
            R(6) = 0;
            BL(0x8085A090u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
            R(3) = 0x80430000u;
            LFS(1, sp + 36);
            R(3) = gm_u32(R(3) - 25136);
            R(4) = 14;
            LFS(2, sp + 40);
            BL(0x8085A0A8u, hle_setWaterInWave__5dBg_cFffUc);
        }
    }
    R(0) = (uint32_t)-(int32_t)R(30);
    R(0) = R(0) | R(30);
    R(0) = rotl32(R(0), 1) & 0x1u;
    gm_set_u8(R(29) + 432, (uint8_t)R(0));
}

/* 0x8085A0E0: a member (vtable 0x8096BCD8)'s destructor (this, flags; vtable 0x8096BCD8) (by use) */
static void lt_mvtBCD8_dtor(GM_CTX) {
    I2_FN(0x8085A0E0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    NV_R(30, gm_u32(LT_RO_9570));
    NV_R(29, R(4));
    R(4) = R(30);
    NV_R(28, R(3));
    R(3) = R(3) + 4;
    BL(0x8085A118u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(31, R(3));
    R(5) = R(29);
    R(3) = R(28) + 8;
    R(4) = sp + 24;
    R(6) = 296;
    R(7) = 1;
    R(8) = 0;
    BL(0x8085A13Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 8;
    BL(0x8085A144u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(4) = 0x80940000u;
    R(3) = R(28) + 4;
    R(4) = gm_u32(R(4) - 27264);
    BL(0x8085A154u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    R(6) = R(29);
    R(3) = R(28) + 72;
    R(4) = sp + 20;
    gm_set_u32(sp + 20, R(31));
    R(5) = sp + 16;
    R(7) = 0;
    BL(0x8085A174u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(4) = R(30);
    R(3) = R(28) + 4;
    BL(0x8085A180u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(6) = R(29);
    R(3) = R(28) + 384;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(31));
    R(5) = sp + 8;
    R(7) = 0;
    R(8) = 1;
    BL(0x8085A1A4u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    R(0) = 0;
    gm_set_u8(R(28) + 433, (uint8_t)R(0));
    gm_set_u8(R(28) + 434, (uint8_t)R(0));
    st16(base, (R(28) + 430), R(0));
    gm_set_u8(R(28) + 432, (uint8_t)R(0));
    gm_set_u8(R(28) + 435, (uint8_t)R(0));
}

/* 0x8085A1E0: a member's virtual (its vtable 0x8096BCD8 + 0xC) (by use) */
static void lt_mvtBCD8_C(GM_CTX) {
    I2_FN(0x8085A1E0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 378);
    if (CMPS(R(0), 0) != 0) {
        { uint32_t ea_ = R(3) + 8; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x8085A210u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = gm_u8(R(31) + 434);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(31) + 384);
        R(3) = R(31) + 384;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x8085A230u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8085A250: a member's virtual (its vtable 0x8096BCD8 + 0x10) (by use) */
static void lt_mvtBCD8_10(GM_CTX) {
    I2_FN(0x8085A250u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, LT_RO_9570);
    R(0) = gm_u8(R(3) + 382);
    if (CMPS(R(0), 0) != 0) {
        LFS(1, R(30) + 76);
        R(4) = 2;
        LFS(2, R(30) + 72);
        R(5) = 1;
        BL(0x8085A29Cu, hle_fn_2_EBFB0);
        R(0) = gm_u8(R(31) + 433);
        if (CMPU(R(0), 0x1u) == 0) {
            LFS(1, R(30) + 120);
            R(3) = R(31) + 72;
            BL(0x8085A2B4u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
        } else {
            R(0) = 1;
            gm_set_u8(R(31) + 378, (uint8_t)R(0));
            gm_set_u8(R(31) + 433, (uint8_t)R(0));
        }
        R(0) = gm_u8(R(31) + 434);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(31);
            R(4) = 1;
            BL(0x8085A2DCu, hle_fn_2_EC710);
            R(0) = 1;
            gm_set_u8(R(31) + 434, (uint8_t)R(0));
        } else {
            if (CMPU(R(0), 0x2u) == 0) {
                R(3) = R(31) + 384;
                R(4) = 0;
                BL(0x8085A2FCu, hle_getFrameForEntry__Q23m3d8anmClrFv);
                FU(31) = FU(1);
                R(3) = R(31);
                R(4) = 1;
                BL(0x8085A30Cu, hle_fn_2_EC710);
                FU(1) = FU(31);
                R(3) = R(31) + 384;
                R(4) = 0;
                BL(0x8085A31Cu, hle_setFrameForEntry__Q23m3d8anmClrFfi);
                R(0) = 1;
                gm_set_u8(R(31) + 434, (uint8_t)R(0));
            }
        }
        R(4) = 0x80430000u;
        R(3) = sp + 16;
        NV_R(29, gm_u32(DAUDIO_G_PSNDOBJEMY));
        R(4) = R(31) + 364;
        BL(0x8085A338u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(29);
        R(5) = sp + 16;
        R(4) = 564;
        R(6) = 0;
        BL(0x8085A34Cu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    }
    R(0) = gm_u8(R(31) + 433);
    if (CMPU(R(0), 0x1u) == 0) {
        R(3) = R(31) + 72;
        BL(0x8085A360u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31);
            BL(0x8085A51Cu, hle_fn_2_EC810);
            return;
        }
        R(0) = gm_u8(R(31) + 380);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(31);
            BL(0x8085A37Cu, hle_fn_2_EC790);
            R(3) = R(31);
            BL(0x8085A51Cu, hle_fn_2_EC810);
            return;
        }
        R(0) = gm_u8(R(31) + 434);
        R(3) = 0;
        gm_set_u8(R(31) + 433, (uint8_t)R(3));
        if (CMPU(R(0), 0x1u) != 0) {
            R(3) = R(31);
            BL(0x8085A51Cu, hle_fn_2_EC810);
            return;
        }
        R(3) = R(31);
        R(4) = 3;
        BL(0x8085A3A0u, hle_fn_2_EC710);
        R(0) = 2;
        gm_set_u8(R(31) + 434, (uint8_t)R(0));
        R(3) = R(31);
        BL(0x8085A51Cu, hle_fn_2_EC810);
        return;
    }
    if (CMPU(R(0), 0x2u) == 0) {
        R(12) = gm_u32(R(31) + 236);
        R(3) = R(31) + 236;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x8085A3C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_80358E50;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x8085A3E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31);
            BL(0x8085A3F0u, hle_fn_2_EC790);
            R(3) = R(31);
            BL(0x8085A51Cu, hle_fn_2_EC810);
            return;
        }
        R(3) = ld16(base, (R(31) + 430));
        R(0) = R(3) - 1;
        st16(base, (R(31) + 430), R(0));
        R(0) = R(0) & 0xFFFFu;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x8085A51Cu, hle_fn_2_EC810);
            return;
        }
        R(3) = R(31);
        BL(0x8085A410u, hle_fn_2_EC790);
        R(3) = R(31);
        BL(0x8085A51Cu, hle_fn_2_EC810);
        return;
    }
    if (CMPU(R(0), 0x3u) == 0) {
        R(3) = R(31) + 72;
        BL(0x8085A424u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31);
            BL(0x8085A51Cu, hle_fn_2_EC810);
            return;
        }
        LFS(1, R(30) + 76);
        R(3) = R(31);
        LFS(2, R(30) + 72);
        R(4) = 0;
        R(5) = 0;
        BL(0x8085A444u, hle_fn_2_EBFB0);
        R(0) = ld16(base, (R(31) + 428));
        R(3) = 2;
        gm_set_u8(R(31) + 433, (uint8_t)R(3));
        st16(base, (R(31) + 430), R(0));
        R(3) = R(31);
        BL(0x8085A51Cu, hle_fn_2_EC810);
        return;
    }
    R(0) = gm_u8(R(31) + 381);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31);
        BL(0x8085A51Cu, hle_fn_2_EC810);
        return;
    }
    LFS(1, R(30) + 76);
    R(3) = R(31);
    LFS(2, R(30) + 72);
    R(4) = 0;
    R(5) = 0;
    BL(0x8085A47Cu, hle_fn_2_EBFB0);
    R(4) = gm_u8(R(31) + 434);
    NV_R(30, 1);
    R(0) = ld16(base, (R(31) + 428));
    R(3) = 2;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    gm_set_u8(R(31) + 378, (uint8_t)R(30));
    gm_set_u8(R(31) + 433, (uint8_t)R(3));
    st16(base, (R(31) + 430), R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = 1;
        BL(0x8085A4ACu, hle_fn_2_EC710);
        gm_set_u8(R(31) + 434, (uint8_t)R(30));
    } else {
        if (CMPU(R(4), 0x2u) == 0) {
            R(3) = R(31) + 384;
            R(4) = 0;
            BL(0x8085A4C8u, hle_getFrameForEntry__Q23m3d8anmClrFv);
            FU(31) = FU(1);
            R(3) = R(31);
            R(4) = 1;
            BL(0x8085A4D8u, hle_fn_2_EC710);
            FU(1) = FU(31);
            R(3) = R(31) + 384;
            R(4) = 0;
            BL(0x8085A4E8u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
            gm_set_u8(R(31) + 434, (uint8_t)R(30));
        }
    }
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(29, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(31) + 364;
    BL(0x8085A500u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(29);
    R(5) = sp + 8;
    R(4) = 561;
    R(6) = 0;
    BL(0x8085A514u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(3) = R(31);
    BL(0x8085A51Cu, hle_fn_2_EC810);
}

/* 0x8085A540: a member (vtable 0x8096BCC4)'s destructor (this, flags; vtable 0x8096BCC4) (by use) */
static void lt_mvtBCC4_dtor(GM_CTX) {
    I2_FN(0x8085A540u);
    gptr sp = gm_frame_sp;
    R(5) = LT_RO_9570;
    NV_R(30, R(4));
    R(4) = gm_u32(R(5) + 4);
    NV_R(29, R(3));
    R(3) = R(3) + 4;
    BL(0x8085A574u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(5) = R(30);
    R(3) = R(29) + 8;
    R(4) = sp + 16;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x8085A598u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 8;
    BL(0x8085A5A0u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(4) = 0x80940000u;
    R(3) = R(29) + 4;
    R(4) = gm_u32(R(4) - 27264);
    BL(0x8085A5B0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(6) = R(30);
    R(3) = R(29) + 72;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(31));
    R(5) = sp + 8;
    R(7) = 0;
    BL(0x8085A5D0u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
}

/* 0x8085A5F0: a member (vtable 0x8096BCB0)'s destructor (this, flags; vtable 0x8096BCB0) (by use) */
static void lt_mvtBCB0_dtor(GM_CTX) {
    I2_FN(0x8085A5F0u);
    gptr sp = gm_frame_sp;
    R(5) = LT_RO_9570;
    NV_R(30, R(4));
    R(4) = gm_u32(R(5) + 8);
    NV_R(29, R(3));
    R(3) = R(3) + 4;
    BL(0x8085A624u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(5) = R(30);
    R(3) = R(29) + 8;
    R(4) = sp + 16;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x8085A648u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 8;
    BL(0x8085A650u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(4) = 0x80940000u;
    R(3) = R(29) + 4;
    R(4) = gm_u32(R(4) - 27264);
    BL(0x8085A660u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(6) = R(30);
    R(3) = R(29) + 72;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(31));
    R(5) = sp + 8;
    R(7) = 0;
    BL(0x8085A680u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
}

/* 0x8085A6A0: not read further (by use): calls search__7fBase_cF6ActorsP7fBase_c */
static void lt_5a6a0(GM_CTX) {
    I2_FN(0x8085A6A0u);
    NV_R(31, R(3));
    R(3) = 0;
    for (;;) {
        R(4) = R(3);
        R(3) = 589;
        BL(0x8085A6E4u, hle_search__7fBase_cF6ActorsP7fBase_c);
        if (CMPS(R(3), 0) == 0) break;
        GM_LOOP();
        R(0) = gm_u8(R(3) + 5004);
        if (CMPS(R(0), 0) != 0) {
            R(0) = gm_u8(R(3) + 5010);
            if (CMPU(R(31), R(0)) == 0) {
                return;
            }
        }
    }
    R(3) = 0;
}

/* 0x8085A710: not read further (by use): calls lt_5a6a0; fields + 916 */
static void lt_5a710(GM_CTX) {
    I2_FN(0x8085A710u);
    NV_R(30, R(3));
    R(3) = R(4);
    BL(0x8085A730u, hle_fn_2_ECEF0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 0);
        gm_set_u32(R(30) + 4992, R(0));
        R(3) = R(30) + 916;
        R(4) = LT_SID_WAITPARENT;
        R(12) = gm_u32(R(30) + 916);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8085A760u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
}

/* 0x8085A780: not read further (by use): no calls; fields + 4132, + 5000 */
static void lt_5a780(GM_CTX) {
    R(4) = gm_u32(R(3) + 4132);
    R(6) = R(3) + 4132;
    R(5) = gm_u32(R(3) + 5000);
    R(3) = 0x80940000u;
    LFS(0, F_0_5_960C);
    LFS(2, R(4) + 364);
    R(5) = R(5) - 4;
    for (;;) {
        R(3) = gm_u32(R(6) + 4);
        LFS(3, R(3) + 364);
        FS(2, F(3) + F(2));
        FS(2, F(0) * F(2));
        cr_fcmp(ctx, 0, F(1), F(2));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        R(0) = ctx->cr;
        R(0) = rotl32(R(0), 3) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(6) + 0);
            R(0) = 1;
            gm_set_u8(R(3) + 382, (uint8_t)R(0));
            return;
        }
        R(6) = R(6) + 4;
        FU(2) = FU(3);
        if (CMPU(R(6), R(5)) >= 0) break;
        GM_LOOP();
    }
    R(3) = gm_u32(R(6) + 0);
    R(0) = 1;
    gm_set_u8(R(3) + 382, (uint8_t)R(0));
}

/* 0x8085A7F0: not read further (by use): calls testFlag__10daPlBase_cFi, lt_5a780, fn_8012DBE0 */
static void lt_5a7f0(GM_CTX) {
    I2_FN(0x8085A7F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(26, gm_u32(R(4) + 16));
    NV_R(25, R(3));
    NV_R(27, 0);
    NV_R(31, 4);
    NV_R(29, 1);
    for (;;) {
        if (CMPS(R(26), 0) == 0) break;
        GM_LOOP();
        NV_R(28, gm_u32(R(26) + 4));
        R(0) = gm_u8(R(28) + 908);
        if (CMPU(R(0), 0x1u) == 0) {
            R(12) = gm_u32(R(28) + 96);
            R(3) = R(28);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x8085A840u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(3) + 0);
            R(0) = (int8_t)R(0);
            if (CMPU(R(0), 0x4u) < 0) {
                NV_R(30, R(25) + R(0));
                { uint32_t s_ = R(0) & 63; R(3) = s_ > 31 ? 0 : R(29) << s_; }
                R(0) = gm_u8(R(30) + 5006);
                NV_R(27, R(27) | R(3));
                if (CMPS(R(0), 0) == 0) {
                    R(3) = R(28);
                    R(4) = 28;
                    BL(0x8085A874u, hle_testFlag__10daPlBase_cFi);
                    if (CMPS(R(3), 0) != 0) {
                        LFS(1, R(28) + 172);
                        R(3) = R(25);
                        BL(0x8085A888u, hle_fn_2_ECFD0);
                        gm_set_u8(R(30) + 5006, (uint8_t)R(31));
                    }
                }
                R(3) = R(28);
                BL(0x8085A894u, hle_fn_8012DBE0);
                if (CMPS(R(3), 0) != 0) {
                    R(12) = gm_u32(R(3) + 96);
                    R(12) = gm_u32(R(12) + 108);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8085A8ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = gm_u8(R(3) + 0);
                    R(0) = (int8_t)R(0);
                    if (CMPU(R(0), 0x4u) < 0) {
                        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(29) << s_; }
                        NV_R(27, R(27) | R(0));
                    }
                }
            }
        }
        NV_R(26, gm_u32(R(26) + 12));
    }
    R(11) = sp + 48;
    R(3) = R(27);
}

/* 0x8085A8F0: not read further (by use): calls lt_5a7f0; fields + 5000 */
static void lt_5a8f0(GM_CTX) {
    I2_FN(0x8085A8F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(27, R(3));
    R(5) = R(3) + 5006;
    R(6) = R(3) + 5010;
    for (;;) {
        R(4) = gm_u8(R(5) + 0);
        if (CMPS(R(4), 0) != 0) {
            R(0) = R(4) - 1;
            gm_set_u8(R(5) + 0, (uint8_t)R(0));
        }
        R(5) = R(5) + 1;
        if (CMPU(R(5), R(6)) >= 0) break;
        GM_LOOP();
    }
    NV_R(28, R(3) + 4164);
    NV_R(29, gm_u32(R(3) + 5000));
    NV_R(30, R(3) + 4132);
    R(3) = R(27);
    R(4) = R(28);
    BL(0x8085A948u, hle_fn_2_ED040);
    NV_R(31, R(3));
    NV_R(28, R(28) + 92);
    for (;;) {
        NV_R(30, R(30) + 4);
        if (CMPU(R(30), R(29)) >= 0) break;
        GM_LOOP();
        R(3) = R(27);
        R(4) = R(28);
        BL(0x8085A960u, hle_fn_2_ED040);
        NV_R(31, R(31) | R(3));
        NV_R(28, R(28) + 92);
    }
    R(3) = R(27);
    R(4) = R(28);
    BL(0x8085A980u, hle_fn_2_ED040);
    NV_R(31, R(31) | R(3));
    gm_set_u8(R(27) + 5011, (uint8_t)R(31));
    R(11) = sp + 32;
}

/* 0x8085A9A0: not read further (by use): no calls; fields + 5011 */
static void lt_5a9a0(GM_CTX) {
    R(3) = gm_u8(R(3) + 5011);
    R(4) = R(3) & 0x1u;
    R(3) = rotl32(R(3), 31) & 0x7FFFFFFFu;
    R(0) = R(3) & 0x1u;
    R(3) = rotl32(R(3), 31) & 0x7FFFFFFFu;
    R(4) = R(4) + R(0);
    R(0) = R(3) & 0x1u;
    R(4) = R(4) + R(0);
    R(0) = rotl32(R(3), 31) & 0x1u;
    R(3) = R(4) + R(0);
}

/* 0x8085A9D0: not read further (by use): calls lt_59a10, fn_800C12B0; fields + 4132, + 4996, + 5000 */
static void lt_5a9d0(GM_CTX) {
    I2_FN(0x8085A9D0u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3) + 4132);
    NV_R(28, R(3));
    LFS(30, R(3) + 4996);
    R(3) = gm_u32(R(3) + 4132);
    FU(1) = FU(30);
    BL(0x8085AA14u, hle_fn_2_EC260);
    R(4) = gm_u32(R(29) + 0);
    R(3) = sp + 32;
    R(4) = R(4) + 128;
    BL(0x8085AA24u, fn_800C12B0);
    R(3) = 0x80940000u;
    NV_R(30, gm_u32(R(28) + 5000));
    LFS(31, F_1024);
    for (;;) {
        NV_R(29, R(29) + 4);
        if (CMPU(R(29), R(30)) >= 0) break;
        GM_LOOP();
        R(3) = gm_u32(R(29) + 0);
        NV_R(28, 0);
        NV_R(31, R(3) + 128);
        for (;;) {
            R(4) = R(31);
            R(3) = sp + 8;
            BL(0x8085AA4Cu, fn_800C12B0);
            LFS(3, sp + 8);
            LFS(2, sp + 12);
            LFS(1, sp + 36);
            LFS(0, sp + 32);
            FS(4, F(1) - F(2));
            STFS(sp + 24, 3);
            FS(3, F(0) - F(3));
            STFS(sp + 28, 2);
            FS(0, F(4) * F(4));
            FS(1, F(3) * F(3));
            STFS(sp + 16, 3);
            STFS(sp + 20, 4);
            FS(0, F(1) + F(0));
            if (!wm_fle(GM_PASS, 0, 31)) {
                FU(1) = FU(30);
                R(3) = gm_u32(R(29) + 0);
                BL(0x8085AA98u, hle_fn_2_EC260);
                NV_R(28, R(28) + 1);
                if (CMPU(R(28), 0x10u) < 0) { GM_LOOP(); continue; }
            }
            LFS(1, sp + 24);
            LFS(0, sp + 28);
            STFS(sp + 32, 1);
            STFS(sp + 36, 0);
            break;
        }
    }
}

/* 0x8085AAF0: not read further (by use): calls lt_59ab0; fields + 5000 */
static void lt_5aaf0(GM_CTX) {
    I2_FN(0x8085AAF0u);
    NV_R(31, R(3) + 4132);
    NV_R(30, gm_u32(R(3) + 5000));
    for (;;) {
        R(3) = gm_u32(R(31) + 0);
        BL(0x8085AB14u, hle_fn_2_EC300);
        NV_R(31, R(31) + 4);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x8085AB40: not read further (by use): no calls; fields + 5000 */
static void lt_5ab40(GM_CTX) {
    R(5) = gm_u32(R(3) + 5000);
    R(4) = R(3) + 4132;
    R(0) = 1;
    for (;;) {
        R(3) = gm_u32(R(4) + 0);
        R(4) = R(4) + 4;
        cr_cmp_u(ctx, 0, R(4), R(5));
        gm_set_u8(R(3) + 381, (uint8_t)R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
}

/* 0x8085AB70: not read further (by use): calls setPosition__21RideableActorColliderFP7Point2dP7Point2d; fields + 0 */
static void lt_5ab70(GM_CTX) {
    I2_FN(0x8085AB70u);
    gptr sp = gm_frame_sp;
    LFS(2, R(5) + 0);
    LFS(1, R(4) + 0);
    R(6) = LT_RO_9570;
    LFS(0, R(6) + 164);
    FS(3, F(2) - F(1));
    NV_R(31, R(3));
    cr_fcmp(ctx, 0, F(3), F(0));
    int skip_16 = 0;
    if (CR_BIT(ctx, 0)) {
        LFS(0, R(6) + 168);
        cr_fcmp(ctx, 0, F(3), F(0));
        if (CR_BIT(ctx, 1)) {
            R(6) = 0x80000u;
            R(0) = R(6) + 8;
            skip_16 = 1;
        }
    }
    if (!skip_16) {
        LFS(2, R(5) + 4);
        LFS(1, R(4) + 4);
        LFS(0, R(6) + 156);
        FS(1, F(2) - F(1));
        FS(1, F(1) / F(3));
        cr_fcmp(ctx, 0, F(1), F(0));
        int skip_15 = 0;
        if (!CR_BIT(ctx, 1)) {
            LFS(0, R(6) + 172);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 0)) skip_15 = 1;
        }
        if (!skip_15) {
            R(6) = 0x80000u;
            R(0) = R(6) + 8;
            skip_16 = 1;
        }
        if (!skip_16) {
            R(6) = 0x80000u;
            R(0) = R(6) + 4;
        }
    }
    gm_set_u32(R(3) + 60, R(0));
    R(3) = R(31);
    LFS(0, R(4) + 4);
    LFS(1, R(4) + 0);
    R(4) = sp + 16;
    LFS(2, R(5) + 4);
    LFS(3, R(5) + 0);
    R(5) = sp + 8;
    STFS(sp + 16, 1);
    STFS(sp + 20, 0);
    STFS(sp + 8, 3);
    STFS(sp + 12, 2);
    BL(0x8085AC2Cu, setPosition__21RideableActorColliderFP7Point2dP7Point2d_800DB590);
    R(12) = gm_u32(R(31) + 0);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8085AC40u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x8085AC60: daLineTrain_c::create (vtable 0x8096BBD0 + 0x8) */
static void lt_create(GM_CTX) {
    I2_FN(0x8085AC60u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 128;
    NV_R(31, gm_u32(R(3) + FB_PARAM));
    NV_R(24, LT_RO_9570);
    R(4) = R(3) + 1008;
    R(8) = R(31) & 0x7u;
    LFS(0, R(24) + 112);
    R(0) = R(8) + 1;
    R(7) = rotl32(R(31), 30) & 0x4u;
    R(6) = R(24) + 176;
    R(5) = 630;
    LFS(1, R(6) + R(7));
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    STFS(R(3) + AC_POS_Z, 1);
    NV_R(27, R(3));
    NV_R(30, rotl32(R(31), 28) & 0x1u);
    NV_R(29, R(3) + 4136);
    STFS(R(3) + 4996, 0);
    st16(base, (R(3) + 1436), R(5));
    gm_set_u32(R(3) + 4132, R(4));
    if (CR_BIT(ctx, 1)) {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(5) = R(3) + 1444;
        R(4) = R(3) + R(0);
        R(0) = R(4) + 4128;
        for (;;) {
            gm_set_u32(R(29) + 0, R(5));
            NV_R(29, R(29) + 4);
            cr_cmp_u(ctx, 0, R(29), R(0));
            R(5) = R(5) + 384;
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
    }
    R(0) = R(8) + 1;
    if (CMPU(R(0), 0x1u) > 0) {
        R(0) = R(3) + 3748;
        gm_set_u32(R(29) + 0, R(0));
        NV_R(29, R(29) + 4);
    }
    gm_set_u32(R(3) + 5000, R(29));
    R(5) = 0x80370000u;
    LFS(0, R(3) + 180);
    R(4) = -1;
    LFS(1, R(3) + 176);
    R(6) = 0;
    LFS(2, R(3) + 172);
    R(7) = 32;
    STFS(sp + 72, 2);
    R(3) = R(3) + 980;
    R(5) = gm_u32(R(5) + 31816);
    STFS(sp + 76, 1);
    STFS(sp + 80, 0);
    BL(0x8085AD44u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    LFS(31, R(24) + 184);
    NV_R(25, R(27) + 4132);
    for (;;) {
        R(3) = gm_u32(R(25) + 0);
        R(5) = R(27);
        LFS(1, R(24) + 112);
        R(4) = sp + 72;
        R(6) = R(27) + 980;
        R(7) = 0;
        BL(0x8085AD68u, hle_fn_2_EC190);
        LFS(0, sp + 72);
        NV_R(25, R(25) + 4);
        cr_cmp_u(ctx, 0, R(25), R(29));
        FS(0, F(0) - F(31));
        STFS(sp + 72, 0);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = R(27) + 980;
    BL(0x8085AD88u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(0) = gm_u8(R(27) + 911);
    NV_R(23, R(27) + 4132);
    gm_set_u8(R(27) + 1443, (uint8_t)R(0));
    R(4) = sp + 64;
    R(3) = gm_u32(R(27) + 4132);
    BL(0x8085ADA0u, hle_fn_2_EC5B0);
    LFS(2, sp + 64);
    R(4) = sp + 56;
    LFS(0, R(27) + AC_POS_X);
    LFS(1, sp + 68);
    FS(0, F(2) - F(0));
    STFS(sp + 64, 0);
    LFS(0, R(27) + AC_POS_Y);
    FS(0, F(1) - F(0));
    STFS(sp + 68, 0);
    R(3) = gm_u32(R(23) + 0);
    BL(0x8085ADCCu, hle_fn_2_EC4D0);
    LFS(2, sp + 56);
    NV_R(24, 0x80430000u);
    LFS(0, R(27) + AC_POS_X);
    NV_R(28, R(27) + 4164);
    LFS(1, sp + 60);
    NV_R(25, 3);
    FS(0, F(2) - F(0));
    R(0) = gm_u8(D_80429D28);
    R(3) = R(28);
    R(4) = R(27);
    STFS(sp + 56, 0);
    R(5) = sp + 48;
    LFS(0, R(27) + AC_POS_Y);
    R(6) = sp + 40;
    FS(0, F(1) - F(0));
    STFS(sp + 60, 0);
    gm_set_u8(R(27) + 4238, (uint8_t)R(0));
    gm_set_u8(R(27) + 4233, (uint8_t)R(25));
    LFS(0, sp + 68);
    LFS(1, sp + 64);
    LFS(2, sp + 60);
    LFS(3, sp + 56);
    STFS(sp + 48, 1);
    STFS(sp + 52, 0);
    STFS(sp + 40, 3);
    STFS(sp + 44, 2);
    BL(0x8085AE38u, init__21RideableActorColliderFP13dStageActor_cP7Point2dP7Point2d_800DB4A0);
    NV_R(26, 0x80000u);
    R(3) = R(28);
    R(0) = R(26) + 4;
    gm_set_u32(R(28) + 60, R(0));
    BL(0x8085AE4Cu, addToList__13BasicColliderFv_800DAE80);
    LFS(1, sp + 56);
    NV_R(26, R(26) + 4);
    LFS(0, sp + 60);
    NV_R(28, R(28) + 92);
    STFS(sp + 64, 1);
    STFS(sp + 68, 0);
    for (;;) {
        NV_R(23, R(23) + 4);
        if (CMPU(R(23), R(29)) >= 0) break;
        GM_LOOP();
        R(3) = gm_u32(R(23) + 0);
        R(4) = sp + 56;
        BL(0x8085AE74u, hle_fn_2_EC4D0);
        LFS(2, sp + 56);
        R(3) = R(28);
        LFS(0, R(27) + AC_POS_X);
        R(4) = R(27);
        LFS(1, sp + 60);
        R(5) = sp + 32;
        FS(0, F(2) - F(0));
        R(0) = gm_u8(R(24) - 25304);
        R(6) = sp + 24;
        STFS(sp + 56, 0);
        LFS(0, R(27) + AC_POS_Y);
        FS(0, F(1) - F(0));
        STFS(sp + 60, 0);
        gm_set_u8(R(28) + 74, (uint8_t)R(0));
        gm_set_u8(R(28) + 69, (uint8_t)R(25));
        LFS(0, sp + 68);
        LFS(1, sp + 64);
        LFS(2, sp + 60);
        LFS(3, sp + 56);
        STFS(sp + 32, 1);
        STFS(sp + 36, 0);
        STFS(sp + 24, 3);
        STFS(sp + 28, 2);
        BL(0x8085AED4u, init__21RideableActorColliderFP13dStageActor_cP7Point2dP7Point2d_800DB4A0);
        gm_set_u32(R(28) + 60, R(26));
        R(3) = R(28);
        BL(0x8085AEE0u, addToList__13BasicColliderFv_800DAE80);
        LFS(1, sp + 56);
        NV_R(28, R(28) + 92);
        LFS(0, sp + 60);
        STFS(sp + 64, 1);
        STFS(sp + 68, 0);
    }
    R(3) = gm_u32(R(23) - 4);
    R(4) = sp + 56;
    BL(0x8085AF0Cu, hle_fn_2_EC660);
    LFS(2, sp + 56);
    R(4) = 0x80430000u;
    LFS(0, R(27) + AC_POS_X);
    R(0) = 3;
    R(7) = gm_u8(D_80429D28);
    R(3) = R(28);
    FS(0, F(2) - F(0));
    LFS(1, sp + 60);
    R(4) = R(27);
    R(5) = sp + 16;
    STFS(sp + 56, 0);
    R(6) = sp + 8;
    LFS(0, R(27) + AC_POS_Y);
    FS(0, F(1) - F(0));
    STFS(sp + 60, 0);
    gm_set_u8(R(28) + 74, (uint8_t)R(7));
    gm_set_u8(R(28) + 69, (uint8_t)R(0));
    LFS(0, sp + 68);
    LFS(1, sp + 64);
    LFS(2, sp + 60);
    LFS(3, sp + 56);
    STFS(sp + 16, 1);
    STFS(sp + 20, 0);
    STFS(sp + 8, 3);
    STFS(sp + 12, 2);
    BL(0x8085AF74u, init__21RideableActorColliderFP13dStageActor_cP7Point2dP7Point2d_800DB4A0);
    R(4) = 0x80000u;
    R(3) = R(28);
    R(0) = R(4) + 4;
    gm_set_u32(R(28) + 60, R(0));
    BL(0x8085AF88u, addToList__13BasicColliderFv_800DAE80);
    R(0) = (uint32_t)-(int32_t)R(30);
    R(4) = rotl32(R(31), 4) & 0xFu;
    R(0) = R(0) | R(30);
    R(5) = 0;
    R(3) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(3));
    gm_set_u32(R(27) + 4992, R(5));
    gm_set_u8(R(27) + 5010, (uint8_t)R(4));
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    gm_set_u8(R(27) + 5004, (uint8_t)R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(27) + 916);
        R(3) = R(27) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LT_SID_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8085AFD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        { uint32_t ea_ = (uint32_t)sp + 136; psq_l(ctx, base, 31, ea_, 0, 0); }
        R(3) = 1;
        { uint32_t ea_ = (uint32_t)sp + 128; ctx->f[31].u = ld64(base, ea_); }
        R(11) = sp + 128;
        return;
    }
    R(3) = R(27);
    BL(0x8085AFE0u, hle_fn_2_ECF60);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(27) + 916);
        R(3) = R(27) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LT_SID_SEARCH;
        ctx->ctr = R(12);
        { ctx->lr = 0x8085B004u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    { uint32_t ea_ = (uint32_t)sp + 136; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = 1;
    { uint32_t ea_ = (uint32_t)sp + 128; ctx->f[31].u = ld64(base, ea_); }
    R(11) = sp + 128;
}

/* 0x8085B030: daLineTrain_c::execute (vtable 0x8096BBD0 + 0x20) */
static void lt_execute(GM_CTX) {
    I2_FN(0x8085B030u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(27, R(3));
    BL(0x8085B054u, hle_fn_2_ED140);
    R(12) = gm_u32(R(27) + 916);
    R(3) = R(27) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x8085B068u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(27);
    BL(0x8085B070u, hle_fn_2_ED220);
    R(3) = R(27);
    BL(0x8085B078u, hle_fn_2_ED340);
    R(0) = gm_u8(R(27) + 5005);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(27);
        BL(0x8085B08Cu, hle_fn_2_ED390);
    }
    R(3) = 0;
    R(0) = 630;
    gm_set_u8(R(27) + 5005, (uint8_t)R(3));
    NV_R(31, R(27) + 4132);
    R(3) = gm_u32(R(27) + 4132);
    st16(base, (R(27) + 1436), R(0));
    NV_R(30, gm_u32(R(27) + 5000));
    LFS(0, R(3) + 364);
    STFS(R(27) + AC_POS_X, 0);
    LFS(0, R(3) + 368);
    STFS(R(27) + AC_POS_Y, 0);
    LFS(0, R(3) + 372);
    STFS(R(27) + AC_POS_Z, 0);
    for (;;) {
        R(3) = gm_u32(R(31) + 0);
        BL(0x8085B0C8u, hle_fn_2_EC380);
        NV_R(31, R(31) + 4);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
    R(3) = gm_u32(R(27) + 4132);
    NV_R(30, R(27) + 4132);
    R(4) = sp + 16;
    BL(0x8085B0E4u, hle_fn_2_EC5B0);
    LFS(2, sp + 16);
    R(4) = sp + 8;
    LFS(0, R(27) + AC_POS_X);
    LFS(1, sp + 20);
    FS(0, F(2) - F(0));
    STFS(sp + 16, 0);
    LFS(0, R(27) + AC_POS_Y);
    FS(0, F(1) - F(0));
    STFS(sp + 20, 0);
    R(3) = gm_u32(R(30) + 0);
    BL(0x8085B110u, hle_fn_2_EC4D0);
    LFS(2, sp + 8);
    NV_R(31, R(27) + 4164);
    LFS(0, R(27) + AC_POS_X);
    R(3) = R(31);
    LFS(1, sp + 12);
    R(4) = sp + 16;
    FS(0, F(2) - F(0));
    R(5) = sp + 8;
    STFS(sp + 8, 0);
    LFS(0, R(27) + AC_POS_Y);
    FS(0, F(1) - F(0));
    STFS(sp + 12, 0);
    BL(0x8085B144u, hle_fn_2_ED3C0);
    LFS(1, sp + 8);
    NV_R(31, R(31) + 92);
    LFS(0, sp + 12);
    STFS(sp + 16, 1);
    STFS(sp + 20, 0);
    NV_R(29, gm_u32(R(27) + 5000));
    for (;;) {
        NV_R(30, R(30) + 4);
        if (CMPU(R(30), R(29)) >= 0) break;
        GM_LOOP();
        R(3) = gm_u32(R(30) + 0);
        R(4) = sp + 8;
        BL(0x8085B16Cu, hle_fn_2_EC4D0);
        LFS(2, sp + 8);
        R(3) = R(31);
        LFS(0, R(27) + AC_POS_X);
        R(4) = sp + 16;
        LFS(1, sp + 12);
        R(5) = sp + 8;
        FS(0, F(2) - F(0));
        STFS(sp + 8, 0);
        LFS(0, R(27) + AC_POS_Y);
        FS(0, F(1) - F(0));
        STFS(sp + 12, 0);
        BL(0x8085B19Cu, hle_fn_2_ED3C0);
        LFS(1, sp + 8);
        NV_R(31, R(31) + 92);
        LFS(0, sp + 12);
        STFS(sp + 16, 1);
        STFS(sp + 20, 0);
    }
    R(3) = gm_u32(R(30) - 4);
    R(4) = sp + 8;
    BL(0x8085B1C8u, hle_fn_2_EC660);
    LFS(2, sp + 8);
    R(3) = R(31);
    LFS(0, R(27) + AC_POS_X);
    R(4) = sp + 16;
    LFS(1, sp + 12);
    R(5) = sp + 8;
    FS(0, F(2) - F(0));
    STFS(sp + 8, 0);
    LFS(0, R(27) + AC_POS_Y);
    FS(0, F(1) - F(0));
    STFS(sp + 12, 0);
    BL(0x8085B1F8u, hle_fn_2_ED3C0);
    NV_R(29, gm_u8(R(27) + 5011));
    NV_R(28, 0);
    NV_R(31, gm_u8(R(27) + 5012));
    NV_R(30, R(29));
    for (;;) {
        R(0) = R(31) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(30) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                LFS(31, R(27) + 4996);
                R(3) = R(28);
                BL(0x8085B224u, hle_getPlayer__9daPyMng_cFi);
                FU(1) = FU(31);
                BL(0x8085B22Cu, hle_modifyPlayerPropertiesWithRollingObject);
            }
        }
        NV_R(28, R(28) + 1);
        NV_R(30, rotl32(R(30), 31) & 0x7FFFFFFFu);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 4);
        NV_R(31, rotl32(R(31), 31) & 0x7FFFFFFFu);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    gm_set_u8(R(27) + 5012, (uint8_t)R(29));
    R(3) = 1;
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 48; ctx->f[31].u = ld64(base, ea_); }
    R(11) = sp + 48;
}

/* 0x8085B270: daLineTrain_c::draw (vtable 0x8096BBD0 + 0x2C) */
static void lt_draw(GM_CTX) {
    I2_FN(0x8085B270u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3) + 4132);
    NV_R(30, gm_u32(R(3) + 5000));
    for (;;) {
        R(3) = gm_u32(R(31) + 0);
        BL(0x8085B294u, hle_fn_2_EC440);
        NV_R(31, R(31) + 4);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8085B2C0: daLineTrain_c::doDelete (vtable 0x8096BBD0 + 0x14) */
static void lt_doDelete(GM_CTX) {
    I2_FN(0x8085B2C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3) + 4132);
    NV_R(30, R(3) + 4164);
    NV_R(29, R(3));
    R(3) = R(30);
    BL(0x8085B2ECu, fn_800DAED0);
    NV_R(29, gm_u32(R(29) + 5000));
    NV_R(30, R(30) + 92);
    for (;;) {
        NV_R(31, R(31) + 4);
        if (CMPU(R(31), R(29)) >= 0) break;
        GM_LOOP();
        R(3) = R(30);
        BL(0x8085B300u, fn_800DAED0);
        NV_R(30, R(30) + 92);
    }
    R(3) = R(30);
    BL(0x8085B318u, fn_800DAED0);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x8085B340: daLineTrain_c::initializeState_Wait (its StateID's, sinit) */
static void lt_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x8085B350: daLineTrain_c::finalizeState_Wait (its StateID's, sinit) */
static void lt_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x8085B360: daLineTrain_c::executeState_Wait (its StateID's, sinit) */
static void lt_executeState_Wait(GM_CTX) {
    I2_FN(0x8085B360u);
    NV_R(31, R(3));
    BL(0x8085B378u, hle_fn_2_ED1F0);
    R(4) = 0x80430000u;
    R(0) = gm_u32(DAPYMNG_C_MNUM);
    if (CMPU(R(3), R(0)) >= 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = LT_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x8085B3A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8085B3C0: daLineTrain_c::initializeState_Search (its StateID's, sinit) */
static void lt_initializeState_Search(GM_CTX) {
    return;
}

/* 0x8085B3D0: daLineTrain_c::finalizeState_Search (its StateID's, sinit) */
static void lt_finalizeState_Search(GM_CTX) {
    return;
}

/* 0x8085B3E0: daLineTrain_c::executeState_Search (its StateID's, sinit) */
static void lt_executeState_Search(GM_CTX) {
    R(4) = gm_u8(R(3) + 5010);
    hle_fn_2_ECF60(ctx, base); return;
}

/* 0x8085B3F0: daLineTrain_c::initializeState_WaitParent (its StateID's, sinit) */
static void lt_initializeState_WaitParent(GM_CTX) {
    return;
}

/* 0x8085B400: daLineTrain_c::finalizeState_WaitParent (its StateID's, sinit) */
static void lt_finalizeState_WaitParent(GM_CTX) {
    return;
}

/* 0x8085B410: daLineTrain_c::executeState_WaitParent (its StateID's, sinit) */
static void lt_executeState_WaitParent(GM_CTX) {
    I2_FN(0x8085B410u);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 4992);
    BL(0x8085B430u, hle_search__7fBase_cFUi);
    if (CMPS(R(3), 0) != 0) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x8085B448u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        NV_R(31, 0x809A0000u);
        R(4) = R(31) - 14640;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x8085B460u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(4) = R(31) - 14640;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8085B488u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x8085B4A0: daLineTrain_c::initializeState_Move (its StateID's, sinit) */
static void lt_initializeState_Move(GM_CTX) {
    GM_FN(0x8085B4A0u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(5) = 0x43300000u;
    R(6) = 0x80940000u;
    R(4) = 0x80940000u;
    R(0) = gm_u32(R(3) + FB_PARAM);
    gm_set_u32(sp + 8, R(5));
    R(0) = rotl32(R(0), 24) & 0xFu;
    { uint32_t ea_ = (R(6) - 27088); FU(2) = ld64(base, ea_); }
    gm_set_u32(sp + 12, R(0));
    R(0) = 1;
    LFS(0, R(4) - 27124);
    { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
    gm_set_u8(R(3) + 5005, (uint8_t)R(0));
    FS(1, F(1) - F(2));
    FS(0, F(0) * F(1));
    STFS(R(3) + 4996, 0);
}

/* 0x8085B4F0: daLineTrain_c::finalizeState_Move (its StateID's, sinit) */
static void lt_finalizeState_Move(GM_CTX) {
    return;
}

/* 0x8085B500: daLineTrain_c::executeState_Move (its StateID's, sinit) */
static void lt_executeState_Move(GM_CTX) {
    I2_FN(0x8085B500u);
    gptr sp = gm_frame_sp;
    NV_R(31, LT_RO_9570);
    NV_R(29, R(3));
    R(4) = gm_u32(R(3) + 4132);
    LFS(31, R(3) + 4996);
    R(12) = gm_u32(R(4) + 236);
    NV_R(30, R(4) + 128);
    R(3) = R(30) + 108;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x8085B54Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80358E50;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x8085B564u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(30);
        BL(0x8085B574u, fn_800C1530);
        st16(base, sp + 8, R(3));
        R(3) = sp + 8;
        { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
        LFS(0, R(31) + 100);
        FS(1, F(0) * F(1));
        BL(0x8085B58Cu, hle_SinFIdx__Q24nw4r4mathFf);
        R(3) = R(31) + 144;
        LFS(0, R(31) + 156);
        LFS(2, R(3) + 4);
        FU(2) = FU(2) ^ 0x8000000000000000ull;
        FS(1, F(1) * F(2));
        FS(31, F(31) + F(1));
        cr_fcmp(ctx, 0, F(31), F(0));
        if (CR_BIT(ctx, 0)) {
            FU(31) = FU(0);
        } else {
            LFS(0, R(31) + 144);
            cr_fcmp(ctx, 0, F(31), F(0));
            if (CR_BIT(ctx, 1)) {
                FU(31) = FU(0);
            }
        }
    }
    LFS(0, R(31) + 200);
    R(4) = 0x80430000u;
    STFS(R(29) + 4996, 31);
    R(3) = sp + 16;
    FS(0, F(0) * F(31));
    NV_R(31, gm_u32(R(29) + 0));
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJEMY));
    R(4) = R(29) + AC_POS_X;
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
    NV_R(29, gm_u32(sp + 28));
    BL(0x8085B5F4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = R(31);
    R(6) = sp + 16;
    R(7) = (int16_t)R(29);
    R(4) = 562;
    R(8) = 0;
    BL(0x8085B610u, fn_80198870);
}

/* 0x8085B640: daLineTrain_c::dtor (vtable 0x8096BBD0 + 0x48) */
static void lt_dtor(GM_CTX) {
    I2_FN(0x8085B640u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(27, R(3));
    NV_R(28, R(4));
    if (CR_BIT(ctx, 2)) {
        R(11) = sp + 32;
        R(3) = R(27);
        return;
    }
    R(5) = 92;
    R(4) = D_80801F80;
    R(6) = 9;
    R(3) = R(3) + 4164;
    BL(0x8085B67Cu, __destroy_arr_802DCA98);
    { uint32_t a_ = R(27); R(31) = a_ + 0xEA4u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(31); R(30) = a_ + 0x80u; ctx->xer_ca = R(30) < a_; }
            CR0(ctx, R(30));
            if (!CR_BIT(ctx, 2)) {
                { uint32_t a_ = R(30); R(29) = a_ + 0x6Cu; ctx->xer_ca = R(29) < a_; }
                CR0(ctx, R(29));
                if (!CR_BIT(ctx, 2)) {
                    if (!CR_BIT(ctx, 2)) {
                        { uint32_t a_ = R(29); R(0) = a_ + 0x40u; ctx->xer_ca = R(0) < a_; }
                        CR0(ctx, R(0));
                        if (!CR_BIT(ctx, 2)) {
                            if (!CR_BIT(ctx, 2)) {
                                { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                                CR0(ctx, R(3));
                                if (!CR_BIT(ctx, 2)) {
                                    R(4) = 0;
                                    BL(0x8085B6B8u, hle___dt__15dStateMgrBase_cFv);
                                }
                            }
                        }
                        { uint32_t a_ = R(29); R(0) = a_ + 0x4u; ctx->xer_ca = R(0) < a_; }
                        CR0(ctx, R(0));
                        if (!CR_BIT(ctx, 2)) {
                            if (!CR_BIT(ctx, 2)) {
                                { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                                CR0(ctx, R(3));
                                if (!CR_BIT(ctx, 2)) {
                                    R(4) = 0;
                                    BL(0x8085B6D4u, hle___dt__15dStateMgrBase_cFv);
                                }
                            }
                        }
                    }
                }
                R(3) = R(30);
                R(4) = D_8076F3D0;
                R(5) = 8;
                R(6) = 7;
                BL(0x8085B6ECu, __destroy_arr_802DCA98);
            }
            { uint32_t a_ = R(31); R(3) = a_ + 0x48u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x8085B6FCu, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(31) + 8;
            R(4) = -1;
            BL(0x8085B708u, hle___dt__Q23m3d5mdl_cFv);
        }
    }
    R(3) = R(27) + 1444;
    R(4) = FN_LT_59620;
    R(5) = 384;
    R(6) = 6;
    BL(0x8085B720u, __destroy_arr_802DCA98);
    { uint32_t a_ = R(27); R(29) = a_ + 0x3F0u; ctx->xer_ca = R(29) < a_; }
    CR0(ctx, R(29));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(29) + 384;
        R(4) = -1;
        BL(0x8085B734u, hle___dt__Q23m3d8anmClr_cFv);
        if (CMPS(R(29), 0) != 0) {
            { uint32_t a_ = R(29); R(30) = a_ + 0x80u; ctx->xer_ca = R(30) < a_; }
            CR0(ctx, R(30));
            if (!CR_BIT(ctx, 2)) {
                { uint32_t a_ = R(30); R(31) = a_ + 0x6Cu; ctx->xer_ca = R(31) < a_; }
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
                                    BL(0x8085B76Cu, hle___dt__15dStateMgrBase_cFv);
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
                                    BL(0x8085B788u, hle___dt__15dStateMgrBase_cFv);
                                }
                            }
                        }
                    }
                }
                R(3) = R(30);
                R(4) = D_8076F3D0;
                R(5) = 8;
                R(6) = 7;
                BL(0x8085B7A0u, __destroy_arr_802DCA98);
            }
            { uint32_t a_ = R(29); R(3) = a_ + 0x48u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x8085B7B0u, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(29) + 8;
            R(4) = -1;
            BL(0x8085B7BCu, hle___dt__Q23m3d5mdl_cFv);
        }
    }
    R(3) = R(27) + 980;
    R(4) = -1;
    BL(0x8085B7C8u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(27);
    R(4) = 0;
    BL(0x8085B7D4u, __dt__13dActorState_cFv_800671B0);
    if (CMPS(R(28), 0) > 0) {
        R(3) = R(27);
        BL(0x8085B7E4u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(11) = sp + 32;
    R(3) = R(27);
}

/* 0x8085B800: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void lt_sinit(GM_CTX) {
    I2_FN(0x8085B800u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 176;
    NV_R(29, LT_PROFILE);
    R(3) = R(29) + 472;
    NV_R(27, gm_u32(R(29) + 472));
    R(6) = R(29) + 484;
    R(5) = R(29) + 496;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, LT_BSS_C600);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 616;
    R(10) = gm_u32(R(29) + 484);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 496);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 116, R(27));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x8085B884u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, LT_DATA_BE24);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x80860000u);
    R(11) = gm_u32(sp + 148);
    R(4) = R(31) - 17600;
    R(10) = gm_u32(sp + 128);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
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
    BL(0x8085B8ECu, __register_global_object_8076D820);
    R(3) = R(29) + 508;
    R(6) = R(29) + 520;
    R(5) = R(29) + 532;
    NV_R(27, gm_u32(R(29) + 508));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 644;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 520);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 532);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x8085B94Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) - 17600;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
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
    BL(0x8085B9A8u, __register_global_object_8076D820);
    R(3) = R(29) + 544;
    R(6) = R(29) + 556;
    R(5) = R(29) + 568;
    NV_R(27, gm_u32(R(29) + 544));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 676;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 556);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 568);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x8085BA08u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) - 17600;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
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
    BL(0x8085BA64u, __register_global_object_8076D820);
    R(3) = R(29) + 580;
    R(6) = R(29) + 592;
    R(5) = R(29) + 604;
    NV_R(27, gm_u32(R(29) + 580));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 712;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 592);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 604);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x8085BAC4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) - 17600;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 192;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 208, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8085BB20u, __register_global_object_8076D820);
    R(11) = sp + 176;
}

/* 0x8085BCC0: the profile's build (CASTLE_LUDWIG_BLITZ): new daCastleLudwigBlitz_c, its constructor inlined (the vtable 0x8096BF48) */
static void clb_build(GM_CTX) {
    I2_FN(0x8085BCC0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 1784;
    BL(0x8085BCDCu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8085BCECu, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(29) + 976;
        R(4) = CLB_DATA_5418;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x8085BD00u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1004, R(30));
        R(3) = R(29) + 1008;
        BL(0x8085BD10u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(29) + 1072, R(30));
        R(3) = D_803295D8;
        gm_set_u32(R(29) + 1076, R(3));
        R(3) = R(29) + 1088;
        gm_set_u32(R(29) + 1080, R(30));
        gm_set_u32(R(29) + 1084, R(30));
        BL(0x8085BD30u, hle___ct__12mAllocator_cFv);
        NV_R(28, R(29) + 1160);
        R(3) = D_80329578;
        gm_set_u32(R(29) + 1076, R(3));
        R(3) = R(28);
        gm_set_u32(R(29) + 1116, R(30));
        gm_set_u32(R(29) + 1120, R(30));
        BL(0x8085BD50u, hle___ct__Q23EGG6EffectFv);
        NV_R(27, R(29) + 1456);
        NV_R(31, LEVEL_EFFECT_VT);
        gm_set_u32(R(28) + 0, R(31));
        R(3) = R(27);
        gm_set_u32(R(28) + 276, R(30));
        gm_set_u32(R(28) + 280, R(30));
        gm_set_u8(R(28) + 284, (uint8_t)R(30));
        gm_set_u8(R(28) + 285, (uint8_t)R(30));
        gm_set_u32(R(28) + 288, R(30));
        gm_set_u32(R(28) + 292, R(30));
        BL(0x8085BD80u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(27) + 0, R(31));
        R(3) = CLB_VTABLE;
        gm_set_u32(R(27) + 276, R(30));
        gm_set_u32(R(27) + 280, R(30));
        gm_set_u8(R(27) + 284, (uint8_t)R(30));
        gm_set_u8(R(27) + 285, (uint8_t)R(30));
        gm_set_u32(R(27) + 288, R(30));
        gm_set_u32(R(27) + 292, R(30));
        gm_set_u32(R(29) + 96, R(3));
    }
    R(11) = sp + 32;
    R(3) = R(29);
}

/* 0x8085BDD0: the profile's build (CASTLE_LUDWIG_BLITZ_MGR): new daLudwigFire_c, its constructor inlined (the vtable 0x8096BE70) */
static void clbm_build(GM_CTX) {
    I2_FN(0x8085BDD0u);
    R(3) = 960;
    BL(0x8085BDE4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8085BDF0u, hle_fn_2_EEAA0);
    }
}

/* 0x8085BE00: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x8096BF48) (by use) */
static void clbm_stateIfBF48_dtor(GM_CTX) {
    hle_fn_2_C1700(ctx, base); return;
}

/* 0x8085BE10: a tail call to fn_2_C1AA0 (no StateID or vtable here refers to it) (by use) */
static void clbm_thunk_5be10(GM_CTX) {
    hle_fn_2_C1AA0(ctx, base); return;
}

/* 0x8085BE20: not read further (by use): calls fn_801611C0, CosFIdx__Q24nw4r4mathFf, SinFIdx__Q24nw4r4mathFf; fields + 172, + 176, + 260, + 840, + 1128, + 1132, + 1136, + 1760 */
static void clbm_5be20(GM_CTX) {
    I2_FN(0x8085BE20u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    LFS(4, R(3) + 1132);
    LFS(5, R(3) + 1128);
    LFS(1, R(3) + AC_POS_X);
    LFS(3, R(3) + 1136);
    LFS(0, R(3) + AC_POS_Y);
    FS(2, F(5) - F(1));
    STFS(sp + 12, 5);
    FS(1, F(4) - F(0));
    STFS(sp + 16, 4);
    STFS(sp + 20, 3);
    BL(0x8085BE68u, hle_fn_801611C0);
    R(0) = gm_u8(R(29) + 840);
    R(3) = (int16_t)R(3);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_17 = 0;
    if (!CR_BIT(ctx, 2)) {
        skip_17 = 1;
    }
    int skip_18 = 0;
    if (!skip_17) {
        R(0) = R(3) - 8193;
        R(0) = R(0) & 0xFFFFu;
        if (CMPU(R(0), 0x5FFFu) <= 0) {
            R(3) = 8192;
            skip_18 = 1;
        }
        if (!skip_18) {
            R(0) = R(3) & 0xFFFFu;
            if (CMPU(R(0), 0x8000u) <= 0) {
                skip_18 = 1;
            }
            if (!skip_18) {
                if (CMPU(R(0), 0xE000u) >= 0) {
                    skip_18 = 1;
                }
                if (!skip_18) {
                    R(3) = -8192;
                    skip_18 = 1;
                }
            }
        }
    }
    if (!skip_18) {
        R(0) = R(3) & 0xFFFFu;
        if (CMPU(R(0), 0x5FFFu) <= 0) {
            R(3) = 24576;
            skip_18 = 1;
        }
        if (!skip_18) {
            if (CMPU(R(0), 0xA000u) > 0) {
                R(3) = -24576;
            }
        }
    }
    R(0) = (int16_t)ld16(base, (R(29) + 1760));
    R(5) = sp + 10;
    R(4) = R(3) + R(0);
    NV_R(30, (int16_t)R(4));
    R(3) = R(30) + 0x10000u;
    R(0) = R(3) - 16384;
    st16(base, (R(29) + AC_ANGLE_Z), R(0));
    st16(base, sp + 10, R(4));
    { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    NV_R(31, 0x80940000u);
    LFS(0, F_0_00390625_9658);
    FS(1, F(0) * F(1));
    BL(0x8085BF00u, hle_CosFIdx__Q24nw4r4mathFf);
    LFS(0, R(29) + 1764);
    R(3) = sp + 8;
    FS(0, F(0) * F(1));
    STFS(R(29) + AC_SPEED_X, 0);
    st16(base, sp + 8, R(30));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) - 27048);
    FS(1, F(0) * F(1));
    BL(0x8085BF24u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(2, R(29) + 1764);
    R(3) = 0x80940000u;
    LFS(0, F_0_965C);
    FS(1, F(2) * F(1));
    STFS(R(29) + AC_SPEED_Z, 0);
    STFS(R(29) + AC_SPEED_Y, 1);
}

/* 0x8085BF60: not read further (by use): no calls; fields + 1756 */
static void clbm_5bf60(GM_CTX) {
    R(4) = gm_u32(R(3) + 1756);
    LFS(0, R(4) + 0);
    STFS(R(3) + 1128, 0);
    LFS(0, R(4) + 4);
    STFS(R(3) + 1132, 0);
    LFS(0, R(4) + 8);
    STFS(R(3) + 1136, 0);
}

/* 0x8085BF80: not read further (by use): no calls; fields + 1760, + 1770, + 1772 */
static void clbm_5bf80(GM_CTX) {
    LFS(2, R(4) + 28);
    R(9) = gm_u32(R(4) + 0);
    R(8) = gm_u32(R(4) + 4);
    R(7) = gm_u32(R(4) + 8);
    R(6) = (int16_t)ld16(base, (R(4) + 12));
    LFS(1, R(4) + 16);
    R(5) = (int16_t)ld16(base, (R(4) + 20));
    R(0) = (int16_t)ld16(base, (R(4) + 22));
    LFS(0, R(4) + 24);
    gm_set_u32(R(3) + 1752, R(9));
    gm_set_u8(R(3) + 840, (uint8_t)R(8));
    gm_set_u32(R(3) + 1756, R(7));
    st16(base, (R(3) + 1760), R(6));
    STFS(R(3) + 1764, 1);
    st16(base, (R(3) + 1770), R(5));
    st16(base, (R(3) + 1772), R(0));
    STFS(R(3) + 1776, 0);
    STFS(R(3) + 364, 2);
    STFS(R(3) + 368, 2);
}

/* 0x8085BFD0: not read further (by use): no calls; fields + 1780 */
static void clbm_5bfd0(GM_CTX) {
    R(4) = ld16(base, (R(3) + 1780));
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        st16(base, (R(3) + 1780), R(0));
    }
    hle_fn_2_C1980(ctx, base); return;
}

/* 0x8085BFF0: not read further (by use): no calls; fields + 96, + 1768, + 1772, + 1780 */
static void clbm_5bff0(GM_CTX) {
    I2_FN(0x8085BFF0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 328);
    ctx->ctr = R(12);
    { ctx->lr = 0x8085C014u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = ld16(base, (R(31) + 1772));
    R(5) = 16;
    R(4) = 15;
    R(0) = 1;
    gm_set_u32(R(31) + 1152, R(5));
    st16(base, (R(31) + 1768), R(4));
    st16(base, (R(31) + 1780), R(3));
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x8085C050: (empty; no StateID or vtable here refers to it) (by use) */
static void clbm_noop_5c050(GM_CTX) {
    return;
}

/* 0x8085C060: not read further (by use): calls ActivePhysics_AddToList, fn_80170980, UpdateObjectPosBasedOnSpeedValues_real, Delete__7fBase_cFv; fields + 96, + 172, + 176, + 232, + 236, + 240, + 490, + 864 */
static void clbm_5c060(GM_CTX) {
    I2_FN(0x8085C060u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = (int16_t)ld16(base, (R(3) + 1768));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    int skip_19 = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 490);
        if (CMPS(R(0), 0) != 0) {
            skip_19 = 1;
        }
        if (!skip_19) {
            R(3) = R(3) + 328;
            BL(0x8085C094u, hle_ActivePhysics_AddToList);
            skip_19 = 1;
        }
    }
    if (!skip_19) {
        R(0) = R(4) - 1;
        st16(base, (R(3) + 1768), R(0));
    }
    R(0) = gm_u32(R(31) + 864);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    int skip_20 = 0;
    int skip_21 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 2) == 0) {
            skip_20 = 1;
        }
        if (!skip_20) {
            skip_21 = 1;
        }
    }
    if (!skip_21) {
        if (!skip_20) {
            R(0) = ld16(base, (R(31) + 1780));
            if (CMPS(R(0), 0) != 0) {
                skip_21 = 1;
            }
            if (!skip_21) {
                R(0) = ld16(base, (R(31) + 1770));
                R(3) = 2;
                gm_set_u32(R(31) + 864, R(3));
                st16(base, (R(31) + 1780), R(0));
                skip_21 = 1;
            }
        }
        if (!skip_21) {
            R(0) = ld16(base, (R(31) + 1780));
            if (CMPS(R(0), 0) != 0) {
                R(5) = gm_u32(R(31) + 1756);
                if (CMPS(R(5), 0) != 0) {
                    LFS(3, R(5) + 4);
                    R(4) = 0x80940000u;
                    LFS(0, R(31) + AC_POS_Y);
                    R(3) = sp + 32;
                    LFS(2, R(5) + 0);
                    LFS(1, R(31) + AC_POS_X);
                    FS(3, F(3) - F(0));
                    LFS(0, F_0_965C);
                    FS(1, F(2) - F(1));
                    STFS(sp + 36, 3);
                    STFS(sp + 32, 1);
                    STFS(sp + 40, 0);
                    BL(0x8085C124u, hle_fn_80170980);
                    LFS(3, R(31) + 1776);
                    R(3) = R(31) + AC_SPEED_X;
                    LFS(1, sp + 36);
                    LFS(2, sp + 40);
                    FS(4, F(1) * F(3));
                    LFS(0, sp + 32);
                    FS(2, F(2) * F(3));
                    LFS(1, R(31) + AC_SPEED_Z);
                    FS(3, F(0) * F(3));
                    LFS(0, R(31) + AC_SPEED_Y);
                    FS(5, F(4) + F(0));
                    LFS(0, R(31) + AC_SPEED_X);
                    FS(1, F(2) + F(1));
                    STFS(sp + 20, 3);
                    FS(0, F(3) + F(0));
                    STFS(sp + 24, 4);
                    STFS(sp + 28, 2);
                    STFS(sp + 8, 0);
                    STFS(sp + 12, 5);
                    STFS(sp + 16, 1);
                    STFS(R(31) + AC_SPEED_X, 0);
                    STFS(R(31) + AC_SPEED_Y, 5);
                    STFS(R(31) + AC_SPEED_Z, 1);
                    BL(0x8085C184u, hle_fn_80170980);
                    LFS(3, R(31) + 1764);
                    LFS(2, R(31) + AC_SPEED_X);
                    LFS(1, R(31) + AC_SPEED_Y);
                    LFS(0, R(31) + AC_SPEED_Z);
                    FS(2, F(2) * F(3));
                    FS(1, F(1) * F(3));
                    FS(0, F(0) * F(3));
                    STFS(R(31) + AC_SPEED_X, 2);
                    STFS(R(31) + AC_SPEED_Y, 1);
                    STFS(R(31) + AC_SPEED_Z, 0);
                }
            }
        }
    }
    R(12) = gm_u32(R(31) + 1076);
    R(3) = R(31) + 1076;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8085C1C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x8085C1C8u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = gm_u32(R(31) + 1152);
    if (CMPS(R(3), 0) > 0) {
        R(0) = R(3) - 1;
        gm_set_u32(R(31) + 1152, R(0));
        R(3) = R(31);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 320);
        ctx->ctr = R(12);
        { ctx->lr = 0x8085C1F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 316);
    ctx->ctr = R(12);
    { ctx->lr = 0x8085C204u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 340);
    ctx->ctr = R(12);
    { ctx->lr = 0x8085C218u; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 356);
        ctx->ctr = R(12);
        { ctx->lr = 0x8085C234u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31);
        BL(0x8085C23Cu, hle_Delete__7fBase_cFv);
    }
}

/* 0x8085C250: daLudwigFire_c::daLudwigFire_c (by use: the build's constructor, the vtable 0x8096BE70) */
static void clbm_ctor(GM_CTX) {
    I2_FN(0x8085C250u);
    NV_R(31, R(3));
    BL(0x8085C268u, hle___ct__13dStageActor_cFv);
    R(0) = 0;
    R(3) = CLBM_VTABLE;
    gm_set_u32(R(31) + FB_VTABLE, R(3));
    R(3) = R(31);
    gm_set_u32(R(31) + 916, R(0));
    gm_set_u32(R(31) + 920, R(0));
    gm_set_u32(R(31) + 924, R(0));
    gm_set_u32(R(31) + 928, R(0));
    gm_set_u32(R(31) + 932, R(0));
    gm_set_u32(R(31) + 936, R(0));
    gm_set_u32(R(31) + 940, R(0));
    gm_set_u32(R(31) + 944, R(0));
    gm_set_u32(R(31) + 948, R(0));
    gm_set_u32(R(31) + 952, R(0));
    gm_set_u32(R(31) + 956, R(0));
}

/* 0x8085C2C0: daLudwigFire_c::doDelete (vtable 0x8096BE70 + 0x14) */
static void clbm_doDelete(GM_CTX) {
    I2_FN(0x8085C2C0u);
    gptr sp = gm_frame_sp;
    NV_R(30, 0);
    NV_R(29, R(3));
    NV_R(31, R(29));
    for (;;) {
        R(0) = gm_u32(R(29) + 916);
        if (CMPS(R(30), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = gm_u32(R(31) + 920);
        BL(0x8085C2F0u, hle_search__7fBase_cFUi);
        if (CMPS(R(3), 0) != 0) {
            BL(0x8085C2FCu, hle_Delete__7fBase_cFv);
        }
        NV_R(31, R(31) + 4);
        NV_R(30, R(30) + 1);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x8085C330: not read further (by use): calls createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc, clbm_5bf80; fields + 0, + 4, + 8, + 12, + 16, + 20, + 22, + 24 */
static void clbm_5c330(GM_CTX) {
    I2_FN(0x8085C330u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    NV_R(26, R(3));
    R(3) = 278;
    R(4) = gm_u32(R(26) + 40);
    R(5) = 0;
    R(6) = 0;
    R(7) = 0;
    R(8) = 0;
    BL(0x8085C374u, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
    R(6) = (int16_t)ld16(base, (R(26) + 22));
    R(5) = 0x80940000u;
    gm_set_u32(R(3) + 916, R(6));
    R(4) = 0x80940000u;
    NV_R(29, R(3));
    LFS(30, F_0_965C);
    LFS(0, R(26) + 0);
    NV_R(30, R(29));
    STFS(R(3) + 172, 0);
    NV_R(27, 0);
    LFS(31, F_4);
    NV_R(31, 0);
    LFS(0, R(26) + FB_PARAM);
    NV_R(25, 0);
    STFS(R(3) + 176, 0);
    LFS(0, R(26) + FB_PROF_NAME);
    STFS(R(3) + 180, 0);
    R(0) = (int16_t)ld16(base, (R(26) + 20));
    R(0) = divw((int32_t)R(0), (int32_t)R(6));
    NV_R(28, (int16_t)R(0));
    for (;;) {
        R(0) = gm_u32(R(29) + 916);
        if (CMPS(R(27), R(0)) >= 0) break;
        GM_LOOP();
        R(4) = gm_u32(R(26) + 40);
        R(6) = R(26);
        R(3) = 277;
        R(5) = 1024;
        R(7) = 0;
        R(8) = 0;
        BL(0x8085C3E4u, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
        R(5) = (int16_t)ld16(base, (R(26) + 20));
        NV_R(24, R(3));
        R(4) = sp + 8;
        R(0) = rotl32(R(5), 1) & 0x1u;
        gm_set_u32(sp + 12, R(25));
        R(0) = R(0) + R(5);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(0) = (v_ >> 1); }
        gm_set_u32(sp + 16, R(25));
        R(5) = R(31) - R(0);
        st16(base, sp + 20, R(25));
        STFS(sp + 24, 30);
        st16(base, sp + 28, R(25));
        st16(base, sp + 30, R(25));
        STFS(sp + 32, 30);
        STFS(sp + 36, 31);
        gm_set_u32(sp + 8, R(27));
        R(0) = gm_u32(R(26) + 12);
        gm_set_u32(sp + 12, R(0));
        R(0) = gm_u32(R(26) + 16);
        gm_set_u32(sp + 16, R(0));
        st16(base, sp + 20, R(5));
        LFS(0, R(26) + 24);
        STFS(sp + 24, 0);
        R(0) = (int16_t)ld16(base, (R(26) + 28));
        st16(base, sp + 28, R(0));
        R(0) = (int16_t)ld16(base, (R(26) + 30));
        st16(base, sp + 30, R(0));
        LFS(0, R(26) + 32);
        STFS(sp + 32, 0);
        LFS(0, R(26) + 36);
        STFS(sp + 36, 0);
        BL(0x8085C464u, hle_fn_2_EE7D0);
        R(0) = gm_u32(R(24) + 0);
        NV_R(31, R(31) + R(28));
        gm_set_u32(R(30) + 920, R(0));
        NV_R(30, R(30) + 4);
        NV_R(27, R(27) + 1);
    }
    { uint32_t ea_ = (uint32_t)sp + 104; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 96; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 88; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 80; ctx->f[30].u = ld64(base, ea_); }
    R(11) = sp + 80;
    R(3) = gm_u32(R(29) + 0);
}

/* 0x8085C4B0: not read further (by use): calls search__7fBase_cFUi; fields + 916 */
static void clbm_5c4b0(GM_CTX) {
    I2_FN(0x8085C4B0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(29, R(26));
    NV_R(28, 0);
    NV_R(31, 0x809A0000u);
    for (;;) {
        R(0) = gm_u32(R(26) + 916);
        if (CMPS(R(28), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = gm_u32(R(29) + 920);
        BL(0x8085C4E4u, hle_search__7fBase_cFUi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (!CR_BIT(ctx, 2)) {
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x8085C500u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = R(31) - 21972;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x8085C514u; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) != 0) {
                LFS(0, R(27) + 0);
                STFS(R(30) + 172, 0);
                LFS(0, R(27) + 4);
                STFS(R(30) + 176, 0);
                LFS(0, R(27) + 8);
                STFS(R(30) + 180, 0);
            }
        }
        NV_R(29, R(29) + 4);
        NV_R(28, R(28) + 1);
    }
    LFS(2, R(27) + 0);
    R(11) = sp + 32;
    LFS(1, R(27) + 4);
    LFS(0, R(27) + 8);
    STFS(R(26) + AC_POS_X, 2);
    STFS(R(26) + AC_POS_Y, 1);
    STFS(R(26) + AC_POS_Z, 0);
}

/* 0x8085C580: not read further (by use): calls search__7fBase_cFUi, clbm_5bf60; fields + 916 */
static void clbm_5c580(GM_CTX) {
    I2_FN(0x8085C580u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(27, R(3));
    NV_R(29, 0);
    NV_R(30, R(27));
    NV_R(31, 0x809A0000u);
    for (;;) {
        R(0) = gm_u32(R(27) + 916);
        if (CMPS(R(29), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = gm_u32(R(30) + 920);
        BL(0x8085C5B0u, hle_search__7fBase_cFUi);
        if (CMPS(R(3), 0) != 0) {
            NV_R(28, R(3));
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x8085C5CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = R(31) - 21972;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x8085C5E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(28);
                BL(0x8085C5F0u, hle_fn_2_EE7B0);
            }
        }
        NV_R(30, R(30) + 4);
        NV_R(29, R(29) + 1);
    }
    R(11) = sp + 32;
}

/* 0x8085C620: probably a sound at a position (startSound / holdSound); calls search__7fBase_cFUi, cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul; fields + 916 (by use) */
static void clbm_playSound_c620(GM_CTX) {
    I2_FN(0x8085C620u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(30, R(26));
    NV_R(29, 0);
    NV_R(31, 0x809A0000u);
    for (;;) {
        R(0) = gm_u32(R(26) + 916);
        if (CMPS(R(29), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = gm_u32(R(30) + 920);
        BL(0x8085C654u, hle_search__7fBase_cFUi);
        if (CMPS(R(3), 0) != 0) {
            gm_set_u8(R(3) + 840, (uint8_t)R(27));
            NV_R(28, R(3));
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x8085C674u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = R(31) - 21972;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x8085C688u; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(28) + 96);
                R(3) = R(28);
                R(12) = gm_u32(R(12) + 284);
                ctx->ctr = R(12);
                { ctx->lr = 0x8085C6A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
        NV_R(30, R(30) + 4);
        NV_R(29, R(29) + 1);
    }
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(26) + AC_POS_X;
    BL(0x8085C6CCu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 1410;
    R(6) = 0;
    BL(0x8085C6E0u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(11) = sp + 48;
}

/* 0x8085C700: daLudwigFire_c::dtor (vtable 0x8096BE70 + 0x48) */
static void clbm_dtor(GM_CTX) {
    I2_FN(0x8085C700u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8085C72Cu, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8085C73Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8085C760: not read further (by use): calls cleanup__Q23mEf13levelEffect_cFv, __dt__Q23EGG6EffectFv, __dt__Q23m3d11anmTexSrt_cFv, __dt__Q23m3d5mdl_cFv, __dt__16dHeapAllocator_cFv, __dt__13dActorState_cFv .. */
static void clbm_5c760(GM_CTX) {
    I2_FN(0x8085C760u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(31) = a_ + 0x5B0u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x8085C7A8u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x8085C7BCu, hle___dt__Q23EGG6EffectFv);
            }
        }
        { uint32_t a_ = R(29); R(31) = a_ + 0x488u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x8085C7D8u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x8085C7ECu, hle___dt__Q23EGG6EffectFv);
            }
        }
        R(3) = R(29) + 1076;
        R(4) = -1;
        BL(0x8085C7F8u, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(29) + 1008;
        R(4) = -1;
        BL(0x8085C804u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 976;
        R(4) = -1;
        BL(0x8085C810u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x8085C81Cu, __dt__13dActorState_cFv_800671B0);
    }
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x8085C82Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x8085C850: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void clbm_sinit(GM_CTX) {
    I2_FN(0x8085C850u);
    gptr sp = gm_frame_sp;
    R(12) = CLB_PROFILE;
    R(5) = R(12) + 600;
    R(4) = R(12) + 612;
    R(3) = R(12) + 624;
    NV_R(30, R(12) + 636);
    R(11) = gm_u32(R(12) + 600);
    R(10) = gm_u32(R(5) + 4);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(12) + 612);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(12) + 624);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 8, R(11));
    gm_set_u32(sp + 12, R(10));
    gm_set_u32(sp + 16, R(9));
    gm_set_u32(sp + 20, R(8));
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    gm_set_u32(sp + 36, R(4));
    gm_set_u32(sp + 40, R(0));
    BL(0x8085C8D0u, hle_fn_2_EF290);
    NV_R(29, 0x809A0000u);
    NV_R(28, R(3));
    R(4) = R(30);
    R(3) = R(29) - 14580;
    BL(0x8085C8E4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) - 14580;
    NV_R(30, gm_u32(sp + 32));
    NV_R(31, gm_u32(sp + 36));
    R(12) = gm_u32(sp + 40);
    R(6) = CLBM_DATA_C0F4;
    R(11) = gm_u32(sp + 20);
    R(10) = gm_u32(sp + 24);
    R(9) = gm_u32(sp + 28);
    R(4) = D_8085C9E0;
    R(8) = gm_u32(sp + 8);
    R(5) = CLBM_BSS_C700;
    R(7) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(3) + 12, R(30));
    gm_set_u32(R(3) + 16, R(31));
    gm_set_u32(R(3) + 20, R(12));
    gm_set_u32(R(3) + 24, R(11));
    gm_set_u32(R(3) + 28, R(10));
    gm_set_u32(R(3) + 32, R(9));
    gm_set_u32(R(3) + 36, R(8));
    gm_set_u32(R(3) + 40, R(7));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(29) - 14580, R(6));
    gm_set_u32(R(3) + 48, R(28));
    BL(0x8085C954u, __register_global_object_8076D820);
}

/* 0x8085CA40: not read further (by use): no calls */
static void clbm_5ca40(GM_CTX) {
    R(3) = CLBM_BSS_AA6C;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void o11_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=obj11) */
GM_HLE_INT (fn_2_E1120, A(0), LTR_SIZE) { ltr_build(GM_PASS); }
GM_HLE_VOID(fn_2_E1190, A(0), LTR_SIZE) { ltr_createModel_e940(GM_PASS); }
GM_HLE_INT (fn_2_E11E0, A(0), LTR_SIZE) { ltr_create(GM_PASS); }
GM_HLE_INT (fn_2_E1220, A(0), LTR_SIZE) { ltr_execute(GM_PASS); }
GM_HLE_INT (fn_2_E1230, A(0), LTR_SIZE) { ltr_draw(GM_PASS); }
GM_HLE_VOID(fn_2_E1240, A(0), LTR_SIZE) { ltr_initializeState_Search(GM_PASS); }
GM_HLE_VOID(fn_2_E1250, A(0), LTR_SIZE) { ltr_finalizeState_Search(GM_PASS); }
GM_HLE_VOID(fn_2_E1260, A(0), LTR_SIZE) { ltr_executeState_Search(GM_PASS); }
GM_HLE_VOID(fn_2_E1270, A(0), LTR_SIZE) { ltr_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_E1280, A(0), LTR_SIZE) { ltr_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_E1290, A(0), LTR_SIZE) { ltr_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_2_E12A0, A(0), LTR_SIZE) { ltr_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_E1320, A(0), LTR_SIZE) { ltr_sinit(GM_PASS); }
GM_HLE_INT (fn_2_E1660, A(0), WA_SIZE) { wa_build(GM_PASS); }
GM_HLE_INT (fn_2_E16B0, A(0), WA_SIZE) { wa_create(GM_PASS); }
GM_HLE_INT (fn_2_E1830, A(0), WA_SIZE) { wa_execute(GM_PASS); }
GM_HLE_INT (fn_2_E19A0, A(0), WA_SIZE) { wa_dtor(GM_PASS); }
GM_HLE_INT (fn_2_E1A00, A(0), WS_SIZE) { ws_build(GM_PASS); }
GM_HLE_INT (fn_2_E1AA0, A(0), WS_SIZE) { ws_create(GM_PASS); }
GM_HLE_INT (fn_2_E1C80, A(0), WS_SIZE) { ws_execute(GM_PASS); }
GM_HLE_INT (fn_2_E1DF0, A(0), WS_SIZE) { ws_draw(GM_PASS); }
GM_HLE_INT (fn_2_E1E20, A(0), WS_SIZE) { ws_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_E1E50, A(0), WS_SIZE) { ws_dtor(GM_PASS); }
GM_HLE_INT (fn_2_E1F00, A(0), LW_SIZE) { lw_build(GM_PASS); }
GM_HLE_INT (fn_2_E1F90, A(0), LW_SIZE) { lw_4f740(GM_PASS); }
GM_HLE_INT (fn_2_E1FE0, A(0), LW_SIZE) { lw_4f790(GM_PASS); }
GM_HLE_VOID(fn_2_E2060, A(0), LW_SIZE) { lw_create(GM_PASS); }
GM_HLE_INT (fn_2_E2150, A(0), LW_SIZE) { lw_execute(GM_PASS); }
GM_HLE_INT (fn_2_E21A0, A(0), LW_SIZE) { lw_draw(GM_PASS); }
GM_HLE_INT (fn_2_E21D0, A(0), LW_SIZE) { lw_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_E2200, A(0), LW_SIZE) { lw_createModel_f9b0(GM_PASS); }
GM_HLE_VOID(fn_2_E22C0, A(0), LW_SIZE) { lw_4fa70(GM_PASS); }
GM_HLE_INT (fn_2_E2310, A(0), LW_SIZE) { lw_4fac0(GM_PASS); }
GM_HLE_VOID(fn_2_E2340, A(0), LW_SIZE) { lw_4faf0(GM_PASS); }
GM_HLE_VOID(fn_2_E23F0, A(0), LW_SIZE) { lw_4fba0(GM_PASS); }
GM_HLE_VOID(fn_2_E2440, A(0), LW_SIZE) { lw_4fbf0(GM_PASS); }
GM_HLE_VOID(fn_2_E24B0, A(0), LW_SIZE) { lw_4fc60(GM_PASS); }
GM_HLE_VOID(fn_2_E2540, A(0), LW_SIZE) { lw_4fcf0(GM_PASS); }
GM_HLE_VOID(fn_2_E2590, A(0), LW_SIZE) { lw_4fd40(GM_PASS); }
GM_HLE_VOID(fn_2_E2680, A(0), LW_SIZE) { lw_4fe30(GM_PASS); }
GM_HLE_INT (fn_2_E26B0, A(0), LW_SIZE) { lw_4fe60(GM_PASS); }
GM_HLE_INT (fn_2_E2710, A(0), LW_SIZE) { lw_4fec0(GM_PASS); }
GM_HLE_INT (fn_2_E2770, A(0), LW_SIZE) { lw_4ff20(GM_PASS); }
GM_HLE_VOID(fn_2_E2830, A(0), LW_SIZE) { lw_4ffe0(GM_PASS); }
GM_HLE_INT (fn_2_E29F0, A(0), LW_SIZE) { lw_501a0(GM_PASS); }
GM_HLE_VOID(fn_2_E2AD0, A(0), LW_SIZE) { lw_50280(GM_PASS); }
GM_HLE_VOID(fn_2_E2B30, A(0), LW_SIZE) { lw_502e0(GM_PASS); }
GM_HLE_VOID(fn_2_E2B80, A(0), LW_SIZE) { lw_50330(GM_PASS); }
GM_HLE_VOID(fn_2_E2BD0, A(0), LW_SIZE) { lw_noop_50380(GM_PASS); }
GM_HLE_VOID(fn_2_E2BE0, A(0), LW_SIZE) { lw_calcModel_390(GM_PASS); }
GM_HLE_VOID(fn_2_E2CF0, A(0), LW_SIZE) { lw_504a0(GM_PASS); }
GM_HLE_VOID(fn_2_E2D20, A(0), LW_SIZE) { lw_504d0(GM_PASS); }
GM_HLE_VOID(fn_2_E2E30, A(0), LW_SIZE) { lw_initializeState_NoDisp(GM_PASS); }
GM_HLE_VOID(fn_2_E2E50, A(0), LW_SIZE) { lw_finalizeState_NoDisp(GM_PASS); }
GM_HLE_VOID(fn_2_E2E60, A(0), LW_SIZE) { lw_executeState_NoDisp(GM_PASS); }
GM_HLE_VOID(fn_2_E2EA0, A(0), LW_SIZE) { lw_noop_50650(GM_PASS); }
GM_HLE_VOID(fn_2_E2EB0, A(0), LW_SIZE) { lw_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_E2F60, A(0), LW_SIZE) { lw_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_E2F70, A(0), LW_SIZE) { lw_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_E3250, A(0), LW_SIZE) { lw_thunk_50a00(GM_PASS); }
GM_HLE_VOID(fn_2_E3260, A(0), LW_SIZE) { lw_50a10(GM_PASS); }
GM_HLE_VOID(fn_2_E3280, A(0), LW_SIZE) { lw_calcModel_a30(GM_PASS); }
GM_HLE_VOID(fn_2_E3360, A(0), LW_SIZE) { lw_createModel_b10(GM_PASS); }
GM_HLE_INT (fn_2_E3410, A(0), LW_SIZE) { lw_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_E3510, A(0), LW_SIZE) { lw_sinit(GM_PASS); }
GM_HLE_INT (fn_2_E3850, A(0), ELW_SIZE) { elw_build(GM_PASS); }
GM_HLE_VOID(fn_2_E3980, A(0), ELW_SIZE) { elw_create(GM_PASS); }
GM_HLE_INT (fn_2_E3A60, A(0), ELW_SIZE) { elw_execute(GM_PASS); }
GM_HLE_INT (fn_2_E3AC0, A(0), ELW_SIZE) { elw_draw(GM_PASS); }
GM_HLE_INT (fn_2_E3AF0, A(0), ELW_SIZE) { elw_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_E3B20, A(0), ELW_SIZE) { elw_thunk_512d0(GM_PASS); }
GM_HLE_VOID(fn_2_E3B30, A(0), ELW_SIZE) { elw_512e0(GM_PASS); }
GM_HLE_VOID(fn_2_E3BC0, A(0), ELW_SIZE) { elw_51370(GM_PASS); }
GM_HLE_VOID(fn_2_E3C60, A(0), ELW_SIZE) { elw_51410(GM_PASS); }
GM_HLE_VOID(fn_2_E3CC0, A(0), ELW_SIZE) { elw_calcModel_1470(GM_PASS); }
GM_HLE_VOID(fn_2_E3D90, A(0), ELW_SIZE) { elw_51540(GM_PASS); }
GM_HLE_VOID(fn_2_E3E50, A(0), ELW_SIZE) { elw_51600(GM_PASS); }
GM_HLE_VOID(fn_2_E3EA0, A(0), ELW_SIZE) { elw_createModel_1650(GM_PASS); }
GM_HLE_VOID(fn_2_E3FE0, A(0), ELW_SIZE) { elw_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_E3FF0, A(0), ELW_SIZE) { elw_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_E4000, A(0), ELW_SIZE) { elw_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_2_E4020, A(0), ELW_SIZE) { elw_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_E4100, A(0), ELW_SIZE) { elw_sinit(GM_PASS); }
GM_HLE_INT (fn_2_E4390, A(0), LZH_SIZE) { lzh_build(GM_PASS); }
GM_HLE_VOID(fn_2_E4420, A(0), LZH_SIZE) { lzh_createModel_1bd0(GM_PASS); }
GM_HLE_INT (fn_2_E44D0, A(0), LZH_SIZE) { lzh_draw(GM_PASS); }
GM_HLE_INT (fn_2_E4550, A(0), LZH_SIZE) { lzh_51d00(GM_PASS); }
GM_HLE_INT (fn_2_E45C0, A(0), LZH_SIZE) { lzh_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_E4660, A(0), LZH_SIZE) { lzh_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_E4700, A(0), LZH_SIZE) { lzh_51eb0(GM_PASS); }
GM_HLE_INT (fn_2_E4720, A(0), LZKK_SIZE) { lzkk_build(GM_PASS); }
GM_HLE_VOID(fn_2_E47B0, A(0), LZKK_SIZE) { lzkk_createModel_1f60(GM_PASS); }
GM_HLE_INT (fn_2_E4860, A(0), LZKK_SIZE) { lzkk_draw(GM_PASS); }
GM_HLE_INT (fn_2_E48E0, A(0), LZKK_SIZE) { lzkk_52090(GM_PASS); }
GM_HLE_INT (fn_2_E4950, A(0), LZKK_SIZE) { lzkk_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_E49F0, A(0), LZKK_SIZE) { lzkk_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_E4A70, A(0), LZKK_SIZE) { lzkk_52220(GM_PASS); }
GM_HLE_INT (fn_2_E4A90, A(0), LZK_SIZE) { lzk_build(GM_PASS); }
GM_HLE_VOID(fn_2_E4BA0, A(0), LZK_SIZE) { lzk_52350(GM_PASS); }
GM_HLE_VOID(fn_2_E4BE4, A(0), LZK_SIZE) { lzk_noop_52394(GM_PASS); }
GM_HLE_VOID(fn_2_E4BF0, A(0), LZK_SIZE) { lzk_523a0(GM_PASS); }
GM_HLE_VOID(fn_2_E4C34, A(0), LZK_SIZE) { lzk_noop_523e4(GM_PASS); }
GM_HLE_INT (fn_2_E4C40, A(0), LZK_SIZE) { lzk_523f0(GM_PASS); }
GM_HLE_INT (fn_2_E4C60, A(0), LZK_SIZE) { lzk_52410(GM_PASS); }
GM_HLE_VOID(fn_2_E4C80, A(0), LZK_SIZE) { lzk_createModel_2430(GM_PASS); }
GM_HLE_VOID(fn_2_E4D70, A(0), LZK_SIZE) { lzk_setAnim_2520(GM_PASS); }
GM_HLE_VOID(fn_2_E4DF0, A(0), LZK_SIZE) { lzk_525a0(GM_PASS); }
GM_HLE_VOID(fn_2_E4E0C, A(0), LZK_SIZE) { lzk_noop_525bc(GM_PASS); }
GM_HLE_VOID(fn_2_E4E10, A(0), LZK_SIZE) { lzk_525c0(GM_PASS); }
GM_HLE_VOID(fn_2_E5180, A(0), LZK_SIZE) { lzk_52930(GM_PASS); }
GM_HLE_VOID(fn_2_E51B0, A(0), LZK_SIZE) { lzk_52960(GM_PASS); }
GM_HLE_VOID(fn_2_E51E0, A(0), LZK_SIZE) { lzk_52990(GM_PASS); }
GM_HLE_INT (fn_2_E5250, A(0), LZK_SIZE) { lzk_create(GM_PASS); }
GM_HLE_INT (fn_2_E5400, A(0), LZK_SIZE) { lzk_execute(GM_PASS); }
GM_HLE_INT (fn_2_E5460, A(0), LZK_SIZE) { lzk_draw(GM_PASS); }
GM_HLE_INT (fn_2_E54E0, A(0), LZK_SIZE) { lzk_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_E5510, A(0), LZK_SIZE) { lzk_initializeState_Still(GM_PASS); }
GM_HLE_VOID(fn_2_E5520, A(0), LZK_SIZE) { lzk_finalizeState_Still(GM_PASS); }
GM_HLE_VOID(fn_2_E5530, A(0), LZK_SIZE) { lzk_executeState_Still(GM_PASS); }
GM_HLE_VOID(fn_2_E5540, A(0), LZK_SIZE) { lzk_initializeState_MoveNormal(GM_PASS); }
GM_HLE_VOID(fn_2_E5550, A(0), LZK_SIZE) { lzk_finalizeState_MoveNormal(GM_PASS); }
GM_HLE_VOID(fn_2_E5560, A(0), LZK_SIZE) { lzk_executeState_MoveNormal(GM_PASS); }
GM_HLE_INT (fn_2_E55B0, A(0), LZK_SIZE) { lzk_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_E5660, A(0), LZK_SIZE) { lzk_sinit(GM_PASS); }
GM_HLE_INT (fn_2_E59A0, A(0), LZS_SIZE) { lzs_build(GM_PASS); }
GM_HLE_VOID(fn_2_E5A30, A(0), LZS_SIZE) { lzs_531e0(GM_PASS); }
GM_HLE_VOID(fn_2_E5A80, A(0), LZS_SIZE) { lzs_noop_53230(GM_PASS); }
GM_HLE_VOID(fn_2_E5A90, A(0), LZS_SIZE) { lzs_53240(GM_PASS); }
GM_HLE_VOID(fn_2_E5AE0, A(0), LZS_SIZE) { lzs_noop_53290(GM_PASS); }
GM_HLE_VOID(fn_2_E5AF0, A(0), LZS_SIZE) { lzs_532a0(GM_PASS); }
GM_HLE_VOID(fn_2_E5B7C, A(0), LZS_SIZE) { lzs_noop_5332c(GM_PASS); }
GM_HLE_INT (fn_2_E5B80, A(0), LZS_SIZE) { lzs_53330(GM_PASS); }
GM_HLE_INT (fn_2_E5BB0, A(0), LZS_SIZE) { lzs_53360(GM_PASS); }
GM_HLE_INT (fn_2_E5BE0, A(0), LZS_SIZE) { lzs_53390(GM_PASS); }
GM_HLE_INT (fn_2_E5C40, A(0), LZS_SIZE) { lzs_533f0(GM_PASS); }
GM_HLE_VOID(fn_2_E5CA0, A(0), LZS_SIZE) { lzs_53450(GM_PASS); }
GM_HLE_VOID(fn_2_E5CD0, A(0), LZS_SIZE) { lzs_createModel_3480(GM_PASS); }
GM_HLE_VOID(fn_2_E5E10, A(0), LZS_SIZE) { lzs_calcModel_35c0(GM_PASS); }
GM_HLE_VOID(fn_2_E5EA0, A(0), LZS_SIZE) { lzs_53650(GM_PASS); }
GM_HLE_VOID(fn_2_E5EC0, A(0), LZS_SIZE) { lzs_53670(GM_PASS); }
GM_HLE_VOID(fn_2_E5FB0, A(0), LZS_SIZE) { lzs_53760(GM_PASS); }
GM_HLE_INT (fn_2_E6050, A(0), LZS_SIZE) { lzs_create(GM_PASS); }
GM_HLE_INT (fn_2_E61A0, A(0), LZS_SIZE) { lzs_execute(GM_PASS); }
GM_HLE_INT (fn_2_E6210, A(0), LZS_SIZE) { lzs_draw(GM_PASS); }
GM_HLE_INT (fn_2_E6240, A(0), LZS_SIZE) { lzs_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_E6280, A(0), LZS_SIZE) { lzs_ActorDrawCullCheck(GM_PASS); }
GM_HLE_VOID(fn_2_E62EC, A(0), LZS_SIZE) { lzs_noop_53a9c(GM_PASS); }
GM_HLE_VOID(fn_2_E62F0, A(0), LZS_SIZE) { lzs_initializeState_Searchparent(GM_PASS); }
GM_HLE_VOID(fn_2_E6310, A(0), LZS_SIZE) { lzs_noop_53ac0(GM_PASS); }
GM_HLE_VOID(fn_2_E6320, A(0), LZS_SIZE) { lzs_finalizeState_Searchparent(GM_PASS); }
GM_HLE_VOID(fn_2_E6330, A(0), LZS_SIZE) { lzs_executeState_Searchparent(GM_PASS); }
GM_HLE_VOID(fn_2_E63B0, A(0), LZS_SIZE) { lzs_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_E6400, A(0), LZS_SIZE) { lzs_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_E6410, A(0), LZS_SIZE) { lzs_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_E6520, A(0), LZS_SIZE) { lzs_initializeState_Vanish(GM_PASS); }
GM_HLE_VOID(fn_2_E6570, A(0), LZS_SIZE) { lzs_finalizeState_Vanish(GM_PASS); }
GM_HLE_VOID(fn_2_E6580, A(0), LZS_SIZE) { lzs_executeState_Vanish(GM_PASS); }
GM_HLE_INT (fn_2_E6660, A(0), LZS_SIZE) { lzs_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_E66F0, A(0), LZS_SIZE) { lzs_sinit(GM_PASS); }
GM_HLE_INT (fn_2_E6AF0, A(0), LZSY_SIZE) { lzsy_build(GM_PASS); }
GM_HLE_VOID(fn_2_E6BD0, A(0), LZSY_SIZE) { lzsy_54380(GM_PASS); }
GM_HLE_VOID(fn_2_E6C20, A(0), LZSY_SIZE) { lzsy_noop_543d0(GM_PASS); }
GM_HLE_VOID(fn_2_E6C30, A(0), LZSY_SIZE) { lzsy_543e0(GM_PASS); }
GM_HLE_VOID(fn_2_E6C80, A(0), LZSY_SIZE) { lzsy_noop_54430(GM_PASS); }
GM_HLE_VOID(fn_2_E6C90, A(0), LZSY_SIZE) { lzsy_54440(GM_PASS); }
GM_HLE_VOID(fn_2_E6D1C, A(0), LZSY_SIZE) { lzsy_noop_544cc(GM_PASS); }
GM_HLE_INT (fn_2_E6D20, A(0), LZSY_SIZE) { lzsy_544d0(GM_PASS); }
GM_HLE_INT (fn_2_E6D50, A(0), LZSY_SIZE) { lzsy_54500(GM_PASS); }
GM_HLE_INT (fn_2_E6D80, A(0), LZSY_SIZE) { lzsy_54530(GM_PASS); }
GM_HLE_VOID(fn_2_E6DE0, A(0), LZSY_SIZE) { lzsy_createModel_4590(GM_PASS); }
GM_HLE_VOID(fn_2_E6E90, A(0), LZSY_SIZE) { lzsy_54640(GM_PASS); }
GM_HLE_VOID(fn_2_E6EC0, A(0), LZSY_SIZE) { lzsy_54670(GM_PASS); }
GM_HLE_VOID(fn_2_E6EF0, A(0), LZSY_SIZE) { lzsy_546a0(GM_PASS); }
GM_HLE_INT (fn_2_E6F60, A(0), LZSY_SIZE) { lzsy_create(GM_PASS); }
GM_HLE_INT (fn_2_E71D0, A(0), LZSY_SIZE) { lzsy_execute(GM_PASS); }
GM_HLE_INT (fn_2_E7230, A(0), LZSY_SIZE) { lzsy_draw(GM_PASS); }
GM_HLE_INT (fn_2_E72B0, A(0), LZSY_SIZE) { lzsy_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_E72E0, A(0), LZSY_SIZE) { lzsy_initializeState_Still(GM_PASS); }
GM_HLE_VOID(fn_2_E72F0, A(0), LZSY_SIZE) { lzsy_finalizeState_Still(GM_PASS); }
GM_HLE_VOID(fn_2_E7300, A(0), LZSY_SIZE) { lzsy_executeState_Still(GM_PASS); }
GM_HLE_VOID(fn_2_E7310, A(0), LZSY_SIZE) { lzsy_initializeState_MoveNormal(GM_PASS); }
GM_HLE_VOID(fn_2_E7320, A(0), LZSY_SIZE) { lzsy_finalizeState_MoveNormal(GM_PASS); }
GM_HLE_VOID(fn_2_E7330, A(0), LZSY_SIZE) { lzsy_executeState_MoveNormal(GM_PASS); }
GM_HLE_INT (fn_2_E7370, A(0), LZSY_SIZE) { lzsy_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_E7410, A(0), LZSY_SIZE) { lzsy_sinit(GM_PASS); }
GM_HLE_INT (fn_2_E7750, A(0), LI_SIZE) { li_build(GM_PASS); }
GM_HLE_VOID(fn_2_E77E0, A(0), LI_SIZE) { li_createModel_4f90(GM_PASS); }
GM_HLE_INT (fn_2_E7890, A(0), LI_SIZE) { li_draw(GM_PASS); }
GM_HLE_INT (fn_2_E7910, A(0), LI_SIZE) { li_550c0(GM_PASS); }
GM_HLE_INT (fn_2_E7980, A(0), LI_SIZE) { li_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_E7A20, A(0), LI_SIZE) { li_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_E7B20, A(0), LI_SIZE) { li_552d0(GM_PASS); }
GM_HLE_INT (fn_2_E7B40, A(0), LB_SIZE) { lb_build(GM_PASS); }
GM_HLE_INT (fn_2_E7BE0, A(0), LB_SIZE) { lb_create(GM_PASS); }
GM_HLE_INT (fn_2_E7D10, A(0), LB_SIZE) { lb_execute(GM_PASS); }
GM_HLE_INT (fn_2_E7D90, A(0), LB_SIZE) { lb_preDraw(GM_PASS); }
GM_HLE_INT (fn_2_E7DD0, A(0), LB_SIZE) { lb_draw(GM_PASS); }
GM_HLE_INT (fn_2_E7E00, A(0), LB_SIZE) { lb_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_E7E30, A(0), LB_SIZE) { lb_555e0(GM_PASS); }
GM_HLE_VOID(fn_2_E7ED0, A(0), LB_SIZE) { lb_calcModel_5680(GM_PASS); }
GM_HLE_VOID(fn_2_E8020, A(0), LB_SIZE) { lb_createModel_57d0(GM_PASS); }
GM_HLE_VOID(fn_2_E80D0, A(0), LB_SIZE) { lb_55880(GM_PASS); }
GM_HLE_VOID(fn_2_E8140, A(0), LB_SIZE) { lb_mvtB27C_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_E8220, A(0), LB_SIZE) { lb_mvtB27C_C(GM_PASS); }
GM_HLE_VOID(fn_2_E8340, A(0), LB_SIZE) { lb_mvtB27C_10(GM_PASS); }
GM_HLE_VOID(fn_2_E8370, A(0), LB_SIZE) { lb_55b20(GM_PASS); }
GM_HLE_VOID(fn_2_E84E0, A(0), LB_SIZE) { lb_block_hit_init(GM_PASS); }
GM_HLE_VOID(fn_2_E8570, A(0), LB_SIZE) { lb_setDeathInfo_Quake(GM_PASS); }
GM_HLE_VOID(fn_2_E8610, A(0), LB_SIZE) { lb_setEatTongue(GM_PASS); }
GM_HLE_INT (fn_2_E8660, A(0), LB_SIZE) { lb_isSpinLiftUpEnable(GM_PASS); }
GM_HLE_VOID(fn_2_E86B0, A(0), LB_SIZE) { lb_setSpinLiftUpActor(GM_PASS); }
GM_HLE_VOID(fn_2_E8720, A(0), LB_SIZE) { lb_55ed0(GM_PASS); }
GM_HLE_VOID(fn_2_E8790, A(0), LB_SIZE) { lb_setWaterSpeed(GM_PASS); }
GM_HLE_VOID(fn_2_E8870, A(0), LB_SIZE) { lb_56020(GM_PASS); }
GM_HLE_VOID(fn_2_E8880, A(0), LB_SIZE) { lb_56030(GM_PASS); }
GM_HLE_VOID(fn_2_E8910, A(0), LB_SIZE) { lb_560c0(GM_PASS); }
GM_HLE_VOID(fn_2_E8AD0, A(0), LB_SIZE) { lb_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_E8B10, A(0), LB_SIZE) { lb_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_E8B20, A(0), LB_SIZE) { lb_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_E8CC0, A(0), LB_SIZE) { lb_initializeState_Carry(GM_PASS); }
GM_HLE_VOID(fn_2_E8D10, A(0), LB_SIZE) { lb_finalizeState_Carry(GM_PASS); }
GM_HLE_VOID(fn_2_E8D60, A(0), LB_SIZE) { lb_executeState_Carry(GM_PASS); }
GM_HLE_VOID(fn_2_E8EB0, A(0), LB_SIZE) { lb_initializeState_Throw(GM_PASS); }
GM_HLE_VOID(fn_2_E8F80, A(0), LB_SIZE) { lb_finalizeState_Throw(GM_PASS); }
GM_HLE_VOID(fn_2_E8FC0, A(0), LB_SIZE) { lb_executeState_Throw(GM_PASS); }
GM_HLE_VOID(fn_2_E9130, A(0), LB_SIZE) { lb_initializeState_Down(GM_PASS); }
GM_HLE_VOID(fn_2_E91B0, A(0), LB_SIZE) { lb_finalizeState_Down(GM_PASS); }
GM_HLE_VOID(fn_2_E91C0, A(0), LB_SIZE) { lb_executeState_Down(GM_PASS); }
GM_HLE_VOID(fn_2_E91D0, A(0), LB_SIZE) { lb_initializeState_EatOut(GM_PASS); }
GM_HLE_VOID(fn_2_E9440, A(0), LB_SIZE) { lb_finalizeState_EatOut(GM_PASS); }
GM_HLE_VOID(fn_2_E9450, A(0), LB_SIZE) { lb_executeState_EatOut(GM_PASS); }
GM_HLE_INT (fn_2_E9460, A(0), LB_SIZE) { lb_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_E94F0, A(0), LB_SIZE) { lb_sinit(GM_PASS); }
GM_HLE_INT (fn_2_E9A00, A(0), LB_SIZE) { lb_571b0(GM_PASS); }
GM_HLE_INT (fn_2_E9CF0, A(0), LKB_SIZE) { lkb_build(GM_PASS); }
GM_HLE_VOID(fn_2_E9D70, A(0), LKB_SIZE) { lkb_createModel_7520(GM_PASS); }
GM_HLE_INT (fn_2_E9E20, A(0), LKB_SIZE) { lkb_575d0(GM_PASS); }
GM_HLE_INT (fn_2_E9F10, A(0), LKB_SIZE) { lkb_576c0(GM_PASS); }
GM_HLE_INT (fn_2_E9FD0, A(0), LKB_SIZE) { lkb_57780(GM_PASS); }
GM_HLE_INT (fn_2_E9FF0, A(0), LKB_SIZE) { lkb_create(GM_PASS); }
GM_HLE_INT (fn_2_EA1A0, A(0), LKB_SIZE) { o11_selftest(GM_PASS); lkb_execute(GM_PASS); }
GM_HLE_INT (fn_2_EA210, A(0), LKB_SIZE) { lkb_draw(GM_PASS); }
GM_HLE_INT (fn_2_EA2A0, A(0), LKB_SIZE) { lkb_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_EA2D0, A(0), LKB_SIZE) { lkb_initializeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_2_EA2E0, A(0), LKB_SIZE) { lkb_finalizeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_2_EA2F0, A(0), LKB_SIZE) { lkb_executeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_2_EA3A0, A(0), LKB_SIZE) { lkb_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_EA3B0, A(0), LKB_SIZE) { lkb_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_EA3C0, A(0), LKB_SIZE) { lkb_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_EA430, A(0), LKB_SIZE) { lkb_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_EA490, A(0), LKB_SIZE) { lkb_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_EA4A0, A(0), LKB_SIZE) { lkb_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_2_EA500, A(0), LKB_SIZE) { lkb_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_EA600, A(0), LKB_SIZE) { lkb_sinit(GM_PASS); }
GM_HLE_INT (fn_2_EAA00, A(0), LSL_SIZE) { lsl_build(GM_PASS); }
GM_HLE_VOID(fn_2_EAAD0, A(0), LSL_SIZE) { lsl_58280(GM_PASS); }
GM_HLE_VOID(fn_2_EAB20, A(0), LSL_SIZE) { lsl_582d0(GM_PASS); }
GM_HLE_VOID(fn_2_EAB70, A(0), LSL_SIZE) { lsl_58320(GM_PASS); }
GM_HLE_VOID(fn_2_EAB90, A(0), LSL_SIZE) { lsl_58340(GM_PASS); }
GM_HLE_VOID(fn_2_EAC80, A(0), LSL_SIZE) { lsl_createModel_8430(GM_PASS); }
GM_HLE_INT (fn_2_EAD30, A(0), LSL_SIZE) { lsl_584e0(GM_PASS); }
GM_HLE_VOID(fn_2_EAE60, A(0), LSL_SIZE) { lsl_58610(GM_PASS); }
GM_HLE_VOID(fn_2_EAEF0, A(0), LSL_SIZE) { lsl_586a0(GM_PASS); }
GM_HLE_VOID(fn_2_EAF40, A(0), LSL_SIZE) { lsl_586f0(GM_PASS); }
GM_HLE_VOID(fn_2_EAFC0, A(0), LSL_SIZE) { lsl_58770(GM_PASS); }
GM_HLE_INT (fn_2_EB020, A(0), LSL_SIZE) { lsl_create(GM_PASS); }
GM_HLE_INT (fn_2_EB230, A(0), LSL_SIZE) { lsl_execute(GM_PASS); }
GM_HLE_INT (fn_2_EB2E0, A(0), LSL_SIZE) { lsl_draw(GM_PASS); }
GM_HLE_INT (fn_2_EB3B0, A(0), LSL_SIZE) { lsl_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_EB400, A(0), LSL_SIZE) { lsl_initializeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_2_EB410, A(0), LSL_SIZE) { lsl_finalizeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_2_EB420, A(0), LSL_SIZE) { lsl_executeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_2_EB4C0, A(0), LSL_SIZE) { lsl_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_EB4D0, A(0), LSL_SIZE) { lsl_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_EB4E0, A(0), LSL_SIZE) { lsl_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_EB570, A(0), LSL_SIZE) { lsl_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_EB580, A(0), LSL_SIZE) { lsl_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_EB590, A(0), LSL_SIZE) { lsl_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_2_EB760, A(0), LSL_SIZE) { lsl_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_EB8A0, A(0), LSL_SIZE) { lsl_sinit(GM_PASS); }
GM_HLE_INT (fn_2_EBCA0, A(0), LT_SIZE) { lt_build(GM_PASS); }
GM_HLE_VOID(fn_2_EBDF0, A(0), LT_SIZE) { lt_595a0(GM_PASS); }
GM_HLE_INT (fn_2_EBE70, A(0), LT_SIZE) { lt_59620(GM_PASS); }
GM_HLE_VOID(fn_2_EBF60, A(0), LT_SIZE) { lt_59710(GM_PASS); }
GM_HLE_VOID(fn_2_EBFB0, A(0), LT_SIZE) { lt_setAnim_9760(GM_PASS); }
GM_HLE_VOID(fn_2_EC050, A(0), LT_SIZE) { lt_mvtBCB0_C(GM_PASS); }
GM_HLE_VOID(fn_2_EC06C, A(0), LT_SIZE) { lt_noop_5981c(GM_PASS); }
GM_HLE_VOID(fn_2_EC070, A(0), LT_SIZE) { lt_mvtBCB0_10(GM_PASS); }
GM_HLE_VOID(fn_2_EC190, A(0), LT_SIZE) { lt_59940(GM_PASS); }
GM_HLE_VOID(fn_2_EC260, A(0), LT_SIZE) { lt_59a10(GM_PASS); }
GM_HLE_VOID(fn_2_EC300, A(0), LT_SIZE) { lt_59ab0(GM_PASS); }
GM_HLE_VOID(fn_2_EC380, A(0), LT_SIZE) { lt_59b30(GM_PASS); }
GM_HLE_VOID(fn_2_EC440, A(0), LT_SIZE) { lt_calcModel_9bf0(GM_PASS); }
GM_HLE_VOID(fn_2_EC4D0, A(0), LT_SIZE) { lt_59c80(GM_PASS); }
GM_HLE_VOID(fn_2_EC5B0, A(0), LT_SIZE) { lt_59d60(GM_PASS); }
GM_HLE_VOID(fn_2_EC660, A(0), LT_SIZE) { lt_59e10(GM_PASS); }
GM_HLE_VOID(fn_2_EC710, A(0), LT_SIZE) { lt_setAnim_9ec0(GM_PASS); }
GM_HLE_VOID(fn_2_EC790, A(0), LT_SIZE) { lt_playSound_9f40(GM_PASS); }
GM_HLE_VOID(fn_2_EC810, A(0), LT_SIZE) { lt_59fc0(GM_PASS); }
GM_HLE_VOID(fn_2_EC930, A(0), LT_SIZE) { lt_mvtBCD8_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_ECA30, A(0), LT_SIZE) { lt_mvtBCD8_C(GM_PASS); }
GM_HLE_VOID(fn_2_ECAA0, A(0), LT_SIZE) { lt_mvtBCD8_10(GM_PASS); }
GM_HLE_VOID(fn_2_ECD90, A(0), LT_SIZE) { lt_mvtBCC4_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_ECE40, A(0), LT_SIZE) { lt_mvtBCB0_dtor(GM_PASS); }
GM_HLE_INT (fn_2_ECEF0, A(0), LT_SIZE) { lt_5a6a0(GM_PASS); }
GM_HLE_INT (fn_2_ECF60, A(0), LT_SIZE) { lt_5a710(GM_PASS); }
GM_HLE_VOID(fn_2_ECFD0, A(0), LT_SIZE) { lt_5a780(GM_PASS); }
GM_HLE_INT (fn_2_ED040, A(0), LT_SIZE) { lt_5a7f0(GM_PASS); }
GM_HLE_VOID(fn_2_ED140, A(0), LT_SIZE) { lt_5a8f0(GM_PASS); }
GM_HLE_INT (fn_2_ED1F0, A(0), LT_SIZE) { lt_5a9a0(GM_PASS); }
GM_HLE_VOID(fn_2_ED220, A(0), LT_SIZE) { lt_5a9d0(GM_PASS); }
GM_HLE_VOID(fn_2_ED340, A(0), LT_SIZE) { lt_5aaf0(GM_PASS); }
GM_HLE_VOID(fn_2_ED390, A(0), LT_SIZE) { lt_5ab40(GM_PASS); }
GM_HLE_VOID(fn_2_ED3C0, A(0), LT_SIZE) { lt_5ab70(GM_PASS); }
GM_HLE_VOID(fn_2_ED4B0, A(0), LT_SIZE) { lt_create(GM_PASS); }
GM_HLE_VOID(fn_2_ED880, A(0), LT_SIZE) { lt_execute(GM_PASS); }
GM_HLE_INT (fn_2_EDAC0, A(0), LT_SIZE) { lt_draw(GM_PASS); }
GM_HLE_INT (fn_2_EDB10, A(0), LT_SIZE) { lt_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_EDB90, A(0), LT_SIZE) { lt_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_EDBA0, A(0), LT_SIZE) { lt_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_EDBB0, A(0), LT_SIZE) { lt_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_EDC10, A(0), LT_SIZE) { lt_initializeState_Search(GM_PASS); }
GM_HLE_VOID(fn_2_EDC20, A(0), LT_SIZE) { lt_finalizeState_Search(GM_PASS); }
GM_HLE_VOID(fn_2_EDC30, A(0), LT_SIZE) { lt_executeState_Search(GM_PASS); }
GM_HLE_VOID(fn_2_EDC40, A(0), LT_SIZE) { lt_initializeState_WaitParent(GM_PASS); }
GM_HLE_VOID(fn_2_EDC50, A(0), LT_SIZE) { lt_finalizeState_WaitParent(GM_PASS); }
GM_HLE_VOID(fn_2_EDC60, A(0), LT_SIZE) { lt_executeState_WaitParent(GM_PASS); }
GM_HLE_VOID(fn_2_EDCF0, A(0), LT_SIZE) { lt_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_EDD40, A(0), LT_SIZE) { lt_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_2_EDD50, A(0), LT_SIZE) { lt_executeState_Move(GM_PASS); }
GM_HLE_INT (fn_2_EDE90, A(0), LT_SIZE) { lt_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_EE050, A(0), LT_SIZE) { lt_sinit(GM_PASS); }
GM_HLE_INT (fn_2_EE510, A(0), CLB_SIZE) { clb_build(GM_PASS); }
GM_HLE_VOID(fn_2_EE620, A(0), CLBM_SIZE) { clbm_build(GM_PASS); }
GM_HLE_VOID(fn_2_EE650, A(0), CLBM_SIZE) { clbm_stateIfBF48_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_EE660, A(0), CLBM_SIZE) { clbm_thunk_5be10(GM_PASS); }
GM_HLE_VOID(fn_2_EE670, A(0), CLBM_SIZE) { clbm_5be20(GM_PASS); }
GM_HLE_VOID(fn_2_EE7B0, A(0), CLBM_SIZE) { clbm_5bf60(GM_PASS); }
GM_HLE_VOID(fn_2_EE7D0, A(0), CLBM_SIZE) { clbm_5bf80(GM_PASS); }
GM_HLE_VOID(fn_2_EE820, A(0), CLBM_SIZE) { clbm_5bfd0(GM_PASS); }
GM_HLE_VOID(fn_2_EE840, A(0), CLBM_SIZE) { clbm_5bff0(GM_PASS); }
GM_HLE_VOID(fn_2_EE8A0, A(0), CLBM_SIZE) { clbm_noop_5c050(GM_PASS); }
GM_HLE_VOID(fn_2_EE8B0, A(0), CLBM_SIZE) { clbm_5c060(GM_PASS); }
GM_HLE_VOID(fn_2_EEAA0, A(0), CLBM_SIZE) { clbm_ctor(GM_PASS); }
GM_HLE_INT (fn_2_EEB10, A(0), CLBM_SIZE) { clbm_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_EEB80, A(0), CLBM_SIZE) { clbm_5c330(GM_PASS); }
GM_HLE_VOID(fn_2_EED00, A(0), CLBM_SIZE) { clbm_5c4b0(GM_PASS); }
GM_HLE_VOID(fn_2_EEDD0, A(0), CLBM_SIZE) { clbm_5c580(GM_PASS); }
GM_HLE_VOID(fn_2_EEE70, A(0), CLBM_SIZE) { clbm_playSound_c620(GM_PASS); }
GM_HLE_INT (fn_2_EEF50, A(0), CLBM_SIZE) { clbm_dtor(GM_PASS); }
GM_HLE_INT (fn_2_EEFB0, A(0), CLBM_SIZE) { clbm_5c760(GM_PASS); }
GM_HLE_VOID(fn_2_EF0A0, A(0), CLBM_SIZE) { clbm_sinit(GM_PASS); }
GM_HLE_INT (fn_2_EF290, A(0), CLBM_SIZE) { clbm_5ca40(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=obj11)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included -, no loops, no stores to fixed addresses: the empty ones, most states' initializes and
   finalizes, the dActor_c virtuals' copies and the classes' small getters and setters) over a
   scratch object whose words are small numbers or pointers into the scratch (the low 128 KB,
   where a small number used as a pointer lands, compared and put back too); run once from its class's execute (the final plan's run, HANDOFF_obj-11.md).
   Not here: what needs the models, the sounds, the background, the players and the state
   machines. */
#define O11_SCRATCH          0x80380000u
#define O11_SCRATCH_LEN      0x2000
#define O11_S_PTR            (O11_SCRATCH + 0x1FF0)
#define O11_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define O11_LOWMEM           0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define O11_LOWMEM_LEN       0x20000
static const gm_test_t o11_tests[] = {
    GM_TEST(fn_2_E1220, 0, ""), GM_TEST(fn_2_E1230, 0, ""), GM_TEST(fn_2_E1240, 0, ""), GM_TEST(fn_2_E1250, 0, ""),
    GM_TEST(fn_2_E1260, 0, ""), GM_TEST(fn_2_E1270, 0, ""), GM_TEST(fn_2_E1280, 0, ""), GM_TEST(fn_2_E1290, 0, ""),
    GM_TEST(fn_2_E26B0, 0, "i"), GM_TEST(fn_2_E2710, 0, "P"), GM_TEST(fn_2_E2BD0, 0, ""), GM_TEST(fn_2_E2E50, 0, ""),
    GM_TEST(fn_2_E2EA0, 0, ""), GM_TEST(fn_2_E2F60, 0, ""), GM_TEST(fn_2_E3260, 0, "P"), GM_TEST(fn_2_E3FF0, 0, ""),
    GM_TEST(fn_2_E4BE4, 0, ""), GM_TEST(fn_2_E4C34, 0, ""), GM_TEST(fn_2_E4C40, 0, "i"), GM_TEST(fn_2_E4C60, 0, "i"),
    GM_TEST(fn_2_E4E0C, 0, ""), GM_TEST(fn_2_E5180, 0, ""), GM_TEST(fn_2_E51B0, 0, ""), GM_TEST(fn_2_E5510, 0, ""),
    GM_TEST(fn_2_E5520, 0, ""), GM_TEST(fn_2_E5530, 0, ""), GM_TEST(fn_2_E5550, 0, ""), GM_TEST(fn_2_E5A80, 0, ""),
    GM_TEST(fn_2_E5AE0, 0, ""), GM_TEST(fn_2_E5B7C, 0, ""), GM_TEST(fn_2_E5B80, 0, "i"), GM_TEST(fn_2_E5BB0, 0, "i"),
    GM_TEST(fn_2_E5BE0, 0, "ii"), GM_TEST(fn_2_E5CA0, 0, "Pi"), GM_TEST(fn_2_E5EA0, 0, "i"), GM_TEST(fn_2_E62EC, 0, ""),
    GM_TEST(fn_2_E62F0, 0, "iP"), GM_TEST(fn_2_E6310, 0, ""), GM_TEST(fn_2_E6320, 0, ""), GM_TEST(fn_2_E6400, 0, ""),
    GM_TEST(fn_2_E6570, 0, ""), GM_TEST(fn_2_E6C20, 0, ""), GM_TEST(fn_2_E6C80, 0, ""), GM_TEST(fn_2_E6D1C, 0, ""),
    GM_TEST(fn_2_E6D20, 0, "i"), GM_TEST(fn_2_E6D50, 0, "i"), GM_TEST(fn_2_E6D80, 0, "ii"), GM_TEST(fn_2_E6E90, 0, ""),
    GM_TEST(fn_2_E6EC0, 0, ""), GM_TEST(fn_2_E72E0, 0, ""), GM_TEST(fn_2_E72F0, 0, ""), GM_TEST(fn_2_E7300, 0, ""),
    GM_TEST(fn_2_E7310, 0, ""), GM_TEST(fn_2_E7320, 0, ""), GM_TEST(fn_2_E8340, 0, "P"), GM_TEST(fn_2_E8790, 0, "ii"),
    GM_TEST(fn_2_E8AD0, 0, "P"), GM_TEST(fn_2_E8B10, 0, ""), GM_TEST(fn_2_E9A00, 0, ""), GM_TEST(fn_2_E9FD0, 0, "i"),
    GM_TEST(fn_2_EA2E0, 0, ""), GM_TEST(fn_2_EA3A0, 0, ""), GM_TEST(fn_2_EA3B0, 0, ""), GM_TEST(fn_2_EA490, 0, ""),
    GM_TEST(fn_2_EAB70, 0, ""), GM_TEST(fn_2_EB410, 0, ""), GM_TEST(fn_2_EB4C0, 0, ""), GM_TEST(fn_2_EB4D0, 0, ""),
    GM_TEST(fn_2_EB570, 0, ""), GM_TEST(fn_2_EB580, 0, ""), GM_TEST(fn_2_EC06C, 0, ""), GM_TEST(fn_2_ED1F0, 0, "i"),
    GM_TEST(fn_2_EDB90, 0, ""), GM_TEST(fn_2_EDBA0, 0, ""), GM_TEST(fn_2_EDC10, 0, ""), GM_TEST(fn_2_EDC20, 0, ""),
    GM_TEST(fn_2_EDC40, 0, ""), GM_TEST(fn_2_EDC50, 0, ""), GM_TEST(fn_2_EDD40, 0, ""), GM_TEST(fn_2_EE7B0, 0, "P"),
    GM_TEST(fn_2_EE8A0, 0, ""), GM_TEST(fn_2_EF290, 0, ""),
};
static void o11_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < O11_SCRATCH_LEN; a += 4)
        gm_set_u32(O11_SCRATCH + a, gm_rand() % 2 ? O11_SCRATCH + (gm_rand() % O11_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t o11_arg(char k) {
    if (k == 'P') return O11_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void o11_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("obj11")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { O11_SCRATCH, O11_SCRATCH_LEN, O11_LOWMEM, O11_LOWMEM_LEN };
    const gm_selftest_t t = { "obj11", o11_tests, (int)(sizeof o11_tests / sizeof *o11_tests), 300, r, 2, o11_randomize, o11_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
