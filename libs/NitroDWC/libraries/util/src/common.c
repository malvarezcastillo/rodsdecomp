#include <util_private.h>

#include <string.h>
#include <util/dwc_utility.h>

typedef struct TextBox {
    u16 x, y;
    u16 width, height;
} TextBox;

#define TEXT_LEFT (NNS_G2D_HORIZONTALALIGN_LEFT | NNS_G2D_VERTICALALIGN_MIDDLE)
#define TEXT_CENTER (NNS_G2D_HORIZONTALALIGN_CENTER | NNS_G2D_VERTICALALIGN_MIDDLE)

static const TextBox sCaptionBox = {13, 60, 230, 94};
static const TextBox sMessageBox = {13, 40, 230, 112};
static const UtilPoint sCaptionPositions[] = {{107, 34}, {108, 34}, {124, 34}, {93, 34}, {95, 34}, {125, 34}, {80, 34}};
static const u32 sAlignments[] = {TEXT_CENTER, TEXT_LEFT, TEXT_LEFT, TEXT_LEFT, TEXT_LEFT, TEXT_LEFT, TEXT_LEFT};
static const u8 sLanguageCodes[] = "jefgisk";
static char sPath[64];

const char *func_ov062_0217fe60(const char *path) {
    int language;

    strncpy(sPath, path, sizeof(sPath) - 1);
    if ((u8)path[5] == 'x') {
        return sPath;
    }
    language = func_ov062_02183f10();
    if ((u8)path[5] == 'y' && language != DWC_LANGUAGE_JAPANESE) {
        return sPath;
    }
    sPath[5] = sLanguageCodes[language];
    return sPath;
}

void func_ov062_0217fec0(const char *path, UtilLoadFunc load) {
    u32 size;
    void *data = func_ov062_02197fe4(func_ov062_0217fe60(path), &size, 4);

    DC_FlushRange(data, size);
    load(data, 0, size);
    func_ov062_021980d8(data);
}

void func_ov062_0217ff00(int step) {
    int mode;

    func_ov062_02183eac(&mode, NULL);
    if (mode == 1) {
        func_ov062_021932d4(step);
    } else if (mode == 2) {
        func_ov062_02193868(step);
    }
}

void func_ov062_0217ff50(int type) {
    int mode;

    func_ov062_02183eac(NULL, &mode);
    if (mode == 1) {
        func_ov062_0217f6cc(type);
    }
}

void func_ov062_0217ff88(int id) {
    UtilCanvas *canvas = func_ov062_02198f28(0, 0);
    const u16 *text = func_ov062_0218407c(gUtilMessages, id);

    func_ov062_02199348(canvas, sMessageBox.x, sMessageBox.y, sMessageBox.width, sMessageBox.height, 2,
                        func_ov062_021800b8(), text);
    func_ov062_021994b4(canvas);
}

void func_ov062_0217fffc(const u16 *caption, int id) {
    UtilCanvas *canvas = func_ov062_02198f28(0, 0);
    const u16 *text = func_ov062_0218407c(gUtilMessages, id);

    func_ov062_02199348(canvas, sCaptionBox.x, sCaptionBox.y, sCaptionBox.width, sCaptionBox.height, 2,
                        func_ov062_021800b8(), text);
    func_ov062_021991b0(canvas, sCaptionPositions[func_ov062_02183f10()].x, sCaptionPositions[func_ov062_02183f10()].y,
                        2, NNS_G2D_VERTICALORIGIN_TOP | NNS_G2D_HORIZONTALORIGIN_LEFT | NNS_G2D_HORIZONTALALIGN_LEFT,
                        caption);
    func_ov062_021994b4(canvas);
}

u32 func_ov062_021800b8(void) {
    return sAlignments[func_ov062_02183f10()];
}
