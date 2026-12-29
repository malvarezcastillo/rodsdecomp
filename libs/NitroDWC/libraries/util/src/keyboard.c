#include <util_private.h>

#define CHAR_COUNT 47
#define LAYOUT_COUNT 3
#define ROW_COUNT 4

typedef struct KeyboardWork {
    UtilCanvas *labels[LAYOUT_COUNT][ROW_COUNT];
    GXOamAttr *letters[CHAR_COUNT];
    GXOamAttr *edit[4];
    UtilCell *buttons[2];
    UtilCell *text[ROW_COUNT];
    UtilCell *cursor;
    UtilTask *task;
    u8 key;
    u8 layout;
    s8 pressed;
    s8 highlighted;
    s8 previous;
    s8 selection;
    u8 repeat;
    u8 canDelete;
    u8 canEnter;
    u8 errorPlayed;
} KeyboardWork; // size: 0x128

static const UtilPoint sButtonPositions[] = {{4, 170}, {132, 170}};
static const UtilPoint sCharSize = {17, 18};
static const UtilPoint sCanvasSize = {28, 2};
static const u8 sKeyPalettes[] = {2, 3};
static const UtilPoint sCursorPositions[] = {
    {2, 79},    {20, 79},   {38, 79},   {56, 79},   {74, 79},   {92, 79},   {110, 79},  {128, 79},  {146, 79},
    {164, 79},  {182, 79},  {200, 79},  {30, 101},  {48, 101},  {66, 101},  {84, 101},  {102, 101}, {120, 101},
    {138, 101}, {156, 101}, {174, 101}, {192, 101}, {210, 101}, {228, 101}, {35, 123},  {53, 123},  {71, 123},
    {89, 123},  {107, 123}, {125, 123}, {143, 123}, {161, 123}, {179, 123}, {197, 123}, {215, 123}, {233, 123},
    {43, 145},  {61, 145},  {79, 145},  {97, 145},  {115, 145}, {133, 145}, {151, 145}, {169, 145}, {187, 145},
    {205, 145}, {223, 145}, {2, 101},   {2, 123},   {2, 145},   {218, 79},  {2, 168},   {130, 168}};
static const UtilPoint sCharPositions[] = {
    {4, 81},    {22, 81},   {40, 81},   {58, 81},   {76, 81},   {94, 81},   {112, 81},  {130, 81},
    {148, 81},  {166, 81},  {184, 81},  {202, 81},  {32, 103},  {50, 103},  {68, 103},  {86, 103},
    {104, 103}, {122, 103}, {140, 103}, {158, 103}, {176, 103}, {194, 103}, {212, 103}, {230, 103},
    {37, 125},  {55, 125},  {73, 125},  {91, 125},  {109, 125}, {127, 125}, {145, 125}, {163, 125},
    {181, 125}, {199, 125}, {217, 125}, {235, 125}, {45, 147},  {63, 147},  {81, 147},  {99, 147},
    {117, 147}, {135, 147}, {153, 147}, {171, 147}, {189, 147}, {207, 147}, {225, 147}};
static const u8 sButtonPalettes[] = {4, 5};
static const UtilPoint sButtonSize = {120, 18};
static const UtilPoint sEditPositions[] = {{4, 103}, {4, 125}, {4, 147}, {220, 81}};

static const struct {
    UtilPoint sizes[4];
    u8 keys[8]; // Four key codes followed by four zero bytes in the original table.
} sEdit = {{{27, 18}, {32, 18}, {40, 18}, {32, 18}}, {0xff, 0xff, ' ', 0x80}};

static const u8 sEditCells[] = {58, 59, 53, 57};
static const u8 sButtonKeys[] = {0x82, 0x83};
static const u8 sButtonCells[] = {60, 61};

#define NORMAL_KEYS "1234567890-=qwertyuiop[]asdfghjkl;'`zxcvbnm,./\\"
#define SHIFT_KEYS "!@#$%^&*()_+QWERTYUIOP{}ASDFGHJKL:\"~ZXCVBNM<>?|"
#define CAPS_KEYS "1234567890-=QWERTYUIOP[]ASDFGHJKL;'`ZXCVBNM,./\\"
#define WIDE_LABELS(s) L##s L" "
#define LABELS(s) WIDE_LABELS(s)

