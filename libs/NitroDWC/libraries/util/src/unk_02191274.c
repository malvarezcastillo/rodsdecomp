#include <util_private.h>

static u8 sResult;

static BOOL UtilSceneSetUsbRegistration_IsFolded(void);
static void UtilSceneSetUsbRegistration_LoadGraphics(void);
static void UtilSceneSetUsbRegistration_FadeIn(void);
static void UtilSceneSetUsbRegistration_WaitFadeIn(void);
static void UtilSceneSetUsbRegistration_WaitButtonOpen(void);
static void UtilSceneSetUsbRegistration_Update(void);
static void UtilSceneSetUsbRegistration_UpdateInput(void);
static void UtilSceneSetUsbRegistration_UpdateAfterInput(void);
static void UtilSceneSetUsbRegistration_HandleSelection(void);
static void UtilSceneSetUsbRegistration_StartCloseDelay(void);
static void UtilSceneSetUsbRegistration_FadeOut(void);
static void UtilSceneSetUsbRegistration_WaitFadeOut(void);
static void UtilSceneSetUsbRegistration_HandleUsbEvent(int event);
static void UtilSceneSetUsbRegistration_WaitErrorWindow(void);
static void UtilSceneSetUsbRegistration_WaitErrorWindowClose(void);
static void UtilSceneSetUsbRegistration_WaitConfirmWindow(void);
static void UtilSceneSetUsbRegistration_WaitConfirmWindowClose(void);

static BOOL UtilSceneSetUsbRegistration_IsFolded(void) {
    return PAD_DetectFold() != 0;
}

void UtilSceneSetUsbRegistration_Start(void) {
    OSOwnerInfo owner;
    u16 name[OS_OWNERINFO_NICKNAME_MAX + 1];

    sResult = 0;
    UtilSceneSetUsbRegistration_LoadGraphics();
    UtilHeadline_Load(8);
    UtilCommon_ShowStep(2);
    OS_GetOwnerInfo(&owner);
    MI_CpuClear16(name, sizeof(name));
    MI_CpuCopy16(owner.nickName, name, owner.nickNameLength * sizeof(u16));
    UtilCommon_DrawMessageWithCaption(name, 40);
    UtilAnime_Create(0);
    UtilUsbAp_Init(UtilSceneSetUsbRegistration_HandleUsbEvent);
    UtilSound_Play(11);
    UtilMain_SetScene(UtilSceneSetUsbRegistration_FadeIn);
}

