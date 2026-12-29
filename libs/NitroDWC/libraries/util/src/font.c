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

static void UtilFont_LoadBgVBlank(UtilTask *task, void *arg);

void UtilFont_Init(void) {
    int i;

    sWork = UtilHeap_AllocClear(sizeof(FontWork), 4);
    sWork->freeCanvases = UtilDeque_CreateFromArray(OBJ_CANVAS_MAX, sWork->obj, sizeof(UtilCanvas));
    if (UtilMain_GetLanguage() == DWC_LANGUAGE_HANGUL) {
        for (i = 0; i < FONT_COUNT; i++) {
            sWork->files[i] = UtilArchive_LoadFile(sHangulFonts[i], NULL, 4);
            NNS_G2dFontInitUTF16(&sWork->fonts[i], sWork->files[i]);
        }
    } else {
        for (i = 0; i < FONT_COUNT; i++) {
            sWork->files[i] = UtilArchive_LoadFile(sFonts[i], NULL, 4);
            NNS_G2dFontInitUTF16(&sWork->fonts[i], sWork->files[i]);
        }
    }
}

void UtilFont_Destroy(void) {
    int i;

    for (i = 0; i < FONT_COUNT; i++) {
        UtilArchive_UnloadFile(sWork->files[i]);
    }
    UtilDeque_Delete(sWork->freeCanvases);
    UtilHeap_FreeAndClear(&sWork);
}

// OBJ canvases draw directly into character memory.
UtilCanvas *UtilFont_CreateObjCanvas(int screen, int width, int height, BOOL front, int *objCount, int font) {
    UtilCanvas *canvas = UtilDeque_Pop(sWork->freeCanvases);
    int offset;
    u8 *base;

    canvas->width = width;
    canvas->height = height;
    canvas->vram = UtilObjVram_Alloc(screen, width * height, front, &offset);
    canvas->offset = offset;
    *objCount = NNS_G2dCalcRequiredOBJ1D(width, height);
    base = screen == 1 ? G2S_GetOBJCharPtr() : G2_GetOBJCharPtr();
    base += offset * 128;
    NNS_G2dCharCanvasInitForOBJ1D(&canvas->canvas, base, width, height, 4);
    NNS_G2dCharCanvasClear(&canvas->canvas, 0);
    NNS_G2dTextCanvasInit(&canvas->text, &canvas->canvas, &sWork->fonts[font], 1, 1);
    return canvas;
}

void UtilFont_DeleteObjCanvas(UtilCanvas *canvas) {
    UtilObjVram_Free(canvas->vram);
    UtilDeque_Push(sWork->freeCanvases, canvas);
}

// BG canvases have a buffer that is copied during V-blank.
UtilCanvas *UtilFont_CreateBgCanvas(int screen, int font) {
    UtilCanvas *canvas = &sWork->bg[screen];
    int height = sSize[screen].y;
    int width = sSize[screen].x;
    void *map;

    canvas->buffer = UtilHeap_AllocClear(width * height * 32, 32);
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
    UtilFont_ClearCanvas(canvas, 0);
    canvas->task = UtilTask_Add(1, UtilFont_LoadBgVBlank, &sWork->dirty[screen], UTIL_TASK_PRIORITY_VRAM);
    return canvas;
}

static void UtilFont_LoadBgVBlank(UtilTask *task, void *arg) {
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

void UtilFont_DeleteBgCanvas(UtilCanvas *canvas) {
    UtilTask_Remove(1, canvas->task);
    // Both paths clear the main engine's BG0 in the original.
    if (canvas == &sWork->bg[0]) {
        MI_CpuClear16(G2_GetBG0CharPtr(), 0x6000);
    } else {
        MI_CpuClear16(G2_GetBG0CharPtr(), 0x3000);
    }
    UtilHeap_FreeAndClear(&canvas->buffer);
}

void UtilFont_DeleteBgCanvasOfScreen(int screen) {
    UtilFont_DeleteBgCanvas(&sWork->bg[screen]);
}

void UtilFont_DrawText(UtilCanvas *canvas, int x, int y, int color, u32 flags, const u16 *text) {
    NNS_G2dTextCanvasDrawText(&canvas->text, x, y, color, flags, (const NNSG2dChar *)text);
}

void UtilFont_DrawChar(UtilCanvas *canvas, int x, int y, int color, u16 c, int font) {
    NNS_G2dCharCanvasDrawChar(&canvas->canvas, &sWork->fonts[font], x, y, color, c);
}

void UtilFont_DrawTextFixedWidth(UtilCanvas *canvas, int x, int y, int color, int width, const u16 *text, int font) {
    while (*text) {
        int charWidth = NNS_G2dFontGetCharWidth(&sWork->fonts[font], *text);
        UtilFont_DrawChar(canvas, x + ((width - charWidth) >> 1), y, color, *text, font);
        x += width;
        text++;
    }
}

void UtilFont_DrawTextRect(UtilCanvas *canvas, int x, int y, int width, int height, int color, u32 flags,
                           const u16 *text) {
    NNS_G2dTextCanvasDrawTextRect(&canvas->text, x, y, width, height, color, flags, (const NNSG2dChar *)text);
}

void UtilFont_ClearCanvas(UtilCanvas *canvas, int color) {
    NNS_G2dCharCanvasClear(&canvas->canvas, color);
}

void UtilFont_ArrangeCell(UtilCanvas *canvas, int x, int y, UtilCell *cell, int priority) {
    GXOamAttr *oam = UtilCell_GetOam(cell, 0);

    UtilCell_SetEffect(cell, -1, GX_OAM_EFFECT_NONE, 0);
    UtilCell_SetMode(cell, -1, GX_OAM_MODE_NORMAL, 15);
    UtilCell_SetPriority(cell, -1, priority);
    NNS_G2dArrangeOBJ1D(oam, canvas->width, canvas->height, x, y, GX_OAM_COLORMODE_16, canvas->offset,
                        NNS_G2D_OBJVRAMMODE_128K);
}

void UtilFont_SetCanvasDirty(UtilCanvas *canvas) {
    if (canvas == &sWork->bg[0]) {
        sWork->dirty[0] = TRUE;
    } else {
        sWork->dirty[1] = TRUE;
    }
}
