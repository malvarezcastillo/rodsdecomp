#include <util_private.h>

#define DIGIT_COUNT 10
#define ROW_COUNT 4

typedef struct KeypadWork {
    UtilCanvas *labels[ROW_COUNT];
    GXOamAttr *digits[DIGIT_COUNT];
    GXOamAttr *edit[2];
    UtilCell *buttons[2];
    UtilCell *text[ROW_COUNT];
    UtilCell *cursor;
    UtilTask *task;
    u8 key;
    s8 pressed;
    s8 highlighted;
    s8 selection;
    s8 previous;
    u8 repeat;
    u8 canDelete;
    u8 canEnter;
    u8 canAdvance;
    u8 errorPlayed;
} KeypadWork; // size: 0x6c

static const u8 sButtonCells[] = {60, 61};
static const u8 sButtonPalettes[] = {4, 5};
static const u8 sEditKeys[] = {0x10, 0x11};
static const UtilPoint sCursorPositions[] = {{80, 74},   {112, 74},  {144, 74},  {80, 97},   {112, 97},
                                             {144, 97},  {80, 120},  {112, 120}, {144, 120}, {80, 143},
                                             {112, 143}, {144, 143}, {2, 168},   {130, 168}};
static const u8 sDigitKeys[] = "7894561230";
static const UtilPoint sEditSize = {28, 20};
static const u16 sLabels[] = L"7894561230  ";
static const u8 sKeyPalettes[] = {2, 3};
static const u8 sEditCells[] = {55, 56};
static const u8 sButtonKeys[] = {0x12, 0x13};
static const UtilPoint sDigitSize = {28, 20};
static const UtilPoint sButtonSize = {120, 18};
static const UtilPoint sCanvasSize = {12, 4};
static const UtilPoint sButtonPositions[] = {{4, 170}, {132, 170}};
static const UtilPoint sDigitPositions[] = {{82, 76},  {114, 76}, {146, 76},  {82, 99},   {114, 99},
                                            {146, 99}, {82, 122}, {114, 122}, {146, 122}, {82, 145}};
static KeypadWork *sPad;

static void func_ov062_02182678(UtilTask *task, void *arg);
static void func_ov062_021826fc(UtilTask *task, void *arg);
static void func_ov062_02182780(UtilTask *task, void *arg);
static void func_ov062_02182804(UtilTask *task, void *arg);
static void func_ov062_02182888(UtilTask *task, void *arg);
static void func_ov062_021828fc(UtilTask *task, void *arg);
static void func_ov062_02182914(void);
static void func_ov062_02182af0(void);
static void func_ov062_02182cc0(void);
static void func_ov062_02182eb0(int index);
static void func_ov062_02182efc(void);
static void func_ov062_02183098(int row, int y);
static void func_ov062_021832f8(int index, int pressed);
static void func_ov062_021833c0(void);
static void func_ov062_0218344c(int direction);
static void func_ov062_021834f8(UtilTask *task, void *arg);
static void func_ov062_02183570(UtilTask *task, void *arg);
static void func_ov062_021835e0(UtilTask *task, void *arg);
static void func_ov062_02183650(UtilTask *task, void *arg);
static void func_ov062_021836c0(UtilTask *task, void *arg);
static void func_ov062_02183730(UtilTask *task, void *arg);

