#include <util_private.h>

typedef struct ScreenWork {
    UtilTask *task;
    u16 map[32 * 24];
    u8 dirty;
} ScreenWork; // size: 0x608

static void *sPaletteDest;
static ScreenWork *sScreen;
static u8 *sPaletteSrc;

static void func_ov062_0219196c(UtilTask *task, void *arg);
static void func_ov062_021919fc(UtilTask *task, void *arg);
static void func_ov062_02191a54(UtilTask *task, void *arg);

void func_ov062_02191870(const void *map) {
    sScreen = func_ov062_02199914(sizeof(ScreenWork), 4);
    MI_CpuCopyFast(map, sScreen->map, sizeof(sScreen->map));
    sScreen->task = func_ov062_0219abe0(1, func_ov062_0219196c, NULL, UTIL_TASK_PRIORITY_UI);
}

void func_ov062_021918d0(void) {
    func_ov062_0219aca8(1, sScreen->task);
    func_ov062_02199938(&sScreen);
}

void func_ov062_021918fc(void) {
    sScreen->dirty = TRUE;
}

void func_ov062_02191914(const u16 *src, int offset, int width, int height) {
    u16 *dest = &sScreen->map[offset];
    int i;

    for (i = 0; i < height; i++) {
        MI_CpuCopy16(src, dest, width * sizeof(u16));
        src += 32;
        dest += 32;
    }
}

static void func_ov062_0219196c(UtilTask *task, void *arg) {
    if (!sScreen->dirty) {
        return;
    }
    DC_FlushRange(sScreen->map, sizeof(sScreen->map));
    GX_LoadBG2Scr(sScreen->map, 0, sizeof(sScreen->map));
    sScreen->dirty = FALSE;
}

void func_ov062_021919c0(const void *palette, int src, int dest) {
    sPaletteSrc = (u8 *)palette + src * 32;
    sPaletteDest = (u8 *)HW_BG_PLTT + dest * 32;
    func_ov062_0219abe0(1, func_ov062_021919fc, NULL, UTIL_TASK_PRIORITY_UI);
}

static void func_ov062_021919fc(UtilTask *task, void *arg) {
    MI_CpuCopy16(sPaletteSrc, sPaletteDest, 32);
    func_ov062_0219ac88(1, task);
}

void func_ov062_02191a28(const void *palette) {
    sPaletteSrc = (u8 *)palette;
    func_ov062_0219abe0(1, func_ov062_02191a54, NULL, UTIL_TASK_PRIORITY_UI);
}

static void func_ov062_02191a54(UtilTask *task, void *arg) {
    MI_CpuCopy16(sPaletteSrc, (void *)HW_BG_PLTT, HW_BG_PLTT_SIZE);
    func_ov062_0219ac88(1, task);
}
