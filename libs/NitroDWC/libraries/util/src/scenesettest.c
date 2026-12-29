#include <util_private.h>

#include <ac/dwc_ac_private.h>

static void *UtilSceneSetTest_Alloc(u32 name, s32 size);
static void UtilSceneSetTest_Free(u32 name, void *ptr, s32 size);

static const DWCACConfig sConfig = {UtilSceneSetTest_Alloc, UtilSceneSetTest_Free, 3, 1, {0, 0}};
static BOOL sCreated;
static u8 sSuccess;

static void UtilSceneSetTest_LoadGraphics(void);
static void UtilSceneSetTest_StartTest(void);
static void UtilSceneSetTest_FadeIn(void);
static void UtilSceneSetTest_WaitFadeIn(void);
static void UtilSceneSetTest_Update(void);
static void UtilSceneSetTest_UpdateInput(void);
static void UtilSceneSetTest_UpdateAfterInput(void);
static void UtilSceneSetTest_HandleSelection(void);
static void UtilSceneSetTest_FadeOut(void);
static void UtilSceneSetTest_WaitFadeOut(void);
static void UtilSceneSetTest_End(void);
static void UtilSceneSetTest_UpdateTest(UtilTask *task, void *arg);

void UtilSceneSetTest_Start(void) {
    int mode;

    sSuccess = FALSE;
    UtilSceneSetTest_LoadGraphics();
    UtilMain_GetSceneArgs(NULL, &mode);
    if (mode == 0) {
        UtilComment_Show(49, -1, 0);
    }
    UtilCommon_ShowStep(2);
    if (mode == 0) {
        UtilHeadline_LoadSlotSetting();
    }
    UtilCommon_DrawMessage(44);
    UtilAnime_Create(0);
    UtilSceneSetTest_StartTest();
    UtilIcon_Create(0);
    UtilSound_Play(12);
    UtilMain_SetScene(UtilSceneSetTest_FadeIn);
}

static void UtilSceneSetTest_LoadGraphics(void) {
    UtilCommon_LoadGraphics("char/jbBgStep3.ncg.l", GX_LoadBG2Char);
    UtilCommon_LoadGraphics("char/ybBgStep3.ncl.l", GX_LoadBGPltt);
    UtilCommon_LoadGraphics("char/xb4Multi.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void UtilSceneSetTest_StartTest(void) {
    UtilSetting *current = UtilSetting_GetCurrent();
    DWCACConfig config;
    int mode;

    MI_CpuCopy32(&sConfig, &config, sizeof(config));
    UtilMain_GetSceneArgs(NULL, &mode);
    if (mode == 2) {
        config.option.connectType = 4;
    } else {
        config.option.connectType = current->slot + 1;
    }
    sCreated = DWC_AC_Create(&config);
    if (sCreated && mode == 0) {
        DWCi_AC_SetConfig(current->slot, current);
    }
    UtilTask_Add(0, UtilSceneSetTest_UpdateTest, NULL, UTIL_TASK_PRIORITY_UI);
}

static void UtilSceneSetTest_FadeIn(void) {
    int mode;

    UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilGraphics_ShowPlanes(0, UTIL_SCENE_PLANES);
    UtilMain_GetSceneArgs(NULL, &mode);
    if (mode == 0) {
        UtilEffect_StartFade(UTIL_FADE_FROM_WHITE, 1, GX_PLANEMASK_BG0, 8);
        UtilGraphics_ShowPlanes(1, GX_PLANEMASK_BG0);
    }
    UtilMain_SetScene(UtilSceneSetTest_WaitFadeIn);
}

static void UtilSceneSetTest_WaitFadeIn(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (UtilEffect_IsActive(0)) {
        return;
    }
    UtilMain_SetScene(UtilSceneSetTest_Update);
}

static void UtilSceneSetTest_Update(void) {
    UtilSceneSetTest_UpdateInput();
    UtilSceneSetTest_UpdateAfterInput();
    UtilSceneSetTest_HandleSelection();
}

static void UtilSceneSetTest_UpdateInput(void) {}

static void UtilSceneSetTest_UpdateAfterInput(void) {}

static void UtilSceneSetTest_HandleSelection(void) {}

static void UtilSceneSetTest_FadeOut(void) {
    UtilEffect_StartFade(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    UtilMain_SetScene(UtilSceneSetTest_WaitFadeOut);
}

static void UtilSceneSetTest_WaitFadeOut(void) {
    if (UtilEffect_IsActive(0)) {
        return;
    }
    UtilMain_SetScene(UtilSceneSetTest_End);
}

static void UtilSceneSetTest_End(void) {
    UtilPage *pages = UtilSetting_GetPages();

    if (sCreated && !DWC_AC_Destroy()) {
        return;
    }
    MI_CpuCopy8(DWCi_BACKUPlGetWifi(), pages[0].backup.wifiId, DWC_BACKUP_WIFI_ID_SIZE);
    MI_CpuCopy8(DWCi_BACKUPlGetWifi(), pages[1].backup.wifiId, DWC_BACKUP_WIFI_ID_SIZE);
    UtilAnime_Delete();
    UtilFont_DeleteBgCanvasOfScreen(0);
    UtilGraphics_HidePlanes(0, UTIL_SCENE_PLANES);
    if (!sSuccess) {
        UtilMain_SetStepButtonModes(0, 1);
        UtilMain_SetScene(UtilSceneSetError_Start);
    } else {
        UtilMain_SetStepButtonModes(0, 1);
        UtilMain_SetScene(UtilSceneSetTestComplete_Start);
    }
}

static void UtilSceneSetTest_UpdateTest(UtilTask *task, void *arg) {
    int result;
    int error;

    if (sCreated) {
        result = DWC_AC_Process();
        if (!result) {
            return;
        }
    }
    UtilIcon_Delete();
    UtilSound_Stop();
    if (sCreated && result > 0) {
        sSuccess = TRUE;
        UtilSound_Play(17);
    } else {
        error = sCreated ? DWC_AC_GetStatus() : -50199;
        if (error >= DWC_AC_STATE_ERROR_FATAL) {
            error = -50199;
        }
        UtilSceneSetError_SetError(error);
        UtilSound_Play(18);
    }
    UtilMain_SetScene(UtilSceneSetTest_FadeOut);
    UtilTask_RemoveLater(0, task);
}

static void *UtilSceneSetTest_Alloc(u32 name, s32 size) {
    return UtilHeap_AllocClear(size, 32);
}

static void UtilSceneSetTest_Free(u32 name, void *ptr, s32 size) {
    UtilHeap_Free(ptr);
}
