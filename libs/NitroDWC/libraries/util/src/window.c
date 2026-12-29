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

static void func_ov062_02194894(UtilTask *task, void *arg);
static void func_ov062_021948f4(UtilTask *task, void *arg);
static void func_ov062_021949c8(UtilTask *task, void *arg);
static void func_ov062_02194b24(UtilTask *task, void *arg);
static void func_ov062_02194b90(int y);
static void func_ov062_02194d38(UtilCell *cell, int top);
static void func_ov062_02194dc4(int index);
static void func_ov062_02194e84(UtilTask *task, void *arg);
static void func_ov062_02194ec0(UtilTask *task, void *arg);
static void func_ov062_02194f50(UtilTask *task, void *arg);
static void func_ov062_02194fac(UtilTask *task, void *arg);

void func_ov062_021944f4(int message, int type, u8 dim, int index, int digit) {
    const u8 effects[] = {1, 1, 0, 0, 1, 1};
    int count;
    const u16 *text;
    int i;

    text = func_ov062_02184094(gUtilMessages, message, index, digit);
    sWindow = func_ov062_02199914(sizeof(WindowWork), 4);
    sWindow->type = type;
    sWindow->selection = -2;
    sWindow->dim = dim;
    G2_SetBlendBrightness(WINDOW_PLANES, 0);

    sWindow->frame = func_ov062_02198838(0, sFrames[type], FALSE);
    func_ov062_021985a0(sWindow->frame, -1, 256, 0);
    func_ov062_02198690(sWindow->frame, -1, 0);
    for (i = 0; i < sButtonCounts[type]; i++) {
        sWindow->buttons[i] = func_ov062_02198838(0, sButtonCells[type][i], FALSE);
        func_ov062_021985a0(sWindow->buttons[i], -1, 256, 0);
        func_ov062_02198690(sWindow->buttons[i], -1, 0);
    }

    sWindow->canvas = func_ov062_02198e20(0, 32, 12, TRUE, &count, 0);
    sWindow->text = func_ov062_0219828c(0, count, FALSE);
    func_ov062_02199348(sWindow->canvas, 0, 0, sTextSizes[type].x, sTextSizes[type].y, 2, func_ov062_021800b8(), text);
    func_ov062_0219941c(sWindow->canvas, 256, 0, sWindow->text, 0);
    func_ov062_021996f8(0, 0, WINDOW_PLANES, FALSE);
    func_ov062_021996f8(0, 1, WINDOW_PLANES, effects[sWindow->type]);
    func_ov062_021996f8(0, 3, WINDOW_PLANES, TRUE);
    func_ov062_021995e0(0, 1, &sTopRect);
    func_ov062_02194b90(192);
    GX_SetVisibleWnd(GX_WNDMASK_W0 | GX_WNDMASK_W1);
    if (dim) {
        sWindow->task = func_ov062_0219abe0(1, func_ov062_02194894, NULL, UTIL_TASK_PRIORITY_UI);
    } else {
        sWindow->task = func_ov062_0219abe0(1, func_ov062_021948f4, NULL, UTIL_TASK_PRIORITY_UI);
    }
}

void func_ov062_02194820(void) {
    func_ov062_0219ac88(0, sWindow->task);
    sWindow->task = func_ov062_0219abe0(1, func_ov062_02194e84, NULL, UTIL_TASK_PRIORITY_UI);
}

int func_ov062_02194864(void) {
    return sWindow->selection;
}

BOOL func_ov062_02194878(void) {
    return sWindow != NULL;
}

static void func_ov062_02194894(UtilTask *task, void *arg) {
    sWindow->brightness--;
    G2_ChangeBlendBrightness(sWindow->brightness);
    if (sWindow->brightness > -12) {
        return;
    }
    func_ov062_0219ac80(task, func_ov062_021948f4);
}

static void func_ov062_021948f4(UtilTask *task, void *arg) {
    int x, y;

    func_ov062_021986f0(sWindow->frame, 0, &x, &y);
    y -= 12;
    if (y > sPositions[sWindow->type].y) {
        func_ov062_02194b90(y);
        return;
    }
    func_ov062_02194b90(sPositions[sWindow->type].y);
    if (sWindow->type == 5) {
        sWindow->task = func_ov062_0219abe0(0, func_ov062_02194b24, NULL, UTIL_TASK_PRIORITY_UI);
    } else {
        sWindow->task = func_ov062_0219abe0(0, func_ov062_021949c8, NULL, UTIL_TASK_PRIORITY_UI);
    }
    func_ov062_0219ac88(1, task);
}

