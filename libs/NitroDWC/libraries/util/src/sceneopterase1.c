#include <util_private.h>

static void func_ov062_0218536c(void);
static void func_ov062_021853ec(void);
static void func_ov062_02185420(void);
static void func_ov062_0218544c(void);
static void func_ov062_02185474(void);
static void func_ov062_02185488(void);
static void func_ov062_021854a8(void);
static void func_ov062_021854ac(void);
static void func_ov062_021854d4(void);
static void func_ov062_021854f4(void);
static void func_ov062_02185540(void);

void func_ov062_02185348(void) {
    func_ov062_0218536c();
    func_ov062_0217ff88(25);
    func_ov062_02192e88();
    func_ov062_02183e88(func_ov062_021853ec);
}

static void func_ov062_0218536c(void) {
    func_ov062_0217fec0("char/yb5Multi.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void func_ov062_021853ec(void) {
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02199530(0, UTIL_SCENE_PLANES);
    func_ov062_02183e88(func_ov062_02185420);
}

static void func_ov062_02185420(void) {
    if (func_ov062_02198a1c(0)) {
        return;
    }
    func_ov062_0217ff50(5);
    func_ov062_02183e88(func_ov062_0218544c);
}

static void func_ov062_0218544c(void) {
    if (func_ov062_0217f7f4() == -2) {
        return;
    }
    func_ov062_0217f868();
    func_ov062_02183e88(func_ov062_02185474);
}

static void func_ov062_02185474(void) {
    func_ov062_02185488();
    func_ov062_021854a8();
    func_ov062_021854ac();
}

static void func_ov062_02185488(void) {
    if (func_ov062_02199d1c(PAD_BUTTON_A)) {
        func_ov062_0217f808(0);
    }
}

static void func_ov062_021854a8(void) {}

static void func_ov062_021854ac(void) {
    if (func_ov062_0217f7f4() != 0) {
        return;
    }
    func_ov062_02193240(6);
    func_ov062_02183e88(func_ov062_021854d4);
}

static void func_ov062_021854d4(void) {
    func_ov062_0217f880();
    func_ov062_02198c40(8);
    func_ov062_02183e88(func_ov062_021854f4);
}

static void func_ov062_021854f4(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 1, 0x3f, 64);
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 0, 0x3f, 64);
    func_ov062_02183e88(func_ov062_02185540);
}

static void func_ov062_02185540(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (func_ov062_02198a1c(0)) {
        return;
    }
    OS_SpinWait(0x1000000);
    PMi_ForceToPowerOff();
}
