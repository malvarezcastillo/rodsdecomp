#include "Graphics/CellRenderer.hpp"

static CellRenderer *sRenderer;

CellSurface::CellSurface() {
    NNS_G2dInitRenderSurface(this);
}

void CellSurface::SetView(fx32 x, fx32 y, fx32 width, fx32 height) {
    viewRect.posTopLeft.x = x;
    viewRect.posTopLeft.y = y;
    viewRect.sizeView.x   = width;
    viewRect.sizeView.y   = height;
}

CellRenderer::CellRenderer() {
    NNS_G2dInitRenderer(this);
    mMainPalette = 0;
    mSubPalette  = 0;
}

void CellRenderer::Begin() {
    sRenderer = this;
    NNS_G2dBeginRendering(this);
}

void CellRenderer::End() {
    NNS_G2dEndRendering();
    sRenderer = NULL;
}

void CellRenderer::SetImage(const NNSG2dImageProxy *image, const NNSG2dImagePaletteProxy *palette, u8 offset) {
    if (NNS_G2dIsImagePaletteReadyToUse(palette, NNS_G2D_VRAM_TYPE_2DMAIN)) {
        u32 address  = NNS_G2dGetImagePaletteLocation(palette, NNS_G2D_VRAM_TYPE_2DMAIN);
        mMainPalette = offset + (palette->bExtendedPlt ? address / 512 : address / 32);
    }
    if (NNS_G2dIsImagePaletteReadyToUse(palette, NNS_G2D_VRAM_TYPE_2DSUB)) {
        u32 address = NNS_G2dGetImagePaletteLocation(palette, NNS_G2D_VRAM_TYPE_2DSUB);
        mSubPalette = offset + (palette->bExtendedPlt ? address / 512 : address / 32);
    }
    NNS_G2dSetRendererImageProxy(this, image, palette);
}
