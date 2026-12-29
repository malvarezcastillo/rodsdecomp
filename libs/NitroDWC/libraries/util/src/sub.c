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

static SubVramBanks data_ov062_021d2694;

static void func_ov062_0219a914(void);

void func_ov062_0219a770(void) {
    data_ov062_021d2694.bg = GX_DisableBankForBG();
    data_ov062_021d2694.obj = GX_DisableBankForOBJ();
    data_ov062_021d2694.bgExtPltt = GX_DisableBankForBGExtPltt();
    data_ov062_021d2694.objExtPltt = GX_DisableBankForOBJExtPltt();
    data_ov062_021d2694.tex = GX_DisableBankForTex();
    data_ov062_021d2694.texPltt = GX_DisableBankForTexPltt();
    data_ov062_021d2694.clearImage = GX_DisableBankForClearImage();
    data_ov062_021d2694.subBg = GX_DisableBankForSubBG();
    data_ov062_021d2694.subObj = GX_DisableBankForSubOBJ();
    data_ov062_021d2694.subBgExtPltt = GX_DisableBankForSubBGExtPltt();
    data_ov062_021d2694.subObjExtPltt = GX_DisableBankForSubOBJExtPltt();
    data_ov062_021d2694.arm7 = GX_DisableBankForARM7();
    data_ov062_021d2694.lcdc = GX_DisableBankForLCDC();
    GX_SetBankForARM7(data_ov062_021d2694.arm7);
    func_ov062_0219a914();
}

void func_ov062_0219a824(void) {
    GX_DisableBankForBG();
    GX_DisableBankForOBJ();
    GX_DisableBankForSubBG();
    GX_DisableBankForSubOBJ();
    func_ov062_0219a914();
    GX_SetBankForBG(data_ov062_021d2694.bg);
    GX_SetBankForOBJ(data_ov062_021d2694.obj);
    GX_SetBankForBGExtPltt(data_ov062_021d2694.bgExtPltt);
    GX_SetBankForOBJExtPltt(data_ov062_021d2694.objExtPltt);
    GX_SetBankForTex(data_ov062_021d2694.tex);
    GX_SetBankForTexPltt(data_ov062_021d2694.texPltt);
    GX_SetBankForClearImage(data_ov062_021d2694.clearImage);
    GX_SetBankForSubBG(data_ov062_021d2694.subBg);
    GX_SetBankForSubOBJ(data_ov062_021d2694.subObj);
    GX_SetBankForSubBGExtPltt(data_ov062_021d2694.subBgExtPltt);
    GX_SetBankForSubOBJExtPltt(data_ov062_021d2694.subObjExtPltt);
    GX_SetBankForLCDC(data_ov062_021d2694.lcdc);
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
static void func_ov062_0219a914(void) {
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

void func_ov062_0219a998(void) {
    PMLEDPattern pattern;

    if (PM_GetLEDPattern(&pattern) != PM_RESULT_SUCCESS) {
        return;
    }
    if (pattern != PM_LED_PATTERN_WIRELESS) {
        PMi_SendLEDPatternCommand(PM_LED_PATTERN_WIRELESS);
    }
}

void func_ov062_0219a9c4(void) {
    PMi_SendLEDPatternCommand(PM_LED_PATTERN_ON);
}
