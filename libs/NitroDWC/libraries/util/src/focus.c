#include <util_private.h>

typedef struct FocusWork {
    UtilCell *cells[4];
} FocusWork; // size: 0x10

static const u8 sMarkers[][2] = {{10, 11}, {4, 5}, {2, 3}, {12, 13}};
static FocusWork *sFocus;

void UtilFocus_Init(void) {
    sFocus = UtilHeap_AllocClear(sizeof(FocusWork), 4);
}

void UtilFocus_Destroy(void) {
    UtilFocus_Hide();
    UtilHeap_FreeAndClear(&sFocus);
}

void UtilFocus_ShowSides(int type, int left, int right, int y) {
    int i;

    UtilFocus_Hide();
    for (i = 0; i < 2; i++) {
        sFocus->cells[i] = UtilCellInfo_CreateCell(0, sMarkers[type][i], TRUE);
        UtilCell_SetPriority(sFocus->cells[i], -1, 1);
    }
    UtilCell_SetPosition(sFocus->cells[0], -1, left, y);
    UtilCell_SetPosition(sFocus->cells[1], -1, right, y);
}

void UtilFocus_ShowCorners(int left, int right, int top, int bottom) {
    int marker = 6;
    int i;

    UtilFocus_Hide();
    for (i = 0; i < 4; i++, marker++) {
        sFocus->cells[i] = UtilCellInfo_CreateCell(0, marker, TRUE);
        UtilCell_SetPriority(sFocus->cells[i], -1, 1);
    }
    UtilCell_SetPosition(sFocus->cells[0], -1, left, top);
    UtilCell_SetPosition(sFocus->cells[1], -1, right, top);
    UtilCell_SetPosition(sFocus->cells[2], -1, left, bottom);
    UtilCell_SetPosition(sFocus->cells[3], -1, right, bottom);
}

void UtilFocus_Hide(void) {
    int i;

    for (i = 0; i < 4; i++) {
        if (sFocus->cells[i] != NULL) {
            UtilCell_Delete(sFocus->cells[i]);
            sFocus->cells[i] = NULL;
        }
    }
}
