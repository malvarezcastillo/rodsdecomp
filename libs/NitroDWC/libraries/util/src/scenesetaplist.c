#include <util_private.h>

#define ROW_HEIGHT 28
#define VISIBLE_ROWS 4
#define BUFFER_ROWS (VISIBLE_ROWS + 1)

typedef struct AccessPointList {
    UtilAccessPoint *entries;
    void *background;
    void *palette;
    UtilCanvas *canvas;
    GXOamAttr *security[BUFFER_ROWS];
    GXOamAttr *signal[BUFFER_ROWS];
    UtilTask *scroll;
    UtilTask *vblank;
    u16 maxOffset;
    u16 securityTiles[3];
    u16 signalTiles[4];
    s8 pressed;
    u8 count;
    u8 selected;
    u8 thumbRange;
    u8 confirmed;
    u8 dragDelay;
    u8 dirty;
    u8 dragging;
    u8 touchError;
    u8 buttonError;
} AccessPointList; // size: 0x5c

static const UtilRect sTouchRects[] = {
    {7, 50, 208, 76}, {7, 78, 208, 104}, {7, 106, 208, 132}, {7, 134, 208, 160}, {133, 27, 253, 44}};
static const UtilRect sFocusRects[] = {
    {4, 46, 219, 63}, {4, 74, 219, 91}, {4, 102, 219, 119}, {4, 130, 219, 147}, {130, 24, 240, 44}};
static const u8 sSecurityCells[] = {46, 45, 51};
static const u8 sSignalCells[] = {24, 23, 22, 21};
static u8 sRow;
static u16 sOffset;
static AccessPointList *sList;

static void func_ov062_021880e4(void);
static void func_ov062_02188238(void);
static void func_ov062_021882e0(void);
static void func_ov062_02188454(void);
static void func_ov062_021884a8(void);
static void func_ov062_021884e4(void);
static void func_ov062_0218850c(void);
static void func_ov062_02188520(void);
static void func_ov062_02188774(void);
static void func_ov062_021889e4(void);
static void func_ov062_02188af0(void);
static void func_ov062_02188b10(void);
static void func_ov062_02188b80(void);
static void func_ov062_02188d7c(void);
static void func_ov062_02188e24(int index, int row);
static void func_ov062_02188f9c(int index, int row);
static void func_ov062_02189028(void);
static void func_ov062_021890e4(UtilTask *task, void *arg);
static void func_ov062_021891a0(UtilTask *task, void *arg);
static void func_ov062_02189238(UtilTask *task, void *arg);
static void func_ov062_02189294(void);
static void func_ov062_021892e0(int direction);
static void func_ov062_0218942c(void);
static void func_ov062_021894a0(void);
static void func_ov062_02189524(void);
static void func_ov062_02189554(void);
static void func_ov062_02189580(void);

void func_ov062_0218800c(void) {
    int resume;
    sList = func_ov062_02199914(sizeof(AccessPointList), 4);
    func_ov062_02183ee8(&resume, NULL);
    if (!resume) {
        sRow = 0;
        sOffset = 0;
    }
    sList->count = func_ov062_0219234c(&sList->entries);
    func_ov062_021880e4();
    func_ov062_021803dc();
    func_ov062_0217fd54(52, -1, 0);
    func_ov062_0217ff00(2);
    func_ov062_02188238();
    func_ov062_021882e0();
    sList->canvas = func_ov062_02198f28(0, 0);
    sList->vblank = func_ov062_0219abe0(1, func_ov062_02189238, NULL, 110);
    func_ov062_02188d7c();
    func_ov062_02189294();
    func_ov062_02183e88(func_ov062_02188454);
}

static void func_ov062_021880e4(void) {
    char map[] = "char/xb4ApListBack.nsc.l";
    char palette[] = "char/ybBgStep31.ncl.l";
    func_ov062_0217fec0("char/jb4ApList.nsc.l", GX_LoadBG3Scr);
    sList->background = func_ov062_02197fe4(func_ov062_0217fe60(map), NULL, 4);
    func_ov062_02191870(sList->background);
    func_ov062_021918fc();
    sList->palette = func_ov062_02197fe4(func_ov062_0217fe60(palette), NULL, 4);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(2);
    G2_SetBG2Priority(3);
    G2_SetBG3Priority(2);
}

