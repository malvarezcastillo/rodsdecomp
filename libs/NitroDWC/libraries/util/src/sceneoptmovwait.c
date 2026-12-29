#include <util_private.h>

static u8 sResult;

static BOOL func_ov062_02187464(void);
static void func_ov062_021874d0(void);
static void func_ov062_02187550(void);
static void func_ov062_02187584(void);
static void func_ov062_021875b0(void);
static void func_ov062_021875d4(void);
static void func_ov062_021875e8(void);
static void func_ov062_02187620(void);
static void func_ov062_02187624(void);
static void func_ov062_02187650(void);
static void func_ov062_02187688(void);
static void func_ov062_02187708(void);
static void func_ov062_02187800(int event);

static BOOL func_ov062_02187464(void) {
    return PAD_DetectFold() != 0;
}

void func_ov062_02187484(void) {
    func_ov062_021840c0(func_ov062_02187800);
    sResult = 0;
    func_ov062_021874d0();
    func_ov062_0217ff88(28);
    func_ov062_0217f4f4(0);
    func_ov062_02193240(11);
    func_ov062_02183e88(func_ov062_02187550);
}

static void func_ov062_021874d0(void) {
    func_ov062_0217fec0("char/yb5Multi.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void func_ov062_02187550(void) {
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02199530(0, UTIL_SCENE_PLANES);
    func_ov062_02183e88(func_ov062_02187584);
}

static void func_ov062_02187584(void) {
    if (func_ov062_02198a1c(0)) {
        return;
    }
    func_ov062_0217ff50(1);
    func_ov062_02183e88(func_ov062_021875b0);
}

static void func_ov062_021875b0(void) {
    if (func_ov062_0217f7f4() == -2) {
        return;
    }
    func_ov062_02183e88(func_ov062_021875d4);
}

static void func_ov062_021875d4(void) {
    func_ov062_021875e8();
    func_ov062_02187620();
    func_ov062_02187624();
}

static void func_ov062_021875e8(void) {
    if (func_ov062_02199d1c(PAD_BUTTON_B)) {
        func_ov062_0217f808(0);
    } else if (func_ov062_02187464()) {
        func_ov062_0217f808(0);
    }
}

static void func_ov062_02187620(void) {}

static void func_ov062_02187624(void) {
    if (func_ov062_0217f7f4() != 0) {
        return;
    }
    func_ov062_021932a8();
    func_ov062_02193240(7);
    func_ov062_02183e88(func_ov062_02187650);
}

static void func_ov062_02187650(void) {
    if (!sResult) {
        func_ov062_021841ac();
    }
    func_ov062_0217f880();
    func_ov062_02198c40(8);
    func_ov062_02183e88(func_ov062_02187688);
}

static void func_ov062_02187688(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (!sResult && !func_ov062_02184208()) {
        return;
    }
    func_ov062_0217f7c4();
    if (!sResult) {
        func_ov062_02198a40(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    }
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02183e88(func_ov062_02187708);
}

static void func_ov062_02187708(void) {
    if (func_ov062_02198a1c(0)) {
        return;
    }
    if (!sResult && func_ov062_02198a1c(1)) {
        return;
    }
    if (!func_ov062_0217f83c()) {
        return;
    }
    if (!sResult && !func_ov062_02184208()) {
        return;
    }
    func_ov062_0217f5c4();
    func_ov062_0219918c(0);
    if (!sResult) {
        func_ov062_0217fe28();
        func_ov062_02199584(1, GX_PLANEMASK_BG0);
    }
    func_ov062_02199584(0, UTIL_SCENE_PLANES);
    if (!sResult) {
        func_ov062_02183e98(0, 1);
        func_ov062_02183e88(func_ov062_02185a24);
    } else if (sResult == 2) {
        func_ov062_02183e98(0, 1);
        func_ov062_02183e88(func_ov062_02186d24);
    } else {
        func_ov062_02183e98(0, 1);
        func_ov062_02183e88(func_ov062_0218708c);
    }
}

static void func_ov062_02187800(int event) {
    func_ov062_021932a8();
    if (event == 0) {
        sResult = 1;
        func_ov062_02193240(16);
    } else {
        sResult = 2;
        func_ov062_02193240(18);
    }
    func_ov062_02184224(NULL);
    func_ov062_02183e88(func_ov062_02187650);
}
