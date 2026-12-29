#include <util_private.h>

static u8 sConfirm;

static void func_ov062_021865c4(void);
static void func_ov062_021865e4(void);
static void func_ov062_0218664c(void);
static void func_ov062_02186680(void);
static void func_ov062_021866bc(void);
static void func_ov062_021866e4(void);
static void func_ov062_021866f8(void);
static void func_ov062_02186718(void);
static void func_ov062_0218671c(void);
static void func_ov062_02186744(void);
static void func_ov062_02186764(void);
static void func_ov062_021867a0(void);
static void func_ov062_02186838(void);
static void func_ov062_021868b8(void);
static void func_ov062_0218690c(void);
static void func_ov062_02186938(void);
static void func_ov062_02186960(void);
static void func_ov062_02186974(void);
static void func_ov062_021869ac(void);
static void func_ov062_021869b0(void);
static void func_ov062_02186a00(void);
static void func_ov062_02186a20(void);
static void func_ov062_02186a84(void);

static void func_ov062_021865c4(void) {
    func_ov062_021865e4();
    func_ov062_0217ff88(26);
    func_ov062_02183e88(func_ov062_0218664c);
}

static void func_ov062_021865e4(void) {
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void func_ov062_0218664c(void) {
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02199530(0, UTIL_SCENE_PLANES);
    func_ov062_02183e88(func_ov062_02186680);
}

static void func_ov062_02186680(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (func_ov062_02198a1c(0)) {
        return;
    }
    func_ov062_0217ff50(4);
    func_ov062_02183e88(func_ov062_021866bc);
}

static void func_ov062_021866bc(void) {
    if (func_ov062_0217f7f4() == -2) {
        return;
    }
    func_ov062_0217f868();
    func_ov062_02183e88(func_ov062_021866e4);
}

static void func_ov062_021866e4(void) {
    func_ov062_021866f8();
    func_ov062_02186718();
    func_ov062_0218671c();
}

static void func_ov062_021866f8(void) {
    if (func_ov062_02199d1c(PAD_BUTTON_A)) {
        func_ov062_0217f808(0);
    }
}

static void func_ov062_02186718(void) {}

static void func_ov062_0218671c(void) {
    if (func_ov062_0217f7f4() != 0) {
        return;
    }
    func_ov062_02193240(6);
    func_ov062_02183e88(func_ov062_02186744);
}

static void func_ov062_02186744(void) {
    func_ov062_0217f880();
    func_ov062_02198c40(8);
    func_ov062_02183e88(func_ov062_02186764);
}

static void func_ov062_02186764(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    func_ov062_0217f7c4();
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02183e88(func_ov062_021867a0);
}

static void func_ov062_021867a0(void) {
    if (func_ov062_02198a1c(0)) {
        return;
    }
    if (!func_ov062_0217f83c()) {
        return;
    }
    func_ov062_0219918c(0);
    func_ov062_02199584(0, UTIL_SCENE_PLANES);
    func_ov062_02183e98(0, 1);
    func_ov062_02183e88(func_ov062_02187484);
}

void func_ov062_021867f0(void) {
    sConfirm = FALSE;
    func_ov062_02186838();
    func_ov062_02180380(19);
    func_ov062_0217fd54(60, -1, 0);
    func_ov062_0217ff88(27);
    func_ov062_02183e88(func_ov062_021868b8);
}

static void func_ov062_02186838(void) {
    func_ov062_0217fec0("char/yb5Multi.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void func_ov062_021868b8(void) {
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 1, GX_PLANEMASK_BG0, 8);
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02199530(1, GX_PLANEMASK_BG0);
    func_ov062_02199530(0, UTIL_SCENE_PLANES);
    func_ov062_02183e88(func_ov062_0218690c);
}

static void func_ov062_0218690c(void) {
    if (func_ov062_02198a1c(0)) {
        return;
    }
    func_ov062_0217ff50(3);
    func_ov062_02183e88(func_ov062_02186938);
}

static void func_ov062_02186938(void) {
    if (func_ov062_0217f7f4() == -2) {
        return;
    }
    func_ov062_0217f868();
    func_ov062_02183e88(func_ov062_02186960);
}

static void func_ov062_02186960(void) {
    func_ov062_02186974();
    func_ov062_021869ac();
    func_ov062_021869b0();
}

static void func_ov062_02186974(void) {
    if (func_ov062_02199d1c(PAD_BUTTON_A)) {
        func_ov062_0217f808(1);
    }
    if (func_ov062_02199d1c(PAD_BUTTON_B)) {
        func_ov062_0217f808(0);
    }
}

static void func_ov062_021869ac(void) {}

static void func_ov062_021869b0(void) {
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
    func_ov062_02183e88(func_ov062_02186a00);
}

static void func_ov062_02186a00(void) {
    func_ov062_0217f880();
    func_ov062_02198c40(8);
    func_ov062_02183e88(func_ov062_02186a20);
}

static void func_ov062_02186a20(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    func_ov062_0217f7c4();
    if (!sConfirm) {
        func_ov062_02198a40(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    }
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02183e88(func_ov062_02186a84);
}

static void func_ov062_02186a84(void) {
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
        func_ov062_02183e98(0, 1);
        func_ov062_02183e88(func_ov062_02185a24);
    } else {
        func_ov062_02183e98(0, 1);
        func_ov062_02183e88(func_ov062_021865c4);
    }
}
