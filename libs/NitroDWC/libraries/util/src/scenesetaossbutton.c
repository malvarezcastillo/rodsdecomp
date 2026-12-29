#include <util_private.h>

static u8 sSuccess;
static u16 sTimer;
static UtilTask *sTask;

static BOOL UtilSceneSetAossButton_IsFolded(void);
static void UtilSceneSetAossButton_LoadGraphics(void);
static void UtilSceneSetAossButton_FadeIn(void);
static void UtilSceneSetAossButton_WaitFadeIn(void);
static void UtilSceneSetAossButton_WaitButtonOpen(void);
static void UtilSceneSetAossButton_Update(void);
static void UtilSceneSetAossButton_UpdateInput(void);
static void UtilSceneSetAossButton_UpdateAfterInput(void);
static void UtilSceneSetAossButton_HandleSelection(void);
static void UtilSceneSetAossButton_StartCloseDelay(void);
static void UtilSceneSetAossButton_FadeOut(void);
static void UtilSceneSetAossButton_WaitFadeOut(void);
static void UtilSceneSetAossButton_UpdateVBlank(UtilTask *task, void *arg);
static void UtilSceneSetAossButton_WaitErrorWindow(void);
static void UtilSceneSetAossButton_WaitErrorWindowClose(void);
static void UtilSceneSetAossButton_WaitSuccessDelay(void);
static void UtilSceneSetAossButton_Cancel(void);

static BOOL UtilSceneSetAossButton_IsFolded(void) {
    return PAD_DetectFold() != 0;
}

void UtilSceneSetAossButton_Start(void) {
    sTimer = 0;
    UtilSceneSetAossButton_LoadGraphics();
    UtilHeadline_LoadSlotSetting();
    UtilComment_Show(54, -1, 0);
    UtilCommon_ShowStep(2);
    UtilCommon_DrawMessage(34);
    UtilAnime_Create(0);
    UtilLibAoss_Init();
    UtilSound_Play(11);
    UtilMain_SetScene(UtilSceneSetAossButton_FadeIn);
}

static void UtilSceneSetAossButton_LoadGraphics(void) {
    UtilCommon_LoadGraphics("char/jbBgStep3.ncg.l", GX_LoadBG2Char);
    UtilCommon_LoadGraphics("char/ybBgStep3.ncl.l", GX_LoadBGPltt);
    UtilCommon_LoadGraphics("char/xb4Multi.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void UtilSceneSetAossButton_FadeIn(void) {
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 1, GX_PLANEMASK_BG0, 8);
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilGraphics_ShowPlanes(1, GX_PLANEMASK_BG0);
    UtilGraphics_ShowPlanes(0, UTIL_SCENE_PLANES);
    UtilMain_SetScene(UtilSceneSetAossButton_WaitFadeIn);
}

static void UtilSceneSetAossButton_WaitFadeIn(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (UtilEffect_IsActive(0)) {
        return;
    }
    UtilCommon_OpenButton(1);
    UtilMain_SetScene(UtilSceneSetAossButton_WaitButtonOpen);
}

static void UtilSceneSetAossButton_WaitButtonOpen(void) {
    if (UtilButton_GetSelection() == -2) {
        return;
    }
    sTask = UtilTask_Add(1, UtilSceneSetAossButton_UpdateVBlank, NULL, UTIL_TASK_PRIORITY_UI);
    UtilMain_SetScene(UtilSceneSetAossButton_Update);
}

static void UtilSceneSetAossButton_Update(void) {
    UtilSceneSetAossButton_UpdateInput();
    UtilSceneSetAossButton_UpdateAfterInput();
    UtilSceneSetAossButton_HandleSelection();
    switch (UtilLibAoss_Run()) {
        case 0:
            return;
        case 1:
            if (sTask == NULL) {
                return;
            }
            sSuccess = TRUE;
            UtilTask_Remove(1, sTask);
            sTask = NULL;
            UtilMain_SetScene(UtilSceneSetAossButton_WaitSuccessDelay);
            break;
        case 2:
            if (sTask == NULL) {
                return;
            }
            UtilSound_Stop();
            UtilWindow_Open(12, 1, TRUE, -1, 0);
            UtilSound_Play(9);
            UtilButton_Disable();
            UtilTask_Remove(1, sTask);
            sTask = NULL;
            UtilMain_SetScene(UtilSceneSetAossButton_WaitErrorWindow);
            break;
    }
}

