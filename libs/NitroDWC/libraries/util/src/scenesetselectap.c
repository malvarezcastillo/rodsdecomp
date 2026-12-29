#include <util_private.h>

#include <util/dwc_utility.h>

typedef struct SelectApWork {
    void *palette;
    UtilCell *slots[3];
    UtilCell *erase[3];
    u8 column;
    u8 action;
} SelectApWork; // size: 0x20

static const UtilPoint sPositions[] = {{8, 48}, {90, 48}, {172, 48}, {12, 88}, {94, 88}, {176, 88}};
static const UtilRect sButtons[] = {{8, 32, 84, 86},  {90, 32, 166, 86},  {172, 32, 248, 86}, {8, 120, 248, 160},
                                    {8, 84, 84, 112}, {90, 84, 166, 112}, {172, 84, 248, 112}};
static const UtilRect sFocus[] = {{6, 30, 70, 72},  {88, 30, 152, 72},  {170, 30, 234, 72}, {6, 118, 234, 146},
                                  {9, 84, 67, 112}, {91, 84, 149, 112}, {173, 84, 231, 112}};
static SelectApWork *sMenu;
static u8 sSelection;
static const u8 sSlotCells[] = {19, 20, 18, 86};
static const s8 sDigitIndex[] = {3, 45, 39, 29, 50, 48, 6};

static void UtilSceneSetSelectAp_LoadGraphics(void);
static void UtilSceneSetSelectAp_CreateCells(void);
static void UtilSceneSetSelectAp_FadeIn(void);
static void UtilSceneSetSelectAp_WaitFadeIn(void);
static void UtilSceneSetSelectAp_WaitButtonOpen(void);
static void UtilSceneSetSelectAp_Update(void);
static void UtilSceneSetSelectAp_UpdateInput(void);
static void UtilSceneSetSelectAp_UpdateAfterInput(void);
static void UtilSceneSetSelectAp_HandleSelection(void);
static void UtilSceneSetSelectAp_StartCloseDelay(void);
static void UtilSceneSetSelectAp_FadeOut(void);
static void UtilSceneSetSelectAp_WaitFadeOut(void);
static void UtilSceneSetSelectAp_ShowFocus(void);
static void UtilSceneSetSelectAp_MoveSelection(int direction);
static void UtilSceneSetSelectAp_ShowPressedEraseButton(void);
static void UtilSceneSetSelectAp_WaitConfirmWindow(void);
static void UtilSceneSetSelectAp_WaitConfirmWindowClose(void);
static void UtilSceneSetSelectAp_HighlightSelection(void);

void UtilSceneSetSelectAp_Start(void) {
    sMenu = UtilHeap_AllocClear(sizeof(SelectApWork), 4);
    sMenu->action = 0;
    UtilSceneSetSelectAp_LoadGraphics();
    UtilHeadline_Load(1);
    UtilComment_Show(47, -1, 0);
    UtilCommon_ShowStep(0);
    UtilSceneSetSelectAp_CreateCells();
    UtilSceneSetSelectAp_ShowFocus();
    UtilMain_SetScene(UtilSceneSetSelectAp_FadeIn);
}

static void UtilSceneSetSelectAp_LoadGraphics(void) {
    char selected[] = "char/ybBgStep11.ncl.l";

    UtilCommon_LoadGraphics("char/ybObjWay.ncl.l", GX_LoadOBJPltt);
    UtilCommon_LoadGraphics("char/jbBgStep1.ncg.l", GX_LoadBG2Char);
    UtilCommon_LoadGraphics("char/jbBgStep1.ncl.l", GX_LoadBGPltt);
    UtilCommon_LoadGraphics("char/jb2Ap.nsc.l", GX_LoadBG2Scr);
    sMenu->palette = UtilArchive_LoadFile(UtilCommon_GetLocalizedPath(selected), NULL, 4);
    UtilGraphics_ShowPlanes(1, GX_PLANEMASK_OBJ);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void UtilSceneSetSelectAp_CreateCells(void) {
    int state;
    int i;

    for (i = 0; i < 3; i++) {
        state = UtilSetting_GetSlotState(i);
        if (state == 0xff) {
            state = 3;
        } else {
            int erase = i + 3;

            sMenu->erase[i] = UtilCellInfo_CreateCell(0, 17, TRUE);
            UtilCell_SetPosition(sMenu->erase[i], -1, sPositions[erase].x, sPositions[erase].y);
            UtilCell_SetPriority(sMenu->erase[i], -1, 3);
        }
        sMenu->slots[i] = UtilCellInfo_CreateCell(0, sSlotCells[state], TRUE);
        UtilCell_SetPosition(sMenu->slots[i], -1, sPositions[i].x, sPositions[i].y);
        UtilCell_SetPriority(sMenu->slots[i], -1, 3);
    }
}

static void UtilSceneSetSelectAp_FadeIn(void) {
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 1, GX_PLANEMASK_BG0, 8);
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ), 8);
    UtilGraphics_ShowPlanes(1, GX_PLANEMASK_BG0);
    UtilGraphics_ShowPlanes(0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ));
    UtilMain_SetScene(UtilSceneSetSelectAp_WaitFadeIn);
}

