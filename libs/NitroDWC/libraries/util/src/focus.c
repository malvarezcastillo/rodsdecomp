#include <util_private.h>

typedef struct FocusWork {
    UtilCell *cells[4];
} FocusWork; // size: 0x10

static const u8 sMarkers[][2] = {{10, 11}, {4, 5}, {2, 3}, {12, 13}};
static FocusWork *sFocus;

void func_ov062_021800d0(void) {
    sFocus = func_ov062_02199914(sizeof(FocusWork), 4);
}

void func_ov062_021800f0(void) {
    func_ov062_021802b4();
    func_ov062_02199938(&sFocus);
}

void func_ov062_02180108(int type, int left, int right, int y) {
    int i;

    func_ov062_021802b4();
    for (i = 0; i < 2; i++) {
        sFocus->cells[i] = func_ov062_02198838(0, sMarkers[type][i], TRUE);
        func_ov062_02198690(sFocus->cells[i], -1, 1);
    }
    func_ov062_021985a0(sFocus->cells[0], -1, left, y);
    func_ov062_021985a0(sFocus->cells[1], -1, right, y);
}

void func_ov062_021801c4(int left, int right, int top, int bottom) {
    int marker = 6;
    int i;

    func_ov062_021802b4();
    for (i = 0; i < 4; i++, marker++) {
        sFocus->cells[i] = func_ov062_02198838(0, marker, TRUE);
        func_ov062_02198690(sFocus->cells[i], -1, 1);
    }
    func_ov062_021985a0(sFocus->cells[0], -1, left, top);
    func_ov062_021985a0(sFocus->cells[1], -1, right, top);
    func_ov062_021985a0(sFocus->cells[2], -1, left, bottom);
    func_ov062_021985a0(sFocus->cells[3], -1, right, bottom);
}

void func_ov062_021802b4(void) {
    int i;

    for (i = 0; i < 4; i++) {
        if (sFocus->cells[i] != NULL) {
            func_ov062_021983e8(sFocus->cells[i]);
            sFocus->cells[i] = NULL;
        }
    }
}
