#include <util_private.h>

static void func_ov062_021855a8(void);
static void func_ov062_02185628(void);
static void func_ov062_0218582c(void);
static void func_ov062_02185880(void);
static void func_ov062_021858bc(void);
static void func_ov062_021858e4(void);
static void func_ov062_021858f8(void);
static void func_ov062_02185918(void);
static void func_ov062_0218591c(void);
static void func_ov062_02185944(void);
static void func_ov062_02185964(void);
static void func_ov062_021859b4(void);

void func_ov062_02185574(void) {
    func_ov062_021855a8();
    func_ov062_02180380(17);
    func_ov062_0217fd54(58, -1, 0);
    func_ov062_02185628();
    func_ov062_02183e88(func_ov062_0218582c);
}

static void func_ov062_021855a8(void) {
    func_ov062_0217fec0("char/jb5Info.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void func_ov062_02185628(void) {
    UtilCanvas *canvas = func_ov062_02198f28(0, 0);
    DWCWiFiInfo info;
    u32 groups[4];
    u16 text[20];
    u8 ascii[20];
    u8 mac[6];
    u64 id;
    int i;

    OS_GetMacAddress(mac);
    OS_SNPrintf((char *)ascii, sizeof(ascii), "%02X-%02X-%02X-%02X-%02X-%02X", mac[0], mac[1], mac[2], mac[3], mac[4],
                mac[5]);
    func_ov062_0219a728(text, ascii, 20);
    func_ov062_02199348(canvas, 8, 64, 240, 28, 2, NNS_G2D_HORIZONTALALIGN_CENTER | NNS_G2D_VERTICALALIGN_MIDDLE, text);

    DWCi_BM_GetWiFiInfo(&info);
    id = info.attestedUserId;
    if (id != 0) {
        groups[3] = (id % 10) * 1000;
        id /= 10;
        for (i = 0; i < 3; i++) {
            groups[2 - i] = id % 10000;
            id /= 10000;
        }
        OS_SNPrintf((char *)ascii, sizeof(ascii), "%04d-%04d-%04d-%04d", groups[0], groups[1], groups[2], groups[3]);
        func_ov062_0219a728(text, ascii, 20);
    } else {
        OS_SNPrintf((char *)ascii, sizeof(ascii), "-------------------");
        func_ov062_0219a728(text, ascii, 20);
    }
    func_ov062_02199348(canvas, 8, 120, 240, 28, 2, NNS_G2D_HORIZONTALALIGN_CENTER | NNS_G2D_VERTICALALIGN_MIDDLE,
                        text);
    func_ov062_021994b4(canvas);
}

static void func_ov062_0218582c(void) {
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 1, GX_PLANEMASK_BG0, 8);
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02199530(1, GX_PLANEMASK_BG0);
    func_ov062_02199530(0, UTIL_SCENE_PLANES);
    func_ov062_02183e88(func_ov062_02185880);
}

static void func_ov062_02185880(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (func_ov062_02198a1c(0)) {
        return;
    }
    func_ov062_0217ff50(2);
    func_ov062_02183e88(func_ov062_021858bc);
}

static void func_ov062_021858bc(void) {
    if (func_ov062_0217f7f4() == -2) {
        return;
    }
    func_ov062_0217f868();
    func_ov062_02183e88(func_ov062_021858e4);
}

static void func_ov062_021858e4(void) {
    func_ov062_021858f8();
    func_ov062_02185918();
    func_ov062_0218591c();
}

static void func_ov062_021858f8(void) {
    if (func_ov062_02199d1c(PAD_BUTTON_B)) {
        func_ov062_0217f808(0);
    }
}

static void func_ov062_02185918(void) {}

static void func_ov062_0218591c(void) {
    if (func_ov062_0217f7f4() != 0) {
        return;
    }
    func_ov062_02193240(7);
    func_ov062_02183e88(func_ov062_02185944);
}

static void func_ov062_02185944(void) {
    func_ov062_0217f880();
    func_ov062_02198c40(8);
    func_ov062_02183e88(func_ov062_02185964);
}

static void func_ov062_02185964(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    func_ov062_0217f7c4();
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02183e88(func_ov062_021859b4);
}

static void func_ov062_021859b4(void) {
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
    func_ov062_02183e98(0, 1);
    func_ov062_02183e88(func_ov062_02185a24);
}
