#include <util_private.h>

#include <util/dwc_utility.h>

static const char *sMessageFiles[] = {
    "msg/jap.bmg.l", "msg/eng.bmg.l", "msg/fre.bmg.l", "msg/ger.bmg.l",
    "msg/ita.bmg.l", "msg/spa.bmg.l", "msg/kor.bmg.l",
};
UtilMessage *gUtilMessages;

static void UtilSceneInit_FadeIn(void);
static void UtilSceneInit_WaitFadeIn(void);

void UtilSceneInit_Start(void) {
    UtilSetting_Init();
    UtilMessage_Init();
    UtilFocus_Init();
    UtilHeadline_Init();
    UtilComment_Init();
    if (UtilMain_GetLanguage() == DWC_LANGUAGE_ENGLISH && UtilMain_IsFlagSet(DWC_UTIL_FLAG1_USA)) {
        gUtilMessages = UtilMessage_Load("msg/usa.bmg.l");
    } else {
        gUtilMessages = UtilMessage_Load(sMessageFiles[UtilMain_GetLanguage()]);
    }

    UtilCellInfo_Load(1, UtilCommon_GetLocalizedPath("char/jtMain.nce.l"));
    UtilCellInfo_Load(0, UtilCommon_GetLocalizedPath("char/jbMain.nce.l"));
    UtilCommon_LoadGraphics("char/jtBgMain.ncg.l", GXS_LoadBG1Char);
    UtilCommon_LoadGraphics("char/jtBgMain.ncl.l", GXS_LoadBGPltt);
    UtilCommon_LoadGraphics("char/jtObjMain.ncg.l", GXS_LoadOBJ);
    UtilCommon_LoadGraphics("char/xtObjMain.ncl.l", GXS_LoadOBJPltt);
    UtilCommon_LoadGraphics("char/jbBgStep1.ncg.l", GX_LoadBG2Char);
    UtilCommon_LoadGraphics("char/jbBgStep1.ncl.l", GX_LoadBGPltt);
    UtilCommon_LoadGraphics("char/jbObjMain.ncg.l", GX_LoadOBJ);
    UtilCommon_LoadGraphics("char/ybObjMain.ncl.l", GX_LoadOBJPltt);
    switch (UtilMain_GetMenu()) {
        case DWC_UTIL_FLAG0_TOP:
            UtilCommon_LoadGraphics("char/jtTop.nsc.l", GXS_LoadBG1Scr);
            break;
        case DWC_UTIL_FLAG0_SETTING:
            UtilCommon_LoadGraphics("char/jtStep1.nsc.l", GXS_LoadBG1Scr);
            break;
    }

    // The main engine BG1 priority is written twice in the original.
    G2S_SetBG1Priority(3);
    G2_SetBG1Priority(3);
    G2_SetBG1Priority(3);
    UtilGraphics_ShowPlanes(1, GX_PLANEMASK_BG1);
    UtilGraphics_ShowPlanes(0, GX_PLANEMASK_BG1);
    UtilMain_SetScene(UtilSceneInit_FadeIn);
}

static void UtilSceneInit_FadeIn(void) {
    UtilEffect_StartFade(2, 1, GX_PLANEMASK_BG1, 20);
    UtilEffect_StartFade(2, 0, GX_PLANEMASK_BG1, 20);
    UtilMain_SetScene(UtilSceneInit_WaitFadeIn);
}

static void UtilSceneInit_WaitFadeIn(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (UtilEffect_IsActive(0)) {
        return;
    }
    switch (UtilMain_GetMenu()) {
        case DWC_UTIL_FLAG0_TOP:
            UtilMain_SetStepButtonModes(0, 1);
            UtilMain_SetScene(UtilSceneMenu_Start);
            break;
        case DWC_UTIL_FLAG0_SETTING:
            UtilMain_SetStepButtonModes(1, 1);
            UtilMain_SetScene(UtilSceneSetSelectAp_Start);
            break;
    }
}
