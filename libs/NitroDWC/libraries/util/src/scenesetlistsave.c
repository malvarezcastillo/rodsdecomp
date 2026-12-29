#include <util_private.h>

static void func_ov062_0218d8e8(void);
static void func_ov062_0218d97c(void);
static void func_ov062_0218d9d0(void);
static void func_ov062_0218da20(void);
static void func_ov062_0218da48(void);
static void func_ov062_0218da4c(void);
static void func_ov062_0218da50(void);
static void func_ov062_0218da8c(void);

void func_ov062_0218d8c8(void) {
    func_ov062_0218d8e8();
    func_ov062_021803dc();
    func_ov062_02192b3c();
    func_ov062_02183e88(func_ov062_0218d97c);
}

static void func_ov062_0218d8e8(void) {
    func_ov062_0217fec0("char/jbBgStep3.ncg.l", GX_LoadBG2Char);
    func_ov062_0217fec0("char/ybBgStep3.ncl.l", GX_LoadBGPltt);
    func_ov062_0217fec0("char/xb4None.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void func_ov062_0218d97c(void) {
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 1, GX_PLANEMASK_BG0, 8);
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ), 8);
    func_ov062_02199530(1, GX_PLANEMASK_BG0);
    func_ov062_02199530(0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ));
    func_ov062_02183e88(func_ov062_0218d9d0);
}

static void func_ov062_0218d9d0(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (func_ov062_02198a1c(0)) {
        return;
    }
    func_ov062_021944f4(68, 5, TRUE, -1, 0);
    func_ov062_02183e88(func_ov062_0218da20);
}

static void func_ov062_0218da20(void) {
    func_ov062_0218da48();
    func_ov062_0218da4c();
    if (func_ov062_02194878()) {
        return;
    }
    func_ov062_02183e88(func_ov062_0218da50);
}

static void func_ov062_0218da48(void) {}

static void func_ov062_0218da4c(void) {}

static void func_ov062_0218da50(void) {
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ), 8);
    func_ov062_02183e88(func_ov062_0218da8c);
}

static void func_ov062_0218da8c(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (func_ov062_02198a1c(0)) {
        return;
    }
    func_ov062_0217fe28();
    func_ov062_02199584(1, GX_PLANEMASK_BG0);
    func_ov062_02199584(0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ));
    func_ov062_02183e98(2, 1);
    func_ov062_02183e88(func_ov062_0218eed0);
}
