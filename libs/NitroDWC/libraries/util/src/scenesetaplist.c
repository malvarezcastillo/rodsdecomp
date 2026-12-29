#include <util_private.h>

#define ROW_HEIGHT 28
#define VISIBLE_ROWS 4
#define BUFFER_ROWS (VISIBLE_ROWS + 1)

typedef struct AccessPointList {
    UtilAccessPoint *entries;
    void *map;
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

static void UtilSceneSetApList_LoadGraphics(void);
static void UtilSceneSetApList_CreateScrollbar(void);
static void UtilSceneSetApList_CreateObjs(void);
static void UtilSceneSetApList_FadeIn(void);
static void UtilSceneSetApList_WaitFadeIn(void);
static void UtilSceneSetApList_WaitButtonOpen(void);
static void UtilSceneSetApList_Update(void);
static void UtilSceneSetApList_UpdateInput(void);
static void UtilSceneSetApList_UpdateScrollbar(void);
static void UtilSceneSetApList_HandleSelection(void);
static void UtilSceneSetApList_StartCloseDelay(void);
static void UtilSceneSetApList_FadeOut(void);
static void UtilSceneSetApList_WaitFadeOut(void);
static void UtilSceneSetApList_DrawRows(void);
static void UtilSceneSetApList_DrawRowSsid(int index, int row);
static void UtilSceneSetApList_SetRowIcons(int index, int row);
static void UtilSceneSetApList_UpdateObjPositions(void);
static void UtilSceneSetApList_ScrollUp(UtilTask *task, void *arg);
static void UtilSceneSetApList_ScrollDown(UtilTask *task, void *arg);
static void UtilSceneSetApList_SetBgOffsetVBlank(UtilTask *task, void *arg);
static void UtilSceneSetApList_ShowFocus(void);
static void UtilSceneSetApList_MoveSelection(int direction);
static void UtilSceneSetApList_StartScrollUp(void);
static void UtilSceneSetApList_StartScrollDown(void);
static void UtilSceneSetApList_HighlightSearchButton(void);
static void UtilSceneSetApList_WaitErrorWindow(void);
static void UtilSceneSetApList_WaitErrorWindowClose(void);

void UtilSceneSetApList_Start(void) {
    int resume;
    sList = UtilHeap_AllocClear(sizeof(AccessPointList), 4);
    UtilMain_GetSceneArgs(&resume, NULL);
    if (!resume) {
        sRow = 0;
        sOffset = 0;
    }
    sList->count = UtilSearch_GetApList(&sList->entries);
    UtilSceneSetApList_LoadGraphics();
    UtilHeadline_LoadSlotSetting();
    UtilComment_Show(52, -1, 0);
    UtilCommon_ShowStep(2);
    UtilSceneSetApList_CreateScrollbar();
    UtilSceneSetApList_CreateObjs();
    sList->canvas = UtilFont_CreateBgCanvas(0, 0);
    sList->vblank = UtilTask_Add(1, UtilSceneSetApList_SetBgOffsetVBlank, NULL, 110);
    UtilSceneSetApList_DrawRows();
    UtilSceneSetApList_ShowFocus();
    UtilMain_SetScene(UtilSceneSetApList_FadeIn);
}

static void UtilSceneSetApList_LoadGraphics(void) {
    char map[] = "char/xb4ApListBack.nsc.l";
    char palette[] = "char/ybBgStep31.ncl.l";
    UtilCommon_LoadGraphics("char/jb4ApList.nsc.l", GX_LoadBG3Scr);
    sList->map = UtilArchive_LoadFile(UtilCommon_GetLocalizedPath(map), NULL, 4);
    UtilScreen_Init(sList->map);
    UtilScreen_SetMapDirty();
    sList->palette = UtilArchive_LoadFile(UtilCommon_GetLocalizedPath(palette), NULL, 4);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(2);
    G2_SetBG2Priority(3);
    G2_SetBG3Priority(2);
}

static void UtilSceneSetApList_CreateScrollbar(void) {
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
    UtilScrollbar_Create(type, 85, 236, 63, offset);
}

static void UtilSceneSetApList_CreateObjs(void) {
    int count = sList->count;
    int i;
    if (count > BUFFER_ROWS) {
        count = BUFFER_ROWS;
    }
    for (i = 0; i < count; i++) {
        sList->security[i] = UtilCellInfo_CreateObj(0, 46);
        sList->signal[i] = UtilCellInfo_CreateObj(0, 24);
    }
    for (i = 0; i < sizeof(sSecurityCells); i++) {
        UtilCellInfo_CopyAttributes(0, sSecurityCells[i], sList->security[0]);
        sList->securityTiles[i] = G2_GetOBJCharName(sList->security[0]);
    }
    for (i = 0; i < sizeof(sSignalCells); i++) {
        UtilCellInfo_CopyAttributes(0, sSignalCells[i], sList->signal[0]);
        sList->signalTiles[i] = G2_GetOBJCharName(sList->signal[0]);
    }
    for (i = 0; i < count; i++) {
        G2_SetOBJPriority(sList->security[i], 3);
        G2_SetOBJPriority(sList->signal[i], 3);
    }
}

static void UtilSceneSetApList_FadeIn(void) {
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 1, GX_PLANEMASK_BG0, 8);
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 0, (UTIL_SCENE_PLANES | GX_PLANEMASK_BG3), 8);
    UtilGraphics_ShowPlanes(1, GX_PLANEMASK_BG0);
    UtilGraphics_ShowPlanes(0, (UTIL_SCENE_PLANES | GX_PLANEMASK_BG3));
    UtilMain_SetScene(UtilSceneSetApList_WaitFadeIn);
}

