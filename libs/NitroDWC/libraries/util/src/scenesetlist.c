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

static void UtilSceneSetList_LoadGraphics(void);
static void UtilSceneSetList_ResetSelection(void);
static void UtilSceneSetList_FadeIn(void);
static void UtilSceneSetList_WaitFadeIn(void);
static void UtilSceneSetList_Update(void);
static void UtilSceneSetList_UpdateInput(void);
static BOOL UtilSceneSetList_UpdateTouch(void);
static void UtilSceneSetList_ActivateField(int field);
static void UtilSceneSetList_SetAutoIp(BOOL automatic);
static void UtilSceneSetList_SetAutoDns(BOOL automatic);
static void UtilSceneSetList_UpdateScrollbar(void);
static void UtilSceneSetList_StartCloseDelay(void);
static void UtilSceneSetList_FadeOut(void);
static void UtilSceneSetList_WaitFadeOut(void);
static void UtilSceneSetList_DrawRows(void);
static void UtilSceneSetList_DrawRowText(int index, int row);
static void UtilSceneSetList_SetRowButtons(int index, int row);
static BOOL UtilSceneSetList_IsFieldEnabled(int field);
static void UtilSceneSetList_SetButton(int type, int state, int row);
static void UtilSceneSetList_DrawText(const u8 *str, int row);
static void UtilSceneSetList_DrawAddress(const u8 *address, int row);
static void UtilSceneSetList_UpdateObjPositions(void);
static int UtilSceneSetList_GetTouchedField(void);
static int UtilSceneSetList_GetRowOfIndex(int index);
static int UtilSceneSetList_GetIndexOfRow(int row);
static void UtilSceneSetList_ScrollUp(UtilTask *task, void *arg);
static void UtilSceneSetList_ScrollDown(UtilTask *task, void *arg);
static void UtilSceneSetList_SetBgOffsetVBlank(UtilTask *task, void *arg);
static void UtilSceneSetList_ShowFocus(void);
static void UtilSceneSetList_SelectCurrentRow(void);
static void UtilSceneSetList_SelectField(int field);
static void UtilSceneSetList_MoveSelection(int direction);
static void UtilSceneSetList_HighlightSelection(void);
static void UtilSceneSetList_UpdateHighlight(UtilTask *task, void *arg);
static void UtilSceneSetList_StartHighlight(void);
static BOOL UtilSceneSetList_IsSettingValid(void);
static void UtilSceneSetList_WaitErrorWindow(void);
static void UtilSceneSetList_WaitErrorWindowClose(void);

void UtilSceneSetList_Start(void) {
    UtilSetting *setting = UtilSetting_GetCurrent();
    int i;
    sList = UtilHeap_AllocClear(sizeof(SettingList), 4);
    sList->autoDns = setting->autoDns;
    sList->lastButton = FIELD_SAVE;
    UtilSceneSetList_ResetSelection();
    UtilSceneSetList_LoadGraphics();
    if (!sManual) {
        UtilComment_Show(48, sSlotDigits[UtilMain_GetLanguage()], setting->slot + 1);
    } else {
        UtilComment_Show(69, -1, 0);
    }
    UtilCommon_ShowStep(1);
    UtilHeadline_LoadSlotList();
    UtilScrollbar_Create(2, 85, 241, 65, sOffset * THUMB_RANGE / MAX_OFFSET);
    sList->canvas = UtilFont_CreateBgCanvas(0, 1);
    for (i = 0; i < 7; i++) {
        sList->buttons[i] = UtilCellInfo_CreateObj(0, 41);
    }
    switch (setting->profile.state) {
        case 1:
            sList->icon = UtilCellInfo_CreateObj(0, 80);
            G2_SetOBJPriority(sList->icon, 3);
            break;
        case 2:
            sList->icon = UtilCellInfo_CreateObj(0, 81);
            G2_SetOBJPriority(sList->icon, 3);
            break;
    }
    sList->vblank = UtilTask_Add(1, UtilSceneSetList_SetBgOffsetVBlank, NULL, 110);
    sList->highlightTask = UtilTask_Add(0, UtilSceneSetList_UpdateHighlight, NULL, UTIL_TASK_PRIORITY_UI);
    UtilSceneSetList_DrawRows();
    UtilSceneSetList_ShowFocus();
    UtilMain_SetScene(UtilSceneSetList_FadeIn);
}

