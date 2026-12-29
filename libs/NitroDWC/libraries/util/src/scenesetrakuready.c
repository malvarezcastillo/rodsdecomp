#include <util_private.h>

static u8 sReady;

static BOOL UtilSceneSetRakuReady_IsFolded(void);
static void UtilSceneSetRakuReady_LoadGraphics(void);
static void UtilSceneSetRakuReady_FadeIn(void);
static void UtilSceneSetRakuReady_WaitFadeIn(void);
static void UtilSceneSetRakuReady_WaitButtonOpen(void);
static void UtilSceneSetRakuReady_Update(void);
static void UtilSceneSetRakuReady_UpdateInput(void);
static void UtilSceneSetRakuReady_UpdateAfterInput(void);
static void UtilSceneSetRakuReady_HandleSelection(void);
static void UtilSceneSetRakuReady_StartCloseDelay(void);
static void UtilSceneSetRakuReady_FadeOut(void);
static void UtilSceneSetRakuReady_WaitFadeOut(void);
static void UtilSceneSetRakuReady_UpdateStatus(void);
static void UtilSceneSetRakuReady_WaitErrorWindow(void);
static void UtilSceneSetRakuReady_WaitErrorWindowClose(void);

static BOOL UtilSceneSetRakuReady_IsFolded(void) {
    return PAD_DetectFold() != 0;
}

void UtilSceneSetRakuReady_Start(void) {
    sReady = FALSE;
    UtilSceneSetRakuReady_LoadGraphics();
    UtilHeadline_LoadSlotSetting();
    UtilComment_Show(55, -1, 0);
    UtilCommon_ShowStep(2);
    UtilCommon_DrawMessage(36);
    UtilAnime_Create(0);
    UtilSound_Play(11);
    UtilMain_SetScene(UtilSceneSetRakuReady_FadeIn);
}

static void UtilSceneSetRakuReady_LoadGraphics(void) {
    UtilCommon_LoadGraphics("char/jbBgStep3.ncg.l", GX_LoadBG2Char);
    UtilCommon_LoadGraphics("char/ybBgStep3.ncl.l", GX_LoadBGPltt);
    UtilCommon_LoadGraphics("char/xb4Multi.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void UtilSceneSetRakuReady_FadeIn(void) {
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 1, GX_PLANEMASK_BG0, 8);
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilGraphics_ShowPlanes(1, GX_PLANEMASK_BG0);
    UtilGraphics_ShowPlanes(0, UTIL_SCENE_PLANES);
    UtilMain_SetScene(UtilSceneSetRakuReady_WaitFadeIn);
}

static void UtilSceneSetRakuReady_WaitFadeIn(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (UtilEffect_IsActive(0)) {
        return;
    }
    UtilRaku_Init();
    UtilCommon_OpenButton(1);
    UtilMain_SetScene(UtilSceneSetRakuReady_WaitButtonOpen);
}

static void UtilSceneSetRakuReady_WaitButtonOpen(void) {
    if (UtilButton_GetSelection() == -2) {
        return;
    }
    UtilButton_Enable();
    UtilMain_SetScene(UtilSceneSetRakuReady_Update);
}

static void UtilSceneSetRakuReady_Update(void) {
    OS_Sleep(10);
    UtilSceneSetRakuReady_UpdateStatus();
    UtilSceneSetRakuReady_UpdateInput();
    UtilSceneSetRakuReady_UpdateAfterInput();
    UtilSceneSetRakuReady_HandleSelection();
}

static void UtilSceneSetRakuReady_UpdateInput(void) {
    if (UtilInput_IsButtonPressed(PAD_BUTTON_B)) {
        UtilButton_SelectIfNone(0);
        return;
    }
    if (UtilSceneSetRakuReady_IsFolded()) {
        UtilButton_SelectIfNone(0);
    }
}

static void UtilSceneSetRakuReady_UpdateAfterInput(void) {}

static void UtilSceneSetRakuReady_HandleSelection(void) {
    if (UtilButton_GetSelection() != 0) {
        return;
    }
    UtilSound_Stop();
    UtilSound_Play(7);
    UtilMain_SetScene(UtilSceneSetRakuReady_StartCloseDelay);
}

static void UtilSceneSetRakuReady_StartCloseDelay(void) {
    UtilButton_Disable();
    UtilEffect_StartWait(8);
    UtilMain_SetScene(UtilSceneSetRakuReady_FadeOut);
}

static void UtilSceneSetRakuReady_FadeOut(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (!sReady) {
        UtilButton_Close();
    }
    if (!sReady) {
        UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    }
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ), 8);
    UtilMain_SetScene(UtilSceneSetRakuReady_WaitFadeOut);
}

static void UtilSceneSetRakuReady_WaitFadeOut(void) {
    if (UtilEffect_IsActive(0)) {
        return;
    }
    if (!sReady && UtilEffect_IsActive(1)) {
        return;
    }
    if (!UtilButton_IsNotClosing()) {
        return;
    }
    UtilAnime_Delete();
    UtilFont_DeleteBgCanvasOfScreen(0);
    if (!sReady) {
        UtilComment_Hide();
        UtilGraphics_HidePlanes(1, GX_PLANEMASK_BG0);
    }
    UtilGraphics_HidePlanes(0, UTIL_SCENE_PLANES);
    if (!sReady) {
        UtilRaku_Destroy();
        UtilMain_SetStepButtonModes(2, 1);
        UtilMain_SetScene(UtilSceneSetSelectWay_Start);
    } else {
        UtilMain_SetStepButtonModes(0, 0);
        UtilMain_SetScene(UtilSceneSetRakuButton_Start);
    }
}

static void UtilSceneSetRakuReady_UpdateStatus(void) {
    switch (UtilRaku_GetState()) {
        case 1:
            sReady = TRUE;
            UtilMain_SetScene(UtilSceneSetRakuReady_StartCloseDelay);
            break;
        case 4:
            sReady = FALSE;
            UtilSound_Stop();
            UtilSound_Play(9);
            UtilWindow_Open(13, 1, TRUE, -1, 0);
            UtilButton_Disable();
            UtilMain_SetScene(UtilSceneSetRakuReady_WaitErrorWindow);
            break;
    }
}

static void UtilSceneSetRakuReady_WaitErrorWindow(void) {
    if (UtilWindow_GetSelection() != 0) {
        return;
    }
    UtilSound_Play(6);
    UtilWindow_Close();
    UtilMain_SetScene(UtilSceneSetRakuReady_WaitErrorWindowClose);
}

static void UtilSceneSetRakuReady_WaitErrorWindowClose(void) {
    if (UtilWindow_IsOpen()) {
        return;
    }
    UtilMain_SetScene(UtilSceneSetRakuReady_StartCloseDelay);
}
