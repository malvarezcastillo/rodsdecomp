#include <util_private.h>

#include <string.h>

#define ROW_HEIGHT 29
#define MAX_OFFSET (ROW_HEIGHT * 5)
#define THUMB_RANGE 55
#define VISIBLE_ROWS 4
#define BUFFER_ROWS (VISIBLE_ROWS + 1)

enum {
    FIELD_SSID,
    FIELD_WEP,
    FIELD_IP_AUTO,
    FIELD_IP_MANUAL,
    FIELD_IP,
    FIELD_MASK,
    FIELD_ROUTER,
    FIELD_DNS_AUTO,
    FIELD_DNS_MANUAL,
    FIELD_DNS1,
    FIELD_DNS2,
    FIELD_TEST,
    FIELD_SAVE,
    FIELD_BACK,
    FIELD_NONE
};

typedef struct SettingList {
    UtilTask *highlightTask;
    u8 highlight[4];
    u16 *map;
    void *palette[2];
    UtilCanvas *canvas;
    GXOamAttr *buttons[7];
    GXOamAttr *icon;
    UtilTask *scroll;
    UtilTask *vblank;
    u8 action;
    u8 dragDelay;
    u8 lastButton;
    u8 autoDns;
    u8 dirty;
    u8 dragging;
    u8 touchError;
    u8 buttonError;
} SettingList; // size: 0x48

static const u8 sButtonColors[] = {6, 8, 7};
static const UtilPoint sAutoBox[] = {{192, 52}, {44, 24}};
static const UtilPoint sEditBox[] = {{204, 52}, {28, 24}};
static const UtilPoint sManualBox[] = {{143, 52}, {44, 24}};
static const u8 sButtonCells[][3] = {{0, 41, 44}, {82, 83, 48}, {0, 42, 48}, {84, 85, 0}, {0, 43, 0}};
static const u16 sMapOffsets[] = {0, 96, 224, 320, 448, 576, 672, 800, 928};
static const UtilRect sTouchRects[] = {{132, 27, 252, 44}, {132, 172, 252, 189}, {4, 172, 124, 189}};
static const UtilRect sFocusRects[] = {{200, 49, 224, 77}, {188, 49, 224, 77},   {139, 49, 175, 77},
                                       {130, 24, 238, 44}, {130, 169, 238, 189}, {2, 169, 110, 189}};
static const s8 sSlotDigits[] = {-1, 35, 39, -1, 35, 47, -1};
static const u8 sRowFields[] = {0, 1, FIELD_NONE, 4, 5, 6, FIELD_NONE, 9, 10};
static const u8 sMapInsets[] = {0, 5, 2, 7, 4, 1, 6, 3, 0};
static const u8 sFieldRows[] = {0, 1, 2, 2, 3, 4, 5, 6, 6, 7, 8};

static u8 sManual;
static u8 sRow;
static u8 sSelection;
static u16 sOffset;
static SettingList *sList;

static void func_ov062_0218b5e8(void);
static void func_ov062_0218b7fc(void);
static void func_ov062_0218b838(void);
static void func_ov062_0218b88c(void);
static void func_ov062_0218b8c0(void);
static void func_ov062_0218b8d0(void);
static BOOL func_ov062_0218bb50(void);
static void func_ov062_0218bbd4(int field);
static void func_ov062_0218bd54(BOOL automatic);
static void func_ov062_0218bdc0(BOOL automatic);
static void func_ov062_0218bdf8(void);
static void func_ov062_0218c054(void);
static void func_ov062_0218c074(void);
static void func_ov062_0218c0c0(void);
static void func_ov062_0218c3b4(void);
static void func_ov062_0218c474(int index, int row);
static void func_ov062_0218c610(int index, int row);
static BOOL func_ov062_0218c764(int field);
static void func_ov062_0218c7f8(int type, int state, int row);
static void func_ov062_0218c8fc(const u8 *str, int row);
static void func_ov062_0218ca50(const u8 *address, int row);
static void func_ov062_0218cae8(void);
static int func_ov062_0218ccf8(void);
static int func_ov062_0218cf6c(int index);
static int func_ov062_0218cfb0(int row);
static void func_ov062_0218cfd4(UtilTask *task, void *arg);
static void func_ov062_0218d09c(UtilTask *task, void *arg);
static void func_ov062_0218d140(UtilTask *task, void *arg);
static void func_ov062_0218d1c4(void);
static void func_ov062_0218d29c(void);
static void func_ov062_0218d34c(int field);
static void func_ov062_0218d37c(int direction);
static void func_ov062_0218d66c(void);
static void func_ov062_0218d6a0(UtilTask *task, void *arg);
static void func_ov062_0218d6f4(void);
static BOOL func_ov062_0218d7b8(void);
static void func_ov062_0218d858(void);
static void func_ov062_0218d898(void);

