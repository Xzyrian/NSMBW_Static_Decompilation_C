/* gm_hbm_1.c - the HOME Menu (the SDK's homebuttonMiniLib) as register-exact natives (track B, gm.h,
 * docs/DECOMP.md; STOCK.md stage 7): 0x80171400-0x80180020. dHbm::Manage_c (gm_d_boot.c) is its only caller.
 *
 * What is here, in the order of the addresses:
 *   - the frame controller of the menu's animations and GroupAnmController (a group and its animation);
 *   - gui: Component / Manager / EventHandler and PaneComponent / PaneManager - which pane the pointer is on;
 *   - Controller: one Wii Remote (pointer, buttons, battery, rumble, its sounds); RemoteSpk: the Remotes' speakers;
 *   - the menu's sounds (its own sequencers and thread, over the HOME Menu's copy of the sound library);
 *   - HBMCreate / HBMInit / HBMCalc / HBMDraw ...: the library's interface;
 *   - HomeButton: the menu itself, a state machine of 20 states (hb_calc);
 *   - the first part of the HOME Menu's own copy of nw4r's lyt (nw4hbm::lyt: curves, animations, archives, the
 *     drawing helpers, groups, Layout). It goes on after 0x80180020 (Layout's last functions, the panes, the
 *     materials, the text writer ...: s7-hbm-2's range), still recompiled when this was written.
 *
 * HomeButton (1952 bytes), the fields whose use is clear:
 *   +0 mode (0 the menu, 1 the Remote settings, 2 a question)   +4 HBMDataInfo*    +12 main buttons   +16 their animations
 *   +20 state (2 waits for a button)    +24 the animation it waits for     +32.. how many pointers are on each button
 *   +124 frames since the batteries were asked for    +128.. channel connected    +132 speaker volume, 0-10    +140 rumble on
 *   +160.. a main button asks first     +176 / +180 the layout's names      +184 the button chosen     +188.. the messages, by language
 *   +568 Layout*    +572.. the pointers' Layout*    +588 ArcResourceAccessor*   +592 PaneManager*   +596 event handler   +600 DrawInfo
 *   +684.. Controller*   +700 RemoteSpk*   +704.. the main buttons' animations   +752.. the (group, animation) pairs' (74)
 *   +1048.. the 15 groups' own    +1108 / +1112 / +1116 the pointers' fade: frame, length, direction    +1121 the fade's colour
 *
 * Names: the symbol map has almost none here, and two of the three it has in the menu's part are wrong for the
 * bodies (0x80175500 "OSGetCurrentContext" is HomeButton::getInstance, 0x8017D3C0 "SetupVolume" sets the
 * black-out colour): the entries keep the map's names (hle_funcs.txt), the C names and the comments say what the
 * function is, all by use.
 *
 * Converted from the recompiled bodies by a script, the branches restructured (if / else, for (;;) loops with
 * GM_LOOP() on every edge the PowerPC code branches back on, switch for the jump tables, no jumps), checked
 * against the PowerPC control flow (the same statements, conditions, polls and returns in the same order on
 * every path). Register-exact (gm_i2.h, RT_GM_VERIFY_REGS=1), as the other natives. */
#include "gm_i2.h"
RT_STATE_FILE                                   /* (library code: its variables are part of a save state) */

/* ---- sizes of what the entries may change (GM_HLE_INT's ranges: the object, the stack, the library's bss. What
   the libraries below it change - the sound library, WPAD, the layouts' heap, the fifo - is not in them) */
#define GM_NO_RANGE             0, 0        /* (changes no memory) */
#define HOMEBUTTON_SIZE         1952        /* HomeButton */
#define CONTROLLER_SIZE         72          /* Controller */
#define REMOTESPK_SIZE          500         /* RemoteSpk */
#define HBM_BSS                 0x80377DF8u, 0x238  /* the library's bss and sbss here, 0x80377DF8-0x80378030 */


#define F(n)        ctx->f[n].d
#define LFS(n, a)   (F(n) = ctx->ps1[n] = ldfs(base, (a)))      /* lfs: both halves */
#define STFS(a, n)  stfs(base, (a), F(n))
#define FS(n, v)    (F(n) = ctx->ps1[n] = frsp(v))              /* single-precision arithmetic: both halves */
#define FMR(d, s)   (ctx->f[d].u = ctx->f[s].u)                 /* fmr: ps0 only */

/* ---- addresses (all by use; D_<address> where the use is not clear), then constants F_<value> */
#define OS_BUS_CLOCK                 0x800000F8u /* the bus clock (the OS globals): ticks a second * 4 */
#define FN_80172EA0                  0x80172EA0u /* controller_connect_cb (a function pointer) */
#define FN_80172FB0                  0x80172FB0u /* controller_extension_cb (a function pointer) */
#define FN_801730C0                  0x801730C0u /* controller_speaker_alarm (a function pointer) */
#define FN_801739B0                  0x801739B0u /* controller_info_cb (a function pointer) */
#define FN_80173A30                  0x80173A30u /* speaker_update (a function pointer) */
#define FN_80173F80                  0x80173F80u /* speaker_on_alarm (a function pointer) */
#define FN_80173FB0                  0x80173FB0u /* speaker_on_cb (a function pointer) */
#define FN_80174090                  0x80174090u /* speaker_play_alarm (a function pointer) */
#define FN_801740C0                  0x801740C0u /* speaker_play_cb (a function pointer) */
#define FN_801744F0                  0x801744F0u /* sound_ai_callback (a function pointer) */
#define FN_80174560                  0x80174560u /* sound_thread (a function pointer) */
#define FN_80174DF0                  0x80174DF0u /* hbm_mem_alloc (a function pointer) */
#define FN_80174E00                  0x80174E00u /* hbm_mem_free (a function pointer) */
#define FN_80178A20                  0x80178A20u /* hb_connect_sound_alarm (a function pointer) */
#define FN_80178B10                  0x80178B10u /* hb_stop_motor_alarm (a function pointer) */
#define FN_80178B40                  0x80178B40u /* hb_simple_sync_alarm (a function pointer) */
#define FN_80178C10                  0x80178C10u /* hb_simple_sync_cb (a function pointer) */
#define FN_801A3450                  0x801A3450u /* fn_801A3450 (a function pointer) */
#define HBM_F_1                      0x802F5A50u /* 1.0f */
#define GUI_CONSTS                   0x802F5A58u /* 0.0f, then the outline's colour (red) and 0.5f */
#define GUI_CONSTS_4                 0x802F5A5Cu /* GUI_CONSTS + 0x4 */
#define GUI_CONSTS_8                 0x802F5A60u /* GUI_CONSTS + 0x8 */
#define F_1                          0x802F5A68u /* 1f */
#define F_M10000                     0x802F5A6Cu /* -10000f */
#define F_M15000                     0x802F5A70u /* -15000f */
#define F_10                         0x802F5A74u /* 10f */
#define SND_WT_NAME                  0x802F5A78u /* "wt\\HomeButtonSe.wt" and the sound's constants after it */
#define SND_PCM_NAME                 0x802F5A8Cu /* "wt\\HomeButtonSe.pcm"; +0x14 0.0f, 10.0f, 20.0f */
#define SND_PCM_NAME_14              0x802F5AA0u /* SND_PCM_NAME + 0x14 */
#define SND_PCM_NAME_18              0x802F5AA4u /* SND_PCM_NAME + 0x18 */
#define SND_PCM_NAME_1C              0x802F5AA8u /* SND_PCM_NAME + 0x1C */
#define HBM_RODATA                   0x802F5AB0u /* the base of HomeButton's constants and tables (rodata) */
#define HB_MAIN_PAIRS                0x802F5AB8u /* the main buttons' (button, animation) pairs */
#define HB_GROUP_PAIRS               0x802F5B18u /* the other 74 (group, animation) pairs */
#define HB_GROUP_PAIRS_274           0x802F5D8Cu /* HB_GROUP_PAIRS + 0x274 */
#define HB_GROUP_PAIRS_278           0x802F5D90u /* HB_GROUP_PAIRS + 0x278 */
#define D_802F5D94                   0x802F5D94u /* (rodata, by use) */
#define D_802F5D94_4                 0x802F5D98u /* D_802F5D94 + 0x4 */
#define D_802F5D94_C                 0x802F5DA0u /* D_802F5D94 + 0xC */
#define D_802F5D94_10                0x802F5DA4u /* D_802F5D94 + 0x10 */
#define D_802F5DA8                   0x802F5DA8u /* (rodata, by use) */
#define D_802F5DA8_4                 0x802F5DACu /* D_802F5DA8 + 0x4 */
#define D_802F5DA8_8                 0x802F5DB0u /* D_802F5DA8 + 0x8 */
#define D_802F5DA8_C                 0x802F5DB4u /* D_802F5DA8 + 0xC */
#define D_802F5DA8_10                0x802F5DB8u /* D_802F5DA8 + 0x10 */
#define D_802F5DA8_14                0x802F5DBCu /* D_802F5DA8 + 0x14 */
#define D_802F5DC0                   0x802F5DC0u /* (rodata, by use) */
#define D_802F5DC0_8                 0x802F5DC8u /* D_802F5DC0 + 0x8 */
#define D_802F5DC0_C                 0x802F5DCCu /* D_802F5DC0 + 0xC */
#define D_802F5DC0_10                0x802F5DD0u /* D_802F5DC0 + 0x10 */
#define D_802F5DC0_14                0x802F5DD4u /* D_802F5DC0 + 0x14 */
#define D_802F5DC0_18                0x802F5DD8u /* D_802F5DC0 + 0x18 */
#define D_802F5DC0_1C                0x802F5DDCu /* D_802F5DC0 + 0x1C */
#define D_802F5DE0                   0x802F5DE0u /* (rodata, by use) */
#define D_802F5DE0_4                 0x802F5DE4u /* D_802F5DE0 + 0x4 */
#define D_802F5DE0_8                 0x802F5DE8u /* D_802F5DE0 + 0x8 */
#define D_802F5DE0_C                 0x802F5DECu /* D_802F5DE0 + 0xC */
#define D_802F5DE0_10                0x802F5DF0u /* D_802F5DE0 + 0x10 */
#define D_802F5DE0_14                0x802F5DF4u /* D_802F5DE0 + 0x14 */
#define D_802F5DE0_18                0x802F5DF8u /* D_802F5DE0 + 0x18 */
#define D_802F5DE0_1C                0x802F5DFCu /* D_802F5DE0 + 0x1C */
#define F_M0_001                     0x802F5E10u /* -0.00100000005f */
#define D_802F5E14                   0x802F5E14u /* (rodata, by use) */
#define D_802F5E14_4                 0x802F5E18u /* D_802F5E14 + 0x4 */
#define D_802F5E14_8                 0x802F5E1Cu /* D_802F5E14 + 0x8 */
#define D_802F5E14_C                 0x802F5E20u /* D_802F5E14 + 0xC */
#define D_802F5E14_10                0x802F5E24u /* D_802F5E14 + 0x10 */
#define F_0                          0x802F5E28u /* 0f */
#define F_0_5                        0x802F5E2Cu /* 0.5f */
#define F_0_5E30                     0x802F5E30u /* 0f */
#define F_1_5E34                     0x802F5E34u /* 1f */
#define D_U2F                        0x802F5E38u /* the unsigned-to-float magic (double 0x4330000000000000) */
#define F_0_5E40                     0x802F5E40u /* 0f */
#define F_1_5E44                     0x802F5E44u /* 1f */
#define F_0_5E48                     0x802F5E48u /* 0f */
#define VT_GROUP_ANM                 0x80329C80u /* GroupAnmController's vtable */
#define VT_PANE_COMPONENT            0x80329CC8u /* PaneComponent's vtable */
#define VT_PANE_MANAGER              0x80329D70u /* PaneManager's vtable */
#define VT_GUI_MANAGER               0x80329E10u /* gui::Manager's vtable */
#define VT_COMPONENT                 0x80329E80u /* gui::Component's vtable */
#define VT_COMPONENT_C               0x80329E8Cu /* VT_COMPONENT + 0xC */
#define VT_REMOTESPK                 0x80329F38u /* RemoteSpk's vtable */
#define SND_FILE_NAMES               0x8032A248u /* the menu's sequences, "midi\\00_home_button.mid" ... */
#define HBM_VERSION_STR              0x8032A300u /* the library's version string */
#define HBM_ALLOCATOR_PTR            0x8032A304u /* the allocator the menu uses */
#define HB_DATA                      0x8032A308u /* the base of HomeButton's tables of names (data) */
#define HB_CURSOR_LAYOUTS            0x8032A348u /* "P1_Def.brlyt" ... P4: the pointers' layouts */
#define HB_PANE_TRANS                0x8032A360u /* "N_Trans": a pointer's pane */
#define HB_PANE_ROT                  0x8032A36Cu /* "N_Rot" */
#define HB_PANE_SROT                 0x8032A378u /* "N_SRot" */
#define HB_MAIN_PANES                0x8032A3A0u /* the main buttons' panes, B_btnL_00 / _01 / _10 */
#define HB_MAIN_GROUPS               0x8032A458u /* the main buttons' groups */
#define HB_MAIN_ANIMS                0x8032A4B4u /* the main buttons' animation files */
#define HB_GROUP_ANIMS               0x8032A5F8u /* the 15 groups' animation files */
#define HB_GROUP_NAMES               0x8032A708u /* the 15 groups */
#define HB_PAIR_ANIMS                0x8032A918u /* the pairs' animation files */
#define HB_PAIR_GROUPS               0x8032AB40u /* the pairs' groups */
#define HB_LETTER_PANE               0x8032AC08u /* "let_icn_00" */
#define HB_BUTTON_PANES              0x8032ACA0u /* the ten other buttons' panes: B_btn_00 (close), B_bar_10 (settings), B_optnBtn_00 / 01 / 10 / 11 / 20, B_BtnA, B_BtnB, cntrl_00 */
#define HB_BUTTON_PANES_8            0x8032ACA8u /* HB_BUTTON_PANES + 0x8 */
#define HB_TEXT_PANES                0x8032ACECu /* T_msg_00, T_msg_01, T_Dialog */
#define HB_TEXT_PANES_8              0x8032ACF4u /* HB_TEXT_PANES + 0x8 */
#define HB_BATTERY_PANES             0x8032ADF8u /* the battery's panes, 4 for each Remote; +0x40 "arc" and the other names */
#define HB_BATTERY_PANES_40          0x8032AE38u /* HB_BATTERY_PANES + 0x40 */
#define HB_BATTERY_PANES_48          0x8032AE40u /* HB_BATTERY_PANES + 0x48 */
#define HB_BATTERY_PANES_50          0x8032AE48u /* HB_BATTERY_PANES + 0x50 */
#define HB_BATTERY_PANES_60          0x8032AE58u /* HB_BATTERY_PANES + 0x60 */
#define HB_BATTERY_PANES_68          0x8032AE60u /* HB_BATTERY_PANES + 0x68 */
#define JUMPTABLE_8032AE68           0x8032AE68u /* a jump table */
#define JUMPTABLE_8032AEB8           0x8032AEB8u /* a jump table */
#define JUMPTABLE_8032AEE0           0x8032AEE0u /* a jump table */
#define JUMPTABLE_8032AF08           0x8032AF08u /* a jump table */
#define VT_HB_EVENT                  0x8032AF30u /* HomeButtonEventHandler's vtable */
#define VT_ANIM_BASIC                0x8032AFF8u /* AnimTransformBasic's vtable */
#define D_8032B078                   0x8032B078u /* (data, by use) */
#define D_8032B07C                   0x8032B07Cu /* (data, by use) */
#define VT_ARC_ACCESSOR              0x8032B080u /* ArcResourceAccessor's vtable */
#define VT_BOUNDING                  0x8032B0F8u /* Bounding's vtable */
#define VT_DRAW_INFO                 0x8032B1E0u /* DrawInfo's vtable */
#define VT_GROUP                     0x8032B210u /* Group's vtable */
#define VT_LAYOUT                    0x8032B238u /* Layout's vtable */
#define HBM_PANE_ID                  0x80377DF8u /* PaneManager's next component id */
#define HBM_SPK_FLAGS                0x80377E00u /* the speakers connected, 4 bytes; +8 the speaker alarms (4 x 48) */
#define HBM_SPK_FLAGS_8              0x80377E08u /* HBM_SPK_FLAGS + 0x8 */
#define HBM_SPK_ALARMS2              0x80377EC8u /* the second alarm of each channel (4 x 48) */
#define HBM_CONTROLLERS              0x80377F88u /* Controller*[4] */
#define HBM_REMOTESPK                0x80377F98u /* the RemoteSpk */
#define HBM_SOUND_WORK               0x80377FA0u /* the sound's work memory */
#define HBM_ALLOCATOR                0x80377FA8u /* the allocator on the game's memory (MEMAllocator) */
#define HBM_INSTANCE                 0x80377FB8u /* the HomeButton */
#define HBM_SOUND_MUTEX              0x80377FC0u /* the sound's mutex */
#define HBM_BOUNDING_RTTI            0x80377FD8u /* Bounding's type record */
#define LYT_TEXCOORD_INIT            0x80377FE0u /* the default texture coordinates are set */
#define LYT_TEXCOORD_DEFAULT         0x80377FE8u /* the default texture coordinates */
#define LYT_ALLOCATOR_PTR            0x80378008u /* nw4hbm::lyt's allocator */
#define LYT_PANE_RTTI                0x80378010u /* Pane's type record */
#define D_80378018                   0x80378018u /* a pane class's type record (bss; which class is not established) */
#define LYT_TEXTBOX_RTTI             0x80378020u /* TextBox's type record */
#define D_80378028                   0x80378028u /* a pane class's type record (bss; which class is not established) */
#define DIV255_MAGIC                 0x80808081u /* not an address: the compiler's multiplier for a division by 255 */

/* ================================================================== the frame controller, GroupAnmController */

/* 0x80171400 fn_80171400 (by use) - FrameController::initFrame: the frame to its start (the end for type 1, backwards)
   called by: hb_init_volume, hb_init_battery, hb_calc, hb_set_battery, hb_update_controllers, hb_update_trig, hb_start_point, hb_start_left, ... (11 in all) */
static void anim_init_frame(GM_CTX) {
    R(0) = gm_u32(R(3) + 24);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(3) + 8);
    } else {
        LFS(0, R(3) + 4);
    }
    STFS(R(3) + 12, 0);
}

/* 0x80171420 fn_80171420 (by use) - FrameController::calc: one step while playing - type 0 forwards and stop, 1 backwards and stop, 2 loop, 3 back and forth
   called by: the table at 80329C8C */
static void anim_calc_frame(GM_CTX) {
    R(0) = gm_u32(R(3) + 20);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 24);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(4) = 0x802F0000u;
            LFS(3, R(3) + 4);
            LFS(2, HBM_F_1);
            LFS(1, R(3) + 12);
            LFS(0, R(3) + 16);
            FS(2, F(3) - F(2));
            FS(0, F(1) + F(0));
            STFS(R(3) + 12, 0);
            cr_fcmp(ctx, 0, F(0), F(2));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(0) = 0;
                STFS(R(3) + 12, 2);
                gm_set_u32(R(3) + 20, R(0));
            }
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
            if (CR_BIT(ctx, 2)) {
                LFS(2, R(3) + 12);
                LFS(1, R(3) + 16);
                LFS(0, R(3) + 8);
                FS(1, F(2) - F(1));
                STFS(R(3) + 12, 1);
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    R(0) = 0;
                    STFS(R(3) + 12, 0);
                    gm_set_u32(R(3) + 20, R(0));
                }
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
                if (CR_BIT(ctx, 2)) {
                    LFS(2, R(3) + 12);
                    LFS(0, R(3) + 16);
                    LFS(1, R(3) + 4);
                    FS(2, F(2) + F(0));
                    STFS(R(3) + 12, 2);
                    cr_fcmp(ctx, 0, F(2), F(1));
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                    if (CR_BIT(ctx, 2)) {
                        LFS(0, R(3) + 8);
                        FS(0, F(1) - F(0));
                        FS(0, F(2) - F(0));
                        STFS(R(3) + 12, 0);
                    }
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = gm_u8(R(3) + 28);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (!CR_BIT(ctx, 2)) {
                            LFS(2, R(3) + 12);
                            LFS(1, R(3) + 16);
                            LFS(0, R(3) + 8);
                            FS(1, F(2) - F(1));
                            STFS(R(3) + 12, 1);
                            cr_fcmp(ctx, 0, F(1), F(0));
                            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                            if (CR_BIT(ctx, 2)) {
                                R(0) = 0;
                                STFS(R(3) + 12, 0);
                                gm_set_u8(R(3) + 28, R(0));
                            }
                        } else {
                            R(4) = 0x802F0000u;
                            LFS(3, R(3) + 4);
                            LFS(2, HBM_F_1);
                            LFS(1, R(3) + 12);
                            LFS(0, R(3) + 16);
                            FS(2, F(3) - F(2));
                            FS(0, F(1) + F(0));
                            STFS(R(3) + 12, 0);
                            cr_fcmp(ctx, 0, F(0), F(2));
                            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
                            if (CR_BIT(ctx, 2)) {
                                R(0) = 1;
                                STFS(R(3) + 12, 2);
                                gm_set_u8(R(3) + 28, R(0));
                            }
                        }
                    }
                }
            }
        }
    }
}

/* 0x80171570 fn_80171570 (by use) - GroupAnmController's constructor
   called by: hb_create */
static void group_anim_ctor(GM_CTX) {
    R(0) = 0;
    R(4) = VT_GROUP_ANM;
    gm_set_u32(R(3) + 0, R(4));
    gm_set_u32(R(3) + 32, R(0));
    gm_set_u32(R(3) + 36, R(0));
}

/* 0x80171590 fn_80171590 (by use) - GroupAnmController's destructor
   called by: the table at 80329C88 */
static void group_anim_dtor(GM_CTX) {
    I2_FN(0x80171590u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 1)) BL(0x801715B8u, hle___dl__FPv);
    }
    R(3) = R(31);
}

/* 0x801715D0 fn_801715D0 (by use) - GroupAnmController::do_calc: a step, then the animation's frame and the group's animation on or off
   called by: hb_calc */
static void group_anim_calc(GM_CTX) {
    I2_FN(0x801715D0u);
    NV_R(28, R(3));
    R(0) = gm_u32(R(3) + 20);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    if (!CR_BIT(ctx, 2)) {
        NV_R(29, 0);
    } else {
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        { ctx->lr = 0x8017160Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u32(R(28) + 36);
        NV_R(29, 1);
        LFS(0, R(28) + 12);
        STFS(R(3) + 16, 0);
    }
    R(3) = gm_u32(R(28) + 32);
    NV_R(31, gm_u32(R(3) + 16));
    NV_R(30, R(3) + 16);
    for (;;) {
        cr_cmp_u(ctx, 0, R(31), R(30));
        if (CR_BIT(ctx, 2)) return;
        GM_LOOP();
        R(3) = gm_u32(R(31) + 8);
        R(5) = R(29);
        R(4) = gm_u32(R(28) + 36);
        R(6) = 0;
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 88);
        ctx->ctr = R(12);
        { ctx->lr = 0x80171654u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, gm_u32(R(31) + 0));
    }
}


/* ================================================================== gui: components, managers, the event handler */

/* 0x80171680 fn_80171680 (by use) - one line between two points through the GX immediate mode (the bounding boxes' outline)
   called by: pane_component_draw */
static void gui_draw_line(GM_CTX) {
    I2_FN(0x80171680u);
    FMR(31, 5);
    FMR(30, 4);
    FMR(29, 3);
    FMR(28, 2);
    FMR(27, 1);
    NV_R(31, R(4));
    NV_R(30, R(3));
    BL(0x801716DCu, GXClearVtxDesc_801C4070);
    R(3) = 9;
    R(4) = 1;
    BL(0x801716E8u, GXSetVtxDesc_801C37C0);
    R(3) = 11;
    R(4) = 1;
    BL(0x801716F4u, GXSetVtxDesc_801C37C0);
    R(3) = 0;
    R(4) = 9;
    R(5) = 1;
    R(6) = 4;
    R(7) = 0;
    BL(0x8017170Cu, GXSetVtxAttrFmt_801C40B0);
    R(3) = 0;
    R(4) = 11;
    R(5) = 1;
    R(6) = 5;
    R(7) = 0;
    BL(0x80171724u, GXSetVtxAttrFmt_801C40B0);
    R(3) = 0;
    BL(0x8017172Cu, GXSetCullMode_801C5860);
    R(3) = 1;
    BL(0x80171734u, GXSetNumChans_801C6AC0);
    R(3) = 4;
    R(4) = 0;
    R(5) = 1;
    R(6) = 1;
    R(7) = 0;
    R(8) = 0;
    R(9) = 2;
    BL(0x80171754u, GXSetChanCtrl_801C6AF0);
    R(3) = 0;
    BL(0x8017175Cu, GXSetNumTexGens_801C4A20);
    R(3) = 1;
    BL(0x80171764u, GXSetNumTevStages_801C88F0);
    R(3) = 0;
    R(4) = 4;
    BL(0x80171770u, GXSetTevOp_801C8250);
    R(3) = 0;
    R(4) = 255;
    R(5) = 255;
    R(6) = 4;
    BL(0x80171784u, GXSetTevOrder_801C8790);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 5;
    BL(0x80171798u, GXSetBlendMode_801C8DC0);
    R(4) = 0x802F0000u;
    R(3) = R(1) + 8;
    LFS(1, GUI_CONSTS);
    FMR(2, 1);
    FMR(3, 1);
    BL(0x801717B0u, PSMTXTrans_801C0BD0);
    R(3) = R(1) + 8;
    R(4) = 0;
    BL(0x801717BCu, GXLoadPosMtxImm_801C9940);
    R(3) = R(30);
    R(4) = 0;
    BL(0x801717C8u, GXSetLineWidth_801C57A0);
    R(3) = 168;
    R(4) = 0;
    R(5) = 2;
    BL(0x801717D8u, GXBegin_801C5570);
    R(3) = 0xCC010000u;
    STFS(R(3) - 32768, 27);
    STFS(R(3) - 32768, 28);
    STFS(R(3) - 32768, 31);
    R(0) = gm_u32(R(31) + 0);
    gm_set_u32(R(3) - 32768, R(0));
    STFS(R(3) - 32768, 29);
    STFS(R(3) - 32768, 30);
    STFS(R(3) - 32768, 31);
    R(0) = gm_u32(R(31) + 0);
    gm_set_u32(R(3) - 32768, R(0));
}

/* 0x80171850 fn_80171850 (by use) - Component::update(chan, x, y, trig, hold, release, data): in or out of the pane, onPoint / offPoint / onMove and the manager's event; 1 when pointed at
   called by: the table at 80329D10, the table at 80329EC8 */
static void component_update(GM_CTX) {
    I2_FN(0x80171850u);
    FMR(31, 2);
    FMR(30, 1);
    NV_R(31, 0);
    NV_R(30, R(8));
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 88);
    ctx->ctr = R(12);
    { ctx->lr = 0x8017189Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(28) + 0);
        FMR(1, 30);
        FMR(2, 31);
        R(3) = R(28);
        R(12) = gm_u32(R(12) + 92);
        ctx->ctr = R(12);
        { ctx->lr = 0x801718C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(28) + 0);
            R(3) = R(28);
            R(4) = R(29);
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x801719C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(28) + 0);
                R(3) = R(28);
                R(4) = R(29);
                R(5) = 0;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x801719E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(28) + 0);
                R(3) = R(28);
                R(12) = gm_u32(R(12) + 48);
                ctx->ctr = R(12);
                { ctx->lr = 0x801719F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(28) + 0);
                R(3) = R(28);
                R(12) = gm_u32(R(12) + 32);
                ctx->ctr = R(12);
                { ctx->lr = 0x80171A0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(4) = R(3);
                R(3) = gm_u32(R(28) + 40);
                R(6) = R(30);
                R(5) = 2;
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 52);
                ctx->ctr = R(12);
                { ctx->lr = 0x80171A2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
        } else {
            R(12) = gm_u32(R(28) + 0);
            R(3) = R(28);
            R(4) = R(29);
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x801718E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(28) + 0);
                R(3) = R(28);
                R(4) = R(29);
                R(5) = 1;
                R(12) = gm_u32(R(12) + 40);
                ctx->ctr = R(12);
                { ctx->lr = 0x80171958u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(28) + 0);
                R(3) = R(28);
                R(12) = gm_u32(R(12) + 44);
                ctx->ctr = R(12);
                { ctx->lr = 0x8017196Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(28) + 0);
                R(3) = R(28);
                R(12) = gm_u32(R(12) + 32);
                ctx->ctr = R(12);
                { ctx->lr = 0x80171980u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(4) = R(3);
                R(3) = gm_u32(R(28) + 40);
                R(6) = R(30);
                R(5) = 1;
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 52);
                ctx->ctr = R(12);
                { ctx->lr = 0x801719A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                R(12) = gm_u32(R(28) + 0);
                FMR(1, 30);
                FMR(2, 31);
                R(3) = R(28);
                R(12) = gm_u32(R(12) + 56);
                ctx->ctr = R(12);
                { ctx->lr = 0x80171904u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(28) + 0);
                R(3) = R(28);
                R(12) = gm_u32(R(12) + 32);
                ctx->ctr = R(12);
                { ctx->lr = 0x80171918u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(4) = R(3);
                R(3) = gm_u32(R(28) + 40);
                R(6) = R(30);
                R(5) = 3;
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 52);
                ctx->ctr = R(12);
                { ctx->lr = 0x80171938u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            NV_R(31, 1);
        }
    }
    R(3) = R(31);
}

/* 0x80171A60 fn_80171A60 (by use) - Component::isVisible: always 1
   called by: the table at 80329ED8 */
static void component_is_visible(GM_CTX) {
    R(3) = 1;
}

/* 0x80171A70 fn_80171A70 (by use) - Component::isPointed(chan)
   called by: the table at 80329CEC, the table at 80329EA4 */
static void component_is_pointed(GM_CTX) {
    R(3) = R(3) + R(4);
    R(3) = gm_u8(R(3) + 4);
}

/* 0x80171A80 fn_80171A80 (by use) - Component::onMove: nothing
   called by: the table at 80329D00, the table at 80329EB8 */
static void component_on_move(GM_CTX) {

}

/* 0x80171A90 fn_80171A90 (by use) - Manager::onEvent: passes it to the event handler, if there is one
   called by: the table at 80329DA4, the table at 80329E44 */
static void manager_on_event(GM_CTX) {
    R(3) = gm_u32(R(3) + 4);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 8);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x80171AB0 fn_80171AB0 (by use) - EventHandler::onEvent: nothing (the base class)
   called by: the table at 8032AF80 */
static void handler_on_event(GM_CTX) {

}

/* 0x80171AC0 fn_80171AC0 (by use) - Component::getID
   called by: the table at 80329CE8, the table at 80329EA0 */
static void component_get_id(GM_CTX) {
    R(3) = gm_u32(R(3) + 32);
}

/* 0x80171AD0 fn_80171AD0 (by use) - Component::setPointed(chan, on)
   called by: the table at 80329CF0, the table at 80329EA8 */
static void component_set_pointed(GM_CTX) {
    R(3) = R(3) + R(4);
    gm_set_u8(R(3) + 4, R(5));
}

/* 0x80171AE0 fn_80171AE0 (by use) - Component::onPoint: nothing
   called by: the table at 80329CF4, the table at 80329EAC */
static void component_on_point(GM_CTX) {

}

/* 0x80171AF0 fn_80171AF0 (by use) - Component::offPoint: nothing
   called by: the table at 80329CF8, the table at 80329EB0 */
static void component_off_point(GM_CTX) {

}

/* 0x80171B00 fn_80171B00 (by use) - gui::Manager's destructor: frees its list's records
   called by: the table at 80329E2C */
static void manager_dtor(GM_CTX) {
    I2_FN(0x80171B00u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        R(5) = VT_GUI_MANAGER;
        gm_set_u32(R(3) + 0, R(5));
        R(3) = R(3) + 8;
        BL(0x80171B40u, MEMGetNextListObject_8018A6C0);
        NV_R(31, R(3));
        for (;;) {
            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
            if (CR_BIT(ctx, 2)) break;
            GM_LOOP();
            R(4) = R(31);
            R(3) = R(29) + 8;
            BL(0x80171B54u, fn_8018A650);
            R(3) = gm_u32(R(29) + 20);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = R(31);
                BL(0x80171B74u, hle___dl__FPv);
            } else {
                R(4) = R(31);
                BL(0x80171B68u, fn_801D5550);
            }
            R(3) = R(29) + 8;
            R(4) = 0;
            BL(0x80171B80u, MEMGetNextListObject_8018A6C0);
            NV_R(31, R(3));
        }
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x80171B9Cu, hle___dl__FPv);
        }
    }
    R(3) = R(29);
}

/* 0x80171BC0 fn_80171BC0 (by use) - Manager::init: init of every component
   called by: the table at 80329D7C, the table at 80329E1C */
static void manager_init(GM_CTX) {
    I2_FN(0x80171BC0u);
    NV_R(31, 0);
    NV_R(30, R(3));
    for (;;) {
        R(0) = gm_u16(R(30) + 16);
        cr_cmp_u(ctx, 0, R(31), R(0));
        if (!CR_BIT(ctx, 0)) return;
        GM_LOOP();
        R(3) = R(30) + 8;
        R(4) = R(31) & 0xFFFFu;
        BL(0x80171BECu, fn_8018A6E0);
        R(3) = gm_u32(R(3) + 4);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        { ctx->lr = 0x80171C00u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, R(31) + 1);
    }
}

/* 0x80171C30 fn_80171C30 (by use) - Component::init: pointed at by nobody, not dragged
   called by: the table at 80329CD4, the table at 80329E8C */
static void component_init(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 24, R(0));
    gm_set_u8(R(3) + 4, R(0));
    gm_set_u8(R(3) + 5, R(0));
    gm_set_u8(R(3) + 6, R(0));
    gm_set_u8(R(3) + 7, R(0));
    gm_set_u8(R(3) + 8, R(0));
    gm_set_u8(R(3) + 9, R(0));
    gm_set_u8(R(3) + 10, R(0));
    gm_set_u8(R(3) + 11, R(0));
}

/* 0x80171C60 fn_80171C60 (by use) - Manager::addComponent
   called by: the table at 80329D90, the table at 80329E30 */
static void manager_add_component(GM_CTX) {
    I2_FN(0x80171C60u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = R(30);
    R(12) = gm_u32(R(30) + 0);
    R(12) = gm_u32(R(12) + 32);
    ctx->ctr = R(12);
    { ctx->lr = 0x80171C94u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(30) + 0);
    NV_R(31, R(3));
    R(3) = R(30);
    R(4) = R(29);
    R(12) = gm_u32(R(12) + 84);
    ctx->ctr = R(12);
    { ctx->lr = 0x80171CB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(29) + 20);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 16;
        BL(0x80171CECu, hle___nw__FUl);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            gm_set_u32(R(3) + 0, R(31));
            gm_set_u32(R(3) + 4, R(30));
        }
        R(4) = R(3);
        R(3) = R(29) + 8;
        BL(0x80171D08u, MEMAppendListObject_8018A5E0);
    } else {
        R(4) = 16;
        BL(0x80171CC4u, MEMAllocFromAllocator_801D5540);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            gm_set_u32(R(3) + 0, R(31));
            gm_set_u32(R(3) + 4, R(30));
        }
        R(4) = R(3);
        R(3) = R(29) + 8;
        BL(0x80171CE0u, MEMAppendListObject_8018A5E0);
    }
}

/* 0x80171D30 fn_80171D30 (by use) - Component::setManager
   called by: the table at 80329D1C, the table at 80329ED4 */
static void component_set_manager(GM_CTX) {
    gm_set_u32(R(3) + 40, R(4));
}

/* 0x80171D40 fn_80171D40 (by use) - Manager::delComponent
   called by: the table at 80329D94, the table at 80329E34 */
static void manager_del_component(GM_CTX) {
    I2_FN(0x80171D40u);
    NV_R(30, R(4));
    R(4) = 0;
    NV_R(29, R(3));
    R(3) = R(3) + 8;
    BL(0x80171D6Cu, MEMGetNextListObject_8018A6C0);
    NV_R(31, R(3));
    for (;;) {
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(0) = gm_u32(R(31) + 4);
        cr_cmp_u(ctx, 0, R(0), R(30));
        if (CR_BIT(ctx, 2)) break;
        R(4) = R(31);
        R(3) = R(29) + 8;
        BL(0x80171D8Cu, MEMGetNextListObject_8018A6C0);
        NV_R(31, R(3));
    }
    R(4) = R(31);
    R(3) = R(29) + 8;
    BL(0x80171DA4u, fn_8018A650);
    R(3) = gm_u32(R(29) + 20);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31);
        BL(0x80171DC4u, hle___dl__FPv);
    } else {
        R(4) = R(31);
        BL(0x80171DB8u, fn_801D5550);
    }
}

/* 0x80171DE0 fn_80171DE0 (by use) - Manager::getComponent(id)
   called by: the table at 80329D98, the table at 80329E38 */
static void manager_get_component(GM_CTX) {
    I2_FN(0x80171DE0u);
    R(4) = R(4) & 0xFFFFu;
    R(3) = R(3) + 8;
    BL(0x80171DF8u, fn_8018A6E0);
    R(3) = gm_u32(R(3) + 4);
}

/* 0x80171E10 fn_80171E10 (by use) - Manager::update(chan, x, y, trig, hold, release, data): every component; the last visible one pointed at gets the press (event 0) and the release (event 5)
   called by: the table at 80329DA0, the table at 80329E40 */
static void manager_update(GM_CTX) {
    I2_FN(0x80171E10u);
    FMR(30, 1);
    NV_R(22, R(3));
    FMR(31, 2);
    NV_R(23, R(4));
    NV_R(24, R(5));
    NV_R(25, R(6));
    NV_R(26, R(7));
    NV_R(27, R(8));
    NV_R(30, 0);
    NV_R(29, 0);
    NV_R(28, 0);
    for (;;) {
        R(0) = gm_u16(R(22) + 16);
        cr_cmp_u(ctx, 0, R(28), R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        R(3) = R(22) + 8;
        R(4) = R(28) & 0xFFFFu;
        BL(0x80171E68u, fn_8018A6E0);
        NV_R(31, R(3));
        R(3) = gm_u32(R(3) + 4);
        FMR(1, 30);
        R(4) = R(23);
        R(12) = gm_u32(R(3) + 0);
        FMR(2, 31);
        R(5) = R(24);
        R(6) = R(25);
        R(12) = gm_u32(R(12) + 72);
        R(7) = R(26);
        R(8) = R(27);
        ctx->ctr = R(12);
        { ctx->lr = 0x80171E9Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(31) + 4);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 76);
            ctx->ctr = R(12);
            { ctx->lr = 0x80171EB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) NV_R(29, gm_u32(R(31) + 4));
            NV_R(30, 1);
        }
        NV_R(28, R(28) + 1);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(24), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(29) + 0);
            R(3) = R(29);
            R(4) = R(24);
            R(5) = R(1) + 20;
            R(12) = gm_u32(R(12) + 60);
            ctx->ctr = R(12);
            { ctx->lr = 0x80171F04u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(29) + 0);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 32);
            ctx->ctr = R(12);
            { ctx->lr = 0x80171F18u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(22) + 0);
            R(4) = R(3);
            R(3) = R(22);
            R(6) = R(27);
            R(12) = gm_u32(R(12) + 52);
            R(5) = 0;
            ctx->ctr = R(12);
            { ctx->lr = 0x80171F38u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(29) + 0);
            R(3) = R(29);
            R(4) = R(26);
            R(5) = R(1) + 8;
            R(12) = gm_u32(R(12) + 60);
            ctx->ctr = R(12);
            { ctx->lr = 0x80171F5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(29) + 0);
            R(3) = R(29);
            R(12) = gm_u32(R(12) + 32);
            ctx->ctr = R(12);
            { ctx->lr = 0x80171F70u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(22) + 0);
            R(4) = R(3);
            R(3) = R(22);
            R(6) = R(27);
            R(12) = gm_u32(R(12) + 52);
            R(5) = 5;
            ctx->ctr = R(12);
            { ctx->lr = 0x80171F90u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
    R(3) = R(30);
    R(11) = R(1) + 80;
}

/* 0x80171FC0 fn_80171FC0 (by use) - Component::isTriggerTarget
   called by: the table at 80329D14, the table at 80329ECC */
static void component_is_trigger_target(GM_CTX) {
    R(3) = gm_u8(R(3) + 36);
}

/* 0x80171FD0 fn_80171FD0 (by use) - Component: remembers where a drag began
   called by: the table at 80329D04, the table at 80329EBC */
static void component_set_drag_start(GM_CTX) {
    R(0) = gm_u32(R(3) + 28);
    R(0) = R(4) &R(0);
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(5) + 0);
        R(0) = 1;
        STFS(R(3) + 12, 0);
        LFS(0, R(5) + 4);
        STFS(R(3) + 16, 0);
        LFS(0, R(5) + 8);
        STFS(R(3) + 20, 0);
        gm_set_u8(R(3) + 24, R(0));
    }
}

/* 0x80172000 fn_80172000 (by use) - Manager::calc: calc of every component
   called by: the table at 80329D80, the table at 80329E20 */
static void manager_calc(GM_CTX) {
    I2_FN(0x80172000u);
    NV_R(31, 0);
    NV_R(30, R(3));
    for (;;) {
        R(0) = gm_u16(R(30) + 16);
        cr_cmp_u(ctx, 0, R(31), R(0));
        if (!CR_BIT(ctx, 0)) return;
        GM_LOOP();
        R(3) = R(30) + 8;
        R(4) = R(31) & 0xFFFFu;
        BL(0x8017202Cu, fn_8018A6E0);
        R(3) = gm_u32(R(3) + 4);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80172040u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, R(31) + 1);
    }
}

/* 0x80172070 fn_80172070 (by use) - Component::calc: nothing
   called by: the table at 80329CD8, the table at 80329E90 */
static void component_calc(GM_CTX) {

}

/* 0x80172080 fn_80172080 (by use) - Manager::draw: draw of every component
   called by: the table at 80329D88, the table at 80329E28 */
static void manager_draw(GM_CTX) {
    I2_FN(0x80172080u);
    NV_R(31, 0);
    NV_R(30, R(3));
    for (;;) {
        R(0) = gm_u16(R(30) + 16);
        cr_cmp_u(ctx, 0, R(31), R(0));
        if (!CR_BIT(ctx, 0)) return;
        GM_LOOP();
        R(3) = R(30) + 8;
        R(4) = R(31) & 0xFFFFu;
        BL(0x801720ACu, fn_8018A6E0);
        R(3) = gm_u32(R(3) + 4);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x801720C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, R(31) + 1);
    }
}

/* 0x801720F0 fn_801720F0 (by use) - Component::draw: nothing
   called by: the table at 80329E98 */
static void component_draw(GM_CTX) {

}

/* 0x80172100 fn_80172100 (by use) - Manager::setAllComponentTriggerTarget(on)
   called by: the table at 80329DA8, the table at 80329E48 */
static void manager_set_all_trigger(GM_CTX) {
    I2_FN(0x80172100u);
    NV_R(31, 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    for (;;) {
        R(0) = gm_u16(R(29) + 16);
        cr_cmp_u(ctx, 0, R(31), R(0));
        if (!CR_BIT(ctx, 0)) return;
        GM_LOOP();
        R(3) = R(29) + 8;
        R(4) = R(31) & 0xFFFFu;
        BL(0x80172134u, fn_8018A6E0);
        R(3) = gm_u32(R(3) + 4);
        R(4) = R(30);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 80);
        ctx->ctr = R(12);
        { ctx->lr = 0x8017214Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, R(31) + 1);
    }
}

/* 0x80172180 fn_80172180 (by use) - Component::setTriggerTarget(on)
   called by: the table at 80329D18, the table at 80329ED0 */
static void component_set_trigger(GM_CTX) {
    gm_set_u8(R(3) + 36, R(4));
}

/* 0x80172190 fn_80172190 (by use) - PaneManager's destructor: the components and both lists' records
   called by: the table at 80329D8C */
static void pane_manager_dtor(GM_CTX) {
    I2_FN(0x80172190u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        R(5) = VT_PANE_MANAGER;
        gm_set_u32(R(3) + 0, R(5));
        R(3) = R(3) + 24;
        BL(0x801721D0u, MEMGetNextListObject_8018A6C0);
        NV_R(31, R(3));
        for (;;) {
            cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
            if (CR_BIT(ctx, 2)) break;
            GM_LOOP();
            R(4) = R(31);
            R(3) = R(29) + 24;
            BL(0x801721E4u, fn_8018A650);
            R(3) = gm_u32(R(29) + 20);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(31) + 4);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(12) = gm_u32(R(3) + 0);
                    R(4) = 1;
                    R(12) = gm_u32(R(12) + 28);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80172228u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
                R(3) = R(31);
                BL(0x80172230u, hle___dl__FPv);
            } else {
                R(4) = gm_u32(R(31) + 4);
                BL(0x801721F8u, fn_801D5550);
                R(3) = gm_u32(R(29) + 20);
                R(4) = R(31);
                BL(0x80172204u, fn_801D5550);
            }
            R(3) = R(29) + 24;
            R(4) = 0;
            BL(0x8017223Cu, MEMGetNextListObject_8018A6C0);
            NV_R(31, R(3));
        }
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(29) + 8;
            R(4) = VT_GUI_MANAGER;
            gm_set_u32(R(29) + 0, R(4));
            R(4) = 0;
            BL(0x80172268u, MEMGetNextListObject_8018A6C0);
            NV_R(31, R(3));
            for (;;) {
                cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                if (CR_BIT(ctx, 2)) break;
                GM_LOOP();
                R(4) = R(31);
                R(3) = R(29) + 8;
                BL(0x8017227Cu, fn_8018A650);
                R(3) = gm_u32(R(29) + 20);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(31);
                    BL(0x8017229Cu, hle___dl__FPv);
                } else {
                    R(4) = R(31);
                    BL(0x80172290u, fn_801D5550);
                }
                R(3) = R(29) + 8;
                R(4) = 0;
                BL(0x801722A8u, MEMGetNextListObject_8018A6C0);
                NV_R(31, R(3));
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(29);
            BL(0x801722C4u, hle___dl__FPv);
        }
    }
    R(3) = R(29);
}

/* 0x801722F0 fn_801722F0 (by use) - PaneComponent's destructor
   called by: the table at 80329CE4 */
static void pane_component_dtor(GM_CTX) {
    I2_FN(0x801722F0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 1)) BL(0x80172318u, hle___dl__FPv);
    }
    R(3) = R(31);
}

/* 0x80172330 fn_80172330 (by use) - Component's destructor
   called by: the table at 80329E9C */
static void component_dtor(GM_CTX) {
    I2_FN(0x80172330u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 1)) BL(0x80172358u, hle___dl__FPv);
    }
    R(3) = R(31);
}

/* 0x80172370 fn_80172370 (by use) - PaneManager::createLayoutScene(layout): ids from 0, then a component for every pane below the root
   called by: the table at 80329DB0 */
static void pane_manager_create_scene(GM_CTX) {
    R(5) = 0x80370000u;
    R(0) = 0;
    gm_set_u32(HBM_PANE_ID, R(0));
    R(4) = gm_u32(R(4) + 16);
    R(12) = gm_u32(R(3) + 0);
    R(4) = R(4) + 16;
    R(12) = gm_u32(R(12) + 92);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x801723A0 fn_801723A0 (by use) - PaneManager::addLayoutScene(layout): the same, the ids going on
   called by: the table at 80329DB4 */
static void pane_manager_add_scene(GM_CTX) {
    R(12) = gm_u32(R(3) + 0);
    R(4) = gm_u32(R(4) + 16);
    R(12) = gm_u32(R(12) + 92);
    R(4) = R(4) + 16;
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x801723C0 fn_801723C0 (by use) - PaneManager::walkInChildren: a PaneComponent for each pane, a trigger target when the pane is a bounding box; recursive
   called by: the table at 80329DCC */
static void pane_manager_walk(GM_CTX) {
    I2_FN(0x801723C0u);
    NV_R(27, gm_u32(R(4) + 4));
    NV_R(28, R(3));
    NV_R(23, VT_COMPONENT);
    NV_R(25, VT_PANE_COMPONENT);
    NV_R(31, D_80378018);
    NV_R(30, D_80378028);
    NV_R(26, R(4) + 4);
    NV_R(22, 0x80370000u);
    NV_R(24, 0);
    for (;;) {
        cr_cmp_u(ctx, 0, R(27), R(26));
        if (CR_BIT(ctx, 2)) {
            R(11) = R(1) + 64;
            return;
        }
        GM_LOOP();
        R(3) = gm_u32(R(28) + 20);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 48;
            BL(0x80172494u, hle___nw__FUl);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            NV_R(29, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(HBM_PANE_ID);
                gm_set_u32(R(3) + 0, R(23));
                gm_set_u8(R(3) + 24, R(24));
                gm_set_u32(R(3) + 28, R(24));
                gm_set_u32(R(3) + 32, R(0));
                gm_set_u8(R(3) + 36, R(24));
                gm_set_u32(R(3) + 40, R(24));
                R(12) = gm_u32(VT_COMPONENT_C);
                ctx->ctr = R(12);
                { ctx->lr = 0x801724C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                gm_set_u32(R(29) + 0, R(25));
                gm_set_u32(R(29) + 44, R(24));
            }
            R(3) = 16;
            BL(0x801724D8u, hle___nw__FUl);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(27) - 4;
                gm_set_u32(R(3) + 0, R(0));
                gm_set_u32(R(3) + 4, R(29));
            }
            NV_R(21, R(3));
        } else {
            R(4) = 48;
            BL(0x80172420u, MEMAllocFromAllocator_801D5540);
            NV_R(29, R(3));
            R(3) = gm_u32(R(28) + 20);
            R(4) = 16;
            BL(0x80172430u, MEMAllocFromAllocator_801D5540);
            cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
            NV_R(21, R(3));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(HBM_PANE_ID);
                R(3) = R(29);
                gm_set_u32(R(29) + 0, R(23));
                gm_set_u8(R(29) + 24, R(24));
                gm_set_u32(R(29) + 28, R(24));
                gm_set_u32(R(29) + 32, R(0));
                gm_set_u8(R(29) + 36, R(24));
                gm_set_u32(R(29) + 40, R(24));
                R(12) = gm_u32(R(29) + 0);
                R(12) = gm_u32(R(12) + 12);
                ctx->ctr = R(12);
                { ctx->lr = 0x8017246Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                gm_set_u32(R(29) + 0, R(25));
                gm_set_u32(R(29) + 44, R(24));
            }
            cr_cmp_s(ctx, 0, (int32_t)R(21), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(27) - 4;
                gm_set_u32(R(21) + 0, R(0));
                gm_set_u32(R(21) + 4, R(29));
            }
        }
        R(4) = R(21);
        R(3) = R(28) + 24;
        BL(0x801724FCu, MEMAppendListObject_8018A5E0);
        R(4) = gm_u32(HBM_PANE_ID);
        NV_R(21, R(27) - 4);
        R(3) = R(29);
        R(0) = R(4) + 1;
        gm_set_u32(HBM_PANE_ID, R(0));
        R(4) = R(21);
        R(12) = gm_u32(R(29) + 0);
        R(12) = gm_u32(R(12) + 96);
        ctx->ctr = R(12);
        { ctx->lr = 0x80172524u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(21) + 0);
        R(3) = R(21);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        { ctx->lr = 0x80172538u; ppc_call_indirect(ctx, base, ctx->ctr); }
        for (;;) {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = 0;
                break;
            }
            GM_LOOP();
            cr_cmp_u(ctx, 0, R(3), R(31));
            if (CR_BIT(ctx, 2)) {
                R(0) = 1;
                break;
            }
            R(3) = gm_u32(R(3) + 0);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = 0;
        } else {
            R(0) = R(21);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(29) + 0);
            R(3) = R(29);
            R(4) = 1;
            R(12) = gm_u32(R(12) + 80);
            ctx->ctr = R(12);
            { ctx->lr = 0x80172594u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(12) = gm_u32(R(21) + 0);
        R(3) = R(21);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        { ctx->lr = 0x801725A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        for (;;) {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = 0;
                break;
            }
            GM_LOOP();
            cr_cmp_u(ctx, 0, R(3), R(30));
            if (CR_BIT(ctx, 2)) {
                R(0) = 1;
                break;
            }
            R(3) = gm_u32(R(3) + 0);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = 0;
        } else {
            R(0) = R(21);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(29) + 0);
            R(3) = R(29);
            R(4) = 1;
            R(12) = gm_u32(R(12) + 80);
            ctx->ctr = R(12);
            { ctx->lr = 0x80172604u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        R(12) = gm_u32(R(28) + 0);
        R(3) = R(28);
        R(4) = R(29);
        R(12) = gm_u32(R(12) + 32);
        ctx->ctr = R(12);
        { ctx->lr = 0x8017261Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(28) + 0);
        R(3) = R(28);
        R(4) = R(21) + 16;
        R(12) = gm_u32(R(12) + 92);
        ctx->ctr = R(12);
        { ctx->lr = 0x80172634u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(27, gm_u32(R(27) + 0));
    }
}

/* 0x80172660 fn_80172660 (by use) - PaneComponent::setPane
   called by: the table at 80329D28 */
static void pane_component_set_pane(GM_CTX) {
    gm_set_u32(R(3) + 44, R(4));
}

/* 0x80172670 fn_80172670 (by use) - Pane's GetRuntimeTypeInfo (the address of its type record)
   called by: the table at 8032B31C */
static void pane_get_rtti(GM_CTX) {
    R(3) = LYT_PANE_RTTI;
}

/* 0x80172680 fn_80172680 (by use) - PaneManager::delLayoutScene(layout)
   called by: the table at 80329DB8 */
static void pane_manager_del_scene(GM_CTX) {
    R(12) = gm_u32(R(3) + 0);
    R(4) = gm_u32(R(4) + 16);
    R(12) = gm_u32(R(12) + 96);
    R(4) = R(4) + 16;
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x801726A0 fn_801726A0 (by use) - PaneManager: deletes the components of a pane's children; recursive
   called by: the table at 80329DD0 */
static void pane_manager_del_walk(GM_CTX) {
    I2_FN(0x801726A0u);
    NV_R(31, gm_u32(R(4) + 4));
    NV_R(26, R(3));
    NV_R(30, R(4) + 4);
    NV_R(29, 0x80370000u);
    for (;;) {
        cr_cmp_u(ctx, 0, R(31), R(30));
        if (CR_BIT(ctx, 2)) {
            R(11) = R(1) + 32;
            return;
        }
        GM_LOOP();
        R(3) = R(26) + 24;
        R(4) = 0;
        BL(0x801726D4u, MEMGetNextListObject_8018A6C0);
        NV_R(27, R(3));
        NV_R(28, R(31) - 4);
        for (;;) {
            cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
            if (CR_BIT(ctx, 2)) break;
            GM_LOOP();
            R(0) = gm_u32(R(27) + 0);
            cr_cmp_u(ctx, 0, R(0), R(28));
            if (CR_BIT(ctx, 2)) break;
            R(4) = R(27);
            R(3) = R(26) + 24;
            BL(0x801726F8u, MEMGetNextListObject_8018A6C0);
            NV_R(27, R(3));
        }
        R(12) = gm_u32(R(26) + 0);
        R(3) = R(26);
        R(4) = gm_u32(R(27) + 4);
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x8017271Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = R(27);
        R(3) = R(26) + 24;
        BL(0x80172728u, fn_8018A650);
        R(3) = gm_u32(HBM_PANE_ID);
        R(0) = R(3) - 1;
        gm_set_u32(HBM_PANE_ID, R(0));
        R(3) = gm_u32(R(26) + 20);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(27) + 4);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(3) + 0);
                R(4) = 1;
                R(12) = gm_u32(R(12) + 28);
                ctx->ctr = R(12);
                { ctx->lr = 0x80172778u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(3) = R(27);
            BL(0x80172780u, hle___dl__FPv);
        } else {
            R(4) = gm_u32(R(27) + 4);
            BL(0x80172748u, fn_801D5550);
            R(3) = gm_u32(R(26) + 20);
            R(4) = R(27);
            BL(0x80172754u, fn_801D5550);
        }
        R(12) = gm_u32(R(26) + 0);
        R(3) = R(26);
        R(4) = R(31) + 12;
        R(12) = gm_u32(R(12) + 96);
        ctx->ctr = R(12);
        { ctx->lr = 0x80172798u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(31, gm_u32(R(31) + 0));
    }
}

/* 0x801727C0 fn_801727C0 (by use) - PaneManager::getPaneComponentByPane(pane), 0 when it has none
   called by: the table at 80329DBC */
static void pane_manager_find(GM_CTX) {
    I2_FN(0x801727C0u);
    NV_R(31, 0);
    NV_R(30, R(4));
    NV_R(29, R(3));
    for (;;) {
        R(0) = gm_u16(R(29) + 16);
        cr_cmp_u(ctx, 0, R(31), R(0));
        if (!CR_BIT(ctx, 0)) {
            R(3) = 0;
            return;
        }
        GM_LOOP();
        R(3) = R(29) + 24;
        R(4) = R(31) & 0xFFFFu;
        BL(0x801727F4u, fn_8018A6E0);
        R(0) = gm_u32(R(3) + 0);
        cr_cmp_u(ctx, 0, R(0), R(30));
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(3) + 4);
            return;
        }
        NV_R(31, R(31) + 1);
    }
}

/* 0x80172840 fn_80172840 (by use) - PaneManager::setAllBoundingBoxComponentTriggerTarget(on)
   called by: the table at 80329DC8 */
static void pane_manager_set_bounding_trigger(GM_CTX) {
    I2_FN(0x80172840u);
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(28, 0);
    NV_R(29, HBM_BOUNDING_RTTI);
    for (;;) {
        R(0) = gm_u16(R(26) + 16);
        cr_cmp_u(ctx, 0, R(28), R(0));
        if (!CR_BIT(ctx, 0)) {
            R(11) = R(1) + 32;
            return;
        }
        GM_LOOP();
        R(3) = R(26) + 24;
        R(4) = R(28) & 0xFFFFu;
        BL(0x80172878u, fn_8018A6E0);
        NV_R(30, gm_u32(R(3) + 0));
        NV_R(31, R(3));
        R(12) = gm_u32(R(30) + 0);
        R(3) = R(30);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        { ctx->lr = 0x80172894u; ppc_call_indirect(ctx, base, ctx->ctr); }
        for (;;) {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = 0;
                break;
            }
            GM_LOOP();
            cr_cmp_u(ctx, 0, R(3), R(29));
            if (CR_BIT(ctx, 2)) {
                R(0) = 1;
                break;
            }
            R(3) = gm_u32(R(3) + 0);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) NV_R(30, 0);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(31) + 4);
            R(4) = R(27);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 80);
            ctx->ctr = R(12);
            { ctx->lr = 0x801728E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
        NV_R(28, R(28) + 1);
    }
}

/* 0x80172910 fn_80172910 (by use) - PaneComponent::contain(x, y): the point through the inverse of the pane's matrix, inside its rectangle
   called by: the table at 80329D24 */
static void pane_component_contain(GM_CTX) {
    I2_FN(0x80172910u);
    FMR(31, 2);
    FMR(30, 1);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 40);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(0);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 80);
        ctx->ctr = R(12);
        { ctx->lr = 0x80172968u; ppc_call_indirect(ctx, base, ctx->ctr); }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(31, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(30) + 44);
            R(4) = R(1) + 56;
            R(3) = R(3) + 132;
            BL(0x8017298Cu, PSMTXInverse_801C07A0);
            R(3) = 0x802F0000u;
            STFS(R(1) + 8, 30);
            LFS(0, GUI_CONSTS);
            R(3) = R(1) + 56;
            STFS(R(1) + 12, 31);
            R(4) = R(1) + 8;
            R(5) = R(1) + 40;
            STFS(R(1) + 16, 0);
            BL(0x801729B0u, PSMTXMultVec_801C1160);
            R(4) = gm_u32(R(30) + 44);
            R(5) = R(31);
            R(3) = R(1) + 24;
            BL(0x801729C0u, fn_80183960);
            LFS(0, R(1) + 24);
            LFS(1, R(1) + 40);
            cr_fcmp(ctx, 0, F(0), F(1));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                LFS(0, R(1) + 32);
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    LFS(0, R(1) + 36);
                    LFS(1, R(1) + 44);
                    cr_fcmp(ctx, 0, F(0), F(1));
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                    if (CR_BIT(ctx, 2)) {
                        LFS(0, R(1) + 28);
                        cr_fcmp(ctx, 0, F(1), F(0));
                        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                        if (CR_BIT(ctx, 2)) {
                            R(3) = 1;
                            return;
                        }
                    }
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

/* 0x80172A40 fn_80172A40 (by use) - PaneManager::getDrawInfo
   called by: the table at 80329DC0 */
static void pane_manager_get_draw_info(GM_CTX) {
    R(3) = gm_u32(R(3) + 36);
}

/* 0x80172A50 fn_80172A50 (by use) - PaneComponent::draw: the pane's outline, four lines
   called by: the table at 80329CE0 */
static void pane_component_draw(GM_CTX) {
    I2_FN(0x80172A50u);
    NV_R(31, GUI_CONSTS);
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 40);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 80);
    ctx->ctr = R(12);
    { ctx->lr = 0x80172A94u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(30) + 44);
        R(0) = gm_u32(GUI_CONSTS_4);
        LFS(1, R(3) + 76);
        LFS(0, R(3) + 80);
        LFS(31, R(3) + 144);
        LFS(30, R(3) + 160);
        STFS(R(1) + 16, 1);
        gm_set_u32(R(1) + 8, R(0));
        R(0) = gm_u8(R(30) + 4);
        STFS(R(1) + 20, 0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = 0;
            R(0) = 255;
            gm_set_u8(R(1) + 8, R(3));
            gm_set_u8(R(1) + 10, R(0));
        }
        LFS(1, GUI_CONSTS_8);
        R(4) = R(1) + 8;
        LFS(0, R(1) + 20);
        R(3) = 8;
        LFS(2, R(1) + 16);
        FS(0, F(0) * F(1));
        LFS(5, GUI_CONSTS);
        FS(3, F(2) * F(1));
        FS(2, F(30) - F(0));
        FS(1, F(31) - F(3));
        FS(3, F(31) + F(3));
        FMR(4, 2);
        BL(0x80172B10u, hle_fn_80171680);
        LFS(1, R(1) + 16);
        R(4) = R(1) + 8;
        LFS(2, GUI_CONSTS_8);
        R(3) = 8;
        LFS(0, R(1) + 20);
        FS(1, F(1) * F(2));
        LFS(5, GUI_CONSTS);
        FS(0, F(0) * F(2));
        FS(1, F(31) + F(1));
        FS(2, F(30) - F(0));
        FS(4, F(30) + F(0));
        FMR(3, 1);
        BL(0x80172B44u, hle_fn_80171680);
        LFS(1, GUI_CONSTS_8);
        R(4) = R(1) + 8;
        LFS(0, R(1) + 20);
        R(3) = 8;
        LFS(2, R(1) + 16);
        FS(0, F(0) * F(1));
        LFS(5, GUI_CONSTS);
        FS(3, F(2) * F(1));
        FS(2, F(30) + F(0));
        FS(1, F(31) + F(3));
        FS(3, F(31) - F(3));
        FMR(4, 2);
        BL(0x80172B78u, hle_fn_80171680);
        LFS(1, R(1) + 16);
        R(4) = R(1) + 8;
        LFS(2, GUI_CONSTS_8);
        R(3) = 8;
        LFS(0, R(1) + 20);
        FS(1, F(1) * F(2));
        LFS(5, GUI_CONSTS);
        FS(0, F(0) * F(2));
        FS(1, F(31) - F(1));
        FS(2, F(30) + F(0));
        FS(4, F(30) - F(0));
        FMR(3, 1);
        BL(0x80172BACu, hle_fn_80171680);
    }
}

/* 0x80172BE0 fn_80172BE0 (by use) - a pane and all its parents are visible; recursive
   called by: pane_visible_up, pane_component_is_visible */
static void pane_visible_up(GM_CTX) {
    I2_FN(0x80172BE0u);
    R(0) = gm_u8(R(3) + 207);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + 12);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(3) + 207);
            R(0) = R(0) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(3) + 12);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(3) + 207);
                    R(0) = R(0) & 0x1u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = gm_u32(R(3) + 12);
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = gm_u8(R(3) + 207);
                            R(0) = R(0) & 0x1u;
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                NV_R(31, gm_u32(R(3) + 12));
                                cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
                                if (!CR_BIT(ctx, 2)) {
                                    R(3) = R(31);
                                    BL(0x80172C98u, hle_fn_80172CE0);
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                    if (!CR_BIT(ctx, 2)) {
                                        R(3) = R(31);
                                        BL(0x80172CB0u, hle_fn_80172CF0);
                                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                        if (!CR_BIT(ctx, 2)) {
                                            R(3) = R(31);
                                            BL(0x80172CC8u, hle_fn_80172CF0);
                                            BL(0x80172CCCu, hle_fn_80172BE0);
                                        } else {
                                            R(3) = 1;
                                        }
                                    } else {
                                        R(3) = 0;
                                    }
                                } else {
                                    R(3) = 1;
                                }
                            } else {
                                R(3) = 0;
                            }
                        } else {
                            R(3) = 1;
                        }
                    } else {
                        R(3) = 0;
                    }
                } else {
                    R(3) = 1;
                }
            } else {
                R(3) = 0;
            }
        } else {
            R(3) = 1;
        }
    } else {
        R(3) = 0;
    }
}

/* 0x80172CE0 fn_80172CE0 (by use) - Pane::IsVisible
   called by: pane_visible_up */
static void pane_is_visible(GM_CTX) {
    R(0) = gm_u8(R(3) + 207);
    R(3) = R(0) & 0x1u;
}

/* 0x80172CF0 fn_80172CF0 (by use) - Pane::GetParent
   called by: pane_visible_up */
static void pane_get_parent(GM_CTX) {
    R(3) = gm_u32(R(3) + 12);
}

/* 0x80172D00 fn_80172D00 (by use) - PaneComponent::isVisible: the pane and all its parents (five levels in place, then pane_visible_up)
   called by: the table at 80329D20 */
static void pane_component_is_visible(GM_CTX) {
    R(3) = gm_u32(R(3) + 44);
    R(0) = gm_u8(R(3) + 207);
    R(0) = R(0) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + 12);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(3) + 207);
            R(0) = R(0) & 0x1u;
            CR0(ctx, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(3) + 12);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(3) + 207);
                    R(0) = R(0) & 0x1u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = gm_u32(R(3) + 12);
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = gm_u8(R(3) + 207);
                            R(0) = R(0) & 0x1u;
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 2)) {
                                R(3) = gm_u32(R(3) + 12);
                                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                if (!CR_BIT(ctx, 2)) {
                                    R(0) = gm_u8(R(3) + 207);
                                    R(0) = R(0) & 0x1u;
                                    CR0(ctx, R(0));
                                    if (!CR_BIT(ctx, 2)) {
                                        R(3) = gm_u32(R(3) + 12);
                                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                        if (!CR_BIT(ctx, 2)) {
                                            hle_fn_80172BE0(ctx, base);
                                        } else {
                                            R(3) = 1;
                                        }
                                    } else {
                                        R(3) = 0;
                                    }
                                } else {
                                    R(3) = 1;
                                }
                            } else {
                                R(3) = 0;
                            }
                        } else {
                            R(3) = 1;
                        }
                    } else {
                        R(3) = 0;
                    }
                } else {
                    R(3) = 1;
                }
            } else {
                R(3) = 0;
            }
        } else {
            R(3) = 1;
        }
    } else {
        R(3) = 0;
    }
}

/* 0x80172DE0 fn_80172DE0 (by use) - an empty virtual function of the base Manager
   called by: the table at 80329CDC, the table at 80329D84, the table at 80329E24, the table at 80329E94 */
static void manager_empty_a(GM_CTX) {

}

/* 0x80172DF0 fn_80172DF0 (by use) - an empty virtual function of the base Manager
   called by: the table at 80329CD0, the table at 80329D78, the table at 80329E18, the table at 80329E88 */
static void manager_empty_b(GM_CTX) {

}

/* 0x80172E00 fn_80172E00 (by use) - a virtual function that returns 0
   called by: the table at 80329D0C, the table at 80329EC4 */
static void manager_return_0(GM_CTX) {
    R(3) = 0;
}

/* 0x80172E10 fn_80172E10 (by use) - Component: the buttons that drag it
   called by: the table at 80329D08, the table at 80329EC0 */
static void component_set_drag_mask(GM_CTX) {
    gm_set_u32(R(3) + 28, R(4));
}

/* 0x80172E20 fn_80172E20 (by use) - an empty virtual function of Component
   called by: the table at 80329CFC, the table at 80329EB4 */
static void component_empty(GM_CTX) {

}

/* 0x80172E30 fn_80172E30 (by use) - PaneComponent::getPane
   called by: the table at 80329D2C */
static void pane_component_get_pane(GM_CTX) {
    R(3) = gm_u32(R(3) + 44);
}

/* 0x80172E40 fn_80172E40 (by use) - Manager::setEventHandler: and the handler gets the manager
   called by: the table at 80329DAC, the table at 80329E4C */
static void manager_set_handler(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    gm_set_u32(R(3) + 4, R(4));
    R(0) = R(3);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(4);
        R(4) = R(0);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x80172E70 fn_80172E70 (by use) - EventHandler::setManager
   called by: the table at 8032AF3C, the table at 8032AF84 */
static void handler_set_manager(GM_CTX) {
    gm_set_u32(R(3) + 4, R(4));
}

/* 0x80172E80 fn_80172E80 (by use) - a virtual function that returns 0
   called by: the table at 80329D9C, the table at 80329E3C */
static void manager_return_0b(GM_CTX) {
    R(3) = 0;
}

/* 0x80172E90 fn_80172E90 (by use) - PaneManager::setDrawInfo
   called by: the table at 80329DC4 */
static void pane_manager_set_draw_info(GM_CTX) {
    gm_set_u32(R(3) + 36, R(4));
}


/* ================================================================== Controller: a Wii Remote */

/* 0x80172EA0 fn_80172EA0 (by use) - the WPAD connect callback: the speaker's flags cleared, then the callback that was there before
   called by: controller_connect_cb, controller_init_callback */
static void controller_connect_cb(GM_CTX) {
    I2_FN(0x80172EA0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        NV_R(29, rotl32(R(3), 2) & 0xFFFFFFFCu);
        NV_R(28, HBM_CONTROLLERS);
        R(4) = gm_u32(R(28) + R(29));
        R(0) = gm_u8(R(4) + 64);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(4) = FN_80172FB0;
            BL(0x80172F00u, fn_801E10F0);
            R(3) = gm_u32(R(28) + R(29));
            R(0) = 1;
            gm_set_u8(R(3) + 64, R(0));
        }
        R(3) = R(30);
        R(4) = 0;
        R(5) = 0;
        BL(0x80172F1Cu, fn_801E1E20);
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
        if (CR_BIT(ctx, 2)) {
            NV_R(28, rotl32(R(3), 2) & 0xFFFFFFFCu);
            NV_R(29, HBM_CONTROLLERS);
            R(4) = gm_u32(R(29) + R(28));
            R(4) = gm_u32(R(4) + 40);
            BL(0x80172F38u, fn_801E10F0);
            R(3) = gm_u32(R(29) + R(28));
            R(0) = 0;
            gm_set_u8(R(3) + 64, R(0));
            R(3) = gm_u32(R(29) + R(28));
            gm_set_u8(R(3) + 66, R(0));
            R(3) = gm_u32(R(29) + R(28));
            gm_set_u8(R(3) + 67, R(0));
        }
    }
    R(0) = rotl32(R(30), 2) & 0xFFFFFFFCu;
    R(3) = HBM_CONTROLLERS;
    R(3) = gm_u32(R(3) + R(0));
    R(12) = gm_u32(R(3) + 36);
    cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = FN_80172EA0;
        cr_cmp_u(ctx, 0, R(12), R(3));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30);
            R(4) = R(31);
            ctx->ctr = R(12);
            { ctx->lr = 0x80172F90u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80172FB0 fn_80172FB0 (by use) - the WPAD extension callback: the previous one, and the speaker connected again
   called by: controller_connect_cb, controller_init_callback */
static void controller_extension_cb(GM_CTX) {
    I2_FN(0x80172FB0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 255);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
        R(4) = HBM_CONTROLLERS;
        NV_R(29, gm_u32(R(4) + R(0)));
        NV_R(28, gm_u32(R(29) + 0));
        R(3) = R(28);
        BL(0x80172FF8u, fn_801E1DD0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(28);
            R(4) = 2;
            R(5) = 0;
            BL(0x80173010u, fn_801E1E20);
            R(0) = (int32_t)R(28) * 48;
            R(4) = R(28);
            R(3) = HBM_SPK_ALARMS2;
            NV_R(28, R(3) + R(0));
            R(3) = R(28);
            BL(0x8017302Cu, hle_fn_801ABA70);
            R(3) = R(28);
            BL(0x80173034u, hle_fn_801AB640);
            R(4) = 0x80000000u;
            R(0) = gm_u32(OS_BUS_CLOCK);
            R(3) = 0x10620000u;
            R(4) = R(3) + 19923;
            R(7) = FN_801730C0;
            R(0) = rotl32(R(0), 30) & 0x3FFFFFFFu;
            R(3) = R(28);
            R(0) = ((uint64_t)R(4) * R(0)) >> 32;
            R(5) = 0;
            R(0) = rotl32(R(0), 26) & 0x3FFFFFFu;
            R(6) = (int32_t)R(0) * 1000;
            BL(0x80173068u, OSSetAlarm_801AB540);
            R(0) = 1;
            gm_set_u8(R(29) + 65, R(0));
        }
    }
    R(0) = rotl32(R(30), 2) & 0xFFFFFFFCu;
    R(3) = HBM_CONTROLLERS;
    R(3) = gm_u32(R(3) + R(0));
    R(12) = gm_u32(R(3) + 40);
    cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = R(31);
        ctx->ctr = R(12);
        { ctx->lr = 0x8017309Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
}

/* 0x801730C0 fn_801730C0 (by use) - the speaker alarm: the remote speaker into its play state
   called by: controller_extension_cb, controller_update_sound */
static void controller_speaker_alarm(GM_CTX) {
    I2_FN(0x801730C0u);
    BL(0x801730D8u, hle_fn_801ABA80);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(4) = HBM_CONTROLLERS;
    NV_R(31, gm_u32(R(4) + R(0)));
    NV_R(30, gm_u32(R(31) + 0));
    R(3) = R(30);
    BL(0x801730F4u, fn_801E1DD0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(30);
        R(4) = 3;
        R(5) = 0;
        BL(0x8017310Cu, fn_801E1E20);
    }
    R(0) = 0;
    gm_set_u8(R(31) + 65, R(0));
}

/* 0x80173130 fn_80173130 (by use) - Controller's constructor(chan, RemoteSpk)
   called by: hb_create */
static void controller_ctor(GM_CTX) {
    I2_FN(0x80173130u);
    R(6) = 0x802F0000u;
    cr_cmp_s(ctx, 0, (int32_t)R(4), 4);
    R(7) = 0;
    LFS(0, F_1);
    R(0) = 1;
    NV_R(31, HBM_SPK_FLAGS);
    NV_R(29, R(4));
    NV_R(28, R(3));
    gm_set_u32(R(3) + 0, R(4));
    gm_set_u8(R(3) + 28, R(7));
    STFS(R(3) + 4, 0);
    gm_set_u32(R(3) + 32, R(5));
    gm_set_u32(R(3) + 36, R(7));
    gm_set_u32(R(3) + 40, R(7));
    gm_set_u8(R(3) + 64, R(7));
    gm_set_u8(R(3) + 65, R(7));
    gm_set_u8(R(3) + 68, R(0));
    if (CR_BIT(ctx, 0)) {
        NV_R(30, (int32_t)R(4) * 48);
        R(3) = HBM_SPK_FLAGS;
        R(0) = HBM_SPK_FLAGS_8;
        gm_set_u8(R(3) + R(4), R(7));
        R(3) = R(0) + R(30);
        BL(0x801731B0u, hle_OSCreateAlarm);
        R(0) = HBM_SPK_ALARMS2;
        R(3) = R(0) + R(30);
        BL(0x801731BCu, hle_OSCreateAlarm);
        R(0) = rotl32(R(29), 2) & 0xFFFFFFFCu;
        R(3) = HBM_CONTROLLERS;
        gm_set_u32(R(3) + R(0), R(28));
    }
    R(3) = R(28);
}

/* 0x801731F0 fn_801731F0 (by use) - Controller::initCallback: its connect and extension callbacks in, the game's kept
   called by: hb_init */
static void controller_init_callback(GM_CTX) {
    I2_FN(0x801731F0u);
    NV_R(30, R(3));
    R(3) = 0;
    BL(0x80173210u, fn_801E5450);
    R(3) = gm_u32(R(30) + 0);
    R(4) = FN_80172EA0;
    BL(0x80173220u, fn_801E1060);
    gm_set_u32(R(30) + 36, R(3));
    R(3) = 1;
    BL(0x8017322Cu, fn_801E5450);
    R(3) = gm_u32(R(30) + 0);
    R(4) = FN_80172FB0;
    BL(0x8017323Cu, fn_801E10F0);
    gm_set_u32(R(30) + 40, R(3));
    NV_R(31, 1);
    R(3) = gm_u32(R(30) + 0);
    R(4) = R(1) + 8;
    gm_set_u8(R(30) + 68, R(31));
    BL(0x80173254u, WPADProbe_801E0F40);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        gm_set_u8(R(30) + 64, R(31));
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(3), -1);
        if (CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u8(R(30) + 64, R(0));
        }
    }
}

/* 0x80173290 fn_80173290 (by use) - Controller::clearCallback: the game's callbacks back
   called by: hb_calc */
static void controller_clear_callback(GM_CTX) {
    I2_FN(0x80173290u);
    R(4) = 1;
    R(5) = 0;
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 0);
    BL(0x801732B8u, fn_801E1E20);
    R(3) = 0;
    BL(0x801732C0u, fn_801E5450);
    R(3) = gm_u32(R(30) + 0);
    R(4) = gm_u32(R(30) + 36);
    BL(0x801732CCu, fn_801E1060);
    R(3) = 1;
    BL(0x801732D4u, fn_801E5450);
    NV_R(31, 0);
    gm_set_u32(R(30) + 36, R(31));
    R(3) = gm_u32(R(30) + 0);
    R(4) = gm_u32(R(30) + 40);
    BL(0x801732E8u, fn_801E10F0);
    gm_set_u32(R(30) + 40, R(31));
}

/* 0x80173310 fn_80173310 (by use) - Controller::setKpad(data, pointer valid): the pointer and the buttons; the Classic Controller's A, +, - and HOME as the Remote's
   called by: hb_update_controllers */
static void controller_set_kpad(GM_CTX) {
    R(6) = gm_u32(R(4) + 0);
    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(6) + 92);
            cr_cmp_u(ctx, 0, R(0), 0x2u);
            int go1 = 0;
            if (!CR_BIT(ctx, 2)) {
                go1 = 1;
            } else {
                R(0) = gm_u32(R(4) + 12);
                cr_cmp_u(ctx, 0, R(0), 0x2u);
                if (!CR_BIT(ctx, 2)) {
                    go1 = 1;
                } else {
                    LFS(1, R(4) + 4);
                    LFS(0, R(4) + 8);
                    STFS(R(3) + 8, 1);
                    STFS(R(3) + 12, 0);
                }
            }
            if (go1) {
                LFS(0, R(6) + 32);
                STFS(R(3) + 8, 0);
                R(5) = gm_u32(R(4) + 0);
                LFS(0, R(5) + 36);
                STFS(R(3) + 12, 0);
            }
        }
        R(7) = gm_u32(R(4) + 0);
        R(0) = gm_u32(R(7) + 4);
        gm_set_u32(R(3) + 16, R(0));
        R(6) = gm_u32(R(7) + 0);
        gm_set_u32(R(3) + 20, R(6));
        R(0) = gm_u32(R(7) + 8);
        gm_set_u32(R(3) + 24, R(0));
        R(0) = gm_u8(R(7) + 92);
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(4) + 12);
            cr_cmp_u(ctx, 0, R(0), 0x2u);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(7) + 96);
                R(4) = gm_u32(R(7) + 100);
                R(5) = R(0) & 0x10u;
                CR0(ctx, R(5));
                R(5) = gm_u32(R(7) + 104);
                if (!CR_BIT(ctx, 2)) {
                    R(6) = R(6) | 0x800u;
                    gm_set_u32(R(3) + 20, R(6));
                }
                R(6) = R(4) & 0x10u;
                CR0(ctx, R(6));
                if (!CR_BIT(ctx, 2)) {
                    R(6) = gm_u32(R(3) + 16);
                    R(6) = R(6) | 0x800u;
                    gm_set_u32(R(3) + 16, R(6));
                }
                R(6) = R(5) & 0x10u;
                CR0(ctx, R(6));
                if (!CR_BIT(ctx, 2)) {
                    R(6) = gm_u32(R(3) + 24);
                    R(6) = R(6) | 0x800u;
                    gm_set_u32(R(3) + 24, R(6));
                }
                R(6) = R(0) & 0x400u;
                CR0(ctx, R(6));
                if (!CR_BIT(ctx, 2)) {
                    R(6) = gm_u32(R(3) + 20);
                    R(6) = R(6) | 0x10u;
                    gm_set_u32(R(3) + 20, R(6));
                }
                R(6) = R(4) & 0x400u;
                CR0(ctx, R(6));
                if (!CR_BIT(ctx, 2)) {
                    R(6) = gm_u32(R(3) + 16);
                    R(6) = R(6) | 0x10u;
                    gm_set_u32(R(3) + 16, R(6));
                }
                R(6) = R(5) & 0x400u;
                CR0(ctx, R(6));
                if (!CR_BIT(ctx, 2)) {
                    R(6) = gm_u32(R(3) + 24);
                    R(6) = R(6) | 0x10u;
                    gm_set_u32(R(3) + 24, R(6));
                }
                R(6) = R(0) & 0x1000u;
                CR0(ctx, R(6));
                if (!CR_BIT(ctx, 2)) {
                    R(6) = gm_u32(R(3) + 20);
                    R(6) = R(6) | 0x1000u;
                    gm_set_u32(R(3) + 20, R(6));
                }
                R(6) = R(4) & 0x1000u;
                CR0(ctx, R(6));
                if (!CR_BIT(ctx, 2)) {
                    R(6) = gm_u32(R(3) + 16);
                    R(6) = R(6) | 0x1000u;
                    gm_set_u32(R(3) + 16, R(6));
                }
                R(6) = R(5) & 0x1000u;
                CR0(ctx, R(6));
                if (!CR_BIT(ctx, 2)) {
                    R(6) = gm_u32(R(3) + 24);
                    R(6) = R(6) | 0x1000u;
                    gm_set_u32(R(3) + 24, R(6));
                }
                R(0) = R(0) & 0x800u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(3) + 20);
                    R(0) = R(0) | 0x8000u;
                    gm_set_u32(R(3) + 20, R(0));
                }
                R(0) = R(4) & 0x800u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(3) + 16);
                    R(0) = R(0) | 0x8000u;
                    gm_set_u32(R(3) + 16, R(0));
                }
                R(0) = R(5) & 0x800u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(3) + 24);
                    R(0) = R(0) | 0x8000u;
                    gm_set_u32(R(3) + 24, R(0));
                }
            }
        }
    }
}

/* 0x801734A0 fn_801734A0 (by use) - Controller::clearKpad: no buttons
   called by: hb_init, hb_update_controllers */
static void controller_clear_kpad(GM_CTX) {
    R(0) = 0;
    gm_set_u32(R(3) + 16, R(0));
    gm_set_u32(R(3) + 20, R(0));
    gm_set_u32(R(3) + 24, R(0));
}

/* 0x801734C0 fn_801734C0 (by use) - Controller::setInvalidPos: the pointer far off the screen
   called by: hb_init, hb_update_controllers */
static void controller_set_invalid_pos(GM_CTX) {
    R(5) = 0x802F0000u;
    R(4) = 0x802F0000u;
    LFS(1, F_M10000);
    LFS(0, F_M15000);
    STFS(R(3) + 8, 1);
    STFS(R(3) + 12, 0);
}

/* 0x801734E0 fn_801734E0 (by use) - Controller: RemoteSpk::Connect(chan)
   called by: hb_init_volume, hb_update_controllers */
static void controller_connect_speaker(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 32);
    R(4) = gm_u32(R(4) + 0);
    hle_fn_801741B0(ctx, base);
}

/* 0x801734F0 fn_801734F0 (by use) - Controller: nothing (a channel that went away)
   called by: hb_init, hb_update_controllers */
static void controller_disconnect(GM_CTX) {

}

/* 0x80173500 fn_80173500 (by use) - Controller::setSpeakerVol
   called by: hb_init_volume, hb_update_trig, hb_start_trig */
static void controller_set_volume(GM_CTX) {
    STFS(R(3) + 4, 1);
}

/* 0x80173510 fn_80173510 (by use) - Controller::playSound(id): when the channel has a speaker, now or once it is ready
   called by: hb_connect_sound_alarm, hb_update_trig, hb_start_trig */
static void controller_play_sound(GM_CTX) {
    I2_FN(0x80173510u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 65);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(5) = 0x802F0000u;
        LFS(1, R(3) + 4);
        LFS(0, F_10);
        R(5) = R(4);
        R(3) = gm_u32(R(3) + 32);
        FS(0, F(0) * F(1));
        R(4) = gm_u32(R(31) + 0);
        ctx->f[0].u = fctiw_bits(F(0), 1);
        { uint32_t ea_ = (uint32_t)(R(1) + 8); st64(base, ea_, ctx->f[0].u); }
        R(6) = gm_u32(R(1) + 12);
        R(6) = (uint32_t)(int8_t)R(6);
        BL(0x80173560u, hle_fn_80174240);
        R(3) = gm_u32(R(31) + 0);
        BL(0x80173568u, fn_801E1DD0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(31) + 66);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                BL(0x80173580u, hle_OSGetTime);
                gm_set_u32(R(31) + 52, R(4));
                gm_set_u32(R(31) + 48, R(3));
            }
            R(3) = 1;
            R(0) = 0;
            gm_set_u8(R(31) + 66, R(3));
            gm_set_u8(R(31) + 67, R(0));
        }
    }
}

/* 0x801735B0 fn_801735B0 (by use) - Controller::isPlayingSoundId(id)
   called by: hb_calc */
static void controller_is_playing_id(GM_CTX) {
    I2_FN(0x801735B0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(3) = gm_u32(R(3) + 32);
    R(4) = gm_u32(R(30) + 0);
    BL(0x801735D8u, hle_fn_801742E0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(30) + 32);
        R(5) = R(31);
        R(4) = gm_u32(R(30) + 0);
        BL(0x801735F8u, hle_fn_80174300);
    } else {
        R(3) = 0;
    }
}

/* 0x80173610 fn_80173610 (by use) - Controller: no sound waiting
   called by: hb_init */
static void controller_clear_play(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 66, R(0));
    gm_set_u8(R(3) + 67, R(0));
}

/* 0x80173620 fn_80173620 (by use) - Controller::updateSound: the sound that waits, once the speaker is on
   called by: hb_update_sound */
static void controller_update_sound(GM_CTX) {
    I2_FN(0x80173620u);
    NV_R(27, gm_u32(R(3) + 0));
    NV_R(31, R(3));
    R(3) = gm_u32(R(3) + 32);
    R(4) = R(27);
    BL(0x80173648u, hle_fn_801742E0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(31) + 66);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            NV_R(28, 0);
            gm_set_u8(R(31) + 67, R(28));
            BL(0x801736DCu, hle_OSGetTime);
            NV_R(29, 0x80000000u);
            NV_R(30, 0x10620000u);
            R(0) = gm_u32(OS_BUS_CLOCK);
            R(3) = 0x70000u;
            R(7) = gm_u32(R(31) + 52);
            R(6) = R(30) + 19923;
            R(5) = rotl32(R(0), 30) & 0x3FFFFFFFu;
            R(0) = R(3) + 21248;
            R(3) = ((uint64_t)R(6) * R(5)) >> 32;
            R(4) = R(4) - R(7);
            R(3) = rotl32(R(3), 26) & 0x3FFFFFFu;
            R(3) = divwu(R(4), R(3));
            cr_cmp_u(ctx, 0, R(3), R(0));
            if (!CR_BIT(ctx, 0)) {
                NV_R(27, gm_u32(R(31) + 0));
                gm_set_u8(R(31) + 66, R(28));
                R(3) = R(27);
                gm_set_u8(R(31) + 67, R(28));
                BL(0x80173728u, fn_801E1DD0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(27);
                    R(4) = 2;
                    R(5) = 0;
                    BL(0x80173740u, fn_801E1E20);
                    R(0) = (int32_t)R(27) * 48;
                    R(4) = R(27);
                    R(3) = HBM_SPK_ALARMS2;
                    NV_R(27, R(3) + R(0));
                    R(3) = R(27);
                    BL(0x8017375Cu, hle_fn_801ABA70);
                    R(3) = R(27);
                    BL(0x80173764u, hle_fn_801AB640);
                    R(0) = gm_u32(OS_BUS_CLOCK);
                    R(4) = R(30) + 19923;
                    R(3) = R(27);
                    R(0) = rotl32(R(0), 30) & 0x3FFFFFFFu;
                    R(7) = FN_801730C0;
                    R(0) = ((uint64_t)R(4) * R(0)) >> 32;
                    R(5) = 0;
                    R(0) = rotl32(R(0), 26) & 0x3FFFFFFu;
                    R(6) = (int32_t)R(0) * 1000;
                    BL(0x80173790u, OSSetAlarm_801AB540);
                    R(0) = 1;
                    gm_set_u8(R(31) + 65, R(0));
                }
                R(11) = R(1) + 32;
                return;
            }
        }
        R(0) = gm_u8(R(31) + 65);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(27);
            BL(0x801737B0u, WPADGetRadioSensitivity_801DFB40);
            R(0) = R(3) & 0xFFu;
            cr_cmp_u(ctx, 0, R(0), 0x55u);
            if (!CR_BIT(ctx, 1)) {
                NV_R(27, gm_u32(R(31) + 0));
                R(3) = R(27);
                BL(0x801737C8u, fn_801E1DD0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(27);
                    R(4) = 2;
                    R(5) = 0;
                    BL(0x801737E0u, fn_801E1E20);
                    R(0) = (int32_t)R(27) * 48;
                    R(4) = R(27);
                    R(3) = HBM_SPK_ALARMS2;
                    NV_R(27, R(3) + R(0));
                    R(3) = R(27);
                    BL(0x801737FCu, hle_fn_801ABA70);
                    R(3) = R(27);
                    BL(0x80173804u, hle_fn_801AB640);
                    R(4) = 0x80000000u;
                    R(0) = gm_u32(OS_BUS_CLOCK);
                    R(3) = 0x10620000u;
                    R(4) = R(3) + 19923;
                    R(7) = FN_801730C0;
                    R(0) = rotl32(R(0), 30) & 0x3FFFFFFFu;
                    R(3) = R(27);
                    R(0) = ((uint64_t)R(4) * R(0)) >> 32;
                    R(5) = 0;
                    R(0) = rotl32(R(0), 26) & 0x3FFFFFFu;
                    R(6) = (int32_t)R(0) * 1000;
                    BL(0x80173838u, OSSetAlarm_801AB540);
                    R(0) = 1;
                    gm_set_u8(R(31) + 65, R(0));
                }
            }
        }
    } else {
        R(0) = gm_u8(R(31) + 66);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(31) + 67);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                BL(0x80173684u, hle_OSGetTime);
                R(5) = 0x80000000u;
                R(3) = 0x10620000u;
                R(0) = gm_u32(OS_BUS_CLOCK);
                R(3) = R(3) + 19923;
                R(5) = gm_u32(R(31) + 60);
                R(0) = rotl32(R(0), 30) & 0x3FFFFFFFu;
                R(0) = ((uint64_t)R(3) * R(0)) >> 32;
                R(3) = R(4) - R(5);
                R(0) = rotl32(R(0), 26) & 0x3FFFFFFu;
                R(0) = divwu(R(3), R(0));
                cr_cmp_u(ctx, 0, R(0), 0x3E8u);
                if (!CR_BIT(ctx, 0)) {
                    R(0) = 0;
                    gm_set_u8(R(31) + 66, R(0));
                    gm_set_u8(R(31) + 67, R(0));
                }
            } else {
                BL(0x8017366Cu, hle_OSGetTime);
                R(0) = 1;
                gm_set_u32(R(31) + 60, R(4));
                gm_set_u32(R(31) + 56, R(3));
                gm_set_u8(R(31) + 67, R(0));
            }
        }
    }
    R(11) = R(1) + 32;
}

/* 0x80173860 fn_80173860 (by use) - Controller::isPlayReady
   called by: hb_calc, hb_connect_sound_alarm */
static void controller_is_play_ready(GM_CTX) {
    R(4) = R(3);
    R(3) = gm_u32(R(3) + 32);
    R(4) = gm_u32(R(4) + 0);
    hle_fn_80174330(ctx, base);
}

/* 0x80173870 fn_80173870 (by use) - Controller::getController: this
   called by: hb_update_controllers, hb_update_trig */
static void controller_get(GM_CTX) {

}

/* 0x80173880 fn_80173880 (by use) - Controller::startMotor: when the rumble is on
   called by: hb_update_controllers, hb_start_point, hb_start_trig */
static void controller_start_motor(GM_CTX) {
    I2_FN(0x80173880u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 0);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 4);
    if (CR_BIT(ctx, 0)) {
        R(0) = gm_u8(R(3) + 68);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(3) + 32);
            BL(0x801738B4u, hle_fn_801742E0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = 1;
                gm_set_u8(R(31) + 28, R(0));
                R(3) = gm_u32(R(31) + 0);
                R(4) = 1;
                BL(0x801738D0u, WPADControlMotor_801E14E0);
            }
        }
    }
}

/* 0x801738F0 fn_801738F0 (by use) - Controller::stopMotor
   called by: hb_calc, hb_stop_motor_alarm, hb_start_trig, hb_start_black_out */
static void controller_stop_motor(GM_CTX) {
    R(4) = gm_u32(R(3) + 0);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 4);
    if (CR_BIT(ctx, 0)) {
        R(0) = gm_u8(R(3) + 28);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = 0;
            gm_set_u8(R(3) + 28, R(0));
            R(3) = R(4);
            R(4) = 0;
            WPADControlMotor_801E14E0(ctx, base);
        }
    }
}

/* 0x80173920 fn_80173920 (by use) - Controller::getInfoAsync(info): the battery, by WPADGetInfoAsync
   called by: hb_init_battery, hb_update_controllers */
static void controller_get_info_async(GM_CTX) {
    I2_FN(0x80173920u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    if (CR_BIT(ctx, 0)) {
        R(3) = gm_u32(R(3) + 32);
        R(4) = R(0);
        BL(0x8017395Cu, hle_fn_801742E0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(30) + 28);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(30) + 0);
                R(4) = R(31);
                R(5) = FN_801739B0;
                BL(0x8017398Cu, fn_801E12C0);
                return;
            }
        }
        R(3) = 0 - 2;
    } else {
        R(3) = 0 - 2;
    }
}

/* 0x801739B0 fn_801739B0 (by use) - its callback: the channel's answer is in
   called by: controller_get_info_async */
static void controller_info_cb(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 4);
        if (CR_BIT(ctx, 0)) {
            R(0) = 1;
            R(4) = HBM_SPK_FLAGS;
            gm_set_u8(R(4) + R(3), R(0));
        }
    }
}

/* 0x801739E0 fn_801739E0 (by use) - Controller: the answer is in
   called by: hb_update_controllers */
static void controller_info_done(GM_CTX) {
    R(0) = gm_u32(R(3) + 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
    if (CR_BIT(ctx, 0)) {
        R(3) = HBM_SPK_FLAGS;
        R(3) = gm_u8(R(3) + R(0));
    } else {
        R(3) = 0;
    }
}

/* 0x80173A10 fn_80173A10 (by use) - Controller: forgets the answer
   called by: hb_init, hb_set_battery */
static void controller_clear_info(GM_CTX) {
    R(4) = gm_u32(R(3) + 0);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 4);
    if (CR_BIT(ctx, 0)) {
        R(0) = 0;
        R(3) = HBM_SPK_FLAGS;
        gm_set_u8(R(3) + R(4), R(0));
    }
}


/* ================================================================== RemoteSpk: the Remotes' speakers */

/* 0x80173A30 fn_80173A30 (by use) - RemoteSpk's periodic alarm: 40 samples of each channel's sound encoded (WENC) and sent (WPADSendStreamData)
   called by: speaker_start */
static void speaker_update(GM_CTX) {
    I2_FN(0x80173A30u);
    R(3) = 0x80370000u;
    NV_R(29, gm_u32(HBM_REMOTESPK));
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if (!CR_BIT(ctx, 2)) {
        NV_R(28, 0);
        NV_R(31, 0);
        NV_R(30, 0x66660000u);
        NV_R(26, 0 - 1);
        for (;;) {
            R(0) = gm_u32(R(29) + 80);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(28);
                BL(0x80173A78u, fn_801E1DD0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    BL(0x80173A84u, OSDisableInterrupts_801B1140);
                    NV_R(27, R(3));
                    R(3) = R(28);
                    BL(0x80173A90u, WPADCanSendStreamData_801E35F0);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(3) = gm_u8(R(29) + 94);
                        R(0) = R(3) + 1;
                        gm_set_u8(R(29) + 94, R(0));
                        R(0) = R(0) & 0xFFu;
                        R(0) = (uint32_t)(int8_t)R(0);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 60);
                        if (CR_BIT(ctx, 1)) gm_set_u32(R(29) + 80, R(31));
                    } else {
                        R(0) = gm_u32(R(29) + 84);
                        R(7) = R(1) + 32;
                        R(8) = gm_u8(R(29) + 93);
                        R(5) = 40;
                        R(9) = rotl32(R(0), 31) & 0x7FFFFFFFu;
                        R(6) = gm_u32(R(29) + 80);
                        cr_cmp_u(ctx, 0, R(9), 0x28u);
                        R(8) = (uint32_t)(int8_t)R(8);
                        if (!CR_BIT(ctx, 1)) R(5) = R(9);
                        cr_cmp_u(ctx, 0, R(5), 0x0u);
                        R(4) = R(30) + 26215;
                        if (CR_BIT(ctx, 1)) {
                            R(0) = rotl32(R(5), 30) & 0x3FFFFFFFu;
                            CR0(ctx, R(0));
                            ctx->ctr = R(0);
                            int go1 = 0;
                            if (CR_BIT(ctx, 2)) {
                                go1 = 1;
                            } else {
                                for (;;) {
                                    R(0) = (uint32_t)(int16_t)gm_u16(R(6) + 0);
                                    R(0) = (int32_t)R(0) * (int32_t)R(8);
                                    R(0) = ((int64_t)(int32_t)R(4) * (int32_t)R(0)) >> 32;
                                    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3u) != 0; R(0) = (uint32_t)(v_ >> 2); }
                                    R(3) = rotl32(R(0), 1) & 0x1u;
                                    R(0) = R(0) + R(3);
                                    gm_set_u16(R(7) + 0, R(0));
                                    R(0) = (uint32_t)(int16_t)gm_u16(R(6) + 2);
                                    R(0) = (int32_t)R(0) * (int32_t)R(8);
                                    R(0) = ((int64_t)(int32_t)R(4) * (int32_t)R(0)) >> 32;
                                    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3u) != 0; R(0) = (uint32_t)(v_ >> 2); }
                                    R(3) = rotl32(R(0), 1) & 0x1u;
                                    R(0) = R(0) + R(3);
                                    gm_set_u16(R(7) + 2, R(0));
                                    R(0) = (uint32_t)(int16_t)gm_u16(R(6) + 4);
                                    R(0) = (int32_t)R(0) * (int32_t)R(8);
                                    R(0) = ((int64_t)(int32_t)R(4) * (int32_t)R(0)) >> 32;
                                    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3u) != 0; R(0) = (uint32_t)(v_ >> 2); }
                                    R(3) = rotl32(R(0), 1) & 0x1u;
                                    R(0) = R(0) + R(3);
                                    gm_set_u16(R(7) + 4, R(0));
                                    R(0) = (uint32_t)(int16_t)gm_u16(R(6) + 6);
                                    R(6) = R(6) + 8;
                                    R(0) = (int32_t)R(0) * (int32_t)R(8);
                                    R(0) = ((int64_t)(int32_t)R(4) * (int32_t)R(0)) >> 32;
                                    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3u) != 0; R(0) = (uint32_t)(v_ >> 2); }
                                    R(3) = rotl32(R(0), 1) & 0x1u;
                                    R(0) = R(0) + R(3);
                                    gm_set_u16(R(7) + 6, R(0));
                                    R(7) = R(7) + 8;
                                    ctx->ctr--;
                                    if (ctx->ctr == 0) break;
                                    GM_LOOP();
                                }
                                R(5) = R(5) & 0x3u;
                                CR0(ctx, R(5));
                                if (!CR_BIT(ctx, 2)) go1 = 1;
                            }
                            if (go1) {
                                ctx->ctr = R(5);
                                for (;;) {
                                    R(0) = (uint32_t)(int16_t)gm_u16(R(6) + 0);
                                    R(6) = R(6) + 2;
                                    R(0) = (int32_t)R(0) * (int32_t)R(8);
                                    R(0) = ((int64_t)(int32_t)R(4) * (int32_t)R(0)) >> 32;
                                    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x3u) != 0; R(0) = (uint32_t)(v_ >> 2); }
                                    R(3) = rotl32(R(0), 1) & 0x1u;
                                    R(0) = R(0) + R(3);
                                    gm_set_u16(R(7) + 0, R(0));
                                    R(7) = R(7) + 2;
                                    ctx->ctr--;
                                    if (ctx->ctr == 0) break;
                                    GM_LOOP();
                                }
                            }
                        }
                        cr_cmp_u(ctx, 0, R(9), 0x28u);
                        if (!CR_BIT(ctx, 1)) {
                            { uint32_t a_ = R(9); R(3) = 0x28u - a_; ctx->xer_ca = 0x28u >= a_; }
                            cr_cmp_u(ctx, 0, R(3), 0x0u);
                            if (CR_BIT(ctx, 1)) {
                                R(0) = rotl32(R(3), 29) & 0x1FFFFFFFu;
                                CR0(ctx, R(0));
                                ctx->ctr = R(0);
                                int go2 = 0;
                                if (CR_BIT(ctx, 2)) {
                                    go2 = 1;
                                } else {
                                    for (;;) {
                                        gm_set_u16(R(7) + 0, R(31));
                                        gm_set_u16(R(7) + 2, R(31));
                                        gm_set_u16(R(7) + 4, R(31));
                                        gm_set_u16(R(7) + 6, R(31));
                                        gm_set_u16(R(7) + 8, R(31));
                                        gm_set_u16(R(7) + 10, R(31));
                                        gm_set_u16(R(7) + 12, R(31));
                                        gm_set_u16(R(7) + 14, R(31));
                                        R(7) = R(7) + 16;
                                        ctx->ctr--;
                                        if (ctx->ctr == 0) break;
                                        GM_LOOP();
                                    }
                                    R(3) = R(3) & 0x7u;
                                    CR0(ctx, R(3));
                                    if (!CR_BIT(ctx, 2)) go2 = 1;
                                }
                                if (go2) {
                                    ctx->ctr = R(3);
                                    R(0) = R(0) | 0x0u;
                                    for (;;) {
                                        gm_set_u16(R(7) + 0, R(31));
                                        R(7) = R(7) + 2;
                                        ctx->ctr--;
                                        if (ctx->ctr == 0) break;
                                        GM_LOOP();
                                    }
                                }
                            }
                        }
                        R(0) = gm_u8(R(29) + 92);
                        R(3) = R(29) + 48;
                        R(5) = R(1) + 32;
                        R(7) = R(1) + 8;
                        R(0) = cntlzw(R(0));
                        R(6) = 40;
                        R(4) = rotl32(R(0), 27) & 0x7FFFFFFu;
                        BL(0x80173C0Cu, WENCGetEncodeData_80227EF0);
                        R(3) = R(28);
                        R(4) = R(1) + 8;
                        R(5) = 20;
                        BL(0x80173C1Cu, fn_801E3680);
                        gm_set_u8(R(29) + 92, R(31));
                        gm_set_u8(R(29) + 94, R(31));
                        R(3) = gm_u32(R(29) + 80);
                        R(0) = R(3) + 80;
                        gm_set_u32(R(29) + 80, R(0));
                        R(3) = gm_u32(R(29) + 84);
                        { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFB0u; ctx->xer_ca = R(0) < a_; }
                        CR0(ctx, R(0));
                        gm_set_u32(R(29) + 84, R(0));
                        if (!CR_BIT(ctx, 1)) {
                            gm_set_u32(R(29) + 88, R(26));
                            gm_set_u32(R(29) + 80, R(31));
                        }
                    }
                    R(3) = R(27);
                    BL(0x80173C74u, hle_OSRestoreInterrupts);
                }
            }
            NV_R(28, R(28) + 1);
            NV_R(29, R(29) + 104);
            cr_cmp_s(ctx, 0, (int32_t)R(28), 4);
            if (!CR_BIT(ctx, 0)) {
                R(11) = R(1) + 144;
                return;
            }
            GM_LOOP();
        }
    }
    R(11) = R(1) + 144;
}

/* 0x80173CA0 fn_80173CA0 (by use) - RemoteSpk: the four channels' sounds cleared
   called by: hb_calc */
static void speaker_clear(GM_CTX) {
    R(4) = 0;
    R(0) = 0xFFFFFFFFu;
    gm_set_u32(R(3) + 80, R(4));
    gm_set_u32(R(3) + 88, R(0));
    gm_set_u32(R(3) + 184, R(4));
    gm_set_u32(R(3) + 192, R(0));
    gm_set_u32(R(3) + 288, R(4));
    gm_set_u32(R(3) + 296, R(0));
    gm_set_u32(R(3) + 392, R(4));
    gm_set_u32(R(3) + 400, R(0));
}

/* 0x80173CD0 fn_80173CD0 (by use) - RemoteSpk's constructor(the speaker archive)
   called by: hb_create */
static void speaker_ctor(GM_CTX) {
    I2_FN(0x80173CD0u);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    R(5) = VT_REMOTESPK;
    gm_set_u32(R(3) + 496, R(5));
    R(5) = 0x80370000u;
    NV_R(26, R(3));
    gm_set_u32(HBM_REMOTESPK, R(3));
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u8(R(3) + 492, R(0));
    } else {
        R(3) = R(4);
        R(4) = R(26) + 464;
        BL(0x80173D10u, ARCInitHandle_8019F660);
        R(0) = (uint32_t)-(int32_t)R(3);
        R(0) = R(0) |R(3);
        R(0) = rotl32(R(0), 1) & 0x1u;
        gm_set_u8(R(26) + 492, R(0));
    }
    R(3) = R(26) + 416;
    BL(0x80173D34u, hle_OSCreateAlarm);
    NV_R(28, R(26));
    NV_R(27, 0);
    NV_R(29, 0);
    NV_R(30, 0 - 1);
    NV_R(31, 1);
    for (;;) {
        R(3) = R(28);
        BL(0x80173D50u, hle_OSCreateAlarm);
        gm_set_u32(R(28) + 80, R(29));
        NV_R(27, R(27) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(27), 4);
        gm_set_u32(R(28) + 88, R(30));
        gm_set_u8(R(28) + 92, R(31));
        gm_set_u8(R(28) + 98, R(31));
        NV_R(28, R(28) + 104);
        if (!CR_BIT(ctx, 0)) {
            R(11) = R(1) + 32;
            R(3) = R(26);
            return;
        }
        GM_LOOP();
    }
}

/* 0x80173D90 fn_80173D90 (by use) - RemoteSpk's destructor
   called by: the table at 80329F40 */
static void speaker_dtor(GM_CTX) {
    I2_FN(0x80173D90u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0x80370000u;
        R(5) = VT_REMOTESPK;
        gm_set_u32(R(3) + 496, R(5));
        R(0) = 0;
        gm_set_u32(HBM_REMOTESPK, R(0));
        gm_set_u8(R(3) + 492, R(0));
        R(3) = R(3) + 416;
        BL(0x80173DE0u, hle_fn_801AB640);
        NV_R(31, R(28));
        NV_R(30, 0);
        for (;;) {
            R(3) = R(31);
            BL(0x80173DF0u, hle_fn_801AB640);
            NV_R(30, R(30) + 1);
            NV_R(31, R(31) + 104);
            cr_cmp_s(ctx, 0, (int32_t)R(30), 4);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(28);
            BL(0x80173E10u, hle___dl__FPv);
        }
    }
    R(3) = R(28);
}

/* 0x80173E40 fn_80173E40 (by use) - RemoteSpk::Start: the periodic alarm
   called by: hb_init */
static void speaker_start(GM_CTX) {
    I2_FN(0x80173E40u);
    R(0) = gm_u8(R(3) + 492);
    NV_R(31, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + 416;
        BL(0x80173E6Cu, hle_OSCreateAlarm);
        BL(0x80173E70u, hle_OSGetTime);
        R(6) = 0x80000000u;
        R(5) = 0x431C0000u;
        R(0) = gm_u32(OS_BUS_CLOCK);
        R(6) = 0x10620000u;
        R(10) = R(6) + 19923;
        R(0) = rotl32(R(0), 30) & 0x3FFFFFFFu;
        R(5) = R(5) - 8573;
        R(8) = ((uint64_t)R(5) * R(0)) >> 32;
        R(7) = 0x660000u;
        R(6) = R(4);
        R(0) = R(7) - 18005;
        R(5) = R(3);
        R(3) = R(31) + 416;
        R(4) = rotl32(R(8), 17) & 0x1FFFFu;
        R(9) = FN_80173A30;
        R(0) = (int32_t)R(4) * (int32_t)R(0);
        R(7) = 0;
        R(0) = ((uint64_t)R(10) * R(0)) >> 32;
        R(8) = rotl32(R(0), 23) & 0x7FFFFFu;
        BL(0x80173EC4u, OSSetPeriodicAlarm_801AB5B0);
        NV_R(27, 0);
        NV_R(28, 0);
        NV_R(29, 0 - 1);
        NV_R(30, 1);
        for (;;) {
            R(3) = R(31);
            BL(0x80173EDCu, hle_OSCreateAlarm);
            gm_set_u32(R(31) + 80, R(28));
            NV_R(27, R(27) + 1);
            cr_cmp_s(ctx, 0, (int32_t)R(27), 4);
            gm_set_u32(R(31) + 88, R(29));
            gm_set_u8(R(31) + 92, R(30));
            gm_set_u8(R(31) + 98, R(30));
            NV_R(31, R(31) + 104);
            if (!CR_BIT(ctx, 0)) {
                R(11) = R(1) + 32;
                return;
            }
            GM_LOOP();
        }
    }
    R(11) = R(1) + 32;
}

/* 0x80173F20 fn_80173F20 (by use) - RemoteSpk::Stop
   called by: hb_calc */
static void speaker_stop(GM_CTX) {
    I2_FN(0x80173F20u);
    NV_R(30, R(3));
    R(3) = R(3) + 416;
    BL(0x80173F40u, hle_fn_801AB640);
    NV_R(31, 0);
    for (;;) {
        R(3) = R(30);
        BL(0x80173F4Cu, hle_fn_801AB640);
        NV_R(31, R(31) + 1);
        NV_R(30, R(30) + 104);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 4);
        if (!CR_BIT(ctx, 0)) return;
        GM_LOOP();
    }
}

/* 0x80173F80 fn_80173F80 (by use) - an alarm: the speaker's "on" command again
   called by: speaker_on_cb */
static void speaker_on_alarm(GM_CTX) {
    I2_FN(0x80173F80u);
    BL(0x80173F90u, hle_fn_801ABA80);
    R(4) = 1;
    R(5) = FN_80173FB0;
    BL(0x80173FA0u, fn_801E1E20);
}

/* 0x80173FB0 fn_80173FB0 (by use) - the "on" command's callback: tried again on an error, else "play" after a delay
   called by: speaker_on_alarm, speaker_connect */
static void speaker_on_cb(GM_CTX) {
    I2_FN(0x80173FB0u);
    R(5) = 0x80370000u;
    R(6) = gm_u32(HBM_REMOTESPK);
    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = (int32_t)R(3) * 104;
            R(7) = 1;
            R(5) = FN_801740C0;
            R(6) = R(6) + R(0);
            R(4) = 4;
            gm_set_u8(R(6) + 92, R(7));
            BL(0x8017400Cu, fn_801E1E20);
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(4), -3);
            if (CR_BIT(ctx, 2)) {
                R(0) = (int32_t)R(3) * 104;
                R(4) = 0;
                R(3) = R(6) + R(0);
                gm_set_u8(R(3) + 98, R(4));
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(4), -2);
                if (CR_BIT(ctx, 2)) {
                    R(0) = (int32_t)R(3) * 104;
                    R(4) = R(3);
                    NV_R(31, R(6) + R(0));
                    R(3) = R(31);
                    BL(0x80174038u, hle_fn_801ABA70);
                    R(3) = R(31);
                    BL(0x80174040u, hle_fn_801AB640);
                    R(4) = 0x80000000u;
                    R(0) = gm_u32(OS_BUS_CLOCK);
                    R(3) = 0x10620000u;
                    R(4) = R(3) + 19923;
                    R(7) = FN_80173F80;
                    R(0) = rotl32(R(0), 30) & 0x3FFFFFFFu;
                    R(3) = R(31);
                    R(0) = ((uint64_t)R(4) * R(0)) >> 32;
                    R(5) = 0;
                    R(0) = rotl32(R(0), 26) & 0x3FFFFFFu;
                    R(6) = (int32_t)R(0) * 50;
                    BL(0x80174074u, OSSetAlarm_801AB540);
                }
            }
        }
    }
}

/* 0x80174090 fn_80174090 (by use) - an alarm: the speaker's "play" command
   called by: speaker_play_cb */
static void speaker_play_alarm(GM_CTX) {
    I2_FN(0x80174090u);
    BL(0x801740A0u, hle_fn_801ABA80);
    R(4) = 4;
    R(5) = FN_801740C0;
    BL(0x801740B0u, fn_801E1E20);
}

/* 0x801740C0 fn_801740C0 (by use) - the "play" command's callback: the channel is ready, or once more
   called by: speaker_on_cb, speaker_play_alarm */
static void speaker_play_cb(GM_CTX) {
    I2_FN(0x801740C0u);
    R(5) = 0x80370000u;
    R(5) = gm_u32(HBM_REMOTESPK);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = (int32_t)R(3) * 104;
            R(4) = 1;
            R(3) = R(5) + R(0);
            gm_set_u8(R(3) + 98, R(4));
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(4), -3);
            if (CR_BIT(ctx, 2)) {
                R(0) = (int32_t)R(3) * 104;
                R(4) = 0;
                R(3) = R(5) + R(0);
                gm_set_u8(R(3) + 98, R(4));
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(4), -1);
                if (CR_BIT(ctx, 2)) {
                    R(0) = (int32_t)R(3) * 104;
                    R(4) = 0;
                    R(3) = R(5) + R(0);
                    gm_set_u8(R(3) + 98, R(4));
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(4), -2);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = (int32_t)R(3) * 104;
                        R(4) = R(3);
                        NV_R(31, R(5) + R(0));
                        R(3) = R(31);
                        BL(0x80174154u, hle_fn_801ABA70);
                        R(3) = R(31);
                        BL(0x8017415Cu, hle_fn_801AB640);
                        R(4) = 0x80000000u;
                        R(0) = gm_u32(OS_BUS_CLOCK);
                        R(3) = 0x10620000u;
                        R(4) = R(3) + 19923;
                        R(7) = FN_80174090;
                        R(0) = rotl32(R(0), 30) & 0x3FFFFFFFu;
                        R(3) = R(31);
                        R(0) = ((uint64_t)R(4) * R(0)) >> 32;
                        R(5) = 0;
                        R(0) = rotl32(R(0), 26) & 0x3FFFFFFu;
                        R(6) = (int32_t)R(0) * 50;
                        BL(0x80174190u, OSSetAlarm_801AB540);
                    }
                }
            }
        }
    }
}

/* 0x801741B0 fn_801741B0 (by use) - RemoteSpk::Connect(chan)
   called by: controller_connect_speaker */
static void speaker_connect(GM_CTX) {
    I2_FN(0x801741B0u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 492);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(31);
        R(5) = FN_80173FB0;
        R(4) = 1;
        BL(0x801741ECu, fn_801E1E20);
        R(4) = (int32_t)R(31) * 104;
        R(3) = 0;
        R(0) = 1;
        R(4) = R(30) + R(4);
        gm_set_u32(R(4) + 48, R(3));
        gm_set_u32(R(4) + 52, R(3));
        gm_set_u32(R(4) + 56, R(3));
        gm_set_u32(R(4) + 60, R(3));
        gm_set_u32(R(4) + 64, R(3));
        gm_set_u32(R(4) + 68, R(3));
        gm_set_u32(R(4) + 72, R(3));
        gm_set_u32(R(4) + 76, R(3));
        gm_set_u8(R(4) + 92, R(0));
        gm_set_u8(R(4) + 98, R(3));
    }
}

/* 0x80174240 fn_80174240 (by use) - RemoteSpk::Play(chan, id, volume)
   called by: controller_play_sound */
static void speaker_play(GM_CTX) {
    I2_FN(0x80174240u);
    R(0) = gm_u8(R(3) + 492);
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(28, R(5));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(29, R(6));
    if (!CR_BIT(ctx, 2)) {
        R(4) = R(28);
        R(5) = R(1) + 8;
        R(3) = R(3) + 464;
        BL(0x80174280u, ARCFastOpen_8019F9B0);
        R(3) = R(1) + 8;
        BL(0x80174288u, ARCGetStartAddrInMem_8019FE50);
        NV_R(30, R(3));
        R(3) = R(1) + 8;
        BL(0x80174294u, ARCGetLength_8019FE80);
        NV_R(31, R(3));
        R(3) = R(1) + 8;
        BL(0x801742A0u, ARCClose_8019FE90);
        R(3) = (int32_t)R(27) * 104;
        R(0) = 0;
        R(3) = R(26) + R(3);
        gm_set_u8(R(3) + 94, R(0));
        gm_set_u32(R(3) + 88, R(28));
        gm_set_u32(R(3) + 84, R(31));
        gm_set_u8(R(3) + 93, R(29));
        gm_set_u32(R(3) + 80, R(30));
    }
    R(11) = R(1) + 48;
}

/* 0x801742E0 fn_801742E0 (by use) - RemoteSpk::isPlaying(chan)
   called by: controller_is_playing_id, controller_update_sound, controller_start_motor, controller_get_info_async */
static void speaker_is_playing(GM_CTX) {
    R(0) = (int32_t)R(4) * 104;
    R(3) = R(3) + R(0);
    R(3) = gm_u32(R(3) + 80);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}

/* 0x80174300 fn_80174300 (by use) - RemoteSpk::isPlayingId(chan, id)
   called by: controller_is_playing_id */
static void speaker_is_playing_id(GM_CTX) {
    R(0) = (int32_t)R(4) * 104;
    R(3) = R(3) + R(0);
    R(0) = gm_u32(R(3) + 80);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 88);
        cr_cmp_s(ctx, 0, (int32_t)R(5), (int32_t)R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = 1;
            return;
        }
    }
    R(3) = 0;
}

/* 0x80174330 fn_80174330 (by use) - RemoteSpk::isPlayReady(chan)
   called by: controller_is_play_ready */
static void speaker_is_play_ready(GM_CTX) {
    R(0) = (int32_t)R(4) * 104;
    R(3) = R(3) + R(0);
    R(3) = gm_u8(R(3) + 98);
    R(0) = (uint32_t)-(int32_t)R(3);
    R(0) = R(0) |R(3);
    R(3) = rotl32(R(0), 1) & 0x1u;
}


/* ================================================================== the menu's sounds */

/* 0x80174350 fn_80174350 (by use) - HBM sound: a free sequencer, or the one to take over
   called by: sound_play */
static void sound_get_sequencer(GM_CTX) {
    I2_FN(0x80174350u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 4);
    int go1 = 0;
    if (CR_BIT(ctx, 2)) {
        go1 = 1;
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 23);
        if (CR_BIT(ctx, 2)) {
            go1 = 1;
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 25);
            if (!CR_BIT(ctx, 2)) {
                R(4) = 0x80370000u;
                R(0) = 4;
                R(5) = gm_u32(HBM_SOUND_WORK);
            } else {
                go1 = 1;
            }
        }
    }
    if (go1) {
        R(4) = 0x80370000u;
        R(0) = 3;
        R(4) = gm_u32(HBM_SOUND_WORK);
        R(5) = R(4) + 0x10000u;
        R(5) = R(5) - 18256;
    }
    R(4) = R(5);
    NV_R(31, 0);
    R(6) = 0;
    ctx->ctr = R(0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 1)) {
        for (;;) {
            R(0) = gm_u8(R(4) + 11804);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(4) = (int32_t)R(6) * 11820;
                R(0) = 1;
                NV_R(31, R(5) + R(4));
                gm_set_u8(R(31) + 11804, R(0));
                break;
            }
            R(4) = R(4) + 11820;
            R(6) = R(6) + 1;
            ctx->ctr--;
            if (ctx->ctr == 0) break;
            GM_LOOP();
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    if (CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 4);
        int go2 = 0;
        if (CR_BIT(ctx, 2)) {
            go2 = 1;
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 23);
            if (CR_BIT(ctx, 2)) {
                go2 = 1;
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(3), 25);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = 0x80370000u;
                    R(4) = gm_u32(HBM_SOUND_WORK);
                    R(3) = R(4) + 0x10000u;
                    R(3) = R(3) + 17204;
                } else {
                    go2 = 1;
                }
            }
        }
        if (go2) {
            R(3) = 0x80370000u;
            R(4) = gm_u32(HBM_SOUND_WORK);
            R(3) = R(4) + 0x10000u;
            R(3) = R(3) + 17212;
        }
        NV_R(31, gm_u32(R(3) + 0));
        R(0) = gm_u32(R(31) + 11816);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
        if (CR_BIT(ctx, 2)) {
            NV_R(30, R(4) + 0x10000u);
            NV_R(30, R(30) + 17212);
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 23);
            if (CR_BIT(ctx, 2)) {
                NV_R(30, R(4) + 0x10000u);
                NV_R(30, R(30) + 17212);
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(0), 25);
                if (!CR_BIT(ctx, 2)) {
                    NV_R(30, R(4) + 0x10000u);
                    NV_R(30, R(30) + 17204);
                } else {
                    NV_R(30, R(4) + 0x10000u);
                    NV_R(30, R(30) + 17212);
                }
            }
        }
        R(3) = R(31);
        R(4) = 0;
        BL(0x80174468u, fn_80194760);
        R(3) = R(31);
        BL(0x80174470u, fn_801946C0);
        R(0) = 0;
        gm_set_u8(R(31) + 11804, R(0));
        R(3) = gm_u32(R(31) + 11812);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + 11808);
            gm_set_u32(R(3) + 11808, R(0));
        } else {
            R(0) = gm_u32(R(31) + 11808);
            gm_set_u32(R(30) + 0, R(0));
        }
        R(3) = gm_u32(R(31) + 11808);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + 11812);
            gm_set_u32(R(3) + 11812, R(0));
        } else {
            R(0) = gm_u32(R(31) + 11812);
            gm_set_u32(R(30) + 4, R(0));
        }
        R(3) = 0;
        gm_set_u32(R(31) + 11808, R(3));
        R(0) = 1;
        gm_set_u32(R(31) + 11812, R(3));
        gm_set_u8(R(31) + 11804, R(0));
    }
    R(3) = R(31);
}

/* 0x801744F0 fn_801744F0 (by use) - HBM sound: the audio frame callback - wakes the sound's thread
   called by: sound_create */
static void sound_ai_callback(GM_CTX) {
    I2_FN(0x801744F0u);
    NV_R(31, 0x80370000u);
    R(3) = gm_u32(HBM_SOUND_WORK);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(3) + 0x10000u;
        R(4) = 1;
        R(5) = 0;
        R(3) = R(3) + 18048;
        BL(0x80174524u, OSSendMessage_801B23F0);
        R(3) = gm_u32(HBM_SOUND_WORK);
        R(3) = R(3) + 0x10000u;
        R(12) = gm_u32(R(3) + 17224);
        cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
        if (!CR_BIT(ctx, 2)) {
            ctx->ctr = R(12);
            { ctx->lr = 0x80174540u; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x80174560 fn_80174560 (by use) - HBM sound: the thread - runs the sequencers and the synthesizer, frees what has ended
   called by: sound_create */
static void sound_thread(GM_CTX) {
    I2_FN(0x80174560u);
    NV_R(31, 0);
    gm_set_u32(R(1) + 8, R(31));
    NV_R(30, 0x80370000u);
    for (;;) {
        R(3) = gm_u32(HBM_SOUND_WORK);
        R(4) = R(1) + 8;
        R(5) = 1;
        R(3) = R(3) + 0x10000u;
        R(3) = R(3) + 18048;
        BL(0x80174598u, OSReceiveMessage_801B24C0);
        R(0) = gm_u32(R(1) + 8);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_u(ctx, 0, R(0), 0x8u);
            if (CR_BIT(ctx, 2)) {
                R(11) = R(1) + 48;
                R(3) = 0;
                return;
            }
            GM_LOOP();
        } else {
            BL(0x801745A8u, fn_801944A0);
            BL(0x801745ACu, fn_80192A70);
            BL(0x801745B0u, fn_80191D20);
            R(3) = gm_u32(HBM_SOUND_WORK);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                GM_LOOP();
                continue;
            }
            R(3) = R(3) + 0x10000u;
            NV_R(27, gm_u32(R(3) + 17204));
            for (;;) {
                cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
                if (CR_BIT(ctx, 2)) break;
                GM_LOOP();
                R(0) = gm_u8(R(27) + 11804);
                NV_R(28, gm_u32(R(27) + 11808));
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(27);
                    BL(0x801745E0u, fn_801948B0);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = gm_u32(R(27) + 1048);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(R(27) + 11816);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
                            if (CR_BIT(ctx, 2)) {
                                R(3) = gm_u32(HBM_SOUND_WORK);
                                NV_R(29, R(3) + 0x10000u);
                                NV_R(29, R(29) + 17212);
                            } else {
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 23);
                                if (CR_BIT(ctx, 2)) {
                                    R(3) = gm_u32(HBM_SOUND_WORK);
                                    NV_R(29, R(3) + 0x10000u);
                                    NV_R(29, R(29) + 17212);
                                } else {
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 25);
                                    if (!CR_BIT(ctx, 2)) {
                                        R(3) = gm_u32(HBM_SOUND_WORK);
                                        NV_R(29, R(3) + 0x10000u);
                                        NV_R(29, R(29) + 17204);
                                    } else {
                                        R(3) = gm_u32(HBM_SOUND_WORK);
                                        NV_R(29, R(3) + 0x10000u);
                                        NV_R(29, R(29) + 17212);
                                    }
                                }
                            }
                            R(3) = R(27);
                            R(4) = 0;
                            BL(0x80174638u, fn_80194760);
                            R(3) = R(27);
                            BL(0x80174640u, fn_801946C0);
                            gm_set_u8(R(27) + 11804, R(31));
                            R(3) = gm_u32(R(27) + 11812);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            if (!CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(27) + 11808);
                                gm_set_u32(R(3) + 11808, R(0));
                            } else {
                                R(0) = gm_u32(R(27) + 11808);
                                gm_set_u32(R(29) + 0, R(0));
                            }
                            R(3) = gm_u32(R(27) + 11808);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            if (!CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(27) + 11812);
                                gm_set_u32(R(3) + 11812, R(0));
                            } else {
                                R(0) = gm_u32(R(27) + 11812);
                                gm_set_u32(R(29) + 4, R(0));
                            }
                            gm_set_u32(R(27) + 11808, R(31));
                            gm_set_u32(R(27) + 11812, R(31));
                        }
                    }
                }
                NV_R(27, R(28));
            }
            R(3) = gm_u32(HBM_SOUND_WORK);
            R(3) = R(3) + 0x10000u;
            NV_R(29, gm_u32(R(3) + 17212));
            for (;;) {
                cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
                if (CR_BIT(ctx, 2)) break;
                GM_LOOP();
                R(0) = gm_u8(R(29) + 11804);
                NV_R(28, gm_u32(R(29) + 11808));
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(29);
                    BL(0x801746C0u, fn_801948B0);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = gm_u32(R(29) + 1048);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(R(29) + 11816);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
                            if (CR_BIT(ctx, 2)) {
                                R(3) = gm_u32(HBM_SOUND_WORK);
                                NV_R(27, R(3) + 0x10000u);
                                NV_R(27, R(27) + 17212);
                            } else {
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 23);
                                if (CR_BIT(ctx, 2)) {
                                    R(3) = gm_u32(HBM_SOUND_WORK);
                                    NV_R(27, R(3) + 0x10000u);
                                    NV_R(27, R(27) + 17212);
                                } else {
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 25);
                                    if (!CR_BIT(ctx, 2)) {
                                        R(3) = gm_u32(HBM_SOUND_WORK);
                                        NV_R(27, R(3) + 0x10000u);
                                        NV_R(27, R(27) + 17204);
                                    } else {
                                        R(3) = gm_u32(HBM_SOUND_WORK);
                                        NV_R(27, R(3) + 0x10000u);
                                        NV_R(27, R(27) + 17212);
                                    }
                                }
                            }
                            R(3) = R(29);
                            R(4) = 0;
                            BL(0x80174718u, fn_80194760);
                            R(3) = R(29);
                            BL(0x80174720u, fn_801946C0);
                            gm_set_u8(R(29) + 11804, R(31));
                            R(3) = gm_u32(R(29) + 11812);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            if (!CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(29) + 11808);
                                gm_set_u32(R(3) + 11808, R(0));
                            } else {
                                R(0) = gm_u32(R(29) + 11808);
                                gm_set_u32(R(27) + 0, R(0));
                            }
                            R(3) = gm_u32(R(29) + 11808);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            if (!CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(29) + 11812);
                                gm_set_u32(R(3) + 11812, R(0));
                            } else {
                                R(0) = gm_u32(R(29) + 11812);
                                gm_set_u32(R(27) + 4, R(0));
                            }
                            gm_set_u32(R(29) + 11808, R(31));
                            gm_set_u32(R(29) + 11812, R(31));
                        }
                    }
                }
                NV_R(29, R(28));
            }
            GM_LOOP();
        }
    }
}

/* 0x801747A0 fn_801747A0 (by use) - HBM sound: plays a menu sound (the sequence by its number)
   called by: hb_calc, hb_update_controllers, hb_update_trig, hb_start_point, hb_start_trig */
static void sound_play(GM_CTX) {
    I2_FN(0x801747A0u);
    R(4) = 0x80370000u;
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(5) = R(1) + 8;
    NV_R(28, R(3));
    R(6) = gm_u32(HBM_SOUND_WORK);
    R(4) = SND_FILE_NAMES;
    R(3) = R(6) + 0x10000u;
    R(4) = gm_u32(R(4) + R(0));
    R(3) = R(3) + 17228;
    BL(0x801747E8u, ARCOpen_8019F700);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        NV_R(30, 0);
    } else {
        R(3) = R(1) + 8;
        BL(0x801747F8u, ARCGetStartAddrInMem_8019FE50);
        NV_R(30, R(3));
    }
    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(28);
        BL(0x80174814u, hle_fn_80174350);
        NV_R(31, 0x80370000u);
        NV_R(29, R(3));
        R(5) = gm_u32(HBM_SOUND_WORK);
        R(4) = R(30);
        R(7) = 0;
        R(6) = R(5) + 0x10000u;
        R(5) = gm_u32(R(6) + 18100);
        R(6) = gm_u32(R(6) + 18104);
        BL(0x80174838u, fn_80194630);
        R(3) = R(29);
        R(4) = 1;
        BL(0x80174844u, fn_80194760);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 4);
        gm_set_u32(R(29) + 11816, R(28));
        int go1 = 0;
        if (CR_BIT(ctx, 2)) {
            go1 = 1;
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(28), 23);
            if (CR_BIT(ctx, 2)) {
                go1 = 1;
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(28), 25);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = gm_u32(HBM_SOUND_WORK);
                    R(4) = R(3) + 0x10000u;
                    R(4) = R(4) + 17204;
                } else {
                    go1 = 1;
                }
            }
        }
        if (go1) {
            R(3) = 0x80370000u;
            R(3) = gm_u32(HBM_SOUND_WORK);
            R(4) = R(3) + 0x10000u;
            R(4) = R(4) + 17212;
        }
        R(3) = gm_u32(R(4) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            gm_set_u32(R(3) + 11808, R(29));
            R(0) = 0;
            R(3) = gm_u32(R(4) + 4);
            gm_set_u32(R(29) + 11812, R(3));
            gm_set_u32(R(29) + 11808, R(0));
            gm_set_u32(R(4) + 4, R(29));
        } else {
            gm_set_u32(R(4) + 0, R(29));
            R(0) = 0;
            gm_set_u32(R(4) + 4, R(29));
            gm_set_u32(R(29) + 11808, R(0));
            gm_set_u32(R(29) + 11812, R(0));
        }
    }
}

/* 0x801748E0 fn_801748E0 (by use) - HBM sound: HBMCreateSound's body - the archive's parts found by name, the sequencers, the thread
   called by: hbm_create_sound */
static void sound_create(GM_CTX) {
    I2_FN(0x801748E0u);
    R(6) = 0x20000u;
    R(0) = R(6) - 30976;
    cr_cmp_u(ctx, 0, R(5), R(0));
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    if (!CR_BIT(ctx, 0)) {
        BL(0x80174918u, fn_8019F1E0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
            BL(0x80174928u, hle_AIInit);
            BL(0x8017492Cu, fn_801A0050);
        }
        BL(0x80174930u, fn_80191050);
        BL(0x80174934u, fn_80192990);
        BL(0x80174938u, fn_80194470);
        R(4) = R(30) + 0x10000u;
        R(5) = R(30) + 23640;
        R(6) = 0;
        gm_set_u8(R(30) + 11804, R(6));
        R(0) = R(4) + 18176;
        R(3) = R(29);
        gm_set_u32(R(30) + 11808, R(6));
        gm_set_u32(R(30) + 11812, R(6));
        gm_set_u8(R(30) + 23624, R(6));
        gm_set_u32(R(30) + 23628, R(6));
        gm_set_u32(R(30) + 23632, R(6));
        gm_set_u8(R(5) + 11804, R(6));
        gm_set_u32(R(5) + 11808, R(6));
        gm_set_u32(R(5) + 11812, R(6));
        gm_set_u8(R(4) - 18272, R(6));
        gm_set_u32(R(4) - 18268, R(6));
        gm_set_u32(R(4) - 18264, R(6));
        gm_set_u8(R(4) - 6452, R(6));
        gm_set_u32(R(4) - 6448, R(6));
        gm_set_u32(R(4) - 6444, R(6));
        gm_set_u8(R(4) + 5368, R(6));
        gm_set_u32(R(4) + 5372, R(6));
        gm_set_u32(R(4) + 5376, R(6));
        gm_set_u8(R(4) + 17188, R(6));
        gm_set_u32(R(4) + 17192, R(6));
        gm_set_u32(R(4) + 17196, R(6));
        gm_set_u32(R(4) + 18100, R(6));
        gm_set_u32(R(4) + 18104, R(6));
        gm_set_u32(R(4) + 18096, R(0));
        gm_set_u32(R(4) + 17204, R(6));
        gm_set_u32(R(4) + 17208, R(6));
        gm_set_u32(R(4) + 17212, R(6));
        gm_set_u32(R(4) + 17216, R(6));
        gm_set_u32(R(4) + 17224, R(6));
        R(4) = R(4) + 17228;
        BL(0x801749C8u, ARCInitHandle_8019F660);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(30) + 0x10000u;
            R(4) = SND_WT_NAME;
            R(5) = R(1) + 20;
            R(3) = R(3) + 17228;
            BL(0x801749E8u, ARCOpen_8019F700);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(1) + 20;
                BL(0x801749F8u, ARCGetStartAddrInMem_8019FE50);
                R(5) = R(30) + 0x10000u;
                gm_set_u32(R(5) + 18100, R(3));
                R(3) = R(5);
                R(4) = SND_PCM_NAME;
                R(5) = R(1) + 8;
                R(3) = R(3) + 17228;
                BL(0x80174A18u, ARCOpen_8019F700);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(1) + 8;
                    BL(0x80174A28u, ARCGetStartAddrInMem_8019FE50);
                    R(4) = R(30) + 0x10000u;
                    R(5) = 4;
                    gm_set_u32(R(4) + 18104, R(3));
                    R(3) = R(4);
                    R(3) = R(3) + 18048;
                    R(4) = R(4) + 18080;
                    BL(0x80174A44u, OSInitMessageQueue_801B2390);
                    R(3) = R(30) + 0x10000u;
                    R(7) = R(31) + 0xFFFF0000u;
                    R(0) = gm_u32(R(3) + 18096);
                    R(6) = R(7) - 18176;
                    R(5) = 0;
                    R(4) = FN_80174560;
                    R(6) = R(0) + R(6);
                    R(8) = 4;
                    R(9) = 0;
                    R(3) = R(3) + 17256;
                    R(7) = R(7) - 18176;
                    BL(0x80174A78u, OSCreateThread_801B5130);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(4) = 0x80370000u;
                        R(3) = R(30) + 0x10000u;
                        gm_set_u32(HBM_SOUND_WORK, R(30));
                        R(3) = R(3) + 17256;
                        BL(0x80174A94u, OSResumeThread_801B5860);
                        BL(0x80174A98u, OSDisableInterrupts_801B1140);
                        R(4) = 0x80170000u;
                        NV_R(31, R(3));
                        R(3) = FN_801744F0;
                        BL(0x80174AA8u, fn_801A1FD0);
                        R(4) = R(30) + 0x10000u;
                        gm_set_u32(R(4) + 17224, R(3));
                        R(3) = R(31);
                        BL(0x80174AB8u, hle_OSRestoreInterrupts);
                    }
                }
            }
        }
    }
}

/* 0x80174AE0 fn_80174AE0 (by use) - HBM sound: nothing
   called by: hb_update_sound */
static void sound_update(GM_CTX) {

}

/* 0x80174AF0 fn_80174AF0 (by use) - HBM sound: every sequence ended
   called by: hb_calc */
static void sound_stop_all(GM_CTX) {
    I2_FN(0x80174AF0u);
    NV_R(31, 0x80370000u);
    R(0) = gm_u32(HBM_SOUND_WORK);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        NV_R(27, 0);
        NV_R(28, 0);
        NV_R(30, 0);
        for (;;) {
            R(3) = gm_u32(HBM_SOUND_WORK);
            NV_R(26, R(3) + R(28));
            R(0) = gm_u8(R(26) + 11804);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(26) + 11816);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
                if (CR_BIT(ctx, 2)) {
                    NV_R(29, R(3) + 0x10000u);
                    NV_R(29, R(29) + 17212);
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 23);
                    if (CR_BIT(ctx, 2)) {
                        NV_R(29, R(3) + 0x10000u);
                        NV_R(29, R(29) + 17212);
                    } else {
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 25);
                        if (!CR_BIT(ctx, 2)) {
                            NV_R(29, R(3) + 0x10000u);
                            NV_R(29, R(29) + 17204);
                        } else {
                            NV_R(29, R(3) + 0x10000u);
                            NV_R(29, R(29) + 17212);
                        }
                    }
                }
                R(3) = R(26);
                R(4) = 0;
                BL(0x80174B70u, fn_80194760);
                R(3) = R(26);
                BL(0x80174B78u, fn_801946C0);
                gm_set_u8(R(26) + 11804, R(30));
                R(3) = gm_u32(R(26) + 11812);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(26) + 11808);
                    gm_set_u32(R(3) + 11808, R(0));
                } else {
                    R(0) = gm_u32(R(26) + 11808);
                    gm_set_u32(R(29) + 0, R(0));
                }
                R(3) = gm_u32(R(26) + 11808);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(26) + 11812);
                    gm_set_u32(R(3) + 11812, R(0));
                } else {
                    R(0) = gm_u32(R(26) + 11812);
                    gm_set_u32(R(29) + 4, R(0));
                }
                gm_set_u32(R(26) + 11808, R(30));
                gm_set_u32(R(26) + 11812, R(30));
            }
            NV_R(27, R(27) + 1);
            NV_R(28, R(28) + 11820);
            cr_cmp_s(ctx, 0, (int32_t)R(27), 4);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        NV_R(26, 0);
        NV_R(28, 0);
        NV_R(31, 0);
        NV_R(30, 0x80370000u);
        for (;;) {
            R(5) = gm_u32(HBM_SOUND_WORK);
            R(4) = R(5) + 0x10000u;
            R(3) = R(4) + R(28);
            R(0) = gm_u8(R(3) - 6452);
            NV_R(27, R(3) - 18256);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(27) + 11816);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
                if (CR_BIT(ctx, 2)) {
                    NV_R(29, R(5) + 0x10000u);
                    NV_R(29, R(29) + 17212);
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 23);
                    if (CR_BIT(ctx, 2)) {
                        NV_R(29, R(5) + 0x10000u);
                        NV_R(29, R(29) + 17212);
                    } else {
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 25);
                        if (!CR_BIT(ctx, 2)) {
                            NV_R(29, R(4) + 17204);
                        } else {
                            NV_R(29, R(5) + 0x10000u);
                            NV_R(29, R(29) + 17212);
                        }
                    }
                }
                R(3) = R(27);
                R(4) = 0;
                BL(0x80174C38u, fn_80194760);
                R(3) = R(27);
                BL(0x80174C40u, fn_801946C0);
                gm_set_u8(R(27) + 11804, R(31));
                R(3) = gm_u32(R(27) + 11812);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(27) + 11808);
                    gm_set_u32(R(3) + 11808, R(0));
                } else {
                    R(0) = gm_u32(R(27) + 11808);
                    gm_set_u32(R(29) + 0, R(0));
                }
                R(3) = gm_u32(R(27) + 11808);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(27) + 11812);
                    gm_set_u32(R(3) + 11812, R(0));
                } else {
                    R(0) = gm_u32(R(27) + 11812);
                    gm_set_u32(R(29) + 4, R(0));
                }
                gm_set_u32(R(27) + 11808, R(31));
                gm_set_u32(R(27) + 11812, R(31));
            }
            NV_R(26, R(26) + 1);
            NV_R(28, R(28) + 11820);
            cr_cmp_s(ctx, 0, (int32_t)R(26), 3);
            if (!CR_BIT(ctx, 0)) {
                R(11) = R(1) + 32;
                return;
            }
            GM_LOOP();
        }
    }
    R(11) = R(1) + 32;
}

/* 0x80174CC0 fn_80174CC0 (by use) - HBM sound: the volume of every sequence
   called by: hb_calc */
static void sound_set_volume(GM_CTX) {
    I2_FN(0x80174CC0u);
    R(3) = 0x80370000u;
    NV_R(31, SND_WT_NAME);
    R(0) = gm_u32(HBM_SOUND_WORK);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, SND_PCM_NAME_14);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            BL(0x80174D10u, fn_802E8618);
            F(2) = frsp(F(1));
            LFS(1, SND_PCM_NAME_1C);
            LFS(0, SND_PCM_NAME_18);
            FS(1, F(1) * F(2));
            FS(0, F(0) * F(1));
            ctx->f[0].u = fctiw_bits(F(0), 1);
            { uint32_t ea_ = (uint32_t)(R(1) + 8); st64(base, ea_, ctx->f[0].u); }
            NV_R(29, gm_u32(R(1) + 12));
        } else {
            NV_R(29, 0 - 904);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(29), 60);
        if (CR_BIT(ctx, 1)) NV_R(29, 60);
        cr_cmp_s(ctx, 0, (int32_t)R(29), -904);
        if (CR_BIT(ctx, 0)) NV_R(29, 0 - 904);
        NV_R(28, 0);
        NV_R(30, 0);
        NV_R(31, 0x80370000u);
        for (;;) {
            R(0) = gm_u32(HBM_SOUND_WORK);
            R(3) = R(0) + R(30);
            R(0) = gm_u8(R(3) + 11804);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(4) = R(29);
                BL(0x80174D70u, fn_801948C0);
            }
            NV_R(28, R(28) + 1);
            NV_R(30, R(30) + 11820);
            cr_cmp_s(ctx, 0, (int32_t)R(28), 4);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        NV_R(28, 0);
        NV_R(30, 0);
        NV_R(31, 0x80370000u);
        for (;;) {
            R(3) = gm_u32(HBM_SOUND_WORK);
            R(0) = R(3) + 0x10000u;
            R(3) = R(0) + R(30);
            R(3) = R(3) - 18256;
            R(0) = gm_u8(R(3) + 11804);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(4) = R(29);
                BL(0x80174DB0u, fn_801948C0);
            }
            NV_R(28, R(28) + 1);
            NV_R(30, R(30) + 11820);
            cr_cmp_s(ctx, 0, (int32_t)R(28), 3);
            if (!CR_BIT(ctx, 0)) return;
            GM_LOOP();
        }
    }
}

/* 0x80174DE0 fn_80174DE0 (by use) - HBM sound: the next library's function 0x80191250
   called by: hb_init_sound */
static void sound_tail(GM_CTX) {
    SetTRKConnected_80191250(ctx, base);
}


/* ================================================================== the library's interface (HBMCreate ...) */

/* 0x80174DF0 fn_80174DF0 (by use) - the allocator's alloc: from the game's heap for the menu
   called by: hb_create_instance, hb_create, hb_set_config, hb_init_sound */
static void hbm_mem_alloc(GM_CTX) {
    R(5) = 0x80330000u;
    R(4) = R(3);
    R(3) = gm_u32(HBM_ALLOCATOR_PTR);
    MEMAllocFromAllocator_801D5540(ctx, base);
}

/* 0x80174E00 fn_80174E00 (by use) - the allocator's free
   called by: hb_init_sound */
static void hbm_mem_free(GM_CTX) {
    R(5) = 0x80330000u;
    R(4) = R(3);
    R(3) = gm_u32(HBM_ALLOCATOR_PTR);
    fn_801D5550(ctx, base);
}

/* 0x80174E10 fn_80174E10 (by use) - HBMCreate(HBMDataInfo): the allocator, lyt's start-up, the HomeButton
   called by: Load__Q24dHbm8Manage_cFv, gm_d_boot.c */
static void hbm_create(GM_CTX) {
    I2_FN(0x80174E10u);
    R(0) = gm_u32(R(3) + 60);
    NV_R(31, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 16);
        R(4) = 2;
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) R(4) = 1;
    } else {
        R(4) = 0;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + 16);
        R(5) = 0;
        R(4) = gm_u32(R(31) + 44);
        BL(0x80174E68u, fn_801D4380);
        NV_R(30, 0x80370000u);
        R(4) = R(3);
        R(3) = HBM_ALLOCATOR;
        R(5) = 32;
        BL(0x80174E7Cu, MEMInitAllocatorForExpHeap_801D5560);
        R(3) = 0x80330000u;
        R(0) = HBM_ALLOCATOR;
        gm_set_u32(HBM_ALLOCATOR_PTR, R(0));
    }
    R(5) = gm_u32(R(31) + 60);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 16);
        R(3) = 2;
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) R(3) = 1;
    } else {
        R(3) = 0;
    }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (CR_BIT(ctx, 2)) {
        R(4) = 0x80380000u;
        R(0) = gm_u32(R(31) + 60);
        R(3) = 0x80330000u;
        gm_set_u32(LYT_ALLOCATOR_PTR, R(5));
        gm_set_u32(HBM_ALLOCATOR_PTR, R(0));
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
        if (CR_BIT(ctx, 2)) {
            R(4) = 0x80330000u;
            R(3) = 0x80380000u;
            R(0) = gm_u32(HBM_ALLOCATOR_PTR);
            gm_set_u32(LYT_ALLOCATOR_PTR, R(0));
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
            if (CR_BIT(ctx, 2)) {
                R(4) = 0x80380000u;
                R(3) = 0x80330000u;
                R(0) = gm_u32(LYT_ALLOCATOR_PTR);
                gm_set_u32(HBM_ALLOCATOR_PTR, R(0));
            }
        }
    }
    R(3) = R(31);
    BL(0x80174F10u, hle_fn_801754B0);
    BL(0x80174F14u, hle_OSGetCurrentContext);
    BL(0x80174F18u, hle_fn_80175510);
}

/* 0x80174F30 fn_80174F30 (by use) - HBMInit: the menu opens
   called by: fn_80109C80, gm_d_boot.c */
static void hbm_init(GM_CTX) {
    I2_FN(0x80174F30u);
    R(3) = 0x80330000u;
    R(3) = gm_u32(HBM_VERSION_STR);
    BL(0x80174F48u, OSRegisterVersion_801AB1C0);
    BL(0x80174F4Cu, hle_OSGetCurrentContext);
    BL(0x80174F50u, hle_fn_80175F70);
}

/* 0x80174F60 fn_80174F60 (by use) - HBMCalc(HBMControllerData): one frame; the button chosen, or -1
   called by: fn_80109D10, gm_d_boot.c */
static void hbm_calc(GM_CTX) {
    I2_FN(0x80174F60u);
    NV_R(31, R(3));
    BL(0x80174F78u, hle_OSGetCurrentContext);
    R(4) = R(31);
    BL(0x80174F80u, hle_fn_801769B0);
    BL(0x80174F84u, hle_OSGetCurrentContext);
    BL(0x80174F88u, hle_fn_8017CFC0);
}

/* 0x80174FA0 fn_80174FA0 (by use) - HBMDraw
   called by: DrawMenu__Q24dHbm8Manage_cFv, gm_d_boot.c */
static void hbm_draw(GM_CTX) {
    I2_FN(0x80174FA0u);
    BL(0x80174FB0u, hle_OSGetCurrentContext);
    BL(0x80174FB4u, hle_fn_801788C0);
}

/* 0x80174FD0 fn_80174FD0 (by use) - HBMSetAdjustFlag(on)
   called by: Load__Q24dHbm8Manage_cFv, gm_d_boot.c */
static void hbm_set_adjust_flag(GM_CTX) {
    I2_FN(0x80174FD0u);
    NV_R(31, R(3));
    BL(0x80174FE8u, hle_OSGetCurrentContext);
    R(4) = R(31);
    BL(0x80174FF0u, hle_fn_8017CFE0);
}

/* 0x80175010 fn_80175010 (by use) - HBMStartBlackOut
   called by: fn_8010A090, gm_d_boot.c */
static void hbm_start_black_out(GM_CTX) {
    I2_FN(0x80175010u);
    BL(0x80175020u, hle_OSGetCurrentContext);
    BL(0x80175024u, hle_fn_8017D1D0);
}

/* 0x80175040 fn_80175040 (by use) - HBMSetBlackOutColor(r, g, b)
   called by: Load__Q24dHbm8Manage_cFv, gm_d_boot.c */
static void hbm_set_black_out_color(GM_CTX) {
    I2_FN(0x80175040u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x80175068u, hle_OSGetCurrentContext);
    R(4) = R(29);
    R(5) = R(30);
    R(6) = R(31);
    BL(0x80175078u, hle_SetupVolume);
}

/* 0x801750A0 fn_801750A0 (by use) - sets the HomeButton's +1560 (what it is for is not established)
   called by: Load__Q24dHbm8Manage_cFv, gm_d_boot.c */
static void hbm_set_1560(GM_CTX) {
    I2_FN(0x801750A0u);
    NV_R(31, R(3));
    BL(0x801750B8u, hle_OSGetCurrentContext);
    R(4) = R(31);
    BL(0x801750C0u, hle_fn_8017D3D0);
}

/* 0x801750E0 fn_801750E0 (by use) - HBMCreateSound(archive, memory, size)
   called by: Load__Q24dHbm8Manage_cFv, gm_d_boot.c */
static void hbm_create_sound(GM_CTX) {
    I2_FN(0x801750E0u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x80175108u, hle_OSGetCurrentContext);
    R(3) = R(29);
    R(4) = R(30);
    R(5) = R(31);
    BL(0x80175118u, hle_fn_801748E0);
}

/* 0x80175140 fn_80175140 (by use) - HBMUpdateSound
   called by: fn_80109D10, gm_d_boot.c */
static void hbm_update_sound(GM_CTX) {
    I2_FN(0x80175140u);
    BL(0x80175150u, hle_OSGetCurrentContext);
    BL(0x80175154u, hle_fn_8017D3E0);
}


/* ================================================================== HomeButton: the menu */

/* 0x80175170 fn_80175170 (by use) - the GX state the menu draws with
   called by: hb_draw */
static void hbm_reset_gx(GM_CTX) {
    I2_FN(0x80175170u);
    R(3) = 0;
    BL(0x80175184u, GXSetCullMode_801C5860);
    R(3) = R(1) + 8;
    BL(0x8017518Cu, PSMTXIdentity_801C04D0);
    R(3) = R(1) + 8;
    R(4) = 0;
    BL(0x80175198u, GXLoadPosMtxImm_801C9940);
    R(3) = 0;
    BL(0x801751A0u, GXSetCurrentMtx_801C9A60);
    BL(0x801751A4u, GXClearVtxDesc_801C4070);
    R(3) = 9;
    R(4) = 1;
    BL(0x801751B0u, GXSetVtxDesc_801C37C0);
    R(3) = 0;
    R(4) = 9;
    R(5) = 0;
    R(6) = 4;
    R(7) = 0;
    BL(0x801751C8u, GXSetVtxAttrFmt_801C40B0);
    R(3) = 1;
    BL(0x801751D0u, GXSetNumChans_801C6AC0);
    R(3) = 4;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 0;
    R(8) = 0;
    R(9) = 2;
    BL(0x801751F0u, GXSetChanCtrl_801C6AF0);
    R(3) = 5;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 0;
    R(8) = 0;
    R(9) = 2;
    BL(0x80175210u, GXSetChanCtrl_801C6AF0);
    R(3) = 0;
    BL(0x80175218u, GXSetNumTexGens_801C4A20);
    R(3) = 1;
    BL(0x80175220u, GXSetNumTevStages_801C88F0);
    R(3) = 0;
    R(4) = 255;
    R(5) = 255;
    R(6) = 255;
    BL(0x80175234u, GXSetTevOrder_801C8790);
    R(3) = 0;
    R(4) = 15;
    R(5) = 15;
    R(6) = 15;
    R(7) = 2;
    BL(0x8017524Cu, GXSetTevColorIn_801C82F0);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x80175268u, GXSetTevColorOp_801C8370);
    R(3) = 0;
    R(4) = 7;
    R(5) = 7;
    R(6) = 7;
    R(7) = 1;
    BL(0x80175280u, GXSetTevAlphaIn_801C8330);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 1;
    R(8) = 0;
    BL(0x8017529Cu, GXSetTevAlphaOp_801C83D0);
    R(3) = 7;
    R(4) = 0;
    R(5) = 1;
    R(6) = 7;
    R(7) = 0;
    BL(0x801752B4u, GXSetAlphaCompare_801C86C0);
    R(3) = 1;
    R(4) = 4;
    R(5) = 5;
    R(6) = 5;
    BL(0x801752C8u, GXSetBlendMode_801C8DC0);
    R(3) = 0;
    BL(0x801752D0u, GXSetAlphaUpdate_801C8E40);
    R(3) = 0;
    R(4) = 7;
    R(5) = 0;
    BL(0x801752E0u, GXSetZMode_801C8E70);
    R(3) = 0;
    BL(0x801752E8u, GXSetDispCopyGamma_801C6130);
    R(3) = 0;
    BL(0x801752F0u, GXSetNumIndStages_801C8110);
    R(3) = 0;
    R(4) = 0;
    R(5) = 1;
    R(6) = 2;
    R(7) = 3;
    BL(0x80175308u, GXSetTevSwapModeTable_801C8640);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    BL(0x80175318u, GXSetTevSwapMode_801C8600);
}

/* 0x80175330 fn_80175330 (by use) - HomeButton's constructor(HBMDataInfo)
   called by: hb_create_instance */
static void hb_ctor(GM_CTX) {
    I2_FN(0x80175330u);
    NV_R(31, 0);
    NV_R(28, R(3));
    gm_set_u32(R(3) + 4, R(4));
    gm_set_u32(R(3) + 8, R(31));
    gm_set_u32(R(3) + 568, R(31));
    gm_set_u32(R(3) + 592, R(31));
    R(3) = R(3) + 600;
    BL(0x8017536Cu, hle_fn_8017F390);
    R(4) = 1;
    R(0) = 0xFFFFFFFFu;
    R(5) = 30;
    R(3) = 2;
    gm_set_u32(R(28) + 1108, R(31));
    NV_R(29, 0);
    NV_R(30, 0);
    gm_set_u32(R(28) + 1112, R(5));
    gm_set_u32(R(28) + 1116, R(31));
    gm_set_u8(R(28) + 1121, R(31));
    gm_set_u8(R(28) + 1122, R(31));
    gm_set_u8(R(28) + 1123, R(31));
    gm_set_u8(R(28) + 1120, R(4));
    gm_set_u32(R(28) + 1560, R(4));
    gm_set_u32(R(28) + 20, R(3));
    gm_set_u32(R(28) + 184, R(0));
    gm_set_u32(R(28) + 24, R(0));
    gm_set_u32(R(28) + 28, R(31));
    gm_set_u32(R(28) + 0, R(31));
    gm_set_u32(R(28) + 104, R(31));
    gm_set_u8(R(28) + 142, R(31));
    gm_set_u32(R(28) + 108, R(31));
    gm_set_u32(R(28) + 112, R(31));
    gm_set_u32(R(28) + 116, R(31));
    gm_set_u32(R(28) + 120, R(31));
    gm_set_u8(R(28) + 143, R(31));
    gm_set_u8(R(28) + 144, R(31));
    gm_set_u8(R(28) + 151, R(31));
    for (;;) {
        R(3) = R(28) + R(30);
        R(3) = R(3) + 1128;
        BL(0x801753E8u, hle_OSCreateAlarm);
        R(3) = R(28) + R(30);
        R(3) = R(3) + 1320;
        BL(0x801753F4u, hle_OSCreateAlarm);
        NV_R(29, R(29) + 1);
        NV_R(30, R(30) + 48);
        cr_cmp_s(ctx, 0, (int32_t)R(29), 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = R(28) + 1512;
    BL(0x8017540Cu, hle_OSCreateAlarm);
    R(3) = HBM_SOUND_MUTEX;
    BL(0x80175418u, OSInitMutex_801B2E20);
    R(3) = R(28);
}

/* 0x80175440 fn_80175440 (by use) - ArcResourceAccessor's destructor (this unit's copy)
   called by: the table at 8032B088 */
static void arc_accessor_dtor(GM_CTX) {
    I2_FN(0x80175440u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        { uint32_t a_ = R(3); R(3) = a_ + 0x24u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x80175474u, fn_8018A4B0);
        }
        R(3) = R(30);
        R(4) = 0;
        BL(0x80175480u, fn_80184C00);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x80175490u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x801754B0 fn_801754B0 (by use) - HomeButton::createInstance(HBMDataInfo)
   called by: hbm_create */
static void hb_create_instance(GM_CTX) {
    I2_FN(0x801754B0u);
    NV_R(31, R(3));
    R(3) = 1952;
    BL(0x801754CCu, hle_fn_80174DF0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = R(31);
            BL(0x801754E0u, hle_fn_80175330);
        }
        R(4) = 0x80370000u;
        gm_set_u32(HBM_INSTANCE, R(3));
    }
}

/* 0x80175500 OSGetCurrentContext - HomeButton::getInstance (the symbol map calls it OSGetCurrentContext: wrong)
   called by: hbm_create, hbm_init, hbm_calc, hbm_draw, hbm_set_adjust_flag, hbm_start_black_out, hbm_set_black_out_color, hbm_set_1560, ... (10 in all) */
static void hb_get_instance(GM_CTX) {
    R(3) = 0x80370000u;
    R(3) = gm_u32(HBM_INSTANCE);
}

/* 0x80175510 fn_80175510 (by use) - HomeButton::create: the layouts, the animations, the pane manager, the controllers, the remote speaker
   called by: hbm_create */
static void hb_create(GM_CTX) {
    I2_FN(0x80175510u);
    R(0) = 0;
    NV_R(27, 0x802F0000u);
    gm_set_u8(R(3) + 148, R(0));
    NV_R(31, R(3));
    NV_R(27, HBM_RODATA);
    gm_set_u8(R(3) + 149, R(0));
    NV_R(28, HB_DATA);
    gm_set_u8(R(3) + 150, R(0));
    BL(0x80175554u, hle_fn_80175D70);
    R(3) = R(31);
    BL(0x8017555Cu, hle_fn_80175EE0);
    R(3) = 176;
    BL(0x80175564u, hle_fn_80174DF0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) BL(0x80175574u, hle_fn_8017E210);
        gm_set_u32(R(31) + 588, R(3));
    }
    R(4) = gm_u32(R(31) + 4);
    R(5) = HB_BATTERY_PANES_40;
    R(3) = gm_u32(R(31) + 588);
    R(4) = gm_u32(R(4) + 0);
    BL(0x8017558Cu, hle_fn_8017E270);
    R(3) = gm_u32(R(31) + 4);
    R(0) = gm_u32(R(3) + 32);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        NV_R(21, R(31));
        NV_R(22, HB_CURSOR_LAYOUTS);
        NV_R(23, 0);
        for (;;) {
            R(3) = 36;
            BL(0x801755B0u, hle_fn_80174DF0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                if (!CR_BIT(ctx, 2)) BL(0x801755C0u, hle_fn_8017F940);
                gm_set_u32(R(21) + 572, R(3));
            }
            R(3) = gm_u32(R(31) + 588);
            R(4) = 0;
            R(5) = gm_u32(R(22) + 0);
            R(6) = 0;
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 12);
            ctx->ctr = R(12);
            { ctx->lr = 0x801755E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = R(3);
            R(3) = gm_u32(R(21) + 572);
            R(5) = gm_u32(R(31) + 588);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 12);
            ctx->ctr = R(12);
            { ctx->lr = 0x80175600u; ppc_call_indirect(ctx, base, ctx->ctr); }
            NV_R(23, R(23) + 1);
            NV_R(22, R(22) + 4);
            cr_cmp_s(ctx, 0, (int32_t)R(23), 4);
            NV_R(21, R(21) + 4);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
    }
    R(3) = 36;
    BL(0x8017561Cu, hle_fn_80174DF0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) BL(0x8017562Cu, hle_fn_8017F940);
        gm_set_u32(R(31) + 568, R(3));
    }
    R(3) = gm_u32(R(31) + 588);
    R(4) = 0;
    R(5) = gm_u32(R(31) + 176);
    R(6) = 0;
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x80175650u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = R(3);
    R(3) = gm_u32(R(31) + 568);
    R(5) = gm_u32(R(31) + 588);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 12);
    ctx->ctr = R(12);
    { ctx->lr = 0x8017566Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(31) + 568);
    R(3) = gm_u32(R(3) + 16);
    NV_R(24, gm_u32(R(3) + 20));
    NV_R(21, R(3) + 20);
    for (;;) {
        cr_cmp_u(ctx, 0, R(24), R(21));
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(3) = R(24) + 176;
        R(4) = HB_BATTERY_PANES_48;
        BL(0x8017568Cu, hle_strcmp);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            LFS(0, HB_GROUP_PAIRS_274);
            STFS(R(24) + 64, 0);
            STFS(R(1) + 8, 0);
            STFS(R(1) + 12, 0);
            STFS(R(24) + 68, 0);
            break;
        }
        NV_R(24, gm_u32(R(24) + 0));
    }
    { uint32_t ea_ = (uint32_t)(D_802F5D94_4); ctx->f[31].u = ld64(base, ea_); }
    NV_R(26, R(31));
    NV_R(25, HB_MAIN_PAIRS);
    NV_R(30, HB_MAIN_ANIMS);
    NV_R(29, HB_MAIN_GROUPS);
    NV_R(24, 0);
    NV_R(21, 0x43300000u);
    for (;;) {
        R(0) = gm_u32(R(31) + 16);
        cr_cmp_s(ctx, 0, (int32_t)R(24), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        R(4) = gm_u32(R(31) + 180);
        R(3) = R(1) + 72;
        BL(0x801756E4u, strcpy_802E1938);
        R(0) = gm_u32(R(25) + 4);
        R(3) = R(1) + 72;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = gm_u32(R(30) + R(0));
        BL(0x801756F8u, _Z6strcatPKcS0__802E1A3C);
        R(3) = gm_u32(R(31) + 588);
        R(5) = R(1) + 72;
        R(4) = 0;
        R(6) = 0;
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        { ctx->lr = 0x80175718u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(22, R(3));
        R(3) = 40;
        BL(0x80175724u, hle_fn_80174DF0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) BL(0x80175734u, hle_fn_80171570);
            gm_set_u32(R(26) + 704, R(3));
        }
        R(3) = gm_u32(R(31) + 568);
        R(4) = R(22);
        R(5) = gm_u32(R(31) + 588);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x80175754u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = gm_u32(R(26) + 704);
        R(0) = gm_u32(R(25) + 0);
        gm_set_u32(R(4) + 36, R(3));
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = gm_u32(R(31) + 568);
        R(4) = gm_u32(R(29) + R(0));
        R(3) = gm_u32(R(3) + 20);
        BL(0x80175774u, hle_fn_8017F720);
        R(4) = gm_u32(R(26) + 704);
        gm_set_u32(R(4) + 32, R(3));
        R(3) = gm_u32(R(26) + 704);
        R(3) = gm_u32(R(3) + 32);
        NV_R(23, gm_u32(R(3) + 16));
        NV_R(22, R(3) + 16);
        for (;;) {
            cr_cmp_u(ctx, 0, R(23), R(22));
            if (CR_BIT(ctx, 2)) break;
            GM_LOOP();
            R(3) = gm_u32(R(23) + 8);
            R(5) = 0;
            R(4) = gm_u32(R(26) + 704);
            R(12) = gm_u32(R(3) + 0);
            R(4) = gm_u32(R(4) + 36);
            R(12) = gm_u32(R(12) + 68);
            ctx->ctr = R(12);
            { ctx->lr = 0x801757B0u; ppc_call_indirect(ctx, base, ctx->ctr); }
            NV_R(23, gm_u32(R(23) + 0));
        }
        R(3) = gm_u32(R(26) + 704);
        R(3) = gm_u32(R(3) + 36);
        BL(0x801757C8u, hle_fn_8017D6F0);
        R(0) = R(3) & 0xFFFFu;
        gm_set_u32(R(1) + 140, R(0));
        R(5) = gm_u32(R(31) + 4);
        R(4) = 0;
        gm_set_u32(R(1) + 136, R(21));
        R(3) = gm_u32(R(26) + 704);
        { uint32_t ea_ = (uint32_t)(R(1) + 136); ctx->f[0].u = ld64(base, ea_); }
        LFS(2, HB_GROUP_PAIRS_278);
        FS(1, F(0) - F(31));
        LFS(3, R(5) + 48);
        BL(0x801757F4u, hle_fn_801713C0);
        NV_R(25, R(25) + 8);
        NV_R(26, R(26) + 4);
        NV_R(24, R(24) + 1);
    }
    { uint32_t ea_ = (uint32_t)(D_802F5D94_4); ctx->f[31].u = ld64(base, ea_); }
    NV_R(25, R(31));
    NV_R(26, HB_GROUP_PAIRS);
    NV_R(29, HB_PAIR_ANIMS);
    NV_R(30, HB_PAIR_GROUPS);
    NV_R(24, 0);
    NV_R(21, 0x43300000u);
    for (;;) {
        R(4) = gm_u32(R(31) + 180);
        R(3) = R(1) + 72;
        BL(0x80175834u, strcpy_802E1938);
        R(0) = gm_u32(R(26) + 4);
        R(3) = R(1) + 72;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = gm_u32(R(29) + R(0));
        BL(0x80175848u, _Z6strcatPKcS0__802E1A3C);
        R(3) = gm_u32(R(31) + 588);
        R(5) = R(1) + 72;
        R(4) = 0;
        R(6) = 0;
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        { ctx->lr = 0x80175868u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(22, R(3));
        R(3) = 40;
        BL(0x80175874u, hle_fn_80174DF0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) BL(0x80175884u, hle_fn_80171570);
            gm_set_u32(R(25) + 752, R(3));
        }
        R(3) = gm_u32(R(31) + 568);
        R(4) = R(22);
        R(5) = gm_u32(R(31) + 588);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x801758A4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = gm_u32(R(25) + 752);
        R(0) = gm_u32(R(26) + 0);
        gm_set_u32(R(4) + 36, R(3));
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = gm_u32(R(31) + 568);
        R(4) = gm_u32(R(30) + R(0));
        R(3) = gm_u32(R(3) + 20);
        BL(0x801758C4u, hle_fn_8017F720);
        R(4) = gm_u32(R(25) + 752);
        gm_set_u32(R(4) + 32, R(3));
        R(3) = gm_u32(R(25) + 752);
        R(3) = gm_u32(R(3) + 32);
        NV_R(22, gm_u32(R(3) + 16));
        NV_R(23, R(3) + 16);
        for (;;) {
            cr_cmp_u(ctx, 0, R(22), R(23));
            if (CR_BIT(ctx, 2)) break;
            GM_LOOP();
            R(3) = gm_u32(R(22) + 8);
            R(5) = 0;
            R(4) = gm_u32(R(25) + 752);
            R(12) = gm_u32(R(3) + 0);
            R(4) = gm_u32(R(4) + 36);
            R(12) = gm_u32(R(12) + 68);
            ctx->ctr = R(12);
            { ctx->lr = 0x80175900u; ppc_call_indirect(ctx, base, ctx->ctr); }
            NV_R(22, gm_u32(R(22) + 0));
        }
        R(3) = gm_u32(R(25) + 752);
        R(3) = gm_u32(R(3) + 36);
        BL(0x80175918u, hle_fn_8017D6F0);
        R(0) = R(3) & 0xFFFFu;
        gm_set_u32(R(1) + 140, R(0));
        R(5) = gm_u32(R(31) + 4);
        R(4) = 0;
        gm_set_u32(R(1) + 136, R(21));
        R(3) = gm_u32(R(25) + 752);
        { uint32_t ea_ = (uint32_t)(R(1) + 136); ctx->f[0].u = ld64(base, ea_); }
        LFS(2, HB_GROUP_PAIRS_278);
        FS(1, F(0) - F(31));
        LFS(3, R(5) + 48);
        BL(0x80175944u, hle_fn_801713C0);
        NV_R(24, R(24) + 1);
        NV_R(25, R(25) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(24), 74);
        NV_R(26, R(26) + 8);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    { uint32_t ea_ = (uint32_t)(D_802F5D94_4); ctx->f[31].u = ld64(base, ea_); }
    NV_R(30, R(31));
    NV_R(29, HB_GROUP_ANIMS);
    NV_R(26, HB_GROUP_NAMES);
    NV_R(25, 0);
    NV_R(24, 0x43300000u);
    for (;;) {
        R(4) = gm_u32(R(31) + 180);
        R(3) = R(1) + 72;
        BL(0x8017597Cu, strcpy_802E1938);
        R(4) = gm_u32(R(29) + 0);
        R(3) = R(1) + 72;
        BL(0x80175988u, _Z6strcatPKcS0__802E1A3C);
        R(3) = gm_u32(R(31) + 588);
        R(5) = R(1) + 72;
        R(4) = 0;
        R(6) = 0;
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        { ctx->lr = 0x801759A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(21, R(3));
        R(3) = 40;
        BL(0x801759B4u, hle_fn_80174DF0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) BL(0x801759C4u, hle_fn_80171570);
            gm_set_u32(R(30) + 1048, R(3));
        }
        R(3) = gm_u32(R(31) + 568);
        R(4) = R(21);
        R(5) = gm_u32(R(31) + 588);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        { ctx->lr = 0x801759E4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = gm_u32(R(30) + 1048);
        gm_set_u32(R(4) + 36, R(3));
        R(3) = gm_u32(R(31) + 568);
        R(4) = gm_u32(R(26) + 0);
        R(3) = gm_u32(R(3) + 20);
        BL(0x801759FCu, hle_fn_8017F720);
        R(4) = gm_u32(R(30) + 1048);
        gm_set_u32(R(4) + 32, R(3));
        R(3) = gm_u32(R(30) + 1048);
        R(3) = gm_u32(R(3) + 32);
        NV_R(22, gm_u32(R(3) + 16));
        NV_R(23, R(3) + 16);
        for (;;) {
            cr_cmp_u(ctx, 0, R(22), R(23));
            if (CR_BIT(ctx, 2)) break;
            GM_LOOP();
            R(3) = gm_u32(R(22) + 8);
            R(5) = 0;
            R(4) = gm_u32(R(30) + 1048);
            R(12) = gm_u32(R(3) + 0);
            R(4) = gm_u32(R(4) + 36);
            R(12) = gm_u32(R(12) + 68);
            ctx->ctr = R(12);
            { ctx->lr = 0x80175A38u; ppc_call_indirect(ctx, base, ctx->ctr); }
            NV_R(22, gm_u32(R(22) + 0));
        }
        R(3) = gm_u32(R(30) + 1048);
        R(3) = gm_u32(R(3) + 36);
        BL(0x80175A50u, hle_fn_8017D6F0);
        R(0) = R(3) & 0xFFFFu;
        gm_set_u32(R(1) + 140, R(0));
        R(5) = gm_u32(R(31) + 4);
        R(4) = 0;
        gm_set_u32(R(1) + 136, R(24));
        R(3) = gm_u32(R(30) + 1048);
        { uint32_t ea_ = (uint32_t)(R(1) + 136); ctx->f[0].u = ld64(base, ea_); }
        LFS(2, HB_GROUP_PAIRS_278);
        FS(1, F(0) - F(31));
        LFS(3, R(5) + 48);
        BL(0x80175A7Cu, hle_fn_801713C0);
        NV_R(25, R(25) + 1);
        NV_R(30, R(30) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(25), 15);
        NV_R(26, R(26) + 4);
        NV_R(29, R(29) + 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = 12;
    BL(0x80175A9Cu, hle_fn_80174DF0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = VT_HB_EVENT;
            gm_set_u32(R(3) + 0, R(4));
            gm_set_u32(R(3) + 8, R(31));
        }
        gm_set_u32(R(31) + 596, R(3));
    }
    R(3) = 44;
    BL(0x80175AC4u, hle_fn_80174DF0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(21, R(3));
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0x80330000u;
            R(0) = gm_u32(R(31) + 596);
            R(5) = gm_u32(HBM_ALLOCATOR_PTR);
            R(4) = VT_GUI_MANAGER;
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            gm_set_u32(R(3) + 0, R(4));
            gm_set_u32(R(3) + 4, R(0));
            gm_set_u32(R(3) + 20, R(5));
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(0);
                R(4) = R(21);
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 12);
                ctx->ctr = R(12);
                { ctx->lr = 0x80175B14u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            R(3) = R(21) + 8;
            R(4) = 8;
            BL(0x80175B20u, fn_8018A5C0);
            R(0) = 0;
            R(3) = VT_PANE_MANAGER;
            gm_set_u32(R(21) + 0, R(3));
            R(3) = R(21) + 24;
            R(4) = 8;
            gm_set_u32(R(21) + 36, R(0));
            BL(0x80175B40u, fn_8018A5C0);
        }
        gm_set_u32(R(31) + 592, R(21));
    }
    R(3) = gm_u32(R(31) + 592);
    R(4) = gm_u32(R(31) + 568);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 64);
    ctx->ctr = R(12);
    { ctx->lr = 0x80175B5Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = 504;
    BL(0x80175B64u, hle_fn_80174DF0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        if (!CR_BIT(ctx, 2)) {
            R(4) = gm_u32(R(31) + 4);
            R(4) = gm_u32(R(4) + 4);
            BL(0x80175B7Cu, hle_fn_80173CD0);
        }
        gm_set_u32(R(31) + 700, R(3));
    }
    NV_R(21, R(31));
    NV_R(22, 0);
    for (;;) {
        R(3) = 72;
        BL(0x80175B90u, hle_fn_80174DF0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            if (!CR_BIT(ctx, 2)) {
                R(5) = gm_u32(R(31) + 700);
                R(4) = R(22);
                BL(0x80175BA8u, hle_fn_80173130);
            }
            gm_set_u32(R(21) + 684, R(3));
        }
        NV_R(22, R(22) + 1);
        NV_R(21, R(21) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(22), 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = gm_u32(R(31) + 592);
    R(4) = R(31) + 600;
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 84);
    ctx->ctr = R(12);
    { ctx->lr = 0x80175BD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(4) = gm_u32(R(31) + 4);
    R(3) = R(1) + 24;
    LFS(1, D_802F5D94);
    LFS(0, R(4) + 52);
    R(4) = gm_u8(R(31) + 143);
    FS(0, F(1) / F(0));
    R(0) = gm_u8(R(31) + 680);
    R(0) = (rotl32(R(4), 5) & 0x20u) | (R(0) & ~0x20u);
    STFS(R(1) + 20, 1);
    STFS(R(31) + 672, 1);
    gm_set_u8(R(31) + 680, R(0));
    STFS(R(1) + 16, 0);
    STFS(R(31) + 668, 0);
    BL(0x80175C0Cu, PSMTXIdentity_801C04D0);
    R(3) = gm_u32(R(1) + 24);
    R(0) = gm_u32(R(1) + 28);
    NV_R(29, HB_TEXT_PANES);
    gm_set_u32(R(31) + 608, R(0));
    NV_R(27, LYT_TEXTBOX_RTTI);
    NV_R(28, 0);
    NV_R(30, 0);
    gm_set_u32(R(31) + 604, R(3));
    R(3) = gm_u32(R(1) + 32);
    R(0) = gm_u32(R(1) + 36);
    gm_set_u32(R(31) + 616, R(0));
    gm_set_u32(R(31) + 612, R(3));
    R(3) = gm_u32(R(1) + 40);
    R(0) = gm_u32(R(1) + 44);
    gm_set_u32(R(31) + 624, R(0));
    gm_set_u32(R(31) + 620, R(3));
    R(3) = gm_u32(R(1) + 48);
    R(0) = gm_u32(R(1) + 52);
    gm_set_u32(R(31) + 632, R(0));
    gm_set_u32(R(31) + 628, R(3));
    R(3) = gm_u32(R(1) + 56);
    R(0) = gm_u32(R(1) + 60);
    gm_set_u32(R(31) + 640, R(0));
    gm_set_u32(R(31) + 636, R(3));
    R(3) = gm_u32(R(1) + 64);
    R(0) = gm_u32(R(1) + 68);
    gm_set_u32(R(31) + 648, R(0));
    gm_set_u32(R(31) + 644, R(3));
    for (;;) {
        R(3) = gm_u32(R(31) + 568);
        R(5) = 1;
        R(4) = gm_u32(R(29) + 0);
        R(3) = gm_u32(R(3) + 16);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 60);
        ctx->ctr = R(12);
        { ctx->lr = 0x80175CA0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(12) = gm_u32(R(3) + 0);
        NV_R(21, R(3));
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        { ctx->lr = 0x80175CB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
        for (;;) {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = 0;
                break;
            }
            GM_LOOP();
            cr_cmp_u(ctx, 0, R(3), R(27));
            if (CR_BIT(ctx, 2)) {
                R(0) = 1;
                break;
            }
            R(3) = gm_u32(R(3) + 0);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) NV_R(21, 0);
        R(3) = gm_u32(R(31) + 4);
        R(0) = R(30) + R(31);
        R(5) = 0;
        R(3) = gm_u32(R(3) + 28);
        R(3) = (int32_t)R(3) * 24;
        R(3) = R(3) + R(0);
        R(4) = gm_u32(R(3) + 188);
        R(3) = R(4);
        for (;;) {
            R(0) = gm_u16(R(3) + 0);
            cr_cmp_u(ctx, 0, R(0), 0x22u);
            if (CR_BIT(ctx, 2)) break;
            R(3) = R(3) + 2;
            R(5) = R(5) + 1;
            GM_LOOP();
        }
        R(12) = gm_u32(R(21) + 0);
        R(6) = R(5) & 0xFFFFu;
        R(3) = R(21);
        R(5) = 0;
        R(12) = gm_u32(R(12) + 112);
        ctx->ctr = R(12);
        { ctx->lr = 0x80175D3Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(28, R(28) + 1);
        NV_R(30, R(30) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(28), 3);
        NV_R(29, R(29) + 4);
        if (!CR_BIT(ctx, 0)) {
            R(11) = R(1) + 192;
            return;
        }
        GM_LOOP();
    }
}

/* 0x80175D70 fn_80175D70 (by use) - HomeButton::set_config: the config text - which buttons the menu has and which of them ask first
   called by: hb_create */
static void hb_set_config(GM_CTX) {
    I2_FN(0x80175D70u);
    NV_R(29, R(3));
    NV_R(28, 0);
    R(4) = gm_u32(R(3) + 4);
    NV_R(31, gm_u32(R(4) + 12));
    R(0) = gm_u32(R(4) + 40);
    R(3) = R(31);
    NV_R(30, R(31) + R(0));
    for (;;) {
        R(4) = gm_u8(R(3) + 0);
        R(0) = (uint32_t)(int8_t)R(4);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(0) = (uint32_t)(int8_t)R(4);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 44);
        if (CR_BIT(ctx, 2)) break;
        NV_R(28, R(28) + 1);
        R(3) = R(3) + 1;
    }
    R(3) = R(28) + 1;
    BL(0x80175DD8u, hle_fn_80174DF0);
    gm_set_u32(R(29) + 176, R(3));
    R(4) = R(31);
    R(5) = R(28);
    BL(0x80175DE8u, strncpy_802E19F8);
    R(4) = gm_u32(R(29) + 176);
    R(3) = R(28) + R(31);
    NV_R(31, R(3) + 1);
    R(0) = 0;
    gm_set_u8(R(4) + R(28), R(0));
    R(3) = R(31);
    NV_R(28, 0);
    for (;;) {
        R(4) = gm_u8(R(3) + 0);
        R(0) = (uint32_t)(int8_t)R(4);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) break;
        GM_LOOP();
        R(0) = (uint32_t)(int8_t)R(4);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 44);
        if (CR_BIT(ctx, 2)) break;
        NV_R(28, R(28) + 1);
        R(3) = R(3) + 1;
    }
    R(3) = R(28) + 1;
    BL(0x80175E30u, hle_fn_80174DF0);
    gm_set_u32(R(29) + 180, R(3));
    R(4) = R(31);
    R(5) = R(28);
    BL(0x80175E40u, strncpy_802E19F8);
    R(3) = gm_u32(R(29) + 180);
    R(4) = 0;
    R(5) = R(29);
    NV_R(31, R(31) + R(28));
    gm_set_u8(R(3) + R(28), R(4));
    R(8) = 0;
    R(9) = 0;
    R(3) = 1;
    for (;;) {
        R(7) = gm_u8(R(31) + R(8));
        R(6) = R(31) + R(8);
        R(0) = (uint32_t)(int8_t)R(7);
        CR0(ctx, R(0));
        if (CR_BIT(ctx, 2)) {
            R(0) = rotl32(R(9), 2) & 0xFFFFFFFCu;
            gm_set_u32(R(29) + 12, R(9));
            R(0) = R(0) - R(9);
            gm_set_u32(R(29) + 16, R(0));
            return;
        }
        cr_cmp_u(ctx, 0, R(6), R(30));
        if (!CR_BIT(ctx, 0)) {
            R(0) = rotl32(R(9), 2) & 0xFFFFFFFCu;
            gm_set_u32(R(29) + 12, R(9));
            R(0) = R(0) - R(9);
            gm_set_u32(R(29) + 16, R(0));
            return;
        }
        GM_LOOP();
        R(0) = (uint32_t)(int8_t)R(7);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 44);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(6) + 1);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 49);
            if (!CR_BIT(ctx, 2)) {
                gm_set_u32(R(5) + 160, R(4));
            } else {
                gm_set_u32(R(5) + 160, R(3));
            }
            R(5) = R(5) + 4;
            R(9) = R(9) + 1;
        }
        R(8) = R(8) + 1;
    }
}

/* 0x80175EE0 fn_80175EE0 (by use) - HomeButton::set_text: the messages between quotes, ten for each language
   called by: hb_create */
static void hb_set_text(GM_CTX) {
    R(4) = gm_u32(R(3) + 4);
    R(8) = 0;
    R(9) = 0;
    R(10) = 0;
    R(11) = gm_u32(R(4) + 8);
    R(7) = 0;
    R(6) = R(11);
    for (;;) {
        R(0) = gm_u16(R(6) + 0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) return;
        GM_LOOP();
        cr_cmp_u(ctx, 0, R(0), 0x22u);
        if (CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(10), 0);
            if (!CR_BIT(ctx, 2)) {
                R(10) = 0;
            } else {
                R(4) = (int32_t)R(9) * 24;
                R(5) = R(8) + 1;
                R(0) = R(7) + R(3);
                R(9) = R(9) + 1;
                R(5) = rotl32(R(5), 1) & 0xFFFFFFFEu;
                R(10) = 1;
                R(4) = R(4) + R(0);
                cr_cmp_s(ctx, 0, (int32_t)R(9), 10);
                R(0) = R(11) + R(5);
                gm_set_u32(R(4) + 188, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(9) = 0;
                    R(7) = R(7) + 4;
                }
            }
        }
        R(6) = R(6) + 2;
        R(8) = R(8) + 1;
    }
}

/* 0x80175F70 fn_80175F70 (by use) - HomeButton::init: every animation and pane as the menu opens
   called by: hbm_init */
static void hb_init(GM_CTX) {
    I2_FN(0x80175F70u);
    R(0) = gm_u8(R(3) + 148);
    NV_R(30, 0x802F0000u);
    NV_R(29, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    NV_R(30, HBM_RODATA);
    NV_R(31, HB_DATA);
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u8(R(3) + 148, R(0));
        BL(0x80175FC0u, fn_801DFAD0);
        NV_R(28, 0);
        gm_set_u8(R(29) + 149, R(28));
        R(4) = 0x80370000u;
        R(0) = gm_u8(R(29) + 151);
        gm_set_u8(R(29) + 150, R(28));
        LFS(2, D_802F5D94_C);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        gm_set_u8(R(29) + 154, R(28));
        LFS(1, D_802F5D94_10);
        gm_set_u8(R(29) + 152, R(28));
        gm_set_u32(R(29) + 524, R(28));
        R(3) = gm_u32(HBM_INSTANCE);
        R(3) = gm_u32(R(3) + 4);
        LFS(0, R(3) + 48);
        FS(0, F(2) / F(0));
        ctx->f[0].u = fctiw_bits(F(0), 1);
        { uint32_t ea_ = (uint32_t)(R(1) + 48); st64(base, ea_, ctx->f[0].u); }
        R(0) = gm_u32(R(1) + 52);
        gm_set_u32(R(29) + 1564, R(0));
        R(3) = gm_u32(HBM_INSTANCE);
        R(3) = gm_u32(R(3) + 4);
        LFS(0, R(3) + 48);
        FS(0, F(1) / F(0));
        ctx->f[0].u = fctiw_bits(F(0), 1);
        { uint32_t ea_ = (uint32_t)(R(1) + 56); st64(base, ea_, ctx->f[0].u); }
        R(0) = gm_u32(R(1) + 60);
        gm_set_u32(R(29) + 1568, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(29) + 1588;
            BL(0x80176038u, fn_801A3420);
            R(3) = gm_u32(R(29) + 1940);
            R(4) = gm_u32(R(29) + 1944);
            BL(0x80176044u, fn_801A0CA0);
            R(3) = gm_u32(R(29) + 1580);
            R(4) = gm_u32(R(29) + 1584);
            BL(0x80176050u, fn_801A9AF0);
            R(3) = gm_u16(R(29) + 1572);
            BL(0x80176058u, fn_801A1910);
            R(3) = gm_u16(R(29) + 1574);
            BL(0x80176060u, fn_801A1920);
            R(3) = gm_u16(R(29) + 1576);
            BL(0x80176068u, fn_801A1930);
            gm_set_u8(R(29) + 151, R(28));
        }
        R(0) = 0;
        gm_set_u32(R(29) + 32, R(0));
        gm_set_u32(R(29) + 36, R(0));
        gm_set_u32(R(29) + 40, R(0));
        gm_set_u32(R(29) + 44, R(0));
        gm_set_u32(R(29) + 48, R(0));
        gm_set_u32(R(29) + 52, R(0));
        gm_set_u32(R(29) + 56, R(0));
        gm_set_u32(R(29) + 60, R(0));
        gm_set_u32(R(29) + 64, R(0));
        gm_set_u32(R(29) + 68, R(0));
        gm_set_u32(R(29) + 72, R(0));
        gm_set_u32(R(29) + 76, R(0));
        gm_set_u32(R(29) + 80, R(0));
        gm_set_u32(R(29) + 84, R(0));
        gm_set_u32(R(29) + 20, R(0));
        R(3) = gm_u32(R(29) + 592);
        gm_set_u32(R(29) + 0, R(0));
        gm_set_u8(R(29) + 144, R(0));
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        { ctx->lr = 0x801760C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u32(R(29) + 592);
        R(4) = 0;
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 56);
        ctx->ctr = R(12);
        { ctx->lr = 0x801760E0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        NV_R(27, HB_MAIN_PANES);
        NV_R(26, 0);
        for (;;) {
            R(0) = gm_u32(R(29) + 12);
            cr_cmp_s(ctx, 0, (int32_t)R(26), (int32_t)R(0));
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
            R(3) = gm_u32(R(29) + 568);
            R(5) = 1;
            R(4) = gm_u32(R(27) + 0);
            R(3) = gm_u32(R(3) + 16);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 60);
            ctx->ctr = R(12);
            { ctx->lr = 0x8017610Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(4) = R(3);
            R(3) = gm_u32(R(29) + 592);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 76);
            ctx->ctr = R(12);
            { ctx->lr = 0x80176124u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(12) = gm_u32(R(3) + 0);
            R(4) = 1;
            R(12) = gm_u32(R(12) + 80);
            ctx->ctr = R(12);
            { ctx->lr = 0x80176138u; ppc_call_indirect(ctx, base, ctx->ctr); }
            NV_R(27, R(27) + 4);
            NV_R(26, R(26) + 1);
        }
        R(3) = R(29);
        BL(0x80176154u, hle_fn_80179E60);
        R(4) = gm_u32(R(29) + 568);
        R(3) = R(1) + 32;
        BL(0x80176160u, GetLayoutRect__Q36nw4hbm3lyt6LayoutCFv_80180020);
        LFS(0, R(1) + 32);
        R(4) = R(29) + 600;
        STFS(R(29) + 652, 0);
        R(3) = gm_u32(R(29) + 568);
        LFS(0, R(1) + 36);
        STFS(R(29) + 656, 0);
        LFS(0, R(1) + 40);
        STFS(R(29) + 660, 0);
        LFS(0, R(1) + 44);
        STFS(R(29) + 664, 0);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 36);
        ctx->ctr = R(12);
        { ctx->lr = 0x80176198u; ppc_call_indirect(ctx, base, ctx->ctr); }
        LFS(0, D_802F5DA8);
        NV_R(27, R(29));
        STFS(R(1) + 8, 0);
        NV_R(26, 0);
        F(30) = frsp(F(0));
        LFS(31, HB_GROUP_PAIRS_278);
        STFS(R(1) + 12, 0);
        for (;;) {
            R(3) = gm_u32(R(27) + 572);
            R(4) = R(29) + 600;
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x801761CCu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u32(R(27) + 572);
            R(5) = 1;
            R(4) = gm_u32(HB_PANE_TRANS);
            R(3) = gm_u32(R(3) + 16);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 60);
            ctx->ctr = R(12);
            { ctx->lr = 0x801761ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
            STFS(R(3) + 44, 30);
            NV_R(26, R(26) + 1);
            cr_cmp_s(ctx, 0, (int32_t)R(26), 4);
            NV_R(27, R(27) + 4);
            STFS(R(3) + 48, 30);
            STFS(R(1) + 16, 30);
            STFS(R(1) + 20, 30);
            STFS(R(1) + 24, 31);
            STFS(R(3) + 52, 31);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        NV_R(28, 0);
        for (;;) {
            R(3) = gm_u32(R(29) + 592);
            R(4) = R(28);
            LFS(1, D_802F5DA8_4);
            R(5) = 0;
            R(12) = gm_u32(R(3) + 0);
            R(6) = 0;
            FMR(2, 1);
            R(7) = 0;
            R(12) = gm_u32(R(12) + 48);
            R(8) = 0;
            ctx->ctr = R(12);
            { ctx->lr = 0x80176248u; ppc_call_indirect(ctx, base, ctx->ctr); }
            NV_R(28, R(28) + 1);
            cr_cmp_s(ctx, 0, (int32_t)R(28), 8);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        LFS(31, HB_GROUP_PAIRS_278);
        NV_R(27, R(29));
        NV_R(26, 0);
        NV_R(28, 0);
        for (;;) {
            gm_set_u32(R(27) + 88, R(28));
            R(3) = gm_u32(R(27) + 684);
            BL(0x80176270u, hle_fn_801734C0);
            R(3) = gm_u32(R(27) + 684);
            BL(0x80176278u, hle_fn_801734A0);
            R(3) = gm_u32(R(27) + 684);
            BL(0x80176280u, hle_fn_801734F0);
            R(3) = gm_u32(R(27) + 684);
            BL(0x80176288u, hle_fn_80173A10);
            R(3) = gm_u32(R(27) + 684);
            BL(0x80176290u, hle_fn_801731F0);
            R(3) = gm_u32(R(27) + 684);
            BL(0x80176298u, hle_fn_80173610);
            NV_R(26, R(26) + 1);
            STFS(R(27) + 528, 31);
            cr_cmp_s(ctx, 0, (int32_t)R(26), 4);
            STFS(R(27) + 544, 31);
            NV_R(27, R(27) + 4);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        R(3) = gm_u32(R(29) + 568);
        R(5) = 1;
        R(4) = gm_u32(HB_LETTER_PANE);
        R(3) = gm_u32(R(3) + 16);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 60);
        ctx->ctr = R(12);
        { ctx->lr = 0x801762D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 207);
        R(4) = HB_BATTERY_PANES_50;
        R(5) = 1;
        R(0) = R(0) & 0xFEu;
        gm_set_u8(R(3) + 207, R(0));
        R(3) = gm_u32(R(29) + 568);
        R(3) = gm_u32(R(3) + 16);
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 60);
        ctx->ctr = R(12);
        { ctx->lr = 0x801762FCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(0) = gm_u8(R(3) + 207);
        R(4) = HB_BUTTON_PANES;
        NV_R(28, R(4) + 8);
        NV_R(27, 2);
        R(0) = R(0) & 0xFEu;
        R(0) = R(0) | 0x1u;
        gm_set_u8(R(3) + 207, R(0));
        for (;;) {
            R(3) = gm_u32(R(29) + 568);
            R(5) = 1;
            R(4) = gm_u32(R(28) + 0);
            R(3) = gm_u32(R(3) + 16);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 60);
            ctx->ctr = R(12);
            { ctx->lr = 0x80176338u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(3) + 207);
            NV_R(27, R(27) + 1);
            cr_cmp_s(ctx, 0, (int32_t)R(27), 7);
            NV_R(28, R(28) + 4);
            R(0) = R(0) & 0xFEu;
            gm_set_u8(R(3) + 207, R(0));
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        NV_R(28, HB_TEXT_PANES);
        NV_R(27, 0);
        for (;;) {
            R(3) = gm_u32(R(29) + 568);
            R(5) = 1;
            R(4) = gm_u32(R(28) + 0);
            R(3) = gm_u32(R(3) + 16);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 60);
            ctx->ctr = R(12);
            { ctx->lr = 0x8017637Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(3) + 207);
            NV_R(27, R(27) + 1);
            cr_cmp_s(ctx, 0, (int32_t)R(27), 3);
            NV_R(28, R(28) + 4);
            R(0) = R(0) & 0xFEu;
            gm_set_u8(R(3) + 207, R(0));
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        R(3) = gm_u32(R(29) + 700);
        BL(0x801763A0u, hle_fn_80173E40);
        R(3) = R(29);
        R(4) = 0;
        BL(0x801763ACu, hle_fn_801769B0);
        R(3) = 0x80370000u;
        LFS(1, D_802F5DA8_8);
        R(4) = gm_u32(HBM_INSTANCE);
        R(0) = 1;
        R(3) = 0;
        R(4) = gm_u32(R(4) + 4);
        LFS(0, R(4) + 48);
        FS(0, F(1) / F(0));
        gm_set_u8(R(29) + 1120, R(0));
        gm_set_u32(R(29) + 1108, R(3));
        gm_set_u32(R(29) + 1116, R(3));
        ctx->f[0].u = fctiw_bits(F(0), 1);
        { uint32_t ea_ = (uint32_t)(R(1) + 56); st64(base, ea_, ctx->f[0].u); }
        R(0) = gm_u32(R(1) + 60);
        gm_set_u32(R(29) + 1112, R(0));
    }
    R(11) = R(1) + 96;
}

/* 0x80176410 fn_80176410 (by use) - HomeButton::init_volume: the speaker volume of the system settings, 0-10
   called by: hb_calc */
static void hb_init_volume(GM_CTX) {
    I2_FN(0x80176410u);
    NV_R(31, 0x802F0000u);
    NV_R(29, R(3));
    NV_R(31, HBM_RODATA);
    BL(0x80176444u, fn_801E3420);
    R(0) = R(3) & 0xFFu;
    NV_R(26, 0x43300000u);
    gm_set_u32(R(1) + 12, R(0));
    R(3) = 127;
    { uint32_t ea_ = (uint32_t)(D_802F5D94_4); ctx->f[3].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 8, R(26));
    LFS(1, D_802F5DA8_10);
    { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[2].u = ld64(base, ea_); }
    LFS(0, D_802F5DA8_C);
    FS(2, F(2) - F(3));
    FS(1, F(1) * F(2));
    FS(0, F(0) + F(1));
    ctx->f[0].u = fctiw_bits(F(0), 1);
    { uint32_t ea_ = (uint32_t)(R(1) + 16); st64(base, ea_, ctx->f[0].u); }
    R(0) = gm_u32(R(1) + 20);
    gm_set_u32(R(29) + 132, R(0));
    BL(0x80176488u, fn_801E3460);
    { uint32_t ea_ = (uint32_t)(D_802F5DC0); ctx->f[30].u = ld64(base, ea_); }
    NV_R(25, R(29));
    LFS(31, D_802F5DA8_14);
    NV_R(27, 0);
    for (;;) {
        R(0) = gm_u32(R(29) + 132);
        gm_set_u32(R(1) + 16, R(26));
        R(0) = R(0) ^ 0x80000000u;
        R(3) = gm_u32(R(25) + 684);
        gm_set_u32(R(1) + 20, R(0));
        { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
        FS(0, F(0) - F(30));
        FS(1, F(0) / F(31));
        BL(0x801764BCu, hle_fn_80173500);
        R(3) = gm_u32(R(25) + 684);
        BL(0x801764C4u, hle_fn_801734E0);
        NV_R(27, R(27) + 1);
        NV_R(25, R(25) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(27), 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    NV_R(30, 0);
    NV_R(26, 1);
    NV_R(27, 37);
    NV_R(28, 37);
    for (;;) {
        R(0) = gm_u32(R(29) + 132);
        cr_cmp_s(ctx, 0, (int32_t)R(30), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) {
            R(5) = HB_GROUP_PAIRS;
            R(3) = R(30) + 21;
            R(4) = 0;
            ctx->ctr = R(28);
            for (;;) {
                R(0) = gm_u32(R(5) + 0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(5) + 4);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 9);
                    if (CR_BIT(ctx, 2)) break;
                }
                R(0) = gm_u32(R(5) + 8);
                R(4) = R(4) + 1;
                cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(5) + 12);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 9);
                    if (CR_BIT(ctx, 2)) break;
                }
                R(5) = R(5) + 16;
                R(4) = R(4) + 1;
                ctx->ctr--;
                if (ctx->ctr == 0) {
                    R(4) = 0xFFFFFFFFu;
                    break;
                }
                GM_LOOP();
            }
            R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(3) = R(29) + R(0);
            NV_R(25, gm_u32(R(3) + 752));
            R(3) = R(25);
            BL(0x801765D8u, hle_fn_80171400);
            gm_set_u32(R(25) + 20, R(26));
        } else {
            R(5) = HB_GROUP_PAIRS;
            R(3) = R(30) + 21;
            R(4) = 0;
            ctx->ctr = R(27);
            for (;;) {
                R(0) = gm_u32(R(5) + 0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(5) + 4);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 10);
                    if (CR_BIT(ctx, 2)) break;
                }
                R(0) = gm_u32(R(5) + 8);
                R(4) = R(4) + 1;
                cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(5) + 12);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 10);
                    if (CR_BIT(ctx, 2)) break;
                }
                R(5) = R(5) + 16;
                R(4) = R(4) + 1;
                ctx->ctr--;
                if (ctx->ctr == 0) {
                    R(4) = 0xFFFFFFFFu;
                    break;
                }
                GM_LOOP();
            }
            R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(3) = R(29) + R(0);
            NV_R(25, gm_u32(R(3) + 752));
            R(3) = R(25);
            BL(0x80176560u, hle_fn_80171400);
            gm_set_u32(R(25) + 20, R(26));
        }
        NV_R(30, R(30) + 1);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 10);
        if (!CR_BIT(ctx, 0)) {
            R(11) = R(1) + 64;
            return;
        }
        GM_LOOP();
    }
}

/* 0x80176610 fn_80176610 (by use) - HomeButton::init_sound
   called by: hb_calc */
static void hb_init_sound(GM_CTX) {
    I2_FN(0x80176610u);
    NV_R(31, 0x802F0000u);
    NV_R(31, HBM_RODATA);
    NV_R(30, R(3));
    R(4) = gm_u32(R(3) + 4);
    R(12) = gm_u32(R(4) + 20);
    cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
        R(4) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80176650u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    BL(0x80176654u, fn_801A18C0);
    gm_set_u16(R(30) + 1572, R(3));
    BL(0x8017665Cu, fn_801A18D0);
    gm_set_u16(R(30) + 1574, R(3));
    BL(0x80176664u, fn_801A18E0);
    gm_set_u16(R(30) + 1576, R(3));
    R(3) = R(30) + 1580;
    R(4) = R(30) + 1584;
    BL(0x80176674u, fn_801A9B00);
    R(3) = R(30) + 1940;
    R(4) = R(30) + 1944;
    BL(0x80176680u, AXFXGetHooks_801A0DF0);
    R(3) = FN_80174DF0;
    R(4) = FN_80174E00;
    BL(0x80176694u, fn_801A9AF0);
    LFS(3, HB_GROUP_PAIRS_278);
    R(3) = R(30) + 1588;
    LFS(2, D_802F5DC0_8);
    LFS(1, D_802F5DC0_C);
    LFS(0, D_802F5D94);
    STFS(R(30) + 1932, 3);
    STFS(R(30) + 1924, 2);
    STFS(R(30) + 1916, 1);
    STFS(R(30) + 1928, 3);
    STFS(R(30) + 1936, 3);
    STFS(R(30) + 1920, 0);
    BL(0x801766C4u, fn_801A33B0);
    R(4) = R(30) + 1588;
    R(3) = FN_801A3450;
    BL(0x801766D4u, fn_801A0CA0);
    R(3) = 0x10000u;
    R(0) = R(3) - 32768;
    R(3) = R(0) & 0xFFFFu;
    BL(0x801766E4u, fn_801A1910);
    R(3) = 0;
    BL(0x801766ECu, fn_801A1920);
    R(3) = 0;
    BL(0x801766F4u, fn_801A1930);
    R(3) = gm_u32(R(30) + 4);
    R(12) = gm_u32(R(3) + 20);
    cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 1;
        R(4) = 0;
        ctx->ctr = R(12);
        { ctx->lr = 0x80176714u; ppc_call_indirect(ctx, base, ctx->ctr); }
    }
    BL(0x80176718u, fn_801DD450);
    R(3) = R(3) & 0xFFu;
    BL(0x80176720u, hle_fn_80174DE0);
    R(0) = 1;
    gm_set_u8(R(30) + 151, R(0));
}

/* 0x80176740 fn_80176740 (by use) - HomeButton::init_battery: the controllers' panes empty, their information asked for
   called by: hb_calc */
static void hb_init_battery(GM_CTX) {
    I2_FN(0x80176740u);
    NV_R(24, R(3));
    NV_R(28, R(4));
    NV_R(27, R(24));
    NV_R(26, R(3) + 428);
    NV_R(25, 0);
    NV_R(29, 0x80330000u);
    NV_R(30, 0x802F0000u);
    NV_R(31, 1);
    NV_R(21, 0);
    NV_R(22, 37);
    NV_R(23, 37);
    for (;;) {
        R(0) = gm_u32(R(28) + 0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(24) + 4);
            R(0) = gm_u32(R(3) + 32);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(27) + 572);
                R(5) = 1;
                R(4) = gm_u32(HB_PANE_TRANS);
                R(3) = gm_u32(R(3) + 16);
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 60);
                ctx->ctr = R(12);
                { ctx->lr = 0x8017688Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u8(R(3) + 207);
                R(0) = R(0) & 0xFEu;
                gm_set_u8(R(3) + 207, R(0));
            }
            R(5) = HB_GROUP_PAIRS;
            R(3) = R(25) + 31;
            R(4) = 0;
            ctx->ctr = R(23);
            for (;;) {
                R(0) = gm_u32(R(5) + 0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(5) + 4);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 16);
                    if (CR_BIT(ctx, 2)) break;
                }
                R(0) = gm_u32(R(5) + 8);
                R(4) = R(4) + 1;
                cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(5) + 12);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 16);
                    if (CR_BIT(ctx, 2)) break;
                }
                R(5) = R(5) + 16;
                R(4) = R(4) + 1;
                ctx->ctr--;
                if (ctx->ctr == 0) {
                    R(4) = 0xFFFFFFFFu;
                    break;
                }
                GM_LOOP();
            }
            R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(3) = R(24) + R(0);
            NV_R(20, gm_u32(R(3) + 752));
            R(3) = R(20);
            BL(0x80176908u, hle_fn_80171400);
            gm_set_u32(R(20) + 20, R(31));
            R(3) = R(24) + R(25);
            gm_set_u8(R(3) + 128, R(21));
        } else {
            R(3) = gm_u32(R(24) + 4);
            R(0) = gm_u32(R(3) + 32);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(27) + 572);
                R(5) = 1;
                R(4) = gm_u32(HB_PANE_TRANS);
                R(3) = gm_u32(R(3) + 16);
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 60);
                ctx->ctr = R(12);
                { ctx->lr = 0x801767BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u8(R(3) + 207);
                R(0) = R(0) & 0xFEu;
                R(0) = R(0) | 0x1u;
                gm_set_u8(R(3) + 207, R(0));
            }
            R(5) = HB_GROUP_PAIRS;
            R(3) = R(25) + 31;
            R(4) = 0;
            ctx->ctr = R(22);
            R(0) = R(0) | 0x0u;
            for (;;) {
                R(0) = gm_u32(R(5) + 0);
                cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(5) + 4);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 17);
                    if (CR_BIT(ctx, 2)) break;
                }
                R(0) = gm_u32(R(5) + 8);
                R(4) = R(4) + 1;
                cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(5) + 12);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 17);
                    if (CR_BIT(ctx, 2)) break;
                }
                R(5) = R(5) + 16;
                R(4) = R(4) + 1;
                ctx->ctr--;
                if (ctx->ctr == 0) {
                    R(4) = 0xFFFFFFFFu;
                    break;
                }
                GM_LOOP();
            }
            R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(3) = R(24) + R(0);
            NV_R(20, gm_u32(R(3) + 752));
            R(3) = R(20);
            BL(0x80176840u, hle_fn_80171400);
            gm_set_u32(R(20) + 20, R(31));
            R(3) = R(24) + R(25);
            R(4) = R(26);
            gm_set_u8(R(3) + 128, R(31));
            R(3) = gm_u32(R(27) + 684);
            BL(0x80176858u, hle_fn_80173920);
        }
        NV_R(25, R(25) + 1);
        NV_R(27, R(27) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(25), 4);
        NV_R(26, R(26) + 24);
        NV_R(28, R(28) + 16);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    NV_R(21, 0);
    NV_R(22, HB_BATTERY_PANES);
    for (;;) {
        NV_R(23, R(22));
        NV_R(20, 0);
        for (;;) {
            R(3) = gm_u32(R(24) + 568);
            R(5) = 1;
            R(4) = gm_u32(R(23) + 0);
            R(3) = gm_u32(R(3) + 16);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 60);
            ctx->ctr = R(12);
            { ctx->lr = 0x80176960u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(3) + 207);
            NV_R(20, R(20) + 1);
            cr_cmp_s(ctx, 0, (int32_t)R(20), 4);
            NV_R(23, R(23) + 4);
            R(0) = R(0) & 0xFEu;
            gm_set_u8(R(3) + 207, R(0));
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        NV_R(21, R(21) + 1);
        NV_R(22, R(22) + 16);
        cr_cmp_s(ctx, 0, (int32_t)R(21), 4);
        if (!CR_BIT(ctx, 0)) {
            R(0) = 0;
            gm_set_u32(R(24) + 124, R(0));
            R(11) = R(1) + 64;
            return;
        }
        GM_LOOP();
    }
}

/* 0x801769B0 fn_801769B0 (by use) - HomeButton::calc(HBMControllerData): the menu's frame - a switch over its 20 states, then the animations and the layouts
   called by: hbm_calc, hb_init */
static void hb_calc(GM_CTX) {
    I2_FN(0x801769B0u);
    NV_R(28, R(3));
    R(3) = gm_u32(R(3) + 592);
    R(0) = 0x43300000u;
    NV_R(30, 0x802F0000u);
    R(12) = gm_u32(R(3) + 0);
    NV_R(29, R(4));
    gm_set_u32(R(1) + 16, R(0));
    R(12) = gm_u32(R(12) + 16);
    NV_R(30, HBM_RODATA);
    gm_set_u32(R(1) + 24, R(0));
    NV_R(31, HB_DATA);
    ctx->ctr = R(12);
    { ctx->lr = 0x80176A0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
    NV_R(25, R(28));
    NV_R(26, 0);
    for (;;) {
        R(0) = gm_u32(R(28) + 16);
        cr_cmp_s(ctx, 0, (int32_t)R(26), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        R(3) = gm_u32(R(25) + 704);
        BL(0x80176A20u, hle_fn_801715D0);
        NV_R(25, R(25) + 4);
        NV_R(26, R(26) + 1);
    }
    NV_R(25, R(28));
    NV_R(26, 0);
    for (;;) {
        R(3) = gm_u32(R(25) + 1048);
        BL(0x80176A44u, hle_fn_801715D0);
        NV_R(26, R(26) + 1);
        NV_R(25, R(25) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(26), 15);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    NV_R(25, R(28));
    NV_R(26, 0);
    for (;;) {
        R(3) = gm_u32(R(25) + 752);
        BL(0x80176A64u, hle_fn_801715D0);
        NV_R(26, R(26) + 1);
        NV_R(25, R(25) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(26), 74);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    LFS(30, HB_GROUP_PAIRS_278);
    NV_R(25, R(28));
    LFS(31, D_802F5DC0_10);
    NV_R(26, 0);
    for (;;) {
        LFS(1, R(25) + 528);
        cr_fcmp(ctx, 0, F(1), F(30));
        if (!CR_BIT(ctx, 1)) {
            LFS(1, R(25) + 544);
            cr_fcmp(ctx, 0, F(1), F(30));
            if (CR_BIT(ctx, 1)) {
                R(3) = gm_u32(R(28) + 4);
                LFS(0, R(3) + 48);
                FS(0, F(1) - F(0));
                STFS(R(25) + 544, 0);
                cr_fcmp(ctx, 0, F(0), F(30));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) STFS(R(25) + 544, 30);
            }
        } else {
            R(3) = R(28) + R(26);
            R(0) = gm_u8(R(3) + 128);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            int go1 = 0;
            if (CR_BIT(ctx, 2)) {
                go1 = 1;
            } else {
                R(3) = gm_u32(R(25) + 684);
                R(0) = gm_u8(R(3) + 28);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = gm_u32(R(28) + 4);
                    LFS(0, R(3) + 48);
                    FS(0, F(1) - F(0));
                    STFS(R(25) + 528, 0);
                    cr_fcmp(ctx, 0, F(0), F(30));
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                    int go2 = 0;
                    if (CR_BIT(ctx, 2)) {
                        go2 = 1;
                    } else {
                        R(0) = gm_u32(R(28) + 20);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 17);
                        if (CR_BIT(ctx, 2)) go2 = 1;
                    }
                    if (go2) {
                        R(3) = gm_u32(R(25) + 684);
                        BL(0x80176B00u, hle_fn_801738F0);
                        STFS(R(25) + 528, 30);
                        STFS(R(25) + 544, 31);
                    }
                } else {
                    go1 = 1;
                }
            }
            if (go1) {
                STFS(R(25) + 528, 30);
                STFS(R(25) + 544, 30);
                R(3) = gm_u32(R(25) + 684);
                R(0) = gm_u8(R(3) + 28);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) BL(0x80176ACCu, hle_fn_801738F0);
            }
        }
        NV_R(26, R(26) + 1);
        NV_R(25, R(25) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(26), 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(0) = gm_u32(R(28) + 20);
    cr_cmp_u(ctx, 0, R(0), 0x13u);
    if (!CR_BIT(ctx, 1)) {
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = JUMPTABLE_8032AE68;
        R(3) = gm_u32(R(3) + R(0));
        ctx->ctr = R(3);
        switch (ctx->ctr) {
        case 0x80176B6Cu: {
            R(3) = gm_u32(R(28) + 4);
            R(0) = gm_u32(R(3) + 24);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = 37;
                R(4) = HB_GROUP_PAIRS;
                R(3) = 0;
                ctx->ctr = R(0);
                for (;;) {
                    R(0) = gm_u32(R(4) + 0);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = gm_u32(R(4) + 4);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (CR_BIT(ctx, 2)) break;
                    }
                    R(0) = gm_u32(R(4) + 8);
                    R(3) = R(3) + 1;
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = gm_u32(R(4) + 12);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (CR_BIT(ctx, 2)) break;
                    }
                    R(4) = R(4) + 16;
                    R(3) = R(3) + 1;
                    ctx->ctr--;
                    if (ctx->ctr == 0) {
                        R(3) = 0xFFFFFFFFu;
                        break;
                    }
                    GM_LOOP();
                }
                gm_set_u32(R(28) + 24, R(3));
                R(4) = HB_BATTERY_PANES_60;
                R(3) = gm_u32(R(28) + 568);
                R(5) = 1;
                R(3) = gm_u32(R(3) + 16);
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 60);
                ctx->ctr = R(12);
                { ctx->lr = 0x80176CC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u8(R(3) + 207);
                R(4) = HB_BATTERY_PANES_68;
                R(5) = 1;
                R(0) = R(0) & 0xFEu;
                R(0) = R(0) | 0x1u;
                gm_set_u8(R(3) + 207, R(0));
                R(3) = gm_u32(R(28) + 568);
                R(3) = gm_u32(R(3) + 16);
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 60);
                ctx->ctr = R(12);
                { ctx->lr = 0x80176CF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u8(R(3) + 207);
                R(0) = R(0) & 0xFEu;
                gm_set_u8(R(3) + 207, R(0));
            } else {
                R(0) = 37;
                R(4) = HB_GROUP_PAIRS;
                R(3) = 0;
                ctx->ctr = R(0);
                R(0) = R(0) | 0x0u;
                for (;;) {
                    R(0) = gm_u32(R(4) + 0);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = gm_u32(R(4) + 4);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (CR_BIT(ctx, 2)) break;
                    }
                    R(0) = gm_u32(R(4) + 8);
                    R(3) = R(3) + 1;
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = gm_u32(R(4) + 12);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (CR_BIT(ctx, 2)) break;
                    }
                    R(4) = R(4) + 16;
                    R(3) = R(3) + 1;
                    ctx->ctr--;
                    if (ctx->ctr == 0) {
                        R(3) = 0xFFFFFFFFu;
                        break;
                    }
                    GM_LOOP();
                }
                gm_set_u32(R(28) + 24, R(3));
                R(4) = HB_BATTERY_PANES_60;
                R(3) = gm_u32(R(28) + 568);
                R(5) = 1;
                R(3) = gm_u32(R(3) + 16);
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 60);
                ctx->ctr = R(12);
                { ctx->lr = 0x80176C00u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u8(R(3) + 207);
                R(4) = HB_BATTERY_PANES_68;
                R(5) = 1;
                R(0) = R(0) & 0xFEu;
                gm_set_u8(R(3) + 207, R(0));
                R(3) = gm_u32(R(28) + 568);
                R(3) = gm_u32(R(3) + 16);
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 60);
                ctx->ctr = R(12);
                { ctx->lr = 0x80176C2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u8(R(3) + 207);
                R(0) = R(0) & 0xFEu;
                R(0) = R(0) | 0x1u;
                gm_set_u8(R(3) + 207, R(0));
            }
            R(0) = gm_u32(R(28) + 24);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = R(28) + R(0);
            NV_R(27, gm_u32(R(3) + 752));
            R(3) = R(27);
            BL(0x80176D14u, hle_fn_80171400);
            cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
            R(0) = 1;
            gm_set_u32(R(27) + 20, R(0));
            if (!CR_BIT(ctx, 2)) {
                gm_set_u32(R(28) + 20, R(0));
                R(3) = R(28);
                R(4) = R(29);
                BL(0x80176D34u, hle_fn_80176740);
            }
            break;
        }
        case 0x80176D38u: {
            R(0) = gm_u32(R(28) + 24);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = R(28) + R(0);
            R(3) = gm_u32(R(3) + 752);
            R(0) = gm_u32(R(3) + 20);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(28);
                BL(0x80176D5Cu, hle_fn_80176410);
                BL(0x80176D60u, WPADIsMotorEnabled_801E15F0);
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) |R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                gm_set_u8(R(28) + 140, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = 37;
                    R(4) = HB_GROUP_PAIRS;
                    R(3) = 0;
                    ctx->ctr = R(0);
                    R(0) = R(0) | 0x0u;
                    for (;;) {
                        R(0) = gm_u32(R(4) + 0);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 13);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(R(4) + 4);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 8);
                            if (CR_BIT(ctx, 2)) break;
                        }
                        R(0) = gm_u32(R(4) + 8);
                        R(3) = R(3) + 1;
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 13);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(R(4) + 12);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 8);
                            if (CR_BIT(ctx, 2)) break;
                        }
                        R(4) = R(4) + 16;
                        R(3) = R(3) + 1;
                        ctx->ctr--;
                        if (ctx->ctr == 0) {
                            R(3) = 0xFFFFFFFFu;
                            break;
                        }
                        GM_LOOP();
                    }
                    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                    R(3) = R(28) + R(0);
                    NV_R(27, gm_u32(R(3) + 752));
                    R(3) = R(27);
                    BL(0x80176EE0u, hle_fn_80171400);
                    R(0) = 37;
                    R(3) = 1;
                    gm_set_u32(R(27) + 20, R(3));
                    R(4) = HB_GROUP_PAIRS;
                    R(3) = 0;
                    ctx->ctr = R(0);
                    for (;;) {
                        R(0) = gm_u32(R(4) + 0);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 14);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(R(4) + 4);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 6);
                            if (CR_BIT(ctx, 2)) break;
                        }
                        R(0) = gm_u32(R(4) + 8);
                        R(3) = R(3) + 1;
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 14);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(R(4) + 12);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 6);
                            if (CR_BIT(ctx, 2)) break;
                        }
                        R(4) = R(4) + 16;
                        R(3) = R(3) + 1;
                        ctx->ctr--;
                        if (ctx->ctr == 0) {
                            R(3) = 0xFFFFFFFFu;
                            break;
                        }
                        GM_LOOP();
                    }
                    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                    R(3) = R(28) + R(0);
                    NV_R(27, gm_u32(R(3) + 752));
                    R(3) = R(27);
                    BL(0x80176F58u, hle_fn_80171400);
                    R(0) = 1;
                    gm_set_u32(R(27) + 20, R(0));
                } else {
                    R(0) = 37;
                    R(4) = HB_GROUP_PAIRS;
                    R(3) = 0;
                    ctx->ctr = R(0);
                    R(0) = R(0) | 0x0u;
                    for (;;) {
                        R(0) = gm_u32(R(4) + 0);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 13);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(R(4) + 4);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 6);
                            if (CR_BIT(ctx, 2)) break;
                        }
                        R(0) = gm_u32(R(4) + 8);
                        R(3) = R(3) + 1;
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 13);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(R(4) + 12);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 6);
                            if (CR_BIT(ctx, 2)) break;
                        }
                        R(4) = R(4) + 16;
                        R(3) = R(3) + 1;
                        ctx->ctr--;
                        if (ctx->ctr == 0) {
                            R(3) = 0xFFFFFFFFu;
                            break;
                        }
                        GM_LOOP();
                    }
                    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                    R(3) = R(28) + R(0);
                    NV_R(27, gm_u32(R(3) + 752));
                    R(3) = R(27);
                    BL(0x80176DE8u, hle_fn_80171400);
                    R(0) = 37;
                    R(3) = 1;
                    gm_set_u32(R(27) + 20, R(3));
                    R(4) = HB_GROUP_PAIRS;
                    R(3) = 0;
                    ctx->ctr = R(0);
                    for (;;) {
                        R(0) = gm_u32(R(4) + 0);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 14);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(R(4) + 4);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 8);
                            if (CR_BIT(ctx, 2)) break;
                        }
                        R(0) = gm_u32(R(4) + 8);
                        R(3) = R(3) + 1;
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 14);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(R(4) + 12);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 8);
                            if (CR_BIT(ctx, 2)) break;
                        }
                        R(4) = R(4) + 16;
                        R(3) = R(3) + 1;
                        ctx->ctr--;
                        if (ctx->ctr == 0) {
                            R(3) = 0xFFFFFFFFu;
                            break;
                        }
                        GM_LOOP();
                    }
                    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                    R(3) = R(28) + R(0);
                    NV_R(27, gm_u32(R(3) + 752));
                    R(3) = R(27);
                    BL(0x80176E60u, hle_fn_80171400);
                    R(0) = 1;
                    gm_set_u32(R(27) + 20, R(0));
                }
                R(3) = R(28);
                BL(0x80176F68u, hle_fn_80176610);
                R(4) = gm_u32(R(28) + 4);
                R(3) = 0;
                R(12) = gm_u32(R(4) + 20);
                cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = 5;
                    R(4) = 0;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80176F8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = 0;
                    BL(0x80176F9Cu, hle_fn_801747A0);
                }
                R(0) = 2;
                gm_set_u32(R(28) + 20, R(0));
            }
            break;
        }
        case 0x80176FA8u: {
            R(4) = gm_u32(R(28) + 24);
            R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(3) = R(28) + R(0);
            R(3) = gm_u32(R(3) + 752);
            R(0) = gm_u32(R(3) + 20);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_s(ctx, 0, (int32_t)R(4), 5);
                if (!CR_BIT(ctx, 2)) {
                    NV_R(25, HB_BATTERY_PANES);
                    NV_R(31, 0);
                    for (;;) {
                        NV_R(26, R(25));
                        NV_R(27, 0);
                        for (;;) {
                            R(3) = gm_u32(R(28) + 568);
                            R(5) = 1;
                            R(4) = gm_u32(R(26) + 0);
                            R(3) = gm_u32(R(3) + 16);
                            R(12) = gm_u32(R(3) + 0);
                            R(12) = gm_u32(R(12) + 60);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x80176FFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                            R(0) = gm_u8(R(3) + 207);
                            NV_R(27, R(27) + 1);
                            cr_cmp_s(ctx, 0, (int32_t)R(27), 4);
                            NV_R(26, R(26) + 4);
                            R(0) = R(0) & 0xFEu;
                            gm_set_u8(R(3) + 207, R(0));
                            if (!CR_BIT(ctx, 0)) break;
                            GM_LOOP();
                        }
                        NV_R(31, R(31) + 1);
                        NV_R(25, R(25) + 16);
                        cr_cmp_s(ctx, 0, (int32_t)R(31), 4);
                        if (!CR_BIT(ctx, 0)) break;
                        GM_LOOP();
                    }
                    R(0) = 5;
                    gm_set_u32(R(28) + 24, R(0));
                    NV_R(27, gm_u32(R(28) + 1068));
                    R(3) = R(27);
                    BL(0x8017703Cu, hle_fn_80171400);
                    R(0) = 1;
                    gm_set_u32(R(27) + 20, R(0));
                }
            }
            R(3) = gm_u32(R(28) + 560);
            { uint32_t a_ = R(3); R(0) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(0) < a_; }
            CR0(ctx, R(0));
            gm_set_u32(R(28) + 560, R(0));
            if (!CR_BIT(ctx, 1)) {
                NV_R(25, 0);
                for (;;) {
                    R(3) = R(25);
                    BL(0x80177060u, fn_801E0E40);
                    NV_R(25, R(25) + 1);
                    cr_cmp_s(ctx, 0, (int32_t)R(25), 4);
                    if (!CR_BIT(ctx, 0)) break;
                    GM_LOOP();
                }
                R(0) = 4;
                gm_set_u32(R(28) + 20, R(0));
                R(3) = 0x80370000u;
                LFS(1, D_802F5DC0_14);
                R(3) = gm_u32(HBM_INSTANCE);
                R(3) = gm_u32(R(3) + 4);
                LFS(0, R(3) + 48);
                FS(0, F(1) / F(0));
                ctx->f[0].u = fctiw_bits(F(0), 1);
                { uint32_t ea_ = (uint32_t)(R(1) + 32); st64(base, ea_, ctx->f[0].u); }
                R(0) = gm_u32(R(1) + 36);
                gm_set_u32(R(28) + 564, R(0));
            }
            break;
        }
        case 0x801770A0u: {
            R(0) = gm_u32(R(28) + 24);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = R(28) + R(0);
            R(3) = gm_u32(R(3) + 752);
            R(0) = gm_u32(R(3) + 20);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(28) + 564);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                int go3 = 0;
                if (!CR_BIT(ctx, 1)) {
                    go3 = 1;
                } else {
                    NV_R(25, 0);
                    for (;;) {
                        R(3) = R(25);
                        R(4) = R(1) + 8;
                        BL(0x801770D8u, WPADProbe_801E0F40);
                        cr_cmp_s(ctx, 0, (int32_t)R(3), -1);
                        if (!CR_BIT(ctx, 2)) break;
                        NV_R(25, R(25) + 1);
                        cr_cmp_s(ctx, 0, (int32_t)R(25), 4);
                        if (!CR_BIT(ctx, 0)) break;
                        GM_LOOP();
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(25), 4);
                    if (!CR_BIT(ctx, 0)) {
                        R(0) = 0;
                        gm_set_u32(R(28) + 564, R(0));
                        go3 = 1;
                    } else {
                        R(3) = gm_u32(R(28) + 564);
                        R(0) = R(3) - 1;
                        gm_set_u32(R(28) + 564, R(0));
                    }
                }
                if (go3) {
                    NV_R(27, 0);
                    R(0) = 5;
                    gm_set_u32(R(28) + 20, R(0));
                    R(3) = FN_80178C10;
                    gm_set_u32(R(28) + 28, R(27));
                    gm_set_u32(R(28) + 156, R(27));
                    BL(0x8017712Cu, fn_801DFAF0);
                    gm_set_u32(R(28) + 524, R(3));
                    R(0) = 1;
                    R(3) = gm_u32(R(28) + 684);
                    gm_set_u8(R(28) + 146, R(27));
                    gm_set_u8(R(28) + 147, R(27));
                    gm_set_u8(R(3) + 68, R(0));
                    R(3) = gm_u32(R(28) + 688);
                    gm_set_u8(R(3) + 68, R(0));
                    R(3) = gm_u32(R(28) + 692);
                    gm_set_u8(R(3) + 68, R(0));
                    R(3) = gm_u32(R(28) + 696);
                    gm_set_u8(R(3) + 68, R(0));
                    BL(0x80177160u, fn_801DFAC0);
                    R(0) = (uint32_t)-(int32_t)R(3);
                    R(0) = R(0) |R(3);
                    R(0) = rotl32(R(0), 1) & 0x1u;
                    CR0(ctx, R(0));
                    gm_set_u8(R(28) + 145, R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(3) = R(28) + 1512;
                        BL(0x8017717Cu, hle_fn_801AB640);
                        R(3) = R(28) + 1512;
                        R(4) = 0;
                        BL(0x80177188u, hle_fn_801ABA70);
                        R(4) = 0x80000000u;
                        R(0) = gm_u32(OS_BUS_CLOCK);
                        R(3) = 0x10620000u;
                        R(4) = R(3) + 19923;
                        R(7) = FN_80178B40;
                        R(0) = rotl32(R(0), 30) & 0x3FFFFFFFu;
                        R(3) = R(28) + 1512;
                        R(0) = ((uint64_t)R(4) * R(0)) >> 32;
                        R(5) = 0;
                        R(0) = rotl32(R(0), 26) & 0x3FFFFFFu;
                        R(6) = (int32_t)R(0) * 100;
                        BL(0x801771BCu, OSSetAlarm_801AB540);
                    }
                }
            }
            break;
        }
        case 0x801771C0u: {
            R(0) = gm_u8(R(28) + 145);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(28) + 24);
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(3) = R(28) + R(0);
                R(3) = gm_u32(R(3) + 1048);
                R(0) = gm_u32(R(3) + 20);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(28) + 28);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (CR_BIT(ctx, 2)) {
                        NV_R(25, 0);
                        NV_R(27, 1);
                        NV_R(31, 37);
                        for (;;) {
                            R(5) = HB_GROUP_PAIRS;
                            R(3) = R(25) + 6;
                            R(4) = 0;
                            ctx->ctr = R(31);
                            for (;;) {
                                R(0) = gm_u32(R(5) + 0);
                                cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                                if (CR_BIT(ctx, 2)) {
                                    R(0) = gm_u32(R(5) + 4);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 7);
                                    if (CR_BIT(ctx, 2)) break;
                                }
                                R(0) = gm_u32(R(5) + 8);
                                R(4) = R(4) + 1;
                                cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                                if (CR_BIT(ctx, 2)) {
                                    R(0) = gm_u32(R(5) + 12);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 7);
                                    if (CR_BIT(ctx, 2)) break;
                                }
                                R(5) = R(5) + 16;
                                R(4) = R(4) + 1;
                                ctx->ctr--;
                                if (ctx->ctr == 0) {
                                    R(4) = 0xFFFFFFFFu;
                                    break;
                                }
                                GM_LOOP();
                            }
                            R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                            R(3) = R(28) + R(0);
                            NV_R(26, gm_u32(R(3) + 752));
                            R(3) = R(26);
                            BL(0x80177270u, hle_fn_80171400);
                            NV_R(25, R(25) + 1);
                            gm_set_u32(R(26) + 20, R(27));
                            cr_cmp_s(ctx, 0, (int32_t)R(25), 5);
                            if (!CR_BIT(ctx, 0)) break;
                            GM_LOOP();
                        }
                        R(3) = R(28);
                        BL(0x80177288u, hle_fn_8017CCA0);
                        R(3) = gm_u32(R(28) + 1104);
                        R(0) = 2;
                        gm_set_u32(R(3) + 24, R(0));
                        NV_R(25, gm_u32(R(28) + 1104));
                        R(3) = R(25);
                        BL(0x801772A0u, hle_fn_80171400);
                        R(0) = 1;
                        gm_set_u32(R(25) + 20, R(0));
                    }
                    R(0) = gm_u8(R(28) + 128);
                    R(3) = 0;
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = gm_u8(R(28) + 129);
                        R(3) = 1;
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = gm_u8(R(28) + 130);
                            R(3) = 2;
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                            if (!CR_BIT(ctx, 2)) {
                                R(0) = gm_u8(R(28) + 131);
                                R(3) = 3;
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                                if (!CR_BIT(ctx, 2)) R(3) = 4;
                            }
                        }
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 4);
                    if (!CR_BIT(ctx, 0)) {
                        R(0) = 1;
                        gm_set_u8(R(28) + 147, R(0));
                    }
                    R(0) = gm_u8(R(28) + 147);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(3) = gm_u32(R(28) + 28);
                        R(0) = gm_u32(R(28) + 1564);
                        R(3) = R(3) + 1;
                        gm_set_u32(R(28) + 28, R(3));
                        cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                        if (CR_BIT(ctx, 1)) {
                            R(0) = 7;
                            gm_set_u32(R(28) + 20, R(0));
                            BL(0x8017742Cu, fn_801DFAD0);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            if (CR_BIT(ctx, 2)) {
                                R(3) = R(28) + 1512;
                                BL(0x8017743Cu, hle_fn_801AB640);
                                R(3) = R(28) + 1512;
                                R(4) = 1;
                                BL(0x80177448u, hle_fn_801ABA70);
                                R(4) = 0x80000000u;
                                R(0) = gm_u32(OS_BUS_CLOCK);
                                R(3) = 0x10620000u;
                                R(4) = R(3) + 19923;
                                R(7) = FN_80178B40;
                                R(0) = rotl32(R(0), 30) & 0x3FFFFFFFu;
                                R(3) = R(28) + 1512;
                                R(0) = ((uint64_t)R(4) * R(0)) >> 32;
                                R(5) = 0;
                                R(0) = rotl32(R(0), 26) & 0x3FFFFFFu;
                                R(6) = (int32_t)R(0) * 100;
                                BL(0x8017747Cu, OSSetAlarm_801AB540);
                            }
                            R(0) = 1;
                            gm_set_u8(R(28) + 146, R(0));
                        }
                    } else {
                        R(0) = gm_u32(R(28) + 20);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 6);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = gm_u32(R(28) + 28);
                            R(0) = gm_u32(R(28) + 1564);
                            R(3) = R(3) + 1;
                            gm_set_u32(R(28) + 28, R(3));
                            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                            if (CR_BIT(ctx, 1)) {
                                R(0) = 7;
                                gm_set_u32(R(28) + 20, R(0));
                                BL(0x801773ACu, fn_801DFAD0);
                                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                if (CR_BIT(ctx, 2)) {
                                    R(3) = R(28) + 1512;
                                    BL(0x801773BCu, hle_fn_801AB640);
                                    R(3) = R(28) + 1512;
                                    R(4) = 1;
                                    BL(0x801773C8u, hle_fn_801ABA70);
                                    R(4) = 0x80000000u;
                                    R(0) = gm_u32(OS_BUS_CLOCK);
                                    R(3) = 0x10620000u;
                                    R(4) = R(3) + 19923;
                                    R(7) = FN_80178B40;
                                    R(0) = rotl32(R(0), 30) & 0x3FFFFFFFu;
                                    R(3) = R(28) + 1512;
                                    R(0) = ((uint64_t)R(4) * R(0)) >> 32;
                                    R(5) = 0;
                                    R(0) = rotl32(R(0), 26) & 0x3FFFFFFu;
                                    R(6) = (int32_t)R(0) * 100;
                                    BL(0x801773FCu, OSSetAlarm_801AB540);
                                }
                                R(0) = 1;
                                gm_set_u8(R(28) + 146, R(0));
                            }
                        } else {
                            R(0) = gm_u32(R(28) + 136);
                            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                            R(3) = R(28) + R(0);
                            R(3) = gm_u32(R(3) + 684);
                            BL(0x80177328u, hle_fn_80173860);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            int go4 = 0;
                            if (CR_BIT(ctx, 2)) {
                                go4 = 1;
                            } else {
                                R(0) = gm_u32(R(28) + 136);
                                R(4) = 5;
                                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                                R(3) = R(28) + R(0);
                                R(3) = gm_u32(R(3) + 684);
                                BL(0x80177348u, hle_fn_801735B0);
                                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                if (!CR_BIT(ctx, 2)) go4 = 1;
                            }
                            if (go4) {
                                R(0) = gm_u32(R(28) + 1568);
                                R(3) = 6;
                                gm_set_u32(R(28) + 20, R(3));
                                gm_set_u32(R(28) + 28, R(0));
                            }
                            R(4) = gm_u32(R(28) + 156);
                            R(3) = gm_u32(R(28) + 1568);
                            R(0) = R(4) + 1;
                            gm_set_u32(R(28) + 156, R(0));
                            cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(3));
                            if (CR_BIT(ctx, 1)) {
                                R(0) = 6;
                                gm_set_u32(R(28) + 20, R(0));
                                gm_set_u32(R(28) + 28, R(3));
                            }
                        }
                    }
                }
            }
            break;
        }
        case 0x80177488u: {
            R(0) = gm_u8(R(28) + 146);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(28) + 524);
                BL(0x8017749Cu, fn_801DFAF0);
                R(3) = gm_u32(R(28) + 700);
                BL(0x801774A4u, hle_fn_80173CA0);
                NV_R(25, 0);
                for (;;) {
                    R(3) = gm_u32(R(28) + 592);
                    R(4) = R(25);
                    LFS(1, D_802F5DA8_4);
                    R(5) = 0;
                    R(12) = gm_u32(R(3) + 0);
                    R(6) = 0;
                    FMR(2, 1);
                    R(7) = 0;
                    R(12) = gm_u32(R(12) + 48);
                    R(8) = 0;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x801774D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    NV_R(25, R(25) + 1);
                    cr_cmp_s(ctx, 0, (int32_t)R(25), 8);
                    if (!CR_BIT(ctx, 0)) break;
                    GM_LOOP();
                }
                R(0) = 6;
                gm_set_u32(R(28) + 24, R(0));
                NV_R(25, gm_u32(R(28) + 1072));
                R(3) = R(25);
                BL(0x801774F8u, hle_fn_80171400);
                R(0) = 1;
                gm_set_u32(R(25) + 20, R(0));
                R(3) = 8;
                gm_set_u32(R(28) + 20, R(3));
                R(0) = 0;
                R(4) = gm_u32(R(28) + 1104);
                R(3) = 0;
                gm_set_u32(R(4) + 24, R(0));
                R(4) = gm_u32(R(28) + 4);
                R(12) = gm_u32(R(4) + 20);
                cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = 5;
                    R(4) = 21;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80177538u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = 21;
                    BL(0x80177548u, hle_fn_801747A0);
                }
            }
            break;
        }
        case 0x8017754Cu: {
            R(4) = gm_u32(R(28) + 24);
            R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
            R(3) = R(28) + R(0);
            R(3) = gm_u32(R(3) + 1048);
            R(0) = gm_u32(R(3) + 20);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
            if (!CR_BIT(ctx, 2)) {
                cr_cmp_s(ctx, 0, (int32_t)R(4), 13);
                if (!CR_BIT(ctx, 2)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(4), 6);
                    if (CR_BIT(ctx, 2)) {
                        R(3) = gm_u32(R(28) + 568);
                        R(5) = 1;
                        R(4) = gm_u32(HB_TEXT_PANES);
                        R(3) = gm_u32(R(3) + 16);
                        R(12) = gm_u32(R(3) + 0);
                        R(12) = gm_u32(R(12) + 60);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x801776BCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(0) = gm_u8(R(3) + 207);
                        R(4) = HB_TEXT_PANES;
                        R(5) = 1;
                        R(0) = R(0) & 0xFEu;
                        gm_set_u8(R(3) + 207, R(0));
                        R(3) = gm_u32(R(28) + 568);
                        R(4) = gm_u32(R(4) + 4);
                        R(3) = gm_u32(R(3) + 16);
                        R(12) = gm_u32(R(3) + 0);
                        R(12) = gm_u32(R(12) + 60);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x801776ECu; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(0) = gm_u8(R(3) + 207);
                        R(0) = R(0) & 0xFEu;
                        gm_set_u8(R(3) + 207, R(0));
                    }
                } else {
                    R(0) = 37;
                    R(4) = HB_GROUP_PAIRS;
                    R(3) = 0;
                    ctx->ctr = R(0);
                    for (;;) {
                        R(0) = gm_u32(R(4) + 0);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 17);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(R(4) + 4);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 12);
                            if (CR_BIT(ctx, 2)) break;
                        }
                        R(0) = gm_u32(R(4) + 8);
                        R(3) = R(3) + 1;
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 17);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(R(4) + 12);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 12);
                            if (CR_BIT(ctx, 2)) break;
                        }
                        R(4) = R(4) + 16;
                        R(3) = R(3) + 1;
                        ctx->ctr--;
                        if (ctx->ctr == 0) {
                            R(3) = 0xFFFFFFFFu;
                            break;
                        }
                        GM_LOOP();
                    }
                    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                    R(3) = R(28) + R(0);
                    NV_R(25, gm_u32(R(3) + 752));
                    R(3) = R(25);
                    BL(0x801775E0u, hle_fn_80171400);
                    R(0) = 37;
                    R(3) = 1;
                    gm_set_u32(R(25) + 20, R(3));
                    R(4) = HB_GROUP_PAIRS;
                    R(3) = 0;
                    ctx->ctr = R(0);
                    for (;;) {
                        R(0) = gm_u32(R(4) + 0);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 18);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(R(4) + 4);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 12);
                            if (CR_BIT(ctx, 2)) break;
                        }
                        R(0) = gm_u32(R(4) + 8);
                        R(3) = R(3) + 1;
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 18);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(R(4) + 12);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 12);
                            if (CR_BIT(ctx, 2)) break;
                        }
                        R(4) = R(4) + 16;
                        R(3) = R(3) + 1;
                        ctx->ctr--;
                        if (ctx->ctr == 0) {
                            R(3) = 0xFFFFFFFFu;
                            break;
                        }
                        GM_LOOP();
                    }
                    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                    R(3) = R(28) + R(0);
                    NV_R(25, gm_u32(R(3) + 752));
                    R(3) = R(25);
                    BL(0x80177658u, hle_fn_80171400);
                    R(0) = 1;
                    gm_set_u32(R(25) + 20, R(0));
                    R(3) = HB_TEXT_PANES;
                    R(5) = 1;
                    R(6) = gm_u32(R(28) + 568);
                    R(4) = gm_u32(R(3) + 8);
                    R(3) = gm_u32(R(6) + 16);
                    R(12) = gm_u32(R(3) + 0);
                    R(12) = gm_u32(R(12) + 60);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80177684u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = gm_u8(R(3) + 207);
                    R(0) = R(0) & 0xFEu;
                    gm_set_u8(R(3) + 207, R(0));
                }
                R(0) = 2;
                gm_set_u32(R(28) + 20, R(0));
            }
            break;
        }
        case 0x80177704u: {
            R(0) = gm_u32(R(28) + 24);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = R(28) + R(0);
            R(3) = gm_u32(R(3) + 752);
            R(0) = gm_u32(R(3) + 20);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(28) + 140);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    NV_R(25, R(28));
                    NV_R(26, 0);
                    for (;;) {
                        R(3) = gm_u32(R(25) + 684);
                        BL(0x8017773Cu, hle_fn_801738F0);
                        NV_R(26, R(26) + 1);
                        NV_R(25, R(25) + 4);
                        cr_cmp_s(ctx, 0, (int32_t)R(26), 4);
                        if (!CR_BIT(ctx, 0)) break;
                        GM_LOOP();
                    }
                }
                R(0) = 2;
                gm_set_u32(R(28) + 20, R(0));
            }
            break;
        }
        case 0x80177758u: {
            R(0) = gm_u32(R(28) + 24);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = R(28) + R(0);
            R(3) = gm_u32(R(3) + 1048);
            R(0) = gm_u32(R(3) + 20);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(28) + 0);
                R(3) = 0;
                gm_set_u32(R(28) + 108, R(3));
                cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                gm_set_u32(R(28) + 112, R(3));
                gm_set_u32(R(28) + 116, R(3));
                gm_set_u32(R(28) + 120, R(3));
                if (CR_BIT(ctx, 2)) {
                    R(0) = 10;
                    gm_set_u32(R(28) + 24, R(0));
                    NV_R(25, gm_u32(R(28) + 1088));
                    R(3) = R(25);
                    BL(0x801777FCu, hle_fn_80171400);
                    R(0) = 1;
                    gm_set_u32(R(25) + 20, R(0));
                    R(3) = 0;
                    gm_set_u32(R(28) + 24, R(0));
                    R(4) = gm_u32(R(28) + 4);
                    R(12) = gm_u32(R(4) + 20);
                    cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = 5;
                        R(4) = 7;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8017782Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(3) = 7;
                        BL(0x8017783Cu, hle_fn_801747A0);
                    }
                    R(0) = 8;
                    gm_set_u32(R(28) + 20, R(0));
                } else {
                    R(3) = HB_BUTTON_PANES;
                    NV_R(26, 2);
                    NV_R(25, R(3) + 8);
                    for (;;) {
                        R(3) = gm_u32(R(28) + 568);
                        R(5) = 1;
                        R(4) = gm_u32(R(25) + 0);
                        R(3) = gm_u32(R(3) + 16);
                        R(12) = gm_u32(R(3) + 0);
                        R(12) = gm_u32(R(12) + 60);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x801777C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(0) = gm_u8(R(3) + 207);
                        NV_R(26, R(26) + 1);
                        cr_cmp_s(ctx, 0, (int32_t)R(26), 7);
                        NV_R(25, R(25) + 4);
                        R(0) = R(0) & 0xFEu;
                        gm_set_u8(R(3) + 207, R(0));
                        if (!CR_BIT(ctx, 0)) break;
                        GM_LOOP();
                    }
                    R(0) = 2;
                    gm_set_u32(R(28) + 20, R(0));
                }
                R(3) = R(28);
                BL(0x8017784Cu, hle_fn_80179E60);
            }
            break;
        }
        case 0x80177850u: {
            R(0) = gm_u32(R(28) + 24);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = R(28) + R(0);
            R(3) = gm_u32(R(3) + 704);
            R(0) = gm_u32(R(3) + 20);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
            if (!CR_BIT(ctx, 2)) {
                R(0) = 7;
                gm_set_u32(R(28) + 24, R(0));
                NV_R(25, gm_u32(R(28) + 1076));
                R(3) = R(25);
                BL(0x80177880u, hle_fn_80171400);
                R(0) = 1;
                gm_set_u32(R(25) + 20, R(0));
                R(0) = 12;
                gm_set_u32(R(28) + 20, R(0));
            }
            break;
        }
        case 0x80177894u: {
            R(0) = gm_u32(R(28) + 24);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = R(28) + R(0);
            R(3) = gm_u32(R(3) + 1048);
            R(0) = gm_u32(R(3) + 20);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(28);
                BL(0x801778B8u, hle_fn_80179E60);
                R(3) = R(28);
                BL(0x801778C0u, hle_fn_8017CCA0);
                R(0) = 2;
                gm_set_u32(R(28) + 20, R(0));
            }
            break;
        }
        case 0x801778CCu: {
            R(0) = gm_u32(R(28) + 24);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = R(28) + R(0);
            R(3) = gm_u32(R(3) + 752);
            R(0) = gm_u32(R(3) + 20);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
            if (!CR_BIT(ctx, 2)) {
                R(5) = gm_u32(R(28) + 184);
                cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                if (CR_BIT(ctx, 0)) {
                    R(3) = R(28);
                    BL(0x8017795Cu, hle_fn_80179E60);
                    R(0) = 13;
                    gm_set_u32(R(28) + 24, R(0));
                    NV_R(25, gm_u32(R(28) + 1100));
                    R(3) = R(25);
                    BL(0x80177970u, hle_fn_80171400);
                    R(0) = 1;
                    gm_set_u32(R(25) + 20, R(0));
                    R(0) = 8;
                    gm_set_u32(R(28) + 20, R(0));
                } else {
                    R(0) = gm_u32(R(28) + 1112);
                    R(4) = 1;
                    R(3) = 19;
                    { uint32_t ea_ = (uint32_t)(D_802F5DC0); ctx->f[1].u = ld64(base, ea_); }
                    R(0) = R(0) ^ 0x80000000u;
                    gm_set_u32(R(1) + 20, R(0));
                    cr_cmp_s(ctx, 0, (int32_t)R(5), 3);
                    { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
                    gm_set_u32(R(28) + 1116, R(4));
                    FS(0, F(0) - F(1));
                    gm_set_u32(R(28) + 20, R(3));
                    STFS(R(28) + 1948, 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = gm_u32(R(28) + 4);
                        R(12) = gm_u32(R(3) + 20);
                        cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                        if (!CR_BIT(ctx, 2)) {
                            ctx->f[0].u = fctiw_bits(F(0), 1);
                            R(3) = 3;
                            { uint32_t ea_ = (uint32_t)(R(1) + 32); st64(base, ea_, ctx->f[0].u); }
                            R(4) = gm_u32(R(1) + 36);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x80177950u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        }
                    }
                }
                NV_R(25, 0);
                for (;;) {
                    R(3) = gm_u32(R(28) + 592);
                    R(4) = R(25);
                    LFS(1, D_802F5DA8_4);
                    R(5) = 0;
                    R(12) = gm_u32(R(3) + 0);
                    R(6) = 0;
                    FMR(2, 1);
                    R(7) = 0;
                    R(12) = gm_u32(R(12) + 48);
                    R(8) = 0;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x801779B4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    NV_R(25, R(25) + 1);
                    cr_cmp_s(ctx, 0, (int32_t)R(25), 8);
                    if (!CR_BIT(ctx, 0)) break;
                    GM_LOOP();
                }
            }
            break;
        }
        case 0x801779C4u: {
            R(0) = gm_u32(R(28) + 24);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = R(28) + R(0);
            R(3) = gm_u32(R(3) + 1048);
            R(0) = gm_u32(R(3) + 20);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
            if (!CR_BIT(ctx, 2)) {
                R(6) = gm_u32(R(28) + 568);
                R(3) = HB_TEXT_PANES;
                R(4) = gm_u32(R(3) + 8);
                R(5) = 1;
                R(3) = gm_u32(R(6) + 16);
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 60);
                ctx->ctr = R(12);
                { ctx->lr = 0x80177A04u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(0) = gm_u8(R(3) + 207);
                R(0) = R(0) & 0xFEu;
                gm_set_u8(R(3) + 207, R(0));
                R(3) = gm_u32(R(28) + 4);
                R(0) = gm_u32(R(3) + 24);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    R(0) = 37;
                    R(4) = HB_GROUP_PAIRS;
                    R(3) = 0;
                    ctx->ctr = R(0);
                    R(0) = R(0) | 0x0u;
                    for (;;) {
                        R(0) = gm_u32(R(4) + 0);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(R(4) + 4);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                            if (CR_BIT(ctx, 2)) break;
                        }
                        R(0) = gm_u32(R(4) + 8);
                        R(3) = R(3) + 1;
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(R(4) + 12);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                            if (CR_BIT(ctx, 2)) break;
                        }
                        R(4) = R(4) + 16;
                        R(3) = R(3) + 1;
                        ctx->ctr--;
                        if (ctx->ctr == 0) {
                            R(3) = 0xFFFFFFFFu;
                            break;
                        }
                        GM_LOOP();
                    }
                    gm_set_u32(R(28) + 24, R(3));
                } else {
                    R(0) = 37;
                    R(4) = HB_GROUP_PAIRS;
                    R(3) = 0;
                    ctx->ctr = R(0);
                    for (;;) {
                        R(0) = gm_u32(R(4) + 0);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(R(4) + 4);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                            if (CR_BIT(ctx, 2)) break;
                        }
                        R(0) = gm_u32(R(4) + 8);
                        R(3) = R(3) + 1;
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(R(4) + 12);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                            if (CR_BIT(ctx, 2)) break;
                        }
                        R(4) = R(4) + 16;
                        R(3) = R(3) + 1;
                        ctx->ctr--;
                        if (ctx->ctr == 0) {
                            R(3) = 0xFFFFFFFFu;
                            break;
                        }
                        GM_LOOP();
                    }
                    gm_set_u32(R(28) + 24, R(3));
                }
                R(0) = gm_u32(R(28) + 24);
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(3) = R(28) + R(0);
                NV_R(25, gm_u32(R(3) + 752));
                R(3) = R(25);
                BL(0x80177B00u, hle_fn_80171400);
                R(0) = 1;
                gm_set_u32(R(25) + 20, R(0));
                R(3) = 16;
                R(0) = gm_u32(R(28) + 24);
                gm_set_u32(R(28) + 20, R(3));
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(3) = gm_u32(R(28) + 4);
                R(4) = R(28) + R(0);
                R(4) = gm_u32(R(4) + 752);
                LFS(0, R(4) + 4);
                STFS(R(28) + 1948, 0);
                R(12) = gm_u32(R(3) + 20);
                cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                if (!CR_BIT(ctx, 2)) {
                    ctx->f[0].u = fctiw_bits(F(0), 1);
                    R(3) = 2;
                    { uint32_t ea_ = (uint32_t)(R(1) + 32); st64(base, ea_, ctx->f[0].u); }
                    R(4) = gm_u32(R(1) + 36);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80177B50u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
            break;
        }
        case 0x80177B54u: {
            R(0) = gm_u32(R(28) + 24);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = R(28) + R(0);
            R(3) = gm_u32(R(3) + 704);
            R(0) = gm_u32(R(3) + 20);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(28) + 1112);
                R(5) = 1;
                R(0) = gm_u32(R(28) + 184);
                R(4) = 19;
                R(3) = R(3) ^ 0x80000000u;
                gm_set_u32(R(1) + 28, R(3));
                { uint32_t ea_ = (uint32_t)(D_802F5DC0); ctx->f[1].u = ld64(base, ea_); }
                cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
                { uint32_t ea_ = (uint32_t)(R(1) + 24); ctx->f[0].u = ld64(base, ea_); }
                gm_set_u32(R(28) + 1116, R(5));
                FS(0, F(0) - F(1));
                gm_set_u8(R(28) + 154, R(5));
                gm_set_u32(R(28) + 20, R(4));
                STFS(R(28) + 1948, 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = gm_u32(R(28) + 4);
                    R(12) = gm_u32(R(3) + 20);
                    cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                    if (!CR_BIT(ctx, 2)) {
                        ctx->f[0].u = fctiw_bits(F(0), 1);
                        R(3) = 3;
                        { uint32_t ea_ = (uint32_t)(R(1) + 32); st64(base, ea_, ctx->f[0].u); }
                        R(4) = gm_u32(R(1) + 36);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80177BD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                }
            }
            break;
        }
        case 0x80177BD8u: {
            R(0) = gm_u32(R(28) + 0);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
            if (!CR_BIT(ctx, 1)) {
                R(0) = gm_u32(R(28) + 24);
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(3) = R(28) + R(0);
                NV_R(31, gm_u32(R(3) + 752));
            }
            R(0) = gm_u32(R(31) + 20);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
            if (CR_BIT(ctx, 2)) {
                LFS(0, R(31) + 12);
                LFS(1, R(31) + 4);
                R(0) = gm_u32(R(28) + 184);
                FS(1, F(1) - F(0));
                LFS(0, R(28) + 1948);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
                FS(30, F(1) / F(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(28) + 151);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (!CR_BIT(ctx, 2)) {
                        LFS(0, D_802F5DC0_18);
                        FS(0, F(0) * F(30));
                        ctx->f[0].u = fctiw_bits(F(0), 1);
                        { uint32_t ea_ = (uint32_t)(R(1) + 32); st64(base, ea_, ctx->f[0].u); }
                        R(3) = gm_u32(R(1) + 36);
                        R(3) = R(3) & 0xFFFFu;
                        BL(0x80177C7Cu, fn_801A1910);
                    }
                    FMR(1, 30);
                    BL(0x80177C84u, hle_fn_80174CC0);
                }
            } else {
                R(0) = gm_u32(R(28) + 184);
                R(3) = 17;
                gm_set_u32(R(28) + 20, R(3));
                cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(28) + 151);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = 0;
                        BL(0x80177C28u, fn_801A1910);
                    }
                    LFS(1, HB_GROUP_PAIRS_278);
                    BL(0x80177C30u, hle_fn_80174CC0);
                }
            }
            break;
        }
        case 0x80177C88u: {
            R(0) = gm_u32(R(28) + 184);
            R(3) = 18;
            gm_set_u32(R(28) + 20, R(3));
            cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
            if (!CR_BIT(ctx, 2)) {
                BL(0x80177CA0u, hle_fn_80174AF0);
                R(0) = gm_u8(R(28) + 151);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(28) + 1588;
                    BL(0x80177CB4u, fn_801A3420);
                    R(3) = gm_u32(R(28) + 1940);
                    R(4) = gm_u32(R(28) + 1944);
                    BL(0x80177CC0u, fn_801A0CA0);
                    R(3) = gm_u32(R(28) + 1580);
                    R(4) = gm_u32(R(28) + 1584);
                    BL(0x80177CCCu, fn_801A9AF0);
                    R(3) = gm_u16(R(28) + 1572);
                    BL(0x80177CD4u, fn_801A1910);
                    R(3) = gm_u16(R(28) + 1574);
                    BL(0x80177CDCu, fn_801A1920);
                    R(3) = gm_u16(R(28) + 1576);
                    BL(0x80177CE4u, fn_801A1930);
                }
                R(0) = 0;
                gm_set_u8(R(28) + 151, R(0));
            }
            R(0) = gm_u32(R(28) + 132);
            { uint32_t ea_ = (uint32_t)(D_802F5DC0); ctx->f[2].u = ld64(base, ea_); }
            R(0) = R(0) ^ 0x80000000u;
            gm_set_u32(R(1) + 20, R(0));
            LFS(0, D_802F5DC0_1C);
            { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[1].u = ld64(base, ea_); }
            FS(1, F(1) - F(2));
            FS(0, F(0) * F(1));
            ctx->f[0].u = fctiw_bits(F(0), 1);
            { uint32_t ea_ = (uint32_t)(R(1) + 32); st64(base, ea_, ctx->f[0].u); }
            R(3) = gm_u32(R(1) + 36);
            R(3) = R(3) & 0xFFu;
            BL(0x80177D20u, fn_801E3460);
            R(3) = 0;
            BL(0x80177D28u, WPADSaveConfig_801E1820);
            R(3) = gm_u32(R(28) + 700);
            BL(0x80177D30u, hle_fn_80173CA0);
            R(3) = gm_u32(R(28) + 700);
            BL(0x80177D38u, hle_fn_80173F20);
            NV_R(25, R(28));
            NV_R(26, 0);
            for (;;) {
                R(3) = gm_u32(R(25) + 684);
                BL(0x80177D48u, hle_fn_801738F0);
                R(3) = gm_u32(R(25) + 684);
                BL(0x80177D50u, hle_fn_80173290);
                NV_R(26, R(26) + 1);
                NV_R(25, R(25) + 4);
                cr_cmp_s(ctx, 0, (int32_t)R(26), 4);
                if (!CR_BIT(ctx, 0)) break;
                GM_LOOP();
            }
            R(0) = gm_u32(R(28) + 184);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
            if (!CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(28) + 4);
                R(12) = gm_u32(R(3) + 20);
                cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = 4;
                    R(4) = 0;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80177D8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
            }
            R(3) = 0;
            R(8) = 0;
            R(4) = 37;
            R(0) = 37;
            R(5) = 37;
            for (;;) {
                R(10) = HB_GROUP_PAIRS;
                R(7) = R(3) + 31;
                R(9) = 0;
                ctx->ctr = R(5);
                for (;;) {
                    R(6) = gm_u32(R(10) + 0);
                    cr_cmp_s(ctx, 0, (int32_t)R(7), (int32_t)R(6));
                    if (CR_BIT(ctx, 2)) {
                        R(6) = gm_u32(R(10) + 4);
                        cr_cmp_s(ctx, 0, (int32_t)R(6), 17);
                        if (CR_BIT(ctx, 2)) break;
                    }
                    R(6) = gm_u32(R(10) + 8);
                    R(9) = R(9) + 1;
                    cr_cmp_s(ctx, 0, (int32_t)R(7), (int32_t)R(6));
                    if (CR_BIT(ctx, 2)) {
                        R(6) = gm_u32(R(10) + 12);
                        cr_cmp_s(ctx, 0, (int32_t)R(6), 17);
                        if (CR_BIT(ctx, 2)) break;
                    }
                    R(10) = R(10) + 16;
                    R(9) = R(9) + 1;
                    ctx->ctr--;
                    if (ctx->ctr == 0) {
                        R(9) = 0xFFFFFFFFu;
                        break;
                    }
                    GM_LOOP();
                }
                R(6) = rotl32(R(9), 2) & 0xFFFFFFFCu;
                R(10) = HB_GROUP_PAIRS;
                R(6) = R(28) + R(6);
                R(7) = R(3) + 31;
                R(6) = gm_u32(R(6) + 752);
                R(9) = 0;
                gm_set_u32(R(6) + 20, R(8));
                ctx->ctr = R(4);
                R(0) = R(0) | 0x0u;
                for (;;) {
                    R(6) = gm_u32(R(10) + 0);
                    cr_cmp_s(ctx, 0, (int32_t)R(7), (int32_t)R(6));
                    if (CR_BIT(ctx, 2)) {
                        R(6) = gm_u32(R(10) + 4);
                        cr_cmp_s(ctx, 0, (int32_t)R(6), 18);
                        if (CR_BIT(ctx, 2)) break;
                    }
                    R(6) = gm_u32(R(10) + 8);
                    R(9) = R(9) + 1;
                    cr_cmp_s(ctx, 0, (int32_t)R(7), (int32_t)R(6));
                    if (CR_BIT(ctx, 2)) {
                        R(6) = gm_u32(R(10) + 12);
                        cr_cmp_s(ctx, 0, (int32_t)R(6), 18);
                        if (CR_BIT(ctx, 2)) break;
                    }
                    R(10) = R(10) + 16;
                    R(9) = R(9) + 1;
                    ctx->ctr--;
                    if (ctx->ctr == 0) {
                        R(9) = 0xFFFFFFFFu;
                        break;
                    }
                    GM_LOOP();
                }
                R(6) = rotl32(R(9), 2) & 0xFFFFFFFCu;
                R(10) = HB_GROUP_PAIRS;
                R(6) = R(28) + R(6);
                R(7) = R(3) + 31;
                R(6) = gm_u32(R(6) + 752);
                R(9) = 0;
                gm_set_u32(R(6) + 20, R(8));
                ctx->ctr = R(0);
                R(0) = R(0) | 0x0u;
                for (;;) {
                    R(6) = gm_u32(R(10) + 0);
                    cr_cmp_s(ctx, 0, (int32_t)R(7), (int32_t)R(6));
                    if (CR_BIT(ctx, 2)) {
                        R(6) = gm_u32(R(10) + 4);
                        cr_cmp_s(ctx, 0, (int32_t)R(6), 15);
                        if (CR_BIT(ctx, 2)) break;
                    }
                    R(6) = gm_u32(R(10) + 8);
                    R(9) = R(9) + 1;
                    cr_cmp_s(ctx, 0, (int32_t)R(7), (int32_t)R(6));
                    if (CR_BIT(ctx, 2)) {
                        R(6) = gm_u32(R(10) + 12);
                        cr_cmp_s(ctx, 0, (int32_t)R(6), 15);
                        if (CR_BIT(ctx, 2)) break;
                    }
                    R(10) = R(10) + 16;
                    R(9) = R(9) + 1;
                    ctx->ctr--;
                    if (ctx->ctr == 0) {
                        R(9) = 0xFFFFFFFFu;
                        break;
                    }
                    GM_LOOP();
                }
                R(6) = rotl32(R(9), 2) & 0xFFFFFFFCu;
                R(3) = R(3) + 1;
                R(6) = R(28) + R(6);
                R(6) = gm_u32(R(6) + 752);
                cr_cmp_s(ctx, 0, (int32_t)R(3), 4);
                gm_set_u32(R(6) + 20, R(8));
                if (!CR_BIT(ctx, 0)) break;
                GM_LOOP();
            }
            R(0) = 0;
            gm_set_u8(R(28) + 148, R(0));
            break;
        }
        case 0x80177F04u: {
            R(0) = 2;
            gm_set_u32(R(28) + 20, R(0));
            break;
        }
        case 0x80177F10u: {
            R(0) = gm_u8(R(28) + 149);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(28);
                R(4) = R(29);
                BL(0x80177F28u, hle_fn_80176740);
                R(0) = 0;
                gm_set_u8(R(28) + 149, R(0));
            }
            R(0) = gm_u8(R(28) + 150);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(28);
                BL(0x80177F44u, hle_fn_80176410);
                BL(0x80177F48u, WPADIsMotorEnabled_801E15F0);
                R(0) = (uint32_t)-(int32_t)R(3);
                R(0) = R(0) |R(3);
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                gm_set_u8(R(28) + 140, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = 37;
                    R(4) = HB_GROUP_PAIRS;
                    R(3) = 0;
                    ctx->ctr = R(0);
                    R(0) = R(0) | 0x0u;
                    for (;;) {
                        R(0) = gm_u32(R(4) + 0);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 13);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(R(4) + 4);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 8);
                            if (CR_BIT(ctx, 2)) break;
                        }
                        R(0) = gm_u32(R(4) + 8);
                        R(3) = R(3) + 1;
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 13);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(R(4) + 12);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 8);
                            if (CR_BIT(ctx, 2)) break;
                        }
                        R(4) = R(4) + 16;
                        R(3) = R(3) + 1;
                        ctx->ctr--;
                        if (ctx->ctr == 0) {
                            R(3) = 0xFFFFFFFFu;
                            break;
                        }
                        GM_LOOP();
                    }
                    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                    R(3) = R(28) + R(0);
                    NV_R(25, gm_u32(R(3) + 752));
                    R(3) = R(25);
                    BL(0x801780C8u, hle_fn_80171400);
                    R(0) = 37;
                    R(3) = 1;
                    gm_set_u32(R(25) + 20, R(3));
                    R(4) = HB_GROUP_PAIRS;
                    R(3) = 0;
                    ctx->ctr = R(0);
                    for (;;) {
                        R(0) = gm_u32(R(4) + 0);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 14);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(R(4) + 4);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 6);
                            if (CR_BIT(ctx, 2)) break;
                        }
                        R(0) = gm_u32(R(4) + 8);
                        R(3) = R(3) + 1;
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 14);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(R(4) + 12);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 6);
                            if (CR_BIT(ctx, 2)) break;
                        }
                        R(4) = R(4) + 16;
                        R(3) = R(3) + 1;
                        ctx->ctr--;
                        if (ctx->ctr == 0) {
                            R(3) = 0xFFFFFFFFu;
                            break;
                        }
                        GM_LOOP();
                    }
                    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                    R(3) = R(28) + R(0);
                    NV_R(25, gm_u32(R(3) + 752));
                    R(3) = R(25);
                    BL(0x80178140u, hle_fn_80171400);
                    R(0) = 1;
                    gm_set_u32(R(25) + 20, R(0));
                } else {
                    R(0) = 37;
                    R(4) = HB_GROUP_PAIRS;
                    R(3) = 0;
                    ctx->ctr = R(0);
                    R(0) = R(0) | 0x0u;
                    for (;;) {
                        R(0) = gm_u32(R(4) + 0);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 13);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(R(4) + 4);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 6);
                            if (CR_BIT(ctx, 2)) break;
                        }
                        R(0) = gm_u32(R(4) + 8);
                        R(3) = R(3) + 1;
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 13);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(R(4) + 12);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 6);
                            if (CR_BIT(ctx, 2)) break;
                        }
                        R(4) = R(4) + 16;
                        R(3) = R(3) + 1;
                        ctx->ctr--;
                        if (ctx->ctr == 0) {
                            R(3) = 0xFFFFFFFFu;
                            break;
                        }
                        GM_LOOP();
                    }
                    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                    R(3) = R(28) + R(0);
                    NV_R(25, gm_u32(R(3) + 752));
                    R(3) = R(25);
                    BL(0x80177FD0u, hle_fn_80171400);
                    R(0) = 37;
                    R(3) = 1;
                    gm_set_u32(R(25) + 20, R(3));
                    R(4) = HB_GROUP_PAIRS;
                    R(3) = 0;
                    ctx->ctr = R(0);
                    for (;;) {
                        R(0) = gm_u32(R(4) + 0);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 14);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(R(4) + 4);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 8);
                            if (CR_BIT(ctx, 2)) break;
                        }
                        R(0) = gm_u32(R(4) + 8);
                        R(3) = R(3) + 1;
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 14);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(R(4) + 12);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 8);
                            if (CR_BIT(ctx, 2)) break;
                        }
                        R(4) = R(4) + 16;
                        R(3) = R(3) + 1;
                        ctx->ctr--;
                        if (ctx->ctr == 0) {
                            R(3) = 0xFFFFFFFFu;
                            break;
                        }
                        GM_LOOP();
                    }
                    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                    R(3) = R(28) + R(0);
                    NV_R(25, gm_u32(R(3) + 752));
                    R(3) = R(25);
                    BL(0x80178048u, hle_fn_80171400);
                    R(0) = 1;
                    gm_set_u32(R(25) + 20, R(0));
                }
                R(0) = 0;
                gm_set_u8(R(28) + 150, R(0));
            }
            R(4) = gm_u32(R(28) + 1116);
            cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
            int go5 = 0;
            if (!CR_BIT(ctx, 2)) {
                go5 = 1;
            } else {
                R(3) = gm_u32(R(28) + 1108);
                R(0) = gm_u32(R(28) + 1112);
                cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                if (!CR_BIT(ctx, 2)) {
                    go5 = 1;
                } else {
                    R(0) = 1;
                }
            }
            if (go5) {
                cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = 0;
                } else {
                    R(0) = gm_u32(R(28) + 1108);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = 0;
                    } else {
                        R(0) = 1;
                    }
                }
            }
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(4) = gm_u32(R(28) + 1108);
                R(3) = gm_u32(R(28) + 1112);
                R(0) = gm_u32(R(28) + 184);
                R(3) = R(3) - R(4);
                { uint32_t ea_ = (uint32_t)(D_802F5DC0); ctx->f[2].u = ld64(base, ea_); }
                R(3) = R(3) ^ 0x80000000u;
                gm_set_u32(R(1) + 28, R(3));
                LFS(0, R(28) + 1948);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
                { uint32_t ea_ = (uint32_t)(R(1) + 24); ctx->f[1].u = ld64(base, ea_); }
                FS(1, F(1) - F(2));
                FS(30, F(1) / F(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(28) + 151);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (!CR_BIT(ctx, 2)) {
                        LFS(0, D_802F5DC0_18);
                        FS(0, F(0) * F(30));
                        ctx->f[0].u = fctiw_bits(F(0), 1);
                        { uint32_t ea_ = (uint32_t)(R(1) + 32); st64(base, ea_, ctx->f[0].u); }
                        R(3) = gm_u32(R(1) + 36);
                        R(3) = R(3) & 0xFFFFu;
                        BL(0x80178314u, fn_801A1910);
                    }
                    FMR(1, 30);
                    BL(0x8017831Cu, hle_fn_80174CC0);
                }
            } else {
                R(0) = gm_u8(R(28) + 152);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                int go6 = 0;
                if (CR_BIT(ctx, 2)) {
                    go6 = 1;
                } else {
                    R(0) = gm_u8(R(28) + 146);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = gm_u32(R(28) + 524);
                        BL(0x801781BCu, fn_801DFAF0);
                        R(0) = 0;
                        gm_set_u8(R(28) + 152, R(0));
                        go6 = 1;
                    }
                }
                if (go6) {
                    R(0) = gm_u8(R(28) + 153);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = gm_u32(R(28) + 1068);
                        BL(0x801781D8u, hle_fn_80171400);
                        R(3) = gm_u32(R(28) + 1068);
                        NV_R(27, 0);
                        R(5) = 1;
                        gm_set_u32(R(3) + 20, R(27));
                        R(3) = gm_u32(R(28) + 568);
                        R(4) = gm_u32(HB_TEXT_PANES);
                        R(3) = gm_u32(R(3) + 16);
                        R(12) = gm_u32(R(3) + 0);
                        R(12) = gm_u32(R(12) + 60);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80178204u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(0) = gm_u8(R(3) + 207);
                        R(4) = HB_TEXT_PANES;
                        R(5) = 1;
                        R(0) = R(0) & 0xFEu;
                        gm_set_u8(R(3) + 207, R(0));
                        R(3) = gm_u32(R(28) + 568);
                        R(4) = gm_u32(R(4) + 4);
                        R(3) = gm_u32(R(3) + 16);
                        R(12) = gm_u32(R(3) + 0);
                        R(12) = gm_u32(R(12) + 60);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80178234u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(0) = gm_u8(R(3) + 207);
                        R(0) = R(0) & 0xFEu;
                        gm_set_u8(R(3) + 207, R(0));
                        R(3) = gm_u32(R(28) + 1104);
                        R(0) = gm_u32(R(3) + 20);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                        if (CR_BIT(ctx, 2)) {
                            BL(0x80178254u, hle_fn_80171400);
                            R(3) = gm_u32(R(28) + 1104);
                            gm_set_u32(R(3) + 20, R(27));
                        }
                    }
                    R(0) = gm_u32(R(28) + 1560);
                    R(3) = 17;
                    gm_set_u32(R(28) + 20, R(3));
                    R(3) = 0;
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = 1;
                    } else {
                        R(0) = gm_u8(R(28) + 1120);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (CR_BIT(ctx, 2)) R(3) = 1;
                    }
                    BL(0x80178288u, fn_801BDE50);
                    BL(0x8017828Cu, fn_801BDCB0);
                    R(0) = gm_u32(R(28) + 184);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = gm_u8(R(28) + 151);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(3) = 0;
                            BL(0x801782ACu, fn_801A1910);
                        }
                        LFS(1, HB_GROUP_PAIRS_278);
                        BL(0x801782B4u, hle_fn_80174CC0);
                    }
                }
            }
            break;
        }
        case 0x8017831Cu: {
            break;
        }
        default: ppc_call_indirect(ctx, base, ctx->ctr); return;     /* (outside the table) */
        }
    }
    R(5) = gm_u32(R(28) + 108);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(28) + 20);
        R(4) = 1;
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
        } else {
            R(3) = gm_u32(R(28) + 1096);
            R(0) = gm_u32(R(3) + 20);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
            if (CR_BIT(ctx, 2)) {
                R(4) = 0;
            } else {
                R(3) = gm_u32(R(28) + 1060);
                R(0) = gm_u32(R(3) + 20);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                if (CR_BIT(ctx, 2)) R(4) = 0;
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(28) + 116);
                cr_cmp_s(ctx, 0, (int32_t)R(5), (int32_t)R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
                    R(3) = R(28) + R(0);
                    NV_R(25, gm_u32(R(3) + 1048));
                    R(3) = R(25);
                    BL(0x8017838Cu, hle_fn_80171400);
                    R(0) = 1;
                    gm_set_u32(R(25) + 20, R(0));
                    R(0) = gm_u32(R(28) + 108);
                    gm_set_u32(R(28) + 116, R(0));
                }
            }
            R(0) = 0;
            gm_set_u32(R(28) + 108, R(0));
        }
    }
    R(3) = gm_u32(R(28) + 112);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(4) = 37;
        R(5) = HB_GROUP_PAIRS;
        R(0) = 1;
        R(8) = 0;
        ctx->ctr = R(4);
        R(0) = R(0) | 0x0u;
        for (;;) {
            R(4) = gm_u32(R(5) + 0);
            cr_cmp_s(ctx, 0, (int32_t)R(4), 4);
            if (CR_BIT(ctx, 2)) {
                R(4) = gm_u32(R(5) + 4);
                cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
                if (CR_BIT(ctx, 2)) break;
            }
            R(4) = gm_u32(R(5) + 8);
            R(8) = R(8) + 1;
            cr_cmp_s(ctx, 0, (int32_t)R(4), 4);
            if (CR_BIT(ctx, 2)) {
                R(4) = gm_u32(R(5) + 12);
                cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
                if (CR_BIT(ctx, 2)) break;
            }
            R(5) = R(5) + 16;
            R(8) = R(8) + 1;
            ctx->ctr--;
            if (ctx->ctr == 0) {
                R(8) = 0xFFFFFFFFu;
                break;
            }
            GM_LOOP();
        }
        R(4) = 37;
        R(5) = HB_GROUP_PAIRS;
        R(7) = 0;
        ctx->ctr = R(4);
        R(0) = R(0) | 0x0u;
        for (;;) {
            R(4) = gm_u32(R(5) + 0);
            cr_cmp_s(ctx, 0, (int32_t)R(4), 5);
            if (CR_BIT(ctx, 2)) {
                R(4) = gm_u32(R(5) + 4);
                cr_cmp_s(ctx, 0, (int32_t)R(4), 3);
                if (CR_BIT(ctx, 2)) break;
            }
            R(4) = gm_u32(R(5) + 8);
            R(7) = R(7) + 1;
            cr_cmp_s(ctx, 0, (int32_t)R(4), 5);
            if (CR_BIT(ctx, 2)) {
                R(4) = gm_u32(R(5) + 12);
                cr_cmp_s(ctx, 0, (int32_t)R(4), 3);
                if (CR_BIT(ctx, 2)) break;
            }
            R(5) = R(5) + 16;
            R(7) = R(7) + 1;
            ctx->ctr--;
            if (ctx->ctr == 0) {
                R(7) = 0xFFFFFFFFu;
                break;
            }
            GM_LOOP();
        }
        R(4) = 37;
        R(5) = HB_GROUP_PAIRS;
        R(6) = 0;
        ctx->ctr = R(4);
        R(0) = R(0) | 0x0u;
        for (;;) {
            R(4) = gm_u32(R(5) + 0);
            cr_cmp_s(ctx, 0, (int32_t)R(4), 4);
            if (CR_BIT(ctx, 2)) {
                R(4) = gm_u32(R(5) + 4);
                cr_cmp_s(ctx, 0, (int32_t)R(4), 19);
                if (CR_BIT(ctx, 2)) break;
            }
            R(4) = gm_u32(R(5) + 8);
            R(6) = R(6) + 1;
            cr_cmp_s(ctx, 0, (int32_t)R(4), 4);
            if (CR_BIT(ctx, 2)) {
                R(4) = gm_u32(R(5) + 12);
                cr_cmp_s(ctx, 0, (int32_t)R(4), 19);
                if (CR_BIT(ctx, 2)) break;
            }
            R(5) = R(5) + 16;
            R(6) = R(6) + 1;
            ctx->ctr--;
            if (ctx->ctr == 0) {
                R(6) = 0xFFFFFFFFu;
                break;
            }
            GM_LOOP();
        }
        R(4) = 37;
        R(9) = HB_GROUP_PAIRS;
        R(5) = 0;
        ctx->ctr = R(4);
        R(0) = R(0) | 0x0u;
        for (;;) {
            R(4) = gm_u32(R(9) + 0);
            cr_cmp_s(ctx, 0, (int32_t)R(4), 5);
            if (CR_BIT(ctx, 2)) {
                R(4) = gm_u32(R(9) + 4);
                cr_cmp_s(ctx, 0, (int32_t)R(4), 20);
                if (CR_BIT(ctx, 2)) break;
            }
            R(4) = gm_u32(R(9) + 8);
            R(5) = R(5) + 1;
            cr_cmp_s(ctx, 0, (int32_t)R(4), 5);
            if (CR_BIT(ctx, 2)) {
                R(4) = gm_u32(R(9) + 12);
                cr_cmp_s(ctx, 0, (int32_t)R(4), 20);
                if (CR_BIT(ctx, 2)) break;
            }
            R(9) = R(9) + 16;
            R(5) = R(5) + 1;
            ctx->ctr--;
            if (ctx->ctr == 0) {
                R(5) = 0xFFFFFFFFu;
                break;
            }
            GM_LOOP();
        }
        R(4) = gm_u32(R(28) + 20);
        cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
        if (!CR_BIT(ctx, 2)) {
            R(0) = 0;
        } else {
            R(4) = rotl32(R(8), 2) & 0xFFFFFFFCu;
            R(4) = R(28) + R(4);
            R(4) = gm_u32(R(4) + 752);
            R(4) = gm_u32(R(4) + 20);
            cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
            if (CR_BIT(ctx, 2)) {
                R(0) = 0;
            } else {
                R(4) = rotl32(R(7), 2) & 0xFFFFFFFCu;
                R(4) = R(28) + R(4);
                R(4) = gm_u32(R(4) + 752);
                R(4) = gm_u32(R(4) + 20);
                cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
                if (CR_BIT(ctx, 2)) {
                    R(0) = 0;
                } else {
                    R(4) = rotl32(R(6), 2) & 0xFFFFFFFCu;
                    R(4) = R(28) + R(4);
                    R(4) = gm_u32(R(4) + 752);
                    R(4) = gm_u32(R(4) + 20);
                    cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = 0;
                    } else {
                        R(4) = rotl32(R(5), 2) & 0xFFFFFFFCu;
                        R(4) = R(28) + R(4);
                        R(4) = gm_u32(R(4) + 752);
                        R(4) = gm_u32(R(4) + 20);
                        cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
                        if (CR_BIT(ctx, 2)) R(0) = 0;
                    }
                }
            }
        }
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(28) + 120);
                cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                    R(3) = R(28) + R(0);
                    NV_R(25, gm_u32(R(3) + 752));
                    R(3) = R(25);
                    BL(0x801785D4u, hle_fn_80171400);
                    R(0) = 1;
                    gm_set_u32(R(25) + 20, R(0));
                    R(0) = gm_u32(R(28) + 112);
                    gm_set_u32(R(28) + 120, R(0));
                }
            }
            R(0) = 0;
            gm_set_u32(R(28) + 112, R(0));
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(28);
        R(4) = R(29);
        BL(0x80178600u, hle_fn_80178C50);
    }
    R(3) = gm_u32(R(28) + 568);
    R(4) = 0;
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 44);
    ctx->ctr = R(12);
    { ctx->lr = 0x80178618u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(28) + 568);
    R(4) = R(28) + 600;
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 36);
    ctx->ctr = R(12);
    { ctx->lr = 0x80178630u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(28) + 4);
    R(0) = gm_u32(R(3) + 32);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        NV_R(25, R(28));
        NV_R(26, 0);
        for (;;) {
            R(3) = gm_u32(R(25) + 572);
            R(4) = R(28) + 600;
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 36);
            ctx->ctr = R(12);
            { ctx->lr = 0x80178660u; ppc_call_indirect(ctx, base, ctx->ctr); }
            NV_R(26, R(26) + 1);
            NV_R(25, R(25) + 4);
            cr_cmp_s(ctx, 0, (int32_t)R(26), 4);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
    }
    R(3) = gm_u32(R(28) + 104);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
    if (!CR_BIT(ctx, 1)) {
        R(0) = R(3) + 1;
        gm_set_u32(R(28) + 104, R(0));
    }
    R(11) = R(1) + 80;
}

/* 0x801786B0 fn_801786B0 (by use) - HomeButton: a controller's battery panes from the answer
   called by: hb_update_controllers */
static void hb_set_battery(GM_CTX) {
    I2_FN(0x801786B0u);
    R(6) = (int32_t)R(4) * 24;
    R(0) = rotl32(R(4), 4) & 0xFFFFFFF0u;
    R(5) = HB_BATTERY_PANES;
    NV_R(30, R(3));
    NV_R(31, R(4));
    NV_R(29, R(5) + R(0));
    NV_R(28, R(3) + R(6));
    NV_R(27, 0);
    for (;;) {
        R(0) = gm_u8(R(28) + 448);
        cr_cmp_s(ctx, 0, (int32_t)R(27), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) {
            R(3) = gm_u32(R(30) + 568);
            R(5) = 1;
            R(4) = gm_u32(R(29) + 0);
            R(3) = gm_u32(R(3) + 16);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 60);
            ctx->ctr = R(12);
            { ctx->lr = 0x80178748u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(3) + 207);
            R(0) = R(0) & 0xFEu;
            gm_set_u8(R(3) + 207, R(0));
        } else {
            R(3) = gm_u32(R(30) + 568);
            R(5) = 1;
            R(4) = gm_u32(R(29) + 0);
            R(3) = gm_u32(R(3) + 16);
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 60);
            ctx->ctr = R(12);
            { ctx->lr = 0x80178714u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(0) = gm_u8(R(3) + 207);
            R(0) = R(0) & 0xFEu;
            R(0) = R(0) | 0x1u;
            gm_set_u8(R(3) + 207, R(0));
        }
        NV_R(27, R(27) + 1);
        NV_R(29, R(29) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(27), 4);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(0) = gm_u8(R(28) + 448);
    cr_cmp_u(ctx, 0, R(0), 0x2u);
    if (!CR_BIT(ctx, 0)) {
        R(0) = 37;
        R(5) = HB_GROUP_PAIRS;
        R(3) = R(31) + 31;
        R(4) = 0;
        ctx->ctr = R(0);
        R(0) = R(0) | 0x0u;
        for (;;) {
            R(0) = gm_u32(R(5) + 0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(5) + 4);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 17);
                if (CR_BIT(ctx, 2)) break;
            }
            R(0) = gm_u32(R(5) + 8);
            R(4) = R(4) + 1;
            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(5) + 12);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 17);
                if (CR_BIT(ctx, 2)) break;
            }
            R(5) = R(5) + 16;
            R(4) = R(4) + 1;
            ctx->ctr--;
            if (ctx->ctr == 0) {
                R(4) = 0xFFFFFFFFu;
                break;
            }
            GM_LOOP();
        }
        R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        R(3) = R(30) + R(0);
        NV_R(29, gm_u32(R(3) + 752));
        R(3) = R(29);
        BL(0x80178870u, hle_fn_80171400);
        R(0) = 1;
        gm_set_u32(R(29) + 20, R(0));
    } else {
        R(0) = 37;
        R(5) = HB_GROUP_PAIRS;
        R(3) = R(31) + 31;
        R(4) = 0;
        ctx->ctr = R(0);
        for (;;) {
            R(0) = gm_u32(R(5) + 0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(5) + 4);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 21);
                if (CR_BIT(ctx, 2)) break;
            }
            R(0) = gm_u32(R(5) + 8);
            R(4) = R(4) + 1;
            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(5) + 12);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 21);
                if (CR_BIT(ctx, 2)) break;
            }
            R(5) = R(5) + 16;
            R(4) = R(4) + 1;
            ctx->ctr--;
            if (ctx->ctr == 0) {
                R(4) = 0xFFFFFFFFu;
                break;
            }
            GM_LOOP();
        }
        R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        R(3) = R(30) + R(0);
        NV_R(29, gm_u32(R(3) + 752));
        R(3) = R(29);
        BL(0x801787E8u, hle_fn_80171400);
        R(0) = 1;
        gm_set_u32(R(29) + 20, R(0));
    }
    R(0) = gm_u32(R(30) + 124);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 100);
    if (CR_BIT(ctx, 0)) {
        R(0) = 0;
        gm_set_u32(R(30) + 124, R(0));
    }
    R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
    R(3) = R(30) + R(0);
    R(3) = gm_u32(R(3) + 684);
    BL(0x8017889Cu, hle_fn_80173A10);
    R(11) = R(1) + 32;
}

/* 0x801788C0 fn_801788C0 (by use) - HomeButton::draw: the layout, then the pointers' layouts, last the fade
   called by: hbm_draw */
static void hb_draw(GM_CTX) {
    I2_FN(0x801788C0u);
    NV_R(29, R(3));
    BL(0x801788E0u, hle_fn_80175170);
    R(3) = gm_u32(R(29) + 568);
    R(4) = R(29) + 600;
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x801788F8u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(3) = gm_u32(R(29) + 4);
    R(0) = gm_u32(R(3) + 32);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        NV_R(31, R(29) + 12);
        NV_R(30, 3);
        for (;;) {
            R(3) = gm_u32(R(31) + 572);
            R(4) = R(29) + 600;
            R(12) = gm_u32(R(3) + 0);
            R(12) = gm_u32(R(12) + 40);
            ctx->ctr = R(12);
            { ctx->lr = 0x80178928u; ppc_call_indirect(ctx, base, ctx->ctr); }
            { uint32_t a_ = R(30); R(30) = a_ + 0xFFFFFFFFu; ctx->xer_ca = R(30) < a_; }
            CR0(ctx, R(30));
            NV_R(31, R(31) - 4);
            if (CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
    }
    R(4) = gm_u32(R(29) + 1108);
    R(0) = gm_u32(R(29) + 1112);
    R(3) = rotl32(R(4), 8) & 0xFFFFFF00u;
    R(3) = R(3) - R(4);
    R(0) = divw((int32_t)R(3), (int32_t)R(0));
    NV_R(31, R(0) & 0xFFu);
    BL(0x80178950u, hle_fn_80175170);
    R(0) = gm_u8(R(29) + 1120);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = 0;
        gm_set_u32(R(1) + 12, R(0));
        gm_set_u8(R(1) + 15, R(31));
        R(0) = gm_u32(R(1) + 12);
    } else {
        R(4) = gm_u8(R(29) + 1121);
        R(3) = gm_u8(R(29) + 1122);
        R(0) = gm_u8(R(29) + 1123);
        gm_set_u8(R(1) + 8, R(4));
        gm_set_u8(R(1) + 9, R(3));
        gm_set_u8(R(1) + 10, R(0));
        gm_set_u8(R(1) + 11, R(31));
        R(0) = gm_u32(R(1) + 8);
    }
    gm_set_u32(R(1) + 16, R(0));
    R(4) = R(1) + 16;
    R(3) = 1;
    BL(0x801789A0u, GXSetTevColor_801C8430);
    R(3) = 128;
    R(4) = 0;
    R(5) = 4;
    BL(0x801789B0u, GXBegin_801C5570);
    R(5) = 0x802F0000u;
    R(4) = 0xCC010000u;
    LFS(0, D_802F5DA8);
    R(3) = 0x802F0000u;
    STFS(R(4) - 32768, 0);
    LFS(0, D_802F5DA8);
    STFS(R(4) - 32768, 0);
    LFS(0, D_802F5DA8);
    STFS(R(4) - 32768, 0);
    LFS(0, D_802F5DE0);
    STFS(R(4) - 32768, 0);
    LFS(0, D_802F5DE0);
    STFS(R(4) - 32768, 0);
    LFS(0, D_802F5DE0);
    STFS(R(4) - 32768, 0);
    LFS(0, D_802F5DE0);
    STFS(R(4) - 32768, 0);
    LFS(0, D_802F5DA8);
    STFS(R(4) - 32768, 0);
}

/* 0x80178A20 fn_80178A20 (by use) - the alarm 400 ms after a connection: the Remote's own connect sound
   called by: hb_connect_sound_alarm, hb_update_controllers */
static void hb_connect_sound_alarm(GM_CTX) {
    I2_FN(0x80178A20u);
    BL(0x80178A40u, hle_fn_801ABA80);
    R(4) = 0x80370000u;
    NV_R(29, rotl32(R(3), 16) & 0xFFFFu);
    NV_R(30, gm_u32(HBM_INSTANCE));
    NV_R(28, R(3) & 0xFFFFu);
    R(3) = R(29);
    BL(0x80178A58u, fn_801E1DD0);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = rotl32(R(29), 2) & 0xFFFFFFFCu;
        NV_R(31, R(30) + R(0));
        R(3) = gm_u32(R(31) + 684);
        BL(0x80178A70u, hle_fn_80173860);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(31) + 684);
            R(4) = R(28);
            BL(0x80178AE4u, hle_fn_80173510);
            return;
        }
    }
    R(4) = (int32_t)R(29) * 48;
    R(3) = rotl32(R(29), 16) & 0xFFFF0000u;
    R(0) = R(29) + 2;
    R(5) = R(30) + R(4);
    NV_R(30, R(5) + 1320);
    R(4) = R(3) |R(0);
    R(3) = R(30);
    BL(0x80178A98u, hle_fn_801ABA70);
    R(3) = R(30);
    BL(0x80178AA0u, hle_fn_801AB640);
    R(4) = 0x80000000u;
    R(0) = gm_u32(OS_BUS_CLOCK);
    R(3) = 0x10620000u;
    R(4) = R(3) + 19923;
    R(7) = FN_80178A20;
    R(0) = rotl32(R(0), 30) & 0x3FFFFFFFu;
    R(3) = R(30);
    R(0) = ((uint64_t)R(4) * R(0)) >> 32;
    R(5) = 0;
    R(0) = rotl32(R(0), 26) & 0x3FFFFFFu;
    R(6) = (int32_t)R(0) * 50;
    BL(0x80178AD4u, OSSetAlarm_801AB540);
}

/* 0x80178B10 fn_80178B10 (by use) - the alarm that stops a Remote's rumble
   called by: hb_update_controllers */
static void hb_stop_motor_alarm(GM_CTX) {
    I2_FN(0x80178B10u);
    BL(0x80178B20u, hle_fn_801ABA80);
    BL(0x80178B24u, hle_fn_801738F0);
}

/* 0x80178B40 fn_80178B40 (by use) - the alarm that starts the simple pairing once every Remote is gone
   called by: hb_calc, hb_simple_sync_alarm, hb_start_black_out */
static void hb_simple_sync_alarm(GM_CTX) {
    I2_FN(0x80178B40u);
    R(4) = 0x80370000u;
    NV_R(31, gm_u32(HBM_INSTANCE));
    BL(0x80178B64u, hle_fn_801ABA80);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(30, R(3));
    NV_R(29, 0);
    if (!CR_BIT(ctx, 2)) {
        BL(0x80178B94u, fn_801DFAD0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) NV_R(29, 1);
    } else {
        BL(0x80178B78u, fn_801DFAC0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = 1;
            gm_set_u8(R(31) + 145, R(0));
            NV_R(29, 1);
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(31) + 1512;
        BL(0x80178BB0u, hle_fn_801AB640);
        R(4) = R(30);
        R(3) = R(31) + 1512;
        BL(0x80178BBCu, hle_fn_801ABA70);
        R(4) = 0x80000000u;
        R(0) = gm_u32(OS_BUS_CLOCK);
        R(3) = 0x10620000u;
        R(4) = R(3) + 19923;
        R(7) = FN_80178B40;
        R(0) = rotl32(R(0), 30) & 0x3FFFFFFFu;
        R(3) = R(31) + 1512;
        R(0) = ((uint64_t)R(4) * R(0)) >> 32;
        R(5) = 0;
        R(0) = rotl32(R(0), 26) & 0x3FFFFFFu;
        R(6) = (int32_t)R(0) * 100;
        BL(0x80178BF0u, OSSetAlarm_801AB540);
    }
}

/* 0x80178C10 fn_80178C10 (by use) - the simple pairing's callback: how it ended
   called by: hb_calc */
static void hb_simple_sync_cb(GM_CTX) {
    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
    if (CR_BIT(ctx, 2)) {
        R(5) = 0x80370000u;
        R(0) = 1;
        R(5) = gm_u32(HBM_INSTANCE);
        gm_set_u8(R(5) + 146, R(0));
    }
    R(5) = 0x80370000u;
    R(5) = gm_u32(HBM_INSTANCE);
    R(12) = gm_u32(R(5) + 524);
    cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
    if (!CR_BIT(ctx, 2)) {
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x80178C50 fn_80178C50 (by use) - HomeButton::updateControllers: each channel - connected or gone, the pointer's layout, the buttons, the battery
   called by: hb_calc */
static void hb_update_controllers(GM_CTX) {
    I2_FN(0x80178C50u);
    R(0) = gm_u32(R(3) + 1116);
    NV_R(28, 0x802F0000u);
    NV_R(15, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
    NV_R(28, HBM_RODATA);
    NV_R(29, HB_DATA);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
        if (CR_BIT(ctx, 2)) {
            R(5) = gm_u32(R(3) + 1108);
            R(0) = R(5) - 1;
            gm_set_u32(R(3) + 1108, R(0));
        }
    } else {
        R(5) = gm_u32(R(3) + 1108);
        R(0) = R(5) + 1;
        gm_set_u32(R(3) + 1108, R(0));
    }
    R(0) = gm_u32(R(3) + 1108);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 0)) {
        R(5) = gm_u32(R(3) + 1112);
        cr_cmp_s(ctx, 0, (int32_t)R(0), (int32_t)R(5));
        if (CR_BIT(ctx, 1)) gm_set_u32(R(3) + 1108, R(5));
    } else {
        R(0) = 0;
        gm_set_u32(R(3) + 1108, R(0));
    }
    LFS(31, D_802F5DE0_4);
    NV_R(27, R(4));
    LFS(27, D_802F5DC0_C);
    NV_R(26, R(15));
    LFS(29, D_802F5DE0_C);
    NV_R(25, R(4));
    LFS(30, HB_GROUP_PAIRS_278);
    NV_R(24, R(3) + 428);
    LFS(28, D_802F5DE0_8);
    NV_R(23, R(3) + 1128);
    NV_R(21, R(3) + 1320);
    NV_R(20, HB_BATTERY_PANES);
    NV_R(17, 0);
    NV_R(22, 0);
    NV_R(30, 1);
    NV_R(31, 0);
    NV_R(14, 0x80000000u);
    for (;;) {
        R(6) = gm_u32(R(27) + 0);
        cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
        if (CR_BIT(ctx, 2)) {
            NV_R(18, R(15) + R(17));
            R(0) = gm_u8(R(18) + 128);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = 37;
                R(5) = HB_GROUP_PAIRS;
                R(3) = R(17) + 31;
                R(4) = 0;
                ctx->ctr = R(0);
                R(0) = R(0) | 0x0u;
                for (;;) {
                    R(0) = gm_u32(R(5) + 0);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(0) = gm_u32(R(5) + 4);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 17);
                        if (CR_BIT(ctx, 2)) break;
                    }
                    R(0) = gm_u32(R(5) + 8);
                    R(4) = R(4) + 1;
                    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(0) = gm_u32(R(5) + 12);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 17);
                        if (CR_BIT(ctx, 2)) break;
                    }
                    R(5) = R(5) + 16;
                    R(4) = R(4) + 1;
                    ctx->ctr--;
                    if (ctx->ctr == 0) {
                        R(4) = 0xFFFFFFFFu;
                        break;
                    }
                    GM_LOOP();
                }
                R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                R(3) = R(15) + R(0);
                NV_R(16, gm_u32(R(3) + 752));
                R(3) = R(16);
                BL(0x80179380u, hle_fn_80171400);
                R(0) = 37;
                gm_set_u32(R(16) + 20, R(30));
                R(5) = HB_GROUP_PAIRS;
                R(3) = R(17) + 31;
                R(4) = 0;
                ctx->ctr = R(0);
                for (;;) {
                    R(0) = gm_u32(R(5) + 0);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(0) = gm_u32(R(5) + 4);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 18);
                        if (CR_BIT(ctx, 2)) break;
                    }
                    R(0) = gm_u32(R(5) + 8);
                    R(4) = R(4) + 1;
                    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(0) = gm_u32(R(5) + 12);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 18);
                        if (CR_BIT(ctx, 2)) break;
                    }
                    R(5) = R(5) + 16;
                    R(4) = R(4) + 1;
                    ctx->ctr--;
                    if (ctx->ctr == 0) {
                        R(4) = 0xFFFFFFFFu;
                        break;
                    }
                    GM_LOOP();
                }
                R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                R(3) = R(15) + R(0);
                NV_R(16, gm_u32(R(3) + 752));
                R(3) = R(16);
                BL(0x801793F8u, hle_fn_80171400);
                gm_set_u32(R(16) + 20, R(30));
                NV_R(19, R(20));
                NV_R(16, 0);
                for (;;) {
                    R(3) = gm_u32(R(15) + 568);
                    R(5) = 1;
                    R(4) = gm_u32(R(19) + 0);
                    R(3) = gm_u32(R(3) + 16);
                    R(12) = gm_u32(R(3) + 0);
                    R(12) = gm_u32(R(12) + 60);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80179424u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = gm_u8(R(3) + 207);
                    NV_R(16, R(16) + 1);
                    cr_cmp_s(ctx, 0, (int32_t)R(16), 4);
                    NV_R(19, R(19) + 4);
                    R(0) = R(0) & 0xFEu;
                    gm_set_u8(R(3) + 207, R(0));
                    if (!CR_BIT(ctx, 0)) break;
                    GM_LOOP();
                }
                R(3) = gm_u32(R(15) + 4);
                R(0) = gm_u32(R(3) + 32);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = gm_u32(R(26) + 572);
                    R(5) = 1;
                    R(4) = gm_u32(HB_PANE_TRANS);
                    R(3) = gm_u32(R(3) + 16);
                    R(12) = gm_u32(R(3) + 0);
                    R(12) = gm_u32(R(12) + 60);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80179470u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = gm_u8(R(3) + 207);
                    R(0) = R(0) & 0xFEu;
                    gm_set_u8(R(3) + 207, R(0));
                }
                gm_set_u32(R(26) + 88, R(31));
                gm_set_u8(R(18) + 128, R(31));
                R(3) = gm_u32(R(26) + 684);
                BL(0x8017948Cu, hle_fn_801734C0);
                R(3) = gm_u32(R(26) + 684);
                BL(0x80179494u, hle_fn_801734A0);
                R(3) = gm_u32(R(26) + 684);
                BL(0x8017949Cu, hle_fn_801734F0);
            }
            cr_cmp_s(ctx, 0, (int32_t)R(17), 0);
            if (!CR_BIT(ctx, 0)) {
                R(3) = gm_u32(R(15) + 592);
                R(4) = R(17);
                LFS(1, D_802F5DA8_4);
                R(5) = 0;
                R(12) = gm_u32(R(3) + 0);
                R(6) = 0;
                FMR(2, 1);
                R(7) = 0;
                R(12) = gm_u32(R(12) + 48);
                R(8) = 0;
                ctx->ctr = R(12);
                { ctx->lr = 0x80179518u; ppc_call_indirect(ctx, base, ctx->ctr); }
            } else {
                NV_R(16, 0);
                for (;;) {
                    R(3) = gm_u32(R(15) + 592);
                    R(4) = R(16);
                    LFS(1, D_802F5DA8_4);
                    R(5) = 0;
                    R(12) = gm_u32(R(3) + 0);
                    R(6) = 0;
                    FMR(2, 1);
                    R(7) = 0;
                    R(12) = gm_u32(R(12) + 48);
                    R(8) = 0;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x801794D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    NV_R(16, R(16) + 1);
                    cr_cmp_s(ctx, 0, (int32_t)R(16), 8);
                    if (!CR_BIT(ctx, 0)) break;
                    GM_LOOP();
                }
            }
        } else {
            R(0) = gm_u8(R(6) + 93);
            R(5) = (uint32_t)(int8_t)R(0);
            cr_cmp_s(ctx, 0, (int32_t)R(5), -1);
            if (CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(26) + 684);
                BL(0x80178E90u, hle_fn_801734C0);
                R(3) = gm_u32(R(15) + 4);
                R(0) = gm_u32(R(3) + 32);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = gm_u32(R(26) + 572);
                    R(5) = 1;
                    R(4) = gm_u32(HB_PANE_TRANS);
                    R(3) = gm_u32(R(3) + 16);
                    R(12) = gm_u32(R(3) + 0);
                    R(12) = gm_u32(R(12) + 60);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80178EC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = gm_u8(R(3) + 207);
                    R(0) = R(0) & 0xFEu;
                    gm_set_u8(R(3) + 207, R(0));
                }
            } else {
                R(3) = 0x80370000u;
                R(4) = gm_u32(R(26) + 88);
                R(3) = gm_u32(HBM_INSTANCE);
                R(3) = gm_u32(R(3) + 4);
                LFS(0, R(3) + 48);
                FS(0, F(31) / F(0));
                FS(0, F(27) + F(0));
                ctx->f[0].u = fctiw_bits(F(0), 1);
                { uint32_t ea_ = (uint32_t)(R(1) + 96); st64(base, ea_, ctx->f[0].u); }
                R(0) = gm_u32(R(1) + 100);
                cr_cmp_s(ctx, 0, (int32_t)R(4), (int32_t)R(0));
                if (!CR_BIT(ctx, 1)) {
                    R(0) = R(4) + 1;
                    gm_set_u32(R(26) + 88, R(0));
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                    int go1 = 0;
                    if (CR_BIT(ctx, 2)) {
                        go1 = 1;
                    } else {
                        cr_cmp_s(ctx, 0, (int32_t)R(5), -7);
                        if (CR_BIT(ctx, 2)) go1 = 1;
                    }
                    if (go1) {
                        R(0) = gm_u32(R(27) + 12);
                        cr_cmp_u(ctx, 0, R(0), 0x2u);
                        int go2 = 0;
                        if (!CR_BIT(ctx, 2)) {
                            go2 = 1;
                        } else {
                            R(0) = gm_u8(R(6) + 92);
                            cr_cmp_u(ctx, 0, R(0), 0x2u);
                            if (CR_BIT(ctx, 2)) {
                                R(5) = 1;
                            } else {
                                go2 = 1;
                            }
                        }
                        if (go2) {
                            R(0) = gm_u8(R(6) + 94);
                            R(0) = (uint32_t)(int8_t)R(0);
                            CR0(ctx, R(0));
                            if (!CR_BIT(ctx, 1)) {
                                R(5) = 0;
                            } else {
                                R(5) = 1;
                            }
                        }
                        R(3) = gm_u32(R(26) + 684);
                        R(4) = R(25);
                        BL(0x80178DDCu, hle_fn_80173310);
                        R(3) = gm_u32(R(15) + 4);
                        R(0) = gm_u32(R(3) + 32);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = gm_u32(R(26) + 572);
                            R(5) = 1;
                            R(4) = gm_u32(HB_PANE_TRANS);
                            R(3) = gm_u32(R(3) + 16);
                            R(12) = gm_u32(R(3) + 0);
                            R(12) = gm_u32(R(12) + 60);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x80178E0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                            R(0) = gm_u8(R(3) + 207);
                            R(0) = R(0) & 0xFEu;
                            R(0) = R(0) | 0x1u;
                            gm_set_u8(R(3) + 207, R(0));
                        }
                    }
                }
                R(0) = gm_u32(R(27) + 12);
                cr_cmp_u(ctx, 0, R(0), 0x2u);
                int go3 = 0;
                if (!CR_BIT(ctx, 2)) {
                    go3 = 1;
                } else {
                    R(3) = gm_u32(R(27) + 0);
                    R(0) = gm_u8(R(3) + 92);
                    cr_cmp_u(ctx, 0, R(0), 0x2u);
                    if (!CR_BIT(ctx, 2)) go3 = 1;
                }
                if (go3) {
                    R(3) = gm_u32(R(27) + 0);
                    R(0) = gm_u8(R(3) + 94);
                    R(0) = (uint32_t)(int8_t)R(0);
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 1)) {
                        R(3) = R(17);
                        R(4) = R(1) + 8;
                        BL(0x80178E60u, WPADProbe_801E0F40);
                        R(4) = gm_u32(R(27) + 0);
                        R(0) = gm_u8(R(4) + 93);
                        R(0) = (uint32_t)(int8_t)R(0);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), -2);
                        if (!CR_BIT(ctx, 2)) {
                            cr_cmp_s(ctx, 0, (int32_t)R(3), -2);
                            if (!CR_BIT(ctx, 2)) {
                                R(3) = gm_u32(R(26) + 684);
                                BL(0x80178E84u, hle_fn_801734C0);
                            }
                        }
                    }
                }
            }
            R(3) = R(15) + R(17);
            R(0) = gm_u8(R(3) + 128);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                gm_set_u32(R(15) + 136, R(17));
                R(4) = R(24);
                gm_set_u8(R(3) + 128, R(30));
                R(3) = gm_u32(R(26) + 684);
                BL(0x80178EF0u, hle_fn_80173920);
                R(0) = 37;
                R(5) = HB_GROUP_PAIRS;
                R(3) = R(17) + 31;
                R(4) = 0;
                ctx->ctr = R(0);
                R(0) = R(0) | 0x0u;
                for (;;) {
                    R(0) = gm_u32(R(5) + 0);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(0) = gm_u32(R(5) + 4);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 17);
                        if (CR_BIT(ctx, 2)) break;
                    }
                    R(0) = gm_u32(R(5) + 8);
                    R(4) = R(4) + 1;
                    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(0) = gm_u32(R(5) + 12);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 17);
                        if (CR_BIT(ctx, 2)) break;
                    }
                    R(5) = R(5) + 16;
                    R(4) = R(4) + 1;
                    ctx->ctr--;
                    if (ctx->ctr == 0) {
                        R(4) = 0xFFFFFFFFu;
                        break;
                    }
                    GM_LOOP();
                }
                R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                R(3) = R(15) + R(0);
                NV_R(16, gm_u32(R(3) + 752));
                R(3) = R(16);
                BL(0x80178F68u, hle_fn_80171400);
                R(0) = 37;
                gm_set_u32(R(16) + 20, R(30));
                R(5) = HB_GROUP_PAIRS;
                R(3) = R(17) + 31;
                R(4) = 0;
                ctx->ctr = R(0);
                for (;;) {
                    R(0) = gm_u32(R(5) + 0);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(0) = gm_u32(R(5) + 4);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 18);
                        if (CR_BIT(ctx, 2)) break;
                    }
                    R(0) = gm_u32(R(5) + 8);
                    R(4) = R(4) + 1;
                    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(0) = gm_u32(R(5) + 12);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 18);
                        if (CR_BIT(ctx, 2)) break;
                    }
                    R(5) = R(5) + 16;
                    R(4) = R(4) + 1;
                    ctx->ctr--;
                    if (ctx->ctr == 0) {
                        R(4) = 0xFFFFFFFFu;
                        break;
                    }
                    GM_LOOP();
                }
                R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                R(6) = HB_GROUP_PAIRS;
                R(4) = R(15) + R(0);
                R(3) = R(17) + 31;
                R(4) = gm_u32(R(4) + 752);
                R(0) = 37;
                R(5) = 0;
                gm_set_u32(R(4) + 20, R(31));
                ctx->ctr = R(0);
                for (;;) {
                    R(0) = gm_u32(R(6) + 0);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(0) = gm_u32(R(6) + 4);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 15);
                        if (CR_BIT(ctx, 2)) break;
                    }
                    R(0) = gm_u32(R(6) + 8);
                    R(5) = R(5) + 1;
                    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(0) = gm_u32(R(6) + 12);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 15);
                        if (CR_BIT(ctx, 2)) break;
                    }
                    R(6) = R(6) + 16;
                    R(5) = R(5) + 1;
                    ctx->ctr--;
                    if (ctx->ctr == 0) {
                        R(5) = 0xFFFFFFFFu;
                        break;
                    }
                    GM_LOOP();
                }
                R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
                R(3) = R(15) + R(0);
                NV_R(16, gm_u32(R(3) + 752));
                R(3) = R(16);
                BL(0x80179050u, hle_fn_80171400);
                gm_set_u32(R(16) + 20, R(30));
                R(3) = 0;
                R(4) = gm_u32(R(15) + 4);
                R(12) = gm_u32(R(4) + 20);
                cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(4) = R(17) + 17;
                    R(3) = 5;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80179078u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = R(17) + 17;
                    BL(0x80179088u, hle_fn_801747A0);
                }
                R(3) = gm_u32(R(26) + 684);
                BL(0x80179090u, hle_fn_801734E0);
                R(3) = gm_u32(R(26) + 684);
                BL(0x80179098u, hle_fn_80173880);
                R(4) = gm_u32(R(26) + 684);
                R(3) = R(23);
                BL(0x801790A4u, hle_fn_801ABA70);
                R(3) = R(23);
                BL(0x801790ACu, hle_fn_801AB640);
                R(0) = gm_u32(OS_BUS_CLOCK);
                R(3) = 0x10620000u;
                R(6) = R(3) + 19923;
                R(4) = 0x80180000u;
                R(0) = rotl32(R(0), 30) & 0x3FFFFFFFu;
                R(3) = R(23);
                R(0) = ((uint64_t)R(6) * R(0)) >> 32;
                R(7) = FN_80178B10;
                R(5) = 0;
                R(0) = rotl32(R(0), 26) & 0x3FFFFFFu;
                R(6) = (int32_t)R(0) * 300;
                BL(0x801790DCu, OSSetAlarm_801AB540);
                R(0) = R(17) + 2;
                R(3) = R(21);
                R(4) = R(22) |R(0);
                BL(0x801790ECu, hle_fn_801ABA70);
                R(3) = R(21);
                BL(0x801790F4u, hle_fn_801AB640);
                R(0) = gm_u32(OS_BUS_CLOCK);
                R(3) = 0x10620000u;
                R(6) = R(3) + 19923;
                R(4) = 0x80180000u;
                R(0) = rotl32(R(0), 30) & 0x3FFFFFFFu;
                R(3) = R(21);
                R(0) = ((uint64_t)R(6) * R(0)) >> 32;
                R(7) = FN_80178A20;
                R(5) = 0;
                R(0) = rotl32(R(0), 26) & 0x3FFFFFFu;
                R(6) = (int32_t)R(0) * 400;
                BL(0x80179124u, OSSetAlarm_801AB540);
            }
            R(3) = gm_u32(R(27) + 0);
            R(0) = gm_u8(R(3) + 93);
            R(0) = (uint32_t)(int8_t)R(0);
            CR0(ctx, R(0));
            int go4 = 0;
            if (CR_BIT(ctx, 2)) {
                go4 = 1;
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(0), -7);
                if (CR_BIT(ctx, 2)) go4 = 1;
            }
            if (go4) {
                R(0) = gm_u32(R(27) + 12);
                cr_cmp_u(ctx, 0, R(0), 0x2u);
                int go5 = 0;
                if (!CR_BIT(ctx, 2)) {
                    go5 = 1;
                } else {
                    R(0) = gm_u8(R(3) + 92);
                    cr_cmp_u(ctx, 0, R(0), 0x2u);
                    if (!CR_BIT(ctx, 2)) {
                        go5 = 1;
                    } else {
                        STFS(R(1) + 72, 30);
                        STFS(R(1) + 76, 30);
                        STFS(R(1) + 80, 28);
                        STFS(R(1) + 84, 30);
                        STFS(R(1) + 88, 30);
                        STFS(R(1) + 92, 28);
                    }
                }
                if (go5) {
                    R(0) = gm_u32(R(3) + 56);
                    gm_set_u32(R(1) + 28, R(0));
                    R(0) = gm_u32(R(3) + 52);
                    LFS(0, R(1) + 28);
                    gm_set_u32(R(1) + 24, R(0));
                    ctx->f[1].u = ctx->f[0].u ^ 0x8000000000000000ull;
                    LFS(2, R(1) + 24);
                    BL(0x80179190u, fn_801886A0);
                    FS(0, F(29) * F(1));
                    STFS(R(1) + 60, 30);
                    STFS(R(1) + 64, 30);
                    STFS(R(1) + 68, 0);
                    STFS(R(1) + 84, 30);
                    STFS(R(1) + 88, 30);
                    STFS(R(1) + 92, 0);
                }
                R(3) = gm_u32(R(15) + 4);
                R(0) = gm_u32(R(3) + 32);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = gm_u32(R(26) + 572);
                    R(5) = 1;
                    R(4) = gm_u32(HB_PANE_ROT);
                    R(3) = gm_u32(R(3) + 16);
                    R(12) = gm_u32(R(3) + 0);
                    R(12) = gm_u32(R(12) + 60);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x801791DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    LFS(0, R(1) + 84);
                    R(5) = 1;
                    STFS(R(3) + 56, 0);
                    LFS(0, R(1) + 88);
                    STFS(R(3) + 60, 0);
                    LFS(0, R(1) + 92);
                    STFS(R(3) + 64, 0);
                    R(3) = gm_u32(R(26) + 572);
                    R(4) = gm_u32(HB_PANE_SROT);
                    R(3) = gm_u32(R(3) + 16);
                    R(12) = gm_u32(R(3) + 0);
                    R(12) = gm_u32(R(12) + 60);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80179214u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    LFS(0, R(1) + 84);
                    STFS(R(3) + 56, 0);
                    LFS(0, R(1) + 88);
                    STFS(R(3) + 60, 0);
                    LFS(0, R(1) + 92);
                    STFS(R(3) + 64, 0);
                }
                R(0) = gm_u32(R(15) + 124);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 100);
                if (CR_BIT(ctx, 1)) {
                    R(3) = gm_u32(R(26) + 684);
                    R(4) = R(24);
                    BL(0x80179244u, hle_fn_80173920);
                }
                R(3) = R(15);
                R(4) = R(17);
                BL(0x80179250u, hle_fn_801795B0);
                R(3) = gm_u32(R(15) + 4);
                R(0) = gm_u32(R(3) + 32);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    R(3) = gm_u32(R(26) + 684);
                    BL(0x80179268u, hle_fn_80173870);
                    R(4) = gm_u32(R(15) + 568);
                    NV_R(16, R(3));
                    R(3) = R(1) + 32;
                    BL(0x80179278u, GetLayoutRect__Q36nw4hbm3lyt6LayoutCFv_80180020);
                    R(3) = gm_u32(R(26) + 572);
                    R(5) = 1;
                    LFS(2, R(16) + 8);
                    R(3) = gm_u32(R(3) + 16);
                    LFS(0, R(1) + 40);
                    R(12) = gm_u32(R(3) + 0);
                    FS(2, F(2) * F(0));
                    LFS(1, R(16) + 12);
                    LFS(0, R(1) + 44);
                    R(12) = gm_u32(R(12) + 60);
                    FS(0, F(1) * F(0));
                    STFS(R(1) + 16, 2);
                    R(4) = gm_u32(HB_PANE_TRANS);
                    STFS(R(1) + 20, 0);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x801792B8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    LFS(0, R(1) + 16);
                    STFS(R(3) + 44, 0);
                    LFS(1, R(1) + 20);
                    STFS(R(3) + 48, 1);
                    STFS(R(1) + 48, 0);
                    STFS(R(1) + 52, 1);
                    STFS(R(1) + 56, 30);
                    STFS(R(3) + 52, 30);
                }
            }
            R(3) = gm_u32(R(26) + 684);
            BL(0x801792E0u, hle_fn_801739E0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(15);
                R(4) = R(17);
                BL(0x801792F4u, hle_fn_801786B0);
            }
        }
        NV_R(17, R(17) + 1);
        NV_R(22, R(22) + 0x10000u);
        cr_cmp_s(ctx, 0, (int32_t)R(17), 4);
        NV_R(21, R(21) + 48);
        NV_R(20, R(20) + 16);
        NV_R(27, R(27) + 16);
        NV_R(26, R(26) + 4);
        NV_R(25, R(25) + 16);
        NV_R(24, R(24) + 24);
        NV_R(23, R(23) + 48);
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
    }
    R(3) = gm_u32(R(15) + 124);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 100);
    if (!CR_BIT(ctx, 1)) {
        R(0) = R(3) + 1;
        gm_set_u32(R(15) + 124, R(0));
    } else {
        R(0) = 0;
        gm_set_u32(R(15) + 124, R(0));
    }
    R(11) = R(1) + 176;
}

/* 0x801795B0 fn_801795B0 (by use) - HomeButton::updateTrigPane(chan): the pane manager's update, and the HOME, + and - buttons
   called by: hb_update_controllers */
static void hb_update_trig(GM_CTX) {
    I2_FN(0x801795B0u);
    R(5) = 0x43300000u;
    NV_R(31, 0x802F0000u);
    NV_R(31, HBM_RODATA);
    NV_R(30, R(3));
    NV_R(28, R(4));
    R(0) = gm_u32(R(3) + 20);
    gm_set_u32(R(1) + 8, R(5));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    gm_set_u32(R(1) + 16, R(5));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(3) + 20);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(3) + 24);
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(5) = R(3) + R(0);
                R(5) = gm_u32(R(5) + 1048);
                R(0) = gm_u32(R(5) + 20);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                    R(3) = R(3) + R(0);
                    R(3) = gm_u32(R(3) + 684);
                    BL(0x80179E10u, hle_fn_80173870);
                    R(0) = gm_u32(R(3) + 16);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = gm_u32(R(30) + 1564);
                        gm_set_u32(R(30) + 28, R(0));
                    }
                }
            }
        }
    } else {
        R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        R(3) = R(3) + R(0);
        R(3) = gm_u32(R(3) + 684);
        BL(0x80179614u, hle_fn_80173870);
        LFS(3, D_802F5DE0_10);
        NV_R(29, R(3));
        LFS(2, R(3) + 8);
        LFS(1, D_802F5DE0_14);
        LFS(0, R(3) + 12);
        FS(3, F(3) * F(2));
        R(0) = gm_u8(R(30) + 143);
        FS(0, F(1) * F(0));
        LFS(2, D_802F5DC0_C);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        FS(1, F(3) * F(2));
        FS(3, F(0) * F(2));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(30) + 4);
            LFS(2, R(3) + 52);
            LFS(0, R(3) + 56);
            FS(1, F(1) * F(2));
            FS(3, F(3) * F(0));
        }
        R(3) = gm_u32(R(30) + 592);
        ctx->f[2].u = ctx->f[3].u ^ 0x8000000000000000ull;
        R(4) = R(28);
        R(8) = R(29);
        R(12) = gm_u32(R(3) + 0);
        R(5) = gm_u32(R(29) + 16);
        R(12) = gm_u32(R(12) + 48);
        R(6) = gm_u32(R(29) + 20);
        R(7) = gm_u32(R(29) + 24);
        ctx->ctr = R(12);
        { ctx->lr = 0x80179688u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(3) = gm_u32(R(29) + 16);
        R(0) = R(3) & 0x8000u;
        CR0(ctx, R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(30) + 20);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(30) + 0);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                if (!CR_BIT(ctx, 2)) {
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(3) = gm_u32(R(30) + 1060);
                        R(0) = gm_u32(R(3) + 20);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = 0;
                            gm_set_u32(R(3) + 20, R(0));
                        }
                        R(3) = gm_u32(R(30) + 1096);
                        R(0) = gm_u32(R(3) + 20);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = 0;
                            gm_set_u32(R(3) + 20, R(0));
                        }
                        R(3) = 0;
                        R(0) = 4;
                        gm_set_u32(R(30) + 184, R(3));
                        gm_set_u32(R(30) + 24, R(0));
                        NV_R(29, gm_u32(R(30) + 1064));
                        R(3) = R(29);
                        BL(0x801797B4u, hle_fn_80171400);
                        R(0) = 1;
                        gm_set_u32(R(29) + 20, R(0));
                        R(0) = 14;
                        R(3) = 0;
                        gm_set_u32(R(30) + 20, R(0));
                        R(4) = gm_u32(R(30) + 4);
                        R(12) = gm_u32(R(4) + 20);
                        cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(3) = 5;
                            R(4) = 1;
                            ctx->ctr = R(12);
                            { ctx->lr = 0x801797E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        }
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = 1;
                            BL(0x801797F8u, hle_fn_801747A0);
                        }
                    }
                } else {
                    R(3) = gm_u32(R(30) + 592);
                    R(4) = R(28);
                    LFS(1, HB_GROUP_PAIRS_278);
                    R(5) = 0;
                    R(12) = gm_u32(R(3) + 0);
                    R(6) = 0;
                    LFS(2, D_802F5DE0_18);
                    R(7) = 0;
                    R(12) = gm_u32(R(12) + 48);
                    R(8) = 0;
                    ctx->ctr = R(12);
                    { ctx->lr = 0x801796DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    NV_R(29, gm_u32(R(30) + 1064));
                    R(3) = R(29);
                    BL(0x801796E8u, hle_fn_80171400);
                    NV_R(31, 1);
                    gm_set_u32(R(29) + 20, R(31));
                    R(0) = 2;
                    gm_set_u32(R(30) + 24, R(0));
                    NV_R(29, gm_u32(R(30) + 1056));
                    R(3) = R(29);
                    BL(0x80179704u, hle_fn_80171400);
                    gm_set_u32(R(29) + 20, R(31));
                    NV_R(29, gm_u32(R(30) + 1092));
                    R(3) = R(29);
                    BL(0x80179714u, hle_fn_80171400);
                    gm_set_u32(R(29) + 20, R(31));
                    R(3) = 10;
                    R(0) = 0;
                    gm_set_u32(R(30) + 20, R(3));
                    R(3) = 0;
                    R(4) = gm_u32(R(30) + 4);
                    gm_set_u32(R(30) + 0, R(0));
                    R(12) = gm_u32(R(4) + 20);
                    cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = 5;
                        R(4) = 8;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8017974Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(3) = 8;
                        BL(0x8017975Cu, hle_fn_801747A0);
                    }
                }
                return;
            }
        }
        R(0) = gm_u32(R(30) + 0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(30) + 20);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
            if (CR_BIT(ctx, 2)) {
                R(0) = R(3) & 0x1000u;
                CR0(ctx, R(0));
                if (CR_BIT(ctx, 2)) {
                    R(0) = R(3) & 0x10u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = gm_u32(R(30) + 132);
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 10);
                        if (!CR_BIT(ctx, 0)) {
                            R(4) = gm_u32(R(30) + 4);
                            R(3) = 0;
                            R(12) = gm_u32(R(4) + 20);
                            cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                            if (!CR_BIT(ctx, 2)) {
                                R(3) = 5;
                                R(4) = 13;
                                ctx->ctr = R(12);
                                { ctx->lr = 0x80179DB8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            }
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            if (CR_BIT(ctx, 2)) {
                                R(3) = 13;
                                BL(0x80179DC8u, hle_fn_801747A0);
                            }
                        } else {
                            R(0) = 37;
                            R(3) = R(3) + 21;
                            R(5) = HB_GROUP_PAIRS;
                            R(4) = 0;
                            ctx->ctr = R(0);
                            R(0) = R(0) | 0x0u;
                            for (;;) {
                                R(0) = gm_u32(R(5) + 0);
                                cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                                if (CR_BIT(ctx, 2)) {
                                    R(0) = gm_u32(R(5) + 4);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 9);
                                    if (CR_BIT(ctx, 2)) break;
                                }
                                R(0) = gm_u32(R(5) + 8);
                                R(4) = R(4) + 1;
                                cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                                if (CR_BIT(ctx, 2)) {
                                    R(0) = gm_u32(R(5) + 12);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 9);
                                    if (CR_BIT(ctx, 2)) break;
                                }
                                R(5) = R(5) + 16;
                                R(4) = R(4) + 1;
                                ctx->ctr--;
                                if (ctx->ctr == 0) {
                                    R(4) = 0xFFFFFFFFu;
                                    break;
                                }
                                GM_LOOP();
                            }
                            R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                            R(4) = 0;
                            R(3) = R(30) + R(0);
                            R(6) = HB_GROUP_PAIRS;
                            R(3) = gm_u32(R(3) + 752);
                            R(0) = 37;
                            R(5) = 0;
                            gm_set_u32(R(3) + 20, R(4));
                            R(3) = gm_u32(R(30) + 132);
                            R(3) = R(3) + 21;
                            ctx->ctr = R(0);
                            for (;;) {
                                R(0) = gm_u32(R(6) + 0);
                                cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                                if (CR_BIT(ctx, 2)) {
                                    R(0) = gm_u32(R(6) + 4);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 10);
                                    if (CR_BIT(ctx, 2)) break;
                                }
                                R(0) = gm_u32(R(6) + 8);
                                R(5) = R(5) + 1;
                                cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                                if (CR_BIT(ctx, 2)) {
                                    R(0) = gm_u32(R(6) + 12);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 10);
                                    if (CR_BIT(ctx, 2)) break;
                                }
                                R(6) = R(6) + 16;
                                R(5) = R(5) + 1;
                                ctx->ctr--;
                                if (ctx->ctr == 0) {
                                    R(5) = 0xFFFFFFFFu;
                                    break;
                                }
                                GM_LOOP();
                            }
                            R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
                            R(3) = R(30) + R(0);
                            NV_R(29, gm_u32(R(3) + 752));
                            R(3) = R(29);
                            BL(0x80179BF0u, hle_fn_80171400);
                            R(0) = 1;
                            gm_set_u32(R(29) + 20, R(0));
                            R(0) = 37;
                            R(5) = HB_GROUP_PAIRS;
                            R(3) = gm_u32(R(30) + 132);
                            R(4) = 0;
                            R(3) = R(3) + 1;
                            gm_set_u32(R(30) + 132, R(3));
                            ctx->ctr = R(0);
                            R(0) = R(0) | 0x0u;
                            for (;;) {
                                R(0) = gm_u32(R(5) + 0);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 12);
                                if (CR_BIT(ctx, 2)) {
                                    R(0) = gm_u32(R(5) + 4);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
                                    if (CR_BIT(ctx, 2)) break;
                                }
                                R(0) = gm_u32(R(5) + 8);
                                R(4) = R(4) + 1;
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 12);
                                if (CR_BIT(ctx, 2)) {
                                    R(0) = gm_u32(R(5) + 12);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
                                    if (CR_BIT(ctx, 2)) break;
                                }
                                R(5) = R(5) + 16;
                                R(4) = R(4) + 1;
                                ctx->ctr--;
                                if (ctx->ctr == 0) {
                                    R(4) = 0xFFFFFFFFu;
                                    break;
                                }
                                GM_LOOP();
                            }
                            R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                            R(3) = R(30) + R(0);
                            NV_R(29, gm_u32(R(3) + 752));
                            R(3) = R(29);
                            BL(0x80179C78u, hle_fn_80171400);
                            R(0) = 1;
                            gm_set_u32(R(29) + 20, R(0));
                            R(0) = gm_u32(R(30) + 132);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 10);
                            if (!CR_BIT(ctx, 2)) {
                                R(4) = gm_u32(R(30) + 4);
                                R(3) = 0;
                                R(12) = gm_u32(R(4) + 20);
                                cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                                if (!CR_BIT(ctx, 2)) {
                                    R(3) = 5;
                                    R(4) = 9;
                                    ctx->ctr = R(12);
                                    { ctx->lr = 0x80179D34u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                }
                                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                if (CR_BIT(ctx, 2)) {
                                    R(3) = 9;
                                    BL(0x80179D44u, hle_fn_801747A0);
                                }
                                { uint32_t ea_ = (uint32_t)(D_802F5DC0); ctx->f[30].u = ld64(base, ea_); }
                                NV_R(29, R(30));
                                LFS(31, D_802F5DA8_14);
                                NV_R(31, 0);
                                for (;;) {
                                    R(0) = gm_u32(R(30) + 132);
                                    R(3) = gm_u32(R(29) + 684);
                                    R(0) = R(0) ^ 0x80000000u;
                                    gm_set_u32(R(1) + 20, R(0));
                                    { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
                                    FS(0, F(0) - F(30));
                                    FS(1, F(0) / F(31));
                                    BL(0x80179D74u, hle_fn_80173500);
                                    R(3) = gm_u32(R(29) + 684);
                                    R(4) = 1;
                                    BL(0x80179D80u, hle_fn_80173510);
                                    NV_R(31, R(31) + 1);
                                    NV_R(29, R(29) + 4);
                                    cr_cmp_s(ctx, 0, (int32_t)R(31), 4);
                                    if (!CR_BIT(ctx, 0)) return;
                                    GM_LOOP();
                                }
                            } else {
                                R(4) = gm_u32(R(30) + 4);
                                R(3) = 0;
                                R(12) = gm_u32(R(4) + 20);
                                cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                                if (!CR_BIT(ctx, 2)) {
                                    R(3) = 5;
                                    R(4) = 11;
                                    ctx->ctr = R(12);
                                    { ctx->lr = 0x80179CB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                }
                                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                if (CR_BIT(ctx, 2)) {
                                    R(3) = 11;
                                    BL(0x80179CC0u, hle_fn_801747A0);
                                }
                                { uint32_t ea_ = (uint32_t)(D_802F5DC0); ctx->f[31].u = ld64(base, ea_); }
                                NV_R(29, R(30));
                                LFS(30, D_802F5DA8_14);
                                NV_R(31, 0);
                                for (;;) {
                                    R(0) = gm_u32(R(30) + 132);
                                    R(3) = gm_u32(R(29) + 684);
                                    R(0) = R(0) ^ 0x80000000u;
                                    gm_set_u32(R(1) + 12, R(0));
                                    { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
                                    FS(0, F(0) - F(31));
                                    FS(1, F(0) / F(30));
                                    BL(0x80179CF0u, hle_fn_80173500);
                                    R(3) = gm_u32(R(29) + 684);
                                    R(4) = 1;
                                    BL(0x80179CFCu, hle_fn_80173510);
                                    NV_R(31, R(31) + 1);
                                    NV_R(29, R(29) + 4);
                                    cr_cmp_s(ctx, 0, (int32_t)R(31), 4);
                                    if (!CR_BIT(ctx, 0)) return;
                                    GM_LOOP();
                                }
                            }
                        }
                    }
                } else {
                    R(3) = gm_u32(R(30) + 132);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (!CR_BIT(ctx, 1)) {
                        R(4) = gm_u32(R(30) + 4);
                        R(3) = 0;
                        R(12) = gm_u32(R(4) + 20);
                        cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(3) = 5;
                            R(4) = 13;
                            ctx->ctr = R(12);
                            { ctx->lr = 0x80179AD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        }
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = 13;
                            BL(0x80179AE8u, hle_fn_801747A0);
                        }
                    } else {
                        R(3) = R(3) - 1;
                        R(0) = 37;
                        gm_set_u32(R(30) + 132, R(3));
                        R(3) = R(3) + 21;
                        R(5) = HB_GROUP_PAIRS;
                        R(4) = 0;
                        ctx->ctr = R(0);
                        R(0) = R(0) | 0x0u;
                        for (;;) {
                            R(0) = gm_u32(R(5) + 0);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                            if (CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(5) + 4);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 10);
                                if (CR_BIT(ctx, 2)) break;
                            }
                            R(0) = gm_u32(R(5) + 8);
                            R(4) = R(4) + 1;
                            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                            if (CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(5) + 12);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 10);
                                if (CR_BIT(ctx, 2)) break;
                            }
                            R(5) = R(5) + 16;
                            R(4) = R(4) + 1;
                            ctx->ctr--;
                            if (ctx->ctr == 0) {
                                R(4) = 0xFFFFFFFFu;
                                break;
                            }
                            GM_LOOP();
                        }
                        R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                        R(4) = 0;
                        R(3) = R(30) + R(0);
                        R(6) = HB_GROUP_PAIRS;
                        R(3) = gm_u32(R(3) + 752);
                        R(0) = 37;
                        R(5) = 0;
                        gm_set_u32(R(3) + 20, R(4));
                        R(3) = gm_u32(R(30) + 132);
                        R(3) = R(3) + 21;
                        ctx->ctr = R(0);
                        for (;;) {
                            R(0) = gm_u32(R(6) + 0);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                            if (CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(6) + 4);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 9);
                                if (CR_BIT(ctx, 2)) break;
                            }
                            R(0) = gm_u32(R(6) + 8);
                            R(5) = R(5) + 1;
                            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                            if (CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(6) + 12);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 9);
                                if (CR_BIT(ctx, 2)) break;
                            }
                            R(6) = R(6) + 16;
                            R(5) = R(5) + 1;
                            ctx->ctr--;
                            if (ctx->ctr == 0) {
                                R(5) = 0xFFFFFFFFu;
                                break;
                            }
                            GM_LOOP();
                        }
                        R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
                        R(3) = R(30) + R(0);
                        NV_R(29, gm_u32(R(3) + 752));
                        R(3) = R(29);
                        BL(0x80179920u, hle_fn_80171400);
                        R(0) = 37;
                        R(3) = 1;
                        gm_set_u32(R(29) + 20, R(3));
                        R(4) = HB_GROUP_PAIRS;
                        R(3) = 0;
                        ctx->ctr = R(0);
                        for (;;) {
                            R(0) = gm_u32(R(4) + 0);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 11);
                            if (CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(4) + 4);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
                                if (CR_BIT(ctx, 2)) break;
                            }
                            R(0) = gm_u32(R(4) + 8);
                            R(3) = R(3) + 1;
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 11);
                            if (CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(4) + 12);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
                                if (CR_BIT(ctx, 2)) break;
                            }
                            R(4) = R(4) + 16;
                            R(3) = R(3) + 1;
                            ctx->ctr--;
                            if (ctx->ctr == 0) {
                                R(3) = 0xFFFFFFFFu;
                                break;
                            }
                            GM_LOOP();
                        }
                        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                        R(3) = R(30) + R(0);
                        NV_R(29, gm_u32(R(3) + 752));
                        R(3) = R(29);
                        BL(0x80179998u, hle_fn_80171400);
                        R(0) = 1;
                        gm_set_u32(R(29) + 20, R(0));
                        R(0) = gm_u32(R(30) + 132);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(4) = gm_u32(R(30) + 4);
                            R(3) = 0;
                            R(12) = gm_u32(R(4) + 20);
                            cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                            if (!CR_BIT(ctx, 2)) {
                                R(3) = 5;
                                R(4) = 10;
                                ctx->ctr = R(12);
                                { ctx->lr = 0x80179A54u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            }
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            if (CR_BIT(ctx, 2)) {
                                R(3) = 10;
                                BL(0x80179A64u, hle_fn_801747A0);
                            }
                            { uint32_t ea_ = (uint32_t)(D_802F5DC0); ctx->f[31].u = ld64(base, ea_); }
                            NV_R(29, R(30));
                            LFS(30, D_802F5DA8_14);
                            NV_R(31, 0);
                            for (;;) {
                                R(0) = gm_u32(R(30) + 132);
                                R(3) = gm_u32(R(29) + 684);
                                R(0) = R(0) ^ 0x80000000u;
                                gm_set_u32(R(1) + 20, R(0));
                                { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
                                FS(0, F(0) - F(31));
                                FS(1, F(0) / F(30));
                                BL(0x80179A94u, hle_fn_80173500);
                                R(3) = gm_u32(R(29) + 684);
                                R(4) = 1;
                                BL(0x80179AA0u, hle_fn_80173510);
                                NV_R(31, R(31) + 1);
                                NV_R(29, R(29) + 4);
                                cr_cmp_s(ctx, 0, (int32_t)R(31), 4);
                                if (!CR_BIT(ctx, 0)) return;
                                GM_LOOP();
                            }
                        } else {
                            R(4) = gm_u32(R(30) + 4);
                            R(3) = 0;
                            R(12) = gm_u32(R(4) + 20);
                            cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                            if (!CR_BIT(ctx, 2)) {
                                R(3) = 5;
                                R(4) = 12;
                                ctx->ctr = R(12);
                                { ctx->lr = 0x801799D0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            }
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            if (CR_BIT(ctx, 2)) {
                                R(3) = 12;
                                BL(0x801799E0u, hle_fn_801747A0);
                            }
                            { uint32_t ea_ = (uint32_t)(D_802F5DC0); ctx->f[31].u = ld64(base, ea_); }
                            NV_R(29, R(30));
                            LFS(30, D_802F5DA8_14);
                            NV_R(31, 0);
                            for (;;) {
                                R(0) = gm_u32(R(30) + 132);
                                R(3) = gm_u32(R(29) + 684);
                                R(0) = R(0) ^ 0x80000000u;
                                gm_set_u32(R(1) + 12, R(0));
                                { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
                                FS(0, F(0) - F(31));
                                FS(1, F(0) / F(30));
                                BL(0x80179A10u, hle_fn_80173500);
                                R(3) = gm_u32(R(29) + 684);
                                R(4) = 1;
                                BL(0x80179A1Cu, hle_fn_80173510);
                                NV_R(31, R(31) + 1);
                                NV_R(29, R(29) + 4);
                                cr_cmp_s(ctx, 0, (int32_t)R(31), 4);
                                if (!CR_BIT(ctx, 0)) return;
                                GM_LOOP();
                            }
                        }
                    }
                }
            }
        }
    }
}

/* 0x80179E60 fn_80179E60 (by use) - HomeButton::reset_guiManager: which buttons can be pressed in each mode (menu, Remote settings, question)
   called by: hb_init, hb_calc */
static void hb_reset_gui(GM_CTX) {
    I2_FN(0x80179E60u);
    NV_R(29, R(3));
    R(0) = gm_u32(R(3) + 0);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        NV_R(30, 0);
        NV_R(31, HB_BUTTON_PANES);
        for (;;) {
            cr_cmp_s(ctx, 0, (int32_t)R(30), 2);
            int go1 = 0;
            if (CR_BIT(ctx, 0)) {
                go1 = 1;
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(30), 9);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = gm_u32(R(29) + 568);
                    R(5) = 1;
                    R(4) = gm_u32(R(31) + 0);
                    R(3) = gm_u32(R(3) + 16);
                    R(12) = gm_u32(R(3) + 0);
                    R(12) = gm_u32(R(12) + 60);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80179F28u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(4) = R(3);
                    R(3) = gm_u32(R(29) + 592);
                    R(12) = gm_u32(R(3) + 0);
                    R(12) = gm_u32(R(12) + 76);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80179F40u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(12) = gm_u32(R(3) + 0);
                    R(4) = 0;
                    R(12) = gm_u32(R(12) + 80);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80179F54u; ppc_call_indirect(ctx, base, ctx->ctr); }
                } else {
                    go1 = 1;
                }
            }
            if (go1) {
                R(3) = gm_u32(R(29) + 568);
                R(5) = 1;
                R(4) = gm_u32(R(31) + 0);
                R(3) = gm_u32(R(3) + 16);
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 60);
                ctx->ctr = R(12);
                { ctx->lr = 0x80179ED8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(4) = R(3);
                R(3) = gm_u32(R(29) + 592);
                R(12) = gm_u32(R(3) + 0);
                R(12) = gm_u32(R(12) + 76);
                ctx->ctr = R(12);
                { ctx->lr = 0x80179EF0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(12) = gm_u32(R(3) + 0);
                R(4) = 1;
                R(12) = gm_u32(R(12) + 80);
                ctx->ctr = R(12);
                { ctx->lr = 0x80179F04u; ppc_call_indirect(ctx, base, ctx->ctr); }
            }
            NV_R(30, R(30) + 1);
            NV_R(31, R(31) + 4);
            cr_cmp_s(ctx, 0, (int32_t)R(30), 10);
            if (!CR_BIT(ctx, 0)) return;
            GM_LOOP();
        }
    } else {
        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
        if (CR_BIT(ctx, 2)) {
            NV_R(30, 0);
            NV_R(31, HB_BUTTON_PANES);
            for (;;) {
                R(0) = R(30) - 1;
                cr_cmp_u(ctx, 0, R(0), 0x5u);
                int go2 = 0;
                if (!CR_BIT(ctx, 1)) {
                    go2 = 1;
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(30), 9);
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = gm_u32(R(29) + 568);
                        R(5) = 1;
                        R(4) = gm_u32(R(31) + 0);
                        R(3) = gm_u32(R(3) + 16);
                        R(12) = gm_u32(R(3) + 0);
                        R(12) = gm_u32(R(12) + 60);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x80179FF8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(4) = R(3);
                        R(3) = gm_u32(R(29) + 592);
                        R(12) = gm_u32(R(3) + 0);
                        R(12) = gm_u32(R(12) + 76);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8017A010u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(12) = gm_u32(R(3) + 0);
                        R(4) = 0;
                        R(12) = gm_u32(R(12) + 80);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8017A024u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    } else {
                        go2 = 1;
                    }
                }
                if (go2) {
                    R(3) = gm_u32(R(29) + 568);
                    R(5) = 1;
                    R(4) = gm_u32(R(31) + 0);
                    R(3) = gm_u32(R(3) + 16);
                    R(12) = gm_u32(R(3) + 0);
                    R(12) = gm_u32(R(12) + 60);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80179FA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(4) = R(3);
                    R(3) = gm_u32(R(29) + 592);
                    R(12) = gm_u32(R(3) + 0);
                    R(12) = gm_u32(R(12) + 76);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80179FC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(12) = gm_u32(R(3) + 0);
                    R(4) = 1;
                    R(12) = gm_u32(R(12) + 80);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x80179FD4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                }
                NV_R(30, R(30) + 1);
                NV_R(31, R(31) + 4);
                cr_cmp_s(ctx, 0, (int32_t)R(30), 10);
                if (!CR_BIT(ctx, 0)) return;
                GM_LOOP();
            }
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
            if (CR_BIT(ctx, 2)) {
                NV_R(30, 0);
                NV_R(31, HB_BUTTON_PANES);
                for (;;) {
                    cr_cmp_s(ctx, 0, (int32_t)R(30), 7);
                    int go3 = 0;
                    if (CR_BIT(ctx, 0)) {
                        go3 = 1;
                    } else {
                        cr_cmp_s(ctx, 0, (int32_t)R(30), 9);
                        if (!CR_BIT(ctx, 2)) {
                            R(3) = gm_u32(R(29) + 568);
                            R(5) = 1;
                            R(4) = gm_u32(R(31) + 0);
                            R(3) = gm_u32(R(3) + 16);
                            R(12) = gm_u32(R(3) + 0);
                            R(12) = gm_u32(R(12) + 60);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x8017A0C4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            R(4) = R(3);
                            R(3) = gm_u32(R(29) + 592);
                            R(12) = gm_u32(R(3) + 0);
                            R(12) = gm_u32(R(12) + 76);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x8017A0DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                            R(12) = gm_u32(R(3) + 0);
                            R(4) = 1;
                            R(12) = gm_u32(R(12) + 80);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x8017A0F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        } else {
                            go3 = 1;
                        }
                    }
                    if (go3) {
                        R(3) = gm_u32(R(29) + 568);
                        R(5) = 1;
                        R(4) = gm_u32(R(31) + 0);
                        R(3) = gm_u32(R(3) + 16);
                        R(12) = gm_u32(R(3) + 0);
                        R(12) = gm_u32(R(12) + 60);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8017A074u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(4) = R(3);
                        R(3) = gm_u32(R(29) + 592);
                        R(12) = gm_u32(R(3) + 0);
                        R(12) = gm_u32(R(12) + 76);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8017A08Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(12) = gm_u32(R(3) + 0);
                        R(4) = 0;
                        R(12) = gm_u32(R(12) + 80);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8017A0A0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                    NV_R(30, R(30) + 1);
                    NV_R(31, R(31) + 4);
                    cr_cmp_s(ctx, 0, (int32_t)R(30), 10);
                    if (!CR_BIT(ctx, 0)) return;
                    GM_LOOP();
                }
            }
        }
    }
}

/* 0x8017A120 fn_8017A120 (by use) - HomeButton::startPointEvent(pane, chan): the pointer comes onto a button
   called by: hb_on_event */
static void hb_start_point(GM_CTX) {
    I2_FN(0x8017A120u);
    NV_R(30, 0x802F0000u);
    NV_R(26, R(3));
    NV_R(27, R(5));
    NV_R(30, HBM_RODATA);
    BL(0x8017A148u, hle_fn_8017CF10);
    R(4) = gm_u32(R(26) + 20);
    NV_R(31, R(3));
    NV_R(28, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    if (CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), -1);
        if (!CR_BIT(ctx, 2)) {
            R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
            R(5) = R(26) + R(0);
            R(0) = gm_u32(R(5) + 32);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(5) = gm_u32(R(26) + 0);
                cr_cmp_s(ctx, 0, (int32_t)R(5), 2);
                int go1 = 0;
                if (CR_BIT(ctx, 2)) {
                    go1 = 1;
                } else {
                    R(0) = gm_u32(R(26) + 12);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                    if (!CR_BIT(ctx, 0)) {
                        go1 = 1;
                    } else {
                        R(0) = gm_u32(R(26) + 16);
                        R(5) = HB_MAIN_PAIRS;
                        R(4) = 0;
                        ctx->ctr = R(0);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (!CR_BIT(ctx, 1)) {
                            R(4) = 0xFFFFFFFFu;
                        } else {
                            for (;;) {
                                R(0) = gm_u32(R(5) + 0);
                                cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                                if (CR_BIT(ctx, 2)) {
                                    R(0) = gm_u32(R(5) + 4);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                                    if (CR_BIT(ctx, 2)) break;
                                }
                                R(5) = R(5) + 8;
                                R(4) = R(4) + 1;
                                ctx->ctr--;
                                if (ctx->ctr == 0) {
                                    R(4) = 0xFFFFFFFFu;
                                    break;
                                }
                                GM_LOOP();
                            }
                        }
                        R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                        R(3) = R(26) + R(0);
                        NV_R(29, gm_u32(R(3) + 704));
                        R(3) = R(29);
                        BL(0x8017A1E8u, hle_fn_80171400);
                        R(0) = 1;
                        gm_set_u32(R(29) + 20, R(0));
                        R(0) = gm_u32(R(26) + 0);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(R(26) + 104);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
                            if (CR_BIT(ctx, 1)) {
                                R(4) = gm_u32(R(26) + 4);
                                R(3) = 0;
                                R(12) = gm_u32(R(4) + 20);
                                cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                                if (!CR_BIT(ctx, 2)) {
                                    R(3) = 5;
                                    R(4) = 4;
                                    ctx->ctr = R(12);
                                    { ctx->lr = 0x8017A22Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                                }
                                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                if (CR_BIT(ctx, 2)) {
                                    R(3) = 4;
                                    BL(0x8017A23Cu, hle_fn_801747A0);
                                }
                                R(0) = 0;
                                gm_set_u32(R(26) + 104, R(0));
                            }
                            NV_R(28, 1);
                        }
                    }
                }
                if (go1) {
                    R(0) = gm_u32(R(26) + 12);
                    R(0) = R(3) - R(0);
                    cr_cmp_u(ctx, 0, R(0), 0x9u);
                    if (!CR_BIT(ctx, 1)) {
                        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                        R(3) = JUMPTABLE_8032AEB8;
                        R(3) = gm_u32(R(3) + R(0));
                        ctx->ctr = R(3);
                        switch (ctx->ctr) {
                        case 0x8017A274u: {
                            cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                            if (CR_BIT(ctx, 2)) {
                                cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
                                R(4) = 1;
                                if (!CR_BIT(ctx, 2)) {
                                    R(4) = 0;
                                } else {
                                    R(3) = gm_u32(R(26) + 1096);
                                    R(0) = gm_u32(R(3) + 20);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                                    if (CR_BIT(ctx, 2)) {
                                        R(4) = 0;
                                    } else {
                                        R(3) = gm_u32(R(26) + 1060);
                                        R(0) = gm_u32(R(3) + 20);
                                        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                                        if (CR_BIT(ctx, 2)) R(4) = 0;
                                    }
                                }
                                cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                                if (CR_BIT(ctx, 2)) {
                                    R(0) = 3;
                                    gm_set_u32(R(26) + 108, R(0));
                                } else {
                                    NV_R(28, gm_u32(R(26) + 1060));
                                    R(3) = R(28);
                                    BL(0x8017A2C0u, hle_fn_80171400);
                                    R(0) = 1;
                                    gm_set_u32(R(28) + 20, R(0));
                                    R(4) = 3;
                                    R(3) = 0;
                                    R(0) = gm_u32(R(26) + 104);
                                    gm_set_u32(R(26) + 116, R(4));
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
                                    gm_set_u32(R(26) + 108, R(3));
                                    if (CR_BIT(ctx, 1)) {
                                        R(4) = gm_u32(R(26) + 4);
                                        R(3) = 0;
                                        R(12) = gm_u32(R(4) + 20);
                                        cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                                        if (!CR_BIT(ctx, 2)) {
                                            R(3) = 5;
                                            R(4) = 4;
                                            ctx->ctr = R(12);
                                            { ctx->lr = 0x8017A308u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                        }
                                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                        if (CR_BIT(ctx, 2)) {
                                            R(3) = 4;
                                            BL(0x8017A318u, hle_fn_801747A0);
                                        }
                                        R(0) = 0;
                                        gm_set_u32(R(26) + 104, R(0));
                                    }
                                    NV_R(28, 1);
                                }
                            }
                            break;
                        }
                        case 0x8017A334u: {
                            cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                            if (!CR_BIT(ctx, 2)) {
                                cr_cmp_s(ctx, 0, (int32_t)R(5), 1);
                                if (CR_BIT(ctx, 2)) {
                                    R(0) = 37;
                                    R(3) = HB_GROUP_PAIRS;
                                    NV_R(29, 0);
                                    ctx->ctr = R(0);
                                    for (;;) {
                                        R(0) = gm_u32(R(3) + 0);
                                        cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
                                        if (CR_BIT(ctx, 2)) {
                                            R(0) = gm_u32(R(3) + 4);
                                            cr_cmp_s(ctx, 0, (int32_t)R(0), 19);
                                            if (CR_BIT(ctx, 2)) break;
                                        }
                                        R(0) = gm_u32(R(3) + 8);
                                        NV_R(29, R(29) + 1);
                                        cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
                                        if (CR_BIT(ctx, 2)) {
                                            R(0) = gm_u32(R(3) + 12);
                                            cr_cmp_s(ctx, 0, (int32_t)R(0), 19);
                                            if (CR_BIT(ctx, 2)) break;
                                        }
                                        R(3) = R(3) + 16;
                                        NV_R(29, R(29) + 1);
                                        ctx->ctr--;
                                        if (ctx->ctr == 0) {
                                            NV_R(29, 0 - 1);
                                            break;
                                        }
                                        GM_LOOP();
                                    }
                                    R(3) = 37;
                                    R(5) = HB_GROUP_PAIRS;
                                    R(0) = 1;
                                    R(8) = 0;
                                    ctx->ctr = R(3);
                                    for (;;) {
                                        R(3) = gm_u32(R(5) + 0);
                                        cr_cmp_s(ctx, 0, (int32_t)R(3), 4);
                                        if (CR_BIT(ctx, 2)) {
                                            R(3) = gm_u32(R(5) + 4);
                                            cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
                                            if (CR_BIT(ctx, 2)) break;
                                        }
                                        R(3) = gm_u32(R(5) + 8);
                                        R(8) = R(8) + 1;
                                        cr_cmp_s(ctx, 0, (int32_t)R(3), 4);
                                        if (CR_BIT(ctx, 2)) {
                                            R(3) = gm_u32(R(5) + 12);
                                            cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
                                            if (CR_BIT(ctx, 2)) break;
                                        }
                                        R(5) = R(5) + 16;
                                        R(8) = R(8) + 1;
                                        ctx->ctr--;
                                        if (ctx->ctr == 0) {
                                            R(8) = 0xFFFFFFFFu;
                                            break;
                                        }
                                        GM_LOOP();
                                    }
                                    R(3) = 37;
                                    R(5) = HB_GROUP_PAIRS;
                                    R(7) = 0;
                                    ctx->ctr = R(3);
                                    R(0) = R(0) | 0x0u;
                                    for (;;) {
                                        R(3) = gm_u32(R(5) + 0);
                                        cr_cmp_s(ctx, 0, (int32_t)R(3), 5);
                                        if (CR_BIT(ctx, 2)) {
                                            R(3) = gm_u32(R(5) + 4);
                                            cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
                                            if (CR_BIT(ctx, 2)) break;
                                        }
                                        R(3) = gm_u32(R(5) + 8);
                                        R(7) = R(7) + 1;
                                        cr_cmp_s(ctx, 0, (int32_t)R(3), 5);
                                        if (CR_BIT(ctx, 2)) {
                                            R(3) = gm_u32(R(5) + 12);
                                            cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
                                            if (CR_BIT(ctx, 2)) break;
                                        }
                                        R(5) = R(5) + 16;
                                        R(7) = R(7) + 1;
                                        ctx->ctr--;
                                        if (ctx->ctr == 0) {
                                            R(7) = 0xFFFFFFFFu;
                                            break;
                                        }
                                        GM_LOOP();
                                    }
                                    R(3) = 37;
                                    R(5) = HB_GROUP_PAIRS;
                                    R(6) = 0;
                                    ctx->ctr = R(3);
                                    R(0) = R(0) | 0x0u;
                                    for (;;) {
                                        R(3) = gm_u32(R(5) + 0);
                                        cr_cmp_s(ctx, 0, (int32_t)R(3), 4);
                                        if (CR_BIT(ctx, 2)) {
                                            R(3) = gm_u32(R(5) + 4);
                                            cr_cmp_s(ctx, 0, (int32_t)R(3), 19);
                                            if (CR_BIT(ctx, 2)) break;
                                        }
                                        R(3) = gm_u32(R(5) + 8);
                                        R(6) = R(6) + 1;
                                        cr_cmp_s(ctx, 0, (int32_t)R(3), 4);
                                        if (CR_BIT(ctx, 2)) {
                                            R(3) = gm_u32(R(5) + 12);
                                            cr_cmp_s(ctx, 0, (int32_t)R(3), 19);
                                            if (CR_BIT(ctx, 2)) break;
                                        }
                                        R(5) = R(5) + 16;
                                        R(6) = R(6) + 1;
                                        ctx->ctr--;
                                        if (ctx->ctr == 0) {
                                            R(6) = 0xFFFFFFFFu;
                                            break;
                                        }
                                        GM_LOOP();
                                    }
                                    R(3) = 37;
                                    R(9) = HB_GROUP_PAIRS;
                                    R(5) = 0;
                                    ctx->ctr = R(3);
                                    R(0) = R(0) | 0x0u;
                                    for (;;) {
                                        R(3) = gm_u32(R(9) + 0);
                                        cr_cmp_s(ctx, 0, (int32_t)R(3), 5);
                                        if (CR_BIT(ctx, 2)) {
                                            R(3) = gm_u32(R(9) + 4);
                                            cr_cmp_s(ctx, 0, (int32_t)R(3), 20);
                                            if (CR_BIT(ctx, 2)) break;
                                        }
                                        R(3) = gm_u32(R(9) + 8);
                                        R(5) = R(5) + 1;
                                        cr_cmp_s(ctx, 0, (int32_t)R(3), 5);
                                        if (CR_BIT(ctx, 2)) {
                                            R(3) = gm_u32(R(9) + 12);
                                            cr_cmp_s(ctx, 0, (int32_t)R(3), 20);
                                            if (CR_BIT(ctx, 2)) break;
                                        }
                                        R(9) = R(9) + 16;
                                        R(5) = R(5) + 1;
                                        ctx->ctr--;
                                        if (ctx->ctr == 0) {
                                            R(5) = 0xFFFFFFFFu;
                                            break;
                                        }
                                        GM_LOOP();
                                    }
                                    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
                                    if (!CR_BIT(ctx, 2)) {
                                        R(0) = 0;
                                    } else {
                                        R(3) = rotl32(R(8), 2) & 0xFFFFFFFCu;
                                        R(3) = R(26) + R(3);
                                        R(3) = gm_u32(R(3) + 752);
                                        R(3) = gm_u32(R(3) + 20);
                                        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
                                        if (CR_BIT(ctx, 2)) {
                                            R(0) = 0;
                                        } else {
                                            R(3) = rotl32(R(7), 2) & 0xFFFFFFFCu;
                                            R(3) = R(26) + R(3);
                                            R(3) = gm_u32(R(3) + 752);
                                            R(3) = gm_u32(R(3) + 20);
                                            cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
                                            if (CR_BIT(ctx, 2)) {
                                                R(0) = 0;
                                            } else {
                                                R(3) = rotl32(R(6), 2) & 0xFFFFFFFCu;
                                                R(3) = R(26) + R(3);
                                                R(3) = gm_u32(R(3) + 752);
                                                R(3) = gm_u32(R(3) + 20);
                                                cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
                                                if (CR_BIT(ctx, 2)) {
                                                    R(0) = 0;
                                                } else {
                                                    R(3) = rotl32(R(5), 2) & 0xFFFFFFFCu;
                                                    R(3) = R(26) + R(3);
                                                    R(3) = gm_u32(R(3) + 752);
                                                    R(3) = gm_u32(R(3) + 20);
                                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
                                                    if (CR_BIT(ctx, 2)) R(0) = 0;
                                                }
                                            }
                                        }
                                    }
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                                    if (CR_BIT(ctx, 2)) {
                                        gm_set_u32(R(26) + 112, R(29));
                                    } else {
                                        R(0) = rotl32(R(29), 2) & 0xFFFFFFFCu;
                                        R(3) = R(26) + R(0);
                                        NV_R(28, gm_u32(R(3) + 752));
                                        R(3) = R(28);
                                        BL(0x8017A87Cu, hle_fn_80171400);
                                        R(0) = 1;
                                        gm_set_u32(R(28) + 20, R(0));
                                        R(3) = 0;
                                        R(0) = gm_u32(R(26) + 104);
                                        gm_set_u32(R(26) + 120, R(29));
                                        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
                                        gm_set_u32(R(26) + 112, R(3));
                                        if (CR_BIT(ctx, 1)) {
                                            R(4) = gm_u32(R(26) + 4);
                                            R(3) = 0;
                                            R(12) = gm_u32(R(4) + 20);
                                            cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                                            if (!CR_BIT(ctx, 2)) {
                                                R(3) = 5;
                                                R(4) = 4;
                                                ctx->ctr = R(12);
                                                { ctx->lr = 0x8017A8C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                            }
                                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                            if (CR_BIT(ctx, 2)) {
                                                R(3) = 4;
                                                BL(0x8017A8D0u, hle_fn_801747A0);
                                            }
                                            R(0) = 0;
                                            gm_set_u32(R(26) + 104, R(0));
                                        }
                                        NV_R(28, 1);
                                    }
                                }
                            } else {
                                R(0) = 37;
                                R(3) = HB_GROUP_PAIRS;
                                NV_R(29, 0);
                                ctx->ctr = R(0);
                                R(0) = R(0) | 0x0u;
                                for (;;) {
                                    R(0) = gm_u32(R(3) + 0);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
                                    if (CR_BIT(ctx, 2)) {
                                        R(0) = gm_u32(R(3) + 4);
                                        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
                                        if (CR_BIT(ctx, 2)) break;
                                    }
                                    R(0) = gm_u32(R(3) + 8);
                                    NV_R(29, R(29) + 1);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
                                    if (CR_BIT(ctx, 2)) {
                                        R(0) = gm_u32(R(3) + 12);
                                        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
                                        if (CR_BIT(ctx, 2)) break;
                                    }
                                    R(3) = R(3) + 16;
                                    NV_R(29, R(29) + 1);
                                    ctx->ctr--;
                                    if (ctx->ctr == 0) {
                                        NV_R(29, 0 - 1);
                                        break;
                                    }
                                    GM_LOOP();
                                }
                                R(3) = 37;
                                R(5) = HB_GROUP_PAIRS;
                                R(0) = 1;
                                R(8) = 0;
                                ctx->ctr = R(3);
                                for (;;) {
                                    R(3) = gm_u32(R(5) + 0);
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 4);
                                    if (CR_BIT(ctx, 2)) {
                                        R(3) = gm_u32(R(5) + 4);
                                        cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
                                        if (CR_BIT(ctx, 2)) break;
                                    }
                                    R(3) = gm_u32(R(5) + 8);
                                    R(8) = R(8) + 1;
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 4);
                                    if (CR_BIT(ctx, 2)) {
                                        R(3) = gm_u32(R(5) + 12);
                                        cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
                                        if (CR_BIT(ctx, 2)) break;
                                    }
                                    R(5) = R(5) + 16;
                                    R(8) = R(8) + 1;
                                    ctx->ctr--;
                                    if (ctx->ctr == 0) {
                                        R(8) = 0xFFFFFFFFu;
                                        break;
                                    }
                                    GM_LOOP();
                                }
                                R(3) = 37;
                                R(5) = HB_GROUP_PAIRS;
                                R(7) = 0;
                                ctx->ctr = R(3);
                                R(0) = R(0) | 0x0u;
                                for (;;) {
                                    R(3) = gm_u32(R(5) + 0);
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 5);
                                    if (CR_BIT(ctx, 2)) {
                                        R(3) = gm_u32(R(5) + 4);
                                        cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
                                        if (CR_BIT(ctx, 2)) break;
                                    }
                                    R(3) = gm_u32(R(5) + 8);
                                    R(7) = R(7) + 1;
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 5);
                                    if (CR_BIT(ctx, 2)) {
                                        R(3) = gm_u32(R(5) + 12);
                                        cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
                                        if (CR_BIT(ctx, 2)) break;
                                    }
                                    R(5) = R(5) + 16;
                                    R(7) = R(7) + 1;
                                    ctx->ctr--;
                                    if (ctx->ctr == 0) {
                                        R(7) = 0xFFFFFFFFu;
                                        break;
                                    }
                                    GM_LOOP();
                                }
                                R(3) = 37;
                                R(5) = HB_GROUP_PAIRS;
                                R(6) = 0;
                                ctx->ctr = R(3);
                                R(0) = R(0) | 0x0u;
                                for (;;) {
                                    R(3) = gm_u32(R(5) + 0);
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 4);
                                    if (CR_BIT(ctx, 2)) {
                                        R(3) = gm_u32(R(5) + 4);
                                        cr_cmp_s(ctx, 0, (int32_t)R(3), 19);
                                        if (CR_BIT(ctx, 2)) break;
                                    }
                                    R(3) = gm_u32(R(5) + 8);
                                    R(6) = R(6) + 1;
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 4);
                                    if (CR_BIT(ctx, 2)) {
                                        R(3) = gm_u32(R(5) + 12);
                                        cr_cmp_s(ctx, 0, (int32_t)R(3), 19);
                                        if (CR_BIT(ctx, 2)) break;
                                    }
                                    R(5) = R(5) + 16;
                                    R(6) = R(6) + 1;
                                    ctx->ctr--;
                                    if (ctx->ctr == 0) {
                                        R(6) = 0xFFFFFFFFu;
                                        break;
                                    }
                                    GM_LOOP();
                                }
                                R(3) = 37;
                                R(9) = HB_GROUP_PAIRS;
                                R(5) = 0;
                                ctx->ctr = R(3);
                                R(0) = R(0) | 0x0u;
                                for (;;) {
                                    R(3) = gm_u32(R(9) + 0);
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 5);
                                    if (CR_BIT(ctx, 2)) {
                                        R(3) = gm_u32(R(9) + 4);
                                        cr_cmp_s(ctx, 0, (int32_t)R(3), 20);
                                        if (CR_BIT(ctx, 2)) break;
                                    }
                                    R(3) = gm_u32(R(9) + 8);
                                    R(5) = R(5) + 1;
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 5);
                                    if (CR_BIT(ctx, 2)) {
                                        R(3) = gm_u32(R(9) + 12);
                                        cr_cmp_s(ctx, 0, (int32_t)R(3), 20);
                                        if (CR_BIT(ctx, 2)) break;
                                    }
                                    R(9) = R(9) + 16;
                                    R(5) = R(5) + 1;
                                    ctx->ctr--;
                                    if (ctx->ctr == 0) {
                                        R(5) = 0xFFFFFFFFu;
                                        break;
                                    }
                                    GM_LOOP();
                                }
                                cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
                                if (!CR_BIT(ctx, 2)) {
                                    R(0) = 0;
                                } else {
                                    R(3) = rotl32(R(8), 2) & 0xFFFFFFFCu;
                                    R(3) = R(26) + R(3);
                                    R(3) = gm_u32(R(3) + 752);
                                    R(3) = gm_u32(R(3) + 20);
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
                                    if (CR_BIT(ctx, 2)) {
                                        R(0) = 0;
                                    } else {
                                        R(3) = rotl32(R(7), 2) & 0xFFFFFFFCu;
                                        R(3) = R(26) + R(3);
                                        R(3) = gm_u32(R(3) + 752);
                                        R(3) = gm_u32(R(3) + 20);
                                        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
                                        if (CR_BIT(ctx, 2)) {
                                            R(0) = 0;
                                        } else {
                                            R(3) = rotl32(R(6), 2) & 0xFFFFFFFCu;
                                            R(3) = R(26) + R(3);
                                            R(3) = gm_u32(R(3) + 752);
                                            R(3) = gm_u32(R(3) + 20);
                                            cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
                                            if (CR_BIT(ctx, 2)) {
                                                R(0) = 0;
                                            } else {
                                                R(3) = rotl32(R(5), 2) & 0xFFFFFFFCu;
                                                R(3) = R(26) + R(3);
                                                R(3) = gm_u32(R(3) + 752);
                                                R(3) = gm_u32(R(3) + 20);
                                                cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
                                                if (CR_BIT(ctx, 2)) R(0) = 0;
                                            }
                                        }
                                    }
                                }
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                                if (CR_BIT(ctx, 2)) {
                                    gm_set_u32(R(26) + 112, R(29));
                                } else {
                                    R(0) = rotl32(R(29), 2) & 0xFFFFFFFCu;
                                    R(3) = R(26) + R(0);
                                    NV_R(28, gm_u32(R(3) + 752));
                                    R(3) = R(28);
                                    BL(0x8017A5A4u, hle_fn_80171400);
                                    R(0) = 1;
                                    gm_set_u32(R(28) + 20, R(0));
                                    R(3) = 0;
                                    R(0) = gm_u32(R(26) + 104);
                                    gm_set_u32(R(26) + 120, R(29));
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
                                    gm_set_u32(R(26) + 112, R(3));
                                    if (CR_BIT(ctx, 1)) {
                                        R(4) = gm_u32(R(26) + 4);
                                        R(3) = 0;
                                        R(12) = gm_u32(R(4) + 20);
                                        cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                                        if (!CR_BIT(ctx, 2)) {
                                            R(3) = 5;
                                            R(4) = 4;
                                            ctx->ctr = R(12);
                                            { ctx->lr = 0x8017A5E8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                        }
                                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                        if (CR_BIT(ctx, 2)) {
                                            R(3) = 4;
                                            BL(0x8017A5F8u, hle_fn_801747A0);
                                        }
                                        R(0) = 0;
                                        gm_set_u32(R(26) + 104, R(0));
                                    }
                                    NV_R(28, 1);
                                }
                            }
                            break;
                        }
                        case 0x8017A8E8u: {
                            cr_cmp_s(ctx, 0, (int32_t)R(5), 1);
                            if (CR_BIT(ctx, 2)) {
                                R(0) = 37;
                                R(4) = HB_GROUP_PAIRS;
                                R(3) = 0;
                                ctx->ctr = R(0);
                                for (;;) {
                                    R(0) = gm_u32(R(4) + 0);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 6);
                                    if (CR_BIT(ctx, 2)) {
                                        R(0) = gm_u32(R(4) + 4);
                                        cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
                                        if (CR_BIT(ctx, 2)) break;
                                    }
                                    R(0) = gm_u32(R(4) + 8);
                                    R(3) = R(3) + 1;
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 6);
                                    if (CR_BIT(ctx, 2)) {
                                        R(0) = gm_u32(R(4) + 12);
                                        cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
                                        if (CR_BIT(ctx, 2)) break;
                                    }
                                    R(4) = R(4) + 16;
                                    R(3) = R(3) + 1;
                                    ctx->ctr--;
                                    if (ctx->ctr == 0) {
                                        R(3) = 0xFFFFFFFFu;
                                        break;
                                    }
                                    GM_LOOP();
                                }
                                R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                                R(3) = R(26) + R(0);
                                NV_R(28, gm_u32(R(3) + 752));
                                R(3) = R(28);
                                BL(0x8017A960u, hle_fn_80171400);
                                R(0) = 1;
                                gm_set_u32(R(28) + 20, R(0));
                                R(0) = gm_u32(R(26) + 104);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
                                if (CR_BIT(ctx, 1)) {
                                    R(4) = gm_u32(R(26) + 4);
                                    R(3) = 0;
                                    R(12) = gm_u32(R(4) + 20);
                                    cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                                    if (!CR_BIT(ctx, 2)) {
                                        R(3) = 5;
                                        R(4) = 4;
                                        ctx->ctr = R(12);
                                        { ctx->lr = 0x8017A998u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                    }
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                    if (CR_BIT(ctx, 2)) {
                                        R(3) = 4;
                                        BL(0x8017A9A8u, hle_fn_801747A0);
                                    }
                                    R(0) = 0;
                                    gm_set_u32(R(26) + 104, R(0));
                                }
                                NV_R(28, 1);
                            }
                            break;
                        }
                        case 0x8017A9B8u: {
                            cr_cmp_s(ctx, 0, (int32_t)R(5), 1);
                            if (CR_BIT(ctx, 2)) {
                                R(0) = 37;
                                R(4) = HB_GROUP_PAIRS;
                                R(3) = 0;
                                ctx->ctr = R(0);
                                for (;;) {
                                    R(0) = gm_u32(R(4) + 0);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 7);
                                    if (CR_BIT(ctx, 2)) {
                                        R(0) = gm_u32(R(4) + 4);
                                        cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
                                        if (CR_BIT(ctx, 2)) break;
                                    }
                                    R(0) = gm_u32(R(4) + 8);
                                    R(3) = R(3) + 1;
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 7);
                                    if (CR_BIT(ctx, 2)) {
                                        R(0) = gm_u32(R(4) + 12);
                                        cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
                                        if (CR_BIT(ctx, 2)) break;
                                    }
                                    R(4) = R(4) + 16;
                                    R(3) = R(3) + 1;
                                    ctx->ctr--;
                                    if (ctx->ctr == 0) {
                                        R(3) = 0xFFFFFFFFu;
                                        break;
                                    }
                                    GM_LOOP();
                                }
                                R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                                R(3) = R(26) + R(0);
                                NV_R(28, gm_u32(R(3) + 752));
                                R(3) = R(28);
                                BL(0x8017AA30u, hle_fn_80171400);
                                R(0) = 1;
                                gm_set_u32(R(28) + 20, R(0));
                                R(0) = gm_u32(R(26) + 104);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
                                if (CR_BIT(ctx, 1)) {
                                    R(4) = gm_u32(R(26) + 4);
                                    R(3) = 0;
                                    R(12) = gm_u32(R(4) + 20);
                                    cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                                    if (!CR_BIT(ctx, 2)) {
                                        R(3) = 5;
                                        R(4) = 4;
                                        ctx->ctr = R(12);
                                        { ctx->lr = 0x8017AA68u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                    }
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                    if (CR_BIT(ctx, 2)) {
                                        R(3) = 4;
                                        BL(0x8017AA78u, hle_fn_801747A0);
                                    }
                                    R(0) = 0;
                                    gm_set_u32(R(26) + 104, R(0));
                                }
                                NV_R(28, 1);
                            }
                            break;
                        }
                        case 0x8017AA88u: {
                            cr_cmp_s(ctx, 0, (int32_t)R(5), 1);
                            if (CR_BIT(ctx, 2)) {
                                R(0) = 37;
                                R(4) = HB_GROUP_PAIRS;
                                R(3) = 0;
                                ctx->ctr = R(0);
                                for (;;) {
                                    R(0) = gm_u32(R(4) + 0);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 8);
                                    if (CR_BIT(ctx, 2)) {
                                        R(0) = gm_u32(R(4) + 4);
                                        cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
                                        if (CR_BIT(ctx, 2)) break;
                                    }
                                    R(0) = gm_u32(R(4) + 8);
                                    R(3) = R(3) + 1;
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 8);
                                    if (CR_BIT(ctx, 2)) {
                                        R(0) = gm_u32(R(4) + 12);
                                        cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
                                        if (CR_BIT(ctx, 2)) break;
                                    }
                                    R(4) = R(4) + 16;
                                    R(3) = R(3) + 1;
                                    ctx->ctr--;
                                    if (ctx->ctr == 0) {
                                        R(3) = 0xFFFFFFFFu;
                                        break;
                                    }
                                    GM_LOOP();
                                }
                                R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                                R(3) = R(26) + R(0);
                                NV_R(28, gm_u32(R(3) + 752));
                                R(3) = R(28);
                                BL(0x8017AB00u, hle_fn_80171400);
                                R(0) = 1;
                                gm_set_u32(R(28) + 20, R(0));
                                R(0) = gm_u32(R(26) + 104);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
                                if (CR_BIT(ctx, 1)) {
                                    R(4) = gm_u32(R(26) + 4);
                                    R(3) = 0;
                                    R(12) = gm_u32(R(4) + 20);
                                    cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                                    if (!CR_BIT(ctx, 2)) {
                                        R(3) = 5;
                                        R(4) = 4;
                                        ctx->ctr = R(12);
                                        { ctx->lr = 0x8017AB38u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                    }
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                    if (CR_BIT(ctx, 2)) {
                                        R(3) = 4;
                                        BL(0x8017AB48u, hle_fn_801747A0);
                                    }
                                    R(0) = 0;
                                    gm_set_u32(R(26) + 104, R(0));
                                }
                                NV_R(28, 1);
                            }
                            break;
                        }
                        case 0x8017AB58u: {
                            cr_cmp_s(ctx, 0, (int32_t)R(5), 1);
                            if (CR_BIT(ctx, 2)) {
                                R(0) = 37;
                                R(4) = HB_GROUP_PAIRS;
                                R(3) = 0;
                                ctx->ctr = R(0);
                                for (;;) {
                                    R(0) = gm_u32(R(4) + 0);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 9);
                                    if (CR_BIT(ctx, 2)) {
                                        R(0) = gm_u32(R(4) + 4);
                                        cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
                                        if (CR_BIT(ctx, 2)) break;
                                    }
                                    R(0) = gm_u32(R(4) + 8);
                                    R(3) = R(3) + 1;
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 9);
                                    if (CR_BIT(ctx, 2)) {
                                        R(0) = gm_u32(R(4) + 12);
                                        cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
                                        if (CR_BIT(ctx, 2)) break;
                                    }
                                    R(4) = R(4) + 16;
                                    R(3) = R(3) + 1;
                                    ctx->ctr--;
                                    if (ctx->ctr == 0) {
                                        R(3) = 0xFFFFFFFFu;
                                        break;
                                    }
                                    GM_LOOP();
                                }
                                R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                                R(3) = R(26) + R(0);
                                NV_R(28, gm_u32(R(3) + 752));
                                R(3) = R(28);
                                BL(0x8017ABD0u, hle_fn_80171400);
                                R(0) = 1;
                                gm_set_u32(R(28) + 20, R(0));
                                R(0) = gm_u32(R(26) + 104);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
                                if (CR_BIT(ctx, 1)) {
                                    R(4) = gm_u32(R(26) + 4);
                                    R(3) = 0;
                                    R(12) = gm_u32(R(4) + 20);
                                    cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                                    if (!CR_BIT(ctx, 2)) {
                                        R(3) = 5;
                                        R(4) = 4;
                                        ctx->ctr = R(12);
                                        { ctx->lr = 0x8017AC08u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                    }
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                    if (CR_BIT(ctx, 2)) {
                                        R(3) = 4;
                                        BL(0x8017AC18u, hle_fn_801747A0);
                                    }
                                    R(0) = 0;
                                    gm_set_u32(R(26) + 104, R(0));
                                }
                                NV_R(28, 1);
                            }
                            break;
                        }
                        case 0x8017AC28u: {
                            cr_cmp_s(ctx, 0, (int32_t)R(5), 1);
                            if (CR_BIT(ctx, 2)) {
                                R(0) = 37;
                                R(4) = HB_GROUP_PAIRS;
                                R(3) = 0;
                                ctx->ctr = R(0);
                                for (;;) {
                                    R(0) = gm_u32(R(4) + 0);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 10);
                                    if (CR_BIT(ctx, 2)) {
                                        R(0) = gm_u32(R(4) + 4);
                                        cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
                                        if (CR_BIT(ctx, 2)) break;
                                    }
                                    R(0) = gm_u32(R(4) + 8);
                                    R(3) = R(3) + 1;
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 10);
                                    if (CR_BIT(ctx, 2)) {
                                        R(0) = gm_u32(R(4) + 12);
                                        cr_cmp_s(ctx, 0, (int32_t)R(0), 4);
                                        if (CR_BIT(ctx, 2)) break;
                                    }
                                    R(4) = R(4) + 16;
                                    R(3) = R(3) + 1;
                                    ctx->ctr--;
                                    if (ctx->ctr == 0) {
                                        R(3) = 0xFFFFFFFFu;
                                        break;
                                    }
                                    GM_LOOP();
                                }
                                R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                                R(3) = R(26) + R(0);
                                NV_R(28, gm_u32(R(3) + 752));
                                R(3) = R(28);
                                BL(0x8017ACA0u, hle_fn_80171400);
                                R(0) = 1;
                                gm_set_u32(R(28) + 20, R(0));
                                R(0) = gm_u32(R(26) + 104);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
                                if (CR_BIT(ctx, 1)) {
                                    R(4) = gm_u32(R(26) + 4);
                                    R(3) = 0;
                                    R(12) = gm_u32(R(4) + 20);
                                    cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                                    if (!CR_BIT(ctx, 2)) {
                                        R(3) = 5;
                                        R(4) = 4;
                                        ctx->ctr = R(12);
                                        { ctx->lr = 0x8017ACD8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                    }
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                    if (CR_BIT(ctx, 2)) {
                                        R(3) = 4;
                                        BL(0x8017ACE8u, hle_fn_801747A0);
                                    }
                                    R(0) = 0;
                                    gm_set_u32(R(26) + 104, R(0));
                                }
                                NV_R(28, 1);
                            }
                            break;
                        }
                        case 0x8017ACF8u: {
                            cr_cmp_s(ctx, 0, (int32_t)R(5), 2);
                            if (CR_BIT(ctx, 2)) {
                                R(0) = 37;
                                R(4) = HB_GROUP_PAIRS;
                                R(3) = 0;
                                ctx->ctr = R(0);
                                for (;;) {
                                    R(0) = gm_u32(R(4) + 0);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 17);
                                    if (CR_BIT(ctx, 2)) {
                                        R(0) = gm_u32(R(4) + 4);
                                        cr_cmp_s(ctx, 0, (int32_t)R(0), 11);
                                        if (CR_BIT(ctx, 2)) break;
                                    }
                                    R(0) = gm_u32(R(4) + 8);
                                    R(3) = R(3) + 1;
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 17);
                                    if (CR_BIT(ctx, 2)) {
                                        R(0) = gm_u32(R(4) + 12);
                                        cr_cmp_s(ctx, 0, (int32_t)R(0), 11);
                                        if (CR_BIT(ctx, 2)) break;
                                    }
                                    R(4) = R(4) + 16;
                                    R(3) = R(3) + 1;
                                    ctx->ctr--;
                                    if (ctx->ctr == 0) {
                                        R(3) = 0xFFFFFFFFu;
                                        break;
                                    }
                                    GM_LOOP();
                                }
                                R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                                R(3) = R(26) + R(0);
                                NV_R(28, gm_u32(R(3) + 752));
                                R(3) = R(28);
                                BL(0x8017AD70u, hle_fn_80171400);
                                R(0) = 1;
                                gm_set_u32(R(28) + 20, R(0));
                                R(0) = gm_u32(R(26) + 104);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
                                if (CR_BIT(ctx, 1)) {
                                    R(4) = gm_u32(R(26) + 4);
                                    R(3) = 0;
                                    R(12) = gm_u32(R(4) + 20);
                                    cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                                    if (!CR_BIT(ctx, 2)) {
                                        R(3) = 5;
                                        R(4) = 4;
                                        ctx->ctr = R(12);
                                        { ctx->lr = 0x8017ADA8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                    }
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                    if (CR_BIT(ctx, 2)) {
                                        R(3) = 4;
                                        BL(0x8017ADB8u, hle_fn_801747A0);
                                    }
                                    R(0) = 0;
                                    gm_set_u32(R(26) + 104, R(0));
                                }
                                NV_R(28, 1);
                            }
                            break;
                        }
                        case 0x8017ADC8u: {
                            cr_cmp_s(ctx, 0, (int32_t)R(5), 2);
                            if (CR_BIT(ctx, 2)) {
                                R(0) = 37;
                                R(4) = HB_GROUP_PAIRS;
                                R(3) = 0;
                                ctx->ctr = R(0);
                                for (;;) {
                                    R(0) = gm_u32(R(4) + 0);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 18);
                                    if (CR_BIT(ctx, 2)) {
                                        R(0) = gm_u32(R(4) + 4);
                                        cr_cmp_s(ctx, 0, (int32_t)R(0), 11);
                                        if (CR_BIT(ctx, 2)) break;
                                    }
                                    R(0) = gm_u32(R(4) + 8);
                                    R(3) = R(3) + 1;
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 18);
                                    if (CR_BIT(ctx, 2)) {
                                        R(0) = gm_u32(R(4) + 12);
                                        cr_cmp_s(ctx, 0, (int32_t)R(0), 11);
                                        if (CR_BIT(ctx, 2)) break;
                                    }
                                    R(4) = R(4) + 16;
                                    R(3) = R(3) + 1;
                                    ctx->ctr--;
                                    if (ctx->ctr == 0) {
                                        R(3) = 0xFFFFFFFFu;
                                        break;
                                    }
                                    GM_LOOP();
                                }
                                R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                                R(3) = R(26) + R(0);
                                NV_R(28, gm_u32(R(3) + 752));
                                R(3) = R(28);
                                BL(0x8017AE40u, hle_fn_80171400);
                                R(0) = 1;
                                gm_set_u32(R(28) + 20, R(0));
                                R(0) = gm_u32(R(26) + 104);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
                                if (CR_BIT(ctx, 1)) {
                                    R(4) = gm_u32(R(26) + 4);
                                    R(3) = 0;
                                    R(12) = gm_u32(R(4) + 20);
                                    cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                                    if (!CR_BIT(ctx, 2)) {
                                        R(3) = 5;
                                        R(4) = 4;
                                        ctx->ctr = R(12);
                                        { ctx->lr = 0x8017AE78u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                    }
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                    if (CR_BIT(ctx, 2)) {
                                        R(3) = 4;
                                        BL(0x8017AE88u, hle_fn_801747A0);
                                    }
                                    R(0) = 0;
                                    gm_set_u32(R(26) + 104, R(0));
                                }
                                NV_R(28, 1);
                            }
                            break;
                        }
                        default: ppc_call_indirect(ctx, base, ctx->ctr); return;     /* (outside the table) */
                        }
                    }
                }
            }
        }
    }
    R(3) = gm_u32(R(26) + 12);
    R(4) = R(3) + 1;
    cr_cmp_s(ctx, 0, (int32_t)R(31), (int32_t)R(4));
    int go2 = 0;
    if (CR_BIT(ctx, 2)) {
        go2 = 1;
    } else {
        R(0) = R(3) + 9;
        cr_cmp_s(ctx, 0, (int32_t)R(31), (int32_t)R(0));
        if (!CR_BIT(ctx, 2)) {
            R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
            R(4) = R(26) + R(0);
            R(3) = gm_u32(R(4) + 32);
            R(0) = R(3) + 1;
            gm_set_u32(R(4) + 32, R(0));
        } else {
            go2 = 1;
        }
    }
    if (go2) {
        R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
        R(4) = R(26) + R(0);
        R(3) = gm_u32(R(4) + 32);
        R(0) = R(3) + 1;
        gm_set_u32(R(4) + 32, R(0));
        R(3) = gm_u32(R(26) + 12);
        R(0) = R(3) + 9;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(4) = R(26) + R(0);
        R(3) = gm_u32(R(4) + 32);
        R(0) = R(3) + 1;
        gm_set_u32(R(4) + 32, R(0));
    }
    cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(27) + 0);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(4) = R(26) + R(0);
            R(3) = gm_u32(R(4) + 684);
            R(0) = gm_u8(R(3) + 28);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                LFS(1, R(4) + 544);
                LFS(0, HB_GROUP_PAIRS_278);
                cr_fcmp(ctx, 0, F(1), F(0));
                CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                if (CR_BIT(ctx, 2)) {
                    LFS(0, D_802F5DE0_1C);
                    STFS(R(4) + 528, 0);
                    R(0) = gm_u32(R(27) + 0);
                    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                    R(3) = R(26) + R(0);
                    R(3) = gm_u32(R(3) + 684);
                    BL(0x8017AF54u, hle_fn_80173880);
                }
            }
        }
    }
    R(11) = R(1) + 32;
}

/* 0x8017AF70 fn_8017AF70 (by use) - HomeButton::startLeftEvent(pane): the pointer leaves it
   called by: hb_on_event */
static void hb_start_left(GM_CTX) {
    I2_FN(0x8017AF70u);
    NV_R(30, R(3));
    BL(0x8017AF90u, hle_fn_8017CF10);
    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
    R(6) = R(30) + R(0);
    R(4) = gm_u32(R(6) + 32);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (CR_BIT(ctx, 1)) {
        R(5) = gm_u32(R(30) + 12);
        R(7) = R(5) + 1;
        cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(7));
        int go1 = 0;
        if (CR_BIT(ctx, 2)) {
            go1 = 1;
        } else {
            R(0) = R(5) + 9;
            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(4) - 1;
                gm_set_u32(R(6) + 32, R(0));
            } else {
                go1 = 1;
            }
        }
        if (go1) {
            R(0) = rotl32(R(7), 2) & 0xFFFFFFFCu;
            R(5) = R(30) + R(0);
            R(4) = gm_u32(R(5) + 32);
            R(0) = R(4) - 1;
            gm_set_u32(R(5) + 32, R(0));
            R(4) = gm_u32(R(30) + 12);
            R(0) = R(4) + 9;
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(5) = R(30) + R(0);
            R(4) = gm_u32(R(5) + 32);
            R(0) = R(4) - 1;
            gm_set_u32(R(5) + 32, R(0));
        }
    }
    R(4) = gm_u32(R(30) + 20);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
    if (CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), -1);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(6) + 32);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(5) = gm_u32(R(30) + 0);
                cr_cmp_s(ctx, 0, (int32_t)R(5), 2);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(30) + 12);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                    if (CR_BIT(ctx, 0)) {
                        R(0) = gm_u32(R(30) + 16);
                        R(5) = HB_MAIN_PAIRS;
                        R(4) = 0;
                        ctx->ctr = R(0);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (!CR_BIT(ctx, 1)) {
                            R(4) = 0xFFFFFFFFu;
                        } else {
                            for (;;) {
                                R(0) = gm_u32(R(5) + 0);
                                cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                                if (CR_BIT(ctx, 2)) {
                                    R(0) = gm_u32(R(5) + 4);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
                                    if (CR_BIT(ctx, 2)) break;
                                }
                                R(5) = R(5) + 8;
                                R(4) = R(4) + 1;
                                ctx->ctr--;
                                if (ctx->ctr == 0) {
                                    R(4) = 0xFFFFFFFFu;
                                    break;
                                }
                                GM_LOOP();
                            }
                        }
                        R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                        R(3) = R(30) + R(0);
                        NV_R(30, gm_u32(R(3) + 704));
                        R(3) = R(30);
                        BL(0x8017B090u, hle_fn_80171400);
                        R(0) = 1;
                        gm_set_u32(R(30) + 20, R(0));
                        return;
                    }
                }
                R(0) = gm_u32(R(30) + 12);
                R(0) = R(3) - R(0);
                cr_cmp_u(ctx, 0, R(0), 0x9u);
                if (!CR_BIT(ctx, 1)) {
                    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                    R(3) = JUMPTABLE_8032AEE0;
                    R(3) = gm_u32(R(3) + R(0));
                    ctx->ctr = R(3);
                    switch (ctx->ctr) {
                    case 0x8017B0C4u: {
                        cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                        if (CR_BIT(ctx, 2)) {
                            cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
                            R(4) = 1;
                            if (!CR_BIT(ctx, 2)) {
                                R(4) = 0;
                            } else {
                                R(3) = gm_u32(R(30) + 1096);
                                R(0) = gm_u32(R(3) + 20);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                                if (CR_BIT(ctx, 2)) {
                                    R(4) = 0;
                                } else {
                                    R(3) = gm_u32(R(30) + 1060);
                                    R(0) = gm_u32(R(3) + 20);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                                    if (CR_BIT(ctx, 2)) R(4) = 0;
                                }
                            }
                            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                            if (CR_BIT(ctx, 2)) {
                                R(0) = 12;
                                gm_set_u32(R(30) + 108, R(0));
                            } else {
                                NV_R(31, gm_u32(R(30) + 1096));
                                R(3) = R(31);
                                BL(0x8017B110u, hle_fn_80171400);
                                R(0) = 1;
                                gm_set_u32(R(31) + 20, R(0));
                                R(3) = 12;
                                R(0) = 0;
                                gm_set_u32(R(30) + 116, R(3));
                                gm_set_u32(R(30) + 108, R(0));
                            }
                        }
                        break;
                    }
                    case 0x8017B138u: {
                        cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
                        if (!CR_BIT(ctx, 2)) {
                            cr_cmp_s(ctx, 0, (int32_t)R(5), 1);
                            if (CR_BIT(ctx, 2)) {
                                R(0) = 37;
                                R(3) = HB_GROUP_PAIRS;
                                NV_R(31, 0);
                                ctx->ctr = R(0);
                                for (;;) {
                                    R(0) = gm_u32(R(3) + 0);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
                                    if (CR_BIT(ctx, 2)) {
                                        R(0) = gm_u32(R(3) + 4);
                                        cr_cmp_s(ctx, 0, (int32_t)R(0), 20);
                                        if (CR_BIT(ctx, 2)) break;
                                    }
                                    R(0) = gm_u32(R(3) + 8);
                                    NV_R(31, R(31) + 1);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
                                    if (CR_BIT(ctx, 2)) {
                                        R(0) = gm_u32(R(3) + 12);
                                        cr_cmp_s(ctx, 0, (int32_t)R(0), 20);
                                        if (CR_BIT(ctx, 2)) break;
                                    }
                                    R(3) = R(3) + 16;
                                    NV_R(31, R(31) + 1);
                                    ctx->ctr--;
                                    if (ctx->ctr == 0) {
                                        NV_R(31, 0 - 1);
                                        break;
                                    }
                                    GM_LOOP();
                                }
                                R(3) = 37;
                                R(5) = HB_GROUP_PAIRS;
                                R(0) = 1;
                                R(8) = 0;
                                ctx->ctr = R(3);
                                R(0) = R(0) | 0x0u;
                                for (;;) {
                                    R(3) = gm_u32(R(5) + 0);
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 4);
                                    if (CR_BIT(ctx, 2)) {
                                        R(3) = gm_u32(R(5) + 4);
                                        cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
                                        if (CR_BIT(ctx, 2)) break;
                                    }
                                    R(3) = gm_u32(R(5) + 8);
                                    R(8) = R(8) + 1;
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 4);
                                    if (CR_BIT(ctx, 2)) {
                                        R(3) = gm_u32(R(5) + 12);
                                        cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
                                        if (CR_BIT(ctx, 2)) break;
                                    }
                                    R(5) = R(5) + 16;
                                    R(8) = R(8) + 1;
                                    ctx->ctr--;
                                    if (ctx->ctr == 0) {
                                        R(8) = 0xFFFFFFFFu;
                                        break;
                                    }
                                    GM_LOOP();
                                }
                                R(3) = 37;
                                R(5) = HB_GROUP_PAIRS;
                                R(7) = 0;
                                ctx->ctr = R(3);
                                for (;;) {
                                    R(3) = gm_u32(R(5) + 0);
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 5);
                                    if (CR_BIT(ctx, 2)) {
                                        R(3) = gm_u32(R(5) + 4);
                                        cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
                                        if (CR_BIT(ctx, 2)) break;
                                    }
                                    R(3) = gm_u32(R(5) + 8);
                                    R(7) = R(7) + 1;
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 5);
                                    if (CR_BIT(ctx, 2)) {
                                        R(3) = gm_u32(R(5) + 12);
                                        cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
                                        if (CR_BIT(ctx, 2)) break;
                                    }
                                    R(5) = R(5) + 16;
                                    R(7) = R(7) + 1;
                                    ctx->ctr--;
                                    if (ctx->ctr == 0) {
                                        R(7) = 0xFFFFFFFFu;
                                        break;
                                    }
                                    GM_LOOP();
                                }
                                R(3) = 37;
                                R(5) = HB_GROUP_PAIRS;
                                R(6) = 0;
                                ctx->ctr = R(3);
                                for (;;) {
                                    R(3) = gm_u32(R(5) + 0);
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 4);
                                    if (CR_BIT(ctx, 2)) {
                                        R(3) = gm_u32(R(5) + 4);
                                        cr_cmp_s(ctx, 0, (int32_t)R(3), 19);
                                        if (CR_BIT(ctx, 2)) break;
                                    }
                                    R(3) = gm_u32(R(5) + 8);
                                    R(6) = R(6) + 1;
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 4);
                                    if (CR_BIT(ctx, 2)) {
                                        R(3) = gm_u32(R(5) + 12);
                                        cr_cmp_s(ctx, 0, (int32_t)R(3), 19);
                                        if (CR_BIT(ctx, 2)) break;
                                    }
                                    R(5) = R(5) + 16;
                                    R(6) = R(6) + 1;
                                    ctx->ctr--;
                                    if (ctx->ctr == 0) {
                                        R(6) = 0xFFFFFFFFu;
                                        break;
                                    }
                                    GM_LOOP();
                                }
                                R(3) = 37;
                                R(9) = HB_GROUP_PAIRS;
                                R(5) = 0;
                                ctx->ctr = R(3);
                                for (;;) {
                                    R(3) = gm_u32(R(9) + 0);
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 5);
                                    if (CR_BIT(ctx, 2)) {
                                        R(3) = gm_u32(R(9) + 4);
                                        cr_cmp_s(ctx, 0, (int32_t)R(3), 20);
                                        if (CR_BIT(ctx, 2)) break;
                                    }
                                    R(3) = gm_u32(R(9) + 8);
                                    R(5) = R(5) + 1;
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 5);
                                    if (CR_BIT(ctx, 2)) {
                                        R(3) = gm_u32(R(9) + 12);
                                        cr_cmp_s(ctx, 0, (int32_t)R(3), 20);
                                        if (CR_BIT(ctx, 2)) break;
                                    }
                                    R(9) = R(9) + 16;
                                    R(5) = R(5) + 1;
                                    ctx->ctr--;
                                    if (ctx->ctr == 0) {
                                        R(5) = 0xFFFFFFFFu;
                                        break;
                                    }
                                    GM_LOOP();
                                }
                                cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
                                if (!CR_BIT(ctx, 2)) {
                                    R(0) = 0;
                                } else {
                                    R(3) = rotl32(R(8), 2) & 0xFFFFFFFCu;
                                    R(3) = R(30) + R(3);
                                    R(3) = gm_u32(R(3) + 752);
                                    R(3) = gm_u32(R(3) + 20);
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
                                    if (CR_BIT(ctx, 2)) {
                                        R(0) = 0;
                                    } else {
                                        R(3) = rotl32(R(7), 2) & 0xFFFFFFFCu;
                                        R(3) = R(30) + R(3);
                                        R(3) = gm_u32(R(3) + 752);
                                        R(3) = gm_u32(R(3) + 20);
                                        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
                                        if (CR_BIT(ctx, 2)) {
                                            R(0) = 0;
                                        } else {
                                            R(3) = rotl32(R(6), 2) & 0xFFFFFFFCu;
                                            R(3) = R(30) + R(3);
                                            R(3) = gm_u32(R(3) + 752);
                                            R(3) = gm_u32(R(3) + 20);
                                            cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
                                            if (CR_BIT(ctx, 2)) {
                                                R(0) = 0;
                                            } else {
                                                R(3) = rotl32(R(5), 2) & 0xFFFFFFFCu;
                                                R(3) = R(30) + R(3);
                                                R(3) = gm_u32(R(3) + 752);
                                                R(3) = gm_u32(R(3) + 20);
                                                cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
                                                if (CR_BIT(ctx, 2)) R(0) = 0;
                                            }
                                        }
                                    }
                                }
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                                if (CR_BIT(ctx, 2)) {
                                    gm_set_u32(R(30) + 112, R(31));
                                } else {
                                    R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
                                    R(3) = R(30) + R(0);
                                    NV_R(29, gm_u32(R(3) + 752));
                                    R(3) = R(29);
                                    BL(0x8017B64Cu, hle_fn_80171400);
                                    R(0) = 1;
                                    gm_set_u32(R(29) + 20, R(0));
                                    R(0) = 0;
                                    gm_set_u32(R(30) + 120, R(31));
                                    gm_set_u32(R(30) + 112, R(0));
                                }
                            }
                        } else {
                            R(0) = 37;
                            R(3) = HB_GROUP_PAIRS;
                            NV_R(31, 0);
                            ctx->ctr = R(0);
                            R(0) = R(0) | 0x0u;
                            for (;;) {
                                R(0) = gm_u32(R(3) + 0);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
                                if (CR_BIT(ctx, 2)) {
                                    R(0) = gm_u32(R(3) + 4);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
                                    if (CR_BIT(ctx, 2)) break;
                                }
                                R(0) = gm_u32(R(3) + 8);
                                NV_R(31, R(31) + 1);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
                                if (CR_BIT(ctx, 2)) {
                                    R(0) = gm_u32(R(3) + 12);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
                                    if (CR_BIT(ctx, 2)) break;
                                }
                                R(3) = R(3) + 16;
                                NV_R(31, R(31) + 1);
                                ctx->ctr--;
                                if (ctx->ctr == 0) {
                                    NV_R(31, 0 - 1);
                                    break;
                                }
                                GM_LOOP();
                            }
                            R(3) = 37;
                            R(5) = HB_GROUP_PAIRS;
                            R(0) = 1;
                            R(8) = 0;
                            ctx->ctr = R(3);
                            R(0) = R(0) | 0x0u;
                            for (;;) {
                                R(3) = gm_u32(R(5) + 0);
                                cr_cmp_s(ctx, 0, (int32_t)R(3), 4);
                                if (CR_BIT(ctx, 2)) {
                                    R(3) = gm_u32(R(5) + 4);
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
                                    if (CR_BIT(ctx, 2)) break;
                                }
                                R(3) = gm_u32(R(5) + 8);
                                R(8) = R(8) + 1;
                                cr_cmp_s(ctx, 0, (int32_t)R(3), 4);
                                if (CR_BIT(ctx, 2)) {
                                    R(3) = gm_u32(R(5) + 12);
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 2);
                                    if (CR_BIT(ctx, 2)) break;
                                }
                                R(5) = R(5) + 16;
                                R(8) = R(8) + 1;
                                ctx->ctr--;
                                if (ctx->ctr == 0) {
                                    R(8) = 0xFFFFFFFFu;
                                    break;
                                }
                                GM_LOOP();
                            }
                            R(3) = 37;
                            R(5) = HB_GROUP_PAIRS;
                            R(7) = 0;
                            ctx->ctr = R(3);
                            for (;;) {
                                R(3) = gm_u32(R(5) + 0);
                                cr_cmp_s(ctx, 0, (int32_t)R(3), 5);
                                if (CR_BIT(ctx, 2)) {
                                    R(3) = gm_u32(R(5) + 4);
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
                                    if (CR_BIT(ctx, 2)) break;
                                }
                                R(3) = gm_u32(R(5) + 8);
                                R(7) = R(7) + 1;
                                cr_cmp_s(ctx, 0, (int32_t)R(3), 5);
                                if (CR_BIT(ctx, 2)) {
                                    R(3) = gm_u32(R(5) + 12);
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 3);
                                    if (CR_BIT(ctx, 2)) break;
                                }
                                R(5) = R(5) + 16;
                                R(7) = R(7) + 1;
                                ctx->ctr--;
                                if (ctx->ctr == 0) {
                                    R(7) = 0xFFFFFFFFu;
                                    break;
                                }
                                GM_LOOP();
                            }
                            R(3) = 37;
                            R(5) = HB_GROUP_PAIRS;
                            R(6) = 0;
                            ctx->ctr = R(3);
                            for (;;) {
                                R(3) = gm_u32(R(5) + 0);
                                cr_cmp_s(ctx, 0, (int32_t)R(3), 4);
                                if (CR_BIT(ctx, 2)) {
                                    R(3) = gm_u32(R(5) + 4);
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 19);
                                    if (CR_BIT(ctx, 2)) break;
                                }
                                R(3) = gm_u32(R(5) + 8);
                                R(6) = R(6) + 1;
                                cr_cmp_s(ctx, 0, (int32_t)R(3), 4);
                                if (CR_BIT(ctx, 2)) {
                                    R(3) = gm_u32(R(5) + 12);
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 19);
                                    if (CR_BIT(ctx, 2)) break;
                                }
                                R(5) = R(5) + 16;
                                R(6) = R(6) + 1;
                                ctx->ctr--;
                                if (ctx->ctr == 0) {
                                    R(6) = 0xFFFFFFFFu;
                                    break;
                                }
                                GM_LOOP();
                            }
                            R(3) = 37;
                            R(9) = HB_GROUP_PAIRS;
                            R(5) = 0;
                            ctx->ctr = R(3);
                            for (;;) {
                                R(3) = gm_u32(R(9) + 0);
                                cr_cmp_s(ctx, 0, (int32_t)R(3), 5);
                                if (CR_BIT(ctx, 2)) {
                                    R(3) = gm_u32(R(9) + 4);
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 20);
                                    if (CR_BIT(ctx, 2)) break;
                                }
                                R(3) = gm_u32(R(9) + 8);
                                R(5) = R(5) + 1;
                                cr_cmp_s(ctx, 0, (int32_t)R(3), 5);
                                if (CR_BIT(ctx, 2)) {
                                    R(3) = gm_u32(R(9) + 12);
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 20);
                                    if (CR_BIT(ctx, 2)) break;
                                }
                                R(9) = R(9) + 16;
                                R(5) = R(5) + 1;
                                ctx->ctr--;
                                if (ctx->ctr == 0) {
                                    R(5) = 0xFFFFFFFFu;
                                    break;
                                }
                                GM_LOOP();
                            }
                            cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
                            if (!CR_BIT(ctx, 2)) {
                                R(0) = 0;
                            } else {
                                R(3) = rotl32(R(8), 2) & 0xFFFFFFFCu;
                                R(3) = R(30) + R(3);
                                R(3) = gm_u32(R(3) + 752);
                                R(3) = gm_u32(R(3) + 20);
                                cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
                                if (CR_BIT(ctx, 2)) {
                                    R(0) = 0;
                                } else {
                                    R(3) = rotl32(R(7), 2) & 0xFFFFFFFCu;
                                    R(3) = R(30) + R(3);
                                    R(3) = gm_u32(R(3) + 752);
                                    R(3) = gm_u32(R(3) + 20);
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
                                    if (CR_BIT(ctx, 2)) {
                                        R(0) = 0;
                                    } else {
                                        R(3) = rotl32(R(6), 2) & 0xFFFFFFFCu;
                                        R(3) = R(30) + R(3);
                                        R(3) = gm_u32(R(3) + 752);
                                        R(3) = gm_u32(R(3) + 20);
                                        cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
                                        if (CR_BIT(ctx, 2)) {
                                            R(0) = 0;
                                        } else {
                                            R(3) = rotl32(R(5), 2) & 0xFFFFFFFCu;
                                            R(3) = R(30) + R(3);
                                            R(3) = gm_u32(R(3) + 752);
                                            R(3) = gm_u32(R(3) + 20);
                                            cr_cmp_s(ctx, 0, (int32_t)R(3), 1);
                                            if (CR_BIT(ctx, 2)) R(0) = 0;
                                        }
                                    }
                                }
                            }
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                            if (CR_BIT(ctx, 2)) {
                                gm_set_u32(R(30) + 112, R(31));
                            } else {
                                R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
                                R(3) = R(30) + R(0);
                                NV_R(29, gm_u32(R(3) + 752));
                                R(3) = R(29);
                                BL(0x8017B3B4u, hle_fn_80171400);
                                R(0) = 1;
                                gm_set_u32(R(29) + 20, R(0));
                                R(0) = 0;
                                gm_set_u32(R(30) + 120, R(31));
                                gm_set_u32(R(30) + 112, R(0));
                            }
                        }
                        break;
                    }
                    case 0x8017B66Cu: {
                        cr_cmp_s(ctx, 0, (int32_t)R(5), 1);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = 37;
                            R(4) = HB_GROUP_PAIRS;
                            R(3) = 0;
                            ctx->ctr = R(0);
                            for (;;) {
                                R(0) = gm_u32(R(4) + 0);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 6);
                                if (CR_BIT(ctx, 2)) {
                                    R(0) = gm_u32(R(4) + 4);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 7);
                                    if (CR_BIT(ctx, 2)) break;
                                }
                                R(0) = gm_u32(R(4) + 8);
                                R(3) = R(3) + 1;
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 6);
                                if (CR_BIT(ctx, 2)) {
                                    R(0) = gm_u32(R(4) + 12);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 7);
                                    if (CR_BIT(ctx, 2)) break;
                                }
                                R(4) = R(4) + 16;
                                R(3) = R(3) + 1;
                                ctx->ctr--;
                                if (ctx->ctr == 0) {
                                    R(3) = 0xFFFFFFFFu;
                                    break;
                                }
                                GM_LOOP();
                            }
                            R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                            R(3) = R(30) + R(0);
                            NV_R(29, gm_u32(R(3) + 752));
                            R(3) = R(29);
                            BL(0x8017B6E8u, hle_fn_80171400);
                            R(0) = 1;
                            gm_set_u32(R(29) + 20, R(0));
                        }
                        break;
                    }
                    case 0x8017B6F4u: {
                        cr_cmp_s(ctx, 0, (int32_t)R(5), 1);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = 37;
                            R(4) = HB_GROUP_PAIRS;
                            R(3) = 0;
                            ctx->ctr = R(0);
                            for (;;) {
                                R(0) = gm_u32(R(4) + 0);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 7);
                                if (CR_BIT(ctx, 2)) {
                                    R(0) = gm_u32(R(4) + 4);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 7);
                                    if (CR_BIT(ctx, 2)) break;
                                }
                                R(0) = gm_u32(R(4) + 8);
                                R(3) = R(3) + 1;
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 7);
                                if (CR_BIT(ctx, 2)) {
                                    R(0) = gm_u32(R(4) + 12);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 7);
                                    if (CR_BIT(ctx, 2)) break;
                                }
                                R(4) = R(4) + 16;
                                R(3) = R(3) + 1;
                                ctx->ctr--;
                                if (ctx->ctr == 0) {
                                    R(3) = 0xFFFFFFFFu;
                                    break;
                                }
                                GM_LOOP();
                            }
                            R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                            R(3) = R(30) + R(0);
                            NV_R(29, gm_u32(R(3) + 752));
                            R(3) = R(29);
                            BL(0x8017B770u, hle_fn_80171400);
                            R(0) = 1;
                            gm_set_u32(R(29) + 20, R(0));
                        }
                        break;
                    }
                    case 0x8017B77Cu: {
                        cr_cmp_s(ctx, 0, (int32_t)R(5), 1);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = 37;
                            R(4) = HB_GROUP_PAIRS;
                            R(3) = 0;
                            ctx->ctr = R(0);
                            for (;;) {
                                R(0) = gm_u32(R(4) + 0);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 8);
                                if (CR_BIT(ctx, 2)) {
                                    R(0) = gm_u32(R(4) + 4);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 7);
                                    if (CR_BIT(ctx, 2)) break;
                                }
                                R(0) = gm_u32(R(4) + 8);
                                R(3) = R(3) + 1;
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 8);
                                if (CR_BIT(ctx, 2)) {
                                    R(0) = gm_u32(R(4) + 12);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 7);
                                    if (CR_BIT(ctx, 2)) break;
                                }
                                R(4) = R(4) + 16;
                                R(3) = R(3) + 1;
                                ctx->ctr--;
                                if (ctx->ctr == 0) {
                                    R(3) = 0xFFFFFFFFu;
                                    break;
                                }
                                GM_LOOP();
                            }
                            R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                            R(3) = R(30) + R(0);
                            NV_R(29, gm_u32(R(3) + 752));
                            R(3) = R(29);
                            BL(0x8017B7F8u, hle_fn_80171400);
                            R(0) = 1;
                            gm_set_u32(R(29) + 20, R(0));
                        }
                        break;
                    }
                    case 0x8017B804u: {
                        cr_cmp_s(ctx, 0, (int32_t)R(5), 1);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = 37;
                            R(4) = HB_GROUP_PAIRS;
                            R(3) = 0;
                            ctx->ctr = R(0);
                            for (;;) {
                                R(0) = gm_u32(R(4) + 0);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 9);
                                if (CR_BIT(ctx, 2)) {
                                    R(0) = gm_u32(R(4) + 4);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 7);
                                    if (CR_BIT(ctx, 2)) break;
                                }
                                R(0) = gm_u32(R(4) + 8);
                                R(3) = R(3) + 1;
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 9);
                                if (CR_BIT(ctx, 2)) {
                                    R(0) = gm_u32(R(4) + 12);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 7);
                                    if (CR_BIT(ctx, 2)) break;
                                }
                                R(4) = R(4) + 16;
                                R(3) = R(3) + 1;
                                ctx->ctr--;
                                if (ctx->ctr == 0) {
                                    R(3) = 0xFFFFFFFFu;
                                    break;
                                }
                                GM_LOOP();
                            }
                            R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                            R(3) = R(30) + R(0);
                            NV_R(29, gm_u32(R(3) + 752));
                            R(3) = R(29);
                            BL(0x8017B880u, hle_fn_80171400);
                            R(0) = 1;
                            gm_set_u32(R(29) + 20, R(0));
                        }
                        break;
                    }
                    case 0x8017B88Cu: {
                        cr_cmp_s(ctx, 0, (int32_t)R(5), 1);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = 37;
                            R(4) = HB_GROUP_PAIRS;
                            R(3) = 0;
                            ctx->ctr = R(0);
                            for (;;) {
                                R(0) = gm_u32(R(4) + 0);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 10);
                                if (CR_BIT(ctx, 2)) {
                                    R(0) = gm_u32(R(4) + 4);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 7);
                                    if (CR_BIT(ctx, 2)) break;
                                }
                                R(0) = gm_u32(R(4) + 8);
                                R(3) = R(3) + 1;
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 10);
                                if (CR_BIT(ctx, 2)) {
                                    R(0) = gm_u32(R(4) + 12);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 7);
                                    if (CR_BIT(ctx, 2)) break;
                                }
                                R(4) = R(4) + 16;
                                R(3) = R(3) + 1;
                                ctx->ctr--;
                                if (ctx->ctr == 0) {
                                    R(3) = 0xFFFFFFFFu;
                                    break;
                                }
                                GM_LOOP();
                            }
                            R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                            R(3) = R(30) + R(0);
                            NV_R(29, gm_u32(R(3) + 752));
                            R(3) = R(29);
                            BL(0x8017B908u, hle_fn_80171400);
                            R(0) = 1;
                            gm_set_u32(R(29) + 20, R(0));
                        }
                        break;
                    }
                    case 0x8017B914u: {
                        cr_cmp_s(ctx, 0, (int32_t)R(5), 2);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = 37;
                            R(4) = HB_GROUP_PAIRS;
                            R(3) = 0;
                            ctx->ctr = R(0);
                            for (;;) {
                                R(0) = gm_u32(R(4) + 0);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 17);
                                if (CR_BIT(ctx, 2)) {
                                    R(0) = gm_u32(R(4) + 4);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 12);
                                    if (CR_BIT(ctx, 2)) break;
                                }
                                R(0) = gm_u32(R(4) + 8);
                                R(3) = R(3) + 1;
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 17);
                                if (CR_BIT(ctx, 2)) {
                                    R(0) = gm_u32(R(4) + 12);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 12);
                                    if (CR_BIT(ctx, 2)) break;
                                }
                                R(4) = R(4) + 16;
                                R(3) = R(3) + 1;
                                ctx->ctr--;
                                if (ctx->ctr == 0) {
                                    R(3) = 0xFFFFFFFFu;
                                    break;
                                }
                                GM_LOOP();
                            }
                            R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                            R(3) = R(30) + R(0);
                            NV_R(29, gm_u32(R(3) + 752));
                            R(3) = R(29);
                            BL(0x8017B990u, hle_fn_80171400);
                            R(0) = 1;
                            gm_set_u32(R(29) + 20, R(0));
                        }
                        break;
                    }
                    case 0x8017B99Cu: {
                        cr_cmp_s(ctx, 0, (int32_t)R(5), 2);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = 37;
                            R(4) = HB_GROUP_PAIRS;
                            R(3) = 0;
                            ctx->ctr = R(0);
                            for (;;) {
                                R(0) = gm_u32(R(4) + 0);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 18);
                                if (CR_BIT(ctx, 2)) {
                                    R(0) = gm_u32(R(4) + 4);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 12);
                                    if (CR_BIT(ctx, 2)) break;
                                }
                                R(0) = gm_u32(R(4) + 8);
                                R(3) = R(3) + 1;
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 18);
                                if (CR_BIT(ctx, 2)) {
                                    R(0) = gm_u32(R(4) + 12);
                                    cr_cmp_s(ctx, 0, (int32_t)R(0), 12);
                                    if (CR_BIT(ctx, 2)) break;
                                }
                                R(4) = R(4) + 16;
                                R(3) = R(3) + 1;
                                ctx->ctr--;
                                if (ctx->ctr == 0) {
                                    R(3) = 0xFFFFFFFFu;
                                    break;
                                }
                                GM_LOOP();
                            }
                            R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                            R(3) = R(30) + R(0);
                            NV_R(29, gm_u32(R(3) + 752));
                            R(3) = R(29);
                            BL(0x8017BA18u, hle_fn_80171400);
                            R(0) = 1;
                            gm_set_u32(R(29) + 20, R(0));
                        }
                        break;
                    }
                    default: ppc_call_indirect(ctx, base, ctx->ctr); return;     /* (outside the table) */
                    }
                }
            }
        }
    }
}

/* 0x8017BA40 fn_8017BA40 (by use) - HomeButton::startTrigEvent(pane): a button is pressed
   called by: hb_on_event */
static void hb_start_trig(GM_CTX) {
    I2_FN(0x8017BA40u);
    R(0) = 0x43300000u;
    NV_R(30, 0x802F0000u);
    gm_set_u32(R(1) + 8, R(0));
    NV_R(29, R(3));
    NV_R(30, HBM_RODATA);
    gm_set_u32(R(1) + 16, R(0));
    BL(0x8017BA80u, hle_fn_8017CF10);
    R(0) = gm_u32(R(29) + 20);
    NV_R(31, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
    if (CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), -1);
        if (!CR_BIT(ctx, 2)) {
            R(4) = gm_u32(R(29) + 0);
            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(29) + 12);
                cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                if (CR_BIT(ctx, 0)) {
                    R(6) = gm_u32(R(29) + 16);
                    R(0) = R(3) + 1;
                    gm_set_u32(R(29) + 184, R(0));
                    R(5) = HB_MAIN_PAIRS;
                    R(3) = R(3) + 4;
                    R(4) = 0;
                    ctx->ctr = R(6);
                    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
                    if (!CR_BIT(ctx, 1)) {
                        R(4) = 0xFFFFFFFFu;
                    } else {
                        R(0) = R(0) | 0x0u;
                        for (;;) {
                            R(0) = gm_u32(R(5) + 0);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                            if (CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(5) + 4);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                                if (CR_BIT(ctx, 2)) break;
                            }
                            R(5) = R(5) + 8;
                            R(4) = R(4) + 1;
                            ctx->ctr--;
                            if (ctx->ctr == 0) {
                                R(4) = 0xFFFFFFFFu;
                                break;
                            }
                            GM_LOOP();
                        }
                    }
                    R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                    gm_set_u32(R(29) + 24, R(4));
                    R(3) = R(29) + R(0);
                    NV_R(30, gm_u32(R(3) + 704));
                    R(3) = R(30);
                    BL(0x8017BB1Cu, hle_fn_80171400);
                    R(0) = 1;
                    gm_set_u32(R(30) + 20, R(0));
                    R(3) = 0;
                    R(4) = gm_u32(R(29) + 4);
                    R(12) = gm_u32(R(4) + 20);
                    cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = 5;
                        R(4) = 5;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8017BB48u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(3) = 5;
                        BL(0x8017BB58u, hle_fn_801747A0);
                    }
                    R(0) = rotl32(R(31), 2) & 0xFFFFFFFCu;
                    R(3) = R(29) + R(0);
                    R(0) = gm_u32(R(3) + 160);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = 15;
                        gm_set_u32(R(29) + 20, R(0));
                    } else {
                        R(3) = 11;
                        R(0) = 2;
                        gm_set_u32(R(29) + 20, R(3));
                        R(3) = gm_u32(R(29) + 568);
                        R(4) = HB_TEXT_PANES;
                        gm_set_u32(R(29) + 0, R(0));
                        R(5) = 1;
                        R(3) = gm_u32(R(3) + 16);
                        R(4) = gm_u32(HB_TEXT_PANES_8);
                        R(12) = gm_u32(R(3) + 0);
                        R(12) = gm_u32(R(12) + 60);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8017BBA4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(12) = gm_u32(R(3) + 0);
                        NV_R(30, R(3));
                        R(12) = gm_u32(R(12) + 12);
                        NV_R(28, LYT_TEXTBOX_RTTI);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8017BBC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        for (;;) {
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            if (CR_BIT(ctx, 2)) {
                                R(0) = 0;
                                break;
                            }
                            GM_LOOP();
                            cr_cmp_u(ctx, 0, R(3), R(28));
                            if (CR_BIT(ctx, 2)) {
                                R(0) = 1;
                                break;
                            }
                            R(3) = gm_u32(R(3) + 0);
                        }
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (CR_BIT(ctx, 2)) NV_R(30, 0);
                        R(5) = gm_u32(R(29) + 4);
                        R(0) = R(31) + 1;
                        R(3) = gm_u32(R(5) + 36);
                        R(0) = R(3) &R(0);
                        CR0(ctx, R(0));
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(R(5) + 28);
                            R(3) = R(31) + 2;
                            R(7) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                            R(6) = 0;
                            R(3) = (int32_t)R(0) * 24;
                            R(0) = R(7) + R(29);
                            R(3) = R(3) + R(0);
                            R(4) = gm_u32(R(3) + 188);
                            for (;;) {
                                R(0) = rotl32(R(6), 1) & 0x1FFFEu;
                                R(3) = R(4) + R(0);
                                R(0) = gm_u16(R(3) + 2);
                                cr_cmp_u(ctx, 0, R(0), 0x22u);
                                if (CR_BIT(ctx, 2)) break;
                                R(6) = R(6) + 1;
                                GM_LOOP();
                            }
                        } else {
                            R(3) = gm_u32(R(5) + 28);
                            R(0) = R(31) + 2;
                            R(7) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                            R(6) = 0;
                            R(0) = (int32_t)R(3) * 24;
                            R(0) = R(29) + R(0);
                            R(3) = R(0) + R(7);
                            R(3) = gm_u32(R(3) + 188);
                            R(0) = R(0) | 0x0u;
                            for (;;) {
                                R(0) = rotl32(R(6), 1) & 0x1FFFEu;
                                R(0) = gm_u16(R(3) + R(0));
                                cr_cmp_u(ctx, 0, R(0), 0xFF1Fu);
                                if (CR_BIT(ctx, 2)) break;
                                cr_cmp_u(ctx, 0, R(0), 0x3Fu);
                                if (CR_BIT(ctx, 2)) break;
                                R(6) = R(6) + 1;
                                GM_LOOP();
                            }
                        }
                        R(0) = gm_u32(R(5) + 28);
                        R(4) = R(6) & 0xFFFFu;
                        R(12) = gm_u32(R(30) + 0);
                        R(3) = R(30);
                        R(6) = (int32_t)R(0) * 24;
                        R(0) = R(4) + 1;
                        R(12) = gm_u32(R(12) + 112);
                        R(5) = 0;
                        R(4) = R(29) + R(6);
                        R(4) = R(4) + R(7);
                        R(6) = R(0) & 0xFFFFu;
                        R(4) = gm_u32(R(4) + 188);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8017BCC4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(3) = gm_u32(R(29) + 568);
                        R(4) = HB_TEXT_PANES;
                        R(5) = 1;
                        R(3) = gm_u32(R(3) + 16);
                        R(4) = gm_u32(HB_TEXT_PANES_8);
                        R(12) = gm_u32(R(3) + 0);
                        R(12) = gm_u32(R(12) + 60);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8017BCECu; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(0) = gm_u8(R(3) + 207);
                        R(0) = R(0) & 0xFEu;
                        R(0) = R(0) | 0x1u;
                        gm_set_u8(R(3) + 207, R(0));
                    }
                    R(11) = R(1) + 64;
                    return;
                }
            }
            R(0) = gm_u32(R(29) + 12);
            R(0) = R(3) - R(0);
            cr_cmp_u(ctx, 0, R(0), 0x9u);
            if (!CR_BIT(ctx, 1)) {
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(3) = JUMPTABLE_8032AF08;
                R(3) = gm_u32(R(3) + R(0));
                ctx->ctr = R(3);
                switch (ctx->ctr) {
                case 0x8017BD34u: {
                    R(3) = gm_u32(R(29) + 1096);
                    R(0) = gm_u32(R(3) + 20);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = 0;
                        gm_set_u32(R(3) + 20, R(0));
                    }
                    R(3) = gm_u32(R(29) + 1060);
                    R(0) = gm_u32(R(3) + 20);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = 0;
                        gm_set_u32(R(3) + 20, R(0));
                    }
                    R(3) = 0;
                    R(0) = 4;
                    gm_set_u32(R(29) + 184, R(3));
                    gm_set_u32(R(29) + 24, R(0));
                    NV_R(28, gm_u32(R(29) + 1064));
                    R(3) = R(28);
                    BL(0x8017BD80u, hle_fn_80171400);
                    R(0) = 1;
                    gm_set_u32(R(28) + 20, R(0));
                    R(0) = 14;
                    R(3) = 0;
                    gm_set_u32(R(29) + 20, R(0));
                    R(4) = gm_u32(R(29) + 4);
                    R(12) = gm_u32(R(4) + 20);
                    cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = 5;
                        R(4) = 1;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8017BDB4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(3) = 1;
                        BL(0x8017BDC4u, hle_fn_801747A0);
                    }
                    break;
                }
                case 0x8017BDC8u: {
                    cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
                    if (!CR_BIT(ctx, 2)) {
                        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                        if (CR_BIT(ctx, 2)) {
                            NV_R(28, gm_u32(R(29) + 1052));
                            R(3) = R(28);
                            BL(0x8017BE68u, hle_fn_80171400);
                            NV_R(30, 1);
                            gm_set_u32(R(28) + 20, R(30));
                            R(0) = 9;
                            gm_set_u32(R(29) + 24, R(0));
                            NV_R(28, gm_u32(R(29) + 1084));
                            R(3) = R(28);
                            BL(0x8017BE84u, hle_fn_80171400);
                            gm_set_u32(R(28) + 20, R(30));
                            R(3) = HB_BUTTON_PANES;
                            R(0) = 10;
                            gm_set_u32(R(29) + 20, R(0));
                            NV_R(28, HB_BUTTON_PANES_8);
                            NV_R(30, 2);
                            for (;;) {
                                R(3) = gm_u32(R(29) + 568);
                                R(5) = 1;
                                R(4) = gm_u32(R(28) + 0);
                                R(3) = gm_u32(R(3) + 16);
                                R(12) = gm_u32(R(3) + 0);
                                R(12) = gm_u32(R(12) + 60);
                                ctx->ctr = R(12);
                                { ctx->lr = 0x8017BEC0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                                R(0) = gm_u8(R(3) + 207);
                                NV_R(30, R(30) + 1);
                                cr_cmp_s(ctx, 0, (int32_t)R(30), 7);
                                NV_R(28, R(28) + 4);
                                R(0) = R(0) & 0xFEu;
                                R(0) = R(0) | 0x1u;
                                gm_set_u8(R(3) + 207, R(0));
                                if (!CR_BIT(ctx, 0)) break;
                                GM_LOOP();
                            }
                            R(0) = 1;
                            gm_set_u32(R(29) + 0, R(0));
                            R(4) = gm_u32(R(29) + 4);
                            R(3) = 0;
                            R(12) = gm_u32(R(4) + 20);
                            cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                            if (!CR_BIT(ctx, 2)) {
                                R(3) = 5;
                                R(4) = 5;
                                ctx->ctr = R(12);
                                { ctx->lr = 0x8017BF0Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                            }
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            if (CR_BIT(ctx, 2)) {
                                R(3) = 5;
                                BL(0x8017BF1Cu, hle_fn_801747A0);
                            }
                        }
                    } else {
                        NV_R(28, gm_u32(R(29) + 1064));
                        R(3) = R(28);
                        BL(0x8017BDDCu, hle_fn_80171400);
                        NV_R(30, 1);
                        gm_set_u32(R(28) + 20, R(30));
                        NV_R(28, gm_u32(R(29) + 1092));
                        R(3) = R(28);
                        BL(0x8017BDF0u, hle_fn_80171400);
                        gm_set_u32(R(28) + 20, R(30));
                        R(0) = 2;
                        gm_set_u32(R(29) + 24, R(0));
                        NV_R(28, gm_u32(R(29) + 1056));
                        R(3) = R(28);
                        BL(0x8017BE08u, hle_fn_80171400);
                        gm_set_u32(R(28) + 20, R(30));
                        R(3) = 10;
                        R(0) = 0;
                        gm_set_u32(R(29) + 20, R(3));
                        R(3) = 0;
                        R(4) = gm_u32(R(29) + 4);
                        gm_set_u32(R(29) + 0, R(0));
                        R(12) = gm_u32(R(4) + 20);
                        cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(3) = 5;
                            R(4) = 8;
                            ctx->ctr = R(12);
                            { ctx->lr = 0x8017BE40u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        }
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = 8;
                            BL(0x8017BE50u, hle_fn_801747A0);
                        }
                    }
                    break;
                }
                case 0x8017BF20u: {
                    R(3) = gm_u32(R(29) + 132);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (!CR_BIT(ctx, 1)) {
                        R(4) = gm_u32(R(29) + 4);
                        R(3) = 0;
                        R(12) = gm_u32(R(4) + 20);
                        cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(3) = 5;
                            R(4) = 13;
                            ctx->ctr = R(12);
                            { ctx->lr = 0x8017C1D8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        }
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = 13;
                            BL(0x8017C1E8u, hle_fn_801747A0);
                        }
                    } else {
                        R(3) = R(3) - 1;
                        R(0) = 37;
                        gm_set_u32(R(29) + 132, R(3));
                        R(3) = R(3) + 21;
                        R(5) = HB_GROUP_PAIRS;
                        R(4) = 0;
                        ctx->ctr = R(0);
                        for (;;) {
                            R(0) = gm_u32(R(5) + 0);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                            if (CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(5) + 4);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 10);
                                if (CR_BIT(ctx, 2)) break;
                            }
                            R(0) = gm_u32(R(5) + 8);
                            R(4) = R(4) + 1;
                            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                            if (CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(5) + 12);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 10);
                                if (CR_BIT(ctx, 2)) break;
                            }
                            R(5) = R(5) + 16;
                            R(4) = R(4) + 1;
                            ctx->ctr--;
                            if (ctx->ctr == 0) {
                                R(4) = 0xFFFFFFFFu;
                                break;
                            }
                            GM_LOOP();
                        }
                        R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                        R(4) = 0;
                        R(3) = R(29) + R(0);
                        R(6) = HB_GROUP_PAIRS;
                        R(3) = gm_u32(R(3) + 752);
                        R(0) = 37;
                        R(5) = 0;
                        gm_set_u32(R(3) + 20, R(4));
                        R(3) = gm_u32(R(29) + 132);
                        R(3) = R(3) + 21;
                        ctx->ctr = R(0);
                        for (;;) {
                            R(0) = gm_u32(R(6) + 0);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                            if (CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(6) + 4);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 9);
                                if (CR_BIT(ctx, 2)) break;
                            }
                            R(0) = gm_u32(R(6) + 8);
                            R(5) = R(5) + 1;
                            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                            if (CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(6) + 12);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 9);
                                if (CR_BIT(ctx, 2)) break;
                            }
                            R(6) = R(6) + 16;
                            R(5) = R(5) + 1;
                            ctx->ctr--;
                            if (ctx->ctr == 0) {
                                R(5) = 0xFFFFFFFFu;
                                break;
                            }
                            GM_LOOP();
                        }
                        R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
                        R(3) = R(29) + R(0);
                        NV_R(28, gm_u32(R(3) + 752));
                        R(3) = R(28);
                        BL(0x8017C020u, hle_fn_80171400);
                        R(0) = 1;
                        gm_set_u32(R(28) + 20, R(0));
                        R(0) = gm_u32(R(29) + 132);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(4) = gm_u32(R(29) + 4);
                            R(3) = 0;
                            R(12) = gm_u32(R(4) + 20);
                            cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                            if (!CR_BIT(ctx, 2)) {
                                R(3) = 5;
                                R(4) = 10;
                                ctx->ctr = R(12);
                                { ctx->lr = 0x8017C0DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                            }
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            if (CR_BIT(ctx, 2)) {
                                R(3) = 10;
                                BL(0x8017C0ECu, hle_fn_801747A0);
                            }
                            { uint32_t ea_ = (uint32_t)(D_802F5DC0); ctx->f[31].u = ld64(base, ea_); }
                            NV_R(28, R(29));
                            LFS(30, D_802F5DA8_14);
                            NV_R(31, 0);
                            for (;;) {
                                R(0) = gm_u32(R(29) + 132);
                                R(3) = gm_u32(R(28) + 684);
                                R(0) = R(0) ^ 0x80000000u;
                                gm_set_u32(R(1) + 20, R(0));
                                { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
                                FS(0, F(0) - F(31));
                                FS(1, F(0) / F(30));
                                BL(0x8017C11Cu, hle_fn_80173500);
                                R(3) = gm_u32(R(28) + 684);
                                R(4) = 1;
                                BL(0x8017C128u, hle_fn_80173510);
                                NV_R(31, R(31) + 1);
                                NV_R(28, R(28) + 4);
                                cr_cmp_s(ctx, 0, (int32_t)R(31), 4);
                                if (!CR_BIT(ctx, 0)) break;
                                GM_LOOP();
                            }
                        } else {
                            R(4) = gm_u32(R(29) + 4);
                            R(3) = 0;
                            R(12) = gm_u32(R(4) + 20);
                            cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                            if (!CR_BIT(ctx, 2)) {
                                R(3) = 5;
                                R(4) = 12;
                                ctx->ctr = R(12);
                                { ctx->lr = 0x8017C058u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            }
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            if (CR_BIT(ctx, 2)) {
                                R(3) = 12;
                                BL(0x8017C068u, hle_fn_801747A0);
                            }
                            { uint32_t ea_ = (uint32_t)(D_802F5DC0); ctx->f[31].u = ld64(base, ea_); }
                            NV_R(28, R(29));
                            LFS(30, D_802F5DA8_14);
                            NV_R(31, 0);
                            for (;;) {
                                R(0) = gm_u32(R(29) + 132);
                                R(3) = gm_u32(R(28) + 684);
                                R(0) = R(0) ^ 0x80000000u;
                                gm_set_u32(R(1) + 12, R(0));
                                { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
                                FS(0, F(0) - F(31));
                                FS(1, F(0) / F(30));
                                BL(0x8017C098u, hle_fn_80173500);
                                R(3) = gm_u32(R(28) + 684);
                                R(4) = 1;
                                BL(0x8017C0A4u, hle_fn_80173510);
                                NV_R(31, R(31) + 1);
                                NV_R(28, R(28) + 4);
                                cr_cmp_s(ctx, 0, (int32_t)R(31), 4);
                                if (!CR_BIT(ctx, 0)) break;
                                GM_LOOP();
                            }
                        }
                        R(0) = 37;
                        R(4) = HB_GROUP_PAIRS;
                        R(3) = 0;
                        ctx->ctr = R(0);
                        for (;;) {
                            R(0) = gm_u32(R(4) + 0);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 11);
                            if (CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(4) + 4);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
                                if (CR_BIT(ctx, 2)) break;
                            }
                            R(0) = gm_u32(R(4) + 8);
                            R(3) = R(3) + 1;
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 11);
                            if (CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(4) + 12);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
                                if (CR_BIT(ctx, 2)) break;
                            }
                            R(4) = R(4) + 16;
                            R(3) = R(3) + 1;
                            ctx->ctr--;
                            if (ctx->ctr == 0) {
                                R(3) = 0xFFFFFFFFu;
                                break;
                            }
                            GM_LOOP();
                        }
                        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                        R(3) = R(29) + R(0);
                        NV_R(28, gm_u32(R(3) + 752));
                        R(3) = R(28);
                        BL(0x8017C1A8u, hle_fn_80171400);
                        R(0) = 1;
                        gm_set_u32(R(28) + 20, R(0));
                    }
                    break;
                }
                case 0x8017C1ECu: {
                    R(3) = gm_u32(R(29) + 132);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 10);
                    if (!CR_BIT(ctx, 0)) {
                        R(4) = gm_u32(R(29) + 4);
                        R(3) = 0;
                        R(12) = gm_u32(R(4) + 20);
                        cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(3) = 5;
                            R(4) = 13;
                            ctx->ctr = R(12);
                            { ctx->lr = 0x8017C4A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        }
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = 13;
                            BL(0x8017C4B8u, hle_fn_801747A0);
                        }
                    } else {
                        R(0) = 37;
                        R(3) = R(3) + 21;
                        R(5) = HB_GROUP_PAIRS;
                        R(4) = 0;
                        ctx->ctr = R(0);
                        R(0) = R(0) | 0x0u;
                        for (;;) {
                            R(0) = gm_u32(R(5) + 0);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                            if (CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(5) + 4);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 9);
                                if (CR_BIT(ctx, 2)) break;
                            }
                            R(0) = gm_u32(R(5) + 8);
                            R(4) = R(4) + 1;
                            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                            if (CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(5) + 12);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 9);
                                if (CR_BIT(ctx, 2)) break;
                            }
                            R(5) = R(5) + 16;
                            R(4) = R(4) + 1;
                            ctx->ctr--;
                            if (ctx->ctr == 0) {
                                R(4) = 0xFFFFFFFFu;
                                break;
                            }
                            GM_LOOP();
                        }
                        R(0) = rotl32(R(4), 2) & 0xFFFFFFFCu;
                        R(4) = 0;
                        R(3) = R(29) + R(0);
                        R(6) = HB_GROUP_PAIRS;
                        R(3) = gm_u32(R(3) + 752);
                        R(0) = 37;
                        R(5) = 0;
                        gm_set_u32(R(3) + 20, R(4));
                        R(3) = gm_u32(R(29) + 132);
                        R(3) = R(3) + 21;
                        ctx->ctr = R(0);
                        for (;;) {
                            R(0) = gm_u32(R(6) + 0);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                            if (CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(6) + 4);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 10);
                                if (CR_BIT(ctx, 2)) break;
                            }
                            R(0) = gm_u32(R(6) + 8);
                            R(5) = R(5) + 1;
                            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                            if (CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(6) + 12);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 10);
                                if (CR_BIT(ctx, 2)) break;
                            }
                            R(6) = R(6) + 16;
                            R(5) = R(5) + 1;
                            ctx->ctr--;
                            if (ctx->ctr == 0) {
                                R(5) = 0xFFFFFFFFu;
                                break;
                            }
                            GM_LOOP();
                        }
                        R(0) = rotl32(R(5), 2) & 0xFFFFFFFCu;
                        R(3) = R(29) + R(0);
                        NV_R(28, gm_u32(R(3) + 752));
                        R(3) = R(28);
                        BL(0x8017C2E8u, hle_fn_80171400);
                        R(0) = 1;
                        gm_set_u32(R(28) + 20, R(0));
                        R(3) = gm_u32(R(29) + 132);
                        R(0) = R(3) + 1;
                        gm_set_u32(R(29) + 132, R(0));
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 10);
                        if (!CR_BIT(ctx, 2)) {
                            R(4) = gm_u32(R(29) + 4);
                            R(3) = 0;
                            R(12) = gm_u32(R(4) + 20);
                            cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                            if (!CR_BIT(ctx, 2)) {
                                R(3) = 5;
                                R(4) = 9;
                                ctx->ctr = R(12);
                                { ctx->lr = 0x8017C3ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
                            }
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            if (CR_BIT(ctx, 2)) {
                                R(3) = 9;
                                BL(0x8017C3BCu, hle_fn_801747A0);
                            }
                            { uint32_t ea_ = (uint32_t)(D_802F5DC0); ctx->f[30].u = ld64(base, ea_); }
                            NV_R(28, R(29));
                            LFS(31, D_802F5DA8_14);
                            NV_R(31, 0);
                            for (;;) {
                                R(0) = gm_u32(R(29) + 132);
                                R(3) = gm_u32(R(28) + 684);
                                R(0) = R(0) ^ 0x80000000u;
                                gm_set_u32(R(1) + 20, R(0));
                                { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
                                FS(0, F(0) - F(30));
                                FS(1, F(0) / F(31));
                                BL(0x8017C3ECu, hle_fn_80173500);
                                R(3) = gm_u32(R(28) + 684);
                                R(4) = 1;
                                BL(0x8017C3F8u, hle_fn_80173510);
                                NV_R(31, R(31) + 1);
                                NV_R(28, R(28) + 4);
                                cr_cmp_s(ctx, 0, (int32_t)R(31), 4);
                                if (!CR_BIT(ctx, 0)) break;
                                GM_LOOP();
                            }
                        } else {
                            R(4) = gm_u32(R(29) + 4);
                            R(3) = 0;
                            R(12) = gm_u32(R(4) + 20);
                            cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                            if (!CR_BIT(ctx, 2)) {
                                R(3) = 5;
                                R(4) = 11;
                                ctx->ctr = R(12);
                                { ctx->lr = 0x8017C328u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            }
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            if (CR_BIT(ctx, 2)) {
                                R(3) = 11;
                                BL(0x8017C338u, hle_fn_801747A0);
                            }
                            { uint32_t ea_ = (uint32_t)(D_802F5DC0); ctx->f[31].u = ld64(base, ea_); }
                            NV_R(28, R(29));
                            LFS(30, D_802F5DA8_14);
                            NV_R(31, 0);
                            for (;;) {
                                R(0) = gm_u32(R(29) + 132);
                                R(3) = gm_u32(R(28) + 684);
                                R(0) = R(0) ^ 0x80000000u;
                                gm_set_u32(R(1) + 12, R(0));
                                { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
                                FS(0, F(0) - F(31));
                                FS(1, F(0) / F(30));
                                BL(0x8017C368u, hle_fn_80173500);
                                R(3) = gm_u32(R(28) + 684);
                                R(4) = 1;
                                BL(0x8017C374u, hle_fn_80173510);
                                NV_R(31, R(31) + 1);
                                NV_R(28, R(28) + 4);
                                cr_cmp_s(ctx, 0, (int32_t)R(31), 4);
                                if (!CR_BIT(ctx, 0)) break;
                                GM_LOOP();
                            }
                        }
                        R(0) = 37;
                        R(4) = HB_GROUP_PAIRS;
                        R(3) = 0;
                        ctx->ctr = R(0);
                        for (;;) {
                            R(0) = gm_u32(R(4) + 0);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 12);
                            if (CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(4) + 4);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
                                if (CR_BIT(ctx, 2)) break;
                            }
                            R(0) = gm_u32(R(4) + 8);
                            R(3) = R(3) + 1;
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 12);
                            if (CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(4) + 12);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
                                if (CR_BIT(ctx, 2)) break;
                            }
                            R(4) = R(4) + 16;
                            R(3) = R(3) + 1;
                            ctx->ctr--;
                            if (ctx->ctr == 0) {
                                R(3) = 0xFFFFFFFFu;
                                break;
                            }
                            GM_LOOP();
                        }
                        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                        R(3) = R(29) + R(0);
                        NV_R(28, gm_u32(R(3) + 752));
                        R(3) = R(28);
                        BL(0x8017C478u, hle_fn_80171400);
                        R(0) = 1;
                        gm_set_u32(R(28) + 20, R(0));
                    }
                    break;
                }
                case 0x8017C4BCu: {
                    R(0) = gm_u8(R(29) + 140);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = 37;
                        R(4) = HB_GROUP_PAIRS;
                        R(3) = 0;
                        ctx->ctr = R(0);
                        R(0) = R(0) | 0x0u;
                        for (;;) {
                            R(0) = gm_u32(R(4) + 0);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 16);
                            if (CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(4) + 4);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 14);
                                if (CR_BIT(ctx, 2)) break;
                            }
                            R(0) = gm_u32(R(4) + 8);
                            R(3) = R(3) + 1;
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 16);
                            if (CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(4) + 12);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 14);
                                if (CR_BIT(ctx, 2)) break;
                            }
                            R(4) = R(4) + 16;
                            R(3) = R(3) + 1;
                            ctx->ctr--;
                            if (ctx->ctr == 0) {
                                R(3) = 0xFFFFFFFFu;
                                break;
                            }
                            GM_LOOP();
                        }
                        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                        gm_set_u32(R(29) + 24, R(3));
                        R(3) = R(29) + R(0);
                        NV_R(28, gm_u32(R(3) + 752));
                        R(3) = R(28);
                        BL(0x8017C67Cu, hle_fn_80171400);
                        R(0) = 1;
                        gm_set_u32(R(28) + 20, R(0));
                        R(3) = 0;
                        R(4) = gm_u32(R(29) + 4);
                        R(12) = gm_u32(R(4) + 20);
                        cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(3) = 5;
                            R(4) = 13;
                            ctx->ctr = R(12);
                            { ctx->lr = 0x8017C6A8u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        }
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = 13;
                            BL(0x8017C6B8u, hle_fn_801747A0);
                        }
                    } else {
                        R(0) = 1;
                        gm_set_u8(R(29) + 140, R(0));
                        R(3) = 1;
                        BL(0x8017C4D8u, WPADEnableMotor_801E15B0);
                        R(0) = 37;
                        R(4) = HB_GROUP_PAIRS;
                        R(3) = 0;
                        ctx->ctr = R(0);
                        for (;;) {
                            R(0) = gm_u32(R(4) + 0);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 14);
                            if (CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(4) + 4);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 8);
                                if (CR_BIT(ctx, 2)) break;
                            }
                            R(0) = gm_u32(R(4) + 8);
                            R(3) = R(3) + 1;
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 14);
                            if (CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(4) + 12);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 8);
                                if (CR_BIT(ctx, 2)) break;
                            }
                            R(4) = R(4) + 16;
                            R(3) = R(3) + 1;
                            ctx->ctr--;
                            if (ctx->ctr == 0) {
                                R(3) = 0xFFFFFFFFu;
                                break;
                            }
                            GM_LOOP();
                        }
                        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                        R(3) = R(29) + R(0);
                        NV_R(28, gm_u32(R(3) + 752));
                        R(3) = R(28);
                        BL(0x8017C548u, hle_fn_80171400);
                        R(0) = 37;
                        R(3) = 1;
                        gm_set_u32(R(28) + 20, R(3));
                        R(4) = HB_GROUP_PAIRS;
                        R(3) = 0;
                        ctx->ctr = R(0);
                        for (;;) {
                            R(0) = gm_u32(R(4) + 0);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 16);
                            if (CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(4) + 4);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 6);
                                if (CR_BIT(ctx, 2)) break;
                            }
                            R(0) = gm_u32(R(4) + 8);
                            R(3) = R(3) + 1;
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 16);
                            if (CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(4) + 12);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 6);
                                if (CR_BIT(ctx, 2)) break;
                            }
                            R(4) = R(4) + 16;
                            R(3) = R(3) + 1;
                            ctx->ctr--;
                            if (ctx->ctr == 0) {
                                R(3) = 0xFFFFFFFFu;
                                break;
                            }
                            GM_LOOP();
                        }
                        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                        gm_set_u32(R(29) + 24, R(3));
                        R(3) = R(29) + R(0);
                        NV_R(28, gm_u32(R(3) + 752));
                        R(3) = R(28);
                        BL(0x8017C5C4u, hle_fn_80171400);
                        R(0) = 1;
                        gm_set_u32(R(28) + 20, R(0));
                        R(3) = 0;
                        R(4) = gm_u32(R(29) + 4);
                        R(12) = gm_u32(R(4) + 20);
                        cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(3) = 5;
                            R(4) = 14;
                            ctx->ctr = R(12);
                            { ctx->lr = 0x8017C5F0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        }
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = 14;
                            BL(0x8017C600u, hle_fn_801747A0);
                        }
                    }
                    LFS(31, HB_GROUP_PAIRS_278);
                    NV_R(28, R(29));
                    NV_R(30, 0);
                    for (;;) {
                        R(3) = gm_u32(R(28) + 684);
                        BL(0x8017C6CCu, hle_fn_80173880);
                        NV_R(30, R(30) + 1);
                        STFS(R(28) + 528, 31);
                        cr_cmp_s(ctx, 0, (int32_t)R(30), 4);
                        STFS(R(28) + 544, 31);
                        NV_R(28, R(28) + 4);
                        if (!CR_BIT(ctx, 0)) {
                            R(0) = 9;
                            gm_set_u32(R(29) + 20, R(0));
                            R(11) = R(1) + 64;
                            return;
                        }
                        GM_LOOP();
                    }
                    break;
                }
                case 0x8017C6F0u: {
                    R(0) = gm_u8(R(29) + 140);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(4) = gm_u32(R(29) + 4);
                        R(3) = 0;
                        R(12) = gm_u32(R(4) + 20);
                        cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(3) = 5;
                            R(4) = 13;
                            ctx->ctr = R(12);
                            { ctx->lr = 0x8017C860u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        }
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = 13;
                            BL(0x8017C870u, hle_fn_801747A0);
                        }
                    } else {
                        R(0) = 0;
                        gm_set_u8(R(29) + 140, R(0));
                        R(3) = 0;
                        BL(0x8017C70Cu, WPADEnableMotor_801E15B0);
                        R(0) = 37;
                        R(4) = HB_GROUP_PAIRS;
                        R(3) = 0;
                        ctx->ctr = R(0);
                        R(0) = R(0) | 0x0u;
                        for (;;) {
                            R(0) = gm_u32(R(4) + 0);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 14);
                            if (CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(4) + 4);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 6);
                                if (CR_BIT(ctx, 2)) break;
                            }
                            R(0) = gm_u32(R(4) + 8);
                            R(3) = R(3) + 1;
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 14);
                            if (CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(4) + 12);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 6);
                                if (CR_BIT(ctx, 2)) break;
                            }
                            R(4) = R(4) + 16;
                            R(3) = R(3) + 1;
                            ctx->ctr--;
                            if (ctx->ctr == 0) {
                                R(3) = 0xFFFFFFFFu;
                                break;
                            }
                            GM_LOOP();
                        }
                        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                        R(3) = R(29) + R(0);
                        NV_R(28, gm_u32(R(3) + 752));
                        R(3) = R(28);
                        BL(0x8017C780u, hle_fn_80171400);
                        R(0) = 37;
                        R(3) = 1;
                        gm_set_u32(R(28) + 20, R(3));
                        R(4) = HB_GROUP_PAIRS;
                        R(3) = 0;
                        ctx->ctr = R(0);
                        for (;;) {
                            R(0) = gm_u32(R(4) + 0);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 13);
                            if (CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(4) + 4);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 8);
                                if (CR_BIT(ctx, 2)) break;
                            }
                            R(0) = gm_u32(R(4) + 8);
                            R(3) = R(3) + 1;
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 13);
                            if (CR_BIT(ctx, 2)) {
                                R(0) = gm_u32(R(4) + 12);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 8);
                                if (CR_BIT(ctx, 2)) break;
                            }
                            R(4) = R(4) + 16;
                            R(3) = R(3) + 1;
                            ctx->ctr--;
                            if (ctx->ctr == 0) {
                                R(3) = 0xFFFFFFFFu;
                                break;
                            }
                            GM_LOOP();
                        }
                        R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                        gm_set_u32(R(29) + 24, R(3));
                        R(3) = R(29) + R(0);
                        NV_R(28, gm_u32(R(3) + 752));
                        R(3) = R(28);
                        BL(0x8017C7FCu, hle_fn_80171400);
                        R(0) = 1;
                        gm_set_u32(R(28) + 20, R(0));
                        R(3) = 0;
                        R(4) = gm_u32(R(29) + 4);
                        R(12) = gm_u32(R(4) + 20);
                        cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(3) = 5;
                            R(4) = 15;
                            ctx->ctr = R(12);
                            { ctx->lr = 0x8017C828u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        }
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = 15;
                            BL(0x8017C838u, hle_fn_801747A0);
                        }
                    }
                    R(0) = 9;
                    gm_set_u32(R(29) + 20, R(0));
                    break;
                }
                case 0x8017C87Cu: {
                    R(0) = 37;
                    R(4) = HB_GROUP_PAIRS;
                    R(3) = 0;
                    ctx->ctr = R(0);
                    R(0) = R(0) | 0x0u;
                    for (;;) {
                        R(0) = gm_u32(R(4) + 0);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 15);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(R(4) + 4);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
                            if (CR_BIT(ctx, 2)) break;
                        }
                        R(0) = gm_u32(R(4) + 8);
                        R(3) = R(3) + 1;
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 15);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(R(4) + 12);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
                            if (CR_BIT(ctx, 2)) break;
                        }
                        R(4) = R(4) + 16;
                        R(3) = R(3) + 1;
                        ctx->ctr--;
                        if (ctx->ctr == 0) {
                            R(3) = 0xFFFFFFFFu;
                            break;
                        }
                        GM_LOOP();
                    }
                    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                    gm_set_u32(R(29) + 24, R(3));
                    R(3) = R(29) + R(0);
                    NV_R(28, gm_u32(R(3) + 752));
                    R(3) = R(28);
                    BL(0x8017C8F4u, hle_fn_80171400);
                    R(3) = 1;
                    gm_set_u32(R(28) + 20, R(3));
                    R(0) = 3;
                    LFS(31, HB_GROUP_PAIRS_278);
                    gm_set_u32(R(29) + 20, R(0));
                    NV_R(28, R(29));
                    NV_R(27, 0);
                    NV_R(31, 0);
                    gm_set_u8(R(29) + 144, R(3));
                    for (;;) {
                        STFS(R(28) + 528, 31);
                        STFS(R(28) + 544, 31);
                        R(3) = gm_u32(R(28) + 684);
                        BL(0x8017C928u, hle_fn_801738F0);
                        R(3) = gm_u32(R(28) + 684);
                        NV_R(27, R(27) + 1);
                        cr_cmp_s(ctx, 0, (int32_t)R(27), 4);
                        NV_R(28, R(28) + 4);
                        gm_set_u8(R(3) + 68, R(31));
                        if (!CR_BIT(ctx, 0)) break;
                        GM_LOOP();
                    }
                    R(3) = 0x80370000u;
                    LFS(1, D_802F5DA8_8);
                    R(4) = gm_u32(HBM_INSTANCE);
                    NV_R(30, 0x80330000u);
                    R(3) = gm_u32(R(29) + 568);
                    R(5) = 1;
                    R(4) = gm_u32(R(4) + 4);
                    LFS(0, R(4) + 48);
                    FS(0, F(1) / F(0));
                    ctx->f[0].u = fctiw_bits(F(0), 1);
                    { uint32_t ea_ = (uint32_t)(R(1) + 24); st64(base, ea_, ctx->f[0].u); }
                    R(0) = gm_u32(R(1) + 28);
                    gm_set_u32(R(29) + 560, R(0));
                    R(3) = gm_u32(R(3) + 16);
                    R(4) = gm_u32(HB_TEXT_PANES);
                    R(12) = gm_u32(R(3) + 0);
                    R(12) = gm_u32(R(12) + 60);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8017C98Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = gm_u8(R(3) + 207);
                    R(4) = HB_TEXT_PANES;
                    R(5) = 1;
                    R(0) = R(0) & 0xFEu;
                    R(0) = R(0) | 0x1u;
                    gm_set_u8(R(3) + 207, R(0));
                    R(3) = gm_u32(R(29) + 568);
                    R(4) = gm_u32(R(4) + 4);
                    R(3) = gm_u32(R(3) + 16);
                    R(12) = gm_u32(R(3) + 0);
                    R(12) = gm_u32(R(12) + 60);
                    ctx->ctr = R(12);
                    { ctx->lr = 0x8017C9C0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    R(0) = gm_u8(R(3) + 207);
                    R(4) = 0;
                    R(0) = R(0) & 0xFEu;
                    R(0) = R(0) | 0x1u;
                    gm_set_u8(R(3) + 207, R(0));
                    R(3) = gm_u32(R(29) + 4);
                    R(12) = gm_u32(R(3) + 20);
                    cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = 5;
                        R(4) = 5;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8017C9F4u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        R(4) = R(3);
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(3) = 5;
                        BL(0x8017CA08u, hle_fn_801747A0);
                    }
                    R(4) = gm_u32(R(29) + 4);
                    R(3) = 0;
                    R(12) = gm_u32(R(4) + 20);
                    cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = 5;
                        R(4) = 16;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8017CA2Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(3) = 16;
                        BL(0x8017CA3Cu, hle_fn_801747A0);
                    }
                    break;
                }
                case 0x8017CA40u: {
                    R(0) = 37;
                    R(4) = HB_GROUP_PAIRS;
                    R(3) = 0;
                    ctx->ctr = R(0);
                    for (;;) {
                        R(0) = gm_u32(R(4) + 0);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 19);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(R(4) + 4);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 13);
                            if (CR_BIT(ctx, 2)) break;
                        }
                        R(0) = gm_u32(R(4) + 8);
                        R(3) = R(3) + 1;
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 19);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(R(4) + 12);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 13);
                            if (CR_BIT(ctx, 2)) break;
                        }
                        R(4) = R(4) + 16;
                        R(3) = R(3) + 1;
                        ctx->ctr--;
                        if (ctx->ctr == 0) {
                            R(3) = 0xFFFFFFFFu;
                            break;
                        }
                        GM_LOOP();
                    }
                    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                    gm_set_u32(R(29) + 24, R(3));
                    R(3) = R(29) + R(0);
                    NV_R(28, gm_u32(R(3) + 752));
                    R(3) = R(28);
                    BL(0x8017CAB4u, hle_fn_80171400);
                    R(0) = 1;
                    gm_set_u32(R(28) + 20, R(0));
                    R(3) = 13;
                    R(4) = gm_u32(R(29) + 184);
                    R(0) = 0;
                    gm_set_u32(R(29) + 20, R(3));
                    cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
                    gm_set_u32(R(29) + 0, R(0));
                    if (!CR_BIT(ctx, 2)) {
                        cr_cmp_s(ctx, 0, (int32_t)R(4), 2);
                        if (!CR_BIT(ctx, 2)) {
                            cr_cmp_s(ctx, 0, (int32_t)R(4), 4);
                            if (CR_BIT(ctx, 2)) {
                                R(4) = gm_u32(R(29) + 4);
                                R(3) = 0;
                                R(12) = gm_u32(R(4) + 20);
                                cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                                if (!CR_BIT(ctx, 2)) {
                                    R(3) = 5;
                                    R(4) = 3;
                                    ctx->ctr = R(12);
                                    { ctx->lr = 0x8017CB8Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
                                }
                                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                if (CR_BIT(ctx, 2)) {
                                    R(3) = 3;
                                    BL(0x8017CB9Cu, hle_fn_801747A0);
                                }
                                R(0) = 0;
                                gm_set_u8(R(29) + 1120, R(0));
                            }
                        } else {
                            R(4) = gm_u32(R(29) + 4);
                            R(3) = 0;
                            R(12) = gm_u32(R(4) + 20);
                            cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                            if (!CR_BIT(ctx, 2)) {
                                R(3) = 5;
                                R(4) = 3;
                                ctx->ctr = R(12);
                                { ctx->lr = 0x8017CB44u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            }
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            if (CR_BIT(ctx, 2)) {
                                R(3) = 3;
                                BL(0x8017CB54u, hle_fn_801747A0);
                            }
                            R(0) = 1;
                            gm_set_u8(R(29) + 1120, R(0));
                        }
                    } else {
                        R(4) = gm_u32(R(29) + 4);
                        R(3) = 0;
                        R(12) = gm_u32(R(4) + 20);
                        cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(3) = 5;
                            R(4) = 2;
                            ctx->ctr = R(12);
                            { ctx->lr = 0x8017CAFCu; ppc_call_indirect(ctx, base, ctx->ctr); }
                        }
                        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = 2;
                            BL(0x8017CB0Cu, hle_fn_801747A0);
                        }
                        R(0) = 0;
                        gm_set_u8(R(29) + 1120, R(0));
                    }
                    break;
                }
                case 0x8017CBA8u: {
                    R(0) = 37;
                    R(4) = HB_GROUP_PAIRS;
                    R(3) = 0;
                    ctx->ctr = R(0);
                    for (;;) {
                        R(0) = gm_u32(R(4) + 0);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 20);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(R(4) + 4);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 13);
                            if (CR_BIT(ctx, 2)) break;
                        }
                        R(0) = gm_u32(R(4) + 8);
                        R(3) = R(3) + 1;
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 20);
                        if (CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(R(4) + 12);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 13);
                            if (CR_BIT(ctx, 2)) break;
                        }
                        R(4) = R(4) + 16;
                        R(3) = R(3) + 1;
                        ctx->ctr--;
                        if (ctx->ctr == 0) {
                            R(3) = 0xFFFFFFFFu;
                            break;
                        }
                        GM_LOOP();
                    }
                    R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                    gm_set_u32(R(29) + 24, R(3));
                    R(3) = R(29) + R(0);
                    NV_R(28, gm_u32(R(3) + 752));
                    R(3) = R(28);
                    BL(0x8017CC1Cu, hle_fn_80171400);
                    R(0) = 1;
                    gm_set_u32(R(28) + 20, R(0));
                    R(3) = 13;
                    R(5) = 0xFFFFFFFFu;
                    R(0) = 0;
                    gm_set_u32(R(29) + 20, R(3));
                    R(4) = gm_u32(R(29) + 4);
                    R(3) = 0;
                    gm_set_u32(R(29) + 184, R(5));
                    gm_set_u32(R(29) + 0, R(0));
                    R(12) = gm_u32(R(4) + 20);
                    cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = 5;
                        R(4) = 6;
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8017CC60u; ppc_call_indirect(ctx, base, ctx->ctr); }
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        R(3) = 6;
                        BL(0x8017CC70u, hle_fn_801747A0);
                    }
                    break;
                }
                default: ppc_call_indirect(ctx, base, ctx->ctr); return;     /* (outside the table) */
                }
            }
        }
    }
    R(11) = R(1) + 64;
}

/* 0x8017CCA0 fn_8017CCA0 (by use) - HomeButton::reset_btn: the buttons pointed at shrink again
   called by: hb_calc */
static void hb_reset_btn(GM_CTX) {
    I2_FN(0x8017CCA0u);
    NV_R(31, R(3));
    NV_R(25, 0);
    NV_R(26, R(31));
    NV_R(28, 0x802F0000u);
    NV_R(29, 1);
    NV_R(30, 0);
    for (;;) {
        R(0) = gm_u32(R(31) + 12);
        cr_cmp_s(ctx, 0, (int32_t)R(25), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        R(0) = gm_u32(R(26) + 32);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u32(R(31) + 16);
            R(4) = HB_MAIN_PAIRS;
            R(3) = 0;
            ctx->ctr = R(0);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 1)) {
                R(3) = 0xFFFFFFFFu;
            } else {
                R(0) = R(0) | 0x0u;
                for (;;) {
                    R(0) = gm_u32(R(4) + 0);
                    cr_cmp_s(ctx, 0, (int32_t)R(25), (int32_t)R(0));
                    if (CR_BIT(ctx, 2)) {
                        R(0) = gm_u32(R(4) + 4);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 2);
                        if (CR_BIT(ctx, 2)) break;
                    }
                    R(4) = R(4) + 8;
                    R(3) = R(3) + 1;
                    ctx->ctr--;
                    if (ctx->ctr == 0) {
                        R(3) = 0xFFFFFFFFu;
                        break;
                    }
                    GM_LOOP();
                }
            }
            R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
            R(3) = R(31) + R(0);
            NV_R(27, gm_u32(R(3) + 704));
            R(3) = R(27);
            BL(0x8017CD38u, hle_fn_80171400);
            gm_set_u32(R(27) + 20, R(29));
            gm_set_u32(R(26) + 32, R(30));
        }
        NV_R(26, R(26) + 4);
        NV_R(25, R(25) + 1);
    }
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(31) + R(0);
    R(0) = gm_u32(R(3) + 32);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        NV_R(27, gm_u32(R(31) + 1096));
        R(3) = R(27);
        BL(0x8017CD74u, hle_fn_80171400);
        R(0) = 1;
        gm_set_u32(R(27) + 20, R(0));
        R(4) = 0;
        R(3) = gm_u32(R(31) + 12);
        R(0) = R(3) + 1;
        R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
        R(3) = R(31) + R(0);
        gm_set_u32(R(3) + 32, R(4));
    }
    R(3) = gm_u32(R(31) + 12);
    R(0) = R(3) + 1;
    R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
    R(3) = R(31) + R(0);
    R(0) = gm_u32(R(3) + 32);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 1);
        if (!CR_BIT(ctx, 2)) {
            R(0) = 37;
            R(4) = HB_GROUP_PAIRS;
            R(3) = 0;
            ctx->ctr = R(0);
            R(0) = R(0) | 0x0u;
            for (;;) {
                R(0) = gm_u32(R(4) + 0);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(4) + 4);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
                    if (CR_BIT(ctx, 2)) break;
                }
                R(0) = gm_u32(R(4) + 8);
                R(3) = R(3) + 1;
                cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u32(R(4) + 12);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 3);
                    if (CR_BIT(ctx, 2)) break;
                }
                R(4) = R(4) + 16;
                R(3) = R(3) + 1;
                ctx->ctr--;
                if (ctx->ctr == 0) {
                    R(3) = 0xFFFFFFFFu;
                    break;
                }
                GM_LOOP();
            }
            R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
            R(3) = R(31) + R(0);
            NV_R(27, gm_u32(R(3) + 752));
            R(3) = R(27);
            BL(0x8017CED8u, hle_fn_80171400);
            R(0) = 1;
            gm_set_u32(R(27) + 20, R(0));
            R(4) = 0;
            R(0) = gm_u32(R(31) + 12);
            R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
            R(3) = R(31) + R(0);
            gm_set_u32(R(3) + 32, R(4));
        } else {
            R(0) = gm_u32(R(31) + 28);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = 37;
                R(4) = HB_GROUP_PAIRS;
                R(3) = 0;
                ctx->ctr = R(0);
                R(0) = R(0) | 0x0u;
                for (;;) {
                    R(0) = gm_u32(R(4) + 0);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = gm_u32(R(4) + 4);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 20);
                        if (CR_BIT(ctx, 2)) break;
                    }
                    R(0) = gm_u32(R(4) + 8);
                    R(3) = R(3) + 1;
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
                    if (CR_BIT(ctx, 2)) {
                        R(0) = gm_u32(R(4) + 12);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 20);
                        if (CR_BIT(ctx, 2)) break;
                    }
                    R(4) = R(4) + 16;
                    R(3) = R(3) + 1;
                    ctx->ctr--;
                    if (ctx->ctr == 0) {
                        R(3) = 0xFFFFFFFFu;
                        break;
                    }
                    GM_LOOP();
                }
                R(0) = rotl32(R(3), 2) & 0xFFFFFFFCu;
                R(3) = R(31) + R(0);
                NV_R(27, gm_u32(R(3) + 752));
                R(3) = R(27);
                BL(0x8017CE40u, hle_fn_80171400);
                R(0) = 1;
                gm_set_u32(R(27) + 20, R(0));
                R(4) = 0;
                R(0) = gm_u32(R(31) + 12);
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(3) = R(31) + R(0);
                gm_set_u32(R(3) + 32, R(4));
            }
        }
    }
    R(11) = R(1) + 48;
}

/* 0x8017CF10 fn_8017CF10 (by use) - HomeButton::getPaneNo(pane): the main buttons, then the ten others, by name; -1 for none
   called by: hb_start_point, hb_start_left, hb_start_trig */
static void hb_pane_number(GM_CTX) {
    I2_FN(0x8017CF10u);
    NV_R(30, gm_u32(R(3) + 12));
    NV_R(28, R(4) + 180);
    NV_R(29, 0 - 1);
    NV_R(31, HB_MAIN_PANES);
    NV_R(27, 0);
    for (;;) {
        cr_cmp_s(ctx, 0, (int32_t)R(27), (int32_t)R(30));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        R(4) = gm_u32(R(31) + 0);
        R(3) = R(28);
        BL(0x8017CF4Cu, hle_strcmp);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            NV_R(29, R(27));
            break;
        }
        NV_R(31, R(31) + 4);
        NV_R(27, R(27) + 1);
    }
    NV_R(27, 0);
    NV_R(31, HB_BUTTON_PANES);
    for (;;) {
        R(4) = gm_u32(R(31) + 0);
        R(3) = R(28);
        BL(0x8017CF84u, hle_strcmp);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            NV_R(29, R(27) + R(30));
            R(11) = R(1) + 32;
            R(3) = R(29);
            return;
        }
        NV_R(27, R(27) + 1);
        NV_R(31, R(31) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(27), 10);
        if (!CR_BIT(ctx, 0)) {
            R(11) = R(1) + 32;
            R(3) = R(29);
            return;
        }
        GM_LOOP();
    }
}

/* 0x8017CFC0 fn_8017CFC0 (by use) - HomeButton::getSelectBtnNum: the button chosen, in the last state only, else -1
   called by: hbm_calc */
static void hb_get_select(GM_CTX) {
    R(0) = gm_u32(R(3) + 20);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 18);
    if (CR_BIT(ctx, 2)) {
        R(3) = gm_u32(R(3) + 184);
    } else {
        R(3) = 0xFFFFFFFFu;
    }
}

/* 0x8017CFE0 fn_8017CFE0 (by use) - HomeButton::setAdjustFlag(on): the pointer and the layout scaled for 16:9
   called by: hbm_set_adjust_flag */
static void hb_set_adjust(GM_CTX) {
    GM_FRAME(32); GM_NV_KEEP; i2_epi_t i2_epi_ __attribute__((cleanup(i2_epi_end))) = { ctx, ctx->lr };   /* (a late frame) */
    R(5) = (uint32_t)-(int32_t)R(4);
    R(5) = R(5) |R(4);
    R(4) = rotl32(R(5), 1) & 0x1u;
    CR0(ctx, R(4));
    R(0) = gm_u8(R(3) + 680);
    R(0) = (rotl32(R(5), 6) & 0x20u) | (R(0) & ~0x20u);
    gm_set_u8(R(3) + 680, R(0));
    gm_set_u8(R(3) + 143, R(4));
    if (CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(3) + 568);
        R(5) = 0x802F0000u;
        LFS(0, D_802F5D94);
        R(4) = gm_u32(R(4) + 16);
        STFS(R(1) + 8, 0);
        STFS(R(4) + 68, 0);
        STFS(R(4) + 72, 0);
        R(4) = gm_u32(R(3) + 4);
        STFS(R(1) + 12, 0);
        R(0) = gm_u32(R(4) + 32);
        STFS(R(1) + 24, 0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        STFS(R(1) + 28, 0);
        if (CR_BIT(ctx, 2)) {
            R(4) = gm_u32(R(3) + 572);
            R(4) = gm_u32(R(4) + 16);
            STFS(R(4) + 68, 0);
            STFS(R(4) + 72, 0);
            R(4) = gm_u32(R(3) + 576);
            R(4) = gm_u32(R(4) + 16);
            STFS(R(4) + 68, 0);
            STFS(R(4) + 72, 0);
            R(4) = gm_u32(R(3) + 580);
            R(4) = gm_u32(R(4) + 16);
            STFS(R(4) + 68, 0);
            STFS(R(4) + 72, 0);
            R(3) = gm_u32(R(3) + 584);
            R(3) = gm_u32(R(3) + 16);
            STFS(R(3) + 68, 0);
            STFS(R(3) + 72, 0);
        }
    } else {
        R(5) = gm_u32(R(3) + 4);
        R(4) = gm_u32(R(3) + 568);
        LFS(1, R(5) + 56);
        LFS(0, R(5) + 52);
        R(4) = gm_u32(R(4) + 16);
        STFS(R(1) + 16, 0);
        STFS(R(4) + 68, 0);
        STFS(R(4) + 72, 1);
        R(4) = gm_u32(R(3) + 4);
        STFS(R(1) + 20, 1);
        R(0) = gm_u32(R(4) + 32);
        STFS(R(1) + 24, 0);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        STFS(R(1) + 28, 1);
        if (CR_BIT(ctx, 2)) {
            R(4) = gm_u32(R(3) + 572);
            R(4) = gm_u32(R(4) + 16);
            STFS(R(4) + 68, 0);
            STFS(R(4) + 72, 1);
            R(4) = gm_u32(R(3) + 576);
            R(4) = gm_u32(R(4) + 16);
            STFS(R(4) + 68, 0);
            STFS(R(4) + 72, 1);
            R(4) = gm_u32(R(3) + 580);
            R(4) = gm_u32(R(4) + 16);
            STFS(R(4) + 68, 0);
            STFS(R(4) + 72, 1);
            R(3) = gm_u32(R(3) + 584);
            R(3) = gm_u32(R(3) + 16);
            STFS(R(3) + 68, 0);
            STFS(R(3) + 72, 1);
        }
    }
}

/* 0x8017D110 fn_8017D110 (by use) - HomeButtonEventHandler::onEvent(id, event, data): point, leave, press with A
   called by: the table at 8032AF38 */
static void hb_on_event(GM_CTX) {
    I2_FN(0x8017D110u);
    NV_R(31, R(6));
    NV_R(30, R(5));
    NV_R(29, R(3));
    R(3) = gm_u32(R(3) + 4);
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 40);
    ctx->ctr = R(12);
    { ctx->lr = 0x8017D148u; ppc_call_indirect(ctx, base, ctx->ctr); }
    R(12) = gm_u32(R(3) + 0);
    R(12) = gm_u32(R(12) + 100);
    ctx->ctr = R(12);
    { ctx->lr = 0x8017D158u; ppc_call_indirect(ctx, base, ctx->ctr); }
    cr_cmp_u(ctx, 0, R(30), 0x1u);
    R(5) = gm_u32(R(29) + 8);
    R(4) = R(3);
    if (CR_BIT(ctx, 2)) {
        R(3) = R(5);
        R(5) = R(31);
        BL(0x8017D188u, hle_fn_8017A120);
    } else {
        cr_cmp_u(ctx, 0, R(30), 0x2u);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(5);
            BL(0x8017D194u, hle_fn_8017AF70);
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(31) + 16);
                R(0) = R(0) & 0x800u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(5);
                    BL(0x8017D1ACu, hle_fn_8017BA40);
                }
            }
        }
    }
}

/* 0x8017D1D0 fn_8017D1D0 (by use) - HomeButton::startBlackOut
   called by: hbm_start_black_out */
static void hb_start_black_out(GM_CTX) {
    I2_FN(0x8017D1D0u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(3) + 154);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(0) = 1;
        gm_set_u8(R(3) + 154, R(0));
        NV_R(30, R(31));
        NV_R(29, 0);
        for (;;) {
            R(3) = gm_u32(R(30) + 684);
            BL(0x8017D210u, hle_fn_801738F0);
            NV_R(29, R(29) + 1);
            NV_R(30, R(30) + 4);
            cr_cmp_s(ctx, 0, (int32_t)R(29), 4);
            if (!CR_BIT(ctx, 0)) break;
            GM_LOOP();
        }
        R(4) = gm_u32(R(31) + 20);
        R(3) = 0;
        gm_set_u8(R(31) + 149, R(3));
        R(0) = R(4) - 5;
        cr_cmp_u(ctx, 0, R(0), 0x2u);
        gm_set_u8(R(31) + 150, R(3));
        gm_set_u8(R(31) + 152, R(3));
        gm_set_u8(R(31) + 153, R(3));
        int go1 = 0;
        if (!CR_BIT(ctx, 1)) {
            go1 = 1;
        } else {
            cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = 1;
                gm_set_u8(R(31) + 149, R(0));
                R(0) = 1;
                gm_set_u8(R(31) + 150, R(0));
            } else {
                cr_cmp_s(ctx, 0, (int32_t)R(4), 1);
                if (CR_BIT(ctx, 2)) {
                    R(0) = 1;
                    gm_set_u8(R(31) + 150, R(0));
                } else {
                    cr_cmp_s(ctx, 0, (int32_t)R(4), 3);
                    if (CR_BIT(ctx, 2)) go1 = 1;
                }
            }
        }
        if (go1) {
            cr_cmp_s(ctx, 0, (int32_t)R(4), 3);
            int go2 = 0;
            if (!CR_BIT(ctx, 2)) {
                go2 = 1;
            } else {
                R(0) = gm_u32(R(31) + 24);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 5);
                int go3 = 0;
                if (CR_BIT(ctx, 2)) {
                    go3 = 1;
                } else {
                    go2 = 1;
                }
                if (go3) {
                    R(3) = R(31) + 1512;
                    BL(0x8017D2A4u, hle_fn_801AB640);
                    R(3) = gm_u32(R(31) + 524);
                    BL(0x8017D2ACu, fn_801DFAF0);
                }
            }
            if (go2) {
                cr_cmp_s(ctx, 0, (int32_t)R(4), 5);
                int go4 = 0;
                if (!CR_BIT(ctx, 2)) {
                    go4 = 1;
                } else {
                    R(0) = gm_u8(R(31) + 145);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (!CR_BIT(ctx, 2)) {
                        go4 = 1;
                    } else {
                        R(3) = R(31) + 1512;
                        BL(0x8017D2A4u, hle_fn_801AB640);
                        R(3) = gm_u32(R(31) + 524);
                        BL(0x8017D2ACu, fn_801DFAF0);
                    }
                }
                if (go4) {
                    R(0) = gm_u8(R(31) + 146);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = gm_u32(R(31) + 524);
                        BL(0x8017D32Cu, fn_801DFAF0);
                    } else {
                        cr_cmp_s(ctx, 0, (int32_t)R(4), 3);
                        if (!CR_BIT(ctx, 1)) {
                            R(3) = gm_u32(R(31) + 524);
                            BL(0x8017D32Cu, fn_801DFAF0);
                        } else {
                            R(0) = 1;
                            gm_set_u8(R(31) + 152, R(0));
                            BL(0x8017D2D0u, fn_801DFAD0);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            if (CR_BIT(ctx, 2)) {
                                R(3) = R(31) + 1512;
                                BL(0x8017D2E0u, hle_fn_801AB640);
                                R(3) = R(31) + 1512;
                                R(4) = 1;
                                BL(0x8017D2ECu, hle_fn_801ABA70);
                                R(4) = 0x80000000u;
                                R(0) = gm_u32(OS_BUS_CLOCK);
                                R(3) = 0x10620000u;
                                R(4) = R(3) + 19923;
                                R(7) = FN_80178B40;
                                R(0) = rotl32(R(0), 30) & 0x3FFFFFFFu;
                                R(3) = R(31) + 1512;
                                R(0) = ((uint64_t)R(4) * R(0)) >> 32;
                                R(5) = 0;
                                R(0) = rotl32(R(0), 26) & 0x3FFFFFFu;
                                R(6) = (int32_t)R(0) * 100;
                                BL(0x8017D320u, OSSetAlarm_801AB540);
                            }
                        }
                    }
                }
            }
            R(0) = 1;
            gm_set_u8(R(31) + 153, R(0));
        }
        R(3) = gm_u32(R(31) + 1112);
        R(0) = 0x43300000u;
        R(4) = 0x802F0000u;
        R(6) = 19;
        R(3) = R(3) ^ 0x80000000u;
        gm_set_u32(R(1) + 12, R(3));
        { uint32_t ea_ = (uint32_t)(D_802F5DC0); ctx->f[1].u = ld64(base, ea_); }
        R(5) = 1;
        gm_set_u32(R(1) + 8, R(0));
        R(3) = 2;
        R(4) = gm_u32(R(31) + 4);
        { uint32_t ea_ = (uint32_t)(R(1) + 8); ctx->f[0].u = ld64(base, ea_); }
        gm_set_u32(R(31) + 20, R(6));
        FS(0, F(0) - F(1));
        gm_set_u32(R(31) + 1116, R(5));
        gm_set_u32(R(31) + 184, R(3));
        STFS(R(31) + 1948, 0);
        R(12) = gm_u32(R(4) + 20);
        cr_cmp_s(ctx, 0, (int32_t)R(12), 0);
        if (!CR_BIT(ctx, 2)) {
            ctx->f[0].u = fctiw_bits(F(0), 1);
            R(3) = 3;
            { uint32_t ea_ = (uint32_t)(R(1) + 8); st64(base, ea_, ctx->f[0].u); }
            R(4) = gm_u32(R(1) + 12);
            ctx->ctr = R(12);
            { ctx->lr = 0x8017D39Cu; ppc_call_indirect(ctx, base, ctx->ctr); }
        }
    }
}

/* 0x8017D3C0 SetupVolume - HomeButton::setBlackOutColor (the symbol map calls it SetupVolume: wrong)
   called by: hbm_set_black_out_color */
static void hb_set_black_out_color(GM_CTX) {
    gm_set_u8(R(3) + 1121, R(4));
    gm_set_u8(R(3) + 1122, R(5));
    gm_set_u8(R(3) + 1123, R(6));
}

/* 0x8017D3D0 fn_8017D3D0 (by use) - HomeButton: sets +1560 (what it is for is not established)
   called by: hbm_set_1560 */
static void hb_set_1560(GM_CTX) {
    gm_set_u32(R(3) + 1560, R(4));
}

/* 0x8017D3E0 fn_8017D3E0 (by use) - HomeButton::updateSound: the sound library, then each controller's
   called by: hbm_update_sound */
static void hb_update_sound(GM_CTX) {
    I2_FN(0x8017D3E0u);
    NV_R(30, R(3));
    BL(0x8017D3FCu, hle_fn_80174AE0);
    NV_R(31, 0);
    for (;;) {
        R(3) = gm_u32(R(30) + 684);
        BL(0x8017D408u, hle_fn_80173620);
        NV_R(31, R(31) + 1);
        NV_R(30, R(30) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 4);
        if (!CR_BIT(ctx, 0)) return;
        GM_LOOP();
    }
}


/* ================================================================== nw4hbm::lyt: animations */

/* 0x8017D430 fn_8017D430 (by use) - lyt: a step curve's value at a frame (u16)
   called by: lyt_anim_animate_pane, lyt_anim_animate_material */
static void lyt_step_curve(GM_CTX) {
    cr_cmp_u(ctx, 0, R(4), 0x1u);
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(3) + 0);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            R(0) = rotl32(R(4), 3) & 0xFFFFFFF8u;
            R(5) = R(3) + R(0);
            LFS(0, R(5) - 8);
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (CR_BIT(ctx, 2)) {
                R(3) = gm_u16(R(5) - 4);
                return;
            }
            R(5) = R(4) - 1;
            R(6) = 0;
            for (;;) {
                R(0) = R(5) - 1;
                cr_cmp_s(ctx, 0, (int32_t)R(6), (int32_t)R(0));
                if (CR_BIT(ctx, 2)) break;
                cr_cmp_s(ctx, 0, (int32_t)R(6), (int32_t)R(5));
                if (CR_BIT(ctx, 2)) break;
                GM_LOOP();
                R(4) = R(6) + R(5);
                R(0) = rotl32(R(4), 1) & 0x1u;
                R(4) = R(0) + R(4);
                R(0) = rotl32(R(4), 2) & 0xFFFFFFF8u;
                LFS(0, R(3) + R(0));
                { int32_t v_ = (int32_t)R(4); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(4) = (uint32_t)(v_ >> 1); }
                cr_fcmp(ctx, 0, F(1), F(0));
                R(0) = ctx->cr;
                R(0) = rotl32(R(0), 1) & 0x1u;
                CR0(ctx, R(0));
                if (!CR_BIT(ctx, 2)) R(5) = R(4);
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (!CR_BIT(ctx, 2)) continue;
                R(6) = R(4);
            }
            R(5) = rotl32(R(5), 3) & 0xFFFFFFF8u;
            R(4) = 0x802F0000u;
            LFS(2, R(3) + R(5));
            R(0) = 0;
            LFS(0, F_M0_001);
            FS(1, F(1) - F(2));
            cr_fcmp(ctx, 0, F(0), F(1));
            if (CR_BIT(ctx, 0)) {
                R(4) = 0x802F0000u;
                LFS(0, D_802F5E14);
                cr_fcmp(ctx, 0, F(1), F(0));
                if (CR_BIT(ctx, 0)) R(0) = 1;
            }
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(3) + R(5);
                R(3) = gm_u16(R(3) + 4);
                return;
            }
            R(0) = rotl32(R(6), 3) & 0xFFFFFFF8u;
            R(3) = R(3) + R(0);
            R(3) = gm_u16(R(3) + 4);
            return;
        }
    }
    R(3) = gm_u16(R(3) + 4);
}

/* 0x8017D520 GetHermiteCurveValue - lyt: GetHermiteCurveValue(frame, keys, count)
   called by: lyt_anim_animate_pane, lyt_anim_animate_material */
static void lyt_hermite_curve(GM_CTX) {
    GM_FN(0x8017D520u); GM_NV_KEEP;   /* (no LR saved: r0 stays as the body leaves it) */
    cr_cmp_u(ctx, 0, R(4), 0x1u);
    R(6) = F_M0_001;
    if (!CR_BIT(ctx, 2)) {
        LFS(0, R(3) + 0);
        cr_fcmp(ctx, 0, F(1), F(0));
        CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
        if (!CR_BIT(ctx, 2)) {
            R(0) = (int32_t)R(4) * 12;
            R(5) = R(3) + R(0);
            LFS(0, R(5) - 12);
            cr_fcmp(ctx, 0, F(1), F(0));
            CR_SETBIT(ctx, 2, (CR_BIT(ctx, 1) | CR_BIT(ctx, 2)));
            if (!CR_BIT(ctx, 2)) {
                R(8) = R(4) - 1;
                R(7) = 0;
                for (;;) {
                    R(0) = R(8) - 1;
                    cr_cmp_s(ctx, 0, (int32_t)R(7), (int32_t)R(0));
                    if (CR_BIT(ctx, 2)) break;
                    cr_cmp_s(ctx, 0, (int32_t)R(7), (int32_t)R(8));
                    if (CR_BIT(ctx, 2)) break;
                    GM_LOOP();
                    R(5) = R(7) + R(8);
                    R(0) = rotl32(R(5), 1) & 0x1u;
                    R(0) = R(0) + R(5);
                    { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x1u) != 0; R(5) = (uint32_t)(v_ >> 1); }
                    R(0) = (int32_t)R(5) * 12;
                    LFS(0, R(3) + R(0));
                    cr_fcmp(ctx, 0, F(1), F(0));
                    CR_SETBIT(ctx, 2, (CR_BIT(ctx, 0) | CR_BIT(ctx, 2)));
                    R(0) = ctx->cr;
                    R(0) = rotl32(R(0), 3) & 0x1u;
                    CR0(ctx, R(0));
                    if (!CR_BIT(ctx, 2)) R(8) = R(5);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (!CR_BIT(ctx, 2)) continue;
                    R(7) = R(5);
                }
                R(5) = (int32_t)R(8) * 12;
                LFS(0, F_M0_001);
                R(0) = 0;
                LFS(2, R(3) + R(5));
                R(9) = R(3) + R(5);
                R(5) = (int32_t)R(7) * 12;
                FS(2, F(1) - F(2));
                R(5) = R(3) + R(5);
                cr_fcmp(ctx, 0, F(0), F(2));
                if (CR_BIT(ctx, 0)) {
                    LFS(0, D_802F5E14);
                    cr_fcmp(ctx, 0, F(2), F(0));
                    if (CR_BIT(ctx, 0)) R(0) = 1;
                }
                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                if (CR_BIT(ctx, 2)) {
                    LFS(2, R(5) + 0);
                    LFS(0, R(9) + 0);
                    FS(7, F(1) - F(2));
                    LFS(6, D_802F5E14_4);
                    FS(0, F(0) - F(2));
                    LFS(4, D_802F5E14_8);
                    LFS(1, D_802F5E14_C);
                    FS(2, F(7) * F(7));
                    FS(5, F(6) / F(0));
                    LFS(0, D_802F5E14_10);
                    LFS(8, R(5) + 4);
                    LFS(9, R(9) + 4);
                    LFS(10, R(5) + 8);
                    LFS(11, R(9) + 8);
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
                } else {
                    R(0) = R(4) - 1;
                    cr_cmp_u(ctx, 0, R(8), R(0));
                    if (CR_BIT(ctx, 0)) {
                        R(0) = R(8) + 1;
                        LFS(1, R(9) + 0);
                        R(0) = (int32_t)R(0) * 12;
                        LFS(0, R(3) + R(0));
                        cr_fcmp(ctx, 0, F(1), F(0));
                        if (CR_BIT(ctx, 2)) {
                            R(3) = R(3) + R(0);
                            LFS(1, R(3) + 4);
                            return;
                        }
                    }
                    LFS(1, R(9) + 4);
                }
            } else {
                LFS(1, R(5) - 8);
            }
            return;
        }
    }
    LFS(1, R(3) + 4);
}

/* 0x8017D6F0 fn_8017D6F0 (by use) - AnimTransform::GetFrameSize
   called by: hb_create */
static void lyt_anim_frame_size(GM_CTX) {
    R(3) = gm_u32(R(3) + 12);
    R(3) = gm_u16(R(3) + 8);
}

/* 0x8017D700 fn_8017D700 (by use) - AnimTransformBasic's constructor
   called by: lyt_layout_create_anim */
static void lyt_anim_basic_ctor(GM_CTX) {
    R(4) = 0x802F0000u;
    R(0) = 0;
    LFS(0, F_0);
    R(4) = VT_ANIM_BASIC;
    gm_set_u32(R(3) + 4, R(0));
    gm_set_u32(R(3) + 8, R(0));
    gm_set_u32(R(3) + 12, R(0));
    STFS(R(3) + 16, 0);
    gm_set_u32(R(3) + 0, R(4));
    gm_set_u32(R(3) + 20, R(0));
    gm_set_u32(R(3) + 24, R(0));
    gm_set_u16(R(3) + 28, R(0));
}

/* 0x8017D740 fn_8017D740 (by use) - AnimTransformBasic's destructor
   called by: the table at 8032B000 */
static void lyt_anim_basic_dtor(GM_CTX) {
    I2_FN(0x8017D740u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(3) + 24);
        R(5) = VT_ANIM_BASIC;
        gm_set_u32(R(3) + 0, R(5));
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = 0x80380000u;
            R(3) = gm_u32(LYT_ALLOCATOR_PTR);
            BL(0x8017D788u, fn_801D5550);
        }
        R(4) = gm_u32(R(30) + 20);
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = 0x80380000u;
            R(3) = gm_u32(LYT_ALLOCATOR_PTR);
            BL(0x8017D7A0u, fn_801D5550);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x8017D7B0u, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x8017D7D0 fn_8017D7D0 (by use) - AnimTransformBasic::SetResource: the animation's block, its textures' objects
   called by: the table at 8032B004 */
static void lyt_anim_set_resource(GM_CTX) {
    I2_FN(0x8017D7D0u);
    R(6) = gm_u16(R(4) + 12);
    R(0) = 0;
    gm_set_u32(R(3) + 12, R(4));
    NV_R(30, R(3));
    cr_cmp_s(ctx, 0, (int32_t)R(6), 0);
    NV_R(31, R(4));
    gm_set_u32(R(3) + 20, R(0));
    NV_R(24, R(5));
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80380000u;
        R(4) = rotl32(R(6), 2) & 0x3FFFCu;
        R(3) = gm_u32(LYT_ALLOCATOR_PTR);
        BL(0x8017D818u, MEMAllocFromAllocator_801D5540);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        gm_set_u32(R(30) + 20, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(30) + 12);
            NV_R(25, 0);
            NV_R(26, 0);
            NV_R(29, 0x74690000u);
            NV_R(28, R(3) + 20);
            NV_R(27, R(28));
            for (;;) {
                R(3) = gm_u32(R(30) + 12);
                R(0) = gm_u16(R(3) + 12);
                cr_cmp_s(ctx, 0, (int32_t)R(25), (int32_t)R(0));
                if (!CR_BIT(ctx, 0)) break;
                GM_LOOP();
                R(12) = gm_u32(R(24) + 0);
                R(3) = R(24);
                R(0) = gm_u32(R(27) + 0);
                R(4) = R(29) + 28007;
                R(12) = gm_u32(R(12) + 12);
                R(6) = 0;
                R(5) = R(28) + R(0);
                ctx->ctr = R(12);
                { ctx->lr = 0x8017D864u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(4) = gm_u32(R(30) + 20);
                NV_R(27, R(27) + 4);
                NV_R(25, R(25) + 1);
                gm_set_u32(R(4) + R(26), R(3));
                NV_R(26, R(26) + 4);
            }
        }
    }
    R(0) = gm_u16(R(31) + 14);
    R(3) = 0x80380000u;
    R(3) = gm_u32(LYT_ALLOCATOR_PTR);
    R(4) = rotl32(R(0), 4) & 0xFFFFFFF0u;
    BL(0x8017D89Cu, MEMAllocFromAllocator_801D5540);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    gm_set_u32(R(30) + 24, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(31) + 14);
        R(4) = 0;
        gm_set_u16(R(30) + 28, R(0));
        R(5) = rotl32(R(0), 4) & 0xFFFFFFF0u;
        BL(0x8017D8BCu, memset_800046B4);
        R(5) = 0;
        R(4) = 0;
        for (;;) {
            R(0) = gm_u16(R(31) + 14);
            R(3) = R(5) & 0xFFFFu;
            cr_cmp_u(ctx, 0, R(3), R(0));
            if (!CR_BIT(ctx, 0)) {
                R(11) = R(1) + 48;
                return;
            }
            GM_LOOP();
            R(3) = gm_u32(R(30) + 24);
            R(0) = rotl32(R(5), 4) & 0xFFFF0u;
            R(3) = R(3) + R(0);
            CR0(ctx, R(3));
            if (!CR_BIT(ctx, 2)) {
                gm_set_u32(R(3) + 0, R(4));
                gm_set_u32(R(3) + 4, R(4));
                gm_set_u8(R(3) + 14, R(4));
                gm_set_u32(R(3) + 8, R(4));
                gm_set_u16(R(3) + 12, R(4));
            }
            R(5) = R(5) + 1;
        }
    }
    R(11) = R(1) + 48;
}

/* 0x8017D920 fn_8017D920 (by use) - AnimTransformBasic::Bind(pane, recursive)
   called by: the table at 8032B008 */
static void lyt_anim_bind_pane(GM_CTX) {
    I2_FN(0x8017D920u);
    R(6) = gm_u32(R(3) + 12);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    R(0) = gm_u32(R(6) + 16);
    NV_R(30, 0);
    NV_R(31, R(6) + R(0));
    for (;;) {
        R(4) = gm_u32(R(27) + 12);
        R(3) = R(30) & 0xFFFFu;
        R(0) = gm_u16(R(4) + 14);
        cr_cmp_u(ctx, 0, R(3), R(0));
        if (!CR_BIT(ctx, 0)) {
            R(11) = R(1) + 32;
            return;
        }
        GM_LOOP();
        R(0) = rotl32(R(30), 2) & 0x3FFFCu;
        R(0) = gm_u32(R(31) + R(0));
        R(4) = R(4) + R(0);
        R(0) = gm_u8(R(4) + 21);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(12) = gm_u32(R(28) + 0);
            R(3) = R(28);
            R(5) = R(29);
            R(12) = gm_u32(R(12) + 64);
            ctx->ctr = R(12);
            { ctx->lr = 0x8017D9C8u; ppc_call_indirect(ctx, base, ctx->ctr); }
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(27) + 24);
                R(5) = rotl32(R(30), 4) & 0xFFFF0u;
                R(4) = R(0) + R(5);
                gm_set_u32(R(4) + 8, R(27));
                gm_set_u16(R(4) + 12, R(30));
                R(0) = gm_u32(R(27) + 24);
                R(4) = R(0) + R(5);
                BL(0x8017D9F0u, fn_80183500);
            }
        } else {
            R(12) = gm_u32(R(28) + 0);
            R(3) = R(28);
            R(5) = R(29);
            R(12) = gm_u32(R(12) + 60);
            ctx->ctr = R(12);
            { ctx->lr = 0x8017D984u; ppc_call_indirect(ctx, base, ctx->ctr); }
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(27) + 24);
                R(5) = rotl32(R(30), 4) & 0xFFFF0u;
                R(4) = R(0) + R(5);
                gm_set_u32(R(4) + 8, R(27));
                gm_set_u16(R(4) + 12, R(30));
                R(0) = gm_u32(R(27) + 24);
                R(4) = R(0) + R(5);
                BL(0x8017D9ACu, fn_80184310);
            }
        }
        NV_R(30, R(30) + 1);
    }
}

/* 0x8017DA20 fn_8017DA20 (by use) - AnimTransformBasic::Bind(material)
   called by: the table at 8032B00C */
static void lyt_anim_bind_material(GM_CTX) {
    I2_FN(0x8017DA20u);
    NV_R(30, 0);
    NV_R(29, R(4));
    NV_R(28, R(3));
    R(5) = gm_u32(R(3) + 12);
    R(0) = gm_u32(R(5) + 16);
    NV_R(31, R(5) + R(0));
    for (;;) {
        R(4) = gm_u32(R(28) + 12);
        R(3) = R(30) & 0xFFFFu;
        R(0) = gm_u16(R(4) + 14);
        cr_cmp_u(ctx, 0, R(3), R(0));
        if (!CR_BIT(ctx, 0)) return;
        GM_LOOP();
        R(0) = rotl32(R(30), 2) & 0x3FFFCu;
        R(0) = gm_u32(R(31) + R(0));
        R(4) = R(4) + R(0);
        R(0) = gm_u8(R(4) + 21);
        cr_cmp_u(ctx, 0, R(0), 0x1u);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(29) + 4;
            BL(0x8017DA78u, hle_fn_8017E530);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u32(R(28) + 24);
                R(5) = rotl32(R(30), 4) & 0xFFFF0u;
                R(3) = R(29);
                R(4) = R(0) + R(5);
                gm_set_u32(R(4) + 8, R(28));
                gm_set_u16(R(4) + 12, R(30));
                R(0) = gm_u32(R(28) + 24);
                R(4) = R(0) + R(5);
                BL(0x8017DAA4u, fn_80183500);
            }
        }
        NV_R(30, R(30) + 1);
    }
}

/* 0x8017DAE0 fn_8017DAE0 (by use) - AnimTransformBasic::Animate(index, pane): position / size, visibility, vertex colours
   called by: the table at 8032B010 */
static void lyt_anim_animate_pane(GM_CTX) {
    I2_FN(0x8017DAE0u);
    R(7) = gm_u32(R(3) + 12);
    R(6) = 0x802F0000u;
    R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    LFS(31, F_0_5);
    R(0) = gm_u32(R(7) + 16);
    NV_R(24, R(3));
    NV_R(25, R(5));
    NV_R(31, R(1) + 8);
    R(0) = R(7) + R(0);
    NV_R(26, 0);
    R(0) = gm_u32(R(4) + R(0));
    NV_R(30, R(7) + R(0));
    NV_R(28, R(30) + 24);
    for (;;) {
        R(0) = gm_u8(R(30) + 20);
        cr_cmp_s(ctx, 0, (int32_t)R(26), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) {
            R(11) = R(1) + 64;
            return;
        }
        GM_LOOP();
        R(0) = gm_u32(R(28) + 0);
        R(3) = gm_u32(R(30) + R(0));
        NV_R(29, R(30) + R(0));
        NV_R(27, R(29) + 8);
        R(0) = R(3) + 0xADB40000u;
        cr_cmp_u(ctx, 0, R(0), 0x5041u);
        if (CR_BIT(ctx, 2)) {
            LFS(30, R(24) + 16);
            NV_R(23, 0);
            for (;;) {
                R(0) = gm_u8(R(29) + 4);
                cr_cmp_s(ctx, 0, (int32_t)R(23), (int32_t)R(0));
                if (!CR_BIT(ctx, 0)) break;
                GM_LOOP();
                R(0) = gm_u32(R(27) + 0);
                FMR(1, 30);
                NV_R(22, R(29) + R(0));
                R(0) = gm_u32(R(22) + 8);
                R(4) = gm_u16(R(22) + 4);
                R(3) = R(22) + R(0);
                BL(0x8017DB94u, hle_GetHermiteCurveValue);
                R(0) = gm_u8(R(22) + 1);
                NV_R(27, R(27) + 4);
                NV_R(23, R(23) + 1);
                R(0) = rotl32(R(0), 2) & 0xFFFFFFFCu;
                R(3) = R(25) + R(0);
                STFS(R(3) + 44, 1);
            }
        } else {
            cr_cmp_u(ctx, 0, R(0), 0x5649u);
            if (CR_BIT(ctx, 2)) {
                LFS(30, R(24) + 16);
                NV_R(23, 0);
                for (;;) {
                    R(0) = gm_u8(R(29) + 4);
                    cr_cmp_s(ctx, 0, (int32_t)R(23), (int32_t)R(0));
                    if (!CR_BIT(ctx, 0)) break;
                    GM_LOOP();
                    R(0) = gm_u32(R(27) + 0);
                    FMR(1, 30);
                    R(3) = R(29) + R(0);
                    R(0) = gm_u32(R(3) + 8);
                    R(4) = gm_u16(R(3) + 4);
                    R(3) = R(3) + R(0);
                    BL(0x8017DBE4u, hle_fn_8017D430);
                    R(4) = R(3) & 0xFFFFu;
                    R(0) = gm_u8(R(25) + 207);
                    R(3) = (uint32_t)-(int32_t)R(4);
                    NV_R(27, R(27) + 4);
                    R(3) = R(3) |R(4);
                    R(0) = R(0) & 0xFEu;
                    R(0) = (rotl32(R(3), 1) & 0x1u) | (R(0) & ~0x1u);
                    gm_set_u8(R(25) + 207, R(0));
                    NV_R(23, R(23) + 1);
                }
            } else {
                cr_cmp_u(ctx, 0, R(0), 0x5643u);
                if (CR_BIT(ctx, 2)) {
                    R(0) = gm_u8(R(29) + 4);
                    NV_R(23, 0);
                    LFS(30, R(24) + 16);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                    if (CR_BIT(ctx, 1)) {
                        for (;;) {
                            R(0) = gm_u8(R(29) + 4);
                            cr_cmp_s(ctx, 0, (int32_t)R(23), (int32_t)R(0));
                            if (!CR_BIT(ctx, 0)) break;
                            GM_LOOP();
                            R(0) = gm_u32(R(27) + 0);
                            FMR(1, 30);
                            NV_R(22, R(29) + R(0));
                            R(0) = gm_u32(R(22) + 8);
                            R(4) = gm_u16(R(22) + 4);
                            R(3) = R(22) + R(0);
                            BL(0x8017DC4Cu, hle_GetHermiteCurveValue);
                            FS(0, F(1) + F(31));
                            { uint32_t ea_ = (uint32_t)(R(31) + 0); psq_st(ctx, base, 0, ea_, 1, 2); }
                            R(3) = R(25);
                            R(12) = gm_u32(R(25) + 0);
                            R(5) = gm_u8(R(1) + 8);
                            R(12) = gm_u32(R(12) + 48);
                            R(4) = gm_u8(R(22) + 1);
                            ctx->ctr = R(12);
                            { ctx->lr = 0x8017DC70u; ppc_call_indirect(ctx, base, ctx->ctr); }
                            NV_R(27, R(27) + 4);
                            NV_R(23, R(23) + 1);
                        }
                    }
                }
            }
        }
        NV_R(28, R(28) + 4);
        NV_R(26, R(26) + 1);
    }
}

/* 0x8017DCC0 fn_8017DCC0 (by use) - AnimTransformBasic::Animate(index, material): colours, texture matrices, the texture itself
   called by: the table at 8032B014 */
static void lyt_anim_animate_material(GM_CTX) {
    I2_FN(0x8017DCC0u);
    R(7) = gm_u32(R(3) + 12);
    R(6) = 0x802F0000u;
    R(4) = rotl32(R(4), 2) & 0xFFFFFFFCu;
    LFS(30, F_0_5);
    R(0) = gm_u32(R(7) + 16);
    NV_R(22, R(3));
    NV_R(23, R(5));
    NV_R(31, R(1) + 8);
    R(0) = R(7) + R(0);
    NV_R(24, 0);
    R(0) = gm_u32(R(4) + R(0));
    NV_R(29, R(7) + R(0));
    NV_R(27, R(29) + 24);
    for (;;) {
        R(0) = gm_u8(R(29) + 20);
        cr_cmp_s(ctx, 0, (int32_t)R(24), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) {
            R(11) = R(1) + 64;
            return;
        }
        GM_LOOP();
        R(0) = gm_u32(R(27) + 0);
        R(3) = gm_u32(R(29) + R(0));
        NV_R(28, R(29) + R(0));
        NV_R(26, R(28) + 8);
        R(0) = R(3) + 0xADB40000u;
        cr_cmp_u(ctx, 0, R(0), 0x4D43u);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(28) + 4);
            NV_R(25, 0);
            LFS(31, R(22) + 16);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 1)) {
                for (;;) {
                    R(0) = gm_u8(R(28) + 4);
                    cr_cmp_s(ctx, 0, (int32_t)R(25), (int32_t)R(0));
                    if (!CR_BIT(ctx, 0)) break;
                    GM_LOOP();
                    R(0) = gm_u32(R(26) + 0);
                    FMR(1, 31);
                    NV_R(21, R(28) + R(0));
                    R(0) = gm_u32(R(21) + 8);
                    R(4) = gm_u16(R(21) + 4);
                    R(3) = R(21) + R(0);
                    BL(0x8017DD90u, hle_GetHermiteCurveValue);
                    FS(0, F(1) + F(30));
                    { uint32_t ea_ = (uint32_t)(R(31) + 0); psq_st(ctx, base, 0, ea_, 1, 5); }
                    R(6) = 0 - 1024;
                    R(0) = (uint32_t)(int16_t)gm_u16(R(1) + 8);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), -1024);
                    if (!CR_BIT(ctx, 0)) R(6) = R(0);
                    R(0) = (uint32_t)(int16_t)R(6);
                    R(4) = gm_u8(R(21) + 1);
                    cr_cmp_s(ctx, 0, (int32_t)R(0), 1023);
                    R(3) = R(23);
                    R(5) = 1023;
                    if (!CR_BIT(ctx, 1)) R(5) = R(6);
                    R(5) = (uint32_t)(int16_t)R(5);
                    BL(0x8017DDD0u, fn_801823E0);
                    NV_R(26, R(26) + 4);
                    NV_R(25, R(25) + 1);
                }
            }
        } else {
            cr_cmp_u(ctx, 0, R(0), 0x5453u);
            if (CR_BIT(ctx, 2)) {
                LFS(29, R(22) + 16);
                NV_R(30, 0);
                for (;;) {
                    R(0) = gm_u8(R(28) + 4);
                    cr_cmp_s(ctx, 0, (int32_t)R(30), (int32_t)R(0));
                    if (!CR_BIT(ctx, 0)) break;
                    GM_LOOP();
                    R(3) = gm_u32(R(26) + 0);
                    R(0) = gm_u32(R(23) + 76);
                    NV_R(21, R(28) + R(3));
                    R(3) = gm_u8(R(28) + R(3));
                    R(0) = rotl32(R(0), 8) & 0xFu;
                    cr_cmp_u(ctx, 0, R(3), R(0));
                    if (CR_BIT(ctx, 0)) {
                        R(0) = gm_u32(R(21) + 8);
                        FMR(1, 29);
                        R(4) = gm_u16(R(21) + 4);
                        R(3) = R(21) + R(0);
                        BL(0x8017DE24u, hle_GetHermiteCurveValue);
                        FMR(31, 1);
                        NV_R(25, gm_u8(R(21) + 1));
                        NV_R(21, gm_u8(R(21) + 0));
                        R(3) = R(23);
                        BL(0x8017DE38u, fn_80182060);
                        R(4) = (int32_t)R(21) * 20;
                        R(0) = rotl32(R(25), 2) & 0xFFFFFFFCu;
                        R(3) = R(3) + R(4);
                        STFS(R(3) + R(0), 31);
                    }
                    NV_R(26, R(26) + 4);
                    NV_R(30, R(30) + 1);
                }
            } else {
                cr_cmp_u(ctx, 0, R(0), 0x5450u);
                if (CR_BIT(ctx, 2)) {
                    NV_R(25, gm_u32(R(22) + 20));
                    cr_cmp_s(ctx, 0, (int32_t)R(25), 0);
                    if (!CR_BIT(ctx, 2)) {
                        LFS(29, R(22) + 16);
                        NV_R(30, 0);
                        for (;;) {
                            R(0) = gm_u8(R(28) + 4);
                            cr_cmp_s(ctx, 0, (int32_t)R(30), (int32_t)R(0));
                            if (!CR_BIT(ctx, 0)) break;
                            GM_LOOP();
                            R(3) = gm_u32(R(26) + 0);
                            R(0) = gm_u32(R(23) + 80);
                            NV_R(21, R(28) + R(3));
                            R(3) = gm_u8(R(28) + R(3));
                            R(0) = rotl32(R(0), 4) & 0xFu;
                            cr_cmp_u(ctx, 0, R(3), R(0));
                            if (CR_BIT(ctx, 0)) {
                                R(0) = gm_u8(R(21) + 1);
                                cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                                if (CR_BIT(ctx, 2)) {
                                    R(0) = gm_u32(R(21) + 8);
                                    FMR(1, 29);
                                    R(4) = gm_u16(R(21) + 4);
                                    R(3) = R(21) + R(0);
                                    BL(0x8017DEB4u, hle_fn_8017D430);
                                    R(0) = rotl32(R(3), 2) & 0x3FFFCu;
                                    R(4) = gm_u8(R(21) + 0);
                                    R(5) = gm_u32(R(25) + R(0));
                                    R(3) = R(23);
                                    BL(0x8017DEC8u, fn_801822F0);
                                }
                            }
                            NV_R(26, R(26) + 4);
                            NV_R(30, R(30) + 1);
                        }
                    }
                } else {
                    cr_cmp_u(ctx, 0, R(0), 0x494Du);
                    if (CR_BIT(ctx, 2)) {
                        LFS(29, R(22) + 16);
                        NV_R(30, 0);
                        for (;;) {
                            R(0) = gm_u8(R(28) + 4);
                            cr_cmp_s(ctx, 0, (int32_t)R(30), (int32_t)R(0));
                            if (!CR_BIT(ctx, 0)) break;
                            GM_LOOP();
                            R(3) = gm_u32(R(26) + 0);
                            R(0) = gm_u32(R(23) + 76);
                            NV_R(25, R(28) + R(3));
                            R(3) = gm_u8(R(28) + R(3));
                            R(0) = rotl32(R(0), 14) & 0x3u;
                            cr_cmp_u(ctx, 0, R(3), R(0));
                            if (CR_BIT(ctx, 0)) {
                                R(0) = gm_u32(R(25) + 8);
                                FMR(1, 29);
                                R(4) = gm_u16(R(25) + 4);
                                R(3) = R(25) + R(0);
                                BL(0x8017DF1Cu, hle_GetHermiteCurveValue);
                                FMR(31, 1);
                                NV_R(21, gm_u8(R(25) + 1));
                                NV_R(25, gm_u8(R(25) + 0));
                                R(3) = R(23);
                                BL(0x8017DF30u, fn_801820A0);
                                R(4) = (int32_t)R(25) * 20;
                                R(0) = rotl32(R(21), 2) & 0xFFFFFFFCu;
                                R(3) = R(3) + R(4);
                                STFS(R(3) + R(0), 31);
                            }
                            NV_R(26, R(26) + 4);
                            NV_R(30, R(30) + 1);
                        }
                    }
                }
            }
        }
        NV_R(27, R(27) + 4);
        NV_R(24, R(24) + 1);
    }
}


/* ================================================================== nw4hbm::lyt: the archive's resources */

/* 0x8017DFA0 fn_8017DFA0 (by use) - lyt: the AnimationLink of an animation in a list
   called by: fn_80183540, fn_80184350, fn_801843D0 */
static void lyt_find_anim_link(GM_CTX) {
    R(5) = gm_u32(R(3) + 4);
    R(0) = R(3) + 4;
    for (;;) {
        cr_cmp_u(ctx, 0, R(5), R(0));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
            return;
        }
        GM_LOOP();
        R(3) = gm_u32(R(5) + 8);
        cr_cmp_u(ctx, 0, R(4), R(3));
        if (CR_BIT(ctx, 2)) {
            R(3) = R(5);
            return;
        }
        R(5) = gm_u32(R(5) + 0);
    }
}

/* 0x8017DFE0 fn_8017DFE0 (by use) - ArcResourceAccessor: a file by type and name in a folder of the archive, its folders searched too
   called by: lyt_find_resource, lyt_get_resource_sub */
static void lyt_find_resource(GM_CTX) {
    I2_FN(0x8017DFE0u);
    R(6) = 0x80330000u;
    R(5) = R(1) + 24;
    NV_R(30, 0 - 1);
    NV_R(29, R(4));
    R(4) = D_8032B078;
    NV_R(28, R(3));
    BL(0x8017E018u, ARCOpenDir_8019FF00);
    NV_R(31, 0x80330000u);
    for (;;) {
        R(3) = R(1) + 24;
        R(4) = R(1) + 8;
        BL(0x8017E088u, ARCReadDir_8019FF80);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = R(1) + 24;
            BL(0x8017E098u, ARCCloseDir_801A0040);
            R(3) = R(30);
            return;
        }
        GM_LOOP();
        R(0) = gm_u32(R(1) + 16);
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(4) = gm_u32(R(1) + 20);
            R(3) = R(29);
            BL(0x8017E06Cu, fn_802E886C);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                NV_R(30, gm_u32(R(1) + 12));
                R(3) = R(1) + 24;
                BL(0x8017E098u, ARCCloseDir_801A0040);
                R(3) = R(30);
                return;
            }
        } else {
            R(4) = gm_u32(R(1) + 20);
            R(3) = R(28);
            BL(0x8017E038u, ARCChangeDir_8019FEA0);
            R(3) = R(28);
            R(4) = R(29);
            BL(0x8017E044u, hle_fn_8017DFE0);
            NV_R(30, R(3));
            R(3) = R(28);
            R(4) = D_8032B07C;
            BL(0x8017E054u, ARCChangeDir_8019FEA0);
            cr_cmp_s(ctx, 0, (int32_t)R(30), -1);
            if (!CR_BIT(ctx, 2)) {
                R(3) = R(1) + 24;
                BL(0x8017E098u, ARCCloseDir_801A0040);
                R(3) = R(30);
                return;
            }
        }
    }
}

/* 0x8017E0C0 fn_8017E0C0 (by use) - ArcResourceAccessor: a file's address (and size) by its type's folder and name
   called by: lyt_arc_get_resource */
static void lyt_get_resource_sub(GM_CTX) {
    I2_FN(0x8017E0C0u);
    NV_R(26, R(3));
    NV_R(27, R(4));
    NV_R(28, R(5));
    NV_R(29, R(6));
    NV_R(30, R(7));
    NV_R(31, 0 - 1);
    BL(0x8017E0F0u, ARCConvertPathToEntrynum_8019FA00);
    cr_cmp_s(ctx, 0, (int32_t)R(3), -1);
    if (!CR_BIT(ctx, 2)) {
        R(3) = R(26);
        R(4) = R(27);
        BL(0x8017E104u, ARCChangeDir_8019FEA0);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            cr_cmp_s(ctx, 0, (int32_t)R(28), 0);
            if (!CR_BIT(ctx, 2)) {
                R(3) = rotl32(R(28), 8) & 0xFFu;
                R(6) = rotl32(R(28), 16) & 0xFFFFu;
                R(5) = rotl32(R(28), 24) & 0xFFFFFFu;
                R(0) = 0;
                gm_set_u8(R(1) + 8, R(3));
                R(3) = R(26);
                R(4) = R(1) + 8;
                gm_set_u8(R(1) + 9, R(6));
                gm_set_u8(R(1) + 10, R(5));
                gm_set_u8(R(1) + 11, R(28));
                gm_set_u8(R(1) + 12, R(0));
                BL(0x8017E158u, ARCConvertPathToEntrynum_8019FA00);
                cr_cmp_s(ctx, 0, (int32_t)R(3), -1);
                if (!CR_BIT(ctx, 2)) {
                    R(3) = R(26);
                    R(4) = R(1) + 8;
                    BL(0x8017E16Cu, ARCChangeDir_8019FEA0);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(3) = R(26);
                        R(4) = R(29);
                        BL(0x8017E180u, ARCConvertPathToEntrynum_8019FA00);
                        NV_R(31, R(3));
                        R(3) = R(26);
                        R(4) = D_8032B07C;
                        BL(0x8017E194u, ARCChangeDir_8019FEA0);
                    }
                }
            } else {
                R(3) = R(26);
                R(4) = R(29);
                BL(0x8017E120u, hle_fn_8017DFE0);
                NV_R(31, R(3));
            }
            R(3) = R(26);
            R(4) = D_8032B07C;
            BL(0x8017E1A4u, ARCChangeDir_8019FEA0);
        }
    }
    cr_cmp_s(ctx, 0, (int32_t)R(31), -1);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        R(3) = R(26);
        R(4) = R(31);
        R(5) = R(1) + 16;
        BL(0x8017E1BCu, ARCFastOpen_8019F9B0);
        R(3) = R(1) + 16;
        BL(0x8017E1C4u, ARCGetStartAddrInMem_8019FE50);
        cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
        NV_R(31, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(1) + 16;
            BL(0x8017E1D8u, ARCGetLength_8019FE80);
            gm_set_u32(R(30) + 0, R(3));
        }
        R(3) = R(1) + 16;
        BL(0x8017E1E4u, ARCClose_8019FE90);
        R(3) = R(31);
    }
    R(11) = R(1) + 64;
}

/* 0x8017E210 fn_8017E210 (by use) - ArcResourceAccessor's constructor
   called by: hb_create */
static void lyt_arc_ctor(GM_CTX) {
    I2_FN(0x8017E210u);
    NV_R(31, R(3));
    BL(0x8017E228u, fn_80184C40);
    R(5) = R(31) + 40;
    R(0) = 0;
    gm_set_u32(R(31) + 32, R(0));
    R(4) = VT_ARC_ACCESSOR;
    R(3) = R(31);
    gm_set_u32(R(31) + 0, R(4));
    gm_set_u32(R(31) + 36, R(0));
    gm_set_u32(R(31) + 40, R(5));
    gm_set_u32(R(31) + 44, R(5));
}

/* 0x8017E270 fn_8017E270 (by use) - ArcResourceAccessor::Attach(archive, root folder)
   called by: hb_create */
static void lyt_arc_attach(GM_CTX) {
    I2_FN(0x8017E270u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    R(3) = R(30);
    R(4) = R(29) + 4;
    BL(0x8017E2A0u, ARCInitHandle_8019F660);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        gm_set_u32(R(29) + 32, R(30));
        R(4) = R(31);
        R(3) = R(29) + 48;
        R(5) = 127;
        BL(0x8017E2C4u, strncpy_802E19F8);
        R(0) = 0;
        gm_set_u8(R(29) + 175, R(0));
        R(3) = 1;
    } else {
        R(3) = 0;
    }
}

/* 0x8017E2F0 fn_8017E2F0 (by use) - ArcResourceAccessor::GetResource(type, name, size)
   called by: the table at 8032B08C */
static void lyt_arc_get_resource(GM_CTX) {
    R(8) = R(4);
    R(0) = R(5);
    R(7) = R(6);
    R(4) = R(3) + 48;
    R(5) = R(8);
    R(6) = R(0);
    R(3) = R(3) + 4;
    hle_fn_8017E0C0(ctx, base);
}

/* 0x8017E310 fn_8017E310 (by use) - ArcResourceAccessor::GetFont(name)
   called by: the table at 8032B090 */
static void lyt_arc_get_font(GM_CTX) {
    I2_FN(0x8017E310u);
    NV_R(30, R(3) + 40);
    NV_R(29, R(4));
    NV_R(31, gm_u32(R(3) + 40));
    for (;;) {
        cr_cmp_u(ctx, 0, R(31), R(30));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
            return;
        }
        GM_LOOP();
        R(3) = R(29);
        R(4) = R(31) + 8;
        BL(0x8017E344u, hle_strcmp);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = gm_u32(R(31) + 136);
            return;
        }
        NV_R(31, gm_u32(R(31) + 0));
    }
}


/* ================================================================== nw4hbm::lyt: Bounding, the common helpers, drawing */

/* 0x8017E380 fn_8017E380 (by use) - Bounding's constructor
   called by: fn_80180240 */
static void lyt_bounding_ctor(GM_CTX) {
    I2_FN(0x8017E380u);
    NV_R(31, R(3));
    BL(0x8017E398u, fn_801836B0);
    R(3) = R(31);
    R(4) = VT_BOUNDING;
    gm_set_u32(R(31) + 0, R(4));
}

/* 0x8017E3C0 fn_8017E3C0 (by use) - Bounding's destructor
   called by: the table at 8032B100 */
static void lyt_bounding_dtor(GM_CTX) {
    I2_FN(0x8017E3C0u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(4));
    NV_R(30, R(3));
    if (!CR_BIT(ctx, 2)) {
        R(4) = 0;
        BL(0x8017E3ECu, fn_801837D0);
        cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(30);
            BL(0x8017E3FCu, hle___dl__FPv);
        }
    }
    R(3) = R(30);
}

/* 0x8017E420 fn_8017E420 (by use) - Bounding::DrawSelf: its outline, when the draw info asks for it
   called by: the table at 8032B110 */
static void lyt_bounding_draw(GM_CTX) {
    I2_FN(0x8017E420u);
    NV_R(31, R(3));
    R(0) = gm_u8(R(4) + 80);
    R(0) = rotl32(R(0), 29) & 0x1u;
    CR0(ctx, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 96);
        ctx->ctr = R(12);
        { ctx->lr = 0x8017E450u; ppc_call_indirect(ctx, base, ctx->ctr); }
        R(4) = 0xFF0000u;
        R(3) = R(31);
        R(0) = R(4) + 255;
        gm_set_u32(R(1) + 8, R(0));
        BL(0x8017E464u, fn_801845A0);
        gm_set_u32(R(1) + 20, R(4));
        R(4) = R(31) + 76;
        R(5) = R(1) + 8;
        gm_set_u32(R(1) + 16, R(3));
        R(3) = R(1) + 16;
        BL(0x8017E47Cu, hle_fn_8017F0B0);
    }
}

/* 0x8017E490 fn_8017E490 (by use) - a small destructor
   called by: fn_80180780, fn_80181910, fn_801846A0, fn_801847D0, fn_80184C60, fn_80184F20, fn_801860B0, fn_801862C0 */
static void lyt_dtor_e490(GM_CTX) {
    I2_FN(0x8017E490u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 1)) BL(0x8017E4B8u, hle___dl__FPv);
    }
    R(3) = R(31);
}

/* 0x8017E4D0 fn_8017E4D0 (by use) - Bounding's GetRuntimeTypeInfo
   called by: the table at 8032B104 */
static void lyt_bounding_rtti(GM_CTX) {
    R(3) = HBM_BOUNDING_RTTI;
}

/* 0x8017E4E0 fn_8017E4E0 (by use) - the static initialiser of Bounding's type record: its parent is Pane's
   called by: the table at 802EDC04 */
static void lyt_bounding_sinit(GM_CTX) {
    R(3) = 0x80370000u;
    R(4) = LYT_PANE_RTTI;
    gm_set_u32(HBM_BOUNDING_RTTI, R(4));
}

/* 0x8017E500 fn_8017E500 (by use) - lyt: two pane names are the same (16 characters)
   called by: lyt_group_find, fn_80183AD0 */
static void lyt_equals_pane_name(GM_CTX) {
    I2_FN(0x8017E500u);
    R(5) = 16;
    BL(0x8017E514u, hle_strncmp);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x8017E530 fn_8017E530 (by use) - lyt: two material names are the same (20 characters)
   called by: lyt_anim_bind_material, fn_80183B80, fn_80186410 */
static void lyt_equals_material_name(GM_CTX) {
    I2_FN(0x8017E530u);
    R(5) = 20;
    BL(0x8017E544u, hle_strncmp);
    R(0) = cntlzw(R(3));
    R(3) = rotl32(R(0), 27) & 0x7FFFFFFu;
}

/* 0x8017E560 fn_8017E560 (by use) - lyt: a resource file's header (byte order and version)
   called by: lyt_layout_create_anim */
static void lyt_test_file_header(GM_CTX) {
    R(0) = gm_u16(R(3) + 4);
    R(4) = 0;
    cr_cmp_u(ctx, 0, R(0), 0xFEFFu);
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(3) + 6);
        cr_cmp_u(ctx, 0, R(0), 0x8u);
        if (CR_BIT(ctx, 2)) R(4) = 1;
    }
    R(3) = R(4);
}

/* 0x8017E590 fn_8017E590 (by use) - lyt: the same, and the file's kind
   called by: lyt_layout_build */
static void lyt_test_file_header_kind(GM_CTX) {
    R(0) = gm_u32(R(3) + 0);
    R(5) = 0;
    cr_cmp_u(ctx, 0, R(4), R(0));
    if (CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(3) + 4);
        cr_cmp_u(ctx, 0, R(0), 0xFEFFu);
        if (CR_BIT(ctx, 2)) {
            R(0) = gm_u16(R(3) + 6);
            cr_cmp_u(ctx, 0, R(0), 0x8u);
            if (CR_BIT(ctx, 2)) R(5) = 1;
        }
    }
    R(3) = R(5);
}

/* 0x8017E5D0 fn_8017E5D0 (by use) - TexCoordAry's constructor
   called by: fn_801846A0, fn_801860B0 */
static void lyt_texcoord_ctor(GM_CTX) {
    R(0) = 0;
    gm_set_u8(R(3) + 0, R(0));
    gm_set_u8(R(3) + 1, R(0));
    gm_set_u32(R(3) + 4, R(0));
}

/* 0x8017E5F0 fn_8017E5F0 (by use) - TexCoordAry::Free
   called by: fn_801847D0, fn_801862C0 */
static void lyt_texcoord_free(GM_CTX) {
    I2_FN(0x8017E5F0u);
    NV_R(31, R(3));
    R(4) = gm_u32(R(3) + 4);
    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0x80380000u;
        R(3) = gm_u32(LYT_ALLOCATOR_PTR);
        BL(0x8017E61Cu, fn_801D5550);
        R(0) = 0;
        gm_set_u32(R(31) + 4, R(0));
        gm_set_u8(R(31) + 0, R(0));
        gm_set_u8(R(31) + 1, R(0));
    }
}

/* 0x8017E640 fn_8017E640 (by use) - TexCoordAry::Reserve(count)
   called by: fn_801846A0, fn_801860B0 */
static void lyt_texcoord_reserve(GM_CTX) {
    I2_FN(0x8017E640u);
    NV_R(31, R(4));
    NV_R(30, R(3));
    R(0) = gm_u8(R(3) + 0);
    cr_cmp_u(ctx, 0, R(0), R(4));
    if (CR_BIT(ctx, 0)) {
        R(4) = gm_u32(R(3) + 4);
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = 0x80380000u;
            R(3) = gm_u32(LYT_ALLOCATOR_PTR);
            BL(0x8017E680u, fn_801D5550);
            R(0) = 0;
            gm_set_u32(R(30) + 4, R(0));
            gm_set_u8(R(30) + 0, R(0));
            gm_set_u8(R(30) + 1, R(0));
        }
        R(3) = 0x80380000u;
        R(4) = rotl32(R(31), 5) & 0x1FE0u;
        R(3) = gm_u32(LYT_ALLOCATOR_PTR);
        BL(0x8017E6A0u, MEMAllocFromAllocator_801D5540);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        gm_set_u32(R(30) + 4, R(3));
        if (!CR_BIT(ctx, 2)) gm_set_u8(R(30) + 0, R(31));
    }
}

/* 0x8017E6D0 fn_8017E6D0 (by use) - TexCoordAry::SetSize(count): the new ones the whole texture
   called by: fn_801848F0 */
static void lyt_texcoord_set_size(GM_CTX) {
    R(0) = gm_u32(R(3) + 4);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(3) + 0);
        cr_cmp_u(ctx, 0, R(4), R(0));
        if (!CR_BIT(ctx, 1)) {
            R(8) = 0x80370000u;
            R(0) = gm_u8(LYT_TEXCOORD_INIT);
            R(0) = (uint32_t)(int8_t)R(0);
            CR0(ctx, R(0));
            if (CR_BIT(ctx, 2)) {
                R(5) = 0x802F0000u;
                R(7) = 0x80370000u;
                LFS(1, F_0_5E30);
                R(6) = LYT_TEXCOORD_DEFAULT;
                LFS(0, F_1_5E34);
                R(0) = 1;
                STFS(LYT_TEXCOORD_DEFAULT, 1);
                STFS(R(6) + 4, 1);
                STFS(R(6) + 8, 0);
                STFS(R(6) + 12, 1);
                STFS(R(6) + 16, 1);
                STFS(R(6) + 20, 0);
                STFS(R(6) + 24, 0);
                STFS(R(6) + 28, 0);
                gm_set_u8(LYT_TEXCOORD_INIT, R(0));
            }
            R(7) = gm_u8(R(3) + 1);
            R(6) = 0x80370000u;
            R(5) = LYT_TEXCOORD_DEFAULT;
            LFS(7, LYT_TEXCOORD_DEFAULT);
            R(0) = R(4) - R(7);
            R(6) = rotl32(R(7), 5) & 0xFFFFFFE0u;
            LFS(6, R(5) + 4);
            LFS(5, R(5) + 8);
            LFS(4, R(5) + 12);
            LFS(3, R(5) + 16);
            LFS(2, R(5) + 20);
            LFS(1, R(5) + 24);
            LFS(0, R(5) + 28);
            ctx->ctr = R(0);
            cr_cmp_s(ctx, 0, (int32_t)R(7), (int32_t)R(4));
            if (CR_BIT(ctx, 0)) {
                for (;;) {
                    R(0) = gm_u32(R(3) + 4);
                    STFS(R(6) + R(0), 7);
                    R(5) = R(0) + R(6);
                    STFS(R(5) + 4, 6);
                    R(0) = gm_u32(R(3) + 4);
                    R(5) = R(0) + R(6);
                    STFS(R(5) + 8, 5);
                    STFS(R(5) + 12, 4);
                    R(0) = gm_u32(R(3) + 4);
                    R(5) = R(0) + R(6);
                    STFS(R(5) + 16, 3);
                    STFS(R(5) + 20, 2);
                    R(0) = gm_u32(R(3) + 4);
                    R(5) = R(0) + R(6);
                    R(6) = R(6) + 32;
                    STFS(R(5) + 24, 1);
                    STFS(R(5) + 28, 0);
                    ctx->ctr--;
                    if (ctx->ctr == 0) {
                        gm_set_u8(R(3) + 1, R(4));
                        return;
                    }
                    GM_LOOP();
                }
            }
            gm_set_u8(R(3) + 1, R(4));
        }
    }
}

/* 0x8017E7D0 fn_8017E7D0 (by use) - TexCoordAry::Copy(from, count)
   called by: fn_801846A0, fn_801860B0 */
static void lyt_texcoord_copy(GM_CTX) {
    R(0) = gm_u8(R(3) + 1);
    cr_cmp_u(ctx, 0, R(0), R(5));
    if (CR_BIT(ctx, 0)) R(0) = R(5);
    gm_set_u8(R(3) + 1, R(0));
    R(6) = 0;
    ctx->ctr = R(5);
    cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
    if (CR_BIT(ctx, 1)) {
        for (;;) {
            R(0) = gm_u32(R(3) + 4);
            LFS(1, R(4) + 0);
            STFS(R(6) + R(0), 1);
            R(5) = R(0) + R(6);
            LFS(0, R(4) + 4);
            STFS(R(5) + 4, 0);
            LFS(1, R(4) + 8);
            R(0) = gm_u32(R(3) + 4);
            LFS(0, R(4) + 12);
            R(5) = R(0) + R(6);
            LFS(3, R(4) + 16);
            STFS(R(5) + 8, 1);
            LFS(2, R(4) + 20);
            STFS(R(5) + 12, 0);
            LFS(1, R(4) + 24);
            R(0) = gm_u32(R(3) + 4);
            LFS(0, R(4) + 28);
            R(4) = R(4) + 32;
            R(5) = R(0) + R(6);
            STFS(R(5) + 16, 3);
            STFS(R(5) + 20, 2);
            R(0) = gm_u32(R(3) + 4);
            R(5) = R(0) + R(6);
            R(6) = R(6) + 32;
            STFS(R(5) + 24, 1);
            STFS(R(5) + 28, 0);
            ctx->ctr--;
            if (ctx->ctr == 0) return;
            GM_LOOP();
        }
    }
}

/* 0x8017E870 fn_8017E870 (by use) - lyt: the vertex colours or the alpha change the picture
   called by: fn_80184AF0, fn_80186950, fn_80186A60, fn_80187040, fn_80187710 */
static void lyt_is_modulate_vertex_color(GM_CTX) {
    cr_cmp_u(ctx, 0, R(4), 0xFFu);
    if (CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(4) = gm_u32(R(3) + 0);
            R(0) = R(4) + 0x10000u;
            cr_cmp_u(ctx, 0, R(0), 0xFFFFu);
            if (CR_BIT(ctx, 2)) {
                R(4) = gm_u32(R(3) + 4);
                R(0) = R(4) + 0x10000u;
                cr_cmp_u(ctx, 0, R(0), 0xFFFFu);
                if (CR_BIT(ctx, 2)) {
                    R(4) = gm_u32(R(3) + 8);
                    R(0) = R(4) + 0x10000u;
                    cr_cmp_u(ctx, 0, R(0), 0xFFFFu);
                    if (CR_BIT(ctx, 2)) {
                        R(3) = gm_u32(R(3) + 12);
                        R(0) = R(3) + 0x10000u;
                        cr_cmp_u(ctx, 0, R(0), 0xFFFFu);
                        if (CR_BIT(ctx, 2)) {
                            R(3) = 0;
                            return;
                        }
                    }
                }
            }
            R(3) = 1;
            return;
        }
        R(3) = 0;
    } else {
        R(3) = 1;
    }
}

/* 0x8017E8E0 fn_8017E8E0 (by use) - lyt: a colour with its alpha multiplied
   called by: fn_801825A0, fn_80185150 */
static void lyt_multiple_alpha(GM_CTX) {
    R(0) = gm_u32(R(4) + 0);
    cr_cmp_u(ctx, 0, R(5), 0xFFu);
    gm_set_u32(R(3) + 0, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u8(R(4) + 3);
        R(4) = DIV255_MAGIC;
        R(0) = (int32_t)R(0) * (int32_t)R(5);
        R(4) = ((int64_t)(int32_t)R(4) * (int32_t)R(0)) >> 32;
        R(0) = R(4) + R(0);
        { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7Fu) != 0; R(0) = (uint32_t)(v_ >> 7); }
        R(4) = rotl32(R(0), 1) & 0x1u;
        R(0) = R(0) + R(4);
        gm_set_u8(R(3) + 3, R(0));
    }
}

/* 0x8017E920 fn_8017E920 (by use) - lyt: the vertex format for so many texture coordinates, with colours or not
   called by: fn_80184AF0, fn_80186950, fn_80186A60, fn_80187040, fn_80187710 */
static void lyt_set_vertex_format(GM_CTX) {
    I2_FN(0x8017E920u);
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x8017E944u, GXClearVtxDesc_801C4070);
    R(3) = 9;
    R(4) = 1;
    BL(0x8017E950u, GXSetVtxDesc_801C37C0);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 11;
        R(4) = 1;
        BL(0x8017E964u, GXSetVtxDesc_801C37C0);
    }
    NV_R(31, 0);
    for (;;) {
        cr_cmp_s(ctx, 0, (int32_t)R(31), (int32_t)R(30));
        if (!CR_BIT(ctx, 0)) break;
        GM_LOOP();
        R(3) = R(31) + 13;
        R(4) = 1;
        BL(0x8017E978u, GXSetVtxDesc_801C37C0);
        NV_R(31, R(31) + 1);
    }
    R(3) = 0;
    R(4) = 9;
    R(5) = 0;
    R(6) = 4;
    R(7) = 0;
    BL(0x8017E99Cu, GXSetVtxAttrFmt_801C40B0);
    cr_cmp_s(ctx, 0, (int32_t)R(29), 0);
    if (!CR_BIT(ctx, 2)) {
        R(3) = 0;
        R(4) = 11;
        R(5) = 1;
        R(6) = 5;
        R(7) = 0;
        BL(0x8017E9BCu, GXSetVtxAttrFmt_801C40B0);
    }
    NV_R(31, 0);
    for (;;) {
        cr_cmp_s(ctx, 0, (int32_t)R(31), (int32_t)R(30));
        if (!CR_BIT(ctx, 0)) return;
        GM_LOOP();
        R(4) = R(31) + 13;
        R(3) = 0;
        R(5) = 1;
        R(6) = 4;
        R(7) = 0;
        BL(0x8017E9DCu, GXSetVtxAttrFmt_801C40B0);
        NV_R(31, R(31) + 1);
    }
}

/* 0x8017EA10 fn_8017EA10 (by use) - lyt: a quad (position, size, texture coordinates, colours) to the fifo
   called by: lyt_draw_quad */
static void lyt_draw_quad_sub(GM_CTX) {
    I2_FN(0x8017EA10u);
    NV_R(27, R(3));
    NV_R(28, R(4));
    NV_R(29, R(5));
    NV_R(30, R(6));
    NV_R(31, R(7));
    R(3) = 128;
    R(4) = 0;
    R(5) = 4;
    BL(0x8017EA48u, GXBegin_801C5570);
    R(3) = 0xCC010000u;
    LFS(0, R(27) + 0);
    STFS(R(3) - 32768, 0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    LFS(0, R(27) + 4);
    STFS(R(3) - 32768, 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 0);
        gm_set_u32(R(3) - 32768, R(0));
    }
    cr_cmp_s(ctx, 1, (int32_t)R(29), 0);
    R(6) = 0;
    if (CR_BIT(ctx, 5)) {
        cr_cmp_s(ctx, 0, (int32_t)R(29), 8);
        R(4) = R(29) - 8;
        if (CR_BIT(ctx, 1)) {
            R(5) = 0;
            if (!CR_BIT(ctx, 4)) {
                R(3) = 0x80000000u;
                R(0) = R(3) - 2;
                cr_cmp_s(ctx, 0, (int32_t)R(29), (int32_t)R(0));
                if (!CR_BIT(ctx, 1)) R(5) = 1;
            }
            cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(4) + 7;
                R(5) = R(30);
                R(0) = rotl32(R(0), 29) & 0x1FFFFFFFu;
                R(3) = 0xCC010000u;
                ctx->ctr = R(0);
                cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                if (CR_BIT(ctx, 1)) {
                    for (;;) {
                        LFS(0, R(5) + 0);
                        R(6) = R(6) + 8;
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 4);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 32);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 36);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 64);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 68);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 96);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 100);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 128);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 132);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 160);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 164);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 192);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 196);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 224);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 228);
                        R(5) = R(5) + 256;
                        STFS(R(3) - 32768, 0);
                        ctx->ctr--;
                        if (ctx->ctr == 0) break;
                        GM_LOOP();
                    }
                }
            }
        }
        R(3) = rotl32(R(6), 5) & 0xFFFFFFE0u;
        R(0) = R(29) - R(6);
        R(4) = R(30) + R(3);
        R(3) = 0xCC010000u;
        ctx->ctr = R(0);
        cr_cmp_s(ctx, 0, (int32_t)R(6), (int32_t)R(29));
        if (CR_BIT(ctx, 0)) {
            for (;;) {
                LFS(0, R(4) + 0);
                STFS(R(3) - 32768, 0);
                LFS(0, R(4) + 4);
                R(4) = R(4) + 32;
                STFS(R(3) - 32768, 0);
                ctx->ctr--;
                if (ctx->ctr == 0) break;
                GM_LOOP();
            }
        }
    }
    LFS(1, R(27) + 0);
    R(3) = 0xCC010000u;
    LFS(0, R(28) + 0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    LFS(2, R(27) + 4);
    FS(0, F(1) + F(0));
    STFS(R(3) - 32768, 0);
    STFS(R(3) - 32768, 2);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 4);
        gm_set_u32(R(3) - 32768, R(0));
    }
    cr_cmp_s(ctx, 1, (int32_t)R(29), 0);
    R(6) = 0;
    if (CR_BIT(ctx, 5)) {
        cr_cmp_s(ctx, 0, (int32_t)R(29), 8);
        R(4) = R(29) - 8;
        if (CR_BIT(ctx, 1)) {
            R(5) = 0;
            if (!CR_BIT(ctx, 4)) {
                R(3) = 0x80000000u;
                R(0) = R(3) - 2;
                cr_cmp_s(ctx, 0, (int32_t)R(29), (int32_t)R(0));
                if (!CR_BIT(ctx, 1)) R(5) = 1;
            }
            cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(4) + 7;
                R(5) = R(30);
                R(0) = rotl32(R(0), 29) & 0x1FFFFFFFu;
                R(3) = 0xCC010000u;
                ctx->ctr = R(0);
                cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                if (CR_BIT(ctx, 1)) {
                    for (;;) {
                        LFS(0, R(5) + 8);
                        R(6) = R(6) + 8;
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 12);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 40);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 44);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 72);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 76);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 104);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 108);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 136);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 140);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 168);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 172);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 200);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 204);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 232);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 236);
                        R(5) = R(5) + 256;
                        STFS(R(3) - 32768, 0);
                        ctx->ctr--;
                        if (ctx->ctr == 0) break;
                        GM_LOOP();
                    }
                }
            }
        }
        R(3) = rotl32(R(6), 5) & 0xFFFFFFE0u;
        R(0) = R(29) - R(6);
        R(4) = R(30) + R(3);
        R(3) = 0xCC010000u;
        ctx->ctr = R(0);
        cr_cmp_s(ctx, 0, (int32_t)R(6), (int32_t)R(29));
        if (CR_BIT(ctx, 0)) {
            for (;;) {
                LFS(0, R(4) + 8);
                STFS(R(3) - 32768, 0);
                LFS(0, R(4) + 12);
                R(4) = R(4) + 32;
                STFS(R(3) - 32768, 0);
                ctx->ctr--;
                if (ctx->ctr == 0) break;
                GM_LOOP();
            }
        }
    }
    LFS(1, R(27) + 0);
    R(3) = 0xCC010000u;
    LFS(0, R(28) + 0);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    LFS(2, R(27) + 4);
    FS(1, F(1) + F(0));
    LFS(0, R(28) + 4);
    STFS(R(3) - 32768, 1);
    FS(0, F(2) + F(0));
    STFS(R(3) - 32768, 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 12);
        gm_set_u32(R(3) - 32768, R(0));
    }
    cr_cmp_s(ctx, 1, (int32_t)R(29), 0);
    R(6) = 0;
    if (CR_BIT(ctx, 5)) {
        cr_cmp_s(ctx, 0, (int32_t)R(29), 8);
        R(4) = R(29) - 8;
        if (CR_BIT(ctx, 1)) {
            R(5) = 0;
            if (!CR_BIT(ctx, 4)) {
                R(3) = 0x80000000u;
                R(0) = R(3) - 2;
                cr_cmp_s(ctx, 0, (int32_t)R(29), (int32_t)R(0));
                if (!CR_BIT(ctx, 1)) R(5) = 1;
            }
            cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(4) + 7;
                R(5) = R(30);
                R(0) = rotl32(R(0), 29) & 0x1FFFFFFFu;
                R(3) = 0xCC010000u;
                ctx->ctr = R(0);
                cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                if (CR_BIT(ctx, 1)) {
                    for (;;) {
                        LFS(0, R(5) + 24);
                        R(6) = R(6) + 8;
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 28);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 56);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 60);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 88);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 92);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 120);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 124);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 152);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 156);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 184);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 188);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 216);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 220);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 248);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 252);
                        R(5) = R(5) + 256;
                        STFS(R(3) - 32768, 0);
                        ctx->ctr--;
                        if (ctx->ctr == 0) break;
                        GM_LOOP();
                    }
                }
            }
        }
        R(3) = rotl32(R(6), 5) & 0xFFFFFFE0u;
        R(0) = R(29) - R(6);
        R(4) = R(30) + R(3);
        R(3) = 0xCC010000u;
        ctx->ctr = R(0);
        cr_cmp_s(ctx, 0, (int32_t)R(6), (int32_t)R(29));
        if (CR_BIT(ctx, 0)) {
            for (;;) {
                LFS(0, R(4) + 24);
                STFS(R(3) - 32768, 0);
                LFS(0, R(4) + 28);
                R(4) = R(4) + 32;
                STFS(R(3) - 32768, 0);
                ctx->ctr--;
                if (ctx->ctr == 0) break;
                GM_LOOP();
            }
        }
    }
    LFS(1, R(27) + 4);
    R(3) = 0xCC010000u;
    LFS(0, R(28) + 4);
    cr_cmp_s(ctx, 0, (int32_t)R(31), 0);
    LFS(2, R(27) + 0);
    STFS(R(3) - 32768, 2);
    FS(0, F(1) + F(0));
    STFS(R(3) - 32768, 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(31) + 8);
        gm_set_u32(R(3) - 32768, R(0));
    }
    cr_cmp_s(ctx, 1, (int32_t)R(29), 0);
    R(6) = 0;
    if (CR_BIT(ctx, 5)) {
        cr_cmp_s(ctx, 0, (int32_t)R(29), 8);
        R(4) = R(29) - 8;
        if (CR_BIT(ctx, 1)) {
            R(5) = 0;
            if (!CR_BIT(ctx, 4)) {
                R(3) = 0x80000000u;
                R(0) = R(3) - 2;
                cr_cmp_s(ctx, 0, (int32_t)R(29), (int32_t)R(0));
                if (!CR_BIT(ctx, 1)) R(5) = 1;
            }
            cr_cmp_s(ctx, 0, (int32_t)R(5), 0);
            if (!CR_BIT(ctx, 2)) {
                R(0) = R(4) + 7;
                R(5) = R(30);
                R(0) = rotl32(R(0), 29) & 0x1FFFFFFFu;
                R(3) = 0xCC010000u;
                ctx->ctr = R(0);
                cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                if (CR_BIT(ctx, 1)) {
                    for (;;) {
                        LFS(0, R(5) + 16);
                        R(6) = R(6) + 8;
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 20);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 48);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 52);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 80);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 84);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 112);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 116);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 144);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 148);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 176);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 180);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 208);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 212);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 240);
                        STFS(R(3) - 32768, 0);
                        LFS(0, R(5) + 244);
                        R(5) = R(5) + 256;
                        STFS(R(3) - 32768, 0);
                        ctx->ctr--;
                        if (ctx->ctr == 0) break;
                        GM_LOOP();
                    }
                }
            }
        }
        R(3) = rotl32(R(6), 5) & 0xFFFFFFE0u;
        R(0) = R(29) - R(6);
        R(4) = R(30) + R(3);
        R(3) = 0xCC010000u;
        ctx->ctr = R(0);
        cr_cmp_s(ctx, 0, (int32_t)R(6), (int32_t)R(29));
        if (CR_BIT(ctx, 0)) {
            for (;;) {
                LFS(0, R(4) + 16);
                STFS(R(3) - 32768, 0);
                LFS(0, R(4) + 20);
                R(4) = R(4) + 32;
                STFS(R(3) - 32768, 0);
                ctx->ctr--;
                if (ctx->ctr == 0) {
                    R(11) = R(1) + 32;
                    return;
                }
                GM_LOOP();
            }
        }
    }
    R(11) = R(1) + 32;
}

/* 0x8017EF70 fn_8017EF70 (by use) - lyt: a quad, its colours' alpha multiplied first
   called by: fn_80184AF0, fn_80186950, fn_80186A60, fn_80187040, fn_80187710 */
static void lyt_draw_quad(GM_CTX) {
    I2_FN(0x8017EF70u);
    cr_cmp_s(ctx, 0, (int32_t)R(7), 0);
    R(0) = 0xFFFFFFFFu;
    gm_set_u32(R(1) + 16, R(0));
    gm_set_u32(R(1) + 20, R(0));
    gm_set_u32(R(1) + 24, R(0));
    gm_set_u32(R(1) + 28, R(0));
    if (!CR_BIT(ctx, 2)) {
        R(0) = 2;
        R(12) = R(7);
        NV_R(31, R(1) + 16);
        R(11) = 0;
        R(9) = 0x80810000u;
        ctx->ctr = R(0);
        R(0) = R(0) | 0x0u;
        for (;;) {
            R(0) = gm_u32(R(12) + 0);
            cr_cmp_u(ctx, 0, R(8), 0xFFu);
            gm_set_u32(R(1) + 8, R(0));
            gm_set_u32(R(1) + 12, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(1) + 11);
                R(10) = DIV255_MAGIC;
                R(0) = (int32_t)R(0) * (int32_t)R(8);
                R(10) = ((int64_t)(int32_t)R(10) * (int32_t)R(0)) >> 32;
                R(0) = R(10) + R(0);
                { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7Fu) != 0; R(0) = (uint32_t)(v_ >> 7); }
                R(10) = rotl32(R(0), 1) & 0x1u;
                R(0) = R(0) + R(10);
                gm_set_u8(R(1) + 15, R(0));
            }
            R(0) = gm_u8(R(1) + 12);
            cr_cmp_u(ctx, 0, R(8), 0xFFu);
            gm_set_u8(R(31) + 0, R(0));
            R(0) = gm_u8(R(1) + 13);
            gm_set_u8(R(31) + 1, R(0));
            R(0) = gm_u8(R(1) + 14);
            gm_set_u8(R(31) + 2, R(0));
            R(0) = gm_u8(R(1) + 15);
            gm_set_u8(R(31) + 3, R(0));
            R(0) = gm_u32(R(12) + 4);
            gm_set_u32(R(1) + 8, R(0));
            gm_set_u32(R(1) + 12, R(0));
            if (!CR_BIT(ctx, 2)) {
                R(0) = gm_u8(R(1) + 11);
                R(10) = DIV255_MAGIC;
                R(0) = (int32_t)R(0) * (int32_t)R(8);
                R(10) = ((int64_t)(int32_t)R(10) * (int32_t)R(0)) >> 32;
                R(0) = R(10) + R(0);
                { int32_t v_ = (int32_t)R(0); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7Fu) != 0; R(0) = (uint32_t)(v_ >> 7); }
                R(10) = rotl32(R(0), 1) & 0x1u;
                R(0) = R(0) + R(10);
                gm_set_u8(R(1) + 15, R(0));
            }
            R(0) = gm_u8(R(1) + 12);
            R(12) = R(12) + 8;
            gm_set_u8(R(31) + 4, R(0));
            R(11) = R(11) + 1;
            R(0) = gm_u8(R(1) + 13);
            gm_set_u8(R(31) + 5, R(0));
            R(0) = gm_u8(R(1) + 14);
            gm_set_u8(R(31) + 6, R(0));
            R(0) = gm_u8(R(1) + 15);
            gm_set_u8(R(31) + 7, R(0));
            NV_R(31, R(31) + 8);
            ctx->ctr--;
            if (ctx->ctr == 0) break;
            GM_LOOP();
        }
    }
    R(8) = (uint32_t)-(int32_t)R(7);
    R(0) = R(1) + 16;
    R(7) = R(8) |R(7);
    { int32_t v_ = (int32_t)R(7); ctx->xer_ca = v_ < 0 && ((uint32_t)v_ & 0x7FFFFFFFu) != 0; R(7) = (uint32_t)(v_ >> 31); }
    R(7) = R(0) &R(7);
    BL(0x8017F090u, hle_fn_8017EA10);
}

/* 0x8017F0B0 fn_8017F0B0 (by use) - lyt: a rectangle's outline as a line strip
   called by: lyt_bounding_draw, fn_80183FD0 */
static void lyt_draw_line(GM_CTX) {
    I2_FN(0x8017F0B0u);
    NV_R(31, R(5));
    NV_R(30, R(4));
    NV_R(29, R(3));
    BL(0x8017F0D8u, GXClearVtxDesc_801C4070);
    R(3) = 9;
    R(4) = 1;
    BL(0x8017F0E4u, GXSetVtxDesc_801C37C0);
    R(3) = 0;
    R(4) = 9;
    R(5) = 0;
    R(6) = 4;
    R(7) = 0;
    BL(0x8017F0FCu, GXSetVtxAttrFmt_801C40B0);
    R(3) = 1;
    BL(0x8017F104u, GXSetNumChans_801C6AC0);
    R(3) = 4;
    R(4) = 0;
    R(5) = 0;
    R(6) = 0;
    R(7) = 0;
    R(8) = 0;
    R(9) = 2;
    BL(0x8017F124u, GXSetChanCtrl_801C6AF0);
    R(0) = gm_u32(R(31) + 0);
    R(4) = R(1) + 8;
    gm_set_u32(R(1) + 8, R(0));
    R(3) = 4;
    BL(0x8017F138u, GXSetChanMatColor_801C69E0);
    R(3) = 0;
    BL(0x8017F140u, GXSetNumTexGens_801C4A20);
    R(3) = 1;
    BL(0x8017F148u, GXSetNumTevStages_801C88F0);
    R(3) = 0;
    BL(0x8017F150u, GXSetNumIndStages_801C8110);
    R(3) = 0;
    R(4) = 255;
    R(5) = 255;
    R(6) = 4;
    BL(0x8017F164u, GXSetTevOrder_801C8790);
    R(3) = 0;
    R(4) = 4;
    BL(0x8017F170u, GXSetTevOp_801C8250);
    R(3) = 0;
    BL(0x8017F178u, GXSetTevDirect_801C8130);
    R(3) = 0;
    R(4) = 0;
    R(5) = 0;
    BL(0x8017F188u, GXSetTevSwapMode_801C8600);
    R(3) = 0;
    R(4) = 0;
    R(5) = 1;
    R(6) = 2;
    R(7) = 3;
    BL(0x8017F1A0u, GXSetTevSwapModeTable_801C8640);
    R(3) = 7;
    R(4) = 0;
    R(5) = 0;
    R(6) = 7;
    R(7) = 0;
    BL(0x8017F1B8u, GXSetAlphaCompare_801C86C0);
    R(3) = 1;
    R(4) = 4;
    R(5) = 5;
    R(6) = 15;
    BL(0x8017F1CCu, GXSetBlendMode_801C8DC0);
    R(3) = 6;
    R(4) = 0;
    BL(0x8017F1D8u, GXSetLineWidth_801C57A0);
    R(3) = 176;
    R(4) = 0;
    R(5) = 5;
    BL(0x8017F1E8u, GXBegin_801C5570);
    R(3) = 0xCC010000u;
    LFS(1, R(29) + 0);
    LFS(0, R(30) + 0);
    STFS(R(3) - 32768, 1);
    LFS(2, R(29) + 4);
    FS(3, F(1) + F(0));
    STFS(R(3) - 32768, 2);
    LFS(0, R(30) + 4);
    STFS(R(3) - 32768, 3);
    FS(0, F(2) + F(0));
    STFS(R(3) - 32768, 2);
    STFS(R(3) - 32768, 3);
    STFS(R(3) - 32768, 0);
    STFS(R(3) - 32768, 1);
    STFS(R(3) - 32768, 0);
    STFS(R(3) - 32768, 1);
    STFS(R(3) - 32768, 2);
}

/* 0x8017F250 fn_8017F250 (by use) - lyt: a GXTexObj from a TPL's first picture
   called by: fn_80180780, fn_801822F0, fn_801848A0 */
static void lyt_init_tex_obj(GM_CTX) {
    I2_FN(0x8017F250u);
    R(0) = 0x80000000u;
    NV_R(31, R(3));
    NV_R(30, R(5));
    NV_R(29, R(4));
    R(6) = gm_u32(R(4) + 8);
    cr_cmp_u(ctx, 0, R(6), R(0));
    if (CR_BIT(ctx, 0)) {
        R(3) = R(29);
        BL(0x8017F28Cu, hle_TPLBind);
    }
    R(3) = R(29);
    R(4) = R(30);
    BL(0x8017F298u, hle_TPLGet);
    R(9) = gm_u32(R(3) + 0);
    NV_R(30, R(3));
    R(0) = gm_u32(R(3) + 4);
    R(5) = gm_u8(R(9) + 33);
    R(4) = gm_u8(R(9) + 34);
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    R(3) = R(4) - R(5);
    R(0) = R(5) - R(4);
    R(0) = R(3) |R(0);
    R(10) = rotl32(R(0), 1) & 0x1u;
    if (CR_BIT(ctx, 2)) {
        R(4) = gm_u32(R(9) + 8);
        R(3) = R(31);
        R(5) = gm_u16(R(9) + 2);
        R(6) = gm_u16(R(9) + 0);
        R(7) = gm_u32(R(9) + 4);
        R(8) = gm_u32(R(9) + 12);
        R(9) = gm_u32(R(9) + 16);
        BL(0x8017F31Cu, GXInitTexObj_801C6D90);
    } else {
        R(0) = 0;
        gm_set_u32(R(1) + 8, R(0));
        R(3) = R(31);
        R(4) = gm_u32(R(9) + 8);
        R(5) = gm_u16(R(9) + 2);
        R(6) = gm_u16(R(9) + 0);
        R(7) = gm_u32(R(9) + 4);
        R(8) = gm_u32(R(9) + 12);
        R(9) = gm_u32(R(9) + 16);
        BL(0x8017F2ECu, GXInitTexObjCI_801C6FA0);
        R(4) = gm_u32(R(30) + 4);
        R(3) = R(31);
        BL(0x8017F2F8u, fn_801C7160);
    }
    R(9) = gm_u32(R(30) + 0);
    R(5) = 0x43300000u;
    R(4) = 0x802F0000u;
    gm_set_u32(R(1) + 16, R(5));
    R(7) = gm_u8(R(9) + 33);
    R(3) = R(31);
    gm_set_u32(R(1) + 20, R(7));
    R(6) = 0;
    R(0) = gm_u8(R(9) + 34);
    R(8) = 0;
    { uint32_t ea_ = (uint32_t)(D_U2F); ctx->f[2].u = ld64(base, ea_); }
    { uint32_t ea_ = (uint32_t)(R(1) + 16); ctx->f[0].u = ld64(base, ea_); }
    gm_set_u32(R(1) + 24, R(5));
    FS(1, F(0) - F(2));
    R(4) = gm_u32(R(9) + 20);
    gm_set_u32(R(1) + 28, R(0));
    R(5) = gm_u32(R(9) + 24);
    { uint32_t ea_ = (uint32_t)(R(1) + 24); ctx->f[0].u = ld64(base, ea_); }
    LFS(3, R(9) + 28);
    FS(2, F(0) - F(2));
    R(7) = gm_u8(R(9) + 32);
    BL(0x8017F374u, GXInitTexObjLOD_801C6FF0);
}


/* ================================================================== nw4hbm::lyt: DrawInfo, Group */

/* 0x8017F390 fn_8017F390 (by use) - DrawInfo's constructor
   called by: hb_ctor */
static void lyt_draw_info_ctor(GM_CTX) {
    I2_FN(0x8017F390u);
    R(5) = 0x802F0000u;
    R(4) = 0x802F0000u;
    LFS(1, F_0_5E40);
    R(5) = VT_DRAW_INFO;
    LFS(0, F_1_5E44);
    NV_R(31, R(3));
    gm_set_u32(R(3) + 0, R(5));
    R(4) = 0;
    R(5) = 1;
    STFS(R(3) + 52, 1);
    STFS(R(3) + 56, 1);
    STFS(R(3) + 60, 1);
    STFS(R(3) + 64, 1);
    STFS(R(3) + 68, 0);
    STFS(R(3) + 72, 0);
    STFS(R(3) + 76, 0);
    R(3) = R(3) + 80;
    BL(0x8017F3ECu, memset_800046B4);
    R(3) = R(31) + 4;
    BL(0x8017F3F4u, PSMTXIdentity_801C04D0);
    R(3) = R(31);
}

/* 0x8017F410 __dt__Q36nw4hbm3lyt8DrawInfoFv - DrawInfo's destructor
   called by: the table at 8032B1E8 */
static void lyt_draw_info_dtor(GM_CTX) {
    I2_FN(0x8017F410u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(31, R(3));
    if (!CR_BIT(ctx, 2)) {
        cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
        if (CR_BIT(ctx, 1)) BL(0x8017F438u, hle___dl__FPv);
    }
    R(3) = R(31);
}

/* 0x8017F450 fn_8017F450 (by use) - Group's constructor(resource, root pane): its panes found by name
   called by: lyt_layout_build */
static void lyt_group_ctor(GM_CTX) {
    I2_FN(0x8017F450u);
    NV_R(29, 0);
    R(0) = R(3) + 16;
    gm_set_u32(R(3) + 4, R(29));
    R(6) = VT_GROUP;
    NV_R(24, R(4));
    NV_R(25, R(5));
    gm_set_u32(R(3) + 0, R(6));
    NV_R(23, R(3));
    R(5) = 16;
    gm_set_u32(R(3) + 8, R(29));
    R(4) = R(4) + 8;
    gm_set_u32(R(3) + 12, R(29));
    gm_set_u32(R(3) + 16, R(0));
    gm_set_u32(R(3) + 20, R(0));
    gm_set_u8(R(3) + 40, R(29));
    R(3) = R(3) + 24;
    BL(0x8017F4ACu, hle_memcpy);
    NV_R(27, R(24) + 28);
    NV_R(26, 0);
    NV_R(28, 0);
    NV_R(31, 0x80380000u);
    for (;;) {
        R(0) = gm_u16(R(24) + 24);
        cr_cmp_s(ctx, 0, (int32_t)R(26), (int32_t)R(0));
        if (!CR_BIT(ctx, 0)) {
            R(11) = R(1) + 64;
            R(3) = R(23);
            return;
        }
        GM_LOOP();
        R(12) = gm_u32(R(25) + 0);
        R(3) = R(25);
        R(4) = R(27) + R(28);
        R(5) = 1;
        R(12) = gm_u32(R(12) + 60);
        ctx->ctr = R(12);
        { ctx->lr = 0x8017F4DCu; ppc_call_indirect(ctx, base, ctx->ctr); }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        NV_R(30, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(3) = gm_u32(LYT_ALLOCATOR_PTR);
            R(4) = 12;
            BL(0x8017F4F4u, MEMAllocFromAllocator_801D5540);
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) {
                R(5) = R(3);
                if (!CR_BIT(ctx, 2)) {
                    gm_set_u32(R(3) + 0, R(29));
                    gm_set_u32(R(3) + 4, R(29));
                }
                gm_set_u32(R(3) + 8, R(30));
                R(0) = R(23) + 16;
                R(3) = R(23) + 12;
                R(4) = R(1) + 8;
                gm_set_u32(R(1) + 8, R(0));
                BL(0x8017F524u, fn_8018A590);
            }
        }
        NV_R(28, R(28) + 16);
        NV_R(26, R(26) + 1);
    }
}

/* 0x8017F560 fn_8017F560 (by use) - Group's destructor
   called by: the table at 8032B218 */
static void lyt_group_dtor(GM_CTX) {
    I2_FN(0x8017F560u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(26, R(3));
    NV_R(27, R(4));
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(R(3) + 16));
        R(4) = VT_GROUP;
        gm_set_u32(R(3) + 0, R(4));
        NV_R(30, R(3) + 16);
        NV_R(29, 0x80380000u);
        for (;;) {
            cr_cmp_u(ctx, 0, R(31), R(30));
            if (CR_BIT(ctx, 2)) break;
            GM_LOOP();
            NV_R(28, R(31));
            NV_R(31, gm_u32(R(31) + 0));
            R(3) = R(26) + 12;
            R(4) = R(1) + 8;
            gm_set_u32(R(1) + 8, R(28));
            BL(0x8017F5B8u, fn_8018A540);
            R(3) = gm_u32(LYT_ALLOCATOR_PTR);
            R(4) = R(28);
            BL(0x8017F5C4u, fn_801D5550);
        }
        { uint32_t a_ = R(26); R(3) = a_ + 0xCu; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8017F5DCu, fn_8018A4B0);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(26);
            BL(0x8017F5ECu, hle___dl__FPv);
        }
    }
    R(11) = R(1) + 48;
    R(3) = R(26);
}

/* 0x8017F610 fn_8017F610 (by use) - GroupContainer's destructor
   called by: lyt_layout_dtor */
static void lyt_group_container_dtor(GM_CTX) {
    I2_FN(0x8017F610u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(26, R(3));
    NV_R(27, R(4));
    if (!CR_BIT(ctx, 2)) {
        NV_R(31, gm_u32(R(3) + 4));
        NV_R(30, R(3) + 4);
        NV_R(29, 0x80380000u);
        for (;;) {
            cr_cmp_u(ctx, 0, R(31), R(30));
            if (CR_BIT(ctx, 2)) break;
            GM_LOOP();
            NV_R(28, R(31));
            NV_R(31, gm_u32(R(31) + 0));
            R(3) = R(26);
            R(4) = R(1) + 8;
            gm_set_u32(R(1) + 8, R(28));
            BL(0x8017F65Cu, fn_8018A540);
            R(0) = gm_u8(R(28) + 36);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (!CR_BIT(ctx, 2)) continue;
            NV_R(28, R(28) - 4);
            R(4) = 0xFFFFFFFFu;
            R(12) = gm_u32(R(28) + 0);
            R(3) = R(28);
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            { ctx->lr = 0x8017F684u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u32(LYT_ALLOCATOR_PTR);
            R(4) = R(28);
            BL(0x8017F690u, fn_801D5550);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(26), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(26);
            R(4) = 0;
            BL(0x8017F6ACu, fn_8018A4B0);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(26);
            BL(0x8017F6BCu, hle___dl__FPv);
        }
    }
    R(11) = R(1) + 48;
    R(3) = R(26);
}

/* 0x8017F6E0 fn_8017F6E0 (by use) - GroupContainer::AppendGroup
   called by: lyt_layout_build */
static void lyt_group_append(GM_CTX) {
    I2_FN(0x8017F6E0u);
    R(5) = R(4);
    R(0) = R(3) + 4;
    R(4) = R(1) + 8;
    R(5) = R(5) + 4;
    gm_set_u32(R(1) + 8, R(0));
    BL(0x8017F704u, fn_8018A590);
}

/* 0x8017F720 fn_8017F720 (by use) - GroupContainer::FindGroupByName
   called by: hb_create */
static void lyt_group_find(GM_CTX) {
    I2_FN(0x8017F720u);
    NV_R(30, R(3) + 4);
    NV_R(28, R(4));
    NV_R(31, gm_u32(R(3) + 4));
    for (;;) {
        cr_cmp_u(ctx, 0, R(31), R(30));
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
            return;
        }
        GM_LOOP();
        NV_R(29, R(31) - 4);
        R(4) = R(28);
        R(3) = R(29) + 24;
        BL(0x8017F75Cu, hle_fn_8017E500);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(29);
            return;
        }
        NV_R(31, gm_u32(R(31) + 0));
    }
}


/* ================================================================== nw4hbm::lyt: Layout (its last functions: s7-hbm-2) */

/* 0x8017F7A0 fn_8017F7A0 (by use) - lyt: every text box below a pane gets the tag processor; recursive
   called by: lyt_set_tag_processor, fn_80180090 */
static void lyt_set_tag_processor(GM_CTX) {
    I2_FN(0x8017F7A0u);
    R(12) = gm_u32(R(3) + 0);
    NV_R(27, R(3));
    NV_R(24, R(4));
    R(12) = gm_u32(R(12) + 12);
    NV_R(26, LYT_TEXTBOX_RTTI);
    ctx->ctr = R(12);
    { ctx->lr = 0x8017F7D4u; ppc_call_indirect(ctx, base, ctx->ctr); }
    for (;;) {
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (CR_BIT(ctx, 2)) {
            R(0) = 0;
            break;
        }
        GM_LOOP();
        cr_cmp_u(ctx, 0, R(3), R(26));
        if (CR_BIT(ctx, 2)) {
            R(0) = 1;
            break;
        }
        R(3) = gm_u32(R(3) + 0);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
    if (CR_BIT(ctx, 2)) {
        R(3) = 0;
    } else {
        R(3) = R(27);
    }
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) gm_set_u32(R(3) + 244, R(24));
    NV_R(31, gm_u32(R(27) + 20));
    NV_R(28, R(27) + 20);
    NV_R(25, LYT_TEXTBOX_RTTI);
    for (;;) {
        cr_cmp_u(ctx, 0, R(31), R(28));
        if (CR_BIT(ctx, 2)) {
            R(11) = R(1) + 48;
            return;
        }
        GM_LOOP();
        NV_R(26, R(31) - 4);
        R(12) = gm_u32(R(26) + 0);
        R(3) = R(26);
        R(12) = gm_u32(R(12) + 12);
        ctx->ctr = R(12);
        { ctx->lr = 0x8017F844u; ppc_call_indirect(ctx, base, ctx->ctr); }
        for (;;) {
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (CR_BIT(ctx, 2)) {
                R(0) = 0;
                break;
            }
            GM_LOOP();
            cr_cmp_u(ctx, 0, R(3), R(25));
            if (CR_BIT(ctx, 2)) {
                R(0) = 1;
                break;
            }
            R(3) = gm_u32(R(3) + 0);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (CR_BIT(ctx, 2)) {
            R(3) = 0;
        } else {
            R(3) = R(26);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) gm_set_u32(R(3) + 244, R(24));
        NV_R(30, gm_u32(R(26) + 20));
        NV_R(27, R(26) + 20);
        for (;;) {
            cr_cmp_u(ctx, 0, R(30), R(27));
            if (CR_BIT(ctx, 2)) break;
            GM_LOOP();
            NV_R(26, R(30) - 4);
            R(12) = gm_u32(R(26) + 0);
            R(3) = R(26);
            R(12) = gm_u32(R(12) + 12);
            ctx->ctr = R(12);
            { ctx->lr = 0x8017F8ACu; ppc_call_indirect(ctx, base, ctx->ctr); }
            for (;;) {
                cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                if (CR_BIT(ctx, 2)) {
                    R(0) = 0;
                    break;
                }
                GM_LOOP();
                cr_cmp_u(ctx, 0, R(3), R(25));
                if (CR_BIT(ctx, 2)) {
                    R(0) = 1;
                    break;
                }
                R(3) = gm_u32(R(3) + 0);
            }
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(3) = 0;
            } else {
                R(3) = R(26);
            }
            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
            if (!CR_BIT(ctx, 2)) gm_set_u32(R(3) + 244, R(24));
            { uint32_t ea_ = R(26) + 20; R(29) = ld32(base, ea_); R(26) = ea_; }
            for (;;) {
                cr_cmp_u(ctx, 0, R(29), R(26));
                if (CR_BIT(ctx, 2)) break;
                GM_LOOP();
                R(4) = R(24);
                R(3) = R(29) - 4;
                BL(0x8017F904u, hle_fn_8017F7A0);
                NV_R(29, gm_u32(R(29) + 0));
            }
            NV_R(30, gm_u32(R(30) + 0));
        }
        NV_R(31, gm_u32(R(31) + 0));
    }
}

/* 0x8017F940 fn_8017F940 (by use) - Layout's constructor
   called by: hb_create */
static void lyt_layout_ctor(GM_CTX) {
    R(4) = 0x802F0000u;
    R(0) = 0;
    LFS(0, F_0_5E48);
    R(5) = R(3) + 8;
    gm_set_u32(R(3) + 4, R(0));
    R(4) = VT_LAYOUT;
    gm_set_u32(R(3) + 0, R(4));
    gm_set_u32(R(3) + 8, R(5));
    gm_set_u32(R(3) + 12, R(5));
    gm_set_u32(R(3) + 16, R(0));
    gm_set_u32(R(3) + 20, R(0));
    STFS(R(3) + 24, 0);
    STFS(R(3) + 28, 0);
    gm_set_u8(R(3) + 32, R(0));
}

/* 0x8017F980 fn_8017F980 (by use) - Layout's destructor
   called by: the table at 8032B240 */
static void lyt_layout_dtor(GM_CTX) {
    I2_FN(0x8017F980u);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    NV_R(26, R(3));
    NV_R(27, R(4));
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u32(R(3) + 20);
        R(4) = VT_LAYOUT;
        gm_set_u32(R(3) + 0, R(4));
        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
        if (!CR_BIT(ctx, 2)) {
            R(3) = R(0);
            R(4) = 0xFFFFFFFFu;
            BL(0x8017F9C8u, hle_fn_8017F610);
            R(3) = 0x80380000u;
            R(4) = gm_u32(R(26) + 20);
            R(3) = gm_u32(LYT_ALLOCATOR_PTR);
            BL(0x8017F9D8u, fn_801D5550);
        }
        R(3) = gm_u32(R(26) + 16);
        cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
        if (!CR_BIT(ctx, 2)) {
            R(0) = gm_u8(R(3) + 208);
            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
            if (CR_BIT(ctx, 2)) {
                R(12) = gm_u32(R(3) + 0);
                R(4) = 0xFFFFFFFFu;
                R(12) = gm_u32(R(12) + 8);
                ctx->ctr = R(12);
                { ctx->lr = 0x8017FA04u; ppc_call_indirect(ctx, base, ctx->ctr); }
                R(3) = 0x80380000u;
                R(4) = gm_u32(R(26) + 16);
                R(3) = gm_u32(LYT_ALLOCATOR_PTR);
                BL(0x8017FA14u, fn_801D5550);
            }
        }
        NV_R(31, gm_u32(R(26) + 8));
        NV_R(30, R(26) + 8);
        NV_R(29, 0x80380000u);
        for (;;) {
            cr_cmp_u(ctx, 0, R(31), R(30));
            if (CR_BIT(ctx, 2)) break;
            GM_LOOP();
            NV_R(28, R(31));
            NV_R(31, gm_u32(R(31) + 0));
            R(3) = R(26) + 4;
            R(4) = R(1) + 8;
            gm_set_u32(R(1) + 8, R(28));
            BL(0x8017FA3Cu, fn_8018A540);
            NV_R(28, R(28) - 4);
            R(4) = 0xFFFFFFFFu;
            R(12) = gm_u32(R(28) + 0);
            R(3) = R(28);
            R(12) = gm_u32(R(12) + 8);
            ctx->ctr = R(12);
            { ctx->lr = 0x8017FA58u; ppc_call_indirect(ctx, base, ctx->ctr); }
            R(3) = gm_u32(LYT_ALLOCATOR_PTR);
            R(4) = R(28);
            BL(0x8017FA64u, fn_801D5550);
        }
        { uint32_t a_ = R(26); R(3) = a_ + 0x4u; ctx->xer_ca = R(3) < a_; }
        CR0(ctx, R(3));
        if (!CR_BIT(ctx, 2)) {
            R(4) = 0;
            BL(0x8017FA7Cu, fn_8018A4B0);
        }
        cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
        if (CR_BIT(ctx, 1)) {
            R(3) = R(26);
            BL(0x8017FA8Cu, hle___dl__FPv);
        }
    }
    R(11) = R(1) + 48;
    R(3) = R(26);
}

/* 0x8017FAB0 fn_8017FAB0 (by use) - Layout::Build(resource, accessor): the layout file's blocks - texture, font and material lists, panes, groups
   called by: the table at 8032B244 */
static void lyt_layout_build(GM_CTX) {
    I2_FN(0x8017FAB0u);
    NV_R(31, R(4));
    R(4) = 0x524C0000u;
    NV_R(30, R(3));
    NV_R(14, R(5));
    R(4) = R(4) + 22868;
    R(3) = R(31);
    BL(0x8017FAE0u, hle_fn_8017E590);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        NV_R(22, 0);
        gm_set_u32(R(1) + 20, R(14));
        NV_R(27, 0x70610000u);
        NV_R(20, 0);
        gm_set_u32(R(1) + 8, R(22));
        NV_R(23, R(27) + 25905);
        NV_R(19, 0);
        NV_R(18, 0);
        gm_set_u32(R(1) + 12, R(22));
        NV_R(17, 0);
        NV_R(15, 0);
        NV_R(28, 0x74780000u);
        gm_set_u32(R(1) + 16, R(22));
        NV_R(25, 0x626E0000u);
        NV_R(29, 0x80380000u);
        NV_R(14, 0x6C790000u);
        R(0) = gm_u16(R(31) + 12);
        NV_R(26, 0x67720000u);
        NV_R(24, 0x666E0000u);
        NV_R(16, R(31) + R(0));
        for (;;) {
            R(0) = gm_u16(R(31) + 14);
            cr_cmp_s(ctx, 0, (int32_t)R(15), (int32_t)R(0));
            if (!CR_BIT(ctx, 0)) {
                R(3) = 1;
                R(11) = R(1) + 96;
                return;
            }
            GM_LOOP();
            R(3) = gm_u32(R(16) + 0);
            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(23));
            if (CR_BIT(ctx, 2)) {
                NV_R(19, R(20));
                NV_R(20, gm_u32(R(20) + 12));
            } else {
                int go1 = 0;
                if (!CR_BIT(ctx, 0)) {
                    R(0) = R(28) + 27697;
                    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                    if (CR_BIT(ctx, 2)) {
                        gm_set_u32(R(1) + 8, R(16));
                    } else {
                        if (!CR_BIT(ctx, 0)) {
                            R(4) = 0x776E0000u;
                            R(0) = R(4) + 25649;
                            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                            if (CR_BIT(ctx, 2)) {
                                go1 = 1;
                            } else if (CR_BIT(ctx, 0)) {
                                R(0) = R(28) + 29745;
                                cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                                if (CR_BIT(ctx, 2)) go1 = 1;
                            }
                        } else {
                            R(0) = R(27) + 29489;
                            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                            if (CR_BIT(ctx, 2)) {
                                NV_R(20, R(19));
                            } else {
                                if (!CR_BIT(ctx, 0)) {
                                    R(4) = 0x70690000u;
                                    R(0) = R(4) + 25393;
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                                    if (CR_BIT(ctx, 2)) go1 = 1;
                                } else {
                                    R(0) = R(27) + 28209;
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                                    if (CR_BIT(ctx, 2)) go1 = 1;
                                }
                            }
                        }
                    }
                } else {
                    R(0) = R(26) + 28721;
                    cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                    if (CR_BIT(ctx, 2)) {
                        cr_cmp_s(ctx, 0, (int32_t)R(18), 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(0) = gm_u32(R(30) + 20);
                            cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                            if (!CR_BIT(ctx, 2)) {
                                cr_cmp_s(ctx, 0, (int32_t)R(17), 1);
                                if (CR_BIT(ctx, 2)) {
                                    NV_R(21, gm_u32(R(30) + 16));
                                    R(4) = 44;
                                    R(3) = gm_u32(LYT_ALLOCATOR_PTR);
                                    BL(0x8017FD38u, MEMAllocFromAllocator_801D5540);
                                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                                    if (CR_BIT(ctx, 2)) {
                                        R(4) = 0;
                                    } else {
                                        R(4) = R(3);
                                        if (!CR_BIT(ctx, 2)) {
                                            R(4) = R(16);
                                            R(5) = R(21);
                                            BL(0x8017FD54u, hle_fn_8017F450);
                                            R(4) = R(3);
                                        }
                                    }
                                    cr_cmp_s(ctx, 0, (int32_t)R(4), 0);
                                    if (!CR_BIT(ctx, 2)) {
                                        R(3) = gm_u32(R(30) + 20);
                                        BL(0x8017FD70u, hle_fn_8017F6E0);
                                    }
                                }
                            }
                        } else {
                            R(3) = gm_u32(LYT_ALLOCATOR_PTR);
                            NV_R(18, 1);
                            R(4) = 12;
                            BL(0x8017FCE0u, MEMAllocFromAllocator_801D5540);
                            cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                            if (CR_BIT(ctx, 2)) {
                                R(3) = 0;
                            } else if (!CR_BIT(ctx, 2)) {
                                gm_set_u32(R(3) + 4, R(22));
                                R(4) = R(3) + 4;
                                gm_set_u32(R(3) + 8, R(22));
                                gm_set_u32(R(3) + 0, R(22));
                                gm_set_u32(R(3) + 4, R(4));
                                gm_set_u32(R(3) + 8, R(4));
                            }
                            gm_set_u32(R(30) + 20, R(3));
                        }
                    } else if (!CR_BIT(ctx, 0)) {
                        R(0) = R(14) + 29745;
                        cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                        if (CR_BIT(ctx, 2)) {
                            R(3) = gm_u8(R(16) + 8);
                            R(0) = (uint32_t)-(int32_t)R(3);
                            R(0) = R(0) |R(3);
                            R(0) = rotl32(R(0), 1) & 0x1u;
                            gm_set_u8(R(30) + 32, R(0));
                            LFS(0, R(16) + 12);
                            STFS(R(30) + 24, 0);
                            LFS(0, R(16) + 16);
                            STFS(R(30) + 28, 0);
                        } else if (!CR_BIT(ctx, 0)) {
                            R(4) = 0x6D610000u;
                            R(0) = R(4) + 29745;
                            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                            if (CR_BIT(ctx, 2)) gm_set_u32(R(1) + 16, R(16));
                        } else {
                            R(0) = R(26) + 29489;
                            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                            if (CR_BIT(ctx, 2)) NV_R(17, R(17) + 1);
                        }
                    } else {
                        R(0) = R(24) + 27697;
                        cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                        if (CR_BIT(ctx, 2)) {
                            gm_set_u32(R(1) + 12, R(16));
                        } else if (!CR_BIT(ctx, 0)) {
                            R(0) = R(26) + 25905;
                            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                            if (CR_BIT(ctx, 2)) NV_R(17, R(17) - 1);
                        } else {
                            R(0) = R(25) + 25649;
                            cr_cmp_s(ctx, 0, (int32_t)R(3), (int32_t)R(0));
                            if (CR_BIT(ctx, 2)) go1 = 1;
                        }
                    }
                }
                if (go1) {
                    R(4) = R(16);
                    R(5) = R(1) + 8;
                    BL(0x8017FC7Cu, fn_80180240);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    NV_R(21, R(3));
                    if (!CR_BIT(ctx, 2)) {
                        R(0) = gm_u32(R(30) + 16);
                        cr_cmp_s(ctx, 0, (int32_t)R(0), 0);
                        if (CR_BIT(ctx, 2)) gm_set_u32(R(30) + 16, R(3));
                        cr_cmp_s(ctx, 0, (int32_t)R(20), 0);
                        if (!CR_BIT(ctx, 2)) {
                            R(3) = R(20);
                            R(4) = R(21);
                            BL(0x8017FCACu, fn_80183910);
                        }
                        NV_R(19, R(21));
                    }
                }
            }
            R(0) = gm_u32(R(16) + 4);
            NV_R(15, R(15) + 1);
            NV_R(16, R(16) + R(0));
        }
    } else {
        R(3) = 0;
    }
    R(11) = R(1) + 96;
}

/* 0x8017FDC0 fn_8017FDC0 (by use) - Layout::CreateAnimTransform(resource, accessor)
   called by: the table at 8032B248 */
static void lyt_layout_create_anim(GM_CTX) {
    I2_FN(0x8017FDC0u);
    NV_R(29, R(4));
    NV_R(24, R(3));
    NV_R(25, R(5));
    R(3) = R(29);
    BL(0x8017FDE8u, hle_fn_8017E560);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(0) = gm_u16(R(29) + 12);
        NV_R(27, 0);
        NV_R(26, 0);
        NV_R(31, 0x80380000u);
        NV_R(28, R(29) + R(0));
        for (;;) {
            R(0) = gm_u16(R(29) + 14);
            cr_cmp_s(ctx, 0, (int32_t)R(26), (int32_t)R(0));
            if (!CR_BIT(ctx, 0)) {
                R(3) = R(27);
                R(11) = R(1) + 48;
                return;
            }
            GM_LOOP();
            R(3) = gm_u32(R(28) + 0);
            R(0) = R(3) + 0x8F9F0000u;
            cr_cmp_u(ctx, 0, R(0), 0x6931u);
            if (CR_BIT(ctx, 2)) {
                R(3) = gm_u32(R(29) + 0);
                R(0) = R(3) + 0xADB40000u;
                cr_cmp_u(ctx, 0, R(0), 0x414Eu);
                int go1 = 0;
                if (CR_BIT(ctx, 2)) {
                    go1 = 1;
                } else {
                    cr_cmp_u(ctx, 0, R(0), 0x5041u);
                    if (CR_BIT(ctx, 2)) {
                        go1 = 1;
                    } else {
                        cr_cmp_u(ctx, 0, R(0), 0x5649u);
                        if (CR_BIT(ctx, 2)) {
                            go1 = 1;
                        } else {
                            cr_cmp_u(ctx, 0, R(0), 0x5643u);
                            if (CR_BIT(ctx, 2)) {
                                go1 = 1;
                            } else {
                                cr_cmp_u(ctx, 0, R(0), 0x4D43u);
                                if (CR_BIT(ctx, 2)) {
                                    go1 = 1;
                                } else {
                                    cr_cmp_u(ctx, 0, R(0), 0x5453u);
                                    if (CR_BIT(ctx, 2)) {
                                        go1 = 1;
                                    } else {
                                        cr_cmp_u(ctx, 0, R(0), 0x5450u);
                                        if (CR_BIT(ctx, 2)) go1 = 1;
                                    }
                                }
                            }
                        }
                    }
                }
                if (go1) {
                    R(3) = gm_u32(LYT_ALLOCATOR_PTR);
                    R(4) = 32;
                    BL(0x8017FE6Cu, MEMAllocFromAllocator_801D5540);
                    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
                    if (CR_BIT(ctx, 2)) {
                        NV_R(30, 0);
                    } else {
                        NV_R(30, R(3));
                        if (!CR_BIT(ctx, 2)) {
                            BL(0x8017FE80u, hle_fn_8017D700);
                            NV_R(30, R(3));
                        }
                    }
                    cr_cmp_s(ctx, 0, (int32_t)R(30), 0);
                    if (!CR_BIT(ctx, 2)) {
                        R(12) = gm_u32(R(30) + 0);
                        R(3) = R(30);
                        R(4) = R(28);
                        R(5) = R(25);
                        R(12) = gm_u32(R(12) + 12);
                        ctx->ctr = R(12);
                        { ctx->lr = 0x8017FEB0u; ppc_call_indirect(ctx, base, ctx->ctr); }
                        NV_R(27, R(30));
                    }
                }
                cr_cmp_s(ctx, 0, (int32_t)R(27), 0);
                if (!CR_BIT(ctx, 2)) {
                    R(0) = R(24) + 8;
                    gm_set_u32(R(1) + 8, R(0));
                    R(3) = R(24) + 4;
                    R(4) = R(1) + 8;
                    R(5) = R(27) + 4;
                    BL(0x8017FED4u, fn_8018A590);
                }
            }
            R(0) = gm_u32(R(28) + 4);
            NV_R(26, R(26) + 1);
            NV_R(28, R(28) + R(0));
        }
    } else {
        R(3) = 0;
    }
    R(11) = R(1) + 48;
}

/* 0x8017FF10 fn_8017FF10 (by use) - Layout::BindAnimation
   called by: the table at 8032B24C */
static void lyt_layout_bind_anim(GM_CTX) {
    R(3) = gm_u32(R(3) + 16);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 0);
        R(5) = 1;
        R(12) = gm_u32(R(12) + 68);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x8017FF40 fn_8017FF40 (by use) - Layout::UnbindAnimation
   called by: the table at 8032B250 */
static void lyt_layout_unbind_anim(GM_CTX) {
    R(3) = gm_u32(R(3) + 16);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 0);
        R(5) = 1;
        R(12) = gm_u32(R(12) + 72);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x8017FF70 fn_8017FF70 (by use) - Layout::UnbindAllAnimation
   called by: the table at 8032B254 */
static void lyt_layout_unbind_all(GM_CTX) {
    R(12) = gm_u32(R(3) + 0);
    R(4) = 0;
    R(12) = gm_u32(R(12) + 24);
    ctx->ctr = R(12);
    ppc_call_indirect(ctx, base, ctx->ctr);
}

/* 0x8017FF90 fn_8017FF90 (by use) - Layout::SetAnimationEnable
   called by: the table at 8032B258 */
static void lyt_layout_set_anim_enable(GM_CTX) {
    R(3) = gm_u32(R(3) + 16);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 0);
        R(6) = 1;
        R(12) = gm_u32(R(12) + 88);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x8017FFC0 fn_8017FFC0 (by use) - Layout::CalculateMtx
   called by: the table at 8032B25C */
static void lyt_layout_calc_mtx(GM_CTX) {
    R(3) = gm_u32(R(3) + 16);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 16);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x8017FFE0 fn_8017FFE0 (by use) - Layout::Draw
   called by: the table at 8032B260 */
static void lyt_layout_draw(GM_CTX) {
    R(3) = gm_u32(R(3) + 16);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 20);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* 0x80180000 fn_80180000 (by use) - Layout::Animate
   called by: the table at 8032B264 */
static void lyt_layout_animate(GM_CTX) {
    R(3) = gm_u32(R(3) + 16);
    cr_cmp_s(ctx, 0, (int32_t)R(3), 0);
    if (!CR_BIT(ctx, 2)) {
        R(12) = gm_u32(R(3) + 0);
        R(12) = gm_u32(R(12) + 28);
        ctx->ctr = R(12);
        ppc_call_indirect(ctx, base, ctx->ctr);
    }
}

/* ================================================================== entries (runtime/hle_funcs.txt) */
#define A(i) GM_ARG(i)
GM_HLE_INT (fn_80171400, A(0), 40) { anim_init_frame(GM_PASS); }
GM_HLE_INT (fn_80171420, A(0), 40) { anim_calc_frame(GM_PASS); }
GM_HLE_INT (fn_80171570, A(0), 40) { group_anim_ctor(GM_PASS); }
GM_HLE_INT (fn_80171590, ctx->r[1] - 0x800, 0x800, HBM_BSS) { group_anim_dtor(GM_PASS); }
GM_HLE_INT (fn_801715D0, ctx->r[1] - 0x800, 0x800, A(0), 40, HBM_BSS) { group_anim_calc(GM_PASS); }
GM_HLE_INT (fn_80171680, ctx->r[1] - 0x800, 0x800, HBM_BSS) { gui_draw_line(GM_PASS); }
GM_HLE_INT (fn_80171850, ctx->r[1] - 0x800, 0x800, A(0), 48, HBM_BSS) { component_update(GM_PASS); }
GM_HLE_INT (fn_80171A60, GM_NO_RANGE) { component_is_visible(GM_PASS); }
GM_HLE_INT (fn_80171A70, GM_NO_RANGE) { component_is_pointed(GM_PASS); }
GM_HLE_INT (fn_80171A80, GM_NO_RANGE) { component_on_move(GM_PASS); }
GM_HLE_INT (fn_80171A90, ctx->r[1] - 0x800, 0x800, HBM_BSS) { manager_on_event(GM_PASS); }
GM_HLE_INT (fn_80171AB0, GM_NO_RANGE) { handler_on_event(GM_PASS); }
GM_HLE_INT (fn_80171AC0, GM_NO_RANGE) { component_get_id(GM_PASS); }
GM_HLE_INT (fn_80171AD0, A(0), 48) { component_set_pointed(GM_PASS); }
GM_HLE_INT (fn_80171AE0, GM_NO_RANGE) { component_on_point(GM_PASS); }
GM_HLE_INT (fn_80171AF0, GM_NO_RANGE) { component_off_point(GM_PASS); }
GM_HLE_INT (fn_80171B00, ctx->r[1] - 0x800, 0x800, A(0), 24, HBM_BSS) { manager_dtor(GM_PASS); }
GM_HLE_INT (fn_80171BC0, ctx->r[1] - 0x800, 0x800, HBM_BSS) { manager_init(GM_PASS); }
GM_HLE_INT (fn_80171C30, A(0), 48) { component_init(GM_PASS); }
GM_HLE_INT (fn_80171C60, ctx->r[1] - 0x800, 0x800, A(0), 24, A(1), 48, HBM_BSS) { manager_add_component(GM_PASS); }
GM_HLE_INT (fn_80171D30, A(0), 48) { component_set_manager(GM_PASS); }
GM_HLE_INT (fn_80171D40, ctx->r[1] - 0x800, 0x800, A(0), 24, HBM_BSS) { manager_del_component(GM_PASS); }
GM_HLE_INT (fn_80171DE0, ctx->r[1] - 0x800, 0x800, HBM_BSS) { manager_get_component(GM_PASS); }
GM_HLE_INT (fn_80171E10, ctx->r[1] - 0x800, 0x800, HBM_BSS) { manager_update(GM_PASS); }
GM_HLE_INT (fn_80171FC0, GM_NO_RANGE) { component_is_trigger_target(GM_PASS); }
GM_HLE_INT (fn_80171FD0, A(0), 48) { component_set_drag_start(GM_PASS); }
GM_HLE_INT (fn_80172000, ctx->r[1] - 0x800, 0x800, HBM_BSS) { manager_calc(GM_PASS); }
GM_HLE_INT (fn_80172070, GM_NO_RANGE) { component_calc(GM_PASS); }
GM_HLE_INT (fn_80172080, ctx->r[1] - 0x800, 0x800, HBM_BSS) { manager_draw(GM_PASS); }
GM_HLE_INT (fn_801720F0, GM_NO_RANGE) { component_draw(GM_PASS); }
GM_HLE_INT (fn_80172100, ctx->r[1] - 0x800, 0x800, HBM_BSS) { manager_set_all_trigger(GM_PASS); }
GM_HLE_INT (fn_80172180, A(0), 48) { component_set_trigger(GM_PASS); }
GM_HLE_INT (fn_80172190, ctx->r[1] - 0x800, 0x800, A(0), 44, HBM_BSS) { pane_manager_dtor(GM_PASS); }
GM_HLE_INT (fn_801722F0, ctx->r[1] - 0x800, 0x800, HBM_BSS) { pane_component_dtor(GM_PASS); }
GM_HLE_INT (fn_80172330, ctx->r[1] - 0x800, 0x800, HBM_BSS) { component_dtor(GM_PASS); }
GM_HLE_INT (fn_80172370, ctx->r[1] - 0x800, 0x800, HBM_BSS) { pane_manager_create_scene(GM_PASS); }
GM_HLE_INT (fn_801723A0, ctx->r[1] - 0x800, 0x800, HBM_BSS) { pane_manager_add_scene(GM_PASS); }
GM_HLE_INT (fn_801723C0, ctx->r[1] - 0x800, 0x800, A(0), 44, HBM_BSS) { pane_manager_walk(GM_PASS); }
GM_HLE_INT (fn_80172660, A(0), 48) { pane_component_set_pane(GM_PASS); }
GM_HLE_INT (fn_80172670, GM_NO_RANGE) { pane_get_rtti(GM_PASS); }
GM_HLE_INT (fn_80172680, ctx->r[1] - 0x800, 0x800, HBM_BSS) { pane_manager_del_scene(GM_PASS); }
GM_HLE_INT (fn_801726A0, ctx->r[1] - 0x800, 0x800, A(0), 44, HBM_BSS) { pane_manager_del_walk(GM_PASS); }
GM_HLE_INT (fn_801727C0, ctx->r[1] - 0x800, 0x800, HBM_BSS) { pane_manager_find(GM_PASS); }
GM_HLE_INT (fn_80172840, ctx->r[1] - 0x800, 0x800, HBM_BSS) { pane_manager_set_bounding_trigger(GM_PASS); }
GM_HLE_INT (fn_80172910, ctx->r[1] - 0x800, 0x800, HBM_BSS) { pane_component_contain(GM_PASS); }
GM_HLE_INT (fn_80172A40, GM_NO_RANGE) { pane_manager_get_draw_info(GM_PASS); }
GM_HLE_INT (fn_80172A50, ctx->r[1] - 0x800, 0x800, HBM_BSS) { pane_component_draw(GM_PASS); }
GM_HLE_INT (fn_80172BE0, ctx->r[1] - 0x800, 0x800, HBM_BSS) { pane_visible_up(GM_PASS); }
GM_HLE_INT (fn_80172CE0, GM_NO_RANGE) { pane_is_visible(GM_PASS); }
GM_HLE_INT (fn_80172CF0, GM_NO_RANGE) { pane_get_parent(GM_PASS); }
GM_HLE_INT (fn_80172D00, ctx->r[1] - 0x800, 0x800, HBM_BSS) { pane_component_is_visible(GM_PASS); }
GM_HLE_INT (fn_80172DE0, GM_NO_RANGE) { manager_empty_a(GM_PASS); }
GM_HLE_INT (fn_80172DF0, GM_NO_RANGE) { manager_empty_b(GM_PASS); }
GM_HLE_INT (fn_80172E00, GM_NO_RANGE) { manager_return_0(GM_PASS); }
GM_HLE_INT (fn_80172E10, A(0), 48) { component_set_drag_mask(GM_PASS); }
GM_HLE_INT (fn_80172E20, GM_NO_RANGE) { component_empty(GM_PASS); }
GM_HLE_INT (fn_80172E30, GM_NO_RANGE) { pane_component_get_pane(GM_PASS); }
GM_HLE_INT (fn_80172E40, ctx->r[1] - 0x800, 0x800, A(0), 8, A(1), 8, HBM_BSS) { manager_set_handler(GM_PASS); }
GM_HLE_INT (fn_80172E70, A(0), 8) { handler_set_manager(GM_PASS); }
GM_HLE_INT (fn_80172E80, GM_NO_RANGE) { manager_return_0b(GM_PASS); }
GM_HLE_INT (fn_80172E90, A(0), 44) { pane_manager_set_draw_info(GM_PASS); }
GM_HLE_INT (fn_80172EA0, ctx->r[1] - 0x800, 0x800, HBM_BSS) { controller_connect_cb(GM_PASS); }
GM_HLE_INT (fn_80172FB0, ctx->r[1] - 0x800, 0x800, HBM_BSS) { controller_extension_cb(GM_PASS); }
GM_HLE_INT (fn_801730C0, ctx->r[1] - 0x800, 0x800, HBM_BSS) { controller_speaker_alarm(GM_PASS); }
GM_HLE_INT (fn_80173130, ctx->r[1] - 0x800, 0x800, A(0), CONTROLLER_SIZE, HBM_BSS) { controller_ctor(GM_PASS); }
GM_HLE_INT (fn_801731F0, ctx->r[1] - 0x800, 0x800, A(0), CONTROLLER_SIZE, HBM_BSS) { controller_init_callback(GM_PASS); }
GM_HLE_INT (fn_80173290, ctx->r[1] - 0x800, 0x800, A(0), CONTROLLER_SIZE, HBM_BSS) { controller_clear_callback(GM_PASS); }
GM_HLE_INT (fn_80173310, A(0), CONTROLLER_SIZE) { controller_set_kpad(GM_PASS); }
GM_HLE_INT (fn_801734A0, A(0), CONTROLLER_SIZE) { controller_clear_kpad(GM_PASS); }
GM_HLE_INT (fn_801734C0, A(0), CONTROLLER_SIZE) { controller_set_invalid_pos(GM_PASS); }
GM_HLE_INT (fn_801734E0, ctx->r[1] - 0x800, 0x800, HBM_BSS) { controller_connect_speaker(GM_PASS); }
GM_HLE_INT (fn_801734F0, GM_NO_RANGE) { controller_disconnect(GM_PASS); }
GM_HLE_INT (fn_80173500, A(0), CONTROLLER_SIZE) { controller_set_volume(GM_PASS); }
GM_HLE_INT (fn_80173510, ctx->r[1] - 0x800, 0x800, A(0), CONTROLLER_SIZE, HBM_BSS) { controller_play_sound(GM_PASS); }
GM_HLE_INT (fn_801735B0, ctx->r[1] - 0x800, 0x800, HBM_BSS) { controller_is_playing_id(GM_PASS); }
GM_HLE_INT (fn_80173610, A(0), CONTROLLER_SIZE) { controller_clear_play(GM_PASS); }
GM_HLE_INT (fn_80173620, ctx->r[1] - 0x800, 0x800, A(0), CONTROLLER_SIZE, HBM_BSS) { controller_update_sound(GM_PASS); }
GM_HLE_INT (fn_80173860, ctx->r[1] - 0x800, 0x800, HBM_BSS) { controller_is_play_ready(GM_PASS); }
GM_HLE_INT (fn_80173870, GM_NO_RANGE) { controller_get(GM_PASS); }
GM_HLE_INT (fn_80173880, ctx->r[1] - 0x800, 0x800, A(0), CONTROLLER_SIZE, HBM_BSS) { controller_start_motor(GM_PASS); }
GM_HLE_INT (fn_801738F0, ctx->r[1] - 0x800, 0x800, A(0), CONTROLLER_SIZE, HBM_BSS) { controller_stop_motor(GM_PASS); }
GM_HLE_INT (fn_80173920, ctx->r[1] - 0x800, 0x800, A(0), CONTROLLER_SIZE, A(1), 24, HBM_BSS) { controller_get_info_async(GM_PASS); }
GM_HLE_INT (fn_801739B0, HBM_BSS) { controller_info_cb(GM_PASS); }
GM_HLE_INT (fn_801739E0, GM_NO_RANGE) { controller_info_done(GM_PASS); }
GM_HLE_INT (fn_80173A10, HBM_BSS) { controller_clear_info(GM_PASS); }
GM_HLE_INT (fn_80173A30, ctx->r[1] - 0x800, 0x800, HBM_BSS) { speaker_update(GM_PASS); }
GM_HLE_INT (fn_80173CA0, A(0), REMOTESPK_SIZE) { speaker_clear(GM_PASS); }
GM_HLE_INT (fn_80173CD0, ctx->r[1] - 0x800, 0x800, A(0), REMOTESPK_SIZE, HBM_BSS) { speaker_ctor(GM_PASS); }
GM_HLE_INT (fn_80173D90, ctx->r[1] - 0x800, 0x800, A(0), REMOTESPK_SIZE, HBM_BSS) { speaker_dtor(GM_PASS); }
GM_HLE_INT (fn_80173E40, ctx->r[1] - 0x800, 0x800, A(0), REMOTESPK_SIZE, HBM_BSS) { speaker_start(GM_PASS); }
GM_HLE_INT (fn_80173F20, ctx->r[1] - 0x800, 0x800, A(0), REMOTESPK_SIZE, HBM_BSS) { speaker_stop(GM_PASS); }
GM_HLE_INT (fn_80173F80, ctx->r[1] - 0x800, 0x800, HBM_BSS) { speaker_on_alarm(GM_PASS); }
GM_HLE_INT (fn_80173FB0, ctx->r[1] - 0x800, 0x800, HBM_BSS) { speaker_on_cb(GM_PASS); }
GM_HLE_INT (fn_80174090, ctx->r[1] - 0x800, 0x800, HBM_BSS) { speaker_play_alarm(GM_PASS); }
GM_HLE_INT (fn_801740C0, ctx->r[1] - 0x800, 0x800, HBM_BSS) { speaker_play_cb(GM_PASS); }
GM_HLE_INT (fn_801741B0, ctx->r[1] - 0x800, 0x800, A(0), REMOTESPK_SIZE, HBM_BSS) { speaker_connect(GM_PASS); }
GM_HLE_INT (fn_80174240, ctx->r[1] - 0x800, 0x800, A(0), REMOTESPK_SIZE, HBM_BSS) { speaker_play(GM_PASS); }
GM_HLE_INT (fn_801742E0, GM_NO_RANGE) { speaker_is_playing(GM_PASS); }
GM_HLE_INT (fn_80174300, GM_NO_RANGE) { speaker_is_playing_id(GM_PASS); }
GM_HLE_INT (fn_80174330, GM_NO_RANGE) { speaker_is_play_ready(GM_PASS); }
GM_HLE_INT (fn_80174350, ctx->r[1] - 0x800, 0x800, HBM_BSS) { sound_get_sequencer(GM_PASS); }
GM_HLE_INT (fn_801744F0, ctx->r[1] - 0x800, 0x800, HBM_BSS) { sound_ai_callback(GM_PASS); }
GM_HLE_INT (fn_80174560, ctx->r[1] - 0x800, 0x800, HBM_BSS) { sound_thread(GM_PASS); }
GM_HLE_INT (fn_801747A0, ctx->r[1] - 0x800, 0x800, HBM_BSS) { sound_play(GM_PASS); }
GM_HLE_INT (fn_801748E0, ctx->r[1] - 0x800, 0x800, HBM_BSS) { sound_create(GM_PASS); }
GM_HLE_INT (fn_80174AE0, GM_NO_RANGE) { sound_update(GM_PASS); }
GM_HLE_INT (fn_80174AF0, ctx->r[1] - 0x800, 0x800, HBM_BSS) { sound_stop_all(GM_PASS); }
GM_HLE_INT (fn_80174CC0, ctx->r[1] - 0x800, 0x800, HBM_BSS) { sound_set_volume(GM_PASS); }
GM_HLE_INT (fn_80174DE0, ctx->r[1] - 0x800, 0x800, HBM_BSS) { sound_tail(GM_PASS); }
GM_HLE_INT (fn_80174DF0, ctx->r[1] - 0x800, 0x800, HBM_BSS) { hbm_mem_alloc(GM_PASS); }
GM_HLE_INT (fn_80174E00, ctx->r[1] - 0x800, 0x800, HBM_BSS) { hbm_mem_free(GM_PASS); }
GM_HLE_INT (fn_80174E10, ctx->r[1] - 0x800, 0x800, HBM_ALLOCATOR_PTR, 4, HBM_BSS) { hbm_create(GM_PASS); }
GM_HLE_INT (fn_80174F30, ctx->r[1] - 0x800, 0x800, HBM_BSS) { hbm_init(GM_PASS); }
GM_HLE_INT (fn_80174F60, ctx->r[1] - 0x800, 0x800, HBM_BSS) { hbm_calc(GM_PASS); }
GM_HLE_INT (fn_80174FA0, ctx->r[1] - 0x800, 0x800, HBM_BSS) { hbm_draw(GM_PASS); }
GM_HLE_INT (fn_80174FD0, ctx->r[1] - 0x800, 0x800, HBM_BSS) { hbm_set_adjust_flag(GM_PASS); }
GM_HLE_INT (fn_80175010, ctx->r[1] - 0x800, 0x800, HBM_BSS) { hbm_start_black_out(GM_PASS); }
GM_HLE_INT (fn_80175040, ctx->r[1] - 0x800, 0x800, HBM_BSS) { hbm_set_black_out_color(GM_PASS); }
GM_HLE_INT (fn_801750A0, ctx->r[1] - 0x800, 0x800, HBM_BSS) { hbm_set_1560(GM_PASS); }
GM_HLE_INT (fn_801750E0, ctx->r[1] - 0x800, 0x800, HBM_BSS) { hbm_create_sound(GM_PASS); }
GM_HLE_INT (fn_80175140, ctx->r[1] - 0x800, 0x800, HBM_BSS) { hbm_update_sound(GM_PASS); }
GM_HLE_INT (fn_80175170, ctx->r[1] - 0x800, 0x800, HBM_BSS) { hbm_reset_gx(GM_PASS); }
GM_HLE_INT (fn_80175330, ctx->r[1] - 0x800, 0x800, A(0), HOMEBUTTON_SIZE, HBM_BSS) { hb_ctor(GM_PASS); }
GM_HLE_INT (fn_80175440, ctx->r[1] - 0x800, 0x800, HBM_BSS) { arc_accessor_dtor(GM_PASS); }
GM_HLE_INT (fn_801754B0, ctx->r[1] - 0x800, 0x800, HBM_BSS) { hb_create_instance(GM_PASS); }
GM_HLE_INT (OSGetCurrentContext, GM_NO_RANGE) { hb_get_instance(GM_PASS); }
GM_HLE_INT (fn_80175510, ctx->r[1] - 0x800, 0x800, A(0), HOMEBUTTON_SIZE, HBM_BSS) { hb_create(GM_PASS); }
GM_HLE_INT (fn_80175D70, ctx->r[1] - 0x800, 0x800, A(0), HOMEBUTTON_SIZE, HBM_BSS) { hb_set_config(GM_PASS); }
GM_HLE_INT (fn_80175EE0, A(0), HOMEBUTTON_SIZE) { hb_set_text(GM_PASS); }
GM_HLE_INT (fn_80175F70, ctx->r[1] - 0x800, 0x800, A(0), HOMEBUTTON_SIZE, HBM_BSS) { hb_init(GM_PASS); }
GM_HLE_INT (fn_80176410, ctx->r[1] - 0x800, 0x800, A(0), HOMEBUTTON_SIZE, HBM_BSS) { hb_init_volume(GM_PASS); }
GM_HLE_INT (fn_80176610, ctx->r[1] - 0x800, 0x800, A(0), HOMEBUTTON_SIZE, HBM_BSS) { hb_init_sound(GM_PASS); }
GM_HLE_INT (fn_80176740, ctx->r[1] - 0x800, 0x800, A(0), HOMEBUTTON_SIZE, HBM_BSS) { hb_init_battery(GM_PASS); }
GM_HLE_INT (fn_801769B0, ctx->r[1] - 0x800, 0x800, A(0), HOMEBUTTON_SIZE, HBM_BSS) { hb_calc(GM_PASS); }
GM_HLE_INT (fn_801786B0, ctx->r[1] - 0x800, 0x800, A(0), HOMEBUTTON_SIZE, HBM_BSS) { hb_set_battery(GM_PASS); }
GM_HLE_INT (fn_801788C0, ctx->r[1] - 0x800, 0x800, HBM_BSS) { hb_draw(GM_PASS); }
GM_HLE_INT (fn_80178A20, ctx->r[1] - 0x800, 0x800, HBM_BSS) { hb_connect_sound_alarm(GM_PASS); }
GM_HLE_INT (fn_80178B10, ctx->r[1] - 0x800, 0x800, HBM_BSS) { hb_stop_motor_alarm(GM_PASS); }
GM_HLE_INT (fn_80178B40, ctx->r[1] - 0x800, 0x800, HBM_BSS) { hb_simple_sync_alarm(GM_PASS); }
GM_HLE_INT (fn_80178C10, ctx->r[1] - 0x800, 0x800, HBM_BSS) { hb_simple_sync_cb(GM_PASS); }
GM_HLE_INT (fn_80178C50, ctx->r[1] - 0x800, 0x800, A(0), HOMEBUTTON_SIZE, HBM_BSS) { hb_update_controllers(GM_PASS); }
GM_HLE_INT (fn_801795B0, ctx->r[1] - 0x800, 0x800, A(0), HOMEBUTTON_SIZE, HBM_BSS) { hb_update_trig(GM_PASS); }
GM_HLE_INT (fn_80179E60, ctx->r[1] - 0x800, 0x800, HBM_BSS) { hb_reset_gui(GM_PASS); }
GM_HLE_INT (fn_8017A120, ctx->r[1] - 0x800, 0x800, A(0), HOMEBUTTON_SIZE, HBM_BSS) { hb_start_point(GM_PASS); }
GM_HLE_INT (fn_8017AF70, ctx->r[1] - 0x800, 0x800, A(0), HOMEBUTTON_SIZE, HBM_BSS) { hb_start_left(GM_PASS); }
GM_HLE_INT (fn_8017BA40, ctx->r[1] - 0x800, 0x800, A(0), HOMEBUTTON_SIZE, HBM_BSS) { hb_start_trig(GM_PASS); }
GM_HLE_INT (fn_8017CCA0, ctx->r[1] - 0x800, 0x800, A(0), HOMEBUTTON_SIZE, HBM_BSS) { hb_reset_btn(GM_PASS); }
GM_HLE_INT (fn_8017CF10, ctx->r[1] - 0x800, 0x800, HBM_BSS) { hb_pane_number(GM_PASS); }
GM_HLE_INT (fn_8017CFC0, GM_NO_RANGE) { hb_get_select(GM_PASS); }
GM_HLE_INT (fn_8017CFE0, ctx->r[1] - 0x800, 0x800, A(0), HOMEBUTTON_SIZE) { hb_set_adjust(GM_PASS); }
GM_HLE_INT (fn_8017D110, ctx->r[1] - 0x800, 0x800, HBM_BSS) { hb_on_event(GM_PASS); }
GM_HLE_INT (fn_8017D1D0, ctx->r[1] - 0x800, 0x800, A(0), HOMEBUTTON_SIZE, HBM_BSS) { hb_start_black_out(GM_PASS); }
GM_HLE_INT (SetupVolume, A(0), HOMEBUTTON_SIZE) { hb_set_black_out_color(GM_PASS); }
GM_HLE_INT (fn_8017D3D0, A(0), HOMEBUTTON_SIZE) { hb_set_1560(GM_PASS); }
GM_HLE_INT (fn_8017D3E0, ctx->r[1] - 0x800, 0x800, HBM_BSS) { hb_update_sound(GM_PASS); }
GM_HLE_INT (fn_8017D430, GM_NO_RANGE) { lyt_step_curve(GM_PASS); }
GM_HLE_INT (GetHermiteCurveValue, ctx->r[1] - 0x800, 0x800) { lyt_hermite_curve(GM_PASS); }
GM_HLE_INT (fn_8017D6F0, GM_NO_RANGE) { lyt_anim_frame_size(GM_PASS); }
GM_HLE_INT (fn_8017D700, A(0), 32) { lyt_anim_basic_ctor(GM_PASS); }
GM_HLE_INT (fn_8017D740, ctx->r[1] - 0x800, 0x800, A(0), 32, HBM_BSS) { lyt_anim_basic_dtor(GM_PASS); }
GM_HLE_INT (fn_8017D7D0, ctx->r[1] - 0x800, 0x800, A(0), 32, HBM_BSS) { lyt_anim_set_resource(GM_PASS); }
GM_HLE_INT (fn_8017D920, ctx->r[1] - 0x800, 0x800, HBM_BSS) { lyt_anim_bind_pane(GM_PASS); }
GM_HLE_INT (fn_8017DA20, ctx->r[1] - 0x800, 0x800, HBM_BSS) { lyt_anim_bind_material(GM_PASS); }
GM_HLE_INT (fn_8017DAE0, ctx->r[1] - 0x800, 0x800, HBM_BSS) { lyt_anim_animate_pane(GM_PASS); }
GM_HLE_INT (fn_8017DCC0, ctx->r[1] - 0x800, 0x800, HBM_BSS) { lyt_anim_animate_material(GM_PASS); }
GM_HLE_INT (fn_8017DFA0, GM_NO_RANGE) { lyt_find_anim_link(GM_PASS); }
GM_HLE_INT (fn_8017DFE0, ctx->r[1] - 0x800, 0x800, HBM_BSS) { lyt_find_resource(GM_PASS); }
GM_HLE_INT (fn_8017E0C0, ctx->r[1] - 0x800, 0x800, HBM_BSS) { lyt_get_resource_sub(GM_PASS); }
GM_HLE_INT (fn_8017E210, ctx->r[1] - 0x800, 0x800, A(0), 176, HBM_BSS) { lyt_arc_ctor(GM_PASS); }
GM_HLE_INT (fn_8017E270, ctx->r[1] - 0x800, 0x800, A(0), 176, HBM_BSS) { lyt_arc_attach(GM_PASS); }
GM_HLE_INT (fn_8017E2F0, ctx->r[1] - 0x800, 0x800, HBM_BSS) { lyt_arc_get_resource(GM_PASS); }
GM_HLE_INT (fn_8017E310, ctx->r[1] - 0x800, 0x800, HBM_BSS) { lyt_arc_get_font(GM_PASS); }
GM_HLE_INT (fn_8017E380, ctx->r[1] - 0x800, 0x800, A(0), 256, HBM_BSS) { lyt_bounding_ctor(GM_PASS); }
GM_HLE_INT (fn_8017E3C0, ctx->r[1] - 0x800, 0x800, HBM_BSS) { lyt_bounding_dtor(GM_PASS); }
GM_HLE_INT (fn_8017E420, ctx->r[1] - 0x800, 0x800, HBM_BSS) { lyt_bounding_draw(GM_PASS); }
GM_HLE_INT (fn_8017E490, ctx->r[1] - 0x800, 0x800, HBM_BSS) { lyt_dtor_e490(GM_PASS); }
GM_HLE_INT (fn_8017E4D0, GM_NO_RANGE) { lyt_bounding_rtti(GM_PASS); }
GM_HLE_INT (fn_8017E4E0, HBM_BOUNDING_RTTI, 4) { lyt_bounding_sinit(GM_PASS); }
GM_HLE_INT (fn_8017E500, ctx->r[1] - 0x800, 0x800, HBM_BSS) { lyt_equals_pane_name(GM_PASS); }
GM_HLE_INT (fn_8017E530, ctx->r[1] - 0x800, 0x800, HBM_BSS) { lyt_equals_material_name(GM_PASS); }
GM_HLE_INT (fn_8017E560, GM_NO_RANGE) { lyt_test_file_header(GM_PASS); }
GM_HLE_INT (fn_8017E590, GM_NO_RANGE) { lyt_test_file_header_kind(GM_PASS); }
GM_HLE_INT (fn_8017E5D0, A(0), 8) { lyt_texcoord_ctor(GM_PASS); }
GM_HLE_INT (fn_8017E5F0, ctx->r[1] - 0x800, 0x800, A(0), 8, HBM_BSS) { lyt_texcoord_free(GM_PASS); }
GM_HLE_INT (fn_8017E640, ctx->r[1] - 0x800, 0x800, A(0), 8, HBM_BSS) { lyt_texcoord_reserve(GM_PASS); }
GM_HLE_INT (fn_8017E6D0, A(0), 8) { lyt_texcoord_set_size(GM_PASS); }
GM_HLE_INT (fn_8017E7D0, A(0), 8) { lyt_texcoord_copy(GM_PASS); }
GM_HLE_INT (fn_8017E870, GM_NO_RANGE) { lyt_is_modulate_vertex_color(GM_PASS); }
GM_HLE_INT (fn_8017E8E0, A(0), 4) { lyt_multiple_alpha(GM_PASS); }
GM_HLE_INT (fn_8017E920, ctx->r[1] - 0x800, 0x800, HBM_BSS) { lyt_set_vertex_format(GM_PASS); }
GM_HLE_INT (fn_8017EA10, ctx->r[1] - 0x800, 0x800, HBM_BSS) { lyt_draw_quad_sub(GM_PASS); }
GM_HLE_INT (fn_8017EF70, ctx->r[1] - 0x800, 0x800, HBM_BSS) { lyt_draw_quad(GM_PASS); }
GM_HLE_INT (fn_8017F0B0, ctx->r[1] - 0x800, 0x800, HBM_BSS) { lyt_draw_line(GM_PASS); }
GM_HLE_INT (fn_8017F250, ctx->r[1] - 0x800, 0x800, A(0), 32, HBM_BSS) { lyt_init_tex_obj(GM_PASS); }
GM_HLE_INT (fn_8017F390, ctx->r[1] - 0x800, 0x800, A(0), 84, HBM_BSS) { lyt_draw_info_ctor(GM_PASS); }
GM_HLE_INT (__dt__Q36nw4hbm3lyt8DrawInfoFv, ctx->r[1] - 0x800, 0x800, HBM_BSS) { lyt_draw_info_dtor(GM_PASS); }
GM_HLE_INT (fn_8017F450, ctx->r[1] - 0x800, 0x800, A(0), 44, HBM_BSS) { lyt_group_ctor(GM_PASS); }
GM_HLE_INT (fn_8017F560, ctx->r[1] - 0x800, 0x800, A(0), 44, HBM_BSS) { lyt_group_dtor(GM_PASS); }
GM_HLE_INT (fn_8017F610, ctx->r[1] - 0x800, 0x800, A(0), 12, HBM_BSS) { lyt_group_container_dtor(GM_PASS); }
GM_HLE_INT (fn_8017F6E0, ctx->r[1] - 0x800, 0x800, A(0), 12, HBM_BSS) { lyt_group_append(GM_PASS); }
GM_HLE_INT (fn_8017F720, ctx->r[1] - 0x800, 0x800, HBM_BSS) { lyt_group_find(GM_PASS); }
GM_HLE_INT (fn_8017F7A0, ctx->r[1] - 0x800, 0x800, HBM_BSS) { lyt_set_tag_processor(GM_PASS); }
GM_HLE_INT (fn_8017F940, A(0), 36) { lyt_layout_ctor(GM_PASS); }
GM_HLE_INT (fn_8017F980, ctx->r[1] - 0x800, 0x800, A(0), 36, HBM_BSS) { lyt_layout_dtor(GM_PASS); }
GM_HLE_INT (fn_8017FAB0, ctx->r[1] - 0x800, 0x800, A(0), 36, HBM_BSS) { lyt_layout_build(GM_PASS); }
GM_HLE_INT (fn_8017FDC0, ctx->r[1] - 0x800, 0x800, A(0), 36, HBM_BSS) { lyt_layout_create_anim(GM_PASS); }
GM_HLE_INT (fn_8017FF10, ctx->r[1] - 0x800, 0x800, HBM_BSS) { lyt_layout_bind_anim(GM_PASS); }
GM_HLE_INT (fn_8017FF40, ctx->r[1] - 0x800, 0x800, HBM_BSS) { lyt_layout_unbind_anim(GM_PASS); }
GM_HLE_INT (fn_8017FF70, ctx->r[1] - 0x800, 0x800, HBM_BSS) { lyt_layout_unbind_all(GM_PASS); }
GM_HLE_INT (fn_8017FF90, ctx->r[1] - 0x800, 0x800, HBM_BSS) { lyt_layout_set_anim_enable(GM_PASS); }
GM_HLE_INT (fn_8017FFC0, ctx->r[1] - 0x800, 0x800, HBM_BSS) { lyt_layout_calc_mtx(GM_PASS); }
GM_HLE_INT (fn_8017FFE0, ctx->r[1] - 0x800, 0x800, HBM_BSS) { lyt_layout_draw(GM_PASS); }
GM_HLE_INT (fn_80180000, ctx->r[1] - 0x800, 0x800, HBM_BSS) { lyt_layout_animate(GM_PASS); }
