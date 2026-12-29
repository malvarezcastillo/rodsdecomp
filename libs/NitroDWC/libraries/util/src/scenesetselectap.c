#include <util_private.h>

#include <util/dwc_utility.h>

typedef struct SelectApWork {
    void *palette;
    UtilCell *slots[3];
    UtilCell *erase[3];
    u8 column;
    u8 action;
} SelectApWork; // size: 0x20

static const UtilPoint sPositions[] = {{8, 48}, {90, 48}, {172, 48}, {12, 88}, {94, 88}, {176, 88}};
static const UtilRect sButtons[] = {{8, 32, 84, 86},  {90, 32, 166, 86},  {172, 32, 248, 86}, {8, 120, 248, 160},
                                    {8, 84, 84, 112}, {90, 84, 166, 112}, {172, 84, 248, 112}};
static const UtilRect sFocus[] = {{6, 30, 70, 72},  {88, 30, 152, 72},  {170, 30, 234, 72}, {6, 118, 234, 146},
                                  {9, 84, 67, 112}, {91, 84, 149, 112}, {173, 84, 231, 112}};
static SelectApWork *sMenu;
static u8 sSelection;
static const u8 sSlotCells[] = {19, 20, 18, 86};
static const s8 sDigitIndex[] = {3, 45, 39, 29, 50, 48, 6};

static void func_ov062_0218ef30(void);
static void func_ov062_0218f040(void);
static void func_ov062_0218f148(void);
static void func_ov062_0218f19c(void);
static void func_ov062_0218f1d8(void);
static void func_ov062_0218f20c(void);
static void func_ov062_0218f220(void);
static void func_ov062_0218f314(void);
static void func_ov062_0218f318(void);
static void func_ov062_0218f44c(void);
static void func_ov062_0218f488(void);
static void func_ov062_0218f50c(void);
static void func_ov062_0218f6b0(void);
static void func_ov062_0218f72c(int direction);
static void func_ov062_0218f920(void);
static void func_ov062_0218f9b0(void);
static void func_ov062_0218fb1c(void);
static void func_ov062_0218fb40(void);

void func_ov062_0218eed0(void) {
    sMenu = func_ov062_02199914(sizeof(SelectApWork), 4);
    sMenu->action = 0;
    func_ov062_0218ef30();
    func_ov062_02180380(1);
    func_ov062_0217fd54(47, -1, 0);
    func_ov062_0217ff00(0);
    func_ov062_0218f040();
    func_ov062_0218f6b0();
    func_ov062_02183e88(func_ov062_0218f148);
}

static void func_ov062_0218ef30(void) {
    char selected[] = "char/ybBgStep11.ncl.l";

    func_ov062_0217fec0("char/ybObjWay.ncl.l", GX_LoadOBJPltt);
    func_ov062_0217fec0("char/jbBgStep1.ncg.l", GX_LoadBG2Char);
    func_ov062_0217fec0("char/jbBgStep1.ncl.l", GX_LoadBGPltt);
    func_ov062_0217fec0("char/jb2Ap.nsc.l", GX_LoadBG2Scr);
    sMenu->palette = func_ov062_02197fe4(func_ov062_0217fe60(selected), NULL, 4);
    func_ov062_02199530(1, GX_PLANEMASK_OBJ);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void func_ov062_0218f040(void) {
    int state;
    int i;

    for (i = 0; i < 3; i++) {
        state = func_ov062_02192a44(i);
        if (state == 0xff) {
            state = 3;
        } else {
            int erase = i + 3;

            sMenu->erase[i] = func_ov062_02198838(0, 17, TRUE);
            func_ov062_021985a0(sMenu->erase[i], -1, sPositions[erase].x, sPositions[erase].y);
            func_ov062_02198690(sMenu->erase[i], -1, 3);
        }
        sMenu->slots[i] = func_ov062_02198838(0, sSlotCells[state], TRUE);
        func_ov062_021985a0(sMenu->slots[i], -1, sPositions[i].x, sPositions[i].y);
        func_ov062_02198690(sMenu->slots[i], -1, 3);
    }
}

static void func_ov062_0218f148(void) {
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 1, GX_PLANEMASK_BG0, 8);
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ), 8);
    func_ov062_02199530(1, GX_PLANEMASK_BG0);
    func_ov062_02199530(0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ));
    func_ov062_02183e88(func_ov062_0218f19c);
}

static void func_ov062_0218f19c(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (func_ov062_02198a1c(0)) {
        return;
    }
    func_ov062_0217ff50(0);
    func_ov062_02183e88(func_ov062_0218f1d8);
}

static void func_ov062_0218f1d8(void) {
    if (func_ov062_0217f7f4() == -2) {
        return;
    }
    if (func_ov062_02193930() == TRUE) {
        return;
    }
    func_ov062_0217f868();
    func_ov062_02183e88(func_ov062_0218f20c);
}

