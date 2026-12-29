#include <util_private.h>

typedef struct ScreenWork {
    UtilTask *task;
    u16 map[32 * 24];
    u8 dirty;
} ScreenWork; // size: 0x608

static void *sPaletteDest;
static ScreenWork *sScreen;
static u8 *sPaletteSrc;

static void UtilScreen_LoadMapVBlank(UtilTask *task, void *arg);
static void UtilScreen_LoadPaletteVBlank(UtilTask *task, void *arg);
static void UtilScreen_LoadAllPalettesVBlank(UtilTask *task, void *arg);

void UtilScreen_Init(const void *map) {
    sScreen = UtilHeap_AllocClear(sizeof(ScreenWork), 4);
    MI_CpuCopyFast(map, sScreen->map, sizeof(sScreen->map));
    sScreen->task = UtilTask_Add(1, UtilScreen_LoadMapVBlank, NULL, UTIL_TASK_PRIORITY_UI);
}

void UtilScreen_Destroy(void) {
    UtilTask_Remove(1, sScreen->task);
    UtilHeap_FreeAndClear(&sScreen);
}

void UtilScreen_SetMapDirty(void) {
    sScreen->dirty = TRUE;
}

void UtilScreen_CopyToMap(const u16 *src, int offset, int width, int height) {
    u16 *dest = &sScreen->map[offset];
    int i;

    for (i = 0; i < height; i++) {
        MI_CpuCopy16(src, dest, width * sizeof(u16));
        src += 32;
        dest += 32;
    }
}

static void UtilScreen_LoadMapVBlank(UtilTask *task, void *arg) {
    if (!sScreen->dirty) {
        return;
    }
    DC_FlushRange(sScreen->map, sizeof(sScreen->map));
    GX_LoadBG2Scr(sScreen->map, 0, sizeof(sScreen->map));
    sScreen->dirty = FALSE;
}

void UtilScreen_LoadPalette(const void *palette, int src, int dest) {
    sPaletteSrc = (u8 *)palette + src * 32;
    sPaletteDest = (u8 *)HW_BG_PLTT + dest * 32;
    UtilTask_Add(1, UtilScreen_LoadPaletteVBlank, NULL, UTIL_TASK_PRIORITY_UI);
}

static void UtilScreen_LoadPaletteVBlank(UtilTask *task, void *arg) {
    MI_CpuCopy16(sPaletteSrc, sPaletteDest, 32);
    UtilTask_RemoveLater(1, task);
}

void UtilScreen_LoadAllPalettes(const void *palette) {
    sPaletteSrc = (u8 *)palette;
    UtilTask_Add(1, UtilScreen_LoadAllPalettesVBlank, NULL, UTIL_TASK_PRIORITY_UI);
}

static void UtilScreen_LoadAllPalettesVBlank(UtilTask *task, void *arg) {
    MI_CpuCopy16(sPaletteSrc, (void *)HW_BG_PLTT, HW_BG_PLTT_SIZE);
    UtilTask_RemoveLater(1, task);
}