static u8 sCodes[][CHAR_COUNT + 1] = {SHIFT_KEYS, CAPS_KEYS, NORMAL_KEYS};
static u16 sKeyLabels[][50] = {LABELS(NORMAL_KEYS), LABELS(SHIFT_KEYS), LABELS(CAPS_KEYS)};
static const u16 *sLabels[] = {sKeyLabels[0], sKeyLabels[1], sKeyLabels[2]};
static const u8 *sCharKeys[] = {sCodes[2], sCodes[0], sCodes[1]};
static int sEditSounds[] = {0, 0, 0, 2};

static KeyboardWork *sKeyboard;

static void UtilKeyboard_SlideInRow0(UtilTask *task, void *arg);
static void UtilKeyboard_SlideInRow1(UtilTask *task, void *arg);
static void UtilKeyboard_SlideInRow2(UtilTask *task, void *arg);
static void UtilKeyboard_SlideInRow3(UtilTask *task, void *arg);
static void UtilKeyboard_SlideInButtons(UtilTask *task, void *arg);
static void UtilKeyboard_UpdateInput(UtilTask *task, void *arg);
static void UtilKeyboard_UpdateTouchPress(void);
static void UtilKeyboard_UpdateTouchRelease(void);
static void UtilKeyboard_ToggleCaps(void);
static void UtilKeyboard_ToggleShift(void);
static void UtilKeyboard_UpdateTouchHold(void);
static void UtilKeyboard_SetHighlight(int index);
static void UtilKeyboard_UpdateButtons(void);
static void UtilKeyboard_SetRowY(int layout, int row, int y);
static void UtilKeyboard_SetLayout(int layout);
static void UtilKeyboard_SetKeyPressed(int index, int pressed);
static void UtilKeyboard_UpdateCursor(void);
static void UtilKeyboard_MoveSelection(int direction);
static void UtilKeyboard_SlideOutButtons(UtilTask *task, void *arg);
static void UtilKeyboard_SlideOutRow3(UtilTask *task, void *arg);
static void UtilKeyboard_SlideOutRow2(UtilTask *task, void *arg);
static void UtilKeyboard_SlideOutRow1(UtilTask *task, void *arg);
static void UtilKeyboard_SlideOutRow0(UtilTask *task, void *arg);
static void UtilKeyboard_Delete(UtilTask *task, void *arg);

