#include <util_private.h>

static UtilRakuStatus *sStatus;

static void func_ov062_02184678(const UtilRakuStatus *status);
static void *func_ov062_02184690(u32 size);
static void func_ov062_021846a0(void *memory);

void func_ov062_02184500(void) {
    sStatus = func_ov062_02199914(sizeof(UtilRakuStatus), -4);
    if (func_ov062_0217f310(15, 64, func_ov062_02184678, func_ov062_02184690, func_ov062_021846a0, 0x800) != 1) {
        OS_Terminate();
    }
    OS_Sleep(10);
}

void func_ov062_0218456c(void) {
    if (func_ov062_0217f3f8() != 1) {
        OS_Terminate();
    }
    func_ov062_02199938(&sStatus);
}

int func_ov062_02184590(void) {
    UtilRakuConfig config;

    // The setup callback reports states 0 through 7. The original has no default path.
    switch (sStatus->state) {
        case 0:
        case 1:
        case 3:
        case 5:
            return 0;
        case 2:
            return 1;
        case 4:
            return 2;
        case 6:
            if (func_ov062_0217f4c4(&config) != 1) {
                OS_Terminate();
            }
            if (config.wepMode >= 0 && config.wepMode <= WM_WEPMODE_128BIT && config.keyIndex == 1) {
                return 3;
            }
            return 5;
        case 7:
            return 4;
    }
}

void func_ov062_0218464c(void) {
    UtilRakuConfig config;

    if (func_ov062_0217f4c4(&config) != 1) {
        OS_Terminate();
    }
    func_ov062_02192c18(&config);
}

static void func_ov062_02184678(const UtilRakuStatus *status) {
    *sStatus = *status;
}

static void *func_ov062_02184690(u32 size) {
    return func_ov062_02199914(size, 32);
}

static void func_ov062_021846a0(void *memory) {
    func_ov062_0219997c(memory);
}