static void UtilSceneSetUsbRegistration_LoadGraphics(void) {
    UtilCommon_LoadGraphics("char/jbBgStep3.ncg.l", GX_LoadBG2Char);
    UtilCommon_LoadGraphics("char/ybBgStep3.ncl.l", GX_LoadBGPltt);
    UtilCommon_LoadGraphics("char/jb4Usb.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void UtilSceneSetUsbRegistration_FadeIn(void) {
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilGraphics_ShowPlanes(0, UTIL_SCENE_PLANES);
    UtilMain_SetScene(UtilSceneSetUsbRegistration_WaitFadeIn);
}

static void UtilSceneSetUsbRegistration_WaitFadeIn(void) {
    if (UtilEffect_IsActive(0)) {
        return;
    }
    UtilCommon_OpenButton(2);
    UtilMain_SetScene(UtilSceneSetUsbRegistration_WaitButtonOpen);
}

static void UtilSceneSetUsbRegistration_WaitButtonOpen(void) {
    if (UtilButton_GetSelection() == -2) {
        return;
    }
    UtilButton_Enable();
    UtilMain_SetScene(UtilSceneSetUsbRegistration_Update);
}

static void UtilSceneSetUsbRegistration_Update(void) {
    UtilSceneSetUsbRegistration_UpdateInput();
    UtilSceneSetUsbRegistration_UpdateAfterInput();
    UtilSceneSetUsbRegistration_HandleSelection();
}

static void UtilSceneSetUsbRegistration_UpdateInput(void) {
    if (UtilInput_IsButtonPressed(PAD_BUTTON_B)) {
        UtilButton_SelectIfNone(0);
        return;
    }
    if (UtilSceneSetUsbRegistration_IsFolded()) {
        UtilButton_SelectIfNone(0);
    }
}

static void UtilSceneSetUsbRegistration_UpdateAfterInput(void) {}

static void UtilSceneSetUsbRegistration_HandleSelection(void) {
    if (sResult != 0) {
        return;
    }
    if (UtilButton_GetSelection() != 0) {
        return;
    }
    sResult = 2;
    UtilSound_Stop();
    UtilSound_Play(7);
    UtilMain_SetScene(UtilSceneSetUsbRegistration_StartCloseDelay);
}

static void UtilSceneSetUsbRegistration_StartCloseDelay(void) {
    UtilButton_Disable();
    UtilEffect_StartWait(8);
    UtilMain_SetScene(UtilSceneSetUsbRegistration_FadeOut);
}

static void UtilSceneSetUsbRegistration_FadeOut(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    UtilButton_Close();
    if (sResult == 2 || sResult == 3) {
        UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    }
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilMain_SetScene(UtilSceneSetUsbRegistration_WaitFadeOut);
}

static void UtilSceneSetUsbRegistration_WaitFadeOut(void) {
    if (UtilEffect_IsActive(0)) {
        return;
    }
    if (sResult == 2 && UtilEffect_IsActive(1)) {
        return;
    }
    if (!UtilButton_IsNotClosing()) {
        return;
    }
    UtilUsbAp_Destroy();
    UtilAnime_Delete();
    UtilFont_DeleteBgCanvasOfScreen(0);
    if (sResult == 2 || sResult == 3) {
        UtilComment_Hide();
        UtilGraphics_HidePlanes(1, GX_PLANEMASK_BG0);
    }
    UtilGraphics_HidePlanes(0, UTIL_SCENE_PLANES);
    if (sResult == 2) {
        UtilMain_SetStepButtonModes(2, 1);
        UtilMain_SetScene(UtilSceneSetSelectAp_Start);
    } else if (sResult == 3) {
        UtilMain_SetStepButtonModes(2, 1);
        UtilMain_SetScene(UtilSceneSetUsbReady_Start);
    } else {
        UtilMain_SetStepButtonModes(0, 0);
        UtilMain_SetScene(UtilSceneSetUsbComplete_Start);
    }
}

static void UtilSceneSetUsbRegistration_HandleUsbEvent(int event) {
    if (sResult != 0) {
        return;
    }
    switch (event) {
        case 0:
            sResult = 3;
            UtilSound_Stop();
            UtilSound_Play(18);
            UtilWindow_Open(16, 1, TRUE, -1, 0);
            UtilButton_Disable();
            UtilMain_SetScene(UtilSceneSetUsbRegistration_WaitErrorWindow);
            break;
        case 1:
            sResult = 1;
            UtilSound_Stop();
            UtilMain_SetScene(UtilSceneSetUsbRegistration_StartCloseDelay);
            break;
        case 2:
            UtilSound_Stop();
            UtilUsbAp_SetCallback(NULL);
            UtilWindow_Open(17, 0, TRUE, -1, 0);
            UtilButton_Disable();
            UtilMain_SetScene(UtilSceneSetUsbRegistration_WaitConfirmWindow);
            break;
        case 3:
            sResult = 2;
            UtilSound_Stop();
            UtilSound_Play(9);
            UtilMain_SetScene(UtilSceneSetUsbRegistration_StartCloseDelay);
            break;
    }
}

static void UtilSceneSetUsbRegistration_WaitErrorWindow(void) {
    if (UtilWindow_GetSelection() != 0) {
        return;
    }
    UtilSound_Play(6);
    UtilWindow_Close();
    UtilMain_SetScene(UtilSceneSetUsbRegistration_WaitErrorWindowClose);
}

static void UtilSceneSetUsbRegistration_WaitErrorWindowClose(void) {
    if (UtilWindow_IsOpen()) {
        return;
    }
    UtilMain_SetScene(UtilSceneSetUsbRegistration_StartCloseDelay);
}

static void UtilSceneSetUsbRegistration_WaitConfirmWindow(void) {
    switch (UtilWindow_GetSelection()) {
        case 1:
            sResult = 3;
            UtilSound_Play(6);
            break;
        case 0:
            sResult = 1;
            UtilSound_Play(7);
            break;
        default:
            return;
    }
    UtilWindow_Close();
    UtilMain_SetScene(UtilSceneSetUsbRegistration_WaitConfirmWindowClose);
}

static void UtilSceneSetUsbRegistration_WaitConfirmWindowClose(void) {
    if (UtilWindow_IsOpen()) {
        return;
    }
    if (sResult == 1) {
        UtilMain_SetScene(UtilSceneSetUsbRegistration_StartCloseDelay);
        return;
    }
    UtilSound_Play(11);
    UtilButton_Enable();
    sResult = 0;
    UtilUsbAp_SetCallback(UtilSceneSetUsbRegistration_HandleUsbEvent);
    UtilMain_SetScene(UtilSceneSetUsbRegistration_Update);
}