static void UtilSceneSetList_LoadGraphics(void) {
    char map[] = "char/jb3ListBack.nsc.l";
    char palette[] = "char/ybBgStep2.ncl.l";
    char buttons[] = "char/ybBgStep21.ncl.l";
    void *data;
    const char *path;
    G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x7000, GX_BG_CHARBASE_0x18000);
    UtilCommon_LoadGraphics("char/ybObjKb.ncl.l", GX_LoadOBJPltt);
    UtilCommon_LoadGraphics("char/jbBgStep2.ncg.l", GX_LoadBG3Char);
    UtilCommon_LoadGraphics("char/jbBgStep21.ncg.l", GX_LoadBG2Char);
    UtilCommon_LoadGraphics(palette, GX_LoadBGPltt);
    UtilCommon_LoadGraphics("char/jb3List.nsc.l", GX_LoadBG3Scr);
    path = UtilCommon_GetLocalizedPath(map);
    data = UtilArchive_LoadFile(path, NULL, 4);
    sList->map = data;
    UtilScreen_Init(sList->map);
    UtilScreen_SetMapDirty();
    path = UtilCommon_GetLocalizedPath(palette);
    data = UtilArchive_LoadFile(path, NULL, 4);
    sList->palette[0] = data;
    path = UtilCommon_GetLocalizedPath(buttons);
    data = UtilArchive_LoadFile(path, NULL, 4);
    sList->palette[1] = data;
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(2);
    G2_SetBG2Priority(3);
    G2_SetBG3Priority(2);
}

static void UtilSceneSetList_ResetSelection(void) {
    int resume;
    UtilSetting_GetCurrent();
    UtilMain_GetSceneArgs(NULL, &resume);
    if (resume) {
        return;
    }
    sOffset = 0;
    sSelection = FIELD_SSID;
    sRow = 0;
}

static void UtilSceneSetList_FadeIn(void) {
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 1, GX_PLANEMASK_BG0, 8);
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 0, (UTIL_SCENE_PLANES | GX_PLANEMASK_BG3), 8);
    UtilGraphics_ShowPlanes(1, GX_PLANEMASK_BG0);
    UtilGraphics_ShowPlanes(0, (UTIL_SCENE_PLANES | GX_PLANEMASK_BG3));
    UtilMain_SetScene(UtilSceneSetList_WaitFadeIn);
}

static void UtilSceneSetList_WaitFadeIn(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (UtilEffect_IsActive(0)) {
        return;
    }
    UtilMain_SetScene(UtilSceneSetList_Update);
}

static void UtilSceneSetList_Update(void) {
    UtilSceneSetList_UpdateInput();
    UtilSceneSetList_UpdateScrollbar();
}

static void UtilSceneSetList_UpdateInput(void) {
    if (sList->scroll || sList->dragging) {
        return;
    }
    if (UtilSceneSetList_UpdateTouch()) {
        return;
    }
    if (UtilInput_IsButtonPressed(PAD_BUTTON_A)) {
        UtilSceneSetList_ActivateField(sSelection);
        return;
    }
    if (UtilInput_IsButtonPressed(PAD_BUTTON_B)) {
        UtilSound_Play(7);
        sList->action = FIELD_BACK;
        UtilMain_SetScene(UtilSceneSetList_StartCloseDelay);
        return;
    }
    if (UtilInput_IsButtonRepeated(PAD_BUTTON_L)) {
        if (sOffset == MAX_OFFSET) {
            if (sList->buttonError) {
                return;
            }
            UtilSound_Play(9);
            sList->buttonError = TRUE;
            return;
        }
        UtilSound_Play(19);
        sList->scroll = UtilTask_Add(0, UtilSceneSetList_ScrollDown, NULL, UTIL_TASK_PRIORITY_UI);
        return;
    }
    if (UtilInput_IsButtonReleased(PAD_BUTTON_L)) {
        sList->buttonError = FALSE;
        return;
    }
    if (UtilInput_IsButtonRepeated(PAD_BUTTON_R)) {
        if (!sOffset) {
            if (sList->buttonError) {
                return;
            }
            UtilSound_Play(9);
            sList->buttonError = TRUE;
            return;
        }
        UtilSound_Play(19);
        sList->scroll = UtilTask_Add(0, UtilSceneSetList_ScrollUp, NULL, UTIL_TASK_PRIORITY_UI);
        return;
    }
    if (UtilInput_IsButtonReleased(PAD_BUTTON_R)) {
        sList->buttonError = FALSE;
        return;
    }
    if (UtilInput_IsButtonRepeated(PAD_KEY_UP)) {
        UtilSceneSetList_MoveSelection(1);
        return;
    }
    if (UtilInput_IsButtonReleased(PAD_KEY_UP)) {
        sList->buttonError = FALSE;
        return;
    }
    if (UtilInput_IsButtonRepeated(PAD_KEY_DOWN)) {
        UtilSceneSetList_MoveSelection(3);
        return;
    }
    if (UtilInput_IsButtonReleased(PAD_KEY_DOWN)) {
        sList->buttonError = FALSE;
        return;
    }
    if (UtilInput_IsButtonRepeated(PAD_KEY_LEFT)) {
        UtilSceneSetList_MoveSelection(0);
        return;
    }
    if (UtilInput_IsButtonRepeated(PAD_KEY_RIGHT)) {
        UtilSceneSetList_MoveSelection(2);
    }
}

