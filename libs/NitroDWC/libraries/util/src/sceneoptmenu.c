#include <util_private.h>

static const u8 sColors[] = {1, 2, 3};
static const UtilPoint sIconPos = {224, 132};
static u8 sChosen;
static u8 sSelection;
static const UtilRect sFocus[] = {{6, 34, 234, 54}, {6, 78, 234, 98}, {6, 122, 234, 142}};
static const UtilRect sButtons[] = {{8, 36, 248, 68}, {8, 80, 248, 112}, {8, 124, 248, 156}};
static void *sPalette;
static GXOamAttr *sIcon;

static void UtilSceneOptMenu_LoadGraphics(void);
static void UtilSceneOptMenu_FadeIn(void);
static void UtilSceneOptMenu_WaitFadeIn(void);
static void UtilSceneOptMenu_WaitButtonOpen(void);
static void UtilSceneOptMenu_Update(void);
static void UtilSceneOptMenu_UpdateInput(void);
static void UtilSceneOptMenu_UpdateAfterInput(void);
static void UtilSceneOptMenu_HandleSelection(void);
static void UtilSceneOptMenu_StartCloseDelay(void);
static void UtilSceneOptMenu_FadeOut(void);
static void UtilSceneOptMenu_WaitFadeOut(void);
static void UtilSceneOptMenu_MoveSelection(int direction);
static void UtilSceneOptMenu_HighlightSelection(void);

void UtilSceneOptMenu_Start(void) {
    sChosen = FALSE;
    UtilSceneOptMenu_LoadGraphics();
    UtilHeadline_Load(16);
    UtilStep_LoadMap(3);
    UtilComment_Show(57, -1, 0);
    sIcon = UtilCellInfo_CreateObj(0, 91);
    G2_SetOBJPosition(sIcon, sIconPos.x, sIconPos.y);
    G2_SetOBJPriority(sIcon, 3);
    UtilFocus_ShowCorners(sFocus[sSelection].left, sFocus[sSelection].right, sFocus[sSelection].top,
                          sFocus[sSelection].bottom);
    UtilMain_SetScene(UtilSceneOptMenu_FadeIn);
}

static void UtilSceneOptMenu_LoadGraphics(void) {
    char normal[] = "char/ybBgOption.ncl.l";
    char selected[] = "char/ybBgOption1.ncl.l";
    DWCWiFiInfo info;
    u8 *src, *dest;
    int i;
    u8 *palette;

    UtilCommon_LoadGraphics("char/jbBgOption.ncg.l", GX_LoadBG2Char);
    UtilCommon_LoadGraphics("char/jb5OptMenu.nsc.l", GX_LoadBG2Scr);
    sPalette = UtilArchive_LoadFile(UtilCommon_GetLocalizedPath(selected), NULL, 4);
    palette = UtilArchive_LoadFile(UtilCommon_GetLocalizedPath(normal), NULL, 4);
    DWCi_BM_GetWiFiInfo(&info);
    if (!info.attestedUserId) {
        src = palette + 6 * 32;
        dest = palette + 2 * 32;
        for (i = 0; i < 2; i++) {
            MI_CpuCopy8(src, dest, 32);
            src += 32;
            dest += 32;
        }
    }
    DC_FlushRange(palette, HW_BG_PLTT_SIZE);
    GX_LoadBGPltt(palette, 0, HW_BG_PLTT_SIZE);
    UtilArchive_UnloadFile(palette);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void UtilSceneOptMenu_FadeIn(void) {
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 1, GX_PLANEMASK_BG0, 8);
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ), 8);
    UtilGraphics_ShowPlanes(1, GX_PLANEMASK_BG0);
    UtilGraphics_ShowPlanes(0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ));
    UtilMain_SetScene(UtilSceneOptMenu_WaitFadeIn);
}

static void UtilSceneOptMenu_WaitFadeIn(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (UtilEffect_IsActive(0)) {
        return;
    }
    UtilCommon_OpenButton(0);
    UtilMain_SetScene(UtilSceneOptMenu_WaitButtonOpen);
}

