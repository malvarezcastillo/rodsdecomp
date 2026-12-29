#include <util_private.h>

typedef struct ObjWork {
    GXOamAttr oam[UTIL_SCREEN_MAX][128];
    UtilDeque *freeOam[UTIL_SCREEN_MAX];
    UtilTask *task;
} ObjWork; // size: 0x80c

static ObjWork *sObjWork;

static void UtilObj_LoadOamVBlank(UtilTask *task, void *arg);

void UtilObj_Init(void) {
    int i;

    sObjWork = UtilHeap_AllocClear(sizeof(ObjWork), 4);
    MI_CpuFillFast(sObjWork->oam, 0x200, sizeof(sObjWork->oam));
    for (i = 0; i < UTIL_SCREEN_MAX; i++) {
        sObjWork->freeOam[i] = UtilDeque_CreateFromArray(64, sObjWork->oam[i], sizeof(GXOamAttr));
    }
    sObjWork->task = UtilTask_Add(1, UtilObj_LoadOamVBlank, NULL, UTIL_TASK_PRIORITY_VRAM);
}

static void UtilObj_LoadOamVBlank(UtilTask *task, void *arg) {
    DC_FlushRange(sObjWork->oam, sizeof(sObjWork->oam));
    GX_LoadOAM(sObjWork->oam[0], 0, sizeof(sObjWork->oam[0]));
    GXS_LoadOAM(sObjWork->oam[1], 0, sizeof(sObjWork->oam[1]));
}

void UtilObj_Destroy(void) {
    UtilTask_Remove(1, sObjWork->task);
    UtilHeap_FreeAndClear(&sObjWork);
}

GXOamAttr *UtilObj_AllocOam(int screen) {
    return UtilDeque_Pop(sObjWork->freeOam[screen]);
}

void UtilObj_FreeOam(GXOamAttr *oam) {
    int screen = 0;

    G2_SetOBJEffect(oam, GX_OAM_EFFECT_NODISPLAY, 0);
    if (oam >= sObjWork->oam[1]) {
        screen = 1;
    }
    UtilDeque_Push(sObjWork->freeOam[screen], oam);
}

GXOamAttr *UtilObj_GetOam(int screen, int index) {
    return &sObjWork->oam[screen][index];
}