void func_ov062_0218b3ec(void) {
    UtilSetting *setting = func_ov062_02192638();
    int i;
    sList = func_ov062_02199914(sizeof(SettingList), 4);
    sList->autoDns = setting->autoDns;
    sList->lastButton = FIELD_SAVE;
    func_ov062_0218b7fc();
    func_ov062_0218b5e8();
    if (!sManual) {
        func_ov062_0217fd54(48, sSlotDigits[func_ov062_02183f10()], setting->slot + 1);
    } else {
        func_ov062_0217fd54(69, -1, 0);
    }
    func_ov062_0217ff00(1);
    func_ov062_021803f4();
    func_ov062_02191a84(2, 85, 241, 65, sOffset * THUMB_RANGE / MAX_OFFSET);
    sList->canvas = func_ov062_02198f28(0, 1);
    for (i = 0; i < 7; i++) {
        sList->buttons[i] = func_ov062_0219880c(0, 41);
    }
    switch (setting->profile.state) {
        case 1:
            sList->icon = func_ov062_0219880c(0, 80);
            G2_SetOBJPriority(sList->icon, 3);
            break;
        case 2:
            sList->icon = func_ov062_0219880c(0, 81);
            G2_SetOBJPriority(sList->icon, 3);
            break;
    }
    sList->vblank = func_ov062_0219abe0(1, func_ov062_0218d140, NULL, 110);
    sList->highlightTask = func_ov062_0219abe0(0, func_ov062_0218d6a0, NULL, UTIL_TASK_PRIORITY_UI);
    func_ov062_0218c3b4();
    func_ov062_0218d1c4();
    func_ov062_02183e88(func_ov062_0218b838);
}

static void func_ov062_0218b5e8(void) {
    char map[] = "char/jb3ListBack.nsc.l";
    char palette[] = "char/ybBgStep2.ncl.l";
    char buttons[] = "char/ybBgStep21.ncl.l";
    void *data;
    const char *path;
    G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x7000, GX_BG_CHARBASE_0x18000);
    func_ov062_0217fec0("char/ybObjKb.ncl.l", GX_LoadOBJPltt);
    func_ov062_0217fec0("char/jbBgStep2.ncg.l", GX_LoadBG3Char);
    func_ov062_0217fec0("char/jbBgStep21.ncg.l", GX_LoadBG2Char);
    func_ov062_0217fec0(palette, GX_LoadBGPltt);
    func_ov062_0217fec0("char/jb3List.nsc.l", GX_LoadBG3Scr);
    path = func_ov062_0217fe60(map);
    data = func_ov062_02197fe4(path, NULL, 4);
    sList->map = data;
    func_ov062_02191870(sList->map);
    func_ov062_021918fc();
    path = func_ov062_0217fe60(palette);
    data = func_ov062_02197fe4(path, NULL, 4);
    sList->palette[0] = data;
    path = func_ov062_0217fe60(buttons);
    data = func_ov062_02197fe4(path, NULL, 4);
    sList->palette[1] = data;
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(2);
    G2_SetBG2Priority(3);
    G2_SetBG3Priority(2);
}

static void func_ov062_0218b7fc(void) {
    int resume;
    func_ov062_02192638();
    func_ov062_02183ee8(NULL, &resume);
    if (resume) {
        return;
    }
    sOffset = 0;
    sSelection = FIELD_SSID;
    sRow = 0;
}

static void func_ov062_0218b838(void) {
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 1, GX_PLANEMASK_BG0, 8);
    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 0, (UTIL_SCENE_PLANES | GX_PLANEMASK_BG3), 8);
    func_ov062_02199530(1, GX_PLANEMASK_BG0);
    func_ov062_02199530(0, (UTIL_SCENE_PLANES | GX_PLANEMASK_BG3));
    func_ov062_02183e88(func_ov062_0218b88c);
}

static void func_ov062_0218b88c(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (func_ov062_02198a1c(0)) {
        return;
    }
    func_ov062_02183e88(func_ov062_0218b8c0);
}

static void func_ov062_0218b8c0(void) {
    func_ov062_0218b8d0();
    func_ov062_0218bdf8();
}

