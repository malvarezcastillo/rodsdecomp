#include <util_private.h>

static u8 sTimer;

static void UtilSceneSetAossComplete_LoadGraphics(void);
static void UtilSceneSetAossComplete_FadeIn(void);
static void UtilSceneSetAossComplete_WaitFadeIn(void);
static void UtilSceneSetAossComplete_Update(void);
static void func_ov062_02187f28(void);
static void UtilSceneSetAossComplete_FadeOut(void);
static void UtilSceneSetAossComplete_WaitFadeOut(void);
static void UtilSceneSetAossComplete_UpdateTimer(void);

void UtilSceneSetAossComplete_Start(void) {
    sTimer = 0;
    UtilSceneSetAossComplete_LoadGraphics();
    UtilHeadline_LoadSlotSetting();
    UtilCommon_DrawMessage(35);
    UtilSound_Play(16);
    UtilMain_SetScene(UtilSceneSetAossComplete_FadeIn);
}

static void UtilSceneSetAossComplete_LoadGraphics(void) {
    UtilCommon_LoadGraphics("char/xb4Multi.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void UtilSceneSetAossComplete_FadeIn(void) {
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilGraphics_ShowPlanes(0, UTIL_SCENE_PLANES);
    UtilMain_SetScene(UtilSceneSetAossComplete_WaitFadeIn);
}

static void UtilSceneSetAossComplete_WaitFadeIn(void) {
    if (UtilEffect_IsActive(0)) {
        return;
    }
    UtilMain_SetScene(UtilSceneSetAossComplete_Update);
}

static void UtilSceneSetAossComplete_Update(void) {
    UtilSceneSetAossComplete_UpdateTimer();
    func_ov062_02187f28();
}

static void func_ov062_02187f28(void) {}

static void UtilSceneSetAossComplete_FadeOut(void) {
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilMain_SetScene(UtilSceneSetAossComplete_WaitFadeOut);
}

static void UtilSceneSetAossComplete_WaitFadeOut(void) {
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
    UtilMain_SetSceneArgs(0, 1);
    UtilMain_SetScene(UtilSceneSetTestConfirm_Start);
}

static void UtilSceneSetAossComplete_UpdateTimer(void) {
    if (++sTimer < 120) {
        return;
    }
    UtilMain_SetScene(UtilSceneSetAossComplete_FadeOut);
}