static BOOL UtilSceneSetList_UpdateTouch(void) {
    int field;
    UtilSetting_GetCurrent();
    field = UtilSceneSetList_GetTouchedField();
    if (field == FIELD_NONE) {
        return FALSE;
    }
    if (!UtilSceneSetList_IsFieldEnabled(field)) {
        UtilSound_Play(9);
        return TRUE;
    }
    UtilSceneSetList_SelectField(field);
    switch (field) {
        case FIELD_IP_AUTO:
        case FIELD_IP_MANUAL:
        case FIELD_DNS_AUTO:
        case FIELD_DNS_MANUAL:
            UtilSceneSetList_StartHighlight();
            break;
    }
    UtilSceneSetList_ActivateField(field);
    return TRUE;
}

static void UtilSceneSetList_ActivateField(int field) {
    if (!UtilSceneSetList_IsFieldEnabled(field)) {
        UtilSound_Play(9);
        return;
    }
    switch (field) {
        case FIELD_IP_AUTO:
        case FIELD_IP_MANUAL:
            UtilSound_Play(6);
            UtilSceneSetList_SetAutoIp(((field - FIELD_IP_AUTO) ^ 1) != 0);
            return;
        case FIELD_DNS_AUTO:
        case FIELD_DNS_MANUAL:
            UtilSound_Play(6);
            UtilSceneSetList_SetAutoDns(((field - FIELD_DNS_AUTO) ^ 1) != 0);
            return;
    }
    sList->action = field;
    if (field == FIELD_TEST || field == FIELD_SAVE) {
        UtilSceneSetList_HighlightSelection();
        if (!UtilSceneSetList_IsSettingValid()) {
            UtilSound_Play(9);
            UtilWindow_Open(6, 1, 1, -1, 0);
            UtilMain_SetScene(UtilSceneSetList_WaitErrorWindow);
            return;
        }
        if (field == FIELD_TEST) {
            UtilSound_Play(6);
        } else {
            UtilSound_Play(14);
        }
    } else if (field == FIELD_BACK) {
        UtilSceneSetList_HighlightSelection();
        UtilSound_Play(7);
    } else {
        UtilSound_Play(6);
        UtilSceneSetList_SetButton(0, 1, UtilSceneSetList_GetRowOfIndex(sFieldRows[field]));
        UtilSceneSetList_UpdateObjPositions();
    }
    UtilScrollbar_Disable();
    UtilMain_SetScene(UtilSceneSetList_StartCloseDelay);
}

static void UtilSceneSetList_SetAutoIp(BOOL automatic) {
    UtilSetting *setting = UtilSetting_GetCurrent();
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
    UtilSetting_SetAutoIp(automatic);
    UtilSetting_SetAutoDns(dns);
    UtilSceneSetList_DrawRows();
}

static void UtilSceneSetList_SetAutoDns(BOOL automatic) {
    UtilSetting *setting = UtilSetting_GetCurrent();
    if (setting->autoDns == automatic) {
        return;
    }
    sList->autoDns = automatic;
    UtilSetting_SetAutoDns(automatic);
    UtilSceneSetList_DrawRows();
}

