#include <util_private.h>

// Banks that the game used before the utility started
typedef struct SubVramBanks {
    GXVRamBG bg;
    GXVRamOBJ obj;
    GXVRamBGExtPltt bgExtPltt;
    GXVRamOBJExtPltt objExtPltt;
    GXVRamTex tex;
    GXVRamTexPltt texPltt;
    GXVRamClearImage clearImage;
    GXVRamSubBG subBg;
    GXVRamSubOBJ subObj;
    GXVRamSubBGExtPltt subBgExtPltt;
    GXVRamSubOBJExtPltt subObjExtPltt;
    GXVRamARM7 arm7;
    GXVRamLCDC lcdc;
} SubVramBanks; // size: 0x34

static SubVramBanks sSubVramBanks;

static void UtilSub_ClearVram(void);

void UtilSub_SaveVramBanks(void) {
    sSubVramBanks.bg = GX_DisableBankForBG();
    sSubVramBanks.obj = GX_DisableBankForOBJ();
    sSubVramBanks.bgExtPltt = GX_DisableBankForBGExtPltt();
    sSubVramBanks.objExtPltt = GX_DisableBankForOBJExtPltt();
    sSubVramBanks.tex = GX_DisableBankForTex();
    sSubVramBanks.texPltt = GX_DisableBankForTexPltt();
    sSubVramBanks.clearImage = GX_DisableBankForClearImage();
    sSubVramBanks.subBg = GX_DisableBankForSubBG();
    sSubVramBanks.subObj = GX_DisableBankForSubOBJ();
    sSubVramBanks.subBgExtPltt = GX_DisableBankForSubBGExtPltt();
    sSubVramBanks.subObjExtPltt = GX_DisableBankForSubOBJExtPltt();
    sSubVramBanks.arm7 = GX_DisableBankForARM7();
    sSubVramBanks.lcdc = GX_DisableBankForLCDC();
    GX_SetBankForARM7(sSubVramBanks.arm7);
    UtilSub_ClearVram();
}

void UtilSub_RestoreVramBanks(void) {
    GX_DisableBankForBG();
    GX_DisableBankForOBJ();
    GX_DisableBankForSubBG();
    GX_DisableBankForSubOBJ();
    UtilSub_ClearVram();
    GX_SetBankForBG(sSubVramBanks.bg);
    GX_SetBankForOBJ(sSubVramBanks.obj);
    GX_SetBankForBGExtPltt(sSubVramBanks.bgExtPltt);
    GX_SetBankForOBJExtPltt(sSubVramBanks.objExtPltt);
    GX_SetBankForTex(sSubVramBanks.tex);
    GX_SetBankForTexPltt(sSubVramBanks.texPltt);
    GX_SetBankForClearImage(sSubVramBanks.clearImage);
    GX_SetBankForSubBG(sSubVramBanks.subBg);
    GX_SetBankForSubOBJ(sSubVramBanks.subObj);
    GX_SetBankForSubBGExtPltt(sSubVramBanks.subBgExtPltt);
    GX_SetBankForSubOBJExtPltt(sSubVramBanks.subObjExtPltt);
    GX_SetBankForLCDC(sSubVramBanks.lcdc);
    G2_BlendNone();
    G2S_BlendNone();
    G2_SetBG0Offset(0, 0);
    G2_SetBG1Offset(0, 0);
    G2_SetBG2Offset(0, 0);
    G2_SetBG3Offset(0, 0);
    G2S_SetBG0Offset(0, 0);
    G2S_SetBG1Offset(0, 0);
    G2S_SetBG2Offset(0, 0);
    G2S_SetBG3Offset(0, 0);
}

// Clears all of the video memory except the banks of the ARM7
static void UtilSub_ClearVram(void) {
    GX_SetBankForLCDC(GX_VRAM_LCDC_A | GX_VRAM_LCDC_B | GX_VRAM_LCDC_E | GX_VRAM_LCDC_F | GX_VRAM_LCDC_G |
                      GX_VRAM_LCDC_H | GX_VRAM_LCDC_I);
    MI_CpuClearFast((void *)HW_LCDC_VRAM, 0x40000);
    MI_CpuClearFast((void *)(HW_LCDC_VRAM + 0x80000), 0x24000);
    GX_DisableBankForLCDC();
    MI_CpuFillFast((void *)HW_OAM, 0x200, HW_OAM_SIZE);
    MI_CpuClearFast((void *)HW_PLTT, HW_PLTT_SIZE);
    MI_CpuFillFast((void *)HW_DB_OAM, 0x200, HW_DB_OAM_SIZE);
    MI_CpuClearFast((void *)HW_DB_PLTT, HW_DB_PLTT_SIZE);
}

void UtilSub_UpdateLed(void) {
    PMLEDPattern pattern;

    if (PM_GetLEDPattern(&pattern) != PM_RESULT_SUCCESS) {
        return;
    }
    if (pattern != PM_LED_PATTERN_WIRELESS) {
        PMi_SendLEDPatternCommand(PM_LED_PATTERN_WIRELESS);
    }
}

void UtilSub_ResetLed(void) {
    PMi_SendLEDPatternCommand(PM_LED_PATTERN_ON);
}
