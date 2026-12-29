#include <util_private.h>

#define STEP_CELL_COUNT 5

typedef struct StepWork {
    UtilCell *cells[STEP_CELL_COUNT];
    UtilTask *task;
    u8 closing;
} StepWork; // size: 0x1c

static const UtilPoint sPositions[STEP_CELL_COUNT] = {{32, 33}, {80, 48}, {104, 33}, {152, 48}, {176, 33}};
static StepWork *sSteps;
static void *sMap;
static const char *sScreens[] = {"char/jtStep1.nsc.l", "char/jtStep2.nsc.l", "char/jtStep3.nsc.l",
                                 "char/jtOption.nsc.l", "char/jtTop.nsc.l"};
static const u8 sCells[][STEP_CELL_COUNT] = {{1, 0, 5, 0, 6}, {4, 0, 2, 0, 6}, {4, 0, 5, 0, 3}};
static const u8 sPalettes[][STEP_CELL_COUNT] = {{2, 1, 3, 1, 3}, {5, 1, 4, 1, 5}, {7, 1, 7, 1, 6}};

static void func_ov062_021933d0(UtilTask *task, void *arg);
static void func_ov062_021934b4(UtilTask *task, void *arg);
static void func_ov062_02193598(UtilTask *task, void *arg);
static void func_ov062_0219367c(UtilTask *task, void *arg);
static void func_ov062_02193760(UtilTask *task, void *arg);
static void func_ov062_02193800(UtilTask *task, void *arg);
static void func_ov062_02193950(UtilTask *task, void *arg);
static void func_ov062_021939e4(UtilTask *task, void *arg);
static void func_ov062_02193ac0(UtilTask *task, void *arg);
static void func_ov062_02193b9c(UtilTask *task, void *arg);
static void func_ov062_02193c78(UtilTask *task, void *arg);
static void func_ov062_02193dc4(UtilTask *task, void *arg);

void func_ov062_021932d4(int step) {
    int i;

    sSteps = func_ov062_02199914(sizeof(StepWork), 4);
    for (i = 0; i < STEP_CELL_COUNT; i++) {
        sSteps->cells[i] = func_ov062_02198838(1, sCells[step][i], TRUE);
        func_ov062_02198690(sSteps->cells[i], -1, 0);
        func_ov062_021985a0(sSteps->cells[i], -1, -42, sPositions[i].y);
        func_ov062_02198520(sSteps->cells[i], -1, GX_OAM_MODE_NORMAL, sPalettes[step][i]);
    }
    sSteps->task = func_ov062_0219abe0(0, func_ov062_021933d0, NULL, UTIL_TASK_PRIORITY_UI);
    func_ov062_02193d7c(step);
    func_ov062_02193240(13);
}

// The cells enter together and stop one by one at their final positions.
static inline void SlideIn(UtilTask *task, int first, UtilTaskFunc next) {
    int y, x;
    int i;

    func_ov062_021986f0(sSteps->cells[first], 0, &x, &y);
    x += 8;
    if (x < sPositions[first].x || x > 256) {
        for (i = first; i < STEP_CELL_COUNT; i++) {
            func_ov062_021985a0(sSteps->cells[i], -1, x, sPositions[i].y);
        }
        return;
    }
    x = sPositions[first].x;
    for (i = first; i < STEP_CELL_COUNT; i++) {
        func_ov062_021985a0(sSteps->cells[i], -1, x, sPositions[i].y);
    }
    func_ov062_0219ac80(task, next);
}

static void func_ov062_021933d0(UtilTask *task, void *arg) {
    SlideIn(task, 0, func_ov062_021934b4);
}

static void func_ov062_021934b4(UtilTask *task, void *arg) {
    SlideIn(task, 1, func_ov062_02193598);
}

static void func_ov062_02193598(UtilTask *task, void *arg) {
    SlideIn(task, 2, func_ov062_0219367c);
}