static void UtilSceneSetApList_WaitFadeIn(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (UtilEffect_IsActive(0)) {
        return;
    }
    UtilCommon_OpenButton(0);
    UtilMain_SetScene(UtilSceneSetApList_WaitButtonOpen);
}

static void UtilSceneSetApList_WaitButtonOpen(void) {
    if (UtilButton_GetSelection() == -2) {
        return;
    }
    UtilButton_Enable();
    UtilMain_SetScene(UtilSceneSetApList_Update);
}

static void UtilSceneSetApList_Update(void) {
    UtilSceneSetApList_UpdateInput();
    UtilSceneSetApList_UpdateScrollbar();
    UtilSceneSetApList_HandleSelection();
}

static void UtilSceneSetApList_UpdateInput(void) {
    int i;
    if (sList->scroll || sList->dragging) {
        return;
    }
    if (UtilInput_IsTouchPressed(&gUtilScreenRect)) {
        sList->pressed = -1;
        for (i = 0; i < sizeof(sTouchRects) / sizeof(*sTouchRects); i++) {
            if (UtilInput_IsTouchPressed(&sTouchRects[i])) {
                if (i < VISIBLE_ROWS) {
                    sList->pressed = i;
                    break;
                }
                UtilButton_SelectIfNone(1);
                sRow = i;
                UtilSceneSetApList_ShowFocus();
                return;
            }
        }
    }
    if (UtilInput_IsTouchReleased(&gUtilScreenRect)) {
        for (i = 0; i < VISIBLE_ROWS; i++) {
            if (UtilInput_IsTouchReleased(&sTouchRects[i])) {
                if (sList->pressed != i) {
                    break;
                }
                if (i >= sList->count) {
                    UtilSound_Play(9);
                    break;
                }
                UtilButton_SelectIfNone(1);
                sRow = i;
                UtilSceneSetApList_ShowFocus();
                return;
            }
        }
    }
    if (UtilInput_IsButtonPressed(PAD_BUTTON_A)) {
        UtilButton_SelectIfNone(1);
        UtilScrollbar_Disable();
        return;
    }
    if (UtilInput_IsButtonPressed(PAD_BUTTON_B)) {
        UtilButton_SelectIfNone(0);
        return;
    }
    if (UtilInput_IsButtonRepeated(PAD_BUTTON_L)) {
        UtilSceneSetApList_StartScrollDown();
        return;
    }
    if (UtilInput_IsButtonReleased(PAD_BUTTON_L)) {
        sList->buttonError = FALSE;
        return;
    }
    if (UtilInput_IsButtonRepeated(PAD_BUTTON_R)) {
        UtilSceneSetApList_StartScrollUp();
        return;
    }
    if (UtilInput_IsButtonReleased(PAD_BUTTON_R)) {
        sList->buttonError = FALSE;
        return;
    }
    if (UtilInput_IsButtonRepeated(PAD_KEY_UP)) {
        UtilSceneSetApList_MoveSelection(1);
        return;
    }
    if (UtilInput_IsButtonReleased(PAD_KEY_UP)) {
        sList->buttonError = FALSE;
        return;
    }
    if (UtilInput_IsButtonRepeated(PAD_KEY_DOWN)) {
        UtilSceneSetApList_MoveSelection(3);
        return;
    }
    if (UtilInput_IsButtonReleased(PAD_KEY_DOWN)) {
        sList->buttonError = FALSE;
        return;
    }
}

