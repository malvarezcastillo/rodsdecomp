#include <util_private.h>

#include <auth/dwc_auth.h>
#include <bm/dwc_bm_init.h>
#include <util/dwc_utility.h>

const char *func_ov062_02165a4c(void);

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

static BOOL func_ov062_02183a74(int language, u32 param);
static void func_ov062_02183af0(void);
static void func_ov062_02183bb8(void);
static void func_ov062_02183e30(void);

int func_ov062_021839cc(void *work, int language, int param) {
    const char *nas;

    sMain.work = work;
    if (!func_ov062_02183a74(language, param)) {
        return DWC_UTIL_RESULT_FAILED;
    }
    nas = func_ov062_02165a4c();
    DWC_Auth_SetCustomNas("https://nas.nintendowifi.net/ac");
    sMain.done = FALSE;
    func_ov062_02183af0();
    func_ov062_02183bb8();
    func_ov062_02193144();
    func_ov062_02183e88(func_ov062_0218475c);
    do {
        func_ov062_02199a6c();
        sMain.scene();
        func_ov062_0219ab30(0);
        func_ov062_0219a0cc();
        func_ov062_0219a998();
        OS_WaitVBlankIntr();
    } while (!sMain.done);
    func_ov062_02183e30();
    DWC_Auth_SetCustomNas(nas);
    return DWC_UTIL_RESULT_SUCCESS;
}

static BOOL func_ov062_02183a74(int language, u32 param) {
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

static void func_ov062_02183af0(void) {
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
    func_ov062_0219a770();
    func_ov062_02199864(sMain.work);
    func_ov062_0219a148();
    func_ov062_0219a9d4();
    func_ov062_02197cec();
    func_ov062_021999b8();
    func_ov062_021989c0();
    work = func_ov062_02199914(DWC_BM_INIT_WORK_SIZE, 32);
    DWC_BM_Init(work);
    func_ov062_02199938(&work);
}

static void func_ov062_02183bb8(void) {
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
    func_ov062_02198cd0();
    func_ov062_0219a2f0();
    func_ov062_0219a484();
    func_ov062_02198164();
    GX_DispOn();
    GXS_DispOn();
    GX_VBlankIntr(TRUE);
}

static void func_ov062_02183e30(void) {
    GX_DispOff();
    GXS_DispOff();
    func_ov062_0219a9c4();
    PM_SetLCDPower(PM_LCD_POWER_ON);
    func_ov062_02199a34();
    func_ov062_0219a1bc();
    func_ov062_02193214();
    func_ov062_02198238();
    func_ov062_0219a3d4();
    func_ov062_02198dd4();
    func_ov062_02198a08();
    func_ov062_02197e9c();
    func_ov062_0219aae8();
    func_ov062_021998a4();
    func_ov062_0219a824();
}

void func_ov062_02183e88(UtilSceneFunc scene) {
    sMain.scene = scene;
}

void func_ov062_02183e98(int step, int buttons) {
    sMain.stepMode = step;
    sMain.buttonMode = buttons;
}

void func_ov062_02183eac(int *step, int *buttons) {
    if (step != NULL) {
        *step = sMain.stepMode;
    }
    if (buttons != NULL) {
        *buttons = sMain.buttonMode;
    }
}

void func_ov062_02183ed4(int arg0, int arg1) {
    sMain.arg0 = arg0;
    sMain.arg1 = arg1;
}

void func_ov062_02183ee8(int *arg0, int *arg1) {
    if (arg0 != NULL) {
        *arg0 = sMain.arg0;
    }
    if (arg1 != NULL) {
        *arg1 = sMain.arg1;
    }
}

u8 func_ov062_02183f10(void) {
    return sMain.language;
}

u32 func_ov062_02183f20(void) {
    return sMain.menu;
}

BOOL func_ov062_02183f38(u32 flags) {
    return (sMain.flags & flags) != 0;
}

void func_ov062_02183f54(void) {
    sMain.done = TRUE;
}

u8 func_ov062_02183f68(void) {
    if (sMain.language == DWC_LANGUAGE_HANGUL) {
        return '8';
    }
    if (sMain.language == DWC_LANGUAGE_ENGLISH && !(sMain.flags & DWC_UTIL_FLAG1_USA)) {
        return '7';
    }
    return sMain.language + '1';
}