void func_ov062_0218229c(void) {
    UtilTextBox box = {0, 1, 0, 0};
    int count;
    u16 glyph[2];
    int i, index, j;

    box.width = sDigitSize.x;
    box.height = sDigitSize.y;
    sPad = func_ov062_02199914(sizeof(KeypadWork), 4);
    sPad->key = 0x1f;
    sPad->selection = 0;
    sPad->canDelete = TRUE;
    sPad->canEnter = TRUE;
    sPad->canAdvance = TRUE;

    for (i = 0; i < DIGIT_COUNT; i++) {
        sPad->digits[i] = func_ov062_0219880c(0, 54);
        G2_SetOBJEffect(sPad->digits[i], GX_OAM_EFFECT_NODISPLAY, 0);
        G2_SetOBJPriority(sPad->digits[i], 3);
    }
    for (i = 0; i < 2; i++) {
        sPad->edit[i] = func_ov062_0219880c(0, sEditCells[i]);
        G2_SetOBJEffect(sPad->edit[i], GX_OAM_EFFECT_NODISPLAY, 0);
        G2_SetOBJPriority(sPad->edit[i], 3);
    }
    for (i = 0; i < 2; i++) {
        sPad->buttons[i] = func_ov062_02198838(0, sButtonCells[i], TRUE);
        func_ov062_0219847c(sPad->buttons[i], -1, GX_OAM_EFFECT_NODISPLAY, 0);
        func_ov062_02198690(sPad->buttons[i], -1, 3);
    }

    glyph[1] = 0;
    for (i = 0; i < ROW_COUNT; i++) {
        sPad->labels[i] = func_ov062_02198e20(0, sCanvasSize.x, sCanvasSize.y, FALSE, &count, 0);
        box.x = 0;
        for (j = 0, index = i * 3; j < 3; j++, index++) {
            glyph[0] = sLabels[index];
            func_ov062_02199348(sPad->labels[i], box.x, box.y, box.width, box.height, 2,
                                NNS_G2D_HORIZONTALALIGN_CENTER | NNS_G2D_VERTICALALIGN_MIDDLE, glyph);
            box.x += 32;
        }
        sPad->text[i] = func_ov062_0219828c(0, count, FALSE);
    }
    sPad->cursor = func_ov062_02198838(0, 68, TRUE);
    func_ov062_0219847c(sPad->cursor, -1, GX_OAM_EFFECT_NODISPLAY, 0);
    func_ov062_02198690(sPad->cursor, -1, 2);
    sPad->task = func_ov062_0219abe0(0, func_ov062_02182678, NULL, UTIL_TASK_PRIORITY_UI);
    func_ov062_02183098(0, 192);
}

void func_ov062_021825d8(void) {
    func_ov062_021983e8(sPad->cursor);
    func_ov062_0219ac80(sPad->task, func_ov062_021834f8);
}

int func_ov062_0218260c(void) {
    return sPad->key;
}

void func_ov062_02182620(BOOL enabled) {
    sPad->canDelete = enabled;
}

void func_ov062_02182634(BOOL enabled) {
    sPad->canEnter = enabled;
}

void func_ov062_02182648(BOOL enabled) {
    sPad->canAdvance = enabled;
}

BOOL func_ov062_0218265c(void) {
    return sPad != NULL;
}

static const UtilPoint sEditPositions[] = {{114, 145}, {146, 145}};

static inline void ShowRow(UtilTask *task, int row, UtilTaskFunc next) {
    int y, x;

    G2_GetOBJPosition(sPad->digits[row * 3], (u32 *)&x, (u32 *)&y);
    y -= 12;
    if (y > sDigitPositions[row * 3].y) {
        func_ov062_02183098(row, y);
        return;
    }
    func_ov062_02183098(row, sDigitPositions[row * 3].y);
    func_ov062_02183098(row + 1, 192);
    func_ov062_0219ac80(task, next);
}

static void func_ov062_02182678(UtilTask *task, void *arg) {
    ShowRow(task, 0, func_ov062_021826fc);
}

static void func_ov062_021826fc(UtilTask *task, void *arg) {
    ShowRow(task, 1, func_ov062_02182780);
}

static void func_ov062_02182780(UtilTask *task, void *arg) {
    ShowRow(task, 2, func_ov062_02182804);
}

static void func_ov062_02182804(UtilTask *task, void *arg) {
    ShowRow(task, 3, func_ov062_02182888);
}