static void UtilSceneSetList_UpdateScrollbar(void) {
    int rest;
    if (sList->scroll) {
        return;
    }
    if (sList->dragDelay) {
        sList->dragDelay--;
    }
    switch (UtilScrollbar_GetEvent()) {
        case 1:
            sList->dragging = TRUE;
            return;
        case 2:
            if (sList->dragDelay) {
                return;
            }
            UtilFocus_Hide();
            sOffset = UtilScrollbar_GetOffset() * MAX_OFFSET / THUMB_RANGE;
            UtilSceneSetList_DrawRows();
            sList->dragDelay = 4;
            return;
        case 3:
            sList->dragging = FALSE;
            sOffset = UtilScrollbar_GetOffset() * MAX_OFFSET / THUMB_RANGE;
            UtilSound_Play(19);
            UtilSceneSetList_DrawRows();
            rest = FX_ModS32(sOffset, ROW_HEIGHT);
            if (!rest) {
                UtilSceneSetList_SelectCurrentRow();
                return;
            }
            if (rest < 16) {
                sList->scroll = UtilTask_Add(0, UtilSceneSetList_ScrollUp, NULL, UTIL_TASK_PRIORITY_UI);
                return;
            } else {
                sList->scroll = UtilTask_Add(0, UtilSceneSetList_ScrollDown, NULL, UTIL_TASK_PRIORITY_UI);
            }
            return;
        case 4:
            if (!sOffset) {
                if (sList->touchError) {
                    return;
                }
                UtilSound_Play(9);
                sList->touchError = TRUE;
                return;
            }
            UtilSound_Play(19);
            sList->scroll = UtilTask_Add(0, UtilSceneSetList_ScrollUp, NULL, UTIL_TASK_PRIORITY_UI);
            return;
        case 6:
            if (sOffset == MAX_OFFSET) {
                if (sList->touchError) {
                    return;
                }
                UtilSound_Play(9);
                sList->touchError = TRUE;
                return;
            }
            UtilSound_Play(19);
            sList->scroll = UtilTask_Add(0, UtilSceneSetList_ScrollDown, NULL, UTIL_TASK_PRIORITY_UI);
            return;
        case 5:
        case 7:
            sList->touchError = FALSE;
            return;
        case 0:
            return;
    }
}

static void UtilSceneSetList_StartCloseDelay(void) {
    UtilScrollbar_Disable();
    UtilEffect_StartWait(8);
    UtilMain_SetScene(UtilSceneSetList_FadeOut);
}

static void UtilSceneSetList_FadeOut(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 0, (UTIL_SCENE_PLANES | GX_PLANEMASK_BG3), 8);
    UtilMain_SetScene(UtilSceneSetList_WaitFadeOut);
}

static void UtilSceneSetList_WaitFadeOut(void) {
    int i, address;
    UtilSetting *setting;
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (UtilEffect_IsActive(0)) {
        return;
    }
    UtilTask_Remove(0, sList->highlightTask);
    UtilTask_Remove(1, sList->vblank);
    for (i = 0; i < 7; i++) {
        UtilObj_FreeOam(sList->buttons[i]);
    }
    if (sList->icon) {
        UtilObj_FreeOam(sList->icon);
    }
    UtilScrollbar_Delete();
    UtilFont_DeleteBgCanvasOfScreen(0);
    UtilFocus_Hide();
    if (sList->action != FIELD_SAVE) {
        UtilComment_Hide();
    }
    UtilScreen_Destroy();
    UtilArchive_UnloadFile(sList->map);
    for (i = 0; i < 2; i++) {
        UtilArchive_UnloadFile(sList->palette[i]);
    }
    UtilCommon_LoadGraphics("char/ybObjMain.ncl.l", GX_LoadOBJPltt);
    UtilGraphics_HidePlanes(1, GX_PLANEMASK_BG0);
    UtilGraphics_HidePlanes(0, (UTIL_SCENE_PLANES | GX_PLANEMASK_BG3));
    G2_SetBG0Offset(0, 0);
    G2_SetBG2Offset(0, 0);
    G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x7000, GX_BG_CHARBASE_0x10000);
    switch (sList->action) {
        case FIELD_SSID:
        case FIELD_WEP:
            UtilMain_SetSceneArgs(sList->action, 0);
            UtilMain_SetStepButtonModes(2, 0);
            UtilMain_SetScene(UtilSceneSetEdit32_Start);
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
            UtilMain_SetStepButtonModes(2, 0);
            UtilMain_SetSceneArgs(address, 0);
            UtilMain_SetScene(UtilSceneSetEditAddress_Start);
            break;
        case FIELD_TEST:
            setting = UtilSetting_GetCurrent();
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
            UtilMain_SetStepButtonModes(2, 0);
            UtilMain_SetSceneArgs(0, 0);
            UtilMain_SetScene(UtilSceneSetTest_Start);
            break;
        case FIELD_SAVE:
            UtilMain_SetStepButtonModes(0, 0);
            UtilMain_SetScene(UtilSceneSetListSave_Start);
            break;
        case FIELD_BACK:
            if (!sManual) {
                UtilMain_SetStepButtonModes(2, 1);
                UtilMain_SetScene(UtilSceneSetSelectAp_Start);
            } else {
                UtilSetting_SelectSlot(UtilSetting_GetCurrent()->slot);
                UtilMain_SetStepButtonModes(0, 1);
                UtilMain_SetScene(UtilSceneSetSelectWay_Start);
            }
            break;
    }
    UtilHeap_FreeAndClear(&sList);
}