static void func_ov062_0218f20c(void) {
    func_ov062_0218f220();
    func_ov062_0218f314();
    func_ov062_0218f318();
}

static void func_ov062_0218f220(void) {
    unsigned i;

    for (i = 0; i < 7; i++) {
        if (func_ov062_02199e64(&sButtons[i])) {
            func_ov062_0217f808(1);
            sSelection = i;
            func_ov062_0218f6b0();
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
        func_ov062_0218f72c(1);
        return;
    }
    if (func_ov062_02199d5c(PAD_KEY_DOWN)) {
        func_ov062_0218f72c(3);
        return;
    }
    if (func_ov062_02199d5c(PAD_KEY_LEFT)) {
        func_ov062_0218f72c(0);
        return;
    }
    if (func_ov062_02199d5c(PAD_KEY_RIGHT)) {
        func_ov062_0218f72c(2);
        return;
    }
}

static void func_ov062_0218f314(void) {}

static void func_ov062_0218f318(void) {
    int slot;

    switch (func_ov062_0217f7f4()) {
        case 0:
            switch (func_ov062_02183f20()) {
                case DWC_UTIL_FLAG0_TOP:
                    func_ov062_02193240(7);
                    sMenu->action = 2;
                    break;
                case DWC_UTIL_FLAG0_SETTING:
                    func_ov062_0217f880();
                    func_ov062_02183e88(func_ov062_021846ac);
                    return;
            }
            break;
        case 1:
            sMenu->action = 1;
            if (sSelection >= 4) {
                slot = sSelection - 4;
                if (func_ov062_02192a44(slot) == 0xff) {
                    func_ov062_02193240(9);
                    func_ov062_0217f828(-1);
                    return;
                }
                func_ov062_02193240(6);
                func_ov062_021944f4(70, 0, TRUE, sDigitIndex[func_ov062_02183f10()], slot + 1);
                func_ov062_0218f920();
                func_ov062_0217f880();
                func_ov062_02183e88(func_ov062_0218f9b0);
                return;
            }
            if (sSelection <= 2) {
                func_ov062_02192a5c(sSelection);
            }
            func_ov062_02193240(6);
            func_ov062_0218fb40();
            break;
        default:
            return;
    }
    func_ov062_02183e88(func_ov062_0218f44c);
}

static void func_ov062_0218f44c(void) {
    if (sMenu->action == 2) {
        func_ov062_02193828();
    }
    func_ov062_0217f880();
    func_ov062_02198c40(8);
    func_ov062_02183e88(func_ov062_0218f488);
}

static void func_ov062_0218f488(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (sMenu->action == 1 && (sSelection == 3 || func_ov062_02192638()->profile.state != 0xff)) {
        func_ov062_0217f7c4();
    }
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ), 8);
    func_ov062_02183e88(func_ov062_0218f50c);
}

static void func_ov062_0218f50c(void) {
    unsigned i;

    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (func_ov062_02198a1c(0)) {
        return;
    }
    if (!func_ov062_02193d50()) {
        return;
    }
    if (!func_ov062_0217f83c()) {
        return;
    }
    for (i = 0; i < 3; i++) {
        if (sMenu->slots[i] != NULL) {
            func_ov062_021983e8(sMenu->slots[i]);
        }
    }
    for (i = 0; i < 3; i++) {
        if (sMenu->erase[i] != NULL) {
            func_ov062_021983e8(sMenu->erase[i]);
        }
    }
    func_ov062_021802b4();
    func_ov062_0217fe28();
    func_ov062_021980d8(sMenu->palette);
    func_ov062_0217fec0("char/ybObjMain.ncl.l", GX_LoadOBJPltt);
    func_ov062_02199584(1, GX_PLANEMASK_BG0);
    func_ov062_02199584(0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ));
    if (sMenu->action == 2) {
        func_ov062_02183e98(0, 0);
        func_ov062_02183e88(func_ov062_021849ec);
    } else {
        switch (sSelection) {
            case 0:
            case 1:
            case 2:
                func_ov062_02183e98(2, 0);
                if (func_ov062_02192638()->profile.state == 0xff) {
                    func_ov062_02183e88(func_ov062_0218fc10);
                } else {
                    func_ov062_02183ed4(0, 0);
                    func_ov062_0218d8b8(FALSE);
                    func_ov062_02183e88(func_ov062_0218b3ec);
                }
                break;
            case 3:
                func_ov062_02183e98(2, 1);
                func_ov062_02183e88(func_ov062_02190ee8);
                break;
        }
    }
    func_ov062_02199938(&sMenu);
}

