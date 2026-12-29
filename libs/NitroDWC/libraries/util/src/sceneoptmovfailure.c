#include <util_private.h>

static u8 sRetry;
static u8 sShowComment;

static void UtilSceneOptMovFailure_LoadGraphics(void);
static void UtilSceneOptMovFailure_FadeIn(void);
static void UtilSceneOptMovFailure_WaitFadeIn(void);
static void UtilSceneOptMovFailure_WaitButtonOpen(void);
static void UtilSceneOptMovFailure_Update(void);
static void UtilSceneOptMovFailure_UpdateInput(void);
static void UtilSceneOptMovFailure_UpdateAfterInput(void);
static void UtilSceneOptMovFailure_HandleSelection(void);
static void UtilSceneOptMovFailure_StartCloseDelay(void);
static void UtilSceneOptMovFailure_FadeOut(void);
static void UtilSceneOptMovFailure_WaitFadeOut(void);

void UtilSceneOptMovFailure_Start(void) {
    UtilSceneOptMovFailure_LoadGraphics();
    UtilCommon_DrawMessage(32);
    sShowComment = UtilComment_Show(60, -1, 0);
    UtilMain_SetScene(UtilSceneOptMovFailure_FadeIn);
}

static void UtilSceneOptMovFailure_LoadGraphics(void) {
    UtilCommon_LoadGraphics("char/yb5Multi.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void UtilSceneOptMovFailure_FadeIn(void) {
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilGraphics_ShowPlanes(0, UTIL_SCENE_PLANES);
    if (sShowComment) {
        UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 1, GX_PLANEMASK_BG0, 8);
        UtilGraphics_ShowPlanes(1, GX_PLANEMASK_BG0);
    }
    UtilMain_SetScene(UtilSceneOptMovFailure_WaitFadeIn);
}

static void UtilSceneOptMovFailure_WaitFadeIn(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (UtilEffect_IsActive(0)) {
        return;
    }
    UtilCommon_OpenButton(3);
    UtilMain_SetScene(UtilSceneOptMovFailure_WaitButtonOpen);
}

static void UtilSceneOptMovFailure_WaitButtonOpen(void) {
    if (UtilButton_GetSelection() == -2) {
        return;
    }
    if (!UtilMove_IsStopped()) {
        return;
    }
    UtilButton_Enable();
    UtilMain_SetScene(UtilSceneOptMovFailure_Update);
}

static void UtilSceneOptMovFailure_Update(void) {
    UtilSceneOptMovFailure_UpdateInput();
    UtilSceneOptMovFailure_UpdateAfterInput();
    UtilSceneOptMovFailure_HandleSelection();
}

static void UtilSceneOptMovFailure_UpdateInput(void) {
    if (UtilInput_IsButtonPressed(PAD_BUTTON_A)) {
        UtilButton_SelectIfNone(1);
    }
    if (UtilInput_IsButtonPressed(PAD_BUTTON_B)) {
        UtilButton_SelectIfNone(0);
    }
}

static void UtilSceneOptMovFailure_UpdateAfterInput(void) {}

static void UtilSceneOptMovFailure_HandleSelection(void) {
    switch (UtilButton_GetSelection()) {
        case 1:
            sRetry = TRUE;
            UtilSound_Play(6);
            break;
        case 0:
            sRetry = FALSE;
            UtilSound_Play(7);
            break;
        default:
            return;
    }
    UtilMain_SetScene(UtilSceneOptMovFailure_StartCloseDelay);
}

static void UtilSceneOptMovFailure_StartCloseDelay(void) {
    UtilButton_Disable();
    UtilEffect_StartWait(8);
    UtilMain_SetScene(UtilSceneOptMovFailure_FadeOut);
}

static void UtilSceneOptMovFailure_FadeOut(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    UtilButton_Close();
    if (!sRetry) {
        UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    }
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilMain_SetScene(UtilSceneOptMovFailure_WaitFadeOut);
}

static void UtilSceneOptMovFailure_WaitFadeOut(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (UtilEffect_IsActive(0)) {
        return;
    }
    if (!UtilButton_IsNotClosing()) {
        return;
    }
    UtilFont_DeleteBgCanvasOfScreen(0);
    if (!sRetry) {
        UtilComment_Hide();
        UtilGraphics_HidePlanes(1, GX_PLANEMASK_BG0);
    }
    UtilGraphics_HidePlanes(0, UTIL_SCENE_PLANES);
    if (!sRetry) {
        UtilMain_SetStepButtonModes(0, 1);
        UtilMain_SetScene(UtilSceneOptMenu_Start);
    } else {
        UtilMain_SetStepButtonModes(0, 1);
        UtilMain_SetScene(UtilSceneOptMovWait_Start);
    }
}