static void UtilSceneSetList_DrawRows(void) {
    int start = FX_DivS32(sOffset, ROW_HEIGHT);
    int index, i;
    UtilFont_ClearCanvas(sList->canvas, 0);
    index = start;
    for (i = 0; i < BUFFER_ROWS; i++) {
        UtilSceneSetList_DrawRowText(index, i);
        index++;
    }
    UtilScreen_CopyToMap(&sList->map[sMapOffsets[start]], 0, 30, 19);
    index = start;
    for (i = 0; i < BUFFER_ROWS; i++) {
        UtilSceneSetList_SetRowButtons(index, i);
        index++;
    }
    UtilScreen_SetMapDirty();
    UtilFont_SetCanvasDirty(sList->canvas);
    UtilSceneSetList_UpdateObjPositions();
}

static void UtilSceneSetList_DrawRowText(int index, int row) {
    UtilSetting *setting = UtilSetting_GetCurrent();
    u8 hidden[33];
    int length;
    switch (index) {
        case 0:
            UtilSceneSetList_DrawText(setting->profile.ssid, row);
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
            UtilSceneSetList_DrawText(hidden, row);
            return;
        case 3:
            if (setting->autoIp) {
                return;
            }
            UtilSceneSetList_DrawAddress(setting->profile.address, row);
            return;
        case 4:
            if (setting->autoIp) {
                return;
            }
            UtilSceneSetList_DrawAddress(setting->netmask, row);
            return;
        case 5:
            if (setting->autoIp) {
                return;
            }
            UtilSceneSetList_DrawAddress(setting->profile.router, row);
            return;
        case 7:
            if (setting->autoDns) {
                return;
            }
            UtilSceneSetList_DrawAddress(setting->profile.dns1, row);
            return;
        case 8:
            if (setting->autoDns) {
                return;
            }
            UtilSceneSetList_DrawAddress(setting->profile.dns2, row);
            return;
    }
}

