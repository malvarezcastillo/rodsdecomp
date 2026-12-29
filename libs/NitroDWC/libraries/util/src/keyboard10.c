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

static void UtilKeyboard10_SlideInRow0(UtilTask *task, void *arg);
static void UtilKeyboard10_SlideInRow1(UtilTask *task, void *arg);
static void UtilKeyboard10_SlideInRow2(UtilTask *task, void *arg);
static void UtilKeyboard10_SlideInRow3(UtilTask *task, void *arg);
static void UtilKeyboard10_SlideInButtons(UtilTask *task, void *arg);
static void UtilKeyboard10_UpdateInput(UtilTask *task, void *arg);
static void UtilKeyboard10_UpdateTouchPress(void);
static void UtilKeyboard10_UpdateTouchRelease(void);
static void UtilKeyboard10_UpdateTouchHold(void);
static void UtilKeyboard10_SetHighlight(int index);
static void UtilKeyboard10_UpdateButtons(void);
static void UtilKeyboard10_SetRowY(int row, int y);
static void UtilKeyboard10_SetKeyPressed(int index, int pressed);
static void UtilKeyboard10_UpdateCursor(void);
static void UtilKeyboard10_MoveSelection(int direction);
static void UtilKeyboard10_SlideOutButtons(UtilTask *task, void *arg);
static void UtilKeyboard10_SlideOutRow3(UtilTask *task, void *arg);
static void UtilKeyboard10_SlideOutRow2(UtilTask *task, void *arg);
static void UtilKeyboard10_SlideOutRow1(UtilTask *task, void *arg);
static void UtilKeyboard10_SlideOutRow0(UtilTask *task, void *arg);
static void UtilKeyboard10_Delete(UtilTask *task, void *arg);

void UtilKeyboard10_Open(void) {
    UtilTextBox box = {0, 1, 0, 0};
    int count;
    u16 glyph[2];
    int i, index, j;

    box.width = sDigitSize.x;
    box.height = sDigitSize.y;
    sPad = UtilHeap_AllocClear(sizeof(KeypadWork), 4);
    sPad->key = 0x1f;
    sPad->selection = 0;
    sPad->canDelete = TRUE;
    sPad->canEnter = TRUE;
    sPad->canAdvance = TRUE;

    for (i = 0; i < DIGIT_COUNT; i++) {
        sPad->digits[i] = UtilCellInfo_CreateObj(0, 54);
        G2_SetOBJEffect(sPad->digits[i], GX_OAM_EFFECT_NODISPLAY, 0);
        G2_SetOBJPriority(sPad->digits[i], 3);
    }
    for (i = 0; i < 2; i++) {
        sPad->edit[i] = UtilCellInfo_CreateObj(0, sEditCells[i]);
        G2_SetOBJEffect(sPad->edit[i], GX_OAM_EFFECT_NODISPLAY, 0);
        G2_SetOBJPriority(sPad->edit[i], 3);
    }
    for (i = 0; i < 2; i++) {
        sPad->buttons[i] = UtilCellInfo_CreateCell(0, sButtonCells[i], TRUE);
        UtilCell_SetEffect(sPad->buttons[i], -1, GX_OAM_EFFECT_NODISPLAY, 0);
        UtilCell_SetPriority(sPad->buttons[i], -1, 3);
    }

    glyph[1] = 0;
    for (i = 0; i < ROW_COUNT; i++) {
        sPad->labels[i] = UtilFont_CreateObjCanvas(0, sCanvasSize.x, sCanvasSize.y, FALSE, &count, 0);
        box.x = 0;
        for (j = 0, index = i * 3; j < 3; j++, index++) {
            glyph[0] = sLabels[index];
            UtilFont_DrawTextRect(sPad->labels[i], box.x, box.y, box.width, box.height, 2,
                                  NNS_G2D_HORIZONTALALIGN_CENTER | NNS_G2D_VERTICALALIGN_MIDDLE, glyph);
            box.x += 32;
        }
        sPad->text[i] = UtilCell_Create(0, count, FALSE);
    }
    sPad->cursor = UtilCellInfo_CreateCell(0, 68, TRUE);
    UtilCell_SetEffect(sPad->cursor, -1, GX_OAM_EFFECT_NODISPLAY, 0);
    UtilCell_SetPriority(sPad->cursor, -1, 2);
    sPad->task = UtilTask_Add(0, UtilKeyboard10_SlideInRow0, NULL, UTIL_TASK_PRIORITY_UI);
    UtilKeyboard10_SetRowY(0, 192);
}

void UtilKeyboard10_Close(void) {
    UtilCell_Delete(sPad->cursor);
    UtilTask_SetFunc(sPad->task, UtilKeyboard10_SlideOutButtons);
}

int UtilKeyboard10_GetKey(void) {
    return sPad->key;
}

