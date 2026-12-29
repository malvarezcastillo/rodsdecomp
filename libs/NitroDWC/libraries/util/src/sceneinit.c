#include <util_private.h>

#include <util/dwc_utility.h>

static const char *sMessageFiles[] = {
    "msg/jap.bmg.l", "msg/eng.bmg.l", "msg/fre.bmg.l", "msg/ger.bmg.l",
    "msg/ita.bmg.l", "msg/spa.bmg.l", "msg/kor.bmg.l",
};
UtilMessage *gUtilMessages;

static void func_ov062_0218493c(void);
static void func_ov062_02184978(void);

void func_ov062_0218475c(void) {
    func_ov062_021925e0();
    func_ov062_02183fa8();
    func_ov062_021800d0();
    func_ov062_021802f4();
    func_ov062_0217fd40();
    if (func_ov062_02183f10() == DWC_LANGUAGE_ENGLISH && func_ov062_02183f38(DWC_UTIL_FLAG1_USA)) {
        gUtilMessages = func_ov062_02183ff8("msg/usa.bmg.l");
    } else {
        gUtilMessages = func_ov062_02183ff8(sMessageFiles[func_ov062_02183f10()]);
    }

    func_ov062_02198720(1, func_ov062_0217fe60("char/jtMain.nce.l"));
    func_ov062_02198720(0, func_ov062_0217fe60("char/jbMain.nce.l"));
    func_ov062_0217fec0("char/jtBgMain.ncg.l", GXS_LoadBG1Char);
    func_ov062_0217fec0("char/jtBgMain.ncl.l", GXS_LoadBGPltt);
    func_ov062_0217fec0("char/jtObjMain.ncg.l", GXS_LoadOBJ);
    func_ov062_0217fec0("char/xtObjMain.ncl.l", GXS_LoadOBJPltt);
    func_ov062_0217fec0("char/jbBgStep1.ncg.l", GX_LoadBG2Char);
    func_ov062_0217fec0("char/jbBgStep1.ncl.l", GX_LoadBGPltt);
    func_ov062_0217fec0("char/jbObjMain.ncg.l", GX_LoadOBJ);
    func_ov062_0217fec0("char/ybObjMain.ncl.l", GX_LoadOBJPltt);
    switch (func_ov062_02183f20()) {
        case DWC_UTIL_FLAG0_TOP:
            func_ov062_0217fec0("char/jtTop.nsc.l", GXS_LoadBG1Scr);
            break;
        case DWC_UTIL_FLAG0_SETTING:
            func_ov062_0217fec0("char/jtStep1.nsc.l", GXS_LoadBG1Scr);
            break;
    }

    // The main engine BG1 priority is written twice in the original.
    G2S_SetBG1Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG1Priority(3);
    func_ov062_02199530(1, GX_PLANEMASK_BG1);
    func_ov062_02199530(0, GX_PLANEMASK_BG1);
    func_ov062_02183e88(func_ov062_0218493c);
}

static void func_ov062_0218493c(void) {
    func_ov062_02198a40(2, 1, GX_PLANEMASK_BG1, 20);
    func_ov062_02198a40(2, 0, GX_PLANEMASK_BG1, 20);
    func_ov062_02183e88(func_ov062_02184978);
}

static void func_ov062_02184978(void) {
    if (func_ov062_02198a1c(1)) {
        return;
    }
    if (func_ov062_02198a1c(0)) {
        return;
    }
    switch (func_ov062_02183f20()) {
        case DWC_UTIL_FLAG0_TOP:
            func_ov062_02183e98(0, 1);
            func_ov062_02183e88(func_ov062_021849ec);
            break;
        case DWC_UTIL_FLAG0_SETTING:
            func_ov062_02183e98(1, 1);
            func_ov062_02183e88(func_ov062_0218eed0);
            break;
    }
}
