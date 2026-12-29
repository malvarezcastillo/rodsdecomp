#include <util_private.h>

static u8 sReady;

static BOOL func_ov062_0218e558(void);
static void func_ov062_0218e5d4(void);
static void func_ov062_0218e67c(void);
static void func_ov062_0218e6d0(void);
static void func_ov062_0218e710(void);
static void func_ov062_0218e738(void);
static void func_ov062_0218e758(void);
static void func_ov062_0218e790(void);
static void func_ov062_0218e794(void);
static void func_ov062_0218e7c0(void);
static void func_ov062_0218e7e0(void);
static void func_ov062_0218e854(void);
static void func_ov062_0218e91c(void);
static void func_ov062_0218e9a0(void);
static void func_ov062_0218e9cc(void);

static BOOL func_ov062_0218e558(void) {
    return PAD_DetectFold() != 0;
}

void func_ov062_0218e578(void) {
    sReady = FALSE;
    func_ov062_0218e5d4();
    func_ov062_021803dc();
    func_ov062_0217fd54(55, -1, 0);
    func_ov062_0217ff00(2);
    func_ov062_0217ff88(36);
    func_ov062_0217f4f4(0);
    func_ov062_02193240(11);
    func_ov062_02183e88(func_ov062_0218e67c);
}

static void func_ov062_0218e5d4(void) {
    func_ov062_0217fec0("char/jbBgStep3.ncg.l", GX_LoadBG2Char);
    func_ov062_0217fec0("char/ybBgStep3.ncl.l", GX_LoadBGPltt);
    func_ov062_0217fec0("char/xb4Multi.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void func_ov062_0218e67c(void) {
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 1, GX_PLANEMASK_BG0, 8);
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02199530(1, GX_PLANEMASK_BG0);
    func_ov062_02199530(0, UTIL_SCENE_PLANES);
    func_ov062_02183e88(func_ov062_0218e6d0);
}

static void func_ov062_0218e6d0(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (func_ov062_02198a1c(0)) {
        return;
    }
    func_ov062_02184500();
    func_ov062_0217ff50(1);
    func_ov062_02183e88(func_ov062_0218e710);
}

static void func_ov062_0218e710(void) {
    if (func_ov062_0217f7f4() == -2) {
        return;
    }
    func_ov062_0217f868();
    func_ov062_02183e88(func_ov062_0218e738);
}

static void func_ov062_0218e738(void) {
    OS_Sleep(10);
    func_ov062_0218e91c();
    func_ov062_0218e758();
    func_ov062_0218e790();
    func_ov062_0218e794();
}

static void func_ov062_0218e758(void) {
    if (func_ov062_02199d1c(PAD_BUTTON_B)) {
        func_ov062_0217f808(0);
        return;
    }
    if (func_ov062_0218e558()) {
        func_ov062_0217f808(0);
    }
}

static void func_ov062_0218e790(void) {}

static void func_ov062_0218e794(void) {
    if (func_ov062_0217f7f4() != 0) {
        return;
    }
    func_ov062_021932a8();
    func_ov062_02193240(7);
    func_ov062_02183e88(func_ov062_0218e7c0);
}

static void func_ov062_0218e7c0(void) {
    func_ov062_0217f880();
    func_ov062_02198c40(8);
    func_ov062_02183e88(func_ov062_0218e7e0);
}

static void func_ov062_0218e7e0(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (!sReady) {
        func_ov062_0217f7c4();
    }
    if (!sReady) {
        func_ov062_02198a40(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    }
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ), 8);
    func_ov062_02183e88(func_ov062_0218e854);
}

static void func_ov062_0218e854(void) {
    if (func_ov062_02198a1c(0)) {
        return;
    }
    if (!sReady && func_ov062_02198a1c(1)) {
        return;
    }
    if (!func_ov062_0217f83c()) {
        return;
    }
    func_ov062_0217f5c4();
    func_ov062_0219918c(0);
    if (!sReady) {
        func_ov062_0217fe28();
        func_ov062_02199584(1, GX_PLANEMASK_BG0);
    }
    func_ov062_02199584(0, UTIL_SCENE_PLANES);
    if (!sReady) {
        func_ov062_0218456c();
        func_ov062_02183e98(2, 1);
        func_ov062_02183e88(func_ov062_0218fc10);
    } else {
        func_ov062_02183e98(0, 0);
        func_ov062_02183e88(func_ov062_0218db08);
    }
}

static void func_ov062_0218e91c(void) {
    switch (func_ov062_02184590()) {
        case 1:
            sReady = TRUE;
            func_ov062_02183e88(func_ov062_0218e7c0);
            break;
        case 4:
            sReady = FALSE;
            func_ov062_021932a8();
            func_ov062_02193240(9);
            func_ov062_021944f4(13, 1, TRUE, -1, 0);
            func_ov062_0217f880();
            func_ov062_02183e88(func_ov062_0218e9a0);
            break;
    }
}

static void func_ov062_0218e9a0(void) {
    if (func_ov062_02194864() != 0) {
        return;
    }
    func_ov062_02193240(6);
    func_ov062_02194820();
    func_ov062_02183e88(func_ov062_0218e9cc);
}

static void func_ov062_0218e9cc(void) {
    if (func_ov062_02194878()) {
        return;
    }
    func_ov062_02183e88(func_ov062_0218e7c0);
}
