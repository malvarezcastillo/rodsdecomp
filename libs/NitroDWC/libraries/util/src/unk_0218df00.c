#include <util_private.h>

static u8 sSecondPress;

static BOOL func_ov062_0218df00(void);
static void func_ov062_0218df5c(void);
static void func_ov062_0218dfdc(void);
static void func_ov062_0218e010(void);
static void func_ov062_0218e03c(void);
static void func_ov062_0218e064(void);
static void func_ov062_0218e084(void);
static void func_ov062_0218e0bc(void);
static void func_ov062_0218e0c0(void);
static void func_ov062_0218e0ec(void);
static void func_ov062_0218e10c(void);
static void func_ov062_0218e170(void);
static void func_ov062_0218e22c(void);
static void func_ov062_0218e304(void);
static void func_ov062_0218e330(void);

static BOOL func_ov062_0218df00(void) {
    return PAD_DetectFold() != 0;
}

void func_ov062_0218df20(void) {
    sSecondPress = FALSE;
    func_ov062_0218df5c();
    func_ov062_021803dc();
    func_ov062_0217ff88(42);
    func_ov062_0217f4f4(2);
    func_ov062_02183e88(func_ov062_0218dfdc);
}

static void func_ov062_0218df5c(void) {
    func_ov062_0217fec0("char/xb4Multi.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void func_ov062_0218dfdc(void) {
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02199530(0, UTIL_SCENE_PLANES);
    func_ov062_02183e88(func_ov062_0218e010);
}

static void func_ov062_0218e010(void) {
    if (func_ov062_02198a1c(0)) {
        return;
    }
    func_ov062_0217ff50(1);
    func_ov062_02183e88(func_ov062_0218e03c);
}

static void func_ov062_0218e03c(void) {
    if (func_ov062_0217f7f4() == -2) {
        return;
    }
    func_ov062_0217f868();
    func_ov062_02183e88(func_ov062_0218e064);
}

static void func_ov062_0218e064(void) {
    OS_Sleep(10);
    func_ov062_0218e22c();
    func_ov062_0218e084();
    func_ov062_0218e0bc();
    func_ov062_0218e0c0();
}

static void func_ov062_0218e084(void) {
    if (func_ov062_02199d1c(PAD_BUTTON_B)) {
        func_ov062_0217f808(0);
        return;
    }
    if (func_ov062_0218df00()) {
        func_ov062_0217f808(0);
    }
}

static void func_ov062_0218e0bc(void) {}

static void func_ov062_0218e0c0(void) {
    if (func_ov062_0217f7f4() != 0) {
        return;
    }
    func_ov062_021932a8();
    func_ov062_02193240(7);
    func_ov062_02183e88(func_ov062_0218e0ec);
}

static void func_ov062_0218e0ec(void) {
    func_ov062_0217f880();
    func_ov062_02198c40(8);
    func_ov062_02183e88(func_ov062_0218e10c);
}

static void func_ov062_0218e10c(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    func_ov062_0217f7c4();
    if (!sSecondPress) {
        func_ov062_02198a40(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    }
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02183e88(func_ov062_0218e170);
}

static void func_ov062_0218e170(void) {
    if (func_ov062_02198a1c(0)) {
        return;
    }
    if (!sSecondPress && func_ov062_02198a1c(1)) {
        return;
    }
    if (!func_ov062_0217f83c()) {
        return;
    }
    func_ov062_0217f5c4();
    func_ov062_0219918c(0);
    if (!sSecondPress) {
        func_ov062_0217fe28();
        func_ov062_02199584(1, GX_PLANEMASK_BG0);
    }
    func_ov062_0218456c();
    if (!sSecondPress) {
        func_ov062_02183e98(2, 1);
        func_ov062_02183e88(func_ov062_0218fc10);
    } else {
        func_ov062_02183e98(0, 0);
        func_ov062_02183e88(func_ov062_0218e350);
    }
}

static void func_ov062_0218e22c(void) {
    switch (func_ov062_02184590()) {
        case 3:
            sSecondPress = TRUE;
            func_ov062_021932a8();
            func_ov062_0218464c();
            func_ov062_02183e88(func_ov062_0218e0ec);
            break;
        case 4:
            sSecondPress = FALSE;
            func_ov062_021932a8();
            func_ov062_02193240(9);
            func_ov062_021944f4(13, 1, TRUE, -1, 0);
            func_ov062_0217f880();
            func_ov062_02183e88(func_ov062_0218e304);
            break;
        case 5:
            sSecondPress = FALSE;
            func_ov062_021932a8();
            func_ov062_02193240(18);
            func_ov062_021944f4(14, 1, TRUE, -1, 0);
            func_ov062_0217f880();
            func_ov062_02183e88(func_ov062_0218e304);
            break;
    }
}

static void func_ov062_0218e304(void) {
    if (func_ov062_02194864() != 0) {
        return;
    }
    func_ov062_02193240(6);
    func_ov062_02194820();
    func_ov062_02183e88(func_ov062_0218e330);
}

static void func_ov062_0218e330(void) {
    if (func_ov062_02194878()) {
        return;
    }
    func_ov062_02183e88(func_ov062_0218e0ec);
}
