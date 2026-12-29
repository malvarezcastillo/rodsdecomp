#include <util_private.h>

#include <util/dwc_utility.h>

typedef struct WayNavigation {
    s8 next[2][4][4];
    // The per-language index starts on the next word in the original tables.
    u8 padding[2];
    s8 digitIndex[7];
} WayNavigation;

static const WayNavigation sNavigation = {{{{-1, -2, -1, -2}, {3, 0, 3, 0}, {-1, -1, -1, -1}, {1, 0, 1, 0}},
                                           {{-1, -2, -1, -2}, {3, 0, 2, 0}, {1, 0, 3, 0}, {2, 0, 1, 0}}},
                                          {0},
                                          {3, -1, -1, -1, -1, -1, 6}};
static const UtilRect sFocus[][4] = {{{6, 30, 234, 78}, {6, 98, 112, 146}, {0, 0, 0, 0}, {128, 98, 234, 146}},
                                     {{6, 30, 234, 78}, {6, 98, 86, 146}, {102, 98, 182, 146}, {198, 98, 234, 146}}};
static const UtilRect sButtons[][4] = {
    {{8, 32, 248, 92}, {8, 100, 126, 160}, {0, 0, 0, 0}, {131, 100, 248, 160}},
    {{8, 32, 248, 92}, {8, 100, 100, 160}, {104, 100, 196, 160}, {200, 100, 248, 160}}};
static u8 sChosen;
static s8 sPrevious;
static s8 sSelection;
static void *sPalette;

static void func_ov062_0218fd34(void);
static void func_ov062_0218fe20(void);
static void func_ov062_0218fe74(void);
static void func_ov062_0218feb0(void);
static void func_ov062_0218fed8(void);
static void func_ov062_0218feec(void);
static void func_ov062_02190070(void);
static void func_ov062_02190074(void);
static void func_ov062_021900c8(void);
static void func_ov062_021900e8(void);
static void func_ov062_0219014c(void);
static void func_ov062_0219027c(int direction);
static void func_ov062_02190370(void);

void func_ov062_0218fc10(void) {
    UtilSetting *current = func_ov062_02192638();

    sChosen = FALSE;
    if (sPrevious == 0) {
        sPrevious = 1;
    }
    if (func_ov062_02183f10() != DWC_LANGUAGE_JAPANESE) {
        if (sSelection == 2) {
            sSelection = 0;
        }
        if (sPrevious == 2) {
            sPrevious = 1;
        }
    }
    func_ov062_0218fd34();
    func_ov062_021803dc();
    func_ov062_0217fd54(50, sNavigation.digitIndex[func_ov062_02183f10()], current->slot + 1);
    func_ov062_0217ff00(1);
    func_ov062_021801c4(sFocus[func_ov062_02183f38(DWC_UTIL_FLAG1_RAKU)][sSelection].left,
                        sFocus[func_ov062_02183f38(DWC_UTIL_FLAG1_RAKU)][sSelection].right,
                        sFocus[func_ov062_02183f38(DWC_UTIL_FLAG1_RAKU)][sSelection].top,
                        sFocus[func_ov062_02183f38(DWC_UTIL_FLAG1_RAKU)][sSelection].bottom);
    func_ov062_02183e88(func_ov062_0218fe20);
}

static void func_ov062_0218fd34(void) {
    char selected[] = "char/ybBgStep21.ncl.l";

    func_ov062_0217fec0("char/jbBgStep2.ncg.l", GX_LoadBG2Char);
    func_ov062_0217fec0("char/ybBgStep2.ncl.l", GX_LoadBGPltt);
    func_ov062_0217fec0("char/jb3Way.nsc.l", GX_LoadBG2Scr);
    sPalette = func_ov062_02197fe4(func_ov062_0217fe60(selected), NULL, 4);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void func_ov062_0218fe20(void) {
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 1, GX_PLANEMASK_BG0, 8);
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ), 8);
    func_ov062_02199530(1, GX_PLANEMASK_BG0);
    func_ov062_02199530(0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ));
    func_ov062_02183e88(func_ov062_0218fe74);
}

static void func_ov062_0218fe74(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (func_ov062_02198a1c(0)) {
        return;
    }
    func_ov062_0217ff50(0);
    func_ov062_02183e88(func_ov062_0218feb0);
}

static void func_ov062_0218feb0(void) {
    if (func_ov062_0217f7f4() == -2) {
        return;
    }
    func_ov062_0217f868();
    func_ov062_02183e88(func_ov062_0218fed8);
}

