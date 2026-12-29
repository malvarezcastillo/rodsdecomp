#include <util_private.h>

static void UtilSceneEnd_WaitFadeOut(void);

void UtilSceneEnd_Start(void) {
    UtilEffect_StartFade(3, 1, 0x3f, 20);
    UtilEffect_StartFade(3, 0, 0x3f, 20);
    UtilMain_SetScene(UtilSceneEnd_WaitFadeOut);
}

static void UtilSceneEnd_WaitFadeOut(void) {
    if (UtilEffect_IsActive(1)) {
        return;
    }
    if (UtilEffect_IsActive(0)) {
        return;
    }
    UtilTask_SetListEnabled(0, FALSE);
    UtilTask_SetListEnabled(1, FALSE);
    UtilCellInfo_Unload(1);
    UtilCellInfo_Unload(0);
    UtilHeadline_Destroy();
    UtilFocus_Destroy();
    UtilMessage_Unload(gUtilMessages);
    UtilMessage_Destroy();
    UtilSetting_Destroy();
    UtilMain_End();
}
