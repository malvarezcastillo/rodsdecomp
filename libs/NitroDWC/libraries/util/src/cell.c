#include <util_private.h>

#define CELL_MAX 32

typedef struct CellScreen {
    UtilCell cells[CELL_MAX];
    UtilCell first;
    UtilCell last;
    UtilList *list;
    UtilDeque *freeCells;
} CellScreen; // size: 0x228

typedef struct CellWork {
    CellScreen screens[UTIL_SCREEN_MAX];
} CellWork; // size: 0x450

static CellWork *sCellWork;

void UtilCell_Init(void) {
    int i;

    sCellWork = UtilHeap_AllocClear(sizeof(CellWork), 4);
    for (i = 0; i < UTIL_SCREEN_MAX; i++) {
        sCellWork->screens[i].freeCells =
            UtilDeque_CreateFromArray(CELL_MAX, sCellWork->screens[i].cells, sizeof(UtilCell));
        sCellWork->screens[i].list = UtilList_Create();
        sCellWork->screens[i].first.oam = UtilObj_GetOam(i, 64);
        sCellWork->screens[i].last.oam = UtilObj_GetOam(i, 127) + 1;
        UtilList_AddFirst(sCellWork->screens[i].list, &sCellWork->screens[i].first);
        UtilList_AddLast(sCellWork->screens[i].list, &sCellWork->screens[i].last);
    }
}

void UtilCell_Destroy(void) {
    int i;

    for (i = 0; i < UTIL_SCREEN_MAX; i++) {
        UtilList_Delete(sCellWork->screens[i].list);
        UtilDeque_Delete(sCellWork->screens[i].freeCells);
    }
    UtilHeap_FreeAndClear(&sCellWork);
}

// Allocates sprites, from the start or from the end of the free part of the OAM
UtilCell *UtilCell_Create(int screen, int count, BOOL front) {
    UtilCell *cell = UtilDeque_Pop(sCellWork->screens[screen].freeCells);
    UtilCell *block;
    UtilCell *next;
    UtilCell *prev;
    GXOamAttr *oam;
    OSIntrMode enabled;

    enabled = OS_DisableIrqMask(OS_IE_V_BLANK);
    if (front) {
        for (block = &sCellWork->screens[screen].first; block != &sCellWork->screens[screen].last;
             block = (UtilCell *)block->node.next) {
            next = (UtilCell *)block->node.next;
            oam = block->oam + block->count;
            if (oam + count <= next->oam) {
                cell->oam = oam;
                UtilList_InsertBefore(next, cell);
                break;
            }
        }
        if (block == &sCellWork->screens[screen].last) {
            OS_Terminate();
        }
    } else {
        for (block = &sCellWork->screens[screen].last; block != &sCellWork->screens[screen].first;
             block = (UtilCell *)block->node.prev) {
            prev = (UtilCell *)block->node.prev;
            oam = block->oam - count;
            if (oam >= prev->oam + prev->count) {
                cell->oam = oam;
                UtilList_InsertBefore(block, cell);
                break;
            }
        }
        if (block == &sCellWork->screens[screen].first) {
            OS_Terminate();
        }
    }
    OS_EnableIrqMask(enabled);
    cell->count = count;
    return cell;
}

void UtilCell_Delete(UtilCell *cell) {
    int screen = 0;
    GXOamAttr *oam = cell->oam;
    int i;

    for (i = 0; i < cell->count; i++) {
        G2_SetOBJEffect(oam, GX_OAM_EFFECT_NODISPLAY, 0);
        oam++;
    }
    UtilList_Remove(cell);
    if (cell >= sCellWork->screens[1].cells) {
        screen = 1;
    }
    UtilDeque_Push(sCellWork->screens[screen].freeCells, cell);
}

GXOamAttr *UtilCell_GetOam(UtilCell *cell, int index) {
    return &cell->oam[index];
}

int UtilCell_GetCount(UtilCell *cell) {
    return cell->count;
}

// The functions below change all sprites of the cell if the index is negative

void UtilCell_SetEffect(UtilCell *cell, int index, GXOamEffect effect, int rsParam) {
    GXOamAttr *oam = cell->oam;
    int i;

    if (index >= 0) {
        G2_SetOBJEffect(&oam[index], effect, rsParam);
        return;
    }
    for (i = 0; i < cell->count; i++) {
        G2_SetOBJEffect(&oam[i], effect, rsParam);
    }
}

void UtilCell_SetMode(UtilCell *cell, int index, GXOamMode mode, int cParam) {
    GXOamAttr *oam = cell->oam;
    int i;

    if (index >= 0) {
        G2_SetOBJMode(&oam[index], mode, cParam);
        return;
    }
    for (i = 0; i < cell->count; i++) {
        G2_SetOBJMode(&oam[i], mode, cParam);
    }
}

void UtilCell_SetPosition(UtilCell *cell, int index, int x, int y) {
    GXOamAttr *oam = cell->oam;
    int i;
    int firstX;
    int firstY;
    int objX;
    int objY;
    int dx;
    int dy;

    if (index >= 0) {
        G2_SetOBJPosition(&oam[index], x, y);
        return;
    }
    G2_GetOBJPosition(oam, (u32 *)&firstX, (u32 *)&firstY);
    G2_SetOBJPosition(oam, x, y);
    dx = x - firstX;
    dy = y - firstY;
    for (i = 1; i < cell->count; i++) {
        G2_GetOBJPosition(&oam[i], (u32 *)&objX, (u32 *)&objY);
        G2_SetOBJPosition(&oam[i], objX + dx, objY + dy);
    }
}

void UtilCell_SetPriority(UtilCell *cell, int index, int priority) {
    GXOamAttr *oam = cell->oam;
    int i;

    if (index >= 0) {
        G2_SetOBJPriority(&oam[index], priority);
        return;
    }
    for (i = 0; i < cell->count; i++) {
        G2_SetOBJPriority(&oam[i], priority);
    }
}

void UtilCell_GetPosition(UtilCell *cell, int index, int *x, int *y) {
    GXOamAttr *oam = cell->oam;

    G2_GetOBJPosition(&oam[index], (u32 *)x, (u32 *)y);
}
