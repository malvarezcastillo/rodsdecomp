#include <util_private.h>

static u8 sResult;
static u16 sTimer;

static void UtilSceneSetSearch_LoadGraphics(void);
static void UtilSceneSetSearch_FadeIn(void);
static void UtilSceneSetSearch_WaitFadeIn(void);
static void UtilSceneSetSearch_WaitButtonOpen(void);
static void UtilSceneSetSearch_Update(void);
static void UtilSceneSetSearch_UpdateSearch(void);
static void UtilSceneSetSearch_UpdateInput(void);
static void UtilSceneSetSearch_UpdateAfterInput(void);
static void UtilSceneSetSearch_HandleSelection(void);
static void UtilSceneSetSearch_StartCloseDelay(void);
static void UtilSceneSetSearch_FadeOut(void);
static void UtilSceneSetSearch_WaitFadeOut(void);
static void UtilSceneSetSearch_WaitErrorWindow(void);
static void UtilSceneSetSearch_WaitErrorWindowClose(void);

void UtilSceneSetSearch_Start(void) {
    sTimer = 0;
    sResult = 0;
    UtilSceneSetSearch_LoadGraphics();
    UtilComment_Show(51, -1, 0);
    UtilHeadline_LoadSlotSetting();
    UtilCommon_ShowStep(2);
    UtilCommon_DrawMessage(51);
    UtilAnime_Create(0);
    UtilSearch_Init();
    UtilSearch_Start();
    UtilSound_Play(10);
    UtilMain_SetScene(UtilSceneSetSearch_FadeIn);
}

static void UtilSceneSetSearch_LoadGraphics(void) {
    UtilCommon_LoadGraphics("char/jbBgStep3.ncg.l", GX_LoadBG2Char);
    UtilCommon_LoadGraphics("char/ybBgStep3.ncl.l", GX_LoadBGPltt);
    UtilCommon_LoadGraphics("char/xb4Multi.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void UtilSceneSetSearch_FadeIn(void) {
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 1, GX_PLANEMASK_BG0, 8);
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilGraphics_ShowPlanes(1, GX_PLANEMASK_BG0);
    UtilGraphics_ShowPlanes(0, UTIL_SCENE_PLANES);
    UtilMain_SetScene(UtilSceneSetSearch_WaitFadeIn);
}

static void UtilSceneSetSearch_WaitFadeIn(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (UtilEffect_IsActive(0)) {
        return;
    }
    UtilCommon_OpenButton(1);
    UtilMain_SetScene(UtilSceneSetSearch_WaitButtonOpen);
}

static void UtilSceneSetSearch_WaitButtonOpen(void) {
    if (UtilButton_GetSelection() == -2) {
        return;
    }
    UtilButton_Enable();
    UtilMain_SetScene(UtilSceneSetSearch_Update);
}

static void UtilSceneSetSearch_Update(void) {
    UtilSceneSetSearch_UpdateInput();
    UtilSceneSetSearch_UpdateAfterInput();
    UtilSceneSetSearch_HandleSelection();
    UtilSceneSetSearch_UpdateSearch();
}

static void UtilSceneSetSearch_UpdateSearch(void) {
    UtilAccessPoint *list;
    int count, i;

    sTimer++;
    if (sTimer < 300) {
        return;
    }
    UtilSound_Stop();
    count = UtilSearch_GetApList(&list);
    if (count == 0) {
        sResult = 2;
        UtilWindow_Open(15, 1, TRUE, -1, 0);
        UtilSound_Play(18);
        UtilButton_Disable();
        UtilMain_SetScene(UtilSceneSetSearch_WaitErrorWindow);
        return;
    }
    for (i = 0; i < count; i++) {
        if (list[i].security != 2) {
            break;
        }
    }
    if (i == count) {
        sResult = 3;
        UtilWindow_Open(14, 1, TRUE, -1, 0);
        UtilSound_Play(18);
        UtilButton_Disable();
        UtilMain_SetScene(UtilSceneSetSearch_WaitErrorWindow);
        return;
    }
    sResult = 1;
    UtilSound_Play(15);
    UtilMain_SetScene(UtilSceneSetSearch_StartCloseDelay);
}

static void UtilSceneSetSearch_UpdateInput(void) {
    if (UtilInput_IsButtonPressed(PAD_BUTTON_B)) {
        UtilSound_Stop();
        UtilButton_SelectIfNone(0);
    }
}

static void UtilSceneSetSearch_UpdateAfterInput(void) {}

static void UtilSceneSetSearch_HandleSelection(void) {
    if (UtilButton_GetSelection() != 0) {
        return;
    }
    UtilSound_Stop();
    UtilSound_Play(7);
    UtilMain_SetScene(UtilSceneSetSearch_StartCloseDelay);
}

static void UtilSceneSetSearch_StartCloseDelay(void) {
    UtilButton_Disable();
    UtilEffect_StartWait(8);
    UtilMain_SetScene(UtilSceneSetSearch_FadeOut);
}

static void UtilSceneSetSearch_FadeOut(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    UtilButton_Close();
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilMain_SetScene(UtilSceneSetSearch_WaitFadeOut);
}

static void UtilSceneSetSearch_WaitFadeOut(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (UtilEffect_IsActive(0)) {
        return;
    }
    if (!UtilButton_IsNotClosing()) {
        return;
    }
    while (!UtilSearch_Stop()) {
    }
    UtilAnime_Delete();
    UtilFont_DeleteBgCanvasOfScreen(0);
    UtilComment_Hide();
    UtilGraphics_HidePlanes(1, GX_PLANEMASK_BG0);
    UtilGraphics_HidePlanes(0, UTIL_SCENE_PLANES);
    if (sResult != 1) {
        UtilSearch_Destroy();
        UtilSetting_SelectSlot(UtilSetting_GetCurrent()->slot);
        UtilMain_SetStepButtonModes(2, 1);
        UtilMain_SetScene(UtilSceneSetSelectWay_Start);
    } else {
        UtilMain_SetStepButtonModes(0, 1);
        UtilMain_SetSceneArgs(0, 0);
        UtilMain_SetScene(UtilSceneSetApList_Start);
    }
}

static void UtilSceneSetSearch_WaitErrorWindow(void) {
    if (UtilWindow_GetSelection() != 0) {
        return;
    }
    UtilSound_Play(6);
    UtilWindow_Close();
    UtilMain_SetScene(UtilSceneSetSearch_WaitErrorWindowClose);
}

static void UtilSceneSetSearch_WaitErrorWindowClose(void) {
    if (UtilWindow_IsOpen()) {
        return;
    }
    UtilMain_SetScene(UtilSceneSetSearch_StartCloseDelay);
}
