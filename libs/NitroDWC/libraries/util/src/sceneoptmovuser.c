#include <util_private.h>

static u8 sAccepted;
static u8 sError;

static void UtilSceneOptMovUser_LoadGraphics(void);
static void UtilSceneOptMovUser_FadeIn(void);
static void UtilSceneOptMovUser_WaitFadeIn(void);
static void UtilSceneOptMovUser_WaitWindowOpen(void);
static void UtilSceneOptMovUser_Update(void);
static void UtilSceneOptMovUser_UpdateInput(void);
static void UtilSceneOptMovUser_UpdateAfterInput(void);
static void UtilSceneOptMovUser_FadeOut(void);
static void UtilSceneOptMovUser_WaitFadeOut(void);
static void UtilSceneOptMovUser_End(void);
static void UtilSceneOptMovUser_HandleMoveEvent(int event);

void UtilSceneOptMovUser_Start(void) {
    const MBUserInfo *user = UtilMove_GetChildUser();
    UtilCanvas *canvas = UtilFont_CreateBgCanvas(0, 0);
    u16 name[MB_USER_NAME_LENGTH + 1];

    sAccepted = FALSE;
    sError = FALSE;
    UtilSceneOptMovUser_LoadGraphics();
    MI_CpuClear16(name, sizeof(name));
    MI_CpuCopy16(user->name, name, user->nameLength * sizeof(u16));
    UtilFont_DrawTextRect(canvas, 8, 53, 240, 28, 2, NNS_G2D_HORIZONTALALIGN_CENTER | NNS_G2D_VERTICALALIGN_MIDDLE,
                          name);
    UtilFont_SetCanvasDirty(canvas);
    UtilMove_SetCallback(UtilSceneOptMovUser_HandleMoveEvent);
    UtilWindow_Open(29, 4, FALSE, -1, 0);
    UtilMain_SetScene(UtilSceneOptMovUser_FadeIn);
}

static void UtilSceneOptMovUser_LoadGraphics(void) {
    UtilCommon_LoadGraphics("char/jb5Move.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void UtilSceneOptMovUser_FadeIn(void) {
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilGraphics_ShowPlanes(0, UTIL_SCENE_PLANES);
    UtilMain_SetScene(UtilSceneOptMovUser_WaitFadeIn);
}

static void UtilSceneOptMovUser_WaitFadeIn(void) {
    if (UtilEffect_IsActive(0)) {
        return;
    }
    UtilMain_SetScene(UtilSceneOptMovUser_WaitWindowOpen);
}

static void UtilSceneOptMovUser_WaitWindowOpen(void) {
    if (UtilWindow_GetSelection() == -2) {
        return;
    }
    UtilMain_SetScene(UtilSceneOptMovUser_Update);
}

static void UtilSceneOptMovUser_Update(void) {
    UtilSceneOptMovUser_UpdateInput();
    UtilSceneOptMovUser_UpdateAfterInput();
    switch (UtilWindow_GetSelection()) {
        case 0:
            sAccepted = FALSE;
            UtilSound_Play(7);
            break;
        case 1:
            sAccepted = TRUE;
            UtilSound_Play(14);
            break;
        default:
            return;
    }
    UtilMove_SetCallback(NULL);
    UtilWindow_Close();
    UtilMain_SetScene(UtilSceneOptMovUser_FadeOut);
}

static void UtilSceneOptMovUser_UpdateInput(void) {}

static void UtilSceneOptMovUser_UpdateAfterInput(void) {}

static void UtilSceneOptMovUser_FadeOut(void) {
    if (UtilWindow_IsOpen()) {
        return;
    }
    if (!sAccepted) {
        UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    }
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilMain_SetScene(UtilSceneOptMovUser_WaitFadeOut);
}

static void UtilSceneOptMovUser_WaitFadeOut(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (UtilEffect_IsActive(0)) {
        return;
    }
    if (!sError && sAccepted == TRUE) {
        UtilMove_AcceptChild();
    } else {
        UtilMove_Stop();
    }
    UtilMain_SetScene(UtilSceneOptMovUser_End);
}

static void UtilSceneOptMovUser_End(void) {
    if (sError || !sAccepted) {
        if (!UtilMove_IsStopped()) {
            return;
        }
    }
    UtilFont_DeleteBgCanvasOfScreen(0);
    UtilGraphics_HidePlanes(0, UTIL_SCENE_PLANES);
    if (!sAccepted) {
        UtilComment_Hide();
        UtilGraphics_HidePlanes(1, GX_PLANEMASK_BG0);
    }
    UtilMain_SetStepButtonModes(0, 1);
    if (sError) {
        UtilMain_SetScene(UtilSceneOptMovFailure_Start);
    } else if (!sAccepted) {
        UtilGraphics_HidePlanes(1, GX_PLANEMASK_BG0);
        UtilMain_SetScene(UtilSceneOptMenu_Start);
    } else {
        UtilMain_SetScene(UtilSceneOptMovComm_Start);
    }
}

static void UtilSceneOptMovUser_HandleMoveEvent(int event) {
    sError = TRUE;
}
