#include <util_private.h>

#include <auth/dwc_auth.h>
#include <bm/dwc_bm_init.h>
#include <util/dwc_utility.h>

const char *DWCi_Auth_GetNasUrl(void);

typedef struct UtilMain {
    u8 language;
    u8 done;
    void *work;
    union {
        u32 param;
        struct {
            u32 menu : 4;
            u32 flags : 28;
        };
    };
    UtilSceneFunc scene;
    int stepMode;
    int buttonMode;
    int arg0;
    int arg1;
} UtilMain; // size: 0x20

static UtilMain sMain;

static BOOL UtilMain_SetParam(int language, u32 param);
static void UtilMain_InitSystem(void);
static void UtilMain_InitGraphics(void);
static void UtilMain_Destroy(void);

int DWC_StartUtility(void *work, int language, int param) {
    const char *nas;

    sMain.work = work;
    if (!UtilMain_SetParam(language, param)) {
        return DWC_UTIL_RESULT_FAILED;
    }
    nas = DWCi_Auth_GetNasUrl();
    DWC_Auth_SetCustomNas("https://nas.nintendowifi.net/ac");
    sMain.done = FALSE;
    UtilMain_InitSystem();
    UtilMain_InitGraphics();
    UtilSound_Init();
    UtilMain_SetScene(UtilSceneInit_Start);
    do {
        UtilInput_Update();
        sMain.scene();
        UtilTask_RunList(0);
        UtilInput_UpdateLcdPower();
        UtilSub_UpdateLed();
        OS_WaitVBlankIntr();
    } while (!sMain.done);
    UtilMain_Destroy();
    DWC_Auth_SetCustomNas(nas);
    return DWC_UTIL_RESULT_SUCCESS;
}

static BOOL UtilMain_SetParam(int language, u32 param) {
    u32 flags;

    sMain.language = language;
    sMain.param = param;
    if (language < DWC_LANGUAGE_JAPANESE || language > DWC_LANGUAGE_HANGUL) {
        return FALSE;
    }
    if (sMain.menu > DWC_UTIL_FLAG0_SETTING) {
        return FALSE;
    }
    flags = sMain.flags;
    if (flags & DWC_UTIL_FLAG1_USA) {
        return FALSE;
    }
    if (language != DWC_LANGUAGE_JAPANESE && (flags & DWC_UTIL_FLAG1_RAKU)) {
        return FALSE;
    }
    if (language == DWC_LANGUAGE_JAPANESE && !(flags & DWC_UTIL_FLAG1_RAKU)) {
        return FALSE;
    }
    return TRUE;
}

static void UtilMain_InitSystem(void) {
    void *work;

    OS_DisableIrq();
    GX_DispOff();
    GXS_DispOff();
    if (!OS_IsTickAvailable()) {
        OS_Terminate();
    }
    if (!OS_IsAlarmAvailable()) {
        OS_Terminate();
    }
    GX_VBlankIntr(FALSE);
    FX_Init();
    FS_Init(FS_DMA_NOT_USE);
    TP_Init();
    RTC_Init();
    GX_DispOff();
    GXS_DispOff();
    UtilSub_SaveVramBanks();
    UtilHeap_Init(sMain.work);
    UtilInterrupt_Init();
    UtilTask_Init();
    UtilArchive_Init();
    UtilInput_Init();
    UtilEffect_Init();
    work = UtilHeap_AllocClear(DWC_BM_INIT_WORK_SIZE, 32);
    DWC_BM_Init(work);
    UtilHeap_FreeAndClear(&work);
}

