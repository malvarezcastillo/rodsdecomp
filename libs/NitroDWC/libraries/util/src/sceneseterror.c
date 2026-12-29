#include <util_private.h>

static const u8 sFonts[] = {0, 1, 1, 1, 1, 1, 0};

static const struct {
    u16 x, y, width, height;
} sBox = {13, 60, 230, 94};

static const UtilPoint sPositions[] = {{98, 34}, {98, 34}, {61, 34}, {101, 34}, {108, 34}, {52, 34}, {78, 34}};
static int sError;

static void func_ov062_0218adcc(void);
static void func_ov062_0218ae4c(void);
static void func_ov062_0218b1c0(void);
static void func_ov062_0218b1f4(void);
static void func_ov062_0218b230(void);
static void func_ov062_0218b258(void);
static void func_ov062_0218b26c(void);
static void func_ov062_0218b28c(void);
static void func_ov062_0218b290(void);
static void func_ov062_0218b2b8(void);
static void func_ov062_0218b2d8(void);
static void func_ov062_0218b328(void);

void func_ov062_0218adb0(void) {
    func_ov062_0218adcc();
    func_ov062_0218ae4c();
    func_ov062_02183e88(func_ov062_0218b1c0);
}

static void func_ov062_0218adcc(void) {
    func_ov062_0217fec0("char/jb4Error.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void func_ov062_0218ae4c(void) {
    const u16 *text;
    UtilCanvas *canvas;
    int message;
    int x, y;
    u16 number[8];
    int mode;
    u8 ascii[8];

    func_ov062_02183ee8(NULL, &mode);
    if (sError >= -20099) {
        message = 0;
    } else if (sError >= -20100) {
        message = 2;
    } else if (sError >= -20101) {
        message = 19;
    } else if (sError >= -20107) {
        message = 2;
    } else if (sError >= -20108) {
        message = 18;
    } else if (sError >= -20109) {
        message = 2;
    } else if (sError >= -20110) {
        message = 3;
    } else if (sError >= -20999) {
        message = 2;
    } else if (sError >= -22999) {
        message = 0;
    } else if (sError >= -23999) {
        message = 19;
    } else if (sError >= -49999) {
        message = 0;
    } else if (sError >= -50002) {
        message = 7;
    } else if (sError >= -50003) {
        message = 5;
    } else if (sError >= -50098) {
        message = 0;
    } else if (sError >= -50099) {
        message = mode == 2 ? 5 : 7;
    } else if (sError >= -51098) {
        message = 0;
    } else if (sError >= -51099) {
        message = mode == 2 ? 5 : 8;
    } else if (sError >= -51102) {
        message = 9;
    } else if (sError >= -51103) {
        message = 5;
    } else if (sError >= -51199) {
        message = 0;
    } else if (sError >= -51299) {
        message = 20;
    } else if (sError >= -51302) {
        message = 21;
    } else if (sError >= -51303) {
        message = 4;
    } else if (sError >= -51999) {
        message = 0;
    } else if (sError >= -52002) {
        message = 10;
    } else if (sError >= -52003) {
        message = 22;
    } else if (sError >= -52099) {
        message = 0;
    } else if (sError >= -52103) {
        message = 11;
    } else if (sError >= -52199) {
        message = 0;
    } else if (sError >= -52203) {
        message = 11;
    } else if (sError >= -52299) {
        message = 0;
    } else if (sError >= -52399) {
        message = 2;
    } else if (sError >= -52999) {
        message = 0;
    } else if (sError >= -53299) {
        message = 2;
    } else {
        message = 0;
    }

    canvas = func_ov062_02198f28(0, sFonts[func_ov062_02183f10()]);
    text = func_ov062_0218407c(gUtilMessages, message);
    OS_SNPrintf((char *)ascii, sizeof(ascii), "%d", -sError);
    func_ov062_0219a728(number, ascii, 8);
    y = sPositions[func_ov062_02183f10()].y;
    x = sPositions[func_ov062_02183f10()].x;
    func_ov062_0219929c(canvas, x, y, 2, 10, number, 0);
    if (message) {
        func_ov062_02199348(canvas, sBox.x, sBox.y, sBox.width, sBox.height, 2, func_ov062_021800b8(), text);
    }
    func_ov062_021994b4(canvas);
}

static void func_ov062_0218b1c0(void) {
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02199530(0, UTIL_SCENE_PLANES);
    func_ov062_02183e88(func_ov062_0218b1f4);
}

static void func_ov062_0218b1f4(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (func_ov062_02198a1c(0)) {
        return;
    }
    func_ov062_0217ff50(4);
    func_ov062_02183e88(func_ov062_0218b230);
}

static void func_ov062_0218b230(void) {
    if (func_ov062_0217f7f4() == -2) {
        return;
    }
    func_ov062_0217f868();
    func_ov062_02183e88(func_ov062_0218b258);
}

static void func_ov062_0218b258(void) {
    func_ov062_0218b26c();
    func_ov062_0218b28c();
    func_ov062_0218b290();
}

static void func_ov062_0218b26c(void) {
    if (func_ov062_02199d1c(PAD_BUTTON_A)) {
        func_ov062_0217f808(0);
    }
}

static void func_ov062_0218b28c(void) {}

static void func_ov062_0218b290(void) {
    if (func_ov062_0217f7f4() != 0) {
        return;
    }
    func_ov062_02193240(6);
    func_ov062_02183e88(func_ov062_0218b2b8);
}

static void func_ov062_0218b2b8(void) {
    func_ov062_0217f880();
    func_ov062_02198c40(8);
    func_ov062_02183e88(func_ov062_0218b2d8);
}

static void func_ov062_0218b2d8(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    func_ov062_0217f7c4();
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02183e88(func_ov062_0218b328);
}

static void func_ov062_0218b328(void) {
    int mode;

    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (func_ov062_02198a1c(0)) {
        return;
    }
    if (!func_ov062_0217f83c()) {
        return;
    }
    func_ov062_0219918c(0);
    func_ov062_0217fe28();
    func_ov062_02199584(1, GX_PLANEMASK_BG0);
    func_ov062_02199584(0, UTIL_SCENE_PLANES);
    func_ov062_02183ee8(NULL, &mode);
    if (mode != 0) {
        func_ov062_02183e98(2, 1);
        func_ov062_02183e88(func_ov062_0218eed0);
    } else {
        func_ov062_02183e98(2, 0);
        func_ov062_02183ed4(0, 0);
        func_ov062_0218d8b8(FALSE);
        func_ov062_02183e88(func_ov062_0218b3ec);
    }
}

void func_ov062_0218b3dc(int error) {
    sError = error;
}
