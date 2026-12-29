#include <util_private.h>

static u8 sResult;

static void UtilSceneOptMovComm_LoadGraphics(void);
static void UtilSceneOptMovComm_FadeIn(void);
static void UtilSceneOptMovComm_WaitFadeIn(void);
static void UtilSceneOptMovComm_Update(void);
static void UtilSceneOptMovComm_UpdateInput(void);
static void UtilSceneOptMovComm_UpdateAfterInput(void);
static void UtilSceneOptMovComm_FadeOut(void);
static void UtilSceneOptMovComm_WaitFadeOut(void);
static void UtilSceneOptMovComm_HandleMoveEvent(int event);

void UtilSceneOptMovComm_Start(void) {
    UtilSceneOptMovComm_LoadGraphics();
    UtilCommon_DrawMessage(30);
    UtilAnime_Create(0);
    UtilIcon_Create(1);
    UtilSound_Play(11);
    UtilMain_SetScene(UtilSceneOptMovComm_FadeIn);
}

static void UtilSceneOptMovComm_LoadGraphics(void) {
    UtilCommon_LoadGraphics("char/yb5Multi.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void UtilSceneOptMovComm_FadeIn(void) {
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilGraphics_ShowPlanes(0, UTIL_SCENE_PLANES);
    UtilMain_SetScene(UtilSceneOptMovComm_WaitFadeIn);
}

static void UtilSceneOptMovComm_WaitFadeIn(void) {
    if (UtilEffect_IsActive(0)) {
        return;
    }
    UtilMove_SetCallback(UtilSceneOptMovComm_HandleMoveEvent);
    UtilMain_SetScene(UtilSceneOptMovComm_Update);
}

static void UtilSceneOptMovComm_Update(void) {
    UtilSceneOptMovComm_UpdateInput();
    UtilSceneOptMovComm_UpdateAfterInput();
}

static void UtilSceneOptMovComm_UpdateInput(void) {}

static void UtilSceneOptMovComm_UpdateAfterInput(void) {}

static void UtilSceneOptMovComm_FadeOut(void) {
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilMain_SetScene(UtilSceneOptMovComm_WaitFadeOut);
}

static void UtilSceneOptMovComm_WaitFadeOut(void) {
    if (UtilEffect_IsActive(0)) {
        return;
    }
    if (!UtilMove_IsStopped()) {
        return;
    }
    UtilIcon_Delete();
    UtilAnime_Delete();
    UtilFont_DeleteBgCanvasOfScreen(0);
    UtilGraphics_HidePlanes(0, UTIL_SCENE_PLANES);
    UtilMain_SetStepButtonModes(0, 1);
    if (sResult == 0) {
        UtilMain_SetScene(UtilSceneOptMovFailure_Start);
    } else if (sResult == 2) {
        UtilMain_SetScene(UtilSceneOptMovDisconnect_Start);
    } else {
        UtilMain_SetScene(UtilSceneOptMovComplete_Start);
    }
}

static void UtilSceneOptMovComm_HandleMoveEvent(int event) {
    if (event == 2) {
        UtilSetting_EraseAll();
        sResult = 1;
        UtilSound_Stop();
        UtilSound_Play(16);
    } else if (event == 3) {
        sResult = 2;
        UtilSound_Stop();
        UtilSound_Play(18);
    } else {
        sResult = 0;
        UtilSound_Stop();
        UtilSound_Play(18);
    }
    UtilMove_SetCallback(NULL);
    UtilMove_Stop();
    UtilMain_SetScene(UtilSceneOptMovComm_FadeOut);
}