static void func_ov062_0218b8d0(void) {
    if (sList->scroll || sList->dragging) {
        return;
    }
    if (func_ov062_0218bb50()) {
        return;
    }
    if (func_ov062_02199d1c(PAD_BUTTON_A)) {
        func_ov062_0218bbd4(sSelection);
        return;
    }
    if (func_ov062_02199d1c(PAD_BUTTON_B)) {
        func_ov062_02193240(7);
        sList->action = FIELD_BACK;
        func_ov062_02183e88(func_ov062_0218c054);
        return;
    }
    if (func_ov062_02199d5c(PAD_BUTTON_L)) {
        if (sOffset == MAX_OFFSET) {
            if (sList->buttonError) {
                return;
            }
            func_ov062_02193240(9);
            sList->buttonError = TRUE;
            return;
        }
        func_ov062_02193240(19);
        sList->scroll = func_ov062_0219abe0(0, func_ov062_0218d09c, NULL, UTIL_TASK_PRIORITY_UI);
        return;
    }
    if (func_ov062_02199d9c(PAD_BUTTON_L)) {
        sList->buttonError = FALSE;
        return;
    }
    if (func_ov062_02199d5c(PAD_BUTTON_R)) {
        if (!sOffset) {
            if (sList->buttonError) {
                return;
            }
            func_ov062_02193240(9);
            sList->buttonError = TRUE;
            return;
        }
        func_ov062_02193240(19);
        sList->scroll = func_ov062_0219abe0(0, func_ov062_0218cfd4, NULL, UTIL_TASK_PRIORITY_UI);
        return;
    }
    if (func_ov062_02199d9c(PAD_BUTTON_R)) {
        sList->buttonError = FALSE;
        return;
    }
    if (func_ov062_02199d5c(PAD_KEY_UP)) {
        func_ov062_0218d37c(1);
        return;
    }
    if (func_ov062_02199d9c(PAD_KEY_UP)) {
        sList->buttonError = FALSE;
        return;
    }
    if (func_ov062_02199d5c(PAD_KEY_DOWN)) {
        func_ov062_0218d37c(3);
        return;
    }
    if (func_ov062_02199d9c(PAD_KEY_DOWN)) {
        sList->buttonError = FALSE;
        return;
    }
    if (func_ov062_02199d5c(PAD_KEY_LEFT)) {
        func_ov062_0218d37c(0);
        return;
    }
    if (func_ov062_02199d5c(PAD_KEY_RIGHT)) {
        func_ov062_0218d37c(2);
    }
}

static BOOL func_ov062_0218bb50(void) {
    int field;
    func_ov062_02192638();
    field = func_ov062_0218ccf8();
    if (field == FIELD_NONE) {
        return FALSE;
    }
    if (!func_ov062_0218c764(field)) {
        func_ov062_02193240(9);
        return TRUE;
    }
    func_ov062_0218d34c(field);
    switch (field) {
        case FIELD_IP_AUTO:
        case FIELD_IP_MANUAL:
        case FIELD_DNS_AUTO:
        case FIELD_DNS_MANUAL:
            func_ov062_0218d6f4();
            break;
    }
    func_ov062_0218bbd4(field);
    return TRUE;
}

static void func_ov062_0218bbd4(int field) {
    if (!func_ov062_0218c764(field)) {
        func_ov062_02193240(9);
        return;
    }
    switch (field) {
        case FIELD_IP_AUTO:
        case FIELD_IP_MANUAL:
            func_ov062_02193240(6);
            func_ov062_0218bd54(((field - FIELD_IP_AUTO) ^ 1) != 0);
            return;
        case FIELD_DNS_AUTO:
        case FIELD_DNS_MANUAL:
            func_ov062_02193240(6);
            func_ov062_0218bdc0(((field - FIELD_DNS_AUTO) ^ 1) != 0);
            return;
    }
    sList->action = field;
    if (field == FIELD_TEST || field == FIELD_SAVE) {
        func_ov062_0218d66c();
        if (!func_ov062_0218d7b8()) {
            func_ov062_02193240(9);
            func_ov062_021944f4(6, 1, 1, -1, 0);
            func_ov062_02183e88(func_ov062_0218d858);
            return;
        }
        if (field == FIELD_TEST) {
            func_ov062_02193240(6);
        } else {
            func_ov062_02193240(14);
        }
    } else if (field == FIELD_BACK) {
        func_ov062_0218d66c();
        func_ov062_02193240(7);
    } else {
        func_ov062_02193240(6);
        func_ov062_0218c7f8(0, 1, func_ov062_0218cf6c(sFieldRows[field]));
        func_ov062_0218cae8();
    }
    func_ov062_02191be4();
    func_ov062_02183e88(func_ov062_0218c054);
}

static void func_ov062_0218bd54(BOOL automatic) {
    UtilSetting *setting = func_ov062_02192638();
    BOOL dns;
    if (setting->autoIp == automatic) {
        return;
    }
    if (automatic) {
        dns = sList->autoDns != 0;
    } else {
        sList->autoDns = setting->autoDns;
        dns = FALSE;
    }
    func_ov062_0219264c(automatic);
    func_ov062_02192660(dns);
    func_ov062_0218c3b4();
}

static void func_ov062_0218bdc0(BOOL automatic) {
    UtilSetting *setting = func_ov062_02192638();
    if (setting->autoDns == automatic) {
        return;
    }
    sList->autoDns = automatic;
    func_ov062_02192660(automatic);
    func_ov062_0218c3b4();
}

