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

static void UtilStep_SlideInCell0(UtilTask *task, void *arg);
static void UtilStep_SlideInCell1(UtilTask *task, void *arg);
static void UtilStep_SlideInCell2(UtilTask *task, void *arg);
static void UtilStep_SlideInCell3(UtilTask *task, void *arg);
static void UtilStep_SlideInCell4(UtilTask *task, void *arg);
static void UtilStep_EndSlideIn(UtilTask *task, void *arg);
static void UtilStep_SlideOutCell4(UtilTask *task, void *arg);
static void UtilStep_SlideOutCell3(UtilTask *task, void *arg);
static void UtilStep_SlideOutCell2(UtilTask *task, void *arg);
static void UtilStep_SlideOutCell1(UtilTask *task, void *arg);
static void UtilStep_SlideOutAndDelete(UtilTask *task, void *arg);
static void UtilStep_LoadMapVBlank(UtilTask *task, void *arg);

void UtilStep_Open(int step) {
    int i;

    sSteps = UtilHeap_AllocClear(sizeof(StepWork), 4);
    for (i = 0; i < STEP_CELL_COUNT; i++) {
        sSteps->cells[i] = UtilCellInfo_CreateCell(1, sCells[step][i], TRUE);
        UtilCell_SetPriority(sSteps->cells[i], -1, 0);
        UtilCell_SetPosition(sSteps->cells[i], -1, -42, sPositions[i].y);
        UtilCell_SetMode(sSteps->cells[i], -1, GX_OAM_MODE_NORMAL, sPalettes[step][i]);
    }
    sSteps->task = UtilTask_Add(0, UtilStep_SlideInCell0, NULL, UTIL_TASK_PRIORITY_UI);
    UtilStep_LoadMap(step);
    UtilSound_Play(13);
}

// The cells enter together and stop one by one at their final positions.
static inline void SlideIn(UtilTask *task, int first, UtilTaskFunc next) {
    int y, x;
    int i;

    UtilCell_GetPosition(sSteps->cells[first], 0, &x, &y);
    x += 8;
    if (x < sPositions[first].x || x > 256) {
        for (i = first; i < STEP_CELL_COUNT; i++) {
            UtilCell_SetPosition(sSteps->cells[i], -1, x, sPositions[i].y);
        }
        return;
    }
    x = sPositions[first].x;
    for (i = first; i < STEP_CELL_COUNT; i++) {
        UtilCell_SetPosition(sSteps->cells[i], -1, x, sPositions[i].y);
    }
    UtilTask_SetFunc(task, next);
}

static void UtilStep_SlideInCell0(UtilTask *task, void *arg) {
    SlideIn(task, 0, UtilStep_SlideInCell1);
}

static void UtilStep_SlideInCell1(UtilTask *task, void *arg) {
    SlideIn(task, 1, UtilStep_SlideInCell2);
}

static void UtilStep_SlideInCell2(UtilTask *task, void *arg) {
    SlideIn(task, 2, UtilStep_SlideInCell3);
}

static void UtilStep_SlideInCell3(UtilTask *task, void *arg) {
    SlideIn(task, 3, UtilStep_SlideInCell4);
}

static void UtilStep_SlideInCell4(UtilTask *task, void *arg) {
    SlideIn(task, 4, UtilStep_EndSlideIn);
}

static void UtilStep_EndSlideIn(UtilTask *task, void *arg) {
    UtilTask_RemoveLater(0, task);
    sSteps->task = NULL;
}

void UtilStep_Close(void) {
    sSteps->closing = TRUE;
    sSteps->task = UtilTask_Add(0, UtilStep_SlideOutCell4, NULL, UTIL_TASK_PRIORITY_UI);
}

void UtilStep_Change(int step) {
    int i;

    for (i = 0; i < STEP_CELL_COUNT; i += 2) {
        UtilCellInfo_CopyAttributes(1, sCells[step][i], UtilCell_GetOam(sSteps->cells[i], 0));
        UtilCell_SetPriority(sSteps->cells[i], -1, 0);
        UtilCell_SetPosition(sSteps->cells[i], -1, sPositions[i].x, sPositions[i].y);
        UtilCell_SetMode(sSteps->cells[i], -1, GX_OAM_MODE_NORMAL, sPalettes[step][i]);
    }
    UtilStep_LoadMap(step);
}

BOOL UtilStep_IsSliding(void) {
    return sSteps->task != NULL;
}

static inline void SlideOut(UtilTask *task, int first, UtilTaskFunc next) {
    int y, x;
    int i;

    UtilCell_GetPosition(sSteps->cells[first], 0, &x, &y);
    x -= 8;
    if (x > sPositions[first - 1].x) {
        for (i = first; i < STEP_CELL_COUNT; i++) {
            UtilCell_SetPosition(sSteps->cells[i], -1, x, sPositions[i].y);
        }
        return;
    }
    x = sPositions[first - 1].x;
    for (i = first; i < STEP_CELL_COUNT; i++) {
        UtilCell_SetPosition(sSteps->cells[i], -1, x, sPositions[i].y);
    }
    UtilTask_SetFunc(task, next);
}

static void UtilStep_SlideOutCell4(UtilTask *task, void *arg) {
    SlideOut(task, 4, UtilStep_SlideOutCell3);
}

static void UtilStep_SlideOutCell3(UtilTask *task, void *arg) {
    SlideOut(task, 3, UtilStep_SlideOutCell2);
}

static void UtilStep_SlideOutCell2(UtilTask *task, void *arg) {
    SlideOut(task, 2, UtilStep_SlideOutCell1);
}

static void UtilStep_SlideOutCell1(UtilTask *task, void *arg) {
    SlideOut(task, 1, UtilStep_SlideOutAndDelete);
}

static void UtilStep_SlideOutAndDelete(UtilTask *task, void *arg) {
    int x, y;
    int i;

    UtilCell_GetPosition(sSteps->cells[0], 0, &x, &y);
    x -= 8;
    for (i = 0; i < STEP_CELL_COUNT; i++) {
        UtilCell_SetPosition(sSteps->cells[i], -1, x, sPositions[i].y);
    }
    if (x > 512 - 42 || x < 256) {
        return;
    }
    UtilTask_RemoveLater(0, task);
    for (i = 0; i < STEP_CELL_COUNT; i++) {
        UtilCell_Delete(sSteps->cells[i]);
    }
    UtilHeap_FreeAndClear(&sSteps);
}

BOOL UtilStep_IsNotClosing(void) {
    if (sSteps == NULL) {
        return TRUE;
    }
    return !sSteps->closing;
}

void UtilStep_LoadMap(int step) {
    sMap = UtilArchive_LoadFile(UtilCommon_GetLocalizedPath(sScreens[step]), NULL, 4);
    UtilTask_Add(1, UtilStep_LoadMapVBlank, NULL, UTIL_TASK_PRIORITY_UI);
}

static void UtilStep_LoadMapVBlank(UtilTask *task, void *arg) {
    DC_FlushRange(sMap, 0x600);
    GXS_LoadBG1Scr(sMap, 0, 0x600);
    UtilArchive_UnloadFile(sMap);
    UtilTask_RemoveLater(1, task);
}
