#include <util_private.h>

static u8 sConfirm;

static void UtilSceneSetUsbReady_LoadGraphics(void);
static void UtilSceneSetUsbReady_FadeIn(void);
static void UtilSceneSetUsbReady_WaitFadeIn(void);
static void UtilSceneSetUsbReady_WaitButtonOpen(void);
static void UtilSceneSetUsbReady_Update(void);
static void UtilSceneSetUsbReady_UpdateInput(void);
static void UtilSceneSetUsbReady_UpdateAfterInput(void);
static void UtilSceneSetUsbReady_HandleSelection(void);
static void UtilSceneSetUsbReady_StartCloseDelay(void);
static void UtilSceneSetUsbReady_FadeOut(void);
static void UtilSceneSetUsbReady_WaitFadeOut(void);

void UtilSceneSetUsbReady_Start(void) {
    sConfirm = FALSE;
    UtilSceneSetUsbReady_LoadGraphics();
    UtilHeadline_Load(8);
    UtilComment_Show(56, -1, 0);
    UtilCommon_ShowStep(1);
    UtilCommon_DrawMessage(39);
    UtilMain_SetScene(UtilSceneSetUsbReady_FadeIn);
}

static void UtilSceneSetUsbReady_LoadGraphics(void) {
    UtilCommon_LoadGraphics("char/jbBgStep2.ncg.l", GX_LoadBG2Char);
    UtilCommon_LoadGraphics("char/ybBgStep2.ncl.l", GX_LoadBGPltt);
    UtilCommon_LoadGraphics("char/xb3Multi.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void UtilSceneSetUsbReady_FadeIn(void) {
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 1, GX_PLANEMASK_BG0, 8);
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilGraphics_ShowPlanes(1, GX_PLANEMASK_BG0);
    UtilGraphics_ShowPlanes(0, UTIL_SCENE_PLANES);
    UtilMain_SetScene(UtilSceneSetUsbReady_WaitFadeIn);
}

static void UtilSceneSetUsbReady_WaitFadeIn(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (UtilEffect_IsActive(0)) {
        return;
    }
    UtilCommon_OpenButton(6);
    UtilMain_SetScene(UtilSceneSetUsbReady_WaitButtonOpen);
}

static void UtilSceneSetUsbReady_WaitButtonOpen(void) {
    if (UtilButton_GetSelection() == -2) {
        return;
    }
    UtilButton_Enable();
    UtilMain_SetScene(UtilSceneSetUsbReady_Update);
}

static void UtilSceneSetUsbReady_Update(void) {
    UtilSceneSetUsbReady_UpdateInput();
    UtilSceneSetUsbReady_UpdateAfterInput();
    UtilSceneSetUsbReady_HandleSelection();
}

static void UtilSceneSetUsbReady_UpdateInput(void) {
    if (UtilInput_IsButtonPressed(PAD_BUTTON_A)) {
        UtilButton_SelectIfNone(1);
    }
    if (UtilInput_IsButtonPressed(PAD_BUTTON_B)) {
        UtilButton_SelectIfNone(0);
    }
}

static void UtilSceneSetUsbReady_UpdateAfterInput(void) {}

static void UtilSceneSetUsbReady_HandleSelection(void) {
    switch (UtilButton_GetSelection()) {
        case 0:
            UtilSound_Play(7);
            break;
        case 1:
            UtilSound_Play(6);
            sConfirm = TRUE;
            break;
        default:
            return;
    }
    UtilMain_SetScene(UtilSceneSetUsbReady_StartCloseDelay);
}

static void UtilSceneSetUsbReady_StartCloseDelay(void) {
    UtilButton_Disable();
    UtilEffect_StartWait(8);
    UtilMain_SetScene(UtilSceneSetUsbReady_FadeOut);
}

static void UtilSceneSetUsbReady_FadeOut(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    UtilButton_Close();
    if (!sConfirm) {
        UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    }
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilMain_SetScene(UtilSceneSetUsbReady_WaitFadeOut);
}

static void UtilSceneSetUsbReady_WaitFadeOut(void) {
    if (UtilEffect_IsActive(0)) {
        return;
    }
    if (!sConfirm && UtilEffect_IsActive(1)) {
        return;
    }
    if (!UtilButton_IsNotClosing()) {
        return;
    }
    UtilFont_DeleteBgCanvasOfScreen(0);
    if (!sConfirm) {
        UtilComment_Hide();
        UtilGraphics_HidePlanes(1, GX_PLANEMASK_BG0);
    }
    UtilGraphics_HidePlanes(0, UTIL_SCENE_PLANES);
    if (!sConfirm) {
        UtilMain_SetStepButtonModes(2, 1);
        UtilMain_SetScene(UtilSceneSetSelectAp_Start);
    } else {
        UtilMain_SetStepButtonModes(2, 1);
        UtilMain_SetScene(UtilSceneSetUsbRegistration_Start);
    }
}