static void func_ov062_0218bdf8(void) {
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
            return;
        case 2:
            if (sList->dragDelay) {
                return;
            }
            func_ov062_021802b4();
            sOffset = func_ov062_02191b98() * MAX_OFFSET / THUMB_RANGE;
            func_ov062_0218c3b4();
            sList->dragDelay = 4;
            return;
        case 3:
            sList->dragging = FALSE;
            sOffset = func_ov062_02191b98() * MAX_OFFSET / THUMB_RANGE;
            func_ov062_02193240(19);
            func_ov062_0218c3b4();
            rest = FX_ModS32(sOffset, ROW_HEIGHT);
            if (!rest) {
                func_ov062_0218d29c();
                return;
            }
            if (rest < 16) {
                sList->scroll = func_ov062_0219abe0(0, func_ov062_0218cfd4, NULL, UTIL_TASK_PRIORITY_UI);
                return;
            } else {
                sList->scroll = func_ov062_0219abe0(0, func_ov062_0218d09c, NULL, UTIL_TASK_PRIORITY_UI);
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
            sList->scroll = func_ov062_0219abe0(0, func_ov062_0218cfd4, NULL, UTIL_TASK_PRIORITY_UI);
            return;
        case 6:
            if (sOffset == MAX_OFFSET) {
                if (sList->touchError) {
                    return;
                }
                func_ov062_02193240(9);
                sList->touchError = TRUE;
                return;
            }
            func_ov062_02193240(19);
            sList->scroll = func_ov062_0219abe0(0, func_ov062_0218d09c, NULL, UTIL_TASK_PRIORITY_UI);
            return;
        case 5:
        case 7:
            sList->touchError = FALSE;
            return;
        case 0:
            return;
    }
}

static void func_ov062_0218c054(void) {
    func_ov062_02191be4();
    func_ov062_02198c40(8);
    func_ov062_02183e88(func_ov062_0218c074);
}

static void func_ov062_0218c074(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 0, (UTIL_SCENE_PLANES | GX_PLANEMASK_BG3), 8);
    func_ov062_02183e88(func_ov062_0218c0c0);
}

static void func_ov062_0218c0c0(void) {
    int i, address;
    UtilSetting *setting;
    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (func_ov062_02198a1c(0)) {
        return;
    }
    func_ov062_0219aca8(0, sList->highlightTask);
    func_ov062_0219aca8(1, sList->vblank);
    for (i = 0; i < 7; i++) {
        func_ov062_0219a420(sList->buttons[i]);
    }
    if (sList->icon) {
        func_ov062_0219a420(sList->icon);
    }
    func_ov062_02191b5c();
    func_ov062_0219918c(0);
    func_ov062_021802b4();
    if (sList->action != FIELD_SAVE) {
        func_ov062_0217fe28();
    }
    func_ov062_021918d0();
    func_ov062_021980d8(sList->map);
    for (i = 0; i < 2; i++) {
        func_ov062_021980d8(sList->palette[i]);
    }
    func_ov062_0217fec0("char/ybObjMain.ncl.l", GX_LoadOBJPltt);
    func_ov062_02199584(1, GX_PLANEMASK_BG0);
    func_ov062_02199584(0, (UTIL_SCENE_PLANES | GX_PLANEMASK_BG3));
    G2_SetBG0Offset(0, 0);
    G2_SetBG2Offset(0, 0);
    G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x7000, GX_BG_CHARBASE_0x10000);
    switch (sList->action) {
        case FIELD_SSID:
        case FIELD_WEP:
            func_ov062_02183ed4(sList->action, 0);
            func_ov062_02183e98(2, 0);
            func_ov062_02183e88(func_ov062_021895a8);
            break;
        case FIELD_IP:
        case FIELD_MASK:
        case FIELD_ROUTER:
        case FIELD_DNS1:
        case FIELD_DNS2:
            address = sList->action - FIELD_IP;
            if (sList->action >= FIELD_DNS1) {
                address -= 2;
            }
            func_ov062_02183e98(2, 0);
            func_ov062_02183ed4(address, 0);
            func_ov062_02183e88(func_ov062_0218a0e8);
            break;
        case FIELD_TEST:
            setting = func_ov062_02192638();
            setting->profile.netmaskBits = DWCi_BACKUPlConvMaskCidr(setting->netmask);
            if (setting->autoIp) {
                MI_CpuClear8(setting->profile.address, 4);
                MI_CpuClear8(setting->profile.router, 4);
                MI_CpuClear8(setting->netmask, 4);
                setting->profile.netmaskBits = 0;
            }
            if (setting->autoDns) {
                MI_CpuClear8(setting->profile.dns1, 8);
            }
            func_ov062_02183e98(2, 0);
            func_ov062_02183ed4(0, 0);
            func_ov062_02183e88(func_ov062_021903c8);
            break;
        case FIELD_SAVE:
            func_ov062_02183e98(0, 0);
            func_ov062_02183e88(func_ov062_0218d8c8);
            break;
        case FIELD_BACK:
            if (!sManual) {
                func_ov062_02183e98(2, 1);
                func_ov062_02183e88(func_ov062_0218eed0);
            } else {
                func_ov062_02192a5c(func_ov062_02192638()->slot);
                func_ov062_02183e98(0, 1);
                func_ov062_02183e88(func_ov062_0218fc10);
            }
            break;
    }
    func_ov062_02199938(&sList);
}

