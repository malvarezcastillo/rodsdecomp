#include <util_private.h>

static const char sName[] = "NINTENDO-DS";
static u8 sSuccess;
static UtilAossWork *sAoss;

static void *func_ov062_021839b0(u32 size);
static void func_ov062_021839c0(void *memory);

void func_ov062_021837f0(void) {
    UtilAossName name;

    sAoss = func_ov062_02199914(sizeof(UtilAossWork), 4);
    sSuccess = FALSE;
    MI_CpuClear16(&name, sizeof(name));
    name.type = 0x50;
    name.length = sizeof(sName);
    MI_CpuCopy8(sName, name.name, sizeof(sName));
    sAoss->profileMask = 3;
    sAoss->name = name;
    sAoss->options[0] = 1;
    sAoss->options[1] = -1;
    sAoss->options[2] = 1;
    sAoss->options[3] = -1;
    sAoss->options[4] = -1;
    OS_GetMacAddress(sAoss->mac);
    if (func_ov062_0217b1b8(func_ov062_021839b0, func_ov062_021839c0) != 0) {
        OS_Terminate();
    }
}

void func_ov062_02183900(BOOL save) {
    func_ov062_0217b27c();
    if (save && sAoss->status == 0 && sSuccess == TRUE) {
        func_ov062_02192d2c(&sAoss->config);
    }
    func_ov062_02199938(&sAoss);
}

int func_ov062_02183950(void) {
    if (func_ov062_02178ea4(sAoss) == 0) {
        sSuccess = TRUE;
        return 1;
    }
    if (sAoss->status == 1 || sAoss->status == 3 || sAoss->status == 4 || sAoss->status == 5) {
        return 0;
    }
    return 2;
}

static void *func_ov062_021839b0(u32 size) {
    return func_ov062_02199914(size, 32);
}

static void func_ov062_021839c0(void *memory) {
    func_ov062_0219997c(memory);
}
