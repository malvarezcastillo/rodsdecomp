#include <util_private.h>

typedef struct AnimeWork {
    UtilTask *task;
    GXOamAttr *oam;
    u8 type;
    u8 frame;
} AnimeWork; // size: 0xc

static const u8 sPalettes[] = {14, 4, 5};
static AnimeWork *sAnime;

static void func_ov062_0217f600(UtilTask *task, void *arg);

void func_ov062_0217f4f4(int type) {
    sAnime = func_ov062_02199914(sizeof(AnimeWork), 4);
    sAnime->type = type;
    sAnime->oam = func_ov062_0219880c(0, 71);
    G2_SetOBJPriority(sAnime->oam, 1);
    G2_SetOBJMode(sAnime->oam, GX_OAM_MODE_NORMAL, sPalettes[type]);
    G2_SetOBJPosition(sAnime->oam, 230, 139);
    sAnime->task = func_ov062_0219abe0(1, func_ov062_0217f600, NULL, UTIL_TASK_PRIORITY_UI);
}

void func_ov062_0217f5c4(void) {
    func_ov062_0219aca8(1, sAnime->task);
    func_ov062_0219a420(sAnime->oam);
    func_ov062_02199938(&sAnime);
}

static void func_ov062_0217f600(UtilTask *task, void *arg) {
    int frame;

    sAnime->frame = FX_ModS32(sAnime->frame + 1, 40);
    frame = FX_DivS32(sAnime->frame, 5);
    func_ov062_02198778(0, 71 + frame, sAnime->oam);
    G2_SetOBJPriority(sAnime->oam, 1);
    G2_SetOBJMode(sAnime->oam, GX_OAM_MODE_NORMAL, sPalettes[sAnime->type]);
    G2_SetOBJPosition(sAnime->oam, 230, 139);
}
