#include <util_private.h>

static u8 sTimer;

static void UtilSceneSetUsbComplete_LoadGraphics(void);
static void UtilSceneSetUsbComplete_FadeIn(void);
static void UtilSceneSetUsbComplete_WaitFadeIn(void);
static void UtilSceneSetUsbComplete_Update(void);
static void func_ov062_02190e04(void);
static void UtilSceneSetUsbComplete_FadeOut(void);
static void UtilSceneSetUsbComplete_WaitFadeOut(void);
static void UtilSceneSetUsbComplete_UpdateTimer(void);

void UtilSceneSetUsbComplete_Start(void) {
    sTimer = 0;
    UtilSceneSetUsbComplete_LoadGraphics();
    UtilHeadline_Load(8);
    UtilCommon_DrawMessage(41);
    UtilSound_Play(16);
    UtilMain_SetScene(UtilSceneSetUsbComplete_FadeIn);
}

static void UtilSceneSetUsbComplete_LoadGraphics(void) {
    UtilCommon_LoadGraphics("char/xb4Multi.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void UtilSceneSetUsbComplete_FadeIn(void) {
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilGraphics_ShowPlanes(0, UTIL_SCENE_PLANES);
    UtilMain_SetScene(UtilSceneSetUsbComplete_WaitFadeIn);
}

static void UtilSceneSetUsbComplete_WaitFadeIn(void) {
    if (UtilEffect_IsActive(0)) {
        return;
    }
    UtilMain_SetScene(UtilSceneSetUsbComplete_Update);
}

static void UtilSceneSetUsbComplete_Update(void) {
    UtilSceneSetUsbComplete_UpdateTimer();
    func_ov062_02190e04();
}

static void func_ov062_02190e04(void) {}

static void UtilSceneSetUsbComplete_FadeOut(void) {
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilMain_SetScene(UtilSceneSetUsbComplete_WaitFadeOut);
}

static void UtilSceneSetUsbComplete_WaitFadeOut(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (UtilEffect_IsActive(0)) {
        return;
    }
    UtilFont_DeleteBgCanvasOfScreen(0);
    UtilComment_Hide();
    UtilGraphics_HidePlanes(1, GX_PLANEMASK_BG0);
    UtilGraphics_HidePlanes(0, UTIL_SCENE_PLANES);
    UtilMain_SetStepButtonModes(0, 0);
    UtilMain_SetSceneArgs(0, 2);
    UtilMain_SetScene(UtilSceneSetTestConfirm_Start);
}

static void UtilSceneSetUsbComplete_UpdateTimer(void) {
    if (++sTimer < 120) {
        return;
    }
    UtilMain_SetScene(UtilSceneSetUsbComplete_FadeOut);
}
