/* gm_en_13.c - d_enemiesNP's units linked 0x80A69C60-0x80A7AB7F: the profiles built there -
 * daEnMiddleKuribo_c (EN_MIDDLE_KURIBO), daEnMistMan_c (EN_MISTMAN), daEnMouse_c (EN_MOUSE),
 * daEnNetNokoLR_c / daEnNetNokoUD_c (EN_NET_NOKONOKO_LR / _UD: the climbing Koopas on fences),
 * daEnNoko_c (EN_NOKONOKO: the Koopa Troopa), daEnObakedoor_c (EN_OBAKEDOOR: the ghost house's
 * door), daEnObjBlock_c (EN_OBJ_HATENA_BLOCK, _HATENAB_, _RENGA_, _CLEAR_, EN_HATENA_BLOCK_LINE,
 * EN_RENGA_BLOCK_LINE: one class, a daEnBlockMain_c), daEnOP_c (EN_OBJ_POL) and the six needle
 * classes built on it (EN_OBJ_POL_NEEDLE_L / R / LR / U / D / UD, one unit): the game's own code
 * (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6; HANDOFF_en-13.md). Functions that were in
 * gm_en_enemies.c (the module's transliteration) or recompiled only moved here.
 *
 * Names: the classes' from the StateID names their static inits register or made from their
 * profiles; the virtuals by their vtable slots (fBase_c .. dEn_c from NSMBW-Decomp's headers -
 * reference only; daEnBlockMain_c's from its vtable's symbols for the classes that inherit from
 * it; past those, vfXXX; the needles' classes other than L's `opn_<needle>_`); the states from
 * the sFStateID_c PTMFs; the superID getters of the virtual states (sFStateVirtualID_c) by what
 * they return; the helpers by gm_en_enemies.c's names where it had them, else by address
 * (<unit>_fXXXX) with their calls in the comment. Assigned by a script over the module's data
 * (HANDOFF_en-13.md); not here: the StateID template copies (gm_state_ids.c). NSMBW-Decomp has
 * no source for these units.
 *
 * Converted from the recompiled bodies by a script, the branches restructured (no PowerPC-branch
 * gotos: loops, if / else, a skip flag where a branch leaves a nested block), then named.
 * Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_wm_actors.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define MKR_SIZE            1904        /* daEnMiddleKuribo_c */
#define MM_SIZE             3040        /* daEnMistMan_c */
#define MS_SIZE             1496        /* daEnMouse_c */
#define NNL_SIZE            1544        /* daEnNetNokoLR_c */
#define NNU_SIZE            1536        /* daEnNetNokoUD_c */
#define NK_SIZE             2584        /* daEnNoko_c */
#define OD_SIZE             1504        /* daEnObakedoor_c */
#define OB_SIZE             2144        /* daEnObjBlock_c */
#define OP_SIZE             19504       /* daEnOP_c */
#define OPN_SIZE            19776       /* daEnObjPolNeedle*_c (six, one per needle profile) */
#define PL_RANGE            0x1500      /* (a player's bytes a callback may change, as a verify range) */
#define MKR_SID_BASE        0x80B18D20u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define MKR_SID_LEN         0x50        /* (their extent, from the addresses the body uses) */
#define MM_SID_BASE         0x80B18D80u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define MM_SID_LEN          0x1D0       /* (their extent, from the addresses the body uses) */
#define MS_SID_BASE         0x80B18F40u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define MS_SID_LEN          0x1D0       /* (their extent, from the addresses the body uses) */
#define NNL_SID_BASE        0x80B19120u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define NNL_SID_LEN         0xA0        /* (their extent, from the addresses the body uses) */
#define NNU_SID_BASE        0x80B191B0u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define NNU_SID_LEN         0x110       /* (their extent, from the addresses the body uses) */
#define NK_SID_BASE         0x80B192C0u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define NK_SID_LEN          0x240       /* (their extent, from the addresses the body uses) */
#define OB_SID_BASE         0x80B19500u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define OB_SID_LEN          0x110       /* (their extent, from the addresses the body uses) */
#define OP_SID_BASE         0x80B19600u /* (the unit's static init's bss: its StateIDs and their destroy records) */
#define OP_SID_LEN          0xD0        /* (their extent, from the addresses the body uses) */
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
#define D_80020BF0          0x80020BF0u /* OPhysicsCallback1__15daEnBlockMain_c (by use) */
#define D_80020E70          0x80020E70u /* OPhysicsCallback2__15daEnBlockMain_c (by use) */
#define D_800210F0          0x800210F0u /* (by use) */
#define D_80021140          0x80021140u /* (by use) */
#define D_80021150          0x80021150u /* (by use) */
#define D_80021160          0x80021160u /* (by use) */
#define D_80021170          0x80021170u /* PhysicsCallback2__15daEnBlockMain_c (by use) */
#define D_80021180          0x80021180u /* PhysicsCallback1__15daEnBlockMain_c (by use) */
#define D_800211A0          0x800211A0u /* PhysicsCallback3__15daEnBlockMain_c (by use) */
#define D_8008C200          0x8008C200u /* __ct__13ActivePhysicsFv (by use) */
#define D_8008C260          0x8008C260u /* __dt__13ActivePhysicsFv (by use) */
#define D_80095950          0x80095950u /* collisionCallback__5dEn_cFP13ActivePhysicsP13ActivePhysics (by use) */
#define D_800DB130          0x800DB130u /* __ct__18StandOnTopColliderFv (by use) */
#define D_80301EA8          0x80301EA8u /* __vt__15daEnBlockMain_c (by use) */
#define D_80303658          0x80303658u /* (by use) */
#define D_80304E10          0x80304E10u /* (by use) */
#define D_8030533C          0x8030533Cu /* (by use) */
#define D_80329518          0x80329518u /* __vt__Q23m3d8anmClr_c (by use) */
#define D_80329548          0x80329548u /* __vt__Q23m3d11anmTexPat_c (by use) */
#define D_803295D8          0x803295D8u /* __vt__Q23m3d6banm_c (by use) */
#define D_8032989C          0x8032989Cu /* __vt__Q23mEf16levelOneEffect_c (by use) */
#define D_80329958          0x80329958u /* __vt__Q23mEf13levelEffect_c (by use) */
#define D_80352AF4          0x80352AF4u /* StateID_UpMove_Diff__15daEnBlockMain_c (by use) */
#define D_80352B34          0x80352B34u /* StateID_DownMove_Diff__15daEnBlockMain_c (by use) */
#define D_80352B74          0x80352B74u /* StateID_DownMove_DiffEnd__15daEnBlockMain_c (by use) */
#define D_80353090          0x80353090u /* (by use) */
#define D_803535EC          0x803535ECu /* (by use) */
#define D_8035362C          0x8035362Cu /* (by use) */
#define D_803537F0          0x803537F0u /* (by use) */
#define D_80353830          0x80353830u /* (by use) */
#define D_80353970          0x80353970u /* (by use) */
#define D_803539E4          0x803539E4u /* (by use) */
#define D_80353A24          0x80353A24u /* (by use) */
#define D_80353A64          0x80353A64u /* (by use) */
#define D_80353AA4          0x80353AA4u /* (by use) */
#define D_80353B24          0x80353B24u /* (by use) */
#define D_8035418C          0x8035418Cu /* (by use) */
#define D_803541CC          0x803541CCu /* (by use) */
#define D_80357BB4          0x80357BB4u /* StateID_DieFumi__5dEn_c (by use) */
#define D_80357BF4          0x80357BF4u /* StateID_DieFall__5dEn_c (by use) */
#define D_80358004          0x80358004u /* (by use) */
#define D_80377A04          0x80377A04u /* mNoState__12dStateBase_c (by use) */
#define D_80377C48          0x80377C48u /* gameHeaps__5mHeap (by use) */
#define D_80429D40          0x80429D40u /* m_instance__11dActorMng_c (by use) */
#define D_80429D5C          0x80429D5Cu /* g_pSndObjEmy__6dAudio (by use) */
#define D_80429D60          0x80429D60u /* g_pSndObjMap__6dAudio (by use) */
#define D_80429DD0          0x80429DD0u /* m_bg_p__5dBg_c (by use) */
#define D_80429E18          0x80429E18u /* (by use) */
#define D_80429FC8          0x80429FC8u /* (by use) */
#define D_8042A038          0x8042A038u /* DVDClass (by use) */
#define D_8042A050          0x8042A050u /* m_instance__11dScoreMng_c (by use) */
#define D_8042A078          0x8042A078u /* m_instance__16dSwitchFlagMng_c (by use) */
#define D_8042A0D0          0x8042A0D0u /* (by use) */
#define D_8042A1C8          0x8042A1C8u /* m_instance__10dScStage_c (by use) */
#define D_8042B530          0x8042B530u /* (by use) */
#define D_8042B538          0x8042B538u /* (by use) */
#define D_8042B540          0x8042B540u /* (by use) */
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
#define D_809AB1B0          0x809AB1B0u /* (by use) */
#define D_809AE280          0x809AE280u /* __dt__8dIceInfoFv (by use) */
#define D_809D2910          0x809D2910u /* (by use) */
#define D_80A6AB30          0x80A6AB30u /* (by use) */
#define D_80A6D680          0x80A6D680u /* (by use) */
#define D_80A702C0          0x80A702C0u /* (by use) */
#define D_80A70320          0x80A70320u /* (by use) */
#define D_80A710A0          0x80A710A0u /* (by use) */
#define D_80A72130          0x80A72130u /* (by use) */
#define D_80A72190          0x80A72190u /* (by use) */
#define D_80A75340          0x80A75340u /* (by use) */
#define D_80A753A0          0x80A753A0u /* (by use) */
#define D_80A77AA0          0x80A77AA0u /* (by use) */
#define D_80A77D30          0x80A77D30u /* (by use) */
#define D_80A77DC0          0x80A77DC0u /* (by use) */
#define D_80A77E30          0x80A77E30u /* (by use) */
#define D_80A77EA0          0x80A77EA0u /* (by use) */
#define D_80A77F40          0x80A77F40u /* (by use) */
#define D_80A77FA0          0x80A77FA0u /* (by use) */
#define D_80A78000          0x80A78000u /* (by use) */
#define D_80A780A0          0x80A780A0u /* (by use) */
#define D_80A780D0          0x80A780D0u /* (by use) */
#define D_80A78100          0x80A78100u /* (by use) */
#define D_80A78EE0          0x80A78EE0u /* (by use) */
#define MKR_BSS_8D28        0x80B18D28u /* (bss, by use) */
#define MKR_BSS_8D38        0x80B18D38u /* (bss, by use) */
#define MKR_BSS_8D44        0x80B18D44u /* (bss, by use) */
#define MKR_BSS_8D48        0x80B18D48u /* (bss, by use) */
#define MKR_BSS_8D4C        0x80B18D4Cu /* (bss, by use) */
#define MKR_BSS_8D50        0x80B18D50u /* (bss, by use) */
#define MKR_BSS_8D54        0x80B18D54u /* (bss, by use) */
#define MKR_BSS_8D58        0x80B18D58u /* (bss, by use) */
#define MKR_BSS_8D5C        0x80B18D5Cu /* (bss, by use) */
#define MKR_BSS_8D60        0x80B18D60u /* (bss, by use) */
#define MKR_BSS_8D64        0x80B18D64u /* (bss, by use) */
#define MKR_BSS_8D68        0x80B18D68u /* (bss, by use) */
#define MKR_BSS_8D70        0x80B18D70u /* (bss, by use) */
#define MKR_BSS_8D74        0x80B18D74u /* (bss, by use) */
#define MKR_BSS_8D78        0x80B18D78u /* (bss, by use) */
#define MKR_BSS_8D7C        0x80B18D7Cu /* (bss, by use) */
#define MKR_DATA_5DC0       0x80AD5DC0u /* (data, by use) */
#define MKR_DATA_C534       0x80AFC534u /* "Wm_en_sndlandsmk" (data, by use) */
#define MKR_DATA_C548       0x80AFC548u /* "Wm_en_landsmoke" (data, by use) */
#define MKR_DATA_C558       0x80AFC558u /* "Wm_en_kuribobigsplit_rg" (data, by use) */
#define MKR_DATA_C570       0x80AFC570u /* "Wm_en_kuribobigsplit_ht" (data, by use) */
#define MKR_DATA_C588       0x80AFC588u /* "Wm_en_kuribosplit" (data, by use) */
#define MKR_DATA_C59C       0x80AFC59Cu /* "split" (data, by use) */
#define MKR_DATA_C8F8       0x80AFC8F8u /* (data, by use) */
#define MKR_DATA_C92C       0x80AFC92Cu /* "walk_mini" (data, by use) */
#define MKR_DATA_C938       0x80AFC938u /* "walk_mini" (data, by use) */
#define MKR_DATA_C944       0x80AFC944u /* "walk_mini" (data, by use) */
#define MKR_PROFILE         0x80AFC528u /* the profile EN_MIDDLE_KURIBO (id 290, its build first) and the unit's data after it */
#define MKR_PTMF            0x80AFC8B0u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define MKR_RO_3130         0x80AD3130u /* u32 1 (rodata, by use) */
#define MKR_RO_3140         0x80AD3140u /* u32 0 (rodata, by use) */
#define MKR_RO_314C         0x80AD314Cu /* 0.666f (rodata, by use) */
#define MKR_RO_3150         0x80AD3150u /* u32 0 (rodata, by use) */
#define MKR_RO_3154         0x80AD3154u /* 16f (rodata, by use) */
#define MKR_RO_3158         0x80AD3158u /* 32f (rodata, by use) */
#define MKR_RO_315C         0x80AD315Cu /* 12f (rodata, by use) */
#define MKR_RO_3160         0x80AD3160u /* 14f (rodata, by use) */
#define MKR_RO_3168         0x80AD3168u /* 0.25f (rodata, by use) */
#define MKR_RO_3170         0x80AD3170u /* 0.3f (rodata, by use) */
#define MKR_RO_3174         0x80AD3174u /* 20f (rodata, by use) */
#define MKR_RO_3178         0x80AD3178u /* 110f (rodata, by use) */
#define MKR_RO_317C         0x80AD317Cu /* 5f (rodata, by use) */
#define MKR_RO_3180         0x80AD3180u /* 65f (rodata, by use) */
#define MKR_RO_3184         0x80AD3184u /* 155f (rodata, by use) */
#define MKR_RO_3188         0x80AD3188u /* 0.6f (rodata, by use) */
#define MKR_RO_318C         0x80AD318Cu /* 4f (rodata, by use) */
#define MKR_RO_3190         0x80AD3190u /* 9f (rodata, by use) */
#define MKR_RO_3198         0x80AD3198u /* -2f (rodata, by use) */
#define MKR_RO_31A0         0x80AD31A0u /* 2f (rodata, by use) */
#define MKR_RO_31A4         0x80AD31A4u /* 0.65f (rodata, by use) */
#define MKR_RO_31A8         0x80AD31A8u /* 0.67f (rodata, by use) */
#define MKR_RO_31AC         0x80AD31ACu /* "?fff?@" (rodata, by use) */
#define MKR_RO_31B0         0x80AD31B0u /* 0.75f (rodata, by use) */
#define MKR_RO_31B4         0x80AD31B4u /* 3.5f (rodata, by use) */
#define MKR_RO_31B8         0x80AD31B8u /* -0.75f (rodata, by use) */
#define MKR_RO_31BC         0x80AD31BCu /* -0.1875f (rodata, by use) */
#define MKR_RO_31C0         0x80AD31C0u /* 64f (rodata, by use) */
#define MKR_RO_31C4         0x80AD31C4u /* 0.8f (rodata, by use) */
#define MKR_RO_31C8         0x80AD31C8u /* -0.5f (rodata, by use) */
#define MKR_RO_31CC         0x80AD31CCu /* 45f (rodata, by use) */
#define MKR_STR_BORN        0x80AFC8D4u /* "daEnMiddleKuribo_c::StateID_Born" */
#define MKR_VTABLE          0x80AFC5A8u /* daEnMiddleKuribo_c's vtable */
#define MM_BSS_8D80         0x80B18D80u /* (bss, by use) */
#define MM_BSS_8D90         0x80B18D90u /* (bss, by use) */
#define MM_BSS_8D9C         0x80B18D9Cu /* (bss, by use) */
#define MM_BSS_8DA0         0x80B18DA0u /* (bss, by use) */
#define MM_BSS_8DA4         0x80B18DA4u /* (bss, by use) */
#define MM_BSS_8DA8         0x80B18DA8u /* (bss, by use) */
#define MM_BSS_8DAC         0x80B18DACu /* (bss, by use) */
#define MM_BSS_8DB0         0x80B18DB0u /* (bss, by use) */
#define MM_BSS_8DB4         0x80B18DB4u /* (bss, by use) */
#define MM_BSS_8DB8         0x80B18DB8u /* (bss, by use) */
#define MM_BSS_8DBC         0x80B18DBCu /* (bss, by use) */
#define MM_BSS_8DC0         0x80B18DC0u /* (bss, by use) */
#define MM_BSS_8DD0         0x80B18DD0u /* (bss, by use) */
#define MM_BSS_8DDC         0x80B18DDCu /* (bss, by use) */
#define MM_BSS_8DE0         0x80B18DE0u /* (bss, by use) */
#define MM_BSS_8DE4         0x80B18DE4u /* (bss, by use) */
#define MM_BSS_8DE8         0x80B18DE8u /* (bss, by use) */
#define MM_BSS_8DEC         0x80B18DECu /* (bss, by use) */
#define MM_BSS_8DF0         0x80B18DF0u /* (bss, by use) */
#define MM_BSS_8DF4         0x80B18DF4u /* (bss, by use) */
#define MM_BSS_8DF8         0x80B18DF8u /* (bss, by use) */
#define MM_BSS_8DFC         0x80B18DFCu /* (bss, by use) */
#define MM_BSS_8E00         0x80B18E00u /* (bss, by use) */
#define MM_BSS_8E10         0x80B18E10u /* (bss, by use) */
#define MM_BSS_8E1C         0x80B18E1Cu /* (bss, by use) */
#define MM_BSS_8E20         0x80B18E20u /* (bss, by use) */
#define MM_BSS_8E24         0x80B18E24u /* (bss, by use) */
#define MM_BSS_8E28         0x80B18E28u /* (bss, by use) */
#define MM_BSS_8E2C         0x80B18E2Cu /* (bss, by use) */
#define MM_BSS_8E30         0x80B18E30u /* (bss, by use) */
#define MM_BSS_8E34         0x80B18E34u /* (bss, by use) */
#define MM_BSS_8E38         0x80B18E38u /* (bss, by use) */
#define MM_BSS_8E3C         0x80B18E3Cu /* (bss, by use) */
#define MM_BSS_8E40         0x80B18E40u /* (bss, by use) */
#define MM_BSS_8E50         0x80B18E50u /* (bss, by use) */
#define MM_BSS_8E5C         0x80B18E5Cu /* (bss, by use) */
#define MM_BSS_8E60         0x80B18E60u /* (bss, by use) */
#define MM_BSS_8E64         0x80B18E64u /* (bss, by use) */
#define MM_BSS_8E68         0x80B18E68u /* (bss, by use) */
#define MM_BSS_8E6C         0x80B18E6Cu /* (bss, by use) */
#define MM_BSS_8E70         0x80B18E70u /* (bss, by use) */
#define MM_BSS_8E74         0x80B18E74u /* (bss, by use) */
#define MM_BSS_8E78         0x80B18E78u /* (bss, by use) */
#define MM_BSS_8E7C         0x80B18E7Cu /* (bss, by use) */
#define MM_BSS_8E80         0x80B18E80u /* (bss, by use) */
#define MM_BSS_8E90         0x80B18E90u /* (bss, by use) */
#define MM_BSS_8E9C         0x80B18E9Cu /* (bss, by use) */
#define MM_BSS_8EA0         0x80B18EA0u /* (bss, by use) */
#define MM_BSS_8EA4         0x80B18EA4u /* (bss, by use) */
#define MM_BSS_8EA8         0x80B18EA8u /* (bss, by use) */
#define MM_BSS_8EAC         0x80B18EACu /* (bss, by use) */
#define MM_BSS_8EB0         0x80B18EB0u /* (bss, by use) */
#define MM_BSS_8EB4         0x80B18EB4u /* (bss, by use) */
#define MM_BSS_8EB8         0x80B18EB8u /* (bss, by use) */
#define MM_BSS_8EBC         0x80B18EBCu /* (bss, by use) */
#define MM_BSS_8EC0         0x80B18EC0u /* (bss, by use) */
#define MM_BSS_8ED0         0x80B18ED0u /* (bss, by use) */
#define MM_BSS_8EDC         0x80B18EDCu /* (bss, by use) */
#define MM_BSS_8EE0         0x80B18EE0u /* (bss, by use) */
#define MM_BSS_8EE4         0x80B18EE4u /* (bss, by use) */
#define MM_BSS_8EE8         0x80B18EE8u /* (bss, by use) */
#define MM_BSS_8EEC         0x80B18EECu /* (bss, by use) */
#define MM_BSS_8EF0         0x80B18EF0u /* (bss, by use) */
#define MM_BSS_8EF4         0x80B18EF4u /* (bss, by use) */
#define MM_BSS_8EF8         0x80B18EF8u /* (bss, by use) */
#define MM_BSS_8EFC         0x80B18EFCu /* (bss, by use) */
#define MM_BSS_8F00         0x80B18F00u /* (bss, by use) */
#define MM_BSS_8F10         0x80B18F10u /* (bss, by use) */
#define MM_BSS_8F1C         0x80B18F1Cu /* (bss, by use) */
#define MM_BSS_8F20         0x80B18F20u /* (bss, by use) */
#define MM_BSS_8F24         0x80B18F24u /* (bss, by use) */
#define MM_BSS_8F28         0x80B18F28u /* (bss, by use) */
#define MM_BSS_8F2C         0x80B18F2Cu /* (bss, by use) */
#define MM_BSS_8F30         0x80B18F30u /* (bss, by use) */
#define MM_BSS_8F34         0x80B18F34u /* (bss, by use) */
#define MM_BSS_8F38         0x80B18F38u /* (bss, by use) */
#define MM_BSS_8F3C         0x80B18F3Cu /* (bss, by use) */
#define MM_DATA_5DC0        0x80AD5DC0u /* (data, by use) */
#define MM_DATA_C95C        0x80AFC95Cu /* "g3d/huhu.brres" (data, by use) */
#define MM_DATA_C96C        0x80AFC96Cu /* "huhu" (data, by use) */
#define MM_DATA_C974        0x80AFC974u /* "wait" (data, by use) */
#define MM_DATA_C980        0x80AFC980u /* "dead_02" (data, by use) */
#define MM_DATA_C9A0        0x80AFC9A0u /* (data, by use) */
#define MM_DATA_C9C0        0x80AFC9C0u /* (data, by use) */
#define MM_DATA_C9E0        0x80AFC9E0u /* (data, by use) */
#define MM_DATA_C9E8        0x80AFC9E8u /* "Wm_en_huhuhaze" (data, by use) */
#define MM_DATA_C9F8        0x80AFC9F8u /* "Wm_en_huhufloat" (data, by use) */
#define MM_DATA_CA08        0x80AFCA08u /* "Wm_en_huhubreath" (data, by use) */
#define MM_DATA_CA1C        0x80AFCA1Cu /* "Wm_en_huhubreathstart" (data, by use) */
#define MM_DATA_CA38        0x80AFCA38u /* "dead_01" (data, by use) */
#define MM_DATA_CA40        0x80AFCA40u /* "Wm_en_huhudamage01" (data, by use) */
#define MM_DATA_CA54        0x80AFCA54u /* "Wm_en_huhudamage02" (data, by use) */
#define MM_DATA_CF90        0x80AFCF90u /* (data, by use) */
#define MM_DATA_EFF0        0x80AEEFF0u /* (data, by use) */
#define MM_PROFILE          0x80AFC950u /* the profile EN_MISTMAN (id 326, its build first) and the unit's data after it */
#define MM_PTMF             0x80AFCDB8u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define MM_RO_31E0          0x80AD31E0u /* 0x00B40019 (rodata, by use) */
#define MM_RO_31E4          0x80AD31E4u /* 1.3f (rodata, by use) */
#define MM_RO_31EC          0x80AD31ECu /* 1f (rodata, by use) */
#define MM_RO_31F0          0x80AD31F0u /* u32 0 (rodata, by use) */
#define MM_RO_31FC          0x80AD31FCu /* u32 0 (rodata, by use) */
#define MM_RO_3220          0x80AD3220u /* 0x0E40F1C0 (rodata, by use) */
#define MM_RO_3224          0x80AD3224u /* u32 0 (rodata, by use) */
#define MM_RO_3228          0x80AD3228u /* 16f (rodata, by use) */
#define MM_RO_322C          0x80AD322Cu /* 8f (rodata, by use) */
#define MM_RO_3230          0x80AD3230u /* 1f (rodata, by use) */
#define MM_RO_3234          0x80AD3234u /* 1.15f (rodata, by use) */
#define MM_RO_3238          0x80AD3238u /* 1f (rodata, by use) */
#define MM_RO_3240          0x80AD3240u /* u32 0 (rodata, by use) */
#define MM_RO_3244          0x80AD3244u /* 2f (rodata, by use) */
#define MM_RO_3248          0x80AD3248u /* -6f (rodata, by use) */
#define MM_RO_324C          0x80AD324Cu /* -0.1875f (rodata, by use) */
#define MM_RO_3250          0x80AD3250u /* 0x80B18E90 (rodata, by use) */
#define MM_RO_3258          0x80AD3258u /* 0xFFFFFFFF (rodata, by use) */
#define MM_RO_325C          0x80AD325Cu /* u32 0 (rodata, by use) */
#define MM_RO_3260          0x80AD3260u /* 0.4f (rodata, by use) */
#define MM_RO_3268          0x80AD3268u /* u32 0 (rodata, by use) */
#define MM_RO_3288          0x80AD3288u /* u32 0 (rodata, by use) */
#define MM_RO_32A8          0x80AD32A8u /* 0.5f (rodata, by use) */
#define MM_RO_32AC          0x80AD32ACu /* 7f (rodata, by use) */
#define MM_RO_32B0          0x80AD32B0u /* u32 0 (rodata, by use) */
#define MM_RO_32D0          0x80AD32D0u /* 6f (rodata, by use) */
#define MM_RO_32D4          0x80AD32D4u /* 5f (rodata, by use) */
#define MM_RO_32D8          0x80AD32D8u /* 5500f (rodata, by use) */
#define MM_RO_32DC          0x80AD32DCu /* 74f (rodata, by use) */
#define MM_RO_32E0          0x80AD32E0u /* 0x0D00F300 (rodata, by use) */
#define MM_RO_32E8          0x80AD32E8u /* (double) 2^52 + 2^31: the int-to-float constant (rodata, by use) */
#define MM_RO_32F0          0x80AD32F0u /* 0x0D00F300 (rodata, by use) */
#define MM_STR_FUMIDMG      0x80AFCF4Cu /* "daEnMistMan_c::StateID_FumiDmg" */
#define MM_STR_ICEBREAK     0x80AFCF70u /* "daEnMistMan_c::StateID_IceBreak" */
#define MM_STR_MIST         0x80AFCEF0u /* "daEnMistMan_c::StateID_Mist" */
#define MM_STR_MIST_ED      0x80AFCF0Cu /* "daEnMistMan_c::StateID_Mist_Ed" */
#define MM_STR_MIST_ST      0x80AFCED0u /* "daEnMistMan_c::StateID_Mist_St" */
#define MM_STR_VANISH       0x80AFCF2Cu /* "daEnMistMan_c::StateID_Vanish" */
#define MM_STR_WAIT         0x80AFCEB4u /* "daEnMistMan_c::StateID_Wait" */
#define MM_VTABLE           0x80AFCA68u /* daEnMistMan_c's vtable */
#define MS_BSS_8F40         0x80B18F40u /* (bss, by use) */
#define MS_BSS_8F44         0x80B18F44u /* (bss, by use) */
#define MS_BSS_8F48         0x80B18F48u /* (bss, by use) */
#define MS_BSS_8F4C         0x80B18F4Cu /* (bss, by use) */
#define MS_BSS_8F58         0x80B18F58u /* (bss, by use) */
#define MS_BSS_8F64         0x80B18F64u /* (bss, by use) */
#define MS_BSS_8F68         0x80B18F68u /* (bss, by use) */
#define MS_BSS_8F6C         0x80B18F6Cu /* (bss, by use) */
#define MS_BSS_8F70         0x80B18F70u /* (bss, by use) */
#define MS_BSS_8F74         0x80B18F74u /* (bss, by use) */
#define MS_BSS_8F78         0x80B18F78u /* (bss, by use) */
#define MS_BSS_8F7C         0x80B18F7Cu /* (bss, by use) */
#define MS_BSS_8F80         0x80B18F80u /* (bss, by use) */
#define MS_BSS_8F84         0x80B18F84u /* (bss, by use) */
#define MS_BSS_8F88         0x80B18F88u /* (bss, by use) */
#define MS_BSS_8F8C         0x80B18F8Cu /* (bss, by use) */
#define MS_BSS_8F98         0x80B18F98u /* (bss, by use) */
#define MS_BSS_8FA4         0x80B18FA4u /* (bss, by use) */
#define MS_BSS_8FA8         0x80B18FA8u /* (bss, by use) */
#define MS_BSS_8FAC         0x80B18FACu /* (bss, by use) */
#define MS_BSS_8FB0         0x80B18FB0u /* (bss, by use) */
#define MS_BSS_8FB4         0x80B18FB4u /* (bss, by use) */
#define MS_BSS_8FB8         0x80B18FB8u /* (bss, by use) */
#define MS_BSS_8FBC         0x80B18FBCu /* (bss, by use) */
#define MS_BSS_8FC0         0x80B18FC0u /* (bss, by use) */
#define MS_BSS_8FC4         0x80B18FC4u /* (bss, by use) */
#define MS_BSS_8FC8         0x80B18FC8u /* (bss, by use) */
#define MS_BSS_8FCC         0x80B18FCCu /* (bss, by use) */
#define MS_BSS_8FD8         0x80B18FD8u /* (bss, by use) */
#define MS_BSS_8FE4         0x80B18FE4u /* (bss, by use) */
#define MS_BSS_8FE8         0x80B18FE8u /* (bss, by use) */
#define MS_BSS_8FEC         0x80B18FECu /* (bss, by use) */
#define MS_BSS_8FF0         0x80B18FF0u /* (bss, by use) */
#define MS_BSS_8FF4         0x80B18FF4u /* (bss, by use) */
#define MS_BSS_8FF8         0x80B18FF8u /* (bss, by use) */
#define MS_BSS_8FFC         0x80B18FFCu /* (bss, by use) */
#define MS_BSS_9000         0x80B19000u /* (bss, by use) */
#define MS_BSS_9004         0x80B19004u /* (bss, by use) */
#define MS_BSS_9008         0x80B19008u /* (bss, by use) */
#define MS_BSS_9018         0x80B19018u /* (bss, by use) */
#define MS_BSS_9024         0x80B19024u /* (bss, by use) */
#define MS_BSS_9028         0x80B19028u /* (bss, by use) */
#define MS_BSS_902C         0x80B1902Cu /* (bss, by use) */
#define MS_BSS_9030         0x80B19030u /* (bss, by use) */
#define MS_BSS_9034         0x80B19034u /* (bss, by use) */
#define MS_BSS_9038         0x80B19038u /* (bss, by use) */
#define MS_BSS_903C         0x80B1903Cu /* (bss, by use) */
#define MS_BSS_9040         0x80B19040u /* (bss, by use) */
#define MS_BSS_9044         0x80B19044u /* (bss, by use) */
#define MS_BSS_9048         0x80B19048u /* (bss, by use) */
#define MS_BSS_9058         0x80B19058u /* (bss, by use) */
#define MS_BSS_9064         0x80B19064u /* (bss, by use) */
#define MS_BSS_9068         0x80B19068u /* (bss, by use) */
#define MS_BSS_906C         0x80B1906Cu /* (bss, by use) */
#define MS_BSS_9070         0x80B19070u /* (bss, by use) */
#define MS_BSS_9074         0x80B19074u /* (bss, by use) */
#define MS_BSS_9078         0x80B19078u /* (bss, by use) */
#define MS_BSS_907C         0x80B1907Cu /* (bss, by use) */
#define MS_BSS_9080         0x80B19080u /* (bss, by use) */
#define MS_BSS_9084         0x80B19084u /* (bss, by use) */
#define MS_BSS_9088         0x80B19088u /* (bss, by use) */
#define MS_BSS_9098         0x80B19098u /* (bss, by use) */
#define MS_BSS_90A4         0x80B190A4u /* (bss, by use) */
#define MS_BSS_90A8         0x80B190A8u /* (bss, by use) */
#define MS_BSS_90AC         0x80B190ACu /* (bss, by use) */
#define MS_BSS_90B0         0x80B190B0u /* (bss, by use) */
#define MS_BSS_90B4         0x80B190B4u /* (bss, by use) */
#define MS_BSS_90B8         0x80B190B8u /* (bss, by use) */
#define MS_BSS_90BC         0x80B190BCu /* (bss, by use) */
#define MS_BSS_90C0         0x80B190C0u /* (bss, by use) */
#define MS_BSS_90C4         0x80B190C4u /* (bss, by use) */
#define MS_BSS_90C8         0x80B190C8u /* (bss, by use) */
#define MS_BSS_90D8         0x80B190D8u /* (bss, by use) */
#define MS_BSS_90E4         0x80B190E4u /* (bss, by use) */
#define MS_BSS_90E8         0x80B190E8u /* (bss, by use) */
#define MS_BSS_90EC         0x80B190ECu /* (bss, by use) */
#define MS_BSS_90F0         0x80B190F0u /* (bss, by use) */
#define MS_BSS_90F4         0x80B190F4u /* (bss, by use) */
#define MS_BSS_90F8         0x80B190F8u /* (bss, by use) */
#define MS_BSS_90FC         0x80B190FCu /* (bss, by use) */
#define MS_BSS_9100         0x80B19100u /* (bss, by use) */
#define MS_BSS_9104         0x80B19104u /* (bss, by use) */
#define MS_BSS_9108         0x80B19108u /* (bss, by use) */
#define MS_BSS_9110         0x80B19110u /* (bss, by use) */
#define MS_BSS_9114         0x80B19114u /* (bss, by use) */
#define MS_BSS_9118         0x80B19118u /* (bss, by use) */
#define MS_BSS_911C         0x80B1911Cu /* (bss, by use) */
#define MS_DATA_5DC0        0x80AD5DC0u /* (data, by use) */
#define MS_DATA_CFE8        0x80AFCFE8u /* "g3d/mouse.brres" (data, by use) */
#define MS_DATA_CFF8        0x80AFCFF8u /* "mouse" (data, by use) */
#define MS_DATA_D298        0x80AFD298u /* (data, by use) */
#define MS_DATA_D29C        0x80AFD29Cu /* (data, by use) */
#define MS_DATA_D2A0        0x80AFD2A0u /* (data, by use) */
#define MS_DATA_D2A4        0x80AFD2A4u /* (data, by use) */
#define MS_DATA_D2A8        0x80AFD2A8u /* (data, by use) */
#define MS_DATA_D2AC        0x80AFD2ACu /* (data, by use) */
#define MS_DATA_D2B0        0x80AFD2B0u /* (data, by use) */
#define MS_DATA_D2B4        0x80AFD2B4u /* (data, by use) */
#define MS_DATA_D2B8        0x80AFD2B8u /* (data, by use) */
#define MS_DATA_D2BC        0x80AFD2BCu /* (data, by use) */
#define MS_DATA_D2C0        0x80AFD2C0u /* (data, by use) */
#define MS_DATA_D2C4        0x80AFD2C4u /* (data, by use) */
#define MS_DATA_D2C8        0x80AFD2C8u /* (data, by use) */
#define MS_DATA_D2CC        0x80AFD2CCu /* (data, by use) */
#define MS_DATA_D2D0        0x80AFD2D0u /* (data, by use) */
#define MS_DATA_D2D4        0x80AFD2D4u /* (data, by use) */
#define MS_DATA_D2D8        0x80AFD2D8u /* (data, by use) */
#define MS_DATA_D2DC        0x80AFD2DCu /* (data, by use) */
#define MS_DATA_D468        0x80AFD468u /* (data, by use) */
#define MS_DATA_D49C        0x80AFD49Cu /* (data, by use) */
#define MS_PROFILE          0x80AFCFC8u /* the profile EN_MOUSE (id 136, its build first) and the unit's data after it */
#define MS_PTMF             0x80AFD2E0u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define MS_RO_3308          0x80AD3308u /* 0x80AFCFD4 (rodata, by use) */
#define MS_RO_3324          0x80AD3324u /* 1f (rodata, by use) */
#define MS_RO_3328          0x80AD3328u /* u32 0 (rodata, by use) */
#define MS_RO_332C          0x80AD332Cu /* u32 512 (rodata, by use) */
#define MS_RO_3338          0x80AD3338u /* u32 512 (rodata, by use) */
#define MS_RO_3344          0x80AD3344u /* u32 512 (rodata, by use) */
#define MS_RO_3350          0x80AD3350u /* u32 0 (rodata, by use) */
#define MS_RO_3378          0x80AD3378u /* 2f (rodata, by use) */
#define MS_RO_337C          0x80AD337Cu /* 1f (rodata, by use) */
#define MS_RO_3380          0x80AD3380u /* 1f (rodata, by use) */
#define MS_RO_3388          0x80AD3388u /* -3f (rodata, by use) */
#define MS_RO_338C          0x80AD338Cu /* 3.5f (rodata, by use) */
#define MS_RO_3390          0x80AD3390u /* u32 0 (rodata, by use) */
#define MS_RO_3398          0x80AD3398u /* 24f (rodata, by use) */
#define MS_RO_33A0          0x80AD33A0u /* 3f (rodata, by use) */
#define MS_RO_33A8          0x80AD33A8u /* u32 0 (rodata, by use) */
#define MS_RO_33AC          0x80AD33ACu /* u32 0 (rodata, by use) */
#define MS_RO_33B0          0x80AD33B0u /* u32 0 (rodata, by use) */
#define MS_RO_33B4          0x80AD33B4u /* u32 0 (rodata, by use) */
#define MS_RO_33B8          0x80AD33B8u /* 0x80357BF4 (rodata, by use) */
#define MS_RO_33BC          0x80AD33BCu /* 0xFFFFFFFF (rodata, by use) */
#define MS_RO_33C0          0x80AD33C0u /* 0xFFFFFFFF (rodata, by use) */
#define MS_RO_33C4          0x80AD33C4u /* 0x00FF0000 (rodata, by use) */
#define MS_RO_33C8          0x80AD33C8u /* 5500f (rodata, by use) */
#define MS_RO_33CC          0x80AD33CCu /* 1f (rodata, by use) */
#define MS_RO_33D0          0x80AD33D0u /* -4f (rodata, by use) */
#define MS_RO_33D4          0x80AD33D4u /* 8f (rodata, by use) */
#define MS_RO_33D8          0x80AD33D8u /* 160f (rodata, by use) */
#define MS_RO_33DC          0x80AD33DCu /* 16f (rodata, by use) */
#define MS_RO_33E0          0x80AD33E0u /* -8f (rodata, by use) */
#define MS_RO_33E8          0x80AD33E8u /* u32 0 (rodata, by use) */
#define MS_RO_33F8          0x80AD33F8u /* 256f (rodata, by use) */
#define MS_RO_33FC          0x80AD33FCu /* 80f (rodata, by use) */
#define MS_RO_3400          0x80AD3400u /* 0.5f (rodata, by use) */
#define MS_RO_3408          0x80AD3408u /* 264f (rodata, by use) */
#define MS_RO_340C          0x80AD340Cu /* "?fff@" (rodata, by use) */
#define MS_RO_3410          0x80AD3410u /* 2f (rodata, by use) */
#define MS_STR_DIEFALL      0x80AFD3B4u /* "daEnMouse_c::StateID_DieFall" */
#define MS_STR_DIEFUMI      0x80AFD394u /* "daEnMouse_c::StateID_DieFumi" */
#define MS_STR_PANICRUN     0x80AFD428u /* "daEnMouse_c::StateID_PanicRun" */
#define MS_STR_PANICTURN    0x80AFD448u /* "daEnMouse_c::StateID_PanicTurn" */
#define MS_STR_SLAVE        0x80AFD40Cu /* "daEnMouse_c::StateID_Slave" */
#define MS_STR_TURN         0x80AFD3F0u /* "daEnMouse_c::StateID_Turn" */
#define MS_STR_WALK         0x80AFD3D4u /* "daEnMouse_c::StateID_Walk" */
#define MS_VTABLE           0x80AFD000u /* daEnMouse_c's vtable */
#define NK_BSS_92C0         0x80B192C0u /* (bss, by use) */
#define NK_BSS_92D0         0x80B192D0u /* (bss, by use) */
#define NK_BSS_92DC         0x80B192DCu /* (bss, by use) */
#define NK_BSS_92E0         0x80B192E0u /* (bss, by use) */
#define NK_BSS_92E4         0x80B192E4u /* (bss, by use) */
#define NK_BSS_92E8         0x80B192E8u /* (bss, by use) */
#define NK_BSS_92EC         0x80B192ECu /* (bss, by use) */
#define NK_BSS_92F0         0x80B192F0u /* (bss, by use) */
#define NK_BSS_92F4         0x80B192F4u /* (bss, by use) */
#define NK_BSS_92F8         0x80B192F8u /* (bss, by use) */
#define NK_BSS_92FC         0x80B192FCu /* (bss, by use) */
#define NK_BSS_9300         0x80B19300u /* (bss, by use) */
#define NK_BSS_9310         0x80B19310u /* (bss, by use) */
#define NK_BSS_931C         0x80B1931Cu /* (bss, by use) */
#define NK_BSS_9320         0x80B19320u /* (bss, by use) */
#define NK_BSS_9324         0x80B19324u /* (bss, by use) */
#define NK_BSS_9328         0x80B19328u /* (bss, by use) */
#define NK_BSS_932C         0x80B1932Cu /* (bss, by use) */
#define NK_BSS_9330         0x80B19330u /* (bss, by use) */
#define NK_BSS_9334         0x80B19334u /* (bss, by use) */
#define NK_BSS_9338         0x80B19338u /* (bss, by use) */
#define NK_BSS_933C         0x80B1933Cu /* (bss, by use) */
#define NK_BSS_9340         0x80B19340u /* (bss, by use) */
#define NK_BSS_9350         0x80B19350u /* (bss, by use) */
#define NK_BSS_935C         0x80B1935Cu /* (bss, by use) */
#define NK_BSS_9360         0x80B19360u /* (bss, by use) */
#define NK_BSS_9364         0x80B19364u /* (bss, by use) */
#define NK_BSS_9368         0x80B19368u /* (bss, by use) */
#define NK_BSS_936C         0x80B1936Cu /* (bss, by use) */
#define NK_BSS_9370         0x80B19370u /* (bss, by use) */
#define NK_BSS_9374         0x80B19374u /* (bss, by use) */
#define NK_BSS_9378         0x80B19378u /* (bss, by use) */
#define NK_BSS_937C         0x80B1937Cu /* (bss, by use) */
#define NK_BSS_9380         0x80B19380u /* (bss, by use) */
#define NK_BSS_9390         0x80B19390u /* (bss, by use) */
#define NK_BSS_939C         0x80B1939Cu /* (bss, by use) */
#define NK_BSS_93A0         0x80B193A0u /* (bss, by use) */
#define NK_BSS_93A4         0x80B193A4u /* (bss, by use) */
#define NK_BSS_93A8         0x80B193A8u /* (bss, by use) */
#define NK_BSS_93AC         0x80B193ACu /* (bss, by use) */
#define NK_BSS_93B0         0x80B193B0u /* (bss, by use) */
#define NK_BSS_93B4         0x80B193B4u /* (bss, by use) */
#define NK_BSS_93B8         0x80B193B8u /* (bss, by use) */
#define NK_BSS_93BC         0x80B193BCu /* (bss, by use) */
#define NK_BSS_93C0         0x80B193C0u /* (bss, by use) */
#define NK_BSS_93D0         0x80B193D0u /* (bss, by use) */
#define NK_BSS_93DC         0x80B193DCu /* (bss, by use) */
#define NK_BSS_93E0         0x80B193E0u /* (bss, by use) */
#define NK_BSS_93E4         0x80B193E4u /* (bss, by use) */
#define NK_BSS_93E8         0x80B193E8u /* (bss, by use) */
#define NK_BSS_93EC         0x80B193ECu /* (bss, by use) */
#define NK_BSS_93F0         0x80B193F0u /* (bss, by use) */
#define NK_BSS_93F4         0x80B193F4u /* (bss, by use) */
#define NK_BSS_93F8         0x80B193F8u /* (bss, by use) */
#define NK_BSS_93FC         0x80B193FCu /* (bss, by use) */
#define NK_BSS_9400         0x80B19400u /* (bss, by use) */
#define NK_BSS_9410         0x80B19410u /* (bss, by use) */
#define NK_BSS_941C         0x80B1941Cu /* (bss, by use) */
#define NK_BSS_9420         0x80B19420u /* (bss, by use) */
#define NK_BSS_9424         0x80B19424u /* (bss, by use) */
#define NK_BSS_9428         0x80B19428u /* (bss, by use) */
#define NK_BSS_942C         0x80B1942Cu /* (bss, by use) */
#define NK_BSS_9430         0x80B19430u /* (bss, by use) */
#define NK_BSS_9434         0x80B19434u /* (bss, by use) */
#define NK_BSS_9438         0x80B19438u /* (bss, by use) */
#define NK_BSS_943C         0x80B1943Cu /* (bss, by use) */
#define NK_BSS_9440         0x80B19440u /* (bss, by use) */
#define NK_BSS_9450         0x80B19450u /* (bss, by use) */
#define NK_BSS_945C         0x80B1945Cu /* (bss, by use) */
#define NK_BSS_9460         0x80B19460u /* (bss, by use) */
#define NK_BSS_9464         0x80B19464u /* (bss, by use) */
#define NK_BSS_9468         0x80B19468u /* (bss, by use) */
#define NK_BSS_946C         0x80B1946Cu /* (bss, by use) */
#define NK_BSS_9470         0x80B19470u /* (bss, by use) */
#define NK_BSS_9474         0x80B19474u /* (bss, by use) */
#define NK_BSS_9478         0x80B19478u /* (bss, by use) */
#define NK_BSS_947C         0x80B1947Cu /* (bss, by use) */
#define NK_BSS_9480         0x80B19480u /* (bss, by use) */
#define NK_BSS_948C         0x80B1948Cu /* (bss, by use) */
#define NK_BSS_9498         0x80B19498u /* (bss, by use) */
#define NK_BSS_949C         0x80B1949Cu /* (bss, by use) */
#define NK_BSS_94A0         0x80B194A0u /* (bss, by use) */
#define NK_BSS_94A4         0x80B194A4u /* (bss, by use) */
#define NK_BSS_94A8         0x80B194A8u /* (bss, by use) */
#define NK_BSS_94AC         0x80B194ACu /* (bss, by use) */
#define NK_BSS_94B0         0x80B194B0u /* (bss, by use) */
#define NK_BSS_94B4         0x80B194B4u /* (bss, by use) */
#define NK_BSS_94B8         0x80B194B8u /* (bss, by use) */
#define NK_BSS_94BC         0x80B194BCu /* (bss, by use) */
#define NK_BSS_94C0         0x80B194C0u /* (bss, by use) */
#define NK_BSS_94CC         0x80B194CCu /* (bss, by use) */
#define NK_BSS_94D8         0x80B194D8u /* (bss, by use) */
#define NK_BSS_94DC         0x80B194DCu /* (bss, by use) */
#define NK_BSS_94E0         0x80B194E0u /* (bss, by use) */
#define NK_BSS_94E4         0x80B194E4u /* (bss, by use) */
#define NK_BSS_94E8         0x80B194E8u /* (bss, by use) */
#define NK_BSS_94EC         0x80B194ECu /* (bss, by use) */
#define NK_BSS_94F0         0x80B194F0u /* (bss, by use) */
#define NK_BSS_94F4         0x80B194F4u /* (bss, by use) */
#define NK_BSS_94F8         0x80B194F8u /* (bss, by use) */
#define NK_BSS_94FC         0x80B194FCu /* (bss, by use) */
#define NK_DATA_5DC0        0x80AD5DC0u /* (data, by use) */
#define NK_DATA_DCFC        0x80AFDCFCu /* "nokonokoA" (data, by use) */
#define NK_DATA_DD08        0x80AFDD08u /* "g3d/nokonokoA.brres" (data, by use) */
#define NK_DATA_DD1C        0x80AFDD1Cu /* "nokonoko_shell" (data, by use) */
#define NK_DATA_DD30        0x80AFDD30u /* "Tnokonoko_shell" (data, by use) */
#define NK_DATA_DD40        0x80AFDD40u /* "walkA" (data, by use) */
#define NK_DATA_DD48        0x80AFDD48u /* "Wm_en_quicksand" (data, by use) */
#define NK_DATA_DD58        0x80AFDD58u /* "nokonoko_shell_model" (data, by use) */
#define NK_DATA_DD70        0x80AFDD70u /* "Wm_en_sndlandsmk_s" (data, by use) */
#define NK_DATA_DD84        0x80AFDD84u /* "Wm_en_landsmoke_s" (data, by use) */
#define NK_DATA_DD98        0x80AFDD98u /* "revival" (data, by use) */
#define NK_DATA_DDA0        0x80AFDDA0u /* "revival_shell" (data, by use) */
#define NK_DATA_DDD8        0x80AFDDD8u /* (data, by use) */
#define NK_DATA_DDE4        0x80AFDDE4u /* "head" (data, by use) */
#define NK_DATA_E120        0x80AFE120u /* (data, by use) */
#define NK_DATA_E264        0x80AFE264u /* (data, by use) */
#define NK_DATA_E268        0x80AFE268u /* (data, by use) */
#define NK_DATA_E26C        0x80AFE26Cu /* (data, by use) */
#define NK_DATA_E270        0x80AFE270u /* (data, by use) */
#define NK_DATA_E274        0x80AFE274u /* (data, by use) */
#define NK_DATA_E278        0x80AFE278u /* (data, by use) */
#define NK_DATA_E27C        0x80AFE27Cu /* (data, by use) */
#define NK_DATA_E280        0x80AFE280u /* (data, by use) */
#define NK_DATA_E284        0x80AFE284u /* (data, by use) */
#define NK_DATA_E288        0x80AFE288u /* (data, by use) */
#define NK_DATA_E28C        0x80AFE28Cu /* (data, by use) */
#define NK_DATA_E290        0x80AFE290u /* (data, by use) */
#define NK_DATA_E294        0x80AFE294u /* (data, by use) */
#define NK_DATA_E298        0x80AFE298u /* (data, by use) */
#define NK_DATA_E29C        0x80AFE29Cu /* (data, by use) */
#define NK_DATA_E2A0        0x80AFE2A0u /* (data, by use) */
#define NK_DATA_E2A4        0x80AFE2A4u /* (data, by use) */
#define NK_DATA_E2A8        0x80AFE2A8u /* (data, by use) */
#define NK_DATA_E3C8        0x80AFE3C8u /* (data, by use) */
#define NK_DATA_E3FC        0x80AFE3FCu /* (data, by use) */
#define NK_DATA_E430        0x80AFE430u /* "Wm_en_shellredtail" (data, by use) */
#define NK_DATA_E444        0x80AFE444u /* "Wm_en_shellgreentail" (data, by use) */
#define NK_PROFILE          0x80AFDCF0u /* the profile EN_NOKONOKO (id 54, its build first) and the unit's data after it */
#define NK_PTMF             0x80AFE168u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define NK_RO_3498          0x80AD3498u /* u32 0 (rodata, by use) */
#define NK_RO_34C8          0x80AD34C8u /* u32 0 (rodata, by use) */
#define NK_RO_34CC          0x80AD34CCu /* 8f (rodata, by use) */
#define NK_RO_34D0          0x80AD34D0u /* 9f (rodata, by use) */
#define NK_RO_34D4          0x80AD34D4u /* 8f (rodata, by use) */
#define NK_RO_34E8          0x80AD34E8u /* 0x80095950 (rodata, by use) */
#define NK_RO_34F0          0x80AD34F0u /* 0.5f (rodata, by use) */
#define NK_RO_34F8          0x80AD34F8u /* 0x0800F800 (rodata, by use) */
#define NK_RO_34FC          0x80AD34FCu /* 2.01172f (rodata, by use) */
#define NK_RO_3500          0x80AD3500u /* 1f (rodata, by use) */
#define NK_RO_3504          0x80AD3504u /* u32 0 (rodata, by use) */
#define NK_RO_3508          0x80AD3508u /* 8f (rodata, by use) */
#define NK_RO_350C          0x80AD350Cu /* 16f (rodata, by use) */
#define NK_RO_3510          0x80AD3510u /* 28f (rodata, by use) */
#define NK_RO_3514          0x80AD3514u /* 32f (rodata, by use) */
#define NK_RO_3518          0x80AD3518u /* (double) 2^52: the int-to-float constant (rodata, by use) */
#define NK_RO_3520          0x80AD3520u /* (double) 2^52 + 2^31: the int-to-float constant (rodata, by use) */
#define NK_RO_3528          0x80AD3528u /* 5500f (rodata, by use) */
#define NK_RO_352C          0x80AD352Cu /* -2500f (rodata, by use) */
#define NK_RO_3530          0x80AD3530u /* 0xEAAB1555 (rodata, by use) */
#define NK_RO_3538          0x80AD3538u /* u32 0 (rodata, by use) */
#define NK_RO_3540          0x80AD3540u /* -2f (rodata, by use) */
#define NK_RO_3548          0x80AD3548u /* 2f (rodata, by use) */
#define NK_RO_354C          0x80AD354Cu /* 4f (rodata, by use) */
#define NK_RO_3550          0x80AD3550u /* 1.05f (rodata, by use) */
#define NK_RO_3554          0x80AD3554u /* 1.75f (rodata, by use) */
#define NK_RO_3558          0x80AD3558u /* 2.5f (rodata, by use) */
#define NK_RO_3560          0x80AD3560u /* 5f (rodata, by use) */
#define NK_RO_3564          0x80AD3564u /* -0.1875f (rodata, by use) */
#define NK_RO_3568          0x80AD3568u /* 0.05f (rodata, by use) */
#define NK_RO_356C          0x80AD356Cu /* -4f (rodata, by use) */
#define NK_RO_3570          0x80AD3570u /* 0.475f (rodata, by use) */
#define NK_RO_3574          0x80AD3574u /* 0.25f (rodata, by use) */
#define NK_RO_3578          0x80AD3578u /* 3f (rodata, by use) */
#define NK_STR_BGMDANCE     0x80AFE34Cu /* "daEnNoko_c::StateID_BgmDance" */
#define NK_STR_BGMDANCEED   0x80AFE36Cu /* "daEnNoko_c::StateID_BgmDanceEd" */
#define NK_STR_BLOCKAPPEAR  0x80AFE2B0u /* "daEnNoko_c::StateID_BlockAppear" */
#define NK_STR_SPITOUT_READY 0x80AFE328u /* "daEnNoko_c::StateID_SpitOut_Ready" */
#define NK_STR_TURN         0x80AFE2ECu /* "daEnNoko_c::StateID_Turn" */
#define NK_STR_WAKEUP       0x80AFE38Cu /* "daEnNoko_c::StateID_Wakeup" */
#define NK_STR_WAKEUPTURN   0x80AFE3A8u /* "daEnNoko_c::StateID_WakeupTurn" */
#define NK_STR_WALK         0x80AFE2D0u /* "daEnNoko_c::StateID_Walk" */
#define NK_STR_WINDTURN     0x80AFE308u /* "daEnNoko_c::StateID_WindTurn" */
#define NK_VTABLE           0x80AFDDECu /* daEnNoko_c's vtable */
#define NNL_BSS_9120        0x80B19120u /* (bss, by use) */
#define NNL_BSS_9124        0x80B19124u /* (bss, by use) */
#define NNL_BSS_9128        0x80B19128u /* (bss, by use) */
#define NNL_BSS_912C        0x80B1912Cu /* (bss, by use) */
#define NNL_BSS_9130        0x80B19130u /* (bss, by use) */
#define NNL_BSS_9140        0x80B19140u /* (bss, by use) */
#define NNL_BSS_914C        0x80B1914Cu /* (bss, by use) */
#define NNL_BSS_9150        0x80B19150u /* (bss, by use) */
#define NNL_BSS_9154        0x80B19154u /* (bss, by use) */
#define NNL_BSS_9158        0x80B19158u /* (bss, by use) */
#define NNL_BSS_915C        0x80B1915Cu /* (bss, by use) */
#define NNL_BSS_9160        0x80B19160u /* (bss, by use) */
#define NNL_BSS_9164        0x80B19164u /* (bss, by use) */
#define NNL_BSS_9168        0x80B19168u /* (bss, by use) */
#define NNL_BSS_916C        0x80B1916Cu /* (bss, by use) */
#define NNL_BSS_9170        0x80B19170u /* (bss, by use) */
#define NNL_BSS_9180        0x80B19180u /* (bss, by use) */
#define NNL_BSS_918C        0x80B1918Cu /* (bss, by use) */
#define NNL_BSS_9190        0x80B19190u /* (bss, by use) */
#define NNL_BSS_9194        0x80B19194u /* (bss, by use) */
#define NNL_BSS_9198        0x80B19198u /* (bss, by use) */
#define NNL_BSS_919C        0x80B1919Cu /* (bss, by use) */
#define NNL_BSS_91A0        0x80B191A0u /* (bss, by use) */
#define NNL_BSS_91A4        0x80B191A4u /* (bss, by use) */
#define NNL_BSS_91A8        0x80B191A8u /* (bss, by use) */
#define NNL_BSS_91AC        0x80B191ACu /* (bss, by use) */
#define NNL_DATA_5DC0       0x80AD5DC0u /* (data, by use) */
#define NNL_DATA_D4DC       0x80AFD4DCu /* "net_walk2" (data, by use) */
#define NNL_DATA_D838       0x80AFD838u /* (data, by use) */
#define NNL_PROFILE         0x80AFD4D0u /* the profile EN_NET_NOKONOKO_LR (id 170, its build first) and the unit's data after it */
#define NNL_PTMF            0x80AFD7B0u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define NNL_RO_3420         0x80AD3420u /* 1.5f (rodata, by use) */
#define NNL_RO_3424         0x80AD3424u /* 2f (rodata, by use) */
#define NNL_RO_3428         0x80AD3428u /* u32 0 (rodata, by use) */
#define NNL_RO_3430         0x80AD3430u /* u32 0 (rodata, by use) */
#define NNL_RO_3438         0x80AD3438u /* 1f (rodata, by use) */
#define NNL_RO_3440         0x80AD3440u /* 3f (rodata, by use) */
#define NNL_RO_3448         0x80AD3448u /* 1.1f (rodata, by use) */
#define NNL_RO_344C         0x80AD344Cu /* 0.8f (rodata, by use) */
#define NNL_RO_3450         0x80AD3450u /* 10f (rodata, by use) */
#define NNL_RO_3454         0x80AD3454u /* 8f (rodata, by use) */
#define NNL_RO_3458         0x80AD3458u /* -8f (rodata, by use) */
#define NNL_STR_MOVE        0x80AFD7F8u /* "daEnNetNokoLR_c::StateID_Move" */
#define NNL_STR_TURN        0x80AFD818u /* "daEnNetNokoLR_c::StateID_Turn" */
#define NNL_VTABLE          0x80AFD4E8u /* daEnNetNokoLR_c's vtable */
#define NNU_BSS_91B0        0x80B191B0u /* (bss, by use) */
#define NNU_BSS_91B4        0x80B191B4u /* (bss, by use) */
#define NNU_BSS_91B8        0x80B191B8u /* (bss, by use) */
#define NNU_BSS_91BC        0x80B191BCu /* (bss, by use) */
#define NNU_BSS_91C0        0x80B191C0u /* (bss, by use) */
#define NNU_BSS_91D0        0x80B191D0u /* (bss, by use) */
#define NNU_BSS_91DC        0x80B191DCu /* (bss, by use) */
#define NNU_BSS_91E0        0x80B191E0u /* (bss, by use) */
#define NNU_BSS_91E4        0x80B191E4u /* (bss, by use) */
#define NNU_BSS_91E8        0x80B191E8u /* (bss, by use) */
#define NNU_BSS_91EC        0x80B191ECu /* (bss, by use) */
#define NNU_BSS_91F0        0x80B191F0u /* (bss, by use) */
#define NNU_BSS_91F4        0x80B191F4u /* (bss, by use) */
#define NNU_BSS_91F8        0x80B191F8u /* (bss, by use) */
#define NNU_BSS_91FC        0x80B191FCu /* (bss, by use) */
#define NNU_BSS_9200        0x80B19200u /* (bss, by use) */
#define NNU_BSS_9210        0x80B19210u /* (bss, by use) */
#define NNU_BSS_921C        0x80B1921Cu /* (bss, by use) */
#define NNU_BSS_9220        0x80B19220u /* (bss, by use) */
#define NNU_BSS_9224        0x80B19224u /* (bss, by use) */
#define NNU_BSS_9228        0x80B19228u /* (bss, by use) */
#define NNU_BSS_922C        0x80B1922Cu /* (bss, by use) */
#define NNU_BSS_9230        0x80B19230u /* (bss, by use) */
#define NNU_BSS_9234        0x80B19234u /* (bss, by use) */
#define NNU_BSS_9238        0x80B19238u /* (bss, by use) */
#define NNU_BSS_923C        0x80B1923Cu /* (bss, by use) */
#define NNU_BSS_9240        0x80B19240u /* (bss, by use) */
#define NNU_BSS_9250        0x80B19250u /* (bss, by use) */
#define NNU_BSS_925C        0x80B1925Cu /* (bss, by use) */
#define NNU_BSS_9260        0x80B19260u /* (bss, by use) */
#define NNU_BSS_9264        0x80B19264u /* (bss, by use) */
#define NNU_BSS_9268        0x80B19268u /* (bss, by use) */
#define NNU_BSS_926C        0x80B1926Cu /* (bss, by use) */
#define NNU_BSS_9270        0x80B19270u /* (bss, by use) */
#define NNU_BSS_9274        0x80B19274u /* (bss, by use) */
#define NNU_BSS_9278        0x80B19278u /* (bss, by use) */
#define NNU_BSS_927C        0x80B1927Cu /* (bss, by use) */
#define NNU_BSS_9280        0x80B19280u /* (bss, by use) */
#define NNU_BSS_928C        0x80B1928Cu /* (bss, by use) */
#define NNU_BSS_9298        0x80B19298u /* (bss, by use) */
#define NNU_BSS_929C        0x80B1929Cu /* (bss, by use) */
#define NNU_BSS_92A0        0x80B192A0u /* (bss, by use) */
#define NNU_BSS_92A4        0x80B192A4u /* (bss, by use) */
#define NNU_BSS_92A8        0x80B192A8u /* (bss, by use) */
#define NNU_BSS_92AC        0x80B192ACu /* (bss, by use) */
#define NNU_BSS_92B0        0x80B192B0u /* (bss, by use) */
#define NNU_BSS_92B4        0x80B192B4u /* (bss, by use) */
#define NNU_BSS_92B8        0x80B192B8u /* (bss, by use) */
#define NNU_BSS_92BC        0x80B192BCu /* (bss, by use) */
#define NNU_DATA_5DC0       0x80AD5DC0u /* (data, by use) */
#define NNU_DATA_D87C       0x80AFD87Cu /* "net_walk1" (data, by use) */
#define NNU_DATA_D888       0x80AFD888u /* "net_turn_st" (data, by use) */
#define NNU_DATA_D894       0x80AFD894u /* "net_turn_ed" (data, by use) */
#define NNU_DATA_DBD4       0x80AFDBD4u /* (data, by use) */
#define NNU_DATA_DBD8       0x80AFDBD8u /* (data, by use) */
#define NNU_DATA_DBDC       0x80AFDBDCu /* (data, by use) */
#define NNU_DATA_DBE0       0x80AFDBE0u /* (data, by use) */
#define NNU_DATA_DBE4       0x80AFDBE4u /* (data, by use) */
#define NNU_DATA_DBE8       0x80AFDBE8u /* (data, by use) */
#define NNU_DATA_DBEC       0x80AFDBECu /* (data, by use) */
#define NNU_DATA_DBF0       0x80AFDBF0u /* (data, by use) */
#define NNU_DATA_DBF4       0x80AFDBF4u /* (data, by use) */
#define NNU_DATA_DC84       0x80AFDC84u /* (data, by use) */
#define NNU_DATA_DCB8       0x80AFDCB8u /* (data, by use) */
#define NNU_PROFILE         0x80AFD870u /* the profile EN_NET_NOKONOKO_UD (id 171, its build first) and the unit's data after it */
#define NNU_PTMF            0x80AFDB68u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define NNU_RO_3460         0x80AD3460u /* u32 0 (rodata, by use) */
#define NNU_RO_3464         0x80AD3464u /* u32 2 (rodata, by use) */
#define NNU_RO_3468         0x80AD3468u /* 1.5f (rodata, by use) */
#define NNU_RO_346C         0x80AD346Cu /* 2f (rodata, by use) */
#define NNU_RO_3470         0x80AD3470u /* 2.2f (rodata, by use) */
#define NNU_RO_3478         0x80AD3478u /* 3f (rodata, by use) */
#define NNU_RO_3480         0x80AD3480u /* 1f (rodata, by use) */
#define NNU_RO_3484         0x80AD3484u /* 1.1f (rodata, by use) */
#define NNU_RO_3488         0x80AD3488u /* u32 0 (rodata, by use) */
#define NNU_RO_348C         0x80AD348Cu /* -2f (rodata, by use) */
#define NNU_RO_3490         0x80AD3490u /* -14f (rodata, by use) */
#define NNU_STR_MOVE        0x80AFDBF8u /* "daEnNetNokoUD_c::StateID_Move" */
#define NNU_STR_NETMOVE     0x80AFDC60u /* "daEnNetNokoUD_c::StateID_NetMove" */
#define NNU_STR_TURN_ED     0x80AFDC3Cu /* "daEnNetNokoUD_c::StateID_Turn_Ed" */
#define NNU_STR_TURN_ST     0x80AFDC18u /* "daEnNetNokoUD_c::StateID_Turn_St" */
#define NNU_VTABLE          0x80AFD8A0u /* daEnNetNokoUD_c's vtable */
#define OB_BSS_9500         0x80B19500u /* (bss, by use) */
#define OB_BSS_9510         0x80B19510u /* (bss, by use) */
#define OB_BSS_951C         0x80B1951Cu /* (bss, by use) */
#define OB_BSS_9520         0x80B19520u /* (bss, by use) */
#define OB_BSS_9524         0x80B19524u /* (bss, by use) */
#define OB_BSS_9528         0x80B19528u /* (bss, by use) */
#define OB_BSS_952C         0x80B1952Cu /* (bss, by use) */
#define OB_BSS_9530         0x80B19530u /* (bss, by use) */
#define OB_BSS_9534         0x80B19534u /* (bss, by use) */
#define OB_BSS_9538         0x80B19538u /* (bss, by use) */
#define OB_BSS_953C         0x80B1953Cu /* (bss, by use) */
#define OB_BSS_9540         0x80B19540u /* (bss, by use) */
#define OB_BSS_9550         0x80B19550u /* (bss, by use) */
#define OB_BSS_955C         0x80B1955Cu /* (bss, by use) */
#define OB_BSS_9560         0x80B19560u /* (bss, by use) */
#define OB_BSS_9564         0x80B19564u /* (bss, by use) */
#define OB_BSS_9568         0x80B19568u /* (bss, by use) */
#define OB_BSS_956C         0x80B1956Cu /* (bss, by use) */
#define OB_BSS_9570         0x80B19570u /* (bss, by use) */
#define OB_BSS_9574         0x80B19574u /* (bss, by use) */
#define OB_BSS_9578         0x80B19578u /* (bss, by use) */
#define OB_BSS_957C         0x80B1957Cu /* (bss, by use) */
#define OB_BSS_9580         0x80B19580u /* (bss, by use) */
#define OB_BSS_9590         0x80B19590u /* (bss, by use) */
#define OB_BSS_959C         0x80B1959Cu /* (bss, by use) */
#define OB_BSS_95A0         0x80B195A0u /* (bss, by use) */
#define OB_BSS_95A4         0x80B195A4u /* (bss, by use) */
#define OB_BSS_95A8         0x80B195A8u /* (bss, by use) */
#define OB_BSS_95AC         0x80B195ACu /* (bss, by use) */
#define OB_BSS_95B0         0x80B195B0u /* (bss, by use) */
#define OB_BSS_95B4         0x80B195B4u /* (bss, by use) */
#define OB_BSS_95B8         0x80B195B8u /* (bss, by use) */
#define OB_BSS_95BC         0x80B195BCu /* (bss, by use) */
#define OB_BSS_95C0         0x80B195C0u /* (bss, by use) */
#define OB_BSS_95D0         0x80B195D0u /* (bss, by use) */
#define OB_BSS_95DC         0x80B195DCu /* (bss, by use) */
#define OB_BSS_95E0         0x80B195E0u /* (bss, by use) */
#define OB_BSS_95E4         0x80B195E4u /* (bss, by use) */
#define OB_BSS_95E8         0x80B195E8u /* (bss, by use) */
#define OB_BSS_95EC         0x80B195ECu /* (bss, by use) */
#define OB_BSS_95F0         0x80B195F0u /* (bss, by use) */
#define OB_BSS_95F4         0x80B195F4u /* (bss, by use) */
#define OB_BSS_95F8         0x80B195F8u /* (bss, by use) */
#define OB_BSS_95FC         0x80B195FCu /* (bss, by use) */
#define OB_DATA_D508        0x80ADD508u /* (data, by use) */
#define OB_DATA_EEC8        0x80AFEEC8u /* (data, by use) */
#define OB_PROFILE          0x80AFE788u /* the profile EN_OBJ_HATENA_BLOCK (id 512, its build first) and the unit's data after it */
#define OB_PTMF             0x80AFEDA8u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define OB_RO_35B0          0x80AD35B0u /* u32 0 (rodata, by use) */
#define OB_RO_35D8          0x80AD35D8u /* 0x00310031 (rodata, by use) */
#define OB_RO_35E0          0x80AD35E0u /* 1f (rodata, by use) */
#define OB_RO_3600          0x80AD3600u /* 8f (rodata, by use) */
#define OB_RO_3604          0x80AD3604u /* 500f (rodata, by use) */
#define OB_RO_3608          0x80AD3608u /* -3000f (rodata, by use) */
#define OB_RO_360C          0x80AD360Cu /* u32 0 (rodata, by use) */
#define OB_RO_3610          0x80AD3610u /* 1f (rodata, by use) */
#define OB_RO_3614          0x80AD3614u /* 48f (rodata, by use) */
#define OB_RO_3618          0x80AD3618u /* -8f (rodata, by use) */
#define OB_RO_361C          0x80AD361Cu /* 16f (rodata, by use) */
#define OB_RO_3620          0x80AD3620u /* 0.5f (rodata, by use) */
#define OB_RO_3624          0x80AD3624u /* 4f (rodata, by use) */
#define OB_RO_3628          0x80AD3628u /* 5f (rodata, by use) */
#define OB_RO_362C          0x80AD362Cu /* 14f (rodata, by use) */
#define OB_STR_HITWAIT      0x80AFEEA8u /* "daEnObjBlock_c::StateID_HitWait" */
#define OB_STR_SERCHOBJPOLID 0x80AFEE5Cu /* "daEnObjBlock_c::StateID_SerchObjPolID" */
#define OB_STR_SERCHRAILID  0x80AFEE38u /* "daEnObjBlock_c::StateID_SerchRailID" */
#define OB_STR_WAIT         0x80AFEE84u /* "daEnObjBlock_c::StateID_Wait" */
#define OB_VTABLE           0x80AFE7D0u /* daEnObjBlock_c's vtable */
#define OD_DATA_5DC0        0x80AD5DC0u /* (data, by use) */
#define OD_DATA_E47C        0x80AFE47Cu /* "g3d/obj_door_obake.brres" (data, by use) */
#define OD_DATA_E498        0x80AFE498u /* "obj_door_obake" (data, by use) */
#define OD_DATA_E4A8        0x80AFE4A8u /* "obj_obake_door" (data, by use) */
#define OD_PROFILE          0x80AFE470u /* the profile EN_OBAKEDOOR (id 230, its build first) and the unit's data after it */
#define OD_RO_3580          0x80AD3580u /* u32 0 (rodata, by use) */
#define OD_RO_35A4          0x80AD35A4u /* u32 0 (rodata, by use) */
#define OD_RO_35A8          0x80AD35A8u /* 1f (rodata, by use) */
#define OD_VTABLE           0x80AFE4B8u /* daEnObakedoor_c's vtable */
#define OPN_DATA_9B28       0x80AF9B28u /* (data, by use) */
#define OPN_DATA_A268       0x80AFA268u /* (data, by use) */
#define OPN_DATA_A298       0x80AFA298u /* (data, by use) */
#define OPN_DATA_A2C8       0x80AFA2C8u /* (data, by use) */
#define OPN_DATA_A2E0       0x80AFA2E0u /* (data, by use) */
#define OPN_RO_3668         0x80AD3668u /* u32 0 (rodata, by use) */
#define OPN_RO_3694         0x80AD3694u /* 0.5f (rodata, by use) */
#define OPN_RO_3698         0x80AD3698u /* -4f (rodata, by use) */
#define OPN_RO_369C         0x80AD369Cu /* 2f (rodata, by use) */
#define OPN_RO_36A0         0x80AD36A0u /* 5f (rodata, by use) */
#define OPN_RO_36A4         0x80AD36A4u /* u32 0 (rodata, by use) */
#define OPN_RO_36A8         0x80AD36A8u /* -22f (rodata, by use) */
#define OPN_RO_36AC         0x80AD36ACu /* 4f (rodata, by use) */
#define OPN_RO_36B0         0x80AD36B0u /* 22f (rodata, by use) */
#define OPN_RO_36B4         0x80AD36B4u /* 16f (rodata, by use) */
#define OPN_RO_36B8         0x80AD36B8u /* (double) 2^52 + 2^31: the int-to-float constant (rodata, by use) */
#define OPN_RO_36C0         0x80AD36C0u /* 1f (rodata, by use) */
#define OPN_VTABLE          0x80B00174u /* daEnObjPolNeedleUd_c's vtable */
#define OPN_VTABLE_D        0x80AFF6C4u /* EN_OBJ_POL_NEEDLE_D's class's vtable */
#define OPN_VTABLE_LR       0x80AFFC1Cu /* EN_OBJ_POL_NEEDLE_LR's class's vtable */
#define OPN_VTABLE_R        0x80AFFEC8u /* EN_OBJ_POL_NEEDLE_R's class's vtable */
#define OPN_VTABLE_U        0x80AFF970u /* EN_OBJ_POL_NEEDLE_U's class's vtable */
#define OPN_VTABLE_UD       0x80AFF418u /* EN_OBJ_POL_NEEDLE_UD's class's vtable */
#define OP_BSS_9600         0x80B19600u /* (bss, by use) */
#define OP_BSS_9610         0x80B19610u /* (bss, by use) */
#define OP_BSS_961C         0x80B1961Cu /* (bss, by use) */
#define OP_BSS_9620         0x80B19620u /* (bss, by use) */
#define OP_BSS_9624         0x80B19624u /* (bss, by use) */
#define OP_BSS_9628         0x80B19628u /* (bss, by use) */
#define OP_BSS_962C         0x80B1962Cu /* (bss, by use) */
#define OP_BSS_9630         0x80B19630u /* (bss, by use) */
#define OP_BSS_9634         0x80B19634u /* (bss, by use) */
#define OP_BSS_9638         0x80B19638u /* (bss, by use) */
#define OP_BSS_963C         0x80B1963Cu /* (bss, by use) */
#define OP_BSS_9640         0x80B19640u /* (bss, by use) */
#define OP_BSS_9650         0x80B19650u /* (bss, by use) */
#define OP_BSS_965C         0x80B1965Cu /* (bss, by use) */
#define OP_BSS_9660         0x80B19660u /* (bss, by use) */
#define OP_BSS_9664         0x80B19664u /* (bss, by use) */
#define OP_BSS_9668         0x80B19668u /* (bss, by use) */
#define OP_BSS_966C         0x80B1966Cu /* (bss, by use) */
#define OP_BSS_9670         0x80B19670u /* (bss, by use) */
#define OP_BSS_9674         0x80B19674u /* (bss, by use) */
#define OP_BSS_9678         0x80B19678u /* (bss, by use) */
#define OP_BSS_967C         0x80B1967Cu /* (bss, by use) */
#define OP_BSS_9680         0x80B19680u /* (bss, by use) */
#define OP_BSS_9690         0x80B19690u /* (bss, by use) */
#define OP_BSS_969C         0x80B1969Cu /* (bss, by use) */
#define OP_BSS_96A0         0x80B196A0u /* (bss, by use) */
#define OP_BSS_96A4         0x80B196A4u /* (bss, by use) */
#define OP_BSS_96A8         0x80B196A8u /* (bss, by use) */
#define OP_BSS_96AC         0x80B196ACu /* (bss, by use) */
#define OP_BSS_96B0         0x80B196B0u /* (bss, by use) */
#define OP_BSS_96B4         0x80B196B4u /* (bss, by use) */
#define OP_BSS_96B8         0x80B196B8u /* (bss, by use) */
#define OP_BSS_96BC         0x80B196BCu /* (bss, by use) */
#define OP_BSS_96C0         0x80B196C0u /* (bss, by use) */
#define OP_BSS_96C8         0x80B196C8u /* (bss, by use) */
#define OP_BSS_96CC         0x80B196CCu /* (bss, by use) */
#define OP_BSS_96D0         0x80B196D0u /* (bss, by use) */
#define OP_BSS_96D4         0x80B196D4u /* (bss, by use) */
#define OP_DATA_9B28        0x80AF9B28u /* (data, by use) */
#define OP_DATA_A268        0x80AFA268u /* (data, by use) */
#define OP_DATA_A298        0x80AFA298u /* (data, by use) */
#define OP_DATA_A2C8        0x80AFA2C8u /* (data, by use) */
#define OP_DATA_A2E0        0x80AFA2E0u /* (data, by use) */
#define OP_DATA_EF0C        0x80AFEF0Cu /* (data, by use) */
#define OP_DATA_EF18        0x80AFEF18u /* (data, by use) */
#define OP_DATA_EF24        0x80AFEF24u /* (data, by use) */
#define OP_DATA_F39C        0x80AFF39Cu /* (data, by use) */
#define OP_PROFILE          0x80AFEF00u /* the profile EN_OBJ_POL (id 436, its build first) and the unit's data after it */
#define OP_PTMF             0x80AFF2D8u /* the states' functions as PTMFs (finalize, execute, initialize per state, 12 bytes each) */
#define OP_RO_3638          0x80AD3638u /* u32 0 (rodata, by use) */
#define OP_RO_363C          0x80AD363Cu /* 0.5f (rodata, by use) */
#define OP_RO_3640          0x80AD3640u /* -256f (rodata, by use) */
#define OP_RO_3644          0x80AD3644u /* 16f (rodata, by use) */
#define OP_RO_3648          0x80AD3648u /* 128f (rodata, by use) */
#define OP_RO_364C          0x80AD364Cu /* -128f (rodata, by use) */
#define OP_RO_3650          0x80AD3650u /* 736f (rodata, by use) */
#define OP_RO_3658          0x80AD3658u /* (double) 2^52 + 2^31: the int-to-float constant (rodata, by use) */
#define OP_RO_3660          0x80AD3660u /* 256f (rodata, by use) */
#define OP_RO_3664          0x80AD3664u /* 80f (rodata, by use) */
#define OP_STR_MOVENORMAL   0x80AFF37Cu /* "daEnOP_c::StateID_MoveNormal" */
#define OP_STR_STILL        0x80AFF348u /* "daEnOP_c::StateID_Still" */
#define OP_STR_VANISH       0x80AFF360u /* "daEnOP_c::StateID_Vanish" */
#define OP_VTABLE           0x80AFEF30u /* daEnOP_c's vtable */

/* ================================================================== daEnMiddleKuribo_c (mkr, linked 0x80A69C60-0x80A6ACAF) */

/* 0x80A69C60: the profile's build (EN_MIDDLE_KURIBO): new daEnMiddleKuribo_c, its constructor inlined */
static void mkr_build(GM_CTX) {
    I2_FN(0x80A69C60u);
    R(3) = 1904;
    BL(0x80A69C80u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A69C90u, hle___ct__5dEn_cFv);
        R(4) = 0x80300000u;
        R(3) = R(30) + 1316;
        R(4) = D_80304E10;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80A69CA4u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80A69CB4u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1412);
        R(3) = R(29);
        BL(0x80A69CC0u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = 0x80AD0000u;
        R(4) = 0x80330000u;
        R(3) = MKR_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(3));
        R(4) = D_803295D8;
        gm_set_u32(R(30) + 1468, R(31));
        R(3) = R(30) + 1484;
        gm_set_u32(R(30) + 1472, R(4));
        gm_set_u32(R(30) + 1476, R(31));
        gm_set_u32(R(30) + 1480, R(31));
        BL(0x80A69CECu, hle___ct__12mAllocator_cFv);
        R(3) = 0x80330000u;
        NV_R(29, R(30) + 1520);
        R(3) = D_80329548;
        gm_set_u32(R(30) + 1472, R(3));
        R(3) = R(29);
        gm_set_u32(R(30) + 1512, R(31));
        BL(0x80A69D08u, hle___ct__Q23EGG6EffectFv);
        R(4) = 0x80330000u;
        R(3) = 0x80B00000u;
        R(4) = D_80329958;
        gm_set_u32(R(29) + 0, R(4));
        R(3) = MKR_VTABLE;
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

/* 0x80A69D60: vf2BC (vtable + 0x2BC) (past dEn_c's slots: the class's own) */
static void mkr_vf2BC(GM_CTX) {
    I2_FN(0x80A69D60u);
    R(6) = 0;
    NV_R(31, MKR_RO_3130);
    NV_R(30, R(3));
    LFS(0, MKR_RO_314C);
    R(4) = R(30);
    STFS(R(3) + AC_SCALE_X, 0);
    R(5) = MKR_RO_3130;
    R(7) = MKR_RO_3140;
    STFS(R(3) + AC_SCALE_Y, 0);
    STFS(R(3) + AC_SCALE_Z, 0);
    R(3) = R(3) + 492;
    BL(0x80A69DA8u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(0) = gm_u32(R(30) + 4);
    R(3) = 2;
    LFS(7, MKR_RO_3150);
    R(4) = 0x80430000u;
    R(5) = gm_u8(R(30) + 913);
    R(0) = rotl32(R(0), 4) & 0x1u;
    CR0(ctx, R(0));
    LFS(6, MKR_RO_3154);
    R(7) = 0x80430000u;
    R(6) = 0x80430000u;
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    LFS(5, MKR_RO_3158);
    R(4) = D_8042BB20;
    LFS(1, MKR_RO_315C);
    LFS(4, D_8042BB08);
    LFS(3, D_8042BB0C);
    LFS(2, R(4) + R(0));
    LFS(0, MKR_RO_3160);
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
    gm_set_u16(R(30) + 1864, R(3));
    gm_set_u32(R(30) + 1304, R(3));
    STFS(R(30) + 356, 7);
    STFS(R(30) + 360, 1);
    STFS(R(30) + 364, 0);
    STFS(R(30) + 368, 1);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = MKR_BSS_8D38;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A69E4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = 0x80350000u;
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_803535EC;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A69E6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A69E90: Normal_VsEnHitCheck (vtable + 0xF4) */
static void mkr_Normal_VsEnHitCheck(GM_CTX) {
    I2_FN(0x80A69E90u);
    int skip_80A69EE0 = 0;
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 840);
    LFS(1, R(4) + 92);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80AD0000u;
        LFS(0, MKR_RO_3150);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 1)) skip_80A69EE0 = 1;
    }
    if (!skip_80A69EE0) {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            return;
        }
        R(4) = 0x80AD0000u;
        LFS(0, MKR_RO_3150);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            return;
        }
    }
    { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A69EF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = MKR_BSS_8D38;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A69F08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(30) + AC_SPEED_X);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        STFS(R(30) + AC_SPEED_X, 0);
        return;
    }
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A69F3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    NV_R(31, 0x80350000u);
    R(4) = D_8035362C;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A69F54u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(4) = D_8035362C;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A69F7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A69FA0: vf2C8 (vtable + 0x2C8) (past dEn_c's slots: the class's own) */
static void mkr_vf2C8(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(5) = MKR_RO_3168;
    LFS(1, R(5) + R(0));
    LFS(0, MKR_RO_3150);
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + AC_SPEED_Y, 0);
}

/* 0x80A69FD0: vf2D0 (vtable + 0x2D0) (past dEn_c's slots: the class's own) */
static void mkr_vf2D0(GM_CTX) {
    I2_FN(0x80A69FD0u);
    gptr sp = gm_frame_sp;
    int skip_80A6A0AC = 0;
    NV_R(31, MKR_RO_3130);
    NV_R(30, R(3));
    LFS(0, MKR_RO_3170);
    R(3) = R(3) + 492;
    STFS(sp + 8, 0);
    STFS(sp + 12, 0);
    STFS(sp + 16, 0);
    BL(0x80A6A008u, isFoot__5dBc_cFv_80070CB0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(1, MKR_RO_3174);
        R(3) = R(30) + 1412;
        BL(0x80A6A01Cu, hle_querySomething__Q23m3d6fanm_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            LFS(1, MKR_RO_3178);
            R(3) = R(30) + 1412;
            BL(0x80A6A030u, hle_querySomething__Q23m3d6fanm_cFv);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) skip_80A6A0AC = 1;
        }
        if (!skip_80A6A0AC) {
            LFS(1, R(30) + 1820);
            R(3) = R(30) + 492;
            LFS(0, MKR_RO_317C);
            LFS(3, R(30) + 1824);
            LFS(2, R(30) + 1816);
            FS(0, F(1) - F(0));
            STFS(sp + 20, 2);
            STFS(sp + 24, 0);
            STFS(sp + 28, 3);
            BL(0x80A6A060u, getFootAttr__5dBc_cFv_80070720);
            R(0) = R(3) & 0xFFFFu;
            cr_cmp_u(ctx, 0, R(0), 0xCu);
            if (CR_BIT(ctx, 2)) {
                R(3) = 0x80B00000u;
                R(5) = sp + 20;
                R(3) = MKR_DATA_C534;
                R(7) = sp + 8;
                R(4) = 0;
                R(6) = 0;
                BL(0x80A6A088u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
                return;
            }
            R(3) = 0x80B00000u;
            R(5) = sp + 20;
            R(3) = MKR_DATA_C548;
            R(7) = sp + 8;
            R(4) = 0;
            R(6) = 0;
            BL(0x80A6A0A8u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
            return;
        }
        LFS(1, MKR_RO_3180);
        R(3) = R(30) + 1412;
        BL(0x80A6A0B8u, hle_querySomething__Q23m3d6fanm_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            LFS(1, MKR_RO_3184);
            R(3) = R(30) + 1412;
            BL(0x80A6A0CCu, hle_querySomething__Q23m3d6fanm_cFv);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                return;
            }
        }
        LFS(1, R(30) + 1832);
        R(3) = R(30) + 492;
        LFS(0, MKR_RO_317C);
        LFS(3, R(30) + 1836);
        LFS(2, R(30) + 1828);
        FS(0, F(1) - F(0));
        STFS(sp + 20, 2);
        STFS(sp + 24, 0);
        STFS(sp + 28, 3);
        BL(0x80A6A0FCu, getFootAttr__5dBc_cFv_80070720);
        R(0) = R(3) & 0xFFFFu;
        cr_cmp_u(ctx, 0, R(0), 0xCu);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0x80B00000u;
            R(5) = sp + 20;
            R(3) = MKR_DATA_C534;
            R(7) = sp + 8;
            R(4) = 0;
            R(6) = 0;
            BL(0x80A6A124u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        } else {
            R(3) = 0x80B00000u;
            R(5) = sp + 20;
            R(3) = MKR_DATA_C548;
            R(7) = sp + 8;
            R(4) = 0;
            R(6) = 0;
            BL(0x80A6A144u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
        }
    }
}

/* 0x80A6A160: vf2DC (vtable + 0x2DC) (past dEn_c's slots: the class's own) */
static void mkr_vf2DC(GM_CTX) {
    I2_FN(0x80A6A160u);
    gptr sp = gm_frame_sp;
    R(4) = R(3);
    R(3) = sp + 20;
    NV_R(31, MKR_PROFILE);
    BL(0x80A6A184u, hle_Actor_GetVec3WithValuesAdded);
    R(4) = 0x80AD0000u;
    R(3) = MKR_DATA_C558;
    LFS(0, MKR_RO_3188);
    R(5) = sp + 20;
    STFS(sp + 8, 0);
    R(7) = sp + 8;
    R(4) = 0;
    R(6) = 0;
    STFS(sp + 12, 0);
    STFS(sp + 16, 0);
    BL(0x80A6A1B0u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = MKR_DATA_C570;
    R(5) = sp + 20;
    R(7) = sp + 8;
    R(4) = 0;
    R(6) = 0;
    BL(0x80A6A1C8u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = MKR_DATA_C588;
    R(5) = sp + 20;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x80A6A1E0u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x80A6A200: vf2E8 (vtable + 0x2E8) (past dEn_c's slots: the class's own) */
static void mkr_vf2E8(GM_CTX) {
    I2_FN(0x80A6A200u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    R(6) = 0;
    R(5) = sp + 20;
    LFS(1, MKR_RO_318C);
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
    R(4) = R(31) | 0x4u;
    R(3) = 51;
    STFS(sp + 28, 4);
    STFS(sp + 8, 0);
    STFS(sp + 12, 3);
    STFS(sp + 16, 4);
    BL(0x80A6A264u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    R(4) = R(31) | 0x1000000u;
    R(5) = sp + 8;
    R(4) = R(4) | 0x4u;
    R(3) = 51;
    R(6) = 0;
    R(7) = 0;
    BL(0x80A6A280u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
}

/* 0x80A6A2A0: vf2EC (vtable + 0x2EC) (past dEn_c's slots: the class's own) */
static void mkr_vf2EC(GM_CTX) {
    I2_FN(0x80A6A2A0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    R(6) = 0;
    R(5) = sp + 20;
    LFS(1, MKR_RO_3190);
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
    R(4) = R(31) | 0x5u;
    R(3) = 51;
    STFS(sp + 28, 4);
    STFS(sp + 8, 0);
    STFS(sp + 12, 3);
    STFS(sp + 16, 4);
    BL(0x80A6A304u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    R(4) = R(31) | 0x1000000u;
    R(5) = sp + 8;
    R(4) = R(4) | 0x5u;
    R(3) = 51;
    R(6) = 0;
    R(7) = 0;
    BL(0x80A6A320u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
}

/* 0x80A6A340: CreateIceActors (vtable + 0x22C) (dEn_c's slot: CreateIceActors) */
static void mkr_CreateIceActors(GM_CTX) {
    I2_FN(0x80A6A340u);
    gptr sp = gm_frame_sp;
    R(7) = 0x80AD0000u;
    R(6) = 0;
    R(7) = MKR_RO_3130;
    LFS(3, MKR_RO_31A4);
    R(4) = MKR_RO_3198;
    LFS(2, MKR_RO_31A0);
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
    LFS(2, MKR_RO_31A8);
    gm_set_u32(sp + 36, R(6));
    LFS(1, MKR_RO_31AC);
    R(5) = 1;
    gm_set_u32(sp + 44, R(6));
    LFS(0, MKR_RO_3150);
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
    BL(0x80A6A434u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    R(4) = 0x809B0000u;
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x80A6A450u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x80A6A470: initializeState_Born (daEnMiddleKuribo_c::StateID_Born) */
static void mkr_initializeState_Born(GM_CTX) {
    I2_FN(0x80A6A470u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80B20000u;
    NV_R(31, R(3));
    NV_R(30, MKR_RO_3130);
    R(0) = gm_u8(MKR_BSS_8D68);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80B20000u;
        LFS(2, MKR_RO_31B0);
        R(3) = MKR_BSS_8D70;
        LFS(1, MKR_RO_31B4);
        LFS(0, MKR_RO_31B8);
        R(0) = 1;
        STFS(MKR_BSS_8D70, 2);
        STFS(MKR_BSS_8D74, 1);
        STFS(MKR_BSS_8D78, 0);
        STFS(MKR_BSS_8D7C, 1);
        gm_set_u8(MKR_BSS_8D68, R(0));
    }
    R(4) = 0x80B00000u;
    LFS(1, MKR_RO_3150);
    R(3) = R(31);
    R(5) = 0;
    R(4) = MKR_DATA_C59C;
    BL(0x80A6A4E4u, fn_80034260);
    R(0) = gm_u32(R(31) + 4);
    LFS(0, MKR_RO_31BC);
    R(0) = rotl32(R(0), 8) & 0xFu;
    CR0(ctx, R(0));
    STFS(R(31) + 276, 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(1, R(31) + AC_POS_Z);
        LFS(0, MKR_RO_31C0);
        FS(0, F(1) + F(0));
        STFS(R(31) + AC_POS_Z, 0);
    }
    R(3) = 0x80B20000u;
    LFS(0, MKR_RO_3150);
    R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
    STFS(R(31) + AC_SPEED_Z, 0);
    R(3) = MKR_BSS_8D70;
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
    R(5) = D_8042C1A4;
    R(4) = R(31);
    R(0) = R(0) ^ 0x1u;
    R(3) = sp + 8;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = (uint32_t)gm_s16(R(5) + R(0));
    gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
    BL(0x80A6A580u, hle_Actor_GetVec3WithValuesAdded);
    R(3) = 0x80B00000u;
    R(5) = sp + 8;
    R(3) = MKR_DATA_C588;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x80A6A59Cu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6A5B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = 1;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80A6A5D0: finalizeState_Born (daEnMiddleKuribo_c::StateID_Born) */
static void mkr_finalizeState_Born(GM_CTX) {
}

/* 0x80A6A5E0: executeState_Born (daEnMiddleKuribo_c::StateID_Born) */
static void mkr_executeState_Born(GM_CTX) {
    I2_FN(0x80A6A5E0u);
    int skip_80A6A6E4 = 0;
    int skip_80A6A730 = 0;
    NV_R(31, MKR_RO_3130);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A6A614u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80A6A61Cu, hle_HandleXSpeed);
    R(3) = R(30);
    BL(0x80A6A624u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80A6A62Cu, hle_doSpriteMovement);
    R(3) = R(30) + 492;
    R(4) = 0;
    BL(0x80A6A638u, checkHead__5dBc_cFUl_8006EF40);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(30) + AC_SPEED_Y);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(3) = R(30) + 492;
    R(4) = 0;
    BL(0x80A6A658u, checkWall__5dBc_cFPf_8006FA40);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, MKR_RO_3150);
        STFS(R(30) + AC_SPEED_X, 0);
    }
    R(0) = gm_u32(R(30) + 864);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (CR_BIT(ctx, 2)) skip_80A6A6E4 = 1;
        if (!skip_80A6A6E4) {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
            if (CR_BIT(ctx, 2)) skip_80A6A730 = 1;
            if (!skip_80A6A730) {
                return;
            }
        }
    }
    if (!skip_80A6A6E4 && !skip_80A6A730) {
        LFS(1, R(30) + AC_SPEED_Y);
        LFS(0, MKR_RO_3150);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 0)) {
            return;
        }
        R(3) = R(30) + 492;
        BL(0x80A6A6A0u, checkFootEnm__5dBc_cFv_80072BC0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            return;
        }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 156);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A6A6BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(1, MKR_RO_31C4);
        R(3) = R(30) + 1412;
        BL(0x80A6A6C8u, hle_setUpdateRate__Q23m3d6banm_cFf);
        LFS(1, MKR_RO_31C8);
        R(0) = 2;
        LFS(0, R(30) + AC_SPEED_Y);
        gm_set_u32(R(30) + 864, R(0));
        FS(0, F(1) * F(0));
        STFS(R(30) + AC_SPEED_Y, 0);
        return;
    }
    if (!skip_80A6A730) {
        R(3) = R(30) + 492;
        BL(0x80A6A6ECu, checkFootEnm__5dBc_cFv_80072BC0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            return;
        }
        LFS(1, MKR_RO_3188);
        R(3) = R(30) + 1412;
        BL(0x80A6A700u, hle_setUpdateRate__Q23m3d6banm_cFf);
        R(4) = gm_u32(R(30) + 376);
        R(3) = 10;
        LFS(0, MKR_RO_3150);
        R(0) = 3;
        R(4) = R(4) | 0x7u;
        gm_set_u32(R(30) + 376, R(4));
        gm_set_u16(R(30) + 1280, R(3));
        STFS(R(30) + AC_SPEED_X, 0);
        STFS(R(30) + AC_SPEED_Y, 0);
        STFS(R(30) + AC_SPEED_Z, 0);
        gm_set_u32(R(30) + 864, R(0));
        return;
    }
    R(3) = R(30) + 492;
    BL(0x80A6A738u, checkFootEnm__5dBc_cFv_80072BC0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, MKR_RO_3150);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(0) = gm_u16(R(30) + 1280);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 716);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A6A768u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(4) = 0x80350000u;
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_8035362C;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A6A784u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A6A7A0: vf2CC (vtable + 0x2CC) (past dEn_c's slots: the class's own) */
static void mkr_vf2CC(GM_CTX) {
    I2_FN(0x80A6A7A0u);
    R(5) = 0x80AD0000u;
    R(4) = MKR_DATA_C938;
    LFS(1, MKR_RO_315C);
    R(5) = 0;
    NV_R(31, R(3));
    BL(0x80A6A7CCu, fn_80034260);
    R(4) = 0x80B00000u;
    R(3) = R(31);
    R(4) = MKR_DATA_C92C;
    R(5) = 0;
    BL(0x80A6A7E0u, fn_800342F0);
}

/* 0x80A6A800: vf2E0 (vtable + 0x2E0) (past dEn_c's slots: the class's own) */
static void mkr_vf2E0(GM_CTX) {
    I2_FN(0x80A6A800u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(D_80429D5C));
    R(4) = R(5) + 172;
    BL(0x80A6A828u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 510;
    R(6) = 0;
    BL(0x80A6A83Cu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x80A6A850: vf2D8 (vtable + 0x2D8) (past dEn_c's slots: the class's own) */
static void mkr_vf2D8(GM_CTX) {
    I2_FN(0x80A6A850u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(D_80429D5C));
    R(4) = R(5) + 172;
    BL(0x80A6A878u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 510;
    R(6) = 0;
    BL(0x80A6A88Cu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x80A6A8A0: vf2D4 (vtable + 0x2D4) (past dEn_c's slots: the class's own) */
static void mkr_vf2D4(GM_CTX) {
    I2_FN(0x80A6A8A0u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(D_80429D5C));
    R(4) = R(5) + 172;
    BL(0x80A6A8C8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 511;
    R(6) = 0;
    BL(0x80A6A8DCu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x80A6A8F0: vf2E4 (vtable + 0x2E4) (past dEn_c's slots: the class's own) */
static void mkr_vf2E4(GM_CTX) {
}

/* 0x80A6A900: vf230 (vtable + 0x230) (dEn_c's slot: _vf230) */
static void mkr_vf230(GM_CTX) {
    I2_FN(0x80A6A900u);
    R(5) = 0x80AD0000u;
    R(4) = MKR_DATA_C944;
    LFS(1, MKR_RO_3150);
    R(5) = 0;
    NV_R(31, R(3));
    BL(0x80A6A92Cu, fn_80034260);
    R(4) = 0x80AD0000u;
    R(3) = R(31) + 1412;
    LFS(1, MKR_RO_31CC);
    BL(0x80A6A93Cu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
}

/* 0x80A6A950: dtor (vtable + 0x48) */
static void mkr_dtor(GM_CTX) {
    I2_FN(0x80A6A950u);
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
                BL(0x80A6A998u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
                cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(31);
                    R(4) = 0;
                    BL(0x80A6A9ACu, hle___dt__Q23EGG6EffectFv);
                }
            }
            R(3) = R(29) + 1472;
            R(4) = -1;
            BL(0x80A6A9B8u, hle___dt__Q23m3d11anmTexPat_cFv);
            { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80A6A9C8u, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(29) + 1348;
            R(4) = -1;
            BL(0x80A6A9D4u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(29) + 1316;
            R(4) = -1;
            BL(0x80A6A9E0u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(29);
            R(4) = 0;
            BL(0x80A6A9ECu, hle___dt__5dEn_cFv);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80A6A9FCu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80A6AA20: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, middlekuribo_static_init_6aa20: static initialiser of daEnMiddleKuribo_c: its one state object StateID_Born 0x80B18D38 from the function table 0x80AFC8B0 and the name 0x80AFC8D4, registered for destruction) */
static void mkr_staticInit(GM_CTX) {
    I2_FN(0x80A6AA20u);
    gptr sp = gm_frame_sp;
    R(7) = MKR_PROFILE;
    R(3) = MKR_PTMF;
    R(6) = MKR_PTMF + 12;
    R(5) = MKR_PTMF + 24;
    R(4) = MKR_STR_BORN;
    NV_R(29, 0x80B20000u);
    NV_R(30, gm_u32(MKR_PTMF));
    R(10) = gm_u32(MKR_PTMF + 12);
    R(12) = gm_u32(MKR_PTMF + 4);
    R(11) = gm_u32(MKR_PTMF + 8);
    R(3) = MKR_BSS_8D38;
    R(9) = gm_u32(MKR_PTMF + 16);
    R(8) = gm_u32(MKR_PTMF + 20);
    R(7) = gm_u32(MKR_PTMF + 24);
    R(6) = gm_u32(MKR_PTMF + 28);
    R(0) = gm_u32(MKR_PTMF + 32);
    gm_set_u32(sp + 8, R(30));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A6AAA4u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B00000u);
    R(3) = MKR_BSS_8D38;
    NV_R(31, gm_u32(sp + 32));
    NV_R(30, MKR_DATA_C8F8);
    R(12) = gm_u32(sp + 36);
    R(4) = 0x80A70000u;
    R(11) = gm_u32(sp + 40);
    R(5) = 0x80B20000u;
    R(10) = gm_u32(sp + 20);
    R(4) = D_80A6AB30;
    R(9) = gm_u32(sp + 24);
    R(5) = MKR_BSS_8D28;
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(MKR_BSS_8D38, R(30));
    gm_set_u32(MKR_BSS_8D44, R(31));
    gm_set_u32(MKR_BSS_8D48, R(12));
    gm_set_u32(MKR_BSS_8D4C, R(11));
    gm_set_u32(MKR_BSS_8D50, R(10));
    gm_set_u32(MKR_BSS_8D54, R(9));
    gm_set_u32(MKR_BSS_8D58, R(8));
    gm_set_u32(MKR_BSS_8D5C, R(7));
    gm_set_u32(MKR_BSS_8D60, R(6));
    gm_set_u32(MKR_BSS_8D64, R(0));
    BL(0x80A6AB10u, __register_global_object_809A2E40);
}

/* ================================================================== daEnMistMan_c (mm, linked 0x80A6ACB0-0x80A6D7FF) */

/* 0x80A6ACB0: the profile's build (EN_MISTMAN): new daEnMistMan_c, its constructor inlined */
static void mm_build(GM_CTX) {
    I2_FN(0x80A6ACB0u);
    gptr sp = gm_frame_sp;
    R(3) = 3040;
    BL(0x80A6ACCCu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A6ACDCu, hle___ct__5dEn_cFv);
        R(4) = 0x80B00000u;
        R(3) = R(29) + 1316;
        R(4) = MM_VTABLE;
        gm_set_u32(R(29) + FB_VTABLE, R(4));
        BL(0x80A6ACF0u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(30, 0);
        gm_set_u32(R(29) + 1344, R(30));
        R(3) = R(29) + 1348;
        BL(0x80A6AD00u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(27, R(29) + 1412);
        R(3) = R(27);
        BL(0x80A6AD0Cu, hle___ct__Q23m3d6fanm_cFv);
        R(4) = 0x80AD0000u;
        R(3) = 0x80330000u;
        R(4) = MM_DATA_5DC0;
        gm_set_u32(R(27) + 0, R(4));
        R(3) = D_803295D8;
        gm_set_u32(R(29) + 1468, R(3));
        R(3) = R(29) + 1480;
        gm_set_u32(R(29) + 1472, R(30));
        gm_set_u32(R(29) + 1476, R(30));
        BL(0x80A6AD34u, hle___ct__12mAllocator_cFv);
        R(3) = 0x80330000u;
        NV_R(27, R(29) + 1576);
        R(3) = D_80329518;
        gm_set_u32(R(29) + 1468, R(3));
        R(3) = R(27);
        gm_set_u32(R(29) + 1508, R(30));
        BL(0x80A6AD50u, hle___ct__Q23EGG6EffectFv);
        NV_R(31, 0x80330000u);
        NV_R(28, R(29) + 1872);
        NV_R(31, D_80329958);
        gm_set_u32(R(27) + 0, R(31));
        R(3) = R(28);
        gm_set_u32(R(27) + 276, R(30));
        gm_set_u32(R(27) + 280, R(30));
        gm_set_u8(R(27) + 284, R(30));
        gm_set_u8(R(27) + 285, R(30));
        gm_set_u32(R(27) + 288, R(30));
        gm_set_u32(R(27) + 292, R(30));
        BL(0x80A6AD80u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(28) + 0, R(31));
        NV_R(27, R(29) + 2168);
        R(3) = R(27);
        gm_set_u32(R(28) + 276, R(30));
        gm_set_u32(R(28) + 280, R(30));
        gm_set_u8(R(28) + 284, R(30));
        gm_set_u8(R(28) + 285, R(30));
        gm_set_u32(R(28) + 288, R(30));
        gm_set_u32(R(28) + 292, R(30));
        BL(0x80A6ADA8u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(27) + 0, R(31));
        NV_R(28, R(29) + 2464);
        R(3) = R(28);
        gm_set_u32(R(27) + 276, R(30));
        gm_set_u32(R(27) + 280, R(30));
        gm_set_u8(R(27) + 284, R(30));
        gm_set_u8(R(27) + 285, R(30));
        gm_set_u32(R(27) + 288, R(30));
        gm_set_u32(R(27) + 292, R(30));
        BL(0x80A6ADD0u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(28) + 0, R(31));
        NV_R(31, R(29) + 2760);
        R(3) = R(31);
        gm_set_u32(R(28) + 276, R(30));
        gm_set_u32(R(28) + 280, R(30));
        gm_set_u8(R(28) + 284, R(30));
        gm_set_u8(R(28) + 285, R(30));
        gm_set_u32(R(28) + 288, R(30));
        gm_set_u32(R(28) + 292, R(30));
        BL(0x80A6ADF8u, hle___ct__Q23EGG6EffectFv);
        R(3) = MM_DATA_EFF0;
        gm_set_u32(R(31) + 0, R(3));
    }
    R(3) = R(29);
    R(11) = sp + 32;
}

/* 0x80A6AE20: create (vtable + 0x8) */
static void mm_create(GM_CTX) {
    I2_FN(0x80A6AE20u);
    NV_R(31, MM_RO_31E0);
    NV_R(30, R(3));
    BL(0x80A6AE44u, hle_fn_3_C81C0);
    R(3) = MM_RO_31E0;
    R(6) = 0x80430000u;
    LFS(4, MM_RO_31E4);
    R(5) = 0x80430000u;
    LFS(3, MM_RO_3224);
    R(3) = R(30);
    LFS(2, MM_RO_3228);
    R(4) = R(30) + 172;
    LFS(1, D_8042BB08);
    LFS(0, D_8042BB0C);
    STFS(R(30) + AC_SCALE_X, 4);
    STFS(R(30) + AC_SCALE_Y, 4);
    STFS(R(30) + AC_SCALE_Z, 4);
    STFS(R(30) + 800, 3);
    STFS(R(30) + 804, 2);
    STFS(R(30) + 792, 3);
    STFS(R(30) + 796, 3);
    STFS(R(30) + 808, 1);
    STFS(R(30) + 812, 0);
    BL(0x80A6AE94u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(0) = gm_u32(R(30) + 4);
    R(5) = rotl32(R(3), 1) & 0x1FEu;
    LFS(1, MM_RO_3224);
    R(4) = MM_RO_3220;
    R(6) = (uint32_t)gm_s16(R(4) + R(5));
    R(8) = R(0) & 0x1u;
    LFS(0, MM_RO_322C);
    R(0) = 0;
    gm_set_u8(R(30) + 840, R(3));
    R(4) = R(30);
    R(3) = R(30) + 492;
    R(5) = MM_RO_31F0;
    gm_set_u16(R(30) + AC_ANGLE_Y, R(6));
    R(6) = 0;
    R(7) = 0;
    gm_set_u32(R(30) + 1572, R(8));
    gm_set_u32(R(30) + 1524, R(0));
    STFS(R(30) + 208, 1);
    STFS(R(30) + 212, 0);
    STFS(R(30) + 216, 1);
    BL(0x80A6AEE8u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    R(4) = R(30);
    R(3) = R(30) + 328;
    R(5) = MM_RO_31FC;
    BL(0x80A6AEF8u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 328;
    BL(0x80A6AF00u, hle_ActivePhysics_AddToList);
    R(0) = 2;
    gm_set_u8(R(30) + 877, R(0));
    R(3) = R(30);
    BL(0x80A6AF10u, hle_fn_3_C83E0);
    R(0) = gm_u32(R(30) + 1572);
    R(3) = 328;
    R(4) = 48;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = 16;
    }
    R(5) = R(30) + 172;
    R(6) = 0;
    R(7) = 0;
    BL(0x80A6AF38u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + 0x10000u;
        R(0) = gm_u32(R(30) + 0);
        gm_set_u32(R(3) - 26036, R(0));
    }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(4) = 0x80B20000u;
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 212);
    R(4) = MM_BSS_8E10;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6AF68u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A6AF90: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc ..; 1 virtual / pointer call */
static void mm_fAF90(GM_CTX) {
    I2_FN(0x80A6AF90u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, MM_PROFILE);
    NV_R(28, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80A6AFD4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = MM_DATA_C95C;
    R(3) = gm_u32(D_8042A038);
    R(4) = MM_DATA_C96C;
    R(3) = R(3) + 4;
    BL(0x80A6AFECu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1344, R(3));
    R(3) = R(28) + 1344;
    R(4) = MM_DATA_C96C;
    BL(0x80A6AFFCu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 24, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 1348;
    R(4) = sp + 24;
    R(5) = R(28) + 1316;
    R(6) = 296;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A6B020u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1348;
    BL(0x80A6B028u, hle_sub_80064BD0);
    R(3) = R(28) + 1344;
    R(4) = MM_DATA_C974;
    BL(0x80A6B034u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1412;
    R(4) = sp + 20;
    gm_set_u32(sp + 20, R(30));
    R(5) = sp + 16;
    R(6) = R(28) + 1316;
    R(7) = 0;
    BL(0x80A6B058u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 28, R(31));
    R(3) = R(28) + 1412;
    R(4) = R(28) + 1348;
    R(5) = sp + 28;
    R(6) = 0;
    BL(0x80A6B070u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80AD0000u;
    R(3) = R(28) + 1348;
    LFS(1, MM_RO_3230);
    R(4) = R(28) + 1412;
    BL(0x80A6B084u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(28) + 1344;
    R(4) = MM_DATA_C980;
    BL(0x80A6B090u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 1468;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(30));
    R(6) = R(28) + 1316;
    R(7) = 0;
    R(8) = 1;
    BL(0x80A6B0B4u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    R(12) = gm_u32(R(28) + 1348);
    R(3) = R(28) + 1348;
    R(4) = R(28) + 1468;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6B0CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(28) + 1468;
    R(4) = 1;
    R(5) = 0;
    BL(0x80A6B0DCu, hle_setEntryByte34__Q23m3d8anmClrFUci);
    R(3) = R(28) + 1316;
    BL(0x80A6B0E4u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A6B110: execute (vtable + 0x20) */
static void mm_execute(GM_CTX) {
    I2_FN(0x80A6B110u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A6B138u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 0;
    BL(0x80A6B144u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
}

/* 0x80A6B160: draw (vtable + 0x2C) */
static void mm_draw(GM_CTX) {
    I2_FN(0x80A6B160u);
    { uint32_t ea_ = R(3) + 1348; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6B17Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A6B190: deleteReady (vtable + 0x38) */
static void mm_deleteReady(GM_CTX) {
}

/* 0x80A6B1A0: doDelete (vtable + 0x14) */
static void mm_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80A6B1B0: (by use) calls fn_80064AF0, PSMTXTrans, applyRotationY, applyRotationX, applyRotationZ, setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf ..; 1 call to the row's own */
static void mm_fB1B0(GM_CTX) {
    I2_FN(0x80A6B1B0u);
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
    BL(0x80A6B204u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80A6B218u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 22);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80A6B22Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 20);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A6B240u, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A6B254u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x80A6B260u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(5) = 0x80AD0000u;
    R(3) = R(31) + 1348;
    R(5) = MM_RO_31E0;
    R(4) = R(31) + 220;
    LFS(0, MM_RO_31E4);
    STFS(R(31) + AC_SCALE_X, 0);
    STFS(R(31) + AC_SCALE_Y, 0);
    STFS(R(31) + AC_SCALE_Z, 0);
    BL(0x80A6B284u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80A6B290u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(31);
    BL(0x80A6B298u, hle_fn_3_C8E80);
}

/* 0x80A6B2B0: hitCallback_Ice (vtable + 0x134) */
static void mm_hitCallback_Ice(GM_CTX) {
    I2_FN(0x80A6B2B0u);
    R(4) = 0x80AD0000u;
    LFS(0, MM_RO_3224);
    R(5) = gm_u32(R(5) + 4);
    LFS(1, R(5) + AC_SPEED_X);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u8(R(3) + 1152, R(0));
    } else {
        R(0) = 1;
        gm_set_u8(R(3) + 1152, R(0));
    }
    R(0) = 1;
    gm_set_u32(R(3) + 1524, R(0));
    R(4) = 0x80360000u;
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = D_80358004;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6B30Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A6B320: CreateIceActors (vtable + 0x22C) (dEn_c's slot: CreateIceActors) */
static void mm_CreateIceActors(GM_CTX) {
    I2_FN(0x80A6B320u);
    gptr sp = gm_frame_sp;
    R(7) = 0x80AD0000u;
    R(6) = 0;
    R(7) = MM_RO_31E0;
    LFS(1, MM_RO_3230);
    R(0) = 1;
    R(4) = sp + 32;
    LFS(2, MM_RO_3234);
    R(5) = 1;
    LFS(5, R(3) + AC_POS_Z);
    LFS(4, R(3) + AC_POS_Y);
    LFS(3, R(3) + AC_POS_X);
    R(3) = R(3) + 1156;
    LFS(0, MM_RO_3224);
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(6));
    gm_set_u32(sp + 44, R(6));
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
    STFS(sp + 20, 3);
    STFS(sp + 24, 4);
    STFS(sp + 28, 5);
    gm_set_u32(sp + 32, R(0));
    STFS(sp + 36, 3);
    STFS(sp + 40, 4);
    STFS(sp + 44, 5);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 1);
    STFS(sp + 48, 2);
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
    BL(0x80A6B3F4u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    R(4) = 0x809B0000u;
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x80A6B410u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x80A6B430: vf230 (vtable + 0x230) (dEn_c's slot: _vf230) */
static void mm_vf230(GM_CTX) {
    R(5) = 0x80AD0000u;
    R(4) = 0x80B00000u;
    LFS(1, MM_RO_3224);
    R(4) = MM_DATA_C974;
    R(5) = 0;
    hle_fn_3_C8F30(ctx, base); return;
}

/* 0x80A6B450: hitCallback_Fire (vtable + 0x130) */
static void mm_hitCallback_Fire(GM_CTX) {
    I2_FN(0x80A6B450u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    LFS(0, MM_RO_3224);
    NV_R(28, R(3));
    NV_R(30, gm_u32(R(5) + 4));
    LFS(1, R(30) + AC_SPEED_X);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    R(3) = 0x80430000u;
    R(0) = rotl32(R(0), 3) & 0x1u;
    NV_R(31, gm_u32(D_80429D5C));
    R(0) = cntlzw(R(0));
    R(3) = sp + 8;
    NV_R(29, rotl32(R(0), 27) & 0xFFu);
    R(4) = R(28) + 172;
    BL(0x80A6B4ACu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 379;
    R(6) = 0;
    BL(0x80A6B4C0u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(4) = R(28);
    R(3) = sp + 16;
    BL(0x80A6B4CCu, hle_Actor_GetVec3WithValuesAdded);
    R(3) = 0x80430000u;
    R(5) = R(29);
    R(3) = gm_u32(D_80429D40);
    R(4) = sp + 16;
    R(6) = 1;
    R(7) = 0;
    BL(0x80A6B4E8u, createUpCoin__11dActorMng_cFRC7mVec3_cUcUcUc_80066630);
    R(3) = R(28) + 1296;
    BL(0x80A6B4F0u, hle_getDamageScore__10dEnCombo_cCFv);
    R(5) = R(3);
    R(3) = R(28);
    R(4) = R(30);
    BL(0x80A6B500u, hle_fn_3_C8890);
    R(3) = 1;
}

/* 0x80A6B530: (by use) calls fn_80064A30; 1 virtual / pointer call */
static void mm_fB530(GM_CTX) {
    I2_FN(0x80A6B530u);
    gptr sp = gm_frame_sp;
    FU(31) = FU(1);
    LFS(3, R(4) + AC_POS_X);
    LFS(2, R(4) + 208);
    NV_R(31, 0x80AD0000u);
    LFS(1, R(3) + AC_POS_X);
    NV_R(27, R(3));
    LFS(0, R(3) + 208);
    FS(2, F(3) + F(2));
    NV_R(28, R(4));
    NV_R(29, R(5));
    FS(1, F(1) + F(0));
    NV_R(31, MM_RO_31E0);
    BL(0x80A6B580u, hle_fn_80064A30);
    R(12) = gm_u32(R(28) + FB_VTABLE);
    NV_R(30, R(3) & 0xFFu);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6B598u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, MM_RO_3260);
    R(7) = MM_RO_3240;
    LFS(0, R(28) + AC_SPEED_X);
    R(0) = rotl32(R(30), 2) & 0x3FCu;
    R(4) = MM_RO_3238;
    R(9) = gm_u8(R(3) + 0);
    LFS(3, R(4) + R(0));
    FS(0, F(1) * F(0));
    R(5) = gm_u32(MM_RO_3250);
    R(0) = 1;
    R(4) = gm_u32(MM_RO_3258);
    FS(3, F(3) + F(0));
    R(8) = gm_u32(MM_RO_3244);
    gm_set_u32(sp + 12, R(8));
    R(3) = gm_u32(MM_RO_3248);
    gm_set_u32(sp + 16, R(3));
    FS(3, F(3) * F(31));
    R(6) = gm_u32(MM_RO_324C);
    gm_set_u32(sp + 20, R(6));
    LFS(2, sp + 12);
    LFS(1, sp + 16);
    LFS(0, sp + 20);
    R(8) = gm_u32(MM_RO_3240);
    R(3) = gm_u32(MM_RO_325C);
    gm_set_u32(sp + 36, R(3));
    gm_set_u32(sp + 8, R(8));
    gm_set_u8(R(27) + 1074, R(0));
    STFS(R(27) + 1044, 3);
    STFS(R(27) + 1048, 2);
    STFS(R(27) + 1052, 1);
    STFS(R(27) + 1056, 0);
    gm_set_u32(R(27) + 1060, R(5));
    gm_set_u32(R(27) + 1064, R(29));
    gm_set_u32(R(27) + 1068, R(4));
    gm_set_u8(R(27) + 1072, R(30));
    gm_set_u8(R(27) + 1073, R(9));
    gm_set_u32(sp + 24, R(5));
    gm_set_u32(sp + 32, R(4));
    STFS(sp + 8, 3);
    gm_set_u32(sp + 28, R(29));
    gm_set_u8(sp + 36, R(30));
    gm_set_u8(sp + 37, R(9));
    R(11) = sp + 64;
}

/* 0x80A6B660: (by use) calls fn_80064A30; 1 virtual / pointer call */
static void mm_fB660(GM_CTX) {
    I2_FN(0x80A6B660u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    LFS(3, R(4) + AC_POS_X);
    LFS(2, R(4) + 208);
    LFS(1, R(3) + AC_POS_X);
    LFS(0, R(3) + 208);
    FS(2, F(3) + F(2));
    FS(1, F(1) + F(0));
    BL(0x80A6B6A4u, hle_fn_80064A30);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    NV_R(31, R(3));
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6B6BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(10) = gm_u8(R(3) + 0);
    R(9) = 0x80AD0000u;
    { uint32_t ea_ = MM_RO_3268; R(3) = gm_u32(ea_); R(9) = ea_; }
    R(0) = 1;
    gm_set_u32(sp + 8, R(3));
    R(8) = gm_u32(R(9) + 4);
    R(7) = gm_u32(R(9) + 8);
    R(5) = gm_u32(R(9) + 16);
    R(4) = gm_u32(R(9) + 24);
    R(6) = gm_u32(R(9) + 12);
    gm_set_u32(sp + 12, R(8));
    R(3) = gm_u32(R(9) + 28);
    gm_set_u32(sp + 36, R(3));
    LFS(3, sp + 8);
    gm_set_u32(sp + 16, R(7));
    LFS(2, sp + 12);
    gm_set_u32(sp + 20, R(6));
    LFS(1, sp + 16);
    LFS(0, sp + 20);
    gm_set_u8(R(28) + 1074, R(0));
    STFS(R(28) + 1044, 3);
    STFS(R(28) + 1048, 2);
    STFS(R(28) + 1052, 1);
    STFS(R(28) + 1056, 0);
    gm_set_u32(R(28) + 1060, R(5));
    gm_set_u32(R(28) + 1064, R(30));
    gm_set_u32(R(28) + 1068, R(4));
    gm_set_u8(R(28) + 1072, R(31));
    gm_set_u8(R(28) + 1073, R(10));
    gm_set_u8(sp + 36, R(31));
    gm_set_u32(sp + 28, R(30));
    gm_set_u32(sp + 24, R(5));
    gm_set_u32(sp + 32, R(4));
    gm_set_u8(sp + 37, R(10));
}

/* 0x80A6B770: (by use) calls fn_80064A30; 1 virtual / pointer call */
static void mm_fB770(GM_CTX) {
    I2_FN(0x80A6B770u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(4));
    NV_R(29, R(3));
    LFS(3, R(4) + AC_POS_X);
    LFS(2, R(4) + 208);
    LFS(1, R(3) + AC_POS_X);
    LFS(0, R(3) + 208);
    FS(2, F(3) + F(2));
    FS(1, F(1) + F(0));
    BL(0x80A6B7ACu, hle_fn_80064A30);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    NV_R(31, R(3));
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6B7C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(10) = 0x80AD0000u;
    { uint32_t ea_ = MM_RO_3288; R(4) = gm_u32(ea_); R(10) = ea_; }
    R(11) = gm_u8(R(3) + 0);
    R(3) = -1;
    R(9) = gm_u32(R(10) + 4);
    R(0) = 1;
    gm_set_u32(sp + 8, R(4));
    R(8) = gm_u32(R(10) + 8);
    R(6) = gm_u32(R(10) + 16);
    R(5) = gm_u32(R(10) + 24);
    R(7) = gm_u32(R(10) + 12);
    gm_set_u32(sp + 12, R(9));
    R(4) = gm_u32(R(10) + 28);
    gm_set_u32(sp + 36, R(4));
    LFS(3, sp + 8);
    gm_set_u32(sp + 16, R(8));
    LFS(2, sp + 12);
    gm_set_u32(sp + 20, R(7));
    LFS(1, sp + 16);
    LFS(0, sp + 20);
    gm_set_u8(R(29) + 1074, R(0));
    STFS(R(29) + 1044, 3);
    STFS(R(29) + 1048, 2);
    STFS(R(29) + 1052, 1);
    STFS(R(29) + 1056, 0);
    gm_set_u32(R(29) + 1060, R(6));
    gm_set_u32(R(29) + 1064, R(3));
    gm_set_u32(R(29) + 1068, R(5));
    gm_set_u8(R(29) + 1072, R(31));
    gm_set_u8(R(29) + 1073, R(11));
    gm_set_u8(sp + 36, R(31));
    gm_set_u32(sp + 24, R(6));
    gm_set_u32(sp + 32, R(5));
    gm_set_u32(sp + 28, R(3));
    gm_set_u8(sp + 37, R(11));
}

/* 0x80A6B870: Normal_VsPlHitCheck (vtable + 0xF8) */
static void mm_Normal_VsPlHitCheck(GM_CTX) {
    I2_FN(0x80A6B870u);
    int skip_80A6B8CC = 0;
    R(6) = 2;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x80A6B89Cu, hle_usedForDeterminingStatePress_or_playerCollision);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) skip_80A6B8CC = 1;
            if (!skip_80A6B8CC) {
                return;
            }
        }
    }
    if (!skip_80A6B8CC) {
        R(4) = gm_u32(R(31) + 4);
        R(3) = R(29);
        R(5) = 0;
        BL(0x80A6B8C8u, hle_fn_3_C89A0);
        return;
    }
    R(3) = R(29);
    R(4) = R(30);
    R(5) = R(31);
    BL(0x80A6B8DCu, hle_playerCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics);
}

/* 0x80A6B900: Normal_VsYoshiHitCheck (vtable + 0xFC) */
static void mm_Normal_VsYoshiHitCheck(GM_CTX) {
    I2_FN(0x80A6B900u);
    int skip_80A6B958 = 0;
    R(6) = 0;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x80A6B92Cu, hle_usedForDeterminingStatePress_or_playerCollision);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) skip_80A6B958 = 1;
            if (!skip_80A6B958) {
                return;
            }
        }
    }
    if (!skip_80A6B958) {
        R(4) = gm_u32(R(31) + 4);
        R(3) = R(29);
        BL(0x80A6B954u, fn_800A0FB0);
        return;
    }
    R(3) = R(29);
    R(4) = R(30);
    R(5) = R(31);
    BL(0x80A6B968u, yoshiCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics_80095C80);
}

/* 0x80A6B990: hitCallback_Spin (vtable + 0x10C) */
static void mm_hitCallback_Spin(GM_CTX) {
    I2_FN(0x80A6B990u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    NV_R(31, gm_u32(R(5) + 4));
    R(12) = gm_u32(R(12) + 592);
    R(4) = R(31);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6B9C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    R(4) = R(31);
    R(5) = 0;
    BL(0x80A6B9D0u, hle_fn_3_C89A0);
    R(3) = 1;
}

/* 0x80A6B9F0: hitCallback_HipAttk (vtable + 0x118) */
static void mm_hitCallback_HipAttk(GM_CTX) {
    I2_FN(0x80A6B9F0u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    NV_R(31, gm_u32(R(5) + 4));
    R(12) = gm_u32(R(12) + 592);
    R(4) = R(31);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6BA20u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    R(4) = R(31);
    R(5) = 0;
    BL(0x80A6BA30u, hle_fn_3_C89A0);
    R(3) = 1;
}

/* 0x80A6BA50: hitCallback_Star (vtable + 0x100) */
static void mm_hitCallback_Star(GM_CTX) {
    I2_FN(0x80A6BA50u);
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 1000);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6BA80u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = (uint32_t)(int8_t)R(3);
    R(3) = R(31);
    R(5) = 0;
    BL(0x80A6BA90u, hle_fn_80065B80);
    R(3) = R(31);
    BL(0x80A6BA98u, calcPlStarCnt__10dEnCombo_cFP8dActor_c_8009F630);
    R(4) = 0x80AD0000u;
    R(5) = R(3);
    LFS(1, MM_RO_32A8);
    R(3) = R(30);
    R(4) = R(31);
    BL(0x80A6BAB0u, hle_fn_3_C8760);
    R(3) = 1;
}

/* 0x80A6BAD0: hitCallback_Slip (vtable + 0x104) */
static void mm_hitCallback_Slip(GM_CTX) {
    I2_FN(0x80A6BAD0u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    NV_R(31, gm_u32(R(5) + 4));
    R(12) = gm_u32(R(12) + 352);
    R(4) = R(31);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6BB00u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A6BB08u, calcPlComboCnt__10dEnCombo_cFP8dActor_c_8009F690);
    R(4) = 0x80AD0000u;
    R(5) = R(3);
    LFS(1, MM_RO_32A8);
    R(3) = R(30);
    R(4) = R(31);
    BL(0x80A6BB20u, hle_fn_3_C8760);
    R(3) = 1;
}

/* 0x80A6BB40: hitCallback_Shell (vtable + 0x12C) */
static void mm_hitCallback_Shell(GM_CTX) {
    I2_FN(0x80A6BB40u);
    gptr sp = gm_frame_sp;
    NV_R(28, R(3));
    NV_R(30, gm_u32(R(5) + 4));
    LFS(1, R(3) + AC_POS_X);
    LFS(0, R(3) + 208);
    LFS(3, R(30) + AC_POS_X);
    LFS(2, R(30) + 208);
    FS(1, F(1) + F(0));
    FS(2, F(3) + F(2));
    BL(0x80A6BB80u, hle_fn_80064A30);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6BB94u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    NV_R(29, -1);
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    if (!CR_BIT(ctx, 1)) {
        R(4) = gm_u32(R(30) + 308);
        R(3) = R(30);
        R(5) = 0;
        BL(0x80A6BBB4u, hle_fn_80065B80);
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
        BL(0x80A6BBDCu, getComboScore__10dEnCombo_cFi_8009F710);
        NV_R(29, R(3));
    } else {
        R(4) = 0x80430000u;
        R(3) = sp + 8;
        NV_R(31, gm_u32(D_80429D5C));
        R(4) = R(28) + 172;
        BL(0x80A6BBF8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
        R(3) = R(31);
        R(5) = sp + 8;
        R(4) = 379;
        R(6) = 0;
        BL(0x80A6BC0Cu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    }
    R(4) = 0x80AD0000u;
    R(3) = R(28);
    LFS(1, MM_RO_32A8);
    R(4) = R(30);
    R(5) = R(29);
    BL(0x80A6BC24u, hle_fn_3_C8760);
    R(3) = 1;
}

/* 0x80A6BC50: (by use) calls fn_80168400, getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f, PSMTXTrans, PSMTXConcat, fn_8016F130 */
static void mm_fBC50(GM_CTX) {
    I2_FN(0x80A6BC50u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1348;
    BL(0x80A6BC6Cu, hle_fn_80168400);
    R(3) = R(31) + 1348;
    R(5) = sp + 56;
    R(4) = 10;
    BL(0x80A6BC7Cu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(1, MM_RO_3224);
    R(3) = sp + 8;
    LFS(3, MM_RO_32AC);
    FU(2) = FU(1);
    BL(0x80A6BC98u, PSMTXTrans_801C0BD0);
    R(3) = sp + 56;
    R(4) = sp + 8;
    R(5) = R(3);
    BL(0x80A6BCA8u, PSMTXConcat_801C0540);
    R(3) = sp + 56;
    R(4) = R(31) + 1528;
    BL(0x80A6BCB4u, hle_fn_8016F130);
    R(3) = R(31) + 1348;
    R(5) = sp + 56;
    R(4) = 0;
    BL(0x80A6BCC4u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 56;
    R(4) = R(31) + 1540;
    BL(0x80A6BCD0u, hle_fn_8016F130);
    R(3) = R(31) + 1348;
    R(5) = sp + 56;
    R(4) = 4;
    BL(0x80A6BCE0u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 56;
    R(4) = R(31) + 1552;
    BL(0x80A6BCECu, hle_fn_8016F130);
}

/* 0x80A6BD00: (by use) calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf */
static void mm_fBD00(GM_CTX) {
    I2_FN(0x80A6BD00u);
    gptr sp = gm_frame_sp;
    FU(31) = FU(1);
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x80A6BD30u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(6) = R(31);
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    BL(0x80A6BD48u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FU(1) = FU(31);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x80A6BD58u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(4) = 0x80AD0000u;
    R(3) = R(30) + 1412;
    LFS(1, MM_RO_3230);
    BL(0x80A6BD68u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x80A6BD90: (by use) calls GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii, setUpdateRateForEntry__Q23m3d8anmClrFfi; 1 virtual / pointer call */
static void mm_fBD90(GM_CTX) {
    I2_FN(0x80A6BD90u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x80A6BDB4u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(7) = R(31);
    R(3) = R(30) + 1468;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80A6BDD0u, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1468;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6BDE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80AD0000u;
    R(3) = R(30) + 1468;
    LFS(1, MM_RO_3230);
    R(4) = 0;
    BL(0x80A6BDFCu, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
}

/* 0x80A6BE20: setDeathInfo_IceBreak (vtable + 0x148) */
static void mm_setDeathInfo_IceBreak(GM_CTX) {
    I2_FN(0x80A6BE20u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80A6BE3Cu, hle_fn_800A8170);
    NV_R(27, gm_u8(R(31) + 1113));
    R(3) = 0x80AD0000u;
    { uint32_t ea_ = MM_RO_32B0; R(28) = gm_u32(ea_); R(3) = ea_; }
    R(8) = 0x80430000u;
    R(7) = 0x80430000u;
    R(6) = 0x80430000u;
    R(11) = gm_u32(R(3) + 16);
    R(5) = 0x80430000u;
    R(10) = gm_u32(R(3) + 24);
    R(4) = -1;
    NV_R(29, gm_u32(R(3) + 4));
    R(0) = 1;
    NV_R(30, gm_u32(R(3) + 8));
    R(9) = rotl32(R(27), 2) & 0xFFFFFFFCu;
    R(12) = gm_u32(R(3) + 12);
    R(8) = D_8042C1B0;
    R(3) = gm_u32(R(3) + 28);
    gm_set_u32(sp + 36, R(3));
    R(3) = gm_u8(R(31) + 909);
    LFS(3, R(8) + R(9));
    LFS(2, D_8042C2D4);
    LFS(1, D_8042C2D8);
    LFS(0, D_8042C2D0);
    gm_set_u32(sp + 8, R(28));
    gm_set_u32(sp + 12, R(29));
    gm_set_u32(sp + 16, R(30));
    gm_set_u32(sp + 20, R(12));
    gm_set_u8(R(31) + 1074, R(0));
    STFS(R(31) + 1044, 3);
    STFS(R(31) + 1048, 2);
    STFS(R(31) + 1052, 1);
    STFS(R(31) + 1056, 0);
    gm_set_u32(R(31) + 1060, R(11));
    gm_set_u32(sp + 24, R(11));
    gm_set_u32(R(31) + 1064, R(4));
    gm_set_u32(R(31) + 1068, R(10));
    gm_set_u8(R(31) + 1072, R(27));
    gm_set_u8(R(31) + 1073, R(3));
    gm_set_u32(sp + 32, R(10));
    STFS(sp + 8, 3);
    STFS(sp + 12, 2);
    STFS(sp + 16, 1);
    STFS(sp + 20, 0);
    gm_set_u32(sp + 28, R(4));
    gm_set_u8(sp + 36, R(27));
    gm_set_u8(sp + 37, R(3));
    R(11) = sp + 64;
}

/* 0x80A6BF10: (by use) calls setCurrentFrame__Q23m3d6fanm_cFf; 1 call to the row's own */
static void mm_fBF10(GM_CTX) {
    I2_FN(0x80A6BF10u);
    R(4) = 0x80B00000u;
    R(5) = 0x80AD0000u;
    R(4) = MM_DATA_C9A0;
    FU(31) = FU(1);
    LFS(1, MM_RO_32D0);
    R(5) = 1;
    NV_R(31, R(3));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
    R(0) = rotl32(R(0), 3) & 0x4u;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x80A6BF54u, hle_fn_3_C8F30);
    FU(1) = FU(31);
    R(3) = R(31) + 1412;
    BL(0x80A6BF60u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
}

/* 0x80A6BF80: (by use) calls setCurrentFrame__Q23m3d6fanm_cFf; 1 call to the row's own */
static void mm_fBF80(GM_CTX) {
    I2_FN(0x80A6BF80u);
    R(4) = 0x80B00000u;
    R(5) = 0x80AD0000u;
    R(4) = MM_DATA_C9C0;
    FU(31) = FU(1);
    LFS(1, MM_RO_32D0);
    R(5) = 0;
    NV_R(31, R(3));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
    R(0) = rotl32(R(0), 3) & 0x4u;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x80A6BFC4u, hle_fn_3_C8F30);
    FU(1) = FU(31);
    R(3) = R(31) + 1412;
    BL(0x80A6BFD0u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
}

/* 0x80A6BFF0: (by use) calls setCurrentFrame__Q23m3d6fanm_cFf; 1 call to the row's own */
static void mm_fBFF0(GM_CTX) {
    I2_FN(0x80A6BFF0u);
    R(4) = 0x80B00000u;
    R(5) = 0x80AD0000u;
    R(4) = MM_DATA_C9E0;
    FU(31) = FU(1);
    LFS(1, MM_RO_32D0);
    R(5) = 1;
    NV_R(31, R(3));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
    R(0) = rotl32(R(0), 3) & 0x4u;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x80A6C034u, hle_fn_3_C8F30);
    FU(1) = FU(31);
    R(3) = R(31) + 1412;
    BL(0x80A6C040u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
}

/* 0x80A6C060: initializeState_Wait (daEnMistMan_c::StateID_Wait) */
static void mm_initializeState_Wait(GM_CTX) {
    I2_FN(0x80A6C060u);
    R(5) = 0x80AD0000u;
    R(4) = MM_DATA_C974;
    LFS(1, MM_RO_32D4);
    R(5) = 0;
    NV_R(31, R(3));
    BL(0x80A6C08Cu, hle_fn_3_C8F30);
    R(0) = 180;
    gm_set_u32(R(31) + 1516, R(0));
}

/* 0x80A6C0B0: finalizeState_Wait (daEnMistMan_c::StateID_Wait) */
static void mm_finalizeState_Wait(GM_CTX) {
}

/* 0x80A6C0C0: executeState_Wait (daEnMistMan_c::StateID_Wait) */
static void mm_executeState_Wait(GM_CTX) {
    I2_FN(0x80A6C0C0u);
    gptr sp = gm_frame_sp;
    NV_R(30, MM_RO_31E0);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A6C0F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x80A6C100u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x80A6C108u, hle_doSpriteMovement);
    R(3) = R(29) + 492;
    BL(0x80A6C110u, checkFootEnm__5dBc_cFv_80072BC0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, MM_RO_3224);
        STFS(R(29) + AC_SPEED_Y, 0);
    }
    R(3) = R(29);
    R(4) = R(29) + 172;
    BL(0x80A6C12Cu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(29) + 840, R(3));
    R(0) = rotl32(R(3), 1) & 0x1FEu;
    R(3) = MM_RO_3220;
    R(5) = 1024;
    R(4) = (uint32_t)gm_s16(R(3) + R(0));
    R(3) = R(29) + 258;
    BL(0x80A6C148u, hle_SmoothRotation__FPsss);
    LFS(2, R(29) + 1556);
    R(4) = 0x80B00000u;
    LFS(1, R(29) + 1552);
    NV_R(31, R(3));
    LFS(0, MM_RO_32D8);
    R(3) = R(29) + 2168;
    STFS(sp + 20, 1);
    R(4) = MM_DATA_C9E8;
    R(6) = sp + 20;
    R(5) = 0;
    STFS(sp + 24, 2);
    R(7) = 0;
    R(8) = 0;
    STFS(sp + 28, 0);
    LFS(2, R(29) + 1544);
    LFS(1, R(29) + 1540);
    STFS(sp + 8, 1);
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
    R(12) = gm_u32(R(29) + 2168);
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6C1A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 2464);
    R(4) = 0x80B00000u;
    R(3) = R(29) + 2464;
    R(6) = sp + 8;
    R(12) = gm_u32(R(12) + 160);
    R(4) = MM_DATA_C9F8;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6C1D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(29) + 1516);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(29) + 1516, R(0));
    if (!CR_BIT(ctx, 1)) {
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 212);
            R(4) = MM_BSS_8DD0;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A6C204u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A6C220: initializeState_Mist_St (daEnMistMan_c::StateID_Mist_St) */
static void mm_initializeState_Mist_St(GM_CTX) {
    I2_FN(0x80A6C220u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80AD0000u);
    LFS(1, MM_RO_3224);
    NV_R(30, R(3));
    BL(0x80A6C244u, hle_fn_3_C9140);
    LFS(0, MM_RO_3224);
    R(5) = 0x80430000u;
    STFS(R(30) + AC_SPEED_X, 0);
    R(3) = sp + 8;
    R(4) = R(30) + 172;
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
    NV_R(31, gm_u32(D_80429D5C));
    BL(0x80A6C268u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 550;
    R(6) = 0;
    BL(0x80A6C27Cu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x80A6C2A0: finalizeState_Mist_St (daEnMistMan_c::StateID_Mist_St) */
static void mm_finalizeState_Mist_St(GM_CTX) {
}

/* 0x80A6C2B0: executeState_Mist_St (daEnMistMan_c::StateID_Mist_St) */
static void mm_executeState_Mist_St(GM_CTX) {
    I2_FN(0x80A6C2B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, MM_RO_31E0);
    NV_R(30, MM_PROFILE);
    NV_R(28, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A6C2F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(28);
    BL(0x80A6C2FCu, hle_HandleYSpeed);
    R(3) = R(28);
    BL(0x80A6C304u, hle_doSpriteMovement);
    LFS(1, MM_RO_32DC);
    R(3) = R(28) + 1412;
    BL(0x80A6C310u, hle_querySomething__Q23m3d6fanm_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(28) + 1572);
        R(3) = 328;
        R(4) = 48;
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(4) = 16;
        }
        R(5) = R(28) + 172;
        R(6) = 0;
        R(7) = 0;
        BL(0x80A6C340u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(3) + 0x10000u;
            R(0) = gm_u32(R(28) + 0);
            gm_set_u32(R(3) - 26036, R(0));
        }
    }
    R(12) = gm_u32(R(28) + 1576);
    R(3) = R(28) + 1576;
    R(4) = MM_DATA_CA08;
    R(6) = R(28) + 1528;
    R(12) = gm_u32(R(12) + 160);
    R(7) = R(28) + 256;
    R(5) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6C37Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(28) + 1872);
    R(3) = R(28) + 1872;
    R(4) = MM_DATA_CA1C;
    R(6) = R(28) + 1528;
    R(12) = gm_u32(R(12) + 160);
    R(7) = R(28) + 256;
    R(5) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6C3A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(28) + 492;
    BL(0x80A6C3ACu, checkFootEnm__5dBc_cFv_80072BC0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, MM_RO_3224);
        STFS(R(28) + AC_SPEED_Y, 0);
    }
    NV_R(29, (uint32_t)gm_s16(R(28) + AC_ANGLE_Y));
    R(3) = R(28);
    R(4) = R(28) + 172;
    BL(0x80A6C3CCu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(28) + 840, R(3));
    R(0) = rotl32(R(3), 1) & 0x1FEu;
    R(3) = MM_RO_3220;
    R(5) = 1024;
    R(4) = (uint32_t)gm_s16(R(3) + R(0));
    R(3) = R(28) + 258;
    BL(0x80A6C3E8u, hle_SmoothRotation__FPsss);
    LFS(2, R(28) + 1556);
    R(3) = R(28) + 2168;
    LFS(1, R(28) + 1552);
    R(4) = MM_DATA_C9E8;
    LFS(0, MM_RO_32D8);
    R(6) = sp + 20;
    STFS(sp + 20, 1);
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    STFS(sp + 24, 2);
    STFS(sp + 28, 0);
    LFS(2, R(28) + 1544);
    LFS(1, R(28) + 1540);
    STFS(sp + 8, 1);
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
    R(12) = gm_u32(R(28) + 2168);
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6C43Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(28) + 2464);
    R(3) = R(28) + 2464;
    R(4) = MM_DATA_C9F8;
    R(6) = sp + 8;
    R(12) = gm_u32(R(12) + 160);
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6C464u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)gm_s16(R(28) + AC_ANGLE_Y);
    R(0) = (uint32_t)((int32_t)R(29) * (int32_t)R(0));
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(3) = R(28) + 1412;
        BL(0x80A6C478u, hle_getCurrentFrame__Q23m3d6banm_cFv);
        R(3) = R(28);
        BL(0x80A6C480u, hle_fn_3_C9140);
    }
    R(3) = R(28) + 1412;
    BL(0x80A6C488u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(28) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(28);
        R(12) = gm_u32(R(12) + 212);
        R(4) = MM_BSS_8E10;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A6C4ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A6C4D0: initializeState_Mist (daEnMistMan_c::StateID_Mist) */
static void mm_initializeState_Mist(GM_CTX) {
    I2_FN(0x80A6C4D0u);
    NV_R(31, 0x80AD0000u);
    LFS(1, MM_RO_3224);
    NV_R(30, R(3));
    BL(0x80A6C4F4u, hle_fn_3_C91B0);
    LFS(0, MM_RO_3224);
    R(4) = 0;
    R(3) = 180;
    R(0) = 1;
    STFS(R(30) + AC_SPEED_X, 0);
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
    gm_set_u32(R(30) + 1524, R(4));
    gm_set_u32(R(30) + 1520, R(3));
    gm_set_u32(R(30) + 864, R(0));
}

/* 0x80A6C540: finalizeState_Mist (daEnMistMan_c::StateID_Mist) */
static void mm_finalizeState_Mist(GM_CTX) {
}

/* 0x80A6C550: executeState_Mist (daEnMistMan_c::StateID_Mist) */
static void mm_executeState_Mist(GM_CTX) {
    I2_FN(0x80A6C550u);
    gptr sp = gm_frame_sp;
    R(12) = gm_u32(R(3) + 1348);
    NV_R(30, 0x80B00000u);
    NV_R(31, 0x80AD0000u);
    NV_R(27, R(3));
    R(12) = gm_u32(R(12) + 28);
    NV_R(30, MM_PROFILE);
    NV_R(31, MM_RO_31E0);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A6C58Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(27);
    BL(0x80A6C594u, hle_HandleYSpeed);
    R(3) = R(27);
    BL(0x80A6C59Cu, hle_doSpriteMovement);
    R(3) = R(27) + 492;
    BL(0x80A6C5A4u, checkFootEnm__5dBc_cFv_80072BC0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, MM_RO_3224);
        STFS(R(27) + AC_SPEED_Y, 0);
    }
    NV_R(28, (uint32_t)gm_s16(R(27) + AC_ANGLE_Y));
    R(3) = R(27);
    R(4) = R(27) + 172;
    BL(0x80A6C5C4u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(27) + 840, R(3));
    R(0) = rotl32(R(3), 1) & 0x1FEu;
    R(3) = MM_RO_3220;
    R(5) = 1024;
    R(4) = (uint32_t)gm_s16(R(3) + R(0));
    R(3) = R(27) + 258;
    BL(0x80A6C5E0u, hle_SmoothRotation__FPsss);
    R(0) = (uint32_t)gm_s16(R(27) + AC_ANGLE_Y);
    R(0) = (uint32_t)((int32_t)R(28) * (int32_t)R(0));
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(3) = R(27) + 1412;
        BL(0x80A6C5F4u, hle_getCurrentFrame__Q23m3d6banm_cFv);
        R(3) = R(27);
        BL(0x80A6C5FCu, hle_fn_3_C91B0);
    }
    R(3) = 0x80430000u;
    NV_R(29, gm_u32(R(27) + 0));
    NV_R(28, gm_u32(D_80429D5C));
    R(3) = sp + 8;
    R(4) = R(27) + 172;
    BL(0x80A6C614u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(28);
    R(5) = R(29);
    R(6) = sp + 8;
    R(4) = 549;
    R(7) = 0;
    BL(0x80A6C62Cu, fn_80198660);
    LFS(2, R(27) + 1556);
    R(3) = R(27) + 2168;
    LFS(1, R(27) + 1552);
    R(4) = MM_DATA_C9E8;
    LFS(0, MM_RO_32D8);
    R(6) = sp + 28;
    STFS(sp + 28, 1);
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    STFS(sp + 32, 2);
    STFS(sp + 36, 0);
    LFS(2, R(27) + 1544);
    LFS(1, R(27) + 1540);
    STFS(sp + 16, 1);
    STFS(sp + 20, 2);
    STFS(sp + 24, 0);
    R(12) = gm_u32(R(27) + 2168);
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6C680u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(27) + 2464);
    R(3) = R(27) + 2464;
    R(4) = MM_DATA_C9F8;
    R(6) = sp + 16;
    R(12) = gm_u32(R(12) + 160);
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6C6A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(27) + 1520);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(27) + 1520, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(12) = gm_u32(R(27) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(27);
        R(12) = gm_u32(R(12) + 212);
        R(4) = MM_BSS_8E50;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A6C6D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 25);
        if (!CR_BIT(ctx, 0)) {
            R(12) = gm_u32(R(27) + 1576);
            R(3) = R(27) + 1576;
            R(4) = MM_DATA_CA08;
            R(6) = R(27) + 1528;
            R(12) = gm_u32(R(12) + 160);
            R(7) = R(27) + 256;
            R(5) = 0;
            R(8) = 0;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A6C708u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(11) = sp + 64;
}

/* 0x80A6C720: initializeState_Mist_Ed (daEnMistMan_c::StateID_Mist_Ed) */
static void mm_initializeState_Mist_Ed(GM_CTX) {
    I2_FN(0x80A6C720u);
    NV_R(31, 0x80AD0000u);
    LFS(1, MM_RO_3224);
    NV_R(30, R(3));
    BL(0x80A6C744u, hle_fn_3_C9220);
    LFS(0, MM_RO_3224);
    STFS(R(30) + AC_SPEED_X, 0);
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
}

/* 0x80A6C770: finalizeState_Mist_Ed (daEnMistMan_c::StateID_Mist_Ed) */
static void mm_finalizeState_Mist_Ed(GM_CTX) {
}

/* 0x80A6C780: executeState_Mist_Ed (daEnMistMan_c::StateID_Mist_Ed) */
static void mm_executeState_Mist_Ed(GM_CTX) {
    I2_FN(0x80A6C780u);
    gptr sp = gm_frame_sp;
    NV_R(31, MM_RO_31E0);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A6C7B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x80A6C7C0u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x80A6C7C8u, hle_doSpriteMovement);
    R(3) = R(29) + 492;
    BL(0x80A6C7D0u, checkFootEnm__5dBc_cFv_80072BC0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, MM_RO_3224);
        STFS(R(29) + AC_SPEED_Y, 0);
    }
    NV_R(30, (uint32_t)gm_s16(R(29) + AC_ANGLE_Y));
    R(3) = R(29);
    R(4) = R(29) + 172;
    BL(0x80A6C7F0u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    gm_set_u8(R(29) + 840, R(3));
    R(0) = rotl32(R(3), 1) & 0x1FEu;
    R(3) = MM_RO_3220;
    R(5) = 1024;
    R(4) = (uint32_t)gm_s16(R(3) + R(0));
    R(3) = R(29) + 258;
    BL(0x80A6C80Cu, hle_SmoothRotation__FPsss);
    LFS(2, R(29) + 1556);
    R(4) = 0x80B00000u;
    LFS(1, R(29) + 1552);
    R(3) = R(29) + 2168;
    LFS(0, MM_RO_32D8);
    R(4) = MM_DATA_C9E8;
    STFS(sp + 20, 1);
    R(6) = sp + 20;
    R(5) = 0;
    R(7) = 0;
    STFS(sp + 24, 2);
    R(8) = 0;
    STFS(sp + 28, 0);
    LFS(2, R(29) + 1544);
    LFS(1, R(29) + 1540);
    STFS(sp + 8, 1);
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
    R(12) = gm_u32(R(29) + 2168);
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6C864u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(29) + 2464);
    R(4) = 0x80B00000u;
    R(3) = R(29) + 2464;
    R(6) = sp + 8;
    R(12) = gm_u32(R(12) + 160);
    R(4) = MM_DATA_C9F8;
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6C890u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)gm_s16(R(29) + AC_ANGLE_Y);
    R(0) = (uint32_t)((int32_t)R(30) * (int32_t)R(0));
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(3) = R(29) + 1412;
        BL(0x80A6C8A4u, hle_getCurrentFrame__Q23m3d6banm_cFv);
        R(3) = R(29);
        BL(0x80A6C8ACu, hle_fn_3_C9220);
    }
    R(3) = R(29) + 1412;
    BL(0x80A6C8B4u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 212);
        R(4) = MM_BSS_8D90;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A6C8D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A6C900: initializeState_FumiDmg (daEnMistMan_c::StateID_FumiDmg) */
static void mm_initializeState_FumiDmg(GM_CTX) {
    I2_FN(0x80A6C900u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80B00000u;
    R(5) = 1;
    R(4) = MM_DATA_CA38;
    NV_R(31, 0x80AD0000u);
    LFS(1, MM_RO_3224);
    NV_R(30, R(3));
    BL(0x80A6C930u, hle_fn_3_C8F30);
    R(0) = 1;
    R(4) = 0x80AD0000u;
    LFS(0, MM_RO_32D8);
    R(3) = 0x80B00000u;
    gm_set_u32(R(30) + 1524, R(0));
    R(3) = MM_DATA_CA40;
    LFS(2, R(30) + 1544);
    R(5) = sp + 16;
    LFS(1, R(30) + 1540);
    R(4) = 0;
    STFS(sp + 16, 1);
    R(6) = 0;
    R(7) = 0;
    STFS(sp + 20, 2);
    STFS(sp + 24, 0);
    BL(0x80A6C970u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = R(30) + 328;
    BL(0x80A6C978u, hle_removeFromList__13ActivePhysicsFv);
    LFS(0, MM_RO_3224);
    R(5) = 0x80430000u;
    STFS(R(30) + AC_SPEED_X, 0);
    R(3) = sp + 8;
    R(4) = R(30) + 172;
    STFS(R(30) + AC_SPEED_Y, 0);
    STFS(R(30) + AC_SPEED_Z, 0);
    NV_R(31, gm_u32(D_80429D5C));
    BL(0x80A6C99Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 547;
    R(6) = 0;
    BL(0x80A6C9B0u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x80A6C9D0: finalizeState_FumiDmg (daEnMistMan_c::StateID_FumiDmg) */
static void mm_finalizeState_FumiDmg(GM_CTX) {
}

/* 0x80A6C9E0: executeState_FumiDmg (daEnMistMan_c::StateID_FumiDmg) */
static void mm_executeState_FumiDmg(GM_CTX) {
    I2_FN(0x80A6C9E0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A6CA08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1412;
    BL(0x80A6CA10u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80A6CA20u, hle_Delete__7fBase_cFv);
    }
}

/* 0x80A6CA40: initializeState_Vanish (daEnMistMan_c::StateID_Vanish) */
static void mm_initializeState_Vanish(GM_CTX) {
    I2_FN(0x80A6CA40u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    NV_R(31, 0x80B00000u);
    R(4) = MM_DATA_C980;
    NV_R(30, 0x80AD0000u);
    LFS(1, MM_RO_3224);
    NV_R(29, R(3));
    BL(0x80A6CA74u, hle_fn_3_C8F30);
    R(3) = R(29);
    R(4) = MM_DATA_C980;
    R(5) = 1;
    BL(0x80A6CA84u, hle_fn_3_C8FC0);
    NV_R(31, 1);
    gm_set_u32(R(29) + 1524, R(31));
    R(3) = R(29);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6CAA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)gm_s16(R(29) + AC_ANGLE_Y);
    LFS(0, MM_RO_3224);
    LFS(1, R(29) + 1048);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(2, R(29) + 1044);
    LFS(3, R(29) + 1052);
    R(0) = gm_u8(R(29) + 1072);
    LFS(4, R(29) + 1056);
    STFS(R(29) + AC_SPEED_X, 2);
    STFS(R(29) + AC_SPEED_Y, 1);
    STFS(R(29) + AC_SPEED_Z, 0);
    STFS(R(29) + 244, 0);
    STFS(R(29) + 248, 3);
    STFS(R(29) + 252, 0);
    gm_set_u8(R(29) + 1113, R(0));
    STFS(R(29) + 284, 0);
    STFS(R(29) + 276, 4);
    if (!CR_BIT(ctx, 0)) {
        R(0) = 0;
        gm_set_u8(R(29) + 840, R(0));
    } else {
        gm_set_u8(R(29) + 840, R(31));
    }
    R(0) = gm_u8(R(29) + 840);
    R(3) = 0x80430000u;
    R(5) = gm_u32(R(29) + 1064);
    R(3) = D_8042C1A4;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(6) = gm_u8(R(29) + 1073);
    R(0) = (uint32_t)gm_s16(R(3) + R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(5), -1);
    gm_set_u16(R(29) + AC_ANGLE_Y, R(0));
    R(6) = (uint32_t)(int8_t)R(6);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(6), 0x3u);
        if (!CR_BIT(ctx, 1)) {
            R(3) = 0x80430000u;
            R(4) = 0x80430000u;
            R(7) = 0x80430000u;
            LFS(1, D_8042CC88);
            R(3) = gm_u32(D_8042A050);
            R(4) = R(29);
            LFS(2, D_8042CC8C);
            BL(0x80A6CB4Cu, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
        }
    }
    R(3) = 0x80AD0000u;
    LFS(2, R(29) + 1544);
    LFS(1, R(29) + 1540);
    R(4) = 0x80B00000u;
    LFS(0, MM_RO_32D8);
    R(3) = R(29) + 2760;
    STFS(sp + 16, 1);
    R(4) = MM_DATA_CA54;
    R(6) = sp + 16;
    R(5) = 0;
    STFS(sp + 20, 2);
    R(7) = 0;
    R(8) = 0;
    STFS(sp + 24, 0);
    R(12) = gm_u32(R(29) + 2760);
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6CB94u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(30, gm_u32(D_80429D5C));
    R(4) = R(29) + 172;
    BL(0x80A6CBA8u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = sp + 8;
    R(4) = 548;
    R(6) = 0;
    BL(0x80A6CBBCu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x80A6CBE0: finalizeState_Vanish (daEnMistMan_c::StateID_Vanish) */
static void mm_finalizeState_Vanish(GM_CTX) {
}

/* 0x80A6CBF0: executeState_Vanish (daEnMistMan_c::StateID_Vanish) */
static void mm_executeState_Vanish(GM_CTX) {
    I2_FN(0x80A6CBF0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A6CC18u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1468);
    R(3) = R(31) + 1468;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6CC2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(31) + 840);
    R(4) = MM_RO_32E0;
    R(3) = R(31) + 258;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(5) = 1536;
    R(4) = (uint32_t)gm_s16(R(4) + R(0));
    BL(0x80A6CC4Cu, hle_SmoothRotation__FPsss);
    R(4) = 0x80AD0000u;
    LFS(2, R(31) + 1544);
    LFS(1, R(31) + 1540);
    R(3) = R(31) + 2760;
    LFS(0, MM_RO_32D8);
    R(4) = sp + 8;
    STFS(sp + 8, 1);
    R(5) = 0;
    R(6) = 0;
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
    R(12) = gm_u32(R(31) + 2760);
    R(12) = gm_u32(R(12) + AC_POS_Y);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6CC88u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A6CC90u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A6CC98u, hle_doSpriteMovement);
    R(3) = R(31) + 1412;
    BL(0x80A6CCA0u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80A6CCB0u, hle_Delete__7fBase_cFv);
    }
}

/* 0x80A6CCD0: initializeState_IceBreak (daEnMistMan_c::StateID_IceBreak) */
static void mm_initializeState_IceBreak(GM_CTX) {
    I2_FN(0x80A6CCD0u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    NV_R(31, R(3));
    NV_R(29, 0x80B00000u);
    R(4) = MM_DATA_C980;
    NV_R(28, MM_RO_31E0);
    LFS(1, MM_RO_3224);
    BL(0x80A6CD0Cu, hle_fn_3_C8F30);
    R(3) = R(31);
    R(4) = MM_DATA_C980;
    R(5) = 1;
    BL(0x80A6CD1Cu, hle_fn_3_C8FC0);
    NV_R(29, 0);
    NV_R(30, 0x43300000u);
    R(0) = R(29) ^ 0x80000000u;
    gm_set_u32(sp + 36, R(0));
    { uint32_t ea_ = MM_RO_32E8; FU(1) = ld64(base, ea_); }
    R(3) = R(31) + 1412;
    gm_set_u32(sp + 32, R(30));
    { uint32_t ea_ = sp + 32; FU(0) = ld64(base, ea_); }
    FS(1, F(0) - F(1));
    BL(0x80A6CD44u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(0) = R(29) ^ 0x80000000u;
    gm_set_u32(sp + 44, R(0));
    { uint32_t ea_ = MM_RO_32E8; FU(1) = ld64(base, ea_); }
    R(3) = R(31) + 1468;
    gm_set_u32(sp + 40, R(30));
    R(4) = 0;
    { uint32_t ea_ = sp + 40; FU(0) = ld64(base, ea_); }
    FS(1, F(0) - F(1));
    BL(0x80A6CD68u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
    NV_R(30, MM_RO_31E0);
    R(3) = R(31) + 1412;
    LFS(1, MM_RO_31EC);
    BL(0x80A6CD78u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, MM_RO_31EC);
    R(3) = R(31) + 1468;
    R(4) = 0;
    BL(0x80A6CD88u, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
    NV_R(30, 1);
    gm_set_u32(R(31) + 1524, R(30));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6CDA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Y);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 0)) {
        gm_set_u8(R(31) + 840, R(29));
    } else {
        gm_set_u8(R(31) + 840, R(30));
    }
    R(0) = gm_u8(R(31) + 840);
    R(3) = 0x80430000u;
    R(5) = gm_u32(R(31) + 1064);
    R(3) = D_8042C1A4;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(6) = gm_u8(R(31) + 1073);
    R(0) = (uint32_t)gm_s16(R(3) + R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(5), -1);
    gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
    R(6) = (uint32_t)(int8_t)R(6);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(6), 0x3u);
        if (!CR_BIT(ctx, 1)) {
            R(3) = 0x80430000u;
            R(4) = 0x80430000u;
            R(7) = 0x80430000u;
            LFS(1, D_8042CC88);
            R(3) = gm_u32(D_8042A050);
            R(4) = R(31);
            LFS(2, D_8042CC8C);
            BL(0x80A6CE10u, ScoreSet__11dScoreMng_cFP8dActor_cUliff_800E20A0);
        }
    }
    LFS(2, R(31) + 1544);
    R(4) = 0x80B00000u;
    LFS(1, R(31) + 1540);
    R(3) = R(31) + 2760;
    LFS(0, MM_RO_32D8);
    R(4) = MM_DATA_CA54;
    STFS(sp + 16, 1);
    R(6) = sp + 16;
    R(5) = 0;
    R(7) = 0;
    STFS(sp + 20, 2);
    R(8) = 0;
    STFS(sp + 24, 0);
    R(12) = gm_u32(R(31) + 2760);
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6CE54u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(28, gm_u32(D_80429D5C));
    R(4) = R(31) + 172;
    BL(0x80A6CE68u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(28);
    R(5) = sp + 8;
    R(4) = 548;
    R(6) = 0;
    BL(0x80A6CE7Cu, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
}

/* 0x80A6CEA0: finalizeState_IceBreak (daEnMistMan_c::StateID_IceBreak) */
static void mm_finalizeState_IceBreak(GM_CTX) {
}

/* 0x80A6CEB0: executeState_IceBreak (daEnMistMan_c::StateID_IceBreak) */
static void mm_executeState_IceBreak(GM_CTX) {
    I2_FN(0x80A6CEB0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    { ctx->lr = 0x80A6CED8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1468);
    R(3) = R(31) + 1468;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6CEECu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(31) + 840);
    R(4) = MM_RO_32F0;
    R(3) = R(31) + 258;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(5) = 1536;
    R(4) = (uint32_t)gm_s16(R(4) + R(0));
    BL(0x80A6CF0Cu, hle_SmoothRotation__FPsss);
    R(3) = R(31) + 1412;
    BL(0x80A6CF14u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(4) = 1;
        BL(0x80A6CF28u, hle_Delete__13dStageActor_cFUc);
    }
}

/* 0x80A6CF40: setDeathInfo_Quake (vtable + 0x144) */
static void mm_setDeathInfo_Quake(GM_CTX) {
}

/* 0x80A6CF50: vf224 (vtable + 0x224) (dEn_c's slot: _vf224) */
static void mm_vf224(GM_CTX) {
}

/* 0x80A6CF60: vf238 (vtable + 0x238) (dEn_c's slot: _vf238) */
static void mm_vf238(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = MM_BSS_8D90;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A6CF80: vf5C (vtable + 0x5C) (dEn_c's slot: _vf5C) */
static void mm_vf5C(GM_CTX) {
    hle_fn_3_C83E0(ctx, base); return;
}

/* 0x80A6CF90: hitCallback_PenguinSlide (vtable + 0x124) */
static void mm_hitCallback_PenguinSlide(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + AC_ANGLE_Z);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A6CFA0: dtor (vtable + 0x48) */
static void mm_dtor(GM_CTX) {
    I2_FN(0x80A6CFA0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0xAC8u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80A6CFDCu, hle___dt__Q23EGG6EffectFv);
            }
        }
        { uint32_t a_ = R(29); R(31) = a_ + 0x9A0u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80330000u;
            R(3) = R(31);
            R(4) = D_80329958;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x80A6CFF8u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x80A6D00Cu, hle___dt__Q23EGG6EffectFv);
            }
        }
        { uint32_t a_ = R(29); R(31) = a_ + 0x878u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80330000u;
            R(3) = R(31);
            R(4) = D_80329958;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x80A6D028u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x80A6D03Cu, hle___dt__Q23EGG6EffectFv);
            }
        }
        { uint32_t a_ = R(29); R(31) = a_ + 0x750u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80330000u;
            R(3) = R(31);
            R(4) = D_80329958;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x80A6D058u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x80A6D06Cu, hle___dt__Q23EGG6EffectFv);
            }
        }
        { uint32_t a_ = R(29); R(31) = a_ + 0x628u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80330000u;
            R(3) = R(31);
            R(4) = D_80329958;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x80A6D088u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x80A6D09Cu, hle___dt__Q23EGG6EffectFv);
            }
        }
        R(3) = R(29) + 1468;
        R(4) = -1;
        BL(0x80A6D0A8u, hle___dt__Q23m3d8anmClr_cFv);
        { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A6D0B8u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(29) + 1348;
        R(4) = -1;
        BL(0x80A6D0C4u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1316;
        R(4) = -1;
        BL(0x80A6D0D0u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x80A6D0DCu, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80A6D0ECu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80A6D110: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, mistman_static_init_6d110: static initialiser of daEnMistMan_c: its state objects Wait 0x80B18D90, Mist_St 0x80B18DD0, Mist 0x80B18E10, Mist_Ed 0x80B18E50, Vanish 0x80B18E90, FumiDmg 0x80B18ED0, IceBreak 0x80B18F10, each named (0x80AFCEB4..) and registered for destruction) */
static void mm_staticInit(GM_CTX) {
    I2_FN(0x80A6D110u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B00000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, MM_PROFILE);
    R(3) = MM_PTMF;
    NV_R(27, gm_u32(MM_PTMF));
    R(6) = MM_PTMF + 12;
    R(5) = MM_PTMF + 24;
    R(12) = gm_u32(MM_PTMF + 4);
    NV_R(28, MM_BSS_8D80);
    R(11) = gm_u32(MM_PTMF + 8);
    R(4) = MM_STR_WAIT;
    R(10) = gm_u32(MM_PTMF + 12);
    R(3) = MM_BSS_8D90;
    R(9) = gm_u32(MM_PTMF + 16);
    R(8) = gm_u32(MM_PTMF + 20);
    R(7) = gm_u32(MM_PTMF + 24);
    R(6) = gm_u32(MM_PTMF + 28);
    R(0) = gm_u32(MM_PTMF + 32);
    gm_set_u32(sp + 224, R(27));
    gm_set_u32(sp + 228, R(12));
    gm_set_u32(sp + 232, R(11));
    gm_set_u32(sp + 236, R(10));
    gm_set_u32(sp + 240, R(9));
    gm_set_u32(sp + 244, R(8));
    gm_set_u32(sp + 248, R(7));
    gm_set_u32(sp + 252, R(6));
    gm_set_u32(sp + 256, R(0));
    BL(0x80A6D194u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B00000u);
    R(3) = MM_BSS_8D90;
    NV_R(27, gm_u32(sp + 248));
    NV_R(30, MM_DATA_CF90);
    R(12) = gm_u32(sp + 252);
    NV_R(31, 0x80A70000u);
    R(11) = gm_u32(sp + 256);
    R(4) = D_80A6D680;
    R(10) = gm_u32(sp + 236);
    R(5) = MM_BSS_8D80;
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(MM_BSS_8D90, R(30));
    gm_set_u32(MM_BSS_8D9C, R(27));
    gm_set_u32(MM_BSS_8DA0, R(12));
    gm_set_u32(MM_BSS_8DA4, R(11));
    gm_set_u32(MM_BSS_8DA8, R(10));
    gm_set_u32(MM_BSS_8DAC, R(9));
    gm_set_u32(MM_BSS_8DB0, R(8));
    gm_set_u32(MM_BSS_8DB4, R(7));
    gm_set_u32(MM_BSS_8DB8, R(6));
    gm_set_u32(MM_BSS_8DBC, R(0));
    BL(0x80A6D1FCu, __register_global_object_809A2E40);
    R(3) = MM_PTMF + 36;
    R(6) = MM_PTMF + 48;
    R(5) = MM_PTMF + 60;
    NV_R(27, gm_u32(MM_PTMF + 36));
    R(12) = gm_u32(MM_PTMF + 40);
    R(4) = MM_STR_MIST_ST;
    R(11) = gm_u32(MM_PTMF + 44);
    R(3) = MM_BSS_8DD0;
    R(10) = gm_u32(MM_PTMF + 48);
    R(9) = gm_u32(MM_PTMF + 52);
    R(8) = gm_u32(MM_PTMF + 56);
    R(7) = gm_u32(MM_PTMF + 60);
    R(6) = gm_u32(MM_PTMF + 64);
    R(0) = gm_u32(MM_PTMF + 68);
    gm_set_u32(sp + 188, R(27));
    gm_set_u32(sp + 192, R(12));
    gm_set_u32(sp + 196, R(11));
    gm_set_u32(sp + 200, R(10));
    gm_set_u32(sp + 204, R(9));
    gm_set_u32(sp + 208, R(8));
    gm_set_u32(sp + 212, R(7));
    gm_set_u32(sp + 216, R(6));
    gm_set_u32(sp + 220, R(0));
    BL(0x80A6D25Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = MM_BSS_8DD0;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = D_80A6D680;
    R(11) = gm_u32(sp + 220);
    R(5) = MM_BSS_8DC0;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(MM_BSS_8DD0, R(30));
    gm_set_u32(MM_BSS_8DDC, R(27));
    gm_set_u32(MM_BSS_8DE0, R(12));
    gm_set_u32(MM_BSS_8DE4, R(11));
    gm_set_u32(MM_BSS_8DE8, R(10));
    gm_set_u32(MM_BSS_8DEC, R(9));
    gm_set_u32(MM_BSS_8DF0, R(8));
    gm_set_u32(MM_BSS_8DF4, R(7));
    gm_set_u32(MM_BSS_8DF8, R(6));
    gm_set_u32(MM_BSS_8DFC, R(0));
    BL(0x80A6D2B8u, __register_global_object_809A2E40);
    R(3) = MM_PTMF + 72;
    R(6) = MM_PTMF + 84;
    R(5) = MM_PTMF + 96;
    NV_R(27, gm_u32(MM_PTMF + 72));
    R(12) = gm_u32(MM_PTMF + 76);
    R(4) = MM_STR_MIST;
    R(11) = gm_u32(MM_PTMF + 80);
    R(3) = MM_BSS_8E10;
    R(10) = gm_u32(MM_PTMF + 84);
    R(9) = gm_u32(MM_PTMF + 88);
    R(8) = gm_u32(MM_PTMF + 92);
    R(7) = gm_u32(MM_PTMF + 96);
    R(6) = gm_u32(MM_PTMF + 100);
    R(0) = gm_u32(MM_PTMF + 104);
    gm_set_u32(sp + 152, R(27));
    gm_set_u32(sp + 156, R(12));
    gm_set_u32(sp + 160, R(11));
    gm_set_u32(sp + 164, R(10));
    gm_set_u32(sp + 168, R(9));
    gm_set_u32(sp + 172, R(8));
    gm_set_u32(sp + 176, R(7));
    gm_set_u32(sp + 180, R(6));
    gm_set_u32(sp + 184, R(0));
    BL(0x80A6D318u, hle___ct__12dStateBase_cFPCc);
    R(3) = MM_BSS_8E10;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = D_80A6D680;
    R(11) = gm_u32(sp + 184);
    R(5) = MM_BSS_8E00;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(MM_BSS_8E10, R(30));
    gm_set_u32(MM_BSS_8E1C, R(27));
    gm_set_u32(MM_BSS_8E20, R(12));
    gm_set_u32(MM_BSS_8E24, R(11));
    gm_set_u32(MM_BSS_8E28, R(10));
    gm_set_u32(MM_BSS_8E2C, R(9));
    gm_set_u32(MM_BSS_8E30, R(8));
    gm_set_u32(MM_BSS_8E34, R(7));
    gm_set_u32(MM_BSS_8E38, R(6));
    gm_set_u32(MM_BSS_8E3C, R(0));
    BL(0x80A6D374u, __register_global_object_809A2E40);
    R(3) = MM_PTMF + 108;
    R(6) = MM_PTMF + 120;
    R(5) = MM_PTMF + 132;
    NV_R(27, gm_u32(MM_PTMF + 108));
    R(12) = gm_u32(MM_PTMF + 112);
    R(4) = MM_STR_MIST_ED;
    R(11) = gm_u32(MM_PTMF + 116);
    R(3) = MM_BSS_8E50;
    R(10) = gm_u32(MM_PTMF + 120);
    R(9) = gm_u32(MM_PTMF + 124);
    R(8) = gm_u32(MM_PTMF + 128);
    R(7) = gm_u32(MM_PTMF + 132);
    R(6) = gm_u32(MM_PTMF + 136);
    R(0) = gm_u32(MM_PTMF + 140);
    gm_set_u32(sp + 116, R(27));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80A6D3D4u, hle___ct__12dStateBase_cFPCc);
    R(3) = MM_BSS_8E50;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = D_80A6D680;
    R(11) = gm_u32(sp + 148);
    R(5) = MM_BSS_8E40;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(MM_BSS_8E50, R(30));
    gm_set_u32(MM_BSS_8E5C, R(27));
    gm_set_u32(MM_BSS_8E60, R(12));
    gm_set_u32(MM_BSS_8E64, R(11));
    gm_set_u32(MM_BSS_8E68, R(10));
    gm_set_u32(MM_BSS_8E6C, R(9));
    gm_set_u32(MM_BSS_8E70, R(8));
    gm_set_u32(MM_BSS_8E74, R(7));
    gm_set_u32(MM_BSS_8E78, R(6));
    gm_set_u32(MM_BSS_8E7C, R(0));
    BL(0x80A6D430u, __register_global_object_809A2E40);
    R(3) = MM_PTMF + 144;
    R(6) = MM_PTMF + 156;
    R(5) = MM_PTMF + 168;
    NV_R(27, gm_u32(MM_PTMF + 144));
    R(12) = gm_u32(MM_PTMF + 148);
    R(4) = MM_STR_VANISH;
    R(11) = gm_u32(MM_PTMF + 152);
    R(3) = MM_BSS_8E90;
    R(10) = gm_u32(MM_PTMF + 156);
    R(9) = gm_u32(MM_PTMF + 160);
    R(8) = gm_u32(MM_PTMF + 164);
    R(7) = gm_u32(MM_PTMF + 168);
    R(6) = gm_u32(MM_PTMF + 172);
    R(0) = gm_u32(MM_PTMF + 176);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A6D490u, hle___ct__12dStateBase_cFPCc);
    R(3) = MM_BSS_8E90;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = D_80A6D680;
    R(11) = gm_u32(sp + 112);
    R(5) = MM_BSS_8E80;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(MM_BSS_8E90, R(30));
    gm_set_u32(MM_BSS_8E9C, R(27));
    gm_set_u32(MM_BSS_8EA0, R(12));
    gm_set_u32(MM_BSS_8EA4, R(11));
    gm_set_u32(MM_BSS_8EA8, R(10));
    gm_set_u32(MM_BSS_8EAC, R(9));
    gm_set_u32(MM_BSS_8EB0, R(8));
    gm_set_u32(MM_BSS_8EB4, R(7));
    gm_set_u32(MM_BSS_8EB8, R(6));
    gm_set_u32(MM_BSS_8EBC, R(0));
    BL(0x80A6D4ECu, __register_global_object_809A2E40);
    R(3) = MM_PTMF + 180;
    R(6) = MM_PTMF + 192;
    R(5) = MM_PTMF + 204;
    NV_R(27, gm_u32(MM_PTMF + 180));
    R(12) = gm_u32(MM_PTMF + 184);
    R(4) = MM_STR_FUMIDMG;
    R(11) = gm_u32(MM_PTMF + 188);
    R(3) = MM_BSS_8ED0;
    R(10) = gm_u32(MM_PTMF + 192);
    R(9) = gm_u32(MM_PTMF + 196);
    R(8) = gm_u32(MM_PTMF + 200);
    R(7) = gm_u32(MM_PTMF + 204);
    R(6) = gm_u32(MM_PTMF + 208);
    R(0) = gm_u32(MM_PTMF + 212);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A6D54Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = MM_BSS_8ED0;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80A6D680;
    R(11) = gm_u32(sp + 76);
    R(5) = MM_BSS_8EC0;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(MM_BSS_8ED0, R(30));
    gm_set_u32(MM_BSS_8EDC, R(27));
    gm_set_u32(MM_BSS_8EE0, R(12));
    gm_set_u32(MM_BSS_8EE4, R(11));
    gm_set_u32(MM_BSS_8EE8, R(10));
    gm_set_u32(MM_BSS_8EEC, R(9));
    gm_set_u32(MM_BSS_8EF0, R(8));
    gm_set_u32(MM_BSS_8EF4, R(7));
    gm_set_u32(MM_BSS_8EF8, R(6));
    gm_set_u32(MM_BSS_8EFC, R(0));
    BL(0x80A6D5A8u, __register_global_object_809A2E40);
    R(3) = MM_PTMF + 216;
    R(6) = MM_PTMF + 228;
    R(5) = MM_PTMF + 240;
    NV_R(27, gm_u32(MM_PTMF + 216));
    R(12) = gm_u32(MM_PTMF + 220);
    R(4) = MM_STR_ICEBREAK;
    R(11) = gm_u32(MM_PTMF + 224);
    R(3) = MM_BSS_8F10;
    R(10) = gm_u32(MM_PTMF + 228);
    R(9) = gm_u32(MM_PTMF + 232);
    R(8) = gm_u32(MM_PTMF + 236);
    R(7) = gm_u32(MM_PTMF + 240);
    R(6) = gm_u32(MM_PTMF + 244);
    R(0) = gm_u32(MM_PTMF + 248);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A6D608u, hle___ct__12dStateBase_cFPCc);
    R(3) = MM_BSS_8F10;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = D_80A6D680;
    R(10) = gm_u32(sp + 20);
    R(5) = MM_BSS_8F00;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(MM_BSS_8F10, R(30));
    gm_set_u32(MM_BSS_8F1C, R(29));
    gm_set_u32(MM_BSS_8F20, R(12));
    gm_set_u32(MM_BSS_8F24, R(11));
    gm_set_u32(MM_BSS_8F28, R(10));
    gm_set_u32(MM_BSS_8F2C, R(9));
    gm_set_u32(MM_BSS_8F30, R(8));
    gm_set_u32(MM_BSS_8F34, R(7));
    gm_set_u32(MM_BSS_8F38, R(6));
    gm_set_u32(MM_BSS_8F3C, R(0));
    BL(0x80A6D664u, __register_global_object_809A2E40);
    R(11) = sp + 288;
}

/* ================================================================== daEnMouse_c (ms, linked 0x80A6D800-0x80A7067F) */

/* 0x80A6D800: the profile's build (EN_MOUSE): new daEnMouse_c, its constructor inlined */
static void ms_build(GM_CTX) {
    I2_FN(0x80A6D800u);
    R(3) = 1496;
    BL(0x80A6D81Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A6D82Cu, hle___ct__5dEn_cFv);
        R(4) = 0x80B00000u;
        R(3) = R(31) + 1320;
        R(4) = MS_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80A6D840u, __ct__16dHeapAllocator_cFv_80069020);
        R(0) = 0;
        gm_set_u32(R(31) + 1348, R(0));
        R(3) = R(31) + 1352;
        BL(0x80A6D850u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, R(31) + 1416);
        R(3) = R(30);
        BL(0x80A6D85Cu, hle___ct__Q23m3d6fanm_cFv);
        R(3) = MS_DATA_5DC0;
        gm_set_u32(R(30) + 0, R(3));
    }
    R(3) = R(31);
}

/* 0x80A6D890: CreateIceActors (vtable + 0x22C) (dEn_c's slot: CreateIceActors) */
static void ms_CreateIceActors(GM_CTX) {
    I2_FN(0x80A6D890u);
    gptr sp = gm_frame_sp;
    R(7) = MS_RO_3308;
    LFS(3, MS_RO_3388);
    R(0) = gm_u8(R(3) + 840);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        FU(3) = FU(3) ^ 0x8000000000000000ull;
    }
    LFS(4, R(3) + AC_POS_Z);
    R(5) = 0x80B20000u;
    LFS(0, R(3) + AC_POS_X);
    R(4) = MS_BSS_8F40;
    LFS(2, R(3) + AC_POS_Y);
    R(6) = 0;
    FS(3, F(0) + F(3));
    LFS(1, MS_RO_338C);
    gm_set_u32(sp + 24, R(6));
    R(0) = 2;
    FS(1, F(2) - F(1));
    LFS(6, MS_BSS_8F40);
    gm_set_u32(sp + 28, R(6));
    R(5) = 1;
    LFS(2, MS_BSS_8F48);
    R(3) = R(3) + 1156;
    gm_set_u32(sp + 32, R(6));
    LFS(5, MS_BSS_8F44);
    R(4) = sp + 20;
    gm_set_u32(sp + 36, R(6));
    LFS(0, MS_RO_3390);
    gm_set_u32(sp + 40, R(6));
    gm_set_u32(sp + 44, R(6));
    gm_set_u32(sp + 48, R(6));
    gm_set_u32(sp + 52, R(6));
    gm_set_u32(sp + 56, R(6));
    gm_set_u32(sp + 60, R(6));
    gm_set_u32(sp + 64, R(6));
    gm_set_u32(sp + 68, R(6));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(6));
    STFS(sp + 8, 3);
    STFS(sp + 12, 1);
    STFS(sp + 16, 4);
    gm_set_u32(sp + 20, R(0));
    STFS(sp + 24, 3);
    STFS(sp + 28, 1);
    STFS(sp + 32, 4);
    STFS(sp + 36, 6);
    STFS(sp + 40, 5);
    STFS(sp + 44, 2);
    STFS(sp + 48, 0);
    STFS(sp + 52, 0);
    STFS(sp + 56, 0);
    STFS(sp + 60, 0);
    STFS(sp + 64, 0);
    STFS(sp + 68, 0);
    STFS(sp + 72, 0);
    STFS(sp + 76, 0);
    BL(0x80A6D984u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    R(4) = 0x809B0000u;
    NV_R(31, R(3));
    R(3) = sp + 20;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x80A6D9A0u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x80A6D9C0: (by use) calls createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_, GetResMdl__Q34nw4r3g3d7ResFileCFPCc, setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi, sub, GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc .. */
static void ms_fD9C0(GM_CTX) {
    I2_FN(0x80A6D9C0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 1320;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80A6D9F4u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = 0x80B00000u;
    R(3) = gm_u32(D_8042A038);
    NV_R(31, 0x80B00000u);
    R(5) = MS_DATA_CFE8;
    R(4) = MS_DATA_CFF8;
    R(3) = R(3) + 4;
    BL(0x80A6DA14u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1348, R(3));
    R(3) = R(30) + 1348;
    R(4) = MS_DATA_CFF8;
    BL(0x80A6DA24u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(30) + 1352;
    R(4) = sp + 16;
    R(5) = R(30) + 1320;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A6DA48u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1352;
    BL(0x80A6DA50u, hle_sub_80064BD0);
    R(4) = 0x80AD0000u;
    R(0) = 0;
    gm_set_u8(R(30) + 1495, R(0));
    R(3) = R(30) + 1348;
    R(4) = gm_u32(MS_RO_3308);
    BL(0x80A6DA68u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1416;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(30) + 1320;
    R(7) = 0;
    BL(0x80A6DA88u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(30) + 1320;
    BL(0x80A6DA90u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
}

/* 0x80A6DAB0: (by use) calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf */
static void ms_fDAB0(GM_CTX) {
    I2_FN(0x80A6DAB0u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80AD0000u;
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(6) = MS_RO_3308;
    FU(31) = FU(2);
    FU(30) = FU(1);
    NV_R(31, R(5));
    NV_R(30, R(3));
    gm_set_u8(R(3) + 1495, R(4));
    R(3) = R(3) + 1348;
    R(4) = gm_u32(R(6) + R(0));
    BL(0x80A6DAF8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(6) = R(31);
    R(3) = R(30) + 1416;
    R(4) = R(30) + 1352;
    R(5) = sp + 8;
    BL(0x80A6DB10u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FU(1) = FU(30);
    R(3) = R(30) + 1352;
    R(4) = R(30) + 1416;
    BL(0x80A6DB20u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    FU(1) = FU(31);
    R(3) = R(30) + 1416;
    BL(0x80A6DB2Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x80A6DB50: (by use) calls getSakaAngle, SmoothRotation */
static void ms_fDB50(GM_CTX) {
    I2_FN(0x80A6DB50u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u8(R(3) + 840);
        R(3) = R(3) + 492;
        BL(0x80A6DB78u, getSakaAngle__5dBc_cFUc_800708C0);
        R(0) = (uint32_t)(int16_t)R(3);
        R(0) = (uint32_t)-(int32_t)R(0);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(0) = (uint32_t)(v_ >> 1); }
        R(4) = (uint32_t)(int16_t)R(0);
    } else {
        R(4) = 0;
    }
    R(3) = R(31) + 256;
    R(5) = 256;
    BL(0x80A6DB9Cu, hle_SmoothRotation__FPsss);
}

/* 0x80A6DBB0: (by use) 8 virtual / pointer calls */
static void ms_fDBB0(GM_CTX) {
    I2_FN(0x80A6DBB0u);
    NV_R(31, MS_BSS_8F40);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A6DBE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = MS_BSS_8FD8;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6DBF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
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
        { ctx->lr = 0x80A6DC24u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = MS_BSS_9018;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A6DC38u; ppc_call_indirect(ctx, base, ctx->ctr); }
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
            { ctx->lr = 0x80A6DC64u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = MS_BSS_9098;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A6DC78u; ppc_call_indirect(ctx, base, ctx->ctr); }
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
                { ctx->lr = 0x80A6DCA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = MS_BSS_90D8;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A6DCB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(3) = rotl32(R(0), 1) & 0x1u;
            }
        }
    }
}

/* 0x80A6DCE0: (by use) calls search; 1 call to the row's own; 2 virtual / pointer calls */
static void ms_fDCE0(GM_CTX) {
    I2_FN(0x80A6DCE0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        BL(0x80A6DD04u, hle_search__7fBase_cFUi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(31, R(3));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
        } else {
            R(0) = gm_u16(R(3) + FB_PROF_NAME);
            cr_cmp_u(ctx, 0, R(0), 0x88u);
            if (CR_BIT(ctx, 2)) {
                BL(0x80A6DD28u, hle_fn_3_CADE0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(31);
                    return;
                }
                R(12) = gm_u32(R(31) + 916);
                R(3) = R(31) + 916;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A6DD4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = MS_BSS_9058;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A6DD64u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(31);
                    return;
                }
            }
            R(3) = 0;
        }
    }
}

/* 0x80A6DDA0: (by use) 1 call to the row's own */
static void ms_fDDA0(GM_CTX) {
    I2_FN(0x80A6DDA0u);
    NV_R(31, rotl32(R(4), 2) & 0xFFFFFFFCu);
    NV_R(30, 0);
    NV_R(29, R(3));
    for (;;) {                                  /* (entered at its test) */
        R(3) = R(29);
        BL(0x80A6DDDCu, hle_fn_3_CAF10);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(3) = R(31) + R(3);
        NV_R(30, R(29));
        NV_R(29, gm_u32(R(3) + 1476));
    }
    R(3) = R(30);
}

/* 0x80A6DE10: (by use) 1 call to the row's own; 1 virtual / pointer call */
static void ms_fDE10(GM_CTX) {
    I2_FN(0x80A6DE10u);
    gptr sp = gm_frame_sp;
    NV_R(29, rotl32(R(5), 2) & 0xFFFFFFFCu);
    NV_R(26, gm_u32(R(3) + 1472));
    R(6) = R(3) + R(29);
    R(0) = R(5) ^ 0x1u;
    NV_R(27, gm_u32(R(6) + 1476));
    NV_R(28, R(3));
    NV_R(22, R(4));
    NV_R(25, R(26));
    NV_R(30, rotl32(R(0), 2) & 0xFFFFFFFCu);
    NV_R(24, 0);
    NV_R(31, 0x80B20000u);
    for (;;) {                                   /* (entered at the inner loop's test, twice at most) */
        for (;;) {
            R(3) = R(27);
            BL(0x80A6DE90u, hle_fn_3_CAF10);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(23, R(3));
            if (CR_BIT(ctx, 2)) break;
            GM_LOOP();
            gm_set_u32(R(3) + 1472, R(26));
            R(5) = R(30) + R(3);
            R(3) = R(23);
            R(4) = MS_BSS_9058;
            gm_set_u32(R(5) + 1476, R(25));
            R(12) = gm_u32(R(23) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A6DE78u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = R(29) + R(23);
            NV_R(25, R(27));
            NV_R(27, gm_u32(R(3) + 1476));
            NV_R(28, R(23));
        }
        cr_cmp_s(ctx, 0, (int32_t)R(24), 0);
        if (!CR_BIT(ctx, 2)) break;
        NV_R(24, R(24) + 1);
        R(3) = R(29) + R(28);
        cr_cmp_s(ctx, 0, (int32_t)R(24), 2);
        gm_set_u32(R(3) + 1476, R(22));
        NV_R(27, R(22));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 48;
}

/* 0x80A6DEE0: (by use) 2 calls to the row's own */
static void ms_fDEE0(GM_CTX) {
    I2_FN(0x80A6DEE0u);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1484);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        R(4) = gm_u8(R(3) + 840);
        R(3) = R(0);
        NV_R(31, R(4) ^ 0x1u);
        BL(0x80A6DF1Cu, hle_fn_3_CAFD0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        R(4) = R(3);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
        } else {
            R(3) = R(30);
            R(5) = R(31);
            BL(0x80A6DF3Cu, hle_fn_3_CB040);
            R(3) = 1;
        }
    }
}

/* 0x80A6DF60: (by use) 2 calls to the row's own */
static void ms_fDF60(GM_CTX) {
    I2_FN(0x80A6DF60u);
    NV_R(30, 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(31, R(28));
    for (;;) {
        R(3) = gm_u32(R(31) + 1476);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            BL(0x80A6DF9Cu, hle_fn_3_CAF10);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                gm_set_u32(R(29) + 0, R(30));
                R(0) = rotl32(R(30), 2) & 0xFFFFFFFCu;
                R(6) = R(28) + R(0);
                R(3) = R(28);
                R(4) = gm_u32(R(28) + 0);
                R(0) = 0;
                gm_set_u32(R(28) + 1472, R(4));
                R(5) = R(30) ^ 0x1u;
                R(4) = 0;
                gm_set_u32(R(6) + 1476, R(0));
                BL(0x80A6DFD0u, hle_fn_3_CB040);
                R(3) = 1;
                return;
            }
        }
        NV_R(30, R(30) + 1);
        NV_R(31, R(31) + 4);
        cr_cmp_u(ctx, 0, R(30), 0x2u);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = 0;
}

/* 0x80A6E010: (by use) 1 call to the row's own */
static void ms_fE010(GM_CTX) {
    I2_FN(0x80A6E010u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    NV_R(27, R(3));
    R(4) = MS_RO_3308;
    NV_R(28, 0);
    LFS(30, MS_RO_3388);
    NV_R(31, R(27));
    LFS(31, MS_RO_33A0);
    NV_R(30, MS_RO_3398);
    NV_R(29, 0);
    for (;;) {
        R(3) = gm_u32(R(31) + 1476);
        LFS(29, R(30) + 0);
        LFS(28, R(27) + AC_POS_X);
        for (;;) {                                  /* (entered at its test) */
            BL(0x80A6E0B4u, hle_fn_3_CAF10);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) break;
            GM_LOOP();
            FS(28, F(28) + F(29));
            LFS(0, R(3) + AC_POS_X);
            FS(1, F(28) - F(0));
            cr_fcmp(ctx, 0, F(1), F(30));
            if (CR_BIT(ctx, 0)) {
                FU(1) = FU(30);
            } else {
                cr_fcmp(ctx, 0, F(1), F(31));
                if (CR_BIT(ctx, 1)) {
                    FU(1) = FU(31);
                }
            }
            STFS(R(3) + AC_SPEED_X, 1);
            R(3) = R(29) + R(3);
            FS(28, F(0) + F(1));
            R(3) = gm_u32(R(3) + 1476);
        }
        NV_R(28, R(28) + 1);
        NV_R(30, R(30) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 2);
        NV_R(29, R(29) + 4);
        NV_R(31, R(31) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(11) = sp + 32;
}

/* 0x80A6E110: (by use) 1 call to the row's own */
static void ms_fE110(GM_CTX) {
    I2_FN(0x80A6E110u);
    R(5) = 21;
    R(0) = R(4) & 0xFFu;
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(5) << s_; }
    R(6) = gm_u32(R(3) + 628);
    R(0) = R(6) &R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 1;
    } else {
        NV_R(31, rotl32(R(4), 2) & 0xFFFFFFFCu);
        R(3) = R(3) + R(31);
        R(3) = gm_u32(R(3) + 1476);
        for (;;) {                                  /* (entered at its test) */
            BL(0x80A6E170u, hle_fn_3_CAF10);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) break;
            GM_LOOP();
            R(0) = gm_u8(R(3) + 1494);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = 1;
                return;
            }
            R(3) = R(31) + R(3);
            R(3) = gm_u32(R(3) + 1476);
        }
        R(3) = 0;
    }
}

/* 0x80A6E190: (by use) calls create; 1 call to the row's own */
static void ms_fE190(GM_CTX) {
    I2_FN(0x80A6E190u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u8(R(3) + 840);
    NV_R(25, R(3));
    NV_R(29, gm_u32(R(3) + 1472));
    NV_R(26, R(4));
    NV_R(30, R(0) & 0x1u);
    NV_R(31, R(0) ^ 0x1u);
    NV_R(28, 0);
    for (;;) {                                  /* (entered at its test) */
        cr_cmp_u(ctx, 0, R(28), R(26));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        R(4) = R(30);
        R(5) = R(25) + 172;
        R(3) = 136;
        R(6) = 0;
        R(7) = 0;
        BL(0x80A6E1DCu, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(27, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = R(29);
            R(5) = R(31);
            BL(0x80A6E1F4u, hle_fn_3_CB040);
            NV_R(29, gm_u32(R(27) + 1472));
        }
        NV_R(28, R(28) + 1);
    }
    R(11) = sp + 48;
}

/* 0x80A6E220: (by use) calls Delete; 1 call to the row's own */
static void ms_fE220(GM_CTX) {
    I2_FN(0x80A6E220u);
    NV_R(31, R(3));
    NV_R(30, 0);
    NV_R(29, 0);
    for (;;) {
        NV_R(28, gm_u32(R(31) + 1476));
        for (;;) {                                  /* (entered at its test) */
            R(3) = R(28);
            BL(0x80A6E268u, hle_fn_3_CAF10);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) break;
            GM_LOOP();
            R(4) = R(30) + R(3);
            NV_R(28, gm_u32(R(4) + 1476));
            R(4) = 0;
            BL(0x80A6E260u, hle_Delete__13dStageActor_cFUc);
        }
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 2);
        NV_R(31, R(31) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
}

/* 0x80A6E2B0: (by use) calls checkZoneBoundaries, Delete; 2 calls to the row's own */
static void ms_fE2B0(GM_CTX) {
    I2_FN(0x80A6E2B0u);
    gptr sp = gm_frame_sp;
    NV_R(27, R(3));
    R(4) = 2;
    BL(0x80A6E2D0u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        NV_R(31, R(27));
        NV_R(29, 0);
        NV_R(30, 0);
        for (;;) {
            R(3) = gm_u32(R(31) + 1476);
            for (;;) {                                  /* (entered at its test) */
                BL(0x80A6E31Cu, hle_fn_3_CAF10);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                NV_R(28, R(3));
                if (CR_BIT(ctx, 2)) break;
                GM_LOOP();
                R(3) = R(28);
                R(4) = 2;
                BL(0x80A6E300u, hle_checkZoneBoundaries__13dStageActor_cFUi);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = 0;
                    R(11) = sp + 32;
                    return;
                }
                R(3) = R(30) + R(28);
                R(3) = gm_u32(R(3) + 1476);
            }
            NV_R(29, R(29) + 1);
            NV_R(30, R(30) + 4);
            cr_cmp_s(ctx, 0, (int32_t)R(29), 2);
            NV_R(31, R(31) + 4);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        R(3) = R(27);
        BL(0x80A6E344u, hle_fn_3_CB450);
        R(3) = R(27);
        R(4) = 0;
        BL(0x80A6E350u, hle_Delete__13dStageActor_cFUc);
        R(3) = 1;
    }
    R(11) = sp + 32;
}

/* 0x80A6E370: (by use) calls fn_800954D0, cvtSndObjctPos, startSound */
static void ms_fE370(GM_CTX) {
    I2_FN(0x80A6E370u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80AD0000u;
    R(4) = sp + 24;
    NV_R(31, R(3));
    LFS(3, R(3) + AC_POS_Y);
    LFS(0, R(3) + 212);
    LFS(2, R(3) + AC_POS_X);
    FS(3, F(3) + F(0));
    LFS(1, R(3) + 208);
    LFS(0, MS_RO_33C8);
    FS(1, F(2) + F(1));
    STFS(sp + 20, 3);
    STFS(sp + 16, 1);
    STFS(sp + 24, 1);
    STFS(sp + 28, 3);
    STFS(sp + 32, 0);
    BL(0x80A6E3CCu, hle_fn_800954D0);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(29, gm_u32(D_80429D5C));
    R(4) = R(31) + 172;
    BL(0x80A6E3E0u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(29);
    R(5) = sp + 8;
    R(4) = 379;
    R(6) = 0;
    BL(0x80A6E3F4u, startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul_80197F00);
    R(11) = 0x80AD0000u;
    NV_R(28, gm_u8(R(31) + 840));
    R(11) = MS_RO_33A8;
    R(7) = 0x80430000u;
    R(0) = gm_u32(MS_RO_33C4);
    R(6) = 0x80430000u;
    gm_set_u32(sp + 68, R(0));
    R(5) = 0x80430000u;
    R(4) = 0x80430000u;
    R(0) = rotl32(R(28), 2) & 0xFFFFFFFCu;
    R(10) = gm_u32(MS_RO_33B8);
    R(7) = D_8042C1B0;
    R(9) = gm_u32(MS_RO_33BC);
    R(3) = 1;
    R(8) = gm_u32(MS_RO_33C0);
    LFS(3, R(7) + R(0));
    LFS(2, D_8042C2D4);
    LFS(1, D_8042C2D8);
    LFS(0, D_8042C2D0);
    R(0) = gm_u8(sp + 69);
    NV_R(29, gm_u32(MS_RO_33A8));
    NV_R(30, gm_u32(MS_RO_33AC));
    R(12) = gm_u32(MS_RO_33B0);
    R(11) = gm_u32(MS_RO_33B4);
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

/* 0x80A6E4D0: create (vtable + 0x8) */
static void ms_create(GM_CTX) {
    I2_FN(0x80A6E4D0u);
    R(0) = 7;
    NV_R(31, MS_RO_3308);
    NV_R(30, R(3));
    gm_set_u32(R(3) + 1304, R(0));
    BL(0x80A6E4FCu, hle_fn_3_CABF0);
    R(3) = MS_RO_3378;
    LFS(4, MS_RO_3390);
    LFS(6, MS_RO_337C);
    R(0) = 2;
    LFS(2, MS_RO_33D4);
    R(4) = R(30);
    LFS(5, MS_RO_3380);
    R(3) = R(30) + 492;
    LFS(3, MS_RO_33D0);
    R(5) = MS_RO_3338;
    LFS(1, MS_RO_33D8);
    R(6) = MS_RO_332C;
    LFS(0, MS_RO_33DC);
    R(7) = MS_RO_3344;
    STFS(R(30) + AC_SCALE_X, 6);
    STFS(R(30) + AC_SCALE_Y, 5);
    STFS(R(30) + AC_SCALE_Z, 6);
    STFS(R(30) + 244, 4);
    STFS(R(30) + 248, 3);
    STFS(R(30) + 252, 4);
    STFS(R(30) + 800, 4);
    STFS(R(30) + 804, 2);
    STFS(R(30) + 792, 1);
    STFS(R(30) + 796, 0);
    STFS(R(30) + 208, 4);
    STFS(R(30) + 212, 2);
    STFS(R(30) + 216, 4);
    gm_set_u8(R(30) + 877, R(0));
    BL(0x80A6E570u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    LFS(0, R(30) + AC_POS_X);
    R(4) = R(30);
    STFS(R(30) + 568, 0);
    R(3) = R(30) + 328;
    R(5) = MS_RO_3350;
    BL(0x80A6E588u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(30) + 328;
    BL(0x80A6E590u, hle_ActivePhysics_AddToList);
    R(0) = gm_u32(R(30) + 4);
    R(3) = 0;
    R(4) = gm_u32(R(30) + 0);
    R(0) = R(0) & 0xFu;
    CR0(ctx, R(0));
    gm_set_u32(R(30) + 1472, R(4));
    gm_set_u32(R(30) + 1480, R(3));
    gm_set_u32(R(30) + 1476, R(3));
    gm_set_u32(R(30) + 1484, R(3));
    if (CR_BIT(ctx, 2)) {
        gm_set_u8(R(30) + 840, R(3));
    } else {
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 2)) {
            R(0) = 1;
            gm_set_u8(R(30) + 840, R(0));
        } else {
            cr_cmp_u(ctx, 0, R(0), 0x2u);
            if (CR_BIT(ctx, 2)) {
                R(3) = 2;
                BL(0x80A6E5E4u, rndInt__8dGameComFUl_800B2EE0);
                gm_set_u8(R(30) + 840, R(3));
            } else {
                R(3) = R(30);
                R(4) = R(30) + 172;
                BL(0x80A6E5F8u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
                gm_set_u8(R(30) + 840, R(3));
            }
        }
    }
    R(0) = gm_u8(R(30) + 840);
    R(5) = 16384;
    R(3) = (uint32_t)-(int32_t)R(5);
    gm_set_u16(R(30) + 1490, R(3));
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(4) = 0x80B20000u;
    gm_set_u16(R(30) + 1488, R(5));
    R(5) = R(30) + R(0);
    R(0) = 0;
    R(3) = R(30);
    R(5) = (uint32_t)gm_s16(R(5) + 1488);
    R(4) = MS_BSS_8FD8;
    gm_set_u16(R(30) + AC_ANGLE_Y, R(5));
    gm_set_u16(R(30) + 1492, R(0));
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6E644u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 4);
    R(3) = R(30);
    R(4) = rotl32(R(0), 28) & 0x3u;
    BL(0x80A6E654u, hle_fn_3_CB3C0);
    R(3) = 1;
}

/* 0x80A6E670: execute (vtable + 0x20) */
static void ms_execute(GM_CTX) {
    I2_FN(0x80A6E670u);
    int skip_80A6E704 = 0;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A6E698u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = MS_BSS_9058;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6E6B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80A6E6C8u, hle_fn_3_CADE0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x80A6E6D8u, hle_fn_3_CB4E0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) skip_80A6E704 = 1;
            if (!skip_80A6E704) {
                R(3) = 1;
                return;
            }
        }
        if (!skip_80A6E704) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x80A6E6F4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = 1;
                return;
            }
        }
    }
    R(3) = 0x80AD0000u;
    R(0) = 16384;
    R(3) = MS_RO_3378;
    gm_set_u16(R(31) + 1488, R(0));
    LFS(1, MS_RO_337C);
    R(0) = (uint32_t)-(int32_t)R(0);
    LFS(0, MS_RO_3380);
    R(3) = R(31) + 916;
    STFS(R(31) + AC_SCALE_X, 1);
    STFS(R(31) + AC_SCALE_Y, 0);
    STFS(R(31) + AC_SCALE_Z, 1);
    gm_set_u16(R(31) + 1490, R(0));
    R(12) = gm_u32(R(31) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6E744u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A6E74Cu, hle_fn_80065110);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80A6E75Cu, hle_fn_3_CB5A0);
        R(3) = 1;
        return;
    }
    R(0) = 0;
    gm_set_u32(R(31) + 1484, R(0));
    R(3) = 1;
}

/* 0x80A6E790: draw (vtable + 0x2C) */
static void ms_draw(GM_CTX) {
    I2_FN(0x80A6E790u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 16;
    NV_R(31, MS_RO_3308);
    NV_R(30, R(3));
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 36, 2);
    STFS(sp + 40, 1);
    STFS(sp + 44, 0);
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_X);
    gm_set_u16(sp + 16, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Y);
    gm_set_u16(sp + 18, R(0));
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    R(3) = sp + 36;
    gm_set_u16(sp + 20, R(0));
    BL(0x80A6E7F0u, hle_fn_80064AF0);
    LFS(3, sp + 44);
    R(3) = R(30) + 124;
    LFS(2, sp + 40);
    LFS(1, sp + 36);
    BL(0x80A6E804u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 18);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80A6E818u, hle_applyRotationY__4mMtxFPs);
    LFS(1, MS_RO_3390);
    R(3) = sp + 96;
    LFS(2, MS_RO_33D4);
    FU(3) = FU(1);
    BL(0x80A6E82Cu, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 96;
    R(5) = R(3);
    BL(0x80A6E83Cu, PSMTXConcat_801C0540);
    R(0) = gm_u16(sp + 16);
    R(3) = R(30) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80A6E850u, hle_applyRotationX__4mMtxFPs);
    LFS(1, MS_RO_3390);
    R(3) = sp + 48;
    LFS(2, MS_RO_33E0);
    FU(3) = FU(1);
    BL(0x80A6E864u, PSMTXTrans_801C0BD0);
    R(3) = R(30) + 124;
    R(4) = sp + 48;
    R(5) = R(3);
    BL(0x80A6E874u, PSMTXConcat_801C0540);
    R(3) = R(30) + 1352;
    R(4) = R(30) + 124;
    BL(0x80A6E880u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(2, R(30) + 1132);
    R(3) = R(30) + 1352;
    LFS(1, R(30) + 1128);
    R(4) = sp + 24;
    LFS(0, R(30) + 1124);
    STFS(sp + 24, 0);
    STFS(sp + 28, 1);
    STFS(sp + 32, 2);
    BL(0x80A6E8A4u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(12) = gm_u32(R(30) + 1352);
    R(3) = R(30) + 1352;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6E8B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A6E8E0: doDelete (vtable + 0x14) */
static void ms_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80A6E8F0: isOutOfView (vtable + 0x60) (dEn_c's slot: isOutOfView) */
static void ms_isOutOfView(GM_CTX) {
    R(6) = 0x80B20000u;
    R(7) = 0x80AD0000u;
    R(0) = gm_u8(MS_BSS_9108);
    R(7) = MS_RO_3308;
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(5) = 0x80B20000u;
        LFS(1, MS_RO_33F8);
        R(4) = MS_BSS_9110;
        LFS(0, MS_RO_33FC);
        R(0) = 1;
        STFS(MS_BSS_9110, 1);
        STFS(MS_BSS_9114, 1);
        STFS(MS_BSS_9118, 0);
        STFS(MS_BSS_911C, 0);
        gm_set_u8(MS_BSS_9108, R(0));
    }
    R(6) = gm_u8(R(3) + 841);
    R(5) = 0x80B20000u;
    R(4) = MS_RO_33E8;
    R(3) = R(3) + 172;
    R(5) = MS_BSS_9110;
    screenCullCheck__8dActor_cFRC7mVec3_cRC11sRangeDataF11sRangeDataFUc_800B56E0(ctx, base); return;
}

/* 0x80A6E950: Normal_VsEnHitCheck (vtable + 0xF4) */
static void ms_Normal_VsEnHitCheck(GM_CTX) {
    I2_FN(0x80A6E950u);
    int skip_80A6EAA0 = 0;
    int skip_80A6EAD8 = 0;
    int skip_80A6ED18 = 0;
    int skip_80A6EDF8 = 0;
    NV_R(30, MS_BSS_8F40);
    R(4) = gm_u32(R(5) + 4);
    R(0) = gm_u16(R(4) + FB_PROF_NAME);
    cr_cmp_u(ctx, 0, R(0), 0x88u);
    if (CR_BIT(ctx, 2)) {
        NV_R(29, gm_u32(R(4) + 1472));
        R(3) = gm_u32(R(3) + 1472);
        cr_cmp_s(ctx, 0, (int32_t)R(29), (int32_t)R(3));
        if (!CR_BIT(ctx, 2)) {
            BL(0x80A6E998u, hle_fn_3_CAF10);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(28, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(3) + 1484);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(29);
                    BL(0x80A6E9B8u, hle_fn_3_CAF10);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    NV_R(31, R(3));
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = gm_u32(R(3) + 1484);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(12) = gm_u32(R(28) + 916);
                            R(3) = R(28) + 916;
                            R(12) = gm_u32(R(12) + 40);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x80A6E9E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            R(12) = gm_u32(R(3) + 0);
                            R(4) = MS_BSS_9098;
                            R(12) = gm_u32(R(12) + 20);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x80A6E9F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            R(0) = (uint32_t)-(int32_t)R(3);
                            R(0) = R(0) | R(3);
                            R(0) = rotl32(R(0), 1) & 0x1u;
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                R(12) = gm_u32(R(31) + 916);
                                R(3) = R(31) + 916;
                                R(12) = gm_u32(R(12) + 40);
                                ctx->ctr = R(12);
                                { ctx->lr = 0x80A6EA1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                                R(12) = gm_u32(R(3) + 0);
                                R(4) = MS_BSS_8FD8;
                                R(12) = gm_u32(R(12) + 20);
                                ctx->ctr = R(12);
                                { ctx->lr = 0x80A6EA30u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                R(0) = (uint32_t)-(int32_t)R(3);
                                R(0) = R(0) | R(3);
                                R(0) = rotl32(R(0), 1) & 0x1u;
                                CR0(ctx, R(0));
                                if (CR_BIT(ctx, 2)) {
                                    R(12) = gm_u32(R(31) + 916);
                                    R(3) = R(31) + 916;
                                    R(12) = gm_u32(R(12) + 40);
                                    ctx->ctr = R(12);
                                    { ctx->lr = 0x80A6EA54u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                    R(12) = gm_u32(R(3) + 0);
                                    R(4) = MS_BSS_9018;
                                    R(12) = gm_u32(R(12) + 20);
                                    ctx->ctr = R(12);
                                    { ctx->lr = 0x80A6EA68u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                    R(0) = (uint32_t)-(int32_t)R(3);
                                    R(0) = R(0) | R(3);
                                    R(0) = rotl32(R(0), 1) & 0x1u;
                                    CR0(ctx, R(0));
                                    if (CR_BIT(ctx, 2)) skip_80A6EAA0 = 1;
                                }
                                if (!skip_80A6EAA0) {
                                    gm_set_u32(R(28) + 1484, R(29));
                                    R(0) = 0;
                                    R(3) = R(28);
                                    R(4) = MS_BSS_9018;
                                    gm_set_u16(R(28) + 1492, R(0));
                                    R(12) = gm_u32(R(28) + FB_VTABLE);
                                    R(12) = gm_u32(R(12) + 212);
                                    ctx->ctr = R(12);
                                    { ctx->lr = 0x80A6EA9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                                    return;
                                }
                                R(0) = gm_u8(R(28) + 840);
                                cr_cmp_u(ctx, 0, R(0), 0x1u);
                                if (CR_BIT(ctx, 2)) {
                                    LFS(1, R(28) + AC_POS_X);
                                    LFS(0, R(31) + AC_POS_X);
                                    cr_fcmp(ctx, 0, F(1), F(0));
                                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                                    if (CR_BIT(ctx, 2)) skip_80A6EAD8 = 1;
                                }
                                if (!skip_80A6EAD8) {
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                                    if (!CR_BIT(ctx, 2)) {
                                        return;
                                    }
                                    LFS(1, R(28) + AC_POS_X);
                                    LFS(0, R(31) + AC_POS_X);
                                    cr_fcmp(ctx, 0, F(1), F(0));
                                    if (!CR_BIT(ctx, 0)) {
                                        return;
                                    }
                                }
                                R(12) = gm_u32(R(28) + FB_VTABLE);
                                R(3) = R(28);
                                R(4) = MS_BSS_90D8;
                                R(12) = gm_u32(R(12) + 212);
                                ctx->ctr = R(12);
                                { ctx->lr = 0x80A6EAF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            } else {
                                R(12) = gm_u32(R(28) + 916);
                                R(3) = R(28) + 916;
                                R(12) = gm_u32(R(12) + 40);
                                ctx->ctr = R(12);
                                { ctx->lr = 0x80A6EB08u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                R(12) = gm_u32(R(3) + 0);
                                R(4) = MS_BSS_90D8;
                                R(12) = gm_u32(R(12) + 20);
                                ctx->ctr = R(12);
                                { ctx->lr = 0x80A6EB1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                                R(0) = (uint32_t)-(int32_t)R(3);
                                R(0) = R(0) | R(3);
                                R(0) = rotl32(R(0), 1) & 0x1u;
                                CR0(ctx, R(0));
                                if (!CR_BIT(ctx, 2)) {
                                    R(12) = gm_u32(R(31) + 916);
                                    R(3) = R(31) + 916;
                                    R(12) = gm_u32(R(12) + 40);
                                    ctx->ctr = R(12);
                                    { ctx->lr = 0x80A6EB40u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                    R(12) = gm_u32(R(3) + 0);
                                    R(4) = MS_BSS_8FD8;
                                    R(12) = gm_u32(R(12) + 20);
                                    ctx->ctr = R(12);
                                    { ctx->lr = 0x80A6EB54u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                    R(0) = (uint32_t)-(int32_t)R(3);
                                    R(0) = R(0) | R(3);
                                    R(0) = rotl32(R(0), 1) & 0x1u;
                                    CR0(ctx, R(0));
                                    if (CR_BIT(ctx, 2)) {
                                        R(12) = gm_u32(R(31) + 916);
                                        R(3) = R(31) + 916;
                                        R(12) = gm_u32(R(12) + 40);
                                        ctx->ctr = R(12);
                                        { ctx->lr = 0x80A6EB78u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                        R(12) = gm_u32(R(3) + 0);
                                        R(4) = MS_BSS_9018;
                                        R(12) = gm_u32(R(12) + 20);
                                        ctx->ctr = R(12);
                                        { ctx->lr = 0x80A6EB8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                                        R(0) = (uint32_t)-(int32_t)R(3);
                                        R(0) = R(0) | R(3);
                                        R(0) = rotl32(R(0), 1) & 0x1u;
                                        CR0(ctx, R(0));
                                        if (CR_BIT(ctx, 2)) {
                                            return;
                                        }
                                    }
                                    gm_set_u32(R(28) + 1484, R(29));
                                    R(0) = 0;
                                    R(3) = R(28);
                                    R(4) = MS_BSS_9018;
                                    R(5) = gm_u8(R(28) + 840);
                                    R(5) = R(5) ^ 0x1u;
                                    gm_set_u8(R(28) + 840, R(5));
                                    gm_set_u16(R(28) + 1492, R(0));
                                    R(12) = gm_u32(R(28) + FB_VTABLE);
                                    R(12) = gm_u32(R(12) + 212);
                                    ctx->ctr = R(12);
                                    { ctx->lr = 0x80A6EBCCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                                } else {
                                    R(12) = gm_u32(R(28) + 916);
                                    R(3) = R(28) + 916;
                                    R(12) = gm_u32(R(12) + 40);
                                    ctx->ctr = R(12);
                                    { ctx->lr = 0x80A6EBE4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                    R(12) = gm_u32(R(3) + 0);
                                    R(4) = MS_BSS_8FD8;
                                    R(12) = gm_u32(R(12) + 20);
                                    ctx->ctr = R(12);
                                    { ctx->lr = 0x80A6EBF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                    R(0) = (uint32_t)-(int32_t)R(3);
                                    R(0) = R(0) | R(3);
                                    R(0) = rotl32(R(0), 1) & 0x1u;
                                    CR0(ctx, R(0));
                                    if (CR_BIT(ctx, 2)) {
                                        R(12) = gm_u32(R(28) + 916);
                                        R(3) = R(28) + 916;
                                        R(12) = gm_u32(R(12) + 40);
                                        ctx->ctr = R(12);
                                        { ctx->lr = 0x80A6EC1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                                        R(12) = gm_u32(R(3) + 0);
                                        R(4) = MS_BSS_9018;
                                        R(12) = gm_u32(R(12) + 20);
                                        ctx->ctr = R(12);
                                        { ctx->lr = 0x80A6EC30u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                        R(0) = (uint32_t)-(int32_t)R(3);
                                        R(0) = R(0) | R(3);
                                        R(0) = rotl32(R(0), 1) & 0x1u;
                                        CR0(ctx, R(0));
                                        if (CR_BIT(ctx, 2)) {
                                            return;
                                        }
                                    }
                                    R(12) = gm_u32(R(31) + 916);
                                    R(3) = R(31) + 916;
                                    R(12) = gm_u32(R(12) + 40);
                                    ctx->ctr = R(12);
                                    { ctx->lr = 0x80A6EC54u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                    R(12) = gm_u32(R(3) + 0);
                                    R(4) = MS_BSS_8FD8;
                                    R(12) = gm_u32(R(12) + 20);
                                    ctx->ctr = R(12);
                                    { ctx->lr = 0x80A6EC68u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                    R(0) = (uint32_t)-(int32_t)R(3);
                                    R(0) = R(0) | R(3);
                                    R(0) = rotl32(R(0), 1) & 0x1u;
                                    CR0(ctx, R(0));
                                    if (CR_BIT(ctx, 2)) {
                                        R(12) = gm_u32(R(31) + 916);
                                        R(3) = R(31) + 916;
                                        R(12) = gm_u32(R(12) + 40);
                                        ctx->ctr = R(12);
                                        { ctx->lr = 0x80A6EC8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                                        R(12) = gm_u32(R(3) + 0);
                                        R(4) = MS_BSS_9018;
                                        R(12) = gm_u32(R(12) + 20);
                                        ctx->ctr = R(12);
                                        { ctx->lr = 0x80A6ECA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                        R(0) = (uint32_t)-(int32_t)R(3);
                                        R(0) = R(0) | R(3);
                                        R(0) = rotl32(R(0), 1) & 0x1u;
                                        CR0(ctx, R(0));
                                        if (CR_BIT(ctx, 2)) skip_80A6ED18 = 1;
                                    }
                                    if (!skip_80A6ED18) {
                                        R(3) = gm_u16(R(28) + 1492);
                                        R(0) = gm_u16(R(31) + 1492);
                                        cr_cmp_u(ctx, 0, R(3), R(0));
                                        if (!CR_BIT(ctx, 1)) {
                                            return;
                                        }
                                        gm_set_u32(R(28) + 1484, R(29));
                                        R(3) = R(28) + 916;
                                        R(12) = gm_u32(R(28) + 916);
                                        R(12) = gm_u32(R(12) + 40);
                                        ctx->ctr = R(12);
                                        { ctx->lr = 0x80A6ECD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                        R(12) = gm_u32(R(3) + 0);
                                        R(4) = MS_BSS_8FD8;
                                        R(12) = gm_u32(R(12) + 20);
                                        ctx->ctr = R(12);
                                        { ctx->lr = 0x80A6ECECu; ppc_call_indirect(ctx, base, ctx->ctr); }
                                        R(0) = (uint32_t)-(int32_t)R(3);
                                        R(0) = R(0) | R(3);
                                        R(0) = rotl32(R(0), 1) & 0x1u;
                                        CR0(ctx, R(0));
                                        if (CR_BIT(ctx, 2)) {
                                            return;
                                        }
                                        R(12) = gm_u32(R(28) + FB_VTABLE);
                                        R(3) = R(28);
                                        R(4) = MS_BSS_9018;
                                        R(12) = gm_u32(R(12) + 212);
                                        ctx->ctr = R(12);
                                        { ctx->lr = 0x80A6ED14u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                        return;
                                    }
                                    R(12) = gm_u32(R(31) + 916);
                                    R(3) = R(31) + 916;
                                    R(12) = gm_u32(R(12) + 40);
                                    ctx->ctr = R(12);
                                    { ctx->lr = 0x80A6ED2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                                    R(12) = gm_u32(R(3) + 0);
                                    R(4) = MS_BSS_9098;
                                    R(12) = gm_u32(R(12) + 20);
                                    ctx->ctr = R(12);
                                    { ctx->lr = 0x80A6ED40u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                    R(0) = (uint32_t)-(int32_t)R(3);
                                    R(0) = R(0) | R(3);
                                    R(0) = rotl32(R(0), 1) & 0x1u;
                                    CR0(ctx, R(0));
                                    if (CR_BIT(ctx, 2)) {
                                        R(12) = gm_u32(R(31) + 916);
                                        R(3) = R(31) + 916;
                                        R(12) = gm_u32(R(12) + 40);
                                        ctx->ctr = R(12);
                                        { ctx->lr = 0x80A6ED64u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                        R(12) = gm_u32(R(3) + 0);
                                        R(4) = MS_BSS_90D8;
                                        R(12) = gm_u32(R(12) + 20);
                                        ctx->ctr = R(12);
                                        { ctx->lr = 0x80A6ED78u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                        R(0) = (uint32_t)-(int32_t)R(3);
                                        R(0) = R(0) | R(3);
                                        R(0) = rotl32(R(0), 1) & 0x1u;
                                        CR0(ctx, R(0));
                                        if (CR_BIT(ctx, 2)) {
                                            return;
                                        }
                                    }
                                    R(12) = gm_u32(R(28) + 916);
                                    R(3) = R(28) + 916;
                                    R(12) = gm_u32(R(12) + 40);
                                    ctx->ctr = R(12);
                                    { ctx->lr = 0x80A6ED9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                                    R(12) = gm_u32(R(3) + 0);
                                    R(4) = MS_BSS_8FD8;
                                    R(12) = gm_u32(R(12) + 20);
                                    ctx->ctr = R(12);
                                    { ctx->lr = 0x80A6EDB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                    R(0) = (uint32_t)-(int32_t)R(3);
                                    R(0) = R(0) | R(3);
                                    R(0) = rotl32(R(0), 1) & 0x1u;
                                    CR0(ctx, R(0));
                                    if (!CR_BIT(ctx, 2)) {
                                        R(0) = gm_u8(R(28) + 840);
                                        cr_cmp_u(ctx, 0, R(0), 0x1u);
                                        if (CR_BIT(ctx, 2)) {
                                            LFS(1, R(28) + AC_POS_X);
                                            LFS(0, R(31) + AC_POS_X);
                                            cr_fcmp(ctx, 0, F(1), F(0));
                                            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                                            if (CR_BIT(ctx, 2)) skip_80A6EDF8 = 1;
                                        }
                                        if (!skip_80A6EDF8) {
                                            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                                            if (!CR_BIT(ctx, 2)) {
                                                return;
                                            }
                                            LFS(1, R(28) + AC_POS_X);
                                            LFS(0, R(31) + AC_POS_X);
                                            cr_fcmp(ctx, 0, F(1), F(0));
                                            if (!CR_BIT(ctx, 0)) {
                                                return;
                                            }
                                        }
                                        R(12) = gm_u32(R(28) + FB_VTABLE);
                                        R(3) = R(28);
                                        R(4) = MS_BSS_9018;
                                        R(12) = gm_u32(R(12) + 212);
                                        ctx->ctr = R(12);
                                        { ctx->lr = 0x80A6EE10u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

/* 0x80A6EE30: Normal_VsPlHitCheck (vtable + 0xF8) */
static void ms_Normal_VsPlHitCheck(GM_CTX) {
    I2_FN(0x80A6EE30u);
    gptr sp = gm_frame_sp;
    R(6) = 0;
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    BL(0x80A6EE64u, hle_usedForDeterminingStatePress_or_playerCollision);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(28);
        R(4) = R(29);
        R(5) = R(30);
        BL(0x80A6EE7Cu, hle_playerCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics);
    } else {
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
        BL(0x80A6EEBCu, hle_killWithSpecifiedState__5dEn_cFP13dStageActor_cP7Point2dP12dStateBase_cUi);
    }
}

/* 0x80A6EEE0: Normal_VsYoshiHitCheck (vtable + 0xFC) */
static void ms_Normal_VsYoshiHitCheck(GM_CTX) {
    I2_FN(0x80A6EEE0u);
    R(6) = 0;
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    BL(0x80A6EF14u, hle_usedForDeterminingStatePress_or_playerCollision);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(28);
        R(4) = R(29);
        R(5) = R(30);
        BL(0x80A6EF2Cu, yoshiCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics_80095C80);
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(28);
            R(4) = R(31);
            BL(0x80A6EF44u, fn_800A0FB0);
        }
    }
}

/* 0x80A6EF70: hitCallback_Ice (vtable + 0x134) */
static void ms_hitCallback_Ice(GM_CTX) {
    I2_FN(0x80A6EF70u);
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1168);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 840);
        R(5) = 0;
        R(6) = gm_u32(R(3) + 0);
        R(4) = 0x80B20000u;
        R(0) = R(0) ^ 0x1u;
        gm_set_u32(R(3) + 1472, R(6));
        R(4) = MS_BSS_9018;
        gm_set_u32(R(3) + 1476, R(5));
        gm_set_u32(R(3) + 1480, R(5));
        gm_set_u16(R(3) + 1492, R(5));
        gm_set_u8(R(3) + 840, R(0));
        R(12) = gm_u32(R(3) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A6EFD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u32(R(31) + 4);
        R(12) = gm_u32(R(3) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A6EFE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(4) = 0x80360000u;
        R(3) = R(30) + 916;
        R(0) = (uint32_t)(int8_t)R(0);
        gm_set_u32(R(30) + 1204, R(0));
        R(4) = D_80358004;
        R(12) = gm_u32(R(30) + 916);
        R(12) = gm_u32(R(12) + 48);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A6F010u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80A6F030: initializeState_DieFumi (vtable + 0x16C) */
static void ms_initializeState_DieFumi(GM_CTX) {
    I2_FN(0x80A6F030u);
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(1, MS_RO_3328);
    R(5) = 0;
    NV_R(31, R(3));
    LFS(2, MS_RO_3324);
    R(4) = 1;
    BL(0x80A6F060u, hle_fn_3_CACE0);
    R(3) = R(31);
    BL(0x80A6F068u, dieFumi_Begin__5dEn_cFv_800A1470);
}

/* 0x80A6F080: finalizeState_DieFumi (vtable + 0x174) */
static void ms_finalizeState_DieFumi(GM_CTX) {
    hle_fn_800A15F0(ctx, base); return;
}

/* 0x80A6F090: executeState_DieFumi (vtable + 0x170) */
static void ms_executeState_DieFumi(GM_CTX) {
    I2_FN(0x80A6F090u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x80A6F0B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A6F0C0u, dieFumi_Execute__5dEn_cFv_800A1600);
}

/* 0x80A6F0E0: initializeState_DieFall (vtable + 0x178) */
static void ms_initializeState_DieFall(GM_CTX) {
    I2_FN(0x80A6F0E0u);
    R(5) = 0x80AD0000u;
    R(4) = 0x80AD0000u;
    LFS(1, MS_RO_3328);
    R(5) = 0;
    NV_R(31, R(3));
    LFS(2, MS_RO_3324);
    R(4) = 1;
    BL(0x80A6F110u, hle_fn_3_CACE0);
    R(3) = R(31);
    BL(0x80A6F118u, hle_dieFall_Begin__5dEn_cFv);
}

/* 0x80A6F130: finalizeState_DieFall (vtable + 0x180) */
static void ms_finalizeState_DieFall(GM_CTX) {
    hle_dieFumi_End__5dEn_cFv(ctx, base); return;
}

/* 0x80A6F140: executeState_DieFall (vtable + 0x17C) */
static void ms_executeState_DieFall(GM_CTX) {
    I2_FN(0x80A6F140u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x80A6F168u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A6F170u, dieFall_Execute__5dEn_cFv_800A1830);
}

/* 0x80A6F190: initializeState_Walk (daEnMouse_c::StateID_Walk) */
static void ms_initializeState_Walk(GM_CTX) {
    I2_FN(0x80A6F190u);
    R(4) = 0;
    R(5) = 0;
    NV_R(31, MS_RO_3308);
    NV_R(30, R(3));
    LFS(1, MS_RO_3328);
    LFS(2, MS_RO_3324);
    BL(0x80A6F1C4u, hle_fn_3_CACE0);
    R(0) = gm_u8(R(30) + 840);
    R(3) = MS_RO_3400;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, R(3) + R(0));
    STFS(R(30) + AC_SPEED_X, 0);
}

/* 0x80A6F1F0: finalizeState_Walk (daEnMouse_c::StateID_Walk) */
static void ms_finalizeState_Walk(GM_CTX) {
}

/* 0x80A6F200: executeState_Walk (daEnMouse_c::StateID_Walk) */
static void ms_executeState_Walk(GM_CTX) {
    I2_FN(0x80A6F200u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, MS_BSS_8F40);
    NV_R(28, R(3));
    NV_R(30, gm_u32(R(3) + 0));
    R(3) = sp + 16;
    NV_R(29, gm_u32(D_80429D5C));
    R(4) = R(28) + 172;
    BL(0x80A6F248u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(29);
    R(5) = R(30);
    R(6) = sp + 16;
    R(4) = 487;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A6F264u, fn_80198870);
    R(12) = gm_u32(R(28) + 1352);
    R(3) = R(28) + 1352;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6F278u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(28);
    BL(0x80A6F280u, hle_HandleYSpeed);
    R(3) = R(28);
    BL(0x80A6F288u, hle_doSpriteMovement);
    R(0) = gm_u8(R(28) + 840);
    R(3) = 0x80AD0000u;
    LFS(31, R(28) + AC_POS_X);
    LFS(0, MS_RO_3408);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(3) = R(28) + R(0);
    R(0) = (uint32_t)gm_s16(R(3) + 1488);
    cr_fcmp(ctx, 0, F(31), F(0));
    gm_set_u16(R(28) + AC_ANGLE_Y, R(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        STFS(R(28) + AC_POS_X, 0);
        NV_R(29, 1);
    } else {
        NV_R(29, 0);
    }
    R(3) = R(28);
    BL(0x80A6F2CCu, hle_fn_80096F60);
    R(3) = R(28) + 492;
    BL(0x80A6F2D4u, isFoot__5dBc_cFv_80070CB0);
    NV_R(30, R(3));
    R(3) = R(28);
    R(4) = R(30);
    BL(0x80A6F2E4u, hle_fn_3_CAD80);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u16(R(28) + 1492);
        R(4) = 0x80AD0000u;
        LFS(0, MS_RO_3390);
        cr_cmp_u(ctx, 0, R(3), 0xFFFFu);
        STFS(R(28) + AC_SPEED_Y, 0);
        if (CR_BIT(ctx, 0)) {
            R(0) = R(3) + 1;
            gm_set_u16(R(28) + 1492, R(0));
        }
    }
    R(4) = gm_u32(R(28) + 628);
    R(3) = R(28) + 492;
    BL(0x80A6F318u, checkHead__5dBc_cFUl_8006EF40);
    R(3) = R(28);
    BL(0x80A6F320u, hle_fn_80097050);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if (!CR_BIT(ctx, 2)) {
        STFS(R(28) + AC_POS_X, 31);
    }
    R(3) = R(28);
    BL(0x80A6F334u, hle_fn_3_CB110);
    R(3) = R(28);
    BL(0x80A6F33Cu, hle_fn_3_CB240);
    R(3) = R(28);
    R(4) = sp + 8;
    BL(0x80A6F348u, hle_fn_3_CB190);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u8(R(28) + 840);
        R(0) = gm_u32(sp + 8);
        cr_cmp_u(ctx, 0, R(3), R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(28) + FB_VTABLE);
            R(3) = R(28);
            R(4) = MS_BSS_90D8;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A6F378u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(12) = gm_u32(R(28) + FB_VTABLE);
            R(3) = R(28);
            R(4) = MS_BSS_9098;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A6F394u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    } else {
        R(4) = gm_u8(R(28) + 840);
        R(3) = R(28);
        BL(0x80A6F3A4u, hle_fn_3_CB340);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(28) + FB_VTABLE);
            R(3) = R(28);
            R(4) = MS_BSS_9018;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A6F3C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A6F3F0: initializeState_Turn (daEnMouse_c::StateID_Turn) */
static void ms_initializeState_Turn(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(4) = 0x80AD0000u;
    LFS(0, MS_RO_3390);
    R(0) = R(0) ^ 0x1u;
    STFS(R(3) + AC_SPEED_X, 0);
    gm_set_u8(R(3) + 840, R(0));
}

/* 0x80A6F410: finalizeState_Turn (daEnMouse_c::StateID_Turn) */
static void ms_finalizeState_Turn(GM_CTX) {
}

/* 0x80A6F420: executeState_Turn (daEnMouse_c::StateID_Turn) */
static void ms_executeState_Turn(GM_CTX) {
    I2_FN(0x80A6F420u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x80A6F458u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x80A6F460u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x80A6F468u, hle_doSpriteMovement);
    R(3) = 0x80AD0000u;
    LFS(31, R(29) + AC_POS_X);
    LFS(0, MS_RO_3408);
    cr_fcmp(ctx, 0, F(31), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        STFS(R(29) + AC_POS_X, 0);
        NV_R(31, 1);
    } else {
        NV_R(31, 0);
    }
    R(3) = R(29);
    BL(0x80A6F498u, hle_fn_80096F60);
    R(3) = R(29) + 492;
    BL(0x80A6F4A0u, isFoot__5dBc_cFv_80070CB0);
    NV_R(30, R(3));
    R(3) = R(29);
    R(4) = R(30);
    BL(0x80A6F4B0u, hle_fn_3_CAD80);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(0, MS_RO_3390);
        STFS(R(29) + AC_SPEED_Y, 0);
    }
    R(4) = gm_u32(R(29) + 628);
    R(3) = R(29) + 492;
    BL(0x80A6F4D0u, checkHead__5dBc_cFUl_8006EF40);
    R(3) = R(29);
    BL(0x80A6F4D8u, hle_fn_80097050);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if (!CR_BIT(ctx, 2)) {
        STFS(R(29) + AC_POS_X, 31);
    }
    R(3) = R(29);
    BL(0x80A6F4ECu, hle_fn_3_CB110);
    R(3) = R(29);
    BL(0x80A6F4F4u, hle_fn_3_CB240);
    R(3) = R(29);
    R(4) = sp + 8;
    BL(0x80A6F500u, hle_fn_3_CB190);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u8(R(29) + 840);
        R(0) = gm_u32(sp + 8);
        cr_cmp_u(ctx, 0, R(3), R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(3) ^ 0x1u;
            gm_set_u8(R(29) + 840, R(0));
        }
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 212);
        R(4) = MS_BSS_90D8;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A6F53Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(0) = gm_u8(R(29) + 840);
        R(3) = R(29) + 258;
        R(5) = 1024;
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(4) = R(29) + R(0);
        R(4) = (uint32_t)gm_s16(R(4) + 1488);
        BL(0x80A6F55Cu, hle_SmoothRotation__FPsss);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 212);
            R(4) = MS_BSS_8FD8;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A6F580u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A6F5B0: initializeState_Slave (daEnMouse_c::StateID_Slave) */
static void ms_initializeState_Slave(GM_CTX) {
    R(4) = 0x80AD0000u;
    LFS(0, MS_RO_3390);
    STFS(R(3) + AC_SPEED_X, 0);
}

/* 0x80A6F5C0: finalizeState_Slave (daEnMouse_c::StateID_Slave) */
static void ms_finalizeState_Slave(GM_CTX) {
}

/* 0x80A6F5D0: executeState_Slave (daEnMouse_c::StateID_Slave) */
static void ms_executeState_Slave(GM_CTX) {
    I2_FN(0x80A6F5D0u);
    gptr sp = gm_frame_sp;
    int skip_80A6F6C4 = 0;
    int skip_80A6F730 = 0;
    NV_R(28, 0x80B20000u);
    NV_R(29, 0x80AD0000u);
    NV_R(31, R(3));
    R(4) = sp + 8;
    NV_R(28, MS_BSS_8F40);
    NV_R(29, MS_RO_3308);
    BL(0x80A6F608u, hle_fn_3_CB190);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(31) + 1472);
        BL(0x80A6F64Cu, hle_fn_3_CAF10);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (CR_BIT(ctx, 2)) {
            R(11) = sp + 64;
            return;
        }
        { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A6F668u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = MS_BSS_8FD8;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A6F67Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) skip_80A6F6C4 = 1;
        if (!skip_80A6F6C4) {
            R(3) = 0x80430000u;
            NV_R(28, gm_u32(R(31) + 0));
            NV_R(27, gm_u32(D_80429D5C));
            R(3) = sp + 24;
            R(4) = R(31) + 172;
            BL(0x80A6F6A4u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(27);
            R(5) = R(28);
            R(6) = sp + 24;
            R(4) = 487;
            R(7) = 0;
            R(8) = 0;
            BL(0x80A6F6C0u, fn_80198870);
            skip_80A6F730 = 1;
        }
    }
    if (!skip_80A6F6C4 && !skip_80A6F730) {
        R(3) = gm_u8(R(31) + 840);
        R(0) = gm_u32(sp + 8);
        cr_cmp_u(ctx, 0, R(3), R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = R(3) ^ 0x1u;
            gm_set_u8(R(31) + 840, R(0));
        }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(4) = R(28) + 408;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A6F640u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(11) = sp + 64;
        return;
    }
    if (!skip_80A6F730) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A6F6D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(28) + 344;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A6F6ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = 0x80430000u;
            NV_R(27, gm_u32(R(31) + 0));
            NV_R(28, gm_u32(D_80429D5C));
            R(3) = sp + 16;
            R(4) = R(31) + 172;
            BL(0x80A6F714u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
            R(3) = R(28);
            R(5) = R(27);
            R(6) = sp + 16;
            R(4) = 488;
            R(7) = 0;
            R(8) = 0;
            BL(0x80A6F730u, fn_80198870);
        }
    }
    R(4) = gm_u8(R(30) + 1495);
    R(0) = gm_u8(R(31) + 1495);
    cr_cmp_u(ctx, 0, R(0), R(4));
    if (!CR_BIT(ctx, 2)) {
        LFS(1, MS_RO_3328);
        R(3) = R(31);
        LFS(2, MS_RO_3324);
        R(5) = 0;
        BL(0x80A6F754u, hle_fn_3_CACE0);
    }
    R(12) = gm_u32(R(31) + 1352);
    R(3) = R(31) + 1352;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6F768u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(30) + 840);
    R(3) = R(31);
    gm_set_u8(R(31) + 840, R(0));
    BL(0x80A6F778u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A6F780u, hle_doSpriteMovement);
    LFS(31, R(31) + AC_POS_X);
    LFS(0, MS_RO_3408);
    cr_fcmp(ctx, 0, F(31), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        STFS(R(31) + AC_POS_X, 0);
        NV_R(27, 1);
    } else {
        NV_R(27, 0);
    }
    R(3) = R(31);
    BL(0x80A6F7ACu, hle_fn_80096F60);
    R(3) = R(31) + 492;
    BL(0x80A6F7B4u, isFoot__5dBc_cFv_80070CB0);
    NV_R(28, R(3));
    R(3) = R(31);
    R(4) = R(28);
    BL(0x80A6F7C4u, hle_fn_3_CAD80);
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, MS_RO_3390);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(4) = gm_u32(R(31) + 628);
    R(3) = R(31) + 492;
    BL(0x80A6F7E0u, checkHead__5dBc_cFUl_8006EF40);
    R(3) = R(31);
    BL(0x80A6F7E8u, hle_fn_80097050);
    R(0) = gm_u8(R(31) + 840);
    R(3) = 21;
    R(4) = gm_u32(R(31) + 628);
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
    R(0) = R(4) &R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u8(R(31) + 1494, R(0));
    } else {
        R(0) = 0;
        gm_set_u8(R(31) + 1494, R(0));
    }
    cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
    if (!CR_BIT(ctx, 2)) {
        STFS(R(31) + AC_POS_X, 31);
    }
    R(0) = gm_u8(R(31) + 840);
    R(3) = R(31) + 258;
    R(5) = 1024;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(4) = R(31) + R(0);
    R(4) = (uint32_t)gm_s16(R(4) + 1488);
    BL(0x80A6F83Cu, hle_SmoothRotation__FPsss);
    R(11) = sp + 64;
}

/* 0x80A6F860: initializeState_PanicRun (daEnMouse_c::StateID_PanicRun) */
static void ms_initializeState_PanicRun(GM_CTX) {
    I2_FN(0x80A6F860u);
    R(4) = 1;
    R(5) = 0;
    NV_R(31, MS_RO_3308);
    NV_R(30, R(3));
    LFS(1, MS_RO_3328);
    LFS(2, MS_RO_3324);
    BL(0x80A6F894u, hle_fn_3_CACE0);
    R(0) = gm_u8(R(30) + 840);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, MS_RO_3378);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        STFS(R(30) + AC_SPEED_X, 0);
    } else {
        LFS(0, MS_RO_3378);
        STFS(R(30) + AC_SPEED_X, 0);
    }
}

/* 0x80A6F8D0: finalizeState_PanicRun (daEnMouse_c::StateID_PanicRun) */
static void ms_finalizeState_PanicRun(GM_CTX) {
}

/* 0x80A6F8E0: executeState_PanicRun (daEnMouse_c::StateID_PanicRun) */
static void ms_executeState_PanicRun(GM_CTX) {
    I2_FN(0x80A6F8E0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(29, R(3));
    NV_R(31, gm_u32(R(3) + 0));
    R(3) = sp + 16;
    NV_R(30, gm_u32(D_80429D5C));
    R(4) = R(29) + 172;
    BL(0x80A6F91Cu, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(30);
    R(5) = R(31);
    R(6) = sp + 16;
    R(4) = 488;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A6F938u, fn_80198870);
    R(12) = gm_u32(R(29) + 1352);
    R(3) = R(29) + 1352;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A6F94Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x80A6F954u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x80A6F95Cu, hle_doSpriteMovement);
    R(0) = gm_u8(R(29) + 840);
    R(3) = 0x80AD0000u;
    LFS(31, R(29) + AC_POS_X);
    LFS(0, MS_RO_3408);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(3) = R(29) + R(0);
    R(0) = (uint32_t)gm_s16(R(3) + 1488);
    cr_fcmp(ctx, 0, F(31), F(0));
    gm_set_u16(R(29) + AC_ANGLE_Y, R(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        STFS(R(29) + AC_POS_X, 0);
        NV_R(30, 1);
    } else {
        NV_R(30, 0);
    }
    R(3) = R(29);
    BL(0x80A6F9A0u, hle_fn_80096F60);
    R(3) = R(29) + 492;
    BL(0x80A6F9A8u, isFoot__5dBc_cFv_80070CB0);
    NV_R(31, R(3));
    R(3) = R(29);
    R(4) = R(31);
    BL(0x80A6F9B8u, hle_fn_3_CAD80);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(0, MS_RO_3390);
        STFS(R(29) + AC_SPEED_Y, 0);
    }
    R(4) = gm_u32(R(29) + 628);
    R(3) = R(29) + 492;
    BL(0x80A6F9D8u, checkHead__5dBc_cFUl_8006EF40);
    R(3) = R(29);
    BL(0x80A6F9E0u, hle_fn_80097050);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if (!CR_BIT(ctx, 2)) {
        STFS(R(29) + AC_POS_X, 31);
    }
    R(3) = R(29);
    BL(0x80A6F9F4u, hle_fn_3_CB240);
    R(3) = R(29);
    R(4) = sp + 8;
    BL(0x80A6FA00u, hle_fn_3_CB190);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u8(R(29) + 840);
        R(0) = gm_u32(sp + 8);
        cr_cmp_u(ctx, 0, R(3), R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 212);
            R(4) = MS_BSS_90D8;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A6FA34u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    } else {
        R(4) = gm_u8(R(29) + 840);
        R(3) = R(29);
        BL(0x80A6FA44u, hle_fn_3_CB340);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 212);
            R(4) = MS_BSS_90D8;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A6FA68u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A6FA90: initializeState_PanicTurn (daEnMouse_c::StateID_PanicTurn) */
static void ms_initializeState_PanicTurn(GM_CTX) {
    I2_FN(0x80A6FA90u);
    R(4) = 1;
    R(5) = 0;
    NV_R(31, MS_RO_3308);
    NV_R(30, R(3));
    LFS(1, MS_RO_3328);
    LFS(2, MS_RO_3324);
    BL(0x80A6FAC4u, hle_fn_3_CACE0);
    R(0) = gm_u8(R(30) + 840);
    LFS(0, MS_RO_3390);
    R(0) = R(0) ^ 0x1u;
    STFS(R(30) + AC_SPEED_X, 0);
    gm_set_u8(R(30) + 840, R(0));
}

/* 0x80A6FAF0: finalizeState_PanicTurn (daEnMouse_c::StateID_PanicTurn) */
static void ms_finalizeState_PanicTurn(GM_CTX) {
}

/* 0x80A6FB00: executeState_PanicTurn (daEnMouse_c::StateID_PanicTurn) */
static void ms_executeState_PanicTurn(GM_CTX) {
    I2_FN(0x80A6FB00u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x80A6FB38u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29);
    BL(0x80A6FB40u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x80A6FB48u, hle_doSpriteMovement);
    R(3) = 0x80AD0000u;
    LFS(31, R(29) + AC_POS_X);
    LFS(0, MS_RO_3408);
    cr_fcmp(ctx, 0, F(31), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        STFS(R(29) + AC_POS_X, 0);
        NV_R(31, 1);
    } else {
        NV_R(31, 0);
    }
    R(3) = R(29);
    BL(0x80A6FB78u, hle_fn_80096F60);
    R(3) = R(29) + 492;
    BL(0x80A6FB80u, isFoot__5dBc_cFv_80070CB0);
    NV_R(30, R(3));
    R(3) = R(29);
    R(4) = R(30);
    BL(0x80A6FB90u, hle_fn_3_CAD80);
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(0, MS_RO_3390);
        STFS(R(29) + AC_SPEED_Y, 0);
    }
    R(4) = gm_u32(R(29) + 628);
    R(3) = R(29) + 492;
    BL(0x80A6FBB0u, checkHead__5dBc_cFUl_8006EF40);
    R(3) = R(29);
    BL(0x80A6FBB8u, hle_fn_80097050);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if (!CR_BIT(ctx, 2)) {
        STFS(R(29) + AC_POS_X, 31);
    }
    R(3) = R(29);
    BL(0x80A6FBCCu, hle_fn_3_CB240);
    R(3) = R(29);
    R(4) = sp + 8;
    BL(0x80A6FBD8u, hle_fn_3_CB190);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u8(R(29) + 840);
        R(0) = gm_u32(sp + 8);
        cr_cmp_u(ctx, 0, R(3), R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(29) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 212);
            R(4) = MS_BSS_90D8;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A6FC0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(0) = gm_u8(R(29) + 840);
    R(3) = R(29) + 258;
    R(5) = 1024;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(4) = R(29) + R(0);
    R(4) = (uint32_t)gm_s16(R(4) + 1488);
    BL(0x80A6FC28u, hle_SmoothRotation__FPsss);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 212);
        R(4) = MS_BSS_9098;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A6FC4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A6FC70: dtor (vtable + 0x48) */
static void ms_dtor(GM_CTX) {
    I2_FN(0x80A6FC70u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x588u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A6FCA4u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1352;
        R(4) = -1;
        BL(0x80A6FCB0u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1320;
        R(4) = -1;
        BL(0x80A6FCBCu, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80A6FCC8u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A6FCD8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80A6FD00: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, mouse_static_init_6fd00: static initialiser of daEnMouse_c: the virtual states DieFumi 0x80B18F58 and DieFall 0x80B18F98 on dEn_c's, then its state objects Walk 0x80B18FD8, Turn 0x80B19018, Slave 0x80B19058, PanicRun 0x80B19098, PanicTurn 0x80B190D8, each named (0x80AFD394..) and registered for destruction) */
static void ms_staticInit(GM_CTX) {
    I2_FN(0x80A6FD00u);
    gptr sp = gm_frame_sp;
    NV_R(27, 0x80B00000u);
    NV_R(28, 0x80B20000u);
    NV_R(27, MS_PROFILE);
    R(6) = MS_RO_3308;
    NV_R(28, MS_BSS_8F40);
    R(5) = MS_DATA_D298;
    R(4) = MS_DATA_D2A4;
    R(3) = MS_DATA_D2B0;
    LFS(2, MS_RO_340C);
    R(11) = gm_u32(MS_DATA_D298);
    R(12) = MS_BSS_8F40;
    LFS(1, MS_RO_33CC);
    NV_R(29, MS_STR_DIEFUMI);
    LFS(0, MS_RO_3410);
    R(10) = gm_u32(MS_DATA_D29C);
    R(9) = gm_u32(MS_DATA_D2A0);
    R(8) = gm_u32(MS_DATA_D2A4);
    R(7) = gm_u32(MS_DATA_D2A8);
    R(6) = gm_u32(MS_DATA_D2AC);
    R(5) = gm_u32(MS_DATA_D2B0);
    R(4) = gm_u32(MS_DATA_D2B4);
    R(0) = gm_u32(MS_DATA_D2B8);
    STFS(MS_BSS_8F40, 2);
    STFS(MS_BSS_8F44, 1);
    STFS(MS_BSS_8F48, 0);
    gm_set_u32(sp + 224, R(11));
    gm_set_u32(sp + 228, R(10));
    gm_set_u32(sp + 232, R(9));
    gm_set_u32(sp + 236, R(8));
    gm_set_u32(sp + 240, R(7));
    gm_set_u32(sp + 244, R(6));
    gm_set_u32(sp + 248, R(5));
    gm_set_u32(sp + 252, R(4));
    gm_set_u32(sp + 256, R(0));
    BL(0x80A6FDA4u, hle_fn_3_CD5C0);
    NV_R(26, R(3));
    R(4) = R(29);
    R(3) = MS_BSS_8F58;
    BL(0x80A6FDB4u, hle___ct__12dStateBase_cFPCc);
    R(3) = MS_BSS_8F58;
    NV_R(25, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    NV_R(30, 0x80B00000u);
    R(11) = gm_u32(sp + 256);
    NV_R(30, MS_DATA_D468);
    R(10) = gm_u32(sp + 236);
    NV_R(29, 0x80B00000u);
    R(9) = gm_u32(sp + 240);
    NV_R(31, 0x80A70000u);
    R(8) = gm_u32(sp + 244);
    NV_R(29, MS_DATA_D49C);
    R(7) = gm_u32(sp + 224);
    R(4) = D_80A70320;
    R(6) = gm_u32(sp + 228);
    R(5) = MS_BSS_8F4C;
    R(0) = gm_u32(sp + 232);
    gm_set_u32(MS_BSS_8F64, R(25));
    gm_set_u32(MS_BSS_8F68, R(12));
    gm_set_u32(MS_BSS_8F6C, R(11));
    gm_set_u32(MS_BSS_8F70, R(10));
    gm_set_u32(MS_BSS_8F74, R(9));
    gm_set_u32(MS_BSS_8F78, R(8));
    gm_set_u32(MS_BSS_8F7C, R(7));
    gm_set_u32(MS_BSS_8F80, R(6));
    gm_set_u32(MS_BSS_8F84, R(0));
    gm_set_u32(MS_BSS_8F58, R(30));
    gm_set_u32(MS_BSS_8F88, R(26));
    BL(0x80A6FE28u, __register_global_object_809A2E40);
    R(5) = MS_DATA_D2BC;
    R(4) = MS_DATA_D2C8;
    R(3) = MS_DATA_D2D4;
    R(11) = gm_u32(MS_DATA_D2BC);
    R(10) = gm_u32(MS_DATA_D2C0);
    NV_R(26, MS_STR_DIEFALL);
    R(9) = gm_u32(MS_DATA_D2C4);
    R(8) = gm_u32(MS_DATA_D2C8);
    R(7) = gm_u32(MS_DATA_D2CC);
    R(6) = gm_u32(MS_DATA_D2D0);
    R(5) = gm_u32(MS_DATA_D2D4);
    R(4) = gm_u32(MS_DATA_D2D8);
    R(0) = gm_u32(MS_DATA_D2DC);
    gm_set_u32(sp + 188, R(11));
    gm_set_u32(sp + 192, R(10));
    gm_set_u32(sp + 196, R(9));
    gm_set_u32(sp + 200, R(8));
    gm_set_u32(sp + 204, R(7));
    gm_set_u32(sp + 208, R(6));
    gm_set_u32(sp + 212, R(5));
    gm_set_u32(sp + 216, R(4));
    gm_set_u32(sp + 220, R(0));
    BL(0x80A6FE84u, hle_fn_3_CD5B0);
    NV_R(25, R(3));
    R(4) = R(26);
    R(3) = MS_BSS_8F98;
    BL(0x80A6FE94u, hle___ct__12dStateBase_cFPCc);
    R(3) = MS_BSS_8F98;
    NV_R(26, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = D_80A70320;
    R(11) = gm_u32(sp + 220);
    R(5) = MS_BSS_8F8C;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(MS_BSS_8FA4, R(26));
    gm_set_u32(MS_BSS_8FA8, R(12));
    gm_set_u32(MS_BSS_8FAC, R(11));
    gm_set_u32(MS_BSS_8FB0, R(10));
    gm_set_u32(MS_BSS_8FB4, R(9));
    gm_set_u32(MS_BSS_8FB8, R(8));
    gm_set_u32(MS_BSS_8FBC, R(7));
    gm_set_u32(MS_BSS_8FC0, R(6));
    gm_set_u32(MS_BSS_8FC4, R(0));
    gm_set_u32(MS_BSS_8F98, R(30));
    gm_set_u32(MS_BSS_8FC8, R(25));
    BL(0x80A6FEF4u, __register_global_object_809A2E40);
    R(3) = MS_PTMF;
    R(6) = MS_PTMF + 12;
    R(5) = MS_PTMF + 24;
    NV_R(26, gm_u32(MS_PTMF));
    R(12) = gm_u32(MS_PTMF + 4);
    R(4) = MS_STR_WALK;
    R(11) = gm_u32(MS_PTMF + 8);
    R(3) = MS_BSS_8FD8;
    R(10) = gm_u32(MS_PTMF + 12);
    R(9) = gm_u32(MS_PTMF + 16);
    R(8) = gm_u32(MS_PTMF + 20);
    R(7) = gm_u32(MS_PTMF + 24);
    R(6) = gm_u32(MS_PTMF + 28);
    R(0) = gm_u32(MS_PTMF + 32);
    gm_set_u32(sp + 152, R(26));
    gm_set_u32(sp + 156, R(12));
    gm_set_u32(sp + 160, R(11));
    gm_set_u32(sp + 164, R(10));
    gm_set_u32(sp + 168, R(9));
    gm_set_u32(sp + 172, R(8));
    gm_set_u32(sp + 176, R(7));
    gm_set_u32(sp + 180, R(6));
    gm_set_u32(sp + 184, R(0));
    BL(0x80A6FF54u, hle___ct__12dStateBase_cFPCc);
    R(3) = MS_BSS_8FD8;
    NV_R(26, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    NV_R(31, 0x80A70000u);
    R(11) = gm_u32(sp + 184);
    R(4) = D_80A702C0;
    R(10) = gm_u32(sp + 164);
    R(5) = MS_BSS_8FCC;
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(MS_BSS_8FD8, R(29));
    gm_set_u32(MS_BSS_8FE4, R(26));
    gm_set_u32(MS_BSS_8FE8, R(12));
    gm_set_u32(MS_BSS_8FEC, R(11));
    gm_set_u32(MS_BSS_8FF0, R(10));
    gm_set_u32(MS_BSS_8FF4, R(9));
    gm_set_u32(MS_BSS_8FF8, R(8));
    gm_set_u32(MS_BSS_8FFC, R(7));
    gm_set_u32(MS_BSS_9000, R(6));
    gm_set_u32(MS_BSS_9004, R(0));
    BL(0x80A6FFB4u, __register_global_object_809A2E40);
    R(3) = MS_PTMF + 36;
    R(6) = MS_PTMF + 48;
    R(5) = MS_PTMF + 60;
    NV_R(26, gm_u32(MS_PTMF + 36));
    R(12) = gm_u32(MS_PTMF + 40);
    R(4) = MS_STR_TURN;
    R(11) = gm_u32(MS_PTMF + 44);
    R(3) = MS_BSS_9018;
    R(10) = gm_u32(MS_PTMF + 48);
    R(9) = gm_u32(MS_PTMF + 52);
    R(8) = gm_u32(MS_PTMF + 56);
    R(7) = gm_u32(MS_PTMF + 60);
    R(6) = gm_u32(MS_PTMF + 64);
    R(0) = gm_u32(MS_PTMF + 68);
    gm_set_u32(sp + 116, R(26));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80A70014u, hle___ct__12dStateBase_cFPCc);
    R(3) = MS_BSS_9018;
    NV_R(26, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = D_80A702C0;
    R(11) = gm_u32(sp + 148);
    R(5) = MS_BSS_9008;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(MS_BSS_9018, R(29));
    gm_set_u32(MS_BSS_9024, R(26));
    gm_set_u32(MS_BSS_9028, R(12));
    gm_set_u32(MS_BSS_902C, R(11));
    gm_set_u32(MS_BSS_9030, R(10));
    gm_set_u32(MS_BSS_9034, R(9));
    gm_set_u32(MS_BSS_9038, R(8));
    gm_set_u32(MS_BSS_903C, R(7));
    gm_set_u32(MS_BSS_9040, R(6));
    gm_set_u32(MS_BSS_9044, R(0));
    BL(0x80A70070u, __register_global_object_809A2E40);
    R(3) = MS_PTMF + 72;
    R(6) = MS_PTMF + 84;
    R(5) = MS_PTMF + 96;
    NV_R(26, gm_u32(MS_PTMF + 72));
    R(12) = gm_u32(MS_PTMF + 76);
    R(4) = MS_STR_SLAVE;
    R(11) = gm_u32(MS_PTMF + 80);
    R(3) = MS_BSS_9058;
    R(10) = gm_u32(MS_PTMF + 84);
    R(9) = gm_u32(MS_PTMF + 88);
    R(8) = gm_u32(MS_PTMF + 92);
    R(7) = gm_u32(MS_PTMF + 96);
    R(6) = gm_u32(MS_PTMF + 100);
    R(0) = gm_u32(MS_PTMF + 104);
    gm_set_u32(sp + 80, R(26));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A700D0u, hle___ct__12dStateBase_cFPCc);
    R(3) = MS_BSS_9058;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = D_80A702C0;
    R(11) = gm_u32(sp + 112);
    R(5) = MS_BSS_9048;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(MS_BSS_9058, R(29));
    gm_set_u32(MS_BSS_9064, R(26));
    gm_set_u32(MS_BSS_9068, R(12));
    gm_set_u32(MS_BSS_906C, R(11));
    gm_set_u32(MS_BSS_9070, R(10));
    gm_set_u32(MS_BSS_9074, R(9));
    gm_set_u32(MS_BSS_9078, R(8));
    gm_set_u32(MS_BSS_907C, R(7));
    gm_set_u32(MS_BSS_9080, R(6));
    gm_set_u32(MS_BSS_9084, R(0));
    BL(0x80A7012Cu, __register_global_object_809A2E40);
    R(3) = MS_PTMF + 108;
    R(6) = MS_PTMF + 120;
    R(5) = MS_PTMF + 132;
    NV_R(26, gm_u32(MS_PTMF + 108));
    R(12) = gm_u32(MS_PTMF + 112);
    R(4) = MS_STR_PANICRUN;
    R(11) = gm_u32(MS_PTMF + 116);
    R(3) = MS_BSS_9098;
    R(10) = gm_u32(MS_PTMF + 120);
    R(9) = gm_u32(MS_PTMF + 124);
    R(8) = gm_u32(MS_PTMF + 128);
    R(7) = gm_u32(MS_PTMF + 132);
    R(6) = gm_u32(MS_PTMF + 136);
    R(0) = gm_u32(MS_PTMF + 140);
    gm_set_u32(sp + 44, R(26));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A7018Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = MS_BSS_9098;
    NV_R(26, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80A702C0;
    R(11) = gm_u32(sp + 76);
    R(5) = MS_BSS_9088;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(MS_BSS_9098, R(29));
    gm_set_u32(MS_BSS_90A4, R(26));
    gm_set_u32(MS_BSS_90A8, R(12));
    gm_set_u32(MS_BSS_90AC, R(11));
    gm_set_u32(MS_BSS_90B0, R(10));
    gm_set_u32(MS_BSS_90B4, R(9));
    gm_set_u32(MS_BSS_90B8, R(8));
    gm_set_u32(MS_BSS_90BC, R(7));
    gm_set_u32(MS_BSS_90C0, R(6));
    gm_set_u32(MS_BSS_90C4, R(0));
    BL(0x80A701E8u, __register_global_object_809A2E40);
    R(3) = MS_PTMF + 144;
    R(6) = MS_PTMF + 156;
    R(5) = MS_PTMF + 168;
    NV_R(26, gm_u32(MS_PTMF + 144));
    R(12) = gm_u32(MS_PTMF + 148);
    R(4) = MS_STR_PANICTURN;
    R(11) = gm_u32(MS_PTMF + 152);
    R(3) = MS_BSS_90D8;
    R(10) = gm_u32(MS_PTMF + 156);
    R(9) = gm_u32(MS_PTMF + 160);
    R(8) = gm_u32(MS_PTMF + 164);
    R(7) = gm_u32(MS_PTMF + 168);
    R(6) = gm_u32(MS_PTMF + 172);
    R(0) = gm_u32(MS_PTMF + 176);
    gm_set_u32(sp + 8, R(26));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A70248u, hle___ct__12dStateBase_cFPCc);
    R(3) = MS_BSS_90D8;
    NV_R(26, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = D_80A702C0;
    R(11) = gm_u32(sp + 40);
    R(5) = MS_BSS_90C8;
    R(10) = gm_u32(sp + 20);
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(MS_BSS_90D8, R(29));
    gm_set_u32(MS_BSS_90E4, R(26));
    gm_set_u32(MS_BSS_90E8, R(12));
    gm_set_u32(MS_BSS_90EC, R(11));
    gm_set_u32(MS_BSS_90F0, R(10));
    gm_set_u32(MS_BSS_90F4, R(9));
    gm_set_u32(MS_BSS_90F8, R(8));
    gm_set_u32(MS_BSS_90FC, R(7));
    gm_set_u32(MS_BSS_9100, R(6));
    gm_set_u32(MS_BSS_9104, R(0));
    BL(0x80A702A4u, __register_global_object_809A2E40);
    R(11) = sp + 304;
}

/* 0x80A70380: a state's base StateID (sFStateVirtualID_c: returns StateID_DieFall__5dEn_c, 0x80357BF4) - (gm_en_enemies.c, mouse_base_state_diefall_70380: returns dEn_c::StateID_DieFall 0x80357BF4) */
static void ms_superID_DieFall(GM_CTX) {
    R(3) = D_80357BF4;
}

/* 0x80A70390: a state's base StateID (sFStateVirtualID_c: returns StateID_DieFumi__5dEn_c, 0x80357BB4) - (gm_en_enemies.c, mouse_base_state_diefumi_70390: returns dEn_c::StateID_DieFumi 0x80357BB4) */
static void ms_superID_DieFumi(GM_CTX) {
    R(3) = D_80357BB4;
}

/* ================================================================== daEnNetNokoLR_c (nnl, linked 0x80A70680-0x80A7121F) */

/* 0x80A70680: the profile's build (EN_NET_NOKONOKO_LR): new daEnNetNokoLR_c, its constructor inlined */
static void nnl_build(GM_CTX) {
    I2_FN(0x80A70680u);
    R(3) = 1544;
    BL(0x80A706A0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A706B0u, hle___ct__5dEn_cFv);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1316, R(31));
        R(4) = 0x80300000u;
        R(3) = R(30) + 1320;
        R(4) = D_8030533C;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80A706CCu, __ct__16dHeapAllocator_cFv_80069020);
        gm_set_u32(R(30) + 1348, R(31));
        R(3) = R(30) + 1352;
        BL(0x80A706D8u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1416);
        R(3) = R(29);
        BL(0x80A706E4u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = 0x80AD0000u;
        R(4) = 0x80330000u;
        R(3) = NNL_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(3));
        R(4) = D_803295D8;
        gm_set_u32(R(30) + 1472, R(31));
        R(3) = R(30) + 1488;
        gm_set_u32(R(30) + 1476, R(4));
        gm_set_u32(R(30) + 1480, R(31));
        gm_set_u32(R(30) + 1484, R(31));
        BL(0x80A70710u, hle___ct__12mAllocator_cFv);
        R(4) = 0x80330000u;
        R(3) = 0x80B00000u;
        R(4) = D_80329548;
        gm_set_u32(R(30) + 1476, R(4));
        R(3) = NNL_VTABLE;
        gm_set_u32(R(30) + 1516, R(31));
        gm_set_u32(R(30) + FB_VTABLE, R(3));
    }
    R(3) = R(30);
}

/* 0x80A70750: vf2A0 (vtable + 0x2A0) (past dEn_c's slots: the class's own) */
static void nnl_vf2A0(GM_CTX) {
    I2_FN(0x80A70750u);
    R(4) = R(3) + 172;
    NV_R(31, R(3));
    BL(0x80A7076Cu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(4) = 0x80AD0000u;
    gm_set_u8(R(31) + 840, R(3));
    LFS(1, NNL_RO_3428);
    gm_set_u8(R(31) + 1528, R(3));
    R(3) = R(31);
    BL(0x80A70784u, hle_fn_3_CDA10);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(4) = 0x80B20000u;
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = NNL_BSS_9140;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A707A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A707C0: vf2A4 (vtable + 0x2A4) (past dEn_c's slots: the class's own) */
static void nnl_vf2A4(GM_CTX) {
}

/* 0x80A707D0: vf2A8 (vtable + 0x2A8) (past dEn_c's slots: the class's own) */
static void nnl_vf2A8(GM_CTX) {
}

/* 0x80A707E0: (by use) calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setCurrentFrame__Q23m3d6fanm_cFf */
static void nnl_f07E0(GM_CTX) {
    I2_FN(0x80A707E0u);
    gptr sp = gm_frame_sp;
    R(4) = NNL_DATA_D4DC;
    FU(31) = FU(1);
    NV_R(31, R(3));
    R(3) = R(3) + 1348;
    BL(0x80A70810u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(6) = NNL_RO_3430;
    R(3) = R(31) + 1416;
    R(0) = gm_u8(R(31) + 840);
    R(4) = R(31) + 1352;
    R(5) = sp + 8;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(6) = gm_u32(R(6) + R(0));
    BL(0x80A70838u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    R(4) = 0x80AD0000u;
    R(3) = R(31) + 1352;
    LFS(1, NNL_RO_3438);
    R(4) = R(31) + 1416;
    BL(0x80A7084Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    FU(1) = FU(31);
    R(3) = R(31) + 1416;
    BL(0x80A70858u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
}

/* 0x80A70880: CreateIceActors (vtable + 0x22C) (dEn_c's slot: CreateIceActors) */
static void nnl_CreateIceActors(GM_CTX) {
    I2_FN(0x80A70880u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80AD0000u;
    R(6) = 0;
    R(5) = NNL_RO_3420;
    LFS(2, NNL_RO_3448);
    R(4) = NNL_RO_3440;
    R(0) = gm_u8(R(3) + 913);
    LFS(4, R(3) + AC_POS_Y);
    R(0) = rotl32(R(0), 2) & 0x4u;
    LFS(3, R(3) + AC_POS_X);
    LFS(1, R(3) + AC_POS_Z);
    R(3) = R(3) + 1156;
    LFS(0, R(4) + R(0));
    R(0) = 1;
    gm_set_u32(sp + 36, R(6));
    R(4) = sp + 32;
    FS(5, F(1) + F(0));
    LFS(1, NNL_RO_3438);
    gm_set_u32(sp + 40, R(6));
    LFS(0, NNL_RO_3428);
    R(5) = 1;
    gm_set_u32(sp + 44, R(6));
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
    STFS(sp + 20, 3);
    STFS(sp + 24, 4);
    STFS(sp + 28, 5);
    gm_set_u32(sp + 32, R(0));
    STFS(sp + 36, 3);
    STFS(sp + 40, 4);
    STFS(sp + 44, 5);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 2);
    STFS(sp + 48, 2);
    STFS(sp + 52, 1);
    STFS(sp + 56, 2);
    STFS(sp + 60, 0);
    STFS(sp + 64, 0);
    STFS(sp + 68, 0);
    STFS(sp + 72, 0);
    STFS(sp + 76, 0);
    STFS(sp + 80, 0);
    STFS(sp + 84, 0);
    STFS(sp + 88, 0);
    BL(0x80A70968u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    R(4) = 0x809B0000u;
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x80A70984u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x80A709A0: initializeState_Move (daEnNetNokoLR_c::StateID_Move) */
static void nnl_initializeState_Move(GM_CTX) {
    I2_FN(0x80A709A0u);
    int skip_80A70A5C = 0;
    int skip_80A70A84 = 0;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A709C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_8035418C;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A709E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 44);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A709FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_803541CC;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A70A14u; ppc_call_indirect(ctx, base, ctx->ctr); }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + 1520);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
            if (!CR_BIT(ctx, 2)) skip_80A70A5C = 1;
            if (!skip_80A70A5C) {
                R(0) = gm_u8(R(31) + 840);
                R(5) = 0x80430000u;
                R(4) = 0x80AD0000u;
                R(3) = R(31) + 1416;
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(5) = D_8042B538;
                R(4) = NNL_RO_3420;
                LFS(0, R(5) + R(0));
                STFS(R(31) + AC_SPEED_X, 0);
                LFS(1, NNL_RO_3424);
                BL(0x80A70A58u, hle_setUpdateRate__Q23m3d6banm_cFf);
                skip_80A70A84 = 1;
            }
        }
        if (!skip_80A70A5C && !skip_80A70A84) {
            return;
        }
        if (!skip_80A70A84) {
            R(0) = gm_u8(R(31) + 840);
            R(5) = 0x80430000u;
            R(4) = 0x80AD0000u;
            R(3) = R(31) + 1416;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(5) = D_8042B530;
            LFS(0, R(5) + R(0));
            STFS(R(31) + AC_SPEED_X, 0);
            LFS(1, NNL_RO_3420);
            BL(0x80A70A84u, hle_setUpdateRate__Q23m3d6banm_cFf);
        }
        R(6) = gm_u8(R(31) + 913);
        R(5) = 0x80430000u;
        R(4) = 0x80430000u;
        R(3) = 0x80AD0000u;
        R(5) = D_8042BB18;
        R(0) = rotl32(R(6), 2) & 0xFFFFFFFCu;
        R(5) = gm_u8(R(5) + R(6));
        R(4) = D_8042BB20;
        LFS(1, R(4) + R(0));
        LFS(0, NNL_RO_3428);
        gm_set_u8(R(31) + 487, R(5));
        gm_set_u8(R(31) + 721, R(5));
        STFS(R(31) + AC_POS_Z, 1);
        STFS(R(31) + 1524, 0);
    }
}

/* 0x80A70AD0: finalizeState_Move (daEnNetNokoLR_c::StateID_Move) */
static void nnl_finalizeState_Move(GM_CTX) {
}

/* 0x80A70AE0: executeState_Move (daEnNetNokoLR_c::StateID_Move) */
static void nnl_executeState_Move(GM_CTX) {
    I2_FN(0x80A70AE0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x80A70B08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A70B10u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80A70B1Cu, checkWall__5dBc_cFPf_8006FA40);
    R(5) = gm_u8(R(31) + 840);
    R(0) = 21;
    R(3) = gm_u32(R(31) + 628);
    { uint32_t s_ = R(5) & 63; R(0) = s_ > 31 ? 0 : R(0) << s_; }
    R(0) = R(3) &R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(31) + AC_SPEED_X);
        R(0) = R(5) ^ 0x1u;
        R(3) = 0x80AD0000u;
        gm_set_u8(R(31) + 840, R(0));
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        LFS(1, NNL_RO_3428);
        STFS(R(31) + 1524, 1);
        R(3) = R(31) + 1416;
        gm_set_u8(R(31) + 1528, R(0));
        STFS(R(31) + AC_SPEED_X, 0);
        BL(0x80A70B60u, hle_getCurrentFrame__Q23m3d6banm_cFv);
        R(3) = R(31);
        BL(0x80A70B68u, hle_fn_3_CDA10);
    } else {
        R(4) = 0x80B20000u;
        R(0) = rotl32(R(5), 3) & 0x7F8u;
        R(4) = NNL_BSS_9120;
        R(3) = R(31);
        R(4) = R(4) + R(0);
        BL(0x80A70B84u, fn_80035BB0);
        R(0) = R(3) + 0x10000u;
        cr_cmp_u(ctx, 0, R(0), 0xFFFFu);
        if (CR_BIT(ctx, 2)) {
            LFS(0, R(31) + 184);
            R(4) = 0x80B20000u;
            STFS(R(31) + AC_POS_X, 0);
            R(3) = R(31);
            R(4) = NNL_BSS_9180;
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A70BB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A70BD0: initializeState_Turn (daEnNetNokoLR_c::StateID_Turn) */
static void nnl_initializeState_Turn(GM_CTX) {
    I2_FN(0x80A70BD0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A70BF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_8035418C;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A70C10u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 44);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A70C2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_803541CC;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A70C44u; ppc_call_indirect(ctx, base, ctx->ctr); }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0x80AD0000u;
            R(5) = 0x80AD0000u;
            LFS(2, NNL_RO_344C);
            R(3) = 0x10000u;
            LFS(1, R(31) + AC_SPEED_X);
            R(4) = 0x80430000u;
            R(0) = R(3) - 32768;
            LFS(0, NNL_RO_3450);
            FS(1, F(2) * F(1));
            R(3) = gm_u8(R(31) + 1528);
            R(4) = D_8042C1A0;
            R(3) = gm_u8(R(4) + R(3));
            FU(1) = FU(1) & ~0x8000000000000000ull;
            R(3) = (uint32_t)(int8_t)R(3);
            F(1) = frsp(F(1));
            FS(0, F(0) / F(1));
            FU(0) = fctiw_bits(F(0), 1);
            { uint32_t ea_ = sp + 8; st64(base, ea_, FU(0)); }
            R(4) = gm_u32(sp + 12);
            R(4) = (uint32_t)(int16_t)R(4);
            R(4) = rotl32(R(4), 1) & 0xFFFFFFFEu;
            gm_set_u32(R(31) + 1532, R(4));
            R(0) = divw((int32_t)R(0), (int32_t)R(4));
            gm_set_u32(R(31) + 1536, R(4));
            R(0) = (uint32_t)((int32_t)R(3) * (int32_t)R(0));
            gm_set_u16(R(31) + 1540, R(0));
        }
    }
}

/* 0x80A70CD0: finalizeState_Turn (daEnNetNokoLR_c::StateID_Turn) */
static void nnl_finalizeState_Turn(GM_CTX) {
}

/* 0x80A70CE0: executeState_Turn (daEnNetNokoLR_c::StateID_Turn) */
static void nnl_executeState_Turn(GM_CTX) {
    I2_FN(0x80A70CE0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x80A70D08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A70D10u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(0) = gm_u32(R(31) + 1536);
    R(4) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Y);
    { uint32_t a_ = R(0); R(3) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(3) < a_; }
    CR0(ctx, R(3));
    R(0) = (uint32_t)gm_s16(R(31) + 1540);
    R(0) = R(4) + R(0);
    gm_set_u32(R(31) + 1536, R(3));
    gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 913);
        R(5) = 0x80430000u;
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(5) = D_8042B540;
        R(0) = (uint32_t)gm_s16(R(5) + R(0));
        R(4) = NNL_BSS_9140;
        gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A70D64u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(0) = gm_u32(R(31) + 1532);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(0) = (uint32_t)(v_ >> 1); }
        cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
        if (CR_BIT(ctx, 2)) {
            R(5) = gm_u8(R(31) + 840);
            R(3) = 0x80430000u;
            LFS(0, R(31) + AC_SPEED_X);
            R(4) = 0x80430000u;
            R(7) = R(5) ^ 0x1u;
            R(0) = gm_u8(R(31) + 913);
            R(3) = D_8042C1A0;
            FU(1) = FU(0) ^ 0x8000000000000000ull;
            R(6) = gm_u8(R(3) + R(7));
            R(3) = 0x80430000u;
            R(5) = R(0) ^ 0x1u;
            R(4) = D_8042BB20;
            R(3) = D_8042BB18;
            R(0) = gm_u8(R(3) + R(5));
            R(3) = (uint32_t)(int8_t)R(6);
            R(6) = rotl32(R(3), 14) & 0xFFFFC000u;
            gm_set_u8(R(31) + 840, R(7));
            R(3) = rotl32(R(5), 2) & 0xFFFFFFFCu;
            LFS(0, R(4) + R(3));
            gm_set_u16(R(31) + AC_ANGLE_Y, R(6));
            STFS(R(31) + AC_SPEED_X, 1);
            gm_set_u8(R(31) + 913, R(5));
            STFS(R(31) + AC_POS_Z, 0);
            gm_set_u8(R(31) + 487, R(0));
            gm_set_u8(R(31) + 721, R(0));
        }
    }
}

/* 0x80A70DF0: vf298 (vtable + 0x298) (past dEn_c's slots: the class's own) */
static void nnl_vf298(GM_CTX) {
    { uint32_t ea_ = R(3) + 1352; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A70E00: isQuakeDamage (vtable + 0x150) */
static void nnl_isQuakeDamage(GM_CTX) {
    R(3) = 1;
}

/* 0x80A70E10: dtor (vtable + 0x48) */
static void nnl_dtor(GM_CTX) {
    I2_FN(0x80A70E10u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 1476;
            BL(0x80A70E44u, hle___dt__Q23m3d11anmTexPat_cFv);
            { uint32_t a_ = R(30); R(3) = a_ + 0x588u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80A70E54u, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(30) + 1352;
            R(4) = -1;
            BL(0x80A70E60u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 1320;
            R(4) = -1;
            BL(0x80A70E6Cu, __dt__16dHeapAllocator_cFv_80069060);
            cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(30);
                R(4) = 0;
                BL(0x80A70E80u, hle___dt__5dEn_cFv);
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A70E90u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80A70EB0: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, netnokolr_static_init_70eb0: static initialiser of daEnNetNokoLR_c: its state objects Move 0x80B19140 and Turn 0x80B19180, named (0x80AFD7F8, 0x80AFD818) and registered for destruction) */
static void nnl_staticInit(GM_CTX) {
    I2_FN(0x80A70EB0u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B00000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, NNL_PROFILE);
    R(3) = NNL_RO_3420;
    NV_R(28, NNL_BSS_9120);
    R(7) = NNL_PTMF;
    R(6) = NNL_PTMF + 12;
    R(5) = NNL_PTMF + 24;
    LFS(2, NNL_RO_3454);
    NV_R(27, gm_u32(NNL_PTMF));
    NV_R(30, NNL_BSS_9120);
    LFS(1, NNL_RO_3428);
    R(4) = NNL_STR_MOVE;
    LFS(0, NNL_RO_3458);
    R(3) = NNL_BSS_9140;
    R(12) = gm_u32(NNL_PTMF + 4);
    R(11) = gm_u32(NNL_PTMF + 8);
    R(10) = gm_u32(NNL_PTMF + 12);
    R(9) = gm_u32(NNL_PTMF + 16);
    R(8) = gm_u32(NNL_PTMF + 20);
    R(7) = gm_u32(NNL_PTMF + 24);
    R(6) = gm_u32(NNL_PTMF + 28);
    R(0) = gm_u32(NNL_PTMF + 32);
    STFS(NNL_BSS_9120, 2);
    STFS(NNL_BSS_9124, 1);
    STFS(NNL_BSS_9128, 0);
    STFS(NNL_BSS_912C, 1);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A70F5Cu, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B00000u);
    R(3) = NNL_BSS_9140;
    NV_R(27, gm_u32(sp + 68));
    NV_R(30, NNL_DATA_D838);
    R(12) = gm_u32(sp + 72);
    NV_R(31, 0x80A70000u);
    R(11) = gm_u32(sp + 76);
    R(4) = D_80A710A0;
    R(10) = gm_u32(sp + 56);
    R(5) = NNL_BSS_9130;
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(NNL_BSS_9140, R(30));
    gm_set_u32(NNL_BSS_914C, R(27));
    gm_set_u32(NNL_BSS_9150, R(12));
    gm_set_u32(NNL_BSS_9154, R(11));
    gm_set_u32(NNL_BSS_9158, R(10));
    gm_set_u32(NNL_BSS_915C, R(9));
    gm_set_u32(NNL_BSS_9160, R(8));
    gm_set_u32(NNL_BSS_9164, R(7));
    gm_set_u32(NNL_BSS_9168, R(6));
    gm_set_u32(NNL_BSS_916C, R(0));
    BL(0x80A70FC4u, __register_global_object_809A2E40);
    R(3) = NNL_PTMF + 36;
    R(6) = NNL_PTMF + 48;
    R(5) = NNL_PTMF + 60;
    NV_R(27, gm_u32(NNL_PTMF + 36));
    R(12) = gm_u32(NNL_PTMF + 40);
    R(4) = NNL_STR_TURN;
    R(11) = gm_u32(NNL_PTMF + 44);
    R(3) = NNL_BSS_9180;
    R(10) = gm_u32(NNL_PTMF + 48);
    R(9) = gm_u32(NNL_PTMF + 52);
    R(8) = gm_u32(NNL_PTMF + 56);
    R(7) = gm_u32(NNL_PTMF + 60);
    R(6) = gm_u32(NNL_PTMF + 64);
    R(0) = gm_u32(NNL_PTMF + 68);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A71024u, hle___ct__12dStateBase_cFPCc);
    R(3) = NNL_BSS_9180;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = D_80A710A0;
    R(10) = gm_u32(sp + 20);
    R(5) = NNL_BSS_9170;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(NNL_BSS_9180, R(30));
    gm_set_u32(NNL_BSS_918C, R(29));
    gm_set_u32(NNL_BSS_9190, R(12));
    gm_set_u32(NNL_BSS_9194, R(11));
    gm_set_u32(NNL_BSS_9198, R(10));
    gm_set_u32(NNL_BSS_919C, R(9));
    gm_set_u32(NNL_BSS_91A0, R(8));
    gm_set_u32(NNL_BSS_91A4, R(7));
    gm_set_u32(NNL_BSS_91A8, R(6));
    gm_set_u32(NNL_BSS_91AC, R(0));
    BL(0x80A71080u, __register_global_object_809A2E40);
    R(11) = sp + 112;
}

/* ================================================================== daEnNetNokoUD_c (nnu, linked 0x80A71220-0x80A724DF) */

/* 0x80A71220: the profile's build (EN_NET_NOKONOKO_UD): new daEnNetNokoUD_c, its constructor inlined */
static void nnu_build(GM_CTX) {
    I2_FN(0x80A71220u);
    R(3) = 1536;
    BL(0x80A71240u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A71250u, hle___ct__5dEn_cFv);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1316, R(31));
        R(4) = 0x80300000u;
        R(3) = R(30) + 1320;
        R(4) = D_8030533C;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80A7126Cu, __ct__16dHeapAllocator_cFv_80069020);
        gm_set_u32(R(30) + 1348, R(31));
        R(3) = R(30) + 1352;
        BL(0x80A71278u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1416);
        R(3) = R(29);
        BL(0x80A71284u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = 0x80AD0000u;
        R(4) = 0x80330000u;
        R(3) = NNU_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(3));
        R(4) = D_803295D8;
        gm_set_u32(R(30) + 1472, R(31));
        R(3) = R(30) + 1488;
        gm_set_u32(R(30) + 1476, R(4));
        gm_set_u32(R(30) + 1480, R(31));
        gm_set_u32(R(30) + 1484, R(31));
        BL(0x80A712B0u, hle___ct__12mAllocator_cFv);
        R(4) = 0x80330000u;
        R(3) = 0x80B00000u;
        R(4) = D_80329548;
        gm_set_u32(R(30) + 1476, R(4));
        R(3) = NNU_VTABLE;
        gm_set_u32(R(30) + 1516, R(31));
        gm_set_u32(R(30) + FB_VTABLE, R(3));
    }
    R(3) = R(30);
}

/* 0x80A712F0: vf2A0 (vtable + 0x2A0) (past dEn_c's slots: the class's own) */
static void nnu_vf2A0(GM_CTX) {
    I2_FN(0x80A712F0u);
    R(4) = R(3) + 172;
    NV_R(31, R(3));
    BL(0x80A7130Cu, fn_800962A0);
    gm_set_u8(R(31) + 840, R(3));
    R(4) = NNU_BSS_91D0;
    gm_set_u8(R(31) + 1528, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A71330u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A71350: vf2A4 (vtable + 0x2A4) (past dEn_c's slots: the class's own) */
static void nnu_vf2A4(GM_CTX) {
}

/* 0x80A71360: vf2A8 (vtable + 0x2A8) (past dEn_c's slots: the class's own) */
static void nnu_vf2A8(GM_CTX) {
}

/* 0x80A71370: (by use) calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf, setUpdateRate__Q23m3d6banm_cFf */
static void nnu_f1370(GM_CTX) {
    I2_FN(0x80A71370u);
    gptr sp = gm_frame_sp;
    FU(31) = FU(1);
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(3) + 1348;
    BL(0x80A713A0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(6) = R(31);
    R(3) = R(30) + 1416;
    R(4) = R(30) + 1352;
    R(5) = sp + 8;
    BL(0x80A713B8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FU(1) = FU(31);
    R(3) = R(30) + 1352;
    R(4) = R(30) + 1416;
    BL(0x80A713C8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(0) = gm_u32(R(30) + 1520);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80AD0000u;
        R(3) = R(30) + 1416;
        R(4) = NNU_RO_3468;
        LFS(1, NNU_RO_346C);
        BL(0x80A713E8u, hle_setUpdateRate__Q23m3d6banm_cFf);
    } else {
        R(4) = 0x80AD0000u;
        R(3) = R(30) + 1416;
        LFS(1, NNU_RO_3468);
        BL(0x80A713FCu, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
}

/* 0x80A71420: CreateIceActors (vtable + 0x22C) (dEn_c's slot: CreateIceActors) */
static void nnu_CreateIceActors(GM_CTX) {
    I2_FN(0x80A71420u);
    gptr sp = gm_frame_sp;
    R(5) = 0x80AD0000u;
    R(6) = 0;
    R(5) = NNU_RO_3460;
    LFS(2, NNU_RO_3480);
    R(4) = NNU_RO_3478;
    R(0) = gm_u8(R(3) + 913);
    LFS(4, R(3) + AC_POS_Y);
    R(0) = rotl32(R(0), 2) & 0x4u;
    LFS(3, R(3) + AC_POS_X);
    LFS(1, R(3) + AC_POS_Z);
    R(3) = R(3) + 1156;
    LFS(0, R(4) + R(0));
    R(0) = 1;
    gm_set_u32(sp + 36, R(6));
    R(4) = sp + 32;
    FS(5, F(1) + F(0));
    LFS(1, NNU_RO_3484);
    gm_set_u32(sp + 40, R(6));
    LFS(0, NNU_RO_3488);
    R(5) = 1;
    gm_set_u32(sp + 44, R(6));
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
    STFS(sp + 20, 3);
    STFS(sp + 24, 4);
    STFS(sp + 28, 5);
    gm_set_u32(sp + 32, R(0));
    STFS(sp + 36, 3);
    STFS(sp + 40, 4);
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
    BL(0x80A71508u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    R(4) = 0x809B0000u;
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x80A71524u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x80A71540: vf298 (vtable + 0x298) (past dEn_c's slots: the class's own) */
static void nnu_vf298(GM_CTX) {
    I2_FN(0x80A71540u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A7156Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = 0x80B20000u;
    NV_R(31, R(3));
    R(12) = gm_u32(R(12) + 20);
    R(4) = NNU_BSS_9210;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A71588u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 0);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 20);
        R(4) = NNU_BSS_9250;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A715ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + 1352);
            R(3) = R(30) + 1352;
            R(12) = gm_u32(R(12) + 28);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A715C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A715E0: initializeState_Move (daEnNetNokoUD_c::StateID_Move) */
static void nnu_initializeState_Move(GM_CTX) {
    I2_FN(0x80A715E0u);
    int skip_80A716B4 = 0;
    int skip_80A716CC = 0;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A71608u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_8035418C;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A71620u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 44);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A7163Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = NNU_BSS_928C;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A71654u; ppc_call_indirect(ctx, base, ctx->ctr); }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(31) + 840);
            R(3) = 0x80AD0000u;
            R(6) = 0x80AD0000u;
            R(4) = 0x80B00000u;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = NNU_RO_3460;
            R(5) = gm_u32(R(3) + R(0));
            R(3) = R(31);
            LFS(1, NNU_RO_3488);
            R(4) = NNU_DATA_D87C;
            BL(0x80A7168Cu, hle_fn_3_CE5A0);
            R(0) = gm_u32(R(31) + 1520);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
            if (!CR_BIT(ctx, 2)) skip_80A716B4 = 1;
            if (!skip_80A716B4) {
                R(0) = gm_u8(R(31) + 840);
                R(3) = D_8042B538;
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                LFS(0, R(3) + R(0));
                STFS(R(31) + AC_SPEED_Y, 0);
                skip_80A716CC = 1;
            }
        }
        if (!skip_80A716B4 && !skip_80A716CC) {
            return;
        }
        if (!skip_80A716CC) {
            R(0) = gm_u8(R(31) + 840);
            R(3) = D_8042B530;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            LFS(0, R(3) + R(0));
            STFS(R(31) + AC_SPEED_Y, 0);
        }
        R(5) = gm_u8(R(31) + 913);
        R(4) = 0x80430000u;
        R(3) = 0x80430000u;
        R(4) = D_8042BB18;
        R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
        R(3) = D_8042BB20;
        R(4) = gm_u8(R(4) + R(5));
        LFS(0, R(3) + R(0));
        gm_set_u8(R(31) + 487, R(4));
        STFS(R(31) + AC_POS_Z, 0);
    }
}

/* 0x80A71710: finalizeState_Move (daEnNetNokoUD_c::StateID_Move) */
static void nnu_finalizeState_Move(GM_CTX) {
}

/* 0x80A71720: executeState_Move (daEnNetNokoUD_c::StateID_Move) */
static void nnu_executeState_Move(GM_CTX) {
    I2_FN(0x80A71720u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x80A71748u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A71750u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(0) = gm_u8(R(31) + 840);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31) + 492;
        R(4) = 0;
        BL(0x80A71768u, checkHead__5dBc_cFUl_8006EF40);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(0, R(31) + AC_SPEED_Y);
            R(0) = 1;
            R(3) = 0x80AD0000u;
            LFS(1, R(31) + 188);
            FU(0) = FU(0) ^ 0x8000000000000000ull;
            R(3) = NNU_RO_3460;
            R(3) = gm_u32(NNU_RO_3464);
            gm_set_u8(R(31) + 840, R(0));
            gm_set_u8(R(31) + 1528, R(0));
            STFS(R(31) + AC_POS_Y, 1);
            STFS(R(31) + AC_SPEED_Y, 0);
            gm_set_u8(R(31) + 1468, R(3));
        } else {
            R(4) = 0x80B20000u;
            R(3) = R(31);
            R(4) = NNU_BSS_91B0;
            BL(0x80A717B4u, fn_80035BB0);
            R(0) = R(3) + 0x10000u;
            cr_cmp_u(ctx, 0, R(0), 0xFFFFu);
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(4) = 0x80B20000u;
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = NNU_BSS_9210;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A717DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    } else {
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(4) = NNU_BSS_91B0;
        R(4) = NNU_BSS_91B8;
        BL(0x80A717F4u, fn_80035BB0);
        R(0) = R(3) + 0x10000u;
        cr_cmp_u(ctx, 0, R(0), 0xFFFFu);
        if (CR_BIT(ctx, 2)) {
            LFS(0, R(31) + AC_SPEED_Y);
            R(0) = 0;
            R(3) = 0x80AD0000u;
            LFS(1, R(31) + 188);
            FU(0) = FU(0) ^ 0x8000000000000000ull;
            R(3) = NNU_RO_3460;
            R(3) = gm_u32(NNU_RO_3460);
            STFS(R(31) + AC_POS_Y, 1);
            gm_set_u8(R(31) + 840, R(0));
            gm_set_u8(R(31) + 1528, R(0));
            STFS(R(31) + AC_SPEED_Y, 0);
            gm_set_u8(R(31) + 1468, R(3));
        }
    }
}

/* 0x80A71850: initializeState_Turn_St (daEnNetNokoUD_c::StateID_Turn_St) */
static void nnu_initializeState_Turn_St(GM_CTX) {
    I2_FN(0x80A71850u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A7187Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_8035418C;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A71894u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 44);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A718B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = NNU_BSS_928C;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A718C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 44);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A718E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = NNU_BSS_91D0;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A71900u; ppc_call_indirect(ctx, base, ctx->ctr); }
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                NV_R(31, 0x80AD0000u);
                R(4) = 0x80B00000u;
                LFS(1, NNU_RO_3488);
                R(3) = R(30);
                R(4) = NNU_DATA_D888;
                R(5) = 1;
                BL(0x80A71924u, hle_fn_3_CE5A0);
                R(0) = gm_u8(R(30) + 913);
                R(3) = 0x80430000u;
                LFS(1, NNU_RO_3488);
                R(3) = D_8042BB18;
                R(4) = R(0) ^ 0x1u;
                R(5) = gm_u8(R(30) + 840);
                R(0) = gm_u8(R(3) + R(4));
                LFS(0, R(30) + AC_POS_Y);
                R(3) = R(5) ^ 0x1u;
                STFS(R(30) + AC_SPEED_X, 1);
                gm_set_u8(R(30) + 840, R(3));
                gm_set_u8(R(30) + 913, R(4));
                STFS(R(30) + 1524, 0);
                gm_set_u8(R(30) + 487, R(0));
                gm_set_u8(R(30) + 721, R(0));
            }
        }
    }
}

/* 0x80A71980: finalizeState_Turn_St (daEnNetNokoUD_c::StateID_Turn_St) */
static void nnu_finalizeState_Turn_St(GM_CTX) {
}

/* 0x80A71990: executeState_Turn_St (daEnNetNokoUD_c::StateID_Turn_St) */
static void nnu_executeState_Turn_St(GM_CTX) {
    I2_FN(0x80A71990u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x80A719B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1416;
    BL(0x80A719C0u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = NNU_BSS_9250;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A719E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A71A00: initializeState_Turn_Ed (daEnNetNokoUD_c::StateID_Turn_Ed) */
static void nnu_initializeState_Turn_Ed(GM_CTX) {
    I2_FN(0x80A71A00u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A71A2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_8035418C;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A71A44u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 44);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A71A60u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = NNU_BSS_928C;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A71A78u; ppc_call_indirect(ctx, base, ctx->ctr); }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 44);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A71A98u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = NNU_BSS_9210;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A71AB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                NV_R(31, 0x80AD0000u);
                R(4) = 0x80B00000u;
                LFS(1, NNU_RO_3488);
                R(3) = R(30);
                R(4) = NNU_DATA_D894;
                R(5) = 1;
                BL(0x80A71AD4u, hle_fn_3_CE5A0);
                R(4) = 0x80AD0000u;
                LFS(1, NNU_RO_3488);
                R(4) = NNU_RO_3468;
                R(3) = R(30) + 1416;
                LFS(0, NNU_RO_3470);
                STFS(R(30) + AC_SPEED_Y, 0);
                BL(0x80A71AF0u, hle_setUpdateRate__Q23m3d6banm_cFf);
            }
        }
    }
}

/* 0x80A71B10: finalizeState_Turn_Ed (daEnNetNokoUD_c::StateID_Turn_Ed) */
static void nnu_finalizeState_Turn_Ed(GM_CTX) {
}

/* 0x80A71B20: executeState_Turn_Ed (daEnNetNokoUD_c::StateID_Turn_Ed) */
static void nnu_executeState_Turn_Ed(GM_CTX) {
    I2_FN(0x80A71B20u);
    int skip_80A71BE0 = 0;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1352);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1352;
    { ctx->lr = 0x80A71B48u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 0x80430000u;
    R(5) = gm_u8(R(31) + 840);
    R(4) = 0x80430000u;
    R(7) = gm_u8(R(31) + 913);
    R(3) = D_8042C1A0;
    R(6) = rotl32(R(5), 1) & 0xFFFFFFFEu;
    R(0) = gm_u8(R(3) + R(7));
    R(4) = D_8042C1A8;
    R(6) = (uint32_t)gm_s16(R(4) + R(6));
    R(3) = 0x80430000u;
    R(5) = (uint32_t)(int8_t)R(0);
    R(0) = rotl32(R(7), 1) & 0xFFFFFFFEu;
    R(3) = D_8042B540;
    R(4) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Y);
    R(0) = (uint32_t)gm_s16(R(3) + R(0));
    R(5) = (uint32_t)((int32_t)R(6) * (int32_t)R(5));
    cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(0));
    R(3) = (uint32_t)(int16_t)R(5);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 1520);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
        if (CR_BIT(ctx, 2)) {
            R(0) = rotl32(R(3), 1) & 0xFFFFFFFEu;
            R(3) = (uint32_t)(int16_t)R(0);
        }
        R(0) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Y);
        R(0) = R(0) + R(3);
        gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
        R(0) = (uint32_t)(int16_t)R(0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 16384);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(0), -16384);
            if (!CR_BIT(ctx, 2)) skip_80A71BE0 = 1;
        }
        if (!skip_80A71BE0) {
            R(0) = gm_u8(R(31) + 913);
            R(3) = D_8042BB20;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            LFS(0, R(3) + R(0));
            STFS(R(31) + AC_POS_Z, 0);
        }
    }
    R(3) = R(31);
    BL(0x80A71BE8u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A71BF0u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    LFS(1, R(31) + AC_POS_Y);
    LFS(0, R(31) + 1524);
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(0) = gm_u32(R(31) + 1520);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
        if (CR_BIT(ctx, 2)) {
            R(4) = 0x80AD0000u;
            R(3) = R(31) + 1416;
            R(4) = NNU_RO_3468;
            LFS(1, NNU_RO_346C);
            BL(0x80A71C20u, hle_setUpdateRate__Q23m3d6banm_cFf);
        } else {
            R(4) = 0x80AD0000u;
            R(3) = R(31) + 1416;
            LFS(1, NNU_RO_3468);
            BL(0x80A71C34u, hle_setUpdateRate__Q23m3d6banm_cFf);
        }
        R(0) = gm_u8(R(31) + 913);
        R(3) = 0x80430000u;
        LFS(0, R(31) + 1524);
        R(3) = D_8042B540;
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        STFS(R(31) + AC_POS_Y, 0);
        R(0) = (uint32_t)gm_s16(R(3) + R(0));
        R(3) = R(31) + 1416;
        gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
        BL(0x80A71C5Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = NNU_BSS_91D0;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A71C80u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A71CA0: vf28C (vtable + 0x28C) (past dEn_c's slots: the class's own) */
static void nnu_vf28C(GM_CTX) {
    fn_80044B80(ctx, base); return;
}

/* 0x80A71CB0: vf294 (vtable + 0x294) (past dEn_c's slots: the class's own) */
static void nnu_vf294(GM_CTX) {
    R(0) = gm_u8(R(3) + 913);
    R(6) = 0x80430000u;
    R(5) = 0x80430000u;
    R(4) = 0x80090000u;
    R(8) = R(0) ^ 0x1u;
    R(6) = D_8042BB20;
    R(7) = rotl32(R(8), 2) & 0xFFFFFFFCu;
    R(5) = D_8042BB18;
    R(0) = gm_u8(R(5) + R(8));
    R(4) = D_80095950;
    LFS(0, R(6) + R(7));
    gm_set_u8(R(3) + 913, R(8));
    STFS(R(3) + AC_POS_Z, 0);
    gm_set_u8(R(3) + 721, R(0));
    gm_set_u8(R(3) + 487, R(0));
    gm_set_u32(R(3) + 388, R(4));
}

/* 0x80A71D00: vf290 (vtable + 0x290) (past dEn_c's slots: the class's own) */
static void nnu_vf290(GM_CTX) {
    fn_80044BF0(ctx, base); return;
}

/* 0x80A71D10: dtor (vtable + 0x48) */
static void nnu_dtor(GM_CTX) {
    I2_FN(0x80A71D10u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 1476;
            BL(0x80A71D44u, hle___dt__Q23m3d11anmTexPat_cFv);
            { uint32_t a_ = R(30); R(3) = a_ + 0x588u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80A71D54u, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(30) + 1352;
            R(4) = -1;
            BL(0x80A71D60u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 1320;
            R(4) = -1;
            BL(0x80A71D6Cu, __dt__16dHeapAllocator_cFv_80069060);
            cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(30);
                R(4) = 0;
                BL(0x80A71D80u, hle___dt__5dEn_cFv);
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A71D90u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80A71DB0: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, netnokoud_static_init_71db0: static initialiser of daEnNetNokoUD_c: its state objects Move 0x80B191D0, Turn_St 0x80B19210, Turn_Ed 0x80B19250, and the virtual state NetMove 0x80B1928C on the DOL state 0x803541CC, each named (0x80AFDBF8..) and registered for destruction) */
static void nnu_staticInit(GM_CTX) {
    I2_FN(0x80A71DB0u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B00000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, NNU_PROFILE);
    R(3) = NNU_RO_3460;
    NV_R(28, NNU_BSS_91B0);
    R(7) = NNU_PTMF;
    R(6) = NNU_PTMF + 12;
    R(5) = NNU_PTMF + 24;
    LFS(2, NNU_RO_3488);
    NV_R(30, NNU_BSS_91B0);
    LFS(1, NNU_RO_348C);
    LFS(0, NNU_RO_3490);
    R(4) = NNU_STR_MOVE;
    NV_R(27, gm_u32(NNU_PTMF));
    R(3) = NNU_BSS_91D0;
    R(12) = gm_u32(NNU_PTMF + 4);
    R(11) = gm_u32(NNU_PTMF + 8);
    R(10) = gm_u32(NNU_PTMF + 12);
    R(9) = gm_u32(NNU_PTMF + 16);
    R(8) = gm_u32(NNU_PTMF + 20);
    R(7) = gm_u32(NNU_PTMF + 24);
    R(6) = gm_u32(NNU_PTMF + 28);
    R(0) = gm_u32(NNU_PTMF + 32);
    STFS(NNU_BSS_91B0, 2);
    STFS(NNU_BSS_91B4, 1);
    STFS(NNU_BSS_91B8, 2);
    STFS(NNU_BSS_91BC, 0);
    gm_set_u32(sp + 116, R(27));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80A71E5Cu, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B00000u);
    R(3) = NNU_BSS_91D0;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, NNU_DATA_DCB8);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x80A70000u);
    R(11) = gm_u32(sp + 148);
    R(4) = D_80A72130;
    R(10) = gm_u32(sp + 128);
    R(5) = NNU_BSS_91C0;
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(NNU_BSS_91D0, R(30));
    gm_set_u32(NNU_BSS_91DC, R(27));
    gm_set_u32(NNU_BSS_91E0, R(12));
    gm_set_u32(NNU_BSS_91E4, R(11));
    gm_set_u32(NNU_BSS_91E8, R(10));
    gm_set_u32(NNU_BSS_91EC, R(9));
    gm_set_u32(NNU_BSS_91F0, R(8));
    gm_set_u32(NNU_BSS_91F4, R(7));
    gm_set_u32(NNU_BSS_91F8, R(6));
    gm_set_u32(NNU_BSS_91FC, R(0));
    BL(0x80A71EC4u, __register_global_object_809A2E40);
    R(3) = NNU_PTMF + 36;
    R(6) = NNU_PTMF + 48;
    R(5) = NNU_PTMF + 60;
    NV_R(27, gm_u32(NNU_PTMF + 36));
    R(12) = gm_u32(NNU_PTMF + 40);
    R(4) = NNU_STR_TURN_ST;
    R(11) = gm_u32(NNU_PTMF + 44);
    R(3) = NNU_BSS_9210;
    R(10) = gm_u32(NNU_PTMF + 48);
    R(9) = gm_u32(NNU_PTMF + 52);
    R(8) = gm_u32(NNU_PTMF + 56);
    R(7) = gm_u32(NNU_PTMF + 60);
    R(6) = gm_u32(NNU_PTMF + 64);
    R(0) = gm_u32(NNU_PTMF + 68);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A71F24u, hle___ct__12dStateBase_cFPCc);
    R(3) = NNU_BSS_9210;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = D_80A72130;
    R(11) = gm_u32(sp + 112);
    R(5) = NNU_BSS_9200;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(NNU_BSS_9210, R(30));
    gm_set_u32(NNU_BSS_921C, R(27));
    gm_set_u32(NNU_BSS_9220, R(12));
    gm_set_u32(NNU_BSS_9224, R(11));
    gm_set_u32(NNU_BSS_9228, R(10));
    gm_set_u32(NNU_BSS_922C, R(9));
    gm_set_u32(NNU_BSS_9230, R(8));
    gm_set_u32(NNU_BSS_9234, R(7));
    gm_set_u32(NNU_BSS_9238, R(6));
    gm_set_u32(NNU_BSS_923C, R(0));
    BL(0x80A71F80u, __register_global_object_809A2E40);
    R(3) = NNU_PTMF + 72;
    R(6) = NNU_PTMF + 84;
    R(5) = NNU_PTMF + 96;
    NV_R(27, gm_u32(NNU_PTMF + 72));
    R(12) = gm_u32(NNU_PTMF + 76);
    R(4) = NNU_STR_TURN_ED;
    R(11) = gm_u32(NNU_PTMF + 80);
    R(3) = NNU_BSS_9250;
    R(10) = gm_u32(NNU_PTMF + 84);
    R(9) = gm_u32(NNU_PTMF + 88);
    R(8) = gm_u32(NNU_PTMF + 92);
    R(7) = gm_u32(NNU_PTMF + 96);
    R(6) = gm_u32(NNU_PTMF + 100);
    R(0) = gm_u32(NNU_PTMF + 104);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A71FE0u, hle___ct__12dStateBase_cFPCc);
    R(3) = NNU_BSS_9250;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80A72130;
    R(11) = gm_u32(sp + 76);
    R(5) = NNU_BSS_9240;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(NNU_BSS_9250, R(30));
    gm_set_u32(NNU_BSS_925C, R(27));
    gm_set_u32(NNU_BSS_9260, R(12));
    gm_set_u32(NNU_BSS_9264, R(11));
    gm_set_u32(NNU_BSS_9268, R(10));
    gm_set_u32(NNU_BSS_926C, R(9));
    gm_set_u32(NNU_BSS_9270, R(8));
    gm_set_u32(NNU_BSS_9274, R(7));
    gm_set_u32(NNU_BSS_9278, R(6));
    gm_set_u32(NNU_BSS_927C, R(0));
    BL(0x80A7203Cu, __register_global_object_809A2E40);
    R(5) = NNU_DATA_DBD4;
    R(4) = NNU_DATA_DBE0;
    R(3) = NNU_DATA_DBEC;
    R(11) = gm_u32(NNU_DATA_DBD4);
    R(10) = gm_u32(NNU_DATA_DBD8);
    NV_R(27, NNU_STR_NETMOVE);
    R(9) = gm_u32(NNU_DATA_DBDC);
    R(8) = gm_u32(NNU_DATA_DBE0);
    R(7) = gm_u32(NNU_DATA_DBE4);
    R(6) = gm_u32(NNU_DATA_DBE8);
    R(5) = gm_u32(NNU_DATA_DBEC);
    R(4) = gm_u32(NNU_DATA_DBF0);
    R(0) = gm_u32(NNU_DATA_DBF4);
    gm_set_u32(sp + 8, R(11));
    gm_set_u32(sp + 12, R(10));
    gm_set_u32(sp + 16, R(9));
    gm_set_u32(sp + 20, R(8));
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    gm_set_u32(sp + 36, R(4));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A72098u, hle_fn_3_CF420);
    NV_R(31, R(3));
    R(4) = R(27);
    R(3) = NNU_BSS_928C;
    BL(0x80A720A8u, hle___ct__12dStateBase_cFPCc);
    R(3) = NNU_BSS_928C;
    NV_R(30, gm_u32(sp + 32));
    NV_R(29, gm_u32(sp + 36));
    R(6) = 0x80B00000u;
    R(12) = gm_u32(sp + 40);
    R(6) = NNU_DATA_DC84;
    R(11) = gm_u32(sp + 20);
    R(4) = 0x80A70000u;
    R(10) = gm_u32(sp + 24);
    R(4) = D_80A72190;
    R(9) = gm_u32(sp + 28);
    R(5) = NNU_BSS_9280;
    R(8) = gm_u32(sp + 8);
    R(7) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(NNU_BSS_9298, R(30));
    gm_set_u32(NNU_BSS_929C, R(29));
    gm_set_u32(NNU_BSS_92A0, R(12));
    gm_set_u32(NNU_BSS_92A4, R(11));
    gm_set_u32(NNU_BSS_92A8, R(10));
    gm_set_u32(NNU_BSS_92AC, R(9));
    gm_set_u32(NNU_BSS_92B0, R(8));
    gm_set_u32(NNU_BSS_92B4, R(7));
    gm_set_u32(NNU_BSS_92B8, R(0));
    gm_set_u32(NNU_BSS_928C, R(6));
    gm_set_u32(NNU_BSS_92BC, R(31));
    BL(0x80A72114u, __register_global_object_809A2E40);
    R(11) = sp + 176;
}

/* 0x80A721F0: a state's base StateID (sFStateVirtualID_c: returns lbl_803541CC, 0x803541CC) - (gm_en_enemies.c, netnokoud_base_state_netmove_721f0: returns the DOL state 0x803541CC, the base of daEnNetNokoUD_c's StateID_NetMove) */
static void nnu_superID_NetMove(GM_CTX) {
    R(3) = D_803541CC;
}

/* ================================================================== daEnNoko_c (nk, linked 0x80A724E0-0x80A756FF) */

/* 0x80A724E0: the profile's build (EN_NOKONOKO): new daEnNoko_c, its constructor inlined - (gm_en_enemies.c, noko_build_724e0: daEnNoko_c build function in its profile: allocates 2584 bytes, the DOL shell-enemy base constructor fn_80037EF0, vtable 0x80AFDDEC, heap allocator +2012, model +2044, anim +2108, anmTexPat_c +2168 with its allocator +2180, an effect +2264, then +2576 = 0x80AFE120 and +2580 = this; returns the object or 0) */
static void nk_build(GM_CTX) {
    I2_FN(0x80A724E0u);
    R(3) = 2584;
    BL(0x80A72500u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A72510u, fn_80037EF0);
        R(4) = 0x80B00000u;
        R(3) = R(30) + 2012;
        R(4) = NK_VTABLE;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80A72524u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 2040, R(31));
        R(3) = R(30) + 2044;
        BL(0x80A72534u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 2108);
        R(3) = R(29);
        BL(0x80A72540u, hle___ct__Q23m3d6fanm_cFv);
        R(3) = 0x80AD0000u;
        R(4) = 0x80330000u;
        R(3) = NK_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(3));
        R(4) = D_803295D8;
        gm_set_u32(R(30) + 2164, R(31));
        R(3) = R(30) + 2180;
        gm_set_u32(R(30) + 2168, R(4));
        gm_set_u32(R(30) + 2172, R(31));
        gm_set_u32(R(30) + 2176, R(31));
        BL(0x80A7256Cu, hle___ct__12mAllocator_cFv);
        R(3) = 0x80330000u;
        NV_R(29, R(30) + 2264);
        R(3) = D_80329548;
        gm_set_u32(R(30) + 2168, R(3));
        R(3) = R(29);
        gm_set_u32(R(30) + 2208, R(31));
        BL(0x80A72588u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(29) + 276, R(31));
        R(4) = D_8032989C;
        R(3) = R(29);
        gm_set_u32(R(29) + 280, R(31));
        gm_set_u8(R(29) + 284, R(31));
        gm_set_u8(R(29) + 285, R(31));
        gm_set_u32(R(29) + 288, R(31));
        gm_set_u32(R(29) + 292, R(31));
        gm_set_u32(R(29) + 0, R(4));
        R(12) = gm_u32(R(29) + 0);
        R(12) = gm_u32(R(12) + 152);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A725C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = NK_DATA_E120;
        gm_set_u32(R(30) + 2576, R(3));
        gm_set_u32(R(30) + 2580, R(30));
    }
    R(3) = R(30);
}

/* 0x80A725F0: (by use) calls __dl */
static void nk_f25F0(GM_CTX) {
    I2_FN(0x80A725F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 1)) {
            BL(0x80A72618u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(31);
}

/* 0x80A72630: create (vtable + 0x8) - (gm_en_enemies.c, noko_create_72630: create shared by daEnNoko_c and the class at 0x80B02BB4: +2218 = settings bit 0x1, model setup fn_3_CFB30, fn_800381B0 with that kind and the tables 0x80AFDCFC.., scale and sizes, fn_8016A000 on the model with +2576, clrComboCnt, faces the furthest player, layer +913 and home +2220..+2228, pos.z by layer, the texture pattern frame = the kind, the collision record +1520.. and dCc_c::set, +2244 from the rolling counter, vfunc +800, background sensors +492; returns 1) */
static void nk_create(GM_CTX) {
    I2_FN(0x80A72630u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(3) + 4);
    NV_R(30, 0x80AD0000u);
    NV_R(24, 0x80B00000u);
    NV_R(29, R(3));
    R(0) = R(0) & 0x1u;
    gm_set_u8(R(3) + 2218, R(0));
    NV_R(30, NK_RO_3498);
    NV_R(24, NK_PROFILE);
    BL(0x80A72668u, hle_fn_3_CFB30);
    R(0) = gm_u8(R(29) + 2218);
    NV_R(31, 0x43300000u);
    gm_set_u32(sp + 12, R(0));
    R(3) = R(29);
    { uint32_t ea_ = NK_RO_3518; FU(1) = ld64(base, ea_); }
    R(4) = NK_DATA_DCFC;
    gm_set_u32(sp + 8, R(31));
    R(5) = NK_DATA_DD08;
    R(6) = NK_DATA_DD1C;
    R(7) = NK_DATA_DD30;
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    FS(1, F(0) - F(1));
    BL(0x80A7269Cu, fn_800381B0);
    LFS(5, NK_RO_3500);
    R(3) = R(29) + 2044;
    LFS(4, NK_RO_3504);
    R(4) = R(29) + 2576;
    LFS(3, NK_RO_3508);
    LFS(2, NK_RO_350C);
    LFS(1, NK_RO_3510);
    LFS(0, NK_RO_3514);
    STFS(R(29) + AC_SCALE_X, 5);
    STFS(R(29) + AC_SCALE_Y, 5);
    STFS(R(29) + AC_SCALE_Z, 5);
    STFS(R(29) + 208, 4);
    STFS(R(29) + 212, 3);
    STFS(R(29) + 216, 4);
    STFS(R(29) + 800, 4);
    STFS(R(29) + 804, 2);
    STFS(R(29) + 792, 1);
    STFS(R(29) + 796, 0);
    BL(0x80A726E8u, hle_fn_8016A000);
    R(3) = R(29);
    BL(0x80A726F0u, hle_fn_80065CB0);
    R(3) = R(29);
    R(4) = R(29) + 172;
    BL(0x80A726FCu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(7) = gm_u32(R(29) + 4);
    R(4) = 0x80430000u;
    R(0) = rotl32(R(3), 1) & 0x1FEu;
    R(6) = NK_RO_34FC;
    R(6) = (uint32_t)gm_s16(R(6) + R(0));
    R(0) = rotl32(R(7), 18) & 0x4u;
    LFS(1, R(29) + AC_POS_Z);
    R(4) = D_8042BB20;
    LFS(0, R(4) + R(0));
    R(7) = rotl32(R(7), 16) & 0x1u;
    R(5) = gm_u32(R(29) + 1276);
    R(4) = 1;
    LFS(3, R(29) + AC_POS_X);
    R(0) = R(5) | 0x10000u;
    LFS(2, R(29) + AC_POS_Y);
    gm_set_u8(R(29) + 840, R(3));
    R(3) = R(29) + 2168;
    R(5) = 0;
    gm_set_u8(R(29) + 913, R(7));
    gm_set_u16(R(29) + AC_ANGLE_Y, R(6));
    STFS(R(29) + 2220, 3);
    STFS(R(29) + 2224, 2);
    STFS(R(29) + 2228, 1);
    gm_set_u32(R(29) + 1276, R(0));
    STFS(R(29) + AC_POS_Z, 0);
    BL(0x80A72764u, hle_setEntryByte34__Q23m3d11anmTexPat_cFUci);
    LFS(1, NK_RO_3504);
    R(3) = R(29) + 2044;
    R(4) = R(29) + 2168;
    BL(0x80A72774u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(0) = gm_u8(R(29) + 2218);
    R(3) = R(29) + 2168;
    gm_set_u32(sp + 20, R(0));
    R(4) = 0;
    { uint32_t ea_ = NK_RO_3518; FU(1) = ld64(base, ea_); }
    gm_set_u32(sp + 16, R(31));
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    FS(1, F(0) - F(1));
    BL(0x80A72798u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, NK_RO_3504);
    R(3) = R(29) + 2168;
    R(4) = 0;
    BL(0x80A727A8u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(5) = NK_RO_34C8;
    R(3) = 0x80430000u;
    R(6) = 0x10000u;
    LFS(3, NK_RO_34C8);
    NV_R(24, 0);
    NV_R(26, 1);
    NV_R(27, 24576);
    LFS(2, NK_RO_34CC);
    LFS(1, NK_RO_34D0);
    R(4) = 0xFFBB0000u;
    R(8) = R(4) - 2;
    LFS(0, NK_RO_34D4);
    R(7) = gm_u32(NK_RO_34E8);
    NV_R(25, R(6) - 16384);
    NV_R(28, R(6) - 28672);
    R(12) = -16384;
    R(11) = 16384;
    R(10) = 3;
    R(9) = 79;
    R(0) = gm_u8(R(29) + 913);
    R(3) = D_8042BB18;
    gm_set_u32(R(29) + 1556, R(24));
    R(6) = gm_u8(R(3) + R(0));
    R(4) = R(29);
    gm_set_u32(R(29) + 1560, R(24));
    R(3) = R(29) + 328;
    R(5) = R(29) + 1520;
    gm_set_u32(R(29) + 1564, R(25));
    gm_set_u32(R(29) + 1584, R(26));
    gm_set_u32(R(29) + 1588, R(27));
    gm_set_u32(R(29) + 1592, R(28));
    gm_set_u32(R(29) + 1596, R(27));
    gm_set_u32(R(29) + 1568, R(26));
    gm_set_u32(R(29) + 1572, R(12));
    gm_set_u32(R(29) + 1576, R(11));
    gm_set_u32(R(29) + 1580, R(24));
    STFS(R(29) + 1520, 3);
    STFS(R(29) + 1524, 2);
    STFS(R(29) + 1528, 1);
    STFS(R(29) + 1532, 0);
    gm_set_u8(R(29) + 1536, R(10));
    gm_set_u8(R(29) + 1537, R(24));
    gm_set_u32(R(29) + 1540, R(9));
    gm_set_u32(R(29) + 1544, R(8));
    gm_set_u16(R(29) + 1548, R(24));
    gm_set_u32(R(29) + 1552, R(7));
    BL(0x80A72864u, hle_fn_8008C440);
    R(3) = R(29) + 328;
    BL(0x80A7286Cu, hle_ActivePhysics_AddToList);
    R(5) = 0x80430000u;
    gm_set_u32(sp + 24, R(31));
    R(4) = gm_u32(D_80429D40);
    R(3) = R(29);
    { uint32_t ea_ = NK_RO_3520; FU(2) = ld64(base, ea_); }
    R(0) = gm_u32(R(4) + 40);
    LFS(0, NK_RO_350C);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(0));
    { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
    FS(1, F(1) - F(2));
    FS(0, F(0) * F(1));
    STFS(R(29) + 2244, 0);
    R(5) = gm_u32(D_80429D40);
    R(4) = gm_u32(R(5) + 40);
    R(0) = R(4) + 1;
    R(0) = R(0) & 0xFu;
    gm_set_u32(R(5) + 40, R(0));
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 800);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A728C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = R(29);
    R(3) = R(29) + 492;
    R(5) = R(29) + 1568;
    R(6) = R(29) + 1556;
    R(7) = R(29) + 1584;
    BL(0x80A728DCu, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
    LFS(0, R(29) + AC_POS_X);
    STFS(R(29) + 568, 0);
    R(3) = 1;
    R(11) = sp + 64;
}

/* 0x80A72900: (gm_en_enemies.c, noko_create_model_72900: daEnNoko_c model setup: a frame heap at +2012, the archive file "g3d/nokonokoA.brres" as +2040, the model "nokonokoA" set up at +2044 with setSoftLight_Enemy, the anmChr "walkA" at +2108, the texture pattern "nokonokoA" (+2164) set up at +2168, the vfunc +804, the heap adjusted, then the pattern bound to the model) */
static void nk_createModel(GM_CTX) {
    I2_FN(0x80A72900u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, NK_PROFILE);
    NV_R(29, R(3));
    R(3) = R(3) + 2012;
    R(5) = gm_u32(D_80377C48);
    R(4) = -1;
    BL(0x80A72940u, createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl_800690C0);
    R(3) = 0x80430000u;
    R(5) = NK_DATA_DD08;
    R(3) = gm_u32(D_8042A038);
    R(4) = NK_DATA_DCFC;
    R(3) = R(3) + 4;
    BL(0x80A72958u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 2040, R(3));
    R(3) = R(29) + 2040;
    R(4) = NK_DATA_DCFC;
    BL(0x80A72968u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 28, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 2044;
    R(4) = sp + 28;
    R(5) = R(29) + 2012;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A7298Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 2044;
    BL(0x80A72994u, hle_sub_80064BD0);
    R(3) = R(29) + 2040;
    R(4) = NK_DATA_DD40;
    BL(0x80A729A0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    R(3) = R(29) + 2108;
    R(4) = sp + 24;
    R(5) = sp + 20;
    gm_set_u32(sp + 24, R(31));
    R(6) = R(29) + 2012;
    R(7) = 0;
    BL(0x80A729C0u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 2040;
    R(4) = NK_DATA_DCFC;
    BL(0x80A729CCu, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(29) + 2164, R(3));
    R(4) = sp + 16;
    R(5) = sp + 12;
    R(6) = R(29) + 2012;
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29) + 2168;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 16, R(31));
    BL(0x80A729F4u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(12) = gm_u32(R(29) + FB_VTABLE);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 804);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A72A08u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(29) + 2012;
    BL(0x80A72A10u, adjustFrmHeap__16dHeapAllocator_cFv_800690E0);
    R(0) = gm_u32(R(29) + 2164);
    R(3) = R(29) + 2168;
    gm_set_u32(sp + 8, R(0));
    R(4) = R(29) + 2044;
    R(5) = sp + 8;
    R(6) = 0;
    R(7) = 1;
    BL(0x80A72A30u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
}

/* 0x80A72A50: vf324 (vtable + 0x324) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, noko_empty_72a50: daEnNoko_c slot +804, called after the model setup: empty) */
static void nk_vf324(GM_CTX) {
}

/* 0x80A72A60: vf320 (vtable + 0x320) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, noko_initial_state_72a60: daEnNoko_c slot +800, the first state: faces the furthest player; settings bit 0x10 sets speed.y and the DOL state 0x803539E4, bit 0x10000000 BlockAppear 0x80B192D0, bit 0x20000000 SpitOut_Ready 0x80B193D0, else Walk 0x80B19310) */
static void nk_vf320(GM_CTX) {
    I2_FN(0x80A72A60u);
    R(4) = R(3) + 172;
    NV_R(31, NK_BSS_92C0);
    NV_R(30, R(3));
    BL(0x80A72A88u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(4) = gm_u32(R(30) + 4);
    gm_set_u8(R(30) + 840, R(3));
    R(0) = rotl32(R(4), 28) & 0x1u;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        R(4) = 0x80350000u;
        LFS(0, NK_RO_3504);
        R(3) = R(30);
        STFS(R(30) + AC_SPEED_Y, 0);
        R(4) = D_803539E4;
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A72AC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(0) = rotl32(R(4), 4) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(3) = R(30);
            R(4) = NK_BSS_92D0;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A72AE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(0) = rotl32(R(4), 3) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(4) = NK_BSS_93D0;
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A72B0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                R(12) = gm_u32(R(30) + FB_VTABLE);
                R(3) = R(30);
                R(4) = NK_BSS_9310;
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A72B28u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x80A72B40: preExecute (vtable + 0x24) - (gm_en_enemies.c, noko_pre_execute_72b40: preExecute shared by daEnNoko_c and the class 0x80B02BB4: 0 when dEn_c::beforeExecute fails; otherwise, when the vfunc +788 allows, the vfunc +792 is called with 0, 1 or 2 for the first of the BGM accent signs 2, 4, 8 (dAudio::isBgmAccentSign) that is on; returns 1) */
static void nk_preExecute(GM_CTX) {
    I2_FN(0x80A72B40u);
    int skip_80A72BDC = 0;
    int skip_80A72C04 = 0;
    NV_R(31, R(3));
    BL(0x80A72B58u, beforeExecute__5dEn_cFv_80095240);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 788);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A72B7Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) skip_80A72C04 = 1;
        if (!skip_80A72C04) {
            R(3) = 2;
            BL(0x80A72B8Cu, isBgmAccentSign__6dAudioFUc_8006A200);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = 4;
                BL(0x80A72BB8u, isBgmAccentSign__6dAudioFUc_8006A200);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) skip_80A72BDC = 1;
                if (!skip_80A72BDC) {
                    R(12) = gm_u32(R(31) + FB_VTABLE);
                    R(3) = R(31);
                    R(4) = 1;
                    R(12) = gm_u32(R(12) + 792);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A72BD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    skip_80A72C04 = 1;
                }
            }
            if (!skip_80A72BDC && !skip_80A72C04) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(3) = R(31);
                R(4) = 0;
                R(12) = gm_u32(R(12) + 792);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A72BACu; ppc_call_indirect(ctx, base, ctx->ctr); }
                skip_80A72C04 = 1;
            }
        }
    }
    if (!skip_80A72BDC && !skip_80A72C04) {
        R(3) = 0;
        return;
    }
    if (!skip_80A72C04) {
        R(3) = 8;
        BL(0x80A72BE4u, isBgmAccentSign__6dAudioFUc_8006A200);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(4) = 2;
            R(12) = gm_u32(R(12) + 792);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A72C04u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = 1;
}

/* 0x80A72C20: execute (vtable + 0x20) - (gm_en_enemies.c, noko_execute_72c20: execute shared by daEnNoko_c and the class 0x80B02BB4: runs the state manager +916; stops with 1 when fn_80039E50 says so; in BgmDance 0x80B19410 clears +2216, else the vfunc +796; then, unless the byte +912 is set or the state is dEn_c's Ice 0x80358004, fn_3_D0870, fn_3_D0830 and, when fn_3_D00C0 agrees, fn_3_D0150; returns 1) */
static void nk_execute(GM_CTX) {
    I2_FN(0x80A72C20u);
    int skip_80A72CA8 = 0;
    int skip_80A72CBC = 0;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A72C48u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A72C50u, fn_80039E50);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A72C74u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = NK_BSS_9410;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A72C8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) skip_80A72CA8 = 1;
        if (!skip_80A72CA8) {
            R(0) = 0;
            gm_set_u16(R(31) + 2216, R(0));
            skip_80A72CBC = 1;
        }
    }
    if (!skip_80A72CA8 && !skip_80A72CBC) {
        R(3) = 1;
        return;
    }
    if (!skip_80A72CBC) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 796);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A72CBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(0) = gm_u8(R(31) + 912);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A72CDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_80358004;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A72CF4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x80A72D0Cu, hle_fn_3_D0870);
            R(3) = R(31);
            BL(0x80A72D14u, hle_fn_3_D0830);
            R(3) = R(31);
            BL(0x80A72D1Cu, hle_fn_3_D00C0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31);
                BL(0x80A72D2Cu, hle_fn_3_D0150);
            }
        }
    }
    R(3) = 1;
}

/* 0x80A72D50: draw (vtable + 0x2C) - (gm_en_enemies.c, noko_draw_72d50: daEnNoko_c draw: with +1916 clear it returns the base draw fn_800387D0; otherwise calls fn_800387D0 only in the DOL state 0x803539A4, then the model +2044 vfunc +20; returns 1) */
static void nk_draw(GM_CTX) {
    I2_FN(0x80A72D50u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1916);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        BL(0x80A72D74u, fn_800387D0);
    } else {
        { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A72D88u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_80353AA4;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A72DA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            BL(0x80A72DB8u, fn_800387D0);
        }
        R(12) = gm_u32(R(31) + 2044);
        R(3) = R(31) + 2044;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A72DCCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x80A72DF0: doDelete (vtable + 0x14) - (gm_en_enemies.c, noko_do_delete_72df0: doDelete shared by daEnNoko_c and the class 0x80B02BB4: unless fn_8016A5D0 returns the value kept at +2032, removes the anim +2108, the model +2044 and the texture pattern +2168 (their vfunc +16) and calls the vfunc +812; returns 1) */
static void nk_doDelete(GM_CTX) {
    I2_FN(0x80A72DF0u);
    NV_R(31, R(3));
    BL(0x80A72E08u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 2032);
    cr_cmp_u(ctx, 0, R(0), R(3));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 2108);
        R(3) = R(31) + 2108;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A72E28u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 2044);
        R(3) = R(31) + 2044;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A72E3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 2168);
        R(3) = R(31) + 2168;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A72E50u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 812);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A72E64u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80A72E80: vf32C (vtable + 0x32C) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, noko_empty_72e80: daEnNoko_c slot +812: empty) */
static void nk_vf32C(GM_CTX) {
}

/* 0x80A72E90: (gm_en_enemies.c, noko_on_unit_kind3_72e90: daEnNoko_c: 1 when the background +492 has the foot on the ground and the unit at the centre position (getCenterPos, layer +911) has bit 0x8000 in its type and kind 3 in bits 16-23, else 0) */
static void nk_onUnitKind3(GM_CTX) {
    I2_FN(0x80A72E90u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(3) = R(3) + 492;
    BL(0x80A72EB0u, isFoot__5dBc_cFv_80070CB0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(30);
        R(3) = sp + 8;
        BL(0x80A72EC4u, hle_Actor_GetVec3WithValuesAdded);
        LFS(1, sp + 8);
        LFS(2, sp + 12);
        R(3) = gm_u8(R(30) + 911);
        BL(0x80A72ED4u, hle_getUnitType__5dBc_cFffUc);
        NV_R(31, R(3));
        LFS(1, sp + 8);
        LFS(2, sp + 12);
        R(3) = gm_u8(R(30) + 911);
        BL(0x80A72EE8u, hle_getUnitKind__5dBc_cFffUc);
        R(0) = R(31) & 0x8000u;
        CR0(ctx, R(0));
        R(0) = rotl32(R(3), 16) & 0xFFu;
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(0), 0x3u);
            if (CR_BIT(ctx, 2)) {
                R(3) = 1;
                return;
            }
        }
    }
    R(3) = 0;
}

/* 0x80A72F20: (by use) calls Actor_GetVec3WithValuesAdded; 1 virtual / pointer call */
static void nk_f2F20(GM_CTX) {
    I2_FN(0x80A72F20u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = sp + 20;
    R(4) = R(31);
    BL(0x80A72F40u, hle_Actor_GetVec3WithValuesAdded);
    R(3) = 0x80AD0000u;
    LFS(2, sp + 24);
    LFS(0, NK_RO_3528);
    R(4) = 0x80B00000u;
    LFS(1, sp + 20);
    R(3) = R(31) + 2264;
    STFS(sp + 8, 1);
    R(4) = NK_DATA_DD48;
    R(6) = sp + 8;
    R(5) = 0;
    STFS(sp + 12, 2);
    R(7) = 0;
    R(8) = 0;
    STFS(sp + 16, 0);
    R(12) = gm_u32(R(31) + 2264);
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A72F88u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A72FA0: vf314 (vtable + 0x314) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, noko_can_dance_72fa0: daEnNoko_c slot +788: 1 when the current state is Walk 0x80B19310, Turn 0x80B19350, WindTurn 0x80B19390, BgmDance 0x80B19410 or BgmDanceEd 0x80B19450, else 0) */
static void nk_vf314(GM_CTX) {
    I2_FN(0x80A72FA0u);
    int skip_80A730E0 = 0;
    NV_R(31, NK_BSS_92C0);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A72FD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = NK_BSS_9310;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A72FE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A7300Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = NK_BSS_9350;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A73020u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A73044u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = NK_BSS_9390;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A73058u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(30) + 916);
                R(3) = R(30) + 916;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A7307Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = NK_BSS_9410;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A73090u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(30) + 916);
                    R(3) = R(30) + 916;
                    R(12) = gm_u32(R(12) + 40);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A730B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(12) = gm_u32(R(3) + 0);
                    R(4) = NK_BSS_9450;
                    R(12) = gm_u32(R(12) + 20);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A730C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = (uint32_t)-(int32_t)R(3);
                    R(0) = R(0) | R(3);
                    R(0) = rotl32(R(0), 1) & 0x1u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) skip_80A730E0 = 1;
                }
            }
        }
    }
    if (!skip_80A730E0) {
        R(3) = 1;
        return;
    }
    R(3) = 0;
}

/* 0x80A73100: vf318 (vtable + 0x318) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, noko_start_dance_73100: daEnNoko_c slot +792: +2260 = r4, then the state BgmDance 0x80B19410; a tail call) */
static void nk_vf318(GM_CTX) {
    gm_set_u32(R(3) + 2260, R(4));
    R(4) = NK_BSS_9410;
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A73120: vf310 (vtable + 0x310) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, noko_calc_model_73120: daEnNoko_c slot +784: the base fn_80038360, the draw position from the vfunc +816, changePosAngle with the rotation +256..+260, the matrix +124 = translation then rotations Y, X, Z, given to the model +2044 with the scale +1124..+1132 and calcWorld) */
static void nk_vf310(GM_CTX) {
    I2_FN(0x80A73120u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80A73138u, fn_80038360);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(4) = R(31);
    R(3) = sp + 40;
    R(12) = gm_u32(R(12) + 816);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A73150u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)gm_s16(R(31) + AC_ANGLE_X);
    R(3) = sp + 40;
    gm_set_u16(sp + 20, R(0));
    R(4) = sp + 20;
    R(5) = 1;
    R(0) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Y);
    gm_set_u16(sp + 22, R(0));
    R(0) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Z);
    gm_set_u16(sp + 24, R(0));
    BL(0x80A73178u, hle_fn_80064AF0);
    LFS(1, sp + 40);
    R(3) = R(31) + 124;
    LFS(2, sp + 44);
    LFS(3, sp + 48);
    BL(0x80A7318Cu, PSMTXTrans_801C0BD0);
    R(6) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    R(7) = gm_u16(sp + 22);
    R(4) = sp + 8;
    R(0) = gm_u16(sp + 20);
    R(5) = sp + 12;
    gm_set_u16(sp + 16, R(6));
    R(6) = sp + 16;
    gm_set_u16(sp + 12, R(7));
    gm_set_u16(sp + 8, R(0));
    BL(0x80A731B8u, hle_applyRotationYXZ__4mMtxFPsPsPs);
    R(3) = R(31) + 2044;
    R(4) = R(31) + 124;
    BL(0x80A731C4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(2, R(31) + 1132);
    R(3) = R(31) + 2044;
    LFS(1, R(31) + 1128);
    R(4) = sp + 28;
    LFS(0, R(31) + 1124);
    STFS(sp + 28, 0);
    STFS(sp + 32, 1);
    STFS(sp + 36, 2);
    BL(0x80A731E8u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 2044;
    R(4) = 0;
    BL(0x80A731F4u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80A73210: vf330 (vtable + 0x330) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, noko_get_pos_73210: slot +816 shared by daEnNoko_c and the class 0x80B02BB4: copies the position +172..+180 of the actor r4 to the vector r3) */
static void nk_vf330(GM_CTX) {
    LFS(2, R(4) + AC_POS_Z);
    LFS(1, R(4) + AC_POS_Y);
    LFS(0, R(4) + AC_POS_X);
    STFS(R(3) + 0, 0);
    STFS(R(3) + 4, 1);
    STFS(R(3) + 8, 2);
}

/* 0x80A73230: vf2F4 (vtable + 0x2F4) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, noko_shell_node_pos_73230: slot +756 shared by daEnNoko_c and the class 0x80B02BB4: the matrix of the node "nokonoko_shell_model" of the model +1352 (fn_80168400 for its ResMdl), its translation to +1920 (fn_8016F130), y +1924 lowered by a constant when the byte +1988 is set) */
static void nk_vf2F4(GM_CTX) {
    I2_FN(0x80A73230u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3) + 1352);
    NV_R(30, R(3));
    R(3) = R(31);
    BL(0x80A73254u, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    R(4) = 0x80B00000u;
    R(3) = sp + 8;
    R(4) = NK_DATA_DD58;
    BL(0x80A73268u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    R(4) = R(3);
    CR0(ctx, R(4));
    R(3) = R(31);
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(4) + 12);
    } else {
        R(4) = 0;
    }
    R(5) = sp + 16;
    BL(0x80A73288u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = sp + 16;
    R(4) = R(30) + 1920;
    BL(0x80A73294u, hle_fn_8016F130);
    R(0) = gm_u8(R(30) + 1988);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(1, R(30) + 1924);
        LFS(0, NK_RO_350C);
        FS(0, F(1) - F(0));
        STFS(R(30) + 1924, 0);
    }
}

/* 0x80A732D0: vf2C8 (vtable + 0x2C8) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, noko_hit_enemy_turn_732d0: slot +712 shared by daEnNoko_c and the class 0x80B02BB4, contact with the actor r4: when the other's vfunc +1012 (this, 0) and this one's vfunc +776 agree, turns away with fn_3_D05A0 and returns 1, else 0) */
static void nk_vf2C8(GM_CTX) {
    I2_FN(0x80A732D0u);
    R(5) = 0;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(4) = R(30);
    R(12) = gm_u32(R(12) + 1012);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A73308u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + FB_VTABLE);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 776);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A73324u; ppc_call_indirect(ctx, base, ctx->ctr); }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = R(31);
            BL(0x80A73338u, hle_fn_3_D05A0);
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80A73360: vf308 (vtable + 0x308) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, noko_ret1_73360: daEnNoko_c slot +776: returns 1) */
static void nk_vf308(GM_CTX) {
    R(3) = 1;
}

/* 0x80A73370: (gm_en_enemies.c, noko_turn_from_73370: daEnNoko_c: the direction from the actor r4 to this (getTrgToSrcDir_Main on their x plus +208); 0 when it equals the direction +840 or the low byte of +1916 is 0; else stores it, rot.y from the table 0x80AD34FC, negates the u16 +2216, calls the vfunc +780 and returns 1) */
static void nk_turnFrom(GM_CTX) {
    I2_FN(0x80A73370u);
    int skip_80A733C8 = 0;
    NV_R(31, R(3));
    LFS(3, R(3) + AC_POS_X);
    LFS(2, R(3) + 208);
    LFS(1, R(4) + AC_POS_X);
    LFS(0, R(4) + 208);
    FS(2, F(3) + F(2));
    FS(1, F(1) + F(0));
    BL(0x80A733A0u, hle_fn_80064A30);
    R(0) = gm_u8(R(31) + 840);
    R(6) = R(3) & 0xFFu;
    R(3) = gm_u32(R(31) + 1916);
    cr_cmp_u(ctx, 0, R(0), R(6));
    R(0) = R(3) & 0xFFu;
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) skip_80A733C8 = 1;
    }
    if (!skip_80A733C8) {
        R(3) = 0;
        return;
    }
    R(3) = (uint32_t)gm_s16(R(31) + 2216);
    R(4) = 0x80AD0000u;
    R(5) = rotl32(R(6), 1) & 0x1FEu;
    gm_set_u8(R(31) + 840, R(6));
    R(4) = NK_RO_34FC;
    R(0) = rotl32(R(3), 1) & 0xFFFFFFFEu;
    R(0) = R(3) - R(0);
    R(4) = (uint32_t)gm_s16(R(4) + R(5));
    gm_set_u16(R(31) + AC_ANGLE_Y, R(4));
    R(3) = R(31);
    gm_set_u16(R(31) + 2216, R(0));
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 780);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A73404u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A73420: (by use) calls set */
static void nk_f3420(GM_CTX) {
    I2_FN(0x80A73420u);
    R(5) = 0x10000u;
    R(11) = 1;
    R(10) = 24576;
    R(12) = R(5) - 16384;
    R(9) = R(5) - 28672;
    NV_R(31, 0);
    R(8) = -16384;
    R(0) = 16384;
    gm_set_u32(R(3) + 1556, R(31));
    R(4) = R(3);
    R(5) = R(3) + 1568;
    R(6) = R(3) + 1556;
    gm_set_u32(R(3) + 1560, R(31));
    R(7) = R(3) + 1584;
    gm_set_u32(R(3) + 1564, R(12));
    gm_set_u32(R(3) + 1584, R(11));
    gm_set_u32(R(3) + 1588, R(10));
    gm_set_u32(R(3) + 1592, R(9));
    gm_set_u32(R(3) + 1596, R(10));
    gm_set_u32(R(3) + 1568, R(11));
    gm_set_u32(R(3) + 1572, R(8));
    gm_set_u32(R(3) + 1576, R(0));
    gm_set_u32(R(3) + 1580, R(31));
    R(3) = R(3) + 492;
    BL(0x80A73494u, set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c_8006D090);
}

/* 0x80A734B0: vf30C (vtable + 0x30C) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, noko_wall_turn_734b0: daEnNoko_c slot +780: in Turn 0x80B19350 it changes to Walk 0x80B19310, otherwise negates speed.x +232) */
static void nk_vf30C(GM_CTX) {
    I2_FN(0x80A734B0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A734D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = NK_BSS_9350;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A734F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = NK_BSS_9310;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A7351Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        LFS(0, R(31) + AC_SPEED_X);
        FU(0) = FU(0) ^ 0x8000000000000000ull;
        STFS(R(31) + AC_SPEED_X, 0);
    }
}

/* 0x80A73540: vf2E4 (vtable + 0x2E4) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, noko_turn_step_73540: slot +744 shared by daEnNoko_c and the class 0x80B02BB4: with the direction and step from the vfunc +772 adds the step to rot.y +258; once its magnitude reaches the target angle 0x80AD34FC[direction] it is snapped there and 1 returned, else 0) */
static void nk_vf2E4(GM_CTX) {
    I2_FN(0x80A73540u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 12;
    R(5) = sp + 8;
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 772);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A73574u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = (uint32_t)gm_s16(R(29) + AC_ANGLE_Y);
    R(3) = 0x80AD0000u;
    R(0) = (uint32_t)(int16_t)gm_u16(sp + 8);
    R(3) = NK_RO_34FC;
    R(0) = R(4) + R(0);
    gm_set_u16(R(29) + AC_ANGLE_Y, R(0));
    R(0) = gm_u32(sp + 12);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    NV_R(30, (uint32_t)gm_s16(R(3) + R(0)));
    R(3) = R(30);
    BL(0x80A735A0u, abs_802DE514);
    NV_R(31, R(3));
    R(3) = (uint32_t)gm_s16(R(29) + AC_ANGLE_Y);
    BL(0x80A735ACu, abs_802DE514);
    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(31));
    if (!CR_BIT(ctx, 0)) {
        gm_set_u16(R(29) + AC_ANGLE_Y, R(30));
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x80A735E0: vf304 (vtable + 0x304) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, noko_turn_params_735e0: daEnNoko_c slot +772: *r4 = the direction +840, *r5 = the s16 0x80AD34F8[direction]) */
static void nk_vf304(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(3) = 0x80AD0000u;
    gm_set_u32(R(4) + 0, R(0));
    R(3) = NK_RO_34F8;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = (uint32_t)gm_s16(R(3) + R(0));
    gm_set_u16(R(5) + 0, R(0));
}

/* 0x80A73600: (gm_en_enemies.c, noko_set_pos_z_73600: daEnNoko_c: pos.z +180 = +2244 plus the layer table 0x8042BB20[+913] when +911 is 0, else a constant) */
static void nk_setPosZ(GM_CTX) {
    R(0) = gm_u8(R(3) + 911);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 913);
        R(4) = D_8042BB20;
        LFS(1, R(3) + 2244);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(0, R(4) + R(0));
        FS(0, F(1) + F(0));
        STFS(R(3) + AC_POS_Z, 0);
        return;
    }
    R(4) = 0x80AD0000u;
    LFS(0, NK_RO_352C);
    STFS(R(3) + AC_POS_Z, 0);
}

/* 0x80A73640: (gm_en_enemies.c, noko_check_side_units_73640: daEnNoko_c: the unit type and kind at the centre +356/+360 offset by +-364 (getUnitType/getUnitKind, layer +911); when either side has type bit 0x400 with kind 2 or more, +487 = 1 on layer +913 0 else 2; otherwise +487 = 3) */
static void nk_checkSideUnits(GM_CTX) {
    I2_FN(0x80A73640u);
    int skip_80A73704 = 0;
    int skip_80A73728 = 0;
    NV_R(28, R(3));
    LFS(2, R(3) + 356);
    LFS(1, R(3) + AC_POS_X);
    LFS(3, R(3) + 360);
    LFS(0, R(3) + AC_POS_Y);
    FS(30, F(1) + F(2));
    LFS(31, R(3) + 364);
    FS(29, F(0) + F(3));
    R(3) = gm_u8(R(3) + 911);
    FS(1, F(30) + F(31));
    FU(2) = FU(29);
    BL(0x80A736A4u, hle_getUnitType__5dBc_cFffUc);
    FU(2) = FU(29);
    NV_R(29, R(3));
    FS(1, F(30) + F(31));
    R(3) = gm_u8(R(28) + 911);
    BL(0x80A736B8u, hle_getUnitKind__5dBc_cFffUc);
    FU(2) = FU(29);
    NV_R(30, R(3) & 0xFFu);
    FS(1, F(30) - F(31));
    R(3) = gm_u8(R(28) + 911);
    BL(0x80A736CCu, hle_getUnitType__5dBc_cFffUc);
    FU(2) = FU(29);
    NV_R(31, R(3));
    FS(1, F(30) - F(31));
    R(3) = gm_u8(R(28) + 911);
    BL(0x80A736E0u, hle_getUnitKind__5dBc_cFffUc);
    R(0) = R(29) & 0x400u;
    CR0(ctx, R(0));
    R(3) = R(3) & 0xFFu;
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_u(ctx, 0, R(30), 0x2u);
        if (!CR_BIT(ctx, 0)) skip_80A73704 = 1;
    }
    if (!skip_80A73704) {
        R(0) = R(31) & 0x400u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) skip_80A73728 = 1;
        if (!skip_80A73728) {
            cr_cmp_u(ctx, 0, R(3), 0x2u);
            if (CR_BIT(ctx, 0)) skip_80A73728 = 1;
        }
    }
    if (!skip_80A73728) {
        R(0) = gm_u8(R(28) + 913);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = 1;
            gm_set_u8(R(28) + 487, R(0));
            return;
        }
        R(0) = 2;
        gm_set_u8(R(28) + 487, R(0));
        return;
    }
    R(0) = 3;
    gm_set_u8(R(28) + 487, R(0));
}

/* 0x80A73770: vf31C (vtable + 0x31C) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, noko_turn_dance_angle_73770: daEnNoko_c slot +796: SmoothRotation of the s16 +2216 toward 0x80AD3530[direction +840] with step 1024; a tail call) */
static void nk_vf31C(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(4) = NK_RO_3530;
    R(5) = 1024;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(3) = R(3) + 2216;
    R(4) = (uint32_t)gm_s16(R(4) + R(0));
    hle_SmoothRotation__FPsss(ctx, base); return;
}

/* 0x80A73790: CreateIceActors (vtable + 0x22C) (dEn_c's slot: CreateIceActors) - (gm_en_enemies.c, noko_create_ice_73790: slot +556 shared by daEnNoko_c and the class 0x80B02BB4, freezing: builds one ice record at the position, raised and sized by constants when the state manager's vfunc +60 state is BgmDance 0x80B19410, else with the y offset 0x80AD35D8[+1916] and the kind 0x80AD35D0[+1916]; dIceMng_c::createIce on +1156 with 1, the record array destroyed; returns createIce's result) */
static void nk_CreateIceActors(GM_CTX) {
    I2_FN(0x80A73790u);
    gptr sp = gm_frame_sp;
    NV_R(31, NK_RO_3498);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 60);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A737C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = NK_BSS_9410;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A737DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(3, NK_RO_3548);
        R(6) = 1;
        LFS(2, R(30) + AC_POS_Z);
        LFS(1, R(30) + AC_POS_Y);
        FS(5, F(3) + F(2));
        LFS(0, NK_RO_354C);
        LFS(3, R(30) + AC_POS_X);
        FS(4, F(1) - F(0));
        LFS(2, NK_RO_3550);
        LFS(1, NK_RO_3500);
        LFS(0, NK_RO_3554);
        STFS(sp + 20, 3);
        STFS(sp + 24, 4);
        STFS(sp + 28, 5);
        STFS(sp + 8, 2);
        STFS(sp + 12, 1);
        STFS(sp + 16, 0);
    } else {
        R(0) = gm_u32(R(30) + 1916);
        R(3) = NK_RO_3540;
        LFS(1, NK_RO_3550);
        R(4) = NK_RO_3538;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(4, R(30) + AC_POS_Z);
        LFS(2, R(30) + AC_POS_Y);
        LFS(0, R(3) + R(0));
        LFS(3, R(30) + AC_POS_X);
        FS(2, F(2) + F(0));
        LFS(0, NK_RO_3500);
        STFS(sp + 20, 3);
        R(6) = gm_u32(R(4) + R(0));
        STFS(sp + 24, 2);
        STFS(sp + 28, 4);
        STFS(sp + 8, 1);
        STFS(sp + 12, 0);
        STFS(sp + 16, 1);
    }
    R(0) = 0;
    gm_set_u32(sp + 36, R(0));
    LFS(3, sp + 20);
    R(3) = R(30) + 1156;
    gm_set_u32(sp + 40, R(0));
    R(4) = sp + 32;
    LFS(2, sp + 24);
    R(5) = 1;
    gm_set_u32(sp + 44, R(0));
    LFS(1, sp + 28);
    gm_set_u32(sp + 48, R(0));
    LFS(6, sp + 8);
    gm_set_u32(sp + 52, R(0));
    LFS(5, sp + 12);
    gm_set_u32(sp + 56, R(0));
    LFS(4, sp + 16);
    gm_set_u32(sp + 60, R(0));
    LFS(0, NK_RO_3504);
    gm_set_u32(sp + 64, R(0));
    gm_set_u32(sp + 68, R(0));
    gm_set_u32(sp + 72, R(0));
    gm_set_u32(sp + 76, R(0));
    gm_set_u32(sp + 80, R(0));
    gm_set_u32(sp + 84, R(0));
    gm_set_u32(sp + 88, R(0));
    gm_set_u32(sp + 32, R(6));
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
    BL(0x80A73918u, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    R(4) = 0x809B0000u;
    NV_R(31, R(3));
    R(3) = sp + 32;
    R(5) = 60;
    R(4) = D_809AE280;
    R(6) = 1;
    BL(0x80A73934u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x80A73950: vf2CC (vtable + 0x2CC) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, noko_vcall_2cc_73950: daEnNoko_c slot +716: 0 when settings bit 0x10 is set, else a tail call to the base fn_8003AA60) */
static void nk_vf2CC(GM_CTX) {
    R(0) = gm_u32(R(3) + 4);
    R(0) = rotl32(R(0), 28) & 0x1u;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    fn_8003AA60(ctx, base); return;
}

/* 0x80A7396C: (by use) no calls */
static void nk_f396C(GM_CTX) {
}

/* 0x80A73970: vf23C (vtable + 0x23C) (dEn_c's slot: _vf23C) */
static void nk_vf23C(GM_CTX) {
    I2_FN(0x80A73970u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A73998u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80353A24;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A739B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A739D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = D_80358004;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A739ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + 1916);
            R(3) = 0x80AD0000u;
            LFS(1, R(31) + AC_SPEED_X);
            R(4) = 1;
            LFS(0, NK_RO_3504);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            gm_set_u32(R(31) + 2212, R(4));
            STFS(R(31) + 2232, 1);
            STFS(R(31) + AC_SPEED_X, 0);
            STFS(R(31) + AC_SPEED_Y, 0);
            STFS(R(31) + AC_SPEED_Z, 0);
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(4) = 0x80350000u;
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = D_803539E4;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A73A4Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                R(4) = 0x80AD0000u;
                R(3) = R(31) + 2108;
                LFS(1, NK_RO_3548);
                BL(0x80A73A60u, hle_setUpdateRate__Q23m3d6banm_cFf);
            }
        }
    }
}

/* 0x80A73A80: vf240 (vtable + 0x240) (dEn_c's slot: _vf240) */
static void nk_vf240(GM_CTX) {
    I2_FN(0x80A73A80u);
    R(4) = 0;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1916);
    gm_set_u32(R(3) + 2212, R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80AD0000u;
        R(3) = R(3) + 2108;
        LFS(1, NK_RO_3500);
        BL(0x80A73AB8u, hle_setUpdateRate__Q23m3d6banm_cFf);
        LFS(0, R(31) + 2232);
        STFS(R(31) + AC_SPEED_X, 0);
    }
}

/* 0x80A73AE0: (gm_en_enemies.c, noko_get_actor121_float_73ae0: searches for an actor of profile 121 (fBase_c::search) and returns its float +916, or a constant 0x80AD3504 when there is none) */
static void nk_getActor121Float(GM_CTX) {
    I2_FN(0x80A73AE0u);
    R(3) = 121;
    R(4) = 0;
    BL(0x80A73AF8u, hle_search__7fBase_cF6ActorsP7fBase_c);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(1, NK_RO_3504);
    } else {
        LFS(1, R(3) + 916);
    }
}

/* 0x80A73B20: (gm_en_enemies.c, noko_set_anim_73b20: daEnNoko_c: the anmChr named r4 from the file +2040 bound to the model +2044 through +2108 with the play mode r5, at the rate f1) */
static void nk_setAnim(GM_CTX) {
    I2_FN(0x80A73B20u);
    gptr sp = gm_frame_sp;
    FU(31) = FU(1);
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(3) + 2040;
    BL(0x80A73B4Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(6) = R(31);
    R(3) = R(30) + 2108;
    R(4) = R(30) + 2044;
    R(5) = sp + 8;
    BL(0x80A73B64u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FU(1) = FU(31);
    R(3) = R(30) + 2044;
    R(4) = R(30) + 2108;
    BL(0x80A73B74u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
}

/* 0x80A73B90: (by use) calls GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc, bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb, bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf */
static void nk_f3B90(GM_CTX) {
    I2_FN(0x80A73B90u);
    gptr sp = gm_frame_sp;
    FU(31) = FU(1);
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(3) + 1348;
    BL(0x80A73BBCu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(6) = R(31);
    R(3) = R(30) + 1416;
    R(4) = R(30) + 1352;
    R(5) = sp + 8;
    BL(0x80A73BD4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    FU(1) = FU(31);
    R(3) = R(30) + 1352;
    R(4) = R(30) + 1416;
    BL(0x80A73BE4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
}

/* 0x80A73C00: (gm_en_enemies.c, noko_ground_ahead_73c00: daEnNoko_c: probes the point ahead (x + 0x80AD3558[direction]); 0 when the unit kind there is 8; else checkGround downward from it and 1 when ground is found below the probe but no lower than pos.y minus a constant, else 0) */
static void nk_groundAhead(GM_CTX) {
    I2_FN(0x80A73C00u);
    gptr sp = gm_frame_sp;
    NV_R(31, NK_RO_3498);
    R(4) = NK_RO_3558;
    LFS(3, NK_RO_354C);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 840);
    LFS(2, R(3) + AC_POS_Y);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(1, R(3) + AC_POS_X);
    LFS(0, R(4) + R(0));
    FS(3, F(3) + F(2));
    LFS(4, R(3) + AC_POS_Z);
    FS(1, F(1) + F(0));
    LFS(0, NK_RO_3548);
    STFS(sp + 16, 3);
    FS(2, F(2) - F(0));
    STFS(sp + 12, 1);
    STFS(sp + 20, 4);
    R(3) = gm_u8(R(3) + 911);
    BL(0x80A73C64u, hle_getUnitKind__5dBc_cFffUc);
    R(0) = rotl32(R(3), 16) & 0xFFu;
    cr_cmp_u(ctx, 0, R(0), 0x8u);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        LFS(0, NK_RO_3504);
        R(3) = sp + 12;
        STFS(sp + 8, 0);
        R(4) = sp + 8;
        R(6) = 1;
        R(7) = -1;
        R(5) = gm_u8(R(30) + 911);
        BL(0x80A73C98u, checkGround__5dBc_cFPC7mVec3_cPfUcUcSc_800757B0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            LFS(2, sp + 8);
            LFS(0, sp + 16);
            cr_fcmp(ctx, 0, F(2), F(0));
            if (CR_BIT(ctx, 0)) {
                LFS(1, R(30) + AC_POS_Y);
                LFS(0, NK_RO_3560);
                FS(0, F(1) - F(0));
                cr_fcmp(ctx, 0, F(2), F(0));
                if (CR_BIT(ctx, 1)) {
                    R(3) = 1;
                    return;
                }
            }
        }
        R(3) = 0;
    }
}

/* 0x80A73CF0: (gm_en_enemies.c, noko_land_effect_73cf0: daEnNoko_c: an effect at the position, "Wm_en_sndlandsmk_s" when the foot attribute of the background +492 is 12 (sand), else "Wm_en_landsmoke_s") */
static void nk_landEffect(GM_CTX) {
    I2_FN(0x80A73CF0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    LFS(0, NK_RO_3528);
    LFS(2, R(3) + AC_POS_Y);
    LFS(1, R(3) + AC_POS_X);
    R(3) = R(3) + 492;
    STFS(sp + 8, 1);
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
    BL(0x80A73D20u, getFootAttr__5dBc_cFv_80070720);
    R(0) = R(3) & 0xFFFFu;
    cr_cmp_u(ctx, 0, R(0), 0xCu);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80B00000u;
        R(5) = sp + 8;
        R(3) = NK_DATA_DD70;
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        BL(0x80A73D48u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    } else {
        R(3) = 0x80B00000u;
        R(5) = sp + 8;
        R(3) = NK_DATA_DD84;
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        BL(0x80A73D68u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    }
}

/* 0x80A73D80: initializeState_Walk (daEnNoko_c::StateID_Walk) - (gm_en_enemies.c, noko_state_walk_init_73d80: daEnNoko_c StateID_Walk initialise: unless coming from Turn, Walk, WindTurn or the DOL state 0x80353B24 it sets the "walkA" animation (fn_3_D0D50); +1916 = 1, the accelerations +276/+284, the speed and max speed x from 0x80AD34F0[direction], +248/+252, the sensor words +1568..+1580 = 1, -16384, 16384, 0, +2248 = 0) */
static void nk_initializeState_Walk(GM_CTX) {
    I2_FN(0x80A73D80u);
    NV_R(31, NK_RO_3498);
    NV_R(30, NK_BSS_92C0);
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A73DC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = NK_BSS_9350;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A73DD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 44);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A73DF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = NK_BSS_9310;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A73E04u; ppc_call_indirect(ctx, base, ctx->ctr); }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(29) + 916);
            R(3) = R(29) + 916;
            R(12) = gm_u32(R(12) + 44);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A73E20u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = NK_BSS_9390;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A73E34u; ppc_call_indirect(ctx, base, ctx->ctr); }
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(29) + 916);
                R(3) = R(29) + 916;
                R(12) = gm_u32(R(12) + 44);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A73E50u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = D_80353B24;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A73E68u; ppc_call_indirect(ctx, base, ctx->ctr); }
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0x80B00000u;
                    LFS(1, NK_RO_3500);
                    R(3) = R(29);
                    R(5) = 0;
                    R(4) = NK_DATA_DD40;
                    BL(0x80A73E88u, hle_fn_3_D0D50);
                }
            }
        }
    }
    R(3) = gm_u8(R(29) + 840);
    R(5) = 1;
    R(0) = 0;
    LFS(3, NK_RO_3564);
    R(4) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(3) = NK_RO_34F0;
    LFS(4, R(3) + R(4));
    R(4) = -16384;
    LFS(2, NK_RO_3568);
    R(3) = 16384;
    LFS(1, NK_RO_356C);
    LFS(0, NK_RO_3504);
    gm_set_u32(R(29) + 1916, R(5));
    STFS(R(29) + 276, 3);
    STFS(R(29) + 284, 2);
    STFS(R(29) + 244, 4);
    STFS(R(29) + 248, 1);
    STFS(R(29) + 252, 0);
    gm_set_u32(R(29) + 1568, R(5));
    gm_set_u32(R(29) + 1572, R(4));
    gm_set_u32(R(29) + 1576, R(3));
    gm_set_u32(R(29) + 1580, R(0));
    STFS(R(29) + AC_SPEED_X, 4);
    gm_set_u32(R(29) + 2248, R(0));
}

/* 0x80A73F10: finalizeState_Walk (daEnNoko_c::StateID_Walk) - (gm_en_enemies.c, noko_state_walk_final_73f10: daEnNoko_c StateID_Walk finalise: empty) */
static void nk_finalizeState_Walk(GM_CTX) {
}

/* 0x80A73F20: executeState_Walk (daEnNoko_c::StateID_Walk) - (gm_en_enemies.c, noko_state_walk_exec_73f20: daEnNoko_c StateID_Walk execute: plays the animation; a strong value from fn_3_D0D10 (wind) sets the target speed +244 by the direction or, against it, the state WindTurn 0x80B19390; else the walk speed; moves (HandleXSpeed, calcSpeedY, posMove, EnBgCheck); on the ground speed.y = 0 and with +2218 = 1 turns (Turn 0x80B19350) at an edge (fn_3_D0E30); after leaving the ground adds +784 to +1100; a wall on the facing side (+628 bits 21 << direction) also gives Turn) */
static void nk_executeState_Walk(GM_CTX) {
    I2_FN(0x80A73F20u);
    gptr sp = gm_frame_sp;
    int skip_80A73FF4 = 0;
    int skip_80A740AC = 0;
    NV_R(31, R(3));
    NV_R(29, NK_RO_3498);
    R(12) = gm_u32(R(3) + 2044);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 2044;
    { ctx->lr = 0x80A73F58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A73F60u, hle_fn_3_D0D10);
    FU(2) = FU(1) & ~0x8000000000000000ull;
    LFS(0, NK_RO_3570);
    F(2) = frsp(F(2));
    cr_fcmp(ctx, 0, F(2), F(0));
    if (CR_BIT(ctx, 1)) {
        R(3) = 0x80430000u;
        R(4) = gm_u8(R(31) + 840);
        R(3) = D_8042C1A0;
        R(0) = 0x43300000u;
        R(3) = gm_u8(R(3) + R(4));
        gm_set_u32(sp + 8, R(0));
        R(0) = (uint32_t)(int8_t)R(3);
        { uint32_t ea_ = NK_RO_3520; FU(3) = ld64(base, ea_); }
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 12, R(0));
        LFS(0, NK_RO_3504);
        { uint32_t ea_ = sp + 8; FU(2) = ld64(base, ea_); }
        FS(2, F(2) - F(3));
        FS(1, F(2) * F(1));
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            STFS(R(31) + 244, 0);
            skip_80A73FF4 = 1;
        }
        if (!skip_80A73FF4) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = NK_BSS_9390;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A73FD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    if (!skip_80A73FF4) {
        R(0) = gm_u8(R(31) + 840);
        R(3) = NK_RO_34F0;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(0, R(3) + R(0));
        STFS(R(31) + 244, 0);
    }
    R(3) = R(31);
    BL(0x80A73FFCu, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x80A74004u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A7400Cu, hle_doSpriteMovement);
    R(3) = R(31) + 492;
    BL(0x80A74014u, isFoot__5dBc_cFv_80070CB0);
    NV_R(30, R(3));
    R(3) = R(31);
    BL(0x80A74020u, hle_SomeStrangeModification);
    R(3) = R(31) + 492;
    BL(0x80A74028u, isFoot__5dBc_cFv_80070CB0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 2218);
        LFS(0, NK_RO_3504);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        STFS(R(31) + AC_SPEED_Y, 0);
        if (!CR_BIT(ctx, 2)) skip_80A740AC = 1;
        if (!skip_80A740AC) {
            R(3) = R(31);
            BL(0x80A7404Cu, hle_fn_3_D0E30);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) skip_80A740AC = 1;
            if (!skip_80A740AC) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(4) = 0x80B20000u;
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = NK_BSS_9350;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A74070u; ppc_call_indirect(ctx, base, ctx->ctr); }
                return;
            }
        }
    }
    if (!skip_80A740AC) {
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(31) + 1117);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                LFS(1, R(31) + AC_SPEED_Y);
                LFS(0, NK_RO_3504);
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    LFS(1, R(31) + 1100);
                    LFS(0, R(31) + 784);
                    FS(0, F(1) + F(0));
                    STFS(R(31) + 1100, 0);
                }
            }
        }
    }
    R(0) = gm_u8(R(31) + 840);
    R(3) = 21;
    R(4) = gm_u32(R(31) + 628);
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
    R(0) = R(4) &R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = NK_BSS_9350;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A740E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A74100: vf2A4 (vtable + 0x2A4) (past dEn_c's slots: the class's own) */
static void nk_vf2A4(GM_CTX) {
    I2_FN(0x80A74100u);
    R(4) = 0x80B00000u;
    R(5) = 1;
    R(4) = NK_DATA_DD98;
    NV_R(31, 0x80AD0000u);
    LFS(1, NK_RO_3504);
    NV_R(30, R(3));
    BL(0x80A74130u, hle_fn_3_D0D50);
    R(4) = 0x80B00000u;
    LFS(1, NK_RO_3504);
    R(3) = R(30);
    R(5) = 1;
    R(4) = NK_DATA_DDA0;
    BL(0x80A74148u, hle_fn_3_D0DC0);
    R(0) = 1;
    gm_set_u32(R(30) + 1916, R(0));
    R(3) = R(30);
    BL(0x80A74158u, fn_8003BB40);
}

/* 0x80A74170: vf2AC (vtable + 0x2AC) (past dEn_c's slots: the class's own) */
static void nk_vf2AC(GM_CTX) {
    I2_FN(0x80A74170u);
    NV_R(31, 0x80AD0000u);
    LFS(1, NK_RO_3504);
    NV_R(30, R(3));
    R(3) = R(3) + 1416;
    BL(0x80A74198u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(3) = 0x80AD0000u;
    LFS(1, NK_RO_3504);
    LFS(0, NK_RO_3508);
    STFS(R(30) + 356, 1);
    STFS(R(30) + 364, 0);
}

/* 0x80A741D0: vf2A8 (vtable + 0x2A8) (past dEn_c's slots: the class's own) */
static void nk_vf2A8(GM_CTX) {
    I2_FN(0x80A741D0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 2044);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 2044;
    { ctx->lr = 0x80A741F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1352);
    R(3) = R(31) + 1352;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A7420Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A74214u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A7421Cu, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x80A74224u, hle_SomeStrangeModification);
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80AD0000u;
        LFS(0, NK_RO_3504);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(0) = R(3) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(0, NK_RO_3504);
        STFS(R(31) + AC_SPEED_X, 0);
    }
    R(3) = R(31) + 2108;
    BL(0x80A74254u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80350000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_80353B24;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A74278u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A74290: vf2BC (vtable + 0x2BC) (past dEn_c's slots: the class's own) */
static void nk_vf2BC(GM_CTX) {
    I2_FN(0x80A74290u);
    R(5) = 0x80AD0000u;
    R(4) = NK_DATA_DD40;
    LFS(1, NK_RO_3500);
    R(5) = 0;
    NV_R(31, R(3));
    BL(0x80A742BCu, hle_fn_3_D0D50);
    R(3) = R(31);
    BL(0x80A742C4u, fn_8003BC30);
}

/* 0x80A742E0: vf2C4 (vtable + 0x2C4) (past dEn_c's slots: the class's own) */
static void nk_vf2C4(GM_CTX) {
    fn_8003BC70(ctx, base); return;
}

/* 0x80A742F0: vf2C0 (vtable + 0x2C0) (past dEn_c's slots: the class's own) */
static void nk_vf2C0(GM_CTX) {
    I2_FN(0x80A742F0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 2044);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 2044;
    { ctx->lr = 0x80A74318u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A74320u, fn_8003BC80);
}

/* 0x80A74340: initializeState_Turn (daEnNoko_c::StateID_Turn) - (gm_en_enemies.c, noko_state_turn_init_74340: daEnNoko_c StateID_Turn initialise: flips the direction +840, speed.x and target +244 zeroed, +248 = a constant, +252 = 0) */
static void nk_initializeState_Turn(GM_CTX) {
    R(4) = 0x80AD0000u;
    R(0) = gm_u8(R(3) + 840);
    LFS(1, NK_RO_3504);
    R(4) = 0x80AD0000u;
    LFS(0, NK_RO_356C);
    R(0) = R(0) ^ 0x1u;
    gm_set_u8(R(3) + 840, R(0));
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + 244, 1);
    STFS(R(3) + 248, 0);
    STFS(R(3) + 252, 1);
}

/* 0x80A74370: finalizeState_Turn (daEnNoko_c::StateID_Turn) - (gm_en_enemies.c, noko_state_turn_final_74370: daEnNoko_c StateID_Turn finalise: empty) */
static void nk_finalizeState_Turn(GM_CTX) {
}

/* 0x80A74380: executeState_Turn (daEnNoko_c::StateID_Turn) - (gm_en_enemies.c, noko_state_turn_exec_74380: daEnNoko_c StateID_Turn execute: plays the animation, calcSpeedY, posMove, EnBgCheck (on the ground speed.y = 0), WaterCheck, then the turn step vfunc +740 and, once it is done, the state Walk 0x80B19310) */
static void nk_executeState_Turn(GM_CTX) {
    I2_FN(0x80A74380u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 2044);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 2044;
    { ctx->lr = 0x80A743A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A743B0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A743B8u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x80A743C0u, hle_SomeStrangeModification);
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(0, NK_RO_3504);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(4) = 0x80AD0000u;
    R(3) = R(31);
    LFS(1, NK_RO_3500);
    R(4) = R(31) + 172;
    BL(0x80A743E8u, hle_DoStuffAndMarkDead);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 740);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A743FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = NK_BSS_9310;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A74420u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A74440: initializeState_WindTurn (daEnNoko_c::StateID_WindTurn) */
static void nk_initializeState_WindTurn(GM_CTX) {
    R(4) = 0x80AD0000u;
    R(0) = gm_u8(R(3) + 840);
    LFS(1, NK_RO_3504);
    R(4) = 0x80AD0000u;
    LFS(0, NK_RO_356C);
    R(0) = R(0) ^ 0x1u;
    gm_set_u8(R(3) + 840, R(0));
    STFS(R(3) + AC_SPEED_X, 1);
    STFS(R(3) + 244, 1);
    STFS(R(3) + 248, 0);
    STFS(R(3) + 252, 1);
}

/* 0x80A74470: finalizeState_WindTurn (daEnNoko_c::StateID_WindTurn) */
static void nk_finalizeState_WindTurn(GM_CTX) {
}

/* 0x80A74480: executeState_WindTurn (daEnNoko_c::StateID_WindTurn) */
static void nk_executeState_WindTurn(GM_CTX) {
    I2_FN(0x80A74480u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 2044);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 2044;
    { ctx->lr = 0x80A744A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A744B0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A744B8u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x80A744C0u, hle_SomeStrangeModification);
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(0, NK_RO_3504);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 740);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A744E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A744F0u, hle_fn_3_D0D10);
    FU(1) = FU(1) & ~0x8000000000000000ull;
    R(3) = 0x80AD0000u;
    LFS(0, NK_RO_3574);
    F(1) = frsp(F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    if (CR_BIT(ctx, 0)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = NK_BSS_9350;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A74524u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A74540: initializeState_BlockAppear (daEnNoko_c::StateID_BlockAppear) */
static void nk_initializeState_BlockAppear(GM_CTX) {
    I2_FN(0x80A74540u);
    R(5) = 0x80AD0000u;
    R(4) = NK_DATA_DD40;
    LFS(1, NK_RO_3500);
    R(5) = 0;
    NV_R(31, R(3));
    BL(0x80A7456Cu, hle_fn_3_D0D50);
    R(0) = 40;
    gm_set_u16(R(31) + 1280, R(0));
    R(3) = R(31) + 328;
    BL(0x80A7457Cu, hle_removeFromList__13ActivePhysicsFv);
}

/* 0x80A74590: finalizeState_BlockAppear (daEnNoko_c::StateID_BlockAppear) */
static void nk_finalizeState_BlockAppear(GM_CTX) {
    R(3) = R(3) + 328;
    hle_ActivePhysics_AddToList(ctx, base); return;
}

/* 0x80A745A0: executeState_BlockAppear (daEnNoko_c::StateID_BlockAppear) */
static void nk_executeState_BlockAppear(GM_CTX) {
    R(0) = gm_u16(R(3) + 1280);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) return;
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = NK_BSS_9310;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A745C4: (by use) no calls */
static void nk_f45C4(GM_CTX) {
}

/* 0x80A745D0: initializeState_SpitOut_Ready (daEnNoko_c::StateID_SpitOut_Ready) */
static void nk_initializeState_SpitOut_Ready(GM_CTX) {
    R(0) = gm_u32(R(3) + 4);
    R(4) = 16;
    R(0) = rotl32(R(0), 9) & 0x6u;
    R(3) = R(3) + R(0);
    gm_set_u16(R(3) + 1284, R(4));
}

/* 0x80A745F0: finalizeState_SpitOut_Ready (daEnNoko_c::StateID_SpitOut_Ready) */
static void nk_finalizeState_SpitOut_Ready(GM_CTX) {
}

/* 0x80A74600: executeState_SpitOut_Ready (daEnNoko_c::StateID_SpitOut_Ready) */
static void nk_executeState_SpitOut_Ready(GM_CTX) {
    I2_FN(0x80A74600u);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 872);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(0);
        BL(0x80A7462Cu, hle_search__7fBase_cFUi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(31, R(3));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(30);
            BL(0x80A74640u, hle_Delete__7fBase_cFv);
        } else {
            R(3) = R(30);
            R(4) = R(31);
            BL(0x80A74650u, fn_8003A240);
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A74664u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(3) + 0);
            R(4) = 0x80350000u;
            gm_set_u8(R(30) + 909, R(0));
            R(3) = R(30);
            R(4) = D_80353A64;
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A74688u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A746A0: initializeState_BgmDance (daEnNoko_c::StateID_BgmDance) - (gm_en_enemies.c, noko_state_bgmdance_init_746a0: daEnNoko_c StateID_BgmDance initialise: the dance animation named by 0x80AFDE18[+2260] (mode 1), speed.x = 0, +2252 = 3, +2256 = abs(rot.y) / 3) */
static void nk_initializeState_BgmDance(GM_CTX) {
    I2_FN(0x80A746A0u);
    R(4) = 0x80B00000u;
    R(6) = 0x80AD0000u;
    R(4) = NK_DATA_DDD8;
    LFS(1, NK_RO_3578);
    R(5) = 1;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2260);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x80A746D8u, hle_fn_3_D0D50);
    R(3) = 0x80AD0000u;
    R(0) = 3;
    LFS(0, NK_RO_3504);
    STFS(R(31) + AC_SPEED_X, 0);
    R(3) = (uint32_t)gm_s16(R(31) + AC_ANGLE_Y);
    gm_set_u32(R(31) + 2252, R(0));
    BL(0x80A746F4u, abs_802DE514);
    R(0) = gm_u32(R(31) + 2252);
    R(0) = divw((int32_t)R(3), (int32_t)R(0));
    gm_set_u16(R(31) + 2256, R(0));
}

/* 0x80A74720: finalizeState_BgmDance (daEnNoko_c::StateID_BgmDance) - (gm_en_enemies.c, noko_state_bgmdance_final_74720: daEnNoko_c StateID_BgmDance finalise: empty) */
static void nk_finalizeState_BgmDance(GM_CTX) {
}

/* 0x80A74730: executeState_BgmDance (daEnNoko_c::StateID_BgmDance) - (gm_en_enemies.c, noko_state_bgmdance_exec_74730: daEnNoko_c StateID_BgmDance execute: plays the animation, falls and moves (calcSpeedY, posMove, EnBgCheck, speed.y = 0 on the ground), turns rot.y +258 toward 0 by +2256 for +2252 frames then holds 0, and at the animation's end the state BgmDanceEd 0x80B19450) */
static void nk_executeState_BgmDance(GM_CTX) {
    I2_FN(0x80A74730u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 2044);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 2044;
    { ctx->lr = 0x80A74758u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80A74760u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x80A74768u, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x80A74770u, hle_SomeStrangeModification);
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(0, NK_RO_3504);
        STFS(R(31) + AC_SPEED_Y, 0);
    }
    R(3) = gm_u32(R(31) + 2252);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 1)) {
        R(0) = R(3) - 1;
        gm_set_u32(R(31) + 2252, R(0));
        R(5) = (uint32_t)gm_s16(R(31) + 2256);
        R(3) = R(31) + 258;
        R(4) = 0;
        BL(0x80A747A8u, hle_SmoothRotation__FPsss);
    } else {
        R(0) = 0;
        gm_set_u16(R(31) + AC_ANGLE_Y, R(0));
    }
    R(3) = R(31) + 2108;
    BL(0x80A747BCu, hle_isAnimationDone__Q23m3d6fanm_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = NK_BSS_9450;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A747E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A74800: initializeState_BgmDanceEd (daEnNoko_c::StateID_BgmDanceEd) - (gm_en_enemies.c, noko_state_bgmdanceed_init_74800: daEnNoko_c StateID_BgmDanceEd initialise: the "walkA" animation (mode 1, a constant rate), speed.x = 0, +2252 = 4, +2256 = abs(0x80AD34FC[direction]) / 4) */
static void nk_initializeState_BgmDanceEd(GM_CTX) {
    I2_FN(0x80A74800u);
    R(4) = 0x80B00000u;
    R(5) = 1;
    R(4) = NK_DATA_DD40;
    NV_R(31, NK_RO_3498);
    NV_R(30, R(3));
    LFS(1, NK_RO_354C);
    BL(0x80A74834u, hle_fn_3_D0D50);
    R(0) = gm_u8(R(30) + 840);
    R(4) = 4;
    LFS(0, NK_RO_3504);
    R(3) = NK_RO_34FC;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    STFS(R(30) + AC_SPEED_X, 0);
    R(3) = (uint32_t)gm_s16(R(3) + R(0));
    gm_set_u32(R(30) + 2252, R(4));
    BL(0x80A74858u, abs_802DE514);
    R(0) = gm_u32(R(30) + 2252);
    R(0) = divw((int32_t)R(3), (int32_t)R(0));
    gm_set_u16(R(30) + 2256, R(0));
}

/* 0x80A74880: finalizeState_BgmDanceEd (daEnNoko_c::StateID_BgmDanceEd) - (gm_en_enemies.c, noko_state_bgmdanceed_final_74880: daEnNoko_c StateID_BgmDanceEd finalise: empty) */
static void nk_finalizeState_BgmDanceEd(GM_CTX) {
}

/* 0x80A74890: executeState_BgmDanceEd (daEnNoko_c::StateID_BgmDanceEd) - (gm_en_enemies.c, noko_state_bgmdanceed_exec_74890: daEnNoko_c StateID_BgmDanceEd execute: plays the animation and moves like BgmDance; for +2252 frames turns rot.y toward 0x80AD34FC[direction] by +2256, then sets it exactly and goes to Walk 0x80B19310) */
static void nk_executeState_BgmDanceEd(GM_CTX) {
    I2_FN(0x80A74890u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 2044);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 2044;
    { ctx->lr = 0x80A748BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(30);
    BL(0x80A748C4u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80A748CCu, hle_doSpriteMovement);
    R(3) = R(30);
    BL(0x80A748D4u, hle_SomeStrangeModification);
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(0, NK_RO_3504);
        STFS(R(30) + AC_SPEED_Y, 0);
    }
    R(3) = gm_u32(R(30) + 2252);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 1)) {
        R(0) = gm_u8(R(30) + 840);
        NV_R(31, 0x80AD0000u);
        R(3) = R(3) - 1;
        gm_set_u32(R(30) + 2252, R(3));
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        NV_R(31, NK_RO_34FC);
        R(4) = (uint32_t)gm_s16(R(31) + R(0));
        R(3) = R(30) + 258;
        R(5) = (uint32_t)gm_s16(R(30) + 2256);
        BL(0x80A7491Cu, hle_SmoothRotation__FPsss);
        R(0) = gm_u32(R(30) + 2252);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 1)) {
            R(0) = gm_u8(R(30) + 840);
            R(4) = 0x80B20000u;
            R(3) = R(30);
            R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
            R(4) = NK_BSS_9310;
            R(0) = (uint32_t)gm_s16(R(31) + R(0));
            gm_set_u16(R(30) + AC_ANGLE_Y, R(0));
            R(12) = gm_u32(R(30) + FB_VTABLE);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A74954u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80A74970: (gm_en_enemies.c, noko_head_node_callback_74970: daEnNoko_c's node callback (vtable 0x80AFE120 slot +16, the object at +2576 whose +4 is the koopa): for the node named "head" of the model r6 (GetResNode), copies the node matrix *r5, applies a rotation X of the koopa's s16 +2216 and copies it back) */
static void nk_headNodeCallback(GM_CTX) {
    I2_FN(0x80A74970u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(6);
    BL(0x80A74994u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    R(0) = gm_u32(R(3) + 8);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + R(0);
    } else {
        R(3) = 0;
    }
    R(4) = NK_DATA_DDE4;
    BL(0x80A749B8u, hle_strcmp);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = sp + 16; ctx->xer_ca = R(4) < sp + 0;
        CR0(ctx, R(4));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(31) + 0);
            BL(0x80A749D0u, PSMTXCopy_801C0500);
        }
        R(5) = gm_u32(R(30) + 4);
        R(3) = sp + 16;
        R(4) = sp + 8;
        R(0) = (uint32_t)gm_s16(R(5) + 2216);
        gm_set_u16(sp + 8, R(0));
        BL(0x80A749E8u, hle_applyRotationX__4mMtxFPs);
        R(4) = gm_u32(R(31) + 0);
        R(3) = sp + 16;
        BL(0x80A749F4u, PSMTXCopy_801C0500);
    }
}

/* 0x80A74A10: vf244 (vtable + 0x244) (dEn_c's slot: _vf244) - (gm_en_enemies.c, noko_get_2212_74a10: slot +580 shared by daEnNoko_c and the class 0x80B02BB4: returns the word +2212) */
static void nk_vf244(GM_CTX) {
    R(3) = gm_u32(R(3) + 2212);
}

/* 0x80A74A20: vf328 (vtable + 0x328) (past dEn_c's slots: the class's own) */
static void nk_vf328(GM_CTX) {
}

/* 0x80A74A30: vf2F8 (vtable + 0x2F8) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, noko_shell_tail_effect_74a30: slot +760 shared by daEnNoko_c and the class 0x80B02BB4: the level effect +1616 (vfunc +160) at the point +1920, "Wm_en_shellgreentail" when +2218 is 0, else "Wm_en_shellredtail"; a tail call) */
static void nk_vf2F8(GM_CTX) {
    R(0) = gm_u8(R(3) + 2218);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 1616);
        R(4) = NK_DATA_E444;
        R(6) = R(3) + 1920;
        R(12) = gm_u32(R(12) + 160);
        R(5) = 0;
        R(7) = 0;
        R(8) = 0;
        ctx->ctr = R(12);
        R(3) = R(3) + 1616;
        ppc_call_indirect(ctx, base, ctx->ctr); return;
    }
    R(12) = gm_u32(R(3) + 1616);
    R(4) = NK_DATA_E430;
    R(6) = R(3) + 1920;
    R(12) = gm_u32(R(12) + 160);
    R(5) = 0;
    R(7) = 0;
    R(8) = 0;
    ctx->ctr = R(12);
    R(3) = R(3) + 1616;
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A74AA0: vf2E0 (vtable + 0x2E0) (past dEn_c's slots: the class's own) */
static void nk_vf2E0(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = NK_BSS_9310;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A74AC0: vf300 (vtable + 0x300) (past dEn_c's slots: the class's own) */
static void nk_vf300(GM_CTX) {
    R(5) = 0x80AD0000u;
    R(4) = R(3) + 172;
    LFS(1, NK_RO_3500);
    hle_DoStuffAndMarkDead(ctx, base); return;
}

/* 0x80A74AD0: vf2D0 (vtable + 0x2D0) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, noko_wall_hit_74ad0: daEnNoko_c slot +720: in Walk 0x80B19310 changes to Turn 0x80B19350) */
static void nk_vf2D0(GM_CTX) {
    I2_FN(0x80A74AD0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A74AF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = NK_BSS_9310;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A74B10u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = NK_BSS_9350;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A74B3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A74B50: vf5C (vtable + 0x5C) (dEn_c's slot: _vf5C) - (gm_en_enemies.c, noko_vcall_310_74b50: slot +92 shared by daEnNoko_c and the class 0x80B02BB4: a tail call to the vfunc +784, the model matrix) */
static void nk_vf5C(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 784);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A74B60: dtor (vtable + 0x48) - (gm_en_enemies.c, noko_dtor_74b60: daEnNoko_c destructor: the level effect +2264 cleaned up and destroyed, the anmTexPat_c +2168, anim +2108, model +2044, heap allocator +2012, then the DOL base destructor fn_80038080; freed when r4 > 0) */
static void nk_dtor(GM_CTX) {
    I2_FN(0x80A74B60u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(31) = a_ + 0x8D8u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0x80330000u;
                R(3) = R(31);
                R(4) = D_80329958;
                gm_set_u32(R(31) + 0, R(4));
                BL(0x80A74BA8u, cleanup__Q23mEf13levelEffect_cFv_8016D4B0);
                cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(31);
                    R(4) = 0;
                    BL(0x80A74BBCu, hle___dt__Q23EGG6EffectFv);
                }
            }
        }
        R(3) = R(29) + 2168;
        R(4) = -1;
        BL(0x80A74BC8u, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(29); R(3) = a_ + 0x83Cu; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A74BD8u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(29) + 2044;
        R(4) = -1;
        BL(0x80A74BE4u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 2012;
        R(4) = -1;
        BL(0x80A74BF0u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x80A74BFCu, fn_80038080);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80A74C0Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80A74C30: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, noko_static_init_74c30: static initialiser of daEnNoko_c: its state objects BlockAppear 0x80B192D0, Walk 0x80B19310, Turn 0x80B19350, WindTurn 0x80B19390, SpitOut_Ready 0x80B193D0, BgmDance 0x80B19410, BgmDanceEd 0x80B19450 from the function table 0x80AFE16C, and the virtual states Wakeup 0x80B1948C and WakeupTurn 0x80B194CC on DOL states, each named (0x80AFE2B0..) and registered for destruction) */
static void nk_staticInit(GM_CTX) {
    I2_FN(0x80A74C30u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B00000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, NK_PROFILE);
    R(3) = NK_PTMF;
    NV_R(26, gm_u32(NK_PTMF));
    R(6) = NK_PTMF + 12;
    R(5) = NK_PTMF + 24;
    R(12) = gm_u32(NK_PTMF + 4);
    NV_R(28, NK_BSS_92C0);
    R(11) = gm_u32(NK_PTMF + 8);
    R(4) = NK_STR_BLOCKAPPEAR;
    R(10) = gm_u32(NK_PTMF + 12);
    R(3) = NK_BSS_92D0;
    R(9) = gm_u32(NK_PTMF + 16);
    R(8) = gm_u32(NK_PTMF + 20);
    R(7) = gm_u32(NK_PTMF + 24);
    R(6) = gm_u32(NK_PTMF + 28);
    R(0) = gm_u32(NK_PTMF + 32);
    gm_set_u32(sp + 296, R(26));
    gm_set_u32(sp + 300, R(12));
    gm_set_u32(sp + 304, R(11));
    gm_set_u32(sp + 308, R(10));
    gm_set_u32(sp + 312, R(9));
    gm_set_u32(sp + 316, R(8));
    gm_set_u32(sp + 320, R(7));
    gm_set_u32(sp + 324, R(6));
    gm_set_u32(sp + 328, R(0));
    BL(0x80A74CB4u, hle___ct__12dStateBase_cFPCc);
    NV_R(31, 0x80B00000u);
    R(3) = NK_BSS_92D0;
    NV_R(26, gm_u32(sp + 320));
    NV_R(31, NK_DATA_E3FC);
    R(12) = gm_u32(sp + 324);
    NV_R(30, 0x80A70000u);
    R(11) = gm_u32(sp + 328);
    R(4) = D_80A75340;
    R(10) = gm_u32(sp + 308);
    R(5) = NK_BSS_92C0;
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
    gm_set_u32(NK_BSS_92D0, R(31));
    gm_set_u32(NK_BSS_92DC, R(26));
    gm_set_u32(NK_BSS_92E0, R(12));
    gm_set_u32(NK_BSS_92E4, R(11));
    gm_set_u32(NK_BSS_92E8, R(10));
    gm_set_u32(NK_BSS_92EC, R(9));
    gm_set_u32(NK_BSS_92F0, R(8));
    gm_set_u32(NK_BSS_92F4, R(7));
    gm_set_u32(NK_BSS_92F8, R(6));
    gm_set_u32(NK_BSS_92FC, R(0));
    BL(0x80A74D1Cu, __register_global_object_809A2E40);
    R(3) = NK_PTMF + 36;
    R(6) = NK_PTMF + 48;
    R(5) = NK_PTMF + 60;
    NV_R(26, gm_u32(NK_PTMF + 36));
    R(12) = gm_u32(NK_PTMF + 40);
    R(4) = NK_STR_WALK;
    R(11) = gm_u32(NK_PTMF + 44);
    R(3) = NK_BSS_9310;
    R(10) = gm_u32(NK_PTMF + 48);
    R(9) = gm_u32(NK_PTMF + 52);
    R(8) = gm_u32(NK_PTMF + 56);
    R(7) = gm_u32(NK_PTMF + 60);
    R(6) = gm_u32(NK_PTMF + 64);
    R(0) = gm_u32(NK_PTMF + 68);
    gm_set_u32(sp + 260, R(26));
    gm_set_u32(sp + 264, R(12));
    gm_set_u32(sp + 268, R(11));
    gm_set_u32(sp + 272, R(10));
    gm_set_u32(sp + 276, R(9));
    gm_set_u32(sp + 280, R(8));
    gm_set_u32(sp + 284, R(7));
    gm_set_u32(sp + 288, R(6));
    gm_set_u32(sp + 292, R(0));
    BL(0x80A74D7Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = NK_BSS_9310;
    NV_R(26, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = D_80A75340;
    R(11) = gm_u32(sp + 292);
    R(5) = NK_BSS_9300;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
    gm_set_u32(NK_BSS_9310, R(31));
    gm_set_u32(NK_BSS_931C, R(26));
    gm_set_u32(NK_BSS_9320, R(12));
    gm_set_u32(NK_BSS_9324, R(11));
    gm_set_u32(NK_BSS_9328, R(10));
    gm_set_u32(NK_BSS_932C, R(9));
    gm_set_u32(NK_BSS_9330, R(8));
    gm_set_u32(NK_BSS_9334, R(7));
    gm_set_u32(NK_BSS_9338, R(6));
    gm_set_u32(NK_BSS_933C, R(0));
    BL(0x80A74DD8u, __register_global_object_809A2E40);
    R(3) = NK_PTMF + 72;
    R(6) = NK_PTMF + 84;
    R(5) = NK_PTMF + 96;
    NV_R(26, gm_u32(NK_PTMF + 72));
    R(12) = gm_u32(NK_PTMF + 76);
    R(4) = NK_STR_TURN;
    R(11) = gm_u32(NK_PTMF + 80);
    R(3) = NK_BSS_9350;
    R(10) = gm_u32(NK_PTMF + 84);
    R(9) = gm_u32(NK_PTMF + 88);
    R(8) = gm_u32(NK_PTMF + 92);
    R(7) = gm_u32(NK_PTMF + 96);
    R(6) = gm_u32(NK_PTMF + 100);
    R(0) = gm_u32(NK_PTMF + 104);
    gm_set_u32(sp + 224, R(26));
    gm_set_u32(sp + 228, R(12));
    gm_set_u32(sp + 232, R(11));
    gm_set_u32(sp + 236, R(10));
    gm_set_u32(sp + 240, R(9));
    gm_set_u32(sp + 244, R(8));
    gm_set_u32(sp + 248, R(7));
    gm_set_u32(sp + 252, R(6));
    gm_set_u32(sp + 256, R(0));
    BL(0x80A74E38u, hle___ct__12dStateBase_cFPCc);
    R(3) = NK_BSS_9350;
    NV_R(26, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = D_80A75340;
    R(11) = gm_u32(sp + 256);
    R(5) = NK_BSS_9340;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(NK_BSS_9350, R(31));
    gm_set_u32(NK_BSS_935C, R(26));
    gm_set_u32(NK_BSS_9360, R(12));
    gm_set_u32(NK_BSS_9364, R(11));
    gm_set_u32(NK_BSS_9368, R(10));
    gm_set_u32(NK_BSS_936C, R(9));
    gm_set_u32(NK_BSS_9370, R(8));
    gm_set_u32(NK_BSS_9374, R(7));
    gm_set_u32(NK_BSS_9378, R(6));
    gm_set_u32(NK_BSS_937C, R(0));
    BL(0x80A74E94u, __register_global_object_809A2E40);
    R(3) = NK_PTMF + 108;
    R(6) = NK_PTMF + 120;
    R(5) = NK_PTMF + 132;
    NV_R(26, gm_u32(NK_PTMF + 108));
    R(12) = gm_u32(NK_PTMF + 112);
    R(4) = NK_STR_WINDTURN;
    R(11) = gm_u32(NK_PTMF + 116);
    R(3) = NK_BSS_9390;
    R(10) = gm_u32(NK_PTMF + 120);
    R(9) = gm_u32(NK_PTMF + 124);
    R(8) = gm_u32(NK_PTMF + 128);
    R(7) = gm_u32(NK_PTMF + 132);
    R(6) = gm_u32(NK_PTMF + 136);
    R(0) = gm_u32(NK_PTMF + 140);
    gm_set_u32(sp + 188, R(26));
    gm_set_u32(sp + 192, R(12));
    gm_set_u32(sp + 196, R(11));
    gm_set_u32(sp + 200, R(10));
    gm_set_u32(sp + 204, R(9));
    gm_set_u32(sp + 208, R(8));
    gm_set_u32(sp + 212, R(7));
    gm_set_u32(sp + 216, R(6));
    gm_set_u32(sp + 220, R(0));
    BL(0x80A74EF4u, hle___ct__12dStateBase_cFPCc);
    R(3) = NK_BSS_9390;
    NV_R(26, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = D_80A75340;
    R(11) = gm_u32(sp + 220);
    R(5) = NK_BSS_9380;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(NK_BSS_9390, R(31));
    gm_set_u32(NK_BSS_939C, R(26));
    gm_set_u32(NK_BSS_93A0, R(12));
    gm_set_u32(NK_BSS_93A4, R(11));
    gm_set_u32(NK_BSS_93A8, R(10));
    gm_set_u32(NK_BSS_93AC, R(9));
    gm_set_u32(NK_BSS_93B0, R(8));
    gm_set_u32(NK_BSS_93B4, R(7));
    gm_set_u32(NK_BSS_93B8, R(6));
    gm_set_u32(NK_BSS_93BC, R(0));
    BL(0x80A74F50u, __register_global_object_809A2E40);
    R(3) = NK_PTMF + 144;
    R(6) = NK_PTMF + 156;
    R(5) = NK_PTMF + 168;
    NV_R(26, gm_u32(NK_PTMF + 144));
    R(12) = gm_u32(NK_PTMF + 148);
    R(4) = NK_STR_SPITOUT_READY;
    R(11) = gm_u32(NK_PTMF + 152);
    R(3) = NK_BSS_93D0;
    R(10) = gm_u32(NK_PTMF + 156);
    R(9) = gm_u32(NK_PTMF + 160);
    R(8) = gm_u32(NK_PTMF + 164);
    R(7) = gm_u32(NK_PTMF + 168);
    R(6) = gm_u32(NK_PTMF + 172);
    R(0) = gm_u32(NK_PTMF + 176);
    gm_set_u32(sp + 152, R(26));
    gm_set_u32(sp + 156, R(12));
    gm_set_u32(sp + 160, R(11));
    gm_set_u32(sp + 164, R(10));
    gm_set_u32(sp + 168, R(9));
    gm_set_u32(sp + 172, R(8));
    gm_set_u32(sp + 176, R(7));
    gm_set_u32(sp + 180, R(6));
    gm_set_u32(sp + 184, R(0));
    BL(0x80A74FB0u, hle___ct__12dStateBase_cFPCc);
    R(3) = NK_BSS_93D0;
    NV_R(26, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = D_80A75340;
    R(11) = gm_u32(sp + 184);
    R(5) = NK_BSS_93C0;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(NK_BSS_93D0, R(31));
    gm_set_u32(NK_BSS_93DC, R(26));
    gm_set_u32(NK_BSS_93E0, R(12));
    gm_set_u32(NK_BSS_93E4, R(11));
    gm_set_u32(NK_BSS_93E8, R(10));
    gm_set_u32(NK_BSS_93EC, R(9));
    gm_set_u32(NK_BSS_93F0, R(8));
    gm_set_u32(NK_BSS_93F4, R(7));
    gm_set_u32(NK_BSS_93F8, R(6));
    gm_set_u32(NK_BSS_93FC, R(0));
    BL(0x80A7500Cu, __register_global_object_809A2E40);
    R(3) = NK_PTMF + 180;
    R(6) = NK_PTMF + 192;
    R(5) = NK_PTMF + 204;
    NV_R(26, gm_u32(NK_PTMF + 180));
    R(12) = gm_u32(NK_PTMF + 184);
    R(4) = NK_STR_BGMDANCE;
    R(11) = gm_u32(NK_PTMF + 188);
    R(3) = NK_BSS_9410;
    R(10) = gm_u32(NK_PTMF + 192);
    R(9) = gm_u32(NK_PTMF + 196);
    R(8) = gm_u32(NK_PTMF + 200);
    R(7) = gm_u32(NK_PTMF + 204);
    R(6) = gm_u32(NK_PTMF + 208);
    R(0) = gm_u32(NK_PTMF + 212);
    gm_set_u32(sp + 116, R(26));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80A7506Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = NK_BSS_9410;
    NV_R(26, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = D_80A75340;
    R(11) = gm_u32(sp + 148);
    R(5) = NK_BSS_9400;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(NK_BSS_9410, R(31));
    gm_set_u32(NK_BSS_941C, R(26));
    gm_set_u32(NK_BSS_9420, R(12));
    gm_set_u32(NK_BSS_9424, R(11));
    gm_set_u32(NK_BSS_9428, R(10));
    gm_set_u32(NK_BSS_942C, R(9));
    gm_set_u32(NK_BSS_9430, R(8));
    gm_set_u32(NK_BSS_9434, R(7));
    gm_set_u32(NK_BSS_9438, R(6));
    gm_set_u32(NK_BSS_943C, R(0));
    BL(0x80A750C8u, __register_global_object_809A2E40);
    R(3) = NK_PTMF + 216;
    R(6) = NK_PTMF + 228;
    R(5) = NK_PTMF + 240;
    NV_R(26, gm_u32(NK_PTMF + 216));
    R(12) = gm_u32(NK_PTMF + 220);
    R(4) = NK_STR_BGMDANCEED;
    R(11) = gm_u32(NK_PTMF + 224);
    R(3) = NK_BSS_9450;
    R(10) = gm_u32(NK_PTMF + 228);
    R(9) = gm_u32(NK_PTMF + 232);
    R(8) = gm_u32(NK_PTMF + 236);
    R(7) = gm_u32(NK_PTMF + 240);
    R(6) = gm_u32(NK_PTMF + 244);
    R(0) = gm_u32(NK_PTMF + 248);
    gm_set_u32(sp + 80, R(26));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A75128u, hle___ct__12dStateBase_cFPCc);
    R(3) = NK_BSS_9450;
    NV_R(26, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = D_80A75340;
    R(11) = gm_u32(sp + 112);
    R(5) = NK_BSS_9440;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(NK_BSS_9450, R(31));
    gm_set_u32(NK_BSS_945C, R(26));
    gm_set_u32(NK_BSS_9460, R(12));
    gm_set_u32(NK_BSS_9464, R(11));
    gm_set_u32(NK_BSS_9468, R(10));
    gm_set_u32(NK_BSS_946C, R(9));
    gm_set_u32(NK_BSS_9470, R(8));
    gm_set_u32(NK_BSS_9474, R(7));
    gm_set_u32(NK_BSS_9478, R(6));
    gm_set_u32(NK_BSS_947C, R(0));
    BL(0x80A75184u, __register_global_object_809A2E40);
    R(5) = NK_DATA_E264;
    R(4) = NK_DATA_E270;
    R(3) = NK_DATA_E27C;
    R(11) = gm_u32(NK_DATA_E264);
    R(10) = gm_u32(NK_DATA_E268);
    NV_R(27, NK_STR_WAKEUP);
    R(9) = gm_u32(NK_DATA_E26C);
    R(8) = gm_u32(NK_DATA_E270);
    R(7) = gm_u32(NK_DATA_E274);
    R(6) = gm_u32(NK_DATA_E278);
    R(5) = gm_u32(NK_DATA_E27C);
    R(4) = gm_u32(NK_DATA_E280);
    R(0) = gm_u32(NK_DATA_E284);
    gm_set_u32(sp + 44, R(11));
    gm_set_u32(sp + 48, R(10));
    gm_set_u32(sp + 52, R(9));
    gm_set_u32(sp + 56, R(8));
    gm_set_u32(sp + 60, R(7));
    gm_set_u32(sp + 64, R(6));
    gm_set_u32(sp + 68, R(5));
    gm_set_u32(sp + 72, R(4));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A751E0u, hle_fn_3_D2640);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = NK_BSS_948C;
    BL(0x80A751F0u, hle___ct__12dStateBase_cFPCc);
    R(3) = NK_BSS_948C;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    NV_R(30, 0x80B00000u);
    R(11) = gm_u32(sp + 76);
    NV_R(30, NK_DATA_E3C8);
    R(10) = gm_u32(sp + 56);
    NV_R(31, 0x80A70000u);
    R(9) = gm_u32(sp + 60);
    R(4) = D_80A753A0;
    R(8) = gm_u32(sp + 64);
    R(5) = NK_BSS_9480;
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(NK_BSS_9498, R(27));
    gm_set_u32(NK_BSS_949C, R(12));
    gm_set_u32(NK_BSS_94A0, R(11));
    gm_set_u32(NK_BSS_94A4, R(10));
    gm_set_u32(NK_BSS_94A8, R(9));
    gm_set_u32(NK_BSS_94AC, R(8));
    gm_set_u32(NK_BSS_94B0, R(7));
    gm_set_u32(NK_BSS_94B4, R(6));
    gm_set_u32(NK_BSS_94B8, R(0));
    gm_set_u32(NK_BSS_948C, R(30));
    gm_set_u32(NK_BSS_94BC, R(26));
    BL(0x80A7525Cu, __register_global_object_809A2E40);
    R(5) = NK_DATA_E288;
    R(4) = NK_DATA_E294;
    R(3) = NK_DATA_E2A0;
    R(11) = gm_u32(NK_DATA_E288);
    R(10) = gm_u32(NK_DATA_E28C);
    NV_R(27, NK_STR_WAKEUPTURN);
    R(9) = gm_u32(NK_DATA_E290);
    R(8) = gm_u32(NK_DATA_E294);
    R(7) = gm_u32(NK_DATA_E298);
    R(6) = gm_u32(NK_DATA_E29C);
    R(5) = gm_u32(NK_DATA_E2A0);
    R(4) = gm_u32(NK_DATA_E2A4);
    R(0) = gm_u32(NK_DATA_E2A8);
    gm_set_u32(sp + 8, R(11));
    gm_set_u32(sp + 12, R(10));
    gm_set_u32(sp + 16, R(9));
    gm_set_u32(sp + 20, R(8));
    gm_set_u32(sp + 24, R(7));
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    gm_set_u32(sp + 36, R(4));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A752B8u, hle_fn_3_D2630);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = NK_BSS_94CC;
    BL(0x80A752C8u, hle___ct__12dStateBase_cFPCc);
    R(3) = NK_BSS_94CC;
    NV_R(27, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(4) = D_80A753A0;
    R(11) = gm_u32(sp + 40);
    R(5) = NK_BSS_94C0;
    R(10) = gm_u32(sp + 20);
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(7) = gm_u32(sp + 8);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(NK_BSS_94D8, R(27));
    gm_set_u32(NK_BSS_94DC, R(12));
    gm_set_u32(NK_BSS_94E0, R(11));
    gm_set_u32(NK_BSS_94E4, R(10));
    gm_set_u32(NK_BSS_94E8, R(9));
    gm_set_u32(NK_BSS_94EC, R(8));
    gm_set_u32(NK_BSS_94F0, R(7));
    gm_set_u32(NK_BSS_94F4, R(6));
    gm_set_u32(NK_BSS_94F8, R(0));
    gm_set_u32(NK_BSS_94CC, R(30));
    gm_set_u32(NK_BSS_94FC, R(29));
    BL(0x80A75328u, __register_global_object_809A2E40);
    R(11) = sp + 368;
}

/* 0x80A75400: a state's base StateID (sFStateVirtualID_c: returns lbl_80353B24, 0x80353B24) - (gm_en_enemies.c, noko_base_state_wakeupturn_75400: returns the DOL state 0x80353B24, the base of daEnNoko_c's StateID_WakeupTurn) */
static void nk_superID_WakeupTurn(GM_CTX) {
    R(3) = D_80353B24;
}

/* 0x80A75410: a state's base StateID (sFStateVirtualID_c: returns lbl_80353AA4, 0x80353AA4) - (gm_en_enemies.c, noko_base_state_wakeup_75410: returns the DOL state 0x80353AA4, the base of daEnNoko_c's StateID_Wakeup) */
static void nk_superID_Wakeup(GM_CTX) {
    R(3) = D_80353AA4;
}

/* ================================================================== daEnObakedoor_c (od, linked 0x80A75700-0x80A75B7F) */

/* 0x80A75700: the profile's build (EN_OBAKEDOOR): new daEnObakedoor_c, its constructor inlined - (gm_en_enemies.c, obakedoor_build_75700: build function of the ghost-house door enemy class (vtable 0x80AFE4B8, resources "obj_door_obake"): allocates 1504 bytes, dEn_c constructor, a DOL base vtable 0x80303658, heap allocator +1316, model +1348, anim +1412, +1488 = 0, then the vtable 0x80AFE4B8; returns the object or 0) */
static void od_build(GM_CTX) {
    I2_FN(0x80A75700u);
    R(3) = 1504;
    BL(0x80A75720u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A75730u, hle___ct__5dEn_cFv);
        R(4) = 0x80300000u;
        R(3) = R(30) + 1316;
        R(4) = D_80303658;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80A75744u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80A75754u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(29, R(30) + 1412);
        R(3) = R(29);
        BL(0x80A75760u, hle___ct__Q23m3d6fanm_cFv);
        R(4) = 0x80AD0000u;
        R(3) = 0x80B00000u;
        R(4) = OD_DATA_5DC0;
        gm_set_u32(R(29) + 0, R(4));
        R(3) = OD_VTABLE;
        gm_set_u32(R(30) + 1488, R(31));
        gm_set_u32(R(30) + FB_VTABLE, R(3));
    }
    R(3) = R(30);
}

/* 0x80A757A0: vf288 (vtable + 0x288) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, obakedoor_create_model_757a0: obake door slot +648, model setup: the file "g3d/obj_door_obake.brres" from the archive "obj_door_obake" as +1344, the model "obj_obake_door" set up at +1348 (fn_80064BF0), its anmChr set up at +1412) */
static void od_vf288(GM_CTX) {
    I2_FN(0x80A757A0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(30, OD_PROFILE);
    NV_R(29, R(3));
    R(5) = OD_DATA_E47C;
    R(6) = gm_u32(D_8042A038);
    R(4) = OD_DATA_E498;
    R(3) = R(6) + 4;
    BL(0x80A757DCu, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = OD_DATA_E4A8;
    BL(0x80A757ECu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1348;
    R(4) = sp + 16;
    R(5) = R(29) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80A75810u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x80A75818u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(29) + 1344;
    R(4) = OD_DATA_E4A8;
    BL(0x80A75824u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1412;
    R(4) = sp + 12;
    R(5) = sp + 8;
    gm_set_u32(sp + 12, R(31));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x80A75844u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
}

/* 0x80A75860: vf28C (vtable + 0x28C) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, obakedoor_set_anim_75860: obake door slot +652: the anmChr "obj_obake_door" bound to the model +1348 through +1412 (mode 1) at a constant rate) */
static void od_vf28C(GM_CTX) {
    I2_FN(0x80A75860u);
    gptr sp = gm_frame_sp;
    R(4) = OD_DATA_E4A8;
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x80A75888u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = sp + 8;
    R(6) = 1;
    BL(0x80A758A0u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, 0x80AD0000u);
    R(3) = R(30) + 1348;
    LFS(1, OD_RO_35A4);
    R(4) = R(30) + 1412;
    BL(0x80A758B4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, OD_RO_35A4);
    R(3) = R(30) + 1412;
    BL(0x80A758C0u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x80A758E0: vf290 (vtable + 0x290) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, obakedoor_init_collision_758e0: obake door slot +656: the collision +328 initialised from the table 0x80AD3580; a tail call) */
static void od_vf290(GM_CTX) {
    R(5) = 0x80AD0000u;
    R(4) = R(3);
    R(3) = R(3) + 328;
    R(5) = OD_RO_3580;
    hle_ActivePhysics_InitWithStruct(ctx, base); return;
}

/* 0x80A75900: vf298 (vtable + 0x298) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, obakedoor_update_collision_75900: obake door slot +664: the collision +328 added to the list when rot.z +260 is 0, else removed; a tail call) */
static void od_vf298(GM_CTX) {
    R(0) = (uint32_t)gm_s16(R(3) + AC_ANGLE_Z);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(3) + 328;
        hle_ActivePhysics_AddToList(ctx, base); return;
    }
    R(3) = R(3) + 328;
    hle_removeFromList__13ActivePhysicsFv(ctx, base); return;
}

/* 0x80A75920: vf29C (vtable + 0x29C) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, obakedoor_anim_play_75920: obake door slot +668: the anim +1412 update rate set to a constant, the byte +1464 = 1) */
static void od_vf29C(GM_CTX) {
    I2_FN(0x80A75920u);
    R(4) = 0x80AD0000u;
    LFS(1, OD_RO_35A8);
    NV_R(31, R(3));
    R(3) = R(3) + 1412;
    BL(0x80A75944u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = 1;
    gm_set_u8(R(31) + 1464, R(0));
}

/* 0x80A75960: vf2A4 (vtable + 0x2A4) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, obakedoor_anim_play2_75960: obake door slot +676: the anim +1412 update rate set to the same constant, the byte +1464 = 3) */
static void od_vf2A4(GM_CTX) {
    I2_FN(0x80A75960u);
    R(4) = 0x80AD0000u;
    LFS(1, OD_RO_35A8);
    NV_R(31, R(3));
    R(3) = R(3) + 1412;
    BL(0x80A75984u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = 3;
    gm_set_u8(R(31) + 1464, R(0));
}

/* 0x80A759A0: vf2B0 (vtable + 0x2B0) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, obakedoor_anim_reset_759a0: obake door slot +688: the anim +1412 update rate and current frame both set to the constant 0x80AD35A4) */
static void od_vf2B0(GM_CTX) {
    I2_FN(0x80A759A0u);
    NV_R(31, 0x80AD0000u);
    LFS(1, OD_RO_35A4);
    NV_R(30, R(3));
    R(3) = R(3) + 1412;
    BL(0x80A759C8u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, OD_RO_35A4);
    R(3) = R(30) + 1412;
    BL(0x80A759D4u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
}

/* 0x80A759F0: vf2A8 (vtable + 0x2A8) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, obakedoor_sound_654_759f0: obake door slot +680: map sound 654 at the position (SndObjctCmnMap::startSound on the global 0x80429D60)) */
static void od_vf2A8(GM_CTX) {
    I2_FN(0x80A759F0u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(D_80429D60));
    R(4) = R(5) + 172;
    BL(0x80A75A18u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 654;
    R(6) = 0;
    BL(0x80A75A2Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x80A75A40: vf2A0 (vtable + 0x2A0) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, obakedoor_sound_653_75a40: obake door slot +672: map sound 653 at the position) */
static void od_vf2A0(GM_CTX) {
    I2_FN(0x80A75A40u);
    gptr sp = gm_frame_sp;
    R(5) = R(3);
    R(4) = 0x80430000u;
    R(3) = sp + 8;
    NV_R(31, gm_u32(D_80429D60));
    R(4) = R(5) + 172;
    BL(0x80A75A68u, cvtSndObjctPos__6dAudioFRC7mVec3_c_8006A4B0);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 653;
    R(6) = 0;
    BL(0x80A75A7Cu, startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul_80198C30);
}

/* 0x80A75A90: vf284 (vtable + 0x284) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, obakedoor_settings_bit16_75a90: obake door slot +644: settings bit 0x10000 of +4) */
static void od_vf284(GM_CTX) {
    R(0) = gm_u32(R(3) + 4);
    R(3) = rotl32(R(0), 16) & 0x1u;
}

/* 0x80A75AA0: vf280 (vtable + 0x280) (past dEn_c's slots: the class's own) - (gm_en_enemies.c, obakedoor_in_state_75aa0: obake door slot +640: 1 when the current state is the DOL state 0x80353090, else 0) */
static void od_vf280(GM_CTX) {
    I2_FN(0x80A75AA0u);
    { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A75ABCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = D_80353090;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A75AD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80A75AF0: dtor (vtable + 0x48) - (gm_en_enemies.c, obakedoor_dtor_75af0: obake door destructor: anim +1412, model +1348, heap allocator +1316, then dEn_c's destructor; freed when r4 > 0) */
static void od_dtor(GM_CTX) {
    I2_FN(0x80A75AF0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            { uint32_t a_ = R(3); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80A75B28u, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(30) + 1348;
            R(4) = -1;
            BL(0x80A75B34u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 1316;
            R(4) = -1;
            BL(0x80A75B40u, __dt__16dHeapAllocator_cFv_80069060);
            R(3) = R(30);
            R(4) = 0;
            BL(0x80A75B4Cu, hle___dt__5dEn_cFv);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A75B5Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* ================================================================== daEnObjBlock_c (ob, linked 0x80A75B80-0x80A77C1F) */

/* 0x80A75B80: the profile's build (EN_OBJ_HATENA_BLOCK): new daEnObjBlock_c (the unit's one class), its constructor inlined - (gm_en_enemies.c, objblock_build_75b80: build function in a profile of daEnObjBlock_c (vtable 0x80AFE7D0): allocates 2144 bytes, dEn_c constructor, daEnBlockMain_c's vtable 0x80301EA8 with a dBg_ctr_c at +1332, the module block vtable 0x80ADD508 with a TileRenderer at +1688, then 0x80AFE7D0 with fn_800C0D70 on +1832, +2068 = +2072 = 0; returns the object or 0) */
static void ob_build(GM_CTX) {
    I2_FN(0x80A75B80u);
    R(3) = 2144;
    BL(0x80A75B98u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A75BA8u, hle___ct__5dEn_cFv);
        R(4) = 0x80300000u;
        R(3) = R(31) + 1332;
        R(4) = D_80301EA8;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80A75BBCu, hle___ct__9dBg_ctr_cFv);
        R(4) = 0x80AE0000u;
        R(3) = R(31) + 1688;
        R(4) = OB_DATA_D508;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80A75BD0u, __ct__12TileRendererFv_800145B0);
        R(4) = 0x80B00000u;
        R(3) = R(31) + 1832;
        R(4) = OB_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80A75BE4u, fn_800C0D70);
        R(0) = 0;
        gm_set_u32(R(31) + 2068, R(0));
        gm_set_u32(R(31) + 2072, R(0));
    }
    R(3) = R(31);
}

/* 0x80A75C10: the profile's build (EN_OBJ_HATENAB_BLOCK): new daEnObjBlock_c (the unit's one class), its constructor inlined */
static void ob_buildHatenaB(GM_CTX) {
    I2_FN(0x80A75C10u);
    R(3) = 2144;
    BL(0x80A75C28u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A75C38u, hle___ct__5dEn_cFv);
        R(4) = 0x80300000u;
        R(3) = R(31) + 1332;
        R(4) = D_80301EA8;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80A75C4Cu, hle___ct__9dBg_ctr_cFv);
        R(4) = 0x80AE0000u;
        R(3) = R(31) + 1688;
        R(4) = OB_DATA_D508;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80A75C60u, __ct__12TileRendererFv_800145B0);
        R(4) = 0x80B00000u;
        R(3) = R(31) + 1832;
        R(4) = OB_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80A75C74u, fn_800C0D70);
        R(0) = 0;
        gm_set_u32(R(31) + 2068, R(0));
        gm_set_u32(R(31) + 2072, R(0));
    }
    R(3) = R(31);
}

/* 0x80A75CA0: the profile's build (EN_OBJ_RENGA_BLOCK): new daEnObjBlock_c (the unit's one class), its constructor inlined */
static void ob_buildRenga(GM_CTX) {
    I2_FN(0x80A75CA0u);
    R(3) = 2144;
    BL(0x80A75CB8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A75CC8u, hle___ct__5dEn_cFv);
        R(4) = 0x80300000u;
        R(3) = R(31) + 1332;
        R(4) = D_80301EA8;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80A75CDCu, hle___ct__9dBg_ctr_cFv);
        R(4) = 0x80AE0000u;
        R(3) = R(31) + 1688;
        R(4) = OB_DATA_D508;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80A75CF0u, __ct__12TileRendererFv_800145B0);
        R(4) = 0x80B00000u;
        R(3) = R(31) + 1832;
        R(4) = OB_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80A75D04u, fn_800C0D70);
        R(0) = 0;
        gm_set_u32(R(31) + 2068, R(0));
        gm_set_u32(R(31) + 2072, R(0));
    }
    R(3) = R(31);
}

/* 0x80A75D30: the profile's build (EN_OBJ_CLEAR_BLOCK): new daEnObjBlock_c (the unit's one class), its constructor inlined - (gm_en_enemies.c, objblock_build2_75d30: a second build function identical to 0x80A75B80, constants included: 2144 bytes, the same constructors and vtables ending with 0x80AFE7D0) */
static void ob_buildClear(GM_CTX) {
    I2_FN(0x80A75D30u);
    R(3) = 2144;
    BL(0x80A75D48u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A75D58u, hle___ct__5dEn_cFv);
        R(4) = 0x80300000u;
        R(3) = R(31) + 1332;
        R(4) = D_80301EA8;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80A75D6Cu, hle___ct__9dBg_ctr_cFv);
        R(4) = 0x80AE0000u;
        R(3) = R(31) + 1688;
        R(4) = OB_DATA_D508;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80A75D80u, __ct__12TileRendererFv_800145B0);
        R(4) = 0x80B00000u;
        R(3) = R(31) + 1832;
        R(4) = OB_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80A75D94u, fn_800C0D70);
        R(0) = 0;
        gm_set_u32(R(31) + 2068, R(0));
        gm_set_u32(R(31) + 2072, R(0));
    }
    R(3) = R(31);
}

/* 0x80A75DC0: the profile's build (EN_HATENA_BLOCK_LINE): new daEnObjBlock_c (the unit's one class), its constructor inlined */
static void ob_buildHatenaLine(GM_CTX) {
    I2_FN(0x80A75DC0u);
    R(3) = 2144;
    BL(0x80A75DD8u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A75DE8u, hle___ct__5dEn_cFv);
        R(4) = 0x80300000u;
        R(3) = R(31) + 1332;
        R(4) = D_80301EA8;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80A75DFCu, hle___ct__9dBg_ctr_cFv);
        R(4) = 0x80AE0000u;
        R(3) = R(31) + 1688;
        R(4) = OB_DATA_D508;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80A75E10u, __ct__12TileRendererFv_800145B0);
        R(4) = 0x80B00000u;
        R(3) = R(31) + 1832;
        R(4) = OB_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80A75E24u, fn_800C0D70);
        R(0) = 0;
        gm_set_u32(R(31) + 2068, R(0));
        gm_set_u32(R(31) + 2072, R(0));
    }
    R(3) = R(31);
}

/* 0x80A75E50: the profile's build (EN_RENGA_BLOCK_LINE): new daEnObjBlock_c (the unit's one class), its constructor inlined */
static void ob_buildRengaLine(GM_CTX) {
    I2_FN(0x80A75E50u);
    R(3) = 2144;
    BL(0x80A75E68u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A75E78u, hle___ct__5dEn_cFv);
        R(4) = 0x80300000u;
        R(3) = R(31) + 1332;
        R(4) = D_80301EA8;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80A75E8Cu, hle___ct__9dBg_ctr_cFv);
        R(4) = 0x80AE0000u;
        R(3) = R(31) + 1688;
        R(4) = OB_DATA_D508;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80A75EA0u, __ct__12TileRendererFv_800145B0);
        R(4) = 0x80B00000u;
        R(3) = R(31) + 1832;
        R(4) = OB_VTABLE;
        gm_set_u32(R(31) + FB_VTABLE, R(4));
        BL(0x80A75EB4u, fn_800C0D70);
        R(0) = 0;
        gm_set_u32(R(31) + 2068, R(0));
        gm_set_u32(R(31) + 2072, R(0));
    }
    R(3) = R(31);
}

/* 0x80A75EE0: create (vtable + 0x8) - (gm_en_enemies.c, objblock_create_75ee0: daEnObjBlock_c create: the block kind +2124 from the profile (0x201 1, 0x202/0x206 2, 0x203 4), settings fields to +2120/+2132/+1816/+1820 and the rail values +2112/+2116, pos.z, home and scale; fn_800D0520 may change the kind or abort (returns 2); for rail kinds 4/7 a child of profile 376 and its rail points; dBg_ctr_c setup with callbacks, a TileRenderer list entry (or a plain collision for kind 4); then the first state (SerchRailID, SerchObjPolID, Wait, HitWait 0x80B19510.. or DOL states 0x80353970/0x803537F0/0x80353830) by kind and settings; returns 1) */
static void ob_create(GM_CTX) {
    I2_FN(0x80A75EE0u);
    gptr sp = gm_frame_sp;
    int skip_80A75F44 = 0;
    int skip_80A75F54 = 0;
    int skip_80A76004 = 0;
    int skip_80A7603C = 0;
    int skip_80A762AC = 0;
    int skip_80A76464 = 0;
    int skip_80A76550 = 0;
    int skip_80A7661C = 0;
    int skip_80A76634 = 0;
    R(4) = gm_u16(R(3) + FB_PROF_NAME);
    NV_R(30, 0x80B20000u);
    NV_R(31, 0x80AD0000u);
    R(0) = 0;
    cr_cmp_u(ctx, 0, R(4), 0x201u);
    gm_set_u32(R(3) + 2124, R(0));
    NV_R(26, R(3));
    NV_R(30, OB_BSS_9500);
    NV_R(31, OB_RO_35B0);
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u32(R(3) + 2124, R(0));
    } else {
        cr_cmp_u(ctx, 0, R(4), 0x202u);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(4), 0x206u);
            if (!CR_BIT(ctx, 2)) skip_80A75F44 = 1;
        }
        if (!skip_80A75F44) {
            R(0) = 2;
            gm_set_u32(R(3) + 2124, R(0));
            skip_80A75F54 = 1;
        }
        if (!skip_80A75F54) {
            cr_cmp_u(ctx, 0, R(4), 0x203u);
            if (CR_BIT(ctx, 2)) {
                R(0) = 4;
                gm_set_u32(R(3) + 2124, R(0));
            }
        }
    }
    R(4) = R(4) + 0x10000u;
    R(5) = gm_u32(R(3) + 2124);
    R(0) = R(4) - 517;
    gm_set_u32(R(3) + 2128, R(5));
    R(0) = R(0) & 0xFFFFu;
    R(6) = gm_u32(R(3) + 4);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 1)) {
        R(0) = 1;
        gm_set_u32(R(3) + 2120, R(0));
    } else {
        R(0) = rotl32(R(6), 24) & 0xFu;
        gm_set_u32(R(3) + 2120, R(0));
    }
    R(0) = gm_u32(R(3) + 2120);
    R(4) = R(6) & 0xFu;
    LFS(0, OB_RO_3600);
    NV_R(28, rotl32(R(6), 12) & 0xFu);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    R(0) = rotl32(R(6), 8) & 0xFFu;
    gm_set_u32(R(3) + 2132, R(4));
    R(4) = rotl32(R(6), 12) & 0xFFFu;
    gm_set_u32(R(3) + 1816, R(28));
    gm_set_u32(R(3) + 1820, R(0));
    STFS(R(3) + 1576, 0);
    if (CR_BIT(ctx, 2)) {
        R(5) = rotl32(R(6), 20) & 0xFu;
        CR0(ctx, R(5));
        R(0) = rotl32(R(4), 2) & 0x1Cu;
        R(4) = OB_RO_35E0;
        LFS(0, R(4) + R(0));
        gm_set_u32(R(3) + 2116, R(5));
        STFS(R(3) + 2112, 0);
        if (!CR_BIT(ctx, 2)) {
            FU(0) = FU(0) ^ 0x8000000000000000ull;
            STFS(R(3) + 2112, 0);
        }
        R(0) = 0;
        gm_set_u32(R(3) + 1816, R(0));
        gm_set_u32(R(3) + 2136, R(0));
    } else {
        cr_cmp_u(ctx, 0, R(28), 0x4u);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(28), 0x7u);
            if (!CR_BIT(ctx, 2)) skip_80A76004 = 1;
        }
        if (!skip_80A76004) {
            R(0) = 1;
            gm_set_u32(R(3) + 2136, R(0));
        }
    }
    NV_R(29, rotl32(R(6), 16) & 0xFu);
    LFS(0, OB_RO_3604);
    cr_cmp_u(ctx, 0, R(29), 0x1u);
    R(4) = 0;
    R(0) = 1;
    gm_set_u32(R(3) + 1724, R(4));
    gm_set_u32(R(3) + 1808, R(0));
    STFS(R(3) + AC_POS_Z, 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 911);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) skip_80A7603C = 1;
    }
    if (!skip_80A7603C) {
        LFS(0, OB_RO_3608);
        STFS(R(3) + AC_POS_Z, 0);
    }
    LFS(1, OB_RO_360C);
    R(5) = 0x80430000u;
    LFS(0, OB_RO_3610);
    R(6) = 0x80430000u;
    LFS(4, R(3) + AC_POS_X);
    R(4) = R(26) + 2076;
    LFS(3, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_Z);
    LFS(5, R(3) + AC_POS_Z);
    STFS(R(3) + 2100, 5);
    STFS(R(3) + 2076, 4);
    STFS(R(3) + 2080, 3);
    STFS(R(3) + 2084, 2);
    STFS(R(3) + 1780, 4);
    STFS(R(3) + 1784, 3);
    STFS(R(3) + 1788, 2);
    STFS(R(3) + 1560, 1);
    STFS(R(3) + 1564, 1);
    STFS(R(3) + 1568, 1);
    STFS(R(3) + AC_SCALE_X, 0);
    STFS(R(3) + AC_SCALE_Y, 0);
    STFS(R(3) + AC_SCALE_Z, 0);
    R(5) = gm_u32(D_8042A1C8);
    R(3) = gm_u32(D_80429FC8);
    R(5) = gm_u8(R(5) + 4622);
    BL(0x80A760A4u, fn_800D0520);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
    if (CR_BIT(ctx, 2)) {
        R(0) = 3;
        gm_set_u32(R(26) + 2124, R(0));
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
        if (CR_BIT(ctx, 2)) {
            R(0) = 1;
            gm_set_u32(R(26) + 2132, R(0));
        } else {
            R(0) = R(3) - 3;
            cr_cmp_u(ctx, 0, R(0), 0x2u);
            if (!CR_BIT(ctx, 1)) {
                R(3) = 2;
                R(11) = sp + 64;
                return;
            }
        }
    }
    R(0) = gm_u32(R(26) + 2136);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, OB_RO_3614);
        cr_cmp_u(ctx, 0, R(28), 0x4u);
        STFS(R(26) + 792, 0);
        STFS(R(26) + 796, 0);
        if (CR_BIT(ctx, 2)) {
            NV_R(27, 0);
        } else {
            cr_cmp_u(ctx, 0, R(28), 0x7u);
            if (CR_BIT(ctx, 2)) {
                NV_R(27, 1);
            }
        }
        R(4) = R(26);
        R(5) = R(27);
        R(6) = R(26) + 172;
        R(3) = 376;
        R(7) = 0;
        R(8) = 0;
        BL(0x80A76130u, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
        R(3) = R(26);
        BL(0x80A76138u, hle_fn_801625B0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(27, R(3));
        if (!CR_BIT(ctx, 2)) {
            for (;;) {                                  /* (entered at its test) */
                cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
                if (CR_BIT(ctx, 2)) break;
                GM_LOOP();
                R(4) = R(27);
                R(3) = sp + 20;
                BL(0x80A76154u, hle_fn_2_4F870);
                LFS(0, sp + 20);
                R(4) = R(27);
                STFS(R(26) + AC_POS_X, 0);
                R(3) = sp + 8;
                BL(0x80A76168u, hle_fn_2_4F870);
                LFS(2, sp + 12);
                R(3) = R(27);
                LFS(1, R(26) + AC_POS_X);
                LFS(0, R(26) + AC_POS_Z);
                STFS(R(26) + AC_POS_Y, 2);
                STFS(R(26) + 1780, 1);
                STFS(R(26) + 1784, 2);
                STFS(R(26) + 1788, 0);
                BL(0x80A7618Cu, hle_fn_801625D0);
                NV_R(27, R(3));
            }
        }
    }
    R(3) = R(26);
    BL(0x80A761A0u, hle_fn_80021740);
    R(0) = gm_u32(R(26) + 2124);
    LFS(6, R(26) + AC_SCALE_X);
    LFS(5, R(26) + AC_SCALE_Y);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    LFS(4, R(26) + AC_SCALE_Z);
    LFS(3, OB_RO_3618);
    LFS(2, OB_RO_361C);
    LFS(1, OB_RO_3600);
    LFS(0, OB_RO_360C);
    STFS(R(26) + 1756, 6);
    STFS(R(26) + 1760, 5);
    STFS(R(26) + 1764, 4);
    STFS(R(26) + 1728, 3);
    STFS(R(26) + 1732, 2);
    STFS(R(26) + 1736, 1);
    STFS(R(26) + 1740, 0);
    if (CR_BIT(ctx, 2)) {
        R(5) = 0x80020000u;
        R(4) = 0x80020000u;
        R(3) = 0x80020000u;
        R(5) = D_80021140;
        R(4) = D_80021150;
        R(3) = D_80021160;
        gm_set_u32(R(26) + 1744, R(5));
        gm_set_u32(R(26) + 1748, R(4));
        gm_set_u32(R(26) + 1752, R(3));
    } else {
        R(5) = 0x80020000u;
        R(4) = 0x80020000u;
        R(3) = 0x80020000u;
        R(5) = D_80020BF0;
        R(4) = D_80020E70;
        R(3) = D_800210F0;
        gm_set_u32(R(26) + 1744, R(5));
        gm_set_u32(R(26) + 1748, R(4));
        gm_set_u32(R(26) + 1752, R(3));
    }
    cr_cmp_u(ctx, 0, R(29), 0x1u);
    R(0) = 1;
    gm_set_u32(R(26) + 1680, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = 2;
        gm_set_u32(R(26) + 1680, R(0));
    } else {
        cr_cmp_u(ctx, 0, R(29), 0x2u);
        if (CR_BIT(ctx, 2)) {
            R(0) = 3;
            gm_set_u32(R(26) + 1680, R(0));
        }
    }
    R(0) = gm_u32(R(26) + 1680);
    R(4) = R(26);
    R(7) = gm_u8(R(26) + 911);
    R(3) = R(26) + 1332;
    R(5) = R(26) + 1728;
    R(6) = R(0) & 0xFFu;
    R(8) = R(26) + 1756;
    BL(0x80A7627Cu, hle_setup__7PhysicsFP8dActor_cPQ27Physics4InfoUcUcP7Point2d);
    R(3) = gm_u32(R(26) + 2124);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(26) + 2132);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(6) = 224;
            skip_80A762AC = 1;
        }
    }
    if (!skip_80A762AC) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
        R(6) = 608;
        if (CR_BIT(ctx, 2)) {
            R(6) = 96;
        }
    }
    R(0) = gm_u32(R(26) + 2124);
    R(5) = 0x80020000u;
    R(4) = 0x80020000u;
    R(3) = 0x80020000u;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    R(5) = D_80021180;
    R(4) = D_80021170;
    R(3) = D_800211A0;
    gm_set_u32(R(26) + 1540, R(6));
    gm_set_u32(R(26) + 1408, R(5));
    gm_set_u32(R(26) + 1412, R(4));
    gm_set_u32(R(26) + 1416, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(26) + 1332;
        BL(0x80A762E8u, hle_entry__9dBg_ctr_cFv);
        R(3) = 0x80430000u;
        R(4) = gm_u32(R(26) + 2068);
        NV_R(27, gm_u32(D_80429DD0));
        cr_cmp_u(ctx, 0, R(27), R(4));
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
            if (!CR_BIT(ctx, 2)) {
                { uint32_t a_ = R(4); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
                CR0(ctx, R(5));
                if (!CR_BIT(ctx, 2)) {
                    R(5) = R(5) - 100;
                }
                R(3) = R(4) + 100;
                R(4) = R(26) + 2068;
                BL(0x80A7631Cu, hle_fn_80161800);
            }
            cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
            if (!CR_BIT(ctx, 2)) {
                { uint32_t a_ = R(27); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
                CR0(ctx, R(5));
                if (!CR_BIT(ctx, 2)) {
                    R(5) = R(5) - 100;
                }
                R(3) = R(27) + 100;
                R(4) = R(26) + 2068;
                BL(0x80A7633Cu, hle_fn_80161750);
            }
        }
        R(3) = gm_u32(R(26) + 2068);
        R(4) = 0;
        BL(0x80A76348u, hle_getTileRendererList__7dBgGm_cFi);
        R(4) = R(26) + 1688;
        BL(0x80A76350u, add__Q212TileRenderer4ListFP12TileRenderer_80014820);
        LFS(1, OB_RO_361C);
        R(3) = OB_RO_35D8;
        LFS(0, R(26) + AC_POS_Y);
        R(0) = gm_u32(R(26) + 2124);
        FS(0, F(1) + F(0));
        LFS(2, R(26) + AC_POS_X);
        LFS(1, OB_RO_3600);
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(0) = gm_u16(R(3) + R(0));
        FS(2, F(2) - F(1));
        FU(1) = FU(0) ^ 0x8000000000000000ull;
        LFS(0, R(26) + AC_POS_Z);
        gm_set_u16(R(26) + 1696, R(0));
        STFS(R(26) + 1700, 2);
        STFS(R(26) + 1704, 1);
        STFS(R(26) + 1708, 0);
    } else {
        R(4) = R(26);
        R(3) = R(26) + 328;
        R(5) = OB_RO_35B0;
        BL(0x80A763A4u, hle_ActivePhysics_InitWithStruct);
        R(3) = R(26) + 328;
        BL(0x80A763ACu, hle_ActivePhysics_AddToList);
    }
    R(0) = gm_u32(R(26) + 2124);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(26) + 1816);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(26) + 2120);
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            if (CR_BIT(ctx, 2)) {
                R(3) = R(26);
                BL(0x80A763D8u, hle_fn_3_D3B20);
                R(12) = gm_u32(R(26) + FB_VTABLE);
                R(3) = R(26);
                R(4) = OB_BSS_95D0;
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A763F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                R(0) = gm_u32(R(26) + 1820);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(26) + FB_VTABLE);
                    R(3) = R(26);
                    R(4) = OB_BSS_9510;
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A76418u; ppc_call_indirect(ctx, base, ctx->ctr); }
                } else {
                    R(12) = gm_u32(R(26) + FB_VTABLE);
                    R(3) = R(26);
                    R(4) = OB_BSS_95D0;
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A76434u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        } else {
            cr_cmp_u(ctx, 0, R(0), 0x4u);
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_u(ctx, 0, R(0), 0x7u);
                if (!CR_BIT(ctx, 2)) skip_80A76464 = 1;
            }
            if (!skip_80A76464) {
                R(12) = gm_u32(R(26) + FB_VTABLE);
                R(3) = R(26);
                R(4) = OB_BSS_95D0;
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A76460u; ppc_call_indirect(ctx, base, ctx->ctr); }
                skip_80A76634 = 1;
            }
            if (!skip_80A76634) {
                R(12) = gm_u32(R(26) + FB_VTABLE);
                R(3) = R(26);
                R(4) = OB_BSS_9550;
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A7647Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(26) + 2132);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(26) + 1816);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(26) + 2120);
                    cr_cmp_u(ctx, 0, R(0), 0x1u);
                    if (CR_BIT(ctx, 2)) {
                        R(3) = R(26);
                        BL(0x80A764B4u, hle_fn_3_D3B20);
                        R(12) = gm_u32(R(26) + FB_VTABLE);
                        R(4) = 0x80350000u;
                        R(3) = R(26);
                        R(12) = gm_u32(R(12) + 212);
                        R(4) = D_80353970;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80A764D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        skip_80A76634 = 1;
                    }
                    if (!skip_80A76634) {
                        R(0) = gm_u32(R(26) + 1820);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(12) = gm_u32(R(26) + FB_VTABLE);
                            R(4) = 0x80350000u;
                            R(3) = R(26);
                            R(12) = gm_u32(R(12) + 212);
                            R(4) = D_803537F0;
                            ctx->ctr = R(12);
                            { ctx->lr = 0x80A764FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                            skip_80A76634 = 1;
                        }
                        if (!skip_80A76634) {
                            R(12) = gm_u32(R(26) + FB_VTABLE);
                            R(4) = 0x80350000u;
                            R(3) = R(26);
                            R(12) = gm_u32(R(12) + 212);
                            R(4) = D_80353970;
                            ctx->ctr = R(12);
                            { ctx->lr = 0x80A7651Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                            skip_80A76634 = 1;
                        }
                    }
                }
                if (!skip_80A76634) {
                    cr_cmp_u(ctx, 0, R(0), 0x4u);
                    if (!CR_BIT(ctx, 2)) {
                        cr_cmp_u(ctx, 0, R(0), 0x7u);
                        if (!CR_BIT(ctx, 2)) skip_80A76550 = 1;
                    }
                    if (!skip_80A76550) {
                        R(12) = gm_u32(R(26) + FB_VTABLE);
                        R(4) = 0x80350000u;
                        R(3) = R(26);
                        R(12) = gm_u32(R(12) + 212);
                        R(4) = D_80353970;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80A7654Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                        skip_80A76634 = 1;
                    }
                    if (!skip_80A76634) {
                        R(12) = gm_u32(R(26) + FB_VTABLE);
                        R(4) = 0x80350000u;
                        R(3) = R(26);
                        R(12) = gm_u32(R(12) + 212);
                        R(4) = D_80353830;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80A7656Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                        skip_80A76634 = 1;
                    }
                }
            }
        }
        if (!skip_80A76634) {
            R(0) = gm_u32(R(26) + 1816);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(26) + 2120);
                cr_cmp_u(ctx, 0, R(0), 0x1u);
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(26);
                    BL(0x80A76590u, hle_fn_3_D3B20);
                    R(12) = gm_u32(R(26) + FB_VTABLE);
                    R(3) = R(26);
                    R(4) = OB_BSS_9590;
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A765A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                } else {
                    R(0) = gm_u32(R(26) + 1820);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(12) = gm_u32(R(26) + FB_VTABLE);
                        R(3) = R(26);
                        R(4) = OB_BSS_9510;
                        R(12) = gm_u32(R(12) + 212);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80A765D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    } else {
                        R(12) = gm_u32(R(26) + FB_VTABLE);
                        R(3) = R(26);
                        R(4) = OB_BSS_9590;
                        R(12) = gm_u32(R(12) + 212);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80A765ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
            } else {
                cr_cmp_u(ctx, 0, R(0), 0x4u);
                if (!CR_BIT(ctx, 2)) {
                    cr_cmp_u(ctx, 0, R(0), 0x7u);
                    if (!CR_BIT(ctx, 2)) skip_80A7661C = 1;
                }
                if (!skip_80A7661C) {
                    R(12) = gm_u32(R(26) + FB_VTABLE);
                    R(3) = R(26);
                    R(4) = OB_BSS_9590;
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A76618u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    skip_80A76634 = 1;
                }
                if (!skip_80A76634) {
                    R(12) = gm_u32(R(26) + FB_VTABLE);
                    R(3) = R(26);
                    R(4) = OB_BSS_9550;
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A76634u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
    }
    LFS(1, R(26) + AC_POS_Y);
    R(3) = R(26);
    BL(0x80A76640u, hle_blockInit__15daEnBlockMain_cFf);
    R(0) = 1;
    gm_set_u8(R(26) + 1675, R(0));
    R(3) = 1;
    R(11) = sp + 64;
}

/* 0x80A76670: execute (vtable + 0x20) - (gm_en_enemies.c, objblock_execute_76670: daEnObjBlock_c execute: runs the state manager +916; by the mode +1816: 0 follows its rail (fn_3_D3BF0 for +2120 = 1, fn_3_D44F0 with +1820, else y from +2080/+1564 and x by +2140), 4/7 snaps to the points of its linked list (fn_801625B0..), others fn_3_D45D0; then dBg_ctr_c::calc, daEnBlockMain_c::blockUpdate, the TileRenderer +1688 position and scale (not kind 4), and checkZoneBoundaries in Wait 0x80B19590 or HitWait 0x80B195D0; returns 1) */
static void ob_execute(GM_CTX) {
    I2_FN(0x80A76670u);
    gptr sp = gm_frame_sp;
    int skip_80A76784 = 0;
    int skip_80A7678C = 0;
    int skip_80A76868 = 0;
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A7669Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 1816);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + 2120);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(30);
            BL(0x80A766BCu, hle_fn_3_D3BF0);
        } else {
            R(0) = gm_u32(R(30) + 1820);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(30);
                BL(0x80A766D4u, hle_fn_3_D44F0);
            } else {
                LFS(1, R(30) + 2080);
                LFS(0, R(30) + 1564);
                R(0) = gm_u32(R(30) + 2136);
                FS(0, F(1) + F(0));
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                STFS(R(30) + AC_POS_Y, 0);
                if (!CR_BIT(ctx, 2)) {
                    LFS(1, R(30) + AC_POS_X);
                    LFS(0, R(30) + 2140);
                    FS(0, F(1) + F(0));
                    STFS(R(30) + AC_POS_X, 0);
                }
            }
        }
    } else {
        cr_cmp_u(ctx, 0, R(0), 0x4u);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(0), 0x7u);
            if (!CR_BIT(ctx, 2)) skip_80A76784 = 1;
        }
        if (!skip_80A76784) {
            R(3) = R(30);
            BL(0x80A76720u, hle_fn_801625B0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(31, R(3));
            if (!CR_BIT(ctx, 2)) {
                for (;;) {                                  /* (entered at its test) */
                    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                    if (CR_BIT(ctx, 2)) break;
                    GM_LOOP();
                    R(4) = R(31);
                    R(3) = sp + 20;
                    BL(0x80A7673Cu, hle_fn_2_4F870);
                    LFS(0, sp + 20);
                    R(4) = R(31);
                    STFS(R(30) + AC_POS_X, 0);
                    R(3) = sp + 8;
                    BL(0x80A76750u, hle_fn_2_4F870);
                    LFS(0, sp + 12);
                    R(3) = R(31);
                    STFS(R(30) + AC_POS_Y, 0);
                    BL(0x80A76760u, hle_fn_801625D0);
                    NV_R(31, R(3));
                }
            }
            LFS(1, R(30) + AC_POS_Y);
            LFS(0, R(30) + 1564);
            STFS(R(30) + 1784, 1);
            FS(0, F(1) + F(0));
            STFS(R(30) + AC_POS_Y, 0);
            skip_80A7678C = 1;
        }
        if (!skip_80A7678C) {
            R(3) = R(30);
            BL(0x80A7678Cu, hle_fn_3_D45D0);
        }
    }
    R(3) = R(30) + 1332;
    BL(0x80A76794u, hle_calc__9dBg_ctr_cFv);
    R(3) = R(30);
    BL(0x80A7679Cu, hle_blockUpdate__15daEnBlockMain_cFv);
    R(0) = gm_u32(R(30) + 2124);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80AD0000u;
        LFS(0, R(30) + AC_POS_Y);
        LFS(1, OB_RO_361C);
        R(4) = 0x80AD0000u;
        LFS(2, R(30) + AC_POS_X);
        R(3) = R(30) + 1688;
        FS(0, F(1) + F(0));
        LFS(1, OB_RO_3600);
        LFS(3, R(30) + AC_POS_Z);
        FS(1, F(2) - F(1));
        FU(2) = FU(0) ^ 0x8000000000000000ull;
        BL(0x80A767D8u, setPosition__12TileRendererFfff_800146B0);
        LFS(1, R(30) + AC_SCALE_X);
        R(3) = R(30) + 1688;
        BL(0x80A767E4u, setVars__12TileRendererFf_800146D0);
    }
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A767F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = OB_BSS_9590;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A76810u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A76834u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = OB_BSS_95D0;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A7684Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) skip_80A76868 = 1;
    }
    if (!skip_80A76868) {
        R(3) = R(30);
        R(4) = 0;
        BL(0x80A76868u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    }
    R(3) = 1;
}

/* 0x80A76890: doDelete (vtable + 0x14) - (gm_en_enemies.c, objblock_do_delete_76890: daEnObjBlock_c doDelete: unless kind +2124 is 4, removes the TileRenderer +1688 from the list of the dBgGm +2068; releases the dBg_ctr_c +1332; returns 1) */
static void ob_doDelete(GM_CTX) {
    I2_FN(0x80A76890u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2124);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + 2068);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A768C4u, hle_getTileRendererList__7dBgGm_cFi);
            R(4) = R(31) + 1688;
            BL(0x80A768CCu, remove__Q212TileRenderer4ListFP12TileRenderer_80014860);
        }
    }
    R(3) = R(31) + 1332;
    BL(0x80A768D4u, hle_release__9dBg_ctr_cFv);
    R(3) = 1;
}

/* 0x80A768F0: (by use) calls fn_800C10F0, fn_800C1560, fn_800C1580 */
static void ob_f68F0(GM_CTX) {
    I2_FN(0x80A768F0u);
    gptr sp = gm_frame_sp;
    R(5) = 0;
    R(6) = 0;
    R(4) = sp + 16;
    NV_R(31, OB_RO_35B0);
    NV_R(30, R(3));
    LFS(31, OB_RO_361C);
    LFS(1, R(3) + AC_POS_Y);
    LFS(0, R(3) + AC_POS_X);
    R(3) = R(3) + 1832;
    STFS(sp + 16, 0);
    STFS(sp + 20, 1);
    LFS(1, OB_RO_360C);
    BL(0x80A76944u, fn_800C10F0);
    LFS(1, OB_RO_3620);
    R(3) = R(30) + 1832;
    LFS(0, OB_RO_360C);
    R(4) = sp + 8;
    FS(2, F(31) * F(1));
    LFS(1, OB_RO_3624);
    STFS(sp + 12, 0);
    R(5) = 1;
    FS(0, F(2) - F(1));
    STFS(sp + 8, 0);
    BL(0x80A76970u, fn_800C1560);
    FU(2) = FU(31) ^ 0x8000000000000000ull;
    LFS(1, OB_RO_3620);
    LFS(0, OB_RO_3624);
    R(3) = R(30) + 1832;
    R(4) = sp + 8;
    R(5) = 2;
    FS(1, F(2) * F(1));
    FS(0, F(0) + F(1));
    STFS(sp + 8, 0);
    BL(0x80A76998u, fn_800C1560);
    R(3) = R(30) + 1832;
    BL(0x80A769A0u, fn_800C1580);
}

/* 0x80A769C0: (by use) calls fn_800C1510, fn_800C1230, fn_800C12B0 */
static void ob_f69C0(GM_CTX) {
    I2_FN(0x80A769C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(1, R(3) + 2112);
    R(3) = R(3) + 1832;
    BL(0x80A769E0u, fn_800C1510);
    R(3) = R(31) + 1832;
    BL(0x80A769E8u, fn_800C1230);
    R(3) = sp + 8;
    R(4) = R(31) + 1832;
    BL(0x80A769F4u, fn_800C12B0);
    LFS(0, sp + 8);
    R(3) = 0x80AD0000u;
    STFS(R(31) + AC_POS_X, 0);
    LFS(1, OB_RO_3628);
    LFS(2, sp + 12);
    LFS(0, R(31) + 1564);
    FS(1, F(2) - F(1));
    FS(0, F(1) + F(0));
    STFS(R(31) + AC_POS_Y, 0);
}

/* 0x80A76A30: (gm_en_enemies.c, objblock_hit_result_76a30: daEnObjBlock_c, in Wait 0x80B19590 with a daEnBlockMain_c::blockResult: a brick (kind 2, +2132 = 0) hit hard (flag 0x8 of +1548 or result 3) breaks (fn_80087F40 break record, fn_800D0470 kind 3, dBg_ctr_c released, Delete), else +2132 = 17; pos.z raised; result 1 or 2 picks the DOL bounce state 0x80352AF4 or 0x80352B34; the course flag fn_800D0470 when fn_3_D4130 allows, fn_3_D41C0, then the content record (position, player +1684, item +2132) to fn_80022600) */
static void ob_hitResult(GM_CTX) {
    I2_FN(0x80A76A30u);
    gptr sp = gm_frame_sp;
    int skip_80A76B50 = 0;
    int skip_80A76C9C = 0;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80A76A5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = OB_BSS_9590;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A76A74u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80A76A8Cu, hle_blockResult__15daEnBlockMain_cFv);
        R(4) = R(3) & 0xFFu;
        CR0(ctx, R(4));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + 2124);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(31) + 2132);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(31) + 1548);
                    R(0) = R(0) & 0x8u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        cr_cmp_u(ctx, 0, R(4), 0x3u);
                        if (!CR_BIT(ctx, 2)) skip_80A76B50 = 1;
                    }
                    if (!skip_80A76B50) {
                        R(4) = 0x80AD0000u;
                        R(3) = 0x80430000u;
                        LFS(1, OB_RO_3600);
                        R(5) = 1;
                        LFS(0, R(31) + AC_POS_X);
                        R(0) = 0;
                        R(3) = gm_u32(D_80429E18);
                        R(4) = sp + 8;
                        FS(0, F(0) - F(1));
                        STFS(sp + 8, 0);
                        LFS(0, R(31) + AC_POS_Y);
                        FS(0, F(1) + F(0));
                        STFS(sp + 12, 0);
                        R(6) = gm_u8(R(31) + 1677);
                        gm_set_u8(sp + 16, R(6));
                        gm_set_u8(sp + 17, R(5));
                        gm_set_u8(sp + 18, R(5));
                        R(5) = gm_u8(R(31) + 1684);
                        gm_set_u8(sp + 19, R(5));
                        gm_set_u16(sp + 20, R(0));
                        BL(0x80A76B14u, fn_80087F40);
                        R(3) = 0x80430000u;
                        R(6) = 0x80430000u;
                        R(5) = gm_u32(D_8042A1C8);
                        R(4) = R(31) + 2076;
                        R(3) = gm_u32(D_80429FC8);
                        R(6) = 3;
                        R(5) = gm_u8(R(5) + 4622);
                        R(7) = gm_u32(R(31) + 2128);
                        BL(0x80A76B38u, fn_800D0470);
                        R(3) = R(31) + 1332;
                        BL(0x80A76B40u, hle_release__9dBg_ctr_cFv);
                        R(3) = R(31);
                        R(4) = 1;
                        BL(0x80A76B4Cu, hle_Delete__13dStageActor_cFUc);
                        return;
                    }
                    R(0) = 17;
                    gm_set_u32(R(31) + 2132, R(0));
                }
            }
            R(4) = 0x80AD0000u;
            R(0) = R(3) & 0xFFu;
            LFS(1, R(31) + AC_POS_Z);
            cr_cmp_u(ctx, 0, R(0), 0x1u);
            LFS(0, OB_RO_3610);
            FS(0, F(1) + F(0));
            STFS(R(31) + AC_POS_Z, 0);
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(4) = 0x80350000u;
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = D_80352AF4;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A76B94u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = 2;
                R(0) = 0;
                gm_set_u8(R(31) + 1674, R(3));
                gm_set_u8(R(31) + 1673, R(0));
            } else {
                cr_cmp_u(ctx, 0, R(0), 0x2u);
                if (CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(31) + FB_VTABLE);
                    R(4) = 0x80350000u;
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = D_80352B34;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A76BCCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = 1;
                    gm_set_u8(R(31) + 1674, R(0));
                    gm_set_u8(R(31) + 1673, R(0));
                }
            }
            R(3) = R(31);
            NV_R(30, 1);
            BL(0x80A76BE4u, hle_fn_3_D4130);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                NV_R(30, 0);
            }
            R(0) = gm_u32(R(31) + 2124);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(31) + 2132);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 17);
                if (CR_BIT(ctx, 2)) {
                    NV_R(30, 0);
                }
            }
            cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = 0x80430000u;
                R(6) = 0x80430000u;
                R(5) = gm_u32(D_8042A1C8);
                R(4) = R(31) + 2076;
                R(3) = gm_u32(D_80429FC8);
                R(6) = 0;
                R(5) = gm_u8(R(5) + 4622);
                R(7) = gm_u32(R(31) + 2128);
                BL(0x80A76C38u, fn_800D0470);
            }
            R(3) = R(31);
            BL(0x80A76C40u, hle_fn_3_D41C0);
            LFS(0, R(31) + AC_POS_X);
            R(0) = 0;
            STFS(sp + 24, 0);
            LFS(0, R(31) + AC_POS_Y);
            STFS(sp + 28, 0);
            LFS(0, R(31) + AC_POS_Z);
            STFS(sp + 32, 0);
            R(3) = gm_u8(R(31) + 1684);
            gm_set_u8(sp + 36, R(3));
            R(3) = gm_u32(R(31) + 2132);
            gm_set_u32(sp + 40, R(3));
            gm_set_u8(sp + 44, R(0));
            R(0) = gm_u32(R(31) + 2136);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(31) + 1673);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    R(0) = 1;
                    gm_set_u8(sp + 45, R(0));
                    skip_80A76C9C = 1;
                }
            }
            if (!skip_80A76C9C) {
                R(0) = 0;
                gm_set_u8(sp + 45, R(0));
            }
            R(0) = 0;
            gm_set_u8(sp + 46, R(0));
            R(0) = gm_u32(R(31) + 1820);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(31) + 1816);
                R(0) = R(3) + 1;
                gm_set_u8(sp + 46, R(0));
            }
            R(3) = R(31);
            R(4) = sp + 24;
            BL(0x80A76CC8u, hle_fn_80022600);
        }
    }
}

/* 0x80A76CE0: (gm_en_enemies.c, objblock_hit_from_side_76ce0: daEnObjBlock_c: when +1636 is 0, +1634 set and the byte +1676 clear, becomes a used block: the bounce state 0x80352AF4, +1636 = 16, kind +2124 = 3, the collision removed, the dBg_ctr_c and TileRenderer (tile 50) registered, a sound 627 for the player +1684 (fn_80057EE0), its content record to fn_80022600 and the course flag fn_800D0470) */
static void ob_hitFromSide(GM_CTX) {
    I2_FN(0x80A76CE0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u16(R(3) + 1636);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(3) + 1634);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(3) + 1676);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(3) + FB_VTABLE);
                R(4) = D_80352AF4;
                R(12) = gm_u32(R(12) + 212);
                ctx->ctr = R(12);
                { ctx->lr = 0x80A76D34u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(6) = 2;
                R(5) = 0;
                R(4) = 16;
                R(0) = 3;
                gm_set_u8(R(31) + 1674, R(6));
                R(3) = R(31) + 328;
                gm_set_u8(R(31) + 1677, R(6));
                gm_set_u8(R(31) + 1673, R(5));
                gm_set_u16(R(31) + 1636, R(4));
                gm_set_u32(R(31) + 2124, R(0));
                BL(0x80A76D60u, hle_removeFromList__13ActivePhysicsFv);
                R(3) = R(31) + 1332;
                BL(0x80A76D68u, hle_entry__9dBg_ctr_cFv);
                R(3) = 0x80430000u;
                R(4) = gm_u32(R(31) + 2068);
                NV_R(30, gm_u32(D_80429DD0));
                cr_cmp_u(ctx, 0, R(30), R(4));
                if (!CR_BIT(ctx, 2)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                    if (!CR_BIT(ctx, 2)) {
                        { uint32_t a_ = R(4); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
                        CR0(ctx, R(5));
                        if (!CR_BIT(ctx, 2)) {
                            R(5) = R(5) - 100;
                        }
                        R(3) = R(4) + 100;
                        R(4) = R(31) + 2068;
                        BL(0x80A76D9Cu, hle_fn_80161800);
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
                    if (!CR_BIT(ctx, 2)) {
                        { uint32_t a_ = R(30); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
                        CR0(ctx, R(5));
                        if (!CR_BIT(ctx, 2)) {
                            R(5) = R(5) - 100;
                        }
                        R(3) = R(30) + 100;
                        R(4) = R(31) + 2068;
                        BL(0x80A76DBCu, hle_fn_80161750);
                    }
                }
                R(3) = gm_u32(R(31) + 2068);
                R(4) = 0;
                BL(0x80A76DC8u, hle_getTileRendererList__7dBgGm_cFi);
                R(4) = R(31) + 1688;
                BL(0x80A76DD0u, add__Q212TileRenderer4ListFP12TileRenderer_80014820);
                R(3) = 0x80AD0000u;
                R(0) = 50;
                LFS(1, OB_RO_361C);
                R(4) = 0x80AD0000u;
                LFS(0, R(31) + AC_POS_Y);
                R(3) = gm_u8(R(31) + 1684);
                FS(0, F(1) + F(0));
                LFS(2, R(31) + AC_POS_X);
                LFS(1, OB_RO_3600);
                R(3) = (uint32_t)(int8_t)R(3);
                cr_cmp_s(ctx, 0, (int32_t)R(3), -1);
                gm_set_u16(R(31) + 1696, R(0));
                FS(1, F(2) - F(1));
                FU(0) = FU(0) ^ 0x8000000000000000ull;
                STFS(R(31) + 1700, 1);
                STFS(R(31) + 1704, 0);
                if (!CR_BIT(ctx, 2)) {
                    BL(0x80A76E18u, hle_getCtrlPlayer__9daPyMng_cFi);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = gm_u32(R(3) + 4240);
                        R(5) = 0;
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
                        if (CR_BIT(ctx, 2)) {
                            R(5) = 1;
                        }
                        R(4) = 627;
                        R(6) = 0;
                        BL(0x80A76E40u, hle_fn_80057EE0);
                    }
                }
                LFS(0, R(31) + AC_POS_X);
                R(3) = 0;
                STFS(sp + 8, 0);
                LFS(0, R(31) + AC_POS_Y);
                STFS(sp + 12, 0);
                LFS(0, R(31) + AC_POS_Z);
                STFS(sp + 16, 0);
                R(0) = gm_u8(R(31) + 1684);
                gm_set_u8(sp + 20, R(0));
                R(0) = gm_u32(R(31) + 2132);
                gm_set_u32(sp + 24, R(0));
                gm_set_u8(sp + 28, R(3));
                R(0) = gm_u32(R(31) + 2136);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = 1;
                    gm_set_u8(sp + 29, R(0));
                } else {
                    gm_set_u8(sp + 29, R(3));
                }
                R(0) = 0;
                gm_set_u8(sp + 30, R(0));
                R(0) = gm_u32(R(31) + 1820);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = gm_u32(R(31) + 1816);
                    R(0) = R(3) + 1;
                    gm_set_u8(sp + 30, R(0));
                }
                R(3) = R(31);
                R(4) = sp + 8;
                BL(0x80A76EB8u, hle_fn_80022600);
                R(3) = 0x80430000u;
                R(6) = 0x80430000u;
                R(5) = gm_u32(D_8042A1C8);
                R(4) = R(31) + 2076;
                R(3) = gm_u32(D_80429FC8);
                R(6) = 0;
                R(5) = gm_u8(R(5) + 4622);
                R(7) = gm_u32(R(31) + 2128);
                BL(0x80A76EDCu, fn_800D0470);
            }
        }
    }
}

/* 0x80A76F00: (gm_en_enemies.c, objblock_check_item10_76f00: daEnObjBlock_c: for item +2132 = 10 asks fn_800E76A0 on the global 0x80429FD0 about the home +2076: results 2 or 3 change the item to 1 or 16 and return 1, others return 0; any other item returns 1) */
static void ob_checkItem10(GM_CTX) {
    I2_FN(0x80A76F00u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2132);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 10);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0x80430000u;
        R(4) = R(31) + 2076;
        R(3) = gm_u32(D_8042A0D0);
        R(5) = 0;
        R(6) = 0;
        BL(0x80A76F38u, fn_800E76A0);
        R(0) = R(3) - 2;
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (!CR_BIT(ctx, 1)) {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
            if (CR_BIT(ctx, 2)) {
                R(0) = 16;
                gm_set_u32(R(31) + 2132, R(0));
            } else {
                R(0) = 1;
                gm_set_u32(R(31) + 2132, R(0));
            }
            R(3) = 1;
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 1;
    }
}

/* 0x80A76F90: (gm_en_enemies.c, objblock_item_adjust_76f90: daEnObjBlock_c: for kind +2124 0 or 2, fn_80022100 on the item +2132 with the player +1684 (signed); a tail call) */
static void ob_itemAdjust(GM_CTX) {
    R(0) = gm_u32(R(3) + 2124);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (!CR_BIT(ctx, 2)) return;
    }
    R(0) = gm_u8(R(3) + 1684);
    R(4) = R(3) + 2132;
    R(5) = (uint32_t)(int8_t)R(0);
    hle_fn_80022100(ctx, base); return;
}

/* 0x80A76FB4: (by use) no calls */
static void ob_f6FB4(GM_CTX) {
}

/* 0x80A76FC0: (gm_en_enemies.c, objblock_spawn_item_76fc0: daEnObjBlock_c: unless fn_80022770 refuses the item +2132, builds the content record (position, player +1684, item, flags from +2136/+1673/+1816/+1820) and spawns it with fn_80022780 (rail blocks, +2120 = 1 or when fn_80022390 says so, but not for +2128 2 or 4) or else fn_800226D0) */
static void ob_spawnItem(GM_CTX) {
    I2_FN(0x80A76FC0u);
    gptr sp = gm_frame_sp;
    int skip_80A77074 = 0;
    int skip_80A770AC = 0;
    int skip_80A770C4 = 0;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 2132);
    BL(0x80A76FDCu, hle_fn_80022770);
    R(0) = R(3) & 0xFFu;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80A76FECu, hle_fn_80022390);
        R(0) = gm_u32(R(31) + 2136);
        R(5) = R(3);
        R(6) = 0;
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(6) = 1;
        }
        LFS(0, R(31) + AC_POS_X);
        R(0) = 0;
        STFS(sp + 8, 0);
        LFS(1, R(31) + AC_POS_Y);
        STFS(sp + 12, 1);
        LFS(0, R(31) + AC_POS_Z);
        STFS(sp + 16, 0);
        R(4) = gm_u8(R(31) + 1684);
        gm_set_u8(sp + 20, R(4));
        R(4) = gm_u32(R(31) + 2132);
        gm_set_u32(sp + 24, R(4));
        gm_set_u8(sp + 28, R(0));
        R(0) = gm_u32(R(31) + 2136);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(31) + 1673);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(4) = 0x80AD0000u;
                R(0) = 1;
                LFS(0, OB_RO_362C);
                R(6) = 0;
                gm_set_u8(sp + 29, R(0));
                FS(0, F(1) + F(0));
                STFS(sp + 12, 0);
                skip_80A77074 = 1;
            }
        }
        if (!skip_80A77074) {
            R(0) = 0;
            gm_set_u8(sp + 29, R(0));
        }
        R(0) = 0;
        gm_set_u8(sp + 30, R(0));
        R(0) = gm_u32(R(31) + 1820);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(4) = gm_u32(R(31) + 1816);
            R(0) = R(4) + 1;
            gm_set_u8(sp + 30, R(0));
        }
        R(0) = gm_u32(R(31) + 2120);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) skip_80A770AC = 1;
        }
        if (!skip_80A770AC) {
            R(6) = 1;
        }
        R(0) = gm_u32(R(31) + 2128);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
            if (!CR_BIT(ctx, 2)) skip_80A770C4 = 1;
        }
        if (!skip_80A770C4) {
            R(6) = 0;
        }
        cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(31);
            R(4) = sp + 8;
            R(6) = 0;
            BL(0x80A770DCu, hle_fn_80022780);
        } else {
            R(3) = R(31);
            R(4) = sp + 8;
            BL(0x80A770ECu, hle_fn_800226D0);
        }
    }
}

/* 0x80A77100: (by use) 1 call to the row's own; 5 virtual / pointer calls - (gm_en_enemies.c, objblock_after_bounce_77100: daEnObjBlock_c after a bounce (r4 a mode): pos.z back to +2100, bytes +1653..+1656 cleared; an empty brick goes to the DOL state 0x80353970; otherwise spawns the content (fn_3_D41F0) and goes to Wait 0x80B19590 (item 17, then cleared; item 10 unless r4 = 1, which picks the DOL state 0x80352B74) or else to HitWait 0x80B195D0 as a used block (kind 3, tile 50, the used-block callbacks 0x80021140.. at +1744 and +1396, flag 0x200 or else 0x80 of +1540 cleared)) */
static void ob_afterBounce(GM_CTX) {
    I2_FN(0x80A77100u);
    R(5) = 0;
    NV_R(31, R(3));
    NV_R(30, R(4));
    R(0) = gm_u32(R(3) + 2124);
    LFS(0, R(3) + 2100);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    STFS(R(3) + AC_POS_Z, 0);
    gm_set_u8(R(3) + 1653, R(5));
    gm_set_u8(R(3) + 1654, R(5));
    gm_set_u8(R(3) + 1655, R(5));
    gm_set_u8(R(3) + 1656, R(5));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 2132);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(3) + FB_VTABLE);
            R(4) = D_80353970;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80A77168u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    R(3) = R(31);
    BL(0x80A77174u, hle_fn_3_D41F0);
    R(0) = gm_u32(R(31) + 2132);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 17);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = OB_BSS_9590;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A7719Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = 0;
        gm_set_u32(R(31) + 2132, R(0));
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 10);
    if (CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(30), 1);
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = 0x80350000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = D_80352B74;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A771D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = OB_BSS_9590;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A771F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(4) = 0x80B20000u;
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = OB_BSS_95D0;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A77214u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(31) + 1540);
    R(5) = D_80021140;
    R(4) = 0x80020000u;
    R(0) = R(0) & 0x200u;
    CR0(ctx, R(0));
    R(3) = 0x80020000u;
    R(4) = D_80021150;
    R(6) = 3;
    R(3) = D_80021160;
    R(0) = 50;
    gm_set_u32(R(31) + 2124, R(6));
    gm_set_u16(R(31) + 1696, R(0));
    gm_set_u32(R(31) + 1744, R(5));
    gm_set_u32(R(31) + 1748, R(4));
    gm_set_u32(R(31) + 1752, R(3));
    gm_set_u32(R(31) + 1396, R(5));
    gm_set_u32(R(31) + 1400, R(4));
    gm_set_u32(R(31) + 1404, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 1540);
        R(0) = R(0) & 0xFFFFFDFFu;
        gm_set_u32(R(31) + 1540, R(0));
        return;
    }
    R(0) = gm_u32(R(31) + 1540);
    R(0) = R(0) & 0xFFFFFF7Fu;
    gm_set_u32(R(31) + 1540, R(0));
}

/* 0x80A772A0: calledWhenDownMoveDiffEndExecutes (vtable + 0x29C) (daEnBlockMain_c's slot: calledWhenDownMoveDiffEndExecutes) */
static void ob_calledWhenDownMoveDiffEndExecutes(GM_CTX) {
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(4) = OB_BSS_9590;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr); return;
}

/* 0x80A772C0: (by use) calls search, Delete */
static void ob_f72C0(GM_CTX) {
    I2_FN(0x80A772C0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1820);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + 1724);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            BL(0x80A772F4u, hle_search__7fBase_cFUi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(31, R(3));
            if (CR_BIT(ctx, 2)) {
                R(3) = R(30);
                BL(0x80A77308u, hle_Delete__7fBase_cFv);
            }
            LFS(2, R(31) + AC_POS_Z);
            R(3) = 0x80AD0000u;
            LFS(1, R(30) + 1800);
            LFS(3, R(31) + AC_POS_Y);
            FS(4, F(2) + F(1));
            LFS(0, R(30) + 1796);
            LFS(2, R(31) + AC_POS_X);
            FS(5, F(3) + F(0));
            LFS(0, R(30) + 2092);
            LFS(1, R(30) + 1792);
            LFS(3, R(30) + 1568);
            FS(6, F(2) + F(1));
            LFS(1, R(30) + 1564);
            LFS(2, R(30) + 1560);
            FS(0, F(0) - F(5));
            FS(7, F(5) + F(1));
            LFS(1, OB_RO_3604);
            FS(2, F(6) + F(2));
            STFS(sp + 20, 6);
            FS(3, F(4) + F(3));
            STFS(sp + 24, 5);
            STFS(sp + 28, 4);
            STFS(sp + 8, 2);
            STFS(sp + 12, 7);
            STFS(sp + 16, 3);
            STFS(R(30) + AC_POS_X, 2);
            STFS(R(30) + AC_POS_Y, 7);
            STFS(R(30) + AC_POS_Z, 1);
            STFS(R(30) + 2108, 0);
            STFS(R(30) + 2088, 6);
            STFS(R(30) + 2092, 5);
            STFS(R(30) + 2096, 4);
        }
    }
}

/* 0x80A773A0: (by use) calls search, Delete, getLoopPosX */
static void ob_f73A0(GM_CTX) {
    I2_FN(0x80A773A0u);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1820);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + 1724);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            BL(0x80A773DCu, hle_search__7fBase_cFUi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(31, R(3));
            if (CR_BIT(ctx, 2)) {
                R(3) = R(30);
                BL(0x80A773F0u, hle_Delete__7fBase_cFv);
            }
            R(0) = gm_u32(R(30) + 1824);
            LFS(2, R(31) + 1316);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                LFS(0, R(30) + 2076);
                LFS(31, R(30) + AC_POS_X);
                FS(1, F(0) + F(2));
                BL(0x80A77410u, hle_getLoopPosX__10dScStage_cFf);
                F(0) = frsp(F(1));
                LFS(3, R(30) + 2080);
                LFS(2, R(30) + 1564);
                STFS(R(30) + AC_POS_X, 1);
                FS(1, F(3) + F(2));
                FS(0, F(0) - F(31));
                STFS(R(30) + AC_POS_Y, 1);
                STFS(R(30) + 2104, 0);
            } else {
                LFS(1, R(30) + 2080);
                R(3) = 0x80AD0000u;
                LFS(0, OB_RO_360C);
                FS(2, F(1) + F(2));
                LFS(1, R(30) + 1564);
                STFS(R(30) + 2104, 0);
                FS(0, F(1) + F(2));
                STFS(R(30) + AC_POS_Y, 0);
            }
        }
    }
}

/* 0x80A77480: calledWhenUpMoveDiffExecutes (vtable + 0x28C) (daEnBlockMain_c's slot: calledWhenUpMoveDiffExecutes) - (gm_en_enemies.c, objblock_after_bounce0_77480: daEnObjBlock_c slot +652: fn_3_D4330 with the mode 0; a tail call) */
static void ob_calledWhenUpMoveDiffExecutes(GM_CTX) {
    R(4) = 0;
    hle_fn_3_D4330(ctx, base); return;
}

/* 0x80A77490: calledWhenDownMoveDiffExecutes (vtable + 0x298) (daEnBlockMain_c's slot: calledWhenDownMoveDiffExecutes) */
static void ob_calledWhenDownMoveDiffExecutes(GM_CTX) {
    R(4) = 1;
    hle_fn_3_D4330(ctx, base); return;
}

/* 0x80A774A0: initializeState_SerchRailID (daEnObjBlock_c::StateID_SerchRailID) */
static void ob_initializeState_SerchRailID(GM_CTX) {
}

/* 0x80A774B0: finalizeState_SerchRailID (daEnObjBlock_c::StateID_SerchRailID) */
static void ob_finalizeState_SerchRailID(GM_CTX) {
}

/* 0x80A774C0: executeState_SerchRailID (daEnObjBlock_c::StateID_SerchRailID) */
static void ob_executeState_SerchRailID(GM_CTX) {
    I2_FN(0x80A774C0u);
    NV_R(31, R(3));
    BL(0x80A774D8u, fn_80037060);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = OB_BSS_9590;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A774FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A77510: initializeState_SerchObjPolID (daEnObjBlock_c::StateID_SerchObjPolID) */
static void ob_initializeState_SerchObjPolID(GM_CTX) {
}

/* 0x80A77520: finalizeState_SerchObjPolID (daEnObjBlock_c::StateID_SerchObjPolID) */
static void ob_finalizeState_SerchObjPolID(GM_CTX) {
}

/* 0x80A77530: executeState_SerchObjPolID (daEnObjBlock_c::StateID_SerchObjPolID) */
static void ob_executeState_SerchObjPolID(GM_CTX) {
    I2_FN(0x80A77530u);
    NV_R(31, R(3));
    BL(0x80A77548u, fn_80037110);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = 0x80B20000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = OB_BSS_9590;
        ctx->ctr = R(12);
        { ctx->lr = 0x80A7756Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A77580: initializeState_Wait (daEnObjBlock_c::StateID_Wait) - (gm_en_enemies.c, objblock_state_wait_init_77580: daEnObjBlock_c StateID_Wait initialise: empty) */
static void ob_initializeState_Wait(GM_CTX) {
}

/* 0x80A77590: finalizeState_Wait (daEnObjBlock_c::StateID_Wait) - (gm_en_enemies.c, objblock_state_wait_final_77590: daEnObjBlock_c StateID_Wait finalise: empty) */
static void ob_finalizeState_Wait(GM_CTX) {
}

/* 0x80A775A0: executeState_Wait (daEnObjBlock_c::StateID_Wait) - (gm_en_enemies.c, objblock_state_wait_exec_775a0: daEnObjBlock_c StateID_Wait execute: the hit handling fn_3_D3C60, or fn_3_D3F10 for kind +2124 = 4, then fn_80021780) */
static void ob_executeState_Wait(GM_CTX) {
    I2_FN(0x80A775A0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2124);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A775C4u, hle_fn_3_D3C60);
    } else {
        BL(0x80A775CCu, hle_fn_3_D3F10);
    }
    R(3) = R(31);
    BL(0x80A775D4u, hle_fn_80021780);
}

/* 0x80A775F0: initializeState_HitWait (daEnObjBlock_c::StateID_HitWait) - (gm_en_enemies.c, objblock_state_hitwait_init_775f0: daEnObjBlock_c StateID_HitWait initialise: empty) */
static void ob_initializeState_HitWait(GM_CTX) {
}

/* 0x80A77600: finalizeState_HitWait (daEnObjBlock_c::StateID_HitWait) */
static void ob_finalizeState_HitWait(GM_CTX) {
}

/* 0x80A77610: executeState_HitWait (daEnObjBlock_c::StateID_HitWait) - (gm_en_enemies.c, objblock_state_hitwait_exec_77610: daEnObjBlock_c StateID_HitWait execute: a tail call to the hit handling fn_3_D3C60) */
static void ob_executeState_HitWait(GM_CTX) {
    hle_fn_3_D3C60(ctx, base); return;
}

/* 0x80A77620: isQuakeDamage (vtable + 0x150) - (gm_en_enemies.c, objblock_ret0_77620: daEnObjBlock_c slot +336: returns 0) */
static void ob_isQuakeDamage(GM_CTX) {
    R(3) = 0;
}

/* 0x80A77630: dtor (vtable + 0x48) - (gm_en_enemies.c, objblock_dtor_77630: daEnObjBlock_c destructor: unlinks +2068 from its dBgGm list (fn_80161800), destroys the two state managers of the object at +1940 and the 7 entries of 8 bytes at +1832, the TileRenderer +1688, the dBg_ctr_c +1332, then dEn_c's destructor; freed when r4 > 0) */
static void ob_dtor(GM_CTX) {
    I2_FN(0x80A77630u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(0) = a_ + 0x814u; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(3) + 2068);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                { uint32_t a_ = R(3); R(5) = a_ + 0x64u; ctx->xer_ca = R(5) < a_; }
                CR0(ctx, R(5));
                if (!CR_BIT(ctx, 2)) {
                    R(5) = R(5) - 100;
                }
                R(3) = R(3) + 100;
                R(4) = R(28) + 2068;
                BL(0x80A77688u, hle_fn_80161800);
            }
        }
        { uint32_t a_ = R(28); R(31) = a_ + 0x728u; ctx->xer_ca = R(31) < a_; }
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
                                BL(0x80A776B8u, hle___dt__15dStateMgrBase_cFv);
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
                                BL(0x80A776D4u, hle___dt__15dStateMgrBase_cFv);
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
            BL(0x80A776ECu, __destroy_arr_802DCA98);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(28) + 1688;
            R(4) = -1;
            BL(0x80A77700u, __dt__12TileRendererFv_800145F0);
            cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(28) + 1332;
                R(4) = -1;
                BL(0x80A77714u, hle___dt__9dBg_ctr_cFv);
                R(3) = R(28);
                R(4) = 0;
                BL(0x80A77720u, hle___dt__5dEn_cFv);
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(28);
            BL(0x80A77730u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(28);
}

/* 0x80A77760: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, objblock_static_init_77760: static initialiser of daEnObjBlock_c: its state objects SerchRailID 0x80B19510, SerchObjPolID 0x80B19550, Wait 0x80B19590, HitWait 0x80B195D0 from the function table 0x80AFEDAC, each named (0x80AFEE38..) and registered for destruction) */
static void ob_staticInit(GM_CTX) {
    I2_FN(0x80A77760u);
    gptr sp = gm_frame_sp;
    NV_R(28, 0x80B00000u);
    NV_R(29, 0x80B20000u);
    NV_R(28, OB_PROFILE);
    R(3) = OB_PTMF;
    NV_R(27, gm_u32(OB_PTMF));
    R(6) = OB_PTMF + 12;
    R(5) = OB_PTMF + 24;
    R(12) = gm_u32(OB_PTMF + 4);
    NV_R(29, OB_BSS_9500);
    R(11) = gm_u32(OB_PTMF + 8);
    R(4) = OB_STR_SERCHRAILID;
    R(10) = gm_u32(OB_PTMF + 12);
    R(3) = OB_BSS_9510;
    R(9) = gm_u32(OB_PTMF + 16);
    R(8) = gm_u32(OB_PTMF + 20);
    R(7) = gm_u32(OB_PTMF + 24);
    R(6) = gm_u32(OB_PTMF + 28);
    R(0) = gm_u32(OB_PTMF + 32);
    gm_set_u32(sp + 116, R(27));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80A777E4u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B00000u);
    R(3) = OB_BSS_9510;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, OB_DATA_EEC8);
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x80A70000u);
    R(11) = gm_u32(sp + 148);
    R(4) = D_80A77AA0;
    R(10) = gm_u32(sp + 128);
    R(5) = OB_BSS_9500;
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(OB_BSS_9510, R(30));
    gm_set_u32(OB_BSS_951C, R(27));
    gm_set_u32(OB_BSS_9520, R(12));
    gm_set_u32(OB_BSS_9524, R(11));
    gm_set_u32(OB_BSS_9528, R(10));
    gm_set_u32(OB_BSS_952C, R(9));
    gm_set_u32(OB_BSS_9530, R(8));
    gm_set_u32(OB_BSS_9534, R(7));
    gm_set_u32(OB_BSS_9538, R(6));
    gm_set_u32(OB_BSS_953C, R(0));
    BL(0x80A7784Cu, __register_global_object_809A2E40);
    R(3) = OB_PTMF + 36;
    R(6) = OB_PTMF + 48;
    R(5) = OB_PTMF + 60;
    NV_R(27, gm_u32(OB_PTMF + 36));
    R(12) = gm_u32(OB_PTMF + 40);
    R(4) = OB_STR_SERCHOBJPOLID;
    R(11) = gm_u32(OB_PTMF + 44);
    R(3) = OB_BSS_9550;
    R(10) = gm_u32(OB_PTMF + 48);
    R(9) = gm_u32(OB_PTMF + 52);
    R(8) = gm_u32(OB_PTMF + 56);
    R(7) = gm_u32(OB_PTMF + 60);
    R(6) = gm_u32(OB_PTMF + 64);
    R(0) = gm_u32(OB_PTMF + 68);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A778ACu, hle___ct__12dStateBase_cFPCc);
    R(3) = OB_BSS_9550;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = D_80A77AA0;
    R(11) = gm_u32(sp + 112);
    R(5) = OB_BSS_9540;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(OB_BSS_9550, R(30));
    gm_set_u32(OB_BSS_955C, R(27));
    gm_set_u32(OB_BSS_9560, R(12));
    gm_set_u32(OB_BSS_9564, R(11));
    gm_set_u32(OB_BSS_9568, R(10));
    gm_set_u32(OB_BSS_956C, R(9));
    gm_set_u32(OB_BSS_9570, R(8));
    gm_set_u32(OB_BSS_9574, R(7));
    gm_set_u32(OB_BSS_9578, R(6));
    gm_set_u32(OB_BSS_957C, R(0));
    BL(0x80A77908u, __register_global_object_809A2E40);
    R(3) = OB_PTMF + 72;
    R(6) = OB_PTMF + 84;
    R(5) = OB_PTMF + 96;
    NV_R(27, gm_u32(OB_PTMF + 72));
    R(12) = gm_u32(OB_PTMF + 76);
    R(4) = OB_STR_WAIT;
    R(11) = gm_u32(OB_PTMF + 80);
    R(3) = OB_BSS_9590;
    R(10) = gm_u32(OB_PTMF + 84);
    R(9) = gm_u32(OB_PTMF + 88);
    R(8) = gm_u32(OB_PTMF + 92);
    R(7) = gm_u32(OB_PTMF + 96);
    R(6) = gm_u32(OB_PTMF + 100);
    R(0) = gm_u32(OB_PTMF + 104);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A77968u, hle___ct__12dStateBase_cFPCc);
    R(3) = OB_BSS_9590;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80A77AA0;
    R(11) = gm_u32(sp + 76);
    R(5) = OB_BSS_9580;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(OB_BSS_9590, R(30));
    gm_set_u32(OB_BSS_959C, R(27));
    gm_set_u32(OB_BSS_95A0, R(12));
    gm_set_u32(OB_BSS_95A4, R(11));
    gm_set_u32(OB_BSS_95A8, R(10));
    gm_set_u32(OB_BSS_95AC, R(9));
    gm_set_u32(OB_BSS_95B0, R(8));
    gm_set_u32(OB_BSS_95B4, R(7));
    gm_set_u32(OB_BSS_95B8, R(6));
    gm_set_u32(OB_BSS_95BC, R(0));
    BL(0x80A779C4u, __register_global_object_809A2E40);
    R(3) = OB_PTMF + 108;
    R(6) = OB_PTMF + 120;
    R(5) = OB_PTMF + 132;
    NV_R(27, gm_u32(OB_PTMF + 108));
    R(12) = gm_u32(OB_PTMF + 112);
    R(4) = OB_STR_HITWAIT;
    R(11) = gm_u32(OB_PTMF + 116);
    R(3) = OB_BSS_95D0;
    R(10) = gm_u32(OB_PTMF + 120);
    R(9) = gm_u32(OB_PTMF + 124);
    R(8) = gm_u32(OB_PTMF + 128);
    R(7) = gm_u32(OB_PTMF + 132);
    R(6) = gm_u32(OB_PTMF + 136);
    R(0) = gm_u32(OB_PTMF + 140);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A77A24u, hle___ct__12dStateBase_cFPCc);
    R(3) = OB_BSS_95D0;
    NV_R(28, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = D_80A77AA0;
    R(10) = gm_u32(sp + 20);
    R(5) = OB_BSS_95C0;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(OB_BSS_95D0, R(30));
    gm_set_u32(OB_BSS_95DC, R(28));
    gm_set_u32(OB_BSS_95E0, R(12));
    gm_set_u32(OB_BSS_95E4, R(11));
    gm_set_u32(OB_BSS_95E8, R(10));
    gm_set_u32(OB_BSS_95EC, R(9));
    gm_set_u32(OB_BSS_95F0, R(8));
    gm_set_u32(OB_BSS_95F4, R(7));
    gm_set_u32(OB_BSS_95F8, R(6));
    gm_set_u32(OB_BSS_95FC, R(0));
    BL(0x80A77A80u, __register_global_object_809A2E40);
    R(11) = sp + 176;
}

/* ================================================================== daEnOP_c (op, linked 0x80A77C20-0x80A7905F) */

/* 0x80A77C20: the profile's build (EN_OBJ_POL): new daEnOP_c, its constructor inlined */
static void op_build(GM_CTX) {
    I2_FN(0x80A77C20u);
    R(3) = 19504;
    BL(0x80A77C40u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A77C50u, hle___ct__5dEn_cFv);
        R(4) = 0x80B00000u;
        R(3) = R(30) + 1316;
        R(4) = OP_VTABLE;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80A77C64u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80A77C74u, hle_fn_8016A2F0);
        gm_set_u32(R(30) + 1376, R(31));
        R(4) = OP_DATA_A298;
        R(3) = 0x80B00000u;
        gm_set_u32(R(30) + 1380, R(4));
        NV_R(29, R(30) + 1380);
        R(3) = OP_DATA_9B28;
        R(6) = 0x80B00000u;
        gm_set_u32(R(30) + 1384, R(3));
        R(6) = OP_DATA_A2C8;
        R(3) = 0x80B00000u;
        R(4) = R(29) + 4;
        gm_set_u32(R(30) + 1388, R(6));
        R(3) = OP_DATA_A2E0;
        R(6) = 0x80370000u;
        R(5) = R(29) + 8;
        gm_set_u32(R(30) + 1392, R(3));
        R(3) = R(29) + 24;
        R(6) = D_80377A04;
        gm_set_u32(R(29) + 16, R(29));
        gm_set_u32(R(30) + 1400, R(31));
        BL(0x80A77CCCu, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
        R(4) = 0x80B00000u;
        R(3) = R(30) + 1500;
        R(4) = OP_DATA_A268;
        gm_set_u32(R(29) + 0, R(4));
        BL(0x80A77CE0u, hle___ct__9dBg_ctr_cFv);
        NV_R(31, R(30) + 1756);
        R(3) = R(31);
        BL(0x80A77CECu, __ct__16dHeapAllocator_cFv_80069020);
        R(4) = 0x80A70000u;
        R(5) = 0x80A70000u;
        R(3) = R(31) + 28;
        R(6) = 8848;
        R(4) = D_80A77D30;
        R(5) = D_80A77EA0;
        R(7) = 2;
        BL(0x80A77D0Cu, __construct_array_802DC9A0);
    }
    R(3) = R(30);
}

/* 0x80A77D30: (by use) calls __construct_array */
static void op_f7D30(GM_CTX) {
    I2_FN(0x80A77D30u);
    R(6) = 132;
    R(7) = 9;
    NV_R(31, 0x80A70000u);
    R(5) = D_80A77E30;
    NV_R(30, 0x80A70000u);
    R(4) = D_80A77DC0;
    NV_R(29, R(3));
    BL(0x80A77D68u, __construct_array_802DC9A0);
    R(3) = R(29) + 1188;
    R(4) = D_80A77DC0;
    R(5) = D_80A77E30;
    R(6) = 132;
    R(7) = 54;
    BL(0x80A77D80u, __construct_array_802DC9A0);
    R(3) = R(29) + 8316;
    R(4) = D_80A77DC0;
    R(5) = D_80A77E30;
    R(6) = 132;
    R(7) = 4;
    BL(0x80A77D98u, __construct_array_802DC9A0);
    R(3) = R(29);
}

/* 0x80A77DC0: (by use) calls __ct__Q23m3d5mdl_cFv, __ct */
static void op_f7DC0(GM_CTX) {
    I2_FN(0x80A77DC0u);
    NV_R(30, R(3));
    BL(0x80A77DDCu, hle___ct__Q23m3d5mdl_cFv);
    R(3) = 0x80330000u;
    NV_R(31, 0);
    R(3) = D_803295D8;
    gm_set_u32(R(30) + 64, R(3));
    R(3) = R(30) + 76;
    gm_set_u32(R(30) + 68, R(31));
    gm_set_u32(R(30) + 72, R(31));
    BL(0x80A77DFCu, hle___ct__12mAllocator_cFv);
    R(3) = 0x80330000u;
    gm_set_u32(R(30) + 104, R(31));
    R(3) = D_80329548;
    gm_set_u32(R(30) + 64, R(3));
    R(3) = R(30);
}

/* 0x80A77E30: (by use) calls __dt__Q23m3d11anmTexPat_cFv, __dt__Q23m3d5mdl_cFv, __dl */
static void op_f7E30(GM_CTX) {
    I2_FN(0x80A77E30u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 64;
        BL(0x80A77E60u, hle___dt__Q23m3d11anmTexPat_cFv);
        R(3) = R(30);
        R(4) = -1;
        BL(0x80A77E6Cu, hle___dt__Q23m3d5mdl_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80A77E7Cu, __dl__FPv_802B9280);
        }
    }
    R(3) = R(30);
}

/* 0x80A77EA0: (by use) calls __destroy_arr, __dl */
static void op_f7EA0(GM_CTX) {
    I2_FN(0x80A77EA0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, 0x80A70000u);
        R(5) = 132;
        R(4) = D_80A77E30;
        R(6) = 4;
        R(3) = R(3) + 8316;
        BL(0x80A77EE0u, __destroy_arr_802DCA98);
        R(3) = R(29) + 1188;
        R(4) = D_80A77E30;
        R(5) = 132;
        R(6) = 54;
        BL(0x80A77EF4u, __destroy_arr_802DCA98);
        R(3) = R(29);
        R(4) = D_80A77E30;
        R(5) = 132;
        R(6) = 9;
        BL(0x80A77F08u, __destroy_arr_802DCA98);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80A77F18u, __dl__FPv_802B9280);
        }
    }
    R(3) = R(29);
}

/* 0x80A77F40: (by use) calls HurtMarioBecauseOfBeingSquashed */
static void op_f7F40(GM_CTX) {
    R(0) = gm_u8(R(4) + 908);
    R(6) = R(3);
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    if (CR_BIT(ctx, 2)) return;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 2)) return;
    R(0) = gm_u8(R(3) + 1497);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(5) = 0x80AD0000u;
    LFS(1, R(3) + 1476);
    LFS(0, OP_RO_3638);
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

/* 0x80A77F9C: (by use) no calls */
static void op_f7F9C(GM_CTX) {
}

/* 0x80A77FA0: (by use) calls HurtMarioBecauseOfBeingSquashed */
static void op_f7FA0(GM_CTX) {
    R(0) = gm_u8(R(4) + 908);
    R(6) = R(3);
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    if (CR_BIT(ctx, 2)) return;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 2)) return;
    R(0) = gm_u8(R(3) + 1497);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        return;
    }
    R(5) = 0x80AD0000u;
    LFS(1, R(3) + 1476);
    LFS(0, OP_RO_3638);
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

/* 0x80A77FFC: (by use) no calls */
static void op_f7FFC(GM_CTX) {
}

/* 0x80A78000: (by use) calls HurtMarioBecauseOfBeingSquashed */
static void op_f8000(GM_CTX) {
    R(0) = gm_u8(R(4) + 908);
    R(6) = R(3);
    cr_cmp_u(ctx, 0, R(0), 0x3u);
    if (CR_BIT(ctx, 2)) return;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (!CR_BIT(ctx, 2)) return;
    R(0) = gm_u8(R(3) + 1497);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    if (!CR_BIT(ctx, 2)) {
        R(5) = 0x80AD0000u;
        LFS(1, R(3) + 1476);
        LFS(0, OP_RO_3638);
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
    LFS(1, R(3) + 1476);
    LFS(0, OP_RO_3638);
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

/* 0x80A78098: (by use) no calls */
static void op_f8098(GM_CTX) {
}

/* 0x80A780A0: (by use) no calls */
static void op_f80A0(GM_CTX) {
    R(0) = gm_u8(R(3) + 1497);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(4) = 0x80AD0000u;
    LFS(1, R(3) + 1476);
    LFS(0, OP_RO_3638);
    cr_fcmp(ctx, 0, F(1), F(0));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 2) & 0x1u;
}

/* 0x80A780D0: (by use) no calls */
static void op_f80D0(GM_CTX) {
    R(0) = gm_u8(R(3) + 1497);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    R(4) = 0x80AD0000u;
    LFS(1, R(3) + 1476);
    LFS(0, OP_RO_3638);
    cr_fcmp(ctx, 0, F(1), F(0));
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 1) & 0x1u;
}

/* 0x80A78100: (by use) no calls */
static void op_f8100(GM_CTX) {
    int skip_80A78154 = 0;
    R(0) = gm_u8(R(3) + 1497);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
        return;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80AD0000u;
        LFS(1, R(3) + 1476);
        LFS(0, OP_RO_3638);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) skip_80A78154 = 1;
        if (!skip_80A78154) {
            R(3) = 1;
            return;
        }
    }
    if (!skip_80A78154) {
        R(4) = 0x80AD0000u;
        LFS(1, R(3) + 1476);
        LFS(0, OP_RO_3638);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (CR_BIT(ctx, 0)) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80A78160: (by use) no calls */
static void op_f8160(GM_CTX) {
    FU(0) = FU(2) ^ 0x8000000000000000ull;
    R(4) = 0x80AD0000u;
    LFS(2, OP_RO_3638);
    STFS(R(3) + 1360, 2);
    STFS(R(3) + 1364, 2);
    STFS(R(3) + 1368, 1);
    STFS(R(3) + 1372, 0);
}

/* 0x80A78180: (by use) calls set, entry */
static void op_f8180(GM_CTX) {
    I2_FN(0x80A78180u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1497);
    LFS(1, R(3) + 1360);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(3, R(3) + 1368);
    LFS(2, R(3) + 1364);
    LFS(4, R(3) + 1372);
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(3) + 1472);
        FS(1, F(1) + F(0));
        FS(3, F(3) + F(0));
    } else {
        LFS(0, R(3) + 1472);
        FS(2, F(2) + F(0));
        FS(4, F(4) + F(0));
    }
    R(5) = 0x80A70000u;
    R(6) = 0x80A70000u;
    R(7) = 0x80A80000u;
    R(4) = R(31);
    R(5) = D_80A77F40;
    R(6) = D_80A77FA0;
    R(7) = D_80A78000;
    R(8) = 3;
    R(9) = 0;
    R(10) = 0;
    R(3) = R(3) + 1500;
    BL(0x80A781FCu, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    R(3) = 0x80A80000u;
    R(5) = 0x80A80000u;
    R(4) = 0x80A80000u;
    R(0) = 1;
    R(3) = D_80A780A0;
    R(5) = D_80A780D0;
    R(4) = D_80A78100;
    gm_set_u32(R(31) + 1576, R(3));
    R(3) = R(31) + 1500;
    gm_set_u32(R(31) + 1580, R(5));
    gm_set_u32(R(31) + 1584, R(4));
    gm_set_u32(R(31) + 1708, R(0));
    BL(0x80A78230u, hle_entry__9dBg_ctr_cFv);
}

/* 0x80A78250: (by use) no calls */
static void op_f8250(GM_CTX) {
    R(4) = 0x80AD0000u;
    R(5) = 0x80AD0000u;
    LFS(0, OP_RO_363C);
    LFS(3, OP_RO_3638);
    FS(1, F(0) * F(1));
    STFS(R(3) + 1728, 3);
    FS(0, F(0) * F(2));
    STFS(R(3) + 1732, 3);
    STFS(R(3) + 1736, 1);
    STFS(R(3) + 1740, 0);
}

/* 0x80A78280: (by use) calls fn_800D7980, fn_800D7880; 2 virtual / pointer calls */
static void op_f8280(GM_CTX) {
    I2_FN(0x80A78280u);
    int skip_80A782D0 = 0;
    int skip_80A782D8 = 0;
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 4);
    R(0) = rotl32(R(4), 20) & 0xFu;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(4), 5) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) skip_80A782D0 = 1;
        if (!skip_80A782D0) {
            R(3) = R(3) + 1380;
            BL(0x80A782CCu, fn_800D7980);
            skip_80A782D8 = 1;
        }
    }
    if (!skip_80A782D0 && !skip_80A782D8) {
        R(12) = gm_u32(R(3) + FB_VTABLE);
        R(4) = OP_BSS_9610;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A782B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        return;
    }
    if (!skip_80A782D8) {
        R(3) = R(3) + 1380;
        BL(0x80A782D8u, hle_fn_800D7880);
    }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(4) = 0x80B20000u;
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = OP_BSS_9690;
    ctx->ctr = R(12);
    { ctx->lr = 0x80A782F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A78310: (by use) no calls */
static void op_f8310(GM_CTX) {
    GM_FN(0x80A78310u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(0) = gm_u8(R(3) + 1497);
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 8, 2);
    LFS(3, R(3) + 1472);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    if (CR_BIT(ctx, 2)) {
        FS(0, F(2) + F(3));
        STFS(sp + 8, 0);
    } else {
        FS(0, F(1) + F(3));
        STFS(sp + 12, 0);
    }
    LFS(2, sp + 8);
    LFS(1, sp + 12);
    LFS(0, sp + 16);
    STFS(R(3) + 19480, 2);
    STFS(R(3) + 19484, 1);
    STFS(R(3) + 19488, 0);
}

/* 0x80A78370: (by use) calls fn_8007FCC0, calc */
static void op_f8370(GM_CTX) {
    I2_FN(0x80A78370u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1497);
    LFS(0, R(3) + 1632);
    LFS(1, R(3) + 1628);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(2, R(3) + 1640);
    LFS(3, R(3) + 1636);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    STFS(sp + 24, 3);
    STFS(sp + 28, 2);
    if (CR_BIT(ctx, 2)) {
        LFS(2, R(3) + 1472);
        LFS(1, R(3) + 1360);
        LFS(0, R(3) + 1368);
        FS(1, F(1) + F(2));
        FS(0, F(0) + F(2));
        STFS(sp + 32, 1);
        STFS(sp + 24, 0);
    } else {
        LFS(2, R(3) + 1472);
        LFS(1, R(3) + 1364);
        LFS(0, R(3) + 1372);
        FS(1, F(1) + F(2));
        FS(0, F(0) + F(2));
        STFS(sp + 36, 1);
        STFS(sp + 28, 0);
    }
    LFS(0, sp + 36);
    R(4) = sp + 16;
    LFS(1, sp + 32);
    R(5) = sp + 8;
    LFS(2, sp + 28);
    R(6) = 0;
    LFS(3, sp + 24);
    R(3) = R(3) + 1500;
    STFS(sp + 16, 1);
    STFS(sp + 20, 0);
    STFS(sp + 8, 3);
    STFS(sp + 12, 2);
    BL(0x80A78420u, hle_fn_8007FCC0);
    R(3) = R(31) + 1500;
    BL(0x80A78428u, hle_calc__9dBg_ctr_cFv);
}

/* 0x80A78440: create (vtable + 0x8) */
static void op_create(GM_CTX) {
    I2_FN(0x80A78440u);
    gptr sp = gm_frame_sp;
    NV_R(31, OP_RO_3638);
    NV_R(30, R(3));
    LFS(0, OP_RO_3640);
    R(0) = gm_u32(R(3) + 4);
    STFS(R(3) + AC_POS_Z, 0);
    R(3) = R(3) + 1380;
    R(4) = rotl32(R(0), 20) & 0xFu;
    R(5) = rotl32(R(0), 8) & 0x3u;
    R(6) = rotl32(R(0), 16) & 0xFu;
    R(7) = rotl32(R(0), 12) & 0xFu;
    R(8) = rotl32(R(0), 24) & 0x3u;
    BL(0x80A7849Cu, hle_fn_800D77D0);
    R(0) = gm_u32(R(30) + 4);
    R(3) = R(0) & 0xFu;
    R(0) = R(3) + 1;
    gm_set_u8(R(30) + 19500, R(0));
    R(0) = R(0) & 0xFFu;
    R(0) = (uint32_t)(int8_t)R(0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if (CR_BIT(ctx, 0)) {
        R(0) = 2;
        gm_set_u8(R(30) + 19500, R(0));
    }
    R(0) = gm_u32(R(30) + 4);
    R(3) = rotl32(R(0), 28) & 0xFu;
    R(0) = R(3) + 1;
    gm_set_u8(R(30) + 19501, R(0));
    R(0) = R(0) & 0xFFu;
    R(0) = (uint32_t)(int8_t)R(0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if (CR_BIT(ctx, 0)) {
        R(0) = 2;
        gm_set_u8(R(30) + 19501, R(0));
    }
    R(5) = gm_u8(R(30) + 19500);
    R(4) = 0x43300000u;
    R(0) = gm_u8(R(30) + 19501);
    R(3) = R(30);
    R(5) = (uint32_t)(int8_t)R(5);
    gm_set_u32(sp + 8, R(4));
    R(5) = R(5) ^ 0x80000000u;
    R(0) = (uint32_t)(int8_t)R(0);
    gm_set_u32(sp + 12, R(5));
    R(0) = R(0) ^ 0x80000000u;
    { uint32_t ea_ = OP_RO_3658; FU(3) = ld64(base, ea_); }
    { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
    gm_set_u32(sp + 20, R(0));
    FS(1, F(0) - F(3));
    LFS(2, OP_RO_3644);
    gm_set_u32(sp + 16, R(4));
    { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
    FS(31, F(2) * F(1));
    FS(0, F(0) - F(3));
    FU(1) = FU(31);
    FS(30, F(2) * F(0));
    FU(2) = FU(30);
    BL(0x80A78548u, hle_fn_3_D5390);
    R(3) = R(30);
    BL(0x80A78550u, hle_fn_3_D53B0);
    R(12) = gm_u32(R(30) + FB_VTABLE);
    FU(1) = FU(31);
    FU(2) = FU(30);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 640);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A7856Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    FU(1) = FU(31);
    R(3) = R(30);
    FU(2) = FU(30);
    BL(0x80A7857Cu, hle_fn_3_D5480);
    LFS(0, OP_RO_3650);
    R(5) = 0x80B00000u;
    LFS(2, OP_RO_3648);
    R(3) = R(30);
    LFS(1, OP_RO_364C);
    STFS(R(30) + 800, 2);
    STFS(R(30) + 804, 1);
    STFS(R(30) + 792, 0);
    STFS(R(30) + 796, 0);
    { uint32_t ea_ = OP_DATA_EF0C; R(4) = gm_u32(ea_); R(5) = ea_; }
    R(0) = gm_u32(R(5) + 4);
    gm_set_u32(R(30) + 1748, R(0));
    gm_set_u32(R(30) + 1744, R(4));
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(30) + 1752, R(0));
    R(12) = gm_u32(R(30) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 656);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A785C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + FB_VTABLE);
    NV_R(29, R(3));
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 652);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A785E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u8(R(30) + 19500);
    R(6) = R(3) & 0xFFFFu;
    R(5) = gm_u8(R(30) + 19501);
    R(7) = R(29);
    LFS(1, OP_RO_3638);
    R(3) = R(30) + 1756;
    R(4) = (uint32_t)(int8_t)R(4);
    R(5) = (uint32_t)(int8_t)R(5);
    BL(0x80A78604u, fn_800BFC60);
    R(3) = 1;
}

/* 0x80A78640: vf280 (vtable + 0x280) (past dEn_c's slots: the class's own) */
static void op_vf280(GM_CTX) {
}

/* 0x80A78650: vf28C (vtable + 0x28C) (past dEn_c's slots: the class's own) */
static void op_vf28C(GM_CTX) {
    R(3) = 0;
}

/* 0x80A78660: vf290 (vtable + 0x290) (past dEn_c's slots: the class's own) */
static void op_vf290(GM_CTX) {
    R(3) = 0;
}

/* 0x80A78670: execute (vtable + 0x20) */
static void op_execute(GM_CTX) {
    I2_FN(0x80A78670u);
    int skip_80A786FC = 0;
    int skip_80A78704 = 0;
    int skip_80A78714 = 0;
    R(4) = 0;
    NV_R(31, R(3));
    BL(0x80A7868Cu, hle_checkZoneBoundaries__13dStageActor_cFUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 1376);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) skip_80A78714 = 1;
        if (!skip_80A78714) {
            R(0) = gm_u32(R(31) + 4);
            R(0) = rotl32(R(0), 4) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) skip_80A786FC = 1;
            if (!skip_80A786FC) {
                R(3) = 0x80430000u;
                R(4) = gm_u32(R(31) + 856);
                R(3) = gm_u32(D_8042A078);
                R(5) = gm_u32(R(31) + 860);
                R(0) = gm_u32(R(3) + 0);
                R(3) = gm_u32(R(3) + 4);
                R(0) = R(4) &R(0);
                R(3) = R(5) &R(3);
                R(0) = R(3) | R(0);
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) skip_80A786FC = 1;
                if (!skip_80A786FC) {
                    R(12) = gm_u32(R(31) + FB_VTABLE);
                    R(4) = 0x80B20000u;
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = OP_BSS_9650;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80A786F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    skip_80A78704 = 1;
                }
            }
        }
    }
    if (!skip_80A786FC && !skip_80A78704 && !skip_80A78714) {
        R(3) = 1;
        return;
    }
    if (!skip_80A78704 && !skip_80A78714) {
        R(3) = R(31);
        BL(0x80A78704u, hle_fn_3_D54B0);
    }
    if (!skip_80A78714) {
        R(3) = R(31);
        BL(0x80A7870Cu, hle_fn_3_D5540);
        R(0) = 1;
        gm_set_u32(R(31) + 1376, R(0));
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A78728u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A7873Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = OP_BSS_9650;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A78754u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80A7876Cu, hle_fn_3_D55A0);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 644);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A78780u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = R(31);
    BL(0x80A78788u, hle_fn_3_D5540);
    R(3) = 1;
}

/* 0x80A787A0: vf284 (vtable + 0x284) (past dEn_c's slots: the class's own) */
static void op_vf284(GM_CTX) {
}

/* 0x80A787B0: (by use) referenced from 0x80AFEF14 (a callback); calls fn_800BFD80 */
static void op_callback_87B0(GM_CTX) {
    R(3) = R(3) + 1756;
    fn_800BFD80(ctx, base); return;
}

/* 0x80A787C0: doDelete (vtable + 0x14) */
static void op_doDelete(GM_CTX) {
    I2_FN(0x80A787C0u);
    NV_R(31, R(3));
    R(3) = R(3) + 1500;
    BL(0x80A787DCu, hle_release__9dBg_ctr_cFv);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 648);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A787F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80A78810: vf288 (vtable + 0x288) (past dEn_c's slots: the class's own) */
static void op_vf288(GM_CTX) {
}

/* 0x80A78820: isOutOfView (vtable + 0x60) (dEn_c's slot: isOutOfView) */
static void op_isOutOfView(GM_CTX) {
    I2_FN(0x80A78820u);
    gptr sp = gm_frame_sp;
    R(7) = R(3);
    LFS(0, R(3) + AC_POS_Z);
    LFS(1, R(3) + AC_POS_Y);
    LFS(2, R(3) + AC_POS_X);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    R(0) = gm_u8(R(3) + 1497);
    LFS(0, R(3) + 1472);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        FS(0, F(2) + F(0));
        STFS(sp + 8, 0);
    } else {
        FS(0, F(1) + F(0));
        STFS(sp + 12, 0);
    }
    R(6) = 0x80B20000u;
    R(0) = gm_u8(OP_BSS_96C0);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80AD0000u;
        R(3) = 0x80AD0000u;
        R(5) = 0x80B20000u;
        LFS(1, OP_RO_3660);
        R(4) = OP_BSS_96C8;
        LFS(0, OP_RO_3664);
        R(0) = 1;
        STFS(OP_BSS_96C8, 1);
        STFS(OP_BSS_96CC, 1);
        STFS(OP_BSS_96D0, 0);
        STFS(OP_BSS_96D4, 0);
        gm_set_u8(OP_BSS_96C0, R(0));
    }
    R(5) = 0x80B20000u;
    R(6) = gm_u8(R(7) + 841);
    R(3) = sp + 8;
    R(4) = R(7) + 1728;
    R(5) = OP_BSS_96C8;
    BL(0x80A788C4u, screenCullCheck__8dActor_cFRC7mVec3_cRC11sRangeDataF11sRangeDataFUc_800B56E0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x80A788F0: initializeState_Still (daEnOP_c::StateID_Still) */
static void op_initializeState_Still(GM_CTX) {
}

/* 0x80A78900: finalizeState_Still (daEnOP_c::StateID_Still) */
static void op_finalizeState_Still(GM_CTX) {
}

/* 0x80A78910: executeState_Still (daEnOP_c::StateID_Still) */
static void op_executeState_Still(GM_CTX) {
}

/* 0x80A78920: initializeState_Vanish (daEnOP_c::StateID_Vanish) */
static void op_initializeState_Vanish(GM_CTX) {
    I2_FN(0x80A78920u);
    R(5) = 0x80B00000u;
    NV_R(31, R(3));
    { uint32_t ea_ = OP_DATA_EF18; R(4) = gm_u32(ea_); R(5) = ea_; }
    R(0) = gm_u32(R(5) + 4);
    gm_set_u32(R(3) + 1748, R(0));
    gm_set_u32(R(3) + 1744, R(4));
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(3) + 1752, R(0));
    R(3) = R(3) + 1500;
    BL(0x80A78958u, hle_release__9dBg_ctr_cFv);
    R(12) = gm_u32(R(31) + FB_VTABLE);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 648);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A7896Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A78980: (by use) referenced from 0x80AFEF20 (a callback); no calls */
static void op_callback_8980(GM_CTX) {
}

/* 0x80A78990: finalizeState_Vanish (daEnOP_c::StateID_Vanish) */
static void op_finalizeState_Vanish(GM_CTX) {
    R(5) = 0x80B00000u;
    { uint32_t ea_ = OP_DATA_EF24; R(4) = gm_u32(ea_); R(5) = ea_; }
    R(0) = gm_u32(R(5) + 4);
    gm_set_u32(R(3) + 1748, R(0));
    gm_set_u32(R(3) + 1744, R(4));
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(3) + 1752, R(0));
}

/* 0x80A789B0: executeState_Vanish (daEnOP_c::StateID_Vanish) */
static void op_executeState_Vanish(GM_CTX) {
    I2_FN(0x80A789B0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80430000u;
    NV_R(31, R(3));
    R(4) = gm_u32(D_8042A078);
    R(5) = gm_u32(R(3) + 856);
    R(0) = gm_u32(R(4) + 0);
    R(6) = gm_u32(R(3) + 860);
    R(4) = gm_u32(R(4) + 4);
    R(0) = R(5) &R(0);
    R(4) = R(6) &R(4);
    R(0) = R(4) | R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A789F0u, hle_fn_3_D53B0);
        R(3) = gm_u8(R(31) + 19500);
        R(5) = 0x43300000u;
        R(0) = gm_u8(R(31) + 19501);
        R(6) = 0x80AD0000u;
        R(4) = (uint32_t)(int8_t)R(3);
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(4) = R(4) ^ 0x80000000u;
        gm_set_u32(sp + 12, R(4));
        R(0) = (uint32_t)(int8_t)R(0);
        { uint32_t ea_ = OP_RO_3658; FU(3) = ld64(base, ea_); }
        gm_set_u32(sp + 8, R(5));
        R(0) = R(0) ^ 0x80000000u;
        R(4) = 0x80AD0000u;
        R(12) = gm_u32(R(12) + 640);
        { uint32_t ea_ = sp + 8; FU(0) = ld64(base, ea_); }
        R(3) = R(31);
        gm_set_u32(sp + 20, R(0));
        FS(1, F(0) - F(3));
        LFS(2, OP_RO_3644);
        gm_set_u32(sp + 16, R(5));
        { uint32_t ea_ = sp + 16; FU(0) = ld64(base, ea_); }
        FS(1, F(2) * F(1));
        FS(0, F(0) - F(3));
        FS(2, F(2) * F(0));
        ctx->ctr = R(12);
        { ctx->lr = 0x80A78A58u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u32(R(31) + 4);
        R(0) = rotl32(R(3), 20) & 0xFu;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(31) + FB_VTABLE);
            R(4) = 0x80B20000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = OP_BSS_9610;
            ctx->ctr = R(12);
            { ctx->lr = 0x80A78A80u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(0) = rotl32(R(3), 5) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(31) + 1380;
                BL(0x80A78A94u, fn_800D7980);
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(4) = 0x80B20000u;
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = OP_BSS_9690;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A78AB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                R(3) = R(31) + 1380;
                BL(0x80A78ABCu, hle_fn_800D79B0);
                R(12) = gm_u32(R(31) + FB_VTABLE);
                R(4) = 0x80B20000u;
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 212);
                R(4) = OP_BSS_9690;
                ctx->ctr = R(12);
                { ctx->lr = 0x80A78AD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x80A78AF0: initializeState_MoveNormal (daEnOP_c::StateID_MoveNormal) */
static void op_initializeState_MoveNormal(GM_CTX) {
}

/* 0x80A78B00: finalizeState_MoveNormal (daEnOP_c::StateID_MoveNormal) */
static void op_finalizeState_MoveNormal(GM_CTX) {
}

/* 0x80A78B10: executeState_MoveNormal (daEnOP_c::StateID_MoveNormal) */
static void op_executeState_MoveNormal(GM_CTX) {
    R(0) = gm_u32(R(3) + 4);
    R(0) = rotl32(R(0), 3) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80430000u;
        R(5) = gm_u32(R(3) + 856);
        R(4) = gm_u32(D_8042A078);
        R(6) = gm_u32(R(3) + 860);
        R(0) = gm_u32(R(4) + 0);
        R(4) = gm_u32(R(4) + 4);
        R(0) = R(5) &R(0);
        R(4) = R(6) &R(4);
        R(0) = R(4) | R(0);
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) return;
    }
    R(3) = R(3) + 1380;
    hle_fn_800D7820(ctx, base); return;
}

/* 0x80A78B4C: (by use) no calls */
static void op_f8B4C(GM_CTX) {
}

/* 0x80A78B50: dtor (vtable + 0x48) */
static void op_dtor(GM_CTX) {
    I2_FN(0x80A78B50u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(31) = a_ + 0x6DCu; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80A70000u;
            R(3) = R(31) + 28;
            R(4) = D_80A77EA0;
            R(5) = 8848;
            R(6) = 2;
            BL(0x80A78B98u, __destroy_arr_802DCA98);
            R(3) = R(31);
            R(4) = -1;
            BL(0x80A78BA4u, __dt__16dHeapAllocator_cFv_80069060);
        }
        R(3) = R(29) + 1500;
        R(4) = -1;
        BL(0x80A78BB0u, hle___dt__9dBg_ctr_cFv);
        { uint32_t a_ = R(29); R(0) = a_ + 0x564u; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                if (!CR_BIT(ctx, 2)) {
                    { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                    CR0(ctx, R(3));
                    if (!CR_BIT(ctx, 2)) {
                        R(4) = 0;
                        BL(0x80A78BD0u, hle___dt__15dStateMgrBase_cFv);
                    }
                }
            }
        }
        R(3) = R(29) + 1348;
        R(4) = -1;
        BL(0x80A78BDCu, hle_fn_8016A340);
        R(3) = R(29) + 1316;
        R(4) = -1;
        BL(0x80A78BE8u, __dt__16dHeapAllocator_cFv_80069060);
        R(3) = R(29);
        R(4) = 0;
        BL(0x80A78BF4u, hle___dt__5dEn_cFv);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80A78C04u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80A78C30: draw (vtable + 0x2C) */
static void op_draw(GM_CTX) {
    I2_FN(0x80A78C30u);
    R(12) = R(3) + 1744;
    BL(0x80A78C44u, __ptmf_scall_802DCBFC);
    R(0) = R(0) | 0x0u;
    R(3) = 1;
}

/* 0x80A78C60: the unit's static init: its StateIDs built and registered for destruction (by use) - (gm_en_enemies.c, op_static_init_78c60: static initialiser of daEnOP_c: its state objects Still 0x80B19610, Vanish 0x80B19650, MoveNormal 0x80B19690, each named (0x80AFF348..) and registered for destruction) */
static void op_staticInit(GM_CTX) {
    I2_FN(0x80A78C60u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80B00000u);
    NV_R(28, 0x80B20000u);
    NV_R(29, OP_PROFILE);
    R(3) = OP_PTMF;
    NV_R(27, gm_u32(OP_PTMF));
    R(6) = OP_PTMF + 12;
    R(5) = OP_PTMF + 24;
    R(12) = gm_u32(OP_PTMF + 4);
    NV_R(28, OP_BSS_9600);
    R(11) = gm_u32(OP_PTMF + 8);
    R(4) = OP_STR_STILL;
    R(10) = gm_u32(OP_PTMF + 12);
    R(3) = OP_BSS_9610;
    R(9) = gm_u32(OP_PTMF + 16);
    R(8) = gm_u32(OP_PTMF + 20);
    R(7) = gm_u32(OP_PTMF + 24);
    R(6) = gm_u32(OP_PTMF + 28);
    R(0) = gm_u32(OP_PTMF + 32);
    gm_set_u32(sp + 80, R(27));
    gm_set_u32(sp + 84, R(12));
    gm_set_u32(sp + 88, R(11));
    gm_set_u32(sp + 92, R(10));
    gm_set_u32(sp + 96, R(9));
    gm_set_u32(sp + 100, R(8));
    gm_set_u32(sp + 104, R(7));
    gm_set_u32(sp + 108, R(6));
    gm_set_u32(sp + 112, R(0));
    BL(0x80A78CE4u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80B00000u);
    R(3) = OP_BSS_9610;
    NV_R(27, gm_u32(sp + 104));
    NV_R(30, OP_DATA_F39C);
    R(12) = gm_u32(sp + 108);
    NV_R(31, 0x80A80000u);
    R(11) = gm_u32(sp + 112);
    R(4) = D_80A78EE0;
    R(10) = gm_u32(sp + 92);
    R(5) = OP_BSS_9600;
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(OP_BSS_9610, R(30));
    gm_set_u32(OP_BSS_961C, R(27));
    gm_set_u32(OP_BSS_9620, R(12));
    gm_set_u32(OP_BSS_9624, R(11));
    gm_set_u32(OP_BSS_9628, R(10));
    gm_set_u32(OP_BSS_962C, R(9));
    gm_set_u32(OP_BSS_9630, R(8));
    gm_set_u32(OP_BSS_9634, R(7));
    gm_set_u32(OP_BSS_9638, R(6));
    gm_set_u32(OP_BSS_963C, R(0));
    BL(0x80A78D4Cu, __register_global_object_809A2E40);
    R(3) = OP_PTMF + 36;
    R(6) = OP_PTMF + 48;
    R(5) = OP_PTMF + 60;
    NV_R(27, gm_u32(OP_PTMF + 36));
    R(12) = gm_u32(OP_PTMF + 40);
    R(4) = OP_STR_VANISH;
    R(11) = gm_u32(OP_PTMF + 44);
    R(3) = OP_BSS_9650;
    R(10) = gm_u32(OP_PTMF + 48);
    R(9) = gm_u32(OP_PTMF + 52);
    R(8) = gm_u32(OP_PTMF + 56);
    R(7) = gm_u32(OP_PTMF + 60);
    R(6) = gm_u32(OP_PTMF + 64);
    R(0) = gm_u32(OP_PTMF + 68);
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(12));
    gm_set_u32(sp + 52, R(11));
    gm_set_u32(sp + 56, R(10));
    gm_set_u32(sp + 60, R(9));
    gm_set_u32(sp + 64, R(8));
    gm_set_u32(sp + 68, R(7));
    gm_set_u32(sp + 72, R(6));
    gm_set_u32(sp + 76, R(0));
    BL(0x80A78DACu, hle___ct__12dStateBase_cFPCc);
    R(3) = OP_BSS_9650;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = D_80A78EE0;
    R(11) = gm_u32(sp + 76);
    R(5) = OP_BSS_9640;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(OP_BSS_9650, R(30));
    gm_set_u32(OP_BSS_965C, R(27));
    gm_set_u32(OP_BSS_9660, R(12));
    gm_set_u32(OP_BSS_9664, R(11));
    gm_set_u32(OP_BSS_9668, R(10));
    gm_set_u32(OP_BSS_966C, R(9));
    gm_set_u32(OP_BSS_9670, R(8));
    gm_set_u32(OP_BSS_9674, R(7));
    gm_set_u32(OP_BSS_9678, R(6));
    gm_set_u32(OP_BSS_967C, R(0));
    BL(0x80A78E08u, __register_global_object_809A2E40);
    R(3) = OP_PTMF + 72;
    R(6) = OP_PTMF + 84;
    R(5) = OP_PTMF + 96;
    NV_R(27, gm_u32(OP_PTMF + 72));
    R(12) = gm_u32(OP_PTMF + 76);
    R(4) = OP_STR_MOVENORMAL;
    R(11) = gm_u32(OP_PTMF + 80);
    R(3) = OP_BSS_9690;
    R(10) = gm_u32(OP_PTMF + 84);
    R(9) = gm_u32(OP_PTMF + 88);
    R(8) = gm_u32(OP_PTMF + 92);
    R(7) = gm_u32(OP_PTMF + 96);
    R(6) = gm_u32(OP_PTMF + 100);
    R(0) = gm_u32(OP_PTMF + 104);
    gm_set_u32(sp + 8, R(27));
    gm_set_u32(sp + 12, R(12));
    gm_set_u32(sp + 16, R(11));
    gm_set_u32(sp + 20, R(10));
    gm_set_u32(sp + 24, R(9));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(7));
    gm_set_u32(sp + 36, R(6));
    gm_set_u32(sp + 40, R(0));
    BL(0x80A78E68u, hle___ct__12dStateBase_cFPCc);
    R(3) = OP_BSS_9690;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = D_80A78EE0;
    R(10) = gm_u32(sp + 20);
    R(5) = OP_BSS_9680;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(OP_BSS_9690, R(30));
    gm_set_u32(OP_BSS_969C, R(29));
    gm_set_u32(OP_BSS_96A0, R(12));
    gm_set_u32(OP_BSS_96A4, R(11));
    gm_set_u32(OP_BSS_96A8, R(10));
    gm_set_u32(OP_BSS_96AC, R(9));
    gm_set_u32(OP_BSS_96B0, R(8));
    gm_set_u32(OP_BSS_96B4, R(7));
    gm_set_u32(OP_BSS_96B8, R(6));
    gm_set_u32(OP_BSS_96BC, R(0));
    BL(0x80A78EC4u, __register_global_object_809A2E40);
    R(11) = sp + 144;
}

/* ================================================================== daEnObjPolNeedle*_c (six, one per needle profile) (opn, linked 0x80A79060-0x80A7AB7F) */

/* 0x80A79060: the profile's build (EN_OBJ_POL_NEEDLE_L): new daEnObjPolNeedleL_c, its constructor inlined */
static void opn_build(GM_CTX) {
    I2_FN(0x80A79060u);
    R(3) = 19776;
    BL(0x80A79080u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A79090u, hle___ct__5dEn_cFv);
        R(4) = 0x80B00000u;
        R(3) = R(30) + 1316;
        R(4) = OP_VTABLE;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80A790A4u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80A790B4u, hle_fn_8016A2F0);
        gm_set_u32(R(30) + 1376, R(31));
        R(4) = OPN_DATA_A298;
        R(3) = 0x80B00000u;
        gm_set_u32(R(30) + 1380, R(4));
        NV_R(29, R(30) + 1380);
        R(3) = OPN_DATA_9B28;
        R(6) = 0x80B00000u;
        gm_set_u32(R(30) + 1384, R(3));
        R(6) = OPN_DATA_A2C8;
        R(3) = 0x80B00000u;
        R(4) = R(29) + 4;
        gm_set_u32(R(30) + 1388, R(6));
        R(3) = OPN_DATA_A2E0;
        R(6) = 0x80370000u;
        R(5) = R(29) + 8;
        gm_set_u32(R(30) + 1392, R(3));
        R(3) = R(29) + 24;
        R(6) = D_80377A04;
        gm_set_u32(R(29) + 16, R(29));
        gm_set_u32(R(30) + 1400, R(31));
        BL(0x80A7910Cu, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
        R(4) = 0x80B00000u;
        R(3) = R(30) + 1500;
        R(4) = OPN_DATA_A268;
        gm_set_u32(R(29) + 0, R(4));
        BL(0x80A79120u, hle___ct__9dBg_ctr_cFv);
        NV_R(31, R(30) + 1756);
        R(3) = R(31);
        BL(0x80A7912Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(4) = 0x80A70000u;
        R(5) = 0x80A70000u;
        R(3) = R(31) + 28;
        R(6) = 8848;
        R(4) = D_80A77D30;
        R(5) = D_80A77EA0;
        R(7) = 2;
        BL(0x80A7914Cu, __construct_array_802DC9A0);
        R(4) = 0x80B00000u;
        R(3) = R(30) + 19504;
        R(4) = OPN_VTABLE;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80A79160u, hle___ct__13ActivePhysicsFv);
        R(3) = R(30) + 19668;
        BL(0x80A79168u, __ct__18StandOnTopColliderFv_800DB130);
    }
    R(3) = R(30);
}

/* 0x80A79190: the profile's build (EN_OBJ_POL_NEEDLE_R): new daEnObjPolNeedleR_c, its constructor inlined */
static void opn_buildR(GM_CTX) {
    I2_FN(0x80A79190u);
    R(3) = 19776;
    BL(0x80A791B0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A791C0u, hle___ct__5dEn_cFv);
        R(4) = 0x80B00000u;
        R(3) = R(30) + 1316;
        R(4) = OP_VTABLE;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80A791D4u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80A791E4u, hle_fn_8016A2F0);
        gm_set_u32(R(30) + 1376, R(31));
        R(4) = OPN_DATA_A298;
        R(3) = 0x80B00000u;
        gm_set_u32(R(30) + 1380, R(4));
        NV_R(29, R(30) + 1380);
        R(3) = OPN_DATA_9B28;
        R(6) = 0x80B00000u;
        gm_set_u32(R(30) + 1384, R(3));
        R(6) = OPN_DATA_A2C8;
        R(3) = 0x80B00000u;
        R(4) = R(29) + 4;
        gm_set_u32(R(30) + 1388, R(6));
        R(3) = OPN_DATA_A2E0;
        R(6) = 0x80370000u;
        R(5) = R(29) + 8;
        gm_set_u32(R(30) + 1392, R(3));
        R(3) = R(29) + 24;
        R(6) = D_80377A04;
        gm_set_u32(R(29) + 16, R(29));
        gm_set_u32(R(30) + 1400, R(31));
        BL(0x80A7923Cu, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
        R(4) = 0x80B00000u;
        R(3) = R(30) + 1500;
        R(4) = OPN_DATA_A268;
        gm_set_u32(R(29) + 0, R(4));
        BL(0x80A79250u, hle___ct__9dBg_ctr_cFv);
        NV_R(31, R(30) + 1756);
        R(3) = R(31);
        BL(0x80A7925Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(4) = 0x80A70000u;
        R(5) = 0x80A70000u;
        R(3) = R(31) + 28;
        R(6) = 8848;
        R(4) = D_80A77D30;
        R(5) = D_80A77EA0;
        R(7) = 2;
        BL(0x80A7927Cu, __construct_array_802DC9A0);
        R(4) = 0x80B00000u;
        R(3) = R(30) + 19504;
        R(4) = OPN_VTABLE_R;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80A79290u, hle___ct__13ActivePhysicsFv);
        R(3) = R(30) + 19668;
        BL(0x80A79298u, __ct__18StandOnTopColliderFv_800DB130);
    }
    R(3) = R(30);
}

/* 0x80A792C0: the profile's build (EN_OBJ_POL_NEEDLE_LR): new daEnObjPolNeedleLr_c, its constructor inlined */
static void opn_buildLR(GM_CTX) {
    I2_FN(0x80A792C0u);
    R(3) = 20040;
    BL(0x80A792E0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A792F0u, hle___ct__5dEn_cFv);
        R(4) = 0x80B00000u;
        R(3) = R(30) + 1316;
        R(4) = OP_VTABLE;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80A79304u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80A79314u, hle_fn_8016A2F0);
        gm_set_u32(R(30) + 1376, R(31));
        R(4) = OPN_DATA_A298;
        R(3) = 0x80B00000u;
        gm_set_u32(R(30) + 1380, R(4));
        NV_R(29, R(30) + 1380);
        R(3) = OPN_DATA_9B28;
        R(6) = 0x80B00000u;
        gm_set_u32(R(30) + 1384, R(3));
        R(6) = OPN_DATA_A2C8;
        R(3) = 0x80B00000u;
        R(4) = R(29) + 4;
        gm_set_u32(R(30) + 1388, R(6));
        R(3) = OPN_DATA_A2E0;
        R(6) = 0x80370000u;
        R(5) = R(29) + 8;
        gm_set_u32(R(30) + 1392, R(3));
        R(3) = R(29) + 24;
        R(6) = D_80377A04;
        gm_set_u32(R(29) + 16, R(29));
        gm_set_u32(R(30) + 1400, R(31));
        BL(0x80A7936Cu, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
        R(4) = 0x80B00000u;
        R(3) = R(30) + 1500;
        R(4) = OPN_DATA_A268;
        gm_set_u32(R(29) + 0, R(4));
        BL(0x80A79380u, hle___ct__9dBg_ctr_cFv);
        NV_R(31, R(30) + 1756);
        R(3) = R(31);
        BL(0x80A7938Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(4) = 0x80A70000u;
        R(5) = 0x80A70000u;
        R(3) = R(31) + 28;
        R(6) = 8848;
        R(4) = D_80A77D30;
        R(5) = D_80A77EA0;
        R(7) = 2;
        BL(0x80A793ACu, __construct_array_802DC9A0);
        R(3) = 0x80B00000u;
        R(4) = 0x80090000u;
        R(3) = OPN_VTABLE_LR;
        R(5) = 0x80090000u;
        gm_set_u32(R(30) + FB_VTABLE, R(3));
        R(3) = R(30) + 19504;
        R(4) = D_8008C200;
        R(5) = D_8008C260;
        R(6) = 164;
        R(7) = 2;
        BL(0x80A793D8u, __construct_array_802DC9A0);
        R(4) = 0x800E0000u;
        R(5) = 0x809B0000u;
        R(3) = R(30) + 19832;
        R(6) = 96;
        R(4) = D_800DB130;
        R(5) = D_809AB1B0;
        R(7) = 2;
        BL(0x80A793F8u, __construct_array_802DC9A0);
        R(4) = 0x809D0000u;
        R(5) = 0x809A0000u;
        R(3) = R(30) + 20024;
        R(6) = 8;
        R(4) = D_809D2910;
        R(5) = D_809A2F20;
        R(7) = 2;
        BL(0x80A79418u, __construct_array_802DC9A0);
    }
    R(3) = R(30);
}

/* 0x80A79440: the profile's build (EN_OBJ_POL_NEEDLE_U): new daEnObjPolNeedleU_c, its constructor inlined */
static void opn_buildU(GM_CTX) {
    I2_FN(0x80A79440u);
    R(3) = 19680;
    BL(0x80A79460u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A79470u, hle___ct__5dEn_cFv);
        R(4) = 0x80B00000u;
        R(3) = R(30) + 1316;
        R(4) = OP_VTABLE;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80A79484u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80A79494u, hle_fn_8016A2F0);
        gm_set_u32(R(30) + 1376, R(31));
        R(4) = OPN_DATA_A298;
        R(3) = 0x80B00000u;
        gm_set_u32(R(30) + 1380, R(4));
        NV_R(29, R(30) + 1380);
        R(3) = OPN_DATA_9B28;
        R(6) = 0x80B00000u;
        gm_set_u32(R(30) + 1384, R(3));
        R(6) = OPN_DATA_A2C8;
        R(3) = 0x80B00000u;
        R(4) = R(29) + 4;
        gm_set_u32(R(30) + 1388, R(6));
        R(3) = OPN_DATA_A2E0;
        R(6) = 0x80370000u;
        R(5) = R(29) + 8;
        gm_set_u32(R(30) + 1392, R(3));
        R(3) = R(29) + 24;
        R(6) = D_80377A04;
        gm_set_u32(R(29) + 16, R(29));
        gm_set_u32(R(30) + 1400, R(31));
        BL(0x80A794ECu, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
        R(4) = 0x80B00000u;
        R(3) = R(30) + 1500;
        R(4) = OPN_DATA_A268;
        gm_set_u32(R(29) + 0, R(4));
        BL(0x80A79500u, hle___ct__9dBg_ctr_cFv);
        NV_R(31, R(30) + 1756);
        R(3) = R(31);
        BL(0x80A7950Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(4) = 0x80A70000u;
        R(5) = 0x80A70000u;
        R(3) = R(31) + 28;
        R(6) = 8848;
        R(4) = D_80A77D30;
        R(5) = D_80A77EA0;
        R(7) = 2;
        BL(0x80A7952Cu, __construct_array_802DC9A0);
        R(4) = 0x80B00000u;
        R(3) = R(30) + 19504;
        R(4) = OPN_VTABLE_U;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80A79540u, hle___ct__13ActivePhysicsFv);
    }
    R(3) = R(30);
}

/* 0x80A79560: the profile's build (EN_OBJ_POL_NEEDLE_D): new daEnObjPolNeedleD_c, its constructor inlined */
static void opn_buildD(GM_CTX) {
    I2_FN(0x80A79560u);
    R(3) = 19680;
    BL(0x80A79580u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A79590u, hle___ct__5dEn_cFv);
        R(4) = 0x80B00000u;
        R(3) = R(30) + 1316;
        R(4) = OP_VTABLE;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80A795A4u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80A795B4u, hle_fn_8016A2F0);
        gm_set_u32(R(30) + 1376, R(31));
        R(4) = OPN_DATA_A298;
        R(3) = 0x80B00000u;
        gm_set_u32(R(30) + 1380, R(4));
        NV_R(29, R(30) + 1380);
        R(3) = OPN_DATA_9B28;
        R(6) = 0x80B00000u;
        gm_set_u32(R(30) + 1384, R(3));
        R(6) = OPN_DATA_A2C8;
        R(3) = 0x80B00000u;
        R(4) = R(29) + 4;
        gm_set_u32(R(30) + 1388, R(6));
        R(3) = OPN_DATA_A2E0;
        R(6) = 0x80370000u;
        R(5) = R(29) + 8;
        gm_set_u32(R(30) + 1392, R(3));
        R(3) = R(29) + 24;
        R(6) = D_80377A04;
        gm_set_u32(R(29) + 16, R(29));
        gm_set_u32(R(30) + 1400, R(31));
        BL(0x80A7960Cu, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
        R(4) = 0x80B00000u;
        R(3) = R(30) + 1500;
        R(4) = OPN_DATA_A268;
        gm_set_u32(R(29) + 0, R(4));
        BL(0x80A79620u, hle___ct__9dBg_ctr_cFv);
        NV_R(31, R(30) + 1756);
        R(3) = R(31);
        BL(0x80A7962Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(4) = 0x80A70000u;
        R(5) = 0x80A70000u;
        R(3) = R(31) + 28;
        R(6) = 8848;
        R(4) = D_80A77D30;
        R(5) = D_80A77EA0;
        R(7) = 2;
        BL(0x80A7964Cu, __construct_array_802DC9A0);
        R(4) = 0x80B00000u;
        R(3) = R(30) + 19504;
        R(4) = OPN_VTABLE_D;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80A79660u, hle___ct__13ActivePhysicsFv);
    }
    R(3) = R(30);
}

/* 0x80A79680: the profile's build (EN_OBJ_POL_NEEDLE_UD): new daEnObjPolNeedleUd_c, its constructor inlined */
static void opn_buildUD(GM_CTX) {
    I2_FN(0x80A79680u);
    R(3) = 19848;
    BL(0x80A796A0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        BL(0x80A796B0u, hle___ct__5dEn_cFv);
        R(4) = 0x80B00000u;
        R(3) = R(30) + 1316;
        R(4) = OP_VTABLE;
        gm_set_u32(R(30) + FB_VTABLE, R(4));
        BL(0x80A796C4u, __ct__16dHeapAllocator_cFv_80069020);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1344, R(31));
        R(3) = R(30) + 1348;
        BL(0x80A796D4u, hle_fn_8016A2F0);
        gm_set_u32(R(30) + 1376, R(31));
        R(4) = OPN_DATA_A298;
        R(3) = 0x80B00000u;
        gm_set_u32(R(30) + 1380, R(4));
        NV_R(29, R(30) + 1380);
        R(3) = OPN_DATA_9B28;
        R(6) = 0x80B00000u;
        gm_set_u32(R(30) + 1384, R(3));
        R(6) = OPN_DATA_A2C8;
        R(3) = 0x80B00000u;
        R(4) = R(29) + 4;
        gm_set_u32(R(30) + 1388, R(6));
        R(3) = OPN_DATA_A2E0;
        R(6) = 0x80370000u;
        R(5) = R(29) + 8;
        gm_set_u32(R(30) + 1392, R(3));
        R(3) = R(29) + 24;
        R(6) = D_80377A04;
        gm_set_u32(R(29) + 16, R(29));
        gm_set_u32(R(30) + 1400, R(31));
        BL(0x80A7972Cu, hle___ct__11dStateMgr_cFP17dStatePointless_cP20dStateExecutorBase_cP12dStateBase_c);
        R(4) = 0x80B00000u;
        R(3) = R(30) + 1500;
        R(4) = OPN_DATA_A268;
        gm_set_u32(R(29) + 0, R(4));
        BL(0x80A79740u, hle___ct__9dBg_ctr_cFv);
        NV_R(31, R(30) + 1756);
        R(3) = R(31);
        BL(0x80A7974Cu, __ct__16dHeapAllocator_cFv_80069020);
        R(4) = 0x80A70000u;
        R(5) = 0x80A70000u;
        R(3) = R(31) + 28;
        R(6) = 8848;
        R(4) = D_80A77D30;
        R(5) = D_80A77EA0;
        R(7) = 2;
        BL(0x80A7976Cu, __construct_array_802DC9A0);
        R(3) = 0x80B00000u;
        R(4) = 0x80090000u;
        R(3) = OPN_VTABLE_UD;
        R(5) = 0x80090000u;
        gm_set_u32(R(30) + FB_VTABLE, R(3));
        R(3) = R(30) + 19504;
        R(4) = D_8008C200;
        R(5) = D_8008C260;
        R(6) = 164;
        R(7) = 2;
        BL(0x80A79798u, __construct_array_802DC9A0);
        R(4) = 0x809D0000u;
        R(5) = 0x809A0000u;
        R(3) = R(30) + 19832;
        R(6) = 8;
        R(4) = D_809D2910;
        R(5) = D_809A2F20;
        R(7) = 2;
        BL(0x80A797B8u, __construct_array_802DC9A0);
    }
    R(3) = R(30);
}

/* 0x80A797E0: vf284 (vtable + 0x284) (past dEn_c's slots: the class's own) */
static void opn_vf284(GM_CTX) {
    I2_FN(0x80A797E0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1497);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 668);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A79810u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 676);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A79824u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(12) = gm_u32(R(3) + FB_VTABLE);
        R(12) = gm_u32(R(12) + 672);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A79838u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + FB_VTABLE);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 680);
        ctx->ctr = R(12);
        { ctx->lr = 0x80A7984Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80A79860: vf2A4 (vtable OPN_VTABLE0 + 0x2A4) (past dEn_c's slots: the class's own) (EN_OBJ_POL_NEEDLE_UD's class) */
static void opn_ud_vf2A4(GM_CTX) {
}

/* 0x80A79870: vf2A8 (vtable OPN_VTABLE0 + 0x2A8) (past dEn_c's slots: the class's own) (EN_OBJ_POL_NEEDLE_UD's class) */
static void opn_ud_vf2A8(GM_CTX) {
}

/* 0x80A79880: create (vtable + 0x8) */
static void opn_create(GM_CTX) {
    I2_FN(0x80A79880u);
    NV_R(31, R(3));
    LFS(31, R(3) + AC_POS_Z);
    BL(0x80A798A4u, hle_fn_3_D5670);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        STFS(R(31) + AC_POS_Z, 31);
        R(3) = 1;
    }
}

/* 0x80A798E0: vf294 (vtable + 0x294) (past dEn_c's slots: the class's own) */
static void opn_vf294(GM_CTX) {
    I2_FN(0x80A798E0u);
    NV_R(31, OPN_RO_3668);
    LFS(0, OPN_RO_3694);
    R(5) = OPN_RO_3668;
    NV_R(30, R(3));
    FS(31, F(0) * F(2));
    R(4) = R(30);
    R(3) = R(3) + 19504;
    BL(0x80A79920u, hle_ActivePhysics_InitWithStruct);
    FU(3) = FU(31) ^ 0x8000000000000000ull;
    LFS(2, OPN_RO_369C);
    LFS(4, OPN_RO_3698);
    R(3) = R(30) + 19504;
    FS(0, F(31) - F(2));
    LFS(1, OPN_RO_36A0);
    FS(2, F(2) + F(3));
    STFS(R(30) + 19532, 4);
    STFS(R(30) + 19536, 2);
    STFS(R(30) + 19540, 1);
    STFS(R(30) + 19544, 0);
    BL(0x80A79950u, hle_ActivePhysics_AddToList);
    FU(0) = FU(31) ^ 0x8000000000000000ull;
    LFS(1, OPN_RO_3698);
    STFS(R(30) + 19764, 1);
    STFS(R(30) + 19768, 0);
}

/* 0x80A79980: vf298 (vtable + 0x298) (past dEn_c's slots: the class's own) */
static void opn_vf298(GM_CTX) {
    I2_FN(0x80A79980u);
    R(4) = 0x80AD0000u;
    R(5) = 0;
    LFS(1, OPN_RO_36A4);
    R(4) = 0x80AD0000u;
    R(6) = 1;
    FU(2) = FU(1);
    LFS(5, OPN_RO_36A8);
    NV_R(31, R(3));
    FU(3) = FU(1);
    R(4) = R(31);
    FU(4) = FU(1);
    R(7) = 0;
    R(3) = R(3) + 19668;
    BL(0x80A799C8u, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    R(3) = R(31) + 19668;
    BL(0x80A799D0u, addToList__13BasicColliderFv_800DAE80);
}

/* 0x80A799F0: vf2A4 (vtable + 0x2A4) (past dEn_c's slots: the class's own) */
static void opn_vf2A4(GM_CTX) {
    I2_FN(0x80A799F0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    LFS(0, OPN_RO_36A4);
    LFS(1, R(3) + 1472);
    STFS(R(3) + 19744, 1);
    STFS(R(3) + 19748, 0);
    { uint32_t ea_ = R(3) + 19668; R(12) = gm_u32(ea_); R(3) = ea_; }
    STFS(sp + 8, 1);
    R(12) = gm_u32(R(12) + 12);
    STFS(sp + 12, 0);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A79A28u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A79A40: vf2A8 (vtable + 0x2A8) (past dEn_c's slots: the class's own) */
static void opn_vf2A8(GM_CTX) {
    I2_FN(0x80A79A40u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    LFS(0, OPN_RO_36A4);
    LFS(1, R(3) + 1472);
    STFS(R(3) + 19744, 0);
    STFS(R(3) + 19748, 1);
    { uint32_t ea_ = R(3) + 19668; R(12) = gm_u32(ea_); R(3) = ea_; }
    STFS(sp + 8, 0);
    R(12) = gm_u32(R(12) + 12);
    STFS(sp + 12, 1);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A79A78u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A79A90: vf294 (vtable OPN_VTABLE4 + 0x294) (past dEn_c's slots: the class's own) (EN_OBJ_POL_NEEDLE_R's class) */
static void opn_r_vf294(GM_CTX) {
    I2_FN(0x80A79A90u);
    FU(30) = FU(1);
    NV_R(31, OPN_RO_3668);
    LFS(0, OPN_RO_3694);
    R(5) = OPN_RO_3668;
    NV_R(30, R(3));
    FS(31, F(0) * F(2));
    R(4) = R(30);
    R(3) = R(3) + 19504;
    BL(0x80A79ADCu, hle_ActivePhysics_InitWithStruct);
    FU(3) = FU(31) ^ 0x8000000000000000ull;
    LFS(2, OPN_RO_369C);
    LFS(4, OPN_RO_36AC);
    R(3) = R(30) + 19504;
    LFS(1, OPN_RO_36A0);
    FS(0, F(31) - F(2));
    FS(4, F(4) + F(30));
    STFS(R(30) + 19540, 1);
    FS(1, F(2) + F(3));
    STFS(R(30) + 19532, 4);
    STFS(R(30) + 19536, 1);
    STFS(R(30) + 19544, 0);
    BL(0x80A79B10u, hle_ActivePhysics_AddToList);
    LFS(1, OPN_RO_36AC);
    FU(0) = FU(31) ^ 0x8000000000000000ull;
    FS(1, F(1) + F(30));
    STFS(R(30) + 19768, 0);
    STFS(R(30) + 19764, 1);
}

/* 0x80A79B50: vf298 (vtable OPN_VTABLE4 + 0x298) (past dEn_c's slots: the class's own) (EN_OBJ_POL_NEEDLE_R's class) */
static void opn_r_vf298(GM_CTX) {
    I2_FN(0x80A79B50u);
    R(4) = 0x80AD0000u;
    R(5) = 0;
    LFS(2, OPN_RO_36A4);
    R(4) = 0x80AD0000u;
    R(6) = 1;
    FU(3) = FU(2);
    LFS(4, OPN_RO_36B0);
    NV_R(31, R(3));
    FU(5) = FU(2);
    R(4) = R(31);
    R(7) = 0;
    R(3) = R(3) + 19668;
    BL(0x80A79B94u, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    R(3) = R(31) + 19668;
    BL(0x80A79B9Cu, addToList__13BasicColliderFv_800DAE80);
}

/* 0x80A79BB0: vf2A4 (vtable OPN_VTABLE4 + 0x2A4) (past dEn_c's slots: the class's own) (EN_OBJ_POL_NEEDLE_R's class) */
static void opn_r_vf2A4(GM_CTX) {
    I2_FN(0x80A79BB0u);
    gptr sp = gm_frame_sp;
    R(7) = 0x80AD0000u;
    R(5) = 0x80AD0000u;
    R(0) = 0x43300000u;
    { uint32_t ea_ = OPN_RO_36B8; FU(3) = ld64(base, ea_); }
    R(4) = gm_u8(R(3) + 19500);
    gm_set_u32(sp + 16, R(0));
    R(6) = (uint32_t)(int8_t)R(4);
    R(4) = 0x80AD0000u;
    R(6) = R(6) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(6));
    LFS(0, OPN_RO_36A4);
    { uint32_t ea_ = sp + 16; FU(2) = ld64(base, ea_); }
    LFS(1, OPN_RO_36B4);
    FS(2, F(2) - F(3));
    LFS(3, R(3) + 1472);
    STFS(R(3) + 19748, 0);
    FS(1, F(1) * F(2));
    STFS(sp + 12, 0);
    FS(0, F(1) + F(3));
    STFS(R(3) + 19744, 0);
    { uint32_t ea_ = R(3) + 19668; R(12) = gm_u32(ea_); R(3) = ea_; }
    STFS(sp + 8, 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A79C20u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A79C30: vf2A8 (vtable OPN_VTABLE4 + 0x2A8) (past dEn_c's slots: the class's own) (EN_OBJ_POL_NEEDLE_R's class) */
static void opn_r_vf2A8(GM_CTX) {
    I2_FN(0x80A79C30u);
    gptr sp = gm_frame_sp;
    R(6) = 0x80AD0000u;
    R(0) = 0x43300000u;
    { uint32_t ea_ = OPN_RO_36B8; FU(2) = ld64(base, ea_); }
    R(4) = gm_u8(R(3) + 19500);
    LFS(3, R(3) + 1472);
    R(5) = (uint32_t)(int8_t)R(4);
    R(4) = 0x80AD0000u;
    R(5) = R(5) ^ 0x80000000u;
    gm_set_u32(sp + 20, R(5));
    LFS(0, OPN_RO_36B4);
    gm_set_u32(sp + 16, R(0));
    { uint32_t ea_ = sp + 16; FU(1) = ld64(base, ea_); }
    STFS(R(3) + 19748, 3);
    FS(1, F(1) - F(2));
    STFS(sp + 12, 3);
    FS(0, F(0) * F(1));
    STFS(R(3) + 19744, 0);
    { uint32_t ea_ = R(3) + 19668; R(12) = gm_u32(ea_); R(3) = ea_; }
    STFS(sp + 8, 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A79C94u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A79CB0: vf294 (vtable OPN_VTABLE3 + 0x294) (past dEn_c's slots: the class's own) (EN_OBJ_POL_NEEDLE_LR's class) */
static void opn_lr_vf294(GM_CTX) {
    I2_FN(0x80A79CB0u);
    FU(31) = FU(1);
    NV_R(31, OPN_RO_3668);
    LFS(0, OPN_RO_3694);
    R(5) = OPN_RO_3668;
    NV_R(30, R(3));
    FS(30, F(0) * F(2));
    R(4) = R(30);
    R(3) = R(3) + 19504;
    BL(0x80A79CFCu, hle_ActivePhysics_InitWithStruct);
    FU(3) = FU(30) ^ 0x8000000000000000ull;
    LFS(2, OPN_RO_369C);
    LFS(4, OPN_RO_3698);
    R(3) = R(30) + 19504;
    FS(0, F(30) - F(2));
    LFS(1, OPN_RO_36A0);
    FS(2, F(2) + F(3));
    STFS(R(30) + 19532, 4);
    STFS(R(30) + 19536, 2);
    STFS(R(30) + 19540, 1);
    STFS(R(30) + 19544, 0);
    BL(0x80A79D2Cu, hle_ActivePhysics_AddToList);
    FU(0) = FU(30) ^ 0x8000000000000000ull;
    LFS(1, OPN_RO_3698);
    STFS(R(30) + 20024, 1);
    R(4) = R(30);
    R(3) = R(30) + 19668;
    R(5) = OPN_RO_3668;
    STFS(R(30) + 20028, 0);
    BL(0x80A79D4Cu, hle_ActivePhysics_InitWithStruct);
    FU(3) = FU(30) ^ 0x8000000000000000ull;
    LFS(2, OPN_RO_369C);
    LFS(4, OPN_RO_36AC);
    R(3) = R(30) + 19668;
    LFS(1, OPN_RO_36A0);
    FS(0, F(30) - F(2));
    FS(4, F(4) + F(31));
    STFS(R(30) + 19704, 1);
    FS(1, F(2) + F(3));
    STFS(R(30) + 19696, 4);
    STFS(R(30) + 19700, 1);
    STFS(R(30) + 19708, 0);
    BL(0x80A79D80u, hle_ActivePhysics_AddToList);
    LFS(1, OPN_RO_36AC);
    FU(0) = FU(30) ^ 0x8000000000000000ull;
    FS(1, F(1) + F(31));
    STFS(R(30) + 20036, 0);
    STFS(R(30) + 20032, 1);
}

/* 0x80A79DC0: vf298 (vtable OPN_VTABLE3 + 0x298) (past dEn_c's slots: the class's own) (EN_OBJ_POL_NEEDLE_LR's class) */
static void opn_lr_vf298(GM_CTX) {
    I2_FN(0x80A79DC0u);
    R(5) = 0;
    R(6) = 1;
    R(7) = 0;
    FU(31) = FU(1);
    NV_R(31, OPN_RO_3668);
    LFS(1, OPN_RO_36A4);
    NV_R(30, R(3));
    FU(2) = FU(1);
    LFS(5, OPN_RO_36A8);
    FU(3) = FU(1);
    R(4) = R(30);
    FU(4) = FU(1);
    R(3) = R(3) + 19832;
    BL(0x80A79E18u, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    R(3) = R(30) + 19832;
    BL(0x80A79E20u, addToList__13BasicColliderFv_800DAE80);
    LFS(2, OPN_RO_36A4);
    FU(1) = FU(31);
    LFS(4, OPN_RO_36B0);
    R(4) = R(30);
    FU(3) = FU(2);
    R(3) = R(30) + 19928;
    FU(5) = FU(2);
    R(5) = 0;
    R(6) = 1;
    R(7) = 0;
    BL(0x80A79E4Cu, init__18StandOnTopColliderFP13dStageActor_cfffffsUcP7Point2d_800DB180);
    R(3) = R(30) + 19928;
    BL(0x80A79E54u, addToList__13BasicColliderFv_800DAE80);
}

/* 0x80A79E80: vf2A4 (vtable OPN_VTABLE3 + 0x2A4) (past dEn_c's slots: the class's own) (EN_OBJ_POL_NEEDLE_LR's class) */
static void opn_lr_vf2A4(GM_CTX) {
    I2_FN(0x80A79E80u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80AD0000u);
    LFS(0, OPN_RO_36A4);
    NV_R(30, R(3));
    LFS(1, R(3) + 1472);
    STFS(R(3) + 19908, 1);
    STFS(R(3) + 19912, 0);
    { uint32_t ea_ = R(3) + 19832; R(12) = gm_u32(ea_); R(3) = ea_; }
    STFS(sp + 16, 1);
    R(12) = gm_u32(R(12) + 12);
    STFS(sp + 20, 0);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A79EC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u8(R(30) + 19500);
    R(0) = 0x43300000u;
    LFS(0, OPN_RO_36A4);
    R(5) = 0x80AD0000u;
    R(3) = (uint32_t)(int8_t)R(3);
    R(4) = 0x80AD0000u;
    R(3) = R(3) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(3));
    { uint32_t ea_ = OPN_RO_36B8; FU(3) = ld64(base, ea_); }
    R(3) = R(30) + 19928;
    gm_set_u32(sp + 24, R(0));
    LFS(1, OPN_RO_36B4);
    { uint32_t ea_ = sp + 24; FU(2) = ld64(base, ea_); }
    STFS(R(30) + 20008, 0);
    FS(2, F(2) - F(3));
    LFS(4, R(30) + 1472);
    STFS(sp + 12, 0);
    FS(0, F(1) * F(2));
    FS(0, F(0) + F(4));
    STFS(R(30) + 20004, 0);
    R(12) = gm_u32(R(30) + 19928);
    STFS(sp + 8, 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A79F28u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A79F40: vf2A8 (vtable OPN_VTABLE3 + 0x2A8) (past dEn_c's slots: the class's own) (EN_OBJ_POL_NEEDLE_LR's class) */
static void opn_lr_vf2A8(GM_CTX) {
    I2_FN(0x80A79F40u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80AD0000u;
    LFS(0, OPN_RO_36A4);
    NV_R(31, R(3));
    LFS(1, R(3) + 1472);
    STFS(R(3) + 19908, 0);
    STFS(R(3) + 19912, 1);
    { uint32_t ea_ = R(3) + 19832; R(12) = gm_u32(ea_); R(3) = ea_; }
    STFS(sp + 16, 0);
    R(12) = gm_u32(R(12) + 12);
    STFS(sp + 20, 1);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A79F80u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u8(R(31) + 19500);
    R(0) = 0x43300000u;
    LFS(3, R(31) + 1472);
    R(5) = 0x80AD0000u;
    R(3) = (uint32_t)(int8_t)R(3);
    R(4) = 0x80AD0000u;
    R(3) = R(3) ^ 0x80000000u;
    gm_set_u32(sp + 28, R(3));
    { uint32_t ea_ = OPN_RO_36B8; FU(2) = ld64(base, ea_); }
    R(3) = R(31) + 19928;
    gm_set_u32(sp + 24, R(0));
    LFS(0, OPN_RO_36B4);
    { uint32_t ea_ = sp + 24; FU(1) = ld64(base, ea_); }
    STFS(R(31) + 20008, 3);
    FS(1, F(1) - F(2));
    STFS(sp + 12, 3);
    FS(0, F(0) * F(1));
    STFS(R(31) + 20004, 0);
    R(12) = gm_u32(R(31) + 19928);
    STFS(sp + 8, 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A79FDCu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A79FF0: vf294 (vtable OPN_VTABLE2 + 0x294) (past dEn_c's slots: the class's own) (EN_OBJ_POL_NEEDLE_U's class) */
static void opn_u_vf294(GM_CTX) {
    I2_FN(0x80A79FF0u);
    NV_R(31, OPN_RO_3668);
    LFS(0, OPN_RO_3694);
    R(5) = OPN_RO_3668;
    NV_R(30, R(3));
    FS(31, F(0) * F(1));
    R(4) = R(30);
    R(3) = R(3) + 19504;
    BL(0x80A7A030u, hle_ActivePhysics_InitWithStruct);
    LFS(0, OPN_RO_36C0);
    R(3) = R(30) + 19504;
    LFS(2, OPN_RO_36AC);
    FS(1, F(31) - F(0));
    LFS(0, OPN_RO_36A0);
    STFS(R(30) + 19532, 31);
    STFS(R(30) + 19536, 2);
    STFS(R(30) + 19540, 1);
    STFS(R(30) + 19544, 0);
    BL(0x80A7A058u, hle_ActivePhysics_AddToList);
    LFS(0, OPN_RO_36AC);
    STFS(R(30) + 19668, 31);
    STFS(R(30) + 19672, 0);
}

/* 0x80A7A090: vf294 (vtable OPN_VTABLE1 + 0x294) (past dEn_c's slots: the class's own) (EN_OBJ_POL_NEEDLE_D's class) */
static void opn_d_vf294(GM_CTX) {
    I2_FN(0x80A7A090u);
    FU(30) = FU(2);
    NV_R(31, OPN_RO_3668);
    LFS(0, OPN_RO_3694);
    R(5) = OPN_RO_3668;
    NV_R(30, R(3));
    FS(31, F(0) * F(1));
    R(4) = R(30);
    R(3) = R(3) + 19504;
    BL(0x80A7A0DCu, hle_ActivePhysics_InitWithStruct);
    FU(3) = FU(30) ^ 0x8000000000000000ull;
    LFS(2, OPN_RO_36C0);
    LFS(0, OPN_RO_36A0);
    R(3) = R(30) + 19504;
    FS(1, F(31) - F(2));
    STFS(R(30) + 19532, 31);
    FS(2, F(3) - F(2));
    STFS(R(30) + 19540, 1);
    STFS(R(30) + 19536, 2);
    STFS(R(30) + 19544, 0);
    BL(0x80A7A108u, hle_ActivePhysics_AddToList);
    FU(1) = FU(30) ^ 0x8000000000000000ull;
    LFS(0, OPN_RO_36C0);
    STFS(R(30) + 19668, 31);
    FS(0, F(1) - F(0));
    STFS(R(30) + 19672, 0);
}

/* 0x80A7A150: vf294 (vtable OPN_VTABLE0 + 0x294) (past dEn_c's slots: the class's own) (EN_OBJ_POL_NEEDLE_UD's class) */
static void opn_ud_vf294(GM_CTX) {
    I2_FN(0x80A7A150u);
    FU(30) = FU(2);
    NV_R(31, OPN_RO_3668);
    LFS(0, OPN_RO_3694);
    R(5) = OPN_RO_3668;
    NV_R(30, R(3));
    FS(31, F(0) * F(1));
    R(4) = R(30);
    R(3) = R(3) + 19504;
    BL(0x80A7A19Cu, hle_ActivePhysics_InitWithStruct);
    LFS(0, OPN_RO_36C0);
    R(3) = R(30) + 19504;
    LFS(2, OPN_RO_36AC);
    FS(1, F(31) - F(0));
    LFS(0, OPN_RO_36A0);
    STFS(R(30) + 19532, 31);
    STFS(R(30) + 19536, 2);
    STFS(R(30) + 19540, 1);
    STFS(R(30) + 19544, 0);
    BL(0x80A7A1C4u, hle_ActivePhysics_AddToList);
    LFS(0, OPN_RO_36AC);
    R(4) = R(30);
    STFS(R(30) + 19832, 31);
    R(3) = R(30) + 19668;
    R(5) = OPN_RO_3668;
    STFS(R(30) + 19836, 0);
    BL(0x80A7A1E0u, hle_ActivePhysics_InitWithStruct);
    FU(3) = FU(30) ^ 0x8000000000000000ull;
    LFS(2, OPN_RO_36C0);
    LFS(0, OPN_RO_36A0);
    R(3) = R(30) + 19668;
    FS(1, F(31) - F(2));
    STFS(R(30) + 19696, 31);
    FS(2, F(3) - F(2));
    STFS(R(30) + 19704, 1);
    STFS(R(30) + 19700, 2);
    STFS(R(30) + 19708, 0);
    BL(0x80A7A20Cu, hle_ActivePhysics_AddToList);
    FU(1) = FU(30) ^ 0x8000000000000000ull;
    LFS(0, OPN_RO_36C0);
    STFS(R(30) + 19840, 31);
    FS(0, F(1) - F(0));
    STFS(R(30) + 19844, 0);
}

/* 0x80A7A250: vf298 (vtable OPN_VTABLE0 + 0x298) (past dEn_c's slots: the class's own) (EN_OBJ_POL_NEEDLE_UD's class) */
static void opn_ud_vf298(GM_CTX) {
}

/* 0x80A7A260: vf280 (vtable + 0x280) (past dEn_c's slots: the class's own) */
static void opn_vf280(GM_CTX) {
    I2_FN(0x80A7A260u);
    FU(31) = FU(1);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + FB_VTABLE);
    R(12) = gm_u32(R(12) + 660);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A7A28Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + FB_VTABLE);
    FU(1) = FU(31);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 664);
    ctx->ctr = R(12);
    { ctx->lr = 0x80A7A2A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80A7A2C0: vf28C (vtable OPN_VTABLE0 + 0x28C) (past dEn_c's slots: the class's own) (EN_OBJ_POL_NEEDLE_UD's class) */
static void opn_ud_vf28C(GM_CTX) {
    R(3) = 12;
}

/* 0x80A7A2D0: vf288 (vtable OPN_VTABLE0 + 0x288) (past dEn_c's slots: the class's own) (EN_OBJ_POL_NEEDLE_UD's class) */
static void opn_ud_vf288(GM_CTX) {
    I2_FN(0x80A7A2D0u);
    NV_R(31, R(3));
    R(3) = R(3) + 19504;
    BL(0x80A7A2ECu, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(31) + 19668;
    BL(0x80A7A2F4u, hle_removeFromList__13ActivePhysicsFv);
}

/* 0x80A7A310: vf2A0 (vtable OPN_VTABLE0 + 0x2A0) (past dEn_c's slots: the class's own) (EN_OBJ_POL_NEEDLE_UD's class) */
static void opn_ud_vf2A0(GM_CTX) {
    LFS(2, R(3) + 1472);
    LFS(1, R(3) + 19836);
    LFS(0, R(3) + 19844);
    FS(1, F(1) + F(2));
    FS(0, F(0) + F(2));
    STFS(R(3) + 19536, 1);
    STFS(R(3) + 19700, 0);
}

/* 0x80A7A330: vf29C (vtable OPN_VTABLE0 + 0x29C) (past dEn_c's slots: the class's own) (EN_OBJ_POL_NEEDLE_UD's class) */
static void opn_ud_vf29C(GM_CTX) {
    LFS(2, R(3) + 1472);
    LFS(1, R(3) + 19832);
    LFS(0, R(3) + 19840);
    FS(1, F(1) + F(2));
    FS(0, F(0) + F(2));
    STFS(R(3) + 19532, 1);
    STFS(R(3) + 19696, 0);
}

/* 0x80A7A350: vf28C (vtable OPN_VTABLE1 + 0x28C) (past dEn_c's slots: the class's own) (EN_OBJ_POL_NEEDLE_D's class) */
static void opn_d_vf28C(GM_CTX) {
    R(3) = 4;
}

/* 0x80A7A360: vf288 (vtable OPN_VTABLE1 + 0x288) (past dEn_c's slots: the class's own) (EN_OBJ_POL_NEEDLE_D's class) */
static void opn_d_vf288(GM_CTX) {
    R(3) = R(3) + 19504;
    hle_removeFromList__13ActivePhysicsFv(ctx, base); return;
}

/* 0x80A7A370: vf2A0 (vtable OPN_VTABLE1 + 0x2A0) (past dEn_c's slots: the class's own) (EN_OBJ_POL_NEEDLE_D's class) */
static void opn_d_vf2A0(GM_CTX) {
    LFS(1, R(3) + 1472);
    LFS(0, R(3) + 19672);
    FS(0, F(0) + F(1));
    STFS(R(3) + 19536, 0);
}

/* 0x80A7A390: vf29C (vtable OPN_VTABLE1 + 0x29C) (past dEn_c's slots: the class's own) (EN_OBJ_POL_NEEDLE_D's class) */
static void opn_d_vf29C(GM_CTX) {
    LFS(1, R(3) + 1472);
    LFS(0, R(3) + 19668);
    FS(0, F(0) + F(1));
    STFS(R(3) + 19532, 0);
}

/* 0x80A7A3B0: vf28C (vtable OPN_VTABLE2 + 0x28C) (past dEn_c's slots: the class's own) (EN_OBJ_POL_NEEDLE_U's class) */
static void opn_u_vf28C(GM_CTX) {
    R(3) = 8;
}

/* 0x80A7A3C0: vf288 (vtable OPN_VTABLE2 + 0x288) (past dEn_c's slots: the class's own) (EN_OBJ_POL_NEEDLE_U's class) */
static void opn_u_vf288(GM_CTX) {
    R(3) = R(3) + 19504;
    hle_removeFromList__13ActivePhysicsFv(ctx, base); return;
}

/* 0x80A7A3D0: vf2A0 (vtable OPN_VTABLE2 + 0x2A0) (past dEn_c's slots: the class's own) (EN_OBJ_POL_NEEDLE_U's class) */
static void opn_u_vf2A0(GM_CTX) {
    LFS(1, R(3) + 1472);
    LFS(0, R(3) + 19672);
    FS(0, F(0) + F(1));
    STFS(R(3) + 19536, 0);
}

/* 0x80A7A3F0: vf29C (vtable OPN_VTABLE2 + 0x29C) (past dEn_c's slots: the class's own) (EN_OBJ_POL_NEEDLE_U's class) */
static void opn_u_vf29C(GM_CTX) {
    LFS(1, R(3) + 1472);
    LFS(0, R(3) + 19668);
    FS(0, F(0) + F(1));
    STFS(R(3) + 19532, 0);
}

/* 0x80A7A410: vf28C (vtable OPN_VTABLE3 + 0x28C) (past dEn_c's slots: the class's own) (EN_OBJ_POL_NEEDLE_LR's class) */
static void opn_lr_vf28C(GM_CTX) {
    R(3) = 3;
}

/* 0x80A7A420: vf288 (vtable OPN_VTABLE3 + 0x288) (past dEn_c's slots: the class's own) (EN_OBJ_POL_NEEDLE_LR's class) */
static void opn_lr_vf288(GM_CTX) {
    I2_FN(0x80A7A420u);
    NV_R(31, R(3));
    R(3) = R(3) + 19504;
    BL(0x80A7A43Cu, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(31) + 19668;
    BL(0x80A7A444u, hle_removeFromList__13ActivePhysicsFv);
}

/* 0x80A7A460: vf2A0 (vtable OPN_VTABLE3 + 0x2A0) (past dEn_c's slots: the class's own) (EN_OBJ_POL_NEEDLE_LR's class) */
static void opn_lr_vf2A0(GM_CTX) {
    LFS(2, R(3) + 1472);
    LFS(1, R(3) + 20028);
    LFS(0, R(3) + 20036);
    FS(1, F(1) + F(2));
    FS(0, F(0) + F(2));
    STFS(R(3) + 19536, 1);
    STFS(R(3) + 19700, 0);
}

/* 0x80A7A480: vf29C (vtable OPN_VTABLE3 + 0x29C) (past dEn_c's slots: the class's own) (EN_OBJ_POL_NEEDLE_LR's class) */
static void opn_lr_vf29C(GM_CTX) {
    LFS(2, R(3) + 1472);
    LFS(1, R(3) + 20024);
    LFS(0, R(3) + 20032);
    FS(1, F(1) + F(2));
    FS(0, F(0) + F(2));
    STFS(R(3) + 19532, 1);
    STFS(R(3) + 19696, 0);
}

/* 0x80A7A4A0: vf28C (vtable OPN_VTABLE4 + 0x28C) (past dEn_c's slots: the class's own) (EN_OBJ_POL_NEEDLE_R's class) */
static void opn_r_vf28C(GM_CTX) {
    R(3) = 1;
}

/* 0x80A7A4B0: vf288 (vtable OPN_VTABLE4 + 0x288) (past dEn_c's slots: the class's own) (EN_OBJ_POL_NEEDLE_R's class) */
static void opn_r_vf288(GM_CTX) {
    R(3) = R(3) + 19504;
    hle_removeFromList__13ActivePhysicsFv(ctx, base); return;
}

/* 0x80A7A4C0: vf2A0 (vtable OPN_VTABLE4 + 0x2A0) (past dEn_c's slots: the class's own) (EN_OBJ_POL_NEEDLE_R's class) */
static void opn_r_vf2A0(GM_CTX) {
    LFS(1, R(3) + 1472);
    LFS(0, R(3) + 19768);
    FS(0, F(0) + F(1));
    STFS(R(3) + 19536, 0);
}

/* 0x80A7A4E0: vf29C (vtable OPN_VTABLE4 + 0x29C) (past dEn_c's slots: the class's own) (EN_OBJ_POL_NEEDLE_R's class) */
static void opn_r_vf29C(GM_CTX) {
    LFS(1, R(3) + 1472);
    LFS(0, R(3) + 19764);
    FS(0, F(0) + F(1));
    STFS(R(3) + 19532, 0);
}

/* 0x80A7A500: vf28C (vtable + 0x28C) (past dEn_c's slots: the class's own) */
static void opn_vf28C(GM_CTX) {
    R(3) = 2;
}

/* 0x80A7A510: vf288 (vtable + 0x288) (past dEn_c's slots: the class's own) */
static void opn_vf288(GM_CTX) {
    R(3) = R(3) + 19504;
    hle_removeFromList__13ActivePhysicsFv(ctx, base); return;
}

/* 0x80A7A520: vf2A0 (vtable + 0x2A0) (past dEn_c's slots: the class's own) */
static void opn_vf2A0(GM_CTX) {
    LFS(1, R(3) + 1472);
    LFS(0, R(3) + 19768);
    FS(0, F(0) + F(1));
    STFS(R(3) + 19536, 0);
}

/* 0x80A7A540: vf29C (vtable + 0x29C) (past dEn_c's slots: the class's own) */
static void opn_vf29C(GM_CTX) {
    LFS(1, R(3) + 1472);
    LFS(0, R(3) + 19764);
    FS(0, F(0) + F(1));
    STFS(R(3) + 19532, 0);
}

/* 0x80A7A560: dtor (vtable + 0x48) */
static void opn_dtor(GM_CTX) {
    I2_FN(0x80A7A560u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x4CD4u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A7A598u, __dt__13BasicColliderFv_800DAE00);
        }
        R(3) = R(29) + 19504;
        R(4) = -1;
        BL(0x80A7A5A4u, hle___dt__13ActivePhysicsFv);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                { uint32_t a_ = R(29); R(31) = a_ + 0x6DCu; ctx->xer_ca = R(31) < a_; }
                CR0(ctx, R(31));
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0x80A70000u;
                    R(3) = R(31) + 28;
                    R(4) = D_80A77EA0;
                    R(5) = 8848;
                    R(6) = 2;
                    BL(0x80A7A5D0u, __destroy_arr_802DCA98);
                    R(3) = R(31);
                    R(4) = -1;
                    BL(0x80A7A5DCu, __dt__16dHeapAllocator_cFv_80069060);
                }
                R(3) = R(29) + 1500;
                R(4) = -1;
                BL(0x80A7A5E8u, hle___dt__9dBg_ctr_cFv);
                { uint32_t a_ = R(29); R(0) = a_ + 0x564u; ctx->xer_ca = R(0) < a_; }
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    if (!CR_BIT(ctx, 2)) {
                        if (!CR_BIT(ctx, 2)) {
                            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                            CR0(ctx, R(3));
                            if (!CR_BIT(ctx, 2)) {
                                R(4) = 0;
                                BL(0x80A7A608u, hle___dt__15dStateMgrBase_cFv);
                            }
                        }
                    }
                }
                R(3) = R(29) + 1348;
                R(4) = -1;
                BL(0x80A7A614u, hle_fn_8016A340);
                R(3) = R(29) + 1316;
                R(4) = -1;
                BL(0x80A7A620u, __dt__16dHeapAllocator_cFv_80069060);
                R(3) = R(29);
                R(4) = 0;
                BL(0x80A7A62Cu, hle___dt__5dEn_cFv);
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80A7A63Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80A7A660: dtor (vtable OPN_VTABLE4 + 0x48) (EN_OBJ_POL_NEEDLE_R's class) */
static void opn_r_dtor(GM_CTX) {
    I2_FN(0x80A7A660u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x4CD4u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80A7A698u, __dt__13BasicColliderFv_800DAE00);
        }
        R(3) = R(29) + 19504;
        R(4) = -1;
        BL(0x80A7A6A4u, hle___dt__13ActivePhysicsFv);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                { uint32_t a_ = R(29); R(31) = a_ + 0x6DCu; ctx->xer_ca = R(31) < a_; }
                CR0(ctx, R(31));
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0x80A70000u;
                    R(3) = R(31) + 28;
                    R(4) = D_80A77EA0;
                    R(5) = 8848;
                    R(6) = 2;
                    BL(0x80A7A6D0u, __destroy_arr_802DCA98);
                    R(3) = R(31);
                    R(4) = -1;
                    BL(0x80A7A6DCu, __dt__16dHeapAllocator_cFv_80069060);
                }
                R(3) = R(29) + 1500;
                R(4) = -1;
                BL(0x80A7A6E8u, hle___dt__9dBg_ctr_cFv);
                { uint32_t a_ = R(29); R(0) = a_ + 0x564u; ctx->xer_ca = R(0) < a_; }
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    if (!CR_BIT(ctx, 2)) {
                        if (!CR_BIT(ctx, 2)) {
                            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                            CR0(ctx, R(3));
                            if (!CR_BIT(ctx, 2)) {
                                R(4) = 0;
                                BL(0x80A7A708u, hle___dt__15dStateMgrBase_cFv);
                            }
                        }
                    }
                }
                R(3) = R(29) + 1348;
                R(4) = -1;
                BL(0x80A7A714u, hle_fn_8016A340);
                R(3) = R(29) + 1316;
                R(4) = -1;
                BL(0x80A7A720u, __dt__16dHeapAllocator_cFv_80069060);
                R(3) = R(29);
                R(4) = 0;
                BL(0x80A7A72Cu, hle___dt__5dEn_cFv);
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80A7A73Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80A7A760: dtor (vtable OPN_VTABLE3 + 0x48) (EN_OBJ_POL_NEEDLE_LR's class) */
static void opn_lr_dtor(GM_CTX) {
    I2_FN(0x80A7A760u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x809A0000u;
        R(5) = 8;
        R(4) = D_809A2F20;
        R(6) = 2;
        R(3) = R(3) + 20024;
        BL(0x80A7A7A0u, __destroy_arr_802DCA98);
        R(4) = 0x809B0000u;
        R(3) = R(29) + 19832;
        R(4) = D_809AB1B0;
        R(5) = 96;
        R(6) = 2;
        BL(0x80A7A7B8u, __destroy_arr_802DCA98);
        R(4) = 0x80090000u;
        R(3) = R(29) + 19504;
        R(4) = D_8008C260;
        R(5) = 164;
        R(6) = 2;
        BL(0x80A7A7D0u, __destroy_arr_802DCA98);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                { uint32_t a_ = R(29); R(31) = a_ + 0x6DCu; ctx->xer_ca = R(31) < a_; }
                CR0(ctx, R(31));
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0x80A70000u;
                    R(3) = R(31) + 28;
                    R(4) = D_80A77EA0;
                    R(5) = 8848;
                    R(6) = 2;
                    BL(0x80A7A7FCu, __destroy_arr_802DCA98);
                    R(3) = R(31);
                    R(4) = -1;
                    BL(0x80A7A808u, __dt__16dHeapAllocator_cFv_80069060);
                }
                R(3) = R(29) + 1500;
                R(4) = -1;
                BL(0x80A7A814u, hle___dt__9dBg_ctr_cFv);
                { uint32_t a_ = R(29); R(0) = a_ + 0x564u; ctx->xer_ca = R(0) < a_; }
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    if (!CR_BIT(ctx, 2)) {
                        if (!CR_BIT(ctx, 2)) {
                            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                            CR0(ctx, R(3));
                            if (!CR_BIT(ctx, 2)) {
                                R(4) = 0;
                                BL(0x80A7A834u, hle___dt__15dStateMgrBase_cFv);
                            }
                        }
                    }
                }
                R(3) = R(29) + 1348;
                R(4) = -1;
                BL(0x80A7A840u, hle_fn_8016A340);
                R(3) = R(29) + 1316;
                R(4) = -1;
                BL(0x80A7A84Cu, __dt__16dHeapAllocator_cFv_80069060);
                R(3) = R(29);
                R(4) = 0;
                BL(0x80A7A858u, hle___dt__5dEn_cFv);
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80A7A868u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80A7A890: dtor (vtable OPN_VTABLE2 + 0x48) (EN_OBJ_POL_NEEDLE_U's class) */
static void opn_u_dtor(GM_CTX) {
    I2_FN(0x80A7A890u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 19504;
        BL(0x80A7A8C4u, hle___dt__13ActivePhysicsFv);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                { uint32_t a_ = R(29); R(31) = a_ + 0x6DCu; ctx->xer_ca = R(31) < a_; }
                CR0(ctx, R(31));
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0x80A70000u;
                    R(3) = R(31) + 28;
                    R(4) = D_80A77EA0;
                    R(5) = 8848;
                    R(6) = 2;
                    BL(0x80A7A8F0u, __destroy_arr_802DCA98);
                    R(3) = R(31);
                    R(4) = -1;
                    BL(0x80A7A8FCu, __dt__16dHeapAllocator_cFv_80069060);
                }
                R(3) = R(29) + 1500;
                R(4) = -1;
                BL(0x80A7A908u, hle___dt__9dBg_ctr_cFv);
                { uint32_t a_ = R(29); R(0) = a_ + 0x564u; ctx->xer_ca = R(0) < a_; }
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    if (!CR_BIT(ctx, 2)) {
                        if (!CR_BIT(ctx, 2)) {
                            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                            CR0(ctx, R(3));
                            if (!CR_BIT(ctx, 2)) {
                                R(4) = 0;
                                BL(0x80A7A928u, hle___dt__15dStateMgrBase_cFv);
                            }
                        }
                    }
                }
                R(3) = R(29) + 1348;
                R(4) = -1;
                BL(0x80A7A934u, hle_fn_8016A340);
                R(3) = R(29) + 1316;
                R(4) = -1;
                BL(0x80A7A940u, __dt__16dHeapAllocator_cFv_80069060);
                R(3) = R(29);
                R(4) = 0;
                BL(0x80A7A94Cu, hle___dt__5dEn_cFv);
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80A7A95Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80A7A980: dtor (vtable OPN_VTABLE1 + 0x48) (EN_OBJ_POL_NEEDLE_D's class) */
static void opn_d_dtor(GM_CTX) {
    I2_FN(0x80A7A980u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 19504;
        BL(0x80A7A9B4u, hle___dt__13ActivePhysicsFv);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                { uint32_t a_ = R(29); R(31) = a_ + 0x6DCu; ctx->xer_ca = R(31) < a_; }
                CR0(ctx, R(31));
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0x80A70000u;
                    R(3) = R(31) + 28;
                    R(4) = D_80A77EA0;
                    R(5) = 8848;
                    R(6) = 2;
                    BL(0x80A7A9E0u, __destroy_arr_802DCA98);
                    R(3) = R(31);
                    R(4) = -1;
                    BL(0x80A7A9ECu, __dt__16dHeapAllocator_cFv_80069060);
                }
                R(3) = R(29) + 1500;
                R(4) = -1;
                BL(0x80A7A9F8u, hle___dt__9dBg_ctr_cFv);
                { uint32_t a_ = R(29); R(0) = a_ + 0x564u; ctx->xer_ca = R(0) < a_; }
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    if (!CR_BIT(ctx, 2)) {
                        if (!CR_BIT(ctx, 2)) {
                            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                            CR0(ctx, R(3));
                            if (!CR_BIT(ctx, 2)) {
                                R(4) = 0;
                                BL(0x80A7AA18u, hle___dt__15dStateMgrBase_cFv);
                            }
                        }
                    }
                }
                R(3) = R(29) + 1348;
                R(4) = -1;
                BL(0x80A7AA24u, hle_fn_8016A340);
                R(3) = R(29) + 1316;
                R(4) = -1;
                BL(0x80A7AA30u, __dt__16dHeapAllocator_cFv_80069060);
                R(3) = R(29);
                R(4) = 0;
                BL(0x80A7AA3Cu, hle___dt__5dEn_cFv);
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80A7AA4Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80A7AA70: dtor (vtable OPN_VTABLE0 + 0x48) (EN_OBJ_POL_NEEDLE_UD's class) */
static void opn_ud_dtor(GM_CTX) {
    I2_FN(0x80A7AA70u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x809A0000u;
        R(5) = 8;
        R(4) = D_809A2F20;
        R(6) = 2;
        R(3) = R(3) + 19832;
        BL(0x80A7AAB0u, __destroy_arr_802DCA98);
        R(4) = 0x80090000u;
        R(3) = R(29) + 19504;
        R(4) = D_8008C260;
        R(5) = 164;
        R(6) = 2;
        BL(0x80A7AAC8u, __destroy_arr_802DCA98);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                { uint32_t a_ = R(29); R(31) = a_ + 0x6DCu; ctx->xer_ca = R(31) < a_; }
                CR0(ctx, R(31));
                if (!CR_BIT(ctx, 2)) {
                    R(4) = 0x80A70000u;
                    R(3) = R(31) + 28;
                    R(4) = D_80A77EA0;
                    R(5) = 8848;
                    R(6) = 2;
                    BL(0x80A7AAF4u, __destroy_arr_802DCA98);
                    R(3) = R(31);
                    R(4) = -1;
                    BL(0x80A7AB00u, __dt__16dHeapAllocator_cFv_80069060);
                }
                R(3) = R(29) + 1500;
                R(4) = -1;
                BL(0x80A7AB0Cu, hle___dt__9dBg_ctr_cFv);
                { uint32_t a_ = R(29); R(0) = a_ + 0x564u; ctx->xer_ca = R(0) < a_; }
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    if (!CR_BIT(ctx, 2)) {
                        if (!CR_BIT(ctx, 2)) {
                            { uint32_t a_ = R(0); R(3) = a_ + 0x18u; ctx->xer_ca = R(3) < a_; }
                            CR0(ctx, R(3));
                            if (!CR_BIT(ctx, 2)) {
                                R(4) = 0;
                                BL(0x80A7AB2Cu, hle___dt__15dStateMgrBase_cFv);
                            }
                        }
                    }
                }
                R(3) = R(29) + 1348;
                R(4) = -1;
                BL(0x80A7AB38u, hle_fn_8016A340);
                R(3) = R(29) + 1316;
                R(4) = -1;
                BL(0x80A7AB44u, __dt__16dHeapAllocator_cFv_80069060);
                R(3) = R(29);
                R(4) = 0;
                BL(0x80A7AB50u, hle___dt__5dEn_cFv);
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80A7AB60u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void en13_test_hook(GM_CTX);   /* (below: RT_TEST_EN13, RT_GM_SELFTEST=en13) */
GM_HLE_INT (fn_3_C6E90, A(0), MKR_SIZE) { mkr_build(GM_PASS); }
GM_HLE_VOID(fn_3_C6F90, A(0), MKR_SIZE) { mkr_vf2BC(GM_PASS); }
GM_HLE_VOID(fn_3_C70C0, A(0), MKR_SIZE) { mkr_Normal_VsEnHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_C71D0, A(0), MKR_SIZE) { mkr_vf2C8(GM_PASS); }
GM_HLE_VOID(fn_3_C7200, A(0), MKR_SIZE) { mkr_vf2D0(GM_PASS); }
GM_HLE_VOID(fn_3_C7390, A(0), MKR_SIZE) { mkr_vf2DC(GM_PASS); }
GM_HLE_VOID(fn_3_C7430, A(0), MKR_SIZE) { mkr_vf2E8(GM_PASS); }
GM_HLE_VOID(fn_3_C74D0, A(0), MKR_SIZE) { mkr_vf2EC(GM_PASS); }
GM_HLE_VOID(fn_3_C7570, A(0), MKR_SIZE) { mkr_CreateIceActors(GM_PASS); }
GM_HLE_VOID(fn_3_C76A0, A(0), MKR_SIZE) { mkr_initializeState_Born(GM_PASS); }
GM_HLE_VOID(fn_3_C7800, A(0), MKR_SIZE) { mkr_finalizeState_Born(GM_PASS); }
GM_HLE_VOID(fn_3_C7810, A(0), MKR_SIZE) { mkr_executeState_Born(GM_PASS); }
GM_HLE_VOID(fn_3_C79D0, A(0), MKR_SIZE) { mkr_vf2CC(GM_PASS); }
GM_HLE_VOID(fn_3_C7A30, A(0), MKR_SIZE) { mkr_vf2E0(GM_PASS); }
GM_HLE_VOID(fn_3_C7A80, A(0), MKR_SIZE) { mkr_vf2D8(GM_PASS); }
GM_HLE_VOID(fn_3_C7AD0, A(0), MKR_SIZE) { mkr_vf2D4(GM_PASS); }
GM_HLE_VOID(fn_3_C7B20, A(0), MKR_SIZE) { mkr_vf2E4(GM_PASS); }
GM_HLE_VOID(fn_3_C7B30, A(0), MKR_SIZE) { mkr_vf230(GM_PASS); }
GM_HLE_INT (fn_3_C7B80, A(0), MKR_SIZE) { mkr_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_C7C50, MKR_SID_BASE, MKR_SID_LEN) { mkr_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_C7EE0, A(0), MM_SIZE) { mm_build(GM_PASS); }
GM_HLE_INT (fn_3_C8050, A(0), MM_SIZE) { mm_create(GM_PASS); }
GM_HLE_VOID(fn_3_C81C0, A(0), MM_SIZE) { mm_fAF90(GM_PASS); }
GM_HLE_INT (fn_3_C8340, A(0), MM_SIZE) { mm_execute(GM_PASS); }
GM_HLE_INT (fn_3_C8390, A(0), MM_SIZE) { mm_draw(GM_PASS); }
GM_HLE_VOID(fn_3_C83C0, A(0), MM_SIZE) { mm_deleteReady(GM_PASS); }
GM_HLE_INT (fn_3_C83D0, A(0), MM_SIZE) { mm_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_C83E0, A(0), MM_SIZE) { mm_fB1B0(GM_PASS); }
GM_HLE_INT (fn_3_C84E0, A(0), MM_SIZE) { mm_hitCallback_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_C8550, A(0), MM_SIZE) { mm_CreateIceActors(GM_PASS); }
GM_HLE_VOID(fn_3_C8660, A(0), MM_SIZE) { mm_vf230(GM_PASS); }
GM_HLE_INT (fn_3_C8680, A(0), MM_SIZE) { mm_hitCallback_Fire(GM_PASS); }
GM_HLE_VOID(fn_3_C8760, A(0), MM_SIZE) { mm_fB530(GM_PASS); }
GM_HLE_VOID(fn_3_C8890, A(0), MM_SIZE) { mm_fB660(GM_PASS); }
GM_HLE_VOID(fn_3_C89A0, A(0), MM_SIZE) { mm_fB770(GM_PASS); }
GM_HLE_VOID(fn_3_C8AA0, A(0), MM_SIZE) { mm_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_C8B30, A(0), MM_SIZE) { mm_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_INT (fn_3_C8BC0, A(0), MM_SIZE) { mm_hitCallback_Spin(GM_PASS); }
GM_HLE_INT (fn_3_C8C20, A(0), MM_SIZE) { mm_hitCallback_HipAttk(GM_PASS); }
GM_HLE_INT (fn_3_C8C80, A(0), MM_SIZE) { mm_hitCallback_Star(GM_PASS); }
GM_HLE_INT (fn_3_C8D00, A(0), MM_SIZE) { mm_hitCallback_Slip(GM_PASS); }
GM_HLE_INT (fn_3_C8D70, A(0), MM_SIZE) { mm_hitCallback_Shell(GM_PASS); }
GM_HLE_VOID(fn_3_C8E80, A(0), MM_SIZE) { mm_fBC50(GM_PASS); }
GM_HLE_VOID(fn_3_C8F30, A(0), MM_SIZE) { mm_fBD00(GM_PASS); }
GM_HLE_VOID(fn_3_C8FC0, A(0), MM_SIZE) { mm_fBD90(GM_PASS); }
GM_HLE_VOID(fn_3_C9050, A(0), MM_SIZE) { mm_setDeathInfo_IceBreak(GM_PASS); }
GM_HLE_VOID(fn_3_C9140, A(0), MM_SIZE) { mm_fBF10(GM_PASS); }
GM_HLE_VOID(fn_3_C91B0, A(0), MM_SIZE) { mm_fBF80(GM_PASS); }
GM_HLE_VOID(fn_3_C9220, A(0), MM_SIZE) { mm_fBFF0(GM_PASS); }
GM_HLE_VOID(fn_3_C9290, A(0), MM_SIZE) { mm_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_C92E0, A(0), MM_SIZE) { mm_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_C92F0, A(0), MM_SIZE) { mm_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_C9450, A(0), MM_SIZE) { mm_initializeState_Mist_St(GM_PASS); }
GM_HLE_VOID(fn_3_C94D0, A(0), MM_SIZE) { mm_finalizeState_Mist_St(GM_PASS); }
GM_HLE_VOID(fn_3_C94E0, A(0), MM_SIZE) { mm_executeState_Mist_St(GM_PASS); }
GM_HLE_VOID(fn_3_C9700, A(0), MM_SIZE) { mm_initializeState_Mist(GM_PASS); }
GM_HLE_VOID(fn_3_C9770, A(0), MM_SIZE) { mm_finalizeState_Mist(GM_PASS); }
GM_HLE_VOID(fn_3_C9780, A(0), MM_SIZE) { mm_executeState_Mist(GM_PASS); }
GM_HLE_VOID(fn_3_C9950, A(0), MM_SIZE) { mm_initializeState_Mist_Ed(GM_PASS); }
GM_HLE_VOID(fn_3_C99A0, A(0), MM_SIZE) { mm_finalizeState_Mist_Ed(GM_PASS); }
GM_HLE_VOID(fn_3_C99B0, A(0), MM_SIZE) { mm_executeState_Mist_Ed(GM_PASS); }
GM_HLE_VOID(fn_3_C9B30, A(0), MM_SIZE) { mm_initializeState_FumiDmg(GM_PASS); }
GM_HLE_VOID(fn_3_C9C00, A(0), MM_SIZE) { mm_finalizeState_FumiDmg(GM_PASS); }
GM_HLE_VOID(fn_3_C9C10, A(0), MM_SIZE) { mm_executeState_FumiDmg(GM_PASS); }
GM_HLE_VOID(fn_3_C9C70, A(0), MM_SIZE) { mm_initializeState_Vanish(GM_PASS); }
GM_HLE_VOID(fn_3_C9E10, A(0), MM_SIZE) { mm_finalizeState_Vanish(GM_PASS); }
GM_HLE_VOID(fn_3_C9E20, A(0), MM_SIZE) { mm_executeState_Vanish(GM_PASS); }
GM_HLE_VOID(fn_3_C9F00, A(0), MM_SIZE) { mm_initializeState_IceBreak(GM_PASS); }
GM_HLE_VOID(fn_3_CA0D0, A(0), MM_SIZE) { mm_finalizeState_IceBreak(GM_PASS); }
GM_HLE_VOID(fn_3_CA0E0, A(0), MM_SIZE) { mm_executeState_IceBreak(GM_PASS); }
GM_HLE_VOID(fn_3_CA170, A(0), MM_SIZE) { mm_setDeathInfo_Quake(GM_PASS); }
GM_HLE_VOID(fn_3_CA180, A(0), MM_SIZE) { mm_vf224(GM_PASS); }
GM_HLE_VOID(fn_3_CA190, A(0), MM_SIZE) { mm_vf238(GM_PASS); }
GM_HLE_VOID(fn_3_CA1B0, A(0), MM_SIZE) { mm_vf5C(GM_PASS); }
GM_HLE_INT (fn_3_CA1C0, A(0), MM_SIZE) { mm_hitCallback_PenguinSlide(GM_PASS); }
GM_HLE_INT (fn_3_CA1D0, A(0), MM_SIZE) { mm_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_CA340, MM_SID_BASE, MM_SID_LEN) { mm_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_CAA30, A(0), MS_SIZE) { ms_build(GM_PASS); }
GM_HLE_VOID(fn_3_CAAC0, A(0), MS_SIZE) { ms_CreateIceActors(GM_PASS); }
GM_HLE_VOID(fn_3_CABF0, A(0), MS_SIZE) { ms_fD9C0(GM_PASS); }
GM_HLE_VOID(fn_3_CACE0, A(0), MS_SIZE) { ms_fDAB0(GM_PASS); }
GM_HLE_VOID(fn_3_CAD80, A(0), MS_SIZE) { ms_fDB50(GM_PASS); }
GM_HLE_VOID(fn_3_CADE0, A(0), MS_SIZE) { ms_fDBB0(GM_PASS); }
GM_HLE_VOID(fn_3_CAF10, A(0), MS_SIZE) { ms_fDCE0(GM_PASS); }
GM_HLE_VOID(fn_3_CAFD0, A(0), MS_SIZE) { ms_fDDA0(GM_PASS); }
GM_HLE_VOID(fn_3_CB040, A(0), MS_SIZE) { ms_fDE10(GM_PASS); }
GM_HLE_VOID(fn_3_CB110, A(0), MS_SIZE) { ms_fDEE0(GM_PASS); }
GM_HLE_VOID(fn_3_CB190, A(0), MS_SIZE) { ms_fDF60(GM_PASS); }
GM_HLE_VOID(fn_3_CB240, A(0), MS_SIZE) { ms_fE010(GM_PASS); }
GM_HLE_VOID(fn_3_CB340, A(0), MS_SIZE) { ms_fE110(GM_PASS); }
GM_HLE_VOID(fn_3_CB3C0, A(0), MS_SIZE) { ms_fE190(GM_PASS); }
GM_HLE_VOID(fn_3_CB450, A(0), MS_SIZE) { ms_fE220(GM_PASS); }
GM_HLE_VOID(fn_3_CB4E0, A(0), MS_SIZE) { ms_fE2B0(GM_PASS); }
GM_HLE_VOID(fn_3_CB5A0, A(0), MS_SIZE) { ms_fE370(GM_PASS); }
GM_HLE_INT (fn_3_CB700, A(0), MS_SIZE) { ms_create(GM_PASS); }
GM_HLE_INT (fn_3_CB8A0, A(0), MS_SIZE) { ms_execute(GM_PASS); }
GM_HLE_INT (fn_3_CB9C0, A(0), MS_SIZE) { ms_draw(GM_PASS); }
GM_HLE_INT (fn_3_CBB10, A(0), MS_SIZE) { ms_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_CBB20, A(0), MS_SIZE) { ms_isOutOfView(GM_PASS); }
GM_HLE_VOID(fn_3_CBB80, A(0), MS_SIZE) { ms_Normal_VsEnHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_CC060, A(0), MS_SIZE) { ms_Normal_VsPlHitCheck(GM_PASS); }
GM_HLE_VOID(fn_3_CC110, A(0), MS_SIZE) { ms_Normal_VsYoshiHitCheck(GM_PASS); }
GM_HLE_INT (fn_3_CC1A0, A(0), MS_SIZE) { ms_hitCallback_Ice(GM_PASS); }
GM_HLE_VOID(fn_3_CC260, A(0), MS_SIZE) { ms_initializeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_CC2B0, A(0), MS_SIZE) { ms_finalizeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_CC2C0, A(0), MS_SIZE) { ms_executeState_DieFumi(GM_PASS); }
GM_HLE_VOID(fn_3_CC310, A(0), MS_SIZE) { ms_initializeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_CC360, A(0), MS_SIZE) { ms_finalizeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_CC370, A(0), MS_SIZE) { ms_executeState_DieFall(GM_PASS); }
GM_HLE_VOID(fn_3_CC3C0, A(0), MS_SIZE) { ms_initializeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_CC420, A(0), MS_SIZE) { ms_finalizeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_CC430, A(0), MS_SIZE) { ms_executeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_CC620, A(0), MS_SIZE) { ms_initializeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_CC640, A(0), MS_SIZE) { ms_finalizeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_CC650, A(0), MS_SIZE) { ms_executeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_CC7E0, A(0), MS_SIZE) { ms_initializeState_Slave(GM_PASS); }
GM_HLE_VOID(fn_3_CC7F0, A(0), MS_SIZE) { ms_finalizeState_Slave(GM_PASS); }
GM_HLE_VOID(fn_3_CC800, A(0), MS_SIZE) { ms_executeState_Slave(GM_PASS); }
GM_HLE_VOID(fn_3_CCA90, A(0), MS_SIZE) { ms_initializeState_PanicRun(GM_PASS); }
GM_HLE_VOID(fn_3_CCB00, A(0), MS_SIZE) { ms_finalizeState_PanicRun(GM_PASS); }
GM_HLE_VOID(fn_3_CCB10, A(0), MS_SIZE) { ms_executeState_PanicRun(GM_PASS); }
GM_HLE_VOID(fn_3_CCCC0, A(0), MS_SIZE) { ms_initializeState_PanicTurn(GM_PASS); }
GM_HLE_VOID(fn_3_CCD20, A(0), MS_SIZE) { ms_finalizeState_PanicTurn(GM_PASS); }
GM_HLE_VOID(fn_3_CCD30, A(0), MS_SIZE) { ms_executeState_PanicTurn(GM_PASS); }
GM_HLE_INT (fn_3_CCEA0, A(0), MS_SIZE) { ms_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_CCF30, MS_SID_BASE, MS_SID_LEN) { ms_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_CD5B0, A(0), MS_SIZE) { ms_superID_DieFall(GM_PASS); }
GM_HLE_INT (fn_3_CD5C0, A(0), MS_SIZE) { ms_superID_DieFumi(GM_PASS); }
GM_HLE_INT (fn_3_CD8B0, A(0), NNL_SIZE) { nnl_build(GM_PASS); }
GM_HLE_VOID(fn_3_CD980, A(0), NNL_SIZE) { nnl_vf2A0(GM_PASS); }
GM_HLE_VOID(fn_3_CD9F0, A(0), NNL_SIZE) { nnl_vf2A4(GM_PASS); }
GM_HLE_VOID(fn_3_CDA00, A(0), NNL_SIZE) { nnl_vf2A8(GM_PASS); }
GM_HLE_VOID(fn_3_CDA10, A(0), NNL_SIZE) { nnl_f07E0(GM_PASS); }
GM_HLE_VOID(fn_3_CDAB0, A(0), NNL_SIZE) { nnl_CreateIceActors(GM_PASS); }
GM_HLE_VOID(fn_3_CDBD0, A(0), NNL_SIZE) { nnl_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_CDD00, A(0), NNL_SIZE) { nnl_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_CDD10, A(0), NNL_SIZE) { nnl_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_CDE00, A(0), NNL_SIZE) { nnl_initializeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_CDF00, A(0), NNL_SIZE) { nnl_finalizeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_CDF10, A(0), NNL_SIZE) { nnl_executeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_CE020, A(0), NNL_SIZE) { nnl_vf298(GM_PASS); }
GM_HLE_INT (fn_3_CE030, A(0), NNL_SIZE) { nnl_isQuakeDamage(GM_PASS); }
GM_HLE_INT (fn_3_CE040, A(0), NNL_SIZE) { nnl_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_CE0E0, NNL_SID_BASE, NNL_SID_LEN) { nnl_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_CE450, A(0), NNU_SIZE) { nnu_build(GM_PASS); }
GM_HLE_VOID(fn_3_CE520, A(0), NNU_SIZE) { nnu_vf2A0(GM_PASS); }
GM_HLE_VOID(fn_3_CE580, A(0), NNU_SIZE) { nnu_vf2A4(GM_PASS); }
GM_HLE_VOID(fn_3_CE590, A(0), NNU_SIZE) { nnu_vf2A8(GM_PASS); }
GM_HLE_VOID(fn_3_CE5A0, A(0), NNU_SIZE) { nnu_f1370(GM_PASS); }
GM_HLE_VOID(fn_3_CE650, A(0), NNU_SIZE) { nnu_CreateIceActors(GM_PASS); }
GM_HLE_VOID(fn_3_CE770, A(0), NNU_SIZE) { nnu_vf298(GM_PASS); }
GM_HLE_VOID(fn_3_CE810, A(0), NNU_SIZE) { nnu_initializeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_CE940, A(0), NNU_SIZE) { nnu_finalizeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_CE950, A(0), NNU_SIZE) { nnu_executeState_Move(GM_PASS); }
GM_HLE_VOID(fn_3_CEA80, A(0), NNU_SIZE) { nnu_initializeState_Turn_St(GM_PASS); }
GM_HLE_VOID(fn_3_CEBB0, A(0), NNU_SIZE) { nnu_finalizeState_Turn_St(GM_PASS); }
GM_HLE_VOID(fn_3_CEBC0, A(0), NNU_SIZE) { nnu_executeState_Turn_St(GM_PASS); }
GM_HLE_VOID(fn_3_CEC30, A(0), NNU_SIZE) { nnu_initializeState_Turn_Ed(GM_PASS); }
GM_HLE_VOID(fn_3_CED40, A(0), NNU_SIZE) { nnu_finalizeState_Turn_Ed(GM_PASS); }
GM_HLE_VOID(fn_3_CED50, A(0), NNU_SIZE) { nnu_executeState_Turn_Ed(GM_PASS); }
GM_HLE_VOID(fn_3_CEED0, A(0), NNU_SIZE) { nnu_vf28C(GM_PASS); }
GM_HLE_VOID(fn_3_CEEE0, A(0), NNU_SIZE) { nnu_vf294(GM_PASS); }
GM_HLE_VOID(fn_3_CEF30, A(0), NNU_SIZE) { nnu_vf290(GM_PASS); }
GM_HLE_INT (fn_3_CEF40, A(0), NNU_SIZE) { nnu_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_CEFE0, NNU_SID_BASE, NNU_SID_LEN) { nnu_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_CF420, A(0), NNU_SIZE) { nnu_superID_NetMove(GM_PASS); }
GM_HLE_INT (fn_3_CF710, A(0), NK_SIZE) { nk_build(GM_PASS); }
GM_HLE_VOID(fn_3_CF820, A(0), NK_SIZE) { nk_f25F0(GM_PASS); }
GM_HLE_INT (fn_3_CF860, A(0), NK_SIZE) { nk_create(GM_PASS); }
GM_HLE_VOID(fn_3_CFB30, A(0), NK_SIZE) { nk_createModel(GM_PASS); }
GM_HLE_VOID(fn_3_CFC80, A(0), NK_SIZE) { nk_vf324(GM_PASS); }
GM_HLE_VOID(fn_3_CFC90, A(0), NK_SIZE) { nk_vf320(GM_PASS); }
GM_HLE_INT (fn_3_CFD70, A(0), NK_SIZE) { nk_preExecute(GM_PASS); }
GM_HLE_INT (fn_3_CFE50, A(0), NK_SIZE) { en13_test_hook(GM_PASS); nk_execute(GM_PASS); }
GM_HLE_INT (fn_3_CFF80, A(0), NK_SIZE) { nk_draw(GM_PASS); }
GM_HLE_INT (fn_3_D0020, A(0), NK_SIZE) { nk_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_D00B0, A(0), NK_SIZE) { nk_vf32C(GM_PASS); }
GM_HLE_VOID(fn_3_D00C0, A(0), NK_SIZE) { nk_onUnitKind3(GM_PASS); }
GM_HLE_VOID(fn_3_D0150, A(0), NK_SIZE) { nk_f2F20(GM_PASS); }
GM_HLE_VOID(fn_3_D01D0, A(0), NK_SIZE) { nk_vf314(GM_PASS); }
GM_HLE_VOID(fn_3_D0330, A(0), NK_SIZE) { nk_vf318(GM_PASS); }
GM_HLE_VOID(fn_3_D0350, A(0), NK_SIZE) { nk_vf310(GM_PASS); }
GM_HLE_VOID(fn_3_D0440, A(0), NK_SIZE) { nk_vf330(GM_PASS); }
GM_HLE_VOID(fn_3_D0460, A(0), NK_SIZE) { nk_vf2F4(GM_PASS); }
GM_HLE_VOID(fn_3_D0500, A(0), NK_SIZE) { nk_vf2C8(GM_PASS); }
GM_HLE_VOID(fn_3_D0590, A(0), NK_SIZE) { nk_vf308(GM_PASS); }
GM_HLE_VOID(fn_3_D05A0, A(0), NK_SIZE) { nk_turnFrom(GM_PASS); }
GM_HLE_VOID(fn_3_D0650, A(0), NK_SIZE) { nk_f3420(GM_PASS); }
GM_HLE_VOID(fn_3_D06E0, A(0), NK_SIZE) { nk_vf30C(GM_PASS); }
GM_HLE_VOID(fn_3_D0770, A(0), NK_SIZE) { nk_vf2E4(GM_PASS); }
GM_HLE_VOID(fn_3_D0810, A(0), NK_SIZE) { nk_vf304(GM_PASS); }
GM_HLE_VOID(fn_3_D0830, A(0), NK_SIZE) { nk_setPosZ(GM_PASS); }
GM_HLE_VOID(fn_3_D0870, A(0), NK_SIZE) { nk_checkSideUnits(GM_PASS); }
GM_HLE_VOID(fn_3_D09A0, A(0), NK_SIZE) { nk_vf31C(GM_PASS); }
GM_HLE_VOID(fn_3_D09C0, A(0), NK_SIZE) { nk_CreateIceActors(GM_PASS); }
GM_HLE_VOID(fn_3_D0B80, A(0), NK_SIZE) { nk_vf2CC(GM_PASS); }
GM_HLE_VOID(fn_3_D0B9C, A(0), NK_SIZE) { nk_f396C(GM_PASS); }
GM_HLE_VOID(fn_3_D0BA0, A(0), NK_SIZE) { nk_vf23C(GM_PASS); }
GM_HLE_VOID(fn_3_D0CB0, A(0), NK_SIZE) { nk_vf240(GM_PASS); }
GM_HLE_VOID(fn_3_D0D10, A(0), NK_SIZE) { nk_getActor121Float(GM_PASS); }
GM_HLE_VOID(fn_3_D0D50, A(0), NK_SIZE) { nk_setAnim(GM_PASS); }
GM_HLE_VOID(fn_3_D0DC0, A(0), NK_SIZE) { nk_f3B90(GM_PASS); }
GM_HLE_VOID(fn_3_D0E30, A(0), NK_SIZE) { nk_groundAhead(GM_PASS); }
GM_HLE_VOID(fn_3_D0F20, A(0), NK_SIZE) { nk_landEffect(GM_PASS); }
GM_HLE_VOID(fn_3_D0FB0, A(0), NK_SIZE) { nk_initializeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_D1140, A(0), NK_SIZE) { nk_finalizeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_D1150, A(0), NK_SIZE) { nk_executeState_Walk(GM_PASS); }
GM_HLE_VOID(fn_3_D1330, A(0), NK_SIZE) { nk_vf2A4(GM_PASS); }
GM_HLE_VOID(fn_3_D13A0, A(0), NK_SIZE) { nk_vf2AC(GM_PASS); }
GM_HLE_VOID(fn_3_D1400, A(0), NK_SIZE) { nk_vf2A8(GM_PASS); }
GM_HLE_VOID(fn_3_D14C0, A(0), NK_SIZE) { nk_vf2BC(GM_PASS); }
GM_HLE_VOID(fn_3_D1510, A(0), NK_SIZE) { nk_vf2C4(GM_PASS); }
GM_HLE_VOID(fn_3_D1520, A(0), NK_SIZE) { nk_vf2C0(GM_PASS); }
GM_HLE_VOID(fn_3_D1570, A(0), NK_SIZE) { nk_initializeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_D15A0, A(0), NK_SIZE) { nk_finalizeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_D15B0, A(0), NK_SIZE) { nk_executeState_Turn(GM_PASS); }
GM_HLE_VOID(fn_3_D1670, A(0), NK_SIZE) { nk_initializeState_WindTurn(GM_PASS); }
GM_HLE_VOID(fn_3_D16A0, A(0), NK_SIZE) { nk_finalizeState_WindTurn(GM_PASS); }
GM_HLE_VOID(fn_3_D16B0, A(0), NK_SIZE) { nk_executeState_WindTurn(GM_PASS); }
GM_HLE_VOID(fn_3_D1770, A(0), NK_SIZE) { nk_initializeState_BlockAppear(GM_PASS); }
GM_HLE_VOID(fn_3_D17C0, A(0), NK_SIZE) { nk_finalizeState_BlockAppear(GM_PASS); }
GM_HLE_VOID(fn_3_D17D0, A(0), NK_SIZE) { nk_executeState_BlockAppear(GM_PASS); }
GM_HLE_VOID(fn_3_D17F4, A(0), NK_SIZE) { nk_f45C4(GM_PASS); }
GM_HLE_VOID(fn_3_D1800, A(0), NK_SIZE) { nk_initializeState_SpitOut_Ready(GM_PASS); }
GM_HLE_VOID(fn_3_D1820, A(0), NK_SIZE) { nk_finalizeState_SpitOut_Ready(GM_PASS); }
GM_HLE_VOID(fn_3_D1830, A(0), NK_SIZE) { nk_executeState_SpitOut_Ready(GM_PASS); }
GM_HLE_VOID(fn_3_D18D0, A(0), NK_SIZE) { nk_initializeState_BgmDance(GM_PASS); }
GM_HLE_VOID(fn_3_D1950, A(0), NK_SIZE) { nk_finalizeState_BgmDance(GM_PASS); }
GM_HLE_VOID(fn_3_D1960, A(0), NK_SIZE) { nk_executeState_BgmDance(GM_PASS); }
GM_HLE_VOID(fn_3_D1A30, A(0), NK_SIZE) { nk_initializeState_BgmDanceEd(GM_PASS); }
GM_HLE_VOID(fn_3_D1AB0, A(0), NK_SIZE) { nk_finalizeState_BgmDanceEd(GM_PASS); }
GM_HLE_VOID(fn_3_D1AC0, A(0), NK_SIZE) { nk_executeState_BgmDanceEd(GM_PASS); }
GM_HLE_VOID(fn_3_D1BA0, A(0), NK_SIZE) { nk_headNodeCallback(GM_PASS); }
GM_HLE_VOID(fn_3_D1C40, A(0), NK_SIZE) { nk_vf244(GM_PASS); }
GM_HLE_VOID(fn_3_D1C50, A(0), NK_SIZE) { nk_vf328(GM_PASS); }
GM_HLE_VOID(fn_3_D1C60, A(0), NK_SIZE) { nk_vf2F8(GM_PASS); }
GM_HLE_VOID(fn_3_D1CD0, A(0), NK_SIZE) { nk_vf2E0(GM_PASS); }
GM_HLE_VOID(fn_3_D1CF0, A(0), NK_SIZE) { nk_vf300(GM_PASS); }
GM_HLE_VOID(fn_3_D1D00, A(0), NK_SIZE) { nk_vf2D0(GM_PASS); }
GM_HLE_VOID(fn_3_D1D80, A(0), NK_SIZE) { nk_vf5C(GM_PASS); }
GM_HLE_INT (fn_3_D1D90, A(0), NK_SIZE) { nk_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_D1E60, NK_SID_BASE, NK_SID_LEN) { nk_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_D2630, A(0), NK_SIZE) { nk_superID_WakeupTurn(GM_PASS); }
GM_HLE_INT (fn_3_D2640, A(0), NK_SIZE) { nk_superID_Wakeup(GM_PASS); }
GM_HLE_INT (fn_3_D2930, A(0), OD_SIZE) { od_build(GM_PASS); }
GM_HLE_VOID(fn_3_D29D0, A(0), OD_SIZE) { od_vf288(GM_PASS); }
GM_HLE_VOID(fn_3_D2A90, A(0), OD_SIZE) { od_vf28C(GM_PASS); }
GM_HLE_VOID(fn_3_D2B10, A(0), OD_SIZE) { od_vf290(GM_PASS); }
GM_HLE_VOID(fn_3_D2B30, A(0), OD_SIZE) { od_vf298(GM_PASS); }
GM_HLE_VOID(fn_3_D2B50, A(0), OD_SIZE) { od_vf29C(GM_PASS); }
GM_HLE_VOID(fn_3_D2B90, A(0), OD_SIZE) { od_vf2A4(GM_PASS); }
GM_HLE_VOID(fn_3_D2BD0, A(0), OD_SIZE) { od_vf2B0(GM_PASS); }
GM_HLE_VOID(fn_3_D2C20, A(0), OD_SIZE) { od_vf2A8(GM_PASS); }
GM_HLE_VOID(fn_3_D2C70, A(0), OD_SIZE) { od_vf2A0(GM_PASS); }
GM_HLE_VOID(fn_3_D2CC0, A(0), OD_SIZE) { od_vf284(GM_PASS); }
GM_HLE_VOID(fn_3_D2CD0, A(0), OD_SIZE) { od_vf280(GM_PASS); }
GM_HLE_INT (fn_3_D2D20, A(0), OD_SIZE) { od_dtor(GM_PASS); }
GM_HLE_INT (fn_3_D2DB0, A(0), OB_SIZE) { ob_build(GM_PASS); }
GM_HLE_INT (fn_3_D2E40, A(0), OB_SIZE) { ob_buildHatenaB(GM_PASS); }
GM_HLE_INT (fn_3_D2ED0, A(0), OB_SIZE) { ob_buildRenga(GM_PASS); }
GM_HLE_INT (fn_3_D2F60, A(0), OB_SIZE) { ob_buildClear(GM_PASS); }
GM_HLE_INT (fn_3_D2FF0, A(0), OB_SIZE) { ob_buildHatenaLine(GM_PASS); }
GM_HLE_INT (fn_3_D3080, A(0), OB_SIZE) { ob_buildRengaLine(GM_PASS); }
GM_HLE_INT (fn_3_D3110, A(0), OB_SIZE) { ob_create(GM_PASS); }
GM_HLE_INT (fn_3_D38A0, A(0), OB_SIZE) { ob_execute(GM_PASS); }
GM_HLE_INT (fn_3_D3AC0, A(0), OB_SIZE) { ob_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_D3B20, A(0), OB_SIZE) { ob_f68F0(GM_PASS); }
GM_HLE_VOID(fn_3_D3BF0, A(0), OB_SIZE) { ob_f69C0(GM_PASS); }
GM_HLE_VOID(fn_3_D3C60, A(0), OB_SIZE) { ob_hitResult(GM_PASS); }
GM_HLE_VOID(fn_3_D3F10, A(0), OB_SIZE) { ob_hitFromSide(GM_PASS); }
GM_HLE_VOID(fn_3_D4130, A(0), OB_SIZE) { ob_checkItem10(GM_PASS); }
GM_HLE_VOID(fn_3_D41C0, A(0), OB_SIZE) { ob_itemAdjust(GM_PASS); }
GM_HLE_VOID(fn_3_D41E4, A(0), OB_SIZE) { ob_f6FB4(GM_PASS); }
GM_HLE_VOID(fn_3_D41F0, A(0), OB_SIZE) { ob_spawnItem(GM_PASS); }
GM_HLE_VOID(fn_3_D4330, A(0), OB_SIZE) { ob_afterBounce(GM_PASS); }
GM_HLE_VOID(fn_3_D44D0, A(0), OB_SIZE) { ob_calledWhenDownMoveDiffEndExecutes(GM_PASS); }
GM_HLE_VOID(fn_3_D44F0, A(0), OB_SIZE) { ob_f72C0(GM_PASS); }
GM_HLE_VOID(fn_3_D45D0, A(0), OB_SIZE) { ob_f73A0(GM_PASS); }
GM_HLE_VOID(fn_3_D46B0, A(0), OB_SIZE) { ob_calledWhenUpMoveDiffExecutes(GM_PASS); }
GM_HLE_VOID(fn_3_D46C0, A(0), OB_SIZE) { ob_calledWhenDownMoveDiffExecutes(GM_PASS); }
GM_HLE_VOID(fn_3_D46D0, A(0), OB_SIZE) { ob_initializeState_SerchRailID(GM_PASS); }
GM_HLE_VOID(fn_3_D46E0, A(0), OB_SIZE) { ob_finalizeState_SerchRailID(GM_PASS); }
GM_HLE_VOID(fn_3_D46F0, A(0), OB_SIZE) { ob_executeState_SerchRailID(GM_PASS); }
GM_HLE_VOID(fn_3_D4740, A(0), OB_SIZE) { ob_initializeState_SerchObjPolID(GM_PASS); }
GM_HLE_VOID(fn_3_D4750, A(0), OB_SIZE) { ob_finalizeState_SerchObjPolID(GM_PASS); }
GM_HLE_VOID(fn_3_D4760, A(0), OB_SIZE) { ob_executeState_SerchObjPolID(GM_PASS); }
GM_HLE_VOID(fn_3_D47B0, A(0), OB_SIZE) { ob_initializeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_D47C0, A(0), OB_SIZE) { ob_finalizeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_D47D0, A(0), OB_SIZE) { ob_executeState_Wait(GM_PASS); }
GM_HLE_VOID(fn_3_D4820, A(0), OB_SIZE) { ob_initializeState_HitWait(GM_PASS); }
GM_HLE_VOID(fn_3_D4830, A(0), OB_SIZE) { ob_finalizeState_HitWait(GM_PASS); }
GM_HLE_VOID(fn_3_D4840, A(0), OB_SIZE) { ob_executeState_HitWait(GM_PASS); }
GM_HLE_INT (fn_3_D4850, A(0), OB_SIZE) { ob_isQuakeDamage(GM_PASS); }
GM_HLE_INT (fn_3_D4860, A(0), OB_SIZE) { ob_dtor(GM_PASS); }
GM_HLE_VOID(fn_3_D4990, OB_SID_BASE, OB_SID_LEN) { ob_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_D4E50, A(0), OP_SIZE) { op_build(GM_PASS); }
GM_HLE_VOID(fn_3_D4F60, A(0), OP_SIZE) { op_f7D30(GM_PASS); }
GM_HLE_VOID(fn_3_D4FF0, A(0), OP_SIZE) { op_f7DC0(GM_PASS); }
GM_HLE_VOID(fn_3_D5060, A(0), OP_SIZE) { op_f7E30(GM_PASS); }
GM_HLE_VOID(fn_3_D50D0, A(0), OP_SIZE) { op_f7EA0(GM_PASS); }
GM_HLE_VOID(fn_3_D5170, A(0), OP_SIZE) { op_f7F40(GM_PASS); }
GM_HLE_VOID(fn_3_D51CC, A(0), OP_SIZE) { op_f7F9C(GM_PASS); }
GM_HLE_VOID(fn_3_D51D0, A(0), OP_SIZE) { op_f7FA0(GM_PASS); }
GM_HLE_VOID(fn_3_D522C, A(0), OP_SIZE) { op_f7FFC(GM_PASS); }
GM_HLE_VOID(fn_3_D5230, A(0), OP_SIZE) { op_f8000(GM_PASS); }
GM_HLE_VOID(fn_3_D52C8, A(0), OP_SIZE) { op_f8098(GM_PASS); }
GM_HLE_VOID(fn_3_D52D0, A(0), OP_SIZE) { op_f80A0(GM_PASS); }
GM_HLE_VOID(fn_3_D5300, A(0), OP_SIZE) { op_f80D0(GM_PASS); }
GM_HLE_VOID(fn_3_D5330, A(0), OP_SIZE) { op_f8100(GM_PASS); }
GM_HLE_VOID(fn_3_D5390, A(0), OP_SIZE) { op_f8160(GM_PASS); }
GM_HLE_VOID(fn_3_D53B0, A(0), OP_SIZE) { op_f8180(GM_PASS); }
GM_HLE_VOID(fn_3_D5480, A(0), OP_SIZE) { op_f8250(GM_PASS); }
GM_HLE_VOID(fn_3_D54B0, A(0), OP_SIZE) { op_f8280(GM_PASS); }
GM_HLE_VOID(fn_3_D5540, A(0), OP_SIZE) { op_f8310(GM_PASS); }
GM_HLE_VOID(fn_3_D55A0, A(0), OP_SIZE) { op_f8370(GM_PASS); }
GM_HLE_INT (fn_3_D5670, A(0), OP_SIZE) { op_create(GM_PASS); }
GM_HLE_VOID(fn_3_D5870, A(0), OP_SIZE) { op_vf280(GM_PASS); }
GM_HLE_VOID(fn_3_D5880, A(0), OP_SIZE) { op_vf28C(GM_PASS); }
GM_HLE_VOID(fn_3_D5890, A(0), OP_SIZE) { op_vf290(GM_PASS); }
GM_HLE_INT (fn_3_D58A0, A(0), OP_SIZE) { op_execute(GM_PASS); }
GM_HLE_VOID(fn_3_D59D0, A(0), OP_SIZE) { op_vf284(GM_PASS); }
GM_HLE_VOID(fn_3_D59E0, A(0), OP_SIZE) { op_callback_87B0(GM_PASS); }
GM_HLE_INT (fn_3_D59F0, A(0), OP_SIZE) { op_doDelete(GM_PASS); }
GM_HLE_VOID(fn_3_D5A40, A(0), OP_SIZE) { op_vf288(GM_PASS); }
GM_HLE_VOID(fn_3_D5A50, A(0), OP_SIZE) { op_isOutOfView(GM_PASS); }
GM_HLE_VOID(fn_3_D5B20, A(0), OP_SIZE) { op_initializeState_Still(GM_PASS); }
GM_HLE_VOID(fn_3_D5B30, A(0), OP_SIZE) { op_finalizeState_Still(GM_PASS); }
GM_HLE_VOID(fn_3_D5B40, A(0), OP_SIZE) { op_executeState_Still(GM_PASS); }
GM_HLE_VOID(fn_3_D5B50, A(0), OP_SIZE) { op_initializeState_Vanish(GM_PASS); }
GM_HLE_VOID(fn_3_D5BB0, A(0), OP_SIZE) { op_callback_8980(GM_PASS); }
GM_HLE_VOID(fn_3_D5BC0, A(0), OP_SIZE) { op_finalizeState_Vanish(GM_PASS); }
GM_HLE_VOID(fn_3_D5BE0, A(0), OP_SIZE) { op_executeState_Vanish(GM_PASS); }
GM_HLE_VOID(fn_3_D5D20, A(0), OP_SIZE) { op_initializeState_MoveNormal(GM_PASS); }
GM_HLE_VOID(fn_3_D5D30, A(0), OP_SIZE) { op_finalizeState_MoveNormal(GM_PASS); }
GM_HLE_VOID(fn_3_D5D40, A(0), OP_SIZE) { op_executeState_MoveNormal(GM_PASS); }
GM_HLE_VOID(fn_3_D5D7C, A(0), OP_SIZE) { op_f8B4C(GM_PASS); }
GM_HLE_INT (fn_3_D5D80, A(0), OP_SIZE) { op_dtor(GM_PASS); }
GM_HLE_INT (fn_3_D5E60, A(0), OP_SIZE) { op_draw(GM_PASS); }
GM_HLE_VOID(fn_3_D5E90, OP_SID_BASE, OP_SID_LEN) { op_staticInit(GM_PASS); }
GM_HLE_INT (fn_3_D6290, A(0), OPN_SIZE) { opn_build(GM_PASS); }
GM_HLE_INT (fn_3_D63C0, A(0), OPN_SIZE) { opn_buildR(GM_PASS); }
GM_HLE_INT (fn_3_D64F0, A(0), OPN_SIZE) { opn_buildLR(GM_PASS); }
GM_HLE_INT (fn_3_D6670, A(0), OPN_SIZE) { opn_buildU(GM_PASS); }
GM_HLE_INT (fn_3_D6790, A(0), OPN_SIZE) { opn_buildD(GM_PASS); }
GM_HLE_INT (fn_3_D68B0, A(0), OPN_SIZE) { opn_buildUD(GM_PASS); }
GM_HLE_VOID(fn_3_D6A10, A(0), OPN_SIZE) { opn_vf284(GM_PASS); }
GM_HLE_VOID(fn_3_D6A90, A(0), OPN_SIZE) { opn_ud_vf2A4(GM_PASS); }
GM_HLE_VOID(fn_3_D6AA0, A(0), OPN_SIZE) { opn_ud_vf2A8(GM_PASS); }
GM_HLE_INT (fn_3_D6AB0, A(0), OPN_SIZE) { opn_create(GM_PASS); }
GM_HLE_VOID(fn_3_D6B10, A(0), OPN_SIZE) { opn_vf294(GM_PASS); }
GM_HLE_VOID(fn_3_D6BB0, A(0), OPN_SIZE) { opn_vf298(GM_PASS); }
GM_HLE_VOID(fn_3_D6C20, A(0), OPN_SIZE) { opn_vf2A4(GM_PASS); }
GM_HLE_VOID(fn_3_D6C70, A(0), OPN_SIZE) { opn_vf2A8(GM_PASS); }
GM_HLE_VOID(fn_3_D6CC0, A(0), OPN_SIZE) { opn_r_vf294(GM_PASS); }
GM_HLE_VOID(fn_3_D6D80, A(0), OPN_SIZE) { opn_r_vf298(GM_PASS); }
GM_HLE_VOID(fn_3_D6DE0, A(0), OPN_SIZE) { opn_r_vf2A4(GM_PASS); }
GM_HLE_VOID(fn_3_D6E60, A(0), OPN_SIZE) { opn_r_vf2A8(GM_PASS); }
GM_HLE_VOID(fn_3_D6EE0, A(0), OPN_SIZE) { opn_lr_vf294(GM_PASS); }
GM_HLE_VOID(fn_3_D6FF0, A(0), OPN_SIZE) { opn_lr_vf298(GM_PASS); }
GM_HLE_VOID(fn_3_D70B0, A(0), OPN_SIZE) { opn_lr_vf2A4(GM_PASS); }
GM_HLE_VOID(fn_3_D7170, A(0), OPN_SIZE) { opn_lr_vf2A8(GM_PASS); }
GM_HLE_VOID(fn_3_D7220, A(0), OPN_SIZE) { opn_u_vf294(GM_PASS); }
GM_HLE_VOID(fn_3_D72C0, A(0), OPN_SIZE) { opn_d_vf294(GM_PASS); }
GM_HLE_VOID(fn_3_D7380, A(0), OPN_SIZE) { opn_ud_vf294(GM_PASS); }
GM_HLE_VOID(fn_3_D7480, A(0), OPN_SIZE) { opn_ud_vf298(GM_PASS); }
GM_HLE_VOID(fn_3_D7490, A(0), OPN_SIZE) { opn_vf280(GM_PASS); }
GM_HLE_VOID(fn_3_D74F0, A(0), OPN_SIZE) { opn_ud_vf28C(GM_PASS); }
GM_HLE_VOID(fn_3_D7500, A(0), OPN_SIZE) { opn_ud_vf288(GM_PASS); }
GM_HLE_VOID(fn_3_D7540, A(0), OPN_SIZE) { opn_ud_vf2A0(GM_PASS); }
GM_HLE_VOID(fn_3_D7560, A(0), OPN_SIZE) { opn_ud_vf29C(GM_PASS); }
GM_HLE_VOID(fn_3_D7580, A(0), OPN_SIZE) { opn_d_vf28C(GM_PASS); }
GM_HLE_VOID(fn_3_D7590, A(0), OPN_SIZE) { opn_d_vf288(GM_PASS); }
GM_HLE_VOID(fn_3_D75A0, A(0), OPN_SIZE) { opn_d_vf2A0(GM_PASS); }
GM_HLE_VOID(fn_3_D75C0, A(0), OPN_SIZE) { opn_d_vf29C(GM_PASS); }
GM_HLE_VOID(fn_3_D75E0, A(0), OPN_SIZE) { opn_u_vf28C(GM_PASS); }
GM_HLE_VOID(fn_3_D75F0, A(0), OPN_SIZE) { opn_u_vf288(GM_PASS); }
GM_HLE_VOID(fn_3_D7600, A(0), OPN_SIZE) { opn_u_vf2A0(GM_PASS); }
GM_HLE_VOID(fn_3_D7620, A(0), OPN_SIZE) { opn_u_vf29C(GM_PASS); }
GM_HLE_VOID(fn_3_D7640, A(0), OPN_SIZE) { opn_lr_vf28C(GM_PASS); }
GM_HLE_VOID(fn_3_D7650, A(0), OPN_SIZE) { opn_lr_vf288(GM_PASS); }
GM_HLE_VOID(fn_3_D7690, A(0), OPN_SIZE) { opn_lr_vf2A0(GM_PASS); }
GM_HLE_VOID(fn_3_D76B0, A(0), OPN_SIZE) { opn_lr_vf29C(GM_PASS); }
GM_HLE_VOID(fn_3_D76D0, A(0), OPN_SIZE) { opn_r_vf28C(GM_PASS); }
GM_HLE_VOID(fn_3_D76E0, A(0), OPN_SIZE) { opn_r_vf288(GM_PASS); }
GM_HLE_VOID(fn_3_D76F0, A(0), OPN_SIZE) { opn_r_vf2A0(GM_PASS); }
GM_HLE_VOID(fn_3_D7710, A(0), OPN_SIZE) { opn_r_vf29C(GM_PASS); }
GM_HLE_VOID(fn_3_D7730, A(0), OPN_SIZE) { opn_vf28C(GM_PASS); }
GM_HLE_VOID(fn_3_D7740, A(0), OPN_SIZE) { opn_vf288(GM_PASS); }
GM_HLE_VOID(fn_3_D7750, A(0), OPN_SIZE) { opn_vf2A0(GM_PASS); }
GM_HLE_VOID(fn_3_D7770, A(0), OPN_SIZE) { opn_vf29C(GM_PASS); }
GM_HLE_INT (fn_3_D7790, A(0), OPN_SIZE) { opn_dtor(GM_PASS); }
GM_HLE_INT (fn_3_D7890, A(0), OPN_SIZE) { opn_r_dtor(GM_PASS); }
GM_HLE_INT (fn_3_D7990, A(0), OPN_SIZE) { opn_lr_dtor(GM_PASS); }
GM_HLE_INT (fn_3_D7AC0, A(0), OPN_SIZE) { opn_u_dtor(GM_PASS); }
GM_HLE_INT (fn_3_D7BB0, A(0), OPN_SIZE) { opn_d_dtor(GM_PASS); }
GM_HLE_INT (fn_3_D7CA0, A(0), OPN_SIZE) { opn_ud_dtor(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=en13)
   The functions that work on the object and the pointers in it alone (no calls - tail calls
   included -, no loops, no addresses of the program: the empty ones, the states' small initializes /
   finalizes, the virtuals that return a constant, the small getters and setters; chosen by a script
   over the converted bodies) over a scratch object whose words are small numbers or pointers into
   the scratch (the low 128 KB, where a small number used as a pointer lands, compared and put back
   too); a further argument the body reads is a pointer into the scratch ('P'). Run once from
   the Koopa's execute (1-20: RT_WARP=0,19,0,0, from the start). Not here: what needs the
   models, the background, the players, the sounds and the state machines. */
#define E13_SCRATCH         0x80380000u
#define E13_SCRATCH_LEN     0x5000      /* (the needles' classes are up to 0x4E48 bytes) */
#define E13_S_PTR           (E13_SCRATCH + 0x1000)
#define E13_S_PTRS          0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define E13_LOWMEM          0x80000000u /* (a small number taken as a pointer, plus its offset, lands here: compared too, and put back) */
#define E13_LOWMEM_LEN      0x20000
#define E13_ROUNDS          300
static const gm_test_t e13_tests[] = {
    GM_TEST(fn_3_C7800, 0, ""), GM_TEST(fn_3_C7B20, 0, ""), GM_TEST(fn_3_C83C0, 0, ""), GM_TEST(fn_3_C83D0, GMV_RET, ""),
    GM_TEST(fn_3_C92E0, 0, ""), GM_TEST(fn_3_C94D0, 0, ""), GM_TEST(fn_3_C9770, 0, ""), GM_TEST(fn_3_C99A0, 0, ""),
    GM_TEST(fn_3_C9C00, 0, ""), GM_TEST(fn_3_C9E10, 0, ""), GM_TEST(fn_3_CA0D0, 0, ""), GM_TEST(fn_3_CA170, 0, ""),
    GM_TEST(fn_3_CA180, 0, ""), GM_TEST(fn_3_CBB10, GMV_RET, ""), GM_TEST(fn_3_CC420, 0, ""), GM_TEST(fn_3_CC640, 0, ""),
    GM_TEST(fn_3_CC7F0, 0, ""), GM_TEST(fn_3_CCB00, 0, ""), GM_TEST(fn_3_CCD20, 0, ""), GM_TEST(fn_3_CD9F0, 0, ""),
    GM_TEST(fn_3_CDA00, 0, ""), GM_TEST(fn_3_CDD00, 0, ""), GM_TEST(fn_3_CDF00, 0, ""), GM_TEST(fn_3_CE030, GMV_RET, ""),
    GM_TEST(fn_3_CE580, 0, ""), GM_TEST(fn_3_CE590, 0, ""), GM_TEST(fn_3_CE940, 0, ""), GM_TEST(fn_3_CEBB0, 0, ""),
    GM_TEST(fn_3_CED40, 0, ""), GM_TEST(fn_3_CFC80, 0, ""), GM_TEST(fn_3_D00B0, 0, ""), GM_TEST(fn_3_D0440, 0, "P"),
    GM_TEST(fn_3_D0590, 0, ""), GM_TEST(fn_3_D0B9C, 0, ""), GM_TEST(fn_3_D1140, 0, ""), GM_TEST(fn_3_D15A0, 0, ""),
    GM_TEST(fn_3_D16A0, 0, ""), GM_TEST(fn_3_D17F4, 0, ""), GM_TEST(fn_3_D1800, 0, ""), GM_TEST(fn_3_D1820, 0, ""),
    GM_TEST(fn_3_D1950, 0, ""), GM_TEST(fn_3_D1AB0, 0, ""), GM_TEST(fn_3_D1C40, 0, ""), GM_TEST(fn_3_D1C50, 0, ""),
    GM_TEST(fn_3_D2CC0, 0, ""), GM_TEST(fn_3_D41E4, 0, ""), GM_TEST(fn_3_D46D0, 0, ""), GM_TEST(fn_3_D46E0, 0, ""),
    GM_TEST(fn_3_D4740, 0, ""), GM_TEST(fn_3_D4750, 0, ""), GM_TEST(fn_3_D47B0, 0, ""), GM_TEST(fn_3_D47C0, 0, ""),
    GM_TEST(fn_3_D4820, 0, ""), GM_TEST(fn_3_D4830, 0, ""), GM_TEST(fn_3_D4850, GMV_RET, ""), GM_TEST(fn_3_D51CC, 0, ""),
    GM_TEST(fn_3_D522C, 0, ""), GM_TEST(fn_3_D52C8, 0, ""), GM_TEST(fn_3_D5870, 0, ""), GM_TEST(fn_3_D5880, 0, ""),
    GM_TEST(fn_3_D5890, 0, ""), GM_TEST(fn_3_D59D0, 0, ""), GM_TEST(fn_3_D5A40, 0, ""), GM_TEST(fn_3_D5B20, 0, ""),
    GM_TEST(fn_3_D5B30, 0, ""), GM_TEST(fn_3_D5B40, 0, ""), GM_TEST(fn_3_D5BB0, 0, ""), GM_TEST(fn_3_D5D20, 0, ""),
    GM_TEST(fn_3_D5D30, 0, ""), GM_TEST(fn_3_D5D7C, 0, ""), GM_TEST(fn_3_D6A90, 0, ""), GM_TEST(fn_3_D6AA0, 0, ""),
    GM_TEST(fn_3_D7480, 0, ""), GM_TEST(fn_3_D74F0, 0, ""), GM_TEST(fn_3_D7540, 0, ""), GM_TEST(fn_3_D7560, 0, ""),
    GM_TEST(fn_3_D7580, 0, ""), GM_TEST(fn_3_D75A0, 0, ""), GM_TEST(fn_3_D75C0, 0, ""), GM_TEST(fn_3_D75E0, 0, ""),
    GM_TEST(fn_3_D7600, 0, ""), GM_TEST(fn_3_D7620, 0, ""), GM_TEST(fn_3_D7640, 0, ""), GM_TEST(fn_3_D7690, 0, ""),
    GM_TEST(fn_3_D76B0, 0, ""), GM_TEST(fn_3_D76D0, 0, ""), GM_TEST(fn_3_D76F0, 0, ""), GM_TEST(fn_3_D7710, 0, ""),
    GM_TEST(fn_3_D7730, 0, ""), GM_TEST(fn_3_D7750, 0, ""), GM_TEST(fn_3_D7770, 0, ""),
};
static void e13_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < E13_SCRATCH_LEN; a += 4)
        gm_set_u32(E13_SCRATCH + a, gm_rand() % 2 ? E13_SCRATCH + (gm_rand() % E13_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t e13_arg(char k) {
    if (k == 'P') return E13_S_PTR;
    return 0xDEADBEEFu;
}
static void e13_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("en13")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { E13_SCRATCH, E13_SCRATCH_LEN, E13_LOWMEM, E13_LOWMEM_LEN };
    const gm_selftest_t t = { "en13", e13_tests, (int)(sizeof e13_tests / sizeof *e13_tests), E13_ROUNDS, r, 2, e13_randomize, e13_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}

/* ================================================================== directed test (RT_TEST_EN13)
   RT_TEST_EN13="<frame>:<profile>:<param, hex>:<dx>:<dy>[:<arc>][;...]" (inert without the variable):
   actors of this row created beside player 1 once the game has shown <frame> frames, from
   the Koopa's execute (EN_NOKONOKO: so in 1-20, RT_WARP=0,19,0,0, every frame from the start,
   once per Koopa alive) - at
   player 1's position plus (dx, dy), layer 0, through dStageActor_c::create as a course's own
   actors are. <arc>: an Object archive the actor needs and the course does not load, queued first
   (dResMng_c's QueueArcLoad) and waited for. For the actors outside their own courses (and those of
   this row no stock input reaches). Its wrapper is the Koopa's execute: leave fn_3_CFE50 out of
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
static void e13_spawn(GM_CTX) {
    static int n = -1;
    static ts_spawn_t t[TS_MAX];
    static uint32_t buf;
    if (n < 0) {
        n = 0;
        const char *e = getenv("RT_TEST_EN13");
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
            rt_log("test", "RT_TEST_EN13: the archive %s queued", s->arc);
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
        rt_log("test", "RT_TEST_EN13: profile %u (param %08X) created at %.1f, %.1f: %08X", s->prof, s->param,
               gm_f32(buf + TS_BUF_POS), gm_f32(buf + TS_BUF_POS + 4), a);
        s->state = TS_DONE;
    }
}
/* (the Koopa's execute runs them first: the self-test once, the spawns every frame; the
   registers are put back for the execute) */
static void en13_test_hook(GM_CTX) {
    const ppc_context keep = *ctx;
    e13_selftest(GM_PASS);
    e13_spawn(GM_PASS);
    *ctx = keep;
}