static void func_ov062_0218fed8(void) {
    func_ov062_0218feec();
    func_ov062_02190070();
    func_ov062_02190074();
}

static void func_ov062_0218feec(void) {
    unsigned i;

    for (i = 0; i < 4; i++) {
        if (func_ov062_02199e64(&sButtons[func_ov062_02183f38(DWC_UTIL_FLAG1_RAKU)][i])) {
            func_ov062_0217f808(1);
            sSelection = i;
            func_ov062_021801c4(sFocus[func_ov062_02183f38(DWC_UTIL_FLAG1_RAKU)][sSelection].left,
                                sFocus[func_ov062_02183f38(DWC_UTIL_FLAG1_RAKU)][sSelection].right,
                                sFocus[func_ov062_02183f38(DWC_UTIL_FLAG1_RAKU)][sSelection].top,
                                sFocus[func_ov062_02183f38(DWC_UTIL_FLAG1_RAKU)][sSelection].bottom);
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
        func_ov062_0219027c(1);
        return;
    }
    if (func_ov062_02199d5c(PAD_KEY_DOWN)) {
        func_ov062_0219027c(3);
        return;
    }
    if (func_ov062_02199d5c(PAD_KEY_LEFT)) {
        func_ov062_0219027c(0);
        return;
    }
    if (func_ov062_02199d5c(PAD_KEY_RIGHT)) {
        func_ov062_0219027c(2);
        return;
    }
}

static void func_ov062_02190070(void) {}

static void func_ov062_02190074(void) {
    switch (func_ov062_0217f7f4()) {
        case 0:
            func_ov062_02193240(7);
            break;
        case 1:
            func_ov062_02193240(6);
            func_ov062_02190370();
            sChosen = TRUE;
            break;
        default:
            return;
    }
    func_ov062_02183e88(func_ov062_021900c8);
}

static void func_ov062_021900c8(void) {
    func_ov062_0217f880();
    func_ov062_02198c40(8);
    func_ov062_02183e88(func_ov062_021900e8);
}

static void func_ov062_021900e8(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (sChosen) {
        func_ov062_0217f7c4();
    }
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ), 8);
    func_ov062_02183e88(func_ov062_0219014c);
}

static void func_ov062_0219014c(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (func_ov062_02198a1c(0)) {
        return;
    }
    if (!func_ov062_0217f83c()) {
        return;
    }
    func_ov062_021802b4();
    func_ov062_0217fe28();
    func_ov062_021980d8(sPalette);
    func_ov062_02199584(1, GX_PLANEMASK_BG0);
    func_ov062_02199584(0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ));
    if (!sChosen) {
        func_ov062_02183e98(2, 0);
        func_ov062_02183e88(func_ov062_0218eed0);
        return;
    }
    switch (sSelection) {
        case 0:
            func_ov062_02183e98(2, 1);
            func_ov062_02183e88(func_ov062_0218e9ec);
            break;
        case 1:
            func_ov062_02183e98(2, 1);
            func_ov062_02183e88(func_ov062_0218787c);
            break;
        case 2:
            func_ov062_02183e98(2, 1);
            func_ov062_02183e88(func_ov062_0218e578);
            break;
        case 3:
            func_ov062_02183e98(2, 0);
            func_ov062_02183ed4(0, 0);
            func_ov062_0218d8b8(TRUE);
            func_ov062_02183e88(func_ov062_0218b3ec);
            break;
    }
}

static void func_ov062_0219027c(int direction) {
    int current = sSelection;
    int next = sNavigation.next[func_ov062_02183f38(DWC_UTIL_FLAG1_RAKU)][current][direction];

    if (next == -1) {
        return;
    }
    if (next == 0) {
        sPrevious = current;
    }
    if (next == -2) {
        sSelection = sPrevious;
    } else {
        sSelection = next;
    }
    func_ov062_02193240(8);
    func_ov062_021801c4(sFocus[func_ov062_02183f38(DWC_UTIL_FLAG1_RAKU)][sSelection].left,
                        sFocus[func_ov062_02183f38(DWC_UTIL_FLAG1_RAKU)][sSelection].right,
                        sFocus[func_ov062_02183f38(DWC_UTIL_FLAG1_RAKU)][sSelection].top,
                        sFocus[func_ov062_02183f38(DWC_UTIL_FLAG1_RAKU)][sSelection].bottom);
}

static void func_ov062_02190370(void) {
    u8 colors[] = {1, 2, 3, 4};

    func_ov062_021919c0(sPalette, colors[sSelection], colors[sSelection]);
}
