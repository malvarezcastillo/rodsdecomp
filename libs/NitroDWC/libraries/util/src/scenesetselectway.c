#include <util_private.h>

#include <util/dwc_utility.h>

typedef struct WayNavigation {
    s8 next[2][4][4];
    // The per-language index starts on the next word in the original tables.
    u8 padding[2];
    s8 digitIndex[7];
} WayNavigation;

static const WayNavigation sNavigation = {{{{-1, -2, -1, -2}, {3, 0, 3, 0}, {-1, -1, -1, -1}, {1, 0, 1, 0}},
                                           {{-1, -2, -1, -2}, {3, 0, 2, 0}, {1, 0, 3, 0}, {2, 0, 1, 0}}},
                                          {0},
                                          {3, -1, -1, -1, -1, -1, 6}};
static const UtilRect sFocus[][4] = {{{6, 30, 234, 78}, {6, 98, 112, 146}, {0, 0, 0, 0}, {128, 98, 234, 146}},
                                     {{6, 30, 234, 78}, {6, 98, 86, 146}, {102, 98, 182, 146}, {198, 98, 234, 146}}};
static const UtilRect sButtons[][4] = {
    {{8, 32, 248, 92}, {8, 100, 126, 160}, {0, 0, 0, 0}, {131, 100, 248, 160}},
    {{8, 32, 248, 92}, {8, 100, 100, 160}, {104, 100, 196, 160}, {200, 100, 248, 160}}};
static u8 sChosen;
static s8 sPrevious;
static s8 sSelection;
static void *sPalette;

static void UtilSceneSetSelectWay_LoadGraphics(void);
static void UtilSceneSetSelectWay_FadeIn(void);
static void UtilSceneSetSelectWay_WaitFadeIn(void);
static void UtilSceneSetSelectWay_WaitButtonOpen(void);
static void UtilSceneSetSelectWay_Update(void);
static void UtilSceneSetSelectWay_UpdateInput(void);
static void UtilSceneSetSelectWay_UpdateAfterInput(void);
static void UtilSceneSetSelectWay_HandleSelection(void);
static void UtilSceneSetSelectWay_StartCloseDelay(void);
static void UtilSceneSetSelectWay_FadeOut(void);
static void UtilSceneSetSelectWay_WaitFadeOut(void);
static void UtilSceneSetSelectWay_MoveSelection(int direction);
static void UtilSceneSetSelectWay_HighlightSelection(void);

void UtilSceneSetSelectWay_Start(void) {
    UtilSetting *current = UtilSetting_GetCurrent();

    sChosen = FALSE;
    if (sPrevious == 0) {
        sPrevious = 1;
    }
    if (UtilMain_GetLanguage() != DWC_LANGUAGE_JAPANESE) {
        if (sSelection == 2) {
            sSelection = 0;
        }
        if (sPrevious == 2) {
            sPrevious = 1;
        }
    }
    UtilSceneSetSelectWay_LoadGraphics();
    UtilHeadline_LoadSlotSetting();
    UtilComment_Show(50, sNavigation.digitIndex[UtilMain_GetLanguage()], current->slot + 1);
    UtilCommon_ShowStep(1);
    UtilFocus_ShowCorners(sFocus[UtilMain_IsFlagSet(DWC_UTIL_FLAG1_RAKU)][sSelection].left,
                          sFocus[UtilMain_IsFlagSet(DWC_UTIL_FLAG1_RAKU)][sSelection].right,
                          sFocus[UtilMain_IsFlagSet(DWC_UTIL_FLAG1_RAKU)][sSelection].top,
                          sFocus[UtilMain_IsFlagSet(DWC_UTIL_FLAG1_RAKU)][sSelection].bottom);
    UtilMain_SetScene(UtilSceneSetSelectWay_FadeIn);
}

static void UtilSceneSetSelectWay_LoadGraphics(void) {
    char selected[] = "char/ybBgStep21.ncl.l";

    UtilCommon_LoadGraphics("char/jbBgStep2.ncg.l", GX_LoadBG2Char);
    UtilCommon_LoadGraphics("char/ybBgStep2.ncl.l", GX_LoadBGPltt);
    UtilCommon_LoadGraphics("char/jb3Way.nsc.l", GX_LoadBG2Scr);
    sPalette = UtilArchive_LoadFile(UtilCommon_GetLocalizedPath(selected), NULL, 4);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void UtilSceneSetSelectWay_FadeIn(void) {
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 1, GX_PLANEMASK_BG0, 8);
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ), 8);
    UtilGraphics_ShowPlanes(1, GX_PLANEMASK_BG0);
    UtilGraphics_ShowPlanes(0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ));
    UtilMain_SetScene(UtilSceneSetSelectWay_WaitFadeIn);
}

static void UtilSceneSetSelectWay_WaitFadeIn(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (UtilEffect_IsActive(0)) {
        return;
    }
    UtilCommon_OpenButton(0);
    UtilMain_SetScene(UtilSceneSetSelectWay_WaitButtonOpen);
}

static void UtilSceneSetSelectWay_WaitButtonOpen(void) {
    if (UtilButton_GetSelection() == -2) {
        return;
    }
    UtilButton_Enable();
    UtilMain_SetScene(UtilSceneSetSelectWay_Update);
}

