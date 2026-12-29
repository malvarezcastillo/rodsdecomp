#include <util_private.h>

static u8 sResult;
static u16 sTimer;

static void func_ov062_0218ea54(void);
static void func_ov062_0218eafc(void);
static void func_ov062_0218eb50(void);
static void func_ov062_0218eb8c(void);
static void func_ov062_0218ebb4(void);
static void func_ov062_0218ebcc(void);
static void func_ov062_0218ecf4(void);
static void func_ov062_0218ed18(void);
static void func_ov062_0218ed1c(void);
static void func_ov062_0218ed48(void);
static void func_ov062_0218ed68(void);
static void func_ov062_0218edb8(void);
static void func_ov062_0218ee84(void);
static void func_ov062_0218eeb0(void);

void func_ov062_0218e9ec(void) {
    sTimer = 0;
    sResult = 0;
    func_ov062_0218ea54();
    func_ov062_0217fd54(51, -1, 0);
    func_ov062_021803dc();
    func_ov062_0217ff00(2);
    func_ov062_0217ff88(51);
    func_ov062_0217f4f4(0);
    func_ov062_02192148();
    func_ov062_021921b0();
    func_ov062_02193240(10);
    func_ov062_02183e88(func_ov062_0218eafc);
}

static void func_ov062_0218ea54(void) {
    func_ov062_0217fec0("char/jbBgStep3.ncg.l", GX_LoadBG2Char);
    func_ov062_0217fec0("char/ybBgStep3.ncl.l", GX_LoadBGPltt);
    func_ov062_0217fec0("char/xb4Multi.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void func_ov062_0218eafc(void) {
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 1, GX_PLANEMASK_BG0, 8);
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02199530(1, GX_PLANEMASK_BG0);
    func_ov062_02199530(0, UTIL_SCENE_PLANES);
    func_ov062_02183e88(func_ov062_0218eb50);
}

static void func_ov062_0218eb50(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (func_ov062_02198a1c(0)) {
        return;
    }
    func_ov062_0217ff50(1);
    func_ov062_02183e88(func_ov062_0218eb8c);
}

static void func_ov062_0218eb8c(void) {
    if (func_ov062_0217f7f4() == -2) {
        return;
    }
    func_ov062_0217f868();
    func_ov062_02183e88(func_ov062_0218ebb4);
}

static void func_ov062_0218ebb4(void) {
    func_ov062_0218ecf4();
    func_ov062_0218ed18();
    func_ov062_0218ed1c();
    func_ov062_0218ebcc();
}

static void func_ov062_0218ebcc(void) {
    UtilAccessPoint *list;
    int count, i;

    sTimer++;
    if (sTimer < 300) {
        return;
    }
    func_ov062_021932a8();
    count = func_ov062_0219234c(&list);
    if (count == 0) {
        sResult = 2;
        func_ov062_021944f4(15, 1, TRUE, -1, 0);
        func_ov062_02193240(18);
        func_ov062_0217f880();
        func_ov062_02183e88(func_ov062_0218ee84);
        return;
    }
    for (i = 0; i < count; i++) {
        if (list[i].security != 2) {
            break;
        }
    }
    if (i == count) {
        sResult = 3;
        func_ov062_021944f4(14, 1, TRUE, -1, 0);
        func_ov062_02193240(18);
        func_ov062_0217f880();
        func_ov062_02183e88(func_ov062_0218ee84);
        return;
    }
    sResult = 1;
    func_ov062_02193240(15);
    func_ov062_02183e88(func_ov062_0218ed48);
}

static void func_ov062_0218ecf4(void) {
    if (func_ov062_02199d1c(PAD_BUTTON_B)) {
        func_ov062_021932a8();
        func_ov062_0217f808(0);
    }
}

static void func_ov062_0218ed18(void) {}

static void func_ov062_0218ed1c(void) {
    if (func_ov062_0217f7f4() != 0) {
        return;
    }
    func_ov062_021932a8();
    func_ov062_02193240(7);
    func_ov062_02183e88(func_ov062_0218ed48);
}

static void func_ov062_0218ed48(void) {
    func_ov062_0217f880();
    func_ov062_02198c40(8);
    func_ov062_02183e88(func_ov062_0218ed68);
}

static void func_ov062_0218ed68(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    func_ov062_0217f7c4();
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02183e88(func_ov062_0218edb8);
}

static void func_ov062_0218edb8(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (func_ov062_02198a1c(0)) {
        return;
    }
    if (!func_ov062_0217f83c()) {
        return;
    }
    while (!func_ov062_021922b0()) {
    }
    func_ov062_0217f5c4();
    func_ov062_0219918c(0);
    func_ov062_0217fe28();
    func_ov062_02199584(1, GX_PLANEMASK_BG0);
    func_ov062_02199584(0, UTIL_SCENE_PLANES);
    if (sResult != 1) {
        func_ov062_0219217c();
        func_ov062_02192a5c(func_ov062_02192638()->slot);
        func_ov062_02183e98(2, 1);
        func_ov062_02183e88(func_ov062_0218fc10);
    } else {
        func_ov062_02183e98(0, 1);
        func_ov062_02183ed4(0, 0);
        func_ov062_02183e88(func_ov062_0218800c);
    }
}

static void func_ov062_0218ee84(void) {
    if (func_ov062_02194864() != 0) {
        return;
    }
    func_ov062_02193240(6);
    func_ov062_02194820();
    func_ov062_02183e88(func_ov062_0218eeb0);
}

static void func_ov062_0218eeb0(void) {
    if (func_ov062_02194878()) {
        return;
    }
    func_ov062_02183e88(func_ov062_0218ed48);
}
