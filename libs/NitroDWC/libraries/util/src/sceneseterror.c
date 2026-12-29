#include <util_private.h>

static const u8 sFonts[] = {0, 1, 1, 1, 1, 1, 0};

static const struct {
    u16 x, y, width, height;
} sBox = {13, 60, 230, 94};

static const UtilPoint sPositions[] = {{98, 34}, {98, 34}, {61, 34}, {101, 34}, {108, 34}, {52, 34}, {78, 34}};
static int sError;

static void UtilSceneSetError_LoadGraphics(void);
static void UtilSceneSetError_DrawError(void);
static void UtilSceneSetError_FadeIn(void);
static void UtilSceneSetError_WaitFadeIn(void);
static void UtilSceneSetError_WaitButtonOpen(void);
static void UtilSceneSetError_Update(void);
static void UtilSceneSetError_UpdateInput(void);
static void UtilSceneSetError_UpdateAfterInput(void);
static void UtilSceneSetError_HandleSelection(void);
static void UtilSceneSetError_StartCloseDelay(void);
static void UtilSceneSetError_FadeOut(void);
static void UtilSceneSetError_WaitFadeOut(void);

void UtilSceneSetError_Start(void) {
    UtilSceneSetError_LoadGraphics();
    UtilSceneSetError_DrawError();
    UtilMain_SetScene(UtilSceneSetError_FadeIn);
}

static void UtilSceneSetError_LoadGraphics(void) {
    UtilCommon_LoadGraphics("char/jb4Error.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void UtilSceneSetError_DrawError(void) {
    const u16 *text;
    UtilCanvas *canvas;
    int message;
    int x, y;
    u16 number[8];
    int mode;
    u8 ascii[8];

    UtilMain_GetSceneArgs(NULL, &mode);
    if (sError >= -20099) {
        message = 0;
    } else if (sError >= -20100) {
        message = 2;
    } else if (sError >= -20101) {
        message = 19;
    } else if (sError >= -20107) {
        message = 2;
    } else if (sError >= -20108) {
        message = 18;
    } else if (sError >= -20109) {
        message = 2;
    } else if (sError >= -20110) {
        message = 3;
    } else if (sError >= -20999) {
        message = 2;
    } else if (sError >= -22999) {
        message = 0;
    } else if (sError >= -23999) {
        message = 19;
    } else if (sError >= -49999) {
        message = 0;
    } else if (sError >= -50002) {
        message = 7;
    } else if (sError >= -50003) {
        message = 5;
    } else if (sError >= -50098) {
        message = 0;
    } else if (sError >= -50099) {
        message = mode == 2 ? 5 : 7;
    } else if (sError >= -51098) {
        message = 0;
    } else if (sError >= -51099) {
        message = mode == 2 ? 5 : 8;
    } else if (sError >= -51102) {
        message = 9;
    } else if (sError >= -51103) {
        message = 5;
    } else if (sError >= -51199) {
        message = 0;
    } else if (sError >= -51299) {
        message = 20;
    } else if (sError >= -51302) {
        message = 21;
    } else if (sError >= -51303) {
        message = 4;
    } else if (sError >= -51999) {
        message = 0;
    } else if (sError >= -52002) {
        message = 10;
    } else if (sError >= -52003) {
        message = 22;
    } else if (sError >= -52099) {
        message = 0;
    } else if (sError >= -52103) {
        message = 11;
    } else if (sError >= -52199) {
        message = 0;
    } else if (sError >= -52203) {
        message = 11;
    } else if (sError >= -52299) {
        message = 0;
    } else if (sError >= -52399) {
        message = 2;
    } else if (sError >= -52999) {
        message = 0;
    } else if (sError >= -53299) {
        message = 2;
    } else {
        message = 0;
    }

    canvas = UtilFont_CreateBgCanvas(0, sFonts[UtilMain_GetLanguage()]);
    text = UtilMessage_GetText(gUtilMessages, message);
    OS_SNPrintf((char *)ascii, sizeof(ascii), "%d", -sError);
    UtilStr_CopyToUtf16(number, ascii, 8);
    y = sPositions[UtilMain_GetLanguage()].y;
    x = sPositions[UtilMain_GetLanguage()].x;
    UtilFont_DrawTextFixedWidth(canvas, x, y, 2, 10, number, 0);
    if (message) {
        UtilFont_DrawTextRect(canvas, sBox.x, sBox.y, sBox.width, sBox.height, 2, UtilCommon_GetTextAlignment(), text);
    }
    UtilFont_SetCanvasDirty(canvas);
}

static void UtilSceneSetError_FadeIn(void) {
    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilGraphics_ShowPlanes(0, UTIL_SCENE_PLANES);
    UtilMain_SetScene(UtilSceneSetError_WaitFadeIn);
}

static void UtilSceneSetError_WaitFadeIn(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (UtilEffect_IsActive(0)) {
        return;
    }
    UtilCommon_OpenButton(4);
    UtilMain_SetScene(UtilSceneSetError_WaitButtonOpen);
}

static void UtilSceneSetError_WaitButtonOpen(void) {
    if (UtilButton_GetSelection() == -2) {
        return;
    }
    UtilButton_Enable();
    UtilMain_SetScene(UtilSceneSetError_Update);
}

static void UtilSceneSetError_Update(void) {
    UtilSceneSetError_UpdateInput();
    UtilSceneSetError_UpdateAfterInput();
    UtilSceneSetError_HandleSelection();
}

static void UtilSceneSetError_UpdateInput(void) {
    if (UtilInput_IsButtonPressed(PAD_BUTTON_A)) {
        UtilButton_SelectIfNone(0);
    }
}

static void UtilSceneSetError_UpdateAfterInput(void) {}

static void UtilSceneSetError_HandleSelection(void) {
    if (UtilButton_GetSelection() != 0) {
        return;
    }
    UtilSound_Play(6);
    UtilMain_SetScene(UtilSceneSetError_StartCloseDelay);
}

static void UtilSceneSetError_StartCloseDelay(void) {
    UtilButton_Disable();
    UtilEffect_StartWait(8);
    UtilMain_SetScene(UtilSceneSetError_FadeOut);
}

static void UtilSceneSetError_FadeOut(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    UtilButton_Close();
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 1, GX_PLANEMASK_BG0, 8);
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilMain_SetScene(UtilSceneSetError_WaitFadeOut);
}

static void UtilSceneSetError_WaitFadeOut(void) {
    int mode;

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
    UtilMain_GetSceneArgs(NULL, &mode);
    if (mode != 0) {
        UtilMain_SetStepButtonModes(2, 1);
        UtilMain_SetScene(UtilSceneSetSelectAp_Start);
    } else {
        UtilMain_SetStepButtonModes(2, 0);
        UtilMain_SetSceneArgs(0, 0);
        UtilSceneSetList_SetManual(FALSE);
        UtilMain_SetScene(UtilSceneSetList_Start);
    }
}

void UtilSceneSetError_SetError(int error) {
    sError = error;
}
