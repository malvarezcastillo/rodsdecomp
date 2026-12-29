#include <util_private.h>

static void UtilSceneOptInfo_LoadGraphics(void);
static void UtilSceneOptInfo_DrawInfo(void);
static void UtilSceneOptInfo_FadeIn(void);
static void UtilSceneOptInfo_WaitFadeIn(void);
static void UtilSceneOptInfo_WaitButtonOpen(void);
static void UtilSceneOptInfo_Update(void);
static void UtilSceneOptInfo_UpdateInput(void);
static void UtilSceneOptInfo_UpdateAfterInput(void);
static void UtilSceneOptInfo_HandleSelection(void);
static void UtilSceneOptInfo_StartCloseDelay(void);
static void UtilSceneOptInfo_FadeOut(void);
static void UtilSceneOptInfo_WaitFadeOut(void);

void UtilSceneOptInfo_Start(void) {
    UtilSceneOptInfo_LoadGraphics();
    UtilHeadline_Load(17);
    UtilComment_Show(58, -1, 0);
    UtilSceneOptInfo_DrawInfo();
    UtilMain_SetScene(UtilSceneOptInfo_FadeIn);
}

static void UtilSceneOptInfo_LoadGraphics(void) {
    UtilCommon_LoadGraphics("char/jb5Info.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void UtilSceneOptInfo_DrawInfo(void) {
    UtilCanvas *canvas = UtilFont_CreateBgCanvas(0, 0);
    DWCWiFiInfo info;
    u32 groups[4];
    u16 text[20];
    u8 ascii[20];
    u8 mac[6];
    u64 id;
    int i;

    OS_GetMacAddress(mac);
    OS_SNPrintf((char *)ascii, sizeof(ascii), "%02X-%02X-%02X-%02X-%02X-%02X", mac[0], mac[1], mac[2], mac[3], mac[4],
                mac[5]);
    UtilStr_CopyToUtf16(text, ascii, 20);
    UtilFont_DrawTextRect(canvas, 8, 64, 240, 28, 2, NNS_G2D_HORIZONTALALIGN_CENTER | NNS_G2D_VERTICALALIGN_MIDDLE,
                          text);

    DWCi_BM_GetWiFiInfo(&info);
    id = info.attestedUserId;
    if (id != 0) {
        groups[3] = (id % 10) * 1000;
        id /= 10;
        for (i = 0; i < 3; i++) {
            groups[2 - i] = id % 10000;
            id /= 10000;
        }
        OS_SNPrintf((char *)ascii, sizeof(ascii), "%04d-%04d-%04d-%04d", groups[0], groups[1], groups[2], groups[3]);
        UtilStr_CopyToUtf16(text, ascii, 20);
    } else {
        OS_SNPrintf((char *)ascii, sizeof(ascii), "-------------------");
        UtilStr_CopyToUtf16(text, ascii, 20);
    }
    UtilFont_DrawTextRect(canvas, 8, 120, 240, 28, 2, NNS_G2D_HORIZONTALALIGN_CENTER | NNS_G2D_VERTICALALIGN_MIDDLE,
                          text);
    UtilFont_SetCanvasDirty(canvas);
}

static void UtilSceneOptInfo_FadeIn(void) {
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 1, GX_PLANEMASK_BG0, 8);
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilGraphics_ShowPlanes(1, GX_PLANEMASK_BG0);
    UtilGraphics_ShowPlanes(0, UTIL_SCENE_PLANES);
    UtilMain_SetScene(UtilSceneOptInfo_WaitFadeIn);
}

static void UtilSceneOptInfo_WaitFadeIn(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (UtilEffect_IsActive(0)) {
        return;
    }
    UtilCommon_OpenButton(2);
    UtilMain_SetScene(UtilSceneOptInfo_WaitButtonOpen);
}

static void UtilSceneOptInfo_WaitButtonOpen(void) {
    if (UtilButton_GetSelection() == -2) {
        return;
    }
    UtilButton_Enable();
    UtilMain_SetScene(UtilSceneOptInfo_Update);
}

static void UtilSceneOptInfo_Update(void) {
    UtilSceneOptInfo_UpdateInput();
    UtilSceneOptInfo_UpdateAfterInput();
    UtilSceneOptInfo_HandleSelection();
}

static void UtilSceneOptInfo_UpdateInput(void) {
    if (UtilInput_IsButtonPressed(PAD_BUTTON_B)) {
        UtilButton_SelectIfNone(0);
    }
}

static void UtilSceneOptInfo_UpdateAfterInput(void) {}

static void UtilSceneOptInfo_HandleSelection(void) {
    if (UtilButton_GetSelection() != 0) {
        return;
    }
    UtilSound_Play(7);
    UtilMain_SetScene(UtilSceneOptInfo_StartCloseDelay);
}

static void UtilSceneOptInfo_StartCloseDelay(void) {
    UtilButton_Disable();
    UtilEffect_StartWait(8);
    UtilMain_SetScene(UtilSceneOptInfo_FadeOut);
}

static void UtilSceneOptInfo_FadeOut(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    UtilButton_Close();
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilMain_SetScene(UtilSceneOptInfo_WaitFadeOut);
}

static void UtilSceneOptInfo_WaitFadeOut(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (UtilEffect_IsActive(0)) {
        return;
    }
    if (!UtilButton_IsNotClosing()) {
        return;
    }
    UtilFont_DeleteBgCanvasOfScreen(0);
    UtilComment_Hide();
    UtilGraphics_HidePlanes(1, GX_PLANEMASK_BG0);
    UtilGraphics_HidePlanes(0, UTIL_SCENE_PLANES);
    UtilMain_SetStepButtonModes(0, 1);
    UtilMain_SetScene(UtilSceneOptMenu_Start);
}
