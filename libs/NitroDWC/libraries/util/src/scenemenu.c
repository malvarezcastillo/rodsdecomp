#include <util_private.h>

static const UtilRect sButtons[] = {{8, 32, 172, 160}, {180, 32, 248, 160}};
static const UtilRect sFocus[] = {{6, 30, 158, 146}, {178, 30, 234, 146}};
static u8 sSelection;
static void *sPalette;

static void func_ov062_02184a68(void);
static void func_ov062_02184b54(void);
static void func_ov062_02184ba8(void);
static void func_ov062_02184be4(void);
static void func_ov062_02184c0c(void);
static void func_ov062_02184c20(void);
static void func_ov062_02184d4c(void);
static void func_ov062_02184d50(void);
static void func_ov062_02184da0(void);
static void func_ov062_02184dc0(void);
static void func_ov062_02184e0c(void);
static void func_ov062_02184eb4(int direction);
static void func_ov062_02184f24(void);

void func_ov062_021849ec(void) {
    func_ov062_02184a68();
    func_ov062_02180380(0);
    func_ov062_0217fd54(46, -1, 0);
    func_ov062_02193d7c(4);
    func_ov062_021801c4(sFocus[sSelection].left, sFocus[sSelection].right, sFocus[sSelection].top,
                        sFocus[sSelection].bottom);
    func_ov062_02183e88(func_ov062_02184b54);
}

static void func_ov062_02184a68(void) {
    char selected[] = "char/ybBgStep11.ncl.l";

    func_ov062_0217fec0("char/jbBgStep1.ncg.l", GX_LoadBG2Char);
    func_ov062_0217fec0("char/jbBgStep1.ncl.l", GX_LoadBGPltt);
    func_ov062_0217fec0("char/jb2Menu.nsc.l", GX_LoadBG2Scr);
    sPalette = func_ov062_02197fe4(func_ov062_0217fe60(selected), NULL, 4);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void func_ov062_02184b54(void) {
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 1, GX_PLANEMASK_BG0, 8);
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ), 8);
    func_ov062_02199530(1, GX_PLANEMASK_BG0);
    func_ov062_02199530(0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ));
    func_ov062_02183e88(func_ov062_02184ba8);
}

static void func_ov062_02184ba8(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (func_ov062_02198a1c(0)) {
        return;
    }
    func_ov062_0217ff50(0);
    func_ov062_02183e88(func_ov062_02184be4);
}

static void func_ov062_02184be4(void) {
    if (func_ov062_0217f7f4() == -2) {
        return;
    }
    func_ov062_0217f868();
    func_ov062_02183e88(func_ov062_02184c0c);
}

static void func_ov062_02184c0c(void) {
    func_ov062_02184c20();
    func_ov062_02184d4c();
    func_ov062_02184d50();
}

static void func_ov062_02184c20(void) {
    unsigned i;

    for (i = 0; i < sizeof(sButtons) / sizeof(sButtons[0]); i++) {
        if (func_ov062_02199e64(&sButtons[i])) {
            func_ov062_0217f808(1);
            sSelection = i;
            func_ov062_021801c4(sFocus[sSelection].left, sFocus[sSelection].right, sFocus[sSelection].top,
                                sFocus[sSelection].bottom);
            return;
        }
    }
    if (func_ov062_02199d1c(PAD_BUTTON_A)) {
        func_ov062_0217f808(1);
        return;
    }
    if (func_ov062_02199d1c(PAD_BUTTON_B)) {
        func_ov062_0217f808(0);
        return;
    }
    if (func_ov062_02199d5c(PAD_KEY_UP)) {
        func_ov062_02184eb4(1);
        return;
    }
    if (func_ov062_02199d5c(PAD_KEY_DOWN)) {
        func_ov062_02184eb4(3);
        return;
    }
    if (func_ov062_02199d5c(PAD_KEY_LEFT)) {
        func_ov062_02184eb4(0);
        return;
    }
    if (func_ov062_02199d5c(PAD_KEY_RIGHT)) {
        func_ov062_02184eb4(2);
    }
}

static void func_ov062_02184d4c(void) {}

static void func_ov062_02184d50(void) {
    switch (func_ov062_0217f7f4()) {
        case 0:
            func_ov062_02193240(7);
            func_ov062_02183e88(func_ov062_021846ac);
            break;
        case 1:
            func_ov062_02193240(6);
            func_ov062_02184f24();
            func_ov062_02183e88(func_ov062_02184da0);
            break;
    }
}

static void func_ov062_02184da0(void) {
    func_ov062_0217f880();
    func_ov062_02198c40(8);
    func_ov062_02183e88(func_ov062_02184dc0);
}

static void func_ov062_02184dc0(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 0, (GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ), 8);
    func_ov062_02183e88(func_ov062_02184e0c);
}

static void func_ov062_02184e0c(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (func_ov062_02198a1c(0)) {
        return;
    }
    func_ov062_021802b4();
    func_ov062_0217fe28();
    func_ov062_021980d8(sPalette);
    func_ov062_02199584(1, GX_PLANEMASK_BG0);
    func_ov062_02199584(0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ));
    switch (sSelection) {
        case 0:
            func_ov062_02183e98(1, 0);
            func_ov062_02183e88(func_ov062_0218eed0);
            break;
        case 1:
            func_ov062_02183e98(0, 0);
            func_ov062_02183e88(func_ov062_02185a24);
            break;
    }
}

static void func_ov062_02184eb4(int direction) {
    if (direction == 1 || direction == 3) {
        return;
    }
    sSelection ^= 1;
    func_ov062_02193240(8);
    func_ov062_021801c4(sFocus[sSelection].left, sFocus[sSelection].right, sFocus[sSelection].top,
                        sFocus[sSelection].bottom);
}

static void func_ov062_02184f24(void) {
    u8 colors[] = {1, 2};

    func_ov062_021919c0(sPalette, colors[sSelection], colors[sSelection]);
}
