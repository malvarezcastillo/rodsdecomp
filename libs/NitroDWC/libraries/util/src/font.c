#include <util_private.h>
#include <util/dwc_utility.h>

#define FONT_COUNT 2
#define OBJ_CANVAS_MAX 32

typedef struct FontWork {
    NNSG2dFont fonts[FONT_COUNT];
    UtilCanvas obj[OBJ_CANVAS_MAX];
    UtilCanvas bg[UTIL_SCREEN_MAX];
    UtilDeque *freeCanvases;
    void *files[FONT_COUNT];
    u8 dirty[UTIL_SCREEN_MAX];
} FontWork; // size: 0x680

static const char *sFonts[FONT_COUNT] = {"msg/lc_m.NFTR.l", "msg/lc_s.NFTR.l"};
static const char *sHangulFonts[FONT_COUNT] = {"msg/kc_m.NFTR.l", "msg/lc_s.NFTR.l"};
static const UtilPoint sSize[UTIL_SCREEN_MAX] = {{32, 24}, {32, 12}};
static const u16 sCharNo[UTIL_SCREEN_MAX] = {0, 384};
static FontWork *sWork;

static void func_ov062_021990a0(UtilTask *task, void *arg);

void func_ov062_02198cd0(void) {
    int i;

    sWork = func_ov062_02199914(sizeof(FontWork), 4);
    sWork->freeCanvases = func_ov062_021988b4(OBJ_CANVAS_MAX, sWork->obj, sizeof(UtilCanvas));
    if (func_ov062_02183f10() == DWC_LANGUAGE_HANGUL) {
        for (i = 0; i < FONT_COUNT; i++) {
            sWork->files[i] = func_ov062_02197fe4(sHangulFonts[i], NULL, 4);
            NNS_G2dFontInitUTF16(&sWork->fonts[i], sWork->files[i]);
        }
    } else {
        for (i = 0; i < FONT_COUNT; i++) {
            sWork->files[i] = func_ov062_02197fe4(sFonts[i], NULL, 4);
            NNS_G2dFontInitUTF16(&sWork->fonts[i], sWork->files[i]);
        }
    }
}

void func_ov062_02198dd4(void) {
    int i;

    for (i = 0; i < FONT_COUNT; i++) {
        func_ov062_021980d8(sWork->files[i]);
    }
    func_ov062_021988f4(sWork->freeCanvases);
    func_ov062_02199938(&sWork);
}

// OBJ canvases draw directly into character memory.
UtilCanvas *func_ov062_02198e20(int screen, int width, int height, BOOL front, int *objCount, int font) {
    UtilCanvas *canvas = func_ov062_02198968(sWork->freeCanvases);
    int offset;
    u8 *base;

    canvas->width = width;
    canvas->height = height;
    canvas->vram = func_ov062_0219a544(screen, width * height, front, &offset);
    canvas->offset = offset;
    *objCount = NNS_G2dCalcRequiredOBJ1D(width, height);
    base = screen == 1 ? G2S_GetOBJCharPtr() : G2_GetOBJCharPtr();
    base += offset * 128;
    NNS_G2dCharCanvasInitForOBJ1D(&canvas->canvas, base, width, height, 4);
    NNS_G2dCharCanvasClear(&canvas->canvas, 0);
    NNS_G2dTextCanvasInit(&canvas->text, &canvas->canvas, &sWork->fonts[font], 1, 1);
    return canvas;
}

void func_ov062_02198efc(UtilCanvas *canvas) {
    func_ov062_0219a6bc(canvas->vram);
    func_ov062_02198910(sWork->freeCanvases, canvas);
}

