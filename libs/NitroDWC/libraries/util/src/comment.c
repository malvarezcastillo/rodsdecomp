#include <util_private.h>

static u8 sVisible;

void func_ov062_0217fd40(void) {
    sVisible = FALSE;
}

BOOL func_ov062_0217fd54(int id, int index, int digit) {
    UtilCanvas *canvas;
    const u16 *text;

    if (sVisible) {
        return FALSE;
    }
    func_ov062_0217fec0("char/jtNull.nsc.l", GXS_LoadBG0Scr);
    G2S_SetBG0Offset(0, -110);
    canvas = func_ov062_02198f28(1, 0);
    text = func_ov062_02184094(gUtilMessages, id, index, digit);
    func_ov062_02199348(canvas, 20, 0, 216, 64, 2, func_ov062_021800b8(), text);
    func_ov062_021994b4(canvas);
    sVisible = TRUE;
    return TRUE;
}

BOOL func_ov062_0217fe28(void) {
    if (!sVisible) {
        return FALSE;
    }
    func_ov062_0219918c(1);
    sVisible = FALSE;
    return TRUE;
}