static void UtilSceneSetSelectAp_WaitFadeIn(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (UtilEffect_IsActive(0)) {
        return;
    }
    UtilCommon_OpenButton(0);
    UtilMain_SetScene(UtilSceneSetSelectAp_WaitButtonOpen);
}

static void UtilSceneSetSelectAp_WaitButtonOpen(void) {
    if (UtilButton_GetSelection() == -2) {
        return;
    }
    if (UtilStep_IsSliding() == TRUE) {
        return;
    }
    UtilButton_Enable();
    UtilMain_SetScene(UtilSceneSetSelectAp_Update);
}

static void UtilSceneSetSelectAp_Update(void) {
    UtilSceneSetSelectAp_UpdateInput();
    UtilSceneSetSelectAp_UpdateAfterInput();
    UtilSceneSetSelectAp_HandleSelection();
}

static void UtilSceneSetSelectAp_UpdateInput(void) {
    unsigned i;

    for (i = 0; i < 7; i++) {
        if (UtilInput_IsTouchPressed(&sButtons[i])) {
            UtilButton_SelectIfNone(1);
            sSelection = i;
            UtilSceneSetSelectAp_ShowFocus();
            return;
        }
    }
    if (UtilInput_IsButtonPressed(PAD_BUTTON_A)) {
        UtilButton_SelectIfNone(1);
        return;
    }
    if (UtilInput_IsButtonPressed(PAD_BUTTON_B)) {
        UtilButton_SelectIfNone(0);
        return;
    }
    if (UtilInput_IsButtonRepeated(PAD_KEY_UP)) {
        UtilSceneSetSelectAp_MoveSelection(1);
        return;
    }
    if (UtilInput_IsButtonRepeated(PAD_KEY_DOWN)) {
        UtilSceneSetSelectAp_MoveSelection(3);
        return;
    }
    if (UtilInput_IsButtonRepeated(PAD_KEY_LEFT)) {
        UtilSceneSetSelectAp_MoveSelection(0);
        return;
    }
    if (UtilInput_IsButtonRepeated(PAD_KEY_RIGHT)) {
        UtilSceneSetSelectAp_MoveSelection(2);
        return;
    }
}

static void UtilSceneSetSelectAp_UpdateAfterInput(void) {}

static void UtilSceneSetSelectAp_HandleSelection(void) {
    int slot;

    switch (UtilButton_GetSelection()) {
        case 0:
            switch (UtilMain_GetMenu()) {
                case DWC_UTIL_FLAG0_TOP:
                    UtilSound_Play(7);
                    sMenu->action = 2;
                    break;
                case DWC_UTIL_FLAG0_SETTING:
                    UtilButton_Disable();
                    UtilMain_SetScene(UtilSceneEnd_Start);
                    return;
            }
            break;
        case 1:
            sMenu->action = 1;
            if (sSelection >= 4) {
                slot = sSelection - 4;
                if (UtilSetting_GetSlotState(slot) == 0xff) {
                    UtilSound_Play(9);
                    UtilButton_SetSelection(-1);
                    return;
                }
                UtilSound_Play(6);
                UtilWindow_Open(70, 0, TRUE, sDigitIndex[UtilMain_GetLanguage()], slot + 1);
                UtilSceneSetSelectAp_ShowPressedEraseButton();
                UtilButton_Disable();
                UtilMain_SetScene(UtilSceneSetSelectAp_WaitConfirmWindow);
                return;
            }
            if (sSelection <= 2) {
                UtilSetting_SelectSlot(sSelection);
            }
            UtilSound_Play(6);
            UtilSceneSetSelectAp_HighlightSelection();
            break;
        default:
            return;
    }
    UtilMain_SetScene(UtilSceneSetSelectAp_StartCloseDelay);
}

