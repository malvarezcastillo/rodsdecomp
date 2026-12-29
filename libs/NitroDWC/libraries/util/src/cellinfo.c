#include <util_private.h>

typedef struct CellInfoCell {
    u16 count;
    u16 unk_02;
    u32 offset;
} CellInfoCell; // size: 0x8

typedef struct CellInfoObj {
    u16 attr[3];
} CellInfoObj; // size: 0x6

static CellInfoCell *sCellInfoCells[UTIL_SCREEN_MAX];

void UtilCellInfo_Load(int screen, const char *path) {
    u32 size;

    sCellInfoCells[screen] = UtilArchive_LoadFile(path, &size, 4);
}

void UtilCellInfo_Unload(int screen) {
    UtilArchive_UnloadFile(sCellInfoCells[screen]);
    sCellInfoCells[screen] = NULL;
}

// Copies the attributes of a cell
void UtilCellInfo_CopyAttributes(int screen, int index, GXOamAttr *oam) {
    CellInfoCell *cells;
    CellInfoObj *obj;
    int count;
    int i;
    GXOamAttr attr;

    cells = sCellInfoCells[screen];
    count = cells[index].count;
    obj = (CellInfoObj *)((u8 *)cells + cells[index].offset);

    MI_CpuClear32(&attr, sizeof(attr));
    for (i = 0; i < count; i++) {
        MI_CpuCopy16(obj, &attr, sizeof(*obj));
        MI_CpuCopy32(&attr, oam, sizeof(attr));
        obj++;
        oam++;
    }
}

GXOamAttr *UtilCellInfo_CreateObj(int screen, int index) {
    GXOamAttr *oam = UtilObj_AllocOam(screen);

    UtilCellInfo_CopyAttributes(screen, index, oam);
    return oam;
}

UtilCell *UtilCellInfo_CreateCell(int screen, int index, BOOL front) {
    UtilCell *cell = UtilCell_Create(screen, sCellInfoCells[screen][index].count, front);

    UtilCellInfo_CopyAttributes(screen, index, UtilCell_GetOam(cell, 0));
    return cell;
}
