#include <util_private.h>

static void UtilSceneOptErase1_LoadGraphics(void);
static void UtilSceneOptErase1_FadeIn(void);
static void UtilSceneOptErase1_WaitFadeIn(void);
static void UtilSceneOptErase1_WaitButtonOpen(void);
static void UtilSceneOptErase1_Update(void);
static void UtilSceneOptErase1_UpdateInput(void);
static void UtilSceneOptErase1_UpdateAfterInput(void);
static void UtilSceneOptErase1_HandleSelection(void);
static void UtilSceneOptErase1_StartCloseDelay(void);
static void UtilSceneOptErase1_FadeOut(void);
static void UtilSceneOptErase1_WaitFadeOut(void);

void UtilSceneOptErase1_Start(void) {
    UtilSceneOptErase1_LoadGraphics();
    UtilCommon_DrawMessage(25);
    UtilSetting_EraseAll();
    UtilMain_SetScene(UtilSceneOptErase1_FadeIn);
}

static void UtilSceneOptErase1_LoadGraphics(void) {
    UtilCommon_LoadGraphics("char/yb5Multi.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void UtilSceneOptErase1_FadeIn(void) {
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilGraphics_ShowPlanes(0, UTIL_SCENE_PLANES);
    UtilMain_SetScene(UtilSceneOptErase1_WaitFadeIn);
}

static void UtilSceneOptErase1_WaitFadeIn(void) {
    if (UtilEffect_IsActive(0)) {
        return;
    }
    UtilCommon_OpenButton(5);
    UtilMain_SetScene(UtilSceneOptErase1_WaitButtonOpen);
}

static void UtilSceneOptErase1_WaitButtonOpen(void) {
    if (UtilButton_GetSelection() == -2) {
        return;
    }
    UtilButton_Enable();
    UtilMain_SetScene(UtilSceneOptErase1_Update);
}

static void UtilSceneOptErase1_Update(void) {
    UtilSceneOptErase1_UpdateInput();
    UtilSceneOptErase1_UpdateAfterInput();
    UtilSceneOptErase1_HandleSelection();
}

static void UtilSceneOptErase1_UpdateInput(void) {
    if (UtilInput_IsButtonPressed(PAD_BUTTON_A)) {
        UtilButton_SelectIfNone(0);
    }
}

static void UtilSceneOptErase1_UpdateAfterInput(void) {}

static void UtilSceneOptErase1_HandleSelection(void) {
    if (UtilButton_GetSelection() != 0) {
        return;
    }
    UtilSound_Play(6);
    UtilMain_SetScene(UtilSceneOptErase1_StartCloseDelay);
}

static void UtilSceneOptErase1_StartCloseDelay(void) {
    UtilButton_Disable();
    UtilEffect_StartWait(8);
    UtilMain_SetScene(UtilSceneOptErase1_FadeOut);
}

static void UtilSceneOptErase1_FadeOut(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 1, 0x3f, 64);
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 0, 0x3f, 64);
    UtilMain_SetScene(UtilSceneOptErase1_WaitFadeOut);
}

static void UtilSceneOptErase1_WaitFadeOut(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (UtilEffect_IsActive(0)) {
        return;
    }
    OS_SpinWait(0x1000000);
    PMi_ForceToPowerOff();
}
