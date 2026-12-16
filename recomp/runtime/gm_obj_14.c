/* gm_obj_14.c - d_basesNP's stage-object units (linked 0x8087C900-0x8088DC8F), the profiles built
 * at 0x8087C900-0x8088DC60: daObjKameck_c (OBJ_KAMECK), daObjKinoko_c (OBJ_KINOKO), daObjLarry_c
 * (OBJ_LARRY), daObjLudwig_c (OBJ_LUDWIG), daObjMorton_c (OBJ_MORTON), daObjMoveOnGhost_c
 * (OBJ_MOVE_ON_GHOST), daObjPipeDown_c (OBJ_PIPE_DOWN), daObjPipeLeft_c (OBJ_PIPE_LEFT),
 * daObjPipeRight_c (OBJ_PIPE_RIGHT), daObjPipeUp_c (OBJ_PIPE_UP), daObjPipeUpNg_c
 * (OBJ_PIPE_UP_NG), daObjRoy_c (OBJ_ROY), daObjSeaweed_c (OBJ_SEAWEED), daObjSnow_c (OBJ_SNOW),
 * daObjSparks_c (OBJ_SPARKS), daObjSpinAshiba_c (OBJ_SPIN_ASHIBA), daObjSpinChild_c
 * (OBJ_SPIN_CHILD), daObjSpinParent_c (OBJ_SPIN_PARENT), daObjWendy_c (OBJ_WENDY), daPalmTree_c
 * (PALM_TREE), daPeachCastleBlock_c (PEACH_CASTLE_BLOCK), daPeachCastleSequenceMgr_c
 * (PEACH_CASTLE_SEQUENCE_MGR): the game's own code (track B, gm.h, docs/DECOMP.md; STOCK.md stage
 * 6; HANDOFF_obj-14.md). Functions that were in gm_bs_bases.c (the module's transliteration) or
 * recompiled only moved here.
 *
 * Names: the classes' from the StateID names their static inits register, or made from their
 * profiles (daObjKinoko_c, daObjMoveOnGhost_c, daObjPipeDown_c, daObjPipeLeft_c, daObjPipeRight_c,
 * daObjPipeUp_c, daObjPipeUpNg_c, daObjSeaweed_c, daObjSnow_c, daObjSparks_c, daObjSpinAshiba_c,
 * daObjSpinChild_c, daObjSpinParent_c, daPalmTree_c, daPeachCastleSequenceMgr_c); the virtuals by
 * their vtable slots (fBase_c .. dActor_c, NSMBW-Decomp's headers; dEn_c's from its d_enemy.hpp);
 * the rest by use (a name whose comment starts "probably" is a reading of its calls and fields,
 * not of every branch; "not read further" lists what a function calls and reads). Not here: the
 * StateID template copies (gm_state_ids.c).
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (no
 * PowerPC-branch gotos), then named. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other
 * natives. */
#include "gm_wm_actors.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define OK_SIZE             5664        /* daObjKameck_c */
#define OB_SIZE             1616        /* daObjKinoko_c */
#define OL_SIZE             2064        /* daObjLarry_c */
#define OBL_SIZE            2192        /* daObjLudwig_c */
#define OM_SIZE             1992        /* daObjMorton_c */
#define OMOG_SIZE           18960       /* daObjMoveOnGhost_c */
#define OPD_SIZE            1488        /* daObjPipeDown_c */
#define OPL_SIZE            1488        /* daObjPipeLeft_c */
#define OPR_SIZE            1488        /* daObjPipeRight_c */
#define OPU_SIZE            1488        /* daObjPipeUp_c */
#define OPUN_SIZE           1488        /* daObjPipeUpNg_c */
#define OR_SIZE             2576        /* daObjRoy_c */
#define OS_SIZE             1480        /* daObjSeaweed_c */
#define OBS_SIZE            6088        /* daObjSnow_c */
#define OBJS_SIZE           4880        /* daObjSparks_c */
#define OSA_SIZE            1456        /* daObjSpinAshiba_c */
#define OSC_SIZE            18968       /* daObjSpinChild_c */
#define OSP_SIZE            1088        /* daObjSpinParent_c */
#define OW_SIZE             109776      /* daObjWendy_c */
#define PT_SIZE             1376        /* daPalmTree_c */
#define PCB_SIZE            1960        /* daPeachCastleBlock_c */
#define PCSM_SIZE           920         /* daPeachCastleSequenceMgr_c */
/* the fields (fBase_c's; the classes' layouts and state machines, by use) */
#define FB_PARAM            4           /* u32 fBase_c::mParam */
#define FB_VTABLE           96          /* (fBase_c's vtable pointer) */
#define AC_POS_X            172         /* dBaseActor_c: mVec3_c dBaseActor_c::mPos (x, y + 4, z + 8) (NSMBW-Decomp's member order) */
#define AC_POS_Y            176         /* dBaseActor_c: mPos.y (NSMBW-Decomp's member order) */
#define AC_POS_Z            180         /* dBaseActor_c: mPos.z (NSMBW-Decomp's member order) */
#define AC_SCALE_X          220         /* dBaseActor_c: mVec3_c mScale (NSMBW-Decomp's member order) */
#define AC_SCALE_Y          224         /* dBaseActor_c: mScale.y (NSMBW-Decomp's member order) */
#define AC_SCALE_Z          228         /* dBaseActor_c: mScale.z (NSMBW-Decomp's member order) */
#define AC_SPEED_X          232         /* dBaseActor_c: mVec3_c mSpeed (NSMBW-Decomp's member order) */
#define AC_SPEED_Y          236         /* dBaseActor_c: mSpeed.y (NSMBW-Decomp's member order) */
#define AC_SPEED_Z          240         /* dBaseActor_c: mSpeed.z (NSMBW-Decomp's member order) */
#define AC_ANGLE_X          256         /* dBaseActor_c: mAng3_c mAngle (s16 x, y + 2, z + 4) (NSMBW-Decomp's member order) */
#define AC_ANGLE_Y          258         /* dBaseActor_c: mAngle.y (NSMBW-Decomp's member order) */
#define AC_ANGLE_Z          260         /* dBaseActor_c: mAngle.z (NSMBW-Decomp's member order) */
#define AC_ACCEL_Y          276         /* dBaseActor_c: float mAccelY (NSMBW-Decomp's member order) */
/* the constants (r2), addresses and fields the bodies use */
#define DAENBLOCKMAIN_C_OPHYSICSCALLBACK 0x80020BF0u /* daEnBlockMain_c::OPhysicsCallback1 */
#define DAENBLOCKMAIN_C_OPHYSICSCA_0E70 0x80020E70u /* daEnBlockMain_c::OPhysicsCallback2 */
#define DAENBLOCKMAIN_C_OPHYSICSCA_1010 0x80021010u /* daEnBlockMain_c::OPhysicsCallback3 */
#define DAENBLOCKMAIN_C_STATEID_DOWNMOVE 0x80352A74u /* daEnBlockMain_c::StateID_DownMove */
#define DAENBLOCKMAIN_C_STATEID_UPMOVE 0x80352A34u /* daEnBlockMain_c::StateID_UpMove */
#define DAENBLOCKMAIN_C___VT 0x80301EA8u /* daEnBlockMain_c::__vt */
#define DAUDIO_G_PSNDOBJMAP 0x80429D60u /* dAudio::g_pSndObjMap */
#define DBGPARAMETER_C_MS_INSTANCE_P 0x80429E00u /* dBgParameter_c::ms_Instance_p */
#define DSTATEBASE_C_MNOSTATE 0x80377A04u /* dStateBase_c::mNoState */
#define D_80166A70          0x80166A70u /* (by use) */
#define D_801676A0          0x801676A0u /* (by use) */
#define D_80169CD0          0x80169CD0u /* (by use) */
#define D_80169D20          0x80169D20u /* (by use) */
#define D_802F8FF0          0x802F8FF0u /* (by use) */
#define D_80307910          0x80307910u /* (by use) */
#define D_80307A70          0x80307A70u /* (by use) */
#define D_80307B48          0x80307B48u /* (by use) */
#define D_80310ED8          0x80310ED8u /* (by use) */
#define D_80329548          0x80329548u /* (by use) */
#define D_80329578          0x80329578u /* (by use) */
#define D_803295D8          0x803295D8u /* (by use) */
#define D_80350068          0x80350068u /* (by use) */
#define D_80377DC8          0x80377DC8u /* (by use) */
#define D_80429D28          0x80429D28u /* (by use) */
#define D_8042A038          0x8042A038u /* (by use) */
#define D_8042A3F0          0x8042A3F0u /* (by use) */
#define D_8076F390          0x8076F390u /* (by use) */
#define D_8076F520          0x8076F520u /* (by use) */
#define D_807797B0          0x807797B0u /* (by use) */
#define D_8077CC50          0x8077CC50u /* (by use) */
#define D_807AF4A0          0x807AF4A0u /* (by use) */
#define D_807AF4E0          0x807AF4E0u /* (by use) */
#define D_807C4890          0x807C4890u /* (by use) */
#define D_807C95E0          0x807C95E0u /* (by use) */
#define D_807D6860          0x807D6860u /* (by use) */
#define D_807E0220          0x807E0220u /* (by use) */
#define D_807E0270          0x807E0270u /* (by use) */
#define D_807F31E0          0x807F31E0u /* (by use) */
#define D_807F3230          0x807F3230u /* (by use) */
#define D_80836C20          0x80836C20u /* (by use) */
#define D_808606A0          0x808606A0u /* (by use) */
#define D_8088D8C0          0x8088D8C0u /* (by use) */
#define D_8088D920          0x8088D920u /* (by use) */
#define FN_OK_7DA50         0x8087DA50u /* ok_7da50 (a function pointer) */
#define FN_OMOG_85210       0x80885210u /* omog_85210 (a function pointer) */
#define FN_OMOG_85380       0x80885380u /* omog_85380 (a function pointer) */
#define FN_OM_830F0         0x808830F0u /* om_830f0 (a function pointer) */
#define FN_OPUN_85FF0       0x80885FF0u /* opun_85ff0 (a function pointer) */
#define F_0                 0x8093A10Cu /* 0f */
#define F_0_00390625        0x8093A204u /* 0.00390625f */
#define F_0_00390625_A2D4   0x8093A2D4u /* 0.00390625f */
#define F_0_5               0x8093A208u /* 0.5f */
#define F_0_5_A4C8          0x8093A4C8u /* 0.5f */
#define F_0_9               0x8093A230u /* 0.9f */
#define F_0_A1F4            0x8093A1F4u /* 0f */
#define F_0_A210            0x8093A210u /* 0f */
#define F_0_A2E0            0x8093A2E0u /* 0f */
#define F_0_A3C0            0x8093A3C0u /* 0f */
#define F_0_A528            0x8093A528u /* 0f */
#define F_0_A604            0x8093A604u /* 0f */
#define F_0_A648            0x8093A648u /* 0f */
#define F_0_A6A4            0x8093A6A4u /* 0f */
#define F_0_A6E0            0x8093A6E0u /* 0f */
#define F_0_A70C            0x8093A70Cu /* 0f */
#define F_0_A760            0x8093A760u /* 0f */
#define F_1                 0x8093A108u /* 1f */
#define F_16                0x8093A470u /* 16f */
#define F_16_A75C           0x8093A75Cu /* 16f */
#define F_182_044           0x8042DCDCu /* 182.044f */
#define F_1_A200            0x8093A200u /* 1f */
#define F_1_A2D8            0x8093A2D8u /* 1f */
#define F_1_A3C4            0x8093A3C4u /* 1f */
#define F_1_A4A4            0x8093A4A4u /* 1f */
#define F_1_A4F0            0x8093A4F0u /* 1f */
#define F_1_A510            0x8093A510u /* 1f */
#define F_1_A580            0x8093A580u /* 1f */
#define F_1_A5F0            0x8093A5F0u /* 1f */
#define F_1_A6B0            0x8093A6B0u /* 1f */
#define F_1_A708            0x8093A708u /* 1f */
#define F_1_A750            0x8093A750u /* 1f */
#define F_300               0x8093A338u /* 300f */
#define F_64                0x8093A2D0u /* 64f */
#define F_8                 0x8093A764u /* 8f */
#define F_M128              0x8093A3D4u /* -128f */
#define F_M64               0x8093A310u /* -64f */
#define F_M7000             0x8093A6C0u /* -7000f */
#define LEVEL_EFFECT_VT     0x80329958u /* mEf::levelEffect_c's vtable */
#define MHEAP_GAMEHEAPS     0x80377C48u /* mHeap::gameHeaps */
#define OBJS_DATA_6810      0x80976810u /* (daObjSparks_c's data, by use) */
#define OBJS_PROFILE        0x80976548u /* the profile OBJ_SPARKS (its build first) and the unit's data after it */
#define OBJS_RO_A580        0x8093A580u /* (daObjSparks_c's rodata, by use) */
#define OBJS_VTABLE         0x80976590u /* daObjSparks_c's vtable */
#define OBL_BSS_D8F8        0x8099D8F8u /* (daObjLudwig_c's bss, by use) */
#define OBL_DATA_4860       0x80974860u /* (daObjLudwig_c's data, by use) */
#define OBL_DATA_4C3C       0x80974C3Cu /* (daObjLudwig_c's data, by use) */
#define OBL_DATA_7C40       0x80957C40u /* (daObjLudwig_c's data, by use) */
#define OBL_DATA_B628       0x8095B628u /* (daObjLudwig_c's data, by use) */
#define OBL_PROFILE         0x80974808u /* the profile OBJ_LUDWIG (its build first) and the unit's data after it */
#define OBL_RO_A298         0x8093A298u /* (daObjLudwig_c's rodata, by use) */
#define OBL_RO_A2A0         0x8093A2A0u /* (daObjLudwig_c's rodata, by use) */
#define OBL_SID_BATTLEREADY 0x8099D948u /* daObjLudwig_c StateID_BattleReady (sFStateID_c, its static init) */
#define OBL_VTABLE          0x80974870u /* daObjLudwig_c's vtable */
#define OBS_DATA_64E8       0x809764E8u /* (daObjSnow_c's data, by use) */
#define OBS_PROFILE         0x809761D8u /* the profile OBJ_SNOW (its build first) and the unit's data after it */
#define OBS_RO_A510         0x8093A510u /* (daObjSnow_c's rodata, by use) */
#define OBS_VTABLE          0x80976268u /* daObjSnow_c's vtable */
#define OB_DATA_4208        0x80974208u /* (daObjKinoko_c's data, by use) */
#define OB_DATA_4220        0x80974220u /* (daObjKinoko_c's data, by use) */
#define OB_RO_A160          0x8093A160u /* (daObjKinoko_c's rodata, by use) */
#define OB_RO_A168          0x8093A168u /* (daObjKinoko_c's rodata, by use) */
#define OB_RO_A190          0x8093A190u /* (daObjKinoko_c's rodata, by use) */
#define OB_VTABLE           0x8097422Cu /* daObjKinoko_c's vtable */
#define OK_BSS_2AC8         0x80B12AC8u /* (daObjKameck_c's bss, by use) */
#define OK_BSS_D688         0x8099D688u /* (daObjKameck_c's bss, by use) */
#define OK_BSS_E558         0x80ACE558u /* (daObjKameck_c's bss, by use) */
#define OK_DATA_3448        0x80973448u /* (daObjKameck_c's data, by use) */
#define OK_DATA_3484        0x80973484u /* (daObjKameck_c's data, by use) */
#define OK_DATA_3530        0x80973530u /* (daObjKameck_c's data, by use) */
#define OK_DATA_4144        0x80974144u /* (daObjKameck_c's data, by use) */
#define OK_PROFILE          0x809733C8u /* the profile OBJ_KAMECK (its build first) and the unit's data after it */
#define OK_RO_A108          0x8093A108u /* (daObjKameck_c's rodata, by use) */
#define OK_SID_DIE          0x8099D770u /* daObjKameck_c StateID_Die (sFStateID_c, its static init) */
#define OK_SID_WAIT         0x8099D6B0u /* daObjKameck_c StateID_Wait (sFStateID_c, its static init) */
#define OK_VTABLE           0x80973CC0u /* daObjKameck_c's vtable */
#define OL_BSS_D7E8         0x8099D7E8u /* (daObjLarry_c's bss, by use) */
#define OL_BSS_D7F4         0x8099D7F4u /* (daObjLarry_c's bss, by use) */
#define OL_DATA_1528        0x80951528u /* (daObjLarry_c's data, by use) */
#define OL_DATA_43B8        0x809743B8u /* (daObjLarry_c's data, by use) */
#define OL_DATA_43CA        0x809743CAu /* (daObjLarry_c's data, by use) */
#define OL_DATA_43CC        0x809743CCu /* (daObjLarry_c's data, by use) */
#define OL_DATA_43CE        0x809743CEu /* (daObjLarry_c's data, by use) */
#define OL_DATA_43D0        0x809743D0u /* (daObjLarry_c's data, by use) */
#define OL_DATA_47A0        0x809747A0u /* (daObjLarry_c's data, by use) */
#define OL_PROFILE          0x80974300u /* the profile OBJ_LARRY (its build first) and the unit's data after it */
#define OL_RO_A200          0x8093A200u /* (daObjLarry_c's rodata, by use) */
#define OL_RO_A234          0x8093A234u /* (daObjLarry_c's rodata, by use) */
#define OL_SID_MOVE         0x8099D884u /* daObjLarry_c StateID_Move (sFStateID_c, its static init) */
#define OL_SID_START        0x8099D844u /* daObjLarry_c StateID_Start (sFStateID_c, its static init) */
#define OL_SID_STOP         0x8099D804u /* daObjLarry_c StateID_Stop (sFStateID_c, its static init) */
#define OL_VTABLE           0x809743D8u /* daObjLarry_c's vtable */
#define OMOG_RO_A408        0x8093A408u /* (daObjMoveOnGhost_c's rodata, by use) */
#define OMOG_VTABLE         0x80975450u /* daObjMoveOnGhost_c's vtable */
#define OM_BSS_D9F8         0x8099D9F8u /* (daObjMorton_c's bss, by use) */
#define OM_DATA_540C        0x8097540Cu /* (daObjMorton_c's data, by use) */
#define OM_PROFILE          0x80974C70u /* the profile OBJ_MORTON (its build first) and the unit's data after it */
#define OM_RO_A338          0x8093A338u /* (daObjMorton_c's rodata, by use) */
#define OM_SID_ATTACKCENTEREN 0x8099DC88u /* daObjMorton_c StateID_AttackCenterEn (sFStateID_c, its static init) */
#define OM_SID_ATTACKCENTERWAIT 0x8099DC48u /* daObjMorton_c StateID_AttackCenterWait (sFStateID_c, its static init) */
#define OM_SID_ATTACKSIDEEN 0x8099DBC8u /* daObjMorton_c StateID_AttackSideEn (sFStateID_c, its static init) */
#define OM_SID_ATTACKSIDEWAIT 0x8099DB88u /* daObjMorton_c StateID_AttackSideWait (sFStateID_c, its static init) */
#define OM_SID_BULGE        0x8099DD88u /* daObjMorton_c StateID_Bulge (sFStateID_c, its static init) */
#define OM_SID_BULGEEN      0x8099DE08u /* daObjMorton_c StateID_BulgeEn (sFStateID_c, its static init) */
#define OM_SID_BULGEWAIT    0x8099DDC8u /* daObjMorton_c StateID_BulgeWait (sFStateID_c, its static init) */
#define OM_SID_DEMOWAIT     0x8099DAC8u /* daObjMorton_c StateID_DemoWait (sFStateID_c, its static init) */
#define OM_SID_DENTEN       0x8099DD48u /* daObjMorton_c StateID_DentEn (sFStateID_c, its static init) */
#define OM_SID_DENTWAIT     0x8099DD08u /* daObjMorton_c StateID_DentWait (sFStateID_c, its static init) */
#define OM_SID_WAIT         0x8099DA08u /* daObjMorton_c StateID_Wait (sFStateID_c, its static init) */
#define OM_VTABLE           0x80974CE0u /* daObjMorton_c's vtable */
#define OPD_RO_A430         0x8093A430u /* (daObjPipeDown_c's rodata, by use) */
#define OPD_VTABLE          0x80975584u /* daObjPipeDown_c's vtable */
#define OPL_RO_A440         0x8093A440u /* (daObjPipeLeft_c's rodata, by use) */
#define OPL_VTABLE          0x80975664u /* daObjPipeLeft_c's vtable */
#define OPR_RO_A450         0x8093A450u /* (daObjPipeRight_c's rodata, by use) */
#define OPR_VTABLE          0x80975744u /* daObjPipeRight_c's vtable */
#define OPUN_RO_A470        0x8093A470u /* (daObjPipeUpNg_c's rodata, by use) */
#define OPUN_VTABLE         0x80975904u /* daObjPipeUpNg_c's vtable */
#define OPU_RO_A460         0x8093A460u /* (daObjPipeUp_c's rodata, by use) */
#define OPU_VTABLE          0x80975824u /* daObjPipeUp_c's vtable */
#define OR_BSS_DE38         0x8099DE38u /* (daObjRoy_c's bss, by use) */
#define OR_DATA_5A24        0x80975A24u /* (daObjRoy_c's data, by use) */
#define OR_DATA_5A38        0x80975A38u /* (daObjRoy_c's data, by use) */
#define OR_DATA_5A4C        0x80975A4Cu /* (daObjRoy_c's data, by use) */
#define OR_DATA_5A50        0x80975A50u /* (daObjRoy_c's data, by use) */
#define OR_DATA_5A64        0x80975A64u /* (daObjRoy_c's data, by use) */
#define OR_DATA_5EC8        0x80975EC8u /* (daObjRoy_c's data, by use) */
#define OR_PROFILE          0x809759D8u /* the profile OBJ_ROY (its build first) and the unit's data after it */
#define OR_RO_A488          0x8093A488u /* (daObjRoy_c's rodata, by use) */
#define OR_SID_STOP         0x8099DED0u /* daObjRoy_c StateID_Stop (sFStateID_c, its static init) */
#define OR_SID_WAIT         0x8099DE50u /* daObjRoy_c StateID_Wait (sFStateID_c, its static init) */
#define OR_VTABLE           0x80975AD0u /* daObjRoy_c's vtable */
#define OSA_DATA_68B8       0x809768B8u /* (daObjSpinAshiba_c's data, by use) */
#define OSA_DATA_68D4       0x809768D4u /* (daObjSpinAshiba_c's data, by use) */
#define OSA_RO_A5E0         0x8093A5E0u /* (daObjSpinAshiba_c's rodata, by use) */
#define OSA_VTABLE          0x809768E8u /* daObjSpinAshiba_c's vtable */
#define OSC_RO_A628         0x8093A628u /* (daObjSpinChild_c's rodata, by use) */
#define OSC_VTABLE          0x809769E4u /* daObjSpinChild_c's vtable */
#define OSP_DATA_6ADC       0x80976ADCu /* (daObjSpinParent_c's data, by use) */
#define OSP_RO_A668         0x8093A668u /* (daObjSpinParent_c's rodata, by use) */
#define OSP_VTABLE          0x80976AF4u /* daObjSpinParent_c's vtable */
#define OS_DATA_1528        0x80951528u /* (daObjSeaweed_c's data, by use) */
#define OS_PROFILE          0x80975F00u /* the profile OBJ_SEAWEED (its build first) and the unit's data after it */
#define OS_RO_A4C8          0x8093A4C8u /* (daObjSeaweed_c's rodata, by use) */
#define OS_VTABLE           0x80975F40u /* daObjSeaweed_c's vtable */
#define OW_BSS_DF08         0x8099DF08u /* (daObjWendy_c's bss, by use) */
#define OW_BSS_DF14         0x8099DF14u /* (daObjWendy_c's bss, by use) */
#define OW_DATA_0C38        0x80950C38u /* (daObjWendy_c's data, by use) */
#define OW_DATA_0C58        0x80950C58u /* (daObjWendy_c's data, by use) */
#define OW_DATA_6CB0        0x80976CB0u /* (daObjWendy_c's data, by use) */
#define OW_DATA_6FE0        0x80976FE0u /* (daObjWendy_c's data, by use) */
#define OW_PROFILE          0x80976BC8u /* the profile OBJ_WENDY (its build first) and the unit's data after it */
#define OW_RO_A6A0          0x8093A6A0u /* (daObjWendy_c's rodata, by use) */
#define OW_SID_DROP         0x8099E028u /* daObjWendy_c StateID_Drop (sFStateID_c, its static init) */
#define OW_SID_FALL         0x8099DF68u /* daObjWendy_c StateID_Fall (sFStateID_c, its static init) */
#define OW_VTABLE           0x80976D40u /* daObjWendy_c's vtable */
#define PCB_BSS_E060        0x8099E060u /* (daPeachCastleBlock_c's bss, by use) */
#define PCB_DATA_718C       0x8097718Cu /* (daPeachCastleBlock_c's data, by use) */
#define PCB_DATA_7544       0x80977544u /* (daPeachCastleBlock_c's data, by use) */
#define PCB_DATA_7578       0x80977578u /* (daPeachCastleBlock_c's data, by use) */
#define PCB_PROFILE         0x80977180u /* the profile PEACH_CASTLE_BLOCK (its build first) and the unit's data after it */
#define PCB_RO_A748         0x8093A748u /* (daPeachCastleBlock_c's rodata, by use) */
#define PCB_SID_WAIT        0x8099E06Cu /* daPeachCastleBlock_c StateID_Wait (sFStateID_c, its static init) */
#define PCB_VTABLE          0x809771B8u /* daPeachCastleBlock_c's vtable */
#define PT_DATA_1528        0x80951528u /* (daPalmTree_c's data, by use) */
#define PT_DATA_7074        0x80977074u /* (daPalmTree_c's data, by use) */
#define PT_DATA_7168        0x80977168u /* (daPalmTree_c's data, by use) */
#define PT_RO_A6E0          0x8093A6E0u /* (daPalmTree_c's rodata, by use) */
#define PT_RO_A6F4          0x8093A6F4u /* (daPalmTree_c's rodata, by use) */
#define PT_RO_A700          0x8093A700u /* (daPalmTree_c's rodata, by use) */
#define PT_VTABLE           0x80977094u /* daPalmTree_c's vtable */
#define QUAKE_P             0x8042A008u /* dQuake_c::m_instance */
#define SCSTAGE_P           0x8042A1C8u /* dScStage_c::m_instance */
#define STANDONTOPCOLLIDER___CT 0x800DB130u /* StandOnTopCollider::__ct */
#define WATERENTRYMNG_P     0x8042A100u /* dWaterEntryMng_c::m_instance */

/* 0x8087C900: the profile's build (OBJ_KAMECK): new daObjKameck_c, its constructor inlined (the vtable 0x80973CC0) */
static void ok_build(GM_CTX) {
    I2_FN(0x8087C900u);
    gptr sp = gm_frame_sp;
    R(3) = 5664;
    BL(0x8087C920u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8087C930u, hle___ct__5dEn_cFv);
        R(3) = R(29) + 1316;
        R(4) = OK_VTABLE;
        gm_set_u32(R(29) + 96, R(4));
        BL(0x8087C944u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1344, R(30));
        R(3) = R(29) + 1348;
        BL(0x8087C954u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = D_803295D8;
        gm_set_u32(R(29) + 1412, R(3));
        R(3) = R(29) + 1424;
        gm_set_u32(R(29) + 1416, R(30));
        gm_set_u32(R(29) + 1420, R(30));
        BL(0x8087C970u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(29) + 1412, R(3));
        R(3) = R(29) + 1456;
        gm_set_u32(R(29) + 1452, R(30));
        BL(0x8087C988u, hle___ct__9dBg_ctr_cFv);
        NV_R(30, 0x807B0000u);
        NV_R(31, 0x807B0000u);
        R(3) = R(29) + 1984;
        R(6) = 276;
        R(4) = R(30) - 2912;
        R(5) = R(31) - 2848;
        R(7) = 1;
        BL(0x8087C9A8u, __construct_array_802DC9A0);
        R(3) = R(29) + 2260;
        R(6) = 296;
        R(4) = D_8077CC50;
        R(5) = D_807797B0;
        R(7) = 1;
        BL(0x8087C9C8u, __construct_array_802DC9A0);
        R(3) = R(29) + 2560;
        R(4) = R(30) - 2912;
        R(5) = R(31) - 2848;
        R(6) = 276;
        R(7) = 11;
        BL(0x8087C9E0u, __construct_array_802DC9A0);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x8087CA00: daObjKameck_c::create (vtable 0x80973CC0 + 0x8) */
static void ok_create(GM_CTX) {
    I2_FN(0x8087CA00u);
    gptr sp = gm_frame_sp;
    R(7) = 0x43300000u;
    R(5) = 0x80970000u;
    R(4) = R(5) + 13616;
    NV_R(31, OK_RO_A108);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    gm_set_u32(sp + 16, R(7));
    R(6) = R(0) & 0xFFu;
    R(0) = ((int32_t)R(6) * 20);
    gm_set_u32(R(3) + 1684, R(6));
    gm_set_u32(sp + 24, R(7));
    R(4) = R(4) + R(0);
    R(0) = R(4) + 4;
    gm_set_u32(R(3) + 1968, R(0));
    R(0) = gm_u32(OK_DATA_3530);
    if (CMPS(R(6), R(0)) < 0) {
        BL(0x8087CA68u, hle_fn_2_10F510);
    }
    LFS(0, R(31) + 0);
    R(5) = 0;
    st16(base, (R(30) + AC_ANGLE_X), R(5));
    R(3) = 0x80970000u;
    R(4) = gm_u32(R(30) + 1684);
    st16(base, (R(30) + AC_ANGLE_Y), R(5));
    st16(base, (R(30) + AC_ANGLE_Z), R(5));
    STFS(R(30) + AC_SCALE_X, 0);
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    R(0) = gm_u32(OK_DATA_3530);
    if (CMPS(R(4), R(0)) < 0) {
        R(3) = gm_u32(R(30) + 1968);
        NV_R(29, gm_u32(R(3) + 8));
        NV_R(28, gm_u32(R(3) + 12));
    } else {
        gm_set_u32(sp + 8, R(5));
        NV_R(29, 0);
        NV_R(28, 0);
        gm_set_u32(sp + 12, R(5));
    }
    R(0) = (uint32_t)-(int32_t)R(28);
    LFS(1, R(31) + 4);
    R(8) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(8));
    R(5) = R(29) ^ 0x80000000u;
    LFS(6, R(31) + 8);
    gm_set_u32(sp + 28, R(5));
    R(3) = 0x80970000u;
    { uint32_t ea_ = (R(31) + 24); FU(5) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 16; FU(2) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    FS(2, F(2) - F(5));
    LFS(3, R(31) + 16);
    FS(0, F(0) - F(5));
    LFS(4, R(31) + 12);
    STFS(R(30) + AC_POS_X, 1);
    FS(2, F(3) * F(2));
    FS(0, F(3) * F(0));
    STFS(R(30) + AC_POS_Y, 1);
    R(4) = gm_u32(R(30) + 1684);
    FS(2, F(4) * F(2));
    STFS(R(30) + AC_POS_Z, 6);
    FS(0, F(4) * F(0));
    STFS(R(30) + 212, 2);
    STFS(R(30) + 208, 0);
    STFS(R(30) + 216, 1);
    STFS(R(30) + AC_SPEED_X, 1);
    STFS(R(30) + AC_SPEED_Y, 1);
    STFS(R(30) + AC_SPEED_Z, 1);
    R(0) = gm_u32(R(3) + 13616);
    if (CMPS(R(4), R(0)) < 0) {
        gm_set_u32(sp + 20, R(5));
        R(5) = 0x80880000u;
        R(6) = 0x80880000u;
        R(7) = 0x80880000u;
        gm_set_u32(sp + 28, R(8));
        FU(2) = FU(1);
        { uint32_t ea_ = sp + 16; FU(3) = ld64(base, ea_); }
        R(4) = R(30);
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        R(3) = R(30) + 1456;
        FS(3, F(3) - F(5));
        FS(0, F(0) - F(5));
        R(9) = gm_u8(R(30) + 911);
        R(5) = R(5) - 10320;
        R(6) = R(6) - 10112;
        FS(3, F(4) * F(3));
        FS(4, F(4) * F(0));
        R(7) = R(7) - 9952;
        R(8) = 3;
        R(10) = 0;
        BL(0x8087CB90u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
        R(3) = gm_u32(R(30) + 1664);
        R(0) = 0;
        gm_set_u32(R(30) + 1532, R(0));
        R(5) = R(3) | 0x20u;
        R(3) = R(30) + 1456;
        R(4) = FN_OK_7DA50;
        gm_set_u32(R(30) + 1664, R(5));
        gm_set_u32(R(30) + 1536, R(0));
        gm_set_u32(R(30) + 1540, R(4));
        BL(0x8087CBBCu, hle_entry__9dBg_ctr_cFv);
    } else {
        FU(2) = FU(1);
        R(9) = gm_u8(R(30) + 911);
        FU(3) = FU(1);
        R(4) = R(30);
        FU(4) = FU(1);
        R(3) = R(30) + 1456;
        R(5) = 0;
        R(6) = 0;
        R(7) = 0;
        R(8) = 3;
        R(10) = 0;
        BL(0x8087CBF0u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    }
    R(0) = R(28) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(0));
    R(0) = R(29) ^ 0x80000000u;
    LFS(5, R(30) + 212);
    gm_set_u32(sp + 28, R(0));
    R(3) = 0x80970000u;
    { uint32_t ea_ = (R(31) + 24); FU(4) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    FS(3, F(1) - F(4));
    LFS(2, R(31) + 12);
    FS(1, F(0) - F(4));
    LFS(4, R(30) + 208);
    LFS(0, R(31) + 4);
    FS(3, F(2) * F(3));
    FS(1, F(2) * F(1));
    STFS(R(30) + 800, 4);
    R(4) = gm_u32(R(30) + 1684);
    STFS(R(30) + 804, 5);
    STFS(R(30) + 792, 1);
    STFS(R(30) + 796, 3);
    STFS(R(30) + 5648, 0);
    R(0) = gm_u32(R(3) + 13616);
    if (CMPS(R(4), R(0)) < 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = OK_SID_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8087CC70u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = OK_SID_DIE;
        ctx->ctr = R(12);
        { ctx->lr = 0x8087CC90u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 44));
    R(3) = 1;
}

/* 0x8087CCC0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1968 (by use) */
static void ok_createModel_ccc0(GM_CTX) {
    I2_FN(0x8087CCC0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, OK_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x8087CCFCu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 40;
    R(3) = R(3) + 4;
    BL(0x8087CD14u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(4) = gm_u32(R(30) + 1968);
    R(0) = 0;
    R(5) = gm_u32(R(4) + 8);
    R(4) = gm_u32(R(4) + 12);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 2);
    gm_set_u32(sp + 24, R(5));
    gm_set_u32(sp + 28, R(4));
    if (CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 1) == 0) {
            R(0) = 1;
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_1 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(31) + 60;
        skip_1 = 1;
    }
    if (!skip_1) {
        R(0) = gm_u32(sp + 24);
        R(4) = 0;
        if (CMPS(R(0), 4) == 0) {
            R(0) = gm_u32(sp + 28);
            if (CMPS(R(0), 2) == 0) {
                R(4) = 1;
            }
        }
        if (CMPS(R(4), 0) != 0) {
            R(4) = R(31) + 80;
            skip_1 = 1;
        }
        if (!skip_1) {
            R(0) = gm_u32(sp + 24);
            R(4) = 0;
            if (CMPS(R(0), 6) == 0) {
                R(0) = gm_u32(sp + 28);
                if (CMPS(R(0), 2) == 0) {
                    R(4) = 1;
                }
            }
            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
            R(4) = R(31) + 120;
            if (!CR_BIT(ctx, 2)) {
                R(4) = R(31) + 100;
            }
        }
    }
    BL(0x8087CDBCu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    R(4) = sp + 16;
    R(5) = R(30) + 1316;
    R(6) = 804;
    gm_set_u32(sp + 16, R(3));
    R(3) = R(30) + 1348;
    R(7) = 1;
    R(8) = 0;
    BL(0x8087CDE0u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1348;
    BL(0x8087CDE8u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1344;
    R(4) = R(31) + 128;
    BL(0x8087CDF4u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    R(0) = gm_u32(sp + 20);
    R(4) = sp + 12;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(5) = sp + 8;
    R(6) = R(30) + 1316;
    gm_set_u32(sp + 12, R(0));
    R(7) = 0;
    R(8) = 1;
    BL(0x8087CE1Cu, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(3) = sp + 20;
    R(4) = R(31) + 152;
    BL(0x8087CE28u, hle_GetResMat__Q34nw4r3g3d6ResMdlCFPCc);
    R(0) = gm_u32(R(3) + 12);
    R(3) = R(30) + 1316;
    gm_set_u8(R(30) + 5644, (uint8_t)R(0));
    BL(0x8087CE38u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x8087CE50: daObjKameck_c::preExecute (vtable 0x80973CC0 + 0x24) */
static void ok_preExecute(GM_CTX) {
    I2_FN(0x8087CE50u);
    gptr sp = gm_frame_sp;
    NV_R(31, OK_RO_A108);
    NV_R(30, OK_PROFILE);
    NV_R(29, OK_BSS_D688);
    NV_R(28, R(3));
    BL(0x8087CE8Cu, beforeExecute__5dEn_cFv_80095240);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
        return;
    }
    R(0) = gm_u32(R(28) + 1684);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(R(29) + 12);
        if (CMPS(R(0), 0) == 0) {
            LFS(0, R(31) + 4);
            R(0) = 0;
            gm_set_u32(R(29) + 24, R(0));
            STFS(R(29) + 16, 0);
        } else {
            if (CMPS(R(0), 1) == 0) {
                R(3) = OK_DATA_3530;
                R(0) = gm_u32(R(3) + 1304);
                gm_set_u32(sp + 16, R(0));
                if (CMPS(R(0), 0) != 0) {
                    R(3) = R(29) + 24;
                    R(4) = R(30) + 176;
                    R(5) = sp + 16;
                    BL(0x8087CEF8u, hle_fn_2_60090);
                } else {
                    LFS(1, R(31) + 0);
                }
                R(3) = gm_u32(R(29) + 24);
                R(4) = gm_u32(sp + 16);
                STFS(R(29) + 16, 1);
                if (CMPS(R(3), R(4)) >= 0) {
                    R(0) = 2;
                    gm_set_u32(R(29) + 12, R(0));
                    R(3) = R(4);
                }
                R(0) = R(3) + 1;
                gm_set_u32(R(29) + 24, R(0));
            } else {
                if (CMPS(R(0), 2) == 0) {
                    LFS(0, R(31) + 0);
                    R(0) = 0;
                    gm_set_u32(R(29) + 24, R(0));
                    STFS(R(29) + 16, 0);
                } else {
                    R(0) = gm_u32(R(29) + 24);
                    R(3) = OK_DATA_3530;
                    R(3) = gm_u32(R(3) + 1308);
                    gm_set_u32(sp + 12, R(3));
                    if (CMPS(R(0), R(3)) >= 0) {
                        R(0) = 0;
                        gm_set_u32(R(29) + 24, R(3));
                        gm_set_u32(R(29) + 12, R(0));
                    }
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = R(29) + 24;
                        R(4) = sp + 12;
                        R(5) = R(30) + 180;
                        BL(0x8087CF88u, hle_fn_2_60090);
                    } else {
                        LFS(1, R(31) + 4);
                    }
                    R(3) = gm_u32(R(29) + 24);
                    STFS(R(29) + 16, 1);
                    R(0) = R(3) + 1;
                    gm_set_u32(R(29) + 24, R(0));
                }
            }
        }
    }
    R(0) = gm_u32(R(28) + 1684);
    if (CMPS(R(0), 0) == 0) {
        R(0) = 0x43300000u;
        R(5) = OK_DATA_3530;
        gm_set_u32(sp + 24, R(0));
        R(0) = gm_u32(R(5) + 1288);
        R(3) = R(30) + 184;
        LFS(3, R(29) + 16);
        R(4) = sp + 8;
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        LFS(2, R(5) + 1296);
        { uint32_t ea_ = (R(31) + 24); FU(1) = ld64(base, ea_); }
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        FS(4, F(3) * F(2));
        LFS(3, R(29) + 20);
        FS(2, F(0) - F(1));
        LFS(0, R(31) + 12);
        FS(1, F(3) + F(4));
        FS(0, F(0) * F(2));
        STFS(R(29) + 20, 1);
        STFS(sp + 8, 0);
        BL(0x8087D004u, hle_fn_2_10F8A0);
        STFS(R(29) + 20, 1);
    }
    LFS(1, R(29) + 16);
    R(4) = OK_DATA_3530;
    R(3) = 1;
    LFS(0, R(4) + 1296);
    FS(0, F(1) * F(0));
    STFS(R(28) + AC_SPEED_X, 0);
}

/* 0x8087D050: not read further (by use): no calls; fields + 0 */
static void ok_7d050(GM_CTX) {
    GM_FRAME(32); GM_NV_KEEP;   /* (the PowerPC code makes its 32-byte frame after its first instructions: GM_FN made none - fix/stage6-regressions, tools/gm_check_frames.py) */
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    LFS(3, R(4) + 0);
    LFS(4, F_0);
    cr_fcmp(ctx, 0, F(4), F(3));
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(3) + 0);
        return;
    }
    LFS(0, R(3) + 0);
    R(0) = 0x43300000u;
    R(5) = 0x80940000u;
    gm_set_u32(sp + 16, R(0));
    FS(0, F(0) - F(1));
    { uint32_t ea_ = (R(5) - 24288); FU(2) = ld64(base, ea_); }
    cr_fcmp(ctx, 0, F(3), F(4));
    FS(0, F(0) / F(3));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 12);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(0));
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    FS(0, F(0) - F(2));
    FS(0, F(3) * F(0));
    FS(1, F(1) + F(0));
    if (CR_BIT(ctx, 1)) {                       /* (a positive step) */
        for (;;) {                              /* (up to the low end) */
            LFS(0, R(3) + 0);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
            LFS(0, R(4) + 0);
            FS(1, F(1) + F(0));
        }
        for (;;) {                              /* (down below the high end) */
            LFS(2, R(3) + 0);
            LFS(0, R(4) + 0);
            FS(0, F(2) + F(0));
            if (!wm_fge(GM_PASS, 1, 0)) break;
            GM_LOOP();
            LFS(0, R(4) + 0);
            FS(1, F(1) - F(0));
        }
        return;
    }
    for (;;) {                                  /* (a negative step: the mirror) */
        LFS(0, R(3) + 0);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) break;
        GM_LOOP();
        LFS(0, R(4) + 0);
        FS(1, F(1) + F(0));
    }
    for (;;) {
        LFS(2, R(3) + 0);
        LFS(0, R(4) + 0);
        FS(0, F(2) + F(0));
        if (!wm_fle(GM_PASS, 1, 0)) break;
        GM_LOOP();
        LFS(0, R(4) + 0);
        FS(1, F(1) - F(0));
    }
}

/* 0x8087D140: daObjKameck_c::execute (vtable 0x80973CC0 + 0x20) */
static void ok_execute(GM_CTX) {
    I2_FN(0x8087D140u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    R(12) = gm_u32(R(3) + 916);
    NV_R(20, R(3));
    R(12) = gm_u32(R(12) + 16);
    NV_R(26, OK_RO_A108);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x8087D174u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(20) + 1456;
    BL(0x8087D17Cu, hle_calc__9dBg_ctr_cFv);
    NV_R(25, R(20));
    NV_R(24, R(20) + 2560);
    NV_R(23, 0);
    NV_R(19, OK_DATA_3530);
    NV_R(30, 0x80430000u);
    NV_R(31, 1);
    NV_R(28, 0);
    NV_R(29, 0x80360000u);
    for (;;) {
        R(0) = gm_u32(R(20) + 2556);
        if (CMPS(R(23), R(0)) >= 0) break;
        GM_LOOP();
        R(3) = gm_u32(R(25) + 5596);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        int skip_3 = 0;
        if (!CR_BIT(ctx, 2)) {
            BL(0x8087D1B4u, hle_search__7fBase_cFUi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(27, R(3));
            int skip_2 = 0;
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(3) + 492;
                BL(0x8087D1C8u, hle_isFoot__5dBc_cFv);
                if (CMPS(R(3), 0) == 0) {
                    R(0) = gm_u8(R(27) + 876);
                    if (CMPU(R(0), 0x1u) != 0) skip_2 = 1;
                }
            }
            if (!skip_2) {
                gm_set_u32(R(25) + 5596, R(28));
                R(3) = R(24);
                R(12) = gm_u32(R(24) + 0);
                R(12) = gm_u32(R(12) + 16);
                ctx->ctr = R(12);
                { ctx->lr = 0x8087D1F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                R(0) = gm_u8(R(27) + 908);
                if (CMPU(R(0), 0x3u) == 0) {
                    R(12) = gm_u32(R(27) + 916);
                    R(3) = R(27) + 916;
                    R(12) = gm_u32(R(12) + 40);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8087D218u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(12) = gm_u32(R(3) + 0);
                    R(4) = R(29) - 32764;
                    R(12) = gm_u32(R(12) + 20);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8087D22Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = (uint32_t)-(int32_t)R(3);
                    R(0) = R(0) | R(3);
                    R(0) = rotl32(R(0), 1) & 0x1u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        gm_set_u32(R(25) + 5596, R(28));
                        R(3) = R(24);
                        R(12) = gm_u32(R(24) + 0);
                        R(12) = gm_u32(R(12) + 16);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8087D254u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        skip_3 = 1;
                    }
                }
                if (!skip_3) {
                    NV_R(22, 0);
                    NV_R(21, 0);
                    for (;;) {
                        R(0) = R(21) & 0xFFu;
                        R(3) = gm_u8(R(30) - 25432);
                        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
                        R(0) = R(3) & R(0);
                        CR0(ctx, R(0));
                        int skip_4 = 0;
                        if (!CR_BIT(ctx, 2)) {
                            R(3) = R(21);
                            BL(0x8087D27Cu, hle_getPlayer__9daPyMng_cFi);
                            R(12) = gm_u32(R(3) + 96);
                            NV_R(18, R(3));
                            R(12) = gm_u32(R(12) + 968);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x8087D290u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            if (CMPS(R(3), 0) == 0) {
                                R(12) = gm_u32(R(18) + 96);
                                R(3) = R(18);
                                R(12) = gm_u32(R(12) + 972);
                                ctx->ctr = R(12);
                                { ctx->lr = 0x8087D2ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
                                if (CMPS(R(3), 0) == 0) {
                                    skip_4 = 1;
                                }
                            }
                            if (!skip_4) {
                                R(3) = gm_u32(R(25) + 5596);
                                R(0) = gm_u32(R(18) + 10872);
                                if (CMPS(R(3), R(0)) == 0) {
                                    NV_R(22, 1);
                                    break;
                                }
                            }
                        }
                        NV_R(21, R(21) + 1);
                        if (CMPS(R(21), 4) >= 0) break;
                        GM_LOOP();
                    }
                    if (CMPS(R(22), 0) != 0) {
                        gm_set_u32(R(25) + 5596, R(28));
                        R(3) = R(24);
                        R(12) = gm_u32(R(24) + 0);
                        R(12) = gm_u32(R(12) + 16);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8087D2F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    } else {
                        R(3) = gm_u32(R(20) + 5640);
                        R(0) = gm_u32(R(19) + 1912);
                        if (CMPS(R(3), R(0)) >= 0) {
                            gm_set_u32(R(25) + 5596, R(28));
                            R(3) = R(24);
                            R(12) = gm_u32(R(24) + 0);
                            R(12) = gm_u32(R(12) + 16);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x8087D324u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        } else {
                            R(12) = gm_u32(R(24) + 0);
                            R(3) = R(24);
                            R(4) = R(27) + 172;
                            R(5) = 0;
                            R(12) = gm_u32(R(12) + 176);
                            R(6) = 0;
                            ctx->ctr = R(12);
                            { ctx->lr = 0x8087D348u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        }
                    }
                }
            }
        }
        NV_R(25, R(25) + 4);
        NV_R(24, R(24) + 276);
        NV_R(23, R(23) + 1);
    }
    R(3) = 0x80970000u;
    R(4) = gm_u32(R(20) + 1684);
    R(0) = gm_u32(OK_DATA_3530);
    if (CMPS(R(4), R(0)) < 0) {
        R(3) = R(20);
        BL(0x8087D37Cu, hle_fn_2_10FD20);
    }
    LFS(1, R(20) + 5648);
    LFS(0, R(26) + 4);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(12) = gm_u32(R(20) + 916);
        R(3) = R(20) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x8087D3A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = OK_SID_WAIT;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x8087D3B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(4) = R(20);
            R(3) = sp + 20;
            BL(0x8087D3D4u, hle_Actor_GetVec3WithValuesAdded);
            R(4) = R(20);
            R(3) = sp + 8;
            BL(0x8087D3E0u, hle_Actor_GetVec3WithValuesAdded);
            LFS(1, R(26) + 16);
            LFS(0, R(20) + AC_POS_Z);
            R(3) = R(20) + 2260;
            LFS(2, sp + 12);
            R(4) = OK_DATA_3484;
            FS(1, F(1) * F(0));
            LFS(0, sp + 20);
            STFS(sp + 44, 0);
            R(6) = sp + 44;
            R(5) = 0;
            R(7) = 0;
            STFS(sp + 48, 2);
            R(8) = 0;
            STFS(sp + 52, 1);
            R(12) = gm_u32(R(20) + 2260);
            R(12) = gm_u32(R(12) + 160);
            ctx->ctr = R(12);
            { ctx->lr = 0x8087D42Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            LFS(0, R(20) + 796);
            R(3) = R(20) + 2260;
            LFS(1, R(26) + 16);
            R(4) = sp + 32;
            LFS(3, R(20) + 792);
            R(5) = 0;
            FS(2, F(1) * F(0));
            LFS(0, R(26) + 0);
            FS(1, F(1) * F(3));
            STFS(sp + 40, 0);
            R(6) = 3;
            STFS(sp + 32, 1);
            STFS(sp + 36, 2);
            R(12) = gm_u32(R(20) + 2260);
            R(12) = gm_u32(R(12) + 116);
            ctx->ctr = R(12);
            { ctx->lr = 0x8087D470u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(20) + 2260);
            R(4) = OK_DATA_3530;
            LFS(0, R(20) + 5648);
            LFS(1, R(4) + 1924);
            R(3) = R(20) + 2260;
            R(12) = gm_u32(R(12) + 44);
            R(4) = 3;
            FS(1, F(1) * F(0));
            ctx->ctr = R(12);
            { ctx->lr = 0x8087D49Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(5) = gm_u32(R(20) + 5652);
    R(11) = sp + 112;
    R(4) = gm_u32(R(20) + 5640);
    R(3) = 1;
    R(0) = R(5) + 1;
    gm_set_u32(R(20) + 5652, R(0));
    R(0) = R(4) + 1;
    gm_set_u32(R(20) + 5640, R(0));
}

/* 0x8087D4D0: probably the model's matrix (setDrawMatrix / calcWorld); calls Actor_GetVec3WithValuesAdded, fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs ..; fields + 256, + 258, + 260, + 5644, + 5648 (by use) */
static void ok_calcModel_d4d0(GM_CTX) {
    I2_FN(0x8087D4D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = sp + 52;
    R(4) = R(31);
    BL(0x8087D4FCu, hle_Actor_GetVec3WithValuesAdded);
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_X));
    R(3) = sp + 52;
    st16(base, sp + 32, R(0));
    R(4) = sp + 32;
    R(5) = 1;
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    st16(base, sp + 34, R(0));
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    st16(base, sp + 36, R(0));
    BL(0x8087D524u, hle_fn_80064AF0);
    LFS(3, sp + 60);
    R(3) = R(31) + 124;
    LFS(2, sp + 56);
    LFS(1, sp + 52);
    BL(0x8087D538u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 34);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x8087D54Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 32);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x8087D560u, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 36);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x8087D574u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x8087D580u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(4) = 0x80940000u;
    R(3) = R(31) + 1348;
    LFS(0, F_1);
    R(4) = sp + 40;
    STFS(sp + 40, 0);
    STFS(sp + 44, 0);
    STFS(sp + 48, 0);
    BL(0x8087D5A0u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(5) = gm_u8(R(31) + 5644);
    R(3) = sp + 28;
    R(4) = R(31) + 1348;
    R(6) = 2;
    BL(0x8087D5B4u, hle_fn_8000D5B0);
    NV_R(30, 0x43300000u);
    NV_R(28, OK_DATA_3530);
    NV_R(29, 0x80940000u);
    R(0) = gm_u8(R(28) + 1928);
    R(3) = R(31) + 1348;
    gm_set_u32(sp + 68, R(0));
    R(6) = sp + 24;
    { uint32_t ea_ = (R(29) - 24280); FU(2) = ld64(base, ea_); }
    R(5) = 2;
    gm_set_u32(sp + 64, R(30));
    R(7) = 0;
    LFS(0, R(31) + 5648);
    { uint32_t ea_ = sp + 64; FU(1) = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    FS(0, F(0) * F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 72; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 76);
    gm_set_u8(sp + 31, (uint8_t)R(0));
    R(0) = gm_u32(sp + 28);
    gm_set_u32(sp + 24, R(0));
    R(4) = gm_u8(R(31) + 5644);
    BL(0x8087D614u, hle_fn_80168880);
    R(5) = gm_u8(R(31) + 5644);
    R(3) = sp + 28;
    R(4) = R(31) + 1348;
    R(6) = 3;
    BL(0x8087D628u, hle_fn_8000D5B0);
    R(0) = gm_u8(R(28) + 1929);
    R(4) = 0x809A0000u;
    gm_set_u32(sp + 84, R(0));
    R(3) = R(31) + 1348;
    { uint32_t ea_ = (R(29) - 24280); FU(2) = ld64(base, ea_); }
    R(6) = sp + 20;
    gm_set_u32(sp + 80, R(30));
    R(5) = 3;
    LFS(0, R(4) - 10600);
    R(7) = 0;
    { uint32_t ea_ = sp + 80; FU(1) = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    FS(0, F(0) * F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 88; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 92);
    gm_set_u8(sp + 31, (uint8_t)R(0));
    R(0) = gm_u32(sp + 28);
    gm_set_u32(sp + 20, R(0));
    R(4) = gm_u8(R(31) + 5644);
    BL(0x8087D67Cu, hle_fn_80168880);
}

/* 0x8087D6A0: daObjKameck_c::draw (vtable 0x80973CC0 + 0x2C) */
static void ok_draw(GM_CTX) {
    I2_FN(0x8087D6A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x8087D6C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = OK_SID_DIE;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8087D6E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x8087D704u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8087D720: daObjKameck_c::postDraw (vtable 0x80973CC0 + 0x34) */
static void ok_postDraw(GM_CTX) {
    afterDraw__13dStageActor_cFi_800645E0(ctx, base); return;
}

/* 0x8087D730: daObjKameck_c::deleteReady (vtable 0x80973CC0 + 0x38) */
static void ok_deleteReady(GM_CTX) {
    R(3) = R(3) + 1456;
    hle_release__9dBg_ctr_cFv(ctx, base); return;
}

/* 0x8087D740: daObjKameck_c::doDelete (vtable 0x80973CC0 + 0x14) */
static void ok_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x8087D750: not read further (by use): no calls; fields + 1684 */
static void ok_7d750(GM_CTX) {
    R(4) = 0x80970000u;
    R(5) = gm_u32(R(3) + 1684);
    R(0) = gm_u32(OK_DATA_3530);
    if (CMPS(R(5), R(0)) >= 0) {
        R(3) = 0;
        return;
    }
    R(3) = gm_u32(R(3) + 1968);
    R(3) = gm_u32(R(3) + 8);
}

/* 0x8087D780: not read further (by use): no calls; fields + 1684 */
static void ok_7d780(GM_CTX) {
    R(4) = 0x80970000u;
    R(5) = gm_u32(R(3) + 1684);
    R(0) = gm_u32(OK_DATA_3530);
    if (CMPS(R(5), R(0)) >= 0) {
        R(3) = 0;
        return;
    }
    R(3) = gm_u32(R(3) + 1968);
    R(3) = gm_u32(R(3) + 12);
}

/* 0x8087D7B0: not read further (by use): no calls; fields + 0, + 96 */
static void ok_7d7b0(GM_CTX) {
    I2_FN(0x8087D7B0u);
    NV_R(31, OK_BSS_D688);
    NV_R(30, R(3));
    NV_R(29, R(4));
    R(0) = ld16(base, (R(4) + 8));
    if (CMPU(R(0), 0xD4u) == 0) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x8087D7F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(31) + 40;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x8087D808u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + 12);
            if (CMPS(R(0), 2) == 0) {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(4) = R(31) + 104;
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x8087D83Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                return;
            }
        }
    }
    R(0) = ld16(base, (R(29) + 8));
    if (CMPU(R(0), 0x51u) == 0) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = R(31) + 168;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x8087D864u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8087D880: not read further (by use): no calls; fields + 0, + 96 */
static void ok_7d880(GM_CTX) {
    I2_FN(0x8087D880u);
    NV_R(31, OK_BSS_D688);
    NV_R(30, R(3));
    R(0) = ld16(base, (R(4) + 8));
    if (CMPU(R(0), 0xD4u) == 0) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x8087D8BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(31) + 40;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x8087D8D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + 12);
            if (CMPS(R(0), 2) == 0) {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(4) = R(31) + 104;
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x8087D904u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x8087D920: not read further (by use): calls HurtMarioBecauseOfBeingSquashed; fields + 0, + 96 */
static void ok_7d920(GM_CTX) {
    I2_FN(0x8087D920u);
    NV_R(31, OK_BSS_D688);
    NV_R(30, R(3));
    NV_R(29, R(5));
    NV_R(28, R(4));
    R(0) = ld16(base, (R(4) + 8));
    if (CMPU(R(0), 0xD4u) == 0) {
        { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x8087D96Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(31) + 40;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x8087D980u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + 12);
            if (CMPS(R(0), 2) == 0) {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(4) = R(31) + 104;
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x8087D9B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                return;
            }
        }
    }
    R(0) = gm_u8(R(28) + 908);
    if (CMPU(R(0), 0x1u) != 0) {
        return;
    }
    R(3) = 0x80940000u;
    R(4) = OK_DATA_3530;
    LFS(0, F_0);
    LFS(1, R(4) + 1296);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        if (CMPS(R(29), 0) == 0) {
            R(3) = R(28);
            R(4) = R(30);
            R(5) = 5;
            BL(0x8087D9F8u, hle_HurtMarioBecauseOfBeingSquashed);
            return;
        }
    }
    R(3) = 0x80940000u;
    LFS(0, F_0);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        if (CMPU(R(29), 0x1u) == 0) {
            R(3) = R(28);
            R(4) = R(30);
            R(5) = 6;
            BL(0x8087DA24u, hle_HurtMarioBecauseOfBeingSquashed);
        }
    }
}

/* 0x8087DA50: not read further (by use): no calls */
static void ok_7da50(GM_CTX) {
    R(0) = cntlzw(R(5));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x8087DA60: not read further (by use): calls ok_7d050; fields + 1684, + 1968 */
static void ok_7da60(GM_CTX) {
    I2_FN(0x8087DA60u);
    gptr sp = gm_frame_sp;
    R(6) = 0x43300000u;
    R(4) = 0x80970000u;
    NV_R(31, R(3));
    R(5) = gm_u32(R(3) + 1684);
    R(0) = gm_u32(OK_DATA_3530);
    gm_set_u32(sp + 16, R(6));
    cr_cmp_s(ctx, 0, (int32_t)R(5), (int32_t)R(0));
    gm_set_u32(sp + 24, R(6));
    if (CR_BIT(ctx, 0)) {
        R(4) = R(4) + 13616;
        R(6) = gm_u32(R(3) + 1968);
        R(0) = gm_u32(R(4) + 1288);
        NV_R(28, 0x80940000u);
        NV_R(29, 0x80940000u);
        NV_R(30, 0x809A0000u);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        R(3) = gm_u32(R(6) + 8);
        R(5) = 0x809A0000u;
        { uint32_t ea_ = (R(28) - 24288); FU(5) = ld64(base, ea_); }
        R(4) = sp + 12;
        { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
        R(0) = R(3) ^ 0x80000000u;
        gm_set_u32(sp + 20, R(0));
        R(3) = sp + 8;
        FS(0, F(0) - F(5));
        LFS(3, R(29) - 24300);
        { uint32_t ea_ = sp + 16; FU(4) = ld64(base, ea_); }
        LFS(2, R(30) - 10616);
        FS(1, F(3) * F(0));
        LFS(0, R(5) - 10596);
        FS(4, F(4) - F(5));
        STFS(sp + 12, 1);
        FS(1, F(2) + F(0));
        R(0) = gm_u32(R(6) + 0);
        FS(0, F(3) * F(4));
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 20, R(0));
        FS(0, F(2) - F(0));
        { uint32_t ea_ = sp + 16; FU(2) = ld64(base, ea_); }
        STFS(sp + 8, 0);
        FS(0, F(2) - F(5));
        FS(0, F(3) * F(0));
        FS(1, F(0) + F(1));
        BL(0x8087DB30u, hle_fn_2_10F8A0);
        STFS(R(31) + AC_POS_X, 1);
        R(4) = R(30) - 10616;
        R(3) = gm_u32(R(31) + 1968);
        { uint32_t ea_ = (R(28) - 24288); FU(3) = ld64(base, ea_); }
        R(0) = gm_u32(R(3) + 4);
        LFS(1, R(29) - 24300);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        LFS(0, R(4) + 4);
        { uint32_t ea_ = sp + 24; FU(2) = ld64(base, ea_); }
        FS(2, F(2) - F(3));
        FS(1, F(1) * F(2));
        FS(0, F(0) + F(1));
        STFS(R(31) + AC_POS_Y, 0);
    }
}

/* 0x8087DB90: not read further (by use): no calls */
static void ok_7db90(GM_CTX) {
    STFS(R(3) + 5648, 1);
}

/* 0x8087DBA0: not read further (by use): no calls; fields + 5648 */
static void ok_7dba0(GM_CTX) {
    LFS(1, R(3) + 5648);
}

/* 0x8087DBB0: daObjKameck_c::initializeState_Wait (its StateID's, sinit) */
static void ok_initializeState_Wait(GM_CTX) {
    I2_FN(0x8087DBB0u);
    gptr sp = gm_frame_sp;
    R(4) = OK_DATA_3448;
    NV_R(31, R(3));
    R(3) = R(3) + 1344;
    BL(0x8087DBD4u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1412;
    R(4) = R(31) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    R(7) = 0;
    BL(0x8087DBF0u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 1412;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8087DC08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80940000u;
    R(3) = R(31) + 1412;
    LFS(1, F_1);
    R(4) = 0;
    BL(0x8087DC1Cu, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
    R(4) = 0x80940000u;
    R(3) = R(31) + 1456;
    LFS(0, F_0);
    STFS(R(31) + 5648, 0);
    BL(0x8087DC30u, hle_entry__9dBg_ctr_cFv);
}

/* 0x8087DC50: daObjKameck_c::executeState_Wait (its StateID's, sinit) */
static void ok_executeState_Wait(GM_CTX) {
    I2_FN(0x8087DC50u);
    NV_R(31, OK_BSS_D688);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1412);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1412;
    { ctx->lr = 0x8087DC84u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x8087DC8Cu, hle_fn_2_1102B0);
    R(0) = gm_u32(R(30) + 1672);
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30) + 1456;
        BL(0x8087DCA0u, hle_release__9dBg_ctr_cFv);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = R(31) + 168;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x8087DCB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(0) = gm_u32(R(31) + 12);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = 0x80940000u;
            LFS(0, F_0);
            STFS(R(30) + 5648, 0);
            return;
        }
        return;
    }
    R(3) = 0x80940000u;
    LFS(0, R(31) + 16);
    LFS(1, F_1);
    FS(0, F(1) - F(0));
    STFS(R(30) + 5648, 0);
}

/* 0x8087DD10: daObjKameck_c::finalizeState_Wait (its StateID's, sinit) */
static void ok_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x8087DD20: daObjKameck_c::initializeState_Change (its StateID's, sinit) */
static void ok_initializeState_Change(GM_CTX) {
    I2_FN(0x8087DD20u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1344;
    NV_R(30, OK_RO_A108);
    NV_R(29, OK_PROFILE);
    R(4) = R(29) + 128;
    BL(0x8087DD58u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(31) + 1412;
    R(4) = R(31) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    R(7) = 0;
    BL(0x8087DD74u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 1412;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8087DD8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(30) + 0);
    R(3) = R(31) + 1412;
    R(4) = 0;
    BL(0x8087DD9Cu, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
    R(4) = gm_u32(R(31) + 1968);
    R(5) = 0x43300000u;
    LFS(2, R(30) + 40);
    R(3) = R(31) + 1984;
    R(6) = gm_u32(R(4) + 12);
    R(0) = 0;
    R(7) = gm_u32(R(4) + 8);
    R(4) = R(6) ^ 0x80000000u;
    gm_set_u32(sp + 76, R(4));
    LFS(0, R(31) + AC_POS_Z);
    R(4) = R(7) ^ 0x80000000u;
    gm_set_u32(sp + 72, R(5));
    cr_cmp_s(ctx, 0, (int32_t)R(7), 2);
    FS(7, F(0) + F(2));
    { uint32_t ea_ = (R(30) + 24); FU(3) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 72; FU(0) = ld64(base, ea_); }
    gm_set_u32(sp + 84, R(4));
    FS(1, F(0) - F(3));
    LFS(6, R(30) + 16);
    gm_set_u32(sp + 80, R(5));
    LFS(4, R(30) + 12);
    FU(5) = FU(1) ^ 0x8000000000000000ull;
    { uint32_t ea_ = sp + 80; FU(0) = ld64(base, ea_); }
    STFS(sp + 52, 2);
    FS(3, F(0) - F(3));
    LFS(1, R(31) + AC_POS_Y);
    FS(5, F(6) * F(5));
    LFS(0, R(31) + AC_POS_X);
    FS(3, F(6) * F(3));
    gm_set_u32(sp + 24, R(7));
    FS(5, F(4) * F(5));
    gm_set_u32(sp + 28, R(6));
    FS(2, F(4) * F(3));
    FS(1, F(1) + F(5));
    STFS(sp + 48, 5);
    FS(0, F(0) + F(2));
    STFS(sp + 44, 2);
    STFS(sp + 56, 0);
    STFS(sp + 60, 1);
    STFS(sp + 64, 7);
    if (CR_BIT(ctx, 2)) {
        if (CMPS(R(6), 1) == 0) {
            R(0) = 1;
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_5 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(29) + 208;
        skip_5 = 1;
    }
    if (!skip_5) {
        R(0) = gm_u32(sp + 24);
        R(4) = 0;
        if (CMPS(R(0), 4) == 0) {
            R(0) = gm_u32(sp + 28);
            if (CMPS(R(0), 2) == 0) {
                R(4) = 1;
            }
        }
        if (CMPS(R(4), 0) != 0) {
            R(4) = R(29) + 224;
            skip_5 = 1;
        }
        if (!skip_5) {
            R(0) = gm_u32(sp + 24);
            R(4) = 0;
            if (CMPS(R(0), 6) == 0) {
                R(0) = gm_u32(sp + 28);
                if (CMPS(R(0), 2) == 0) {
                    R(4) = 1;
                }
            }
            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
            R(4) = R(29) + 120;
            if (!CR_BIT(ctx, 2)) {
                R(4) = R(29) + 240;
            }
        }
    }
    R(12) = gm_u32(R(3) + 0);
    R(6) = sp + 56;
    R(5) = 0;
    R(7) = 0;
    R(12) = gm_u32(R(12) + 160);
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x8087DEDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = R(31);
    R(3) = sp + 32;
    BL(0x8087DEE8u, hle_Actor_GetVec3WithValuesAdded);
    R(4) = 0x80430000u;
    R(3) = sp + 16;
    NV_R(29, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = sp + 32;
    BL(0x8087DEFCu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(29);
    R(5) = sp + 16;
    R(4) = 1424;
    R(6) = 0;
    BL(0x8087DF10u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(0) = 0;
    gm_set_u32(R(31) + 5652, R(0));
}

/* 0x8087DF40: daObjKameck_c::executeState_Change (its StateID's, sinit) */
static void ok_executeState_Change(GM_CTX) {
    I2_FN(0x8087DF40u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 272;
    R(12) = gm_u32(R(3) + 1412);
    R(6) = 0x43300000u;
    R(5) = gm_u32(R(3) + 1968);
    R(12) = gm_u32(R(12) + 20);
    R(4) = gm_u32(R(5) + 8);
    R(0) = gm_u32(R(5) + 12);
    NV_R(15, R(3));
    gm_set_u32(sp + 184, R(6));
    NV_R(24, OK_BSS_D688);
    NV_R(25, OK_PROFILE);
    NV_R(26, OK_RO_A108);
    gm_set_u32(sp + 192, R(6));
    gm_set_u32(sp + 40, R(4));
    gm_set_u32(sp + 44, R(0));
    ctx->ctr = R(12);
    R(3) = R(3) + 1412;
    { ctx->lr = 0x8087DFCCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(15);
    BL(0x8087DFD4u, hle_fn_2_1102B0);
    R(0) = gm_u32(R(15) + 1672);
    R(0) = R(0) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(15) + 1456;
        BL(0x8087DFE8u, hle_release__9dBg_ctr_cFv);
        R(12) = gm_u32(R(15) + FB_VTABLE);
        R(3) = R(15);
        R(4) = R(24) + 168;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x8087E000u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(11) = sp + 272;
        return;
    }
    R(3) = R(15) + 5652;
    NV_R(14, OK_DATA_3530);
    R(4) = R(25) + 256;
    R(0) = gm_u32(R(14) + 1312);
    R(5) = sp + 8;
    gm_set_u32(sp + 8, R(0));
    BL(0x8087E024u, hle_fn_2_60090);
    STFS(R(15) + 5648, 1);
    R(4) = R(15);
    R(3) = sp + 168;
    BL(0x8087E034u, hle_Actor_GetVec3WithValuesAdded);
    R(12) = gm_u32(R(15) + 1984);
    R(3) = R(15) + 1984;
    R(4) = sp + 168;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 176);
    R(6) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x8087E054u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u32(R(15) + 5652);
    R(0) = gm_u32(sp + 8);
    if (CMPS(R(4), R(0)) < 0) {
        R(3) = 0x55550000u;
        R(0) = R(3) + 21846;
        R(3) = (((int64_t)(int32_t)R(0) * (int32_t)R(4)) >> 32);
        R(0) = rotl32(R(3), 1) & 0x1u;
        R(0) = R(3) + R(0);
        R(0) = ((int32_t)R(0) * 3);
        R(0) = R(4) - R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            LFS(28, R(14) + 1316);
            BL(0x8087E08Cu, hle_fn_800B2F50);
            FS(27, F(28) * F(1));
            BL(0x8087E094u, hle_fn_800B2F50);
            FS(1, F(28) * F(1));
            LFS(0, R(26) + 4);
            STFS(sp + 100, 27);
            STFS(sp + 96, 1);
            STFS(sp + 104, 0);
            STFS(R(15) + 1700, 1);
            STFS(R(15) + 1704, 27);
            STFS(R(15) + 1708, 0);
        }
        LFS(1, R(15) + AC_POS_Z);
        LFS(0, R(15) + 1708);
        LFS(2, R(15) + AC_POS_Y);
        FS(3, F(1) + F(0));
        LFS(0, R(15) + 1704);
        LFS(1, R(15) + AC_POS_X);
        FS(2, F(2) + F(0));
        LFS(0, R(15) + 1700);
        STFS(sp + 92, 3);
        FS(0, F(1) + F(0));
        STFS(sp + 88, 2);
        STFS(sp + 84, 0);
        STFS(R(15) + AC_POS_X, 0);
        STFS(R(15) + AC_POS_Y, 2);
        STFS(R(15) + AC_POS_Z, 3);
    }
    R(0) = gm_u32(R(24) + 12);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    int skip_6 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 0) != 0) skip_6 = 1;
    }
    if (!skip_6) {
        R(12) = gm_u32(R(15) + 1984);
        R(3) = R(15) + 1984;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x8087E118u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(15) + FB_VTABLE);
        R(3) = R(15);
        R(4) = R(24) + 296;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x8087E130u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(11) = sp + 272;
        return;
    }
    R(3) = gm_u32(R(15) + 5652);
    R(0) = gm_u32(sp + 8);
    if (CMPS(R(3), R(0)) < 0) {
        R(11) = sp + 272;
        return;
    }
    NV_R(16, R(15));
    NV_R(17, R(15) + 2560);
    NV_R(18, 0);
    NV_R(14, 0);
    for (;;) {
        R(0) = gm_u32(R(15) + 2556);
        if (CMPS(R(18), R(0)) >= 0) break;
        GM_LOOP();
        gm_set_u32(R(16) + 5596, R(14));
        R(3) = R(17);
        R(12) = gm_u32(R(17) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x8087E170u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(16, R(16) + 4);
        NV_R(17, R(17) + 276);
        NV_R(18, R(18) + 1);
    }
    R(0) = 0;
    gm_set_u32(R(15) + 2556, R(0));
    R(3) = gm_u32(R(15) + 1968);
    NV_R(19, 0);
    R(0) = gm_u32(R(3) + 16);
    if (CMPS(R(0), 3) < 0) {
        R(0) = ((int32_t)R(0) * 144);
        R(3) = 0x80970000u;
        NV_R(14, R(3) + 13616);
        R(3) = R(14) + R(0);
        NV_R(16, gm_u32(R(3) + 1356));
        BL(0x8087E1BCu, hle_fn_800B2EF0);
        LFS(2, R(26) + 4);
        R(5) = 0;
        R(4) = 0;
        for (;;) {                              /* (entered at its test: up to + 1356's count, at most 7) */
            if (CMPS(R(5), R(16)) >= 0) break;
            if (CMPS(R(5), 7) >= 0) break;
            GM_LOOP();
            R(3) = gm_u32(R(15) + 1968);
            R(0) = gm_u32(R(3) + 16);
            R(0) = ((int32_t)R(0) * 144);
            R(0) = R(14) + R(0);
            R(3) = R(0) + R(4);
            R(3) = R(3) + 1360;
            LFS(0, R(3) + 16);
            FS(2, F(2) + F(0));
            cr_fcmp(ctx, 0, F(2), F(1));
            if (CR_BIT(ctx, 1)) {
                NV_R(19, R(3));
                break;
            }
            R(4) = R(4) + 20;
            R(5) = R(5) + 1;
        }
    }
    if (CMPS(R(19), 0) != 0) {
        NV_R(18, gm_u32(R(19) + 0));
        R(8) = 0;
        cr_cmp_s(ctx, 1, (int32_t)R(18), 0);
        if (CR_BIT(ctx, 5)) {
            cr_cmp_s(ctx, 0, (int32_t)R(18), 8);
            R(4) = R(18) - 8;
            if (CR_BIT(ctx, 1)) {
                R(5) = 0;
                if (!CR_BIT(ctx, 4)) {
                    R(3) = 0x80000000u;
                    R(0) = R(3) - 2;
                    if (CMPS(R(18), R(0)) <= 0) {
                        R(5) = 1;
                    }
                }
                if (CMPS(R(5), 0) != 0) {
                    R(0) = R(4) + 7;
                    R(7) = sp + 156;
                    R(0) = rotl32(R(0), 29) & 0x1FFFFFFFu;
                    ctx->ctr = R(0);
                    if (CMPS(R(4), 0) > 0) {
                        for (;;) {
                            gm_set_u32(R(7) + 0, R(8));
                            R(3) = R(8) + 1;
                            R(0) = R(8) + 2;
                            R(6) = R(8) + 3;
                            gm_set_u32(R(7) + 4, R(3));
                            R(5) = R(8) + 4;
                            R(4) = R(8) + 5;
                            R(3) = R(8) + 6;
                            gm_set_u32(R(7) + 8, R(0));
                            R(0) = R(8) + 7;
                            R(8) = R(8) + 8;
                            gm_set_u32(R(7) + 12, R(6));
                            gm_set_u32(R(7) + 16, R(5));
                            gm_set_u32(R(7) + 20, R(4));
                            gm_set_u32(R(7) + 24, R(3));
                            gm_set_u32(R(7) + 28, R(0));
                            R(7) = R(7) + 32;
                            ctx->ctr--;
                            if (!(ctx->ctr != 0)) break;
                            GM_LOOP();
                        }
                    }
                }
            }
            R(3) = rotl32(R(8), 2) & 0xFFFFFFFCu;
            R(4) = sp + 156;
            R(0) = R(18) - R(8);
            R(4) = R(4) + R(3);
            ctx->ctr = R(0);
            if (CMPS(R(8), R(18)) < 0) {
                for (;;) {
                    gm_set_u32(R(4) + 0, R(8));
                    R(4) = R(4) + 4;
                    R(8) = R(8) + 1;
                    ctx->ctr--;
                    if (!(ctx->ctr != 0)) break;
                    GM_LOOP();
                }
            }
        }
        NV_R(14, sp + 156);
        NV_R(16, 0);
        for (;;) {
            if (CMPS(R(16), R(18)) >= 0) break;
            GM_LOOP();
            R(3) = R(18);
            BL(0x8087E2FCu, hle_fn_800B2ED0);
            R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
            R(4) = sp + 156;
            R(3) = R(14);
            R(4) = R(4) + R(0);
            BL(0x8087E310u, hle_fn_2_5E320);
            NV_R(14, R(14) + 4);
            NV_R(16, R(16) + 1);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(18), 0);
        NV_R(17, 0);
        if (CR_BIT(ctx, 1)) {
            R(0) = gm_u32(sp + 40);
            R(4) = 0x80AD0000u;
            R(3) = 0x80970000u;
            NV_R(21, gm_u32(sp + 44));
            NV_R(20, gm_u32(OK_BSS_E558));
            NV_R(23, R(19));
            LFS(27, R(26) + 40);
            NV_R(22, sp + 156);
            { uint32_t ea_ = (R(26) + 24); FU(28) = ld64(base, ea_); }
            NV_R(28, R(3) + 13616);
            LFS(29, R(26) + 16);
            NV_R(31, R(24) + 0);
            LFS(30, R(26) + 12);
            NV_R(29, R(0) ^ 0x80000000u);
            LFS(31, R(26) + 4);
            NV_R(30, R(18) ^ 0x80000000u);
            NV_R(14, 0x8000000u);
            for (;;) {
                if (CMPS(R(17), R(18)) >= 0) break;
                GM_LOOP();
                R(4) = gm_u32(R(15) + 1968);
                R(5) = R(28) + 1792;
                NV_R(27, ld16(base, (R(23) + 4)));
                R(0) = gm_u32(R(4) + 12);
                R(3) = gm_u32(R(4) + 8);
                gm_set_u32(sp + 36, R(0));
                R(0) = 10;
                gm_set_u32(sp + 32, R(3));
                ctx->ctr = R(0);
                for (;;) {
                    R(0) = ld16(base, (R(5) + 0));
                    if (CMPU(R(27), R(0)) == 0) {
                        R(3) = gm_u32(R(5) + 4);
                        R(0) = gm_u32(R(5) + 8);
                        gm_set_u32(sp + 32, R(3));
                        gm_set_u32(sp + 36, R(0));
                    } else {
                        R(5) = R(5) + 12;
                        ctx->ctr--;
                        if ((ctx->ctr != 0)) { GM_LOOP(); continue; }
                    }
                    break;
                }
                R(4) = gm_u32(sp + 36);
                gm_set_u32(sp + 196, R(29));
                R(3) = R(21) + R(4);
                R(0) = gm_u32(R(22) + 0);
                R(3) = R(3) ^ 0x80000000u;
                gm_set_u32(sp + 188, R(3));
                { uint32_t ea_ = sp + 192; FU(0) = ld64(base, ea_); }
                R(0) = R(0) ^ 0x80000000u;
                { uint32_t ea_ = sp + 184; FU(1) = ld64(base, ea_); }
                gm_set_u32(sp + 196, R(0));
                FS(2, F(0) - F(28));
                FS(3, F(1) - F(28));
                R(0) = gm_u32(sp + 32);
                gm_set_u32(sp + 188, R(30));
                { uint32_t ea_ = sp + 192; FU(0) = ld64(base, ea_); }
                R(0) = R(0) ^ 0x80000000u;
                { uint32_t ea_ = sp + 184; FU(1) = ld64(base, ea_); }
                FS(6, F(0) - F(28));
                LFS(5, R(15) + AC_POS_Z);
                FS(0, F(1) - F(28));
                gm_set_u32(sp + 188, R(0));
                FU(3) = FU(3) ^ 0x8000000000000000ull;
                LFS(4, R(15) + AC_POS_Y);
                FS(7, F(2) / F(0));
                { uint32_t ea_ = sp + 184; FU(1) = ld64(base, ea_); }
                LFS(2, R(24) + 0);
                LFS(0, R(28) + 1320);
                STFS(sp + 80, 31);
                FS(6, F(29) + F(6));
                FS(1, F(1) - F(28));
                FS(8, F(29) * F(3));
                LFS(3, R(15) + AC_POS_X);
                FS(6, F(7) * F(6));
                FS(7, F(5) + F(31));
                FS(1, F(29) * F(1));
                FS(5, F(30) * F(6));
                STFS(sp + 152, 7);
                FS(8, F(30) * F(8));
                FS(1, F(30) * F(1));
                STFS(sp + 72, 5);
                FS(6, F(3) + F(5));
                FS(0, F(2) + F(0));
                STFS(sp + 76, 8);
                FS(3, F(4) + F(8));
                FS(1, F(6) - F(1));
                STFS(sp + 144, 6);
                STFS(sp + 148, 3);
                if (wm_fge(GM_PASS, 1, 0)) {
                    gm_set_u32(sp + 196, R(0));
                    LFS(0, R(28) + 1328);
                    { uint32_t ea_ = sp + 192; FU(1) = ld64(base, ea_); }
                    FS(0, F(2) + F(0));
                    FS(1, F(1) - F(28));
                    FS(1, F(29) * F(1));
                    FS(1, F(30) * F(1));
                    FS(1, F(6) + F(1));
                    if (wm_fle(GM_PASS, 1, 0)) {
                        R(0) = R(4) ^ 0x80000000u;
                        gm_set_u32(sp + 188, R(0));
                        LFS(2, R(31) + 4);
                        { uint32_t ea_ = sp + 184; FU(1) = ld64(base, ea_); }
                        LFS(0, R(28) + 1324);
                        FS(1, F(1) - F(28));
                        FS(0, F(2) + F(0));
                        FS(1, F(29) * F(1));
                        FS(1, F(30) * F(1));
                        FS(1, F(3) - F(1));
                        if (wm_fge(GM_PASS, 1, 0)) {
                            gm_set_u32(sp + 196, R(0));
                            LFS(0, R(28) + 1332);
                            { uint32_t ea_ = sp + 192; FU(1) = ld64(base, ea_); }
                            FS(0, F(2) + F(0));
                            FS(1, F(1) - F(28));
                            FS(1, F(29) * F(1));
                            FS(1, F(30) * F(1));
                            FS(1, F(3) + F(1));
                            if (wm_fle(GM_PASS, 1, 0)) {
                                cr_cmp_u(ctx, 0, R(27), 0x51u);
                                R(4) = 0;
                                int skip_7 = 0;
                                if (CR_BIT(ctx, 2)) {
                                    R(4) = 2;
                                    skip_7 = 1;
                                }
                                if (!skip_7) {
                                    if (CMPU(R(27), 0x36u) == 0) {
                                        R(4) = 1;
                                        skip_7 = 1;
                                    }
                                    if (!skip_7) {
                                        if (CMPU(R(27), 0x15Cu) == 0) {
                                            R(4) = 1;
                                            skip_7 = 1;
                                        }
                                        if (!skip_7) {
                                            if (CMPU(R(27), 0x3Cu) == 0) {
                                                R(4) = R(14) + 8;
                                            }
                                        }
                                    }
                                }
                                R(3) = R(27);
                                R(5) = sp + 144;
                                R(6) = 0;
                                R(7) = 0;
                                BL(0x8087E568u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
                                LFS(1, R(3) + 176);
                                NV_R(16, R(3));
                                LFS(0, R(3) + 172);
                                cr_cmp_u(ctx, 0, R(27), 0x51u);
                                STFS(sp + 132, 0);
                                R(4) = R(25) + 280;
                                STFS(sp + 136, 1);
                                STFS(sp + 140, 27);
                                R(0) = gm_u32(R(15) + 2556);
                                R(5) = gm_u32(R(3) + 0);
                                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                                R(3) = R(15) + R(0);
                                gm_set_u32(R(3) + 5596, R(5));
                                R(0) = gm_u32(R(15) + 2556);
                                R(0) = ((int32_t)R(0) * 276);
                                R(3) = R(15) + R(0);
                                R(3) = R(3) + 2560;
                                if (CR_BIT(ctx, 2)) {
                                    R(4) = R(25) + 260;
                                }
                                R(12) = gm_u32(R(3) + 0);
                                R(6) = sp + 132;
                                R(5) = 0;
                                R(7) = 0;
                                R(12) = gm_u32(R(12) + 160);
                                R(8) = 0;
                                ctx->ctr = R(12);
                                { ctx->lr = 0x8087E5D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                R(3) = gm_u32(R(15) + 2556);
                                R(0) = -1;
                                cr_cmp_u(ctx, 0, R(27), 0x85u);
                                gm_set_u32(R(15) + 5640, R(0));
                                R(0) = R(3) + 1;
                                gm_set_u32(R(15) + 2556, R(0));
                                if (CR_BIT(ctx, 2)) {
                                    R(0) = gm_u32(R(16) + 1516);
                                    if (CMPS(R(0), 0) < 0) {
                                        gm_set_u32(R(16) + 1516, R(20));
                                        R(3) = R(16) + 1472;
                                        LFS(1, R(26) + 4);
                                        R(4) = 0;
                                        BL(0x8087E610u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
                                        R(12) = gm_u32(R(16) + 96);
                                        R(3) = R(16);
                                        R(12) = gm_u32(R(12) + 212);
                                        R(4) = OK_BSS_2AC8;
                                        ctx->ctr = R(12);
                                        { ctx->lr = 0x8087E62Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                                    }
                                }
                            }
                        }
                    }
                }
                NV_R(23, R(23) + 2);
                NV_R(22, R(22) + 4);
                NV_R(17, R(17) + 1);
            }
        }
        R(0) = gm_u32(R(19) + 12);
        if (CMPS(R(0), 0) > 0) {
            R(8) = gm_u32(R(15) + 1968);
            R(3) = R(26) + 48;
            R(6) = gm_u32(R(3) + 4);
            R(5) = gm_u32(R(8) + 12);
            R(4) = OK_DATA_3530;
            R(7) = gm_u32(R(26) + 48);
            R(3) = gm_u32(R(8) + 8);
            R(5) = R(5) + R(6);
            R(5) = R(5) ^ 0x80000000u;
            gm_set_u32(sp + 188, R(5));
            LFS(8, R(26) + 56);
            R(3) = R(3) ^ 0x80000000u;
            LFS(0, R(15) + AC_POS_Z);
            R(0) = R(7) ^ 0x80000000u;
            { uint32_t ea_ = sp + 184; FU(1) = ld64(base, ea_); }
            { uint32_t ea_ = (R(26) + 24); FU(2) = ld64(base, ea_); }
            FS(11, F(0) + F(8));
            gm_set_u32(sp + 196, R(3));
            FS(5, F(1) - F(2));
            LFS(1, R(26) + 16);
            { uint32_t ea_ = sp + 192; FU(0) = ld64(base, ea_); }
            gm_set_u32(sp + 188, R(0));
            FS(4, F(0) - F(2));
            LFS(0, R(26) + 12);
            { uint32_t ea_ = sp + 184; FU(3) = ld64(base, ea_); }
            FU(6) = FU(5) ^ 0x8000000000000000ull;
            LFS(5, R(15) + AC_POS_X);
            FS(4, F(1) * F(4));
            FS(3, F(3) - F(2));
            LFS(7, R(15) + AC_POS_Y);
            FS(9, F(1) * F(6));
            LFS(6, R(24) + 0);
            FS(10, F(0) * F(4));
            FS(4, F(1) * F(3));
            FS(9, F(0) * F(9));
            LFS(3, R(4) + 1320);
            FS(12, F(5) + F(10));
            gm_set_u32(sp + 24, R(7));
            FS(5, F(0) * F(4));
            FS(4, F(6) + F(3));
            FS(3, F(7) + F(9));
            gm_set_u32(sp + 28, R(6));
            FS(5, F(12) - F(5));
            STFS(sp + 60, 10);
            cr_fcmp(ctx, 0, F(5), F(4));
            STFS(sp + 64, 9);
            STFS(sp + 68, 8);
            STFS(sp + 120, 12);
            STFS(sp + 124, 3);
            STFS(sp + 128, 11);
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                gm_set_u32(sp + 196, R(0));
                LFS(4, R(4) + 1328);
                { uint32_t ea_ = sp + 192; FU(5) = ld64(base, ea_); }
                FS(4, F(6) + F(4));
                FS(5, F(5) - F(2));
                FS(5, F(1) * F(5));
                FS(5, F(0) * F(5));
                FS(5, F(12) + F(5));
                if (wm_fle(GM_PASS, 5, 4)) {
                    R(0) = R(6) ^ 0x80000000u;
                    gm_set_u32(sp + 188, R(0));
                    R(3) = R(24) + 0;
                    LFS(4, R(4) + 1324);
                    { uint32_t ea_ = sp + 184; FU(5) = ld64(base, ea_); }
                    LFS(6, R(3) + 4);
                    FS(5, F(5) - F(2));
                    FS(4, F(6) + F(4));
                    FS(5, F(1) * F(5));
                    FS(5, F(0) * F(5));
                    FS(5, F(3) - F(5));
                    if (wm_fge(GM_PASS, 5, 4)) {
                        gm_set_u32(sp + 196, R(0));
                        LFS(4, R(4) + 1332);
                        { uint32_t ea_ = sp + 192; FU(5) = ld64(base, ea_); }
                        FS(4, F(6) + F(4));
                        FS(2, F(5) - F(2));
                        FS(1, F(1) * F(2));
                        FS(0, F(0) * F(1));
                        FS(0, F(3) + F(0));
                        if (wm_fle(GM_PASS, 0, 4)) {
                            LFS(28, R(26) + 40);
                            NV_R(16, 0);
                            NV_R(14, 0);
                            for (;;) {
                                R(0) = gm_u32(R(19) + 12);
                                if (CMPS(R(16), R(0)) >= 0) break;
                                GM_LOOP();
                                R(7) = gm_u8(R(15) + 911);
                                R(4) = R(14) | 0xCu;
                                R(5) = sp + 120;
                                R(3) = 401;
                                R(6) = 0;
                                BL(0x8087E7D8u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
                                LFS(1, R(3) + 176);
                                R(4) = R(25) + 300;
                                LFS(0, R(3) + 172);
                                R(6) = sp + 108;
                                STFS(sp + 108, 0);
                                R(5) = 0;
                                R(7) = 0;
                                R(8) = 0;
                                STFS(sp + 112, 1);
                                STFS(sp + 116, 28);
                                R(0) = gm_u32(R(15) + 2556);
                                R(9) = gm_u32(R(3) + 0);
                                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                                R(3) = R(15) + R(0);
                                gm_set_u32(R(3) + 5596, R(9));
                                R(0) = gm_u32(R(15) + 2556);
                                R(0) = ((int32_t)R(0) * 276);
                                R(3) = R(15) + R(0);
                                { uint32_t ea_ = R(3) + 2560; R(12) = ld32(base, ea_); R(3) = ea_; }
                                R(12) = gm_u32(R(12) + 160);
                                ctx->ctr = R(12);
                                { ctx->lr = 0x8087E830u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                R(3) = gm_u32(R(15) + 2556);
                                NV_R(14, R(14) + 16);
                                NV_R(16, R(16) + 1);
                                R(0) = R(3) + 1;
                                gm_set_u32(R(15) + 2556, R(0));
                            }
                        }
                    }
                }
            }
        }
    }
    R(3) = R(15) + 1456;
    BL(0x8087E858u, hle_release__9dBg_ctr_cFv);
    R(4) = R(15);
    R(3) = sp + 48;
    BL(0x8087E864u, hle_Actor_GetVec3WithValuesAdded);
    R(4) = 0x80430000u;
    R(3) = sp + 16;
    NV_R(14, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = sp + 48;
    BL(0x8087E878u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(14);
    R(5) = sp + 16;
    R(4) = 1425;
    R(6) = 0;
    BL(0x8087E88Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(12) = gm_u32(R(15) + FB_VTABLE);
    R(3) = R(15);
    R(4) = R(24) + 232;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x8087E8A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 272;
}

/* 0x8087E8F0: daObjKameck_c::finalizeState_Change (its StateID's, sinit) */
static void ok_finalizeState_Change(GM_CTX) {
    return;
}

/* 0x8087E900: daObjKameck_c::initializeState_Crash (its StateID's, sinit) */
static void ok_initializeState_Crash(GM_CTX) {
    I2_FN(0x8087E900u);
    gptr sp = gm_frame_sp;
    NV_R(31, OK_PROFILE);
    NV_R(30, R(3));
    R(4) = R(30);
    R(6) = gm_u32(R(3) + 1968);
    R(3) = sp + 48;
    R(5) = gm_u32(R(6) + 8);
    R(0) = gm_u32(R(6) + 12);
    gm_set_u32(sp + 16, R(5));
    gm_set_u32(sp + 20, R(0));
    BL(0x8087E940u, hle_Actor_GetVec3WithValuesAdded);
    R(0) = gm_u32(sp + 16);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24856);
    R(4) = sp + 48;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    R(5) = 0;
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(sp + 20);
        if (CMPS(R(0), 1) == 0) {
            R(5) = 1;
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    int skip_8 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(5) = 7;
        skip_8 = 1;
    }
    if (!skip_8) {
        R(0) = gm_u32(sp + 16);
        R(5) = 0;
        if (CMPS(R(0), 4) == 0) {
            R(0) = gm_u32(sp + 20);
            if (CMPS(R(0), 2) == 0) {
                R(5) = 1;
            }
        }
        if (CMPS(R(5), 0) != 0) {
            R(5) = 8;
            skip_8 = 1;
        }
        if (!skip_8) {
            R(0) = gm_u32(sp + 16);
            R(5) = 0;
            if (CMPS(R(0), 6) == 0) {
                R(0) = gm_u32(sp + 20);
                if (CMPS(R(0), 2) == 0) {
                    R(5) = 1;
                }
            }
            R(0) = (uint32_t)-(int32_t)R(5);
            R(0) = R(0) | R(5);
            { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(0) = (v_ >> 31); }
            R(5) = R(0) & 0x9u;
            CR0(ctx, R(5));
        }
    }
    R(6) = -1;
    BL(0x8087E9E4u, fn_80092830);
    R(0) = gm_u32(sp + 16);
    R(3) = sp + 36;
    R(4) = R(30) + 1348;
    R(5) = 0;
    if (CMPS(R(0), 2) == 0) {
        R(0) = gm_u32(sp + 20);
        if (CMPS(R(0), 1) == 0) {
            R(5) = 1;
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    int skip_9 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(5) = R(31) + 60;
        skip_9 = 1;
    }
    if (!skip_9) {
        R(0) = gm_u32(sp + 16);
        R(5) = 0;
        if (CMPS(R(0), 4) == 0) {
            R(0) = gm_u32(sp + 20);
            if (CMPS(R(0), 2) == 0) {
                R(5) = 1;
            }
        }
        if (CMPS(R(5), 0) != 0) {
            R(5) = R(31) + 80;
            skip_9 = 1;
        }
        if (!skip_9) {
            R(0) = gm_u32(sp + 16);
            R(5) = 0;
            if (CMPS(R(0), 6) == 0) {
                R(0) = gm_u32(sp + 20);
                if (CMPS(R(0), 2) == 0) {
                    R(5) = 1;
                }
            }
            cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
            R(5) = R(31) + 120;
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(31) + 100;
            }
        }
    }
    R(6) = D_80377DC8;
    BL(0x8087EA88u, fn_800E78E0);
    R(0) = gm_u32(sp + 16);
    R(3) = 0;
    LFS(2, sp + 36);
    LFS(1, sp + 40);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    LFS(0, sp + 44);
    STFS(sp + 48, 2);
    STFS(sp + 52, 1);
    STFS(sp + 56, 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(sp + 20);
        if (CMPS(R(0), 1) == 0) {
            R(3) = 1;
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    int skip_10 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31) + 312;
        skip_10 = 1;
    }
    if (!skip_10) {
        R(0) = gm_u32(sp + 16);
        R(3) = 0;
        if (CMPS(R(0), 4) == 0) {
            R(0) = gm_u32(sp + 20);
            if (CMPS(R(0), 2) == 0) {
                R(3) = 1;
            }
        }
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31) + 328;
            skip_10 = 1;
        }
        if (!skip_10) {
            R(0) = gm_u32(sp + 16);
            R(3) = 0;
            if (CMPS(R(0), 6) == 0) {
                R(0) = gm_u32(sp + 20);
                if (CMPS(R(0), 2) == 0) {
                    R(3) = 1;
                }
            }
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            R(3) = R(31) + 120;
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31) + 344;
            }
        }
    }
    R(5) = sp + 48;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x8087EB44u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = R(30) + 1456;
    BL(0x8087EB4Cu, hle_release__9dBg_ctr_cFv);
    R(3) = 0x80940000u;
    R(4) = R(30);
    LFS(0, F_0);
    R(3) = sp + 24;
    STFS(R(30) + 5648, 0);
    BL(0x8087EB64u, hle_Actor_GetVec3WithValuesAdded);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = sp + 24;
    BL(0x8087EB78u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = sp + 8;
    R(4) = 1426;
    R(6) = 0;
    BL(0x8087EB8Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x8087EBB0: daObjKameck_c::executeState_Crash (its StateID's, sinit) */
static void ok_executeState_Crash(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = OK_SID_DIE;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8087EBD0: daObjKameck_c::finalizeState_Crash (its StateID's, sinit) */
static void ok_finalizeState_Crash(GM_CTX) {
    return;
}

/* 0x8087EBE0: daObjKameck_c::initializeState_Die (its StateID's, sinit) */
static void ok_initializeState_Die(GM_CTX) {
    I2_FN(0x8087EBE0u);
    NV_R(31, R(3));
    R(3) = R(3) + 1456;
    BL(0x8087EBFCu, hle_release__9dBg_ctr_cFv);
    R(3) = 0x80940000u;
    LFS(0, F_0);
    STFS(R(31) + 5648, 0);
}

/* 0x8087EC20: daObjKameck_c::executeState_Die (its StateID's, sinit) */
static void ok_executeState_Die(GM_CTX) {
    I2_FN(0x8087EC20u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80970000u;
    NV_R(30, R(3));
    R(5) = gm_u32(R(3) + 1684);
    R(0) = gm_u32(OK_DATA_3530);
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    cr_cmp_s(ctx, 0, (int32_t)R(5), (int32_t)R(0));
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    if (CR_BIT(ctx, 0)) {
        BL(0x8087EC70u, hle_fn_2_1102B0);
    }
    R(3) = 0x80940000u;
    R(4) = OK_DATA_3530;
    LFS(0, F_0);
    LFS(2, R(4) + 1296);
    R(0) = 0;
    cr_fcmp(ctx, 0, F(2), F(0));
    int skip_11 = 0;
    if (CR_BIT(ctx, 0)) {
        LFS(1, sp + 8);
        LFS(0, R(30) + AC_POS_X);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) skip_11 = 1;
    }
    int skip_12 = 0;
    if (!skip_11) {
        R(3) = 0x80940000u;
        LFS(0, F_0);
        cr_fcmp(ctx, 0, F(2), F(0));
        if (!CR_BIT(ctx, 1)) {
            skip_12 = 1;
        }
        if (!skip_12) {
            LFS(1, sp + 8);
            LFS(0, R(30) + AC_POS_X);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 1)) {
                skip_12 = 1;
            }
        }
    }
    if (!skip_12) {
        R(0) = 1;
    }
    NV_R(31, 0x80970000u);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(3) = R(31) + 13616;
    LFS(31, R(3) + 1340);
    if (!CR_BIT(ctx, 2)) {
        BL(0x8087ECDCu, hle_fn_800B2EF0);
        cr_fcmp(ctx, 0, F(1), F(31));
        if (CR_BIT(ctx, 0)) {
            R(3) = gm_u32(R(30) + 1684);
            R(0) = gm_u32(R(31) + 13616);
            if (CMPS(R(3), R(0)) < 0) {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 212);
                R(4) = OK_SID_WAIT;
                ctx->ctr = R(12);
                { ctx->lr = 0x8087ED10u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x8087ED30: daObjKameck_c::finalizeState_Die (its StateID's, sinit) */
static void ok_finalizeState_Die(GM_CTX) {
    return;
}

/* 0x8087ED40: daObjKameck_c::initializeState_Brake (its StateID's, sinit) */
static void ok_initializeState_Brake(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 5652, R(0));
}

/* 0x8087ED50: daObjKameck_c::executeState_Brake (its StateID's, sinit) */
static void ok_executeState_Brake(GM_CTX) {
    I2_FN(0x8087ED50u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1412);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1412;
    { ctx->lr = 0x8087ED78u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x8087ED80u, hle_fn_2_1102B0);
    R(0) = 0x43300000u;
    R(3) = OK_DATA_3530;
    R(5) = 0x80940000u;
    R(6) = gm_u32(R(3) + 1308);
    R(4) = 0x80940000u;
    gm_set_u32(sp + 8, R(0));
    R(3) = 0x80940000u;
    R(0) = R(6) ^ 0x80000000u;
    { uint32_t ea_ = (R(5) - 24288); FU(3) = ld64(base, ea_); }
    gm_set_u32(sp + 12, R(0));
    LFS(2, R(4) - 24312);
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    LFS(1, R(31) + 5648);
    FS(3, F(0) - F(3));
    LFS(0, R(3) - 24308);
    FS(2, F(2) / F(3));
    FS(2, F(1) - F(2));
    cr_fcmp(ctx, 0, F(0), F(2));
    if (!CR_BIT(ctx, 0)) {
        FU(2) = FU(0);
    }
    R(3) = 0x80940000u;
    F(1) = frsp(F(2));
    LFS(0, F_0);
    STFS(R(31) + 5648, 2);
    if (wm_fle(GM_PASS, 1, 0)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = OK_SID_WAIT;
        ctx->ctr = R(12);
        { ctx->lr = 0x8087EE10u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x8087EE30: daObjKameck_c::finalizeState_Brake (its StateID's, sinit) */
static void ok_finalizeState_Brake(GM_CTX) {
    return;
}

/* 0x8087EE40: daObjKameck_c::dtor (vtable 0x80973CC0 + 0x48) */
static void ok_dtor(GM_CTX) {
    I2_FN(0x8087EE40u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, 0x807B0000u);
        R(5) = 276;
        R(4) = R(31) - 2848;
        R(6) = 11;
        R(3) = R(3) + 2560;
        BL(0x8087EE80u, __destroy_arr_802DCA98);
        R(3) = R(29) + 2260;
        R(4) = D_807797B0;
        R(5) = 296;
        R(6) = 1;
        BL(0x8087EE98u, __destroy_arr_802DCA98);
        R(3) = R(29) + 1984;
        R(4) = R(31) - 2848;
        R(5) = 276;
        R(6) = 1;
        BL(0x8087EEACu, __destroy_arr_802DCA98);
        R(3) = R(29) + 1456;
        R(4) = -1;
        BL(0x8087EEB8u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(29) + 1412;
        R(4) = -1;
        BL(0x8087EEC4u, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(29) + 1348;
        R(4) = -1;
        BL(0x8087EED0u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1316;
        R(4) = -1;
        BL(0x8087EEDCu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x8087EEE8u, hle___dt__5dEn_cFv);
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x8087EEF8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x8087EF20: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ok_sinit(GM_CTX) {
    I2_FN(0x8087EF20u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 240;
    R(7) = 0x80370000u;
    NV_R(28, OK_PROFILE);
    R(4) = R(7) + 32200;
    LFS(2, D_80377DC8);
    NV_R(27, OK_BSS_D688);
    R(3) = R(28) + 3120;
    R(6) = R(28) + 3132;
    R(5) = R(28) + 3144;
    NV_R(26, gm_u32(R(28) + 3120));
    R(12) = gm_u32(R(3) + 4);
    NV_R(30, R(27) + 0);
    R(11) = gm_u32(R(3) + 8);
    NV_R(29, OK_RO_A108);
    LFS(0, R(4) + 8);
    R(3) = R(27) + 40;
    LFS(1, R(4) + 4);
    R(4) = R(28) + 3300;
    R(10) = gm_u32(R(28) + 3132);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 3144);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    STFS(R(27) + 0, 2);
    STFS(R(30) + 4, 1);
    STFS(R(30) + 8, 0);
    gm_set_u32(sp + 176, R(26));
    gm_set_u32(sp + 180, R(12));
    gm_set_u32(sp + 184, R(11));
    gm_set_u32(sp + 188, R(10));
    gm_set_u32(sp + 192, R(9));
    gm_set_u32(sp + 196, R(8));
    gm_set_u32(sp + 200, R(7));
    gm_set_u32(sp + 204, R(6));
    gm_set_u32(sp + 208, R(0));
    BL(0x8087EFD0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 40;
    NV_R(26, gm_u32(sp + 200));
    NV_R(30, OK_DATA_4144);
    R(12) = gm_u32(sp + 204);
    NV_R(31, 0x80880000u);
    R(11) = gm_u32(sp + 208);
    R(4) = R(31) - 3168;
    R(10) = gm_u32(sp + 188);
    R(5) = R(27) + 28;
    R(9) = gm_u32(sp + 192);
    R(8) = gm_u32(sp + 196);
    R(7) = gm_u32(sp + 176);
    R(6) = gm_u32(sp + 180);
    R(0) = gm_u32(sp + 184);
    gm_set_u32(R(27) + 40, R(30));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8087F038u, __register_global_object_8076D820);
    R(3) = R(28) + 3156;
    R(6) = R(28) + 3168;
    R(5) = R(28) + 3180;
    NV_R(26, gm_u32(R(28) + 3156));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 3328;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(27) + 104;
    R(10) = gm_u32(R(28) + 3168);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 3180);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 140, R(26));
    gm_set_u32(sp + 144, R(12));
    gm_set_u32(sp + 148, R(11));
    gm_set_u32(sp + 152, R(10));
    gm_set_u32(sp + 156, R(9));
    gm_set_u32(sp + 160, R(8));
    gm_set_u32(sp + 164, R(7));
    gm_set_u32(sp + 168, R(6));
    gm_set_u32(sp + 172, R(0));
    BL(0x8087F098u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 104;
    NV_R(26, gm_u32(sp + 164));
    R(12) = gm_u32(sp + 168);
    R(4) = R(31) - 3168;
    R(11) = gm_u32(sp + 172);
    R(5) = R(27) + 88;
    R(10) = gm_u32(sp + 152);
    R(9) = gm_u32(sp + 156);
    R(8) = gm_u32(sp + 160);
    R(7) = gm_u32(sp + 140);
    R(6) = gm_u32(sp + 144);
    R(0) = gm_u32(sp + 148);
    gm_set_u32(R(27) + 104, R(30));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8087F0F4u, __register_global_object_8076D820);
    R(3) = R(28) + 3192;
    R(6) = R(28) + 3204;
    R(5) = R(28) + 3216;
    NV_R(26, gm_u32(R(28) + 3192));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 3360;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(27) + 168;
    R(10) = gm_u32(R(28) + 3204);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 3216);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 104, R(26));
    gm_set_u32(sp + 108, R(12));
    gm_set_u32(sp + 112, R(11));
    gm_set_u32(sp + 116, R(10));
    gm_set_u32(sp + 120, R(9));
    gm_set_u32(sp + 124, R(8));
    gm_set_u32(sp + 128, R(7));
    gm_set_u32(sp + 132, R(6));
    gm_set_u32(sp + 136, R(0));
    BL(0x8087F154u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 168;
    NV_R(26, gm_u32(sp + 128));
    R(12) = gm_u32(sp + 132);
    R(4) = R(31) - 3168;
    R(11) = gm_u32(sp + 136);
    R(5) = R(27) + 152;
    R(10) = gm_u32(sp + 116);
    R(9) = gm_u32(sp + 120);
    R(8) = gm_u32(sp + 124);
    R(7) = gm_u32(sp + 104);
    R(6) = gm_u32(sp + 108);
    R(0) = gm_u32(sp + 112);
    gm_set_u32(R(27) + 168, R(30));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8087F1B0u, __register_global_object_8076D820);
    R(3) = R(28) + 3228;
    R(6) = R(28) + 3240;
    R(5) = R(28) + 3252;
    NV_R(26, gm_u32(R(28) + 3228));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 3392;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(27) + 232;
    R(10) = gm_u32(R(28) + 3240);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 3252);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 68, R(26));
    gm_set_u32(sp + 72, R(12));
    gm_set_u32(sp + 76, R(11));
    gm_set_u32(sp + 80, R(10));
    gm_set_u32(sp + 84, R(9));
    gm_set_u32(sp + 88, R(8));
    gm_set_u32(sp + 92, R(7));
    gm_set_u32(sp + 96, R(6));
    gm_set_u32(sp + 100, R(0));
    BL(0x8087F210u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 232;
    NV_R(26, gm_u32(sp + 92));
    R(12) = gm_u32(sp + 96);
    R(4) = R(31) - 3168;
    R(11) = gm_u32(sp + 100);
    R(5) = R(27) + 216;
    R(10) = gm_u32(sp + 80);
    R(9) = gm_u32(sp + 84);
    R(8) = gm_u32(sp + 88);
    R(7) = gm_u32(sp + 68);
    R(6) = gm_u32(sp + 72);
    R(0) = gm_u32(sp + 76);
    gm_set_u32(R(27) + 232, R(30));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8087F26Cu, __register_global_object_8076D820);
    R(3) = R(28) + 3264;
    R(6) = R(28) + 3276;
    R(5) = R(28) + 3288;
    NV_R(26, gm_u32(R(28) + 3264));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 3420;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(27) + 296;
    R(10) = gm_u32(R(28) + 3276);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 3288);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 32, R(26));
    gm_set_u32(sp + 36, R(12));
    gm_set_u32(sp + 40, R(11));
    gm_set_u32(sp + 44, R(10));
    gm_set_u32(sp + 48, R(9));
    gm_set_u32(sp + 52, R(8));
    gm_set_u32(sp + 56, R(7));
    gm_set_u32(sp + 60, R(6));
    gm_set_u32(sp + 64, R(0));
    BL(0x8087F2CCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(27) + 296;
    NV_R(26, gm_u32(sp + 56));
    R(12) = gm_u32(sp + 60);
    R(4) = R(31) - 3168;
    R(11) = gm_u32(sp + 64);
    R(5) = R(27) + 280;
    R(10) = gm_u32(sp + 44);
    R(9) = gm_u32(sp + 48);
    R(8) = gm_u32(sp + 52);
    R(7) = gm_u32(sp + 32);
    R(6) = gm_u32(sp + 36);
    R(0) = gm_u32(sp + 40);
    gm_set_u32(R(27) + 296, R(30));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8087F328u, __register_global_object_8076D820);
    R(0) = gm_u8(R(27) + 344);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(3, R(29) + 4);
        R(3) = R(28) + 360;
        LFS(4, R(29) + 60);
        R(0) = 1;
        LFS(2, R(29) + 64);
        LFS(1, R(29) + 68);
        LFS(0, R(29) + 72);
        STFS(sp + 24, 4);
        STFS(sp + 28, 3);
        STFS(R(3) + 1296, 4);
        STFS(R(3) + 1300, 3);
        STFS(sp + 16, 2);
        STFS(sp + 20, 1);
        STFS(R(3) + 1320, 2);
        STFS(R(3) + 1324, 1);
        STFS(sp + 8, 0);
        STFS(sp + 12, 3);
        STFS(R(3) + 1328, 0);
        STFS(R(3) + 1332, 3);
        gm_set_u8(R(27) + 344, (uint8_t)R(0));
    }
    R(11) = sp + 240;
}

/* 0x8087F520: the profile's build (OBJ_KINOKO): new daObjKinoko_c, its constructor inlined (the vtable 0x8097422C) */
static void ob_build(GM_CTX) {
    I2_FN(0x8087F520u);
    R(3) = 1616;
    BL(0x8087F53Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8087F54Cu, hle___ct__13dStageActor_cFv);
        R(3) = R(31) + 916;
        R(4) = OB_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x8087F560u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, R(31) + 948);
        R(0) = 0;
        gm_set_u32(R(31) + 944, R(0));
        R(3) = R(30);
        R(4) = D_80169CD0;
        R(5) = D_80169D20;
        R(6) = 64;
        R(7) = 3;
        BL(0x8087F58Cu, __construct_array_802DC9A0);
        R(3) = R(30) + 204;
        R(6) = 44;
        R(4) = D_80836C20;
        R(5) = D_80166A70;
        R(7) = 3;
        BL(0x8087F5ACu, __construct_array_802DC9A0);
        R(3) = R(31) + 1284;
        R(6) = 96;
        R(4) = STANDONTOPCOLLIDER___CT;
        R(5) = D_807D6860;
        R(7) = 3;
        BL(0x8087F5CCu, __construct_array_802DC9A0);
    }
    R(3) = R(31);
}

/* 0x8087F5F0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, fn_800BC2E0, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void ob_createModel_f5f0(GM_CTX) {
    I2_FN(0x8087F5F0u);
    R(5) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    FU(31) = FU(3);
    FU(30) = FU(2);
    FU(29) = FU(1);
    NV_R(31, R(4));
    R(4) = -1;
    NV_R(30, R(3));
    R(3) = R(3) + 916;
    R(5) = gm_u32(R(5) + 31816);
    BL(0x8087F640u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    R(5) = OB_DATA_4208;
    R(4) = OB_DATA_4220;
    R(3) = R(3) + 4;
    BL(0x8087F660u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(0) = ((int32_t)R(31) * 24);
    FU(1) = FU(29);
    gm_set_u32(R(30) + 944, R(3));
    R(6) = OB_RO_A190;
    FU(2) = FU(30);
    FU(3) = FU(31);
    R(3) = R(30) + 948;
    R(4) = R(30) + 916;
    R(5) = R(30) + 944;
    R(6) = R(6) + R(0);
    BL(0x8087F690u, fn_800BC2E0);
    R(3) = R(30) + 916;
    BL(0x8087F698u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x8087F6C0: not read further (by use): calls addToList__13BasicColliderFv */
static void ob_7f6c0(GM_CTX) {
    I2_FN(0x8087F6C0u);
    NV_R(31, R(3) + 1284);
    NV_R(30, R(3) + 1572);
    for (;;) {
        R(3) = R(31);
        BL(0x8087F6E4u, addToList__13BasicColliderFv_800DAE80);
        NV_R(31, R(31) + 96);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x8087F710: not read further (by use): no calls */
static void ob_7f710(GM_CTX) {
    I2_FN(0x8087F710u);
    NV_R(31, R(3) + 1284);
    NV_R(30, R(3) + 1572);
    for (;;) {
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        { ctx->lr = 0x8087F740u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, R(31) + 96);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x8087F770: not read further (by use): calls fn_800DAED0 */
static void ob_7f770(GM_CTX) {
    I2_FN(0x8087F770u);
    NV_R(31, R(3) + 1284);
    NV_R(30, R(3) + 1572);
    for (;;) {
        R(3) = R(31);
        BL(0x8087F794u, fn_800DAED0);
        NV_R(31, R(31) + 96);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x8087F7C0: not read further (by use): calls fn_8013AAA0, fn_8012DBE0 */
static void ob_7f7c0(GM_CTX) {
    I2_FN(0x8087F7C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(28, R(3) + 1284);
    NV_R(27, R(3) + 1572);
    NV_R(29, 0);
    NV_R(31, 1);
    for (;;) {
        NV_R(26, gm_u32(R(28) + 16));
        for (;;) {
            if (CMPS(R(26), 0) == 0) break;
            GM_LOOP();
            NV_R(30, gm_u32(R(26) + 4));
            R(0) = gm_u8(R(30) + 908);
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            int skip_13 = 0;
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(30) + 96);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 108);
                ctx->ctr = R(12);
                { ctx->lr = 0x8087F810u; ppc_call_indirect(ctx, base, ctx->ctr); }
                NV_R(25, gm_u8(R(3) + 0));
                NV_R(25, (int8_t)R(25));
                if (CMPU(R(25), 0x4u) >= 0) {
                    skip_13 = 1;
                }
                if (!skip_13) {
                    R(3) = R(30);
                    BL(0x8087F828u, hle_fn_8013AAA0);
                    if (CMPS(R(3), 0) != 0) {
                        skip_13 = 1;
                    }
                    if (!skip_13) {
                        { uint32_t s_ = R(25) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
                        R(3) = R(30);
                        NV_R(29, R(29) | R(0));
                        BL(0x8087F840u, hle_fn_8012DBE0);
                        if (CMPS(R(3), 0) == 0) {
                            skip_13 = 1;
                        }
                        if (!skip_13) {
                            R(12) = gm_u32(R(3) + 96);
                            R(12) = gm_u32(R(12) + 108);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x8087F858u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            R(0) = gm_u8(R(3) + 0);
                            R(0) = (int8_t)R(0);
                            if (CMPU(R(0), 0x4u) >= 0) {
                                skip_13 = 1;
                            }
                            if (!skip_13) {
                                { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
                                NV_R(29, R(29) | R(0));
                                skip_13 = 1;
                            }
                        }
                    }
                }
            }
            if (!skip_13) {
                if (CMPU(R(0), 0x2u) == 0) {
                    R(12) = gm_u32(R(30) + 96);
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 108);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8087F890u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = gm_u8(R(3) + 0);
                    R(0) = (int8_t)R(0);
                    if (CMPU(R(0), 0x4u) < 0) {
                        { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
                        NV_R(29, R(29) | R(0));
                    }
                }
            }
            NV_R(26, gm_u32(R(26) + 12));
        }
        NV_R(28, R(28) + 96);
        if (CMPU(R(28), R(27)) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
    R(3) = R(29);
}

/* 0x8087F8E0: daObjKinoko_c::create (vtable 0x8097422C + 0x8) */
static void ob_create(GM_CTX) {
    I2_FN(0x8087F8E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(6) = gm_u32(R(3) + FB_PARAM);
    NV_R(28, OB_RO_A160);
    R(4) = 0x43300000u;
    R(7) = R(6) & 0xFu;
    gm_set_u32(sp + 24, R(4));
    LFS(2, R(28) + 104);
    R(0) = R(6) & 0x1000u;
    CR0(ctx, R(0));
    gm_set_u32(sp + 28, R(7));
    R(4) = rotl32(R(6), 28) & 0x1u;
    { uint32_t ea_ = (R(28) + 152); FU(1) = ld64(base, ea_); }
    R(0) = rotl32(R(6), 30) & 0x4u;
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    R(5) = R(28) + 96;
    STFS(R(3) + 220, 2);
    NV_R(31, R(3));
    FS(31, F(0) - F(1));
    LFS(30, R(5) + R(0));
    STFS(R(3) + 224, 2);
    STFS(R(3) + 228, 2);
    gm_set_u8(R(3) + 1612, (uint8_t)R(4));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(28) + 108);
        STFS(R(3) + 180, 0);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    int skip_14 = 0;
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(3) + 172);
        LFS(2, R(28) + 116);
        LFS(0, R(3) + 176);
        FS(1, F(1) + F(2));
        LFS(3, R(28) + 112);
        FS(0, F(0) + F(2));
        LFS(6, R(28) + 120);
        STFS(R(3) + 172, 1);
        STFS(R(3) + 176, 0);
        skip_14 = 1;
    }
    if (!skip_14) {
        R(0) = R(7) & 0x1u;
        CR0(ctx, R(0));
        LFS(6, R(28) + 124);
        if (!CR_BIT(ctx, 2)) {
            LFS(3, R(28) + 128);
            skip_14 = 1;
        }
        if (!skip_14) {
            LFS(1, R(3) + 172);
            LFS(0, R(28) + 116);
            LFS(3, R(28) + 112);
            FS(0, F(1) + F(0));
            STFS(R(3) + 172, 0);
        }
    }
    FS(1, F(31) * F(30));
    R(5) = rotl32(R(6), 24) & 0x1u;
    R(0) = 0x43300000u;
    LFS(0, R(28) + 120);
    gm_set_u32(sp + 28, R(5));
    FS(1, F(0) * F(1));
    gm_set_u32(sp + 24, R(0));
    LFS(5, R(28) + 132);
    LFS(4, R(28) + 136);
    STFS(R(3) + 800, 3);
    { uint32_t ea_ = (R(28) + 152); FU(2) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    LFS(3, R(28) + 104);
    FS(2, F(0) - F(2));
    STFS(R(3) + 804, 6);
    STFS(R(3) + 792, 5);
    STFS(R(3) + 796, 4);
    R(3) = R(31);
    BL(0x8087FA10u, hle_fn_2_111E40);
    NV_R(29, 128);
    gm_set_u32(sp + 8, R(29));
    R(3) = R(31) + 1572;
    R(4) = 64;
    R(5) = 32;
    R(6) = 2;
    R(7) = 2048;
    R(8) = 0;
    R(9) = 0;
    R(10) = 8;
    BL(0x8087FA3Cu, fn_800DF860);
    gm_set_u32(sp + 8, R(29));
    R(3) = R(31) + 1592;
    R(4) = 64;
    R(5) = 32;
    R(6) = 2;
    R(7) = 2048;
    R(8) = 0;
    R(9) = 0;
    R(10) = 8;
    BL(0x8087FA64u, fn_800DF860);
    LFS(2, R(28) + 120);
    R(0) = 8192;
    LFS(0, R(28) + 140);
    R(3) = sp + 16;
    FS(1, F(2) * F(31));
    st16(base, sp + 16, R(0));
    FS(0, F(0) + F(1));
    FS(0, F(0) - F(2));
    FS(31, F(30) * F(0));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(28) + 144);
    FS(1, F(0) * F(1));
    BL(0x8087FA98u, hle_CosFIdx__Q24nw4r4mathFf);
    LFS(2, R(28) + 120);
    NV_R(27, R(31) + 1284);
    LFS(0, R(28) + 128);
    FU(4) = FU(31);
    FS(29, F(2) * F(30));
    R(3) = R(27);
    FU(5) = FU(31) ^ 0x8000000000000000ull;
    R(4) = R(31);
    R(5) = 0;
    FS(0, F(0) + F(29));
    FU(3) = FU(29);
    R(6) = 1;
    R(7) = 0;
    FS(30, F(0) / F(1));
    LFS(1, R(28) + 148);
    FU(2) = FU(1);
    BL(0x8087FADCu, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    LFS(3, R(28) + 148);
    NV_R(30, 0x80000u);
    R(0) = R(30) + 384;
    NV_R(29, 10);
    FU(1) = FU(31);
    R(0) = R(0) | 0xC00u;
    FU(2) = FU(29);
    gm_set_u8(R(27) + 71, (uint8_t)R(29));
    FU(4) = FU(30);
    R(4) = R(31);
    FU(5) = FU(3);
    gm_set_u32(R(27) + 60, R(0));
    R(3) = R(27) + 96;
    R(5) = -8192;
    R(6) = 1;
    R(7) = 0;
    BL(0x8087FB20u, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    LFS(3, R(28) + 148);
    R(0) = R(30) + 256;
    R(0) = R(0) | 0x800u;
    FU(2) = FU(29);
    FU(4) = FU(3);
    gm_set_u8(R(27) + 167, (uint8_t)R(29));
    FU(1) = FU(31) ^ 0x8000000000000000ull;
    R(4) = R(31);
    FU(5) = FU(30) ^ 0x8000000000000000ull;
    gm_set_u32(R(27) + 156, R(0));
    R(3) = R(27) + 192;
    R(5) = 8192;
    R(6) = 1;
    R(7) = 0;
    BL(0x8087FB5Cu, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    R(0) = R(30) + 128;
    gm_set_u8(R(27) + 263, (uint8_t)R(29));
    R(0) = R(0) | 0x400u;
    R(3) = R(31);
    gm_set_u32(R(27) + 252, R(0));
    BL(0x8087FB74u, hle_fn_2_111F10);
    { uint32_t ea_ = (uint32_t)sp + 104; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = 1;
    { uint32_t ea_ = (uint32_t)sp + 96; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 88; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 80; ctx->f[30].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 29, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 64; ctx->f[29].u = ld64(base, ea_); }
    R(11) = sp + 64;
}

/* 0x8087FBB0: daObjKinoko_c::execute (vtable 0x8097422C + 0x20) */
static void ob_execute(GM_CTX) {
    I2_FN(0x8087FBB0u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x8087FBD0u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(0) = gm_u8(R(31) + 1612);
    R(4) = OB_RO_A168;
    R(3) = R(31);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(12) = R(4) + R(0);
    NV_R(30, (int16_t)ld16(base, (R(4) + R(0))));
    R(11) = (int16_t)ld16(base, (R(12) + 4));
    R(10) = (int16_t)ld16(base, (R(12) + 8));
    R(9) = (int16_t)ld16(base, (R(12) + 12));
    R(8) = (int16_t)ld16(base, (R(12) + 16));
    R(7) = (int16_t)ld16(base, (R(12) + 20));
    R(6) = (int16_t)ld16(base, (R(12) + 24));
    R(5) = (int16_t)ld16(base, (R(12) + 28));
    R(4) = (int16_t)ld16(base, (R(12) + 32));
    R(0) = (int16_t)ld16(base, (R(12) + 36));
    st16(base, (R(31) + 1586), R(30));
    st16(base, (R(31) + 1576), R(11));
    st16(base, (R(31) + 1578), R(10));
    st16(base, (R(31) + 1582), R(9));
    st16(base, (R(31) + 1584), R(8));
    st16(base, (R(31) + 1606), R(7));
    st16(base, (R(31) + 1596), R(6));
    st16(base, (R(31) + 1598), R(5));
    st16(base, (R(31) + 1602), R(4));
    st16(base, (R(31) + 1604), R(0));
    BL(0x8087FC4Cu, hle_fn_2_112010);
    R(0) = gm_u8(R(31) + 1613);
    if (CMPU(R(3), R(0)) != 0) {
        R(4) = (int16_t)ld16(base, (R(31) + 1586));
        R(0) = (int16_t)ld16(base, (R(31) + 1606));
        st16(base, (R(31) + 1572), R(4));
        st16(base, (R(31) + 1592), R(0));
    }
    gm_set_u8(R(31) + 1613, (uint8_t)R(3));
    R(3) = R(31) + 1572;
    BL(0x8087FC74u, fn_800DF890);
    R(3) = R(31) + 1592;
    BL(0x8087FC7Cu, fn_800DF890);
    R(3) = R(31);
    BL(0x8087FC84u, hle_fn_2_111F60);
    R(3) = 1;
}

/* 0x8087FCA0: daObjKinoko_c::draw (vtable 0x8097422C + 0x2C) */
static void ob_draw(GM_CTX) {
    I2_FN(0x8087FCA0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    R(3) = R(3) + 124;
    BL(0x8087FCC8u, PSMTXTrans_801C0BD0);
    R(0) = (int16_t)ld16(base, (R(31) + 1574));
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x8087FCDCu, hle_applyRotationX__4mMtxFPs);
    R(0) = (int16_t)ld16(base, (R(31) + 1594));
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x8087FCF0u, hle_applyRotationZ__4mMtxFPs);
    R(4) = 0x80940000u;
    R(3) = R(31) + 948;
    LFS(1, F_0_A1F4);
    R(4) = R(31) + 124;
    BL(0x8087FD04u, drawWithMatrix__21SomethingAboutShroomsFfP4mMtx_800BC6B0);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x8087FD20: daObjKinoko_c::doDelete (vtable 0x8097422C + 0x14) */
static void ob_doDelete(GM_CTX) {
    I2_FN(0x8087FD20u);
    BL(0x8087FD30u, hle_fn_2_111FC0);
    R(3) = 1;
}

/* 0x8087FD50: daObjKinoko_c::dtor (vtable 0x8097422C + 0x48) */
static void ob_dtor(GM_CTX) {
    I2_FN(0x8087FD50u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    R(5) = 96;
    R(4) = D_807D6860;
    R(6) = 3;
    R(3) = R(3) + 1284;
    BL(0x8087FD90u, __destroy_arr_802DCA98);
    { uint32_t a_ = R(29); R(31) = a_ + 0x3B4u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31) + 204;
        R(4) = D_80166A70;
        R(5) = 44;
        R(6) = 3;
        BL(0x8087FDB0u, __destroy_arr_802DCA98);
        if (CMPS(R(31), 0) != 0) {
            R(3) = R(31);
            R(4) = D_80169D20;
            R(5) = 64;
            R(6) = 3;
            BL(0x8087FDD0u, __destroy_arr_802DCA98);
        }
    }
    R(3) = R(29) + 916;
    R(4) = -1;
    BL(0x8087FDDCu, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29);
    R(4) = 0;
    BL(0x8087FDE8u, hle___dt__13dStageActor_cFv);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x8087FDF8u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x8087FE20: the profile's build (OBJ_LARRY): new daObjLarry_c, its constructor inlined (the vtable 0x809743D8) */
static void ol_build(GM_CTX) {
    I2_FN(0x8087FE20u);
    R(3) = 2064;
    BL(0x8087FE40u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8087FE50u, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1316;
        R(4) = OL_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x8087FE64u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x8087FE74u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1412);
        R(3) = R(29);
        BL(0x8087FE80u, hle___ct__Q23m3d6fanm_cFv);
        R(4) = OL_DATA_1528;
        gm_set_u32(R(29) + 0, R(4));
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 1468, R(3));
        R(3) = R(30) + 1480;
        gm_set_u32(R(30) + 1472, R(31));
        gm_set_u32(R(30) + 1476, R(31));
        BL(0x8087FEA8u, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(30) + 1468, R(3));
        R(3) = R(30) + 1512;
        gm_set_u32(R(30) + 1508, R(31));
        BL(0x8087FEC0u, hle___ct__9dBg_ctr_cFv);
        R(3) = R(30) + 1764;
        R(6) = 296;
        R(4) = D_8077CC50;
        R(5) = D_807797B0;
        R(7) = 1;
        BL(0x8087FEE0u, __construct_array_802DC9A0);
    }
    R(3) = R(30);
}

/* 0x8087FF00: not read further (by use): no calls */
static void ol_7ff00(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8087FF10: not read further (by use): no calls */
static void ol_7ff10(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8087FF20: not read further (by use): no calls */
static void ol_7ff20(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8087FF30: not read further (by use): no calls */
static void ol_7ff30(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8087FF40: daObjLarry_c::create (vtable 0x809743D8 + 0x8) */
static void ol_create(GM_CTX) {
    I2_FN(0x8087FF40u);
    gptr sp = gm_frame_sp;
    R(5) = 0x43300000u;
    NV_R(31, OL_RO_A200);
    NV_R(30, R(3));
    NV_R(29, OL_RO_A234);
    R(4) = gm_u32(R(3) + FB_PARAM);
    gm_set_u32(sp + 16, R(5));
    R(0) = rotl32(R(4), 4) & 0xF0u;
    R(4) = R(4) & 0xFu;
    R(0) = R(29) + R(0);
    gm_set_u32(sp + 24, R(5));
    gm_set_u32(R(3) + 1740, R(4));
    gm_set_u32(R(3) + 1744, R(0));
    BL(0x8087FFA4u, hle_fn_2_112A70);
    LFS(0, R(31) + 0);
    R(5) = 0x80430000u;
    STFS(R(30) + AC_SCALE_X, 0);
    R(4) = R(5) - 23568;
    R(3) = gm_u32(R(30) + 1744);
    R(6) = sp + 10;
    STFS(R(30) + AC_SCALE_Y, 0);
    STFS(R(30) + AC_SCALE_Z, 0);
    R(0) = (int16_t)ld16(base, (D_8042A3F0));
    st16(base, (R(30) + AC_ANGLE_X), R(0));
    R(0) = (int16_t)ld16(base, (R(4) + 2));
    st16(base, (R(30) + AC_ANGLE_Y), R(0));
    R(0) = (int16_t)ld16(base, (R(4) + 4));
    st16(base, (R(30) + AC_ANGLE_Z), R(0));
    R(0) = (int16_t)ld16(base, (R(3) + 12));
    st16(base, (R(30) + 1748), R(0));
    st16(base, (R(30) + 1750), R(0));
    st16(base, sp + 10, R(0));
    { uint32_t ea_ = (R(6) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 4);
    FS(1, F(0) * F(1));
    BL(0x8087FFFCu, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(2, R(29) + 88);
    R(3) = sp + 8;
    LFS(3, R(29) + 80);
    LFS(4, R(29) + 84);
    FS(1, F(2) * F(1));
    LFS(0, R(31) + 8);
    FS(3, F(3) - F(4));
    R(0) = (int16_t)ld16(base, (R(30) + 1750));
    FS(1, F(3) - F(1));
    FS(0, F(0) * F(1));
    STFS(R(30) + 1752, 0);
    FS(31, F(0) + F(4));
    st16(base, sp + 8, R(0));
    FS(30, F(0) + F(2));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 4);
    FS(1, F(0) * F(1));
    BL(0x80880044u, hle_SinFIdx__Q24nw4r4mathFf);
    R(4) = 0x809A0000u;
    R(11) = gm_u32(R(30) + 1744);
    R(3) = R(4) - 10264;
    LFS(3, OL_BSS_D7E8);
    LFS(0, R(3) + 4);
    FS(4, F(30) * F(1));
    LFS(6, R(3) + 8);
    R(4) = R(30);
    FS(5, F(0) + F(31));
    LFS(0, R(11) + 8);
    LFS(2, R(31) + 16);
    FS(0, F(3) + F(0));
    STFS(R(30) + AC_POS_Z, 6);
    FS(3, F(5) + F(4));
    STFS(R(30) + AC_POS_X, 0);
    FU(1) = FU(2);
    { uint32_t ea_ = (R(31) + 24); FU(6) = ld64(base, ea_); }
    STFS(R(30) + AC_POS_Y, 3);
    R(3) = R(30) + 1512;
    LFS(5, R(31) + 8);
    R(5) = 0;
    R(7) = gm_u32(R(11) + 4);
    R(6) = 0;
    R(0) = gm_u32(R(11) + 0);
    R(8) = 3;
    R(7) = (uint32_t)-(int32_t)R(7);
    LFS(4, R(31) + 12);
    R(7) = R(7) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(7));
    R(0) = R(0) ^ 0x80000000u;
    R(9) = gm_u8(R(30) + 911);
    gm_set_u32(sp + 28, R(0));
    R(7) = 0;
    { uint32_t ea_ = sp + 16; FU(3) = ld64(base, ea_); }
    R(10) = 0;
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    FS(3, F(3) - F(6));
    STFS(R(30) + 216, 2);
    FS(0, F(0) - F(6));
    FS(3, F(5) * F(3));
    FS(0, F(5) * F(0));
    FS(3, F(4) * F(3));
    FS(0, F(4) * F(0));
    STFS(R(30) + 212, 3);
    STFS(R(30) + 208, 0);
    R(0) = gm_u32(R(11) + 4);
    R(11) = gm_u32(R(11) + 0);
    R(0) = (uint32_t)-(int32_t)R(0);
    R(11) = R(11) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(11));
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(0));
    { uint32_t ea_ = sp + 16; FU(3) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    FS(3, F(3) - F(6));
    FS(0, F(0) - F(6));
    FS(3, F(4) * F(3));
    FS(4, F(4) * F(0));
    BL(0x80880130u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    R(3) = R(30) + 1512;
    BL(0x80880138u, hle_entry__9dBg_ctr_cFv);
    R(5) = gm_u32(R(30) + 1744);
    R(4) = 0x809A0000u;
    { uint32_t ea_ = (R(31) + 24); FU(5) = ld64(base, ea_); }
    R(0) = 0;
    R(6) = gm_u32(R(5) + 0);
    R(3) = R(30);
    R(7) = gm_u32(R(5) + 4);
    R(4) = R(4) - 10236;
    R(6) = R(6) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(6));
    R(5) = R(7) ^ 0x80000000u;
    LFS(4, R(31) + 12);
    gm_set_u32(sp + 20, R(5));
    R(5) = (uint32_t)-(int32_t)R(7);
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    R(5) = R(5) ^ 0x80000000u;
    { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
    FS(2, F(0) - F(5));
    gm_set_u32(sp + 28, R(6));
    FS(3, F(1) - F(5));
    gm_set_u32(sp + 20, R(5));
    FS(6, F(4) * F(2));
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    FS(7, F(4) * F(3));
    { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
    LFS(3, R(31) + 8);
    FS(2, F(1) - F(5));
    FS(1, F(0) - F(5));
    LFS(0, R(31) + 16);
    STFS(R(30) + 792, 6);
    FS(2, F(3) * F(2));
    FS(1, F(3) * F(1));
    STFS(R(30) + 796, 7);
    FS(2, F(4) * F(2));
    gm_set_u8(R(30) + 1760, (uint8_t)R(0));
    FS(1, F(4) * F(1));
    STFS(R(30) + 804, 2);
    STFS(R(30) + 800, 1);
    STFS(R(30) + 1756, 0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x808801E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = 1;
}

/* 0x80880220: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1348, + 1744 (by use) */
static void ol_createModel_220(GM_CTX) {
    I2_FN(0x80880220u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, OL_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80880260u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 40;
    R(3) = R(3) + 4;
    BL(0x80880278u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(4) = gm_u32(R(30) + 1744);
    R(0) = 0;
    R(5) = gm_u32(R(4) + 0);
    R(4) = gm_u32(R(4) + 4);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 4);
    gm_set_u32(sp + 40, R(5));
    gm_set_u32(sp + 44, R(4));
    if (CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 7) == 0) {
            R(0) = 1;
        }
    }
    if (CMPS(R(0), 0) != 0) {
        R(4) = R(31) + 60;
    } else {
        R(0) = gm_u32(sp + 40);
        R(4) = 0;
        if (CMPS(R(0), 5) == 0) {
            R(0) = gm_u32(sp + 44);
            if (CMPS(R(0), 7) == 0) {
                R(4) = 1;
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        R(4) = R(31) + 100;
        if (!CR_BIT(ctx, 2)) {
            R(4) = R(31) + 80;
        }
    }
    BL(0x808802F0u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 36, R(3));
    R(4) = sp + 24;
    R(5) = R(30) + 1316;
    R(6) = 804;
    gm_set_u32(sp + 24, R(3));
    R(3) = R(30) + 1348;
    R(7) = 1;
    R(8) = 0;
    BL(0x80880314u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1348;
    BL(0x8088031Cu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(0) = gm_u32(sp + 40);
    R(3) = R(30) + 1344;
    R(4) = 0;
    if (CMPS(R(0), 4) == 0) {
        R(0) = gm_u32(sp + 44);
        if (CMPS(R(0), 7) == 0) {
            R(4) = 1;
        }
    }
    if (CMPS(R(4), 0) != 0) {
        R(4) = R(31) + 60;
    } else {
        R(0) = gm_u32(sp + 40);
        R(4) = 0;
        if (CMPS(R(0), 5) == 0) {
            R(0) = gm_u32(sp + 44);
            if (CMPS(R(0), 7) == 0) {
                R(4) = 1;
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        R(4) = R(31) + 100;
        if (!CR_BIT(ctx, 2)) {
            R(4) = R(31) + 80;
        }
    }
    BL(0x80880384u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    R(0) = gm_u32(sp + 36);
    R(4) = sp + 20;
    gm_set_u32(sp + 32, R(3));
    R(5) = sp + 16;
    R(6) = R(30) + 1316;
    R(7) = 0;
    gm_set_u32(sp + 16, R(3));
    R(3) = R(30) + 1412;
    gm_set_u32(sp + 20, R(0));
    BL(0x808803ACu, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(4) = 0x80940000u;
    R(3) = R(30) + 1348;
    LFS(1, F_0_A210);
    R(4) = R(30) + 1412;
    R(5) = sp + 32;
    R(6) = 0;
    FU(2) = FU(1);
    BL(0x808803CCu, fn_800E7970);
    R(0) = gm_u32(sp + 40);
    R(3) = R(30) + 1344;
    R(4) = 0;
    if (CMPS(R(0), 4) == 0) {
        R(0) = gm_u32(sp + 44);
        if (CMPS(R(0), 7) == 0) {
            R(4) = 1;
        }
    }
    if (CMPS(R(4), 0) != 0) {
        R(4) = R(31) + 104;
    } else {
        R(0) = gm_u32(sp + 40);
        R(4) = 0;
        if (CMPS(R(0), 5) == 0) {
            R(0) = gm_u32(sp + 44);
            if (CMPS(R(0), 7) == 0) {
                R(4) = 1;
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        R(4) = R(31) + 100;
        if (!CR_BIT(ctx, 2)) {
            R(4) = R(31) + 132;
        }
    }
    BL(0x80880434u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    R(0) = gm_u32(sp + 36);
    NV_R(29, R(3));
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1468;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(0));
    R(6) = R(30) + 1316;
    R(7) = 0;
    R(8) = 1;
    BL(0x80880460u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    gm_set_u32(sp + 28, R(29));
    R(3) = R(30) + 1468;
    R(4) = R(30) + 1348;
    R(5) = sp + 28;
    R(6) = 0;
    R(7) = 0;
    BL(0x8088047Cu, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1468;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80880494u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80940000u;
    R(3) = R(30) + 1468;
    LFS(1, F_1_A200);
    R(4) = 0;
    BL(0x808804A8u, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
    R(0) = gm_u32(sp + 40);
    R(3) = sp + 36;
    R(4) = 0;
    if (CMPS(R(0), 4) == 0) {
        R(0) = gm_u32(sp + 44);
        if (CMPS(R(0), 7) == 0) {
            R(4) = 1;
        }
    }
    if (CMPS(R(4), 0) != 0) {
        R(4) = R(31) + 160;
    } else {
        R(0) = gm_u32(sp + 40);
        R(4) = 0;
        if (CMPS(R(0), 5) == 0) {
            R(0) = gm_u32(sp + 44);
            if (CMPS(R(0), 7) == 0) {
                R(4) = 1;
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        R(4) = R(31) + 100;
        if (!CR_BIT(ctx, 2)) {
            R(4) = R(31) + 172;
        }
    }
    BL(0x80880510u, hle_GetResMat__Q34nw4r3g3d6ResMdlCFPCc);
    R(0) = gm_u32(R(3) + 12);
    R(3) = R(30) + 1316;
    gm_set_u8(R(30) + 1760, (uint8_t)R(0));
    BL(0x80880520u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80880540: daObjLarry_c::execute (vtable 0x809743D8 + 0x20) */
static void ol_execute(GM_CTX) {
    I2_FN(0x80880540u);
    gptr sp = gm_frame_sp;
    NV_R(31, OL_RO_A200);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80880574u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30) + 1512;
    BL(0x8088057Cu, hle_calc__9dBg_ctr_cFv);
    R(3) = R(30);
    BL(0x80880584u, hle_fn_2_112ED0);
    LFS(1, R(30) + 1756);
    LFS(0, R(31) + 16);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(4) = R(30);
        R(3) = sp + 20;
        BL(0x808805A0u, hle_Actor_GetVec3WithValuesAdded);
        R(4) = R(30);
        R(3) = sp + 8;
        BL(0x808805ACu, hle_Actor_GetVec3WithValuesAdded);
        LFS(3, sp + 12);
        LFS(0, sp + 20);
        R(3) = R(30) + 1764;
        LFS(2, R(31) + 32);
        R(4) = OL_DATA_43B8;
        STFS(sp + 44, 0);
        R(6) = sp + 44;
        LFS(1, R(31) + 8);
        R(5) = 0;
        STFS(sp + 48, 3);
        R(7) = 0;
        LFS(0, R(31) + 0);
        R(8) = 0;
        STFS(sp + 52, 2);
        LFS(2, R(30) + 796);
        LFS(3, R(30) + 792);
        FS(2, F(1) * F(2));
        FS(1, F(1) * F(3));
        STFS(sp + 40, 0);
        STFS(sp + 32, 1);
        STFS(sp + 36, 2);
        R(12) = gm_u32(R(30) + 1764);
        R(12) = gm_u32(R(12) + 160);
        ctx->ctr = R(12);
        { ctx->lr = 0x80880614u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + 1764);
        R(3) = R(30) + 1764;
        R(4) = sp + 32;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 116);
        R(6) = 3;
        ctx->ctr = R(12);
        { ctx->lr = 0x80880634u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + 1764);
        R(5) = OL_RO_A234;
        LFS(1, R(30) + 1756);
        LFS(0, R(5) + 96);
        R(3) = R(30) + 1764;
        R(12) = gm_u32(R(12) + 44);
        R(4) = 3;
        FS(1, F(1) * F(0));
        ctx->ctr = R(12);
        { ctx->lr = 0x80880660u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 60));
    R(3) = 1;
}

/* 0x80880680: probably the model's matrix (setDrawMatrix / calcWorld); calls setScale__Q23m3d5mdl_cFfff, Actor_GetVec3WithValuesAdded, fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs ..; fields + 256, + 258, + 260, + 1756, + 1760 (by use) */
static void ol_calcModel_680(GM_CTX) {
    I2_FN(0x80880680u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    LFS(1, F_1_A200);
    FU(2) = FU(1);
    NV_R(31, R(3));
    FU(3) = FU(1);
    R(3) = R(3) + 1348;
    BL(0x808806ACu, hle_setScale__Q23m3d5mdl_cFfff);
    R(4) = R(31);
    R(3) = sp + 36;
    BL(0x808806B8u, hle_Actor_GetVec3WithValuesAdded);
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_X));
    R(3) = sp + 36;
    st16(base, sp + 28, R(0));
    R(4) = sp + 28;
    R(5) = 1;
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    st16(base, sp + 30, R(0));
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    st16(base, sp + 32, R(0));
    BL(0x808806E0u, hle_fn_80064AF0);
    LFS(3, sp + 44);
    R(3) = R(31) + 124;
    LFS(2, sp + 40);
    LFS(1, sp + 36);
    BL(0x808806F4u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 30);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80880708u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 28);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x8088071Cu, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 32);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80880730u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x8088073Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(5) = gm_u8(R(31) + 1760);
    R(3) = sp + 24;
    R(4) = R(31) + 1348;
    R(6) = 2;
    BL(0x80880750u, hle_fn_8000D5B0);
    R(4) = 128;
    R(0) = 0x43300000u;
    R(3) = 0x80940000u;
    gm_set_u32(sp + 52, R(4));
    { uint32_t ea_ = (R(3) - 24024); FU(2) = ld64(base, ea_); }
    R(3) = R(31) + 1348;
    gm_set_u32(sp + 48, R(0));
    R(6) = sp + 20;
    LFS(0, R(31) + 1756);
    R(5) = 2;
    { uint32_t ea_ = sp + 48; FU(1) = ld64(base, ea_); }
    R(7) = 0;
    FS(1, F(1) - F(2));
    FS(0, F(0) * F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 56; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 60);
    gm_set_u8(sp + 27, (uint8_t)R(0));
    R(0) = gm_u32(sp + 24);
    gm_set_u32(sp + 20, R(0));
    R(4) = gm_u8(R(31) + 1760);
    BL(0x808807A8u, hle_fn_80168880);
}

/* 0x808807C0: daObjLarry_c::draw (vtable 0x809743D8 + 0x2C) */
static void ol_draw(GM_CTX) {
    I2_FN(0x808807C0u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808807DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x808807F0: daObjLarry_c::postDraw (vtable 0x809743D8 + 0x34) */
static void ol_postDraw(GM_CTX) {
    hle_afterExecute__5dEn_cFi(ctx, base); return;
}

/* 0x80880800: daObjLarry_c::doDelete (vtable 0x809743D8 + 0x14) */
static void ol_doDelete(GM_CTX) {
    I2_FN(0x80880800u);
    R(3) = R(3) + 1512;
    BL(0x80880814u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x80880830: not read further (by use): no calls */
static void ol_80830(GM_CTX) {
    STFS(R(3) + 1756, 1);
}

/* 0x80880840: not read further (by use): no calls; fields + 1756 */
static void ol_80840(GM_CTX) {
    LFS(1, R(3) + 1756);
}

/* 0x80880850: not read further (by use): calls SinFIdx__Q24nw4r4mathFf; fields + 1750 */
static void ol_80850(GM_CTX) {
    I2_FN(0x80880850u);
    gptr sp = gm_frame_sp;
    R(0) = (int16_t)R(4);
    R(0) = ((int32_t)R(0) * 182);
    R(3) = (int16_t)ld16(base, (R(3) + 1750));
    R(4) = OL_RO_A234;
    R(5) = sp + 8;
    LFS(31, R(4) + 84);
    R(0) = R(3) + R(0);
    st16(base, sp + 8, R(0));
    LFS(30, R(4) + 88);
    { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    R(3) = 0x80940000u;
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x808808A8u, hle_SinFIdx__Q24nw4r4mathFf);
    FS(0, F(30) * F(1));
    R(3) = OL_BSS_D7E8;
    LFS(1, R(3) + 4);
    FS(1, F(1) + F(31));
    { uint32_t ea_ = (uint32_t)sp + 40; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 32; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 24; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 16; ctx->f[30].u = ld64(base, ea_); }
    FS(1, F(1) + F(0));
}

/* 0x808808E0: not read further (by use): calls SinFIdx__Q24nw4r4mathFf; fields + 1744, + 1748, + 1750 */
static void ol_808e0(GM_CTX) {
    I2_FN(0x808808E0u);
    gptr sp = gm_frame_sp;
    R(5) = sp + 10;
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 1744);
    R(0) = (int16_t)ld16(base, (R(4) + 12));
    st16(base, (R(3) + 1748), R(0));
    st16(base, (R(3) + 1750), R(0));
    st16(base, sp + 10, R(0));
    { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    NV_R(31, 0x80940000u);
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x80880934u, hle_SinFIdx__Q24nw4r4mathFf);
    R(3) = 0x80940000u;
    R(4) = OL_RO_A234;
    LFS(0, F_0_5);
    LFS(2, R(4) + 88);
    R(3) = sp + 8;
    LFS(3, R(4) + 80);
    LFS(4, R(4) + 84);
    FS(1, F(2) * F(1));
    R(0) = (int16_t)ld16(base, (R(30) + 1750));
    FS(3, F(3) - F(4));
    FS(1, F(3) - F(1));
    FS(0, F(0) * F(1));
    STFS(R(30) + 1752, 0);
    FU(1) = FU(0) & ~0x8000000000000000ull;
    FS(31, F(0) + F(4));
    st16(base, sp + 8, R(0));
    F(0) = frsp(F(1));
    FS(30, F(2) - F(0));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) - 24060);
    FS(1, F(0) * F(1));
    BL(0x80880990u, hle_SinFIdx__Q24nw4r4mathFf);
    FS(0, F(30) * F(1));
    R(3) = OL_BSS_D7E8;
    LFS(1, R(3) + 4);
    FS(1, F(1) + F(31));
    FS(0, F(1) + F(0));
    STFS(R(30) + AC_POS_Y, 0);
}

/* 0x808809E0: not read further (by use): calls fn_800D8960; fields + 96, + 1468, + 1756 */
static void ol_809e0(GM_CTX) {
    I2_FN(0x808809E0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1468);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1468;
    { ctx->lr = 0x80880A08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24568);
    R(0) = gm_u8(R(3) + 56);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0x80940000u;
        LFS(1, R(31) + 1756);
        LFS(0, F_0_9);
        if (wm_fge(GM_PASS, 1, 0)) {
            R(4) = 4;
            R(5) = 1;
            R(6) = 0;
            BL(0x80880A44u, hle_fn_800D8960);
        }
    }
    R(3) = 0x809A0000u;
    R(0) = gm_u32(OL_BSS_D7F4);
    if (CMPS(R(0), 1) == 0) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = OL_SID_START;
        ctx->ctr = R(12);
        { ctx->lr = 0x80880A70u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80880A90: (empty; no StateID or vtable here refers to it) (by use) */
static void ol_noop_80a90(GM_CTX) {
    return;
}

/* 0x80880AA0: not read further (by use): calls setUpdateRate__Q23m3d6banm_cFf, SinFIdx__Q24nw4r4mathFf; fields + 1744, + 1748, + 1750 */
static void ol_80aa0(GM_CTX) {
    I2_FN(0x80880AA0u);
    gptr sp = gm_frame_sp;
    NV_R(31, OL_RO_A200);
    NV_R(30, R(3));
    LFS(1, R(31) + 16);
    R(3) = R(3) + 1412;
    BL(0x80880ACCu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = gm_u32(R(30) + 1744);
    R(4) = sp + 8;
    R(0) = (int16_t)ld16(base, (R(3) + 12));
    st16(base, (R(30) + 1748), R(0));
    st16(base, (R(30) + 1750), R(0));
    st16(base, sp + 8, R(0));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 4);
    FS(1, F(0) * F(1));
    BL(0x80880AF4u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(0, R(31) + 8);
    R(3) = OL_RO_A234;
    LFS(2, R(3) + 88);
    LFS(4, R(3) + 80);
    LFS(3, R(3) + 84);
    FS(1, F(2) * F(1));
    FS(2, F(4) - F(3));
    FS(1, F(2) - F(1));
    FS(0, F(0) * F(1));
    STFS(R(30) + 1752, 0);
}

/* 0x80880B40: not read further (by use): calls ol_80e30, ol_80d20, setUpdateRate__Q23m3d6banm_cFf, fn_800D8A80, SinFIdx__Q24nw4r4mathFf; fields + 96, + 1348, + 1468, + 1748, + 1750, + 1752 */
static void ol_80b40(GM_CTX) {
    I2_FN(0x80880B40u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(30, OL_RO_A200);
    NV_R(29, 0);
    R(6) = (int16_t)ld16(base, (R(3) + 1748));
    R(4) = (int16_t)ld16(base, (R(3) + 1750));
    R(0) = R(6) + 16384;
    R(0) = R(0) & 0xFFFFu;
    R(4) = R(4) + 182;
    cr_cmp_u(ctx, 0, R(0), 0x7FFFu);
    st16(base, (R(3) + 1750), R(4));
    int skip_15 = 0;
    if (!CR_BIT(ctx, 1)) {
        R(4) = R(3) + 1748;
        R(5) = OL_DATA_43CA;
        R(3) = R(3) + 1750;
        BL(0x80880BACu, hle_fn_2_113680);
        R(3) = (int16_t)ld16(base, (R(31) + 1750));
        FU(31) = FU(1);
        R(0) = R(3) + 16384;
        R(0) = R(0) & 0xFFFFu;
        if (CMPU(R(0), 0x7FFFu) <= 0) {
            skip_15 = 1;
        }
        if (!skip_15) {
            NV_R(29, 1);
            skip_15 = 1;
        }
    }
    if (!skip_15) {
        st16(base, sp + 12, R(4));
        R(3) = sp + 12;
        R(4) = sp + 10;
        st16(base, sp + 10, R(6));
        R(5) = OL_DATA_43CC;
        BL(0x80880BE8u, hle_fn_2_113570);
        R(3) = (int16_t)ld16(base, (R(31) + 1750));
        FU(31) = FU(1);
        R(0) = R(3) + 16384;
        R(0) = R(0) & 0xFFFFu;
        if (CMPU(R(0), 0x7FFFu) <= 0) {
            NV_R(29, 1);
        }
    }
    FU(1) = FU(31);
    R(3) = R(31) + 1412;
    BL(0x80880C10u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80880C24u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1468);
    R(3) = R(31) + 1468;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80880C38u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(0, R(30) + 0);
    R(3) = 0x80430000u;
    FS(1, F(0) - F(31));
    STFS(R(31) + 1756, 1);
    R(3) = gm_u32(R(3) - 24568);
    R(0) = gm_u8(R(3) + 56);
    if (CMPS(R(0), 0) != 0) {
        LFS(0, R(30) + 8);
        if (wm_fle(GM_PASS, 1, 0)) {
            BL(0x80880C6Cu, hle_fn_800D8A80);
        }
    }
    LFS(2, R(31) + 1752);
    R(3) = OL_RO_A234;
    R(0) = (int16_t)ld16(base, (R(31) + 1750));
    FU(3) = FU(2) & ~0x8000000000000000ull;
    LFS(1, R(3) + 84);
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    FS(31, F(2) + F(1));
    LFS(0, R(3) + 88);
    F(1) = frsp(F(3));
    FS(30, F(0) - F(1));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(30) + 4);
    FS(1, F(0) * F(1));
    BL(0x80880CACu, hle_SinFIdx__Q24nw4r4mathFf);
    FS(0, F(30) * F(1));
    R(3) = OL_BSS_D7E8;
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    LFS(1, R(3) + 4);
    FS(1, F(1) + F(31));
    FS(0, F(1) + F(0));
    STFS(R(31) + AC_POS_Y, 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = OL_SID_MOVE;
        ctx->ctr = R(12);
        { ctx->lr = 0x80880CECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80880D20: not read further (by use): no calls */
static void ol_80d20(GM_CTX) {
    GM_FRAME(32); GM_NV_KEEP;   /* (the PowerPC code makes its 32-byte frame after its first instructions: GM_FN made none - fix/stage6-regressions, tools/gm_check_frames.py) */
    gptr sp = gm_frame_sp;
    R(5) = ld16(base, (R(5) + 0));
    R(0) = 0x43300000u;
    R(4) = ld16(base, (R(4) + 0));
    gm_set_u32(sp + 8, R(0));
    cr_cmp_u(ctx, 1, R(4), R(5));
    gm_set_u32(sp + 16, R(0));
    if (CR_BIT(ctx, 6)) {
        R(3) = 0x80940000u;
        LFS(1, F_0_A210);
        return;
    }
    if (CR_BIT(ctx, 4)) {
        R(0) = ld16(base, (R(3) + 0));
        if (CMPU(R(0), R(4)) > 0) {
            if (!CR_BIT(ctx, 6)) {
                if (CMPU(R(0), R(5)) >= 0) {
                    R(3) = 0x80940000u;
                    LFS(1, F_1_A200);
                    return;
                }
                R(3) = R(0) - R(4);
                R(0) = R(5) - R(4);
                R(3) = R(3) ^ 0x80000000u;
                gm_set_u32(sp + 12, R(3));
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 20, R(0));
                R(3) = 0x80940000u;
                { uint32_t ea_ = (R(3) - 24040); FU(2) = ld64(base, ea_); }
                { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
                { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
                FS(1, F(1) - F(2));
                FS(0, F(0) - F(2));
                FS(1, F(1) / F(0));
                return;
            }
        }
        R(3) = 0x80940000u;
        LFS(1, F_0_A210);
        return;
    }
    R(0) = ld16(base, (R(3) + 0));
    if (CMPU(R(0), R(4)) < 0) {
        if (!CR_BIT(ctx, 6)) {
            if (CMPU(R(0), R(5)) <= 0) {
                R(3) = 0x80940000u;
                LFS(1, F_1_A200);
                return;
            }
            R(3) = R(0) - R(4);
            R(0) = R(5) - R(4);
            R(3) = R(3) ^ 0x80000000u;
            gm_set_u32(sp + 12, R(3));
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 20, R(0));
            R(3) = 0x80940000u;
            { uint32_t ea_ = (R(3) - 24040); FU(2) = ld64(base, ea_); }
            { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
            { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
            FS(1, F(1) - F(2));
            FS(0, F(0) - F(2));
            FS(1, F(1) / F(0));
            return;
        }
    }
    R(3) = 0x80940000u;
    LFS(1, F_0_A210);
}

/* 0x80880E30: not read further (by use): no calls */
static void ol_80e30(GM_CTX) {
    GM_FRAME(32); GM_NV_KEEP;   /* (the PowerPC code makes its 32-byte frame after its first instructions: GM_FN made none - fix/stage6-regressions, tools/gm_check_frames.py) */
    gptr sp = gm_frame_sp;
    R(5) = (int16_t)ld16(base, (R(5) + 0));
    R(0) = 0x43300000u;
    R(4) = (int16_t)ld16(base, (R(4) + 0));
    gm_set_u32(sp + 8, R(0));
    cr_cmp_s(ctx, 1, (int32_t)R(4), (int32_t)R(5));
    gm_set_u32(sp + 16, R(0));
    if (CR_BIT(ctx, 6)) {
        R(3) = 0x80940000u;
        LFS(1, F_0_A210);
        return;
    }
    if (CR_BIT(ctx, 4)) {
        R(0) = (int16_t)ld16(base, (R(3) + 0));
        if (CMPS(R(0), R(4)) > 0) {
            if (!CR_BIT(ctx, 6)) {
                if (CMPS(R(0), R(5)) >= 0) {
                    R(3) = 0x80940000u;
                    LFS(1, F_1_A200);
                    return;
                }
                R(3) = R(0) - R(4);
                R(0) = R(5) - R(4);
                R(3) = R(3) ^ 0x80000000u;
                gm_set_u32(sp + 12, R(3));
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 20, R(0));
                R(3) = 0x80940000u;
                { uint32_t ea_ = (R(3) - 24040); FU(2) = ld64(base, ea_); }
                { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
                { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
                FS(1, F(1) - F(2));
                FS(0, F(0) - F(2));
                FS(1, F(1) / F(0));
                return;
            }
        }
        R(3) = 0x80940000u;
        LFS(1, F_0_A210);
        return;
    }
    R(0) = (int16_t)ld16(base, (R(3) + 0));
    if (CMPS(R(0), R(4)) < 0) {
        if (!CR_BIT(ctx, 6)) {
            if (CMPS(R(0), R(5)) <= 0) {
                R(3) = 0x80940000u;
                LFS(1, F_1_A200);
                return;
            }
            R(3) = R(0) - R(4);
            R(0) = R(5) - R(4);
            R(3) = R(3) ^ 0x80000000u;
            gm_set_u32(sp + 12, R(3));
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 20, R(0));
            R(3) = 0x80940000u;
            { uint32_t ea_ = (R(3) - 24040); FU(2) = ld64(base, ea_); }
            { uint32_t ea_ = sp + 8; FU(1) = ld64(base, ea_); }
            { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
            FS(1, F(1) - F(2));
            FS(0, F(0) - F(2));
            FS(1, F(1) / F(0));
            return;
        }
    }
    R(3) = 0x80940000u;
    LFS(1, F_0_A210);
}

/* 0x80880F40: (empty; no StateID or vtable here refers to it) (by use) */
static void ol_noop_80f40(GM_CTX) {
    return;
}

/* 0x80880F50: not read further (by use): calls setUpdateRate__Q23m3d6banm_cFf */
static void ol_80f50(GM_CTX) {
    I2_FN(0x80880F50u);
    R(4) = 0x80940000u;
    LFS(1, F_1_A200);
    NV_R(31, R(3));
    R(3) = R(3) + 1412;
    BL(0x80880F74u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = 0x80940000u;
    LFS(0, F_0_A210);
    STFS(R(31) + 1752, 0);
}

/* 0x80880FA0: not read further (by use): calls SinFIdx__Q24nw4r4mathFf; fields + 96, + 1348, + 1748, + 1750, + 1752 */
static void ol_80fa0(GM_CTX) {
    I2_FN(0x80880FA0u);
    gptr sp = gm_frame_sp;
    NV_R(31, OL_BSS_D7E8);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80880FE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(2, R(29) + 1752);
    R(3) = OL_RO_A234;
    NV_R(30, (int16_t)ld16(base, (R(29) + 1750)));
    FU(3) = FU(2) & ~0x8000000000000000ull;
    LFS(1, R(3) + 84);
    R(0) = R(30) + 182;
    st16(base, (R(29) + 1750), R(0));
    LFS(0, R(3) + 88);
    R(3) = sp + 8;
    F(3) = frsp(F(3));
    st16(base, sp + 8, R(0));
    FS(31, F(2) + F(1));
    FS(30, F(0) - F(3));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    R(3) = 0x80940000u;
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x80881034u, hle_SinFIdx__Q24nw4r4mathFf);
    R(3) = R(31) + 0;
    FS(0, F(30) * F(1));
    LFS(1, R(3) + 4);
    FS(1, F(1) + F(31));
    FS(0, F(1) + F(0));
    STFS(R(29) + AC_POS_Y, 0);
    R(0) = gm_u32(R(31) + 12);
    if (CMPS(R(0), 3) != 0) {
        return;
    }
    if (CMPS(R(30), 16384) < 0) {
        R(0) = (int16_t)ld16(base, (R(29) + 1750));
        if (CMPS(R(0), 16384) >= 0) {
            R(0) = 16384;
            st16(base, (R(29) + 1748), R(0));
            R(3) = R(29);
            R(4) = R(31) + 220;
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x8088108Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    if (CMPS(R(30), -16384) < 0) {
        R(0) = (int16_t)ld16(base, (R(29) + 1750));
        if (CMPS(R(0), -16384) >= 0) {
            R(0) = -16384;
            st16(base, (R(29) + 1748), R(0));
            R(3) = R(29);
            R(4) = R(31) + 220;
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x808810C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x808810F0: (empty; no StateID or vtable here refers to it) (by use) */
static void ol_noop_810f0(GM_CTX) {
    return;
}

/* 0x80881100: not read further (by use): calls setUpdateRate__Q23m3d6banm_cFf, SinFIdx__Q24nw4r4mathFf; fields + 1748, + 1750 */
static void ol_81100(GM_CTX) {
    I2_FN(0x80881100u);
    gptr sp = gm_frame_sp;
    NV_R(31, OL_RO_A200);
    NV_R(30, R(3));
    LFS(1, R(31) + 0);
    R(3) = R(3) + 1412;
    BL(0x8088112Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = (int16_t)ld16(base, (R(30) + 1748));
    R(3) = sp + 8;
    st16(base, (R(30) + 1750), R(0));
    st16(base, sp + 8, R(0));
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(31) + 4);
    FS(1, F(0) * F(1));
    BL(0x8088114Cu, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(0, R(31) + 8);
    R(3) = OL_RO_A234;
    LFS(2, R(3) + 88);
    LFS(4, R(3) + 80);
    LFS(3, R(3) + 84);
    FS(1, F(2) * F(1));
    FS(2, F(4) - F(3));
    FS(1, F(2) + F(1));
    FS(0, F(0) * F(1));
    STFS(R(30) + 1752, 0);
}

/* 0x80881190: not read further (by use): calls ol_80e30, ol_80d20, setUpdateRate__Q23m3d6banm_cFf, SinFIdx__Q24nw4r4mathFf; fields + 96, + 1348, + 1748, + 1750, + 1752 */
static void ol_81190(GM_CTX) {
    I2_FN(0x80881190u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0);
    NV_R(30, R(3));
    R(6) = (int16_t)ld16(base, (R(3) + 1748));
    R(4) = (int16_t)ld16(base, (R(3) + 1750));
    R(0) = R(6) + 16384;
    R(0) = R(0) & 0xFFFFu;
    R(5) = R(4) + 182;
    cr_cmp_u(ctx, 0, R(0), 0x7FFFu);
    st16(base, (R(3) + 1750), R(5));
    int skip_16 = 0;
    if (!CR_BIT(ctx, 1)) {
        R(5) = R(3) + 1748;
        R(4) = OL_DATA_43CE;
        R(3) = R(3) + 1750;
        BL(0x808811F0u, hle_fn_2_113680);
        R(3) = (int16_t)ld16(base, (R(30) + 1750));
        R(0) = R(3) + 16384;
        R(0) = R(0) & 0xFFFFu;
        if (CMPU(R(0), 0x7FFFu) <= 0) {
            skip_16 = 1;
        }
        if (!skip_16) {
            NV_R(31, 1);
            skip_16 = 1;
        }
    }
    if (!skip_16) {
        st16(base, sp + 12, R(5));
        R(3) = sp + 12;
        R(5) = sp + 10;
        st16(base, sp + 10, R(6));
        R(4) = OL_DATA_43D0;
        BL(0x80881228u, hle_fn_2_113570);
        R(3) = (int16_t)ld16(base, (R(30) + 1750));
        R(0) = R(3) + 16384;
        R(0) = R(0) & 0xFFFFu;
        if (CMPU(R(0), 0x7FFFu) <= 0) {
            NV_R(31, 1);
        }
    }
    R(3) = R(30) + 1412;
    BL(0x80881248u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x8088125Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(2, R(30) + 1752);
    R(3) = OL_RO_A234;
    R(0) = (int16_t)ld16(base, (R(30) + 1750));
    FU(3) = FU(2) & ~0x8000000000000000ull;
    LFS(1, R(3) + 84);
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    FS(31, F(2) + F(1));
    LFS(0, R(3) + 88);
    F(1) = frsp(F(3));
    FS(30, F(0) - F(1));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    R(3) = 0x80940000u;
    LFS(0, F_0_00390625);
    FS(1, F(0) * F(1));
    BL(0x808812A0u, hle_SinFIdx__Q24nw4r4mathFf);
    FS(0, F(30) * F(1));
    R(3) = OL_BSS_D7E8;
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    LFS(1, R(3) + 4);
    FS(1, F(1) + F(31));
    FS(0, F(1) + F(0));
    STFS(R(30) + AC_POS_Y, 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = OL_SID_STOP;
        ctx->ctr = R(12);
        { ctx->lr = 0x808812E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80881310: (empty; no StateID or vtable here refers to it) (by use) */
static void ol_noop_81310(GM_CTX) {
    return;
}

/* 0x80881320: daObjLarry_c::dtor (vtable 0x809743D8 + 0x48) */
static void ol_dtor(GM_CTX) {
    I2_FN(0x80881320u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 296;
        R(4) = D_807797B0;
        R(6) = 1;
        R(3) = R(3) + 1764;
        BL(0x8088135Cu, __destroy_arr_802DCA98);
        R(3) = R(30) + 1512;
        R(4) = -1;
        BL(0x80881368u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30) + 1468;
        R(4) = -1;
        BL(0x80881374u, hle___dt__Q23m3d11anmTexSrt_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80881384u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x80881390u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x8088139Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x808813A8u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x808813B8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x808813E0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ol_sinit(GM_CTX) {
    I2_FN(0x808813E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 192;
    R(7) = 0x80370000u;
    NV_R(29, OL_PROFILE);
    R(6) = R(7) + 32200;
    R(11) = gm_u32(R(29) + 928);
    R(5) = R(29) + 928;
    R(3) = R(29) + 952;
    NV_R(28, OL_BSS_D7E8);
    LFS(2, D_80377DC8);
    R(4) = R(29) + 940;
    R(10) = gm_u32(R(5) + 4);
    R(9) = gm_u32(R(5) + 8);
    R(12) = R(28) + 0;
    LFS(0, R(6) + 8);
    NV_R(30, R(29) + 1072);
    LFS(1, R(6) + 4);
    R(8) = gm_u32(R(29) + 940);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 952);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    STFS(R(28) + 0, 2);
    STFS(R(12) + 4, 1);
    STFS(R(12) + 8, 0);
    gm_set_u32(sp + 116, R(11));
    gm_set_u32(sp + 120, R(10));
    gm_set_u32(sp + 124, R(9));
    gm_set_u32(sp + 128, R(8));
    gm_set_u32(sp + 132, R(7));
    gm_set_u32(sp + 136, R(6));
    gm_set_u32(sp + 140, R(5));
    gm_set_u32(sp + 144, R(4));
    gm_set_u32(sp + 148, R(0));
    BL(0x80881484u, hle_fn_2_112750);
    NV_R(26, R(3));
    R(4) = R(30);
    R(3) = R(28) + 28;
    BL(0x80881494u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 28;
    NV_R(25, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(11) = gm_u32(sp + 148);
    NV_R(30, OL_DATA_47A0);
    R(10) = gm_u32(sp + 128);
    NV_R(31, 0x80880000u);
    R(9) = gm_u32(sp + 132);
    R(4) = R(31) + 6112;
    R(8) = gm_u32(sp + 136);
    R(5) = R(28) + 16;
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(3) + 12, R(25));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 28, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80881500u, __register_global_object_8076D820);
    R(5) = R(29) + 964;
    R(4) = R(29) + 976;
    R(3) = R(29) + 988;
    R(11) = gm_u32(R(29) + 964);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1100);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 976);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 988);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 80, R(11));
    gm_set_u32(sp + 84, R(10));
    gm_set_u32(sp + 88, R(9));
    gm_set_u32(sp + 92, R(8));
    gm_set_u32(sp + 96, R(7));
    gm_set_u32(sp + 100, R(6));
    gm_set_u32(sp + 104, R(5));
    gm_set_u32(sp + 108, R(4));
    gm_set_u32(sp + 112, R(0));
    BL(0x8088155Cu, hle_fn_2_112760);
    NV_R(25, R(3));
    R(4) = R(27);
    R(3) = R(28) + 92;
    BL(0x8088156Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 92;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 6112;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 80;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 92, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x808815CCu, __register_global_object_8076D820);
    R(5) = R(29) + 1000;
    R(4) = R(29) + 1012;
    R(3) = R(29) + 1024;
    R(11) = gm_u32(R(29) + 1000);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1128);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1012);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1024);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 44, R(11));
    gm_set_u32(sp + 48, R(10));
    gm_set_u32(sp + 52, R(9));
    gm_set_u32(sp + 56, R(8));
    gm_set_u32(sp + 60, R(7));
    gm_set_u32(sp + 64, R(6));
    gm_set_u32(sp + 68, R(5));
    gm_set_u32(sp + 72, R(4));
    gm_set_u32(sp + 76, R(0));
    BL(0x80881628u, hle_fn_2_112770);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 156;
    BL(0x80881638u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 156;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 6112;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 144;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 156, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80881698u, __register_global_object_8076D820);
    R(5) = R(29) + 1036;
    R(4) = R(29) + 1048;
    R(3) = R(29) + 1060;
    R(11) = gm_u32(R(29) + 1036);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1156);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1048);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1060);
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
    BL(0x808816F4u, hle_fn_2_112780);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 220;
    BL(0x80881704u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 220;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = R(31) + 6112;
    R(11) = gm_u32(sp + 40);
    R(5) = R(28) + 208;
    R(10) = gm_u32(sp + 20);
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(28) + 220, R(30));
    gm_set_u32(R(3) + 48, R(29));
    BL(0x80881764u, __register_global_object_8076D820);
    R(11) = sp + 192;
}

/* 0x80881B20: the profile's build (OBJ_LUDWIG): new daObjLudwig_c, its constructor inlined (the vtable 0x80974870) */
static void obl_build(GM_CTX) {
    I2_FN(0x80881B20u);
    R(3) = 2192;
    BL(0x80881B34u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80881B40u, hle_fn_2_1143A0);
    }
}

/* 0x80881B50: daObjLudwig_c::daObjLudwig_c (by use: the build's constructor, the vtable 0x80974870) */
static void obl_ctor(GM_CTX) {
    I2_FN(0x80881B50u);
    NV_R(29, R(3));
    BL(0x80881B70u, hle___ct__5dEn_cFv);
    R(3) = R(29) + 1316;
    R(4) = OBL_VTABLE;
    gm_set_u32(R(29) + FB_VTABLE, R(4));
    BL(0x80881B84u, __ct__16dHeapAllocator_cFv_80069020);
    NV_R(30, 0);
    gm_set_u32(R(29) + 1344, R(30));
    R(3) = R(29) + 1348;
    BL(0x80881B94u, hle_fn_8016A2F0);
    gm_set_u32(R(29) + 1360, R(30));
    R(3) = D_803295D8;
    gm_set_u32(R(29) + 1364, R(3));
    R(3) = R(29) + 1376;
    gm_set_u32(R(29) + 1368, R(30));
    gm_set_u32(R(29) + 1372, R(30));
    BL(0x80881BB4u, hle___ct__12mAllocator_cFv);
    gm_set_u32(R(29) + 1404, R(30));
    R(3) = D_80329578;
    gm_set_u32(R(29) + 1364, R(3));
    R(3) = R(29) + 1412;
    BL(0x80881BCCu, __ct__18StandOnTopColliderFv_800DB130);
    R(9) = R(29) + 1508;
    NV_R(31, D_80350068);
    R(0) = R(9) + 12;
    R(8) = OBL_DATA_7C40;
    gm_set_u32(R(29) + 1520, R(31));
    R(3) = R(29) + 1536;
    R(4) = D_807E0220;
    R(5) = D_807E0270;
    gm_set_u32(R(29) + 1516, R(0));
    R(6) = 40;
    R(7) = 4;
    gm_set_u32(R(29) + 1512, R(30));
    gm_set_u32(R(9) + 16, R(9));
    gm_set_u32(R(29) + 1528, R(30));
    gm_set_u32(R(29) + 1532, R(30));
    gm_set_u32(R(29) + 1508, R(8));
    BL(0x80881C20u, __construct_array_802DC9A0);
    R(3) = R(29) + 1696;
    BL(0x80881C28u, fn_800E8130);
    R(9) = R(29) + 1720;
    R(0) = R(9) + 12;
    R(8) = OBL_DATA_B628;
    gm_set_u32(R(29) + 1732, R(31));
    R(3) = R(29) + 1748;
    R(4) = D_807F31E0;
    R(5) = D_807F3230;
    gm_set_u32(R(29) + 1728, R(0));
    R(6) = 24;
    R(7) = 4;
    gm_set_u32(R(29) + 1724, R(30));
    gm_set_u32(R(9) + 16, R(9));
    gm_set_u32(R(29) + 1740, R(30));
    gm_set_u32(R(29) + 1744, R(30));
    gm_set_u32(R(29) + 1720, R(8));
    BL(0x80881C74u, __construct_array_802DC9A0);
    R(3) = R(29) + 1844;
    BL(0x80881C7Cu, fn_800E8130);
    NV_R(31, R(29) + 1888);
    R(3) = R(31);
    BL(0x80881C88u, hle___ct__Q23EGG6EffectFv);
    gm_set_u32(R(31) + 276, R(30));
    R(4) = D_80310ED8;
    R(3) = R(29);
    gm_set_u32(R(31) + 280, R(30));
    gm_set_u8(R(31) + 284, (uint8_t)R(30));
    gm_set_u8(R(31) + 285, (uint8_t)R(30));
    gm_set_u32(R(31) + 288, R(30));
    gm_set_u32(R(31) + 292, R(30));
    gm_set_u32(R(31) + 0, R(4));
    st16(base, (R(29) + 2184), R(30));
}

/* 0x80881CD0: not read further (by use): no calls */
static void obl_81cd0(GM_CTX) {
    R(3) = 0x80940000u;
    R(4) = OBL_RO_A2A0;
    LFS(1, F_64);
    LFS(0, R(4) + 4);
    FS(1, F(1) * F(0));
}

/* 0x80881CF0: not read further (by use): calls CosFIdx__Q24nw4r4mathFf, obl_81cd0 */
static void obl_81cf0(GM_CTX) {
    I2_FN(0x80881CF0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    R(5) = OBL_RO_A2A0;
    LFS(0, F_182_044);
    LFS(1, R(5) + 12);
    R(4) = sp + 8;
    FS(0, F(1) * F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    NV_R(31, R(3));
    R(0) = gm_u32(sp + 20);
    st16(base, sp + 8, R(0));
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    R(3) = 0x80940000u;
    LFS(0, F_0_00390625_A2D4);
    FS(1, F(0) * F(1));
    BL(0x80881D4Cu, hle_CosFIdx__Q24nw4r4mathFf);
    FU(31) = FU(1);
    R(3) = R(31);
    BL(0x80881D58u, hle_fn_2_114520);
    FS(1, F(1) * F(31));
}

/* 0x80881D80: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1348, + 1360 (by use) */
static void obl_createModel_1d80(GM_CTX) {
    I2_FN(0x80881D80u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, OBL_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80881DC0u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 40;
    R(3) = R(3) + 4;
    BL(0x80881DD8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = R(30) + 40;
    BL(0x80881DE8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 8;
    R(5) = R(29) + 1316;
    R(6) = 288;
    R(7) = 1;
    R(8) = 0;
    BL(0x80881E0Cu, hle_fn_8016A3A0);
    R(3) = R(29) + 1348;
    BL(0x80881E14u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 60;
    BL(0x80881E20u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1360, R(3));
    R(4) = sp + 20;
    R(5) = sp + 16;
    R(6) = R(29) + 1316;
    gm_set_u32(sp + 16, R(3));
    R(3) = R(29) + 1364;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 20, R(31));
    BL(0x80881E48u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(0) = gm_u32(R(29) + 1360);
    R(3) = R(29) + 1364;
    gm_set_u32(sp + 12, R(0));
    R(4) = R(29) + 1348;
    R(5) = sp + 12;
    R(6) = 0;
    R(7) = 0;
    BL(0x80881E68u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1364;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80881E80u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80940000u;
    R(3) = R(29) + 1364;
    LFS(1, F_1_A2D8);
    R(4) = 0;
    BL(0x80881E94u, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
    R(3) = R(29) + 1316;
    BL(0x80881E9Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80881EC0: daObjLudwig_c::create (vtable 0x80974870 + 0x8) */
static void obl_create(GM_CTX) {
    I2_FN(0x80881EC0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(31, R(3));
    NV_R(28, OBL_RO_A298);
    BL(0x80881EE4u, hle_fn_2_1145D0);
    NV_R(29, R(28) + 8);
    R(3) = R(31);
    LFS(0, R(29) + 4);
    STFS(R(31) + AC_SCALE_X, 0);
    STFS(R(31) + AC_SCALE_Y, 0);
    STFS(R(31) + AC_SCALE_Z, 0);
    BL(0x80881F00u, hle_fn_2_114520);
    LFS(0, R(28) + 68);
    R(3) = 0x80430000u;
    R(0) = gm_u8(D_80429D28);
    R(4) = R(31);
    FS(4, F(1) * F(0));
    LFS(1, R(28) + 72);
    gm_set_u8(R(31) + 1486, (uint8_t)R(0));
    R(3) = R(31) + 1412;
    FU(2) = FU(1);
    LFS(3, R(28) + 76);
    FU(5) = FU(4) ^ 0x8000000000000000ull;
    R(5) = 0;
    R(6) = 1;
    R(7) = 0;
    BL(0x80881F3Cu, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    R(3) = 0;
    R(0) = 10;
    gm_set_u8(R(31) + 1478, (uint8_t)R(3));
    R(3) = R(31) + 1412;
    gm_set_u8(R(31) + 1483, (uint8_t)R(0));
    BL(0x80881F54u, addToList__13BasicColliderFv_800DAE80);
    LFS(6, R(28) + 72);
    NV_R(30, R(31) + 1520);
    LFS(5, R(28) + 80);
    NV_R(27, R(31) + 1536);
    LFS(4, R(28) + 84);
    NV_R(26, 0);
    LFS(3, R(28) + 88);
    LFS(2, R(29) + 20);
    LFS(1, R(29) + 24);
    LFS(0, R(29) + 28);
    LFS(7, R(29) + 32);
    LFS(8, R(29) + 36);
    LFS(9, R(29) + 40);
    STFS(R(31) + 800, 6);
    STFS(R(31) + 804, 5);
    STFS(R(31) + 792, 4);
    STFS(R(31) + 796, 3);
    STFS(R(31) + 1572, 6);
    STFS(R(31) + 1612, 2);
    STFS(R(31) + 1652, 1);
    STFS(R(31) + 1692, 0);
    STFS(R(31) + 1548, 6);
    STFS(R(31) + 1552, 6);
    STFS(R(31) + 1556, 6);
    STFS(R(31) + 1588, 6);
    STFS(R(31) + 1592, 7);
    STFS(R(31) + 1596, 6);
    STFS(R(31) + 1628, 6);
    STFS(R(31) + 1632, 8);
    STFS(R(31) + 1636, 6);
    STFS(R(31) + 1668, 6);
    STFS(R(31) + 1672, 9);
    STFS(R(31) + 1676, 6);
    STFS(R(31) + 1560, 6);
    STFS(R(31) + 1564, 6);
    STFS(R(31) + 1568, 6);
    STFS(R(31) + 1600, 6);
    STFS(R(31) + 1604, 6);
    STFS(R(31) + 1608, 6);
    STFS(R(31) + 1640, 6);
    STFS(R(31) + 1644, 6);
    STFS(R(31) + 1648, 6);
    STFS(R(31) + 1680, 6);
    STFS(R(31) + 1684, 6);
    STFS(R(31) + 1688, 6);
    for (;;) {
        R(3) = R(30);
        R(4) = R(27);
        BL(0x80882014u, fn_802BE800);
        R(3) = gm_u32(R(31) + 1532);
        NV_R(26, R(26) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(26), 4);
        NV_R(27, R(27) + 40);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 1532, R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = R(28) + 8;
    LFS(5, R(28) + 72);
    LFS(1, R(3) + 12);
    NV_R(30, R(31) + 1732);
    LFS(4, R(28) + 92);
    NV_R(26, 0);
    FU(0) = FU(1) ^ 0x8000000000000000ull;
    LFS(3, R(28) + 96);
    LFS(2, R(28) + 100);
    NV_R(28, R(31) + 1748);
    STFS(R(31) + 1768, 5);
    STFS(R(31) + 1792, 4);
    STFS(R(31) + 1816, 3);
    STFS(R(31) + 1840, 2);
    STFS(R(31) + 1760, 5);
    STFS(R(31) + 1784, 0);
    STFS(R(31) + 1808, 1);
    STFS(R(31) + 1832, 5);
    STFS(R(31) + 1764, 5);
    STFS(R(31) + 1788, 5);
    STFS(R(31) + 1812, 5);
    STFS(R(31) + 1836, 5);
    for (;;) {
        R(3) = R(30);
        R(4) = R(28);
        BL(0x80882094u, fn_802BE800);
        R(3) = gm_u32(R(31) + 1744);
        NV_R(26, R(26) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(26), 4);
        NV_R(28, R(28) + 24);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 1744, R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = R(31);
    BL(0x808820B8u, hle_fn_2_114BE0);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = OBL_SID_BATTLEREADY;
    ctx->ctr = R(12);
    { ctx->lr = 0x808820D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(11) = sp + 32;
    R(3) = 1;
}

/* 0x808820F0: daObjLudwig_c::execute (vtable 0x80974870 + 0x20) */
static void obl_execute(GM_CTX) {
    I2_FN(0x808820F0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = ld16(base, (R(3) + 2184));
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        st16(base, (R(3) + 2184), R(0));
    }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80882128u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1412);
    R(3) = R(31) + 1412;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8088213Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80882160: daObjLudwig_c::postExecute (vtable 0x80974870 + 0x28) */
static void obl_postExecute(GM_CTX) {
    I2_FN(0x80882160u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        BL(0x80882188u, hle_fn_2_114A00);
    }
    R(3) = R(30);
    R(4) = R(31);
    BL(0x80882194u, hle_afterExecute__5dEn_cFi);
}

/* 0x808821B0: probably the model's matrix (setDrawMatrix / calcWorld); calls PSMTXTrans_801C0BD0, applyRotationZ__4mMtxFPs, PSMTXConcat_801C0540, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d; fields + 172, + 176, + 180, + 260 (by use) */
static void obl_calcModel_21b0(GM_CTX) {
    I2_FN(0x808821B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    R(3) = R(3) + 124;
    BL(0x808821D8u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x808821ECu, hle_applyRotationZ__4mMtxFPs);
    R(4) = 0x80940000u;
    R(3) = sp + 24;
    LFS(1, F_0_A2E0);
    STFS(sp + 12, 1);
    FU(2) = FU(1);
    FU(3) = FU(1);
    STFS(sp + 16, 1);
    STFS(sp + 20, 1);
    BL(0x80882210u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 124;
    R(4) = sp + 24;
    R(5) = R(3);
    BL(0x80882220u, PSMTXConcat_801C0540);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x8088222Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x80882238u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
}

/* 0x80882250: daObjLudwig_c::draw (vtable 0x80974870 + 0x2C) */
static void obl_draw(GM_CTX) {
    I2_FN(0x80882250u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0);
    NV_R(30, R(3));
    for (;;) {
        R(5) = R(31);
        R(3) = sp + 12;
        R(4) = R(30) + 1348;
        R(6) = 2;
        BL(0x80882280u, hle_fn_8000D5B0);
        R(0) = gm_u8(R(30) + 1408);
        R(4) = R(31);
        gm_set_u8(sp + 15, (uint8_t)R(0));
        R(3) = R(30) + 1348;
        R(6) = sp + 8;
        R(5) = 2;
        R(0) = gm_u32(sp + 12);
        R(7) = 0;
        gm_set_u32(sp + 8, R(0));
        BL(0x808822A8u, hle_fn_80168880);
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 2) >= 0) break;
        GM_LOOP();
    }
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808822C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x808822F0: daObjLudwig_c::doDelete (vtable 0x80974870 + 0x14) */
static void obl_doDelete(GM_CTX) {
    I2_FN(0x808822F0u);
    R(3) = R(3) + 1412;
    BL(0x80882304u, fn_800DAED0);
    R(3) = 1;
}

/* 0x80882320: not read further (by use): no calls; fields + 1700, + 1704, + 1868, + 1872 */
static void obl_82320(GM_CTX) {
    R(4) = gm_u32(R(3) + 1868);
    LFS(0, R(3) + 1872);
    LFS(1, R(4) + 12);
    LFS(2, R(4) + 0);
    FS(0, F(0) * F(1));
    LFS(3, R(3) + 1704);
    LFS(4, R(3) + 1700);
    FS(1, F(2) + F(0));
    if (wm_fge(GM_PASS, 1, 3)) {
        FS(0, F(1) - F(3));
        FS(1, F(3) - F(0));
    }
    if (!wm_fle(GM_PASS, 1, 4)) return;
    FS(0, F(1) - F(4));
    FS(1, F(4) - F(0));
}

/* 0x80882370: not read further (by use): no calls */
static void obl_82370(GM_CTX) {
    R(0) = 1;
    gm_set_u8(R(3) + 1876, (uint8_t)R(0));
}

/* 0x80882380: not read further (by use): no calls */
static void obl_82380(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 1876, (uint8_t)R(0));
}

/* 0x80882390: not read further (by use): no calls */
static void obl_82390(GM_CTX) {
    R(5) = 0x80940000u;
    R(4) = 0x80940000u;
    LFS(1, F_0_A2E0);
    R(5) = 0;
    LFS(0, F_1_A2D8);
    R(0) = R(3) + 1696;
    gm_set_u8(R(3) + 1408, (uint8_t)R(5));
    gm_set_u32(R(3) + 1868, R(0));
    STFS(R(3) + 1872, 1);
    gm_set_u8(R(3) + 1876, (uint8_t)R(5));
    STFS(R(3) + 1880, 1);
    STFS(R(3) + 1884, 0);
}

/* 0x808823D0: not read further (by use): calls fn_800E81E0, obl_82320, obl_82380, obl_82370, fn_800E8770; fields + 1696, + 1708, + 1856, + 1876, + 1880, + 1884 */
static void obl_823d0(GM_CTX) {
    I2_FN(0x808823D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, OBL_RO_A298);
    NV_R(30, R(3));
    R(3) = R(3) + 1696;
    BL(0x80882400u, fn_800E81E0);
    R(0) = gm_u8(R(30) + 1876);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_17 = 0;
    if (!CR_BIT(ctx, 2)) {
        LFS(31, R(30) + 1696);
        R(3) = R(30);
        BL(0x80882418u, hle_fn_2_114B70);
        FS(1, F(31) - F(1));
        LFS(0, R(31) + 72);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            FU(1) = FU(1) ^ 0x8000000000000000ull;
        }
        LFS(0, R(31) + 64);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            skip_17 = 1;
        }
        if (!skip_17) {
            R(3) = R(30);
            BL(0x80882444u, hle_fn_2_114BD0);
            LFS(1, R(30) + 1708);
            LFS(0, R(31) + 72);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                LFS(1, R(31) + 64);
            } else {
                LFS(1, R(31) + 104);
            }
            LFS(2, R(30) + 1856);
            LFS(0, R(31) + 72);
            STFS(R(30) + 1708, 1);
            cr_fcmp(ctx, 0, F(2), F(0));
            if (CR_BIT(ctx, 1)) {
                LFS(0, R(31) + 64);
            } else {
                LFS(0, R(31) + 104);
            }
            STFS(R(30) + 1856, 0);
            skip_17 = 1;
        }
    }
    if (!skip_17) {
        LFS(31, R(30) + 1696);
        R(3) = R(30);
        BL(0x80882494u, hle_fn_2_114B70);
        FS(1, F(31) - F(1));
        LFS(0, R(31) + 72);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            FU(1) = FU(1) ^ 0x8000000000000000ull;
        }
        LFS(0, R(31) + 64);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x808824C0u, hle_fn_2_114BC0);
            LFS(1, R(30) + 1708);
            LFS(0, R(31) + 108);
            LFS(2, R(30) + 1856);
            FS(1, F(0) * F(1));
            FS(0, F(0) * F(2));
            STFS(R(30) + 1708, 1);
            STFS(R(30) + 1856, 0);
        }
    }
    LFS(1, R(30) + 1696);
    R(3) = sp + 8;
    R(4) = R(30) + 1508;
    BL(0x808824ECu, fn_800E8770);
    LFS(2, sp + 12);
    LFS(1, R(30) + 1884);
    LFS(0, R(31) + 72);
    FS(2, F(2) * F(1));
    LFS(1, R(30) + 1880);
    STFS(R(30) + AC_SPEED_X, 0);
    FS(1, F(1) + F(2));
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_POS_Y, 1);
    STFS(R(30) + AC_SPEED_Z, 0);
}

/* 0x80882540: not read further (by use): calls fn_800E81E0, fn_800E85A0; fields + 260, + 1844, + 1884 */
static void obl_82540(GM_CTX) {
    I2_FN(0x80882540u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1844;
    BL(0x8088255Cu, fn_800E81E0);
    LFS(1, R(31) + 1844);
    R(3) = R(31) + 1720;
    BL(0x80882568u, fn_800E85A0);
    R(3) = 0x80430000u;
    R(0) = 0x43300000u;
    LFS(0, F_182_044);
    R(3) = 0x80940000u;
    gm_set_u32(sp + 16, R(0));
    FS(1, F(1) * F(0));
    { uint32_t ea_ = (R(3) - 23800); FU(2) = ld64(base, ea_); }
    LFS(0, R(31) + 1884);
    FU(1) = fctiw_bits(F(1), 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(1)); }
    R(0) = gm_u32(sp + 12);
    R(0) = (int16_t)R(0);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(0));
    { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    FS(0, F(0) * F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 28);
    st16(base, (R(31) + AC_ANGLE_Z), R(0));
}

/* 0x808825D0: not read further (by use): no calls; fields + 172, + 176 */
static void obl_825d0(GM_CTX) {
    I2_FN(0x808825D0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    R(4) = OBL_DATA_4860;
    LFS(0, F_M64);
    R(6) = sp + 8;
    LFS(1, R(3) + AC_POS_Y);
    R(5) = 0;
    LFS(2, R(3) + AC_POS_X);
    R(7) = 0;
    STFS(sp + 8, 2);
    R(8) = 0;
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    { uint32_t ea_ = R(3) + 1888; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x80882620u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80882630: daObjLudwig_c::initializeState_Wait (its StateID's, sinit) */
static void obl_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x80882640: daObjLudwig_c::finalizeState_Wait (its StateID's, sinit) */
static void obl_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x80882650: daObjLudwig_c::executeState_Wait (its StateID's, sinit) */
static void obl_executeState_Wait(GM_CTX) {
    return;
}

/* 0x80882660: daObjLudwig_c::initializeState_BattleReady (its StateID's, sinit) */
static void obl_initializeState_BattleReady(GM_CTX) {
    I2_FN(0x80882660u);
    R(4) = R(3) + 1520;
    NV_R(31, OBL_RO_A298);
    NV_R(30, R(3));
    LFS(1, R(31) + 64);
    R(5) = gm_u32(R(3) + 1516);
    R(4) = gm_u32(R(3) + 1524);
    R(3) = R(3) + 1696;
    LFS(2, R(5) + 36);
    LFS(3, R(4) + 36);
    R(4) = 2;
    BL(0x808826A4u, fn_800E81B0);
    R(4) = gm_u32(R(30) + 1728);
    R(3) = R(30) + 1844;
    R(5) = gm_u32(R(30) + 1736);
    LFS(2, R(4) + 20);
    R(4) = 1;
    LFS(3, R(5) + 20);
    LFS(1, R(31) + 64);
    BL(0x808826C4u, fn_800E81B0);
    R(3) = R(31) + 8;
    LFS(0, R(31) + 72);
    LFS(1, R(3) + 44);
    STFS(R(30) + AC_SPEED_Y, 1);
    STFS(R(30) + AC_ACCEL_Y, 0);
}

/* 0x808826F0: daObjLudwig_c::finalizeState_BattleReady (its StateID's, sinit) */
static void obl_finalizeState_BattleReady(GM_CTX) {
    return;
}

/* 0x80882700: daObjLudwig_c::executeState_BattleReady (its StateID's, sinit) */
static void obl_executeState_BattleReady(GM_CTX) {
    I2_FN(0x80882700u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1364);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1364;
    { ctx->lr = 0x80882728u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80882730u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80882738u, hle_fn_2_114D90);
    R(3) = R(31);
    BL(0x80882740u, hle_doSpriteMovement);
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    st16(base, (R(31) + 1476), R(0));
}

/* 0x80882760: daObjLudwig_c::initializeState_Battle (its StateID's, sinit) */
static void obl_initializeState_Battle(GM_CTX) {
    return;
}

/* 0x80882770: daObjLudwig_c::finalizeState_Battle (its StateID's, sinit) */
static void obl_finalizeState_Battle(GM_CTX) {
    return;
}

/* 0x80882780: daObjLudwig_c::executeState_Battle (its StateID's, sinit) */
static void obl_executeState_Battle(GM_CTX) {
    I2_FN(0x80882780u);
    NV_R(31, R(3));
    BL(0x80882798u, hle_fn_2_114C20);
    R(3) = R(31);
    BL(0x808827A0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x808827A8u, hle_fn_2_114D90);
    R(3) = R(31);
    BL(0x808827B0u, hle_doSpriteMovement);
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    R(3) = R(31);
    st16(base, (R(31) + 1476), R(0));
    BL(0x808827C0u, hle_fn_2_114E20);
}

/* 0x808827E0: daObjLudwig_c::initializeState_EndDemo (its StateID's, sinit) */
static void obl_initializeState_EndDemo(GM_CTX) {
    return;
}

/* 0x808827F0: daObjLudwig_c::finalizeState_EndDemo (its StateID's, sinit) */
static void obl_finalizeState_EndDemo(GM_CTX) {
    return;
}

/* 0x80882800: daObjLudwig_c::executeState_EndDemo (its StateID's, sinit) */
static void obl_executeState_EndDemo(GM_CTX) {
    I2_FN(0x80882800u);
    NV_R(31, OBL_RO_A298);
    NV_R(30, R(3));
    BL(0x80882824u, hle_fn_2_114C20);
    R(3) = R(30);
    BL(0x8088282Cu, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80882834u, hle_fn_2_114D90);
    R(3) = R(30);
    BL(0x8088283Cu, hle_doSpriteMovement);
    LFS(1, R(30) + 1884);
    LFS(0, R(31) + 124);
    R(0) = (int16_t)ld16(base, (R(30) + AC_ANGLE_Z));
    FS(1, F(1) * F(0));
    LFS(0, R(31) + 128);
    st16(base, (R(30) + 1476), R(0));
    cr_fcmp(ctx, 0, F(1), F(0));
    STFS(R(30) + 1884, 1);
    if (CR_BIT(ctx, 0)) {
        LFS(0, R(31) + 72);
        STFS(R(30) + 1884, 0);
    }
}

/* 0x80882880: daObjLudwig_c::dtor (vtable 0x80974870 + 0x48) */
static void obl_dtor(GM_CTX) {
    I2_FN(0x80882880u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x760u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x808828C8u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x808828DCu, hle___dt__Q23EGG6EffectFv);
            }
        }
    }
    R(3) = R(29) + 1844;
    R(4) = -1;
    BL(0x808828E8u, fn_800E8160);
    R(3) = R(29) + 1748;
    R(4) = D_807F3230;
    R(5) = 24;
    R(6) = 4;
    BL(0x80882900u, __destroy_arr_802DCA98);
    { uint32_t a_ = R(29); R(31) = a_ + 0x6B8u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31) + 12;
            R(4) = -1;
            BL(0x80882918u, fn_802BE7C0);
            R(3) = R(31);
            R(4) = 0;
            BL(0x80882924u, fn_802BE7C0);
        }
    }
    R(3) = R(29) + 1696;
    R(4) = -1;
    BL(0x80882930u, fn_800E8160);
    R(3) = R(29) + 1536;
    R(4) = D_807E0270;
    R(5) = 40;
    R(6) = 4;
    BL(0x80882948u, __destroy_arr_802DCA98);
    { uint32_t a_ = R(29); R(31) = a_ + 0x5E4u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31) + 12;
            R(4) = -1;
            BL(0x80882960u, fn_802BE7C0);
            R(3) = R(31);
            R(4) = 0;
            BL(0x8088296Cu, fn_802BE7C0);
        }
    }
    { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8088297Cu, __dt__13BasicColliderFv_800DAE00);
    }
    R(3) = R(29) + 1364;
    R(4) = -1;
    BL(0x80882988u, hle___dt__Q23m3d11anmTexSrt_cFv);
    R(3) = R(29) + 1348;
    R(4) = -1;
    BL(0x80882994u, hle_fn_8016A340);
    R(3) = R(29) + 1316;
    R(4) = -1;
    BL(0x808829A0u, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29);
    R(4) = 0;
    BL(0x808829ACu, hle___dt__5dEn_cFv);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x808829BCu, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x808829E0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void obl_sinit(GM_CTX) {
    I2_FN(0x808829E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 176;
    NV_R(29, OBL_PROFILE);
    R(3) = R(29) + 804;
    NV_R(27, gm_u32(R(29) + 804));
    R(6) = R(29) + 816;
    R(5) = R(29) + 828;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, OBL_BSS_D8F8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 948;
    R(10) = gm_u32(R(29) + 816);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 828);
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
    BL(0x80882A64u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, OBL_DATA_4C3C);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x80880000u);
    R(11) = gm_u32(sp + 148);
    R(4) = R(31) + 11552;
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
    BL(0x80882ACCu, __register_global_object_8076D820);
    R(3) = R(29) + 840;
    R(6) = R(29) + 852;
    R(5) = R(29) + 864;
    NV_R(27, gm_u32(R(29) + 840));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 976;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 852);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 864);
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
    BL(0x80882B2Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 11552;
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
    BL(0x80882B88u, __register_global_object_8076D820);
    R(3) = R(29) + 876;
    R(6) = R(29) + 888;
    R(5) = R(29) + 900;
    NV_R(27, gm_u32(R(29) + 876));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1012;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 888);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 900);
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
    BL(0x80882BE8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 11552;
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
    BL(0x80882C44u, __register_global_object_8076D820);
    R(3) = R(29) + 912;
    R(6) = R(29) + 924;
    R(5) = R(29) + 936;
    NV_R(27, gm_u32(R(29) + 912));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1044;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 924);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 936);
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
    BL(0x80882CA4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 11552;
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
    BL(0x80882D00u, __register_global_object_8076D820);
    R(11) = sp + 176;
}

/* 0x80882EA0: the profile's build (OBJ_MORTON): new daObjMorton_c, its constructor inlined (the vtable 0x80974CE0) */
static void om_build(GM_CTX) {
    I2_FN(0x80882EA0u);
    R(3) = 1992;
    BL(0x80882EB4u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80882EC0u, hle_fn_2_115720);
    }
}

/* 0x80882ED0: daObjMorton_c::daObjMorton_c (by use: the build's constructor, the vtable 0x80974CE0) */
static void om_ctor(GM_CTX) {
    I2_FN(0x80882ED0u);
    NV_R(29, R(3));
    BL(0x80882EF0u, hle___ct__5dEn_cFv);
    R(3) = R(29) + 1316;
    R(4) = OM_VTABLE;
    gm_set_u32(R(29) + FB_VTABLE, R(4));
    BL(0x80882F04u, __ct__16dHeapAllocator_cFv_80069020);
    NV_R(31, 0);
    gm_set_u32(R(29) + 1344, R(31));
    R(3) = R(29) + 1348;
    BL(0x80882F14u, hle_fn_8016A2F0);
    R(3) = R(29) + 1360;
    BL(0x80882F1Cu, hle___ct__9dBg_ctr_cFv);
    gm_set_u32(R(29) + 1588, R(31));
    R(3) = D_803295D8;
    gm_set_u32(R(29) + 1592, R(3));
    R(3) = R(29) + 1604;
    gm_set_u32(R(29) + 1596, R(31));
    gm_set_u32(R(29) + 1600, R(31));
    BL(0x80882F3Cu, hle___ct__12mAllocator_cFv);
    R(3) = 0x80940000u;
    LFS(0, F_0_A3C0);
    R(4) = D_80329578;
    NV_R(30, R(29) + 1692);
    gm_set_u32(R(29) + 1592, R(4));
    R(3) = R(30);
    gm_set_u32(R(29) + 1632, R(31));
    STFS(R(29) + 1684, 0);
    BL(0x80882F64u, hle___ct__Q23EGG6EffectFv);
    gm_set_u32(R(30) + 276, R(31));
    R(4) = D_80310ED8;
    R(3) = R(29);
    gm_set_u32(R(30) + 280, R(31));
    gm_set_u8(R(30) + 284, (uint8_t)R(31));
    gm_set_u8(R(30) + 285, (uint8_t)R(31));
    gm_set_u32(R(30) + 288, R(31));
    gm_set_u32(R(30) + 292, R(31));
    gm_set_u32(R(30) + 0, R(4));
    st16(base, (R(29) + 1988), R(31));
    gm_set_u32(R(29) + 1640, R(31));
    gm_set_u32(R(29) + 1644, R(31));
}

/* 0x80882FC0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1348, + 1588 (by use) */
static void om_createModel_2fc0(GM_CTX) {
    I2_FN(0x80882FC0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, OM_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80883000u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 44;
    R(3) = R(3) + 4;
    BL(0x80883018u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = R(30) + 44;
    BL(0x80883028u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 8;
    R(5) = R(29) + 1316;
    R(6) = 288;
    R(7) = 1;
    R(8) = 0;
    BL(0x8088304Cu, hle_fn_8016A3A0);
    R(3) = R(29) + 1348;
    BL(0x80883054u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 64;
    BL(0x80883060u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1588, R(3));
    R(4) = sp + 20;
    R(5) = sp + 16;
    R(6) = R(29) + 1316;
    gm_set_u32(sp + 16, R(3));
    R(3) = R(29) + 1592;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 20, R(31));
    BL(0x80883088u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(0) = gm_u32(R(29) + 1588);
    R(3) = R(29) + 1592;
    gm_set_u32(sp + 12, R(0));
    R(4) = R(29) + 1348;
    R(5) = sp + 12;
    R(6) = 0;
    R(7) = 0;
    BL(0x808830A8u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1592;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x808830C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 1316;
    BL(0x808830C8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x808830F0: not read further (by use): calls testFlag__10daPlBase_cFi, om_835b0, HurtMarioBecauseOfBeingSquashed */
static void om_830f0(GM_CTX) {
    I2_FN(0x808830F0u);
    NV_R(30, R(3));
    R(0) = gm_u8(R(4) + 908);
    if (CMPU(R(0), 0x1u) == 0) {
        NV_R(31, R(4));
        R(4) = 29;
        R(3) = R(31);
        BL(0x80883124u, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30);
            R(4) = 1;
            BL(0x80883138u, hle_fn_2_115E00);
        }
        R(3) = R(31);
        R(4) = R(30);
        R(5) = 3;
        BL(0x80883148u, hle_HurtMarioBecauseOfBeingSquashed);
        return;
    }
    R(0) = ld16(base, (R(4) + 8));
    if (CMPU(R(0), 0xFEu) == 0) {
        R(0) = gm_u8(R(4) + 3800);
        if (CMPS(R(0), 0) != 0) {
            R(3) = gm_u32(R(4) + 1528);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80883178u; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(30);
                R(4) = 1;
                BL(0x8088318Cu, hle_fn_2_115E00);
            } else {
                R(3) = R(30);
                R(4) = 0;
                BL(0x8088319Cu, hle_fn_2_115E00);
            }
        }
    }
}

/* 0x808831C0: daObjMorton_c::create (vtable 0x80974CE0 + 0x8) */
static void om_create(GM_CTX) {
    I2_FN(0x808831C0u);
    gptr sp = gm_frame_sp;
    NV_R(30, OM_RO_A338);
    NV_R(29, R(3));
    LFS(0, R(3) + AC_POS_Y);
    STFS(R(3) + 1648, 0);
    BL(0x808831F0u, hle_fn_2_115810);
    LFS(4, R(30) + 140);
    STFS(R(29) + AC_SCALE_X, 4);
    R(7) = FN_OM_830F0;
    LFS(5, R(29) + AC_SCALE_Z);
    NV_R(31, 0);
    STFS(R(29) + AC_SCALE_Y, 4);
    R(4) = R(29);
    LFS(3, R(30) + 144);
    R(3) = R(29) + 1360;
    LFS(2, R(30) + 136);
    R(5) = sp + 28;
    LFS(1, R(30) + 148);
    R(8) = sp + 16;
    LFS(0, R(30) + 152);
    R(6) = 3;
    STFS(sp + 16, 4);
    STFS(sp + 20, 4);
    STFS(sp + 24, 5);
    STFS(sp + 28, 3);
    STFS(sp + 32, 2);
    STFS(sp + 36, 1);
    STFS(sp + 40, 0);
    gm_set_u32(sp + 44, R(7));
    gm_set_u32(sp + 48, R(31));
    gm_set_u32(sp + 52, R(31));
    STFS(sp + 8, 4);
    R(7) = gm_u8(R(29) + 911);
    STFS(sp + 12, 4);
    BL(0x80883268u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(3) = R(29) + 1360;
    BL(0x80883270u, hle_entry__9dBg_ctr_cFv);
    R(5) = R(30) + 0;
    R(0) = 3;
    LFS(2, R(29) + 1648);
    LFS(1, R(5) + 64);
    R(3) = R(29);
    LFS(0, R(5) + 96);
    R(4) = OM_SID_DEMOWAIT;
    FS(3, F(2) + F(1));
    LFS(9, R(30) + 136);
    FS(0, F(2) + F(0));
    LFS(8, R(30) + 156);
    LFS(7, R(30) + 160);
    LFS(6, R(30) + 164);
    LFS(5, R(5) + 52);
    LFS(4, R(5) + 56);
    LFS(2, R(5) + 84);
    LFS(1, R(5) + 88);
    STFS(R(29) + 800, 9);
    STFS(R(29) + 804, 8);
    STFS(R(29) + 792, 7);
    STFS(R(29) + 796, 6);
    gm_set_u8(R(29) + 1636, (uint8_t)R(31));
    STFS(R(29) + 1652, 5);
    STFS(R(29) + 1656, 4);
    gm_set_u32(R(29) + 1660, R(0));
    STFS(R(29) + 1664, 3);
    STFS(R(29) + 1668, 2);
    STFS(R(29) + 1672, 1);
    gm_set_u32(R(29) + 1676, R(0));
    STFS(R(29) + 1680, 0);
    gm_set_u32(R(29) + 1688, R(31));
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80883300u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 76));
    R(3) = 1;
}

/* 0x80883320: daObjMorton_c::execute (vtable 0x80974CE0 + 0x20) */
static void om_execute(GM_CTX) {
    I2_FN(0x80883320u);
    R(5) = OM_RO_A338;
    R(4) = R(5) + 0;
    LFS(0, R(5) + 168);
    NV_R(31, R(3));
    LFS(1, R(4) + 12);
    LFS(2, R(3) + 1648);
    LFS(3, R(3) + AC_POS_Y);
    FS(1, F(2) + F(1));
    FS(0, F(1) - F(0));
    cr_fcmp(ctx, 0, F(3), F(0));
    if (CR_BIT(ctx, 1)) {
        R(0) = 1;
        gm_set_u32(R(3) + 1688, R(0));
    } else {
        R(0) = 0;
        gm_set_u32(R(3) + 1688, R(0));
    }
    LFS(1, R(3) + 1684);
    LFS(0, R(5) + 136);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + 1360;
        BL(0x8088338Cu, hle_calc__9dBg_ctr_cFv);
        R(3) = 1;
        return;
    }
    R(4) = ld16(base, (R(3) + 1988));
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        st16(base, (R(3) + 1988), R(0));
    }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x808833B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1360;
    BL(0x808833C0u, hle_calc__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x808833E0: daObjMorton_c::postExecute (vtable 0x80974CE0 + 0x28) */
static void om_postExecute(GM_CTX) {
    I2_FN(0x808833E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        BL(0x80883408u, hle_fn_2_115C80);
    }
    R(3) = R(30);
    R(4) = R(31);
    BL(0x80883414u, hle_afterExecute__5dEn_cFi);
}

/* 0x80883430: probably the model's matrix (setDrawMatrix / calcWorld); calls PSMTXTrans_801C0BD0, PSMTXConcat_801C0540, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d; fields + 172, + 176, + 180 (by use) */
static void om_calcModel_3430(GM_CTX) {
    I2_FN(0x80883430u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    R(3) = R(3) + 124;
    BL(0x80883458u, PSMTXTrans_801C0BD0);
    R(3) = 0x80940000u;
    R(4) = 0x80940000u;
    LFS(1, F_0_A3C0);
    R(3) = sp + 8;
    LFS(2, F_M128);
    FU(3) = FU(1);
    BL(0x80883474u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 124;
    R(4) = sp + 8;
    R(5) = R(3);
    BL(0x80883484u, PSMTXConcat_801C0540);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80883490u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x8088349Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
}

/* 0x808834B0: daObjMorton_c::draw (vtable 0x80974CE0 + 0x2C) */
static void om_draw(GM_CTX) {
    I2_FN(0x808834B0u);
    gptr sp = gm_frame_sp;
    R(5) = 0;
    R(6) = 2;
    NV_R(31, R(3));
    R(3) = sp + 12;
    R(4) = R(31) + 1348;
    BL(0x808834D8u, hle_fn_8000D5B0);
    R(0) = gm_u8(R(31) + 1636);
    R(3) = R(31) + 1348;
    gm_set_u8(sp + 15, (uint8_t)R(0));
    R(6) = sp + 8;
    R(4) = 0;
    R(5) = 2;
    R(0) = gm_u32(sp + 12);
    R(7) = 0;
    gm_set_u32(sp + 8, R(0));
    BL(0x80883500u, hle_fn_80168880);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80883514u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80883530: daObjMorton_c::doDelete (vtable 0x80974CE0 + 0x14) */
static void om_doDelete(GM_CTX) {
    I2_FN(0x80883530u);
    R(3) = R(3) + 1360;
    BL(0x80883544u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x80883560: probably an effect created; calls createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c; fields + 172, + 176, + 180 (by use) */
static void om_effect_3560(GM_CTX) {
    I2_FN(0x80883560u);
    gptr sp = gm_frame_sp;
    R(8) = 0x80970000u;
    R(4) = 0;
    R(5) = sp + 8;
    R(6) = 0;
    R(7) = 0;
    LFS(0, R(3) + AC_POS_X);
    STFS(sp + 8, 0);
    LFS(0, R(3) + AC_POS_Y);
    STFS(sp + 12, 0);
    LFS(0, R(3) + AC_POS_Z);
    R(3) = R(8) + 19664;
    STFS(sp + 16, 0);
    BL(0x808835A0u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x808835B0: probably a sound at a position (startSound / holdSound); calls cvtSndObjctPos__6dAudioFRC7mVec3_c, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul, om_83740; fields + 96, + 916, + 1640, + 1648 (by use) */
static void om_playSound_35b0(GM_CTX) {
    I2_FN(0x808835B0u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80430000u;
    NV_R(31, OM_BSS_D9F8);
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(3) = sp + 8;
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(28) + 172;
    BL(0x808835F0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = sp + 8;
    R(4) = 1395;
    R(6) = 0;
    BL(0x80883604u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(12) = gm_u32(R(28) + 916);
    R(3) = R(28) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80883618u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = R(31) + 16;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8088362Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(28) + 916);
        R(3) = R(28) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80883650u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(31) + 912;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80883664u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            return;
        }
    }
    if (CMPS(R(29), 0) != 0) {
        R(0) = 3;
        R(3) = OM_RO_A338;
        LFS(1, R(28) + 1648);
        LFS(0, R(3) + 64);
        LFS(2, R(3) + 52);
        FS(0, F(1) + F(0));
        LFS(1, R(3) + 56);
        STFS(R(28) + 1652, 2);
        STFS(R(28) + 1656, 1);
        gm_set_u32(R(28) + 1660, R(0));
        STFS(R(28) + 1664, 0);
    } else {
        R(0) = 3;
        R(3) = OM_RO_A338;
        LFS(1, R(28) + 1648);
        LFS(0, R(3) + 48);
        LFS(2, R(3) + 36);
        FS(0, F(1) + F(0));
        LFS(1, R(3) + 40);
        STFS(R(28) + 1652, 2);
        STFS(R(28) + 1656, 1);
        gm_set_u32(R(28) + 1660, R(0));
        STFS(R(28) + 1664, 0);
    }
    R(12) = gm_u32(R(28) + 96);
    R(3) = R(28);
    R(4) = R(31) + 720;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x808836F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(30, 0);
    for (;;) {
        R(3) = gm_u32(R(28) + 1640);
        if (CMPS(R(3), 0) != 0) {
            R(4) = R(29);
            BL(0x80883710u, hle_fn_2_115F90);
        }
        NV_R(30, R(30) + 1);
        NV_R(28, R(28) + 4);
        if (CMPS(R(30), 2) >= 0) break;
        GM_LOOP();
    }
}

/* 0x80883740: not read further (by use): no calls; fields + 96, + 916, + 1648 */
static void om_83740(GM_CTX) {
    I2_FN(0x80883740u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80883770u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = OM_SID_WAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80883788u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(31), 0) != 0) {
            R(0) = 3;
            R(3) = OM_RO_A338;
            LFS(1, R(30) + 1648);
            LFS(0, R(3) + 96);
            LFS(2, R(3) + 84);
            FS(0, F(1) + F(0));
            LFS(1, R(3) + 88);
            STFS(R(30) + 1668, 2);
            STFS(R(30) + 1672, 1);
            gm_set_u32(R(30) + 1676, R(0));
            STFS(R(30) + 1680, 0);
        } else {
            R(0) = 3;
            R(3) = OM_RO_A338;
            LFS(1, R(30) + 1648);
            LFS(0, R(3) + 80);
            LFS(2, R(3) + 68);
            FS(0, F(1) + F(0));
            LFS(1, R(3) + 72);
            STFS(R(30) + 1668, 2);
            STFS(R(30) + 1672, 1);
            gm_set_u32(R(30) + 1676, R(0));
            STFS(R(30) + 1680, 0);
        }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = OM_SID_BULGE;
        ctx->ctr = R(12);
        { ctx->lr = 0x80883820u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80883840: daObjMorton_c::initializeState_Wait (its StateID's, sinit) */
static void om_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x80883850: daObjMorton_c::finalizeState_Wait (its StateID's, sinit) */
static void om_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x80883860: daObjMorton_c::executeState_Wait (its StateID's, sinit) */
static void om_executeState_Wait(GM_CTX) {
    return;
}

/* 0x80883870: daObjMorton_c::initializeState_MoveUp (its StateID's, sinit) */
static void om_initializeState_MoveUp(GM_CTX) {
    return;
}

/* 0x80883880: daObjMorton_c::finalizeState_MoveUp (its StateID's, sinit) */
static void om_finalizeState_MoveUp(GM_CTX) {
    return;
}

/* 0x80883890: daObjMorton_c::executeState_MoveUp (its StateID's, sinit) */
static void om_executeState_MoveUp(GM_CTX) {
    return;
}

/* 0x808838A0: daObjMorton_c::initializeState_MoveDown (its StateID's, sinit) */
static void om_initializeState_MoveDown(GM_CTX) {
    return;
}

/* 0x808838B0: daObjMorton_c::finalizeState_MoveDown (its StateID's, sinit) */
static void om_finalizeState_MoveDown(GM_CTX) {
    return;
}

/* 0x808838C0: daObjMorton_c::executeState_MoveDown (its StateID's, sinit) */
static void om_executeState_MoveDown(GM_CTX) {
    return;
}

/* 0x808838D0: daObjMorton_c::initializeState_DemoWait (its StateID's, sinit) */
static void om_initializeState_DemoWait(GM_CTX) {
    I2_FN(0x808838D0u);
    gptr sp = gm_frame_sp;
    R(6) = 0;
    R(4) = OM_RO_A338;
    LFS(0, R(4) + 100);
    R(4) = R(3) + 1348;
    NV_R(31, R(3));
    R(5) = sp + 8;
    R(7) = 0;
    LFS(1, R(3) + 1648);
    R(0) = gm_u32(R(3) + 1588);
    FS(0, F(1) + F(0));
    STFS(R(3) + AC_POS_Y, 0);
    R(3) = R(3) + 1592;
    gm_set_u32(sp + 8, R(0));
    BL(0x8088391Cu, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 1592;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80883934u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80940000u;
    R(3) = R(31) + 1592;
    LFS(1, F_1_A3C4);
    R(4) = 0;
    BL(0x80883948u, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
}

/* 0x80883960: daObjMorton_c::finalizeState_DemoWait (its StateID's, sinit) */
static void om_finalizeState_DemoWait(GM_CTX) {
    R(4) = 0;
    R(3) = R(3) + 1592;
    sub80167a80__Q23m3d11anmTexSrt_cFv_80167940(ctx, base); return;
}

/* 0x80883970: daObjMorton_c::executeState_DemoWait (its StateID's, sinit) */
static void om_executeState_DemoWait(GM_CTX) {
    I2_FN(0x80883970u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80883998u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1592);
    R(3) = R(31) + 1592;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x808839ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x808839C0: daObjMorton_c::initializeState_DemoSt (its StateID's, sinit) */
static void om_initializeState_DemoSt(GM_CTX) {
    LFS(1, R(3) + 1648);
    LFS(0, R(3) + AC_POS_Y);
    R(4) = OM_RO_A338;
    LFS(2, R(4) + 104);
    FS(0, F(1) - F(0));
    STFS(R(3) + AC_SPEED_Y, 2);
    STFS(R(3) + AC_ACCEL_Y, 0);
}

/* 0x808839F0: daObjMorton_c::finalizeState_DemoSt (its StateID's, sinit) */
static void om_finalizeState_DemoSt(GM_CTX) {
    return;
}

/* 0x80883A00: daObjMorton_c::executeState_DemoSt (its StateID's, sinit) */
static void om_executeState_DemoSt(GM_CTX) {
    LFS(1, R(3) + 1648);
    LFS(0, R(3) + AC_POS_Y);
    R(4) = OM_RO_A338;
    LFS(2, R(4) + 112);
    FS(5, F(1) - F(0));
    LFS(0, R(4) + 108);
    FU(1) = FU(2) ^ 0x8000000000000000ull;
    FS(4, F(5) * F(0));
    STFS(R(3) + AC_ACCEL_Y, 4);
    cr_fcmp(ctx, 0, F(4), F(1));
    if (CR_BIT(ctx, 0)) {
        FU(4) = FU(1);
    } else {
        cr_fcmp(ctx, 0, F(4), F(2));
        if (CR_BIT(ctx, 1)) {
            FU(4) = FU(2);
        }
    }
    F(0) = frsp(F(4));
    LFS(2, R(3) + 236);
    R(4) = 0x80940000u;
    R(5) = OM_RO_A338;
    LFS(1, R(3) + 176);
    FS(3, F(2) + F(0));
    LFS(2, R(5) + 116);
    LFS(0, F_0_A3C0);
    STFS(R(3) + 276, 4);
    FS(2, F(3) * F(2));
    STFS(R(3) + 236, 2);
    FS(1, F(1) + F(2));
    cr_fcmp(ctx, 0, F(2), F(0));
    STFS(R(3) + 176, 1);
    if (!CR_BIT(ctx, 1)) {
        FU(2) = FU(2) ^ 0x8000000000000000ull;
    }
    R(4) = OM_RO_A338;
    LFS(0, R(4) + 120);
    cr_fcmp(ctx, 0, F(2), F(0));
    if ((!CR_BIT(ctx, 0))) return;
    R(4) = 0x80940000u;
    LFS(0, F_0_A3C0);
    cr_fcmp(ctx, 0, F(5), F(0));
    if (!CR_BIT(ctx, 1)) {
        FU(5) = FU(5) ^ 0x8000000000000000ull;
    }
    R(4) = OM_RO_A338;
    LFS(0, R(4) + 124);
    cr_fcmp(ctx, 0, F(5), F(0));
    if ((!CR_BIT(ctx, 0))) return;
    LFS(0, R(3) + 1648);
    STFS(R(3) + 176, 0);
    R(4) = OM_SID_WAIT;
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80883AEC: (empty; no StateID or vtable here refers to it) (by use) */
static void om_noop_83aec(GM_CTX) {
    return;
}

/* 0x80883AF0: daObjMorton_c::initializeState_AttackSide (its StateID's, sinit) */
static void om_initializeState_AttackSide(GM_CTX) {
    GM_FRAME(16); GM_NV_KEEP;   /* (the PowerPC code makes its 16-byte frame after its first instructions: GM_FN made none - fix/stage6-regressions, tools/gm_check_frames.py) */
    gptr sp = gm_frame_sp;
    R(6) = 0x80940000u;
    R(5) = 0x80940000u;
    R(4) = R(6) - 23752;
    LFS(0, R(4) + 16);
    LFS(1, F_0_A3C0);
    FU(0) = fctiw_bits(F(0), 1);
    LFS(2, F_300);
    STFS(R(3) + AC_SPEED_X, 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 12);
    STFS(R(3) + 236, 2);
    STFS(R(3) + 240, 1);
    st16(base, (R(3) + 1988), R(0));
}

/* 0x80883B30: daObjMorton_c::finalizeState_AttackSide (its StateID's, sinit) */
static void om_finalizeState_AttackSide(GM_CTX) {
    return;
}

/* 0x80883B40: daObjMorton_c::executeState_AttackSide (its StateID's, sinit) */
static void om_executeState_AttackSide(GM_CTX) {
    I2_FN(0x80883B40u);
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    NV_R(31, OM_RO_A338);
    NV_R(30, R(3));
    { uint32_t ea_ = (R(31) + 176); FU(1) = ld64(base, ea_); }
    R(4) = ld16(base, (R(3) + 1988));
    gm_set_u32(sp + 12, R(4));
    R(4) = R(31) + 0;
    LFS(4, R(4) + 16);
    gm_set_u32(sp + 8, R(0));
    LFS(2, R(31) + 0);
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    FS(3, F(0) - F(1));
    LFS(0, R(31) + 172);
    FS(1, F(4) * F(4));
    FS(3, F(4) - F(3));
    FS(3, F(3) * F(3));
    FS(2, F(3) * F(2));
    FS(1, F(2) / F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        FU(1) = FU(0);
    }
    LFS(0, R(31) + 136);
    STFS(R(3) + 232, 0);
    STFS(R(3) + 236, 1);
    STFS(R(3) + 240, 0);
    R(3) = R(30);
    BL(0x80883BC4u, hle_doSpriteMovement);
    R(3) = R(31) + 0;
    LFS(1, R(30) + 1648);
    LFS(0, R(3) + 12);
    LFS(2, R(30) + AC_POS_Y);
    FS(0, F(1) + F(0));
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 1)) {
        STFS(R(30) + AC_POS_Y, 0);
        R(3) = R(30);
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = OM_SID_ATTACKSIDEWAIT;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80883C00u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80883C20: daObjMorton_c::initializeState_AttackSideWait (its StateID's, sinit) */
static void om_initializeState_AttackSideWait(GM_CTX) {
    I2_FN(0x80883C20u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80940000u;
    R(0) = 20;
    LFS(0, F_0_A3C0);
    NV_R(30, R(3));
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
    st16(base, (R(3) + 1988), R(0));
    BL(0x80883C58u, hle_fn_2_115DB0);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(4) = R(30) + AC_POS_X;
    BL(0x80883C6Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 1397;
    R(6) = 0;
    BL(0x80883C80u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    R(3) = 0x80430000u;
    R(4) = 0;
    R(3) = gm_u32(R(3) - 24568);
    R(5) = 1;
    R(6) = 0;
    R(7) = 0;
    BL(0x80883C9Cu, hle_startShockAll__8dQuake_cFQ28dQuake_c12TYPE_SHOCK_eiib);
}

/* 0x80883CC0: daObjMorton_c::finalizeState_AttackSideWait (its StateID's, sinit) */
static void om_finalizeState_AttackSideWait(GM_CTX) {
    return;
}

/* 0x80883CD0: daObjMorton_c::executeState_AttackSideWait (its StateID's, sinit) */
static void om_executeState_AttackSideWait(GM_CTX) {
    R(0) = ld16(base, (R(3) + 1988));
    if (CMPS(R(0), 0) != 0) return;
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = OM_SID_ATTACKSIDEEN;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80883CF4: (empty; no StateID or vtable here refers to it) (by use) */
static void om_noop_83cf4(GM_CTX) {
    return;
}

/* 0x80883D00: daObjMorton_c::initializeState_AttackSideEn (its StateID's, sinit) */
static void om_initializeState_AttackSideEn(GM_CTX) {
    R(4) = 0x80940000u;
    R(5) = OM_RO_A338;
    LFS(0, F_0_A3C0);
    LFS(1, R(5) + 4);
    STFS(R(3) + AC_SPEED_X, 0);
    FU(1) = FU(1) ^ 0x8000000000000000ull;
    STFS(R(3) + AC_SPEED_Z, 0);
    STFS(R(3) + AC_SPEED_Y, 1);
}

/* 0x80883D30: daObjMorton_c::finalizeState_AttackSideEn (its StateID's, sinit) */
static void om_finalizeState_AttackSideEn(GM_CTX) {
    return;
}

/* 0x80883D40: daObjMorton_c::executeState_AttackSideEn (its StateID's, sinit) */
static void om_executeState_AttackSideEn(GM_CTX) {
    I2_FN(0x80883D40u);
    NV_R(31, R(3));
    BL(0x80883D58u, hle_doSpriteMovement);
    LFS(1, R(31) + AC_POS_Y);
    LFS(0, R(31) + 1648);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(31) + AC_POS_Y, 0);
        R(3) = R(31);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = OM_SID_WAIT;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80883D88u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80883DA0: daObjMorton_c::initializeState_AttackCenter (its StateID's, sinit) */
static void om_initializeState_AttackCenter(GM_CTX) {
    R(4) = 0x80940000u;
    R(5) = OM_RO_A338;
    LFS(0, F_0_A3C0);
    LFS(1, R(5) + 20);
    STFS(R(3) + AC_SPEED_X, 0);
    FU(1) = FU(1) ^ 0x8000000000000000ull;
    STFS(R(3) + AC_SPEED_Z, 0);
    STFS(R(3) + AC_SPEED_Y, 1);
}

/* 0x80883DD0: daObjMorton_c::finalizeState_AttackCenter (its StateID's, sinit) */
static void om_finalizeState_AttackCenter(GM_CTX) {
    return;
}

/* 0x80883DE0: daObjMorton_c::executeState_AttackCenter (its StateID's, sinit) */
static void om_executeState_AttackCenter(GM_CTX) {
    I2_FN(0x80883DE0u);
    NV_R(31, R(3));
    BL(0x80883DF8u, hle_doSpriteMovement);
    LFS(1, R(31) + 1648);
    R(3) = OM_RO_A338;
    LFS(2, R(31) + AC_POS_Y);
    LFS(0, R(3) + 32);
    FS(0, F(1) + F(0));
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(31) + AC_POS_Y, 0);
        R(3) = R(31);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = OM_SID_ATTACKCENTERWAIT;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80883E38u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80883E50: daObjMorton_c::initializeState_AttackCenterWait (its StateID's, sinit) */
static void om_initializeState_AttackCenterWait(GM_CTX) {
    R(4) = 0x80940000u;
    R(0) = 30;
    LFS(0, F_0_A3C0);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
    st16(base, (R(3) + 1988), R(0));
}

/* 0x80883E70: daObjMorton_c::finalizeState_AttackCenterWait (its StateID's, sinit) */
static void om_finalizeState_AttackCenterWait(GM_CTX) {
    return;
}

/* 0x80883E80: daObjMorton_c::executeState_AttackCenterWait (its StateID's, sinit) */
static void om_executeState_AttackCenterWait(GM_CTX) {
    R(0) = ld16(base, (R(3) + 1988));
    if (CMPS(R(0), 0) != 0) return;
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = OM_SID_ATTACKCENTEREN;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80883EA4: (empty; no StateID or vtable here refers to it) (by use) */
static void om_noop_83ea4(GM_CTX) {
    return;
}

/* 0x80883EB0: daObjMorton_c::initializeState_AttackCenterEn (its StateID's, sinit) */
static void om_initializeState_AttackCenterEn(GM_CTX) {
    R(4) = 0x80940000u;
    R(5) = OM_RO_A338;
    LFS(0, F_0_A3C0);
    LFS(1, R(5) + 24);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 1);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x80883EE0: daObjMorton_c::finalizeState_AttackCenterEn (its StateID's, sinit) */
static void om_finalizeState_AttackCenterEn(GM_CTX) {
    return;
}

/* 0x80883EF0: daObjMorton_c::executeState_AttackCenterEn (its StateID's, sinit) */
static void om_executeState_AttackCenterEn(GM_CTX) {
    I2_FN(0x80883EF0u);
    NV_R(31, R(3));
    BL(0x80883F08u, hle_doSpriteMovement);
    LFS(1, R(31) + AC_POS_Y);
    LFS(0, R(31) + 1648);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        STFS(R(31) + AC_POS_Y, 0);
        R(3) = R(31);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = OM_SID_WAIT;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80883F38u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80883F50: daObjMorton_c::initializeState_Dent (its StateID's, sinit) */
static void om_initializeState_Dent(GM_CTX) {
    LFS(1, R(3) + 1652);
    R(4) = 0x80940000u;
    LFS(0, F_0_A3C0);
    FU(1) = FU(1) ^ 0x8000000000000000ull;
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 1);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x80883F70: daObjMorton_c::finalizeState_Dent (its StateID's, sinit) */
static void om_finalizeState_Dent(GM_CTX) {
    return;
}

/* 0x80883F80: daObjMorton_c::executeState_Dent (its StateID's, sinit) */
static void om_executeState_Dent(GM_CTX) {
    I2_FN(0x80883F80u);
    NV_R(31, R(3));
    BL(0x80883F98u, hle_doSpriteMovement);
    LFS(1, R(31) + AC_POS_Y);
    LFS(0, R(31) + 1664);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(31) + AC_POS_Y, 0);
        R(3) = R(31);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = OM_SID_DENTWAIT;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80883FC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80883FE0: daObjMorton_c::initializeState_DentWait (its StateID's, sinit) */
static void om_initializeState_DentWait(GM_CTX) {
    R(4) = 0x80940000u;
    R(0) = gm_u32(R(3) + 1660);
    LFS(0, F_0_A3C0);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
    st16(base, (R(3) + 1988), R(0));
}

/* 0x80884000: daObjMorton_c::finalizeState_DentWait (its StateID's, sinit) */
static void om_finalizeState_DentWait(GM_CTX) {
    return;
}

/* 0x80884010: daObjMorton_c::executeState_DentWait (its StateID's, sinit) */
static void om_executeState_DentWait(GM_CTX) {
    R(0) = ld16(base, (R(3) + 1988));
    if (CMPS(R(0), 0) != 0) return;
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = OM_SID_DENTEN;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80884034: (empty; no StateID or vtable here refers to it) (by use) */
static void om_noop_84034(GM_CTX) {
    return;
}

/* 0x80884040: daObjMorton_c::initializeState_DentEn (its StateID's, sinit) */
static void om_initializeState_DentEn(GM_CTX) {
    R(4) = 0x80940000u;
    LFS(1, R(3) + 1656);
    LFS(0, F_0_A3C0);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 1);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x80884060: daObjMorton_c::finalizeState_DentEn (its StateID's, sinit) */
static void om_finalizeState_DentEn(GM_CTX) {
    return;
}

/* 0x80884070: daObjMorton_c::executeState_DentEn (its StateID's, sinit) */
static void om_executeState_DentEn(GM_CTX) {
    I2_FN(0x80884070u);
    NV_R(31, R(3));
    BL(0x80884088u, hle_doSpriteMovement);
    LFS(1, R(31) + AC_POS_Y);
    LFS(0, R(31) + 1648);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        STFS(R(31) + AC_POS_Y, 0);
        R(3) = R(31);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = OM_SID_WAIT;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x808840B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x808840D0: daObjMorton_c::initializeState_Bulge (its StateID's, sinit) */
static void om_initializeState_Bulge(GM_CTX) {
    R(4) = 0x80940000u;
    LFS(1, R(3) + 1668);
    LFS(0, F_0_A3C0);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 1);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x808840F0: daObjMorton_c::finalizeState_Bulge (its StateID's, sinit) */
static void om_finalizeState_Bulge(GM_CTX) {
    return;
}

/* 0x80884100: daObjMorton_c::executeState_Bulge (its StateID's, sinit) */
static void om_executeState_Bulge(GM_CTX) {
    I2_FN(0x80884100u);
    NV_R(31, R(3));
    BL(0x80884118u, hle_doSpriteMovement);
    LFS(1, R(31) + AC_POS_Y);
    LFS(0, R(31) + 1680);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        STFS(R(31) + AC_POS_Y, 0);
        R(3) = R(31);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = OM_SID_BULGEWAIT;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80884148u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80884160: daObjMorton_c::initializeState_BulgeWait (its StateID's, sinit) */
static void om_initializeState_BulgeWait(GM_CTX) {
    R(4) = 0x80940000u;
    R(0) = gm_u32(R(3) + 1676);
    LFS(0, F_0_A3C0);
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 0);
    STFS(R(3) + AC_SPEED_Z, 0);
    st16(base, (R(3) + 1988), R(0));
}

/* 0x80884180: daObjMorton_c::finalizeState_BulgeWait (its StateID's, sinit) */
static void om_finalizeState_BulgeWait(GM_CTX) {
    return;
}

/* 0x80884190: daObjMorton_c::executeState_BulgeWait (its StateID's, sinit) */
static void om_executeState_BulgeWait(GM_CTX) {
    R(0) = ld16(base, (R(3) + 1988));
    if (CMPS(R(0), 0) != 0) return;
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = OM_SID_BULGEEN;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x808841B4: (empty; no StateID or vtable here refers to it) (by use) */
static void om_noop_841b4(GM_CTX) {
    return;
}

/* 0x808841C0: daObjMorton_c::initializeState_BulgeEn (its StateID's, sinit) */
static void om_initializeState_BulgeEn(GM_CTX) {
    LFS(1, R(3) + 1672);
    R(4) = 0x80940000u;
    LFS(0, F_0_A3C0);
    FU(1) = FU(1) ^ 0x8000000000000000ull;
    STFS(R(3) + AC_SPEED_X, 0);
    STFS(R(3) + AC_SPEED_Y, 1);
    STFS(R(3) + AC_SPEED_Z, 0);
}

/* 0x808841E0: daObjMorton_c::finalizeState_BulgeEn (its StateID's, sinit) */
static void om_finalizeState_BulgeEn(GM_CTX) {
    return;
}

/* 0x808841F0: daObjMorton_c::executeState_BulgeEn (its StateID's, sinit) */
static void om_executeState_BulgeEn(GM_CTX) {
    I2_FN(0x808841F0u);
    NV_R(31, R(3));
    BL(0x80884208u, hle_doSpriteMovement);
    LFS(1, R(31) + AC_POS_Y);
    LFS(0, R(31) + 1648);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        STFS(R(31) + AC_POS_Y, 0);
        R(3) = R(31);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = OM_SID_WAIT;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80884238u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80884250: daObjMorton_c::dtor (vtable 0x80974CE0 + 0x48) */
static void om_dtor(GM_CTX) {
    I2_FN(0x80884250u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x69Cu; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = LEVEL_EFFECT_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x80884298u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x808842ACu, hle___dt__Q23EGG6EffectFv);
            }
        }
    }
    R(3) = R(29) + 1592;
    R(4) = -1;
    BL(0x808842B8u, hle___dt__Q23m3d11anmTexSrt_cFv);
    R(3) = R(29) + 1360;
    R(4) = -1;
    BL(0x808842C4u, hle___dt__9dBg_ctr_cFv);
    R(3) = R(29) + 1348;
    R(4) = -1;
    BL(0x808842D0u, hle_fn_8016A340);
    R(3) = R(29) + 1316;
    R(4) = -1;
    BL(0x808842DCu, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29);
    R(4) = 0;
    BL(0x808842E8u, hle___dt__5dEn_cFv);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x808842F8u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80884320: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void om_sinit(GM_CTX) {
    I2_FN(0x80884320u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 656;
    NV_R(29, OM_PROFILE);
    R(3) = R(29) + 752;
    NV_R(27, gm_u32(R(29) + 752));
    R(6) = R(29) + 764;
    R(5) = R(29) + 776;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, OM_BSS_D9F8);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 1364;
    R(10) = gm_u32(R(29) + 764);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 776);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 584, R(27));
    gm_set_u32(sp + 588, R(12));
    gm_set_u32(sp + 592, R(11));
    gm_set_u32(sp + 596, R(10));
    gm_set_u32(sp + 600, R(9));
    gm_set_u32(sp + 604, R(8));
    gm_set_u32(sp + 608, R(7));
    gm_set_u32(sp + 612, R(6));
    gm_set_u32(sp + 616, R(0));
    BL(0x808843A4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(sp + 608));
    NV_R(30, OM_DATA_540C);
    R(12) = gm_u32(sp + 612);
    NV_R(31, 0x80880000u);
    R(11) = gm_u32(sp + 616);
    R(4) = R(31) + 20464;
    R(10) = gm_u32(sp + 596);
    R(5) = R(28) + 0;
    R(9) = gm_u32(sp + 600);
    R(8) = gm_u32(sp + 604);
    R(7) = gm_u32(sp + 584);
    R(6) = gm_u32(sp + 588);
    R(0) = gm_u32(sp + 592);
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
    BL(0x8088440Cu, __register_global_object_8076D820);
    R(3) = R(29) + 788;
    R(6) = R(29) + 800;
    R(5) = R(29) + 812;
    NV_R(27, gm_u32(R(29) + 788));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1392;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 800);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 812);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 548, R(27));
    gm_set_u32(sp + 552, R(12));
    gm_set_u32(sp + 556, R(11));
    gm_set_u32(sp + 560, R(10));
    gm_set_u32(sp + 564, R(9));
    gm_set_u32(sp + 568, R(8));
    gm_set_u32(sp + 572, R(7));
    gm_set_u32(sp + 576, R(6));
    gm_set_u32(sp + 580, R(0));
    BL(0x8088446Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(sp + 572));
    R(12) = gm_u32(sp + 576);
    R(4) = R(31) + 20464;
    R(11) = gm_u32(sp + 580);
    R(5) = R(28) + 64;
    R(10) = gm_u32(sp + 560);
    R(9) = gm_u32(sp + 564);
    R(8) = gm_u32(sp + 568);
    R(7) = gm_u32(sp + 548);
    R(6) = gm_u32(sp + 552);
    R(0) = gm_u32(sp + 556);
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
    BL(0x808844C8u, __register_global_object_8076D820);
    R(3) = R(29) + 824;
    R(6) = R(29) + 836;
    R(5) = R(29) + 848;
    NV_R(27, gm_u32(R(29) + 824));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1424;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 836);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 848);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 512, R(27));
    gm_set_u32(sp + 516, R(12));
    gm_set_u32(sp + 520, R(11));
    gm_set_u32(sp + 524, R(10));
    gm_set_u32(sp + 528, R(9));
    gm_set_u32(sp + 532, R(8));
    gm_set_u32(sp + 536, R(7));
    gm_set_u32(sp + 540, R(6));
    gm_set_u32(sp + 544, R(0));
    BL(0x80884528u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(sp + 536));
    R(12) = gm_u32(sp + 540);
    R(4) = R(31) + 20464;
    R(11) = gm_u32(sp + 544);
    R(5) = R(28) + 128;
    R(10) = gm_u32(sp + 524);
    R(9) = gm_u32(sp + 528);
    R(8) = gm_u32(sp + 532);
    R(7) = gm_u32(sp + 512);
    R(6) = gm_u32(sp + 516);
    R(0) = gm_u32(sp + 520);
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
    BL(0x80884584u, __register_global_object_8076D820);
    R(3) = R(29) + 860;
    R(6) = R(29) + 872;
    R(5) = R(29) + 884;
    NV_R(27, gm_u32(R(29) + 860));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1456;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 872);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 884);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 476, R(27));
    gm_set_u32(sp + 480, R(12));
    gm_set_u32(sp + 484, R(11));
    gm_set_u32(sp + 488, R(10));
    gm_set_u32(sp + 492, R(9));
    gm_set_u32(sp + 496, R(8));
    gm_set_u32(sp + 500, R(7));
    gm_set_u32(sp + 504, R(6));
    gm_set_u32(sp + 508, R(0));
    BL(0x808845E4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(sp + 500));
    R(12) = gm_u32(sp + 504);
    R(4) = R(31) + 20464;
    R(11) = gm_u32(sp + 508);
    R(5) = R(28) + 192;
    R(10) = gm_u32(sp + 488);
    R(9) = gm_u32(sp + 492);
    R(8) = gm_u32(sp + 496);
    R(7) = gm_u32(sp + 476);
    R(6) = gm_u32(sp + 480);
    R(0) = gm_u32(sp + 484);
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
    BL(0x80884640u, __register_global_object_8076D820);
    R(3) = R(29) + 896;
    R(6) = R(29) + 908;
    R(5) = R(29) + 920;
    NV_R(27, gm_u32(R(29) + 896));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1488;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 908);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 920);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 440, R(27));
    gm_set_u32(sp + 444, R(12));
    gm_set_u32(sp + 448, R(11));
    gm_set_u32(sp + 452, R(10));
    gm_set_u32(sp + 456, R(9));
    gm_set_u32(sp + 460, R(8));
    gm_set_u32(sp + 464, R(7));
    gm_set_u32(sp + 468, R(6));
    gm_set_u32(sp + 472, R(0));
    BL(0x808846A0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(27, gm_u32(sp + 464));
    R(12) = gm_u32(sp + 468);
    R(4) = R(31) + 20464;
    R(11) = gm_u32(sp + 472);
    R(5) = R(28) + 256;
    R(10) = gm_u32(sp + 452);
    R(9) = gm_u32(sp + 456);
    R(8) = gm_u32(sp + 460);
    R(7) = gm_u32(sp + 440);
    R(6) = gm_u32(sp + 444);
    R(0) = gm_u32(sp + 448);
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
    BL(0x808846FCu, __register_global_object_8076D820);
    R(3) = R(29) + 932;
    R(6) = R(29) + 944;
    R(5) = R(29) + 956;
    NV_R(27, gm_u32(R(29) + 932));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1520;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 336;
    R(10) = gm_u32(R(29) + 944);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 956);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 404, R(27));
    gm_set_u32(sp + 408, R(12));
    gm_set_u32(sp + 412, R(11));
    gm_set_u32(sp + 416, R(10));
    gm_set_u32(sp + 420, R(9));
    gm_set_u32(sp + 424, R(8));
    gm_set_u32(sp + 428, R(7));
    gm_set_u32(sp + 432, R(6));
    gm_set_u32(sp + 436, R(0));
    BL(0x8088475Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 336;
    NV_R(27, gm_u32(sp + 428));
    R(12) = gm_u32(sp + 432);
    R(4) = R(31) + 20464;
    R(11) = gm_u32(sp + 436);
    R(5) = R(28) + 320;
    R(10) = gm_u32(sp + 416);
    R(9) = gm_u32(sp + 420);
    R(8) = gm_u32(sp + 424);
    R(7) = gm_u32(sp + 404);
    R(6) = gm_u32(sp + 408);
    R(0) = gm_u32(sp + 412);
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
    BL(0x808847B8u, __register_global_object_8076D820);
    R(3) = R(29) + 968;
    R(6) = R(29) + 980;
    R(5) = R(29) + 992;
    NV_R(27, gm_u32(R(29) + 968));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1556;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 400;
    R(10) = gm_u32(R(29) + 980);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 992);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 368, R(27));
    gm_set_u32(sp + 372, R(12));
    gm_set_u32(sp + 376, R(11));
    gm_set_u32(sp + 380, R(10));
    gm_set_u32(sp + 384, R(9));
    gm_set_u32(sp + 388, R(8));
    gm_set_u32(sp + 392, R(7));
    gm_set_u32(sp + 396, R(6));
    gm_set_u32(sp + 400, R(0));
    BL(0x80884818u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 400;
    NV_R(27, gm_u32(sp + 392));
    R(12) = gm_u32(sp + 396);
    R(4) = R(31) + 20464;
    R(11) = gm_u32(sp + 400);
    R(5) = R(28) + 384;
    R(10) = gm_u32(sp + 380);
    R(9) = gm_u32(sp + 384);
    R(8) = gm_u32(sp + 388);
    R(7) = gm_u32(sp + 368);
    R(6) = gm_u32(sp + 372);
    R(0) = gm_u32(sp + 376);
    gm_set_u32(R(28) + 400, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80884874u, __register_global_object_8076D820);
    R(3) = R(29) + 1004;
    R(6) = R(29) + 1016;
    R(5) = R(29) + 1028;
    NV_R(27, gm_u32(R(29) + 1004));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1596;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 464;
    R(10) = gm_u32(R(29) + 1016);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1028);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 332, R(27));
    gm_set_u32(sp + 336, R(12));
    gm_set_u32(sp + 340, R(11));
    gm_set_u32(sp + 344, R(10));
    gm_set_u32(sp + 348, R(9));
    gm_set_u32(sp + 352, R(8));
    gm_set_u32(sp + 356, R(7));
    gm_set_u32(sp + 360, R(6));
    gm_set_u32(sp + 364, R(0));
    BL(0x808848D4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 464;
    NV_R(27, gm_u32(sp + 356));
    R(12) = gm_u32(sp + 360);
    R(4) = R(31) + 20464;
    R(11) = gm_u32(sp + 364);
    R(5) = R(28) + 448;
    R(10) = gm_u32(sp + 344);
    R(9) = gm_u32(sp + 348);
    R(8) = gm_u32(sp + 352);
    R(7) = gm_u32(sp + 332);
    R(6) = gm_u32(sp + 336);
    R(0) = gm_u32(sp + 340);
    gm_set_u32(R(28) + 464, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80884930u, __register_global_object_8076D820);
    R(3) = R(29) + 1040;
    R(6) = R(29) + 1052;
    R(5) = R(29) + 1064;
    NV_R(27, gm_u32(R(29) + 1040));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1632;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 528;
    R(10) = gm_u32(R(29) + 1052);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1064);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 296, R(27));
    gm_set_u32(sp + 300, R(12));
    gm_set_u32(sp + 304, R(11));
    gm_set_u32(sp + 308, R(10));
    gm_set_u32(sp + 312, R(9));
    gm_set_u32(sp + 316, R(8));
    gm_set_u32(sp + 320, R(7));
    gm_set_u32(sp + 324, R(6));
    gm_set_u32(sp + 328, R(0));
    BL(0x80884990u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 528;
    NV_R(27, gm_u32(sp + 320));
    R(12) = gm_u32(sp + 324);
    R(4) = R(31) + 20464;
    R(11) = gm_u32(sp + 328);
    R(5) = R(28) + 512;
    R(10) = gm_u32(sp + 308);
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
    gm_set_u32(R(28) + 528, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808849ECu, __register_global_object_8076D820);
    R(3) = R(29) + 1076;
    R(6) = R(29) + 1088;
    R(5) = R(29) + 1100;
    NV_R(27, gm_u32(R(29) + 1076));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1672;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 592;
    R(10) = gm_u32(R(29) + 1088);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1100);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 260, R(27));
    gm_set_u32(sp + 264, R(12));
    gm_set_u32(sp + 268, R(11));
    gm_set_u32(sp + 272, R(10));
    gm_set_u32(sp + 276, R(9));
    gm_set_u32(sp + 280, R(8));
    gm_set_u32(sp + 284, R(7));
    gm_set_u32(sp + 288, R(6));
    gm_set_u32(sp + 292, R(0));
    BL(0x80884A4Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 592;
    NV_R(27, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = R(31) + 20464;
    R(11) = gm_u32(sp + 292);
    R(5) = R(28) + 576;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
    gm_set_u32(R(28) + 592, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80884AA8u, __register_global_object_8076D820);
    R(3) = R(29) + 1112;
    R(6) = R(29) + 1124;
    R(5) = R(29) + 1136;
    NV_R(27, gm_u32(R(29) + 1112));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1712;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 656;
    R(10) = gm_u32(R(29) + 1124);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1136);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 224, R(27));
    gm_set_u32(sp + 228, R(12));
    gm_set_u32(sp + 232, R(11));
    gm_set_u32(sp + 236, R(10));
    gm_set_u32(sp + 240, R(9));
    gm_set_u32(sp + 244, R(8));
    gm_set_u32(sp + 248, R(7));
    gm_set_u32(sp + 252, R(6));
    gm_set_u32(sp + 256, R(0));
    BL(0x80884B08u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 656;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) + 20464;
    R(11) = gm_u32(sp + 256);
    R(5) = R(28) + 640;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(R(28) + 656, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80884B64u, __register_global_object_8076D820);
    R(3) = R(29) + 1148;
    R(6) = R(29) + 1160;
    R(5) = R(29) + 1172;
    NV_R(27, gm_u32(R(29) + 1148));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1752;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 720;
    R(10) = gm_u32(R(29) + 1160);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1172);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 188, R(27));
    gm_set_u32(sp + 192, R(12));
    gm_set_u32(sp + 196, R(11));
    gm_set_u32(sp + 200, R(10));
    gm_set_u32(sp + 204, R(9));
    gm_set_u32(sp + 208, R(8));
    gm_set_u32(sp + 212, R(7));
    gm_set_u32(sp + 216, R(6));
    gm_set_u32(sp + 220, R(0));
    BL(0x80884BC4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 720;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) + 20464;
    R(11) = gm_u32(sp + 220);
    R(5) = R(28) + 704;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(R(28) + 720, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80884C20u, __register_global_object_8076D820);
    R(3) = R(29) + 1184;
    R(6) = R(29) + 1196;
    R(5) = R(29) + 1208;
    NV_R(27, gm_u32(R(29) + 1184));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1784;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 784;
    R(10) = gm_u32(R(29) + 1196);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1208);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 152, R(27));
    gm_set_u32(sp + 156, R(12));
    gm_set_u32(sp + 160, R(11));
    gm_set_u32(sp + 164, R(10));
    gm_set_u32(sp + 168, R(9));
    gm_set_u32(sp + 172, R(8));
    gm_set_u32(sp + 176, R(7));
    gm_set_u32(sp + 180, R(6));
    gm_set_u32(sp + 184, R(0));
    BL(0x80884C80u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 784;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) + 20464;
    R(11) = gm_u32(sp + 184);
    R(5) = R(28) + 768;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(R(28) + 784, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80884CDCu, __register_global_object_8076D820);
    R(3) = R(29) + 1220;
    R(6) = R(29) + 1232;
    R(5) = R(29) + 1244;
    NV_R(27, gm_u32(R(29) + 1220));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1816;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 848;
    R(10) = gm_u32(R(29) + 1232);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1244);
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
    BL(0x80884D3Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 848;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 20464;
    R(11) = gm_u32(sp + 148);
    R(5) = R(28) + 832;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(28) + 848, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80884D98u, __register_global_object_8076D820);
    R(3) = R(29) + 1256;
    R(6) = R(29) + 1268;
    R(5) = R(29) + 1280;
    NV_R(27, gm_u32(R(29) + 1256));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1848;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 912;
    R(10) = gm_u32(R(29) + 1268);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1280);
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
    BL(0x80884DF8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 912;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 20464;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 896;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(28) + 912, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80884E54u, __register_global_object_8076D820);
    R(3) = R(29) + 1292;
    R(6) = R(29) + 1304;
    R(5) = R(29) + 1316;
    NV_R(27, gm_u32(R(29) + 1292));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1880;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 976;
    R(10) = gm_u32(R(29) + 1304);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1316);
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
    BL(0x80884EB4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 976;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 20464;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 960;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(28) + 976, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80884F10u, __register_global_object_8076D820);
    R(3) = R(29) + 1328;
    R(6) = R(29) + 1340;
    R(5) = R(29) + 1352;
    NV_R(27, gm_u32(R(29) + 1328));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1916;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 1040;
    R(10) = gm_u32(R(29) + 1340);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1352);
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
    BL(0x80884F70u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 1040;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 20464;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 1024;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 1040, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80884FCCu, __register_global_object_8076D820);
    R(11) = sp + 656;
}

/* 0x80885170: the profile's build (OBJ_MOVE_ON_GHOST): new daObjMoveOnGhost_c, its constructor inlined (the vtable 0x80975450) */
static void omog_build(GM_CTX) {
    I2_FN(0x80885170u);
    R(3) = 18960;
    BL(0x8088518Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8088519Cu, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 988;
        R(4) = D_80307910;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x808851B0u, hle___ct__9dBg_ctr_cFv);
        NV_R(30, R(31) + 1216);
        R(3) = OMOG_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
        R(3) = R(30);
        BL(0x808851C8u, __ct__16dHeapAllocator_cFv_80069020);
        R(3) = R(30) + 28;
        R(6) = 8848;
        R(4) = FN_OMOG_85210;
        R(5) = FN_OMOG_85380;
        R(7) = 2;
        BL(0x808851E8u, __construct_array_802DC9A0);
    }
    R(3) = R(31);
}

/* 0x80885210: not read further (by use): calls __construct_array */
static void omog_85210(GM_CTX) {
    I2_FN(0x80885210u);
    gptr sp = gm_frame_sp;
    R(6) = 132;
    R(7) = 9;
    NV_R(31, 0x80880000u);
    R(5) = R(31) + 21264;
    NV_R(30, 0x80880000u);
    R(4) = R(30) + 21152;
    NV_R(29, R(3));
    BL(0x80885248u, __construct_array_802DC9A0);
    R(3) = R(29) + 1188;
    R(4) = R(30) + 21152;
    R(5) = R(31) + 21264;
    R(6) = 132;
    R(7) = 54;
    BL(0x80885260u, __construct_array_802DC9A0);
    R(3) = R(29) + 8316;
    R(4) = R(30) + 21152;
    R(5) = R(31) + 21264;
    R(6) = 132;
    R(7) = 4;
    BL(0x80885278u, __construct_array_802DC9A0);
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x808852A0: not read further (by use): calls __ct__Q23m3d5mdl_cFv, __ct__12mAllocator_cFv */
static void omog_852a0(GM_CTX) {
    I2_FN(0x808852A0u);
    NV_R(30, R(3));
    BL(0x808852BCu, hle___ct__Q23m3d5mdl_cFv);
    NV_R(31, 0);
    R(3) = D_803295D8;
    gm_set_u32(R(30) + 64, R(3));
    R(3) = R(30) + 76;
    gm_set_u32(R(30) + 68, R(31));
    gm_set_u32(R(30) + 72, R(31));
    BL(0x808852DCu, hle___ct__12mAllocator_cFv);
    gm_set_u32(R(30) + 104, R(31));
    R(3) = D_80329548;
    gm_set_u32(R(30) + 64, R(3));
    R(3) = R(30);
}

/* 0x80885310: not read further (by use): calls __dt__Q23m3d11anmTexPat_cFv, __dt__Q23m3d5mdl_cFv, __dl__FPv */
static void omog_85310(GM_CTX) {
    I2_FN(0x80885310u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 64;
        BL(0x80885340u, hle___dt__Q23m3d11anmTexPat_cFv);
        R(3) = R(30);
        R(4) = -1;
        BL(0x8088534Cu, hle___dt__Q23m3d5mdl_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8088535Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80885380: not read further (by use): calls __destroy_arr, __dl__FPv */
static void omog_85380(GM_CTX) {
    I2_FN(0x80885380u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, 0x80880000u);
        R(5) = 132;
        R(4) = R(31) + 21264;
        R(6) = 4;
        R(3) = R(3) + 8316;
        BL(0x808853C0u, __destroy_arr_802DCA98);
        R(3) = R(29) + 1188;
        R(4) = R(31) + 21264;
        R(5) = 132;
        R(6) = 54;
        BL(0x808853D4u, __destroy_arr_802DCA98);
        R(3) = R(29);
        R(4) = R(31) + 21264;
        R(5) = 132;
        R(6) = 9;
        BL(0x808853E8u, __destroy_arr_802DCA98);
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x808853F8u, __dl__FPv_802B9280);
        }
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80885420: daObjMoveOnGhost_c::create (vtable 0x80975450 + 0x8) */
static void omog_create(GM_CTX) {
    I2_FN(0x80885420u);
    gptr sp = gm_frame_sp;
    R(4) = 0x43300000u;
    NV_R(31, OMOG_RO_A408);
    { uint32_t ea_ = (R(31) + 32); FU(3) = ld64(base, ea_); }
    LFS(1, R(31) + 4);
    NV_R(28, R(3));
    LFS(7, R(31) + 0);
    R(0) = gm_u32(R(3) + 4);
    LFS(5, R(31) + 8);
    NV_R(29, rotl32(R(0), 20) & 0xFu);
    NV_R(30, R(0) & 0xFu);
    R(0) = R(29) + 2;
    gm_set_u32(sp + 60, R(0));
    R(0) = R(30) + 2;
    LFS(4, R(31) + 12);
    gm_set_u32(sp + 56, R(4));
    { uint32_t ea_ = sp + 56; FU(0) = ld64(base, ea_); }
    gm_set_u32(sp + 52, R(0));
    FS(0, F(0) - F(3));
    gm_set_u32(sp + 48, R(4));
    { uint32_t ea_ = sp + 48; FU(2) = ld64(base, ea_); }
    FS(0, F(1) * F(0));
    STFS(R(3) + 220, 7);
    FS(6, F(2) - F(3));
    LFS(3, R(31) + 16);
    LFS(2, R(31) + 20);
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    STFS(R(3) + 224, 7);
    FS(6, F(1) * F(6));
    STFS(R(3) + 228, 7);
    LFS(1, R(31) + 24);
    STFS(R(3) + 800, 5);
    STFS(R(3) + 804, 4);
    STFS(R(3) + 792, 3);
    STFS(R(3) + 796, 2);
    R(3) = sp + 20;
    STFS(sp + 20, 1);
    STFS(sp + 24, 1);
    STFS(sp + 28, 6);
    STFS(sp + 32, 0);
    BL(0x808854E0u, fn_800454C0);
    LFS(0, R(28) + 220);
    R(4) = R(28);
    STFS(sp + 8, 0);
    R(3) = R(28) + 988;
    R(5) = sp + 20;
    R(8) = sp + 8;
    LFS(0, R(28) + 224);
    R(6) = 3;
    STFS(sp + 12, 0);
    LFS(0, R(28) + 228);
    STFS(sp + 16, 0);
    R(7) = gm_u8(R(28) + 911);
    BL(0x80885514u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(3) = R(28);
    BL(0x8088551Cu, fn_800454F0);
    R(3) = R(28) + 988;
    BL(0x80885524u, hle_entry__9dBg_ctr_cFv);
    LFS(1, R(31) + 24);
    R(3) = R(28) + 1216;
    R(4) = R(30) + 2;
    R(5) = R(29) + 2;
    R(6) = 0;
    R(7) = 3;
    BL(0x80885540u, fn_800BFC60);
    LFS(2, R(28) + 172);
    R(3) = R(28);
    LFS(1, R(28) + 176);
    LFS(0, R(28) + 180);
    STFS(R(28) + 18940, 2);
    STFS(R(28) + 18944, 1);
    STFS(R(28) + 18948, 0);
    BL(0x80885560u, fn_80042B40);
}

/* 0x80885580: daObjMoveOnGhost_c::execute (vtable 0x80975450 + 0x20) */
static void omog_execute(GM_CTX) {
    I2_FN(0x80885580u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x8088559Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
    } else {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x808855C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(2, R(31) + AC_POS_X);
        R(3) = R(31);
        LFS(1, R(31) + AC_POS_Y);
        LFS(0, R(31) + AC_POS_Z);
        STFS(R(31) + 18940, 2);
        STFS(R(31) + 18944, 1);
        STFS(R(31) + 18948, 0);
        BL(0x808855E0u, fn_80045450);
    }
}

/* 0x80885600: daObjMoveOnGhost_c::draw (vtable 0x80975450 + 0x2C) */
static void omog_draw(GM_CTX) {
    I2_FN(0x80885600u);
    R(3) = R(3) + 1216;
    BL(0x80885614u, fn_800BFD80);
    R(3) = 1;
}

/* 0x80885630: daObjMoveOnGhost_c::dtor (vtable 0x80975450 + 0x48) */
static void omog_dtor(GM_CTX) {
    I2_FN(0x80885630u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x4C0u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31) + 28;
        R(4) = FN_OMOG_85380;
        R(5) = 8848;
        R(6) = 2;
        BL(0x80885678u, __destroy_arr_802DCA98);
        R(3) = R(31);
        R(4) = -1;
        BL(0x80885684u, __dt__16dHeapAllocator_cFv_80069060);
    }
    if (CMPS(R(29), 0) != 0) {
        R(3) = R(29) + 988;
        R(4) = -1;
        BL(0x80885698u, hle___dt__9dBg_ctr_cFv);
        if (CMPS(R(29), 0) != 0) {
            R(3) = R(29);
            R(4) = 0;
            BL(0x808856ACu, __dt__13dActorState_cFv_800671B0);
        }
    }
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x808856BCu, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x808856E0: the profile's build (OBJ_PIPE_DOWN): new daObjPipeDown_c, its constructor inlined (the vtable 0x80975584) */
static void opd_build(GM_CTX) {
    I2_FN(0x808856E0u);
    R(3) = 1488;
    BL(0x808856F8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80885708u, hle___ct__13dStageActor_cFv);
        R(3) = R(31) + 916;
        R(4) = D_80307A70;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x8088571Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 944, R(0));
        R(3) = R(31) + 948;
        R(4) = D_80169CD0;
        R(5) = D_80169D20;
        R(6) = 64;
        R(7) = 2;
        BL(0x80885744u, __construct_array_802DC9A0);
        R(3) = R(31) + 1076;
        R(6) = 44;
        R(4) = D_80836C20;
        R(5) = D_80166A70;
        R(7) = 2;
        BL(0x80885764u, __construct_array_802DC9A0);
        R(3) = R(31) + 1164;
        R(6) = 44;
        R(4) = D_808606A0;
        R(5) = D_801676A0;
        R(7) = 2;
        BL(0x80885784u, __construct_array_802DC9A0);
        R(3) = R(31) + 1252;
        BL(0x8088578Cu, hle___ct__9dBg_ctr_cFv);
        R(3) = OPD_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x808857B0: daObjPipeDown_c::create (vtable 0x80975584 + 0x8) */
static void opd_create(GM_CTX) {
    I2_FN(0x808857B0u);
    R(4) = 3;
    R(5) = 0;
    R(6) = 0;
    NV_R(31, OPD_RO_A430);
    NV_R(30, R(3));
    BL(0x808857E0u, fn_80045590);
    LFS(3, R(31) + 0);
    R(3) = 1;
    LFS(2, R(31) + 4);
    LFS(1, R(31) + 8);
    LFS(0, R(31) + 12);
    STFS(R(30) + 800, 3);
    STFS(R(30) + 804, 2);
    STFS(R(30) + 792, 1);
    STFS(R(30) + 796, 0);
}

/* 0x80885820: daObjPipeDown_c::dtor (vtable 0x80975584 + 0x48) */
static void opd_dtor(GM_CTX) {
    I2_FN(0x80885820u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 1252;
            BL(0x80885858u, hle___dt__9dBg_ctr_cFv);
            R(3) = R(30) + 1164;
            R(4) = D_801676A0;
            R(5) = 44;
            R(6) = 2;
            BL(0x80885870u, __destroy_arr_802DCA98);
            R(3) = R(30) + 1076;
            R(4) = D_80166A70;
            R(5) = 44;
            R(6) = 2;
            BL(0x80885888u, __destroy_arr_802DCA98);
            R(3) = R(30) + 948;
            R(4) = D_80169D20;
            R(5) = 64;
            R(6) = 2;
            BL(0x808858A0u, __destroy_arr_802DCA98);
            R(3) = R(30) + 916;
            R(4) = -1;
            BL(0x808858ACu, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x808858B8u, hle___dt__13dStageActor_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x808858C8u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x808858F0: the profile's build (OBJ_PIPE_LEFT): new daObjPipeLeft_c, its constructor inlined (the vtable 0x80975664) */
static void opl_build(GM_CTX) {
    I2_FN(0x808858F0u);
    R(3) = 1488;
    BL(0x80885908u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80885918u, hle___ct__13dStageActor_cFv);
        R(3) = R(31) + 916;
        R(4) = D_80307A70;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x8088592Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 944, R(0));
        R(3) = R(31) + 948;
        R(4) = D_80169CD0;
        R(5) = D_80169D20;
        R(6) = 64;
        R(7) = 2;
        BL(0x80885954u, __construct_array_802DC9A0);
        R(3) = R(31) + 1076;
        R(6) = 44;
        R(4) = D_80836C20;
        R(5) = D_80166A70;
        R(7) = 2;
        BL(0x80885974u, __construct_array_802DC9A0);
        R(3) = R(31) + 1164;
        R(6) = 44;
        R(4) = D_808606A0;
        R(5) = D_801676A0;
        R(7) = 2;
        BL(0x80885994u, __construct_array_802DC9A0);
        R(3) = R(31) + 1252;
        BL(0x8088599Cu, hle___ct__9dBg_ctr_cFv);
        R(3) = OPL_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x808859C0: daObjPipeLeft_c::create (vtable 0x80975664 + 0x8) */
static void opl_create(GM_CTX) {
    I2_FN(0x808859C0u);
    R(4) = 1;
    R(5) = 0;
    R(6) = 0;
    NV_R(31, OPL_RO_A440);
    NV_R(30, R(3));
    BL(0x808859F0u, fn_80045590);
    LFS(3, R(31) + 0);
    R(3) = 1;
    LFS(2, R(31) + 4);
    LFS(1, R(31) + 8);
    LFS(0, R(31) + 12);
    STFS(R(30) + 800, 3);
    STFS(R(30) + 804, 2);
    STFS(R(30) + 792, 1);
    STFS(R(30) + 796, 0);
}

/* 0x80885A30: daObjPipeLeft_c::dtor (vtable 0x80975664 + 0x48) */
static void opl_dtor(GM_CTX) {
    I2_FN(0x80885A30u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 1252;
            BL(0x80885A68u, hle___dt__9dBg_ctr_cFv);
            R(3) = R(30) + 1164;
            R(4) = D_801676A0;
            R(5) = 44;
            R(6) = 2;
            BL(0x80885A80u, __destroy_arr_802DCA98);
            R(3) = R(30) + 1076;
            R(4) = D_80166A70;
            R(5) = 44;
            R(6) = 2;
            BL(0x80885A98u, __destroy_arr_802DCA98);
            R(3) = R(30) + 948;
            R(4) = D_80169D20;
            R(5) = 64;
            R(6) = 2;
            BL(0x80885AB0u, __destroy_arr_802DCA98);
            R(3) = R(30) + 916;
            R(4) = -1;
            BL(0x80885ABCu, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x80885AC8u, hle___dt__13dStageActor_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80885AD8u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x80885B00: the profile's build (OBJ_PIPE_RIGHT): new daObjPipeRight_c, its constructor inlined (the vtable 0x80975744) */
static void opr_build(GM_CTX) {
    I2_FN(0x80885B00u);
    R(3) = 1488;
    BL(0x80885B18u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80885B28u, hle___ct__13dStageActor_cFv);
        R(3) = R(31) + 916;
        R(4) = D_80307A70;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x80885B3Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 944, R(0));
        R(3) = R(31) + 948;
        R(4) = D_80169CD0;
        R(5) = D_80169D20;
        R(6) = 64;
        R(7) = 2;
        BL(0x80885B64u, __construct_array_802DC9A0);
        R(3) = R(31) + 1076;
        R(6) = 44;
        R(4) = D_80836C20;
        R(5) = D_80166A70;
        R(7) = 2;
        BL(0x80885B84u, __construct_array_802DC9A0);
        R(3) = R(31) + 1164;
        R(6) = 44;
        R(4) = D_808606A0;
        R(5) = D_801676A0;
        R(7) = 2;
        BL(0x80885BA4u, __construct_array_802DC9A0);
        R(3) = R(31) + 1252;
        BL(0x80885BACu, hle___ct__9dBg_ctr_cFv);
        R(3) = OPR_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x80885BD0: daObjPipeRight_c::create (vtable 0x80975744 + 0x8) */
static void opr_create(GM_CTX) {
    I2_FN(0x80885BD0u);
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    NV_R(31, OPR_RO_A450);
    NV_R(30, R(3));
    BL(0x80885C00u, fn_80045590);
    LFS(3, R(31) + 0);
    R(3) = 1;
    LFS(2, R(31) + 4);
    LFS(1, R(31) + 8);
    LFS(0, R(31) + 12);
    STFS(R(30) + 800, 3);
    STFS(R(30) + 804, 2);
    STFS(R(30) + 792, 1);
    STFS(R(30) + 796, 0);
}

/* 0x80885C40: daObjPipeRight_c::dtor (vtable 0x80975744 + 0x48) */
static void opr_dtor(GM_CTX) {
    I2_FN(0x80885C40u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 1252;
            BL(0x80885C78u, hle___dt__9dBg_ctr_cFv);
            R(3) = R(30) + 1164;
            R(4) = D_801676A0;
            R(5) = 44;
            R(6) = 2;
            BL(0x80885C90u, __destroy_arr_802DCA98);
            R(3) = R(30) + 1076;
            R(4) = D_80166A70;
            R(5) = 44;
            R(6) = 2;
            BL(0x80885CA8u, __destroy_arr_802DCA98);
            R(3) = R(30) + 948;
            R(4) = D_80169D20;
            R(5) = 64;
            R(6) = 2;
            BL(0x80885CC0u, __destroy_arr_802DCA98);
            R(3) = R(30) + 916;
            R(4) = -1;
            BL(0x80885CCCu, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x80885CD8u, hle___dt__13dStageActor_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80885CE8u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x80885D10: the profile's build (OBJ_PIPE_UP): new daObjPipeUp_c, its constructor inlined (the vtable 0x80975824) */
static void opu_build(GM_CTX) {
    I2_FN(0x80885D10u);
    R(3) = 1488;
    BL(0x80885D28u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80885D38u, hle___ct__13dStageActor_cFv);
        R(3) = R(31) + 916;
        R(4) = D_80307A70;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x80885D4Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 944, R(0));
        R(3) = R(31) + 948;
        R(4) = D_80169CD0;
        R(5) = D_80169D20;
        R(6) = 64;
        R(7) = 2;
        BL(0x80885D74u, __construct_array_802DC9A0);
        R(3) = R(31) + 1076;
        R(6) = 44;
        R(4) = D_80836C20;
        R(5) = D_80166A70;
        R(7) = 2;
        BL(0x80885D94u, __construct_array_802DC9A0);
        R(3) = R(31) + 1164;
        R(6) = 44;
        R(4) = D_808606A0;
        R(5) = D_801676A0;
        R(7) = 2;
        BL(0x80885DB4u, __construct_array_802DC9A0);
        R(3) = R(31) + 1252;
        BL(0x80885DBCu, hle___ct__9dBg_ctr_cFv);
        R(3) = OPU_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x80885DE0: daObjPipeUp_c::create (vtable 0x80975824 + 0x8) */
static void opu_create(GM_CTX) {
    I2_FN(0x80885DE0u);
    R(4) = 2;
    R(5) = 0;
    R(6) = 0;
    NV_R(31, OPU_RO_A460);
    NV_R(30, R(3));
    BL(0x80885E10u, fn_80045590);
    LFS(3, R(31) + 0);
    R(3) = 1;
    LFS(2, R(31) + 4);
    LFS(1, R(31) + 8);
    LFS(0, R(31) + 12);
    STFS(R(30) + 800, 3);
    STFS(R(30) + 804, 2);
    STFS(R(30) + 792, 1);
    STFS(R(30) + 796, 0);
}

/* 0x80885E50: daObjPipeUp_c::dtor (vtable 0x80975824 + 0x48) */
static void opu_dtor(GM_CTX) {
    I2_FN(0x80885E50u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 1252;
            BL(0x80885E88u, hle___dt__9dBg_ctr_cFv);
            R(3) = R(30) + 1164;
            R(4) = D_801676A0;
            R(5) = 44;
            R(6) = 2;
            BL(0x80885EA0u, __destroy_arr_802DCA98);
            R(3) = R(30) + 1076;
            R(4) = D_80166A70;
            R(5) = 44;
            R(6) = 2;
            BL(0x80885EB8u, __destroy_arr_802DCA98);
            R(3) = R(30) + 948;
            R(4) = D_80169D20;
            R(5) = 64;
            R(6) = 2;
            BL(0x80885ED0u, __destroy_arr_802DCA98);
            R(3) = R(30) + 916;
            R(4) = -1;
            BL(0x80885EDCu, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x80885EE8u, hle___dt__13dStageActor_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80885EF8u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x80885F20: the profile's build (OBJ_PIPE_UP_NG): new daObjPipeUpNg_c, its constructor inlined (the vtable 0x80975904) */
static void opun_build(GM_CTX) {
    I2_FN(0x80885F20u);
    R(3) = 1488;
    BL(0x80885F38u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80885F48u, hle___ct__13dStageActor_cFv);
        R(3) = R(31) + 916;
        R(4) = D_80307A70;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x80885F5Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 944, R(0));
        R(3) = R(31) + 948;
        R(4) = D_80169CD0;
        R(5) = D_80169D20;
        R(6) = 64;
        R(7) = 2;
        BL(0x80885F84u, __construct_array_802DC9A0);
        R(3) = R(31) + 1076;
        R(6) = 44;
        R(4) = D_80836C20;
        R(5) = D_80166A70;
        R(7) = 2;
        BL(0x80885FA4u, __construct_array_802DC9A0);
        R(3) = R(31) + 1164;
        R(6) = 44;
        R(4) = D_808606A0;
        R(5) = D_801676A0;
        R(7) = 2;
        BL(0x80885FC4u, __construct_array_802DC9A0);
        R(3) = R(31) + 1252;
        BL(0x80885FCCu, hle___ct__9dBg_ctr_cFv);
        R(3) = OPUN_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x80885FF0: not read further (by use): no calls; fields + 1468 */
static void opun_85ff0(GM_CTX) {
    I2_FN(0x80885FF0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(4) + 908);
    if (CMPU(R(0), 0x1u) != 0) {
        if (CMPU(R(0), 0x2u) != 0) {
            return;
        }
    }
    R(0) = gm_u32(R(3) + 1468);
    R(0) = R(0) & 0x10u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(4) + 96);
        R(3) = R(4);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80886038u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        gm_set_u8(R(31) + 1485, (uint8_t)R(0));
    }
}

/* 0x80886060: not read further (by use): calls getPlayer__9daPyMng_cFi, fn_80050D40; fields + 172, + 176, + 180, + 1480, + 1484, + 1485 */
static void opun_86060(GM_CTX) {
    I2_FN(0x80886060u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1485);
    R(0) = (int8_t)R(0);
    if (CMPU(R(0), 0x4u) < 0) {
        LFS(1, R(3) + 180);
        R(4) = 0x80940000u;
        LFS(2, R(3) + 176);
        LFS(0, R(3) + 172);
        STFS(sp + 8, 0);
        LFS(0, F_16);
        STFS(sp + 12, 2);
        STFS(sp + 16, 1);
        LFS(1, R(3) + 1480);
        R(3) = R(0);
        FS(0, F(0) + F(1));
        FS(0, F(2) + F(0));
        STFS(sp + 12, 0);
        BL(0x808860BCu, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(6) = gm_u8(R(31) + 1484);
            R(4) = R(31) + 1252;
            R(5) = sp + 8;
            BL(0x808860D4u, hle_fn_80050D40);
        }
    }
}

/* 0x808860F0: daObjPipeUpNg_c::create (vtable 0x80975904 + 0x8) */
static void opun_create(GM_CTX) {
    I2_FN(0x808860F0u);
    R(7) = OPUN_RO_A470;
    LFS(3, R(7) + 4);
    R(6) = FN_OPUN_85FF0;
    NV_R(31, R(3));
    LFS(2, R(7) + 8);
    R(4) = 2;
    LFS(1, R(7) + 12);
    R(5) = 10;
    LFS(0, R(7) + 16);
    STFS(R(3) + 800, 3);
    STFS(R(3) + 804, 2);
    STFS(R(3) + 792, 1);
    STFS(R(3) + 796, 0);
    BL(0x80886140u, fn_80045590);
    R(4) = gm_u32(R(31) + FB_PARAM);
    R(0) = -1;
    gm_set_u8(R(31) + 1485, (uint8_t)R(0));
    R(3) = 1;
    R(0) = rotl32(R(4), 24) & 0xFFu;
    gm_set_u8(R(31) + 1484, (uint8_t)R(0));
}

/* 0x80886170: daObjPipeUpNg_c::execute (vtable 0x80975904 + 0x20) */
static void opun_execute(GM_CTX) {
    I2_FN(0x80886170u);
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x8088618Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
    } else {
        R(3) = R(31);
        BL(0x808861A4u, hle_fn_2_1188B0);
        R(0) = -1;
        gm_set_u8(R(31) + 1485, (uint8_t)R(0));
        R(3) = R(31);
        BL(0x808861B4u, fn_80045B10);
    }
}

/* 0x808861D0: daObjPipeUpNg_c::dtor (vtable 0x80975904 + 0x48) */
static void opun_dtor(GM_CTX) {
    I2_FN(0x808861D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 1252;
            BL(0x80886208u, hle___dt__9dBg_ctr_cFv);
            R(3) = R(30) + 1164;
            R(4) = D_801676A0;
            R(5) = 44;
            R(6) = 2;
            BL(0x80886220u, __destroy_arr_802DCA98);
            R(3) = R(30) + 1076;
            R(4) = D_80166A70;
            R(5) = 44;
            R(6) = 2;
            BL(0x80886238u, __destroy_arr_802DCA98);
            R(3) = R(30) + 948;
            R(4) = D_80169D20;
            R(5) = 64;
            R(6) = 2;
            BL(0x80886250u, __destroy_arr_802DCA98);
            R(3) = R(30) + 916;
            R(4) = -1;
            BL(0x8088625Cu, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x80886268u, hle___dt__13dStageActor_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80886278u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x808862A0: the profile's build (OBJ_ROY): new daObjRoy_c, its constructor inlined (the vtable 0x80975AD0) */
static void or_build(GM_CTX) {
    I2_FN(0x808862A0u);
    R(3) = 2576;
    BL(0x808862BCu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808862CCu, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1316;
        R(4) = OR_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x808862E0u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x808862F0u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 1412, R(3));
        R(3) = R(30) + 1424;
        gm_set_u32(R(30) + 1416, R(31));
        gm_set_u32(R(30) + 1420, R(31));
        BL(0x8088630Cu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(30) + 1412, R(3));
        R(3) = R(30) + 1456;
        gm_set_u32(R(30) + 1452, R(31));
        BL(0x80886324u, hle___ct__9dBg_ctr_cFv);
        R(3) = R(30) + 1696;
        R(6) = 276;
        R(4) = D_807AF4A0;
        R(5) = D_807AF4E0;
        R(7) = 1;
        BL(0x80886344u, __construct_array_802DC9A0);
        R(3) = R(30) + 1972;
        R(6) = 296;
        R(4) = D_8077CC50;
        R(5) = D_807797B0;
        R(7) = 2;
        BL(0x80886364u, __construct_array_802DC9A0);
    }
    R(3) = R(30);
}

/* 0x80886380: daObjRoy_c::create (vtable 0x80975AD0 + 0x8) */
static void or_create(GM_CTX) {
    I2_FN(0x80886380u);
    gptr sp = gm_frame_sp;
    NV_R(31, OR_RO_A488);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = R(0) & 0xFu;
    gm_set_u32(R(3) + 1684, R(0));
    BL(0x808863B8u, hle_fn_2_118D60);
    R(0) = gm_u32(R(30) + 1684);
    R(11) = OR_DATA_5A64;
    R(5) = 0x809A0000u;
    R(3) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(31, R(11) + 44);
    LFS(8, R(31) + 4);
    R(4) = R(5) - 8648;
    LFS(1, R(11) + R(3));
    R(0) = 0;
    LFS(3, R(11) + 20);
    FS(2, F(8) * F(31));
    LFS(0, R(31) + 12);
    FS(5, F(8) * F(1));
    FS(7, F(8) * F(3));
    LFS(3, OR_BSS_DE38);
    FS(0, F(0) * F(31));
    LFS(6, R(4) + 4);
    FS(3, F(3) + F(5));
    LFS(9, R(4) + 8);
    LFS(4, R(31) + 8);
    FS(6, F(6) + F(7));
    LFS(10, R(31) + 0);
    FS(0, F(8) * F(0));
    STFS(R(30) + AC_POS_X, 3);
    R(4) = R(30);
    FS(9, F(10) + F(9));
    STFS(R(30) + AC_POS_Y, 6);
    R(3) = R(30) + 1456;
    LFS(1, R(31) + 16);
    R(5) = 0;
    STFS(R(30) + AC_POS_Z, 9);
    LFS(3, R(31) + 20);
    R(6) = 0;
    STFS(R(30) + 208, 4);
    R(7) = 0;
    R(9) = gm_u8(R(30) + 911);
    R(8) = 3;
    STFS(R(30) + 212, 0);
    R(10) = 0;
    STFS(R(30) + 216, 4);
    LFS(0, R(11) + 72);
    STFS(R(30) + AC_SCALE_X, 0);
    LFS(0, R(11) + 76);
    STFS(R(30) + AC_SCALE_Y, 0);
    LFS(0, R(11) + 80);
    STFS(R(30) + AC_SCALE_Z, 0);
    st16(base, (R(30) + AC_ANGLE_X), R(0));
    st16(base, (R(30) + AC_ANGLE_Y), R(0));
    st16(base, (R(30) + AC_ANGLE_Z), R(0));
    BL(0x80886484u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    R(3) = R(30) + 1456;
    BL(0x8088648Cu, hle_entry__9dBg_ctr_cFv);
    FU(4) = FU(31) ^ 0x8000000000000000ull;
    LFS(5, R(31) + 8);
    LFS(3, R(31) + 12);
    LFS(1, R(31) + 24);
    R(3) = R(30);
    FS(0, F(3) * F(31));
    LFS(2, R(31) + 4);
    FS(3, F(3) * F(4));
    STFS(R(30) + 800, 5);
    R(4) = OR_SID_WAIT;
    FS(0, F(2) * F(0));
    FS(2, F(2) * F(3));
    STFS(R(30) + 792, 1);
    STFS(R(30) + 804, 2);
    STFS(R(30) + 796, 0);
    STFS(R(30) + 2568, 5);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x808864E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    { uint32_t ea_ = (uint32_t)sp + 24; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = 1;
}

/* 0x80886510: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1348 (by use) */
static void or_createModel_6510(GM_CTX) {
    I2_FN(0x80886510u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, OR_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80886550u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(30) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(30) + 40;
    R(3) = R(3) + 4;
    BL(0x80886568u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = R(30) + 40;
    BL(0x80886578u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 804;
    gm_set_u32(sp + 16, R(3));
    R(3) = R(29) + 1348;
    R(7) = 1;
    R(8) = 0;
    BL(0x8088659Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x808865A4u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1344;
    R(4) = R(30) + 40;
    BL(0x808865B0u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    R(0) = gm_u32(sp + 24);
    NV_R(31, R(3));
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(0));
    R(6) = R(29) + 1316;
    R(7) = 0;
    R(8) = 1;
    BL(0x808865DCu, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    gm_set_u32(sp + 20, R(31));
    R(3) = R(29) + 1412;
    R(4) = R(29) + 1348;
    R(5) = sp + 20;
    R(6) = 0;
    R(7) = 0;
    BL(0x808865F8u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1412;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80886610u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80940000u;
    R(3) = R(29) + 1412;
    LFS(1, F_1_A4A4);
    R(4) = 0;
    BL(0x80886624u, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
    R(3) = sp + 24;
    R(4) = R(30) + 56;
    BL(0x80886630u, hle_GetResMat__Q34nw4r3g3d6ResMdlCFPCc);
    R(0) = gm_u32(R(3) + 12);
    R(3) = R(29) + 1316;
    gm_set_u8(R(29) + 2564, (uint8_t)R(0));
    BL(0x80886640u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80886660: daObjRoy_c::execute (vtable 0x80975AD0 + 0x20) */
static void or_execute(GM_CTX) {
    I2_FN(0x80886660u);
    gptr sp = gm_frame_sp;
    NV_R(30, OR_RO_A488);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80886698u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 1456;
    BL(0x808866A0u, hle_calc__9dBg_ctr_cFv);
    R(3) = R(29);
    BL(0x808866A8u, hle_fn_2_119130);
    LFS(1, R(29) + 2568);
    LFS(0, R(30) + 8);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x808866CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = OR_SID_WAIT;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x808866E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(4) = R(29);
            R(3) = sp + 40;
            BL(0x80886700u, hle_Actor_GetVec3WithValuesAdded);
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 25088);
            NV_R(31, OR_DATA_5A64);
            LFS(2, R(30) + 12);
            LFS(1, R(29) + AC_POS_Z);
            R(9) = 0;
            LFS(3, R(3) + 60);
            R(0) = -32768;
            FS(4, F(2) * F(1));
            LFS(0, R(31) + 96);
            LFS(1, sp + 40);
            R(3) = R(29) + 2268;
            FS(3, F(3) + F(0));
            STFS(sp + 88, 1);
            STFS(sp + 92, 3);
            R(4) = OR_DATA_5A24;
            LFS(0, R(30) + 28);
            R(6) = sp + 88;
            STFS(sp + 96, 4);
            R(7) = sp + 8;
            R(5) = 0;
            R(8) = 0;
            LFS(1, R(29) + 792);
            FS(1, F(2) * F(1));
            STFS(sp + 80, 0);
            STFS(sp + 76, 1);
            STFS(sp + 84, 0);
            st16(base, sp + 8, R(9));
            st16(base, sp + 10, R(9));
            st16(base, sp + 12, R(0));
            R(12) = gm_u32(R(29) + 2268);
            R(12) = gm_u32(R(12) + 160);
            ctx->ctr = R(12);
            { ctx->lr = 0x80886790u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(29) + 2268);
            R(3) = R(29) + 2268;
            R(4) = sp + 76;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 116);
            R(6) = 3;
            ctx->ctr = R(12);
            { ctx->lr = 0x808867B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(29) + 2268);
            R(3) = R(29) + 2268;
            LFS(1, R(29) + 2568);
            R(4) = 3;
            LFS(0, R(31) + 92);
            R(12) = gm_u32(R(12) + 44);
            FS(1, F(1) * F(0));
            ctx->ctr = R(12);
            { ctx->lr = 0x808867D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(4) = R(29);
            R(3) = sp + 28;
            BL(0x808867E4u, hle_Actor_GetVec3WithValuesAdded);
            R(4) = R(29);
            R(3) = sp + 16;
            BL(0x808867F0u, hle_Actor_GetVec3WithValuesAdded);
            LFS(1, R(30) + 12);
            LFS(0, R(29) + AC_POS_Z);
            R(3) = R(29) + 1972;
            LFS(2, sp + 20);
            R(4) = OR_DATA_5A38;
            FS(3, F(1) * F(0));
            LFS(0, sp + 28);
            STFS(sp + 64, 0);
            R(6) = sp + 64;
            LFS(0, R(30) + 28);
            R(5) = 0;
            STFS(sp + 68, 2);
            R(7) = 0;
            R(8) = 0;
            STFS(sp + 72, 3);
            LFS(2, R(29) + 796);
            LFS(3, R(29) + 792);
            FS(2, F(1) * F(2));
            FS(1, F(1) * F(3));
            STFS(sp + 60, 0);
            STFS(sp + 52, 1);
            STFS(sp + 56, 2);
            R(12) = gm_u32(R(29) + 1972);
            R(12) = gm_u32(R(12) + 160);
            ctx->ctr = R(12);
            { ctx->lr = 0x8088685Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(29) + 1972);
            R(3) = R(29) + 1972;
            R(4) = sp + 52;
            R(5) = 0;
            R(12) = gm_u32(R(12) + 116);
            R(6) = 3;
            ctx->ctr = R(12);
            { ctx->lr = 0x8088687Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(29) + 1972);
            R(5) = OR_DATA_5A64;
            LFS(1, R(29) + 2568);
            LFS(0, R(5) + 92);
            R(3) = R(29) + 1972;
            R(12) = gm_u32(R(12) + 44);
            R(4) = 3;
            FS(1, F(1) * F(0));
            ctx->ctr = R(12);
            { ctx->lr = 0x808868A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(4) = gm_u32(R(29) + 1688);
    R(3) = 1;
    R(0) = R(4) + 1;
    gm_set_u32(R(29) + 1688, R(0));
}

/* 0x808868E0: probably the model's matrix (setDrawMatrix / calcWorld); calls setScale__Q23m3d5mdl_cFP7Point3d, fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, applyRotationX__4mMtxFPs, applyRotationZ__4mMtxFPs ..; fields + 172, + 176, + 180, + 256, + 258, + 260, + 2564, + 2568 (by use) */
static void or_calcModel_68e0(GM_CTX) {
    I2_FN(0x808868E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1348;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x80886900u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    LFS(0, R(31) + AC_POS_Z);
    R(3) = sp + 36;
    LFS(1, R(31) + AC_POS_Y);
    R(4) = sp + 28;
    LFS(2, R(31) + AC_POS_X);
    R(5) = 1;
    STFS(sp + 36, 2);
    STFS(sp + 40, 1);
    STFS(sp + 44, 0);
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_X));
    st16(base, sp + 28, R(0));
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Y));
    st16(base, sp + 30, R(0));
    R(0) = (int16_t)ld16(base, (R(31) + AC_ANGLE_Z));
    st16(base, sp + 32, R(0));
    BL(0x80886940u, hle_fn_80064AF0);
    LFS(3, sp + 44);
    R(3) = R(31) + 124;
    LFS(2, sp + 40);
    LFS(1, sp + 36);
    BL(0x80886954u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 30);
    R(3) = R(31) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80886968u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 28);
    R(3) = R(31) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x8088697Cu, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 32);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80886990u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x8088699Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x808869A8u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(5) = gm_u8(R(31) + 2564);
    R(3) = sp + 24;
    R(4) = R(31) + 1348;
    R(6) = 2;
    BL(0x808869BCu, hle_fn_8000D5B0);
    R(0) = 0x43300000u;
    R(3) = OR_DATA_5A64;
    R(4) = 0x80940000u;
    R(5) = gm_u8(R(3) + 100);
    R(3) = R(31) + 1348;
    gm_set_u32(sp + 52, R(5));
    R(6) = sp + 20;
    { uint32_t ea_ = (R(4) - 23384); FU(2) = ld64(base, ea_); }
    R(5) = 2;
    gm_set_u32(sp + 48, R(0));
    R(7) = 0;
    LFS(0, R(31) + 2568);
    { uint32_t ea_ = sp + 48; FU(1) = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    FS(0, F(0) * F(1));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 56; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 60);
    gm_set_u8(sp + 27, (uint8_t)R(0));
    R(0) = gm_u32(sp + 24);
    gm_set_u32(sp + 20, R(0));
    R(4) = gm_u8(R(31) + 2564);
    BL(0x80886A1Cu, hle_fn_80168880);
}

/* 0x80886A30: daObjRoy_c::postDraw (vtable 0x80975AD0 + 0x34) */
static void or_postDraw(GM_CTX) {
    afterDraw__13dStageActor_cFi_800645E0(ctx, base); return;
}

/* 0x80886A40: daObjRoy_c::draw (vtable 0x80975AD0 + 0x2C) */
static void or_draw(GM_CTX) {
    I2_FN(0x80886A40u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80886A5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80886A70: daObjRoy_c::doDelete (vtable 0x80975AD0 + 0x14) */
static void or_doDelete(GM_CTX) {
    I2_FN(0x80886A70u);
    R(3) = R(3) + 1456;
    BL(0x80886A84u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x80886AA0: not read further (by use): no calls */
static void or_86aa0(GM_CTX) {
    STFS(R(3) + 2568, 1);
}

/* 0x80886AB0: not read further (by use): no calls; fields + 2568 */
static void or_86ab0(GM_CTX) {
    LFS(1, R(3) + 2568);
}

/* 0x80886AC0: daObjRoy_c::initializeState_Wait (its StateID's, sinit) */
static void or_initializeState_Wait(GM_CTX) {
    return;
}

/* 0x80886AD0: daObjRoy_c::executeState_Wait (its StateID's, sinit) */
static void or_executeState_Wait(GM_CTX) {
    { uint32_t ea_ = R(3) + 1412; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80886AE0: daObjRoy_c::finalizeState_Wait (its StateID's, sinit) */
static void or_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x80886AF0: daObjRoy_c::initializeState_Appear (its StateID's, sinit) */
static void or_initializeState_Appear(GM_CTX) {
    I2_FN(0x80886AF0u);
    gptr sp = gm_frame_sp;
    R(6) = OR_RO_A488;
    R(5) = 0x809A0000u;
    LFS(3, R(6) + 0);
    R(8) = OR_DATA_5A64;
    LFS(2, R(6) + 4);
    R(4) = R(5) - 8648;
    R(7) = 0x80430000u;
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1684);
    LFS(1, R(8) + 20);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    STFS(sp + 44, 3);
    LFS(0, R(8) + R(0));
    FS(5, F(2) * F(1));
    LFS(1, R(4) + 4);
    FS(4, F(2) * F(0));
    LFS(2, R(4) + 8);
    LFS(0, OR_BSS_DE38);
    FS(6, F(1) + F(5));
    FS(2, F(2) + F(3));
    LFS(1, R(6) + 8);
    FS(7, F(0) + F(4));
    STFS(R(3) + AC_POS_Z, 2);
    LFS(0, R(6) + 28);
    R(4) = 0;
    STFS(R(3) + AC_POS_X, 7);
    R(5) = 1;
    STFS(R(3) + AC_POS_Y, 6);
    R(6) = 0;
    LFS(8, R(8) + 48);
    STFS(R(3) + AC_SPEED_Y, 8);
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + AC_SPEED_Z, 1);
    STFS(R(3) + 2568, 0);
    STFS(sp + 36, 4);
    R(3) = gm_u32(QUAKE_P);
    STFS(sp + 40, 5);
    STFS(sp + 24, 7);
    STFS(sp + 28, 6);
    STFS(sp + 32, 2);
    BL(0x80886BB8u, hle_fn_800D8960);
    R(0) = gm_u32(R(30) + 1684);
    if (CMPS(R(0), 0) == 0) {
        BL(0x80886BC8u, hle_getDispCenterY__8dGameComFv);
        FU(31) = FU(1);
        BL(0x80886BD0u, hle_fn_800B30C0);
        R(3) = 0x80430000u;
        STFS(sp + 16, 1);
        NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(3) = sp + 8;
        STFS(sp + 20, 31);
        R(4) = sp + 16;
        BL(0x80886BECu, cvtSndObjctPos__6dAudioFRC7mVec2_c_8006A3F0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 1331;
        R(6) = 0;
        BL(0x80886C00u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    }
    R(0) = 0;
    gm_set_u32(R(30) + 1688, R(0));
    gm_set_u32(R(30) + 1692, R(0));
}

/* 0x80886C30: daObjRoy_c::executeState_Appear (its StateID's, sinit) */
static void or_executeState_Appear(GM_CTX) {
    I2_FN(0x80886C30u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    NV_R(29, OR_RO_A488);
    R(0) = gm_u32(R(3) + 1692);
    if (CMPS(R(0), 0) == 0) {
        { uint32_t ea_ = R(3) + 1412; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80886C78u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u32(R(31) + 1684);
        NV_R(30, OR_DATA_5A64);
        R(4) = gm_u32(R(31) + 1688);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(30) + R(0);
        R(0) = gm_u32(R(3) + 52);
        if (CMPS(R(4), R(0)) < 0) {
            return;
        }
        BL(0x80886CA0u, hle_getDispCenterY__8dGameComFv);
        LFS(0, R(30) + 88);
        R(4) = R(31);
        R(3) = sp + 12;
        FS(31, F(1) + F(0));
        BL(0x80886CB4u, hle_Actor_GetVec3WithValuesAdded);
        LFS(1, sp + 12);
        LFS(0, R(29) + 40);
        R(3) = R(31) + 1696;
        STFS(sp + 24, 1);
        R(4) = OR_DATA_5A50;
        R(6) = sp + 24;
        R(5) = 0;
        STFS(sp + 28, 31);
        R(7) = 0;
        R(8) = 0;
        STFS(sp + 32, 0);
        R(12) = gm_u32(R(31) + 1696);
        R(12) = gm_u32(R(12) + 160);
        ctx->ctr = R(12);
        { ctx->lr = 0x80886CF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = 1;
        gm_set_u32(R(31) + 1692, R(0));
        return;
    }
    if (CMPS(R(0), 1) == 0) {
        { uint32_t ea_ = R(3) + 1412; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80886D18u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(31);
        BL(0x80886D20u, hle_doSpriteMovement);
        R(0) = gm_u32(R(31) + 1684);
        LFS(2, R(29) + 4);
        R(3) = OR_DATA_5A64;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(3) + R(0);
        R(4) = OR_BSS_DE38;
        LFS(0, R(3) + 24);
        LFS(1, R(4) + 4);
        FS(2, F(2) * F(0));
        LFS(0, R(31) + AC_POS_Y);
        FS(1, F(1) + F(2));
        if (!wm_fle(GM_PASS, 0, 1)) {
            return;
        }
        STFS(R(31) + AC_POS_Y, 1);
        R(3) = R(31) + 1696;
        R(12) = gm_u32(R(31) + 1696);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80886D78u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 0;
        R(0) = 2;
        gm_set_u32(R(31) + 1688, R(3));
        gm_set_u32(R(31) + 1692, R(0));
        return;
    }
    if (CMPS(R(0), 2) == 0) {
        { uint32_t ea_ = R(3) + 1412; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80886DA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = OR_DATA_5A64;
        R(3) = R(31) + 1688;
        R(0) = gm_u32(R(4) + 104);
        R(4) = sp + 8;
        gm_set_u32(sp + 8, R(0));
        R(5) = OR_DATA_5A4C;
        BL(0x80886DC8u, hle_fn_2_60090);
        STFS(R(31) + 2568, 1);
        R(3) = gm_u32(R(31) + 1688);
        R(0) = gm_u32(sp + 8);
        if (CMPS(R(3), R(0)) >= 0) {
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 24568);
            BL(0x80886DE8u, hle_fn_800D8A80);
            LFS(0, R(29) + 8);
            STFS(R(31) + 2568, 0);
            R(3) = R(31);
            R(4) = OR_SID_STOP;
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80886E0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80886E30: daObjRoy_c::finalizeState_Appear (its StateID's, sinit) */
static void or_finalizeState_Appear(GM_CTX) {
    return;
}

/* 0x80886E40: daObjRoy_c::initializeState_Stop (its StateID's, sinit) */
static void or_initializeState_Stop(GM_CTX) {
    return;
}

/* 0x80886E50: daObjRoy_c::executeState_Stop (its StateID's, sinit) */
static void or_executeState_Stop(GM_CTX) {
    return;
}

/* 0x80886E60: daObjRoy_c::finalizeState_Stop (its StateID's, sinit) */
static void or_finalizeState_Stop(GM_CTX) {
    return;
}

/* 0x80886E70: daObjRoy_c::dtor (vtable 0x80975AD0 + 0x48) */
static void or_dtor(GM_CTX) {
    I2_FN(0x80886E70u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 296;
        R(4) = D_807797B0;
        R(6) = 2;
        R(3) = R(3) + 1972;
        BL(0x80886EACu, __destroy_arr_802DCA98);
        R(3) = R(30) + 1696;
        R(4) = D_807AF4E0;
        R(5) = 276;
        R(6) = 1;
        BL(0x80886EC4u, __destroy_arr_802DCA98);
        R(3) = R(30) + 1456;
        R(4) = -1;
        BL(0x80886ED0u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(30) + 1412;
        R(4) = -1;
        BL(0x80886EDCu, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x80886EE8u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80886EF4u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80886F00u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80886F10u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80886F30: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void or_sinit(GM_CTX) {
    I2_FN(0x80886F30u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 160;
    R(4) = 0x80370000u;
    NV_R(29, OR_PROFILE);
    R(3) = R(4) + 32200;
    LFS(2, D_80377DC8);
    NV_R(28, OR_BSS_DE38);
    R(7) = R(29) + 1072;
    R(6) = R(29) + 1084;
    R(5) = R(29) + 1096;
    NV_R(27, gm_u32(R(29) + 1072));
    NV_R(30, R(28) + 0);
    LFS(0, R(3) + 8);
    R(4) = R(29) + 1180;
    LFS(1, R(3) + 4);
    R(3) = R(28) + 24;
    R(12) = gm_u32(R(7) + 4);
    R(11) = gm_u32(R(7) + 8);
    R(10) = gm_u32(R(29) + 1084);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1096);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    STFS(R(28) + 0, 2);
    STFS(R(30) + 4, 1);
    STFS(R(30) + 8, 0);
    gm_set_u32(sp + 92, R(27));
    gm_set_u32(sp + 96, R(12));
    gm_set_u32(sp + 100, R(11));
    gm_set_u32(sp + 104, R(10));
    gm_set_u32(sp + 108, R(9));
    gm_set_u32(sp + 112, R(8));
    gm_set_u32(sp + 116, R(7));
    gm_set_u32(sp + 120, R(6));
    gm_set_u32(sp + 124, R(0));
    BL(0x80886FD8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 24;
    NV_R(27, gm_u32(sp + 116));
    NV_R(30, OR_DATA_5EC8);
    R(12) = gm_u32(sp + 120);
    NV_R(31, 0x80880000u);
    R(11) = gm_u32(sp + 124);
    R(4) = R(31) + 29200;
    R(10) = gm_u32(sp + 104);
    R(5) = R(28) + 12;
    R(9) = gm_u32(sp + 108);
    R(8) = gm_u32(sp + 112);
    R(7) = gm_u32(sp + 92);
    R(6) = gm_u32(sp + 96);
    R(0) = gm_u32(sp + 100);
    gm_set_u32(R(28) + 24, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80887040u, __register_global_object_8076D820);
    R(3) = R(29) + 1108;
    R(6) = R(29) + 1120;
    R(5) = R(29) + 1132;
    NV_R(27, gm_u32(R(29) + 1108));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1208;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 88;
    R(10) = gm_u32(R(29) + 1120);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1132);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 56, R(27));
    gm_set_u32(sp + 60, R(12));
    gm_set_u32(sp + 64, R(11));
    gm_set_u32(sp + 68, R(10));
    gm_set_u32(sp + 72, R(9));
    gm_set_u32(sp + 76, R(8));
    gm_set_u32(sp + 80, R(7));
    gm_set_u32(sp + 84, R(6));
    gm_set_u32(sp + 88, R(0));
    BL(0x808870A0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 88;
    NV_R(27, gm_u32(sp + 80));
    R(12) = gm_u32(sp + 84);
    R(4) = R(31) + 29200;
    R(11) = gm_u32(sp + 88);
    R(5) = R(28) + 72;
    R(10) = gm_u32(sp + 68);
    R(9) = gm_u32(sp + 72);
    R(8) = gm_u32(sp + 76);
    R(7) = gm_u32(sp + 56);
    R(6) = gm_u32(sp + 60);
    R(0) = gm_u32(sp + 64);
    gm_set_u32(R(28) + 88, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808870FCu, __register_global_object_8076D820);
    R(3) = R(29) + 1144;
    R(6) = R(29) + 1156;
    R(5) = R(29) + 1168;
    NV_R(27, gm_u32(R(29) + 1144));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1236;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 152;
    R(10) = gm_u32(R(29) + 1156);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 1168);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 20, R(27));
    gm_set_u32(sp + 24, R(12));
    gm_set_u32(sp + 28, R(11));
    gm_set_u32(sp + 32, R(10));
    gm_set_u32(sp + 36, R(9));
    gm_set_u32(sp + 40, R(8));
    gm_set_u32(sp + 44, R(7));
    gm_set_u32(sp + 48, R(6));
    gm_set_u32(sp + 52, R(0));
    BL(0x8088715Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 152;
    NV_R(27, gm_u32(sp + 44));
    R(12) = gm_u32(sp + 48);
    R(4) = R(31) + 29200;
    R(11) = gm_u32(sp + 52);
    R(5) = R(28) + 136;
    R(10) = gm_u32(sp + 32);
    R(9) = gm_u32(sp + 36);
    R(8) = gm_u32(sp + 40);
    R(7) = gm_u32(sp + 20);
    R(6) = gm_u32(sp + 24);
    R(0) = gm_u32(sp + 28);
    gm_set_u32(R(28) + 152, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x808871B8u, __register_global_object_8076D820);
    R(0) = gm_u8(R(28) + 200);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80940000u;
        R(0) = 1;
        LFS(0, F_1_A4A4);
        R(3) = R(29) + 140;
        STFS(sp + 8, 0);
        STFS(sp + 12, 0);
        STFS(sp + 16, 0);
        STFS(R(3) + 72, 0);
        STFS(R(3) + 76, 0);
        STFS(R(3) + 80, 0);
        gm_set_u8(R(28) + 200, (uint8_t)R(0));
    }
    R(11) = sp + 160;
}

/* 0x80887390: the profile's build (OBJ_SEAWEED): new daObjSeaweed_c, its constructor inlined (the vtable 0x80975F40) */
static void os_build(GM_CTX) {
    I2_FN(0x80887390u);
    R(3) = 1480;
    BL(0x808873ACu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x808873BCu, hle___ct__5dEn_cFv);
        R(3) = R(31) + 1316;
        R(4) = OS_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x808873D0u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1344, R(0));
        R(3) = R(31) + 1348;
        BL(0x808873E0u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, R(31) + 1412);
        R(3) = R(30);
        BL(0x808873ECu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = OS_DATA_1528;
        gm_set_u32(R(30) + 0, R(3));
    }
    R(3) = R(31);
}

/* 0x80887420: daObjSeaweed_c::create (vtable 0x80975F40 + 0x8) */
static void os_create(GM_CTX) {
    I2_FN(0x80887420u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, OS_PROFILE);
    NV_R(29, OS_RO_A4C8);
    NV_R(28, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = R(0) & 0xFu;
    gm_set_u32(R(3) + 1468, R(0));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80887478u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 40;
    R(3) = R(3) + 4;
    BL(0x80887490u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1344, R(3));
    R(3) = R(28) + 1344;
    R(4) = R(31) + 40;
    BL(0x808874A0u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 1348;
    R(4) = sp + 16;
    R(5) = R(28) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808874C4u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1348;
    BL(0x808874CCu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(28) + 1344;
    R(4) = R(31) + 56;
    BL(0x808874D8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1412;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(30));
    R(5) = sp + 8;
    R(6) = R(28) + 1316;
    R(7) = 0;
    BL(0x808874FCu, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 20, R(31));
    R(3) = R(28) + 1412;
    R(4) = R(28) + 1348;
    R(5) = sp + 20;
    R(6) = 0;
    BL(0x80887514u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(29) + 40);
    R(3) = R(28) + 1348;
    R(4) = R(28) + 1412;
    BL(0x80887524u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(2, R(28) + AC_POS_X);
    LFS(0, R(29) + 44);
    LFS(1, R(28) + 1452);
    FS(3, F(2) + F(0));
    LFS(2, R(28) + AC_POS_Y);
    LFS(0, R(29) + 48);
    STFS(R(28) + AC_POS_X, 3);
    FS(0, F(2) - F(0));
    STFS(R(28) + AC_POS_Y, 0);
    BL(0x8088754Cu, __cvt_fp2unsigned_802DCC4C);
    LFS(0, R(28) + AC_POS_X);
    R(4) = 0x80430000u;
    R(0) = 0x43300000u;
    R(4) = gm_u32(R(4) - 24064);
    FU(0) = fctiw_bits(F(0), 1);
    gm_set_u32(sp + 32, R(0));
    { uint32_t ea_ = (R(29) + 56); FU(1) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 24; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 28);
    R(4) = R(0) + R(4);
    R(0) = divwu(R(4), R(3));
    R(0) = ((int32_t)R(0) * (int32_t)R(3));
    R(3) = R(28) + 1412;
    R(0) = R(4) - R(0);
    gm_set_u32(sp + 36, R(0));
    { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
    FS(1, F(0) - F(1));
    BL(0x80887594u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(3) = R(28) + 1316;
    BL(0x8088759Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(12) = gm_u32(R(28) + FB_VTABLE);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ctx->lr = 0x808875B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 60));
    R(3) = 1;
}

/* 0x808875E0: daObjSeaweed_c::execute (vtable 0x80975F40 + 0x20) */
static void os_execute(GM_CTX) {
    I2_FN(0x808875E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1468);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_18 = 0;
    int skip_19 = 0;
    int skip_20 = 0;
    int skip_21 = 0;
    int skip_22 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 1) == 0) {
            skip_18 = 1;
        }
        if (!skip_18) {
            if (CMPS(R(0), 2) == 0) {
                skip_19 = 1;
            }
            if (!skip_19) {
                if (CMPS(R(0), 3) == 0) {
                    skip_20 = 1;
                }
                if (!skip_20) {
                    if (CMPS(R(0), 4) == 0) {
                        skip_21 = 1;
                    }
                    if (!skip_21) skip_22 = 1;
                }
            }
        }
    }
    int skip_23 = 0;
    if (!skip_22) {
        if (!skip_21) {
            if (!skip_20) {
                if (!skip_19) {
                    if (!skip_18) {
                        R(4) = 0x80940000u;
                        LFS(1, F_0_5_A4C8);
                        skip_23 = 1;
                    }
                    if (!skip_23) {
                        R(4) = OS_RO_A4C8;
                        LFS(1, R(4) + 8);
                        skip_23 = 1;
                    }
                }
                if (!skip_23) {
                    R(4) = OS_RO_A4C8;
                    LFS(1, R(4) + 16);
                    skip_23 = 1;
                }
            }
            if (!skip_23) {
                R(4) = OS_RO_A4C8;
                LFS(1, R(4) + 24);
                skip_23 = 1;
            }
        }
        if (!skip_23) {
            R(4) = OS_RO_A4C8;
            LFS(1, R(4) + 32);
            skip_23 = 1;
        }
    }
    if (!skip_23) {
        R(4) = 0x80940000u;
        LFS(1, F_1_A4F0);
    }
    R(3) = R(3) + 1412;
    BL(0x80887680u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80887694u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808876B0: daObjSeaweed_c::draw (vtable 0x80975F40 + 0x2C) */
static void os_draw(GM_CTX) {
    I2_FN(0x808876B0u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, OS_RO_A4C8);
    NV_R(30, R(3));
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 28, 2);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    st16(base, sp + 20, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    st16(base, sp + 22, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(3) = sp + 28;
    st16(base, sp + 24, R(0));
    BL(0x80887710u, hle_fn_80064AF0);
    R(0) = gm_u8(R(30) + 911);
    if (CMPS(R(0), 0) == 0) {
        LFS(0, R(31) + 64);
        STFS(sp + 36, 0);
    } else {
        LFS(0, R(31) + 68);
        STFS(sp + 36, 0);
    }
    LFS(3, sp + 36);
    R(3) = R(30) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80887744u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 22);
    R(3) = R(30) + 124;
    st16(base, sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80887758u, hle_applyRotationY__4mMtxFPs);
    R(0) = ld16(base, sp + 20);
    R(3) = R(30) + 124;
    st16(base, sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x8088776Cu, hle_applyRotationX__4mMtxFPs);
    R(0) = ld16(base, sp + 24);
    R(3) = R(30) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80887780u, hle_applyRotationZ__4mMtxFPs);
    R(0) = gm_u32(R(30) + 1468);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_24 = 0;
    int skip_25 = 0;
    int skip_26 = 0;
    int skip_27 = 0;
    int skip_28 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 1) == 0) {
            skip_24 = 1;
        }
        if (!skip_24) {
            if (CMPS(R(0), 2) == 0) {
                skip_25 = 1;
            }
            if (!skip_25) {
                if (CMPS(R(0), 3) == 0) {
                    skip_26 = 1;
                }
                if (!skip_26) {
                    if (CMPS(R(0), 4) == 0) {
                        skip_27 = 1;
                    }
                    if (!skip_27) skip_28 = 1;
                }
            }
        }
    }
    int skip_29 = 0;
    if (!skip_28) {
        if (!skip_27) {
            if (!skip_26) {
                if (!skip_25) {
                    if (!skip_24) {
                        R(3) = R(31) + 0;
                        LFS(1, R(3) + 4);
                        skip_29 = 1;
                    }
                    if (!skip_29) {
                        R(3) = R(31) + 0;
                        LFS(1, R(3) + 12);
                        skip_29 = 1;
                    }
                }
                if (!skip_29) {
                    R(3) = R(31) + 0;
                    LFS(1, R(3) + 20);
                    skip_29 = 1;
                }
            }
            if (!skip_29) {
                R(3) = R(31) + 0;
                LFS(1, R(3) + 28);
                skip_29 = 1;
            }
        }
        if (!skip_29) {
            R(3) = R(31) + 0;
            LFS(1, R(3) + 36);
            skip_29 = 1;
        }
    }
    if (!skip_29) {
        LFS(1, R(31) + 40);
    }
    FU(2) = FU(1);
    R(3) = sp + 40;
    FU(3) = FU(1);
    BL(0x80887800u, PSMTXScale_801C0C60);
    R(3) = R(30) + 124;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x80887810u, PSMTXConcat_801C0540);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 124;
    BL(0x8088781Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(30) + 1348;
    R(4) = R(30) + AC_SCALE_X;
    BL(0x80887828u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(30) + 1348;
    R(4) = 0;
    BL(0x80887834u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80887848u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 92));
    R(3) = 1;
}

/* 0x80887870: daObjSeaweed_c::doDelete (vtable 0x80975F40 + 0x14) */
static void os_doDelete(GM_CTX) {
    I2_FN(0x80887870u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80887888u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 1336);
    if (CMPU(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x808878A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x808878C0: daObjSeaweed_c::dtor (vtable 0x80975F40 + 0x48) */
static void os_dtor(GM_CTX) {
    I2_FN(0x808878C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x808878F4u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x80887900u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x8088790Cu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80887918u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80887928u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80887950: the profile's build (OBJ_SNOW): new daObjSnow_c, its constructor inlined (the vtable 0x80976268) */
static void obs_build(GM_CTX) {
    I2_FN(0x80887950u);
    R(3) = 6088;
    BL(0x8088796Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8088797Cu, hle___ct__5dEn_cFv);
        R(3) = R(31) + 1316;
        R(4) = OBS_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x80887990u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, R(31) + 1348);
        R(0) = 0;
        gm_set_u32(R(31) + 1344, R(0));
        R(3) = R(30);
        BL(0x808879A4u, hle___ct__Q23m3d9scnLeaf_cFv);
        R(3) = 0x80940000u;
        R(4) = OBS_DATA_64E8;
        gm_set_u32(R(30) + 0, R(4));
        LFS(0, F_1_A510);
        STFS(R(30) + 104, 0);
        R(6) = -1;
        R(0) = 255;
        STFS(R(30) + 108, 0);
        R(3) = R(30) + 1920;
        R(4) = D_8076F520;
        R(5) = D_8076F390;
        gm_set_u32(R(30) + 112, R(6));
        R(6) = 12;
        R(7) = 200;
        gm_set_u32(R(30) + 116, R(0));
        BL(0x808879F0u, __construct_array_802DC9A0);
    }
    R(3) = R(31);
}

/* 0x80887A10: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x809764E8) (by use) */
static void obs_stateIf64E8_dtor(GM_CTX) {
    I2_FN(0x80887A10u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    R(5) = 12;
    R(4) = D_8076F390;
    R(6) = 200;
    R(3) = R(3) + 1920;
    BL(0x80887A4Cu, __destroy_arr_802DCA98);
    if (CMPS(R(30), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x80887A64u, hle___dt__Q23m3d9scnLeaf_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80887A74u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x80887A90: daObjSnow_c::create (vtable 0x80976268 + 0x8) */
static void obs_create(GM_CTX) {
    I2_FN(0x80887A90u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, OBS_PROFILE);
    NV_R(30, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80887ACCu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 12;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 32;
    R(3) = R(3) + 4;
    BL(0x80887AE4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(0) = gm_u32(R(30) + FB_PARAM);
    gm_set_u32(R(30) + 1344, R(3));
    R(0) = R(0) & 0xFFu;
    if (CMPU(R(0), 0x1u) == 0) {
        R(3) = R(30) + 1344;
        R(4) = R(31) + 44;
        BL(0x80887B04u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 20, R(3));
        R(3) = R(30) + 1344;
        R(4) = R(31) + 60;
        BL(0x80887B14u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 24, R(3));
        R(3) = R(30) + 1344;
        R(4) = R(31) + 76;
        BL(0x80887B24u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 28, R(3));
        R(3) = R(30) + 1348;
        R(4) = sp + 28;
        R(5) = sp + 24;
        R(6) = sp + 20;
        R(9) = R(30) + 1316;
        R(7) = -1;
        R(8) = 133;
        BL(0x80887B48u, hle_fn_80007BC0);
        R(0) = 1;
        gm_set_u8(R(30) + 6070, (uint8_t)R(0));
    } else {
        R(3) = R(30) + 1344;
        R(4) = R(31) + 92;
        BL(0x80887B60u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(30) + 1344;
        R(4) = R(31) + 108;
        BL(0x80887B70u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 12, R(3));
        R(3) = R(30) + 1344;
        R(4) = R(31) + 124;
        BL(0x80887B80u, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 16, R(3));
        R(3) = R(30) + 1348;
        R(4) = sp + 16;
        R(5) = sp + 12;
        R(6) = sp + 8;
        R(9) = R(30) + 1316;
        R(7) = -1;
        R(8) = 133;
        BL(0x80887BA4u, hle_fn_80007BC0);
        R(0) = 0;
        gm_set_u8(R(30) + 6070, (uint8_t)R(0));
    }
    R(3) = 0x80940000u;
    R(0) = 0;
    LFS(0, F_0_A528);
    R(3) = R(30) + 1316;
    STFS(R(30) + 6080, 0);
    st16(base, (R(30) + 6084), R(0));
    BL(0x80887BC8u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    NV_R(31, gm_u32(sp + 44));
    R(3) = 1;
}

/* 0x80887BF0: daObjSnow_c::execute (vtable 0x80976268 + 0x20) */
static void obs_execute(GM_CTX) {
    I2_FN(0x80887BF0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 144;
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(4) = 0x80430000u;
    NV_R(25, gm_u32(DBGPARAMETER_C_MS_INSTANCE_P));
    R(0) = R(0) & 0xFFu;
    NV_R(23, R(3));
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    NV_R(31, OBS_RO_A510);
    if (CR_BIT(ctx, 2)) {
        LFS(21, R(31) + 24);
        R(3) = 121;
        R(4) = 0;
        BL(0x80887CB8u, hle_search__7fBase_cF6ActorsP7fBase_c);
        if (CMPS(R(3), 0) != 0) {
            LFS(21, R(3) + 916);
        }
        LFS(30, R(31) + 48);
        NV_R(22, R(23));
        LFS(23, R(31) + 32);
        NV_R(27, R(23));
        LFS(24, R(31) + 36);
        NV_R(28, R(23));
        LFS(31, R(31) + 40);
        NV_R(29, R(23) + 3268);
        LFS(22, R(31) + 44);
        NV_R(24, sp + 10);
        LFS(29, R(31) + 52);
        NV_R(30, 0);
        LFS(28, R(31) + 56);
        LFS(27, R(31) + 60);
        LFS(26, R(31) + 64);
        LFS(25, R(31) + 68);
        for (;;) {
            LFS(1, R(31) + 36);
            BL(0x80887D0Cu, hle_fn_800B2F10);
            FS(0, F(23) + F(1));
            NV_R(26, R(23) + R(30));
            R(0) = gm_u8(R(26) + 1468);
            R(0) = (int8_t)R(0);
            CR0(ctx, R(0));
            FS(2, F(24) * F(0));
            FS(1, F(31) * F(0));
            int skip_30 = 0;
            int skip_31 = 0;
            if (!CR_BIT(ctx, 2)) {
                if (CMPS(R(0), 1) == 0) {
                    skip_30 = 1;
                }
                if (!skip_30) {
                    skip_31 = 1;
                }
            }
            if (!skip_31) {
                if (!skip_30) {
                    STFS(R(22) + 1668, 1);
                    FS(20, F(30) * F(0));
                    LFS(1, R(31) + 0);
                    STFS(R(22) + 2468, 2);
                    STFS(sp + 20, 20);
                    LFS(19, R(25) + 68);
                    LFS(18, R(25) + 60);
                    BL(0x80887D54u, hle_fn_800B2F10);
                    FS(0, F(19) * F(1));
                    LFS(17, R(25) + 64);
                    LFS(16, R(25) + 56);
                    LFS(1, R(31) + 0);
                    FS(19, F(18) - F(0));
                    BL(0x80887D6Cu, hle_fn_800B2F10);
                    FS(0, F(17) * F(1));
                    R(3) = 0x10000u;
                    FS(0, F(16) + F(0));
                    STFS(R(27) + 3268, 0);
                    STFS(R(27) + 3272, 19);
                    STFS(R(27) + 3276, 20);
                    R(4) = gm_u8(R(26) + 1468);
                    R(0) = R(4) + 1;
                    gm_set_u8(R(26) + 1468, (uint8_t)R(0));
                    BL(0x80887D94u, hle_rndInt__8dGameComFUl);
                    st16(base, (R(28) + 5668), R(3));
                    skip_31 = 1;
                }
                if (!skip_31) {
                    NV_R(26, (int16_t)ld16(base, (R(28) + 5668)));
                    st16(base, sp + 10, R(26));
                    { uint32_t ea_ = (R(24) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
                    FS(1, F(29) * F(0));
                    BL(0x80887DB0u, hle_SinFIdx__Q24nw4r4mathFf);
                    LFS(0, R(22) + 2468);
                    FS(9, F(31) * F(1));
                    FS(0, F(28) * F(0));
                    FU(0) = fctiw_bits(F(0), 1);
                    { uint32_t ea_ = sp + 72; st64(base, ea_, FU(0)); }
                    R(0) = gm_u32(sp + 76);
                    R(0) = R(26) + R(0);
                    st16(base, (R(28) + 5668), R(0));
                    LFS(0, R(22) + 1668);
                    LFS(7, R(22) + 2468);
                    FS(6, F(21) * F(0));
                    LFS(2, R(29) + 8);
                    STFS(sp + 20, 2);
                    FS(1, F(31) * F(7));
                    LFS(3, R(29) + 4);
                    FS(5, F(27) * F(6));
                    FS(1, F(3) + F(1));
                    LFS(8, R(25) + 56);
                    FS(2, F(26) * F(6));
                    LFS(4, R(29) + 0);
                    FS(9, F(9) + F(5));
                    FS(1, F(1) + F(7));
                    FS(0, F(8) - F(22));
                    FS(9, F(9) + F(2));
                    STFS(sp + 16, 1);
                    FS(1, F(4) + F(9));
                    STFS(sp + 12, 1);
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (CR_BIT(ctx, 0)) {
                        FS(0, F(25) * F(22));
                        LFS(2, R(25) + 64);
                        FS(0, F(0) + F(2));
                        FS(0, F(1) + F(0));
                        STFS(sp + 12, 0);
                    } else {
                        LFS(2, R(25) + 64);
                        FS(0, F(8) + F(2));
                        FS(0, F(22) + F(0));
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (CR_BIT(ctx, 1)) {
                            FS(0, F(25) * F(22));
                            FS(0, F(0) + F(2));
                            FS(0, F(1) - F(0));
                            STFS(sp + 12, 0);
                        }
                    }
                    LFS(0, R(25) + 68);
                    LFS(2, R(25) + 60);
                    LFS(1, sp + 16);
                    FS(0, F(2) - F(0));
                    FS(0, F(0) - F(22));
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (CR_BIT(ctx, 0)) {
                        LFS(16, R(25) + 64);
                        LFS(17, R(25) + 56);
                        LFS(1, R(31) + 0);
                        BL(0x80887E8Cu, hle_fn_800B2F10);
                        FS(3, F(16) * F(1));
                        LFS(4, R(25) + 68);
                        FS(1, F(25) * F(22));
                        LFS(0, sp + 16);
                        FS(2, F(17) - F(22));
                        FS(3, F(22) + F(3));
                        FS(1, F(1) + F(4));
                        FS(2, F(2) + F(3));
                        FS(0, F(0) + F(1));
                        STFS(sp + 12, 2);
                        STFS(sp + 16, 0);
                    } else {
                        FS(0, F(22) + F(2));
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (CR_BIT(ctx, 1)) {
                            LFS(16, R(25) + 64);
                            LFS(17, R(25) + 56);
                            LFS(1, R(31) + 0);
                            BL(0x80887ED8u, hle_fn_800B2F10);
                            FS(3, F(16) * F(1));
                            LFS(4, R(25) + 68);
                            FS(1, F(25) * F(22));
                            LFS(0, sp + 16);
                            FS(2, F(17) - F(22));
                            FS(3, F(22) + F(3));
                            FS(1, F(1) + F(4));
                            FS(2, F(2) + F(3));
                            FS(0, F(0) - F(1));
                            STFS(sp + 12, 2);
                            STFS(sp + 16, 0);
                        }
                    }
                    LFS(0, sp + 12);
                    STFS(R(27) + 3268, 0);
                    LFS(0, sp + 16);
                    STFS(R(27) + 3272, 0);
                    LFS(0, sp + 20);
                    STFS(R(27) + 3276, 0);
                }
            }
            NV_R(30, R(30) + 1);
            NV_R(27, R(27) + 12);
            cr_cmp_s(ctx, 0, (int32_t)R(30), 200);
            NV_R(28, R(28) + 2);
            NV_R(29, R(29) + 12);
            NV_R(22, R(22) + 4);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        FU(0) = FU(21) & ~0x8000000000000000ull;
        R(6) = 255;
        R(4) = 0x43300000u;
        R(5) = 30;
        R(3) = 220;
        R(0) = 120;
        F(0) = frsp(F(0));
        LFS(3, R(31) + 0);
        gm_set_u32(sp + 76, R(5));
        { uint32_t ea_ = (R(31) + 104); FU(2) = ld64(base, ea_); }
        FS(1, F(3) - F(0));
        gm_set_u32(sp + 72, R(4));
        { uint32_t ea_ = sp + 72; FU(0) = ld64(base, ea_); }
        FS(4, F(1) * F(1));
        gm_set_u32(sp + 92, R(6));
        FS(1, F(0) - F(2));
        gm_set_u32(sp + 88, R(4));
        FS(3, F(3) - F(4));
        { uint32_t ea_ = sp + 88; FU(0) = ld64(base, ea_); }
        gm_set_u8(R(23) + 1461, (uint8_t)R(3));
        FS(0, F(0) - F(2));
        FS(1, F(1) * F(3));
        gm_set_u8(R(23) + 1462, (uint8_t)R(0));
        FS(0, F(0) * F(3));
        gm_set_u8(R(23) + 1460, (uint8_t)R(6));
        FU(1) = fctiw_bits(F(1), 1);
        gm_set_u8(R(23) + 1464, (uint8_t)R(6));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 80; st64(base, ea_, FU(1)); }
        { uint32_t ea_ = sp + 96; st64(base, ea_, FU(0)); }
        R(3) = gm_u32(sp + 84);
        R(0) = gm_u32(sp + 100);
        gm_set_u8(R(23) + 1463, (uint8_t)R(3));
        gm_set_u8(R(23) + 1465, (uint8_t)R(6));
        gm_set_u8(R(23) + 1466, (uint8_t)R(6));
        gm_set_u8(R(23) + 1467, (uint8_t)R(0));
    } else {
        R(3) = 1;
        BL(0x80887FD4u, isBgmAccentSign__6dAudioFUc_8006A200);
        R(0) = R(3) & 0xFFu;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            LFS(0, R(31) + 0);
            STFS(R(23) + 6080, 0);
        }
        LFS(1, R(31) + 24);
        R(3) = R(23) + 6080;
        LFS(2, R(31) + 72);
        BL(0x80887FF4u, fn_8015F470);
        LFS(1, R(31) + 76);
        NV_R(29, R(23));
        LFS(0, R(23) + 6080);
        NV_R(28, R(23));
        R(4) = (int16_t)ld16(base, (R(23) + 6084));
        NV_R(27, R(23));
        FS(0, F(1) * F(0));
        st16(base, (R(23) + 6068), R(4));
        LFS(25, R(31) + 40);
        NV_R(26, R(23) + 3268);
        LFS(26, R(31) + 84);
        NV_R(30, sp + 8);
        FU(0) = fctiw_bits(F(0), 1);
        LFS(27, R(31) + 32);
        LFS(28, R(31) + 52);
        NV_R(24, 0);
        { uint32_t ea_ = sp + 96; st64(base, ea_, FU(0)); }
        LFS(30, R(31) + 96);
        R(3) = gm_u32(sp + 100);
        LFS(29, R(31) + 92);
        R(0) = R(3) + 100;
        LFS(31, R(31) + 68);
        R(0) = (int16_t)R(0);
        R(0) = R(4) + R(0);
        st16(base, (R(23) + 6084), R(0));
        for (;;) {
            LFS(1, R(31) + 80);
            BL(0x80888060u, hle_fn_800B2F10);
            FS(21, F(25) + F(1));
            LFS(1, R(31) + 0);
            BL(0x8088806Cu, hle_fn_800B2F10);
            FS(0, F(26) + F(1));
            LFS(1, R(31) + 36);
            FS(16, F(21) * F(0));
            BL(0x8088807Cu, hle_fn_800B2F10);
            cr_cmp_s(ctx, 0, (int32_t)R(24), 10);
            FS(0, F(27) + F(1));
            if (CR_BIT(ctx, 0)) {
                LFS(23, R(31) + 88);
            } else {
                LFS(23, R(31) + 28);
            }
            NV_R(22, R(23) + R(24));
            R(0) = gm_u8(R(22) + 1468);
            R(0) = (int8_t)R(0);
            CR0(ctx, R(0));
            int skip_32 = 0;
            int skip_33 = 0;
            if (!CR_BIT(ctx, 2)) {
                if (CMPS(R(0), 1) == 0) {
                    skip_32 = 1;
                }
                if (!skip_32) {
                    skip_33 = 1;
                }
            }
            if (!skip_33) {
                if (!skip_32) {
                    STFS(R(29) + 1668, 0);
                    LFS(1, R(31) + 0);
                    STFS(R(29) + 2468, 16);
                    LFS(16, R(25) + 68);
                    LFS(17, R(25) + 60);
                    BL(0x808880C8u, hle_fn_800B2F10);
                    FS(2, F(16) * F(1));
                    LFS(16, R(25) + 64);
                    FS(0, F(23) + F(17));
                    LFS(17, R(25) + 56);
                    LFS(1, R(31) + 0);
                    FS(2, F(2) - F(23));
                    FS(19, F(0) - F(2));
                    BL(0x808880E8u, hle_fn_800B2F10);
                    FS(1, F(16) * F(1));
                    R(3) = 0x10000u;
                    FS(0, F(17) - F(23));
                    FS(1, F(23) + F(1));
                    FS(0, F(0) + F(1));
                    STFS(R(28) + 3268, 0);
                    STFS(R(28) + 3272, 19);
                    STFS(R(28) + 3276, 21);
                    R(4) = gm_u8(R(22) + 1468);
                    R(0) = R(4) + 1;
                    gm_set_u8(R(22) + 1468, (uint8_t)R(0));
                    BL(0x80888118u, hle_rndInt__8dGameComFUl);
                    st16(base, (R(27) + 5668), R(3));
                    skip_33 = 1;
                }
                if (!skip_33) {
                    NV_R(22, (int16_t)ld16(base, (R(27) + 5668)));
                    st16(base, sp + 8, R(22));
                    { uint32_t ea_ = (R(30) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
                    FS(1, F(28) * F(0));
                    BL(0x80888134u, hle_SinFIdx__Q24nw4r4mathFf);
                    LFS(0, R(29) + 2468);
                    cr_cmp_s(ctx, 0, (int32_t)R(24), 10);
                    FS(3, F(25) * F(1));
                    FS(0, F(29) * F(0));
                    FU(0) = fctiw_bits(F(0), 1);
                    { uint32_t ea_ = sp + 96; st64(base, ea_, FU(0)); }
                    R(0) = gm_u32(sp + 100);
                    R(0) = R(22) + R(0);
                    st16(base, (R(27) + 5668), R(0));
                    LFS(2, R(26) + 0);
                    LFS(1, R(26) + 4);
                    LFS(0, R(26) + 8);
                    STFS(sp + 12, 2);
                    STFS(sp + 16, 1);
                    STFS(sp + 20, 0);
                    if (CR_BIT(ctx, 0)) {
                        LFS(0, R(29) + 2468);
                        FS(0, F(30) * F(0));
                        FS(0, F(1) + F(0));
                        STFS(sp + 16, 0);
                    }
                    LFS(0, sp + 12);
                    LFS(4, R(25) + 56);
                    FS(2, F(0) + F(3));
                    LFS(3, R(29) + 2468);
                    FS(0, F(4) - F(23));
                    LFS(1, sp + 16);
                    STFS(sp + 12, 2);
                    FS(1, F(1) - F(3));
                    cr_fcmp(ctx, 0, F(2), F(0));
                    STFS(sp + 16, 1);
                    if (CR_BIT(ctx, 0)) {
                        FS(0, F(31) * F(23));
                        LFS(1, R(25) + 64);
                        FS(0, F(0) + F(1));
                        FS(0, F(2) + F(0));
                        STFS(sp + 12, 0);
                    } else {
                        LFS(1, R(25) + 64);
                        FS(0, F(4) + F(1));
                        FS(0, F(23) + F(0));
                        cr_fcmp(ctx, 0, F(2), F(0));
                        if (CR_BIT(ctx, 1)) {
                            FS(0, F(31) * F(23));
                            FS(0, F(0) + F(1));
                            FS(0, F(2) - F(0));
                            STFS(sp + 12, 0);
                        }
                    }
                    LFS(0, R(25) + 68);
                    LFS(2, R(25) + 60);
                    LFS(1, sp + 16);
                    FS(0, F(2) - F(0));
                    FS(0, F(0) - F(23));
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (CR_BIT(ctx, 0)) {
                        LFS(16, R(25) + 64);
                        LFS(17, R(25) + 56);
                        LFS(1, R(31) + 0);
                        BL(0x80888218u, hle_fn_800B2F10);
                        FS(3, F(16) * F(1));
                        LFS(4, R(25) + 68);
                        FS(1, F(31) * F(23));
                        LFS(0, sp + 16);
                        FS(2, F(17) - F(23));
                        FS(3, F(23) + F(3));
                        FS(1, F(1) + F(4));
                        FS(2, F(2) + F(3));
                        FS(0, F(0) + F(1));
                        STFS(sp + 12, 2);
                        STFS(sp + 16, 0);
                    } else {
                        FS(0, F(23) + F(2));
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (CR_BIT(ctx, 1)) {
                            LFS(16, R(25) + 64);
                            LFS(17, R(25) + 56);
                            LFS(1, R(31) + 0);
                            BL(0x80888264u, hle_fn_800B2F10);
                            FS(3, F(16) * F(1));
                            LFS(4, R(25) + 68);
                            FS(1, F(31) * F(23));
                            LFS(0, sp + 16);
                            FS(2, F(17) - F(23));
                            FS(3, F(23) + F(3));
                            FS(1, F(1) + F(4));
                            FS(2, F(2) + F(3));
                            FS(0, F(0) - F(1));
                            STFS(sp + 12, 2);
                            STFS(sp + 16, 0);
                        }
                    }
                    LFS(0, sp + 12);
                    STFS(R(28) + 3268, 0);
                    LFS(0, sp + 16);
                    STFS(R(28) + 3272, 0);
                    LFS(0, sp + 20);
                    STFS(R(28) + 3276, 0);
                }
            }
            NV_R(24, R(24) + 1);
            NV_R(28, R(28) + 12);
            cr_cmp_s(ctx, 0, (int32_t)R(24), 200);
            NV_R(27, R(27) + 2);
            NV_R(26, R(26) + 12);
            NV_R(29, R(29) + 4);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        R(5) = 255;
        R(4) = 100;
        R(3) = 135;
        R(0) = 230;
        gm_set_u8(R(23) + 1460, (uint8_t)R(5));
        gm_set_u8(R(23) + 1461, (uint8_t)R(5));
        gm_set_u8(R(23) + 1462, (uint8_t)R(5));
        gm_set_u8(R(23) + 1463, (uint8_t)R(4));
        gm_set_u8(R(23) + 1464, (uint8_t)R(3));
        gm_set_u8(R(23) + 1465, (uint8_t)R(0));
        gm_set_u8(R(23) + 1466, (uint8_t)R(5));
        gm_set_u8(R(23) + 1467, (uint8_t)R(5));
    }
    LFS(1, R(31) + 24);
    R(3) = R(23) + 124;
    LFS(3, R(31) + 100);
    FU(2) = FU(1);
    STFS(R(23) + AC_POS_X, 1);
    STFS(R(23) + AC_POS_Y, 1);
    STFS(R(23) + AC_POS_Z, 3);
    BL(0x80888314u, PSMTXTrans_801C0BD0);
    LFS(1, R(31) + 0);
    R(3) = sp + 24;
    FU(2) = FU(1);
    FU(3) = FU(1);
    BL(0x80888328u, PSMTXScale_801C0C60);
    R(3) = R(23) + 124;
    R(4) = sp + 24;
    R(5) = R(3);
    BL(0x80888338u, PSMTXConcat_801C0540);
    R(3) = R(23) + 1348;
    R(4) = R(23) + 124;
    BL(0x80888344u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(0, R(31) + 0);
    R(3) = 1;
    STFS(R(23) + 1452, 0);
    STFS(R(23) + 1456, 0);
    { uint32_t ea_ = (uint32_t)sp + 392; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 384; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 376; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 368; ctx->f[30].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 360; psq_l(ctx, base, 29, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 352; ctx->f[29].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 344; psq_l(ctx, base, 28, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 336; ctx->f[28].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 328; psq_l(ctx, base, 27, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 320; ctx->f[27].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 312; psq_l(ctx, base, 26, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 304; ctx->f[26].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 296; psq_l(ctx, base, 25, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 288; ctx->f[25].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 280; psq_l(ctx, base, 24, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 272; ctx->f[24].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 264; psq_l(ctx, base, 23, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 256; ctx->f[23].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 248; psq_l(ctx, base, 22, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 240; ctx->f[22].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 232; psq_l(ctx, base, 21, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 224; ctx->f[21].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 216; psq_l(ctx, base, 20, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 208; ctx->f[20].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 200; psq_l(ctx, base, 19, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 192; ctx->f[19].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 184; psq_l(ctx, base, 18, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 176; ctx->f[18].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 168; psq_l(ctx, base, 17, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 160; ctx->f[17].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 152; psq_l(ctx, base, 16, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 144; ctx->f[16].u = ld64(base, ea_); }
    R(11) = sp + 144;
}

/* 0x808883F0: daObjSnow_c::draw (vtable 0x80976268 + 0x2C) */
static void obs_draw(GM_CTX) {
    I2_FN(0x808883F0u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8088840Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80888420: daObjSnow_c::doDelete (vtable 0x80976268 + 0x14) */
static void obs_doDelete(GM_CTX) {
    I2_FN(0x80888420u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80888438u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 1336);
    if (CMPU(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80888458u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80888470: a tail call to fn_80007DE0 (no StateID or vtable here refers to it) (by use) */
static void obs_thunk_88470(GM_CTX) {
    hle_fn_80007DE0(ctx, base); return;
}

/* 0x80888480: a tail call to fn_80007DE0 (no StateID or vtable here refers to it) (by use) */
static void obs_thunk_88480(GM_CTX) {
    hle_fn_80007DE0(ctx, base); return;
}

/* 0x80888490: daObjSnow_c::dtor (vtable 0x80976268 + 0x48) */
static void obs_dtor(GM_CTX) {
    I2_FN(0x80888490u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x544u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31) + 1920;
        R(4) = D_8076F390;
        R(5) = 12;
        R(6) = 200;
        BL(0x808884D8u, __destroy_arr_802DCA98);
        if (CMPS(R(31), 0) != 0) {
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x808884F0u, hle___dt__Q23m3d9scnLeaf_cFv);
            }
        }
    }
    R(3) = R(29) + 1316;
    R(4) = -1;
    BL(0x808884FCu, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29);
    R(4) = 0;
    BL(0x80888508u, hle___dt__5dEn_cFv);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x80888518u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80888540: the profile's build (OBJ_SPARKS): new daObjSparks_c, its constructor inlined (the vtable 0x80976590) */
static void objs_build(GM_CTX) {
    I2_FN(0x80888540u);
    R(3) = 4880;
    BL(0x8088855Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8088856Cu, hle___ct__5dEn_cFv);
        R(3) = R(31) + 1316;
        R(4) = OBJS_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x80888580u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, R(31) + 1348);
        R(0) = 0;
        gm_set_u32(R(31) + 1344, R(0));
        R(3) = R(30);
        BL(0x80888594u, hle___ct__Q23m3d9scnLeaf_cFv);
        R(3) = 0x80940000u;
        R(4) = OBJS_DATA_6810;
        gm_set_u32(R(30) + 0, R(4));
        LFS(0, F_1_A580);
        STFS(R(30) + 40, 0);
        R(6) = -1;
        R(0) = 255;
        STFS(R(30) + 44, 0);
        R(3) = R(30) + 1408;
        R(4) = D_8076F520;
        R(5) = D_8076F390;
        gm_set_u32(R(30) + 48, R(6));
        R(6) = 12;
        R(7) = 150;
        gm_set_u32(R(30) + 52, R(0));
        BL(0x808885E0u, __construct_array_802DC9A0);
    }
    R(3) = R(31);
}

/* 0x80888600: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x80976810) (by use) */
static void objs_stateIf6810_dtor(GM_CTX) {
    I2_FN(0x80888600u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    R(5) = 12;
    R(4) = D_8076F390;
    R(6) = 150;
    R(3) = R(3) + 1408;
    BL(0x8088863Cu, __destroy_arr_802DCA98);
    if (CMPS(R(30), 0) != 0) {
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x80888654u, hle___dt__Q23m3d9scnLeaf_cFv);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80888664u, __dl__FPv_802B9280);
    }
    R(3) = R(30);
}

/* 0x80888680: daObjSparks_c::create (vtable 0x80976590 + 0x8) */
static void objs_create(GM_CTX) {
    I2_FN(0x80888680u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, OBJS_PROFILE);
    NV_R(30, OBJS_RO_A580);
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + FB_PARAM);
    R(0) = R(0) & 0xFu;
    gm_set_u32(R(3) + 4856, R(0));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = 580;
    BL(0x808886D4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = R(31) + 16;
    R(3) = gm_u32(R(3) - 24520);
    R(4) = R(31) + 40;
    R(3) = R(3) + 4;
    BL(0x808886ECu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = R(31) + 56;
    BL(0x808886FCu, hle_GetResTex__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 8;
    R(7) = R(29) + 1316;
    R(5) = -1;
    R(6) = 127;
    BL(0x80888718u, hle_fn_80008440);
    R(3) = R(29) + 1316;
    BL(0x80888720u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(0) = gm_u32(R(29) + 4856);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    int skip_34 = 0;
    int skip_35 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPU(R(0), 0x2u) == 0) {
            skip_34 = 1;
        }
        if (!skip_34) {
            LFS(1, R(30) + 16);
            R(0) = 150;
            LFS(0, R(30) + 20);
            st16(base, (R(29) + 4860), R(0));
            STFS(R(29) + 4864, 1);
            STFS(R(29) + 4868, 0);
            skip_35 = 1;
        }
    }
    if (!skip_35) {
        if (!skip_34) {
            LFS(0, R(30) + 20);
            R(0) = 80;
            st16(base, (R(29) + 4860), R(0));
            STFS(R(29) + 4864, 0);
            STFS(R(29) + 4868, 0);
            skip_35 = 1;
        }
        if (!skip_35) {
            LFS(1, R(30) + 20);
            R(0) = 20;
            LFS(0, R(30) + 24);
            st16(base, (R(29) + 4860), R(0));
            STFS(R(29) + 4864, 1);
            STFS(R(29) + 4868, 0);
        }
    }
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ctx->lr = 0x80888794u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x808887C0: daObjSparks_c::execute (vtable 0x80976590 + 0x20) */
static void objs_execute(GM_CTX) {
    I2_FN(0x808887C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 176;
    R(0) = (int16_t)ld16(base, (R(3) + 4860));
    NV_R(28, OBJS_RO_A580);
    R(5) = 0x80430000u;
    R(4) = 0x80430000u;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 150);
    NV_R(20, gm_u32(SCSTAGE_P));
    NV_R(17, R(3));
    NV_R(19, gm_u32(DBGPARAMETER_C_MS_INSTANCE_P));
    NV_R(29, 150);
    LFS(31, R(28) + 28);
    if (CR_BIT(ctx, 0)) {
        NV_R(29, R(0));
    }
    LFS(0, R(28) + 80);
    NV_R(25, R(17));
    { uint32_t ea_ = sp + 96; st64(base, ea_, FU(0)); }
    NV_R(24, R(17));
    LFS(0, R(28) + 0);
    NV_R(23, R(17));
    LFS(18, R(28) + 36);
    NV_R(22, R(3) + 2756);
    LFS(19, R(28) + 44);
    NV_R(27, sp + 10);
    LFS(24, R(28) + 68);
    NV_R(26, sp + 8);
    LFS(25, R(28) + 64);
    NV_R(18, 0);
    LFS(22, R(28) + 60);
    NV_R(30, 0x55550000u);
    LFS(23, R(28) + 56);
    NV_R(31, 0x43300000u);
    LFS(20, R(28) + 52);
    LFS(21, R(28) + 48);
    LFS(26, R(28) + 72);
    LFS(27, R(28) + 76);
    { uint32_t ea_ = (R(28) + 88); FU(28) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 104; st64(base, ea_, FU(0)); }
    LFS(29, R(28) + 24);
    LFS(17, R(28) + 32);
    for (;;) {
        cr_cmp_s(ctx, 0, (int32_t)R(18), (int32_t)R(29));
        int skip_40 = 0;
        if (!CR_BIT(ctx, 0)) {
            STFS(R(25) + 1556, 17);
            skip_40 = 1;
        }
        if (!skip_40) {
            NV_R(21, R(17) + R(18));
            R(0) = gm_u8(R(21) + 1404);
            R(0) = (int8_t)R(0);
            CR0(ctx, R(0));
            int skip_38 = 0;
            if (!CR_BIT(ctx, 2)) {
                if (CMPS(R(0), 1) == 0) {
                    skip_38 = 1;
                }
                if (!skip_38) {
                    skip_40 = 1;
                }
            }
            if (!skip_40) {
                if (!skip_38) {
                    LFS(1, R(28) + 40);
                    BL(0x80888934u, hle_fn_800B2F10);
                    FS(30, F(18) + F(1));
                    LFS(1, R(28) + 16);
                    BL(0x80888940u, hle_fn_800B2F10);
                    FS(14, F(19) + F(1));
                    LFS(1, R(28) + 0);
                    BL(0x8088894Cu, hle_fn_800B2F10);
                    STFS(R(25) + 1556, 1);
                    FS(0, F(14) * F(30));
                    STFS(R(25) + 2156, 0);
                    R(0) = gm_u8(R(20) + 4620);
                    cr_cmp_u(ctx, 0, R(0), 0x1u);
                    int skip_36 = 0;
                    if (!CR_BIT(ctx, 2)) {
                        skip_36 = 1;
                    }
                    int skip_37 = 0;
                    if (!skip_36) {
                        R(0) = gm_u8(R(20) + 4621);
                        if (CMPU(R(0), 0x17u) != 0) {
                            skip_36 = 1;
                        }
                        if (!skip_36) {
                            R(0) = gm_u8(R(20) + 4622);
                            if (CMPS(R(0), 0) != 0) {
                                skip_36 = 1;
                            }
                            if (!skip_36) {
                                R(0) = R(30) + 21846;
                                R(3) = (((int64_t)(int32_t)R(0) * (int32_t)R(18)) >> 32);
                                R(0) = rotl32(R(3), 1) & 0x1u;
                                R(0) = R(3) + R(0);
                                R(0) = ((int32_t)R(0) * 3);
                                R(0) = R(18) - R(0);
                                CR0(ctx, R(0));
                                if (CR_BIT(ctx, 2)) {
                                    LFS(14, R(19) + 68);
                                    LFS(15, R(19) + 60);
                                    LFS(1, R(28) + 0);
                                    BL(0x808889A8u, hle_fn_800B2F10);
                                    FS(2, F(14) * F(1));
                                    LFS(1, R(28) + 0);
                                    FS(0, F(31) + F(15));
                                    FS(2, F(2) - F(31));
                                    FS(14, F(0) - F(2));
                                    BL(0x808889C0u, hle_fn_800B2F10);
                                    FS(0, F(20) * F(1));
                                    FS(0, F(21) + F(0));
                                    STFS(R(24) + 2756, 0);
                                    STFS(R(24) + 2760, 14);
                                    STFS(R(24) + 2764, 30);
                                    skip_37 = 1;
                                }
                                if (!skip_37) {
                                    if (CMPS(R(0), 1) == 0) {
                                        LFS(14, R(19) + 68);
                                        LFS(15, R(19) + 60);
                                        LFS(1, R(28) + 0);
                                        BL(0x808889F0u, hle_fn_800B2F10);
                                        FS(2, F(14) * F(1));
                                        LFS(1, R(28) + 0);
                                        FS(0, F(31) + F(15));
                                        FS(2, F(2) - F(31));
                                        FS(14, F(0) - F(2));
                                        BL(0x80888A08u, hle_fn_800B2F10);
                                        FS(0, F(22) * F(1));
                                        FS(0, F(23) + F(0));
                                        STFS(R(24) + 2756, 0);
                                        STFS(R(24) + 2760, 14);
                                        STFS(R(24) + 2764, 30);
                                        skip_37 = 1;
                                    }
                                    if (!skip_37) {
                                        LFS(14, R(19) + 68);
                                        LFS(15, R(19) + 60);
                                        LFS(1, R(28) + 0);
                                        BL(0x80888A30u, hle_fn_800B2F10);
                                        FS(2, F(14) * F(1));
                                        LFS(1, R(28) + 0);
                                        FS(0, F(31) + F(15));
                                        FS(2, F(2) - F(31));
                                        FS(14, F(0) - F(2));
                                        BL(0x80888A48u, hle_fn_800B2F10);
                                        FS(0, F(24) * F(1));
                                        FS(0, F(25) + F(0));
                                        STFS(R(24) + 2756, 0);
                                        STFS(R(24) + 2760, 14);
                                        STFS(R(24) + 2764, 30);
                                        skip_37 = 1;
                                    }
                                }
                            }
                        }
                    }
                    if (!skip_37) {
                        LFS(14, R(19) + 68);
                        LFS(16, R(19) + 60);
                        LFS(1, R(28) + 0);
                        BL(0x80888A70u, hle_fn_800B2F10);
                        FS(2, F(14) * F(1));
                        LFS(15, R(19) + 64);
                        FS(0, F(31) + F(16));
                        LFS(14, R(19) + 56);
                        LFS(1, R(28) + 0);
                        FS(2, F(2) - F(31));
                        FS(16, F(0) - F(2));
                        BL(0x80888A90u, hle_fn_800B2F10);
                        FS(1, F(15) * F(1));
                        FS(0, F(14) - F(31));
                        FS(1, F(31) + F(1));
                        FS(0, F(0) + F(1));
                        STFS(R(24) + 2756, 0);
                        STFS(R(24) + 2760, 16);
                        STFS(R(24) + 2764, 30);
                    }
                    R(4) = gm_u8(R(21) + 1404);
                    R(3) = 0x10000u;
                    R(0) = R(4) + 1;
                    gm_set_u8(R(21) + 1404, (uint8_t)R(0));
                    BL(0x80888AC0u, hle_rndInt__8dGameComFUl);
                    st16(base, (R(23) + 4556), R(3));
                    skip_40 = 1;
                }
                if (!skip_40) {
                    NV_R(21, (int16_t)ld16(base, (R(23) + 4556)));
                    st16(base, sp + 10, R(21));
                    { uint32_t ea_ = (R(27) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
                    FS(1, F(26) * F(0));
                    BL(0x80888ADCu, hle_SinFIdx__Q24nw4r4mathFf);
                    LFS(2, R(25) + 2156);
                    gm_set_u32(sp + 80, R(31));
                    FS(0, F(27) * F(2));
                    FS(14, F(1) * F(2));
                    FU(0) = fctiw_bits(F(0), 1);
                    { uint32_t ea_ = sp + 72; st64(base, ea_, FU(0)); }
                    R(0) = gm_u32(sp + 76);
                    R(0) = R(21) + R(0);
                    st16(base, (R(23) + 4556), R(0));
                    R(0) = (int16_t)R(0);
                    R(0) = R(0) ^ 0x80000000u;
                    gm_set_u32(sp + 84, R(0));
                    { uint32_t ea_ = sp + 80; FU(0) = ld64(base, ea_); }
                    FS(1, F(0) - F(28));
                    { uint32_t ea_ = sp + 96; FU(0) = ld64(base, ea_); }
                    FS(0, F(0) * F(1));
                    FU(0) = fctiw_bits(F(0), 1);
                    { uint32_t ea_ = sp + 88; st64(base, ea_, FU(0)); }
                    R(0) = gm_u32(sp + 92);
                    st16(base, sp + 8, R(0));
                    { uint32_t ea_ = (R(26) + 0); psq_l(ctx, base, 0, ea_, 1, 3); }
                    FS(1, F(26) * F(0));
                    BL(0x80888B38u, hle_SinFIdx__Q24nw4r4mathFf);
                    { uint32_t ea_ = sp + 104; FU(0) = ld64(base, ea_); }
                    FS(1, F(0) + F(1));
                    LFS(0, R(17) + 4864);
                    FS(0, F(0) * F(1));
                    STFS(R(25) + 1556, 0);
                    LFS(2, R(25) + 2156);
                    LFS(0, R(17) + 4868);
                    LFS(1, R(22) + 0);
                    FS(0, F(0) * F(2));
                    LFS(3, R(22) + 4);
                    R(0) = gm_u8(R(20) + 4620);
                    FS(1, F(1) + F(14));
                    LFS(2, R(22) + 8);
                    FS(0, F(3) + F(0));
                    cr_cmp_u(ctx, 0, R(0), 0x1u);
                    STFS(sp + 20, 2);
                    STFS(sp + 12, 1);
                    STFS(sp + 16, 0);
                    int skip_39 = 0;
                    if (CR_BIT(ctx, 2)) {
                        R(0) = gm_u8(R(20) + 4621);
                        if (CMPU(R(0), 0x17u) == 0) {
                            R(0) = gm_u8(R(20) + 4622);
                            if (CMPS(R(0), 0) == 0) {
                                skip_39 = 1;
                            }
                        }
                    }
                    if (!skip_39) {
                        LFS(2, R(19) + 56);
                        LFS(1, sp + 12);
                        FS(0, F(2) - F(31));
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (CR_BIT(ctx, 0)) {
                            FS(0, F(29) * F(31));
                            LFS(2, R(19) + 64);
                            FS(0, F(0) + F(2));
                            FS(0, F(1) + F(0));
                            STFS(sp + 12, 0);
                            skip_39 = 1;
                        }
                        if (!skip_39) {
                            LFS(3, R(19) + 64);
                            FS(0, F(2) + F(3));
                            FS(0, F(31) + F(0));
                            cr_fcmp(ctx, 0, F(1), F(0));
                            if (CR_BIT(ctx, 1)) {
                                FS(0, F(29) * F(31));
                                FS(0, F(0) + F(3));
                                FS(0, F(1) - F(0));
                                STFS(sp + 12, 0);
                            }
                        }
                    }
                    LFS(2, R(19) + 68);
                    LFS(3, R(19) + 60);
                    LFS(1, sp + 16);
                    FS(0, F(3) - F(2));
                    FS(0, F(0) - F(31));
                    cr_fcmp(ctx, 0, F(1), F(0));
                    if (CR_BIT(ctx, 0)) {
                        FS(0, F(29) * F(31));
                        FS(0, F(0) + F(2));
                        FS(0, F(1) + F(0));
                        STFS(sp + 16, 0);
                    } else {
                        FS(0, F(31) + F(3));
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (CR_BIT(ctx, 1)) {
                            FS(0, F(29) * F(31));
                            FS(0, F(0) + F(2));
                            FS(0, F(1) - F(0));
                            STFS(sp + 16, 0);
                        }
                    }
                    LFS(0, sp + 12);
                    STFS(R(24) + 2756, 0);
                    LFS(0, sp + 16);
                    STFS(R(24) + 2760, 0);
                    LFS(0, sp + 20);
                    STFS(R(24) + 2764, 0);
                }
            }
        }
        NV_R(18, R(18) + 1);
        NV_R(24, R(24) + 12);
        cr_cmp_s(ctx, 0, (int32_t)R(18), 150);
        NV_R(23, R(23) + 2);
        NV_R(22, R(22) + 12);
        NV_R(25, R(25) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    LFS(1, R(28) + 32);
    R(3) = R(17) + 124;
    LFS(3, R(28) + 84);
    FU(2) = FU(1);
    STFS(R(17) + AC_POS_X, 1);
    STFS(R(17) + AC_POS_Y, 1);
    STFS(R(17) + AC_POS_Z, 3);
    BL(0x80888C8Cu, PSMTXTrans_801C0BD0);
    LFS(1, R(28) + 0);
    R(3) = sp + 24;
    FU(2) = FU(1);
    FU(3) = FU(1);
    BL(0x80888CA0u, PSMTXScale_801C0C60);
    R(3) = R(17) + 124;
    R(4) = sp + 24;
    R(5) = R(3);
    BL(0x80888CB0u, PSMTXConcat_801C0540);
    R(3) = R(17) + 1348;
    R(4) = R(17) + 124;
    BL(0x80888CBCu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(4) = 255;
    R(0) = 0;
    gm_set_u8(R(17) + 1396, (uint8_t)R(4));
    R(3) = 1;
    gm_set_u8(R(17) + 1397, (uint8_t)R(4));
    gm_set_u8(R(17) + 1398, (uint8_t)R(0));
    gm_set_u8(R(17) + 1399, (uint8_t)R(4));
    gm_set_u8(R(17) + 1400, (uint8_t)R(4));
    gm_set_u8(R(17) + 1401, (uint8_t)R(0));
    gm_set_u8(R(17) + 1402, (uint8_t)R(0));
    gm_set_u8(R(17) + 1403, (uint8_t)R(4));
    { uint32_t ea_ = (uint32_t)sp + 456; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 448; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 440; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 432; ctx->f[30].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 424; psq_l(ctx, base, 29, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 416; ctx->f[29].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 408; psq_l(ctx, base, 28, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 400; ctx->f[28].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 392; psq_l(ctx, base, 27, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 384; ctx->f[27].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 376; psq_l(ctx, base, 26, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 368; ctx->f[26].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 360; psq_l(ctx, base, 25, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 352; ctx->f[25].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 344; psq_l(ctx, base, 24, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 336; ctx->f[24].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 328; psq_l(ctx, base, 23, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 320; ctx->f[23].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 312; psq_l(ctx, base, 22, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 304; ctx->f[22].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 296; psq_l(ctx, base, 21, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 288; ctx->f[21].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 280; psq_l(ctx, base, 20, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 272; ctx->f[20].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 264; psq_l(ctx, base, 19, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 256; ctx->f[19].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 248; psq_l(ctx, base, 18, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 240; ctx->f[18].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 232; psq_l(ctx, base, 17, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 224; ctx->f[17].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 216; psq_l(ctx, base, 16, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 208; ctx->f[16].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 200; psq_l(ctx, base, 15, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 192; ctx->f[15].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 184; psq_l(ctx, base, 14, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 176; ctx->f[14].u = ld64(base, ea_); }
    R(11) = sp + 176;
}

/* 0x80888D90: daObjSparks_c::draw (vtable 0x80976590 + 0x2C) */
static void objs_draw(GM_CTX) {
    I2_FN(0x80888D90u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80888DACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80888DC0: daObjSparks_c::doDelete (vtable 0x80976590 + 0x14) */
static void objs_doDelete(GM_CTX) {
    I2_FN(0x80888DC0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80888DD8u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 1336);
    if (CMPU(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80888DF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80888E10: a tail call to fn_800086C0 (no StateID or vtable here refers to it) (by use) */
static void objs_thunk_88e10(GM_CTX) {
    hle_fn_800086C0(ctx, base); return;
}

/* 0x80888E20: a tail call to fn_800086C0 (no StateID or vtable here refers to it) (by use) */
static void objs_thunk_88e20(GM_CTX) {
    hle_fn_800086C0(ctx, base); return;
}

/* 0x80888E30: daObjSparks_c::dtor (vtable 0x80976590 + 0x48) */
static void objs_dtor(GM_CTX) {
    I2_FN(0x80888E30u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x544u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31) + 1408;
        R(4) = D_8076F390;
        R(5) = 12;
        R(6) = 150;
        BL(0x80888E78u, __destroy_arr_802DCA98);
        if (CMPS(R(31), 0) != 0) {
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x80888E90u, hle___dt__Q23m3d9scnLeaf_cFv);
            }
        }
    }
    R(3) = R(29) + 1316;
    R(4) = -1;
    BL(0x80888E9Cu, __dt__16dHeapAllocator_cFv_80069060);
    R(3) = R(29);
    R(4) = 0;
    BL(0x80888EA8u, hle___dt__5dEn_cFv);
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x80888EB8u, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80888EE0: the profile's build (OBJ_SPIN_ASHIBA): new daObjSpinAshiba_c, its constructor inlined (the vtable 0x809768E8) */
static void osa_build(GM_CTX) {
    I2_FN(0x80888EE0u);
    R(3) = 1456;
    BL(0x80888EF8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80888F08u, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 992;
        R(4) = D_80307B48;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x80888F1Cu, hle___ct__9dBg_ctr_cFv);
        R(3) = R(31) + 1220;
        R(4) = OSA_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x80888F30u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1248, R(0));
        R(3) = R(31) + 1252;
        R(4) = D_80169CD0;
        R(5) = D_80169D20;
        R(6) = 64;
        R(7) = 3;
        BL(0x80888F58u, __construct_array_802DC9A0);
    }
    R(3) = R(31);
}

/* 0x80888F70: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, fn_800BC5D0, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void osa_createModel_8f70(GM_CTX) {
    I2_FN(0x80888F70u);
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    FU(31) = FU(1);
    NV_R(31, R(3));
    R(3) = R(3) + 1220;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80888FACu, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    R(5) = OSA_DATA_68B8;
    R(4) = OSA_DATA_68D4;
    R(3) = R(3) + 4;
    BL(0x80888FCCu, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(4) = 0x80940000u;
    FU(1) = FU(31);
    gm_set_u32(R(31) + 1248, R(3));
    LFS(2, F_1_A5F0);
    R(3) = R(31) + 1252;
    R(4) = R(31) + 1220;
    R(5) = R(31) + 1248;
    R(6) = OSA_RO_A5E0;
    BL(0x80888FF4u, fn_800BC5D0);
    R(3) = R(31) + 1220;
    BL(0x80888FFCu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80889020: not read further (by use): no calls */
static void osa_89020(GM_CTX) {
    R(4) = OSA_RO_A5E0;
    LFS(0, R(4) + 20);
    LFS(1, R(4) + 24);
    LFS(2, R(4) + 28);
    LFS(3, R(4) + 32);
    STFS(R(3) + 800, 0);
    STFS(R(3) + 804, 1);
    STFS(R(3) + 792, 2);
    STFS(R(3) + 796, 3);
}

/* 0x80889050: daObjSpinAshiba_c::draw (vtable 0x809768E8 + 0x2C) */
static void osa_draw(GM_CTX) {
    I2_FN(0x80889050u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = sp + 8;
    R(4) = R(31);
    BL(0x80889070u, hle_Actor_GetVec3WithValuesAdded);
    LFS(1, sp + 8);
    R(3) = R(31) + 124;
    LFS(2, sp + 12);
    LFS(3, sp + 16);
    BL(0x80889084u, PSMTXTrans_801C0BD0);
    R(4) = 0x80940000u;
    R(3) = R(31) + 1252;
    LFS(1, F_0_A604);
    R(4) = R(31) + 124;
    BL(0x80889098u, drawWithMatrix__21SomethingAboutShroomsFfP4mMtx_800BC6B0);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x808890B0: not read further (by use): calls osa_createModel_8f70, osa_89020, fn_80045F40; fields + 4 */
static void osa_890b0(GM_CTX) {
    I2_FN(0x808890B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x43300000u);
    NV_R(30, OSA_RO_A5E0);
    { uint32_t ea_ = (R(30) + 48); FU(1) = ld64(base, ea_); }
    NV_R(28, R(3));
    LFS(2, R(30) + 40);
    R(4) = gm_u32(R(3) + 4);
    gm_set_u32(sp + 24, R(31));
    R(0) = rotl32(R(4), 3) & 0x78u;
    NV_R(29, R(4) & 0xFu);
    gm_set_u32(sp + 28, R(0));
    { uint32_t ea_ = sp + 24; FU(0) = ld64(base, ea_); }
    STFS(R(3) + 180, 2);
    FS(1, F(0) - F(1));
    BL(0x80889108u, hle_fn_2_11B7C0);
    R(3) = R(28);
    BL(0x80889110u, hle_fn_2_11B870);
    R(3) = R(29) + 2;
    LFS(3, R(30) + 24);
    R(0) = rotl32(R(3), 3) & 0xFFFFFFF8u;
    gm_set_u32(sp + 36, R(0));
    R(0) = rotl32(R(3), 4) & 0xFFFFFFF0u;
    LFS(2, R(30) + 36);
    gm_set_u32(sp + 32, R(31));
    R(3) = R(28);
    { uint32_t ea_ = (R(30) + 48); FU(5) = ld64(base, ea_); }
    R(4) = sp + 16;
    { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
    R(5) = sp + 8;
    gm_set_u32(sp + 44, R(0));
    FS(4, F(0) - F(5));
    LFS(0, R(30) + 44);
    gm_set_u32(sp + 40, R(31));
    { uint32_t ea_ = sp + 40; FU(1) = ld64(base, ea_); }
    STFS(R(28) + 208, 4);
    FS(1, F(1) - F(5));
    STFS(R(28) + 212, 3);
    STFS(R(28) + 216, 2);
    STFS(sp + 16, 2);
    STFS(sp + 20, 2);
    STFS(sp + 8, 1);
    STFS(sp + 12, 0);
    BL(0x80889178u, fn_80045F40);
    NV_R(31, gm_u32(sp + 60));
    R(3) = 1;
}

/* 0x808891A0: daObjSpinAshiba_c::dtor (vtable 0x809768E8 + 0x48) */
static void osa_dtor(GM_CTX) {
    I2_FN(0x808891A0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(30);
        return;
    }
    { uint32_t a_ = R(3); R(3) = a_ + 0x4E4u; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 64;
        R(4) = D_80169D20;
        R(6) = 3;
        BL(0x808891E0u, __destroy_arr_802DCA98);
    }
    R(3) = R(30) + 1220;
    R(4) = -1;
    BL(0x808891ECu, __dt__16dHeapAllocator_cFv_80069060);
    if (CMPS(R(30), 0) != 0) {
        R(3) = R(30) + 992;
        R(4) = -1;
        BL(0x80889200u, hle___dt__9dBg_ctr_cFv);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x80889214u, __dt__13dActorState_cFv_800671B0);
        }
    }
    if (CMPS(R(31), 0) > 0) {
        R(3) = R(30);
        BL(0x80889224u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x80889240: the profile's build (OBJ_SPIN_CHILD): new daObjSpinChild_c, its constructor inlined (the vtable 0x809769E4) */
static void osc_build(GM_CTX) {
    I2_FN(0x80889240u);
    R(3) = 18968;
    BL(0x8088925Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8088926Cu, __ct__13dActorState_cFv_80066FC0);
        R(3) = R(31) + 992;
        R(4) = D_80307B48;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x80889280u, hle___ct__9dBg_ctr_cFv);
        NV_R(30, R(31) + 1220);
        R(3) = OSC_VTABLE;
        gm_set_u32(R(31) + 96, R(3));
        R(3) = R(30);
        BL(0x80889298u, __ct__16dHeapAllocator_cFv_80069020);
        R(3) = R(30) + 28;
        R(6) = 8848;
        R(4) = FN_OMOG_85210;
        R(5) = FN_OMOG_85380;
        R(7) = 2;
        BL(0x808892B8u, __construct_array_802DC9A0);
    }
    R(3) = R(31);
}

/* 0x808892E0: not read further (by use): no calls */
static void osc_892e0(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(5) = OSC_RO_A628;
    int skip_41 = 0;
    int skip_42 = 0;
    int skip_43 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPU(R(4), 0x1u) == 0) {
            skip_41 = 1;
        }
        if (!skip_41) {
            if (CMPU(R(4), 0x2u) == 0) {
                skip_42 = 1;
            }
            if (!skip_42) skip_43 = 1;
        }
    }
    if (!skip_43) {
        if (!skip_42) {
            if (!skip_41) {
                LFS(0, R(5) + 0);
                LFS(1, R(5) + 4);
                LFS(2, R(5) + 8);
                LFS(3, R(5) + 12);
                STFS(R(3) + 800, 0);
                STFS(R(3) + 804, 1);
                STFS(R(3) + 792, 2);
                STFS(R(3) + 796, 3);
                return;
            }
            LFS(0, R(5) + 16);
            LFS(1, R(5) + 4);
            LFS(2, R(5) + 8);
            LFS(3, R(5) + 12);
            STFS(R(3) + 800, 0);
            STFS(R(3) + 804, 1);
            STFS(R(3) + 792, 2);
            STFS(R(3) + 796, 3);
            return;
        }
        LFS(0, R(5) + 20);
        LFS(1, R(5) + 24);
        LFS(2, R(5) + 12);
        LFS(3, R(5) + 8);
        STFS(R(3) + 800, 0);
        STFS(R(3) + 804, 1);
        STFS(R(3) + 792, 2);
        STFS(R(3) + 796, 3);
        return;
    }
    LFS(0, R(5) + 20);
    LFS(1, R(5) + 28);
    LFS(2, R(5) + 12);
    LFS(3, R(5) + 8);
    STFS(R(3) + 800, 0);
    STFS(R(3) + 804, 1);
    STFS(R(3) + 792, 2);
    STFS(R(3) + 796, 3);
}

/* 0x80889370: daObjSpinChild_c::draw (vtable 0x809769E4 + 0x2C) */
static void osc_draw(GM_CTX) {
    I2_FN(0x80889370u);
    LFS(2, R(3) + AC_POS_X);
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS_Z);
    STFS(R(3) + 18944, 2);
    STFS(R(3) + 18948, 1);
    STFS(R(3) + 18952, 0);
    R(3) = R(3) + 1220;
    BL(0x8088939Cu, fn_800BFD80);
    R(3) = 1;
}

/* 0x808893B0: not read further (by use): calls fn_800BFC60, fn_80045F40, osc_892e0; fields + 4 */
static void osc_893b0(GM_CTX) {
    I2_FN(0x808893B0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    R(0) = gm_u32(R(3) + FB_PARAM);
    NV_R(31, 0x80940000u);
    LFS(1, F_0_A648);
    NV_R(27, R(3));
    NV_R(30, R(0) & 0xFu);
    NV_R(29, rotl32(R(0), 28) & 0xFu);
    NV_R(28, rotl32(R(0), 8) & 0x3u);
    gm_set_u8(R(3) + 989, (uint8_t)R(28));
    R(4) = R(30) + 2;
    R(5) = R(29) + 2;
    R(6) = 0;
    R(7) = 4;
    R(3) = R(3) + 1220;
    BL(0x808893FCu, fn_800BFC60);
    R(0) = R(29) + 2;
    R(6) = 0x43300000u;
    R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
    gm_set_u32(sp + 36, R(0));
    R(3) = 0x80940000u;
    LFS(3, R(31) - 22968);
    gm_set_u32(sp + 32, R(6));
    R(0) = R(30) + 2;
    { uint32_t ea_ = (R(3) - 22960); FU(2) = ld64(base, ea_); }
    R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
    { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
    R(3) = R(27);
    gm_set_u32(sp + 28, R(0));
    R(4) = sp + 16;
    FS(0, F(0) - F(2));
    R(5) = sp + 8;
    gm_set_u32(sp + 24, R(6));
    { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
    FU(0) = FU(0) ^ 0x8000000000000000ull;
    STFS(sp + 16, 3);
    FS(1, F(1) - F(2));
    STFS(sp + 20, 3);
    STFS(sp + 8, 1);
    STFS(sp + 12, 0);
    BL(0x80889460u, fn_80045F40);
    R(3) = R(27);
    R(4) = R(28);
    BL(0x8088946Cu, hle_fn_2_11BB30);
    R(11) = sp + 64;
    R(3) = 1;
}

/* 0x80889490: daObjSpinChild_c::dtor (vtable 0x809769E4 + 0x48) */
static void osc_dtor(GM_CTX) {
    I2_FN(0x80889490u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(sp + 28));
        R(3) = R(29);
        return;
    }
    { uint32_t a_ = R(3); R(31) = a_ + 0x4C4u; ctx->xer_ca = R(31) < a_; }
    CR0(ctx, R(31));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31) + 28;
        R(4) = FN_OMOG_85380;
        R(5) = 8848;
        R(6) = 2;
        BL(0x808894D8u, __destroy_arr_802DCA98);
        R(3) = R(31);
        R(4) = -1;
        BL(0x808894E4u, __dt__16dHeapAllocator_cFv_80069060);
    }
    if (CMPS(R(29), 0) != 0) {
        R(3) = R(29) + 992;
        R(4) = -1;
        BL(0x808894F8u, hle___dt__9dBg_ctr_cFv);
        if (CMPS(R(29), 0) != 0) {
            R(3) = R(29);
            R(4) = 0;
            BL(0x8088950Cu, __dt__13dActorState_cFv_800671B0);
        }
    }
    if (CMPS(R(30), 0) > 0) {
        R(3) = R(29);
        BL(0x8088951Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    NV_R(31, gm_u32(sp + 28));
    R(3) = R(29);
}

/* 0x80889540: the profile's build (OBJ_SPIN_PARENT): new daObjSpinParent_c, its constructor inlined (the vtable 0x80976AF4) */
static void osp_build(GM_CTX) {
    I2_FN(0x80889540u);
    R(3) = 1088;
    BL(0x80889558u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80889568u, hle___ct__13dStageActor_cFv);
        R(3) = R(31) + 916;
        R(4) = OSP_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x8088957Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 944, R(0));
        R(3) = R(31) + 948;
        BL(0x8088958Cu, hle_fn_8016A2F0);
        R(3) = R(31) + 960;
        BL(0x80889594u, __ct__18StandOnTopColliderFv_800DB130);
    }
    R(3) = R(31);
}

/* 0x808895B0: not read further (by use): calls showFukidashi__8dGameComFii; fields + 2 */
static void osp_895b0(GM_CTX) {
    I2_FN(0x808895B0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 2);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(4);
        R(4) = 10;
        BL(0x808895DCu, hle_showFukidashi__8dGameComFii);
        R(0) = 1;
        gm_set_u8(R(31) + 2, (uint8_t)R(0));
    }
}

/* 0x80889600: not read further (by use): calls hideFukidashiTemporarily__8dGameComFiii; fields + 2 */
static void osp_89600(GM_CTX) {
    I2_FN(0x80889600u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 2);
    if (CMPS(R(0), 0) != 0) {
        R(3) = R(4);
        R(4) = 10;
        BL(0x8088962Cu, hle_hideFukidashiTemporarily__8dGameComFiii);
        R(0) = 0;
        gm_set_u8(R(31) + 2, (uint8_t)R(0));
    }
}

/* 0x80889650: not read further (by use): no calls */
static void osp_89650(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 0, (uint8_t)R(0));
    gm_set_u8(R(3) + 1, (uint8_t)R(0));
    gm_set_u8(R(3) + 2, (uint8_t)R(0));
    gm_set_u8(R(3) + 3, (uint8_t)R(0));
}

/* 0x80889670: not read further (by use): calls hideFukidashiForLevel__8dGameComFiii, osp_895b0, osp_89600; fields + 1, + 3 */
static void osp_89670(GM_CTX) {
    I2_FN(0x80889670u);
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
                R(4) = 10;
                R(5) = 0;
                BL(0x808896D4u, hle_hideFukidashiForLevel__8dGameComFiii);
                R(0) = 0;
                gm_set_u8(R(29) + 2, (uint8_t)R(0));
                return;
            }
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    int skip_44 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 0);
        if (CMPS(R(0), 0) != 0) {
            skip_44 = 1;
        }
        if (!skip_44) {
            R(3) = R(29);
            BL(0x80889700u, hle_fn_2_11BE00);
            skip_44 = 1;
        }
    }
    if (!skip_44) {
        R(0) = gm_u8(R(3) + 0);
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(29);
            R(5) = 60;
            BL(0x8088971Cu, hle_fn_2_11BE50);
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

/* 0x80889760: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, fn_8016A3A0, sub_80064BF0__Q23m3d5mdl_cFv, adjustFrmHeap__16dHeapAllocator_cFv (by use) */
static void osp_createModel_9760(GM_CTX) {
    I2_FN(0x80889760u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 916;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x80889794u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(31, 0x80970000u);
    R(5) = OSP_DATA_6ADC;
    R(4) = R(31) + 27372;
    R(3) = R(3) + 4;
    BL(0x808897B4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 944, R(3));
    R(3) = R(30) + 944;
    R(4) = R(31) + 27372;
    BL(0x808897C4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 948;
    R(4) = sp + 8;
    R(5) = R(30) + 916;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x808897E4u, hle_fn_8016A3A0);
    R(3) = R(30) + 948;
    BL(0x808897ECu, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 916;
    BL(0x808897F4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80889810: not read further (by use): calls testFlag__10daPlBase_cFi, fn_80128E60, abs_802DE514; fields + 172, + 976 */
static void osp_89810(GM_CTX) {
    I2_FN(0x80889810u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(22, gm_u32(R(3) + 976));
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
            { ctx->lr = 0x8088986Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            NV_R(24, gm_u8(R(3) + 0));
            NV_R(24, (int8_t)R(24));
            if (CMPU(R(24), 0x4u) < 0) {
                R(3) = R(27);
                R(4) = 50;
                BL(0x80889888u, hle_testFlag__10daPlBase_cFi);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = R(27);
                    R(4) = 69;
                    BL(0x8088989Cu, hle_testFlag__10daPlBase_cFi);
                    if (CMPS(R(3), 0) == 0) {
                        R(0) = gm_u32(R(30) + 0);
                        { uint32_t s_ = R(24) & 63; R(24) = s_ > 31 ? 0 : R(26) << s_; }
                        LFS(1, R(28) + AC_POS_X);
                        R(3) = R(27);
                        R(0) = R(0) | R(24);
                        gm_set_u32(R(30) + 0, R(0));
                        BL(0x808898C0u, hle_fn_80128E60);
                        R(3) = R(27);
                        R(4) = 43;
                        BL(0x808898CCu, hle_testFlag__10daPlBase_cFi);
                        if (CMPS(R(3), 0) != 0) {
                            NV_R(25, (int16_t)ld16(base, (R(27) + 9504)));
                            R(3) = (int16_t)R(23);
                            BL(0x808898E0u, abs_802DE514);
                            NV_R(27, R(3));
                            R(3) = R(25);
                            BL(0x808898ECu, abs_802DE514);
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

/* 0x80889940: not read further (by use): calls osp_89650 */
static void osp_89940(GM_CTX) {
    I2_FN(0x80889940u);
    NV_R(31, R(3) + 1056);
    NV_R(30, R(3) + 1072);
    for (;;) {
        R(3) = R(31);
        BL(0x80889964u, hle_fn_2_11BEA0);
        NV_R(31, R(31) + 4);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x80889990: not read further (by use): calls osp_89670 */
static void osp_89990(GM_CTX) {
    I2_FN(0x80889990u);
    NV_R(31, R(3) + 1056);
    NV_R(30, 0);
    NV_R(29, R(5));
    NV_R(28, R(4));
    for (;;) {
        R(3) = R(31);
        R(4) = R(30);
        R(5) = R(28) & 0x1u;
        R(6) = R(29) & 0x1u;
        BL(0x808899D0u, hle_fn_2_11BEC0);
        NV_R(30, R(30) + 1);
        NV_R(28, rotl32(R(28), 31) & 0x7FFFFFFFu);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 4);
        NV_R(29, rotl32(R(29), 31) & 0x7FFFFFFFu);
        NV_R(31, R(31) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
}

/* 0x80889A10: not read further (by use): calls osp_89600 */
static void osp_89a10(GM_CTX) {
    I2_FN(0x80889A10u);
    NV_R(31, R(3) + 1056);
    NV_R(30, 0);
    for (;;) {
        R(3) = R(31);
        R(4) = R(30);
        R(5) = 60;
        BL(0x80889A3Cu, hle_fn_2_11BE50);
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 4);
        if (CMPS(R(30), 4) >= 0) break;
        GM_LOOP();
    }
}

/* 0x80889A70: daObjSpinParent_c::create (vtable 0x80976AF4 + 0x8) */
static void osp_create(GM_CTX) {
    I2_FN(0x80889A70u);
    gptr sp = gm_frame_sp;
    NV_R(31, OSP_RO_A668);
    NV_R(30, R(3));
    LFS(0, R(31) + 8);
    STFS(R(3) + AC_POS_Z, 0);
    BL(0x80889A9Cu, hle_fn_2_11BFB0);
    LFS(0, R(31) + 12);
    R(8) = 0x80430000u;
    LFS(1, R(31) + 16);
    R(4) = R(30);
    LFS(3, R(31) + 20);
    R(3) = R(30) + 960;
    STFS(R(30) + AC_SCALE_X, 0);
    FU(2) = FU(1);
    FU(4) = FU(3);
    LFS(5, R(31) + 24);
    STFS(R(30) + AC_SCALE_Y, 0);
    R(5) = 0;
    R(6) = 1;
    STFS(R(30) + AC_SCALE_Z, 0);
    R(7) = 0;
    R(0) = gm_u8(D_80429D28);
    gm_set_u8(R(30) + 1034, (uint8_t)R(0));
    BL(0x80889AE4u, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    R(3) = R(30) + 960;
    BL(0x80889AECu, addToList__13BasicColliderFv_800DAE80);
    R(3) = R(30);
    BL(0x80889AF4u, hle_fn_2_11C190);
    R(5) = gm_u32(R(30) + FB_PARAM);
    R(4) = 0x43300000u;
    LFS(0, R(31) + 16);
    R(3) = 1;
    R(0) = R(5) & 0xFu;
    gm_set_u32(sp + 12, R(0));
    R(0) = rotl32(R(5), 4) & 0xFu;
    { uint32_t ea_ = (R(31) + 32); FU(3) = ld64(base, ea_); }
    gm_set_u32(sp + 8, R(4));
    LFS(1, R(31) + 20);
    { uint32_t ea_ = sp + 8; FU(2) = ld64(base, ea_); }
    STFS(R(30) + 1076, 0);
    FS(0, F(2) - F(3));
    gm_set_u8(R(30) + 1080, (uint8_t)R(0));
    FS(0, F(1) * F(0));
    STFS(R(30) + 1072, 0);
}

/* 0x80889B50: daObjSpinParent_c::execute (vtable 0x80976AF4 + 0x20) */
static void osp_execute(GM_CTX) {
    I2_FN(0x80889B50u);
    gptr sp = gm_frame_sp;
    R(0) = 0;
    R(4) = sp + 8;
    R(5) = sp + 16;
    R(6) = sp + 12;
    NV_R(30, OSP_RO_A668);
    NV_R(29, R(3));
    gm_set_u32(sp + 16, R(0));
    gm_set_u32(sp + 12, R(0));
    BL(0x80889B90u, hle_fn_2_11C060);
    R(4) = gm_u32(sp + 16);
    NV_R(31, R(3));
    R(5) = gm_u32(sp + 12);
    R(3) = R(29);
    BL(0x80889BA4u, hle_fn_2_11C1E0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 2);
    int skip_45 = 0;
    if (!CR_BIT(ctx, 2)) {
        skip_45 = 1;
    }
    int skip_46 = 0;
    if (!skip_45) {
        LFS(2, R(29) + 1076);
        LFS(1, R(30) + 12);
        LFS(0, R(29) + 1072);
        FS(1, F(2) + F(1));
        STFS(R(29) + 1076, 1);
        if (wm_fge(GM_PASS, 1, 0)) {
            STFS(R(29) + 1076, 0);
            skip_46 = 1;
        }
        if (!skip_46) {
            R(6) = (int16_t)ld16(base, sp + 8);
            R(5) = 0x80430000u;
            R(0) = (int16_t)ld16(base, (R(29) + AC_ANGLE_Y));
            R(3) = sp + 32;
            NV_R(30, gm_u32(R(29) + 0));
            R(4) = R(29) + AC_POS_X;
            R(0) = R(0) - R(6);
            st16(base, (R(29) + AC_ANGLE_Y), R(0));
            NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
            BL(0x80889BFCu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(31);
            R(5) = R(30);
            R(6) = sp + 32;
            R(4) = 700;
            R(7) = 0;
            BL(0x80889C14u, fn_80199390);
            skip_46 = 1;
        }
    }
    if (!skip_46) {
        LFS(2, R(29) + 1076);
        LFS(1, R(30) + 40);
        LFS(0, R(30) + 16);
        FS(1, F(2) + F(1));
        STFS(R(29) + 1076, 1);
        if (wm_fle(GM_PASS, 1, 0)) {
            STFS(R(29) + 1076, 0);
            skip_46 = 1;
        }
        if (!skip_46) {
            R(4) = (int16_t)ld16(base, (R(29) + AC_ANGLE_Y));
            R(5) = 0x80430000u;
            NV_R(30, gm_u32(R(29) + 0));
            R(3) = sp + 24;
            R(0) = R(4) - 819;
            st16(base, (R(29) + AC_ANGLE_Y), R(0));
            R(4) = R(29) + AC_POS_X;
            NV_R(31, gm_u32(DAUDIO_G_PSNDOBJMAP));
            BL(0x80889C64u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(31);
            R(5) = R(30);
            R(6) = sp + 24;
            R(4) = 701;
            R(7) = 0;
            BL(0x80889C7Cu, fn_80199390);
        }
    }
    R(12) = gm_u32(R(29) + 960);
    R(3) = R(29) + 960;
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80889C90u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 60));
    R(3) = 1;
}

/* 0x80889CB0: daObjSpinParent_c::draw (vtable 0x80976AF4 + 0x2C) */
static void osp_draw(GM_CTX) {
    I2_FN(0x80889CB0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(3, R(3) + AC_POS_Z);
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + AC_POS_X);
    R(3) = R(3) + 124;
    BL(0x80889CD8u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, (R(31) + AC_ANGLE_Y));
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80889CECu, hle_applyRotationY__4mMtxFPs);
    R(3) = R(31) + 948;
    R(4) = R(31) + 124;
    BL(0x80889CF8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 948;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x80889D04u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(12) = gm_u32(R(31) + 948);
    R(3) = R(31) + 948;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80889D18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x80889D30: daObjSpinParent_c::doDelete (vtable 0x80976AF4 + 0x14) */
static void osp_doDelete(GM_CTX) {
    I2_FN(0x80889D30u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80889D48u, hle_fn_2_11C260);
    R(3) = R(31) + 960;
    BL(0x80889D50u, fn_800DAED0);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x80889D70: daObjSpinParent_c::dtor (vtable 0x80976AF4 + 0x48) */
static void osp_dtor(GM_CTX) {
    I2_FN(0x80889D70u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x3C0u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80889DA4u, __dt__13BasicColliderFv_800DAE00);
        }
        R(3) = R(30) + 948;
        R(4) = -1;
        BL(0x80889DB0u, hle_fn_8016A340);
        R(3) = R(30) + 916;
        R(4) = -1;
        BL(0x80889DBCu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80889DC8u, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80889DD8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80889E00: the profile's build (OBJ_WENDY): new daObjWendy_c, its constructor inlined (the vtable 0x80976D40) */
static void ow_build(GM_CTX) {
    I2_FN(0x80889E00u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    R(3) = 0x20000u;
    R(3) = R(3) - 21296;
    BL(0x80889E20u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(11) = sp + 32;
        R(3) = R(30);
        return;
    }
    BL(0x80889E30u, __ct__13dActorState_cFv_80066FC0);
    NV_R(27, R(30) + 976);
    R(3) = OW_VTABLE;
    gm_set_u32(R(30) + 96, R(3));
    R(3) = R(27);
    BL(0x80889E48u, __ct__16dHeapAllocator_cFv_80069020);
    NV_R(31, 0);
    gm_set_u32(R(27) + 28, R(31));
    R(3) = R(27) + 32;
    BL(0x80889E58u, hle___ct__Q23m3d5mdl_cFv);
    R(3) = R(27) + 96;
    BL(0x80889E60u, hle___ct__Q23m3d5mdl_cFv);
    R(3) = R(27) + 172;
    NV_R(29, D_803295D8);
    gm_set_u32(R(27) + 160, R(29));
    gm_set_u32(R(27) + 164, R(31));
    gm_set_u32(R(27) + 168, R(31));
    BL(0x80889E7Cu, hle___ct__12mAllocator_cFv);
    R(3) = R(27) + 216;
    NV_R(28, D_80329578);
    gm_set_u32(R(27) + 160, R(28));
    gm_set_u32(R(27) + 200, R(31));
    gm_set_u32(R(27) + 204, R(29));
    gm_set_u32(R(27) + 208, R(31));
    gm_set_u32(R(27) + 212, R(31));
    BL(0x80889EA0u, hle___ct__12mAllocator_cFv);
    gm_set_u32(R(27) + 204, R(28));
    NV_R(26, R(30) + 1300);
    R(3) = R(26);
    gm_set_u32(R(27) + 244, R(31));
    BL(0x80889EB4u, __ct__16dHeapAllocator_cFv_80069020);
    R(3) = R(26) + 28;
    BL(0x80889EBCu, __ct__16dHeapAllocator_cFv_80069020);
    gm_set_u32(R(26) + 56, R(31));
    NV_R(27, R(26) + 64);
    R(3) = R(27);
    gm_set_u32(R(26) + 60, R(31));
    BL(0x80889ED0u, hle___ct__Q23m3d9scnLeaf_cFv);
    NV_R(29, 0x80770000u);
    R(3) = OW_DATA_0C38;
    NV_R(28, 0x80770000u);
    gm_set_u32(R(27) + 0, R(3));
    R(3) = R(27) + 72;
    R(4) = R(29) - 2784;
    R(5) = R(28) - 3184;
    R(6) = 12;
    R(7) = 4400;
    BL(0x80889EFCu, __construct_array_802DC9A0);
    R(3) = R(27) + 0x10000u;
    R(0) = -1;
    gm_set_u32(R(3) - 12664, R(0));
    NV_R(27, R(26) + 0x10000u);
    R(0) = 255;
    gm_set_u32(R(3) - 12660, R(0));
    NV_R(27, R(27) - 12580);
    R(3) = R(27);
    BL(0x80889F20u, hle___ct__Q23m3d9scnLeaf_cFv);
    R(3) = R(27) + 392;
    R(4) = OW_DATA_0C58;
    gm_set_u32(R(27) + 0, R(4));
    R(4) = R(29) - 2784;
    R(5) = R(28) - 3184;
    R(6) = 12;
    R(7) = 20;
    BL(0x80889F44u, __construct_array_802DC9A0);
    NV_R(28, 0x807B0000u);
    NV_R(29, 0x807B0000u);
    R(3) = R(27) + 752;
    R(6) = 4;
    R(4) = R(28) + 17376;
    R(5) = R(29) + 17184;
    R(7) = 20;
    BL(0x80889F64u, __construct_array_802DC9A0);
    R(3) = R(27) + 832;
    R(4) = R(28) + 17376;
    R(5) = R(29) + 17184;
    R(6) = 4;
    R(7) = 20;
    BL(0x80889F7Cu, __construct_array_802DC9A0);
    R(4) = R(26) + 0x10000u;
    R(3) = R(30) + 0x20000u;
    gm_set_u32(R(4) - 11520, R(31));
    R(3) = R(3) - 23396;
    gm_set_u32(R(4) - 11516, R(31));
    BL(0x80889F94u, __ct__16dHeapAllocator_cFv_80069020);
    R(4) = R(30) + 0x20000u;
    gm_set_u32(R(4) - 23368, R(31));
    R(0) = R(4) - 23360;
    R(4) = R(4) - 23364;
    if (CMPU(R(4), R(0)) < 0) {
        R(3) = R(30) + 0x20000u;
        R(3) = R(3) - 23360;
        R(0) = R(3) + 3;
        R(0) = R(0) - R(4);
        R(0) = rotl32(R(0), 30) & 0x3FFFFFFFu;
        ctx->ctr = R(0);
        if (CMPU(R(4), R(3)) < 0) {
            for (;;) {
                gm_set_u32(R(4) + 0, R(31));
                R(4) = R(4) + 4;
                ctx->ctr--;
                if (!(ctx->ctr != 0)) break;
                GM_LOOP();
            }
        }
    }
    R(3) = R(30) + 0x20000u;
    R(6) = 64;
    R(4) = D_80169CD0;
    R(7) = 2;
    R(5) = D_80169D20;
    R(3) = R(3) - 23360;
    BL(0x80889FFCu, __construct_array_802DC9A0);
    R(3) = R(30) + 0x20000u;
    R(6) = 44;
    R(4) = D_808606A0;
    R(7) = 2;
    R(5) = D_801676A0;
    R(3) = R(3) - 23232;
    BL(0x8088A020u, __construct_array_802DC9A0);
    R(3) = R(30) + 0x20000u;
    R(6) = 296;
    R(4) = D_807C95E0;
    R(7) = 6;
    R(5) = D_807C4890;
    R(3) = R(3) - 23136;
    BL(0x8088A044u, __construct_array_802DC9A0);
    R(3) = R(30) + 0x20000u;
    R(6) = 12;
    R(4) = D_8076F520;
    R(7) = 3;
    R(5) = D_8076F390;
    R(3) = R(3) - 21336;
    BL(0x8088A068u, __construct_array_802DC9A0);
    R(11) = sp + 32;
    R(3) = R(30);
}

/* 0x8088A090: daObjWendy_c::create (vtable 0x80976D40 + 0x8) */
static void ow_create(GM_CTX) {
    I2_FN(0x8088A090u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 96;
    NV_R(29, 0x80970000u);
    NV_R(27, OW_BSS_DF08);
    NV_R(30, R(29) + 27824);
    LFS(1, R(27) + 0);
    LFS(0, R(30) + 4);
    R(4) = R(27) + 0;
    LFS(3, R(4) + 8);
    NV_R(31, 0);
    FS(4, F(1) + F(0));
    LFS(2, R(30) + 12);
    LFS(1, R(4) + 4);
    NV_R(26, R(3));
    LFS(0, R(30) + 8);
    FS(2, F(3) + F(2));
    FS(0, F(1) + F(0));
    STFS(R(3) + AC_POS_X, 4);
    NV_R(28, OW_RO_A6A0);
    STFS(R(3) + AC_POS_Y, 0);
    STFS(R(3) + AC_POS_Z, 2);
    STFS(sp + 8, 4);
    LFS(31, R(30) + 16);
    STFS(sp + 12, 0);
    LFS(30, R(30) + 28);
    STFS(sp + 16, 2);
    gm_set_u32(R(27) + 12, R(31));
    BL(0x8088A124u, hle_fn_2_11CAE0);
    LFS(0, R(26) + AC_POS_X);
    R(3) = 0x80430000u;
    STFS(sp + 32, 0);
    R(4) = sp + 32;
    R(3) = gm_u32(R(3) - 24320);
    LFS(0, R(26) + AC_POS_Y);
    STFS(sp + 36, 0);
    LFS(0, R(26) + AC_POS_Z);
    STFS(sp + 40, 0);
    STFS(sp + 44, 31);
    STFS(sp + 48, 30);
    gm_set_u8(sp + 57, (uint8_t)R(31));
    gm_set_u8(sp + 56, (uint8_t)R(31));
    BL(0x8088A15Cu, fn_800EB5C0);
    R(4) = R(26) + 0x20000u;
    FU(1) = FU(31);
    gm_set_u32(R(4) - 23420, R(3));
    R(3) = R(26) + 1300;
    R(4) = R(26) + AC_POS_X;
    R(5) = 1;
    R(6) = 0;
    BL(0x8088A17Cu, fn_800EBBE0);
    LFS(5, R(30) + 20);
    FU(1) = FU(31);
    LFS(0, R(26) + AC_POS_Y);
    R(3) = R(26) + 976;
    LFS(4, R(26) + AC_POS_Z);
    FS(2, F(30) - F(5));
    LFS(3, R(26) + AC_POS_X);
    FS(0, F(0) - F(5));
    R(0) = gm_u32(R(29) + 27824);
    STFS(sp + 20, 3);
    R(4) = sp + 20;
    R(5) = R(0) & 0xFFu;
    R(6) = 1;
    STFS(sp + 24, 0);
    STFS(sp + 28, 4);
    BL(0x8088A1BCu, fn_800EAA00);
    LFS(1, R(30) + 24);
    R(3) = R(26) + 0x20000u;
    LFS(0, R(28) + 4);
    R(0) = 1;
    FS(2, F(1) - F(30));
    LFS(4, R(28) + 0);
    FS(1, F(30) + F(1));
    STFS(R(26) + 792, 31);
    FS(3, F(4) * F(31));
    FS(2, F(4) * F(2));
    STFS(R(26) + 800, 3);
    STFS(R(26) + 804, 2);
    STFS(R(26) + 796, 1);
    STFS(R(3) - 21360, 0);
    STFS(R(3) - 21356, 0);
    gm_set_u8(R(3) - 21300, (uint8_t)R(0));
    LFS(1, R(30) + 76);
    LFS(0, R(30) + 72);
    FS(30, F(1) * F(0));
    BL(0x8088A20Cu, hle_getDispCenterY__8dGameComFv);
    FS(31, F(30) + F(1));
    BL(0x8088A214u, hle_fn_800B30C0);
    R(6) = R(26) + 0x20000u;
    LFS(0, R(28) + 8);
    STFS(R(6) - 23412, 1);
    R(3) = R(26) + 916;
    R(4) = R(27) + 32;
    STFS(R(6) - 23408, 31);
    STFS(R(6) - 23404, 0);
    gm_set_u8(R(6) - 23142, (uint8_t)R(31));
    R(5) = gm_u8(R(30) + 113);
    R(0) = (uint32_t)-(int32_t)R(5);
    R(0) = R(0) | R(5);
    R(0) = rotl32(R(0), 1) & 0x1u;
    gm_set_u8(R(6) - 23141, (uint8_t)R(0));
    R(12) = gm_u32(R(26) + 916);
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8088A258u; ppc_call_indirect(ctx, base, ctx->ctr); }
    { uint32_t ea_ = (uint32_t)sp + 120; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = 1;
    { uint32_t ea_ = (uint32_t)sp + 112; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 104; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 96; ctx->f[30].u = ld64(base, ea_); }
    R(11) = sp + 96;
}

/* 0x8088A290: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc .. (by use) */
static void ow_createModel_a290(GM_CTX) {
    I2_FN(0x8088A290u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, OW_PROFILE);
    NV_R(28, R(3));
    R(3) = R(3) + 0x20000u;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    R(3) = R(3) - 23396;
    BL(0x8088A2D8u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    NV_R(30, 0x80430000u);
    R(5) = R(29) + 12;
    R(3) = gm_u32(D_8042A038);
    R(4) = R(29) + 40;
    R(3) = R(3) + 4;
    BL(0x8088A2F0u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(5) = R(28) + 0x20000u;
    R(4) = R(29) + 40;
    gm_set_u32(R(5) - 23368, R(3));
    R(3) = R(5);
    R(3) = R(3) - 23368;
    BL(0x8088A308u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    NV_R(31, R(3));
    gm_set_u32(sp + 20, R(3));
    R(3) = R(28) + 0x20000u;
    R(4) = sp + 20;
    R(5) = R(3);
    R(6) = 548;
    R(7) = 1;
    R(8) = 0;
    R(3) = R(3) - 23360;
    R(5) = R(5) - 23396;
    BL(0x8088A334u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 0x20000u;
    R(3) = R(3) - 23360;
    BL(0x8088A340u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(28) + 0x20000u;
    R(4) = R(29) + 40;
    R(3) = R(3) - 23368;
    BL(0x8088A350u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(28) + 0x20000u;
    R(6) = R(3);
    R(4) = sp + 16;
    gm_set_u32(sp + 16, R(31));
    R(5) = sp + 12;
    R(7) = 0;
    R(8) = 1;
    R(3) = R(3) - 23232;
    R(6) = R(6) - 23396;
    BL(0x8088A37Cu, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(3) = gm_u32(R(30) - 24520);
    R(5) = R(29) + 56;
    R(4) = R(29) + 84;
    R(3) = R(3) + 4;
    BL(0x8088A390u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(5) = R(28) + 0x20000u;
    R(4) = R(29) + 84;
    gm_set_u32(R(5) - 23364, R(3));
    R(3) = R(5);
    R(3) = R(3) - 23364;
    BL(0x8088A3A8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    R(4) = sp + 8;
    R(6) = 288;
    R(7) = 1;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 0x20000u;
    R(5) = R(3);
    R(8) = 0;
    R(3) = R(3) - 23296;
    R(5) = R(5) - 23396;
    BL(0x8088A3D4u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 0x20000u;
    R(3) = R(3) - 23296;
    BL(0x8088A3E0u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = sp + 24;
    R(4) = R(29) + 104;
    BL(0x8088A3ECu, hle_GetResMat__Q34nw4r3g3d6ResMdlCFPCc);
    R(4) = R(28) + 0x20000u;
    R(0) = gm_u32(R(3) + 12);
    R(3) = R(4);
    gm_set_u8(R(4) - 23143, (uint8_t)R(0));
    R(3) = R(3) - 23396;
    BL(0x8088A404u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x8088A430: daObjWendy_c::execute (vtable 0x80976D40 + 0x20) */
static void ow_execute(GM_CTX) {
    I2_FN(0x8088A430u);
    gptr sp = gm_frame_sp;
    NV_R(31, OW_RO_A6A0);
    NV_R(30, OW_PROFILE);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x8088A484u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 0x10000u;
    LFS(0, R(29) + AC_POS_Y);
    STFS(R(3) - 10364, 0);
    R(3) = R(29) + 1300;
    BL(0x8088A498u, fn_800ECAE0);
    NV_R(28, OW_DATA_6CB0);
    LFS(0, R(29) + AC_POS_Y);
    R(3) = OW_BSS_DF08;
    LFS(1, R(28) + 8);
    LFS(2, R(3) + 4);
    R(3) = R(29) + 976;
    LFS(3, R(28) + 20);
    FS(1, F(2) + F(1));
    LFS(31, R(28) + 16);
    FS(2, F(0) - F(3));
    FS(30, F(0) - F(1));
    STFS(R(29) + 1228, 2);
    FS(0, F(30) - F(3));
    STFS(R(29) + 1284, 0);
    BL(0x8088A4DCu, fn_800EAA70);
    LFS(0, R(28) + 24);
    R(3) = R(29) + 0x20000u;
    LFS(3, R(31) + 0);
    FU(1) = FU(31);
    FS(2, F(0) - F(30));
    STFS(R(29) + 792, 31);
    FS(4, F(3) * F(31));
    R(6) = 0x80430000u;
    FS(0, F(30) + F(0));
    FS(3, F(3) * F(2));
    STFS(R(29) + 800, 4);
    FU(2) = FU(30);
    R(5) = gm_u32(R(3) - 23420);
    R(4) = R(29) + AC_POS_X;
    STFS(R(29) + 804, 3);
    STFS(R(29) + 796, 0);
    R(3) = gm_u32(WATERENTRYMNG_P);
    BL(0x8088A524u, fn_800EBBA0);
    R(3) = R(29);
    BL(0x8088A52Cu, hle_fn_2_11D080);
    R(3) = 0x809A0000u;
    R(0) = gm_u32(OW_BSS_DF14);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_47 = 0;
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(0), 3) != 0) skip_47 = 1;
    }
    if (!skip_47) {
        R(0) = 0x43300000u;
        R(3) = OW_DATA_6CB0;
        gm_set_u32(sp + 72, R(0));
        R(0) = gm_u32(R(3) + 116);
        R(3) = R(29) + 0x20000u;
        { uint32_t ea_ = (R(31) + 24); FU(2) = ld64(base, ea_); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 76, R(0));
        LFS(0, R(31) + 12);
        { uint32_t ea_ = sp + 72; FU(1) = ld64(base, ea_); }
        FS(1, F(1) - F(2));
        FS(0, F(0) / F(1));
        STFS(R(3) - 21356, 0);
    }
    R(3) = R(29) + 0x20000u;
    LFS(2, R(31) + 16);
    LFS(1, R(3) - 21360);
    LFS(0, R(3) - 21356);
    FS(0, F(1) + F(0));
    STFS(R(3) - 21360, 0);
    cr_fcmp(ctx, 0, F(0), F(2));
    if (!CR_BIT(ctx, 1)) {
        LFS(2, R(31) + 4);
        cr_fcmp(ctx, 0, F(0), F(2));
        if (!CR_BIT(ctx, 0)) {
            FU(2) = FU(0);
        }
    }
    F(1) = frsp(F(2));
    LFS(0, R(31) + 4);
    R(3) = R(29) + 0x20000u;
    STFS(R(3) - 21360, 2);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 25088);
        NV_R(28, OW_DATA_6CB0);
        LFS(0, R(28) + 104);
        LFS(1, R(3) + 60);
        FS(30, F(1) + F(0));
        BL(0x8088A5ECu, hle_fn_800B30C0);
        LFS(2, R(28) + 108);
        R(9) = 0;
        LFS(0, R(31) + 8);
        R(0) = -32768;
        STFS(sp + 56, 1);
        R(3) = R(29) + 0x20000u;
        R(4) = R(30) + 108;
        R(6) = sp + 56;
        STFS(sp + 60, 30);
        R(7) = sp + 12;
        R(8) = sp + 44;
        R(5) = 0;
        STFS(sp + 64, 0);
        st16(base, sp + 12, R(9));
        st16(base, sp + 14, R(9));
        st16(base, sp + 16, R(0));
        STFS(sp + 44, 2);
        STFS(sp + 48, 2);
        STFS(sp + 52, 2);
        { uint32_t ea_ = R(3) - 21952; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 160);
        ctx->ctr = R(12);
        { ctx->lr = 0x8088A648u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(1, R(31) + 0);
        R(3) = R(29) + 0x20000u;
        LFS(0, R(31) + 16);
        R(4) = sp + 32;
        FS(1, F(1) * F(31));
        STFS(sp + 36, 0);
        R(5) = 0;
        R(6) = 3;
        STFS(sp + 32, 1);
        STFS(sp + 40, 0);
        { uint32_t ea_ = R(3) - 21952; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 116);
        ctx->ctr = R(12);
        { ctx->lr = 0x8088A680u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(29) + 0x20000u;
        LFS(0, R(28) + 100);
        R(12) = gm_u32(R(3) - 21952);
        R(4) = 3;
        LFS(1, R(3) - 21360);
        R(12) = gm_u32(R(12) + 44);
        FS(1, F(1) * F(0));
        ctx->ctr = R(12);
        R(3) = R(3) - 21952;
        { ctx->lr = 0x8088A6A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(29) + 0x20000u;
    LFS(0, R(31) + 4);
    LFS(1, R(3) - 21360);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(3) = 0x80430000u;
        R(4) = OW_DATA_6CB0;
        R(3) = gm_u32(R(3) - 25088);
        R(0) = gm_u8(R(4) + 112);
        gm_set_u8(sp + 8, (uint8_t)R(0));
        LFS(30, R(3) + 60);
        BL(0x8088A6DCu, hle_fn_800B30C0);
        LFS(0, R(31) + 20);
        R(3) = R(29) + 0x20000u;
        STFS(sp + 20, 1);
        R(4) = R(30) + 128;
        R(6) = sp + 20;
        R(5) = 0;
        STFS(sp + 24, 30);
        R(7) = 0;
        R(8) = 0;
        STFS(sp + 28, 0);
        { uint32_t ea_ = R(3) - 21656; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 160);
        ctx->ctr = R(12);
        { ctx->lr = 0x8088A714u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = R(29) + 0x20000u;
        R(3) = R(30) + 107;
        LFS(1, R(4) - 21360);
        R(4) = sp + 8;
        BL(0x8088A728u, hle_fn_2_11D000);
        R(0) = R(3);
        R(3) = R(29) + 0x20000u;
        { uint32_t ea_ = R(3) - 21656; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(7) = R(0) & 0xFFu;
        R(4) = 255;
        R(5) = 255;
        R(12) = gm_u32(R(12) + 88);
        R(6) = 255;
        R(8) = 3;
        ctx->ctr = R(12);
        { ctx->lr = 0x8088A754u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(29) + 0x20000u;
        R(3) = R(3) - 21656;
        BL(0x8088A760u, copyExEffectParam__Q23mEf8effect_cFv_8016CFD0);
    }
    R(5) = R(29) + 0x20000u;
    R(3) = 1;
    R(4) = gm_u32(R(5) - 23416);
    R(0) = R(4) + 1;
    gm_set_u32(R(5) - 23416, R(0));
}

/* 0x8088A7B0: not read further (by use): no calls; fields + 0 */
static void ow_8a7b0(GM_CTX) {
    GM_FRAME(32); GM_NV_KEEP;   /* (the PowerPC code makes its 32-byte frame after its first instructions: GM_FN made none - fix/stage6-regressions, tools/gm_check_frames.py) */
    gptr sp = gm_frame_sp;
    R(5) = 0x80940000u;
    LFS(0, F_0_A6A4);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = gm_u8(R(3) + 0);
        return;
    }
    R(5) = 0x80940000u;
    LFS(0, F_1_A6B0);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 1)) {
        R(3) = gm_u8(R(4) + 0);
        return;
    }
    R(5) = gm_u8(R(3) + 0);
    R(0) = 0x43300000u;
    R(4) = gm_u8(R(4) + 0);
    R(3) = 0x80940000u;
    gm_set_u32(sp + 8, R(0));
    R(0) = R(4) - R(5);
    { uint32_t ea_ = (R(3) - 22856); FU(2) = ld64(base, ea_); }
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(0));
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    FS(0, F(0) - F(2));
    FS(0, F(1) * F(0));
    FU(0) = fctiw_bits(F(0), 1);
    { uint32_t ea_ = sp + 16; st64(base, ea_, FU(0)); }
    R(0) = gm_u32(sp + 20);
    R(0) = R(5) + R(0);
    R(3) = R(0) & 0xFFu;
}

/* 0x8088A830: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFfff, calcWorld__Q23m3d5mdl_cFb, fn_800B30C0 ..; fields + 176 (by use) */
static void ow_calcModel_a830(GM_CTX) {
    I2_FN(0x8088A830u);
    gptr sp = gm_frame_sp;
    R(5) = R(3) + 0x20000u;
    NV_R(31, R(3));
    R(0) = gm_u8(R(5) - 23142);
    if (CMPS(R(0), 0) != 0) {
        LFS(0, R(5) - 23404);
        R(3) = sp + 28;
        LFS(1, R(5) - 23408);
        R(4) = 0;
        LFS(2, R(5) - 23412);
        R(5) = 1;
        STFS(sp + 28, 2);
        STFS(sp + 32, 1);
        STFS(sp + 36, 0);
        BL(0x8088A884u, hle_fn_80064AF0);
        LFS(1, sp + 28);
        R(3) = R(31) + 124;
        LFS(2, sp + 32);
        LFS(3, sp + 36);
        BL(0x8088A898u, PSMTXTrans_801C0BD0);
        R(3) = R(31) + 0x20000u;
        R(4) = R(31) + 124;
        R(3) = R(3) - 23360;
        BL(0x8088A8A8u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = 0x80940000u;
        LFS(1, F_1_A6B0);
        R(4) = OW_DATA_6CB0;
        R(3) = R(31) + 0x20000u;
        LFS(2, R(4) + 72);
        FU(3) = FU(1);
        R(3) = R(3) - 23360;
        BL(0x8088A8CCu, hle_setScale__Q23m3d5mdl_cFfff);
        R(3) = R(31) + 0x20000u;
        R(4) = 0;
        R(3) = R(3) - 23360;
        BL(0x8088A8DCu, hle_calcWorld__Q23m3d5mdl_cFb);
    }
    R(3) = R(31) + 0x20000u;
    R(0) = gm_u8(R(3) - 23141);
    if (CMPS(R(0), 0) != 0) {
        LFS(31, R(31) + AC_POS_Y);
        BL(0x8088A8F4u, hle_fn_800B30C0);
        R(3) = 0x80940000u;
        STFS(sp + 16, 1);
        LFS(0, F_M7000);
        R(3) = sp + 16;
        STFS(sp + 20, 31);
        R(4) = 0;
        R(5) = 1;
        STFS(sp + 24, 0);
        BL(0x8088A918u, hle_fn_80064AF0);
        LFS(1, sp + 16);
        R(3) = R(31) + 124;
        LFS(2, sp + 20);
        LFS(3, sp + 24);
        BL(0x8088A92Cu, PSMTXTrans_801C0BD0);
        R(3) = R(31) + 0x20000u;
        R(4) = R(31) + 124;
        R(3) = R(3) - 23296;
        BL(0x8088A93Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(4) = 0x80940000u;
        R(3) = R(31) + 0x20000u;
        LFS(1, F_1_A6B0);
        R(3) = R(3) - 23296;
        FU(2) = FU(1);
        FU(3) = FU(1);
        BL(0x8088A958u, hle_setScale__Q23m3d5mdl_cFfff);
        R(3) = R(31) + 0x20000u;
        R(4) = 0;
        R(3) = R(3) - 23296;
        BL(0x8088A968u, hle_calcWorld__Q23m3d5mdl_cFb);
        R(4) = R(31) + 0x20000u;
        R(3) = sp + 12;
        R(5) = gm_u8(R(4) - 23143);
        R(6) = 1;
        R(4) = R(4) - 23296;
        BL(0x8088A980u, hle_fn_8000D500);
        R(3) = R(31) + 0x20000u;
        R(4) = OW_DATA_6CB0;
        R(6) = sp + 8;
        R(0) = gm_u8(R(4) + 114);
        R(5) = 1;
        gm_set_u8(sp + 15, (uint8_t)R(0));
        R(7) = 0;
        R(0) = gm_u32(sp + 12);
        gm_set_u32(sp + 8, R(0));
        R(4) = gm_u8(R(3) - 23143);
        R(3) = R(3) - 23296;
        BL(0x8088A9B4u, hle_fn_801685E0);
    }
}

/* 0x8088A9D0: daObjWendy_c::draw (vtable 0x80976D40 + 0x2C) */
static void ow_draw(GM_CTX) {
    I2_FN(0x8088A9D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3) + 0x20000u);
    NV_R(31, R(31) - 23360);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {
        R(3) = R(30) + 0x20000u;
        R(0) = R(3) - 23142;
        R(0) = gm_u8(R(29) + R(0));
        if (CMPS(R(0), 0) != 0) {
            R(12) = gm_u32(R(31) + 0);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x8088AA20u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 64);
        if (CMPS(R(30), 2) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(29) + 1300;
    BL(0x8088AA38u, fn_800EDE10);
    R(4) = 0x80970000u;
    R(3) = R(29) + 976;
    R(0) = gm_u32(OW_DATA_6CB0);
    R(4) = R(0) & 0xFFu;
    BL(0x8088AA4Cu, fn_800EAB20);
    NV_R(31, gm_u32(sp + 28));
    R(3) = 1;
}

/* 0x8088AA70: daObjWendy_c::doDelete (vtable 0x80976D40 + 0x14) */
static void ow_doDelete(GM_CTX) {
    I2_FN(0x8088AA70u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1300;
    BL(0x8088AA8Cu, fn_800EDEB0);
    R(4) = R(31) + 0x20000u;
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24320);
    R(4) = gm_u32(R(4) - 23420);
    BL(0x8088AAA0u, fn_800EBB30);
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8088AAC0: not read further (by use): no calls */
static void ow_8aac0(GM_CTX) {
    R(3) = R(3) + 0x20000u;
    STFS(R(3) - 21360, 1);
}

/* 0x8088AAD0: not read further (by use): no calls */
static void ow_8aad0(GM_CTX) {
    R(3) = R(3) + 0x20000u;
    LFS(1, R(3) - 21360);
}

/* 0x8088AAE0: daObjWendy_c::initializeState_Wait (its StateID's, sinit) */
static void ow_initializeState_Wait(GM_CTX) {
    R(6) = OW_BSS_DF08;
    R(4) = 0x809A0000u;
    R(5) = OW_DATA_6CB0;
    LFS(1, R(6) + 4);
    LFS(0, R(5) + 8);
    R(0) = 0;
    FS(0, F(1) + F(0));
    STFS(R(3) + AC_POS_Y, 0);
    gm_set_u32(OW_BSS_DF14, R(0));
}

/* 0x8088AB10: daObjWendy_c::executeState_Wait (its StateID's, sinit) */
static void ow_executeState_Wait(GM_CTX) {
    R(5) = 0x809A0000u;
    R(0) = gm_u32(OW_BSS_DF14);
    if (CMPS(R(0), 1) != 0) return;
    R(4) = R(3) + 0x20000u;
    R(0) = 1;
    gm_set_u8(R(4) - 21300, (uint8_t)R(0));
    R(0) = 2;
    gm_set_u32(R(5) - 8428, R(0));
    R(4) = OW_SID_FALL;
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8088AB4C: (empty; no StateID or vtable here refers to it) (by use) */
static void ow_noop_8ab4c(GM_CTX) {
    return;
}

/* 0x8088AB50: daObjWendy_c::finalizeState_Wait (its StateID's, sinit) */
static void ow_finalizeState_Wait(GM_CTX) {
    return;
}

/* 0x8088AB60: daObjWendy_c::initializeState_Fall (its StateID's, sinit) */
static void ow_initializeState_Fall(GM_CTX) {
    R(5) = 0x80940000u;
    R(4) = R(3) + 0x20000u;
    LFS(0, F_0_A6A4);
    R(3) = -1;
    R(0) = 0;
    STFS(R(4) - 21356, 0);
    gm_set_u32(R(4) - 23416, R(3));
    gm_set_u32(R(4) - 23140, R(0));
}

/* 0x8088AB90: daObjWendy_c::executeState_Fall (its StateID's, sinit) */
static void ow_executeState_Fall(GM_CTX) {
    I2_FN(0x8088AB90u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 176;
    R(4) = R(3) + 0x20000u;
    R(0) = gm_u32(R(4) - 23140);
    NV_R(28, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(29, OW_PROFILE);
    NV_R(30, OW_BSS_DF08);
    NV_R(31, OW_RO_A6A0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + 12);
        if (CMPS(R(0), 3) == 0) {
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(4) = R(30) + 32;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8088AC00u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(11) = sp + 176;
            return;
        }
        R(0) = gm_u8(R(4) - 21300);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(4);
            R(5) = OW_DATA_6CB0;
            R(4) = R(29) + 144;
            R(0) = gm_u32(R(5) + 64);
            R(5) = sp + 12;
            gm_set_u32(sp + 12, R(0));
            R(3) = R(3) - 23416;
            BL(0x8088AC34u, hle_fn_2_60090);
            R(3) = R(28) + 0x20000u;
            LFS(0, R(3) - 21360);
            cr_fcmp(ctx, 0, F(0), F(1));
            if (!CR_BIT(ctx, 0)) {
                FU(1) = FU(0);
            }
            R(3) = R(28) + 0x20000u;
            STFS(R(3) - 21360, 1);
        }
        R(4) = R(28) + 0x20000u;
        LFS(0, R(31) + 16);
        LFS(1, R(4) - 21360);
        if (!wm_fge(GM_PASS, 1, 0)) {
            R(11) = sp + 176;
            return;
        }
        R(3) = -1;
        R(0) = 1;
        gm_set_u32(R(4) - 23416, R(3));
        gm_set_u32(R(4) - 23140, R(0));
        R(11) = sp + 176;
        return;
    }
    if (CMPS(R(0), 1) == 0) {
        R(0) = gm_u32(R(30) + 12);
        if (CMPS(R(0), 3) == 0) {
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(4) = R(30) + 32;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8088ACA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(11) = sp + 176;
            return;
        }
        R(3) = 0x80430000u;
        LFS(0, R(31) + 8);
        R(7) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
        R(3) = R(4);
        R(4) = R(29) + 152;
        R(6) = sp + 132;
        LFS(1, R(7) + 60);
        R(5) = 0;
        LFS(2, R(7) + 72);
        R(7) = 0;
        STFS(sp + 132, 2);
        R(8) = 0;
        STFS(sp + 136, 1);
        STFS(sp + 140, 0);
        { uint32_t ea_ = R(3) - 23136; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 160);
        ctx->ctr = R(12);
        { ctx->lr = 0x8088ACF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(28) + 0x20000u;
        { uint32_t ea_ = R(3) - 22840; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(4) = R(29) + 168;
        R(6) = sp + 132;
        R(12) = gm_u32(R(12) + 160);
        R(5) = 0;
        R(7) = 0;
        R(8) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x8088AD1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        BL(0x8088AD20u, hle_getDispCenterY__8dGameComFv);
        FU(31) = FU(1);
        BL(0x8088AD28u, hle_fn_800B30C0);
        STFS(sp + 88, 1);
        R(3) = 0x80430000u;
        NV_R(26, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(3) = sp + 48;
        STFS(sp + 92, 31);
        R(4) = sp + 88;
        NV_R(27, gm_u32(R(28) + 0));
        BL(0x8088AD48u, cvtSndObjctPos__6dAudioFRC7mVec2_c_8006A3F0);
        R(3) = R(26);
        R(5) = R(27);
        R(6) = sp + 48;
        R(4) = 1360;
        R(7) = 0;
        BL(0x8088AD60u, fn_80199390);
        R(3) = R(28) + 0x20000u;
        NV_R(27, OW_DATA_6CB0);
        R(4) = gm_u32(R(3) - 23416);
        R(0) = gm_u32(R(27) + 68);
        if (CMPS(R(4), R(0)) < 0) {
            R(11) = sp + 176;
            return;
        }
        R(4) = R(29) + 40;
        R(3) = R(3) - 23368;
        BL(0x8088AD88u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(28) + 0x20000u;
        R(4) = R(3);
        LFS(1, R(31) + 4);
        LFS(2, R(31) + 16);
        R(5) = sp + 8;
        R(6) = 0;
        R(7) = 0;
        R(3) = R(3) - 23360;
        R(4) = R(4) - 23232;
        BL(0x8088ADB4u, fn_800E7A80);
        R(4) = R(28) + 0x20000u;
        R(0) = 1;
        gm_set_u8(R(4) - 23142, (uint8_t)R(0));
        R(3) = R(30) + 0;
        LFS(1, R(3) + 4);
        LFS(0, R(27) + 8);
        FS(0, F(1) + F(0));
        STFS(R(28) + AC_POS_Y, 0);
        LFS(0, R(27) + 80);
        STFS(R(4) - 23400, 0);
        LFS(1, R(27) + 76);
        LFS(0, R(27) + 72);
        FS(30, F(1) * F(0));
        BL(0x8088ADECu, hle_getDispCenterY__8dGameComFv);
        FS(31, F(30) + F(1));
        BL(0x8088ADF4u, hle_fn_800B30C0);
        R(4) = R(28) + 0x20000u;
        LFS(0, R(31) + 8);
        R(3) = -1;
        R(0) = 2;
        STFS(R(4) - 23412, 1);
        STFS(R(4) - 23408, 31);
        STFS(R(4) - 23404, 0);
        gm_set_u32(R(4) - 23416, R(3));
        gm_set_u32(R(4) - 23140, R(0));
        R(11) = sp + 176;
        return;
    }
    if (CMPS(R(0), 2) == 0) {
        R(3) = R(4);
        { uint32_t ea_ = R(3) - 23360; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x8088AE38u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(28) + 0x20000u;
        { uint32_t ea_ = R(3) - 23232; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x8088AE4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = R(28) + 0x20000u;
        R(3) = OW_DATA_6CB0;
        LFS(1, R(4) - 23400);
        LFS(0, R(3) + 84);
        FS(0, F(1) + F(0));
        STFS(R(4) - 23400, 0);
        LFS(1, R(3) + 88);
        cr_fcmp(ctx, 0, F(0), F(1));
        if (CR_BIT(ctx, 0)) {
            STFS(R(4) - 23400, 1);
        }
        R(3) = R(28) + 0x20000u;
        LFS(1, R(3) - 23408);
        LFS(0, R(3) - 23400);
        FS(0, F(1) + F(0));
        STFS(R(3) - 23408, 0);
        BL(0x8088AE90u, hle_getDispCenterY__8dGameComFv);
        FU(31) = FU(1);
        BL(0x8088AE98u, hle_fn_800B30C0);
        STFS(sp + 80, 1);
        R(3) = 0x80430000u;
        NV_R(27, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(3) = sp + 40;
        STFS(sp + 84, 31);
        R(4) = sp + 80;
        NV_R(26, gm_u32(R(28) + 0));
        BL(0x8088AEB8u, cvtSndObjctPos__6dAudioFRC7mVec2_c_8006A3F0);
        R(3) = R(27);
        R(5) = R(26);
        R(6) = sp + 40;
        R(4) = 1361;
        R(7) = 0;
        BL(0x8088AED0u, fn_80199390);
        BL(0x8088AED4u, hle_getDispCenterY__8dGameComFv);
        R(5) = R(28) + 0x20000u;
        LFS(0, R(5) - 23408);
        if (!wm_fle(GM_PASS, 0, 1)) {
            R(11) = sp + 176;
            return;
        }
        R(0) = 0x43300000u;
        R(3) = OW_DATA_6CB0;
        gm_set_u32(sp + 144, R(0));
        R(4) = gm_u32(R(3) + 116);
        R(3) = -1;
        R(0) = 3;
        { uint32_t ea_ = (R(31) + 24); FU(2) = ld64(base, ea_); }
        R(4) = R(4) ^ 0x80000000u;
        gm_set_u32(sp + 148, R(4));
        LFS(0, R(31) + 12);
        { uint32_t ea_ = sp + 144; FU(1) = ld64(base, ea_); }
        gm_set_u32(R(5) - 23416, R(3));
        FS(1, F(1) - F(2));
        gm_set_u32(R(5) - 23140, R(0));
        FS(0, F(0) / F(1));
        STFS(R(5) - 21356, 0);
        R(11) = sp + 176;
        return;
    }
    if (CMPS(R(0), 3) == 0) {
        R(3) = R(4);
        { uint32_t ea_ = R(3) - 23360; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x8088AF4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(28) + 0x20000u;
        { uint32_t ea_ = R(3) - 23232; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x8088AF60u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 0x80430000u;
        R(3) = gm_u32(R(3) - 25088);
        LFS(31, R(3) + 60);
        LFS(30, R(3) + 68);
        BL(0x8088AF74u, hle_fn_800B30C0);
        FS(2, F(31) - F(30));
        LFS(0, R(31) + 20);
        STFS(sp + 120, 1);
        R(3) = R(28) + 0x20000u;
        R(4) = R(29) + 180;
        R(6) = sp + 120;
        STFS(sp + 124, 2);
        R(5) = 0;
        R(7) = 0;
        R(8) = 0;
        STFS(sp + 128, 0);
        { uint32_t ea_ = R(3) - 22248; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 160);
        ctx->ctr = R(12);
        { ctx->lr = 0x8088AFB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        BL(0x8088AFB4u, hle_getDispCenterY__8dGameComFv);
        FU(31) = FU(1);
        BL(0x8088AFBCu, hle_fn_800B30C0);
        STFS(sp + 72, 1);
        R(3) = 0x80430000u;
        NV_R(27, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(3) = sp + 32;
        STFS(sp + 76, 31);
        R(4) = sp + 72;
        NV_R(26, gm_u32(R(28) + 0));
        BL(0x8088AFDCu, cvtSndObjctPos__6dAudioFRC7mVec2_c_8006A3F0);
        R(3) = R(27);
        R(5) = R(26);
        R(6) = sp + 32;
        R(4) = 1361;
        R(7) = 0;
        BL(0x8088AFF4u, fn_80199390);
        R(4) = R(28) + 0x20000u;
        R(3) = OW_DATA_6CB0;
        R(4) = gm_u32(R(4) - 23416);
        R(0) = gm_u32(R(3) + 92);
        if (CMPS(R(4), R(0)) < 0) {
            R(0) = gm_u32(R(30) + 12);
            if (CMPS(R(0), 3) != 0) {
                R(11) = sp + 176;
                return;
            }
        }
        R(3) = R(28) + 0x20000u;
        R(0) = 4;
        gm_set_u32(R(3) - 23140, R(0));
        R(11) = sp + 176;
        return;
    }
    if (CMPS(R(0), 4) == 0) {
        R(3) = R(4);
        { uint32_t ea_ = R(3) - 23360; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x8088B048u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = R(28) + 0x20000u;
        { uint32_t ea_ = R(3) - 23232; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x8088B05Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = R(28) + 0x20000u;
        R(3) = 0x80430000u;
        LFS(1, R(4) - 23408);
        LFS(0, R(4) - 23400);
        FS(0, F(1) + F(0));
        STFS(R(4) - 23408, 0);
        R(3) = gm_u32(R(3) - 25088);
        LFS(30, R(3) + 60);
        LFS(31, R(3) + 68);
        BL(0x8088B084u, hle_fn_800B30C0);
        FS(2, F(30) - F(31));
        LFS(0, R(31) + 20);
        STFS(sp + 108, 1);
        R(3) = R(28) + 0x20000u;
        R(4) = R(29) + 180;
        R(6) = sp + 108;
        STFS(sp + 112, 2);
        R(5) = 0;
        R(7) = 0;
        R(8) = 0;
        STFS(sp + 116, 0);
        { uint32_t ea_ = R(3) - 22248; R(12) = ld32(base, ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 160);
        ctx->ctr = R(12);
        { ctx->lr = 0x8088B0C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        BL(0x8088B0C4u, hle_getDispCenterY__8dGameComFv);
        FU(31) = FU(1);
        BL(0x8088B0CCu, hle_fn_800B30C0);
        STFS(sp + 64, 1);
        NV_R(29, 0x80430000u);
        NV_R(27, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(3) = sp + 24;
        STFS(sp + 68, 31);
        R(4) = sp + 64;
        NV_R(26, gm_u32(R(28) + 0));
        BL(0x8088B0ECu, cvtSndObjctPos__6dAudioFRC7mVec2_c_8006A3F0);
        R(3) = R(27);
        R(5) = R(26);
        R(6) = sp + 24;
        R(4) = 1361;
        R(7) = 0;
        BL(0x8088B104u, fn_80199390);
        R(3) = OW_DATA_6CB0;
        LFS(1, R(3) + 76);
        LFS(0, R(3) + 72);
        FS(30, F(1) * F(0));
        BL(0x8088B11Cu, hle_getDispCenterY__8dGameComFv);
        R(3) = R(28) + 0x20000u;
        FS(1, F(1) - F(30));
        LFS(0, R(3) - 23408);
        if (!wm_fle(GM_PASS, 0, 1)) {
            R(11) = sp + 176;
            return;
        }
        R(0) = 0;
        gm_set_u8(R(3) - 23142, (uint8_t)R(0));
        BL(0x8088B140u, hle_getDispCenterY__8dGameComFv);
        FU(31) = FU(1);
        BL(0x8088B148u, hle_fn_800B30C0);
        STFS(sp + 56, 1);
        R(3) = sp + 16;
        NV_R(26, gm_u32(R(29) - 25248));
        R(4) = sp + 56;
        STFS(sp + 60, 31);
        BL(0x8088B160u, cvtSndObjctPos__6dAudioFRC7mVec2_c_8006A3F0);
        R(3) = R(26);
        R(5) = sp + 16;
        R(4) = 1362;
        R(6) = 0;
        BL(0x8088B174u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
        R(3) = R(28) + 0x20000u;
        R(4) = -1;
        R(0) = 5;
        gm_set_u32(R(3) - 23416, R(4));
        gm_set_u32(R(3) - 23140, R(0));
        R(11) = sp + 176;
        return;
    }
    if (CMPS(R(0), 5) == 0) {
        R(0) = gm_u32(R(30) + 12);
        if (CMPS(R(0), 3) == 0) {
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(4) = R(30) + 32;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8088B1B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(3) = 0x80430000u;
            LFS(0, R(31) + 20);
            R(8) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
            R(3) = R(4);
            R(4) = R(29) + 200;
            R(6) = sp + 96;
            LFS(1, R(8) + 68);
            R(5) = 0;
            LFS(2, R(8) + 60);
            R(7) = 0;
            LFS(3, R(8) + 72);
            R(8) = 0;
            FS(1, F(2) - F(1));
            STFS(sp + 96, 3);
            STFS(sp + 100, 1);
            STFS(sp + 104, 0);
            { uint32_t ea_ = R(3) - 22544; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 160);
            ctx->ctr = R(12);
            { ctx->lr = 0x8088B208u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = R(28) + 0x20000u;
            R(3) = OW_DATA_6CB0;
            R(4) = gm_u32(R(4) - 23416);
            R(0) = gm_u32(R(3) + 96);
            if (CMPS(R(4), R(0)) >= 0) {
                R(12) = gm_u32(R(28) + 916);
                R(3) = R(28) + 916;
                R(4) = R(30) + 160;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x8088B23Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
    R(11) = sp + 176;
}

/* 0x8088B270: daObjWendy_c::finalizeState_Fall (its StateID's, sinit) */
static void ow_finalizeState_Fall(GM_CTX) {
    return;
}

/* 0x8088B280: daObjWendy_c::initializeState_Rise (its StateID's, sinit) */
static void ow_initializeState_Rise(GM_CTX) {
    I2_FN(0x8088B280u);
    R(6) = OW_BSS_DF08;
    R(5) = OW_DATA_6CB0;
    R(4) = 0x80430000u;
    NV_R(31, 0x80430000u);
    NV_R(30, 0);
    NV_R(29, R(3));
    LFS(1, R(6) + 4);
    LFS(0, R(5) + 8);
    FS(0, F(1) + F(0));
    STFS(R(3) + AC_POS_Y, 0);
    R(3) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
    LFS(31, R(3) + 56);
    LFS(30, R(3) + 64);
    for (;;) {
        BL(0x8088B2E8u, hle_fn_800B2EF0);
        FS(0, F(30) * F(1));
        R(3) = gm_u32(R(31) - 25136);
        LFS(2, R(29) + AC_POS_Y);
        R(4) = 28;
        FS(1, F(31) + F(0));
        BL(0x8088B300u, hle_setWaterInWave__5dBg_cFffUc);
        NV_R(30, R(30) + 1);
        if (CMPS(R(30), 5) >= 0) break;
        GM_LOOP();
    }
    R(3) = R(29) + 0x20000u;
    R(4) = -1;
    R(0) = 0;
    gm_set_u32(R(3) - 23416, R(4));
    gm_set_u32(R(3) - 23140, R(0));
}

/* 0x8088B350: daObjWendy_c::executeState_Rise (its StateID's, sinit) */
static void ow_executeState_Rise(GM_CTX) {
    I2_FN(0x8088B350u);
    gptr sp = gm_frame_sp;
    R(6) = R(3) + 0x20000u;
    R(0) = 0x43300000u;
    NV_R(31, OW_BSS_DF08);
    NV_R(29, R(3));
    R(4) = gm_u32(R(6) - 23140);
    gm_set_u32(sp + 32, R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    gm_set_u32(sp + 40, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        R(5) = OW_DATA_6CB0;
        R(7) = gm_u32(DBGPARAMETER_C_MS_INSTANCE_P);
        R(4) = gm_u32(R(6) - 23416);
        R(3) = gm_u32(R(5) + 136);
        NV_R(30, gm_u32(R(5) + 36));
        R(0) = divw((int32_t)R(4), (int32_t)R(3));
        LFS(29, R(5) + 28);
        LFS(28, R(5) + 124);
        LFS(27, R(5) + 8);
        LFS(31, R(7) + 56);
        LFS(30, R(7) + 64);
        R(0) = ((int32_t)R(0) * (int32_t)R(3));
        R(0) = R(4) - R(0);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            BL(0x8088B400u, hle_fn_800B2EF0);
            FS(0, F(30) * F(1));
            R(3) = 0x80430000u;
            R(3) = gm_u32(R(3) - 25136);
            R(4) = 28;
            LFS(2, R(29) + AC_POS_Y);
            FS(1, F(31) + F(0));
            BL(0x8088B41Cu, hle_setWaterInWave__5dBg_cFffUc);
        }
        R(3) = 0x80940000u;
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        LFS(3, F_1_A6B0);
        if (CR_BIT(ctx, 1)) {
            R(4) = R(29) + 0x20000u;
            R(3) = 0x80940000u;
            R(4) = gm_u32(R(4) - 23416);
            R(0) = ((int32_t)R(30) * (int32_t)R(30));
            { uint32_t ea_ = (R(3) - 22856); FU(2) = ld64(base, ea_); }
            R(3) = R(30) - R(4);
            R(3) = ((int32_t)R(3) * (int32_t)R(3));
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 44, R(0));
            { uint32_t ea_ = sp + 40; FU(0) = ld64(base, ea_); }
            R(0) = R(3) ^ 0x80000000u;
            gm_set_u32(sp + 36, R(0));
            FS(0, F(0) - F(2));
            { uint32_t ea_ = sp + 32; FU(1) = ld64(base, ea_); }
            FS(1, F(1) - F(2));
            FS(0, F(1) / F(0));
            FS(3, F(3) - F(0));
        }
        R(3) = R(31) + 0;
        FS(0, F(29) + F(28));
        LFS(1, R(3) + 4);
        FS(1, F(1) + F(27));
        FS(0, F(3) * F(0));
        FS(0, F(1) + F(0));
        STFS(R(29) + AC_POS_Y, 0);
        BL(0x8088B490u, hle_getDispCenterY__8dGameComFv);
        FU(31) = FU(1);
        BL(0x8088B498u, hle_fn_800B30C0);
        STFS(sp + 24, 1);
        R(3) = 0x80430000u;
        NV_R(28, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(3) = sp + 16;
        STFS(sp + 28, 31);
        R(4) = sp + 24;
        NV_R(31, gm_u32(R(29) + 0));
        BL(0x8088B4B8u, cvtSndObjctPos__6dAudioFRC7mVec2_c_8006A3F0);
        R(3) = R(28);
        R(5) = R(31);
        R(6) = sp + 16;
        R(4) = 1363;
        R(7) = 0;
        BL(0x8088B4D0u, fn_80199390);
        R(4) = R(29) + 0x20000u;
        R(0) = gm_u32(R(4) - 23416);
        if (CMPS(R(0), R(30)) < 0) {
            return;
        }
        R(3) = -1;
        R(0) = 1;
        gm_set_u32(R(4) - 23416, R(3));
        gm_set_u32(R(4) - 23140, R(0));
        return;
    }
    if (CMPS(R(4), 1) == 0) {
        R(0) = gm_u32(R(31) + 12);
        if (CMPS(R(0), 3) == 0) {
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(4) = R(31) + 288;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8088B51Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(4) = 0x80940000u;
            R(5) = OW_DATA_6CB0;
            LFS(7, F_1_A6B0);
            R(0) = gm_u32(R(5) + 36);
            LFS(4, R(5) + 28);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            LFS(5, R(5) + 124);
            LFS(6, R(5) + 8);
            NV_R(28, gm_u32(R(5) + 128));
            LFS(1, R(5) + 132);
            if (CR_BIT(ctx, 1)) {
                R(5) = gm_u32(R(6) - 23416);
                R(4) = 0x80940000u;
                R(0) = ((int32_t)R(0) * (int32_t)R(0));
                { uint32_t ea_ = (R(4) - 22856); FU(3) = ld64(base, ea_); }
                R(4) = ((int32_t)R(5) * (int32_t)R(5));
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 44, R(0));
                { uint32_t ea_ = sp + 40; FU(0) = ld64(base, ea_); }
                R(0) = R(4) ^ 0x80000000u;
                gm_set_u32(sp + 36, R(0));
                FS(0, F(0) - F(3));
                { uint32_t ea_ = sp + 32; FU(2) = ld64(base, ea_); }
                FS(2, F(2) - F(3));
                FS(0, F(2) / F(0));
                FS(7, F(7) - F(0));
            }
            FS(0, F(4) + F(5));
            FS(2, F(7) * F(0));
            cr_fcmp(ctx, 0, F(4), F(2));
            if (!CR_BIT(ctx, 0)) {
                FU(2) = FU(4);
            }
            R(4) = R(31) + 0;
            R(3) = R(3) + 176;
            LFS(0, R(4) + 4);
            R(4) = sp + 8;
            FS(0, F(0) + F(6));
            FS(0, F(0) + F(2));
            STFS(sp + 8, 0);
            BL(0x8088B5C4u, hle_fn_2_5C0F0);
            R(3) = R(29) + 0x20000u;
            STFS(R(29) + AC_POS_Y, 1);
            R(0) = gm_u32(R(3) - 23416);
            if (CMPS(R(0), R(28)) >= 0) {
                R(12) = gm_u32(R(29) + 916);
                R(3) = R(29) + 916;
                R(4) = R(31) + 224;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x8088B5F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x8088B640: daObjWendy_c::finalizeState_Rise (its StateID's, sinit) */
static void ow_finalizeState_Rise(GM_CTX) {
    return;
}

/* 0x8088B650: daObjWendy_c::initializeState_Fill (its StateID's, sinit) */
static void ow_initializeState_Fill(GM_CTX) {
    R(5) = OW_DATA_6CB0;
    R(4) = R(3) + 0x20000u;
    R(6) = OW_BSS_DF08;
    LFS(1, R(5) + 8);
    LFS(2, R(6) + 4);
    R(0) = -1;
    LFS(0, R(5) + 28);
    FS(1, F(2) + F(1));
    gm_set_u32(R(4) - 23416, R(0));
    FS(0, F(1) + F(0));
    STFS(R(3) + AC_POS_Y, 0);
}

/* 0x8088B690: daObjWendy_c::executeState_Fill (its StateID's, sinit) */
static void ow_executeState_Fill(GM_CTX) {
    R(5) = R(3) + 0x20000u;
    R(4) = OW_DATA_6CB0;
    R(5) = gm_u32(R(5) - 23416);
    R(0) = gm_u32(R(4) + 40);
    if (CMPS(R(5), R(0)) < 0) {
        R(4) = 0x809A0000u;
        R(0) = gm_u32(OW_BSS_DF14);
        if (CMPS(R(0), 3) != 0) return;
    }
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = OW_SID_DROP;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8088B6D4: (empty; no StateID or vtable here refers to it) (by use) */
static void ow_noop_8b6d4(GM_CTX) {
    return;
}

/* 0x8088B6E0: daObjWendy_c::finalizeState_Fill (its StateID's, sinit) */
static void ow_finalizeState_Fill(GM_CTX) {
    return;
}

/* 0x8088B6F0: daObjWendy_c::initializeState_Drop (its StateID's, sinit) */
static void ow_initializeState_Drop(GM_CTX) {
    I2_FN(0x8088B6F0u);
    gptr sp = gm_frame_sp;
    R(5) = OW_DATA_6CB0;
    R(6) = OW_BSS_DF08;
    R(4) = R(3) + 0x20000u;
    NV_R(29, R(3));
    LFS(1, R(5) + 8);
    LFS(2, R(6) + 4);
    LFS(0, R(5) + 28);
    FS(1, F(2) + F(1));
    FS(0, F(1) + F(0));
    STFS(R(3) + AC_POS_Y, 0);
    R(0) = gm_u32(R(5) + 44);
    gm_set_u32(R(4) - 21352, R(0));
    BL(0x8088B74Cu, hle_getDispCenterY__8dGameComFv);
    FU(31) = FU(1);
    BL(0x8088B754u, hle_fn_800B30C0);
    STFS(sp + 16, 1);
    R(3) = 0x80430000u;
    NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(3) = sp + 8;
    STFS(sp + 20, 31);
    R(4) = sp + 16;
    NV_R(31, gm_u32(R(29) + 0));
    BL(0x8088B774u, cvtSndObjctPos__6dAudioFRC7mVec2_c_8006A3F0);
    R(3) = R(30);
    R(5) = R(31);
    R(6) = sp + 8;
    R(4) = 1364;
    R(7) = 0;
    BL(0x8088B78Cu, fn_80199390);
    R(3) = R(29) + 0x20000u;
    R(0) = -1;
    gm_set_u32(R(3) - 23416, R(0));
}

/* 0x8088B7C0: daObjWendy_c::executeState_Drop (its StateID's, sinit) */
static void ow_executeState_Drop(GM_CTX) {
    I2_FN(0x8088B7C0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    NV_R(29, OW_DATA_6CB0);
    R(0) = gm_u32(R(29) + 44);
    NV_R(30, R(3));
    gm_set_u32(sp + 20, R(0));
    NV_R(28, OW_PROFILE);
    LFS(30, R(29) + 8);
    NV_R(31, OW_BSS_DF08);
    BL(0x8088B810u, hle_getDispCenterY__8dGameComFv);
    FU(31) = FU(1);
    BL(0x8088B818u, hle_fn_800B30C0);
    STFS(sp + 32, 1);
    R(3) = 0x80430000u;
    NV_R(26, gm_u32(DAUDIO_G_PSNDOBJMAP));
    R(3) = sp + 24;
    STFS(sp + 36, 31);
    R(4) = sp + 32;
    NV_R(27, gm_u32(R(30) + 0));
    BL(0x8088B838u, cvtSndObjctPos__6dAudioFRC7mVec2_c_8006A3F0);
    R(3) = R(26);
    R(5) = R(27);
    R(6) = sp + 24;
    R(4) = 1364;
    R(7) = 0;
    BL(0x8088B850u, fn_80199390);
    R(0) = gm_u32(R(31) + 12);
    if (CMPS(R(0), 3) == 0) {
        R(3) = R(30) + 0x20000u;
        R(4) = gm_u32(sp + 20);
        R(0) = gm_u32(R(3) - 21352);
        if (CMPS(R(0), R(4)) >= 0) {
            R(0) = gm_u32(R(3) - 23416);
            if (CMPS(R(0), R(4)) <= 0) {
                gm_set_u32(R(3) - 21352, R(0));
            }
        }
        R(4) = gm_u32(sp + 20);
        R(3) = 0x80940000u;
        LFS(31, F_0_A6A4);
        if (CMPS(R(4), 0) > 0) {
            R(3) = R(30) + 0x20000u;
            R(0) = gm_u32(R(3) - 21352);
            if (CMPS(R(0), R(4)) < 0) {
                R(4) = sp + 20;
                R(5) = OW_DATA_6CB0;
                R(3) = R(3) - 21352;
                LFS(31, R(5) + 28);
                R(5) = R(28) + 216;
                BL(0x8088B8C0u, hle_fn_2_60090);
                FS(31, F(31) * F(1));
            }
        }
        R(4) = R(31) + 0;
        R(3) = R(30) + 0x20000u;
        LFS(0, R(4) + 4);
        R(4) = sp + 20;
        R(5) = R(28) + 220;
        R(3) = R(3) - 21352;
        FS(0, F(0) + F(30));
        STFS(sp + 16, 0);
        BL(0x8088B8E8u, hle_fn_2_60090);
        R(0) = 0x43300000u;
        R(3) = OW_DATA_6CB0;
        R(4) = 0x80940000u;
        R(5) = gm_u32(R(3) + 48);
        R(3) = R(30) + 0x20000u;
        gm_set_u32(sp + 40, R(0));
        R(0) = R(5) ^ 0x80000000u;
        { uint32_t ea_ = (R(4) - 22856); FU(2) = ld64(base, ea_); }
        gm_set_u32(sp + 44, R(0));
        R(0) = gm_u32(R(3) - 21352);
        { uint32_t ea_ = sp + 40; FU(0) = ld64(base, ea_); }
        FS(0, F(0) - F(2));
        FS(0, F(0) * F(1));
        FU(0) = fctiw_bits(F(0), 1);
        { uint32_t ea_ = sp + 48; st64(base, ea_, FU(0)); }
        R(4) = gm_u32(sp + 52);
        R(4) = R(0) + R(4);
        CR0(ctx, R(4));
        gm_set_u32(sp + 12, R(4));
        if (CR_BIT(ctx, 1)) {
            R(0) = gm_u32(R(3) - 23416);
            if (CMPS(R(0), R(4)) < 0) {
                R(5) = R(3);
                R(4) = sp + 12;
                R(5) = R(5) - 21352;
                R(3) = R(3) - 23416;
                BL(0x8088B958u, hle_fn_2_60090);
                FS(1, F(31) * F(1));
                LFS(0, sp + 16);
                FS(0, F(0) + F(1));
                STFS(sp + 16, 0);
            }
        }
        R(3) = R(30) + AC_POS_Y;
        NV_R(29, OW_DATA_6CB0);
        R(4) = sp + 16;
        LFS(1, R(29) + 56);
        BL(0x8088B980u, hle_fn_2_5C0F0);
        STFS(R(30) + AC_POS_Y, 1);
        R(3) = 0x80430000u;
        F(0) = frsp(F(1));
        R(3) = gm_u32(R(3) - 25088);
        LFS(1, R(29) + 20);
        LFS(2, R(3) + 60);
        LFS(3, R(3) + 68);
        FS(1, F(1) + F(0));
        FS(0, F(2) - F(3));
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            R(11) = sp + 80;
            return;
        }
        R(3) = R(30) + 0x20000u;
        R(0) = gm_u32(sp + 12);
        R(3) = gm_u32(R(3) - 23416);
        if (CMPS(R(3), R(0)) < 0) {
            R(11) = sp + 80;
            return;
        }
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(4) = R(31) + 32;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8088B9D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(11) = sp + 80;
        return;
    }
    R(3) = R(31) + 0;
    R(4) = gm_u32(sp + 20);
    LFS(0, R(3) + 4);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    FS(0, F(0) + F(30));
    STFS(sp + 8, 0);
    if (CR_BIT(ctx, 1)) {
        R(3) = R(30) + 0x20000u;
        R(0) = gm_u32(R(3) - 23416);
        if (CMPS(R(0), R(4)) <= 0) {
            LFS(30, R(29) + 28);
            R(3) = R(3) - 23416;
            R(4) = sp + 20;
            R(5) = R(28) + 224;
            BL(0x8088BA1Cu, hle_fn_2_60090);
            FS(1, F(30) * F(1));
            LFS(0, sp + 8);
            FS(0, F(0) + F(1));
            STFS(sp + 8, 0);
        }
    }
    R(3) = R(30) + AC_POS_Y;
    NV_R(29, OW_DATA_6CB0);
    R(4) = sp + 8;
    LFS(1, R(29) + 56);
    BL(0x8088BA44u, hle_fn_2_5C0F0);
    STFS(R(30) + AC_POS_Y, 1);
    R(3) = 0x80430000u;
    F(0) = frsp(F(1));
    R(3) = gm_u32(R(3) - 25088);
    LFS(1, R(29) + 20);
    LFS(2, R(3) + 60);
    LFS(3, R(3) + 68);
    FS(1, F(1) + F(0));
    R(5) = gm_u32(R(29) + 32);
    FS(0, F(2) - F(3));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(4) = R(30) + 0x20000u;
        R(0) = gm_u32(sp + 20);
        R(3) = gm_u32(R(4) - 23416);
        R(0) = R(0) + R(5);
        if (CMPS(R(3), R(0)) >= 0) {
            R(0) = 0;
            gm_set_u8(R(4) - 21300, (uint8_t)R(0));
            R(3) = R(30) + 916;
            R(4) = R(31) + 96;
            R(12) = gm_u32(R(30) + 916);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8088BAACu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(11) = sp + 80;
}

/* 0x8088BAE0: daObjWendy_c::finalizeState_Drop (its StateID's, sinit) */
static void ow_finalizeState_Drop(GM_CTX) {
    return;
}

/* 0x8088BAF0: daObjWendy_c::dtor (vtable 0x80976D40 + 0x48) */
static void ow_dtor(GM_CTX) {
    I2_FN(0x8088BAF0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(26, R(3));
    NV_R(27, R(4));
    if (CR_BIT(ctx, 2)) {
        R(11) = sp + 32;
        R(3) = R(26);
        return;
    }
    R(3) = R(3) + 0x20000u;
    NV_R(30, 0x80770000u);
    R(4) = R(30) - 3184;
    R(5) = 12;
    R(6) = 3;
    R(3) = R(3) - 21336;
    BL(0x8088BB30u, __destroy_arr_802DCA98);
    R(3) = R(26) + 0x20000u;
    R(4) = D_807C4890;
    R(5) = 296;
    R(6) = 6;
    R(3) = R(3) - 23136;
    BL(0x8088BB4Cu, __destroy_arr_802DCA98);
    R(3) = R(26) + 0x20000u;
    R(4) = D_801676A0;
    R(5) = 44;
    R(6) = 2;
    R(3) = R(3) - 23232;
    BL(0x8088BB68u, __destroy_arr_802DCA98);
    R(3) = R(26) + 0x20000u;
    R(4) = D_80169D20;
    R(5) = 64;
    R(6) = 2;
    R(3) = R(3) - 23360;
    BL(0x8088BB84u, __destroy_arr_802DCA98);
    R(3) = R(26) + 0x20000u;
    R(4) = -1;
    R(3) = R(3) - 23396;
    BL(0x8088BB94u, __dt__16dHeapAllocator_cFv_80069060);
    { uint32_t a_ = R(26); R(29) = a_ + 0x514u; ctx->xer_ca = R(29) < a_; }
    CR0(ctx, R(29));
    if (!CR_BIT(ctx, 2)) {
        NV_R(28, R(29) + 0x10000u);
        { uint32_t a_ = R(28); R(28) = a_ + 0xFFFFCEDCu; ctx->xer_ca = R(28) < a_; }
        CR0(ctx, R(28));
        if (!CR_BIT(ctx, 2)) {
            NV_R(31, 0x807B0000u);
            R(3) = R(28) + 832;
            R(4) = R(31) + 17184;
            R(5) = 4;
            R(6) = 20;
            BL(0x8088BBC0u, __destroy_arr_802DCA98);
            R(3) = R(28) + 752;
            R(4) = R(31) + 17184;
            R(5) = 4;
            R(6) = 20;
            BL(0x8088BBD4u, __destroy_arr_802DCA98);
            R(3) = R(28) + 392;
            R(4) = R(30) - 3184;
            R(5) = 12;
            R(6) = 20;
            BL(0x8088BBE8u, __destroy_arr_802DCA98);
            if (CMPS(R(28), 0) != 0) {
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(28);
                    R(4) = 0;
                    BL(0x8088BC00u, hle___dt__Q23m3d9scnLeaf_cFv);
                }
            }
        }
        { uint32_t a_ = R(29); R(30) = a_ + 0x40u; ctx->xer_ca = R(30) < a_; }
        CR0(ctx, R(30));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30) + 72;
            R(4) = D_8076F390;
            R(5) = 12;
            R(6) = 4400;
            BL(0x8088BC20u, __destroy_arr_802DCA98);
            if (CMPS(R(30), 0) != 0) {
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(30);
                    R(4) = 0;
                    BL(0x8088BC38u, hle___dt__Q23m3d9scnLeaf_cFv);
                }
            }
        }
        R(3) = R(29) + 28;
        R(4) = -1;
        BL(0x8088BC44u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = -1;
        BL(0x8088BC50u, __dt__16dHeapAllocator_cFv_80069060);
    }
    { uint32_t a_ = R(26); R(28) = a_ + 0x3D0u; ctx->xer_ca = R(28) < a_; }
    CR0(ctx, R(28));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(28) + 204;
        R(4) = -1;
        BL(0x8088BC64u, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(28) + 160;
        R(4) = -1;
        BL(0x8088BC70u, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(28) + 96;
        R(4) = -1;
        BL(0x8088BC7Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(28) + 32;
        R(4) = -1;
        BL(0x8088BC88u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(28);
        R(4) = -1;
        BL(0x8088BC94u, __dt__16dHeapAllocator_cFv_80069060);
    }
    R(3) = R(26);
    R(4) = 0;
    BL(0x8088BCA0u, __dt__13dActorState_cFv_800671B0);
    if (CMPS(R(27), 0) > 0) {
        R(3) = R(26);
        BL(0x8088BCB0u, hle__Z17FreeFromGameHeap1Pv);
    }
    R(11) = sp + 32;
    R(3) = R(26);
}

/* 0x8088BCD0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void ow_sinit(GM_CTX) {
    I2_FN(0x8088BCD0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 224;
    R(7) = 0x80370000u;
    NV_R(27, OW_PROFILE);
    R(4) = R(7) + 32200;
    LFS(2, D_80377DC8);
    NV_R(28, OW_BSS_DF08);
    R(3) = R(27) + 728;
    R(6) = R(27) + 740;
    R(5) = R(27) + 752;
    NV_R(26, gm_u32(R(27) + 728));
    R(12) = gm_u32(R(3) + 4);
    NV_R(30, R(28) + 0);
    R(11) = gm_u32(R(3) + 8);
    NV_R(29, OW_RO_A6A0);
    LFS(0, R(4) + 8);
    R(3) = R(28) + 32;
    LFS(1, R(4) + 4);
    R(4) = R(27) + 908;
    R(10) = gm_u32(R(27) + 740);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 752);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    STFS(R(28) + 0, 2);
    STFS(R(30) + 4, 1);
    STFS(R(30) + 8, 0);
    gm_set_u32(sp + 164, R(26));
    gm_set_u32(sp + 168, R(12));
    gm_set_u32(sp + 172, R(11));
    gm_set_u32(sp + 176, R(10));
    gm_set_u32(sp + 180, R(9));
    gm_set_u32(sp + 184, R(8));
    gm_set_u32(sp + 188, R(7));
    gm_set_u32(sp + 192, R(6));
    gm_set_u32(sp + 196, R(0));
    BL(0x8088BD80u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 32;
    NV_R(26, gm_u32(sp + 188));
    NV_R(30, OW_DATA_6FE0);
    R(12) = gm_u32(sp + 192);
    NV_R(31, 0x80890000u);
    R(11) = gm_u32(sp + 196);
    R(4) = R(31) - 16080;
    R(10) = gm_u32(sp + 176);
    R(5) = R(28) + 16;
    R(9) = gm_u32(sp + 180);
    R(8) = gm_u32(sp + 184);
    R(7) = gm_u32(sp + 164);
    R(6) = gm_u32(sp + 168);
    R(0) = gm_u32(sp + 172);
    gm_set_u32(R(28) + 32, R(30));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8088BDE8u, __register_global_object_8076D820);
    R(3) = R(27) + 764;
    R(6) = R(27) + 776;
    R(5) = R(27) + 788;
    NV_R(26, gm_u32(R(27) + 764));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 936;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 96;
    R(10) = gm_u32(R(27) + 776);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 788);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 128, R(26));
    gm_set_u32(sp + 132, R(12));
    gm_set_u32(sp + 136, R(11));
    gm_set_u32(sp + 140, R(10));
    gm_set_u32(sp + 144, R(9));
    gm_set_u32(sp + 148, R(8));
    gm_set_u32(sp + 152, R(7));
    gm_set_u32(sp + 156, R(6));
    gm_set_u32(sp + 160, R(0));
    BL(0x8088BE48u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 96;
    NV_R(26, gm_u32(sp + 152));
    R(12) = gm_u32(sp + 156);
    R(4) = R(31) - 16080;
    R(11) = gm_u32(sp + 160);
    R(5) = R(28) + 80;
    R(10) = gm_u32(sp + 140);
    R(9) = gm_u32(sp + 144);
    R(8) = gm_u32(sp + 148);
    R(7) = gm_u32(sp + 128);
    R(6) = gm_u32(sp + 132);
    R(0) = gm_u32(sp + 136);
    gm_set_u32(R(28) + 96, R(30));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8088BEA4u, __register_global_object_8076D820);
    R(3) = R(27) + 800;
    R(6) = R(27) + 812;
    R(5) = R(27) + 824;
    NV_R(26, gm_u32(R(27) + 800));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 964;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 160;
    R(10) = gm_u32(R(27) + 812);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 824);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 92, R(26));
    gm_set_u32(sp + 96, R(12));
    gm_set_u32(sp + 100, R(11));
    gm_set_u32(sp + 104, R(10));
    gm_set_u32(sp + 108, R(9));
    gm_set_u32(sp + 112, R(8));
    gm_set_u32(sp + 116, R(7));
    gm_set_u32(sp + 120, R(6));
    gm_set_u32(sp + 124, R(0));
    BL(0x8088BF04u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 160;
    NV_R(26, gm_u32(sp + 116));
    R(12) = gm_u32(sp + 120);
    R(4) = R(31) - 16080;
    R(11) = gm_u32(sp + 124);
    R(5) = R(28) + 144;
    R(10) = gm_u32(sp + 104);
    R(9) = gm_u32(sp + 108);
    R(8) = gm_u32(sp + 112);
    R(7) = gm_u32(sp + 92);
    R(6) = gm_u32(sp + 96);
    R(0) = gm_u32(sp + 100);
    gm_set_u32(R(28) + 160, R(30));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8088BF60u, __register_global_object_8076D820);
    R(3) = R(27) + 836;
    R(6) = R(27) + 848;
    R(5) = R(27) + 860;
    NV_R(26, gm_u32(R(27) + 836));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 992;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 224;
    R(10) = gm_u32(R(27) + 848);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 860);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 56, R(26));
    gm_set_u32(sp + 60, R(12));
    gm_set_u32(sp + 64, R(11));
    gm_set_u32(sp + 68, R(10));
    gm_set_u32(sp + 72, R(9));
    gm_set_u32(sp + 76, R(8));
    gm_set_u32(sp + 80, R(7));
    gm_set_u32(sp + 84, R(6));
    gm_set_u32(sp + 88, R(0));
    BL(0x8088BFC0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 224;
    NV_R(26, gm_u32(sp + 80));
    R(12) = gm_u32(sp + 84);
    R(4) = R(31) - 16080;
    R(11) = gm_u32(sp + 88);
    R(5) = R(28) + 208;
    R(10) = gm_u32(sp + 68);
    R(9) = gm_u32(sp + 72);
    R(8) = gm_u32(sp + 76);
    R(7) = gm_u32(sp + 56);
    R(6) = gm_u32(sp + 60);
    R(0) = gm_u32(sp + 64);
    gm_set_u32(R(28) + 224, R(30));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8088C01Cu, __register_global_object_8076D820);
    R(3) = R(27) + 872;
    R(6) = R(27) + 884;
    R(5) = R(27) + 896;
    NV_R(26, gm_u32(R(27) + 872));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(27) + 1020;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 288;
    R(10) = gm_u32(R(27) + 884);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(27) + 896);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 20, R(26));
    gm_set_u32(sp + 24, R(12));
    gm_set_u32(sp + 28, R(11));
    gm_set_u32(sp + 32, R(10));
    gm_set_u32(sp + 36, R(9));
    gm_set_u32(sp + 40, R(8));
    gm_set_u32(sp + 44, R(7));
    gm_set_u32(sp + 48, R(6));
    gm_set_u32(sp + 52, R(0));
    BL(0x8088C07Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 288;
    NV_R(26, gm_u32(sp + 44));
    R(12) = gm_u32(sp + 48);
    R(4) = R(31) - 16080;
    R(11) = gm_u32(sp + 52);
    R(5) = R(28) + 272;
    R(10) = gm_u32(sp + 32);
    R(9) = gm_u32(sp + 36);
    R(8) = gm_u32(sp + 40);
    R(7) = gm_u32(sp + 20);
    R(6) = gm_u32(sp + 24);
    R(0) = gm_u32(sp + 28);
    gm_set_u32(R(28) + 288, R(30));
    gm_set_u32(R(3) + 12, R(26));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8088C0D8u, __register_global_object_8076D820);
    R(0) = gm_u8(R(28) + 336);
    R(0) = (int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(2, R(29) + 4);
        R(3) = R(27) + 232;
        LFS(1, R(29) + 36);
        R(0) = 1;
        LFS(0, R(29) + 40);
        STFS(sp + 8, 2);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
        STFS(R(3) + 4, 2);
        STFS(R(3) + 8, 1);
        STFS(R(3) + 12, 0);
        gm_set_u8(R(28) + 336, (uint8_t)R(0));
    }
    R(11) = sp + 224;
}

/* 0x8088C2B0: the profile's build (PALM_TREE): new daPalmTree_c, its constructor inlined (the vtable 0x80977094) */
static void pt_build(GM_CTX) {
    I2_FN(0x8088C2B0u);
    R(3) = 1376;
    BL(0x8088C2CCu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8088C2DCu, hle___ct__13dStageActor_cFv);
        R(3) = R(31) + 916;
        R(4) = PT_VTABLE;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x8088C2F0u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 944, R(0));
        R(3) = R(31) + 948;
        BL(0x8088C300u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, R(31) + 1012);
        R(3) = R(30);
        BL(0x8088C30Cu, hle___ct__Q23m3d6fanm_cFv);
        R(4) = PT_DATA_1528;
        gm_set_u32(R(30) + 0, R(4));
        R(3) = PT_DATA_7168;
        gm_set_u32(R(31) + 1068, R(3));
        R(3) = R(31) + 1076;
        R(5) = D_807D6860;
        gm_set_u32(R(31) + 1072, R(31));
        R(4) = STANDONTOPCOLLIDER___CT;
        R(6) = 96;
        R(7) = 3;
        BL(0x8088C348u, __construct_array_802DC9A0);
    }
    R(3) = R(31);
}

/* 0x8088C370: a state interface (nothing else in its vtable)'s destructor (this, flags; vtable 0x80977168) (by use) */
static void pt_stateIf7168_dtor(GM_CTX) {
    I2_FN(0x8088C370u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x8088C398u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x8088C3B0: not read further (by use): calls PSMTXCopy_801C0500, PSMTXTrans_801C0BD0, PSMTXConcat_801C0540; fields + 4 */
static void pt_8c3b0(GM_CTX) {
    I2_FN(0x8088C3B0u);
    gptr sp = gm_frame_sp;
    cr_cmp_u(ctx, 0, R(4), 0x1u);
    NV_R(31, R(5));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        { uint32_t a_ = sp; R(4) = a_ + 0x38u; ctx->xer_ca = R(4) < a_; }
        CR0(ctx, R(4));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(5) + 0);
            BL(0x8088C3E4u, PSMTXCopy_801C0500);
        }
        R(3) = 0x80940000u;
        R(4) = gm_u32(R(30) + FB_PARAM);
        LFS(2, F_0_A6E0);
        R(3) = sp + 8;
        LFS(1, R(4) + 1364);
        FU(3) = FU(2);
        BL(0x8088C400u, PSMTXTrans_801C0BD0);
        R(3) = sp + 56;
        R(4) = sp + 8;
        R(5) = R(3);
        BL(0x8088C410u, PSMTXConcat_801C0540);
        R(4) = gm_u32(R(31) + 0);
        R(3) = sp + 56;
        BL(0x8088C41Cu, PSMTXCopy_801C0500);
    }
}

/* 0x8088C440: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BF0__Q23m3d5mdl_cFv, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. (by use) */
static void pt_createModel_c440(GM_CTX) {
    I2_FN(0x8088C440u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, PT_RO_A6E0);
    NV_R(28, R(3));
    R(3) = R(3) + 916;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x8088C484u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(30, 0x80970000u);
    R(5) = PT_DATA_7074;
    R(4) = R(30) + 28808;
    R(3) = R(3) + 4;
    BL(0x8088C4A4u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 944, R(3));
    R(3) = R(28) + 944;
    R(4) = R(30) + 28808;
    BL(0x8088C4B4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 948;
    R(4) = sp + 16;
    R(5) = R(28) + 916;
    R(6) = 37;
    R(7) = 1;
    R(8) = 0;
    BL(0x8088C4D8u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 948;
    BL(0x8088C4E0u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(4) = gm_u32(R(29) + 20);
    R(3) = R(28) + 944;
    BL(0x8088C4ECu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1012;
    R(4) = sp + 12;
    gm_set_u32(sp + 12, R(30));
    R(5) = sp + 8;
    R(6) = R(28) + 916;
    R(7) = 0;
    BL(0x8088C510u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 20, R(31));
    R(3) = R(28) + 1012;
    R(4) = R(28) + 948;
    R(5) = sp + 20;
    R(6) = 0;
    BL(0x8088C528u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(29) + 0);
    R(3) = R(28) + 948;
    R(4) = R(28) + 1012;
    BL(0x8088C538u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(29) + 48);
    R(3) = R(28) + 1012;
    BL(0x8088C544u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(3) = R(28) + 916;
    BL(0x8088C54Cu, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x8088C570: not read further (by use): calls __ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl, fn_8025C470, PSMTXScale_801C0C60, fn_8023CFA0; fields + 952 */
static void pt_8c570(GM_CTX) {
    I2_FN(0x8088C570u);
    gptr sp = gm_frame_sp;
    NV_R(30, 0);
    NV_R(29, R(4));
    NV_R(31, gm_u32(R(3) + 952));
    if (CMPS(R(31), 0) != 0) {
        R(3) = R(31);
        R(4) = D_802F8FF0;
        gm_set_u32(sp + 8, R(4));
        R(4) = sp + 8;
        R(12) = gm_u32(R(31) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        { ctx->lr = 0x8088C5C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            NV_R(30, 1);
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    R(3) = sp + 64;
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(31);
    } else {
        R(4) = 0;
    }
    R(5) = 1;
    BL(0x8088C5ECu, hle___ct__Q44nw4r3g3d6ScnMdl15CopiedMatAccessFPQ34nw4r3g3d6ScnMdlUl);
    R(3) = sp + 64;
    R(4) = 0;
    BL(0x8088C5F8u, hle_fn_8025C470);
    gm_set_u32(sp + 12, R(3));
    R(3) = sp + 16;
    LFS(3, R(29) + 8);
    LFS(2, R(29) + 4);
    LFS(1, R(29) + 0);
    BL(0x8088C610u, PSMTXScale_801C0C60);
    R(3) = sp + 12;
    R(5) = sp + 16;
    R(4) = 0;
    BL(0x8088C620u, hle_fn_8023CFA0);
}

/* 0x8088C640: probably an animation bound (bind / bindAnim); calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf (by use) */
static void pt_setAnim_c640(GM_CTX) {
    I2_FN(0x8088C640u);
    gptr sp = gm_frame_sp;
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(6) = PT_RO_A6F4;
    FU(31) = FU(2);
    R(4) = gm_u32(R(6) + R(0));
    FU(30) = FU(1);
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(3) + 944;
    BL(0x8088C684u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(6) = R(31);
    R(3) = R(30) + 1012;
    R(4) = R(30) + 948;
    R(5) = sp + 8;
    BL(0x8088C69Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FU(1) = FU(30);
    R(3) = R(30) + 948;
    R(4) = R(30) + 1012;
    BL(0x8088C6ACu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    FU(1) = FU(31);
    R(3) = R(30) + 1012;
    BL(0x8088C6B8u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x8088C6E0: probably the model's matrix (setDrawMatrix / calcWorld); calls PSMTXTrans_801C0BD0, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d, calcWorld__Q23m3d5mdl_cFb; fields + 172, + 176, + 180 (by use) */
static void pt_calcModel_c6e0(GM_CTX) {
    I2_FN(0x8088C6E0u);
    NV_R(31, R(3));
    LFS(1, R(3) + AC_POS_X);
    LFS(2, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_Z);
    R(3) = R(3) + 124;
    BL(0x8088C708u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 948;
    R(4) = R(31) + 124;
    BL(0x8088C714u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 948;
    R(4) = R(31) + AC_SCALE_X;
    BL(0x8088C720u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 948;
    R(4) = 0;
    BL(0x8088C72Cu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x8088C740: probably an effect created; calls getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, fn_8016F130, createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c (by use) */
static void pt_effect_c740(GM_CTX) {
    I2_FN(0x8088C740u);
    gptr sp = gm_frame_sp;
    R(3) = R(3) + 948;
    R(5) = sp + 24;
    NV_R(31, R(4));
    R(4) = 4;
    BL(0x8088C764u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 24;
    R(4) = sp + 8;
    BL(0x8088C770u, hle_fn_8016F130);
    R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
    R(3) = PT_RO_A700;
    R(5) = sp + 8;
    R(3) = gm_u32(R(3) + R(0));
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x8088C794u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x8088C7B0: not read further (by use): calls CosFIdx__Q24nw4r4mathFf, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d */
static void pt_8c7b0(GM_CTX) {
    I2_FN(0x8088C7B0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    R(0) = 8192;
    NV_R(29, PT_RO_A6E0);
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    NV_R(27, R(3));
    FU(29) = FU(1);
    LFS(31, R(29) + 52);
    { uint32_t ea_ = (R(4) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(29) + 56);
    FS(1, F(0) * F(1));
    BL(0x8088C80Cu, hle_CosFIdx__Q24nw4r4mathFf);
    FU(2) = FU(31);
    NV_R(28, R(27) + 1076);
    LFS(0, R(29) + 60);
    FU(3) = FU(29);
    FU(4) = FU(31);
    R(3) = R(28);
    FS(5, F(2) / F(1));
    LFS(1, R(29) + 0);
    LFS(2, R(29) + 64);
    R(4) = R(27);
    R(5) = 0;
    R(6) = 1;
    FS(30, F(0) + F(5));
    R(7) = 0;
    FU(5) = FU(31) ^ 0x8000000000000000ull;
    BL(0x8088C84Cu, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    LFS(0, R(29) + 64);
    NV_R(31, 0x20000u);
    LFS(3, R(29) + 0);
    R(0) = R(31) + 384;
    FU(1) = FU(31);
    R(0) = R(0) | 0xC00u;
    NV_R(30, 10);
    FU(4) = FU(30);
    FU(5) = FU(3);
    gm_set_u8(R(28) + 71, (uint8_t)R(30));
    FS(2, F(0) + F(29));
    gm_set_u32(R(28) + 60, R(0));
    R(4) = R(27);
    R(3) = R(28) + 96;
    R(5) = -8192;
    R(6) = 1;
    R(7) = 0;
    BL(0x8088C894u, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    LFS(0, R(29) + 64);
    R(0) = R(31) + 256;
    LFS(3, R(29) + 0);
    R(0) = R(0) | 0x800u;
    FU(1) = FU(31) ^ 0x8000000000000000ull;
    gm_set_u8(R(28) + 167, (uint8_t)R(30));
    FU(4) = FU(3);
    R(4) = R(27);
    FS(2, F(0) + F(29));
    gm_set_u32(R(28) + 156, R(0));
    FU(5) = FU(30) ^ 0x8000000000000000ull;
    R(3) = R(28) + 192;
    R(5) = 8192;
    R(6) = 1;
    R(7) = 0;
    BL(0x8088C8D4u, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    R(0) = R(31) + 128;
    gm_set_u8(R(28) + 263, (uint8_t)R(30));
    R(0) = R(0) | 0x400u;
    gm_set_u32(R(28) + 252, R(0));
    { uint32_t ea_ = (uint32_t)sp + 88; psq_l(ctx, base, 31, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 80; ctx->f[31].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 72; psq_l(ctx, base, 30, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 64; ctx->f[30].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 29, ea_, 0, 0); }
    { uint32_t ea_ = (uint32_t)sp + 48; ctx->f[29].u = ld64(base, ea_); }
    R(11) = sp + 48;
}

/* 0x8088C920: not read further (by use): calls addToList__13BasicColliderFv */
static void pt_8c920(GM_CTX) {
    I2_FN(0x8088C920u);
    NV_R(31, R(3) + 1076);
    NV_R(30, R(3) + 1364);
    for (;;) {
        R(3) = R(31);
        BL(0x8088C944u, addToList__13BasicColliderFv_800DAE80);
        NV_R(31, R(31) + 96);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x8088C970: not read further (by use): no calls */
static void pt_8c970(GM_CTX) {
    I2_FN(0x8088C970u);
    NV_R(31, R(3) + 1076);
    NV_R(30, R(3) + 1364);
    for (;;) {
        R(12) = gm_u32(R(31) + 0);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        { ctx->lr = 0x8088C9A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, R(31) + 96);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x8088C9D0: not read further (by use): calls fn_800DAED0 */
static void pt_8c9d0(GM_CTX) {
    I2_FN(0x8088C9D0u);
    NV_R(31, R(3) + 1076);
    NV_R(30, R(3) + 1364);
    for (;;) {
        R(3) = R(31);
        BL(0x8088C9F4u, fn_800DAED0);
        NV_R(31, R(31) + 96);
        if (CMPU(R(31), R(30)) >= 0) break;
        GM_LOOP();
    }
}

/* 0x8088CA20: not read further (by use): calls fn_8013AAA0, fn_8012DBE0, testFlag__10daPlBase_cFi */
static void pt_8ca20(GM_CTX) {
    I2_FN(0x8088CA20u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    NV_R(29, R(3));
    NV_R(30, R(4));
    R(5) = R(3) + 1368;
    R(6) = R(3) + 1372;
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
    NV_R(24, R(3) + 1076);
    NV_R(23, R(3) + 1364);
    NV_R(25, 0);
    NV_R(26, 1);
    NV_R(28, 4);
    for (;;) {
        NV_R(22, gm_u32(R(24) + 16));
        for (;;) {
            if (CMPS(R(22), 0) == 0) break;
            GM_LOOP();
            NV_R(27, gm_u32(R(22) + 4));
            NV_R(21, 0);
            R(0) = gm_u8(R(27) + 908);
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            int skip_48 = 0;
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(27) + 96);
                R(3) = R(27);
                R(12) = gm_u32(R(12) + 108);
                ctx->ctr = R(12);
                { ctx->lr = 0x8088CAACu; ppc_call_indirect(ctx, base, ctx->ctr); }
                NV_R(31, gm_u8(R(3) + 0));
                NV_R(31, (int8_t)R(31));
                if (CMPU(R(31), 0x4u) >= 0) {
                    skip_48 = 1;
                }
                if (!skip_48) {
                    R(3) = R(27);
                    BL(0x8088CAC4u, hle_fn_8013AAA0);
                    if (CMPS(R(3), 0) != 0) {
                        skip_48 = 1;
                    }
                    if (!skip_48) {
                        { uint32_t s_ = R(31) & 63; R(0) = s_ > 31 ? 0 : R(26) << s_; }
                        NV_R(21, R(27));
                        R(3) = R(27);
                        NV_R(25, R(25) | R(0));
                        BL(0x8088CAE0u, hle_fn_8012DBE0);
                        if (CMPS(R(3), 0) == 0) {
                            skip_48 = 1;
                        }
                        if (!skip_48) {
                            R(12) = gm_u32(R(3) + 96);
                            R(12) = gm_u32(R(12) + 108);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x8088CAF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            R(0) = gm_u8(R(3) + 0);
                            R(0) = (int8_t)R(0);
                            if (CMPU(R(0), 0x4u) >= 0) {
                                skip_48 = 1;
                            }
                            if (!skip_48) {
                                { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(26) << s_; }
                                NV_R(25, R(25) | R(0));
                                skip_48 = 1;
                            }
                        }
                    }
                }
            }
            if (!skip_48) {
                if (CMPU(R(0), 0x2u) == 0) {
                    R(12) = gm_u32(R(27) + 96);
                    R(3) = R(27);
                    R(12) = gm_u32(R(12) + 108);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8088CB30u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    NV_R(31, gm_u8(R(3) + 0));
                    NV_R(31, (int8_t)R(31));
                    if (CMPU(R(31), 0x4u) < 0) {
                        { uint32_t s_ = R(31) & 63; R(0) = s_ > 31 ? 0 : R(26) << s_; }
                        NV_R(21, R(27));
                        NV_R(25, R(25) | R(0));
                    } else {
                        NV_R(25, R(25) | 0x10u);
                    }
                }
            }
            if (CMPS(R(21), 0) != 0) {
                NV_R(27, R(29) + R(31));
                R(0) = gm_u8(R(27) + 1368);
                if (CMPS(R(0), 0) == 0) {
                    R(3) = R(21);
                    R(4) = 28;
                    BL(0x8088CB78u, hle_testFlag__10daPlBase_cFi);
                    if (CMPS(R(3), 0) != 0) {
                        gm_set_u32(R(30) + 0, R(26));
                        gm_set_u8(R(27) + 1368, (uint8_t)R(28));
                    }
                }
            }
            NV_R(22, gm_u32(R(22) + 12));
        }
        NV_R(24, R(24) + 96);
        if (CMPU(R(24), R(23)) >= 0) break;
        GM_LOOP();
    }
    R(11) = sp + 64;
    R(3) = R(25);
}

/* 0x8088CBC0: daPalmTree_c::create (vtable 0x80977094 + 0x8) */
static void pt_create(GM_CTX) {
    I2_FN(0x8088CBC0u);
    gptr sp = gm_frame_sp;
    NV_R(31, PT_RO_A6E0);
    NV_R(30, R(3));
    LFS(4, R(31) + 48);
    LFS(3, R(31) + 0);
    LFS(2, R(31) + 68);
    LFS(1, R(31) + 72);
    LFS(0, R(31) + 76);
    STFS(R(3) + AC_SCALE_X, 4);
    STFS(R(3) + AC_SCALE_Y, 4);
    STFS(R(3) + AC_SCALE_Z, 4);
    STFS(R(3) + 800, 3);
    STFS(R(3) + 804, 2);
    STFS(R(3) + 792, 1);
    STFS(R(3) + 796, 0);
    BL(0x8088CC1Cu, hle_fn_2_11EC90);
    R(4) = gm_u32(R(30) + FB_PARAM);
    R(0) = 0x43300000u;
    gm_set_u32(sp + 24, R(0));
    R(3) = R(30);
    R(0) = rotl32(R(4), 4) & 0x70u;
    { uint32_t ea_ = (R(31) + 88); FU(3) = ld64(base, ea_); }
    gm_set_u32(sp + 28, R(0));
    R(4) = sp + 8;
    LFS(2, R(31) + 80);
    { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
    LFS(0, R(31) + 84);
    FS(31, F(1) - F(3));
    LFS(1, R(31) + 48);
    FS(2, F(31) - F(2));
    FS(0, F(31) * F(0));
    STFS(R(30) + 1364, 2);
    STFS(sp + 8, 1);
    STFS(sp + 12, 0);
    STFS(sp + 16, 1);
    BL(0x8088CC6Cu, hle_fn_2_11EDC0);
    LFS(0, R(31) + 72);
    R(3) = R(30);
    FS(1, F(0) + F(31));
    BL(0x8088CC7Cu, hle_fn_2_11F000);
    R(3) = R(30);
    BL(0x8088CC84u, hle_fn_2_11F170);
    R(3) = R(30) + 948;
    R(4) = R(30) + 1068;
    BL(0x8088CC90u, hle_fn_8016A000);
    R(3) = R(30);
    BL(0x8088CC98u, hle_fn_2_11EF30);
    { uint32_t ea_ = (uint32_t)sp + 56; psq_l(ctx, base, 31, ea_, 0, 0); }
    R(3) = 1;
}

/* 0x8088CCC0: daPalmTree_c::execute (vtable 0x80977094 + 0x20) */
static void pt_execute(GM_CTX) {
    I2_FN(0x8088CCC0u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    NV_R(29, R(3));
    BL(0x8088CCE4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
        return;
    }
    R(12) = gm_u32(R(29) + 948);
    R(3) = R(29) + 948;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x8088CD08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x8088CD10u, hle_fn_2_11EF30);
    R(0) = 0;
    gm_set_u32(sp + 8, R(0));
    R(3) = R(29);
    R(4) = sp + 8;
    BL(0x8088CD24u, hle_fn_2_11F270);
    R(0) = gm_u32(sp + 8);
    NV_R(31, R(3));
    R(4) = gm_u8(R(29) + 1372);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    int skip_49 = 0;
    if (!CR_BIT(ctx, 2)) {
        R(4) = 2;
        NV_R(30, 1);
        skip_49 = 1;
    }
    if (!skip_49) {
        if (CMPU(R(3), R(4)) != 0) {
            R(4) = 1;
            NV_R(30, 0);
            skip_49 = 1;
        }
        if (!skip_49) {
            R(4) = 3;
        }
    }
    if (CMPU(R(4), 0x3u) < 0) {
        R(3) = 0x80940000u;
        R(5) = 0x80940000u;
        LFS(1, F_0_A70C);
        R(3) = R(29);
        LFS(2, F_1_A708);
        R(5) = 1;
        BL(0x8088CD80u, hle_fn_2_11EE90);
        R(3) = R(29);
        R(4) = R(30);
        BL(0x8088CD8Cu, hle_fn_2_11EF90);
        R(4) = 0x80430000u;
        R(3) = sp + 16;
        NV_R(30, gm_u32(DAUDIO_G_PSNDOBJMAP));
        R(4) = R(29) + AC_POS_X;
        BL(0x8088CDA0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(30);
        R(5) = sp + 16;
        R(4) = 709;
        R(6) = 0;
        BL(0x8088CDB4u, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
    }
    gm_set_u8(R(29) + 1372, (uint8_t)R(31));
    R(3) = R(29) + 1012;
    BL(0x8088CDC0u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 0x80940000u;
        R(4) = 0x80940000u;
        LFS(1, F_0_A70C);
        R(3) = R(29);
        LFS(2, F_1_A708);
        R(4) = 0;
        R(5) = 0;
        BL(0x8088CDE8u, hle_fn_2_11EE90);
    }
    R(3) = R(29);
    BL(0x8088CDF0u, hle_fn_2_11F1C0);
    R(3) = 1;
}

/* 0x8088CE10: daPalmTree_c::draw (vtable 0x80977094 + 0x2C) */
static void pt_draw(GM_CTX) {
    I2_FN(0x8088CE10u);
    { uint32_t ea_ = R(3) + 948; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8088CE2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x8088CE40: daPalmTree_c::doDelete (vtable 0x80977094 + 0x14) */
static void pt_doDelete(GM_CTX) {
    I2_FN(0x8088CE40u);
    BL(0x8088CE50u, hle_fn_2_11F220);
    R(3) = 1;
}

/* 0x8088CE70: daPalmTree_c::dtor (vtable 0x80977094 + 0x48) */
static void pt_dtor(GM_CTX) {
    I2_FN(0x8088CE70u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(5) = 96;
        R(4) = D_807D6860;
        R(6) = 3;
        R(3) = R(3) + 1076;
        BL(0x8088CEACu, __destroy_arr_802DCA98);
        { uint32_t a_ = R(30); R(3) = a_ + 0x3F4u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8088CEBCu, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 948;
        R(4) = -1;
        BL(0x8088CEC8u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 916;
        R(4) = -1;
        BL(0x8088CED4u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x8088CEE0u, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8088CEF0u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8088CF10: the profile's build (PEACH_CASTLE_BLOCK): new daPeachCastleBlock_c, its constructor inlined (the vtable 0x809771B8) */
static void pcb_build(GM_CTX) {
    I2_FN(0x8088CF10u);
    R(3) = 1960;
    BL(0x8088CF2Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x8088CF3Cu, hle___ct__5dEn_cFv);
        R(3) = R(30) + 1332;
        R(4) = DAENBLOCKMAIN_C___VT;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x8088CF50u, hle___ct__9dBg_ctr_cFv);
        R(3) = R(30) + 1688;
        R(4) = PCB_VTABLE;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x8088CF64u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1716, R(31));
        R(3) = R(30) + 1720;
        BL(0x8088CF74u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1784;
        BL(0x8088CF7Cu, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(30) + 1848, R(31));
        R(3) = D_803295D8;
        gm_set_u32(R(30) + 1852, R(3));
        R(3) = R(30) + 1864;
        gm_set_u32(R(30) + 1856, R(31));
        gm_set_u32(R(30) + 1860, R(31));
        BL(0x8088CF9Cu, hle___ct__12mAllocator_cFv);
        R(3) = D_80329578;
        gm_set_u32(R(30) + 1852, R(3));
        gm_set_u32(R(30) + 1892, R(31));
    }
    R(3) = R(30);
}

/* 0x8088CFD0: not read further (by use): no calls */
static void pcb_8cfd0(GM_CTX) {
    R(3) = DSTATEBASE_C_MNOSTATE;
}

/* 0x8088CFE0: daPeachCastleBlock_c::create (vtable 0x809771B8 + 0x8) */
static void pcb_create(GM_CTX) {
    I2_FN(0x8088CFE0u);
    NV_R(31, 0);
    NV_R(30, PCB_RO_A748);
    NV_R(29, R(3));
    LFS(0, R(30) + 4);
    R(0) = gm_u32(R(3) + FB_PARAM);
    STFS(R(3) + AC_POS_Z, 0);
    R(0) = R(0) & 0x3u;
    gm_set_u8(R(3) + 1957, (uint8_t)R(31));
    gm_set_u32(R(3) + 1948, R(0));
    BL(0x8088D024u, hle_fn_2_11FB20);
    LFS(4, R(30) + 8);
    LFS(7, R(29) + AC_POS_X);
    LFS(6, R(29) + AC_POS_Y);
    LFS(5, R(29) + AC_POS_Z);
    R(11) = DAENBLOCKMAIN_C_OPHYSICSCALLBACK;
    LFS(3, R(30) + 12);
    R(10) = DAENBLOCKMAIN_C_OPHYSICSCA_0E70;
    LFS(2, R(30) + 16);
    R(9) = DAENBLOCKMAIN_C_OPHYSICSCA_1010;
    LFS(1, R(30) + 20);
    R(4) = R(29);
    LFS(0, R(30) + 24);
    R(3) = R(29) + 1332;
    STFS(R(29) + 1936, 7);
    R(5) = R(29) + 1896;
    R(7) = gm_u8(R(29) + 911);
    R(8) = R(29) + 1924;
    STFS(R(29) + 1940, 6);
    R(6) = 3;
    STFS(R(29) + 1944, 5);
    STFS(R(29) + AC_SCALE_X, 4);
    STFS(R(29) + AC_SCALE_Y, 4);
    STFS(R(29) + AC_SCALE_Z, 4);
    STFS(R(29) + 1924, 4);
    STFS(R(29) + 1928, 4);
    STFS(R(29) + 1932, 4);
    STFS(R(29) + 1896, 3);
    STFS(R(29) + 1900, 2);
    STFS(R(29) + 1904, 1);
    STFS(R(29) + 1908, 0);
    gm_set_u32(R(29) + 1912, R(11));
    gm_set_u32(R(29) + 1916, R(10));
    gm_set_u32(R(29) + 1920, R(9));
    BL(0x8088D0B8u, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(0) = 608;
    gm_set_u32(R(29) + 1540, R(0));
    R(3) = R(29);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(4) = PCB_SID_WAIT;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x8088D0DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 1332;
    BL(0x8088D0E4u, hle_entry__9dBg_ctr_cFv);
    R(0) = 1;
    gm_set_u32(R(29) + 308, R(0));
    LFS(1, R(29) + AC_POS_Y);
    R(3) = R(29);
    BL(0x8088D0F8u, blockInit__15daEnBlockMain_cFf_80021690);
    gm_set_u8(R(29) + 1674, (uint8_t)R(31));
    R(3) = R(29);
    BL(0x8088D104u, hle_fn_2_11F9F0);
    LFS(0, R(30) + 24);
    R(3) = 1;
    STFS(R(29) + 800, 0);
    STFS(R(29) + 804, 0);
}

/* 0x8088D130: daPeachCastleBlock_c::execute (vtable 0x809771B8 + 0x20) */
static void pcb_execute(GM_CTX) {
    I2_FN(0x8088D130u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x8088D158u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1332;
    BL(0x8088D160u, hle_calc__9dBg_ctr_cFv);
    R(3) = R(31);
    BL(0x8088D168u, hle_fn_2_11FA50);
    R(3) = R(31);
    BL(0x8088D170u, blockUpdate__15daEnBlockMain_cFv_800217B0);
    R(12) = gm_u32(R(31) + 1852);
    R(3) = R(31) + 1852;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8088D184u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(31, gm_u32(sp + 12));
    R(3) = 1;
}

/* 0x8088D1A0: daPeachCastleBlock_c::draw (vtable 0x809771B8 + 0x2C) */
static void pcb_draw(GM_CTX) {
    I2_FN(0x8088D1A0u);
    { uint32_t ea_ = R(3) + 1720; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8088D1BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x8088D1D0: daPeachCastleBlock_c::doDelete (vtable 0x809771B8 + 0x14) */
static void pcb_doDelete(GM_CTX) {
    I2_FN(0x8088D1D0u);
    R(3) = R(3) + 1332;
    BL(0x8088D1E4u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x8088D200: probably the model's matrix (setDrawMatrix / calcWorld); calls fn_80064AF0, PSMTXTrans_801C0BD0, applyRotationY__4mMtxFPs, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf, setScale__Q23m3d5mdl_cFP7Point3d, calcWorld__Q23m3d5mdl_cFb; fields + 172, + 176, + 180, + 256, + 258, + 260, + 1957 (by use) */
static void pcb_calcModel_d200(GM_CTX) {
    I2_FN(0x8088D200u);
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
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_X));
    st16(base, sp + 12, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Y));
    st16(base, sp + 14, R(0));
    R(0) = (int16_t)ld16(base, (R(3) + AC_ANGLE_Z));
    R(3) = sp + 20;
    st16(base, sp + 16, R(0));
    BL(0x8088D254u, hle_fn_80064AF0);
    R(3) = 0x80940000u;
    LFS(0, sp + 24);
    LFS(2, F_16_A75C);
    R(3) = R(31) + 124;
    LFS(3, sp + 28);
    FS(2, F(2) + F(0));
    LFS(1, sp + 20);
    BL(0x8088D274u, PSMTXTrans_801C0BD0);
    R(0) = ld16(base, sp + 14);
    R(3) = R(31) + 124;
    st16(base, sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x8088D288u, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u8(R(31) + 1957);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31) + 1720;
        R(4) = R(31) + 124;
        BL(0x8088D2A0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
        R(3) = R(31) + 1720;
        R(4) = R(31) + AC_SCALE_X;
        BL(0x8088D2ACu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
        R(3) = R(31) + 1720;
        R(4) = 0;
        BL(0x8088D2B8u, hle_calcWorld__Q23m3d5mdl_cFb);
    }
}

/* 0x8088D2D0: probably the model set up (the frame heap, RetrieveFileFromArc, GetResMdl ..); calls createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub_80064BD0, GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc ..; fields + 1720, + 1848 (by use) */
static void pcb_createModel_d2d0(GM_CTX) {
    I2_FN(0x8088D2D0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, R(3));
    R(3) = R(3) + 1688;
    R(5) = gm_u32(MHEAP_GAMEHEAPS);
    R(4) = -1;
    BL(0x8088D308u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(3) = gm_u32(R(3) - 24520);
    NV_R(30, 0x80970000u);
    R(5) = PCB_DATA_718C;
    R(4) = R(30) + 29092;
    R(3) = R(3) + 4;
    BL(0x8088D328u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1716, R(3));
    R(3) = R(29) + 1716;
    R(4) = R(30) + 29092;
    BL(0x8088D338u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1720;
    R(4) = sp + 16;
    R(5) = R(29) + 1688;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x8088D35Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1720;
    BL(0x8088D364u, hle_sub_80064BD0);
    R(3) = R(29) + 1716;
    R(4) = R(30) + 29092;
    BL(0x8088D370u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 1848, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(29) + 1688;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1852;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(31));
    BL(0x8088D398u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(0) = gm_u32(R(29) + 1848);
    R(3) = R(29) + 1852;
    gm_set_u32(sp + 20, R(0));
    R(4) = R(29) + 1720;
    R(5) = sp + 20;
    R(6) = 0;
    R(7) = 0;
    BL(0x8088D3B8u, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(12) = gm_u32(R(29) + 1720);
    R(3) = R(29) + 1720;
    R(4) = R(29) + 1852;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x8088D3D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80940000u;
    R(3) = R(29) + 1852;
    LFS(1, F_0_A760);
    R(4) = 0;
    BL(0x8088D3E4u, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
    R(4) = 0x80940000u;
    R(3) = R(29) + 1852;
    LFS(1, F_1_A750);
    R(4) = 0;
    BL(0x8088D3F8u, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
    R(3) = R(29) + 1688;
    BL(0x8088D400u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x8088D420: not read further (by use): calls blockResult__15daEnBlockMain_cFv, fn_2_120890_8088E040; fields + 96, + 172, + 176, + 180, + 916, + 1677 */
static void pcb_8d420(GM_CTX) {
    I2_FN(0x8088D420u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x8088D448u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = PCB_SID_WAIT;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8088D460u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x8088D478u, blockResult__15daEnBlockMain_cFv_800212C0);
        R(0) = R(3) & 0xFFu;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            if (CMPU(R(0), 0x1u) == 0) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = DAENBLOCKMAIN_C_STATEID_UPMOVE;
                ctx->ctr = R(12);
                { ctx->lr = 0x8088D4A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = 2;
                R(0) = 0;
                gm_set_u8(R(31) + 1674, (uint8_t)R(3));
                gm_set_u8(R(31) + 1673, (uint8_t)R(0));
            } else {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = DAENBLOCKMAIN_C_STATEID_DOWNMOVE;
                ctx->ctr = R(12);
                { ctx->lr = 0x8088D4D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = 1;
                gm_set_u8(R(31) + 1674, (uint8_t)R(0));
                gm_set_u8(R(31) + 1673, (uint8_t)R(0));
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
                R(3) = 0x80940000u;
                LFS(0, F_8);
                FS(0, F(1) + F(0));
                STFS(sp + 12, 0);
            } else {
                R(3) = 0x80940000u;
                LFS(0, F_8);
                FS(0, F(1) - F(0));
                STFS(sp + 12, 0);
            }
            R(3) = 0x809A0000u;
            R(3) = gm_u32(R(3) - 7904);
            BL(0x8088D534u, hle_fn_2_120890);
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x8088D560: not read further (by use): no calls; fields + 96, + 1584 */
static void pcb_8d560(GM_CTX) {
    LFS(0, R(3) + 1584);
    R(0) = 0;
    STFS(R(3) + AC_POS_Y, 0);
    R(4) = PCB_SID_WAIT;
    gm_set_u8(R(3) + 1653, (uint8_t)R(0));
    gm_set_u8(R(3) + 1654, (uint8_t)R(0));
    gm_set_u8(R(3) + 1655, (uint8_t)R(0));
    gm_set_u8(R(3) + 1656, (uint8_t)R(0));
    gm_set_u8(R(3) + 1674, (uint8_t)R(0));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x8088D5A0: not read further (by use): calls pcb_8d560; fields + 176, + 1584 */
static void pcb_8d5a0(GM_CTX) {
    LFS(1, R(3) + 1584);
    LFS(0, R(3) + AC_POS_Y);
    if (!wm_fge(GM_PASS, 1, 0)) return;
    hle_fn_2_11FDB0(ctx, base); return;
}

/* 0x8088D5B8: (empty; no StateID or vtable here refers to it) (by use) */
static void pcb_noop_8d5b8(GM_CTX) {
    return;
}

/* 0x8088D5C0: not read further (by use): calls pcb_8d560; fields + 176, + 1584 */
static void pcb_8d5c0(GM_CTX) {
    LFS(1, R(3) + 1584);
    LFS(0, R(3) + AC_POS_Y);
    if (!wm_fle(GM_PASS, 1, 0)) return;
    hle_fn_2_11FDB0(ctx, base); return;
}

/* 0x8088D5D8: (empty; no StateID or vtable here refers to it) (by use) */
static void pcb_noop_8d5d8(GM_CTX) {
    return;
}

/* 0x8088D5E0: (empty; no StateID or vtable here refers to it) (by use) */
static void pcb_noop_8d5e0(GM_CTX) {
    return;
}

/* 0x8088D5F0: (empty; no StateID or vtable here refers to it) (by use) */
static void pcb_noop_8d5f0(GM_CTX) {
    return;
}

/* 0x8088D600: a tail call to fn_2_11FC70_8088D420 (no StateID or vtable here refers to it) (by use) */
static void pcb_thunk_8d600(GM_CTX) {
    hle_fn_2_11FC70(ctx, base); return;
}

/* 0x8088D610: daPeachCastleBlock_c::initializeState_HitEnd (its StateID's, sinit) */
static void pcb_initializeState_HitEnd(GM_CTX) {
    return;
}

/* 0x8088D620: daPeachCastleBlock_c::finalizeState_HitEnd (its StateID's, sinit) */
static void pcb_finalizeState_HitEnd(GM_CTX) {
    return;
}

/* 0x8088D630: daPeachCastleBlock_c::executeState_HitEnd (its StateID's, sinit) */
static void pcb_executeState_HitEnd(GM_CTX) {
    return;
}

/* 0x8088D640: daPeachCastleBlock_c::dtor (vtable 0x809771B8 + 0x48) */
static void pcb_dtor(GM_CTX) {
    I2_FN(0x8088D640u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1852;
        BL(0x8088D670u, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(30) + 1784;
        R(4) = -1;
        BL(0x8088D67Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1720;
        R(4) = -1;
        BL(0x8088D688u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1688;
        R(4) = -1;
        BL(0x8088D694u, __dt__16dHeapAllocator_cFv_80069060);
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 1332;
            R(4) = -1;
            BL(0x8088D6A8u, hle___dt__9dBg_ctr_cFv);
            R(3) = R(30);
            R(4) = 0;
            BL(0x8088D6B4u, hle___dt__5dEn_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8088D6C4u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8088D6E0: the unit's static init: its StateIDs (sFStateID_c, __register_global_object) */
static void pcb_sinit(GM_CTX) {
    I2_FN(0x8088D6E0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 112;
    NV_R(30, PCB_PROFILE);
    R(5) = R(30) + 816;
    R(11) = gm_u32(R(30) + 816);
    R(4) = R(30) + 828;
    R(3) = R(30) + 840;
    R(10) = gm_u32(R(5) + 4);
    NV_R(29, PCB_BSS_E060);
    R(9) = gm_u32(R(5) + 8);
    NV_R(27, R(30) + 888);
    R(8) = gm_u32(R(30) + 828);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(30) + 840);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(sp + 44, R(11));
    gm_set_u32(sp + 48, R(10));
    gm_set_u32(sp + 52, R(9));
    gm_set_u32(sp + 56, R(8));
    gm_set_u32(sp + 60, R(7));
    gm_set_u32(sp + 64, R(6));
    gm_set_u32(sp + 68, R(5));
    gm_set_u32(sp + 72, R(4));
    gm_set_u32(sp + 76, R(0));
    BL(0x8088D760u, hle_fn_2_11F820);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(29) + 12;
    BL(0x8088D770u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 12;
    NV_R(27, gm_u32(sp + 68));
    NV_R(28, gm_u32(sp + 72));
    R(12) = gm_u32(sp + 76);
    R(6) = PCB_DATA_7544;
    R(11) = gm_u32(sp + 56);
    R(10) = gm_u32(sp + 60);
    R(9) = gm_u32(sp + 64);
    NV_R(31, PCB_DATA_7578);
    R(8) = gm_u32(sp + 44);
    R(4) = D_8088D920;
    R(7) = gm_u32(sp + 48);
    R(5) = R(29) + 0;
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(28));
    gm_set_u32(R(3) + 20, R(12));
    gm_set_u32(R(3) + 24, R(11));
    gm_set_u32(R(3) + 28, R(10));
    gm_set_u32(R(3) + 32, R(9));
    gm_set_u32(R(3) + 36, R(8));
    gm_set_u32(R(3) + 40, R(7));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(29) + 12, R(6));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x8088D7E4u, __register_global_object_8076D820);
    R(3) = R(30) + 852;
    R(6) = R(30) + 864;
    R(5) = R(30) + 876;
    NV_R(28, gm_u32(R(30) + 852));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(30) + 924;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 80;
    R(10) = gm_u32(R(30) + 864);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(30) + 876);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 8, R(28));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x8088D844u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 80;
    NV_R(30, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(11) = gm_u32(sp + 40);
    R(7) = R(28);
    R(10) = gm_u32(sp + 20);
    R(4) = D_8088D8C0;
    R(9) = gm_u32(sp + 24);
    R(5) = R(29) + 64;
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 80, R(31));
    gm_set_u32(R(3) + 12, R(30));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8088D8A4u, __register_global_object_8076D820);
    R(11) = sp + 112;
}

/* 0x8088DC60: the profile's build (PEACH_CASTLE_SEQUENCE_MGR): new daPeachCastleSequenceMgr_c, its constructor inlined */
static void pcsm_build(GM_CTX) {
    I2_FN(0x8088DC60u);
    R(3) = 920;
    BL(0x8088DC74u, hle_AllocateMemoryBlock);
    if (CMPS(R(3), 0) != 0) {
        BL(0x8088DC80u, hle_fn_2_120510);
    }
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void o14_selftest(GM_CTX);       /* (below: RT_GM_SELFTEST=obj14) */
GM_HLE_INT (fn_2_10F150, A(0), OK_SIZE) { ok_build(GM_PASS); }
GM_HLE_INT (fn_2_10F250, A(0), OK_SIZE) { ok_create(GM_PASS); }
GM_HLE_VOID(fn_2_10F510, A(0), OK_SIZE) { ok_createModel_ccc0(GM_PASS); }
GM_HLE_INT (fn_2_10F6A0, A(0), OK_SIZE) { ok_preExecute(GM_PASS); }
GM_HLE_VOID(fn_2_10F8A0, A(0), OK_SIZE) { ok_7d050(GM_PASS); }
GM_HLE_VOID(fn_2_10F990, A(0), OK_SIZE) { ok_execute(GM_PASS); }
GM_HLE_VOID(fn_2_10FD20, A(0), OK_SIZE) { ok_calcModel_d4d0(GM_PASS); }
GM_HLE_INT (fn_2_10FEF0, A(0), OK_SIZE) { ok_draw(GM_PASS); }
GM_HLE_VOID(fn_2_10FF70, A(0), OK_SIZE) { ok_postDraw(GM_PASS); }
GM_HLE_VOID(fn_2_10FF80, A(0), OK_SIZE) { ok_deleteReady(GM_PASS); }
GM_HLE_INT (fn_2_10FF90, A(0), OK_SIZE) { ok_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_10FFA0, A(0), OK_SIZE) { ok_7d750(GM_PASS); }
GM_HLE_INT (fn_2_10FFD0, A(0), OK_SIZE) { ok_7d780(GM_PASS); }
GM_HLE_VOID(fn_2_110000, A(0), OK_SIZE) { ok_7d7b0(GM_PASS); }
GM_HLE_VOID(fn_2_1100D0, A(0), OK_SIZE) { ok_7d880(GM_PASS); }
GM_HLE_VOID(fn_2_110170, A(0), OK_SIZE) { ok_7d920(GM_PASS); }
GM_HLE_INT (fn_2_1102A0, A(0), OK_SIZE) { ok_7da50(GM_PASS); }
GM_HLE_VOID(fn_2_1102B0, A(0), OK_SIZE) { ok_7da60(GM_PASS); }
GM_HLE_VOID(fn_2_1103E0, A(0), OK_SIZE) { ok_7db90(GM_PASS); }
GM_HLE_VOID(fn_2_1103F0, A(0), OK_SIZE) { ok_7dba0(GM_PASS); }
GM_HLE_VOID(fn_2_110400, A(0), OK_SIZE) { ok_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_1104A0, A(0), OK_SIZE) { ok_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_110560, A(0), OK_SIZE) { ok_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_110570, A(0), OK_SIZE) { ok_initializeState_Change(GM_PASS); }
GM_HLE_VOID(fn_2_110790, A(0), OK_SIZE) { ok_executeState_Change(GM_PASS); }
GM_HLE_VOID(fn_2_111140, A(0), OK_SIZE) { ok_finalizeState_Change(GM_PASS); }
GM_HLE_VOID(fn_2_111150, A(0), OK_SIZE) { ok_initializeState_Crash(GM_PASS); }
GM_HLE_VOID(fn_2_111400, A(0), OK_SIZE) { ok_executeState_Crash(GM_PASS); }
GM_HLE_VOID(fn_2_111420, A(0), OK_SIZE) { ok_finalizeState_Crash(GM_PASS); }
GM_HLE_VOID(fn_2_111430, A(0), OK_SIZE) { ok_initializeState_Die(GM_PASS); }
GM_HLE_VOID(fn_2_111470, A(0), OK_SIZE) { ok_executeState_Die(GM_PASS); }
GM_HLE_VOID(fn_2_111580, A(0), OK_SIZE) { ok_finalizeState_Die(GM_PASS); }
GM_HLE_VOID(fn_2_111590, A(0), OK_SIZE) { ok_initializeState_Brake(GM_PASS); }
GM_HLE_VOID(fn_2_1115A0, A(0), OK_SIZE) { ok_executeState_Brake(GM_PASS); }
GM_HLE_VOID(fn_2_111680, A(0), OK_SIZE) { ok_finalizeState_Brake(GM_PASS); }
GM_HLE_INT (fn_2_111690, A(0), OK_SIZE) { ok_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_111770, A(0), OK_SIZE) { ok_sinit(GM_PASS); }
GM_HLE_INT (fn_2_111D70, A(0), OB_SIZE) { ob_build(GM_PASS); }
GM_HLE_VOID(fn_2_111E40, A(0), OB_SIZE) { ob_createModel_f5f0(GM_PASS); }
GM_HLE_VOID(fn_2_111F10, A(0), OB_SIZE) { ob_7f6c0(GM_PASS); }
GM_HLE_VOID(fn_2_111F60, A(0), OB_SIZE) { ob_7f710(GM_PASS); }
GM_HLE_VOID(fn_2_111FC0, A(0), OB_SIZE) { ob_7f770(GM_PASS); }
GM_HLE_INT (fn_2_112010, A(0), OB_SIZE) { ob_7f7c0(GM_PASS); }
GM_HLE_VOID(original_onCreate__13daObjKinoko_cFv, A(0), OB_SIZE) { ob_create(GM_PASS); }
GM_HLE_INT (fn_2_112400, A(0), OB_SIZE) { ob_execute(GM_PASS); }
GM_HLE_INT (fn_2_1124F0, A(0), OB_SIZE) { ob_draw(GM_PASS); }
GM_HLE_INT (fn_2_112570, A(0), OB_SIZE) { ob_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_1125A0, A(0), OB_SIZE) { ob_dtor(GM_PASS); }
GM_HLE_INT (fn_2_112670, A(0), OL_SIZE) { ol_build(GM_PASS); }
GM_HLE_INT (fn_2_112750, A(0), OL_SIZE) { ol_7ff00(GM_PASS); }
GM_HLE_INT (fn_2_112760, A(0), OL_SIZE) { ol_7ff10(GM_PASS); }
GM_HLE_INT (fn_2_112770, A(0), OL_SIZE) { ol_7ff20(GM_PASS); }
GM_HLE_INT (fn_2_112780, A(0), OL_SIZE) { ol_7ff30(GM_PASS); }
GM_HLE_INT (fn_2_112790, A(0), OL_SIZE) { ol_create(GM_PASS); }
GM_HLE_VOID(fn_2_112A70, A(0), OL_SIZE) { ol_createModel_220(GM_PASS); }
GM_HLE_INT (fn_2_112D90, A(0), OL_SIZE) { ol_execute(GM_PASS); }
GM_HLE_VOID(fn_2_112ED0, A(0), OL_SIZE) { ol_calcModel_680(GM_PASS); }
GM_HLE_INT (fn_2_113010, A(0), OL_SIZE) { ol_draw(GM_PASS); }
GM_HLE_VOID(fn_2_113040, A(0), OL_SIZE) { ol_postDraw(GM_PASS); }
GM_HLE_INT (fn_2_113050, A(0), OL_SIZE) { ol_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_113080, A(0), OL_SIZE) { ol_80830(GM_PASS); }
GM_HLE_VOID(fn_2_113090, A(0), OL_SIZE) { ol_80840(GM_PASS); }
GM_HLE_VOID(fn_2_1130A0, A(0), OL_SIZE) { ol_80850(GM_PASS); }
GM_HLE_VOID(fn_2_113130, A(0), OL_SIZE) { ol_808e0(GM_PASS); }
GM_HLE_VOID(fn_2_113230, A(0), OL_SIZE) { ol_809e0(GM_PASS); }
GM_HLE_VOID(fn_2_1132E0, A(0), OL_SIZE) { ol_noop_80a90(GM_PASS); }
GM_HLE_VOID(fn_2_1132F0, A(0), OL_SIZE) { ol_80aa0(GM_PASS); }
GM_HLE_VOID(fn_2_113390, A(0), OL_SIZE) { ol_80b40(GM_PASS); }
GM_HLE_VOID(fn_2_113570, A(0), OL_SIZE) { ol_80d20(GM_PASS); }
GM_HLE_VOID(fn_2_113680, A(0), OL_SIZE) { ol_80e30(GM_PASS); }
GM_HLE_VOID(fn_2_113790, A(0), OL_SIZE) { ol_noop_80f40(GM_PASS); }
GM_HLE_VOID(fn_2_1137A0, A(0), OL_SIZE) { ol_80f50(GM_PASS); }
GM_HLE_VOID(fn_2_1137F0, A(0), OL_SIZE) { ol_80fa0(GM_PASS); }
GM_HLE_VOID(fn_2_113940, A(0), OL_SIZE) { ol_noop_810f0(GM_PASS); }
GM_HLE_VOID(fn_2_113950, A(0), OL_SIZE) { ol_81100(GM_PASS); }
GM_HLE_VOID(fn_2_1139E0, A(0), OL_SIZE) { ol_81190(GM_PASS); }
GM_HLE_VOID(fn_2_113B60, A(0), OL_SIZE) { ol_noop_81310(GM_PASS); }
GM_HLE_INT (fn_2_113B70, A(0), OL_SIZE) { ol_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_113C30, A(0), OL_SIZE) { ol_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_114370, A(0), OBL_SIZE) { obl_build(GM_PASS); }
GM_HLE_VOID(fn_2_1143A0, A(0), OBL_SIZE) { obl_ctor(GM_PASS); }
GM_HLE_VOID(fn_2_114520, A(0), OBL_SIZE) { obl_81cd0(GM_PASS); }
GM_HLE_VOID(fn_2_114540, A(0), OBL_SIZE) { obl_81cf0(GM_PASS); }
GM_HLE_VOID(fn_2_1145D0, A(0), OBL_SIZE) { obl_createModel_1d80(GM_PASS); }
GM_HLE_INT (fn_2_114710, A(0), OBL_SIZE) { obl_create(GM_PASS); }
GM_HLE_INT (fn_2_114940, A(0), OBL_SIZE) { obl_execute(GM_PASS); }
GM_HLE_VOID(fn_2_1149B0, A(0), OBL_SIZE) { obl_postExecute(GM_PASS); }
GM_HLE_VOID(fn_2_114A00, A(0), OBL_SIZE) { obl_calcModel_21b0(GM_PASS); }
GM_HLE_INT (fn_2_114AA0, A(0), OBL_SIZE) { obl_draw(GM_PASS); }
GM_HLE_INT (fn_2_114B40, A(0), OBL_SIZE) { obl_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_114B70, A(0), OBL_SIZE) { obl_82320(GM_PASS); }
GM_HLE_VOID(fn_2_114BC0, A(0), OBL_SIZE) { obl_82370(GM_PASS); }
GM_HLE_VOID(fn_2_114BD0, A(0), OBL_SIZE) { obl_82380(GM_PASS); }
GM_HLE_VOID(fn_2_114BE0, A(0), OBL_SIZE) { obl_82390(GM_PASS); }
GM_HLE_VOID(fn_2_114C20, A(0), OBL_SIZE) { obl_823d0(GM_PASS); }
GM_HLE_VOID(fn_2_114D90, A(0), OBL_SIZE) { obl_82540(GM_PASS); }
GM_HLE_VOID(fn_2_114E20, A(0), OBL_SIZE) { obl_825d0(GM_PASS); }
GM_HLE_VOID(fn_2_114E80, A(0), OBL_SIZE) { obl_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_114E90, A(0), OBL_SIZE) { obl_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_114EA0, A(0), OBL_SIZE) { obl_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_114EB0, A(0), OBL_SIZE) { obl_initializeState_BattleReady(GM_PASS); }
GM_HLE_VOID(fn_2_114F40, A(0), OBL_SIZE) { obl_finalizeState_BattleReady(GM_PASS); }
GM_HLE_VOID(fn_2_114F50, A(0), OBL_SIZE) { obl_executeState_BattleReady(GM_PASS); }
GM_HLE_VOID(fn_2_114FB0, A(0), OBL_SIZE) { obl_initializeState_Battle(GM_PASS); }
GM_HLE_VOID(fn_2_114FC0, A(0), OBL_SIZE) { obl_finalizeState_Battle(GM_PASS); }
GM_HLE_VOID(fn_2_114FD0, A(0), OBL_SIZE) { obl_executeState_Battle(GM_PASS); }
GM_HLE_VOID(fn_2_115030, A(0), OBL_SIZE) { obl_initializeState_EndDemo(GM_PASS); }
GM_HLE_VOID(fn_2_115040, A(0), OBL_SIZE) { obl_finalizeState_EndDemo(GM_PASS); }
GM_HLE_VOID(fn_2_115050, A(0), OBL_SIZE) { obl_executeState_EndDemo(GM_PASS); }
GM_HLE_INT (fn_2_1150D0, A(0), OBL_SIZE) { obl_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_115230, A(0), OBL_SIZE) { obl_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_1156F0, A(0), OM_SIZE) { om_build(GM_PASS); }
GM_HLE_VOID(fn_2_115720, A(0), OM_SIZE) { om_ctor(GM_PASS); }
GM_HLE_VOID(fn_2_115810, A(0), OM_SIZE) { om_createModel_2fc0(GM_PASS); }
GM_HLE_VOID(fn_2_115940, A(0), OM_SIZE) { om_830f0(GM_PASS); }
GM_HLE_INT (fn_2_115A10, A(0), OM_SIZE) { om_create(GM_PASS); }
GM_HLE_INT (fn_2_115B70, A(0), OM_SIZE) { om_execute(GM_PASS); }
GM_HLE_VOID(fn_2_115C30, A(0), OM_SIZE) { om_postExecute(GM_PASS); }
GM_HLE_VOID(fn_2_115C80, A(0), OM_SIZE) { om_calcModel_3430(GM_PASS); }
GM_HLE_INT (fn_2_115D00, A(0), OM_SIZE) { om_draw(GM_PASS); }
GM_HLE_INT (fn_2_115D80, A(0), OM_SIZE) { om_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_115DB0, A(0), OM_SIZE) { om_effect_3560(GM_PASS); }
GM_HLE_VOID(fn_2_115E00, A(0), OM_SIZE) { om_playSound_35b0(GM_PASS); }
GM_HLE_VOID(fn_2_115F90, A(0), OM_SIZE) { om_83740(GM_PASS); }
GM_HLE_VOID(fn_2_116090, A(0), OM_SIZE) { om_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_1160A0, A(0), OM_SIZE) { om_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_1160B0, A(0), OM_SIZE) { om_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_1160C0, A(0), OM_SIZE) { om_initializeState_MoveUp(GM_PASS); }
GM_HLE_VOID(fn_2_1160D0, A(0), OM_SIZE) { om_finalizeState_MoveUp(GM_PASS); }
GM_HLE_VOID(fn_2_1160E0, A(0), OM_SIZE) { om_executeState_MoveUp(GM_PASS); }
GM_HLE_VOID(fn_2_1160F0, A(0), OM_SIZE) { om_initializeState_MoveDown(GM_PASS); }
GM_HLE_VOID(fn_2_116100, A(0), OM_SIZE) { om_finalizeState_MoveDown(GM_PASS); }
GM_HLE_VOID(fn_2_116110, A(0), OM_SIZE) { om_executeState_MoveDown(GM_PASS); }
GM_HLE_VOID(fn_2_116120, A(0), OM_SIZE) { om_initializeState_DemoWait(GM_PASS); }
GM_HLE_VOID(fn_2_1161B0, A(0), OM_SIZE) { om_finalizeState_DemoWait(GM_PASS); }
GM_HLE_VOID(fn_2_1161C0, A(0), OM_SIZE) { om_executeState_DemoWait(GM_PASS); }
GM_HLE_VOID(fn_2_116210, A(0), OM_SIZE) { om_initializeState_DemoSt(GM_PASS); }
GM_HLE_VOID(fn_2_116240, A(0), OM_SIZE) { om_finalizeState_DemoSt(GM_PASS); }
GM_HLE_VOID(fn_2_116250, A(0), OM_SIZE) { om_executeState_DemoSt(GM_PASS); }
GM_HLE_VOID(fn_2_11633C, A(0), OM_SIZE) { om_noop_83aec(GM_PASS); }
GM_HLE_VOID(fn_2_116340, A(0), OM_SIZE) { om_initializeState_AttackSide(GM_PASS); }
GM_HLE_VOID(fn_2_116380, A(0), OM_SIZE) { om_finalizeState_AttackSide(GM_PASS); }
GM_HLE_VOID(fn_2_116390, A(0), OM_SIZE) { om_executeState_AttackSide(GM_PASS); }
GM_HLE_VOID(fn_2_116470, A(0), OM_SIZE) { om_initializeState_AttackSideWait(GM_PASS); }
GM_HLE_VOID(fn_2_116510, A(0), OM_SIZE) { om_finalizeState_AttackSideWait(GM_PASS); }
GM_HLE_VOID(fn_2_116520, A(0), OM_SIZE) { om_executeState_AttackSideWait(GM_PASS); }
GM_HLE_VOID(fn_2_116544, A(0), OM_SIZE) { om_noop_83cf4(GM_PASS); }
GM_HLE_VOID(fn_2_116550, A(0), OM_SIZE) { om_initializeState_AttackSideEn(GM_PASS); }
GM_HLE_VOID(fn_2_116580, A(0), OM_SIZE) { om_finalizeState_AttackSideEn(GM_PASS); }
GM_HLE_VOID(fn_2_116590, A(0), OM_SIZE) { om_executeState_AttackSideEn(GM_PASS); }
GM_HLE_VOID(fn_2_1165F0, A(0), OM_SIZE) { om_initializeState_AttackCenter(GM_PASS); }
GM_HLE_VOID(fn_2_116620, A(0), OM_SIZE) { om_finalizeState_AttackCenter(GM_PASS); }
GM_HLE_VOID(fn_2_116630, A(0), OM_SIZE) { om_executeState_AttackCenter(GM_PASS); }
GM_HLE_VOID(fn_2_1166A0, A(0), OM_SIZE) { om_initializeState_AttackCenterWait(GM_PASS); }
GM_HLE_VOID(fn_2_1166C0, A(0), OM_SIZE) { om_finalizeState_AttackCenterWait(GM_PASS); }
GM_HLE_VOID(fn_2_1166D0, A(0), OM_SIZE) { om_executeState_AttackCenterWait(GM_PASS); }
GM_HLE_VOID(fn_2_1166F4, A(0), OM_SIZE) { om_noop_83ea4(GM_PASS); }
GM_HLE_VOID(fn_2_116700, A(0), OM_SIZE) { om_initializeState_AttackCenterEn(GM_PASS); }
GM_HLE_VOID(fn_2_116730, A(0), OM_SIZE) { om_finalizeState_AttackCenterEn(GM_PASS); }
GM_HLE_VOID(fn_2_116740, A(0), OM_SIZE) { om_executeState_AttackCenterEn(GM_PASS); }
GM_HLE_VOID(fn_2_1167A0, A(0), OM_SIZE) { om_initializeState_Dent(GM_PASS); }
GM_HLE_VOID(fn_2_1167C0, A(0), OM_SIZE) { om_finalizeState_Dent(GM_PASS); }
GM_HLE_VOID(fn_2_1167D0, A(0), OM_SIZE) { om_executeState_Dent(GM_PASS); }
GM_HLE_VOID(fn_2_116830, A(0), OM_SIZE) { om_initializeState_DentWait(GM_PASS); }
GM_HLE_VOID(fn_2_116850, A(0), OM_SIZE) { om_finalizeState_DentWait(GM_PASS); }
GM_HLE_VOID(fn_2_116860, A(0), OM_SIZE) { om_executeState_DentWait(GM_PASS); }
GM_HLE_VOID(fn_2_116884, A(0), OM_SIZE) { om_noop_84034(GM_PASS); }
GM_HLE_VOID(fn_2_116890, A(0), OM_SIZE) { om_initializeState_DentEn(GM_PASS); }
GM_HLE_VOID(fn_2_1168B0, A(0), OM_SIZE) { om_finalizeState_DentEn(GM_PASS); }
GM_HLE_VOID(fn_2_1168C0, A(0), OM_SIZE) { om_executeState_DentEn(GM_PASS); }
GM_HLE_VOID(fn_2_116920, A(0), OM_SIZE) { om_initializeState_Bulge(GM_PASS); }
GM_HLE_VOID(fn_2_116940, A(0), OM_SIZE) { om_finalizeState_Bulge(GM_PASS); }
GM_HLE_VOID(fn_2_116950, A(0), OM_SIZE) { om_executeState_Bulge(GM_PASS); }
GM_HLE_VOID(fn_2_1169B0, A(0), OM_SIZE) { om_initializeState_BulgeWait(GM_PASS); }
GM_HLE_VOID(fn_2_1169D0, A(0), OM_SIZE) { om_finalizeState_BulgeWait(GM_PASS); }
GM_HLE_VOID(fn_2_1169E0, A(0), OM_SIZE) { om_executeState_BulgeWait(GM_PASS); }
GM_HLE_VOID(fn_2_116A04, A(0), OM_SIZE) { om_noop_841b4(GM_PASS); }
GM_HLE_VOID(fn_2_116A10, A(0), OM_SIZE) { om_initializeState_BulgeEn(GM_PASS); }
GM_HLE_VOID(fn_2_116A30, A(0), OM_SIZE) { om_finalizeState_BulgeEn(GM_PASS); }
GM_HLE_VOID(fn_2_116A40, A(0), OM_SIZE) { om_executeState_BulgeEn(GM_PASS); }
GM_HLE_INT (fn_2_116AA0, A(0), OM_SIZE) { om_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_116B70, A(0), OM_SIZE) { om_sinit(GM_PASS); }
GM_HLE_INT (fn_2_1179C0, A(0), OMOG_SIZE) { omog_build(GM_PASS); }
GM_HLE_INT (fn_2_117A60, A(0), OMOG_SIZE) { omog_85210(GM_PASS); }
GM_HLE_INT (fn_2_117AF0, A(0), OMOG_SIZE) { omog_852a0(GM_PASS); }
GM_HLE_INT (fn_2_117B60, A(0), OMOG_SIZE) { omog_85310(GM_PASS); }
GM_HLE_INT (fn_2_117BD0, A(0), OMOG_SIZE) { omog_85380(GM_PASS); }
GM_HLE_VOID(fn_2_117C70, A(0), OMOG_SIZE) { omog_create(GM_PASS); }
GM_HLE_VOID(fn_2_117DD0, A(0), OMOG_SIZE) { omog_execute(GM_PASS); }
GM_HLE_INT (fn_2_117E50, A(0), OMOG_SIZE) { omog_draw(GM_PASS); }
GM_HLE_INT (fn_2_117E80, A(0), OMOG_SIZE) { omog_dtor(GM_PASS); }
GM_HLE_INT (fn_2_117F30, A(0), OPD_SIZE) { opd_build(GM_PASS); }
GM_HLE_VOID(fn_2_118000, A(0), OPD_SIZE) { opd_create(GM_PASS); }
GM_HLE_INT (fn_2_118070, A(0), OPD_SIZE) { opd_dtor(GM_PASS); }
GM_HLE_INT (fn_2_118140, A(0), OPL_SIZE) { opl_build(GM_PASS); }
GM_HLE_VOID(fn_2_118210, A(0), OPL_SIZE) { opl_create(GM_PASS); }
GM_HLE_INT (fn_2_118280, A(0), OPL_SIZE) { opl_dtor(GM_PASS); }
GM_HLE_INT (fn_2_118350, A(0), OPR_SIZE) { opr_build(GM_PASS); }
GM_HLE_VOID(fn_2_118420, A(0), OPR_SIZE) { opr_create(GM_PASS); }
GM_HLE_INT (fn_2_118490, A(0), OPR_SIZE) { opr_dtor(GM_PASS); }
GM_HLE_INT (fn_2_118560, A(0), OPU_SIZE) { opu_build(GM_PASS); }
GM_HLE_VOID(fn_2_118630, A(0), OPU_SIZE) { opu_create(GM_PASS); }
GM_HLE_INT (fn_2_1186A0, A(0), OPU_SIZE) { opu_dtor(GM_PASS); }
GM_HLE_INT (fn_2_118770, A(0), OPUN_SIZE) { opun_build(GM_PASS); }
GM_HLE_VOID(fn_2_118840, A(0), OPUN_SIZE) { opun_85ff0(GM_PASS); }
GM_HLE_VOID(fn_2_1188B0, A(0), OPUN_SIZE) { opun_86060(GM_PASS); }
GM_HLE_VOID(fn_2_118940, A(0), OPUN_SIZE) { opun_create(GM_PASS); }
GM_HLE_VOID(fn_2_1189C0, A(0), OPUN_SIZE) { opun_execute(GM_PASS); }
GM_HLE_INT (fn_2_118A20, A(0), OPUN_SIZE) { opun_dtor(GM_PASS); }
GM_HLE_INT (fn_2_118AF0, A(0), OR_SIZE) { or_build(GM_PASS); }
GM_HLE_INT (fn_2_118BD0, A(0), OR_SIZE) { or_create(GM_PASS); }
GM_HLE_VOID(fn_2_118D60, A(0), OR_SIZE) { or_createModel_6510(GM_PASS); }
GM_HLE_VOID(fn_2_118EB0, A(0), OR_SIZE) { or_execute(GM_PASS); }
GM_HLE_VOID(fn_2_119130, A(0), OR_SIZE) { or_calcModel_68e0(GM_PASS); }
GM_HLE_VOID(fn_2_119280, A(0), OR_SIZE) { or_postDraw(GM_PASS); }
GM_HLE_INT (fn_2_119290, A(0), OR_SIZE) { or_draw(GM_PASS); }
GM_HLE_INT (fn_2_1192C0, A(0), OR_SIZE) { or_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_1192F0, A(0), OR_SIZE) { or_86aa0(GM_PASS); }
GM_HLE_VOID(fn_2_119300, A(0), OR_SIZE) { or_86ab0(GM_PASS); }
GM_HLE_VOID(fn_2_119310, A(0), OR_SIZE) { or_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_119320, A(0), OR_SIZE) { or_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_119330, A(0), OR_SIZE) { or_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_119340, A(0), OR_SIZE) { or_initializeState_Appear(GM_PASS); }
GM_HLE_VOID(fn_2_119480, A(0), OR_SIZE) { or_executeState_Appear(GM_PASS); }
GM_HLE_VOID(fn_2_119680, A(0), OR_SIZE) { or_finalizeState_Appear(GM_PASS); }
GM_HLE_VOID(fn_2_119690, A(0), OR_SIZE) { or_initializeState_Stop(GM_PASS); }
GM_HLE_VOID(fn_2_1196A0, A(0), OR_SIZE) { or_executeState_Stop(GM_PASS); }
GM_HLE_VOID(fn_2_1196B0, A(0), OR_SIZE) { or_finalizeState_Stop(GM_PASS); }
GM_HLE_INT (fn_2_1196C0, A(0), OR_SIZE) { or_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_119780, A(0), OR_SIZE) { or_sinit(GM_PASS); }
GM_HLE_INT (fn_2_119BE0, A(0), OS_SIZE) { os_build(GM_PASS); }
GM_HLE_INT (fn_2_119C70, A(0), OS_SIZE) { os_create(GM_PASS); }
GM_HLE_INT (fn_2_119E30, A(0), OS_SIZE) { o14_selftest(GM_PASS); os_execute(GM_PASS); }
GM_HLE_INT (fn_2_119F00, A(0), OS_SIZE) { os_draw(GM_PASS); }
GM_HLE_INT (fn_2_11A0C0, A(0), OS_SIZE) { os_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_11A110, A(0), OS_SIZE) { os_dtor(GM_PASS); }
GM_HLE_INT (fn_2_11A1A0, A(0), OBS_SIZE) { obs_build(GM_PASS); }
GM_HLE_INT (fn_2_11A260, A(0), OBS_SIZE) { obs_stateIf64E8_dtor(GM_PASS); }
GM_HLE_INT (fn_2_11A2E0, A(0), OBS_SIZE) { obs_create(GM_PASS); }
GM_HLE_VOID(fn_2_11A440, A(0), OBS_SIZE) { obs_execute(GM_PASS); }
GM_HLE_INT (fn_2_11AC40, A(0), OBS_SIZE) { obs_draw(GM_PASS); }
GM_HLE_INT (fn_2_11AC70, A(0), OBS_SIZE) { obs_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_11ACC0, A(0), OBS_SIZE) { obs_thunk_88470(GM_PASS); }
GM_HLE_VOID(fn_2_11ACD0, A(0), OBS_SIZE) { obs_thunk_88480(GM_PASS); }
GM_HLE_INT (fn_2_11ACE0, A(0), OBS_SIZE) { obs_dtor(GM_PASS); }
GM_HLE_INT (fn_2_11AD90, A(0), OBJS_SIZE) { objs_build(GM_PASS); }
GM_HLE_INT (fn_2_11AE50, A(0), OBJS_SIZE) { objs_stateIf6810_dtor(GM_PASS); }
GM_HLE_INT (fn_2_11AED0, A(0), OBJS_SIZE) { objs_create(GM_PASS); }
GM_HLE_VOID(fn_2_11B010, A(0), OBJS_SIZE) { objs_execute(GM_PASS); }
GM_HLE_INT (fn_2_11B5E0, A(0), OBJS_SIZE) { objs_draw(GM_PASS); }
GM_HLE_INT (fn_2_11B610, A(0), OBJS_SIZE) { objs_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_11B660, A(0), OBJS_SIZE) { objs_thunk_88e10(GM_PASS); }
GM_HLE_VOID(fn_2_11B670, A(0), OBJS_SIZE) { objs_thunk_88e20(GM_PASS); }
GM_HLE_INT (fn_2_11B680, A(0), OBJS_SIZE) { objs_dtor(GM_PASS); }
GM_HLE_INT (fn_2_11B730, A(0), OSA_SIZE) { osa_build(GM_PASS); }
GM_HLE_VOID(fn_2_11B7C0, A(0), OSA_SIZE) { osa_createModel_8f70(GM_PASS); }
GM_HLE_VOID(fn_2_11B870, A(0), OSA_SIZE) { osa_89020(GM_PASS); }
GM_HLE_INT (fn_2_11B8A0, A(0), OSA_SIZE) { osa_draw(GM_PASS); }
GM_HLE_INT (fn_2_11B900, A(0), OSA_SIZE) { osa_890b0(GM_PASS); }
GM_HLE_INT (fn_2_11B9F0, A(0), OSA_SIZE) { osa_dtor(GM_PASS); }
GM_HLE_INT (fn_2_11BA90, A(0), OSC_SIZE) { osc_build(GM_PASS); }
GM_HLE_VOID(fn_2_11BB30, A(0), OSC_SIZE) { osc_892e0(GM_PASS); }
GM_HLE_INT (fn_2_11BBC0, A(0), OSC_SIZE) { osc_draw(GM_PASS); }
GM_HLE_INT (fn_2_11BC00, A(0), OSC_SIZE) { osc_893b0(GM_PASS); }
GM_HLE_INT (fn_2_11BCE0, A(0), OSC_SIZE) { osc_dtor(GM_PASS); }
GM_HLE_INT (fn_2_11BD90, A(0), OSP_SIZE) { osp_build(GM_PASS); }
GM_HLE_VOID(fn_2_11BE00, A(0), OSP_SIZE) { osp_895b0(GM_PASS); }
GM_HLE_VOID(fn_2_11BE50, A(0), OSP_SIZE) { osp_89600(GM_PASS); }
GM_HLE_VOID(fn_2_11BEA0, A(0), OSP_SIZE) { osp_89650(GM_PASS); }
GM_HLE_VOID(fn_2_11BEC0, A(0), OSP_SIZE) { osp_89670(GM_PASS); }
GM_HLE_VOID(fn_2_11BFB0, A(0), OSP_SIZE) { osp_createModel_9760(GM_PASS); }
GM_HLE_INT (fn_2_11C060, A(0), OSP_SIZE) { osp_89810(GM_PASS); }
GM_HLE_VOID(fn_2_11C190, A(0), OSP_SIZE) { osp_89940(GM_PASS); }
GM_HLE_VOID(fn_2_11C1E0, A(0), OSP_SIZE) { osp_89990(GM_PASS); }
GM_HLE_VOID(fn_2_11C260, A(0), OSP_SIZE) { osp_89a10(GM_PASS); }
GM_HLE_VOID(fn_2_11C2C0, A(0), OSP_SIZE) { osp_create(GM_PASS); }
GM_HLE_INT (fn_2_11C3A0, A(0), OSP_SIZE) { osp_execute(GM_PASS); }
GM_HLE_INT (fn_2_11C500, A(0), OSP_SIZE) { osp_draw(GM_PASS); }
GM_HLE_INT (fn_2_11C580, A(0), OSP_SIZE) { osp_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_11C5C0, A(0), OSP_SIZE) { osp_dtor(GM_PASS); }
GM_HLE_INT (fn_2_11C650, A(0), OW_SIZE) { ow_build(GM_PASS); }
GM_HLE_VOID(fn_2_11C8E0, A(0), OW_SIZE) { ow_create(GM_PASS); }
GM_HLE_VOID(fn_2_11CAE0, A(0), OW_SIZE) { ow_createModel_a290(GM_PASS); }
GM_HLE_VOID(fn_2_11CC80, A(0), OW_SIZE) { ow_execute(GM_PASS); }
GM_HLE_INT (fn_2_11D000, A(0), OW_SIZE) { ow_8a7b0(GM_PASS); }
GM_HLE_VOID(fn_2_11D080, A(0), OW_SIZE) { ow_calcModel_a830(GM_PASS); }
GM_HLE_INT (fn_2_11D220, A(0), OW_SIZE) { ow_draw(GM_PASS); }
GM_HLE_INT (fn_2_11D2C0, A(0), OW_SIZE) { ow_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_11D310, A(0), OW_SIZE) { ow_8aac0(GM_PASS); }
GM_HLE_VOID(fn_2_11D320, A(0), OW_SIZE) { ow_8aad0(GM_PASS); }
GM_HLE_VOID(fn_2_11D330, A(0), OW_SIZE) { ow_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_11D360, A(0), OW_SIZE) { ow_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_11D39C, A(0), OW_SIZE) { ow_noop_8ab4c(GM_PASS); }
GM_HLE_VOID(fn_2_11D3A0, A(0), OW_SIZE) { ow_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_2_11D3B0, A(0), OW_SIZE) { ow_initializeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_2_11D3E0, A(0), OW_SIZE) { ow_executeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_2_11DAC0, A(0), OW_SIZE) { ow_finalizeState_Fall(GM_PASS); }
GM_HLE_VOID(fn_2_11DAD0, A(0), OW_SIZE) { ow_initializeState_Rise(GM_PASS); }
GM_HLE_VOID(fn_2_11DBA0, A(0), OW_SIZE) { ow_executeState_Rise(GM_PASS); }
GM_HLE_VOID(fn_2_11DE90, A(0), OW_SIZE) { ow_finalizeState_Rise(GM_PASS); }
GM_HLE_VOID(fn_2_11DEA0, A(0), OW_SIZE) { ow_initializeState_Fill(GM_PASS); }
GM_HLE_VOID(fn_2_11DEE0, A(0), OW_SIZE) { ow_executeState_Fill(GM_PASS); }
GM_HLE_VOID(fn_2_11DF24, A(0), OW_SIZE) { ow_noop_8b6d4(GM_PASS); }
GM_HLE_VOID(fn_2_11DF30, A(0), OW_SIZE) { ow_finalizeState_Fill(GM_PASS); }
GM_HLE_VOID(fn_2_11DF40, A(0), OW_SIZE) { ow_initializeState_Drop(GM_PASS); }
GM_HLE_VOID(fn_2_11E010, A(0), OW_SIZE) { ow_executeState_Drop(GM_PASS); }
GM_HLE_VOID(fn_2_11E330, A(0), OW_SIZE) { ow_finalizeState_Drop(GM_PASS); }
GM_HLE_INT (fn_2_11E340, A(0), OW_SIZE) { ow_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_11E520, A(0), OW_SIZE) { ow_sinit(GM_PASS); }
GM_HLE_INT (fn_2_11EB00, A(0), PT_SIZE) { pt_build(GM_PASS); }
GM_HLE_INT (fn_2_11EBC0, A(0), PT_SIZE) { pt_stateIf7168_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_11EC00, A(0), PT_SIZE) { pt_8c3b0(GM_PASS); }
GM_HLE_VOID(fn_2_11EC90, A(0), PT_SIZE) { pt_createModel_c440(GM_PASS); }
GM_HLE_VOID(fn_2_11EDC0, A(0), PT_SIZE) { pt_8c570(GM_PASS); }
GM_HLE_VOID(fn_2_11EE90, A(0), PT_SIZE) { pt_setAnim_c640(GM_PASS); }
GM_HLE_VOID(fn_2_11EF30, A(0), PT_SIZE) { pt_calcModel_c6e0(GM_PASS); }
GM_HLE_VOID(fn_2_11EF90, A(0), PT_SIZE) { pt_effect_c740(GM_PASS); }
GM_HLE_VOID(fn_2_11F000, A(0), PT_SIZE) { pt_8c7b0(GM_PASS); }
GM_HLE_VOID(fn_2_11F170, A(0), PT_SIZE) { pt_8c920(GM_PASS); }
GM_HLE_VOID(fn_2_11F1C0, A(0), PT_SIZE) { pt_8c970(GM_PASS); }
GM_HLE_VOID(fn_2_11F220, A(0), PT_SIZE) { pt_8c9d0(GM_PASS); }
GM_HLE_INT (fn_2_11F270, A(0), PT_SIZE) { pt_8ca20(GM_PASS); }
GM_HLE_INT (fn_2_11F410, A(0), PT_SIZE) { pt_create(GM_PASS); }
GM_HLE_INT (fn_2_11F510, A(0), PT_SIZE) { pt_execute(GM_PASS); }
GM_HLE_INT (fn_2_11F660, A(0), PT_SIZE) { pt_draw(GM_PASS); }
GM_HLE_INT (fn_2_11F690, A(0), PT_SIZE) { pt_doDelete(GM_PASS); }
GM_HLE_INT (fn_2_11F6C0, A(0), PT_SIZE) { pt_dtor(GM_PASS); }
GM_HLE_INT (fn_2_11F760, A(0), PCB_SIZE) { pcb_build(GM_PASS); }
GM_HLE_INT (fn_2_11F820, A(0), PCB_SIZE) { pcb_8cfd0(GM_PASS); }
GM_HLE_VOID(fn_2_11F830, A(0), PCB_SIZE) { pcb_create(GM_PASS); }
GM_HLE_INT (fn_2_11F980, A(0), PCB_SIZE) { pcb_execute(GM_PASS); }
GM_HLE_INT (fn_2_11F9F0, A(0), PCB_SIZE) { pcb_draw(GM_PASS); }
GM_HLE_INT (fn_2_11FA20, A(0), PCB_SIZE) { pcb_doDelete(GM_PASS); }
GM_HLE_VOID(fn_2_11FA50, A(0), PCB_SIZE) { pcb_calcModel_d200(GM_PASS); }
GM_HLE_VOID(fn_2_11FB20, A(0), PCB_SIZE) { pcb_createModel_d2d0(GM_PASS); }
GM_HLE_INT (fn_2_11FC70, A(0), PCB_SIZE) { pcb_8d420(GM_PASS); }
GM_HLE_VOID(fn_2_11FDB0, A(0), PCB_SIZE) { pcb_8d560(GM_PASS); }
GM_HLE_VOID(fn_2_11FDF0, A(0), PCB_SIZE) { pcb_8d5a0(GM_PASS); }
GM_HLE_VOID(fn_2_11FE08, A(0), PCB_SIZE) { pcb_noop_8d5b8(GM_PASS); }
GM_HLE_VOID(fn_2_11FE10, A(0), PCB_SIZE) { pcb_8d5c0(GM_PASS); }
GM_HLE_VOID(fn_2_11FE28, A(0), PCB_SIZE) { pcb_noop_8d5d8(GM_PASS); }
GM_HLE_VOID(fn_2_11FE30, A(0), PCB_SIZE) { pcb_noop_8d5e0(GM_PASS); }
GM_HLE_VOID(fn_2_11FE40, A(0), PCB_SIZE) { pcb_noop_8d5f0(GM_PASS); }
GM_HLE_VOID(fn_2_11FE50, A(0), PCB_SIZE) { pcb_thunk_8d600(GM_PASS); }
GM_HLE_VOID(fn_2_11FE60, A(0), PCB_SIZE) { pcb_initializeState_HitEnd(GM_PASS); }
GM_HLE_VOID(fn_2_11FE70, A(0), PCB_SIZE) { pcb_finalizeState_HitEnd(GM_PASS); }
GM_HLE_VOID(fn_2_11FE80, A(0), PCB_SIZE) { pcb_executeState_HitEnd(GM_PASS); }
GM_HLE_INT (fn_2_11FE90, A(0), PCB_SIZE) { pcb_dtor(GM_PASS); }
GM_HLE_VOID(fn_2_11FF30, A(0), PCB_SIZE) { pcb_sinit(GM_PASS); }
GM_HLE_VOID(fn_2_1204B0, A(0), PCSM_SIZE) { pcsm_build(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=obj14)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included -, no loops, no stores to fixed addresses: the empty ones, most states' initializes and
   finalizes, the dActor_c virtuals' copies and the classes' small getters and setters) over a
   scratch object whose words are small numbers or pointers into the scratch (the low 128 KB,
   where a small number used as a pointer lands, compared and put back too); run once from its class's execute (the final plan's run, HANDOFF_obj-14.md).
   Not here: what needs the models, the sounds, the background, the players and the state
   machines. */
#define O14_SCRATCH          0x80380000u
#define O14_SCRATCH_LEN      0x2000
#define O14_S_PTR            (O14_SCRATCH + 0x1FF0)
#define O14_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define O14_LOWMEM           0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define O14_LOWMEM_LEN       0x20000
static const gm_test_t o14_tests[] = {
    GM_TEST(fn_2_10FF90, 0, ""), GM_TEST(fn_2_10FFA0, 0, "ii"), GM_TEST(fn_2_10FFD0, 0, "ii"), GM_TEST(fn_2_1102A0, 0, "ii"),
    GM_TEST(fn_2_1103E0, 0, ""), GM_TEST(fn_2_1103F0, 0, ""), GM_TEST(fn_2_110560, 0, ""), GM_TEST(fn_2_111140, 0, ""),
    GM_TEST(fn_2_111420, 0, ""), GM_TEST(fn_2_111580, 0, ""), GM_TEST(fn_2_111590, 0, ""), GM_TEST(fn_2_111680, 0, ""),
    GM_TEST(fn_2_112750, 0, ""), GM_TEST(fn_2_112760, 0, ""), GM_TEST(fn_2_112770, 0, ""), GM_TEST(fn_2_112780, 0, ""),
    GM_TEST(fn_2_113080, 0, ""), GM_TEST(fn_2_113090, 0, ""), GM_TEST(fn_2_1132E0, 0, ""), GM_TEST(fn_2_113790, 0, ""),
    GM_TEST(fn_2_113940, 0, ""), GM_TEST(fn_2_113B60, 0, ""), GM_TEST(fn_2_114520, 0, "P"), GM_TEST(fn_2_114B70, 0, "P"),
    GM_TEST(fn_2_114BC0, 0, ""), GM_TEST(fn_2_114BD0, 0, ""), GM_TEST(fn_2_114BE0, 0, "ii"), GM_TEST(fn_2_114E80, 0, ""),
    GM_TEST(fn_2_114E90, 0, ""), GM_TEST(fn_2_114EA0, 0, ""), GM_TEST(fn_2_114F40, 0, ""), GM_TEST(fn_2_114FB0, 0, ""),
    GM_TEST(fn_2_114FC0, 0, ""), GM_TEST(fn_2_115030, 0, ""), GM_TEST(fn_2_115040, 0, ""), GM_TEST(fn_2_116090, 0, ""),
    GM_TEST(fn_2_1160A0, 0, ""), GM_TEST(fn_2_1160B0, 0, ""), GM_TEST(fn_2_1160C0, 0, ""), GM_TEST(fn_2_1160D0, 0, ""),
    GM_TEST(fn_2_1160E0, 0, ""), GM_TEST(fn_2_1160F0, 0, ""), GM_TEST(fn_2_116100, 0, ""), GM_TEST(fn_2_116110, 0, ""),
    GM_TEST(fn_2_116210, 0, "P"), GM_TEST(fn_2_116240, 0, ""), GM_TEST(fn_2_11633C, 0, ""), GM_TEST(fn_2_116380, 0, ""),
    GM_TEST(fn_2_116510, 0, ""), GM_TEST(fn_2_116544, 0, ""), GM_TEST(fn_2_116550, 0, "iP"), GM_TEST(fn_2_116580, 0, ""),
    GM_TEST(fn_2_1165F0, 0, "iP"), GM_TEST(fn_2_116620, 0, ""), GM_TEST(fn_2_1166C0, 0, ""), GM_TEST(fn_2_1166F4, 0, ""),
    GM_TEST(fn_2_116700, 0, "iP"), GM_TEST(fn_2_116730, 0, ""), GM_TEST(fn_2_1167A0, 0, "i"), GM_TEST(fn_2_1167C0, 0, ""),
    GM_TEST(fn_2_116850, 0, ""), GM_TEST(fn_2_116884, 0, ""), GM_TEST(fn_2_116890, 0, "i"), GM_TEST(fn_2_1168B0, 0, ""),
    GM_TEST(fn_2_116920, 0, "i"), GM_TEST(fn_2_116940, 0, ""), GM_TEST(fn_2_1169D0, 0, ""), GM_TEST(fn_2_116A04, 0, ""),
    GM_TEST(fn_2_116A10, 0, "i"), GM_TEST(fn_2_116A30, 0, ""), GM_TEST(fn_2_1192F0, 0, ""), GM_TEST(fn_2_119300, 0, ""),
    GM_TEST(fn_2_119310, 0, ""), GM_TEST(fn_2_119330, 0, ""), GM_TEST(fn_2_119680, 0, ""), GM_TEST(fn_2_119690, 0, ""),
    GM_TEST(fn_2_1196A0, 0, ""), GM_TEST(fn_2_1196B0, 0, ""), GM_TEST(fn_2_11B870, 0, "P"), GM_TEST(fn_2_11BB30, 0, "iP"),
    GM_TEST(fn_2_11BEA0, 0, ""), GM_TEST(fn_2_11D310, 0, ""), GM_TEST(fn_2_11D320, 0, ""), GM_TEST(fn_2_11D39C, 0, ""),
    GM_TEST(fn_2_11D3A0, 0, ""), GM_TEST(fn_2_11D3B0, 0, "ii"), GM_TEST(fn_2_11DAC0, 0, ""), GM_TEST(fn_2_11DE90, 0, ""),
    GM_TEST(fn_2_11DEA0, 0, "iP"), GM_TEST(fn_2_11DF24, 0, ""), GM_TEST(fn_2_11DF30, 0, ""), GM_TEST(fn_2_11E330, 0, ""),
    GM_TEST(fn_2_11F820, 0, ""), GM_TEST(fn_2_11FE08, 0, ""), GM_TEST(fn_2_11FE28, 0, ""), GM_TEST(fn_2_11FE30, 0, ""),
    GM_TEST(fn_2_11FE40, 0, ""), GM_TEST(fn_2_11FE60, 0, ""), GM_TEST(fn_2_11FE70, 0, ""), GM_TEST(fn_2_11FE80, 0, ""),
};
static void o14_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < O14_SCRATCH_LEN; a += 4)
        gm_set_u32(O14_SCRATCH + a, gm_rand() % 2 ? O14_SCRATCH + (gm_rand() % O14_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t o14_arg(char k) {
    if (k == 'P') return O14_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void o14_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("obj14")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { O14_SCRATCH, O14_SCRATCH_LEN, O14_LOWMEM, O14_LOWMEM_LEN };
    const gm_selftest_t t = { "obj14", o14_tests, (int)(sizeof o14_tests / sizeof *o14_tests), 300, r, 2, o14_randomize, o14_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