void UtilKeyboard10_SetDeleteEnabled(BOOL enabled) {
    sPad->canDelete = enabled;
}

void UtilKeyboard10_SetDigitInputEnabled(BOOL enabled) {
    sPad->canEnter = enabled;
}

void UtilKeyboard10_SetAdvanceEnabled(BOOL enabled) {
    sPad->canAdvance = enabled;
}

BOOL UtilKeyboard10_IsOpen(void) {
    return sPad != NULL;
}

static const UtilPoint sEditPositions[] = {{114, 145}, {146, 145}};

static inline void ShowRow(UtilTask *task, int row, UtilTaskFunc next) {
    int y, x;

    G2_GetOBJPosition(sPad->digits[row * 3], (u32 *)&x, (u32 *)&y);
    y -= 12;
    if (y > sDigitPositions[row * 3].y) {
        UtilKeyboard10_SetRowY(row, y);
        return;
    }
    UtilKeyboard10_SetRowY(row, sDigitPositions[row * 3].y);
    UtilKeyboard10_SetRowY(row + 1, 192);
    UtilTask_SetFunc(task, next);
}

static void UtilKeyboard10_SlideInRow0(UtilTask *task, void *arg) {
    ShowRow(task, 0, UtilKeyboard10_SlideInRow1);
}

static void UtilKeyboard10_SlideInRow1(UtilTask *task, void *arg) {
    ShowRow(task, 1, UtilKeyboard10_SlideInRow2);
}

static void UtilKeyboard10_SlideInRow2(UtilTask *task, void *arg) {
    ShowRow(task, 2, UtilKeyboard10_SlideInRow3);
}

static void UtilKeyboard10_SlideInRow3(UtilTask *task, void *arg) {
    ShowRow(task, 3, UtilKeyboard10_SlideInButtons);
}

static void UtilKeyboard10_SlideInButtons(UtilTask *task, void *arg) {
    int x, y;

    UtilCell_GetPosition(sPad->buttons[0], 0, &x, &y);
    y -= 12;
    if (y > sButtonPositions[0].y) {
        UtilKeyboard10_SetRowY(4, y);
        return;
    }
    UtilKeyboard10_SetRowY(4, sButtonPositions[0].y);
    UtilKeyboard10_UpdateCursor();
    UtilTask_SetFunc(task, UtilKeyboard10_UpdateInput);
}

static void UtilKeyboard10_UpdateInput(UtilTask *task, void *arg) {
    UtilKeyboard10_UpdateTouchPress();
    UtilKeyboard10_UpdateTouchRelease();
    UtilKeyboard10_UpdateTouchHold();
    UtilKeyboard10_UpdateButtons();
}