static void UtilSceneOptMenu_WaitButtonOpen(void) {
    if (UtilButton_GetSelection() == -2) {
        return;
    }
    UtilButton_Enable();
    UtilMain_SetScene(UtilSceneOptMenu_Update);
}

static void UtilSceneOptMenu_Update(void) {
    UtilSceneOptMenu_UpdateInput();
    UtilSceneOptMenu_UpdateAfterInput();
    UtilSceneOptMenu_HandleSelection();
}

static void UtilSceneOptMenu_UpdateInput(void) {
    unsigned i;

    for (i = 0; i < sizeof(sButtons) / sizeof(sButtons[0]); i++) {
        if (UtilInput_IsTouchPressed(&sButtons[i])) {
            UtilButton_SelectIfNone(1);
            sSelection = i;
            UtilFocus_ShowCorners(sFocus[sSelection].left, sFocus[sSelection].right, sFocus[sSelection].top,
                                  sFocus[sSelection].bottom);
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
        UtilSceneOptMenu_MoveSelection(1);
        return;
    }
    if (UtilInput_IsButtonRepeated(PAD_KEY_DOWN)) {
        UtilSceneOptMenu_MoveSelection(3);
        return;
    }
}

static void UtilSceneOptMenu_UpdateAfterInput(void) {}

static void UtilSceneOptMenu_HandleSelection(void) {
    DWCWiFiInfo info;

    switch (UtilButton_GetSelection()) {
        case 0:
            UtilSound_Play(7);
            break;
        case 1:
            DWCi_BM_GetWiFiInfo(&info);
            if (sSelection != 0 && !info.attestedUserId) {
                UtilSound_Play(9);
                UtilButton_SetSelection(-1);
                return;
            }
            UtilSound_Play(6);
            UtilSceneOptMenu_HighlightSelection();
            sChosen = TRUE;
            break;
        default:
            return;
    }
    UtilMain_SetScene(UtilSceneOptMenu_StartCloseDelay);
}

static void UtilSceneOptMenu_StartCloseDelay(void) {
    UtilButton_Disable();
    UtilEffect_StartWait(8);
    UtilMain_SetScene(UtilSceneOptMenu_FadeOut);
}

static void UtilSceneOptMenu_FadeOut(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (sChosen) {
        UtilButton_Close();
    }
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ), 8);
    UtilMain_SetScene(UtilSceneOptMenu_WaitFadeOut);
}

static void UtilSceneOptMenu_WaitFadeOut(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (UtilEffect_IsActive(0)) {
        return;
    }
    if (!UtilButton_IsNotClosing()) {
        return;
    }
    UtilObj_FreeOam(sIcon);
    UtilFocus_Hide();
    UtilComment_Hide();
    UtilArchive_UnloadFile(sPalette);
    UtilGraphics_HidePlanes(1, GX_PLANEMASK_BG0);
    UtilGraphics_HidePlanes(0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ));
    if (!sChosen) {
        UtilMain_SetStepButtonModes(0, 0);
        UtilMain_SetScene(UtilSceneMenu_Start);
        return;
    }
    switch (sSelection) {
        case 0:
            UtilMain_SetStepButtonModes(0, 1);
            UtilMain_SetScene(UtilSceneOptInfo_Start);
            break;
        case 1:
            UtilMain_SetStepButtonModes(0, 1);
            UtilMain_SetScene(UtilSceneOptErase_Start);
            break;
        case 2:
            UtilMain_SetStepButtonModes(0, 1);
            UtilMain_SetScene(UtilSceneOptMovConfirm_Start);
            break;
    }
}

static void UtilSceneOptMenu_MoveSelection(int direction) {
    if (direction == 1) {
        sSelection = FX_ModS32(sSelection + 2, 3);
    } else {
        sSelection = FX_ModS32(sSelection + 1, 3);
    }
    UtilSound_Play(8);
    UtilFocus_ShowCorners(sFocus[sSelection].left, sFocus[sSelection].right, sFocus[sSelection].top,
                          sFocus[sSelection].bottom);
}

static void UtilSceneOptMenu_HighlightSelection(void) {
    UtilScreen_LoadPalette(sPalette, sColors[sSelection], sColors[sSelection]);
}
