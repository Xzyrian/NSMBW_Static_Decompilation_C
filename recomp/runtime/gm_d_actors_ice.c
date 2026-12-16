/* gm_d_actors_ice.c - the main program's ice and stage actors, 0x800B8440-0x800B904F,
 * 0x8010F860-0x8011A40F, 0x8011B500-0x801232AF and 0x80124C00-0x8012650F: dIceMng_c / freezeMgr_c
 * (the enemies' ice), daEnEatCoin_c (EN_EATCOIN), daEnHatenaBalloon_c (EN_HATENA_BALLOON),
 * daEnemyIce_c (ENEMY_ICE), FAR_BG, daIce_c (ICE_ACTOR, the ice block), dLastActor_c (LASTACTOR) and
 * MASK (the light mask): the game's own code (track B, gm.h, docs/DECOMP.md; STOCK.md stage 6;
 * HANDOFF_dol-actors-ice.md). All were recompiled only before.
 *
 * Names: the program's symbols where it has them (dIceMng_c / freezeMgr_c), NSMBW-Decomp's class
 * names (daIce_c, dLastActor_c, dCircleLightMask_c - reference only, nothing copied), otherwise
 * from the profiles (dProf_getName). The functions are named by the symbols, the vtables (the
 * build, create, execute, draw, doDelete, the destructor's slot, the classes' own virtuals vfXX) and
 * the state tables (pointers to members); the rest `<prefix>_<address>` "(by use)".
 *
 * Converted from the recompiled bodies by a script (the prologues' saves and the epilogues'
 * restores left to I2_FN / GM_FN; the calls as BL; the polls on the back-edges), the branches
 * structured from the control-flow graph (if / else, loops with break / continue, the
 * compiler's condition chains as || / && with their compares inside, the jump tables as switch):
 * no PowerPC-branch gotos. Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_i2.h"
#define F(n)                ctx->f[n].d
#define FU(n)               ctx->f[n].u
#define LFS(n, a)           (F(n) = ctx->ps1[n] = ldfs(base, (a)))
#define STFS(a, n)          stfs(base, (a), F(n))
#define FS(n, v)            (F(n) = ctx->ps1[n] = frsp(v))
RT_STATE_FILE                                   /* (game code: its variables are part of a save state) */

/* the classes (size: the build's allocation; vtable) */
#define EC_SIZE             1464        /* EN_EATCOIN: daEnEatCoin_c, the eat-coin */
#define HB_SIZE             2208        /* EN_HATENA_BALLOON: daEnHatenaBalloon_c, the ? balloon */
#define EI_SIZE             1720        /* ENEMY_ICE: daEnemyIce_c, an enemy's ice */
#define FB_SIZE             1824        /* FAR_BG: daFarBg_c, the far background */
#define IC_SIZE             3696        /* ICE_ACTOR: daIce_c, the ice block */
#define LA_SIZE             112         /* LASTACTOR: dLastActor_c, the last actor */
#define MK_SIZE             1296        /* MASK: daMask_c, the light mask (dCircleLightMask_c) */
#define EC_VTABLE           0x80322FA8u
#define HB_VTABLE           0x80323368u
#define EI_VTABLE           0x80323890u
#define FB_VTABLE           0x80323B40u
#define IC_VTABLE           0x80323FD8u
#define LA_VTABLE           0x803249E0u
#define MK_VTABLE           0x80324A3Cu
#define OBJ_SIZE            3696         /* (the largest: what the verify keeps) */

/* 0x800B8440: the symbol __ct__9dIceMng_cFP8dActor_c */
static void im_ctor(GM_CTX) {
    I2_FN(0x800B8440u);
    R(5) = 0;
    R(6) = 4;
    R(0) = 0;
    NV_R(31, R(3));
    gm_set_u32(R(3) + 100, R(4));
    R(4) = (uint32_t)-1;
    gm_set_u32(R(3) + 4, R(4));
    R(4) = 0;
    gm_set_u32(R(3) + 12, R(0));
    gm_set_u32(R(3) + 28, R(0));
    gm_set_u32(R(3) + 44, R(0));
    gm_set_u32(R(3) + 52, R(0));
    gm_set_u32(R(3) + 56, R(0));
    gm_set_u32(R(3) + 60, R(0));
    gm_set_u32(R(3) + 64, R(0));
    gm_set_u32(R(3) + 68, R(0));
    gm_set_u32(R(3) + 72, R(0));
    gm_set_u32(R(3) + 76, R(0));
    gm_set_u32(R(3) + 80, R(0));
    gm_set_u32(R(3) + 84, R(0));
    gm_set_u32(R(3) + 88, R(0));
    gm_set_u32(R(3) + 92, R(0));
    gm_set_u32(R(3) + 96, R(0));
    BL(0x800B84B0u, hle_setSomething__11freezeMgr_cFUiUiUi);
    R(4) = gm_u32(R(13) - 22296);
    R(3) = R(31);
    R(0) = R(4) + 1;
    gm_set_u32(R(13) - 22296, R(0));
}

/* 0x800B84E0: the symbol __dt__9dIceMng_cFv */
static void im_dtor(GM_CTX) {
    I2_FN(0x800B84E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(0) = gm_u32(R(3) + 12);
        if (CMPS(R(0), 0) != 0) {
            BL(0x800B8514u, hle_removeIce__9dIceMng_cFv);
        }
        R(3) = gm_u32(R(13) - 22296);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        R(0) = R(3) - 1;
        gm_set_u32(R(13) - 22296, R(0));
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x800B8530u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x800B8550: the symbol initialize__9dIceMng_cFv */
static void im_initialize(GM_CTX) {
    I2_FN(0x800B8550u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x800B856Cu, hle_doSomethingCool2__11freezeMgr_c);
    R(0) = R(3) - 3;
    R(4) = gm_u32(R(30) + 32);
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    gm_set_u32(R(30) + 16, R(3));
    R(0) = 0;
    gm_set_u32(R(30) + 28, R(4));
    gm_set_u32(R(30) + 24, R(0));
    if (CR_BIT(ctx, 1)) {
        if (CMPS(R(3), 2) != 0) {
            if (CMPS(R(3), 8) != 0) {
                if (CMPS(R(4), 5) == 0) {
                    R(0) = 1;
                    gm_set_u32(R(30) + 44, R(0));
                }
            } else {
                R(0) = 1;
                gm_set_u32(R(30) + 44, R(0));
            }
        } else {
            if (CMPS(R(4), 1) == 0) {
                R(0) = 1;
                gm_set_u32(R(30) + 16, R(0));
            } else {
                R(0) = 1;
                gm_set_u32(R(30) + 44, R(0));
            }
        }
    } else {
        R(0) = 1;
        gm_set_u32(R(30) + 44, R(0));
    }
    R(0) = 1;
    gm_set_u32(R(30) + 20, R(0));
    R(4) = gm_u32(R(30) + 100);
    R(3) = sp + 8;
    NV_R(31, gm_u32(R(13) - 22816));
    R(4) = R(4) + 172;
    BL(0x800B85ECu, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 618;
    R(6) = 0;
    BL(0x800B8600u, hle_startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul);
    R(3) = R(30);
    BL(0x800B8608u, hle_SetIceTimer_pt1__11freezeMgr_c);
}

/* 0x800B8620: the symbol doSomethingCool2__11freezeMgr_c */
static void im_doSomethingCool2(GM_CTX) {
    I2_FN(0x800B8620u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    NV_R(31, gm_u32(R(3) + 100));
    R(3) = sp + 8;
    R(4) = R(31);
    BL(0x800B864Cu, hle_Actor_GetVec3WithValuesAdded);
    NV_R(30, gm_u32(R(29) + 36));
    if (CMPS(R(30), 1) != 0 && CMPS(R(30), 7) != 0 && CMPS(R(30), 3) != 0 && CMPS(R(30), 8) != 0) {
        LFS(1, sp + 8);
        R(4) = 0;
        LFS(2, sp + 12);
        R(3) = gm_u8(R(31) + 911);
        BL(0x800B868Cu, hle_checkWater__5dBc_cFffUcPf);
        if (CMPS(R(3), 0) != 0) {
            NV_R(30, gm_u32(R(29) + 40));
        } else {
            R(3) = R(31) + 492;
            BL(0x800B86A4u, hle_isFoot__5dBc_cFv);
            if (CMPS(R(3), 0) == 0) {
                R(3) = R(29);
                BL(0x800B86B4u, hle_doSomethingCool7__11freezeMgr_c);
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(3) = rotl32(R(0), 1) & 0x1u;
                NV_R(30, (R(3) + 2));
            }
        }
        R(3) = R(30);
    } else {
        R(3) = R(30);
    }
}

/* 0x800B86F0: the symbol setSomething__11freezeMgr_cFUiUiUi */
static void im_setSomething(GM_CTX) {
    gm_set_u32(R(3) + 32, R(4));
    gm_set_u32(R(3) + 36, R(5));
    gm_set_u32(R(3) + 40, R(6));
}

/* 0x800B8700: the symbol createIce__9dIceMng_cFP8dIceInfoi */
static void im_createIce(GM_CTX) {
    I2_FN(0x800B8700u);
    gptr sp = gm_frame_sp;
    R(0) = R(5) - 1;
    NV_R(26, R(3));
    cr_cmp_u(ctx, 0, R(0), 0xBu);
    NV_R(27, R(5));
    if (CR_BIT(ctx, 1)) {
        R(3) = 0;
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
        NV_R(30, R(4));
        NV_R(29, 0);
        if (CR_BIT(ctx, 1)) {
            NV_R(31, R(26));
            for (;;) {
                if (CMPS(R(29), R(27)) < 0) {
                    GM_LOOP();
                    R(5) = gm_u32(R(30) + 0);
                    LFS(0, R(30) + 4);
                    STFS(sp + 20, 0);
                    LFS(0, R(30) + 8);
                    STFS(sp + 24, 0);
                    LFS(0, R(30) + 12);
                    STFS(sp + 28, 0);
                    R(3) = gm_u32(R(26) + 16);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 5);
                    R(0) = rotl32(R(3), 24) & 0xFF000000u;
                    R(5) = R(5) | R(0);
                    if (CR_BIT(ctx, 2) || CMPS(R(3), 4) == 0 || (R(0) = gm_u32(R(26) + 28), CMPS(R(0), 5) == 0)) {
                        R(5) = R(5) | 0x100u;
                    }
                    R(4) = gm_u32(R(26) + 100);
                    R(6) = sp + 20;
                    R(3) = 411;
                    R(7) = 0;
                    R(8) = 0;
                    BL(0x800B87A8u, hle_createChild__13dStageActor_cF6ActorsP13dStageActor_cUiP7Point3dP6S16VecUc);
                    LFS(0, R(30) + 24);
                    NV_R(28, R(3));
                    LFS(1, R(30) + 20);
                    R(4) = sp + 8;
                    LFS(2, R(30) + 16);
                    R(5) = sp + 32;
                    STFS(sp + 8, 2);
                    STFS(sp + 12, 1);
                    STFS(sp + 16, 0);
                    LFS(0, R(30) + 28);
                    STFS(sp + 32, 0);
                    LFS(0, R(30) + 32);
                    STFS(sp + 36, 0);
                    LFS(0, R(30) + 36);
                    STFS(sp + 40, 0);
                    LFS(0, R(30) + 40);
                    STFS(sp + 44, 0);
                    LFS(0, R(30) + 44);
                    STFS(sp + 48, 0);
                    LFS(0, R(30) + 48);
                    STFS(sp + 52, 0);
                    LFS(0, R(30) + 52);
                    STFS(sp + 56, 0);
                    LFS(0, R(30) + 56);
                    STFS(sp + 60, 0);
                    BL(0x800B8810u, hle_fn_8011C040);
                    R(0) = gm_u32(R(28) + 0);
                    NV_R(29, (R(29) + 1));
                    gm_set_u32(R(31) + 52, R(0));
                    NV_R(31, (R(31) + 4));
                    NV_R(30, (R(30) + 60));
                    continue;
                }
                break;
            }
        }
        gm_set_u32(R(26) + 0, R(27));
        R(3) = 1;
    }
    R(11) = sp + 96;
}

/* 0x800B8850: the symbol removeIce__9dIceMng_cFv */
static void im_removeIce(GM_CTX) {
    I2_FN(0x800B8850u);
    NV_R(31, 0);
    NV_R(30, R(3));
    NV_R(29, 0);
    gm_set_u32(R(3) + 12, R(31));
    gm_set_u32(R(3) + 0, R(31));
    for (;;) {
        R(3) = gm_u32(R(30) + 52);
        if (CMPS(R(3), 0) != 0) {
            BL(0x800B888Cu, hle_search__7fBase_cFUi);
            if (CMPS(R(3), 0) != 0) {
                BL(0x800B8898u, hle_Delete__7fBase_cFv);
            }
            gm_set_u32(R(30) + 52, R(31));
        }
        NV_R(29, (R(29) + 1));
        NV_R(30, (R(30) + 4));
        if (CMPS(R(29), 12) >= 0) {
            break;
        } else {
            GM_LOOP();
            continue;
        }
    }
}

/* 0x800B88D0: the symbol SetIceTimer_pt1__11freezeMgr_c */
static void im_SetIceTimer_pt1(GM_CTX) {
    GM_FN(0x800B88D0u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(4) = 0x802F0000u;
    R(4) = R(4) + 3296;
    R(9) = 480;
    R(0) = gm_u32(R(3) + 28);
    R(8) = 15;
    R(4) = gm_u32(R(4) + 20);
    R(7) = 140;
    R(6) = 60;
    R(5) = 30;
    gm_set_u32(sp + 28, R(4));
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = sp + 8;
    gm_set_u32(sp + 8, R(9));
    gm_set_u32(sp + 12, R(8));
    gm_set_u32(sp + 16, R(7));
    gm_set_u32(sp + 20, R(6));
    gm_set_u32(sp + 24, R(5));
    R(0) = gm_u32(R(4) + R(0));
    gm_set_u32(R(3) + 4, R(0));
    gm_set_u32(R(3) + 8, R(0));
}

/* 0x800B8930: the symbol SetIceTimer_pt2__11freezeMgr_c */
static void im_SetIceTimer_pt2(GM_CTX) {
    I2_FN(0x800B8930u);
    gptr sp = gm_frame_sp;
    R(8) = 10;
    R(4) = 0x802F0000u;
    R(4) = R(4) + 3320;
    R(4) = gm_u32(R(4) + 20);
    R(9) = 90;
    R(0) = gm_u32(R(3) + 28);
    R(7) = 60;
    R(6) = 15;
    gm_set_u32(sp + 28, R(4));
    R(5) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = sp + 8;
    gm_set_u32(sp + 8, R(9));
    R(0) = gm_u32(R(3) + 4);
    gm_set_u32(sp + 12, R(8));
    gm_set_u32(sp + 16, R(7));
    gm_set_u32(sp + 20, R(8));
    gm_set_u32(sp + 24, R(6));
    R(4) = gm_u32(R(4) + R(5));
    R(4) = R(4) + 1;
    if (CMPS(R(0), R(4)) < 0) {
        gm_set_u32(R(3) + 4, R(4));
        gm_set_u32(R(3) + 8, R(4));
    }
    BL(0x800B899Cu, hle_doSomethingCool5__11freezeMgr_c);
}

/* 0x800B89B0: the symbol CheckIceTimer_lte_Value__11freezeMgr_c */
static void im_CheckIceTimer_lte_Value(GM_CTX) {
    GM_FRAME(32); GM_NV_KEEP;   /* (the PowerPC code makes its 32-byte frame after its first instructions: GM_FN made none - tools/gm_check_frames.py) */
    gptr sp = gm_frame_sp;
    R(4) = 0x802F0000u;
    R(0) = gm_u32(R(3) + 28);
    R(4) = R(4) + 3344;
    R(4) = gm_u32(R(4) + 20);
    R(8) = 10;
    R(9) = 90;
    R(7) = 60;
    R(6) = 15;
    gm_set_u32(sp + 28, R(4));
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = sp + 8;
    R(5) = gm_u32(R(3) + 4);
    gm_set_u32(sp + 8, R(9));
    R(3) = rotl32(R(5), 1) & 0x1u;
    gm_set_u32(sp + 12, R(8));
    gm_set_u32(sp + 16, R(7));
    gm_set_u32(sp + 20, R(8));
    gm_set_u32(sp + 24, R(6));
    R(0) = gm_u32(R(4) + R(0));
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(4) = (uint32_t)(v_ >> 31); }
    { uint64_t t_ = (uint64_t)(uint32_t)(~R(5)) + (R(0)) + 1; R(0) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
    { uint64_t t_ = (uint64_t)(R(4)) + (R(3)) + ctx->xer_ca; R(3) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
}

/* 0x800B8A20: the symbol checkInstantBreak__9dIceMng_cFi */
static void im_checkInstantBreak(GM_CTX) {
    I2_FN(0x800B8A20u);
    NV_R(30, 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    NV_R(31, R(28));
    for (;;) {
        R(0) = gm_u32(R(28) + 0);
        if (CMPS(R(30), R(0)) >= 0) {
            R(3) = 0;
            break;
        } else {
            GM_LOOP();
            R(3) = gm_u32(R(31) + 52);
            if (CMPS(R(3), 0) != 0 && (BL(0x800B8A60u, hle_search__7fBase_cFUi), R(4) = R(29), BL(0x800B8A68u, hle_fn_8011C6E0), CMPS(R(3), 0) != 0)) {
                R(3) = 1;
                break;
            } else {
                NV_R(31, (R(31) + 4));
                NV_R(30, (R(30) + 1));
                continue;
            }
        }
    }
}

/* 0x800B8AB0: the symbol doSomethingCool4__11freezeMgr_c */
static void im_doSomethingCool4(GM_CTX) {
    I2_FN(0x800B8AB0u);
    NV_R(31, 1);
    NV_R(29, 0);
    NV_R(28, R(3));
    NV_R(30, R(28));
    for (;;) {
        R(0) = gm_u32(R(28) + 0);
        if (CMPS(R(29), R(0)) >= 0) {
            break;
        } else {
            GM_LOOP();
            R(3) = gm_u32(R(30) + 52);
            if (CMPS(R(3), 0) != 0 && (BL(0x800B8AF0u, hle_search__7fBase_cFUi), CMPS(R(3), 0) != 0)) {
                gm_set_u32(R(3) + 1500, R(31));
            }
            NV_R(30, (R(30) + 4));
            NV_R(29, (R(29) + 1));
            continue;
        }
    }
}

/* 0x800B8B30: the symbol doSomethingCool5__11freezeMgr_c */
static void im_doSomethingCool5(GM_CTX) {
    I2_FN(0x800B8B30u);
    NV_R(31, 0);
    NV_R(29, 0);
    NV_R(28, R(3));
    NV_R(30, R(28));
    for (;;) {
        R(0) = gm_u32(R(28) + 0);
        if (CMPS(R(29), R(0)) >= 0) {
            break;
        } else {
            GM_LOOP();
            R(3) = gm_u32(R(30) + 52);
            if (CMPS(R(3), 0) != 0 && (BL(0x800B8B70u, hle_search__7fBase_cFUi), CMPS(R(3), 0) != 0)) {
                gm_set_u32(R(3) + 1500, R(31));
            }
            NV_R(30, (R(30) + 4));
            NV_R(29, (R(29) + 1));
            continue;
        }
    }
}

/* 0x800B8BB0: the symbol breakEffect__9dIceMng_cFv */
static void im_breakEffect(GM_CTX) {
    I2_FN(0x800B8BB0u);
    NV_R(30, 0);
    NV_R(29, R(3));
    NV_R(31, R(29));
    for (;;) {
        R(0) = gm_u32(R(29) + 0);
        if (CMPS(R(30), R(0)) >= 0) {
            break;
        } else {
            GM_LOOP();
            R(3) = gm_u32(R(31) + 52);
            if (CMPS(R(3), 0) != 0 && (BL(0x800B8BE8u, hle_search__7fBase_cFUi), CMPS(R(3), 0) != 0)) {
                BL(0x800B8BF4u, hle_fn_8011DF00);
            }
            NV_R(31, (R(31) + 4));
            NV_R(30, (R(30) + 1));
            continue;
        }
    }
}

/* 0x800B8C30: the symbol DoMeltNormal__11freezeMgr_c */
static void im_DoMeltNormal(GM_CTX) {
    I2_FN(0x800B8C30u);
    gptr sp = gm_frame_sp;
    NV_R(28, R(3));
    R(4) = gm_u32(R(3) + 100);
    R(3) = sp + 8;
    NV_R(31, gm_u32(R(13) - 22816));
    R(4) = R(4) + 172;
    BL(0x800B8C64u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 620;
    R(6) = 0;
    BL(0x800B8C78u, hle_startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul);
    NV_R(30, R(28));
    NV_R(29, 0);
    NV_R(31, 0x80370000u);
    for (;;) {
        R(0) = gm_u32(R(28) + 0);
        if (CMPS(R(29), R(0)) >= 0) {
            break;
        } else {
            GM_LOOP();
            R(3) = gm_u32(R(30) + 52);
            if (CMPS(R(3), 0) != 0 && (BL(0x800B8C98u, hle_search__7fBase_cFUi), CMPS(R(3), 0) != 0)) {
                { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
                R(4) = R(31) + 23160;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x800B8CB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            NV_R(30, (R(30) + 4));
            NV_R(29, (R(29) + 1));
            continue;
        }
    }
}

/* 0x800B8CF0: the symbol doSomethingCool7__11freezeMgr_c */
static void im_doSomethingCool7(GM_CTX) {
    I2_FN(0x800B8CF0u);
    gptr sp = gm_frame_sp;
    LFS(31, R(2) - 27156);
    LFS(30, R(2) - 27160);
    LFS(29, R(2) - 27164);
    LFS(28, R(2) - 27168);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 100);
    LFS(0, R(4) + 172);
    NV_R(31, gm_u8(R(4) + 911));
    ctx->f[27].d = ctx->ps1[27] = frsp(ctx->f[0].d - ctx->f[28].d);
    LFS(26, R(4) + 176);
    ctx->f[24].d = ctx->ps1[24] = frsp(ctx->f[28].d + ctx->f[0].d);
    LFS(25, R(4) + 180);
    for (;;) {
        if ((cr_fcmp(ctx, 0, ctx->f[27].d, ctx->f[24].d), !CR_BIT(ctx, 0))) {
            LFS(0, R(2) - 27164);
            ctx->f[1].u = ctx->f[24].u;
            R(3) = R(31);
            R(4) = 0;
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[26].d - ctx->f[0].d);
            BL(0x800B8E18u, hle_checkWater__5dBc_cFffUcPf);
            if (CMPS(R(3), 0) != 0) {
                R(3) = 1;
            } else {
                LFS(0, R(2) - 27160);
                R(5) = R(31);
                STFS(sp + 8, 0);
                R(3) = sp + 16;
                R(4) = sp + 8;
                R(6) = 1;
                STFS(sp + 16, 24);
                R(7) = (uint32_t)-1;
                STFS(sp + 20, 26);
                STFS(sp + 24, 25);
                BL(0x800B8E54u, hle_checkGround__5dBc_cFPC7mVec3_cPfUcUcSc);
                if (CMPS(R(3), 0) != 0) {
                    LFS(1, sp + 8);
                    LFS(0, R(2) - 27156);
                    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[26].d - ctx->f[1].d);
                    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                    ctx->f[1].d = frsp(ctx->f[1].d);
                    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                    if (CR_BIT(ctx, 2)) {
                        R(3) = 1;
                        return;
                    }
                }
                R(3) = 0;
            }
            break;
        } else {
            GM_LOOP();
            ctx->f[1].u = ctx->f[27].u;
            R(3) = R(31);
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[26].d - ctx->f[29].d);
            R(4) = 0;
            BL(0x800B8D8Cu, hle_checkWater__5dBc_cFffUcPf);
            if (CMPS(R(3), 0) != 0) {
                R(3) = 1;
                break;
            } else {
                STFS(sp + 12, 30);
                R(3) = sp + 28;
                R(4) = sp + 12;
                R(6) = 1;
                STFS(sp + 28, 27);
                R(7) = (uint32_t)-1;
                STFS(sp + 32, 26);
                STFS(sp + 36, 25);
                R(5) = gm_u32(R(30) + 100);
                R(5) = gm_u8(R(5) + 911);
                BL(0x800B8DC8u, hle_checkGround__5dBc_cFPC7mVec3_cPfUcUcSc);
                if (CMPS(R(3), 0) != 0 && (LFS(0, sp + 12), ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[26].d - ctx->f[0].d), ctx->f[0].u = ctx->f[0].u & ~0x8000000000000000ull, ctx->f[0].d = frsp(ctx->f[0].d), cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[31].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2))), CR_BIT(ctx, 2))) {
                    R(3) = 1;
                    break;
                } else {
                    ctx->f[27].d = ctx->ps1[27] = frsp(ctx->f[27].d + ctx->f[28].d);
                    continue;
                }
            }
        }
    }
}

/* 0x800B8EE0: the symbol manageProc__9dIceMng_cFv */
static void im_manageProc(GM_CTX) {
    I2_FN(0x800B8EE0u);
    NV_R(31, 3);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 20);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(0) = 3;
            gm_set_u32(R(3) + 20, R(0));
            NV_R(31, 3);
        }
    } else {
        R(0) = gm_u32(R(3) + 44);
        NV_R(31, 0);
        if (CMPS(R(0), 0) == 0) {
            R(4) = gm_u32(R(3) + 4);
            R(0) = R(4) - 1;
            gm_set_u32(R(3) + 4, R(0));
        }
        R(0) = gm_u32(R(3) + 4);
        if (CMPS(R(0), 0) <= 0) {
            R(3) = R(30);
            BL(0x800B8F44u, hle_DoMeltNormal__11freezeMgr_c);
            R(0) = 2;
            gm_set_u32(R(30) + 20, R(0));
            NV_R(31, 1);
        } else {
            R(3) = R(30);
            BL(0x800B8F5Cu, hle_CheckIceTimer_lte_Value__11freezeMgr_c);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(30);
                BL(0x800B8F6Cu, hle_doSomethingCool4__11freezeMgr_c);
            }
        }
    }
    R(3) = R(31);
}

/* 0x800B8FA0: (by use) */
static void im_800b8fa0(GM_CTX) {
    R(10) = 0x80360000u;
    LFS(5, R(2) - 27152);
    R(10) = R(10) - 29856;
    LFS(2, R(2) - 27140);
    R(9) = R(10) + 0;
    LFS(4, R(2) - 27148);
    R(7) = R(10) + 24;
    R(6) = R(10) + 36;
    R(4) = R(10) + 60;
    R(8) = R(10) + 12;
    LFS(3, R(2) - 27144);
    R(5) = R(10) + 48;
    LFS(1, R(2) - 27136);
    R(3) = R(10) + 72;
    LFS(0, R(2) - 27132);
    STFS(R(10) + 0, 5);
    STFS(R(9) + 4, 5);
    STFS(R(9) + 8, 5);
    STFS(R(10) + 12, 4);
    STFS(R(8) + 4, 3);
    STFS(R(8) + 8, 4);
    STFS(R(10) + 24, 3);
    STFS(R(7) + 4, 4);
    STFS(R(7) + 8, 4);
    STFS(R(10) + 36, 2);
    STFS(R(6) + 4, 2);
    STFS(R(6) + 8, 2);
    STFS(R(10) + 48, 2);
    STFS(R(5) + 4, 1);
    STFS(R(5) + 8, 2);
    STFS(R(10) + 60, 1);
    STFS(R(4) + 4, 2);
    STFS(R(4) + 8, 2);
    STFS(R(10) + 72, 0);
    STFS(R(3) + 4, 0);
    STFS(R(3) + 8, 0);
    STFS(R(3) + 12, 0);
    STFS(R(3) + 16, 0);
    STFS(R(3) + 20, 0);
    STFS(R(3) + 24, 0);
    STFS(R(3) + 28, 0);
}

/* 0x8010F860: daEnEatCoin_c build (profile EN_EATCOIN, 315): new daEnEatCoin_c */
static void ec_build(GM_CTX) {
    I2_FN(0x8010F860u);
    R(3) = 1464;
    BL(0x8010F878u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        BL(0x8010F888u, hle___ct__5dEn_cFv);
        R(4) = 0x80320000u;
        R(3) = R(31) + 1316;
        R(4) = R(4) + 12200;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x8010F89Cu, hle___ct__16dHeapAllocator_cFv);
        R(0) = 0;
        gm_set_u32(R(31) + 1344, R(0));
        R(3) = R(31) + 1348;
        BL(0x8010F8ACu, hle___ct__Q23m3d5mdl_cFv);
    }
    R(3) = R(31);
}

/* 0x8010F8D0: daEnEatCoin_c::create (vtable 0x80322FA8 + 0x8) */
static void ec_create(GM_CTX) {
    I2_FN(0x8010F8D0u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(0) = R(0) & 0xFu;
    gm_set_u32(R(3) + 1460, R(0));
    BL(0x8010F8F4u, hle_fn_8010FB50);
    LFS(0, R(2) - 23832);
    R(0) = 2;
    gm_set_u8(R(31) + 877, R(0));
    R(4) = 0x80360000u;
    R(5) = R(13) - 22528;
    R(3) = R(31);
    STFS(R(31) + 220, 0);
    R(4) = R(4) - 32636;
    STFS(R(31) + 224, 0);
    STFS(R(31) + 228, 0);
    R(0) = (uint32_t)(int16_t)gm_u16(R(5) + 2);
    gm_set_u16(R(31) + 258, R(0));
    R(12) = gm_u32(R(31) + 96);
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x8010F934u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x8010F950: daEnEatCoin_c::execute (vtable 0x80322FA8 + 0x20) */
static void ec_execute(GM_CTX) {
    I2_FN(0x8010F950u);
    { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x8010F96Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x8010F980: daEnEatCoin_c::draw (vtable 0x80322FA8 + 0x2C) */
static void ec_draw(GM_CTX) {
    I2_FN(0x8010F980u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(3, R(3) + 180);
    LFS(2, R(3) + 176);
    LFS(1, R(3) + 172);
    LFS(0, R(3) + 228);
    LFS(4, R(3) + 224);
    LFS(5, R(3) + 220);
    STFS(sp + 28, 5);
    STFS(sp + 32, 4);
    STFS(sp + 36, 0);
    R(5) = (uint32_t)(int16_t)gm_u16(R(3) + 256);
    R(4) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 260);
    R(3) = R(3) + 1412;
    STFS(sp + 40, 1);
    STFS(sp + 44, 2);
    STFS(sp + 48, 3);
    gm_set_u16(sp + 20, R(5));
    gm_set_u16(sp + 22, R(4));
    gm_set_u16(sp + 24, R(0));
    BL(0x8010F9E4u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 22);
    R(3) = R(31) + 1412;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x8010F9F8u, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 20);
    R(3) = R(31) + 1412;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x8010FA0Cu, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 24);
    R(3) = R(31) + 1412;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x8010FA20u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 1412;
    BL(0x8010FA2Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = sp + 28;
    BL(0x8010FA38u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x8010FA44u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1348);
    R(3) = R(31) + 1348;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8010FA58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x8010FA70: daEnEatCoin_c::doDelete (vtable 0x80322FA8 + 0x14) */
static void ec_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x8010FA80: daEnEatCoin_c::(by use) virtual (vtable 0x80322FA8 + 0x90) */
static void ec_vf90(GM_CTX) {
    I2_FN(0x8010FA80u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(3) = R(4);
    R(12) = gm_u32(R(4) + 96);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x8010FAB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(30, gm_u8(R(3) + 0));
    R(3) = (uint32_t)(int8_t)R(30);
    BL(0x8010FABCu, hle_fn_80060250);
    R(4) = (uint32_t)(int8_t)R(30);
    R(3) = 100;
    BL(0x8010FAC8u, hle_addScore__9daPyMng_cFii);
    R(3) = (uint32_t)(int8_t)R(30);
    BL(0x8010FAD0u, hle_getRemotePlayer__6dAudioFi);
    NV_R(30, gm_u32(R(13) - 22816));
    NV_R(31, R(3));
    R(3) = sp + 8;
    R(4) = R(29) + 172;
    BL(0x8010FAE4u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(30);
    R(6) = R(31);
    R(5) = sp + 8;
    R(4) = 567;
    BL(0x8010FAF8u, hle_startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul);
    R(3) = R(29);
    BL(0x8010FB00u, hle_Delete__7fBase_cFv);
    R(3) = 1;
}

/* 0x8010FB20: daEnEatCoin_c::(by use) virtual (vtable 0x80322FA8 + 0x1E4) */
static void ec_vf1E4(GM_CTX) {
    hle_Delete__7fBase_cFv(ctx, base);
}

/* 0x8010FB30: daEnEatCoin_c::(by use) virtual (vtable 0x80322FA8 + 0x1EC) */
static void ec_vf1EC(GM_CTX) {
}

/* 0x8010FB40: daEnEatCoin_c::(by use) virtual (vtable 0x80322FA8 + 0x1E8) */
static void ec_vf1E8(GM_CTX) {
}

/* 0x8010FB50: (by use) */
static void ec_8010fb50(GM_CTX) {
    I2_FN(0x8010FB50u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(31, 0x80320000u);
    NV_R(31, (R(31) + 12096));
    NV_R(30, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(R(4) + 31816);
    R(4) = (uint32_t)-1;
    BL(0x8010FB8Cu, hle_createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl);
    R(3) = gm_u32(R(13) - 22088);
    R(5) = R(31) + 68;
    R(4) = R(31) + 88;
    R(3) = R(3) + 4;
    BL(0x8010FBA0u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(0) = gm_u32(R(30) + 1460);
    R(4) = R(31) + 56;
    gm_set_u32(R(30) + 1344, R(3));
    R(3) = R(30) + 1344;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x8010FBBCu, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(30) + 1348;
    R(4) = sp + 8;
    R(5) = R(30) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x8010FBDCu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(30) + 1348;
    BL(0x8010FBE4u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(30) + 1316;
    BL(0x8010FBECu, hle_adjustFrmHeap__16dHeapAllocator_cFv);
}

/* 0x8010FC10: daEnEatCoin_c::dtor (vtable 0x80322FA8 + 0x48) */
static void ec_dtor(GM_CTX) {
    I2_FN(0x8010FC10u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(4) = (uint32_t)-1;
        R(3) = R(3) + 1348;
        BL(0x8010FC40u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = (uint32_t)-1;
        BL(0x8010FC4Cu, hle___dt__16dHeapAllocator_cFv);
        R(3) = R(30);
        R(4) = 0;
        BL(0x8010FC58u, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8010FC68u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x8010FC90: the unit's static init */
static void ec_sinit(GM_CTX) {
    I2_FN(0x8010FC90u);
    gptr sp = gm_frame_sp;
    R(12) = 0x80320000u;
    R(12) = R(12) + 12096;
    R(5) = R(12) + 744;
    R(4) = R(12) + 756;
    R(3) = R(12) + 768;
    NV_R(30, (R(12) + 780));
    R(11) = gm_u32(R(12) + 744);
    R(10) = gm_u32(R(5) + 4);
    R(9) = gm_u32(R(5) + 8);
    R(8) = gm_u32(R(12) + 756);
    R(7) = gm_u32(R(4) + 4);
    R(6) = gm_u32(R(4) + 8);
    R(5) = gm_u32(R(12) + 768);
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
    BL(0x8010FD10u, hle_fn_8010FE80);
    NV_R(29, 0x80370000u);
    NV_R(28, R(3));
    R(4) = R(30);
    R(3) = R(29) + 20676;
    BL(0x8010FD24u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 20676;
    NV_R(30, gm_u32(sp + 32));
    NV_R(31, gm_u32(sp + 36));
    R(6) = 0x80320000u;
    R(12) = gm_u32(sp + 40);
    R(6) = R(6) + 12908;
    R(11) = gm_u32(sp + 20);
    R(4) = 0x80110000u;
    R(10) = gm_u32(sp + 24);
    R(5) = 0x80370000u;
    R(9) = gm_u32(sp + 28);
    R(4) = R(4) - 480;
    R(8) = gm_u32(sp + 8);
    R(5) = R(5) + 20664;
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
    gm_set_u32(R(29) + 20676, R(6));
    gm_set_u32(R(3) + 48, R(28));
    BL(0x8010FD94u, __register_global_object_802DC780);
}

/* 0x8010FE80: (by use) */
static void ec_8010fe80(GM_CTX) {
    R(3) = 0x80360000u;
    R(3) = R(3) - 32508;
}

/* 0x80110170: daEnHatenaBalloon_c build (profile EN_HATENA_BALLOON, 221): new daEnHatenaBalloon_c */
static void hb_build(GM_CTX) {
    I2_FN(0x80110170u);
    gptr sp = gm_frame_sp;
    R(3) = 2208;
    BL(0x8011018Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(27, R(3));
    if (!(CR_BIT(ctx, 2))) {
        BL(0x8011019Cu, hle___ct__5dEn_cFv);
        R(4) = 0x80320000u;
        R(3) = R(27) + 1316;
        R(4) = R(4) + 13160;
        gm_set_u32(R(27) + 96, R(4));
        BL(0x801101B0u, hle___ct__16dHeapAllocator_cFv);
        NV_R(28, 0);
        gm_set_u32(R(27) + 1344, R(28));
        R(3) = R(27) + 1348;
        BL(0x801101C0u, hle___ct__Q23m3d5mdl_cFv);
        R(3) = R(27) + 1412;
        BL(0x801101C8u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(30, (R(27) + 1476));
        R(3) = R(30);
        BL(0x801101D4u, hle___ct__Q23m3d6fanm_cFv);
        NV_R(29, 0x80300000u);
        NV_R(26, (R(27) + 1532));
        NV_R(29, (R(29) + 13320));
        gm_set_u32(R(30) + 0, R(29));
        R(3) = R(26);
        BL(0x801101ECu, hle___ct__Q23m3d6fanm_cFv);
        gm_set_u32(R(26) + 0, R(29));
        NV_R(30, 0x80330000u);
        NV_R(30, (R(30) - 27176));
        R(3) = R(27) + 1600;
        gm_set_u32(R(27) + 1588, R(30));
        gm_set_u32(R(27) + 1592, R(28));
        gm_set_u32(R(27) + 1596, R(28));
        BL(0x8011020Cu, hle___ct__12mAllocator_cFv);
        NV_R(31, 0x80330000u);
        R(3) = R(27) + 1644;
        NV_R(31, (R(31) - 27320));
        gm_set_u32(R(27) + 1588, R(31));
        gm_set_u32(R(27) + 1628, R(28));
        gm_set_u32(R(27) + 1632, R(30));
        gm_set_u32(R(27) + 1636, R(28));
        gm_set_u32(R(27) + 1640, R(28));
        BL(0x80110230u, hle___ct__12mAllocator_cFv);
        gm_set_u32(R(27) + 1632, R(31));
        R(3) = R(27) + 1688;
        gm_set_u32(R(27) + 1672, R(28));
        gm_set_u32(R(27) + 1676, R(30));
        gm_set_u32(R(27) + 1680, R(28));
        gm_set_u32(R(27) + 1684, R(28));
        BL(0x8011024Cu, hle___ct__12mAllocator_cFv);
        R(3) = 0x80330000u;
        R(3) = R(3) - 27272;
        gm_set_u32(R(27) + 1676, R(3));
        R(3) = R(27) + 1720;
        gm_set_u32(R(27) + 1716, R(28));
        BL(0x80110264u, hle___ct__Q23m3d5mdl_cFv);
        NV_R(26, (R(27) + 1784));
        R(3) = R(26);
        BL(0x80110270u, hle___ct__Q23m3d6fanm_cFv);
        gm_set_u32(R(26) + 0, R(29));
        R(3) = R(27) + 1852;
        gm_set_u32(R(27) + 1840, R(30));
        gm_set_u32(R(27) + 1844, R(28));
        gm_set_u32(R(27) + 1848, R(28));
        BL(0x80110288u, hle___ct__12mAllocator_cFv);
        gm_set_u32(R(27) + 1840, R(31));
        R(3) = R(27) + 2100;
        gm_set_u32(R(27) + 1880, R(28));
        BL(0x80110298u, hle_fn_8016A740);
        R(3) = 0x80310000u;
        LFS(0, R(2) - 23824);
        R(3) = R(3) + 30816;
        gm_set_u32(R(27) + 2128, R(3));
        STFS(R(27) + 2144, 0);
        gm_set_u32(R(27) + 2148, R(28));
        gm_set_u32(R(27) + 2152, R(28));
    }
    R(11) = sp + 32;
    R(3) = R(27);
}

/* 0x801102D0: daEnHatenaBalloon_c::create (vtable 0x80323368 + 0x8) */
static void hb_create(GM_CTX) {
    I2_FN(0x801102D0u);
    gptr sp = gm_frame_sp;
    R(9) = 1;
    NV_R(31, 0x80370000u);
    NV_R(31, (R(31) + 20728));
    R(6) = R(31) + 384;
    R(5) = R(31) + 396;
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 4);
    gm_set_u8(R(3) + 2082, R(9));
    R(0) = rotl32(R(4), 24) & 0xFu;
    CR0(ctx, R(0));
    R(8) = R(4) & 0xFu;
    R(7) = rotl32(R(4), 28) & 0xFu;
    gm_set_u32(R(3) + 2064, R(8));
    R(4) = R(31) + 408;
    gm_set_u32(R(3) + 2068, R(7));
    gm_set_u32(R(3) + 2028, R(0));
    LFS(0, R(6) + 8);
    LFS(1, R(6) + 4);
    LFS(2, R(31) + 384);
    LFS(3, R(5) + 8);
    LFS(4, R(5) + 4);
    LFS(5, R(31) + 396);
    LFS(6, R(4) + 8);
    LFS(7, R(4) + 4);
    LFS(8, R(31) + 408);
    STFS(sp + 8, 2);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    STFS(sp + 20, 5);
    STFS(sp + 24, 4);
    STFS(sp + 28, 3);
    STFS(sp + 32, 8);
    STFS(sp + 36, 7);
    STFS(sp + 40, 6);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(8);
        BL(0x80110378u, hle_getPlayer__9daPyMng_cFi);
        R(12) = gm_u32(R(3) + 96);
        R(4) = (uint32_t)-1;
        R(12) = gm_u32(R(12) + 232);
        ctx->ctr = R(12);
        { ctx->lr = 0x8011038Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(3) = R(9);
    }
    R(0) = R(3) & 0xFFu;
    R(6) = sp + 8;
    R(0) = (uint32_t)((int32_t)R(0) * 12);
    R(5) = sp + 12;
    R(4) = sp + 16;
    R(3) = R(30);
    LFS(2, R(6) + R(0));
    LFS(1, R(5) + R(0));
    LFS(0, R(4) + R(0));
    STFS(R(30) + 2004, 2);
    STFS(R(30) + 2008, 1);
    STFS(R(30) + 2012, 0);
    BL(0x801103C8u, hle_fn_80111850);
    R(12) = gm_u32(R(30) + 2128);
    R(3) = R(30) + 2128;
    R(4) = R(30) + 2100;
    R(5) = 2;
    R(12) = gm_u32(R(12) + 8);
    ctx->ctr = R(12);
    { ctx->lr = 0x801103E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u32(R(30) + 2028);
    if (CMPS(R(0), 1) == 0) {
        R(0) = gm_u32(R(30) + 288);
        R(3) = 0;
        LFS(0, R(2) - 23820);
        R(0) = R(0) | 0x20u;
        STFS(R(30) + 1956, 0);
        STFS(R(30) + 1960, 0);
        STFS(R(30) + 1964, 0);
        gm_set_u8(R(30) + 2060, R(3));
        gm_set_u32(R(30) + 288, R(0));
    }
    LFS(0, R(2) - 23820);
    R(5) = 0x802F0000u;
    STFS(R(30) + 220, 0);
    R(4) = R(5) + 19312;
    R(0) = gm_u32(R(30) + 2028);
    R(6) = (uint32_t)-1;
    STFS(R(30) + 224, 0);
    R(3) = 0;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    LFS(2, R(2) - 23816);
    STFS(R(30) + 228, 0);
    LFS(1, R(2) - 23812);
    LFS(3, R(13) - 25608);
    LFS(0, R(2) - 23824);
    LFS(6, R(4) + 4);
    LFS(7, R(5) + 19312);
    LFS(4, R(4) + 12);
    LFS(5, R(4) + 8);
    STFS(R(30) + 276, 3);
    STFS(R(30) + 244, 2);
    STFS(R(30) + 248, 1);
    STFS(R(30) + 252, 0);
    gm_set_u8(R(30) + 2079, R(6));
    STFS(R(30) + 800, 7);
    STFS(R(30) + 804, 6);
    STFS(R(30) + 792, 5);
    STFS(R(30) + 796, 4);
    gm_set_u8(R(30) + 877, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(30) + 2064);
        BL(0x80110490u, hle_getPlayer__9daPyMng_cFi);
        LFS(0, R(2) - 23808);
        R(0) = 1;
        STFS(R(30) + 180, 0);
        gm_set_u8(R(30) + 2081, R(0));
        R(0) = gm_u8(R(3) + 911);
        if (CMPS(R(0), 0) == 0 && (LFS(1, R(3) + 180), LFS(0, R(2) - 23824), (cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0)))) {
            R(0) = 2;
            gm_set_u8(R(30) + 2081, R(0));
        }
    } else {
        R(0) = 1;
        gm_set_u8(R(30) + 2081, R(0));
    }
    R(3) = 0x20000u;
    R(4) = 0x80000000u;
    NV_R(29, (R(4) + 1));
    R(11) = 28672;
    R(12) = (uint32_t)-28672;
    R(9) = R(3) - 12288;
    R(0) = R(3) - 32768;
    R(10) = 12288;
    R(8) = 20480;
    gm_set_u32(R(30) + 1884, R(29));
    R(4) = R(30);
    R(3) = R(30) + 492;
    gm_set_u32(R(30) + 1888, R(12));
    R(5) = R(30) + 1884;
    R(6) = R(30) + 1900;
    R(7) = R(30) + 1916;
    gm_set_u32(R(30) + 1892, R(11));
    gm_set_u32(R(30) + 1896, R(10));
    gm_set_u32(R(30) + 1900, R(29));
    gm_set_u32(R(30) + 1904, R(12));
    gm_set_u32(R(30) + 1908, R(11));
    gm_set_u32(R(30) + 1912, R(9));
    gm_set_u32(R(30) + 1916, R(29));
    gm_set_u32(R(30) + 1920, R(8));
    gm_set_u32(R(30) + 1924, R(0));
    gm_set_u32(R(30) + 1928, R(11));
    BL(0x8011053Cu, hle_set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c);
    R(5) = 0x802F0000u;
    R(4) = R(30);
    R(3) = R(30) + 328;
    R(5) = R(5) + 19328;
    BL(0x80110550u, hle_ActivePhysics_InitWithStruct);
    R(0) = gm_u32(R(30) + 2028);
    R(5) = 0;
    R(4) = gm_u8(R(30) + 2081);
    R(3) = 4;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(0) = 1;
    gm_set_u8(R(30) + 488, R(5));
    gm_set_u8(R(30) + 487, R(4));
    gm_set_u32(R(30) + 1304, R(3));
    gm_set_u8(R(30) + 486, R(0));
    gm_set_u32(R(30) + 2172, R(5));
    gm_set_u32(R(30) + 2048, R(5));
    gm_set_u8(R(30) + 2176, R(5));
    gm_set_u8(R(30) + 2177, R(5));
    if (CR_BIT(ctx, 2) && (R(0) = gm_u32(R(30) + 2068), CMPU(R(0), 0x2u) == 0)) {
        R(0) = 40;
        gm_set_u32(R(30) + 2044, R(0));
    }
    R(12) = gm_u32(R(30) + 96);
    R(3) = R(30);
    R(4) = R(31) + 16;
    R(12) = gm_u32(R(12) + 212);
    ctx->ctr = R(12);
    { ctx->lr = 0x801105B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x801105E0: daEnHatenaBalloon_c::execute (vtable 0x80323368 + 0x20) */
static void hb_execute(GM_CTX) {
    I2_FN(0x801105E0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = gm_u16(R(3) + 2072);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u16(R(3) + 2072, R(0));
    }
    R(4) = gm_u8(R(3) + 2075);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u8(R(3) + 2075, R(0));
    }
    R(4) = gm_u32(R(3) + 2044);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 2044, R(0));
    }
    R(4) = gm_u32(R(3) + 2048);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 2048, R(0));
    }
    R(4) = gm_u32(R(3) + 2056);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 2056, R(0));
    }
    R(3) = R(31);
    BL(0x80110664u, hle_fn_80111F90);
    R(3) = gm_u32(R(13) - 22384);
    R(0) = gm_u32(R(3) + 348);
    if (CMPS(R(0), 0) != 0) {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80110688u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        NV_R(30, 0x80370000u);
        R(4) = R(30) + 20936;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x801106A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        if (CMPS(R(0), 0) == 0) {
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(4) = R(30) + 20936;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x801106C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = R(31);
    BL(0x801106D0u, hle_fn_80111E50);
    R(0) = R(3) & 0xFFu;
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(31) + 1348);
        R(3) = R(31) + 1348;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x801106ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1676);
        R(3) = R(31) + 1676;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80110700u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1412);
        R(3) = R(31) + 1412;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80110714u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u32(R(31) + 2028);
        if (CMPS(R(0), 1) == 0) {
            R(12) = gm_u32(R(31) + 1720);
            R(3) = R(31) + 1720;
            R(12) = gm_u32(R(12) + 28);
            ctx->ctr = R(12);
            { ctx->lr = 0x80110734u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80110748u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u32(R(31) + 2172);
        { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
        CR0(ctx, R(0));
        gm_set_u32(R(31) + 2172, R(0));
        if (CR_BIT(ctx, 0)) {
            R(0) = 0;
            gm_set_u32(R(31) + 2172, R(0));
        }
    }
    R(3) = R(31);
    BL(0x80110768u, hle_fn_80110B60);
    LFS(1, R(31) + 176);
    R(3) = R(31) + 2128;
    LFS(0, R(13) - 25592);
    LFS(3, R(13) - 25596);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
    LFS(2, R(31) + 172);
    LFS(0, R(2) - 23804);
    STFS(R(31) + 2132, 2);
    STFS(R(31) + 2136, 1);
    STFS(R(31) + 2140, 0);
    STFS(R(31) + 2144, 3);
    R(12) = gm_u32(R(31) + 2128);
    STFS(sp + 8, 2);
    R(12) = gm_u32(R(12) + 12);
    STFS(sp + 12, 1);
    STFS(sp + 16, 0);
    ctx->ctr = R(12);
    { ctx->lr = 0x801107B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x801107D0: daEnHatenaBalloon_c::(by use) virtual (vtable 0x80323368 + 0x30) */
static void hb_vf30(GM_CTX) {
    I2_FN(0x801107D0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 2082);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(3) + 2028);
        if (CMPS(R(0), 0) == 0) {
            R(3) = gm_u32(R(3) + 2064);
            BL(0x80110808u, hle_getPlayer__9daPyMng_cFi);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(31, R(3));
            if (!CR_BIT(ctx, 2) && (R(4) = 83, BL(0x8011081Cu, hle_testFlag__10daPlBase_cFi), CMPS(R(3), 0) != 0)) {
                LFS(2, R(30) + 180);
                R(3) = R(31);
                LFS(0, R(2) - 23796);
                R(4) = sp + 20;
                LFS(3, R(30) + 176);
                LFS(1, R(2) - 23800);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
                LFS(2, R(30) + 172);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d + ctx->f[1].d);
                STFS(sp + 20, 2);
                STFS(sp + 24, 1);
                STFS(sp + 28, 0);
                BL(0x80110870u, hle_fn_801386B0);
            } else {
                R(3) = R(30);
                R(4) = 1;
                BL(0x80110830u, hle_Delete__13dStageActor_cFUc);
                R(3) = R(30);
                BL(0x80110838u, hle_AlwaysDrawFlag);
                return;
            }
        } else {
            LFS(2, R(3) + 180);
            R(4) = sp + 8;
            LFS(0, R(2) - 23796);
            LFS(3, R(3) + 176);
            LFS(1, R(2) - 23792);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
            LFS(2, R(3) + 172);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d + ctx->f[1].d);
            STFS(sp + 8, 2);
            STFS(sp + 12, 1);
            STFS(sp + 16, 0);
            BL(0x801108A4u, hle_fn_80111C70);
        }
    }
    R(3) = R(30);
    BL(0x801108ACu, hle_AlwaysDrawFlag);
}

/* 0x801108D0: daEnHatenaBalloon_c::draw (vtable 0x80323368 + 0x2C) */
static void hb_draw(GM_CTX) {
    I2_FN(0x801108D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2028);
    if (CMPS(R(0), 1) == 0) {
        { uint32_t ea_ = R(3) + 1720; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80110900u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    LFS(1, R(31) + 180);
    LFS(2, R(31) + 176);
    LFS(0, R(31) + 172);
    STFS(sp + 40, 0);
    LFS(0, R(2) - 23824);
    STFS(sp + 44, 2);
    STFS(sp + 48, 1);
    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 256);
    gm_set_u16(sp + 32, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 258);
    gm_set_u16(sp + 34, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 260);
    gm_set_u16(sp + 36, R(0));
    LFS(3, R(31) + 1988);
    cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d);
    R(0) = ctx->cr;
    R(0) = rotl32(R(0), 3) & 0x1u;
    R(0) = R(0) ^ 0x1u;
    R(0) = cntlzw(R(0));
    R(0) = rotl32(R(0), 27) & 0x7FFFFFFu;
    if (CMPS(R(0), 0) != 0) {
        LFS(3, R(31) + 1992);
    }
    LFS(2, sp + 40);
    R(3) = sp + 40;
    LFS(1, sp + 44);
    R(4) = sp + 32;
    LFS(0, R(2) - 23788);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[3].d);
    R(5) = 1;
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    STFS(sp + 40, 2);
    STFS(sp + 44, 0);
    BL(0x80110984u, hle_fn_80064AF0);
    LFS(3, sp + 48);
    R(3) = R(31) + 124;
    LFS(2, sp + 44);
    LFS(1, sp + 40);
    BL(0x80110998u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 34);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 28, R(0));
    R(4) = sp + 28;
    BL(0x801109ACu, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 32);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 24, R(0));
    R(4) = sp + 24;
    BL(0x801109C0u, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 36);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 20, R(0));
    R(4) = sp + 20;
    BL(0x801109D4u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 124;
    BL(0x801109E0u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1348;
    R(4) = R(31) + 220;
    BL(0x801109ECu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1348;
    R(4) = 0;
    BL(0x801109F8u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(31) + 1348;
    R(5) = sp + 104;
    R(4) = 0;
    BL(0x80110A08u, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(2, sp + 148);
    R(3) = R(31) + 1348;
    LFS(1, sp + 132);
    LFS(0, sp + 116);
    STFS(R(31) + 1932, 0);
    STFS(R(31) + 1936, 1);
    STFS(R(31) + 1940, 2);
    R(12) = gm_u32(R(31) + 1348);
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80110A34u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(1, R(31) + 2000);
    R(3) = sp + 56;
    LFS(0, R(2) - 23796);
    LFS(2, sp + 44);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[1].d - ctx->f[0].d);
    LFS(1, sp + 40);
    STFS(sp + 48, 3);
    BL(0x80110A54u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 34);
    R(3) = sp + 56;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80110A68u, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 32);
    R(3) = sp + 56;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80110A7Cu, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 36);
    R(3) = sp + 56;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80110A90u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1412;
    R(4) = sp + 56;
    BL(0x80110A9Cu, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1412;
    R(4) = R(31) + 220;
    BL(0x80110AA8u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1412;
    R(4) = 0;
    BL(0x80110AB4u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(12) = gm_u32(R(31) + 1412);
    R(3) = R(31) + 1412;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80110AC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 2128);
    R(3) = R(31) + 2128;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x80110ADCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80110B00: daEnHatenaBalloon_c::doDelete (vtable 0x80323368 + 0x14) */
static void hb_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80110B10: (by use) */
static void hb_80110b10(GM_CTX) {
    LFS(3, R(2) - 23784);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[3].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (!CR_BIT(ctx, 2) && (LFS(0, R(2) - 23824), (cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), !CR_BIT(ctx, 0)))) {
        cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[3].d);
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2) && (cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d), !CR_BIT(ctx, 0))) {
            R(3) = gm_u8(R(3) + 911);
            hle_checkWireNet__5dBc_cFffUc(ctx, base);
        } else {
            R(3) = 0;
        }
    } else {
        R(3) = 0;
    }
}

/* 0x80110B60: (by use) */
static void hb_80110b60(GM_CTX) {
    I2_FN(0x80110B60u);
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 911);
    if (CMPU(R(0), 0x1u) == 0) {
        R(0) = 3;
        gm_set_u8(R(3) + 487, R(0));
    } else {
        LFS(2, R(3) + 356);
        NV_R(31, 0);
        LFS(1, R(3) + 172);
        LFS(3, R(3) + 360);
        LFS(0, R(3) + 176);
        ctx->f[30].d = ctx->ps1[30] = frsp(ctx->f[1].d + ctx->f[2].d);
        LFS(31, R(3) + 368);
        ctx->f[29].d = ctx->ps1[29] = frsp(ctx->f[0].d + ctx->f[3].d);
        ctx->f[1].u = ctx->f[30].u;
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[29].d + ctx->f[31].d);
        BL(0x80110BD4u, hle_fn_80110B10);
        if (CMPS(R(3), 0) != 0) {
            NV_R(31, 1);
        }
        ctx->f[1].u = ctx->f[30].u;
        R(3) = R(30);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[29].d - ctx->f[31].d);
        BL(0x80110BF0u, hle_fn_80110B10);
        if (CMPS(R(3), 0) != 0 && CMPS(R(31), 0) == 0) {
            NV_R(31, 1);
        }
        ctx->f[2].u = ctx->f[29].u;
        R(3) = R(30);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[30].d - ctx->f[30].d);
        BL(0x80110C14u, hle_fn_80110B10);
        if (CMPS(R(3), 0) != 0 && CMPS(R(31), 0) == 0) {
            NV_R(31, 1);
        }
        ctx->f[2].u = ctx->f[29].u;
        R(3) = R(30);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[30].d + ctx->f[30].d);
        BL(0x80110C38u, hle_fn_80110B10);
        if (CMPS(R(3), 0) != 0 && CMPS(R(31), 0) == 0) {
            NV_R(31, 1);
        }
        if (CMPS(R(31), 0) != 0) {
            R(0) = gm_u8(R(30) + 2081);
            gm_set_u8(R(30) + 487, R(0));
        } else {
            R(0) = 3;
            gm_set_u8(R(30) + 487, R(0));
        }
    }
}

/* 0x80110CA0: (by use) */
static void hb_80110ca0(GM_CTX) {
    I2_FN(0x80110CA0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(5));
    NV_R(29, R(3));
    R(0) = gm_u8(R(5) + 911);
    if (CMPS(R(0), 0) == 0) {
        LFS(1, R(4) + 180);
        LFS(0, R(2) - 23824);
        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), !CR_BIT(ctx, 1)) || (R(0) = gm_u8(R(5) + 2081), CMPU(R(0), 0x2u) != 0)) {
            LFS(1, R(4) + 180);
            LFS(0, R(2) - 23824);
            if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0)) && (R(0) = gm_u8(R(5) + 2081), CMPU(R(0), 0x1u) == 0)) {
                R(3) = gm_u32(R(4) + 4312);
                R(0) = R(3) & 0x20000u;
                if (CMPS(R(0), 0) == 0 && (R(0) = R(3) & 0x40000u, CMPS(R(0), 0) == 0) && (R(0) = R(3) & 0x80000u, CMPS(R(0), 0) == 0)) {
                    R(0) = R(3) & 0x100000u;
                    if (CMPS(R(0), 0) != 0) {
                        return;
                    }
                } else {
                    return;
                }
            }
            R(0) = gm_u32(R(5) + 2048);
            if (CMPS(R(0), 0) == 0) {
                R(3) = sp + 20;
                BL(0x80110D44u, hle_Actor_GetVec3WithValuesAdded);
                R(12) = gm_u32(R(31) + 96);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 108);
                ctx->ctr = R(12);
                { ctx->lr = 0x80110D58u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u8(R(3) + 0);
                R(4) = R(30);
                R(3) = sp + 8;
                R(6) = sp + 20;
                R(5) = (uint32_t)(int8_t)R(0);
                BL(0x80110D70u, hle_fn_801117A0);
                LFS(0, sp + 8);
                STFS(R(29) + 1968, 0);
                LFS(0, R(2) - 23780);
                LFS(1, sp + 12);
                STFS(R(29) + 1972, 1);
                LFS(1, sp + 16);
                STFS(R(29) + 1976, 1);
                R(3) = gm_u32(R(13) - 22848);
                LFS(2, R(3) + 68);
                if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[2].d), !CR_BIT(ctx, 2)) && (LFS(1, R(2) - 23792), LFS(0, R(29) + 172), ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d), cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[2].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2))), CR_BIT(ctx, 2))) {
                    LFS(0, R(2) - 23788);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
                    STFS(R(29) + 1968, 0);
                    return;
                } else {
                    return;
                }
            } else {
                return;
            }
        }
        R(3) = gm_u32(R(4) + 4312);
        R(0) = R(3) & 0x20000u;
        if (CMPS(R(0), 0) == 0 && (R(0) = R(3) & 0x40000u, CMPS(R(0), 0) == 0) && (R(0) = R(3) & 0x80000u, CMPS(R(0), 0) == 0)) {
            R(0) = R(3) & 0x100000u;
            if (CMPS(R(0), 0) != 0) {
                return;
            }
        } else {
            return;
        }
    }
    R(0) = gm_u32(R(5) + 2048);
    if (CMPS(R(0), 0) == 0) {
        R(3) = sp + 20;
        BL(0x80110D44u, hle_Actor_GetVec3WithValuesAdded);
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x80110D58u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(4) = R(30);
        R(3) = sp + 8;
        R(6) = sp + 20;
        R(5) = (uint32_t)(int8_t)R(0);
        BL(0x80110D70u, hle_fn_801117A0);
        LFS(0, sp + 8);
        STFS(R(29) + 1968, 0);
        LFS(0, R(2) - 23780);
        LFS(1, sp + 12);
        STFS(R(29) + 1972, 1);
        LFS(1, sp + 16);
        STFS(R(29) + 1976, 1);
        R(3) = gm_u32(R(13) - 22848);
        LFS(2, R(3) + 68);
        if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[2].d), !CR_BIT(ctx, 2)) && (LFS(1, R(2) - 23792), LFS(0, R(29) + 172), ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d), cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[2].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2))), CR_BIT(ctx, 2))) {
            LFS(0, R(2) - 23788);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
            STFS(R(29) + 1968, 0);
        }
    }
}

/* 0x80110DE0: daEnHatenaBalloon_c::(by use) virtual (vtable 0x80323368 + 0xF8) */
static void hb_vfF8(GM_CTX) {
    I2_FN(0x80110DE0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(5));
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 2172);
    if (CMPS(R(0), 0) <= 0 && (R(0) = gm_u8(R(3) + 2176), CMPS(R(0), 0) == 0)) {
        NV_R(31, gm_u32(R(4) + 4));
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80110E30u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = 0x80370000u;
        R(4) = R(4) + 21064;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80110E48u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        if (CMPS(R(0), 0) == 0) {
            NV_R(30, gm_u32(R(30) + 4));
            R(3) = R(29);
            R(5) = R(31);
            R(4) = R(30);
            BL(0x80110E6Cu, hle_fn_80110CA0);
            R(4) = R(30);
            R(3) = sp + 8;
            BL(0x80110E78u, hle_Actor_GetVec3WithValuesAdded);
            LFS(0, sp + 8);
            R(0) = 1;
            STFS(R(29) + 2160, 0);
            LFS(0, sp + 12);
            STFS(R(29) + 2164, 0);
            LFS(0, sp + 16);
            STFS(R(29) + 2168, 0);
            gm_set_u8(R(29) + 2156, R(0));
        }
    }
}

/* 0x80110EC0: daEnHatenaBalloon_c::(by use) virtual (vtable 0x80323368 + 0xFC) */
static void hb_vfFC(GM_CTX) {
    I2_FN(0x80110EC0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(5));
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 2172);
    if (CMPS(R(0), 0) <= 0 && (R(0) = gm_u8(R(3) + 2176), CMPS(R(0), 0) == 0)) {
        NV_R(31, gm_u32(R(4) + 4));
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80110F10u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = 0x80370000u;
        R(4) = R(4) + 21064;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80110F28u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        if (CMPS(R(0), 0) == 0 && (NV_R(30, gm_u32(R(30) + 4)), R(0) = gm_u32(R(30) + 5412), CMPS(R(0), 0) != 0)) {
            R(3) = R(29);
            R(4) = R(30);
            R(5) = R(31);
            BL(0x80110F58u, hle_fn_80110CA0);
            R(4) = R(30);
            R(3) = sp + 8;
            BL(0x80110F64u, hle_Actor_GetVec3WithValuesAdded);
            LFS(0, sp + 8);
            R(0) = 1;
            STFS(R(29) + 2160, 0);
            LFS(0, sp + 12);
            STFS(R(29) + 2164, 0);
            LFS(0, sp + 16);
            STFS(R(29) + 2168, 0);
            gm_set_u8(R(29) + 2156, R(0));
        }
    }
}

/* 0x80110FA0: daEnHatenaBalloon_c::(by use) virtual (vtable 0x80323368 + 0xF4) */
static void hb_vfF4(GM_CTX) {
    I2_FN(0x80110FA0u);
    gptr sp = gm_frame_sp;
    NV_R(28, R(3));
    NV_R(30, gm_u32(R(5) + 4));
    NV_R(29, gm_u32(R(4) + 4));
    R(0) = gm_u16(R(30) + 8);
    if (CMPU(R(0), 0xDDu) == 0) {
        LFS(2, R(29) + 176);
        R(3) = sp + 8;
        LFS(5, R(30) + 176);
        LFS(3, R(29) + 172);
        LFS(6, R(30) + 172);
        ctx->f[7].d = ctx->ps1[7] = frsp(ctx->f[2].d - ctx->f[5].d);
        LFS(1, R(29) + 180);
        LFS(4, R(30) + 180);
        ctx->f[8].d = ctx->ps1[8] = frsp(ctx->f[3].d - ctx->f[6].d);
        LFS(0, R(2) - 23824);
        STFS(sp + 32, 3);
        STFS(sp + 36, 2);
        STFS(sp + 40, 1);
        STFS(sp + 20, 6);
        STFS(sp + 24, 5);
        STFS(sp + 28, 4);
        STFS(sp + 8, 8);
        STFS(sp + 12, 7);
        STFS(sp + 16, 0);
        BL(0x8011102Cu, PSVECMag_801C14C0);
        LFS(0, R(2) - 23824);
        ctx->f[31].u = ctx->f[1].u;
        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
            R(3) = sp + 8;
            BL(0x80111044u, hle_fn_80170980);
        } else {
            R(4) = 0x80370000u;
            R(3) = R(4) + 32212;
            LFS(2, R(4) + 32212);
            LFS(1, R(3) + 4);
            LFS(0, R(3) + 8);
            STFS(sp + 8, 2);
            STFS(sp + 12, 1);
            STFS(sp + 16, 0);
        }
        LFS(0, R(2) - 23776);
        if ((cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d), !CR_BIT(ctx, 1))) {
            R(12) = gm_u32(R(29) + 916);
            R(3) = R(29) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x80111088u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            NV_R(31, 0x80370000u);
            R(4) = R(31) + 21064;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x801110A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            if (CMPS(R(0), 0) != 0) {
                R(12) = gm_u32(R(30) + 916);
                R(3) = R(30) + 916;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x801110C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = R(31) + 21064;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x801110D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                if (CMPS(R(0), 0) != 0) {
                    LFS(2, R(2) - 23772);
                    R(4) = 0x80370000u;
                    LFS(1, sp + 12);
                    R(0) = 0;
                    LFS(0, sp + 16);
                    R(3) = R(29);
                    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[2].d);
                    LFS(3, sp + 8);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[2].d);
                    R(4) = R(4) + 20872;
                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d * ctx->f[2].d);
                    STFS(sp + 12, 1);
                    STFS(sp + 16, 0);
                    STFS(sp + 8, 2);
                    STFS(R(29) + 232, 2);
                    LFS(0, sp + 12);
                    STFS(R(29) + 236, 0);
                    LFS(0, sp + 16);
                    STFS(R(29) + 240, 0);
                    gm_set_u8(R(28) + 2156, R(0));
                    R(12) = gm_u32(R(29) + 96);
                    R(12) = gm_u32(R(12) + 212);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80111148u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            } else {
                LFS(2, R(2) - 23820);
                LFS(1, sp + 12);
                LFS(0, sp + 16);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[2].d);
                LFS(3, sp + 8);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[2].d);
                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d * ctx->f[2].d);
                STFS(sp + 12, 1);
                STFS(sp + 16, 0);
                STFS(sp + 8, 2);
                STFS(R(29) + 232, 2);
                LFS(0, sp + 12);
                STFS(R(29) + 236, 0);
                LFS(0, sp + 16);
                STFS(R(29) + 240, 0);
            }
        }
    }
}

/* 0x801111B0: daEnHatenaBalloon_c::(by use) virtual (vtable 0x80323368 + 0x130) */
static void hb_vf130(GM_CTX) {
    I2_FN(0x801111B0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(5));
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 2172);
    if (CMPS(R(0), 0) <= 0 && (R(0) = gm_u8(R(3) + 2176), CMPS(R(0), 0) == 0)) {
        NV_R(31, gm_u32(R(4) + 4));
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x80111200u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = 0x80370000u;
        R(4) = R(4) + 21064;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x80111218u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        if (CMPS(R(0), 0) == 0) {
            R(4) = gm_u32(R(30) + 4);
            R(3) = R(29);
            R(5) = R(31);
            BL(0x80111238u, hle_fn_80110CA0);
            R(4) = gm_u32(R(30) + 4);
            R(3) = sp + 8;
            BL(0x80111244u, hle_Actor_GetVec3WithValuesAdded);
            LFS(0, sp + 8);
            R(0) = 1;
            STFS(R(29) + 2160, 0);
            LFS(0, sp + 12);
            STFS(R(29) + 2164, 0);
            LFS(0, sp + 16);
            STFS(R(29) + 2168, 0);
            gm_set_u8(R(29) + 2156, R(0));
        }
    }
    R(3) = 1;
}

/* 0x80111290: daEnHatenaBalloon_c::(by use) virtual (vtable 0x80323368 + 0x138) */
static void hb_vf138(GM_CTX) {
    R(3) = 1;
}

/* 0x801112A0: daEnHatenaBalloon_c::(by use) virtual (vtable 0x80323368 + 0x128) */
static void hb_vf128(GM_CTX) {
    I2_FN(0x801112A0u);
    BL(0x801112B0u, hle_fn_80111580);
    R(3) = 1;
}

/* 0x801112D0: daEnHatenaBalloon_c::(by use) virtual (vtable 0x80323368 + 0x134) */
static void hb_vf134(GM_CTX) {
    hle_fn_801111B0(ctx, base);
}

/* 0x801112E0: daEnHatenaBalloon_c::(by use) virtual (vtable 0x80323368 + 0x100) */
static void hb_vf100(GM_CTX) {
    I2_FN(0x801112E0u);
    BL(0x801112F0u, hle_fn_80111580);
    R(3) = 1;
}

/* 0x80111310: daEnHatenaBalloon_c::(by use) virtual (vtable 0x80323368 + 0x108) */
static void hb_vf108(GM_CTX) {
    I2_FN(0x80111310u);
    BL(0x80111320u, hle_fn_80111580);
    R(3) = 1;
}

/* 0x80111340: daEnHatenaBalloon_c::(by use) virtual (vtable 0x80323368 + 0x10C) */
static void hb_vf10C(GM_CTX) {
    I2_FN(0x80111340u);
    BL(0x80111350u, hle_fn_80111580);
    R(3) = 1;
}

/* 0x80111370: daEnHatenaBalloon_c::(by use) virtual (vtable 0x80323368 + 0x12C) */
static void hb_vf12C(GM_CTX) {
    I2_FN(0x80111370u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    NV_R(31, gm_u32(R(5) + 4));
    NV_R(30, gm_u32(R(4) + 4));
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x801113A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = 0x80350000u;
    R(4) = R(4) + 11700;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x801113C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x801113ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(0) = (uint32_t)(int8_t)R(0);
        if (CMPS(R(0), -1) == 0) {
            R(3) = 0;
        } else {
            R(0) = gm_u32(R(30) + 2048);
            if (CMPS(R(0), 0) != 0) {
                R(3) = 0;
            } else {
                R(0) = gm_u32(R(30) + 2056);
                if (CMPS(R(0), 0) != 0) {
                    R(3) = 0;
                } else {
                    R(0) = 40;
                    gm_set_u32(R(30) + 2056, R(0));
                    R(0) = gm_u32(R(29) + 2172);
                    if (CMPS(R(0), 0) <= 0 && (R(0) = gm_u8(R(29) + 2176), CMPS(R(0), 0) == 0)) {
                        R(4) = R(31);
                        R(3) = sp + 44;
                        BL(0x80111458u, hle_Actor_GetVec3WithValuesAdded);
                        LFS(0, sp + 52);
                        R(3) = R(31);
                        LFS(1, sp + 48);
                        LFS(2, sp + 44);
                        STFS(sp + 32, 2);
                        STFS(sp + 36, 1);
                        STFS(sp + 40, 0);
                        R(12) = gm_u32(R(31) + 96);
                        R(12) = gm_u32(R(12) + 108);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80111484u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(0) = gm_u8(R(3) + 0);
                        R(4) = R(30);
                        R(3) = sp + 20;
                        R(6) = sp + 32;
                        R(5) = (uint32_t)(int8_t)R(0);
                        BL(0x8011149Cu, hle_fn_801117A0);
                        LFS(0, sp + 20);
                        R(4) = R(31);
                        STFS(R(29) + 1968, 0);
                        R(3) = sp + 8;
                        LFS(0, sp + 24);
                        STFS(R(29) + 1972, 0);
                        LFS(0, sp + 28);
                        STFS(R(29) + 1976, 0);
                        BL(0x801114C0u, hle_Actor_GetVec3WithValuesAdded);
                        LFS(0, sp + 8);
                        R(0) = 1;
                        STFS(R(29) + 2160, 0);
                        LFS(0, sp + 12);
                        STFS(R(29) + 2164, 0);
                        LFS(0, sp + 16);
                        STFS(R(29) + 2168, 0);
                        gm_set_u8(R(29) + 2156, R(0));
                    }
                    R(3) = gm_u32(R(13) - 22848);
                    LFS(0, R(2) - 23780);
                    LFS(2, R(3) + 68);
                    if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[2].d), !CR_BIT(ctx, 2)) && (LFS(1, R(2) - 23792), LFS(0, R(29) + 172), ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d), cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[2].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2))), CR_BIT(ctx, 2))) {
                        LFS(0, R(2) - 23788);
                        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
                        STFS(R(29) + 1968, 0);
                    }
                    R(3) = 1;
                }
            }
        }
    }
}

/* 0x80111540: daEnHatenaBalloon_c::(by use) virtual (vtable 0x80323368 + 0x104) */
static void hb_vf104(GM_CTX) {
    I2_FN(0x80111540u);
    BL(0x80111550u, hle_fn_80111580);
    R(3) = 1;
}

/* 0x80111570: daEnHatenaBalloon_c::(by use) virtual (vtable 0x80323368 + 0x114) */
static void hb_vf114(GM_CTX) {
    R(3) = 1;
}

/* 0x80111580: daEnHatenaBalloon_c::(by use) virtual (vtable 0x80323368 + 0x118) */
static void hb_vf118(GM_CTX) {
    I2_FN(0x80111580u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(5));
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 2172);
    if (CMPS(R(0), 0) <= 0 && (R(0) = gm_u8(R(3) + 2176), CMPS(R(0), 0) == 0)) {
        NV_R(31, gm_u32(R(4) + 4));
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x801115D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = 0x80370000u;
        R(4) = R(4) + 21064;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x801115E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        if (CMPS(R(0), 0) == 0) {
            R(4) = gm_u32(R(30) + 4);
            R(3) = R(29);
            R(5) = R(31);
            BL(0x80111608u, hle_fn_80110CA0);
            R(4) = gm_u32(R(30) + 4);
            R(3) = sp + 8;
            BL(0x80111614u, hle_Actor_GetVec3WithValuesAdded);
            LFS(0, sp + 8);
            R(0) = 1;
            STFS(R(29) + 2160, 0);
            LFS(0, sp + 12);
            STFS(R(29) + 2164, 0);
            LFS(0, sp + 16);
            STFS(R(29) + 2168, 0);
            gm_set_u8(R(29) + 2156, R(0));
        }
    }
    R(3) = 1;
}

/* 0x80111660: daEnHatenaBalloon_c::(by use) virtual (vtable 0x80323368 + 0x11C) */
static void hb_vf11C(GM_CTX) {
    I2_FN(0x80111660u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x8011169Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = 0x80370000u;
    R(4) = R(4) + 21064;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x801116B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    if (CMPS(R(0), 0) == 0) {
        NV_R(31, gm_u32(R(30) + 4));
        LFS(3, R(28) + 2088);
        LFS(0, R(31) + 172);
        LFS(2, R(28) + 2092);
        LFS(1, R(31) + 176);
        ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d - ctx->f[0].d);
        LFS(0, R(2) - 23768);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d * ctx->f[3].d);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[1].d);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
        cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2) && (NV_R(30, gm_u32(R(29) + 4)), R(0) = gm_u32(R(30) + 2048), CMPS(R(0), 0) == 0)) {
            R(4) = R(31);
            R(3) = sp + 20;
            BL(0x80111718u, hle_Actor_GetVec3WithValuesAdded);
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x8011172Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(3) + 0);
            R(4) = R(30);
            R(3) = sp + 8;
            R(6) = sp + 20;
            R(5) = (uint32_t)(int8_t)R(0);
            BL(0x80111744u, hle_fn_801117A0);
            LFS(0, sp + 8);
            STFS(R(30) + 1968, 0);
            LFS(0, sp + 12);
            STFS(R(30) + 1972, 0);
            LFS(0, sp + 16);
            STFS(R(30) + 1976, 0);
        }
    }
    R(3) = 1;
}

/* 0x80111780: daEnHatenaBalloon_c::(by use) virtual (vtable 0x80323368 + 0x154) */
static void hb_vf154(GM_CTX) {
    R(6) = R(4);
    R(4) = gm_u32(R(5) + 4);
    R(5) = gm_u32(R(6) + 4);
    hle_fn_80110CA0(ctx, base);
}

/* 0x80111790: daEnHatenaBalloon_c::(by use) virtual (vtable 0x80323368 + 0x64) */
static void hb_vf64(GM_CTX) {
}

/* 0x801117A0: (by use) */
static void hb_801117a0(GM_CTX) {
    I2_FN(0x801117A0u);
    LFS(1, R(6) + 4);
    R(0) = (uint32_t)(int8_t)R(5);
    LFS(0, R(2) - 23788);
    cr_cmp_s(ctx, 0, (int32_t)R(0), -1);
    NV_R(31, R(4));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    LFS(1, R(6) + 8);
    NV_R(30, R(3));
    LFS(2, R(6) + 0);
    gm_set_u8(R(4) + 2079, R(5));
    STFS(R(3) + 0, 2);
    STFS(R(3) + 8, 1);
    STFS(R(3) + 4, 0);
    if (!CR_BIT(ctx, 2) && (R(3) = R(0), BL(0x801117F4u, hle_getPlayer__9daPyMng_cFi), CMPS(R(3), 0) != 0) && (R(4) = 79, BL(0x80111804u, hle_testFlag__10daPlBase_cFi), CMPS(R(3), 0) != 0)) {
        LFS(1, R(30) + 4);
        LFS(0, R(2) - 23764);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
        STFS(R(30) + 4, 0);
    }
    R(12) = gm_u32(R(31) + 96);
    R(4) = 0x80370000u;
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = R(4) + 21000;
    ctx->ctr = R(12);
    { ctx->lr = 0x80111838u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80111850: (by use) */
static void hb_80111850(GM_CTX) {
    I2_FN(0x80111850u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(29, 0x80320000u);
    NV_R(29, (R(29) + 13016));
    NV_R(28, R(3));
    R(3) = R(3) + 1316;
    R(5) = gm_u32(R(4) + 31816);
    R(4) = (uint32_t)-1;
    BL(0x8011189Cu, hle_createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl);
    R(3) = gm_u32(R(13) - 22088);
    R(5) = R(29) + 12;
    R(4) = R(13) - 25584;
    R(3) = R(3) + 4;
    BL(0x801118B0u, hle__Z19RetrieveFileFromArcPvPcS0_);
    gm_set_u32(R(28) + 1344, R(3));
    R(3) = R(28) + 1344;
    R(4) = R(13) - 25584;
    BL(0x801118C0u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 64, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1348;
    R(4) = sp + 64;
    R(5) = R(28) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x801118E4u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1348;
    R(4) = (uint32_t)-1;
    R(5) = 152;
    BL(0x801118F4u, hle_fn_8016A2A0);
    R(3) = R(28) + 1344;
    R(4) = R(13) - 25576;
    BL(0x80111900u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 56, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 1476;
    R(4) = sp + 60;
    gm_set_u32(sp + 60, R(31));
    R(5) = sp + 56;
    R(6) = R(28) + 1316;
    R(7) = 0;
    BL(0x80111924u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 88, R(30));
    R(3) = R(28) + 1476;
    R(4) = R(28) + 1348;
    R(5) = sp + 88;
    R(6) = 0;
    BL(0x8011193Cu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(2) - 23820);
    R(3) = R(28) + 1348;
    R(4) = R(28) + 1476;
    BL(0x8011194Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(28) + 1344;
    R(4) = R(13) - 25576;
    BL(0x80111958u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 48, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 1676;
    R(4) = sp + 52;
    gm_set_u32(sp + 52, R(31));
    R(5) = sp + 48;
    R(6) = R(28) + 1316;
    R(7) = 0;
    R(8) = 1;
    BL(0x80111980u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    gm_set_u32(sp + 84, R(30));
    R(3) = R(28) + 1676;
    R(4) = R(28) + 1348;
    R(5) = sp + 84;
    R(6) = 0;
    R(7) = 0;
    BL(0x8011199Cu, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    LFS(1, R(2) - 23820);
    R(3) = R(28) + 1348;
    R(4) = R(28) + 1676;
    BL(0x801119ACu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(28) + 1344;
    R(4) = R(13) - 25584;
    BL(0x801119B8u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 40, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 1588;
    R(4) = sp + 44;
    gm_set_u32(sp + 44, R(31));
    R(5) = sp + 40;
    R(6) = R(28) + 1316;
    R(7) = 0;
    R(8) = 1;
    BL(0x801119E0u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    gm_set_u32(sp + 80, R(30));
    R(3) = R(28) + 1588;
    R(4) = R(28) + 1348;
    R(5) = sp + 80;
    R(6) = 0;
    R(7) = 1;
    BL(0x801119FCu, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(28) + 1348);
    R(3) = R(28) + 1348;
    R(4) = R(28) + 1588;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80111A14u; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(31, R(2) - 23824);
    R(3) = gm_u32(R(13) - 22848);
    BL(0x80111A20u, hle_fn_80066540);
    if (CMPS(R(3), 0) != 0) {
        LFS(31, R(2) - 23820);
    }
    ctx->f[1].u = ctx->f[31].u;
    R(3) = R(28) + 1588;
    R(4) = 0;
    BL(0x80111A3Cu, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, R(2) - 23824);
    R(3) = R(28) + 1588;
    R(4) = 0;
    BL(0x80111A4Cu, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(3) = R(28) + 1344;
    R(4) = R(29) + 32;
    BL(0x80111A58u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 36, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1412;
    R(4) = sp + 36;
    R(5) = R(28) + 1316;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80111A7Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1344;
    R(4) = R(29) + 48;
    BL(0x80111A88u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 28, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 1532;
    R(4) = sp + 32;
    gm_set_u32(sp + 32, R(31));
    R(5) = sp + 28;
    R(6) = R(28) + 1316;
    R(7) = 0;
    BL(0x80111AACu, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
    gm_set_u32(sp + 76, R(30));
    R(3) = R(28) + 1532;
    R(4) = R(28) + 1412;
    R(5) = sp + 76;
    R(6) = 0;
    BL(0x80111AC4u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(2) - 23820);
    R(3) = R(28) + 1412;
    R(4) = R(28) + 1532;
    BL(0x80111AD4u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(28) + 1344;
    R(4) = R(29) + 32;
    BL(0x80111AE0u, hle_GetResAnmTexPat__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    NV_R(30, R(3));
    R(3) = R(28) + 1632;
    R(4) = sp + 24;
    gm_set_u32(sp + 24, R(31));
    R(5) = sp + 20;
    R(6) = R(28) + 1316;
    R(7) = 0;
    R(8) = 1;
    BL(0x80111B08u, hle_setup__Q23m3d11anmTexPat_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexPatP12mAllocator_cPUii);
    gm_set_u32(sp + 72, R(30));
    R(3) = R(28) + 1632;
    R(4) = R(28) + 1412;
    R(5) = sp + 72;
    R(6) = 0;
    R(7) = 1;
    BL(0x80111B24u, hle_bindEntry__Q23m3d11anmTexPat_cFv);
    R(12) = gm_u32(R(28) + 1412);
    R(3) = R(28) + 1412;
    R(4) = R(28) + 1632;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    { ctx->lr = 0x80111B3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    LFS(31, R(2) - 23824);
    R(3) = gm_u32(R(13) - 22848);
    BL(0x80111B48u, hle_fn_80066540);
    if (CMPS(R(3), 0) != 0) {
        LFS(31, R(2) - 23820);
    }
    ctx->f[1].u = ctx->f[31].u;
    R(3) = R(28) + 1632;
    R(4) = 0;
    BL(0x80111B64u, hle_setFrameForEntry__Q23m3d11anmTexPat_cFfi);
    LFS(1, R(2) - 23824);
    R(3) = R(28) + 1632;
    R(4) = 0;
    BL(0x80111B74u, hle_setUpdateRateForEntry__Q23m3d11anmTexPat_cFfi);
    R(0) = gm_u32(R(28) + 2028);
    if (CMPS(R(0), 1) == 0) {
        R(3) = gm_u32(R(13) - 22088);
        R(5) = R(29) + 60;
        R(4) = R(29) + 80;
        R(3) = R(3) + 4;
        BL(0x80111B94u, hle__Z19RetrieveFileFromArcPvPcS0_);
        gm_set_u32(sp + 92, R(3));
        R(3) = sp + 92;
        R(4) = R(29) + 80;
        BL(0x80111BA4u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 16, R(3));
        NV_R(30, R(3));
        R(3) = R(28) + 1720;
        R(4) = sp + 16;
        R(5) = R(28) + 1316;
        R(6) = 32;
        R(7) = 1;
        R(8) = 0;
        BL(0x80111BC8u, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
        R(3) = R(28) + 1720;
        BL(0x80111BD0u, hle_oneSetupType__Q23m3d5mdl_cFv);
        R(3) = sp + 92;
        R(4) = R(13) - 25568;
        BL(0x80111BDCu, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
        gm_set_u32(sp + 8, R(3));
        NV_R(31, R(3));
        R(3) = R(28) + 1784;
        R(4) = sp + 12;
        gm_set_u32(sp + 12, R(30));
        R(5) = sp + 8;
        R(6) = R(28) + 1316;
        R(7) = 0;
        BL(0x80111C00u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
        gm_set_u32(sp + 68, R(31));
        R(3) = R(28) + 1784;
        R(4) = R(28) + 1720;
        R(5) = sp + 68;
        R(6) = 0;
        BL(0x80111C18u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
        LFS(1, R(2) - 23820);
        R(3) = R(28) + 1720;
        R(4) = R(28) + 1784;
        BL(0x80111C28u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
        LFS(1, R(2) - 23760);
        R(3) = R(28) + 1784;
        BL(0x80111C34u, hle_setUpdateRate__Q23m3d6banm_cFf);
    }
    R(3) = R(28) + 1316;
    BL(0x80111C3Cu, hle_adjustFrmHeap__16dHeapAllocator_cFv);
}

/* 0x80111C70: (by use) */
static void hb_80111c70(GM_CTX) {
    I2_FN(0x80111C70u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(0) = 0;
    NV_R(31, R(3));
    LFS(0, R(4) + 8);
    LFS(1, R(4) + 4);
    LFS(2, R(4) + 0);
    R(4) = sp + 12;
    STFS(sp + 32, 2);
    STFS(sp + 36, 1);
    STFS(sp + 40, 0);
    LFS(0, R(3) + 1964);
    LFS(1, R(3) + 1960);
    LFS(2, R(3) + 1956);
    R(3) = sp + 32;
    STFS(sp + 20, 2);
    STFS(sp + 24, 1);
    STFS(sp + 28, 0);
    gm_set_u16(sp + 12, R(0));
    gm_set_u16(sp + 14, R(0));
    gm_set_u16(sp + 16, R(0));
    BL(0x80111CD4u, hle_fn_80064AF0);
    LFS(3, sp + 40);
    R(3) = R(31) + 124;
    LFS(2, sp + 36);
    LFS(1, sp + 32);
    BL(0x80111CE8u, PSMTXTrans_801C0BD0);
    LFS(1, R(2) - 23824);
    R(3) = sp + 96;
    LFS(2, R(2) - 23792);
    ctx->f[3].u = ctx->f[1].u;
    BL(0x80111CFCu, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 124;
    R(4) = sp + 96;
    R(5) = R(3);
    BL(0x80111D0Cu, PSMTXConcat_801C0540);
    R(0) = gm_u16(sp + 12);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80111D20u, hle_applyRotationX__4mMtxFPs);
    LFS(1, R(2) - 23824);
    R(3) = sp + 48;
    LFS(2, R(2) - 23756);
    ctx->f[3].u = ctx->f[1].u;
    BL(0x80111D34u, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 124;
    R(4) = sp + 48;
    R(5) = R(3);
    BL(0x80111D44u, PSMTXConcat_801C0540);
    R(3) = R(31) + 1720;
    R(4) = R(31) + 124;
    BL(0x80111D50u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1720;
    R(4) = sp + 20;
    BL(0x80111D5Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1720;
    R(4) = 0;
    BL(0x80111D68u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x80111D80: (by use) */
static void hb_80111d80(GM_CTX) {
    I2_FN(0x80111D80u);
    gptr sp = gm_frame_sp;
    R(5) = R(13) - 25544;
    NV_R(31, rotl32(R(4), 2) & 0xFFFFFFFCu);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = R(3) + 1344;
    R(4) = gm_u32(R(5) + R(31));
    BL(0x80111DB4u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 12, R(3));
    R(3) = R(29) + 1476;
    R(4) = R(29) + 1348;
    R(5) = sp + 12;
    R(6) = 0;
    BL(0x80111DCCu, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(2) - 23820);
    R(3) = R(29) + 1348;
    R(4) = R(29) + 1476;
    BL(0x80111DDCu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(2) - 23820);
    R(3) = R(29) + 1476;
    BL(0x80111DE8u, hle_setUpdateRate__Q23m3d6banm_cFf);
    R(4) = R(13) - 25536;
    R(3) = R(29) + 1344;
    R(4) = gm_u32(R(4) + R(31));
    BL(0x80111DF8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 8, R(3));
    R(3) = R(29) + 1532;
    R(4) = R(29) + 1412;
    R(5) = sp + 8;
    R(6) = 0;
    BL(0x80111E10u, hle_bind__Q23m3d8anmChr_cFPQ23m3d5mdl_cQ34nw4r3g3d9ResAnmChrb);
    LFS(1, R(2) - 23820);
    R(3) = R(29) + 1412;
    R(4) = R(29) + 1532;
    BL(0x80111E20u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    LFS(1, R(2) - 23820);
    R(3) = R(29) + 1532;
    BL(0x80111E2Cu, hle_setUpdateRate__Q23m3d6banm_cFf);
    gm_set_u32(R(29) + 2024, R(30));
}

/* 0x80111E50: (by use) */
static void hb_80111e50(GM_CTX) {
    I2_FN(0x80111E50u);
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x80111E78u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = 0x80370000u;
    R(4) = R(4) + 21000;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80111E90u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    if (CMPS(R(0), 0) == 0) {
        R(3) = gm_u8(R(31) + 2077);
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(3) - 1;
            gm_set_u8(R(31) + 2077, R(0));
        }
        R(0) = gm_u8(R(31) + 2077);
        if (CMPS(R(0), 0) != 0) {
            LFS(0, R(31) + 1988);
            ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
            STFS(R(31) + 1988, 0);
        } else {
            LFS(0, R(2) - 23824);
            STFS(R(31) + 1988, 0);
        }
        R(3) = gm_u8(R(31) + 2077);
    } else {
        R(3) = 0;
    }
}

/* 0x80111F00: (by use) */
static void hb_80111f00(GM_CTX) {
    I2_FN(0x80111F00u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(13) - 22704);
    R(3) = gm_u32(R(13) - 22656);
    R(4) = (R(4) + 0x90000u);
    LFS(1, R(31) + 172);
    LFS(31, R(4) - 344);
    BL(0x80111F34u, hle_getLoopScrollDispPosX__14dBgParameter_cFf);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[31].d - ctx->f[1].d);
    R(3) = gm_u32(R(13) - 22656);
    LFS(1, R(3) + 64);
    ctx->f[0].u = ctx->f[0].u & ~0x8000000000000000ull;
    ctx->f[0].d = frsp(ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        LFS(1, R(31) + 172);
        BL(0x80111F5Cu, hle_getLoopScrollDispPosX__14dBgParameter_cFf);
    } else {
        R(3) = gm_u32(R(13) - 22704);
        R(3) = (R(3) + 0x90000u);
        LFS(1, R(3) - 344);
    }
}

/* 0x80111F90: (by use) */
static void hb_80111f90(GM_CTX) {
    R(4) = gm_u32(R(3) + 2020);
    if (CMPS(R(4), 0) != 0) {
        R(0) = R(4) - 1;
        gm_set_u32(R(3) + 2020, R(0));
    }
    R(0) = gm_u32(R(3) + 2020);
    LFS(0, R(2) - 23824);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    STFS(R(3) + 1992, 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = 0;
        hle_fn_80111D80(ctx, base);
    }
}

/* 0x80111FD0: (by use) */
static void hb_80111fd0(GM_CTX) {
    I2_FN(0x80111FD0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x7000000u;
    LFS(0, R(2) - 23792);
    R(4) = R(4) + 8;
    R(5) = sp + 16;
    R(6) = 0;
    NV_R(31, R(3));
    R(7) = 0;
    LFS(1, R(3) + 176);
    LFS(2, R(3) + 172);
    R(3) = 60;
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
    LFS(0, R(2) - 23752);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    BL(0x80112020u, hle_create__13dStageActor_cF6ActorsUiP7Point3dP6S16VecUc);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(4) = R(3);
    if (!(CR_BIT(ctx, 2))) {
        R(3) = gm_u32(R(13) - 22776);
        R(4) = gm_u32(R(4) + 0);
        BL(0x80112038u, hle_fn_8006C0E0);
    }
    R(5) = gm_u32(R(13) - 22776);
    R(0) = 0;
    R(4) = R(31) + 172;
    R(3) = sp + 8;
    gm_set_u32(R(5) + 24, R(0));
    NV_R(31, gm_u32(R(13) - 22816));
    BL(0x80112054u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 646;
    R(6) = 0;
    BL(0x80112068u, hle_startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul);
}

/* 0x80112080: (by use) */
static void hb_80112080(GM_CTX) {
    I2_FN(0x80112080u);
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(0) = gm_u32(R(3) + 2028);
    if (CMPS(R(0), 0) == 0) {
        R(3) = gm_u8(R(3) + 2079);
        R(3) = (uint32_t)(int8_t)R(3);
        BL(0x801120BCu, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(31, R(3));
        if (!CR_BIT(ctx, 2) && (R(3) = gm_u32(R(28) + 2064), BL(0x801120D0u, hle_getPlayer__9daPyMng_cFi), cr_cmp_s(ctx, 0, (int32_t)R(3), 0), NV_R(30, R(3)), !CR_BIT(ctx, 2))) {
            R(4) = gm_u8(R(28) + 2079);
            R(5) = R(29);
            BL(0x801120E8u, hle_fn_80138510);
            R(0) = 0;
            gm_set_u8(R(30) + 911, R(0));
            R(0) = gm_u8(R(31) + 4149);
            gm_set_u8(R(30) + 4149, R(0));
        }
    } else {
        BL(0x80112100u, hle_fn_80111FD0);
    }
}

/* 0x80112120: (by use) */
static void hb_80112120(GM_CTX) {
    I2_FN(0x80112120u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(31, 0);
    NV_R(30, R(3));
    gm_set_u8(sp + 8, R(31));
    BL(0x80112148u, hle_fn_801126A0);
    R(0) = gm_u8(sp + 8);
    if (CMPS(R(0), 0) == 0 && CMPS(R(3), 0) == 0) {
        R(0) = gm_u32(R(13) - 22964);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(30);
            R(4) = 0;
            BL(0x8011217Cu, hle_fn_80112080);
            R(3) = R(30);
            BL(0x80112184u, hle_fn_80113490);
            R(3) = R(30) + 328;
            BL(0x8011218Cu, hle_removeFromList__13ActivePhysicsFv);
            gm_set_u8(R(30) + 2082, R(31));
        }
        R(3) = 0;
    } else {
        R(3) = 1;
    }
}

/* 0x801121B0: (by use) */
static void hb_801121b0(GM_CTX) {
    I2_FN(0x801121B0u);
    gptr sp = gm_frame_sp;
    R(9) = (uint32_t)-(int32_t)R(5);
    NV_R(22, gm_u32(R(3) + 1884));
    R(10) = (uint32_t)(int8_t)R(9);
    R(8) = (uint32_t)-(int32_t)R(6);
    R(9) = (uint32_t)(int8_t)R(5);
    R(5) = (uint32_t)(int8_t)R(6);
    NV_R(23, gm_u32(R(3) + 1888));
    R(0) = R(7) & 0x2u;
    CR0(ctx, R(0));
    R(0) = (uint32_t)(int8_t)R(8);
    NV_R(24, gm_u32(R(3) + 1892));
    NV_R(25, gm_u32(R(3) + 1896));
    NV_R(21, rotl32(R(5), 12) & 0xFFFFF000u);
    NV_R(26, gm_u32(R(3) + 1900));
    R(10) = rotl32(R(10), 12) & 0xFFFFF000u;
    NV_R(27, gm_u32(R(3) + 1904));
    R(9) = rotl32(R(9), 12) & 0xFFFFF000u;
    NV_R(28, gm_u32(R(3) + 1908));
    R(0) = rotl32(R(0), 12) & 0xFFFFF000u;
    R(12) = gm_u32(R(3) + 1912);
    NV_R(29, R(3));
    R(11) = gm_u32(R(3) + 1916);
    NV_R(30, R(7));
    R(8) = gm_u32(R(3) + 1920);
    NV_R(31, 0);
    R(6) = gm_u32(R(3) + 1924);
    R(5) = gm_u32(R(3) + 1928);
    LFS(3, R(3) + 180);
    LFS(4, R(3) + 176);
    LFS(5, R(3) + 172);
    LFS(0, R(2) - 23748);
    STFS(sp + 8, 0);
    LFS(2, R(4) + 0);
    LFS(1, R(4) + 4);
    LFS(0, R(4) + 8);
    gm_set_u32(sp + 56, R(22));
    gm_set_u32(sp + 60, R(23));
    gm_set_u32(sp + 64, R(24));
    gm_set_u32(sp + 68, R(25));
    gm_set_u32(sp + 40, R(26));
    gm_set_u32(sp + 44, R(27));
    gm_set_u32(sp + 48, R(28));
    gm_set_u32(sp + 52, R(12));
    gm_set_u32(sp + 24, R(11));
    gm_set_u32(sp + 28, R(8));
    gm_set_u32(sp + 32, R(6));
    gm_set_u32(sp + 36, R(5));
    STFS(sp + 12, 5);
    STFS(sp + 16, 4);
    STFS(sp + 20, 3);
    gm_set_u32(R(3) + 1888, R(10));
    gm_set_u32(R(3) + 1892, R(9));
    gm_set_u32(R(3) + 1896, R(21));
    gm_set_u32(R(3) + 1904, R(10));
    gm_set_u32(R(3) + 1908, R(9));
    gm_set_u32(R(3) + 1912, R(0));
    gm_set_u32(R(3) + 1920, R(0));
    gm_set_u32(R(3) + 1924, R(21));
    gm_set_u32(R(3) + 1928, R(9));
    STFS(R(3) + 172, 2);
    STFS(R(3) + 176, 1);
    STFS(R(3) + 180, 0);
    if (CR_BIT(ctx, 2) && (R(3) = R(3) + 492, BL(0x801122C4u, hle_checkFoot__5dBc_cFv), CMPS(R(3), 0) != 0) && (R(3) = R(29) + 492, BL(0x801122D4u, hle_getFootAttr__5dBc_cFv), R(0) = R(3) & 0xFFFFu, CMPU(R(0), 0x3u) != 0)) {
        NV_R(31, 1);
    }
    R(0) = R(30) & 0x1u;
    if (CMPS(R(0), 0) == 0 && (R(3) = R(29) + 492, R(4) = 0, BL(0x801122F8u, hle_checkHead__5dBc_cFUl), CMPS(R(3), 0) != 0) && (R(3) = R(29) + 492, BL(0x80112308u, hle_getHeadAttr__5dBc_cFv), R(0) = R(3) & 0xFFFFu, CMPU(R(0), 0x3u) != 0)) {
        NV_R(31, 1);
    }
    R(0) = R(30) & 0x4u;
    if (CMPS(R(0), 0) == 0 && (R(3) = R(29) + 492, R(4) = sp + 8, BL(0x8011232Cu, hle_checkWall__5dBc_cFPf), CMPS(R(3), 0) != 0) && (R(3) = R(29) + 492, R(4) = 1, BL(0x80112340u, hle_getWallAttr__5dBc_cFi), R(0) = R(3) & 0xFFFFu, CMPU(R(0), 0x3u) != 0)) {
        R(3) = R(31) | 0x4u;
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        NV_R(31, rotl32(R(0), 1) & 0x1u);
    }
    R(0) = R(30) & 0x8u;
    if (CMPS(R(0), 0) == 0 && (LFS(0, R(2) - 23820), R(3) = R(29) + 492, STFS(sp + 8, 0), R(4) = sp + 8, BL(0x80112378u, hle_checkWall__5dBc_cFPf), CMPS(R(3), 0) != 0) && (R(3) = R(29) + 492, R(4) = 0, BL(0x8011238Cu, hle_getWallAttr__5dBc_cFi), R(0) = R(3) & 0xFFFFu, CMPU(R(0), 0x3u) != 0)) {
        R(3) = R(31) | 0x8u;
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        NV_R(31, rotl32(R(0), 1) & 0x1u);
    }
    NV_R(28, gm_u32(sp + 56));
    R(3) = R(31);
    NV_R(30, gm_u32(sp + 60));
    R(12) = gm_u32(sp + 64);
    R(11) = gm_u32(sp + 68);
    R(10) = gm_u32(sp + 40);
    R(9) = gm_u32(sp + 44);
    R(8) = gm_u32(sp + 48);
    R(7) = gm_u32(sp + 52);
    R(6) = gm_u32(sp + 24);
    R(5) = gm_u32(sp + 28);
    R(4) = gm_u32(sp + 32);
    R(0) = gm_u32(sp + 36);
    LFS(2, sp + 12);
    LFS(1, sp + 16);
    LFS(0, sp + 20);
    gm_set_u32(R(29) + 1896, R(11));
    R(11) = sp + 128;
    gm_set_u32(R(29) + 1884, R(28));
    gm_set_u32(R(29) + 1888, R(30));
    gm_set_u32(R(29) + 1892, R(12));
    gm_set_u32(R(29) + 1900, R(10));
    gm_set_u32(R(29) + 1904, R(9));
    gm_set_u32(R(29) + 1908, R(8));
    gm_set_u32(R(29) + 1912, R(7));
    gm_set_u32(R(29) + 1916, R(6));
    gm_set_u32(R(29) + 1920, R(5));
    gm_set_u32(R(29) + 1924, R(4));
    gm_set_u32(R(29) + 1928, R(0));
    STFS(R(29) + 172, 2);
    STFS(R(29) + 176, 1);
    STFS(R(29) + 180, 0);
}

/* 0x80112440: (by use) */
static void hb_80112440(GM_CTX) {
    R(4) = gm_u32(R(13) - 22848);
    LFS(0, R(2) - 23780);
    LFS(2, R(4) + 68);
    if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[2].d), !CR_BIT(ctx, 2)) && (LFS(1, R(2) - 23792), LFS(0, R(3) + 172), ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d), cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[2].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2))), CR_BIT(ctx, 2))) {
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x80112480: (by use) */
static void hb_80112480(GM_CTX) {
    I2_FN(0x80112480u);
    gptr sp = gm_frame_sp;
    LFS(3, R(2) - 23744);
    R(4) = sp + 8;
    LFS(0, R(2) - 23740);
    NV_R(31, 0);
    NV_R(30, R(3));
    LFS(2, R(3) + 176);
    LFS(1, R(3) + 172);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
    R(3) = gm_u32(R(13) - 22848);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    STFS(sp + 12, 2);
    STFS(sp + 8, 0);
    BL(0x801124C8u, hle_fn_800668F0);
    if (CMPS(R(3), 0) != 0) {
        NV_R(31, R(31) | 0x1u);
    }
    LFS(3, R(2) - 23744);
    R(4) = sp + 8;
    LFS(2, R(30) + 176);
    LFS(1, R(2) - 23740);
    LFS(0, R(30) + 172);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
    R(3) = gm_u32(R(13) - 22848);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    STFS(sp + 12, 2);
    STFS(sp + 8, 0);
    BL(0x80112500u, hle_fn_800668F0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(31) | 0x2u;
        NV_R(31, R(0) & 0xFFu);
    }
    LFS(3, R(2) - 23736);
    R(4) = sp + 8;
    LFS(2, R(30) + 176);
    LFS(1, R(30) + 172);
    LFS(0, R(2) - 23740);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
    R(3) = gm_u32(R(13) - 22848);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    STFS(sp + 12, 2);
    STFS(sp + 8, 0);
    BL(0x8011253Cu, hle_fn_800668F0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(31) | 0x4u;
        NV_R(31, R(0) & 0xFFu);
    }
    LFS(3, R(2) - 23736);
    R(4) = sp + 8;
    LFS(2, R(30) + 176);
    LFS(1, R(2) - 23740);
    LFS(0, R(30) + 172);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
    R(3) = gm_u32(R(13) - 22848);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    STFS(sp + 12, 2);
    STFS(sp + 8, 0);
    BL(0x80112578u, hle_fn_800668F0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(31) | 0x8u;
        NV_R(31, R(0) & 0xFFu);
    }
    LFS(3, R(2) - 23732);
    R(4) = sp + 8;
    LFS(2, R(30) + 176);
    LFS(1, R(30) + 172);
    LFS(0, R(2) - 23740);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
    R(3) = gm_u32(R(13) - 22848);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    STFS(sp + 12, 2);
    STFS(sp + 8, 0);
    BL(0x801125B4u, hle_fn_800668F0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(31) | 0x10u;
        NV_R(31, R(0) & 0xFFu);
    }
    LFS(3, R(2) - 23728);
    R(4) = sp + 8;
    LFS(2, R(30) + 176);
    LFS(1, R(30) + 172);
    LFS(0, R(2) - 23740);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
    R(3) = gm_u32(R(13) - 22848);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    STFS(sp + 12, 2);
    STFS(sp + 8, 0);
    BL(0x801125F0u, hle_fn_800668F0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(31) | 0x20u;
        NV_R(31, R(0) & 0xFFu);
    }
    LFS(3, R(2) - 23732);
    R(4) = sp + 8;
    LFS(2, R(30) + 176);
    LFS(1, R(2) - 23740);
    LFS(0, R(30) + 172);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
    R(3) = gm_u32(R(13) - 22848);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    STFS(sp + 12, 2);
    STFS(sp + 8, 0);
    BL(0x8011262Cu, hle_fn_800668F0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(31) | 0x40u;
        NV_R(31, R(0) & 0xFFu);
    }
    LFS(3, R(2) - 23728);
    R(4) = sp + 8;
    LFS(2, R(30) + 176);
    LFS(1, R(2) - 23740);
    LFS(0, R(30) + 172);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
    R(3) = gm_u32(R(13) - 22848);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    STFS(sp + 12, 2);
    STFS(sp + 8, 0);
    BL(0x80112668u, hle_fn_800668F0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = R(31) | 0x80u;
        NV_R(31, R(0) & 0xFFu);
    }
    R(3) = R(31);
}

/* 0x801126A0: (by use) */
static void hb_801126a0(GM_CTX) {
    I2_FN(0x801126A0u);
    gptr sp = gm_frame_sp;
    NV_R(23, R(3));
    NV_R(24, R(4));
    BL(0x801126C0u, hle_fn_80112440);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 255;
        gm_set_u8(R(24) + 0, R(0));
        R(3) = 15;
    } else {
        R(0) = gm_u8(R(23) + 2079);
        R(3) = (uint32_t)(int8_t)R(0);
        if (CMPS(R(3), -1) != 0 && (BL(0x801126ECu, hle_getPlayer__9daPyMng_cFi), CMPS(R(3), 0) != 0)) {
            R(0) = gm_u8(R(3) + 911);
            gm_set_u8(R(23) + 728, R(0));
        }
        NV_R(30, 0x802F0000u);
        NV_R(28, 0);
        NV_R(30, (R(30) + 19232));
        NV_R(27, 0);
        for (;;) {
            NV_R(31, gm_u32(R(30) + 16));
            NV_R(29, R(30));
            NV_R(26, 0);
            NV_R(25, 0);
            for (;;) {
                LFS(2, R(23) + 176);
                R(0) = R(28) &R(31);
                CR0(ctx, R(0));
                LFS(0, R(29) + 4);
                LFS(3, R(23) + 172);
                LFS(1, R(29) + 0);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
                LFS(2, R(23) + 180);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d + ctx->f[1].d);
                STFS(sp + 20, 2);
                STFS(sp + 12, 1);
                STFS(sp + 16, 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(23);
                    R(7) = R(26);
                    R(4) = sp + 12;
                    R(5) = 1;
                    R(6) = 1;
                    BL(0x80112764u, hle_fn_801121B0);
                    NV_R(26, R(26) | R(3));
                    if (CMPS(R(26), 0) != 0) {
                        R(0) = gm_u32(R(30) + 16);
                        R(0) = R(0) & 0xFFu;
                        R(0) = R(28) | R(0);
                        NV_R(28, R(0) & 0xFFu);
                    }
                }
                NV_R(25, (R(25) + 1));
                NV_R(29, (R(29) + 8));
                if (CMPU(R(25), 0x2u) < 0) {
                    GM_LOOP();
                    continue;
                }
                break;
            }
            NV_R(27, (R(27) + 1));
            NV_R(30, (R(30) + 20));
            if (CMPU(R(27), 0x4u) < 0) {
                GM_LOOP();
                continue;
            }
            break;
        }
        R(3) = R(23);
        BL(0x801127A4u, hle_fn_80112480);
        gm_set_u8(R(24) + 0, R(3));
        LFS(0, R(2) - 23824);
        STFS(sp + 8, 0);
        R(3) = gm_u8(R(23) + 2079);
        R(3) = (uint32_t)(int8_t)R(3);
        BL(0x801127BCu, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            LFS(1, R(23) + 172);
            R(4) = sp + 8;
            LFS(2, R(23) + 176);
            R(3) = gm_u8(R(3) + 911);
            BL(0x801127D8u, hle_checkWater__5dBc_cFffUcPf);
            R(0) = R(3) - 3;
            if (CMPU(R(0), 0x1u) <= 0) {
                NV_R(28, 1);
            }
        }
        R(3) = R(28);
    }
    R(11) = sp + 64;
}

/* 0x80112810: (by use) */
static void hb_80112810(GM_CTX) {
    I2_FN(0x80112810u);
    LFS(0, R(2) - 23760);
    LFS(2, R(2) - 23788);
    NV_R(31, R(3));
    R(4) = gm_u32(R(13) - 22656);
    LFS(1, R(4) + 68);
    LFS(3, R(4) + 60);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[0].d * ctx->f[1].d);
    LFS(1, R(3) + 176);
    LFS(0, R(2) - 23724);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[3].d - ctx->f[4].d);
    ctx->f[29].d = ctx->ps1[29] = frsp(ctx->f[4].d * ctx->f[0].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[31].d);
    ctx->f[0].u = ctx->f[0].u & ~0x8000000000000000ull;
    ctx->f[30].d = frsp(ctx->f[0].d);
    BL(0x80112878u, hle_rnd__8dGameComFv);
    LFS(0, R(2) - 23800);
    R(3) = 0;
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[29].d);
    if ((cr_fcmp(ctx, 0, ctx->f[30].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
        LFS(0, R(2) - 23760);
        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
            R(3) = 1;
        }
    } else {
        LFS(0, R(2) - 23740);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[29].d);
        if ((cr_fcmp(ctx, 0, ctx->f[30].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
            LFS(0, R(2) - 23720);
            if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
                R(3) = 1;
            }
        } else {
            R(3) = 1;
        }
    }
    R(0) = gm_u8(R(31) + 2078);
    if (CMPS(R(0), 0) == 0) {
        R(0) = 1;
        gm_set_u8(R(31) + 2078, R(0));
        LFS(0, R(13) - 25600);
        ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
        STFS(R(31) + 1996, 0);
    } else {
        R(0) = 0;
        gm_set_u8(R(31) + 2078, R(0));
        LFS(0, R(13) - 25600);
        STFS(R(31) + 1996, 0);
    }
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(31) + 2078);
        R(4) = 1;
        R(3) = 100;
        gm_set_u8(R(31) + 2080, R(4));
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        gm_set_u16(R(31) + 1282, R(3));
        if (CR_BIT(ctx, 2)) {
            LFS(0, R(31) + 176);
            if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[31].d), CR_BIT(ctx, 0))) {
                R(0) = 150;
                gm_set_u16(R(31) + 1282, R(0));
            }
        } else {
            LFS(0, R(31) + 176);
            if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[31].d), CR_BIT(ctx, 1))) {
                R(0) = 150;
                gm_set_u16(R(31) + 1282, R(0));
            }
        }
    } else {
        R(0) = gm_u8(R(31) + 2078);
        R(3) = 100;
        gm_set_u16(R(31) + 1282, R(3));
        if (CMPS(R(0), 0) == 0) {
            LFS(0, R(31) + 176);
            if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[31].d), CR_BIT(ctx, 1))) {
                R(0) = 150;
                gm_set_u16(R(31) + 1282, R(0));
            }
        } else {
            LFS(0, R(31) + 176);
            if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[31].d), CR_BIT(ctx, 0))) {
                R(0) = 150;
                gm_set_u16(R(31) + 1282, R(0));
            }
        }
    }
}

/* 0x801129C0: (by use) */
static void hb_801129c0(GM_CTX) {
    I2_FN(0x801129C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    LFS(30, R(2) - 23716);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(13) - 22656);
        LFS(0, R(2) - 23760);
        LFS(2, R(3) + 64);
        LFS(1, R(30) + 172);
        ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[0].d * ctx->f[2].d);
        BL(0x80112A20u, hle_getLoopScrollDispPosX__14dBgParameter_cFf);
        LFS(2, R(2) - 23800);
        ctx->f[29].d = ctx->ps1[29] = frsp(ctx->f[31].d + ctx->f[1].d);
        LFS(0, R(30) + 172);
        ctx->f[28].d = ctx->ps1[28] = frsp(ctx->f[31].d / ctx->f[2].d);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[29].d);
        ctx->f[0].u = ctx->f[0].u & ~0x8000000000000000ull;
        ctx->f[31].d = frsp(ctx->f[0].d);
        BL(0x80112A40u, hle_rnd__8dGameComFv);
        LFS(0, R(2) - 23744);
        R(0) = 0;
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[28].d);
        if ((cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
            LFS(0, R(2) - 23760);
            if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
                R(0) = 1;
            }
        } else {
            LFS(0, R(2) - 23732);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[28].d);
            if ((cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
                LFS(0, R(2) - 23720);
                if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
                    R(0) = 1;
                }
            } else {
                R(0) = 1;
            }
        }
        if (CMPS(R(0), 0) != 0) {
            LFS(0, R(30) + 172);
            if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[29].d), CR_BIT(ctx, 0))) {
                STFS(R(30) + 268, 30);
                return;
            } else {
                ctx->f[0].u = ctx->f[30].u ^ 0x8000000000000000ull;
                STFS(R(30) + 268, 0);
                return;
            }
        }
    }
    BL(0x80112ABCu, hle_rnd__8dGameComFv);
    LFS(0, R(2) - 23712);
    if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0)) || CMPS(R(31), 0) != 0) {
        LFS(0, R(2) - 23708);
        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
            STFS(R(30) + 268, 30);
        } else {
            ctx->f[0].u = ctx->f[30].u ^ 0x8000000000000000ull;
            STFS(R(30) + 268, 0);
        }
    }
}

/* 0x80112B30: (by use) */
static void hb_80112b30(GM_CTX) {
    R(5) = gm_u32(R(13) - 22704);
    R(6) = gm_u32(R(13) - 22656);
    R(5) = (R(5) + 0x90000u);
    LFS(3, R(2) - 23740);
    LFS(1, R(6) + 60);
    LFS(2, R(5) - 340);
    ctx->f[0].u = ctx->f[3].u ^ 0x8000000000000000ull;
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
    ctx->f[4].u = ctx->f[1].u ^ 0x8000000000000000ull;
    if ((cr_fcmp(ctx, 0, ctx->f[4].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
        ctx->f[4].u = ctx->f[0].u;
    }
    if ((cr_fcmp(ctx, 0, ctx->f[4].d, ctx->f[3].d), CR_BIT(ctx, 1))) {
        ctx->f[4].u = ctx->f[3].u;
    }
    LFS(2, R(6) + 60);
    R(5) = 0;
    LFS(0, R(2) - 23728);
    LFS(1, R(3) + 176);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
    LFS(3, R(3) + 236);
    if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
        cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[4].d);
        STFS(R(3) + 176, 0);
        R(5) = 1;
        if (CR_BIT(ctx, 1)) {
            LFS(0, R(2) - 23760);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[4].d);
            STFS(R(3) + 236, 0);
        }
    } else {
        LFS(0, R(6) + 68);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0)) && (cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[4].d), STFS(R(3) + 176, 0), R(5) = 2, CR_BIT(ctx, 0))) {
            LFS(0, R(2) - 23760);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[4].d);
            STFS(R(3) + 236, 0);
        }
    }
    if (CMPS(R(5), 0) != 0 && CMPS(R(4), 0) != 0 && (LFS(0, R(2) - 23824), (cr_fcmp(ctx, 0, ctx->f[4].d, ctx->f[0].d), CR_BIT(ctx, 2)))) {
        ctx->f[0].u = ctx->f[3].u ^ 0x8000000000000000ull;
        STFS(R(3) + 236, 0);
    }
    R(0) = (uint32_t)-(int32_t)R(5);
    R(0) = R(0) | R(5);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80112C10: (by use) */
static void hb_80112c10(GM_CTX) {
    I2_FN(0x80112C10u);
    LFS(30, R(2) - 23740);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = gm_u32(R(13) - 22656);
    LFS(1, R(29) + 172);
    BL(0x80112C50u, hle_getLoopScrollDispPosX__14dBgParameter_cFf);
    ctx->f[31].u = ctx->f[1].u;
    R(3) = R(29);
    BL(0x80112C5Cu, hle_fn_80111F00);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[31].d);
    ctx->f[0].u = ctx->f[30].u ^ 0x8000000000000000ull;
    ctx->f[31].u = ctx->f[1].u ^ 0x8000000000000000ull;
    if ((cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
        ctx->f[31].u = ctx->f[0].u;
    }
    if ((cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[30].d), CR_BIT(ctx, 1))) {
        ctx->f[31].u = ctx->f[30].u;
    }
    R(3) = gm_u32(R(13) - 22656);
    NV_R(31, 0);
    LFS(1, R(29) + 172);
    BL(0x80112C90u, hle_getLoopScrollDispPosX__14dBgParameter_cFf);
    LFS(2, R(2) - 23788);
    LFS(0, R(29) + 172);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
    if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), CR_BIT(ctx, 0))) {
        R(3) = gm_u32(R(13) - 22656);
        NV_R(31, 1);
        LFS(0, R(29) + 268);
        LFS(1, R(3) + 56);
        cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[31].d);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[1].d);
        STFS(R(29) + 172, 0);
        if (CR_BIT(ctx, 0)) {
            LFS(0, R(2) - 23760);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[31].d);
            STFS(R(29) + 268, 0);
        }
    } else {
        R(3) = gm_u32(R(13) - 22656);
        ctx->f[1].u = ctx->f[0].u;
        LFS(30, R(3) + 64);
        BL(0x80112CE4u, hle_getLoopScrollDispPosX__14dBgParameter_cFf);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d + ctx->f[30].d);
        LFS(0, R(2) - 23788);
        LFS(1, R(29) + 172);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
            R(3) = gm_u32(R(13) - 22656);
            LFS(30, R(3) + 64);
            BL(0x80112D08u, hle_getLoopScrollDispPosX__14dBgParameter_cFf);
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d + ctx->f[30].d);
            LFS(1, R(2) - 23788);
            LFS(0, R(29) + 268);
            NV_R(31, 2);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
            cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[31].d);
            STFS(R(29) + 172, 1);
            if (CR_BIT(ctx, 1)) {
                LFS(0, R(2) - 23760);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[31].d);
                STFS(R(29) + 268, 0);
            }
        }
    }
    if (CMPS(R(31), 0) != 0 && CMPS(R(30), 0) != 0 && (ctx->f[1].u = ctx->f[31].u & ~0x8000000000000000ull, LFS(0, R(2) - 23716), ctx->f[1].d = frsp(ctx->f[1].d), (cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0)))) {
        if (CMPU(R(31), 0x1u) == 0) {
            STFS(R(29) + 268, 0);
        } else {
            LFS(0, R(2) - 23704);
            STFS(R(29) + 268, 0);
        }
    }
    R(0) = (uint32_t)-(int32_t)R(31);
    R(0) = R(0) | R(31);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80112DB0: (by use) */
static void hb_80112db0(GM_CTX) {
    I2_FN(0x80112DB0u);
    LFS(0, R(2) - 23728);
    NV_R(31, R(3));
    R(4) = gm_u32(R(13) - 22656);
    LFS(1, R(3) + 176);
    LFS(2, R(4) + 60);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2) && (LFS(0, R(4) + 68), ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d), cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2))), CR_BIT(ctx, 2))) {
        LFS(1, R(31) + 172);
        R(3) = R(4);
        BL(0x80112E0Cu, hle_getLoopScrollDispPosX__14dBgParameter_cFf);
        LFS(2, R(2) - 23788);
        LFS(0, R(31) + 172);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
        cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(13) - 22656);
            ctx->f[1].u = ctx->f[0].u;
            LFS(31, R(3) + 64);
            BL(0x80112E34u, hle_getLoopScrollDispPosX__14dBgParameter_cFf);
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d + ctx->f[31].d);
            LFS(1, R(2) - 23788);
            LFS(0, R(31) + 172);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
            cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(3) = 1;
                return;
            }
        }
    }
    R(3) = 0;
}

/* 0x80112E80: (by use) */
static void hb_80112e80(GM_CTX) {
    I2_FN(0x80112E80u);
    LFS(1, R(2) - 23700);
    NV_R(31, R(3));
    R(4) = gm_u32(R(13) - 22656);
    LFS(2, R(3) + 176);
    LFS(3, R(4) + 60);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[3].d);
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2) && (LFS(0, R(4) + 68), ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d - ctx->f[0].d), ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d), cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2))), CR_BIT(ctx, 2))) {
        LFS(1, R(31) + 172);
        R(3) = R(4);
        BL(0x80112EE0u, hle_getLoopScrollDispPosX__14dBgParameter_cFf);
        LFS(2, R(2) - 23696);
        LFS(0, R(31) + 172);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
        cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(13) - 22656);
            ctx->f[1].u = ctx->f[0].u;
            LFS(31, R(3) + 64);
            BL(0x80112F08u, hle_getLoopScrollDispPosX__14dBgParameter_cFf);
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d + ctx->f[31].d);
            LFS(1, R(2) - 23696);
            LFS(0, R(31) + 172);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[2].d);
            cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(3) = 1;
                return;
            }
        }
    }
    R(3) = 0;
}

/* 0x80112F50: (by use) */
static void hb_80112f50(GM_CTX) {
    I2_FN(0x80112F50u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    NV_R(31, R(3));
    BL(0x80112F6Cu, hle_CalculateDistanceFromActorsNextPosToFurthestPlayer);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(13) - 22272);
        R(0) = R(0) & 0x40u;
        if (CMPS(R(0), 0) != 0) {
            LFS(1, R(3) + 172);
            LFS(0, R(31) + 172);
            if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
                LFS(3, R(31) + 232);
                LFS(0, R(2) - 23824);
                if ((cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
                    LFS(2, R(2) - 23692);
                    LFS(1, R(31) + 268);
                    LFS(0, R(2) - 23688);
                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
                    STFS(R(31) + 232, 2);
                    STFS(R(31) + 268, 0);
                } else {
                    LFS(2, R(2) - 23684);
                    LFS(1, R(31) + 268);
                    LFS(0, R(2) - 23680);
                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
                    STFS(R(31) + 232, 2);
                    STFS(R(31) + 268, 0);
                }
            } else {
                LFS(3, R(31) + 232);
                LFS(0, R(2) - 23824);
                if ((cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
                    LFS(2, R(2) - 23692);
                    LFS(1, R(31) + 268);
                    LFS(0, R(2) - 23688);
                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d - ctx->f[2].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
                    STFS(R(31) + 232, 2);
                    STFS(R(31) + 268, 0);
                } else {
                    LFS(2, R(2) - 23684);
                    LFS(1, R(31) + 268);
                    LFS(0, R(2) - 23680);
                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d - ctx->f[2].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
                    STFS(R(31) + 232, 2);
                    STFS(R(31) + 268, 0);
                }
            }
            LFS(1, R(2) - 23788);
            LFS(0, R(31) + 176);
            LFS(2, R(3) + 176);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
            if ((cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
                LFS(3, R(31) + 236);
                LFS(0, R(2) - 23824);
                if ((cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
                    LFS(2, R(2) - 23692);
                    LFS(1, R(31) + 1996);
                    LFS(0, R(2) - 23688);
                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
                    STFS(R(31) + 236, 2);
                    STFS(R(31) + 1996, 0);
                } else {
                    LFS(2, R(2) - 23684);
                    LFS(1, R(31) + 1996);
                    LFS(0, R(2) - 23680);
                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
                    STFS(R(31) + 236, 2);
                    STFS(R(31) + 1996, 0);
                }
            } else {
                LFS(3, R(31) + 236);
                LFS(0, R(2) - 23824);
                if ((cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
                    LFS(2, R(2) - 23692);
                    LFS(1, R(31) + 1996);
                    LFS(0, R(2) - 23688);
                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d - ctx->f[2].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
                    STFS(R(31) + 236, 2);
                    STFS(R(31) + 1996, 0);
                } else {
                    LFS(2, R(2) - 23684);
                    LFS(1, R(31) + 1996);
                    LFS(0, R(2) - 23680);
                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d - ctx->f[2].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
                    STFS(R(31) + 236, 2);
                    STFS(R(31) + 1996, 0);
                }
            }
        } else {
            LFS(1, R(3) + 172);
            LFS(0, R(31) + 172);
            if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
                LFS(3, R(31) + 232);
                LFS(0, R(2) - 23824);
                if ((cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
                    LFS(2, R(2) - 23676);
                    LFS(1, R(31) + 268);
                    LFS(0, R(2) - 23708);
                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
                    STFS(R(31) + 232, 2);
                    STFS(R(31) + 268, 0);
                } else {
                    LFS(2, R(2) - 23672);
                    LFS(1, R(31) + 268);
                    LFS(0, R(2) - 23668);
                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
                    STFS(R(31) + 232, 2);
                    STFS(R(31) + 268, 0);
                }
            } else {
                LFS(3, R(31) + 232);
                LFS(0, R(2) - 23824);
                if ((cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
                    LFS(2, R(2) - 23676);
                    LFS(1, R(31) + 268);
                    LFS(0, R(2) - 23708);
                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d - ctx->f[2].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
                    STFS(R(31) + 232, 2);
                    STFS(R(31) + 268, 0);
                } else {
                    LFS(2, R(2) - 23672);
                    LFS(1, R(31) + 268);
                    LFS(0, R(2) - 23668);
                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d - ctx->f[2].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
                    STFS(R(31) + 232, 2);
                    STFS(R(31) + 268, 0);
                }
            }
            LFS(1, R(2) - 23788);
            LFS(0, R(31) + 176);
            LFS(2, R(3) + 176);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
            if ((cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
                LFS(3, R(31) + 236);
                LFS(0, R(2) - 23824);
                if ((cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
                    LFS(2, R(2) - 23676);
                    LFS(1, R(31) + 1996);
                    LFS(0, R(2) - 23708);
                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
                    STFS(R(31) + 236, 2);
                    STFS(R(31) + 1996, 0);
                } else {
                    LFS(2, R(2) - 23672);
                    LFS(1, R(31) + 1996);
                    LFS(0, R(2) - 23668);
                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
                    STFS(R(31) + 236, 2);
                    STFS(R(31) + 1996, 0);
                }
            } else {
                LFS(3, R(31) + 236);
                LFS(0, R(2) - 23824);
                if ((cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
                    LFS(2, R(2) - 23676);
                    LFS(1, R(31) + 1996);
                    LFS(0, R(2) - 23708);
                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d - ctx->f[2].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
                    STFS(R(31) + 236, 2);
                    STFS(R(31) + 1996, 0);
                } else {
                    LFS(2, R(2) - 23672);
                    LFS(1, R(31) + 1996);
                    LFS(0, R(2) - 23668);
                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d - ctx->f[2].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
                    STFS(R(31) + 236, 2);
                    STFS(R(31) + 1996, 0);
                }
            }
        }
    }
}

/* 0x80113260: (by use) */
static void hb_80113260(GM_CTX) {
    I2_FN(0x80113260u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 8;
    LFS(0, R(3) + 1976);
    LFS(2, R(3) + 1972);
    LFS(1, R(3) + 1968);
    STFS(sp + 8, 1);
    LFS(1, R(2) - 23664);
    STFS(sp + 12, 2);
    STFS(sp + 16, 0);
    LFS(0, R(3) + 180);
    R(3) = R(3) + 172;
    STFS(sp + 16, 0);
    BL(0x8011329Cu, hle_fn_80160D10);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x801132C0: (by use) */
static void hb_801132c0(GM_CTX) {
    I2_FN(0x801132C0u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 2040);
    R(0) = R(4) + 1;
    gm_set_u32(R(3) + 2040, R(0));
    if (CMPS(R(0), 3) >= 0) {
        R(3) = gm_u32(R(3) + 2064);
        R(4) = 20;
        R(5) = 0;
        BL(0x801132F8u, hle_hideFukidashiForLevel__8dGameComFiii);
        R(0) = 3;
        gm_set_u32(R(31) + 2040, R(0));
    }
}

/* 0x80113320: (by use) */
static void hb_80113320(GM_CTX) {
    I2_FN(0x80113320u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2028);
    if (CMPS(R(0), 1) == 0) {
        R(3) = 0;
    } else {
        R(3) = gm_u32(R(3) + 2064);
        BL(0x80113350u, hle_getPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0 && (R(4) = 83, BL(0x80113360u, hle_testFlag__10daPlBase_cFi), CMPS(R(3), 0) == 0)) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x80113374u, hle_fn_80112080);
            R(3) = R(31);
            BL(0x8011337Cu, hle_fn_80113490);
            R(3) = R(31) + 328;
            BL(0x80113384u, hle_removeFromList__13ActivePhysicsFv);
            R(0) = 0;
            gm_set_u8(R(31) + 2082, R(0));
            R(3) = 1;
        } else {
            R(3) = 0;
        }
    }
}

/* 0x801133B0: (by use) */
static void hb_801133b0(GM_CTX) {
    I2_FN(0x801133B0u);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 2028);
    if (CMPS(R(0), 1) != 0) {
        R(4) = gm_u32(R(3) + 2016);
        if (CMPS(R(4), 0) != 0) {
            R(0) = R(4) - 1;
            gm_set_u32(R(3) + 2016, R(0));
        } else {
            R(3) = gm_u32(R(3) + 2064);
            BL(0x801133F4u, hle_getPlayer__9daPyMng_cFi);
            NV_R(31, R(3));
            R(3) = R(3) + 3748;
            BL(0x80113400u, hle_fn_8005E780);
            if (CMPS(R(3), 0) != 0) {
                R(3) = 30;
                R(0) = 31;
                gm_set_u32(R(30) + 2016, R(3));
                R(3) = R(30);
                gm_set_u32(R(30) + 2020, R(0));
                BL(0x80113420u, hle_fn_801132C0);
                R(0) = gm_u32(R(30) + 2064);
                R(5) = 10;
                R(3) = gm_u32(R(13) - 22136);
                R(6) = 0;
                R(4) = (uint32_t)(int8_t)R(0);
                R(7) = 0;
                BL(0x8011343Cu, hle_shockMotor__8dQuake_cFScQ28dQuake_c12TYPE_SHOCK_eib);
                R(3) = R(31);
                BL(0x80113444u, hle_fn_80138D40);
                R(3) = R(30);
                R(4) = 1;
                BL(0x80113450u, hle_fn_80111D80);
                R(3) = R(30);
                BL(0x80113458u, hle_fn_80112F50);
            }
        }
    }
}

/* 0x80113470: (by use) */
static void hb_80113470(GM_CTX) {
    R(0) = gm_u32(R(3) + 2044);
    if (CMPS(R(0), 1) == 0) {
        R(3) = R(3) + 328;
        hle_ActivePhysics_AddToList(ctx, base);
    }
}

/* 0x80113490: (by use) */
static void hb_80113490(GM_CTX) {
    I2_FN(0x80113490u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2028);
    if (CMPS(R(0), 0) == 0) {
        R(3) = gm_u32(R(3) + 2064);
        R(4) = 20;
        R(5) = 0;
        BL(0x801134C0u, hle_hideFukidashiTemporarily__8dGameComFiii);
    }
    R(3) = 0x80320000u;
    R(5) = R(31) + 1932;
    R(3) = R(3) + 13136;
    R(4) = 0;
    R(6) = 0;
    R(7) = 0;
    BL(0x801134DCu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    R(3) = R(31);
    R(4) = 1;
    BL(0x801134E8u, hle_Delete__13dStageActor_cFUc);
}

/* 0x80113500: (by use) */
static void hb_80113500(GM_CTX) {
    I2_FN(0x80113500u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x80113520u, hle_fn_80112DB0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u32(R(30) + 2028);
        R(3) = 0;
        if (CMPS(R(0), 0) == 0 && (R(0) = gm_u32(R(30) + 2068), CMPU(R(0), 0x2u) == 0)) {
            R(3) = 1;
        }
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(30) + 328;
            BL(0x80113558u, hle_ActivePhysics_AddToList);
        }
        if (CMPS(R(31), 0) != 0) {
            R(4) = gm_u32(R(13) - 22384);
            R(3) = gm_u32(R(4) + 272);
            R(0) = R(3) - 1;
            gm_set_u32(R(4) + 272, R(0));
            R(3) = gm_u32(R(13) - 22384);
            R(0) = gm_u32(R(3) + 272);
            if (CMPU(R(0), 0x3u) > 0) {
                R(0) = 0;
                gm_set_u32(R(3) + 272, R(0));
            }
        }
        R(3) = R(30);
        R(4) = 1;
        BL(0x80113594u, hle_fn_801129C0);
        R(0) = gm_u8(R(30) + 840);
        if (CMPS(R(0), 2) != 0) {
            if (CMPS(R(0), 3) == 0) {
                LFS(0, R(2) - 23656);
                STFS(R(30) + 236, 0);
            }
        } else {
            LFS(0, R(2) - 23660);
            STFS(R(30) + 236, 0);
        }
        R(12) = gm_u32(R(30) + 96);
        R(4) = 0x80370000u;
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 212);
        R(4) = R(4) + 20872;
        ctx->ctr = R(12);
        { ctx->lr = 0x801135DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x80113600: (by use) */
static void hb_80113600(GM_CTX) {
    I2_FN(0x80113600u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2068);
    if (CMPS(R(0), 0) == 0) {
        R(3) = gm_u32(R(13) - 22656);
        LFS(1, R(31) + 172);
        BL(0x8011362Cu, hle_getLoopScrollDispPosX__14dBgParameter_cFf);
        STFS(R(31) + 172, 1);
        R(0) = gm_u8(R(31) + 840);
        R(3) = gm_u32(R(13) - 22656);
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        LFS(5, R(3) + 60);
        STFS(R(31) + 176, 5);
        if (CR_BIT(ctx, 2)) {
            R(4) = gm_u32(R(13) - 22656);
            R(3) = 0x802F0000u;
            R(0) = gm_u32(R(31) + 2032);
            ctx->f[1].d = frsp(ctx->f[1].d);
            LFS(3, R(4) + 64);
            R(3) = R(3) + 19368;
            LFS(2, R(2) - 23760);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            LFS(0, R(3) + R(0));
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[3].d);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[2].d);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
            STFS(R(31) + 172, 0);
        } else {
            if (CMPU(R(0), 0x3u) == 0) {
                R(4) = gm_u32(R(13) - 22656);
                ctx->f[2].d = frsp(ctx->f[1].d);
                R(0) = gm_u32(R(31) + 2032);
                R(3) = 0x802F0000u;
                LFS(3, R(4) + 64);
                R(3) = R(3) + 19368;
                LFS(0, R(2) - 23760);
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                LFS(1, R(2) - 23700);
                ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d * ctx->f[3].d);
                LFS(0, R(3) + R(0));
                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[3].d);
                STFS(R(31) + 172, 2);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
                R(3) = gm_u32(R(13) - 22656);
                LFS(2, R(3) + 68);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[2].d);
                STFS(R(31) + 172, 0);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[5].d - ctx->f[1].d);
                STFS(R(31) + 176, 0);
            } else {
                if (CMPS(R(0), 0) == 0) {
                    R(4) = gm_u32(R(13) - 22656);
                    ctx->f[2].d = frsp(ctx->f[1].d);
                    R(0) = gm_u32(R(31) + 2032);
                    R(3) = 0x802F0000u;
                    LFS(0, R(4) + 64);
                    R(3) = R(3) + 19368;
                    LFS(4, R(2) - 23700);
                    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                    LFS(1, R(2) - 23760);
                    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[4].d + ctx->f[0].d);
                    LFS(0, R(3) + R(0));
                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[3].d);
                    STFS(R(31) + 172, 2);
                    R(3) = gm_u32(R(13) - 22656);
                    LFS(2, R(3) + 68);
                    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[2].d);
                    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[4].d + ctx->f[1].d);
                    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[5].d - ctx->f[1].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
                    STFS(R(31) + 176, 0);
                } else {
                    ctx->f[0].d = frsp(ctx->f[1].d);
                    LFS(3, R(2) - 23700);
                    R(0) = gm_u32(R(31) + 2032);
                    R(3) = 0x802F0000u;
                    R(3) = R(3) + 19368;
                    LFS(1, R(2) - 23760);
                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d - ctx->f[3].d);
                    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                    LFS(0, R(3) + R(0));
                    STFS(R(31) + 172, 2);
                    R(3) = gm_u32(R(13) - 22656);
                    LFS(2, R(3) + 68);
                    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[2].d);
                    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d + ctx->f[1].d);
                    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[5].d - ctx->f[1].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
                    STFS(R(31) + 176, 0);
                }
            }
        }
    }
}

/* 0x80113790: (by use) */
static void hb_80113790(GM_CTX) {
    I2_FN(0x80113790u);
    LFS(0, R(2) - 23824);
    R(0) = 10;
    LFS(2, R(2) - 23812);
    LFS(1, R(2) - 23652);
    NV_R(31, R(3));
    LFS(5, R(3) + 172);
    LFS(4, R(3) + 176);
    LFS(3, R(3) + 180);
    STFS(R(3) + 1944, 5);
    STFS(R(3) + 1948, 4);
    STFS(R(3) + 1952, 3);
    gm_set_u16(R(3) + 1280, R(0));
    STFS(R(3) + 280, 2);
    STFS(R(3) + 284, 1);
    STFS(R(3) + 276, 0);
    STFS(R(3) + 236, 0);
    STFS(R(3) + 268, 0);
    R(4) = gm_u32(R(13) - 22384);
    R(5) = gm_u32(R(4) + 272);
    if (CMPU(R(5), 0x3u) > 0) {
        R(0) = 0;
        gm_set_u32(R(4) + 272, R(0));
        R(5) = 0;
    }
    R(0) = gm_u32(R(3) + 2036);
    gm_set_u32(R(3) + 2032, R(5));
    if (CMPS(R(0), 0) == 0) {
        R(4) = gm_u32(R(13) - 22704);
        R(0) = gm_u32(R(3) + 2068);
        R(4) = (R(4) + 0x90000u);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        R(0) = gm_u8(R(4) + 121);
        if (CR_BIT(ctx, 2)) {
            if (CMPS(R(0), 1) != 0) {
                if (CMPS(R(0), 0) != 0) {
                    if (CMPS(R(0), 3) != 0) {
                        R(0) = 1;
                        gm_set_u8(R(3) + 840, R(0));
                    } else {
                        R(0) = 3;
                        gm_set_u8(R(3) + 840, R(0));
                    }
                } else {
                    R(0) = 0;
                    gm_set_u8(R(3) + 840, R(0));
                }
            } else {
                R(0) = 2;
                gm_set_u8(R(3) + 840, R(0));
            }
        } else {
            if (CMPS(R(0), 1) != 0 && CMPS(R(0), 3) != 0) {
                R(3) = gm_u32(R(13) - 22656);
                LFS(0, R(2) - 23760);
                LFS(2, R(3) + 64);
                LFS(1, R(31) + 172);
                ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[0].d * ctx->f[2].d);
                BL(0x801138E0u, hle_getLoopScrollDispPosX__14dBgParameter_cFf);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[31].d + ctx->f[1].d);
                LFS(0, R(31) + 172);
                if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
                    R(0) = 1;
                    gm_set_u8(R(31) + 840, R(0));
                } else {
                    R(0) = 0;
                    gm_set_u8(R(31) + 840, R(0));
                }
            } else {
                R(4) = gm_u32(R(13) - 22656);
                LFS(0, R(2) - 23760);
                LFS(1, R(4) + 68);
                LFS(2, R(4) + 60);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
                LFS(0, R(3) + 176);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
                if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
                    R(0) = 3;
                    gm_set_u8(R(3) + 840, R(0));
                } else {
                    R(0) = 2;
                    gm_set_u8(R(3) + 840, R(0));
                }
            }
        }
    }
    R(3) = R(31);
    BL(0x8011390Cu, hle_fn_80113600);
    R(4) = gm_u32(R(13) - 22384);
    R(3) = gm_u32(R(4) + 272);
    R(0) = R(3) + 1;
    gm_set_u32(R(4) + 272, R(0));
}

/* 0x80113940: (by use) */
static void hb_80113940(GM_CTX) {
}

/* 0x80113950: (by use) */
static void hb_80113950(GM_CTX) {
    I2_FN(0x80113950u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 2068);
    if (CMPU(R(0), 0x2u) == 0) {
        R(4) = 1;
        BL(0x80113980u, hle_fn_80112C10);
        R(3) = R(31);
        R(4) = 1;
        BL(0x8011398Cu, hle_fn_80112B30);
    }
    R(3) = R(31);
    BL(0x80113994u, hle_fn_80113600);
    R(0) = gm_u16(R(31) + 1280);
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(R(31) + 2068);
        if (CMPS(R(0), 0) == 0) {
            R(3) = gm_u8(R(31) + 840);
            R(0) = R(3) - 2;
            if (CMPU(R(0), 0x1u) > 0) {
                if (CMPS(R(3), 0) >= 0) {
                    if (CMPS(R(3), 1) <= 0) {
                        R(3) = R(31);
                        R(4) = 0;
                        BL(0x80113A2Cu, hle_fn_80112C10);
                        R(0) = gm_u8(R(31) + 840);
                        if (CMPS(R(0), 0) == 0) {
                            R(3) = gm_u32(R(13) - 22656);
                            LFS(1, R(31) + 172);
                            LFS(31, R(3) + 64);
                            BL(0x80113A48u, hle_getLoopScrollDispPosX__14dBgParameter_cFf);
                            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[31].d);
                            LFS(0, R(2) - 23700);
                            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
                            STFS(R(31) + 172, 0);
                        } else {
                            R(3) = gm_u32(R(13) - 22656);
                            LFS(1, R(31) + 172);
                            BL(0x80113A68u, hle_getLoopScrollDispPosX__14dBgParameter_cFf);
                            LFS(0, R(2) - 23700);
                            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
                            STFS(R(31) + 172, 0);
                        }
                    }
                }
            } else {
                R(3) = R(31);
                R(4) = 0;
                BL(0x801139DCu, hle_fn_80112B30);
                R(0) = gm_u8(R(31) + 840);
                if (CMPU(R(0), 0x2u) == 0) {
                    R(3) = gm_u32(R(13) - 22656);
                    LFS(0, R(2) - 23700);
                    LFS(1, R(3) + 60);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
                    STFS(R(31) + 176, 0);
                } else {
                    R(3) = gm_u32(R(13) - 22656);
                    LFS(0, R(2) - 23700);
                    LFS(1, R(3) + 68);
                    LFS(2, R(3) + 60);
                    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
                    STFS(R(31) + 176, 0);
                }
            }
        }
        R(12) = gm_u32(R(31) + 96);
        R(4) = 0x80370000u;
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 212);
        R(4) = R(4) + 20808;
        ctx->ctr = R(12);
        { ctx->lr = 0x80113A90u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80113AB0: (by use) */
static void hb_80113ab0(GM_CTX) {
    R(0) = gm_u32(R(3) + 2028);
    if (CMPS(R(0), 0) == 0) {
        R(3) = gm_u32(R(3) + 2064);
        R(4) = 20;
        hle_showFukidashi__8dGameComFii(ctx, base);
    }
}

/* 0x80113AD0: (by use) */
static void hb_80113ad0(GM_CTX) {
}

/* 0x80113AE0: (by use) */
static void hb_80113ae0(GM_CTX) {
    I2_FN(0x80113AE0u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(13) - 22704);
    R(3) = gm_u32(R(13) - 22656);
    R(4) = (R(4) + 0x90000u);
    LFS(1, R(31) + 172);
    LFS(0, R(3) + 60);
    LFS(2, R(4) - 340);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
    ctx->f[30].u = ctx->f[0].u ^ 0x8000000000000000ull;
    BL(0x80113B28u, hle_getLoopScrollDispPosX__14dBgParameter_cFf);
    ctx->f[31].u = ctx->f[1].u;
    R(3) = R(31);
    BL(0x80113B34u, hle_fn_80111F00);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[31].d);
    R(0) = gm_u8(R(31) + 840);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    ctx->f[31].u = ctx->f[0].u ^ 0x8000000000000000ull;
    if (!(CR_BIT(ctx, 2))) {
        if (CMPS(R(0), 3) != 0) {
            if (CMPS(R(0), 0) != 0) {
                if (CMPS(R(0), 1) == 0) {
                    R(3) = R(31);
                    R(4) = 0;
                    BL(0x80113BE4u, hle_fn_80112B30);
                    LFS(0, R(2) - 23820);
                    LFS(1, R(2) - 23656);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[31].d);
                    STFS(R(31) + 268, 1);
                    if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
                        STFS(R(31) + 268, 0);
                    }
                }
            } else {
                R(3) = R(31);
                R(4) = 0;
                BL(0x80113BB8u, hle_fn_80112B30);
                LFS(0, R(2) - 23820);
                LFS(1, R(2) - 23660);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[31].d - ctx->f[0].d);
                STFS(R(31) + 268, 1);
                if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
                    STFS(R(31) + 268, 0);
                }
            }
        } else {
            R(3) = R(31);
            R(4) = 0;
            BL(0x80113B94u, hle_fn_80112C10);
            LFS(0, R(2) - 23656);
            STFS(R(31) + 236, 0);
            if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[30].d), CR_BIT(ctx, 0))) {
                STFS(R(31) + 236, 30);
            }
        }
    } else {
        R(3) = R(31);
        R(4) = 0;
        BL(0x80113B70u, hle_fn_80112C10);
        LFS(0, R(2) - 23660);
        STFS(R(31) + 236, 0);
        if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[30].d), CR_BIT(ctx, 1))) {
            STFS(R(31) + 236, 30);
        }
    }
    R(3) = R(31);
    R(4) = 1;
    BL(0x80113C0Cu, hle_fn_80113500);
    R(3) = R(31);
    BL(0x80113C14u, hle_fn_80113470);
    LFS(1, R(31) + 268);
    R(3) = R(31);
    LFS(0, R(2) - 23824);
    STFS(R(31) + 244, 1);
    STFS(R(31) + 240, 0);
    BL(0x80113C2Cu, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x80113C34u, hle_doSpriteMovement);
    R(0) = gm_u32(R(31) + 2068);
    if (CMPU(R(0), 0x2u) == 0) {
        R(3) = R(31);
        R(4) = 1;
        BL(0x80113C4Cu, hle_fn_80112C10);
        R(3) = R(31);
        R(4) = 1;
        BL(0x80113C58u, hle_fn_80112B30);
    }
}

/* 0x80113C80: (by use) */
static void hb_80113c80(GM_CTX) {
    R(5) = 0;
    R(4) = 50;
    gm_set_u16(R(3) + 1280, R(5));
    R(0) = 1;
    gm_set_u16(R(3) + 1282, R(4));
    LFS(0, R(13) - 25600);
    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
    gm_set_u8(R(3) + 2080, R(5));
    STFS(R(3) + 1996, 0);
    gm_set_u8(R(3) + 2078, R(0));
}

/* 0x80113CB0: (by use) */
static void hb_80113cb0(GM_CTX) {
}

/* 0x80113CC0: (by use) */
static void hb_80113cc0(GM_CTX) {
    I2_FN(0x80113CC0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u16(R(3) + 1280);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0;
        BL(0x80113CE8u, hle_fn_801129C0);
        LFS(0, R(13) - 25604);
        ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
        { uint32_t ea_ = sp + 8; st64(base, ea_, ctx->f[0].u); }
        R(0) = gm_u32(sp + 12);
        gm_set_u16(R(31) + 1280, R(0));
    }
    R(0) = gm_u16(R(31) + 1282);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31);
        BL(0x80113D10u, hle_fn_80112810);
    } else {
        LFS(1, R(31) + 1996);
        R(3) = R(31) + 236;
        LFS(2, R(2) - 23652);
        BL(0x80113D24u, hle_fn_8015F470);
    }
    R(3) = R(31);
    R(4) = 1;
    BL(0x80113D30u, hle_fn_80112B30);
    R(3) = R(31);
    R(4) = 1;
    BL(0x80113D3Cu, hle_fn_80112C10);
    R(3) = R(31);
    BL(0x80113D44u, hle_fn_80113470);
    LFS(0, R(31) + 268);
    R(3) = R(31);
    STFS(R(31) + 244, 0);
    BL(0x80113D54u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x80113D5Cu, hle_fn_801133B0);
    LFS(0, R(2) - 23824);
    R(3) = R(31);
    STFS(R(31) + 240, 0);
    BL(0x80113D6Cu, hle_doSpriteMovement);
    R(3) = R(31);
    BL(0x80113D74u, hle_fn_80113320);
}

/* 0x80113D90: (by use) */
static void hb_80113d90(GM_CTX) {
    I2_FN(0x80113D90u);
    NV_R(31, R(3));
    R(3) = R(3) + 328;
    BL(0x80113DB4u, hle_removeFromList__13ActivePhysicsFv);
    R(3) = gm_u32(R(13) - 22656);
    LFS(0, R(2) - 23760);
    LFS(2, R(3) + 64);
    LFS(1, R(31) + 172);
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[0].d * ctx->f[2].d);
    BL(0x80113DCCu, hle_getLoopScrollDispPosX__14dBgParameter_cFf);
    R(3) = gm_u32(R(13) - 22384);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[31].d + ctx->f[1].d);
    R(0) = gm_u32(R(3) + 348);
    if (CMPS(R(0), 1) == 0) {
        LFS(0, R(31) + 172);
        cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            LFS(0, R(2) - 23648);
            STFS(R(31) + 268, 0);
        } else {
            LFS(0, R(2) - 23712);
            STFS(R(31) + 268, 0);
        }
    } else {
        LFS(0, R(2) - 23648);
        STFS(R(31) + 268, 0);
    }
}

/* 0x80113E30: (by use) */
static void hb_80113e30(GM_CTX) {
}

/* 0x80113E40: (by use) */
static void hb_80113e40(GM_CTX) {
    I2_FN(0x80113E40u);
    NV_R(31, R(3));
    BL(0x80113E58u, hle_fn_80112E80);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u16(R(31) + 1282);
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(31);
            BL(0x80113E74u, hle_fn_80112810);
        } else {
            LFS(1, R(31) + 1996);
            R(3) = R(31) + 236;
            LFS(2, R(2) - 23652);
            BL(0x80113E88u, hle_fn_8015F470);
        }
        LFS(1, R(31) + 268);
        R(3) = R(31);
        LFS(0, R(2) - 23824);
        STFS(R(31) + 244, 1);
        STFS(R(31) + 240, 0);
        BL(0x80113EA0u, hle_HandleXSpeed);
        R(3) = R(31);
        BL(0x80113EA8u, hle_doSpriteMovement);
    }
    R(3) = gm_u32(R(13) - 22384);
    R(0) = gm_u32(R(3) + 348);
    if (CMPS(R(0), 0) == 0) {
        R(3) = gm_u32(R(13) - 22656);
        LFS(1, R(31) + 172);
        BL(0x80113EC4u, hle_getLoopScrollDispPosX__14dBgParameter_cFf);
        LFS(0, R(31) + 172);
        cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            R(0) = 1;
            gm_set_u8(R(31) + 840, R(0));
        } else {
            R(0) = 0;
            gm_set_u8(R(31) + 840, R(0));
        }
        R(0) = gm_u32(R(31) + 2068);
        if (CMPU(R(0), 0x2u) == 0) {
            R(0) = 0;
            gm_set_u32(R(31) + 2068, R(0));
        }
        R(3) = R(31);
        BL(0x80113F04u, hle_fn_80112DB0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31) + 328;
            BL(0x80113F14u, hle_ActivePhysics_AddToList);
            R(12) = gm_u32(R(31) + 96);
            R(4) = 0x80370000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = R(4) + 20872;
            ctx->ctr = R(12);
            { ctx->lr = 0x80113F30u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(0) = 1;
            gm_set_u32(R(31) + 2036, R(0));
            R(4) = 0x80370000u;
            R(3) = R(31);
            R(12) = gm_u32(R(31) + 96);
            R(4) = R(4) + 20744;
            R(12) = gm_u32(R(12) + 212);
            ctx->ctr = R(12);
            { ctx->lr = 0x80113F58u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = R(31);
    BL(0x80113F60u, hle_fn_80113470);
    R(3) = R(31);
    BL(0x80113F68u, hle_fn_80113320);
}

/* 0x80113F80: (by use) */
static void hb_80113f80(GM_CTX) {
}

/* 0x80113F90: (by use) */
static void hb_80113f90(GM_CTX) {
}

/* 0x80113FA0: (by use) */
static void hb_80113fa0(GM_CTX) {
    I2_FN(0x80113FA0u);
    NV_R(31, R(3));
    BL(0x80113FB8u, hle_fn_80112120);
    R(12) = gm_u32(R(31) + 96);
    R(4) = 0x80370000u;
    R(3) = R(31);
    R(12) = gm_u32(R(12) + 212);
    R(4) = R(4) + 21064;
    ctx->ctr = R(12);
    { ctx->lr = 0x80113FD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    R(4) = 1;
    BL(0x80113FE0u, hle_fn_80112B30);
    R(3) = R(31);
    R(4) = 1;
    BL(0x80113FECu, hle_fn_80112C10);
}

/* 0x80114000: (by use) */
static void hb_80114000(GM_CTX) {
    R(4) = 30;
    R(0) = 0;
    gm_set_u32(R(3) + 2016, R(4));
    gm_set_u32(R(3) + 2052, R(0));
}

/* 0x80114020: (by use) */
static void hb_80114020(GM_CTX) {
    LFS(2, R(3) + 2192);
    R(0) = 0;
    LFS(1, R(3) + 2196);
    LFS(0, R(2) - 23824);
    gm_set_u8(R(3) + 2177, R(0));
    STFS(R(3) + 232, 2);
    STFS(R(3) + 236, 1);
    STFS(R(3) + 240, 0);
}

/* 0x80114050: (by use) */
static void hb_80114050(GM_CTX) {
    I2_FN(0x80114050u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 2177);
    if (CMPS(R(0), 0) == 0) {
        LFS(2, R(3) + 172);
        LFS(1, R(3) + 176);
        LFS(0, R(3) + 180);
        STFS(R(3) + 2180, 2);
        STFS(R(3) + 2184, 1);
        STFS(R(3) + 2188, 0);
    }
    R(3) = R(31);
    NV_R(29, 0);
    BL(0x8011409Cu, hle_fn_80113260);
    if (CMPS(R(3), 0) != 0) {
        NV_R(29, 1);
    }
    R(0) = gm_u8(R(31) + 2177);
    if (CMPS(R(0), 0) == 0) {
        LFS(2, R(31) + 176);
        R(0) = 1;
        LFS(1, R(31) + 2184);
        LFS(3, R(31) + 180);
        ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[2].d - ctx->f[1].d);
        LFS(0, R(31) + 2188);
        LFS(2, R(31) + 172);
        ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d - ctx->f[0].d);
        LFS(1, R(31) + 2180);
        LFS(0, R(2) - 23824);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
        STFS(sp + 12, 4);
        STFS(sp + 16, 3);
        STFS(sp + 8, 1);
        STFS(R(31) + 2192, 1);
        STFS(R(31) + 2196, 4);
        STFS(R(31) + 2200, 0);
        gm_set_u8(R(31) + 2177, R(0));
    }
    R(3) = R(31);
    R(4) = 1;
    BL(0x80114108u, hle_fn_80112B30);
    NV_R(30, R(3));
    R(3) = R(31);
    R(4) = 1;
    BL(0x80114118u, hle_fn_80112C10);
    if (CMPS(R(3), 0) != 0 || CMPS(R(30), 0) != 0) {
        NV_R(29, 1);
    }
    if (CMPS(R(29), 0) != 0) {
        LFS(3, R(31) + 2012);
        LFS(0, R(31) + 176);
        LFS(2, R(31) + 180);
        LFS(1, R(31) + 172);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[3].d);
        STFS(sp + 20, 1);
        STFS(sp + 24, 0);
        STFS(sp + 28, 2);
        LFS(1, R(31) + 2008);
        BL(0x8011415Cu, __cvt_fp2unsigned_802DCC4C);
        LFS(1, R(31) + 2004);
        NV_R(30, R(3));
        BL(0x80114168u, __cvt_fp2unsigned_802DCC4C);
        R(5) = R(3);
        R(3) = R(31);
        R(6) = R(30);
        R(4) = sp + 20;
        R(7) = 0;
        BL(0x80114180u, hle_fn_801121B0);
        NV_R(30, R(3));
        R(3) = R(31);
        NV_R(29, 0);
        BL(0x80114190u, hle_fn_80112440);
        if (CMPS(R(3), 0) != 0) {
            NV_R(29, 255);
        }
        R(0) = gm_u8(R(31) + 2156);
        R(4) = 0;
        if (CMPS(R(0), 0) != 0) {
            if (CMPS(R(30), 0) == 0 && CMPS(R(29), 0) == 0) {
                R(4) = 1;
                R(3) = 0;
                R(0) = 30;
                gm_set_u8(R(31) + 2156, R(3));
                gm_set_u32(R(31) + 2172, R(0));
                gm_set_u8(R(31) + 2176, R(4));
            } else {
                LFS(1, R(31) + 172);
                LFS(0, R(31) + 2160);
                LFS(2, R(2) - 23772);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
                ctx->f[0].u = ctx->f[0].u & ~0x8000000000000000ull;
                ctx->f[0].d = frsp(ctx->f[0].d);
                cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[2].d);
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    LFS(1, R(31) + 176);
                    LFS(0, R(31) + 2164);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
                    ctx->f[0].u = ctx->f[0].u & ~0x8000000000000000ull;
                    ctx->f[0].d = frsp(ctx->f[0].d);
                    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[2].d);
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                    if (CR_BIT(ctx, 2)) {
                        R(4) = 0;
                    }
                }
            }
        }
        R(0) = gm_u32(R(13) - 22964);
        if (CMPS(R(0), 0) != 0) {
            R(4) = 0;
        }
        if (CMPS(R(4), 0) != 0) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x80114244u, hle_fn_80112080);
            R(3) = R(31);
            BL(0x8011424Cu, hle_fn_80113490);
            R(3) = R(31) + 328;
            BL(0x80114254u, hle_removeFromList__13ActivePhysicsFv);
            R(0) = 0;
            gm_set_u8(R(31) + 2082, R(0));
        } else {
            R(12) = gm_u32(R(31) + 96);
            R(4) = 0x80370000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = R(4) + 20872;
            ctx->ctr = R(12);
            { ctx->lr = 0x8011427Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            LFS(2, R(31) + 1968);
            R(3) = 30;
            LFS(1, R(31) + 1972);
            R(0) = 0;
            LFS(0, R(31) + 1976);
            STFS(R(31) + 2088, 2);
            STFS(R(31) + 2092, 1);
            STFS(R(31) + 2096, 0);
            gm_set_u32(R(31) + 2172, R(3));
            gm_set_u8(R(31) + 2156, R(0));
        }
    } else {
        R(3) = R(31) + 184;
        R(4) = R(31) + 172;
        BL(0x801142B4u, fn_801C1650);
        BL(0x801142B8u, sqrt__Q23EGG7Math_f_Ff_802BE470);
        LFS(0, R(2) - 23652);
        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0)) && (R(3) = gm_u32(R(31) + 2052), R(0) = R(3) + 1, gm_set_u32(R(31) + 2052, R(0)), CMPS(R(0), 5) >= 0)) {
            R(12) = gm_u32(R(31) + 96);
            R(4) = 0x80370000u;
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 212);
            R(4) = R(4) + 20872;
            ctx->ctr = R(12);
            { ctx->lr = 0x801142F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            LFS(2, R(31) + 1968);
            R(0) = 0;
            LFS(1, R(31) + 1972);
            LFS(0, R(31) + 1976);
            STFS(R(31) + 2088, 2);
            STFS(R(31) + 2092, 1);
            STFS(R(31) + 2096, 0);
            gm_set_u32(R(31) + 2052, R(0));
        }
    }
}

/* 0x80114330: daEnHatenaBalloon_c::(by use) virtual (vtable 0x80323368 + 0x150) */
static void hb_vf150(GM_CTX) {
    R(3) = 0;
}

/* 0x80114340: daEnHatenaBalloon_c::dtor (vtable 0x80323368 + 0x48) */
static void hb_dtor(GM_CTX) {
    I2_FN(0x80114340u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(4) = (uint32_t)-1;
        R(3) = R(3) + 2100;
        BL(0x80114370u, hle_fn_8016A780);
        R(3) = R(30) + 1840;
        R(4) = (uint32_t)-1;
        BL(0x8011437Cu, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x6F8u; ctx->xer_ca = R(3) < a_; }
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0;
            BL(0x8011438Cu, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1720;
        R(4) = (uint32_t)-1;
        BL(0x80114398u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1676;
        R(4) = (uint32_t)-1;
        BL(0x801143A4u, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(30) + 1632;
        R(4) = (uint32_t)-1;
        BL(0x801143B0u, hle___dt__Q23m3d11anmTexPat_cFv);
        R(3) = R(30) + 1588;
        R(4) = (uint32_t)-1;
        BL(0x801143BCu, hle___dt__Q23m3d11anmTexPat_cFv);
        { uint32_t a_ = R(30); R(3) = a_ + 0x5FCu; ctx->xer_ca = R(3) < a_; }
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0;
            BL(0x801143CCu, hle___dt__Q23m3d6fanm_cFv);
        }
        { uint32_t a_ = R(30); R(3) = a_ + 0x5C4u; ctx->xer_ca = R(3) < a_; }
        if (CMPS(R(3), 0) != 0) {
            R(4) = 0;
            BL(0x801143DCu, hle___dt__Q23m3d6fanm_cFv);
        }
        R(3) = R(30) + 1412;
        R(4) = (uint32_t)-1;
        BL(0x801143E8u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1348;
        R(4) = (uint32_t)-1;
        BL(0x801143F4u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(30) + 1316;
        R(4) = (uint32_t)-1;
        BL(0x80114400u, hle___dt__16dHeapAllocator_cFv);
        R(3) = R(30);
        R(4) = 0;
        BL(0x8011440Cu, hle___dt__5dEn_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x8011441Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* 0x80114440: (by use) */
static void hb_80114440(GM_CTX) {
    I2_FN(0x80114440u);
    gptr sp = gm_frame_sp;
    NV_R(28, 0x80320000u);
    NV_R(29, 0x80370000u);
    NV_R(28, (R(28) + 13016));
    R(3) = R(28) + 832;
    NV_R(27, gm_u32(R(28) + 832));
    R(6) = R(28) + 844;
    R(5) = R(28) + 856;
    R(12) = gm_u32(R(3) + 4);
    NV_R(29, (R(29) + 20728));
    R(11) = gm_u32(R(3) + 8);
    R(4) = R(28) + 1048;
    R(10) = gm_u32(R(28) + 844);
    R(3) = R(29) + 16;
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 856);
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
    BL(0x801144C4u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80320000u);
    R(3) = R(29) + 16;
    NV_R(27, gm_u32(sp + 212));
    NV_R(30, (R(30) + 14308));
    R(12) = gm_u32(sp + 216);
    NV_R(31, 0x80110000u);
    R(11) = gm_u32(sp + 220);
    R(4) = R(31) + 18752;
    R(10) = gm_u32(sp + 200);
    R(5) = R(29) + 0;
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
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
    BL(0x8011452Cu, __register_global_object_802DC780);
    R(3) = R(28) + 868;
    R(6) = R(28) + 880;
    R(5) = R(28) + 892;
    NV_R(27, gm_u32(R(28) + 868));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1092;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 80;
    R(10) = gm_u32(R(28) + 880);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 892);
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
    BL(0x8011458Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 80;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) + 18752;
    R(11) = gm_u32(sp + 184);
    R(5) = R(29) + 64;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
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
    BL(0x801145E8u, __register_global_object_802DC780);
    R(3) = R(28) + 904;
    R(6) = R(28) + 916;
    R(5) = R(28) + 928;
    NV_R(27, gm_u32(R(28) + 904));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1136;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 144;
    R(10) = gm_u32(R(28) + 916);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 928);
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
    BL(0x80114648u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 144;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 18752;
    R(11) = gm_u32(sp + 148);
    R(5) = R(29) + 128;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(29) + 144, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x801146A4u, __register_global_object_802DC780);
    R(3) = R(28) + 940;
    R(6) = R(28) + 952;
    R(5) = R(28) + 964;
    NV_R(27, gm_u32(R(28) + 940));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1172;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 208;
    R(10) = gm_u32(R(28) + 952);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 964);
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
    BL(0x80114704u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 208;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 18752;
    R(11) = gm_u32(sp + 112);
    R(5) = R(29) + 192;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(29) + 208, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80114760u, __register_global_object_802DC780);
    R(3) = R(28) + 976;
    R(6) = R(28) + 988;
    R(5) = R(28) + 1000;
    NV_R(27, gm_u32(R(28) + 976));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1208;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 272;
    R(10) = gm_u32(R(28) + 988);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1000);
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
    BL(0x801147C0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 272;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 18752;
    R(11) = gm_u32(sp + 76);
    R(5) = R(29) + 256;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(29) + 272, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8011481Cu, __register_global_object_802DC780);
    R(3) = R(28) + 1012;
    R(6) = R(28) + 1024;
    R(5) = R(28) + 1036;
    NV_R(27, gm_u32(R(28) + 1012));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1248;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 336;
    R(10) = gm_u32(R(28) + 1024);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1036);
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
    BL(0x8011487Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 336;
    NV_R(28, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 18752;
    R(10) = gm_u32(sp + 20);
    R(5) = R(29) + 320;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 336, R(30));
    gm_set_u32(R(3) + 12, R(28));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x801148D8u, __register_global_object_802DC780);
    LFS(3, R(2) - 23816);
    R(4) = R(29) + 396;
    LFS(5, R(2) - 23664);
    R(5) = R(29) + 384;
    LFS(4, R(2) - 23788);
    R(3) = R(29) + 408;
    LFS(2, R(2) - 23644);
    R(11) = sp + 256;
    LFS(1, R(2) - 23640);
    LFS(0, R(2) - 23636);
    STFS(R(29) + 384, 5);
    STFS(R(5) + 4, 5);
    STFS(R(5) + 8, 4);
    STFS(R(29) + 396, 3);
    STFS(R(4) + 4, 3);
    STFS(R(4) + 8, 2);
    STFS(R(29) + 408, 3);
    STFS(R(3) + 4, 1);
    STFS(R(3) + 8, 0);
}

/* 0x80114AC0: daEnemyIce_c build (profile ENEMY_ICE, 414): new daEnemyIce_c */
static void ei_build(GM_CTX) {
    I2_FN(0x80114AC0u);
    R(3) = 1720;
    BL(0x80114AE0u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        BL(0x80114AF0u, hle___ct__13dActorState_cFv);
        R(4) = 0x80320000u;
        R(3) = R(30) + 976;
        R(4) = R(4) + 14480;
        gm_set_u32(R(30) + 96, R(4));
        BL(0x80114B04u, hle___ct__16dHeapAllocator_cFv);
        NV_R(31, 0);
        gm_set_u32(R(30) + 1004, R(31));
        R(3) = R(30) + 1008;
        BL(0x80114B14u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(30) + 1072, R(31));
        R(3) = 0x80330000u;
        R(3) = R(3) - 27176;
        gm_set_u32(R(30) + 1076, R(3));
        R(3) = R(30) + 1088;
        gm_set_u32(R(30) + 1080, R(31));
        gm_set_u32(R(30) + 1084, R(31));
        BL(0x80114B34u, hle___ct__12mAllocator_cFv);
        R(3) = 0x80330000u;
        R(3) = R(3) - 27272;
        gm_set_u32(R(30) + 1076, R(3));
        R(3) = R(30) + 1120;
        gm_set_u32(R(30) + 1116, R(31));
        BL(0x80114B4Cu, hle___ct__9dBg_ctr_cFv);
        NV_R(29, (R(30) + 1420));
        gm_set_u32(R(30) + 1416, R(31));
        R(3) = R(29);
        BL(0x80114B5Cu, hle___ct__Q23EGG6EffectFv);
        R(3) = 0x80330000u;
        R(3) = R(3) - 26280;
        gm_set_u32(R(29) + 0, R(3));
        gm_set_u32(R(29) + 276, R(31));
        gm_set_u32(R(29) + 280, R(31));
        gm_set_u8(R(29) + 284, R(31));
        gm_set_u8(R(29) + 285, R(31));
        gm_set_u32(R(29) + 288, R(31));
        gm_set_u32(R(29) + 292, R(31));
    }
    R(3) = R(30);
}

/* 0x80114BA0: daEnemyIce_c::create (vtable 0x80323890 + 0x8) */
static void ei_create(GM_CTX) {
    I2_FN(0x80114BA0u);
    NV_R(31, R(3));
    BL(0x80114BB8u, hle_fn_80114C40);
    R(3) = R(31) + 1076;
    R(4) = 0;
    R(5) = 0;
    BL(0x80114BC8u, hle_setEntryByte34__Q23m3d11anmTexSrt_cFUci);
    LFS(1, R(2) - 23632);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 1076;
    BL(0x80114BD8u, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(0) = gm_u32(R(31) + 4);
    R(0) = rotl32(R(0), 24) & 0x1u;
    if (CMPS(R(0), 0) != 0) {
        R(0) = 0;
        gm_set_u32(R(31) + 1412, R(0));
    } else {
        R(0) = 1;
        gm_set_u32(R(31) + 1412, R(0));
    }
    R(3) = R(31);
    BL(0x80114C00u, hle_fn_80114ED0);
    R(12) = gm_u32(R(31) + 916);
    R(4) = 0x80370000u;
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = R(4) + 21312;
    ctx->ctr = R(12);
    { ctx->lr = 0x80114C1Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80114C40: (by use) */
static void ei_80114c40(GM_CTX) {
    I2_FN(0x80114C40u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, 0x80320000u);
    NV_R(30, (R(30) + 14360));
    NV_R(28, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(3) = R(3) + 976;
    R(5) = gm_u32(R(4) + 31816);
    R(4) = (uint32_t)-1;
    NV_R(29, R(0) & 0xFu);
    BL(0x80114C8Cu, hle_createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl);
    R(3) = gm_u32(R(13) - 22088);
    R(5) = R(30) + 64;
    R(4) = R(13) - 25480;
    R(3) = R(3) + 4;
    BL(0x80114CA0u, hle__Z19RetrieveFileFromArcPvPcS0_);
    NV_R(29, rotl32(R(29), 2) & 0xFFFFFFFCu);
    R(4) = R(30) + 16;
    gm_set_u32(R(28) + 1004, R(3));
    R(3) = R(28) + 1004;
    R(4) = gm_u32(R(4) + R(29));
    BL(0x80114CB8u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 20, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1008;
    R(4) = sp + 20;
    R(5) = R(28) + 976;
    R(6) = 32;
    R(7) = 1;
    R(8) = 0;
    BL(0x80114CDCu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1008;
    BL(0x80114CE4u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(4) = R(30) + 40;
    R(3) = R(28) + 1004;
    R(4) = gm_u32(R(4) + R(29));
    BL(0x80114CF4u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(28) + 1072, R(3));
    R(4) = sp + 16;
    R(5) = sp + 12;
    R(6) = R(28) + 976;
    gm_set_u32(sp + 12, R(3));
    R(3) = R(28) + 1076;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 16, R(31));
    BL(0x80114D1Cu, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(0) = gm_u32(R(28) + 1072);
    R(3) = R(28) + 1076;
    gm_set_u32(sp + 8, R(0));
    R(4) = R(28) + 1008;
    R(5) = sp + 8;
    R(6) = 0;
    R(7) = 0;
    BL(0x80114D3Cu, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(3) = R(28) + 976;
    BL(0x80114D44u, hle_adjustFrmHeap__16dHeapAllocator_cFv);
}

/* 0x80114D70: daEnemyIce_c::execute (vtable 0x80323890 + 0x20) */
static void ei_execute(GM_CTX) {
    I2_FN(0x80114D70u);
    NV_R(31, R(3));
    BL(0x80114D88u, hle_GetObjectParent);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(31);
        BL(0x80114D98u, hle_Delete__7fBase_cFv);
    } else {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80114DB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80114DD0: daEnemyIce_c::(by use) virtual (vtable 0x80323890 + 0x28) */
static void ei_vf28(GM_CTX) {
    I2_FN(0x80114DD0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        BL(0x80114DF8u, hle_fn_80114ED0);
    }
    R(3) = R(30);
    R(4) = R(31);
    BL(0x80114E04u, hle_afterExecute__13dStageActor_cFi);
}

/* 0x80114E20: daEnemyIce_c::draw (vtable 0x80323890 + 0x2C) */
static void ei_draw(GM_CTX) {
    I2_FN(0x80114E20u);
    { uint32_t ea_ = R(3) + 1008; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80114E3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x80114E50: daEnemyIce_c::(by use) virtual (vtable 0x80323890 + 0x38) */
static void ei_vf38(GM_CTX) {
}

/* 0x80114E60: daEnemyIce_c::doDelete (vtable 0x80323890 + 0x14) */
static void ei_doDelete(GM_CTX) {
    I2_FN(0x80114E60u);
    NV_R(31, R(3));
    R(3) = R(3) + 1120;
    BL(0x80114E7Cu, hle_release__9dBg_ctr_cFv);
    BL(0x80114E80u, hle_fn_8016A5D0);
    R(0) = gm_u32(R(31) + 996);
    if (CMPU(R(0), R(3)) != 0) {
        R(12) = gm_u32(R(31) + 1008);
        R(3) = R(31) + 1008;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80114EA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1076);
        R(3) = R(31) + 1076;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80114EB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    R(3) = 1;
}

/* 0x80114ED0: (by use) */
static void ei_80114ed0(GM_CTX) {
    I2_FN(0x80114ED0u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, R(3));
    LFS(0, R(3) + 180);
    LFS(1, R(3) + 176);
    LFS(2, R(3) + 172);
    STFS(sp + 28, 2);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 256);
    gm_set_u16(sp + 20, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
    gm_set_u16(sp + 22, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 260);
    R(3) = sp + 28;
    gm_set_u16(sp + 24, R(0));
    BL(0x80114F24u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x80114F38u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 22);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x80114F4Cu, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 20);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x80114F60u, hle_applyRotationX__4mMtxFPs);
    R(0) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x80114F74u, hle_applyRotationZ__4mMtxFPs);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x80114F80u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 220;
    BL(0x80114F8Cu, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1008;
    R(4) = 0;
    BL(0x80114F98u, hle_calcWorld__Q23m3d5mdl_cFb);
    R(3) = R(31);
    BL(0x80114FA0u, hle_fn_80115100);
}

/* 0x80114FC0: (by use) */
static void ei_80114fc0(GM_CTX) {
    I2_FN(0x80114FC0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80114FD8u, hle_GetObjectParent);
    LFS(3, R(3) + 180);
    LFS(1, R(31) + 1368);
    LFS(2, R(3) + 176);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d + ctx->f[1].d);
    LFS(0, R(31) + 1364);
    LFS(1, R(3) + 172);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[0].d);
    LFS(0, R(31) + 1360);
    STFS(R(31) + 180, 3);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    STFS(R(31) + 176, 2);
    STFS(R(31) + 172, 0);
    STFS(sp + 16, 3);
    STFS(sp + 12, 2);
    STFS(sp + 8, 0);
}

/* 0x80115030: (by use) */
static void ei_80115030(GM_CTX) {
    GM_FN(0x80115030u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    { uint32_t ea_ = R(2) - 23616; ctx->f[2].u = ld64(base, ea_); }
    R(4) = gm_u32(R(3) + 1408);
    gm_set_u32(sp + 8, R(0));
    R(0) = gm_u32(R(4) + 0);
    LFS(0, R(2) - 23624);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(0));
    { uint32_t ea_ = sp + 8; ctx->f[1].u = ld64(base, ea_); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[1].d - ctx->f[2].d);
    if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[3].d), CR_BIT(ctx, 2))) {
        LFS(3, R(2) - 23620);
    }
    LFS(2, R(3) + 220);
    LFS(1, R(3) + 224);
    LFS(0, R(3) + 228);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d / ctx->f[3].d);
    STFS(R(3) + 1396, 2);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d / ctx->f[3].d);
    STFS(R(3) + 1400, 1);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d / ctx->f[3].d);
    STFS(R(3) + 1404, 0);
}

/* 0x801150A0: (by use) */
static void ei_801150a0(GM_CTX) {
    GM_FN(0x801150A0u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(0) = 0x43300000u;
    { uint32_t ea_ = R(2) - 23616; ctx->f[2].u = ld64(base, ea_); }
    R(4) = gm_u32(R(3) + 1408);
    gm_set_u32(sp + 8, R(0));
    R(0) = gm_u32(R(4) + 0);
    LFS(0, R(2) - 23624);
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 12, R(0));
    { uint32_t ea_ = sp + 8; ctx->f[1].u = ld64(base, ea_); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[1].d - ctx->f[2].d);
    if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[3].d), CR_BIT(ctx, 2))) {
        LFS(3, R(2) - 23620);
    }
    LFS(1, R(2) - 23628);
    LFS(0, R(3) + 1352);
    LFS(2, R(2) - 23624);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
    STFS(R(3) + 232, 2);
    STFS(R(3) + 240, 2);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d / ctx->f[3].d);
    STFS(R(3) + 236, 0);
}

/* 0x80115100: (by use) */
static void ei_80115100(GM_CTX) {
    I2_FN(0x80115100u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = R(3) + 1008;
    BL(0x8011511Cu, hle_fn_80168400);
    gm_set_u32(sp + 8, R(3));
    R(4) = 0x80320000u;
    R(4) = R(4) + 14456;
    R(3) = sp + 8;
    R(0) = gm_u32(R(31) + 4);
    R(0) = rotl32(R(0), 2) & 0x3Cu;
    R(4) = gm_u32(R(4) + R(0));
    BL(0x8011513Cu, hle_GetResNode__Q34nw4r3g3d6ResMdlCFPCc);
    R(4) = R(3);
    CR0(ctx, R(4));
    R(3) = R(31) + 1008;
    if (!(CR_BIT(ctx, 2))) {
        R(4) = gm_u32(R(4) + 12);
    } else {
        R(4) = 0;
    }
    R(5) = sp + 24;
    BL(0x8011515Cu, hle_getMatrixForNode__Q23m3d5mdl_cFUiPA3_A4_f);
    LFS(1, R(31) + 180);
    LFS(0, R(31) + 1356);
    R(0) = gm_u32(R(31) + 4);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[1].d + ctx->f[0].d);
    LFS(2, R(2) - 23608);
    LFS(1, R(2) - 23628);
    R(0) = rotl32(R(0), 28) & 0x1u;
    CR0(ctx, R(0));
    LFS(0, R(31) + 1352);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[2].d + ctx->f[3].d);
    LFS(3, sp + 52);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[0].d);
    LFS(2, sp + 36);
    STFS(sp + 12, 2);
    STFS(sp + 16, 3);
    STFS(sp + 20, 4);
    STFS(R(31) + 1372, 2);
    STFS(R(31) + 1376, 3);
    STFS(R(31) + 1380, 4);
    STFS(R(31) + 1384, 2);
    STFS(R(31) + 1388, 3);
    STFS(R(31) + 1392, 4);
    if (!(CR_BIT(ctx, 2))) {
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d + ctx->f[1].d);
        STFS(R(31) + 1376, 0);
    }
    LFS(0, R(31) + 1388);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    STFS(R(31) + 1388, 0);
}

/* 0x801151E0: (by use) */
static void ei_801151e0(GM_CTX) {
}

/* 0x801151F0: (by use) */
static void ei_801151f0(GM_CTX) {
}

/* 0x80115200: (by use) */
static void ei_80115200(GM_CTX) {
}

/* 0x80115210: (by use) */
static void ei_80115210(GM_CTX) {
}

/* 0x80115220: (by use) */
static void ei_80115220(GM_CTX) {
}

/* 0x80115230: daEnemyIce_c::initializeState_Freeze (the state Freeze) */
static void ei_initializeState_Freeze(GM_CTX) {
    hle_fn_801151E0(ctx, base);
}

/* 0x80115240: daEnemyIce_c::finalizeState_Freeze (the state Freeze) */
static void ei_finalizeState_Freeze(GM_CTX) {
}

/* 0x80115250: daEnemyIce_c::executeState_Freeze (the state Freeze) */
static void ei_executeState_Freeze(GM_CTX) {
    I2_FN(0x80115250u);
    NV_R(31, R(3));
    BL(0x80115268u, hle_fn_801151F0);
    R(12) = gm_u32(R(31) + 1076);
    R(3) = R(31) + 1076;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8011527Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31);
    BL(0x80115284u, hle_fn_80114FC0);
    R(3) = R(31) + 1120;
    BL(0x8011528Cu, hle_calc__9dBg_ctr_cFv);
}

/* 0x801152A0: daEnemyIce_c::initializeState_Revival (the state Revival) */
static void ei_initializeState_Revival(GM_CTX) {
    I2_FN(0x801152A0u);
    NV_R(31, R(3));
    BL(0x801152B8u, hle_fn_80115200);
    R(3) = R(31) + 1120;
    BL(0x801152C0u, hle_release__9dBg_ctr_cFv);
}

/* 0x801152E0: daEnemyIce_c::finalizeState_Revival (the state Revival) */
static void ei_finalizeState_Revival(GM_CTX) {
}

/* 0x801152F0: daEnemyIce_c::executeState_Revival (the state Revival) */
static void ei_executeState_Revival(GM_CTX) {
    hle_Delete__7fBase_cFv(ctx, base);
}

/* 0x80115300: daEnemyIce_c::initializeState_Melt (the state Melt) */
static void ei_initializeState_Melt(GM_CTX) {
    I2_FN(0x80115300u);
    NV_R(31, R(3));
    BL(0x80115318u, hle_fn_80115210);
    R(3) = R(31);
    BL(0x80115320u, hle_fn_80115030);
    R(3) = R(31);
    BL(0x80115328u, hle_fn_801150A0);
    R(3) = R(31) + 1120;
    BL(0x80115330u, hle_release__9dBg_ctr_cFv);
}

/* 0x80115350: daEnemyIce_c::finalizeState_Melt (the state Melt) */
static void ei_finalizeState_Melt(GM_CTX) {
}

/* 0x80115360: daEnemyIce_c::executeState_Melt (the state Melt) */
static void ei_executeState_Melt(GM_CTX) {
    I2_FN(0x80115360u);
    NV_R(31, R(3));
    BL(0x80115378u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    LFS(1, R(31) + 220);
    LFS(0, R(31) + 1396);
    LFS(3, R(31) + 224);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[1].d - ctx->f[0].d);
    LFS(2, R(31) + 1400);
    LFS(1, R(31) + 228);
    LFS(0, R(31) + 1404);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d - ctx->f[2].d);
    STFS(R(31) + 220, 4);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    R(3) = gm_u32(R(31) + 1408);
    STFS(R(31) + 224, 2);
    STFS(R(31) + 228, 0);
    R(0) = gm_u32(R(3) + 0);
    if (CMPS(R(0), 0) <= 0) {
        R(3) = R(31);
        BL(0x801153C0u, hle_Delete__7fBase_cFv);
    }
}

/* 0x801153E0: daEnemyIce_c::initializeState_Break (the state Break) */
static void ei_initializeState_Break(GM_CTX) {
    I2_FN(0x801153E0u);
    NV_R(31, R(3));
    BL(0x801153F8u, hle_fn_80115220);
    R(3) = R(31) + 1120;
    BL(0x80115400u, hle_release__9dBg_ctr_cFv);
}

/* 0x80115420: daEnemyIce_c::finalizeState_Break (the state Break) */
static void ei_finalizeState_Break(GM_CTX) {
}

/* 0x80115430: daEnemyIce_c::executeState_Break (the state Break) */
static void ei_executeState_Break(GM_CTX) {
    hle_Delete__7fBase_cFv(ctx, base);
}

/* 0x80115440: daEnemyIce_c::dtor (vtable 0x80323890 + 0x48) */
static void ei_dtor(GM_CTX) {
    I2_FN(0x80115440u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!(CR_BIT(ctx, 2))) {
        { uint32_t a_ = R(3); R(31) = a_ + 0x58Cu; ctx->xer_ca = R(31) < a_; }
        if (CMPS(R(31), 0) != 0 && (R(4) = 0x80330000u, R(3) = R(31), R(4) = R(4) - 26280, gm_set_u32(R(31) + 0, R(4)), BL(0x80115484u, hle_cleanup__Q23mEf13levelEffect_cFv), CMPS(R(31), 0) != 0)) {
            R(3) = R(31);
            R(4) = 0;
            BL(0x80115498u, hle___dt__Q23EGG6EffectFv);
        }
        R(3) = R(29) + 1120;
        R(4) = (uint32_t)-1;
        BL(0x801154A4u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(29) + 1076;
        R(4) = (uint32_t)-1;
        BL(0x801154B0u, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(29) + 1008;
        R(4) = (uint32_t)-1;
        BL(0x801154BCu, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(29) + 976;
        R(4) = (uint32_t)-1;
        BL(0x801154C8u, hle___dt__16dHeapAllocator_cFv);
        R(3) = R(29);
        R(4) = 0;
        BL(0x801154D4u, hle___dt__13dActorState_cFv);
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x801154E4u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x80115510: the unit's static init */
static void ei_sinit(GM_CTX) {
    I2_FN(0x80115510u);
    gptr sp = gm_frame_sp;
    NV_R(29, 0x80320000u);
    NV_R(28, 0x80370000u);
    NV_R(29, (R(29) + 14360));
    LFS(4, R(2) - 23604);
    NV_R(28, (R(28) + 21152));
    LFS(1, R(2) - 23592);
    NV_R(30, (R(28) + 72));
    LFS(3, R(2) - 23600);
    LFS(2, R(2) - 23596);
    R(3) = R(29) + 344;
    LFS(0, R(2) - 23588);
    R(6) = R(29) + 356;
    NV_R(22, (R(28) + 0));
    NV_R(23, (R(28) + 12));
    NV_R(24, (R(28) + 24));
    NV_R(25, (R(28) + 36));
    NV_R(26, (R(28) + 48));
    NV_R(31, (R(28) + 60));
    R(5) = R(29) + 368;
    NV_R(27, gm_u32(R(29) + 344));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 488;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 160;
    R(10) = gm_u32(R(29) + 356);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 368);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    STFS(R(28) + 0, 4);
    STFS(R(22) + 4, 4);
    STFS(R(22) + 8, 4);
    STFS(R(28) + 12, 3);
    STFS(R(23) + 4, 2);
    STFS(R(23) + 8, 3);
    STFS(R(28) + 24, 2);
    STFS(R(24) + 4, 3);
    STFS(R(24) + 8, 3);
    STFS(R(28) + 36, 1);
    STFS(R(25) + 4, 1);
    STFS(R(25) + 8, 1);
    STFS(R(28) + 48, 1);
    STFS(R(26) + 4, 0);
    STFS(R(26) + 8, 1);
    STFS(R(28) + 60, 0);
    STFS(R(31) + 4, 1);
    STFS(R(31) + 8, 1);
    STFS(R(28) + 72, 4);
    STFS(R(30) + 4, 4);
    STFS(R(30) + 8, 4);
    STFS(R(30) + 12, 3);
    STFS(R(30) + 16, 2);
    STFS(R(30) + 20, 3);
    STFS(R(30) + 24, 2);
    STFS(R(30) + 28, 3);
    STFS(R(30) + 32, 3);
    STFS(R(30) + 36, 1);
    STFS(R(30) + 40, 1);
    STFS(R(30) + 44, 1);
    STFS(R(30) + 48, 1);
    STFS(R(30) + 52, 0);
    STFS(R(30) + 56, 1);
    STFS(R(30) + 60, 0);
    STFS(R(30) + 64, 1);
    STFS(R(30) + 68, 1);
    gm_set_u32(sp + 116, R(27));
    gm_set_u32(sp + 120, R(12));
    gm_set_u32(sp + 124, R(11));
    gm_set_u32(sp + 128, R(10));
    gm_set_u32(sp + 132, R(9));
    gm_set_u32(sp + 136, R(8));
    gm_set_u32(sp + 140, R(7));
    gm_set_u32(sp + 144, R(6));
    gm_set_u32(sp + 148, R(0));
    BL(0x80115654u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80320000u);
    R(3) = R(28) + 160;
    NV_R(27, gm_u32(sp + 140));
    NV_R(30, (R(30) + 14968));
    R(12) = gm_u32(sp + 144);
    NV_R(31, 0x80110000u);
    R(11) = gm_u32(sp + 148);
    R(4) = R(31) + 22800;
    R(10) = gm_u32(sp + 128);
    R(5) = R(28) + 144;
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(28) + 160, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x801156BCu, __register_global_object_802DC780);
    R(3) = R(29) + 380;
    R(6) = R(29) + 392;
    R(5) = R(29) + 404;
    NV_R(27, gm_u32(R(29) + 380));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 520;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 224;
    R(10) = gm_u32(R(29) + 392);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 404);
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
    BL(0x8011571Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 224;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 22800;
    R(11) = gm_u32(sp + 112);
    R(5) = R(28) + 208;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(28) + 224, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80115778u, __register_global_object_802DC780);
    R(3) = R(29) + 416;
    R(6) = R(29) + 428;
    R(5) = R(29) + 440;
    NV_R(27, gm_u32(R(29) + 416));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 552;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 288;
    R(10) = gm_u32(R(29) + 428);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 440);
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
    BL(0x801157D8u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 288;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 22800;
    R(11) = gm_u32(sp + 76);
    R(5) = R(28) + 272;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(28) + 288, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80115834u, __register_global_object_802DC780);
    R(3) = R(29) + 452;
    R(6) = R(29) + 464;
    R(5) = R(29) + 476;
    NV_R(27, gm_u32(R(29) + 452));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(29) + 580;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(28) + 352;
    R(10) = gm_u32(R(29) + 464);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(29) + 476);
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
    BL(0x80115894u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(28) + 352;
    NV_R(29, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 22800;
    R(10) = gm_u32(sp + 20);
    R(5) = R(28) + 336;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(28) + 352, R(30));
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x801158F0u, __register_global_object_802DC780);
    R(11) = sp + 192;
}

/* 0x80115A90: (by use) */
static void ei_80115a90(GM_CTX) {
    GM_FN(0x80115A90u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(10) = 0;
    LFS(1, R(2) - 23584);
    R(0) = 255;
    R(4) = 200;
    R(8) = 150;
    R(7) = 5;
    R(6) = 60;
    LFS(0, R(2) - 23580);
    R(5) = 50;
    gm_set_u8(sp + 12, R(0));
    R(9) = (uint32_t)-1;
    R(0) = 2;
    R(11) = 0;
    gm_set_u8(sp + 13, R(4));
    R(4) = 1;
    gm_set_u8(sp + 14, R(8));
    gm_set_u8(sp + 15, R(10));
    R(8) = gm_u32(sp + 12);
    gm_set_u8(sp + 8, R(7));
    gm_set_u8(sp + 9, R(6));
    gm_set_u8(sp + 10, R(5));
    gm_set_u8(sp + 11, R(10));
    R(5) = gm_u32(sp + 8);
    STFS(R(3) + 0, 1);
    STFS(R(3) + 4, 1);
    STFS(R(3) + 8, 1);
    STFS(R(3) + 12, 0);
    STFS(R(3) + 16, 0);
    STFS(R(3) + 20, 1);
    gm_set_u8(R(3) + 24, R(10));
    gm_set_u8(R(3) + 25, R(10));
    gm_set_u8(R(3) + 26, R(10));
    gm_set_u8(R(3) + 27, R(10));
    gm_set_u8(R(3) + 28, R(10));
    gm_set_u8(R(3) + 29, R(10));
    gm_set_u8(R(3) + 30, R(10));
    gm_set_u8(R(3) + 31, R(10));
    gm_set_u8(R(3) + 32, R(10));
    gm_set_u8(R(3) + 33, R(10));
    gm_set_u8(R(3) + 34, R(10));
    gm_set_u8(R(3) + 35, R(10));
    gm_set_u16(R(3) + 36, R(9));
    gm_set_u8(R(3) + 38, R(10));
    gm_set_u8(R(3) + 39, R(10));
    gm_set_u8(R(3) + 40, R(10));
    gm_set_u8(R(3) + 41, R(10));
    gm_set_u32(R(3) + 44, R(10));
    gm_set_u8(R(3) + 48, R(10));
    gm_set_u32(R(3) + 52, R(8));
    gm_set_u32(R(3) + 56, R(5));
    gm_set_u8(R(3) + 60, R(10));
    gm_set_u8(R(3) + 61, R(10));
    gm_set_u8(R(3) + 62, R(10));
    ctx->ctr = R(0);
    for (;;) {
        R(5) = R(3) + R(11);
        R(11) = R(11) + 8;
        gm_set_u8(R(5) + 63, R(4));
        gm_set_u8(R(5) + 64, R(4));
        gm_set_u8(R(5) + 65, R(4));
        gm_set_u8(R(5) + 66, R(4));
        gm_set_u8(R(5) + 67, R(4));
        gm_set_u8(R(5) + 68, R(4));
        gm_set_u8(R(5) + 69, R(4));
        gm_set_u8(R(5) + 70, R(4));
        R(5) = R(3) + R(11);
        R(11) = R(11) + 8;
        gm_set_u8(R(5) + 63, R(4));
        gm_set_u8(R(5) + 64, R(4));
        gm_set_u8(R(5) + 65, R(4));
        gm_set_u8(R(5) + 66, R(4));
        gm_set_u8(R(5) + 67, R(4));
        gm_set_u8(R(5) + 68, R(4));
        gm_set_u8(R(5) + 69, R(4));
        gm_set_u8(R(5) + 70, R(4));
        R(5) = R(3) + R(11);
        R(11) = R(11) + 8;
        gm_set_u8(R(5) + 63, R(4));
        gm_set_u8(R(5) + 64, R(4));
        gm_set_u8(R(5) + 65, R(4));
        gm_set_u8(R(5) + 66, R(4));
        gm_set_u8(R(5) + 67, R(4));
        gm_set_u8(R(5) + 68, R(4));
        gm_set_u8(R(5) + 69, R(4));
        gm_set_u8(R(5) + 70, R(4));
        R(5) = R(3) + R(11);
        R(11) = R(11) + 8;
        gm_set_u8(R(5) + 63, R(4));
        gm_set_u8(R(5) + 64, R(4));
        gm_set_u8(R(5) + 65, R(4));
        gm_set_u8(R(5) + 66, R(4));
        gm_set_u8(R(5) + 67, R(4));
        gm_set_u8(R(5) + 68, R(4));
        gm_set_u8(R(5) + 69, R(4));
        gm_set_u8(R(5) + 70, R(4));
        ctx->ctr--;
        if (!(ctx->ctr != 0)) {
            break;
        } else {
            GM_LOOP();
            continue;
        }
    }
}

/* 0x80115C20: daFarBg_c build (profile FAR_BG, 595): new daFarBg_c */
static void fb_build(GM_CTX) {
    I2_FN(0x80115C20u);
    R(3) = 1824;
    BL(0x80115C40u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(3));
    if (!(CR_BIT(ctx, 2))) {
        BL(0x80115C50u, hle___ct__13dStageActor_cFv);
        R(3) = 0x80320000u;
        R(4) = 0x80320000u;
        R(3) = R(3) + 15168;
        gm_set_u32(R(29) + 96, R(3));
        R(4) = R(4) + 15384;
        gm_set_u32(R(29) + 916, R(4));
        R(3) = R(29) + 924;
        gm_set_u32(R(29) + 920, R(29));
        BL(0x80115C74u, hle___ct__16dHeapAllocator_cFv);
        NV_R(30, 0x80010000u);
        NV_R(31, 0x80010000u);
        R(3) = R(29) + 1080;
        R(6) = 12;
        R(4) = R(30) + 24112;
        R(5) = R(31) - 1040;
        R(7) = 6;
        BL(0x80115C94u, __construct_array_802DC9A0);
        R(3) = R(29) + 1176;
        R(4) = R(30) + 24112;
        R(5) = R(31) - 1040;
        R(6) = 12;
        R(7) = 6;
        BL(0x80115CACu, __construct_array_802DC9A0);
    }
    R(3) = R(29);
}

/* 0x80115CD0: (by use) */
static void fb_80115cd0(GM_CTX) {
    I2_FN(0x80115CD0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2) && CMPS(R(4), 0) > 0) {
        BL(0x80115CF8u, hle___dl__FPv);
    }
    R(3) = R(31);
}

/* 0x80115D10: daFarBg_c::create (vtable 0x80323B40 + 0x8) */
static void fb_create(GM_CTX) {
    I2_FN(0x80115D10u);
    LFS(1, R(2) - 23576);
    LFS(2, R(2) - 23572);
    NV_R(31, R(3));
    LFS(0, R(2) - 23568);
    STFS(R(13) + -21384, 1);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[0].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d * ctx->f[0].d);
    STFS(R(13) + -21376, 2);
    STFS(R(13) + -21380, 1);
    STFS(R(13) + -21372, 0);
    BL(0x80115D4Cu, hle_fn_80116110);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 2;
    } else {
        R(4) = 0x80370000u;
        R(3) = R(31) + 924;
        R(5) = gm_u32(R(4) + 31816);
        R(4) = (uint32_t)-1;
        R(6) = 0;
        R(7) = 32;
        R(8) = 0;
        BL(0x80115D7Cu, hle_fn_8016A960);
        R(3) = R(31);
        BL(0x80115D84u, hle_fn_80117DC0);
        R(3) = R(31) + 924;
        BL(0x80115D8Cu, hle_fn_8016A9B0);
        R(3) = R(31);
        BL(0x80115D94u, hle_fn_801183B0);
        R(3) = R(31);
        BL(0x80115D9Cu, hle_fn_80118450);
        R(0) = 0;
        gm_set_u8(R(31) + 910, R(0));
        R(3) = 1;
    }
}

/* 0x80115DC0: daFarBg_c::execute (vtable 0x80323B40 + 0x20) */
static void fb_execute(GM_CTX) {
    I2_FN(0x80115DC0u);
    NV_R(31, R(3));
    BL(0x80115DD8u, hle_fn_80118DC0);
    R(3) = R(31);
    BL(0x80115DE0u, hle_fn_801183B0);
    R(3) = R(31);
    BL(0x80115DE8u, hle_fn_80118450);
    R(3) = R(31);
    BL(0x80115DF0u, hle_fn_801194A0);
    R(3) = R(31);
    BL(0x80115DF8u, hle_fn_80119C50);
    R(3) = R(31);
    BL(0x80115E00u, hle_fn_80119240);
    R(3) = 1;
}

/* 0x80115E20: daFarBg_c::draw (vtable 0x80323B40 + 0x2C) */
static void fb_draw(GM_CTX) {
    I2_FN(0x80115E20u);
    gptr sp = gm_frame_sp;
    NV_R(27, R(3));
    BL(0x80115E3Cu, hle_fn_80118760);
    NV_R(31, R(27));
    NV_R(29, 0);
    for (;;) {
        NV_R(30, R(31));
        NV_R(28, 0);
        for (;;) {
            R(4) = gm_u32(R(30) + 964);
            R(3) = R(27);
            BL(0x80115E58u, hle_fn_80116050);
            NV_R(28, (R(28) + 1));
            NV_R(30, (R(30) + 4));
            if (CMPS(R(28), 9) < 0) {
                GM_LOOP();
                continue;
            }
            break;
        }
        NV_R(29, (R(29) + 1));
        NV_R(31, (R(31) + 36));
        if (CMPS(R(29), 3) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(4) = gm_u32(R(27) + 1072);
    if (CMPS(R(4), 0) != 0 && (R(0) = gm_u8(R(4) + 20), CMPS(R(0), 0) != 0)) {
        R(3) = R(27);
        BL(0x80115E98u, hle_fn_80116050);
    }
    R(11) = sp + 32;
    R(3) = 1;
}

/* 0x80115EC0: daFarBg_c::doDelete (vtable 0x80323B40 + 0x14) */
static void fb_doDelete(GM_CTX) {
    I2_FN(0x80115EC0u);
    gptr sp = gm_frame_sp;
    NV_R(27, R(3));
    BL(0x80115EDCu, hle_fn_8016A5D0);
    R(0) = gm_u32(R(27) + 944);
    if (CMPU(R(0), R(3)) != 0) {
        NV_R(31, R(27));
        NV_R(29, 0);
        for (;;) {
            NV_R(30, R(31));
            NV_R(28, 0);
            for (;;) {
                R(3) = gm_u32(R(30) + 964);
                R(3) = gm_u32(R(3) + 0);
                if (CMPS(R(3), 0) != 0) {
                    R(12) = gm_u32(R(3) + 0);
                    R(12) = gm_u32(R(12) + 16);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80115F18u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(3) = gm_u32(R(30) + 964);
                    R(3) = gm_u32(R(3) + 4);
                    if (CMPS(R(3), 0) != 0) {
                        R(12) = gm_u32(R(3) + 0);
                        R(12) = gm_u32(R(12) + 16);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80115F38u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                    R(3) = gm_u32(R(30) + 964);
                    R(3) = gm_u32(R(3) + 8);
                    if (CMPS(R(3), 0) != 0) {
                        R(12) = gm_u32(R(3) + 0);
                        R(12) = gm_u32(R(12) + 16);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80115F58u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                    R(3) = gm_u32(R(30) + 964);
                    R(3) = gm_u32(R(3) + 12);
                    if (CMPS(R(3), 0) != 0) {
                        R(12) = gm_u32(R(3) + 0);
                        R(12) = gm_u32(R(12) + 16);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80115F78u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
                NV_R(28, (R(28) + 1));
                NV_R(30, (R(30) + 4));
                if (CMPS(R(28), 9) < 0) {
                    GM_LOOP();
                    continue;
                }
                break;
            }
            NV_R(29, (R(29) + 1));
            NV_R(31, (R(31) + 36));
            if (CMPS(R(29), 3) < 0) {
                GM_LOOP();
                continue;
            }
            break;
        }
        R(3) = gm_u32(R(27) + 1072);
        if (CMPS(R(3), 0) != 0 && (R(3) = gm_u32(R(3) + 0), CMPS(R(3), 0) != 0)) {
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x80115FC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u32(R(27) + 1072);
            R(3) = gm_u32(R(3) + 4);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 16);
                ctx->ctr = R(12);
                { ctx->lr = 0x80115FE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(3) = gm_u32(R(27) + 1072);
            R(3) = gm_u32(R(3) + 8);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 16);
                ctx->ctr = R(12);
                { ctx->lr = 0x80116000u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(3) = gm_u32(R(27) + 1072);
            R(3) = gm_u32(R(3) + 12);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 16);
                ctx->ctr = R(12);
                { ctx->lr = 0x80116020u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
        R(3) = R(27) + 924;
        BL(0x80116028u, hle_fn_8016A880);
    }
    R(11) = sp + 32;
    R(3) = 1;
}

/* 0x80116050: (by use) */
static void fb_80116050(GM_CTX) {
    I2_FN(0x80116050u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u8(R(4) + 20);
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = gm_u32(R(4) + 0);
        R(4) = sp + 8;
        BL(0x8011608Cu, hle_fn_8016A180);
        R(0) = gm_u32(R(30) + 1252);
        R(3) = 0x80370000u;
        R(3) = R(3) + 21568;
        R(0) = rotl32(R(0), 7) & 0xFFFFFF80u;
        R(3) = R(3) + R(0);
        R(0) = gm_u8(R(3) + 34);
        if (CMPS(R(0), 0) == 0) {
            R(4) = gm_u32(R(31) + 0);
            R(3) = R(30);
            BL(0x801160B8u, hle_fn_80118860);
        }
        R(0) = gm_u32(R(30) + 1252);
        R(3) = 0x80370000u;
        R(3) = R(3) + 21568;
        R(0) = rotl32(R(0), 7) & 0xFFFFFF80u;
        R(3) = R(3) + R(0);
        R(0) = gm_u8(R(3) + 31);
        if (CMPS(R(0), 0) == 0) {
            R(3) = gm_u32(R(31) + 0);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x801160ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = 1;
    }
}

/* 0x80116110: (by use) */
static void fb_80116110(GM_CTX) {
    I2_FN(0x80116110u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(0) = R(0) & 0xFu;
    gm_set_u32(R(3) + 1252, R(0));
    BL(0x8011613Cu, hle_fn_80116A30);
    R(3) = R(31);
    BL(0x80116144u, hle_fn_80118D80);
    NV_R(30, R(3));
    R(3) = R(31);
    BL(0x80116150u, hle_fn_80118D80);
    NV_R(29, R(3));
    R(3) = R(31);
    BL(0x8011615Cu, hle_fn_80118D80);
    R(4) = gm_u16(R(3) + 10);
    R(3) = R(31);
    R(5) = gm_u16(R(29) + 12);
    R(6) = gm_u16(R(30) + 14);
    BL(0x80116170u, hle_fn_80116930);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    gm_set_u32(R(31) + 1248, R(3));
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        R(3) = R(31);
        BL(0x8011618Cu, hle_fn_80118DA0);
        NV_R(29, R(3));
        R(3) = R(31);
        BL(0x80116198u, hle_fn_80118DA0);
        NV_R(30, R(3));
        R(3) = R(31);
        BL(0x801161A4u, hle_fn_80118DA0);
        R(4) = gm_u16(R(3) + 10);
        R(3) = R(31);
        R(5) = gm_u16(R(30) + 12);
        R(6) = gm_u16(R(29) + 14);
        BL(0x801161B8u, hle_fn_80116930);
        if (CMPS(R(3), 0) == 0) {
            R(0) = gm_u32(R(31) + 1252);
            if (CMPS(R(0), 0) == 0) {
                R(0) = 0;
                gm_set_u32(R(31) + 960, R(0));
            } else {
                R(0) = 0;
                gm_set_u32(R(31) + 956, R(0));
            }
        }
        R(3) = R(31);
        BL(0x801161E8u, hle_fn_80118D80);
        R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 8);
        NV_R(30, 0x43300000u);
        gm_set_u32(sp + 8, R(30));
        R(3) = R(31);
        R(0) = R(0) ^ 0x80000000u;
        { uint32_t ea_ = R(2) - 23560; ctx->f[1].u = ld64(base, ea_); }
        gm_set_u32(sp + 12, R(0));
        { uint32_t ea_ = sp + 8; ctx->f[0].u = ld64(base, ea_); }
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
        STFS(R(31) + 1152, 0);
        BL(0x80116214u, hle_fn_80118D80);
        R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 6);
        R(3) = 211;
        gm_set_u32(sp + 16, R(30));
        R(4) = 0;
        R(0) = R(0) ^ 0x80000000u;
        { uint32_t ea_ = R(2) - 23560; ctx->f[1].u = ld64(base, ea_); }
        gm_set_u32(sp + 20, R(0));
        { uint32_t ea_ = sp + 16; ctx->f[0].u = ld64(base, ea_); }
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
        STFS(R(31) + 1156, 0);
        BL(0x80116240u, hle_search__7fBase_cF6ActorsP7fBase_c);
        if (CMPS(R(3), 0) != 0) {
            LFS(0, R(3) + 172);
            STFS(R(31) + 1516, 0);
            R(0) = gm_u32(R(3) + 4);
            R(0) = R(0) & 0xFu;
            if (CMPS(R(0), 0) != 0) {
                if (CMPU(R(0), 0x1u) != 0) {
                    if (CMPU(R(0), 0x2u) == 0) {
                        R(0) = 2;
                        gm_set_u32(R(31) + 1520, R(0));
                    }
                } else {
                    R(0) = 1;
                    gm_set_u32(R(31) + 1520, R(0));
                }
            } else {
                R(0) = 0;
                gm_set_u32(R(31) + 1520, R(0));
            }
        } else {
            LFS(0, R(2) - 23580);
            R(0) = 2;
            gm_set_u32(R(31) + 1520, R(0));
            STFS(R(31) + 1516, 0);
        }
        R(3) = R(31);
        BL(0x801162ACu, hle_fn_80119060);
        if (CMPS(R(3), 0) == 0) {
            R(3) = 0;
        } else {
            LFS(1, R(2) - 23584);
            R(3) = 0x10000u;
            LFS(0, R(2) - 23580);
            R(0) = R(3) - 1;
            R(3) = 0;
            STFS(R(31) + 220, 1);
            NV_R(29, 0);
            STFS(R(31) + 224, 1);
            STFS(R(31) + 228, 1);
            STFS(R(31) + 1256, 0);
            STFS(R(31) + 1260, 0);
            STFS(R(31) + 1264, 0);
            gm_set_u8(R(31) + 1580, R(3));
            gm_set_u16(R(31) + 1524, R(0));
            gm_set_u16(R(31) + 1526, R(0));
            for (;;) {
                R(3) = 0x10000u;
                BL(0x80116300u, hle_MakeRandomNumberForTiles__Fi);
                NV_R(29, (R(29) + 1));
                gm_set_u16(R(31) + 1624, R(3));
                cr_cmp_s(ctx, 0, (int32_t)R(29), 100);
                NV_R(31, (R(31) + 2));
                if (CR_BIT(ctx, 0)) {
                    GM_LOOP();
                    continue;
                }
                break;
            }
            R(3) = 1;
        }
    }
}

/* 0x80116340: (by use) */
static void fb_80116340(GM_CTX) {
    I2_FN(0x80116340u);
    gptr sp = gm_frame_sp;
    R(0) = gm_u32(R(3) + 1252);
    NV_R(31, 0x80320000u);
    NV_R(30, gm_u32(R(13) - 22088));
    NV_R(26, R(4));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(27, R(5));
    NV_R(28, R(6));
    NV_R(29, R(7));
    NV_R(31, (R(31) + 15024));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(27);
        R(5) = R(26);
        R(4) = R(31) + 12;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x80116390u, sprintf_802E17DC);
        R(3) = R(28);
        R(5) = R(26);
        R(4) = R(31) + 24;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x801163A4u, sprintf_802E17DC);
        R(3) = R(29);
        R(5) = R(26);
        R(4) = R(31) + 12;
        CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
        BL(0x801163B8u, sprintf_802E17DC);
    } else {
        if (CMPS(R(0), 1) == 0) {
            R(3) = R(27);
            R(5) = R(26);
            R(4) = R(31) + 44;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x801163D8u, sprintf_802E17DC);
            R(3) = R(28);
            R(5) = R(26);
            R(4) = R(31) + 56;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x801163ECu, sprintf_802E17DC);
            R(3) = R(29);
            R(5) = R(26);
            R(4) = R(31) + 44;
            CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
            BL(0x80116400u, sprintf_802E17DC);
        }
    }
    R(4) = R(27);
    R(5) = R(28);
    R(3) = R(30) + 4;
    BL(0x80116410u, hle__Z19RetrieveFileFromArcPvPcS0_);
    R(11) = sp + 32;
}

/* 0x80116430: (by use) */
static void fb_80116430(GM_CTX) {
    I2_FN(0x80116430u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(5));
    NV_R(31, R(6));
    NV_R(29, R(3));
    R(5) = sp + 208;
    R(6) = sp + 144;
    R(7) = sp + 80;
    BL(0x80116460u, hle_fn_80116340);
    gm_set_u32(sp + 56, R(3));
    R(3) = sp + 56;
    R(4) = sp + 80;
    BL(0x80116470u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 52, R(3));
    R(3) = 1;
    R(4) = 42;
    R(5) = 1;
    BL(0x80116484u, hle_fn_80081BE0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(29) + 1252);
        NV_R(27, 0x80370000u);
        R(0) = gm_u32(sp + 52);
        NV_R(27, (R(27) + 21568));
        R(3) = rotl32(R(3), 7) & 0xFFFFFF80u;
        gm_set_u32(sp + 48, R(0));
        R(3) = R(27) + R(3);
        R(5) = sp + 44;
        R(0) = gm_u32(R(3) + 52);
        R(3) = sp + 48;
        gm_set_u32(sp + 44, R(0));
        R(4) = 1;
        BL(0x801164C0u, hle_fn_8000F0F0);
        R(3) = gm_u32(R(29) + 1252);
        R(5) = sp + 36;
        R(0) = gm_u32(sp + 52);
        R(3) = rotl32(R(3), 7) & 0xFFFFFF80u;
        gm_set_u32(sp + 40, R(0));
        R(4) = R(27) + R(3);
        R(0) = gm_u32(R(4) + 56);
        R(3) = sp + 40;
        gm_set_u32(sp + 36, R(0));
        R(4) = 2;
        BL(0x801164ECu, hle_fn_8000F0F0);
    }
    R(3) = sp + 56;
    R(4) = sp + 144;
    BL(0x801164F8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    R(3) = sp + 56;
    R(4) = sp + 144;
    BL(0x80116504u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
    R(3) = 64;
    BL(0x8011650Cu, hle___nw__FUl);
    if (CMPS(R(3), 0) != 0) {
        BL(0x80116518u, hle___ct__Q23m3d5mdl_cFv);
    }
    gm_set_u32(R(30) + 0, R(3));
    R(4) = sp + 32;
    R(5) = R(29) + 924;
    R(6) = 96;
    R(0) = gm_u32(sp + 52);
    R(7) = 1;
    gm_set_u32(sp + 32, R(0));
    R(8) = 0;
    BL(0x8011653Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    NV_R(26, 0);
    for (;;) {
        R(3) = sp + 52;
        BL(0x80116594u, hle_GetResNodeNumEntries__Q34nw4r3g3d6ResMdlCFv);
        if (CMPU(R(26), R(3)) < 0) {
            GM_LOOP();
            R(4) = R(26);
            R(3) = sp + 52;
            BL(0x80116550u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFi);
            R(0) = gm_u32(R(3) + 8);
            if (CMPS(R(0), 0) != 0) {
                R(3) = R(3) + R(0);
            } else {
                R(3) = 0;
            }
            R(4) = R(13) - 25460;
            R(5) = 6;
            BL(0x80116574u, hle_memcmp__FPCvPCvUi);
            if (CMPS(R(3), 0) == 0) {
                R(0) = 1;
                gm_set_u8(R(30) + 16, R(0));
                break;
            } else {
                NV_R(26, (R(26) + 1));
                continue;
            }
        }
        break;
    }
    R(3) = sp + 56;
    R(4) = sp + 80;
    BL(0x801165A8u, hle_GetResAnmChr__Q34nw4r3g3d7ResFileCFPCc);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(27, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(3) = 56;
        BL(0x801165BCu, hle___nw__FUl);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(28, R(3));
        if (!(CR_BIT(ctx, 2))) {
            BL(0x801165CCu, hle___ct__Q23m3d6fanm_cFv);
            R(3) = 0x80300000u;
            R(3) = R(3) + 13320;
            gm_set_u32(R(28) + 0, R(3));
        }
        gm_set_u32(R(30) + 4, R(28));
        R(3) = R(28);
        R(4) = sp + 28;
        R(5) = sp + 24;
        R(0) = gm_u32(sp + 52);
        R(6) = R(29) + 924;
        gm_set_u32(sp + 24, R(27));
        R(7) = 0;
        gm_set_u32(sp + 28, R(0));
        BL(0x80116600u, hle_setup__Q23m3d8anmChr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmChrP12mAllocator_cPUi);
        R(3) = gm_u32(R(30) + 0);
        R(4) = gm_u32(R(30) + 4);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80116618u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u32(R(27) + 36);
        if (CMPS(R(0), 0) == 0) {
            R(3) = gm_u32(R(30) + 4);
            LFS(1, R(2) - 23580);
            BL(0x80116630u, hle_setUpdateRate__Q23m3d6banm_cFf);
            R(3) = gm_u32(R(30) + 4);
            R(0) = 1;
            NV_R(26, R(29));
            NV_R(25, 0);
            gm_set_u8(R(3) + 52, R(0));
            NV_R(24, 0);
            NV_R(27, 0x80320000u);
            gm_set_u8(R(30) + 17, R(0));
            for (;;) {
                R(3) = sp + 52;
                BL(0x801166BCu, hle_GetResMatNumEntries__Q34nw4r3g3d6ResMdlCFv);
                if (CMPU(R(24), R(3)) < 0) {
                    GM_LOOP();
                    R(4) = R(24);
                    R(3) = sp + 52;
                    BL(0x80116660u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
                    R(0) = gm_u32(R(3) + 8);
                    if (CMPS(R(0), 0) != 0) {
                        NV_R(28, R(3) + R(0));
                    } else {
                        NV_R(28, 0);
                    }
                    R(3) = sp + 64;
                    R(5) = R(27) + 15100;
                    R(6) = R(25) + 1;
                    R(4) = 16;
                    CR_SETBIT(ctx, 6, (CR_BIT(ctx, 6) ^ CR_BIT(ctx, 6)));
                    BL(0x80116690u, snprintf_802E16E8);
                    R(3) = R(28);
                    R(4) = sp + 64;
                    BL(0x8011669Cu, fn_802E1C88);
                    if (CMPS(R(3), 0) != 0) {
                        gm_set_u16(R(26) + 1524, R(24));
                        NV_R(26, (R(26) + 2));
                        NV_R(25, (R(25) + 1));
                    }
                    NV_R(24, (R(24) + 1));
                    continue;
                }
                break;
            }
        } else {
            R(3) = gm_u32(R(30) + 4);
            LFS(1, R(2) - 23584);
            BL(0x801166D4u, hle_setUpdateRate__Q23m3d6banm_cFf);
            R(3) = gm_u32(R(30) + 4);
            R(0) = 0;
            gm_set_u8(R(3) + 52, R(0));
        }
    }
    if (CMPS(R(31), 0) != 0) {
        R(3) = sp + 56;
        R(4) = sp + 80;
        BL(0x801166F4u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(31, R(3));
        if (!(CR_BIT(ctx, 2))) {
            R(3) = 44;
            BL(0x80116708u, hle___nw__FUl);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(28, R(3));
            if (!(CR_BIT(ctx, 2))) {
                R(4) = 0x80330000u;
                NV_R(27, 0);
                R(4) = R(4) - 27176;
                gm_set_u32(R(3) + 0, R(4));
                gm_set_u32(R(3) + 4, R(27));
                gm_set_u32(R(3) + 8, R(27));
                R(3) = R(3) + 12;
                BL(0x80116734u, hle___ct__12mAllocator_cFv);
                R(3) = 0x80330000u;
                R(3) = R(3) - 27272;
                gm_set_u32(R(28) + 0, R(3));
                gm_set_u32(R(28) + 40, R(27));
            }
            gm_set_u32(R(30) + 12, R(28));
            R(3) = R(28);
            R(4) = sp + 20;
            R(5) = sp + 16;
            R(0) = gm_u32(sp + 52);
            R(6) = R(29) + 924;
            gm_set_u32(sp + 16, R(31));
            R(7) = 0;
            R(8) = 1;
            gm_set_u32(sp + 20, R(0));
            BL(0x80116770u, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
            R(0) = gm_u8(R(29) + 1580);
            if (CMPS(R(0), 0) != 0) {
                R(3) = gm_u32(R(30) + 12);
                R(4) = 0;
                LFS(1, R(2) - 23580);
                BL(0x8011678Cu, hle_getEntryField2C__Q23m3d11anmTexSrt_cFi);
                R(3) = gm_u32(R(30) + 12);
                R(4) = 0;
                LFS(1, R(2) - 23580);
                BL(0x8011679Cu, hle_setUpdateRateForEntry__Q23m3d11anmTexSrt_cFfi);
                R(3) = gm_u32(R(30) + 12);
                R(4) = 1;
                R(5) = 0;
                BL(0x801167ACu, hle_setEntryByte34__Q23m3d11anmTexSrt_cFUci);
            } else {
                R(3) = gm_u32(R(30) + 12);
                R(4) = 0;
                R(5) = 0;
                BL(0x801167C0u, hle_setEntryByte34__Q23m3d11anmTexSrt_cFUci);
            }
            R(3) = gm_u32(R(30) + 0);
            R(4) = gm_u32(R(30) + 12);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x801167D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(3) = sp + 56;
        R(4) = sp + 80;
        BL(0x801167E4u, hle_GetResAnmClr__Q34nw4r3g3d7ResFileCFPCc);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(27, R(3));
        if (!(CR_BIT(ctx, 2))) {
            R(3) = 44;
            BL(0x801167F8u, hle___nw__FUl);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(28, R(3));
            if (!(CR_BIT(ctx, 2))) {
                R(4) = 0x80330000u;
                NV_R(31, 0);
                R(4) = R(4) - 27176;
                gm_set_u32(R(3) + 0, R(4));
                gm_set_u32(R(3) + 4, R(31));
                gm_set_u32(R(3) + 8, R(31));
                R(3) = R(3) + 12;
                BL(0x80116824u, hle___ct__12mAllocator_cFv);
                R(3) = 0x80330000u;
                R(3) = R(3) - 27368;
                gm_set_u32(R(28) + 0, R(3));
                gm_set_u32(R(28) + 40, R(31));
            }
            gm_set_u32(R(30) + 8, R(28));
            R(3) = R(28);
            R(4) = sp + 12;
            R(5) = sp + 8;
            R(0) = gm_u32(sp + 52);
            R(6) = R(29) + 924;
            gm_set_u32(sp + 8, R(27));
            R(7) = 0;
            R(8) = 1;
            gm_set_u32(sp + 12, R(0));
            BL(0x80116860u, hle_setup__Q23m3d8anmClr_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d9ResAnmClrP12mAllocator_cPUii);
            R(3) = gm_u32(R(30) + 8);
            R(4) = 0;
            R(5) = 0;
            BL(0x80116870u, hle_setEntryByte34__Q23m3d8anmClrFUci);
            R(3) = gm_u32(R(30) + 0);
            R(4) = gm_u32(R(30) + 8);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80116888u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    BL(0x8011688Cu, hle_fn_80089030);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u32(R(29) + 1252);
        if (CMPS(R(0), 0) == 0) {
            R(3) = gm_u32(R(30) + 0);
            R(4) = 21;
            R(5) = 1;
            BL(0x801168B0u, hle_fn_8016A2A0);
        } else {
            R(3) = gm_u32(R(30) + 0);
            R(4) = 19;
            R(5) = 0;
            BL(0x801168C4u, hle_fn_8016A2A0);
        }
    } else {
        R(0) = gm_u32(R(29) + 1252);
        if (CMPS(R(0), 0) == 0) {
            R(3) = gm_u32(R(30) + 0);
            R(4) = 15;
            R(5) = (uint32_t)-1;
            BL(0x801168E4u, hle_fn_8016A2A0);
        } else {
            R(3) = gm_u32(R(30) + 0);
            R(4) = 14;
            R(5) = (uint32_t)-1;
            BL(0x801168F8u, hle_fn_8016A2A0);
        }
    }
    R(3) = gm_u32(R(30) + 0);
    R(4) = R(29) + 220;
    BL(0x80116904u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = gm_u32(R(30) + 0);
    BL(0x8011690Cu, hle_fn_80064BE0);
    R(3) = gm_u32(R(30) + 0);
    R(4) = R(29) + 916;
    BL(0x80116918u, hle_fn_8016A000);
    R(11) = sp + 304;
}

/* 0x80116930: (by use) */
static void fb_80116930(GM_CTX) {
    if ((CMPS(R(4), 0) == 0 && CMPS(R(6), 0) == 0) || CMPS(R(5), 0) == 0) {
        R(3) = 0;
    } else {
        if (CMPU(R(4), R(5)) == 0 && CMPU(R(5), R(6)) == 0) {
            R(3) = 5;
        } else {
            if (CMPU(R(4), R(5)) == 0 && CMPU(R(5), R(6)) != 0 && CMPS(R(6), 0) != 0) {
                R(3) = 1;
            } else {
                if (CMPU(R(5), R(6)) == 0 && CMPU(R(4), R(5)) != 0 && CMPS(R(4), 0) != 0) {
                    R(3) = 2;
                } else {
                    if (CMPS(R(6), 0) == 0 && CMPU(R(4), R(5)) != 0 && CMPS(R(4), 0) != 0) {
                        R(3) = 3;
                    } else {
                        if (CMPS(R(4), 0) == 0 && CMPU(R(6), R(5)) != 0 && CMPS(R(6), 0) != 0) {
                            R(3) = 4;
                        } else {
                            if (CMPU(R(4), R(6)) == 0 && CMPS(R(4), 0) != 0 && CMPS(R(6), 0) != 0) {
                                R(3) = 6;
                            } else {
                                if (CMPS(R(4), 0) != 0 && CMPS(R(5), 0) != 0 && CMPS(R(6), 0) != 0) {
                                    R(3) = 7;
                                } else {
                                    R(3) = 0;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

/* 0x80116A30: (by use) */
static void fb_80116a30(GM_CTX) {
    I2_FN(0x80116A30u);
    NV_R(31, R(3));
    R(3) = 0;
    BL(0x80116A4Cu, hle_fn_80081C40);
    gm_set_u32(R(31) + 956, R(3));
    R(3) = 1;
    BL(0x80116A58u, hle_fn_80081C40);
    gm_set_u32(R(31) + 960, R(3));
}

/* 0x80116A70: (by use) */
static void fb_80116a70(GM_CTX) {
    I2_FN(0x80116A70u);
    if (CMPS(R(4), 0) == 0) {
        BL(0x80116A88u, hle_fn_80118D80);
    } else {
        BL(0x80116A90u, hle_fn_80118DA0);
    }
    R(0) = gm_u16(R(3) + 2);
    if (CMPU(R(0), 0xFFFFu) == 0) {
        R(0) = 0;
    }
    R(3) = 0x802F0000u;
    R(0) = rotl32(R(0), 2) & 0x3FFFCu;
    R(3) = R(3) + 19384;
    LFS(1, R(3) + R(0));
}

/* 0x80116AC0: (by use) */
static void fb_80116ac0(GM_CTX) {
    I2_FN(0x80116AC0u);
    if (CMPS(R(4), 0) == 0) {
        BL(0x80116AD8u, hle_fn_80118D80);
    } else {
        BL(0x80116AE0u, hle_fn_80118DA0);
    }
    R(0) = gm_u16(R(3) + 4);
    if (CMPU(R(0), 0xFFFFu) == 0) {
        R(0) = 0;
    }
    R(3) = 0x802F0000u;
    R(0) = rotl32(R(0), 2) & 0x3FFFCu;
    R(3) = R(3) + 19384;
    LFS(1, R(3) + R(0));
}

/* 0x80116B10: (by use) */
static void fb_80116b10(GM_CTX) {
    R(0) = gm_u32(R(3) + 1248);
    R(3) = gm_u32(R(13) - 22704);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    LFS(1, R(2) - 23580);
    if (!(CR_BIT(ctx, 2))) {
        if (CMPS(R(0), 2) != 0) {
            if (CMPS(R(0), 3) != 0) {
                if (CMPS(R(0), 4) != 0) {
                    if (CMPS(R(0), 5) != 0) {
                        if (CMPS(R(0), 6) != 0) {
                            if (CMPS(R(0), 7) == 0) {
                                R(3) = (R(3) + 0x90000u);
                                LFS(1, R(3) - 400);
                            }
                        } else {
                            R(3) = (R(3) + 0x90000u);
                            LFS(1, R(3) - 400);
                        }
                    } else {
                        R(3) = (R(3) + 0x90000u);
                        LFS(1, R(3) - 400);
                    }
                } else {
                    R(3) = (R(3) + 0x90000u);
                    LFS(1, R(3) - 400);
                }
            } else {
                R(3) = (R(3) + 0x90000u);
                LFS(1, R(3) - 404);
            }
        } else {
            R(3) = (R(3) + 0x90000u);
            LFS(1, R(3) - 404);
        }
    } else {
        R(3) = (R(3) + 0x90000u);
        LFS(1, R(3) - 400);
    }
}

/* 0x80116BB0: (by use) */
static void fb_80116bb0(GM_CTX) {
    R(3) = gm_u32(R(3) + 1248);
    R(0) = R(3) - 4;
    if (CMPU(R(0), 0x2u) > 0) {
        R(0) = R(3) - 2;
        if (CMPU(R(0), 0x1u) > 0) {
            if (CMPS(R(3), 1) != 0) {
                if (CMPS(R(3), 7) != 0) {
                    R(3) = 0;
                    return;
                } else {
                    R(3) = 2;
                    return;
                }
            }
        } else {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80116C00: (by use) */
static void fb_80116c00(GM_CTX) {
    GM_FN(0x80116C00u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    LFS(0, R(2) - 23580);
    R(7) = gm_u32(R(3) + 1520);
    if (CMPS(R(7), 0) != 0) {
        if (CMPS(R(7), 1) != 0) {
            if (CMPS(R(7), 2) == 0) {
                R(4) = R(4) - 1;
                R(0) = 0x43300000u;
                R(4) = R(4) ^ 0x80000000u;
                gm_set_u32(sp + 12, R(4));
                { uint32_t ea_ = R(2) - 23560; ctx->f[3].u = ld64(base, ea_); }
                gm_set_u32(sp + 8, R(0));
                LFS(0, R(3) + 1516);
                { uint32_t ea_ = sp + 8; ctx->f[2].u = ld64(base, ea_); }
                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[3].d);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
            }
        } else {
            R(6) = R(5) - 1;
            R(0) = 0x43300000u;
            R(4) = R(6) - R(4);
            gm_set_u32(sp + 8, R(0));
            R(0) = R(4) ^ 0x80000000u;
            { uint32_t ea_ = R(2) - 23560; ctx->f[3].u = ld64(base, ea_); }
            gm_set_u32(sp + 12, R(0));
            LFS(0, R(3) + 1516);
            { uint32_t ea_ = sp + 8; ctx->f[2].u = ld64(base, ea_); }
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[3].d);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[2].d);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
        }
    } else {
        R(6) = rotl32(R(5), 1) & 0x1u;
        R(0) = 0x43300000u;
        R(6) = R(6) + R(5);
        gm_set_u32(sp + 8, R(0));
        { int32_t v_ = (int32_t)R(6); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(0) = (uint32_t)(v_ >> 1); }
        { uint32_t ea_ = R(2) - 23560; ctx->f[3].u = ld64(base, ea_); }
        R(0) = R(4) - R(0);
        LFS(0, R(3) + 1516);
        R(0) = R(0) ^ 0x80000000u;
        gm_set_u32(sp + 12, R(0));
        { uint32_t ea_ = sp + 8; ctx->f[2].u = ld64(base, ea_); }
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[3].d);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[2].d);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    }
    if (CMPS(R(7), 0) != 0) {
        if (CMPS(R(7), 1) != 0) {
            if (CMPS(R(7), 2) == 0) {
                R(0) = 0;
                gm_set_u16(R(3) + 1528, R(0));
            }
        } else {
            R(0) = R(5) - 1;
            gm_set_u16(R(3) + 1528, R(0));
        }
    } else {
        R(0) = rotl32(R(5), 1) & 0x1u;
        R(0) = R(0) + R(5);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(0) = (uint32_t)(v_ >> 1); }
        gm_set_u16(R(3) + 1528, R(0));
    }
    ctx->f[1].u = ctx->f[0].u;
}

/* 0x80116D20: (by use) */
static void fb_80116d20(GM_CTX) {
    I2_FN(0x80116D20u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    LFS(2, R(13) - 21376);
    NV_R(20, (R(5) - 1));
    LFS(0, R(3) + 224);
    R(0) = (uint32_t)((int32_t)R(20) * 66);
    LFS(1, R(2) - 23568);
    NV_R(30, R(3));
    ctx->f[29].d = ctx->ps1[29] = frsp(ctx->f[2].d * ctx->f[0].d);
    LFS(3, R(13) - 21384);
    LFS(2, R(3) + 220);
    LFS(0, R(2) - 23552);
    NV_R(31, R(4));
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[29].d);
    ctx->f[30].d = ctx->ps1[30] = frsp(ctx->f[3].d * ctx->f[2].d);
    { uint32_t ea_ = R(2) - 23560; ctx->f[31].u = ld64(base, ea_); }
    LFS(28, R(2) - 23544);
    NV_R(26, R(20));
    ctx->f[26].d = ctx->ps1[26] = frsp(ctx->f[1].d - ctx->f[0].d);
    LFS(27, R(2) - 23548);
    NV_R(23, R(20));
    NV_R(29, rotl32(R(0), 4) & 0xFFFFFFF0u);
    NV_R(25, 0x43300000u);
    NV_R(28, 1);
    NV_R(27, 2);
    for (;;) {
        if (CMPS(R(20), 0) >= 0) {
            GM_LOOP();
            NV_R(21, R(23) - R(20));
            NV_R(19, 0);
            NV_R(22, 0);
            NV_R(24, R(21) ^ 0x80000000u);
            for (;;) {
                if (CMPS(R(19), R(31)) < 0) {
                    GM_LOOP();
                    ctx->f[1].u = ctx->f[30].u;
                    R(6) = gm_u32(R(30) + 952);
                    R(0) = R(29) + R(22);
                    R(3) = R(30);
                    R(4) = R(19);
                    R(5) = R(31);
                    NV_R(18, R(6) + R(0));
                    BL(0x80116DF8u, hle_fn_80116C00);
                    STFS(R(18) + 0, 1);
                    R(3) = R(30);
                    BL(0x80116E04u, hle_fn_80116B10);
                    gm_set_u32(sp + 12, R(24));
                    gm_set_u32(sp + 8, R(25));
                    { uint32_t ea_ = sp + 8; ctx->f[0].u = ld64(base, ea_); }
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[31].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[29].d * ctx->f[0].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[26].d + ctx->f[0].d);
                    STFS(R(18) + 4, 0);
                    R(0) = gm_u32(R(30) + 1252);
                    if (CMPS(R(0), 0) == 0) {
                        STFS(R(18) + 8, 27);
                    } else {
                        STFS(R(18) + 8, 28);
                    }
                    R(0) = R(21) ^ 0x80000000u;
                    gm_set_u32(sp + 12, R(0));
                    LFS(1, R(13) - 25468);
                    cr_cmp_s(ctx, 0, (int32_t)R(20), (int32_t)R(26));
                    gm_set_u32(sp + 8, R(25));
                    LFS(0, R(18) + 8);
                    { uint32_t ea_ = sp + 8; ctx->f[2].u = ld64(base, ea_); }
                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[31].d);
                    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[2].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
                    STFS(R(18) + 8, 0);
                    if (CR_BIT(ctx, 2)) {
                        gm_set_u32(R(18) + 12, R(27));
                    } else {
                        gm_set_u32(R(18) + 12, R(28));
                    }
                    NV_R(22, (R(22) + 16));
                    NV_R(21, (R(21) + 1));
                    NV_R(19, (R(19) + 1));
                    continue;
                }
                break;
            }
            NV_R(29, (R(29) - 1056));
            NV_R(20, (R(20) - 1));
            continue;
        }
        break;
    }
    R(11) = sp + 80;
}

/* 0x80116EF0: (by use) */
static void fb_80116ef0(GM_CTX) {
    I2_FN(0x80116EF0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    LFS(2, R(13) - 21376);
    NV_R(25, 0);
    LFS(0, R(3) + 224);
    NV_R(20, R(3));
    LFS(1, R(2) - 23568);
    NV_R(21, R(4));
    ctx->f[29].d = ctx->ps1[29] = frsp(ctx->f[2].d * ctx->f[0].d);
    LFS(3, R(13) - 21384);
    LFS(2, R(3) + 220);
    NV_R(22, R(5));
    LFS(0, R(2) - 23552);
    NV_R(29, R(25));
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[29].d);
    { uint32_t ea_ = R(2) - 23560; ctx->f[31].u = ld64(base, ea_); }
    ctx->f[30].d = ctx->ps1[30] = frsp(ctx->f[3].d * ctx->f[2].d);
    LFS(28, R(2) - 23544);
    LFS(27, R(2) - 23548);
    NV_R(31, 0);
    ctx->f[26].d = ctx->ps1[26] = frsp(ctx->f[0].d - ctx->f[1].d);
    NV_R(28, 0x43300000u);
    NV_R(30, 1);
    for (;;) {
        if (CMPS(R(25), R(22)) < 0) {
            GM_LOOP();
            NV_R(27, R(25) ^ 0x80000000u);
            NV_R(24, 0);
            NV_R(26, 0);
            for (;;) {
                if (CMPS(R(24), R(21)) < 0) {
                    GM_LOOP();
                    ctx->f[1].u = ctx->f[30].u;
                    R(6) = gm_u32(R(20) + 952);
                    R(0) = R(31) + R(26);
                    R(3) = R(20);
                    R(4) = R(24);
                    R(5) = R(21);
                    NV_R(23, R(6) + R(0));
                    BL(0x80116FBCu, hle_fn_80116C00);
                    STFS(R(23) + 0, 1);
                    R(3) = R(20);
                    BL(0x80116FC8u, hle_fn_80116B10);
                    gm_set_u32(sp + 12, R(27));
                    gm_set_u32(sp + 8, R(28));
                    { uint32_t ea_ = sp + 8; ctx->f[0].u = ld64(base, ea_); }
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[31].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[29].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[26].d + ctx->f[0].d);
                    STFS(R(23) + 4, 0);
                    R(0) = gm_u32(R(20) + 1252);
                    if (CMPS(R(0), 0) == 0) {
                        STFS(R(23) + 8, 27);
                    } else {
                        STFS(R(23) + 8, 28);
                    }
                    R(0) = R(24) + R(25);
                    gm_set_u32(sp + 8, R(28));
                    R(0) = R(0) ^ 0x80000000u;
                    LFS(1, R(13) - 25468);
                    gm_set_u32(sp + 12, R(0));
                    cr_cmp_s(ctx, 0, (int32_t)R(25), 0);
                    LFS(0, R(23) + 8);
                    { uint32_t ea_ = sp + 8; ctx->f[2].u = ld64(base, ea_); }
                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[31].d);
                    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[2].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
                    STFS(R(23) + 8, 0);
                    if (CR_BIT(ctx, 2)) {
                        gm_set_u32(R(23) + 12, R(29));
                    } else {
                        gm_set_u32(R(23) + 12, R(30));
                    }
                    NV_R(26, (R(26) + 16));
                    NV_R(24, (R(24) + 1));
                    continue;
                }
                break;
            }
            NV_R(31, (R(31) + 1056));
            NV_R(25, (R(25) + 1));
            continue;
        }
        break;
    }
    R(11) = sp + 64;
}

/* 0x801170B0: (by use) */
static void fb_801170b0(GM_CTX) {
    I2_FN(0x801170B0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    LFS(2, R(13) - 21376);
    NV_R(25, 0);
    LFS(0, R(3) + 224);
    NV_R(21, R(3));
    LFS(1, R(2) - 23568);
    NV_R(22, R(4));
    ctx->f[29].d = ctx->ps1[29] = frsp(ctx->f[2].d * ctx->f[0].d);
    LFS(3, R(13) - 21384);
    LFS(2, R(3) + 220);
    NV_R(29, R(25));
    LFS(0, R(2) - 23552);
    NV_R(31, 0);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[29].d);
    { uint32_t ea_ = R(2) - 23560; ctx->f[31].u = ld64(base, ea_); }
    ctx->f[30].d = ctx->ps1[30] = frsp(ctx->f[3].d * ctx->f[2].d);
    LFS(28, R(2) - 23544);
    LFS(27, R(2) - 23548);
    NV_R(28, 0x43300000u);
    ctx->f[26].d = ctx->ps1[26] = frsp(ctx->f[0].d - ctx->f[1].d);
    NV_R(30, 1);
    for (;;) {
        NV_R(27, R(25) ^ 0x80000000u);
        NV_R(24, 0);
        NV_R(26, 0);
        for (;;) {
            if (CMPS(R(24), R(22)) < 0) {
                GM_LOOP();
                ctx->f[1].u = ctx->f[30].u;
                R(6) = gm_u32(R(21) + 952);
                R(0) = R(31) + R(26);
                R(3) = R(21);
                R(4) = R(24);
                R(5) = R(22);
                NV_R(23, R(6) + R(0));
                BL(0x80117174u, hle_fn_80116C00);
                STFS(R(23) + 0, 1);
                R(3) = R(21);
                BL(0x80117180u, hle_fn_80116B10);
                gm_set_u32(sp + 12, R(27));
                gm_set_u32(sp + 8, R(28));
                { uint32_t ea_ = sp + 8; ctx->f[0].u = ld64(base, ea_); }
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[31].d);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[29].d);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[26].d + ctx->f[0].d);
                STFS(R(23) + 4, 0);
                R(0) = gm_u32(R(21) + 1252);
                if (CMPS(R(0), 0) == 0) {
                    STFS(R(23) + 8, 27);
                } else {
                    STFS(R(23) + 8, 28);
                }
                R(0) = R(24) + R(25);
                gm_set_u32(sp + 8, R(28));
                R(0) = R(0) ^ 0x80000000u;
                LFS(1, R(13) - 25468);
                gm_set_u32(sp + 12, R(0));
                cr_cmp_s(ctx, 0, (int32_t)R(25), 0);
                LFS(0, R(23) + 8);
                { uint32_t ea_ = sp + 8; ctx->f[2].u = ld64(base, ea_); }
                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[31].d);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[2].d);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
                STFS(R(23) + 8, 0);
                if (CR_BIT(ctx, 2)) {
                    gm_set_u32(R(23) + 12, R(29));
                } else {
                    gm_set_u32(R(23) + 12, R(30));
                }
                NV_R(26, (R(26) + 16));
                NV_R(24, (R(24) + 1));
                continue;
            }
            break;
        }
        NV_R(25, (R(25) + 1));
        NV_R(31, (R(31) + 1056));
        if (CMPS(R(25), 2) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(11) = sp + 64;
}

/* 0x80117260: (by use) */
static void fb_80117260(GM_CTX) {
    I2_FN(0x80117260u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 64;
    LFS(2, R(13) - 21376);
    NV_R(20, R(3));
    LFS(0, R(3) + 224);
    NV_R(21, R(4));
    LFS(1, R(2) - 23568);
    NV_R(24, 1);
    ctx->f[29].d = ctx->ps1[29] = frsp(ctx->f[2].d * ctx->f[0].d);
    LFS(3, R(13) - 21384);
    LFS(2, R(3) + 220);
    NV_R(31, 1056);
    LFS(0, R(2) - 23552);
    NV_R(28, 0x43300000u);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[29].d);
    { uint32_t ea_ = R(2) - 23560; ctx->f[31].u = ld64(base, ea_); }
    ctx->f[30].d = ctx->ps1[30] = frsp(ctx->f[3].d * ctx->f[2].d);
    LFS(28, R(2) - 23544);
    LFS(27, R(2) - 23548);
    NV_R(30, 1);
    ctx->f[26].d = ctx->ps1[26] = frsp(ctx->f[1].d - ctx->f[0].d);
    NV_R(29, 2);
    for (;;) {
        { uint32_t a_ = R(24); R(25) = 0x1u - a_; ctx->xer_ca = 0x1u >= a_; }
        NV_R(23, 0);
        NV_R(26, 0);
        NV_R(27, R(25) ^ 0x80000000u);
        for (;;) {
            if (CMPS(R(23), R(21)) < 0) {
                GM_LOOP();
                ctx->f[1].u = ctx->f[30].u;
                R(6) = gm_u32(R(20) + 952);
                R(0) = R(31) + R(26);
                R(3) = R(20);
                R(4) = R(23);
                R(5) = R(21);
                NV_R(22, R(6) + R(0));
                BL(0x80117328u, hle_fn_80116C00);
                STFS(R(22) + 0, 1);
                R(3) = R(20);
                BL(0x80117334u, hle_fn_80116B10);
                gm_set_u32(sp + 12, R(27));
                gm_set_u32(sp + 8, R(28));
                { uint32_t ea_ = sp + 8; ctx->f[0].u = ld64(base, ea_); }
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[31].d);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[29].d);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[26].d + ctx->f[0].d);
                STFS(R(22) + 4, 0);
                R(0) = gm_u32(R(20) + 1252);
                if (CMPS(R(0), 0) == 0) {
                    STFS(R(22) + 8, 27);
                } else {
                    STFS(R(22) + 8, 28);
                }
                R(0) = R(25) ^ 0x80000000u;
                gm_set_u32(sp + 12, R(0));
                LFS(1, R(13) - 25468);
                cr_cmp_s(ctx, 0, (int32_t)R(24), 1);
                gm_set_u32(sp + 8, R(28));
                LFS(0, R(22) + 8);
                { uint32_t ea_ = sp + 8; ctx->f[2].u = ld64(base, ea_); }
                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[31].d);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[2].d);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
                STFS(R(22) + 8, 0);
                if (CR_BIT(ctx, 2)) {
                    gm_set_u32(R(22) + 12, R(29));
                } else {
                    gm_set_u32(R(22) + 12, R(30));
                }
                NV_R(26, (R(26) + 16));
                NV_R(25, (R(25) + 1));
                NV_R(23, (R(23) + 1));
                continue;
            }
            break;
        }
        { uint32_t a_ = R(24); R(24) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(24) < a_; }
        CR0(ctx, R(24));
        NV_R(31, (R(31) - 1056));
        if (!CR_BIT(ctx, 0)) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(11) = sp + 64;
}

/* 0x80117410: (by use) */
static void fb_80117410(GM_CTX) {
    I2_FN(0x80117410u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    LFS(2, R(13) - 21376);
    NV_R(31, (R(5) - 1));
    LFS(0, R(3) + 224);
    R(0) = (uint32_t)((int32_t)R(31) * 66);
    LFS(1, R(2) - 23568);
    NV_R(28, R(3));
    ctx->f[29].d = ctx->ps1[29] = frsp(ctx->f[2].d * ctx->f[0].d);
    LFS(3, R(13) - 21384);
    LFS(2, R(3) + 220);
    LFS(0, R(2) - 23552);
    NV_R(29, R(4));
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[29].d);
    ctx->f[30].d = ctx->ps1[30] = frsp(ctx->f[3].d * ctx->f[2].d);
    { uint32_t ea_ = R(2) - 23560; ctx->f[31].u = ld64(base, ea_); }
    LFS(28, R(2) - 23544);
    NV_R(30, R(5));
    ctx->f[26].d = ctx->ps1[26] = frsp(ctx->f[1].d - ctx->f[0].d);
    LFS(27, R(2) - 23548);
    NV_R(23, R(31));
    NV_R(27, rotl32(R(0), 4) & 0xFFFFFFF0u);
    NV_R(25, 0x43300000u);
    NV_R(26, 1);
    for (;;) {
        if (CMPS(R(31), 0) >= 0) {
            GM_LOOP();
            { uint32_t a_ = R(31); R(0) = 0xFFFFFFFEu - a_; ctx->xer_ca = 0xFFFFFFFEu >= a_; }
            NV_R(21, R(23) - R(31));
            R(0) = R(0) + R(30);
            NV_R(20, 0);
            NV_R(24, R(0) ^ 0x80000000u);
            NV_R(22, 0);
            for (;;) {
                if (CMPS(R(20), R(29)) < 0) {
                    GM_LOOP();
                    ctx->f[1].u = ctx->f[30].u;
                    R(6) = gm_u32(R(28) + 952);
                    R(0) = R(27) + R(22);
                    R(3) = R(28);
                    R(4) = R(20);
                    R(5) = R(29);
                    NV_R(19, R(6) + R(0));
                    BL(0x801174ECu, hle_fn_80116C00);
                    STFS(R(19) + 0, 1);
                    R(3) = R(28);
                    BL(0x801174F8u, hle_fn_80116B10);
                    gm_set_u32(sp + 12, R(24));
                    gm_set_u32(sp + 8, R(25));
                    { uint32_t ea_ = sp + 8; ctx->f[0].u = ld64(base, ea_); }
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[31].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[29].d * ctx->f[0].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[26].d + ctx->f[0].d);
                    STFS(R(19) + 4, 0);
                    R(0) = gm_u32(R(28) + 1252);
                    if (CMPS(R(0), 0) == 0) {
                        STFS(R(19) + 8, 27);
                    } else {
                        STFS(R(19) + 8, 28);
                    }
                    R(0) = R(21) ^ 0x80000000u;
                    gm_set_u32(sp + 12, R(0));
                    LFS(1, R(13) - 25468);
                    NV_R(22, (R(22) + 16));
                    gm_set_u32(sp + 8, R(25));
                    NV_R(21, (R(21) + 1));
                    LFS(0, R(19) + 8);
                    NV_R(20, (R(20) + 1));
                    { uint32_t ea_ = sp + 8; ctx->f[2].u = ld64(base, ea_); }
                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[31].d);
                    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[2].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
                    STFS(R(19) + 8, 0);
                    gm_set_u32(R(19) + 12, R(26));
                    continue;
                }
                break;
            }
            NV_R(27, (R(27) - 1056));
            NV_R(31, (R(31) - 1));
            continue;
        }
        break;
    }
    R(11) = sp + 80;
}

/* 0x801175D0: (by use) */
static void fb_801175d0(GM_CTX) {
    I2_FN(0x801175D0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    LFS(2, R(13) - 21376);
    NV_R(23, (R(5) - 1));
    LFS(0, R(3) + 224);
    R(0) = (uint32_t)((int32_t)R(23) * 66);
    LFS(1, R(2) - 23568);
    NV_R(19, R(3));
    ctx->f[29].d = ctx->ps1[29] = frsp(ctx->f[2].d * ctx->f[0].d);
    LFS(3, R(13) - 21384);
    LFS(2, R(3) + 220);
    LFS(0, R(2) - 23552);
    NV_R(20, R(4));
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[29].d);
    ctx->f[30].d = ctx->ps1[30] = frsp(ctx->f[3].d * ctx->f[2].d);
    { uint32_t ea_ = R(2) - 23560; ctx->f[31].u = ld64(base, ea_); }
    LFS(28, R(2) - 23544);
    NV_R(28, R(23));
    ctx->f[26].d = ctx->ps1[26] = frsp(ctx->f[1].d - ctx->f[0].d);
    LFS(27, R(2) - 23548);
    NV_R(29, (R(5) - 2));
    NV_R(18, rotl32(R(0), 4) & 0xFFFFFFF0u);
    NV_R(24, 0);
    NV_R(31, 0x43300000u);
    NV_R(17, 0);
    NV_R(16, 1);
    for (;;) {
        if (CMPS(R(23), 0) >= 0) {
            GM_LOOP();
            R(3) = rotl32(R(24), 1) & 0x1u;
            R(0) = R(24) & 0x1u;
            R(4) = R(29) - R(23);
            NV_R(26, R(28) - R(23));
            R(0) = R(0) ^R(3);
            NV_R(22, 0);
            NV_R(25, R(0) - R(3));
            NV_R(30, R(4) ^ 0x80000000u);
            NV_R(27, 0);
            for (;;) {
                if (CMPS(R(22), R(20)) < 0) {
                    GM_LOOP();
                    ctx->f[1].u = ctx->f[30].u;
                    R(6) = gm_u32(R(19) + 952);
                    R(0) = R(18) + R(27);
                    R(3) = R(19);
                    R(4) = R(22);
                    R(5) = R(20);
                    NV_R(21, R(6) + R(0));
                    BL(0x801176C0u, hle_fn_80116C00);
                    STFS(R(21) + 0, 1);
                    R(3) = R(19);
                    BL(0x801176CCu, hle_fn_80116B10);
                    gm_set_u32(sp + 12, R(30));
                    gm_set_u32(sp + 8, R(31));
                    { uint32_t ea_ = sp + 8; ctx->f[0].u = ld64(base, ea_); }
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[31].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[29].d * ctx->f[0].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[26].d + ctx->f[0].d);
                    STFS(R(21) + 4, 0);
                    R(0) = gm_u32(R(19) + 1252);
                    if (CMPS(R(0), 0) == 0) {
                        STFS(R(21) + 8, 27);
                    } else {
                        STFS(R(21) + 8, 28);
                    }
                    R(0) = R(26) ^ 0x80000000u;
                    gm_set_u32(sp + 12, R(0));
                    LFS(1, R(13) - 25468);
                    cr_cmp_s(ctx, 0, (int32_t)R(25), 1);
                    gm_set_u32(sp + 8, R(31));
                    LFS(0, R(21) + 8);
                    { uint32_t ea_ = sp + 8; ctx->f[2].u = ld64(base, ea_); }
                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[31].d);
                    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[2].d);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
                    STFS(R(21) + 8, 0);
                    if (CR_BIT(ctx, 2)) {
                        gm_set_u32(R(21) + 12, R(16));
                    } else {
                        gm_set_u32(R(21) + 12, R(17));
                    }
                    NV_R(27, (R(27) + 16));
                    NV_R(26, (R(26) + 1));
                    NV_R(22, (R(22) + 1));
                    continue;
                }
                break;
            }
            NV_R(18, (R(18) - 1056));
            NV_R(23, (R(23) - 1));
            NV_R(24, (R(24) + 1));
            continue;
        }
        break;
    }
    R(11) = sp + 80;
}

/* 0x801177B0: (by use) */
static void fb_801177b0(GM_CTX) {
    I2_FN(0x801177B0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    LFS(1, R(13) - 21376);
    R(0) = 0x43300000u;
    LFS(0, R(3) + 224);
    NV_R(20, R(3));
    LFS(3, R(13) - 21384);
    NV_R(21, R(4));
    ctx->f[29].d = ctx->ps1[29] = frsp(ctx->f[1].d * ctx->f[0].d);
    LFS(2, R(3) + 220);
    LFS(0, R(2) - 23568);
    NV_R(19, R(5));
    ctx->f[30].d = ctx->ps1[30] = frsp(ctx->f[3].d * ctx->f[2].d);
    gm_set_u32(sp + 8, R(0));
    ctx->f[26].d = ctx->ps1[26] = frsp(ctx->f[0].d * ctx->f[29].d);
    gm_set_u32(sp + 16, R(0));
    BL(0x80117830u, hle_fn_80116B10);
    LFS(0, R(20) + 1156);
    LFS(2, R(13) - 21376);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d + ctx->f[1].d);
    LFS(0, R(2) - 23580);
    ctx->f[28].d = ctx->ps1[28] = frsp(ctx->f[26].d + ctx->f[1].d);
    ctx->f[1].u = ctx->f[28].u;
    for (;;) {
        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
            GM_LOOP();
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[2].d);
            continue;
        }
        break;
    }
    NV_R(24, (R(19) - 1));
    LFS(0, R(20) + 1156);
    R(3) = (uint32_t)((int32_t)R(24) * 66);
    { uint32_t ea_ = R(2) - 23560; ctx->f[31].u = ld64(base, ea_); }
    R(0) = rotl32(R(24), 1) & 0x1u;
    ctx->f[28].d = ctx->ps1[28] = frsp(ctx->f[28].d - ctx->f[0].d);
    LFS(27, R(2) - 23544);
    NV_R(31, 0);
    R(0) = R(0) + R(24);
    LFS(26, R(2) - 23548);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(25) = (uint32_t)(v_ >> 1); }
    NV_R(19, rotl32(R(3), 4) & 0xFFFFFFF0u);
    NV_R(30, 2);
    NV_R(29, 1);
    for (;;) {
        if (CMPS(R(24), 0) >= 0) {
            GM_LOOP();
            NV_R(27, R(24) - R(25));
            NV_R(26, R(25) - R(24));
            NV_R(23, 0);
            NV_R(28, 0);
            for (;;) {
                if (CMPS(R(23), R(21)) < 0) {
                    GM_LOOP();
                    cr_cmp_s(ctx, 0, (int32_t)R(24), (int32_t)R(25));
                    R(3) = gm_u32(R(20) + 952);
                    R(0) = R(19) + R(28);
                    NV_R(22, R(3) + R(0));
                    if (CR_BIT(ctx, 2)) {
                        gm_set_u32(R(22) + 12, R(29));
                        STFS(R(22) + 4, 28);
                    } else {
                        if (CR_BIT(ctx, 1)) {
                            R(0) = R(27) ^ 0x80000000u;
                            gm_set_u32(sp + 12, R(0));
                            { uint32_t ea_ = sp + 8; ctx->f[0].u = ld64(base, ea_); }
                            gm_set_u32(R(22) + 12, R(30));
                            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[31].d);
                            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[29].d * ctx->f[0].d);
                            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[28].d - ctx->f[0].d);
                            STFS(R(22) + 4, 0);
                        } else {
                            R(0) = R(26) ^ 0x80000000u;
                            gm_set_u32(sp + 20, R(0));
                            { uint32_t ea_ = sp + 16; ctx->f[0].u = ld64(base, ea_); }
                            gm_set_u32(R(22) + 12, R(31));
                            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[31].d);
                            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[29].d * ctx->f[0].d);
                            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[28].d + ctx->f[0].d);
                            STFS(R(22) + 4, 0);
                        }
                    }
                    ctx->f[1].u = ctx->f[30].u;
                    R(3) = R(20);
                    R(4) = R(23);
                    R(5) = R(21);
                    BL(0x80117928u, hle_fn_80116C00);
                    STFS(R(22) + 0, 1);
                    R(0) = gm_u32(R(20) + 1252);
                    if (CMPS(R(0), 0) == 0) {
                        STFS(R(22) + 8, 26);
                    } else {
                        STFS(R(22) + 8, 27);
                    }
                    if (CMPS(R(24), R(25)) == 0) {
                        R(0) = R(23) ^ 0x80000000u;
                        gm_set_u32(sp + 12, R(0));
                        LFS(1, R(13) - 25468);
                        { uint32_t ea_ = sp + 8; ctx->f[2].u = ld64(base, ea_); }
                        LFS(0, R(22) + 8);
                        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[31].d);
                        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[2].d);
                        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
                        STFS(R(22) + 8, 0);
                    } else {
                        R(0) = R(23) + 1;
                        LFS(1, R(13) - 25468);
                        R(0) = R(0) ^ 0x80000000u;
                        gm_set_u32(sp + 20, R(0));
                        LFS(0, R(22) + 8);
                        { uint32_t ea_ = sp + 16; ctx->f[2].u = ld64(base, ea_); }
                        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[31].d);
                        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[2].d);
                        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
                        STFS(R(22) + 8, 0);
                    }
                    NV_R(28, (R(28) + 16));
                    NV_R(23, (R(23) + 1));
                    continue;
                }
                break;
            }
            NV_R(19, (R(19) - 1056));
            NV_R(24, (R(24) - 1));
            continue;
        }
        break;
    }
    R(11) = sp + 80;
}

/* 0x80117A10: (by use) */
static void fb_80117a10(GM_CTX) {
    GM_FN(0x80117A10u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(3) = gm_u32(R(13) - 22704);
    LFS(1, R(13) - 21384);
    R(3) = (R(3) + 0x90000u);
    LFS(0, R(13) - 21376);
    LFS(2, R(3) - 412);
    LFS(3, R(3) - 408);
    LFS(4, R(3) - 400);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d - ctx->f[2].d);
    LFS(2, R(3) - 404);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[4].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d / ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d / ctx->f[0].d);
    ctx->f[1].u = fctiw_bits(ctx->f[1].d, 1);
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, ctx->f[1].u); }
    R(6) = gm_u32(sp + 12);
    { uint32_t ea_ = sp + 16; st64(base, ea_, ctx->f[0].u); }
    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
    R(7) = gm_u32(sp + 20);
    if (CR_BIT(ctx, 2)) {
        R(6) = 1;
    }
    if (CMPS(R(7), 0) == 0) {
        R(7) = 1;
    }
    R(3) = rotl32(R(6), 1) & 0x1u;
    R(0) = R(6) & 0x1u;
    R(0) = R(0) ^R(3);
    R(0) = R(0) - R(3);
    if (CMPS(R(0), 0) == 0) {
        R(6) = R(6) + 1;
    }
    R(3) = rotl32(R(7), 1) & 0x1u;
    R(0) = R(7) & 0x1u;
    R(0) = R(0) ^R(3);
    R(0) = R(0) - R(3);
    if (CMPS(R(0), 0) == 0) {
        R(7) = R(7) + 1;
    }
    R(0) = R(6) + 2;
    gm_set_u32(R(4) + 0, R(0));
    R(0) = R(7) + 2;
    R(3) = 1;
    gm_set_u32(R(5) + 0, R(0));
}

/* 0x80117AC0: (by use) */
static void fb_80117ac0(GM_CTX) {
    I2_FN(0x80117AC0u);
    R(4) = 0x10000u;
    NV_R(31, R(3));
    R(3) = R(4) - 29616;
    BL(0x80117AE0u, hle___nwa__FUl);
    R(4) = 0x80110000u;
    R(5) = 0x80110000u;
    R(4) = R(4) + 31744;
    R(6) = 16;
    R(5) = R(5) + 31760;
    R(7) = 2244;
    BL(0x80117AFCu, __construct_new_array_802DC7E0);
    gm_set_u32(R(31) + 952, R(3));
    R(6) = 0;
    LFS(1, R(2) - 23580);
    R(4) = 9;
    LFS(0, R(2) - 23544);
    R(0) = 22;
    LFS(2, R(2) - 23548);
    for (;;) {
        R(7) = 0;
        ctx->ctr = R(0);
        for (;;) {
            R(5) = gm_u32(R(31) + 1252);
            if (CMPS(R(5), 0) == 0) {
                STFS(R(3) + 0, 1);
                STFS(R(3) + 4, 1);
                STFS(R(3) + 8, 2);
            } else {
                if (CMPS(R(5), 1) == 0) {
                    STFS(R(3) + 0, 1);
                    STFS(R(3) + 4, 1);
                    STFS(R(3) + 8, 0);
                }
            }
            gm_set_u32(R(3) + 12, R(4));
            R(7) = R(7) + 1;
            R(5) = gm_u32(R(31) + 1252);
            if (CMPS(R(5), 0) == 0) {
                STFS(R(3) + 16, 1);
                STFS(R(3) + 20, 1);
                STFS(R(3) + 24, 2);
            } else {
                if (CMPS(R(5), 1) == 0) {
                    STFS(R(3) + 16, 1);
                    STFS(R(3) + 20, 1);
                    STFS(R(3) + 24, 0);
                }
            }
            gm_set_u32(R(3) + 28, R(4));
            R(7) = R(7) + 1;
            R(5) = gm_u32(R(31) + 1252);
            if (CMPS(R(5), 0) == 0) {
                STFS(R(3) + 32, 1);
                STFS(R(3) + 36, 1);
                STFS(R(3) + 40, 2);
            } else {
                if (CMPS(R(5), 1) == 0) {
                    STFS(R(3) + 32, 1);
                    STFS(R(3) + 36, 1);
                    STFS(R(3) + 40, 0);
                }
            }
            gm_set_u32(R(3) + 44, R(4));
            R(7) = R(7) + 1;
            R(3) = R(3) + 48;
            ctx->ctr--;
            if (ctx->ctr != 0) {
                GM_LOOP();
                continue;
            }
            break;
        }
        R(6) = R(6) + 1;
        if (CMPU(R(6), 0x22u) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(3) = R(31);
    BL(0x80117BE4u, hle_fn_8011A1E0);
}

/* 0x80117C00: (by use) */
static void fb_80117c00(GM_CTX) {
}

/* 0x80117C10: (by use) */
static void fb_80117c10(GM_CTX) {
    I2_FN(0x80117C10u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2) && CMPS(R(4), 0) > 0) {
        BL(0x80117C38u, hle___dl__FPv);
    }
    R(3) = R(31);
}

/* 0x80117C50: (by use) */
static void fb_80117c50(GM_CTX) {
    I2_FN(0x80117C50u);
    gptr sp = gm_frame_sp;
    NV_R(28, R(3));
    NV_R(29, R(5));
    NV_R(31, R(3) + R(4));
    NV_R(30, 0);
    for (;;) {
        R(3) = R(29);
        BL(0x80117DA0u, hle_GetResNodeNumEntries__Q34nw4r3g3d6ResMdlCFv);
        if (CMPU(R(30), R(3)) < 0) {
            GM_LOOP();
            R(3) = R(29);
            R(4) = R(30);
            BL(0x80117C84u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFi);
            R(0) = gm_u32(R(3) + 8);
            if (CMPS(R(0), 0) != 0) {
                NV_R(27, R(3) + R(0));
            } else {
                NV_R(27, 0);
            }
            R(3) = R(27);
            R(4) = R(13) - 25452;
            R(5) = 6;
            BL(0x80117CACu, hle_memcmp__FPCvPCvUi);
            if (CMPS(R(3), 0) == 0) {
                R(0) = gm_u8(R(27) + 6);
                R(0) = (uint32_t)(int8_t)R(0);
                if (CMPS(R(0), 65) != 0) {
                    if (CMPS(R(0), 66) != 0) {
                        if (CMPS(R(0), 67) != 0) {
                            if (CMPS(R(0), 68) != 0) {
                                if (CMPS(R(0), 69) != 0) {
                                    if (CMPS(R(0), 70) == 0) {
                                        R(0) = gm_u8(R(31) + 1512);
                                        R(0) = R(0) | 0x20u;
                                        gm_set_u8(R(31) + 1512, R(0));
                                        R(0) = gm_u8(R(28) + 1515);
                                        R(0) = R(0) | 0x20u;
                                        gm_set_u8(R(28) + 1515, R(0));
                                    }
                                } else {
                                    R(0) = gm_u8(R(31) + 1512);
                                    R(0) = R(0) | 0x10u;
                                    gm_set_u8(R(31) + 1512, R(0));
                                    R(0) = gm_u8(R(28) + 1515);
                                    R(0) = R(0) | 0x10u;
                                    gm_set_u8(R(28) + 1515, R(0));
                                }
                            } else {
                                R(0) = gm_u8(R(31) + 1512);
                                R(0) = R(0) | 0x8u;
                                gm_set_u8(R(31) + 1512, R(0));
                                R(0) = gm_u8(R(28) + 1515);
                                R(0) = R(0) | 0x8u;
                                gm_set_u8(R(28) + 1515, R(0));
                            }
                        } else {
                            R(0) = gm_u8(R(31) + 1512);
                            R(0) = R(0) | 0x4u;
                            gm_set_u8(R(31) + 1512, R(0));
                            R(0) = gm_u8(R(28) + 1515);
                            R(0) = R(0) | 0x4u;
                            gm_set_u8(R(28) + 1515, R(0));
                        }
                    } else {
                        R(0) = gm_u8(R(31) + 1512);
                        R(0) = R(0) | 0x2u;
                        gm_set_u8(R(31) + 1512, R(0));
                        R(0) = gm_u8(R(28) + 1515);
                        R(0) = R(0) | 0x2u;
                        gm_set_u8(R(28) + 1515, R(0));
                    }
                } else {
                    R(0) = gm_u8(R(31) + 1512);
                    R(0) = R(0) | 0x1u;
                    gm_set_u8(R(31) + 1512, R(0));
                    R(0) = gm_u8(R(28) + 1515);
                    R(0) = R(0) | 0x1u;
                    gm_set_u8(R(28) + 1515, R(0));
                }
            }
            NV_R(30, (R(30) + 1));
            continue;
        }
        break;
    }
    R(11) = sp + 32;
}

/* 0x80117DC0: (by use) */
static void fb_80117dc0(GM_CTX) {
    I2_FN(0x80117DC0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 80;
    R(0) = 0x43300000u;
    gm_set_u32(sp + 16, R(0));
    NV_R(24, R(3));
    gm_set_u32(sp + 24, R(0));
    BL(0x80117E00u, hle_fn_80117AC0);
    NV_R(29, 0);
    gm_set_u32(R(24) + 1508, R(29));
    NV_R(28, R(24));
    NV_R(26, 0);
    NV_R(30, 0x800A0000u);
    NV_R(31, 0x80040000u);
    for (;;) {
        NV_R(27, R(28));
        NV_R(25, 0);
        for (;;) {
            R(3) = 576;
            BL(0x80117E28u, hle___nw__FUl);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(23, R(3));
            if (!(CR_BIT(ctx, 2))) {
                R(4) = R(30) - 20800;
                R(5) = R(31) + 25616;
                R(6) = 276;
                R(7) = 2;
                R(3) = R(3) + 24;
                BL(0x80117E4Cu, __construct_array_802DC9A0);
            }
            gm_set_u32(R(27) + 964, R(23));
            cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
            R(0) = cntlzw(R(25));
            gm_set_u32(R(23) + 0, R(29));
            NV_R(23, rotl32(R(0), 27) & 0x7FFFFFFu);
            R(3) = gm_u32(R(27) + 964);
            gm_set_u32(R(3) + 4, R(29));
            R(3) = gm_u32(R(27) + 964);
            gm_set_u32(R(3) + 8, R(29));
            R(3) = gm_u32(R(27) + 964);
            gm_set_u32(R(3) + 12, R(29));
            R(3) = gm_u32(R(27) + 964);
            gm_set_u8(R(3) + 16, R(29));
            R(3) = gm_u32(R(27) + 964);
            gm_set_u8(R(3) + 17, R(29));
            R(3) = gm_u32(R(27) + 964);
            gm_set_u8(R(3) + 18, R(29));
            R(3) = gm_u32(R(27) + 964);
            gm_set_u8(R(3) + 19, R(29));
            R(3) = gm_u32(R(27) + 964);
            gm_set_u8(R(3) + 20, R(29));
            if (!(CR_BIT(ctx, 2))) {
                if (CMPS(R(26), 1) != 0) {
                    if (CMPS(R(26), 2) == 0) {
                        R(3) = R(24);
                        BL(0x80117F00u, hle_fn_80118D80);
                        R(4) = gm_u16(R(3) + 14);
                        R(3) = R(24);
                        R(5) = gm_u32(R(27) + 964);
                        R(6) = R(23);
                        BL(0x80117F14u, hle_fn_80116430);
                    }
                } else {
                    R(3) = R(24);
                    BL(0x80117EE0u, hle_fn_80118D80);
                    R(4) = gm_u16(R(3) + 12);
                    R(3) = R(24);
                    R(5) = gm_u32(R(27) + 964);
                    R(6) = R(23);
                    BL(0x80117EF4u, hle_fn_80116430);
                }
            } else {
                R(3) = R(24);
                BL(0x80117EC0u, hle_fn_80118D80);
                R(4) = gm_u16(R(3) + 10);
                R(3) = R(24);
                R(5) = gm_u32(R(27) + 964);
                R(6) = R(23);
                BL(0x80117ED4u, hle_fn_80116430);
            }
            NV_R(25, (R(25) + 1));
            NV_R(27, (R(27) + 4));
            if (CMPS(R(25), 9) < 0) {
                GM_LOOP();
                continue;
            }
            break;
        }
        R(3) = gm_u32(R(28) + 964);
        R(3) = gm_u32(R(3) + 0);
        BL(0x80117F30u, hle_fn_80168400);
        gm_set_u32(sp + 12, R(3));
        R(3) = R(24);
        R(4) = R(26);
        R(5) = sp + 12;
        BL(0x80117F44u, hle_fn_80117C50);
        NV_R(26, (R(26) + 1));
        NV_R(28, (R(28) + 36));
        if (CMPS(R(26), 3) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(3) = 1;
    R(4) = 1;
    R(5) = 1;
    BL(0x80117F64u, hle_fn_80081BE0);
    if (CMPS(R(3), 0) != 0) {
        R(0) = 1;
        gm_set_u32(R(24) + 1076, R(0));
    } else {
        R(0) = 3;
        gm_set_u32(R(24) + 1076, R(0));
    }
    R(0) = gm_u32(R(24) + 1076);
    if (CMPS(R(0), 3) != 0) {
        R(3) = 576;
        BL(0x80117F94u, hle___nw__FUl);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(23, R(3));
        if (!(CR_BIT(ctx, 2))) {
            R(4) = 0x800A0000u;
            R(5) = 0x80040000u;
            R(4) = R(4) - 20800;
            R(6) = 276;
            R(5) = R(5) + 25616;
            R(7) = 2;
            R(3) = R(3) + 24;
            BL(0x80117FC0u, __construct_array_802DC9A0);
        }
        gm_set_u32(R(24) + 1072, R(23));
        R(0) = 0;
        R(3) = R(24);
        R(4) = 260;
        gm_set_u32(R(23) + 0, R(0));
        R(6) = 1;
        R(5) = gm_u32(R(24) + 1072);
        gm_set_u32(R(5) + 4, R(0));
        R(5) = gm_u32(R(24) + 1072);
        gm_set_u32(R(5) + 8, R(0));
        R(5) = gm_u32(R(24) + 1072);
        gm_set_u32(R(5) + 12, R(0));
        R(5) = gm_u32(R(24) + 1072);
        gm_set_u8(R(5) + 16, R(0));
        R(5) = gm_u32(R(24) + 1072);
        gm_set_u8(R(5) + 17, R(0));
        R(5) = gm_u32(R(24) + 1072);
        gm_set_u8(R(5) + 18, R(0));
        R(5) = gm_u32(R(24) + 1072);
        gm_set_u8(R(5) + 19, R(0));
        R(5) = gm_u32(R(24) + 1072);
        gm_set_u8(R(5) + 20, R(0));
        R(5) = gm_u32(R(24) + 1072);
        BL(0x80118020u, hle_fn_80116430);
    } else {
        R(0) = 0;
        gm_set_u32(R(24) + 1072, R(0));
    }
    R(3) = gm_u32(R(24) + 1072);
    if (CMPS(R(3), 0) != 0) {
        R(3) = gm_u32(R(3) + 0);
        BL(0x80118040u, hle_fn_80168400);
        gm_set_u32(sp + 8, R(3));
        R(3) = R(24);
        R(5) = sp + 8;
        R(4) = gm_u32(R(24) + 1076);
        BL(0x80118054u, hle_fn_80117C50);
    }
    R(3) = gm_u8(R(24) + 1515);
    R(0) = 0;
    R(4) = 1;
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(4) << s_; }
    R(0) = R(3) &R(0);
    if (CMPS(R(0), 0) != 0) {
        R(3) = gm_u32(R(24) + 1508);
        R(0) = R(3) + 1;
        gm_set_u32(R(24) + 1508, R(0));
    }
    R(0) = 1;
    R(3) = gm_u8(R(24) + 1515);
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(4) << s_; }
    R(0) = R(3) &R(0);
    if (CMPS(R(0), 0) != 0) {
        R(3) = gm_u32(R(24) + 1508);
        R(0) = R(3) + 1;
        gm_set_u32(R(24) + 1508, R(0));
    }
    R(0) = 2;
    R(3) = gm_u8(R(24) + 1515);
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(4) << s_; }
    R(0) = R(3) &R(0);
    if (CMPS(R(0), 0) != 0) {
        R(3) = gm_u32(R(24) + 1508);
        R(0) = R(3) + 1;
        gm_set_u32(R(24) + 1508, R(0));
    }
    R(0) = 3;
    R(3) = gm_u8(R(24) + 1515);
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(4) << s_; }
    R(0) = R(3) &R(0);
    if (CMPS(R(0), 0) != 0) {
        R(3) = gm_u32(R(24) + 1508);
        R(0) = R(3) + 1;
        gm_set_u32(R(24) + 1508, R(0));
    }
    R(0) = 4;
    R(3) = gm_u8(R(24) + 1515);
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(4) << s_; }
    R(0) = R(3) &R(0);
    if (CMPS(R(0), 0) != 0) {
        R(3) = gm_u32(R(24) + 1508);
        R(0) = R(3) + 1;
        gm_set_u32(R(24) + 1508, R(0));
    }
    R(0) = 5;
    R(3) = gm_u8(R(24) + 1515);
    { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(4) << s_; }
    R(0) = R(3) &R(0);
    if (CMPS(R(0), 0) != 0) {
        R(3) = gm_u32(R(24) + 1508);
        R(0) = R(3) + 1;
        gm_set_u32(R(24) + 1508, R(0));
    }
    LFS(0, R(2) - 23580);
    R(3) = R(24);
    STFS(R(24) + 1084, 0);
    R(4) = 0;
    STFS(R(24) + 1080, 0);
    STFS(R(24) + 1096, 0);
    STFS(R(24) + 1092, 0);
    STFS(R(24) + 1108, 0);
    STFS(R(24) + 1104, 0);
    STFS(R(24) + 1120, 0);
    STFS(R(24) + 1116, 0);
    STFS(R(24) + 1132, 0);
    STFS(R(24) + 1128, 0);
    STFS(R(24) + 1144, 0);
    STFS(R(24) + 1140, 0);
    BL(0x80118158u, hle_fn_80116A70);
    ctx->f[30].u = ctx->f[1].u;
    R(3) = R(24);
    R(4) = 0;
    BL(0x80118168u, hle_fn_80116AC0);
    ctx->f[31].u = ctx->f[1].u;
    STFS(R(24) + 1080, 30);
    R(3) = R(24);
    STFS(R(24) + 1084, 1);
    BL(0x8011817Cu, hle_fn_80118DA0);
    if (CMPS(R(3), 0) == 0) {
        R(3) = R(24) + 12;
        R(4) = 1;
        for (;;) {
            R(0) = gm_u32(R(24) + 1508);
            if (CMPS(R(4), R(0)) < 0) {
                GM_LOOP();
                STFS(R(3) + 1080, 30);
                R(4) = R(4) + 1;
                STFS(R(3) + 1084, 31);
                R(3) = R(3) + 12;
                continue;
            }
            break;
        }
    } else {
        NV_R(23, gm_u32(R(24) + 1508));
        R(3) = R(24);
        R(4) = 1;
        BL(0x801181C0u, hle_fn_80116A70);
        R(0) = R(23) ^ 0x80000000u;
        gm_set_u32(sp + 20, R(0));
        { uint32_t ea_ = R(2) - 23560; ctx->f[2].u = ld64(base, ea_); }
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[30].d - ctx->f[1].d);
        { uint32_t ea_ = sp + 16; ctx->f[0].u = ld64(base, ea_); }
        R(3) = R(24);
        R(4) = 1;
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[2].d);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d / ctx->f[0].d);
        ctx->f[0].u = ctx->f[0].u & ~0x8000000000000000ull;
        ctx->f[29].d = frsp(ctx->f[0].d);
        BL(0x801181F0u, hle_fn_80116AC0);
        R(0) = R(23) ^ 0x80000000u;
        gm_set_u32(sp + 28, R(0));
        { uint32_t ea_ = R(2) - 23560; ctx->f[4].u = ld64(base, ea_); }
        ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[31].d - ctx->f[1].d);
        { uint32_t ea_ = sp + 24; ctx->f[0].u = ld64(base, ea_); }
        gm_set_u32(sp + 20, R(0));
        ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d - ctx->f[4].d);
        LFS(0, R(24) + 1080);
        { uint32_t ea_ = sp + 16; ctx->f[1].u = ld64(base, ea_); }
        LFS(2, R(2) - 23580);
        ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[5].d / ctx->f[3].d);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[4].d);
        ctx->f[3].u = ctx->f[3].u & ~0x8000000000000000ull;
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[29].d * ctx->f[1].d);
        ctx->f[5].d = frsp(ctx->f[3].d);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
        cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[2].d);
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (!(CR_BIT(ctx, 2))) {
            gm_set_u32(sp + 28, R(0));
            LFS(0, R(24) + 1084);
            { uint32_t ea_ = sp + 24; ctx->f[1].u = ld64(base, ea_); }
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[4].d);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[5].d * ctx->f[1].d);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
            cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[2].d);
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(24) + 1508);
                LFS(5, R(2) - 23568);
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 20, R(0));
                LFS(1, R(24) + 1080);
                gm_set_u32(sp + 28, R(0));
                LFS(0, R(24) + 1084);
                ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[5].d * ctx->f[1].d);
                { uint32_t ea_ = R(2) - 23560; ctx->f[3].u = ld64(base, ea_); }
                { uint32_t ea_ = sp + 16; ctx->f[2].u = ld64(base, ea_); }
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[5].d * ctx->f[0].d);
                { uint32_t ea_ = sp + 24; ctx->f[0].u = ld64(base, ea_); }
                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[3].d);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[3].d);
                ctx->f[29].d = ctx->ps1[29] = frsp(ctx->f[4].d / ctx->f[2].d);
                ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[1].d / ctx->f[0].d);
            }
        } else {
            R(0) = gm_u32(R(24) + 1508);
            LFS(5, R(2) - 23568);
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(sp + 20, R(0));
            LFS(1, R(24) + 1080);
            gm_set_u32(sp + 28, R(0));
            LFS(0, R(24) + 1084);
            ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[5].d * ctx->f[1].d);
            { uint32_t ea_ = R(2) - 23560; ctx->f[3].u = ld64(base, ea_); }
            { uint32_t ea_ = sp + 16; ctx->f[2].u = ld64(base, ea_); }
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[5].d * ctx->f[0].d);
            { uint32_t ea_ = sp + 24; ctx->f[0].u = ld64(base, ea_); }
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[3].d);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[3].d);
            ctx->f[29].d = ctx->ps1[29] = frsp(ctx->f[4].d / ctx->f[2].d);
            ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[1].d / ctx->f[0].d);
        }
        R(0) = 3;
        R(5) = R(24);
        LFS(0, R(2) - 23580);
        R(6) = 0;
        { uint32_t ea_ = R(2) - 23560; ctx->f[3].u = ld64(base, ea_); }
        R(7) = 0;
        R(3) = 1;
        ctx->ctr = R(0);
        for (;;) {
            R(4) = gm_u8(R(24) + 1515);
            { uint32_t s_ = R(7) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
            R(0) = R(4) &R(0);
            if (CMPS(R(0), 0) != 0) {
                R(0) = R(6) ^ 0x80000000u;
                gm_set_u32(sp + 20, R(0));
                R(6) = R(6) + 1;
                gm_set_u32(sp + 28, R(0));
                { uint32_t ea_ = sp + 16; ctx->f[2].u = ld64(base, ea_); }
                { uint32_t ea_ = sp + 24; ctx->f[1].u = ld64(base, ea_); }
                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[3].d);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[3].d);
                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[29].d * ctx->f[2].d);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[5].d * ctx->f[1].d);
                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[30].d - ctx->f[2].d);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[31].d - ctx->f[1].d);
                STFS(R(5) + 1080, 2);
                STFS(R(5) + 1084, 1);
            } else {
                STFS(R(5) + 1084, 0);
                STFS(R(5) + 1080, 0);
            }
            R(7) = R(7) + 1;
            R(4) = gm_u8(R(24) + 1515);
            { uint32_t s_ = R(7) & 63; R(0) = s_ > 31 ? 0 : R(3) << s_; }
            R(0) = R(4) &R(0);
            if (CMPS(R(0), 0) != 0) {
                R(0) = R(6) ^ 0x80000000u;
                gm_set_u32(sp + 20, R(0));
                R(6) = R(6) + 1;
                gm_set_u32(sp + 28, R(0));
                { uint32_t ea_ = sp + 16; ctx->f[2].u = ld64(base, ea_); }
                { uint32_t ea_ = sp + 24; ctx->f[1].u = ld64(base, ea_); }
                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[3].d);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[3].d);
                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[29].d * ctx->f[2].d);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[5].d * ctx->f[1].d);
                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[30].d - ctx->f[2].d);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[31].d - ctx->f[1].d);
                STFS(R(5) + 1092, 2);
                STFS(R(5) + 1096, 1);
            } else {
                STFS(R(5) + 1096, 0);
                STFS(R(5) + 1092, 0);
            }
            R(5) = R(5) + 24;
            R(7) = R(7) + 1;
            ctx->ctr--;
            if (ctx->ctr != 0) {
                GM_LOOP();
                continue;
            }
            break;
        }
    }
    R(11) = sp + 80;
}

/* 0x801183B0: (by use) */
static void fb_801183b0(GM_CTX) {
    I2_FN(0x801183B0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = 0;
    BL(0x801183CCu, hle_GetCameraByID__Fi);
    gm_set_u32(sp + 8, R(3));
    R(3) = sp + 8;
    R(4) = sp + 16;
    BL(0x801183DCu, hle_fn_80254110);
    LFS(3, R(2) - 23584);
    R(3) = R(31);
    LFS(0, sp + 16);
    LFS(1, R(2) - 23540);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d / ctx->f[0].d);
    LFS(0, R(2) - 23536);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[2].d);
    STFS(R(31) + 1164, 1);
    LFS(1, sp + 36);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d / ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
    STFS(R(31) + 1168, 0);
    BL(0x80118410u, hle_fn_8011A1A0);
    LFS(4, R(31) + 1164);
    LFS(0, R(2) - 23584);
    LFS(2, R(31) + 1168);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[4].d - ctx->f[0].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d * ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[4].d - ctx->f[3].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
    STFS(R(31) + 220, 1);
    STFS(R(31) + 224, 0);
}

/* 0x80118450: (by use) */
static void fb_80118450(GM_CTX) {
    I2_FN(0x80118450u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    R(4) = R(29);
    R(3) = sp + 8;
    NV_R(31, gm_u32(R(13) - 22656));
    NV_R(30, gm_u32(R(13) - 22704));
    BL(0x80118488u, hle_fn_80119140);
    R(4) = 0x80370000u;
    R(0) = gm_u32(R(13) - 21624);
    R(3) = R(4) + 32200;
    LFS(2, R(4) + 32200);
    LFS(0, R(3) + 8);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    LFS(1, R(3) + 4);
    STFS(sp + 16, 2);
    STFS(sp + 20, 1);
    STFS(sp + 24, 0);
    if (CR_BIT(ctx, 1)) {
        if (CMPS(R(0), 2) == 0) {
            R(3) = (R(30) + 0x90000u);
            LFS(3, R(31) + 56);
            LFS(4, R(3) - 352);
            LFS(2, R(3) - 344);
            ctx->f[0].u = ctx->f[4].u ^ 0x8000000000000000ull;
            LFS(1, R(2) - 23532);
            ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[3].d - ctx->f[2].d);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
            if ((cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
                ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[31].d + ctx->f[4].d);
            } else {
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[4].d);
                if ((cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
                    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[31].d - ctx->f[4].d);
                }
            }
            R(3) = (uint32_t)-1;
            BL(0x80118504u, hle_isGameStop__8dGameComFUl);
            if (CMPS(R(3), 0) == 0 && (R(0) = gm_u8(R(13) - 22918), R(0) = R(0) & 0xFu, CMPS(R(0), 0) == 0)) {
                LFS(0, R(29) + 1256);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[31].d);
                STFS(R(29) + 1256, 0);
            }
            LFS(0, R(29) + 1256);
            STFS(sp + 16, 0);
        }
    } else {
        LFS(1, R(29) + 1516);
        LFS(0, R(2) - 23528);
        ctx->f[2].u = ctx->f[1].u & ~0x8000000000000000ull;
        ctx->f[2].d = frsp(ctx->f[2].d);
        cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        R(0) = ctx->cr;
        R(0) = rotl32(R(0), 3) & 0x1u;
        if (CMPS(R(0), 0) != 0) {
            R(3) = (R(30) + 0x90000u);
            LFS(0, sp + 8);
            LFS(1, R(3) - 412);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
            STFS(sp + 16, 0);
        } else {
            LFS(0, sp + 8);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
            STFS(sp + 16, 0);
        }
    }
    R(3) = R(29);
    BL(0x80118580u, hle_fn_80116BB0);
    if (CMPS(R(3), 0) != 0) {
        if (CMPS(R(3), 1) != 0) {
            if (CMPS(R(3), 2) == 0) {
                R(3) = R(29);
                BL(0x801185F4u, hle_fn_80116B10);
                LFS(0, sp + 12);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
                STFS(sp + 20, 0);
            }
        } else {
            LFS(31, R(31) + 68);
            R(3) = R(29);
            BL(0x801185D0u, hle_fn_80116B10);
            LFS(2, R(2) - 23568);
            LFS(0, sp + 12);
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[31].d * ctx->f[2].d);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[2].d);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
            STFS(sp + 20, 0);
        }
    } else {
        LFS(31, R(31) + 68);
        R(3) = R(29);
        BL(0x801185A8u, hle_fn_80116B10);
        LFS(2, R(2) - 23568);
        LFS(0, sp + 12);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[31].d * ctx->f[2].d);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[2].d);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
        STFS(sp + 20, 0);
    }
    R(0) = 3;
    R(3) = R(29);
    LFS(2, R(2) - 23580);
    R(4) = 0;
    LFS(1, R(2) - 23524);
    LFS(5, sp + 16);
    LFS(4, sp + 20);
    ctx->ctr = R(0);
    for (;;) {
        LFS(3, R(29) + 220);
        LFS(0, R(3) + 1080);
        ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[5].d * ctx->f[3].d);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d * ctx->f[0].d);
        STFS(R(3) + 1176, 0);
        LFS(3, R(29) + 224);
        LFS(0, R(3) + 1084);
        ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[4].d * ctx->f[3].d);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d * ctx->f[0].d);
        STFS(R(3) + 1180, 0);
        STFS(R(3) + 1184, 2);
        R(0) = gm_u32(R(13) - 21624);
        if (CMPS(R(0), 2) == 0) {
            for (;;) {
                LFS(3, R(3) + 1176);
                LFS(0, R(13) - 21384);
                ctx->f[3].u = ctx->f[3].u & ~0x8000000000000000ull;
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
                ctx->f[3].d = frsp(ctx->f[3].d);
                if ((cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
                    GM_LOOP();
                    LFS(3, R(3) + 1176);
                    if ((cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[2].d), CR_BIT(ctx, 1))) {
                        LFS(0, R(13) - 21384);
                        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d - ctx->f[0].d);
                        STFS(R(3) + 1176, 0);
                    } else {
                        LFS(0, R(13) - 21384);
                        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d + ctx->f[0].d);
                        STFS(R(3) + 1176, 0);
                    }
                    continue;
                }
                break;
            }
        }
        LFS(3, R(29) + 220);
        LFS(0, R(3) + 1092);
        ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[5].d * ctx->f[3].d);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d * ctx->f[0].d);
        STFS(R(3) + 1188, 0);
        LFS(3, R(29) + 224);
        LFS(0, R(3) + 1096);
        ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[4].d * ctx->f[3].d);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d * ctx->f[0].d);
        STFS(R(3) + 1192, 0);
        STFS(R(3) + 1196, 2);
        R(0) = gm_u32(R(13) - 21624);
        if (CMPS(R(0), 2) == 0) {
            for (;;) {
                LFS(3, R(3) + 1188);
                LFS(0, R(13) - 21384);
                ctx->f[3].u = ctx->f[3].u & ~0x8000000000000000ull;
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
                ctx->f[3].d = frsp(ctx->f[3].d);
                if ((cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
                    GM_LOOP();
                    LFS(3, R(3) + 1188);
                    if ((cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[2].d), CR_BIT(ctx, 1))) {
                        LFS(0, R(13) - 21384);
                        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d - ctx->f[0].d);
                        STFS(R(3) + 1188, 0);
                    } else {
                        LFS(0, R(13) - 21384);
                        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d + ctx->f[0].d);
                        STFS(R(3) + 1188, 0);
                    }
                    continue;
                }
                break;
            }
        }
        R(3) = R(3) + 24;
        R(4) = R(4) + 1;
        ctx->ctr--;
        if (!(ctx->ctr != 0)) {
            break;
        } else {
            GM_LOOP();
            continue;
        }
    }
}

/* 0x80118760: (by use) */
static void fb_80118760(GM_CTX) {
    I2_FN(0x80118760u);
    gptr sp = gm_frame_sp;
    LFS(1, R(2) - 23568);
    LFS(27, R(2) - 23584);
    LFS(26, R(2) - 23520);
    NV_R(31, R(3));
    R(3) = 0;
    R(4) = gm_u32(R(13) - 22656);
    LFS(0, R(4) + 64);
    LFS(2, R(4) + 68);
    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[1].d * ctx->f[2].d);
    ctx->f[29].d = ctx->ps1[29] = frsp(ctx->f[1].d * ctx->f[0].d);
    ctx->f[30].u = ctx->f[31].u ^ 0x8000000000000000ull;
    ctx->f[28].u = ctx->f[29].u ^ 0x8000000000000000ull;
    BL(0x801187D8u, hle_GetCameraByID__Fi);
    gm_set_u32(sp + 8, R(3));
    R(3) = sp + 8;
    R(4) = sp + 16;
    BL(0x801187E8u, hle_GetCameraMtx__Q34nw4r3g3d6CameraCFPQ34nw4r4math5MTX34);
    ctx->f[1].u = ctx->f[31].u;
    R(3) = R(31) + 1268;
    ctx->f[2].u = ctx->f[30].u;
    R(4) = sp + 16;
    ctx->f[3].u = ctx->f[29].u;
    R(5) = 1;
    ctx->f[4].u = ctx->f[28].u;
    ctx->f[5].u = ctx->f[27].u;
    ctx->f[6].u = ctx->f[26].u;
    BL(0x80118810u, hle_fn_8016DEC0);
}

/* 0x80118860: (by use) */
static void fb_80118860(GM_CTX) {
    I2_FN(0x80118860u);
    gptr sp = gm_frame_sp;
    NV_R(26, R(4));
    NV_R(25, R(3));
    R(3) = R(26);
    BL(0x80118884u, hle_fn_80168400);
    NV_R(31, 0x80300000u);
    gm_set_u32(sp + 12, R(3));
    NV_R(31, (R(31) - 28688));
    NV_R(27, 0);
    for (;;) {
        R(3) = sp + 12;
        BL(0x801189B8u, hle_GetResNodeNumEntries__Q34nw4r3g3d6ResMdlCFv);
        if (CMPU(R(27), R(3)) < 0) {
            GM_LOOP();
            R(4) = R(27);
            R(3) = sp + 12;
            BL(0x801188A4u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
            LFS(1, R(3) + 68);
            NV_R(30, R(3));
            STFS(sp + 16, 1);
            R(0) = 0;
            LFS(3, R(3) + 72);
            STFS(sp + 20, 3);
            LFS(2, R(3) + 76);
            STFS(sp + 24, 2);
            LFS(0, R(3) + 80);
            STFS(sp + 28, 0);
            cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
            LFS(1, R(3) + 84);
            STFS(sp + 32, 1);
            LFS(0, R(3) + 88);
            STFS(sp + 36, 0);
            if (CR_BIT(ctx, 2) && (cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[1].d), CR_BIT(ctx, 2)) && (cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d), CR_BIT(ctx, 2))) {
                R(0) = 1;
            }
            if (CMPS(R(0), 0) == 0) {
                NV_R(29, gm_u32(R(26) + 4));
                NV_R(28, 0);
                if (CMPS(R(29), 0) != 0) {
                    gm_set_u32(sp + 8, R(31));
                    R(3) = R(29);
                    R(4) = sp + 8;
                    R(12) = gm_u32(R(29) + 0);
                    R(12) = gm_u32(R(12) + 8);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8011892Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    if (CMPS(R(3), 0) != 0) {
                        NV_R(28, 1);
                    }
                }
                if (CMPS(R(28), 0) == 0) {
                    NV_R(29, 0);
                }
                cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
                R(5) = gm_u32(R(29) + 236);
                if (!(CR_BIT(ctx, 2))) {
                    R(0) = gm_u32(R(30) + 16);
                } else {
                    R(0) = 0;
                }
                R(0) = (uint32_t)((int32_t)R(0) * 48);
                R(3) = sp + 40;
                R(4) = sp + 16;
                R(5) = R(5) + R(0);
                BL(0x80118974u, hle_fn_80238750);
                R(3) = R(25) + 1268;
                R(4) = sp + 40;
                BL(0x80118980u, hle_fn_8016E3A0);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = R(26);
                    R(4) = R(27);
                    R(5) = 1;
                    BL(0x80118998u, hle_fn_8000D660);
                } else {
                    R(3) = R(26);
                    R(4) = R(27);
                    R(5) = 0;
                    BL(0x801189ACu, hle_fn_8000D660);
                }
            }
            NV_R(27, (R(27) + 1));
            continue;
        }
        break;
    }
    R(11) = sp + 96;
}

/* 0x801189E0: (by use) */
static void fb_801189e0(GM_CTX) {
    R(0) = (uint32_t)((int32_t)R(5) * 12);
    LFS(5, R(4) + 1184);
    LFS(3, R(4) + 1180);
    LFS(1, R(4) + 1176);
    R(4) = R(4) + R(0);
    LFS(4, R(4) + 1184);
    LFS(2, R(4) + 1180);
    LFS(0, R(4) + 1176);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[5].d - ctx->f[4].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d - ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    STFS(R(3) + 8, 4);
    STFS(R(3) + 0, 0);
    STFS(R(3) + 4, 2);
}

/* 0x80118A20: (by use) */
static void fb_80118a20(GM_CTX) {
    I2_FN(0x80118A20u);
    gptr sp = gm_frame_sp;
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(28, R(5));
    R(3) = R(6);
    BL(0x80118A48u, hle_GetResNode__Q34nw4r3g3d6ResMdlCFUl);
    NV_R(29, gm_u32(R(3) + 8));
    NV_R(31, R(3));
    if (CMPS(R(29), 0) != 0) {
        NV_R(30, R(3) + R(29));
    } else {
        NV_R(30, 0);
    }
    R(3) = R(30);
    R(4) = R(13) - 25444;
    R(5) = 6;
    BL(0x80118A74u, hle_memcmp__FPCvPCvUi);
    if (CMPS(R(3), 0) == 0) {
        { uint32_t a_ = sp; R(4) = a_ + 0xA8u; ctx->xer_ca = R(4) < a_; }
        if (CMPS(R(4), 0) != 0) {
            R(3) = gm_u32(R(28) + 0);
            BL(0x80118A8Cu, PSMTXCopy_801C0500);
        }
        R(3) = gm_u32(R(13) - 22656);
        cr_cmp_u(ctx, 0, R(27), 0x64u);
        LFS(2, sp + 180);
        LFS(1, R(3) + 64);
        LFS(0, R(2) - 23568);
        LFS(3, sp + 196);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
        LFS(4, R(3) + 56);
        LFS(0, sp + 212);
        STFS(sp + 84, 2);
        ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[4].d + ctx->f[1].d);
        LFS(5, R(2) - 23516);
        STFS(sp + 88, 3);
        LFS(6, R(2) - 23580);
        STFS(sp + 92, 0);
        STFS(sp + 108, 2);
        STFS(sp + 112, 3);
        STFS(sp + 116, 0);
        if (CR_BIT(ctx, 0)) {
            if ((cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[4].d), CR_BIT(ctx, 0))) {
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[4].d - ctx->f[2].d);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d / ctx->f[1].d);
                ctx->f[6].u = ctx->f[0].u ^ 0x8000000000000000ull;
            } else {
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[4].d);
                ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[0].d / ctx->f[1].d);
            }
        }
        R(0) = gm_u8(R(30) + 6);
        R(3) = (uint32_t)(int8_t)R(0);
        R(0) = R(3) - 48;
        if (CMPU(R(0), 0x9u) <= 0) {
            R(3) = 0x80320000u;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = R(3) + 15112;
            R(3) = gm_u32(R(3) + R(0));
            ctx->ctr = R(3);
            switch (ctx->ctr) {
            case 0x80118B24u:
                LFS(5, R(2) - 23512);
                break;
            case 0x80118B2Cu:
                LFS(5, R(2) - 23508);
                break;
            case 0x80118B34u:
                LFS(5, R(2) - 23504);
                break;
            case 0x80118B3Cu:
                LFS(5, R(2) - 23500);
                break;
            case 0x80118B44u:
                LFS(5, R(2) - 23496);
                break;
            case 0x80118B4Cu:
                LFS(5, R(2) - 23492);
                break;
            case 0x80118B54u:
                LFS(5, R(2) - 23488);
                break;
            case 0x80118B5Cu:
                LFS(5, R(2) - 23484);
                break;
            case 0x80118B64u:
                LFS(5, R(2) - 23480);
                break;
            case 0x80118B68u:
                break;
            default: ppc_call_indirect(ctx, base, ctx->ctr); return;
            }
        }
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[6].d * ctx->f[5].d);
        R(3) = sp + 168;
        R(4) = sp + 8;
        ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
        { uint32_t ea_ = sp + 216; st64(base, ea_, ctx->f[0].u); }
        R(0) = gm_u32(sp + 220);
        gm_set_u16(sp + 8, R(0));
        BL(0x80118B88u, hle_applyRotationY__4mMtxFPs);
        R(4) = gm_u32(R(28) + 0);
        R(3) = sp + 168;
        BL(0x80118B94u, PSMTXCopy_801C0500);
    } else {
        if (CMPS(R(29), 0) != 0) {
            R(3) = R(31) + R(29);
        } else {
            R(3) = 0;
        }
        R(4) = R(13) - 25452;
        R(5) = 6;
        BL(0x80118BB8u, hle_memcmp__FPCvPCvUi);
        if (CMPS(R(3), 0) == 0) {
            { uint32_t a_ = sp; R(4) = a_ + 0xA8u; ctx->xer_ca = R(4) < a_; }
            if (CMPS(R(4), 0) != 0) {
                R(3) = gm_u32(R(28) + 0);
                BL(0x80118BD0u, PSMTXCopy_801C0500);
            }
            R(0) = gm_u8(R(30) + 6);
            LFS(0, R(2) - 23580);
            R(0) = (uint32_t)(int8_t)R(0);
            STFS(sp + 96, 0);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 65);
            STFS(sp + 100, 0);
            STFS(sp + 104, 0);
            if (!(CR_BIT(ctx, 2))) {
                if (CMPS(R(0), 66) != 0) {
                    if (CMPS(R(0), 67) != 0) {
                        if (CMPS(R(0), 68) != 0) {
                            if (CMPS(R(0), 69) != 0) {
                                if (CMPS(R(0), 70) == 0) {
                                    R(4) = gm_u32(R(26) + 4);
                                    R(3) = sp + 12;
                                    R(5) = 5;
                                    BL(0x80118D08u, hle_fn_801189E0);
                                    LFS(2, sp + 12);
                                    LFS(1, sp + 16);
                                    LFS(0, sp + 20);
                                    STFS(sp + 96, 2);
                                    STFS(sp + 100, 1);
                                    STFS(sp + 104, 0);
                                }
                            } else {
                                R(4) = gm_u32(R(26) + 4);
                                R(3) = sp + 24;
                                R(5) = 4;
                                BL(0x80118CDCu, hle_fn_801189E0);
                                LFS(2, sp + 24);
                                LFS(1, sp + 28);
                                LFS(0, sp + 32);
                                STFS(sp + 96, 2);
                                STFS(sp + 100, 1);
                                STFS(sp + 104, 0);
                            }
                        } else {
                            R(4) = gm_u32(R(26) + 4);
                            R(3) = sp + 36;
                            R(5) = 3;
                            BL(0x80118CB0u, hle_fn_801189E0);
                            LFS(2, sp + 36);
                            LFS(1, sp + 40);
                            LFS(0, sp + 44);
                            STFS(sp + 96, 2);
                            STFS(sp + 100, 1);
                            STFS(sp + 104, 0);
                        }
                    } else {
                        R(4) = gm_u32(R(26) + 4);
                        R(3) = sp + 48;
                        R(5) = 2;
                        BL(0x80118C84u, hle_fn_801189E0);
                        LFS(2, sp + 48);
                        LFS(1, sp + 52);
                        LFS(0, sp + 56);
                        STFS(sp + 96, 2);
                        STFS(sp + 100, 1);
                        STFS(sp + 104, 0);
                    }
                } else {
                    R(4) = gm_u32(R(26) + 4);
                    R(3) = sp + 60;
                    R(5) = 1;
                    BL(0x80118C58u, hle_fn_801189E0);
                    LFS(2, sp + 60);
                    LFS(1, sp + 64);
                    LFS(0, sp + 68);
                    STFS(sp + 96, 2);
                    STFS(sp + 100, 1);
                    STFS(sp + 104, 0);
                }
            } else {
                R(4) = gm_u32(R(26) + 4);
                R(3) = sp + 72;
                R(5) = 0;
                BL(0x80118C2Cu, hle_fn_801189E0);
                LFS(2, sp + 72);
                LFS(1, sp + 76);
                LFS(0, sp + 80);
                STFS(sp + 96, 2);
                STFS(sp + 100, 1);
                STFS(sp + 104, 0);
            }
            LFS(2, sp + 100);
            R(3) = sp + 168;
            LFS(1, sp + 96);
            LFS(3, R(2) - 23580);
            BL(0x80118D34u, PSMTXTrans_801C0BD0);
            { uint32_t a_ = sp; R(4) = a_ + 0x78u; ctx->xer_ca = R(4) < a_; }
            if (CMPS(R(4), 0) != 0) {
                R(3) = gm_u32(R(28) + 0);
                BL(0x80118D44u, PSMTXCopy_801C0500);
            }
            R(3) = sp + 168;
            R(4) = sp + 120;
            R(5) = R(3);
            BL(0x80118D54u, PSMTXConcat_801C0540);
            R(4) = gm_u32(R(28) + 0);
            R(3) = sp + 168;
            BL(0x80118D60u, PSMTXCopy_801C0500);
        }
    }
    R(11) = sp + 256;
}

/* 0x80118D80: (by use) */
static void fb_80118d80(GM_CTX) {
    R(0) = gm_u32(R(3) + 1252);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 956);
}

/* 0x80118DA0: (by use) */
static void fb_80118da0(GM_CTX) {
    R(0) = gm_u32(R(3) + 1252);
    if (CMPS(R(0), 0) == 0) {
        R(3) = gm_u32(R(3) + 960);
    } else {
        R(3) = gm_u32(R(3) + 956);
    }
}

/* 0x80118DC0: (by use) */
static void fb_80118dc0(GM_CTX) {
    I2_FN(0x80118DC0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 48;
    NV_R(29, R(3));
    R(3) = (uint32_t)-1;
    BL(0x80118DE8u, hle_isGameStop__8dGameComFUl);
    if (CMPS(R(3), 0) == 0 && (R(0) = gm_u8(R(13) - 22918), R(0) = R(0) & 0xFu, CMPS(R(0), 0) == 0)) {
        R(3) = gm_u32(R(13) - 22848);
        NV_R(31, 0);
        NV_R(30, 0);
        R(0) = gm_u32(R(3) + 48);
        if (CMPS(R(0), 0) != 0) {
            NV_R(31, 1);
        }
        R(0) = gm_u8(R(29) + 1581);
        if (CMPS(R(0), 0) != 0) {
            R(0) = 0;
            gm_set_u8(R(29) + 1581, R(0));
            NV_R(30, 1);
        }
        R(0) = gm_u32(R(29) + 1252);
        R(3) = 0x80370000u;
        R(3) = R(3) + 21568;
        R(0) = rotl32(R(0), 7) & 0xFFFFFF80u;
        R(3) = R(3) + R(0);
        R(0) = gm_u8(R(3) + 32);
        if (CMPS(R(0), 0) == 0) {
            LFS(31, R(2) - 23580);
            NV_R(28, R(29));
            NV_R(26, 0);
            for (;;) {
                NV_R(27, R(28));
                NV_R(25, 0);
                for (;;) {
                    R(3) = gm_u32(R(27) + 964);
                    R(0) = gm_u32(R(3) + 0);
                    if (CMPS(R(0), 0) != 0) {
                        if (CMPS(R(31), 0) != 0 && (R(3) = gm_u32(R(3) + 4), CMPS(R(3), 0) != 0)) {
                            LFS(1, R(2) - 23580);
                            BL(0x80118E90u, hle_setCurrentFrame__Q23m3d6fanm_cFf);
                            R(3) = gm_u32(R(27) + 964);
                            LFS(1, R(2) - 23584);
                            R(3) = gm_u32(R(3) + 4);
                            BL(0x80118EA0u, hle_setUpdateRate__Q23m3d6banm_cFf);
                        }
                        R(0) = gm_u8(R(29) + 1580);
                        if (CMPS(R(0), 0) != 0 && (R(3) = gm_u32(R(27) + 964), NV_R(24, gm_u32(R(3) + 12)), CMPS(R(24), 0) != 0)) {
                            if (CMPS(R(30), 0) != 0) {
                                LFS(0, R(29) + 1584);
                                STFS(R(29) + 1592, 0);
                            }
                            LFS(1, R(29) + 1588);
                            cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[31].d);
                            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                            if (CR_BIT(ctx, 2)) {
                                R(3) = R(24);
                                R(4) = 0;
                                BL(0x80118EE8u, hle_getEntryField28__Q23m3d11anmTexSrt_cFi);
                                LFS(2, R(29) + 1592);
                                LFS(0, R(29) + 1588);
                                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
                                cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
                                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                                if (CR_BIT(ctx, 2)) {
                                    R(3) = R(24);
                                    R(4) = 0;
                                    BL(0x80118F0Cu, hle_getEntryField28__Q23m3d11anmTexSrt_cFi);
                                    STFS(R(29) + 1592, 1);
                                } else {
                                    STFS(R(29) + 1592, 0);
                                }
                            } else {
                                LFS(0, R(29) + 1592);
                                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
                                cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[31].d);
                                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                                if (CR_BIT(ctx, 2)) {
                                    STFS(R(29) + 1592, 0);
                                } else {
                                    STFS(R(29) + 1592, 31);
                                }
                            }
                            LFS(1, R(29) + 1592);
                            R(3) = R(24);
                            R(4) = 0;
                            BL(0x80118F4Cu, hle_setFrameForEntry__Q23m3d11anmTexSrt_cFfi);
                        }
                        R(3) = gm_u32(R(27) + 964);
                        R(3) = gm_u32(R(3) + 0);
                        R(12) = gm_u32(R(3) + 0);
                        R(12) = gm_u32(R(12) + 28);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80118F64u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                    R(0) = gm_u8(R(29) + 1580);
                    if (CMPS(R(0), 0) == 0 && (R(3) = gm_u32(R(27) + 964), R(3) = gm_u32(R(3) + 12), CMPS(R(3), 0) != 0)) {
                        R(12) = gm_u32(R(3) + 0);
                        R(12) = gm_u32(R(12) + 20);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80118F90u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                    R(3) = gm_u32(R(27) + 964);
                    R(3) = gm_u32(R(3) + 8);
                    if (CMPS(R(3), 0) != 0) {
                        R(12) = gm_u32(R(3) + 0);
                        R(12) = gm_u32(R(12) + 20);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80118FB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                    NV_R(25, (R(25) + 1));
                    NV_R(27, (R(27) + 4));
                    if (CMPS(R(25), 9) < 0) {
                        GM_LOOP();
                        continue;
                    }
                    break;
                }
                NV_R(26, (R(26) + 1));
                NV_R(28, (R(28) + 36));
                if (CMPS(R(26), 3) < 0) {
                    GM_LOOP();
                    continue;
                }
                break;
            }
        }
        R(3) = gm_u32(R(29) + 1072);
        if (CMPS(R(3), 0) != 0) {
            R(3) = gm_u32(R(3) + 0);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 28);
                ctx->ctr = R(12);
                { ctx->lr = 0x80118FF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(3) = gm_u32(R(29) + 1072);
            R(3) = gm_u32(R(3) + 12);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x80119018u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(3) = gm_u32(R(29) + 1072);
            R(3) = gm_u32(R(3) + 8);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x80119038u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
    R(11) = sp + 48;
}

/* 0x80119060: (by use) */
static void fb_80119060(GM_CTX) {
    I2_FN(0x80119060u);
    gptr sp = gm_frame_sp;
    NV_R(27, R(3));
    BL(0x8011907Cu, hle_fn_80118D80);
    NV_R(29, R(3));
    R(3) = R(27);
    R(4) = gm_u16(R(29) + 10);
    R(5) = sp + 136;
    R(6) = sp + 72;
    R(7) = sp + 8;
    NV_R(28, 1);
    BL(0x8011909Cu, hle_fn_80116340);
    R(4) = gm_u16(R(29) + 12);
    NV_R(30, R(3));
    R(3) = R(27);
    R(5) = sp + 200;
    R(6) = sp + 72;
    R(7) = sp + 8;
    BL(0x801190B8u, hle_fn_80116340);
    R(4) = gm_u16(R(29) + 14);
    NV_R(31, R(3));
    R(3) = R(27);
    R(5) = sp + 264;
    R(6) = sp + 72;
    R(7) = sp + 8;
    BL(0x801190D4u, hle_fn_80116340);
    R(0) = gm_u16(R(29) + 10);
    if (CMPS(R(0), 0) != 0 && CMPS(R(30), 0) == 0) {
        NV_R(28, 0);
    }
    R(0) = gm_u16(R(29) + 12);
    if (CMPS(R(0), 0) != 0 && CMPS(R(31), 0) == 0) {
        NV_R(28, 0);
    }
    R(0) = gm_u16(R(29) + 14);
    if (CMPS(R(0), 0) != 0 && CMPS(R(3), 0) == 0) {
        NV_R(28, 0);
    }
    R(11) = sp + 352;
    R(3) = R(28);
}

/* 0x80119140: (by use) */
static void fb_80119140(GM_CTX) {
    R(4) = gm_u32(R(13) - 22656);
    LFS(1, R(2) - 23568);
    LFS(0, R(4) + 64);
    LFS(2, R(4) + 56);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
    STFS(R(3) + 0, 0);
    LFS(0, R(4) + 68);
    LFS(2, R(4) + 60);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
    STFS(R(3) + 4, 0);
}

/* 0x80119180: (by use) */
static void fb_80119180(GM_CTX) {
    I2_FN(0x80119180u);
    R(6) = R(4);
    R(7) = 0;
    R(0) = (uint32_t)((int32_t)R(5) * 276);
    R(8) = 0;
    NV_R(31, R(3) + R(5));
    R(3) = R(3) + R(0);
    R(5) = 0x80320000u;
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(4) = R(5) + 15152;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    { ctx->lr = 0x801191C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    gm_set_u8(R(31) + 18, R(3));
    R(3) = R(3) & 0xFFu;
}

/* 0x801191E0: (by use) */
static void fb_801191e0(GM_CTX) {
    I2_FN(0x801191E0u);
    R(6) = 0;
    R(0) = (uint32_t)((int32_t)R(5) * 276);
    NV_R(31, R(3) + R(5));
    R(3) = R(3) + R(0);
    R(5) = 0;
    { uint32_t ea_ = R(3) + 24; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 176);
    ctx->ctr = R(12);
    { ctx->lr = 0x80119214u; ppc_call_indirect(ctx, base, ctx->ctr); }
    gm_set_u8(R(31) + 18, R(3));
    R(3) = R(3) & 0xFFu;
}

/* 0x80119230: (by use) */
static void fb_80119230(GM_CTX) {
    R(3) = R(4);
    R(4) = R(5);
    R(5) = R(6);
    hle_fn_80168230(ctx, base);
}

/* 0x80119240: (by use) */
static void fb_80119240(GM_CTX) {
    I2_FN(0x80119240u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 128;
    NV_R(31, R(3));
    R(3) = (uint32_t)-1;
    BL(0x80119270u, hle_isGameStop__8dGameComFUl);
    if (CMPS(R(3), 0) == 0) {
        R(0) = gm_u8(R(13) - 22918);
        R(0) = R(0) & 0xFu;
        if (CMPS(R(0), 0) == 0) {
            R(0) = gm_u32(R(31) + 1252);
            NV_R(26, 0);
            if (CMPS(R(0), 1) != 0) {
                R(3) = gm_u32(R(13) - 22848);
                R(0) = gm_u32(R(3) + 48);
                if (CMPS(R(0), 0) != 0) {
                    R(0) = 0;
                    gm_set_u32(R(3) + 48, R(0));
                    NV_R(26, 1);
                }
                R(4) = R(31);
                R(3) = sp + 16;
                BL(0x801192C0u, hle_fn_80119140);
                LFS(1, sp + 16);
                NV_R(29, R(31));
                LFS(0, sp + 20);
                NV_R(30, (sp + 48));
                LFS(30, R(2) - 23580);
                NV_R(25, 0);
                STFS(sp + 60, 1);
                LFS(31, R(2) - 23476);
                STFS(sp + 64, 0);
                STFS(sp + 68, 30);
                for (;;) {
                    NV_R(28, R(29));
                    NV_R(24, 0);
                    for (;;) {
                        R(3) = gm_u32(R(28) + 964);
                        NV_R(23, gm_u32(R(3) + 0));
                        if (CMPS(R(23), 0) != 0 && (R(0) = gm_u8(R(3) + 17), CMPS(R(0), 0) != 0) && (R(0) = gm_u8(R(3) + 20), CMPS(R(0), 0) != 0)) {
                            NV_R(27, R(31));
                            NV_R(22, 0);
                            for (;;) {
                                if (CMPS(R(26), 0) != 0) {
                                    R(5) = gm_u16(R(27) + 1524);
                                    R(3) = R(31);
                                    R(4) = R(23);
                                    R(6) = sp + 72;
                                    BL(0x8011933Cu, hle_fn_80119230);
                                    LFS(0, sp + 80);
                                    R(5) = R(22);
                                    LFS(1, sp + 76);
                                    R(4) = sp + 36;
                                    LFS(2, sp + 72);
                                    STFS(sp + 36, 2);
                                    STFS(sp + 40, 1);
                                    STFS(sp + 44, 0);
                                    R(3) = gm_u32(R(28) + 964);
                                    BL(0x80119364u, hle_fn_80119180);
                                    LFS(3, sp + 72);
                                    LFS(2, sp + 16);
                                    LFS(1, sp + 76);
                                    LFS(0, sp + 20);
                                    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d - ctx->f[2].d);
                                    STFS(sp + 56, 30);
                                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
                                    STFS(sp + 48, 2);
                                    STFS(sp + 52, 0);
                                    { uint32_t ea_ = R(30) + 0; psq_l(ctx, base, 0, ea_, 0, 0); }
                                    { double a_ = frsp(ctx->f[0].d * ctx->f[0].d), b_ = frsp(ctx->ps1[0] * ctx->ps1[0]); ctx->f[0].d = a_; ctx->ps1[0] = b_; }
                                    { double a_ = frsp(ctx->f[30].d * ctx->f[30].d + ctx->f[0].d), b_ = frsp(ctx->ps1[30] * ctx->ps1[30] + ctx->ps1[0]); ctx->f[1].d = a_; ctx->ps1[1] = b_; }
                                    { double a_ = frsp(ctx->f[1].d + ctx->ps1[0]), b_ = frsp(ctx->ps1[0]); ctx->f[1].d = a_; ctx->ps1[1] = b_; }
                                    if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[31].d), CR_BIT(ctx, 0))) {
                                        { uint32_t ea_ = R(30) + 0; psq_l(ctx, base, 3, ea_, 0, 0); }
                                        LFS(2, sp + 72);
                                        { double a_ = frsp(ctx->f[3].d * ctx->f[3].d), b_ = frsp(ctx->ps1[3] * ctx->ps1[3]); ctx->f[3].d = a_; ctx->ps1[3] = b_; }
                                        LFS(1, sp + 76);
                                        LFS(0, sp + 80);
                                        STFS(sp + 60, 2);
                                        { double a_ = frsp(ctx->f[30].d * ctx->f[30].d + ctx->f[3].d), b_ = frsp(ctx->ps1[30] * ctx->ps1[30] + ctx->ps1[3]); ctx->f[31].d = a_; ctx->ps1[31] = b_; }
                                        STFS(sp + 64, 1);
                                        { double a_ = frsp(ctx->f[31].d + ctx->ps1[3]), b_ = frsp(ctx->ps1[3]); ctx->f[31].d = a_; ctx->ps1[31] = b_; }
                                        STFS(sp + 68, 0);
                                    }
                                } else {
                                    R(0) = gm_u32(R(28) + 964);
                                    R(3) = R(0) + R(22);
                                    R(0) = gm_u8(R(3) + 18);
                                    if (CMPS(R(0), 0) != 0) {
                                        R(5) = gm_u16(R(27) + 1524);
                                        R(3) = R(31);
                                        R(4) = R(23);
                                        R(6) = sp + 72;
                                        BL(0x801193F4u, hle_fn_80119230);
                                        LFS(0, sp + 80);
                                        R(5) = R(22);
                                        LFS(1, sp + 76);
                                        R(4) = sp + 24;
                                        LFS(2, sp + 72);
                                        STFS(sp + 24, 2);
                                        STFS(sp + 28, 1);
                                        STFS(sp + 32, 0);
                                        R(3) = gm_u32(R(28) + 964);
                                        BL(0x8011941Cu, hle_fn_801191E0);
                                    }
                                }
                                NV_R(22, (R(22) + 1));
                                NV_R(27, (R(27) + 2));
                                if (CMPS(R(22), 2) < 0) {
                                    GM_LOOP();
                                    continue;
                                }
                                break;
                            }
                        }
                        NV_R(24, (R(24) + 1));
                        NV_R(28, (R(28) + 4));
                        if (CMPS(R(24), 9) < 0) {
                            GM_LOOP();
                            continue;
                        }
                        break;
                    }
                    NV_R(25, (R(25) + 1));
                    NV_R(29, (R(29) + 36));
                    if (CMPS(R(25), 3) < 0) {
                        GM_LOOP();
                        continue;
                    }
                    break;
                }
                if (CMPS(R(26), 0) != 0) {
                    NV_R(30, gm_u32(R(13) - 22816));
                    R(3) = sp + 8;
                    R(4) = sp + 60;
                    BL(0x80119464u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
                    R(3) = R(30);
                    R(5) = sp + 8;
                    R(4) = 717;
                    R(6) = 0;
                    BL(0x80119478u, hle_startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul);
                }
            }
        }
    }
    R(11) = sp + 128;
}

/* 0x801194A0: (by use) */
static void fb_801194a0(GM_CTX) {
    I2_FN(0x801194A0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x3E100000u;
    R(9) = 0;
    R(0) = 561;
    R(6) = R(4) - 31775;
    NV_R(30, R(3));
    NV_R(31, gm_u32(R(13) - 22656));
    R(8) = gm_u32(R(3) + 952);
    ctx->ctr = R(0);
    for (;;) {
        R(4) = gm_u32(R(8) + 12);
        if (CMPS(R(4), 9) != 0) {
            R(0) = R(9) & 0xFFFFu;
            R(7) = gm_u16(R(3) + 1528);
            R(4) = (uint32_t)(((int64_t)(int32_t)R(6) * (int32_t)R(0)) >> 32);
            { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(4) = (uint32_t)(v_ >> 4); }
            R(5) = rotl32(R(4), 1) & 0x1u;
            R(4) = R(4) + R(5);
            R(4) = (uint32_t)((int32_t)R(4) * 66);
            R(4) = R(0) - R(4);
            if (CMPS(R(7), R(4)) == 0) {
                R(4) = 0x3E100000u;
                R(4) = R(4) - 31775;
                R(0) = (uint32_t)(((int64_t)(int32_t)R(4) * (int32_t)R(0)) >> 32);
                { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(0) = (uint32_t)(v_ >> 4); }
                R(4) = rotl32(R(0), 1) & 0x1u;
                R(0) = R(0) + R(4);
                gm_set_u16(R(3) + 1530, R(0));
                break;
            }
        }
        R(4) = gm_u32(R(8) + 28);
        R(9) = R(9) + 1;
        R(0) = R(9) & 0xFFFFu;
        R(8) = R(8) + 16;
        if (CMPS(R(4), 9) != 0) {
            R(4) = (uint32_t)(((int64_t)(int32_t)R(6) * (int32_t)R(0)) >> 32);
            R(7) = gm_u16(R(3) + 1528);
            { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(4) = (uint32_t)(v_ >> 4); }
            R(5) = rotl32(R(4), 1) & 0x1u;
            R(4) = R(4) + R(5);
            R(4) = (uint32_t)((int32_t)R(4) * 66);
            R(4) = R(0) - R(4);
            if (CMPS(R(7), R(4)) == 0) {
                R(4) = 0x3E100000u;
                R(4) = R(4) - 31775;
                R(0) = (uint32_t)(((int64_t)(int32_t)R(4) * (int32_t)R(0)) >> 32);
                { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(0) = (uint32_t)(v_ >> 4); }
                R(4) = rotl32(R(0), 1) & 0x1u;
                R(0) = R(0) + R(4);
                gm_set_u16(R(3) + 1530, R(0));
                break;
            }
        }
        R(4) = gm_u32(R(8) + 28);
        R(9) = R(9) + 1;
        R(0) = R(9) & 0xFFFFu;
        R(8) = R(8) + 16;
        if (CMPS(R(4), 9) != 0) {
            R(4) = (uint32_t)(((int64_t)(int32_t)R(6) * (int32_t)R(0)) >> 32);
            R(7) = gm_u16(R(3) + 1528);
            { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(4) = (uint32_t)(v_ >> 4); }
            R(5) = rotl32(R(4), 1) & 0x1u;
            R(4) = R(4) + R(5);
            R(4) = (uint32_t)((int32_t)R(4) * 66);
            R(4) = R(0) - R(4);
            if (CMPS(R(7), R(4)) == 0) {
                R(4) = 0x3E100000u;
                R(4) = R(4) - 31775;
                R(0) = (uint32_t)(((int64_t)(int32_t)R(4) * (int32_t)R(0)) >> 32);
                { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(0) = (uint32_t)(v_ >> 4); }
                R(4) = rotl32(R(0), 1) & 0x1u;
                R(0) = R(0) + R(4);
                gm_set_u16(R(3) + 1530, R(0));
                break;
            }
        }
        R(4) = gm_u32(R(8) + 28);
        R(9) = R(9) + 1;
        R(0) = R(9) & 0xFFFFu;
        R(8) = R(8) + 16;
        if (CMPS(R(4), 9) != 0) {
            R(4) = (uint32_t)(((int64_t)(int32_t)R(6) * (int32_t)R(0)) >> 32);
            R(7) = gm_u16(R(3) + 1528);
            { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(4) = (uint32_t)(v_ >> 4); }
            R(5) = rotl32(R(4), 1) & 0x1u;
            R(4) = R(4) + R(5);
            R(4) = (uint32_t)((int32_t)R(4) * 66);
            R(4) = R(0) - R(4);
            if (CMPS(R(7), R(4)) == 0) {
                R(4) = 0x3E100000u;
                R(4) = R(4) - 31775;
                R(0) = (uint32_t)(((int64_t)(int32_t)R(4) * (int32_t)R(0)) >> 32);
                { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(0) = (uint32_t)(v_ >> 4); }
                R(4) = rotl32(R(0), 1) & 0x1u;
                R(0) = R(0) + R(4);
                gm_set_u16(R(3) + 1530, R(0));
                break;
            }
        }
        R(9) = R(9) + 1;
        R(8) = R(8) + 16;
        ctx->ctr--;
        if (ctx->ctr != 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    LFS(3, R(8) + 0);
    LFS(2, R(3) + 1152);
    LFS(0, R(3) + 1156);
    R(3) = R(30);
    LFS(1, R(8) + 4);
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[3].d + ctx->f[2].d);
    ctx->f[30].d = ctx->ps1[30] = frsp(ctx->f[1].d + ctx->f[0].d);
    BL(0x80119684u, hle_fn_8011A1A0);
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    LFS(0, R(2) - 23528);
    ctx->f[1].d = frsp(ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    NV_R(29, ctx->cr);
    R(4) = R(30);
    NV_R(29, rotl32(R(29), 3) & 0x1u);
    R(3) = sp + 140;
    BL(0x801196ACu, hle_fn_8011A100);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    LFS(29, R(31) + 68);
    if (!(CR_BIT(ctx, 2))) {
        LFS(3, sp + 148);
        R(3) = R(30) + 1532;
        LFS(2, sp + 144);
        LFS(1, sp + 140);
        STFS(sp + 128, 1);
        STFS(sp + 132, 2);
        STFS(sp + 136, 3);
        BL(0x801196D8u, PSMTXTrans_801C0BD0);
        LFS(1, R(30) + 1180);
        R(3) = sp + 1352;
        LFS(0, R(30) + 1176);
        ctx->f[2].u = ctx->f[1].u ^ 0x8000000000000000ull;
        LFS(3, R(2) - 23580);
        ctx->f[1].u = ctx->f[0].u ^ 0x8000000000000000ull;
        BL(0x801196F4u, PSMTXTrans_801C0BD0);
        R(3) = R(30) + 1532;
        R(4) = sp + 1352;
        R(5) = R(3);
        BL(0x80119704u, PSMTXConcat_801C0540);
        LFS(2, R(30) + 224);
        R(3) = sp + 1304;
        LFS(1, R(30) + 220);
        LFS(3, R(2) - 23584);
        BL(0x80119718u, PSMTXScale_801C0C60);
        R(3) = R(30) + 1532;
        R(4) = sp + 1304;
        R(5) = R(3);
        BL(0x80119728u, PSMTXConcat_801C0540);
        R(3) = R(30);
        BL(0x80119730u, hle_fn_80116B10);
        ctx->f[2].u = ctx->f[1].u ^ 0x8000000000000000ull;
        LFS(1, R(2) - 23580);
        R(3) = sp + 1256;
        ctx->f[3].u = ctx->f[1].u;
        BL(0x80119744u, PSMTXTrans_801C0BD0);
        R(3) = R(30) + 1532;
        R(4) = sp + 1256;
        R(5) = R(3);
        BL(0x80119754u, PSMTXConcat_801C0540);
        R(3) = R(30);
        BL(0x8011975Cu, hle_fn_80116BB0);
        if (CMPS(R(3), 1) == 0) {
            LFS(1, R(2) - 23580);
            ctx->f[2].u = ctx->f[29].u;
            R(3) = sp + 1208;
            ctx->f[3].u = ctx->f[1].u;
            BL(0x80119778u, PSMTXTrans_801C0BD0);
            R(3) = R(30) + 1532;
            R(4) = sp + 1208;
            R(5) = R(3);
            BL(0x80119788u, PSMTXConcat_801C0540);
        }
        LFS(0, sp + 148);
        R(3) = sp + 1160;
        LFS(1, sp + 144);
        ctx->f[2].u = ctx->f[0].u ^ 0x8000000000000000ull;
        LFS(0, sp + 140);
        ctx->f[4].u = ctx->f[1].u ^ 0x8000000000000000ull;
        ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
        STFS(sp + 124, 2);
        ctx->f[3].d = frsp(ctx->f[2].d);
        ctx->f[2].d = frsp(ctx->f[4].d);
        STFS(sp + 116, 0);
        ctx->f[1].d = frsp(ctx->f[0].d);
        STFS(sp + 120, 4);
        STFS(sp + 104, 1);
        STFS(sp + 108, 2);
        STFS(sp + 112, 3);
        BL(0x801197CCu, PSMTXTrans_801C0BD0);
        R(3) = R(30) + 1532;
        R(4) = sp + 1160;
        R(5) = R(3);
        BL(0x801197DCu, PSMTXConcat_801C0540);
        LFS(3, sp + 148);
        R(3) = sp + 1112;
        LFS(2, sp + 144);
        LFS(1, R(2) - 23580);
        BL(0x801197F0u, PSMTXTrans_801C0BD0);
        R(3) = R(30) + 1532;
        R(4) = sp + 1112;
        R(5) = R(3);
        BL(0x80119800u, PSMTXConcat_801C0540);
        ctx->f[1].u = ctx->f[31].u;
        LFS(3, R(2) - 23580);
        ctx->f[2].u = ctx->f[30].u;
        R(3) = sp + 1064;
        BL(0x80119814u, PSMTXTrans_801C0BD0);
        R(3) = R(30) + 1532;
        R(4) = sp + 1064;
        R(5) = R(3);
        BL(0x80119824u, PSMTXConcat_801C0540);
    } else {
        LFS(1, sp + 140);
        LFS(0, R(30) + 1516);
        LFS(3, R(2) - 23580);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
        STFS(sp + 148, 3);
        LFS(2, R(2) - 23568);
        STFS(sp + 140, 1);
        LFS(0, sp + 144);
        LFS(4, R(31) + 68);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[4].d);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d - ctx->f[2].d);
        STFS(sp + 144, 2);
        R(0) = gm_u32(R(30) + 1520);
        if (CMPS(R(0), 0) != 0) {
            STFS(sp + 92, 1);
            R(3) = R(30) + 1532;
            STFS(sp + 96, 2);
            STFS(sp + 100, 3);
            BL(0x80119878u, PSMTXTrans_801C0BD0);
            R(3) = R(30);
            BL(0x80119880u, hle_fn_80116B10);
            ctx->f[2].u = ctx->f[1].u ^ 0x8000000000000000ull;
            LFS(1, R(2) - 23580);
            R(3) = sp + 1016;
            ctx->f[3].u = ctx->f[1].u;
            BL(0x80119894u, PSMTXTrans_801C0BD0);
            R(3) = R(30) + 1532;
            R(4) = sp + 1016;
            R(5) = R(3);
            BL(0x801198A4u, PSMTXConcat_801C0540);
            R(3) = R(30);
            BL(0x801198ACu, hle_fn_80116BB0);
            if (CMPS(R(3), 1) == 0) {
                LFS(1, R(2) - 23580);
                ctx->f[2].u = ctx->f[29].u;
                R(3) = sp + 968;
                ctx->f[3].u = ctx->f[1].u;
                BL(0x801198C8u, PSMTXTrans_801C0BD0);
                R(3) = R(30) + 1532;
                R(4) = sp + 968;
                R(5) = R(3);
                BL(0x801198D8u, PSMTXConcat_801C0540);
            }
            LFS(1, R(30) + 1180);
            R(3) = sp + 920;
            LFS(0, R(30) + 1176);
            ctx->f[2].u = ctx->f[1].u ^ 0x8000000000000000ull;
            LFS(3, R(2) - 23580);
            ctx->f[1].u = ctx->f[0].u ^ 0x8000000000000000ull;
            BL(0x801198F4u, PSMTXTrans_801C0BD0);
            R(3) = R(30) + 1532;
            R(4) = sp + 920;
            R(5) = R(3);
            BL(0x80119904u, PSMTXConcat_801C0540);
            R(3) = R(30);
            BL(0x8011990Cu, hle_fn_80116B10);
            ctx->f[2].u = ctx->f[1].u;
            LFS(1, R(2) - 23580);
            R(3) = sp + 872;
            ctx->f[3].u = ctx->f[1].u;
            BL(0x80119920u, PSMTXTrans_801C0BD0);
            R(3) = R(30) + 1532;
            R(4) = sp + 872;
            R(5) = R(3);
            BL(0x80119930u, PSMTXConcat_801C0540);
            LFS(2, R(30) + 224);
            R(3) = sp + 824;
            LFS(1, R(30) + 220);
            LFS(3, R(2) - 23584);
            BL(0x80119944u, PSMTXScale_801C0C60);
            R(3) = R(30) + 1532;
            R(4) = sp + 824;
            R(5) = R(3);
            BL(0x80119954u, PSMTXConcat_801C0540);
            R(3) = R(30);
            BL(0x8011995Cu, hle_fn_80116B10);
            ctx->f[2].u = ctx->f[1].u ^ 0x8000000000000000ull;
            LFS(1, R(2) - 23580);
            R(3) = sp + 776;
            ctx->f[3].u = ctx->f[1].u;
            BL(0x80119970u, PSMTXTrans_801C0BD0);
            R(3) = R(30) + 1532;
            R(4) = sp + 776;
            R(5) = R(3);
            BL(0x80119980u, PSMTXConcat_801C0540);
            LFS(0, sp + 148);
            R(3) = sp + 728;
            LFS(1, sp + 144);
            ctx->f[2].u = ctx->f[0].u ^ 0x8000000000000000ull;
            LFS(0, sp + 140);
            ctx->f[4].u = ctx->f[1].u ^ 0x8000000000000000ull;
            ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
            STFS(sp + 88, 2);
            ctx->f[3].d = frsp(ctx->f[2].d);
            ctx->f[2].d = frsp(ctx->f[4].d);
            STFS(sp + 80, 0);
            ctx->f[1].d = frsp(ctx->f[0].d);
            STFS(sp + 84, 4);
            STFS(sp + 68, 1);
            STFS(sp + 72, 2);
            STFS(sp + 76, 3);
            BL(0x801199C4u, PSMTXTrans_801C0BD0);
            R(3) = R(30) + 1532;
            R(4) = sp + 728;
            R(5) = R(3);
            BL(0x801199D4u, PSMTXConcat_801C0540);
            LFS(3, sp + 148);
            R(3) = sp + 680;
            LFS(2, sp + 144);
            LFS(1, sp + 140);
            STFS(sp + 56, 1);
            STFS(sp + 60, 2);
            STFS(sp + 64, 3);
            BL(0x801199F4u, PSMTXTrans_801C0BD0);
            R(3) = R(30) + 1532;
            R(4) = sp + 680;
            R(5) = R(3);
            BL(0x80119A04u, PSMTXConcat_801C0540);
            ctx->f[1].u = ctx->f[31].u;
            LFS(3, R(2) - 23580);
            ctx->f[2].u = ctx->f[30].u;
            R(3) = sp + 632;
            BL(0x80119A18u, PSMTXTrans_801C0BD0);
            R(3) = R(30) + 1532;
            R(4) = sp + 632;
            R(5) = R(3);
            BL(0x80119A28u, PSMTXConcat_801C0540);
        } else {
            STFS(sp + 44, 1);
            R(3) = R(30) + 1532;
            STFS(sp + 48, 2);
            STFS(sp + 52, 3);
            BL(0x80119A40u, PSMTXTrans_801C0BD0);
            R(3) = R(30);
            BL(0x80119A48u, hle_fn_80116B10);
            ctx->f[2].u = ctx->f[1].u ^ 0x8000000000000000ull;
            LFS(1, R(2) - 23580);
            R(3) = sp + 584;
            ctx->f[3].u = ctx->f[1].u;
            BL(0x80119A5Cu, PSMTXTrans_801C0BD0);
            R(3) = R(30) + 1532;
            R(4) = sp + 584;
            R(5) = R(3);
            BL(0x80119A6Cu, PSMTXConcat_801C0540);
            R(3) = R(30);
            BL(0x80119A74u, hle_fn_80116BB0);
            if (CMPS(R(3), 1) == 0) {
                LFS(1, R(2) - 23580);
                ctx->f[2].u = ctx->f[29].u;
                R(3) = sp + 536;
                ctx->f[3].u = ctx->f[1].u;
                BL(0x80119A90u, PSMTXTrans_801C0BD0);
                R(3) = R(30) + 1532;
                R(4) = sp + 536;
                R(5) = R(3);
                BL(0x80119AA0u, PSMTXConcat_801C0540);
            }
            LFS(1, R(30) + 1180);
            R(3) = sp + 488;
            LFS(0, R(30) + 1176);
            ctx->f[2].u = ctx->f[1].u ^ 0x8000000000000000ull;
            LFS(3, R(2) - 23580);
            ctx->f[1].u = ctx->f[0].u ^ 0x8000000000000000ull;
            BL(0x80119ABCu, PSMTXTrans_801C0BD0);
            R(3) = R(30) + 1532;
            R(4) = sp + 488;
            R(5) = R(3);
            BL(0x80119ACCu, PSMTXConcat_801C0540);
            LFS(2, R(2) - 23580);
            ctx->f[1].u = ctx->f[31].u;
            R(3) = sp + 440;
            ctx->f[3].u = ctx->f[2].u;
            BL(0x80119AE0u, PSMTXTrans_801C0BD0);
            R(3) = R(30) + 1532;
            R(4) = sp + 440;
            R(5) = R(3);
            BL(0x80119AF0u, PSMTXConcat_801C0540);
            R(3) = R(30);
            BL(0x80119AF8u, hle_fn_80116B10);
            ctx->f[2].u = ctx->f[1].u;
            LFS(1, R(2) - 23580);
            R(3) = sp + 392;
            ctx->f[3].u = ctx->f[1].u;
            BL(0x80119B0Cu, PSMTXTrans_801C0BD0);
            R(3) = R(30) + 1532;
            R(4) = sp + 392;
            R(5) = R(3);
            BL(0x80119B1Cu, PSMTXConcat_801C0540);
            LFS(2, R(30) + 224);
            R(3) = sp + 344;
            LFS(1, R(30) + 220);
            LFS(3, R(2) - 23584);
            BL(0x80119B30u, PSMTXScale_801C0C60);
            R(3) = R(30) + 1532;
            R(4) = sp + 344;
            R(5) = R(3);
            BL(0x80119B40u, PSMTXConcat_801C0540);
            R(3) = R(30);
            BL(0x80119B48u, hle_fn_80116B10);
            ctx->f[2].u = ctx->f[1].u ^ 0x8000000000000000ull;
            LFS(1, R(2) - 23580);
            R(3) = sp + 296;
            ctx->f[3].u = ctx->f[1].u;
            BL(0x80119B5Cu, PSMTXTrans_801C0BD0);
            R(3) = R(30) + 1532;
            R(4) = sp + 296;
            R(5) = R(3);
            BL(0x80119B6Cu, PSMTXConcat_801C0540);
            LFS(0, sp + 148);
            R(3) = sp + 248;
            LFS(1, sp + 144);
            ctx->f[2].u = ctx->f[0].u ^ 0x8000000000000000ull;
            LFS(0, sp + 140);
            ctx->f[4].u = ctx->f[1].u ^ 0x8000000000000000ull;
            ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
            STFS(sp + 40, 2);
            ctx->f[3].d = frsp(ctx->f[2].d);
            ctx->f[2].d = frsp(ctx->f[4].d);
            STFS(sp + 32, 0);
            ctx->f[1].d = frsp(ctx->f[0].d);
            STFS(sp + 36, 4);
            STFS(sp + 20, 1);
            STFS(sp + 24, 2);
            STFS(sp + 28, 3);
            BL(0x80119BB0u, PSMTXTrans_801C0BD0);
            R(3) = R(30) + 1532;
            R(4) = sp + 248;
            R(5) = R(3);
            BL(0x80119BC0u, PSMTXConcat_801C0540);
            LFS(3, sp + 148);
            R(3) = sp + 200;
            LFS(2, sp + 144);
            LFS(1, sp + 140);
            STFS(sp + 8, 1);
            STFS(sp + 12, 2);
            STFS(sp + 16, 3);
            BL(0x80119BE0u, PSMTXTrans_801C0BD0);
            R(3) = R(30) + 1532;
            R(4) = sp + 200;
            R(5) = R(3);
            BL(0x80119BF0u, PSMTXConcat_801C0540);
            LFS(1, R(2) - 23580);
            ctx->f[2].u = ctx->f[30].u;
            R(3) = sp + 152;
            ctx->f[3].u = ctx->f[1].u;
            BL(0x80119C04u, PSMTXTrans_801C0BD0);
            R(3) = R(30) + 1532;
            R(4) = sp + 152;
            R(5) = R(3);
            BL(0x80119C14u, PSMTXConcat_801C0540);
        }
    }
}

/* 0x80119C50: (by use) */
static void fb_80119c50(GM_CTX) {
    I2_FN(0x80119C50u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 272;
    R(4) = gm_u32(R(3) + 964);
    R(6) = 0;
    NV_R(19, R(3));
    R(0) = 0;
    gm_set_u8(R(4) + 20, R(6));
    R(4) = gm_u32(R(3) + 968);
    gm_set_u8(R(4) + 20, R(6));
    R(4) = gm_u32(R(3) + 972);
    gm_set_u8(R(4) + 20, R(6));
    R(4) = gm_u32(R(3) + 976);
    gm_set_u8(R(4) + 20, R(6));
    R(4) = gm_u32(R(3) + 980);
    gm_set_u8(R(4) + 20, R(6));
    R(4) = gm_u32(R(3) + 984);
    gm_set_u8(R(4) + 20, R(6));
    R(4) = gm_u32(R(3) + 988);
    gm_set_u8(R(4) + 20, R(6));
    R(4) = gm_u32(R(3) + 992);
    gm_set_u8(R(4) + 20, R(6));
    R(4) = gm_u32(R(3) + 996);
    gm_set_u8(R(4) + 20, R(6));
    R(4) = gm_u32(R(3) + 1000);
    gm_set_u8(R(4) + 20, R(6));
    R(4) = gm_u32(R(3) + 1004);
    gm_set_u8(R(4) + 20, R(6));
    R(4) = gm_u32(R(3) + 1008);
    gm_set_u8(R(4) + 20, R(6));
    R(4) = gm_u32(R(3) + 1012);
    gm_set_u8(R(4) + 20, R(6));
    R(4) = gm_u32(R(3) + 1016);
    gm_set_u8(R(4) + 20, R(6));
    R(4) = gm_u32(R(3) + 1020);
    gm_set_u8(R(4) + 20, R(6));
    R(4) = gm_u32(R(3) + 1024);
    gm_set_u8(R(4) + 20, R(6));
    R(4) = gm_u32(R(3) + 1028);
    gm_set_u8(R(4) + 20, R(6));
    R(4) = gm_u32(R(3) + 1032);
    gm_set_u8(R(4) + 20, R(6));
    R(4) = gm_u32(R(3) + 1036);
    gm_set_u8(R(4) + 20, R(6));
    R(4) = gm_u32(R(3) + 1040);
    gm_set_u8(R(4) + 20, R(6));
    R(4) = gm_u32(R(3) + 1044);
    gm_set_u8(R(4) + 20, R(6));
    R(4) = gm_u32(R(3) + 1048);
    gm_set_u8(R(4) + 20, R(6));
    R(4) = gm_u32(R(3) + 1052);
    gm_set_u8(R(4) + 20, R(6));
    R(4) = gm_u32(R(3) + 1056);
    gm_set_u8(R(4) + 20, R(6));
    R(4) = gm_u32(R(3) + 1060);
    gm_set_u8(R(4) + 20, R(6));
    R(4) = gm_u32(R(3) + 1064);
    gm_set_u8(R(4) + 20, R(6));
    R(4) = gm_u32(R(3) + 1068);
    gm_set_u8(R(4) + 20, R(6));
    R(4) = gm_u32(R(3) + 1072);
    if (CMPS(R(4), 0) != 0) {
        gm_set_u8(R(4) + 20, R(0));
    }
    R(4) = gm_u32(R(13) - 22656);
    R(0) = 0;
    LFS(1, R(2) - 23580);
    NV_R(27, (sp + 32));
    LFS(2, R(4) + 56);
    NV_R(23, 0);
    STFS(sp + 80, 2);
    NV_R(31, 1);
    LFS(29, R(2) - 23568);
    NV_R(30, 0x43300000u);
    LFS(0, R(4) + 68);
    LFS(3, R(4) + 60);
    gm_set_u32(sp + 32, R(0));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d - ctx->f[0].d);
    { uint32_t ea_ = R(2) - 23560; ctx->f[31].u = ld64(base, ea_); }
    STFS(sp + 88, 1);
    LFS(30, R(2) - 23468);
    STFS(sp + 84, 0);
    LFS(0, R(4) + 64);
    gm_set_u32(sp + 36, R(0));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
    gm_set_u32(sp + 40, R(0));
    STFS(sp + 68, 0);
    LFS(0, R(4) + 60);
    STFS(sp + 72, 0);
    STFS(sp + 76, 1);
    NV_R(25, gm_u32(R(3) + 952));
    for (;;) {
        NV_R(22, 0);
        for (;;) {
            NV_R(21, gm_u32(R(25) + 12));
            if (CMPS(R(21), 9) != 0) {
                R(3) = (uint32_t)((int32_t)R(21) * 36);
                R(0) = gm_u32(R(19) + 1076);
                NV_R(24, 0);
                cr_cmp_s(ctx, 0, (int32_t)R(21), (int32_t)R(0));
                NV_R(28, R(19) + R(3));
                NV_R(26, gm_u32(R(28) + 964));
                if (CR_BIT(ctx, 2) && (R(0) = R(22) & 0xFFFFu, CMPU(R(0), 0x1u) == 0)) {
                    NV_R(26, gm_u32(R(19) + 1072));
                }
                LFS(0, R(19) + 1532);
                R(3) = R(22) & 0xFFFFu;
                STFS(sp + 144, 0);
                R(0) = R(23) & 0xFFFFu;
                LFS(4, R(13) - 21384);
                NV_R(29, R(19) + R(21));
                LFS(0, R(19) + 1536);
                NV_R(20, 0);
                STFS(sp + 148, 0);
                LFS(2, R(13) - 21376);
                LFS(3, R(19) + 1540);
                STFS(sp + 152, 3);
                LFS(5, R(19) + 1544);
                STFS(sp + 156, 5);
                ctx->f[1].d = frsp(ctx->f[5].d);
                LFS(3, R(19) + 1548);
                STFS(sp + 160, 3);
                LFS(3, R(19) + 1552);
                STFS(sp + 164, 3);
                LFS(0, R(19) + 1556);
                STFS(sp + 168, 0);
                LFS(0, R(19) + 1560);
                STFS(sp + 172, 0);
                ctx->f[0].d = frsp(ctx->f[0].d);
                LFS(3, R(19) + 1564);
                STFS(sp + 176, 3);
                LFS(5, R(19) + 1568);
                STFS(sp + 180, 5);
                LFS(3, R(19) + 1572);
                STFS(sp + 184, 3);
                LFS(3, R(19) + 1576);
                STFS(sp + 188, 3);
                R(4) = gm_u16(R(19) + 1528);
                gm_set_u32(sp + 192, R(30));
                R(3) = R(3) - R(4);
                LFS(3, R(19) + 220);
                R(3) = R(3) ^ 0x80000000u;
                gm_set_u32(sp + 196, R(3));
                { uint32_t ea_ = sp + 192; ctx->f[5].u = ld64(base, ea_); }
                gm_set_u32(sp + 200, R(30));
                ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[5].d - ctx->f[31].d);
                ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[4].d * ctx->f[5].d);
                ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d * ctx->f[4].d);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[3].d);
                STFS(sp + 156, 1);
                R(3) = gm_u16(R(19) + 1530);
                LFS(1, R(19) + 224);
                R(0) = R(0) - R(3);
                R(0) = R(0) ^ 0x80000000u;
                gm_set_u32(sp + 204, R(0));
                { uint32_t ea_ = sp + 200; ctx->f[3].u = ld64(base, ea_); }
                ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d - ctx->f[31].d);
                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[3].d);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[2].d);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
                STFS(sp + 172, 0);
                for (;;) {
                    R(0) = gm_u8(R(29) + 1512);
                    { uint32_t s_ = R(20) & 63; R(3) = s_ > 31 ? 0 : R(31) << s_; }
                    R(0) = R(3) &R(0);
                    if (CMPS(R(0), 0) != 0) {
                        R(4) = R(19);
                        R(5) = R(20);
                        R(3) = sp + 20;
                        BL(0x80119F20u, hle_fn_801189E0);
                        LFS(1, sp + 156);
                        R(4) = R(19);
                        LFS(0, sp + 20);
                        R(5) = R(20);
                        R(3) = sp + 8;
                        ctx->f[28].d = ctx->ps1[28] = frsp(ctx->f[1].d + ctx->f[0].d);
                        BL(0x80119F3Cu, hle_fn_801189E0);
                        LFS(2, sp + 172);
                        LFS(0, sp + 12);
                        LFS(4, R(19) + 220);
                        LFS(1, R(13) - 21380);
                        ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[2].d + ctx->f[0].d);
                        LFS(0, R(13) - 21372);
                        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[4].d * ctx->f[1].d);
                        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[4].d * ctx->f[0].d);
                        ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[28].d - ctx->f[1].d);
                        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[5].d - ctx->f[0].d);
                        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[28].d + ctx->f[1].d);
                        STFS(sp + 56, 3);
                        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[5].d + ctx->f[0].d);
                        STFS(sp + 60, 2);
                        STFS(sp + 44, 1);
                        STFS(sp + 48, 0);
                        R(0) = gm_u32(R(26) + 4);
                        if (CMPS(R(0), 0) != 0) {
                            LFS(0, R(13) - 21384);
                            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[4].d * ctx->f[0].d);
                            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d - ctx->f[0].d);
                            STFS(sp + 56, 0);
                        }
                        R(0) = gm_u8(R(26) + 16);
                        if (CMPS(R(0), 0) != 0) {
                            LFS(2, R(19) + 220);
                            LFS(1, R(13) - 21384);
                            LFS(0, sp + 56);
                            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
                            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[29].d * ctx->f[1].d);
                            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[1].d);
                            STFS(sp + 56, 0);
                        }
                        LFS(1, R(2) - 23472);
                        R(3) = sp + 56;
                        R(4) = sp + 44;
                        R(5) = sp + 80;
                        R(6) = sp + 68;
                        BL(0x80119FD8u, hle_checkRectangleOverlap__8dGameComFP7mVec3_cP7mVec3_cP7mVec3_cP7mVec3_cf);
                        if (CMPS(R(3), 0) != 0) {
                            NV_R(24, 1);
                            break;
                        }
                    }
                    NV_R(20, (R(20) + 1));
                    if (CMPS(R(20), 6) < 0) {
                        GM_LOOP();
                        continue;
                    }
                    break;
                }
                if (CMPS(R(24), 0) != 0) {
                    R(3) = gm_u32(R(19) + 1072);
                    if (CMPU(R(26), R(3)) == 0) {
                        gm_set_u8(R(3) + 20, R(31));
                    } else {
                        R(5) = rotl32(R(21), 2) & 0xFFFFFFFCu;
                        R(4) = gm_u32(R(27) + R(5));
                        if (CMPS(R(4), 9) < 0) {
                            R(3) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                            R(0) = R(4) + 1;
                            R(4) = R(28) + R(3);
                            gm_set_u32(R(27) + R(5), R(0));
                            R(3) = gm_u32(R(4) + 964);
                            gm_set_u8(R(3) + 20, R(31));
                            NV_R(26, gm_u32(R(4) + 964));
                        } else {
                            NV_R(24, 0);
                        }
                    }
                }
                if (CMPS(R(24), 0) != 0) {
                    LFS(0, R(25) + 8);
                    ctx->f[1].u = ctx->f[30].u;
                    ctx->f[2].u = ctx->f[30].u;
                    STFS(sp + 188, 0);
                    LFS(3, R(2) - 23584);
                    R(3) = sp + 96;
                    BL(0x8011A068u, PSMTXScale_801C0C60);
                    R(3) = sp + 144;
                    R(4) = sp + 96;
                    R(5) = R(3);
                    BL(0x8011A078u, PSMTXConcat_801C0540);
                    R(3) = gm_u32(R(26) + 0);
                    R(4) = sp + 144;
                    BL(0x8011A084u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
                    LFS(1, R(13) - 25472);
                    LFS(0, R(13) - 25464);
                    R(3) = gm_u32(R(26) + 0);
                    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[0].d);
                    ctx->f[2].u = ctx->f[1].u;
                    ctx->f[3].u = ctx->f[1].u;
                    BL(0x8011A0A0u, hle_setScale__Q23m3d5mdl_cFfff);
                    R(3) = gm_u32(R(26) + 0);
                    R(4) = 0;
                    BL(0x8011A0ACu, hle_calcWorld__Q23m3d5mdl_cFb);
                }
            }
            NV_R(22, (R(22) + 1));
            NV_R(25, (R(25) + 16));
            if (CMPU(R(22), 0x42u) < 0) {
                GM_LOOP();
                continue;
            }
            break;
        }
        NV_R(23, (R(23) + 1));
        if (CMPU(R(23), 0x22u) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(11) = sp + 272;
}

/* 0x8011A100: (by use) */
static void fb_8011a100(GM_CTX) {
    I2_FN(0x8011A100u);
    NV_R(30, R(3));
    R(3) = R(4);
    NV_R(31, gm_u32(R(13) - 22656));
    BL(0x8011A124u, hle_fn_8011A1A0);
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    LFS(0, R(2) - 23528);
    ctx->f[1].d = frsp(ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    R(0) = rotl32(R(0), 3) & 0x1u;
    if (CMPS(R(0), 0) != 0) {
        LFS(0, R(31) + 56);
        STFS(R(30) + 0, 0);
        LFS(0, R(2) - 23580);
        LFS(1, R(31) + 68);
        LFS(2, R(31) + 60);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
        STFS(R(30) + 8, 0);
        STFS(R(30) + 4, 1);
    } else {
        R(3) = 0;
        BL(0x8011A170u, hle_fn_80101950);
        LFS(0, R(3) + 888);
        STFS(R(30) + 0, 0);
        LFS(0, R(3) + 892);
        STFS(R(30) + 4, 0);
        LFS(0, R(3) + 896);
        STFS(R(30) + 8, 0);
    }
}

/* 0x8011A1A0: (by use) */
static void fb_8011a1a0(GM_CTX) {
    I2_FN(0x8011A1A0u);
    BL(0x8011A1B0u, hle_fn_80118D80);
    R(0) = gm_u16(R(3) + 18);
    if (CMPU(R(0), 0x4u) >= 0) {
        R(0) = 0;
    }
    R(3) = 0x802F0000u;
    R(0) = rotl32(R(0), 2) & 0x3FFFCu;
    R(3) = R(3) + 19448;
    LFS(1, R(3) + R(0));
}

/* 0x8011A1E0: (by use) */
static void fb_8011a1e0(GM_CTX) {
    I2_FN(0x8011A1E0u);
    gptr sp = gm_frame_sp;
    R(4) = sp + 12;
    R(5) = sp + 8;
    NV_R(31, R(3));
    BL(0x8011A200u, hle_fn_80117A10);
    R(0) = gm_u32(R(31) + 1248);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) != 0) {
            if (CMPS(R(0), 3) != 0) {
                if (CMPS(R(0), 4) != 0) {
                    if (CMPS(R(0), 5) != 0) {
                        if (CMPS(R(0), 6) != 0) {
                            if (CMPS(R(0), 7) == 0) {
                                R(4) = gm_u32(sp + 12);
                                R(3) = R(31);
                                R(5) = gm_u32(sp + 8);
                                BL(0x8011A2C8u, hle_fn_801177B0);
                            }
                        } else {
                            R(4) = gm_u32(sp + 12);
                            R(3) = R(31);
                            R(5) = gm_u32(sp + 8);
                            BL(0x8011A2B4u, hle_fn_801175D0);
                        }
                    } else {
                        R(4) = gm_u32(sp + 12);
                        R(3) = R(31);
                        R(5) = gm_u32(sp + 8);
                        BL(0x8011A2A0u, hle_fn_80117410);
                    }
                } else {
                    R(4) = gm_u32(sp + 12);
                    R(3) = R(31);
                    R(5) = gm_u32(sp + 8);
                    BL(0x8011A28Cu, hle_fn_80117260);
                }
            } else {
                R(4) = gm_u32(sp + 12);
                R(3) = R(31);
                R(5) = gm_u32(sp + 8);
                BL(0x8011A278u, hle_fn_801170B0);
            }
        } else {
            R(4) = gm_u32(sp + 12);
            R(3) = R(31);
            R(5) = gm_u32(sp + 8);
            BL(0x8011A264u, hle_fn_80116EF0);
        }
    } else {
        R(4) = gm_u32(sp + 12);
        R(3) = R(31);
        R(5) = gm_u32(sp + 8);
        BL(0x8011A250u, hle_fn_80116D20);
    }
}

/* 0x8011A2E0: daFarBg_c::dtor (vtable 0x80323B40 + 0x48) */
static void fb_dtor(GM_CTX) {
    I2_FN(0x8011A2E0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!(CR_BIT(ctx, 2))) {
        NV_R(31, 0x80010000u);
        R(5) = 12;
        R(4) = R(31) - 1040;
        R(6) = 6;
        R(3) = R(3) + 1176;
        BL(0x8011A320u, __destroy_arr_802DCA98);
        R(3) = R(29) + 1080;
        R(4) = R(31) - 1040;
        R(5) = 12;
        R(6) = 6;
        BL(0x8011A334u, __destroy_arr_802DCA98);
        R(3) = R(29) + 924;
        R(4) = (uint32_t)-1;
        BL(0x8011A340u, hle___dt__16dHeapAllocator_cFv);
        R(3) = R(29);
        R(4) = 0;
        BL(0x8011A34Cu, hle___dt__13dStageActor_cFv);
        if (CMPS(R(30), 0) > 0) {
            R(3) = R(29);
            BL(0x8011A35Cu, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(29);
}

/* 0x8011A380: (by use) */
static void fb_8011a380(GM_CTX) {
    I2_FN(0x8011A380u);
    R(3) = 0x80370000u;
    R(4) = 0x80110000u;
    R(5) = 0x80120000u;
    LFS(1, R(2) - 23464);
    R(3) = R(3) + 21568;
    LFS(3, R(13) - 25472);
    R(4) = R(4) + 23184;
    LFS(0, R(2) - 23552);
    R(5) = R(5) - 23536;
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[3].d);
    LFS(2, R(2) - 23568);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[3].d);
    R(6) = 128;
    STFS(R(13) + -21384, 1);
    R(7) = 2;
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[2].d);
    STFS(R(13) + -21376, 0);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[2].d);
    STFS(R(13) + -21380, 1);
    STFS(R(13) + -21372, 0);
    BL(0x8011A3E0u, __construct_array_802DC9A0);
    R(4) = 0x80120000u;
    R(5) = 0x80370000u;
    R(4) = R(4) - 23472;
    R(3) = 0;
    R(5) = R(5) + 21552;
    BL(0x8011A3F8u, __register_global_object_802DC780);
}

/* 0x8011B500: daIce_c build (profile ICE_ACTOR, 411): new daIce_c */
static void ic_build(GM_CTX) {
    I2_FN(0x8011B500u);
    gptr sp = gm_frame_sp;
    R(3) = 3696;
    BL(0x8011B51Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        BL(0x8011B52Cu, hle___ct__13dActorState_cFv);
        R(4) = 0x80320000u;
        R(3) = R(31) + 976;
        R(4) = R(4) + 16344;
        gm_set_u32(R(31) + 96, R(4));
        BL(0x8011B540u, hle___ct__16dHeapAllocator_cFv);
        NV_R(29, 0);
        gm_set_u32(R(31) + 1004, R(29));
        R(3) = R(31) + 1008;
        BL(0x8011B550u, hle___ct__Q23m3d5mdl_cFv);
        gm_set_u32(R(31) + 1072, R(29));
        R(3) = 0x80330000u;
        R(3) = R(3) - 27176;
        gm_set_u32(R(31) + 1076, R(3));
        R(3) = R(31) + 1088;
        gm_set_u32(R(31) + 1080, R(29));
        gm_set_u32(R(31) + 1084, R(29));
        BL(0x8011B570u, hle___ct__12mAllocator_cFv);
        R(3) = 0x80330000u;
        R(3) = R(3) - 27272;
        gm_set_u32(R(31) + 1076, R(3));
        R(3) = R(31) + 1120;
        gm_set_u32(R(31) + 1116, R(29));
        BL(0x8011B588u, hle___ct__9dBg_ctr_cFv);
        gm_set_u32(R(31) + 1500, R(29));
        R(4) = 0x80320000u;
        NV_R(28, (R(31) + 1592));
        LFS(0, R(2) - 23400);
        gm_set_u32(R(31) + 1544, R(29));
        R(4) = R(4) + 16688;
        R(3) = R(28);
        gm_set_u32(R(31) + 1548, R(29));
        gm_set_u32(R(31) + 1568, R(29));
        STFS(R(31) + 1580, 0);
        STFS(R(31) + 1584, 0);
        STFS(R(31) + 1588, 0);
        gm_set_u32(R(31) + 1576, R(4));
        BL(0x8011B5C0u, hle___ct__Q23EGG6EffectFv);
        NV_R(30, 0x80310000u);
        R(4) = 0x80320000u;
        NV_R(30, (R(30) - 30080));
        gm_set_u32(R(28) + 0, R(30));
        LFS(0, R(2) - 23400);
        NV_R(28, (R(31) + 1884));
        STFS(R(31) + 1872, 0);
        R(4) = R(4) + 16672;
        R(3) = R(28);
        STFS(R(31) + 1876, 0);
        STFS(R(31) + 1880, 0);
        gm_set_u32(R(31) + 1868, R(4));
        BL(0x8011B5F4u, hle___ct__Q23EGG6EffectFv);
        R(3) = 0x80330000u;
        R(4) = 0x80320000u;
        R(3) = R(3) - 26280;
        gm_set_u32(R(28) + 0, R(3));
        NV_R(27, (R(31) + 2196));
        LFS(0, R(2) - 23400);
        gm_set_u32(R(28) + 276, R(29));
        R(4) = R(4) + 16656;
        R(3) = R(27);
        gm_set_u32(R(28) + 280, R(29));
        gm_set_u8(R(28) + 284, R(29));
        gm_set_u8(R(28) + 285, R(29));
        gm_set_u32(R(28) + 288, R(29));
        gm_set_u32(R(28) + 292, R(29));
        STFS(R(31) + 2184, 0);
        STFS(R(31) + 2188, 0);
        STFS(R(31) + 2192, 0);
        gm_set_u32(R(31) + 2180, R(4));
        BL(0x8011B640u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(27) + 0, R(30));
        R(4) = 0x80320000u;
        LFS(0, R(2) - 23400);
        NV_R(27, (R(31) + 2488));
        STFS(R(31) + 2476, 0);
        R(4) = R(4) + 16640;
        R(3) = R(27);
        STFS(R(31) + 2480, 0);
        STFS(R(31) + 2484, 0);
        gm_set_u32(R(31) + 2472, R(4));
        BL(0x8011B66Cu, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(27) + 0, R(30));
        R(4) = 0x80320000u;
        LFS(0, R(2) - 23400);
        NV_R(27, (R(31) + 2780));
        STFS(R(31) + 2768, 0);
        R(4) = R(4) + 16624;
        R(3) = R(27);
        STFS(R(31) + 2772, 0);
        STFS(R(31) + 2776, 0);
        gm_set_u32(R(31) + 2764, R(4));
        BL(0x8011B698u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(27) + 0, R(30));
        R(4) = 0x80320000u;
        LFS(0, R(2) - 23400);
        NV_R(27, (R(31) + 3072));
        STFS(R(31) + 3060, 0);
        R(4) = R(4) + 16608;
        R(3) = R(27);
        STFS(R(31) + 3064, 0);
        STFS(R(31) + 3068, 0);
        gm_set_u32(R(31) + 3056, R(4));
        BL(0x8011B6C4u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(27) + 0, R(30));
        R(4) = 0x80320000u;
        LFS(0, R(2) - 23400);
        NV_R(27, (R(31) + 3364));
        STFS(R(31) + 3352, 0);
        R(4) = R(4) + 16592;
        R(3) = R(27);
        STFS(R(31) + 3356, 0);
        STFS(R(31) + 3360, 0);
        gm_set_u32(R(31) + 3348, R(4));
        BL(0x8011B6F0u, hle___ct__Q23EGG6EffectFv);
        gm_set_u32(R(27) + 0, R(30));
        R(9) = 0x80320000u;
        LFS(0, R(2) - 23400);
        R(9) = R(9) + 16576;
        STFS(R(31) + 3644, 0);
        R(8) = R(31) + 1576;
        R(7) = R(31) + 1868;
        R(6) = R(31) + 2180;
        STFS(R(31) + 3648, 0);
        R(5) = R(31) + 2472;
        R(4) = R(31) + 2764;
        R(3) = R(31) + 3056;
        STFS(R(31) + 3652, 0);
        R(0) = R(31) + 3348;
        R(10) = R(31) + 3640;
        gm_set_u32(R(31) + 3640, R(9));
        gm_set_u32(R(31) + 3688, R(31));
        gm_set_u32(R(31) + 3656, R(8));
        gm_set_u32(R(31) + 3660, R(7));
        gm_set_u32(R(31) + 3664, R(6));
        gm_set_u32(R(31) + 3668, R(5));
        gm_set_u32(R(31) + 3672, R(4));
        gm_set_u32(R(31) + 3676, R(3));
        gm_set_u32(R(31) + 3680, R(0));
        gm_set_u32(R(31) + 3684, R(10));
    }
    R(11) = sp + 32;
    R(3) = R(31);
}

/* 0x8011B770: daIce_c::create (vtable 0x80323FD8 + 0x8) */
static void ic_create(GM_CTX) {
    I2_FN(0x8011B770u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80370000u);
    NV_R(31, (R(31) + 21920));
    NV_R(30, R(3));
    BL(0x8011B794u, hle_fn_8011B9F0);
    R(3) = gm_u32(R(30) + 4);
    LFS(3, R(2) - 23400);
    R(0) = rotl32(R(3), 24) & 0x1u;
    CR0(ctx, R(0));
    LFS(2, R(30) + 172);
    LFS(1, R(30) + 176);
    R(0) = rotl32(R(3), 8) & 0xFu;
    LFS(0, R(30) + 180);
    STFS(R(30) + 220, 3);
    STFS(R(30) + 224, 3);
    STFS(R(30) + 228, 3);
    STFS(R(30) + 1424, 2);
    STFS(R(30) + 1428, 1);
    STFS(R(30) + 1432, 0);
    gm_set_u32(R(30) + 1556, R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + 1544);
        R(0) = R(0) | 0x1u;
        gm_set_u32(R(30) + 1544, R(0));
    }
    R(0) = gm_u32(R(30) + 4);
    R(0) = rotl32(R(0), 20) & 0x1u;
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(R(30) + 1544);
        R(0) = R(0) | 0x2u;
        gm_set_u32(R(30) + 1544, R(0));
    }
    LFS(0, R(2) - 23396);
    R(3) = R(30) + 1076;
    STFS(R(30) + 248, 0);
    R(4) = 0;
    R(5) = 0;
    BL(0x8011B80Cu, hle_setEntryByte34__Q23m3d11anmTexSrt_cFUci);
    LFS(1, R(2) - 23400);
    R(3) = R(30) + 1008;
    R(4) = R(30) + 1076;
    BL(0x8011B81Cu, hle_bindAnim__Q23m3d5mdl_cFPQ23m3d6banm_cf);
    R(3) = R(30);
    BL(0x8011B824u, hle_GetObjectParent);
    LFS(2, R(3) + 180);
    R(0) = R(3) + 1156;
    LFS(0, R(30) + 180);
    LFS(3, R(3) + 176);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[2].d - ctx->f[0].d);
    LFS(1, R(3) + 172);
    LFS(2, R(30) + 176);
    R(3) = R(30);
    LFS(0, R(30) + 172);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d - ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    STFS(sp + 16, 4);
    STFS(sp + 12, 2);
    STFS(sp + 8, 0);
    STFS(R(30) + 1412, 0);
    STFS(R(30) + 1416, 2);
    STFS(R(30) + 1420, 4);
    gm_set_u32(R(30) + 1564, R(0));
    BL(0x8011B870u, hle_fn_8011BE70);
    R(0) = gm_u32(R(30) + 1556);
    R(4) = 2;
    LFS(1, R(30) + 172);
    R(3) = 0;
    cr_cmp_u(ctx, 0, R(0), 0x8u);
    gm_set_u32(R(30) + 1536, R(4));
    gm_set_u32(R(30) + 1516, R(3));
    STFS(R(30) + 1552, 1);
    if (!(CR_BIT(ctx, 1))) {
        R(3) = 0x80320000u;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(3) + 16204;
        R(3) = gm_u32(R(3) + R(0));
        ctx->ctr = R(3);
        switch (ctx->ctr) {
        case 0x8011B8ACu:
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(4) = R(31) + 88;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8011B8C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            break;
        case 0x8011B8C8u:
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(4) = R(31) + 152;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8011B8E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            break;
        case 0x8011B8E4u:
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(4) = R(31) + 728;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8011B8FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            break;
        case 0x8011B900u:
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(4) = R(31) + 792;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8011B918u; ppc_call_indirect(ctx, base, ctx->ctr); }
            break;
        case 0x8011B91Cu:
            R(0) = 1;
            gm_set_u32(R(30) + 1516, R(0));
            LFS(2, R(30) + 176);
            R(4) = 0;
            R(3) = gm_u8(R(30) + 911);
            BL(0x8011B934u, hle_checkWater__5dBc_cFffUcPf);
            R(0) = R(3) - 3;
            if (CMPU(R(0), 0x1u) <= 0) {
                R(3) = R(30);
                BL(0x8011B948u, hle_fn_8011F430);
                LFS(0, R(2) - 23392);
                R(3) = R(30) + 916;
                STFS(R(30) + 236, 0);
                R(4) = R(31) + 984;
                R(12) = gm_u32(R(30) + 916);
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x8011B968u; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                R(12) = gm_u32(R(30) + 916);
                R(3) = R(30) + 916;
                R(4) = R(31) + 280;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x8011B984u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            break;
        case 0x8011B988u:
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(4) = R(31) + 216;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8011B9A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            break;
        case 0x8011B9A4u:
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(4) = R(31) + 856;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8011B9BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            break;
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;
        }
    } else {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(4) = R(31) + 856;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x8011B9BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    LFS(2, R(30) + 172);
    R(3) = 1;
    LFS(1, R(30) + 176);
    LFS(0, R(30) + 180);
    STFS(R(30) + 1448, 2);
    STFS(R(30) + 1452, 1);
    STFS(R(30) + 1456, 0);
}

/* 0x8011B9F0: (by use) */
static void ic_8011b9f0(GM_CTX) {
    I2_FN(0x8011B9F0u);
    gptr sp = gm_frame_sp;
    R(4) = 0x80370000u;
    R(6) = 0;
    R(7) = 32;
    NV_R(30, 0x80320000u);
    NV_R(30, (R(30) + 16192));
    NV_R(28, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(3) = R(3) + 976;
    R(5) = gm_u32(R(4) + 31816);
    R(4) = (uint32_t)-1;
    NV_R(29, R(0) & 0xFu);
    BL(0x8011BA3Cu, hle_createFrmHeap__16dHeapAllocator_cFUlPQ23EGG4HeapPCcUl);
    R(3) = gm_u32(R(13) - 22088);
    R(5) = R(30) + 96;
    R(4) = R(13) - 25384;
    R(3) = R(3) + 4;
    BL(0x8011BA50u, hle__Z19RetrieveFileFromArcPvPcS0_);
    NV_R(29, rotl32(R(29), 2) & 0xFFFFFFFCu);
    R(4) = R(30) + 48;
    gm_set_u32(R(28) + 1004, R(3));
    R(3) = R(28) + 1004;
    R(4) = gm_u32(R(4) + R(29));
    BL(0x8011BA68u, hle_GetResMdl__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(sp + 16, R(3));
    NV_R(31, R(3));
    R(3) = R(28) + 1008;
    R(4) = sp + 16;
    R(5) = R(28) + 976;
    R(6) = 36;
    R(7) = 1;
    R(8) = 0;
    BL(0x8011BA8Cu, hle_setup__Q23m3d5mdl_cFQ34nw4r3g3d6ResMdlPvUiiPUi);
    R(3) = R(28) + 1008;
    BL(0x8011BA94u, hle_sub_80064BF0__Q23m3d5mdl_cFv);
    R(3) = R(28) + 1008;
    R(4) = 127;
    R(5) = 128;
    BL(0x8011BAA4u, hle_fn_8016A2A0);
    R(4) = R(30) + 72;
    R(3) = R(28) + 1004;
    R(4) = gm_u32(R(4) + R(29));
    BL(0x8011BAB4u, hle_GetResAnmTexSrt__Q34nw4r3g3d7ResFileCFPCc);
    gm_set_u32(R(28) + 1072, R(3));
    R(4) = sp + 12;
    R(5) = sp + 8;
    R(6) = R(28) + 976;
    gm_set_u32(sp + 8, R(3));
    R(3) = R(28) + 1076;
    R(7) = 0;
    R(8) = 1;
    gm_set_u32(sp + 12, R(31));
    BL(0x8011BADCu, hle_setup__Q23m3d11anmTexSrt_cFQ34nw4r3g3d6ResMdlQ34nw4r3g3d12ResAnmTexSrtP12mAllocator_cPUii);
    R(0) = gm_u32(R(28) + 1072);
    R(3) = R(28) + 1076;
    gm_set_u32(sp + 20, R(0));
    R(4) = R(28) + 1008;
    R(5) = sp + 20;
    R(6) = 0;
    R(7) = 0;
    BL(0x8011BAFCu, hle_bindEntry__Q23m3d11anmTexSrt_cFPQ23m3d5mdl_cQ34nw4r3g3d12ResAnmTexSrtii);
    R(3) = R(28) + 976;
    BL(0x8011BB04u, hle_adjustFrmHeap__16dHeapAllocator_cFv);
}

/* 0x8011BB30: daIce_c::(by use) virtual (vtable 0x80323FD8 + 0x24) */
static void ic_vf24(GM_CTX) {
    I2_FN(0x8011BB30u);
    NV_R(31, R(3));
    BL(0x8011BB48u, hle_beforeExecute__13dStageActor_cFv);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = R(31);
        BL(0x8011BB60u, hle_GetObjectParent);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31);
            BL(0x8011BB70u, hle_Delete__7fBase_cFv);
            R(3) = 0;
        } else {
            R(0) = gm_u32(R(31) + 1536);
            if (CMPS(R(0), 0) > 0) {
                { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
                CR0(ctx, R(0));
                gm_set_u32(R(31) + 1536, R(0));
                if (CR_BIT(ctx, 2)) {
                    LFS(2, R(2) - 23388);
                    R(0) = 0;
                    LFS(1, R(31) + 1464);
                    R(3) = R(31) + 1120;
                    LFS(0, R(31) + 1460);
                    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
                    R(4) = gm_u32(R(31) + 380);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d * ctx->f[0].d);
                    gm_set_u8(R(31) + 373, R(0));
                    R(0) = R(4) | 0x40000u;
                    STFS(R(31) + 364, 0);
                    STFS(R(31) + 368, 1);
                    gm_set_u32(R(31) + 380, R(0));
                    BL(0x8011BBC8u, hle_entry__9dBg_ctr_cFv);
                }
            }
            R(0) = gm_u32(R(31) + 1548);
            if (CMPS(R(0), 0) == 0 && (R(3) = R(31), BL(0x8011BBDCu, hle_fn_8011CEB0), CMPS(R(3), 0) != 0) && (R(3) = gm_u32(R(13) - 22136), R(0) = gm_u32(R(3) + 48), R(0) = R(0) & 0x6u, CMPS(R(0), 0) != 0)) {
                R(3) = R(31);
                BL(0x8011BBFCu, hle_fn_8011D050);
                R(3) = 0;
            } else {
                LFS(0, R(31) + 172);
                R(3) = 1;
                STFS(R(31) + 1552, 0);
            }
        }
    }
}

/* 0x8011BC30: daIce_c::execute (vtable 0x80323FD8 + 0x20) */
static void ic_execute(GM_CTX) {
    I2_FN(0x8011BC30u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x8011BC58u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(31) + 1076);
    R(3) = R(31) + 1076;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8011BC6Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = R(31) + 1568;
    BL(0x8011BC74u, hle_fn_800B8110);
    R(12) = gm_u32(R(31) + 916);
    R(3) = R(31) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x8011BC88u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = 0x80370000u;
    R(4) = R(4) + 23160;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8011BCA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31);
        BL(0x8011BCB8u, hle_fn_8011D6E0);
        R(3) = R(31) + 1120;
        BL(0x8011BCC0u, hle_calc__9dBg_ctr_cFv);
        R(3) = R(31);
        BL(0x8011BCC8u, hle_fn_8011F2E0);
        if (CMPS(R(3), 0) != 0) {
            LFS(3, R(2) - 23388);
            R(3) = R(31);
            LFS(1, R(31) + 1464);
            R(5) = sp + 8;
            LFS(0, R(31) + 1460);
            R(4) = 17;
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d * ctx->f[1].d);
            LFS(1, R(2) - 23384);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d * ctx->f[0].d);
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d + ctx->f[2].d);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
            STFS(sp + 20, 2);
            STFS(sp + 16, 0);
            STFS(sp + 8, 0);
            STFS(sp + 12, 2);
            BL(0x8011BD10u, hle_fn_800651C0);
        } else {
            R(0) = gm_u32(R(31) + 296);
            if (CMPS(R(0), 0) >= 0) {
                R(3) = R(31);
                R(4) = 17;
                R(5) = (uint32_t)-1;
                BL(0x8011BD30u, hle_fn_80065480);
            }
        }
    }
    LFS(2, R(31) + 172);
    R(0) = 0;
    LFS(1, R(31) + 176);
    R(3) = 1;
    LFS(0, R(31) + 180);
    STFS(R(31) + 1448, 2);
    STFS(R(31) + 1452, 1);
    STFS(R(31) + 1456, 0);
    gm_set_u8(R(31) + 842, R(0));
}

/* 0x8011BD70: daIce_c::draw (vtable 0x80323FD8 + 0x2C) */
static void ic_draw(GM_CTX) {
    I2_FN(0x8011BD70u);
    { uint32_t ea_ = R(3) + 1008; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8011BD8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x8011BDA0: daIce_c::(by use) virtual (vtable 0x80323FD8 + 0x38) */
static void ic_vf38(GM_CTX) {
    I2_FN(0x8011BDA0u);
    NV_R(31, 0);
    NV_R(29, R(3));
    for (;;) {
        R(3) = R(31);
        BL(0x8011BDC8u, hle_getPlayer__9daPyMng_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (!CR_BIT(ctx, 2) && (R(3) = gm_u32(R(3) + 10872), BL(0x8011BDDCu, hle_search__7fBase_cFUi), CMPU(R(3), R(29)) == 0)) {
            R(3) = R(30);
            R(4) = R(29);
            BL(0x8011BDF0u, hle_fn_8012E510);
        }
        NV_R(31, (R(31) + 1));
        if (CMPS(R(31), 4) < 0) {
            GM_LOOP();
            continue;
        }
        break;
    }
    R(0) = gm_u32(R(29) + 296);
    if (CMPS(R(0), 0) >= 0) {
        R(3) = R(29);
        R(4) = 17;
        R(5) = (uint32_t)-1;
        BL(0x8011BE18u, hle_fn_80065480);
    }
}

/* 0x8011BE40: daIce_c::doDelete (vtable 0x80323FD8 + 0x14) */
static void ic_doDelete(GM_CTX) {
    I2_FN(0x8011BE40u);
    R(3) = R(3) + 1568;
    BL(0x8011BE54u, hle_fn_800B81B0);
    R(3) = 1;
}

/* 0x8011BE70: (by use) */
static void ic_8011be70(GM_CTX) {
    I2_FN(0x8011BE70u);
    gptr sp = gm_frame_sp;
    R(5) = 1;
    R(4) = sp + 20;
    NV_R(31, R(3));
    LFS(0, R(3) + 1444);
    LFS(1, R(3) + 1440);
    LFS(2, R(3) + 1436);
    STFS(sp + 28, 2);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 256);
    gm_set_u16(sp + 20, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 258);
    gm_set_u16(sp + 22, R(0));
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 260);
    R(3) = sp + 28;
    gm_set_u16(sp + 24, R(0));
    BL(0x8011BEC4u, hle_fn_80064AF0);
    LFS(3, sp + 36);
    R(3) = R(31) + 124;
    LFS(2, sp + 32);
    LFS(1, sp + 28);
    BL(0x8011BED8u, PSMTXTrans_801C0BD0);
    R(0) = gm_u16(sp + 22);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 16, R(0));
    R(4) = sp + 16;
    BL(0x8011BEECu, hle_applyRotationY__4mMtxFPs);
    R(0) = gm_u16(sp + 20);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 12, R(0));
    R(4) = sp + 12;
    BL(0x8011BF00u, hle_applyRotationX__4mMtxFPs);
    LFS(1, R(2) - 23380);
    R(3) = sp + 88;
    LFS(2, R(2) - 23388);
    LFS(0, R(31) + 1464);
    ctx->f[3].u = ctx->f[1].u;
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[0].d);
    BL(0x8011BF1Cu, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 124;
    R(4) = sp + 88;
    R(5) = R(3);
    BL(0x8011BF2Cu, PSMTXConcat_801C0540);
    R(0) = gm_u16(sp + 24);
    R(3) = R(31) + 124;
    gm_set_u16(sp + 8, R(0));
    R(4) = sp + 8;
    BL(0x8011BF40u, hle_applyRotationZ__4mMtxFPs);
    LFS(1, R(2) - 23380);
    R(3) = sp + 40;
    LFS(2, R(2) - 23376);
    LFS(0, R(31) + 1464);
    ctx->f[3].u = ctx->f[1].u;
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[0].d);
    BL(0x8011BF5Cu, PSMTXTrans_801C0BD0);
    R(3) = R(31) + 124;
    R(4) = sp + 40;
    R(5) = R(3);
    BL(0x8011BF6Cu, PSMTXConcat_801C0540);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 124;
    BL(0x8011BF78u, hle_setDrawMatrix__Q23m3d5mdl_cFPA3_A4_Cf);
    R(3) = R(31) + 1008;
    R(4) = R(31) + 220;
    BL(0x8011BF84u, hle_setScale__Q23m3d5mdl_cFP7Point3d);
    R(3) = R(31) + 1008;
    R(4) = 0;
    BL(0x8011BF90u, hle_calcWorld__Q23m3d5mdl_cFb);
}

/* 0x8011BFB0: daIce_c::(by use) virtual (vtable 0x80323FD8 + 0x68) */
static void ic_vf68(GM_CTX) {
    I2_FN(0x8011BFB0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2) && (R(0) = gm_u32(R(4) + 208), R(0) = R(0) & 0x800u, CMPS(R(0), 0) != 0) && (R(3) = gm_u32(R(4) + 0), R(4) = 0, BL(0x8011BFE4u, hle_fn_80065FC0), CMPS(R(3), 0) != 0)) {
        R(0) = 0;
        gm_set_u8(R(31) + 842, R(0));
        R(3) = 0;
    } else {
        R(3) = 1;
    }
}

/* 0x8011C020: daIce_c::(by use) virtual (vtable 0x80323FD8 + 0xE0) */
static void ic_vfE0(GM_CTX) {
    R(4) = gm_u32(R(3) + 584);
    if (CMPS(R(4), 0) != 0) {
        hle_fn_8011BFB0(ctx, base);
    } else {
        R(3) = 1;
    }
}

/* 0x8011C040: (by use) */
static void ic_8011c040(GM_CTX) {
    I2_FN(0x8011C040u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(5));
    NV_R(30, R(3));
    BL(0x8011C060u, hle_fn_8011C100);
    R(3) = R(30);
    BL(0x8011C068u, hle_fn_8011C190);
    R(3) = R(30);
    BL(0x8011C070u, hle_fn_8011C2B0);
    R(3) = R(30);
    BL(0x8011C078u, hle_fn_8011C310);
    LFS(0, R(31) + 0);
    R(3) = R(30);
    STFS(sp + 8, 0);
    R(4) = sp + 8;
    LFS(0, R(31) + 4);
    STFS(sp + 12, 0);
    LFS(0, R(31) + 8);
    STFS(sp + 16, 0);
    LFS(0, R(31) + 12);
    STFS(sp + 20, 0);
    LFS(0, R(31) + 16);
    STFS(sp + 24, 0);
    LFS(0, R(31) + 20);
    STFS(sp + 28, 0);
    LFS(0, R(31) + 24);
    STFS(sp + 32, 0);
    LFS(0, R(31) + 28);
    STFS(sp + 36, 0);
    BL(0x8011C0C4u, hle_fn_8011C630);
    R(3) = R(30) + 1568;
    R(4) = 0;
    BL(0x8011C0D0u, hle_fn_800B8250);
    R(3) = R(30) + 1568;
    R(4) = 1;
    BL(0x8011C0DCu, hle_fn_800B8250);
}

/* 0x8011C100: (by use) */
static void ic_8011c100(GM_CTX) {
    GM_FN(0x8011C100u); GM_NV_KEEP;
    gptr sp = gm_frame_sp;
    R(5) = 0x80370000u;
    LFS(7, R(4) + 0);
    R(5) = R(5) + 21920;
    R(0) = gm_u32(R(3) + 4);
    LFS(6, R(4) + 4);
    R(0) = R(0) & 0xFu;
    LFS(5, R(4) + 8);
    R(0) = (uint32_t)((int32_t)R(0) * 12);
    STFS(R(3) + 220, 7);
    LFS(1, R(2) - 23388);
    STFS(R(3) + 224, 6);
    R(4) = R(5) + R(0);
    LFS(0, R(2) - 23380);
    STFS(R(3) + 228, 5);
    LFS(3, R(4) + 4);
    LFS(4, R(5) + R(0));
    LFS(2, R(4) + 8);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[6].d * ctx->f[3].d);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[7].d * ctx->f[4].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[5].d * ctx->f[2].d);
    STFS(sp + 12, 3);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[3].d);
    STFS(sp + 8, 4);
    STFS(sp + 16, 2);
    STFS(R(3) + 1460, 4);
    STFS(R(3) + 1464, 3);
    STFS(R(3) + 1468, 2);
    STFS(R(3) + 208, 0);
    STFS(R(3) + 212, 1);
    STFS(R(3) + 216, 0);
}

/* 0x8011C190: (by use) */
static void ic_8011c190(GM_CTX) {
    I2_FN(0x8011C190u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x8011C1B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = 0x80370000u;
    R(4) = R(4) + 22776;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8011C1D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    if (CMPS(R(0), 0) != 0) {
        LFS(0, R(2) - 23380);
        R(3) = R(31);
        STFS(sp + 12, 0);
        R(4) = sp + 12;
        BL(0x8011C1F4u, hle_fn_8011CA90);
        if (CMPS(R(3), 0) != 0) {
            LFS(1, R(2) - 23400);
            LFS(0, sp + 12);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
            STFS(R(31) + 176, 0);
        }
        LFS(1, R(2) - 23372);
        LFS(0, R(31) + 176);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
        STFS(R(31) + 188, 0);
    } else {
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x8011C234u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = 0x80370000u;
        R(4) = R(4) + 22712;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x8011C24Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        if (CMPS(R(0), 0) != 0) {
            LFS(0, R(2) - 23380);
            R(3) = R(31);
            STFS(sp + 8, 0);
            R(4) = sp + 8;
            BL(0x8011C270u, hle_fn_8011CA90);
            if (CMPS(R(3), 0) != 0) {
                LFS(1, R(2) - 23400);
                LFS(0, sp + 8);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
                STFS(R(31) + 176, 0);
            }
            LFS(1, R(2) - 23372);
            LFS(0, R(31) + 176);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
            STFS(R(31) + 188, 0);
        }
    }
}

/* 0x8011C2B0: (by use) */
static void ic_8011c2b0(GM_CTX) {
    LFS(2, R(3) + 1460);
    LFS(1, R(3) + 1464);
    LFS(0, R(2) - 23368);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
    if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
        R(0) = 0;
        gm_set_u32(R(3) + 1560, R(0));
    } else {
        LFS(0, R(2) - 23364);
        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
            R(0) = 1;
            gm_set_u32(R(3) + 1560, R(0));
        } else {
            LFS(0, R(2) - 23360);
            if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
                R(0) = 2;
                gm_set_u32(R(3) + 1560, R(0));
            } else {
                R(0) = 3;
                gm_set_u32(R(3) + 1560, R(0));
            }
        }
    }
}

/* 0x8011C310: (by use) */
static void ic_8011c310(GM_CTX) {
    I2_FN(0x8011C310u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    NV_R(29, 0x80370000u);
    NV_R(29, (R(29) + 21920));
    BL(0x8011C348u, hle_GetObjectParent);
    R(0) = gm_u8(R(3) + 911);
    NV_R(31, R(3));
    gm_set_u8(R(30) + 911, R(0));
    R(3) = R(30);
    BL(0x8011C35Cu, hle_fn_8011D450);
    R(12) = gm_u32(R(30) + 916);
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x8011C370u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = R(29) + 856;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8011C384u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(30) + 1396);
        R(0) = R(0) | 0x40000000u;
        gm_set_u32(R(30) + 1396, R(0));
    }
    R(4) = gm_u32(R(2) - 23352);
    R(3) = R(30) + 916;
    R(0) = gm_u32(R(2) - 23348);
    gm_set_u32(sp + 8, R(4));
    gm_set_u32(sp + 12, R(0));
    R(12) = gm_u32(R(30) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x8011C3C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = R(29) + 856;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8011C3D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x8011C3FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(29) + 728;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x8011C410u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        if (CMPS(R(0), 0) == 0) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x8011C434u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = R(29) + 792;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x8011C448u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            if (CMPS(R(0), 0) != 0) {
                R(3) = R(30) + 492;
                R(4) = sp + 8;
                BL(0x8011C464u, hle_checkWall__5dBc_cFPf);
                R(3) = R(30) + 492;
                R(4) = sp + 12;
                BL(0x8011C470u, hle_checkWall__5dBc_cFPf);
            }
        } else {
            R(3) = R(30) + 492;
            R(4) = sp + 8;
            BL(0x8011C464u, hle_checkWall__5dBc_cFPf);
            R(3) = R(30) + 492;
            R(4) = sp + 12;
            BL(0x8011C470u, hle_checkWall__5dBc_cFPf);
        }
    } else {
        R(3) = R(30) + 492;
        R(4) = sp + 8;
        BL(0x8011C464u, hle_checkWall__5dBc_cFPf);
        R(3) = R(30) + 492;
        R(4) = sp + 12;
        BL(0x8011C470u, hle_checkWall__5dBc_cFPf);
    }
    R(5) = 0x802F0000u;
    R(4) = R(30);
    R(3) = R(30) + 328;
    R(5) = R(5) + 19632;
    BL(0x8011C484u, hle_ActivePhysics_InitWithStruct);
    LFS(2, R(2) - 23388);
    LFS(1, R(30) + 1464);
    R(0) = gm_u32(R(30) + 1536);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[2].d * ctx->f[1].d);
    LFS(0, R(30) + 1460);
    LFS(1, R(2) - 23400);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[0].d);
    LFS(0, R(2) - 23380);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d - ctx->f[1].d);
    STFS(R(30) + 356, 0);
    STFS(R(30) + 360, 3);
    STFS(R(30) + 364, 2);
    STFS(R(30) + 368, 1);
    gm_set_u32(R(30) + 336, R(31));
    if (CR_BIT(ctx, 1)) {
        R(0) = 9;
        gm_set_u8(R(30) + 373, R(0));
    }
    LFS(1, R(2) - 23380);
    R(5) = 0x80120000u;
    LFS(6, R(2) - 23388);
    R(6) = 0x80120000u;
    LFS(5, R(30) + 1460);
    ctx->f[2].u = ctx->f[1].u;
    LFS(0, R(30) + 1464);
    R(7) = 0x80120000u;
    ctx->f[3].u = ctx->f[1].u;
    R(4) = R(30);
    ctx->f[4].u = ctx->f[1].u;
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[6].d * ctx->f[5].d);
    R(3) = R(30) + 1120;
    ctx->f[30].d = ctx->ps1[30] = frsp(ctx->f[6].d * ctx->f[0].d);
    R(5) = R(5) - 7776;
    R(6) = R(6) - 8160;
    R(7) = R(7) - 7136;
    R(8) = 1;
    R(9) = 0;
    R(10) = 0;
    BL(0x8011C520u, hle_set__9dBg_ctr_cFP8dActor_cffffPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_c_vPFP8dActor_cP8dActor_cUc_vUcUcP7mVec3_c);
    LFS(1, R(2) - 23340);
    R(5) = 0x80120000u;
    R(0) = gm_u32(R(30) + 1516);
    R(4) = 0x80120000u;
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[31].d * ctx->f[1].d);
    LFS(2, R(2) - 23380);
    R(3) = 0x80120000u;
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(5) = R(5) - 6496;
    R(4) = R(4) - 6528;
    R(3) = R(3) - 6464;
    gm_set_u32(R(30) + 1196, R(5));
    gm_set_u32(R(30) + 1200, R(4));
    gm_set_u32(R(30) + 1204, R(3));
    STFS(R(30) + 1348, 2);
    STFS(R(30) + 1352, 2);
    STFS(R(30) + 1356, 0);
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(30) + 1464);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
        STFS(R(30) + 1360, 0);
    } else {
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[30].d * ctx->f[1].d);
        STFS(R(30) + 1360, 0);
    }
    R(3) = gm_u8(R(30) + 911);
    R(5) = 0;
    R(0) = 1;
    gm_set_u8(R(30) + 1342, R(3));
    R(3) = R(30) + 1120;
    R(4) = R(2) - 23344;
    gm_set_u32(R(30) + 1328, R(5));
    gm_set_u32(R(30) + 1324, R(0));
    BL(0x8011C5A4u, hle_setPtrToRotation__7PhysicsFPs);
    R(0) = gm_u32(R(30) + 1544);
    R(0) = R(0) & 0x1u;
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u32(R(30) + 1328);
        R(0) = R(0) | 0xD68u;
        gm_set_u32(R(30) + 1328, R(0));
    } else {
        R(0) = gm_u32(R(30) + 1328);
        R(0) = R(0) | 0xC08u;
        gm_set_u32(R(30) + 1328, R(0));
    }
    R(0) = gm_u32(R(31) + 1276);
    R(3) = 3;
    R(0) = R(0) & 0x4u;
    if (CMPS(R(0), 0) != 0) {
        R(3) = 0x80430000u;
        R(0) = gm_u8(R(31) + 913);
        R(3) = R(3) - 17640;
        R(3) = gm_u8(R(3) + R(0));
    }
    gm_set_u8(R(30) + 487, R(3));
    gm_set_u8(R(30) + 721, R(3));
    gm_set_u8(R(30) + 1341, R(3));
}

/* 0x8011C630: (by use) */
static void ic_8011c630(GM_CTX) {
    R(6) = 0x80360000u;
    LFS(1, R(4) + 0);
    LFS(0, R(6) - 29784);
    R(5) = 0;
    R(0) = 0;
    if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 2)) && (R(6) = R(6) - 29784, LFS(1, R(4) + 4), LFS(0, R(6) + 4), (cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 2))) && (LFS(1, R(4) + 8), LFS(0, R(6) + 8), (cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 2))) && (LFS(1, R(4) + 12), LFS(0, R(6) + 12), (cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 2))) && (LFS(1, R(4) + 16), LFS(0, R(6) + 16), (cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 2))) && (LFS(1, R(4) + 20), LFS(0, R(6) + 20), (cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 2))) && (LFS(1, R(4) + 24), LFS(0, R(6) + 24), (cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 2))) && (LFS(1, R(4) + 28), LFS(0, R(6) + 28), (cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 2)))) {
        R(0) = 1;
    }
    if (CMPS(R(0), 0) == 0) {
        R(5) = R(4);
    }
    R(0) = gm_u32(R(3) + 4);
    R(3) = R(3) + 1568;
    R(4) = R(0) & 0xFu;
    hle_fn_800B80E0(ctx, base);
}

/* 0x8011C6E0: (by use) */
static void ic_8011c6e0(GM_CTX) {
    I2_FN(0x8011C6E0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x8011C700u, hle_fn_8011C750);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
    } else {
        if (CMPS(R(31), 0) != 0 && (R(3) = R(30), BL(0x8011C720u, hle_fn_8011C8B0), CMPS(R(3), 0) != 0)) {
            R(3) = 1;
        } else {
            R(3) = 0;
        }
    }
}

/* 0x8011C750: (by use) */
static void ic_8011c750(GM_CTX) {
    I2_FN(0x8011C750u);
    LFS(2, R(2) - 23388);
    NV_R(31, 1);
    NV_R(29, 0);
    LFS(0, R(3) + 1460);
    LFS(1, R(3) + 172);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[0].d);
    LFS(28, R(3) + 176);
    LFS(0, R(3) + 1464);
    ctx->f[27].d = ctx->ps1[27] = frsp(ctx->f[1].d - ctx->f[2].d);
    ctx->f[26].d = ctx->ps1[26] = frsp(ctx->f[1].d + ctx->f[2].d);
    ctx->f[25].d = ctx->ps1[25] = frsp(ctx->f[28].d + ctx->f[0].d);
    for (;;) {
        R(3) = R(29);
        BL(0x8011C7D4u, hle_getCtrlPlayer__9daPyMng_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(0) = R(29) & 0xFFu;
            R(4) = gm_u8(R(13) - 23000);
            { uint32_t s_ = R(0) & 63; R(0) = s_ > 31 ? 0 : R(31) << s_; }
            R(0) = R(4) &R(0);
            if (CMPS(R(0), 0) != 0) {
                NV_R(30, (R(3) + 328));
                R(3) = R(30);
                BL(0x8011C7FCu, hle_fn_8008C550);
                ctx->f[29].u = ctx->f[1].u;
                R(3) = R(30);
                BL(0x8011C808u, hle_fn_8008C530);
                ctx->f[30].u = ctx->f[1].u;
                R(3) = R(30);
                BL(0x8011C814u, hle_fn_8008C550);
                ctx->f[31].u = ctx->f[1].u;
                R(3) = R(30);
                BL(0x8011C820u, hle_fn_8008C530);
                if ((cr_fcmp(ctx, 0, ctx->f[29].d, ctx->f[26].d), !CR_BIT(ctx, 1)) && (cr_fcmp(ctx, 0, ctx->f[30].d, ctx->f[27].d), !CR_BIT(ctx, 0)) && (cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[25].d), !CR_BIT(ctx, 1)) && (cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[28].d), !CR_BIT(ctx, 0))) {
                    R(3) = 1;
                    break;
                }
            }
        }
        NV_R(29, (R(29) + 1));
        if (CMPS(R(29), 4) >= 0) {
            R(3) = 0;
            break;
        } else {
            GM_LOOP();
            continue;
        }
    }
}

/* 0x8011C8B0: (by use) */
static void ic_8011c8b0(GM_CTX) {
    I2_FN(0x8011C8B0u);
    R(4) = 0x80430000u;
    R(4) = R(4) - 17640;
    LFS(31, R(2) - 23332);
    LFS(30, R(2) - 23388);
    LFS(29, R(2) - 23336);
    NV_R(29, R(3));
    LFS(1, R(3) + 176);
    LFS(0, R(3) + 1464);
    R(0) = gm_u8(R(3) + 913);
    ctx->f[27].d = ctx->ps1[27] = frsp(ctx->f[29].d + ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    NV_R(31, gm_u8(R(3) + 911));
    NV_R(30, gm_u8(R(4) + R(0)));
    ctx->f[28].d = ctx->ps1[28] = frsp(ctx->f[0].d - ctx->f[29].d);
    for (;;) {
        if ((cr_fcmp(ctx, 0, ctx->f[28].d, ctx->f[27].d), !CR_BIT(ctx, 1))) {
            LFS(2, R(2) - 23388);
            LFS(0, R(29) + 1460);
            LFS(1, R(2) - 23336);
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[0].d);
            LFS(0, R(29) + 172);
            LFS(31, R(2) - 23332);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[1].d);
            ctx->f[25].d = ctx->ps1[25] = frsp(ctx->f[0].d - ctx->f[1].d);
            ctx->f[26].d = ctx->ps1[26] = frsp(ctx->f[0].d + ctx->f[1].d);
            for (;;) {
                if ((cr_fcmp(ctx, 0, ctx->f[25].d, ctx->f[26].d), !CR_BIT(ctx, 0))) {
                    ctx->f[1].u = ctx->f[26].u;
                    R(3) = R(31);
                    ctx->f[2].u = ctx->f[27].u;
                    R(4) = R(30);
                    R(5) = 2073;
                    BL(0x8011CA34u, hle_checkBg__5dBc_cFffUcUcUl);
                    break;
                } else {
                    GM_LOOP();
                    ctx->f[1].u = ctx->f[25].u;
                    R(3) = R(31);
                    ctx->f[2].u = ctx->f[27].u;
                    R(4) = R(30);
                    R(5) = 2073;
                    BL(0x8011CA00u, hle_checkBg__5dBc_cFffUcUcUl);
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = 1;
                        break;
                    } else {
                        ctx->f[25].d = ctx->ps1[25] = frsp(ctx->f[25].d + ctx->f[31].d);
                        continue;
                    }
                }
            }
            break;
        } else {
            GM_LOOP();
            LFS(1, R(29) + 1460);
            LFS(0, R(29) + 172);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[30].d * ctx->f[1].d);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[29].d);
            ctx->f[26].d = ctx->ps1[26] = frsp(ctx->f[0].d - ctx->f[1].d);
            ctx->f[25].d = ctx->ps1[25] = frsp(ctx->f[0].d + ctx->f[1].d);
            for (;;) {
                if ((cr_fcmp(ctx, 0, ctx->f[26].d, ctx->f[25].d), !CR_BIT(ctx, 0))) {
                    break;
                } else {
                    GM_LOOP();
                    ctx->f[1].u = ctx->f[26].u;
                    R(3) = R(31);
                    ctx->f[2].u = ctx->f[28].u;
                    R(4) = R(30);
                    R(5) = 2073;
                    BL(0x8011C970u, hle_checkBg__5dBc_cFffUcUcUl);
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = 1;
                        return;
                    } else {
                        ctx->f[26].d = ctx->ps1[26] = frsp(ctx->f[26].d + ctx->f[31].d);
                        continue;
                    }
                }
            }
            ctx->f[1].u = ctx->f[25].u;
            R(3) = R(31);
            ctx->f[2].u = ctx->f[28].u;
            R(4) = R(30);
            R(5) = 2073;
            BL(0x8011C9A4u, hle_checkBg__5dBc_cFffUcUcUl);
            if (CMPS(R(3), 0) != 0) {
                R(3) = 1;
                break;
            } else {
                ctx->f[28].d = ctx->ps1[28] = frsp(ctx->f[28].d - ctx->f[31].d);
                continue;
            }
        }
    }
}

/* 0x8011CA90: (by use) */
static void ic_8011ca90(GM_CTX) {
    I2_FN(0x8011CA90u);
    gptr sp = gm_frame_sp;
    LFS(1, R(2) - 23388);
    LFS(3, R(2) - 23336);
    LFS(31, R(2) - 23372);
    LFS(30, R(2) - 23324);
    LFS(29, R(2) - 23380);
    NV_R(31, (sp + 40));
    NV_R(30, 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    LFS(0, R(3) + 1460);
    LFS(2, R(3) + 172);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[1].d * ctx->f[0].d);
    LFS(1, R(2) - 23328);
    LFS(0, R(3) + 176);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[4].d - ctx->f[3].d);
    ctx->f[27].d = ctx->ps1[27] = frsp(ctx->f[1].d + ctx->f[0].d);
    ctx->f[26].d = ctx->ps1[26] = frsp(ctx->f[2].d - ctx->f[3].d);
    ctx->f[28].d = ctx->ps1[28] = frsp(ctx->f[2].d + ctx->f[3].d);
    for (;;) {
        if ((cr_fcmp(ctx, 0, ctx->f[26].d, ctx->f[28].d), CR_BIT(ctx, 0))) {
            GM_LOOP();
            LFS(0, R(28) + 180);
            R(3) = sp + 28;
            STFS(sp + 36, 0);
            R(4) = sp + 12;
            R(6) = 1;
            R(7) = (uint32_t)-1;
            STFS(sp + 28, 26);
            STFS(sp + 32, 27);
            STFS(sp + 12, 29);
            R(5) = gm_u8(R(28) + 911);
            BL(0x8011CB54u, hle_checkGround__5dBc_cFPC7mVec3_cPfUcUcSc);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            STFS(R(31) + 0, 30);
            if (!(CR_BIT(ctx, 2))) {
                LFS(0, sp + 12);
                STFS(R(31) + 0, 0);
            }
            ctx->f[26].d = ctx->ps1[26] = frsp(ctx->f[26].d + ctx->f[31].d);
            NV_R(31, (R(31) + 4));
            NV_R(30, (R(30) + 1));
            continue;
        }
        break;
    }
    LFS(1, R(28) + 180);
    R(3) = sp + 16;
    LFS(0, R(2) - 23380);
    R(4) = sp + 8;
    STFS(sp + 16, 28);
    R(6) = 1;
    R(7) = (uint32_t)-1;
    STFS(sp + 20, 27);
    STFS(sp + 24, 1);
    STFS(sp + 8, 0);
    R(5) = gm_u8(R(28) + 911);
    BL(0x8011CBACu, hle_checkGround__5dBc_cFPC7mVec3_cPfUcUcSc);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    R(0) = rotl32(R(30), 2) & 0xFFFFFFFCu;
    R(3) = sp + 40;
    LFS(0, R(2) - 23324);
    STFS(R(3) + R(0), 0);
    if (!(CR_BIT(ctx, 2))) {
        LFS(0, sp + 8);
        STFS(R(3) + R(0), 0);
    }
    { uint32_t a_ = R(30); R(0) = a_ + 0x1u; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    R(3) = sp + 40;
    LFS(2, R(2) - 23324);
    ctx->ctr = R(0);
    if (CR_BIT(ctx, 1)) {
        for (;;) {
            LFS(0, R(3) + 0);
            if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[2].d), CR_BIT(ctx, 1)) && (cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[27].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2))), CR_BIT(ctx, 2))) {
                ctx->f[2].u = ctx->f[0].u;
            }
            R(3) = R(3) + 4;
            ctx->ctr--;
            if (ctx->ctr != 0) {
                GM_LOOP();
                continue;
            }
            break;
        }
    }
    LFS(1, R(28) + 176);
    R(3) = 0;
    LFS(0, R(2) - 23400);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    if ((cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
        STFS(R(29) + 0, 2);
        R(3) = 1;
    }
}

/* 0x8011CC80: daIce_c::finalUpdate (vtable 0x80323FD8 + 0x5C) */
static void ic_finalUpdate(GM_CTX) {
    I2_FN(0x8011CC80u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80370000u);
    NV_R(31, (R(31) + 21920));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1548);
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(3) + 916);
        LFS(0, R(3) + 180);
        R(12) = gm_u32(R(12) + 40);
        LFS(1, R(3) + 176);
        LFS(2, R(3) + 172);
        STFS(sp + 28, 2);
        STFS(sp + 32, 1);
        STFS(sp + 36, 0);
        ctx->ctr = R(12);
        R(3) = R(3) + 916;
        { ctx->lr = 0x8011CCD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(31) + 1048;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x8011CCECu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        if (CMPS(R(0), 0) != 0) {
            R(4) = R(30);
            R(3) = sp + 16;
            BL(0x8011CD08u, hle_fn_8011F1D0);
            LFS(2, sp + 16);
            LFS(1, sp + 20);
            LFS(0, sp + 24);
            STFS(sp + 28, 2);
            STFS(sp + 32, 1);
            STFS(sp + 36, 0);
            STFS(R(30) + 172, 2);
            STFS(R(30) + 176, 1);
            STFS(R(30) + 180, 0);
        } else {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x8011CD44u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = R(31) + 856;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x8011CD58u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            if (CMPS(R(0), 0) != 0 && (LFS(1, R(30) + 172), LFS(0, R(30) + 1448), (cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), !CR_BIT(ctx, 2)))) {
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d);
                LFS(0, R(2) - 23380);
                cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
                R(0) = ctx->cr;
                R(3) = gm_u32(R(2) - 23320);
                R(5) = gm_u32(R(2) - 23316);
                R(0) = rotl32(R(0), 3) & 0x4u;
                R(4) = sp + 8;
                gm_set_u32(sp + 8, R(3));
                R(3) = R(30) + 492;
                gm_set_u32(sp + 12, R(5));
                R(4) = R(4) + R(0);
                BL(0x8011CDACu, hle_checkWallEnm__5dBc_cFPf);
                if (CMPS(R(3), 0) != 0) {
                    LFS(3, R(30) + 172);
                    LFS(2, R(30) + 176);
                    LFS(1, R(30) + 180);
                    LFS(0, R(30) + 1448);
                    STFS(sp + 28, 3);
                    STFS(sp + 32, 2);
                    STFS(sp + 36, 1);
                    STFS(R(30) + 172, 0);
                    STFS(R(30) + 184, 0);
                    STFS(R(30) + 188, 2);
                    STFS(R(30) + 192, 1);
                }
            }
        }
        LFS(2, sp + 28);
        LFS(1, sp + 32);
        LFS(0, sp + 36);
        STFS(R(30) + 1436, 2);
        STFS(R(30) + 1440, 1);
        STFS(R(30) + 1444, 0);
        R(0) = gm_u8(R(13) - 22918);
        R(0) = R(0) & 0xFu;
        if (CMPS(R(0), 0) == 0 && (R(0) = gm_u32(R(30) + 1500), CMPS(R(0), 0) != 0)) {
            R(3) = R(30);
            BL(0x8011CE18u, hle_fn_8011D930);
        }
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x8011CE2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(31) + 152;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x8011CE40u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        if (CMPS(R(0), 0) == 0) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x8011CE64u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = R(31) + 1240;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x8011CE78u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            if (CMPS(R(0), 0) == 0) {
                R(3) = R(30);
                BL(0x8011CE90u, hle_fn_8011D8C0);
            }
        }
        R(3) = R(30);
        BL(0x8011CE98u, hle_fn_8011BE70);
    }
}

/* 0x8011CEB0: (by use) */
static void ic_8011ceb0(GM_CTX) {
    I2_FN(0x8011CEB0u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80370000u);
    NV_R(31, (R(31) + 21920));
    NV_R(30, R(3));
    BL(0x8011CED4u, hle_fn_8011DCE0);
    R(0) = gm_u32(R(3) + 4);
    if (CMPS(R(0), 3) < 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x8011CEFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(31) + 88;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x8011CF10u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        if (CMPS(R(0), 0) != 0) {
            R(3) = R(30);
            BL(0x8011CF28u, hle_GetObjectParent);
            R(0) = gm_u16(R(3) + 8);
            if (CMPU(R(0), 0x143u) == 0 || (LFS(1, R(30) + 176), R(3) = sp + 12, LFS(0, R(2) - 23400), R(4) = sp + 8, LFS(3, R(30) + 180), R(6) = 1, LFS(2, R(30) + 172), ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[0].d), LFS(0, R(2) - 23380), R(7) = (uint32_t)-1, STFS(sp + 12, 2), STFS(sp + 16, 1), STFS(sp + 20, 3), STFS(sp + 8, 0), R(5) = gm_u8(R(30) + 911), BL(0x8011CF7Cu, hle_checkGround__5dBc_cFPC7mVec3_cPfUcUcSc), CMPS(R(3), 0) != 0 && (LFS(1, sp + 16), LFS(0, R(2) - 23384), LFS(2, sp + 8), ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d), (cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d), CR_BIT(ctx, 1))))) {
                R(3) = 1;
                return;
            }
        }
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x8011CFB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = R(31) + 856;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x8011CFCCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        if (CMPS(R(0), 0) == 0) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x8011CFF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = R(31) + 216;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x8011D004u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            if (CMPS(R(0), 0) != 0) {
                R(3) = R(30) + 492;
                BL(0x8011D01Cu, hle_isFoot__5dBc_cFv);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = 1;
                    return;
                }
            }
            R(3) = 0;
            return;
        }
        R(3) = R(30) + 492;
        BL(0x8011D01Cu, hle_isFoot__5dBc_cFv);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 1;
        } else {
            R(3) = 0;
        }
    }
}

/* 0x8011D050: (by use) */
static void ic_8011d050(GM_CTX) {
    I2_FN(0x8011D050u);
    NV_R(30, R(3));
    BL(0x8011D06Cu, hle_GetObjectParent);
    R(0) = gm_u32(R(30) + 4);
    R(0) = rotl32(R(0), 12) & 0x1u;
    if (CMPS(R(0), 0) == 0) {
        R(3) = gm_u32(R(13) - 22384);
        R(5) = R(30) + 172;
        R(4) = gm_u32(R(3) + 340);
        BL(0x8011D088u, hle_breakdownSE__11dEnemyMng_cFiRC7mVec3_c);
        R(3) = gm_u32(R(13) - 22384);
        R(4) = 0;
        BL(0x8011D094u, hle_incQuakeComboCount__11dEnemyMng_cFi);
        R(3) = gm_u32(R(13) - 22384);
        NV_R(31, gm_u32(R(3) + 340));
        if (CMPS(R(31), 0) >= 0) {
            if (CMPS(R(31), 8) >= 0) {
                R(3) = gm_u32(R(13) - 22224);
                BL(0x8011D0B4u, hle_OneofManySoundPlayers);
            }
            R(3) = gm_u32(R(13) - 22064);
            R(4) = R(30);
            LFS(1, R(2) - 23380);
            R(5) = R(31);
            LFS(2, R(2) - 23312);
            BL(0x8011D0CCu, hle_UnKnownScoreSet__11dScoreMng_cFP8dActor_cUlff);
        }
    }
    R(3) = 2;
    BL(0x8011D0D4u, hle_rndInt__8dGameComFUl);
    R(4) = R(3);
    R(3) = R(30);
    R(5) = (uint32_t)-1;
    BL(0x8011D0E4u, hle_fn_8011EB00);
}

/* 0x8011D100: (by use) */
static void ic_8011d100(GM_CTX) {
    I2_FN(0x8011D100u);
    gptr sp = gm_frame_sp;
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(28, R(5));
    BL(0x8011D124u, hle_GetObjectParent);
    R(12) = gm_u32(R(28) + 96);
    NV_R(31, R(3));
    R(3) = R(28);
    NV_R(30, (uint32_t)-1);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x8011D140u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(29, gm_u8(R(3) + 0));
    NV_R(29, (uint32_t)(int8_t)R(29));
    if (CMPU(R(29), 0x3u) <= 0) {
        R(3) = gm_u32(R(28) + 308);
        R(0) = R(3) + 1;
        gm_set_u32(R(28) + 308, R(0));
        if (CMPS(R(0), 8) >= 0) {
            R(0) = 8;
            gm_set_u32(R(28) + 308, R(0));
        }
        NV_R(30, gm_u32(R(28) + 308));
    }
    if (CMPS(R(30), 0) >= 0) {
        R(4) = R(30);
        R(3) = R(31) + 1296;
        BL(0x8011D184u, hle_getComboScore__10dEnCombo_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 8);
        NV_R(30, R(3));
        if (!(CR_BIT(ctx, 0))) {
            R(3) = gm_u32(R(13) - 22224);
            BL(0x8011D198u, hle_OneofManySoundPlayers);
        }
        R(3) = gm_u32(R(13) - 22064);
        R(4) = R(26);
        LFS(1, R(2) - 25592);
        R(5) = R(30);
        LFS(2, R(2) - 25588);
        R(6) = R(29);
        BL(0x8011D1B4u, hle_ScoreSet__11dScoreMng_cFP8dActor_cUliff);
    }
    R(3) = R(26);
    R(4) = R(27);
    R(5) = (uint32_t)-1;
    BL(0x8011D1C4u, hle_fn_8011EB00);
    gm_set_u8(R(31) + 909, R(29));
    R(11) = sp + 32;
}

/* 0x8011D1E0: (by use) */
static void ic_8011d1e0(GM_CTX) {
    I2_FN(0x8011D1E0u);
    gptr sp = gm_frame_sp;
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(28, R(5));
    BL(0x8011D204u, hle_GetObjectParent);
    R(12) = gm_u32(R(28) + 96);
    NV_R(31, R(3));
    R(3) = R(28);
    NV_R(30, (uint32_t)-1);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x8011D220u; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(29, gm_u8(R(3) + 0));
    NV_R(29, (uint32_t)(int8_t)R(29));
    if (CMPU(R(29), 0x3u) <= 0) {
        R(3) = R(28);
        BL(0x8011D238u, hle_calcPlComboCnt__10dEnCombo_cFP8dActor_c);
        NV_R(30, R(3));
    }
    if (CMPS(R(30), 0) >= 0) {
        R(4) = R(30);
        R(3) = R(31) + 1296;
        BL(0x8011D250u, hle_getComboScore__10dEnCombo_cFi);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 8);
        NV_R(30, R(3));
        if (!(CR_BIT(ctx, 0))) {
            R(3) = gm_u32(R(13) - 22224);
            BL(0x8011D264u, hle_OneofManySoundPlayers);
        }
        R(3) = gm_u32(R(13) - 22064);
        R(4) = R(26);
        LFS(1, R(2) - 25592);
        R(5) = R(30);
        LFS(2, R(2) - 25588);
        R(6) = R(29);
        BL(0x8011D280u, hle_ScoreSet__11dScoreMng_cFP8dActor_cUliff);
    }
    R(3) = R(26);
    R(4) = R(27);
    R(5) = (uint32_t)-1;
    BL(0x8011D290u, hle_fn_8011EB00);
    gm_set_u8(R(31) + 909, R(29));
    R(11) = sp + 32;
}

/* 0x8011D2B0: (by use) */
static void ic_8011d2b0(GM_CTX) {
    I2_FN(0x8011D2B0u);
    gptr sp = gm_frame_sp;
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(28, R(5));
    BL(0x8011D2D4u, hle_GetObjectParent);
    NV_R(31, R(3));
    R(3) = R(28);
    BL(0x8011D2E0u, hle_calcPlFumiCnt__10dEnCombo_cFP8dActor_c);
    R(4) = R(3);
    R(3) = R(31) + 1296;
    BL(0x8011D2ECu, hle_getComboScore__10dEnCombo_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 8);
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 0))) {
        R(3) = gm_u32(R(13) - 22224);
        BL(0x8011D300u, hle_OneofManySoundPlayers);
    }
    R(12) = gm_u32(R(28) + 96);
    R(3) = R(28);
    NV_R(29, gm_u32(R(13) - 22064));
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x8011D318u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(3) = R(29);
    LFS(1, R(2) - 25592);
    R(4) = R(26);
    LFS(2, R(2) - 25588);
    R(5) = R(30);
    R(6) = (uint32_t)(int8_t)R(0);
    BL(0x8011D338u, hle_ScoreSet__11dScoreMng_cFP8dActor_cUliff);
    R(3) = R(26);
    R(4) = R(27);
    R(5) = (uint32_t)-1;
    BL(0x8011D348u, hle_fn_8011EB00);
    R(12) = gm_u32(R(28) + 96);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x8011D35Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(11) = sp + 32;
    gm_set_u8(R(31) + 909, R(0));
}

/* 0x8011D380: (by use) */
static void ic_8011d380(GM_CTX) {
    I2_FN(0x8011D380u);
    gptr sp = gm_frame_sp;
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(28, R(5));
    BL(0x8011D3A4u, hle_GetObjectParent);
    NV_R(31, R(3));
    R(3) = R(28);
    BL(0x8011D3B0u, hle_calcPlStarCnt__10dEnCombo_cFP8dActor_c);
    R(4) = R(3);
    R(3) = R(31) + 1296;
    BL(0x8011D3BCu, hle_getComboScore__10dEnCombo_cFi);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 8);
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 0))) {
        R(3) = gm_u32(R(13) - 22224);
        BL(0x8011D3D0u, hle_OneofManySoundPlayers);
    }
    R(12) = gm_u32(R(28) + 96);
    R(3) = R(28);
    NV_R(29, gm_u32(R(13) - 22064));
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x8011D3E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(3) = R(29);
    LFS(1, R(2) - 25592);
    R(4) = R(26);
    LFS(2, R(2) - 25588);
    R(5) = R(30);
    R(6) = (uint32_t)(int8_t)R(0);
    BL(0x8011D408u, hle_ScoreSet__11dScoreMng_cFP8dActor_cUliff);
    R(3) = R(26);
    R(4) = R(27);
    R(5) = (uint32_t)-1;
    BL(0x8011D418u, hle_fn_8011EB00);
    R(12) = gm_u32(R(28) + 96);
    R(3) = R(28);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x8011D42Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(11) = sp + 32;
    gm_set_u8(R(31) + 909, R(0));
}

/* 0x8011D450: (by use) */
static void ic_8011d450(GM_CTX) {
    I2_FN(0x8011D450u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(0) = rotl32(R(0), 16) & 0x3u;
    if (CMPU(R(0), 0x1u) == 0) {
        R(4) = R(31);
        R(5) = 0;
        R(6) = 0;
        R(7) = 0;
        R(3) = R(3) + 492;
        BL(0x8011D48Cu, hle_set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c);
        R(0) = 0;
        gm_set_u32(R(31) + 572, R(0));
    } else {
        LFS(6, R(2) - 23388);
        R(8) = 1;
        LFS(0, R(3) + 1460);
        R(0) = 16384;
        R(7) = 0;
        gm_set_u32(R(3) + 1376, R(7));
        ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[6].d * ctx->f[0].d);
        LFS(1, R(2) - 23304);
        LFS(2, R(3) + 1464);
        R(4) = R(31);
        LFS(0, R(2) - 23336);
        R(5) = R(3) + 1364;
        ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[5].d - ctx->f[1].d);
        LFS(4, R(2) - 23308);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[0].d);
        gm_set_u32(R(3) + 1364, R(8));
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[5].d - ctx->f[6].d);
        R(6) = R(3) + 1380;
        ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[4].d * ctx->f[3].d);
        gm_set_u32(R(3) + 1380, R(8));
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[4].d * ctx->f[2].d);
        R(7) = R(3) + 1396;
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[4].d * ctx->f[1].d);
        gm_set_u32(R(3) + 1396, R(8));
        ctx->f[3].u = fctiw_bits(ctx->f[3].d, 1);
        gm_set_u32(R(3) + 1400, R(0));
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[4].d * ctx->f[0].d);
        ctx->f[2].u = fctiw_bits(ctx->f[2].d, 1);
        { uint32_t ea_ = sp + 8; st64(base, ea_, ctx->f[3].u); }
        ctx->f[1].u = fctiw_bits(ctx->f[1].d, 1);
        ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
        { uint32_t ea_ = sp + 24; st64(base, ea_, ctx->f[3].u); }
        R(8) = gm_u32(sp + 12);
        { uint32_t ea_ = sp + 16; st64(base, ea_, ctx->f[3].u); }
        R(0) = gm_u32(sp + 28);
        NV_R(31, (uint32_t)-(int32_t)R(8));
        { uint32_t ea_ = sp + 32; st64(base, ea_, ctx->f[3].u); }
        R(12) = gm_u32(sp + 20);
        R(11) = (uint32_t)-(int32_t)R(0);
        { uint32_t ea_ = sp + 40; st64(base, ea_, ctx->f[2].u); }
        R(10) = gm_u32(sp + 36);
        { uint32_t ea_ = sp + 48; st64(base, ea_, ctx->f[1].u); }
        R(9) = gm_u32(sp + 44);
        { uint32_t ea_ = sp + 56; st64(base, ea_, ctx->f[0].u); }
        R(8) = gm_u32(sp + 52);
        R(0) = gm_u32(sp + 60);
        gm_set_u32(R(3) + 1368, R(31));
        gm_set_u32(R(3) + 1372, R(12));
        gm_set_u32(R(3) + 1384, R(11));
        gm_set_u32(R(3) + 1388, R(10));
        gm_set_u32(R(3) + 1392, R(9));
        gm_set_u32(R(3) + 1404, R(8));
        gm_set_u32(R(3) + 1408, R(0));
        R(3) = R(3) + 492;
        BL(0x8011D574u, hle_set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c);
    }
}

/* 0x8011D590: (by use) */
static void ic_8011d590(GM_CTX) {
    I2_FN(0x8011D590u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(0) = rotl32(R(0), 16) & 0x3u;
    if (CMPU(R(0), 0x1u) == 0) {
        R(4) = R(31);
        R(5) = 0;
        R(6) = 0;
        R(7) = 0;
        R(3) = R(3) + 492;
        BL(0x8011D5CCu, hle_set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c);
        R(0) = 0;
        gm_set_u32(R(31) + 572, R(0));
    } else {
        R(3) = gm_u8(R(3) + 909);
        R(3) = (uint32_t)(int8_t)R(3);
        BL(0x8011D5E4u, hle_getPlayer__9daPyMng_cFi);
        LFS(1, R(2) - 23388);
        R(9) = 1;
        LFS(7, R(31) + 1460);
        R(0) = 0;
        LFS(0, R(2) - 23296);
        R(6) = (uint32_t)-8192;
        ctx->f[6].d = ctx->ps1[6] = frsp(ctx->f[1].d * ctx->f[7].d);
        LFS(4, R(2) - 23372);
        R(5) = 8192;
        R(3) = 24576;
        LFS(2, R(2) - 23400);
        cr_fcmp(ctx, 0, ctx->f[7].d, ctx->f[0].d);
        LFS(3, R(31) + 1464);
        ctx->f[5].d = ctx->ps1[5] = frsp(ctx->f[6].d - ctx->f[4].d);
        LFS(1, R(2) - 23300);
        LFS(4, R(2) - 23308);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[3].d);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d - ctx->f[1].d);
        gm_set_u32(R(31) + 1376, R(0));
        ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[4].d * ctx->f[5].d);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[4].d * ctx->f[2].d);
        gm_set_u32(R(31) + 1364, R(9));
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[4].d * ctx->f[1].d);
        ctx->f[3].u = fctiw_bits(ctx->f[3].d, 1);
        gm_set_u32(R(31) + 1380, R(9));
        ctx->f[2].u = fctiw_bits(ctx->f[2].d, 1);
        ctx->f[1].u = fctiw_bits(ctx->f[1].d, 1);
        { uint32_t ea_ = sp + 8; st64(base, ea_, ctx->f[3].u); }
        { uint32_t ea_ = sp + 16; st64(base, ea_, ctx->f[3].u); }
        R(0) = gm_u32(sp + 12);
        { uint32_t ea_ = sp + 24; st64(base, ea_, ctx->f[2].u); }
        R(7) = gm_u32(sp + 20);
        R(8) = (uint32_t)-(int32_t)R(0);
        { uint32_t ea_ = sp + 32; st64(base, ea_, ctx->f[1].u); }
        R(4) = gm_u32(sp + 28);
        R(0) = gm_u32(sp + 36);
        gm_set_u32(R(31) + 1368, R(8));
        gm_set_u32(R(31) + 1372, R(7));
        gm_set_u32(R(31) + 1384, R(6));
        gm_set_u32(R(31) + 1388, R(5));
        gm_set_u32(R(31) + 1392, R(4));
        gm_set_u32(R(31) + 1396, R(9));
        gm_set_u32(R(31) + 1400, R(3));
        gm_set_u32(R(31) + 1404, R(0));
        if (CR_BIT(ctx, 0)) {
            gm_set_u32(R(31) + 1408, R(5));
        } else {
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[4].d * ctx->f[6].d);
            ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
            { uint32_t ea_ = sp + 32; st64(base, ea_, ctx->f[0].u); }
            R(0) = gm_u32(sp + 36);
            gm_set_u32(R(31) + 1408, R(0));
        }
        R(4) = R(31);
        R(3) = R(31) + 492;
        R(5) = R(31) + 1364;
        R(6) = R(31) + 1380;
        R(7) = R(31) + 1396;
        BL(0x8011D6CCu, hle_set__5dBc_cFP8dActor_cPC13sBcSensorIf_cPC13sBcSensorIf_cPC13sBcSensorIf_c);
    }
}

/* 0x8011D6E0: (by use) */
static void ic_8011d6e0(GM_CTX) {
    I2_FN(0x8011D6E0u);
    R(4) = 0x802F0000u;
    R(4) = R(4) + 19672;
    R(0) = gm_u32(R(3) + 1516);
    R(0) = (uint32_t)((int32_t)R(0) * 12);
    R(12) = R(4) + R(0);
    BL(0x8011D704u, __ptmf_scall_802DCBFC);
    R(0) = R(0) | 0x0u;
}

/* 0x8011D720: (by use) */
static void ic_8011d720(GM_CTX) {
    I2_FN(0x8011D720u);
    LFS(3, R(2) - 23388);
    NV_R(31, R(3));
    LFS(0, R(3) + 1460);
    LFS(2, R(3) + 1348);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d * ctx->f[0].d);
    LFS(1, R(3) + 1356);
    LFS(0, R(2) - 23400);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d - ctx->f[0].d);
    STFS(R(3) + 1348, 1);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        STFS(R(3) + 1348, 0);
    }
    LFS(3, R(3) + 1352);
    LFS(2, R(3) + 1360);
    LFS(1, R(3) + 1464);
    LFS(0, R(2) - 23400);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    STFS(R(3) + 1352, 2);
    cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        STFS(R(3) + 1352, 0);
    }
    LFS(0, R(3) + 1348);
    R(3) = R(3) + 1120;
    ctx->f[1].u = ctx->f[0].u ^ 0x8000000000000000ull;
    BL(0x8011D7A4u, hle_fn_8007FCE0);
    LFS(1, R(31) + 1352);
    R(3) = R(31) + 1120;
    BL(0x8011D7B0u, hle_fn_8007FD10);
    LFS(1, R(31) + 1348);
    R(3) = R(31) + 1120;
    BL(0x8011D7BCu, hle_fn_8007FD40);
    LFS(1, R(2) - 23380);
    R(3) = R(31) + 1120;
    BL(0x8011D7C8u, hle_fn_8007FD60);
}

/* 0x8011D7E0: (by use) */
static void ic_8011d7e0(GM_CTX) {
    I2_FN(0x8011D7E0u);
    LFS(3, R(2) - 23388);
    NV_R(31, R(3));
    LFS(0, R(3) + 1460);
    LFS(2, R(3) + 1348);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d * ctx->f[0].d);
    LFS(1, R(3) + 1356);
    LFS(0, R(2) - 23400);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d - ctx->f[0].d);
    STFS(R(3) + 1348, 1);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        STFS(R(3) + 1348, 0);
    }
    LFS(3, R(2) - 23388);
    LFS(0, R(3) + 1464);
    LFS(2, R(3) + 1352);
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[3].d * ctx->f[0].d);
    LFS(1, R(3) + 1360);
    LFS(0, R(2) - 23400);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[31].d - ctx->f[0].d);
    STFS(R(3) + 1352, 1);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        STFS(R(3) + 1352, 0);
    }
    LFS(0, R(3) + 1348);
    R(3) = R(3) + 1120;
    ctx->f[1].u = ctx->f[0].u ^ 0x8000000000000000ull;
    BL(0x8011D874u, hle_fn_8007FCE0);
    LFS(0, R(31) + 1352);
    R(3) = R(31) + 1120;
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[31].d + ctx->f[0].d);
    BL(0x8011D884u, hle_fn_8007FD10);
    LFS(1, R(31) + 1348);
    R(3) = R(31) + 1120;
    BL(0x8011D890u, hle_fn_8007FD40);
    LFS(0, R(31) + 1352);
    R(3) = R(31) + 1120;
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[31].d - ctx->f[0].d);
    BL(0x8011D8A0u, hle_fn_8007FD60);
}

/* 0x8011D8C0: (by use) */
static void ic_8011d8c0(GM_CTX) {
    I2_FN(0x8011D8C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x8011D8D8u, hle_GetObjectParent);
    LFS(1, R(31) + 1436);
    LFS(0, R(31) + 1412);
    LFS(3, R(31) + 1444);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[1].d + ctx->f[0].d);
    LFS(2, R(31) + 1420);
    LFS(1, R(31) + 1440);
    LFS(0, R(31) + 1416);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d + ctx->f[2].d);
    STFS(sp + 8, 4);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    STFS(R(3) + 172, 4);
    STFS(R(3) + 176, 0);
    STFS(R(3) + 180, 2);
    STFS(sp + 12, 0);
    STFS(sp + 16, 2);
}

/* 0x8011D930: (by use) */
static void ic_8011d930(GM_CTX) {
    R(0) = gm_u32(R(3) + 1556);
    if (CMPS(R(0), 5) == 0) {
        hle_fn_8011D980(ctx, base);
    } else {
        hle_fn_8011D950(ctx, base);
    }
}

/* 0x8011D950: (by use) */
static void ic_8011d950(GM_CTX) {
    R(0) = gm_u32(R(13) - 21632);
    R(0) = R(0) & 0x2u;
    if (CMPS(R(0), 0) != 0) {
        LFS(1, R(2) - 23400);
    } else {
        LFS(1, R(2) - 23292);
    }
    LFS(0, R(3) + 1436);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
    STFS(R(3) + 1436, 0);
}

/* 0x8011D980: (by use) */
static void ic_8011d980(GM_CTX) {
    I2_FN(0x8011D980u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(4) = (uint32_t)(int16_t)gm_u16(R(3) + 1504);
    R(0) = R(4) + 384;
    gm_set_u16(R(3) + 1504, R(0));
    R(0) = (uint32_t)(int16_t)R(0);
    if (CMPS(R(0), 20480) > 0) {
        R(0) = 20480;
        gm_set_u16(R(3) + 1504, R(0));
    }
    R(4) = (uint32_t)(int16_t)gm_u16(R(3) + 1506);
    R(5) = sp + 8;
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 1504);
    R(0) = R(4) + R(0);
    gm_set_u16(R(3) + 1506, R(0));
    gm_set_u16(sp + 8, R(0));
    { uint32_t ea_ = R(5) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(2) - 23288);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    BL(0x8011D9DCu, hle_SinFIdx__Q24nw4r4mathFf);
    R(3) = (uint32_t)(int16_t)gm_u16(R(31) + 1508);
    R(0) = 0x43300000u;
    gm_set_u32(sp + 16, R(0));
    R(0) = R(3) ^ 0x80000000u;
    LFS(0, R(31) + 1436);
    gm_set_u32(sp + 20, R(0));
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[0].d + ctx->f[1].d);
    { uint32_t ea_ = R(2) - 23280; ctx->f[2].u = ld64(base, ea_); }
    { uint32_t ea_ = sp + 16; ctx->f[0].u = ld64(base, ea_); }
    STFS(R(31) + 1436, 3);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = sp + 24; st64(base, ea_, ctx->f[0].u); }
    R(0) = gm_u32(sp + 28);
    gm_set_u16(R(31) + 260, R(0));
}

/* 0x8011DA30: (by use) */
static void ic_8011da30(GM_CTX) {
    I2_FN(0x8011DA30u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x8011DA48u, hle_GetObjectParent);
    R(0) = gm_u8(R(3) + 1152);
    R(3) = R(2) - 23272;
    R(4) = (uint32_t)(int16_t)gm_u16(R(31) + 1488);
    R(5) = sp + 8;
    R(0) = rotl32(R(0), 1) & 0x2u;
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + R(0));
    R(0) = R(4) + R(0);
    gm_set_u16(R(31) + 1488, R(0));
    gm_set_u16(sp + 8, R(0));
    { uint32_t ea_ = R(5) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(2) - 23288);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    BL(0x8011DA7Cu, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(0, R(2) - 23268);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = sp + 16; st64(base, ea_, ctx->f[0].u); }
    R(0) = gm_u32(sp + 20);
    gm_set_u16(R(31) + 260, R(0));
}

/* 0x8011DAB0: (by use) */
static void ic_8011dab0(GM_CTX) {
    I2_FN(0x8011DAB0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    LFS(2, R(3) + 268);
    LFS(1, R(3) + 1480);
    if ((cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[1].d), CR_BIT(ctx, 1))) {
        LFS(0, R(3) + 1484);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d - ctx->f[0].d);
        STFS(R(3) + 268, 0);
        cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            STFS(R(3) + 268, 1);
        }
    } else {
        if (CR_BIT(ctx, 0) && (LFS(0, R(3) + 1484), ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d), STFS(R(3) + 268, 0), cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2))), CR_BIT(ctx, 2))) {
            STFS(R(3) + 268, 1);
        }
    }
    R(0) = (uint32_t)(int16_t)gm_u16(R(3) + 260);
    R(3) = sp + 10;
    gm_set_u16(sp + 10, R(0));
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(2) - 23288);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    BL(0x8011DB30u, hle_SinFIdx__Q24nw4r4mathFf);
    LFS(2, R(2) - 23336);
    R(3) = sp + 8;
    LFS(0, R(31) + 268);
    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 260);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d * ctx->f[0].d);
    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
    STFS(R(31) + 232, 0);
    gm_set_u16(sp + 8, R(0));
    { uint32_t ea_ = R(3) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
    LFS(0, R(2) - 23288);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
    BL(0x8011DB64u, hle_CosFIdx__Q24nw4r4mathFf);
    LFS(2, R(31) + 268);
    R(3) = R(31) + 1496;
    LFS(0, R(2) - 23380);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[2].d * ctx->f[1].d);
    STFS(R(31) + 240, 0);
    ctx->f[1].u = ctx->f[0].u;
    LFS(2, R(2) - 23264);
    STFS(R(31) + 236, 3);
    BL(0x8011DB88u, hle_fn_8015F470);
    LFS(1, R(31) + 232);
    LFS(0, R(31) + 1496);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    STFS(R(31) + 232, 0);
}

/* 0x8011DBB0: (by use) */
static void ic_8011dbb0(GM_CTX) {
    I2_FN(0x8011DBB0u);
    NV_R(31, 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(0) = gm_u8(R(4) + 908);
    if (CMPU(R(0), 0x1u) == 0) {
        R(3) = R(30);
        BL(0x8011DBE8u, hle_fn_80056BD0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(30);
            R(4) = 28;
            BL(0x8011DBFCu, hle_testFlag__10daPlBase_cFi);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 1;
                gm_set_u32(R(29) + 1472, R(0));
                NV_R(31, 1);
            }
        } else {
            R(3) = R(30);
            R(4) = 28;
            BL(0x8011DC20u, hle_testFlag__10daPlBase_cFi);
            if (CMPS(R(3), 0) == 0 && (R(3) = R(30), R(4) = 31, BL(0x8011DC34u, hle_testFlag__10daPlBase_cFi), CMPS(R(3), 0) == 0)) {
                LFS(1, R(30) + 236);
                LFS(0, R(2) - 23260);
                if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
                    R(0) = 0;
                    gm_set_u32(R(29) + 1472, R(0));
                    NV_R(31, 1);
                }
            } else {
                R(0) = 1;
                gm_set_u32(R(29) + 1472, R(0));
                NV_R(31, 1);
            }
        }
    } else {
        if (CMPU(R(0), 0x2u) == 0) {
            R(3) = R(30);
            R(4) = 28;
            BL(0x8011DC80u, hle_testFlag__10daPlBase_cFi);
            if (CMPS(R(3), 0) != 0) {
                R(0) = 1;
                gm_set_u32(R(29) + 1472, R(0));
                NV_R(31, 1);
            } else {
                LFS(1, R(30) + 236);
                LFS(0, R(2) - 23260);
                if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
                    R(0) = 0;
                    gm_set_u32(R(29) + 1472, R(0));
                    NV_R(31, 1);
                }
            }
        }
    }
    R(3) = R(31);
}

/* 0x8011DCE0: (by use) */
static void ic_8011dce0(GM_CTX) {
    R(3) = gm_u32(R(3) + 1564);
}

/* 0x8011DCF0: (by use) */
static void ic_8011dcf0(GM_CTX) {
    I2_FN(0x8011DCF0u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x8011DD24u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = 0x80370000u;
    R(4) = R(4) + 22712;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8011DD3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    if (CMPS(R(0), 0) == 0) {
        R(12) = gm_u32(R(29) + 916);
        R(3) = R(29) + 916;
        R(12) = gm_u32(R(12) + 40);
        ctx->ctr = R(12);
        { ctx->lr = 0x8011DD60u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        R(4) = 0x80370000u;
        R(4) = R(4) + 22648;
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        { ctx->lr = 0x8011DD78u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) | R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        if (CMPS(R(0), 0) == 0) {   /* (in neither state: no) */
            R(3) = 0;
            return;
        }
    }
    R(0) = gm_u8(R(30) + 908);
    if (CMPU(R(0), 0x1u) != 0 && CMPU(R(0), 0x2u) != 0) {
        R(3) = 0;
    } else {
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x8011DDB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(0) = (uint32_t)(int8_t)R(0);
        if (CMPU(R(0), 0x3u) <= 0) {
            R(12) = gm_u32(R(30) + 96);
            R(3) = R(30);
            NV_R(31, gm_u32(R(13) - 22136));
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x8011DDD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = R(3);
            R(3) = R(31);
            R(0) = gm_u8(R(4) + 0);
            R(5) = 6;
            R(6) = 2;
            R(7) = 0;
            R(4) = (uint32_t)(int8_t)R(0);
            R(8) = 0;
            BL(0x8011DDFCu, hle_fn_800D8B00);
        }
        R(12) = gm_u32(R(30) + 96);
        R(3) = R(30);
        R(4) = R(29);
        R(5) = 17;
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x8011DE18u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    }
}

/* 0x8011DE40: (by use) */
static void ic_8011de40(GM_CTX) {
    R(3) = 0;
}

/* 0x8011DE50: (by use) */
static void ic_8011de50(GM_CTX) {
    I2_FN(0x8011DE50u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(12) = gm_u32(R(3) + 916);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    R(3) = R(3) + 916;
    { ctx->lr = 0x8011DE80u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = 0x80370000u;
    R(4) = R(4) + 23032;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x8011DE98u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(0) = rotl32(R(0), 1) & 0x1u;
    if (CMPS(R(0), 0) != 0 && ((R(0) = gm_u8(R(31) + 908), CMPU(R(0), 0x1u) == 0) || CMPU(R(0), 0x2u) == 0)) {
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(4) = R(30);
        R(5) = 3;
        R(12) = gm_u32(R(12) + 1012);
        ctx->ctr = R(12);
        { ctx->lr = 0x8011DED8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x8011DF00: (by use) */
static void ic_8011df00(GM_CTX) {
    I2_FN(0x8011DF00u);
    LFS(2, R(2) - 23256);
    R(4) = 0;
    NV_R(31, R(3));
    LFS(1, R(3) + 1464);
    LFS(0, R(3) + 176);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[1].d);
    LFS(1, R(3) + 172);
    R(3) = gm_u8(R(3) + 911);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d + ctx->f[2].d);
    BL(0x8011DF38u, hle_checkWater__5dBc_cFffUcPf);
    if (CMPS(R(3), 1) == 0) {
        R(0) = gm_u32(R(31) + 1568);
        R(3) = R(31) + 1568;
        R(4) = 7;
        R(0) = R(0) & 0xFFFFFFFDu;
        gm_set_u32(R(31) + 1568, R(0));
        BL(0x8011DF58u, hle_fn_800B8250);
    } else {
        R(0) = gm_u32(R(31) + 1568);
        R(3) = R(31) + 1568;
        R(4) = 2;
        R(0) = R(0) & 0xFFFFFFFDu;
        gm_set_u32(R(31) + 1568, R(0));
        BL(0x8011DF74u, hle_fn_800B8250);
        R(3) = R(31) + 1568;
        BL(0x8011DF7Cu, hle_fn_800B82D0);
    }
}

/* 0x8011DF90: (by use) */
static void ic_8011df90(GM_CTX) {
    I2_FN(0x8011DF90u);
    LFS(2, R(2) - 23256);
    R(4) = 0;
    NV_R(31, R(3));
    LFS(1, R(3) + 1464);
    LFS(0, R(3) + 176);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[1].d);
    LFS(1, R(3) + 172);
    R(3) = gm_u8(R(3) + 911);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d + ctx->f[2].d);
    BL(0x8011DFC8u, hle_checkWater__5dBc_cFffUcPf);
    if (CMPS(R(3), 1) == 0) {
        R(0) = gm_u32(R(31) + 1568);
        R(3) = R(31) + 1568;
        R(4) = 7;
        R(0) = R(0) & 0xFFFFFFFDu;
        gm_set_u32(R(31) + 1568, R(0));
        BL(0x8011DFE8u, hle_fn_800B8250);
    } else {
        R(0) = gm_u32(R(31) + 1568);
        R(3) = R(31) + 1568;
        R(4) = 3;
        R(0) = R(0) & 0xFFFFFFFDu;
        gm_set_u32(R(31) + 1568, R(0));
        BL(0x8011E004u, hle_fn_800B8250);
        R(3) = R(31) + 1568;
        BL(0x8011E00Cu, hle_fn_800B82D0);
    }
}

/* 0x8011E020: (by use) */
static void ic_8011e020(GM_CTX) {
    I2_FN(0x8011E020u);
    NV_R(31, R(3));
    NV_R(29, R(4));
    R(4) = 1;
    R(0) = gm_u32(R(3) + 1548);
    if (CMPS(R(0), 0) == 0) {
        R(6) = gm_u32(R(3) + 1564);
        R(5) = 0;
        if (CMPS(R(6), 0) != 0 && (R(0) = gm_u32(R(6) + 24), CMPS(R(0), 0) != 0)) {
            R(5) = 1;
        }
        if (CMPS(R(5), 0) == 0) {
            R(4) = 0;
        }
    }
    if (CMPS(R(4), 0) == 0 && ((R(0) = gm_u32(R(3) + 1336), R(0) = R(0) & 0xEu, CMPS(R(0), 0) != 0) || (R(3) = R(31), R(4) = R(29), BL(0x8011E09Cu, hle_fn_8011DCF0), CMPS(R(3), 0) != 0))) {
        LFS(1, R(31) + 172);
        LFS(0, R(29) + 172);
        cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        R(0) = ctx->cr;
        R(3) = gm_u8(R(29) + 908);
        R(0) = rotl32(R(0), 3) & 0x1u;
        R(0) = cntlzw(R(0));
        cr_cmp_u(ctx, 0, R(3), 0x1u);
        NV_R(30, rotl32(R(0), 27) & 0x7FFFFFFu);
        if (CR_BIT(ctx, 2) || CMPU(R(3), 0x2u) == 0) {
            R(12) = gm_u32(R(29) + 96);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 980);
            ctx->ctr = R(12);
            { ctx->lr = 0x8011E0ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(31);
                R(4) = R(30);
                R(5) = R(29);
                BL(0x8011E104u, hle_fn_8011D380);
                return;
            }
        }
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 108);
        ctx->ctr = R(12);
        { ctx->lr = 0x8011E11Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 0);
        R(0) = (uint32_t)(int8_t)R(0);
        if (CMPS(R(0), -1) == 0) {
            R(12) = gm_u32(R(31) + 96);
            R(3) = R(31);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x8011E140u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(3) + 0);
            R(3) = R(31);
            R(4) = R(30);
            R(5) = (uint32_t)(int8_t)R(0);
            BL(0x8011E154u, hle_fn_8011EB00);
        } else {
            R(12) = gm_u32(R(29) + 96);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 108);
            ctx->ctr = R(12);
            { ctx->lr = 0x8011E16Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(3) + 0);
            R(3) = R(31);
            R(4) = R(30);
            R(5) = (uint32_t)(int8_t)R(0);
            BL(0x8011E180u, hle_fn_8011EB00);
        }
    }
}

/* 0x8011E1A0: (by use) */
static void ic_8011e1a0(GM_CTX) {
    I2_FN(0x8011E1A0u);
    NV_R(31, 0x80370000u);
    NV_R(31, (R(31) + 21920));
    NV_R(30, R(3));
    NV_R(29, R(4));
    R(4) = 1;
    R(0) = gm_u32(R(3) + 1548);
    if (CMPS(R(0), 0) == 0) {
        R(6) = gm_u32(R(3) + 1564);
        R(5) = 0;
        if (CMPS(R(6), 0) != 0 && (R(0) = gm_u32(R(6) + 24), CMPS(R(0), 0) != 0)) {
            R(5) = 1;
        }
        if (CMPS(R(5), 0) == 0) {
            R(4) = 0;
        }
    }
    if (CMPS(R(4), 0) == 0) {
        R(0) = gm_u32(R(3) + 1544);
        R(0) = R(0) & 0x1u;
        if (CMPS(R(0), 0) == 0) {
            { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x8011E228u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = R(31) + 408;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x8011E23Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            if (CMPS(R(0), 0) == 0) {
                R(12) = gm_u32(R(30) + 916);
                R(3) = R(30) + 916;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x8011E260u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = R(31) + 536;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x8011E274u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                if (CMPS(R(0), 0) == 0) {
                    R(12) = gm_u32(R(30) + 916);
                    R(3) = R(30) + 916;
                    R(12) = gm_u32(R(12) + 40);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8011E298u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(12) = gm_u32(R(3) + 0);
                    R(4) = R(31) + 472;
                    R(12) = gm_u32(R(12) + 20);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8011E2ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = (uint32_t)-(int32_t)R(3);
                    R(0) = R(0) | R(3);
                    R(0) = rotl32(R(0), 1) & 0x1u;
                    if (CMPS(R(0), 0) == 0) {
                        R(12) = gm_u32(R(30) + 916);
                        R(3) = R(30) + 916;
                        R(12) = gm_u32(R(12) + 40);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8011E2D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(12) = gm_u32(R(3) + 0);
                        R(4) = R(31) + 344;
                        R(12) = gm_u32(R(12) + 20);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8011E2E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(0) = (uint32_t)-(int32_t)R(3);
                        R(0) = R(0) | R(3);
                        R(0) = rotl32(R(0), 1) & 0x1u;
                        if (CMPS(R(0), 0) == 0) {
                            return;
                        }
                    }
                }
            }
            R(3) = R(30);
            R(4) = R(29);
            BL(0x8011E300u, hle_fn_8011DBB0);
            if (CMPS(R(3), 0) != 0) {
                R(12) = gm_u32(R(30) + 916);
                R(3) = R(30) + 916;
                R(4) = R(31) + 344;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x8011E320u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        } else {
            R(0) = gm_u32(R(3) + 1336);
            R(0) = R(0) & 0xEu;
            if (CMPS(R(0), 0) != 0 || (R(3) = R(30), R(4) = R(29), BL(0x8011E33Cu, hle_fn_8011DE40), CMPS(R(3), 0) != 0)) {
                LFS(1, R(30) + 172);
                LFS(0, R(29) + 172);
                cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                R(0) = ctx->cr;
                R(3) = gm_u8(R(29) + 908);
                R(0) = rotl32(R(0), 3) & 0x1u;
                R(0) = cntlzw(R(0));
                cr_cmp_u(ctx, 0, R(3), 0x1u);
                NV_R(31, rotl32(R(0), 27) & 0x7FFFFFFu);
                if (!CR_BIT(ctx, 2) && CMPU(R(3), 0x2u) != 0) {
                    R(12) = gm_u32(R(29) + 96);
                    R(3) = R(29);
                    R(12) = gm_u32(R(12) + 108);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8011E3A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = gm_u8(R(3) + 0);
                    R(0) = (uint32_t)(int8_t)R(0);
                    if (CMPS(R(0), -1) == 0) {
                        R(12) = gm_u32(R(30) + 96);
                        R(3) = R(30);
                        R(12) = gm_u32(R(12) + 108);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8011E3C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(0) = gm_u8(R(3) + 0);
                        R(3) = R(30);
                        R(4) = R(31);
                        R(5) = (uint32_t)(int8_t)R(0);
                        BL(0x8011E3D8u, hle_fn_8011EB00);
                    } else {
                        R(12) = gm_u32(R(29) + 96);
                        R(3) = R(29);
                        R(12) = gm_u32(R(12) + 108);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8011E3F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(0) = gm_u8(R(3) + 0);
                        R(3) = R(30);
                        R(4) = R(31);
                        R(5) = (uint32_t)(int8_t)R(0);
                        BL(0x8011E404u, hle_fn_8011EB00);
                    }
                } else {
                    R(3) = R(30);
                    R(4) = R(31);
                    R(5) = R(29);
                    BL(0x8011E388u, hle_fn_8011D2B0);
                }
            }
        }
    }
}

/* 0x8011E420: (by use) */
static void ic_8011e420(GM_CTX) {
    I2_FN(0x8011E420u);
    R(6) = 1;
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1548);
    if (CMPS(R(0), 0) == 0) {
        R(8) = gm_u32(R(3) + 1564);
        R(7) = 0;
        if (CMPS(R(8), 0) != 0 && (R(0) = gm_u32(R(8) + 24), CMPS(R(0), 0) != 0)) {
            R(7) = 1;
        }
        if (CMPS(R(7), 0) == 0) {
            R(6) = 0;
        }
    }
    if (CMPS(R(6), 0) == 0) {
        LFS(1, R(3) + 172);
        LFS(0, R(4) + 172);
        cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        R(0) = ctx->cr;
        R(4) = gm_u8(R(4) + 908);
        R(0) = rotl32(R(0), 3) & 0x1u;
        R(0) = cntlzw(R(0));
        cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
        NV_R(29, rotl32(R(0), 27) & 0x7FFFFFFu);
        if (!(CR_BIT(ctx, 2))) {
            if (CMPS(R(4), 2) != 0) {
                R(0) = gm_u32(R(3) + 1336);
                R(0) = R(0) & 0xEu;
                if (CMPS(R(0), 0) != 0 || (R(3) = R(30), R(4) = R(31), BL(0x8011E5F4u, hle_fn_8011DE50), CMPS(R(3), 0) != 0)) {
                    R(12) = gm_u32(R(31) + 96);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 108);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8011E610u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = gm_u8(R(3) + 0);
                    R(0) = (uint32_t)(int8_t)R(0);
                    if (CMPS(R(0), -1) == 0) {
                        R(12) = gm_u32(R(30) + 96);
                        R(3) = R(30);
                        R(12) = gm_u32(R(12) + 108);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8011E634u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(0) = gm_u8(R(3) + 0);
                        R(3) = R(30);
                        R(4) = R(29);
                        R(5) = (uint32_t)(int8_t)R(0);
                        BL(0x8011E648u, hle_fn_8011EB00);
                    } else {
                        R(3) = R(30);
                        R(4) = R(29);
                        R(5) = R(31);
                        BL(0x8011E65Cu, hle_fn_8011D100);
                    }
                }
            } else {
                R(0) = gm_u32(R(3) + 1336);
                R(0) = R(0) & 0xEu;
                if (CMPS(R(0), 0) != 0 || (R(3) = R(30), R(4) = R(31), BL(0x8011E578u, hle_fn_8011DE50), CMPS(R(3), 0) != 0)) {
                    R(12) = gm_u32(R(31) + 96);
                    R(3) = R(31);
                    R(12) = gm_u32(R(12) + 980);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8011E594u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = R(30);
                        R(4) = R(29);
                        R(5) = R(31);
                        BL(0x8011E5ACu, hle_fn_8011D380);
                    } else {
                        R(12) = gm_u32(R(30) + 96);
                        R(3) = R(30);
                        R(12) = gm_u32(R(12) + 108);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8011E5C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(0) = gm_u8(R(3) + 0);
                        R(3) = R(30);
                        R(4) = R(29);
                        R(5) = (uint32_t)(int8_t)R(0);
                        BL(0x8011E5D8u, hle_fn_8011EB00);
                    }
                }
            }
        } else {
            R(0) = gm_u32(R(3) + 1336);
            R(0) = R(0) & 0xEu;
            if (CMPS(R(0), 0) != 0 || (R(3) = R(30), R(4) = R(31), BL(0x8011E4D4u, hle_fn_8011DE50), CMPS(R(3), 0) != 0)) {
                R(12) = gm_u32(R(31) + 96);
                R(3) = R(31);
                R(12) = gm_u32(R(12) + 980);
                ctx->ctr = R(12);
                { ctx->lr = 0x8011E4F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                if (CMPS(R(3), 0) != 0) {
                    R(3) = R(30);
                    R(4) = R(29);
                    R(5) = R(31);
                    BL(0x8011E508u, hle_fn_8011D380);
                } else {
                    R(3) = R(31);
                    R(4) = 60;
                    BL(0x8011E518u, hle_testFlag__10daPlBase_cFi);
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = R(30);
                        R(4) = R(29);
                        R(5) = R(31);
                        BL(0x8011E530u, hle_fn_8011D1E0);
                    } else {
                        R(12) = gm_u32(R(30) + 96);
                        R(3) = R(30);
                        R(12) = gm_u32(R(12) + 108);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8011E548u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(0) = gm_u8(R(3) + 0);
                        R(3) = R(30);
                        R(4) = R(29);
                        R(5) = (uint32_t)(int8_t)R(0);
                        BL(0x8011E55Cu, hle_fn_8011EB00);
                    }
                }
            }
        }
    }
}

/* 0x8011E680: (by use) */
static void ic_8011e680(GM_CTX) {
    LFS(1, R(3) + 200);
    LFS(0, R(2) - 23380);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 1) & 0x1u;
}

/* 0x8011E6A0: (by use) */
static void ic_8011e6a0(GM_CTX) {
    LFS(1, R(3) + 200);
    LFS(0, R(2) - 23380);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    R(3) = ctx->cr;
    R(3) = rotl32(R(3), 2) & 0x1u;
}

/* 0x8011E6C0: (by use) */
static void ic_8011e6c0(GM_CTX) {
    if (CMPU(R(5), 0x1u) == 0) {
        LFS(0, R(3) + 196);
        LFS(1, R(2) - 23380);
        if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), CR_BIT(ctx, 1)) || (LFS(0, R(3) + 784), (cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), CR_BIT(ctx, 1)))) {
            R(3) = 1;
            return;
        }
    } else {
        LFS(0, R(3) + 196);
        LFS(1, R(2) - 23380);
        if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), CR_BIT(ctx, 0)) || (LFS(0, R(3) + 784), (cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), CR_BIT(ctx, 0)))) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x8011E720: (by use) */
static void ic_8011e720(GM_CTX) {
    I2_FN(0x8011E720u);
    gptr sp = gm_frame_sp;
    NV_R(29, gm_u32(R(3) + 4));
    NV_R(27, R(3));
    NV_R(30, gm_u32(R(4) + 4));
    NV_R(28, R(4));
    LFS(1, R(29) + 172);
    LFS(0, R(30) + 172);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    NV_R(25, gm_u16(R(30) + 8));
    R(0) = rotl32(R(0), 3) & 0x1u;
    R(0) = cntlzw(R(0));
    cr_cmp_u(ctx, 0, R(25), 0x19Bu);
    NV_R(31, rotl32(R(0), 27) & 0x7FFFFFFu);
    if ((!CR_BIT(ctx, 2) || (R(3) = R(30), BL(0x8011E778u, hle_fn_8011DCE0), NV_R(26, R(3)), R(3) = R(29), BL(0x8011E784u, hle_fn_8011DCE0), CMPU(R(3), R(26)) != 0)) && (R(3) = R(25) + 0x10000u, R(0) = R(3) - 89, R(0) = R(0) & 0xFFFFu, CMPU(R(0), 0x1u) > 0)) {
        R(0) = gm_u32(R(29) + 1548);
        R(3) = 1;
        if (CMPS(R(0), 0) == 0) {
            R(5) = gm_u32(R(29) + 1564);
            R(4) = 0;
            if (CMPS(R(5), 0) != 0 && (R(0) = gm_u32(R(5) + 24), CMPS(R(0), 0) != 0)) {
                R(4) = 1;
            }
            if (CMPS(R(4), 0) == 0) {
                R(3) = 0;
            }
        }
        if (CMPS(R(3), 0) == 0) {
            R(3) = gm_u8(R(28) + 45);
            if (CMPU(R(3), 0x4u) != 0 && (R(4) = gm_u16(R(28) + 56), R(0) = R(4) & 0x200u, CMPS(R(0), 0) == 0)) {
                R(0) = gm_u8(R(27) + 45);
                if (CMPU(R(0), 0x9u) == 0 && ((R(0) = R(4) & 0x100u, CMPS(R(0), 0) != 0) || (R(0) = gm_u8(R(28) + 44), CMPU(R(0), 0x4u) == 0))) {
                    R(12) = gm_u32(R(29) + 96);
                    R(3) = R(29);
                    R(12) = gm_u32(R(12) + 108);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8011E850u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = gm_u8(R(3) + 0);
                    R(3) = R(29);
                    R(4) = R(31) ^ 0x1u;
                    R(5) = (uint32_t)(int8_t)R(0);
                    BL(0x8011E864u, hle_fn_8011EB00);
                    R(0) = gm_u8(R(27) + 161);
                    R(0) = R(0) | 0x2u;
                    gm_set_u8(R(27) + 161, R(0));
                } else {
                    R(0) = gm_u32(R(29) + 1544);
                    R(0) = R(0) & 0x1u;
                    if (CMPS(R(0), 0) != 0) {
                        R(0) = R(3) + 237;
                        R(0) = R(0) & 0xFFu;
                        if (CMPU(R(0), 0x1u) <= 0) {
                            R(3) = R(29);
                            R(5) = R(30);
                            R(4) = R(31) ^ 0x1u;
                            BL(0x8011E8A0u, hle_fn_8011D100);
                            R(0) = gm_u8(R(27) + 161);
                            R(0) = R(0) | 0x2u;
                            gm_set_u8(R(27) + 161, R(0));
                        } else {
                            if (CMPU(R(3), 0x9u) == 0) {
                                R(3) = R(30);
                                R(4) = 0;
                                BL(0x8011E8C4u, hle_fn_80065FC0);
                                if (CMPS(R(3), 0) == 0) {
                                    R(0) = gm_u8(R(30) + 908);
                                    R(3) = 0;
                                    if (CMPU(R(0), 0x3u) == 0 && (R(0) = gm_u32(R(30) + 1276), R(0) = R(0) & 0x1u, CMPS(R(0), 0) != 0)) {
                                        R(3) = 1;
                                    }
                                    if (CMPS(R(3), 0) == 0) {
                                        R(3) = R(29);
                                        R(5) = R(30);
                                        R(4) = R(31) ^ 0x1u;
                                        BL(0x8011E904u, hle_fn_8011D100);
                                        R(0) = gm_u8(R(27) + 161);
                                        R(0) = R(0) | 0x2u;
                                        gm_set_u8(R(27) + 161, R(0));
                                    }
                                }
                            } else {
                                R(0) = gm_u8(R(30) + 908);
                                if (CMPU(R(0), 0x3u) == 0 || CMPS(R(0), 0) == 0) {
                                    R(0) = gm_u8(R(28) + 44);
                                    if (CMPU(R(0), 0x7u) == 0) {
                                        R(3) = R(29);
                                        R(4) = R(31) ^ 0x1u;
                                        R(5) = (uint32_t)-1;
                                        BL(0x8011E944u, hle_fn_8011EB00);
                                        R(0) = gm_u8(R(27) + 161);
                                        R(0) = R(0) | 0x2u;
                                        gm_set_u8(R(27) + 161, R(0));
                                    } else {
                                        R(12) = gm_u32(R(29) + 916);
                                        R(3) = R(29) + 916;
                                        R(12) = gm_u32(R(12) + 40);
                                        ctx->ctr = R(12);
                                        { ctx->lr = 0x8011E968u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                        R(12) = gm_u32(R(3) + 0);
                                        R(4) = 0x80370000u;
                                        R(4) = R(4) + 22968;
                                        R(12) = gm_u32(R(12) + 20);
                                        ctx->ctr = R(12);
                                        { ctx->lr = 0x8011E980u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                        R(0) = (uint32_t)-(int32_t)R(3);
                                        R(0) = R(0) | R(3);
                                        R(0) = rotl32(R(0), 1) & 0x1u;
                                        if (CMPS(R(0), 0) != 0 && (R(0) = gm_u32(R(28) + 52), R(0) = R(0) & 0x200u, CMPS(R(0), 0) != 0) && (R(0) = gm_u16(R(30) + 8), CMPU(R(0), 0x11Fu) != 0)) {
                                            R(12) = gm_u32(R(29) + 96);
                                            R(3) = R(29);
                                            R(12) = gm_u32(R(12) + 108);
                                            ctx->ctr = R(12);
                                            { ctx->lr = 0x8011E9BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                                            R(0) = gm_u8(R(3) + 0);
                                            R(3) = R(29);
                                            R(4) = R(31) ^ 0x1u;
                                            R(5) = (uint32_t)(int8_t)R(0);
                                            BL(0x8011E9D0u, hle_fn_8011EB00);
                                            R(0) = gm_u8(R(27) + 161);
                                            R(0) = R(0) | 0x2u;
                                            gm_set_u8(R(27) + 161, R(0));
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            } else {
                R(3) = R(29);
                R(4) = R(31) ^ 0x1u;
                R(5) = (uint32_t)-1;
                BL(0x8011E80Cu, hle_fn_8011EB00);
                R(0) = gm_u8(R(27) + 161);
                R(0) = R(0) | 0x2u;
                gm_set_u8(R(27) + 161, R(0));
            }
        }
    }
    R(11) = sp + 48;
}

/* 0x8011EA00: (by use) */
static void ic_8011ea00(GM_CTX) {
    I2_FN(0x8011EA00u);
    gptr sp = gm_frame_sp;
    NV_R(29, gm_u32(R(3) + 4));
    NV_R(27, R(3));
    R(3) = gm_u32(R(4) + 4);
    NV_R(28, R(4));
    LFS(1, R(29) + 172);
    LFS(0, R(3) + 172);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    R(4) = ctx->cr;
    R(0) = gm_u16(R(3) + 8);
    R(4) = rotl32(R(4), 3) & 0x1u;
    R(4) = cntlzw(R(4));
    cr_cmp_u(ctx, 0, R(0), 0x19Bu);
    NV_R(30, rotl32(R(4), 27) & 0x7FFFFFFu);
    if ((!CR_BIT(ctx, 2) || (BL(0x8011EA54u, hle_fn_8011DCE0), NV_R(31, R(3)), R(3) = R(29), BL(0x8011EA60u, hle_fn_8011DCE0), CMPU(R(3), R(31)) != 0)) && (R(0) = gm_u8(R(28) + 45), CMPU(R(0), 0x4u) == 0)) {
        R(3) = R(29);
        R(4) = R(30) ^ 0x1u;
        R(5) = (uint32_t)-1;
        BL(0x8011EA84u, hle_fn_8011EB00);
        R(0) = gm_u8(R(27) + 161);
        R(0) = R(0) | 0x2u;
        gm_set_u8(R(27) + 161, R(0));
    }
    R(11) = sp + 32;
}

/* 0x8011EAB0: daIce_c::(by use) virtual (vtable 0x80323FD8 + 0x64) */
static void ic_vf64(GM_CTX) {
    I2_FN(0x8011EAB0u);
    NV_R(31, R(3));
    R(3) = 2;
    BL(0x8011EACCu, hle_rndInt__8dGameComFUl);
    R(5) = gm_u8(R(31) + 909);
    R(4) = R(3) & 0x1u;
    R(3) = R(31);
    R(5) = (uint32_t)(int8_t)R(5);
    BL(0x8011EAE0u, hle_fn_8011EB00);
}

/* 0x8011EB00: (by use) */
static void ic_8011eb00(GM_CTX) {
    I2_FN(0x8011EB00u);
    NV_R(31, R(4));
    NV_R(30, R(5));
    NV_R(29, R(3));
    BL(0x8011EB28u, hle_GetObjectParent);
    gm_set_u8(R(3) + 1113, R(31));
    NV_R(31, R(3));
    gm_set_u8(R(3) + 909, R(30));
    R(3) = R(29);
    BL(0x8011EB3Cu, hle_fn_8011DCE0);
    cr_cmp_u(ctx, 0, R(30), 0x3u);
    R(0) = 1;
    gm_set_u32(R(3) + 24, R(0));
    if (!(CR_BIT(ctx, 1))) {
        R(3) = R(31) + 1296;
        BL(0x8011EB54u, hle_getDamageScore__10dEnCombo_cCFv);
        R(5) = R(3);
        R(3) = gm_u32(R(13) - 22064);
        LFS(1, R(2) - 25592);
        R(4) = R(29);
        LFS(2, R(2) - 25588);
        R(6) = R(30);
        BL(0x8011EB70u, hle_ScoreSet__11dScoreMng_cFP8dActor_cUliff);
    }
    R(3) = R(29);
    R(4) = 17;
    R(5) = (uint32_t)-1;
    BL(0x8011EB80u, hle_fn_80065480);
    R(3) = R(29) + 1120;
    BL(0x8011EB88u, hle_release__9dBg_ctr_cFv);
    gm_set_u8(R(31) + 909, R(30));
    R(0) = 1;
    gm_set_u32(R(29) + 1548, R(0));
}

/* 0x8011EBB0: (by use) */
static void ic_8011ebb0(GM_CTX) {
    I2_FN(0x8011EBB0u);
    NV_R(30, R(3));
    BL(0x8011EBCCu, hle_GetObjectParent);
    NV_R(31, R(3));
    R(3) = R(30);
    BL(0x8011EBD8u, hle_fn_8011DCE0);
    R(0) = gm_u32(R(3) + 48);
    R(3) = R(30);
    gm_set_u8(R(31) + 909, R(0));
    BL(0x8011EBE8u, hle_fn_8011DCE0);
    R(0) = 3;
    gm_set_u32(R(3) + 24, R(0));
    R(0) = 1;
    gm_set_u32(R(30) + 1548, R(0));
}

/* 0x8011EC10: (by use) */
static void ic_8011ec10(GM_CTX) {
    I2_FN(0x8011EC10u);
    LFS(1, R(2) - 23388);
    LFS(3, R(2) - 23300);
    NV_R(31, R(3));
    LFS(0, R(3) + 1460);
    LFS(2, R(3) + 172);
    ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[1].d * ctx->f[0].d);
    LFS(1, R(3) + 176);
    LFS(0, R(3) + 1464);
    R(3) = gm_u8(R(3) + 911);
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[4].d - ctx->f[3].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d - ctx->f[31].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d - ctx->f[3].d);
    BL(0x8011EC60u, hle_checkWireNet__5dBc_cFffUc);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 1;
    } else {
        LFS(1, R(31) + 176);
        LFS(0, R(31) + 1464);
        LFS(3, R(31) + 172);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d + ctx->f[0].d);
        LFS(0, R(2) - 23300);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d + ctx->f[31].d);
        R(3) = gm_u8(R(31) + 911);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[0].d);
        BL(0x8011EC94u, hle_checkWireNet__5dBc_cFffUc);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 1;
        } else {
            LFS(1, R(31) + 172);
            LFS(2, R(2) - 23300);
            LFS(0, R(31) + 176);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[31].d);
            R(3) = gm_u8(R(31) + 911);
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[0].d);
            BL(0x8011ECC0u, hle_checkWireNet__5dBc_cFffUc);
            if (CMPS(R(3), 0) != 0) {
                R(3) = 1;
            } else {
                LFS(1, R(31) + 172);
                LFS(2, R(2) - 23300);
                LFS(0, R(31) + 176);
                ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[31].d);
                R(3) = gm_u8(R(31) + 911);
                ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d + ctx->f[0].d);
                BL(0x8011ECECu, hle_checkWireNet__5dBc_cFffUc);
            }
        }
    }
}

/* 0x8011ED10: (by use) */
static void ic_8011ed10(GM_CTX) {
    I2_FN(0x8011ED10u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = R(31);
    R(12) = gm_u32(R(31) + 96);
    R(12) = gm_u32(R(12) + 108);
    ctx->ctr = R(12);
    { ctx->lr = 0x8011ED40u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(0) = gm_u8(R(3) + 0);
    R(3) = R(30);
    gm_set_u8(R(30) + 909, R(0));
    R(4) = 17;
    R(5) = (uint32_t)(int8_t)R(0);
    gm_set_u32(R(30) + 1476, R(5));
    gm_set_u32(R(30) + 1176, R(31));
    BL(0x8011ED60u, hle_fn_80065480);
    R(3) = gm_u32(R(30) + 1476);
    R(4) = 17;
    BL(0x8011ED6Cu, hle_hideFukidashiForSession__8dGameComFii);
    R(12) = gm_u32(R(30) + 916);
    R(4) = 0x80370000u;
    R(3) = R(30) + 916;
    R(12) = gm_u32(R(12) + 24);
    R(4) = R(4) + 22968;
    ctx->ctr = R(12);
    { ctx->lr = 0x8011ED88u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x8011EDA0: (by use) */
static void ic_8011eda0(GM_CTX) {
    I2_FN(0x8011EDA0u);
    gptr sp = gm_frame_sp;
    R(5) = R(4);
    R(0) = 0;
    R(4) = sp + 8;
    NV_R(31, R(3));
    gm_set_u32(sp + 8, R(0));
    BL(0x8011EDC8u, hle_fn_8011EEF0);
    if (CMPS(R(3), 0) != 0 && (R(0) = gm_u32(sp + 8), CMPS(R(0), 0) != 0)) {
        R(3) = 1;
    } else {
        R(3) = R(31);
        R(4) = sp + 8;
        BL(0x8011EDF0u, hle_fn_8011EE80);
        if (CMPS(R(3), 0) != 0 && (R(0) = gm_u32(sp + 8), CMPS(R(0), 0) != 0)) {
            R(3) = 1;
        } else {
            R(3) = R(31);
            R(5) = sp + 8;
            R(4) = 0;
            BL(0x8011EE1Cu, hle_fn_8011EFE0);
            if (CMPS(R(3), 0) != 0 && (R(0) = gm_u32(sp + 8), CMPS(R(0), 2) == 0)) {
                R(3) = 1;
            } else {
                R(3) = R(31);
                R(5) = sp + 8;
                R(4) = 1;
                BL(0x8011EE48u, hle_fn_8011EFE0);
                if (CMPS(R(3), 0) != 0 && (R(0) = gm_u32(sp + 8), CMPS(R(0), 2) == 0)) {
                    R(3) = 1;
                } else {
                    R(3) = 0;
                }
            }
        }
    }
}

/* 0x8011EE80: (by use) */
static void ic_8011ee80(GM_CTX) {
    if (CMPS(R(4), 0) != 0) {
        R(0) = 0;
        gm_set_u32(R(4) + 0, R(0));
    }
    R(7) = gm_u32(R(3) + 1132);
    R(3) = 0;
    R(0) = 1;
    for (;;) {
        if (CMPS(R(7), 0) == 0) {
            break;
        } else {
            GM_LOOP();
            R(5) = gm_u32(R(7) + 4);
            if (CMPS(R(5), 0) != 0 && ((R(6) = gm_u8(R(5) + 908), CMPU(R(6), 0x1u) == 0) || CMPU(R(6), 0x2u) == 0)) {
                if (CMPS(R(4), 0) != 0 && (R(3) = gm_u32(R(5) + 4308), R(3) = R(3) & 0x2u, CMPS(R(3), 0) != 0)) {
                    gm_set_u32(R(4) + 0, R(0));
                }
                R(3) = 1;
            }
            R(7) = gm_u32(R(7) + 108);
            continue;
        }
    }
}

/* 0x8011EEF0: (by use) */
static void ic_8011eef0(GM_CTX) {
    I2_FN(0x8011EEF0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(29, R(5));
    NV_R(28, R(4));
    if (!(CR_BIT(ctx, 2))) {
        R(0) = 0;
        gm_set_u32(R(4) + 0, R(0));
    }
    if (CMPS(R(5), 0) != 0) {
        R(0) = (uint32_t)-1;
        gm_set_u32(R(5) + 0, R(0));
    }
    NV_R(30, gm_u32(R(3) + 1136));
    R(4) = 0;
    NV_R(31, 1);
    for (;;) {
        if (CMPS(R(30), 0) != 0) {
            GM_LOOP();
            R(3) = gm_u32(R(30) + 4);
            if (CMPS(R(3), 0) != 0 && ((R(0) = gm_u8(R(3) + 908), CMPU(R(0), 0x1u) == 0) || CMPU(R(0), 0x2u) == 0)) {
                if (CMPS(R(28), 0) != 0 && (R(0) = gm_u32(R(3) + 4308), R(0) = R(0) & 0x1u, CMPS(R(0), 0) != 0)) {
                    gm_set_u32(R(28) + 0, R(31));
                }
                if (CMPS(R(29), 0) != 0) {
                    R(12) = gm_u32(R(3) + 96);
                    R(12) = gm_u32(R(12) + 108);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8011EF94u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = gm_u8(R(3) + 0);
                    R(0) = (uint32_t)(int8_t)R(0);
                    gm_set_u32(R(29) + 0, R(0));
                }
                R(4) = 1;
            }
            NV_R(30, gm_u32(R(30) + 112));
            continue;
        }
        break;
    }
    R(3) = R(4);
}

/* 0x8011EFE0: (by use) */
static void ic_8011efe0(GM_CTX) {
    I2_FN(0x8011EFE0u);
    gptr sp = gm_frame_sp;
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    NV_R(25, R(3));
    NV_R(26, R(4));
    NV_R(27, R(5));
    if (!(CR_BIT(ctx, 2))) {
        R(0) = 0;
        gm_set_u32(R(5) + 0, R(0));
    }
    NV_R(28, gm_u32(R(3) + 1140));
    NV_R(29, 0);
    NV_R(30, 1);
    NV_R(31, 2);
    for (;;) {
        if (CMPS(R(28), 0) != 0) {
            GM_LOOP();
            R(4) = gm_u32(R(28) + 4);
            if (CMPS(R(4), 0) != 0 && ((R(0) = gm_u8(R(4) + 908), CMPU(R(0), 0x1u) == 0) || CMPU(R(0), 0x2u) == 0)) {
                if (CMPS(R(26), 0) == 0) {
                    LFS(1, R(4) + 172);
                    LFS(0, R(25) + 172);
                    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                    if (CR_BIT(ctx, 2)) {
                        if (CMPS(R(27), 0) != 0 && ((R(3) = gm_u32(R(4) + 4308), R(0) = R(3) & 0x40u, CMPS(R(0), 0) != 0) || (R(0) = R(3) & 0x100000u, CMPS(R(0), 0) != 0)) && (gm_set_u32(R(27) + 0, R(30)), R(3) = R(25), R(5) = R(26), BL(0x8011F08Cu, hle_fn_8011F130), CMPS(R(3), 0) != 0)) {
                            gm_set_u32(R(27) + 0, R(31));
                        }
                        NV_R(29, 1);
                    }
                } else {
                    LFS(1, R(4) + 172);
                    LFS(0, R(25) + 172);
                    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                    if (CR_BIT(ctx, 2)) {
                        if (CMPS(R(27), 0) != 0 && ((R(3) = gm_u32(R(4) + 4308), R(0) = R(3) & 0x20u, CMPS(R(0), 0) != 0) || (R(0) = R(3) & 0x80000u, CMPS(R(0), 0) != 0)) && (gm_set_u32(R(27) + 0, R(30)), R(3) = R(25), R(5) = R(26), BL(0x8011F0E0u, hle_fn_8011F130), CMPS(R(3), 0) != 0)) {
                            gm_set_u32(R(27) + 0, R(31));
                        }
                        NV_R(29, 1);
                    }
                }
            }
            R(3) = R(28);
            R(4) = R(25) + 1120;
            BL(0x8011F0FCu, hle_fn_80075230);
            NV_R(28, R(3));
            continue;
        }
        break;
    }
    R(11) = sp + 48;
    R(3) = R(29);
}

/* 0x8011F130: (by use) */
static void ic_8011f130(GM_CTX) {
    I2_FN(0x8011F130u);
    R(6) = R(2) - 23248;
    LFS(2, R(2) - 23380);
    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    LFS(3, R(6) + R(0));
    R(6) = 0;
    LFS(0, R(3) + 196);
    LFS(1, R(2) - 23240);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[3].d);
    if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[2].d), CR_BIT(ctx, 1))) {
        ctx->f[1].u = ctx->f[2].u;
        R(6) = 1;
    } else {
        R(0) = rotl32(R(5), 2) & 0x3FCu;
        R(3) = R(4) + R(0);
        LFS(0, R(3) + 4372);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[3].d);
        if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[2].d), CR_BIT(ctx, 0))) {
            LFS(1, R(2) - 23292);
            R(6) = 1;
        }
    }
    if (CMPS(R(6), 0) != 0 && (R(3) = R(4), BL(0x8011F1A0u, hle_fn_800569C0), CMPS(R(3), 0) != 0)) {
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x8011F1D0: (by use) */
static void ic_8011f1d0(GM_CTX) {
    I2_FN(0x8011F1D0u);
    gptr sp = gm_frame_sp;
    LFS(31, R(2) - 23380);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = gm_u32(R(4) + 1476);
    BL(0x8011F204u, hle_getPlayer__9daPyMng_cFi);
    NV_R(31, R(3));
    R(4) = 4;
    BL(0x8011F210u, hle_testFlag__10daPlBase_cFi);
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(30) + 180);
        LFS(1, R(30) + 176);
        LFS(2, R(30) + 172);
        STFS(R(29) + 0, 2);
        STFS(R(29) + 4, 1);
        STFS(R(29) + 8, 0);
    } else {
        R(4) = R(31);
        R(3) = sp + 8;
        BL(0x8011F240u, hle_fn_8012DE80);
        LFS(1, sp + 8);
        R(3) = sp + 80;
        LFS(2, sp + 12);
        LFS(3, sp + 16);
        BL(0x8011F254u, PSMTXTrans_801C0BD0);
        R(3) = R(31);
        BL(0x8011F25Cu, hle_fn_80056E30);
        R(4) = R(3);
        R(3) = sp + 80;
        R(5) = R(3);
        R(4) = R(4) + 264;
        BL(0x8011F270u, PSMTXConcat_801C0540);
        ctx->f[1].u = ctx->f[31].u;
        R(3) = sp + 32;
        ctx->f[2].u = ctx->f[31].u;
        ctx->f[3].u = ctx->f[31].u;
        BL(0x8011F284u, PSMTXTrans_801C0BD0);
        R(3) = sp + 80;
        R(4) = sp + 32;
        R(5) = R(3);
        BL(0x8011F294u, PSMTXConcat_801C0540);
        R(3) = sp + 80;
        R(4) = sp + 20;
        BL(0x8011F2A0u, hle_fn_8016F130);
        LFS(0, sp + 28);
        LFS(1, sp + 24);
        LFS(2, sp + 20);
        STFS(R(29) + 0, 2);
        STFS(R(29) + 4, 1);
        STFS(R(29) + 8, 0);
    }
}

/* 0x8011F2E0: (by use) */
static void ic_8011f2e0(GM_CTX) {
    I2_FN(0x8011F2E0u);
    NV_R(31, 0x80370000u);
    NV_R(31, (R(31) + 21920));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1544);
    R(0) = R(0) & 0x2u;
    if (CMPS(R(0), 0) == 0) {
        R(3) = 0;
    } else {
        R(0) = gm_u32(R(3) + 1560);
        if (CMPS(R(0), 2) >= 0) {
            R(3) = 0;
        } else {
            { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x8011F338u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = R(31) + 856;
            R(12) = gm_u32(R(12) + 20);
            ctx->ctr = R(12);
            { ctx->lr = 0x8011F34Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = (uint32_t)-(int32_t)R(3);
            R(0) = R(0) | R(3);
            R(0) = rotl32(R(0), 1) & 0x1u;
            if (CMPS(R(0), 0) == 0) {
                R(12) = gm_u32(R(30) + 916);
                R(3) = R(30) + 916;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x8011F370u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = R(31) + 216;
                R(12) = gm_u32(R(12) + 20);
                ctx->ctr = R(12);
                { ctx->lr = 0x8011F384u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) | R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                if (CMPS(R(0), 0) == 0) {
                    R(12) = gm_u32(R(30) + 916);
                    R(3) = R(30) + 916;
                    R(12) = gm_u32(R(12) + 40);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8011F3A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(12) = gm_u32(R(3) + 0);
                    R(4) = R(31) + 88;
                    R(12) = gm_u32(R(12) + 20);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8011F3BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = (uint32_t)-(int32_t)R(3);
                    R(0) = R(0) | R(3);
                    R(0) = rotl32(R(0), 1) & 0x1u;
                    if (CMPS(R(0), 0) == 0) {
                        R(3) = 0;
                        return;
                    }
                }
            }
            R(3) = 1;
        }
    }
}

/* 0x8011F3F0: (by use) */
static void ic_8011f3f0(GM_CTX) {
    I2_FN(0x8011F3F0u);
    BL(0x8011F400u, hle_GetObjectParent);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 0;
    } else {
        R(3) = gm_u32(R(3) + 0);
    }
}

/* 0x8011F430: (by use) */
static void ic_8011f430(GM_CTX) {
    I2_FN(0x8011F430u);
    gptr sp = gm_frame_sp;
    LFS(0, R(2) - 23236);
    R(5) = 0;
    NV_R(31, R(3));
    R(4) = gm_u32(R(13) - 21688);
    LFS(2, R(3) + 176);
    LFS(1, R(3) + 172);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    STFS(sp + 16, 1);
    STFS(sp + 20, 2);
    STFS(sp + 24, 0);
    if (!CR_BIT(ctx, 2) && (R(0) = gm_u8(R(4) + 4620), CMPU(R(0), 0x7u) == 0) && (R(0) = gm_u8(R(4) + 4621), CMPU(R(0), 0x2u) == 0)) {
        R(5) = 1;
    }
    if (CMPS(R(5), 0) != 0) {
        R(3) = 0x80320000u;
        R(5) = sp + 16;
        R(3) = R(3) + 16304;
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        BL(0x8011F4ACu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    } else {
        R(3) = 0x80320000u;
        R(5) = sp + 16;
        R(3) = R(3) + 16328;
        R(4) = 0;
        R(6) = 0;
        R(7) = 0;
        BL(0x8011F4CCu, hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c);
    }
    R(0) = gm_u32(R(31) + 1568);
    R(3) = R(31) + 1568;
    R(4) = 5;
    R(0) = R(0) & 0xFFFFFFFDu;
    gm_set_u32(R(31) + 1568, R(0));
    BL(0x8011F4E4u, hle_fn_800B8250);
    NV_R(31, gm_u32(R(13) - 22816));
    R(3) = sp + 8;
    R(4) = sp + 16;
    BL(0x8011F4F4u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 644;
    R(6) = 0;
    BL(0x8011F508u, hle_startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul);
}

/* 0x8011F520: (by use) */
static void ic_8011f520(GM_CTX) {
    I2_FN(0x8011F520u);
    gptr sp = gm_frame_sp;
    LFS(0, R(2) - 23236);
    R(4) = 6;
    LFS(2, R(3) + 176);
    LFS(1, R(3) + 172);
    STFS(sp + 16, 1);
    STFS(sp + 20, 2);
    STFS(sp + 24, 0);
    R(0) = gm_u32(R(3) + 1568);
    R(0) = R(0) & 0xFFFFFFFDu;
    { uint32_t ea_ = R(3) + 1568; gm_set_u32(ea_, R(0)); R(3) = ea_; }
    BL(0x8011F55Cu, hle_fn_800B8250);
    NV_R(31, gm_u32(R(13) - 22816));
    R(3) = sp + 8;
    R(4) = sp + 16;
    BL(0x8011F56Cu, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
    R(3) = R(31);
    R(5) = sp + 8;
    R(4) = 643;
    R(6) = 0;
    BL(0x8011F580u, hle_startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul);
}

/* 0x8011F5A0: (by use) */
static void ic_8011f5a0(GM_CTX) {
    R(3) = R(3) + 328;
    hle_ActivePhysics_AddToList(ctx, base);
}

/* 0x8011F5B0: (by use) */
static void ic_8011f5b0(GM_CTX) {
    LFS(2, R(3) + 1424);
    LFS(1, R(3) + 1428);
    LFS(0, R(3) + 1432);
    STFS(R(3) + 1436, 2);
    STFS(R(3) + 1440, 1);
    STFS(R(3) + 1444, 0);
    hle_fn_8011D8C0(ctx, base);
}

/* 0x8011F5D0: (by use) */
static void ic_8011f5d0(GM_CTX) {
    I2_FN(0x8011F5D0u);
    gptr sp = gm_frame_sp;
    R(0) = (uint32_t)-1;
    R(4) = sp + 8;
    NV_R(31, R(3));
    gm_set_u32(sp + 8, R(0));
    BL(0x8011F5F4u, hle_fn_8011EDA0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 2;
        BL(0x8011F604u, hle_rndInt__8dGameComFUl);
        R(5) = gm_u32(sp + 8);
        R(4) = R(3);
        R(3) = R(31);
        BL(0x8011F614u, hle_fn_8011EB00);
    }
}

/* 0x8011F630: (by use) */
static void ic_8011f630(GM_CTX) {
    I2_FN(0x8011F630u);
    NV_R(31, R(3));
    BL(0x8011F648u, hle_GetObjectParent);
    LFS(0, R(3) + 232);
    R(7) = 3;
    STFS(R(31) + 232, 0);
    R(0) = 1;
    R(4) = gm_u32(R(31) + 1544);
    LFS(3, R(3) + 236);
    R(6) = R(4) & 0xFFFFFFFDu;
    R(5) = gm_u32(R(31) + 1364);
    R(4) = gm_u32(R(31) + 1380);
    R(3) = gm_u32(R(31) + 1396);
    R(5) = R(5) | 0x44u;
    LFS(2, R(2) - 23380);
    R(4) = R(4) | 0x44u;
    LFS(1, R(2) - 23232);
    R(3) = R(3) | 0x44u;
    LFS(0, R(2) - 23228);
    STFS(R(31) + 236, 3);
    STFS(R(31) + 240, 2);
    STFS(R(31) + 276, 1);
    gm_set_u32(R(31) + 1540, R(7));
    gm_set_u32(R(31) + 1544, R(6));
    gm_set_u32(R(31) + 1364, R(5));
    gm_set_u32(R(31) + 1380, R(4));
    gm_set_u32(R(31) + 1396, R(3));
    STFS(R(31) + 180, 0);
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x8011F6D0: (by use) */
static void ic_8011f6d0(GM_CTX) {
    R(5) = gm_u32(R(3) + 1364);
    R(6) = (uint32_t)-69;
    R(4) = gm_u32(R(3) + 1380);
    R(0) = gm_u32(R(3) + 1396);
    R(5) = R(5) &R(6);
    R(4) = R(4) &R(6);
    gm_set_u32(R(3) + 1364, R(5));
    R(0) = R(0) &R(6);
    gm_set_u32(R(3) + 1380, R(4));
    gm_set_u32(R(3) + 1396, R(0));
}

/* 0x8011F700: (by use) */
static void ic_8011f700(GM_CTX) {
    I2_FN(0x8011F700u);
    gptr sp = gm_frame_sp;
    NV_R(29, R(3));
    BL(0x8011F720u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x8011F728u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    LFS(0, R(29) + 232);
    LFS(1, R(2) - 23380);
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    LFS(0, R(29) + 236);
    R(0) = rotl32(R(0), 3) & 0x1u;
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
    R(0) = cntlzw(R(0));
    NV_R(30, rotl32(R(0), 27) & 0x7FFFFFFu);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        R(3) = R(29) + 492;
        BL(0x8011F760u, hle_isFoot__5dBc_cFv);
        NV_R(31, R(3));
        R(3) = R(29) + 492;
        R(4) = 0;
        BL(0x8011F770u, hle_checkWall__5dBc_cFPf);
        if (CMPS(R(3), 0) != 0) {
            LFS(1, R(2) - 23376);
            LFS(0, R(29) + 232);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
            STFS(R(29) + 232, 0);
        }
        R(3) = R(29) + 492;
        BL(0x8011F790u, hle_checkFootEnm__5dBc_cFv);
        if (CMPS(R(3), 0) != 0) {
            if (CMPS(R(31), 0) == 0) {
                R(3) = R(29);
                BL(0x8011F7A8u, hle_fn_8011DCE0);
                R(0) = 0;
                gm_set_u32(R(3) + 44, R(0));
                LFS(0, R(2) - 23380);
                R(3) = R(29) + 328;
                STFS(R(29) + 232, 0);
                BL(0x8011F7C0u, hle_ActivePhysics_AddToList);
                R(0) = gm_u32(R(29) + 1544);
                R(3) = sp + 8;
                R(4) = R(29) + 172;
                R(0) = R(0) | 0x2u;
                gm_set_u32(R(29) + 1544, R(0));
                NV_R(31, gm_u32(R(13) - 22816));
                BL(0x8011F7DCu, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
                R(3) = R(31);
                R(5) = sp + 8;
                R(4) = 623;
                R(6) = 0;
                BL(0x8011F7F0u, hle_startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul);
            }
            LFS(0, R(2) - 23380);
            STFS(R(29) + 236, 0);
        } else {
            R(3) = R(29);
            R(4) = R(30);
            R(5) = 0;
            BL(0x8011F80Cu, hle_fn_8011EFE0);
            if (CMPS(R(3), 0) != 0 || (R(3) = R(29), R(4) = 0, R(5) = 0, BL(0x8011F824u, hle_fn_8011EEF0), CMPS(R(3), 0) != 0)) {
                R(3) = R(29);
                BL(0x8011F834u, hle_fn_8011DCE0);
                R(4) = R(3);
                R(3) = R(29);
                R(5) = gm_u32(R(4) + 48);
                R(4) = R(30) ^ 0x1u;
                BL(0x8011F848u, hle_fn_8011EB00);
            }
        }
    }
}

/* 0x8011F870: (by use) */
static void ic_8011f870(GM_CTX) {
    R(0) = gm_u32(R(3) + 1396);
    LFS(0, R(2) - 23380);
    R(5) = R(0) | 0x40000000u;
    R(4) = gm_u32(R(3) + 1380);
    R(0) = gm_u32(R(3) + 1328);
    R(4) = R(4) | 0x80000000u;
    STFS(R(3) + 232, 0);
    R(0) = R(0) | 0x800u;
    STFS(R(3) + 236, 0);
    STFS(R(3) + 240, 0);
    gm_set_u32(R(3) + 1396, R(5));
    gm_set_u32(R(3) + 1380, R(4));
    gm_set_u32(R(3) + 1328, R(0));
}

/* 0x8011F8B0: (by use) */
static void ic_8011f8b0(GM_CTX) {
    R(4) = gm_u32(R(3) + 1396);
    R(0) = gm_u32(R(3) + 1380);
    R(4) = R(4) & 0xBFFFFFFFu;
    gm_set_u32(R(3) + 1396, R(4));
    R(0) = R(0) & 0x7FFFFFFFu;
    gm_set_u32(R(3) + 1380, R(0));
}

/* 0x8011F8D0: (by use) */
static void ic_8011f8d0(GM_CTX) {
    I2_FN(0x8011F8D0u);
    gptr sp = gm_frame_sp;
    LFS(0, R(2) - 23380);
    R(4) = sp + 12;
    NV_R(31, 0x80370000u);
    NV_R(31, (R(31) + 21920));
    NV_R(29, R(3));
    STFS(sp + 12, 0);
    LFS(1, R(3) + 172);
    LFS(2, R(3) + 176);
    R(3) = gm_u8(R(3) + 911);
    BL(0x8011F914u, hle_checkWater__5dBc_cFffUcPf);
    if (CMPS(R(3), 1) == 0) {
        LFS(2, R(29) + 176);
        LFS(1, R(29) + 1464);
        LFS(0, R(2) - 23372);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
        LFS(2, sp + 12);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
        cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d);
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(29);
            BL(0x8011F948u, hle_fn_8011DCE0);
            R(0) = 1;
            gm_set_u32(R(3) + 44, R(0));
            R(3) = R(29);
            BL(0x8011F958u, hle_fn_8011DCE0);
            BL(0x8011F95Cu, hle_SetIceTimer_pt2__11freezeMgr_c);
            R(12) = gm_u32(R(29) + 916);
            R(3) = R(29) + 916;
            R(4) = R(31) + 408;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8011F974u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    } else {
        if (CMPS(R(3), 3) == 0 && (LFS(1, R(2) - 23336), LFS(0, R(29) + 176), LFS(2, sp + 12), ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d), cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2))), CR_BIT(ctx, 2))) {
            R(3) = R(29);
            BL(0x8011F9A4u, hle_fn_8011DCE0);
            NV_R(30, 1);
            gm_set_u32(R(3) + 44, R(30));
            R(3) = R(29);
            BL(0x8011F9B4u, hle_fn_8011DCE0);
            BL(0x8011F9B8u, hle_SetIceTimer_pt2__11freezeMgr_c);
            R(3) = R(29) + 328;
            BL(0x8011F9C0u, hle_removeFromList__13ActivePhysicsFv);
            R(3) = R(29);
            BL(0x8011F9C8u, hle_fn_8011F430);
            R(3) = R(29);
            BL(0x8011F9D0u, hle_fn_8011DCE0);
            gm_set_u32(R(3) + 20, R(30));
            R(3) = R(29) + 916;
            LFS(0, R(2) - 23392);
            R(4) = R(31) + 984;
            STFS(R(29) + 236, 0);
            R(12) = gm_u32(R(29) + 916);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8011F9F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    R(0) = gm_u8(R(29) + 490);
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(29) + 328;
        BL(0x8011FA0Cu, hle_ActivePhysics_AddToList);
    }
    R(3) = R(29);
    BL(0x8011FA14u, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x8011FA1Cu, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(29) + 492;
    BL(0x8011FA24u, hle_checkFootEnm__5dBc_cFv);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        LFS(3, R(29) + 172);
        LFS(0, R(29) + 524);
        LFS(2, R(29) + 176);
        ctx->f[4].d = ctx->ps1[4] = frsp(ctx->f[3].d + ctx->f[0].d);
        LFS(1, R(29) + 528);
        LFS(0, R(2) - 23380);
        ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[2].d + ctx->f[1].d);
        LFS(2, R(29) + 180);
        LFS(1, R(29) + 532);
        STFS(R(29) + 172, 4);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
        STFS(R(29) + 176, 3);
        STFS(R(29) + 180, 1);
        STFS(R(29) + 236, 0);
    }
    R(0) = gm_u32(R(29) + 628);
    R(0) = R(0) & 0x8000u;
    if (CMPS(R(0), 0) == 0) {
        R(0) = gm_u32(R(29) + 1380);
        R(0) = R(0) | 0x80000000u;
        gm_set_u32(R(29) + 1380, R(0));
    }
    R(4) = R(30);
    R(3) = R(29) + 492;
    BL(0x8011FA8Cu, hle_checkHead__5dBc_cFUl);
    LFS(2, R(29) + 568);
    LFS(1, R(29) + 172);
    LFS(0, R(2) - 23380);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    R(6) = ctx->cr;
    R(3) = gm_u32(R(2) - 23224);
    R(6) = rotl32(R(6), 1) & 0x1u;
    R(5) = gm_u32(R(2) - 23220);
    gm_set_u32(sp + 16, R(3));
    R(0) = rotl32(R(6), 2) & 0x3FCu;
    R(4) = sp + 16;
    NV_R(28, R(6));
    gm_set_u32(sp + 20, R(5));
    R(3) = R(29) + 492;
    R(4) = R(4) + R(0);
    BL(0x8011FAD0u, hle_checkWallEnm__5dBc_cFPf);
    R(0) = R(28) ^ 0x1u;
    R(4) = sp + 16;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(29) + 492;
    R(4) = R(4) + R(0);
    BL(0x8011FAE8u, hle_checkWallEnm__5dBc_cFPf);
    R(0) = gm_u32(R(29) + 628);
    R(0) = R(0) & 0x8000u;
    if (CMPS(R(0), 0) != 0 && (R(0) = gm_u8(R(29) + 842), R(0) = R(0) & 0x4u, CMPS(R(0), 0) != 0)) {
        R(12) = gm_u32(R(29) + 96);
        R(3) = R(29);
        R(12) = gm_u32(R(12) + 224);
        ctx->ctr = R(12);
        { ctx->lr = 0x8011FB14u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) == 0) {
            R(0) = gm_u8(R(29) + 842);
            R(0) = R(0) & 0xFBu;
            CR0(ctx, R(0));
            gm_set_u8(R(29) + 842, R(0));
        }
    }
    R(3) = R(29);
    BL(0x8011FB30u, hle_fn_80065110);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 2;
        BL(0x8011FB40u, hle_rndInt__8dGameComFUl);
        R(4) = R(3);
        R(3) = R(29);
        R(5) = (uint32_t)-1;
        BL(0x8011FB50u, hle_fn_8011EB00);
    } else {
        R(0) = (uint32_t)-1;
        gm_set_u32(sp + 8, R(0));
        R(3) = R(29);
        R(4) = sp + 8;
        BL(0x8011FB68u, hle_fn_8011EDA0);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 2;
            BL(0x8011FB78u, hle_rndInt__8dGameComFUl);
            R(5) = gm_u32(sp + 8);
            R(4) = R(3);
            R(3) = R(29);
            BL(0x8011FB88u, hle_fn_8011EB00);
        } else {
            if (CMPS(R(30), 0) == 0) {
                LFS(0, R(2) - 23380);
                R(3) = R(29) + 916;
                STFS(R(29) + 236, 0);
                R(4) = R(31) + 792;
                R(12) = gm_u32(R(29) + 916);
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x8011FBB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        }
    }
}

/* 0x8011FBE0: (by use) */
static void ic_8011fbe0(GM_CTX) {
}

/* 0x8011FBF0: (by use) */
static void ic_8011fbf0(GM_CTX) {
}

/* 0x8011FC00: (by use) */
static void ic_8011fc00(GM_CTX) {
    I2_FN(0x8011FC00u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x8011FC18u, hle_GetObjectParent);
    LFS(3, R(3) + 180);
    R(0) = (uint32_t)-1;
    LFS(1, R(31) + 1420);
    R(4) = sp + 8;
    LFS(2, R(3) + 176);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d - ctx->f[1].d);
    LFS(1, R(3) + 172);
    LFS(0, R(31) + 1416);
    R(3) = R(31);
    STFS(R(31) + 180, 3);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d - ctx->f[0].d);
    LFS(0, R(31) + 1412);
    STFS(R(31) + 176, 2);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
    STFS(sp + 16, 2);
    STFS(R(31) + 172, 0);
    STFS(sp + 12, 0);
    STFS(sp + 20, 3);
    gm_set_u32(sp + 8, R(0));
    BL(0x8011FC68u, hle_fn_8011EDA0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 2;
        BL(0x8011FC78u, hle_rndInt__8dGameComFUl);
        R(5) = gm_u32(sp + 8);
        R(4) = R(3);
        R(3) = R(31);
        BL(0x8011FC88u, hle_fn_8011EB00);
    }
}

/* 0x8011FCA0: (by use) */
static void ic_8011fca0(GM_CTX) {
    LFS(3, R(2) - 23376);
    R(0) = 0;
    LFS(2, R(2) - 23216);
    ctx->f[4].u = ctx->f[3].u & ~0x8000000000000000ull;
    STFS(R(3) + 268, 3);
    LFS(1, R(2) - 23380);
    LFS(0, R(2) - 23212);
    ctx->f[3].d = frsp(ctx->f[4].d);
    STFS(R(3) + 284, 2);
    gm_set_u16(R(3) + 260, R(0));
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d / ctx->f[0].d);
    STFS(R(3) + 1480, 1);
    STFS(R(3) + 1484, 0);
}

/* 0x8011FCE0: (by use) */
static void ic_8011fce0(GM_CTX) {
}

/* 0x8011FCF0: (by use) */
static void ic_8011fcf0(GM_CTX) {
    I2_FN(0x8011FCF0u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80370000u);
    NV_R(31, (R(31) + 21920));
    NV_R(30, R(3));
    R(4) = R(30) + 1524;
    LFS(31, R(3) + 1524);
    LFS(1, R(3) + 172);
    LFS(2, R(3) + 176);
    R(3) = gm_u8(R(3) + 911);
    BL(0x8011FD30u, hle_checkWater__5dBc_cFffUcPf);
    LFS(3, R(30) + 1524);
    LFS(0, R(2) - 23380);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d - ctx->f[31].d);
    if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
        LFS(2, R(2) - 23388);
        LFS(1, R(30) + 1464);
        LFS(0, R(30) + 176);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d - ctx->f[1].d);
        cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            STFS(R(30) + 176, 1);
            R(3) = R(30) + 916;
            R(4) = R(31) + 536;
            R(12) = gm_u32(R(30) + 916);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8011FD80u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    R(3) = R(30);
    BL(0x8011FD8Cu, hle_fn_8011DAB0);
    R(3) = R(30);
    BL(0x8011FD94u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(30);
    BL(0x8011FD9Cu, hle_GetObjectParent);
    R(3) = R(30);
    BL(0x8011FDA4u, hle_fn_8011DCE0);
    LFS(1, R(30) + 236);
    LFS(0, R(30) + 1484);
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    ctx->f[1].d = frsp(ctx->f[1].d);
    if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
        R(0) = gm_u32(R(30) + 1556);
        if (CMPS(R(0), 5) == 0) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(4) = R(31) + 600;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8011FDE0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(4) = R(31) + 408;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8011FDFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    } else {
        R(0) = gm_u32(R(30) + 4);
        R(0) = rotl32(R(0), 16) & 0x3u;
        if (CMPU(R(0), 0x2u) != 0 && (LFS(31, R(30) + 176), R(3) = R(30) + 492, BL(0x8011FE1Cu, hle_checkFoot__5dBc_cFv), CMPS(R(3), 0) != 0)) {
            R(0) = gm_u32(R(30) + 628);
            R(0) = R(0) & 0x200000u;
            if (CMPS(R(0), 0) != 0) {
                STFS(R(30) + 176, 31);
            } else {
                R(0) = 0;
                gm_set_u32(sp + 8, R(0));
                R(3) = R(30);
                R(4) = sp + 8;
                BL(0x8011FE4Cu, hle_fn_8011EE80);
                if (CMPS(R(3), 0) != 0 && (R(0) = gm_u32(sp + 8), CMPS(R(0), 0) != 0)) {
                    R(3) = R(30);
                    BL(0x8011FE68u, hle_fn_8011EBB0);
                }
            }
        }
    }
}

/* 0x8011FE90: (by use) */
static void ic_8011fe90(GM_CTX) {
    LFS(0, R(2) - 23380);
    R(4) = 0;
    LFS(1, R(2) - 23256);
    R(0) = 1;
    STFS(R(3) + 1480, 1);
    STFS(R(3) + 1484, 0);
    STFS(R(3) + 268, 0);
    gm_set_u16(R(3) + 1488, R(4));
    gm_set_u32(R(3) + 864, R(0));
}

/* 0x8011FEC0: (by use) */
static void ic_8011fec0(GM_CTX) {
}

/* 0x8011FED0: (by use) */
static void ic_8011fed0(GM_CTX) {
    I2_FN(0x8011FED0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x8011FEE8u, hle_fn_8011DA30);
    R(3) = R(31);
    BL(0x8011FEF0u, hle_fn_8011DAB0);
    R(3) = R(31);
    BL(0x8011FEF8u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(0) = 0;
            gm_set_u32(sp + 8, R(0));
            R(3) = R(31);
            R(4) = sp + 8;
            BL(0x8011FF88u, hle_fn_8011EE80);
            if (CMPS(R(3), 0) == 0) {
                R(4) = gm_u32(R(31) + 1560);
                R(3) = 0x802F0000u;
                LFS(1, R(2) - 23380);
                R(0) = 1;
                R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                R(3) = R(3) + 19584;
                LFS(0, R(3) + R(4));
                STFS(R(31) + 1484, 1);
                STFS(R(31) + 1480, 0);
                gm_set_u32(R(31) + 864, R(0));
            } else {
                R(0) = gm_u32(sp + 8);
                if (CMPS(R(0), 0) != 0) {
                    R(0) = 2;
                    gm_set_u32(R(31) + 1472, R(0));
                    R(4) = 0x80370000u;
                    R(3) = R(31) + 916;
                    R(12) = gm_u32(R(31) + 916);
                    R(4) = R(4) + 22264;
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8011FFECu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    return;
                }
            }
        }
    } else {
        LFS(2, R(31) + 1484);
        LFS(1, R(2) - 23208);
        LFS(0, R(2) - 23204);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
        STFS(R(31) + 1484, 1);
        cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            STFS(R(31) + 1484, 0);
        }
        R(3) = R(31);
        R(4) = 0;
        BL(0x8011FF40u, hle_fn_8011EE80);
        if (CMPS(R(3), 0) != 0) {
            R(4) = gm_u32(R(31) + 1560);
            R(3) = 0x802F0000u;
            LFS(1, R(2) - 23264);
            R(0) = 2;
            R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(3) = R(3) + 19616;
            LFS(0, R(3) + R(4));
            STFS(R(31) + 1484, 1);
            STFS(R(31) + 1480, 0);
            gm_set_u32(R(31) + 864, R(0));
        }
    }
    LFS(1, R(31) + 172);
    R(4) = R(31) + 1524;
    LFS(2, R(31) + 176);
    R(3) = gm_u8(R(31) + 911);
    BL(0x80120004u, hle_checkWater__5dBc_cFffUcPf);
    LFS(2, R(2) - 23388);
    LFS(0, R(31) + 1464);
    LFS(1, R(31) + 1524);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[0].d);
    LFS(0, R(31) + 176);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(31) + 916);
        R(4) = 0x80370000u;
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = R(4) + 22456;
        ctx->ctr = R(12);
        { ctx->lr = 0x80120044u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(3) = R(31) + 492;
        R(4) = 0;
        BL(0x80120054u, hle_checkHead__5dBc_cFUl);
        if (CMPS(R(3), 0) != 0) {
            R(3) = R(31);
            BL(0x80120064u, hle_fn_8011EBB0);
        }
    }
}

/* 0x80120080: (by use) */
static void ic_80120080(GM_CTX) {
    LFS(0, R(2) - 23380);
    R(4) = 0;
    LFS(1, R(2) - 23388);
    R(0) = 1;
    STFS(R(3) + 1480, 1);
    STFS(R(3) + 1484, 0);
    STFS(R(3) + 268, 0);
    gm_set_u16(R(3) + 1488, R(4));
    gm_set_u32(R(3) + 864, R(0));
}

/* 0x801200B0: (by use) */
static void ic_801200b0(GM_CTX) {
}

/* 0x801200C0: (by use) */
static void ic_801200c0(GM_CTX) {
    I2_FN(0x801200C0u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80370000u);
    NV_R(31, (R(31) + 21920));
    NV_R(30, R(3));
    BL(0x801200ECu, hle_fn_8011DAB0);
    R(3) = R(30);
    BL(0x801200F4u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(0) = gm_u32(R(30) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(0) = 0;
            gm_set_u32(sp + 8, R(0));
            R(3) = R(30);
            R(4) = sp + 8;
            BL(0x8012018Cu, hle_fn_8011EE80);
            if (CMPS(R(3), 0) == 0) {
                LFS(1, R(2) - 23380);
                R(0) = 1;
                LFS(0, R(2) - 23388);
                STFS(R(30) + 1484, 1);
                STFS(R(30) + 1480, 0);
                gm_set_u32(R(30) + 864, R(0));
            } else {
                R(0) = gm_u32(sp + 8);
                if (CMPS(R(0), 0) != 0) {
                    R(0) = 2;
                    gm_set_u32(R(30) + 1472, R(0));
                    R(3) = R(30) + 916;
                    R(4) = R(31) + 344;
                    R(12) = gm_u32(R(30) + 916);
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x801201DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    return;
                }
            }
        }
    } else {
        LFS(2, R(30) + 1484);
        LFS(1, R(2) - 23200);
        LFS(0, R(2) - 23196);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
        STFS(R(30) + 1484, 1);
        cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            STFS(R(30) + 1484, 0);
        }
        R(3) = R(30);
        R(4) = 0;
        BL(0x8012013Cu, hle_fn_8011EE80);
        if (CMPS(R(3), 0) != 0) {
            R(4) = gm_u32(R(30) + 1560);
            R(3) = 0x802F0000u;
            LFS(2, R(2) - 23192);
            R(0) = 2;
            R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(3) = R(3) + 19616;
            LFS(1, R(2) - 23188);
            LFS(0, R(3) + R(4));
            STFS(R(30) + 1484, 2);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
            gm_set_u32(R(30) + 864, R(0));
            STFS(R(30) + 1480, 0);
        }
    }
    LFS(31, R(30) + 1524);
    R(4) = R(30) + 1524;
    LFS(1, R(30) + 172);
    LFS(2, R(30) + 176);
    R(3) = gm_u8(R(30) + 911);
    BL(0x801201F8u, hle_checkWater__5dBc_cFffUcPf);
    LFS(2, R(2) - 23388);
    LFS(0, R(30) + 1464);
    LFS(1, R(30) + 1524);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[0].d);
    LFS(0, R(30) + 176);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d - ctx->f[2].d);
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[2].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(30) + 916);
        R(3) = R(30) + 916;
        R(4) = R(31) + 536;
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80120234u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[31].d), CR_BIT(ctx, 1))) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(4) = R(31) + 408;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80120258u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(3) = R(30) + 492;
            R(4) = 0;
            BL(0x80120268u, hle_checkHead__5dBc_cFUl);
            if (CMPS(R(3), 0) != 0) {
                R(3) = R(30);
                BL(0x80120278u, hle_fn_8011EBB0);
            }
        }
    }
}

/* 0x801202A0: (by use) */
static void ic_801202a0(GM_CTX) {
    I2_FN(0x801202A0u);
    NV_R(31, R(3));
    R(4) = R(31) + 1524;
    LFS(1, R(3) + 172);
    LFS(2, R(3) + 176);
    R(3) = gm_u8(R(3) + 911);
    BL(0x801202C8u, hle_checkWater__5dBc_cFffUcPf);
    R(0) = gm_u32(R(31) + 1380);
    R(3) = 0;
    LFS(0, R(2) - 23380);
    R(0) = R(0) | 0x80u;
    STFS(R(31) + 232, 0);
    gm_set_u16(R(31) + 1520, R(3));
    gm_set_u32(R(31) + 1528, R(3));
    gm_set_u32(R(31) + 1380, R(0));
}

/* 0x80120300: (by use) */
static void ic_80120300(GM_CTX) {
    R(0) = gm_u32(R(3) + 1380);
    R(0) = R(0) & 0xFFFFFF7Fu;
    gm_set_u32(R(3) + 1380, R(0));
}

/* 0x80120310: (by use) */
static void ic_80120310(GM_CTX) {
    I2_FN(0x80120310u);
    gptr sp = gm_frame_sp;
    R(4) = 0;
    R(5) = 16;
    NV_R(31, R(3));
    R(3) = R(3) + 260;
    BL(0x80120344u, hle_SmoothRotation__FPsss);
    LFS(31, R(31) + 1524);
    R(4) = R(31) + 1524;
    LFS(1, R(31) + 172);
    LFS(2, R(31) + 176);
    R(3) = gm_u8(R(31) + 911);
    BL(0x8012035Cu, hle_checkWater__5dBc_cFffUcPf);
    LFS(1, R(31) + 1524);
    LFS(0, R(2) - 23380);
    ctx->f[31].d = ctx->ps1[31] = frsp(ctx->f[1].d - ctx->f[31].d);
    if ((cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
        R(0) = 2;
        gm_set_u32(R(31) + 1528, R(0));
    } else {
        if (CR_BIT(ctx, 0)) {
            R(0) = 3;
            gm_set_u32(R(31) + 1528, R(0));
        } else {
            R(0) = 1;
            gm_set_u32(R(31) + 1528, R(0));
        }
    }
    LFS(1, R(2) - 23388);
    LFS(0, R(31) + 1464);
    R(3) = gm_u32(R(31) + 1528);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[0].d);
    LFS(0, R(31) + 1524);
    R(0) = R(3) - 2;
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    ctx->f[30].d = ctx->ps1[30] = frsp(ctx->f[0].d - ctx->f[1].d);
    if (CR_BIT(ctx, 1)) {
        if (CMPS(R(3), 1) == 0) {
            R(3) = (uint32_t)(int16_t)gm_u16(R(31) + 1520);
            R(4) = sp + 8;
            R(0) = R(3) + 640;
            gm_set_u16(R(31) + 1520, R(0));
            gm_set_u16(sp + 8, R(0));
            { uint32_t ea_ = R(4) + 0; psq_l(ctx, base, 1, ea_, 1, 3); }
            LFS(0, R(2) - 23288);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[0].d * ctx->f[1].d);
            BL(0x80120434u, hle_SinFIdx__Q24nw4r4mathFf);
            LFS(0, R(2) - 23176);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[30].d + ctx->f[0].d);
            STFS(R(31) + 176, 0);
        }
    } else {
        ctx->f[1].u = ctx->f[30].u;
        LFS(2, R(2) - 23184);
        LFS(3, R(2) - 23400);
        R(3) = R(31) + 176;
        LFS(4, R(2) - 23264);
        BL(0x801203DCu, hle_fn_8015F140);
        LFS(0, R(2) - 23380);
        if ((cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
            LFS(2, R(2) - 23180);
            LFS(0, R(31) + 1464);
            LFS(1, R(31) + 1524);
            ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[0].d);
            LFS(0, R(31) + 176);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
            if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), CR_BIT(ctx, 1))) {
                STFS(R(31) + 176, 1);
            }
        }
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80120450u, hle_checkHead__5dBc_cFUl);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x80120460u, hle_fn_8011EBB0);
    } else {
        R(0) = 0;
        gm_set_u32(sp + 12, R(0));
        R(3) = R(31);
        R(4) = sp + 12;
        BL(0x80120478u, hle_fn_8011EE80);
        if (CMPS(R(3), 0) != 0 && (R(0) = gm_u32(sp + 12), CMPS(R(0), 0) != 0)) {
            R(0) = 2;
            gm_set_u32(R(31) + 1472, R(0));
            R(4) = 0x80370000u;
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(31) + 916);
            R(4) = R(4) + 22264;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x801204B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x801204E0: (by use) */
static void ic_801204e0(GM_CTX) {
    R(5) = gm_u32(R(3) + 1472);
    R(4) = 0x802F0000u;
    LFS(0, R(2) - 23380);
    R(0) = 0;
    R(5) = rotl32(R(5), 2) & 0xFFFFFFFCu;
    R(4) = R(4) + 19696;
    LFS(1, R(4) + R(5));
    STFS(R(3) + 232, 0);
    STFS(R(3) + 236, 1);
    STFS(R(3) + 240, 0);
    gm_set_u16(R(3) + 260, R(0));
}

/* 0x80120510: (by use) */
static void ic_80120510(GM_CTX) {
}

/* 0x80120520: (by use) */
static void ic_80120520(GM_CTX) {
    I2_FN(0x80120520u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80370000u);
    NV_R(31, (R(31) + 21920));
    NV_R(30, R(3));
    R(4) = R(30) + 1524;
    LFS(31, R(3) + 1524);
    LFS(1, R(3) + 172);
    LFS(2, R(3) + 176);
    R(3) = gm_u8(R(3) + 911);
    BL(0x80120560u, hle_checkWater__5dBc_cFffUcPf);
    LFS(3, R(30) + 1524);
    LFS(0, R(2) - 23380);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d - ctx->f[31].d);
    if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
        LFS(2, R(2) - 23388);
        LFS(1, R(30) + 1464);
        LFS(0, R(30) + 176);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d * ctx->f[1].d);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[3].d - ctx->f[1].d);
        cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            STFS(R(30) + 176, 1);
            R(3) = R(30) + 916;
            R(4) = R(31) + 536;
            R(12) = gm_u32(R(30) + 916);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x801205B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(12) + 28);
            ctx->ctr = R(12);
            { ctx->lr = 0x801205C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            return;
        }
    }
    LFS(0, R(30) + 236);
    LFS(1, R(2) - 23380);
    if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), CR_BIT(ctx, 0))) {
        R(0) = gm_u32(R(30) + 1472);
        if (CMPS(R(0), 2) == 0) {
            ctx->f[4].u = ctx->f[1].u;
            LFS(2, R(2) - 23172);
            LFS(3, R(2) - 23180);
            R(3) = R(30) + 236;
            BL(0x801205F8u, hle_fn_8015F140);
        } else {
            ctx->f[4].u = ctx->f[1].u;
            LFS(2, R(2) - 23168);
            LFS(3, R(2) - 23388);
            R(3) = R(30) + 236;
            BL(0x80120610u, hle_fn_8015F140);
        }
        LFS(0, R(2) - 23340);
        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
            LFS(0, R(2) - 23380);
            STFS(R(30) + 236, 0);
        }
    }
    R(3) = R(30);
    BL(0x8012062Cu, hle_UpdateObjectPosBasedOnSpeedValues_real);
    LFS(1, R(30) + 236);
    LFS(0, R(2) - 23380);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(30) + 1472);
        if (CMPS(R(0), 0) != 0 && CMPS(R(0), 2) != 0) {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(4) = R(31) + 408;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80120688u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(12) = gm_u32(R(30) + 916);
            R(3) = R(30) + 916;
            R(4) = R(31) + 472;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x8012066Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    } else {
        R(0) = gm_u32(R(30) + 4);
        R(0) = rotl32(R(0), 16) & 0x3u;
        if (CMPU(R(0), 0x2u) != 0 && (LFS(31, R(30) + 176), R(3) = R(30) + 492, BL(0x801206A8u, hle_checkFoot__5dBc_cFv), CMPS(R(3), 0) != 0)) {
            R(0) = gm_u32(R(30) + 628);
            R(0) = R(0) & 0x200000u;
            if (CMPS(R(0), 0) != 0) {
                STFS(R(30) + 176, 31);
            } else {
                R(0) = 0;
                gm_set_u32(sp + 8, R(0));
                R(3) = R(30);
                R(4) = sp + 8;
                BL(0x801206D8u, hle_fn_8011EE80);
                if (CMPS(R(3), 0) != 0 && (R(0) = gm_u32(sp + 8), CMPS(R(0), 0) != 0)) {
                    R(3) = R(30);
                    BL(0x801206F4u, hle_fn_8011EBB0);
                }
            }
        }
    }
}

/* 0x80120720: (by use) */
static void ic_80120720(GM_CTX) {
    I2_FN(0x80120720u);
    NV_R(31, R(3));
    BL(0x80120738u, hle_fn_8011DCE0);
    R(4) = 0;
    gm_set_u32(R(3) + 44, R(4));
    LFS(1, R(2) - 23164);
    R(0) = 1;
    LFS(0, R(2) - 23380);
    STFS(R(31) + 1480, 1);
    STFS(R(31) + 1484, 0);
    gm_set_u16(R(31) + 1488, R(4));
    gm_set_u32(R(31) + 864, R(0));
}

/* 0x80120770: (by use) */
static void ic_80120770(GM_CTX) {
}

/* 0x80120780: (by use) */
static void ic_80120780(GM_CTX) {
    I2_FN(0x80120780u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80120798u, hle_fn_8011DCE0);
    R(3) = R(31);
    BL(0x801207A0u, hle_fn_8011DAB0);
    R(3) = R(31);
    BL(0x801207A8u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(0) = 0;
            gm_set_u32(sp + 8, R(0));
            R(3) = R(31);
            R(4) = sp + 8;
            BL(0x80120828u, hle_fn_8011EE80);
            if (CMPS(R(3), 0) == 0) {
                R(4) = gm_u32(R(31) + 1560);
                R(3) = 0x802F0000u;
                LFS(1, R(2) - 23380);
                R(0) = 1;
                R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                R(3) = R(3) + 19600;
                LFS(0, R(3) + R(4));
                STFS(R(31) + 1484, 1);
                STFS(R(31) + 1480, 0);
                gm_set_u32(R(31) + 864, R(0));
            } else {
                R(0) = gm_u32(sp + 8);
                if (CMPS(R(0), 0) != 0) {
                    LFS(1, R(2) - 23156);
                    LFS(0, R(2) - 23380);
                    STFS(R(31) + 268, 1);
                    STFS(R(31) + 1484, 0);
                }
            }
        }
    } else {
        LFS(2, R(31) + 1484);
        LFS(1, R(2) - 23208);
        LFS(0, R(2) - 23160);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
        STFS(R(31) + 1484, 1);
        cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            STFS(R(31) + 1484, 0);
        }
        R(3) = R(31);
        R(4) = 0;
        BL(0x801207F0u, hle_fn_8011EE80);
        if (CMPS(R(3), 0) != 0) {
            LFS(1, R(2) - 23160);
            R(0) = 2;
            LFS(0, R(2) - 23180);
            STFS(R(31) + 1484, 1);
            STFS(R(31) + 1480, 0);
            gm_set_u32(R(31) + 864, R(0));
        }
    }
    LFS(1, R(31) + 172);
    R(4) = R(31) + 1524;
    LFS(2, R(31) + 176);
    R(3) = gm_u8(R(31) + 911);
    BL(0x8012088Cu, hle_checkWater__5dBc_cFffUcPf);
    LFS(2, R(2) - 23388);
    LFS(0, R(31) + 1464);
    LFS(1, R(31) + 1524);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[0].d);
    LFS(0, R(31) + 176);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        STFS(R(31) + 176, 1);
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x801208C0u, hle_checkHead__5dBc_cFUl);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x801208D0u, hle_fn_8011EBB0);
    } else {
        R(0) = gm_u32(R(31) + 1500);
        if (CMPS(R(0), 0) != 0) {
            R(12) = gm_u32(R(31) + 916);
            R(4) = 0x80370000u;
            R(3) = R(31) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = R(4) + 22584;
            ctx->ctr = R(12);
            { ctx->lr = 0x801208FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80120910: (by use) */
static void ic_80120910(GM_CTX) {
    R(6) = 768;
    R(5) = 1536;
    R(4) = 0;
    R(0) = 1;
    gm_set_u16(R(3) + 1508, R(6));
    gm_set_u16(R(3) + 1504, R(5));
    gm_set_u16(R(3) + 1506, R(4));
    gm_set_u32(R(3) + 864, R(0));
}

/* 0x80120940: (by use) */
static void ic_80120940(GM_CTX) {
}

/* 0x80120950: (by use) */
static void ic_80120950(GM_CTX) {
    I2_FN(0x80120950u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    BL(0x80120968u, hle_fn_8011DAB0);
    R(3) = R(31);
    BL(0x80120970u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(0) = gm_u32(R(31) + 864);
    if (CMPS(R(0), 1) != 0) {
        if (CMPS(R(0), 2) == 0) {
            R(0) = 0;
            gm_set_u32(sp + 8, R(0));
            R(3) = R(31);
            R(4) = sp + 8;
            BL(0x80120A00u, hle_fn_8011EE80);
            if (CMPS(R(3), 0) == 0) {
                R(4) = gm_u32(R(31) + 1560);
                R(3) = 0x802F0000u;
                LFS(1, R(2) - 23380);
                R(0) = 1;
                R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                R(3) = R(3) + 19584;
                LFS(0, R(3) + R(4));
                STFS(R(31) + 1484, 1);
                STFS(R(31) + 1480, 0);
                gm_set_u32(R(31) + 864, R(0));
            } else {
                R(0) = gm_u32(sp + 8);
                if (CMPS(R(0), 0) != 0) {
                    LFS(1, R(2) - 23156);
                    LFS(0, R(2) - 23380);
                    STFS(R(31) + 268, 1);
                    STFS(R(31) + 1484, 0);
                }
            }
        }
    } else {
        LFS(2, R(31) + 1484);
        LFS(1, R(2) - 23152);
        LFS(0, R(2) - 23264);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d);
        STFS(R(31) + 1484, 1);
        cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            STFS(R(31) + 1484, 0);
        }
        R(3) = R(31);
        R(4) = 0;
        BL(0x801209B8u, hle_fn_8011EE80);
        if (CMPS(R(3), 0) != 0) {
            R(4) = gm_u32(R(31) + 1560);
            R(3) = 0x802F0000u;
            LFS(1, R(2) - 23264);
            R(0) = 2;
            R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(3) = R(3) + 19616;
            LFS(0, R(3) + R(4));
            STFS(R(31) + 1484, 1);
            STFS(R(31) + 1480, 0);
            gm_set_u32(R(31) + 864, R(0));
        }
    }
    LFS(1, R(31) + 172);
    R(4) = R(31) + 1524;
    LFS(2, R(31) + 176);
    R(3) = gm_u8(R(31) + 911);
    BL(0x80120A64u, hle_checkWater__5dBc_cFffUcPf);
    LFS(2, R(2) - 23388);
    LFS(0, R(31) + 1464);
    LFS(1, R(31) + 1524);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[0].d);
    LFS(0, R(31) + 176);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2)) {
        STFS(R(31) + 176, 1);
    }
    R(3) = R(31) + 492;
    R(4) = 0;
    BL(0x80120A98u, hle_checkHead__5dBc_cFUl);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(31);
        BL(0x80120AA8u, hle_fn_8011EBB0);
    }
}

/* 0x80120AC0: (by use) */
static void ic_80120ac0(GM_CTX) {
    I2_FN(0x80120AC0u);
    LFS(0, R(2) - 23380);
    R(0) = 120;
    NV_R(31, R(3));
    gm_set_u32(R(3) + 1540, R(0));
    STFS(R(3) + 232, 0);
    STFS(R(3) + 236, 0);
    STFS(R(3) + 240, 0);
    R(3) = R(3) + 328;
    BL(0x80120AF4u, hle_ActivePhysics_AddToList);
    R(0) = gm_u32(R(31) + 1364);
    R(0) = R(0) | 0x80000000u;
    gm_set_u32(R(31) + 1364, R(0));
}

/* 0x80120B20: (by use) */
static void ic_80120b20(GM_CTX) {
    R(4) = gm_u32(R(3) + 1364);
    R(0) = 0;
    gm_set_u32(R(3) + 1500, R(0));
    R(0) = R(4) & 0x7FFFFFFFu;
    gm_set_u32(R(3) + 1364, R(0));
}

/* 0x80120B40: (by use) */
static void ic_80120b40(GM_CTX) {
    I2_FN(0x80120B40u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 1540);
    { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
    CR0(ctx, R(0));
    gm_set_u32(R(3) + 1540, R(0));
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(2) - 23380);
        R(4) = 0x80370000u;
        STFS(R(3) + 232, 0);
        R(4) = R(4) + 22712;
        STFS(R(3) + 236, 0);
        STFS(R(3) + 240, 0);
        { uint32_t ea_ = R(3) + 916; R(12) = gm_u32(ea_); R(3) = ea_; }
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80120B98u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        if (CMPS(R(0), 40) == 0) {
            R(0) = 1;
            gm_set_u32(R(3) + 1500, R(0));
        }
    }
    R(0) = (uint32_t)-1;
    gm_set_u32(sp + 8, R(0));
    R(3) = R(30);
    R(4) = sp + 8;
    BL(0x80120BC0u, hle_fn_8011EDA0);
    if (CMPS(R(3), 0) != 0) {
        R(3) = 2;
        BL(0x80120BD0u, hle_rndInt__8dGameComFUl);
        R(5) = gm_u32(sp + 8);
        R(4) = R(3);
        R(3) = R(30);
        BL(0x80120BE0u, hle_fn_8011EB00);
    } else {
        LFS(2, R(30) + 568);
        LFS(1, R(30) + 172);
        LFS(0, R(2) - 23380);
        ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
        cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
        R(6) = ctx->cr;
        R(3) = gm_u32(R(2) - 23144);
        R(6) = rotl32(R(6), 1) & 0x1u;
        R(5) = gm_u32(R(2) - 23140);
        gm_set_u32(sp + 16, R(3));
        R(0) = rotl32(R(6), 2) & 0x3FCu;
        R(4) = sp + 16;
        NV_R(31, R(6));
        gm_set_u32(sp + 20, R(5));
        R(3) = R(30) + 492;
        R(4) = R(4) + R(0);
        BL(0x80120C28u, hle_checkWallEnm__5dBc_cFPf);
        R(0) = R(31) ^ 0x1u;
        R(4) = sp + 16;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(30) + 492;
        R(4) = R(4) + R(0);
        BL(0x80120C40u, hle_checkWallEnm__5dBc_cFPf);
        LFS(31, R(30) + 176);
        R(3) = R(30) + 492;
        BL(0x80120C4Cu, hle_checkFoot__5dBc_cFv);
        STFS(R(30) + 176, 31);
    }
}

/* 0x80120C70: (by use) */
static void ic_80120c70(GM_CTX) {
    I2_FN(0x80120C70u);
    NV_R(31, R(3));
    BL(0x80120C88u, hle_fn_8011DCE0);
    LFS(0, R(31) + 176);
    R(3) = R(31) + 916;
    STFS(R(31) + 1532, 0);
    R(12) = gm_u32(R(31) + 916);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ctx->lr = 0x80120CA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(4) = 0x80370000u;
    R(4) = R(4) + 22648;
    R(12) = gm_u32(R(12) + 20);
    ctx->ctr = R(12);
    { ctx->lr = 0x80120CBCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    if (CMPS(R(3), 0) != 0) {
        LFS(0, R(2) - 23292);
        STFS(R(31) + 276, 0);
    } else {
        LFS(0, R(2) - 23232);
        STFS(R(31) + 276, 0);
    }
}

/* 0x80120CF0: (by use) */
static void ic_80120cf0(GM_CTX) {
    I2_FN(0x80120CF0u);
    R(0) = gm_u32(R(3) + 1396);
    R(0) = R(0) & 0xBFFFFFFFu;
    gm_set_u32(R(3) + 1396, R(0));
    BL(0x80120D0Cu, hle_fn_8011DCE0);
    R(0) = 0;
    gm_set_u32(R(3) + 44, R(0));
}

/* 0x80120D30: (by use) */
static void ic_80120d30(GM_CTX) {
    I2_FN(0x80120D30u);
    gptr sp = gm_frame_sp;
    NV_R(31, 0x80370000u);
    NV_R(31, (R(31) + 21920));
    NV_R(29, R(3));
    R(3) = R(3) + 328;
    BL(0x80120D64u, hle_ActivePhysics_AddToList);
    R(3) = R(29);
    BL(0x80120D6Cu, hle_HandleYSpeed);
    R(3) = R(29);
    BL(0x80120D74u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(29);
    BL(0x80120D7Cu, hle_fn_8011DCE0);
    LFS(2, R(29) + 568);
    LFS(1, R(29) + 172);
    LFS(0, R(2) - 23380);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d - ctx->f[2].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    R(6) = ctx->cr;
    R(3) = gm_u32(R(2) - 23136);
    R(6) = rotl32(R(6), 1) & 0x1u;
    R(5) = gm_u32(R(2) - 23132);
    gm_set_u32(sp + 24, R(3));
    R(0) = rotl32(R(6), 2) & 0x3FCu;
    R(4) = sp + 24;
    NV_R(30, R(6));
    gm_set_u32(sp + 28, R(5));
    R(3) = R(29) + 492;
    R(4) = R(4) + R(0);
    BL(0x80120DC0u, hle_checkWallEnm__5dBc_cFPf);
    R(0) = R(30) ^ 0x1u;
    R(4) = sp + 24;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(29) + 492;
    R(4) = R(4) + R(0);
    BL(0x80120DD8u, hle_checkWallEnm__5dBc_cFPf);
    R(3) = R(29) + 492;
    BL(0x80120DE0u, hle_checkFootEnm__5dBc_cFv);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(29) + 176);
        R(3) = R(29);
        LFS(0, R(29) + 1532);
        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[0].d);
        ctx->f[0].u = ctx->f[0].u & ~0x8000000000000000ull;
        ctx->f[31].d = frsp(ctx->f[0].d);
        BL(0x80120E04u, hle_GetObjectParent);
        R(0) = gm_u32(R(3) + 1276);
        R(0) = R(0) & 0x20000u;
        if (CMPS(R(0), 0) == 0 && (LFS(0, R(2) - 23312), cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2))), !CR_BIT(ctx, 2))) {
            LFS(0, R(2) - 23128);
            cr_fcmp(ctx, 0, ctx->f[31].d, ctx->f[0].d);
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                NV_R(30, gm_u32(R(13) - 22816));
                R(3) = sp + 16;
                R(4) = R(29) + 172;
                BL(0x80120E84u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
                R(3) = R(30);
                R(5) = sp + 16;
                R(4) = 623;
                R(6) = 0;
                BL(0x80120E98u, hle_startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul);
            }
            LFS(0, R(2) - 23380);
            R(3) = R(29) + 916;
            STFS(R(29) + 236, 0);
            R(4) = R(31) + 856;
            R(12) = gm_u32(R(29) + 916);
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80120EB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            R(3) = 2;
            BL(0x80120E28u, hle_rndInt__8dGameComFUl);
            NV_R(31, R(3));
            R(4) = R(29);
            R(3) = sp + 32;
            BL(0x80120E38u, hle_Actor_GetVec3WithValuesAdded);
            R(3) = gm_u32(R(13) - 22848);
            R(4) = sp + 32;
            R(5) = R(31) & 0xFFu;
            R(6) = 1;
            R(7) = 0;
            BL(0x80120E50u, hle_createUpCoin__11dActorMng_cFRC7mVec3_cUcUcUc);
            R(3) = R(29);
            R(4) = R(31) ^ 0x1u;
            R(5) = (uint32_t)-1;
            BL(0x80120E60u, hle_fn_8011EB00);
        }
    } else {
        LFS(0, R(2) - 23380);
        R(4) = sp + 8;
        STFS(sp + 8, 0);
        LFS(2, R(2) - 23124);
        LFS(1, R(29) + 1464);
        LFS(0, R(29) + 176);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[1].d);
        LFS(1, R(29) + 172);
        R(3) = gm_u8(R(29) + 911);
        ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d + ctx->f[2].d);
        BL(0x80120EE8u, hle_checkWater__5dBc_cFffUcPf);
        if (CMPS(R(3), 1) == 0) {
            LFS(0, R(2) - 23380);
            R(3) = R(29);
            STFS(R(29) + 232, 0);
            R(4) = sp + 44;
            LFS(1, R(29) + 172);
            LFS(2, sp + 8);
            LFS(0, R(2) - 23236);
            STFS(sp + 44, 1);
            LFS(1, R(2) - 23400);
            STFS(sp + 48, 2);
            STFS(sp + 52, 0);
            R(12) = gm_u32(R(29) + 96);
            R(12) = gm_u32(R(12) + 200);
            ctx->ctr = R(12);
            { ctx->lr = 0x80120F2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(29) + 916);
            R(3) = R(29) + 916;
            R(4) = R(31) + 920;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x80120F44u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            if (CMPS(R(3), 3) == 0) {
                LFS(0, R(2) - 23380);
                R(3) = R(29);
                STFS(R(29) + 232, 0);
                BL(0x80120F60u, hle_fn_8011F430);
                R(12) = gm_u32(R(29) + 916);
                R(3) = R(29) + 916;
                R(4) = R(31) + 984;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x80120F78u; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                if (CMPS(R(3), 4) == 0) {
                    LFS(0, R(2) - 23380);
                    R(3) = R(29);
                    STFS(R(29) + 232, 0);
                    BL(0x80120F94u, hle_fn_8011F520);
                    R(12) = gm_u32(R(29) + 916);
                    R(3) = R(29) + 916;
                    R(4) = R(31) + 984;
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80120FACu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
    }
}

/* 0x80120FD0: (by use) */
static void ic_80120fd0(GM_CTX) {
    I2_FN(0x80120FD0u);
    NV_R(31, R(3));
    BL(0x80120FE8u, hle_fn_8011DCE0);
    R(0) = 1;
    gm_set_u32(R(3) + 44, R(0));
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(R(3) + 4, R(0));
    BL(0x80120FFCu, hle_doSomethingCool5__11freezeMgr_c);
    LFS(1, R(31) + 236);
    R(5) = 0;
    LFS(0, R(2) - 23120);
    R(3) = 1032;
    R(4) = gm_u32(R(31) + 1544);
    R(0) = 30;
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d * ctx->f[0].d);
    LFS(2, R(2) - 23216);
    LFS(1, R(2) - 23380);
    R(4) = R(4) & 0xFFFFFFFCu;
    gm_set_u32(R(31) + 1500, R(5));
    gm_set_u32(R(31) + 1544, R(4));
    gm_set_u32(R(31) + 1328, R(3));
    STFS(R(31) + 284, 2);
    STFS(R(31) + 244, 1);
    STFS(R(31) + 236, 0);
    gm_set_u16(R(31) + 260, R(5));
    gm_set_u32(R(31) + 1540, R(0));
}

/* 0x80121060: (by use) */
static void ic_80121060(GM_CTX) {
    R(5) = gm_u32(R(3) + 376);
    R(4) = (uint32_t)-177;
    R(6) = 0;
    R(0) = (uint32_t)-1;
    R(4) = R(5) &R(4);
    gm_set_u8(R(3) + 373, R(6));
    gm_set_u32(R(3) + 376, R(4));
    gm_set_u8(R(3) + 909, R(0));
}

/* 0x80121090: (by use) */
static void ic_80121090(GM_CTX) {
    I2_FN(0x80121090u);
    LFS(1, R(2) - 23380);
    NV_R(31, R(3));
    LFS(0, R(3) + 236);
    LFS(31, R(3) + 176);
    if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d), CR_BIT(ctx, 0))) {
        ctx->f[4].u = ctx->f[1].u;
        LFS(2, R(2) - 23116);
        LFS(3, R(2) - 23388);
        R(3) = R(3) + 236;
        BL(0x801210D4u, hle_fn_8015F140);
        LFS(0, R(2) - 23112);
        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
            LFS(0, R(2) - 23380);
            STFS(R(31) + 236, 0);
        }
    }
    R(3) = R(31);
    BL(0x801210F0u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x801210F8u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    LFS(0, R(31) + 236);
    LFS(1, R(2) - 23380);
    R(3) = gm_u32(R(31) + 1540);
    cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[1].d);
    R(0) = R(3) - 1;
    gm_set_u32(R(31) + 1540, R(0));
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
    if (CR_BIT(ctx, 2) && (LFS(2, R(31) + 232), LFS(0, R(31) + 284), ctx->f[2].u = ctx->f[2].u & ~0x8000000000000000ull, ctx->f[2].d = frsp(ctx->f[2].d), (cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[0].d), CR_BIT(ctx, 0)))) {
        R(5) = 0x80120000u;
        R(0) = 0;
        R(5) = R(5) - 5632;
        gm_set_u8(R(31) + 373, R(0));
        R(4) = 0x80370000u;
        R(3) = R(31) + 916;
        gm_set_u32(R(31) + 388, R(5));
        R(4) = R(4) + 22328;
        STFS(R(31) + 232, 1);
        R(12) = gm_u32(R(31) + 916);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80121164u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 916);
        R(3) = R(31) + 916;
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        { ctx->lr = 0x80121178u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        R(3) = R(31) + 492;
        BL(0x80121184u, hle_checkFoot__5dBc_cFv);
        if (CMPS(R(3), 0) != 0) {
            STFS(R(31) + 176, 31);
        }
        R(3) = R(31) + 492;
        R(4) = 0;
        BL(0x8012119Cu, hle_checkWall__5dBc_cFPf);
        if (CMPS(R(3), 0) != 0) {
            R(0) = gm_u8(R(31) + 840);
            R(3) = R(31);
            R(5) = gm_u8(R(31) + 909);
            R(4) = R(0) ^ 0x1u;
            R(5) = (uint32_t)(int8_t)R(5);
            BL(0x801211BCu, hle_fn_8011EB00);
        }
    }
}

/* 0x801211E0: (by use) */
static void ic_801211e0(GM_CTX) {
    I2_FN(0x801211E0u);
    NV_R(31, R(3));
    BL(0x801211F8u, hle_fn_8011DCE0);
    R(0) = 1;
    gm_set_u32(R(3) + 44, R(0));
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(R(3) + 4, R(0));
    BL(0x8012120Cu, hle_doSomethingCool5__11freezeMgr_c);
    LFS(1, R(31) + 236);
    R(5) = 0;
    LFS(0, R(2) - 23112);
    R(4) = 8;
    R(3) = gm_u32(R(31) + 1544);
    R(0) = 30;
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[0].d);
    LFS(3, R(2) - 23108);
    LFS(2, R(2) - 23380);
    R(3) = R(3) & 0xFFFFFFFCu;
    LFS(0, R(2) - 23104);
    gm_set_u32(R(31) + 1500, R(5));
    gm_set_u32(R(31) + 1328, R(4));
    gm_set_u32(R(31) + 1544, R(3));
    STFS(R(31) + 284, 3);
    STFS(R(31) + 244, 2);
    STFS(R(31) + 236, 1);
    STFS(R(31) + 180, 0);
    gm_set_u16(R(31) + 260, R(5));
    gm_set_u32(R(31) + 1540, R(0));
}

/* 0x80121270: (by use) */
static void ic_80121270(GM_CTX) {
}

/* 0x80121280: (by use) */
static void ic_80121280(GM_CTX) {
    I2_FN(0x80121280u);
    gptr sp = gm_frame_sp;
    LFS(4, R(2) - 23380);
    NV_R(31, R(3));
    LFS(0, R(3) + 236);
    if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[4].d), CR_BIT(ctx, 0))) {
        LFS(1, R(2) - 23100);
        R(3) = R(3) + 236;
        LFS(2, R(2) - 23180);
        LFS(3, R(2) - 23188);
        BL(0x801212B8u, hle_fn_8015F140);
        LFS(0, R(2) - 23112);
        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0))) {
            LFS(0, R(2) - 23100);
            STFS(R(31) + 236, 0);
        }
    }
    R(3) = R(31);
    BL(0x801212D4u, hle_HandleXSpeed);
    R(3) = R(31);
    BL(0x801212DCu, hle_UpdateObjectPosBasedOnSpeedValues_real);
    LFS(0, R(2) - 23380);
    R(4) = sp + 8;
    STFS(sp + 8, 0);
    LFS(1, R(31) + 172);
    LFS(2, R(31) + 176);
    R(3) = gm_u8(R(31) + 911);
    BL(0x801212F8u, hle_checkWater__5dBc_cFffUcPf);
    if (CMPS(R(3), 0) == 0 && (LFS(2, R(31) + 176), LFS(1, R(31) + 1464), LFS(0, sp + 8), ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[2].d + ctx->f[1].d), (cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 0)))) {
        R(3) = R(31);
        BL(0x80121320u, hle_GetObjectParent);
        if (CMPS(R(3), 0) != 0) {
            BL(0x8012132Cu, hle_Delete__7fBase_cFv);
        }
    } else {
        LFS(1, R(31) + 232);
        LFS(0, R(2) - 23112);
        ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
        ctx->f[1].d = frsp(ctx->f[1].d);
        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 1)) && (R(3) = R(31) + 492, R(4) = 0, BL(0x80121354u, hle_checkWall__5dBc_cFPf), CMPS(R(3), 0) != 0)) {
            R(0) = gm_u8(R(31) + 840);
            R(3) = R(31);
            R(5) = gm_u8(R(31) + 909);
            R(4) = R(0) ^ 0x1u;
            R(5) = (uint32_t)(int8_t)R(5);
            BL(0x80121374u, hle_fn_8011EB00);
        }
    }
}

/* 0x80121390: (by use) */
static void ic_80121390(GM_CTX) {
    I2_FN(0x80121390u);
    NV_R(31, R(3));
    BL(0x801213A8u, hle_fn_8011DCE0);
    R(0) = 1;
    gm_set_u32(R(3) + 44, R(0));
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(R(3) + 4, R(0));
    BL(0x801213BCu, hle_doSomethingCool5__11freezeMgr_c);
    R(0) = 0;
    gm_set_u32(R(31) + 1500, R(0));
    R(3) = R(31);
    BL(0x801213CCu, hle_fn_8011D590);
    LFS(3, R(2) - 23388);
    R(6) = 9;
    LFS(1, R(31) + 1464);
    R(4) = 2;
    LFS(0, R(31) + 1460);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[3].d * ctx->f[1].d);
    LFS(1, R(2) - 23400);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d * ctx->f[0].d);
    R(5) = gm_u32(R(31) + 376);
    R(3) = gm_u32(R(31) + 1380);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d + ctx->f[2].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[0].d);
    R(0) = gm_u32(R(31) + 1476);
    R(5) = R(5) & 0xFFFFFFDFu;
    R(3) = R(3) | 0x900000u;
    gm_set_u8(R(31) + 373, R(6));
    gm_set_u32(R(31) + 376, R(5));
    STFS(R(31) + 364, 0);
    STFS(R(31) + 368, 2);
    gm_set_u32(R(31) + 1324, R(4));
    gm_set_u32(R(31) + 1380, R(3));
    gm_set_u8(R(31) + 644, R(0));
}

/* 0x80121440: (by use) */
static void ic_80121440(GM_CTX) {
    I2_FN(0x80121440u);
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1476);
    BL(0x8012145Cu, hle_getPlayer__9daPyMng_cFi);
    R(4) = R(31);
    BL(0x80121464u, hle_fn_8012E510);
    R(4) = gm_u32(R(31) + 300);
    R(3) = R(31);
    R(0) = gm_u32(R(31) + 376);
    R(4) = R(4) & 0xFFFFFFFCu;
    gm_set_u32(R(31) + 300, R(4));
    R(0) = R(0) | 0x20u;
    gm_set_u32(R(31) + 376, R(0));
    BL(0x80121484u, hle_fn_8011D450);
}

/* 0x801214A0: (by use) */
static void ic_801214a0(GM_CTX) {
    I2_FN(0x801214A0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 1476);
    BL(0x801214C4u, hle_getPlayer__9daPyMng_cFi);
    NV_R(30, R(3));
    R(3) = R(31);
    NV_R(29, 3);
    BL(0x801214D4u, hle_fn_8011EC10);
    if (CMPS(R(3), 0) != 0) {
        LFS(1, R(31) + 180);
        LFS(0, R(2) - 23380);
        cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        if (CR_BIT(ctx, 2)) {
            NV_R(29, 1);
        } else {
            NV_R(29, 2);
        }
    }
    R(0) = gm_u32(R(31) + 300);
    gm_set_u8(R(31) + 487, R(29));
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    gm_set_u8(R(31) + 721, R(29));
    gm_set_u8(R(31) + 1341, R(29));
    if (!(CR_BIT(ctx, 2))) {
        R(5) = gm_u8(R(31) + 304);
        R(4) = 0x80370000u;
        LFS(0, R(2) - 23232);
        R(3) = R(31) + 916;
        R(0) = gm_u32(R(31) + 1476);
        R(4) = R(4) + 23032;
        gm_set_u8(R(31) + 840, R(5));
        STFS(R(31) + 276, 0);
        gm_set_u8(R(31) + 909, R(0));
        R(12) = gm_u32(R(31) + 916);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80121548u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        LFS(3, R(30) + 196);
        LFS(0, R(2) - 23380);
        LFS(1, R(30) + 204);
        LFS(2, R(30) + 200);
        cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d);
        STFS(sp + 20, 2);
        STFS(sp + 16, 3);
        STFS(sp + 24, 1);
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
        R(0) = ctx->cr;
        R(3) = R(31);
        R(0) = rotl32(R(0), 3) & 0x1u;
        R(0) = cntlzw(R(0));
        NV_R(29, rotl32(R(0), 27) & 0xFFu);
        BL(0x80121588u, hle_GetObjectParent);
        R(3) = R(31);
        BL(0x80121590u, hle_fn_8011DCE0);
        R(3) = R(30);
        R(4) = 70;
        BL(0x8012159Cu, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) != 0 || (LFS(1, sp + 20), LFS(0, R(2) - 23380), (cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 1)))) {
            LFS(0, R(2) - 23304);
            R(3) = R(31) + 492;
            STFS(R(31) + 236, 0);
            R(4) = 0;
            BL(0x801215C8u, hle_checkHead__5dBc_cFUl);
            LFS(0, R(2) - 23380);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            STFS(R(31) + 236, 0);
            if (!(CR_BIT(ctx, 2))) {
                R(0) = R(29) ^ 0x1u;
                gm_set_u8(R(31) + 840, R(0));
                R(5) = gm_u32(R(31) + 1476);
                R(3) = R(31);
                R(4) = R(29);
                BL(0x801215F0u, hle_fn_8011EB00);
                return;
            } else {
                R(0) = 0;
                gm_set_u32(sp + 12, R(0));
                R(3) = R(31);
                R(4) = sp + 12;
                BL(0x80121608u, hle_fn_8011EE80);
                if (CMPS(R(3), 0) != 0 && (R(0) = gm_u32(sp + 12), CMPS(R(0), 0) != 0)) {
                    R(5) = gm_u32(R(31) + 1476);
                    R(3) = R(31);
                    R(4) = R(29);
                    BL(0x8012162Cu, hle_fn_8011EB00);
                    return;
                }
            }
        }
        R(3) = R(30);
        R(4) = 70;
        BL(0x8012163Cu, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) == 0) {
            R(3) = R(31) + 492;
            R(4) = sp + 16;
            BL(0x80121650u, hle_checkWall__5dBc_cFPf);
            if (CMPS(R(3), 0) != 0) {
                R(0) = gm_u32(R(31) + 1476);
                R(3) = R(29) ^ 0x1u;
                gm_set_u8(R(31) + 840, R(3));
                R(4) = 0x80370000u;
                R(3) = R(31) + 916;
                gm_set_u8(R(31) + 909, R(0));
                R(4) = R(4) + 23096;
                R(12) = gm_u32(R(31) + 916);
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x80121684u; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                R(0) = 0;
                gm_set_u32(sp + 8, R(0));
                R(3) = R(31);
                R(4) = R(29);
                R(5) = sp + 8;
                BL(0x801216A0u, hle_fn_8011EFE0);
                if (CMPS(R(3), 0) != 0 && (R(0) = gm_u32(sp + 8), CMPS(R(0), 0) != 0)) {
                    R(0) = gm_u32(R(31) + 1476);
                    R(3) = R(29) ^ 0x1u;
                    gm_set_u8(R(31) + 840, R(3));
                    R(4) = 0x80370000u;
                    R(3) = R(31) + 916;
                    gm_set_u8(R(31) + 909, R(0));
                    R(4) = R(4) + 23096;
                    R(12) = gm_u32(R(31) + 916);
                    R(12) = gm_u32(R(12) + 24);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x801216E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
        }
    }
}

/* 0x80121700: (by use) */
static void ic_80121700(GM_CTX) {
    R(0) = gm_u8(R(3) + 840);
    R(6) = 0;
    LFS(1, R(3) + 180);
    R(4) = R(2) - 23096;
    LFS(0, R(2) - 23088);
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(2, R(2) - 23380);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    LFS(1, R(4) + R(0));
    R(5) = gm_u32(R(3) + 1328);
    gm_set_u32(R(3) + 1176, R(6));
    R(0) = R(5) | 0x1000u;
    gm_set_u32(R(3) + 1328, R(0));
    STFS(R(3) + 232, 1);
    STFS(R(3) + 236, 2);
    STFS(R(3) + 240, 2);
    if (CR_BIT(ctx, 1)) {
        STFS(R(3) + 180, 0);
    }
    LFS(0, R(2) - 23232);
    STFS(R(3) + 276, 0);
}

/* 0x80121760: (by use) */
static void ic_80121760(GM_CTX) {
    I2_FN(0x80121760u);
    NV_R(30, R(3));
    BL(0x8012177Cu, hle_fn_8011DCE0);
    NV_R(31, 0);
    gm_set_u32(R(3) + 44, R(31));
    R(0) = gm_u32(R(3) + 8);
    gm_set_u32(R(3) + 4, R(0));
    BL(0x80121790u, hle_doSomethingCool5__11freezeMgr_c);
    R(0) = (uint32_t)-1;
    gm_set_u8(R(30) + 373, R(31));
    gm_set_u8(R(30) + 909, R(0));
}

/* 0x801217C0: (by use) */
static void ic_801217c0(GM_CTX) {
    I2_FN(0x801217C0u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x801217DCu, hle_HandleYSpeed);
    R(3) = R(30);
    BL(0x801217E4u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(30);
    BL(0x801217ECu, hle_GetObjectParent);
    R(3) = R(30);
    BL(0x801217F4u, hle_fn_8011DCE0);
    LFS(0, R(2) - 23380);
    NV_R(31, R(3));
    STFS(sp + 8, 0);
    R(4) = sp + 8;
    LFS(2, R(2) - 23124);
    LFS(1, R(30) + 1464);
    LFS(0, R(30) + 176);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[1].d);
    LFS(1, R(30) + 172);
    R(3) = gm_u8(R(30) + 911);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d + ctx->f[2].d);
    BL(0x80121824u, hle_checkWater__5dBc_cFffUcPf);
    if (CMPS(R(3), 1) == 0) {
        R(3) = 0x80120000u;
        R(0) = 0;
        R(3) = R(3) - 5632;
        gm_set_u32(R(30) + 388, R(3));
        LFS(0, R(2) - 23236);
        R(3) = R(30);
        gm_set_u8(R(30) + 373, R(0));
        R(0) = 1;
        R(4) = sp + 12;
        LFS(1, R(2) - 23400);
        gm_set_u32(R(31) + 20, R(0));
        LFS(2, R(30) + 172);
        LFS(3, sp + 8);
        STFS(sp + 12, 2);
        STFS(sp + 16, 3);
        STFS(sp + 20, 0);
        R(12) = gm_u32(R(30) + 96);
        R(12) = gm_u32(R(12) + 200);
        ctx->ctr = R(12);
        { ctx->lr = 0x8012187Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(30) + 916);
        R(4) = 0x80370000u;
        R(3) = R(30) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = R(4) + 22840;
        ctx->ctr = R(12);
        { ctx->lr = 0x80121898u; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        if (CMPS(R(3), 3) == 0) {
            R(3) = R(30) + 328;
            BL(0x801218ACu, hle_removeFromList__13ActivePhysicsFv);
            R(3) = R(30);
            BL(0x801218B4u, hle_fn_8011F430);
            R(0) = 1;
            gm_set_u32(R(31) + 20, R(0));
            R(4) = 0x80370000u;
            R(3) = R(30) + 916;
            R(12) = gm_u32(R(30) + 916);
            R(4) = R(4) + 22904;
            R(12) = gm_u32(R(12) + 24);
            ctx->ctr = R(12);
            { ctx->lr = 0x801218D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            if (CMPS(R(3), 4) == 0) {
                R(3) = R(30) + 328;
                BL(0x801218ECu, hle_removeFromList__13ActivePhysicsFv);
                R(3) = R(30);
                BL(0x801218F4u, hle_fn_8011F520);
                R(0) = 1;
                gm_set_u32(R(31) + 20, R(0));
                R(4) = 0x80370000u;
                R(3) = R(30) + 916;
                R(12) = gm_u32(R(30) + 916);
                R(4) = R(4) + 22904;
                R(12) = gm_u32(R(12) + 24);
                ctx->ctr = R(12);
                { ctx->lr = 0x80121918u; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                R(3) = R(30) + 492;
                BL(0x80121924u, hle_checkFootEnm__5dBc_cFv);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = gm_u8(R(30) + 840);
                    R(3) = R(30);
                    R(5) = (uint32_t)-1;
                    R(4) = R(0) ^ 0x1u;
                    BL(0x80121940u, hle_fn_8011EB00);
                } else {
                    R(3) = R(30) + 492;
                    R(4) = 0;
                    BL(0x80121950u, hle_checkWall__5dBc_cFPf);
                    if (CMPS(R(3), 0) != 0) {
                        LFS(0, R(30) + 232);
                        R(0) = gm_u8(R(30) + 840);
                        ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
                        R(0) = R(0) ^ 0x1u;
                        gm_set_u8(R(30) + 840, R(0));
                        STFS(R(30) + 232, 0);
                    }
                }
            }
        }
    }
}

/* 0x80121990: (by use) */
static void ic_80121990(GM_CTX) {
    I2_FN(0x80121990u);
    NV_R(31, R(3));
    R(3) = gm_u8(R(3) + 909);
    R(3) = (uint32_t)(int8_t)R(3);
    BL(0x801219B0u, hle_getPlayer__9daPyMng_cFi);
    R(0) = gm_u8(R(31) + 840);
    R(5) = R(2) - 23080;
    LFS(2, R(2) - 23188);
    R(4) = R(2) - 23072;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    LFS(0, R(3) + 232);
    LFS(1, R(5) + R(0));
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[0].d);
    LFS(3, R(4) + R(0));
    LFS(0, R(2) - 23064);
    STFS(R(31) + 284, 0);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[1].d + ctx->f[2].d);
    STFS(R(31) + 244, 3);
    if ((cr_fcmp(ctx, 0, ctx->f[2].d, ctx->f[3].d), CR_BIT(ctx, 0))) {
        if (!CR_BIT(ctx, 1)) {
            ctx->f[3].u = ctx->f[2].u;
        }
        ctx->f[2].u = ctx->f[3].u;
    } else {
        if (CR_BIT(ctx, 1)) {
            if (!CR_BIT(ctx, 0)) {
                ctx->f[3].u = ctx->f[2].u;
            }
            ctx->f[2].u = ctx->f[3].u;
        }
    }
    LFS(1, R(2) - 23292);
    R(3) = R(31);
    LFS(0, R(2) - 23380);
    STFS(R(31) + 232, 2);
    STFS(R(31) + 236, 1);
    STFS(R(31) + 240, 0);
    BL(0x80121A30u, hle_fn_80065CB0);
    R(0) = gm_u32(R(31) + 380);
    R(7) = 9;
    R(3) = gm_u32(R(31) + 1328);
    R(5) = R(0) | 0x200u;
    R(6) = gm_u32(R(31) + 376);
    R(8) = R(3) | 0x1000u;
    R(4) = gm_u32(R(31) + 1380);
    R(3) = gm_u32(R(31) + 1364);
    R(6) = R(6) | 0xB0u;
    R(0) = gm_u32(R(31) + 1396);
    R(5) = R(5) & 0xFFFBFFFFu;
    R(4) = R(4) | 0x9C0000u;
    R(3) = R(3) | 0xC0000u;
    R(0) = R(0) | 0x9C0000u;
    LFS(1, R(31) + 180);
    LFS(0, R(2) - 23088);
    gm_set_u32(R(31) + 1328, R(8));
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    gm_set_u8(R(31) + 373, R(7));
    gm_set_u32(R(31) + 376, R(6));
    gm_set_u32(R(31) + 380, R(5));
    gm_set_u32(R(31) + 1380, R(4));
    gm_set_u32(R(31) + 1364, R(3));
    gm_set_u32(R(31) + 1396, R(0));
    if (CR_BIT(ctx, 1)) {
        STFS(R(31) + 180, 0);
    }
    R(0) = gm_u8(R(31) + 909);
    gm_set_u8(R(31) + 644, R(0));
}

/* 0x80121AC0: (by use) */
static void ic_80121ac0(GM_CTX) {
    R(4) = gm_u32(R(3) + 1364);
    R(5) = 0xFF640000u;
    R(7) = gm_u32(R(3) + 1380);
    R(5) = R(5) - 1;
    R(6) = R(4) & 0xFFF3FFFFu;
    R(4) = (uint32_t)-1;
    R(7) = R(7) &R(5);
    R(0) = gm_u32(R(3) + 1396);
    gm_set_u32(R(3) + 1380, R(7));
    R(5) = R(0) &R(5);
    R(0) = 0;
    gm_set_u32(R(3) + 1364, R(6));
    gm_set_u32(R(3) + 1396, R(5));
    gm_set_u8(R(3) + 644, R(4));
    gm_set_u32(R(3) + 1176, R(0));
}

/* 0x80121B00: (by use) */
static void ic_80121b00(GM_CTX) {
    I2_FN(0x80121B00u);
    gptr sp = gm_frame_sp;
    NV_R(28, R(3));
    BL(0x80121B24u, hle_HandleXSpeed);
    R(3) = R(28);
    BL(0x80121B2Cu, hle_HandleYSpeed);
    R(3) = R(28);
    BL(0x80121B34u, hle_UpdateObjectPosBasedOnSpeedValues_real);
    R(3) = R(28);
    BL(0x80121B3Cu, hle_GetObjectParent);
    NV_R(29, R(3));
    R(3) = R(28);
    BL(0x80121B48u, hle_fn_8011DCE0);
    LFS(0, R(2) - 23380);
    R(4) = sp + 8;
    STFS(sp + 8, 0);
    LFS(2, R(2) - 23124);
    LFS(1, R(28) + 1464);
    LFS(0, R(28) + 176);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[2].d * ctx->f[1].d);
    LFS(1, R(28) + 172);
    R(3) = gm_u8(R(28) + 911);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d + ctx->f[2].d);
    BL(0x80121B74u, hle_checkWater__5dBc_cFffUcPf);
    if (CMPS(R(3), 1) == 0) {
        LFS(1, R(28) + 172);
        R(3) = R(28);
        LFS(2, sp + 8);
        R(4) = sp + 32;
        LFS(0, R(2) - 23236);
        STFS(sp + 32, 1);
        LFS(1, R(2) - 23400);
        STFS(sp + 36, 2);
        STFS(sp + 40, 0);
        R(12) = gm_u32(R(28) + 96);
        R(12) = gm_u32(R(12) + 200);
        ctx->ctr = R(12);
        { ctx->lr = 0x80121BB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(28) + 916);
        R(4) = 0x80370000u;
        R(3) = R(28) + 916;
        R(12) = gm_u32(R(12) + 24);
        R(4) = R(4) + 22840;
        ctx->ctr = R(12);
        { ctx->lr = 0x80121BCCu; ppc_call_indirect(ctx, base, ctx->ctr); }
    } else {
        if (CMPS(R(3), 3) == 0) {
            R(3) = R(28) + 328;
            BL(0x80121BE0u, hle_removeFromList__13ActivePhysicsFv);
            R(3) = R(28);
            BL(0x80121BE8u, hle_fn_8011F430);
            R(12) = gm_u32(R(28) + 916);
            R(4) = 0x80370000u;
            R(3) = R(28) + 916;
            R(12) = gm_u32(R(12) + 24);
            R(4) = R(4) + 22904;
            ctx->ctr = R(12);
            { ctx->lr = 0x80121C04u; ppc_call_indirect(ctx, base, ctx->ctr); }
        } else {
            if (CMPS(R(3), 4) == 0) {
                R(3) = R(28) + 328;
                BL(0x80121C18u, hle_removeFromList__13ActivePhysicsFv);
                R(3) = R(28);
                BL(0x80121C20u, hle_fn_8011F520);
                R(12) = gm_u32(R(28) + 916);
                R(4) = 0x80370000u;
                R(3) = R(28) + 916;
                R(12) = gm_u32(R(12) + 24);
                R(4) = R(4) + 22904;
                ctx->ctr = R(12);
                { ctx->lr = 0x80121C3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                R(3) = R(28) + 492;
                BL(0x80121C48u, hle_isFoot__5dBc_cFv);
                NV_R(31, R(3));
                R(3) = R(28) + 492;
                BL(0x80121C54u, hle_checkFootEnm__5dBc_cFv);
                if (CMPS(R(3), 0) != 0) {
                    if (CMPS(R(31), 0) == 0) {
                        NV_R(31, gm_u32(R(13) - 22816));
                        R(3) = sp + 24;
                        R(4) = R(28) + 172;
                        BL(0x80121C74u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
                        R(3) = R(31);
                        R(5) = sp + 24;
                        R(4) = 623;
                        R(6) = 0;
                        BL(0x80121C88u, hle_startSound__14SndObjctCmnMapFUlRCQ34nw4r4math4VEC2Ul);
                    }
                    LFS(0, R(2) - 23380);
                    R(3) = sp + 16;
                    STFS(R(28) + 236, 0);
                    R(4) = R(28) + 172;
                    NV_R(31, gm_u32(R(28) + 0));
                    NV_R(30, gm_u32(R(13) - 22816));
                    BL(0x80121CA4u, hle_cvtSndObjctPos__6dAudioFRC7mVec3_c);
                    R(3) = R(30);
                    R(5) = R(31);
                    R(6) = sp + 16;
                    R(4) = 621;
                    R(7) = 0;
                    BL(0x80121CBCu, hle_fn_80199390);
                }
                R(3) = R(28) + 492;
                R(4) = 0;
                BL(0x80121CC8u, hle_checkWall__5dBc_cFPf);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = gm_u8(R(28) + 840);
                    R(3) = R(28);
                    R(5) = gm_u8(R(28) + 909);
                    R(4) = R(0) ^ 0x1u;
                    R(5) = (uint32_t)(int8_t)R(5);
                    BL(0x80121CE8u, hle_fn_8011EB00);
                }
                R(3) = gm_u32(R(13) - 22656);
                LFS(1, R(28) + 172);
                BL(0x80121CF4u, hle_getLoopScrollDispPosX__14dBgParameter_cFf);
                LFS(2, R(2) - 23060);
                R(3) = gm_u32(R(13) - 22656);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d - ctx->f[2].d);
                LFS(3, R(28) + 172);
                LFS(4, R(3) + 64);
                cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[1].d + ctx->f[4].d);
                if (CR_BIT(ctx, 0) || (ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d), (cr_fcmp(ctx, 0, ctx->f[3].d, ctx->f[0].d), CR_BIT(ctx, 1)))) {
                    R(3) = R(29);
                    BL(0x80121D28u, hle_Delete__7fBase_cFv);
                }
            }
        }
    }
}

/* 0x80121D50: (by use) */
static void ic_80121d50(GM_CTX) {
    I2_FN(0x80121D50u);
    NV_R(31, R(3));
    BL(0x80121D68u, hle_fn_8011DF90);
    R(3) = R(31) + 1120;
    BL(0x80121D70u, hle_release__9dBg_ctr_cFv);
}

/* 0x80121D90: (by use) */
static void ic_80121d90(GM_CTX) {
}

/* 0x80121DA0: (by use) */
static void ic_80121da0(GM_CTX) {
    hle_Delete__7fBase_cFv(ctx, base);
}

/* 0x80121DB0: daIce_c::(by use) virtual (vtable 0x80323FD8 + 0x78) */
static void ic_vf78(GM_CTX) {
    hle_fn_8011ED10(ctx, base);
}

/* 0x80121DC0: daIce_c::(by use) virtual (vtable 0x80323FD8 + 0x74) */
static void ic_vf74(GM_CTX) {
    I2_FN(0x80121DC0u);
    BL(0x80121DD0u, hle_fn_8011F2E0);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) | R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80121DF0: daIce_c::dtor (vtable 0x80323FD8 + 0x48) */
static void ic_dtor(GM_CTX) {
    I2_FN(0x80121DF0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (!(CR_BIT(ctx, 2))) {
        { uint32_t a_ = R(3); R(31) = a_ + 0x620u; ctx->xer_ca = R(31) < a_; }
        if (CMPS(R(31), 0) != 0) {
            { uint32_t a_ = R(31); R(3) = a_ + 0x6F4u; ctx->xer_ca = R(3) < a_; }
            if (CMPS(R(3), 0) != 0) {
                { uint32_t a_ = R(3); R(3) = a_ + 0x10u; ctx->xer_ca = R(3) < a_; }
                if (CMPS(R(3), 0) != 0 && !CR_BIT(ctx, 2)) {
                    R(4) = 0;
                    BL(0x80121E40u, hle___dt__Q23EGG6EffectFv);
                }
            }
            { uint32_t a_ = R(31); R(3) = a_ + 0x5D0u; ctx->xer_ca = R(3) < a_; }
            if (CMPS(R(3), 0) != 0) {
                { uint32_t a_ = R(3); R(3) = a_ + 0x10u; ctx->xer_ca = R(3) < a_; }
                if (CMPS(R(3), 0) != 0 && !CR_BIT(ctx, 2)) {
                    R(4) = 0;
                    BL(0x80121E5Cu, hle___dt__Q23EGG6EffectFv);
                }
            }
            { uint32_t a_ = R(31); R(3) = a_ + 0x4ACu; ctx->xer_ca = R(3) < a_; }
            if (CMPS(R(3), 0) != 0) {
                { uint32_t a_ = R(3); R(3) = a_ + 0x10u; ctx->xer_ca = R(3) < a_; }
                if (CMPS(R(3), 0) != 0 && !CR_BIT(ctx, 2)) {
                    R(4) = 0;
                    BL(0x80121E78u, hle___dt__Q23EGG6EffectFv);
                }
            }
            { uint32_t a_ = R(31); R(3) = a_ + 0x388u; ctx->xer_ca = R(3) < a_; }
            if (CMPS(R(3), 0) != 0) {
                { uint32_t a_ = R(3); R(3) = a_ + 0x10u; ctx->xer_ca = R(3) < a_; }
                if (CMPS(R(3), 0) != 0 && !CR_BIT(ctx, 2)) {
                    R(4) = 0;
                    BL(0x80121E94u, hle___dt__Q23EGG6EffectFv);
                }
            }
            { uint32_t a_ = R(31); R(3) = a_ + 0x264u; ctx->xer_ca = R(3) < a_; }
            if (CMPS(R(3), 0) != 0) {
                { uint32_t a_ = R(3); R(3) = a_ + 0x10u; ctx->xer_ca = R(3) < a_; }
                if (CMPS(R(3), 0) != 0 && !CR_BIT(ctx, 2)) {
                    R(4) = 0;
                    BL(0x80121EB0u, hle___dt__Q23EGG6EffectFv);
                }
            }
            { uint32_t a_ = R(31); R(0) = a_ + 0x12Cu; ctx->xer_ca = R(0) < a_; }
            if (CMPS(R(0), 0) != 0) {
                { uint32_t a_ = R(0); R(30) = a_ + 0x10u; ctx->xer_ca = R(30) < a_; }
                if (CMPS(R(30), 0) != 0 && (R(4) = 0x80330000u, R(3) = R(30), R(4) = R(4) - 26280, gm_set_u32(R(30) + 0, R(4)), BL(0x80121ED4u, hle_cleanup__Q23mEf13levelEffect_cFv), CMPS(R(30), 0) != 0)) {
                    R(3) = R(30);
                    R(4) = 0;
                    BL(0x80121EE8u, hle___dt__Q23EGG6EffectFv);
                }
            }
            { uint32_t a_ = R(31); R(3) = a_ + 0x8u; ctx->xer_ca = R(3) < a_; }
            if (CMPS(R(3), 0) != 0) {
                { uint32_t a_ = R(3); R(3) = a_ + 0x10u; ctx->xer_ca = R(3) < a_; }
                if (CMPS(R(3), 0) != 0 && !CR_BIT(ctx, 2)) {
                    R(4) = 0;
                    BL(0x80121F04u, hle___dt__Q23EGG6EffectFv);
                }
            }
        }
        R(3) = R(28) + 1120;
        R(4) = (uint32_t)-1;
        BL(0x80121F10u, hle___dt__9dBg_ctr_cFv);
        R(3) = R(28) + 1076;
        R(4) = (uint32_t)-1;
        BL(0x80121F1Cu, hle___dt__Q23m3d11anmTexSrt_cFv);
        R(3) = R(28) + 1008;
        R(4) = (uint32_t)-1;
        BL(0x80121F28u, hle___dt__Q23m3d5mdl_cFv);
        R(3) = R(28) + 976;
        R(4) = (uint32_t)-1;
        BL(0x80121F34u, hle___dt__16dHeapAllocator_cFv);
        R(3) = R(28);
        R(4) = 0;
        BL(0x80121F40u, hle___dt__13dActorState_cFv);
        if (CMPS(R(29), 0) > 0) {
            R(3) = R(28);
            BL(0x80121F50u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(28);
}

/* 0x80121F80: (by use) */
static void ic_80121f80(GM_CTX) {
    R(6) = R(3);
    R(3) = 0x80320000u;
    R(5) = R(4);
    R(4) = 0;
    R(7) = R(6) + 4;
    R(3) = R(3) + 18132;
    R(6) = 0;
    hle_createEffect__3mEfFPCcUlPC7mVec3_cPC7mAng3_cPC7mVec3_c(ctx, base);
}

/* 0x80121FA0: (by use) */
static void ic_80121fa0(GM_CTX) {
    R(3) = 0;
}

/* 0x80121FB0: (by use) */
static void ic_80121fb0(GM_CTX) {
    R(12) = gm_u32(R(3) + 16);
    R(5) = 0x80320000u;
    R(6) = R(4);
    R(8) = R(3) + 4;
    R(12) = gm_u32(R(12) + 160);
    R(4) = R(5) + 18152;
    R(5) = 0;
    R(7) = 0;
    ctx->ctr = R(12);
    R(3) = R(3) + 16;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80121FE0: (by use) */
static void ic_80121fe0(GM_CTX) {
    R(12) = gm_u32(R(3) + 16);
    R(6) = R(3) + 4;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 176);
    ctx->ctr = R(12);
    R(3) = R(3) + 16;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80122000: (by use) */
static void ic_80122000(GM_CTX) {
    R(12) = gm_u32(R(3) + 16);
    R(5) = 0x80320000u;
    R(6) = R(4);
    R(8) = R(3) + 4;
    R(12) = gm_u32(R(12) + 160);
    R(4) = R(5) + 18168;
    R(5) = 0;
    R(7) = 0;
    ctx->ctr = R(12);
    R(3) = R(3) + 16;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80122030: (by use) */
static void ic_80122030(GM_CTX) {
    R(12) = gm_u32(R(3) + 16);
    R(6) = R(3) + 4;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 176);
    ctx->ctr = R(12);
    R(3) = R(3) + 16;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80122050: (by use) */
static void ic_80122050(GM_CTX) {
    R(12) = gm_u32(R(3) + 16);
    R(5) = 0x80320000u;
    R(6) = R(4);
    R(8) = R(3) + 4;
    R(12) = gm_u32(R(12) + 160);
    R(4) = R(5) + 18188;
    R(5) = 0;
    R(7) = 0;
    ctx->ctr = R(12);
    R(3) = R(3) + 16;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80122080: (by use) */
static void ic_80122080(GM_CTX) {
    R(12) = gm_u32(R(3) + 16);
    R(6) = R(3) + 4;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 176);
    ctx->ctr = R(12);
    R(3) = R(3) + 16;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x801220A0: (by use) */
static void ic_801220a0(GM_CTX) {
    R(12) = gm_u32(R(3) + 16);
    R(5) = 0x80320000u;
    R(6) = R(4);
    R(8) = R(3) + 4;
    R(12) = gm_u32(R(12) + 160);
    R(4) = R(5) + 18204;
    R(5) = 0;
    R(7) = 0;
    ctx->ctr = R(12);
    R(3) = R(3) + 16;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x801220D0: (by use) */
static void ic_801220d0(GM_CTX) {
    R(12) = gm_u32(R(3) + 16);
    R(6) = R(3) + 4;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 176);
    ctx->ctr = R(12);
    R(3) = R(3) + 16;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x801220F0: (by use) */
static void ic_801220f0(GM_CTX) {
    R(12) = gm_u32(R(3) + 16);
    R(5) = 0x80320000u;
    R(6) = R(4);
    R(8) = R(3) + 4;
    R(12) = gm_u32(R(12) + 160);
    R(4) = R(5) + 18220;
    R(5) = 0;
    R(7) = 0;
    ctx->ctr = R(12);
    R(3) = R(3) + 16;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80122120: (by use) */
static void ic_80122120(GM_CTX) {
    R(12) = gm_u32(R(3) + 16);
    R(6) = R(3) + 4;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 176);
    ctx->ctr = R(12);
    R(3) = R(3) + 16;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80122140: (by use) */
static void ic_80122140(GM_CTX) {
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80122150: (by use) */
static void ic_80122150(GM_CTX) {
    I2_FN(0x80122150u);
    R(5) = 0x80320000u;
    R(6) = R(4);
    R(4) = R(5) + 18236;
    R(8) = R(3) + 4;
    R(5) = 0;
    R(12) = gm_u32(R(3) + 16);
    R(7) = 0;
    R(12) = gm_u32(R(12) + 160);
    ctx->ctr = R(12);
    R(3) = R(3) + 16;
    { ctx->lr = 0x80122188u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 1;
}

/* 0x801221A0: (by use) */
static void ic_801221a0(GM_CTX) {
    R(12) = gm_u32(R(3) + 16);
    R(5) = 0x80320000u;
    R(6) = R(4);
    R(8) = R(3) + 4;
    R(12) = gm_u32(R(12) + 160);
    R(4) = R(5) + 18256;
    R(5) = 0;
    R(7) = 0;
    ctx->ctr = R(12);
    R(3) = R(3) + 16;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x801221D0: (by use) */
static void ic_801221d0(GM_CTX) {
    R(12) = gm_u32(R(3) + 16);
    R(6) = R(3) + 4;
    R(5) = 0;
    R(12) = gm_u32(R(12) + 176);
    ctx->ctr = R(12);
    R(3) = R(3) + 16;
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x801221F0: (by use) */
static void ic_801221f0(GM_CTX) {
    I2_FN(0x801221F0u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 736;
    NV_R(28, 0x80320000u);
    R(4) = 0x80360000u;
    NV_R(28, (R(28) + 16192));
    NV_R(24, 0x80360000u);
    NV_R(26, 0x80360000u);
    NV_R(30, 0x80360000u);
    R(11) = 0x80360000u;
    R(9) = 0x80360000u;
    R(3) = R(4) - 29856;
    NV_R(25, (R(24) - 29844));
    NV_R(31, (R(26) - 29832));
    R(12) = R(30) - 29820;
    R(10) = R(11) - 29808;
    R(8) = R(9) - 29796;
    NV_R(29, 0x80370000u);
    R(5) = R(28) + 736;
    NV_R(29, (R(29) + 21920));
    LFS(2, R(4) - 29856);
    NV_R(27, gm_u32(R(28) + 712));
    R(7) = R(28) + 712;
    LFS(31, R(11) - 29808);
    NV_R(23, (R(29) + 0));
    LFS(0, R(3) + 8);
    R(6) = R(28) + 724;
    LFS(1, R(3) + 4);
    R(4) = R(28) + 1400;
    LFS(28, R(9) - 29796);
    R(3) = R(29) + 88;
    LFS(3, R(25) + 8);
    LFS(4, R(25) + 4);
    LFS(5, R(24) - 29844);
    LFS(6, R(31) + 8);
    LFS(7, R(31) + 4);
    LFS(8, R(26) - 29832);
    LFS(9, R(12) + 8);
    LFS(10, R(12) + 4);
    LFS(11, R(30) - 29820);
    LFS(12, R(10) + 8);
    LFS(13, R(10) + 4);
    LFS(30, R(8) + 8);
    LFS(29, R(8) + 4);
    R(12) = gm_u32(R(7) + 4);
    R(11) = gm_u32(R(7) + 8);
    R(10) = gm_u32(R(28) + 724);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 736);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    STFS(R(29) + 0, 2);
    STFS(R(23) + 4, 1);
    STFS(R(23) + 8, 0);
    STFS(R(23) + 12, 5);
    STFS(R(23) + 16, 4);
    STFS(R(23) + 20, 3);
    STFS(R(23) + 24, 8);
    STFS(R(23) + 28, 7);
    STFS(R(23) + 32, 6);
    STFS(R(23) + 36, 11);
    STFS(R(23) + 40, 10);
    STFS(R(23) + 44, 9);
    STFS(R(23) + 48, 31);
    STFS(R(23) + 52, 13);
    STFS(R(23) + 56, 12);
    STFS(R(23) + 60, 28);
    STFS(R(23) + 64, 29);
    STFS(R(23) + 68, 30);
    gm_set_u32(sp + 656, R(27));
    gm_set_u32(sp + 660, R(12));
    gm_set_u32(sp + 664, R(11));
    gm_set_u32(sp + 668, R(10));
    gm_set_u32(sp + 672, R(9));
    gm_set_u32(sp + 676, R(8));
    gm_set_u32(sp + 680, R(7));
    gm_set_u32(sp + 684, R(6));
    gm_set_u32(sp + 688, R(0));
    BL(0x80122358u, hle___ct__12dStateBase_cFPCc);
    NV_R(30, 0x80320000u);
    R(3) = R(29) + 88;
    NV_R(27, gm_u32(sp + 680));
    NV_R(30, (R(30) + 18080));
    R(12) = gm_u32(sp + 684);
    NV_R(31, 0x80120000u);
    R(11) = gm_u32(sp + 688);
    R(4) = R(31) + 12592;
    R(10) = gm_u32(sp + 668);
    R(5) = R(29) + 72;
    R(9) = gm_u32(sp + 672);
    R(8) = gm_u32(sp + 676);
    R(7) = gm_u32(sp + 656);
    R(6) = gm_u32(sp + 660);
    R(0) = gm_u32(sp + 664);
    gm_set_u32(R(29) + 88, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x801223C0u, __register_global_object_802DC780);
    R(3) = R(28) + 748;
    R(6) = R(28) + 760;
    R(5) = R(28) + 772;
    NV_R(27, gm_u32(R(28) + 748));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1424;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 152;
    R(10) = gm_u32(R(28) + 760);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 772);
    R(6) = gm_u32(R(5) + 4);
    R(0) = gm_u32(R(5) + 8);
    gm_set_u32(sp + 620, R(27));
    gm_set_u32(sp + 624, R(12));
    gm_set_u32(sp + 628, R(11));
    gm_set_u32(sp + 632, R(10));
    gm_set_u32(sp + 636, R(9));
    gm_set_u32(sp + 640, R(8));
    gm_set_u32(sp + 644, R(7));
    gm_set_u32(sp + 648, R(6));
    gm_set_u32(sp + 652, R(0));
    BL(0x80122420u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 152;
    NV_R(27, gm_u32(sp + 644));
    R(12) = gm_u32(sp + 648);
    R(4) = R(31) + 12592;
    R(11) = gm_u32(sp + 652);
    R(5) = R(29) + 136;
    R(10) = gm_u32(sp + 632);
    R(9) = gm_u32(sp + 636);
    R(8) = gm_u32(sp + 640);
    R(7) = gm_u32(sp + 620);
    R(6) = gm_u32(sp + 624);
    R(0) = gm_u32(sp + 628);
    gm_set_u32(R(29) + 152, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8012247Cu, __register_global_object_802DC780);
    R(3) = R(28) + 784;
    R(6) = R(28) + 796;
    R(5) = R(28) + 808;
    NV_R(27, gm_u32(R(28) + 784));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1448;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 216;
    R(10) = gm_u32(R(28) + 796);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 808);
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
    BL(0x801224DCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 216;
    NV_R(27, gm_u32(sp + 608));
    R(12) = gm_u32(sp + 612);
    R(4) = R(31) + 12592;
    R(11) = gm_u32(sp + 616);
    R(5) = R(29) + 200;
    R(10) = gm_u32(sp + 596);
    R(9) = gm_u32(sp + 600);
    R(8) = gm_u32(sp + 604);
    R(7) = gm_u32(sp + 584);
    R(6) = gm_u32(sp + 588);
    R(0) = gm_u32(sp + 592);
    gm_set_u32(R(29) + 216, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80122538u, __register_global_object_802DC780);
    R(3) = R(28) + 820;
    R(6) = R(28) + 832;
    R(5) = R(28) + 844;
    NV_R(27, gm_u32(R(28) + 820));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1472;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 280;
    R(10) = gm_u32(R(28) + 832);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 844);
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
    BL(0x80122598u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 280;
    NV_R(27, gm_u32(sp + 572));
    R(12) = gm_u32(sp + 576);
    R(4) = R(31) + 12592;
    R(11) = gm_u32(sp + 580);
    R(5) = R(29) + 264;
    R(10) = gm_u32(sp + 560);
    R(9) = gm_u32(sp + 564);
    R(8) = gm_u32(sp + 568);
    R(7) = gm_u32(sp + 548);
    R(6) = gm_u32(sp + 552);
    R(0) = gm_u32(sp + 556);
    gm_set_u32(R(29) + 280, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x801225F4u, __register_global_object_802DC780);
    R(3) = R(28) + 856;
    R(6) = R(28) + 868;
    R(5) = R(28) + 880;
    NV_R(27, gm_u32(R(28) + 856));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1496;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 344;
    R(10) = gm_u32(R(28) + 868);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 880);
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
    BL(0x80122654u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 344;
    NV_R(27, gm_u32(sp + 536));
    R(12) = gm_u32(sp + 540);
    R(4) = R(31) + 12592;
    R(11) = gm_u32(sp + 544);
    R(5) = R(29) + 328;
    R(10) = gm_u32(sp + 524);
    R(9) = gm_u32(sp + 528);
    R(8) = gm_u32(sp + 532);
    R(7) = gm_u32(sp + 512);
    R(6) = gm_u32(sp + 516);
    R(0) = gm_u32(sp + 520);
    gm_set_u32(R(29) + 344, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x801226B0u, __register_global_object_802DC780);
    R(3) = R(28) + 892;
    R(6) = R(28) + 904;
    R(5) = R(28) + 916;
    NV_R(27, gm_u32(R(28) + 892));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1524;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 408;
    R(10) = gm_u32(R(28) + 904);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 916);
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
    BL(0x80122710u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 408;
    NV_R(27, gm_u32(sp + 500));
    R(12) = gm_u32(sp + 504);
    R(4) = R(31) + 12592;
    R(11) = gm_u32(sp + 508);
    R(5) = R(29) + 392;
    R(10) = gm_u32(sp + 488);
    R(9) = gm_u32(sp + 492);
    R(8) = gm_u32(sp + 496);
    R(7) = gm_u32(sp + 476);
    R(6) = gm_u32(sp + 480);
    R(0) = gm_u32(sp + 484);
    gm_set_u32(R(29) + 408, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8012276Cu, __register_global_object_802DC780);
    R(3) = R(28) + 928;
    R(6) = R(28) + 940;
    R(5) = R(28) + 952;
    NV_R(27, gm_u32(R(28) + 928));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1548;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 472;
    R(10) = gm_u32(R(28) + 940);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 952);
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
    BL(0x801227CCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 472;
    NV_R(27, gm_u32(sp + 464));
    R(12) = gm_u32(sp + 468);
    R(4) = R(31) + 12592;
    R(11) = gm_u32(sp + 472);
    R(5) = R(29) + 456;
    R(10) = gm_u32(sp + 452);
    R(9) = gm_u32(sp + 456);
    R(8) = gm_u32(sp + 460);
    R(7) = gm_u32(sp + 440);
    R(6) = gm_u32(sp + 444);
    R(0) = gm_u32(sp + 448);
    gm_set_u32(R(29) + 472, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80122828u, __register_global_object_802DC780);
    R(3) = R(28) + 964;
    R(6) = R(28) + 976;
    R(5) = R(28) + 988;
    NV_R(27, gm_u32(R(28) + 964));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1576;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 536;
    R(10) = gm_u32(R(28) + 976);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 988);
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
    BL(0x80122888u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 536;
    NV_R(27, gm_u32(sp + 428));
    R(12) = gm_u32(sp + 432);
    R(4) = R(31) + 12592;
    R(11) = gm_u32(sp + 436);
    R(5) = R(29) + 520;
    R(10) = gm_u32(sp + 416);
    R(9) = gm_u32(sp + 420);
    R(8) = gm_u32(sp + 424);
    R(7) = gm_u32(sp + 404);
    R(6) = gm_u32(sp + 408);
    R(0) = gm_u32(sp + 412);
    gm_set_u32(R(29) + 536, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x801228E4u, __register_global_object_802DC780);
    R(3) = R(28) + 1000;
    R(6) = R(28) + 1012;
    R(5) = R(28) + 1024;
    NV_R(27, gm_u32(R(28) + 1000));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1604;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 600;
    R(10) = gm_u32(R(28) + 1012);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1024);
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
    BL(0x80122944u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 600;
    NV_R(27, gm_u32(sp + 392));
    R(12) = gm_u32(sp + 396);
    R(4) = R(31) + 12592;
    R(11) = gm_u32(sp + 400);
    R(5) = R(29) + 584;
    R(10) = gm_u32(sp + 380);
    R(9) = gm_u32(sp + 384);
    R(8) = gm_u32(sp + 388);
    R(7) = gm_u32(sp + 368);
    R(6) = gm_u32(sp + 372);
    R(0) = gm_u32(sp + 376);
    gm_set_u32(R(29) + 600, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x801229A0u, __register_global_object_802DC780);
    R(3) = R(28) + 1036;
    R(6) = R(28) + 1048;
    R(5) = R(28) + 1060;
    NV_R(27, gm_u32(R(28) + 1036));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1632;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 664;
    R(10) = gm_u32(R(28) + 1048);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1060);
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
    BL(0x80122A00u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 664;
    NV_R(27, gm_u32(sp + 356));
    R(12) = gm_u32(sp + 360);
    R(4) = R(31) + 12592;
    R(11) = gm_u32(sp + 364);
    R(5) = R(29) + 648;
    R(10) = gm_u32(sp + 344);
    R(9) = gm_u32(sp + 348);
    R(8) = gm_u32(sp + 352);
    R(7) = gm_u32(sp + 332);
    R(6) = gm_u32(sp + 336);
    R(0) = gm_u32(sp + 340);
    gm_set_u32(R(29) + 664, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80122A5Cu, __register_global_object_802DC780);
    R(3) = R(28) + 1072;
    R(6) = R(28) + 1084;
    R(5) = R(28) + 1096;
    NV_R(27, gm_u32(R(28) + 1072));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1660;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 728;
    R(10) = gm_u32(R(28) + 1084);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1096);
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
    BL(0x80122ABCu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 728;
    NV_R(27, gm_u32(sp + 320));
    R(12) = gm_u32(sp + 324);
    R(4) = R(31) + 12592;
    R(11) = gm_u32(sp + 328);
    R(5) = R(29) + 712;
    R(10) = gm_u32(sp + 308);
    R(9) = gm_u32(sp + 312);
    R(8) = gm_u32(sp + 316);
    R(7) = gm_u32(sp + 296);
    R(6) = gm_u32(sp + 300);
    R(0) = gm_u32(sp + 304);
    gm_set_u32(R(29) + 728, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80122B18u, __register_global_object_802DC780);
    R(3) = R(28) + 1108;
    R(6) = R(28) + 1120;
    R(5) = R(28) + 1132;
    NV_R(27, gm_u32(R(28) + 1108));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1684;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 792;
    R(10) = gm_u32(R(28) + 1120);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1132);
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
    BL(0x80122B78u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 792;
    NV_R(27, gm_u32(sp + 284));
    R(12) = gm_u32(sp + 288);
    R(4) = R(31) + 12592;
    R(11) = gm_u32(sp + 292);
    R(5) = R(29) + 776;
    R(10) = gm_u32(sp + 272);
    R(9) = gm_u32(sp + 276);
    R(8) = gm_u32(sp + 280);
    R(7) = gm_u32(sp + 260);
    R(6) = gm_u32(sp + 264);
    R(0) = gm_u32(sp + 268);
    gm_set_u32(R(29) + 792, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80122BD4u, __register_global_object_802DC780);
    R(3) = R(28) + 1144;
    R(6) = R(28) + 1156;
    R(5) = R(28) + 1168;
    NV_R(27, gm_u32(R(28) + 1144));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1708;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 856;
    R(10) = gm_u32(R(28) + 1156);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1168);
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
    BL(0x80122C34u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 856;
    NV_R(27, gm_u32(sp + 248));
    R(12) = gm_u32(sp + 252);
    R(4) = R(31) + 12592;
    R(11) = gm_u32(sp + 256);
    R(5) = R(29) + 840;
    R(10) = gm_u32(sp + 236);
    R(9) = gm_u32(sp + 240);
    R(8) = gm_u32(sp + 244);
    R(7) = gm_u32(sp + 224);
    R(6) = gm_u32(sp + 228);
    R(0) = gm_u32(sp + 232);
    gm_set_u32(R(29) + 856, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80122C90u, __register_global_object_802DC780);
    R(3) = R(28) + 1180;
    R(6) = R(28) + 1192;
    R(5) = R(28) + 1204;
    NV_R(27, gm_u32(R(28) + 1180));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1732;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 920;
    R(10) = gm_u32(R(28) + 1192);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1204);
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
    BL(0x80122CF0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 920;
    NV_R(27, gm_u32(sp + 212));
    R(12) = gm_u32(sp + 216);
    R(4) = R(31) + 12592;
    R(11) = gm_u32(sp + 220);
    R(5) = R(29) + 904;
    R(10) = gm_u32(sp + 200);
    R(9) = gm_u32(sp + 204);
    R(8) = gm_u32(sp + 208);
    R(7) = gm_u32(sp + 188);
    R(6) = gm_u32(sp + 192);
    R(0) = gm_u32(sp + 196);
    gm_set_u32(R(29) + 920, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80122D4Cu, __register_global_object_802DC780);
    R(3) = R(28) + 1216;
    R(6) = R(28) + 1228;
    R(5) = R(28) + 1240;
    NV_R(27, gm_u32(R(28) + 1216));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1756;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 984;
    R(10) = gm_u32(R(28) + 1228);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1240);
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
    BL(0x80122DACu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 984;
    NV_R(27, gm_u32(sp + 176));
    R(12) = gm_u32(sp + 180);
    R(4) = R(31) + 12592;
    R(11) = gm_u32(sp + 184);
    R(5) = R(29) + 968;
    R(10) = gm_u32(sp + 164);
    R(9) = gm_u32(sp + 168);
    R(8) = gm_u32(sp + 172);
    R(7) = gm_u32(sp + 152);
    R(6) = gm_u32(sp + 156);
    R(0) = gm_u32(sp + 160);
    gm_set_u32(R(29) + 984, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80122E08u, __register_global_object_802DC780);
    R(3) = R(28) + 1252;
    R(6) = R(28) + 1264;
    R(5) = R(28) + 1276;
    NV_R(27, gm_u32(R(28) + 1252));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1784;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1048;
    R(10) = gm_u32(R(28) + 1264);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1276);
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
    BL(0x80122E68u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1048;
    NV_R(27, gm_u32(sp + 140));
    R(12) = gm_u32(sp + 144);
    R(4) = R(31) + 12592;
    R(11) = gm_u32(sp + 148);
    R(5) = R(29) + 1032;
    R(10) = gm_u32(sp + 128);
    R(9) = gm_u32(sp + 132);
    R(8) = gm_u32(sp + 136);
    R(7) = gm_u32(sp + 116);
    R(6) = gm_u32(sp + 120);
    R(0) = gm_u32(sp + 124);
    gm_set_u32(R(29) + 1048, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80122EC4u, __register_global_object_802DC780);
    R(3) = R(28) + 1288;
    R(6) = R(28) + 1300;
    R(5) = R(28) + 1312;
    NV_R(27, gm_u32(R(28) + 1288));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1808;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1112;
    R(10) = gm_u32(R(28) + 1300);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1312);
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
    BL(0x80122F24u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1112;
    NV_R(27, gm_u32(sp + 104));
    R(12) = gm_u32(sp + 108);
    R(4) = R(31) + 12592;
    R(11) = gm_u32(sp + 112);
    R(5) = R(29) + 1096;
    R(10) = gm_u32(sp + 92);
    R(9) = gm_u32(sp + 96);
    R(8) = gm_u32(sp + 100);
    R(7) = gm_u32(sp + 80);
    R(6) = gm_u32(sp + 84);
    R(0) = gm_u32(sp + 88);
    gm_set_u32(R(29) + 1112, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x80122F80u, __register_global_object_802DC780);
    R(3) = R(28) + 1324;
    R(6) = R(28) + 1336;
    R(5) = R(28) + 1348;
    NV_R(27, gm_u32(R(28) + 1324));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1832;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1176;
    R(10) = gm_u32(R(28) + 1336);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1348);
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
    BL(0x80122FE0u, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1176;
    NV_R(27, gm_u32(sp + 68));
    R(12) = gm_u32(sp + 72);
    R(4) = R(31) + 12592;
    R(11) = gm_u32(sp + 76);
    R(5) = R(29) + 1160;
    R(10) = gm_u32(sp + 56);
    R(9) = gm_u32(sp + 60);
    R(8) = gm_u32(sp + 64);
    R(7) = gm_u32(sp + 44);
    R(6) = gm_u32(sp + 48);
    R(0) = gm_u32(sp + 52);
    gm_set_u32(R(29) + 1176, R(30));
    gm_set_u32(R(3) + 12, R(27));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x8012303Cu, __register_global_object_802DC780);
    R(3) = R(28) + 1360;
    R(6) = R(28) + 1372;
    R(5) = R(28) + 1384;
    NV_R(27, gm_u32(R(28) + 1360));
    R(12) = gm_u32(R(3) + 4);
    R(4) = R(28) + 1856;
    R(11) = gm_u32(R(3) + 8);
    R(3) = R(29) + 1240;
    R(10) = gm_u32(R(28) + 1372);
    R(9) = gm_u32(R(6) + 4);
    R(8) = gm_u32(R(6) + 8);
    R(7) = gm_u32(R(28) + 1384);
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
    BL(0x8012309Cu, hle___ct__12dStateBase_cFPCc);
    R(3) = R(29) + 1240;
    NV_R(28, gm_u32(sp + 32));
    R(12) = gm_u32(sp + 36);
    R(7) = R(27);
    R(11) = gm_u32(sp + 40);
    R(4) = R(31) + 12592;
    R(10) = gm_u32(sp + 20);
    R(5) = R(29) + 1224;
    R(9) = gm_u32(sp + 24);
    R(8) = gm_u32(sp + 28);
    R(6) = gm_u32(sp + 12);
    R(0) = gm_u32(sp + 16);
    gm_set_u32(R(29) + 1240, R(30));
    gm_set_u32(R(3) + 12, R(28));
    gm_set_u32(R(3) + 16, R(12));
    gm_set_u32(R(3) + 20, R(11));
    gm_set_u32(R(3) + 24, R(10));
    gm_set_u32(R(3) + 28, R(9));
    gm_set_u32(R(3) + 32, R(8));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(6));
    gm_set_u32(R(3) + 44, R(0));
    BL(0x801230F8u, __register_global_object_802DC780);
    R(11) = sp + 736;
}

/* 0x80124C00: dLastActor_c build (profile LASTACTOR, 749): new dLastActor_c */
static void la_build(GM_CTX) {
    I2_FN(0x80124C00u);
    R(3) = 112;
    BL(0x80124C18u, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!(CR_BIT(ctx, 2))) {
        BL(0x80124C28u, hle___ct__7dBase_cFv);
        R(3) = 0x80320000u;
        R(3) = R(3) + 18912;
        gm_set_u32(R(31) + 96, R(3));
    }
    R(3) = R(31);
}

/* 0x80124C50: dLastActor_c::create (vtable 0x803249E0 + 0x8) */
static void la_create(GM_CTX) {
    R(3) = 1;
}

/* 0x80124C60: dLastActor_c::doDelete (vtable 0x803249E0 + 0x14) */
static void la_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x80124C70: dLastActor_c::execute (vtable 0x803249E0 + 0x20) */
static void la_execute(GM_CTX) {
    I2_FN(0x80124C70u);
    R(0) = gm_u32(R(13) - 18096);
    if (CMPS(R(0), 0) != 0) {
        R(0) = gm_u16(R(13) - 28494);
        if (CMPU(R(0), 0x3u) == 0) {
            BL(0x80124C98u, calcGroupForWm__15EffectManager_cFv_80093A50);
        } else {
            if (CMPU(R(0), 0x8u) == 0) {
                R(3) = gm_u32(R(13) - 21704);
                R(0) = gm_u8(R(3) + 412);
                if (CMPS(R(0), 0) == 0 || (R(0) = gm_u8(R(3) + 413), CMPS(R(0), 0) != 0)) {
                    BL(0x80124CC4u, calcGroup__15EffectManager_cFv_80093530);
                }
            } else {
                BL(0x80124CCCu, calcGroup__15EffectManager_cFv_80093530);
            }
        }
    }
    BL(0x80124CD0u, hle_setGameStop__8dGameComFv);
    R(4) = gm_u8(R(13) - 22920);
    R(3) = 1;
    R(0) = gm_u8(R(13) - 22919);
    gm_set_u8(R(13) - 22918, R(4));
    gm_set_u8(R(13) - 22917, R(0));
}

/* 0x80124D00: dLastActor_c::draw (vtable 0x803249E0 + 0x2C) */
static void la_draw(GM_CTX) {
    R(3) = 1;
}

/* 0x80124D10: dLastActor_c::dtor (vtable 0x803249E0 + 0x48) */
static void la_dtor(GM_CTX) {
    I2_FN(0x80124D10u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2) && (R(4) = 0, BL(0x80124D3Cu, hle___dt__7dBase_cFv), CMPS(R(31), 0) > 0)) {
        R(3) = R(30);
        BL(0x80124D4Cu, hle__Z17FreeFromGameHeap1Pv);
    }
    R(3) = R(30);
}

/* 0x80124D70: daMask_c build (profile MASK, 604): new daMask_c */
static void mk_build(GM_CTX) {
    I2_FN(0x80124D70u);
    R(3) = 1296;
    BL(0x80124D8Cu, hle_AllocateMemoryBlock);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        BL(0x80124D9Cu, hle___ct__13dStageActor_cFv);
        R(3) = 0x80320000u;
        R(4) = 0x80070000u;
        R(3) = R(3) + 19004;
        R(5) = 0x80070000u;
        gm_set_u32(R(30) + 96, R(3));
        R(3) = R(30) + 980;
        R(4) = R(4) - 28640;
        R(5) = R(5) - 28576;
        R(6) = 28;
        R(7) = 5;
        BL(0x80124DC8u, __construct_array_802DC9A0);
        R(3) = 0x80310000u;
        LFS(0, R(2) - 22944);
        R(3) = R(3) + 30840;
        gm_set_u32(R(30) + 1120, R(3));
        NV_R(31, 0);
        STFS(R(30) + 1136, 0);
        R(3) = R(30) + 1148;
        gm_set_u32(R(30) + 1140, R(31));
        gm_set_u32(R(30) + 1144, R(31));
        BL(0x80124DF0u, hle_fn_800CCD90);
        R(6) = 0x80310000u;
        R(5) = 0x80310000u;
        R(6) = R(6) + 30816;
        gm_set_u32(R(30) + 1204, R(6));
        LFS(0, R(2) - 22944);
        R(4) = 0x80370000u;
        STFS(R(30) + 1220, 0);
        R(5) = R(5) + 30792;
        R(3) = R(4) + 32200;
        gm_set_u32(R(30) + 1224, R(31));
        gm_set_u32(R(30) + 1228, R(31));
        gm_set_u32(R(30) + 1232, R(6));
        STFS(R(30) + 1248, 0);
        gm_set_u32(R(30) + 1252, R(31));
        gm_set_u32(R(30) + 1256, R(31));
        gm_set_u32(R(30) + 1260, R(5));
        LFS(1, R(3) + 8);
        LFS(2, R(3) + 4);
        LFS(3, R(4) + 32200);
        STFS(R(30) + 1264, 3);
        STFS(R(30) + 1268, 2);
        STFS(R(30) + 1272, 1);
        STFS(R(30) + 1276, 0);
        STFS(R(30) + 1280, 0);
        gm_set_u32(R(30) + 1284, R(31));
        gm_set_u32(R(30) + 1288, R(31));
    }
    R(3) = R(30);
}

/* 0x80124E80: daMask_c::create (vtable 0x80324A3C + 0x8) */
static void mk_create(GM_CTX) {
    I2_FN(0x80124E80u);
    NV_R(31, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(0) = R(0) & 0xFu;
    gm_set_u8(R(3) + 914, R(0));
    if (CMPU(R(0), 0x8u) >= 0) {
        R(3) = 2;
    } else {
        R(12) = gm_u32(R(3) + 1148);
        R(4) = R(3) + 980;
        R(5) = 7;
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        R(3) = R(3) + 1148;
        { ctx->lr = 0x80124ECCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1204);
        R(3) = R(31) + 1204;
        R(4) = R(31) + 1008;
        R(5) = 3;
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        { ctx->lr = 0x80124EE8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1232);
        R(3) = R(31) + 1232;
        R(4) = R(31) + 1092;
        R(5) = 2;
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        { ctx->lr = 0x80124F04u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1260);
        R(3) = R(31) + 1260;
        R(4) = R(31) + 1036;
        R(5) = 4;
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        { ctx->lr = 0x80124F20u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(31) + 1120);
        R(3) = R(31) + 1120;
        R(4) = R(31) + 1064;
        R(5) = 0;
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        { ctx->lr = 0x80124F3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = 0;
        gm_set_u8(R(31) + 910, R(0));
        R(3) = 3;
        R(4) = 3;
        R(5) = 2;
        BL(0x80124F54u, hle_fn_80081BE0);
        if (CMPS(R(3), 0) != 0) {
            R(0) = 1;
            gm_set_u8(R(31) + 1292, R(0));
        }
        R(3) = 1;
    }
}

/* 0x80124F80: daMask_c::execute (vtable 0x80324A3C + 0x20) */
static void mk_execute(GM_CTX) {
    I2_FN(0x80124F80u);
    NV_R(31, R(3));
    BL(0x80124F98u, hle_fn_80125F70);
    if (CMPS(R(3), 0) == 0 && (R(3) = R(31), BL(0x80124FA8u, hle_fn_80125FA0), CMPS(R(3), 0) == 0)) {
        R(4) = 0;
    } else {
        R(4) = 1;
    }
    R(3) = R(31) + 1120;
    BL(0x80124FC4u, hle_fn_800CCA70);
    R(3) = R(31);
    BL(0x80124FCCu, hle_fn_80125450);
    R(0) = gm_u8(R(13) - 22918);
    R(3) = 1;
    R(4) = R(0) & 0x2u;
    R(0) = (uint32_t)-(int32_t)R(4);
    R(0) = R(0) | R(4);
    R(0) = rotl32(R(0), 1) & 0x1u;
    gm_set_u8(R(31) + 976, R(0));
}

/* 0x80125000: daMask_c::draw (vtable 0x80324A3C + 0x2C) */
static void mk_draw(GM_CTX) {
    I2_FN(0x80125000u);
    NV_R(31, R(3));
    BL(0x80125018u, hle_fn_80125D20);
    if (CMPS(R(3), 0) == 0) {
        R(3) = 1;
    } else {
        LFS(1, R(31) + 940);
        LFS(0, R(2) - 22940);
        ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
        ctx->f[1].d = frsp(ctx->f[1].d);
        cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        R(0) = ctx->cr;
        R(0) = rotl32(R(0), 3) & 0x1u;
        if (CMPS(R(0), 0) == 0) {
            R(3) = R(31);
            BL(0x80125054u, hle_fn_801250D0);
        }
        LFS(1, R(31) + 948);
        LFS(0, R(2) - 22940);
        ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
        ctx->f[1].d = frsp(ctx->f[1].d);
        cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        R(0) = ctx->cr;
        R(0) = rotl32(R(0), 3) & 0x1u;
        if (CMPS(R(0), 0) != 0) {
            LFS(1, R(31) + 952);
            ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
            ctx->f[1].d = frsp(ctx->f[1].d);
            cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            R(0) = ctx->cr;
            R(0) = rotl32(R(0), 3) & 0x1u;
            if (CMPS(R(0), 0) == 0) {
                R(3) = R(31);
                BL(0x801250A0u, hle_fn_80125140);
            }
        } else {
            R(3) = R(31);
            BL(0x801250A0u, hle_fn_80125140);
        }
        R(3) = 1;
    }
}

/* 0x801250C0: daMask_c::doDelete (vtable 0x80324A3C + 0x14) */
static void mk_doDelete(GM_CTX) {
    R(3) = 1;
}

/* 0x801250D0: (by use) */
static void mk_801250d0(GM_CTX) {
    I2_FN(0x801250D0u);
    NV_R(30, R(3));
    R(4) = gm_u32(R(13) - 22240);
    NV_R(31, gm_u8(R(4) + 32));
    BL(0x801250F4u, hle_fn_800CD240);
    R(0) = R(3) & 0xFFu;
    if (CMPS(R(0), 0) == 0 && ((R(0) = R(31) - 16, CMPU(R(0), 0x2u) <= 0) || CMPS(R(31), 48) == 0)) {
        R(12) = gm_u32(R(30) + 1120);
        R(3) = R(30) + 1120;
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80125124u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x80125140: (by use) */
static void mk_80125140(GM_CTX) {
    I2_FN(0x80125140u);
    NV_R(30, R(3));
    R(4) = gm_u32(R(13) - 22240);
    NV_R(31, gm_u8(R(4) + 32));
    BL(0x80125164u, hle_fn_800CD240);
    R(0) = R(3) & 0xFFu;
    if (CMPS(R(0), 0) == 0) {
        if (CMPS(R(31), 33) != 0) {
            if (CMPS(R(31), 32) != 0 && CMPS(R(31), 35) != 0) {
                if (CMPS(R(31), 34) == 0 || CMPS(R(31), 36) == 0 || CMPS(R(31), 48) == 0) {
                    R(12) = gm_u32(R(30) + 1204);
                    R(3) = R(30) + 1204;
                    R(12) = gm_u32(R(12) + 16);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x801251E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            } else {
                R(12) = gm_u32(R(30) + 1260);
                R(3) = R(30) + 1260;
                R(12) = gm_u32(R(12) + 16);
                ctx->ctr = R(12);
                { ctx->lr = 0x801251CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        } else {
            R(12) = gm_u32(R(30) + 1148);
            R(3) = R(30) + 1148;
            R(12) = gm_u32(R(12) + 16);
            ctx->ctr = R(12);
            { ctx->lr = 0x801251B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(12) = gm_u32(R(30) + 1232);
    R(3) = R(30) + 1232;
    R(12) = gm_u32(R(12) + 16);
    ctx->ctr = R(12);
    { ctx->lr = 0x801251F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80125210: (by use) */
static void mk_80125210(GM_CTX) {
    LFS(3, R(3) + 928);
    LFS(2, R(3) + 932);
    LFS(0, R(3) + 936);
    STFS(R(3) + 1124, 3);
    STFS(R(3) + 1128, 2);
    STFS(R(3) + 1132, 0);
    STFS(R(3) + 1136, 1);
    { uint32_t ea_ = R(3) + 1120; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80125240: (by use) */
static void mk_80125240(GM_CTX) {
    LFS(3, R(3) + 928);
    LFS(2, R(3) + 932);
    LFS(0, R(3) + 936);
    STFS(R(3) + 1208, 3);
    STFS(R(3) + 1212, 2);
    STFS(R(3) + 1216, 0);
    STFS(R(3) + 1220, 1);
    { uint32_t ea_ = R(3) + 1204; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x80125270: (by use) */
static void mk_80125270(GM_CTX) {
    LFS(3, R(3) + 928);
    LFS(2, R(3) + 932);
    LFS(0, R(3) + 936);
    STFS(R(3) + 1236, 3);
    STFS(R(3) + 1240, 2);
    STFS(R(3) + 1244, 0);
    STFS(R(3) + 1248, 1);
    { uint32_t ea_ = R(3) + 1232; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x801252A0: (by use) */
static void mk_801252a0(GM_CTX) {
    LFS(4, R(3) + 928);
    LFS(3, R(3) + 932);
    LFS(0, R(3) + 936);
    STFS(R(3) + 1264, 4);
    STFS(R(3) + 1268, 3);
    STFS(R(3) + 1272, 0);
    STFS(R(3) + 1276, 1);
    STFS(R(3) + 1280, 2);
    { uint32_t ea_ = R(3) + 1260; R(12) = gm_u32(ea_); R(3) = ea_; }
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ppc_call_indirect(ctx, base, ctx->ctr); return; }
}

/* 0x801252D0: (by use) */
static void mk_801252d0(GM_CTX) {
    I2_FN(0x801252D0u);
    gptr sp = gm_frame_sp;
    NV_R(31, R(3));
    R(0) = gm_u8(R(13) - 21368);
    R(0) = (uint32_t)(int8_t)R(0);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0x80370000u;
        LFS(2, R(2) - 22936);
        R(3) = R(4) + 23560;
        LFS(1, R(2) - 22932);
        LFS(0, R(2) - 22944);
        R(0) = 1;
        STFS(R(4) + 23560, 2);
        STFS(R(3) + 4, 1);
        STFS(R(3) + 8, 0);
        gm_set_u8(R(13) - 21368, R(0));
    }
    R(0) = gm_u8(R(13) - 21367);
    R(0) = (uint32_t)(int8_t)R(0);
    if (CMPS(R(0), 0) == 0) {
        R(4) = 0x80370000u;
        LFS(1, R(2) - 22932);
        R(3) = R(4) + 23572;
        LFS(0, R(2) - 22944);
        R(0) = 1;
        STFS(R(4) + 23572, 1);
        STFS(R(3) + 4, 1);
        STFS(R(3) + 8, 0);
        gm_set_u8(R(13) - 21367, R(0));
    }
    LFS(0, R(2) - 22944);
    R(3) = R(31);
    LFS(1, R(2) - 22928);
    STFS(sp + 8, 1);
    NV_R(29, gm_u32(R(13) - 22320));
    STFS(sp + 12, 0);
    STFS(sp + 16, 0);
    BL(0x80125370u, hle_fn_80125F10);
    R(0) = gm_u8(R(31) + 914);
    NV_R(30, R(3));
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(29) + R(0);
    R(3) = gm_u32(R(3) + 4);
    BL(0x80125388u, hle_getAccVerticalAngleX__14dGameKeyCore_cFv);
    R(0) = gm_u8(R(30) + 840);
    R(3) = rotl32(R(3), 16) & 0xFFFFu;
    NV_R(29, (uint32_t)(int16_t)R(3));
    if (CMPS(R(0), 0) == 0) {
        R(3) = R(31) + 964;
        R(4) = 0;
        R(5) = 14;
        R(6) = 4096;
        R(7) = 512;
        BL(0x801253B4u, hle_fn_8015F200);
    } else {
        R(3) = R(31) + 964;
        R(4) = (uint32_t)-32767;
        R(5) = 14;
        R(6) = 4096;
        R(7) = 512;
        BL(0x801253D0u, hle_fn_8015F200);
    }
    LFS(0, R(2) - 22924);
    R(3) = R(31) + 1148;
    R(0) = (uint32_t)(int16_t)gm_u16(R(31) + 964);
    LFS(6, R(31) + 928);
    LFS(5, R(31) + 932);
    LFS(4, R(31) + 936);
    LFS(3, sp + 8);
    LFS(2, sp + 12);
    LFS(1, sp + 16);
    STFS(R(31) + 1152, 6);
    STFS(R(31) + 1156, 5);
    STFS(R(31) + 1160, 4);
    STFS(R(31) + 1164, 3);
    STFS(R(31) + 1168, 2);
    STFS(R(31) + 1172, 1);
    gm_set_u16(R(31) + 1176, R(0));
    gm_set_u16(R(31) + 1178, R(29));
    STFS(R(31) + 1180, 0);
    STFS(R(31) + 1184, 0);
    R(12) = gm_u32(R(31) + 1148);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8012542Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
}

/* 0x80125450: (by use) */
static void mk_80125450(GM_CTX) {
    I2_FN(0x80125450u);
    NV_R(30, R(3));
    BL(0x8012546Cu, hle_fn_800CD240);
    R(0) = R(3) & 0xFFu;
    R(3) = gm_u32(R(13) - 22240);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    R(3) = gm_u8(R(3) + 32);
    if (!(CR_BIT(ctx, 2))) {
        if (CMPS(R(0), 0) != 0 || CMPS(R(3), 0) != 0) {
            R(3) = R(30);
            BL(0x8012549Cu, hle_fn_80125F10);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(31, R(3));
            if (!(CR_BIT(ctx, 2))) {
                LFS(0, R(3) + 172);
                STFS(R(30) + 916, 0);
                LFS(0, R(3) + 176);
                STFS(R(30) + 920, 0);
                LFS(0, R(3) + 180);
                R(3) = R(30);
                STFS(R(30) + 924, 0);
                BL(0x801254C8u, hle_fn_80125F70);
                if (CMPS(R(3), 0) == 0 && (R(3) = R(31), R(4) = 75, BL(0x801254DCu, hle_testFlag__10daPlBase_cFi), CMPS(R(3), 0) != 0)) {
                    R(3) = gm_u32(R(31) + 4104);
                    BL(0x801254ECu, hle_search__7fBase_cFUi);
                    if (CMPS(R(3), 0) != 0 && (R(0) = gm_u16(R(3) + 8), CMPU(R(0), 0xEu) == 0)) {
                        LFS(0, R(3) + 172);
                        STFS(R(30) + 928, 0);
                        LFS(0, R(2) - 22920);
                        LFS(2, R(3) + 176);
                        STFS(R(30) + 932, 2);
                        LFS(1, R(3) + 180);
                        STFS(R(30) + 936, 1);
                        LFS(1, R(3) + 4144);
                        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
                        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
                        STFS(R(30) + 932, 0);
                    } else {
                        LFS(0, R(30) + 916);
                        LFS(2, R(30) + 920);
                        LFS(1, R(30) + 924);
                        STFS(R(30) + 928, 0);
                        LFS(0, R(2) - 22920);
                        STFS(R(30) + 932, 2);
                        STFS(R(30) + 936, 1);
                        LFS(1, R(31) + 4144);
                        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
                        ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
                        STFS(R(30) + 932, 0);
                    }
                } else {
                    LFS(1, R(31) + 4144);
                    LFS(0, R(2) - 22916);
                    if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
                        ctx->f[1].u = ctx->f[0].u;
                    }
                    LFS(0, R(2) - 22920);
                    LFS(3, R(30) + 916);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
                    LFS(2, R(30) + 920);
                    LFS(1, R(30) + 924);
                    STFS(R(30) + 928, 3);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d + ctx->f[0].d);
                    STFS(R(30) + 936, 1);
                    STFS(R(30) + 932, 0);
                }
                R(3) = R(30);
                BL(0x801255A0u, hle_fn_80125F70);
                if (CMPS(R(3), 0) != 0) {
                    R(0) = gm_u8(R(31) + 840);
                    LFS(1, R(2) - 22912);
                    if (CMPU(R(0), 0x1u) == 0) {
                        ctx->f[1].u = ctx->f[1].u ^ 0x8000000000000000ull;
                    }
                    LFS(0, R(30) + 928);
                    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d + ctx->f[1].d);
                    STFS(R(30) + 928, 0);
                }
                R(3) = R(30);
                BL(0x801255D0u, hle_fn_80125670);
                LFS(1, R(30) + 940);
                LFS(0, R(2) - 22940);
                ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                ctx->f[1].d = frsp(ctx->f[1].d);
                cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                R(0) = ctx->cr;
                R(0) = rotl32(R(0), 3) & 0x1u;
                if (CMPS(R(0), 0) == 0) {
                    R(3) = R(30);
                    BL(0x801255FCu, hle_fn_80125A30);
                }
                R(3) = R(30);
                BL(0x80125604u, hle_fn_80125830);
                LFS(1, R(30) + 948);
                LFS(0, R(2) - 22940);
                ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                ctx->f[1].d = frsp(ctx->f[1].d);
                cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                R(0) = ctx->cr;
                R(0) = rotl32(R(0), 3) & 0x1u;
                if (CMPS(R(0), 0) != 0) {
                    LFS(1, R(30) + 952);
                    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
                    ctx->f[1].d = frsp(ctx->f[1].d);
                    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                    R(0) = ctx->cr;
                    R(0) = rotl32(R(0), 3) & 0x1u;
                    if (CMPS(R(0), 0) != 0) {
                        return;
                    }
                }
                R(3) = R(30);
                BL(0x80125650u, hle_fn_80125A90);
            }
        }
    }
}

/* 0x80125670: (by use) */
static void mk_80125670(GM_CTX) {
    I2_FN(0x80125670u);
    NV_R(31, R(3));
    BL(0x801256A0u, hle_fn_80125B80);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    LFS(31, R(2) - 22908);
    LFS(30, R(2) - 22904);
    LFS(29, R(2) - 22924);
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(2) - 22944);
        STFS(R(31) + 944, 0);
    } else {
        R(3) = R(31);
        BL(0x801256C8u, hle_fn_80125F10);
        BL(0x801256CCu, hle_fn_800CD240);
        R(0) = R(3) & 0xFFu;
        CR0(ctx, R(0));
        R(3) = gm_u32(R(13) - 22240);
        R(0) = gm_u8(R(3) + 32);
        if (CR_BIT(ctx, 2)) {
            if (CMPS(R(0), 16) != 0 && CMPS(R(0), 48) != 0) {
                if (CMPS(R(0), 17) != 0) {
                    if (CMPS(R(0), 18) == 0) {
                        R(3) = R(31);
                        BL(0x80125798u, hle_fn_80125F70);
                        if (CMPS(R(3), 0) == 0 && (R(3) = R(31), BL(0x801257A8u, hle_fn_80125FA0), CMPS(R(3), 0) == 0)) {
                            R(3) = 0x802F0000u;
                            R(3) = R(3) + 19816;
                            LFS(0, R(3) + 44);
                            STFS(R(31) + 944, 0);
                        } else {
                            R(3) = 0x802F0000u;
                            R(3) = R(3) + 19816;
                            LFS(0, R(3) + 48);
                            STFS(R(31) + 944, 0);
                        }
                    }
                } else {
                    R(3) = R(31);
                    BL(0x80125750u, hle_fn_80125F70);
                    if (CMPS(R(3), 0) == 0 && (R(3) = R(31), BL(0x80125760u, hle_fn_80125FA0), CMPS(R(3), 0) == 0)) {
                        R(3) = 0x802F0000u;
                        R(3) = R(3) + 19816;
                        LFS(0, R(3) + 24);
                        STFS(R(31) + 944, 0);
                    } else {
                        R(3) = 0x802F0000u;
                        R(3) = R(3) + 19816;
                        LFS(0, R(3) + 28);
                        STFS(R(31) + 944, 0);
                    }
                }
            } else {
                R(3) = R(31);
                BL(0x80125708u, hle_fn_80125F70);
                if (CMPS(R(3), 0) == 0 && (R(3) = R(31), BL(0x80125718u, hle_fn_80125FA0), CMPS(R(3), 0) == 0)) {
                    R(3) = 0x802F0000u;
                    R(3) = R(3) + 19816;
                    LFS(0, R(3) + 4);
                    STFS(R(31) + 944, 0);
                } else {
                    R(3) = 0x802F0000u;
                    R(3) = R(3) + 19816;
                    LFS(0, R(3) + 8);
                    STFS(R(31) + 944, 0);
                }
            }
        } else {
            BL(0x801257DCu, hle_fn_800CD220);
            STFS(R(31) + 944, 1);
        }
    }
    ctx->f[2].u = ctx->f[31].u;
    LFS(1, R(31) + 944);
    ctx->f[3].u = ctx->f[30].u;
    R(3) = R(31) + 940;
    ctx->f[4].u = ctx->f[29].u;
    BL(0x801257F8u, hle_fn_8015F140);
}

/* 0x80125830: (by use) */
static void mk_80125830(GM_CTX) {
    I2_FN(0x80125830u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(3));
    BL(0x80125864u, hle_fn_80125CC0);
    LFS(2, R(2) - 22900);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    LFS(1, R(2) - 22896);
    LFS(0, R(2) - 22924);
    STFS(sp + 16, 2);
    LFS(31, R(2) - 22892);
    STFS(sp + 12, 1);
    LFS(30, R(2) - 22912);
    STFS(sp + 8, 0);
    LFS(29, R(2) - 22888);
    if (CR_BIT(ctx, 2)) {
        LFS(0, R(2) - 22944);
        STFS(R(30) + 956, 0);
        STFS(R(30) + 960, 0);
    } else {
        R(3) = R(30);
        BL(0x801258A8u, hle_fn_80125F10);
        NV_R(31, R(3));
        BL(0x801258B0u, hle_fn_800CD240);
        R(0) = R(3) & 0xFFu;
        CR0(ctx, R(0));
        R(3) = gm_u32(R(13) - 22240);
        R(0) = gm_u8(R(3) + 32);
        if (CR_BIT(ctx, 2)) {
            if (CMPS(R(0), 34) != 0) {
                if (CMPS(R(0), 36) != 0 && CMPS(R(0), 48) != 0) {
                    R(3) = 0x802F0000u;
                    R(3) = R(3) + 19816;
                    LFS(0, R(3) + 44);
                    STFS(R(30) + 956, 0);
                } else {
                    R(3) = R(30);
                    BL(0x80125930u, hle_fn_80125F70);
                    if (CMPS(R(3), 0) != 0) {
                        R(3) = 0x802F0000u;
                        R(3) = R(3) + 19876;
                        LFS(0, R(3) + 96);
                        STFS(R(30) + 956, 0);
                    } else {
                        R(5) = 0x802F0000u;
                        R(3) = R(30);
                        R(5) = R(5) + 19876;
                        R(4) = sp + 16;
                        LFS(0, R(5) + 84);
                        R(5) = sp + 12;
                        STFS(R(30) + 956, 0);
                        R(6) = sp + 8;
                        BL(0x80125970u, hle_fn_80126310);
                    }
                }
            } else {
                R(3) = R(30);
                BL(0x801258E4u, hle_fn_80125F70);
                if (CMPS(R(3), 0) != 0) {
                    R(3) = 0x802F0000u;
                    R(3) = R(3) + 19876;
                    LFS(0, R(3) + 56);
                    STFS(R(30) + 956, 0);
                } else {
                    R(5) = 0x802F0000u;
                    R(3) = R(30);
                    R(5) = R(5) + 19876;
                    R(4) = sp + 16;
                    LFS(0, R(5) + 44);
                    R(5) = sp + 12;
                    STFS(R(30) + 956, 0);
                    R(6) = sp + 8;
                    BL(0x80125924u, hle_fn_80126310);
                }
            }
        } else {
            BL(0x8012598Cu, hle_fn_800CD230);
            STFS(R(30) + 956, 1);
        }
        R(12) = gm_u32(R(31) + 96);
        R(3) = R(31);
        R(12) = gm_u32(R(12) + 980);
        ctx->ctr = R(12);
        { ctx->lr = 0x801259A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            LFS(0, R(2) - 22884);
            STFS(R(30) + 960, 0);
            LFS(30, R(2) - 22880);
            LFS(29, R(2) - 22876);
        } else {
            LFS(0, R(2) - 22944);
            STFS(R(30) + 960, 0);
        }
    }
    LFS(1, R(30) + 956);
    R(3) = R(30) + 948;
    LFS(2, sp + 16);
    LFS(3, sp + 12);
    LFS(4, sp + 8);
    BL(0x801259E0u, hle_fn_8015F140);
    ctx->f[2].u = ctx->f[31].u;
    LFS(1, R(30) + 960);
    ctx->f[3].u = ctx->f[30].u;
    R(3) = R(30) + 952;
    ctx->f[4].u = ctx->f[29].u;
    BL(0x801259F8u, hle_fn_8015F140);
}

/* 0x80125A30: (by use) */
static void mk_80125a30(GM_CTX) {
    I2_FN(0x80125A30u);
    NV_R(31, R(3));
    BL(0x80125A48u, hle_fn_800CD240);
    R(0) = R(3) & 0xFFu;
    CR0(ctx, R(0));
    R(3) = gm_u32(R(13) - 22240);
    R(3) = gm_u8(R(3) + 32);
    if (CR_BIT(ctx, 2) && ((R(0) = R(3) - 16, CMPU(R(0), 0x2u) <= 0) || CMPS(R(3), 48) == 0)) {
        LFS(1, R(31) + 940);
        R(3) = R(31);
        BL(0x80125A78u, hle_fn_80125210);
    }
}

/* 0x80125A90: (by use) */
static void mk_80125a90(GM_CTX) {
    I2_FN(0x80125A90u);
    NV_R(29, R(3));
    BL(0x80125AB0u, hle_fn_800CD240);
    R(4) = gm_u32(R(13) - 22240);
    NV_R(31, R(3));
    R(3) = R(29);
    NV_R(30, gm_u8(R(4) + 32));
    BL(0x80125AC4u, hle_fn_80125F10);
    R(0) = R(31) & 0xFFu;
    if (CMPS(R(0), 0) == 0) {
        if (CMPS(R(30), 32) != 0) {
            if (CMPS(R(30), 33) != 0) {
                if (CMPS(R(30), 35) != 0) {
                    if (CMPS(R(30), 34) == 0 || CMPS(R(30), 36) == 0 || CMPS(R(30), 48) == 0) {
                        LFS(1, R(29) + 948);
                        R(3) = R(29);
                        BL(0x80125B50u, hle_fn_80125240);
                    }
                } else {
                    R(4) = 0x802F0000u;
                    R(3) = R(29);
                    R(4) = R(4) + 19876;
                    LFS(1, R(4) + 64);
                    LFS(2, R(4) + 68);
                    BL(0x80125B40u, hle_fn_801252A0);
                }
            } else {
                R(3) = R(29);
                BL(0x80125B24u, hle_fn_801252D0);
            }
        } else {
            R(4) = 0x802F0000u;
            R(3) = R(29);
            R(4) = R(4) + 19876;
            LFS(1, R(4) + 4);
            LFS(2, R(4) + 8);
            BL(0x80125B18u, hle_fn_801252A0);
        }
    }
    LFS(1, R(29) + 952);
    R(3) = R(29);
    BL(0x80125B5Cu, hle_fn_80125270);
}

/* 0x80125B80: (by use) */
static void mk_80125b80(GM_CTX) {
    I2_FN(0x80125B80u);
    gptr sp = gm_frame_sp;
    R(4) = 2;
    NV_R(30, 0);
    NV_R(29, R(3));
    LFS(0, R(3) + 928);
    STFS(sp + 8, 0);
    LFS(0, R(3) + 932);
    STFS(sp + 12, 0);
    LFS(0, R(3) + 936);
    STFS(sp + 16, 0);
    R(3) = gm_u32(R(13) - 22704);
    BL(0x80125BC4u, hle_fn_80077980);
    if (CMPS(R(3), 0) != 0) {
        NV_R(31, 0);
        for (;;) {
            R(3) = R(29);
            R(4) = R(31);
            R(5) = sp + 20;
            BL(0x80125BE0u, hle_fn_80125D90);
            if (CMPU(R(31), 0x1u) > 0) {
                if (CMPS(R(31), 2) == 0) {
                    R(3) = R(29);
                    R(4) = sp + 8;
                    R(5) = sp + 20;
                    BL(0x80125C24u, hle_fn_801260E0);
                    if (CMPS(R(3), 0) != 0) {
                        NV_R(30, 1);
                    }
                }
            } else {
                R(3) = R(29);
                R(4) = sp + 8;
                R(5) = sp + 20;
                BL(0x80125C04u, hle_fn_80125FF0);
                if (CMPS(R(3), 0) != 0) {
                    NV_R(30, 1);
                }
            }
            NV_R(31, (R(31) + 1));
            if (CMPS(R(31), 3) < 0) {
                GM_LOOP();
                continue;
            }
            break;
        }
    }
    R(3) = R(29);
    BL(0x80125C44u, hle_fn_80125F10);
    NV_R(29, R(3));
    BL(0x80125C4Cu, hle_fn_80057CD0);
    R(0) = cntlzw(R(3));
    NV_R(31, rotl32(R(0), 27) & 0x7FFFFFFu);
    BL(0x80125C58u, hle_isCaveMask__8dMaskMngFv);
    if (CMPS(R(3), 0) != 0) {
        R(3) = R(29);
        R(4) = 4;
        BL(0x80125C6Cu, hle_testFlag__10daPlBase_cFi);
        if (CMPS(R(3), 0) != 0) {
            R(3) = 0;
            return;
        } else {
            if (CMPS(R(30), 0) != 0 && CMPS(R(31), 0) == 0) {
                R(3) = 1;
                return;
            }
        }
    }
    R(3) = 0;
}

/* 0x80125CC0: (by use) */
static void mk_80125cc0(GM_CTX) {
    I2_FN(0x80125CC0u);
    NV_R(31, R(3));
    BL(0x80125CD8u, hle_fn_800CD250);
    if (CMPS(R(3), 0) != 0 && (R(3) = R(31), BL(0x80125CE8u, hle_fn_80125F10), BL(0x80125CECu, hle_fn_80057CD0), R(0) = cntlzw(R(3)), R(0) = rotl32(R(0), 27) & 0x7FFFFFFu, CMPS(R(0), 0) == 0)) {
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x80125D20: (by use) */
static void mk_80125d20(GM_CTX) {
    I2_FN(0x80125D20u);
    BL(0x80125D34u, hle_fn_80125F10);
    NV_R(31, R(3));
    BL(0x80125D3Cu, hle_fn_800CD240);
    R(0) = R(3) & 0xFFu;
    R(3) = gm_u32(R(13) - 22240);
    cr_cmp_u(ctx, 0, R(0), 0x1u);
    R(3) = gm_u8(R(3) + 32);
    if (!CR_BIT(ctx, 2) && (CMPS(R(0), 0) != 0 || CMPS(R(3), 0) != 0)) {
        if (CMPS(R(31), 0) == 0) {
            R(3) = 0;
        } else {
            R(3) = 1;
        }
    } else {
        R(3) = 0;
    }
}

/* 0x80125D90: (by use) */
static void mk_80125d90(GM_CTX) {
    I2_FN(0x80125D90u);
    gptr sp = gm_frame_sp;
    NV_R(30, R(5));
    NV_R(29, R(4));
    NV_R(28, R(3));
    BL(0x80125DBCu, hle_fn_80125F10);
    NV_R(31, R(3));
    R(3) = R(28);
    BL(0x80125DC8u, hle_fn_80125F70);
    if (CMPS(R(3), 0) == 0 && (R(3) = R(31), R(4) = 75, BL(0x80125DDCu, hle_testFlag__10daPlBase_cFi), CMPS(R(3), 0) == 0)) {
        R(0) = gm_u32(R(31) + 4240);
        if (CMPS(R(0), 3) == 0) {
            R(0) = 1;
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            R(0) = 3;
            if (CR_BIT(ctx, 2)) {
                R(0) = 0;
            }
        }
    } else {
        R(0) = 2;
    }
    LFS(5, R(2) - 22872);
    R(0) = rotl32(R(0), 3) & 0xFFFFFFF8u;
    LFS(0, R(2) - 22856);
    R(4) = sp + 20;
    LFS(4, R(2) - 22868);
    R(3) = sp + 16;
    LFS(3, R(2) - 22924);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    LFS(2, R(2) - 22864);
    LFS(1, R(2) - 22860);
    STFS(sp + 16, 5);
    STFS(sp + 20, 4);
    STFS(sp + 24, 3);
    STFS(sp + 28, 2);
    STFS(sp + 32, 1);
    STFS(sp + 36, 0);
    STFS(sp + 40, 5);
    STFS(sp + 44, 0);
    LFS(2, R(4) + R(0));
    LFS(1, R(3) + R(0));
    STFS(sp + 8, 1);
    STFS(sp + 12, 2);
    if (!(CR_BIT(ctx, 2))) {
        if (CMPS(R(29), 1) != 0) {
            if (CMPS(R(29), 2) == 0) {
                LFS(0, R(2) - 22852);
                LFS(1, R(2) - 22944);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d * ctx->f[0].d);
                STFS(sp + 8, 1);
                STFS(sp + 12, 0);
            }
        } else {
            LFS(0, R(2) - 22852);
            LFS(2, R(2) - 22944);
            ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d * ctx->f[0].d);
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[2].d * ctx->f[0].d);
            STFS(sp + 8, 1);
            STFS(sp + 12, 0);
        }
    } else {
        LFS(0, R(2) - 22944);
        STFS(sp + 12, 0);
    }
    LFS(1, R(28) + 928);
    STFS(R(30) + 0, 1);
    LFS(0, sp + 8);
    LFS(3, R(28) + 932);
    STFS(R(30) + 4, 3);
    ctx->f[1].d = ctx->ps1[1] = frsp(ctx->f[1].d + ctx->f[0].d);
    LFS(0, sp + 12);
    LFS(2, R(28) + 936);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[3].d + ctx->f[0].d);
    STFS(R(30) + 8, 2);
    STFS(R(30) + 0, 1);
    STFS(R(30) + 4, 0);
}

/* 0x80125F10: (by use) */
static void mk_80125f10(GM_CTX) {
    I2_FN(0x80125F10u);
    R(0) = 0;
    R(3) = gm_u8(R(3) + 914);
    if (CMPU(R(3), 0x3u) > 0) {
        if (CMPS(R(3), 4) >= 0) {
            if (CMPS(R(3), 7) <= 0) {
                R(3) = R(3) - 4;
                BL(0x80125F54u, hle_fn_8005FB70);
                R(0) = R(3);
            }
        }
    } else {
        BL(0x80125F44u, hle_getPlayer__9daPyMng_cFi);
        R(0) = R(3);
    }
    R(3) = R(0);
}

/* 0x80125F70: (by use) */
static void mk_80125f70(GM_CTX) {
    R(4) = gm_u8(R(3) + 914);
    R(3) = 3;
    R(0) = R(4) + 252;
    R(4) = R(0) & 0xFFu;
    { uint32_t a_ = R(4); R(0) = 0x3u - a_; ctx->xer_ca = 0x3u >= a_; }
    R(3) = R(3) | ~R(4);
    R(0) = rotl32(R(0), 31) & 0x7FFFFFFFu;
    R(0) = R(3) - R(0);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80125FA0: (by use) */
static void mk_80125fa0(GM_CTX) {
    I2_FN(0x80125FA0u);
    BL(0x80125FB0u, hle_fn_80125F10);
    if (CMPS(R(3), 0) != 0) {
        R(12) = gm_u32(R(3) + 96);
        R(12) = gm_u32(R(12) + 224);
        ctx->ctr = R(12);
        { ctx->lr = 0x80125FC8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        if (CMPS(R(3), 0) != 0) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80125FF0: (by use) */
static void mk_80125ff0(GM_CTX) {
    I2_FN(0x80125FF0u);
    gptr sp = gm_frame_sp;
    R(6) = 2;
    R(7) = 1;
    R(8) = 0;
    NV_R(31, R(5));
    R(5) = sp + 12;
    NV_R(30, R(4));
    R(4) = R(31);
    NV_R(29, R(3));
    R(3) = R(30);
    BL(0x80126030u, hle_checkWall__5dBc_cFPC7mVec3_cPC7mVec3_cPfUcUcPP8dActor_c);
    if (CMPS(R(3), 0) != 0) {
        R(0) = gm_u8(R(29) + 1292);
        if (CMPS(R(0), 0) != 0) {
            R(3) = 1;
        } else {
            R(0) = 0;
            gm_set_u32(sp + 8, R(0));
            R(3) = R(30);
            R(4) = R(31);
            R(5) = sp + 12;
            R(8) = sp + 8;
            R(6) = 0;
            R(7) = 1;
            BL(0x80126070u, hle_checkWall__5dBc_cFPC7mVec3_cPC7mVec3_cPfUcUcPP8dActor_c);
            if (CMPS(R(3), 0) == 0) {
                R(3) = 1;
            } else {
                R(3) = gm_u32(sp + 8);
                if (CMPS(R(3), 0) != 0 && (R(0) = gm_u16(R(3) + 8), CMPU(R(0), 0x19Cu) == 0)) {
                    R(3) = 1;
                } else {
                    R(3) = 0;
                }
            }
        }
    } else {
        R(3) = R(29);
        R(4) = R(30);
        R(5) = R(31);
        BL(0x801260B8u, hle_fn_801260F0);
    }
}

/* 0x801260E0: (by use) */
static void mk_801260e0(GM_CTX) {
    hle_fn_801260F0(ctx, base);
}

/* 0x801260F0: (by use) */
static void mk_801260f0(GM_CTX) {
    I2_FN(0x801260F0u);
    gptr sp = gm_frame_sp;
    LFS(0, R(5) + 4);
    NV_R(27, R(4));
    LFS(1, R(5) + 0);
    NV_R(26, R(5));
    ctx->f[0].u = ctx->f[0].u ^ 0x8000000000000000ull;
    NV_R(30, gm_u32(R(13) - 22704));
    ctx->f[1].u = fctiw_bits(ctx->f[1].d, 1);
    R(6) = 2;
    R(3) = R(30);
    ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
    { uint32_t ea_ = sp + 8; st64(base, ea_, ctx->f[1].u); }
    { uint32_t ea_ = sp + 16; st64(base, ea_, ctx->f[0].u); }
    NV_R(28, gm_u32(sp + 12));
    NV_R(29, gm_u32(sp + 20));
    R(4) = R(28) & 0xFFFFu;
    R(5) = R(29) & 0xFFFFu;
    BL(0x80126148u, hle_fn_800776F0);
    NV_R(31, R(3));
    R(3) = R(30);
    R(4) = R(28) & 0xFFFFu;
    R(5) = R(29) & 0xFFFFu;
    R(6) = 2;
    BL(0x80126160u, hle_fn_80077700);
    LFS(6, R(26) + 0);
    R(4) = 0x43300000u;
    LFS(1, R(26) + 4);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    ctx->f[2].u = fctiw_bits(ctx->f[6].d, 1);
    gm_set_u32(sp + 32, R(4));
    ctx->f[0].u = fctiw_bits(ctx->f[1].d, 1);
    { uint32_t ea_ = R(2) - 22840; ctx->f[5].u = ld64(base, ea_); }
    { uint32_t ea_ = sp + 24; st64(base, ea_, ctx->f[2].u); }
    LFS(4, R(2) - 22844);
    { uint32_t ea_ = sp + 40; st64(base, ea_, ctx->f[0].u); }
    R(5) = gm_u32(sp + 28);
    R(0) = gm_u32(sp + 44);
    { int32_t v_ = (int32_t)R(5); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(5) = (uint32_t)(v_ >> 4); }
    gm_set_u32(sp + 48, R(4));
    { uint64_t t_ = (uint64_t)(R(5)) + (uint32_t)(0) + ctx->xer_ca; R(4) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
    LFS(2, R(2) - 22848);
    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0xFu) != 0; R(0) = (uint32_t)(v_ >> 4); }
    { uint64_t t_ = (uint64_t)(R(0)) + (uint32_t)(0) + ctx->xer_ca; R(0) = (uint32_t)t_; ctx->xer_ca = (uint32_t)(t_ >> 32); }
    R(4) = R(4) ^ 0x80000000u;
    gm_set_u32(sp + 36, R(4));
    R(0) = R(0) ^ 0x80000000u;
    gm_set_u32(sp + 52, R(0));
    { uint32_t ea_ = sp + 32; ctx->f[3].u = ld64(base, ea_); }
    { uint32_t ea_ = sp + 48; ctx->f[0].u = ld64(base, ea_); }
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[3].d - ctx->f[5].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d - ctx->f[5].d);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[4].d * ctx->f[3].d);
    ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[4].d * ctx->f[0].d);
    ctx->f[3].d = ctx->ps1[3] = frsp(ctx->f[2].d + ctx->f[3].d);
    ctx->f[2].d = ctx->ps1[2] = frsp(ctx->f[0].d - ctx->f[2].d);
    int hit = 0;   /* (a point in the tile at once: 1, without the walk below) */
    if (CR_BIT(ctx, 2)) {
        if (CMPU(R(3), 0x38u) == 0) {
            LFS(0, R(27) + 0);
            cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[3].d);
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2) || (cr_fcmp(ctx, 0, ctx->f[6].d, ctx->f[3].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2))), CR_BIT(ctx, 2)))
                hit = 1;
        } else if (CMPU(R(3), 0x39u) == 0) {
            LFS(0, R(27) + 0);
            cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[3].d);
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2) || (cr_fcmp(ctx, 0, ctx->f[6].d, ctx->f[3].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2))), CR_BIT(ctx, 2)))
                hit = 1;
        } else if (CMPU(R(3), 0x3Bu) == 0 && ((LFS(0, R(27) + 4), cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[2].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2))), CR_BIT(ctx, 2)) || (cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[2].d), CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2))), CR_BIT(ctx, 2)))) {
            hit = 1;
        }
    }
    if (hit) {
        R(3) = 1;
    } else {
        LFS(1, R(27) + 4);
        LFS(0, R(26) + 4);
        if ((cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d), CR_BIT(ctx, 1))) {
            ctx->f[0].u = ctx->f[1].u ^ 0x8000000000000000ull;
            ctx->f[2].u = fctiw_bits(ctx->f[2].d, 1);
            ctx->f[1].u = fctiw_bits(ctx->f[1].d, 1);
            ctx->f[0].u = fctiw_bits(ctx->f[0].d, 1);
            { uint32_t ea_ = sp + 48; st64(base, ea_, ctx->f[2].u); }
            { uint32_t ea_ = sp + 40; st64(base, ea_, ctx->f[1].u); }
            NV_R(27, gm_u32(sp + 52));
            { uint32_t ea_ = sp + 32; st64(base, ea_, ctx->f[0].u); }
            NV_R(26, gm_u32(sp + 44));
            NV_R(29, gm_u32(sp + 36));
            for (;;) {   /* (the tiles down the line, 16 units a step) */
                if (CMPS(R(26), R(27)) <= 0) {
                    R(3) = 0;
                    break;
                }
                GM_LOOP();
                R(3) = R(30);
                R(4) = R(28) & 0xFFFFu;
                R(5) = R(29) & 0xFFFFu;
                R(6) = 2;
                BL(0x801262B4u, hle_fn_800776F0);
                NV_R(31, R(3));
                R(3) = R(30);
                R(4) = R(28) & 0xFFFFu;
                R(5) = R(29) & 0xFFFFu;
                R(6) = 2;
                BL(0x801262CCu, hle_fn_80077700);
                if (CMPS(R(31), 0) == 0 && CMPU(R(3), 0x3Bu) == 0) {
                    R(3) = 1;
                    break;
                }
                NV_R(29, R(29) + 16);
                NV_R(26, R(26) - 16);
            }
        } else {
            R(3) = 0;
        }
    }
    R(11) = sp + 80;
}

/* 0x80126310: (by use) */
static void mk_80126310(GM_CTX) {
    I2_FN(0x80126310u);
    gptr sp = gm_frame_sp;
    R(11) = sp + 32;
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(30, R(6));
    BL(0x80126340u, hle_fn_80125F10);
    NV_R(31, R(3));
    R(3) = gm_u8(R(27) + 914);
    BL(0x8012634Cu, hle_getCtrlPlayer__9daPyMng_cFi);
    R(3) = R(3) + 4152;
    BL(0x80126354u, PSVECMag_801C14C0);
    ctx->f[1].u = ctx->f[1].u & ~0x8000000000000000ull;
    LFS(0, R(2) - 22940);
    ctx->f[1].d = frsp(ctx->f[1].d);
    cr_fcmp(ctx, 0, ctx->f[1].d, ctx->f[0].d);
    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
    R(0) = ctx->cr;
    R(0) = rotl32(R(0), 3) & 0x1u;
    if (CMPS(R(0), 0) == 0) {
        LFS(0, R(31) + 268);
        R(3) = R(31);
        ctx->f[0].u = ctx->f[0].u & ~0x8000000000000000ull;
        ctx->f[31].d = frsp(ctx->f[0].d);
        BL(0x80126388u, hle_fn_80057650);
        LFS(0, R(3) + 0);
        if ((cr_fcmp(ctx, 0, ctx->f[0].d, ctx->f[31].d), CR_BIT(ctx, 0))) {
            BL(0x80126398u, hle_fn_800CD370);
            LFS(0, R(27) + 956);
            R(0) = 60;
            gm_set_u32(R(27) + 972, R(0));
            ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
            STFS(R(27) + 956, 0);
        } else {
            R(3) = gm_u32(R(27) + 972);
            if (CMPS(R(3), 0) > 0) {
                R(0) = R(3) - 1;
                gm_set_u32(R(27) + 972, R(0));
            }
            R(0) = gm_u32(R(27) + 972);
            if (CMPS(R(0), 0) == 0) {
                BL(0x801263D4u, hle_fn_800CD360);
                LFS(0, R(27) + 956);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
                STFS(R(27) + 956, 0);
            } else {
                BL(0x801263E8u, hle_fn_800CD370);
                LFS(0, R(27) + 956);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
                STFS(R(27) + 956, 0);
            }
        }
        BL(0x801263F8u, hle_fn_800CD380);
        gm_set_u32(R(27) + 968, R(3));
        LFS(0, R(2) - 22832);
        STFS(R(28) + 0, 0);
        LFS(0, R(2) - 22828);
        STFS(R(29) + 0, 0);
        LFS(0, R(2) - 22924);
        STFS(R(30) + 0, 0);
    } else {
        R(0) = gm_u32(R(27) + 968);
        if (CMPS(R(0), 0) > 0) {
            R(0) = gm_u32(R(27) + 972);
            if (CMPS(R(0), 0) > 0) {
                BL(0x80126434u, hle_fn_800CD370);
                LFS(0, R(27) + 956);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
                STFS(R(27) + 956, 0);
            } else {
                BL(0x80126448u, hle_fn_800CD360);
                LFS(0, R(27) + 956);
                ctx->f[0].d = ctx->ps1[0] = frsp(ctx->f[0].d * ctx->f[1].d);
                STFS(R(27) + 956, 0);
            }
            R(0) = gm_u32(R(27) + 968);
            { uint32_t a_ = R(0); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            gm_set_u32(R(27) + 968, R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = 0;
                gm_set_u32(R(27) + 972, R(0));
            }
        }
    }
    R(11) = sp + 32;
}

/* 0x80126490: daMask_c::dtor (vtable 0x80324A3C + 0x48) */
static void mk_dtor(GM_CTX) {
    I2_FN(0x80126490u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!(CR_BIT(ctx, 2))) {
        R(4) = 0x80070000u;
        R(5) = 28;
        R(4) = R(4) - 28576;
        R(6) = 5;
        R(3) = R(3) + 980;
        BL(0x801264CCu, __destroy_arr_802DCA98);
        R(3) = R(30);
        R(4) = 0;
        BL(0x801264D8u, hle___dt__13dStageActor_cFv);
        if (CMPS(R(31), 0) > 0) {
            R(3) = R(30);
            BL(0x801264E8u, hle__Z17FreeFromGameHeap1Pv);
        }
    }
    R(3) = R(30);
}

/* ================================================================== hle entry points
   The member functions keep their object (OBJ_SIZE, the largest class); the builds, static inits
   and destroys nothing. Left out of RT_GM_VERIFY: the builds, constructors and destructors, the
   static inits / destroys, create (they allocate and register). */
#define A(i)                GM_ARG(i)
static void ai_selftest(GM_CTX);      /* (below: RT_GM_SELFTEST=actorsice) */
GM_HLE_INT (__ct__9dIceMng_cFP8dActor_c, A(0), OBJ_SIZE) { im_ctor(GM_PASS); }
GM_HLE_INT (__dt__9dIceMng_cFv, A(0), OBJ_SIZE) { im_dtor(GM_PASS); }
GM_HLE_INT (initialize__9dIceMng_cFv, A(0), OBJ_SIZE) { im_initialize(GM_PASS); }
GM_HLE_INT (doSomethingCool2__11freezeMgr_c, A(0), OBJ_SIZE) { im_doSomethingCool2(GM_PASS); }
GM_HLE_INT (setSomething__11freezeMgr_cFUiUiUi, A(0), OBJ_SIZE) { im_setSomething(GM_PASS); }
GM_HLE_INT (createIce__9dIceMng_cFP8dIceInfoi, A(0), OBJ_SIZE) { im_createIce(GM_PASS); }
GM_HLE_INT (removeIce__9dIceMng_cFv, A(0), OBJ_SIZE) { im_removeIce(GM_PASS); }
GM_HLE_INT (SetIceTimer_pt1__11freezeMgr_c, A(0), OBJ_SIZE) { im_SetIceTimer_pt1(GM_PASS); }
GM_HLE_INT (SetIceTimer_pt2__11freezeMgr_c, A(0), OBJ_SIZE) { im_SetIceTimer_pt2(GM_PASS); }
GM_HLE_INT (CheckIceTimer_lte_Value__11freezeMgr_c, A(0), OBJ_SIZE) { im_CheckIceTimer_lte_Value(GM_PASS); }
GM_HLE_INT (checkInstantBreak__9dIceMng_cFi, A(0), OBJ_SIZE) { im_checkInstantBreak(GM_PASS); }
GM_HLE_INT (doSomethingCool4__11freezeMgr_c, A(0), OBJ_SIZE) { im_doSomethingCool4(GM_PASS); }
GM_HLE_INT (doSomethingCool5__11freezeMgr_c, A(0), OBJ_SIZE) { im_doSomethingCool5(GM_PASS); }
GM_HLE_INT (breakEffect__9dIceMng_cFv, A(0), OBJ_SIZE) { im_breakEffect(GM_PASS); }
GM_HLE_INT (DoMeltNormal__11freezeMgr_c, A(0), OBJ_SIZE) { im_DoMeltNormal(GM_PASS); }
GM_HLE_INT (doSomethingCool7__11freezeMgr_c, A(0), OBJ_SIZE) { im_doSomethingCool7(GM_PASS); }
GM_HLE_INT (manageProc__9dIceMng_cFv, A(0), OBJ_SIZE) { im_manageProc(GM_PASS); }
GM_HLE_INT (fn_800B8FA0, A(0), OBJ_SIZE) { im_800b8fa0(GM_PASS); }
GM_HLE_INT (fn_8010F860, 0, 0) { ec_build(GM_PASS); }
GM_HLE_INT (fn_8010F8D0, A(0), OBJ_SIZE) { ec_create(GM_PASS); }
GM_HLE_INT (fn_8010F950, A(0), OBJ_SIZE) { ec_execute(GM_PASS); }
GM_HLE_INT (fn_8010F980, A(0), OBJ_SIZE) { ec_draw(GM_PASS); }
GM_HLE_INT (fn_8010FA70, A(0), OBJ_SIZE) { ec_doDelete(GM_PASS); }
GM_HLE_INT (fn_8010FA80, A(0), OBJ_SIZE) { ec_vf90(GM_PASS); }
GM_HLE_INT (fn_8010FB20, A(0), OBJ_SIZE) { ec_vf1E4(GM_PASS); }
GM_HLE_INT (fn_8010FB30, A(0), OBJ_SIZE) { ec_vf1EC(GM_PASS); }
GM_HLE_INT (fn_8010FB40, A(0), OBJ_SIZE) { ec_vf1E8(GM_PASS); }
GM_HLE_INT (fn_8010FB50, A(0), OBJ_SIZE) { ec_8010fb50(GM_PASS); }
GM_HLE_INT (fn_8010FC10, A(0), OBJ_SIZE) { ec_dtor(GM_PASS); }
GM_HLE_INT (fn_8010FC90, 0, 0) { ec_sinit(GM_PASS); }
GM_HLE_INT (fn_8010FE80, A(0), OBJ_SIZE) { ec_8010fe80(GM_PASS); }
GM_HLE_INT (fn_80110170, 0, 0) { hb_build(GM_PASS); }
GM_HLE_INT (fn_801102D0, A(0), OBJ_SIZE) { hb_create(GM_PASS); }
GM_HLE_INT (fn_801105E0, A(0), OBJ_SIZE) { hb_execute(GM_PASS); }
GM_HLE_INT (fn_801107D0, A(0), OBJ_SIZE) { hb_vf30(GM_PASS); }
GM_HLE_INT (fn_801108D0, A(0), OBJ_SIZE) { hb_draw(GM_PASS); }
GM_HLE_INT (fn_80110B00, A(0), OBJ_SIZE) { hb_doDelete(GM_PASS); }
GM_HLE_INT (fn_80110B10, A(0), OBJ_SIZE) { hb_80110b10(GM_PASS); }
GM_HLE_INT (fn_80110B60, A(0), OBJ_SIZE) { hb_80110b60(GM_PASS); }
GM_HLE_INT (fn_80110CA0, A(0), OBJ_SIZE) { hb_80110ca0(GM_PASS); }
GM_HLE_INT (fn_80110DE0, A(0), OBJ_SIZE) { hb_vfF8(GM_PASS); }
GM_HLE_INT (fn_80110EC0, A(0), OBJ_SIZE) { hb_vfFC(GM_PASS); }
GM_HLE_INT (fn_80110FA0, A(0), OBJ_SIZE) { hb_vfF4(GM_PASS); }
GM_HLE_INT (fn_801111B0, A(0), OBJ_SIZE) { hb_vf130(GM_PASS); }
GM_HLE_INT (fn_80111290, A(0), OBJ_SIZE) { hb_vf138(GM_PASS); }
GM_HLE_INT (fn_801112A0, A(0), OBJ_SIZE) { hb_vf128(GM_PASS); }
GM_HLE_INT (fn_801112D0, A(0), OBJ_SIZE) { hb_vf134(GM_PASS); }
GM_HLE_INT (fn_801112E0, A(0), OBJ_SIZE) { hb_vf100(GM_PASS); }
GM_HLE_INT (fn_80111310, A(0), OBJ_SIZE) { hb_vf108(GM_PASS); }
GM_HLE_INT (fn_80111340, A(0), OBJ_SIZE) { hb_vf10C(GM_PASS); }
GM_HLE_INT (fn_80111370, A(0), OBJ_SIZE) { hb_vf12C(GM_PASS); }
GM_HLE_INT (fn_80111540, A(0), OBJ_SIZE) { hb_vf104(GM_PASS); }
GM_HLE_INT (fn_80111570, A(0), OBJ_SIZE) { hb_vf114(GM_PASS); }
GM_HLE_INT (fn_80111580, A(0), OBJ_SIZE) { hb_vf118(GM_PASS); }
GM_HLE_INT (fn_80111660, A(0), OBJ_SIZE) { hb_vf11C(GM_PASS); }
GM_HLE_INT (fn_80111780, A(0), OBJ_SIZE) { hb_vf154(GM_PASS); }
GM_HLE_INT (fn_80111790, A(0), OBJ_SIZE) { hb_vf64(GM_PASS); }
GM_HLE_INT (fn_801117A0, A(0), OBJ_SIZE) { hb_801117a0(GM_PASS); }
GM_HLE_INT (fn_80111850, A(0), OBJ_SIZE) { hb_80111850(GM_PASS); }
GM_HLE_INT (fn_80111C70, A(0), OBJ_SIZE) { hb_80111c70(GM_PASS); }
GM_HLE_INT (fn_80111D80, A(0), OBJ_SIZE) { hb_80111d80(GM_PASS); }
GM_HLE_INT (fn_80111E50, A(0), OBJ_SIZE) { hb_80111e50(GM_PASS); }
GM_HLE_INT (fn_80111F00, A(0), OBJ_SIZE) { hb_80111f00(GM_PASS); }
GM_HLE_INT (fn_80111F90, A(0), OBJ_SIZE) { hb_80111f90(GM_PASS); }
GM_HLE_INT (fn_80111FD0, A(0), OBJ_SIZE) { hb_80111fd0(GM_PASS); }
GM_HLE_INT (fn_80112080, A(0), OBJ_SIZE) { hb_80112080(GM_PASS); }
GM_HLE_INT (fn_80112120, A(0), OBJ_SIZE) { hb_80112120(GM_PASS); }
GM_HLE_INT (fn_801121B0, A(0), OBJ_SIZE) { hb_801121b0(GM_PASS); }
GM_HLE_INT (fn_80112440, A(0), OBJ_SIZE) { hb_80112440(GM_PASS); }
GM_HLE_INT (fn_80112480, A(0), OBJ_SIZE) { hb_80112480(GM_PASS); }
GM_HLE_INT (fn_801126A0, A(0), OBJ_SIZE) { hb_801126a0(GM_PASS); }
GM_HLE_INT (fn_80112810, A(0), OBJ_SIZE) { hb_80112810(GM_PASS); }
GM_HLE_INT (fn_801129C0, A(0), OBJ_SIZE) { hb_801129c0(GM_PASS); }
GM_HLE_INT (fn_80112B30, A(0), OBJ_SIZE) { hb_80112b30(GM_PASS); }
GM_HLE_INT (fn_80112C10, A(0), OBJ_SIZE) { hb_80112c10(GM_PASS); }
GM_HLE_INT (fn_80112DB0, A(0), OBJ_SIZE) { hb_80112db0(GM_PASS); }
GM_HLE_INT (fn_80112E80, A(0), OBJ_SIZE) { hb_80112e80(GM_PASS); }
GM_HLE_INT (fn_80112F50, A(0), OBJ_SIZE) { hb_80112f50(GM_PASS); }
GM_HLE_INT (fn_80113260, A(0), OBJ_SIZE) { hb_80113260(GM_PASS); }
GM_HLE_INT (fn_801132C0, A(0), OBJ_SIZE) { hb_801132c0(GM_PASS); }
GM_HLE_INT (fn_80113320, A(0), OBJ_SIZE) { hb_80113320(GM_PASS); }
GM_HLE_INT (fn_801133B0, A(0), OBJ_SIZE) { hb_801133b0(GM_PASS); }
GM_HLE_INT (fn_80113470, A(0), OBJ_SIZE) { hb_80113470(GM_PASS); }
GM_HLE_INT (fn_80113490, A(0), OBJ_SIZE) { hb_80113490(GM_PASS); }
GM_HLE_INT (fn_80113500, A(0), OBJ_SIZE) { hb_80113500(GM_PASS); }
GM_HLE_INT (fn_80113600, A(0), OBJ_SIZE) { hb_80113600(GM_PASS); }
GM_HLE_INT (fn_80113790, A(0), OBJ_SIZE) { hb_80113790(GM_PASS); }
GM_HLE_INT (fn_80113940, A(0), OBJ_SIZE) { hb_80113940(GM_PASS); }
GM_HLE_INT (fn_80113950, A(0), OBJ_SIZE) { hb_80113950(GM_PASS); }
GM_HLE_INT (fn_80113AB0, A(0), OBJ_SIZE) { hb_80113ab0(GM_PASS); }
GM_HLE_INT (fn_80113AD0, A(0), OBJ_SIZE) { hb_80113ad0(GM_PASS); }
GM_HLE_INT (fn_80113AE0, A(0), OBJ_SIZE) { hb_80113ae0(GM_PASS); }
GM_HLE_INT (fn_80113C80, A(0), OBJ_SIZE) { hb_80113c80(GM_PASS); }
GM_HLE_INT (fn_80113CB0, A(0), OBJ_SIZE) { hb_80113cb0(GM_PASS); }
GM_HLE_INT (fn_80113CC0, A(0), OBJ_SIZE) { hb_80113cc0(GM_PASS); }
GM_HLE_INT (fn_80113D90, A(0), OBJ_SIZE) { hb_80113d90(GM_PASS); }
GM_HLE_INT (fn_80113E30, A(0), OBJ_SIZE) { hb_80113e30(GM_PASS); }
GM_HLE_INT (fn_80113E40, A(0), OBJ_SIZE) { hb_80113e40(GM_PASS); }
GM_HLE_INT (fn_80113F80, A(0), OBJ_SIZE) { hb_80113f80(GM_PASS); }
GM_HLE_INT (fn_80113F90, A(0), OBJ_SIZE) { hb_80113f90(GM_PASS); }
GM_HLE_INT (fn_80113FA0, A(0), OBJ_SIZE) { hb_80113fa0(GM_PASS); }
GM_HLE_INT (fn_80114000, A(0), OBJ_SIZE) { hb_80114000(GM_PASS); }
GM_HLE_INT (fn_80114020, A(0), OBJ_SIZE) { hb_80114020(GM_PASS); }
GM_HLE_INT (fn_80114050, A(0), OBJ_SIZE) { hb_80114050(GM_PASS); }
GM_HLE_INT (fn_80114330, A(0), OBJ_SIZE) { hb_vf150(GM_PASS); }
GM_HLE_INT (fn_80114340, A(0), OBJ_SIZE) { hb_dtor(GM_PASS); }
GM_HLE_INT (fn_80114440, A(0), OBJ_SIZE) { hb_80114440(GM_PASS); }
GM_HLE_INT (fn_80114AC0, 0, 0) { ei_build(GM_PASS); }
GM_HLE_INT (fn_80114BA0, A(0), OBJ_SIZE) { ei_create(GM_PASS); }
GM_HLE_INT (fn_80114C40, A(0), OBJ_SIZE) { ei_80114c40(GM_PASS); }
GM_HLE_INT (fn_80114D70, A(0), OBJ_SIZE) { ei_execute(GM_PASS); }
GM_HLE_INT (fn_80114DD0, A(0), OBJ_SIZE) { ei_vf28(GM_PASS); }
GM_HLE_INT (fn_80114E20, A(0), OBJ_SIZE) { ei_draw(GM_PASS); }
GM_HLE_INT (fn_80114E50, A(0), OBJ_SIZE) { ei_vf38(GM_PASS); }
GM_HLE_INT (fn_80114E60, A(0), OBJ_SIZE) { ei_doDelete(GM_PASS); }
GM_HLE_INT (fn_80114ED0, A(0), OBJ_SIZE) { ei_80114ed0(GM_PASS); }
GM_HLE_INT (fn_80114FC0, A(0), OBJ_SIZE) { ei_80114fc0(GM_PASS); }
GM_HLE_INT (fn_80115030, A(0), OBJ_SIZE) { ei_80115030(GM_PASS); }
GM_HLE_INT (fn_801150A0, A(0), OBJ_SIZE) { ei_801150a0(GM_PASS); }
GM_HLE_INT (fn_80115100, A(0), OBJ_SIZE) { ei_80115100(GM_PASS); }
GM_HLE_INT (fn_801151E0, A(0), OBJ_SIZE) { ei_801151e0(GM_PASS); }
GM_HLE_INT (fn_801151F0, A(0), OBJ_SIZE) { ei_801151f0(GM_PASS); }
GM_HLE_INT (fn_80115200, A(0), OBJ_SIZE) { ei_80115200(GM_PASS); }
GM_HLE_INT (fn_80115210, A(0), OBJ_SIZE) { ei_80115210(GM_PASS); }
GM_HLE_INT (fn_80115220, A(0), OBJ_SIZE) { ei_80115220(GM_PASS); }
GM_HLE_INT (fn_80115230, A(0), OBJ_SIZE) { ei_initializeState_Freeze(GM_PASS); }
GM_HLE_INT (fn_80115240, A(0), OBJ_SIZE) { ei_finalizeState_Freeze(GM_PASS); }
GM_HLE_INT (fn_80115250, A(0), OBJ_SIZE) { ei_executeState_Freeze(GM_PASS); }
GM_HLE_INT (fn_801152A0, A(0), OBJ_SIZE) { ei_initializeState_Revival(GM_PASS); }
GM_HLE_INT (fn_801152E0, A(0), OBJ_SIZE) { ei_finalizeState_Revival(GM_PASS); }
GM_HLE_INT (fn_801152F0, A(0), OBJ_SIZE) { ei_executeState_Revival(GM_PASS); }
GM_HLE_INT (fn_80115300, A(0), OBJ_SIZE) { ei_initializeState_Melt(GM_PASS); }
GM_HLE_INT (fn_80115350, A(0), OBJ_SIZE) { ei_finalizeState_Melt(GM_PASS); }
GM_HLE_INT (fn_80115360, A(0), OBJ_SIZE) { ei_executeState_Melt(GM_PASS); }
GM_HLE_INT (fn_801153E0, A(0), OBJ_SIZE) { ei_initializeState_Break(GM_PASS); }
GM_HLE_INT (fn_80115420, A(0), OBJ_SIZE) { ei_finalizeState_Break(GM_PASS); }
GM_HLE_INT (fn_80115430, A(0), OBJ_SIZE) { ei_executeState_Break(GM_PASS); }
GM_HLE_INT (fn_80115440, A(0), OBJ_SIZE) { ei_dtor(GM_PASS); }
GM_HLE_INT (fn_80115510, 0, 0) { ei_sinit(GM_PASS); }
GM_HLE_INT (fn_80115A90, A(0), OBJ_SIZE) { ei_80115a90(GM_PASS); }
GM_HLE_INT (fn_80115C20, 0, 0) { fb_build(GM_PASS); }
GM_HLE_INT (fn_80115CD0, A(0), OBJ_SIZE) { fb_80115cd0(GM_PASS); }
GM_HLE_INT (fn_80115D10, A(0), OBJ_SIZE) { fb_create(GM_PASS); }
GM_HLE_INT (fn_80115DC0, A(0), OBJ_SIZE) { fb_execute(GM_PASS); }
GM_HLE_INT (fn_80115E20, A(0), OBJ_SIZE) { fb_draw(GM_PASS); }
GM_HLE_INT (fn_80115EC0, A(0), OBJ_SIZE) { fb_doDelete(GM_PASS); }
GM_HLE_INT (fn_80116050, A(0), OBJ_SIZE) { fb_80116050(GM_PASS); }
GM_HLE_INT (fn_80116110, A(0), OBJ_SIZE) { fb_80116110(GM_PASS); }
GM_HLE_INT (fn_80116340, A(0), OBJ_SIZE) { fb_80116340(GM_PASS); }
GM_HLE_INT (fn_80116430, A(0), OBJ_SIZE) { fb_80116430(GM_PASS); }
GM_HLE_INT (fn_80116930, A(0), OBJ_SIZE) { fb_80116930(GM_PASS); }
GM_HLE_INT (fn_80116A30, A(0), OBJ_SIZE) { fb_80116a30(GM_PASS); }
GM_HLE_INT (fn_80116A70, A(0), OBJ_SIZE) { fb_80116a70(GM_PASS); }
GM_HLE_INT (fn_80116AC0, A(0), OBJ_SIZE) { fb_80116ac0(GM_PASS); }
GM_HLE_INT (fn_80116B10, A(0), OBJ_SIZE) { fb_80116b10(GM_PASS); }
GM_HLE_INT (fn_80116BB0, A(0), OBJ_SIZE) { fb_80116bb0(GM_PASS); }
GM_HLE_INT (fn_80116C00, A(0), OBJ_SIZE) { fb_80116c00(GM_PASS); }
GM_HLE_INT (fn_80116D20, A(0), OBJ_SIZE) { fb_80116d20(GM_PASS); }
GM_HLE_INT (fn_80116EF0, A(0), OBJ_SIZE) { fb_80116ef0(GM_PASS); }
GM_HLE_INT (fn_801170B0, A(0), OBJ_SIZE) { fb_801170b0(GM_PASS); }
GM_HLE_INT (fn_80117260, A(0), OBJ_SIZE) { fb_80117260(GM_PASS); }
GM_HLE_INT (fn_80117410, A(0), OBJ_SIZE) { fb_80117410(GM_PASS); }
GM_HLE_INT (fn_801175D0, A(0), OBJ_SIZE) { fb_801175d0(GM_PASS); }
GM_HLE_INT (fn_801177B0, A(0), OBJ_SIZE) { fb_801177b0(GM_PASS); }
GM_HLE_INT (fn_80117A10, A(0), OBJ_SIZE) { fb_80117a10(GM_PASS); }
GM_HLE_INT (fn_80117AC0, A(0), OBJ_SIZE) { fb_80117ac0(GM_PASS); }
GM_HLE_INT (fn_80117C00, A(0), OBJ_SIZE) { fb_80117c00(GM_PASS); }
GM_HLE_INT (fn_80117C10, A(0), OBJ_SIZE) { fb_80117c10(GM_PASS); }
GM_HLE_INT (fn_80117C50, A(0), OBJ_SIZE) { fb_80117c50(GM_PASS); }
GM_HLE_INT (fn_80117DC0, A(0), OBJ_SIZE) { fb_80117dc0(GM_PASS); }
GM_HLE_INT (fn_801183B0, A(0), OBJ_SIZE) { fb_801183b0(GM_PASS); }
GM_HLE_INT (fn_80118450, A(0), OBJ_SIZE) { fb_80118450(GM_PASS); }
GM_HLE_INT (fn_80118760, A(0), OBJ_SIZE) { fb_80118760(GM_PASS); }
GM_HLE_INT (fn_80118860, A(0), OBJ_SIZE) { fb_80118860(GM_PASS); }
GM_HLE_INT (fn_801189E0, A(0), OBJ_SIZE) { fb_801189e0(GM_PASS); }
GM_HLE_INT (fn_80118A20, A(0), OBJ_SIZE) { fb_80118a20(GM_PASS); }
GM_HLE_INT (fn_80118D80, A(0), OBJ_SIZE) { fb_80118d80(GM_PASS); }
GM_HLE_INT (fn_80118DA0, A(0), OBJ_SIZE) { fb_80118da0(GM_PASS); }
GM_HLE_INT (fn_80118DC0, A(0), OBJ_SIZE) { fb_80118dc0(GM_PASS); }
GM_HLE_INT (fn_80119060, A(0), OBJ_SIZE) { fb_80119060(GM_PASS); }
GM_HLE_INT (fn_80119140, A(0), OBJ_SIZE) { fb_80119140(GM_PASS); }
GM_HLE_INT (fn_80119180, A(0), OBJ_SIZE) { fb_80119180(GM_PASS); }
GM_HLE_INT (fn_801191E0, A(0), OBJ_SIZE) { fb_801191e0(GM_PASS); }
GM_HLE_INT (fn_80119230, A(0), OBJ_SIZE) { fb_80119230(GM_PASS); }
GM_HLE_INT (fn_80119240, A(0), OBJ_SIZE) { fb_80119240(GM_PASS); }
GM_HLE_INT (fn_801194A0, A(0), OBJ_SIZE) { fb_801194a0(GM_PASS); }
GM_HLE_INT (fn_80119C50, A(0), OBJ_SIZE) { fb_80119c50(GM_PASS); }
GM_HLE_INT (fn_8011A100, A(0), OBJ_SIZE) { fb_8011a100(GM_PASS); }
GM_HLE_INT (fn_8011A1A0, A(0), OBJ_SIZE) { fb_8011a1a0(GM_PASS); }
GM_HLE_INT (fn_8011A1E0, A(0), OBJ_SIZE) { fb_8011a1e0(GM_PASS); }
GM_HLE_INT (fn_8011A2E0, A(0), OBJ_SIZE) { fb_dtor(GM_PASS); }
GM_HLE_INT (fn_8011A380, A(0), OBJ_SIZE) { fb_8011a380(GM_PASS); }
GM_HLE_INT (fn_8011B500, 0, 0) { ic_build(GM_PASS); }
GM_HLE_INT (fn_8011B770, A(0), OBJ_SIZE) { ic_create(GM_PASS); }
GM_HLE_INT (fn_8011B9F0, A(0), OBJ_SIZE) { ic_8011b9f0(GM_PASS); }
GM_HLE_INT (fn_8011BB30, A(0), OBJ_SIZE) { ic_vf24(GM_PASS); }
GM_HLE_INT (fn_8011BC30, A(0), OBJ_SIZE) { ic_execute(GM_PASS); }
GM_HLE_INT (fn_8011BD70, A(0), OBJ_SIZE) { ic_draw(GM_PASS); }
GM_HLE_INT (fn_8011BDA0, A(0), OBJ_SIZE) { ic_vf38(GM_PASS); }
GM_HLE_INT (fn_8011BE40, A(0), OBJ_SIZE) { ic_doDelete(GM_PASS); }
GM_HLE_INT (fn_8011BE70, A(0), OBJ_SIZE) { ic_8011be70(GM_PASS); }
GM_HLE_INT (fn_8011BFB0, A(0), OBJ_SIZE) { ic_vf68(GM_PASS); }
GM_HLE_INT (fn_8011C020, A(0), OBJ_SIZE) { ic_vfE0(GM_PASS); }
GM_HLE_INT (fn_8011C040, A(0), OBJ_SIZE) { ic_8011c040(GM_PASS); }
GM_HLE_INT (fn_8011C100, A(0), OBJ_SIZE) { ic_8011c100(GM_PASS); }
GM_HLE_INT (fn_8011C190, A(0), OBJ_SIZE) { ic_8011c190(GM_PASS); }
GM_HLE_INT (fn_8011C2B0, A(0), OBJ_SIZE) { ic_8011c2b0(GM_PASS); }
GM_HLE_INT (fn_8011C310, A(0), OBJ_SIZE) { ic_8011c310(GM_PASS); }
GM_HLE_INT (fn_8011C630, A(0), OBJ_SIZE) { ic_8011c630(GM_PASS); }
GM_HLE_INT (fn_8011C6E0, A(0), OBJ_SIZE) { ic_8011c6e0(GM_PASS); }
GM_HLE_INT (fn_8011C750, A(0), OBJ_SIZE) { ic_8011c750(GM_PASS); }
GM_HLE_INT (fn_8011C8B0, A(0), OBJ_SIZE) { ic_8011c8b0(GM_PASS); }
GM_HLE_INT (fn_8011CA90, A(0), OBJ_SIZE) { ic_8011ca90(GM_PASS); }
GM_HLE_INT (fn_8011CC80, A(0), OBJ_SIZE) { ic_finalUpdate(GM_PASS); }
GM_HLE_INT (fn_8011CEB0, A(0), OBJ_SIZE) { ic_8011ceb0(GM_PASS); }
GM_HLE_INT (fn_8011D050, A(0), OBJ_SIZE) { ic_8011d050(GM_PASS); }
GM_HLE_INT (fn_8011D100, A(0), OBJ_SIZE) { ic_8011d100(GM_PASS); }
GM_HLE_INT (fn_8011D1E0, A(0), OBJ_SIZE) { ic_8011d1e0(GM_PASS); }
GM_HLE_INT (fn_8011D2B0, A(0), OBJ_SIZE) { ic_8011d2b0(GM_PASS); }
GM_HLE_INT (fn_8011D380, A(0), OBJ_SIZE) { ic_8011d380(GM_PASS); }
GM_HLE_INT (fn_8011D450, A(0), OBJ_SIZE) { ic_8011d450(GM_PASS); }
GM_HLE_INT (fn_8011D590, A(0), OBJ_SIZE) { ic_8011d590(GM_PASS); }
GM_HLE_INT (fn_8011D6E0, A(0), OBJ_SIZE) { ic_8011d6e0(GM_PASS); }
GM_HLE_INT (fn_8011D720, A(0), OBJ_SIZE) { ic_8011d720(GM_PASS); }
GM_HLE_INT (fn_8011D7E0, A(0), OBJ_SIZE) { ic_8011d7e0(GM_PASS); }
GM_HLE_INT (fn_8011D8C0, A(0), OBJ_SIZE) { ic_8011d8c0(GM_PASS); }
GM_HLE_INT (fn_8011D930, A(0), OBJ_SIZE) { ic_8011d930(GM_PASS); }
GM_HLE_INT (fn_8011D950, A(0), OBJ_SIZE) { ic_8011d950(GM_PASS); }
GM_HLE_INT (fn_8011D980, A(0), OBJ_SIZE) { ic_8011d980(GM_PASS); }
GM_HLE_INT (fn_8011DA30, A(0), OBJ_SIZE) { ic_8011da30(GM_PASS); }
GM_HLE_INT (fn_8011DAB0, A(0), OBJ_SIZE) { ic_8011dab0(GM_PASS); }
GM_HLE_INT (fn_8011DBB0, A(0), OBJ_SIZE) { ic_8011dbb0(GM_PASS); }
GM_HLE_INT (fn_8011DCE0, A(0), OBJ_SIZE) { ic_8011dce0(GM_PASS); }
GM_HLE_INT (fn_8011DCF0, A(0), OBJ_SIZE) { ic_8011dcf0(GM_PASS); }
GM_HLE_INT (fn_8011DE40, A(0), OBJ_SIZE) { ic_8011de40(GM_PASS); }
GM_HLE_INT (fn_8011DE50, A(0), OBJ_SIZE) { ic_8011de50(GM_PASS); }
GM_HLE_INT (fn_8011DF00, A(0), OBJ_SIZE) { ic_8011df00(GM_PASS); }
GM_HLE_INT (fn_8011DF90, A(0), OBJ_SIZE) { ic_8011df90(GM_PASS); }
GM_HLE_INT (fn_8011E020, A(0), OBJ_SIZE) { ic_8011e020(GM_PASS); }
GM_HLE_INT (fn_8011E1A0, A(0), OBJ_SIZE) { ic_8011e1a0(GM_PASS); }
GM_HLE_INT (fn_8011E420, A(0), OBJ_SIZE) { ic_8011e420(GM_PASS); }
GM_HLE_INT (fn_8011E680, A(0), OBJ_SIZE) { ic_8011e680(GM_PASS); }
GM_HLE_INT (fn_8011E6A0, A(0), OBJ_SIZE) { ic_8011e6a0(GM_PASS); }
GM_HLE_INT (fn_8011E6C0, A(0), OBJ_SIZE) { ic_8011e6c0(GM_PASS); }
GM_HLE_INT (fn_8011E720, A(0), OBJ_SIZE) { ic_8011e720(GM_PASS); }
GM_HLE_INT (fn_8011EA00, A(0), OBJ_SIZE) { ic_8011ea00(GM_PASS); }
GM_HLE_INT (fn_8011EAB0, A(0), OBJ_SIZE) { ic_vf64(GM_PASS); }
GM_HLE_INT (fn_8011EB00, A(0), OBJ_SIZE) { ic_8011eb00(GM_PASS); }
GM_HLE_INT (fn_8011EBB0, A(0), OBJ_SIZE) { ic_8011ebb0(GM_PASS); }
GM_HLE_INT (fn_8011EC10, A(0), OBJ_SIZE) { ic_8011ec10(GM_PASS); }
GM_HLE_INT (fn_8011ED10, A(0), OBJ_SIZE) { ic_8011ed10(GM_PASS); }
GM_HLE_INT (fn_8011EDA0, A(0), OBJ_SIZE) { ic_8011eda0(GM_PASS); }
GM_HLE_INT (fn_8011EE80, A(0), OBJ_SIZE) { ic_8011ee80(GM_PASS); }
GM_HLE_INT (fn_8011EEF0, A(0), OBJ_SIZE) { ic_8011eef0(GM_PASS); }
GM_HLE_INT (fn_8011EFE0, A(0), OBJ_SIZE) { ic_8011efe0(GM_PASS); }
GM_HLE_INT (fn_8011F130, A(0), OBJ_SIZE) { ic_8011f130(GM_PASS); }
GM_HLE_INT (fn_8011F1D0, A(0), OBJ_SIZE) { ic_8011f1d0(GM_PASS); }
GM_HLE_INT (fn_8011F2E0, A(0), OBJ_SIZE) { ic_8011f2e0(GM_PASS); }
GM_HLE_INT (fn_8011F3F0, A(0), OBJ_SIZE) { ic_8011f3f0(GM_PASS); }
GM_HLE_INT (fn_8011F430, A(0), OBJ_SIZE) { ic_8011f430(GM_PASS); }
GM_HLE_INT (fn_8011F520, A(0), OBJ_SIZE) { ic_8011f520(GM_PASS); }
GM_HLE_INT (fn_8011F5A0, A(0), OBJ_SIZE) { ic_8011f5a0(GM_PASS); }
GM_HLE_INT (fn_8011F5B0, A(0), OBJ_SIZE) { ic_8011f5b0(GM_PASS); }
GM_HLE_INT (fn_8011F5D0, A(0), OBJ_SIZE) { ic_8011f5d0(GM_PASS); }
GM_HLE_INT (fn_8011F630, A(0), OBJ_SIZE) { ic_8011f630(GM_PASS); }
GM_HLE_INT (fn_8011F6D0, A(0), OBJ_SIZE) { ic_8011f6d0(GM_PASS); }
GM_HLE_INT (fn_8011F700, A(0), OBJ_SIZE) { ic_8011f700(GM_PASS); }
GM_HLE_INT (fn_8011F870, A(0), OBJ_SIZE) { ic_8011f870(GM_PASS); }
GM_HLE_INT (fn_8011F8B0, A(0), OBJ_SIZE) { ic_8011f8b0(GM_PASS); }
GM_HLE_INT (fn_8011F8D0, A(0), OBJ_SIZE) { ic_8011f8d0(GM_PASS); }
GM_HLE_INT (fn_8011FBE0, A(0), OBJ_SIZE) { ic_8011fbe0(GM_PASS); }
GM_HLE_INT (fn_8011FBF0, A(0), OBJ_SIZE) { ic_8011fbf0(GM_PASS); }
GM_HLE_INT (fn_8011FC00, A(0), OBJ_SIZE) { ic_8011fc00(GM_PASS); }
GM_HLE_INT (fn_8011FCA0, A(0), OBJ_SIZE) { ic_8011fca0(GM_PASS); }
GM_HLE_INT (fn_8011FCE0, A(0), OBJ_SIZE) { ic_8011fce0(GM_PASS); }
GM_HLE_INT (fn_8011FCF0, A(0), OBJ_SIZE) { ic_8011fcf0(GM_PASS); }
GM_HLE_INT (fn_8011FE90, A(0), OBJ_SIZE) { ic_8011fe90(GM_PASS); }
GM_HLE_INT (fn_8011FEC0, A(0), OBJ_SIZE) { ic_8011fec0(GM_PASS); }
GM_HLE_INT (fn_8011FED0, A(0), OBJ_SIZE) { ic_8011fed0(GM_PASS); }
GM_HLE_INT (fn_80120080, A(0), OBJ_SIZE) { ic_80120080(GM_PASS); }
GM_HLE_INT (fn_801200B0, A(0), OBJ_SIZE) { ic_801200b0(GM_PASS); }
GM_HLE_INT (fn_801200C0, A(0), OBJ_SIZE) { ic_801200c0(GM_PASS); }
GM_HLE_INT (fn_801202A0, A(0), OBJ_SIZE) { ic_801202a0(GM_PASS); }
GM_HLE_INT (fn_80120300, A(0), OBJ_SIZE) { ic_80120300(GM_PASS); }
GM_HLE_INT (fn_80120310, A(0), OBJ_SIZE) { ic_80120310(GM_PASS); }
GM_HLE_INT (fn_801204E0, A(0), OBJ_SIZE) { ic_801204e0(GM_PASS); }
GM_HLE_INT (fn_80120510, A(0), OBJ_SIZE) { ic_80120510(GM_PASS); }
GM_HLE_INT (fn_80120520, A(0), OBJ_SIZE) { ic_80120520(GM_PASS); }
GM_HLE_INT (fn_80120720, A(0), OBJ_SIZE) { ic_80120720(GM_PASS); }
GM_HLE_INT (fn_80120770, A(0), OBJ_SIZE) { ic_80120770(GM_PASS); }
GM_HLE_INT (fn_80120780, A(0), OBJ_SIZE) { ic_80120780(GM_PASS); }
GM_HLE_INT (fn_80120910, A(0), OBJ_SIZE) { ic_80120910(GM_PASS); }
GM_HLE_INT (fn_80120940, A(0), OBJ_SIZE) { ic_80120940(GM_PASS); }
GM_HLE_INT (fn_80120950, A(0), OBJ_SIZE) { ic_80120950(GM_PASS); }
GM_HLE_INT (fn_80120AC0, A(0), OBJ_SIZE) { ic_80120ac0(GM_PASS); }
GM_HLE_INT (fn_80120B20, A(0), OBJ_SIZE) { ic_80120b20(GM_PASS); }
GM_HLE_INT (fn_80120B40, A(0), OBJ_SIZE) { ic_80120b40(GM_PASS); }
GM_HLE_INT (fn_80120C70, A(0), OBJ_SIZE) { ic_80120c70(GM_PASS); }
GM_HLE_INT (fn_80120CF0, A(0), OBJ_SIZE) { ic_80120cf0(GM_PASS); }
GM_HLE_INT (fn_80120D30, A(0), OBJ_SIZE) { ic_80120d30(GM_PASS); }
GM_HLE_INT (fn_80120FD0, A(0), OBJ_SIZE) { ic_80120fd0(GM_PASS); }
GM_HLE_INT (fn_80121060, A(0), OBJ_SIZE) { ic_80121060(GM_PASS); }
GM_HLE_INT (fn_80121090, A(0), OBJ_SIZE) { ic_80121090(GM_PASS); }
GM_HLE_INT (fn_801211E0, A(0), OBJ_SIZE) { ic_801211e0(GM_PASS); }
GM_HLE_INT (fn_80121270, A(0), OBJ_SIZE) { ic_80121270(GM_PASS); }
GM_HLE_INT (fn_80121280, A(0), OBJ_SIZE) { ic_80121280(GM_PASS); }
GM_HLE_INT (fn_80121390, A(0), OBJ_SIZE) { ic_80121390(GM_PASS); }
GM_HLE_INT (fn_80121440, A(0), OBJ_SIZE) { ic_80121440(GM_PASS); }
GM_HLE_INT (fn_801214A0, A(0), OBJ_SIZE) { ic_801214a0(GM_PASS); }
GM_HLE_INT (fn_80121700, A(0), OBJ_SIZE) { ic_80121700(GM_PASS); }
GM_HLE_INT (fn_80121760, A(0), OBJ_SIZE) { ic_80121760(GM_PASS); }
GM_HLE_INT (fn_801217C0, A(0), OBJ_SIZE) { ic_801217c0(GM_PASS); }
GM_HLE_INT (fn_80121990, A(0), OBJ_SIZE) { ic_80121990(GM_PASS); }
GM_HLE_INT (fn_80121AC0, A(0), OBJ_SIZE) { ic_80121ac0(GM_PASS); }
GM_HLE_INT (fn_80121B00, A(0), OBJ_SIZE) { ic_80121b00(GM_PASS); }
GM_HLE_INT (fn_80121D50, A(0), OBJ_SIZE) { ic_80121d50(GM_PASS); }
GM_HLE_INT (fn_80121D90, A(0), OBJ_SIZE) { ic_80121d90(GM_PASS); }
GM_HLE_INT (fn_80121DA0, A(0), OBJ_SIZE) { ic_80121da0(GM_PASS); }
GM_HLE_INT (fn_80121DB0, A(0), OBJ_SIZE) { ic_vf78(GM_PASS); }
GM_HLE_INT (fn_80121DC0, A(0), OBJ_SIZE) { ic_vf74(GM_PASS); }
GM_HLE_INT (fn_80121DF0, A(0), OBJ_SIZE) { ic_dtor(GM_PASS); }
GM_HLE_INT (fn_80121F80, A(0), OBJ_SIZE) { ic_80121f80(GM_PASS); }
GM_HLE_INT (fn_80121FA0, A(0), OBJ_SIZE) { ic_80121fa0(GM_PASS); }
GM_HLE_INT (fn_80121FB0, A(0), OBJ_SIZE) { ic_80121fb0(GM_PASS); }
GM_HLE_INT (fn_80121FE0, A(0), OBJ_SIZE) { ic_80121fe0(GM_PASS); }
GM_HLE_INT (fn_80122000, A(0), OBJ_SIZE) { ic_80122000(GM_PASS); }
GM_HLE_INT (fn_80122030, A(0), OBJ_SIZE) { ic_80122030(GM_PASS); }
GM_HLE_INT (fn_80122050, A(0), OBJ_SIZE) { ic_80122050(GM_PASS); }
GM_HLE_INT (fn_80122080, A(0), OBJ_SIZE) { ic_80122080(GM_PASS); }
GM_HLE_INT (fn_801220A0, A(0), OBJ_SIZE) { ic_801220a0(GM_PASS); }
GM_HLE_INT (fn_801220D0, A(0), OBJ_SIZE) { ic_801220d0(GM_PASS); }
GM_HLE_INT (fn_801220F0, A(0), OBJ_SIZE) { ic_801220f0(GM_PASS); }
GM_HLE_INT (fn_80122120, A(0), OBJ_SIZE) { ic_80122120(GM_PASS); }
GM_HLE_INT (fn_80122140, A(0), OBJ_SIZE) { ic_80122140(GM_PASS); }
GM_HLE_INT (fn_80122150, A(0), OBJ_SIZE) { ic_80122150(GM_PASS); }
GM_HLE_INT (fn_801221A0, A(0), OBJ_SIZE) { ic_801221a0(GM_PASS); }
GM_HLE_INT (fn_801221D0, A(0), OBJ_SIZE) { ic_801221d0(GM_PASS); }
GM_HLE_INT (fn_801221F0, A(0), OBJ_SIZE) { ic_801221f0(GM_PASS); }
GM_HLE_INT (fn_80124C00, 0, 0) { la_build(GM_PASS); }
GM_HLE_INT (fn_80124C50, A(0), OBJ_SIZE) { la_create(GM_PASS); }
GM_HLE_INT (fn_80124C60, A(0), OBJ_SIZE) { la_doDelete(GM_PASS); }
GM_HLE_INT (fn_80124C70, A(0), OBJ_SIZE) { ai_selftest(GM_PASS); la_execute(GM_PASS); }
GM_HLE_INT (fn_80124D00, A(0), OBJ_SIZE) { la_draw(GM_PASS); }
GM_HLE_INT (fn_80124D10, A(0), OBJ_SIZE) { la_dtor(GM_PASS); }
GM_HLE_INT (fn_80124D70, 0, 0) { mk_build(GM_PASS); }
GM_HLE_INT (fn_80124E80, A(0), OBJ_SIZE) { mk_create(GM_PASS); }
GM_HLE_INT (fn_80124F80, A(0), OBJ_SIZE) { mk_execute(GM_PASS); }
GM_HLE_INT (fn_80125000, A(0), OBJ_SIZE) { mk_draw(GM_PASS); }
GM_HLE_INT (fn_801250C0, A(0), OBJ_SIZE) { mk_doDelete(GM_PASS); }
GM_HLE_INT (fn_801250D0, A(0), OBJ_SIZE) { mk_801250d0(GM_PASS); }
GM_HLE_INT (fn_80125140, A(0), OBJ_SIZE) { mk_80125140(GM_PASS); }
GM_HLE_INT (fn_80125210, A(0), OBJ_SIZE) { mk_80125210(GM_PASS); }
GM_HLE_INT (fn_80125240, A(0), OBJ_SIZE) { mk_80125240(GM_PASS); }
GM_HLE_INT (fn_80125270, A(0), OBJ_SIZE) { mk_80125270(GM_PASS); }
GM_HLE_INT (fn_801252A0, A(0), OBJ_SIZE) { mk_801252a0(GM_PASS); }
GM_HLE_INT (fn_801252D0, A(0), OBJ_SIZE) { mk_801252d0(GM_PASS); }
GM_HLE_INT (fn_80125450, A(0), OBJ_SIZE) { mk_80125450(GM_PASS); }
GM_HLE_INT (fn_80125670, A(0), OBJ_SIZE) { mk_80125670(GM_PASS); }
GM_HLE_INT (fn_80125830, A(0), OBJ_SIZE) { mk_80125830(GM_PASS); }
GM_HLE_INT (fn_80125A30, A(0), OBJ_SIZE) { mk_80125a30(GM_PASS); }
GM_HLE_INT (fn_80125A90, A(0), OBJ_SIZE) { mk_80125a90(GM_PASS); }
GM_HLE_INT (fn_80125B80, A(0), OBJ_SIZE) { mk_80125b80(GM_PASS); }
GM_HLE_INT (fn_80125CC0, A(0), OBJ_SIZE) { mk_80125cc0(GM_PASS); }
GM_HLE_INT (fn_80125D20, A(0), OBJ_SIZE) { mk_80125d20(GM_PASS); }
GM_HLE_INT (fn_80125D90, A(0), OBJ_SIZE) { mk_80125d90(GM_PASS); }
GM_HLE_INT (fn_80125F10, A(0), OBJ_SIZE) { mk_80125f10(GM_PASS); }
GM_HLE_INT (fn_80125F70, A(0), OBJ_SIZE) { mk_80125f70(GM_PASS); }
GM_HLE_INT (fn_80125FA0, A(0), OBJ_SIZE) { mk_80125fa0(GM_PASS); }
GM_HLE_INT (fn_80125FF0, A(0), OBJ_SIZE) { mk_80125ff0(GM_PASS); }
GM_HLE_INT (fn_801260E0, A(0), OBJ_SIZE) { mk_801260e0(GM_PASS); }
GM_HLE_INT (fn_801260F0, A(0), OBJ_SIZE) { mk_801260f0(GM_PASS); }
GM_HLE_INT (fn_80126310, A(0), OBJ_SIZE) { mk_80126310(GM_PASS); }
GM_HLE_INT (fn_80126490, A(0), OBJ_SIZE) { mk_dtor(GM_PASS); }

/* ================================================================== self-test (RT_GM_SELFTEST=actorsice)
   The functions that work on the object alone - the classes' empty and constant virtuals, the
   doDeletes, the empty states, the flag setters, freezeMgr_c's setSomething - over a scratch object
   with random contents; run once from dLastActor_c's execute (every course has one). Not here: what
   needs the models, effects, collision or the actor lists, the creation, the static inits. */
#define AI_SCRATCH          0x80380000u
#define AI_SCRATCH_LEN      0x1000      /* (the largest class, daIce_c's 3,696 bytes) */
static const gm_test_t ai_tests[] = {
    GM_TEST(setSomething__11freezeMgr_cFUiUiUi, 0, ""), GM_TEST(fn_8010FA70, 0, ""),
    GM_TEST(fn_8010FB30, 0, ""), GM_TEST(fn_8010FB40, 0, ""), GM_TEST(fn_80110B00, 0, ""),
    GM_TEST(fn_80111290, 0, ""), GM_TEST(fn_80111570, 0, ""), GM_TEST(fn_80111790, 0, ""),
    GM_TEST(fn_80113940, 0, ""), GM_TEST(fn_80113AD0, 0, ""), GM_TEST(fn_80113CB0, 0, ""),
    GM_TEST(fn_80113E30, 0, ""), GM_TEST(fn_80113F80, 0, ""), GM_TEST(fn_80113F90, 0, ""),
    GM_TEST(fn_80114000, 0, ""), GM_TEST(fn_80114330, 0, ""), GM_TEST(fn_80114E50, 0, ""),
    GM_TEST(fn_801151E0, 0, ""), GM_TEST(fn_801151F0, 0, ""), GM_TEST(fn_80115200, 0, ""),
    GM_TEST(fn_80115210, 0, ""), GM_TEST(fn_80115220, 0, ""), GM_TEST(fn_80115240, 0, ""),
    GM_TEST(fn_801152E0, 0, ""), GM_TEST(fn_80115350, 0, ""), GM_TEST(fn_80115420, 0, ""),
    GM_TEST(fn_80116930, 0, ""), GM_TEST(fn_80116BB0, 0, ""), GM_TEST(fn_80117C00, 0, ""),
    GM_TEST(fn_801189E0, 0, ""), GM_TEST(fn_80118D80, 0, ""), GM_TEST(fn_80118DA0, 0, ""),
    GM_TEST(fn_8011DCE0, 0, ""), GM_TEST(fn_8011DE40, 0, ""), GM_TEST(fn_8011F6D0, 0, ""),
    GM_TEST(fn_8011F8B0, 0, ""), GM_TEST(fn_8011FBE0, 0, ""), GM_TEST(fn_8011FBF0, 0, ""),
    GM_TEST(fn_8011FCE0, 0, ""), GM_TEST(fn_8011FEC0, 0, ""), GM_TEST(fn_801200B0, 0, ""),
    GM_TEST(fn_80120300, 0, ""), GM_TEST(fn_80120510, 0, ""), GM_TEST(fn_80120770, 0, ""),
    GM_TEST(fn_80120910, 0, ""), GM_TEST(fn_80120940, 0, ""), GM_TEST(fn_80120B20, 0, ""),
    GM_TEST(fn_80121060, 0, ""), GM_TEST(fn_80121270, 0, ""), GM_TEST(fn_80121AC0, 0, ""),
    GM_TEST(fn_80121D90, 0, ""), GM_TEST(fn_80121FA0, 0, ""), GM_TEST(fn_80124C50, 0, ""),
    GM_TEST(fn_80124C60, 0, ""), GM_TEST(fn_80124D00, 0, ""), GM_TEST(fn_801250C0, 0, ""),
    GM_TEST(fn_80125F70, 0, ""),
};
static void ai_randomize(GM_CTX, int round) {
    (void)round;
    for (uint32_t a = 0; a < AI_SCRATCH_LEN; a += 4)
        gm_set_u32(AI_SCRATCH + a, gm_rand() % 3 ? gm_rand() & gm_rand() : 0);
}
static void ai_selftest(GM_CTX) {
    static int done;
    if (done) return;
    done = 1;
    if (!gm_selftest_wanted("actorsice")) return;
    const ppc_context keep = *ctx;
    const gptr r[] = { AI_SCRATCH, AI_SCRATCH_LEN };
    const gm_selftest_t t = { "actorsice", ai_tests, (int)(sizeof ai_tests / sizeof *ai_tests), 300, r, 1, ai_randomize, 0 };
    gm_selftest(GM_PASS, &t);
    *ctx = keep;
}
