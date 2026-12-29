#include <util_private.h>

static u8 sResult;

static BOOL func_ov062_02191274(void);
static void func_ov062_02191328(void);
static void func_ov062_021913d0(void);
static void func_ov062_02191404(void);
static void func_ov062_02191430(void);
static void func_ov062_02191458(void);
static void func_ov062_0219146c(void);
static void func_ov062_021914a4(void);
static void func_ov062_021914a8(void);
static void func_ov062_021914f4(void);
static void func_ov062_02191514(void);
static void func_ov062_02191580(void);
static void func_ov062_02191674(int event);
static void func_ov062_02191760(void);
static void func_ov062_0219178c(void);
static void func_ov062_021917ac(void);
static void func_ov062_02191808(void);

static BOOL func_ov062_02191274(void) {
    return PAD_DetectFold() != 0;
}

void func_ov062_02191294(void) {
    OSOwnerInfo owner;
    u16 name[OS_OWNERINFO_NICKNAME_MAX + 1];

    sResult = 0;
    func_ov062_02191328();
    func_ov062_02180380(8);
    func_ov062_0217ff00(2);
    OS_GetOwnerInfo(&owner);
    MI_CpuClear16(name, sizeof(name));
    MI_CpuCopy16(owner.nickName, name, owner.nickNameLength * sizeof(u16));
    func_ov062_0217fffc(name, 40);
    func_ov062_0217f4f4(0);
    func_ov062_02193e10(func_ov062_02191674);
    func_ov062_02193240(11);
    func_ov062_02183e88(func_ov062_021913d0);
}

static void func_ov062_02191328(void) {
    func_ov062_0217fec0("char/jbBgStep3.ncg.l", GX_LoadBG2Char);
    func_ov062_0217fec0("char/ybBgStep3.ncl.l", GX_LoadBGPltt);
    func_ov062_0217fec0("char/jb4Usb.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void func_ov062_021913d0(void) {
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02199530(0, UTIL_SCENE_PLANES);
    func_ov062_02183e88(func_ov062_02191404);
}

static void func_ov062_02191404(void) {
    if (func_ov062_02198a1c(0)) {
        return;
    }
    func_ov062_0217ff50(2);
    func_ov062_02183e88(func_ov062_02191430);
}

static void func_ov062_02191430(void) {
    if (func_ov062_0217f7f4() == -2) {
        return;
    }
    func_ov062_0217f868();
    func_ov062_02183e88(func_ov062_02191458);
}

static void func_ov062_02191458(void) {
    func_ov062_0219146c();
    func_ov062_021914a4();
    func_ov062_021914a8();
}

static void func_ov062_0219146c(void) {
    if (func_ov062_02199d1c(PAD_BUTTON_B)) {
        func_ov062_0217f808(0);
        return;
    }
    if (func_ov062_02191274()) {
        func_ov062_0217f808(0);
    }
}

static void func_ov062_021914a4(void) {}

static void func_ov062_021914a8(void) {
    if (sResult != 0) {
        return;
    }
    if (func_ov062_0217f7f4() != 0) {
        return;
    }
    sResult = 2;
    func_ov062_021932a8();
    func_ov062_02193240(7);
    func_ov062_02183e88(func_ov062_021914f4);
}

static void func_ov062_021914f4(void) {
    func_ov062_0217f880();
    func_ov062_02198c40(8);
    func_ov062_02183e88(func_ov062_02191514);
}

static void func_ov062_02191514(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    func_ov062_0217f7c4();
    if (sResult == 2 || sResult == 3) {
        func_ov062_02198a40(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    }
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02183e88(func_ov062_02191580);
}

static void func_ov062_02191580(void) {
    if (func_ov062_02198a1c(0)) {
        return;
    }
    if (sResult == 2 && func_ov062_02198a1c(1)) {
        return;
    }
    if (!func_ov062_0217f83c()) {
        return;
    }
    func_ov062_02193fc8();
    func_ov062_0217f5c4();
    func_ov062_0219918c(0);
    if (sResult == 2 || sResult == 3) {
        func_ov062_0217fe28();
        func_ov062_02199584(1, GX_PLANEMASK_BG0);
    }
    func_ov062_02199584(0, UTIL_SCENE_PLANES);
    if (sResult == 2) {
        func_ov062_02183e98(2, 1);
        func_ov062_02183e88(func_ov062_0218eed0);
    } else if (sResult == 3) {
        func_ov062_02183e98(2, 1);
        func_ov062_02183e88(func_ov062_02190ee8);
    } else {
        func_ov062_02183e98(0, 0);
        func_ov062_02183e88(func_ov062_02190cdc);
    }
}

static void func_ov062_02191674(int event) {
    if (sResult != 0) {
        return;
    }
    switch (event) {
        case 0:
            sResult = 3;
            func_ov062_021932a8();
            func_ov062_02193240(18);
            func_ov062_021944f4(16, 1, TRUE, -1, 0);
            func_ov062_0217f880();
            func_ov062_02183e88(func_ov062_02191760);
            break;
        case 1:
            sResult = 1;
            func_ov062_021932a8();
            func_ov062_02183e88(func_ov062_021914f4);
            break;
        case 2:
            func_ov062_021932a8();
            func_ov062_021940ac(NULL);
            func_ov062_021944f4(17, 0, TRUE, -1, 0);
            func_ov062_0217f880();
            func_ov062_02183e88(func_ov062_021917ac);
            break;
        case 3:
            sResult = 2;
            func_ov062_021932a8();
            func_ov062_02193240(9);
            func_ov062_02183e88(func_ov062_021914f4);
            break;
    }
}

static void func_ov062_02191760(void) {
    if (func_ov062_02194864() != 0) {
        return;
    }
    func_ov062_02193240(6);
    func_ov062_02194820();
    func_ov062_02183e88(func_ov062_0219178c);
}

static void func_ov062_0219178c(void) {
    if (func_ov062_02194878()) {
        return;
    }
    func_ov062_02183e88(func_ov062_021914f4);
}

static void func_ov062_021917ac(void) {
    switch (func_ov062_02194864()) {
        case 1:
            sResult = 3;
            func_ov062_02193240(6);
            break;
        case 0:
            sResult = 1;
            func_ov062_02193240(7);
            break;
        default:
            return;
    }
    func_ov062_02194820();
    func_ov062_02183e88(func_ov062_02191808);
}

static void func_ov062_02191808(void) {
    if (func_ov062_02194878()) {
        return;
    }
    if (sResult == 1) {
        func_ov062_02183e88(func_ov062_021914f4);
        return;
    }
    func_ov062_02193240(11);
    func_ov062_0217f868();
    sResult = 0;
    func_ov062_021940ac(func_ov062_02191674);
    func_ov062_02183e88(func_ov062_02191458);
}
