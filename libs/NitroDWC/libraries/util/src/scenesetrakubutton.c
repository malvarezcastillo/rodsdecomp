#include <util_private.h>

static u8 sFirstPress;

static BOOL UtilSceneSetRakuButton_IsFolded(void);
static void UtilSceneSetRakuButton_LoadGraphics(void);
static void UtilSceneSetRakuButton_FadeIn(void);
static void UtilSceneSetRakuButton_WaitFadeIn(void);
static void UtilSceneSetRakuButton_WaitButtonOpen(void);
static void UtilSceneSetRakuButton_Update(void);
static void UtilSceneSetRakuButton_UpdateInput(void);
static void UtilSceneSetRakuButton_UpdateAfterInput(void);
static void UtilSceneSetRakuButton_HandleSelection(void);
static void UtilSceneSetRakuButton_StartCloseDelay(void);
static void UtilSceneSetRakuButton_FadeOut(void);
static void UtilSceneSetRakuButton_WaitFadeOut(void);
static void UtilSceneSetRakuButton_UpdateStatus(void);
static void UtilSceneSetRakuButton_WaitErrorWindow(void);
static void UtilSceneSetRakuButton_WaitErrorWindowClose(void);

static BOOL UtilSceneSetRakuButton_IsFolded(void) {
    return PAD_DetectFold() != 0;
}

void UtilSceneSetRakuButton_Start(void) {
    sFirstPress = FALSE;
    UtilSceneSetRakuButton_LoadGraphics();
    UtilHeadline_LoadSlotSetting();
    UtilCommon_DrawMessage(37);
    UtilAnime_Create(1);
    UtilMain_SetScene(UtilSceneSetRakuButton_FadeIn);
}

static void UtilSceneSetRakuButton_LoadGraphics(void) {
    UtilCommon_LoadGraphics("char/xb4Multi.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void UtilSceneSetRakuButton_FadeIn(void) {
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilGraphics_ShowPlanes(0, UTIL_SCENE_PLANES);
    UtilMain_SetScene(UtilSceneSetRakuButton_WaitFadeIn);
}

static void UtilSceneSetRakuButton_WaitFadeIn(void) {
    if (UtilEffect_IsActive(0)) {
        return;
    }
    UtilCommon_OpenButton(1);
    UtilMain_SetScene(UtilSceneSetRakuButton_WaitButtonOpen);
}

static void UtilSceneSetRakuButton_WaitButtonOpen(void) {
    if (UtilButton_GetSelection() == -2) {
        return;
    }
    UtilButton_Enable();
    UtilMain_SetScene(UtilSceneSetRakuButton_Update);
}

static void UtilSceneSetRakuButton_Update(void) {
    OS_Sleep(10);
    UtilSceneSetRakuButton_UpdateStatus();
    UtilSceneSetRakuButton_UpdateInput();
    UtilSceneSetRakuButton_UpdateAfterInput();
    UtilSceneSetRakuButton_HandleSelection();
}

static void UtilSceneSetRakuButton_UpdateInput(void) {
    if (UtilInput_IsButtonPressed(PAD_BUTTON_B)) {
        UtilButton_SelectIfNone(0);
        return;
    }
    if (UtilSceneSetRakuButton_IsFolded()) {
        UtilButton_SelectIfNone(0);
    }
}

static void UtilSceneSetRakuButton_UpdateAfterInput(void) {}

static void UtilSceneSetRakuButton_HandleSelection(void) {
    if (UtilButton_GetSelection() != 0) {
        return;
    }
    UtilSound_Stop();
    UtilSound_Play(7);
    UtilMain_SetScene(UtilSceneSetRakuButton_StartCloseDelay);
}

static void UtilSceneSetRakuButton_StartCloseDelay(void) {
    UtilButton_Disable();
    UtilEffect_StartWait(8);
    UtilMain_SetScene(UtilSceneSetRakuButton_FadeOut);
}

static void UtilSceneSetRakuButton_FadeOut(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (!sFirstPress) {
        UtilButton_Close();
    }
    if (!sFirstPress) {
        UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    }
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilMain_SetScene(UtilSceneSetRakuButton_WaitFadeOut);
}

static void UtilSceneSetRakuButton_WaitFadeOut(void) {
    if (UtilEffect_IsActive(0)) {
        return;
    }
    if (!sFirstPress && UtilEffect_IsActive(1)) {
        return;
    }
    if (!UtilButton_IsNotClosing()) {
        return;
    }
    UtilAnime_Delete();
    UtilFont_DeleteBgCanvasOfScreen(0);
    if (!sFirstPress) {
        UtilComment_Hide();
        UtilGraphics_HidePlanes(1, GX_PLANEMASK_BG0);
    }
    UtilGraphics_HidePlanes(0, UTIL_SCENE_PLANES);
    if (!sFirstPress) {
        UtilRaku_Destroy();
        UtilMain_SetStepButtonModes(2, 1);
        UtilMain_SetScene(UtilSceneSetSelectWay_Start);
    } else {
        UtilMain_SetStepButtonModes(0, 0);
        UtilMain_SetScene(UtilSceneSetRakuButton2_Start);
    }
}

static void UtilSceneSetRakuButton_UpdateStatus(void) {
    switch (UtilRaku_GetState()) {
        case 2:
            sFirstPress = TRUE;
            UtilMain_SetScene(UtilSceneSetRakuButton_StartCloseDelay);
            break;
        case 4:
            sFirstPress = FALSE;
            UtilSound_Stop();
            UtilSound_Play(9);
            UtilWindow_Open(13, 1, TRUE, -1, 0);
            UtilButton_Disable();
            UtilMain_SetScene(UtilSceneSetRakuButton_WaitErrorWindow);
            break;
    }
}

static void UtilSceneSetRakuButton_WaitErrorWindow(void) {
    if (UtilWindow_GetSelection() != 0) {
        return;
    }
    UtilSound_Play(6);
    UtilWindow_Close();
    UtilMain_SetScene(UtilSceneSetRakuButton_WaitErrorWindowClose);
}

static void UtilSceneSetRakuButton_WaitErrorWindowClose(void) {
    if (UtilWindow_IsOpen()) {
        return;
    }
    UtilMain_SetScene(UtilSceneSetRakuButton_StartCloseDelay);
}