static void UtilSceneSetList_SetRowButtons(int index, int row) {
    UtilSetting *setting = UtilSetting_GetCurrent();
    int type, state;
    int manual, pressed;
    switch (index) {
        case 0:
        case 1:
            type = 0;
            state = 0;
            if (!UtilSceneSetList_IsFieldEnabled(0)) {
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
            UtilSceneSetList_SetButton(manual, pressed, row);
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
            UtilSceneSetList_SetButton(manual, pressed, row);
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
    UtilSceneSetList_SetButton(type, state, row);
}

static BOOL UtilSceneSetList_IsFieldEnabled(int field) {
    UtilSetting *setting = UtilSetting_GetCurrent();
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

static void UtilSceneSetList_SetButton(int type, int state, int row) {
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
        if (UtilSceneSetList_GetIndexOfRow(row) == 2) {
            obj = &sList->buttons[5];
        } else {
            obj = &sList->buttons[6];
        }
    }
    cell = sButtonCells[type][state];
    if (cell) {
        UtilCellInfo_CopyAttributes(0, cell, *obj);
        G2_SetOBJPosition(*obj, x[type], 0);
        G2_SetOBJPriority(*obj, 3);
    } else {
        G2_SetOBJPosition(*obj, 256, 0);
    }
}

static void UtilSceneSetList_DrawText(const u8 *str, int row) {
    u16 text[17];
    int length, count, i, y;
    MI_CpuClear8(text, sizeof(text));
    length = UtilStr_GetLength(str, WM_SIZE_SSID);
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
    UtilFont_DrawTextFixedWidth(sList->canvas, 72, y, 2, 8, text, 1);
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
    UtilFont_DrawTextFixedWidth(sList->canvas, 72, y + 12, 2, 8, text, 1);
}

static void UtilSceneSetList_DrawAddress(const u8 *address, int row) {
    u16 text[16];
    char buffer[16];
    OS_SNPrintf(buffer, sizeof(buffer), "%3d.%3d.%3d.%3d", address[0], address[1], address[2], address[3]);
    UtilStr_CopyToUtf16(text, (const u8 *)buffer, 16);
    UtilFont_DrawTextFixedWidth(sList->canvas, 95, row * ROW_HEIGHT + 8, 2, 7, text, 1);
}

static void UtilSceneSetList_UpdateObjPositions(void) {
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

static int UtilSceneSetList_GetTouchedField(void) {
    UtilPoint box[2];
    int index, i;
    if (!UtilInput_IsTouchPressed(&gUtilScreenRect)) {
        return FIELD_NONE;
    }
    index = FX_DivS32(sOffset, ROW_HEIGHT);
    box[0] = sEditBox[0];
    box[1] = sEditBox[1];
    for (i = 0; i < VISIBLE_ROWS; i++, index++) {
        if (index != 2 && index != 6 && UtilInput_IsTouchPressedInBox(box)) {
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
        if (UtilInput_IsTouchPressedInBox(box)) {
            return FIELD_IP_AUTO;
        }
        box[0] = sManualBox[0];
        box[1] = sManualBox[1];
        box[0].y += i * ROW_HEIGHT;
        if (UtilInput_IsTouchPressedInBox(box)) {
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
        if (UtilInput_IsTouchPressedInBox(box)) {
            return FIELD_DNS_AUTO;
        }
        box[0] = sManualBox[0];
        box[1] = sManualBox[1];
        box[0].y += i * ROW_HEIGHT;
        if (UtilInput_IsTouchPressedInBox(box)) {
            return FIELD_DNS_MANUAL;
        }
        break;
    }

    for (i = 0; i < 3; i++) {
        if (UtilInput_IsTouchPressed(&sTouchRects[i])) {
            return i + FIELD_TEST;
        }
    }
    return FIELD_NONE;
}

static int UtilSceneSetList_GetRowOfIndex(int index) {
    int start = FX_DivS32(sOffset, ROW_HEIGHT);
    int i;
    for (i = 0; i < VISIBLE_ROWS; i++, start++) {
        if (start == index) {
            return i;
        }
    }
    return -1;
}

static int UtilSceneSetList_GetIndexOfRow(int row) {
    int start = FX_DivS32(sOffset, ROW_HEIGHT);
    return start + row;
}

static void UtilSceneSetList_ScrollUp(UtilTask *task, void *arg) {
    int rest;
    UtilScrollbar_Disable();
    UtilFocus_Hide();
    if (sOffset > 6) {
        sOffset -= 6;
    } else {
        sOffset = 0;
    }
    rest = FX_ModS32(sOffset, ROW_HEIGHT);
    if (rest == ROW_HEIGHT - 6) {
        UtilSceneSetList_DrawRows();
        return;
    }
    if (rest > ROW_HEIGHT - 6) {
        sOffset += ROW_HEIGHT - rest;
        rest = 0;
    }
    UtilSceneSetList_UpdateObjPositions();
    if (rest) {
        return;
    }
    UtilScrollbar_SetOffset(sOffset * THUMB_RANGE / MAX_OFFSET);
    UtilScrollbar_Enable();
    UtilSceneSetList_SelectCurrentRow();
    sList->scroll = NULL;
    UtilTask_RemoveLater(0, task);
}

static void UtilSceneSetList_ScrollDown(UtilTask *task, void *arg) {
    int rest;
    UtilScrollbar_Disable();
    UtilFocus_Hide();
    sOffset += 6;
    rest = FX_ModS32(sOffset, ROW_HEIGHT);
    if (rest >= 6) {
        UtilSceneSetList_UpdateObjPositions();
        return;
    }
    sOffset -= rest;
    UtilSceneSetList_DrawRows();
    UtilScrollbar_SetOffset(sOffset * THUMB_RANGE / MAX_OFFSET);
    UtilScrollbar_Enable();
    UtilSceneSetList_SelectCurrentRow();
    sList->scroll = NULL;
    UtilTask_RemoveLater(0, task);
}

static void UtilSceneSetList_SetBgOffsetVBlank(UtilTask *task, void *arg) {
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

static void UtilSceneSetList_ShowFocus(void) {
    u8 focus[] = {0, 0, 1, 2, 0, 0, 0, 1, 2, 0, 0, 3, 4, 5};
    UtilRect rect;
    int index = focus[sSelection];
    if (index >= 3) {
        UtilFocus_ShowSides(3, sFocusRects[index].left, sFocusRects[index].right, sFocusRects[index].top);
        return;
    }
    rect = sFocusRects[index];
    rect.top += sRow * ROW_HEIGHT;
    UtilFocus_ShowSides(1, rect.left, rect.right, rect.top);
}

static void UtilSceneSetList_SelectCurrentRow(void) {
    UtilSetting *setting;
    int index;
    if (sSelection == FIELD_TEST || sSelection == FIELD_SAVE || sSelection == FIELD_BACK) {
        UtilSceneSetList_ShowFocus();
        return;
    }
    setting = UtilSetting_GetCurrent();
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
    UtilSceneSetList_ShowFocus();
}

static void UtilSceneSetList_SelectField(int field) {
    sSelection = field;
    // The original also looks up the three fixed buttons here. Their focus rectangles ignore the row.
    sRow = UtilSceneSetList_GetRowOfIndex(sFieldRows[field]);
    UtilSceneSetList_ShowFocus();
}

static void UtilSceneSetList_MoveSelection(int direction) {
    UtilSetting *setting = UtilSetting_GetCurrent();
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
                UtilSound_Play(9);
                sList->buttonError = TRUE;
                return;
            } else if (direction == 3) {
                sSelection = FIELD_SSID;
                sRow = 0;
                sOffset = 0;
                UtilSceneSetList_DrawRows();
                UtilScrollbar_SetOffset(0);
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
                UtilSceneSetList_DrawRows();
                UtilScrollbar_SetOffset(THUMB_RANGE);
            } else if (direction == 3) {
                if (sList->buttonError) {
                    return;
                }
                UtilSound_Play(9);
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
                    UtilSound_Play(19);
                    sList->scroll = UtilTask_Add(0, UtilSceneSetList_ScrollUp, NULL, UTIL_TASK_PRIORITY_UI);
                    return;
                }
            } else if (direction == 3) {
                if (sRow < 3) {
                    sRow++;
                } else {
                    UtilSound_Play(19);
                    sList->scroll = UtilTask_Add(0, UtilSceneSetList_ScrollDown, NULL, UTIL_TASK_PRIORITY_UI);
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
                UtilSound_Play(8);
                UtilSceneSetList_ShowFocus();
            }
            break;
    }
    if (result == 2) {
        return;
    }
    UtilSound_Play(8);
    if (!result) {
        UtilSceneSetList_SelectCurrentRow();
    }
}

static void UtilSceneSetList_HighlightSelection(void) {
    UtilScreen_LoadPalette(sList->palette[1], sButtonColors[sSelection - FIELD_TEST],
                           sButtonColors[sSelection - FIELD_TEST]);
}

static void UtilSceneSetList_UpdateHighlight(UtilTask *task, void *arg) {
    int i;
    for (i = 0; i < 4; i++) {
        if (sList->highlight[i]) {
            sList->highlight[i]--;
            if (!sList->highlight[i]) {
                UtilSceneSetList_DrawRows();
            }
        }
    }
}

static void UtilSceneSetList_StartHighlight(void) {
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

static BOOL UtilSceneSetList_IsSettingValid(void) {
    UtilSetting *setting = UtilSetting_GetCurrent();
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

static void UtilSceneSetList_WaitErrorWindow(void) {
    if (UtilWindow_GetSelection()) {
        return;
    }
    UtilSound_Play(6);
    UtilWindow_Close();
    UtilScreen_LoadAllPalettes(sList->palette[0]);
    UtilMain_SetScene(UtilSceneSetList_WaitErrorWindowClose);
}

static void UtilSceneSetList_WaitErrorWindowClose(void) {
    if (UtilWindow_IsOpen()) {
        return;
    }
    UtilMain_SetScene(UtilSceneSetList_Update);
}

void UtilSceneSetList_SetManual(BOOL manual) {
    sManual = manual;
}
