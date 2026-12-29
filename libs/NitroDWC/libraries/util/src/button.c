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

static void func_ov062_0217f898(int y);
static void func_ov062_0217f92c(UtilTask *task, void *arg);
static void func_ov062_0217f998(UtilTask *task, void *arg);
static void func_ov062_0217f9e8(UtilTask *task, void *arg);
static void func_ov062_0217fb74(UtilTask *task, void *arg);
static void func_ov062_0217fbd8(UtilTask *task, void *arg);
static void func_ov062_0217fc50(UtilTask *task, void *arg);

void func_ov062_0217f6cc(int type) {
    int count = sCounts[type];
    int i;

    sBar = func_ov062_02199914(sizeof(ButtonWork), 4);
    sBar->selection = -2;
    sBar->type = type;
    for (i = 0; i < count; i++) {
        sBar->buttons[i] = func_ov062_02198838(0, sButtonCells[type][i], TRUE);
        func_ov062_02198690(sBar->buttons[i], -1, 1);
    }
    sBar->bar = func_ov062_02198838(0, 1, TRUE);
    func_ov062_02198690(sBar->bar, -1, 1);
    func_ov062_0217f898(192);
    sBar->task = func_ov062_0219abe0(0, func_ov062_0217f92c, NULL, UTIL_TASK_PRIORITY_UI);
}

void func_ov062_0217f7c4(void) {
    sBar->closing = TRUE;
    func_ov062_0219ac80(sBar->task, func_ov062_0217fb74);
}

int func_ov062_0217f7f4(void) {
    return sBar->selection;
}

void func_ov062_0217f808(int selection) {
    if (sBar->selection == -1) {
        sBar->selection = selection;
    }
}

void func_ov062_0217f828(int selection) {
    sBar->selection = selection;
}

BOOL func_ov062_0217f83c(void) {
    if (sBar == NULL) {
        return TRUE;
    }
    return !sBar->closing;
}

void func_ov062_0217f868(void) {
    sBar->disabled = FALSE;
}

void func_ov062_0217f880(void) {
    sBar->disabled = TRUE;
}

static void func_ov062_0217f898(int y) {
    int count = sCounts[sBar->type];
    int i;

    func_ov062_021985a0(sBar->bar, -1, sBarPosition.x, y);
    for (i = 0; i < count; i++) {
        func_ov062_021985a0(sBar->buttons[i], -1, sPositions[sSides[sBar->type][i]].x, y + 4);
    }
}

static void func_ov062_0217f92c(UtilTask *task, void *arg) {
    int x, y;

    func_ov062_021986f0(sBar->bar, 0, &x, &y);
    y -= 4;
    func_ov062_0217f898(y);
    if (y > sBarPosition.y) {
        return;
    }
    func_ov062_0217f898(sBarPosition.y);
    func_ov062_0219ac80(task, func_ov062_0217f998);
}

static void func_ov062_0217f998(UtilTask *task, void *arg) {
    sBar->selection = -1;
    sBar->timer++;
    if (sBar->timer < 4) {
        return;
    }
    sBar->timer = 0;
    func_ov062_0219ac80(task, func_ov062_0217f9e8);
}

static void func_ov062_0217f9e8(UtilTask *task, void *arg) {
    int count = sCounts[sBar->type];
    int i;
    int cell;
    UtilRect rect;

    if (!sBar->disabled) {
        if (sBar->selection != -1) {
            return;
        }
        for (i = 0; i < count; i++) {
            func_ov062_021994fc(&sPositions[sSides[sBar->type][i]], &sButtonSize, &rect);
            if (func_ov062_02199e64(&rect)) {
                if (sBar->pressTask != NULL) {
                    break;
                }
                cell = sButtonCells[sBar->type][i];
                func_ov062_02198778(0, cell + 1, func_ov062_02198468(sBar->buttons[i], 0));
                func_ov062_021985a0(sBar->buttons[i], -1, sPositions[sSides[sBar->type][i]].x,
                                    sPositions[sSides[sBar->type][i]].y);
                func_ov062_02198690(sBar->buttons[i], -1, 1);
                sBar->pressTask = func_ov062_0219abe0(0, func_ov062_0217fc50, NULL, 110);
                sBar->selection = i;
                return;
            }
        }
    }
    sBar->selection = -1;
}

static void func_ov062_0217fb74(UtilTask *task, void *arg) {
    int x, y;

    func_ov062_021986f0(sBar->bar, 0, &x, &y);
    y += 4;
    func_ov062_0217f898(y);
    if (y < 192) {
        return;
    }
    func_ov062_0219ac80(task, func_ov062_0217fbd8);
}

static void func_ov062_0217fbd8(UtilTask *task, void *arg) {
    int i;

    func_ov062_0219ac88(0, task);
    if (sBar->pressTask != NULL) {
        func_ov062_0219ac88(0, sBar->pressTask);
    }
    for (i = 0; i < 2; i++) {
        if (sBar->buttons[i] != NULL) {
            func_ov062_021983e8(sBar->buttons[i]);
        }
    }
    func_ov062_021983e8(sBar->bar);
    func_ov062_02199938(&sBar);
}

static void func_ov062_0217fc50(UtilTask *task, void *arg) {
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
        func_ov062_02198778(0, cell, func_ov062_02198468(sBar->buttons[i], 0));
        func_ov062_02198690(sBar->buttons[i], -1, 1);
    }
    func_ov062_0217f898(sBarPosition.y);
    sBar->timer = 0;
    sBar->selection = -1;
    if (sBar->pressTask != NULL) {
        sBar->pressTask = NULL;
        func_ov062_0219ac88(0, task);
    }
}
