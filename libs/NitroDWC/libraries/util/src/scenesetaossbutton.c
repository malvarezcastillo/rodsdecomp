#include <util_private.h>

static u8 sSuccess;
static u16 sTimer;
static UtilTask *sTask;

static BOOL func_ov062_0218785c(void);
static void func_ov062_021878dc(void);
static void func_ov062_02187984(void);
static void func_ov062_021879d8(void);
static void func_ov062_02187a14(void);
static void func_ov062_02187a5c(void);
static void func_ov062_02187b30(void);
static void func_ov062_02187b68(void);
static void func_ov062_02187b6c(void);
static void func_ov062_02187bb8(void);
static void func_ov062_02187bf4(void);
static void func_ov062_02187c58(void);
static void func_ov062_02187d34(UtilTask *task, void *arg);
static void func_ov062_02187d50(void);
static void func_ov062_02187d7c(void);
static void func_ov062_02187d9c(void);
static void func_ov062_02187de8(void);

static BOOL func_ov062_0218785c(void) {
    return PAD_DetectFold() != 0;
}

void func_ov062_0218787c(void) {
    sTimer = 0;
    func_ov062_021878dc();
    func_ov062_021803dc();
    func_ov062_0217fd54(54, -1, 0);
    func_ov062_0217ff00(2);
    func_ov062_0217ff88(34);
    func_ov062_0217f4f4(0);
    func_ov062_021837f0();
    func_ov062_02193240(11);
    func_ov062_02183e88(func_ov062_02187984);
}

static void func_ov062_021878dc(void) {
    func_ov062_0217fec0("char/jbBgStep3.ncg.l", GX_LoadBG2Char);
    func_ov062_0217fec0("char/ybBgStep3.ncl.l", GX_LoadBGPltt);
    func_ov062_0217fec0("char/xb4Multi.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void func_ov062_02187984(void) {
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 1, GX_PLANEMASK_BG0, 8);
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02199530(1, GX_PLANEMASK_BG0);
    func_ov062_02199530(0, UTIL_SCENE_PLANES);
    func_ov062_02183e88(func_ov062_021879d8);
}

static void func_ov062_021879d8(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (func_ov062_02198a1c(0)) {
        return;
    }
    func_ov062_0217ff50(1);
    func_ov062_02183e88(func_ov062_02187a14);
}

static void func_ov062_02187a14(void) {
    if (func_ov062_0217f7f4() == -2) {
        return;
    }
    sTask = func_ov062_0219abe0(1, func_ov062_02187d34, NULL, UTIL_TASK_PRIORITY_UI);
    func_ov062_02183e88(func_ov062_02187a5c);
}

static void func_ov062_02187a5c(void) {
    func_ov062_02187b30();
    func_ov062_02187b68();
    func_ov062_02187b6c();
    switch (func_ov062_02183950()) {
        case 0:
            return;
        case 1:
            if (sTask == NULL) {
                return;
            }
            sSuccess = TRUE;
            func_ov062_0219aca8(1, sTask);
            sTask = NULL;
            func_ov062_02183e88(func_ov062_02187d9c);
            break;
        case 2:
            if (sTask == NULL) {
                return;
            }
            func_ov062_021932a8();
            func_ov062_021944f4(12, 1, TRUE, -1, 0);
            func_ov062_02193240(9);
            func_ov062_0217f880();
            func_ov062_0219aca8(1, sTask);
            sTask = NULL;
            func_ov062_02183e88(func_ov062_02187d50);
            break;
    }
}

static void func_ov062_02187b30(void) {
    if (func_ov062_02199d1c(PAD_BUTTON_B)) {
        func_ov062_0217f808(0);
        return;
    }
    if (func_ov062_0218785c()) {
        func_ov062_0217f808(0);
    }
}

static void func_ov062_02187b68(void) {}

static void func_ov062_02187b6c(void) {
    if (func_ov062_0217f7f4() != 0) {
        return;
    }
    if (sTask == NULL) {
        return;
    }
    func_ov062_0219ac88(1, sTask);
    sTask = NULL;
    func_ov062_0217f880();
    func_ov062_02183e88(func_ov062_02187de8);
}

static void func_ov062_02187bb8(void) {
    func_ov062_0217f880();
    if (sTask != NULL) {
        func_ov062_0219aca8(1, sTask);
    }
    func_ov062_02198c40(8);
    func_ov062_02183e88(func_ov062_02187bf4);
}

static void func_ov062_02187bf4(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    func_ov062_0217f7c4();
    if (!sSuccess) {
        func_ov062_02198a40(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    }
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02183e88(func_ov062_02187c58);
}

static void func_ov062_02187c58(void) {
    if (func_ov062_02198a1c(0)) {
        return;
    }
    if (!sSuccess && func_ov062_02198a1c(1)) {
        return;
    }
    if (!func_ov062_0217f83c()) {
        return;
    }
    func_ov062_02183900(sSuccess != 0);
    func_ov062_0217f5c4();
    func_ov062_0219918c(0);
    if (!sSuccess) {
        func_ov062_0217fe28();
        func_ov062_02199584(1, GX_PLANEMASK_BG0);
    }
    func_ov062_02199584(0, UTIL_SCENE_PLANES);
    if (!sSuccess) {
        func_ov062_02183e98(2, 1);
        func_ov062_02183e88(func_ov062_0218fc10);
    } else {
        func_ov062_02183e98(0, 0);
        func_ov062_02183e88(func_ov062_02187e18);
    }
}

static void func_ov062_02187d34(UtilTask *task, void *arg) {
    func_ov062_02199a6c();
    func_ov062_0219ab30(0);
    func_ov062_02187b30();
    func_ov062_02187b6c();
}

static void func_ov062_02187d50(void) {
    if (func_ov062_02194864() != 0) {
        return;
    }
    func_ov062_02193240(6);
    func_ov062_02194820();
    func_ov062_02183e88(func_ov062_02187d7c);
}

static void func_ov062_02187d7c(void) {
    if (func_ov062_02194878()) {
        return;
    }
    func_ov062_02183e88(func_ov062_02187bb8);
}

static void func_ov062_02187d9c(void) {
    func_ov062_02187b30();
    func_ov062_02187b68();
    func_ov062_02187b6c();
    sTimer++;
    if (sTimer < 1080) {
        return;
    }
    func_ov062_021932a8();
    func_ov062_02183e88(func_ov062_02187bb8);
}

static void func_ov062_02187de8(void) {
    func_ov062_021932a8();
    func_ov062_02193240(7);
    sSuccess = FALSE;
    func_ov062_02183e88(func_ov062_02187bb8);
}
