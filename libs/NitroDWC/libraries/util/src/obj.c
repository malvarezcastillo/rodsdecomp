#include <util_private.h>

typedef struct ObjWork {
    GXOamAttr oam[UTIL_SCREEN_MAX][128];
    UtilDeque *freeOam[UTIL_SCREEN_MAX];
    UtilTask *task;
} ObjWork; // size: 0x80c

static ObjWork *data_ov062_021d268c;

static void func_ov062_0219a38c(UtilTask *task, void *arg);

void func_ov062_0219a2f0(void) {
    int i;

    data_ov062_021d268c = func_ov062_02199914(sizeof(ObjWork), 4);
    MI_CpuFillFast(data_ov062_021d268c->oam, 0x200, sizeof(data_ov062_021d268c->oam));
    for (i = 0; i < UTIL_SCREEN_MAX; i++) {
        data_ov062_021d268c->freeOam[i] = func_ov062_021988b4(64, data_ov062_021d268c->oam[i], sizeof(GXOamAttr));
    }
    data_ov062_021d268c->task = func_ov062_0219abe0(1, func_ov062_0219a38c, NULL, UTIL_TASK_PRIORITY_VRAM);
}

static void func_ov062_0219a38c(UtilTask *task, void *arg) {
    DC_FlushRange(data_ov062_021d268c->oam, sizeof(data_ov062_021d268c->oam));
    GX_LoadOAM(data_ov062_021d268c->oam[0], 0, sizeof(data_ov062_021d268c->oam[0]));
    GXS_LoadOAM(data_ov062_021d268c->oam[1], 0, sizeof(data_ov062_021d268c->oam[1]));
}

void func_ov062_0219a3d4(void) {
    func_ov062_0219aca8(1, data_ov062_021d268c->task);
    func_ov062_02199938(&data_ov062_021d268c);
}

GXOamAttr *func_ov062_0219a400(int screen) {
    return func_ov062_02198968(data_ov062_021d268c->freeOam[screen]);
}

void func_ov062_0219a420(GXOamAttr *oam) {
    int screen = 0;

    G2_SetOBJEffect(oam, GX_OAM_EFFECT_NODISPLAY, 0);
    if (oam >= data_ov062_021d268c->oam[1]) {
        screen = 1;
    }
    func_ov062_02198910(data_ov062_021d268c->freeOam[screen], oam);
}

GXOamAttr *func_ov062_0219a46c(int screen, int index) {
    return &data_ov062_021d268c->oam[screen][index];
}