static void UtilMain_InitGraphics(void) {
    GX_VBlankIntr(FALSE);
    GX_SetBankForBG(GX_VRAM_BG_128_A);
    GX_SetBankForOBJ(GX_VRAM_OBJ_128_B);
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_2D);
    GX_SetVisiblePlane(GX_PLANEMASK_NONE);
    GX_SetVisibleWnd(GX_WNDMASK_NONE);
    GX_SetMasterBrightness(0);
    GX_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_128K);
    G2_BG0Mosaic(FALSE);
    G2_BG1Mosaic(FALSE);
    G2_BG2Mosaic(FALSE);
    G2_BG3Mosaic(FALSE);
    G2_SetBG0Offset(0, 0);
    G2_SetBG1Offset(0, 0);
    G2_SetBG2Offset(0, 0);
    G2_SetBG3Offset(0, 0);
    G2_SetBlendBrightness(0x3f, 16);

    GX_SetBankForSubBG(GX_VRAM_SUB_BG_32_H);
    GX_SetBankForSubOBJ(GX_VRAM_SUB_OBJ_16_I);
    GXS_SetGraphicsMode(GX_BGMODE_0);
    GXS_SetVisiblePlane(GX_PLANEMASK_NONE);
    GXS_SetVisibleWnd(GX_WNDMASK_NONE);
    GXS_SetMasterBrightness(0);
    GXS_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
    G2S_BG0Mosaic(FALSE);
    G2S_BG1Mosaic(FALSE);
    G2S_BG2Mosaic(FALSE);
    G2S_BG3Mosaic(FALSE);
    G2S_SetBG0Offset(0, 0);
    G2S_SetBG1Offset(0, 0);
    G2S_SetBG2Offset(0, 0);
    G2S_SetBG3Offset(0, 0);
    G2S_SetBlendBrightness(0x3f, 16);

    G2_SetBG0Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x6000, GX_BG_CHARBASE_0x00000,
                     GX_BG_EXTPLTT_01);
    G2_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x6800, GX_BG_CHARBASE_0x08000,
                     GX_BG_EXTPLTT_01);
    G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x7000, GX_BG_CHARBASE_0x10000);
    G2_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x7800, GX_BG_CHARBASE_0x10000);
    G2S_SetBG0Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x6000, GX_BG_CHARBASE_0x00000,
                      GX_BG_EXTPLTT_01);
    G2S_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x6800, GX_BG_CHARBASE_0x00000,
                      GX_BG_EXTPLTT_01);
    G2S_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x7000, GX_BG_CHARBASE_0x00000);
    G2S_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x7800, GX_BG_CHARBASE_0x00000);
    GX_SetBGScrOffset(GX_BGSCROFFSET_0x00000);
    GX_SetBGCharOffset(GX_BGCHAROFFSET_0x00000);
    GX_SetDispSelect(GX_DISP_SELECT_SUB_MAIN);
    UtilFont_Init();
    UtilObj_Init();
    UtilObjVram_Init();
    UtilCell_Init();
    GX_DispOn();
    GXS_DispOn();
    GX_VBlankIntr(TRUE);
}

static void UtilMain_Destroy(void) {
    GX_DispOff();
    GXS_DispOff();
    UtilSub_ResetLed();
    PM_SetLCDPower(PM_LCD_POWER_ON);
    UtilInput_Destroy();
    UtilInterrupt_Destroy();
    UtilSound_Destroy();
    UtilCell_Destroy();
    UtilObj_Destroy();
    UtilFont_Destroy();
    UtilEffect_Destroy();
    UtilArchive_Destroy();
    UtilTask_Destroy();
    UtilHeap_Destroy();
    UtilSub_RestoreVramBanks();
}

void UtilMain_SetScene(UtilSceneFunc scene) {
    sMain.scene = scene;
}

void UtilMain_SetStepButtonModes(int step, int buttons) {
    sMain.stepMode = step;
    sMain.buttonMode = buttons;
}

void UtilMain_GetStepButtonModes(int *step, int *buttons) {
    if (step != NULL) {
        *step = sMain.stepMode;
    }
    if (buttons != NULL) {
        *buttons = sMain.buttonMode;
    }
}

void UtilMain_SetSceneArgs(int arg0, int arg1) {
    sMain.arg0 = arg0;
    sMain.arg1 = arg1;
}

void UtilMain_GetSceneArgs(int *arg0, int *arg1) {
    if (arg0 != NULL) {
        *arg0 = sMain.arg0;
    }
    if (arg1 != NULL) {
        *arg1 = sMain.arg1;
    }
}

u8 UtilMain_GetLanguage(void) {
    return sMain.language;
}

u32 UtilMain_GetMenu(void) {
    return sMain.menu;
}

BOOL UtilMain_IsFlagSet(u32 flags) {
    return (sMain.flags & flags) != 0;
}

void UtilMain_End(void) {
    sMain.done = TRUE;
}

u8 UtilMain_GetMoveLanguage(void) {
    if (sMain.language == DWC_LANGUAGE_HANGUL) {
        return '8';
    }
    if (sMain.language == DWC_LANGUAGE_ENGLISH && !(sMain.flags & DWC_UTIL_FLAG1_USA)) {
        return '7';
    }
    return sMain.language + '1';
}
