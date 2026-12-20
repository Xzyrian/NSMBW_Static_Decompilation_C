/* gm_sdk_sc.c - the Wii SDK's SC (system configuration) getters (track B, register-exact).
 *
 * Each getter reads one item of the loaded SYSCONF through a finder (r3 = a buffer in its
 * frame at sp + 8, r4 = the item id), falls back to a default when the item is missing and
 * clamps the value it read. The finders themselves and the conf loading stay translated.
 */
#include "gm_i2.h"

#define CALL(ra, fn) GM_CALLV((ra), (fn), 0)

#define SC_FIND_U8         0x801DC8B0u     /* SCFindU8Item(dst, id): 1 when found */
#define SC_FIND_S8         0x801DC990u
#define SC_FIND_U32        0x801DCA70u
#define SC_FIND_BYTES      0x801DC6A0u     /* SCFindByteArrayItem(dst, size, id) */
#define SC_REPLACE_BYTES   0x801DC780u
#define SC_PRODUCT_AREA    0x801DD860u
#define SC_SETTING_FIND    0x801DD6F0u

/* find a u8 item into sp + 8: on a miss store missing; else values other than 1 become 0
   (or, with max set, values above max become missing) */
static void sc_u8(GM_CTX, gptr f, uint32_t id, uint32_t ra, uint32_t missing, int max) {
    R(4) = id; R(3) = f + 8;
    CALL(ra, SC_FIND_U8);
    if (CMPS(R(3), 0) == 0) { R(0) = missing; gm_set_u8(f + 8, (uint8_t)R(0)); }
    else if (max < 0) {
        R(0) = gm_u8(f + 8);
        if (CMPU(R(0), 1) != 0) { R(0) = 0; gm_set_u8(f + 8, 0); }
    } else {
        R(0) = gm_u8(f + 8);
        if (CMPU(R(0), (uint32_t)max) > 0) { R(0) = missing; gm_set_u8(f + 8, (uint8_t)R(0)); }
    }
    R(3) = gm_u8(f + 8);
}

