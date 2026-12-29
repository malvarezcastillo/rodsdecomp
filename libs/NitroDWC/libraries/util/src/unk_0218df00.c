#include <util_private.h>

static u8 sSecondPress;

static BOOL UtilSceneSetRakuButton2_IsFolded(void);
static void UtilSceneSetRakuButton2_LoadGraphics(void);
static void UtilSceneSetRakuButton2_FadeIn(void);
static void UtilSceneSetRakuButton2_WaitFadeIn(void);
static void UtilSceneSetRakuButton2_WaitButtonOpen(void);
static void UtilSceneSetRakuButton2_Update(void);
static void UtilSceneSetRakuButton2_UpdateInput(void);
static void UtilSceneSetRakuButton2_UpdateAfterInput(void);
static void UtilSceneSetRakuButton2_HandleSelection(void);
static void UtilSceneSetRakuButton2_StartCloseDelay(void);
static void UtilSceneSetRakuButton2_FadeOut(void);
static void UtilSceneSetRakuButton2_WaitFadeOut(void);
static void UtilSceneSetRakuButton2_UpdateStatus(void);
static void UtilSceneSetRakuButton2_WaitErrorWindow(void);
static void UtilSceneSetRakuButton2_WaitErrorWindowClose(void);

static BOOL UtilSceneSetRakuButton2_IsFolded(void) {
    return PAD_DetectFold() != 0;
}

void UtilSceneSetRakuButton2_Start(void) {
    sSecondPress = FALSE;
    UtilSceneSetRakuButton2_LoadGraphics();
    UtilHeadline_LoadSlotSetting();
    UtilCommon_DrawMessage(42);
    UtilAnime_Create(2);
    UtilMain_SetScene(UtilSceneSetRakuButton2_FadeIn);
}

static void UtilSceneSetRakuButton2_LoadGraphics(void) {
    UtilCommon_LoadGraphics("char/xb4Multi.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void UtilSceneSetRakuButton2_FadeIn(void) {
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilGraphics_ShowPlanes(0, UTIL_SCENE_PLANES);
    UtilMain_SetScene(UtilSceneSetRakuButton2_WaitFadeIn);
}

static void UtilSceneSetRakuButton2_WaitFadeIn(void) {
    if (UtilEffect_IsActive(0)) {
        return;
    }
    UtilCommon_OpenButton(1);
    UtilMain_SetScene(UtilSceneSetRakuButton2_WaitButtonOpen);
}

static void UtilSceneSetRakuButton2_WaitButtonOpen(void) {
    if (UtilButton_GetSelection() == -2) {
        return;
    }
    UtilButton_Enable();
    UtilMain_SetScene(UtilSceneSetRakuButton2_Update);
}

static void UtilSceneSetRakuButton2_Update(void) {
    OS_Sleep(10);
    UtilSceneSetRakuButton2_UpdateStatus();
    UtilSceneSetRakuButton2_UpdateInput();
    UtilSceneSetRakuButton2_UpdateAfterInput();
    UtilSceneSetRakuButton2_HandleSelection();
}

static void UtilSceneSetRakuButton2_UpdateInput(void) {
    if (UtilInput_IsButtonPressed(PAD_BUTTON_B)) {
        UtilButton_SelectIfNone(0);
        return;
    }
    if (UtilSceneSetRakuButton2_IsFolded()) {
        UtilButton_SelectIfNone(0);
    }
}

static void UtilSceneSetRakuButton2_UpdateAfterInput(void) {}

static void UtilSceneSetRakuButton2_HandleSelection(void) {
    if (UtilButton_GetSelection() != 0) {
        return;
    }
    UtilSound_Stop();
    UtilSound_Play(7);
    UtilMain_SetScene(UtilSceneSetRakuButton2_StartCloseDelay);
}

static void UtilSceneSetRakuButton2_StartCloseDelay(void) {
    UtilButton_Disable();
    UtilEffect_StartWait(8);
    UtilMain_SetScene(UtilSceneSetRakuButton2_FadeOut);
}

static void UtilSceneSetRakuButton2_FadeOut(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    UtilButton_Close();
    if (!sSecondPress) {
        UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    }
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilMain_SetScene(UtilSceneSetRakuButton2_WaitFadeOut);
}

static void UtilSceneSetRakuButton2_WaitFadeOut(void) {
    if (UtilEffect_IsActive(0)) {
        return;
    }
    if (!sSecondPress && UtilEffect_IsActive(1)) {
        return;
    }
    if (!UtilButton_IsNotClosing()) {
        return;
    }
    UtilAnime_Delete();
    UtilFont_DeleteBgCanvasOfScreen(0);
    if (!sSecondPress) {
        UtilComment_Hide();
        UtilGraphics_HidePlanes(1, GX_PLANEMASK_BG0);
    }
    UtilRaku_Destroy();
    if (!sSecondPress) {
        UtilMain_SetStepButtonModes(2, 1);
        UtilMain_SetScene(UtilSceneSetSelectWay_Start);
    } else {
        UtilMain_SetStepButtonModes(0, 0);
        UtilMain_SetScene(UtilSceneSetRakuComplete_Start);
    }
}

static void UtilSceneSetRakuButton2_UpdateStatus(void) {
    switch (UtilRaku_GetState()) {
        case 3:
            sSecondPress = TRUE;
            UtilSound_Stop();
            UtilRaku_SaveResult();
            UtilMain_SetScene(UtilSceneSetRakuButton2_StartCloseDelay);
            break;
        case 4:
            sSecondPress = FALSE;
            UtilSound_Stop();
            UtilSound_Play(9);
            UtilWindow_Open(13, 1, TRUE, -1, 0);
            UtilButton_Disable();
            UtilMain_SetScene(UtilSceneSetRakuButton2_WaitErrorWindow);
            break;
        case 5:
            sSecondPress = FALSE;
            UtilSound_Stop();
            UtilSound_Play(18);
            UtilWindow_Open(14, 1, TRUE, -1, 0);
            UtilButton_Disable();
            UtilMain_SetScene(UtilSceneSetRakuButton2_WaitErrorWindow);
            break;
    }
}

static void UtilSceneSetRakuButton2_WaitErrorWindow(void) {
    if (UtilWindow_GetSelection() != 0) {
        return;
    }
    UtilSound_Play(6);
    UtilWindow_Close();
    UtilMain_SetScene(UtilSceneSetRakuButton2_WaitErrorWindowClose);
}

static void UtilSceneSetRakuButton2_WaitErrorWindowClose(void) {
    if (UtilWindow_IsOpen()) {
        return;
    }
    UtilMain_SetScene(UtilSceneSetRakuButton2_StartCloseDelay);
}
