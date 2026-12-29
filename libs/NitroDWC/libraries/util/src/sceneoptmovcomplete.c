#include <util_private.h>

static void UtilSceneOptMovComplete_SetBgPriorities(void);
static void UtilSceneOptMovComplete_FadeIn(void);
static void UtilSceneOptMovComplete_WaitFadeIn(void);
static void UtilSceneOptMovComplete_WaitButtonOpen(void);
static void UtilSceneOptMovComplete_Update(void);
static void UtilSceneOptMovComplete_UpdateInput(void);
static void UtilSceneOptMovComplete_UpdateAfterInput(void);
static void UtilSceneOptMovComplete_HandleSelection(void);
static void UtilSceneOptMovComplete_StartCloseDelay(void);
static void UtilSceneOptMovComplete_FadeOut(void);
static void UtilSceneOptMovComplete_WaitFadeOut(void);

void UtilSceneOptMovComplete_Start(void) {
    UtilSceneOptMovComplete_SetBgPriorities();
    UtilCommon_DrawMessage(31);
    UtilMain_SetScene(UtilSceneOptMovComplete_FadeIn);
}

static void UtilSceneOptMovComplete_SetBgPriorities(void) {
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void UtilSceneOptMovComplete_FadeIn(void) {
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilGraphics_ShowPlanes(0, UTIL_SCENE_PLANES);
    UtilMain_SetScene(UtilSceneOptMovComplete_WaitFadeIn);
}

static void UtilSceneOptMovComplete_WaitFadeIn(void) {
    if (UtilEffect_IsActive(0)) {
        return;
    }
    UtilCommon_OpenButton(5);
    UtilMain_SetScene(UtilSceneOptMovComplete_WaitButtonOpen);
}

static void UtilSceneOptMovComplete_WaitButtonOpen(void) {
    if (UtilButton_GetSelection() == -2) {
        return;
    }
    UtilButton_Enable();
    UtilMain_SetScene(UtilSceneOptMovComplete_Update);
}

static void UtilSceneOptMovComplete_Update(void) {
    UtilSceneOptMovComplete_UpdateInput();
    UtilSceneOptMovComplete_UpdateAfterInput();
    UtilSceneOptMovComplete_HandleSelection();
}

static void UtilSceneOptMovComplete_UpdateInput(void) {
    if (UtilInput_IsButtonPressed(PAD_BUTTON_A)) {
        UtilButton_SelectIfNone(0);
    }
}

static void UtilSceneOptMovComplete_UpdateAfterInput(void) {}

static void UtilSceneOptMovComplete_HandleSelection(void) {
    if (UtilButton_GetSelection() != 0) {
        return;
    }
    UtilSound_Play(6);
    UtilMain_SetScene(UtilSceneOptMovComplete_StartCloseDelay);
}

static void UtilSceneOptMovComplete_StartCloseDelay(void) {
    UtilButton_Disable();
    UtilEffect_StartWait(8);
    UtilMain_SetScene(UtilSceneOptMovComplete_FadeOut);
}

static void UtilSceneOptMovComplete_FadeOut(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 1, 0x3f, 64);
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 0, 0x3f, 64);
    UtilMain_SetScene(UtilSceneOptMovComplete_WaitFadeOut);
}

static void UtilSceneOptMovComplete_WaitFadeOut(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (UtilEffect_IsActive(0)) {
        return;
    }
    OS_SpinWait(0x1000000);
    PMi_ForceToPowerOff();
}
