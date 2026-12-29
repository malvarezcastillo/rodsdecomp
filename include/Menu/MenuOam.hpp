#pragma once

#include "Graphics/cG2DFile.hpp"

typedef cG2DFile<NNSG2dCharacterData, NNS_G2D_BINFILE_SIG_CHARACTERDATA> MenuCharacters;
typedef cG2DFile<NNSG2dPaletteData, NNS_G2D_BINFILE_SIG_PALETTEDATA> MenuPalette;
typedef cG2DFile<NNSG2dCellDataBank, NNS_G2D_BINFILE_SIG_CELL> MenuCells;
typedef cG2DFile<NNSG2dAnimBankData, NNS_G2D_BINFILE_SIG_CELLANIM> MenuAnimations;

class MenuOam {
public:
    /* 000 */ u8 mCount;
    /* 001 */ u8 mUnk_01[7];
    /* 008 */ GXOamAttr mObjects[128];
    /* 408 */ u8 mUnk_408[0x200];
    /* 608 */

    void Clear();
    u32 EndFrame();
    u8 DrawCell(MenuCells *cells, MenuAnimations *animations, s16 x, s16 y, u16 tile, u8 palette, int priority, u16 sequence,
                u16 frame);
};