static void UtilSceneSetSelectWay_Update(void) {
    UtilSceneSetSelectWay_UpdateInput();
    UtilSceneSetSelectWay_UpdateAfterInput();
    UtilSceneSetSelectWay_HandleSelection();
}

static void UtilSceneSetSelectWay_UpdateInput(void) {
    unsigned i;

    for (i = 0; i < 4; i++) {
        if (UtilInput_IsTouchPressed(&sButtons[UtilMain_IsFlagSet(DWC_UTIL_FLAG1_RAKU)][i])) {
            UtilButton_SelectIfNone(1);
            sSelection = i;
            UtilFocus_ShowCorners(sFocus[UtilMain_IsFlagSet(DWC_UTIL_FLAG1_RAKU)][sSelection].left,
                                  sFocus[UtilMain_IsFlagSet(DWC_UTIL_FLAG1_RAKU)][sSelection].right,
                                  sFocus[UtilMain_IsFlagSet(DWC_UTIL_FLAG1_RAKU)][sSelection].top,
                                  sFocus[UtilMain_IsFlagSet(DWC_UTIL_FLAG1_RAKU)][sSelection].bottom);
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
        UtilSceneSetSelectWay_MoveSelection(1);
        return;
    }
    if (UtilInput_IsButtonRepeated(PAD_KEY_DOWN)) {
        UtilSceneSetSelectWay_MoveSelection(3);
        return;
    }
    if (UtilInput_IsButtonRepeated(PAD_KEY_LEFT)) {
        UtilSceneSetSelectWay_MoveSelection(0);
        return;
    }
    if (UtilInput_IsButtonRepeated(PAD_KEY_RIGHT)) {
        UtilSceneSetSelectWay_MoveSelection(2);
        return;
    }
}

static void UtilSceneSetSelectWay_UpdateAfterInput(void) {}

static void UtilSceneSetSelectWay_HandleSelection(void) {
    switch (UtilButton_GetSelection()) {
        case 0:
            UtilSound_Play(7);
            break;
        case 1:
            UtilSound_Play(6);
            UtilSceneSetSelectWay_HighlightSelection();
            sChosen = TRUE;
            break;
        default:
            return;
    }
    UtilMain_SetScene(UtilSceneSetSelectWay_StartCloseDelay);
}

static void UtilSceneSetSelectWay_StartCloseDelay(void) {
    UtilButton_Disable();
    UtilEffect_StartWait(8);
    UtilMain_SetScene(UtilSceneSetSelectWay_FadeOut);
}

static void UtilSceneSetSelectWay_FadeOut(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (sChosen) {
        UtilButton_Close();
    }
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ), 8);
    UtilMain_SetScene(UtilSceneSetSelectWay_WaitFadeOut);
}

static void UtilSceneSetSelectWay_WaitFadeOut(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (UtilEffect_IsActive(0)) {
        return;
    }
    if (!UtilButton_IsNotClosing()) {
        return;
    }
    UtilFocus_Hide();
    UtilComment_Hide();
    UtilArchive_UnloadFile(sPalette);
    UtilGraphics_HidePlanes(1, GX_PLANEMASK_BG0);
    UtilGraphics_HidePlanes(0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ));
    if (!sChosen) {
        UtilMain_SetStepButtonModes(2, 0);
        UtilMain_SetScene(UtilSceneSetSelectAp_Start);
        return;
    }
    switch (sSelection) {
        case 0:
            UtilMain_SetStepButtonModes(2, 1);
            UtilMain_SetScene(UtilSceneSetSearch_Start);
            break;
        case 1:
            UtilMain_SetStepButtonModes(2, 1);
            UtilMain_SetScene(UtilSceneSetAossButton_Start);
            break;
        case 2:
            UtilMain_SetStepButtonModes(2, 1);
            UtilMain_SetScene(UtilSceneSetRakuReady_Start);
            break;
        case 3:
            UtilMain_SetStepButtonModes(2, 0);
            UtilMain_SetSceneArgs(0, 0);
            UtilSceneSetList_SetManual(TRUE);
            UtilMain_SetScene(UtilSceneSetList_Start);
            break;
    }
}

static void UtilSceneSetSelectWay_MoveSelection(int direction) {
    int current = sSelection;
    int next = sNavigation.next[UtilMain_IsFlagSet(DWC_UTIL_FLAG1_RAKU)][current][direction];

    if (next == -1) {
        return;
    }
    if (next == 0) {
        sPrevious = current;
    }
    if (next == -2) {
        sSelection = sPrevious;
    } else {
        sSelection = next;
    }
    UtilSound_Play(8);
    UtilFocus_ShowCorners(sFocus[UtilMain_IsFlagSet(DWC_UTIL_FLAG1_RAKU)][sSelection].left,
                          sFocus[UtilMain_IsFlagSet(DWC_UTIL_FLAG1_RAKU)][sSelection].right,
                          sFocus[UtilMain_IsFlagSet(DWC_UTIL_FLAG1_RAKU)][sSelection].top,
                          sFocus[UtilMain_IsFlagSet(DWC_UTIL_FLAG1_RAKU)][sSelection].bottom);
}

static void UtilSceneSetSelectWay_HighlightSelection(void) {
    u8 colors[] = {1, 2, 3, 4};

    UtilScreen_LoadPalette(sPalette, colors[sSelection], colors[sSelection]);
}
