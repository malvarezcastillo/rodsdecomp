#include <util_private.h>

static void func_ov062_02190ae0(void);
static void func_ov062_02190b4c(void);
static void func_ov062_02190ba0(void);
static void func_ov062_02190c28(void);
static void func_ov062_02190c64(void);
static void func_ov062_02190c68(void);
static void func_ov062_02190c6c(void);
static void func_ov062_02190ca0(void);

void func_ov062_02190a88(void) {
    int mode;

    func_ov062_0219217c();
    func_ov062_02183ee8(NULL, &mode);
    func_ov062_02190ae0();
    func_ov062_0217fd54(49, -1, 0);
    if (mode != 2) {
        func_ov062_021803dc();
    }
    if (mode == 1) {
        func_ov062_02192b3c();
    }
    func_ov062_02183e88(func_ov062_02190b4c);
}

static void func_ov062_02190ae0(void) {
    func_ov062_0217fec0("char/xb4None.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void func_ov062_02190b4c(void) {
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 1, GX_PLANEMASK_BG0, 8);
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ), 8);
    func_ov062_02199530(1, GX_PLANEMASK_BG0);
    func_ov062_02199530(0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ));
    func_ov062_02183e88(func_ov062_02190ba0);
}

static void func_ov062_02190ba0(void) {
    int messages[] = {43, 43, 73};
    int mode;

    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (func_ov062_02198a1c(0)) {
        return;
    }
    func_ov062_02183ee8(NULL, &mode);
    func_ov062_021944f4(messages[mode], 1, TRUE, -1, 0);
    func_ov062_02183e88(func_ov062_02190c28);
}

static void func_ov062_02190c28(void) {
    func_ov062_02190c64();
    func_ov062_02190c68();
    if (func_ov062_02194864() != 0) {
        return;
    }
    func_ov062_02193240(6);
    func_ov062_02194820();
    func_ov062_02193240(6);
    func_ov062_02183e88(func_ov062_02190c6c);
}

static void func_ov062_02190c64(void) {}

static void func_ov062_02190c68(void) {}

static void func_ov062_02190c6c(void) {
    if (func_ov062_02194878()) {
        return;
    }
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ), 8);
    func_ov062_02183e88(func_ov062_02190ca0);
}

static void func_ov062_02190ca0(void) {
    if (func_ov062_02198a1c(0)) {
        return;
    }
    func_ov062_02199584(0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ));
    func_ov062_02183e98(0, 1);
    func_ov062_02183e88(func_ov062_021903c8);
}