// BG canvases have a buffer that is copied during V-blank.
UtilCanvas *func_ov062_02198f28(int screen, int font) {
    UtilCanvas *canvas = &sWork->bg[screen];
    int height = sSize[screen].y;
    int width = sSize[screen].x;
    void *map;

    canvas->buffer = func_ov062_02199914(width * height * 32, 32);
    if (screen == 1) {
        G2S_BG0Mosaic(FALSE);
        G2S_SetBG0Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x6000,
                          GX_BG_CHARBASE_0x00000, GX_BG_EXTPLTT_01);
    } else {
        G2_BG0Mosaic(FALSE);
        G2_SetBG0Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x6000,
                         GX_BG_CHARBASE_0x00000, GX_BG_EXTPLTT_01);
    }
    NNS_G2dCharCanvasInitForBG(&canvas->canvas, canvas->buffer, width, height, 4);
    NNS_G2dTextCanvasInit(&canvas->text, &canvas->canvas, &sWork->fonts[font], 1, 1);
    map = screen == 1 ? G2S_GetBG0ScrPtr() : G2_GetBG0ScrPtr();
    NNS_G2dMapScrToCharText(map, width, height, 0, 0, NNS_G2D_TEXT_BG_WIDTH_256, sCharNo[screen], 15);
    func_ov062_02199408(canvas, 0);
    canvas->task = func_ov062_0219abe0(1, func_ov062_021990a0, &sWork->dirty[screen], UTIL_TASK_PRIORITY_VRAM);
    return canvas;
}

static void func_ov062_021990a0(UtilTask *task, void *arg) {
    u8 *dirty = arg;

    if (!*dirty) {
        return;
    }
    if (dirty == &sWork->dirty[0]) {
        DC_FlushRange(sWork->bg[0].buffer, 0x6000);
        GX_LoadBG0Char(sWork->bg[0].buffer, 0, 0x6000);
    } else {
        DC_FlushRange(sWork->bg[1].buffer, 0x3000);
        GXS_LoadBG0Char(sWork->bg[1].buffer, 0x3000, 0x3000);
    }
    *dirty = FALSE;
}

void func_ov062_02199128(UtilCanvas *canvas) {
    func_ov062_0219aca8(1, canvas->task);
    // Both paths clear the main engine's BG0 in the original.
    if (canvas == &sWork->bg[0]) {
        MI_CpuClear16(G2_GetBG0CharPtr(), 0x6000);
    } else {
        MI_CpuClear16(G2_GetBG0CharPtr(), 0x3000);
    }
    func_ov062_02199938(&canvas->buffer);
}

void func_ov062_0219918c(int screen) {
    func_ov062_02199128(&sWork->bg[screen]);
}

void func_ov062_021991b0(UtilCanvas *canvas, int x, int y, int color, u32 flags, const u16 *text) {
    NNS_G2dTextCanvasDrawText(&canvas->text, x, y, color, flags, (const NNSG2dChar *)text);
}

void func_ov062_02199260(UtilCanvas *canvas, int x, int y, int color, u16 c, int font) {
    NNS_G2dCharCanvasDrawChar(&canvas->canvas, &sWork->fonts[font], x, y, color, c);
}

void func_ov062_0219929c(UtilCanvas *canvas, int x, int y, int color, int width, const u16 *text, int font) {
    while (*text) {
        int charWidth = NNS_G2dFontGetCharWidth(&sWork->fonts[font], *text);
        func_ov062_02199260(canvas, x + ((width - charWidth) >> 1), y, color, *text, font);
        x += width;
        text++;
    }
}

void func_ov062_02199348(UtilCanvas *canvas, int x, int y, int width, int height, int color, u32 flags,
                         const u16 *text) {
    NNS_G2dTextCanvasDrawTextRect(&canvas->text, x, y, width, height, color, flags, (const NNSG2dChar *)text);
}

void func_ov062_02199408(UtilCanvas *canvas, int color) {
    NNS_G2dCharCanvasClear(&canvas->canvas, color);
}

void func_ov062_0219941c(UtilCanvas *canvas, int x, int y, UtilCell *cell, int priority) {
    GXOamAttr *oam = func_ov062_02198468(cell, 0);

    func_ov062_0219847c(cell, -1, GX_OAM_EFFECT_NONE, 0);
    func_ov062_02198520(cell, -1, GX_OAM_MODE_NORMAL, 15);
    func_ov062_02198690(cell, -1, priority);
    NNS_G2dArrangeOBJ1D(oam, canvas->width, canvas->height, x, y, GX_OAM_COLORMODE_16, canvas->offset,
                        NNS_G2D_OBJVRAMMODE_128K);
}

void func_ov062_021994b4(UtilCanvas *canvas) {
    if (canvas == &sWork->bg[0]) {
        sWork->dirty[0] = TRUE;
    } else {
        sWork->dirty[1] = TRUE;
    }
}
