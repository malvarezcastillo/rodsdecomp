#include <util_private.h>

#include <util/dwc_utility.h>

static u8 sTimer;

static void UtilSceneSetTestComplete_LoadGraphics(void);
static void UtilSceneSetTestComplete_FadeIn(void);
static void UtilSceneSetTestComplete_WaitFadeIn(void);
static void UtilSceneSetTestComplete_Update(void);
static void func_ov062_02190918(void);
static void UtilSceneSetTestComplete_FadeOut(void);
static void UtilSceneSetTestComplete_WaitFadeOut(void);
static void UtilSceneSetTestComplete_UpdateTimer(void);

void UtilSceneSetTestComplete_Start(void) {
    sTimer = 0;
    UtilSceneSetTestComplete_LoadGraphics();
    UtilCommon_DrawMessage(45);
    UtilMain_SetScene(UtilSceneSetTestComplete_FadeIn);
}

static void UtilSceneSetTestComplete_LoadGraphics(void) {
    UtilCommon_LoadGraphics("char/xb4Multi.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void UtilSceneSetTestComplete_FadeIn(void) {
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilGraphics_ShowPlanes(0, UTIL_SCENE_PLANES);
    UtilMain_SetScene(UtilSceneSetTestComplete_WaitFadeIn);
}

static void UtilSceneSetTestComplete_WaitFadeIn(void) {
    if (UtilEffect_IsActive(0)) {
        return;
    }
    UtilMain_SetScene(UtilSceneSetTestComplete_Update);
}

static void UtilSceneSetTestComplete_Update(void) {
    UtilSceneSetTestComplete_UpdateTimer();
    func_ov062_02190918();
}

static void func_ov062_02190918(void) {}

static void UtilSceneSetTestComplete_FadeOut(void) {
    int mode;

    UtilMain_GetSceneArgs(NULL, &mode);
    if (mode != 0) {
        UtilStep_Close();
    }
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilMain_SetScene(UtilSceneSetTestComplete_WaitFadeOut);
}

static void UtilSceneSetTestComplete_WaitFadeOut(void) {
    int mode;

    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (UtilEffect_IsActive(0)) {
        return;
    }
    if (!UtilStep_IsNotClosing()) {
        return;
    }
    UtilFont_DeleteBgCanvasOfScreen(0);
    UtilComment_Hide();
    UtilGraphics_HidePlanes(1, GX_PLANEMASK_BG0);
    UtilGraphics_HidePlanes(0, UTIL_SCENE_PLANES);
    UtilMain_SetStepButtonModes(2, 1);
    UtilMain_GetSceneArgs(NULL, &mode);
    if (mode == 0) {
        UtilMain_SetSceneArgs(0, 0);
        UtilMain_SetScene(UtilSceneSetList_Start);
    } else {
        UtilMain_SetScene(UtilSceneMenu_Start);
    }
}

static void UtilSceneSetTestComplete_UpdateTimer(void) {
    int mode;
    if (++sTimer < 180) {
        return;
    }
    UtilMain_GetSceneArgs(NULL, &mode);
    switch (UtilMain_GetMenu()) {
        case DWC_UTIL_FLAG0_TOP:
            break;
        case DWC_UTIL_FLAG0_SETTING:
            if (mode != 0) {
                UtilMain_SetScene(UtilSceneEnd_Start);
                return;
            }
            break;
    }
    UtilMain_SetScene(UtilSceneSetTestComplete_FadeOut);
}