static void func_ov062_0218c3b4(void) {
    int start = FX_DivS32(sOffset, ROW_HEIGHT);
    int index, i;
    func_ov062_02199408(sList->canvas, 0);
    index = start;
    for (i = 0; i < BUFFER_ROWS; i++) {
        func_ov062_0218c474(index, i);
        index++;
    }
    func_ov062_02191914(&sList->map[sMapOffsets[start]], 0, 30, 19);
    index = start;
    for (i = 0; i < BUFFER_ROWS; i++) {
        func_ov062_0218c610(index, i);
        index++;
    }
    func_ov062_021918fc();
    func_ov062_021994b4(sList->canvas);
    func_ov062_0218cae8();
}

static void func_ov062_0218c474(int index, int row) {
    UtilSetting *setting = func_ov062_02192638();
    u8 hidden[33];
    int length;
    switch (index) {
        case 0:
            func_ov062_0218c8fc(setting->profile.ssid, row);
            return;
        case 1:
            switch (setting->profile.wepMode) {
                case 0:
                    return;
                case 1:
                    length = 10;
                    break;
                case 2:
                    length = 26;
                    break;
                case 3:
                    length = 32;
                    break;
            }
            if (setting->profile.wepAscii == 1) {
                length /= 2;
            }
            MI_CpuClear8(hidden, sizeof(hidden));
            memset(hidden, '*', length);
            func_ov062_0218c8fc(hidden, row);
            return;
        case 3:
            if (setting->autoIp) {
                return;
            }
            func_ov062_0218ca50(setting->profile.address, row);
            return;
        case 4:
            if (setting->autoIp) {
                return;
            }
            func_ov062_0218ca50(setting->netmask, row);
            return;
        case 5:
            if (setting->autoIp) {
                return;
            }
            func_ov062_0218ca50(setting->profile.router, row);
            return;
        case 7:
            if (setting->autoDns) {
                return;
            }
            func_ov062_0218ca50(setting->profile.dns1, row);
            return;
        case 8:
            if (setting->autoDns) {
                return;
            }
            func_ov062_0218ca50(setting->profile.dns2, row);
            return;
    }
}

static void func_ov062_0218c610(int index, int row) {
    UtilSetting *setting = func_ov062_02192638();
    int type, state;
    int manual, pressed;
    switch (index) {
        case 0:
        case 1:
            type = 0;
            state = 0;
            if (!func_ov062_0218c764(0)) {
                state = 2;
            }
            break;
        case 2:
            if (setting->autoIp) {
                type = 1;
                manual = 4;
            } else {
                type = 2;
                manual = 3;
            }
            pressed = 0;
            state = 0;
            if (sList->highlight[0]) {
                state = 1;
            }
            if (sList->highlight[1]) {
                pressed = 1;
            }
            func_ov062_0218c7f8(manual, pressed, row);
            break;
        case 3:
        case 4:
        case 5:
            type = 0;
            if (setting->autoIp) {
                state = 2;
            } else {
                state = 0;
            }
            break;
        case 6:
            pressed = 0;
            state = 0;
            if (setting->autoDns) {
                type = 1;
                manual = 4;
            } else {
                if (!setting->autoIp) {
                    state = 2;
                }
                type = 2;
                manual = 3;
            }
            if (sList->highlight[2]) {
                state = 1;
            }
            if (sList->highlight[3]) {
                pressed = 1;
            }
            func_ov062_0218c7f8(manual, pressed, row);
            break;
        case 7:
        case 8:
            type = 0;
            if (setting->autoDns) {
                state = 2;
            } else {
                state = 0;
            }
            break;
        default:
            type = 0;
            state = 2;
            break;
    }
    func_ov062_0218c7f8(type, state, row);
}

static BOOL func_ov062_0218c764(int field) {
    UtilSetting *setting = func_ov062_02192638();
    BOOL enabled = TRUE;
    switch (field) {
        case FIELD_DNS_AUTO:
            if (!setting->autoIp) {
                enabled = FALSE;
            }
            break;
        case FIELD_SSID:
        case FIELD_WEP:
            if (setting->profile.state == 1 || setting->profile.state == 2) {
                enabled = FALSE;
            }
            break;
        case FIELD_IP:
        case FIELD_MASK:
        case FIELD_ROUTER:
            if (setting->autoIp) {
                enabled = FALSE;
            }
            break;
        case FIELD_DNS1:
        case FIELD_DNS2:
            if (setting->autoDns) {
                enabled = FALSE;
            }
            break;
    }
    return enabled;
}

static void func_ov062_0218c7f8(int type, int state, int row) {
    GXOamAttr **obj;
    u16 x[5];
    int cell;
    x[0] = 204;
    x[1] = 192;
    x[2] = 192;
    x[3] = 143;
    x[4] = 143;
    obj = &sList->buttons[row];
    if (type == 1 || type == 2) {
        if (func_ov062_0218cfb0(row) == 2) {
            obj = &sList->buttons[5];
        } else {
            obj = &sList->buttons[6];
        }
    }
    cell = sButtonCells[type][state];
    if (cell) {
        func_ov062_02198778(0, cell, *obj);
        G2_SetOBJPosition(*obj, x[type], 0);
        G2_SetOBJPriority(*obj, 3);
    } else {
        G2_SetOBJPosition(*obj, 256, 0);
    }
}