static void UtilSceneSetSelectAp_StartCloseDelay(void) {
    if (sMenu->action == 2) {
        UtilStep_Close();
    }
    UtilButton_Disable();
    UtilEffect_StartWait(8);
    UtilMain_SetScene(UtilSceneSetSelectAp_FadeOut);
}

static void UtilSceneSetSelectAp_FadeOut(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (sMenu->action == 1 && (sSelection == 3 || UtilSetting_GetCurrent()->profile.state != 0xff)) {
        UtilButton_Close();
    }
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ), 8);
    UtilMain_SetScene(UtilSceneSetSelectAp_WaitFadeOut);
}

static void UtilSceneSetSelectAp_WaitFadeOut(void) {
    unsigned i;

    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (UtilEffect_IsActive(0)) {
        return;
    }
    if (!UtilStep_IsNotClosing()) {
        return;
    }
    if (!UtilButton_IsNotClosing()) {
        return;
    }
    for (i = 0; i < 3; i++) {
        if (sMenu->slots[i] != NULL) {
            UtilCell_Delete(sMenu->slots[i]);
        }
    }
    for (i = 0; i < 3; i++) {
        if (sMenu->erase[i] != NULL) {
            UtilCell_Delete(sMenu->erase[i]);
        }
    }
    UtilFocus_Hide();
    UtilComment_Hide();
    UtilArchive_UnloadFile(sMenu->palette);
    UtilCommon_LoadGraphics("char/ybObjMain.ncl.l", GX_LoadOBJPltt);
    UtilGraphics_HidePlanes(1, GX_PLANEMASK_BG0);
    UtilGraphics_HidePlanes(0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ));
    if (sMenu->action == 2) {
        UtilMain_SetStepButtonModes(0, 0);
        UtilMain_SetScene(UtilSceneMenu_Start);
    } else {
        switch (sSelection) {
            case 0:
            case 1:
            case 2:
                UtilMain_SetStepButtonModes(2, 0);
                if (UtilSetting_GetCurrent()->profile.state == 0xff) {
                    UtilMain_SetScene(UtilSceneSetSelectWay_Start);
                } else {
                    UtilMain_SetSceneArgs(0, 0);
                    UtilSceneSetList_SetManual(FALSE);
                    UtilMain_SetScene(UtilSceneSetList_Start);
                }
                break;
            case 3:
                UtilMain_SetStepButtonModes(2, 1);
                UtilMain_SetScene(UtilSceneSetUsbReady_Start);
                break;
        }
    }
    UtilHeap_FreeAndClear(&sMenu);
}

static void UtilSceneSetSelectAp_ShowFocus(void) {
    if (sSelection < 4) {
        UtilFocus_ShowCorners(sFocus[sSelection].left, sFocus[sSelection].right, sFocus[sSelection].top,
                              sFocus[sSelection].bottom);
    } else {
        UtilFocus_ShowSides(0, sFocus[sSelection].left, sFocus[sSelection].right, sFocus[sSelection].top);
    }
}

