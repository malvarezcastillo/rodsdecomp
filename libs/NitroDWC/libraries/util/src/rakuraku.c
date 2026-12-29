#include <util_private.h>

static UtilRakuStatus *sStatus;

static void UtilRaku_StatusCallback(const UtilRakuStatus *status);
static void *UtilRaku_Alloc(u32 size);
static void UtilRaku_Free(void *memory);

void UtilRaku_Init(void) {
    sStatus = UtilHeap_AllocClear(sizeof(UtilRakuStatus), -4);
    if (UtilAterm_Init(15, 64, UtilRaku_StatusCallback, UtilRaku_Alloc, UtilRaku_Free, 0x800) != 1) {
        OS_Terminate();
    }
    OS_Sleep(10);
}

void UtilRaku_Destroy(void) {
    if (UtilAterm_Destroy() != 1) {
        OS_Terminate();
    }
    UtilHeap_FreeAndClear(&sStatus);
}

int UtilRaku_GetState(void) {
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
            if (UtilAterm_GetResult(&config) != 1) {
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

void UtilRaku_SaveResult(void) {
    UtilRakuConfig config;

    if (UtilAterm_GetResult(&config) != 1) {
        OS_Terminate();
    }
    UtilSetting_SaveRaku(&config);
}

static void UtilRaku_StatusCallback(const UtilRakuStatus *status) {
    *sStatus = *status;
}

static void *UtilRaku_Alloc(u32 size) {
    return UtilHeap_AllocClear(size, 32);
}

static void UtilRaku_Free(void *memory) {
    UtilHeap_Free(memory);
}