static void UtilSceneSetApList_UpdateScrollbar(void) {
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
            UtilButton_Disable();
            return;
        case 2:
            if (sList->dragDelay) {
                return;
            }
            UtilFocus_Hide();
            sOffset = FX_DivS32(sList->maxOffset * UtilScrollbar_GetOffset(), sList->thumbRange);
            UtilSceneSetApList_DrawRows();
            sList->dragDelay = 4;
            return;
        case 3:
            sList->dragging = FALSE;
            UtilButton_Enable();
            sOffset = FX_DivS32(sList->maxOffset * UtilScrollbar_GetOffset(), sList->thumbRange);
            UtilSound_Play(19);
            UtilSceneSetApList_DrawRows();
            rest = FX_ModS32(sOffset, ROW_HEIGHT);
            if (!rest) {
                UtilSceneSetApList_ShowFocus();
                return;
            }
            if (rest < ROW_HEIGHT / 2) {
                sList->scroll = UtilTask_Add(0, UtilSceneSetApList_ScrollUp, NULL, UTIL_TASK_PRIORITY_UI);
                return;
            } else {
                sList->scroll = UtilTask_Add(0, UtilSceneSetApList_ScrollDown, NULL, UTIL_TASK_PRIORITY_UI);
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
            sList->scroll = UtilTask_Add(0, UtilSceneSetApList_ScrollUp, NULL, UTIL_TASK_PRIORITY_UI);
            return;
        case 6:
            if (sList->count <= VISIBLE_ROWS || sOffset == sList->maxOffset) {
                if (sList->touchError) {
                    return;
                }
                UtilSound_Play(9);
                sList->touchError = TRUE;
                return;
            }
            UtilSound_Play(19);
            sList->scroll = UtilTask_Add(0, UtilSceneSetApList_ScrollDown, NULL, UTIL_TASK_PRIORITY_UI);
            return;
        case 5:
        case 7:
            sList->touchError = FALSE;
            return;
        case 0:
            return;
    }
}

static void UtilSceneSetApList_HandleSelection(void) {
    int index;
    if (sList->scroll || sList->dragging) {
        return;
    }
    switch (UtilButton_GetSelection()) {
        case 0:
            UtilSound_Play(7);
            break;
        case 1:
            if (sRow == VISIBLE_ROWS) {
                sList->confirmed = TRUE;
                UtilSound_Play(6);
                UtilSceneSetApList_HighlightSearchButton();
                break;
            }
            index = sRow + FX_DivS32(sOffset, ROW_HEIGHT);
            if (sList->entries[index].security == 2) {
                UtilSound_Play(9);
                UtilScrollbar_Disable();
                UtilButton_Disable();
                UtilWindow_Open(14, 1, 1, -1, 0);
                UtilMain_SetScene(UtilSceneSetApList_WaitErrorWindow);
                return;
            }
            sList->confirmed = TRUE;
            sList->selected = index;
            UtilSound_Play(6);
            break;
        default:
            return;
    }
    UtilMain_SetScene(UtilSceneSetApList_StartCloseDelay);
}

static void UtilSceneSetApList_StartCloseDelay(void) {
    UtilButton_Disable();
    UtilEffect_StartWait(8);
    UtilMain_SetScene(UtilSceneSetApList_FadeOut);
}

static void UtilSceneSetApList_FadeOut(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (sList->confirmed) {
        UtilButton_Close();
    } else {
        UtilButton_Disable();
    }
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 0, (UTIL_SCENE_PLANES | GX_PLANEMASK_BG3), 8);
    UtilMain_SetScene(UtilSceneSetApList_WaitFadeOut);
}