static void func_ov062_0219367c(UtilTask *task, void *arg) {
    SlideIn(task, 3, func_ov062_02193760);
}

static void func_ov062_02193760(UtilTask *task, void *arg) {
    SlideIn(task, 4, func_ov062_02193800);
}

static void func_ov062_02193800(UtilTask *task, void *arg) {
    func_ov062_0219ac88(0, task);
    sSteps->task = NULL;
}

void func_ov062_02193828(void) {
    sSteps->closing = TRUE;
    sSteps->task = func_ov062_0219abe0(0, func_ov062_02193950, NULL, UTIL_TASK_PRIORITY_UI);
}

void func_ov062_02193868(int step) {
    int i;

    for (i = 0; i < STEP_CELL_COUNT; i += 2) {
        func_ov062_02198778(1, sCells[step][i], func_ov062_02198468(sSteps->cells[i], 0));
        func_ov062_02198690(sSteps->cells[i], -1, 0);
        func_ov062_021985a0(sSteps->cells[i], -1, sPositions[i].x, sPositions[i].y);
        func_ov062_02198520(sSteps->cells[i], -1, GX_OAM_MODE_NORMAL, sPalettes[step][i]);
    }
    func_ov062_02193d7c(step);
}

BOOL func_ov062_02193930(void) {
    return sSteps->task != NULL;
}

static inline void SlideOut(UtilTask *task, int first, UtilTaskFunc next) {
    int y, x;
    int i;

    func_ov062_021986f0(sSteps->cells[first], 0, &x, &y);
    x -= 8;
    if (x > sPositions[first - 1].x) {
        for (i = first; i < STEP_CELL_COUNT; i++) {
            func_ov062_021985a0(sSteps->cells[i], -1, x, sPositions[i].y);
        }
        return;
    }
    x = sPositions[first - 1].x;
    for (i = first; i < STEP_CELL_COUNT; i++) {
        func_ov062_021985a0(sSteps->cells[i], -1, x, sPositions[i].y);
    }
    func_ov062_0219ac80(task, next);
}

static void func_ov062_02193950(UtilTask *task, void *arg) {
    SlideOut(task, 4, func_ov062_021939e4);
}

static void func_ov062_021939e4(UtilTask *task, void *arg) {
    SlideOut(task, 3, func_ov062_02193ac0);
}

static void func_ov062_02193ac0(UtilTask *task, void *arg) {
    SlideOut(task, 2, func_ov062_02193b9c);
}

static void func_ov062_02193b9c(UtilTask *task, void *arg) {
    SlideOut(task, 1, func_ov062_02193c78);
}

static void func_ov062_02193c78(UtilTask *task, void *arg) {
    int x, y;
    int i;

    func_ov062_021986f0(sSteps->cells[0], 0, &x, &y);
    x -= 8;
    for (i = 0; i < STEP_CELL_COUNT; i++) {
        func_ov062_021985a0(sSteps->cells[i], -1, x, sPositions[i].y);
    }
    if (x > 512 - 42 || x < 256) {
        return;
    }
    func_ov062_0219ac88(0, task);
    for (i = 0; i < STEP_CELL_COUNT; i++) {
        func_ov062_021983e8(sSteps->cells[i]);
    }
    func_ov062_02199938(&sSteps);
}

BOOL func_ov062_02193d50(void) {
    if (sSteps == NULL) {
        return TRUE;
    }
    return !sSteps->closing;
}

void func_ov062_02193d7c(int step) {
    sMap = func_ov062_02197fe4(func_ov062_0217fe60(sScreens[step]), NULL, 4);
    func_ov062_0219abe0(1, func_ov062_02193dc4, NULL, UTIL_TASK_PRIORITY_UI);
}

static void func_ov062_02193dc4(UtilTask *task, void *arg) {
    DC_FlushRange(sMap, 0x600);
    GXS_LoadBG1Scr(sMap, 0, 0x600);
    func_ov062_021980d8(sMap);
    func_ov062_0219ac88(1, task);
}
