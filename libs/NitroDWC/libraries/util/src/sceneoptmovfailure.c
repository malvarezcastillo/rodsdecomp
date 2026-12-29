#include <util_private.h>

static u8 sRetry;
static u8 sShowComment;

static void func_ov062_02186d60(void);
static void func_ov062_02186de0(void);
static void func_ov062_02186e48(void);
static void func_ov062_02186e84(void);
static void func_ov062_02186eb8(void);
static void func_ov062_02186ecc(void);
static void func_ov062_02186f04(void);
static void func_ov062_02186f08(void);
static void func_ov062_02186f60(void);
static void func_ov062_02186f80(void);
static void func_ov062_02186fe4(void);

void func_ov062_02186d24(void) {
    func_ov062_02186d60();
    func_ov062_0217ff88(32);
    sShowComment = func_ov062_0217fd54(60, -1, 0);
    func_ov062_02183e88(func_ov062_02186de0);
}

static void func_ov062_02186d60(void) {
    func_ov062_0217fec0("char/yb5Multi.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void func_ov062_02186de0(void) {
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02199530(0, UTIL_SCENE_PLANES);
    if (sShowComment) {
        func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 1, GX_PLANEMASK_BG0, 8);
        func_ov062_02199530(1, GX_PLANEMASK_BG0);
    }
    func_ov062_02183e88(func_ov062_02186e48);
}

static void func_ov062_02186e48(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (func_ov062_02198a1c(0)) {
        return;
    }
    func_ov062_0217ff50(3);
    func_ov062_02183e88(func_ov062_02186e84);
}

static void func_ov062_02186e84(void) {
    if (func_ov062_0217f7f4() == -2) {
        return;
    }
    if (!func_ov062_02184208()) {
        return;
    }
    func_ov062_0217f868();
    func_ov062_02183e88(func_ov062_02186eb8);
}

static void func_ov062_02186eb8(void) {
    func_ov062_02186ecc();
    func_ov062_02186f04();
    func_ov062_02186f08();
}

static void func_ov062_02186ecc(void) {
    if (func_ov062_02199d1c(PAD_BUTTON_A)) {
        func_ov062_0217f808(1);
    }
    if (func_ov062_02199d1c(PAD_BUTTON_B)) {
        func_ov062_0217f808(0);
    }
}

static void func_ov062_02186f04(void) {}

static void func_ov062_02186f08(void) {
    switch (func_ov062_0217f7f4()) {
        case 1:
            sRetry = TRUE;
            func_ov062_02193240(6);
            break;
        case 0:
            sRetry = FALSE;
            func_ov062_02193240(7);
            break;
        default:
            return;
    }
    func_ov062_02183e88(func_ov062_02186f60);
}

static void func_ov062_02186f60(void) {
    func_ov062_0217f880();
    func_ov062_02198c40(8);
    func_ov062_02183e88(func_ov062_02186f80);
}

static void func_ov062_02186f80(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    func_ov062_0217f7c4();
    if (!sRetry) {
        func_ov062_02198a40(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    }
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02183e88(func_ov062_02186fe4);
}

static void func_ov062_02186fe4(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (func_ov062_02198a1c(0)) {
        return;
    }
    if (!func_ov062_0217f83c()) {
        return;
    }
    func_ov062_0219918c(0);
    if (!sRetry) {
        func_ov062_0217fe28();
        func_ov062_02199584(1, GX_PLANEMASK_BG0);
    }
    func_ov062_02199584(0, UTIL_SCENE_PLANES);
    if (!sRetry) {
        func_ov062_02183e98(0, 1);
        func_ov062_02183e88(func_ov062_02185a24);
    } else {
        func_ov062_02183e98(0, 1);
        func_ov062_02183e88(func_ov062_02187484);
    }
}
