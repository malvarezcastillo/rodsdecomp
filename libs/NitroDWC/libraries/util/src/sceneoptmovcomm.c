#include <util_private.h>

static u8 sResult;

static void func_ov062_02186174(void);
static void func_ov062_021861f4(void);
static void func_ov062_02186228(void);
static void func_ov062_02186258(void);
static void func_ov062_02186268(void);
static void func_ov062_0218626c(void);
static void func_ov062_02186270(void);
static void func_ov062_02186298(void);
static void func_ov062_0218632c(int event);

void func_ov062_0218613c(void) {
    func_ov062_02186174();
    func_ov062_0217ff88(30);
    func_ov062_0217f4f4(0);
    func_ov062_0218044c(1);
    func_ov062_02193240(11);
    func_ov062_02183e88(func_ov062_021861f4);
}

static void func_ov062_02186174(void) {
    func_ov062_0217fec0("char/yb5Multi.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void func_ov062_021861f4(void) {
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02199530(0, UTIL_SCENE_PLANES);
    func_ov062_02183e88(func_ov062_02186228);
}

static void func_ov062_02186228(void) {
    if (func_ov062_02198a1c(0)) {
        return;
    }
    func_ov062_02184224(func_ov062_0218632c);
    func_ov062_02183e88(func_ov062_02186258);
}

static void func_ov062_02186258(void) {
    func_ov062_02186268();
    func_ov062_0218626c();
}

static void func_ov062_02186268(void) {}

static void func_ov062_0218626c(void) {}

static void func_ov062_02186270(void) {
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02183e88(func_ov062_02186298);
}

static void func_ov062_02186298(void) {
    if (func_ov062_02198a1c(0)) {
        return;
    }
    if (!func_ov062_02184208()) {
        return;
    }
    func_ov062_02180504();
    func_ov062_0217f5c4();
    func_ov062_0219918c(0);
    func_ov062_02199584(0, UTIL_SCENE_PLANES);
    func_ov062_02183e98(0, 1);
    if (sResult == 0) {
        func_ov062_02183e88(func_ov062_02186d24);
    } else if (sResult == 2) {
        func_ov062_02183e88(func_ov062_02186b3c);
    } else {
        func_ov062_02183e88(func_ov062_021863b4);
    }
}

static void func_ov062_0218632c(int event) {
    if (event == 2) {
        func_ov062_02192e88();
        sResult = 1;
        func_ov062_021932a8();
        func_ov062_02193240(16);
    } else if (event == 3) {
        sResult = 2;
        func_ov062_021932a8();
        func_ov062_02193240(18);
    } else {
        sResult = 0;
        func_ov062_021932a8();
        func_ov062_02193240(18);
    }
    func_ov062_02184224(NULL);
    func_ov062_021841ac();
    func_ov062_02183e88(func_ov062_02186270);
}
