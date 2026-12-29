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

static void func_ov062_0218040c(UtilTask *task, void *arg);

void func_ov062_021802f4(void) {
    sHeadline = func_ov062_02199914(HEADLINE_SIZE, 4);
    func_ov062_0217fec0("char/jbBgHl.ncg.l", GX_LoadBG1Char);
    switch (func_ov062_02183f20()) {
        case DWC_UTIL_FLAG0_TOP:
            func_ov062_0217fec0(sHeadlines[0], GX_LoadBG1Scr);
            break;
        case DWC_UTIL_FLAG0_SETTING:
            func_ov062_0217fec0(sHeadlines[1], GX_LoadBG1Scr);
            break;
    }
}

void func_ov062_0218036c(void) {
    func_ov062_02199938(&sHeadline);
}

void func_ov062_02180380(int index) {
    void *data = func_ov062_02197fe4(func_ov062_0217fe60(sHeadlines[index]), NULL, 4);

    MI_CpuCopyFast(data, sHeadline, HEADLINE_SIZE);
    func_ov062_021980d8(data);
    func_ov062_0219abe0(1, func_ov062_0218040c, NULL, UTIL_TASK_PRIORITY_UI);
}

void func_ov062_021803dc(void) {
    func_ov062_02180380(func_ov062_02192638()->slot + 5);
}

void func_ov062_021803f4(void) {
    func_ov062_02180380(func_ov062_02192638()->slot + 2);
}

static void func_ov062_0218040c(UtilTask *task, void *arg) {
    DC_FlushRange(sHeadline, HEADLINE_SIZE);
    GX_LoadBG1Scr(sHeadline, 0, HEADLINE_SIZE);
    func_ov062_0219ac88(1, task);
}
