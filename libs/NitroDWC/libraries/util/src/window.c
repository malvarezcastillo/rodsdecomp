#include <util_private.h>

#define WINDOW_PLANES (GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ)

typedef struct WindowWork {
    UtilCell *frame;
    UtilCell *text;
    UtilCell *buttons[2];
    UtilCanvas *canvas;
    UtilTask *task;
    u16 timer;
    s8 brightness;
    s8 selection;
    u8 type;
    u8 delay;
    u8 dim;
} WindowWork; // size: 0x20

static const UtilPoint sTextInset = {8, 8};
static const UtilRect sTopRect = {4, 29, 252, 68};
static const u8 sButtonSides[][2] = {{0, 1}, {1, 0}, {0, 1}, {1, 0}, {0, 1}};
static const u8 sButtonCells[][2] = {{27, 25}, {87, 0}, {35, 29}, {89, 0}, {35, 29}};
static const s8 sKeyChoices[][2] = {{1, 0}, {0, -1}, {1, 0}, {0, -1}, {1, 0}};
static const UtilPoint sButtonSizes[] = {{108, 16}, {108, 16}, {120, 16}, {120, 16}, {120, 16}};
static const UtilPoint sSizes[] = {{234, 114}, {234, 114}, {248, 112}, {248, 112}, {100, 112}, {234, 114}};
static const UtilPoint sTextSizes[] = {{216, 80}, {216, 80}, {230, 79}, {230, 79}, {230, 72}, {218, 92}};
static const UtilPoint sPositions[] = {{11, 39}, {11, 39}, {4, 76}, {4, 76}, {4, 84}, {11, 39}};
static const UtilPoint sButtonPositions[][2] = {{{16, 132}, {132, 132}},
                                                {{16, 132}, {132, 132}},
                                                {{9, 167}, {131, 167}},
                                                {{9, 167}, {131, 167}},
                                                {{9, 167}, {131, 167}}};
static const u8 sButtonCounts[] = {2, 1, 2, 1, 2, 0};
static const u8 sFrames[] = {0, 0, 70, 70, 79, 47};
static WindowWork *sWindow;

static void UtilWindow_Dim(UtilTask *task, void *arg);
static void UtilWindow_SlideIn(UtilTask *task, void *arg);
static void UtilWindow_UpdateInput(UtilTask *task, void *arg);
static void UtilWindow_WaitTimeout(UtilTask *task, void *arg);
static void UtilWindow_SetY(int y);
static void UtilWindow_ClipCell(UtilCell *cell, int top);
static void UtilWindow_ShowPressedButton(int index);
static void UtilWindow_WaitCloseDelay(UtilTask *task, void *arg);
static void UtilWindow_SlideOut(UtilTask *task, void *arg);
static void UtilWindow_Undim(UtilTask *task, void *arg);
static void UtilWindow_Delete(UtilTask *task, void *arg);

void UtilWindow_Open(int message, int type, u8 dim, int index, int digit) {
    const u8 effects[] = {1, 1, 0, 0, 1, 1};
    int count;
    const u16 *text;
    int i;

    text = UtilMessage_GetTextWithDigit(gUtilMessages, message, index, digit);
    sWindow = UtilHeap_AllocClear(sizeof(WindowWork), 4);
    sWindow->type = type;
    sWindow->selection = -2;
    sWindow->dim = dim;
    G2_SetBlendBrightness(WINDOW_PLANES, 0);

    sWindow->frame = UtilCellInfo_CreateCell(0, sFrames[type], FALSE);
    UtilCell_SetPosition(sWindow->frame, -1, 256, 0);
    UtilCell_SetPriority(sWindow->frame, -1, 0);
    for (i = 0; i < sButtonCounts[type]; i++) {
        sWindow->buttons[i] = UtilCellInfo_CreateCell(0, sButtonCells[type][i], FALSE);
        UtilCell_SetPosition(sWindow->buttons[i], -1, 256, 0);
        UtilCell_SetPriority(sWindow->buttons[i], -1, 0);
    }

    sWindow->canvas = UtilFont_CreateObjCanvas(0, 32, 12, TRUE, &count, 0);
    sWindow->text = UtilCell_Create(0, count, FALSE);
    UtilFont_DrawTextRect(sWindow->canvas, 0, 0, sTextSizes[type].x, sTextSizes[type].y, 2,
                          UtilCommon_GetTextAlignment(), text);
    UtilFont_ArrangeCell(sWindow->canvas, 256, 0, sWindow->text, 0);
    UtilGraphics_SetWindowPlanes(0, 0, WINDOW_PLANES, FALSE);
    UtilGraphics_SetWindowPlanes(0, 1, WINDOW_PLANES, effects[sWindow->type]);
    UtilGraphics_SetWindowPlanes(0, 3, WINDOW_PLANES, TRUE);
    UtilGraphics_SetWindowPosition(0, 1, &sTopRect);
    UtilWindow_SetY(192);
    GX_SetVisibleWnd(GX_WNDMASK_W0 | GX_WNDMASK_W1);
    if (dim) {
        sWindow->task = UtilTask_Add(1, UtilWindow_Dim, NULL, UTIL_TASK_PRIORITY_UI);
    } else {
        sWindow->task = UtilTask_Add(1, UtilWindow_SlideIn, NULL, UTIL_TASK_PRIORITY_UI);
    }
}