static void func_ov062_0218c8fc(const u8 *str, int row) {
    u16 text[17];
    int length, count, i, y;
    MI_CpuClear8(text, sizeof(text));
    length = func_ov062_0219a6fc(str, WM_SIZE_SSID);
    count = length <= 16 ? length : 16;
    for (i = 0; i < count; i++) {
        if (str[i] == ' ') {
            text[i] = 0xe01d;
        } else {
            text[i] = str[i];
        }
    }
    y = row * ROW_HEIGHT + 2;
    if (length <= 16) {
        y += 5;
    }
    func_ov062_0219929c(sList->canvas, 72, y, 2, 8, text, 1);
    if (length <= 16) {
        return;
    }
    MI_CpuClear8(text, sizeof(text));
    length -= 16;
    for (i = 0; i < length; i++) {
        if (str[i + 16] == ' ') {
            text[i] = 0xe01d;
        } else {
            text[i] = str[i + 16];
        }
    }
    func_ov062_0219929c(sList->canvas, 72, y + 12, 2, 8, text, 1);
}

static void func_ov062_0218ca50(const u8 *address, int row) {
    u16 text[16];
    char buffer[16];
    OS_SNPrintf(buffer, sizeof(buffer), "%3d.%3d.%3d.%3d", address[0], address[1], address[2], address[3]);
    func_ov062_0219a728(text, (const u8 *)buffer, 16);
    func_ov062_0219929c(sList->canvas, 95, row * ROW_HEIGHT + 8, 2, 7, text, 1);
}

static void func_ov062_0218cae8(void) {
    int start = FX_DivS32(sOffset, ROW_HEIGHT);
    int top = 52 - FX_ModS32(sOffset, ROW_HEIGHT);
    int x, y, pos, i;
    if (sList->icon) {
        if (start == 0) {
            x = 38;
        } else {
            x = 256;
        }
        G2_SetOBJPosition(sList->icon, x, top);
    }
    pos = top;
    for (i = 0; i < BUFFER_ROWS; i++) {
        G2_GetOBJPosition(sList->buttons[i], (u32 *)&x, (u32 *)&y);
        G2_SetOBJPosition(sList->buttons[i], x, pos);
        pos += ROW_HEIGHT;
    }
    if (start <= 2) {
        G2_GetOBJPosition(sList->buttons[5], (u32 *)&x, (u32 *)&y);
        G2_SetOBJPosition(sList->buttons[5], x, top + (2 - start) * ROW_HEIGHT);
    } else {
        G2_SetOBJPosition(sList->buttons[5], 256, 0);
    }
    if (start >= 2 && start <= 6) {
        G2_GetOBJPosition(sList->buttons[6], (u32 *)&x, (u32 *)&y);
        G2_SetOBJPosition(sList->buttons[6], x, top + (6 - start) * ROW_HEIGHT);
    } else {
        G2_SetOBJPosition(sList->buttons[6], 256, 0);
    }
    sList->dirty = TRUE;
}

static int func_ov062_0218ccf8(void) {
    UtilPoint box[2];
    int index, i;
    if (!func_ov062_02199e64(&gUtilScreenRect)) {
        return FIELD_NONE;
    }
    index = FX_DivS32(sOffset, ROW_HEIGHT);
    box[0] = sEditBox[0];
    box[1] = sEditBox[1];
    for (i = 0; i < VISIBLE_ROWS; i++, index++) {
        if (index != 2 && index != 6 && func_ov062_02199ffc(box)) {
            return sRowFields[index];
        }
        box[0].y += ROW_HEIGHT;
    }

    index = FX_DivS32(sOffset, ROW_HEIGHT);
    for (i = 0; i < VISIBLE_ROWS; i++, index++) {
        if (index != 2) {
            continue;
        }
        box[0] = sAutoBox[0];
        box[1] = sAutoBox[1];
        box[0].y += i * ROW_HEIGHT;
        if (func_ov062_02199ffc(box)) {
            return FIELD_IP_AUTO;
        }
        box[0] = sManualBox[0];
        box[1] = sManualBox[1];
        box[0].y += i * ROW_HEIGHT;
        if (func_ov062_02199ffc(box)) {
            return FIELD_IP_MANUAL;
        }
        break;
    }

    index = FX_DivS32(sOffset, ROW_HEIGHT);
    for (i = 0; i < VISIBLE_ROWS; i++, index++) {
        if (index != 6) {
            continue;
        }
        box[0] = sAutoBox[0];
        box[1] = sAutoBox[1];
        box[0].y += i * ROW_HEIGHT;
        if (func_ov062_02199ffc(box)) {
            return FIELD_DNS_AUTO;
        }
        box[0] = sManualBox[0];
        box[1] = sManualBox[1];
        box[0].y += i * ROW_HEIGHT;
        if (func_ov062_02199ffc(box)) {
            return FIELD_DNS_MANUAL;
        }
        break;
    }

    for (i = 0; i < 3; i++) {
        if (func_ov062_02199e64(&sTouchRects[i])) {
            return i + FIELD_TEST;
        }
    }
    return FIELD_NONE;
}

