#include <util_private.h>

#include <util/dwc_utility.h>

static u8 sTimer;

static void func_ov062_02190844(void);
static void func_ov062_021908b0(void);
static void func_ov062_021908e4(void);
static void func_ov062_02190908(void);
static void func_ov062_02190918(void);
static void func_ov062_0219091c(void);
static void func_ov062_02190974(void);
static void func_ov062_02190a18(void);

void func_ov062_02190814(void) {
    sTimer = 0;
    func_ov062_02190844();
    func_ov062_0217ff88(45);
    func_ov062_02183e88(func_ov062_021908b0);
}

static void func_ov062_02190844(void) {
    func_ov062_0217fec0("char/xb4Multi.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void func_ov062_021908b0(void) {
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02199530(0, UTIL_SCENE_PLANES);
    func_ov062_02183e88(func_ov062_021908e4);
}

static void func_ov062_021908e4(void) {
    if (func_ov062_02198a1c(0)) {
        return;
    }
    func_ov062_02183e88(func_ov062_02190908);
}

static void func_ov062_02190908(void) {
    func_ov062_02190a18();
    func_ov062_02190918();
}

static void func_ov062_02190918(void) {}

static void func_ov062_0219091c(void) {
    int mode;

    func_ov062_02183ee8(NULL, &mode);
    if (mode != 0) {
        func_ov062_02193828();
    }
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02183e88(func_ov062_02190974);
}

static void func_ov062_02190974(void) {
    int mode;

    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (func_ov062_02198a1c(0)) {
        return;
    }
    if (!func_ov062_02193d50()) {
        return;
    }
    func_ov062_0219918c(0);
    func_ov062_0217fe28();
    func_ov062_02199584(1, GX_PLANEMASK_BG0);
    func_ov062_02199584(0, UTIL_SCENE_PLANES);
    func_ov062_02183e98(2, 1);
    func_ov062_02183ee8(NULL, &mode);
    if (mode == 0) {
        func_ov062_02183ed4(0, 0);
        func_ov062_02183e88(func_ov062_0218b3ec);
    } else {
        func_ov062_02183e88(func_ov062_021849ec);
    }
}

static void func_ov062_02190a18(void) {
    int mode;
    if (++sTimer < 180) {
        return;
    }
    func_ov062_02183ee8(NULL, &mode);
    switch (func_ov062_02183f20()) {
        case DWC_UTIL_FLAG0_TOP:
            break;
        case DWC_UTIL_FLAG0_SETTING:
            if (mode != 0) {
                func_ov062_02183e88(func_ov062_021846ac);
                return;
            }
            break;
    }
    func_ov062_02183e88(func_ov062_0219091c);
}