void UtilWindow_Close(void) {
    UtilTask_RemoveLater(0, sWindow->task);
    sWindow->task = UtilTask_Add(1, UtilWindow_WaitCloseDelay, NULL, UTIL_TASK_PRIORITY_UI);
}

int UtilWindow_GetSelection(void) {
    return sWindow->selection;
}

BOOL UtilWindow_IsOpen(void) {
    return sWindow != NULL;
}

static void UtilWindow_Dim(UtilTask *task, void *arg) {
    sWindow->brightness--;
    G2_ChangeBlendBrightness(sWindow->brightness);
    if (sWindow->brightness > -12) {
        return;
    }
    UtilTask_SetFunc(task, UtilWindow_SlideIn);
}

static void UtilWindow_SlideIn(UtilTask *task, void *arg) {
    int x, y;

    UtilCell_GetPosition(sWindow->frame, 0, &x, &y);
    y -= 12;
    if (y > sPositions[sWindow->type].y) {
        UtilWindow_SetY(y);
        return;
    }
    UtilWindow_SetY(sPositions[sWindow->type].y);
    if (sWindow->type == 5) {
        sWindow->task = UtilTask_Add(0, UtilWindow_WaitTimeout, NULL, UTIL_TASK_PRIORITY_UI);
    } else {
        sWindow->task = UtilTask_Add(0, UtilWindow_UpdateInput, NULL, UTIL_TASK_PRIORITY_UI);
    }
    UtilTask_RemoveLater(1, task);
}

static void UtilWindow_UpdateInput(UtilTask *task, void *arg) {
    int i;
    UtilRect rect;

    for (i = 0; i < sButtonCounts[sWindow->type]; i++) {
        UtilFoundation_SetRectFromSize(&sButtonPositions[sWindow->type][sButtonSides[sWindow->type][i]],
                                       &sButtonSizes[sWindow->type], &rect);
        if (UtilInput_IsTouchPressed(&rect)) {
            sWindow->selection = i;
            break;
        }
    }
    if (UtilInput_IsButtonPressed(PAD_BUTTON_A)) {
        sWindow->selection = sKeyChoices[sWindow->type][0];
    }
    if (UtilInput_IsButtonPressed(PAD_BUTTON_B)) {
        sWindow->selection = sKeyChoices[sWindow->type][1];
    }
    for (i = 0; i < sButtonCounts[sWindow->type]; i++) {
        if (sWindow->selection == i) {
            UtilWindow_ShowPressedButton(i);
            return;
        }
    }
    sWindow->selection = -1;
}

static void UtilWindow_WaitTimeout(UtilTask *task, void *arg) {
    sWindow->selection = -1;
    sWindow->timer++;
    if (sWindow->timer < 120) {
        return;
    }
    UtilTask_RemoveLater(0, task);
    sWindow->task = UtilTask_Add(1, UtilWindow_WaitCloseDelay, NULL, UTIL_TASK_PRIORITY_UI);
}