static void UtilSceneSetAossButton_UpdateInput(void) {
    if (UtilInput_IsButtonPressed(PAD_BUTTON_B)) {
        UtilButton_SelectIfNone(0);
        return;
    }
    if (UtilSceneSetAossButton_IsFolded()) {
        UtilButton_SelectIfNone(0);
    }
}

static void UtilSceneSetAossButton_UpdateAfterInput(void) {}

static void UtilSceneSetAossButton_HandleSelection(void) {
    if (UtilButton_GetSelection() != 0) {
        return;
    }
    if (sTask == NULL) {
        return;
    }
    UtilTask_RemoveLater(1, sTask);
    sTask = NULL;
    UtilButton_Disable();
    UtilMain_SetScene(UtilSceneSetAossButton_Cancel);
}

static void UtilSceneSetAossButton_StartCloseDelay(void) {
    UtilButton_Disable();
    if (sTask != NULL) {
        UtilTask_Remove(1, sTask);
    }
    UtilEffect_StartWait(8);
    UtilMain_SetScene(UtilSceneSetAossButton_FadeOut);
}

static void UtilSceneSetAossButton_FadeOut(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    UtilButton_Close();
    if (!sSuccess) {
        UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    }
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilMain_SetScene(UtilSceneSetAossButton_WaitFadeOut);
}

static void UtilSceneSetAossButton_WaitFadeOut(void) {
    if (UtilEffect_IsActive(0)) {
        return;
    }
    if (!sSuccess && UtilEffect_IsActive(1)) {
        return;
    }
    if (!UtilButton_IsNotClosing()) {
        return;
    }
    UtilLibAoss_Destroy(sSuccess != 0);
    UtilAnime_Delete();
    UtilFont_DeleteBgCanvasOfScreen(0);
    if (!sSuccess) {
        UtilComment_Hide();
        UtilGraphics_HidePlanes(1, GX_PLANEMASK_BG0);
    }
    UtilGraphics_HidePlanes(0, UTIL_SCENE_PLANES);
    if (!sSuccess) {
        UtilMain_SetStepButtonModes(2, 1);
        UtilMain_SetScene(UtilSceneSetSelectWay_Start);
    } else {
        UtilMain_SetStepButtonModes(0, 0);
        UtilMain_SetScene(UtilSceneSetAossComplete_Start);
    }
}

static void UtilSceneSetAossButton_UpdateVBlank(UtilTask *task, void *arg) {
    UtilInput_Update();
    UtilTask_RunList(0);
    UtilSceneSetAossButton_UpdateInput();
    UtilSceneSetAossButton_HandleSelection();
}

static void UtilSceneSetAossButton_WaitErrorWindow(void) {
    if (UtilWindow_GetSelection() != 0) {
        return;
    }
    UtilSound_Play(6);
    UtilWindow_Close();
    UtilMain_SetScene(UtilSceneSetAossButton_WaitErrorWindowClose);
}

static void UtilSceneSetAossButton_WaitErrorWindowClose(void) {
    if (UtilWindow_IsOpen()) {
        return;
    }
    UtilMain_SetScene(UtilSceneSetAossButton_StartCloseDelay);
}

static void UtilSceneSetAossButton_WaitSuccessDelay(void) {
    UtilSceneSetAossButton_UpdateInput();
    UtilSceneSetAossButton_UpdateAfterInput();
    UtilSceneSetAossButton_HandleSelection();
    sTimer++;
    if (sTimer < 1080) {
        return;
    }
    UtilSound_Stop();
    UtilMain_SetScene(UtilSceneSetAossButton_StartCloseDelay);
}

static void UtilSceneSetAossButton_Cancel(void) {
    UtilSound_Stop();
    UtilSound_Play(7);
    sSuccess = FALSE;
    UtilMain_SetScene(UtilSceneSetAossButton_StartCloseDelay);
}
