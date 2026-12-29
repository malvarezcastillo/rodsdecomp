#include <util_private.h>

static u8 sTimer;

static void func_ov062_02190d1c(void);
static void func_ov062_02190d9c(void);
static void func_ov062_02190dd0(void);
static void func_ov062_02190df4(void);
static void func_ov062_02190e04(void);
static void func_ov062_02190e08(void);
static void func_ov062_02190e44(void);
static void func_ov062_02190eb4(void);

void func_ov062_02190cdc(void) {
    sTimer = 0;
    func_ov062_02190d1c();
    func_ov062_02180380(8);
    func_ov062_0217ff88(41);
    func_ov062_02193240(16);
    func_ov062_02183e88(func_ov062_02190d9c);
}

static void func_ov062_02190d1c(void) {
    func_ov062_0217fec0("char/xb4Multi.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void func_ov062_02190d9c(void) {
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02199530(0, UTIL_SCENE_PLANES);
    func_ov062_02183e88(func_ov062_02190dd0);
}

static void func_ov062_02190dd0(void) {
    if (func_ov062_02198a1c(0)) {
        return;
    }
    func_ov062_02183e88(func_ov062_02190df4);
}

static void func_ov062_02190df4(void) {
    func_ov062_02190eb4();
    func_ov062_02190e04();
}

static void func_ov062_02190e04(void) {}

static void func_ov062_02190e08(void) {
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02183e88(func_ov062_02190e44);
}

static void func_ov062_02190e44(void) {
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
    func_ov062_02183ed4(0, 2);
    func_ov062_02183e88(func_ov062_02190a88);
}

static void func_ov062_02190eb4(void) {
    if (++sTimer < 120) {
        return;
    }
    func_ov062_02183e88(func_ov062_02190e08);
}
