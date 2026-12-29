#include <util_private.h>

#include <util/dwc_utility.h>

#define HEADLINE_SIZE (32 * 3 * sizeof(u16))

static const char *sHeadlines[] = {
    "char/jb2HlWiFi.nsc.l",   "char/jb2HlAp.nsc.l",      "char/jb3HlList1.nsc.l", "char/jb3HlList2.nsc.l",
    "char/jb3HlList3.nsc.l",  "char/jb4HlSet1.nsc.l",    "char/jb4HlSet2.nsc.l",  "char/jb4HlSet3.nsc.l",
    "char/jb4HlUsb.nsc.l",    "char/jb4HlSsid.nsc.l",    "char/jb4HlWep.nsc.l",   "char/jb4HlIp.nsc.l",
    "char/jb4HlMask.nsc.l",   "char/jb4HlGateway.nsc.l", "char/jb4HlDns0.nsc.l",  "char/jb4HlDns1.nsc.l",
    "char/jb5HlOption.nsc.l", "char/jb5HlInfo.nsc.l",    "char/jb5HlErase.nsc.l", "char/jb5HlMove.nsc.l",
};
static u16 *sHeadline;

static void UtilHeadline_LoadVBlank(UtilTask *task, void *arg);

void UtilHeadline_Init(void) {
    sHeadline = UtilHeap_AllocClear(HEADLINE_SIZE, 4);
    UtilCommon_LoadGraphics("char/jbBgHl.ncg.l", GX_LoadBG1Char);
    switch (UtilMain_GetMenu()) {
        case DWC_UTIL_FLAG0_TOP:
            UtilCommon_LoadGraphics(sHeadlines[0], GX_LoadBG1Scr);
            break;
        case DWC_UTIL_FLAG0_SETTING:
            UtilCommon_LoadGraphics(sHeadlines[1], GX_LoadBG1Scr);
            break;
    }
}

void UtilHeadline_Destroy(void) {
    UtilHeap_FreeAndClear(&sHeadline);
}

void UtilHeadline_Load(int index) {
    void *data = UtilArchive_LoadFile(UtilCommon_GetLocalizedPath(sHeadlines[index]), NULL, 4);

    MI_CpuCopyFast(data, sHeadline, HEADLINE_SIZE);
    UtilArchive_UnloadFile(data);
    UtilTask_Add(1, UtilHeadline_LoadVBlank, NULL, UTIL_TASK_PRIORITY_UI);
}

void UtilHeadline_LoadSlotSetting(void) {
    UtilHeadline_Load(UtilSetting_GetCurrent()->slot + 5);
}

void UtilHeadline_LoadSlotList(void) {
    UtilHeadline_Load(UtilSetting_GetCurrent()->slot + 2);
}

static void UtilHeadline_LoadVBlank(UtilTask *task, void *arg) {
    DC_FlushRange(sHeadline, HEADLINE_SIZE);
    GX_LoadBG1Scr(sHeadline, 0, HEADLINE_SIZE);
    UtilTask_RemoveLater(1, task);
}