static int func_ov062_0218cf6c(int index) {
    int start = FX_DivS32(sOffset, ROW_HEIGHT);
    int i;
    for (i = 0; i < VISIBLE_ROWS; i++, start++) {
        if (start == index) {
            return i;
        }
    }
    return -1;
}

static int func_ov062_0218cfb0(int row) {
    int start = FX_DivS32(sOffset, ROW_HEIGHT);
    return start + row;
}

static void func_ov062_0218cfd4(UtilTask *task, void *arg) {
    int rest;
    func_ov062_02191be4();
    func_ov062_021802b4();
    if (sOffset > 6) {
        sOffset -= 6;
    } else {
        sOffset = 0;
    }
    rest = FX_ModS32(sOffset, ROW_HEIGHT);
    if (rest == ROW_HEIGHT - 6) {
        func_ov062_0218c3b4();
        return;
    }
    if (rest > ROW_HEIGHT - 6) {
        sOffset += ROW_HEIGHT - rest;
        rest = 0;
    }
    func_ov062_0218cae8();
    if (rest) {
        return;
    }
    func_ov062_02191bc0(sOffset * THUMB_RANGE / MAX_OFFSET);
    func_ov062_02191bcc();
    func_ov062_0218d29c();
    sList->scroll = NULL;
    func_ov062_0219ac88(0, task);
}

static void func_ov062_0218d09c(UtilTask *task, void *arg) {
    int rest;
    func_ov062_02191be4();
    func_ov062_021802b4();
    sOffset += 6;
    rest = FX_ModS32(sOffset, ROW_HEIGHT);
    if (rest >= 6) {
        func_ov062_0218cae8();
        return;
    }
    sOffset -= rest;
    func_ov062_0218c3b4();
    func_ov062_02191bc0(sOffset * THUMB_RANGE / MAX_OFFSET);
    func_ov062_02191bcc();
    func_ov062_0218d29c();
    sList->scroll = NULL;
    func_ov062_0219ac88(0, task);
}

static void func_ov062_0218d140(UtilTask *task, void *arg) {
    int start, y;
    if (!sList->dirty) {
        return;
    }
    start = FX_DivS32(sOffset, ROW_HEIGHT);
    y = FX_ModS32(sOffset, ROW_HEIGHT) - 51;
    G2_SetBG0Offset(0, y);
    G2_SetBG2Offset(0, y + sMapInsets[start]);
    sList->dirty = FALSE;
}

static void func_ov062_0218d1c4(void) {
    u8 focus[] = {0, 0, 1, 2, 0, 0, 0, 1, 2, 0, 0, 3, 4, 5};
    UtilRect rect;
    int index = focus[sSelection];
    if (index >= 3) {
        func_ov062_02180108(3, sFocusRects[index].left, sFocusRects[index].right, sFocusRects[index].top);
        return;
    }
    rect = sFocusRects[index];
    rect.top += sRow * ROW_HEIGHT;
    func_ov062_02180108(1, rect.left, rect.right, rect.top);
}

static void func_ov062_0218d29c(void) {
    UtilSetting *setting;
    int index;
    if (sSelection == FIELD_TEST || sSelection == FIELD_SAVE || sSelection == FIELD_BACK) {
        func_ov062_0218d1c4();
        return;
    }
    setting = func_ov062_02192638();
    index = sRow + FX_DivS32(sOffset, ROW_HEIGHT);
    switch (index) {
        case 2:
            if (setting->autoIp) {
                sSelection = FIELD_IP_AUTO;
            } else {
                sSelection = FIELD_IP_MANUAL;
            }
            break;
        case 6:
            if (setting->autoDns) {
                sSelection = FIELD_DNS_AUTO;
            } else {
                sSelection = FIELD_DNS_MANUAL;
            }
            break;
        default:
            sSelection = sRowFields[index];
            break;
    }
    func_ov062_0218d1c4();
}

static void func_ov062_0218d34c(int field) {
    sSelection = field;
    // The original also looks up the three fixed buttons here. Their focus rectangles ignore the row.
    sRow = func_ov062_0218cf6c(sFieldRows[field]);
    func_ov062_0218d1c4();
}

