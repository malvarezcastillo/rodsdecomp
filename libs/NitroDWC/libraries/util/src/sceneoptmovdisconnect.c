#include <util_private.h>

static u8 sTimer;

static void UtilSceneOptMovDisconnect_LoadGraphics(void);
static void UtilSceneOptMovDisconnect_FadeIn(void);
static void UtilSceneOptMovDisconnect_WaitFadeIn(void);
static void UtilSceneOptMovDisconnect_Update(void);
static void func_ov062_02186c4c(void);
static void UtilSceneOptMovDisconnect_FadeOut(void);
static void UtilSceneOptMovDisconnect_WaitFadeOut(void);
static void UtilSceneOptMovDisconnect_UpdateTimer(void);

void UtilSceneOptMovDisconnect_Start(void) {
    sTimer = 0;
    UtilSceneOptMovDisconnect_LoadGraphics();
    UtilCommon_DrawMessage(33);
    UtilMain_SetScene(UtilSceneOptMovDisconnect_FadeIn);
}

static void UtilSceneOptMovDisconnect_LoadGraphics(void) {
    UtilCommon_LoadGraphics("char/yb5Multi.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void UtilSceneOptMovDisconnect_FadeIn(void) {
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilGraphics_ShowPlanes(0, UTIL_SCENE_PLANES);
    UtilMain_SetScene(UtilSceneOptMovDisconnect_WaitFadeIn);
}

static void UtilSceneOptMovDisconnect_WaitFadeIn(void) {
    if (UtilEffect_IsActive(0)) {
        return;
    }
    if (!UtilMove_IsStopped()) {
        return;
    }
    UtilMain_SetScene(UtilSceneOptMovDisconnect_Update);
}

static void UtilSceneOptMovDisconnect_Update(void) {
    UtilSceneOptMovDisconnect_UpdateTimer();
    func_ov062_02186c4c();
}

static void func_ov062_02186c4c(void) {}

static void UtilSceneOptMovDisconnect_FadeOut(void) {
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilMain_SetScene(UtilSceneOptMovDisconnect_WaitFadeOut);
}

static void UtilSceneOptMovDisconnect_WaitFadeOut(void) {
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
    UtilMain_SetStepButtonModes(0, 1);
    UtilMain_SetScene(UtilSceneOptMenu_Start);
}

static void UtilSceneOptMovDisconnect_UpdateTimer(void) {
    if (++sTimer < 120) {
        return;
    }
    UtilMain_SetScene(UtilSceneOptMovDisconnect_FadeOut);
}
