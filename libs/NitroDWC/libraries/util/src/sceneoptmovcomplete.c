#include <util_private.h>

static void func_ov062_021863d4(void);
static void func_ov062_0218643c(void);
static void func_ov062_02186470(void);
static void func_ov062_0218649c(void);
static void func_ov062_021864c4(void);
static void func_ov062_021864d8(void);
static void func_ov062_021864f8(void);
static void func_ov062_021864fc(void);
static void func_ov062_02186524(void);
static void func_ov062_02186544(void);
static void func_ov062_02186590(void);

void func_ov062_021863b4(void) {
    func_ov062_021863d4();
    func_ov062_0217ff88(31);
    func_ov062_02183e88(func_ov062_0218643c);
}

static void func_ov062_021863d4(void) {
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void func_ov062_0218643c(void) {
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02199530(0, UTIL_SCENE_PLANES);
    func_ov062_02183e88(func_ov062_02186470);
}

static void func_ov062_02186470(void) {
    if (func_ov062_02198a1c(0)) {
        return;
    }
    func_ov062_0217ff50(5);
    func_ov062_02183e88(func_ov062_0218649c);
}

static void func_ov062_0218649c(void) {
    if (func_ov062_0217f7f4() == -2) {
        return;
    }
    func_ov062_0217f868();
    func_ov062_02183e88(func_ov062_021864c4);
}

static void func_ov062_021864c4(void) {
    func_ov062_021864d8();
    func_ov062_021864f8();
    func_ov062_021864fc();
}

static void func_ov062_021864d8(void) {
    if (func_ov062_02199d1c(PAD_BUTTON_A)) {
        func_ov062_0217f808(0);
    }
}

static void func_ov062_021864f8(void) {}

static void func_ov062_021864fc(void) {
    if (func_ov062_0217f7f4() != 0) {
        return;
    }
    func_ov062_02193240(6);
    func_ov062_02183e88(func_ov062_02186524);
}

static void func_ov062_02186524(void) {
    func_ov062_0217f880();
    func_ov062_02198c40(8);
    func_ov062_02183e88(func_ov062_02186544);
}

static void func_ov062_02186544(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 1, 0x3f, 64);
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 0, 0x3f, 64);
    func_ov062_02183e88(func_ov062_02186590);
}

static void func_ov062_02186590(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (func_ov062_02198a1c(0)) {
        return;
    }
    OS_SpinWait(0x1000000);
    PMi_ForceToPowerOff();
}
