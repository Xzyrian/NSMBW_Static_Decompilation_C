/* gm_en_base_2.c - the enemy base classes in the main program (2/3): daEnDfpakkun_c,
 * daEnDoor_c, daEnDpakkun_c / daEnDpakkunBase_c, daEnJimenPakkunBase_c, daEnKuriboBase_c and
 * daEnLkuriboBase_c, E2 0x800281C0-0x80035320 - the game's own code (track B, gm.h, docs/DECOMP.md;
 * STOCK.md stage 6; HANDOFF_dol-en-base-2.md). 366 functions, all recompiled only before.
 * Not here: the StateID template copies in the range (gm_state_ids.c, 45); the three
 * sStateStateMgr_c / sStateMgr_c <dActorMultiState_c ...> methods (getMainStateID 0x80029580,
 * getStateID 0x80029590, refreshState 0x80034700: their mangled names are no C identifier for
 * hle_funcs.txt - left recompiled); and three weak copies whose names the RELs' symbol maps also
 * have (m3d::banm_c::play, m3d::anmChrBlend_c::getType, m3d::anmChr_c::getType: hle_funcs.txt lists
 * by name, so listing one would replace the REL copies too - left recompiled).
 *
 * Names: the symbol map's (config/symbols.txt) where it has them; the rest by address
 * (eb2_<5 hex>), each with what it calls. The section headers are the classes by their extents
 * (HANDOFF_dol-scope.md: the units' vtables and StateIDs). Data addresses are #defines named from
 * the symbol map, the vtables by their functions' class, the strings by their text, the rest
 * D_<address>; float constants from the DOL as F_<value> (D_ for doubles). Field offsets stay
 * numbers.
 *
 * Converted from the recompiled bodies by a script, the branches restructured by a second one (no
 * PowerPC-branch gotos: if / else, switch for the jump tables, for (;;) loops with GM_LOOP() on
 * every edge the PowerPC code branches back on, do { } while (0) blocks for merge points, a skip
 * flag where a jump leaves two constructs at once); 0x8002DE80 (its frame made after two loads)
 * written by hand with GM_FRAME. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other
 * natives. */
#include "gm_i2.h"
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

#define F(n)        ctx->f[n].d
#define LFS(n, a)   (F(n) = ctx->ps1[n] = ldfs(base, (a)))      /* lfs: both halves */
#define STFS(a, n)  stfs(base, (a), F(n))
#define FS(n, v)    (F(n) = ctx->ps1[n] = frsp(v))              /* single-precision arithmetic: both halves */
#define GM_HA(a)    (((a) + 0x8000u) & 0xFFFF0000u)               /* lis: an address's high half (addi's low half signed) */

/* ---- addresses: functions, vtables, strings, data */
#define FN_D_ICE_INFO_DT                     0x80024C20u /* dIceInfo::__dt (a function) */
#define FN_8002A7A0                          0x8002A7A0u /* fn_8002A7A0 (a function) */
#define FN_8002BCC0                          0x8002BCC0u /* fn_8002BCC0 (a function) */
#define FN_8002C7F0                          0x8002C7F0u /* fn_8002C7F0 (a function) */
#define FN_8002EC10                          0x8002EC10u /* fn_8002EC10 (a function) */
#define FN_80030E90                          0x80030E90u /* fn_80030E90 (a function) */
#define FN_80032E90                          0x80032E90u /* fn_80032E90 (a function) */
#define FN_80035380                          0x80035380u /* fn_80035380 (a function) */
#define D_802EE4F0                           0x802EE4F0u /* (.rodata) */
#define D_802EE500                           0x802EE500u /* (.rodata) */
#define D_802EE538                           0x802EE538u /* (.rodata) */
#define D_802EE558                           0x802EE558u /* (.rodata) */
#define D_802EE578                           0x802EE578u /* (.rodata) */
#define D_802EE598                           0x802EE598u /* (.rodata) */
#define D_802EE5A4                           0x802EE5A4u /* (.rodata) */
#define D_802EE5C8                           0x802EE5C8u /* (.rodata) */
#define D_802EE5E8                           0x802EE5E8u /* (.rodata) */
#define D_802EE608                           0x802EE608u /* (.rodata) */
#define D_802EE630                           0x802EE630u /* (.rodata) */
#define D_802EE650                           0x802EE650u /* (.rodata) */
#define D_802EE678                           0x802EE678u /* (.rodata) */
#define D_802EE698                           0x802EE698u /* (.rodata) */
#define STR_80303068                         0x80303068u /* "g3d/pakkun.brres" */
#define STR_8030307C                         0x8030307Cu /* "dokan_fire_st" */
#define STR_80303090                         0x80303090u /* "dokan_fire_neck" */
#define STR_803030A0                         0x803030A0u /* "dokan_fire_wait" */
#define STR_803030B0                         0x803030B0u /* "dokan_fire_attack" */
#define STR_803030C4                         0x803030C4u /* "dokan_attack" */
#define STR_803030D4                         0x803030D4u /* "dokan_freeze" */
#define STR_803030E4                         0x803030E4u /* "dead_ice" */
#define STR_803030F0                         0x803030F0u /* "dead_leaf" */
#define VT_DEN_C_803030FC                    0x803030FCu /* the vtable of dEn_c (by its functions) */
#define VT_M3D_BANM_C                        0x803033F0u /* the vtable of m3d::banm_c (by its functions) */
#define M3D_ANM_CHR_C_VT                     0x80303408u /* m3d::anmChr_c::__vt */
#define VT_DSTATEBASE_C                      0x803035DCu /* the vtable of dStateBase_c (by its functions) */
#define STR_80303648                         0x80303648u /* "Wm_en_obakedoor" */
#define VT_DSTATEBASE_C_80303A4C             0x80303A4Cu /* the vtable of dStateBase_c (by its functions) */
#define STR_80303A80                         0x80303A80u /* "dokan_attack" */
#define STR_80303A90                         0x80303A90u /* "dead_leaf" */
#define VT_DSTATEBASE_C_80303E90             0x80303E90u /* the vtable of dStateBase_c (by its functions) */
#define STR_80303EF8                         0x80303EF8u /* "g3d/pakkun.brres" */
#define STR_80303F0C                         0x80303F0Cu /* "dokan_attack" */
#define STR_80303F1C                         0x80303F1Cu /* "Wm_en_burst_m" */
#define STR_80303F2C                         0x80303F2Cu /* "dokan_freeze" */
#define STR_80303F3C                         0x80303F3Cu /* "dead_ice" */
#define VT_DEN_C                             0x80303F48u /* the vtable of dEn_c (by its functions) */
#define VT_80304228                          0x80304228u /* a vtable (its functions unnamed) */
#define VT_DSTATEBASE_C_803043F8             0x803043F8u /* the vtable of dStateBase_c (by its functions) */
#define STR_80304460                         0x80304460u /* "g3d/pakkun.brres" */
#define STR_80304474                         0x80304474u /* "dead_leaf" */
#define STR_80304480                         0x80304480u /* "dead_ice" */
#define VT_DSTATEBASE_C_80304880             0x80304880u /* the vtable of dStateBase_c (by its functions) */
#define STR_803048E8                         0x803048E8u /* "g3d/kuribo.brres" */
#define STR_80304900                         0x80304900u /* "Wm_en_quicksand" */
#define STR_80304910                         0x80304910u /* "Wm_en_sndlandsmk_s" */
#define STR_80304924                         0x80304924u /* "Wm_en_landsmoke_s" */
#define VT_DSTATEBASE_C_80304D40             0x80304D40u /* the vtable of dStateBase_c (by its functions) */
#define D_80304DA8                           0x80304DA8u /* (.data) */
#define STR_80304DB4                         0x80304DB4u /* "g3d/kuriboBig.brres" */
#define STR_80304DC8                         0x80304DC8u /* "kuriboBig" */
#define STR_80304DD4                         0x80304DD4u /* "leg_left" */
#define STR_80304DE0                         0x80304DE0u /* "leg_right" */
#define D_80304DEC                           0x80304DECu /* (.data) */
#define D_80304DF8                           0x80304DF8u /* (.data) */
#define VT_DSTATEBASE_C_803052A8             0x803052A8u /* the vtable of dStateBase_c (by its functions) */
#define M3D_BANM_C_VT                        0x803295D8u /* m3d::banm_c::__vt */
#define M_EF_LEVEL_EFFECT_C_VT               0x80329958u /* mEf::levelEffect_c::__vt */
#define D_80352E20                           0x80352E20u /* (.bss) */
#define D_80352E2C                           0x80352E2Cu /* (.bss) */
#define D_80352E6C                           0x80352E6Cu /* (.bss) */
#define D_80352EAC                           0x80352EACu /* (.bss) */
#define D_80352EEC                           0x80352EECu /* (.bss) */
#define D_80352FA0                           0x80352FA0u /* (.bss) */
#define D_80352FC0                           0x80352FC0u /* (.bss) */
#define D_80352FD0                           0x80352FD0u /* (.bss) */
#define D_80353010                           0x80353010u /* (.bss) */
#define D_80353050                           0x80353050u /* (.bss) */
#define D_80353090                           0x80353090u /* (.bss) */
#define D_803530D0                           0x803530D0u /* (.bss) */
#define D_80353100                           0x80353100u /* (.bss) */
#define D_8035310C                           0x8035310Cu /* (.bss) */
#define D_8035314C                           0x8035314Cu /* (.bss) */
#define D_8035318C                           0x8035318Cu /* (.bss) */
#define D_803531CC                           0x803531CCu /* (.bss) */
#define D_80353200                           0x80353200u /* (.bss) */
#define D_80353220                           0x80353220u /* (.bss) */
#define D_8035324C                           0x8035324Cu /* (.bss) */
#define D_8035328C                           0x8035328Cu /* (.bss) */
#define D_803532CC                           0x803532CCu /* (.bss) */
#define D_8035330C                           0x8035330Cu /* (.bss) */
#define D_8035334C                           0x8035334Cu /* (.bss) */
#define D_8035338C                           0x8035338Cu /* (.bss) */
#define D_803533C0                           0x803533C0u /* (.bss) */
#define D_803533E0                           0x803533E0u /* (.bss) */
#define D_8035346C                           0x8035346Cu /* (.bss) */
#define D_803534AC                           0x803534ACu /* (.bss) */
#define D_803534E0                           0x803534E0u /* (.bss) */
#define D_803534EC                           0x803534ECu /* (.bss) */
#define D_8035352C                           0x8035352Cu /* (.bss) */
#define D_8035356C                           0x8035356Cu /* (.bss) */
#define D_803535E0                           0x803535E0u /* (.bss) */
#define D_803535EC                           0x803535ECu /* (.bss) */
#define D_8035362C                           0x8035362Cu /* (.bss) */
#define D_8035366C                           0x8035366Cu /* (.bss) */
#define D_803536EC                           0x803536ECu /* (.bss) */
#define D_EN_C_STATE_ID_DIE_OTHER            0x80357D74u /* dEn_c::StateID_DieOther */
#define D_80358004                           0x80358004u /* (.bss) */
#define D_STATE_BASE_C_M_NO_STATE            0x80377A04u /* dStateBase_c::mNoState */
#define M_HEAP_GAME_HEAPS                    0x80377C48u /* mHeap::gameHeaps */
#define STR_80427858                         0x80427858u /* "pakkun" */
#define STR_80427860                         0x80427860u /* "pakkun" */
#define STR_80427868                         0x80427868u /* "pakkun" */
#define STR_80427870                         0x80427870u /* "attack" */
#define STR_80427878                         0x80427878u /* "damage" */
#define STR_80427880                         0x80427880u /* "freeze" */
#define STR_80427888                         0x80427888u /* "dead" */
#define STR_80427890                         0x80427890u /* "kuribo" */
#define STR_80427898                         0x80427898u /* "walk" */
#define STR_804278A0                         0x804278A0u /* "damage" */
#define STR_804278A8                         0x804278A8u /* "walk" */
#define STR_804278B0                         0x804278B0u /* "brow" */
#define STR_804278B8                         0x804278B8u /* "damage" */
#define STR_804278C0                         0x804278C0u /* "split" */
#define D_80429C58                           0x80429C58u /* (.sbss) */
#define D_80429C60                           0x80429C60u /* (.sbss) */
#define D_80429C68                           0x80429C68u /* (.sbss) */
#define D_ACTOR_MNG_C_M_INSTANCE             0x80429D40u /* dActorMng_c::m_instance */
#define D_AUDIO_G_P_SND_OBJ_EMY              0x80429D5Cu /* dAudio::g_pSndObjEmy */
#define D_AUDIO_G_P_SND_OBJ_MAP              0x80429D60u /* dAudio::g_pSndObjMap */
#define D_BG_PARAMETER_C_MS_INSTANCE_P       0x80429E00u /* dBgParameter_c::ms_Instance_p */
#define D_ENEMY_MNG_C_M_INSTANCE             0x80429F10u /* dEnemyMng_c::m_instance */
#define D_80429FB0                           0x80429FB0u /* (.sbss) */
#define DVDCLASS                             0x8042A038u /* DVDClass */
#define D_SCORE_MNG_C_M_INSTANCE             0x8042A050u /* dScoreMng_c::m_instance */
#define D_SC_STAGE_C_M_EXE_FRAME             0x8042A200u /* dScStage_c::m_exeFrame */
#define D_8042B3A0                           0x8042B3A0u /* (.sdata2) */
#define D_8042B3A8                           0x8042B3A8u /* (.sdata2) */
#define D_8042B3F8                           0x8042B3F8u /* (.sdata2) */
#define D_8042B450                           0x8042B450u /* (.sdata2) */
#define D_8042B454                           0x8042B454u /* (.sdata2) */
#define D_8042B4C4                           0x8042B4C4u /* (.sdata2) */
#define D_8042BB20                           0x8042BB20u /* (.sdata2) */
#define D_8042C1A0                           0x8042C1A0u /* (.sdata2) */
#define D_8042C1A4                           0x8042C1A4u /* (.sdata2) */
#define D_8042C1B0                           0x8042C1B0u /* (.sdata2) */

/* ---- float constants (.sdata2) */
#define D_8042A310                           0x8042A310u /* None */
#define F_1_B3A4                             0x8042B3A4u /* 1.0 */
#define F_0_B3B0                             0x8042B3B0u /* 0.0 */
#define F_M1_B3B4                            0x8042B3B4u /* -1.0 */
#define F_3_B3B8                             0x8042B3B8u /* 3.0 */
#define F_90                                 0x8042B3BCu /* 90.0 */
#define F_0_00390625_B3C8                    0x8042B3C8u /* 0.00390625 */
#define F_1_B3CC                             0x8042B3CCu /* 1.0 */
#define F_0_B3D0                             0x8042B3D0u /* 0.0 */
#define F_24_B3D4                            0x8042B3D4u /* 24.0 */
#define F_32_B3D8                            0x8042B3D8u /* 32.0 */
#define F_48_B3DC                            0x8042B3DCu /* 48.0 */
#define F_2800                               0x8042B3E0u /* 2800.0 */
#define F_1_B3E8                             0x8042B3E8u /* 1.0 */
#define F_0_B3EC                             0x8042B3ECu /* 0.0 */
#define F_4_B3F0                             0x8042B3F0u /* 4.0 */
#define F_M1_B400                            0x8042B400u /* -1.0 */
#define F_M2500_B408                         0x8042B408u /* -2500.0 */
#define F_1_B40C                             0x8042B40Cu /* 1.0 */
#define F_0_B410                             0x8042B410u /* 0.0 */
#define F_16_B414                            0x8042B414u /* 16.0 */
#define F_8_B418                             0x8042B418u /* 8.0 */
#define F_6                                  0x8042B41Cu /* 6.0 */
#define F_48_B420                            0x8042B420u /* 48.0 */
#define F_1_25                               0x8042B424u /* 1.25 */
#define F_M1_25                              0x8042B428u /* -1.25 */
#define F_4_5                                0x8042B42Cu /* 4.5 */
#define F_5500_B430                          0x8042B430u /* 5500.0 */
#define F_0_2815_B434                        0x8042B434u /* 0.2815000116825104 */
#define F_12_B438                            0x8042B438u /* 12.0 */
#define F_20                                 0x8042B43Cu /* 20.0 */
#define F_24_B440                            0x8042B440u /* 24.0 */
#define F_0_8                                0x8042B444u /* 0.800000011920929 */
#define F_M384_B448                          0x8042B448u /* -384.0 */
#define F_4500_B44C                          0x8042B44Cu /* 4500.0 */
#define F_32_B460                            0x8042B460u /* 32.0 */
#define F_M32                                0x8042B464u /* -32.0 */
#define F_1_B468                             0x8042B468u /* 1.0 */
#define F_0_B46C                             0x8042B46Cu /* 0.0 */
#define F_16_B470                            0x8042B470u /* 16.0 */
#define F_M16                                0x8042B474u /* -16.0 */
#define F_M28                                0x8042B478u /* -28.0 */
#define F_28                                 0x8042B47Cu /* 28.0 */
#define F_0_5_B480                           0x8042B480u /* 0.5 */
#define F_3_B484                             0x8042B484u /* 3.0 */
#define F_8_B488                             0x8042B488u /* 8.0 */
#define F_33                                 0x8042B48Cu /* 33.0 */
#define F_12_B490                            0x8042B490u /* 12.0 */
#define F_M12                                0x8042B494u /* -12.0 */
#define F_M8                                 0x8042B498u /* -8.0 */
#define F_5500_B49C                          0x8042B49Cu /* 5500.0 */
#define F_4_B4A0                             0x8042B4A0u /* 4.0 */
#define F_2_5                                0x8042B4A4u /* 2.5 */
#define F_44                                 0x8042B4A8u /* 44.0 */
#define F_1_55                               0x8042B4ACu /* 1.5499999523162842 */
#define F_1_2                                0x8042B4B0u /* 1.2000000476837158 */
#define F_2_B4B4                             0x8042B4B4u /* 2.0 */
#define F_24_B4B8                            0x8042B4B8u /* 24.0 */
#define F_M384_B4BC                          0x8042B4BCu /* -384.0 */
#define F_4500_B4C0                          0x8042B4C0u /* 4500.0 */
#define F_M4_B4D4                            0x8042B4D4u /* -4.0 */
#define F_0_B4D8                             0x8042B4D8u /* 0.0 */
#define F_5500_B4DC                          0x8042B4DCu /* 5500.0 */
#define F_M2500_B4E0                         0x8042B4E0u /* -2500.0 */
#define F_3_B4E4                             0x8042B4E4u /* 3.0 */
#define F_2_B4E8                             0x8042B4E8u /* 2.0 */
#define F_1_B4EC                             0x8042B4ECu /* 1.0 */
#define F_8_B4F8                             0x8042B4F8u /* 8.0 */
#define F_M0_1875_B4FC                       0x8042B4FCu /* -0.1875 */
#define F_5_5                                0x8042B500u /* 5.5 */
#define F_M4_B508                            0x8042B508u /* -4.0 */
#define F_0_B50C                             0x8042B50Cu /* 0.0 */
#define F_5500_B510                          0x8042B510u /* 5500.0 */
#define F_0_00390625_B514                    0x8042B514u /* 0.00390625 */
#define F_1_B518                             0x8042B518u /* 1.0 */
#define F_0_2                                0x8042B51Cu /* 0.20000000298023224 */
#define F_0_5_B520                           0x8042B520u /* 0.5 */
#define F_0_2815_B524                        0x8042B524u /* 0.2815000116825104 */
#define F_M0_1875_B528                       0x8042B528u /* -0.1875 */
#define F_8_B52C                             0x8042B52Cu /* 8.0 */
#define F_80                                 0x8042BB08u /* 80.0 */
#define F_256                                0x8042BB0Cu /* 256.0 */
#define F_M0_24375                           0x8042C2D0u /* -0.24374999105930328 */
#define F_3_9                                0x8042C2D4u /* 3.9000000953674316 */
#define F_M4_C2D8                            0x8042C2D8u /* -4.0 */
#define F_0_CC88                             0x8042CC88u /* 0.0 */
#define F_24_CC8C                            0x8042CC8Cu /* 24.0 */

/* ---- double constants (.sdata2) */
#define D_I2F_SIGNED_B3C0                    0x8042B3C0u /* the int -> double magic (0x4330000080000000) */
#define D_I2F_SIGNED_B458                    0x8042B458u /* the int -> double magic (0x4330000080000000) */
#define D_I2F_UNSIGNED                       0x8042B4F0u /* the uint -> double magic (0x4330000000000000) */

/* ================================================================== daEnDfpakkun_c (the pipe fire piranha plants' base: EN_*_DOKAN_FPAKKUN) */

/* 0x800281C0: calls dEn_c::__ct, dHeapAllocator_c::__ct, m3d::mdl_c::__ct, m3d::fanm_c::__ct,
 * ActivePhysics::__ct, mAllocator_c::__ct; a 32-byte frame */
static void eb2_281c0(GM_CTX) {
    I2_FN(0x800281C0u);
    NV_R(28, R(3));
    BL(0x800281E4u, hle___ct__5dEn_cFv);
    R(4) = GM_HA(VT_DEN_C);
    R(3) = R(28) + 1316;
    R(4) = VT_DEN_C;
    gm_set_u32(R(28) + 96, R(4));
    BL(0x800281F8u, hle___ct__16dHeapAllocator_cFv);
    NV_R(30, 0);
    gm_set_u32(R(28) + 1344, R(30));
    R(3) = R(28) + 1348;
    BL(0x80028208u, hle___ct__Q23m3d5mdl_cFv);
    NV_R(29, R(28) + 1412);
    R(3) = R(29);
    BL(0x80028214u, hle___ct__Q23m3d6fanm_cFv);
    NV_R(31, GM_HA(M3D_ANM_CHR_C_VT));
    R(3) = R(28) + 1536;
    NV_R(31, M3D_ANM_CHR_C_VT);
    gm_set_u32(R(29) + 0, R(31));
    BL(0x80028228u, hle___ct__13ActivePhysicsFv);
    R(3) = GM_HA(VT_80304228);
    R(4) = GM_HA(VT_DEN_C_803030FC);
    R(3) = VT_80304228;
    NV_R(29, R(28) + 1760);
    R(4) = VT_DEN_C_803030FC;
    gm_set_u32(R(28) + 1752, R(3));
    R(3) = R(29);
    gm_set_u32(R(28) + 1756, R(28));
    gm_set_u32(R(28) + 96, R(4));
    BL(0x80028250u, hle___ct__Q23m3d6fanm_cFv);
    R(3) = GM_HA(M3D_BANM_C_VT);
    gm_set_u32(R(29) + 0, R(31));
    R(3) = M3D_BANM_C_VT;
    gm_set_u32(R(28) + 1816, R(3));
    R(3) = R(28) + 1828;
    gm_set_u32(R(28) + 1820, R(30));
    gm_set_u32(R(28) + 1824, R(30));
    BL(0x80028270u, hle___ct__12mAllocator_cFv);
    R(4) = GM_HA(VT_M3D_BANM_C);
    R(3) = R(28);
    R(4) = VT_M3D_BANM_C;
    gm_set_u32(R(28) + 1816, R(4));
}

/* 0x800282A0: calls __dl__FPv; a 16-byte frame */
static void eb2_282a0(GM_CTX) {
    I2_FN(0x800282A0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 0) > 0) {
            BL(0x800282C8u, hle___dl__FPv);
        }
    }
    R(3) = R(31);
}

/* 0x800282E0: calls ActivePhysics::__dt, m3d::fanm_c::__dt, m3d::mdl_c::__dt,
 * dHeapAllocator_c::__dt, dEn_c::__dt, _Z17FreeFromGameHeap1Pv; a 16-byte frame */
static void eb2_282e0(GM_CTX) {
    I2_FN(0x800282E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1536;
        BL(0x80028310u, hle___dt__13ActivePhysicsFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80028320u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x8002832Cu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80028338u, hle___dt__16dHeapAllocator_cFv);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80028344u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80028354u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80028370: calls m3d::banm_c::__dt, __dl__FPv; a 16-byte frame */
static void eb2_28370(GM_CTX) {
    I2_FN(0x80028370u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8002839Cu, hle___dt__Q23m3d6banm_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x800283ACu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x800283D0: calls m3d::banm_c::__dt, m3d::fanm_c::__dt, ActivePhysics::__dt, m3d::mdl_c::__dt,
 * dHeapAllocator_c::__dt, dEn_c::__dt, _Z17FreeFromGameHeap1Pv; a 16-byte frame */
static void eb2_283d0(GM_CTX) {
    I2_FN(0x800283D0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x718u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80028404u, hle___dt__Q23m3d6banm_cFv);
        }
        { uint32_t a_ = R(30); R(3) = a_ + 0x6E0u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80028414u, hle___dt__Q23m3d6fanm_cFv);
        }
        if (CMPS(R(30), 0) != 0) {
            R(3) = R(30) + 1536;
            R(4) = -1;
            BL(0x80028428u, hle___dt__13ActivePhysicsFv);
            { uint32_t a_ = R(30); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x80028438u, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(30) + 1348;
            R(4) = -1;
            BL(0x80028444u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 1316;
            R(4) = -1;
            BL(0x80028450u, hle___dt__16dHeapAllocator_cFv);
            R(3) = R(30);
            R(4) = 0;
            BL(0x8002845Cu, hle___dt__5dEn_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8002846Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80028490: a leaf */
static void eb2_28490(GM_CTX) {
    R(4) = 4;
    R(0) = 1;
    gm_set_u8(R(3) + 877, R(4));
    gm_set_u32(R(3) + 1700, R(0));
}

/* 0x800284B0: calls _Z19RetrieveFileFromArcPvPcS0_, nw4r::g3d::ResFile::GetResMdl,
 * m3d::mdl_c::setup, sub, nw4r::g3d::ResFile::GetResAnmChr, m3d::anmChr_c::setup,
 * m3d::anmChr_c::bind, fn_80165520, fn_801656C0, m3d::mdl_c::bindAnim; virtual calls; a 80-byte
 * frame */
static void eb2_284b0(GM_CTX) {
    I2_FN(0x800284B0u);
    R(5) = GM_HA(STR_80303068);
    R(4) = STR_80427858;
    R(5) = STR_80303068;
    NV_R(28, R(3));
    R(6) = gm_u32(DVDCLASS);
    R(3) = R(6) + 4;
    BL(0x800284E8u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1344, R(3));
    R(3) = R(28) + 1344;
    R(4) = STR_80427858;
    BL(0x800284F8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 28, R(3));
    NV_R(29, R(3));
    R(3) = R(28) + 1348;
    R(4) = R(1) + 28;
    R(5) = R(28) + 1316;
    R(6) = 2080;
    R(7) = 1;
    R(8) = 0;
    BL(0x8002851Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1348;
    BL(0x80028524u, hle_sub_80064BD0);
    NV_R(30, GM_HA(STR_8030307C));
    R(3) = R(28) + 1344;
    R(4) = STR_8030307C;
    BL(0x80028534u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 20, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1760;
    R(4) = R(1) + 24;
    gm_set_u32(R(1) + 24, R(29));
    R(5) = R(1) + 20;
    R(6) = R(28) + 1316;
    R(7) = 0;
    BL(0x80028558u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(R(1) + 52, R(31));
    R(3) = R(28) + 1760;
    R(4) = R(28) + 1348;
    R(5) = R(1) + 52;
    R(6) = 1;
    BL(0x80028570u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, gm_u32(R(28) + 1764));
    R(12) = gm_u32(R(31) + 0);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 52);
    ctx->ctr = R(12);
    ctx->lr = 0x80028588u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 48, R(29));
    R(3) = R(31);
    R(4) = R(1) + 48;
    R(5) = 0;
    R(12) = gm_u32(R(31) + 0);
    R(6) = 1;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x800285ACu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(28) + 1344;
    R(4) = R(30) + 12412;
    BL(0x800285B8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 12, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1412;
    R(4) = R(1) + 16;
    gm_set_u32(R(1) + 16, R(29));
    R(5) = R(1) + 12;
    R(6) = R(28) + 1316;
    R(7) = 0;
    BL(0x800285DCu, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(R(1) + 44, R(31));
    R(3) = R(28) + 1412;
    R(4) = R(28) + 1348;
    R(5) = R(1) + 44;
    R(6) = 1;
    BL(0x800285F4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(30, gm_u32(R(28) + 1416));
    R(12) = gm_u32(R(30) + 0);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 52);
    ctx->ctr = R(12);
    ctx->lr = 0x8002860Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 40, R(29));
    R(3) = R(30);
    R(4) = R(1) + 40;
    R(5) = 6;
    R(12) = gm_u32(R(30) + 0);
    R(6) = 1;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x80028630u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 36, R(29));
    R(3) = R(30);
    R(4) = R(1) + 36;
    R(5) = 1;
    R(12) = gm_u32(R(30) + 0);
    R(6) = 1;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x80028654u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 32, R(29));
    R(3) = R(30);
    R(4) = R(1) + 32;
    R(5) = 2;
    R(12) = gm_u32(R(30) + 0);
    R(6) = 1;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x80028678u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 8, R(29));
    R(3) = R(28) + 1816;
    R(4) = R(1) + 8;
    R(6) = R(28) + 1316;
    R(5) = 2;
    R(7) = 0;
    BL(0x80028694u, hle_fn_80165520);
    LFS(1, F_1_B3A4);
    R(3) = R(28) + 1816;
    R(5) = R(28) + 1760;
    R(4) = 0;
    BL(0x800286A8u, hle_fn_801656C0);
    LFS(1, F_1_B3A4);
    R(3) = R(28) + 1816;
    R(5) = R(28) + 1412;
    R(4) = 1;
    BL(0x800286BCu, hle_fn_801656C0);
    LFS(1, F_1_B3A4);
    R(3) = R(28) + 1348;
    R(4) = R(28) + 1816;
    BL(0x800286CCu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
}

/* 0x800286F0: a leaf */
static void eb2_286f0(GM_CTX) {
    R(0) = gm_u8(D_80429C58);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(6) = GM_HA(D_80352FA0);
        LFS(2, F_0_B3B0);
        R(5) = D_80352FA0;
        LFS(1, F_1_B3A4);
        LFS(0, F_M1_B3B4);
        R(0) = 1;
        STFS(D_80352FA0, 2);
        STFS(R(5) + 4, 1);
        STFS(R(5) + 8, 2);
        STFS(R(5) + 12, 0);
        STFS(R(5) + 16, 1);
        STFS(R(5) + 20, 2);
        STFS(R(5) + 24, 0);
        STFS(R(5) + 28, 2);
        gm_set_u8(D_80429C58, R(0));
    }
    R(0) = gm_u32(R(3) + 1704);
    R(5) = GM_HA(D_80352FA0);
    LFS(0, F_0_B3B0);
    R(5) = D_80352FA0;
    R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
    R(7) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(4) = R(5) + R(0);
    R(6) = D_8042B3A8;
    LFS(3, R(6) + R(7));
    LFS(2, R(5) + R(0));
    LFS(1, R(4) + 4);
    FS(2, F(3) * F(2));
    STFS(R(3) + 240, 0);
    FS(0, F(3) * F(1));
    STFS(R(3) + 232, 2);
    STFS(R(3) + 236, 0);
}

/* 0x80028780: calls nw4r::g3d::ResFile::GetResMdl, nw4r::g3d::ResFile::GetResAnmChr,
 * m3d::anmChr_c::bind, fn_801656C0, m3d::mdl_c::bindAnim; virtual calls; a 64-byte frame */
static void eb2_28780(GM_CTX) {
    I2_FN(0x80028780u);
    R(4) = STR_80427858;
    ctx->f[31].u = ctx->f[1].u;
    NV_R(28, R(3));
    R(3) = R(3) + 1344;
    BL(0x800287B8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    NV_R(31, GM_HA(STR_8030307C));
    NV_R(30, R(3));
    R(3) = R(28) + 1344;
    R(4) = STR_8030307C;
    BL(0x800287CCu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 28, R(3));
    R(3) = R(28) + 1760;
    R(4) = R(28) + 1348;
    R(5) = R(1) + 28;
    R(6) = 1;
    BL(0x800287E4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(29, gm_u32(R(28) + 1764));
    R(12) = gm_u32(R(29) + 0);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 52);
    ctx->ctr = R(12);
    ctx->lr = 0x800287FCu; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 24, R(30));
    R(3) = R(29);
    R(4) = R(1) + 24;
    R(5) = 0;
    R(12) = gm_u32(R(29) + 0);
    R(6) = 1;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x80028820u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(28) + 1344;
    R(4) = R(31) + 12412;
    BL(0x8002882Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 20, R(3));
    R(3) = R(28) + 1412;
    R(4) = R(28) + 1348;
    R(5) = R(1) + 20;
    R(6) = 1;
    BL(0x80028844u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, gm_u32(R(28) + 1416));
    R(12) = gm_u32(R(31) + 0);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 52);
    ctx->ctr = R(12);
    ctx->lr = 0x8002885Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 16, R(30));
    R(3) = R(31);
    R(4) = R(1) + 16;
    R(5) = 6;
    R(12) = gm_u32(R(31) + 0);
    R(6) = 1;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x80028880u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 12, R(30));
    R(3) = R(31);
    R(4) = R(1) + 12;
    R(5) = 1;
    R(12) = gm_u32(R(31) + 0);
    R(6) = 1;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x800288A4u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 8, R(30));
    R(3) = R(31);
    R(4) = R(1) + 8;
    R(5) = 2;
    R(12) = gm_u32(R(31) + 0);
    R(6) = 1;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x800288C8u; ppc_call_indirect(ctx, base, ctx->ctr);
    LFS(1, F_1_B3A4);
    R(3) = R(28) + 1816;
    R(5) = R(28) + 1760;
    R(4) = 0;
    BL(0x800288DCu, hle_fn_801656C0);
    LFS(1, F_1_B3A4);
    R(3) = R(28) + 1816;
    R(5) = R(28) + 1412;
    R(4) = 1;
    BL(0x800288F0u, hle_fn_801656C0);
    ctx->f[1].u = ctx->f[31].u;
    R(3) = R(28) + 1348;
    R(4) = R(28) + 1816;
    BL(0x80028900u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
}

/* 0x80028930: calls nw4r::g3d::ResFile::GetResMdl, nw4r::g3d::ResFile::GetResAnmChr,
 * m3d::anmChr_c::bind, m3d::fanm_c::setCurrentFrame, fn_801656C0, m3d::mdl_c::bindAnim; virtual
 * calls; a 96-byte frame */
static void eb2_28930(GM_CTX) {
    I2_FN(0x80028930u);
    R(4) = STR_80427858;
    ctx->f[31].u = ctx->f[2].u;
    ctx->f[30].u = ctx->f[1].u;
    NV_R(29, R(3));
    R(3) = R(3) + 1344;
    BL(0x80028970u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    R(4) = GM_HA(STR_80303090);
    NV_R(31, R(3));
    R(3) = R(29) + 1344;
    R(4) = STR_80303090;
    BL(0x80028984u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 40, R(3));
    R(3) = R(29) + 1760;
    R(4) = R(29) + 1348;
    R(5) = R(1) + 40;
    R(6) = 1;
    BL(0x8002899Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(30, gm_u32(R(29) + 1764));
    R(12) = gm_u32(R(30) + 0);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 52);
    ctx->ctr = R(12);
    ctx->lr = 0x800289B4u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 36, R(31));
    R(3) = R(30);
    R(4) = R(1) + 36;
    R(5) = 0;
    R(12) = gm_u32(R(30) + 0);
    R(6) = 0;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x800289D8u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 32, R(31));
    R(3) = R(30);
    R(4) = R(1) + 32;
    R(5) = 3;
    R(12) = gm_u32(R(30) + 0);
    R(6) = 0;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x800289FCu; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 28, R(31));
    R(3) = R(30);
    R(4) = R(1) + 28;
    R(5) = 4;
    R(12) = gm_u32(R(30) + 0);
    R(6) = 0;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x80028A20u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 24, R(31));
    R(3) = R(30);
    R(4) = R(1) + 24;
    R(5) = 5;
    R(12) = gm_u32(R(30) + 0);
    R(6) = 0;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x80028A44u; ppc_call_indirect(ctx, base, ctx->ctr);
    ctx->f[1].u = ctx->f[30].u;
    R(3) = R(29) + 1760;
    BL(0x80028A50u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(4) = GM_HA(STR_803030A0);
    R(3) = R(29) + 1344;
    R(4) = STR_803030A0;
    BL(0x80028A60u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 20, R(3));
    R(3) = R(29) + 1412;
    R(4) = R(29) + 1348;
    R(5) = R(1) + 20;
    R(6) = 0;
    BL(0x80028A78u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(30, gm_u32(R(29) + 1416));
    R(12) = gm_u32(R(30) + 0);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 52);
    ctx->ctr = R(12);
    ctx->lr = 0x80028A90u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 16, R(31));
    R(3) = R(30);
    R(4) = R(1) + 16;
    R(5) = 6;
    R(12) = gm_u32(R(30) + 0);
    R(6) = 1;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x80028AB4u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 12, R(31));
    R(3) = R(30);
    R(4) = R(1) + 12;
    R(5) = 1;
    R(12) = gm_u32(R(30) + 0);
    R(6) = 1;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x80028AD8u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 8, R(31));
    R(3) = R(30);
    R(4) = R(1) + 8;
    R(5) = 2;
    R(12) = gm_u32(R(30) + 0);
    R(6) = 1;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x80028AFCu; ppc_call_indirect(ctx, base, ctx->ctr);
    LFS(1, F_1_B3A4);
    R(3) = R(29) + 1816;
    R(5) = R(29) + 1760;
    R(4) = 0;
    BL(0x80028B10u, hle_fn_801656C0);
    LFS(1, F_1_B3A4);
    R(3) = R(29) + 1816;
    R(5) = R(29) + 1412;
    R(4) = 1;
    BL(0x80028B24u, hle_fn_801656C0);
    ctx->f[1].u = ctx->f[31].u;
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1816;
    BL(0x80028B34u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
}

/* 0x80028B60: calls nw4r::g3d::ResFile::GetResMdl, nw4r::g3d::ResFile::GetResAnmChr,
 * m3d::anmChr_c::bind, m3d::fanm_c::setCurrentFrame, fn_801656C0, m3d::mdl_c::bindAnim; virtual
 * calls; a 96-byte frame */
static void eb2_28b60(GM_CTX) {
    I2_FN(0x80028B60u);
    R(4) = STR_80427858;
    ctx->f[31].u = ctx->f[2].u;
    ctx->f[30].u = ctx->f[1].u;
    NV_R(29, R(3));
    R(3) = R(3) + 1344;
    BL(0x80028BA0u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    R(4) = GM_HA(STR_80303090);
    NV_R(31, R(3));
    R(3) = R(29) + 1344;
    R(4) = STR_80303090;
    BL(0x80028BB4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 40, R(3));
    R(3) = R(29) + 1760;
    R(4) = R(29) + 1348;
    R(5) = R(1) + 40;
    R(6) = 1;
    BL(0x80028BCCu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(30, gm_u32(R(29) + 1764));
    R(12) = gm_u32(R(30) + 0);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 52);
    ctx->ctr = R(12);
    ctx->lr = 0x80028BE4u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 36, R(31));
    R(3) = R(30);
    R(4) = R(1) + 36;
    R(5) = 0;
    R(12) = gm_u32(R(30) + 0);
    R(6) = 0;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x80028C08u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 32, R(31));
    R(3) = R(30);
    R(4) = R(1) + 32;
    R(5) = 3;
    R(12) = gm_u32(R(30) + 0);
    R(6) = 0;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x80028C2Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 28, R(31));
    R(3) = R(30);
    R(4) = R(1) + 28;
    R(5) = 4;
    R(12) = gm_u32(R(30) + 0);
    R(6) = 0;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x80028C50u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 24, R(31));
    R(3) = R(30);
    R(4) = R(1) + 24;
    R(5) = 5;
    R(12) = gm_u32(R(30) + 0);
    R(6) = 0;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x80028C74u; ppc_call_indirect(ctx, base, ctx->ctr);
    ctx->f[1].u = ctx->f[30].u;
    R(3) = R(29) + 1760;
    BL(0x80028C80u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(4) = GM_HA(STR_803030B0);
    R(3) = R(29) + 1344;
    R(4) = STR_803030B0;
    BL(0x80028C90u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 20, R(3));
    R(3) = R(29) + 1412;
    R(4) = R(29) + 1348;
    R(5) = R(1) + 20;
    R(6) = 1;
    BL(0x80028CA8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(30, gm_u32(R(29) + 1416));
    R(12) = gm_u32(R(30) + 0);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 52);
    ctx->ctr = R(12);
    ctx->lr = 0x80028CC0u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 16, R(31));
    R(3) = R(30);
    R(4) = R(1) + 16;
    R(5) = 6;
    R(12) = gm_u32(R(30) + 0);
    R(6) = 1;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x80028CE4u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 12, R(31));
    R(3) = R(30);
    R(4) = R(1) + 12;
    R(5) = 1;
    R(12) = gm_u32(R(30) + 0);
    R(6) = 1;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x80028D08u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 8, R(31));
    R(3) = R(30);
    R(4) = R(1) + 8;
    R(5) = 2;
    R(12) = gm_u32(R(30) + 0);
    R(6) = 1;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x80028D2Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    LFS(1, F_1_B3A4);
    R(3) = R(29) + 1816;
    R(5) = R(29) + 1760;
    R(4) = 0;
    BL(0x80028D40u, hle_fn_801656C0);
    LFS(1, F_1_B3A4);
    R(3) = R(29) + 1816;
    R(5) = R(29) + 1412;
    R(4) = 1;
    BL(0x80028D54u, hle_fn_801656C0);
    ctx->f[1].u = ctx->f[31].u;
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1816;
    BL(0x80028D64u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
}

/* 0x80028D90: calls nw4r::g3d::ResFile::GetResMdl, nw4r::g3d::ResFile::GetResAnmChr,
 * m3d::anmChr_c::bind, m3d::fanm_c::setCurrentFrame, fn_801656C0, m3d::mdl_c::bindAnim; virtual
 * calls; a 80-byte frame */
static void eb2_28d90(GM_CTX) {
    I2_FN(0x80028D90u);
    R(4) = STR_80427858;
    ctx->f[31].u = ctx->f[1].u;
    NV_R(28, R(3));
    R(3) = R(3) + 1344;
    BL(0x80028DC8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    NV_R(31, GM_HA(STR_803030C4));
    NV_R(30, R(3));
    R(3) = R(28) + 1344;
    R(4) = STR_803030C4;
    BL(0x80028DDCu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 40, R(3));
    R(3) = R(28) + 1760;
    R(4) = R(28) + 1348;
    R(5) = R(1) + 40;
    R(6) = 1;
    BL(0x80028DF4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, F_0_B3B0);
    R(3) = R(28) + 1760;
    BL(0x80028E00u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    NV_R(29, gm_u32(R(28) + 1764));
    R(12) = gm_u32(R(29) + 0);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 52);
    ctx->ctr = R(12);
    ctx->lr = 0x80028E18u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 36, R(30));
    R(3) = R(29);
    R(4) = R(1) + 36;
    R(5) = 0;
    R(12) = gm_u32(R(29) + 0);
    R(6) = 0;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x80028E3Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 32, R(30));
    R(3) = R(29);
    R(4) = R(1) + 32;
    R(5) = 3;
    R(12) = gm_u32(R(29) + 0);
    R(6) = 0;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x80028E60u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 28, R(30));
    R(3) = R(29);
    R(4) = R(1) + 28;
    R(5) = 4;
    R(12) = gm_u32(R(29) + 0);
    R(6) = 0;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x80028E84u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 24, R(30));
    R(3) = R(29);
    R(4) = R(1) + 24;
    R(5) = 5;
    R(12) = gm_u32(R(29) + 0);
    R(6) = 0;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x80028EA8u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(28) + 1344;
    R(4) = R(31) + 12484;
    BL(0x80028EB4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 20, R(3));
    R(3) = R(28) + 1412;
    R(4) = R(28) + 1348;
    R(5) = R(1) + 20;
    R(6) = 1;
    BL(0x80028ECCu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, F_0_B3B0);
    R(3) = R(28) + 1412;
    BL(0x80028ED8u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    NV_R(31, gm_u32(R(28) + 1416));
    R(12) = gm_u32(R(31) + 0);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 52);
    ctx->ctr = R(12);
    ctx->lr = 0x80028EF0u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 16, R(30));
    R(3) = R(31);
    R(4) = R(1) + 16;
    R(5) = 6;
    R(12) = gm_u32(R(31) + 0);
    R(6) = 1;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x80028F14u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 12, R(30));
    R(3) = R(31);
    R(4) = R(1) + 12;
    R(5) = 1;
    R(12) = gm_u32(R(31) + 0);
    R(6) = 1;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x80028F38u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 8, R(30));
    R(3) = R(31);
    R(4) = R(1) + 8;
    R(5) = 2;
    R(12) = gm_u32(R(31) + 0);
    R(6) = 1;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x80028F5Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    LFS(1, F_1_B3A4);
    R(3) = R(28) + 1816;
    R(5) = R(28) + 1760;
    R(4) = 0;
    BL(0x80028F70u, hle_fn_801656C0);
    LFS(1, F_1_B3A4);
    R(3) = R(28) + 1816;
    R(5) = R(28) + 1412;
    R(4) = 1;
    BL(0x80028F84u, hle_fn_801656C0);
    ctx->f[1].u = ctx->f[31].u;
    R(3) = R(28) + 1348;
    R(4) = R(28) + 1816;
    BL(0x80028F94u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
}

/* 0x80028FC0: calls nw4r::g3d::ResFile::GetResMdl, nw4r::g3d::ResFile::GetResAnmChr,
 * m3d::anmChr_c::bind, fn_801656C0, m3d::mdl_c::bindAnim; virtual calls; a 48-byte frame */
static void eb2_28fc0(GM_CTX) {
    I2_FN(0x80028FC0u);
    R(4) = STR_80427858;
    NV_R(28, R(3));
    R(3) = R(3) + 1344;
    BL(0x80028FECu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    NV_R(31, GM_HA(STR_803030D4));
    NV_R(30, R(3));
    R(3) = R(28) + 1344;
    R(4) = STR_803030D4;
    BL(0x80029000u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 28, R(3));
    R(3) = R(28) + 1760;
    R(4) = R(28) + 1348;
    R(5) = R(1) + 28;
    R(6) = 1;
    BL(0x80029018u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(29, gm_u32(R(28) + 1764));
    R(12) = gm_u32(R(29) + 0);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 52);
    ctx->ctr = R(12);
    ctx->lr = 0x80029030u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 24, R(30));
    R(3) = R(29);
    R(4) = R(1) + 24;
    R(5) = 0;
    R(12) = gm_u32(R(29) + 0);
    R(6) = 1;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x80029054u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(28) + 1344;
    R(4) = R(31) + 12500;
    BL(0x80029060u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 20, R(3));
    R(3) = R(28) + 1412;
    R(4) = R(28) + 1348;
    R(5) = R(1) + 20;
    R(6) = 1;
    BL(0x80029078u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, gm_u32(R(28) + 1416));
    R(12) = gm_u32(R(31) + 0);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 52);
    ctx->ctr = R(12);
    ctx->lr = 0x80029090u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 16, R(30));
    R(3) = R(31);
    R(4) = R(1) + 16;
    R(5) = 6;
    R(12) = gm_u32(R(31) + 0);
    R(6) = 1;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x800290B4u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 12, R(30));
    R(3) = R(31);
    R(4) = R(1) + 12;
    R(5) = 1;
    R(12) = gm_u32(R(31) + 0);
    R(6) = 1;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x800290D8u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 8, R(30));
    R(3) = R(31);
    R(4) = R(1) + 8;
    R(5) = 2;
    R(12) = gm_u32(R(31) + 0);
    R(6) = 1;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x800290FCu; ppc_call_indirect(ctx, base, ctx->ctr);
    LFS(1, F_1_B3A4);
    R(3) = R(28) + 1816;
    R(5) = R(28) + 1760;
    R(4) = 0;
    BL(0x80029110u, hle_fn_801656C0);
    LFS(1, F_1_B3A4);
    R(3) = R(28) + 1816;
    R(5) = R(28) + 1412;
    R(4) = 1;
    BL(0x80029124u, hle_fn_801656C0);
    LFS(1, F_0_B3B0);
    R(3) = R(28) + 1348;
    R(4) = R(28) + 1816;
    BL(0x80029134u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(0) = 0;
    gm_set_u16(R(28) + 1716, R(0));
    gm_set_u16(R(28) + 1718, R(0));
    gm_set_u16(R(28) + 1720, R(0));
    gm_set_u16(R(28) + 1722, R(0));
    gm_set_u16(R(28) + 1724, R(0));
    gm_set_u16(R(28) + 1726, R(0));
    gm_set_u16(R(28) + 1728, R(0));
    gm_set_u16(R(28) + 1730, R(0));
    gm_set_u16(R(28) + 1732, R(0));
}

/* 0x80029180: calls nw4r::g3d::ResFile::GetResMdl, nw4r::g3d::ResFile::GetResAnmChr,
 * m3d::anmChr_c::bind, fn_801656C0, m3d::mdl_c::bindAnim; virtual calls; a 48-byte frame */
static void eb2_29180(GM_CTX) {
    I2_FN(0x80029180u);
    R(4) = STR_80427858;
    NV_R(28, R(3));
    R(3) = R(3) + 1344;
    BL(0x800291ACu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    NV_R(31, GM_HA(STR_803030E4));
    NV_R(30, R(3));
    R(3) = R(28) + 1344;
    R(4) = STR_803030E4;
    BL(0x800291C0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 28, R(3));
    R(3) = R(28) + 1760;
    R(4) = R(28) + 1348;
    R(5) = R(1) + 28;
    R(6) = 0;
    BL(0x800291D8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(29, gm_u32(R(28) + 1764));
    R(12) = gm_u32(R(29) + 0);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 52);
    ctx->ctr = R(12);
    ctx->lr = 0x800291F0u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 24, R(30));
    R(3) = R(29);
    R(4) = R(1) + 24;
    R(5) = 0;
    R(12) = gm_u32(R(29) + 0);
    R(6) = 1;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x80029214u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(28) + 1344;
    R(4) = R(31) + 12516;
    BL(0x80029220u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 20, R(3));
    R(3) = R(28) + 1412;
    R(4) = R(28) + 1348;
    R(5) = R(1) + 20;
    R(6) = 0;
    BL(0x80029238u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, gm_u32(R(28) + 1416));
    R(12) = gm_u32(R(31) + 0);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 52);
    ctx->ctr = R(12);
    ctx->lr = 0x80029250u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 16, R(30));
    R(3) = R(31);
    R(4) = R(1) + 16;
    R(5) = 6;
    R(12) = gm_u32(R(31) + 0);
    R(6) = 1;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x80029274u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 12, R(30));
    R(3) = R(31);
    R(4) = R(1) + 12;
    R(5) = 1;
    R(12) = gm_u32(R(31) + 0);
    R(6) = 1;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x80029298u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 8, R(30));
    R(3) = R(31);
    R(4) = R(1) + 8;
    R(5) = 2;
    R(12) = gm_u32(R(31) + 0);
    R(6) = 1;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x800292BCu; ppc_call_indirect(ctx, base, ctx->ctr);
    LFS(1, F_1_B3A4);
    R(3) = R(28) + 1816;
    R(5) = R(28) + 1760;
    R(4) = 0;
    BL(0x800292D0u, hle_fn_801656C0);
    LFS(1, F_1_B3A4);
    R(3) = R(28) + 1816;
    R(5) = R(28) + 1412;
    R(4) = 1;
    BL(0x800292E4u, hle_fn_801656C0);
    LFS(1, F_0_B3B0);
    R(3) = R(28) + 1348;
    R(4) = R(28) + 1816;
    BL(0x800292F4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(0) = 0;
    gm_set_u16(R(28) + 1716, R(0));
    gm_set_u16(R(28) + 1718, R(0));
    gm_set_u16(R(28) + 1720, R(0));
    gm_set_u16(R(28) + 1722, R(0));
    gm_set_u16(R(28) + 1724, R(0));
    gm_set_u16(R(28) + 1726, R(0));
    gm_set_u16(R(28) + 1728, R(0));
    gm_set_u16(R(28) + 1730, R(0));
    gm_set_u16(R(28) + 1732, R(0));
}

/* 0x80029340: calls nw4r::g3d::ResFile::GetResMdl, nw4r::g3d::ResFile::GetResAnmChr,
 * m3d::anmChr_c::bind, fn_801656C0, m3d::mdl_c::bindAnim; virtual calls; a 48-byte frame */
static void eb2_29340(GM_CTX) {
    I2_FN(0x80029340u);
    R(4) = STR_80427858;
    NV_R(28, R(3));
    R(3) = R(3) + 1344;
    BL(0x8002936Cu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    NV_R(31, GM_HA(STR_803030F0));
    NV_R(30, R(3));
    R(3) = R(28) + 1344;
    R(4) = STR_803030F0;
    BL(0x80029380u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 28, R(3));
    R(3) = R(28) + 1760;
    R(4) = R(28) + 1348;
    R(5) = R(1) + 28;
    R(6) = 1;
    BL(0x80029398u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(29, gm_u32(R(28) + 1764));
    R(12) = gm_u32(R(29) + 0);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 52);
    ctx->ctr = R(12);
    ctx->lr = 0x800293B0u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 24, R(30));
    R(3) = R(29);
    R(4) = R(1) + 24;
    R(5) = 0;
    R(12) = gm_u32(R(29) + 0);
    R(6) = 1;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x800293D4u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(28) + 1344;
    R(4) = R(31) + 12528;
    BL(0x800293E0u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 20, R(3));
    R(3) = R(28) + 1412;
    R(4) = R(28) + 1348;
    R(5) = R(1) + 20;
    R(6) = 1;
    BL(0x800293F8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    NV_R(31, gm_u32(R(28) + 1416));
    R(12) = gm_u32(R(31) + 0);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 52);
    ctx->ctr = R(12);
    ctx->lr = 0x80029410u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 16, R(30));
    R(3) = R(31);
    R(4) = R(1) + 16;
    R(5) = 6;
    R(12) = gm_u32(R(31) + 0);
    R(6) = 1;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x80029434u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 12, R(30));
    R(3) = R(31);
    R(4) = R(1) + 12;
    R(5) = 1;
    R(12) = gm_u32(R(31) + 0);
    R(6) = 1;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x80029458u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(1) + 8, R(30));
    R(3) = R(31);
    R(4) = R(1) + 8;
    R(5) = 2;
    R(12) = gm_u32(R(31) + 0);
    R(6) = 1;
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    ctx->lr = 0x8002947Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    LFS(1, F_1_B3A4);
    R(3) = R(28) + 1816;
    R(5) = R(28) + 1760;
    R(4) = 0;
    BL(0x80029490u, hle_fn_801656C0);
    LFS(1, F_1_B3A4);
    R(3) = R(28) + 1816;
    R(5) = R(28) + 1412;
    R(4) = 1;
    BL(0x800294A4u, hle_fn_801656C0);
    LFS(1, F_0_B3B0);
    R(3) = R(28) + 1348;
    R(4) = R(28) + 1816;
    BL(0x800294B4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(0) = 0;
    gm_set_u16(R(28) + 1716, R(0));
    gm_set_u16(R(28) + 1718, R(0));
    gm_set_u16(R(28) + 1720, R(0));
    gm_set_u16(R(28) + 1722, R(0));
    gm_set_u16(R(28) + 1724, R(0));
    gm_set_u16(R(28) + 1726, R(0));
    gm_set_u16(R(28) + 1728, R(0));
    gm_set_u16(R(28) + 1730, R(0));
    gm_set_u16(R(28) + 1732, R(0));
}

/* 0x80029500: calls fn_80028780, fn_8002D0C0; virtual calls; a 16-byte frame */
static void eb2_29500(GM_CTX) {
    I2_FN(0x80029500u);
    LFS(1, F_0_B3B0);
    NV_R(31, R(3));
    BL(0x8002951Cu, hle_fn_80028780);
    R(3) = R(31);
    BL(0x80029524u, hle_fn_8002D0C0);
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 60);
    ctx->ctr = R(12);
    ctx->lr = 0x80029538u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(3) + 0);
    R(4) = GM_HA(D_80352EAC);
    R(4) = D_80352EAC;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ctx->lr = 0x80029550u; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 664);
        ctx->ctr = R(12);
        ctx->lr = 0x8002956Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x800295A0: calls fn_8015F470, m3d::fanm_c::setCurrentFrame; a 16-byte frame */
static void eb2_295a0(GM_CTX) {
    I2_FN(0x800295A0u);
    R(5) = GM_HA(D_802EE4F0);
    LFS(2, F_3_B3B8);
    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(5) = D_802EE4F0;
    LFS(1, R(5) + R(0));
    NV_R(30, R(3));
    R(3) = R(3) + 1868;
    BL(0x800295D4u, hle_fn_8015F470);
    LFS(1, R(30) + 1868);
    NV_R(31, R(3));
    R(3) = R(30) + 1760;
    BL(0x800295E4u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    R(3) = R(31);
}

/* 0x80029600: calls dStageActor_c::create; a 32-byte frame */
static void eb2_29600(GM_CTX) {
    I2_FN(0x80029600u);
    R(6) = 0;
    R(5) = R(1) + 8;
    R(4) = gm_u8(R(3) + 840);
    R(0) = gm_u32(R(3) + 1864);
    R(7) = gm_u32(R(3) + 1704);
    R(4) = rotl32(R(4), 8) & 0xFFFFFF00u;
    R(0) = rotl32(R(0), 4) & 0xFFFFFFF0u;
    LFS(2, R(3) + 1508);
    R(0) = R(4) |R(0);
    LFS(1, R(3) + 1504);
    LFS(0, R(3) + 1500);
    R(4) = R(7) |R(0);
    STFS(R(1) + 8, 0);
    R(3) = 106;
    R(7) = 0;
    STFS(R(1) + 12, 1);
    STFS(R(1) + 16, 2);
    BL(0x80029654u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
}

/* 0x80029670: virtual calls; a 16-byte frame */
static void eb2_29670(GM_CTX) {
    I2_FN(0x80029670u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 728);
    ctx->ctr = R(12);
    ctx->lr = 0x80029694u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    ctx->lr = 0x800296A8u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = 0;
    gm_set_u32(R(31) + 628, R(0));
    gm_set_u16(R(31) + 258, R(0));
}

/* 0x800296D0: calls ActivePhysics::removeFromList; a 16-byte frame */
static void eb2_296d0(GM_CTX) {
    I2_FN(0x800296D0u);
    NV_R(31, R(3));
    R(3) = R(3) + 328;
    BL(0x800296ECu, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(31) + 1536;
    BL(0x800296F4u, hle_removeFromList__13ActivePhysicsFv);
}

/* 0x80029710: a leaf */
static void eb2_29710(GM_CTX) {

}

/* 0x80029720: calls m3d::fanm_c::isAnimationDone, dStageActor_c::Delete; virtual calls; a 16-byte
 * frame */
static void eb2_29720(GM_CTX) {
    I2_FN(0x80029720u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1412);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1412;
    ctx->lr = 0x80029748u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(31) + 1760);
    R(3) = R(31) + 1760;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x8002975Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    ctx->lr = 0x80029770u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(31) + 1412;
    BL(0x80029778u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31) + 1760;
        BL(0x80029788u, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) == 0) {
            return;
        }
    }
    R(3) = R(31);
    R(4) = 1;
    BL(0x8002979Cu, hle_Delete__13dStageActor_cFUc);
}

/* 0x800297B0: calls fn_8002E330 */
static void eb2_297b0(GM_CTX) {
    hle_fn_8002E330(ctx, base);
}

/* 0x800297C0: a leaf */
static void eb2_297c0(GM_CTX) {

}

/* 0x800297D0: calls fn_8002E440; virtual calls; a 16-byte frame */
static void eb2_297d0(GM_CTX) {
    I2_FN(0x800297D0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1412);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1412;
    ctx->lr = 0x800297F8u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(31) + 1760);
    R(3) = R(31) + 1760;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x8002980Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(31);
    BL(0x80029814u, hle_fn_8002E440);
}

/* 0x80029830: virtual calls; a 16-byte frame */
static void eb2_29830(GM_CTX) {
    I2_FN(0x80029830u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    ctx->lr = 0x80029854u; ppc_call_indirect(ctx, base, ctx->ctr);
    LFS(2, R(31) + 1736);
    R(0) = 0;
    LFS(1, R(31) + 1740);
    LFS(0, R(31) + 1744);
    STFS(R(31) + 172, 2);
    STFS(R(31) + 176, 1);
    STFS(R(31) + 180, 0);
    gm_set_u32(R(31) + 1712, R(0));
}

/* 0x80029890: a leaf */
static void eb2_29890(GM_CTX) {

}

/* 0x800298A0: calls fn_8002DAB0; virtual calls; a 16-byte frame */
static void eb2_298a0(GM_CTX) {
    I2_FN(0x800298A0u);
    NV_R(31, R(3));
    BL(0x800298B8u, hle_fn_8002DAB0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 72;
        gm_set_u32(R(31) + 1700, R(0));
    }
    R(3) = gm_u32(R(31) + 1700);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(31) + 1700, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 736);
        ctx->ctr = R(12);
        ctx->lr = 0x800298ECu; ppc_call_indirect(ctx, base, ctx->ctr);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 156);
            ctx->ctr = R(12);
            ctx->lr = 0x80029908u; ppc_call_indirect(ctx, base, ctx->ctr);
            R(12) = gm_u32(R(31) + 96);
            R(4) = GM_HA(D_80352E6C);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = D_80352E6C;
            ctx->ctr = R(12);
            ctx->lr = 0x80029924u; ppc_call_indirect(ctx, base, ctx->ctr);
        }
    }
}

/* 0x80029940: a leaf */
static void eb2_29940(GM_CTX) {
    R(3) = 1;
}

/* 0x80029950: calls ActivePhysics_AddToList; a 16-byte frame */
static void eb2_29950(GM_CTX) {
    I2_FN(0x80029950u);
    NV_R(31, R(3));
    R(3) = R(3) + 328;
    BL(0x8002996Cu, hle_ActivePhysics_AddToList);
    R(3) = R(31) + 1536;
    BL(0x80029974u, hle_ActivePhysics_AddToList);
}

/* 0x80029990: calls fn_80028780, fn_800286F0; virtual calls; a 16-byte frame */
static void eb2_29990(GM_CTX) {
    I2_FN(0x80029990u);
    LFS(1, F_0_B3B0);
    NV_R(31, R(3));
    BL(0x800299ACu, hle_fn_80028780);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 748);
    ctx->ctr = R(12);
    ctx->lr = 0x800299C0u; ppc_call_indirect(ctx, base, ctx->ctr);
    gm_set_u32(R(31) + 1876, R(3));
    R(4) = 32;
    R(0) = 0;
    R(3) = R(31);
    gm_set_u32(R(31) + 1700, R(4));
    R(4) = 0;
    gm_set_u16(R(31) + 258, R(0));
    BL(0x800299E0u, hle_fn_800286F0);
}

/* 0x80029A00: calls dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3 */
static void eb2_29a00(GM_CTX) {
    R(4) = R(3) + 172;
    hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3(ctx, base);
}

/* 0x80029A10: a leaf */
static void eb2_29a10(GM_CTX) {

}

/* 0x80029A20: calls doSpriteMovement, SmoothRotation__FPsss; virtual calls; a 16-byte frame */
static void eb2_29a20(GM_CTX) {
    I2_FN(0x80029A20u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1412);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1412;
    ctx->lr = 0x80029A48u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(31) + 1760);
    R(3) = R(31) + 1760;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x80029A5Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    ctx->lr = 0x80029A70u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(31);
    BL(0x80029A78u, hle_doSpriteMovement);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 748);
    ctx->ctr = R(12);
    ctx->lr = 0x80029A8Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(4) = gm_u32(R(31) + 1700);
    gm_set_u8(R(31) + 840, R(3));
    R(0) = R(4) - 1;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 18);
    gm_set_u32(R(31) + 1700, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(0) = 1;
        gm_set_u32(R(31) + 1712, R(0));
    }
    R(0) = gm_u32(R(31) + 1700);
    if (CMPS(R(0), 0) > 0) {
        if (CMPS(R(0), 4) < 0) {
            R(0) = gm_u8(R(31) + 840);
            R(4) = D_8042B3A0;
            R(3) = R(31) + 258;
            R(5) = 2340;
            R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
            R(4) = (uint32_t)(int16_t)gm_u16(R(4) + R(0));
            BL(0x80029B28u, hle_SmoothRotation__FPsss);
        } else {
            R(3) = GM_HA(D_8042C1A0);
            R(0) = gm_u32(R(31) + 1876);
            R(3) = D_8042C1A0;
            R(4) = (uint32_t)(int16_t)gm_u16(R(31) + 258);
            R(0) = gm_u8(R(3) + R(0));
            R(0) = (uint32_t)(int8_t)R(0);
            R(0) = (int32_t)R(0) * 2340;
            R(0) = (uint32_t)(int16_t)R(0);
            R(0) = R(4) + R(0);
            gm_set_u16(R(31) + 258, R(0));
        }
    } else {
        R(12) = gm_u32(R(31) + 96);
        R(4) = GM_HA(D_80352EAC);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_80352EAC;
        ctx->ctr = R(12);
        ctx->lr = 0x80029AD4u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x80029B40: calls fn_80028930, m3d::banm_c::setUpdateRate; virtual calls; a 32-byte frame */
static void eb2_29b40(GM_CTX) {
    I2_FN(0x80029B40u);
    R(4) = 70;
    { uint32_t ea_ = D_I2F_SIGNED_B3C0; ctx->f[2].u = ld64(base, ea_); }
    R(0) = 0x43300000u;
    R(4) = R(4) ^ 0x80000000u;
    LFS(1, F_90);
    gm_set_u32(R(1) + 12, R(4));
    gm_set_u32(R(1) + 8, R(0));
    { uint32_t ea_ = (R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
    NV_R(31, R(3));
    FS(2, F(0) - F(2));
    BL(0x80029B7Cu, hle_fn_80028930);
    LFS(1, F_0_B3B0);
    R(3) = R(31) + 1760;
    BL(0x80029B88u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(0, F_0_B3B0);
    R(0) = 20;
    STFS(R(31) + 232, 0);
    R(3) = R(31) + 916;
    STFS(R(31) + 236, 0);
    STFS(R(31) + 240, 0);
    gm_set_u32(R(31) + 1700, R(0));
    R(12) = gm_u32(R(31) + 916);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    ctx->lr = 0x80029BB4u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(3) + 0);
    R(4) = GM_HA(D_80358004);
    R(4) = D_80358004;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ctx->lr = 0x80029BCCu; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + 4);
        R(3) = GM_HA(D_802EE500);
        R(3) = D_802EE500;
        R(0) = rotl32(R(0), 2) & 0xCu;
        R(0) = gm_u32(R(3) + R(0));
        gm_set_u32(R(31) + 1856, R(0));
    }
    R(3) = 0;
    R(0) = 1;
    gm_set_u16(R(31) + 1728, R(3));
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80029C10: a leaf */
static void eb2_29c10(GM_CTX) {

}

/* 0x80029C20: calls SmoothRotation__FPsss, m3d::banm_c::getCurrentFrame, fn_800295A0, fn_80028B60,
 * m3d::banm_c::setUpdateRate, dAudio::cvtSndObjctPos, SndObjctCmnEmy::startSound, fn_80029600,
 * m3d::fanm_c::isAnimationDone, fn_80028930, fn_80028780; virtual calls; a 48-byte frame */
static void eb2_29c20(GM_CTX) {
    I2_FN(0x80029C20u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1412);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1412;
    ctx->lr = 0x80029C50u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(31) + 1760);
    R(3) = R(31) + 1760;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x80029C64u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    ctx->lr = 0x80029C78u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = gm_u32(R(31) + 864);
    R(0) = 1;
    gm_set_u32(R(31) + 1712, R(0));
    if (CMPS(R(3), 1) == 0) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 748);
        ctx->ctr = R(12);
        ctx->lr = 0x80029CCCu; ppc_call_indirect(ctx, base, ctx->ctr);
        gm_set_u8(R(31) + 840, R(3));
        R(0) = rotl32(R(3), 1) & 0x1FEu;
        R(3) = D_8042B3A0;
        R(5) = 1536;
        R(4) = (uint32_t)(int16_t)gm_u16(R(3) + R(0));
        R(3) = R(31) + 258;
        BL(0x80029CE8u, hle_SmoothRotation__FPsss);
        R(3) = gm_u32(R(31) + 1700);
        { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        gm_set_u32(R(31) + 1700, R(0));
        if (!CR_BIT(ctx, 1)) {
            R(3) = R(31) + 1760;
            BL(0x80029D00u, hle_getCurrentFrame__Q23m3d6banm_cFv);
            R(3) = 60;
            R(0) = 2;
            STFS(R(31) + 1868, 1);
            gm_set_u32(R(31) + 1700, R(3));
            gm_set_u32(R(31) + 864, R(0));
        }
    } else {
        if (CMPS(R(3), 2) == 0) {
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 748);
            ctx->ctr = R(12);
            ctx->lr = 0x80029D2Cu; ppc_call_indirect(ctx, base, ctx->ctr);
            gm_set_u8(R(31) + 840, R(3));
            R(0) = rotl32(R(3), 1) & 0x1FEu;
            R(3) = D_8042B3A0;
            R(5) = 1536;
            R(4) = (uint32_t)(int16_t)gm_u16(R(3) + R(0));
            R(3) = R(31) + 258;
            BL(0x80029D48u, hle_SmoothRotation__FPsss);
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 740);
            ctx->ctr = R(12);
            ctx->lr = 0x80029D5Cu; ppc_call_indirect(ctx, base, ctx->ctr);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            gm_set_u32(R(31) + 1864, R(3));
            R(4) = R(3);
            if (!CR_BIT(ctx, 0)) {
                R(3) = R(31);
                BL(0x80029D74u, hle_fn_800295A0);
                R(3) = gm_u32(R(31) + 1700);
                { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
                CR0(ctx, R(0));
                gm_set_u32(R(31) + 1700, R(0));
                if (CR_BIT(ctx, 1)) {
                    if (CMPS(R(0), 40) < 0) {
                        R(12) = gm_u32(R(31) + 96);
                        R(3) = R(31);
                        R(12) = gm_u32(R(12) + 752);
                        ctx->ctr = R(12);
                        ctx->lr = 0x80029DACu; ppc_call_indirect(ctx, base, ctx->ctr);
                    }
                } else {
                    R(0) = 3;
                    gm_set_u32(R(31) + 864, R(0));
                }
            }
        } else {
            if (CMPS(R(3), 3) == 0) {
                R(12) = gm_u32(R(31) + 96);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 748);
                ctx->ctr = R(12);
                ctx->lr = 0x80029DC4u; ppc_call_indirect(ctx, base, ctx->ctr);
                gm_set_u8(R(31) + 840, R(3));
                R(0) = rotl32(R(3), 1) & 0x1FEu;
                R(3) = D_8042B3A0;
                R(5) = 1536;
                R(4) = (uint32_t)(int16_t)gm_u16(R(3) + R(0));
                R(3) = R(31) + 258;
                BL(0x80029DE0u, hle_SmoothRotation__FPsss);
                R(4) = gm_u32(R(31) + 1864);
                NV_R(29, R(3));
                R(3) = R(31);
                BL(0x80029DF0u, hle_fn_800295A0);
                R(12) = gm_u32(R(31) + 96);
                NV_R(30, R(3));
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 752);
                ctx->ctr = R(12);
                ctx->lr = 0x80029E08u; ppc_call_indirect(ctx, base, ctx->ctr);
                if (CMPS(R(30), 0) != 0) {
                    if (CMPS(R(29), 0) != 0) {
                        R(12) = gm_u32(R(31) + 96);
                        R(3) = R(31);
                        R(12) = gm_u32(R(12) + 752);
                        ctx->ctr = R(12);
                        ctx->lr = 0x80029E2Cu; ppc_call_indirect(ctx, base, ctx->ctr);
                        R(3) = 5;
                        R(0) = 4;
                        gm_set_u32(R(31) + 1700, R(3));
                        gm_set_u32(R(31) + 864, R(0));
                    }
                }
            } else {
                if (CMPS(R(3), 4) == 0) {
                    R(12) = gm_u32(R(31) + 96);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 752);
                    ctx->ctr = R(12);
                    ctx->lr = 0x80029E54u; ppc_call_indirect(ctx, base, ctx->ctr);
                    R(4) = gm_u32(R(31) + 1700);
                    { uint32_t a_ = R(4); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
                    CR0(ctx, R(0));
                    gm_set_u32(R(31) + 1700, R(0));
                    if (!CR_BIT(ctx, 1)) {
                        if (CMPS(R(3), 0) != 0) {
                            R(3) = R(31) + 1760;
                            BL(0x80029E74u, hle_getCurrentFrame__Q23m3d6banm_cFv);
                            LFS(2, F_0_B3B0);
                            R(3) = R(31);
                            BL(0x80029E80u, hle_fn_80028B60);
                            LFS(1, F_0_B3B0);
                            R(3) = R(31) + 1760;
                            BL(0x80029E8Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
                            NV_R(29, gm_u32(D_AUDIO_G_P_SND_OBJ_EMY));
                            R(3) = R(1) + 8;
                            R(4) = R(31) + 172;
                            BL(0x80029E9Cu, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
                            R(3) = R(29);
                            R(5) = R(1) + 8;
                            R(4) = 431;
                            R(6) = 0;
                            BL(0x80029EB0u, hle_startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul);
                            R(3) = R(31);
                            BL(0x80029EB8u, hle_fn_80029600);
                            R(0) = 5;
                            gm_set_u32(R(31) + 864, R(0));
                        }
                    }
                } else {
                    if (CMPS(R(3), 5) == 0) {
                        R(3) = R(31) + 1412;
                        BL(0x80029ECCu, hle_isAnimationDone__Q23m3d6fanm_cFv);
                        if (CMPS(R(3), 0) != 0) {
                            R(3) = gm_u32(R(31) + 1856);
                            { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
                            CR0(ctx, R(0));
                            gm_set_u32(R(31) + 1856, R(0));
                            if (!CR_BIT(ctx, 1)) {
                                R(3) = 70;
                                R(0) = 0x43300000u;
                                R(3) = R(3) ^ 0x80000000u;
                                gm_set_u32(R(1) + 20, R(3));
                                { uint32_t ea_ = D_I2F_SIGNED_B3C0; ctx->f[1].u = ld64(base, ea_); }
                                R(3) = R(31);
                                gm_set_u32(R(1) + 16, R(0));
                                { uint32_t ea_ = (R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
                                FS(1, F(0) - F(1));
                                BL(0x80029F40u, hle_fn_80028780);
                                LFS(1, F_0_B3B0);
                                R(3) = R(31) + 1760;
                                BL(0x80029F4Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
                                R(3) = 20;
                                R(0) = 6;
                                gm_set_u32(R(31) + 1700, R(3));
                                gm_set_u32(R(31) + 864, R(0));
                            } else {
                                R(3) = R(31) + 1760;
                                BL(0x80029EECu, hle_getCurrentFrame__Q23m3d6banm_cFv);
                                LFS(2, F_0_B3B0);
                                R(3) = R(31);
                                BL(0x80029EF8u, hle_fn_80028930);
                                LFS(1, F_0_B3B0);
                                R(3) = R(31) + 1760;
                                BL(0x80029F04u, hle_setUpdateRate__Q23m3d6banm_cFf);
                                R(3) = 5;
                                R(0) = 2;
                                gm_set_u32(R(31) + 1700, R(3));
                                gm_set_u32(R(31) + 864, R(0));
                            }
                        }
                    } else {
                        if (CMPS(R(3), 6) == 0) {
                            R(3) = R(31) + 1728;
                            R(4) = 0;
                            R(5) = 512;
                            BL(0x80029F70u, hle_SmoothRotation__FPsss);
                            R(3) = gm_u32(R(31) + 1700);
                            { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
                            CR0(ctx, R(0));
                            gm_set_u32(R(31) + 1700, R(0));
                            if (!CR_BIT(ctx, 1)) {
                                LFS(1, F_1_B3A4);
                                R(3) = R(31) + 1760;
                                BL(0x80029F8Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
                                LFS(1, F_1_B3A4);
                                R(3) = R(31) + 1412;
                                BL(0x80029F98u, hle_setUpdateRate__Q23m3d6banm_cFf);
                                R(12) = gm_u32(R(31) + 96);
                                R(4) = GM_HA(D_80352EEC);
                                R(3) = R(31);
                                R(12) = gm_u32(R(12) + 212);
                                R(4) = D_80352EEC;
                                ctx->ctr = R(12);
                                ctx->lr = 0x80029FB4u; ppc_call_indirect(ctx, base, ctx->ctr);
                            }
                        }
                    }
                }
            }
        }
    }
}

/* 0x80029FD0: a leaf */
static void eb2_29fd0(GM_CTX) {
    R(3) = -1;
}

/* 0x80029FE0: a leaf */
static void eb2_29fe0(GM_CTX) {
    R(3) = 1;
}

/* 0x80029FF0: calls fn_800286F0 */
static void eb2_29ff0(GM_CTX) {
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
    if (CMPS(R(0), 0) < 0) {
        R(0) = 0;
        gm_set_u8(R(3) + 840, R(0));
    } else {
        R(0) = 1;
        gm_set_u8(R(3) + 840, R(0));
    }
    R(0) = 32;
    gm_set_u32(R(3) + 1700, R(0));
    R(4) = 1;
    hle_fn_800286F0(ctx, base);
}

/* 0x8002A020: a leaf */
static void eb2_2a020(GM_CTX) {

}

/* 0x8002A030: calls doSpriteMovement, SmoothRotation__FPsss; virtual calls; a 16-byte frame */
static void eb2_2a030(GM_CTX) {
    I2_FN(0x8002A030u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1412);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    R(3) = R(3) + 1412;
    ctx->lr = 0x8002A058u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(31) + 1760);
    R(3) = R(31) + 1760;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x8002A06Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    ctx->lr = 0x8002A080u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    ctx->lr = 0x8002A094u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(31);
    BL(0x8002A09Cu, hle_doSpriteMovement);
    R(3) = R(31) + 1728;
    R(4) = 0;
    R(5) = 512;
    BL(0x8002A0ACu, hle_SmoothRotation__FPsss);
    R(4) = GM_HA(D_8042C1A0);
    R(0) = gm_u8(R(31) + 840);
    R(4) = D_8042C1A0;
    R(3) = gm_u32(R(31) + 1700);
    R(4) = gm_u8(R(4) + R(0));
    R(0) = R(3) - 1;
    R(5) = (uint32_t)(int16_t)gm_u16(R(31) + 258);
    R(3) = (uint32_t)(int8_t)R(4);
    gm_set_u32(R(31) + 1700, R(0));
    R(3) = (int32_t)R(3) * 2340;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 18);
    R(0) = (uint32_t)(int16_t)R(3);
    R(0) = R(5) + R(0);
    gm_set_u16(R(31) + 258, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(0) = 0;
        gm_set_u32(R(31) + 1712, R(0));
    }
    R(0) = gm_u32(R(31) + 1700);
    if (CMPS(R(0), 0) <= 0) {
        R(0) = 72;
        gm_set_u32(R(31) + 1700, R(0));
        R(4) = GM_HA(D_80352E2C);
        R(3) = R(31);
        R(12) = gm_u32(R(31) + 96);
        R(4) = D_80352E2C;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        ctx->lr = 0x8002A120u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x8002A140: a leaf */
static void eb2_2a140(GM_CTX) {

}

/* 0x8002A150: calls fn_8002D0C0 */
static void eb2_2a150(GM_CTX) {
    hle_fn_8002D0C0(ctx, base);
}

/* 0x8002A160: a leaf */
static void eb2_2a160(GM_CTX) {

}

/* 0x8002A170: a leaf */
static void eb2_2a170(GM_CTX) {

}

/* 0x8002A180: calls fn_800A0DC0; a 16-byte frame */
static void eb2_2a180(GM_CTX) {
    I2_FN(0x8002A180u);
    R(4) = 0;
    BL(0x8002A194u, hle_fn_800A0DC0);
    R(3) = 1;
}

/* 0x8002A1B0: a leaf */
static void eb2_2a1b0(GM_CTX) {
    R(3) = 0;
}

/* 0x8002A1C0: a leaf */
static void eb2_2a1c0(GM_CTX) {
    R(3) = 0;
}

/* 0x8002A1D0: a leaf */
static void eb2_2a1d0(GM_CTX) {
    R(3) = 0;
}

/* 0x8002A1E0: a leaf */
static void eb2_2a1e0(GM_CTX) {
    R(3) = 0;
}

/* 0x8002A220: a leaf */
static void eb2_2a220(GM_CTX) {

}

/* 0x8002A230: calls fn_8002A850, dStateBase_c::__ct, __register_global_object, fn_8002A840,
 * fn_8002A830, fn_8002A820, fn_8002A810, fn_8002A800; a 256-byte frame */
static void eb2_2a230(GM_CTX) {
    I2_FN(0x8002A230u);
    NV_R(29, GM_HA(STR_80303068));
    NV_R(28, GM_HA(D_80352E20));
    NV_R(29, STR_80303068);
    R(5) = R(29) + 976;
    R(11) = gm_u32(R(29) + 976);
    R(4) = R(29) + 988;
    R(3) = R(29) + 1000;
    R(10) = gm_u32(R(5) + 4);
    NV_R(28, D_80352E20);
    R(9) = gm_u32(R(5) + 8);
    NV_R(25, R(29) + 1192);
    R(8) = gm_u32(R(29) + 988);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1000);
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
    BL(0x8002A2B0u, hle_fn_8002A850);
    NV_R(26, R(3));
    R(4) = R(25);
    R(3) = R(28) + 12;
    BL(0x8002A2C0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    NV_R(25, gm_u32(R(1) + 212));
    R(12) = gm_u32(R(1) + 216);
    NV_R(30, GM_HA(VT_DSTATEBASE_C));
    R(11) = gm_u32(R(1) + 220);
    NV_R(30, VT_DSTATEBASE_C);
    R(10) = gm_u32(R(1) + 200);
    NV_R(31, GM_HA(FN_8002A7A0));
    R(9) = gm_u32(R(1) + 204);
    R(4) = FN_8002A7A0;
    R(8) = gm_u32(R(1) + 208);
    R(5) = R(28) + 0;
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
    gm_set_u32(R(28) + 12, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x8002A32Cu, __register_global_object_802DC780);
    R(5) = R(29) + 1012;
    R(4) = R(29) + 1024;
    R(3) = R(29) + 1036;
    R(11) = gm_u32(R(29) + 1012);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1224);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1024);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1036);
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
    BL(0x8002A388u, hle_fn_8002A840);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 76;
    BL(0x8002A398u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 76;
    NV_R(25, gm_u32(R(1) + 176));
    R(12) = gm_u32(R(1) + 180);
    R(4) = R(31) - 22624;
    R(11) = gm_u32(R(1) + 184);
    R(5) = R(28) + 64;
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
    gm_set_u32(R(28) + 76, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x8002A3F8u, __register_global_object_802DC780);
    R(5) = R(29) + 1048;
    R(4) = R(29) + 1060;
    R(3) = R(29) + 1072;
    R(11) = gm_u32(R(29) + 1048);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1256);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1060);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1072);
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
    BL(0x8002A454u, hle_fn_8002A830);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 140;
    BL(0x8002A464u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 140;
    NV_R(25, gm_u32(R(1) + 140));
    R(12) = gm_u32(R(1) + 144);
    R(4) = R(31) - 22624;
    R(11) = gm_u32(R(1) + 148);
    R(5) = R(28) + 128;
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
    gm_set_u32(R(28) + 140, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x8002A4C4u, __register_global_object_802DC780);
    R(5) = R(29) + 1084;
    R(4) = R(29) + 1096;
    R(3) = R(29) + 1108;
    R(11) = gm_u32(R(29) + 1084);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1288);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1096);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1108);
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
    BL(0x8002A520u, hle_fn_8002A820);
    NV_R(25, R(3));
    R(4) = R(27);
    R(3) = R(28) + 204;
    BL(0x8002A530u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 204;
    NV_R(26, gm_u32(R(1) + 104));
    R(12) = gm_u32(R(1) + 108);
    R(4) = R(31) - 22624;
    R(11) = gm_u32(R(1) + 112);
    R(5) = R(28) + 192;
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
    gm_set_u32(R(28) + 204, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x8002A590u, __register_global_object_802DC780);
    R(5) = R(29) + 1120;
    R(4) = R(29) + 1132;
    R(3) = R(29) + 1144;
    R(11) = gm_u32(R(29) + 1120);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1324);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1132);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1144);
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
    BL(0x8002A5ECu, hle_fn_8002A810);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 268;
    BL(0x8002A5FCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 268;
    NV_R(27, gm_u32(R(1) + 68));
    R(12) = gm_u32(R(1) + 72);
    R(4) = R(31) - 22624;
    R(11) = gm_u32(R(1) + 76);
    R(5) = R(28) + 256;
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
    gm_set_u32(R(28) + 268, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x8002A65Cu, __register_global_object_802DC780);
    R(5) = R(29) + 1156;
    R(4) = R(29) + 1168;
    R(3) = R(29) + 1180;
    R(11) = gm_u32(R(29) + 1156);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1360);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1168);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1180);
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
    BL(0x8002A6B8u, hle_fn_8002A800);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 332;
    BL(0x8002A6C8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 332;
    NV_R(27, gm_u32(R(1) + 32));
    R(12) = gm_u32(R(1) + 36);
    R(4) = R(31) - 22624;
    R(11) = gm_u32(R(1) + 40);
    R(5) = R(28) + 320;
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
    gm_set_u32(R(28) + 332, R(30));
    gm_set_u32(R(3) + 48, R(29));
    BL(0x8002A728u, __register_global_object_802DC780);
    R(11) = R(1) + 256;
}

/* ================================================================== daEnDoor_c (the doors' base: EN_DOOR, EN_OBAKEDOOR, EN_TORIDEDOOR, EN_CASTLEDOOR ...) */

/* 0x8002A800: a leaf */
static void eb2_2a800(GM_CTX) {
    R(3) = GM_HA(D_8035334C);
    R(3) = D_8035334C;
}

/* 0x8002A810: a leaf */
static void eb2_2a810(GM_CTX) {
    R(3) = GM_HA(D_8035338C);
    R(3) = D_8035338C;
}

/* 0x8002A820: a leaf */
static void eb2_2a820(GM_CTX) {
    R(3) = GM_HA(D_8035330C);
    R(3) = D_8035330C;
}

/* 0x8002A830: a leaf */
static void eb2_2a830(GM_CTX) {
    R(3) = GM_HA(D_803532CC);
    R(3) = D_803532CC;
}

/* 0x8002A840: a leaf */
static void eb2_2a840(GM_CTX) {
    R(3) = GM_HA(D_8035328C);
    R(3) = D_8035328C;
}

/* 0x8002A850: a leaf */
static void eb2_2a850(GM_CTX) {
    R(3) = GM_HA(D_8035324C);
    R(3) = D_8035324C;
}

/* 0x8002AB40: calls fBase_c::search; a 16-byte frame */
static void eb2_2ab40(GM_CTX) {
    I2_FN(0x8002AB40u);
    NV_R(31, R(3));
    R(3) = 0;
    for (;;) {
        R(4) = R(3);
        R(3) = 419;
        BL(0x8002AB78u, hle_search__7fBase_cF6ActorsP7fBase_c);
        if (CMPS(R(3), 0) != 0) {
            GM_LOOP();
            R(0) = gm_u8(R(3) + 924);
            if (CMPU(R(31), R(0)) == 0) {
                return;
            }
        } else {
            R(3) = 0;
            return;
        }
    }
}

/* 0x8002ABA0: calls fBase_c::search; a 16-byte frame */
static void eb2_2aba0(GM_CTX) {
    I2_FN(0x8002ABA0u);
    NV_R(31, R(3));
    R(3) = 0;
    for (;;) {
        R(4) = R(3);
        R(3) = 420;
        BL(0x8002ABD8u, hle_search__7fBase_cF6ActorsP7fBase_c);
        if (CMPS(R(3), 0) != 0) {
            GM_LOOP();
            R(0) = gm_u8(R(3) + 994);
            if (CMPU(R(31), R(0)) == 0) {
                return;
            }
        } else {
            R(3) = 0;
            return;
        }
    }
}

/* 0x8002AC00 FindRotationController: calls fn_8002AB40, fn_8002ABA0; a 16-byte frame */
static void eb2_FindRotationController(GM_CTX) {
    I2_FN(0x8002AC00u);
    NV_R(31, R(3));
    BL(0x8002AC18u, hle_fn_8002AB40);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        BL(0x8002AC2Cu, hle_fn_8002ABA0);
    }
}

/* 0x8002AC40: a leaf; a 32-byte frame */
static void eb2_2ac40(GM_CTX) {
    GM_FN(0x8002AC40u); GM_NV_KEEP;
    R(0) = gm_u32(R(4) + 0);
    gm_set_u32(R(3) + 1468, R(0));
    LFS(3, R(3) + 180);
    LFS(0, R(4) + 180);
    LFS(2, R(3) + 176);
    FS(3, F(3) - F(0));
    LFS(1, R(4) + 176);
    LFS(0, R(4) + 172);
    FS(2, F(2) - F(1));
    LFS(1, R(3) + 172);
    STFS(R(1) + 16, 3);
    FS(0, F(1) - F(0));
    STFS(R(1) + 12, 2);
    STFS(R(1) + 8, 0);
    STFS(R(3) + 1472, 0);
    STFS(R(3) + 1476, 2);
    STFS(R(3) + 1480, 3);
}

/* 0x8002AC90: calls nw4r::math::CosFIdx, nw4r::math::SinFIdx; a 48-byte frame */
static void eb2_2ac90(GM_CTX) {
    I2_FN(0x8002AC90u);
    R(5) = R(1) + 10;
    NV_R(30, R(3));
    NV_R(31, (uint32_t)(int16_t)gm_u16(R(4) + 260));
    LFS(0, R(4) + 180);
    LFS(1, R(4) + 176);
    NV_R(31, R(31) + 16384);
    LFS(2, R(4) + 172);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 1496);
    STFS(R(1) + 12, 2);
    R(0) = R(31) + R(0);
    gm_set_u16(R(3) + 260, R(0));
    gm_set_u16(R(1) + 10, R(31));
    STFS(R(1) + 16, 1);
    STFS(R(1) + 20, 0);
    { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, F_0_00390625_B3C8);
    FS(1, F(0) * F(1));
    BL(0x8002ACF4u, hle_CosFIdx__Q24nw4r4mathFf);
    gm_set_u16(R(1) + 8, R(31));
    R(3) = R(1) + 8;
    ctx->f[31].u = ctx->f[1].u;
    { uint32_t ea_ = (R(3) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, F_0_00390625_B3C8);
    FS(1, F(0) * F(1));
    BL(0x8002AD10u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(2, R(30) + 1472);
    LFS(6, R(30) + 1476);
    FS(5, F(2) * F(31));
    LFS(3, R(1) + 12);
    FS(4, F(6) * F(1));
    LFS(0, R(1) + 16);
    FS(2, F(2) * F(1));
    FS(1, F(6) * F(31));
    FS(4, F(5) - F(4));
    FS(1, F(2) + F(1));
    FS(2, F(3) + F(4));
    FS(0, F(0) + F(1));
    STFS(R(30) + 172, 2);
    STFS(R(30) + 176, 0);
}

/* 0x8002AD70: calls fBase_c::search, fn_8002AC90; a 16-byte frame */
static void eb2_2ad70(GM_CTX) {
    I2_FN(0x8002AD70u);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 1468);
    BL(0x8002AD90u, hle_search__7fBase_cFUi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = R(31);
        BL(0x8002ADA8u, hle_fn_8002AC90);
    }
    R(3) = R(31);
}

/* 0x8002ADD0: calls FindRotationController, fn_8002AC40, fn_8002AC90; virtual calls; a 16-byte
 * frame */
static void eb2_2add0(GM_CTX) {
    I2_FN(0x8002ADD0u);
    NV_R(30, R(3));
    R(3) = R(4);
    BL(0x8002ADF0u, hle_FindRotationController);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = R(31);
        BL(0x8002AE08u, hle_fn_8002AC40);
        R(3) = R(30);
        R(4) = R(31);
        BL(0x8002AE14u, hle_fn_8002AC90);
        R(12) = gm_u32(R(30) + 96);
        R(4) = GM_HA(D_80353090);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_80353090;
        ctx->ctr = R(12);
        ctx->lr = 0x8002AE30u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
    R(3) = R(31);
}

/* 0x8002AE50: calls fn_8002AFD0, fn_8002ADD0; virtual calls; a 16-byte frame */
static void eb2_2ae50(GM_CTX) {
    I2_FN(0x8002AE50u);
    NV_R(31, R(3));
    BL(0x8002AE68u, hle_fn_8002AFD0);
    LFS(6, F_1_B3CC);
    R(3) = R(31);
    LFS(5, F_0_B3D0);
    LFS(4, F_24_B3D4);
    LFS(3, F_32_B3D8);
    LFS(2, F_48_B3DC);
    LFS(1, F_80);
    LFS(0, F_256);
    STFS(R(31) + 220, 6);
    STFS(R(31) + 224, 6);
    STFS(R(31) + 228, 6);
    STFS(R(31) + 208, 5);
    STFS(R(31) + 212, 4);
    STFS(R(31) + 216, 5);
    STFS(R(31) + 800, 5);
    STFS(R(31) + 804, 4);
    STFS(R(31) + 792, 3);
    STFS(R(31) + 796, 2);
    STFS(R(31) + 808, 1);
    STFS(R(31) + 812, 0);
    R(12) = gm_u32(R(31) + 96);
    R(12) = gm_u32(R(12) + 656);
    ctx->ctr = R(12);
    ctx->lr = 0x8002AEC8u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = gm_u8(R(31) + 910);
    R(3) = R(31);
    R(0) = R(0) & 0xF7u;
    CR0(ctx, R(0));
    gm_set_u8(R(31) + 910, R(0));
    R(12) = gm_u32(R(31) + 96);
    R(12) = gm_u32(R(12) + 652);
    ctx->ctr = R(12);
    ctx->lr = 0x8002AEE8u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 660);
    ctx->ctr = R(12);
    ctx->lr = 0x8002AEFCu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(5) = gm_u32(R(31) + 4);
    R(4) = 0;
    LFS(0, F_32_B3D8);
    R(6) = rotl32(R(5), 24) & 0x1u;
    CR0(ctx, R(6));
    R(3) = rotl32(R(5), 2) & 0xC000u;
    STFS(R(31) + 180, 0);
    R(0) = (uint32_t)-(int32_t)R(6);
    gm_set_u32(R(31) + 1468, R(4));
    R(0) = R(0) |R(6);
    R(0) = rotl32(R(0), 1) & 0x1u;
    gm_set_u16(R(31) + 1496, R(3));
    gm_set_u8(R(31) + 1498, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 96);
        R(4) = GM_HA(D_80353090);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_80353090;
        ctx->ctr = R(12);
        ctx->lr = 0x8002AF84u; ppc_call_indirect(ctx, base, ctx->ctr);
    } else {
        gm_set_u8(R(31) + 1499, R(5));
        R(3) = R(31);
        R(4) = R(5) & 0xFFu;
        BL(0x8002AF40u, hle_fn_8002ADD0);
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(31) + 96);
            R(4) = GM_HA(D_80352FD0);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = D_80352FD0;
            ctx->ctr = R(12);
            ctx->lr = 0x8002AF64u; ppc_call_indirect(ctx, base, ctx->ctr);
        }
    }
    R(3) = 1;
}

/* 0x8002AFA0: a leaf */
static void eb2_2afa0(GM_CTX) {

}

/* 0x8002AFB0: a leaf */
static void eb2_2afb0(GM_CTX) {

}

/* 0x8002AFC0: calls ActivePhysics_AddToList */
static void eb2_2afc0(GM_CTX) {
    R(3) = R(3) + 328;
    hle_ActivePhysics_AddToList(ctx, base);
}

/* 0x8002AFD0: calls dHeapAllocator_c::createFrmHeap, dHeapAllocator_c::adjustFrmHeap; virtual
 * calls; a 16-byte frame */
static void eb2_2afd0(GM_CTX) {
    I2_FN(0x8002AFD0u);
    R(4) = GM_HA(M_HEAP_GAME_HEAPS);
    R(6) = 0;
    R(7) = 32;
    NV_R(31, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(M_HEAP_GAME_HEAPS);
    R(4) = -1;
    BL(0x8002B000u, hle_createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 648);
    ctx->ctr = R(12);
    ctx->lr = 0x8002B014u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(31) + 1316;
    BL(0x8002B01Cu, hle_adjustFrmHeap__16dHeapAllocator_cFv);
}

/* 0x8002B030: a leaf */
static void eb2_2b030(GM_CTX) {

}

/* 0x8002B040: calls fn_8002AD70, dStageActor_c::Delete, dStageActor_c::checkZoneBoundaries,
 * fn_8002B180; virtual calls; a 16-byte frame */
static void eb2_2b040(GM_CTX) {
    I2_FN(0x8002B040u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 1498);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0;
        BL(0x8002B094u, hle_checkZoneBoundaries__13dStageActor_cFUi);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 1;
            return;
        }
    } else {
        R(0) = gm_u32(R(3) + 1468);
        if (CMPS(R(0), 0) != 0) {
            BL(0x8002B070u, hle_fn_8002AD70);
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x8002B084u, hle_Delete__13dStageActor_cFUc);
                R(3) = 1;
                return;
            }
        }
    }
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ctx->lr = 0x8002B0B8u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(31);
    BL(0x8002B0C0u, hle_fn_8002B180);
    R(3) = 1;
}

/* 0x8002B0E0: virtual calls; a 16-byte frame */
static void eb2_2b0e0(GM_CTX) {
    I2_FN(0x8002B0E0u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x8002B0FCu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = 1;
}

/* 0x8002B110: calls fn_8016A5D0; virtual calls; a 16-byte frame */
static void eb2_2b110(GM_CTX) {
    I2_FN(0x8002B110u);
    NV_R(31, R(3));
    BL(0x8002B128u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 1336);
    if (CMPU(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(31) + 1412);
        R(3) = R(31) + 1412;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ctx->lr = 0x8002B148u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ctx->lr = 0x8002B15Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    }
    R(3) = 1;
}

/* 0x8002B180: calls fn_80064AF0, PSMTXTrans, mMtx::applyRotationY, mMtx::applyRotationX,
 * mMtx::applyRotationZ, m3d::mdl_c::setDrawMatrix, m3d::mdl_c::setScale, m3d::mdl_c::calcWorld; a
 * 48-byte frame */
static void eb2_2b180(GM_CTX) {
    I2_FN(0x8002B180u);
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
    BL(0x8002B1D4u, hle_fn_80064AF0);
    LFS(1, R(1) + 28);
    R(3) = R(31) + 124;
    LFS(2, R(1) + 32);
    LFS(3, R(1) + 36);
    BL(0x8002B1E8u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(R(1) + 22);
    R(3) = R(31) + 124;
    gm_set_u16(R(1) + 16, R(0));
    R(4) = R(1) + 16;
    BL(0x8002B1FCu, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(R(1) + 20);
    R(3) = R(31) + 124;
    gm_set_u16(R(1) + 12, R(0));
    R(4) = R(1) + 12;
    BL(0x8002B210u, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(R(1) + 24);
    R(3) = R(31) + 124;
    gm_set_u16(R(1) + 8, R(0));
    R(4) = R(1) + 8;
    BL(0x8002B224u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x8002B230u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 220;
    BL(0x8002B23Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x8002B248u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x8002B260: calls fn_8013F100, fn_8002B3C0, fn_8013F1C0; virtual calls; a 32-byte frame */
static void eb2_2b260(GM_CTX) {
    I2_FN(0x8002B260u);
    NV_R(29, R(3));
    NV_R(31, gm_u32(R(4) + 4));
    R(0) = gm_u8(R(31) + 908);
    if (CMPU(R(0), 0x1u) == 0) {
        NV_R(30, gm_u32(R(3) + 4));
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 644);
        ctx->ctr = R(12);
        ctx->lr = 0x8002B2A4u; ppc_call_indirect(ctx, base, ctx->ctr);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(30);
            BL(0x8002B30Cu, hle_fn_8002B3C0);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(31);
                R(4) = R(30);
                BL(0x8002B320u, hle_fn_8013F1C0);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = 1;
                    gm_set_u32(R(30) + 1492, R(0));
                    R(0) = gm_u8(R(29) + 161);
                    R(0) = R(0) | 0x2u;
                    gm_set_u8(R(29) + 161, R(0));
                }
            }
        } else {
            R(3) = R(31);
            BL(0x8002B2B4u, hle_fn_8013F100);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(30) + 96);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 640);
                ctx->ctr = R(12);
                ctx->lr = 0x8002B2D0u; ppc_call_indirect(ctx, base, ctx->ctr);
                if (CMPS(R(3), 0) != 0) {
                    R(12) = gm_u32(R(30) + 96);
                    R(4) = GM_HA(D_803530D0);
                    R(3) = R(30);
                    R(12) = gm_u32(R(12) + 212);
                    R(4) = D_803530D0;
                    ctx->ctr = R(12);
                    ctx->lr = 0x8002B2F4u; ppc_call_indirect(ctx, base, ctx->ctr);
                }
                R(0) = gm_u8(R(29) + 161);
                R(0) = R(0) | 0x2u;
                gm_set_u8(R(29) + 161, R(0));
            }
        }
    }
}

/* 0x8002B360: a leaf */
static void eb2_2b360(GM_CTX) {
    R(3) = 0;
}

/* 0x8002B370: virtual calls; a 16-byte frame */
static void eb2_2b370(GM_CTX) {
    I2_FN(0x8002B370u);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ctx->lr = 0x8002B38Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(3) + 0);
    R(4) = GM_HA(D_80353090);
    R(4) = D_80353090;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x8002B3A4u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x8002B3C0: virtual calls; a 16-byte frame */
static void eb2_2b3c0(GM_CTX) {
    I2_FN(0x8002B3C0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 640);
    ctx->ctr = R(12);
    ctx->lr = 0x8002B3E4u; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        ctx->lr = 0x8002B408u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(3) + 0);
        R(4) = GM_HA(D_80353010);
        R(4) = D_80353010;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        ctx->lr = 0x8002B420u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) |R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + 1484);
            if (CMPS(R(0), 1) == 0) {
                R(3) = 1;
                return;
            }
        }
        R(3) = 0;
    } else {
        R(3) = 1;
    }
}

/* 0x8002B460: a leaf */
static void eb2_2b460(GM_CTX) {

}

/* 0x8002B470: a leaf */
static void eb2_2b470(GM_CTX) {

}

/* 0x8002B480: calls fn_8002ADD0 */
static void eb2_2b480(GM_CTX) {
    R(4) = gm_u8(R(3) + 1499);
    hle_fn_8002ADD0(ctx, base);
}

/* 0x8002B490: virtual calls; a 16-byte frame */
static void eb2_2b490(GM_CTX) {
    I2_FN(0x8002B490u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 668);
    ctx->ctr = R(12);
    ctx->lr = 0x8002B4B4u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 672);
    ctx->ctr = R(12);
    ctx->lr = 0x8002B4C8u; ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x8002B4E0: a leaf */
static void eb2_2b4e0(GM_CTX) {

}

/* 0x8002B4F0: a leaf */
static void eb2_2b4f0(GM_CTX) {

}

/* 0x8002B500: a leaf */
static void eb2_2b500(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 1488, R(0));
}

/* 0x8002B510: calls m3d::fanm_c::isAnimationDone; virtual calls; a 16-byte frame */
static void eb2_2b510(GM_CTX) {
    I2_FN(0x8002B510u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    ctx->lr = 0x8002B538u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(31) + 1412;
    BL(0x8002B540u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(31) + 1484);
        R(3) = 1;
        gm_set_u32(R(31) + 1488, R(3));
        if (CMPS(R(0), 3) == 0) {
            R(12) = gm_u32(R(31) + 96);
            R(4) = GM_HA(D_80353050);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = D_80353050;
            ctx->ctr = R(12);
            ctx->lr = 0x8002B578u; ppc_call_indirect(ctx, base, ctx->ctr);
        }
    }
}

/* 0x8002B590: calls dAudio::cvtSndObjctPos, SndObjctCmnMap::startSound,
 * Actor_GetVec3WithValuesAdded, mEf::createEffect, dActorMng_c::createUpCoin; a 48-byte frame */
static void eb2_2b590(GM_CTX) {
    I2_FN(0x8002B590u);
    NV_R(30, R(3));
    R(3) = R(1) + 8;
    NV_R(31, gm_u32(D_AUDIO_G_P_SND_OBJ_MAP));
    R(4) = R(30) + 172;
    BL(0x8002B5B8u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(31);
    R(5) = R(1) + 8;
    R(4) = 661;
    R(6) = 0;
    BL(0x8002B5CCu, hle_startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul);
    R(4) = R(30);
    R(3) = R(1) + 28;
    BL(0x8002B5D8u, hle_Actor_GetVec3WithValuesAdded);
    LFS(0, F_2800);
    R(3) = GM_HA(STR_80303648);
    STFS(R(1) + 36, 0);
    R(3) = STR_80303648;
    R(5) = R(1) + 28;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x8002B5FCu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(4) = R(30);
    R(3) = R(1) + 16;
    BL(0x8002B608u, hle_Actor_GetVec3WithValuesAdded);
    R(3) = gm_u32(D_ACTOR_MNG_C_M_INSTANCE);
    R(4) = R(1) + 16;
    R(5) = 0;
    R(6) = 1;
    R(7) = 0;
    BL(0x8002B620u, hle_createUpCoin__11dActorMng_cFRC7mVec3_cUcUcUc);
}

/* 0x8002B640: a leaf */
static void eb2_2b640(GM_CTX) {

}

/* 0x8002B650: calls dStageActor_c::Delete */
static void eb2_2b650(GM_CTX) {
    R(4) = 1;
    hle_Delete__13dStageActor_cFUc(ctx, base);
}

/* 0x8002B660: virtual calls */
static void eb2_2b660(GM_CTX) {
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 676);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x8002B670: a leaf */
static void eb2_2b670(GM_CTX) {

}

/* 0x8002B680: a leaf */
static void eb2_2b680(GM_CTX) {

}

/* 0x8002B690: calls m3d::fanm_c::isAnimationDone; virtual calls; a 16-byte frame */
static void eb2_2b690(GM_CTX) {
    I2_FN(0x8002B690u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    ctx->lr = 0x8002B6B8u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 684);
    ctx->ctr = R(12);
    ctx->lr = 0x8002B6CCu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(31) + 1412;
    BL(0x8002B6D4u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 680);
        ctx->ctr = R(12);
        ctx->lr = 0x8002B6F0u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(31) + 96);
        R(4) = GM_HA(D_80353090);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_80353090;
        ctx->ctr = R(12);
        ctx->lr = 0x8002B70Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x8002B720: a leaf */
static void eb2_2b720(GM_CTX) {

}

/* 0x8002B730: a leaf */
static void eb2_2b730(GM_CTX) {

}

/* 0x8002B740: virtual calls */
static void eb2_2b740(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 1484, R(0));
    gm_set_u32(R(3) + 1492, R(0));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 688);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x8002B760: a leaf */
static void eb2_2b760(GM_CTX) {

}

/* 0x8002B770: a leaf */
static void eb2_2b770(GM_CTX) {

}

/* 0x8002B780: virtual calls; a 16-byte frame */
static void eb2_2b780(GM_CTX) {
    I2_FN(0x8002B780u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    ctx->lr = 0x8002B7A8u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 664);
    ctx->ctr = R(12);
    ctx->lr = 0x8002B7BCu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = gm_u32(R(31) + 1492);
    if (CMPS(R(0), 0) != 0) {
        R(3) = gm_u32(R(31) + 1484);
        R(0) = R(3) - 1;
        if (CMPU(R(0), 0x1u) <= 0) {
            R(12) = gm_u32(R(31) + 96);
            R(4) = GM_HA(D_80353010);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = D_80353010;
            ctx->ctr = R(12);
            ctx->lr = 0x8002B7F4u; ppc_call_indirect(ctx, base, ctx->ctr);
        }
    }
}

/* 0x8002B810: a leaf */
static void eb2_2b810(GM_CTX) {

}

/* 0x8002B820: a leaf */
static void eb2_2b820(GM_CTX) {
    R(3) = 0;
}

/* 0x8002B830: calls m3d::fanm_c::__dt, m3d::mdl_c::__dt, dHeapAllocator_c::__dt, dEn_c::__dt,
 * _Z17FreeFromGameHeap1Pv; a 16-byte frame */
static void eb2_2b830(GM_CTX) {
    I2_FN(0x8002B830u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8002B864u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x8002B870u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x8002B87Cu, hle___dt__16dHeapAllocator_cFv);
        R(3) = R(30);
        R(4) = 0;
        BL(0x8002B888u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8002B898u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8002B8C0: calls dStateBase_c::__ct, __register_global_object; a 224-byte frame */
static void eb2_2b8c0(GM_CTX) {
    I2_FN(0x8002B8C0u);
    NV_R(29, GM_HA(STR_80303648));
    NV_R(28, GM_HA(D_80352FC0));
    NV_R(29, STR_80303648);
    R(3) = R(29) + 708;
    NV_R(27, gm_u32(R(29) + 708));
    R(6) = R(29) + 720;
    R(5) = R(29) + 732;
    R(12) = gm_u32(R(3) + 4);
    NV_R(28, D_80352FC0);
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(29) + 888;
    R(10) = gm_u32(R(29) + 720);
    R(3) = R(28) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 732);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(1) + 152, R(27));
    gm_set_u32(R(1) + 156, R(12));
    gm_set_u32(R(1) + 160, R(11));
    gm_set_u32(R(1) + 164, R(10));
    gm_set_u32(R(1) + 168, R(9));
    gm_set_u32(R(1) + 172, R(8));
    gm_set_u32(R(1) + 176, R(7));
    gm_set_u32(R(1) + 180, R(6));
    gm_set_u32(R(1) + 184, R(0));
    BL(0x8002B944u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, GM_HA(VT_DSTATEBASE_C_80303A4C));
    R(3) = R(28) + 16;
    NV_R(27, gm_u32(R(1) + 176));
    NV_R(30, VT_DSTATEBASE_C_80303A4C);
    R(12) = gm_u32(R(1) + 180);
    NV_R(31, GM_HA(FN_8002BCC0));
    R(11) = gm_u32(R(1) + 184);
    R(4) = FN_8002BCC0;
    R(10) = gm_u32(R(1) + 164);
    R(5) = R(28) + 0;
    R(9) = gm_u32(R(1) + 168);
    R(8) = gm_u32(R(1) + 172);
    R(7) = gm_u32(R(1) + 152);
    R(6) = gm_u32(R(1) + 156);
    R(0) = gm_u32(R(1) + 160);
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
    BL(0x8002B9ACu, __register_global_object_802DC780);
    R(3) = R(29) + 744;
    R(6) = R(29) + 756;
    R(5) = R(29) + 768;
    NV_R(27, gm_u32(R(29) + 744));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 916;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 80;
    R(10) = gm_u32(R(29) + 756);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 768);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(1) + 116, R(27));
    gm_set_u32(R(1) + 120, R(12));
    gm_set_u32(R(1) + 124, R(11));
    gm_set_u32(R(1) + 128, R(10));
    gm_set_u32(R(1) + 132, R(9));
    gm_set_u32(R(1) + 136, R(8));
    gm_set_u32(R(1) + 140, R(7));
    gm_set_u32(R(1) + 144, R(6));
    gm_set_u32(R(1) + 148, R(0));
    BL(0x8002BA0Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 80;
    NV_R(27, gm_u32(R(1) + 140));
    R(12) = gm_u32(R(1) + 144);
    R(4) = R(31) - 17216;
    R(11) = gm_u32(R(1) + 148);
    R(5) = R(28) + 64;
    R(10) = gm_u32(R(1) + 128);
    R(9) = gm_u32(R(1) + 132);
    R(8) = gm_u32(R(1) + 136);
    R(7) = gm_u32(R(1) + 116);
    R(6) = gm_u32(R(1) + 120);
    R(0) = gm_u32(R(1) + 124);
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
    BL(0x8002BA68u, __register_global_object_802DC780);
    R(3) = R(29) + 780;
    R(6) = R(29) + 792;
    R(5) = R(29) + 804;
    NV_R(27, gm_u32(R(29) + 780));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 944;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 144;
    R(10) = gm_u32(R(29) + 792);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 804);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(1) + 80, R(27));
    gm_set_u32(R(1) + 84, R(12));
    gm_set_u32(R(1) + 88, R(11));
    gm_set_u32(R(1) + 92, R(10));
    gm_set_u32(R(1) + 96, R(9));
    gm_set_u32(R(1) + 100, R(8));
    gm_set_u32(R(1) + 104, R(7));
    gm_set_u32(R(1) + 108, R(6));
    gm_set_u32(R(1) + 112, R(0));
    BL(0x8002BAC8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 144;
    NV_R(27, gm_u32(R(1) + 104));
    R(12) = gm_u32(R(1) + 108);
    R(4) = R(31) - 17216;
    R(11) = gm_u32(R(1) + 112);
    R(5) = R(28) + 128;
    R(10) = gm_u32(R(1) + 92);
    R(9) = gm_u32(R(1) + 96);
    R(8) = gm_u32(R(1) + 100);
    R(7) = gm_u32(R(1) + 80);
    R(6) = gm_u32(R(1) + 84);
    R(0) = gm_u32(R(1) + 88);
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
    BL(0x8002BB24u, __register_global_object_802DC780);
    R(3) = R(29) + 816;
    R(6) = R(29) + 828;
    R(5) = R(29) + 840;
    NV_R(27, gm_u32(R(29) + 816));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 972;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 208;
    R(10) = gm_u32(R(29) + 828);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 840);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(1) + 44, R(27));
    gm_set_u32(R(1) + 48, R(12));
    gm_set_u32(R(1) + 52, R(11));
    gm_set_u32(R(1) + 56, R(10));
    gm_set_u32(R(1) + 60, R(9));
    gm_set_u32(R(1) + 64, R(8));
    gm_set_u32(R(1) + 68, R(7));
    gm_set_u32(R(1) + 72, R(6));
    gm_set_u32(R(1) + 76, R(0));
    BL(0x8002BB84u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 208;
    NV_R(27, gm_u32(R(1) + 68));
    R(12) = gm_u32(R(1) + 72);
    R(4) = R(31) - 17216;
    R(11) = gm_u32(R(1) + 76);
    R(5) = R(28) + 192;
    R(10) = gm_u32(R(1) + 56);
    R(9) = gm_u32(R(1) + 60);
    R(8) = gm_u32(R(1) + 64);
    R(7) = gm_u32(R(1) + 44);
    R(6) = gm_u32(R(1) + 48);
    R(0) = gm_u32(R(1) + 52);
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
    BL(0x8002BBE0u, __register_global_object_802DC780);
    R(3) = R(29) + 852;
    R(6) = R(29) + 864;
    R(5) = R(29) + 876;
    NV_R(27, gm_u32(R(29) + 852));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 1000;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 272;
    R(10) = gm_u32(R(29) + 864);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 876);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(R(1) + 8, R(27));
    gm_set_u32(R(1) + 12, R(12));
    gm_set_u32(R(1) + 16, R(11));
    gm_set_u32(R(1) + 20, R(10));
    gm_set_u32(R(1) + 24, R(9));
    gm_set_u32(R(1) + 28, R(8));
    gm_set_u32(R(1) + 32, R(7));
    gm_set_u32(R(1) + 36, R(6));
    gm_set_u32(R(1) + 40, R(0));
    BL(0x8002BC40u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 272;
    NV_R(29, gm_u32(R(1) + 32));
    R(12) = gm_u32(R(1) + 36);
    R(7) = R(27);
    R(11) = gm_u32(R(1) + 40);
    R(4) = R(31) - 17216;
    R(10) = gm_u32(R(1) + 20);
    R(5) = R(28) + 256;
    R(9) = gm_u32(R(1) + 24);
    R(8) = gm_u32(R(1) + 28);
    R(6) = gm_u32(R(1) + 12);
    R(0) = gm_u32(R(1) + 16);
    gm_set_u32(R(28) + 272, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8002BC9Cu, __register_global_object_802DC780);
    R(11) = R(1) + 224;
}

/* ================================================================== daEnDpakkun_c (the pipe piranha plants: EN_*_DOKAN_PAKKUN) */

/* 0x8002BE40: a leaf */
static void eb2_2be40(GM_CTX) {
    R(4) = 1;
    R(0) = -16384;
    gm_set_u32(R(3) + 1700, R(4));
    gm_set_u16(R(3) + 258, R(0));
}

/* 0x8002BE60: calls nw4r::g3d::ResFile::GetResAnmChr, m3d::anmChr_c::bind, m3d::mdl_c::bindAnim,
 * m3d::banm_c::setUpdateRate, m3d::fanm_c::setCurrentFrame; a 48-byte frame */
static void eb2_2be60(GM_CTX) {
    I2_FN(0x8002BE60u);
    R(4) = GM_HA(STR_80303A80);
    R(4) = STR_80303A80;
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, R(3));
    R(3) = R(3) + 1344;
    BL(0x8002BE90u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 8, R(3));
    R(3) = R(31) + 1412;
    R(4) = R(31) + 1348;
    R(5) = R(1) + 8;
    R(6) = 0;
    BL(0x8002BEA8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    ctx->f[1].u = ctx->f[31].u;
    R(3) = R(31) + 1348;
    R(4) = R(31) + 1412;
    BL(0x8002BEB8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, F_1_B3E8);
    R(3) = R(31) + 1412;
    BL(0x8002BEC4u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, F_0_B3EC);
    R(3) = R(31) + 1412;
    BL(0x8002BED0u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
}

/* 0x8002BEF0: calls nw4r::g3d::ResFile::GetResAnmChr, m3d::anmChr_c::bind, m3d::mdl_c::bindAnim; a
 * 32-byte frame */
static void eb2_2bef0(GM_CTX) {
    I2_FN(0x8002BEF0u);
    R(4) = GM_HA(STR_80303A90);
    R(4) = STR_80303A90;
    NV_R(31, R(3));
    R(3) = R(3) + 1344;
    BL(0x8002BF14u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 8, R(3));
    R(3) = R(31) + 1412;
    R(4) = R(31) + 1348;
    R(5) = R(1) + 8;
    R(6) = 1;
    BL(0x8002BF2Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, F_1_B3E8);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 1412;
    BL(0x8002BF3Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
}

/* 0x8002BF50: calls fn_8002BE60 */
static void eb2_2bf50(GM_CTX) {
    LFS(1, F_4_B3F0);
    hle_fn_8002BE60(ctx, base);
}

/* 0x8002BF60: a leaf */
static void eb2_2bf60(GM_CTX) {
    R(0) = gm_u8(D_80429C60);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(6) = GM_HA(D_80353200);
        LFS(2, F_0_B3EC);
        R(5) = D_80353200;
        LFS(1, F_1_B3E8);
        LFS(0, F_M1_B400);
        R(0) = 1;
        STFS(D_80353200, 2);
        STFS(R(5) + 4, 1);
        STFS(R(5) + 8, 2);
        STFS(R(5) + 12, 0);
        STFS(R(5) + 16, 1);
        STFS(R(5) + 20, 2);
        STFS(R(5) + 24, 0);
        STFS(R(5) + 28, 2);
        gm_set_u8(D_80429C60, R(0));
    }
    R(0) = gm_u32(R(3) + 1704);
    R(5) = GM_HA(D_80353200);
    LFS(0, F_0_B3EC);
    R(5) = D_80353200;
    R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
    R(7) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    R(4) = R(5) + R(0);
    R(6) = D_8042B3F8;
    LFS(3, R(6) + R(7));
    LFS(2, R(5) + R(0));
    LFS(1, R(4) + 4);
    FS(2, F(3) * F(2));
    STFS(R(3) + 240, 0);
    FS(0, F(3) * F(1));
    STFS(R(3) + 232, 2);
    STFS(R(3) + 236, 0);
}

/* 0x8002BFF0: calls fn_8002BE60; virtual calls; a 16-byte frame */
static void eb2_2bff0(GM_CTX) {
    I2_FN(0x8002BFF0u);
    LFS(1, F_0_B3EC);
    NV_R(31, R(3));
    BL(0x8002C00Cu, hle_fn_8002BE60);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    ctx->lr = 0x8002C020u; ppc_call_indirect(ctx, base, ctx->ctr);
    LFS(2, R(31) + 1736);
    R(0) = 0;
    LFS(1, R(31) + 1740);
    LFS(0, R(31) + 1744);
    STFS(R(31) + 172, 2);
    STFS(R(31) + 176, 1);
    STFS(R(31) + 180, 0);
    gm_set_u32(R(31) + 1712, R(0));
}

/* 0x8002C060: a leaf */
static void eb2_2c060(GM_CTX) {

}

/* 0x8002C070: calls fn_8002DAB0; virtual calls; a 16-byte frame */
static void eb2_2c070(GM_CTX) {
    I2_FN(0x8002C070u);
    NV_R(31, R(3));
    BL(0x8002C088u, hle_fn_8002DAB0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 72;
        gm_set_u32(R(31) + 1700, R(0));
    }
    R(3) = gm_u32(R(31) + 1700);
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(31) + 1700, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 736);
        ctx->ctr = R(12);
        ctx->lr = 0x8002C0BCu; ppc_call_indirect(ctx, base, ctx->ctr);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 156);
            ctx->ctr = R(12);
            ctx->lr = 0x8002C0D8u; ppc_call_indirect(ctx, base, ctx->ctr);
            R(12) = gm_u32(R(31) + 96);
            R(4) = GM_HA(D_8035314C);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = D_8035314C;
            ctx->ctr = R(12);
            ctx->lr = 0x8002C0F4u; ppc_call_indirect(ctx, base, ctx->ctr);
        }
    }
}

/* 0x8002C110: a leaf */
static void eb2_2c110(GM_CTX) {
    R(3) = 1;
}

/* 0x8002C120: calls fn_8002BF60 */
static void eb2_2c120(GM_CTX) {
    R(4) = 32;
    R(0) = -16384;
    gm_set_u32(R(3) + 1700, R(4));
    R(4) = 0;
    gm_set_u16(R(3) + 258, R(0));
    hle_fn_8002BF60(ctx, base);
}

/* 0x8002C140: a leaf */
static void eb2_2c140(GM_CTX) {

}

/* 0x8002C150: calls doSpriteMovement; virtual calls; a 16-byte frame */
static void eb2_2c150(GM_CTX) {
    I2_FN(0x8002C150u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    ctx->lr = 0x8002C178u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(31);
    BL(0x8002C180u, hle_doSpriteMovement);
    R(3) = gm_u32(R(31) + 1700);
    R(0) = R(3) - 1;
    gm_set_u32(R(31) + 1700, R(0));
    if (CMPS(R(0), 18) <= 0) {
        R(0) = 1;
        gm_set_u32(R(31) + 1712, R(0));
    }
    R(0) = gm_u32(R(31) + 1700);
    if (CMPS(R(0), 0) > 0) {
        if (CMPS(R(0), 4) >= 0) {
            R(3) = (uint32_t)(int16_t)gm_u16(R(31) + 258);
            R(0) = R(3) + 2340;
            gm_set_u16(R(31) + 258, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = -16384;
                gm_set_u16(R(31) + 258, R(0));
            }
        }
    } else {
        R(12) = gm_u32(R(31) + 96);
        R(4) = GM_HA(D_8035318C);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_8035318C;
        ctx->ctr = R(12);
        ctx->lr = 0x8002C1C4u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x8002C200: a leaf */
static void eb2_2c200(GM_CTX) {
    LFS(0, F_0_B3EC);
    R(0) = 96;
    gm_set_u32(R(3) + 1700, R(0));
    STFS(R(3) + 232, 0);
    STFS(R(3) + 236, 0);
    STFS(R(3) + 240, 0);
}

/* 0x8002C220: a leaf */
static void eb2_2c220(GM_CTX) {

}

/* 0x8002C230: virtual calls; a 16-byte frame */
static void eb2_2c230(GM_CTX) {
    I2_FN(0x8002C230u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    ctx->lr = 0x8002C258u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = gm_u32(R(31) + 1700);
    R(0) = 1;
    gm_set_u32(R(31) + 1712, R(0));
    { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(31) + 1700, R(0));
    if (!CR_BIT(ctx, 1)) {
        R(12) = gm_u32(R(31) + 96);
        R(4) = GM_HA(D_803531CC);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_803531CC;
        ctx->ctr = R(12);
        ctx->lr = 0x8002C28Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x8002C2A0: calls fn_8002BF60 */
static void eb2_2c2a0(GM_CTX) {
    R(0) = 32;
    gm_set_u32(R(3) + 1700, R(0));
    R(4) = 1;
    hle_fn_8002BF60(ctx, base);
}

/* 0x8002C2B0: a leaf */
static void eb2_2c2b0(GM_CTX) {

}

/* 0x8002C2C0: calls doSpriteMovement; virtual calls; a 16-byte frame */
static void eb2_2c2c0(GM_CTX) {
    I2_FN(0x8002C2C0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    ctx->lr = 0x8002C2E8u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(31);
    BL(0x8002C2F0u, hle_doSpriteMovement);
    R(3) = gm_u32(R(31) + 1700);
    R(0) = R(3) - 1;
    gm_set_u32(R(31) + 1700, R(0));
    if (CMPS(R(0), 18) <= 0) {
        R(0) = 0;
        gm_set_u32(R(31) + 1712, R(0));
    }
    R(0) = gm_u32(R(31) + 1700);
    if (CMPS(R(0), 0) > 0) {
        if (CMPS(R(0), 28) <= 0) {
            R(3) = (uint32_t)(int16_t)gm_u16(R(31) + 258);
            R(0) = R(3) - 2340;
            gm_set_u16(R(31) + 258, R(0));
        }
    } else {
        R(3) = -16384;
        R(0) = 72;
        gm_set_u16(R(31) + 258, R(3));
        R(4) = GM_HA(D_8035310C);
        R(3) = R(31);
        gm_set_u32(R(31) + 1700, R(0));
        R(4) = D_8035310C;
        R(12) = gm_u32(R(31) + 96);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        ctx->lr = 0x8002C344u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x8002C370: calls ActivePhysics::__dt, m3d::fanm_c::__dt, m3d::mdl_c::__dt,
 * dHeapAllocator_c::__dt, dEn_c::__dt, _Z17FreeFromGameHeap1Pv; a 16-byte frame */
static void eb2_2c370(GM_CTX) {
    I2_FN(0x8002C370u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = -1;
            R(3) = R(3) + 1536;
            BL(0x8002C3A4u, hle___dt__13ActivePhysicsFv);
            { uint32_t a_ = R(30); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0;
                BL(0x8002C3B4u, hle___dt__Q23m3d6fanm_cFv);
            }
            R(3) = R(30) + 1348;
            R(4) = -1;
            BL(0x8002C3C0u, hle___dt__Q23m3d5mdl_cFv);
            R(3) = R(30) + 1316;
            R(4) = -1;
            BL(0x8002C3CCu, hle___dt__16dHeapAllocator_cFv);
            R(3) = R(30);
            R(4) = 0;
            BL(0x8002C3D8u, hle___dt__5dEn_cFv);
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8002C3E8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8002C410: calls fn_8002C880, dStateBase_c::__ct, __register_global_object, fn_8002C870,
 * fn_8002C860, fn_8002C850; a 192-byte frame */
static void eb2_2c410(GM_CTX) {
    I2_FN(0x8002C410u);
    NV_R(29, GM_HA(STR_80303A80));
    NV_R(28, GM_HA(D_80353100));
    NV_R(29, STR_80303A80);
    R(5) = R(29) + 768;
    R(11) = gm_u32(R(29) + 768);
    R(4) = R(29) + 780;
    R(3) = R(29) + 792;
    R(10) = gm_u32(R(5) + 4);
    NV_R(28, D_80353100);
    R(9) = gm_u32(R(5) + 8);
    NV_R(25, R(29) + 912);
    R(8) = gm_u32(R(29) + 780);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 792);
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
    BL(0x8002C490u, hle_fn_8002C880);
    NV_R(26, R(3));
    R(4) = R(25);
    R(3) = R(28) + 12;
    BL(0x8002C4A0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    NV_R(25, gm_u32(R(1) + 140));
    R(12) = gm_u32(R(1) + 144);
    NV_R(30, GM_HA(VT_DSTATEBASE_C_80303E90));
    R(11) = gm_u32(R(1) + 148);
    NV_R(30, VT_DSTATEBASE_C_80303E90);
    R(10) = gm_u32(R(1) + 128);
    NV_R(31, GM_HA(FN_8002C7F0));
    R(9) = gm_u32(R(1) + 132);
    R(4) = FN_8002C7F0;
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
    BL(0x8002C50Cu, __register_global_object_802DC780);
    R(5) = R(29) + 804;
    R(4) = R(29) + 816;
    R(3) = R(29) + 828;
    R(11) = gm_u32(R(29) + 804);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 940);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 816);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 828);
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
    BL(0x8002C568u, hle_fn_8002C870);
    NV_R(25, R(3));
    R(4) = R(27);
    R(3) = R(28) + 76;
    BL(0x8002C578u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 76;
    NV_R(26, gm_u32(R(1) + 104));
    R(12) = gm_u32(R(1) + 108);
    R(4) = R(31) - 14352;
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
    BL(0x8002C5D8u, __register_global_object_802DC780);
    R(5) = R(29) + 840;
    R(4) = R(29) + 852;
    R(3) = R(29) + 864;
    R(11) = gm_u32(R(29) + 840);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 972);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 852);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 864);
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
    BL(0x8002C634u, hle_fn_8002C860);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 140;
    BL(0x8002C644u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 140;
    NV_R(27, gm_u32(R(1) + 68));
    R(12) = gm_u32(R(1) + 72);
    R(4) = R(31) - 14352;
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
    BL(0x8002C6A4u, __register_global_object_802DC780);
    R(5) = R(29) + 876;
    R(4) = R(29) + 888;
    R(3) = R(29) + 900;
    R(11) = gm_u32(R(29) + 876);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1004);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 888);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 900);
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
    BL(0x8002C700u, hle_fn_8002C850);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 204;
    BL(0x8002C710u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 204;
    NV_R(27, gm_u32(R(1) + 32));
    R(12) = gm_u32(R(1) + 36);
    R(4) = R(31) - 14352;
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
    BL(0x8002C770u, __register_global_object_802DC780);
    R(11) = R(1) + 192;
}

/* ================================================================== daEnDpakkunBase_c (the pipe piranha plants' base) */

/* 0x8002C850: a leaf */
static void eb2_2c850(GM_CTX) {
    R(3) = GM_HA(D_8035330C);
    R(3) = D_8035330C;
}

/* 0x8002C860: a leaf */
static void eb2_2c860(GM_CTX) {
    R(3) = GM_HA(D_803532CC);
    R(3) = D_803532CC;
}

/* 0x8002C870: a leaf */
static void eb2_2c870(GM_CTX) {
    R(3) = GM_HA(D_8035328C);
    R(3) = D_8035328C;
}

/* 0x8002C880: a leaf */
static void eb2_2c880(GM_CTX) {
    R(3) = GM_HA(D_8035324C);
    R(3) = D_8035324C;
}

/* 0x8002CB70: a leaf */
static void eb2_2cb70(GM_CTX) {
    R(3) = GM_HA(D_STATE_BASE_C_M_NO_STATE);
    R(3) = D_STATE_BASE_C_M_NO_STATE;
}

/* 0x8002CB80: a leaf */
static void eb2_2cb80(GM_CTX) {
    R(3) = GM_HA(D_STATE_BASE_C_M_NO_STATE);
    R(3) = D_STATE_BASE_C_M_NO_STATE;
}

/* 0x8002CB90: a leaf */
static void eb2_2cb90(GM_CTX) {
    R(3) = GM_HA(D_STATE_BASE_C_M_NO_STATE);
    R(3) = D_STATE_BASE_C_M_NO_STATE;
}

/* 0x8002CBA0: a leaf */
static void eb2_2cba0(GM_CTX) {
    R(3) = GM_HA(D_STATE_BASE_C_M_NO_STATE);
    R(3) = D_STATE_BASE_C_M_NO_STATE;
}

/* 0x8002CBB0: a leaf */
static void eb2_2cbb0(GM_CTX) {
    R(3) = GM_HA(D_STATE_BASE_C_M_NO_STATE);
    R(3) = D_STATE_BASE_C_M_NO_STATE;
}

/* 0x8002CBC0: a leaf */
static void eb2_2cbc0(GM_CTX) {
    R(3) = GM_HA(D_STATE_BASE_C_M_NO_STATE);
    R(3) = D_STATE_BASE_C_M_NO_STATE;
}

/* 0x8002CBD0: calls fn_8002CD10, freezeMgr_c::setSomething, fn_8016A000, fn_8002D0C0; virtual
 * calls; a 16-byte frame */
static void eb2_2cbd0(GM_CTX) {
    I2_FN(0x8002CBD0u);
    NV_R(31, R(3));
    BL(0x8002CBE8u, hle_fn_8002CD10);
    R(3) = gm_u32(R(31) + 288);
    R(8) = 2;
    LFS(3, F_1_B40C);
    R(0) = 0;
    LFS(4, F_M2500_B408);
    R(7) = R(3) | 0x200u;
    LFS(2, F_0_B410);
    R(3) = R(31) + 1156;
    LFS(1, R(31) + 172);
    R(4) = 0;
    LFS(0, R(31) + 176);
    R(5) = 1;
    STFS(R(31) + 180, 4);
    R(6) = 1;
    STFS(R(31) + 220, 3);
    STFS(R(31) + 224, 3);
    STFS(R(31) + 228, 3);
    STFS(R(31) + 276, 2);
    gm_set_u8(R(31) + 877, R(8));
    gm_set_u32(R(31) + 288, R(7));
    STFS(R(31) + 1736, 1);
    STFS(R(31) + 1740, 0);
    STFS(R(31) + 1744, 4);
    gm_set_u32(R(31) + 1708, R(0));
    BL(0x8002CC4Cu, setSomething__11freezeMgr_cFUiUiUi_800B86F0);
    R(0) = 0;
    gm_set_u16(R(31) + 1716, R(0));
    R(3) = R(31) + 1348;
    R(4) = R(31) + 1752;
    gm_set_u16(R(31) + 1718, R(0));
    gm_set_u16(R(31) + 1720, R(0));
    gm_set_u16(R(31) + 1722, R(0));
    gm_set_u16(R(31) + 1724, R(0));
    gm_set_u16(R(31) + 1726, R(0));
    gm_set_u16(R(31) + 1728, R(0));
    gm_set_u16(R(31) + 1730, R(0));
    gm_set_u16(R(31) + 1732, R(0));
    BL(0x8002CC80u, hle_fn_8016A000);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 716);
    ctx->ctr = R(12);
    ctx->lr = 0x8002CC94u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 720);
    ctx->ctr = R(12);
    ctx->lr = 0x8002CCA8u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(31) + 96);
    R(4) = GM_HA(D_8035324C);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = D_8035324C;
    ctx->ctr = R(12);
    ctx->lr = 0x8002CCC4u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(31);
    BL(0x8002CCCCu, hle_fn_8002D0C0);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    ctx->lr = 0x8002CCE0u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = 1;
}

/* 0x8002CD00: a leaf */
static void eb2_2cd00(GM_CTX) {

}

/* 0x8002CD10: calls dHeapAllocator_c::createFrmHeap, dHeapAllocator_c::adjustFrmHeap; virtual
 * calls; a 16-byte frame */
static void eb2_2cd10(GM_CTX) {
    I2_FN(0x8002CD10u);
    R(4) = GM_HA(M_HEAP_GAME_HEAPS);
    R(6) = 0;
    R(7) = 32;
    NV_R(31, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(M_HEAP_GAME_HEAPS);
    R(4) = -1;
    BL(0x8002CD40u, hle_createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 724);
    ctx->ctr = R(12);
    ctx->lr = 0x8002CD54u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(31) + 1316;
    BL(0x8002CD5Cu, hle_adjustFrmHeap__16dHeapAllocator_cFv);
}

/* 0x8002CD70: calls _Z19RetrieveFileFromArcPvPcS0_, nw4r::g3d::ResFile::GetResMdl,
 * m3d::mdl_c::setup, sub, nw4r::g3d::ResFile::GetResAnmChr, m3d::anmChr_c::setup; a 32-byte frame
 * */
static void eb2_2cd70(GM_CTX) {
    I2_FN(0x8002CD70u);
    R(5) = GM_HA(STR_80303EF8);
    R(4) = STR_80427860;
    R(5) = STR_80303EF8;
    NV_R(30, R(3));
    R(6) = gm_u32(DVDCLASS);
    R(3) = R(6) + 4;
    BL(0x8002CDA0u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(4) = STR_80427860;
    BL(0x8002CDB0u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(30) + 1348;
    R(4) = R(1) + 16;
    R(5) = R(30) + 1316;
    R(6) = 2080;
    R(7) = 1;
    R(8) = 0;
    BL(0x8002CDD4u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1348;
    BL(0x8002CDDCu, hle_sub_80064BD0);
    R(4) = GM_HA(STR_80303F0C);
    R(3) = R(30) + 1344;
    R(4) = STR_80303F0C;
    BL(0x8002CDECu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 8, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(1) + 12;
    R(5) = R(1) + 8;
    gm_set_u32(R(1) + 12, R(31));
    R(6) = R(30) + 1316;
    R(7) = 0;
    BL(0x8002CE0Cu, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
}

/* 0x8002CE30: calls dStageActor_c::checkZoneBoundaries; virtual calls; a 16-byte frame */
static void eb2_2ce30(GM_CTX) {
    I2_FN(0x8002CE30u);
    do {
        NV_R(31, GM_HA(D_80353220));
        NV_R(31, D_80353220);
        NV_R(30, R(3));
        R(12) = gm_u32(R(3) + 916);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        R(3) = R(3) + 916;
        ctx->lr = 0x8002CE64u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        ctx->lr = 0x8002CE78u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(31) + 44;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        ctx->lr = 0x8002CE8Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) |R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            ctx->lr = 0x8002CEB0u; ppc_call_indirect(ctx, base, ctx->ctr);
            R(12) = gm_u32(R(3) + 0);
            R(4) = R(31) + 108;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            ctx->lr = 0x8002CEC4u; ppc_call_indirect(ctx, base, ctx->ctr);
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) |R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(30) + 916);
                R(3) = R(30) + 916;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                ctx->lr = 0x8002CEE8u; ppc_call_indirect(ctx, base, ctx->ctr);
                R(12) = gm_u32(R(3) + 0);
                R(4) = R(31) + 172;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                ctx->lr = 0x8002CEFCu; ppc_call_indirect(ctx, base, ctx->ctr);
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) |R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(30) + 916);
                    R(3) = R(30) + 916;
                    R(12) = gm_u32(R(12) + 40);
                    ctx->ctr = R(12);
                    ctx->lr = 0x8002CF20u; ppc_call_indirect(ctx, base, ctx->ctr);
                    R(12) = gm_u32(R(3) + 0);
                    R(4) = R(31) + 236;
                    R(12) = gm_u32(R(12) + 20);
                    ctx->ctr = R(12);
                    ctx->lr = 0x8002CF34u; ppc_call_indirect(ctx, base, ctx->ctr);
                    R(0) = (uint32_t)-(int32_t)R(3);
                    R(0) = R(0) |R(3);
                    R(0) = rotl32(R(0), 1) & 0x1u;
                    CR0(ctx, R(0));
                    if (CR_BIT(ctx, 2)) {
                        break;
                    }
                }
            }
        }
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 732);
        ctx->ctr = R(12);
        ctx->lr = 0x8002CF58u; ppc_call_indirect(ctx, base, ctx->ctr);
    } while (0);
    R(3) = R(30);
    R(4) = 0;
    BL(0x8002CF64u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
}

/* 0x8002CF80: calls ActivePhysics::clear, dEn_c::afterExecute; a 16-byte frame */
static void eb2_2cf80(GM_CTX) {
    I2_FN(0x8002CF80u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(3) + 1536;
        BL(0x8002CFACu, hle_clear__13ActivePhysicsFv);
    }
    R(3) = R(30);
    R(4) = R(31);
    BL(0x8002CFB8u, hle_afterExecute__5dEn_cFi);
}

/* 0x8002CFD0: calls dEn_c::beforeDraw; virtual calls; a 16-byte frame */
static void eb2_2cfd0(GM_CTX) {
    I2_FN(0x8002CFD0u);
    NV_R(31, R(3));
    BL(0x8002CFE8u, hle_beforeDraw__5dEn_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        ctx->lr = 0x8002D00Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(3) + 0);
        R(4) = GM_HA(D_8035324C);
        R(4) = D_8035324C;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        ctx->lr = 0x8002D024u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) |R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        R(0) = cntlzw(R(0));
        R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
    } else {
        R(3) = 0;
    }
}

/* 0x8002D050: virtual calls; a 16-byte frame */
static void eb2_2d050(GM_CTX) {
    I2_FN(0x8002D050u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x8002D06Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = 1;
}

/* 0x8002D080: a leaf */
static void eb2_2d080(GM_CTX) {

}

/* 0x8002D090: virtual calls; a 16-byte frame */
static void eb2_2d090(GM_CTX) {
    I2_FN(0x8002D090u);
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    ctx->lr = 0x8002D0ACu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = 1;
}

/* 0x8002D0C0: calls fn_80064AF0, PSMTXTrans, mMtx::applyRotationZ, PSMTXConcat,
 * mMtx::applyRotationX, mMtx::applyRotationY, m3d::mdl_c::setDrawMatrix, m3d::mdl_c::setScale,
 * m3d::mdl_c::calcWorld, fn_8002D260; virtual calls; a 176-byte frame */
static void eb2_2d0c0(GM_CTX) {
    I2_FN(0x8002D0C0u);
    R(5) = 1;
    R(4) = R(1) + 24;
    NV_R(31, R(3));
    LFS(0, R(3) + 180);
    LFS(1, R(3) + 176);
    LFS(2, R(3) + 172);
    STFS(R(1) + 32, 2);
    STFS(R(1) + 36, 1);
    STFS(R(1) + 40, 0);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 256);
    gm_set_u16(R(1) + 24, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
    gm_set_u16(R(1) + 26, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 260);
    R(3) = R(1) + 32;
    gm_set_u16(R(1) + 28, R(0));
    BL(0x8002D11Cu, hle_fn_80064AF0);
    LFS(3, R(1) + 40);
    R(3) = R(31) + 124;
    LFS(2, R(1) + 36);
    LFS(1, R(1) + 32);
    BL(0x8002D130u, PSMTXTrans_801C0BD0);
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    LFS(31, F_16_B414);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ctx->lr = 0x8002D148u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(3) + 0);
    R(4) = GM_HA(D_8035334C);
    R(4) = D_8035334C;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x8002D160u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(31, F_8_B418);
    }
    R(0) = gm_u16(R(1) + 28);
    R(3) = R(31) + 124;
    gm_set_u16(R(1) + 20, R(0));
    R(4) = R(1) + 20;
    BL(0x8002D188u, hle_applyRotationZ__4mMtxFPs);
    LFS(1, F_0_B410);
    ctx->f[2].u = ctx->f[31].u;
    R(3) = R(1) + 96;
    ctx->f[3].u = ctx->f[1].u;
    BL(0x8002D19Cu, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 124;
    R(4) = R(1) + 96;
    R(5) = R(3);
    BL(0x8002D1ACu, PSMTXConcat_801C0540);
    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 1748);
    R(3) = R(31) + 124;
    gm_set_u16(R(1) + 16, R(0));
    R(4) = R(1) + 16;
    BL(0x8002D1C0u, hle_applyRotationZ__4mMtxFPs);
    LFS(1, F_0_B410);
    ctx->f[2].u = ctx->f[31].u ^ 0x8000000000000000ull;
    R(3) = R(1) + 48;
    ctx->f[3].u = ctx->f[1].u;
    BL(0x8002D1D4u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 124;
    R(4) = R(1) + 48;
    R(5) = R(3);
    BL(0x8002D1E4u, PSMTXConcat_801C0540);
    R(0) = gm_u16(R(1) + 24);
    R(3) = R(31) + 124;
    gm_set_u16(R(1) + 12, R(0));
    R(4) = R(1) + 12;
    BL(0x8002D1F8u, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(R(1) + 26);
    R(3) = R(31) + 124;
    gm_set_u16(R(1) + 8, R(0));
    R(4) = R(1) + 8;
    BL(0x8002D20Cu, hle_applyRotationY__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x8002D218u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 220;
    BL(0x8002D224u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x8002D230u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(31);
    BL(0x8002D238u, hle_fn_8002D260);
}

/* 0x8002D260: calls fn_80168400, m3d::mdl_c::getMatrixForNode, fn_8016F130, PSMTXTrans,
 * PSMTXConcat; a 112-byte frame */
static void eb2_2d260(GM_CTX) {
    I2_FN(0x8002D260u);
    NV_R(31, R(3));
    R(3) = R(3) + 1348;
    BL(0x8002D27Cu, hle_fn_80168400);
    R(3) = R(31) + 1348;
    R(5) = R(1) + 56;
    R(4) = 7;
    BL(0x8002D28Cu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = R(1) + 56;
    R(4) = R(31) + 1476;
    BL(0x8002D298u, hle_fn_8016F130);
    R(3) = R(31) + 1348;
    R(5) = R(1) + 56;
    R(4) = 6;
    BL(0x8002D2A8u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = R(1) + 56;
    R(4) = R(31) + 1488;
    BL(0x8002D2B4u, hle_fn_8016F130);
    LFS(1, F_0_B410);
    R(3) = R(1) + 8;
    LFS(2, F_6);
    ctx->f[3].u = ctx->f[1].u;
    BL(0x8002D2C8u, PSMTXTrans_801C0BD0);
    R(3) = R(1) + 56;
    R(4) = R(1) + 8;
    R(5) = R(3);
    BL(0x8002D2D8u, PSMTXConcat_801C0540);
    R(3) = R(1) + 56;
    R(4) = R(31) + 1524;
    BL(0x8002D2E4u, hle_fn_8016F130);
    LFS(1, R(31) + 1532);
    R(3) = R(31) + 1348;
    LFS(0, F_48_B420);
    R(5) = R(1) + 56;
    LFS(2, R(31) + 1524);
    R(4) = 5;
    FS(0, F(1) - F(0));
    LFS(1, R(31) + 1528);
    STFS(R(31) + 1500, 2);
    STFS(R(31) + 1504, 1);
    STFS(R(31) + 1508, 0);
    BL(0x8002D314u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = R(1) + 56;
    R(4) = R(31) + 1512;
    BL(0x8002D320u, hle_fn_8016F130);
}

/* 0x8002D340: calls fn_8002DCB0; virtual calls; a 16-byte frame */
static void eb2_2d340(GM_CTX) {
    I2_FN(0x8002D340u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1708);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u8(R(3) + 912);
        if (CMPS(R(0), 0) == 0) {
            { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            ctx->lr = 0x8002D38Cu; ppc_call_indirect(ctx, base, ctx->ctr);
            R(12) = gm_u32(R(3) + 0);
            R(4) = GM_HA(D_80358004);
            R(4) = D_80358004;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            ctx->lr = 0x8002D3A4u; ppc_call_indirect(ctx, base, ctx->ctr);
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) |R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(31) + 916);
                R(3) = R(31) + 916;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                ctx->lr = 0x8002D3D0u; ppc_call_indirect(ctx, base, ctx->ctr);
                R(12) = gm_u32(R(3) + 0);
                R(4) = GM_HA(D_8035324C);
                R(4) = D_8035324C;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                ctx->lr = 0x8002D3E8u; ppc_call_indirect(ctx, base, ctx->ctr);
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) |R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(31);
                    BL(0x8002D408u, hle_fn_8002DCB0);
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

/* 0x8002D420: calls usedForDeterminingStatePress_or_playerCollision, dEn_c::yoshiCollision; a
 * 32-byte frame */
static void eb2_2d420(GM_CTX) {
    I2_FN(0x8002D420u);
    R(6) = 1;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x8002D44Cu, hle_usedForDeterminingStatePress_or_playerCollision);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(29);
        R(4) = R(30);
        R(5) = R(31);
        BL(0x8002D464u, hle_yoshiCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics);
    }
}

/* 0x8002D480: calls fn_80097E50, dEnCombo_c::getDamageScore, dScoreMng_c::ScoreSet,
 * dAudio::cvtSndObjctPos, SndObjctCmnEmy::startSound, Actor_GetVec3WithValuesAdded,
 * dActorMng_c::createUpCoin, fn_8002DB10; virtual calls; a 64-byte frame */
static void eb2_2d480(GM_CTX) {
    I2_FN(0x8002D480u);
    NV_R(28, R(3));
    R(0) = gm_u32(R(3) + 1708);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(R(3) + 4);
        R(0) = rotl32(R(0), 16) & 0x1u;
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            NV_R(30, gm_u32(R(5) + 4));
            LFS(2, R(3) + 180);
            R(12) = gm_u32(R(30) + 96);
            LFS(3, R(3) + 176);
            LFS(0, R(3) + 212);
            LFS(4, R(3) + 172);
            LFS(1, R(3) + 208);
            FS(0, F(3) + F(0));
            R(12) = gm_u32(R(12) + 108);
            R(3) = R(30);
            FS(1, F(4) + F(1));
            STFS(R(1) + 36, 2);
            STFS(R(1) + 28, 1);
            STFS(R(1) + 32, 0);
            ctx->ctr = R(12);
            ctx->lr = 0x8002D50Cu; ppc_call_indirect(ctx, base, ctx->ctr);
            NV_R(29, gm_u8(R(3) + 0));
            NV_R(29, (uint32_t)(int8_t)R(29));
            if (CMPU(R(29), 0x3u) <= 0) {
                NV_R(31, gm_u32(D_SCORE_MNG_C_M_INSTANCE));
                R(3) = R(28) + 1296;
                BL(0x8002D528u, hle_getDamageScore__10dEnCombo_cCFv);
                LFS(1, F_0_CC88);
                R(5) = R(3);
                LFS(2, F_24_CC8C);
                R(3) = R(31);
                R(4) = R(28);
                R(6) = R(29);
                BL(0x8002D544u, hle_ScoreSet__11dScoreMng_cFP8dActor_cUliff);
            }
            NV_R(31, gm_u32(D_AUDIO_G_P_SND_OBJ_EMY));
            R(3) = R(1) + 8;
            R(4) = R(28) + 172;
            BL(0x8002D554u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
            R(3) = R(31);
            R(5) = R(1) + 8;
            R(4) = 379;
            R(6) = 0;
            BL(0x8002D568u, hle_startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul);
            LFS(1, R(30) + 232);
            LFS(0, F_0_B410);
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            R(0) = ctx->cr;
            R(4) = R(28);
            R(0) = rotl32(R(0), 3) & 0x1u;
            R(3) = R(1) + 16;
            R(0) = cntlzw(R(0));
            NV_R(29, rotl32(R(0), 27) & 0xFFu);
            BL(0x8002D594u, hle_Actor_GetVec3WithValuesAdded);
            R(3) = gm_u32(D_ACTOR_MNG_C_M_INSTANCE);
            R(5) = R(29);
            R(4) = R(1) + 16;
            R(6) = 1;
            R(7) = 0;
            BL(0x8002D5ACu, hle_createUpCoin__11dActorMng_cFRC7mVec3_cUcUcUc);
            R(3) = R(28);
            R(4) = R(30);
            BL(0x8002D5B8u, hle_fn_8002DB10);
            R(3) = 1;
        } else {
            BL(0x8002D4C4u, hle_fn_80097E50);
            R(3) = 1;
        }
    } else {
        R(3) = 1;
    }
}

/* 0x8002D5E0: calls fn_80065B80, dEnCombo_c::getComboScore, dScoreMng_c::ScoreSet,
 * Actor_GetVec3WithValuesAdded, dActorMng_c::createUpCoin, fn_8002DB10; virtual calls; a 48-byte
 * frame */
static void eb2_2d5e0(GM_CTX) {
    I2_FN(0x8002D5E0u);
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 1708);
    if (CMPS(R(0), 0) == 0) {
        LFS(1, R(3) + 176);
        LFS(0, R(3) + 212);
        LFS(3, R(3) + 172);
        FS(0, F(1) + F(0));
        LFS(1, R(3) + 208);
        NV_R(31, gm_u32(R(5) + 4));
        R(5) = 0;
        LFS(2, R(3) + 180);
        FS(1, F(3) + F(1));
        STFS(R(1) + 28, 2);
        R(3) = R(31);
        R(4) = gm_u32(R(31) + 308);
        STFS(R(1) + 24, 0);
        STFS(R(1) + 20, 1);
        BL(0x8002D64Cu, hle_fn_80065B80);
        R(3) = gm_u32(R(31) + 308);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 308, R(0));
        if (CMPS(R(0), 8) >= 0) {
            R(0) = 8;
            gm_set_u32(R(31) + 308, R(0));
        }
        R(4) = gm_u32(R(31) + 308);
        R(3) = R(29) + 1296;
        BL(0x8002D674u, hle_getComboScore__10dEnCombo_cFi);
        R(12) = gm_u32(R(31) + 96);
        NV_R(30, R(3));
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        ctx->lr = 0x8002D68Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(6) = gm_u8(R(3) + 0);
        R(6) = (uint32_t)(int8_t)R(6);
        if (CMPU(R(6), 0x3u) <= 0) {
            R(3) = gm_u32(D_SCORE_MNG_C_M_INSTANCE);
            R(4) = R(29);
            LFS(1, F_0_CC88);
            R(5) = R(30);
            LFS(2, F_24_CC8C);
            BL(0x8002D6B4u, hle_ScoreSet__11dScoreMng_cFP8dActor_cUliff);
        }
        LFS(1, R(31) + 232);
        LFS(0, F_0_B410);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        R(0) = ctx->cr;
        R(4) = R(29);
        R(0) = rotl32(R(0), 3) & 0x1u;
        R(3) = R(1) + 8;
        R(0) = cntlzw(R(0));
        NV_R(30, rotl32(R(0), 27) & 0xFFu);
        BL(0x8002D6E0u, hle_Actor_GetVec3WithValuesAdded);
        R(3) = gm_u32(D_ACTOR_MNG_C_M_INSTANCE);
        R(5) = R(30);
        R(4) = R(1) + 8;
        R(6) = 1;
        R(7) = 0;
        BL(0x8002D6F8u, hle_createUpCoin__11dActorMng_cFRC7mVec3_cUcUcUc);
        R(3) = R(29);
        R(4) = R(31);
        BL(0x8002D704u, hle_fn_8002DB10);
        R(3) = 1;
    } else {
        R(3) = 1;
    }
}

/* 0x8002D730: calls dAudio::cvtSndObjctPos, SndObjctCmnEmy::startSound; virtual calls; a 32-byte
 * frame */
static void eb2_2d730(GM_CTX) {
    I2_FN(0x8002D730u);
    NV_R(29, R(3));
    NV_R(30, gm_u32(R(5) + 4));
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    ctx->lr = 0x8002D764u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = gm_u8(R(3) + 0);
    R(0) = (uint32_t)(int8_t)R(0);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(3) = R(29) + R(0);
    R(0) = gm_u16(R(3) + 1284);
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        NV_R(31, 16);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        ctx->lr = 0x8002D7A0u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(0) = gm_u8(R(3) + 0);
        R(0) = (uint32_t)(int8_t)R(0);
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(3) = R(29) + R(0);
        gm_set_u16(R(3) + 1284, R(31));
        LFS(1, R(30) + 172);
        LFS(0, R(29) + 172);
        cr_fcmp(ctx, 0, F(1), F(0));
        if (!CR_BIT(ctx, 1)) {
            LFS(2, F_M1_25);
        } else {
            LFS(2, F_1_25);
        }
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(4) = 1;
        LFS(1, F_4_5);
        R(12) = gm_u32(R(12) + 1020);
        R(5) = 0;
        R(6) = 0;
        ctx->ctr = R(12);
        ctx->lr = 0x8002D7F4u; ppc_call_indirect(ctx, base, ctx->ctr);
        NV_R(31, gm_u32(D_AUDIO_G_P_SND_OBJ_EMY));
        R(3) = R(1) + 8;
        R(4) = R(29) + 172;
        BL(0x8002D804u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
        R(3) = R(31);
        R(5) = R(1) + 8;
        R(4) = 353;
        R(6) = 0;
        BL(0x8002D818u, hle_startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul);
        R(3) = 1;
    } else {
        R(3) = 1;
    }
}

/* 0x8002D840: calls fn_80065B80, dEnCombo_c::calcPlStarCnt, dScoreMng_c::ScoreSet, fn_800954D0,
 * fn_8002DB10; virtual calls; a 64-byte frame */
static void eb2_2d840(GM_CTX) {
    I2_FN(0x8002D840u);
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(0) = gm_u32(R(3) + 1708);
    if (CMPS(R(0), 0) == 0) {
        NV_R(31, gm_u32(R(5) + 4));
        LFS(2, R(3) + 180);
        R(12) = gm_u32(R(31) + 96);
        LFS(3, R(3) + 176);
        LFS(0, R(3) + 212);
        LFS(4, R(3) + 172);
        LFS(1, R(3) + 208);
        FS(0, F(3) + F(0));
        R(12) = gm_u32(R(12) + 1000);
        R(3) = R(31);
        FS(1, F(4) + F(1));
        STFS(R(1) + 36, 2);
        STFS(R(1) + 28, 1);
        STFS(R(1) + 32, 0);
        ctx->ctr = R(12);
        ctx->lr = 0x8002D8B8u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(4) = (uint32_t)(int8_t)R(3);
        R(3) = R(31);
        R(5) = 0;
        BL(0x8002D8C8u, hle_fn_80065B80);
        R(3) = R(31);
        BL(0x8002D8D0u, hle_calcPlStarCnt__10dEnCombo_cFP8dActor_c);
        R(12) = gm_u32(R(31) + 96);
        NV_R(30, R(3));
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        ctx->lr = 0x8002D8E8u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(6) = gm_u8(R(3) + 0);
        R(6) = (uint32_t)(int8_t)R(6);
        if (CMPU(R(6), 0x3u) <= 0) {
            R(3) = gm_u32(D_SCORE_MNG_C_M_INSTANCE);
            R(4) = R(28);
            LFS(1, F_0_CC88);
            R(5) = R(30);
            LFS(2, F_24_CC8C);
            BL(0x8002D910u, hle_ScoreSet__11dScoreMng_cFP8dActor_cUliff);
        }
        LFS(1, R(29) + 148);
        R(3) = R(28);
        LFS(2, R(29) + 144);
        R(4) = R(1) + 16;
        LFS(0, F_5500_B430);
        STFS(R(1) + 8, 2);
        STFS(R(1) + 12, 1);
        STFS(R(1) + 16, 2);
        STFS(R(1) + 20, 1);
        STFS(R(1) + 24, 0);
        BL(0x8002D93Cu, hle_fn_800954D0);
        R(3) = R(28);
        R(4) = R(31);
        BL(0x8002D948u, hle_fn_8002DB10);
        R(3) = 1;
    } else {
        R(3) = 1;
    }
}

/* 0x8002D970 daPlBase_c::getStarCount: a leaf */
static void eb2_daPlBase_c_getStarCount(GM_CTX) {
    R(0) = gm_u8(R(3) + 4225);
    R(3) = (uint32_t)(int8_t)R(0);
}

/* 0x8002D980: calls fn_800954D0, fn_80065B80, dScoreMng_c::ScoreSet, dAudio::cvtSndObjctPos,
 * SndObjctCmnEmy::startSound, fn_8002DB10; virtual calls; a 64-byte frame */
static void eb2_2d980(GM_CTX) {
    I2_FN(0x8002D980u);
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 1708);
    if (CMPS(R(0), 0) == 0) {
        LFS(1, R(4) + 148);
        LFS(2, R(4) + 144);
        R(4) = R(1) + 24;
        NV_R(30, gm_u32(R(5) + 4));
        LFS(0, F_5500_B430);
        STFS(R(1) + 16, 2);
        STFS(R(1) + 20, 1);
        STFS(R(1) + 24, 2);
        STFS(R(1) + 28, 1);
        STFS(R(1) + 32, 0);
        BL(0x8002D9DCu, hle_fn_800954D0);
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        ctx->lr = 0x8002D9F0u; ppc_call_indirect(ctx, base, ctx->ctr);
        NV_R(31, gm_u8(R(3) + 0));
        NV_R(31, (uint32_t)(int8_t)R(31));
        if (CMPU(R(31), 0x3u) > 0) {
            NV_R(31, gm_u32(D_AUDIO_G_P_SND_OBJ_EMY));
            R(3) = R(1) + 8;
            R(4) = R(29) + 172;
            BL(0x8002DA5Cu, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
            R(3) = R(31);
            R(5) = R(1) + 8;
            R(4) = 379;
            R(6) = 0;
            BL(0x8002DA70u, hle_startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul);
        } else {
            R(4) = gm_u32(R(30) + 308);
            R(3) = R(30);
            R(5) = 0;
            BL(0x8002DA10u, hle_fn_80065B80);
            R(3) = gm_u32(R(30) + 308);
            R(0) = R(3) + 1;
            gm_set_u32(R(30) + 308, R(0));
            if (CMPS(R(0), 8) >= 0) {
                R(0) = 8;
                gm_set_u32(R(30) + 308, R(0));
            }
            R(3) = gm_u32(D_SCORE_MNG_C_M_INSTANCE);
            R(4) = R(29);
            R(5) = gm_u32(R(30) + 308);
            R(6) = R(31);
            LFS(1, F_0_CC88);
            LFS(2, F_24_CC8C);
            BL(0x8002DA48u, hle_ScoreSet__11dScoreMng_cFP8dActor_cUliff);
        }
        R(3) = R(29);
        R(4) = R(30);
        BL(0x8002DA7Cu, hle_fn_8002DB10);
        R(3) = 1;
    } else {
        R(3) = 1;
    }
}

/* 0x8002DAA0: calls dEn_c::bouncePlayer */
static void eb2_2daa0(GM_CTX) {
    LFS(1, F_0_2815_B434);
    LFS(0, D_8042A310);
    FS(1, F(1) + F(0));
    hle_bouncePlayer__5dEn_cFPvf(ctx, base);
}

/* 0x8002DAB0: calls daPyMng_c::getPlayer, fn_8004DD00; a 16-byte frame */
static void eb2_2dab0(GM_CTX) {
    I2_FN(0x8002DAB0u);
    NV_R(31, 0);
    for (;;) {
        R(3) = R(31);
        BL(0x8002DACCu, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            BL(0x8002DAD8u, hle_fn_8004DD00);
            if (CMPS(R(3), 0) != 0) {
                R(3) = 1;
                return;
            }
        }
        NV_R(31, R(31) + 1);
        if (CMPS(R(31), 4) < 0) {
            GM_LOOP();
        } else {
            R(3) = 0;
            return;
        }
    }
}

/* 0x8002DB10: calls fn_800CEA20, dAudio::cvtSndObjctPos, SndObjctCmnEmy::startSound,
 * Actor_GetVec3WithValuesAdded, mEf::createEffect, fn_8002DE80; virtual calls; a 48-byte frame */
static void eb2_2db10(GM_CTX) {
    I2_FN(0x8002DB10u);
    R(0) = 1;
    NV_R(30, R(4));
    NV_R(29, R(3));
    gm_set_u32(R(3) + 1708, R(0));
    R(3) = R(30);
    R(12) = gm_u32(R(30) + 96);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    ctx->lr = 0x8002DB4Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(4) = gm_u8(R(3) + 0);
    R(4) = (uint32_t)(int8_t)R(4);
    if (CMPU(R(4), 0x3u) <= 0) {
        R(3) = gm_u32(D_80429FB0);
        BL(0x8002DB64u, hle_fn_800CEA20);
    }
    NV_R(31, gm_u32(D_AUDIO_G_P_SND_OBJ_EMY));
    R(3) = R(1) + 8;
    R(4) = R(29) + 172;
    BL(0x8002DB74u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(31);
    R(5) = R(1) + 8;
    R(4) = 426;
    R(6) = 0;
    BL(0x8002DB88u, hle_startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul);
    R(4) = R(29);
    R(3) = R(1) + 16;
    BL(0x8002DB94u, hle_Actor_GetVec3WithValuesAdded);
    R(3) = GM_HA(STR_80303F1C);
    R(5) = R(1) + 16;
    R(3) = STR_80303F1C;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x8002DBB0u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = R(29);
    R(4) = R(30);
    BL(0x8002DBBCu, hle_fn_8002DE80);
}

/* 0x8002DBE0: calls nw4r::g3d::ResFile::GetResAnmChr, m3d::anmChr_c::bind, m3d::mdl_c::bindAnim,
 * m3d::fanm_c::setCurrentFrame; virtual calls; a 32-byte frame */
static void eb2_2dbe0(GM_CTX) {
    I2_FN(0x8002DBE0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 60);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    ctx->lr = 0x8002DC08u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(3) + 0);
    R(4) = GM_HA(D_803532CC);
    R(4) = D_803532CC;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    ctx->lr = 0x8002DC20u; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(3), 0) != 0) {
        R(4) = GM_HA(STR_80303F2C);
        R(3) = R(31) + 1344;
        R(4) = STR_80303F2C;
        BL(0x8002DC38u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(R(1) + 8, R(3));
        R(3) = R(31) + 1412;
        R(4) = R(31) + 1348;
        R(5) = R(1) + 8;
        R(6) = 1;
        BL(0x8002DC50u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, F_0_B410);
        R(3) = R(31) + 1348;
        R(4) = R(31) + 1412;
        BL(0x8002DC60u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, F_0_B410);
        R(3) = R(31) + 1412;
        BL(0x8002DC6Cu, hle_setCurrentFrame__Q23m3d6fanm_cFf);
    }
    R(0) = 0;
    gm_set_u16(R(31) + 1716, R(0));
    gm_set_u16(R(31) + 1718, R(0));
    gm_set_u16(R(31) + 1720, R(0));
    gm_set_u16(R(31) + 1722, R(0));
    gm_set_u16(R(31) + 1724, R(0));
    gm_set_u16(R(31) + 1726, R(0));
    gm_set_u16(R(31) + 1728, R(0));
    gm_set_u16(R(31) + 1730, R(0));
    gm_set_u16(R(31) + 1732, R(0));
}

/* 0x8002DCB0: calls Actor_GetVec3WithValuesAdded; a 64-byte frame */
static void eb2_2dcb0(GM_CTX) {
    I2_FN(0x8002DCB0u);
    NV_R(31, R(3));
    R(0) = gm_u8(D_80429C68);
    R(0) = (uint32_t)(int8_t)R(0);
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(4) = GM_HA(D_803533C0);
        LFS(1, F_12_B438);
        R(3) = D_803533C0;
        LFS(0, F_20);
        R(0) = 1;
        STFS(D_803533C0, 1);
        STFS(R(3) + 4, 0);
        STFS(R(3) + 8, 1);
        STFS(R(3) + 12, 0);
        STFS(R(3) + 16, 0);
        STFS(R(3) + 20, 1);
        STFS(R(3) + 24, 0);
        STFS(R(3) + 28, 1);
        gm_set_u8(D_80429C68, R(0));
    }
    R(4) = R(31);
    R(3) = R(1) + 8;
    BL(0x8002DD14u, hle_Actor_GetVec3WithValuesAdded);
    R(0) = gm_u32(R(31) + 1704);
    R(3) = GM_HA(D_803533C0);
    R(4) = gm_u32(D_BG_PARAMETER_C_MS_INSTANCE_P);
    R(3) = D_803533C0;
    R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
    LFS(1, R(1) + 8);
    LFS(0, R(3) + R(0));
    R(3) = R(3) + R(0);
    LFS(4, R(1) + 12);
    FS(5, F(1) + F(0));
    LFS(2, R(3) + 4);
    FS(1, F(1) - F(0));
    LFS(6, R(4) + 56);
    FS(3, F(4) + F(2));
    LFS(7, R(4) + 64);
    F(0) = frsp(F(5));
    LFS(8, R(4) + 60);
    LFS(9, R(4) + 68);
    FS(2, F(4) - F(2));
    FS(4, F(6) + F(7));
    STFS(R(1) + 24, 5);
    cr_fcmp(ctx, 0, F(0), F(6));
    STFS(R(1) + 28, 3);
    FS(7, F(8) - F(9));
    STFS(R(1) + 32, 5);
    STFS(R(1) + 36, 2);
    STFS(R(1) + 40, 1);
    STFS(R(1) + 44, 3);
    STFS(R(1) + 48, 1);
    STFS(R(1) + 52, 2);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        cr_fcmp(ctx, 0, F(0), F(4));
        if (CR_BIT(ctx, 0)) {
            F(0) = frsp(F(3));
            cr_fcmp(ctx, 0, F(0), F(8));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                cr_fcmp(ctx, 0, F(0), F(7));
                if (CR_BIT(ctx, 1)) {
                    R(3) = 1;
                    return;
                }
            }
        }
    }
    LFS(0, R(1) + 32);
    cr_fcmp(ctx, 0, F(0), F(6));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        cr_fcmp(ctx, 0, F(0), F(4));
        if (CR_BIT(ctx, 0)) {
            LFS(0, R(1) + 36);
            cr_fcmp(ctx, 0, F(0), F(8));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                cr_fcmp(ctx, 0, F(0), F(7));
                if (CR_BIT(ctx, 1)) {
                    R(3) = 1;
                    return;
                }
            }
        }
    }
    LFS(0, R(1) + 40);
    cr_fcmp(ctx, 0, F(0), F(6));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        cr_fcmp(ctx, 0, F(0), F(4));
        if (CR_BIT(ctx, 0)) {
            LFS(0, R(1) + 44);
            cr_fcmp(ctx, 0, F(0), F(8));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                cr_fcmp(ctx, 0, F(0), F(7));
                if (CR_BIT(ctx, 1)) {
                    R(3) = 1;
                    return;
                }
            }
        }
    }
    LFS(0, R(1) + 48);
    cr_fcmp(ctx, 0, F(0), F(6));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        cr_fcmp(ctx, 0, F(0), F(4));
        if (CR_BIT(ctx, 0)) {
            LFS(0, R(1) + 52);
            cr_fcmp(ctx, 0, F(0), F(8));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                cr_fcmp(ctx, 0, F(0), F(7));
                if (CR_BIT(ctx, 1)) {
                    R(3) = 1;
                    return;
                }
            }
        }
    }
    R(3) = 0;
}

/* 0x8002DE80: a leaf; a 48-byte frame */
static void eb2_2de80(GM_CTX) {
    GM_FRAME(48);                                /* (the PowerPC code makes it after its first two loads) */
    const gptr sp = gm_frame_sp;
    R(12) = D_802EE538;
    R(11) = gm_u32(R(12));
    R(10) = gm_u32(R(12) + 4);
    gm_set_u32(sp + 44, R(31));                  /* (r31 saved by hand, used as a temporary: 1) */
    R(31) = 1;
    R(9) = gm_u32(R(12) + 8);
    R(7) = gm_u32(R(12) + 16);
    R(6) = gm_u32(R(12) + 20);
    R(5) = gm_u32(R(12) + 24);
    R(8) = gm_u32(R(12) + 12);
    R(0) = gm_u32(R(12) + 28);
    gm_set_u32(sp + 36, R(0));
    R(4) = gm_u8(R(3) + 840);
    gm_set_u32(sp + 8, R(11));
    R(0) = gm_u8(sp + 37);
    gm_set_u32(sp + 12, R(10));
    LFS(3, sp + 8);
    gm_set_u32(sp + 16, R(9));
    LFS(2, sp + 12);
    gm_set_u32(sp + 20, R(8));
    LFS(1, sp + 16);
    LFS(0, sp + 20);
    gm_set_u32(R(3) + 1708, R(31));
    gm_set_u8(R(3) + 1074, R(31));
    STFS(R(3) + 1044, 3);
    STFS(R(3) + 1048, 2);
    STFS(R(3) + 1052, 1);
    STFS(R(3) + 1056, 0);
    gm_set_u32(R(3) + 1060, R(7));
    gm_set_u32(R(3) + 1064, R(6));
    gm_set_u32(R(3) + 1068, R(5));
    gm_set_u8(R(3) + 1072, R(4));
    gm_set_u8(R(3) + 1073, R(0));
    gm_set_u32(sp + 24, R(7));
    R(31) = gm_u32(sp + 44);
    gm_set_u32(sp + 28, R(6));
    gm_set_u32(sp + 32, R(5));
    gm_set_u8(sp + 36, R(4));
}

/* 0x8002DF30: calls fn_800A8170; a 64-byte frame */
static void eb2_2df30(GM_CTX) {
    I2_FN(0x8002DF30u);
    NV_R(29, R(3));
    BL(0x8002DF50u, hle_fn_800A8170);
    NV_R(31, gm_u8(R(29) + 1113));
    R(12) = GM_HA(D_802EE558);
    { uint32_t ea_ = D_802EE558; R(11) = ld32(base, ea_); R(12) = ea_; }
    R(3) = GM_HA(D_8042C1B0);
    R(4) = rotl32(R(31), 2) & 0xFFFFFFFCu;
    NV_R(30, 1);
    R(7) = gm_u32(R(12) + 16);
    R(3) = D_8042C1B0;
    R(6) = gm_u32(R(12) + 20);
    R(5) = gm_u32(R(12) + 24);
    R(0) = gm_u32(R(12) + 28);
    gm_set_u32(R(1) + 36, R(0));
    R(0) = gm_u8(R(29) + 909);
    LFS(3, R(3) + R(4));
    LFS(2, F_3_9);
    LFS(1, F_M4_C2D8);
    LFS(0, F_M0_24375);
    R(10) = gm_u32(R(12) + 4);
    R(9) = gm_u32(R(12) + 8);
    R(8) = gm_u32(R(12) + 12);
    gm_set_u32(R(1) + 8, R(11));
    gm_set_u32(R(1) + 12, R(10));
    gm_set_u32(R(1) + 16, R(9));
    gm_set_u32(R(1) + 20, R(8));
    gm_set_u32(R(29) + 1708, R(30));
    gm_set_u8(R(29) + 1074, R(30));
    STFS(R(29) + 1044, 3);
    STFS(R(29) + 1048, 2);
    STFS(R(29) + 1052, 1);
    STFS(R(29) + 1056, 0);
    gm_set_u32(R(29) + 1060, R(7));
    gm_set_u32(R(29) + 1064, R(6));
    gm_set_u32(R(29) + 1068, R(5));
    gm_set_u8(R(29) + 1072, R(31));
    gm_set_u8(R(29) + 1073, R(0));
    gm_set_u8(R(1) + 36, R(31));
    gm_set_u8(R(1) + 37, R(0));
    gm_set_u32(R(1) + 24, R(7));
    gm_set_u32(R(1) + 28, R(6));
    gm_set_u32(R(1) + 32, R(5));
    STFS(R(1) + 8, 3);
    STFS(R(1) + 12, 2);
    STFS(R(1) + 16, 1);
    STFS(R(1) + 20, 0);
}

/* 0x8002E020: calls EffectManager_c::SetVsHitEffect, dEnemyMng_c::breakdownSE,
 * dEnemyMng_c::incQuakeComboCount, dEnCombo_c::getQuakeScore, dScoreMng_c::UnKnownScoreSet,
 * dEnCombo_c::getDamageScore; a 64-byte frame */
static void eb2_2e020(GM_CTX) {
    I2_FN(0x8002E020u);
    R(5) = GM_HA(D_80353220);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(5) = D_80353220;
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1704);
    LFS(2, R(3) + 1736);
    R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
    LFS(0, R(5) + R(0));
    R(5) = R(5) + R(0);
    LFS(1, R(5) + 4);
    FS(2, F(2) + F(0));
    LFS(0, F_5500_B430);
    STFS(R(1) + 8, 2);
    LFS(2, R(3) + 1740);
    FS(1, F(2) + F(1));
    STFS(R(1) + 16, 0);
    STFS(R(1) + 12, 1);
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 1) == 0) {
            R(3) = R(1) + 8;
            BL(0x8002E098u, SetVsHitEffect__15EffectManager_cFP7mVec3_c_800943D0);
        }
    } else {
        R(3) = R(1) + 8;
        BL(0x8002E084u, SetVsHitEffect__15EffectManager_cFP7mVec3_c_800943D0);
    }
    R(3) = gm_u32(D_ENEMY_MNG_C_M_INSTANCE);
    R(5) = R(30) + 172;
    R(4) = gm_u32(R(3) + 340);
    BL(0x8002E0A8u, hle_breakdownSE__11dEnemyMng_cFiRC7mVec3_c);
    R(3) = gm_u32(D_ENEMY_MNG_C_M_INSTANCE);
    R(4) = 0;
    BL(0x8002E0B4u, hle_incQuakeComboCount__11dEnemyMng_cFi);
    R(4) = gm_u32(D_ENEMY_MNG_C_M_INSTANCE);
    R(3) = R(30) + 1296;
    R(4) = gm_u32(R(4) + 340);
    BL(0x8002E0C4u, hle_getQuakeScore__10dEnCombo_cCFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(5) = R(3);
    if (!CR_BIT(ctx, 0)) {
        R(3) = gm_u32(D_SCORE_MNG_C_M_INSTANCE);
        R(4) = R(30);
        LFS(1, F_0_B410);
        LFS(2, F_24_B440);
        BL(0x8002E0E4u, hle_UnKnownScoreSet__11dScoreMng_cFP8dActor_cUlff);
    }
    R(0) = 1;
    gm_set_u32(R(30) + 1708, R(0));
    R(3) = gm_u32(D_ENEMY_MNG_C_M_INSTANCE);
    R(4) = gm_u32(D_SC_STAGE_C_M_EXE_FRAME);
    R(0) = gm_u32(R(3) + 340);
    NV_R(31, R(4) & 0x1u);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = R(31) ^ 0x1u;
        NV_R(31, R(0) & 0xFFu);
    }
    R(5) = GM_HA(D_802EE578);
    { uint32_t ea_ = D_802EE578; R(12) = ld32(base, ea_); R(5) = ea_; }
    R(4) = GM_HA(D_8042C1B0);
    R(0) = rotl32(R(31), 2) & 0x3FCu;
    R(11) = gm_u32(R(5) + 4);
    R(4) = D_8042C1B0;
    R(10) = gm_u32(R(5) + 8);
    R(3) = R(30) + 1296;
    R(9) = gm_u32(R(5) + 12);
    R(8) = gm_u32(R(5) + 16);
    R(7) = gm_u32(R(5) + 20);
    R(6) = gm_u32(R(5) + 24);
    R(5) = gm_u32(R(5) + 28);
    gm_set_u32(R(1) + 24, R(12));
    LFS(3, R(4) + R(0));
    gm_set_u32(R(1) + 28, R(11));
    LFS(2, F_3_9);
    gm_set_u32(R(1) + 32, R(10));
    LFS(1, F_M4_C2D8);
    gm_set_u32(R(1) + 36, R(9));
    LFS(0, F_M0_24375);
    gm_set_u32(R(1) + 40, R(8));
    gm_set_u32(R(1) + 44, R(7));
    gm_set_u32(R(1) + 48, R(6));
    gm_set_u32(R(1) + 52, R(5));
    STFS(R(1) + 24, 3);
    STFS(R(1) + 28, 2);
    STFS(R(1) + 32, 1);
    STFS(R(1) + 36, 0);
    BL(0x8002E184u, hle_getDamageScore__10dEnCombo_cCFv);
    LFS(2, R(1) + 28);
    R(6) = 1;
    LFS(3, R(1) + 24);
    LFS(1, R(1) + 32);
    LFS(0, R(1) + 36);
    R(5) = gm_u32(R(1) + 40);
    R(4) = gm_u32(R(1) + 48);
    R(0) = gm_u8(R(1) + 53);
    gm_set_u8(R(30) + 1074, R(6));
    STFS(R(30) + 1044, 3);
    STFS(R(30) + 1048, 2);
    STFS(R(30) + 1052, 1);
    STFS(R(30) + 1056, 0);
    gm_set_u32(R(30) + 1060, R(5));
    gm_set_u32(R(30) + 1064, R(3));
    gm_set_u32(R(30) + 1068, R(4));
    gm_set_u8(R(30) + 1072, R(31));
    gm_set_u8(R(30) + 1073, R(0));
    gm_set_u8(R(1) + 52, R(31));
    gm_set_u32(R(1) + 44, R(3));
}

/* 0x8002E1F0: calls nw4r::g3d::ResFile::GetResAnmChr, m3d::anmChr_c::bind, m3d::mdl_c::bindAnim; a
 * 32-byte frame */
static void eb2_2e1f0(GM_CTX) {
    I2_FN(0x8002E1F0u);
    R(4) = GM_HA(STR_80303F3C);
    R(4) = STR_80303F3C;
    NV_R(31, R(3));
    R(3) = R(3) + 1344;
    BL(0x8002E214u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 8, R(3));
    R(3) = R(31) + 1412;
    R(4) = R(31) + 1348;
    R(5) = R(1) + 8;
    R(6) = 0;
    BL(0x8002E22Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, F_0_B410);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 1412;
    BL(0x8002E23Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
}

/* 0x8002E250: virtual calls; a 16-byte frame */
static void eb2_2e250(GM_CTX) {
    I2_FN(0x8002E250u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 728);
    ctx->ctr = R(12);
    ctx->lr = 0x8002E274u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    ctx->lr = 0x8002E288u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = 0;
    gm_set_u32(R(31) + 628, R(0));
    gm_set_u16(R(31) + 258, R(0));
}

/* 0x8002E2B0: a leaf */
static void eb2_2e2b0(GM_CTX) {

}

/* 0x8002E2C0: a leaf */
static void eb2_2e2c0(GM_CTX) {

}

/* 0x8002E2D0: calls m3d::fanm_c::isAnimationDone, dStageActor_c::Delete; virtual calls; a 16-byte
 * frame */
static void eb2_2e2d0(GM_CTX) {
    I2_FN(0x8002E2D0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    ctx->lr = 0x8002E2F8u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(31) + 1412;
    BL(0x8002E300u, hle_isAnimationDone__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        R(4) = 1;
        BL(0x8002E314u, hle_Delete__13dStageActor_cFUc);
    }
}

/* 0x8002E330: calls dScoreMng_c::ScoreSet; virtual calls; a 16-byte frame */
static void eb2_2e330(GM_CTX) {
    I2_FN(0x8002E330u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 712);
    ctx->ctr = R(12);
    ctx->lr = 0x8002E354u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    ctx->lr = 0x8002E368u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(5) = gm_u32(R(31) + 1064);
    R(3) = 0;
    LFS(1, F_0_B410);
    LFS(0, F_0_8);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    LFS(2, R(31) + 1048);
    LFS(3, R(31) + 1044);
    LFS(4, R(31) + 1052);
    R(0) = gm_u8(R(31) + 1072);
    LFS(5, R(31) + 1056);
    R(6) = gm_u8(R(31) + 1073);
    gm_set_u32(R(31) + 628, R(3));
    R(6) = (uint32_t)(int8_t)R(6);
    STFS(R(31) + 232, 3);
    STFS(R(31) + 236, 2);
    STFS(R(31) + 240, 1);
    STFS(R(31) + 244, 1);
    STFS(R(31) + 248, 4);
    STFS(R(31) + 252, 1);
    gm_set_u8(R(31) + 1113, R(0));
    STFS(R(31) + 284, 1);
    STFS(R(31) + 276, 5);
    STFS(R(31) + 220, 0);
    STFS(R(31) + 224, 0);
    STFS(R(31) + 228, 0);
    if (!CR_BIT(ctx, 0)) {
        if (CMPU(R(6), 0x3u) <= 0) {
            R(3) = gm_u32(D_SCORE_MNG_C_M_INSTANCE);
            R(4) = R(31);
            LFS(1, F_0_CC88);
            LFS(2, F_24_CC8C);
            BL(0x8002E3ECu, hle_ScoreSet__11dScoreMng_cFP8dActor_cUliff);
        }
    }
    R(0) = gm_u8(R(31) + 913);
    R(3) = 16384;
    gm_set_u16(R(31) + 258, R(3));
    if (CMPU(R(0), 0x1u) != 0) {
        LFS(0, F_4500_B44C);
        STFS(R(31) + 180, 0);
    } else {
        LFS(0, F_M384_B448);
        STFS(R(31) + 180, 0);
    }
}

/* 0x8002E430: a leaf */
static void eb2_2e430(GM_CTX) {

}

/* 0x8002E440: calls HandleYSpeed, doSpriteMovement, DoStuffAndMarkDead; virtual calls; a 16-byte
 * frame */
static void eb2_2e440(GM_CTX) {
    I2_FN(0x8002E440u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    ctx->lr = 0x8002E468u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(31);
    BL(0x8002E470u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x8002E478u, hle_doSpriteMovement);
    R(5) = gm_u8(R(31) + 1113);
    R(3) = D_8042B454;
    R(0) = gm_u8(R(31) + 840);
    R(4) = rotl32(R(5), 1) & 0xFFFFFFFEu;
    R(6) = (uint32_t)(int16_t)gm_u16(R(31) + 1748);
    R(3) = (uint32_t)(int16_t)gm_u16(R(3) + R(4));
    cr_cmp_u(ctx, 0, R(0), R(5));
    R(0) = R(6) + R(3);
    gm_set_u16(R(31) + 1748, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(5), 1) & 0x1FEu;
        R(3) = D_8042B450;
        R(4) = (uint32_t)(int16_t)gm_u16(R(31) + 258);
        R(0) = (uint32_t)(int16_t)gm_u16(R(3) + R(0));
        R(0) = R(4) + R(0);
        gm_set_u16(R(31) + 258, R(0));
    } else {
        R(0) = rotl32(R(5), 1) & 0x1FEu;
        R(3) = D_8042B450;
        R(3) = (uint32_t)(int16_t)gm_u16(R(3) + R(0));
        R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 258);
        R(0) = R(0) - R(3);
        gm_set_u16(R(31) + 258, R(0));
    }
    LFS(1, F_1_B40C);
    R(3) = R(31);
    R(4) = R(31) + 172;
    BL(0x8002E4E4u, hle_DoStuffAndMarkDead);
}

/* 0x8002E500: a leaf */
static void eb2_2e500(GM_CTX) {

}

/* 0x8002E510: a leaf */
static void eb2_2e510(GM_CTX) {

}

/* 0x8002E520: a leaf */
static void eb2_2e520(GM_CTX) {

}

/* 0x8002E530: a leaf */
static void eb2_2e530(GM_CTX) {

}

/* 0x8002E540: a leaf */
static void eb2_2e540(GM_CTX) {

}

/* 0x8002E550: a leaf */
static void eb2_2e550(GM_CTX) {

}

/* 0x8002E560: a leaf */
static void eb2_2e560(GM_CTX) {

}

/* 0x8002E570: a leaf */
static void eb2_2e570(GM_CTX) {

}

/* 0x8002E580: a leaf */
static void eb2_2e580(GM_CTX) {

}

/* 0x8002E590: a leaf */
static void eb2_2e590(GM_CTX) {

}

/* 0x8002E5A0: a leaf */
static void eb2_2e5a0(GM_CTX) {

}

/* 0x8002E5B0: a leaf */
static void eb2_2e5b0(GM_CTX) {

}

/* 0x8002E5C0: calls fn_80241710, fn_80241AA0; a 64-byte frame */
static void eb2_2e5c0(GM_CTX) {
    I2_FN(0x8002E5C0u);
    { uint32_t ea_ = D_I2F_SIGNED_B458; ctx->f[1].u = ld64(base, ea_); }
    R(0) = 0x43300000u;
    NV_R(31, R(5));
    R(6) = gm_u32(R(3) + 4);
    R(3) = rotl32(R(4), 1) & 0xFFFFFFFEu;
    gm_set_u32(R(1) + 24, R(0));
    R(4) = R(1) + 8;
    R(3) = R(6) + R(3);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 1716);
    R(3) = R(31);
    R(0) = (int32_t)R(0) * 90;
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3FFFu) != 0; R(0) = (uint32_t)(v_ >> 14); }
    { uint64_t t_ = (uint64_t)(uint32_t)(R(0)) + (uint32_t)(0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(R(1) + 28, R(0));
    { uint32_t ea_ = (R(1) + 24); ctx->f[0].u = ld64(base, ea_); }
    FS(31, F(0) - F(1));
    BL(0x8002E620u, hle_fn_80241710);
    LFS(0, R(1) + 8);
    R(3) = R(31);
    R(4) = R(1) + 8;
    FS(0, F(0) + F(31));
    STFS(R(1) + 8, 0);
    BL(0x8002E638u, hle_fn_80241AA0);
}

/* 0x8002E660: calls fn_8002CB70, dStateBase_c::__ct, __register_global_object, fn_8002CB80,
 * fn_8002CB90, fn_8002CBA0, fn_8002CBB0, fn_8002CBC0; a 256-byte frame */
static void eb2_2e660(GM_CTX) {
    I2_FN(0x8002E660u);
    NV_R(28, GM_HA(STR_80303EF8));
    NV_R(29, GM_HA(D_80353220));
    NV_R(28, STR_80303EF8);
    LFS(3, F_0_B410);
    NV_R(29, D_80353220);
    R(11) = gm_u32(R(28) + 840);
    R(12) = R(29) + 0;
    R(5) = R(28) + 840;
    R(4) = R(28) + 852;
    LFS(1, F_M32);
    R(3) = R(28) + 864;
    LFS(2, F_32_B460);
    LFS(0, F_48_B420);
    NV_R(25, R(28) + 1056);
    R(10) = gm_u32(R(5) + 4);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 852);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 864);
    R(4) = gm_u32(R(3) + 4);
    R(0) = gm_u32(R(3) + 8);
    STFS(R(29) + 0, 3);
    STFS(R(12) + 4, 2);
    STFS(R(12) + 8, 3);
    STFS(R(12) + 12, 1);
    STFS(R(12) + 16, 0);
    STFS(R(12) + 20, 3);
    STFS(R(12) + 24, 1);
    STFS(R(12) + 28, 3);
    gm_set_u32(R(1) + 188, R(11));
    gm_set_u32(R(1) + 192, R(10));
    gm_set_u32(R(1) + 196, R(9));
    gm_set_u32(R(1) + 200, R(8));
    gm_set_u32(R(1) + 204, R(7));
    gm_set_u32(R(1) + 208, R(6));
    gm_set_u32(R(1) + 212, R(5));
    gm_set_u32(R(1) + 216, R(4));
    gm_set_u32(R(1) + 220, R(0));
    BL(0x8002E714u, hle_fn_8002CB70);
    NV_R(26, R(3));
    R(4) = R(25);
    R(3) = R(29) + 44;
    BL(0x8002E724u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 44;
    NV_R(25, gm_u32(R(1) + 212));
    R(12) = gm_u32(R(1) + 216);
    NV_R(30, GM_HA(VT_DSTATEBASE_C_803043F8));
    R(11) = gm_u32(R(1) + 220);
    NV_R(30, VT_DSTATEBASE_C_803043F8);
    R(10) = gm_u32(R(1) + 200);
    NV_R(31, GM_HA(FN_8002EC10));
    R(9) = gm_u32(R(1) + 204);
    R(4) = FN_8002EC10;
    R(8) = gm_u32(R(1) + 208);
    R(5) = R(29) + 32;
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
    gm_set_u32(R(29) + 44, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x8002E790u, __register_global_object_802DC780);
    R(5) = R(28) + 876;
    R(4) = R(28) + 888;
    R(3) = R(28) + 900;
    R(11) = gm_u32(R(28) + 876);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(28) + 1088);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 888);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 900);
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
    BL(0x8002E7ECu, hle_fn_8002CB80);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(29) + 108;
    BL(0x8002E7FCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 108;
    NV_R(25, gm_u32(R(1) + 176));
    R(12) = gm_u32(R(1) + 180);
    R(4) = R(31) - 5104;
    R(11) = gm_u32(R(1) + 184);
    R(5) = R(29) + 96;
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
    gm_set_u32(R(29) + 108, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x8002E85Cu, __register_global_object_802DC780);
    R(5) = R(28) + 912;
    R(4) = R(28) + 924;
    R(3) = R(28) + 936;
    R(11) = gm_u32(R(28) + 912);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(28) + 1124);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 924);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 936);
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
    BL(0x8002E8B8u, hle_fn_8002CB90);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(29) + 172;
    BL(0x8002E8C8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 172;
    NV_R(25, gm_u32(R(1) + 140));
    R(12) = gm_u32(R(1) + 144);
    R(4) = R(31) - 5104;
    R(11) = gm_u32(R(1) + 148);
    R(5) = R(29) + 160;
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
    gm_set_u32(R(29) + 172, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x8002E928u, __register_global_object_802DC780);
    R(5) = R(28) + 948;
    R(4) = R(28) + 960;
    R(3) = R(28) + 972;
    R(11) = gm_u32(R(28) + 948);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(28) + 1160);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 960);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 972);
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
    BL(0x8002E984u, hle_fn_8002CBA0);
    NV_R(25, R(3));
    R(4) = R(27);
    R(3) = R(29) + 236;
    BL(0x8002E994u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 236;
    NV_R(26, gm_u32(R(1) + 104));
    R(12) = gm_u32(R(1) + 108);
    R(4) = R(31) - 5104;
    R(11) = gm_u32(R(1) + 112);
    R(5) = R(29) + 224;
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
    gm_set_u32(R(29) + 236, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x8002E9F4u, __register_global_object_802DC780);
    R(5) = R(28) + 984;
    R(4) = R(28) + 996;
    R(3) = R(28) + 1008;
    R(11) = gm_u32(R(28) + 984);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(28) + 1200);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(28) + 996);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(28) + 1008);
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
    BL(0x8002EA50u, hle_fn_8002CBB0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(29) + 300;
    BL(0x8002EA60u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 300;
    NV_R(27, gm_u32(R(1) + 68));
    R(12) = gm_u32(R(1) + 72);
    R(4) = R(31) - 5104;
    R(11) = gm_u32(R(1) + 76);
    R(5) = R(29) + 288;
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
    gm_set_u32(R(29) + 300, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x8002EAC0u, __register_global_object_802DC780);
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
    gm_set_u32(R(1) + 8, R(11));
    gm_set_u32(R(1) + 12, R(10));
    gm_set_u32(R(1) + 16, R(9));
    gm_set_u32(R(1) + 20, R(8));
    gm_set_u32(R(1) + 24, R(7));
    gm_set_u32(R(1) + 28, R(6));
    gm_set_u32(R(1) + 32, R(5));
    gm_set_u32(R(1) + 36, R(4));
    gm_set_u32(R(1) + 40, R(0));
    BL(0x8002EB1Cu, hle_fn_8002CBC0);
    NV_R(28, R(3));
    R(4) = R(27);
    R(3) = R(29) + 364;
    BL(0x8002EB2Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 364;
    NV_R(27, gm_u32(R(1) + 32));
    R(12) = gm_u32(R(1) + 36);
    R(4) = R(31) - 5104;
    R(11) = gm_u32(R(1) + 40);
    R(5) = R(29) + 352;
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
    gm_set_u32(R(29) + 364, R(30));
    gm_set_u32(R(3) + 48, R(28));
    BL(0x8002EB8Cu, __register_global_object_802DC780);
    R(11) = R(1) + 256;
}

/* ================================================================== daEnJimenPakkunBase_c (the ground piranha plants' base: EN_JIMEN_*PAKKUN) */

/* 0x8002EF50: a leaf */
static void eb2_2ef50(GM_CTX) {
    R(3) = GM_HA(D_STATE_BASE_C_M_NO_STATE);
    R(3) = D_STATE_BASE_C_M_NO_STATE;
}

/* 0x8002EF60: a leaf */
static void eb2_2ef60(GM_CTX) {
    R(3) = GM_HA(D_STATE_BASE_C_M_NO_STATE);
    R(3) = D_STATE_BASE_C_M_NO_STATE;
}

/* 0x8002EF70: a leaf */
static void eb2_2ef70(GM_CTX) {
    R(3) = GM_HA(D_STATE_BASE_C_M_NO_STATE);
    R(3) = D_STATE_BASE_C_M_NO_STATE;
}

/* 0x8002EF80: calls fn_8002F0E0, ActivePhysics_InitWithStruct, ActivePhysics_AddToList, dBc_c::set,
 * fn_8002F3F0, fn_8002F540; virtual calls; a 16-byte frame */
static void eb2_2ef80(GM_CTX) {
    I2_FN(0x8002EF80u);
    NV_R(30, R(3));
    BL(0x8002EF9Cu, hle_fn_8002F0E0);
    NV_R(31, GM_HA(D_802EE5A4));
    R(4) = R(30);
    R(3) = R(30) + 328;
    R(5) = D_802EE5A4;
    BL(0x8002EFB0u, hle_ActivePhysics_InitWithStruct);
    R(4) = R(30);
    R(3) = R(30) + 1512;
    R(5) = R(31) - 6748;
    BL(0x8002EFC0u, hle_ActivePhysics_InitWithStruct);
    R(4) = R(30);
    R(3) = R(30) + 1676;
    R(5) = R(31) - 6748;
    BL(0x8002EFD0u, hle_ActivePhysics_InitWithStruct);
    R(0) = gm_u32(R(30) + 4);
    R(3) = R(30);
    LFS(0, F_1_B468);
    R(0) = R(0) & 0x1u;
    gm_set_u32(R(30) + 1892, R(0));
    STFS(R(30) + 1896, 0);
    R(12) = gm_u32(R(30) + 96);
    R(12) = gm_u32(R(12) + 680);
    ctx->ctr = R(12);
    ctx->lr = 0x8002EFF8u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(30) + 328;
    BL(0x8002F000u, hle_ActivePhysics_AddToList);
    R(3) = R(30) + 1512;
    BL(0x8002F008u, hle_ActivePhysics_AddToList);
    R(3) = R(30) + 1676;
    BL(0x8002F010u, hle_ActivePhysics_AddToList);
    R(0) = gm_u32(R(30) + 1892);
    if (CMPS(R(0), 1) == 0) {
        LFS(1, R(30) + 1708);
        LFS(0, R(30) + 212);
        ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
        ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
        STFS(R(30) + 1544, 1);
        STFS(R(30) + 212, 0);
    }
    R(0) = gm_u32(R(30) + 288);
    R(5) = GM_HA(D_802EE598);
    R(4) = R(30);
    R(3) = R(30) + 492;
    R(0) = R(0) | 0x200u;
    gm_set_u32(R(30) + 288, R(0));
    R(5) = D_802EE598;
    R(6) = 0;
    R(7) = 0;
    BL(0x8002F05Cu, hle_set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c);
    LFS(2, R(30) + 172);
    R(0) = 0;
    LFS(1, R(30) + 176);
    R(3) = R(30);
    LFS(0, R(30) + 180);
    STFS(R(30) + 1840, 2);
    STFS(R(30) + 1844, 1);
    STFS(R(30) + 1848, 0);
    gm_set_u32(R(30) + 1888, R(0));
    BL(0x8002F084u, hle_fn_8002F3F0);
    R(3) = R(30);
    BL(0x8002F08Cu, hle_fn_8002F540);
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 684);
    ctx->ctr = R(12);
    ctx->lr = 0x8002F0A0u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 692);
    ctx->ctr = R(12);
    ctx->lr = 0x8002F0B4u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = 1;
}

/* 0x8002F0D0: a leaf */
static void eb2_2f0d0(GM_CTX) {

}

/* 0x8002F0E0: calls dHeapAllocator_c::createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_,
 * nw4r::g3d::ResFile::GetResMdl, m3d::mdl_c::setup, sub, nw4r::g3d::ResFile::GetResAnmChr,
 * m3d::anmChr_c::setup, nw4r::g3d::ResFile::GetResAnmClr, m3d::anmClr_c::setup,
 * m3d::anmClr_c::bind, m3d::anmClrFf::setFrameForEntry, m3d::anmClrFf::setUpdateRateForEntry,
 * dHeapAllocator_c::adjustFrmHeap; virtual calls; a 48-byte frame */
static void eb2_2f0e0(GM_CTX) {
    I2_FN(0x8002F0E0u);
    R(4) = GM_HA(M_HEAP_GAME_HEAPS);
    R(6) = 0;
    R(7) = 32;
    NV_R(29, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(M_HEAP_GAME_HEAPS);
    R(4) = -1;
    BL(0x8002F118u, hle_createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl);
    R(3) = gm_u32(DVDCLASS);
    R(5) = GM_HA(STR_80304460);
    R(5) = STR_80304460;
    R(4) = STR_80427868;
    R(3) = R(3) + 4;
    BL(0x8002F130u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(29) + 1344, R(3));
    R(3) = R(29) + 1344;
    R(4) = STR_80427868;
    BL(0x8002F140u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 24, R(3));
    NV_R(30, R(3));
    R(3) = R(29) + 1348;
    R(4) = R(1) + 24;
    R(5) = R(29) + 1316;
    R(6) = 288;
    R(7) = 1;
    R(8) = 0;
    BL(0x8002F164u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(29) + 1348;
    BL(0x8002F16Cu, hle_sub_80064BD0);
    R(3) = R(29) + 1344;
    R(4) = STR_80427870;
    BL(0x8002F178u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 16, R(3));
    R(3) = R(29) + 1412;
    R(4) = R(1) + 20;
    R(5) = R(1) + 16;
    gm_set_u32(R(1) + 20, R(30));
    R(6) = R(29) + 1316;
    R(7) = 0;
    BL(0x8002F198u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(29) + 1344;
    R(4) = STR_80427878;
    BL(0x8002F1A4u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 8, R(3));
    NV_R(31, R(3));
    R(3) = R(29) + 1468;
    R(4) = R(1) + 12;
    gm_set_u32(R(1) + 12, R(30));
    R(5) = R(1) + 8;
    R(6) = R(29) + 1316;
    R(7) = 0;
    R(8) = 1;
    BL(0x8002F1CCu, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
    gm_set_u32(R(1) + 28, R(31));
    R(3) = R(29) + 1468;
    R(4) = R(29) + 1348;
    R(5) = R(1) + 28;
    R(6) = 0;
    R(7) = 1;
    BL(0x8002F1E8u, hle_bind__Q23m3d8anmClr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmClrii);
    R(12) = gm_u32(R(29) + 1348);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1468;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ctx->lr = 0x8002F200u; ppc_call_indirect(ctx, base, ctx->ctr);
    LFS(1, F_0_B46C);
    R(3) = R(29) + 1468;
    R(4) = 0;
    BL(0x8002F210u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
    LFS(1, F_0_B46C);
    R(3) = R(29) + 1468;
    R(4) = 0;
    BL(0x8002F220u, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
    R(3) = R(29) + 1316;
    BL(0x8002F228u, hle_adjustFrmHeap__16dHeapAllocator_cFv);
}

/* 0x8002F250: calls m3d::anmClrFf::setFrameForEntry, m3d::anmClrFf::setUpdateRateForEntry,
 * DoStuffAndMarkDead, dStageActor_c::checkZoneBoundaries; virtual calls; a 16-byte frame */
static void eb2_2f250(GM_CTX) {
    I2_FN(0x8002F250u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    ctx->lr = 0x8002F278u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = gm_u8(R(31) + 912);
    if (CMPS(R(0), 0) != 0) {
        LFS(1, F_0_B46C);
        R(3) = R(31) + 1468;
        R(4) = 0;
        BL(0x8002F294u, hle_setFrameForEntry__Q23m3d8anmClrFfi);
        LFS(1, F_0_B46C);
        R(3) = R(31) + 1468;
        R(4) = 0;
        BL(0x8002F2A4u, hle_setUpdateRateForEntry__Q23m3d8anmClrFfi);
    }
    R(12) = gm_u32(R(31) + 1468);
    R(3) = R(31) + 1468;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x8002F2B8u; ppc_call_indirect(ctx, base, ctx->ctr);
    LFS(1, R(31) + 1896);
    R(3) = R(31);
    R(4) = R(31) + 172;
    BL(0x8002F2C8u, hle_DoStuffAndMarkDead);
    R(3) = R(31);
    R(4) = 0;
    BL(0x8002F2D4u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
}

/* 0x8002F2F0: calls ActivePhysics::clear, dEn_c::afterExecute; a 16-byte frame */
static void eb2_2f2f0(GM_CTX) {
    I2_FN(0x8002F2F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(3) + 1676;
        BL(0x8002F31Cu, hle_clear__13ActivePhysicsFv);
        R(3) = R(30) + 1512;
        BL(0x8002F324u, hle_clear__13ActivePhysicsFv);
    }
    R(3) = R(30);
    R(4) = R(31);
    BL(0x8002F330u, hle_afterExecute__5dEn_cFi);
}

/* 0x8002F350: virtual calls; a 16-byte frame */
static void eb2_2f350(GM_CTX) {
    I2_FN(0x8002F350u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x8002F36Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = 1;
}

/* 0x8002F380: a leaf */
static void eb2_2f380(GM_CTX) {

}

/* 0x8002F390: calls ActivePhysics::removeFromList; virtual calls; a 16-byte frame */
static void eb2_2f390(GM_CTX) {
    I2_FN(0x8002F390u);
    NV_R(31, R(3));
    R(3) = R(3) + 1512;
    BL(0x8002F3ACu, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(31) + 1676;
    BL(0x8002F3B4u, hle_removeFromList__13ActivePhysicsFv);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 696);
    ctx->ctr = R(12);
    ctx->lr = 0x8002F3C8u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = 1;
}

/* 0x8002F3E0: a leaf */
static void eb2_2f3e0(GM_CTX) {

}

/* 0x8002F3F0: calls fn_80064AF0, PSMTXTrans, mMtx::applyRotationZ, mMtx::applyRotationY,
 * PSMTXConcat, mMtx::applyRotationX, m3d::mdl_c::setDrawMatrix, m3d::mdl_c::setScale,
 * m3d::mdl_c::calcWorld, fn_8002F730; a 160-byte frame */
static void eb2_2f3f0(GM_CTX) {
    I2_FN(0x8002F3F0u);
    R(5) = 1;
    R(4) = R(1) + 20;
    NV_R(31, R(3));
    LFS(1, R(3) + 180);
    LFS(2, R(3) + 176);
    LFS(0, R(3) + 172);
    STFS(R(1) + 40, 0);
    LFS(0, F_1_B468);
    STFS(R(1) + 44, 2);
    FS(0, F(2) - F(0));
    STFS(R(1) + 48, 1);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 256);
    gm_set_u16(R(1) + 20, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
    gm_set_u16(R(1) + 22, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 260);
    R(3) = R(1) + 40;
    gm_set_u16(R(1) + 24, R(0));
    STFS(R(1) + 44, 0);
    BL(0x8002F450u, hle_fn_80064AF0);
    LFS(3, R(1) + 48);
    R(3) = R(31) + 124;
    LFS(2, R(1) + 44);
    LFS(1, R(1) + 40);
    BL(0x8002F464u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(R(1) + 24);
    R(3) = R(31) + 124;
    gm_set_u16(R(1) + 16, R(0));
    R(4) = R(1) + 16;
    BL(0x8002F478u, hle_applyRotationZ__4mMtxFPs);
    R(0) = gm_u16(R(1) + 22);
    R(3) = R(31) + 124;
    gm_set_u16(R(1) + 12, R(0));
    R(4) = R(1) + 12;
    BL(0x8002F48Cu, hle_applyRotationY__4mMtxFPs);
    LFS(1, F_0_B46C);
    R(3) = R(1) + 104;
    LFS(2, F_16_B470);
    ctx->f[3].u = ctx->f[1].u;
    BL(0x8002F4A0u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 124;
    R(4) = R(1) + 104;
    R(5) = R(3);
    BL(0x8002F4B0u, PSMTXConcat_801C0540);
    R(0) = gm_u16(R(1) + 20);
    R(3) = R(31) + 124;
    gm_set_u16(R(1) + 8, R(0));
    R(4) = R(1) + 8;
    BL(0x8002F4C4u, hle_applyRotationX__4mMtxFPs);
    LFS(1, F_0_B46C);
    R(3) = R(1) + 56;
    LFS(2, F_M16);
    ctx->f[3].u = ctx->f[1].u;
    BL(0x8002F4D8u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 124;
    R(4) = R(1) + 56;
    R(5) = R(3);
    BL(0x8002F4E8u, PSMTXConcat_801C0540);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x8002F4F4u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(2, R(31) + 1132);
    R(3) = R(31) + 1348;
    LFS(1, R(31) + 1128);
    R(4) = R(1) + 28;
    LFS(0, R(31) + 1124);
    STFS(R(1) + 28, 0);
    STFS(R(1) + 32, 1);
    STFS(R(1) + 36, 2);
    BL(0x8002F518u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x8002F524u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(31);
    BL(0x8002F52Cu, hle_fn_8002F730);
}

/* 0x8002F540: a leaf */
static void eb2_2f540(GM_CTX) {
    LFS(1, R(3) + 1840);
    LFS(0, R(3) + 172);
    R(0) = gm_u32(R(3) + 1892);
    FS(2, F(1) - F(0));
    LFS(1, R(3) + 1844);
    LFS(0, R(3) + 176);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    STFS(R(3) + 356, 2);
    FS(0, F(1) - F(0));
    STFS(R(3) + 360, 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(9, F_28);
    } else {
        LFS(9, F_M28);
    }
    LFS(0, R(3) + 1852);
    LFS(7, R(3) + 172);
    LFS(5, F_0_5_B480);
    FS(1, F(0) - F(7));
    LFS(4, R(3) + 1856);
    LFS(3, R(3) + 176);
    FS(6, F(0) + F(7));
    LFS(0, F_3_B484);
    FS(2, F(4) + F(3));
    FS(8, F(5) * F(1));
    FS(1, F(4) - F(3));
    FS(2, F(9) + F(2));
    ctx->f[9].u = ctx->f[8].u & ~0x8000000000000000ull;
    FS(4, F(5) * F(6));
    FS(8, F(5) * F(1));
    FS(1, F(5) * F(2));
    F(6) = frsp(F(9));
    ctx->f[2].u = ctx->f[8].u & ~0x8000000000000000ull;
    FS(3, F(1) - F(3));
    cr_fcmp(ctx, 0, F(6), F(0));
    FS(4, F(4) - F(7));
    F(1) = frsp(F(2));
    if (CR_BIT(ctx, 0)) {
        ctx->f[6].u = ctx->f[0].u;
    }
    STFS(R(3) + 1704, 4);
    STFS(R(3) + 1708, 3);
    STFS(R(3) + 1712, 6);
    STFS(R(3) + 1716, 1);
}

/* 0x8002F5F0: a leaf */
static void eb2_2f5f0(GM_CTX) {
    LFS(3, F_1_B468);
    R(0) = 2;
    LFS(2, F_0_B46C);
    LFS(1, F_16_B470);
    LFS(0, F_8_B488);
    STFS(R(3) + 220, 3);
    STFS(R(3) + 224, 3);
    STFS(R(3) + 228, 3);
    STFS(R(3) + 208, 2);
    STFS(R(3) + 212, 1);
    STFS(R(3) + 216, 2);
    STFS(R(3) + 364, 0);
    STFS(R(3) + 368, 0);
    STFS(R(3) + 800, 2);
    STFS(R(3) + 804, 1);
    gm_set_u8(R(3) + 877, R(0));
}

/* 0x8002F640: virtual calls; a 16-byte frame */
static void eb2_2f640(GM_CTX) {
    I2_FN(0x8002F640u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1892);
    if (CMPS(R(0), 1) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = GM_HA(D_8035346C);
        R(4) = D_8035346C;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        ctx->lr = 0x8002F6BCu; ppc_call_indirect(ctx, base, ctx->ctr);
    } else {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 676);
        ctx->ctr = R(12);
        ctx->lr = 0x8002F670u; ppc_call_indirect(ctx, base, ctx->ctr);
        LFS(0, R(31) + 176);
        R(0) = -32768;
        R(4) = GM_HA(D_803534AC);
        gm_set_u16(R(31) + 260, R(0));
        FS(0, F(0) + F(1));
        R(3) = R(31);
        R(4) = D_803534AC;
        STFS(R(31) + 176, 0);
        R(12) = gm_u32(R(31) + 96);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        ctx->lr = 0x8002F6A0u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
    R(3) = 1;
}

/* 0x8002F6E0: a leaf */
static void eb2_2f6e0(GM_CTX) {
    LFS(1, F_33);
}

/* 0x8002F6F0: virtual calls */
static void eb2_2f6f0(GM_CTX) {
    R(0) = gm_u32(R(3) + 1892);
    if (CMPS(R(0), 1) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(4) = GM_HA(D_8035346C);
        R(4) = D_8035346C;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    } else {
        R(12) = gm_u32(R(3) + 96);
        R(4) = GM_HA(D_803534AC);
        R(4) = D_803534AC;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x8002F730: calls m3d::mdl_c::getMatrixForNode, PSMTXTrans, PSMTXConcat, fn_8016F130, mMtx::zero;
 * a 304-byte frame */
static void eb2_2f730(GM_CTX) {
    I2_FN(0x8002F730u);
    R(4) = 6;
    R(5) = R(1) + 248;
    NV_R(31, R(3));
    R(3) = R(3) + 1348;
    BL(0x8002F754u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(1, F_0_B46C);
    R(3) = R(1) + 200;
    LFS(2, F_12_B490);
    ctx->f[3].u = ctx->f[1].u;
    BL(0x8002F768u, PSMTXTrans_801C0BD0);
    R(3) = R(1) + 248;
    R(4) = R(1) + 200;
    R(5) = R(3);
    BL(0x8002F778u, PSMTXConcat_801C0540);
    R(3) = R(1) + 248;
    R(4) = R(31) + 1840;
    BL(0x8002F784u, hle_fn_8016F130);
    LFS(1, F_0_B46C);
    R(3) = R(1) + 152;
    LFS(2, F_M12);
    ctx->f[3].u = ctx->f[1].u;
    BL(0x8002F798u, PSMTXTrans_801C0BD0);
    R(3) = R(1) + 248;
    R(4) = R(1) + 152;
    R(5) = R(3);
    BL(0x8002F7A8u, PSMTXConcat_801C0540);
    LFS(1, F_0_B46C);
    R(3) = R(1) + 104;
    LFS(2, F_8_B488);
    ctx->f[3].u = ctx->f[1].u;
    BL(0x8002F7BCu, PSMTXTrans_801C0BD0);
    R(3) = R(1) + 248;
    R(4) = R(1) + 104;
    R(5) = R(3);
    BL(0x8002F7CCu, PSMTXConcat_801C0540);
    R(3) = R(1) + 248;
    R(4) = R(31) + 1852;
    BL(0x8002F7D8u, hle_fn_8016F130);
    LFS(1, F_0_B46C);
    R(3) = R(1) + 56;
    LFS(2, F_M8);
    ctx->f[3].u = ctx->f[1].u;
    BL(0x8002F7ECu, PSMTXTrans_801C0BD0);
    R(3) = R(1) + 248;
    R(4) = R(1) + 56;
    R(5) = R(3);
    BL(0x8002F7FCu, PSMTXConcat_801C0540);
    LFS(1, F_0_B46C);
    R(3) = R(1) + 8;
    LFS(2, F_12_B490);
    ctx->f[3].u = ctx->f[1].u;
    BL(0x8002F810u, PSMTXTrans_801C0BD0);
    R(3) = R(1) + 248;
    R(4) = R(1) + 8;
    R(5) = R(3);
    BL(0x8002F820u, PSMTXConcat_801C0540);
    R(3) = R(1) + 248;
    R(4) = R(31) + 1864;
    BL(0x8002F82Cu, hle_fn_8016F130);
    R(3) = R(1) + 248;
    BL(0x8002F834u, hle_zero__4mMtxFv);
    R(3) = R(31) + 1348;
    R(5) = R(1) + 248;
    R(4) = 8;
    BL(0x8002F844u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = R(1) + 248;
    R(4) = R(31) + 1876;
    BL(0x8002F850u, hle_fn_8016F130);
}

/* 0x8002F870: calls fn_800971F0; virtual calls; a 32-byte frame */
static void eb2_2f870(GM_CTX) {
    I2_FN(0x8002F870u);
    NV_R(30, R(5));
    NV_R(29, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    R(4) = R(31);
    BL(0x8002F89Cu, hle_fn_800971F0);
    if (CMPS(R(3), 0) == 0) {
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(4) = R(31);
        R(12) = gm_u32(R(12) + 544);
        ctx->ctr = R(12);
        ctx->lr = 0x8002F8BCu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(0) = gm_u8(R(30) + 45);
        if (CMPU(R(0), 0xAu) == 0) {
            R(3) = R(31);
            NV_R(31, 28);
            R(12) = gm_u32(R(3) + 96);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            ctx->lr = 0x8002F8E0u; ppc_call_indirect(ctx, base, ctx->ctr);
            R(0) = gm_u8(R(3) + 0);
            R(0) = (uint32_t)(int8_t)R(0);
            R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
            R(3) = R(29) + R(0);
            gm_set_u16(R(3) + 1284, R(31));
        }
    }
}

/* 0x8002F910: calls usedForDeterminingStatePress_or_playerCollision, dEn_c::yoshiCollision; a
 * 32-byte frame */
static void eb2_2f910(GM_CTX) {
    I2_FN(0x8002F910u);
    R(6) = 1;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x8002F93Cu, hle_usedForDeterminingStatePress_or_playerCollision);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(29);
        R(4) = R(30);
        R(5) = R(31);
        BL(0x8002F954u, hle_yoshiCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics);
    }
}

/* 0x8002F970: calls dAudio::cvtSndObjctPos, SndObjctCmnEmy::startSound; virtual calls; a 32-byte
 * frame */
static void eb2_2f970(GM_CTX) {
    I2_FN(0x8002F970u);
    NV_R(29, R(3));
    NV_R(30, gm_u32(R(5) + 4));
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    ctx->lr = 0x8002F9A4u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = gm_u8(R(3) + 0);
    R(0) = (uint32_t)(int8_t)R(0);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(3) = R(29) + R(0);
    R(0) = gm_u16(R(3) + 1284);
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        NV_R(31, 16);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        ctx->lr = 0x8002F9E0u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(0) = gm_u8(R(3) + 0);
        R(3) = R(29);
        R(4) = R(30);
        R(0) = (uint32_t)(int8_t)R(0);
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(5) = R(29) + R(0);
        gm_set_u16(R(5) + 1284, R(31));
        R(12) = gm_u32(R(29) + 96);
        R(12) = gm_u32(R(12) + 600);
        ctx->ctr = R(12);
        ctx->lr = 0x8002FA0Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        NV_R(31, gm_u32(D_AUDIO_G_P_SND_OBJ_EMY));
        R(3) = R(1) + 8;
        R(4) = R(29) + 172;
        BL(0x8002FA1Cu, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
        R(3) = R(31);
        R(5) = R(1) + 8;
        R(4) = 353;
        R(6) = 0;
        BL(0x8002FA30u, hle_startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul);
        R(3) = 1;
    } else {
        R(3) = 1;
    }
}

/* 0x8002FA50: calls Actor_GetVec3WithValuesAdded, dActorMng_c::createUpCoin,
 * dEnCombo_c::getDamageScore, dScoreMng_c::ScoreSet, dAudio::cvtSndObjctPos,
 * SndObjctCmnEmy::startSound; virtual calls; a 48-byte frame */
static void eb2_2fa50(GM_CTX) {
    I2_FN(0x8002FA50u);
    NV_R(29, R(5));
    NV_R(28, R(3));
    R(0) = gm_u32(R(3) + 1888);
    if (CMPS(R(0), 0) == 0) {
        R(0) = 1;
        gm_set_u32(R(3) + 1888, R(0));
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 548);
        ctx->ctr = R(12);
        ctx->lr = 0x8002FAA0u; ppc_call_indirect(ctx, base, ctx->ctr);
        NV_R(30, gm_u32(R(29) + 4));
        LFS(0, F_0_B46C);
        LFS(1, R(30) + 232);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        R(0) = ctx->cr;
        R(4) = R(28);
        R(0) = rotl32(R(0), 3) & 0x1u;
        R(3) = R(1) + 16;
        R(0) = cntlzw(R(0));
        NV_R(31, rotl32(R(0), 27) & 0xFFu);
        BL(0x8002FAD0u, hle_Actor_GetVec3WithValuesAdded);
        R(3) = gm_u32(D_ACTOR_MNG_C_M_INSTANCE);
        R(5) = R(31);
        R(4) = R(1) + 16;
        R(6) = 1;
        R(7) = 0;
        BL(0x8002FAE8u, hle_createUpCoin__11dActorMng_cFRC7mVec3_cUcUcUc);
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        ctx->lr = 0x8002FAFCu; ppc_call_indirect(ctx, base, ctx->ctr);
        NV_R(29, gm_u8(R(3) + 0));
        NV_R(29, (uint32_t)(int8_t)R(29));
        if (CMPU(R(29), 0x3u) <= 0) {
            NV_R(31, gm_u32(D_SCORE_MNG_C_M_INSTANCE));
            R(3) = R(28) + 1296;
            BL(0x8002FB18u, hle_getDamageScore__10dEnCombo_cCFv);
            LFS(1, F_0_CC88);
            R(5) = R(3);
            LFS(2, F_24_CC8C);
            R(3) = R(31);
            R(4) = R(28);
            R(6) = R(29);
            BL(0x8002FB34u, hle_ScoreSet__11dScoreMng_cFP8dActor_cUliff);
        }
        NV_R(31, gm_u32(D_AUDIO_G_P_SND_OBJ_EMY));
        R(3) = R(1) + 8;
        R(4) = R(28) + 172;
        BL(0x8002FB44u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
        R(3) = R(31);
        R(5) = R(1) + 8;
        R(4) = 379;
        R(6) = 0;
        BL(0x8002FB58u, hle_startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul);
        R(12) = gm_u32(R(28) + 96);
        R(3) = R(28);
        R(4) = R(30);
        R(12) = gm_u32(R(12) + 320);
        ctx->ctr = R(12);
        ctx->lr = 0x8002FB70u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(3) = 1;
    } else {
        R(3) = 1;
    }
}

/* 0x8002FBA0: virtual calls; a 16-byte frame */
static void eb2_2fba0(GM_CTX) {
    I2_FN(0x8002FBA0u);
    R(4) = GM_HA(D_80358004);
    R(4) = D_80358004;
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    ctx->lr = 0x8002FBC4u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = 1;
}

/* 0x8002FBE0: calls fn_800954D0, fn_80065B80, dEnCombo_c::getComboScore, dScoreMng_c::ScoreSet,
 * dAudio::cvtSndObjctPos, SndObjctCmnEmy::startSound; virtual calls; a 64-byte frame */
static void eb2_2fbe0(GM_CTX) {
    I2_FN(0x8002FBE0u);
    NV_R(29, R(5));
    NV_R(28, R(3));
    R(0) = gm_u32(R(3) + 1888);
    if (CMPS(R(0), 0) == 0) {
        R(0) = 1;
        gm_set_u32(R(3) + 1888, R(0));
        LFS(0, F_5500_B49C);
        LFS(1, R(4) + 148);
        LFS(2, R(4) + 144);
        R(4) = R(1) + 24;
        STFS(R(1) + 16, 2);
        STFS(R(1) + 20, 1);
        STFS(R(1) + 24, 2);
        STFS(R(1) + 28, 1);
        STFS(R(1) + 32, 0);
        BL(0x8002FC48u, hle_fn_800954D0);
        NV_R(30, gm_u32(R(29) + 4));
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        ctx->lr = 0x8002FC60u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(0) = gm_u8(R(3) + 0);
        R(0) = (uint32_t)(int8_t)R(0);
        if (CMPU(R(0), 0x3u) > 0) {
            NV_R(31, gm_u32(D_AUDIO_G_P_SND_OBJ_EMY));
            R(3) = R(1) + 8;
            R(4) = R(28) + 172;
            BL(0x8002FCF8u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
            R(3) = R(31);
            R(5) = R(1) + 8;
            R(4) = 379;
            R(6) = 0;
            BL(0x8002FD0Cu, hle_startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul);
        } else {
            R(4) = gm_u32(R(30) + 308);
            R(3) = R(30);
            R(5) = 0;
            BL(0x8002FC80u, hle_fn_80065B80);
            R(3) = gm_u32(R(30) + 308);
            R(0) = R(3) + 1;
            gm_set_u32(R(30) + 308, R(0));
            if (CMPS(R(0), 8) >= 0) {
                R(0) = 8;
                gm_set_u32(R(30) + 308, R(0));
            }
            R(4) = gm_u32(R(30) + 308);
            R(3) = R(28) + 1296;
            BL(0x8002FCA8u, hle_getComboScore__10dEnCombo_cFi);
            R(12) = gm_u32(R(30) + 96);
            NV_R(31, R(3));
            R(3) = R(30);
            NV_R(29, gm_u32(D_SCORE_MNG_C_M_INSTANCE));
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            ctx->lr = 0x8002FCC4u; ppc_call_indirect(ctx, base, ctx->ctr);
            R(0) = gm_u8(R(3) + 0);
            R(3) = R(29);
            LFS(1, F_0_CC88);
            R(4) = R(28);
            LFS(2, F_24_CC8C);
            R(5) = R(31);
            R(6) = (uint32_t)(int8_t)R(0);
            BL(0x8002FCE4u, hle_ScoreSet__11dScoreMng_cFP8dActor_cUliff);
        }
        R(12) = gm_u32(R(28) + 96);
        R(3) = R(28);
        R(4) = R(30);
        R(12) = gm_u32(R(12) + 320);
        ctx->ctr = R(12);
        ctx->lr = 0x8002FD24u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(3) = 1;
    } else {
        R(3) = 1;
    }
}

/* 0x8002FD50: calls fn_800954D0, fn_80065B80, dEnCombo_c::calcPlStarCnt, dScoreMng_c::ScoreSet;
 * virtual calls; a 48-byte frame */
static void eb2_2fd50(GM_CTX) {
    I2_FN(0x8002FD50u);
    NV_R(30, R(5));
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 1888);
    if (CMPS(R(0), 0) == 0) {
        R(0) = 1;
        gm_set_u32(R(3) + 1888, R(0));
        LFS(0, F_5500_B49C);
        LFS(1, R(4) + 148);
        LFS(2, R(4) + 144);
        R(4) = R(1) + 16;
        STFS(R(1) + 8, 2);
        STFS(R(1) + 12, 1);
        STFS(R(1) + 16, 2);
        STFS(R(1) + 20, 1);
        STFS(R(1) + 24, 0);
        BL(0x8002FDB4u, hle_fn_800954D0);
        NV_R(31, gm_u32(R(30) + 4));
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 1000);
        ctx->ctr = R(12);
        ctx->lr = 0x8002FDCCu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(4) = (uint32_t)(int8_t)R(3);
        R(3) = R(31);
        R(5) = 0;
        BL(0x8002FDDCu, hle_fn_80065B80);
        R(3) = R(31);
        BL(0x8002FDE4u, hle_calcPlStarCnt__10dEnCombo_cFP8dActor_c);
        R(12) = gm_u32(R(31) + 96);
        NV_R(30, R(3));
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        ctx->lr = 0x8002FDFCu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(6) = gm_u8(R(3) + 0);
        R(6) = (uint32_t)(int8_t)R(6);
        if (CMPU(R(6), 0x3u) <= 0) {
            R(3) = gm_u32(D_SCORE_MNG_C_M_INSTANCE);
            R(4) = R(29);
            LFS(1, F_0_CC88);
            R(5) = R(30);
            LFS(2, F_24_CC8C);
            BL(0x8002FE24u, hle_ScoreSet__11dScoreMng_cFP8dActor_cUliff);
        }
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(4) = R(31);
        R(12) = gm_u32(R(12) + 320);
        ctx->ctr = R(12);
        ctx->lr = 0x8002FE3Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(3) = 1;
    } else {
        R(3) = 1;
    }
}

/* 0x8002FE60: calls fn_800954D0, fn_80065B80, dEnCombo_c::getComboScore, dScoreMng_c::ScoreSet;
 * virtual calls; a 48-byte frame */
static void eb2_2fe60(GM_CTX) {
    I2_FN(0x8002FE60u);
    NV_R(30, R(5));
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 1888);
    if (CMPS(R(0), 0) == 0) {
        R(0) = 1;
        gm_set_u32(R(3) + 1888, R(0));
        LFS(0, F_5500_B49C);
        LFS(1, R(4) + 148);
        LFS(2, R(4) + 144);
        R(4) = R(1) + 16;
        STFS(R(1) + 8, 2);
        STFS(R(1) + 12, 1);
        STFS(R(1) + 16, 2);
        STFS(R(1) + 20, 1);
        STFS(R(1) + 24, 0);
        BL(0x8002FEC4u, hle_fn_800954D0);
        NV_R(31, gm_u32(R(30) + 4));
        R(5) = 0;
        R(4) = gm_u32(R(31) + 308);
        R(3) = R(31);
        BL(0x8002FED8u, hle_fn_80065B80);
        R(3) = gm_u32(R(31) + 308);
        R(0) = R(3) + 1;
        gm_set_u32(R(31) + 308, R(0));
        if (CMPS(R(0), 8) >= 0) {
            R(0) = 8;
            gm_set_u32(R(31) + 308, R(0));
        }
        R(4) = gm_u32(R(31) + 308);
        R(3) = R(29) + 1296;
        BL(0x8002FF00u, hle_getComboScore__10dEnCombo_cFi);
        R(12) = gm_u32(R(31) + 96);
        NV_R(30, R(3));
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        ctx->lr = 0x8002FF18u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(6) = gm_u8(R(3) + 0);
        R(6) = (uint32_t)(int8_t)R(6);
        if (CMPU(R(6), 0x3u) <= 0) {
            R(3) = gm_u32(D_SCORE_MNG_C_M_INSTANCE);
            R(4) = R(29);
            LFS(1, F_0_CC88);
            R(5) = R(30);
            LFS(2, F_24_CC8C);
            BL(0x8002FF40u, hle_ScoreSet__11dScoreMng_cFP8dActor_cUliff);
        }
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(4) = R(31);
        R(12) = gm_u32(R(12) + 320);
        ctx->ctr = R(12);
        ctx->lr = 0x8002FF58u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(3) = 1;
    } else {
        R(3) = 1;
    }
}

/* 0x8002FF80: calls dGameCom::someCheck; a 32-byte frame */
static void eb2_2ff80(GM_CTX) {
    I2_FN(0x8002FF80u);
    LFS(1, F_0_5_B480);
    R(0) = 0;
    R(4) = R(1) + 8;
    NV_R(31, R(3));
    LFS(0, R(3) + 800);
    STFS(R(1) + 8, 0);
    LFS(0, R(3) + 804);
    STFS(R(1) + 12, 0);
    LFS(0, R(3) + 792);
    FS(0, F(1) * F(0));
    STFS(R(1) + 16, 0);
    LFS(0, R(3) + 796);
    FS(0, F(1) * F(0));
    STFS(R(1) + 20, 0);
    gm_set_u8(R(3) + 1902, R(0));
    R(3) = R(3) + 172;
    BL(0x8002FFD4u, hle_someCheck__8dGameComFP7mVec3_cP11sRangeDataF);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 1;
        gm_set_u8(R(31) + 1902, R(0));
    }
    R(3) = 0;
}

/* 0x80030000: calls dEn_c::bouncePlayer */
static void eb2_30000(GM_CTX) {
    LFS(1, F_4_B4A0);
    hle_bouncePlayer__5dEn_cFPvf(ctx, base);
}

/* 0x80030010: calls dIceMng_c::createIce, __destroy_arr; a 112-byte frame */
static void eb2_30010(GM_CTX) {
    I2_FN(0x80030010u);
    LFS(0, F_2_5);
    LFS(1, R(3) + 176);
    R(0) = gm_u32(R(3) + 1892);
    FS(2, F(1) - F(0));
    LFS(3, R(3) + 180);
    LFS(0, R(3) + 172);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    STFS(R(1) + 20, 0);
    STFS(R(1) + 24, 2);
    STFS(R(1) + 28, 3);
    if (CR_BIT(ctx, 2)) {
        LFS(0, F_44);
        FS(0, F(1) - F(0));
        STFS(R(1) + 24, 0);
    }
    R(6) = 0;
    gm_set_u32(R(1) + 36, R(6));
    LFS(6, R(1) + 20);
    R(0) = 1;
    LFS(3, F_1_55);
    R(4) = R(1) + 32;
    gm_set_u32(R(1) + 48, R(6));
    R(5) = 1;
    LFS(2, F_1_2);
    R(3) = R(3) + 1156;
    gm_set_u32(R(1) + 52, R(6));
    LFS(1, F_2_B4B4);
    gm_set_u32(R(1) + 56, R(6));
    LFS(4, R(1) + 28);
    gm_set_u32(R(1) + 44, R(6));
    LFS(5, R(1) + 24);
    gm_set_u32(R(1) + 40, R(6));
    LFS(0, F_0_B46C);
    gm_set_u32(R(1) + 60, R(6));
    gm_set_u32(R(1) + 64, R(6));
    gm_set_u32(R(1) + 68, R(6));
    gm_set_u32(R(1) + 72, R(6));
    gm_set_u32(R(1) + 76, R(6));
    gm_set_u32(R(1) + 80, R(6));
    gm_set_u32(R(1) + 84, R(6));
    gm_set_u32(R(1) + 88, R(6));
    gm_set_u32(R(1) + 32, R(0));
    STFS(R(1) + 36, 6);
    STFS(R(1) + 40, 5);
    STFS(R(1) + 44, 4);
    STFS(R(1) + 8, 3);
    STFS(R(1) + 12, 2);
    STFS(R(1) + 16, 1);
    STFS(R(1) + 48, 3);
    STFS(R(1) + 52, 2);
    STFS(R(1) + 56, 1);
    STFS(R(1) + 60, 0);
    STFS(R(1) + 64, 0);
    STFS(R(1) + 68, 0);
    STFS(R(1) + 72, 0);
    STFS(R(1) + 76, 0);
    STFS(R(1) + 80, 0);
    STFS(R(1) + 84, 0);
    STFS(R(1) + 88, 0);
    BL(0x8003010Cu, createIce__9dIceMng_cFP8dIceInfoi_800B8700);
    R(4) = GM_HA(FN_D_ICE_INFO_DT);
    NV_R(31, R(3));
    R(3) = R(1) + 32;
    R(5) = 60;
    R(4) = FN_D_ICE_INFO_DT;
    R(6) = 1;
    BL(0x80030128u, __destroy_arr_802DCA98);
    R(3) = R(31);
}

/* 0x80030140: calls nw4r::g3d::ResFile::GetResAnmChr, m3d::anmChr_c::bind, m3d::mdl_c::bindAnim; a
 * 32-byte frame */
static void eb2_30140(GM_CTX) {
    I2_FN(0x80030140u);
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x8003016Cu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 8, R(3));
    R(6) = R(31);
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = R(1) + 8;
    BL(0x80030184u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    ctx->f[1].u = ctx->f[31].u;
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x80030194u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
}

/* 0x800301B0: calls fn_80030140, m3d::banm_c::setUpdateRate; a 16-byte frame */
static void eb2_301b0(GM_CTX) {
    I2_FN(0x800301B0u);
    LFS(1, F_0_B46C);
    R(4) = STR_80427880;
    R(5) = 1;
    NV_R(31, R(3));
    BL(0x800301D4u, hle_fn_80030140);
    LFS(1, F_0_B46C);
    R(3) = R(31) + 1412;
    BL(0x800301E0u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 258);
    if (CMPS(R(0), 0) < 0) {
        R(0) = 1;
        gm_set_u8(R(31) + 840, R(0));
    } else {
        R(0) = 0;
        gm_set_u8(R(31) + 840, R(0));
    }
    R(0) = gm_u8(R(31) + 840);
    R(3) = GM_HA(D_8042C1A4);
    R(3) = D_8042C1A4;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + R(0));
    gm_set_u16(R(31) + 258, R(0));
}

/* 0x80030230: calls fn_800A8170; a 48-byte frame */
static void eb2_30230(GM_CTX) {
    I2_FN(0x80030230u);
    NV_R(30, R(3));
    BL(0x8003024Cu, hle_fn_800A8170);
    NV_R(31, gm_u8(R(30) + 1113));
    R(3) = GM_HA(D_802EE5C8);
    { uint32_t ea_ = D_802EE5C8; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(4) = GM_HA(D_8042C1B0);
    R(5) = rotl32(R(31), 2) & 0xFFFFFFFCu;
    LFS(2, F_3_9);
    R(8) = gm_u32(R(3) + 16);
    R(4) = D_8042C1B0;
    R(7) = gm_u32(R(3) + 20);
    R(0) = 1;
    R(6) = gm_u32(R(3) + 24);
    R(11) = gm_u32(R(3) + 4);
    R(10) = gm_u32(R(3) + 8);
    R(9) = gm_u32(R(3) + 12);
    R(3) = gm_u32(R(3) + 28);
    gm_set_u32(R(1) + 36, R(3));
    R(3) = gm_u8(R(30) + 909);
    LFS(3, R(4) + R(5));
    LFS(1, F_M4_C2D8);
    LFS(0, F_M0_24375);
    gm_set_u32(R(1) + 8, R(12));
    gm_set_u32(R(1) + 12, R(11));
    gm_set_u32(R(1) + 16, R(10));
    gm_set_u32(R(1) + 20, R(9));
    gm_set_u8(R(30) + 1074, R(0));
    STFS(R(30) + 1044, 3);
    STFS(R(30) + 1048, 2);
    STFS(R(30) + 1052, 1);
    STFS(R(30) + 1056, 0);
    gm_set_u32(R(30) + 1060, R(8));
    gm_set_u32(R(30) + 1064, R(7));
    gm_set_u32(R(30) + 1068, R(6));
    gm_set_u8(R(30) + 1072, R(31));
    gm_set_u8(R(30) + 1073, R(3));
    gm_set_u8(R(1) + 36, R(31));
    gm_set_u32(R(1) + 24, R(8));
    gm_set_u32(R(1) + 28, R(7));
    gm_set_u32(R(1) + 32, R(6));
    STFS(R(1) + 8, 3);
    STFS(R(1) + 12, 2);
    STFS(R(1) + 16, 1);
    STFS(R(1) + 20, 0);
    gm_set_u8(R(1) + 37, R(3));
}

/* 0x80030310: calls EffectManager_c::SetVsHitEffect, dEnemyMng_c::breakdownSE,
 * dEnemyMng_c::incQuakeComboCount, dEnCombo_c::getQuakeScore; a 64-byte frame */
static void eb2_30310(GM_CTX) {
    I2_FN(0x80030310u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(31, R(3));
    LFS(3, R(3) + 176);
    LFS(0, R(3) + 212);
    LFS(2, R(3) + 172);
    LFS(1, R(3) + 208);
    FS(3, F(3) + F(0));
    LFS(0, F_5500_B49C);
    FS(1, F(2) + F(1));
    STFS(R(1) + 12, 3);
    STFS(R(1) + 8, 1);
    STFS(R(1) + 16, 0);
    if (!CR_BIT(ctx, 2)) {
        if (CMPS(R(4), 1) == 0) {
            R(3) = R(1) + 8;
            BL(0x80030370u, SetVsHitEffect__15EffectManager_cFP7mVec3_c_800943D0);
        }
    } else {
        R(3) = R(1) + 8;
        BL(0x8003035Cu, SetVsHitEffect__15EffectManager_cFP7mVec3_c_800943D0);
    }
    R(3) = gm_u32(D_ENEMY_MNG_C_M_INSTANCE);
    R(5) = R(31) + 172;
    R(4) = gm_u32(R(3) + 340);
    BL(0x80030380u, hle_breakdownSE__11dEnemyMng_cFiRC7mVec3_c);
    R(3) = gm_u32(D_ENEMY_MNG_C_M_INSTANCE);
    R(4) = 0;
    BL(0x8003038Cu, hle_incQuakeComboCount__11dEnemyMng_cFi);
    R(4) = gm_u32(D_ENEMY_MNG_C_M_INSTANCE);
    R(3) = R(31) + 1296;
    R(4) = gm_u32(R(4) + 340);
    BL(0x8003039Cu, hle_getQuakeScore__10dEnCombo_cCFi);
    R(10) = GM_HA(D_802EE5E8);
    { uint32_t ea_ = D_802EE5E8; R(8) = ld32(base, ea_); R(10) = ea_; }
    gm_set_u32(R(1) + 24, R(8));
    R(4) = 1;
    R(5) = gm_u32(R(10) + 4);
    gm_set_u32(R(1) + 28, R(5));
    R(0) = gm_u32(R(10) + 28);
    R(7) = gm_u32(R(10) + 16);
    R(6) = gm_u32(R(10) + 24);
    gm_set_u32(R(1) + 52, R(0));
    R(5) = gm_u8(R(31) + 840);
    LFS(1, F_M4_C2D8);
    LFS(0, F_M0_24375);
    LFS(2, R(1) + 28);
    LFS(3, R(1) + 24);
    R(0) = gm_u8(R(1) + 53);
    R(9) = gm_u32(R(10) + 8);
    R(8) = gm_u32(R(10) + 12);
    gm_set_u32(R(1) + 32, R(9));
    gm_set_u32(R(1) + 36, R(8));
    gm_set_u8(R(31) + 1074, R(4));
    STFS(R(31) + 1044, 3);
    STFS(R(31) + 1048, 2);
    STFS(R(31) + 1052, 1);
    STFS(R(31) + 1056, 0);
    gm_set_u32(R(31) + 1060, R(7));
    gm_set_u32(R(31) + 1064, R(3));
    gm_set_u32(R(31) + 1068, R(6));
    gm_set_u8(R(31) + 1072, R(5));
    gm_set_u8(R(31) + 1073, R(0));
    gm_set_u32(R(1) + 40, R(7));
    gm_set_u32(R(1) + 48, R(6));
    STFS(R(1) + 32, 1);
    STFS(R(1) + 36, 0);
    gm_set_u32(R(1) + 44, R(3));
    gm_set_u8(R(1) + 52, R(5));
}

/* 0x80030440: calls fn_80030140, dScoreMng_c::ScoreSet, dScoreMng_c::UnKnownScoreSet; virtual
 * calls; a 16-byte frame */
static void eb2_30440(GM_CTX) {
    I2_FN(0x80030440u);
    LFS(1, F_1_B468);
    R(4) = STR_80427888;
    R(5) = 1;
    NV_R(31, R(3));
    BL(0x80030464u, hle_fn_80030140);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    ctx->lr = 0x80030478u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 688);
    ctx->ctr = R(12);
    ctx->lr = 0x8003048Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(5) = gm_u32(R(31) + 1064);
    R(6) = gm_u8(R(31) + 1073);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    R(6) = (uint32_t)(int8_t)R(6);
    if (!CR_BIT(ctx, 0)) {
        if (CMPU(R(6), 0x3u) > 0) {
            if (CMPS(R(6), 50) == 0) {
                R(3) = gm_u32(D_SCORE_MNG_C_M_INSTANCE);
                R(4) = R(31);
                LFS(1, F_0_B46C);
                LFS(2, F_24_B4B8);
                BL(0x800304DCu, hle_UnKnownScoreSet__11dScoreMng_cFP8dActor_cUlff);
            }
        } else {
            R(3) = gm_u32(D_SCORE_MNG_C_M_INSTANCE);
            R(4) = R(31);
            LFS(1, F_0_CC88);
            LFS(2, F_24_CC8C);
            BL(0x800304BCu, hle_ScoreSet__11dScoreMng_cFP8dActor_cUliff);
        }
    }
    R(0) = 1;
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80030500: calls ActivePhysics::removeFromList; a 16-byte frame */
static void eb2_30500(GM_CTX) {
    I2_FN(0x80030500u);
    NV_R(31, R(3));
    R(3) = R(3) + 328;
    BL(0x8003051Cu, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(31) + 1512;
    BL(0x80030524u, hle_removeFromList__13ActivePhysicsFv);
    R(3) = R(31) + 1676;
    BL(0x8003052Cu, hle_removeFromList__13ActivePhysicsFv);
}

/* 0x80030540: calls dAudio::cvtSndObjctPos, SndObjctCmnEmy::startSound; a 32-byte frame */
static void eb2_30540(GM_CTX) {
    I2_FN(0x80030540u);
    R(4) = R(3);
    R(3) = R(1) + 8;
    R(4) = R(4) + 172;
    NV_R(31, gm_u32(D_AUDIO_G_P_SND_OBJ_EMY));
    BL(0x80030564u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(31);
    R(5) = R(1) + 8;
    R(4) = 424;
    R(6) = 0;
    BL(0x80030578u, hle_startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul);
}

/* 0x80030590: a leaf */
static void eb2_30590(GM_CTX) {

}

/* 0x800305A0: calls HandleYSpeed, doSpriteMovement, fn_80096F60, m3d::fanm_c::isAnimationDone,
 * fn_80030140, dStageActor_c::Delete; virtual calls; a 16-byte frame */
static void eb2_305a0(GM_CTX) {
    I2_FN(0x800305A0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    ctx->lr = 0x800305C8u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = gm_u32(R(31) + 1892);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31);
        BL(0x800305DCu, hle_HandleYSpeed);
        R(3) = R(31);
        BL(0x800305E4u, hle_doSpriteMovement);
        R(3) = R(31);
        BL(0x800305ECu, hle_fn_80096F60);
        if (CMPS(R(3), 0) != 0) {
            LFS(0, F_0_B46C);
            STFS(R(31) + 236, 0);
        }
    }
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) == 0) {
        R(3) = R(31) + 1412;
        BL(0x8003061Cu, hle_isAnimationDone__Q23m3d6fanm_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(4) = GM_HA(STR_80304474);
            LFS(1, F_1_B468);
            R(3) = R(31);
            R(5) = 1;
            R(4) = STR_80304474;
            BL(0x8003063Cu, hle_fn_80030140);
            R(3) = 0;
            R(0) = 2;
            gm_set_u16(R(31) + 258, R(3));
            gm_set_u32(R(31) + 864, R(0));
        }
    } else {
        if (CMPS(R(0), 2) == 0) {
            R(3) = R(31) + 1412;
            BL(0x80030658u, hle_isAnimationDone__Q23m3d6fanm_cFv);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(31);
                R(4) = 1;
                BL(0x8003066Cu, hle_Delete__13dStageActor_cFUc);
            }
        }
    }
}

/* 0x80030680: calls fn_80030140, dScoreMng_c::ScoreSet; virtual calls; a 16-byte frame */
static void eb2_30680(GM_CTX) {
    I2_FN(0x80030680u);
    R(4) = GM_HA(STR_80304480);
    LFS(1, F_0_B46C);
    R(5) = 0;
    R(4) = STR_80304480;
    NV_R(31, R(3));
    BL(0x800306A8u, hle_fn_80030140);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    ctx->lr = 0x800306BCu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 258);
    R(3) = 0;
    LFS(0, F_0_B46C);
    LFS(1, R(31) + 1048);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(2, R(31) + 1044);
    LFS(3, R(31) + 1052);
    R(0) = gm_u8(R(31) + 1072);
    gm_set_u32(R(31) + 628, R(3));
    STFS(R(31) + 232, 2);
    STFS(R(31) + 236, 1);
    STFS(R(31) + 240, 0);
    STFS(R(31) + 244, 0);
    STFS(R(31) + 248, 3);
    STFS(R(31) + 252, 0);
    gm_set_u8(R(31) + 1113, R(0));
    if (CR_BIT(ctx, 0)) {
        R(0) = 1;
        gm_set_u8(R(31) + 840, R(0));
    } else {
        gm_set_u8(R(31) + 840, R(3));
    }
    R(0) = gm_u8(R(31) + 840);
    R(3) = GM_HA(D_8042C1A4);
    R(5) = gm_u32(R(31) + 1064);
    R(3) = D_8042C1A4;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    LFS(0, F_0_B46C);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + R(0));
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    LFS(1, R(31) + 1056);
    R(6) = gm_u8(R(31) + 1073);
    gm_set_u16(R(31) + 258, R(0));
    R(6) = (uint32_t)(int8_t)R(6);
    STFS(R(31) + 284, 0);
    STFS(R(31) + 276, 1);
    if (!CR_BIT(ctx, 0)) {
        if (CMPU(R(6), 0x3u) <= 0) {
            R(3) = gm_u32(D_SCORE_MNG_C_M_INSTANCE);
            R(4) = R(31);
            LFS(1, F_0_CC88);
            LFS(2, F_24_CC8C);
            BL(0x80030768u, hle_ScoreSet__11dScoreMng_cFP8dActor_cUliff);
        }
    }
    R(0) = gm_u8(R(31) + 913);
    if (CMPU(R(0), 0x1u) != 0) {
        LFS(0, F_4500_B4C0);
        STFS(R(31) + 180, 0);
    } else {
        LFS(0, F_M384_B4BC);
        STFS(R(31) + 180, 0);
    }
}

/* 0x800307A0: a leaf */
static void eb2_307a0(GM_CTX) {

}

/* 0x800307B0: calls HandleYSpeed, doSpriteMovement, DoStuffAndMarkDead; virtual calls; a 16-byte
 * frame */
static void eb2_307b0(GM_CTX) {
    I2_FN(0x800307B0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    ctx->lr = 0x800307D8u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(31);
    BL(0x800307E0u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x800307E8u, hle_doSpriteMovement);
    R(3) = gm_u8(R(31) + 840);
    R(0) = gm_u8(R(31) + 1113);
    if (CMPU(R(3), R(0)) != 0) {
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(3) = D_8042B4C4;
        R(5) = (uint32_t)(int16_t)gm_u16(R(31) + 256);
        R(0) = (uint32_t)(int16_t)gm_u16(R(3) + R(0));
        R(4) = (uint32_t)(int16_t)gm_u16(R(31) + 258);
        R(3) = R(5) - 3072;
        gm_set_u16(R(31) + 256, R(3));
        R(0) = R(4) + R(0);
        gm_set_u16(R(31) + 258, R(0));
    } else {
        R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
        R(3) = D_8042B4C4;
        R(4) = (uint32_t)(int16_t)gm_u16(R(31) + 256);
        R(3) = (uint32_t)(int16_t)gm_u16(R(3) + R(0));
        R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 258);
        R(4) = R(4) + 3072;
        gm_set_u16(R(31) + 256, R(4));
        R(0) = R(0) - R(3);
        gm_set_u16(R(31) + 258, R(0));
    }
    LFS(1, F_1_B468);
    R(3) = R(31);
    R(4) = R(31) + 172;
    BL(0x80030854u, hle_DoStuffAndMarkDead);
}

/* 0x80030870: a leaf */
static void eb2_30870(GM_CTX) {

}

/* 0x80030880: a leaf */
static void eb2_30880(GM_CTX) {

}

/* 0x80030890: a leaf */
static void eb2_30890(GM_CTX) {

}

/* 0x800308A0: a leaf */
static void eb2_308a0(GM_CTX) {

}

/* 0x800308B0: a leaf */
static void eb2_308b0(GM_CTX) {

}

/* 0x800308C0: a leaf */
static void eb2_308c0(GM_CTX) {

}

/* 0x800308D0: calls ActivePhysics_AddToList; a 16-byte frame */
static void eb2_308d0(GM_CTX) {
    I2_FN(0x800308D0u);
    NV_R(31, R(3));
    R(3) = R(3) + 328;
    BL(0x800308ECu, hle_ActivePhysics_AddToList);
    R(3) = R(31) + 1512;
    BL(0x800308F4u, hle_ActivePhysics_AddToList);
    R(3) = R(31) + 1676;
    BL(0x800308FCu, hle_ActivePhysics_AddToList);
}

/* 0x80030910: calls fn_8002F3F0, fn_8002F540; a 16-byte frame */
static void eb2_30910(GM_CTX) {
    I2_FN(0x80030910u);
    NV_R(31, R(3));
    BL(0x80030928u, hle_fn_8002F3F0);
    R(3) = R(31);
    BL(0x80030930u, hle_fn_8002F540);
}

/* 0x80030950: virtual calls; a 16-byte frame */
static void eb2_30950(GM_CTX) {
    I2_FN(0x80030950u);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ctx->lr = 0x8003096Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(3) + 0);
    R(4) = GM_HA(D_80358004);
    R(4) = D_80358004;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x80030984u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    R(0) = cntlzw(R(0));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x800309B0: a leaf */
static void eb2_309b0(GM_CTX) {

}

/* 0x800309C0: a leaf */
static void eb2_309c0(GM_CTX) {

}

/* 0x800309D0: a leaf */
static void eb2_309d0(GM_CTX) {
    R(3) = 0;
}

/* 0x800309E0: a leaf */
static void eb2_309e0(GM_CTX) {
    R(3) = 0;
}

/* 0x800309F0: a leaf */
static void eb2_309f0(GM_CTX) {
    R(3) = 0;
}

/* 0x80030A00: calls ActivePhysics::__dt, m3d::anmClr_c::__dt, m3d::fanm_c::__dt, m3d::mdl_c::__dt,
 * dHeapAllocator_c::__dt, dEn_c::__dt, _Z17FreeFromGameHeap1Pv; a 16-byte frame */
static void eb2_30a00(GM_CTX) {
    I2_FN(0x80030A00u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = -1;
        R(3) = R(3) + 1676;
        BL(0x80030A30u, hle___dt__13ActivePhysicsFv);
        R(3) = R(30) + 1512;
        R(4) = -1;
        BL(0x80030A3Cu, hle___dt__13ActivePhysicsFv);
        R(3) = R(30) + 1468;
        R(4) = -1;
        BL(0x80030A48u, hle___dt__Q23m3d8anmClr_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80030A58u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1348;
        R(4) = -1;
        BL(0x80030A64u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = -1;
        BL(0x80030A70u, hle___dt__16dHeapAllocator_cFv);
        R(3) = R(30);
        R(4) = 0;
        BL(0x80030A7Cu, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80030A8Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80030AB0: calls fn_80030EF0, dStateBase_c::__ct, __register_global_object, fn_8002EF50,
 * fn_8002EF60, fn_8002EF70; a 192-byte frame */
static void eb2_30ab0(GM_CTX) {
    I2_FN(0x80030AB0u);
    NV_R(29, GM_HA(STR_80304460));
    NV_R(28, GM_HA(D_803533E0));
    NV_R(29, STR_80304460);
    R(5) = R(29) + 744;
    R(11) = gm_u32(R(29) + 744);
    R(4) = R(29) + 756;
    R(3) = R(29) + 768;
    R(10) = gm_u32(R(5) + 4);
    NV_R(28, D_803533E0);
    R(9) = gm_u32(R(5) + 8);
    NV_R(25, R(29) + 888);
    R(8) = gm_u32(R(29) + 756);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 768);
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
    BL(0x80030B30u, hle_fn_80030EF0);
    NV_R(26, R(3));
    R(4) = R(25);
    R(3) = R(28) + 12;
    BL(0x80030B40u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    NV_R(25, gm_u32(R(1) + 140));
    R(12) = gm_u32(R(1) + 144);
    NV_R(30, GM_HA(VT_DSTATEBASE_C_80304880));
    R(11) = gm_u32(R(1) + 148);
    NV_R(30, VT_DSTATEBASE_C_80304880);
    R(10) = gm_u32(R(1) + 128);
    NV_R(31, GM_HA(FN_80030E90));
    R(9) = gm_u32(R(1) + 132);
    R(4) = FN_80030E90;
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
    BL(0x80030BACu, __register_global_object_802DC780);
    R(5) = R(29) + 780;
    R(4) = R(29) + 792;
    R(3) = R(29) + 804;
    R(11) = gm_u32(R(29) + 780);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 928);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 792);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 804);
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
    BL(0x80030C08u, hle_fn_8002EF50);
    NV_R(25, R(3));
    R(4) = R(27);
    R(3) = R(28) + 76;
    BL(0x80030C18u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 76;
    NV_R(26, gm_u32(R(1) + 104));
    R(12) = gm_u32(R(1) + 108);
    R(4) = R(31) + 3728;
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
    BL(0x80030C78u, __register_global_object_802DC780);
    R(5) = R(29) + 816;
    R(4) = R(29) + 828;
    R(3) = R(29) + 840;
    R(11) = gm_u32(R(29) + 816);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 972);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 828);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 840);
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
    BL(0x80030CD4u, hle_fn_8002EF60);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 140;
    BL(0x80030CE4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 140;
    NV_R(27, gm_u32(R(1) + 68));
    R(12) = gm_u32(R(1) + 72);
    R(4) = R(31) + 3728;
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
    BL(0x80030D44u, __register_global_object_802DC780);
    R(5) = R(29) + 852;
    R(4) = R(29) + 864;
    R(3) = R(29) + 876;
    R(11) = gm_u32(R(29) + 852);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1012);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 864);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 876);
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
    BL(0x80030DA0u, hle_fn_8002EF70);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 204;
    BL(0x80030DB0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 204;
    NV_R(27, gm_u32(R(1) + 32));
    R(12) = gm_u32(R(1) + 36);
    R(4) = R(31) + 3728;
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
    BL(0x80030E10u, __register_global_object_802DC780);
    R(11) = R(1) + 192;
}

/* ================================================================== daEnKuriboBase_c (the Goombas' base: EN_KURIBO, EN_PATA_KURIBO, EN_MAME_KURIBO ...) */

/* 0x80030EF0: a leaf */
static void eb2_30ef0(GM_CTX) {
    R(3) = GM_HA(D_EN_C_STATE_ID_DIE_OTHER);
    R(3) = D_EN_C_STATE_ID_DIE_OTHER;
}

/* 0x800311E0: a leaf */
static void eb2_311e0(GM_CTX) {
    R(3) = GM_HA(D_STATE_BASE_C_M_NO_STATE);
    R(3) = D_STATE_BASE_C_M_NO_STATE;
}

/* 0x800311F0: a leaf */
static void eb2_311f0(GM_CTX) {
    R(3) = GM_HA(D_STATE_BASE_C_M_NO_STATE);
    R(3) = D_STATE_BASE_C_M_NO_STATE;
}

/* 0x80031200: a leaf */
static void eb2_31200(GM_CTX) {
    R(3) = GM_HA(D_STATE_BASE_C_M_NO_STATE);
    R(3) = D_STATE_BASE_C_M_NO_STATE;
}

/* 0x80031210: calls ActivePhysics_InitWithStruct, ActivePhysics_AddToList,
 * dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3; virtual calls; a 16-byte frame */
static void eb2_31210(GM_CTX) {
    I2_FN(0x80031210u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 696);
    ctx->ctr = R(12);
    ctx->lr = 0x80031234u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(5) = GM_HA(D_802EE608);
    R(4) = R(31);
    R(3) = R(31) + 328;
    R(5) = D_802EE608;
    BL(0x80031248u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(31) + 328;
    BL(0x80031250u, hle_ActivePhysics_AddToList);
    LFS(0, F_M4_B4D4);
    R(3) = R(31);
    STFS(R(31) + 248, 0);
    R(4) = R(31) + 172;
    BL(0x80031264u, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(5) = GM_HA(D_8042C1A4);
    R(0) = 0;
    R(4) = gm_u32(R(31) + 4);
    R(6) = rotl32(R(3), 1) & 0x1FEu;
    R(5) = D_8042C1A4;
    LFS(0, F_0_B4D8);
    R(5) = (uint32_t)(int16_t)gm_u16(R(5) + R(6));
    R(4) = rotl32(R(4), 16) & 0x1u;
    gm_set_u8(R(31) + 840, R(3));
    R(3) = R(31);
    gm_set_u16(R(31) + 258, R(5));
    gm_set_u8(R(31) + 913, R(4));
    STFS(R(31) + 1516, 0);
    gm_set_u16(R(31) + 2136, R(0));
    gm_set_u32(R(31) + 1304, R(0));
    R(12) = gm_u32(R(31) + 96);
    R(12) = gm_u32(R(12) + 712);
    ctx->ctr = R(12);
    ctx->lr = 0x800312B0u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = 1;
}

/* 0x800312D0: a leaf */
static void eb2_312d0(GM_CTX) {

}

/* 0x800312E0: calls dHeapAllocator_c::createFrmHeap, dHeapAllocator_c::adjustFrmHeap; virtual
 * calls; a 16-byte frame */
static void eb2_312e0(GM_CTX) {
    I2_FN(0x800312E0u);
    R(4) = GM_HA(M_HEAP_GAME_HEAPS);
    R(6) = 0;
    R(7) = 32;
    NV_R(31, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(M_HEAP_GAME_HEAPS);
    R(4) = -1;
    BL(0x80031310u, hle_createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 700);
    ctx->ctr = R(12);
    ctx->lr = 0x80031324u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 704);
    ctx->ctr = R(12);
    ctx->lr = 0x80031338u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(31) + 1316;
    BL(0x80031340u, hle_adjustFrmHeap__16dHeapAllocator_cFv);
}

/* 0x80031360: a leaf */
static void eb2_31360(GM_CTX) {

}

/* 0x80031370: calls _Z19RetrieveFileFromArcPvPcS0_, nw4r::g3d::ResFile::GetResMdl,
 * m3d::mdl_c::setup, sub, nw4r::g3d::ResFile::GetResAnmChr, m3d::anmChr_c::setup,
 * nw4r::g3d::ResFile::GetResAnmTexPat, m3d::anmTexPat_c::setup; a 48-byte frame */
static void eb2_31370(GM_CTX) {
    I2_FN(0x80031370u);
    R(5) = GM_HA(STR_803048E8);
    R(4) = STR_80427890;
    R(5) = STR_803048E8;
    NV_R(30, R(3));
    R(6) = gm_u32(DVDCLASS);
    R(3) = R(6) + 4;
    BL(0x800313A0u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(4) = STR_80427890;
    BL(0x800313B0u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 24, R(3));
    NV_R(31, R(3));
    R(3) = R(30) + 1348;
    R(4) = R(1) + 24;
    R(5) = R(30) + 1316;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x800313D4u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1348;
    BL(0x800313DCu, hle_sub_80064BD0);
    R(3) = R(30) + 1344;
    R(4) = STR_80427898;
    BL(0x800313E8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 16, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(1) + 20;
    R(5) = R(1) + 16;
    gm_set_u32(R(1) + 20, R(31));
    R(6) = R(30) + 1316;
    R(7) = 0;
    BL(0x80031408u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(30) + 1344;
    R(4) = STR_80427898;
    BL(0x80031414u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(30) + 1468, R(3));
    R(4) = R(1) + 12;
    R(5) = R(1) + 8;
    R(6) = R(30) + 1316;
    gm_set_u32(R(1) + 8, R(3));
    R(3) = R(30) + 1472;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(R(1) + 12, R(31));
    BL(0x8003143Cu, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
}

/* 0x80031460: a leaf */
static void eb2_31460(GM_CTX) {
    R(3) = 1;
}

/* 0x80031470: calls fn_80031CC0, fn_80031B30, fn_800319A0, fn_80031A30, fn_80065110, fn_80031B70,
 * dStageActor_c::checkZoneBoundaries; virtual calls; a 16-byte frame */
static void eb2_31470(GM_CTX) {
    I2_FN(0x80031470u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    ctx->lr = 0x80031498u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = gm_u8(R(31) + 912);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31);
        BL(0x800314ACu, hle_fn_80031CC0);
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 740);
        ctx->ctr = R(12);
        ctx->lr = 0x800314C0u; ppc_call_indirect(ctx, base, ctx->ctr);
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            ctx->lr = 0x800314DCu; ppc_call_indirect(ctx, base, ctx->ctr);
            R(12) = gm_u32(R(3) + 0);
            R(4) = GM_HA(D_80358004);
            R(4) = D_80358004;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            ctx->lr = 0x800314F4u; ppc_call_indirect(ctx, base, ctx->ctr);
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) |R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = R(31);
                BL(0x8003150Cu, hle_fn_80031B30);
            }
        }
        R(3) = R(31);
        BL(0x80031514u, hle_fn_800319A0);
        if (CMPS(R(3), 0) != 0) {
            R(12) = gm_u32(R(31) + 916);
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            ctx->lr = 0x80031530u; ppc_call_indirect(ctx, base, ctx->ctr);
            R(12) = gm_u32(R(3) + 0);
            R(4) = GM_HA(D_80358004);
            R(4) = D_80358004;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            ctx->lr = 0x80031548u; ppc_call_indirect(ctx, base, ctx->ctr);
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) |R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(3) = R(31);
                BL(0x80031560u, hle_fn_80031A30);
            }
        }
        R(3) = R(31);
        BL(0x80031568u, hle_fn_80065110);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31);
            BL(0x80031578u, hle_fn_80031B70);
        }
    }
    R(4) = gm_u16(R(31) + 2136);
    R(3) = R(31);
    BL(0x80031584u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    R(3) = 1;
}

/* 0x800315A0: a leaf */
static void eb2_315a0(GM_CTX) {
    R(3) = 0;
}

/* 0x800315B0: virtual calls; a 16-byte frame */
static void eb2_315b0(GM_CTX) {
    I2_FN(0x800315B0u);
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 708);
    ctx->ctr = R(12);
    ctx->lr = 0x800315CCu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = 1;
}

/* 0x800315E0: virtual calls */
static void eb2_315e0(GM_CTX) {
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x800315F0: calls fn_80064AF0, PSMTXTrans, mMtx::applyRotationY, PSMTXConcat,
 * mMtx::applyRotationX, mMtx::applyRotationZ, m3d::mdl_c::setDrawMatrix, m3d::mdl_c::setScale,
 * m3d::mdl_c::calcWorld; a 160-byte frame */
static void eb2_315f0(GM_CTX) {
    I2_FN(0x800315F0u);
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
    BL(0x80031644u, hle_fn_80064AF0);
    LFS(3, R(1) + 48);
    R(3) = R(31) + 124;
    LFS(2, R(1) + 44);
    LFS(1, R(1) + 40);
    BL(0x80031658u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(R(1) + 22);
    R(3) = R(31) + 124;
    gm_set_u16(R(1) + 16, R(0));
    R(4) = R(1) + 16;
    BL(0x8003166Cu, hle_applyRotationY__4mMtxFPs);
    LFS(1, F_0_B4D8);
    R(3) = R(1) + 104;
    LFS(2, R(31) + 212);
    ctx->f[3].u = ctx->f[1].u;
    BL(0x80031680u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 124;
    R(4) = R(1) + 104;
    R(5) = R(3);
    BL(0x80031690u, PSMTXConcat_801C0540);
    R(0) = gm_u16(R(1) + 20);
    R(3) = R(31) + 124;
    gm_set_u16(R(1) + 12, R(0));
    R(4) = R(1) + 12;
    BL(0x800316A4u, hle_applyRotationX__4mMtxFPs);
    LFS(0, R(31) + 212);
    R(3) = R(1) + 56;
    LFS(1, F_0_B4D8);
    ctx->f[2].u = ctx->f[0].u ^ 0x8000000000000000ull;
    ctx->f[3].u = ctx->f[1].u;
    BL(0x800316BCu, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 124;
    R(4) = R(1) + 56;
    R(5) = R(3);
    BL(0x800316CCu, PSMTXConcat_801C0540);
    R(0) = gm_u16(R(1) + 24);
    R(3) = R(31) + 124;
    gm_set_u16(R(1) + 8, R(0));
    R(4) = R(1) + 8;
    BL(0x800316E0u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x800316ECu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(2, R(31) + 1132);
    R(3) = R(31) + 1348;
    LFS(1, R(31) + 1128);
    R(4) = R(1) + 28;
    LFS(0, R(31) + 1124);
    STFS(R(1) + 28, 0);
    STFS(R(1) + 32, 1);
    STFS(R(1) + 36, 2);
    BL(0x80031710u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x8003171Cu, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80031730: virtual calls */
static void eb2_31730(GM_CTX) {
    do {
        R(0) = gm_u8(R(3) + 840);
        LFS(1, R(4) + 92);
        if (CMPU(R(0), 0x1u) == 0) {
            LFS(0, F_0_B4D8);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                break;
            }
        }
        if (CMPS(R(0), 0) != 0) {
            return;
        } else {
            LFS(0, F_0_B4D8);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 0)) {
                return;
            }
        }
    } while (0);
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 716);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x80031780: a leaf */
static void eb2_31780(GM_CTX) {

}

/* 0x80031790: calls usedForDeterminingStatePress_or_playerCollision, dEn_c::playerCollision;
 * virtual calls; a 32-byte frame */
static void eb2_31790(GM_CTX) {
    I2_FN(0x80031790u);
    R(6) = 0;
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    BL(0x800317C4u, hle_usedForDeterminingStatePress_or_playerCollision);
    if (CMPS(R(3), 1) == 0) {
        R(12) = gm_u32(R(28) + 96);
        R(3) = R(28);
        R(4) = R(31);
        R(12) = gm_u32(R(12) + 680);
        ctx->ctr = R(12);
        ctx->lr = 0x800317F8u; ppc_call_indirect(ctx, base, ctx->ctr);
    } else {
        if (CMPS(R(3), 3) == 0) {
            R(12) = gm_u32(R(28) + 96);
            R(3) = R(28);
            R(4) = R(31);
            R(12) = gm_u32(R(12) + 688);
            ctx->ctr = R(12);
            ctx->lr = 0x80031814u; ppc_call_indirect(ctx, base, ctx->ctr);
        } else {
            if (CMPS(R(3), 0) == 0) {
                R(12) = gm_u32(R(28) + 96);
                R(3) = R(28);
                R(12) = gm_u32(R(12) + 744);
                ctx->ctr = R(12);
                ctx->lr = 0x8003182Cu; ppc_call_indirect(ctx, base, ctx->ctr);
                if (CMPS(R(3), 0) == 0) {
                    R(3) = R(28);
                    R(4) = R(29);
                    R(5) = R(30);
                    BL(0x80031844u, hle_playerCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics);
                }
            }
        }
    }
}

/* 0x80031870: calls dEn_c::killByDieFall */
static void eb2_31870(GM_CTX) {
    R(5) = 1;
    hle_killByDieFall__5dEn_cFP13dStageActor_c(ctx, base);
}

/* 0x80031880: a leaf */
static void eb2_31880(GM_CTX) {
    R(3) = 0;
}

/* 0x80031890: calls usedForDeterminingStatePress_or_playerCollision, dEn_c::yoshiCollision; virtual
 * calls; a 32-byte frame */
static void eb2_31890(GM_CTX) {
    I2_FN(0x80031890u);
    R(6) = 0;
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    BL(0x800318C4u, hle_usedForDeterminingStatePress_or_playerCollision);
    if (CMPS(R(3), 1) == 0) {
        R(12) = gm_u32(R(28) + 96);
        R(3) = R(28);
        R(4) = R(31);
        R(12) = gm_u32(R(12) + 692);
        ctx->ctr = R(12);
        ctx->lr = 0x800318F0u; ppc_call_indirect(ctx, base, ctx->ctr);
    } else {
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(28) + 96);
            R(3) = R(28);
            R(12) = gm_u32(R(12) + 744);
            ctx->ctr = R(12);
            ctx->lr = 0x80031908u; ppc_call_indirect(ctx, base, ctx->ctr);
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(28);
                R(4) = R(29);
                R(5) = R(30);
                BL(0x80031920u, hle_yoshiCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics);
            }
        }
    }
}

/* 0x80031940: calls fn_800A0FB0 */
static void eb2_31940(GM_CTX) {
    hle_fn_800A0FB0(ctx, base);
}

/* 0x80031950: calls dEn_c::killWithSpecifiedState; a 16-byte frame */
static void eb2_31950(GM_CTX) {
    I2_FN(0x80031950u);
    R(6) = GM_HA(D_EN_C_STATE_ID_DIE_OTHER);
    R(7) = 0;
    R(5) = R(1) + 8;
    R(6) = D_EN_C_STATE_ID_DIE_OTHER;
    LFS(0, R(3) + 236);
    LFS(1, R(3) + 232);
    STFS(R(1) + 8, 1);
    STFS(R(1) + 12, 0);
    BL(0x80031980u, hle_killWithSpecifiedState__5dEn_cFP13dStageActor_cP7Point2dP12dStateBase_cUi);
}

/* 0x80031990: a leaf */
static void eb2_31990(GM_CTX) {

}

/* 0x800319A0: calls dBc_c::isFoot, Actor_GetVec3WithValuesAdded, dBc_c::getUnitType,
 * dBc_c::getUnitKind; a 32-byte frame */
static void eb2_319a0(GM_CTX) {
    I2_FN(0x800319A0u);
    NV_R(30, R(3));
    R(3) = R(3) + 492;
    BL(0x800319C0u, hle_isFoot__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(4) = R(30);
        R(3) = R(1) + 8;
        BL(0x800319D4u, hle_Actor_GetVec3WithValuesAdded);
        LFS(1, R(1) + 8);
        LFS(2, R(1) + 12);
        R(3) = gm_u8(R(30) + 911);
        BL(0x800319E4u, hle_getUnitType__5dBc_cFffUc);
        NV_R(31, R(3));
        LFS(1, R(1) + 8);
        LFS(2, R(1) + 12);
        R(3) = gm_u8(R(30) + 911);
        BL(0x800319F8u, hle_getUnitKind__5dBc_cFffUc);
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

/* 0x80031A30: calls Actor_GetVec3WithValuesAdded; virtual calls; a 48-byte frame */
static void eb2_31a30(GM_CTX) {
    I2_FN(0x80031A30u);
    NV_R(31, R(3));
    R(3) = R(1) + 20;
    R(4) = R(31);
    BL(0x80031A50u, hle_Actor_GetVec3WithValuesAdded);
    LFS(2, R(1) + 24);
    R(4) = GM_HA(STR_80304900);
    LFS(1, R(1) + 20);
    R(3) = R(31) + 1824;
    LFS(0, F_5500_B4DC);
    R(4) = STR_80304900;
    STFS(R(1) + 8, 1);
    R(6) = R(1) + 8;
    R(5) = 0;
    R(7) = 0;
    STFS(R(1) + 12, 2);
    R(8) = 0;
    STFS(R(1) + 16, 0);
    R(12) = gm_u32(R(31) + 1824);
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    ctx->lr = 0x80031A94u; ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x80031AB0: virtual calls; a 16-byte frame */
static void eb2_31ab0(GM_CTX) {
    I2_FN(0x80031AB0u);
    R(5) = 0;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 96);
    R(4) = R(30);
    R(12) = gm_u32(R(12) + 1012);
    ctx->ctr = R(12);
    ctx->lr = 0x80031AE8u; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(4) = R(31);
        R(12) = gm_u32(R(12) + 720);
        ctx->ctr = R(12);
        ctx->lr = 0x80031B08u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(3) = 1;
    }
}

/* 0x80031B30: a leaf */
static void eb2_31b30(GM_CTX) {
    R(0) = gm_u8(R(3) + 911);
    if (CMPS(R(0), 0) != 0) {
        LFS(0, F_M2500_B4E0);
        STFS(R(3) + 180, 0);
    } else {
        R(0) = gm_u8(R(3) + 913);
        R(4) = GM_HA(D_8042BB20);
        R(4) = D_8042BB20;
        LFS(1, R(3) + 1516);
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        LFS(0, R(4) + R(0));
        FS(0, F(1) + F(0));
        STFS(R(3) + 180, 0);
    }
}

/* 0x80031B70: calls fn_800954D0, dAudio::cvtSndObjctPos, SndObjctCmnEmy::startSound; a 96-byte
 * frame */
static void eb2_31b70(GM_CTX) {
    I2_FN(0x80031B70u);
    LFS(0, F_0_B4D8);
    NV_R(31, R(3));
    LFS(2, R(3) + 172);
    LFS(1, R(3) + 184);
    FS(1, F(2) - F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    LFS(1, R(3) + 176);
    R(0) = rotl32(R(0), 3) & 0x1u;
    LFS(0, F_5500_B4DC);
    R(0) = cntlzw(R(0));
    STFS(R(1) + 16, 2);
    NV_R(29, rotl32(R(0), 27) & 0xFFu);
    R(4) = R(1) + 24;
    STFS(R(1) + 20, 1);
    STFS(R(1) + 24, 2);
    STFS(R(1) + 28, 1);
    STFS(R(1) + 32, 0);
    BL(0x80031BD8u, hle_fn_800954D0);
    NV_R(30, gm_u32(D_AUDIO_G_P_SND_OBJ_EMY));
    R(3) = R(1) + 8;
    R(4) = R(31) + 172;
    BL(0x80031BE8u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(30);
    R(5) = R(1) + 8;
    R(4) = 379;
    R(6) = 0;
    BL(0x80031BFCu, hle_startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul);
    R(8) = GM_HA(D_802EE630);
    R(4) = GM_HA(D_8042C1B0);
    R(8) = D_802EE630;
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

/* 0x80031CC0: calls dBc_c::getUnitType, dBc_c::getUnitKind; a 80-byte frame */
static void eb2_31cc0(GM_CTX) {
    I2_FN(0x80031CC0u);
    do {
        LFS(0, F_3_B4E4);
        NV_R(28, R(3));
        LFS(2, R(3) + 364);
        LFS(3, R(3) + 356);
        FS(31, F(0) + F(2));
        LFS(1, R(3) + 172);
        LFS(2, R(3) + 360);
        LFS(0, R(3) + 176);
        FS(30, F(1) + F(3));
        R(3) = gm_u8(R(3) + 911);
        FS(29, F(0) + F(2));
        FS(1, F(30) + F(31));
        ctx->f[2].u = ctx->f[29].u;
        BL(0x80031D2Cu, hle_getUnitType__5dBc_cFffUc);
        ctx->f[2].u = ctx->f[29].u;
        NV_R(29, R(3));
        FS(1, F(30) + F(31));
        R(3) = gm_u8(R(28) + 911);
        BL(0x80031D40u, hle_getUnitKind__5dBc_cFffUc);
        ctx->f[2].u = ctx->f[29].u;
        NV_R(30, R(3) & 0xFFu);
        FS(1, F(30) - F(31));
        R(3) = gm_u8(R(28) + 911);
        BL(0x80031D54u, hle_getUnitType__5dBc_cFffUc);
        ctx->f[2].u = ctx->f[29].u;
        NV_R(31, R(3));
        FS(1, F(30) - F(31));
        R(3) = gm_u8(R(28) + 911);
        BL(0x80031D68u, hle_getUnitKind__5dBc_cFffUc);
        R(0) = R(29) & 0x400u;
        CR0(ctx, R(0));
        R(3) = R(3) & 0xFFu;
        if (!CR_BIT(ctx, 2)) {
            if (CMPU(R(30), 0x2u) >= 0) {
                break;
            }
        }
        R(0) = R(31) & 0x400u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            if (CMPU(R(3), 0x2u) >= 0) {
                break;
            }
        }
        R(0) = 3;
        gm_set_u8(R(28) + 487, R(0));
        return;
    } while (0);
    R(0) = gm_u8(R(28) + 913);
    if (CMPS(R(0), 0) != 0) {
        R(0) = 2;
        gm_set_u8(R(28) + 487, R(0));
    } else {
        R(0) = 1;
        gm_set_u8(R(28) + 487, R(0));
    }
}

/* 0x80031DF0: calls nw4r::g3d::ResFile::GetResAnmChr, m3d::anmChr_c::bind, m3d::mdl_c::bindAnim,
 * m3d::banm_c::setUpdateRate, m3d::anmTexPat_c::setUpdateRateForEntry,
 * m3d::anmTexPat_c::setEntryByte34, dGameCom::rndInt, m3d::anmTexPat_c::setFrameForEntry; a 32-byte
 * frame */
static void eb2_31df0(GM_CTX) {
    I2_FN(0x80031DF0u);
    R(4) = STR_80427898;
    NV_R(31, R(3));
    R(3) = R(3) + 1344;
    BL(0x80031E10u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 8, R(3));
    R(3) = R(31) + 1412;
    R(4) = R(31) + 1348;
    R(5) = R(1) + 8;
    R(6) = 0;
    BL(0x80031E28u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, F_2_B4E8);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 1412;
    BL(0x80031E38u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, F_2_B4E8);
    R(3) = R(31) + 1412;
    BL(0x80031E44u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, F_0_B4D8);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 1472;
    BL(0x80031E54u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, F_1_B4EC);
    R(3) = R(31) + 1472;
    R(4) = 0;
    BL(0x80031E64u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(31) + 1472;
    R(4) = 0;
    R(5) = 0;
    BL(0x80031E74u, hle_setEntryByte34__Q23m3d11anmTexPat_cFUci);
    R(3) = 180;
    BL(0x80031E7Cu, hle_rndInt__8dGameComFUl);
    gm_set_u32(R(1) + 20, R(3));
    R(0) = 0x43300000u;
    { uint32_t ea_ = D_I2F_UNSIGNED; ctx->f[1].u = ld64(base, ea_); }
    R(3) = R(31) + 1472;
    gm_set_u32(R(1) + 16, R(0));
    R(4) = 0;
    { uint32_t ea_ = (R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
    FS(1, F(0) - F(1));
    BL(0x80031EA0u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
}

/* 0x80031EC0: calls fn_80064A30; virtual calls; a 16-byte frame */
static void eb2_31ec0(GM_CTX) {
    I2_FN(0x80031EC0u);
    NV_R(31, R(3));
    LFS(3, R(3) + 172);
    LFS(2, R(3) + 208);
    LFS(1, R(4) + 172);
    LFS(0, R(4) + 208);
    FS(2, F(3) + F(2));
    FS(1, F(1) + F(0));
    BL(0x80031EF0u, hle_fn_80064A30);
    gm_set_u8(R(31) + 840, R(3));
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(31) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ctx->lr = 0x80031F08u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(3) + 0);
    R(4) = GM_HA(D_8035352C);
    R(4) = D_8035352C;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x80031F20u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 96);
        R(4) = GM_HA(D_803534EC);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_803534EC;
        ctx->ctr = R(12);
        ctx->lr = 0x80031F4Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    }
    R(0) = gm_u8(R(31) + 840);
    R(4) = GM_HA(D_8042C1A4);
    R(4) = D_8042C1A4;
    R(3) = R(31);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = (uint32_t)(int16_t)gm_u16(R(4) + R(0));
    gm_set_u16(R(31) + 258, R(0));
    R(12) = gm_u32(R(31) + 96);
    R(12) = gm_u32(R(12) + 724);
    ctx->ctr = R(12);
    ctx->lr = 0x80031F78u; ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x80031F90: a leaf */
static void eb2_31f90(GM_CTX) {

}

/* 0x80031FA0: calls dBc_c::getUnitType, dBc_c::getUnitKind, dBc_c::getFootAttr, mEf::createEffect;
 * a 48-byte frame */
static void eb2_31fa0(GM_CTX) {
    I2_FN(0x80031FA0u);
    do {
        LFS(3, F_5500_B4DC);
        LFS(0, F_8_B4F8);
        NV_R(29, R(3));
        LFS(4, R(3) + 176);
        LFS(1, R(3) + 172);
        STFS(R(1) + 8, 1);
        FS(2, F(4) - F(0));
        STFS(R(1) + 12, 4);
        STFS(R(1) + 16, 3);
        R(3) = gm_u8(R(3) + 911);
        BL(0x80031FE4u, hle_getUnitType__5dBc_cFffUc);
        LFS(2, R(1) + 12);
        NV_R(30, R(3));
        LFS(0, F_8_B4F8);
        LFS(1, R(1) + 8);
        FS(2, F(2) - F(0));
        R(3) = gm_u8(R(29) + 911);
        BL(0x80032000u, hle_getUnitKind__5dBc_cFffUc);
        NV_R(31, rotl32(R(3), 16) & 0xFFu);
        R(3) = R(29) + 492;
        BL(0x8003200Cu, hle_getFootAttr__5dBc_cFv);
        R(0) = R(3) & 0xFFFFu;
        if (CMPU(R(0), 0xCu) != 0) {
            R(0) = R(30) & 0x8000u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                if (CMPU(R(31), 0x3u) == 0) {
                    break;
                }
            }
            R(3) = GM_HA(STR_80304924);
            R(5) = R(1) + 8;
            R(3) = STR_80304924;
            R(4) = 0;
            R(6) = 0;
            R(7) = 0;
            BL(0x80032064u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
            return;
        }
    } while (0);
    R(3) = GM_HA(STR_80304910);
    R(5) = R(1) + 8;
    R(3) = STR_80304910;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x80032044u, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
}

/* 0x80032080: a leaf */
static void eb2_32080(GM_CTX) {
    R(3) = gm_u32(R(3) + 580);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(3) + 0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u16(R(3) + 8);
            R(0) = R(3) - 466;
            R(0) = cntlzw(R(0));
            R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
}

/* 0x800320C0: virtual calls; a 16-byte frame */
static void eb2_320c0(GM_CTX) {
    I2_FN(0x800320C0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    ctx->lr = 0x800320E8u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(3) + 0);
    R(4) = GM_HA(D_8035352C);
    R(4) = D_8035352C;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ctx->lr = 0x80032100u; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 728);
        ctx->ctr = R(12);
        ctx->lr = 0x8003211Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 724);
    ctx->ctr = R(12);
    ctx->lr = 0x80032130u; ppc_call_indirect(ctx, base, ctx->ctr);
    LFS(1, F_0_B4D8);
    LFS(2, F_M0_1875_B4FC);
    LFS(0, F_M4_B4D4);
    STFS(R(31) + 276, 2);
    STFS(R(31) + 244, 1);
    STFS(R(31) + 248, 0);
    STFS(R(31) + 252, 1);
}

/* 0x80032160: a leaf */
static void eb2_32160(GM_CTX) {

}

/* 0x80032170: calls HandleYSpeed, doSpriteMovement, SmoothRotation__FPsss, dBc_c::isFoot,
 * SomeStrangeModification, fn_80032080, dAudio::isBgmAccentSign, DoStuffAndMarkDead; virtual calls;
 * a 16-byte frame */
static void eb2_32170(GM_CTX) {
    I2_FN(0x80032170u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    ctx->lr = 0x80032198u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(30);
    BL(0x800321A0u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x800321A8u, hle_doSpriteMovement);
    R(0) = gm_u8(R(30) + 840);
    R(4) = GM_HA(D_8042C1A4);
    R(4) = D_8042C1A4;
    R(3) = R(30) + 258;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(5) = 512;
    R(4) = (uint32_t)(int16_t)gm_u16(R(4) + R(0));
    BL(0x800321C8u, hle_SmoothRotation__FPsss);
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 736);
    ctx->ctr = R(12);
    ctx->lr = 0x800321DCu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(30) + 492;
    BL(0x800321E4u, hle_isFoot__5dBc_cFv);
    NV_R(31, R(3));
    R(3) = R(30);
    BL(0x800321F0u, hle_SomeStrangeModification);
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        if (CMPS(R(31), 0) != 0) {
            R(0) = gm_u8(R(30) + 1117);
            if (CMPS(R(0), 0) == 0) {
                LFS(1, R(30) + 236);
                LFS(0, F_0_B4D8);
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
        LFS(0, F_0_B4D8);
        R(3) = R(30);
        STFS(R(30) + 1100, 0);
        STFS(R(30) + 236, 0);
        BL(0x8003220Cu, hle_fn_80032080);
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(30) + 96);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 748);
            ctx->ctr = R(12);
            ctx->lr = 0x80032248u; ppc_call_indirect(ctx, base, ctx->ctr);
            if (CMPS(R(3), 0) != 0) {
                R(3) = 1;
                BL(0x80032258u, hle_isBgmAccentSign__6dAudioFUc);
                if (CMPS(R(3), 0) != 0) {
                    LFS(0, F_2_B4E8);
                    STFS(R(30) + 236, 0);
                }
            }
        } else {
            R(12) = gm_u32(R(30) + 96);
            R(4) = GM_HA(D_8035356C);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = D_8035356C;
            ctx->ctr = R(12);
            ctx->lr = 0x80032230u; ppc_call_indirect(ctx, base, ctx->ctr);
            return;
        }
    }
    R(0) = gm_u8(R(30) + 840);
    R(3) = 21;
    R(4) = gm_u32(R(30) + 628);
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
    R(0) = R(4) &R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 96);
        R(4) = GM_HA(D_8035352C);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_8035352C;
        ctx->ctr = R(12);
        ctx->lr = 0x800322D8u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
    LFS(1, F_1_B4EC);
    R(3) = R(30);
    R(4) = R(30) + 172;
    BL(0x800322E8u, hle_DoStuffAndMarkDead);
}

/* 0x80032300: virtual calls; a 16-byte frame */
static void eb2_32300(GM_CTX) {
    I2_FN(0x80032300u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    ctx->lr = 0x80032328u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(31) + 1472);
    R(3) = R(31) + 1472;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x8003233Cu; ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x80032350: a leaf */
static void eb2_32350(GM_CTX) {

}

/* 0x80032360: a leaf */
static void eb2_32360(GM_CTX) {
    R(3) = 1;
}

/* 0x80032370: virtual calls; a 16-byte frame */
static void eb2_32370(GM_CTX) {
    I2_FN(0x80032370u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    ctx->lr = 0x80032398u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(3) + 0);
    R(4) = GM_HA(D_8035356C);
    R(4) = D_8035356C;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ctx->lr = 0x800323B0u; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(31) + 840);
        LFS(0, F_0_B4D8);
        R(0) = R(0) ^ 0x1u;
        STFS(R(31) + 232, 0);
        gm_set_u8(R(31) + 840, R(0));
    }
}

/* 0x800323E0: a leaf */
static void eb2_323e0(GM_CTX) {

}

/* 0x800323F0: calls HandleYSpeed, doSpriteMovement, dBc_c::isFoot, SomeStrangeModification,
 * fn_80032080, dAudio::isBgmAccentSign, DoStuffAndMarkDead, SmoothRotation__FPsss; virtual calls; a
 * 16-byte frame */
static void eb2_323f0(GM_CTX) {
    I2_FN(0x800323F0u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    ctx->lr = 0x80032418u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(30);
    BL(0x80032420u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x80032428u, hle_doSpriteMovement);
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 736);
    ctx->ctr = R(12);
    ctx->lr = 0x8003243Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(30) + 492;
    BL(0x80032444u, hle_isFoot__5dBc_cFv);
    NV_R(31, R(3));
    R(3) = R(30);
    BL(0x80032450u, hle_SomeStrangeModification);
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        if (CMPS(R(31), 0) != 0) {
            R(0) = gm_u8(R(30) + 1117);
            if (CMPS(R(0), 0) == 0) {
                LFS(1, R(30) + 236);
                LFS(0, F_0_B4D8);
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    LFS(1, R(30) + 232);
                    LFS(0, R(30) + 784);
                    FS(0, F(1) + F(0));
                    STFS(R(30) + 232, 0);
                }
            }
        }
    } else {
        LFS(0, F_0_B4D8);
        R(3) = R(30);
        STFS(R(30) + 236, 0);
        BL(0x80032468u, hle_fn_80032080);
        if (CMPS(R(3), 0) == 0) {
            R(12) = gm_u32(R(30) + 96);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 748);
            ctx->ctr = R(12);
            ctx->lr = 0x800324A4u; ppc_call_indirect(ctx, base, ctx->ctr);
            if (CMPS(R(3), 0) != 0) {
                R(3) = 1;
                BL(0x800324B4u, hle_isBgmAccentSign__6dAudioFUc);
                if (CMPS(R(3), 0) != 0) {
                    LFS(0, F_2_B4E8);
                    STFS(R(30) + 236, 0);
                }
            }
        } else {
            R(12) = gm_u32(R(30) + 96);
            R(4) = GM_HA(D_8035356C);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 212);
            R(4) = D_8035356C;
            ctx->ctr = R(12);
            ctx->lr = 0x8003248Cu; ppc_call_indirect(ctx, base, ctx->ctr);
            return;
        }
    }
    LFS(1, F_1_B4EC);
    R(3) = R(30);
    R(4) = R(30) + 172;
    BL(0x80032510u, hle_DoStuffAndMarkDead);
    R(0) = gm_u8(R(30) + 840);
    R(4) = GM_HA(D_8042C1A4);
    R(4) = D_8042C1A4;
    R(3) = R(30) + 258;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(5) = 512;
    R(4) = (uint32_t)(int16_t)gm_u16(R(4) + R(0));
    BL(0x80032530u, hle_SmoothRotation__FPsss);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(30) + 96);
        R(4) = GM_HA(D_803534EC);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_803534EC;
        ctx->ctr = R(12);
        ctx->lr = 0x80032554u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x80032570: virtual calls; a 16-byte frame */
static void eb2_32570(GM_CTX) {
    I2_FN(0x80032570u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 724);
    ctx->ctr = R(12);
    ctx->lr = 0x80032594u; ppc_call_indirect(ctx, base, ctx->ctr);
    LFS(0, F_5_5);
    STFS(R(31) + 236, 0);
}

/* 0x800325B0: a leaf */
static void eb2_325b0(GM_CTX) {

}

/* 0x800325C0: calls HandleYSpeed, doSpriteMovement, SmoothRotation__FPsss, SomeStrangeModification,
 * fn_80032080, DoStuffAndMarkDead; virtual calls; a 16-byte frame */
static void eb2_325c0(GM_CTX) {
    I2_FN(0x800325C0u);
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    ctx->lr = 0x800325E8u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(30);
    BL(0x800325F0u, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x800325F8u, hle_doSpriteMovement);
    R(0) = gm_u8(R(30) + 840);
    R(4) = GM_HA(D_8042C1A4);
    R(4) = D_8042C1A4;
    R(3) = R(30) + 258;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(5) = 512;
    R(4) = (uint32_t)(int16_t)gm_u16(R(4) + R(0));
    BL(0x80032618u, hle_SmoothRotation__FPsss);
    NV_R(31, R(3));
    R(3) = R(30);
    BL(0x80032624u, hle_SomeStrangeModification);
    R(0) = R(3) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(30) + 232);
        R(0) = gm_u8(R(30) + 840);
        ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
        R(0) = R(0) ^ 0x1u;
        gm_set_u8(R(30) + 840, R(0));
        STFS(R(30) + 232, 0);
    }
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, F_0_B4D8);
        R(3) = R(30);
        STFS(R(30) + 236, 0);
        BL(0x8003265Cu, hle_fn_80032080);
        if (CMPS(R(3), 0) == 0) {
            if (CMPS(R(31), 0) == 0) {
                R(12) = gm_u32(R(30) + 96);
                R(4) = GM_HA(D_8035352C);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 212);
                R(4) = D_8035352C;
                ctx->ctr = R(12);
                ctx->lr = 0x800326C0u; ppc_call_indirect(ctx, base, ctx->ctr);
            } else {
                R(12) = gm_u32(R(30) + 96);
                R(4) = GM_HA(D_803534EC);
                R(3) = R(30);
                R(12) = gm_u32(R(12) + 212);
                R(4) = D_803534EC;
                ctx->ctr = R(12);
                ctx->lr = 0x800326A0u; ppc_call_indirect(ctx, base, ctx->ctr);
            }
        } else {
            R(12) = gm_u32(R(30) + 96);
            R(3) = R(30);
            R(12) = gm_u32(R(12) + 664);
            ctx->ctr = R(12);
            ctx->lr = 0x80032678u; ppc_call_indirect(ctx, base, ctx->ctr);
        }
    }
    LFS(1, F_1_B4EC);
    R(3) = R(30);
    R(4) = R(30) + 172;
    BL(0x800326D0u, hle_DoStuffAndMarkDead);
}

/* 0x800326F0: calls nw4r::g3d::ResFile::GetResAnmChr, m3d::anmChr_c::bind, m3d::mdl_c::bindAnim;
 * virtual calls; a 32-byte frame */
static void eb2_326f0(GM_CTX) {
    I2_FN(0x800326F0u);
    R(4) = STR_804278A0;
    NV_R(31, R(3));
    R(3) = R(3) + 1344;
    BL(0x80032710u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 8, R(3));
    R(3) = R(31) + 1412;
    R(4) = R(31) + 1348;
    R(5) = R(1) + 8;
    R(6) = 1;
    BL(0x80032728u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, F_2_B4E8);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 1412;
    BL(0x80032738u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(0, F_0_B4D8);
    R(3) = R(31);
    STFS(R(31) + 232, 0);
    STFS(R(31) + 236, 0);
    STFS(R(31) + 240, 0);
    R(12) = gm_u32(R(31) + 96);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    ctx->lr = 0x8003275Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = 0;
    R(0) = 30;
    gm_set_u16(R(31) + 258, R(3));
    gm_set_u16(R(31) + 1280, R(0));
}

/* 0x80032780: calls dEn_c::dieOther_End */
static void eb2_32780(GM_CTX) {
    hle_dieOther_End__5dEn_cFv(ctx, base);
}

/* 0x80032790: calls dStageActor_c::Delete; virtual calls; a 16-byte frame */
static void eb2_32790(GM_CTX) {
    I2_FN(0x80032790u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    ctx->lr = 0x800327B8u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = gm_u16(R(31) + 1280);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31);
        R(4) = 1;
        BL(0x800327D0u, hle_Delete__13dStageActor_cFUc);
    }
}

/* 0x800327F0: virtual calls */
static void eb2_327f0(GM_CTX) {
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 676);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x80032800: a leaf */
static void eb2_32800(GM_CTX) {
    R(3) = gm_u32(R(3) + 1520);
}

/* 0x80032810: calls m3d::banm_c::setUpdateRate; a 16-byte frame */
static void eb2_32810(GM_CTX) {
    I2_FN(0x80032810u);
    LFS(1, F_2_B4E8);
    NV_R(31, R(3));
    R(3) = R(3) + 1412;
    BL(0x80032830u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(0, R(31) + 1524);
    R(0) = 0;
    STFS(R(31) + 232, 0);
    gm_set_u32(R(31) + 1520, R(0));
}

/* 0x80032860: calls m3d::banm_c::setUpdateRate; a 16-byte frame */
static void eb2_32860(GM_CTX) {
    I2_FN(0x80032860u);
    LFS(1, F_3_B4E4);
    NV_R(31, R(3));
    R(3) = R(3) + 1412;
    BL(0x80032880u, hle_setUpdateRate__Q23m3d6banm_cFf);
    LFS(1, R(31) + 232);
    R(0) = 1;
    LFS(0, F_0_B4D8);
    STFS(R(31) + 1524, 1);
    STFS(R(31) + 232, 0);
    STFS(R(31) + 236, 0);
    STFS(R(31) + 240, 0);
    gm_set_u32(R(31) + 1520, R(0));
}

/* 0x800328C0: calls Actor_GetVec3WithValuesAdded, dAudio::getRemotePlayer, dAudio::cvtSndObjctPos,
 * SndObjctCmnEmy::startSound; a 48-byte frame */
static void eb2_328c0(GM_CTX) {
    I2_FN(0x800328C0u);
    R(4) = R(3);
    R(3) = R(1) + 16;
    NV_R(30, R(5));
    BL(0x800328E4u, hle_Actor_GetVec3WithValuesAdded);
    R(3) = R(30);
    BL(0x800328ECu, hle_getRemotePlayer__6dAudioFi);
    NV_R(30, gm_u32(D_AUDIO_G_P_SND_OBJ_EMY));
    NV_R(31, R(3));
    R(3) = R(1) + 8;
    R(4) = R(1) + 16;
    BL(0x80032900u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(30);
    R(6) = R(31);
    R(5) = R(1) + 8;
    R(4) = 371;
    BL(0x80032914u, hle_startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul);
}

/* 0x80032930: calls mEf::levelEffect_c::cleanup, EGG::Effect::__dt, m3d::anmTexPat_c::__dt,
 * m3d::fanm_c::__dt, m3d::mdl_c::__dt, dHeapAllocator_c::__dt, dEn_c::__dt,
 * _Z17FreeFromGameHeap1Pv; a 32-byte frame */
static void eb2_32930(GM_CTX) {
    I2_FN(0x80032930u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(31) = a_ + 0x720u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                R(4) = GM_HA(M_EF_LEVEL_EFFECT_C_VT);
                R(3) = R(31);
                R(4) = M_EF_LEVEL_EFFECT_C_VT;
                gm_set_u32(R(31) + 0, R(4));
                BL(0x80032978u, hle_cleanup__Q23mEf13levelEffect_cFv);
                if (CMPS(R(31), 0) != 0) {
                    R(3) = R(31);
                    R(4) = 0;
                    BL(0x8003298Cu, hle___dt__Q23EGG6EffectFv);
                }
            }
        }
        { uint32_t a_ = R(29); R(31) = a_ + 0x5F8u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(4) = GM_HA(M_EF_LEVEL_EFFECT_C_VT);
            R(3) = R(31);
            R(4) = M_EF_LEVEL_EFFECT_C_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x800329A8u, hle_cleanup__Q23mEf13levelEffect_cFv);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x800329BCu, hle___dt__Q23EGG6EffectFv);
            }
        }
        R(3) = R(29) + 1472;
        R(4) = -1;
        BL(0x800329C8u, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x800329D8u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(29) + 1348;
        R(4) = -1;
        BL(0x800329E4u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1316;
        R(4) = -1;
        BL(0x800329F0u, hle___dt__16dHeapAllocator_cFv);
        R(3) = R(29);
        R(4) = 0;
        BL(0x800329FCu, hle___dt__5dEn_cFv);
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x80032A0Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80032A30: calls mEf::levelEffect_c::cleanup, EGG::Effect::__dt, __dl__FPv; a 16-byte frame */
static void eb2_32a30(GM_CTX) {
    I2_FN(0x80032A30u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = GM_HA(M_EF_LEVEL_EFFECT_C_VT);
            R(4) = M_EF_LEVEL_EFFECT_C_VT;
            gm_set_u32(R(3) + 0, R(4));
            BL(0x80032A68u, hle_cleanup__Q23mEf13levelEffect_cFv);
            if (CMPS(R(30), 0) != 0) {
                R(3) = R(30);
                R(4) = 0;
                BL(0x80032A7Cu, hle___dt__Q23EGG6EffectFv);
            }
        }
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x80032A8Cu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x80032AB0: calls fn_800311E0, dStateBase_c::__ct, __register_global_object, fn_800311F0,
 * fn_80031200, fn_80032EF0; a 192-byte frame */
static void eb2_32ab0(GM_CTX) {
    I2_FN(0x80032AB0u);
    NV_R(29, GM_HA(STR_803048E8));
    NV_R(28, GM_HA(D_803534E0));
    NV_R(29, STR_803048E8);
    R(5) = R(29) + 832;
    R(11) = gm_u32(R(29) + 832);
    R(4) = R(29) + 844;
    R(3) = R(29) + 856;
    R(10) = gm_u32(R(5) + 4);
    NV_R(28, D_803534E0);
    R(9) = gm_u32(R(5) + 8);
    NV_R(25, R(29) + 976);
    R(8) = gm_u32(R(29) + 844);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 856);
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
    BL(0x80032B30u, hle_fn_800311E0);
    NV_R(26, R(3));
    R(4) = R(25);
    R(3) = R(28) + 12;
    BL(0x80032B40u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    NV_R(25, gm_u32(R(1) + 140));
    R(12) = gm_u32(R(1) + 144);
    NV_R(30, GM_HA(VT_DSTATEBASE_C_80304D40));
    R(11) = gm_u32(R(1) + 148);
    NV_R(30, VT_DSTATEBASE_C_80304D40);
    R(10) = gm_u32(R(1) + 128);
    NV_R(31, GM_HA(FN_80032E90));
    R(9) = gm_u32(R(1) + 132);
    R(4) = FN_80032E90;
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
    BL(0x80032BACu, __register_global_object_802DC780);
    R(5) = R(29) + 868;
    R(4) = R(29) + 880;
    R(3) = R(29) + 892;
    R(11) = gm_u32(R(29) + 868);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1008);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 880);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 892);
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
    BL(0x80032C08u, hle_fn_800311F0);
    NV_R(25, R(3));
    R(4) = R(27);
    R(3) = R(28) + 76;
    BL(0x80032C18u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 76;
    NV_R(26, gm_u32(R(1) + 104));
    R(12) = gm_u32(R(1) + 108);
    R(4) = R(31) + 11920;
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
    BL(0x80032C78u, __register_global_object_802DC780);
    R(5) = R(29) + 904;
    R(4) = R(29) + 916;
    R(3) = R(29) + 928;
    R(11) = gm_u32(R(29) + 904);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1040);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 916);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 928);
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
    BL(0x80032CD4u, hle_fn_80031200);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 140;
    BL(0x80032CE4u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 140;
    NV_R(27, gm_u32(R(1) + 68));
    R(12) = gm_u32(R(1) + 72);
    R(4) = R(31) + 11920;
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
    BL(0x80032D44u, __register_global_object_802DC780);
    R(5) = R(29) + 940;
    R(4) = R(29) + 952;
    R(3) = R(29) + 964;
    R(11) = gm_u32(R(29) + 940);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1076);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 952);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 964);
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
    BL(0x80032DA0u, hle_fn_80032EF0);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 204;
    BL(0x80032DB0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 204;
    NV_R(27, gm_u32(R(1) + 32));
    R(12) = gm_u32(R(1) + 36);
    R(4) = R(31) + 11920;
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
    BL(0x80032E10u, __register_global_object_802DC780);
    R(11) = R(1) + 192;
}

/* ================================================================== daEnLkuriboBase_c (the large Goombas' base: EN_LARGE_KURIBO, EN_MIDDLE_KURIBO ...) */

/* 0x80032EF0: a leaf */
static void eb2_32ef0(GM_CTX) {
    R(3) = GM_HA(D_EN_C_STATE_ID_DIE_OTHER);
    R(3) = D_EN_C_STATE_ID_DIE_OTHER;
}

/* 0x800331E0: a leaf */
static void eb2_331e0(GM_CTX) {
    R(3) = GM_HA(D_STATE_BASE_C_M_NO_STATE);
    R(3) = D_STATE_BASE_C_M_NO_STATE;
}

/* 0x800331F0: a leaf */
static void eb2_331f0(GM_CTX) {
    R(3) = GM_HA(D_STATE_BASE_C_M_NO_STATE);
    R(3) = D_STATE_BASE_C_M_NO_STATE;
}

/* 0x80033200: a leaf */
static void eb2_33200(GM_CTX) {
    R(3) = GM_HA(D_STATE_BASE_C_M_NO_STATE);
    R(3) = D_STATE_BASE_C_M_NO_STATE;
}

/* 0x80033210: a leaf */
static void eb2_33210(GM_CTX) {
    R(3) = GM_HA(D_STATE_BASE_C_M_NO_STATE);
    R(3) = D_STATE_BASE_C_M_NO_STATE;
}

/* 0x80033220: a leaf */
static void eb2_33220(GM_CTX) {
    R(3) = GM_HA(D_STATE_BASE_C_M_NO_STATE);
    R(3) = D_STATE_BASE_C_M_NO_STATE;
}

/* 0x80033230: calls fn_80033310, dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3,
 * ActivePhysics_InitWithStruct, ActivePhysics_AddToList, fn_80034060; virtual calls; a 32-byte
 * frame */
static void eb2_33230(GM_CTX) {
    I2_FN(0x80033230u);
    NV_R(31, R(3));
    BL(0x80033248u, hle_fn_80033310);
    LFS(0, F_M4_B508);
    R(3) = R(31);
    STFS(R(31) + 248, 0);
    R(4) = R(31) + 172;
    BL(0x8003325Cu, hle_dSprite_c__getXDirectionOfFurthestPlayerRelativeToVEC3);
    R(4) = GM_HA(D_8042C1A4);
    R(0) = 2;
    R(6) = rotl32(R(3), 1) & 0x1FEu;
    R(5) = GM_HA(D_802EE650);
    R(4) = D_8042C1A4;
    gm_set_u8(R(31) + 840, R(3));
    R(3) = (uint32_t)(int16_t)gm_u16(R(4) + R(6));
    R(4) = R(31);
    gm_set_u16(R(31) + 258, R(3));
    R(3) = R(31) + 328;
    R(5) = D_802EE650;
    gm_set_u32(R(31) + 1304, R(0));
    BL(0x80033290u, hle_ActivePhysics_InitWithStruct);
    R(3) = R(31) + 328;
    BL(0x80033298u, hle_ActivePhysics_AddToList);
    R(0) = gm_u32(R(31) + 288);
    R(7) = GM_HA(D_80304DA8);
    R(3) = R(31);
    R(4) = R(1) + 8;
    R(0) = R(0) | 0x200u;
    gm_set_u32(R(31) + 288, R(0));
    { uint32_t ea_ = D_80304DA8; R(6) = ld32(base, ea_); R(7) = ea_; }
    gm_set_u32(R(1) + 8, R(6));
    R(5) = gm_u32(R(7) + 4);
    R(0) = gm_u32(R(7) + 8);
    gm_set_u32(R(1) + 12, R(5));
    gm_set_u32(R(1) + 16, R(0));
    BL(0x800332CCu, hle_fn_80034060);
    R(0) = 0;
    gm_set_u8(R(31) + 877, R(0));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 96);
    R(12) = gm_u32(R(12) + 700);
    ctx->ctr = R(12);
    ctx->lr = 0x800332E8u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = 1;
}

/* 0x80033300: a leaf */
static void eb2_33300(GM_CTX) {

}

/* 0x80033310: calls dHeapAllocator_c::createFrmHeap, _Z19RetrieveFileFromArcPvPcS0_,
 * nw4r::g3d::ResFile::GetResMdl, m3d::mdl_c::setup, sub, nw4r::g3d::ResFile::GetResAnmChr,
 * m3d::anmChr_c::setup, nw4r::g3d::ResFile::GetResAnmTexPat, m3d::anmTexPat_c::setup,
 * m3d::anmTexPat_c::bindEntry, dHeapAllocator_c::adjustFrmHeap; a 48-byte frame */
static void eb2_33310(GM_CTX) {
    I2_FN(0x80033310u);
    R(4) = GM_HA(M_HEAP_GAME_HEAPS);
    R(6) = 0;
    R(7) = 32;
    NV_R(30, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(M_HEAP_GAME_HEAPS);
    R(4) = -1;
    BL(0x80033344u, hle_createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl);
    R(3) = gm_u32(DVDCLASS);
    R(5) = GM_HA(STR_80304DB4);
    NV_R(31, GM_HA(STR_80304DC8));
    R(5) = STR_80304DB4;
    R(3) = R(3) + 4;
    R(4) = STR_80304DC8;
    BL(0x80033360u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(4) = R(31) + 19912;
    BL(0x80033370u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 24, R(3));
    NV_R(31, R(3));
    R(3) = R(30) + 1348;
    R(4) = R(1) + 24;
    R(5) = R(30) + 1316;
    R(6) = 35;
    R(7) = 1;
    R(8) = 0;
    BL(0x80033394u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1348;
    BL(0x8003339Cu, hle_sub_80064BD0);
    R(3) = R(30) + 1344;
    R(4) = STR_804278A8;
    BL(0x800333A8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 16, R(3));
    R(3) = R(30) + 1412;
    R(4) = R(1) + 20;
    R(5) = R(1) + 16;
    gm_set_u32(R(1) + 20, R(31));
    R(6) = R(30) + 1316;
    R(7) = 0;
    BL(0x800333C8u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    R(3) = R(30) + 1344;
    R(4) = STR_804278A8;
    BL(0x800333D4u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(30) + 1468, R(3));
    R(4) = R(1) + 12;
    R(5) = R(1) + 8;
    R(6) = R(30) + 1316;
    gm_set_u32(R(1) + 8, R(3));
    R(3) = R(30) + 1472;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(R(1) + 12, R(31));
    BL(0x800333FCu, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    R(0) = gm_u32(R(30) + 1468);
    R(3) = R(30) + 1472;
    gm_set_u32(R(1) + 28, R(0));
    R(4) = R(30) + 1348;
    R(5) = R(1) + 28;
    R(6) = 0;
    R(7) = 0;
    BL(0x8003341Cu, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(3) = R(30) + 1316;
    BL(0x80033424u, hle_adjustFrmHeap__16dHeapAllocator_cFv);
}

/* 0x80033440: a leaf */
static void eb2_33440(GM_CTX) {
    R(3) = 1;
}

/* 0x80033450: calls fn_80065110, fn_80033F10, dStageActor_c::checkZoneBoundaries; virtual calls; a
 * 16-byte frame */
static void eb2_33450(GM_CTX) {
    I2_FN(0x80033450u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    ctx->lr = 0x80033478u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(31);
    BL(0x80033480u, hle_fn_80065110);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        R(4) = 0;
        BL(0x800334A0u, hle_checkZoneBoundaries__13dStageActor_cFUi);
    } else {
        R(3) = R(31);
        BL(0x80033490u, hle_fn_80033F10);
    }
    R(3) = 1;
}

/* 0x800334C0: virtual calls; a 16-byte frame */
static void eb2_334c0(GM_CTX) {
    I2_FN(0x800334C0u);
    { uint32_t ea_ = R(3) + 1348; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x800334DCu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = 1;
}

/* 0x800334F0: calls fn_80064AF0, PSMTXTrans, mMtx::applyRotationY, PSMTXConcat,
 * mMtx::applyRotationX, mMtx::applyRotationZ, m3d::mdl_c::setDrawMatrix, m3d::mdl_c::setScale,
 * m3d::mdl_c::calcWorld; a 160-byte frame */
static void eb2_334f0(GM_CTX) {
    I2_FN(0x800334F0u);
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
    BL(0x80033544u, hle_fn_80064AF0);
    LFS(3, R(1) + 48);
    R(3) = R(31) + 124;
    LFS(2, R(1) + 44);
    LFS(1, R(1) + 40);
    BL(0x80033558u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(R(1) + 22);
    R(3) = R(31) + 124;
    gm_set_u16(R(1) + 16, R(0));
    R(4) = R(1) + 16;
    BL(0x8003356Cu, hle_applyRotationY__4mMtxFPs);
    LFS(1, F_0_B50C);
    R(3) = R(1) + 104;
    LFS(2, R(31) + 212);
    ctx->f[3].u = ctx->f[1].u;
    BL(0x80033580u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 124;
    R(4) = R(1) + 104;
    R(5) = R(3);
    BL(0x80033590u, PSMTXConcat_801C0540);
    R(0) = gm_u16(R(1) + 20);
    R(3) = R(31) + 124;
    gm_set_u16(R(1) + 12, R(0));
    R(4) = R(1) + 12;
    BL(0x800335A4u, hle_applyRotationX__4mMtxFPs);
    LFS(0, R(31) + 212);
    R(3) = R(1) + 56;
    LFS(1, F_0_B50C);
    ctx->f[2].u = ctx->f[0].u ^ 0x8000000000000000ull;
    ctx->f[3].u = ctx->f[1].u;
    BL(0x800335BCu, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 124;
    R(4) = R(1) + 56;
    R(5) = R(3);
    BL(0x800335CCu, PSMTXConcat_801C0540);
    R(0) = gm_u16(R(1) + 24);
    R(3) = R(31) + 124;
    gm_set_u16(R(1) + 8, R(0));
    R(4) = R(1) + 8;
    BL(0x800335E0u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x800335ECu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    LFS(1, R(31) + 228);
    R(3) = R(31) + 1348;
    LFS(0, R(31) + 1892);
    R(4) = R(1) + 28;
    LFS(3, R(31) + 224);
    FS(4, F(1) + F(0));
    LFS(2, R(31) + 1888);
    LFS(1, R(31) + 220);
    LFS(0, R(31) + 1884);
    FS(2, F(3) + F(2));
    FS(0, F(1) + F(0));
    STFS(R(1) + 32, 2);
    STFS(R(1) + 28, 0);
    STFS(R(1) + 36, 4);
    BL(0x80033628u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x80033634u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80033650: calls fn_80168400, nw4r::g3d::ResMdl::GetResNode, m3d::mdl_c::getMatrixForNode,
 * fn_8016F130; a 80-byte frame */
static void eb2_33650(GM_CTX) {
    I2_FN(0x80033650u);
    NV_R(31, R(3));
    R(3) = R(3) + 1348;
    BL(0x8003366Cu, hle_fn_80168400);
    gm_set_u32(R(1) + 8, R(3));
    R(4) = GM_HA(STR_80304DD4);
    R(3) = R(1) + 8;
    R(4) = STR_80304DD4;
    BL(0x80033680u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    R(4) = R(3);
    CR0(ctx, R(4));
    R(3) = R(31) + 1348;
    if (CR_BIT(ctx, 2)) {
        R(4) = 0;
    } else {
        R(4) = gm_u32(R(4) + 12);
    }
    R(5) = R(1) + 16;
    BL(0x800336A0u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = R(1) + 16;
    R(4) = R(31) + 1816;
    BL(0x800336ACu, hle_fn_8016F130);
    R(4) = GM_HA(STR_80304DE0);
    R(3) = R(1) + 8;
    R(4) = STR_80304DE0;
    BL(0x800336BCu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    R(4) = R(3);
    CR0(ctx, R(4));
    R(3) = R(31) + 1348;
    if (CR_BIT(ctx, 2)) {
        R(4) = 0;
    } else {
        R(4) = gm_u32(R(4) + 12);
    }
    R(5) = R(1) + 16;
    BL(0x800336DCu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = R(1) + 16;
    R(4) = R(31) + 1828;
    BL(0x800336E8u, hle_fn_8016F130);
    R(3) = R(1) + 8;
    R(4) = STR_804278B0;
    BL(0x800336F4u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    R(4) = R(3);
    CR0(ctx, R(4));
    R(3) = R(31) + 1348;
    if (CR_BIT(ctx, 2)) {
        R(4) = 0;
    } else {
        R(4) = gm_u32(R(4) + 12);
    }
    R(5) = R(1) + 16;
    BL(0x80033714u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    R(3) = R(1) + 16;
    R(4) = R(31) + 1840;
    BL(0x80033720u, hle_fn_8016F130);
}

/* 0x80033740: virtual calls; a 16-byte frame */
static void eb2_33740(GM_CTX) {
    I2_FN(0x80033740u);
    do {
        NV_R(30, R(3));
        R(0) = gm_u8(R(3) + 840);
        LFS(1, R(4) + 92);
        if (CMPU(R(0), 0x1u) == 0) {
            LFS(0, F_0_B50C);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (CR_BIT(ctx, 1)) {
                break;
            }
        }
        if (CMPS(R(0), 0) != 0) {
            return;
        } else {
            LFS(0, F_0_B50C);
            cr_fcmp(ctx, 0, F(1), F(0));
            if (!CR_BIT(ctx, 0)) {
                return;
            }
        }
    } while (0);
    { uint32_t ea_ = R(3) + 916; R(12) = ld32(base, ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ctx->lr = 0x80033798u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(3) + 0);
    NV_R(31, GM_HA(D_8035362C));
    R(4) = D_8035362C;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x800337B0u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(4) = R(31) + 13868;
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        ctx->lr = 0x800337D8u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x800337F0: calls usedForDeterminingStatePress_or_playerCollision, dEn_c::playerCollision;
 * virtual calls; a 32-byte frame */
static void eb2_337f0(GM_CTX) {
    I2_FN(0x800337F0u);
    R(6) = 0;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x8003381Cu, hle_usedForDeterminingStatePress_or_playerCollision);
    if (CMPS(R(3), 1) == 0) {
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 728);
        ctx->ctr = R(12);
        ctx->lr = 0x8003384Cu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 732);
        ctx->ctr = R(12);
        ctx->lr = 0x80033860u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(0) = gm_u8(R(30) + 161);
        R(4) = GM_HA(D_8035366C);
        R(3) = R(29);
        R(0) = R(0) | 0x2u;
        gm_set_u8(R(30) + 161, R(0));
        R(4) = D_8035366C;
        R(12) = gm_u32(R(29) + 96);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        ctx->lr = 0x80033888u; ppc_call_indirect(ctx, base, ctx->ctr);
    } else {
        if (CMPS(R(3), 3) == 0) {
            R(12) = gm_u32(R(29) + 96);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 728);
            ctx->ctr = R(12);
            ctx->lr = 0x800338A0u; ppc_call_indirect(ctx, base, ctx->ctr);
            R(12) = gm_u32(R(29) + 96);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 732);
            ctx->ctr = R(12);
            ctx->lr = 0x800338B4u; ppc_call_indirect(ctx, base, ctx->ctr);
            R(0) = gm_u8(R(30) + 161);
            R(4) = GM_HA(D_8035366C);
            R(3) = R(29);
            R(0) = R(0) | 0x2u;
            gm_set_u8(R(30) + 161, R(0));
            R(4) = D_8035366C;
            R(12) = gm_u32(R(29) + 96);
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            ctx->lr = 0x800338DCu; ppc_call_indirect(ctx, base, ctx->ctr);
        } else {
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(29);
                R(4) = R(30);
                R(5) = R(31);
                BL(0x800338F0u, hle_playerCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics);
            }
        }
    }
}

/* 0x80033910: calls dAudio::cvtSndObjctPos, SndObjctCmnEmy::startSound; a 32-byte frame */
static void eb2_33910(GM_CTX) {
    I2_FN(0x80033910u);
    R(4) = R(3);
    R(3) = R(1) + 8;
    R(4) = R(4) + 172;
    NV_R(31, gm_u32(D_AUDIO_G_P_SND_OBJ_EMY));
    BL(0x80033934u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(31);
    R(5) = R(1) + 8;
    R(4) = 510;
    R(6) = 0;
    BL(0x80033948u, hle_startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul);
}

/* 0x80033960: a leaf */
static void eb2_33960(GM_CTX) {

}

/* 0x80033970: calls usedForDeterminingStatePress_or_playerCollision, dEn_c::yoshiCollision; virtual
 * calls; a 32-byte frame */
static void eb2_33970(GM_CTX) {
    I2_FN(0x80033970u);
    R(6) = 2;
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x8003399Cu, hle_usedForDeterminingStatePress_or_playerCollision);
    if (CMPS(R(3), 1) == 0) {
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 728);
        ctx->ctr = R(12);
        ctx->lr = 0x800339C4u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 732);
        ctx->ctr = R(12);
        ctx->lr = 0x800339D8u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(0) = gm_u8(R(30) + 161);
        R(4) = GM_HA(D_8035366C);
        R(3) = R(29);
        R(0) = R(0) | 0x2u;
        gm_set_u8(R(30) + 161, R(0));
        R(4) = D_8035366C;
        R(12) = gm_u32(R(29) + 96);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        ctx->lr = 0x80033A00u; ppc_call_indirect(ctx, base, ctx->ctr);
    } else {
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(29);
            R(4) = R(30);
            R(5) = R(31);
            BL(0x80033A14u, hle_yoshiCollision__5dEn_cFP13ActivePhysicsP13ActivePhysics);
        }
    }
}

/* 0x80033A30: calls fn_80034060, Actor_GetVec3WithValuesAdded, dActorMng_c::createUpCoin,
 * dEnCombo_c::getDamageScore; virtual calls; a 80-byte frame */
static void eb2_33a30(GM_CTX) {
    I2_FN(0x80033A30u);
    LFS(0, F_0_B50C);
    NV_R(30, R(3));
    R(6) = gm_u32(R(5) + 4);
    LFS(1, R(6) + 232);
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    R(4) = (uint32_t)(int16_t)gm_u16(R(3) + 1864);
    R(0) = rotl32(R(0), 3) & 0x1u;
    R(5) = cntlzw(R(0));
    R(0) = R(4) - 1;
    gm_set_u16(R(3) + 1864, R(0));
    R(0) = (uint32_t)(int16_t)R(0);
    CR0(ctx, R(0));
    NV_R(31, rotl32(R(5), 27) & 0xFFu);
    if (!CR_BIT(ctx, 1)) {
        R(12) = gm_u32(R(6) + 96);
        R(3) = R(6);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        ctx->lr = 0x80033AD4u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(30) + 96);
        NV_R(29, gm_u8(R(3) + 0));
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 348);
        ctx->ctr = R(12);
        ctx->lr = 0x80033AECu; ppc_call_indirect(ctx, base, ctx->ctr);
        R(4) = R(30);
        R(3) = R(1) + 8;
        BL(0x80033AF8u, hle_Actor_GetVec3WithValuesAdded);
        R(3) = gm_u32(D_ACTOR_MNG_C_M_INSTANCE);
        R(5) = R(31);
        R(4) = R(1) + 8;
        R(6) = 3;
        R(7) = 0;
        BL(0x80033B10u, hle_createUpCoin__11dActorMng_cFRC7mVec3_cUcUcUc);
        R(5) = GM_HA(D_802EE678);
        { uint32_t ea_ = D_802EE678; R(12) = ld32(base, ea_); R(5) = ea_; }
        R(4) = GM_HA(D_8042C1B0);
        R(0) = rotl32(R(31), 2) & 0x3FCu;
        R(11) = gm_u32(R(5) + 4);
        R(4) = D_8042C1B0;
        R(10) = gm_u32(R(5) + 8);
        R(3) = R(30) + 1296;
        R(9) = gm_u32(R(5) + 12);
        R(8) = gm_u32(R(5) + 16);
        R(7) = gm_u32(R(5) + 20);
        R(6) = gm_u32(R(5) + 24);
        R(5) = gm_u32(R(5) + 28);
        gm_set_u32(R(1) + 32, R(12));
        LFS(3, R(4) + R(0));
        gm_set_u32(R(1) + 36, R(11));
        LFS(2, F_3_9);
        gm_set_u32(R(1) + 40, R(10));
        LFS(1, F_M4_C2D8);
        gm_set_u32(R(1) + 44, R(9));
        LFS(0, F_M0_24375);
        gm_set_u32(R(1) + 48, R(8));
        gm_set_u32(R(1) + 52, R(7));
        gm_set_u32(R(1) + 56, R(6));
        gm_set_u32(R(1) + 60, R(5));
        STFS(R(1) + 32, 3);
        STFS(R(1) + 36, 2);
        STFS(R(1) + 40, 1);
        STFS(R(1) + 44, 0);
        BL(0x80033B88u, hle_getDamageScore__10dEnCombo_cCFv);
        LFS(2, R(1) + 36);
        R(5) = 1;
        LFS(3, R(1) + 32);
        LFS(1, R(1) + 40);
        LFS(0, R(1) + 44);
        R(4) = gm_u32(R(1) + 48);
        R(0) = gm_u32(R(1) + 56);
        gm_set_u32(R(1) + 52, R(3));
        gm_set_u8(R(1) + 60, R(31));
        gm_set_u8(R(1) + 61, R(29));
        gm_set_u8(R(30) + 1074, R(5));
        STFS(R(30) + 1044, 3);
        STFS(R(30) + 1048, 2);
        STFS(R(30) + 1052, 1);
        STFS(R(30) + 1056, 0);
        gm_set_u32(R(30) + 1060, R(4));
        gm_set_u32(R(30) + 1064, R(3));
        gm_set_u32(R(30) + 1068, R(0));
        gm_set_u8(R(30) + 1072, R(31));
        gm_set_u8(R(30) + 1073, R(29));
    } else {
        R(7) = GM_HA(D_80304DEC);
        { uint32_t ea_ = D_80304DEC; R(6) = ld32(base, ea_); R(7) = ea_; }
        gm_set_u32(R(1) + 20, R(6));
        R(4) = R(1) + 20;
        R(5) = gm_u32(R(7) + 4);
        R(0) = gm_u32(R(7) + 8);
        gm_set_u32(R(1) + 24, R(5));
        gm_set_u32(R(1) + 28, R(0));
        BL(0x80033AA8u, hle_fn_80034060);
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 724);
        ctx->ctr = R(12);
        ctx->lr = 0x80033ABCu; ppc_call_indirect(ctx, base, ctx->ctr);
    }
    R(3) = 1;
}

/* 0x80033C00: calls dAudio::cvtSndObjctPos, SndObjctCmnEmy::startSound; a 32-byte frame */
static void eb2_33c00(GM_CTX) {
    I2_FN(0x80033C00u);
    R(4) = R(3);
    R(3) = R(1) + 8;
    R(4) = R(4) + 172;
    NV_R(31, gm_u32(D_AUDIO_G_P_SND_OBJ_EMY));
    BL(0x80033C24u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(31);
    R(5) = R(1) + 8;
    R(4) = 511;
    R(6) = 0;
    BL(0x80033C38u, hle_startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul);
}

/* 0x80033C50: calls dEnCombo_c::calcPlFumiCnt, dScoreMng_c::ScoreSet; virtual calls; a 32-byte
 * frame */
static void eb2_33c50(GM_CTX) {
    I2_FN(0x80033C50u);
    NV_R(29, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    LFS(0, R(31) + 172);
    STFS(R(3) + 1852, 0);
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 96);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    ctx->lr = 0x80033C8Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = gm_u8(R(3) + 0);
    R(3) = R(31);
    R(0) = (uint32_t)(int8_t)R(0);
    gm_set_u32(R(29) + 1860, R(0));
    R(12) = gm_u32(R(31) + 96);
    NV_R(30, gm_u32(D_SCORE_MNG_C_M_INSTANCE));
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    ctx->lr = 0x80033CB0u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = gm_u8(R(3) + 0);
    R(3) = R(31);
    NV_R(31, (uint32_t)(int8_t)R(0));
    BL(0x80033CC0u, hle_calcPlFumiCnt__10dEnCombo_cFP8dActor_c);
    LFS(1, F_0_CC88);
    R(5) = R(3);
    LFS(2, F_24_CC8C);
    R(3) = R(30);
    R(4) = R(29);
    R(6) = R(31);
    BL(0x80033CDCu, hle_ScoreSet__11dScoreMng_cFP8dActor_cUliff);
    R(12) = gm_u32(R(29) + 96);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 736);
    ctx->ctr = R(12);
    ctx->lr = 0x80033CF0u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(29) + 96);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 740);
    ctx->ctr = R(12);
    ctx->lr = 0x80033D04u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(29) + 96);
    R(4) = GM_HA(D_803536EC);
    R(3) = R(29);
    R(12) = gm_u32(R(12) + 212);
    R(4) = D_803536EC;
    ctx->ctr = R(12);
    ctx->lr = 0x80033D20u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = 1;
}

/* 0x80033D40: calls dAudio::cvtSndObjctPos, SndObjctCmnEmy::startSound; a 32-byte frame */
static void eb2_33d40(GM_CTX) {
    I2_FN(0x80033D40u);
    R(4) = R(3);
    R(3) = R(1) + 8;
    R(4) = R(4) + 172;
    NV_R(31, gm_u32(D_AUDIO_G_P_SND_OBJ_EMY));
    BL(0x80033D64u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(31);
    R(5) = R(1) + 8;
    R(4) = 510;
    R(6) = 0;
    BL(0x80033D78u, hle_startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul);
}

/* 0x80033D90: a leaf */
static void eb2_33d90(GM_CTX) {

}

/* 0x80033DA0: calls dEnCombo_c::calcPlFumiCnt, dScoreMng_c::ScoreSet; virtual calls; a 32-byte
 * frame */
static void eb2_33da0(GM_CTX) {
    I2_FN(0x80033DA0u);
    NV_R(28, R(3));
    NV_R(30, gm_u32(R(5) + 4));
    NV_R(29, gm_u32(D_SCORE_MNG_C_M_INSTANCE));
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    ctx->lr = 0x80033DDCu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = gm_u8(R(3) + 0);
    R(3) = R(30);
    NV_R(31, (uint32_t)(int8_t)R(0));
    BL(0x80033DECu, hle_calcPlFumiCnt__10dEnCombo_cFP8dActor_c);
    LFS(1, F_0_CC88);
    R(5) = R(3);
    LFS(2, F_24_CC8C);
    R(3) = R(29);
    R(4) = R(28);
    R(6) = R(31);
    BL(0x80033E08u, hle_ScoreSet__11dScoreMng_cFP8dActor_cUliff);
    R(12) = gm_u32(R(28) + 96);
    R(3) = R(28);
    R(4) = R(30);
    R(12) = gm_u32(R(12) + 588);
    ctx->ctr = R(12);
    ctx->lr = 0x80033E20u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(28) + 96);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 728);
    ctx->ctr = R(12);
    ctx->lr = 0x80033E34u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(28) + 96);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 732);
    ctx->ctr = R(12);
    ctx->lr = 0x80033E48u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(28) + 96);
    R(4) = GM_HA(D_8035366C);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 212);
    R(4) = D_8035366C;
    ctx->ctr = R(12);
    ctx->lr = 0x80033E64u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = 1;
}

/* 0x80033E90: virtual calls; a 16-byte frame */
static void eb2_33e90(GM_CTX) {
    I2_FN(0x80033E90u);
    R(5) = 0;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 96);
    R(4) = R(30);
    R(12) = gm_u32(R(12) + 1012);
    ctx->ctr = R(12);
    ctx->lr = 0x80033EC8u; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(4) = R(31);
        R(12) = gm_u32(R(12) + 708);
        ctx->ctr = R(12);
        ctx->lr = 0x80033EE8u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(3) = 1;
    }
}

/* 0x80033F10: calls fn_800954D0, dAudio::cvtSndObjctPos, SndObjctCmnEmy::startSound; a 96-byte
 * frame */
static void eb2_33f10(GM_CTX) {
    I2_FN(0x80033F10u);
    LFS(0, F_0_B50C);
    NV_R(31, R(3));
    LFS(2, R(3) + 172);
    LFS(1, R(3) + 184);
    FS(1, F(2) - F(1));
    cr_fcmp(ctx, 0, F(1), F(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    LFS(1, R(3) + 176);
    R(0) = rotl32(R(0), 3) & 0x1u;
    LFS(0, F_5500_B510);
    R(0) = cntlzw(R(0));
    STFS(R(1) + 16, 2);
    NV_R(29, rotl32(R(0), 27) & 0xFFu);
    R(4) = R(1) + 24;
    STFS(R(1) + 20, 1);
    STFS(R(1) + 24, 2);
    STFS(R(1) + 28, 1);
    STFS(R(1) + 32, 0);
    BL(0x80033F78u, hle_fn_800954D0);
    NV_R(30, gm_u32(D_AUDIO_G_P_SND_OBJ_EMY));
    R(3) = R(1) + 8;
    R(4) = R(31) + 172;
    BL(0x80033F88u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(30);
    R(5) = R(1) + 8;
    R(4) = 379;
    R(6) = 0;
    BL(0x80033F9Cu, hle_startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul);
    R(8) = GM_HA(D_802EE698);
    R(4) = GM_HA(D_8042C1B0);
    R(8) = D_802EE698;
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

/* 0x80034060: calls __ptmf_test, __ptmf_scall; a 16-byte frame */
static void eb2_34060(GM_CTX) {
    I2_FN(0x80034060u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(3) + 1868;
    BL(0x80034084u, __ptmf_test_802DCB90);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 2;
        gm_set_u32(R(30) + 1880, R(0));
        R(3) = R(30);
        R(12) = R(30) + 1868;
        BL(0x800340A0u, __ptmf_scall_802DCBFC);
        R(0) = R(0) | 0x0u;
    }
    R(5) = gm_u32(R(31) + 0);
    R(0) = 0;
    R(4) = gm_u32(R(31) + 4);
    R(3) = R(30);
    gm_set_u32(R(30) + 1872, R(4));
    R(12) = R(30) + 1868;
    gm_set_u32(R(30) + 1868, R(5));
    R(4) = gm_u32(R(31) + 8);
    gm_set_u32(R(30) + 1876, R(4));
    gm_set_u32(R(30) + 1880, R(0));
    BL(0x800340D0u, __ptmf_scall_802DCBFC);
    R(0) = R(0) | 0x0u;
}

/* 0x800340F0: calls __ptmf_scall; a 16-byte frame */
static void eb2_340f0(GM_CTX) {
    I2_FN(0x800340F0u);
    R(12) = R(3) + 1868;
    BL(0x80034104u, __ptmf_scall_802DCBFC);
    R(0) = R(0) | 0x0u;
}

/* 0x80034120: a leaf */
static void eb2_34120(GM_CTX) {
    LFS(0, F_0_B50C);
    STFS(R(3) + 1884, 0);
    STFS(R(3) + 1888, 0);
    STFS(R(3) + 1892, 0);
}

/* 0x80034140: calls nw4r::math::SinFIdx, fn_80034060; a 32-byte frame */
static void eb2_34140(GM_CTX) {
    I2_FN(0x80034140u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 1880);
    if (CMPS(R(0), 0) == 0) {
        LFS(0, F_0_B50C);
        R(5) = 0;
        R(4) = 2;
        R(0) = 1;
        STFS(R(3) + 1884, 0);
        STFS(R(3) + 1888, 0);
        STFS(R(3) + 1892, 0);
        gm_set_u16(R(3) + 1900, R(5));
        gm_set_u32(R(3) + 1896, R(4));
        gm_set_u32(R(3) + 1880, R(0));
    } else {
        if (CMPS(R(0), 1) == 0) {
            R(4) = (uint32_t)(int16_t)gm_u16(R(3) + 1900);
            R(5) = R(1) + 8;
            R(0) = R(4) + 8192;
            gm_set_u16(R(3) + 1900, R(0));
            R(3) = (uint32_t)(int16_t)R(0);
            R(0) = R(3) - 16384;
            gm_set_u16(R(1) + 8, R(0));
            { uint32_t ea_ = (R(5) + 0); psq_l(ctx, base, 1, ea_, 1, 3); }
            LFS(0, F_0_00390625_B514);
            FS(1, F(0) * F(1));
            BL(0x800341C4u, hle_SinFIdx__Q24nw4r4mathFf);
            LFS(0, F_1_B518);
            R(0) = gm_u32(R(31) + 1896);
            FS(1, F(0) + F(1));
            LFS(2, F_0_2);
            if (CMPS(R(0), 2) < 0) {
                LFS(0, F_0_5_B520);
                FS(2, F(2) * F(0));
            }
            FS(1, F(2) * F(1));
            LFS(0, F_0_5_B520);
            R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 1900);
            FS(0, F(0) * F(1));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            STFS(R(31) + 1884, 0);
            STFS(R(31) + 1888, 0);
            STFS(R(31) + 1892, 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(31) + 1896);
                { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
                CR0(ctx, R(0));
                gm_set_u32(R(31) + 1896, R(0));
                if (!CR_BIT(ctx, 1)) {
                    R(7) = GM_HA(D_80304DF8);
                    { uint32_t ea_ = D_80304DF8; R(6) = ld32(base, ea_); R(7) = ea_; }
                    gm_set_u32(R(1) + 12, R(6));
                    R(3) = R(31);
                    R(5) = gm_u32(R(7) + 4);
                    R(4) = R(1) + 12;
                    R(0) = gm_u32(R(7) + 8);
                    gm_set_u32(R(1) + 16, R(5));
                    gm_set_u32(R(1) + 20, R(0));
                    BL(0x80034240u, hle_fn_80034060);
                }
            }
        }
    }
}

/* 0x80034260: calls nw4r::g3d::ResFile::GetResAnmChr, m3d::anmChr_c::bind, m3d::mdl_c::bindAnim,
 * m3d::banm_c::setUpdateRate; a 48-byte frame */
static void eb2_34260(GM_CTX) {
    I2_FN(0x80034260u);
    ctx->f[31].u = ctx->f[1].u;
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x80034290u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 8, R(3));
    R(6) = R(31);
    R(3) = R(30) + 1412;
    R(4) = R(30) + 1348;
    R(5) = R(1) + 8;
    BL(0x800342A8u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    ctx->f[1].u = ctx->f[31].u;
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1412;
    BL(0x800342B8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, F_1_B518);
    R(3) = R(30) + 1412;
    BL(0x800342C4u, hle_setUpdateRate__Q23m3d6banm_cFf);
}

/* 0x800342F0: calls nw4r::g3d::ResFile::GetResAnmTexPat, m3d::anmTexPat_c::bindEntry,
 * m3d::anmTexPat_c::setFrameForEntry, m3d::anmTexPat_c::setUpdateRateForEntry; virtual calls; a
 * 32-byte frame */
static void eb2_342f0(GM_CTX) {
    I2_FN(0x800342F0u);
    NV_R(31, R(5));
    NV_R(30, R(3));
    R(3) = R(3) + 1344;
    BL(0x80034314u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(1) + 8, R(3));
    R(7) = R(31);
    R(3) = R(30) + 1472;
    R(4) = R(30) + 1348;
    R(5) = R(1) + 8;
    R(6) = 0;
    BL(0x80034330u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(30) + 1348);
    R(3) = R(30) + 1348;
    R(4) = R(30) + 1472;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ctx->lr = 0x80034348u; ppc_call_indirect(ctx, base, ctx->ctr);
    LFS(1, F_0_B50C);
    R(3) = R(30) + 1472;
    R(4) = 0;
    BL(0x80034358u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, F_1_B518);
    R(3) = R(30) + 1472;
    R(4) = 0;
    BL(0x80034368u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
}

/* 0x80034380: calls fn_80064A30; virtual calls; a 16-byte frame */
static void eb2_34380(GM_CTX) {
    I2_FN(0x80034380u);
    NV_R(31, R(3));
    LFS(3, R(3) + 172);
    LFS(2, R(3) + 208);
    LFS(1, R(4) + 172);
    LFS(0, R(4) + 208);
    FS(2, F(3) + F(2));
    FS(1, F(1) + F(0));
    BL(0x800343B0u, hle_fn_80064A30);
    gm_set_u8(R(31) + 840, R(3));
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(31) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    ctx->lr = 0x800343C8u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(3) + 0);
    R(4) = GM_HA(D_8035362C);
    R(4) = D_8035362C;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x800343E0u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 96);
        R(4) = GM_HA(D_803535EC);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_803535EC;
        ctx->ctr = R(12);
        ctx->lr = 0x8003440Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    }
    R(0) = gm_u8(R(31) + 840);
    R(4) = GM_HA(D_8042C1A4);
    R(4) = D_8042C1A4;
    R(3) = R(31);
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(0) = (uint32_t)(int16_t)gm_u16(R(4) + R(0));
    gm_set_u16(R(31) + 258, R(0));
    R(12) = gm_u32(R(31) + 96);
    R(12) = gm_u32(R(12) + 712);
    ctx->ctr = R(12);
    ctx->lr = 0x80034438u; ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x80034450: a leaf */
static void eb2_34450(GM_CTX) {

}

/* 0x80034460: virtual calls; a 16-byte frame */
static void eb2_34460(GM_CTX) {
    I2_FN(0x80034460u);
    LFS(1, F_0_2815_B524);
    R(3) = R(4);
    R(5) = 1;
    LFS(0, D_8042A310);
    R(6) = 2;
    R(12) = gm_u32(R(4) + 96);
    LFS(2, R(4) + 268);
    FS(1, F(1) + F(0));
    R(12) = gm_u32(R(12) + 1020);
    R(4) = 1;
    ctx->ctr = R(12);
    ctx->lr = 0x8003449Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = gm_u32(D_ENEMY_MNG_C_M_INSTANCE);
    R(0) = 1;
    gm_set_u32(R(3) + 312, R(0));
}

/* 0x800344C0: calls daPyMng_c::getPlayer; virtual calls; a 32-byte frame */
static void eb2_344c0(GM_CTX) {
    I2_FN(0x800344C0u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1860);
    BL(0x800344DCu, hle_getPlayer__9daPyMng_cFi);
    LFS(0, R(31) + 1852);
    R(4) = R(1) + 8;
    STFS(R(1) + 8, 0);
    LFS(0, R(31) + 1844);
    STFS(R(1) + 12, 0);
    LFS(0, R(31) + 1848);
    STFS(R(1) + 16, 0);
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 1032);
    ctx->ctr = R(12);
    ctx->lr = 0x80034508u; ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x80034520: virtual calls; a 16-byte frame */
static void eb2_34520(GM_CTX) {
    I2_FN(0x80034520u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    ctx->lr = 0x80034548u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(3) + 0);
    R(4) = GM_HA(D_8035362C);
    R(4) = D_8035362C;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ctx->lr = 0x80034560u; ppc_call_indirect(ctx, base, ctx->ctr);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 716);
        ctx->ctr = R(12);
        ctx->lr = 0x8003457Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    }
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 712);
    ctx->ctr = R(12);
    ctx->lr = 0x80034590u; ppc_call_indirect(ctx, base, ctx->ctr);
    LFS(1, F_0_B50C);
    LFS(2, F_M0_1875_B528);
    LFS(0, F_M4_B508);
    STFS(R(31) + 276, 2);
    STFS(R(31) + 244, 1);
    STFS(R(31) + 248, 0);
    STFS(R(31) + 252, 1);
}

/* 0x800345C0: a leaf */
static void eb2_345c0(GM_CTX) {

}

/* 0x800345D0: a leaf */
static void eb2_345d0(GM_CTX) {

}

/* 0x800345E0: calls HandleYSpeed, doSpriteMovement, SmoothRotation__FPsss, SomeStrangeModification,
 * DoStuffAndMarkDead; virtual calls; a 16-byte frame */
static void eb2_345e0(GM_CTX) {
    I2_FN(0x800345E0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    ctx->lr = 0x80034608u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(31) + 1472);
    R(3) = R(31) + 1472;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x8003461Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(31);
    BL(0x80034624u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x8003462Cu, hle_doSpriteMovement);
    R(0) = gm_u8(R(31) + 840);
    R(4) = GM_HA(D_8042C1A4);
    R(4) = D_8042C1A4;
    R(3) = R(31) + 258;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(5) = 512;
    R(4) = (uint32_t)(int16_t)gm_u16(R(4) + R(0));
    BL(0x8003464Cu, hle_SmoothRotation__FPsss);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 720);
    ctx->ctr = R(12);
    ctx->lr = 0x80034660u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(31);
    BL(0x80034668u, hle_SomeStrangeModification);
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, F_0_B50C);
        STFS(R(31) + 236, 0);
    }
    R(0) = gm_u8(R(31) + 840);
    R(3) = 21;
    R(4) = gm_u32(R(31) + 628);
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
    R(0) = R(4) &R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 184);
        R(4) = GM_HA(D_8035362C);
        STFS(R(31) + 172, 0);
        R(3) = R(31);
        R(4) = D_8035362C;
        R(12) = gm_u32(R(31) + 96);
        R(12) = gm_u32(R(12) + 212);
        ctx->ctr = R(12);
        ctx->lr = 0x800346B4u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        ctx->lr = 0x800346C8u; ppc_call_indirect(ctx, base, ctx->ctr);
    }
    LFS(1, F_1_B518);
    R(3) = R(31);
    R(4) = R(31) + 172;
    BL(0x800346D8u, hle_DoStuffAndMarkDead);
}

/* 0x800346F0: a leaf */
static void eb2_346f0(GM_CTX) {

}

/* 0x80034720: a leaf */
static void eb2_34720(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    LFS(0, F_0_B50C);
    R(0) = R(0) ^ 0x1u;
    STFS(R(3) + 232, 0);
    gm_set_u8(R(3) + 840, R(0));
}

/* 0x80034740: a leaf */
static void eb2_34740(GM_CTX) {

}

/* 0x80034750: calls HandleYSpeed, doSpriteMovement, SomeStrangeModification, DoStuffAndMarkDead,
 * SmoothRotation__FPsss; virtual calls; a 16-byte frame */
static void eb2_34750(GM_CTX) {
    I2_FN(0x80034750u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    ctx->lr = 0x80034778u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(31) + 1472);
    R(3) = R(31) + 1472;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x8003478Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(31);
    BL(0x80034794u, hle_HandleYSpeed);
    R(3) = R(31);
    BL(0x8003479Cu, hle_doSpriteMovement);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 720);
    ctx->ctr = R(12);
    ctx->lr = 0x800347B0u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(31);
    BL(0x800347B8u, hle_SomeStrangeModification);
    R(0) = R(3) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, F_0_B50C);
        STFS(R(31) + 236, 0);
    }
    R(0) = R(3) & 0x4u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(31) + 184);
        STFS(R(31) + 172, 0);
    }
    LFS(1, F_1_B518);
    R(3) = R(31);
    R(4) = R(31) + 172;
    BL(0x800347E8u, hle_DoStuffAndMarkDead);
    R(0) = gm_u8(R(31) + 840);
    R(4) = GM_HA(D_8042C1A4);
    R(4) = D_8042C1A4;
    R(3) = R(31) + 258;
    R(0) = rotl32(R(0), 1) & 0xFFFFFFFEu;
    R(5) = 512;
    R(4) = (uint32_t)(int16_t)gm_u16(R(4) + R(0));
    BL(0x80034808u, hle_SmoothRotation__FPsss);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 96);
        R(4) = GM_HA(D_803535EC);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = D_803535EC;
        ctx->ctr = R(12);
        ctx->lr = 0x8003482Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x80034840: calls fn_80034260, fn_800342F0; a 16-byte frame */
static void eb2_34840(GM_CTX) {
    I2_FN(0x80034840u);
    LFS(1, F_0_B50C);
    R(4) = STR_804278B8;
    R(5) = 1;
    NV_R(31, R(3));
    BL(0x80034864u, hle_fn_80034260);
    R(3) = R(31);
    R(4) = STR_804278B8;
    R(5) = 1;
    BL(0x80034874u, hle_fn_800342F0);
    LFS(0, F_0_B50C);
    R(3) = 0;
    R(0) = 1;
    STFS(R(31) + 232, 0);
    STFS(R(31) + 236, 0);
    STFS(R(31) + 240, 0);
    gm_set_u16(R(31) + 258, R(3));
    gm_set_u8(R(31) + 912, R(0));
}

/* 0x800348B0: a leaf */
static void eb2_348b0(GM_CTX) {

}

/* 0x800348C0: calls m3d::fanm_c::querySomething, dStageActor_c::Delete; virtual calls; a 16-byte
 * frame */
static void eb2_348c0(GM_CTX) {
    I2_FN(0x800348C0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    ctx->lr = 0x800348E8u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(31) + 1472);
    R(3) = R(31) + 1472;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x800348FCu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    ctx->lr = 0x80034910u; ppc_call_indirect(ctx, base, ctx->ctr);
    LFS(1, F_8_B52C);
    R(3) = R(31) + 1412;
    BL(0x8003491Cu, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 744);
        ctx->ctr = R(12);
        ctx->lr = 0x80034938u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(3) = R(31);
        R(4) = 1;
        BL(0x80034944u, hle_Delete__13dStageActor_cFUc);
    }
}

/* 0x80034960: a leaf */
static void eb2_34960(GM_CTX) {

}

/* 0x80034970: calls fn_80034260, fn_800342F0; a 16-byte frame */
static void eb2_34970(GM_CTX) {
    I2_FN(0x80034970u);
    LFS(1, F_0_B50C);
    R(4) = STR_804278B8;
    R(5) = 1;
    NV_R(31, R(3));
    BL(0x80034994u, hle_fn_80034260);
    R(3) = R(31);
    R(4) = STR_804278B8;
    R(5) = 1;
    BL(0x800349A4u, hle_fn_800342F0);
    LFS(0, F_0_B50C);
    R(3) = 0;
    R(0) = 1;
    STFS(R(31) + 232, 0);
    STFS(R(31) + 236, 0);
    STFS(R(31) + 240, 0);
    gm_set_u16(R(31) + 258, R(3));
    gm_set_u8(R(31) + 912, R(0));
}

/* 0x800349E0: a leaf */
static void eb2_349e0(GM_CTX) {

}

/* 0x800349F0: calls fn_800344C0, m3d::fanm_c::querySomething, dStageActor_c::Delete; virtual calls;
 * a 16-byte frame */
static void eb2_349f0(GM_CTX) {
    I2_FN(0x800349F0u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    ctx->lr = 0x80034A18u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(31) + 1472);
    R(3) = R(31) + 1472;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x80034A2Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    ctx->lr = 0x80034A40u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(31);
    BL(0x80034A48u, hle_fn_800344C0);
    LFS(1, F_8_B52C);
    R(3) = R(31) + 1412;
    BL(0x80034A54u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 744);
        ctx->ctr = R(12);
        ctx->lr = 0x80034A70u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(3) = R(31);
        R(4) = 1;
        BL(0x80034A7Cu, hle_Delete__13dStageActor_cFUc);
    }
}

/* 0x80034A90: calls fn_80034260, fn_800342F0; a 16-byte frame */
static void eb2_34a90(GM_CTX) {
    I2_FN(0x80034A90u);
    LFS(1, F_0_B50C);
    R(4) = STR_804278B8;
    R(5) = 1;
    NV_R(31, R(3));
    BL(0x80034AB4u, hle_fn_80034260);
    R(3) = R(31);
    R(4) = STR_804278B8;
    R(5) = 1;
    BL(0x80034AC4u, hle_fn_800342F0);
    LFS(0, F_0_B50C);
    R(3) = 0;
    R(0) = 1;
    STFS(R(31) + 232, 0);
    STFS(R(31) + 236, 0);
    STFS(R(31) + 240, 0);
    gm_set_u16(R(31) + 258, R(3));
    gm_set_u8(R(31) + 912, R(0));
}

/* 0x80034B00: a leaf */
static void eb2_34b00(GM_CTX) {

}

/* 0x80034B10: calls fn_800344C0, m3d::fanm_c::querySomething, dStageActor_c::Delete; virtual calls;
 * a 16-byte frame */
static void eb2_34b10(GM_CTX) {
    I2_FN(0x80034B10u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    ctx->lr = 0x80034B38u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(31) + 1472);
    R(3) = R(31) + 1472;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x80034B4Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(31) + 96);
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 152);
    ctx->ctr = R(12);
    ctx->lr = 0x80034B60u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(31);
    BL(0x80034B68u, hle_fn_800344C0);
    LFS(1, F_8_B52C);
    R(3) = R(31) + 1412;
    BL(0x80034B74u, hle_querySomething__Q23m3d6fanm_cFv);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 748);
        ctx->ctr = R(12);
        ctx->lr = 0x80034B90u; ppc_call_indirect(ctx, base, ctx->ctr);
        R(3) = R(31);
        R(4) = 1;
        BL(0x80034B9Cu, hle_Delete__13dStageActor_cFUc);
    }
}

/* 0x80034BB0: a leaf */
static void eb2_34bb0(GM_CTX) {

}

/* 0x80034BC0: calls fn_80034260, dEn_c::dieFall_Begin; a 16-byte frame */
static void eb2_34bc0(GM_CTX) {
    I2_FN(0x80034BC0u);
    LFS(1, F_0_B50C);
    R(4) = STR_804278C0;
    R(5) = 0;
    NV_R(31, R(3));
    BL(0x80034BE4u, hle_fn_80034260);
    R(3) = R(31);
    BL(0x80034BECu, hle_dieFall_Begin__5dEn_cFv);
}

/* 0x80034C00: a leaf */
static void eb2_34c00(GM_CTX) {

}

/* 0x80034C10: calls dEn_c::dieFall_Execute; virtual calls; a 16-byte frame */
static void eb2_34c10(GM_CTX) {
    I2_FN(0x80034C10u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 1348);
    R(12) = gm_u32(R(12) + 28);
    ctx->ctr = R(12);
    R(3) = R(3) + 1348;
    ctx->lr = 0x80034C38u; ppc_call_indirect(ctx, base, ctx->ctr);
    R(12) = gm_u32(R(31) + 1472);
    R(3) = R(31) + 1472;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    ctx->lr = 0x80034C4Cu; ppc_call_indirect(ctx, base, ctx->ctr);
    R(3) = R(31);
    BL(0x80034C54u, hle_dieFall_Execute__5dEn_cFv);
}

/* 0x80034C70: calls fn_800334F0, fn_80033650; a 16-byte frame */
static void eb2_34c70(GM_CTX) {
    I2_FN(0x80034C70u);
    NV_R(31, R(3));
    BL(0x80034C88u, hle_fn_800334F0);
    R(3) = R(31);
    BL(0x80034C90u, hle_fn_80033650);
}

/* 0x80034CB0: a leaf */
static void eb2_34cb0(GM_CTX) {

}

/* 0x80034CC0: calls Actor_GetVec3WithValuesAdded, dAudio::getRemotePlayer, dAudio::cvtSndObjctPos,
 * SndObjctCmnEmy::startSound; a 48-byte frame */
static void eb2_34cc0(GM_CTX) {
    I2_FN(0x80034CC0u);
    R(4) = R(3);
    R(3) = R(1) + 16;
    NV_R(30, R(5));
    BL(0x80034CE4u, hle_Actor_GetVec3WithValuesAdded);
    R(3) = R(30);
    BL(0x80034CECu, hle_getRemotePlayer__6dAudioFi);
    NV_R(30, gm_u32(D_AUDIO_G_P_SND_OBJ_EMY));
    NV_R(31, R(3));
    R(3) = R(1) + 8;
    R(4) = R(1) + 16;
    BL(0x80034D00u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(30);
    R(6) = R(31);
    R(5) = R(1) + 8;
    R(4) = 371;
    BL(0x80034D14u, hle_startSound__14SndObjctCmnEmyFUlRCQ34nw4r4math4VEC2Ul);
}

/* 0x80034D30: virtual calls */
static void eb2_34d30(GM_CTX) {
    R(12) = gm_u32(R(3) + 96);
    R(12) = gm_u32(R(12) + 280);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x80034D40: calls mEf::levelEffect_c::cleanup, EGG::Effect::__dt, m3d::anmTexPat_c::__dt,
 * m3d::fanm_c::__dt, m3d::mdl_c::__dt, dHeapAllocator_c::__dt, dEn_c::__dt,
 * _Z17FreeFromGameHeap1Pv; a 32-byte frame */
static void eb2_34d40(GM_CTX) {
    I2_FN(0x80034D40u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(31) = a_ + 0x5F0u; ctx->xer_ca = R(31) < a_; }
        CR0(ctx, R(31));
        if (!CR_BIT(ctx, 2)) {
            R(4) = GM_HA(M_EF_LEVEL_EFFECT_C_VT);
            R(3) = R(31);
            R(4) = M_EF_LEVEL_EFFECT_C_VT;
            gm_set_u32(R(31) + 0, R(4));
            BL(0x80034D84u, hle_cleanup__Q23mEf13levelEffect_cFv);
            if (CMPS(R(31), 0) != 0) {
                R(3) = R(31);
                R(4) = 0;
                BL(0x80034D98u, hle___dt__Q23EGG6EffectFv);
            }
        }
        R(3) = R(29) + 1472;
        R(4) = -1;
        BL(0x80034DA4u, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(29); R(3) = a_ + 0x584u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80034DB4u, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(29) + 1348;
        R(4) = -1;
        BL(0x80034DC0u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 1316;
        R(4) = -1;
        BL(0x80034DCCu, hle___dt__16dHeapAllocator_cFv);
        R(3) = R(29);
        R(4) = 0;
        BL(0x80034DD8u, hle___dt__5dEn_cFv);
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x80034DE8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80034E10: calls fn_800331E0, dStateBase_c::__ct, __register_global_object, fn_800331F0,
 * fn_80033200, fn_80033210, fn_80033220, fn_800353E0; a 256-byte frame */
static void eb2_34e10(GM_CTX) {
    I2_FN(0x80034E10u);
    NV_R(29, GM_HA(D_80304DA8));
    NV_R(28, GM_HA(D_803535E0));
    NV_R(29, D_80304DA8);
    R(5) = R(29) + 856;
    R(11) = gm_u32(R(29) + 856);
    R(4) = R(29) + 868;
    R(3) = R(29) + 880;
    R(10) = gm_u32(R(5) + 4);
    NV_R(28, D_803535E0);
    R(9) = gm_u32(R(5) + 8);
    NV_R(25, R(29) + 1072);
    R(8) = gm_u32(R(29) + 868);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 880);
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
    BL(0x80034E90u, hle_fn_800331E0);
    NV_R(26, R(3));
    R(4) = R(25);
    R(3) = R(28) + 12;
    BL(0x80034EA0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 12;
    NV_R(25, gm_u32(R(1) + 212));
    R(12) = gm_u32(R(1) + 216);
    NV_R(30, GM_HA(VT_DSTATEBASE_C_803052A8));
    R(11) = gm_u32(R(1) + 220);
    NV_R(30, VT_DSTATEBASE_C_803052A8);
    R(10) = gm_u32(R(1) + 200);
    NV_R(31, GM_HA(FN_80035380));
    R(9) = gm_u32(R(1) + 204);
    R(4) = FN_80035380;
    R(8) = gm_u32(R(1) + 208);
    R(5) = R(28) + 0;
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
    gm_set_u32(R(28) + 12, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80034F0Cu, __register_global_object_802DC780);
    R(5) = R(29) + 892;
    R(4) = R(29) + 904;
    R(3) = R(29) + 916;
    R(11) = gm_u32(R(29) + 892);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1104);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 904);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 916);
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
    BL(0x80034F68u, hle_fn_800331F0);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 76;
    BL(0x80034F78u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 76;
    NV_R(25, gm_u32(R(1) + 176));
    R(12) = gm_u32(R(1) + 180);
    R(4) = R(31) + 21376;
    R(11) = gm_u32(R(1) + 184);
    R(5) = R(28) + 64;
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
    gm_set_u32(R(28) + 76, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x80034FD8u, __register_global_object_802DC780);
    R(5) = R(29) + 928;
    R(4) = R(29) + 940;
    R(3) = R(29) + 952;
    R(11) = gm_u32(R(29) + 928);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1136);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 940);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 952);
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
    BL(0x80035034u, hle_fn_80033200);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 140;
    BL(0x80035044u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 140;
    NV_R(25, gm_u32(R(1) + 140));
    R(12) = gm_u32(R(1) + 144);
    R(4) = R(31) + 21376;
    R(11) = gm_u32(R(1) + 148);
    R(5) = R(28) + 128;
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
    gm_set_u32(R(28) + 140, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x800350A4u, __register_global_object_802DC780);
    R(5) = R(29) + 964;
    R(4) = R(29) + 976;
    R(3) = R(29) + 988;
    R(11) = gm_u32(R(29) + 964);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1172);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 976);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 988);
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
    BL(0x80035100u, hle_fn_80033210);
    NV_R(25, R(3));
    R(4) = R(27);
    R(3) = R(28) + 204;
    BL(0x80035110u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 204;
    NV_R(26, gm_u32(R(1) + 104));
    R(12) = gm_u32(R(1) + 108);
    R(4) = R(31) + 21376;
    R(11) = gm_u32(R(1) + 112);
    R(5) = R(28) + 192;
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
    gm_set_u32(R(28) + 204, R(30));
    gm_set_u32(R(3) + 48, R(25));
    BL(0x80035170u, __register_global_object_802DC780);
    R(5) = R(29) + 1000;
    R(4) = R(29) + 1012;
    R(3) = R(29) + 1024;
    R(11) = gm_u32(R(29) + 1000);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1208);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1012);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1024);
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
    BL(0x800351CCu, hle_fn_80033220);
    NV_R(26, R(3));
    R(4) = R(27);
    R(3) = R(28) + 268;
    BL(0x800351DCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 268;
    NV_R(27, gm_u32(R(1) + 68));
    R(12) = gm_u32(R(1) + 72);
    R(4) = R(31) + 21376;
    R(11) = gm_u32(R(1) + 76);
    R(5) = R(28) + 256;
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
    gm_set_u32(R(28) + 268, R(30));
    gm_set_u32(R(3) + 48, R(26));
    BL(0x8003523Cu, __register_global_object_802DC780);
    R(5) = R(29) + 1036;
    R(4) = R(29) + 1048;
    R(3) = R(29) + 1060;
    R(11) = gm_u32(R(29) + 1036);
    R(10) = gm_u32(R(5) + 4);
    NV_R(27, R(29) + 1244);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(29) + 1048);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(29) + 1060);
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
    BL(0x80035298u, fn_800353E0);
    NV_R(29, R(3));
    R(4) = R(27);
    R(3) = R(28) + 332;
    BL(0x800352A8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 332;
    NV_R(27, gm_u32(R(1) + 32));
    R(12) = gm_u32(R(1) + 36);
    R(4) = R(31) + 21376;
    R(11) = gm_u32(R(1) + 40);
    R(5) = R(28) + 320;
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
    gm_set_u32(R(28) + 332, R(30));
    gm_set_u32(R(3) + 48, R(29));
    BL(0x80035308u, __register_global_object_802DC780);
    R(11) = R(1) + 256;
}

/* ================================================================== entry points */
#define A(i) GM_ARG(i)
static void eb2_selftest(GM_CTX);
GM_HLE_INT (fn_800281C0, A(0), 1828) { eb2_281c0(GM_PASS); }
GM_HLE_INT (fn_800282A0, A(0), 4) { eb2_282a0(GM_PASS); }
GM_HLE_INT (fn_800282E0, A(0), 4) { eb2_282e0(GM_PASS); }
GM_HLE_INT (fn_80028370, A(0), 4) { eb2_28370(GM_PASS); }
GM_HLE_INT (fn_800283D0, A(0), 4) { eb2_283d0(GM_PASS); }
GM_HLE_INT (fn_80028490, A(0), 1704) { eb2_28490(GM_PASS); }
GM_HLE_INT (fn_800284B0, A(0), 1348) { eb2_284b0(GM_PASS); }
GM_HLE_INT (fn_800286F0, A(0), 244, 0x80429C58u, 4) { eb2_286f0(GM_PASS); }
GM_HLE_INT (fn_80028780, A(0), 4) { eb2_28780(GM_PASS); }
GM_HLE_INT (fn_80028930, A(0), 4) { eb2_28930(GM_PASS); }
GM_HLE_INT (fn_80028B60, A(0), 4) { eb2_28b60(GM_PASS); }
GM_HLE_INT (fn_80028D90, A(0), 4) { eb2_28d90(GM_PASS); }
GM_HLE_INT (fn_80028FC0, A(0), 1734) { eb2_28fc0(GM_PASS); }
GM_HLE_INT (fn_80029180, A(0), 1734) { eb2_29180(GM_PASS); }
GM_HLE_INT (fn_80029340, A(0), 1734) { eb2_29340(GM_PASS); }
GM_HLE_INT (fn_80029500, A(0), 4) { eb2_29500(GM_PASS); }
GM_HLE_INT (fn_800295A0, A(0), 4) { eb2_295a0(GM_PASS); }
GM_HLE_INT (fn_80029600, A(0), 4) { eb2_29600(GM_PASS); }
GM_HLE_INT (fn_80029670, A(0), 632) { eb2_29670(GM_PASS); }
GM_HLE_INT (fn_800296D0, A(0), 4) { eb2_296d0(GM_PASS); }
GM_HLE_INT (fn_80029710, A(0), 4) { eb2_29710(GM_PASS); }
GM_HLE_INT (fn_80029720, A(0), 4) { eb2_29720(GM_PASS); }
GM_HLE_INT (fn_800297B0, A(0), 4) { eb2_297b0(GM_PASS); }
GM_HLE_INT (fn_800297C0, A(0), 4) { eb2_297c0(GM_PASS); }
GM_HLE_INT (fn_800297D0, A(0), 4) { eb2_297d0(GM_PASS); }
GM_HLE_INT (fn_80029830, A(0), 1716) { eb2_29830(GM_PASS); }
GM_HLE_INT (fn_80029890, A(0), 4) { eb2_29890(GM_PASS); }
GM_HLE_INT (fn_800298A0, A(0), 1704) { eb2_298a0(GM_PASS); }
GM_HLE_INT (fn_80029940, A(0), 4) { eb2_29940(GM_PASS); }
GM_HLE_INT (fn_80029950, A(0), 4) { eb2_29950(GM_PASS); }
GM_HLE_INT (fn_80029990, A(0), 1880) { eb2_29990(GM_PASS); }
GM_HLE_INT (fn_80029A00, A(0), 4) { eb2_29a00(GM_PASS); }
GM_HLE_INT (fn_80029A10, A(0), 4) { eb2_29a10(GM_PASS); }
GM_HLE_INT (fn_80029A20, A(0), 1716) { eb2_29a20(GM_PASS); }
GM_HLE_INT (fn_80029B40, A(0), 1860) { eb2_29b40(GM_PASS); }
GM_HLE_INT (fn_80029C10, A(0), 4) { eb2_29c10(GM_PASS); }
GM_HLE_INT (fn_80029C20, A(0), 1872) { eb2_29c20(GM_PASS); }
GM_HLE_INT (fn_80029FD0, A(0), 4) { eb2_29fd0(GM_PASS); }
GM_HLE_INT (fn_80029FE0, A(0), 4) { eb2_29fe0(GM_PASS); }
GM_HLE_INT (fn_80029FF0, A(0), 1704) { eb2_29ff0(GM_PASS); }
GM_HLE_INT (fn_8002A020, A(0), 4) { eb2_2a020(GM_PASS); }
GM_HLE_INT (fn_8002A030, A(0), 1716) { eb2_2a030(GM_PASS); }
GM_HLE_INT (fn_8002A140, A(0), 4) { eb2_2a140(GM_PASS); }
GM_HLE_INT (fn_8002A150, A(0), 4) { eb2_2a150(GM_PASS); }
GM_HLE_INT (fn_8002A160, A(0), 4) { eb2_2a160(GM_PASS); }
GM_HLE_INT (fn_8002A170, A(0), 4) { eb2_2a170(GM_PASS); }
GM_HLE_INT (fn_8002A180, A(0), 4) { eb2_2a180(GM_PASS); }
GM_HLE_INT (fn_8002A1B0, A(0), 4) { eb2_2a1b0(GM_PASS); }
GM_HLE_INT (fn_8002A1C0, A(0), 4) { eb2_2a1c0(GM_PASS); }
GM_HLE_INT (fn_8002A1D0, A(0), 4) { eb2_2a1d0(GM_PASS); }
GM_HLE_INT (fn_8002A1E0, A(0), 4) { eb2_2a1e0(GM_PASS); }
GM_HLE_INT (fn_8002A220, A(0), 4) { eb2_selftest(GM_PASS); eb2_2a220(GM_PASS); }
GM_HLE_INT (fn_8002A230, A(0), 4) { eb2_2a230(GM_PASS); }
GM_HLE_INT (fn_8002A800, A(0), 4) { eb2_2a800(GM_PASS); }
GM_HLE_INT (fn_8002A810, A(0), 4) { eb2_2a810(GM_PASS); }
GM_HLE_INT (fn_8002A820, A(0), 4) { eb2_2a820(GM_PASS); }
GM_HLE_INT (fn_8002A830, A(0), 4) { eb2_2a830(GM_PASS); }
GM_HLE_INT (fn_8002A840, A(0), 4) { eb2_2a840(GM_PASS); }
GM_HLE_INT (fn_8002A850, A(0), 4) { eb2_2a850(GM_PASS); }
GM_HLE_INT (fn_8002AB40, A(0), 4) { eb2_2ab40(GM_PASS); }
GM_HLE_INT (fn_8002ABA0, A(0), 4) { eb2_2aba0(GM_PASS); }
GM_HLE_INT (FindRotationController, A(0), 4) { eb2_FindRotationController(GM_PASS); }
GM_HLE_INT (fn_8002AC40, A(0), 1484) { eb2_2ac40(GM_PASS); }
GM_HLE_INT (fn_8002AC90, A(0), 262) { eb2_2ac90(GM_PASS); }
GM_HLE_INT (fn_8002AD70, A(0), 4) { eb2_2ad70(GM_PASS); }
GM_HLE_INT (fn_8002ADD0, A(0), 4) { eb2_2add0(GM_PASS); }
GM_HLE_INT (fn_8002AE50, A(0), 1500) { eb2_2ae50(GM_PASS); }
GM_HLE_INT (fn_8002AFA0, A(0), 4) { eb2_2afa0(GM_PASS); }
GM_HLE_INT (fn_8002AFB0, A(0), 4) { eb2_2afb0(GM_PASS); }
GM_HLE_INT (fn_8002AFC0, A(0), 4) { eb2_2afc0(GM_PASS); }
GM_HLE_INT (fn_8002AFD0, A(0), 4) { eb2_2afd0(GM_PASS); }
GM_HLE_INT (fn_8002B030, A(0), 4) { eb2_2b030(GM_PASS); }
GM_HLE_INT (fn_8002B040, A(0), 4) { eb2_2b040(GM_PASS); }
GM_HLE_INT (fn_8002B0E0, A(0), 4) { eb2_2b0e0(GM_PASS); }
GM_HLE_INT (fn_8002B110, A(0), 4) { eb2_2b110(GM_PASS); }
GM_HLE_INT (fn_8002B180, A(0), 4) { eb2_2b180(GM_PASS); }
GM_HLE_INT (fn_8002B260, A(0), 162) { eb2_2b260(GM_PASS); }
GM_HLE_INT (fn_8002B360, A(0), 4) { eb2_2b360(GM_PASS); }
GM_HLE_INT (fn_8002B370, A(0), 4) { eb2_2b370(GM_PASS); }
GM_HLE_INT (fn_8002B3C0, A(0), 4) { eb2_2b3c0(GM_PASS); }
GM_HLE_INT (fn_8002B460, A(0), 4) { eb2_2b460(GM_PASS); }
GM_HLE_INT (fn_8002B470, A(0), 4) { eb2_2b470(GM_PASS); }
GM_HLE_INT (fn_8002B480, A(0), 4) { eb2_2b480(GM_PASS); }
GM_HLE_INT (fn_8002B490, A(0), 4) { eb2_2b490(GM_PASS); }
GM_HLE_INT (fn_8002B4E0, A(0), 4) { eb2_2b4e0(GM_PASS); }
GM_HLE_INT (fn_8002B4F0, A(0), 4) { eb2_2b4f0(GM_PASS); }
GM_HLE_INT (fn_8002B500, A(0), 1492) { eb2_2b500(GM_PASS); }
GM_HLE_INT (fn_8002B510, A(0), 1492) { eb2_2b510(GM_PASS); }
GM_HLE_INT (fn_8002B590, A(0), 4) { eb2_2b590(GM_PASS); }
GM_HLE_INT (fn_8002B640, A(0), 4) { eb2_2b640(GM_PASS); }
GM_HLE_INT (fn_8002B650, A(0), 4) { eb2_2b650(GM_PASS); }
GM_HLE_INT (fn_8002B660, A(0), 4) { eb2_2b660(GM_PASS); }
GM_HLE_INT (fn_8002B670, A(0), 4) { eb2_2b670(GM_PASS); }
GM_HLE_INT (fn_8002B680, A(0), 4) { eb2_2b680(GM_PASS); }
GM_HLE_INT (fn_8002B690, A(0), 4) { eb2_2b690(GM_PASS); }
GM_HLE_INT (fn_8002B720, A(0), 4) { eb2_2b720(GM_PASS); }
GM_HLE_INT (fn_8002B730, A(0), 4) { eb2_2b730(GM_PASS); }
GM_HLE_INT (fn_8002B740, A(0), 1496) { eb2_2b740(GM_PASS); }
GM_HLE_INT (fn_8002B760, A(0), 4) { eb2_2b760(GM_PASS); }
GM_HLE_INT (fn_8002B770, A(0), 4) { eb2_2b770(GM_PASS); }
GM_HLE_INT (fn_8002B780, A(0), 4) { eb2_2b780(GM_PASS); }
GM_HLE_INT (fn_8002B810, A(0), 4) { eb2_2b810(GM_PASS); }
GM_HLE_INT (fn_8002B820, A(0), 4) { eb2_2b820(GM_PASS); }
GM_HLE_INT (fn_8002B830, A(0), 4) { eb2_2b830(GM_PASS); }
GM_HLE_INT (fn_8002B8C0, A(0), 4) { eb2_2b8c0(GM_PASS); }
GM_HLE_INT (fn_8002BE40, A(0), 1704) { eb2_2be40(GM_PASS); }
GM_HLE_INT (fn_8002BE60, A(0), 4) { eb2_2be60(GM_PASS); }
GM_HLE_INT (fn_8002BEF0, A(0), 4) { eb2_2bef0(GM_PASS); }
GM_HLE_INT (fn_8002BF50, A(0), 4) { eb2_2bf50(GM_PASS); }
GM_HLE_INT (fn_8002BF60, A(0), 244, 0x80429C60u, 4) { eb2_2bf60(GM_PASS); }
GM_HLE_INT (fn_8002BFF0, A(0), 1716) { eb2_2bff0(GM_PASS); }
GM_HLE_INT (fn_8002C060, A(0), 4) { eb2_2c060(GM_PASS); }
GM_HLE_INT (fn_8002C070, A(0), 1704) { eb2_2c070(GM_PASS); }
GM_HLE_INT (fn_8002C110, A(0), 4) { eb2_2c110(GM_PASS); }
GM_HLE_INT (fn_8002C120, A(0), 1704) { eb2_2c120(GM_PASS); }
GM_HLE_INT (fn_8002C140, A(0), 4) { eb2_2c140(GM_PASS); }
GM_HLE_INT (fn_8002C150, A(0), 1716) { eb2_2c150(GM_PASS); }
GM_HLE_INT (fn_8002C200, A(0), 1704) { eb2_2c200(GM_PASS); }
GM_HLE_INT (fn_8002C220, A(0), 4) { eb2_2c220(GM_PASS); }
GM_HLE_INT (fn_8002C230, A(0), 1716) { eb2_2c230(GM_PASS); }
GM_HLE_INT (fn_8002C2A0, A(0), 1704) { eb2_2c2a0(GM_PASS); }
GM_HLE_INT (fn_8002C2B0, A(0), 4) { eb2_2c2b0(GM_PASS); }
GM_HLE_INT (fn_8002C2C0, A(0), 1716) { eb2_2c2c0(GM_PASS); }
GM_HLE_INT (fn_8002C370, A(0), 4) { eb2_2c370(GM_PASS); }
GM_HLE_INT (fn_8002C410, A(0), 4) { eb2_2c410(GM_PASS); }
GM_HLE_INT (fn_8002C850, A(0), 4) { eb2_2c850(GM_PASS); }
GM_HLE_INT (fn_8002C860, A(0), 4) { eb2_2c860(GM_PASS); }
GM_HLE_INT (fn_8002C870, A(0), 4) { eb2_2c870(GM_PASS); }
GM_HLE_INT (fn_8002C880, A(0), 4) { eb2_2c880(GM_PASS); }
GM_HLE_INT (fn_8002CB70, A(0), 4) { eb2_2cb70(GM_PASS); }
GM_HLE_INT (fn_8002CB80, A(0), 4) { eb2_2cb80(GM_PASS); }
GM_HLE_INT (fn_8002CB90, A(0), 4) { eb2_2cb90(GM_PASS); }
GM_HLE_INT (fn_8002CBA0, A(0), 4) { eb2_2cba0(GM_PASS); }
GM_HLE_INT (fn_8002CBB0, A(0), 4) { eb2_2cbb0(GM_PASS); }
GM_HLE_INT (fn_8002CBC0, A(0), 4) { eb2_2cbc0(GM_PASS); }
GM_HLE_INT (fn_8002CBD0, A(0), 1748) { eb2_2cbd0(GM_PASS); }
GM_HLE_INT (fn_8002CD00, A(0), 4) { eb2_2cd00(GM_PASS); }
GM_HLE_INT (fn_8002CD10, A(0), 4) { eb2_2cd10(GM_PASS); }
GM_HLE_INT (fn_8002CD70, A(0), 1348) { eb2_2cd70(GM_PASS); }
GM_HLE_INT (fn_8002CE30, A(0), 4) { eb2_2ce30(GM_PASS); }
GM_HLE_INT (fn_8002CF80, A(0), 4) { eb2_2cf80(GM_PASS); }
GM_HLE_INT (fn_8002CFD0, A(0), 4) { eb2_2cfd0(GM_PASS); }
GM_HLE_INT (fn_8002D050, A(0), 4) { eb2_2d050(GM_PASS); }
GM_HLE_INT (fn_8002D080, A(0), 4) { eb2_2d080(GM_PASS); }
GM_HLE_INT (fn_8002D090, A(0), 4) { eb2_2d090(GM_PASS); }
GM_HLE_INT (fn_8002D0C0, A(0), 4) { eb2_2d0c0(GM_PASS); }
GM_HLE_INT (fn_8002D260, A(0), 1512) { eb2_2d260(GM_PASS); }
GM_HLE_INT (fn_8002D340, A(0), 4) { eb2_2d340(GM_PASS); }
GM_HLE_INT (fn_8002D420, A(0), 4) { eb2_2d420(GM_PASS); }
GM_HLE_INT (fn_8002D480, A(0), 4) { eb2_2d480(GM_PASS); }
GM_HLE_INT (fn_8002D5E0, A(0), 4) { eb2_2d5e0(GM_PASS); }
GM_HLE_INT (fn_8002D730, A(0), 4) { eb2_2d730(GM_PASS); }
GM_HLE_INT (fn_8002D840, A(0), 4) { eb2_2d840(GM_PASS); }
GM_HLE_INT (getStarCount__10daPlBase_cCFv, A(0), 4) { eb2_daPlBase_c_getStarCount(GM_PASS); }
GM_HLE_INT (fn_8002D980, A(0), 4) { eb2_2d980(GM_PASS); }
GM_HLE_INT (fn_8002DAA0, A(0), 4) { eb2_2daa0(GM_PASS); }
GM_HLE_INT (fn_8002DAB0, A(0), 4) { eb2_2dab0(GM_PASS); }
GM_HLE_INT (fn_8002DB10, A(0), 1712) { eb2_2db10(GM_PASS); }
GM_HLE_INT (fn_8002DBE0, A(0), 1734) { eb2_2dbe0(GM_PASS); }
GM_HLE_INT (fn_8002DCB0, A(0), 4, 0x80429C68u, 4) { eb2_2dcb0(GM_PASS); }
GM_HLE_INT (fn_8002DE80, A(0), 1712) { eb2_2de80(GM_PASS); }
GM_HLE_INT (fn_8002DF30, A(0), 1712) { eb2_2df30(GM_PASS); }
GM_HLE_INT (fn_8002E020, A(0), 1712) { eb2_2e020(GM_PASS); }
GM_HLE_INT (fn_8002E1F0, A(0), 4) { eb2_2e1f0(GM_PASS); }
GM_HLE_INT (fn_8002E250, A(0), 632) { eb2_2e250(GM_PASS); }
GM_HLE_INT (fn_8002E2B0, A(0), 4) { eb2_2e2b0(GM_PASS); }
GM_HLE_INT (fn_8002E2C0, A(0), 4) { eb2_2e2c0(GM_PASS); }
GM_HLE_INT (fn_8002E2D0, A(0), 4) { eb2_2e2d0(GM_PASS); }
GM_HLE_INT (fn_8002E330, A(0), 1114) { eb2_2e330(GM_PASS); }
GM_HLE_INT (fn_8002E430, A(0), 4) { eb2_2e430(GM_PASS); }
GM_HLE_INT (fn_8002E440, A(0), 1750) { eb2_2e440(GM_PASS); }
GM_HLE_INT (fn_8002E500, A(0), 4) { eb2_2e500(GM_PASS); }
GM_HLE_INT (fn_8002E510, A(0), 4) { eb2_2e510(GM_PASS); }
GM_HLE_INT (fn_8002E520, A(0), 4) { eb2_2e520(GM_PASS); }
GM_HLE_INT (fn_8002E530, A(0), 4) { eb2_2e530(GM_PASS); }
GM_HLE_INT (fn_8002E540, A(0), 4) { eb2_2e540(GM_PASS); }
GM_HLE_INT (fn_8002E550, A(0), 4) { eb2_2e550(GM_PASS); }
GM_HLE_INT (fn_8002E560, A(0), 4) { eb2_2e560(GM_PASS); }
GM_HLE_INT (fn_8002E570, A(0), 4) { eb2_2e570(GM_PASS); }
GM_HLE_INT (fn_8002E580, A(0), 4) { eb2_2e580(GM_PASS); }
GM_HLE_INT (fn_8002E590, A(0), 4) { eb2_2e590(GM_PASS); }
GM_HLE_INT (fn_8002E5A0, A(0), 4) { eb2_2e5a0(GM_PASS); }
GM_HLE_INT (fn_8002E5B0, A(0), 4) { eb2_2e5b0(GM_PASS); }
GM_HLE_INT (fn_8002E5C0, A(0), 4) { eb2_2e5c0(GM_PASS); }
GM_HLE_INT (fn_8002E660, A(0), 4) { eb2_2e660(GM_PASS); }
GM_HLE_INT (fn_8002EF50, A(0), 4) { eb2_2ef50(GM_PASS); }
GM_HLE_INT (fn_8002EF60, A(0), 4) { eb2_2ef60(GM_PASS); }
GM_HLE_INT (fn_8002EF70, A(0), 4) { eb2_2ef70(GM_PASS); }
GM_HLE_INT (fn_8002EF80, A(0), 1900) { eb2_2ef80(GM_PASS); }
GM_HLE_INT (fn_8002F0D0, A(0), 4) { eb2_2f0d0(GM_PASS); }
GM_HLE_INT (fn_8002F0E0, A(0), 1348) { eb2_2f0e0(GM_PASS); }
GM_HLE_INT (fn_8002F250, A(0), 4) { eb2_2f250(GM_PASS); }
GM_HLE_INT (fn_8002F2F0, A(0), 4) { eb2_2f2f0(GM_PASS); }
GM_HLE_INT (fn_8002F350, A(0), 4) { eb2_2f350(GM_PASS); }
GM_HLE_INT (fn_8002F380, A(0), 4) { eb2_2f380(GM_PASS); }
GM_HLE_INT (fn_8002F390, A(0), 4) { eb2_2f390(GM_PASS); }
GM_HLE_INT (fn_8002F3E0, A(0), 4) { eb2_2f3e0(GM_PASS); }
GM_HLE_INT (fn_8002F3F0, A(0), 4) { eb2_2f3f0(GM_PASS); }
GM_HLE_INT (fn_8002F540, A(0), 1720) { eb2_2f540(GM_PASS); }
GM_HLE_INT (fn_8002F5F0, A(0), 878) { eb2_2f5f0(GM_PASS); }
GM_HLE_INT (fn_8002F640, A(0), 262) { eb2_2f640(GM_PASS); }
GM_HLE_INT (fn_8002F6E0, A(0), 4) { eb2_2f6e0(GM_PASS); }
GM_HLE_INT (fn_8002F6F0, A(0), 4) { eb2_2f6f0(GM_PASS); }
GM_HLE_INT (fn_8002F730, A(0), 4) { eb2_2f730(GM_PASS); }
GM_HLE_INT (fn_8002F870, A(0), 4) { eb2_2f870(GM_PASS); }
GM_HLE_INT (fn_8002F910, A(0), 4) { eb2_2f910(GM_PASS); }
GM_HLE_INT (fn_8002F970, A(0), 4) { eb2_2f970(GM_PASS); }
GM_HLE_INT (fn_8002FA50, A(0), 4) { eb2_2fa50(GM_PASS); }
GM_HLE_INT (fn_8002FBA0, A(0), 4) { eb2_2fba0(GM_PASS); }
GM_HLE_INT (fn_8002FBE0, A(0), 4) { eb2_2fbe0(GM_PASS); }
GM_HLE_INT (fn_8002FD50, A(0), 4) { eb2_2fd50(GM_PASS); }
GM_HLE_INT (fn_8002FE60, A(0), 4) { eb2_2fe60(GM_PASS); }
GM_HLE_INT (fn_8002FF80, A(0), 1903) { eb2_2ff80(GM_PASS); }
GM_HLE_INT (fn_80030000, A(0), 4) { eb2_30000(GM_PASS); }
GM_HLE_INT (fn_80030010, A(0), 4) { eb2_30010(GM_PASS); }
GM_HLE_INT (fn_80030140, A(0), 4) { eb2_30140(GM_PASS); }
GM_HLE_INT (fn_800301B0, A(0), 841) { eb2_301b0(GM_PASS); }
GM_HLE_INT (fn_80030230, A(0), 1075) { eb2_30230(GM_PASS); }
GM_HLE_INT (fn_80030310, A(0), 1075) { eb2_30310(GM_PASS); }
GM_HLE_INT (fn_80030440, A(0), 868) { eb2_30440(GM_PASS); }
GM_HLE_INT (fn_80030500, A(0), 4) { eb2_30500(GM_PASS); }
GM_HLE_INT (fn_80030540, A(0), 4) { eb2_30540(GM_PASS); }
GM_HLE_INT (fn_80030590, A(0), 4) { eb2_30590(GM_PASS); }
GM_HLE_INT (fn_800305A0, A(0), 868) { eb2_305a0(GM_PASS); }
GM_HLE_INT (fn_80030680, A(0), 1114) { eb2_30680(GM_PASS); }
GM_HLE_INT (fn_800307A0, A(0), 4) { eb2_307a0(GM_PASS); }
GM_HLE_INT (fn_800307B0, A(0), 260) { eb2_307b0(GM_PASS); }
GM_HLE_INT (fn_80030870, A(0), 4) { eb2_30870(GM_PASS); }
GM_HLE_INT (fn_80030880, A(0), 4) { eb2_30880(GM_PASS); }
GM_HLE_INT (fn_80030890, A(0), 4) { eb2_30890(GM_PASS); }
GM_HLE_INT (fn_800308A0, A(0), 4) { eb2_308a0(GM_PASS); }
GM_HLE_INT (fn_800308B0, A(0), 4) { eb2_308b0(GM_PASS); }
GM_HLE_INT (fn_800308C0, A(0), 4) { eb2_308c0(GM_PASS); }
GM_HLE_INT (fn_800308D0, A(0), 4) { eb2_308d0(GM_PASS); }
GM_HLE_INT (fn_80030910, A(0), 4) { eb2_30910(GM_PASS); }
GM_HLE_INT (fn_80030950, A(0), 4) { eb2_30950(GM_PASS); }
GM_HLE_INT (fn_800309B0, A(0), 4) { eb2_309b0(GM_PASS); }
GM_HLE_INT (fn_800309C0, A(0), 4) { eb2_309c0(GM_PASS); }
GM_HLE_INT (fn_800309D0, A(0), 4) { eb2_309d0(GM_PASS); }
GM_HLE_INT (fn_800309E0, A(0), 4) { eb2_309e0(GM_PASS); }
GM_HLE_INT (fn_800309F0, A(0), 4) { eb2_309f0(GM_PASS); }
GM_HLE_INT (fn_80030A00, A(0), 4) { eb2_30a00(GM_PASS); }
GM_HLE_INT (fn_80030AB0, A(0), 4) { eb2_30ab0(GM_PASS); }
GM_HLE_INT (fn_80030EF0, A(0), 4) { eb2_30ef0(GM_PASS); }
GM_HLE_INT (fn_800311E0, A(0), 4) { eb2_311e0(GM_PASS); }
GM_HLE_INT (fn_800311F0, A(0), 4) { eb2_311f0(GM_PASS); }
GM_HLE_INT (fn_80031200, A(0), 4) { eb2_31200(GM_PASS); }
GM_HLE_INT (fn_80031210, A(0), 2138) { eb2_31210(GM_PASS); }
GM_HLE_INT (fn_800312D0, A(0), 4) { eb2_312d0(GM_PASS); }
GM_HLE_INT (fn_800312E0, A(0), 4) { eb2_312e0(GM_PASS); }
GM_HLE_INT (fn_80031360, A(0), 4) { eb2_31360(GM_PASS); }
GM_HLE_INT (fn_80031370, A(0), 1472) { eb2_31370(GM_PASS); }
GM_HLE_INT (fn_80031460, A(0), 4) { eb2_31460(GM_PASS); }
GM_HLE_INT (fn_80031470, A(0), 4) { eb2_31470(GM_PASS); }
GM_HLE_INT (fn_800315A0, A(0), 4) { eb2_315a0(GM_PASS); }
GM_HLE_INT (fn_800315B0, A(0), 4) { eb2_315b0(GM_PASS); }
GM_HLE_INT (fn_800315E0, A(0), 4) { eb2_315e0(GM_PASS); }
GM_HLE_INT (fn_800315F0, A(0), 4) { eb2_315f0(GM_PASS); }
GM_HLE_INT (fn_80031730, A(0), 4) { eb2_31730(GM_PASS); }
GM_HLE_INT (fn_80031780, A(0), 4) { eb2_31780(GM_PASS); }
GM_HLE_INT (fn_80031790, A(0), 4) { eb2_31790(GM_PASS); }
GM_HLE_INT (fn_80031870, A(0), 4) { eb2_31870(GM_PASS); }
GM_HLE_INT (fn_80031880, A(0), 4) { eb2_31880(GM_PASS); }
GM_HLE_INT (fn_80031890, A(0), 4) { eb2_31890(GM_PASS); }
GM_HLE_INT (fn_80031940, A(0), 4) { eb2_31940(GM_PASS); }
GM_HLE_INT (fn_80031950, A(0), 4) { eb2_31950(GM_PASS); }
GM_HLE_INT (fn_80031990, A(0), 4) { eb2_31990(GM_PASS); }
GM_HLE_INT (fn_800319A0, A(0), 4) { eb2_319a0(GM_PASS); }
GM_HLE_INT (fn_80031A30, A(0), 4) { eb2_31a30(GM_PASS); }
GM_HLE_INT (fn_80031AB0, A(0), 4) { eb2_31ab0(GM_PASS); }
GM_HLE_INT (fn_80031B30, A(0), 184) { eb2_31b30(GM_PASS); }
GM_HLE_INT (fn_80031B70, A(0), 1075) { eb2_31b70(GM_PASS); }
GM_HLE_INT (fn_80031CC0, A(0), 488) { eb2_31cc0(GM_PASS); }
GM_HLE_INT (fn_80031DF0, A(0), 4) { eb2_31df0(GM_PASS); }
GM_HLE_INT (fn_80031EC0, A(0), 841) { eb2_31ec0(GM_PASS); }
GM_HLE_INT (fn_80031F90, A(0), 4) { eb2_31f90(GM_PASS); }
GM_HLE_INT (fn_80031FA0, A(0), 4) { eb2_31fa0(GM_PASS); }
GM_HLE_INT (fn_80032080, A(0), 4) { eb2_32080(GM_PASS); }
GM_HLE_INT (fn_800320C0, A(0), 280) { eb2_320c0(GM_PASS); }
GM_HLE_INT (fn_80032160, A(0), 4) { eb2_32160(GM_PASS); }
GM_HLE_INT (fn_80032170, A(0), 1104) { eb2_32170(GM_PASS); }
GM_HLE_INT (fn_80032300, A(0), 4) { eb2_32300(GM_PASS); }
GM_HLE_INT (fn_80032350, A(0), 4) { eb2_32350(GM_PASS); }
GM_HLE_INT (fn_80032360, A(0), 4) { eb2_32360(GM_PASS); }
GM_HLE_INT (fn_80032370, A(0), 841) { eb2_32370(GM_PASS); }
GM_HLE_INT (fn_800323E0, A(0), 4) { eb2_323e0(GM_PASS); }
GM_HLE_INT (fn_800323F0, A(0), 240) { eb2_323f0(GM_PASS); }
GM_HLE_INT (fn_80032570, A(0), 240) { eb2_32570(GM_PASS); }
GM_HLE_INT (fn_800325B0, A(0), 4) { eb2_325b0(GM_PASS); }
GM_HLE_INT (fn_800325C0, A(0), 841) { eb2_325c0(GM_PASS); }
GM_HLE_INT (fn_800326F0, A(0), 1282) { eb2_326f0(GM_PASS); }
GM_HLE_INT (fn_80032780, A(0), 4) { eb2_32780(GM_PASS); }
GM_HLE_INT (fn_80032790, A(0), 4) { eb2_32790(GM_PASS); }
GM_HLE_INT (fn_800327F0, A(0), 4) { eb2_327f0(GM_PASS); }
GM_HLE_INT (fn_80032800, A(0), 4) { eb2_32800(GM_PASS); }
GM_HLE_INT (fn_80032810, A(0), 1524) { eb2_32810(GM_PASS); }
GM_HLE_INT (fn_80032860, A(0), 1528) { eb2_32860(GM_PASS); }
GM_HLE_INT (fn_800328C0, A(0), 4) { eb2_328c0(GM_PASS); }
GM_HLE_INT (fn_80032930, A(0), 4) { eb2_32930(GM_PASS); }
GM_HLE_INT (fn_80032A30, A(0), 4) { eb2_32a30(GM_PASS); }
GM_HLE_INT (fn_80032AB0, A(0), 4) { eb2_32ab0(GM_PASS); }
GM_HLE_INT (fn_80032EF0, A(0), 4) { eb2_32ef0(GM_PASS); }
GM_HLE_INT (fn_800331E0, A(0), 4) { eb2_331e0(GM_PASS); }
GM_HLE_INT (fn_800331F0, A(0), 4) { eb2_331f0(GM_PASS); }
GM_HLE_INT (fn_80033200, A(0), 4) { eb2_33200(GM_PASS); }
GM_HLE_INT (fn_80033210, A(0), 4) { eb2_33210(GM_PASS); }
GM_HLE_INT (fn_80033220, A(0), 4) { eb2_33220(GM_PASS); }
GM_HLE_INT (fn_80033230, A(0), 1308) { eb2_33230(GM_PASS); }
GM_HLE_INT (fn_80033300, A(0), 4) { eb2_33300(GM_PASS); }
GM_HLE_INT (fn_80033310, A(0), 1472) { eb2_33310(GM_PASS); }
GM_HLE_INT (fn_80033440, A(0), 4) { eb2_33440(GM_PASS); }
GM_HLE_INT (fn_80033450, A(0), 4) { eb2_33450(GM_PASS); }
GM_HLE_INT (fn_800334C0, A(0), 4) { eb2_334c0(GM_PASS); }
GM_HLE_INT (fn_800334F0, A(0), 4) { eb2_334f0(GM_PASS); }
GM_HLE_INT (fn_80033650, A(0), 4) { eb2_33650(GM_PASS); }
GM_HLE_INT (fn_80033740, A(0), 4) { eb2_33740(GM_PASS); }
GM_HLE_INT (fn_800337F0, A(0), 4) { eb2_337f0(GM_PASS); }
GM_HLE_INT (fn_80033910, A(0), 4) { eb2_33910(GM_PASS); }
GM_HLE_INT (fn_80033960, A(0), 4) { eb2_33960(GM_PASS); }
GM_HLE_INT (fn_80033970, A(0), 4) { eb2_33970(GM_PASS); }
GM_HLE_INT (fn_80033A30, A(0), 1866) { eb2_33a30(GM_PASS); }
GM_HLE_INT (fn_80033C00, A(0), 4) { eb2_33c00(GM_PASS); }
GM_HLE_INT (fn_80033C50, A(0), 1864) { eb2_33c50(GM_PASS); }
GM_HLE_INT (fn_80033D40, A(0), 4) { eb2_33d40(GM_PASS); }
GM_HLE_INT (fn_80033D90, A(0), 4) { eb2_33d90(GM_PASS); }
GM_HLE_INT (fn_80033DA0, A(0), 4) { eb2_33da0(GM_PASS); }
GM_HLE_INT (fn_80033E90, A(0), 4) { eb2_33e90(GM_PASS); }
GM_HLE_INT (fn_80033F10, A(0), 1075) { eb2_33f10(GM_PASS); }
GM_HLE_INT (fn_80034060, A(0), 1884) { eb2_34060(GM_PASS); }
GM_HLE_INT (fn_800340F0, A(0), 4) { eb2_340f0(GM_PASS); }
GM_HLE_INT (fn_80034120, A(0), 1896) { eb2_34120(GM_PASS); }
GM_HLE_INT (fn_80034140, A(0), 1902) { eb2_34140(GM_PASS); }
GM_HLE_INT (fn_80034260, A(0), 4) { eb2_34260(GM_PASS); }
GM_HLE_INT (fn_800342F0, A(0), 4) { eb2_342f0(GM_PASS); }
GM_HLE_INT (fn_80034380, A(0), 841) { eb2_34380(GM_PASS); }
GM_HLE_INT (fn_80034450, A(0), 4) { eb2_34450(GM_PASS); }
GM_HLE_INT (fn_80034460, A(0), 4) { eb2_34460(GM_PASS); }
GM_HLE_INT (fn_800344C0, A(0), 4) { eb2_344c0(GM_PASS); }
GM_HLE_INT (fn_80034520, A(0), 280) { eb2_34520(GM_PASS); }
GM_HLE_INT (fn_800345C0, A(0), 4) { eb2_345c0(GM_PASS); }
GM_HLE_INT (fn_800345D0, A(0), 4) { eb2_345d0(GM_PASS); }
GM_HLE_INT (fn_800345E0, A(0), 240) { eb2_345e0(GM_PASS); }
GM_HLE_INT (fn_800346F0, A(0), 4) { eb2_346f0(GM_PASS); }
GM_HLE_INT (fn_80034720, A(0), 841) { eb2_34720(GM_PASS); }
GM_HLE_INT (fn_80034740, A(0), 4) { eb2_34740(GM_PASS); }
GM_HLE_INT (fn_80034750, A(0), 240) { eb2_34750(GM_PASS); }
GM_HLE_INT (fn_80034840, A(0), 913) { eb2_34840(GM_PASS); }
GM_HLE_INT (fn_800348B0, A(0), 4) { eb2_348b0(GM_PASS); }
GM_HLE_INT (fn_800348C0, A(0), 4) { eb2_348c0(GM_PASS); }
GM_HLE_INT (fn_80034960, A(0), 4) { eb2_34960(GM_PASS); }
GM_HLE_INT (fn_80034970, A(0), 913) { eb2_34970(GM_PASS); }
GM_HLE_INT (fn_800349E0, A(0), 4) { eb2_349e0(GM_PASS); }
GM_HLE_INT (fn_800349F0, A(0), 4) { eb2_349f0(GM_PASS); }
GM_HLE_INT (fn_80034A90, A(0), 913) { eb2_34a90(GM_PASS); }
GM_HLE_INT (fn_80034B00, A(0), 4) { eb2_34b00(GM_PASS); }
GM_HLE_INT (fn_80034B10, A(0), 4) { eb2_34b10(GM_PASS); }
GM_HLE_INT (fn_80034BB0, A(0), 4) { eb2_34bb0(GM_PASS); }
GM_HLE_INT (fn_80034BC0, A(0), 4) { eb2_34bc0(GM_PASS); }
GM_HLE_INT (fn_80034C00, A(0), 4) { eb2_34c00(GM_PASS); }
GM_HLE_INT (fn_80034C10, A(0), 4) { eb2_34c10(GM_PASS); }
GM_HLE_INT (fn_80034C70, A(0), 4) { eb2_34c70(GM_PASS); }
GM_HLE_INT (fn_80034CB0, A(0), 4) { eb2_34cb0(GM_PASS); }
GM_HLE_INT (fn_80034CC0, A(0), 4) { eb2_34cc0(GM_PASS); }
GM_HLE_INT (fn_80034D30, A(0), 4) { eb2_34d30(GM_PASS); }
GM_HLE_INT (fn_80034D40, A(0), 4) { eb2_34d40(GM_PASS); }
GM_HLE_INT (fn_80034E10, A(0), 4) { eb2_34e10(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=enbase2)
   The leaves that work on their arguments alone (no calls, no loops, no fixed addresses stored, no
   float arguments) over a scratch object whose words are small numbers or pointers into the scratch
   (the low 128 KB, where a small number used as a pointer lands, compared and put back too); run once,
   from fn_8002A220. */
#define EB2_SCRATCH          0x80380000u
#define EB2_SCRATCH_LEN      0x2000
#define EB2_S_PTR            (EB2_SCRATCH + 0x1000)   /* (the object: its fields to +0x1000 in the scratch) */
#define EB2_S_PTRS           0x1000      /* (the pointers lead into the first 0x1000 bytes) */
#define EB2_LOWMEM           0x80000000u /* (a small number taken as a pointer lands here: compared too, and put back) */
#define EB2_LOWMEM_LEN       0x20000
static const gm_test_t eb2_tests[] = {
    GM_TEST(fn_80028490, 0, "!i"), GM_TEST(fn_80029710, 0, "!"), GM_TEST(fn_800297C0, 0, "!"),
    GM_TEST(fn_80029890, 0, "!"), GM_TEST(fn_80029940, 0, "!"), GM_TEST(fn_80029A10, 0, "!"),
    GM_TEST(fn_80029C10, 0, "!"), GM_TEST(fn_80029FD0, 0, "!"), GM_TEST(fn_80029FE0, 0, "!"),
    GM_TEST(fn_8002A020, 0, "!"), GM_TEST(fn_8002A140, 0, "!"), GM_TEST(fn_8002A160, 0, "!"),
    GM_TEST(fn_8002A170, 0, "!"), GM_TEST(fn_8002A1B0, 0, "!"), GM_TEST(fn_8002A1C0, 0, "!"),
    GM_TEST(fn_8002A1D0, 0, "!"), GM_TEST(fn_8002A1E0, 0, "!"), GM_TEST(fn_8002A220, 0, "!"),
    GM_TEST(fn_8002A800, 0, "!"), GM_TEST(fn_8002A810, 0, "!"), GM_TEST(fn_8002A820, 0, "!"),
    GM_TEST(fn_8002A830, 0, "!"), GM_TEST(fn_8002A840, 0, "!"), GM_TEST(fn_8002A850, 0, "!"),
    GM_TEST(fn_8002AC40, 0, "i"), GM_TEST(fn_8002AFA0, 0, "!"), GM_TEST(fn_8002AFB0, 0, "!"),
    GM_TEST(fn_8002B030, 0, "!"), GM_TEST(fn_8002B360, 0, "!"), GM_TEST(fn_8002B460, 0, "!"),
    GM_TEST(fn_8002B470, 0, "!"), GM_TEST(fn_8002B4E0, 0, "!"), GM_TEST(fn_8002B4F0, 0, "!"),
    GM_TEST(fn_8002B500, 0, "!i"), GM_TEST(fn_8002B640, 0, "!"), GM_TEST(fn_8002B670, 0, "!"),
    GM_TEST(fn_8002B680, 0, "!"), GM_TEST(fn_8002B720, 0, "!"), GM_TEST(fn_8002B730, 0, "!"),
    GM_TEST(fn_8002B760, 0, "!"), GM_TEST(fn_8002B770, 0, "!"), GM_TEST(fn_8002B810, 0, "!"),
    GM_TEST(fn_8002B820, 0, "!"), GM_TEST(fn_8002BE40, 0, "!i"), GM_TEST(fn_8002C060, 0, "!"),
    GM_TEST(fn_8002C110, 0, "!"), GM_TEST(fn_8002C140, 0, "!"), GM_TEST(fn_8002C200, 0, "!i"),
    GM_TEST(fn_8002C220, 0, "!"), GM_TEST(fn_8002C2B0, 0, "!"), GM_TEST(fn_8002C850, 0, "!"),
    GM_TEST(fn_8002C860, 0, "!"), GM_TEST(fn_8002C870, 0, "!"), GM_TEST(fn_8002C880, 0, "!"),
    GM_TEST(fn_8002CB70, 0, "!"), GM_TEST(fn_8002CB80, 0, "!"), GM_TEST(fn_8002CB90, 0, "!"),
    GM_TEST(fn_8002CBA0, 0, "!"), GM_TEST(fn_8002CBB0, 0, "!"), GM_TEST(fn_8002CBC0, 0, "!"),
    GM_TEST(fn_8002CD00, 0, "!"), GM_TEST(fn_8002D080, 0, "!"),
    GM_TEST(getStarCount__10daPlBase_cCFv, 0, ""), GM_TEST(fn_8002DE80, 0, ""),
    GM_TEST(fn_8002E2B0, 0, "!"), GM_TEST(fn_8002E2C0, 0, "!"), GM_TEST(fn_8002E430, 0, "!"),
    GM_TEST(fn_8002E500, 0, "!"), GM_TEST(fn_8002E510, 0, "!"), GM_TEST(fn_8002E520, 0, "!"),
    GM_TEST(fn_8002E530, 0, "!"), GM_TEST(fn_8002E540, 0, "!"), GM_TEST(fn_8002E550, 0, "!"),
    GM_TEST(fn_8002E560, 0, "!"), GM_TEST(fn_8002E570, 0, "!"), GM_TEST(fn_8002E580, 0, "!"),
    GM_TEST(fn_8002E590, 0, "!"), GM_TEST(fn_8002E5A0, 0, "!"), GM_TEST(fn_8002E5B0, 0, "!"),
    GM_TEST(fn_8002EF50, 0, "!"), GM_TEST(fn_8002EF60, 0, "!"), GM_TEST(fn_8002EF70, 0, "!"),
    GM_TEST(fn_8002F0D0, 0, "!"), GM_TEST(fn_8002F380, 0, "!"), GM_TEST(fn_8002F3E0, 0, "!"),
    GM_TEST(fn_8002F540, 0, ""), GM_TEST(fn_8002F5F0, 0, "!i"), GM_TEST(fn_8002F6E0, 0, "!"),
    GM_TEST(fn_80030590, 0, "!"), GM_TEST(fn_800307A0, 0, "!"), GM_TEST(fn_80030870, 0, "!"),
    GM_TEST(fn_80030880, 0, "!"), GM_TEST(fn_80030890, 0, "!"), GM_TEST(fn_800308A0, 0, "!"),
    GM_TEST(fn_800308B0, 0, "!"), GM_TEST(fn_800308C0, 0, "!"), GM_TEST(fn_800309B0, 0, "!"),
    GM_TEST(fn_800309C0, 0, "!"), GM_TEST(fn_800309D0, 0, "!"), GM_TEST(fn_800309E0, 0, "!"),
    GM_TEST(fn_800309F0, 0, "!"), GM_TEST(fn_80030EF0, 0, "!"), GM_TEST(fn_800311E0, 0, "!"),
    GM_TEST(fn_800311F0, 0, "!"), GM_TEST(fn_80031200, 0, "!"), GM_TEST(fn_800312D0, 0, "!"),
    GM_TEST(fn_80031360, 0, "!"), GM_TEST(fn_80031460, 0, "!"), GM_TEST(fn_800315A0, 0, "!"),
    GM_TEST(fn_80031780, 0, "!"), GM_TEST(fn_80031880, 0, "!"), GM_TEST(fn_80031990, 0, "!"),
    GM_TEST(fn_80031B30, 0, ""), GM_TEST(fn_80031F90, 0, "!"), GM_TEST(fn_80032080, 0, ""),
    GM_TEST(fn_80032160, 0, "!"), GM_TEST(fn_80032350, 0, "!"), GM_TEST(fn_80032360, 0, "!"),
    GM_TEST(fn_800323E0, 0, "!"), GM_TEST(fn_800325B0, 0, "!"), GM_TEST(fn_80032800, 0, ""),
    GM_TEST(fn_80032EF0, 0, "!"), GM_TEST(fn_800331E0, 0, "!"), GM_TEST(fn_800331F0, 0, "!"),
    GM_TEST(fn_80033200, 0, "!"), GM_TEST(fn_80033210, 0, "!"), GM_TEST(fn_80033220, 0, "!"),
    GM_TEST(fn_80033300, 0, "!"), GM_TEST(fn_80033440, 0, "!"), GM_TEST(fn_80033960, 0, "!"),
    GM_TEST(fn_80033D90, 0, "!"), GM_TEST(fn_80034120, 0, "!i"), GM_TEST(fn_80034450, 0, "!"),
    GM_TEST(fn_800345C0, 0, "!"), GM_TEST(fn_800345D0, 0, "!"), GM_TEST(fn_800346F0, 0, "!"),
    GM_TEST(fn_80034720, 0, ""), GM_TEST(fn_80034740, 0, "!"), GM_TEST(fn_800348B0, 0, "!"),
    GM_TEST(fn_80034960, 0, "!"), GM_TEST(fn_800349E0, 0, "!"), GM_TEST(fn_80034B00, 0, "!"),
    GM_TEST(fn_80034BB0, 0, "!"), GM_TEST(fn_80034C00, 0, "!"), GM_TEST(fn_80034CB0, 0, "!"),
};
static void eb2_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < EB2_SCRATCH_LEN; a += 4)
        gm_set_u32(EB2_SCRATCH + a, gm_rand() % 2 ? EB2_SCRATCH + (gm_rand() % EB2_S_PTRS & ~3u) : gm_rand() % 3 ? gm_rand() & gm_rand() & 0xFFFF : 0);
}
static uint32_t eb2_arg(char k) {
    if (k == 'P') return EB2_S_PTR;
    if (k == 'i') return gm_rand() % 4;
    return 0xDEADBEEFu;
}
static void eb2_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("enbase2")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { EB2_S_PTR, EB2_SCRATCH_LEN - 0x1000, EB2_SCRATCH, 0x1000, EB2_LOWMEM, EB2_LOWMEM_LEN };
    const gm_selftest_t t = { "enbase2", eb2_tests, (int)(sizeof eb2_tests / sizeof *eb2_tests), 300, r, 3, eb2_randomize, eb2_arg };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
