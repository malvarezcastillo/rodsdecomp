#include <util_private.h>

static u8 sConfirm;

static void UtilSceneOptMovConfirm_NoticeStart(void);
static void UtilSceneOptMovConfirm_NoticeSetBgPriorities(void);
static void UtilSceneOptMovConfirm_NoticeFadeIn(void);
static void UtilSceneOptMovConfirm_NoticeWaitFadeIn(void);
static void UtilSceneOptMovConfirm_NoticeWaitButtonOpen(void);
static void UtilSceneOptMovConfirm_NoticeUpdate(void);
static void UtilSceneOptMovConfirm_NoticeUpdateInput(void);
static void UtilSceneOptMovConfirm_NoticeUpdateAfterInput(void);
static void UtilSceneOptMovConfirm_NoticeHandleSelection(void);
static void UtilSceneOptMovConfirm_NoticeStartCloseDelay(void);
static void UtilSceneOptMovConfirm_NoticeFadeOut(void);
static void UtilSceneOptMovConfirm_NoticeWaitFadeOut(void);
static void UtilSceneOptMovConfirm_LoadGraphics(void);
static void UtilSceneOptMovConfirm_FadeIn(void);
static void UtilSceneOptMovConfirm_WaitFadeIn(void);
static void UtilSceneOptMovConfirm_WaitButtonOpen(void);
static void UtilSceneOptMovConfirm_Update(void);
static void UtilSceneOptMovConfirm_UpdateInput(void);
static void UtilSceneOptMovConfirm_UpdateAfterInput(void);
static void UtilSceneOptMovConfirm_HandleSelection(void);
static void UtilSceneOptMovConfirm_StartCloseDelay(void);
static void UtilSceneOptMovConfirm_FadeOut(void);
static void UtilSceneOptMovConfirm_WaitFadeOut(void);

static void UtilSceneOptMovConfirm_NoticeStart(void) {
    UtilSceneOptMovConfirm_NoticeSetBgPriorities();
    UtilCommon_DrawMessage(26);
    UtilMain_SetScene(UtilSceneOptMovConfirm_NoticeFadeIn);
}

