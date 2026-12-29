#pragma once

#include "System/Nitro.hpp"

#include <nnsys/g2d.h>

class CellSurface : public NNSG2dRenderSurface {
public:
    /* 48 */

    CellSurface();
    void SetView(fx32 x, fx32 y, fx32 width, fx32 height);
};

class CellRenderer : public NNSG2dRendererInstance {
public:
    /* 98 */ u8 mMainPalette;
    /* 99 */ u8 mSubPalette;
    /* 9C */

    CellRenderer();
    void Begin();
    void End();
    void SetImage(const NNSG2dImageProxy *image, const NNSG2dImagePaletteProxy *palette, u8 offset);
};