void UtilKeyboard_Open(void) {
    UtilTextBox box = {0};
    int count;
    u16 glyph[2];
    int index, column, i, row;

    box.width = sCharSize.x;
    box.height = sCharSize.y;
    sKeyboard = UtilHeap_AllocClear(sizeof(KeyboardWork), 4);
    sKeyboard->key = 0xff;
    sKeyboard->selection = 0;
    sKeyboard->canDelete = TRUE;
    sKeyboard->canEnter = TRUE;

    for (i = 0; i < CHAR_COUNT; i++) {
        sKeyboard->letters[i] = UtilCellInfo_CreateObj(0, 52);
        G2_SetOBJEffect(sKeyboard->letters[i], GX_OAM_EFFECT_NODISPLAY, 0);
        G2_SetOBJPriority(sKeyboard->letters[i], 3);
    }
    for (i = 0; i < 4; i++) {
        sKeyboard->edit[i] = UtilCellInfo_CreateObj(0, sEditCells[i]);
        G2_SetOBJEffect(sKeyboard->edit[i], GX_OAM_EFFECT_NODISPLAY, 0);
        G2_SetOBJPriority(sKeyboard->edit[i], 3);
    }
    for (i = 0; i < 2; i++) {
        sKeyboard->buttons[i] = UtilCellInfo_CreateCell(0, sButtonCells[i], TRUE);
        UtilCell_SetEffect(sKeyboard->buttons[i], -1, GX_OAM_EFFECT_NODISPLAY, 0);
        UtilCell_SetPriority(sKeyboard->buttons[i], -1, 3);
    }

    glyph[1] = 0;
    for (i = 0; i < LAYOUT_COUNT; i++) {
        for (row = 0; row < ROW_COUNT; row++) {
            sKeyboard->labels[i][row] = UtilFont_CreateObjCanvas(0, sCanvasSize.x, sCanvasSize.y, FALSE, &count, 0);
            box.x = 0;
            for (column = 0, index = row * 12; column < 12; column++, index++, box.x += 18) {
                glyph[0] = sLabels[i][index];
                UtilFont_DrawTextRect(sKeyboard->labels[i][row], box.x, box.y, box.width, box.height, 2,
                                      NNS_G2D_HORIZONTALALIGN_CENTER | NNS_G2D_VERTICALALIGN_MIDDLE, glyph);
            }
            if (i == 0) {
                sKeyboard->text[row] = UtilCell_Create(0, count, TRUE);
            }
        }
    }
    sKeyboard->cursor = UtilCellInfo_CreateCell(0, 64, TRUE);
    UtilCell_SetEffect(sKeyboard->cursor, -1, GX_OAM_EFFECT_NODISPLAY, 0);
    UtilCell_SetPriority(sKeyboard->cursor, -1, 2);
    sKeyboard->task = UtilTask_Add(0, UtilKeyboard_SlideInRow0, NULL, UTIL_TASK_PRIORITY_UI);
    UtilKeyboard_SetRowY(sKeyboard->layout, 0, 192);
}

void UtilKeyboard_Close(void) {
    UtilCell_Delete(sKeyboard->cursor);
    UtilTask_SetFunc(sKeyboard->task, UtilKeyboard_SlideOutButtons);
}

int UtilKeyboard_GetKey(void) {
    return sKeyboard->key;
}

void UtilKeyboard_SetDeleteEnabled(BOOL enabled) {
    sKeyboard->canDelete = enabled;
}

void UtilKeyboard_SetCharInputEnabled(BOOL enabled) {
    sKeyboard->canEnter = enabled;
}

BOOL UtilKeyboard_IsOpen(void) {
    return sKeyboard != NULL;
}

static inline void ShowRow(UtilTask *task, int row, UtilTaskFunc next) {
    int y, x;

    G2_GetOBJPosition(sKeyboard->letters[row * 12], (u32 *)&x, (u32 *)&y);
    y -= 12;
    if (y > sCharPositions[row * 12].y) {
        UtilKeyboard_SetRowY(sKeyboard->layout, row, y);
        return;
    }
    UtilKeyboard_SetRowY(sKeyboard->layout, row, sCharPositions[row * 12].y);
    UtilKeyboard_SetRowY(sKeyboard->layout, row + 1, 192);
    UtilTask_SetFunc(task, next);
}

static void UtilKeyboard_SlideInRow0(UtilTask *task, void *arg) {
    ShowRow(task, 0, UtilKeyboard_SlideInRow1);
}

static void UtilKeyboard_SlideInRow1(UtilTask *task, void *arg) {
    ShowRow(task, 1, UtilKeyboard_SlideInRow2);
}

static void UtilKeyboard_SlideInRow2(UtilTask *task, void *arg) {
    ShowRow(task, 2, UtilKeyboard_SlideInRow3);
}

static void UtilKeyboard_SlideInRow3(UtilTask *task, void *arg) {
    ShowRow(task, 3, UtilKeyboard_SlideInButtons);
}

static void UtilKeyboard_SlideInButtons(UtilTask *task, void *arg) {
    int x, y;

    UtilCell_GetPosition(sKeyboard->buttons[0], 0, &x, &y);
    y -= 12;
    if (y > sButtonPositions[0].y) {
        UtilKeyboard_SetRowY(sKeyboard->layout, 4, y);
        return;
    }
    UtilKeyboard_SetRowY(sKeyboard->layout, 4, sButtonPositions[0].y);
    UtilKeyboard_UpdateCursor();
    UtilTask_SetFunc(task, UtilKeyboard_UpdateInput);
}