static void UtilWindow_SetY(int y) {
    int i;
    int top, bottom;
    UtilRect rect;

    UtilCell_SetPosition(sWindow->frame, -1, sPositions[sWindow->type].x, y);
    UtilCell_SetPosition(sWindow->text, -1, sPositions[sWindow->type].x + sTextInset.x, y + sTextInset.y);
    UtilWindow_ClipCell(sWindow->frame, y);
    UtilWindow_ClipCell(sWindow->text, y);
    for (i = 0; i < sButtonCounts[sWindow->type]; i++) {
        UtilCell_SetPosition(sWindow->buttons[i], -1, sButtonPositions[sWindow->type][sButtonSides[sWindow->type][i]].x,
                             y + sButtonPositions[sWindow->type][sButtonSides[sWindow->type][i]].y -
                                 sPositions[sWindow->type].y);
        UtilWindow_ClipCell(sWindow->buttons[i], y);
    }
    top = y & 0xff;
    if (top >= 192) {
        top = bottom = 0;
    } else {
        bottom = top + sSizes[sWindow->type].y;
    }
    if (bottom > 192) {
        bottom = 192;
    }
    UtilFoundation_SetRect(sPositions[sWindow->type].x, top, sPositions[sWindow->type].x + sSizes[sWindow->type].x,
                           bottom, &rect);
    UtilGraphics_SetWindowPosition(0, 0, &rect);
}

// Hide sprites that would wrap to the top while the window slides off screen.
static void UtilWindow_ClipCell(UtilCell *cell, int top) {
    int count = UtilCell_GetCount(cell);
    int i;
    int x, y;
    GXOamEffect effect;

    for (i = 0; i < count; i++) {
        UtilCell_GetPosition(cell, i, &x, &y);
        if (y >= top && y < 192) {
            effect = GX_OAM_EFFECT_NONE;
        } else {
            effect = GX_OAM_EFFECT_NODISPLAY;
        }
        UtilCell_SetEffect(cell, i, effect, 0);
    }
}

static void UtilWindow_ShowPressedButton(int index) {
    UtilCellInfo_CopyAttributes(0, sButtonCells[sWindow->type][index] + 1, UtilCell_GetOam(sWindow->buttons[index], 0));
    UtilCell_SetPosition(sWindow->buttons[index], -1,
                         sButtonPositions[sWindow->type][sButtonSides[sWindow->type][index]].x,
                         sButtonPositions[sWindow->type][sButtonSides[sWindow->type][index]].y);
    UtilCell_SetPriority(sWindow->buttons[index], -1, 0);
}

static void UtilWindow_WaitCloseDelay(UtilTask *task, void *arg) {
    sWindow->delay++;
    if (sWindow->delay < 8) {
        return;
    }
    UtilTask_SetFunc(task, UtilWindow_SlideOut);
}

static void UtilWindow_SlideOut(UtilTask *task, void *arg) {
    int x, y;

    UtilCell_GetPosition(sWindow->frame, 0, &x, &y);
    y += 12;
    UtilWindow_SetY(y);
    if (y < 192) {
        return;
    }
    if (sWindow->dim) {
        UtilTask_SetFunc(task, UtilWindow_Undim);
    } else {
        UtilTask_SetFunc(task, UtilWindow_Delete);
    }
}

static void UtilWindow_Undim(UtilTask *task, void *arg) {
    sWindow->brightness++;
    G2_ChangeBlendBrightness(sWindow->brightness);
    if (sWindow->brightness < 0) {
        return;
    }
    UtilTask_SetFunc(task, UtilWindow_Delete);
}

static void UtilWindow_Delete(UtilTask *task, void *arg) {
    int i;

    GX_SetVisibleWnd(GX_WNDMASK_NONE);
    UtilCell_Delete(sWindow->frame);
    UtilCell_Delete(sWindow->text);
    for (i = 0; i < sButtonCounts[sWindow->type]; i++) {
        if (sWindow->buttons[i] != NULL) {
            UtilCell_Delete(sWindow->buttons[i]);
        }
    }
    UtilFont_DeleteObjCanvas(sWindow->canvas);
    UtilTask_RemoveLater(1, task);
    UtilHeap_FreeAndClear(&sWindow);
}
