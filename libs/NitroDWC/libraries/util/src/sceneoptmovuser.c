#include <util_private.h>

static u8 sAccepted;
static u8 sError;

static void func_ov062_0218715c(void);
static void func_ov062_021871dc(void);
static void func_ov062_02187210(void);
static void func_ov062_02187234(void);
static void func_ov062_02187258(void);
static void func_ov062_021872c8(void);
static void func_ov062_021872cc(void);
static void func_ov062_021872d0(void);
static void func_ov062_0218732c(void);
static void func_ov062_02187388(void);
static void func_ov062_02187450(int event);

void func_ov062_0218708c(void) {
    const MBUserInfo *user = func_ov062_02184248();
    UtilCanvas *canvas = func_ov062_02198f28(0, 0);
    u16 name[MB_USER_NAME_LENGTH + 1];

    sAccepted = FALSE;
    sError = FALSE;
    func_ov062_0218715c();
    MI_CpuClear16(name, sizeof(name));
    MI_CpuCopy16(user->name, name, user->nameLength * sizeof(u16));
    func_ov062_02199348(canvas, 8, 53, 240, 28, 2, NNS_G2D_HORIZONTALALIGN_CENTER | NNS_G2D_VERTICALALIGN_MIDDLE, name);
    func_ov062_021994b4(canvas);
    func_ov062_02184224(func_ov062_02187450);
    func_ov062_021944f4(29, 4, FALSE, -1, 0);
    func_ov062_02183e88(func_ov062_021871dc);
}

static void func_ov062_0218715c(void) {
    func_ov062_0217fec0("char/jb5Move.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void func_ov062_021871dc(void) {
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02199530(0, UTIL_SCENE_PLANES);
    func_ov062_02183e88(func_ov062_02187210);
}

static void func_ov062_02187210(void) {
    if (func_ov062_02198a1c(0)) {
        return;
    }
    func_ov062_02183e88(func_ov062_02187234);
}

static void func_ov062_02187234(void) {
    if (func_ov062_02194864() == -2) {
        return;
    }
    func_ov062_02183e88(func_ov062_02187258);
}

static void func_ov062_02187258(void) {
    func_ov062_021872c8();
    func_ov062_021872cc();
    switch (func_ov062_02194864()) {
        case 0:
            sAccepted = FALSE;
            func_ov062_02193240(7);
            break;
        case 1:
            sAccepted = TRUE;
            func_ov062_02193240(14);
            break;
        default:
            return;
    }
    func_ov062_02184224(NULL);
    func_ov062_02194820();
    func_ov062_02183e88(func_ov062_021872d0);
}

static void func_ov062_021872c8(void) {}

static void func_ov062_021872cc(void) {}

static void func_ov062_021872d0(void) {
    if (func_ov062_02194878()) {
        return;
    }
    if (!sAccepted) {
        func_ov062_02198a40(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    }
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02183e88(func_ov062_0218732c);
}

static void func_ov062_0218732c(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (func_ov062_02198a1c(0)) {
        return;
    }
    if (!sError && sAccepted == TRUE) {
        func_ov062_0218423c();
    } else {
        func_ov062_021841ac();
    }
    func_ov062_02183e88(func_ov062_02187388);
}

static void func_ov062_02187388(void) {
    if (sError || !sAccepted) {
        if (!func_ov062_02184208()) {
            return;
        }
    }
    func_ov062_0219918c(0);
    func_ov062_02199584(0, UTIL_SCENE_PLANES);
    if (!sAccepted) {
        func_ov062_0217fe28();
        func_ov062_02199584(1, GX_PLANEMASK_BG0);
    }
    func_ov062_02183e98(0, 1);
    if (sError) {
        func_ov062_02183e88(func_ov062_02186d24);
    } else if (!sAccepted) {
        func_ov062_02199584(1, GX_PLANEMASK_BG0);
        func_ov062_02183e88(func_ov062_02185a24);
    } else {
        func_ov062_02183e88(func_ov062_0218613c);
    }
}

static void func_ov062_02187450(int event) {
    sError = TRUE;
}
