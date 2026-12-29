#include <util_private.h>

static const UtilRect sButtons[] = {{8, 32, 172, 160}, {180, 32, 248, 160}};
static const UtilRect sFocus[] = {{6, 30, 158, 146}, {178, 30, 234, 146}};
static u8 sSelection;
static void *sPalette;

static void UtilSceneMenu_LoadGraphics(void);
static void UtilSceneMenu_FadeIn(void);
static void UtilSceneMenu_WaitFadeIn(void);
static void UtilSceneMenu_WaitButtonOpen(void);
static void UtilSceneMenu_Update(void);
static void UtilSceneMenu_UpdateInput(void);
static void UtilSceneMenu_UpdateAfterInput(void);
static void UtilSceneMenu_HandleSelection(void);
static void UtilSceneMenu_StartCloseDelay(void);
static void UtilSceneMenu_FadeOut(void);
static void UtilSceneMenu_WaitFadeOut(void);
static void UtilSceneMenu_MoveSelection(int direction);
static void UtilSceneMenu_HighlightSelection(void);

void UtilSceneMenu_Start(void) {
    UtilSceneMenu_LoadGraphics();
    UtilHeadline_Load(0);
    UtilComment_Show(46, -1, 0);
    UtilStep_LoadMap(4);
    UtilFocus_ShowCorners(sFocus[sSelection].left, sFocus[sSelection].right, sFocus[sSelection].top,
                          sFocus[sSelection].bottom);
    UtilMain_SetScene(UtilSceneMenu_FadeIn);
}

static void UtilSceneMenu_LoadGraphics(void) {
    char selected[] = "char/ybBgStep11.ncl.l";

    UtilCommon_LoadGraphics("char/jbBgStep1.ncg.l", GX_LoadBG2Char);
    UtilCommon_LoadGraphics("char/jbBgStep1.ncl.l", GX_LoadBGPltt);
    UtilCommon_LoadGraphics("char/jb2Menu.nsc.l", GX_LoadBG2Scr);
    sPalette = UtilArchive_LoadFile(UtilCommon_GetLocalizedPath(selected), NULL, 4);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void UtilSceneMenu_FadeIn(void) {
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 1, GX_PLANEMASK_BG0, 8);
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ), 8);
    UtilGraphics_ShowPlanes(1, GX_PLANEMASK_BG0);
    UtilGraphics_ShowPlanes(0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ));
    UtilMain_SetScene(UtilSceneMenu_WaitFadeIn);
}

static void UtilSceneMenu_WaitFadeIn(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (UtilEffect_IsActive(0)) {
        return;
    }
    UtilCommon_OpenButton(0);
    UtilMain_SetScene(UtilSceneMenu_WaitButtonOpen);
}

static void UtilSceneMenu_WaitButtonOpen(void) {
    if (UtilButton_GetSelection() == -2) {
        return;
    }
    UtilButton_Enable();
    UtilMain_SetScene(UtilSceneMenu_Update);
}

static void UtilSceneMenu_Update(void) {
    UtilSceneMenu_UpdateInput();
    UtilSceneMenu_UpdateAfterInput();
    UtilSceneMenu_HandleSelection();
}

static void UtilSceneMenu_UpdateInput(void) {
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
        UtilSceneMenu_MoveSelection(1);
        return;
    }
    if (UtilInput_IsButtonRepeated(PAD_KEY_DOWN)) {
        UtilSceneMenu_MoveSelection(3);
        return;
    }
    if (UtilInput_IsButtonRepeated(PAD_KEY_LEFT)) {
        UtilSceneMenu_MoveSelection(0);
        return;
    }
    if (UtilInput_IsButtonRepeated(PAD_KEY_RIGHT)) {
        UtilSceneMenu_MoveSelection(2);
    }
}

static void UtilSceneMenu_UpdateAfterInput(void) {}

static void UtilSceneMenu_HandleSelection(void) {
    switch (UtilButton_GetSelection()) {
        case 0:
            UtilSound_Play(7);
            UtilMain_SetScene(UtilSceneEnd_Start);
            break;
        case 1:
            UtilSound_Play(6);
            UtilSceneMenu_HighlightSelection();
            UtilMain_SetScene(UtilSceneMenu_StartCloseDelay);
            break;
    }
}

static void UtilSceneMenu_StartCloseDelay(void) {
    UtilButton_Disable();
    UtilEffect_StartWait(8);
    UtilMain_SetScene(UtilSceneMenu_FadeOut);
}

static void UtilSceneMenu_FadeOut(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 0, (GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ), 8);
    UtilMain_SetScene(UtilSceneMenu_WaitFadeOut);
}

static void UtilSceneMenu_WaitFadeOut(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (UtilEffect_IsActive(0)) {
        return;
    }
    UtilFocus_Hide();
    UtilComment_Hide();
    UtilArchive_UnloadFile(sPalette);
    UtilGraphics_HidePlanes(1, GX_PLANEMASK_BG0);
    UtilGraphics_HidePlanes(0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ));
    switch (sSelection) {
        case 0:
            UtilMain_SetStepButtonModes(1, 0);
            UtilMain_SetScene(UtilSceneSetSelectAp_Start);
            break;
        case 1:
            UtilMain_SetStepButtonModes(0, 0);
            UtilMain_SetScene(UtilSceneOptMenu_Start);
            break;
    }
}

static void UtilSceneMenu_MoveSelection(int direction) {
    if (direction == 1 || direction == 3) {
        return;
    }
    sSelection ^= 1;
    UtilSound_Play(8);
    UtilFocus_ShowCorners(sFocus[sSelection].left, sFocus[sSelection].right, sFocus[sSelection].top,
                          sFocus[sSelection].bottom);
}

static void UtilSceneMenu_HighlightSelection(void) {
    u8 colors[] = {1, 2};

    UtilScreen_LoadPalette(sPalette, colors[sSelection], colors[sSelection]);
}
