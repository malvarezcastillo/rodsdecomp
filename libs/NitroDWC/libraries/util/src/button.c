#include <util_private.h>

typedef struct ButtonWork {
    UtilCell *buttons[2];
    UtilCell *bar;
    UtilTask *task;
    UtilTask *pressTask;
    u16 timer;
    s8 selection;
    u8 type;
    u8 disabled;
    u8 closing;
} ButtonWork; // size: 0x1c

static const UtilPoint sBarPosition = {0, 168};
static const UtilPoint sButtonSize = {120, 16};
static const UtilPoint sPositions[] = {{8, 172}, {132, 172}};
static const u8 sSides[][2] = {{0, 1}, {0, 0}, {0, 0}, {0, 1}, {1, 0}, {1, 0}, {0, 1}};
static const u8 sButtonCells[][2] = {{39, 31}, {37, 0}, {39, 0}, {35, 29}, {33, 0}, {89, 0}, {39, 33}};
static const u8 sCounts[] = {2, 1, 1, 2, 1, 1, 2};
static ButtonWork *sBar;

static void UtilButton_SetY(int y);
static void UtilButton_SlideIn(UtilTask *task, void *arg);
static void UtilButton_WaitOpenDelay(UtilTask *task, void *arg);
static void UtilButton_UpdateInput(UtilTask *task, void *arg);
static void UtilButton_SlideOut(UtilTask *task, void *arg);
static void UtilButton_Delete(UtilTask *task, void *arg);
static void UtilButton_UpdatePress(UtilTask *task, void *arg);

void UtilButton_Open(int type) {
    int count = sCounts[type];
    int i;

    sBar = UtilHeap_AllocClear(sizeof(ButtonWork), 4);
    sBar->selection = -2;
    sBar->type = type;
    for (i = 0; i < count; i++) {
        sBar->buttons[i] = UtilCellInfo_CreateCell(0, sButtonCells[type][i], TRUE);
        UtilCell_SetPriority(sBar->buttons[i], -1, 1);
    }
    sBar->bar = UtilCellInfo_CreateCell(0, 1, TRUE);
    UtilCell_SetPriority(sBar->bar, -1, 1);
    UtilButton_SetY(192);
    sBar->task = UtilTask_Add(0, UtilButton_SlideIn, NULL, UTIL_TASK_PRIORITY_UI);
}

void UtilButton_Close(void) {
    sBar->closing = TRUE;
    UtilTask_SetFunc(sBar->task, UtilButton_SlideOut);
}

int UtilButton_GetSelection(void) {
    return sBar->selection;
}

void UtilButton_SelectIfNone(int selection) {
    if (sBar->selection == -1) {
        sBar->selection = selection;
    }
}

void UtilButton_SetSelection(int selection) {
    sBar->selection = selection;
}

BOOL UtilButton_IsNotClosing(void) {
    if (sBar == NULL) {
        return TRUE;
    }
    return !sBar->closing;
}

void UtilButton_Enable(void) {
    sBar->disabled = FALSE;
}

void UtilButton_Disable(void) {
    sBar->disabled = TRUE;
}

static void UtilButton_SetY(int y) {
    int count = sCounts[sBar->type];
    int i;

    UtilCell_SetPosition(sBar->bar, -1, sBarPosition.x, y);
    for (i = 0; i < count; i++) {
        UtilCell_SetPosition(sBar->buttons[i], -1, sPositions[sSides[sBar->type][i]].x, y + 4);
    }
}

static void UtilButton_SlideIn(UtilTask *task, void *arg) {
    int x, y;

    UtilCell_GetPosition(sBar->bar, 0, &x, &y);
    y -= 4;
    UtilButton_SetY(y);
    if (y > sBarPosition.y) {
        return;
    }
    UtilButton_SetY(sBarPosition.y);
    UtilTask_SetFunc(task, UtilButton_WaitOpenDelay);
}

static void UtilButton_WaitOpenDelay(UtilTask *task, void *arg) {
    sBar->selection = -1;
    sBar->timer++;
    if (sBar->timer < 4) {
        return;
    }
    sBar->timer = 0;
    UtilTask_SetFunc(task, UtilButton_UpdateInput);
}

static void UtilButton_UpdateInput(UtilTask *task, void *arg) {
    int count = sCounts[sBar->type];
    int i;
    int cell;
    UtilRect rect;

    if (!sBar->disabled) {
        if (sBar->selection != -1) {
            return;
        }
        for (i = 0; i < count; i++) {
            UtilFoundation_SetRectFromSize(&sPositions[sSides[sBar->type][i]], &sButtonSize, &rect);
            if (UtilInput_IsTouchPressed(&rect)) {
                if (sBar->pressTask != NULL) {
                    break;
                }
                cell = sButtonCells[sBar->type][i];
                UtilCellInfo_CopyAttributes(0, cell + 1, UtilCell_GetOam(sBar->buttons[i], 0));
                UtilCell_SetPosition(sBar->buttons[i], -1, sPositions[sSides[sBar->type][i]].x,
                                     sPositions[sSides[sBar->type][i]].y);
                UtilCell_SetPriority(sBar->buttons[i], -1, 1);
                sBar->pressTask = UtilTask_Add(0, UtilButton_UpdatePress, NULL, 110);
                sBar->selection = i;
                return;
            }
        }
    }
    sBar->selection = -1;
}

static void UtilButton_SlideOut(UtilTask *task, void *arg) {
    int x, y;

    UtilCell_GetPosition(sBar->bar, 0, &x, &y);
    y += 4;
    UtilButton_SetY(y);
    if (y < 192) {
        return;
    }
    UtilTask_SetFunc(task, UtilButton_Delete);
}

static void UtilButton_Delete(UtilTask *task, void *arg) {
    int i;

    UtilTask_RemoveLater(0, task);
    if (sBar->pressTask != NULL) {
        UtilTask_RemoveLater(0, sBar->pressTask);
    }
    for (i = 0; i < 2; i++) {
        if (sBar->buttons[i] != NULL) {
            UtilCell_Delete(sBar->buttons[i]);
        }
    }
    UtilCell_Delete(sBar->bar);
    UtilHeap_FreeAndClear(&sBar);
}

static void UtilButton_UpdatePress(UtilTask *task, void *arg) {
    int count;
    int i;
    int cell;

    sBar->timer++;
    if (sBar->timer < 16) {
        return;
    }
    count = sCounts[sBar->type];
    for (i = 0; i < count; i++) {
        cell = sButtonCells[sBar->type][i];
        UtilCellInfo_CopyAttributes(0, cell, UtilCell_GetOam(sBar->buttons[i], 0));
        UtilCell_SetPriority(sBar->buttons[i], -1, 1);
    }
    UtilButton_SetY(sBarPosition.y);
    sBar->timer = 0;
    sBar->selection = -1;
    if (sBar->pressTask != NULL) {
        sBar->pressTask = NULL;
        UtilTask_RemoveLater(0, task);
    }
}