static void func_ov062_0218d37c(int direction) {
    UtilSetting *setting = func_ov062_02192638();
    int result = 0;
    int field = sSelection;
    if (sSelection == FIELD_DNS_MANUAL && !setting->autoIp && (direction == 0 || direction == 2)) {
        return;
    }
    switch (sSelection) {
        case FIELD_SSID:
            if (direction == 1) {
                sSelection = FIELD_TEST;
            } else if (direction == 3) {
                sRow++;
            } else {
                result = 2;
            }
            break;
        case FIELD_DNS2:
            if (direction == 1) {
                sRow--;
            } else if (direction == 3) {
                sSelection = sList->lastButton;
            } else {
                result = 2;
            }
            break;
        case FIELD_TEST:
            if (direction == 1) {
                if (sList->buttonError) {
                    return;
                }
                func_ov062_02193240(9);
                sList->buttonError = TRUE;
                return;
            } else if (direction == 3) {
                sSelection = FIELD_SSID;
                sRow = 0;
                sOffset = 0;
                func_ov062_0218c3b4();
                func_ov062_02191bc0(0);
            } else {
                result = 2;
            }
            break;
        case FIELD_SAVE:
        case FIELD_BACK:
            sList->lastButton = sSelection;
            if (direction == 1) {
                sSelection = FIELD_DNS2;
                sRow = 3;
                sOffset = MAX_OFFSET;
                func_ov062_0218c3b4();
                func_ov062_02191bc0(THUMB_RANGE);
            } else if (direction == 3) {
                if (sList->buttonError) {
                    return;
                }
                func_ov062_02193240(9);
                sList->buttonError = TRUE;
                return;
            } else if (field == FIELD_SAVE) {
                sSelection = FIELD_BACK;
            } else {
                sSelection = FIELD_SAVE;
            }
            break;
        default:
            if (direction == 1) {
                if (sRow) {
                    sRow--;
                } else {
                    func_ov062_02193240(19);
                    sList->scroll = func_ov062_0219abe0(0, func_ov062_0218cfd4, NULL, UTIL_TASK_PRIORITY_UI);
                    return;
                }
            } else if (direction == 3) {
                if (sRow < 3) {
                    sRow++;
                } else {
                    func_ov062_02193240(19);
                    sList->scroll = func_ov062_0219abe0(0, func_ov062_0218d09c, NULL, UTIL_TASK_PRIORITY_UI);
                    return;
                }
            } else {
                result = 2;
                if (sSelection == FIELD_IP_AUTO) {
                    sSelection = FIELD_IP_MANUAL;
                } else if (sSelection == FIELD_IP_MANUAL) {
                    sSelection = FIELD_IP_AUTO;
                } else if (sSelection == FIELD_DNS_AUTO) {
                    sSelection = FIELD_DNS_MANUAL;
                } else if (sSelection == FIELD_DNS_MANUAL) {
                    sSelection = FIELD_DNS_AUTO;
                } else {
                    break;
                }
                func_ov062_02193240(8);
                func_ov062_0218d1c4();
            }
            break;
    }
    if (result == 2) {
        return;
    }
    func_ov062_02193240(8);
    if (!result) {
        func_ov062_0218d29c();
    }
}

static void func_ov062_0218d66c(void) {
    func_ov062_021919c0(sList->palette[1], sButtonColors[sSelection - FIELD_TEST],
                        sButtonColors[sSelection - FIELD_TEST]);
}

static void func_ov062_0218d6a0(UtilTask *task, void *arg) {
    int i;
    for (i = 0; i < 4; i++) {
        if (sList->highlight[i]) {
            sList->highlight[i]--;
            if (!sList->highlight[i]) {
                func_ov062_0218c3b4();
            }
        }
    }
}

static void func_ov062_0218d6f4(void) {
    u8 fields[] = {FIELD_IP_AUTO, FIELD_IP_MANUAL, FIELD_DNS_AUTO, FIELD_DNS_MANUAL};
    int i;
    for (i = 0; i < 4; i++) {
        if (sSelection == fields[i]) {
            sList->highlight[i] = 20;
            if (i & 1) {
                sList->highlight[i - 1] = 0;
                return;
            } else {
                sList->highlight[i + 1] = 0;
            }
            return;
        }
    }
}

static BOOL func_ov062_0218d7b8(void) {
    UtilSetting *setting = func_ov062_02192638();
    if (!setting->profile.ssid[0]) {
        return FALSE;
    }
    if (!setting->autoDns && !DWC_BACKUPlCheckAddress(setting->profile.dns1) &&
        !DWC_BACKUPlCheckAddress(setting->profile.dns2)) {
        return FALSE;
    }
    if (!setting->autoIp) {
        if (!DWC_BACKUPlCheckAddress(setting->profile.address)) {
            return FALSE;
        }
        if (!DWC_BACKUPlCheckAddress(setting->profile.router)) {
            return FALSE;
        }
        if (!DWC_BACKUPlCheckIp(setting->profile.address, setting->netmask)) {
            return FALSE;
        }
    }
    return TRUE;
}

static void func_ov062_0218d858(void) {
    if (func_ov062_02194864()) {
        return;
    }
    func_ov062_02193240(6);
    func_ov062_02194820();
    func_ov062_02191a28(sList->palette[0]);
    func_ov062_02183e88(func_ov062_0218d898);
}

static void func_ov062_0218d898(void) {
    if (func_ov062_02194878()) {
        return;
    }
    func_ov062_02183e88(func_ov062_0218b8c0);
}

void func_ov062_0218d8b8(BOOL manual) {
    sManual = manual;
}
