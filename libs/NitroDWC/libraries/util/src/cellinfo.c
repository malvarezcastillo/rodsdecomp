#include <util_private.h>

typedef struct CellInfoCell {
    u16 count;
    u16 unk_02;
    u32 offset;
} CellInfoCell; // size: 0x8

typedef struct CellInfoObj {
    u16 attr[3];
} CellInfoObj; // size: 0x6

static CellInfoCell *data_ov062_021d2658[UTIL_SCREEN_MAX];

void func_ov062_02198720(int screen, const char *path) {
    u32 size;

    data_ov062_021d2658[screen] = func_ov062_02197fe4(path, &size, 4);
}

void func_ov062_02198750(int screen) {
    func_ov062_021980d8(data_ov062_021d2658[screen]);
    data_ov062_021d2658[screen] = NULL;
}

// Copies the attributes of a cell
void func_ov062_02198778(int screen, int index, GXOamAttr *oam) {
    CellInfoCell *cells;
    CellInfoObj *obj;
    int count;
    int i;
    GXOamAttr attr;

    cells = data_ov062_021d2658[screen];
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

GXOamAttr *func_ov062_0219880c(int screen, int index) {
    GXOamAttr *oam = func_ov062_0219a400(screen);

    func_ov062_02198778(screen, index, oam);
    return oam;
}

UtilCell *func_ov062_02198838(int screen, int index, BOOL front) {
    UtilCell *cell = func_ov062_0219828c(screen, data_ov062_021d2658[screen][index].count, front);

    func_ov062_02198778(screen, index, func_ov062_02198468(cell, 0));
    return cell;
}