static void UtilKeyboard10_UpdateTouchPress(void) {
    UtilRect rect;
    int i;

    if (!UtilInput_IsTouchPressed(&gUtilScreenRect)) {
        return;
    }
    sPad->pressed = -1;
    for (i = 0; i < DIGIT_COUNT; i++) {
        UtilFoundation_SetRectFromSize(&sDigitPositions[i], &sDigitSize, &rect);
        if (UtilInput_IsTouchPressed(&rect)) {
            if (!sPad->canEnter) {
                UtilSound_Play(9);
                return;
            }
            UtilSound_Play(0);
            sPad->pressed = i;
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        UtilFoundation_SetRectFromSize(&sEditPositions[i], &sEditSize, &rect);
        if (UtilInput_IsTouchPressed(&rect)) {
            if ((i == 0 && !sPad->canDelete) || (i == 1 && !sPad->canAdvance)) {
                UtilSound_Play(9);
                return;
            }
            UtilSound_Play(0);
            sPad->pressed = i + 10;
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        UtilFoundation_SetRectFromSize(&sButtonPositions[i], &sButtonSize, &rect);
        if (UtilInput_IsTouchPressed(&rect)) {
            UtilSound_Play(0);
            sPad->pressed = i + 12;
            return;
        }
    }
}

static void UtilKeyboard10_UpdateTouchRelease(void) {
    UtilRect rect;
    int i;

    sPad->key = 0;
    if (!UtilInput_IsTouchReleased(&gUtilScreenRect)) {
        return;
    }
    for (i = 0; i < DIGIT_COUNT; i++) {
        UtilFoundation_SetRectFromSize(&sDigitPositions[i], &sDigitSize, &rect);
        if (UtilInput_IsTouchReleased(&rect)) {
            if (sPad->pressed != i) {
                return;
            }
            sPad->key = sDigitKeys[i];
            sPad->selection = i;
            UtilKeyboard10_UpdateCursor();
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        UtilFoundation_SetRectFromSize(&sEditPositions[i], &sEditSize, &rect);
        if (UtilInput_IsTouchReleased(&rect)) {
            if (sPad->pressed != i + 10) {
                return;
            }
            sPad->key = sEditKeys[i];
            sPad->selection = i + 10;
            UtilKeyboard10_UpdateCursor();
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        UtilFoundation_SetRectFromSize(&sButtonPositions[i], &sButtonSize, &rect);
        if (UtilInput_IsTouchReleased(&rect)) {
            if (sPad->pressed != i + 12) {
                return;
            }
            sPad->key = sButtonKeys[i];
            sPad->selection = i + 12;
            UtilKeyboard10_UpdateCursor();
            return;
        }
    }
}

static void UtilKeyboard10_UpdateTouchHold(void) {
    UtilRect rect;
    int i;

    if (UtilInput_IsTouchHeld(&gUtilScreenRect)) {
        for (i = 0; i < DIGIT_COUNT; i++) {
            UtilFoundation_SetRectFromSize(&sDigitPositions[i], &sDigitSize, &rect);
            if (UtilInput_IsTouchHeld(&rect)) {
                if (sPad->pressed != i) {
                    goto clear;
                }
                UtilKeyboard10_SetHighlight(i);
                goto reset;
            }
        }
        for (i = 0; i < 2; i++) {
            UtilFoundation_SetRectFromSize(&sEditPositions[i], &sEditSize, &rect);
            if (UtilInput_IsTouchHeld(&rect)) {
                if (sPad->pressed != i + 10) {
                    goto clear;
                }
                UtilKeyboard10_SetHighlight(i + 10);
                if (i == 0) {
                    sPad->repeat++;
                    if (sPad->repeat < 40) {
                        return;
                    }
                    if (!sPad->canDelete) {
                        UtilSound_Play(9);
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
            UtilFoundation_SetRectFromSize(&sButtonPositions[i], &sButtonSize, &rect);
            if (UtilInput_IsTouchHeld(&rect)) {
                if (sPad->pressed != i + 12) {
                    goto clear;
                }
                UtilKeyboard10_SetHighlight(i + 12);
                goto reset;
            }
        }
    }
clear:
    UtilKeyboard10_SetHighlight(-1);
reset:
    sPad->repeat = 0;
}

static void UtilKeyboard10_SetHighlight(int index) {
    if (index == sPad->highlighted) {
        return;
    }
    UtilKeyboard10_SetKeyPressed(index, TRUE);
    UtilKeyboard10_SetKeyPressed(sPad->highlighted, FALSE);
    sPad->highlighted = index;
}

static void UtilKeyboard10_UpdateButtons(void) {
    int selection;

    if (UtilInput_IsButtonRepeated(PAD_KEY_LEFT)) {
        UtilKeyboard10_MoveSelection(0);
    }
    if (UtilInput_IsButtonRepeated(PAD_KEY_UP)) {
        UtilKeyboard10_MoveSelection(1);
    }
    if (UtilInput_IsButtonRepeated(PAD_KEY_RIGHT)) {
        UtilKeyboard10_MoveSelection(2);
    }
    if (UtilInput_IsButtonRepeated(PAD_KEY_DOWN)) {
        UtilKeyboard10_MoveSelection(3);
    }
    if (UtilInput_IsButtonPressed(PAD_BUTTON_A)) {
        selection = sPad->selection;
        if (selection < 10) {
            if (sPad->canEnter) {
                sPad->key = sDigitKeys[selection];
            } else {
                UtilSound_Play(9);
            }
            return;
        }
        if (selection - 10 < 2) {
            if ((selection - 10 == 0 && !sPad->canDelete) || (selection - 10 == 1 && !sPad->canAdvance)) {
                UtilSound_Play(9);
                return;
            }
            sPad->key = sEditKeys[selection - 10];
            return;
        }
        sPad->key = sButtonKeys[selection - 12];
    }
    if (UtilInput_IsButtonRepeated(PAD_BUTTON_B)) {
        if (!sPad->canDelete) {
            if (sPad->errorPlayed) {
                return;
            }
            UtilSound_Play(9);
            sPad->errorPlayed = TRUE;
            return;
        }
        sPad->key = 0x10;
        return;
    }
    if (UtilInput_IsButtonReleased(PAD_BUTTON_B)) {
        sPad->errorPlayed = FALSE;
    }
}

static void UtilKeyboard10_SetRowY(int row, int y) {
    u8 digits[] = {3, 3, 3, 1, 0};
    u8 edits[] = {0, 0, 0, 2, 0};
    u8 buttons[] = {0, 0, 0, 0, 2};
    int index, i;

    for (index = row * 3, i = 0; i < digits[row]; i++, index++) {
        G2_SetOBJEffect(sPad->digits[index], GX_OAM_EFFECT_NONE, 0);
        G2_SetOBJPosition(sPad->digits[index], sDigitPositions[index].x, y);
    }
    if (row < 4) {
        UtilFont_ArrangeCell(sPad->labels[row], sDigitPositions[row * 3].x, y, sPad->text[row], 2);
    }
    for (i = 0; i < edits[row]; i++) {
        G2_SetOBJEffect(sPad->edit[i], GX_OAM_EFFECT_NONE, 0);
        G2_SetOBJPosition(sPad->edit[i], sEditPositions[i].x, y);
    }
    for (i = 0; i < buttons[row]; i++) {
        UtilCell_SetEffect(sPad->buttons[i], -1, GX_OAM_EFFECT_NONE, 0);
        UtilCell_SetPosition(sPad->buttons[i], -1, sButtonPositions[i].x, y);
    }
}

static const s8 sNavigation[][4] = {{2, 12, 1, 3},  {0, 13, 2, 4},  {1, 13, 0, 5},  {5, 0, 4, 6},    {3, 1, 5, 7},
                                    {4, 2, 3, 8},   {8, 3, 7, 9},   {6, 4, 8, 10},  {7, 5, 6, 11},   {11, 6, 10, 12},
                                    {9, 7, 11, 13}, {10, 8, 9, 13}, {13, 9, 13, 0}, {12, -1, 12, -2}};

static void UtilKeyboard10_SetKeyPressed(int index, int pressed) {
    if (index < 0) {
        return;
    }
    if (index < 10) {
        G2_SetOBJMode(sPad->digits[index], GX_OAM_MODE_NORMAL, sKeyPalettes[pressed]);
    } else if (index - 10 < 2) {
        G2_SetOBJMode(sPad->edit[index - 10], GX_OAM_MODE_NORMAL, sKeyPalettes[pressed]);
    } else {
        UtilCell_SetMode(sPad->buttons[index - 12], -1, GX_OAM_MODE_NORMAL, sButtonPalettes[pressed]);
    }
}

static void UtilKeyboard10_UpdateCursor(void) {
    int cell = sPad->selection <= 11 ? 68 : 69;

    UtilCellInfo_CopyAttributes(0, cell, UtilCell_GetOam(sPad->cursor, 0));
    UtilCell_SetPriority(sPad->cursor, -1, 2);
    UtilCell_SetPosition(sPad->cursor, -1, sCursorPositions[sPad->selection].x, sCursorPositions[sPad->selection].y);
}

static void UtilKeyboard10_MoveSelection(int direction) {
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
    UtilKeyboard10_UpdateCursor();
    UtilSound_Play(8);
}

static inline void HideRow(UtilTask *task, int row, UtilTaskFunc next) {
    int y, x;

    G2_GetOBJPosition(sPad->digits[row * 3], (u32 *)&x, (u32 *)&y);
    y += 12;
    UtilKeyboard10_SetRowY(row, y);
    if (y < 192) {
        return;
    }
    UtilTask_SetFunc(task, next);
}

static void UtilKeyboard10_SlideOutButtons(UtilTask *task, void *arg) {
    int x, y;

    G2_GetOBJPosition(UtilCell_GetOam(sPad->buttons[0], 0), (u32 *)&x, (u32 *)&y);
    y += 12;
    UtilKeyboard10_SetRowY(4, y);
    if (y < 192) {
        return;
    }
    UtilTask_SetFunc(task, UtilKeyboard10_SlideOutRow3);
}

static void UtilKeyboard10_SlideOutRow3(UtilTask *task, void *arg) {
    HideRow(task, 3, UtilKeyboard10_SlideOutRow2);
}

static void UtilKeyboard10_SlideOutRow2(UtilTask *task, void *arg) {
    HideRow(task, 2, UtilKeyboard10_SlideOutRow1);
}

static void UtilKeyboard10_SlideOutRow1(UtilTask *task, void *arg) {
    HideRow(task, 1, UtilKeyboard10_SlideOutRow0);
}

static void UtilKeyboard10_SlideOutRow0(UtilTask *task, void *arg) {
    HideRow(task, 0, UtilKeyboard10_Delete);
}

static void UtilKeyboard10_Delete(UtilTask *task, void *arg) {
    int i;

    UtilTask_RemoveLater(0, task);
    for (i = 0; i < ROW_COUNT; i++) {
        UtilCell_Delete(sPad->text[i]);
        UtilFont_DeleteObjCanvas(sPad->labels[i]);
    }
    for (i = 0; i < 2; i++) {
        UtilCell_Delete(sPad->buttons[i]);
    }
    for (i = 0; i < 2; i++) {
        UtilObj_FreeOam(sPad->edit[i]);
    }
    for (i = 0; i < DIGIT_COUNT; i++) {
        UtilObj_FreeOam(sPad->digits[i]);
    }
    UtilHeap_FreeAndClear(&sPad);
}
