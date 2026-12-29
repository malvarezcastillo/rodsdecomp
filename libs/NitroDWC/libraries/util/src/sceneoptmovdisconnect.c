#include <util_private.h>

static u8 sTimer;

static void func_ov062_02186b6c(void);
static void func_ov062_02186bd8(void);
static void func_ov062_02186c0c(void);
static void func_ov062_02186c3c(void);
static void func_ov062_02186c4c(void);
static void func_ov062_02186c50(void);
static void func_ov062_02186c8c(void);
static void func_ov062_02186cf0(void);

void func_ov062_02186b3c(void) {
    sTimer = 0;
    func_ov062_02186b6c();
    func_ov062_0217ff88(33);
    func_ov062_02183e88(func_ov062_02186bd8);
}

static void func_ov062_02186b6c(void) {
    func_ov062_0217fec0("char/yb5Multi.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void func_ov062_02186bd8(void) {
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02199530(0, UTIL_SCENE_PLANES);
    func_ov062_02183e88(func_ov062_02186c0c);
}

static void func_ov062_02186c0c(void) {
    if (func_ov062_02198a1c(0)) {
        return;
    }
    if (!func_ov062_02184208()) {
        return;
    }
    func_ov062_02183e88(func_ov062_02186c3c);
}

static void func_ov062_02186c3c(void) {
    func_ov062_02186cf0();
    func_ov062_02186c4c();
}

static void func_ov062_02186c4c(void) {}

static void func_ov062_02186c50(void) {
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02183e88(func_ov062_02186c8c);
}

static void func_ov062_02186c8c(void) {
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
    func_ov062_02183e98(0, 1);
    func_ov062_02183e88(func_ov062_02185a24);
}

static void func_ov062_02186cf0(void) {
    if (++sTimer < 120) {
        return;
    }
    func_ov062_02183e88(func_ov062_02186c50);
}