static void UtilKeyboard_UpdateInput(UtilTask *task, void *arg) {
    UtilKeyboard_UpdateTouchPress();
    UtilKeyboard_UpdateTouchRelease();
    UtilKeyboard_UpdateTouchHold();
    UtilKeyboard_UpdateButtons();
}

static void UtilKeyboard_UpdateTouchPress(void) {
    UtilRect rect;
    int i;

    if (!UtilInput_IsTouchPressed(&gUtilScreenRect)) {
        return;
    }
    sKeyboard->pressed = -1;
    for (i = 0; i < CHAR_COUNT; i++) {
        UtilFoundation_SetRectFromSize(&sCharPositions[i], &sCharSize, &rect);
        if (UtilInput_IsTouchPressed(&rect)) {
            if (!sKeyboard->canEnter) {
                UtilSound_Play(9);
                return;
            }
            UtilSound_Play(0);
            sKeyboard->pressed = i;
            return;
        }
    }
    for (i = 0; i < 4; i++) {
        UtilFoundation_SetRectFromSize(&sEditPositions[i], &sEdit.sizes[i], &rect);
        if (UtilInput_IsTouchPressed(&rect)) {
            if ((i == 3 && !sKeyboard->canDelete) || (i == 2 && !sKeyboard->canEnter)) {
                UtilSound_Play(9);
                return;
            }
            UtilSound_Play(sEditSounds[i]);
            sKeyboard->pressed = i + 47;
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        UtilFoundation_SetRectFromSize(&sButtonPositions[i], &sButtonSize, &rect);
        if (UtilInput_IsTouchPressed(&rect)) {
            UtilSound_Play(0);
            sKeyboard->pressed = i + 51;
            return;
        }
    }
}

static void UtilKeyboard_UpdateTouchRelease(void) {
    UtilRect rect;
    int i;

    sKeyboard->key = 0;
    if (!UtilInput_IsTouchReleased(&gUtilScreenRect)) {
        return;
    }
    for (i = 0; i < CHAR_COUNT; i++) {
        UtilFoundation_SetRectFromSize(&sCharPositions[i], &sCharSize, &rect);
        if (UtilInput_IsTouchReleased(&rect)) {
            if (sKeyboard->pressed != i) {
                return;
            }
            sKeyboard->key = sCharKeys[sKeyboard->layout][i];
            if (sKeyboard->layout == 1) {
                UtilKeyboard_SetLayout(0);
            }
            sKeyboard->selection = i;
            UtilKeyboard_UpdateCursor();
            return;
        }
    }
    for (i = 2; i < 4; i++) {
        UtilFoundation_SetRectFromSize(&sEditPositions[i], &sEdit.sizes[i], &rect);
        if (UtilInput_IsTouchReleased(&rect)) {
            if (sKeyboard->pressed != i + 47) {
                return;
            }
            sKeyboard->key = sEdit.keys[i];
            if (sKeyboard->layout == 1) {
                UtilKeyboard_SetLayout(0);
            }
            sKeyboard->selection = i + 47;
            UtilKeyboard_UpdateCursor();
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        UtilFoundation_SetRectFromSize(&sButtonPositions[i], &sButtonSize, &rect);
        if (UtilInput_IsTouchReleased(&rect)) {
            if (sKeyboard->pressed != i + 51) {
                return;
            }
            sKeyboard->key = sButtonKeys[i];
            sKeyboard->selection = i + 51;
            UtilKeyboard_UpdateCursor();
            return;
        }
    }

    UtilFoundation_SetRectFromSize(&sEditPositions[0], &sEdit.sizes[0], &rect);
    if (UtilInput_IsTouchReleased(&rect)) {
        if (sKeyboard->pressed != 47) {
            return;
        }
        UtilKeyboard_ToggleCaps();
        sKeyboard->selection = 47;
        UtilKeyboard_UpdateCursor();
        return;
    }
    UtilFoundation_SetRectFromSize(&sEditPositions[1], &sEdit.sizes[1], &rect);
    if (UtilInput_IsTouchReleased(&rect)) {
        if (sKeyboard->pressed != 48) {
            return;
        }
        UtilKeyboard_ToggleShift();
        sKeyboard->selection = 48;
        UtilKeyboard_UpdateCursor();
        return;
    }
}

static void UtilKeyboard_ToggleCaps(void) {
    UtilKeyboard_SetLayout(sKeyboard->layout == 2 ? 0 : 2);
    UtilSound_Play(1);
}

static void UtilKeyboard_ToggleShift(void) {
    UtilKeyboard_SetLayout(sKeyboard->layout == 1 ? 0 : 1);
    UtilSound_Play(1);
}

static void UtilKeyboard_UpdateTouchHold(void) {
    UtilRect rect;
    int i;

    if (UtilInput_IsTouchHeld(&gUtilScreenRect)) {
        for (i = 0; i < CHAR_COUNT; i++) {
            UtilFoundation_SetRectFromSize(&sCharPositions[i], &sCharSize, &rect);
            if (UtilInput_IsTouchHeld(&rect)) {
                if (sKeyboard->pressed != i) {
                    goto clear;
                }
                UtilKeyboard_SetHighlight(i);
                goto reset;
            }
        }
        for (i = 2; i < 4; i++) {
            UtilFoundation_SetRectFromSize(&sEditPositions[i], &sEdit.sizes[i], &rect);
            if (UtilInput_IsTouchHeld(&rect)) {
                if (sKeyboard->pressed != i + 47) {
                    goto clear;
                }
                UtilKeyboard_SetHighlight(i + 47);
                if (i == 3) {
                    sKeyboard->repeat++;
                    if (sKeyboard->repeat < 40) {
                        return;
                    }
                    if (!sKeyboard->canDelete) {
                        UtilSound_Play(9);
                        sKeyboard->pressed = -1;
                        return;
                    }
                    sKeyboard->key = 0x80;
                    sKeyboard->repeat -= 7;
                    return;
                }
                return;
            }
        }
        for (i = 0; i < 2; i++) {
            UtilFoundation_SetRectFromSize(&sButtonPositions[i], &sButtonSize, &rect);
            if (UtilInput_IsTouchHeld(&rect)) {
                if (sKeyboard->pressed != i + 51) {
                    goto clear;
                }
                UtilKeyboard_SetHighlight(i + 51);
                goto reset;
            }
        }
    }
clear:
    UtilKeyboard_SetHighlight(-1);
reset:
    sKeyboard->repeat = 0;
}

static void UtilKeyboard_SetHighlight(int index) {
    if (index == sKeyboard->highlighted) {
        return;
    }
    UtilKeyboard_SetKeyPressed(index, TRUE);
    UtilKeyboard_SetKeyPressed(sKeyboard->highlighted, FALSE);
    sKeyboard->highlighted = index;
}

static void UtilKeyboard_UpdateButtons(void) {
    int selection;

    if (UtilInput_IsButtonRepeated(PAD_KEY_LEFT)) {
        UtilKeyboard_MoveSelection(0);
    }
    if (UtilInput_IsButtonRepeated(PAD_KEY_UP)) {
        UtilKeyboard_MoveSelection(1);
    }
    if (UtilInput_IsButtonRepeated(PAD_KEY_RIGHT)) {
        UtilKeyboard_MoveSelection(2);
    }
    if (UtilInput_IsButtonRepeated(PAD_KEY_DOWN)) {
        UtilKeyboard_MoveSelection(3);
    }
    if (UtilInput_IsButtonPressed(PAD_BUTTON_A)) {
        selection = sKeyboard->selection;
        if (selection < 47) {
            if (!sKeyboard->canEnter) {
                UtilSound_Play(9);
                return;
            }
            sKeyboard->key = sCharKeys[sKeyboard->layout][selection];
            if (sKeyboard->layout == 1) {
                UtilKeyboard_SetLayout(0);
            }
            return;
        }
        if (selection - 47 < 4) {
            switch (selection - 47) {
                case 0:
                    UtilKeyboard_ToggleCaps();
                    return;
                case 1:
                    UtilKeyboard_ToggleShift();
                    return;
                case 2:
                    if (!sKeyboard->canEnter) {
                        UtilSound_Play(9);
                        return;
                    }
                    break;
                case 3:
                    if (!sKeyboard->canDelete) {
                        UtilSound_Play(9);
                        return;
                    }
                    break;
            }
            if (sKeyboard->layout == 1) {
                UtilKeyboard_SetLayout(0);
            }
            sKeyboard->key = sEdit.keys[selection - 47];
            return;
        }
        sKeyboard->key = sButtonKeys[selection - 51];
    }
    if (UtilInput_IsButtonRepeated(PAD_BUTTON_B)) {
        if (!sKeyboard->canDelete) {
            if (sKeyboard->errorPlayed) {
                return;
            }
            UtilSound_Play(9);
            sKeyboard->errorPlayed = TRUE;
            return;
        }
        sKeyboard->key = 0x80;
    } else if (UtilInput_IsButtonReleased(PAD_BUTTON_B)) {
        sKeyboard->errorPlayed = FALSE;
    }
    if (UtilInput_IsButtonPressed(PAD_BUTTON_X)) {
        UtilKeyboard_ToggleCaps();
    }
    if (UtilInput_IsButtonPressed(PAD_BUTTON_Y)) {
        UtilKeyboard_ToggleShift();
    }
}

static void UtilKeyboard_SetRowY(int layout, int row, int y) {
    u8 letters[] = {12, 12, 12, 11, 0};
    u8 edits[] = {1, 1, 1, 1, 0};
    u8 buttons[] = {0, 0, 0, 0, 2};
    int index, i;

    for (index = row * 12, i = 0; i < letters[row]; i++, index++) {
        G2_SetOBJEffect(sKeyboard->letters[index], GX_OAM_EFFECT_NONE, 0);
        G2_SetOBJPosition(sKeyboard->letters[index], sCharPositions[index].x, y);
    }
    if (row < 4) {
        UtilFont_ArrangeCell(sKeyboard->labels[layout][row], sCharPositions[row * 12].x, y, sKeyboard->text[row], 2);
    }
    index = FX_ModS32(row + 3, 4);
    for (i = 0; i < edits[row]; i++) {
        G2_SetOBJEffect(sKeyboard->edit[index], GX_OAM_EFFECT_NONE, 0);
        G2_SetOBJPosition(sKeyboard->edit[index], sEditPositions[index].x, y);
    }
    for (i = 0; i < buttons[row]; i++) {
        UtilCell_SetEffect(sKeyboard->buttons[i], -1, GX_OAM_EFFECT_NONE, 0);
        UtilCell_SetPosition(sKeyboard->buttons[i], -1, sButtonPositions[i].x, y);
    }
}

static void UtilKeyboard_SetLayout(int layout) {
    int i, caps = 0, shift = 0;
    sKeyboard->layout = layout;
    for (i = 0; i < ROW_COUNT; i++) {
        UtilKeyboard_SetRowY(layout, i, sCharPositions[i * 12].y);
    }
    if (layout == 2) {
        caps = 1;
    } else if (layout == 1) {
        shift = 1;
    }
    UtilKeyboard_SetKeyPressed(47, caps);
    UtilKeyboard_SetKeyPressed(48, shift);
}

static const s8 sNavigation[][4] = {
    {50, 51, 1, 47},  {0, 51, 2, 12},   {1, 51, 3, 13},   {2, 51, 4, 14},   {3, 51, 5, 15},   {4, 51, 6, 16},
    {5, 52, 7, 17},   {6, 52, 8, 18},   {7, 52, 9, 19},   {8, 52, 10, 20},  {9, 52, 11, 21},  {10, 52, 50, 22},
    {47, 1, 13, 24},  {12, 2, 14, 25},  {13, 3, 15, 26},  {14, 4, 16, 27},  {15, 5, 17, 28},  {16, 6, 18, 29},
    {17, 7, 19, 30},  {18, 8, 20, 31},  {19, 9, 21, 32},  {20, 10, 22, 33}, {21, 11, 23, 34}, {22, 50, 47, 35},
    {48, 12, 25, 36}, {24, 13, 26, 37}, {25, 14, 27, 38}, {26, 15, 28, 39}, {27, 16, 29, 40}, {28, 17, 30, 41},
    {29, 18, 31, 42}, {30, 19, 32, 43}, {31, 20, 33, 44}, {32, 21, 34, 45}, {33, 22, 35, 46}, {34, 23, 48, 46},
    {49, 24, 37, 51}, {36, 25, 38, 51}, {37, 26, 39, 51}, {38, 27, 40, 51}, {39, 28, 41, 51}, {40, 29, 42, 52},
    {41, 30, 43, 52}, {42, 31, 44, 52}, {43, 32, 45, 52}, {44, 33, 46, 52}, {45, -1, 49, 52}, {23, 0, 12, 48},
    {35, 47, 24, 49}, {46, 48, 36, 51}, {11, 52, 0, 23},  {52, -2, 52, -4}, {51, -3, 51, -5}};

static void UtilKeyboard_SetKeyPressed(int index, int pressed) {
    if (index < 0) {
        return;
    }
    if (index < 47) {
        G2_SetOBJMode(sKeyboard->letters[index], GX_OAM_MODE_NORMAL, sKeyPalettes[pressed]);
    } else if (index - 47 < 4) {
        G2_SetOBJMode(sKeyboard->edit[index - 47], GX_OAM_MODE_NORMAL, sKeyPalettes[pressed]);
    } else {
        UtilCell_SetMode(sKeyboard->buttons[index - 51], -1, GX_OAM_MODE_NORMAL, sButtonPalettes[pressed]);
    }
}

static void UtilKeyboard_UpdateCursor(void) {
    int cell;
    switch (sKeyboard->selection) {
        case 47:
            cell = 66;
            break;
        case 48:
            cell = 65;
            break;
        case 49:
            cell = 67;
            break;
        case 50:
            cell = 65;
            break;
        case 51:
        case 52:
            cell = 69;
            break;
        default:
            cell = 64;
            break;
    }

    UtilCellInfo_CopyAttributes(0, cell, UtilCell_GetOam(sKeyboard->cursor, 0));
    UtilCell_SetPriority(sKeyboard->cursor, -1, 2);
    UtilCell_SetPosition(sKeyboard->cursor, -1, sCursorPositions[sKeyboard->selection].x,
                         sCursorPositions[sKeyboard->selection].y);
}

static void UtilKeyboard_MoveSelection(int direction) {
    int old = sKeyboard->selection;

    sKeyboard->selection = sNavigation[old][direction];

    if (sKeyboard->selection == 46 && direction == 3) {
        sKeyboard->previous = old;
    } else if (sKeyboard->selection == 51 && (direction == 1 || direction == 3)) {
        sKeyboard->previous = old;
    } else if (sKeyboard->selection == 52 && (direction == 1 || direction == 3)) {
        if (old != 46) {
            sKeyboard->previous = old;
        }
    } else if (sKeyboard->selection == -1) {
        if (sKeyboard->previous == 35 || sKeyboard->previous == 50) {
            sKeyboard->selection = 35;
        } else {
            sKeyboard->selection = 34;
        }
    } else if (sKeyboard->selection == -2) {
        switch (sKeyboard->previous) {
            case 0:
            case 49:
                sKeyboard->selection = 49;
                break;
            case 1:
            case 36:
                sKeyboard->selection = 36;
                break;
            case 3:
            case 38:
                sKeyboard->selection = 38;
                break;
            case 4:
            case 39:
                sKeyboard->selection = 39;
                break;
            case 5:
            case 40:
                sKeyboard->selection = 40;
                break;
            default:
                sKeyboard->selection = 37;
                break;
        }
    } else if (sKeyboard->selection == -3) {
        switch (sKeyboard->previous) {
            case 6:
            case 41:
                sKeyboard->selection = 41;
                break;
            case 7:
            case 42:
                sKeyboard->selection = 42;
                break;
            case 9:
            case 44:
                sKeyboard->selection = 44;
                break;
            case 10:
            case 45:
                sKeyboard->selection = 45;
                break;
            case 11:
            case 34:
            case 35:
            case 50:
                sKeyboard->selection = 46;
                break;
            default:
                sKeyboard->selection = 43;
                break;
        }
    } else if (sKeyboard->selection == -4) {
        switch (sKeyboard->previous) {
            case 0:
            case 49:
                sKeyboard->selection = 0;
                break;
            case 1:
            case 36:
                sKeyboard->selection = 1;
                break;
            case 3:
            case 38:
                sKeyboard->selection = 3;
                break;
            case 4:
            case 39:
                sKeyboard->selection = 4;
                break;
            case 5:
            case 40:
                sKeyboard->selection = 5;
                break;
            default:
                sKeyboard->selection = 2;
                break;
        }
    } else if (sKeyboard->selection == -5) {
        switch (sKeyboard->previous) {
            case 6:
            case 41:
                sKeyboard->selection = 6;
                break;
            case 7:
            case 42:
                sKeyboard->selection = 7;
                break;
            case 9:
            case 44:
                sKeyboard->selection = 9;
                break;
            case 10:
            case 45:
                sKeyboard->selection = 10;
                break;
            case 11:
            case 34:
                sKeyboard->selection = 11;
                break;
            case 35:
            case 50:
                sKeyboard->selection = 50;
                break;
            default:
                sKeyboard->selection = 8;
                break;
        }
    }
    UtilKeyboard_UpdateCursor();
    UtilSound_Play(8);
}

static inline void HideRow(UtilTask *task, int row, UtilTaskFunc next) {
    int y, x;

    G2_GetOBJPosition(sKeyboard->letters[row * 12], (u32 *)&x, (u32 *)&y);
    y += 12;
    UtilKeyboard_SetRowY(sKeyboard->layout, row, y);
    if (y < 192) {
        return;
    }
    UtilTask_SetFunc(task, next);
}

static void UtilKeyboard_SlideOutButtons(UtilTask *task, void *arg) {
    int x, y;

    G2_GetOBJPosition(UtilCell_GetOam(sKeyboard->buttons[0], 0), (u32 *)&x, (u32 *)&y);
    y += 12;
    UtilKeyboard_SetRowY(sKeyboard->layout, 4, y);
    if (y < 192) {
        return;
    }
    UtilTask_SetFunc(task, UtilKeyboard_SlideOutRow3);
}

static void UtilKeyboard_SlideOutRow3(UtilTask *task, void *arg) {
    HideRow(task, 3, UtilKeyboard_SlideOutRow2);
}

static void UtilKeyboard_SlideOutRow2(UtilTask *task, void *arg) {
    HideRow(task, 2, UtilKeyboard_SlideOutRow1);
}

static void UtilKeyboard_SlideOutRow1(UtilTask *task, void *arg) {
    HideRow(task, 1, UtilKeyboard_SlideOutRow0);
}

static void UtilKeyboard_SlideOutRow0(UtilTask *task, void *arg) {
    HideRow(task, 0, UtilKeyboard_Delete);
}

static void UtilKeyboard_Delete(UtilTask *task, void *arg) {
    int layout, i;
    UtilTask_RemoveLater(0, task);
    for (layout = 0; layout < LAYOUT_COUNT; layout++) {
        for (i = 0; i < ROW_COUNT; i++) {
            UtilFont_DeleteObjCanvas(sKeyboard->labels[layout][i]);
            if (layout == 0) {
                UtilCell_Delete(sKeyboard->text[i]);
            }
        }
    }
    for (i = 0; i < 2; i++) {
        UtilCell_Delete(sKeyboard->buttons[i]);
    }
    for (i = 0; i < 4; i++) {
        UtilObj_FreeOam(sKeyboard->edit[i]);
    }
    for (i = 0; i < CHAR_COUNT; i++) {
        UtilObj_FreeOam(sKeyboard->letters[i]);
    }
    UtilHeap_FreeAndClear(&sKeyboard);
}
