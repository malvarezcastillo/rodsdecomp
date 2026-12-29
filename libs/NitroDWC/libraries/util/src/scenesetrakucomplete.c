#include <util_private.h>

static u8 sTimer;

static void func_ov062_0218e38c(void);
static void func_ov062_0218e40c(void);
static void func_ov062_0218e440(void);
static void func_ov062_0218e464(void);
static void func_ov062_0218e474(void);
static void func_ov062_0218e478(void);
static void func_ov062_0218e4b4(void);
static void func_ov062_0218e524(void);

void func_ov062_0218e350(void) {
    sTimer = 0;
    func_ov062_0218e38c();
    func_ov062_021803dc();
    func_ov062_0217ff88(38);
    func_ov062_02193240(16);
    func_ov062_02183e88(func_ov062_0218e40c);
}

static void func_ov062_0218e38c(void) {
    func_ov062_0217fec0("char/xb4Multi.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void func_ov062_0218e40c(void) {
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02199530(0, UTIL_SCENE_PLANES);
    func_ov062_02183e88(func_ov062_0218e440);
}

static void func_ov062_0218e440(void) {
    if (func_ov062_02198a1c(0)) {
        return;
    }
    func_ov062_02183e88(func_ov062_0218e464);
}

static void func_ov062_0218e464(void) {
    func_ov062_0218e524();
    func_ov062_0218e474();
}

static void func_ov062_0218e474(void) {}

static void func_ov062_0218e478(void) {
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02183e88(func_ov062_0218e4b4);
}

static void func_ov062_0218e4b4(void) {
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

static void func_ov062_0218e524(void) {
    if (++sTimer < 120) {
        return;
    }
    func_ov062_02183e88(func_ov062_0218e478);
}