static void UtilSceneSetSelectAp_MoveSelection(int direction) {
    BOOL moved = TRUE;

    switch (sSelection) {
        case 0:
            sMenu->column = 0;
            if (direction == 0) {
                sSelection = 2;
            } else if (direction == 2) {
                sSelection = 1;
            } else if (direction == 1) {
                sSelection = 3;
            } else {
                sSelection = 4;
            }
            break;
        case 1:
            sMenu->column = 1;
            if (direction == 0) {
                sSelection = 0;
            } else if (direction == 2) {
                sSelection = 2;
            } else if (direction == 1) {
                sSelection = 3;
            } else {
                sSelection = 5;
            }
            break;
        case 2:
            sMenu->column = 2;
            if (direction == 0) {
                sSelection = 1;
            } else if (direction == 2) {
                sSelection = 0;
            } else if (direction == 1) {
                sSelection = 3;
            } else {
                sSelection = 6;
            }
            break;
        case 3: {
            int column = sMenu->column;
            int erase = column + 4;

            if (direction == 1) {
                sSelection = erase;
            } else if (direction == 3) {
                sSelection = column;
            } else {
                moved = FALSE;
            }
            break;
        }
        case 4:
            sMenu->column = 0;
            if (direction == 0) {
                sSelection = 6;
            } else if (direction == 2) {
                sSelection = 5;
            } else if (direction == 1) {
                sSelection = 0;
            } else {
                sSelection = 3;
            }
            break;
        case 5:
            sMenu->column = 1;
            if (direction == 0) {
                sSelection = 4;
            } else if (direction == 2) {
                sSelection = 6;
            } else if (direction == 1) {
                sSelection = 1;
            } else {
                sSelection = 3;
            }
            break;
        case 6:
            sMenu->column = 2;
            if (direction == 0) {
                sSelection = 5;
            } else if (direction == 2) {
                sSelection = 4;
            } else if (direction == 1) {
                sSelection = 2;
            } else {
                sSelection = 3;
            }
            break;
    }
    if (!moved) {
        return;
    }
    UtilSound_Play(8);
    UtilSceneSetSelectAp_ShowFocus();
}

static void UtilSceneSetSelectAp_ShowPressedEraseButton(void) {
    int slot = sSelection - 4;

    UtilCellInfo_CopyAttributes(0, 50, UtilCell_GetOam(sMenu->erase[slot], 0));
    UtilCell_SetPosition(sMenu->erase[slot], -1, sPositions[slot + 3].x, sPositions[slot + 3].y);
    UtilCell_SetPriority(sMenu->erase[slot], -1, 3);
}

static void UtilSceneSetSelectAp_WaitConfirmWindow(void) {
    int slot = sSelection - 4;

    switch (UtilWindow_GetSelection()) {
        case 1:
            UtilSound_Play(14);
            UtilSetting_EraseSlot(slot);
            UtilCellInfo_CopyAttributes(0, 86, UtilCell_GetOam(sMenu->slots[slot], 0));
            UtilCell_SetPosition(sMenu->slots[slot], -1, sPositions[slot].x, sPositions[slot].y);
            UtilCell_SetPriority(sMenu->slots[slot], -1, 3);
            UtilCell_Delete(sMenu->erase[slot]);
            sMenu->erase[slot] = NULL;
            break;
        case 0:
            UtilSound_Play(7);
            UtilCellInfo_CopyAttributes(0, 17, UtilCell_GetOam(sMenu->erase[slot], 0));
            UtilCell_SetPosition(sMenu->erase[slot], -1, sPositions[slot + 3].x, sPositions[slot + 3].y);
            UtilCell_SetPriority(sMenu->erase[slot], -1, 3);
            break;
        default:
            return;
    }
    UtilWindow_Close();
    UtilMain_SetScene(UtilSceneSetSelectAp_WaitConfirmWindowClose);
}

static void UtilSceneSetSelectAp_WaitConfirmWindowClose(void) {
    if (UtilWindow_IsOpen()) {
        return;
    }
    UtilButton_Enable();
    UtilMain_SetScene(UtilSceneSetSelectAp_Update);
}

static void UtilSceneSetSelectAp_HighlightSelection(void) {
    u8 bgColors[] = {3, 4, 5, 7};
    u8 objColors[] = {10, 9, 11, 6};
    int state;

    if (sSelection > 3) {
        return;
    }
    UtilScreen_LoadPalette(sMenu->palette, bgColors[sSelection], bgColors[sSelection]);
    if (sSelection == 3) {
        return;
    }
    state = UtilSetting_GetSlotState(sSelection);
    if (state > 2) {
        state = 3;
    }
    UtilCell_SetMode(sMenu->slots[sSelection], -1, GX_OAM_MODE_NORMAL, objColors[state]);
}
