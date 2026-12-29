#include <util_private.h>

static const u8 sColors[] = {1, 2, 3};
static const UtilPoint sIconPos = {224, 132};
static u8 sChosen;
static u8 sSelection;
static const UtilRect sFocus[] = {{6, 34, 234, 54}, {6, 78, 234, 98}, {6, 122, 234, 142}};
static const UtilRect sButtons[] = {{8, 36, 248, 68}, {8, 80, 248, 112}, {8, 124, 248, 156}};
static void *sPalette;
static GXOamAttr *sIcon;

static void func_ov062_02185aec(void);
static void func_ov062_02185c88(void);
static void func_ov062_02185cdc(void);
static void func_ov062_02185d18(void);
static void func_ov062_02185d40(void);
static void func_ov062_02185d54(void);
static void func_ov062_02185e48(void);
static void func_ov062_02185e4c(void);
static void func_ov062_02185ef0(void);
static void func_ov062_02185f10(void);
static void func_ov062_02185f74(void);
static void func_ov062_02186080(int direction);
static void func_ov062_02186110(void);

void func_ov062_02185a24(void) {
    sChosen = FALSE;
    func_ov062_02185aec();
    func_ov062_02180380(16);
    func_ov062_02193d7c(3);
    func_ov062_0217fd54(57, -1, 0);
    sIcon = func_ov062_0219880c(0, 91);
    G2_SetOBJPosition(sIcon, sIconPos.x, sIconPos.y);
    G2_SetOBJPriority(sIcon, 3);
    func_ov062_021801c4(sFocus[sSelection].left, sFocus[sSelection].right, sFocus[sSelection].top,
                        sFocus[sSelection].bottom);
    func_ov062_02183e88(func_ov062_02185c88);
}

static void func_ov062_02185aec(void) {
    char normal[] = "char/ybBgOption.ncl.l";
    char selected[] = "char/ybBgOption1.ncl.l";
    DWCWiFiInfo info;
    u8 *src, *dest;
    int i;
    u8 *palette;

    func_ov062_0217fec0("char/jbBgOption.ncg.l", GX_LoadBG2Char);
    func_ov062_0217fec0("char/jb5OptMenu.nsc.l", GX_LoadBG2Scr);
    sPalette = func_ov062_02197fe4(func_ov062_0217fe60(selected), NULL, 4);
    palette = func_ov062_02197fe4(func_ov062_0217fe60(normal), NULL, 4);
    DWCi_BM_GetWiFiInfo(&info);
    if (!info.attestedUserId) {
        src = palette + 6 * 32;
        dest = palette + 2 * 32;
        for (i = 0; i < 2; i++) {
            MI_CpuCopy8(src, dest, 32);
            src += 32;
            dest += 32;
        }
    }
    DC_FlushRange(palette, HW_BG_PLTT_SIZE);
    GX_LoadBGPltt(palette, 0, HW_BG_PLTT_SIZE);
    func_ov062_021980d8(palette);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void func_ov062_02185c88(void) {
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 1, GX_PLANEMASK_BG0, 8);
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ), 8);
    func_ov062_02199530(1, GX_PLANEMASK_BG0);
    func_ov062_02199530(0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ));
    func_ov062_02183e88(func_ov062_02185cdc);
}

static void func_ov062_02185cdc(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (func_ov062_02198a1c(0)) {
        return;
    }
    func_ov062_0217ff50(0);
    func_ov062_02183e88(func_ov062_02185d18);
}

static void func_ov062_02185d18(void) {
    if (func_ov062_0217f7f4() == -2) {
        return;
    }
    func_ov062_0217f868();
    func_ov062_02183e88(func_ov062_02185d40);
}

static void func_ov062_02185d40(void) {
    func_ov062_02185d54();
    func_ov062_02185e48();
    func_ov062_02185e4c();
}

static void func_ov062_02185d54(void) {
    unsigned i;

    for (i = 0; i < sizeof(sButtons) / sizeof(sButtons[0]); i++) {
        if (func_ov062_02199e64(&sButtons[i])) {
            func_ov062_0217f808(1);
            sSelection = i;
            func_ov062_021801c4(sFocus[sSelection].left, sFocus[sSelection].right, sFocus[sSelection].top,
                                sFocus[sSelection].bottom);
            return;
        }
    }
    if (func_ov062_02199d1c(PAD_BUTTON_A)) {
        func_ov062_0217f808(1);
        return;
    }
    if (func_ov062_02199d1c(PAD_BUTTON_B)) {
        func_ov062_0217f808(0);
        return;
    }
    if (func_ov062_02199d5c(PAD_KEY_UP)) {
        func_ov062_02186080(1);
        return;
    }
    if (func_ov062_02199d5c(PAD_KEY_DOWN)) {
        func_ov062_02186080(3);
        return;
    }
}

static void func_ov062_02185e48(void) {}

static void func_ov062_02185e4c(void) {
    DWCWiFiInfo info;

    switch (func_ov062_0217f7f4()) {
        case 0:
            func_ov062_02193240(7);
            break;
        case 1:
            DWCi_BM_GetWiFiInfo(&info);
            if (sSelection != 0 && !info.attestedUserId) {
                func_ov062_02193240(9);
                func_ov062_0217f828(-1);
                return;
            }
            func_ov062_02193240(6);
            func_ov062_02186110();
            sChosen = TRUE;
            break;
        default:
            return;
    }
    func_ov062_02183e88(func_ov062_02185ef0);
}

static void func_ov062_02185ef0(void) {
    func_ov062_0217f880();
    func_ov062_02198c40(8);
    func_ov062_02183e88(func_ov062_02185f10);
}

static void func_ov062_02185f10(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (sChosen) {
        func_ov062_0217f7c4();
    }
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ), 8);
    func_ov062_02183e88(func_ov062_02185f74);
}

static void func_ov062_02185f74(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (func_ov062_02198a1c(0)) {
        return;
    }
    if (!func_ov062_0217f83c()) {
        return;
    }
    func_ov062_0219a420(sIcon);
    func_ov062_021802b4();
    func_ov062_0217fe28();
    func_ov062_021980d8(sPalette);
    func_ov062_02199584(1, GX_PLANEMASK_BG0);
    func_ov062_02199584(0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ));
    if (!sChosen) {
        func_ov062_02183e98(0, 0);
        func_ov062_02183e88(func_ov062_021849ec);
        return;
    }
    switch (sSelection) {
        case 0:
            func_ov062_02183e98(0, 1);
            func_ov062_02183e88(func_ov062_02185574);
            break;
        case 1:
            func_ov062_02183e98(0, 1);
            func_ov062_02183e88(func_ov062_02184f64);
            break;
        case 2:
            func_ov062_02183e98(0, 1);
            func_ov062_02183e88(func_ov062_021867f0);
            break;
    }
}

static void func_ov062_02186080(int direction) {
    if (direction == 1) {
        sSelection = FX_ModS32(sSelection + 2, 3);
    } else {
        sSelection = FX_ModS32(sSelection + 1, 3);
    }
    func_ov062_02193240(8);
    func_ov062_021801c4(sFocus[sSelection].left, sFocus[sSelection].right, sFocus[sSelection].top,
                        sFocus[sSelection].bottom);
}

static void func_ov062_02186110(void) {
    func_ov062_021919c0(sPalette, sColors[sSelection], sColors[sSelection]);
}
