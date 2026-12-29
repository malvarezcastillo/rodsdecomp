#include <util_private.h>

#include <ac/dwc_ac_private.h>

static void *func_ov062_021907f0(u32 name, s32 size);
static void func_ov062_02190804(u32 name, void *ptr, s32 size);

static const DWCACConfig sConfig = {func_ov062_021907f0, func_ov062_02190804, 3, 1, {0, 0}};
static BOOL sCreated;
static u8 sSuccess;

static void func_ov062_02190454(void);
static void func_ov062_021904fc(void);
static void func_ov062_0219059c(void);
static void func_ov062_02190608(void);
static void func_ov062_0219063c(void);
static void func_ov062_02190650(void);
static void func_ov062_02190654(void);
static void func_ov062_02190658(void);
static void func_ov062_0219065c(void);
static void func_ov062_02190684(void);
static void func_ov062_021906a8(void);
static void func_ov062_0219074c(UtilTask *task, void *arg);

void func_ov062_021903c8(void) {
    int mode;

    sSuccess = FALSE;
    func_ov062_02190454();
    func_ov062_02183ee8(NULL, &mode);
    if (mode == 0) {
        func_ov062_0217fd54(49, -1, 0);
    }
    func_ov062_0217ff00(2);
    if (mode == 0) {
        func_ov062_021803dc();
    }
    func_ov062_0217ff88(44);
    func_ov062_0217f4f4(0);
    func_ov062_021904fc();
    func_ov062_0218044c(0);
    func_ov062_02193240(12);
    func_ov062_02183e88(func_ov062_0219059c);
}

static void func_ov062_02190454(void) {
    func_ov062_0217fec0("char/jbBgStep3.ncg.l", GX_LoadBG2Char);
    func_ov062_0217fec0("char/ybBgStep3.ncl.l", GX_LoadBGPltt);
    func_ov062_0217fec0("char/xb4Multi.nsc.l", GX_LoadBG2Scr);
    G2S_SetBG0Priority(3);
    G2S_SetBG1Priority(3);
    G2_SetBG0Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG2Priority(3);
}

static void func_ov062_021904fc(void) {
    UtilSetting *current = func_ov062_02192638();
    DWCACConfig config;
    int mode;

    MI_CpuCopy32(&sConfig, &config, sizeof(config));
    func_ov062_02183ee8(NULL, &mode);
    if (mode == 2) {
        config.option.connectType = 4;
    } else {
        config.option.connectType = current->slot + 1;
    }
    sCreated = DWC_AC_Create(&config);
    if (sCreated && mode == 0) {
        func_ov062_02161844(current->slot, current);
    }
    func_ov062_0219abe0(0, func_ov062_0219074c, NULL, UTIL_TASK_PRIORITY_UI);
}

static void func_ov062_0219059c(void) {
    int mode;

    func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02199530(0, UTIL_SCENE_PLANES);
    func_ov062_02183ee8(NULL, &mode);
    if (mode == 0) {
        func_ov062_02198a40(UTIL_FADE_FROM_WHITE, 1, GX_PLANEMASK_BG0, 8);
        func_ov062_02199530(1, GX_PLANEMASK_BG0);
    }
    func_ov062_02183e88(func_ov062_02190608);
}

static void func_ov062_02190608(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (func_ov062_02198a1c(0)) {
        return;
    }
    func_ov062_02183e88(func_ov062_0219063c);
}

static void func_ov062_0219063c(void) {
    func_ov062_02190650();
    func_ov062_02190654();
    func_ov062_02190658();
}

static void func_ov062_02190650(void) {}

static void func_ov062_02190654(void) {}

static void func_ov062_02190658(void) {}

static void func_ov062_0219065c(void) {
    func_ov062_02198a40(UTIL_FADE_TO_WHITE, 0, UTIL_SCENE_PLANES, 8);
    func_ov062_02183e88(func_ov062_02190684);
}

static void func_ov062_02190684(void) {
    if (func_ov062_02198a1c(0)) {
        return;
    }
    func_ov062_02183e88(func_ov062_021906a8);
}

static void func_ov062_021906a8(void) {
    UtilPage *pages = func_ov062_02192e3c();

    if (sCreated && !DWC_AC_Destroy()) {
        return;
    }
    MI_CpuCopy8(DWCi_BACKUPlGetWifi(), pages[0].backup.wifiId, DWC_BACKUP_WIFI_ID_SIZE);
    MI_CpuCopy8(DWCi_BACKUPlGetWifi(), pages[1].backup.wifiId, DWC_BACKUP_WIFI_ID_SIZE);
    func_ov062_0217f5c4();
    func_ov062_0219918c(0);
    func_ov062_02199584(0, UTIL_SCENE_PLANES);
    if (!sSuccess) {
        func_ov062_02183e98(0, 1);
        func_ov062_02183e88(func_ov062_0218adb0);
    } else {
        func_ov062_02183e98(0, 1);
        func_ov062_02183e88(func_ov062_02190814);
    }
}

static void func_ov062_0219074c(UtilTask *task, void *arg) {
    int result;
    int error;

    if (sCreated) {
        result = DWC_AC_Process();
        if (!result) {
            return;
        }
    }
    func_ov062_02180504();
    func_ov062_021932a8();
    if (sCreated && result > 0) {
        sSuccess = TRUE;
        func_ov062_02193240(17);
    } else {
        error = sCreated ? DWC_AC_GetStatus() : -50199;
        if (error >= DWC_AC_STATE_ERROR_FATAL) {
            error = -50199;
        }
        func_ov062_0218b3dc(error);
        func_ov062_02193240(18);
    }
    func_ov062_02183e88(func_ov062_0219065c);
    func_ov062_0219ac88(0, task);
}

static void *func_ov062_021907f0(u32 name, s32 size) {
    return func_ov062_02199914(size, 32);
}

static void func_ov062_02190804(u32 name, void *ptr, s32 size) {
    func_ov062_0219997c(ptr);
}