static void func_ov062_0218f6b0(void) {
    if (sSelection < 4) {
        func_ov062_021801c4(sFocus[sSelection].left, sFocus[sSelection].right, sFocus[sSelection].top,
                            sFocus[sSelection].bottom);
    } else {
        func_ov062_02180108(0, sFocus[sSelection].left, sFocus[sSelection].right, sFocus[sSelection].top);
    }
}

static void func_ov062_0218f72c(int direction) {
    BOOL moved = TRUE;

    switch (sSelection) {
        case 0:
            sMenu->column = 0;
            if (direction == 0) {
                sSelection = 2;
            } else if (direction == 2) {
                sSelection = 1;
            } else if (direction == 1) {
                sSelection = 3;
            } else {
                sSelection = 4;
            }
            break;
        case 1:
            sMenu->column = 1;
            if (direction == 0) {
                sSelection = 0;
            } else if (direction == 2) {
                sSelection = 2;
            } else if (direction == 1) {
                sSelection = 3;
            } else {
                sSelection = 5;
            }
            break;
        case 2:
            sMenu->column = 2;
            if (direction == 0) {
                sSelection = 1;
            } else if (direction == 2) {
                sSelection = 0;
            } else if (direction == 1) {
                sSelection = 3;
            } else {
                sSelection = 6;
            }
            break;
        case 3: {
            int column = sMenu->column;
            int erase = column + 4;

            if (direction == 1) {
                sSelection = erase;
            } else if (direction == 3) {
                sSelection = column;
            } else {
                moved = FALSE;
            }
            break;
        }
        case 4:
            sMenu->column = 0;
            if (direction == 0) {
                sSelection = 6;
            } else if (direction == 2) {
                sSelection = 5;
            } else if (direction == 1) {
                sSelection = 0;
            } else {
                sSelection = 3;
            }
            break;
        case 5:
            sMenu->column = 1;
            if (direction == 0) {
                sSelection = 4;
            } else if (direction == 2) {
                sSelection = 6;
            } else if (direction == 1) {
                sSelection = 1;
            } else {
                sSelection = 3;
            }
            break;
        case 6:
            sMenu->column = 2;
            if (direction == 0) {
                sSelection = 5;
            } else if (direction == 2) {
                sSelection = 4;
            } else if (direction == 1) {
                sSelection = 2;
            } else {
                sSelection = 3;
            }
            break;
    }
    if (!moved) {
        return;
    }
    func_ov062_02193240(8);
    func_ov062_0218f6b0();
}

static void func_ov062_0218f920(void) {
    int slot = sSelection - 4;

    func_ov062_02198778(0, 50, func_ov062_02198468(sMenu->erase[slot], 0));
    func_ov062_021985a0(sMenu->erase[slot], -1, sPositions[slot + 3].x, sPositions[slot + 3].y);
    func_ov062_02198690(sMenu->erase[slot], -1, 3);
}

static void func_ov062_0218f9b0(void) {
    int slot = sSelection - 4;

    switch (func_ov062_02194864()) {
        case 1:
            func_ov062_02193240(14);
            func_ov062_02192e4c(slot);
            func_ov062_02198778(0, 86, func_ov062_02198468(sMenu->slots[slot], 0));
            func_ov062_021985a0(sMenu->slots[slot], -1, sPositions[slot].x, sPositions[slot].y);
            func_ov062_02198690(sMenu->slots[slot], -1, 3);
            func_ov062_021983e8(sMenu->erase[slot]);
            sMenu->erase[slot] = NULL;
            break;
        case 0:
            func_ov062_02193240(7);
            func_ov062_02198778(0, 17, func_ov062_02198468(sMenu->erase[slot], 0));
            func_ov062_021985a0(sMenu->erase[slot], -1, sPositions[slot + 3].x, sPositions[slot + 3].y);
            func_ov062_02198690(sMenu->erase[slot], -1, 3);
            break;
        default:
            return;
    }
    func_ov062_02194820();
    func_ov062_02183e88(func_ov062_0218fb1c);
}

static void func_ov062_0218fb1c(void) {
    if (func_ov062_02194878()) {
        return;
    }
    func_ov062_0217f868();
    func_ov062_02183e88(func_ov062_0218f20c);
}

static void func_ov062_0218fb40(void) {
    u8 bgColors[] = {3, 4, 5, 7};
    u8 objColors[] = {10, 9, 11, 6};
    int state;

    if (sSelection > 3) {
        return;
    }
    func_ov062_021919c0(sMenu->palette, bgColors[sSelection], bgColors[sSelection]);
    if (sSelection == 3) {
        return;
    }
    state = func_ov062_02192a44(sSelection);
    if (state > 2) {
        state = 3;
    }
    func_ov062_02198520(sMenu->slots[sSelection], -1, GX_OAM_MODE_NORMAL, objColors[state]);
}
