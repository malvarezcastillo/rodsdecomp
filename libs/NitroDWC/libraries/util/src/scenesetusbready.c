#include <util_private.h>

static u8 sConfirm;

static void func_ov062_02190f38(void);
static void func_ov062_02190fe0(void);
static void func_ov062_02191034(void);
static void func_ov062_02191070(void);
static void func_ov062_02191098(void);
static void func_ov062_021910ac(void);
static void func_ov062_021910e4(void);
static void func_ov062_021910e8(void);
static void func_ov062_02191138(void);
static void func_ov062_02191158(void);
static void func_ov062_021911bc(void);

void func_ov062_02190ee8(void) {
    sConfirm = FALSE;
    func_ov062_02190f38();
    func_ov062_02180380(8);
    func_ov062_0217fd54(56, -1, 0);
    func_ov062_0217ff00(1);
    func_ov062_0217ff88(39);
    func_ov062_02183e88(func_ov062_02190fe0);
}

static void func_ov062_02190f38(void) {
    func_ov062_0217fec0("char/jbBgStep2.ncg.l", GX_LoadBG2Char);
    func_ov062_0217fec0("char/ybBgStep2.ncl.l", GX_LoadBGPltt);
    func_ov062_0217fec0("char/xb3Multi.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void func_ov062_02190fe0(void) {
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 1, GX_PLANEMASK_BG0, 8);
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02199530(1, GX_PLANEMASK_BG0);
    func_ov062_02199530(0, UTIL_SCENE_PLANES);
    func_ov062_02183e88(func_ov062_02191034);
}

static void func_ov062_02191034(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (func_ov062_02198a1c(0)) {
        return;
    }
    func_ov062_0217ff50(6);
    func_ov062_02183e88(func_ov062_02191070);
}

static void func_ov062_02191070(void) {
    if (func_ov062_0217f7f4() == -2) {
        return;
    }
    func_ov062_0217f868();
    func_ov062_02183e88(func_ov062_02191098);
}

static void func_ov062_02191098(void) {
    func_ov062_021910ac();
    func_ov062_021910e4();
    func_ov062_021910e8();
}

static void func_ov062_021910ac(void) {
    if (func_ov062_02199d1c(PAD_BUTTON_A)) {
        func_ov062_0217f808(1);
    }
    if (func_ov062_02199d1c(PAD_BUTTON_B)) {
        func_ov062_0217f808(0);
    }
}

static void func_ov062_021910e4(void) {}

static void func_ov062_021910e8(void) {
    switch (func_ov062_0217f7f4()) {
        case 0:
            func_ov062_02193240(7);
            break;
        case 1:
            func_ov062_02193240(6);
            sConfirm = TRUE;
            break;
        default:
            return;
    }
    func_ov062_02183e88(func_ov062_02191138);
}

static void func_ov062_02191138(void) {
    func_ov062_0217f880();
    func_ov062_02198c40(8);
    func_ov062_02183e88(func_ov062_02191158);
}

static void func_ov062_02191158(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    func_ov062_0217f7c4();
    if (!sConfirm) {
        func_ov062_02198a40(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    }
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02183e88(func_ov062_021911bc);
}

static void func_ov062_021911bc(void) {
    if (func_ov062_02198a1c(0)) {
        return;
    }
    if (!sConfirm && func_ov062_02198a1c(1)) {
        return;
    }
    if (!func_ov062_0217f83c()) {
        return;
    }
    func_ov062_0219918c(0);
    if (!sConfirm) {
        func_ov062_0217fe28();
        func_ov062_02199584(1, GX_PLANEMASK_BG0);
    }
    func_ov062_02199584(0, UTIL_SCENE_PLANES);
    if (!sConfirm) {
        func_ov062_02183e98(2, 1);
        func_ov062_02183e88(func_ov062_0218eed0);
    } else {
        func_ov062_02183e98(2, 1);
        func_ov062_02183e88(func_ov062_02191294);
    }
}
