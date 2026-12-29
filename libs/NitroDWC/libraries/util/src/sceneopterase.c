#include <util_private.h>

static u8 sErase;

static void func_ov062_02184fac(void);
static void func_ov062_0218502c(void);
static void func_ov062_02185080(void);
static void func_ov062_021850bc(void);
static void func_ov062_021850e4(void);
static void func_ov062_021850f8(void);
static void func_ov062_02185130(void);
static void func_ov062_02185134(void);
static void func_ov062_0218519c(void);
static void func_ov062_021851bc(void);
static void func_ov062_02185220(void);
static void func_ov062_021852d8(void);
static void func_ov062_02185328(void);

void func_ov062_02184f64(void) {
    sErase = FALSE;
    func_ov062_02184fac();
    func_ov062_02180380(18);
    func_ov062_0217fd54(59, -1, 0);
    func_ov062_0217ff88(23);
    func_ov062_02183e88(func_ov062_0218502c);
}

static void func_ov062_02184fac(void) {
    func_ov062_0217fec0("char/yb5Multi.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void func_ov062_0218502c(void) {
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 1, GX_PLANEMASK_BG0, 8);
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02199530(1, GX_PLANEMASK_BG0);
    func_ov062_02199530(0, UTIL_SCENE_PLANES);
    func_ov062_02183e88(func_ov062_02185080);
}

static void func_ov062_02185080(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (func_ov062_02198a1c(0)) {
        return;
    }
    func_ov062_0217ff50(3);
    func_ov062_02183e88(func_ov062_021850bc);
}

static void func_ov062_021850bc(void) {
    if (func_ov062_0217f7f4() == -2) {
        return;
    }
    func_ov062_0217f868();
    func_ov062_02183e88(func_ov062_021850e4);
}

static void func_ov062_021850e4(void) {
    func_ov062_021850f8();
    func_ov062_02185130();
    func_ov062_02185134();
}

static void func_ov062_021850f8(void) {
    if (func_ov062_02199d1c(PAD_BUTTON_A)) {
        func_ov062_0217f808(1);
    }
    if (func_ov062_02199d1c(PAD_BUTTON_B)) {
        func_ov062_0217f808(0);
    }
}

static void func_ov062_02185130(void) {}

static void func_ov062_02185134(void) {
    switch (func_ov062_0217f7f4()) {
        case 0:
            func_ov062_02193240(7);
            func_ov062_02183e88(func_ov062_0218519c);
            break;
        case 1:
            func_ov062_02193240(6);
            func_ov062_021944f4(24, 0, TRUE, -1, 0);
            func_ov062_0217f880();
            func_ov062_02183e88(func_ov062_021852d8);
            break;
    }
}

static void func_ov062_0218519c(void) {
    func_ov062_0217f880();
    func_ov062_02198c40(8);
    func_ov062_02183e88(func_ov062_021851bc);
}

static void func_ov062_021851bc(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    func_ov062_0217f7c4();
    if (!sErase) {
        func_ov062_02198a40(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    }
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02183e88(func_ov062_02185220);
}

static void func_ov062_02185220(void) {
    if (func_ov062_02198a1c(0)) {
        return;
    }
    if (!sErase && func_ov062_02198a1c(1)) {
        return;
    }
    if (!func_ov062_0217f83c()) {
        return;
    }
    func_ov062_0219918c(0);
    if (!sErase) {
        func_ov062_0217fe28();
        func_ov062_02199584(1, GX_PLANEMASK_BG0);
    }
    func_ov062_02199584(0, UTIL_SCENE_PLANES);
    if (!sErase) {
        func_ov062_02183e98(0, 1);
        func_ov062_02183e88(func_ov062_02185a24);
    } else {
        func_ov062_02183e98(0, 1);
        func_ov062_02183e88(func_ov062_02185348);
    }
}

static void func_ov062_021852d8(void) {
    switch (func_ov062_02194864()) {
        case 1:
            func_ov062_02193240(14);
            sErase = TRUE;
            break;
        case 0:
            func_ov062_02193240(7);
            break;
        default:
            return;
    }
    func_ov062_02194820();
    func_ov062_02183e88(func_ov062_02185328);
}

static void func_ov062_02185328(void) {
    if (func_ov062_02194878()) {
        return;
    }
    func_ov062_02183e88(func_ov062_0218519c);
}
