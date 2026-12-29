#include <util_private.h>

static u8 sFirstPress;

static BOOL func_ov062_0218dae8(void);
static void func_ov062_0218db44(void);
static void func_ov062_0218dbc4(void);
static void func_ov062_0218dbf8(void);
static void func_ov062_0218dc24(void);
static void func_ov062_0218dc4c(void);
static void func_ov062_0218dc6c(void);
static void func_ov062_0218dca4(void);
static void func_ov062_0218dca8(void);
static void func_ov062_0218dcd4(void);
static void func_ov062_0218dcf4(void);
static void func_ov062_0218dd68(void);
static void func_ov062_0218de30(void);
static void func_ov062_0218deb4(void);
static void func_ov062_0218dee0(void);

static BOOL func_ov062_0218dae8(void) {
    return PAD_DetectFold() != 0;
}

void func_ov062_0218db08(void) {
    sFirstPress = FALSE;
    func_ov062_0218db44();
    func_ov062_021803dc();
    func_ov062_0217ff88(37);
    func_ov062_0217f4f4(1);
    func_ov062_02183e88(func_ov062_0218dbc4);
}

static void func_ov062_0218db44(void) {
    func_ov062_0217fec0("char/xb4Multi.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void func_ov062_0218dbc4(void) {
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02199530(0, UTIL_SCENE_PLANES);
    func_ov062_02183e88(func_ov062_0218dbf8);
}

static void func_ov062_0218dbf8(void) {
    if (func_ov062_02198a1c(0)) {
        return;
    }
    func_ov062_0217ff50(1);
    func_ov062_02183e88(func_ov062_0218dc24);
}

static void func_ov062_0218dc24(void) {
    if (func_ov062_0217f7f4() == -2) {
        return;
    }
    func_ov062_0217f868();
    func_ov062_02183e88(func_ov062_0218dc4c);
}

static void func_ov062_0218dc4c(void) {
    OS_Sleep(10);
    func_ov062_0218de30();
    func_ov062_0218dc6c();
    func_ov062_0218dca4();
    func_ov062_0218dca8();
}

static void func_ov062_0218dc6c(void) {
    if (func_ov062_02199d1c(PAD_BUTTON_B)) {
        func_ov062_0217f808(0);
        return;
    }
    if (func_ov062_0218dae8()) {
        func_ov062_0217f808(0);
    }
}

static void func_ov062_0218dca4(void) {}

static void func_ov062_0218dca8(void) {
    if (func_ov062_0217f7f4() != 0) {
        return;
    }
    func_ov062_021932a8();
    func_ov062_02193240(7);
    func_ov062_02183e88(func_ov062_0218dcd4);
}

static void func_ov062_0218dcd4(void) {
    func_ov062_0217f880();
    func_ov062_02198c40(8);
    func_ov062_02183e88(func_ov062_0218dcf4);
}

static void func_ov062_0218dcf4(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (!sFirstPress) {
        func_ov062_0217f7c4();
    }
    if (!sFirstPress) {
        func_ov062_02198a40(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    }
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02183e88(func_ov062_0218dd68);
}

static void func_ov062_0218dd68(void) {
    if (func_ov062_02198a1c(0)) {
        return;
    }
    if (!sFirstPress && func_ov062_02198a1c(1)) {
        return;
    }
    if (!func_ov062_0217f83c()) {
        return;
    }
    func_ov062_0217f5c4();
    func_ov062_0219918c(0);
    if (!sFirstPress) {
        func_ov062_0217fe28();
        func_ov062_02199584(1, GX_PLANEMASK_BG0);
    }
    func_ov062_02199584(0, UTIL_SCENE_PLANES);
    if (!sFirstPress) {
        func_ov062_0218456c();
        func_ov062_02183e98(2, 1);
        func_ov062_02183e88(func_ov062_0218fc10);
    } else {
        func_ov062_02183e98(0, 0);
        func_ov062_02183e88(func_ov062_0218df20);
    }
}

static void func_ov062_0218de30(void) {
    switch (func_ov062_02184590()) {
        case 2:
            sFirstPress = TRUE;
            func_ov062_02183e88(func_ov062_0218dcd4);
            break;
        case 4:
            sFirstPress = FALSE;
            func_ov062_021932a8();
            func_ov062_02193240(9);
            func_ov062_021944f4(13, 1, TRUE, -1, 0);
            func_ov062_0217f880();
            func_ov062_02183e88(func_ov062_0218deb4);
            break;
    }
}

static void func_ov062_0218deb4(void) {
    if (func_ov062_02194864() != 0) {
        return;
    }
    func_ov062_02193240(6);
    func_ov062_02194820();
    func_ov062_02183e88(func_ov062_0218dee0);
}

static void func_ov062_0218dee0(void) {
    if (func_ov062_02194878()) {
        return;
    }
    func_ov062_02183e88(func_ov062_0218dcd4);
}
