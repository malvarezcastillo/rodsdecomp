#include <util_private.h>

#define OBJ_VRAM_BLOCK_MAX 32

typedef struct ObjVramScreen {
    UtilObjVram blocks[OBJ_VRAM_BLOCK_MAX];
    UtilObjVram first;
    UtilObjVram last;
    UtilList *list;
    UtilDeque *freeBlocks;
} ObjVramScreen; // size: 0x1a0

typedef struct ObjVramWork {
    ObjVramScreen screens[UTIL_SCREEN_MAX];
} ObjVramWork; // size: 0x340

static ObjVramWork *data_ov062_021d2690;

void func_ov062_0219a484(void) {
    int i;

    data_ov062_021d2690 = func_ov062_02199914(sizeof(ObjVramWork), 4);
    for (i = 0; i < UTIL_SCREEN_MAX; i++) {
        data_ov062_021d2690->screens[i].freeBlocks =
            func_ov062_021988b4(OBJ_VRAM_BLOCK_MAX, data_ov062_021d2690->screens[i].blocks, sizeof(UtilObjVram));
        data_ov062_021d2690->screens[i].list = func_ov062_0219a220();
        data_ov062_021d2690->screens[i].first.offset = 0x300;
        data_ov062_021d2690->screens[i].last.offset = 0x400;
        func_ov062_0219a2e0(data_ov062_021d2690->screens[i].list, &data_ov062_021d2690->screens[i].first);
        func_ov062_0219a2d0(data_ov062_021d2690->screens[i].list, &data_ov062_021d2690->screens[i].last);
    }
}

// Allocates characters, from the start or from the end of the free area
UtilObjVram *func_ov062_0219a544(int screen, int count, BOOL front, int *offset) {
    UtilObjVram *block;
    UtilObjVram *vram;
    OSIntrMode enabled;
    int size;
    UtilObjVram *next;
    UtilObjVram *prev;
    int start;

    vram = func_ov062_02198968(data_ov062_021d2690->screens[screen].freeBlocks);
    size = MATH_ROUNDUP(count, 4) >> 2;
    vram->size = size;

    enabled = OS_DisableIrqMask(OS_IE_V_BLANK);
    if (front) {
        for (block = &data_ov062_021d2690->screens[screen].first; block != &data_ov062_021d2690->screens[screen].last;
             block = (UtilObjVram *)block->node.next) {
            next = (UtilObjVram *)block->node.next;
            start = block->offset + block->size;
            if (start + size <= next->offset) {
                vram->offset = start;
                func_ov062_0219a2a0(next, vram);
                break;
            }
        }
        if (block == &data_ov062_021d2690->screens[screen].last) {
            OS_Terminate();
        }
    } else {
        for (block = &data_ov062_021d2690->screens[screen].last; block != &data_ov062_021d2690->screens[screen].first;
             block = (UtilObjVram *)block->node.prev) {
            prev = (UtilObjVram *)block->node.prev;
            start = block->offset - size;
            if (start >= prev->offset + prev->size) {
                vram->offset = start;
                func_ov062_0219a2a0(block, vram);
                break;
            }
        }
        if (block == &data_ov062_021d2690->screens[screen].first) {
            OS_Terminate();
        }
    }
    *offset = vram->offset;
    OS_EnableIrqMask(enabled);
    return vram;
}

void func_ov062_0219a6bc(UtilObjVram *vram) {
    int screen = 0;

    func_ov062_0219a268(vram);
    if (vram >= data_ov062_021d2690->screens[1].blocks) {
        screen = 1;
    }
    func_ov062_02198910(data_ov062_021d2690->screens[screen].freeBlocks, vram);
}