static void func_ov062_02182888(UtilTask *task, void *arg) {
    int x, y;

    func_ov062_021986f0(sPad->buttons[0], 0, &x, &y);
    y -= 12;
    if (y > sButtonPositions[0].y) {
        func_ov062_02183098(4, y);
        return;
    }
    func_ov062_02183098(4, sButtonPositions[0].y);
    func_ov062_021833c0();
    func_ov062_0219ac80(task, func_ov062_021828fc);
}

static void func_ov062_021828fc(UtilTask *task, void *arg) {
    func_ov062_02182914();
    func_ov062_02182af0();
    func_ov062_02182cc0();
    func_ov062_02182efc();
}

static void func_ov062_02182914(void) {
    UtilRect rect;
    int i;

    if (!func_ov062_02199e64(&gUtilScreenRect)) {
        return;
    }
    sPad->pressed = -1;
    for (i = 0; i < DIGIT_COUNT; i++) {
        func_ov062_021994fc(&sDigitPositions[i], &sDigitSize, &rect);
        if (func_ov062_02199e64(&rect)) {
            if (!sPad->canEnter) {
                func_ov062_02193240(9);
                return;
            }
            func_ov062_02193240(0);
            sPad->pressed = i;
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        func_ov062_021994fc(&sEditPositions[i], &sEditSize, &rect);
        if (func_ov062_02199e64(&rect)) {
            if ((i == 0 && !sPad->canDelete) || (i == 1 && !sPad->canAdvance)) {
                func_ov062_02193240(9);
                return;
            }
            func_ov062_02193240(0);
            sPad->pressed = i + 10;
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        func_ov062_021994fc(&sButtonPositions[i], &sButtonSize, &rect);
        if (func_ov062_02199e64(&rect)) {
            func_ov062_02193240(0);
            sPad->pressed = i + 12;
            return;
        }
    }
}

static void func_ov062_02182af0(void) {
    UtilRect rect;
    int i;

    sPad->key = 0;
    if (!func_ov062_02199f74(&gUtilScreenRect)) {
        return;
    }
    for (i = 0; i < DIGIT_COUNT; i++) {
        func_ov062_021994fc(&sDigitPositions[i], &sDigitSize, &rect);
        if (func_ov062_02199f74(&rect)) {
            if (sPad->pressed != i) {
                return;
            }
            sPad->key = sDigitKeys[i];
            sPad->selection = i;
            func_ov062_021833c0();
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        func_ov062_021994fc(&sEditPositions[i], &sEditSize, &rect);
        if (func_ov062_02199f74(&rect)) {
            if (sPad->pressed != i + 10) {
                return;
            }
            sPad->key = sEditKeys[i];
            sPad->selection = i + 10;
            func_ov062_021833c0();
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        func_ov062_021994fc(&sButtonPositions[i], &sButtonSize, &rect);
        if (func_ov062_02199f74(&rect)) {
            if (sPad->pressed != i + 12) {
                return;
            }
            sPad->key = sButtonKeys[i];
            sPad->selection = i + 12;
            func_ov062_021833c0();
            return;
        }
    }
}

static void func_ov062_02182cc0(void) {
    UtilRect rect;
    int i;

    if (func_ov062_02199ddc(&gUtilScreenRect)) {
        for (i = 0; i < DIGIT_COUNT; i++) {
            func_ov062_021994fc(&sDigitPositions[i], &sDigitSize, &rect);
            if (func_ov062_02199ddc(&rect)) {
                if (sPad->pressed != i) {
                    goto clear;
                }
                func_ov062_02182eb0(i);
                goto reset;
            }
        }
        for (i = 0; i < 2; i++) {
            func_ov062_021994fc(&sEditPositions[i], &sEditSize, &rect);
            if (func_ov062_02199ddc(&rect)) {
                if (sPad->pressed != i + 10) {
                    goto clear;
                }
                func_ov062_02182eb0(i + 10);
                if (i == 0) {
                    sPad->repeat++;
                    if (sPad->repeat < 40) {
                        return;
                    }
                    if (!sPad->canDelete) {
                        func_ov062_02193240(9);
                        sPad->pressed = -1;
                        return;
                    }
                    sPad->key = 0x10;
                    sPad->repeat -= 7;
                    return;
                }
                goto reset;
            }
        }
        for (i = 0; i < 2; i++) {
            func_ov062_021994fc(&sButtonPositions[i], &sButtonSize, &rect);
            if (func_ov062_02199ddc(&rect)) {
                if (sPad->pressed != i + 12) {
                    goto clear;
                }
                func_ov062_02182eb0(i + 12);
                goto reset;
            }
        }
    }
clear:
    func_ov062_02182eb0(-1);
reset:
    sPad->repeat = 0;
}

static void func_ov062_02182eb0(int index) {
    if (index == sPad->highlighted) {
        return;
    }
    func_ov062_021832f8(index, TRUE);
    func_ov062_021832f8(sPad->highlighted, FALSE);
    sPad->highlighted = index;
}

static void func_ov062_02182efc(void) {
    int selection;

    if (func_ov062_02199d5c(PAD_KEY_LEFT)) {
        func_ov062_0218344c(0);
    }
    if (func_ov062_02199d5c(PAD_KEY_UP)) {
        func_ov062_0218344c(1);
    }
    if (func_ov062_02199d5c(PAD_KEY_RIGHT)) {
        func_ov062_0218344c(2);
    }
    if (func_ov062_02199d5c(PAD_KEY_DOWN)) {
        func_ov062_0218344c(3);
    }
    if (func_ov062_02199d1c(PAD_BUTTON_A)) {
        selection = sPad->selection;
        if (selection < 10) {
            if (sPad->canEnter) {
                sPad->key = sDigitKeys[selection];
            } else {
                func_ov062_02193240(9);
            }
            return;
        }
        if (selection - 10 < 2) {
            if ((selection - 10 == 0 && !sPad->canDelete) || (selection - 10 == 1 && !sPad->canAdvance)) {
                func_ov062_02193240(9);
                return;
            }
            sPad->key = sEditKeys[selection - 10];
            return;
        }
        sPad->key = sButtonKeys[selection - 12];
    }
    if (func_ov062_02199d5c(PAD_BUTTON_B)) {
        if (!sPad->canDelete) {
            if (sPad->errorPlayed) {
                return;
            }
            func_ov062_02193240(9);
            sPad->errorPlayed = TRUE;
            return;
        }
        sPad->key = 0x10;
        return;
    }
    if (func_ov062_02199d9c(PAD_BUTTON_B)) {
        sPad->errorPlayed = FALSE;
    }
}

static void func_ov062_02183098(int row, int y) {
    u8 digits[] = {3, 3, 3, 1, 0};
    u8 edits[] = {0, 0, 0, 2, 0};
    u8 buttons[] = {0, 0, 0, 0, 2};
    int index, i;

    for (index = row * 3, i = 0; i < digits[row]; i++, index++) {
        G2_SetOBJEffect(sPad->digits[index], GX_OAM_EFFECT_NONE, 0);
        G2_SetOBJPosition(sPad->digits[index], sDigitPositions[index].x, y);
    }
    if (row < 4) {
        func_ov062_0219941c(sPad->labels[row], sDigitPositions[row * 3].x, y, sPad->text[row], 2);
    }
    for (i = 0; i < edits[row]; i++) {
        G2_SetOBJEffect(sPad->edit[i], GX_OAM_EFFECT_NONE, 0);
        G2_SetOBJPosition(sPad->edit[i], sEditPositions[i].x, y);
    }
    for (i = 0; i < buttons[row]; i++) {
        func_ov062_0219847c(sPad->buttons[i], -1, GX_OAM_EFFECT_NONE, 0);
        func_ov062_021985a0(sPad->buttons[i], -1, sButtonPositions[i].x, y);
    }
}

static const s8 sNavigation[][4] = {{2, 12, 1, 3},  {0, 13, 2, 4},  {1, 13, 0, 5},  {5, 0, 4, 6},    {3, 1, 5, 7},
                                    {4, 2, 3, 8},   {8, 3, 7, 9},   {6, 4, 8, 10},  {7, 5, 6, 11},   {11, 6, 10, 12},
                                    {9, 7, 11, 13}, {10, 8, 9, 13}, {13, 9, 13, 0}, {12, -1, 12, -2}};

static void func_ov062_021832f8(int index, int pressed) {
    if (index < 0) {
        return;
    }
    if (index < 10) {
        G2_SetOBJMode(sPad->digits[index], GX_OAM_MODE_NORMAL, sKeyPalettes[pressed]);
    } else if (index - 10 < 2) {
        G2_SetOBJMode(sPad->edit[index - 10], GX_OAM_MODE_NORMAL, sKeyPalettes[pressed]);
    } else {
        func_ov062_02198520(sPad->buttons[index - 12], -1, GX_OAM_MODE_NORMAL, sButtonPalettes[pressed]);
    }
}

static void func_ov062_021833c0(void) {
    int cell = sPad->selection <= 11 ? 68 : 69;

    func_ov062_02198778(0, cell, func_ov062_02198468(sPad->cursor, 0));
    func_ov062_02198690(sPad->cursor, -1, 2);
    func_ov062_021985a0(sPad->cursor, -1, sCursorPositions[sPad->selection].x, sCursorPositions[sPad->selection].y);
}

static void func_ov062_0218344c(int direction) {
    int old = sPad->selection;

    sPad->selection = sNavigation[old][direction];
    if (sPad->selection == 13 && (direction == 1 || direction == 3)) {
        sPad->previous = old;
    } else if (sPad->selection == -1) {
        if (sPad->previous == 1 || sPad->previous == 10) {
            sPad->selection = 10;
        } else {
            sPad->selection = 11;
        }
    } else if (sPad->selection == -2) {
        if (sPad->previous == 1 || sPad->previous == 10) {
            sPad->selection = 1;
        } else {
            sPad->selection = 2;
        }
    }
    func_ov062_021833c0();
    func_ov062_02193240(8);
}

static inline void HideRow(UtilTask *task, int row, UtilTaskFunc next) {
    int y, x;

    G2_GetOBJPosition(sPad->digits[row * 3], (u32 *)&x, (u32 *)&y);
    y += 12;
    func_ov062_02183098(row, y);
    if (y < 192) {
        return;
    }
    func_ov062_0219ac80(task, next);
}

static void func_ov062_021834f8(UtilTask *task, void *arg) {
    int x, y;

    G2_GetOBJPosition(func_ov062_02198468(sPad->buttons[0], 0), (u32 *)&x, (u32 *)&y);
    y += 12;
    func_ov062_02183098(4, y);
    if (y < 192) {
        return;
    }
    func_ov062_0219ac80(task, func_ov062_02183570);
}

static void func_ov062_02183570(UtilTask *task, void *arg) {
    HideRow(task, 3, func_ov062_021835e0);
}

static void func_ov062_021835e0(UtilTask *task, void *arg) {
    HideRow(task, 2, func_ov062_02183650);
}

static void func_ov062_02183650(UtilTask *task, void *arg) {
    HideRow(task, 1, func_ov062_021836c0);
}

static void func_ov062_021836c0(UtilTask *task, void *arg) {
    HideRow(task, 0, func_ov062_02183730);
}

static void func_ov062_02183730(UtilTask *task, void *arg) {
    int i;

    func_ov062_0219ac88(0, task);
    for (i = 0; i < ROW_COUNT; i++) {
        func_ov062_021983e8(sPad->text[i]);
        func_ov062_02198efc(sPad->labels[i]);
    }
    for (i = 0; i < 2; i++) {
        func_ov062_021983e8(sPad->buttons[i]);
    }
    for (i = 0; i < 2; i++) {
        func_ov062_0219a420(sPad->edit[i]);
    }
    for (i = 0; i < DIGIT_COUNT; i++) {
        func_ov062_0219a420(sPad->digits[i]);
    }
    func_ov062_02199938(&sPad);
}
