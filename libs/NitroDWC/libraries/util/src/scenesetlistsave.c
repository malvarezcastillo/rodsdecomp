#include <util_private.h>

static void UtilSceneSetListSave_LoadGraphics(void);
static void UtilSceneSetListSave_FadeIn(void);
static void UtilSceneSetListSave_WaitFadeIn(void);
static void UtilSceneSetListSave_Update(void);
static void UtilSceneSetListSave_UpdateInput(void);
static void UtilSceneSetListSave_UpdateAfterInput(void);
static void UtilSceneSetListSave_FadeOut(void);
static void UtilSceneSetListSave_WaitFadeOut(void);

void UtilSceneSetListSave_Start(void) {
    UtilSceneSetListSave_LoadGraphics();
    UtilHeadline_LoadSlotSetting();
    UtilSetting_SaveCurrent();
    UtilMain_SetScene(UtilSceneSetListSave_FadeIn);
}

static void UtilSceneSetListSave_LoadGraphics(void) {
    UtilCommon_LoadGraphics("char/jbBgStep3.ncg.l", GX_LoadBG2Char);
    UtilCommon_LoadGraphics("char/ybBgStep3.ncl.l", GX_LoadBGPltt);
    UtilCommon_LoadGraphics("char/xb4None.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void UtilSceneSetListSave_FadeIn(void) {
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 1, GX_PLANEMASK_BG0, 8);
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ), 8);
    UtilGraphics_ShowPlanes(1, GX_PLANEMASK_BG0);
    UtilGraphics_ShowPlanes(0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ));
    UtilMain_SetScene(UtilSceneSetListSave_WaitFadeIn);
}

static void UtilSceneSetListSave_WaitFadeIn(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (UtilEffect_IsActive(0)) {
        return;
    }
    UtilWindow_Open(68, 5, TRUE, -1, 0);
    UtilMain_SetScene(UtilSceneSetListSave_Update);
}

static void UtilSceneSetListSave_Update(void) {
    UtilSceneSetListSave_UpdateInput();
    UtilSceneSetListSave_UpdateAfterInput();
    if (UtilWindow_IsOpen()) {
        return;
    }
    UtilMain_SetScene(UtilSceneSetListSave_FadeOut);
}

static void UtilSceneSetListSave_UpdateInput(void) {}

static void UtilSceneSetListSave_UpdateAfterInput(void) {}

static void UtilSceneSetListSave_FadeOut(void) {
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ), 8);
    UtilMain_SetScene(UtilSceneSetListSave_WaitFadeOut);
}

static void UtilSceneSetListSave_WaitFadeOut(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (UtilEffect_IsActive(0)) {
        return;
    }
    UtilComment_Hide();
    UtilGraphics_HidePlanes(1, GX_PLANEMASK_BG0);
    UtilGraphics_HidePlanes(0, (GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ));
    UtilMain_SetStepButtonModes(2, 1);
    UtilMain_SetScene(UtilSceneSetSelectAp_Start);
}