static void UtilSceneSetApList_WaitFadeOut(void) {
    int i;
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (UtilEffect_IsActive(0)) {
        return;
    }
    if (!UtilButton_IsNotClosing()) {
        return;
    }
    UtilTask_Remove(1, sList->vblank);
    for (i = 0; i < BUFFER_ROWS; i++) {
        if (sList->security[i]) {
            UtilObj_FreeOam(sList->security[i]);
        }
        if (sList->signal[i]) {
            UtilObj_FreeOam(sList->signal[i]);
        }
    }
    UtilFont_DeleteBgCanvas(sList->canvas);
    UtilScrollbar_Delete();
    UtilFocus_Hide();
    UtilComment_Hide();
    UtilScreen_Destroy();
    UtilArchive_UnloadFile(sList->map);
    UtilArchive_UnloadFile(sList->palette);
    UtilGraphics_HidePlanes(1, GX_PLANEMASK_BG0);
    UtilGraphics_HidePlanes(0, (UTIL_SCENE_PLANES | GX_PLANEMASK_BG3));
    G2_SetBG0Offset(0, 0);
    G2_SetBG2Offset(0, 0);
    if (!sList->confirmed) {
        UtilSearch_Destroy();
        UtilSetting_SelectSlot(UtilSetting_GetCurrent()->slot);
        UtilMain_SetStepButtonModes(2, 0);
        UtilMain_SetScene(UtilSceneSetSelectWay_Start);
    } else if (sRow == VISIBLE_ROWS) {
        UtilSearch_Destroy();
        UtilMain_SetStepButtonModes(0, 1);
        UtilMain_SetScene(UtilSceneSetSearch_Start);
    } else {
        UtilSetting_SetSsid(sList->entries[sList->selected].ssid);
        UtilMain_SetStepButtonModes(0, 0);
        if (sList->entries[sList->selected].security) {
            UtilMain_SetStepButtonModes(0, 1);
            UtilMain_SetSceneArgs(1, 1);
            UtilMain_SetScene(UtilSceneSetEdit32_Start);
        } else {
            UtilMain_SetStepButtonModes(0, 1);
            UtilMain_SetSceneArgs(0, 1);
            UtilMain_SetScene(UtilSceneSetTestConfirm_Start);
        }
    }
    UtilHeap_FreeAndClear(&sList);
}

static void UtilSceneSetApList_DrawRows(void) {
    int count;
    int index, i;
    int start = FX_DivS32(sOffset, ROW_HEIGHT);
    count = sList->count;
    UtilFont_ClearCanvas(sList->canvas, 0);
    if (count > BUFFER_ROWS) {
        count = BUFFER_ROWS;
    }
    index = start;
    for (i = 0; i < count; i++) {
        UtilSceneSetApList_DrawRowSsid(index, i);
        index++;
    }
    index = start;
    for (i = 0; i < count; i++) {
        UtilSceneSetApList_SetRowIcons(index, i);
        index++;
    }
    UtilFont_SetCanvasDirty(sList->canvas);
    UtilSceneSetApList_UpdateObjPositions();
}

static void UtilSceneSetApList_DrawRowSsid(int index, int row) {
    int i, count;
    int length = UtilStr_GetLength(sList->entries[index].ssid, WM_SIZE_SSID);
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
    UtilFont_DrawTextFixedWidth(sList->canvas, 10, y, 2, 10, text, 1);
    if (length <= 16) {
        return;
    }
    MI_CpuClear8(text, sizeof(text));
    for (i = 0; i < length - 16; i++) {
        text[i] = sList->entries[index].ssid[i + 16];
    }
    UtilFont_DrawTextFixedWidth(sList->canvas, 10, y + 12, 2, 10, text, 1);
}

static void UtilSceneSetApList_SetRowIcons(int index, int row) {
    if (index >= sList->count) {
        return;
    }
    G2_SetOBJCharName(sList->security[row], sList->securityTiles[sList->entries[index].security]);
    G2_SetOBJCharName(sList->signal[row], sList->signalTiles[sList->entries[index].linkLevel]);
}

