#include <util_private.h>

static void UtilSceneSetTestConfirm_LoadGraphics(void);
static void UtilSceneSetTestConfirm_FadeIn(void);
static void UtilSceneSetTestConfirm_WaitFadeIn(void);
static void UtilSceneSetTestConfirm_Update(void);
static void UtilSceneSetTestConfirm_UpdateInput(void);
static void UtilSceneSetTestConfirm_UpdateAfterInput(void);
static void UtilSceneSetTestConfirm_FadeOut(void);
static void UtilSceneSetTestConfirm_WaitFadeOut(void);

void UtilSceneSetTestConfirm_Start(void) {
    int mode;

    UtilSearch_Destroy();
    UtilMain_GetSceneArgs(NULL, &mode);
    UtilSceneSetTestConfirm_LoadGraphics();
    UtilComment_Show(49, -1, 0);
    if (mode != 2) {
        UtilHeadline_LoadSlotSetting();
    }
    if (mode == 1) {
        UtilSetting_SaveCurrent();
    }
    UtilMain_SetScene(UtilSceneSetTestConfirm_FadeIn);
}

static void UtilSceneSetTestConfirm_LoadGraphics(void) {
    UtilCommon_LoadGraphics("char/xb4None.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void UtilSceneSetTestConfirm_FadeIn(void) {
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 1, GX_PLANEMASK_BG0, 8);
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ), 8);
    UtilGraphics_ShowPlanes(1, GX_PLANEMASK_BG0);
    UtilGraphics_ShowPlanes(0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ));
    UtilMain_SetScene(UtilSceneSetTestConfirm_WaitFadeIn);
}

static void UtilSceneSetTestConfirm_WaitFadeIn(void) {
    int messages[] = {43, 43, 73};
    int mode;

    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (UtilEffect_IsActive(0)) {
        return;
    }
    UtilMain_GetSceneArgs(NULL, &mode);
    UtilWindow_Open(messages[mode], 1, TRUE, -1, 0);
    UtilMain_SetScene(UtilSceneSetTestConfirm_Update);
}

static void UtilSceneSetTestConfirm_Update(void) {
    UtilSceneSetTestConfirm_UpdateInput();
    UtilSceneSetTestConfirm_UpdateAfterInput();
    if (UtilWindow_GetSelection() != 0) {
        return;
    }
    UtilSound_Play(6);
    UtilWindow_Close();
    UtilSound_Play(6);
    UtilMain_SetScene(UtilSceneSetTestConfirm_FadeOut);
}

static void UtilSceneSetTestConfirm_UpdateInput(void) {}

static void UtilSceneSetTestConfirm_UpdateAfterInput(void) {}

static void UtilSceneSetTestConfirm_FadeOut(void) {
    if (UtilWindow_IsOpen()) {
        return;
    }
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ), 8);
    UtilMain_SetScene(UtilSceneSetTestConfirm_WaitFadeOut);
}

static void UtilSceneSetTestConfirm_WaitFadeOut(void) {
    if (UtilEffect_IsActive(0)) {
        return;
    }
    UtilGraphics_HidePlanes(0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ));
    UtilMain_SetStepButtonModes(0, 1);
    UtilMain_SetScene(UtilSceneSetTest_Start);
}