static void func_ov062_02188238(void) {
    int type, offset = 0;
    sList->maxOffset = (sList->count - VISIBLE_ROWS) * ROW_HEIGHT;
    if (sList->count <= VISIBLE_ROWS) {
        type = 0;
        sList->thumbRange = 0;
    } else if (sList->count <= 8) {
        sList->thumbRange = 31;
        type = 1;
    } else {
        sList->thumbRange = 55;
        type = 2;
    }
    if (type) {
        offset = FX_DivS32(sOffset * sList->thumbRange, sList->maxOffset);
    }
    func_ov062_02191a84(type, 85, 236, 63, offset);
}

static void func_ov062_021882e0(void) {
    int count = sList->count;
    int i;
    if (count > BUFFER_ROWS) {
        count = BUFFER_ROWS;
    }
    for (i = 0; i < count; i++) {
        sList->security[i] = func_ov062_0219880c(0, 46);
        sList->signal[i] = func_ov062_0219880c(0, 24);
    }
    for (i = 0; i < sizeof(sSecurityCells); i++) {
        func_ov062_02198778(0, sSecurityCells[i], sList->security[0]);
        sList->securityTiles[i] = G2_GetOBJCharName(sList->security[0]);
    }
    for (i = 0; i < sizeof(sSignalCells); i++) {
        func_ov062_02198778(0, sSignalCells[i], sList->signal[0]);
        sList->signalTiles[i] = G2_GetOBJCharName(sList->signal[0]);
    }
    for (i = 0; i < count; i++) {
        G2_SetOBJPriority(sList->security[i], 3);
        G2_SetOBJPriority(sList->signal[i], 3);
    }
}

static void func_ov062_02188454(void) {
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 1, GX_PLANEMASK_BG0, 8);
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 0, (UTIL_SCENE_PLANES | GX_PLANEMASK_BG3), 8);
    func_ov062_02199530(1, GX_PLANEMASK_BG0);
    func_ov062_02199530(0, (UTIL_SCENE_PLANES | GX_PLANEMASK_BG3));
    func_ov062_02183e88(func_ov062_021884a8);
}

static void func_ov062_021884a8(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (func_ov062_02198a1c(0)) {
        return;
    }
    func_ov062_0217ff50(0);
    func_ov062_02183e88(func_ov062_021884e4);
}

static void func_ov062_021884e4(void) {
    if (func_ov062_0217f7f4() == -2) {
        return;
    }
    func_ov062_0217f868();
    func_ov062_02183e88(func_ov062_0218850c);
}

static void func_ov062_0218850c(void) {
    func_ov062_02188520();
    func_ov062_02188774();
    func_ov062_021889e4();
}

static void func_ov062_02188520(void) {
    int i;
    if (sList->scroll || sList->dragging) {
        return;
    }
    if (func_ov062_02199e64(&gUtilScreenRect)) {
        sList->pressed = -1;
        for (i = 0; i < sizeof(sTouchRects) / sizeof(*sTouchRects); i++) {
            if (func_ov062_02199e64(&sTouchRects[i])) {
                if (i < VISIBLE_ROWS) {
                    sList->pressed = i;
                    break;
                }
                func_ov062_0217f808(1);
                sRow = i;
                func_ov062_02189294();
                return;
            }
        }
    }
    if (func_ov062_02199f74(&gUtilScreenRect)) {
        for (i = 0; i < VISIBLE_ROWS; i++) {
            if (func_ov062_02199f74(&sTouchRects[i])) {
                if (sList->pressed != i) {
                    break;
                }
                if (i >= sList->count) {
                    func_ov062_02193240(9);
                    break;
                }
                func_ov062_0217f808(1);
                sRow = i;
                func_ov062_02189294();
                return;
            }
        }
    }
    if (func_ov062_02199d1c(PAD_BUTTON_A)) {
        func_ov062_0217f808(1);
        func_ov062_02191be4();
        return;
    }
    if (func_ov062_02199d1c(PAD_BUTTON_B)) {
        func_ov062_0217f808(0);
        return;
    }
    if (func_ov062_02199d5c(PAD_BUTTON_L)) {
        func_ov062_021894a0();
        return;
    }
    if (func_ov062_02199d9c(PAD_BUTTON_L)) {
        sList->buttonError = FALSE;
        return;
    }
    if (func_ov062_02199d5c(PAD_BUTTON_R)) {
        func_ov062_0218942c();
        return;
    }
    if (func_ov062_02199d9c(PAD_BUTTON_R)) {
        sList->buttonError = FALSE;
        return;
    }
    if (func_ov062_02199d5c(PAD_KEY_UP)) {
        func_ov062_021892e0(1);
        return;
    }
    if (func_ov062_02199d9c(PAD_KEY_UP)) {
        sList->buttonError = FALSE;
        return;
    }
    if (func_ov062_02199d5c(PAD_KEY_DOWN)) {
        func_ov062_021892e0(3);
        return;
    }
    if (func_ov062_02199d9c(PAD_KEY_DOWN)) {
        sList->buttonError = FALSE;
        return;
    }
}

