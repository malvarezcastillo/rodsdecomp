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

static CellWork *data_ov062_021d2654;

void func_ov062_02198164(void) {
    int i;

    data_ov062_021d2654 = func_ov062_02199914(sizeof(CellWork), 4);
    for (i = 0; i < UTIL_SCREEN_MAX; i++) {
        data_ov062_021d2654->screens[i].freeCells =
            func_ov062_021988b4(CELL_MAX, data_ov062_021d2654->screens[i].cells, sizeof(UtilCell));
        data_ov062_021d2654->screens[i].list = func_ov062_0219a220();
        data_ov062_021d2654->screens[i].first.oam = func_ov062_0219a46c(i, 64);
        data_ov062_021d2654->screens[i].last.oam = func_ov062_0219a46c(i, 127) + 1;
        func_ov062_0219a2e0(data_ov062_021d2654->screens[i].list, &data_ov062_021d2654->screens[i].first);
        func_ov062_0219a2d0(data_ov062_021d2654->screens[i].list, &data_ov062_021d2654->screens[i].last);
    }
}

void func_ov062_02198238(void) {
    int i;

    for (i = 0; i < UTIL_SCREEN_MAX; i++) {
        func_ov062_0219a24c(data_ov062_021d2654->screens[i].list);
        func_ov062_021988f4(data_ov062_021d2654->screens[i].freeCells);
    }
    func_ov062_02199938(&data_ov062_021d2654);
}

// Allocates sprites, from the start or from the end of the free part of the OAM
UtilCell *func_ov062_0219828c(int screen, int count, BOOL front) {
    UtilCell *cell = func_ov062_02198968(data_ov062_021d2654->screens[screen].freeCells);
    UtilCell *block;
    UtilCell *next;
    UtilCell *prev;
    GXOamAttr *oam;
    OSIntrMode enabled;

    enabled = OS_DisableIrqMask(OS_IE_V_BLANK);
    if (front) {
        for (block = &data_ov062_021d2654->screens[screen].first; block != &data_ov062_021d2654->screens[screen].last;
             block = (UtilCell *)block->node.next) {
            next = (UtilCell *)block->node.next;
            oam = block->oam + block->count;
            if (oam + count <= next->oam) {
                cell->oam = oam;
                func_ov062_0219a2a0(next, cell);
                break;
            }
        }
        if (block == &data_ov062_021d2654->screens[screen].last) {
            OS_Terminate();
        }
    } else {
        for (block = &data_ov062_021d2654->screens[screen].last; block != &data_ov062_021d2654->screens[screen].first;
             block = (UtilCell *)block->node.prev) {
            prev = (UtilCell *)block->node.prev;
            oam = block->oam - count;
            if (oam >= prev->oam + prev->count) {
                cell->oam = oam;
                func_ov062_0219a2a0(block, cell);
                break;
            }
        }
        if (block == &data_ov062_021d2654->screens[screen].first) {
            OS_Terminate();
        }
    }
    OS_EnableIrqMask(enabled);
    cell->count = count;
    return cell;
}

void func_ov062_021983e8(UtilCell *cell) {
    int screen = 0;
    GXOamAttr *oam = cell->oam;
    int i;

    for (i = 0; i < cell->count; i++) {
        G2_SetOBJEffect(oam, GX_OAM_EFFECT_NODISPLAY, 0);
        oam++;
    }
    func_ov062_0219a268(cell);
    if (cell >= data_ov062_021d2654->screens[1].cells) {
        screen = 1;
    }
    func_ov062_02198910(data_ov062_021d2654->screens[screen].freeCells, cell);
}

GXOamAttr *func_ov062_02198468(UtilCell *cell, int index) {
    return &cell->oam[index];
}

int func_ov062_02198474(UtilCell *cell) {
    return cell->count;
}

// The functions below change all sprites of the cell if the index is negative

void func_ov062_0219847c(UtilCell *cell, int index, GXOamEffect effect, int rsParam) {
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

void func_ov062_02198520(UtilCell *cell, int index, GXOamMode mode, int cParam) {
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

void func_ov062_021985a0(UtilCell *cell, int index, int x, int y) {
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

void func_ov062_02198690(UtilCell *cell, int index, int priority) {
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

void func_ov062_021986f0(UtilCell *cell, int index, int *x, int *y) {
    GXOamAttr *oam = cell->oam;

    G2_GetOBJPosition(&oam[index], (u32 *)x, (u32 *)y);
}
