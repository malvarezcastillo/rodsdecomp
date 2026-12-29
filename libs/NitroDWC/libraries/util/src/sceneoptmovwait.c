#include <util_private.h>

static u8 sResult;

static BOOL UtilSceneOptMovWait_IsFolded(void);
static void UtilSceneOptMovWait_LoadGraphics(void);
static void UtilSceneOptMovWait_FadeIn(void);
static void UtilSceneOptMovWait_WaitFadeIn(void);
static void UtilSceneOptMovWait_WaitButtonOpen(void);
static void UtilSceneOptMovWait_Update(void);
static void UtilSceneOptMovWait_UpdateInput(void);
static void UtilSceneOptMovWait_UpdateAfterInput(void);
static void UtilSceneOptMovWait_HandleSelection(void);
static void UtilSceneOptMovWait_StartCloseDelay(void);
static void UtilSceneOptMovWait_FadeOut(void);
static void UtilSceneOptMovWait_WaitFadeOut(void);
static void UtilSceneOptMovWait_HandleMoveEvent(int event);

static BOOL UtilSceneOptMovWait_IsFolded(void) {
    return PAD_DetectFold() != 0;
}

void UtilSceneOptMovWait_Start(void) {
    UtilMove_Start(UtilSceneOptMovWait_HandleMoveEvent);
    sResult = 0;
    UtilSceneOptMovWait_LoadGraphics();
    UtilCommon_DrawMessage(28);
    UtilAnime_Create(0);
    UtilSound_Play(11);
    UtilMain_SetScene(UtilSceneOptMovWait_FadeIn);
}

static void UtilSceneOptMovWait_LoadGraphics(void) {
    UtilCommon_LoadGraphics("char/yb5Multi.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void UtilSceneOptMovWait_FadeIn(void) {
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilGraphics_ShowPlanes(0, UTIL_SCENE_PLANES);
    UtilMain_SetScene(UtilSceneOptMovWait_WaitFadeIn);
}

static void UtilSceneOptMovWait_WaitFadeIn(void) {
    if (UtilEffect_IsActive(0)) {
        return;
    }
    UtilCommon_OpenButton(1);
    UtilMain_SetScene(UtilSceneOptMovWait_WaitButtonOpen);
}

static void UtilSceneOptMovWait_WaitButtonOpen(void) {
    if (UtilButton_GetSelection() == -2) {
        return;
    }
    UtilMain_SetScene(UtilSceneOptMovWait_Update);
}

static void UtilSceneOptMovWait_Update(void) {
    UtilSceneOptMovWait_UpdateInput();
    UtilSceneOptMovWait_UpdateAfterInput();
    UtilSceneOptMovWait_HandleSelection();
}

static void UtilSceneOptMovWait_UpdateInput(void) {
    if (UtilInput_IsButtonPressed(PAD_BUTTON_B)) {
        UtilButton_SelectIfNone(0);
    } else if (UtilSceneOptMovWait_IsFolded()) {
        UtilButton_SelectIfNone(0);
    }
}

static void UtilSceneOptMovWait_UpdateAfterInput(void) {}

static void UtilSceneOptMovWait_HandleSelection(void) {
    if (UtilButton_GetSelection() != 0) {
        return;
    }
    UtilSound_Stop();
    UtilSound_Play(7);
    UtilMain_SetScene(UtilSceneOptMovWait_StartCloseDelay);
}

static void UtilSceneOptMovWait_StartCloseDelay(void) {
    if (!sResult) {
        UtilMove_Stop();
    }
    UtilButton_Disable();
    UtilEffect_StartWait(8);
    UtilMain_SetScene(UtilSceneOptMovWait_FadeOut);
}

static void UtilSceneOptMovWait_FadeOut(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (!sResult && !UtilMove_IsStopped()) {
        return;
    }
    UtilButton_Close();
    if (!sResult) {
        UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    }
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilMain_SetScene(UtilSceneOptMovWait_WaitFadeOut);
}

static void UtilSceneOptMovWait_WaitFadeOut(void) {
    if (UtilEffect_IsActive(0)) {
        return;
    }
    if (!sResult && UtilEffect_IsActive(1)) {
        return;
    }
    if (!UtilButton_IsNotClosing()) {
        return;
    }
    if (!sResult && !UtilMove_IsStopped()) {
        return;
    }
    UtilAnime_Delete();
    UtilFont_DeleteBgCanvasOfScreen(0);
    if (!sResult) {
        UtilComment_Hide();
        UtilGraphics_HidePlanes(1, GX_PLANEMASK_BG0);
    }
    UtilGraphics_HidePlanes(0, UTIL_SCENE_PLANES);
    if (!sResult) {
        UtilMain_SetStepButtonModes(0, 1);
        UtilMain_SetScene(UtilSceneOptMenu_Start);
    } else if (sResult == 2) {
        UtilMain_SetStepButtonModes(0, 1);
        UtilMain_SetScene(UtilSceneOptMovFailure_Start);
    } else {
        UtilMain_SetStepButtonModes(0, 1);
        UtilMain_SetScene(UtilSceneOptMovUser_Start);
    }
}

static void UtilSceneOptMovWait_HandleMoveEvent(int event) {
    UtilSound_Stop();
    if (event == 0) {
        sResult = 1;
        UtilSound_Play(16);
    } else {
        sResult = 2;
        UtilSound_Play(18);
    }
    UtilMove_SetCallback(NULL);
    UtilMain_SetScene(UtilSceneOptMovWait_StartCloseDelay);
}
