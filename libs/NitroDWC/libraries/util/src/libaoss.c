#include <util_private.h>

static const char sName[] = "NINTENDO-DS";
static u8 sSuccess;
static UtilAossWork *sAoss;

static void *UtilLibAoss_Alloc(u32 size);
static void UtilLibAoss_Free(void *memory);

void UtilLibAoss_Init(void) {
    UtilAossName name;

    sAoss = UtilHeap_AllocClear(sizeof(UtilAossWork), 4);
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
    if (UtilAossLink_Init(UtilLibAoss_Alloc, UtilLibAoss_Free) != 0) {
        OS_Terminate();
    }
}

void UtilLibAoss_Destroy(BOOL save) {
    UtilAossLink_Destroy();
    if (save && sAoss->status == 0 && sSuccess == TRUE) {
        UtilSetting_SaveAoss(&sAoss->config);
    }
    UtilHeap_FreeAndClear(&sAoss);
}

int UtilLibAoss_Run(void) {
    if (UtilAoss_Run(sAoss) == 0) {
        sSuccess = TRUE;
        return 1;
    }
    if (sAoss->status == 1 || sAoss->status == 3 || sAoss->status == 4 || sAoss->status == 5) {
        return 0;
    }
    return 2;
}

static void *UtilLibAoss_Alloc(u32 size) {
    return UtilHeap_AllocClear(size, 32);
}

static void UtilLibAoss_Free(void *memory) {
    UtilHeap_Free(memory);
}