static void UtilSceneSetApList_UpdateObjPositions(void) {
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

static void UtilSceneSetApList_ScrollUp(UtilTask *task, void *arg) {
    int rest;
    UtilScrollbar_Disable();
    UtilFocus_Hide();
    if (sOffset > 4) {
        sOffset -= 4;
    } else {
        sOffset = 0;
    }
    rest = FX_ModS32(sOffset, ROW_HEIGHT);
    if (rest == ROW_HEIGHT - 4) {
        UtilSceneSetApList_DrawRows();
        return;
    }
    if (rest > ROW_HEIGHT - 4) {
        sOffset += ROW_HEIGHT - rest;
        rest = 0;
    }
    UtilSceneSetApList_UpdateObjPositions();
    if (rest) {
        return;
    }
    UtilScrollbar_SetOffset(FX_DivS32(sOffset * sList->thumbRange, sList->maxOffset));
    UtilScrollbar_Enable();
    UtilSceneSetApList_ShowFocus();
    sList->scroll = NULL;
    UtilTask_RemoveLater(0, task);
}

static void UtilSceneSetApList_ScrollDown(UtilTask *task, void *arg) {
    int rest;
    UtilScrollbar_Disable();
    UtilFocus_Hide();
    sOffset += 4;
    rest = FX_ModS32(sOffset, ROW_HEIGHT);
    if (rest >= 4) {
        UtilSceneSetApList_UpdateObjPositions();
        return;
    }
    sOffset -= rest;
    UtilSceneSetApList_DrawRows();
    UtilScrollbar_SetOffset(FX_DivS32(sOffset * sList->thumbRange, sList->maxOffset));
    UtilScrollbar_Enable();
    UtilSceneSetApList_ShowFocus();
    sList->scroll = NULL;
    UtilTask_RemoveLater(0, task);
}

static void UtilSceneSetApList_SetBgOffsetVBlank(UtilTask *task, void *arg) {
    int y;
    if (!sList->dirty) {
        return;
    }
    y = FX_ModS32(sOffset, ROW_HEIGHT) - 50;
    G2_SetBG0Offset(0, y);
    G2_SetBG2Offset(0, y);
    sList->dirty = FALSE;
}

static void UtilSceneSetApList_ShowFocus(void) {
    UtilFocus_ShowSides(sRow < VISIBLE_ROWS ? 2 : 3, sFocusRects[sRow].left, sFocusRects[sRow].right,
                        sFocusRects[sRow].top);
}

static void UtilSceneSetApList_MoveSelection(int direction) {
    BOOL moved = TRUE;
    switch (sRow) {
        case 0:
            if (direction == 1) {
                if (!sOffset) {
                    sRow = 4;
                } else {
                    UtilSound_Play(19);
                    sList->scroll = UtilTask_Add(0, UtilSceneSetApList_ScrollUp, NULL, UTIL_TASK_PRIORITY_UI);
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
                UtilSceneSetApList_StartScrollDown();
                return;
            }
            break;
        case 4:
            if (direction == 1) {
                moved = FALSE;
            } else {
                sOffset = 0;
                sRow = 0;
                UtilSceneSetApList_DrawRows();
                UtilScrollbar_SetOffset(0);
            }
            break;
    }
    if (!moved) {
        if (sList->buttonError) {
            return;
        }
        UtilSound_Play(9);
        sList->buttonError = TRUE;
        return;
    }
    UtilSound_Play(8);
    UtilSceneSetApList_ShowFocus();
}

static void UtilSceneSetApList_StartScrollUp(void) {
    if (!sOffset) {
        if (sList->buttonError) {
            return;
        }
        UtilSound_Play(9);
        sList->buttonError = TRUE;
        return;
    }
    UtilSound_Play(19);
    sList->scroll = UtilTask_Add(0, UtilSceneSetApList_ScrollUp, NULL, UTIL_TASK_PRIORITY_UI);
}

static void UtilSceneSetApList_StartScrollDown(void) {
    if (sOffset == sList->maxOffset || sList->count <= VISIBLE_ROWS) {
        if (sList->buttonError) {
            return;
        }
        UtilSound_Play(9);
        sList->buttonError = TRUE;
        return;
    }
    UtilSound_Play(19);
    sList->scroll = UtilTask_Add(0, UtilSceneSetApList_ScrollDown, NULL, UTIL_TASK_PRIORITY_UI);
}

static void UtilSceneSetApList_HighlightSearchButton(void) {
    u8 colors[] = {2};
    UtilScreen_LoadPalette(sList->palette, colors[0], colors[0]);
}

static void UtilSceneSetApList_WaitErrorWindow(void) {
    if (UtilWindow_GetSelection()) {
        return;
    }
    UtilSound_Play(6);
    UtilWindow_Close();
    UtilMain_SetScene(UtilSceneSetApList_WaitErrorWindowClose);
}

static void UtilSceneSetApList_WaitErrorWindowClose(void) {
    if (UtilWindow_IsOpen()) {
        return;
    }
    UtilButton_Enable();
    UtilScrollbar_Enable();
    UtilMain_SetScene(UtilSceneSetApList_Update);
}