static void func_ov062_02188774(void) {
    int rest;
    if (sList->scroll) {
        return;
    }
    if (sList->dragDelay) {
        sList->dragDelay--;
    }
    switch (func_ov062_02191bac()) {
        case 1:
            sList->dragging = TRUE;
            func_ov062_0217f880();
            return;
        case 2:
            if (sList->dragDelay) {
                return;
            }
            func_ov062_021802b4();
            sOffset = FX_DivS32(sList->maxOffset * func_ov062_02191b98(), sList->thumbRange);
            func_ov062_02188d7c();
            sList->dragDelay = 4;
            return;
        case 3:
            sList->dragging = FALSE;
            func_ov062_0217f868();
            sOffset = FX_DivS32(sList->maxOffset * func_ov062_02191b98(), sList->thumbRange);
            func_ov062_02193240(19);
            func_ov062_02188d7c();
            rest = FX_ModS32(sOffset, ROW_HEIGHT);
            if (!rest) {
                func_ov062_02189294();
                return;
            }
            if (rest < ROW_HEIGHT / 2) {
                sList->scroll = func_ov062_0219abe0(0, func_ov062_021890e4, NULL, UTIL_TASK_PRIORITY_UI);
                return;
            } else {
                sList->scroll = func_ov062_0219abe0(0, func_ov062_021891a0, NULL, UTIL_TASK_PRIORITY_UI);
            }
            return;
        case 4:
            if (!sOffset) {
                if (sList->touchError) {
                    return;
                }
                func_ov062_02193240(9);
                sList->touchError = TRUE;
                return;
            }
            func_ov062_02193240(19);
            sList->scroll = func_ov062_0219abe0(0, func_ov062_021890e4, NULL, UTIL_TASK_PRIORITY_UI);
            return;
        case 6:
            if (sList->count <= VISIBLE_ROWS || sOffset == sList->maxOffset) {
                if (sList->touchError) {
                    return;
                }
                func_ov062_02193240(9);
                sList->touchError = TRUE;
                return;
            }
            func_ov062_02193240(19);
            sList->scroll = func_ov062_0219abe0(0, func_ov062_021891a0, NULL, UTIL_TASK_PRIORITY_UI);
            return;
        case 5:
        case 7:
            sList->touchError = FALSE;
            return;
        case 0:
            return;
    }
}

static void func_ov062_021889e4(void) {
    int index;
    if (sList->scroll || sList->dragging) {
        return;
    }
    switch (func_ov062_0217f7f4()) {
        case 0:
            func_ov062_02193240(7);
            break;
        case 1:
            if (sRow == VISIBLE_ROWS) {
                sList->confirmed = TRUE;
                func_ov062_02193240(6);
                func_ov062_02189524();
                break;
            }
            index = sRow + FX_DivS32(sOffset, ROW_HEIGHT);
            if (sList->entries[index].security == 2) {
                func_ov062_02193240(9);
                func_ov062_02191be4();
                func_ov062_0217f880();
                func_ov062_021944f4(14, 1, 1, -1, 0);
                func_ov062_02183e88(func_ov062_02189554);
                return;
            }
            sList->confirmed = TRUE;
            sList->selected = index;
            func_ov062_02193240(6);
            break;
        default:
            return;
    }
    func_ov062_02183e88(func_ov062_02188af0);
}

static void func_ov062_02188af0(void) {
    func_ov062_0217f880();
    func_ov062_02198c40(8);
    func_ov062_02183e88(func_ov062_02188b10);
}

static void func_ov062_02188b10(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (sList->confirmed) {
        func_ov062_0217f7c4();
    } else {
        func_ov062_0217f880();
    }
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 0, (UTIL_SCENE_PLANES | GX_PLANEMASK_BG3), 8);
    func_ov062_02183e88(func_ov062_02188b80);
}

