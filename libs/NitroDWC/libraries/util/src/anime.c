#include <util_private.h>

typedef struct AnimeWork {
    UtilTask *task;
    GXOamAttr *oam;
    u8 type;
    u8 frame;
} AnimeWork; // size: 0xc

static const u8 sPalettes[] = {14, 4, 5};
static AnimeWork *sAnime;

static void UtilAnime_Update(UtilTask *task, void *arg);

void UtilAnime_Create(int type) {
    sAnime = UtilHeap_AllocClear(sizeof(AnimeWork), 4);
    sAnime->type = type;
    sAnime->oam = UtilCellInfo_CreateObj(0, 71);
    G2_SetOBJPriority(sAnime->oam, 1);
    G2_SetOBJMode(sAnime->oam, GX_OAM_MODE_NORMAL, sPalettes[type]);
    G2_SetOBJPosition(sAnime->oam, 230, 139);
    sAnime->task = UtilTask_Add(1, UtilAnime_Update, NULL, UTIL_TASK_PRIORITY_UI);
}

void UtilAnime_Delete(void) {
    UtilTask_Remove(1, sAnime->task);
    UtilObj_FreeOam(sAnime->oam);
    UtilHeap_FreeAndClear(&sAnime);
}

static void UtilAnime_Update(UtilTask *task, void *arg) {
    int frame;

    sAnime->frame = FX_ModS32(sAnime->frame + 1, 40);
    frame = FX_DivS32(sAnime->frame, 5);
    UtilCellInfo_CopyAttributes(0, 71 + frame, sAnime->oam);
    G2_SetOBJPriority(sAnime->oam, 1);
    G2_SetOBJMode(sAnime->oam, GX_OAM_MODE_NORMAL, sPalettes[sAnime->type]);
    G2_SetOBJPosition(sAnime->oam, 230, 139);
}