static void func_ov062_021949c8(UtilTask *task, void *arg) {
    int i;
    UtilRect rect;

    for (i = 0; i < sButtonCounts[sWindow->type]; i++) {
        func_ov062_021994fc(&sButtonPositions[sWindow->type][sButtonSides[sWindow->type][i]],
                            &sButtonSizes[sWindow->type], &rect);
        if (func_ov062_02199e64(&rect)) {
            sWindow->selection = i;
            break;
        }
    }
    if (func_ov062_02199d1c(PAD_BUTTON_A)) {
        sWindow->selection = sKeyChoices[sWindow->type][0];
    }
    if (func_ov062_02199d1c(PAD_BUTTON_B)) {
        sWindow->selection = sKeyChoices[sWindow->type][1];
    }
    for (i = 0; i < sButtonCounts[sWindow->type]; i++) {
        if (sWindow->selection == i) {
            func_ov062_02194dc4(i);
            return;
        }
    }
    sWindow->selection = -1;
}

static void func_ov062_02194b24(UtilTask *task, void *arg) {
    sWindow->selection = -1;
    sWindow->timer++;
    if (sWindow->timer < 120) {
        return;
    }
    func_ov062_0219ac88(0, task);
    sWindow->task = func_ov062_0219abe0(1, func_ov062_02194e84, NULL, UTIL_TASK_PRIORITY_UI);
}

static void func_ov062_02194b90(int y) {
    int i;
    int top, bottom;
    UtilRect rect;

    func_ov062_021985a0(sWindow->frame, -1, sPositions[sWindow->type].x, y);
    func_ov062_021985a0(sWindow->text, -1, sPositions[sWindow->type].x + sTextInset.x, y + sTextInset.y);
    func_ov062_02194d38(sWindow->frame, y);
    func_ov062_02194d38(sWindow->text, y);
    for (i = 0; i < sButtonCounts[sWindow->type]; i++) {
        func_ov062_021985a0(sWindow->buttons[i], -1, sButtonPositions[sWindow->type][sButtonSides[sWindow->type][i]].x,
                            y + sButtonPositions[sWindow->type][sButtonSides[sWindow->type][i]].y -
                                sPositions[sWindow->type].y);
        func_ov062_02194d38(sWindow->buttons[i], y);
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
    func_ov062_021994e4(sPositions[sWindow->type].x, top, sPositions[sWindow->type].x + sSizes[sWindow->type].x, bottom,
                        &rect);
    func_ov062_021995e0(0, 0, &rect);
}

// Hide sprites that would wrap to the top while the window slides off screen.
static void func_ov062_02194d38(UtilCell *cell, int top) {
    int count = func_ov062_02198474(cell);
    int i;
    int x, y;
    GXOamEffect effect;

    for (i = 0; i < count; i++) {
        func_ov062_021986f0(cell, i, &x, &y);
        if (y >= top && y < 192) {
            effect = GX_OAM_EFFECT_NONE;
        } else {
            effect = GX_OAM_EFFECT_NODISPLAY;
        }
        func_ov062_0219847c(cell, i, effect, 0);
    }
}

static void func_ov062_02194dc4(int index) {
    func_ov062_02198778(0, sButtonCells[sWindow->type][index] + 1, func_ov062_02198468(sWindow->buttons[index], 0));
    func_ov062_021985a0(sWindow->buttons[index], -1,
                        sButtonPositions[sWindow->type][sButtonSides[sWindow->type][index]].x,
                        sButtonPositions[sWindow->type][sButtonSides[sWindow->type][index]].y);
    func_ov062_02198690(sWindow->buttons[index], -1, 0);
}

static void func_ov062_02194e84(UtilTask *task, void *arg) {
    sWindow->delay++;
    if (sWindow->delay < 8) {
        return;
    }
    func_ov062_0219ac80(task, func_ov062_02194ec0);
}

static void func_ov062_02194ec0(UtilTask *task, void *arg) {
    int x, y;

    func_ov062_021986f0(sWindow->frame, 0, &x, &y);
    y += 12;
    func_ov062_02194b90(y);
    if (y < 192) {
        return;
    }
    if (sWindow->dim) {
        func_ov062_0219ac80(task, func_ov062_02194f50);
    } else {
        func_ov062_0219ac80(task, func_ov062_02194fac);
    }
}

static void func_ov062_02194f50(UtilTask *task, void *arg) {
    sWindow->brightness++;
    G2_ChangeBlendBrightness(sWindow->brightness);
    if (sWindow->brightness < 0) {
        return;
    }
    func_ov062_0219ac80(task, func_ov062_02194fac);
}

static void func_ov062_02194fac(UtilTask *task, void *arg) {
    int i;

    GX_SetVisibleWnd(GX_WNDMASK_NONE);
    func_ov062_021983e8(sWindow->frame);
    func_ov062_021983e8(sWindow->text);
    for (i = 0; i < sButtonCounts[sWindow->type]; i++) {
        if (sWindow->buttons[i] != NULL) {
            func_ov062_021983e8(sWindow->buttons[i]);
        }
    }
    func_ov062_02198efc(sWindow->canvas);
    func_ov062_0219ac88(1, task);
    func_ov062_02199938(&sWindow);
}