static void UtilSceneOptMovConfirm_NoticeSetBgPriorities(void) {
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void UtilSceneOptMovConfirm_NoticeFadeIn(void) {
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilGraphics_ShowPlanes(0, UTIL_SCENE_PLANES);
    UtilMain_SetScene(UtilSceneOptMovConfirm_NoticeWaitFadeIn);
}

static void UtilSceneOptMovConfirm_NoticeWaitFadeIn(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (UtilEffect_IsActive(0)) {
        return;
    }
    UtilCommon_OpenButton(4);
    UtilMain_SetScene(UtilSceneOptMovConfirm_NoticeWaitButtonOpen);
}

static void UtilSceneOptMovConfirm_NoticeWaitButtonOpen(void) {
    if (UtilButton_GetSelection() == -2) {
        return;
    }
    UtilButton_Enable();
    UtilMain_SetScene(UtilSceneOptMovConfirm_NoticeUpdate);
}

static void UtilSceneOptMovConfirm_NoticeUpdate(void) {
    UtilSceneOptMovConfirm_NoticeUpdateInput();
    UtilSceneOptMovConfirm_NoticeUpdateAfterInput();
    UtilSceneOptMovConfirm_NoticeHandleSelection();
}

static void UtilSceneOptMovConfirm_NoticeUpdateInput(void) {
    if (UtilInput_IsButtonPressed(PAD_BUTTON_A)) {
        UtilButton_SelectIfNone(0);
    }
}

static void UtilSceneOptMovConfirm_NoticeUpdateAfterInput(void) {}

static void UtilSceneOptMovConfirm_NoticeHandleSelection(void) {
    if (UtilButton_GetSelection() != 0) {
        return;
    }
    UtilSound_Play(6);
    UtilMain_SetScene(UtilSceneOptMovConfirm_NoticeStartCloseDelay);
}

static void UtilSceneOptMovConfirm_NoticeStartCloseDelay(void) {
    UtilButton_Disable();
    UtilEffect_StartWait(8);
    UtilMain_SetScene(UtilSceneOptMovConfirm_NoticeFadeOut);
}

static void UtilSceneOptMovConfirm_NoticeFadeOut(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    UtilButton_Close();
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilMain_SetScene(UtilSceneOptMovConfirm_NoticeWaitFadeOut);
}

static void UtilSceneOptMovConfirm_NoticeWaitFadeOut(void) {
    if (UtilEffect_IsActive(0)) {
        return;
    }
    if (!UtilButton_IsNotClosing()) {
        return;
    }
    UtilFont_DeleteBgCanvasOfScreen(0);
    UtilGraphics_HidePlanes(0, UTIL_SCENE_PLANES);
    UtilMain_SetStepButtonModes(0, 1);
    UtilMain_SetScene(UtilSceneOptMovWait_Start);
}

void UtilSceneOptMovConfirm_Start(void) {
    sConfirm = FALSE;
    UtilSceneOptMovConfirm_LoadGraphics();
    UtilHeadline_Load(19);
    UtilComment_Show(60, -1, 0);
    UtilCommon_DrawMessage(27);
    UtilMain_SetScene(UtilSceneOptMovConfirm_FadeIn);
}

static void UtilSceneOptMovConfirm_LoadGraphics(void) {
    UtilCommon_LoadGraphics("char/yb5Multi.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void UtilSceneOptMovConfirm_FadeIn(void) {
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 1, GX_PLANEMASK_BG0, 8);
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilGraphics_ShowPlanes(1, GX_PLANEMASK_BG0);
    UtilGraphics_ShowPlanes(0, UTIL_SCENE_PLANES);
    UtilMain_SetScene(UtilSceneOptMovConfirm_WaitFadeIn);
}

static void UtilSceneOptMovConfirm_WaitFadeIn(void) {
    if (UtilEffect_IsActive(0)) {
        return;
    }
    UtilCommon_OpenButton(3);
    UtilMain_SetScene(UtilSceneOptMovConfirm_WaitButtonOpen);
}

static void UtilSceneOptMovConfirm_WaitButtonOpen(void) {
    if (UtilButton_GetSelection() == -2) {
        return;
    }
    UtilButton_Enable();
    UtilMain_SetScene(UtilSceneOptMovConfirm_Update);
}

static void UtilSceneOptMovConfirm_Update(void) {
    UtilSceneOptMovConfirm_UpdateInput();
    UtilSceneOptMovConfirm_UpdateAfterInput();
    UtilSceneOptMovConfirm_HandleSelection();
}

static void UtilSceneOptMovConfirm_UpdateInput(void) {
    if (UtilInput_IsButtonPressed(PAD_BUTTON_A)) {
        UtilButton_SelectIfNone(1);
    }
    if (UtilInput_IsButtonPressed(PAD_BUTTON_B)) {
        UtilButton_SelectIfNone(0);
    }
}

static void UtilSceneOptMovConfirm_UpdateAfterInput(void) {}

static void UtilSceneOptMovConfirm_HandleSelection(void) {
    switch (UtilButton_GetSelection()) {
        case 0:
            UtilSound_Play(7);
            break;
        case 1:
            UtilSound_Play(6);
            sConfirm = TRUE;
            break;
        default:
            return;
    }
    UtilMain_SetScene(UtilSceneOptMovConfirm_StartCloseDelay);
}

static void UtilSceneOptMovConfirm_StartCloseDelay(void) {
    UtilButton_Disable();
    UtilEffect_StartWait(8);
    UtilMain_SetScene(UtilSceneOptMovConfirm_FadeOut);
}

static void UtilSceneOptMovConfirm_FadeOut(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    UtilButton_Close();
    if (!sConfirm) {
        UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    }
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilMain_SetScene(UtilSceneOptMovConfirm_WaitFadeOut);
}

static void UtilSceneOptMovConfirm_WaitFadeOut(void) {
    if (UtilEffect_IsActive(0)) {
        return;
    }
    if (!sConfirm && UtilEffect_IsActive(1)) {
        return;
    }
    if (!UtilButton_IsNotClosing()) {
        return;
    }
    UtilFont_DeleteBgCanvasOfScreen(0);
    if (!sConfirm) {
        UtilComment_Hide();
        UtilGraphics_HidePlanes(1, GX_PLANEMASK_BG0);
    }
    UtilGraphics_HidePlanes(0, UTIL_SCENE_PLANES);
    if (!sConfirm) {
        UtilMain_SetStepButtonModes(0, 1);
        UtilMain_SetScene(UtilSceneOptMenu_Start);
    } else {
        UtilMain_SetStepButtonModes(0, 1);
        UtilMain_SetScene(UtilSceneOptMovConfirm_NoticeStart);
    }
}
