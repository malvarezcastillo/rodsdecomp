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

const char *UtilCommon_GetLocalizedPath(const char *path) {
    int language;

    strncpy(sPath, path, sizeof(sPath) - 1);
    if ((u8)path[5] == 'x') {
        return sPath;
    }
    language = UtilMain_GetLanguage();
    if ((u8)path[5] == 'y' && language != DWC_LANGUAGE_JAPANESE) {
        return sPath;
    }
    sPath[5] = sLanguageCodes[language];
    return sPath;
}

void UtilCommon_LoadGraphics(const char *path, UtilLoadFunc load) {
    u32 size;
    void *data = UtilArchive_LoadFile(UtilCommon_GetLocalizedPath(path), &size, 4);

    DC_FlushRange(data, size);
    load(data, 0, size);
    UtilArchive_UnloadFile(data);
}

void UtilCommon_ShowStep(int step) {
    int mode;

    UtilMain_GetStepButtonModes(&mode, NULL);
    if (mode == 1) {
        UtilStep_Open(step);
    } else if (mode == 2) {
        UtilStep_Change(step);
    }
}

void UtilCommon_OpenButton(int type) {
    int mode;

    UtilMain_GetStepButtonModes(NULL, &mode);
    if (mode == 1) {
        UtilButton_Open(type);
    }
}

void UtilCommon_DrawMessage(int id) {
    UtilCanvas *canvas = UtilFont_CreateBgCanvas(0, 0);
    const u16 *text = UtilMessage_GetText(gUtilMessages, id);

    UtilFont_DrawTextRect(canvas, sMessageBox.x, sMessageBox.y, sMessageBox.width, sMessageBox.height, 2,
                          UtilCommon_GetTextAlignment(), text);
    UtilFont_SetCanvasDirty(canvas);
}

void UtilCommon_DrawMessageWithCaption(const u16 *caption, int id) {
    UtilCanvas *canvas = UtilFont_CreateBgCanvas(0, 0);
    const u16 *text = UtilMessage_GetText(gUtilMessages, id);

    UtilFont_DrawTextRect(canvas, sCaptionBox.x, sCaptionBox.y, sCaptionBox.width, sCaptionBox.height, 2,
                          UtilCommon_GetTextAlignment(), text);
    UtilFont_DrawText(canvas, sCaptionPositions[UtilMain_GetLanguage()].x, sCaptionPositions[UtilMain_GetLanguage()].y,
                      2, NNS_G2D_VERTICALORIGIN_TOP | NNS_G2D_HORIZONTALORIGIN_LEFT | NNS_G2D_HORIZONTALALIGN_LEFT,
                      caption);
    UtilFont_SetCanvasDirty(canvas);
}

u32 UtilCommon_GetTextAlignment(void) {
    return sAlignments[UtilMain_GetLanguage()];
}
