#include <util_private.h>

static u8 sTimer;

static void func_ov062_02187e54(void);
static void func_ov062_02187ec0(void);
static void func_ov062_02187ef4(void);
static void func_ov062_02187f18(void);
static void func_ov062_02187f28(void);
static void func_ov062_02187f2c(void);
static void func_ov062_02187f68(void);
static void func_ov062_02187fd8(void);

void func_ov062_02187e18(void) {
    sTimer = 0;
    func_ov062_02187e54();
    func_ov062_021803dc();
    func_ov062_0217ff88(35);
    func_ov062_02193240(16);
    func_ov062_02183e88(func_ov062_02187ec0);
}

static void func_ov062_02187e54(void) {
    func_ov062_0217fec0("char/xb4Multi.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void func_ov062_02187ec0(void) {
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02199530(0, UTIL_SCENE_PLANES);
    func_ov062_02183e88(func_ov062_02187ef4);
}

static void func_ov062_02187ef4(void) {
    if (func_ov062_02198a1c(0)) {
        return;
    }
    func_ov062_02183e88(func_ov062_02187f18);
}

static void func_ov062_02187f18(void) {
    func_ov062_02187fd8();
    func_ov062_02187f28();
}

static void func_ov062_02187f28(void) {}

static void func_ov062_02187f2c(void) {
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02183e88(func_ov062_02187f68);
}

static void func_ov062_02187f68(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (func_ov062_02198a1c(0)) {
        return;
    }
    func_ov062_0219918c(0);
    func_ov062_0217fe28();
    func_ov062_02199584(1, GX_PLANEMASK_BG0);
    func_ov062_02199584(0, UTIL_SCENE_PLANES);
    func_ov062_02183e98(0, 0);
    func_ov062_02183ed4(0, 1);
    func_ov062_02183e88(func_ov062_02190a88);
}

static void func_ov062_02187fd8(void) {
    if (++sTimer < 120) {
        return;
    }
    func_ov062_02183e88(func_ov062_02187f2c);
}
