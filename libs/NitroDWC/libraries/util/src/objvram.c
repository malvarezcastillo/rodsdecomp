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

static ObjVramWork *sObjVramWork;

void UtilObjVram_Init(void) {
    int i;

    sObjVramWork = UtilHeap_AllocClear(sizeof(ObjVramWork), 4);
    for (i = 0; i < UTIL_SCREEN_MAX; i++) {
        sObjVramWork->screens[i].freeBlocks =
            UtilDeque_CreateFromArray(OBJ_VRAM_BLOCK_MAX, sObjVramWork->screens[i].blocks, sizeof(UtilObjVram));
        sObjVramWork->screens[i].list = UtilList_Create();
        sObjVramWork->screens[i].first.offset = 0x300;
        sObjVramWork->screens[i].last.offset = 0x400;
        UtilList_AddFirst(sObjVramWork->screens[i].list, &sObjVramWork->screens[i].first);
        UtilList_AddLast(sObjVramWork->screens[i].list, &sObjVramWork->screens[i].last);
    }
}

// Allocates characters, from the start or from the end of the free area
UtilObjVram *UtilObjVram_Alloc(int screen, int count, BOOL front, int *offset) {
    UtilObjVram *block;
    UtilObjVram *vram;
    OSIntrMode enabled;
    int size;
    UtilObjVram *next;
    UtilObjVram *prev;
    int start;

    vram = UtilDeque_Pop(sObjVramWork->screens[screen].freeBlocks);
    size = MATH_ROUNDUP(count, 4) >> 2;
    vram->size = size;

    enabled = OS_DisableIrqMask(OS_IE_V_BLANK);
    if (front) {
        for (block = &sObjVramWork->screens[screen].first; block != &sObjVramWork->screens[screen].last;
             block = (UtilObjVram *)block->node.next) {
            next = (UtilObjVram *)block->node.next;
            start = block->offset + block->size;
            if (start + size <= next->offset) {
                vram->offset = start;
                UtilList_InsertBefore(next, vram);
                break;
            }
        }
        if (block == &sObjVramWork->screens[screen].last) {
            OS_Terminate();
        }
    } else {
        for (block = &sObjVramWork->screens[screen].last; block != &sObjVramWork->screens[screen].first;
             block = (UtilObjVram *)block->node.prev) {
            prev = (UtilObjVram *)block->node.prev;
            start = block->offset - size;
            if (start >= prev->offset + prev->size) {
                vram->offset = start;
                UtilList_InsertBefore(block, vram);
                break;
            }
        }
        if (block == &sObjVramWork->screens[screen].first) {
            OS_Terminate();
        }
    }
    *offset = vram->offset;
    OS_EnableIrqMask(enabled);
    return vram;
}

void UtilObjVram_Free(UtilObjVram *vram) {
    int screen = 0;

    UtilList_Remove(vram);
    if (vram >= sObjVramWork->screens[1].blocks) {
        screen = 1;
    }
    UtilDeque_Push(sObjVramWork->screens[screen].freeBlocks, vram);
}
