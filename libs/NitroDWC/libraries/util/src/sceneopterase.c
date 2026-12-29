#include <util_private.h>

static u8 sErase;

static void UtilSceneOptErase_LoadGraphics(void);
static void UtilSceneOptErase_FadeIn(void);
static void UtilSceneOptErase_WaitFadeIn(void);
static void UtilSceneOptErase_WaitButtonOpen(void);
static void UtilSceneOptErase_Update(void);
static void UtilSceneOptErase_UpdateInput(void);
static void UtilSceneOptErase_UpdateAfterInput(void);
static void UtilSceneOptErase_HandleSelection(void);
static void UtilSceneOptErase_StartCloseDelay(void);
static void UtilSceneOptErase_FadeOut(void);
static void UtilSceneOptErase_WaitFadeOut(void);
static void UtilSceneOptErase_WaitConfirmWindow(void);
static void UtilSceneOptErase_WaitConfirmWindowClose(void);

void UtilSceneOptErase_Start(void) {
    sErase = FALSE;
    UtilSceneOptErase_LoadGraphics();
    UtilHeadline_Load(18);
    UtilComment_Show(59, -1, 0);
    UtilCommon_DrawMessage(23);
    UtilMain_SetScene(UtilSceneOptErase_FadeIn);
}

static void UtilSceneOptErase_LoadGraphics(void) {
    UtilCommon_LoadGraphics("char/yb5Multi.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void UtilSceneOptErase_FadeIn(void) {
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 1, GX_PLANEMASK_BG0, 8);
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilGraphics_ShowPlanes(1, GX_PLANEMASK_BG0);
    UtilGraphics_ShowPlanes(0, UTIL_SCENE_PLANES);
    UtilMain_SetScene(UtilSceneOptErase_WaitFadeIn);
}

static void UtilSceneOptErase_WaitFadeIn(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (UtilEffect_IsActive(0)) {
        return;
    }
    UtilCommon_OpenButton(3);
    UtilMain_SetScene(UtilSceneOptErase_WaitButtonOpen);
}

static void UtilSceneOptErase_WaitButtonOpen(void) {
    if (UtilButton_GetSelection() == -2) {
        return;
    }
    UtilButton_Enable();
    UtilMain_SetScene(UtilSceneOptErase_Update);
}

static void UtilSceneOptErase_Update(void) {
    UtilSceneOptErase_UpdateInput();
    UtilSceneOptErase_UpdateAfterInput();
    UtilSceneOptErase_HandleSelection();
}

static void UtilSceneOptErase_UpdateInput(void) {
    if (UtilInput_IsButtonPressed(PAD_BUTTON_A)) {
        UtilButton_SelectIfNone(1);
    }
    if (UtilInput_IsButtonPressed(PAD_BUTTON_B)) {
        UtilButton_SelectIfNone(0);
    }
}

static void UtilSceneOptErase_UpdateAfterInput(void) {}

static void UtilSceneOptErase_HandleSelection(void) {
    switch (UtilButton_GetSelection()) {
        case 0:
            UtilSound_Play(7);
            UtilMain_SetScene(UtilSceneOptErase_StartCloseDelay);
            break;
        case 1:
            UtilSound_Play(6);
            UtilWindow_Open(24, 0, TRUE, -1, 0);
            UtilButton_Disable();
            UtilMain_SetScene(UtilSceneOptErase_WaitConfirmWindow);
            break;
    }
}

static void UtilSceneOptErase_StartCloseDelay(void) {
    UtilButton_Disable();
    UtilEffect_StartWait(8);
    UtilMain_SetScene(UtilSceneOptErase_FadeOut);
}

static void UtilSceneOptErase_FadeOut(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    UtilButton_Close();
    if (!sErase) {
        UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    }
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilMain_SetScene(UtilSceneOptErase_WaitFadeOut);
}

static void UtilSceneOptErase_WaitFadeOut(void) {
    if (UtilEffect_IsActive(0)) {
        return;
    }
    if (!sErase && UtilEffect_IsActive(1)) {
        return;
    }
    if (!UtilButton_IsNotClosing()) {
        return;
    }
    UtilFont_DeleteBgCanvasOfScreen(0);
    if (!sErase) {
        UtilComment_Hide();
        UtilGraphics_HidePlanes(1, GX_PLANEMASK_BG0);
    }
    UtilGraphics_HidePlanes(0, UTIL_SCENE_PLANES);
    if (!sErase) {
        UtilMain_SetStepButtonModes(0, 1);
        UtilMain_SetScene(UtilSceneOptMenu_Start);
    } else {
        UtilMain_SetStepButtonModes(0, 1);
        UtilMain_SetScene(UtilSceneOptErase1_Start);
    }
}

static void UtilSceneOptErase_WaitConfirmWindow(void) {
    switch (UtilWindow_GetSelection()) {
        case 1:
            UtilSound_Play(14);
            sErase = TRUE;
            break;
        case 0:
            UtilSound_Play(7);
            break;
        default:
            return;
    }
    UtilWindow_Close();
    UtilMain_SetScene(UtilSceneOptErase_WaitConfirmWindowClose);
}

static void UtilSceneOptErase_WaitConfirmWindowClose(void) {
    if (UtilWindow_IsOpen()) {
        return;
    }
    UtilMain_SetScene(UtilSceneOptErase_StartCloseDelay);
}
