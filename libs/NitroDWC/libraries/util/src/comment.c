#include <util_private.h>

static u8 sVisible;

void UtilComment_Init(void) {
    sVisible = FALSE;
}

BOOL UtilComment_Show(int id, int index, int digit) {
    UtilCanvas *canvas;
    const u16 *text;

    if (sVisible) {
        return FALSE;
    }
    UtilCommon_LoadGraphics("char/jtNull.nsc.l", GXS_LoadBG0Scr);
    G2S_SetBG0Offset(0, -110);
    canvas = UtilFont_CreateBgCanvas(1, 0);
    text = UtilMessage_GetTextWithDigit(gUtilMessages, id, index, digit);
    UtilFont_DrawTextRect(canvas, 20, 0, 216, 64, 2, UtilCommon_GetTextAlignment(), text);
    UtilFont_SetCanvasDirty(canvas);
    sVisible = TRUE;
    return TRUE;
}

BOOL UtilComment_Hide(void) {
    if (!sVisible) {
        return FALSE;
    }
    UtilFont_DeleteBgCanvasOfScreen(1);
    sVisible = FALSE;
    return TRUE;
}