static void func_ov062_02188b80(void) {
    int i;
    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (func_ov062_02198a1c(0)) {
        return;
    }
    if (!func_ov062_0217f83c()) {
        return;
    }
    func_ov062_0219aca8(1, sList->vblank);
    for (i = 0; i < BUFFER_ROWS; i++) {
        if (sList->security[i]) {
            func_ov062_0219a420(sList->security[i]);
        }
        if (sList->signal[i]) {
            func_ov062_0219a420(sList->signal[i]);
        }
    }
    func_ov062_02199128(sList->canvas);
    func_ov062_02191b5c();
    func_ov062_021802b4();
    func_ov062_0217fe28();
    func_ov062_021918d0();
    func_ov062_021980d8(sList->background);
    func_ov062_021980d8(sList->palette);
    func_ov062_02199584(1, GX_PLANEMASK_BG0);
    func_ov062_02199584(0, (UTIL_SCENE_PLANES | GX_PLANEMASK_BG3));
    G2_SetBG0Offset(0, 0);
    G2_SetBG2Offset(0, 0);
    if (!sList->confirmed) {
        func_ov062_0219217c();
        func_ov062_02192a5c(func_ov062_02192638()->slot);
        func_ov062_02183e98(2, 0);
        func_ov062_02183e88(func_ov062_0218fc10);
    } else if (sRow == VISIBLE_ROWS) {
        func_ov062_0219217c();
        func_ov062_02183e98(0, 1);
        func_ov062_02183e88(func_ov062_0218e9ec);
    } else {
        func_ov062_02192674(sList->entries[sList->selected].ssid);
        func_ov062_02183e98(0, 0);
        if (sList->entries[sList->selected].security) {
            func_ov062_02183e98(0, 1);
            func_ov062_02183ed4(1, 1);
            func_ov062_02183e88(func_ov062_021895a8);
        } else {
            func_ov062_02183e98(0, 1);
            func_ov062_02183ed4(0, 1);
            func_ov062_02183e88(func_ov062_02190a88);
        }
    }
    func_ov062_02199938(&sList);
}

static void func_ov062_02188d7c(void) {
    int count;
    int index, i;
    int start = FX_DivS32(sOffset, ROW_HEIGHT);
    count = sList->count;
    func_ov062_02199408(sList->canvas, 0);
    if (count > BUFFER_ROWS) {
        count = BUFFER_ROWS;
    }
    index = start;
    for (i = 0; i < count; i++) {
        func_ov062_02188e24(index, i);
        index++;
    }
    index = start;
    for (i = 0; i < count; i++) {
        func_ov062_02188f9c(index, i);
        index++;
    }
    func_ov062_021994b4(sList->canvas);
    func_ov062_02189028();
}

static void func_ov062_02188e24(int index, int row) {
    int i, count;
    int length = func_ov062_0219a6fc(sList->entries[index].ssid, WM_SIZE_SSID);
    int y = row * ROW_HEIGHT;
    u16 text[17];
    if (index >= sList->count) {
        return;
    }
    if (length <= 16) {
        y += 6;
    }
    MI_CpuClear8(text, sizeof(text));
    count = length <= 16 ? length : 16;
    for (i = 0; i < count; i++) {
        text[i] = sList->entries[index].ssid[i];
    }
    func_ov062_0219929c(sList->canvas, 10, y, 2, 10, text, 1);
    if (length <= 16) {
        return;
    }
    MI_CpuClear8(text, sizeof(text));
    for (i = 0; i < length - 16; i++) {
        text[i] = sList->entries[index].ssid[i + 16];
    }
    func_ov062_0219929c(sList->canvas, 10, y + 12, 2, 10, text, 1);
}

static void func_ov062_02188f9c(int index, int row) {
    if (index >= sList->count) {
        return;
    }
    G2_SetOBJCharName(sList->security[row], sList->securityTiles[sList->entries[index].security]);
    G2_SetOBJCharName(sList->signal[row], sList->signalTiles[sList->entries[index].linkLevel]);
}

static void func_ov062_02189028(void) {
    int y = 54 - FX_ModS32(sOffset, ROW_HEIGHT);
    int count = sList->count;
    int i;
    if (count > BUFFER_ROWS) {
        count = BUFFER_ROWS;
    }
    for (i = 0; i < count; i++) {
        G2_SetOBJPosition(sList->security[i], 179, y - 2);
        G2_SetOBJPosition(sList->signal[i], 210, y + 1);
        y += ROW_HEIGHT;
    }
    sList->dirty = TRUE;
}