/* 0x801DD230 SCGetDisplayOffsetH: -32 .. 32, even */
static void sc_SCGetDisplayOffsetH(GM_CTX) {
    I2_FN(0x801DD230u);
    const gptr f = gm_frame_sp;
    R(4) = 5; R(3) = f + 8;
    CALL(0x801DD248u, SC_FIND_S8);
    if (CMPS(R(3), 0) == 0) { R(0) = 0; gm_set_u8(f + 8, 0); }
    else {
        R(0) = (uint32_t)(int32_t)(int8_t)gm_u8(f + 8);
        if (CMPS(R(0), -32) < 0) { R(0) = (uint32_t)-32; gm_set_u8(f + 8, (uint8_t)R(0)); }
        else if (CMPS(R(0), 32) > 0) { R(0) = 32; gm_set_u8(f + 8, 32); }
    }
    R(0) = gm_u8(f + 8) & 0xFFFFFFFEu;
    R(3) = (uint32_t)(int32_t)(int8_t)R(0);
}
/* 0x801DD2B0 SCGetWpadSpeakerVolume (item 6; 0 / 1) */
static void sc_801DD2B0(GM_CTX) { I2_FN(0x801DD2B0u); sc_u8(GM_PASS, gm_frame_sp, 6, 0x801DD2C8u, 0, -1); }
/* 0x801DD320 SCGetLanguage (item 11; missing: 0 in Japan, else 1 (English); above 9: 1) */
static void sc_SCGetLanguage(GM_CTX) {
    I2_FN(0x801DD320u);
    const gptr f = gm_frame_sp;
    R(4) = 11; R(3) = f + 8;
    CALL(0x801DD338u, SC_FIND_U8);
    if (CMPS(R(3), 0) == 0) {
        CALL(0x801DD344u, SC_PRODUCT_AREA);
        R(0) = (uint32_t)(int32_t)(int8_t)R(3); CR0(ctx, R(0));
        R(0) = R(0) == 0 ? 0 : 1;
        gm_set_u8(f + 8, (uint8_t)R(0));
    } else {
        R(0) = gm_u8(f + 8);
        if (CMPU(R(0), 9) > 0) { R(0) = 1; gm_set_u8(f + 8, 1); }
    }
    R(3) = gm_u8(f + 8);
}
static void sc_801DD390(GM_CTX) { I2_FN(0x801DD390u); sc_u8(GM_PASS, gm_frame_sp, 14, 0x801DD3A8u, 0, -1); }
/* (item 15: missing reads 1) */
static void sc_801DD3F0(GM_CTX) { I2_FN(0x801DD3F0u); sc_u8(GM_PASS, gm_frame_sp, 15, 0x801DD408u, 1, -1); }
/* (item 17: 0 .. 2, missing or above reads 1) */
static void sc_801DD450(GM_CTX) { I2_FN(0x801DD450u); sc_u8(GM_PASS, gm_frame_sp, 17, 0x801DD468u, 1, 2); }
/* 0x801DD4B0 (u32 item 0; missing reads 0x0B49D800) */
static void sc_801DD4B0(GM_CTX) {
    I2_FN(0x801DD4B0u);
    const gptr f = gm_frame_sp;
    R(4) = 0; R(3) = f + 8;
    CALL(0x801DD4C8u, SC_FIND_U32);
    if (CMPS(R(3), 0) == 0) { R(3) = 0x0B4A0000u; R(0) = R(3) - 10240; gm_set_u32(f + 8, R(0)); }
    R(3) = gm_u32(f + 8);
}
/* 0x801DD500 (replace the 1121-byte item 28) */
static void sc_801DD500(GM_CTX) { R(4) = 1121; R(5) = 28; GM_TAIL(SC_REPLACE_BYTES, 0); }
/* 0x801DD530 SCGetBtDpdSensibility (u32 item 30: 1 .. 5, missing reads 2) */
static void sc_SCGetBtDpdSensibility(GM_CTX) {
    I2_FN(0x801DD530u);
    const gptr f = gm_frame_sp;
    R(4) = 30; R(3) = f + 8;
    CALL(0x801DD548u, SC_FIND_U32);
    if (CMPS(R(3), 0) == 0) { R(0) = 2; gm_set_u32(f + 8, 2); }
    else {
        R(0) = gm_u32(f + 8);
        if (CMPU(R(0), 1) < 0) { R(0) = 1; gm_set_u32(f + 8, 1); }
        else if (CMPU(R(0), 5) > 0) { R(0) = 5; gm_set_u32(f + 8, 5); }
    }
    R(3) = gm_u32(f + 8);
}
static void sc_801DD5A0(GM_CTX) { I2_FN(0x801DD5A0u); sc_u8(GM_PASS, gm_frame_sp, 32, 0x801DD5B8u, 1, -1); }
static void sc_801DD610(GM_CTX) { I2_FN(0x801DD610u); sc_u8(GM_PASS, gm_frame_sp, 33, 0x801DD628u, 0, -1); }
/* (item 31: missing reads 89, above 127 reads 127) */
static void sc_801DD670(GM_CTX) {
    I2_FN(0x801DD670u);
    const gptr f = gm_frame_sp;
    R(4) = 31; R(3) = f + 8;
    CALL(0x801DD688u, SC_FIND_U8);
    if (CMPS(R(3), 0) == 0) { R(0) = 89; gm_set_u8(f + 8, 89); }
    else {
        R(0) = gm_u8(f + 8);
        if (CMPU(R(0), 127) > 0) { R(0) = 127; gm_set_u8(f + 8, 127); }
    }
    R(3) = gm_u8(f + 8);
}
/* 0x801DD6E0 (find the 22-byte item 12) */
static void sc_801DD6E0(GM_CTX) { R(4) = 22; R(5) = 12; GM_TAIL(SC_FIND_BYTES, 0); }

#define NONE 0, 0
GM_HLE_INT (SCGetDisplayOffsetH, NONE)                  { sc_SCGetDisplayOffsetH(GM_PASS); }
GM_HLE_INT (SCGetWpadSpeakerVolume, NONE)               { sc_801DD2B0(GM_PASS); }
GM_HLE_INT (SCGetLanguage, NONE)                        { sc_SCGetLanguage(GM_PASS); }
GM_HLE_INT (fn_801DD390, NONE)                          { sc_801DD390(GM_PASS); }
GM_HLE_INT (fn_801DD3F0, NONE)                          { sc_801DD3F0(GM_PASS); }
GM_HLE_INT (fn_801DD450, NONE)                          { sc_801DD450(GM_PASS); }
GM_HLE_INT (fn_801DD4B0, NONE)                          { sc_801DD4B0(GM_PASS); }
GM_HLE_INT (fn_801DD500, NONE)                          { sc_801DD500(GM_PASS); }
GM_HLE_INT (SCGetBtDpdSensibility, NONE)                { sc_SCGetBtDpdSensibility(GM_PASS); }
GM_HLE_INT (fn_801DD5A0, NONE)                          { sc_801DD5A0(GM_PASS); }
GM_HLE_INT (fn_801DD610, NONE)                          { sc_801DD610(GM_PASS); }
GM_HLE_INT (fn_801DD670, NONE)                          { sc_801DD670(GM_PASS); }
GM_HLE_INT (fn_801DD6E0, NONE)                          { sc_801DD6E0(GM_PASS); }
