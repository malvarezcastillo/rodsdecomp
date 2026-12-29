#include <util_private.h>

static u8 sTimer;

static void UtilSceneSetRakuComplete_LoadGraphics(void);
static void UtilSceneSetRakuComplete_FadeIn(void);
static void UtilSceneSetRakuComplete_WaitFadeIn(void);
static void UtilSceneSetRakuComplete_Update(void);
static void func_ov062_0218e474(void);
static void UtilSceneSetRakuComplete_FadeOut(void);
static void UtilSceneSetRakuComplete_WaitFadeOut(void);
static void UtilSceneSetRakuComplete_UpdateTimer(void);

void UtilSceneSetRakuComplete_Start(void) {
    sTimer = 0;
    UtilSceneSetRakuComplete_LoadGraphics();
    UtilHeadline_LoadSlotSetting();
    UtilCommon_DrawMessage(38);
    UtilSound_Play(16);
    UtilMain_SetScene(UtilSceneSetRakuComplete_FadeIn);
}

static void UtilSceneSetRakuComplete_LoadGraphics(void) {
    UtilCommon_LoadGraphics("char/xb4Multi.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void UtilSceneSetRakuComplete_FadeIn(void) {
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilGraphics_ShowPlanes(0, UTIL_SCENE_PLANES);
    UtilMain_SetScene(UtilSceneSetRakuComplete_WaitFadeIn);
}

static void UtilSceneSetRakuComplete_WaitFadeIn(void) {
    if (UtilEffect_IsActive(0)) {
        return;
    }
    UtilMain_SetScene(UtilSceneSetRakuComplete_Update);
}

static void UtilSceneSetRakuComplete_Update(void) {
    UtilSceneSetRakuComplete_UpdateTimer();
    func_ov062_0218e474();
}

static void func_ov062_0218e474(void) {}

static void UtilSceneSetRakuComplete_FadeOut(void) {
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilMain_SetScene(UtilSceneSetRakuComplete_WaitFadeOut);
}

static void UtilSceneSetRakuComplete_WaitFadeOut(void) {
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

static void UtilSceneSetRakuComplete_UpdateTimer(void) {
    if (++sTimer < 120) {
        return;
    }
    UtilMain_SetScene(UtilSceneSetRakuComplete_FadeOut);
}