static void func_ov062_021890e4(UtilTask *task, void *arg) {
    int rest;
    func_ov062_02191be4();
    func_ov062_021802b4();
    if (sOffset > 4) {
        sOffset -= 4;
    } else {
        sOffset = 0;
    }
    rest = FX_ModS32(sOffset, ROW_HEIGHT);
    if (rest == ROW_HEIGHT - 4) {
        func_ov062_02188d7c();
        return;
    }
    if (rest > ROW_HEIGHT - 4) {
        sOffset += ROW_HEIGHT - rest;
        rest = 0;
    }
    func_ov062_02189028();
    if (rest) {
        return;
    }
    func_ov062_02191bc0(FX_DivS32(sOffset * sList->thumbRange, sList->maxOffset));
    func_ov062_02191bcc();
    func_ov062_02189294();
    sList->scroll = NULL;
    func_ov062_0219ac88(0, task);
}

static void func_ov062_021891a0(UtilTask *task, void *arg) {
    int rest;
    func_ov062_02191be4();
    func_ov062_021802b4();
    sOffset += 4;
    rest = FX_ModS32(sOffset, ROW_HEIGHT);
    if (rest >= 4) {
        func_ov062_02189028();
        return;
    }
    sOffset -= rest;
    func_ov062_02188d7c();
    func_ov062_02191bc0(FX_DivS32(sOffset * sList->thumbRange, sList->maxOffset));
    func_ov062_02191bcc();
    func_ov062_02189294();
    sList->scroll = NULL;
    func_ov062_0219ac88(0, task);
}

static void func_ov062_02189238(UtilTask *task, void *arg) {
    int y;
    if (!sList->dirty) {
        return;
    }
    y = FX_ModS32(sOffset, ROW_HEIGHT) - 50;
    G2_SetBG0Offset(0, y);
    G2_SetBG2Offset(0, y);
    sList->dirty = FALSE;
}

static void func_ov062_02189294(void) {
    func_ov062_02180108(sRow < VISIBLE_ROWS ? 2 : 3, sFocusRects[sRow].left, sFocusRects[sRow].right,
                        sFocusRects[sRow].top);
}

static void func_ov062_021892e0(int direction) {
    BOOL moved = TRUE;
    switch (sRow) {
        case 0:
            if (direction == 1) {
                if (!sOffset) {
                    sRow = 4;
                } else {
                    func_ov062_02193240(19);
                    sList->scroll = func_ov062_0219abe0(0, func_ov062_021890e4, NULL, UTIL_TASK_PRIORITY_UI);
                    return;
                }
            } else if (sList->count > 1) {
                sRow++;
            } else {
                moved = FALSE;
            }
            break;
        case 1:
        case 2:
            if (direction == 1) {
                sRow--;
            } else if (sList->count > sRow + 1) {
                sRow++;
            } else {
                moved = FALSE;
            }
            break;
        case 3:
            if (direction == 1) {
                sRow--;
            } else {
                func_ov062_021894a0();
                return;
            }
            break;
        case 4:
            if (direction == 1) {
                moved = FALSE;
            } else {
                sOffset = 0;
                sRow = 0;
                func_ov062_02188d7c();
                func_ov062_02191bc0(0);
            }
            break;
    }
    if (!moved) {
        if (sList->buttonError) {
            return;
        }
        func_ov062_02193240(9);
        sList->buttonError = TRUE;
        return;
    }
    func_ov062_02193240(8);
    func_ov062_02189294();
}

static void func_ov062_0218942c(void) {
    if (!sOffset) {
        if (sList->buttonError) {
            return;
        }
        func_ov062_02193240(9);
        sList->buttonError = TRUE;
        return;
    }
    func_ov062_02193240(19);
    sList->scroll = func_ov062_0219abe0(0, func_ov062_021890e4, NULL, UTIL_TASK_PRIORITY_UI);
}

static void func_ov062_021894a0(void) {
    if (sOffset == sList->maxOffset || sList->count <= VISIBLE_ROWS) {
        if (sList->buttonError) {
            return;
        }
        func_ov062_02193240(9);
        sList->buttonError = TRUE;
        return;
    }
    func_ov062_02193240(19);
    sList->scroll = func_ov062_0219abe0(0, func_ov062_021891a0, NULL, UTIL_TASK_PRIORITY_UI);
}

static void func_ov062_02189524(void) {
    u8 colors[] = {2};
    func_ov062_021919c0(sList->palette, colors[0], colors[0]);
}

static void func_ov062_02189554(void) {
    if (func_ov062_02194864()) {
        return;
    }
    func_ov062_02193240(6);
    func_ov062_02194820();
    func_ov062_02183e88(func_ov062_02189580);
}

static void func_ov062_02189580(void) {
    if (func_ov062_02194878()) {
        return;
    }
    func_ov062_0217f868();
    func_ov062_02191bcc();
    func_ov062_02183e88(func_ov062_0218850c);
}
