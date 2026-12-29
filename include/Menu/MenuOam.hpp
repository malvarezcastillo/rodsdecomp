#pragma once

#include "Graphics/cG2DFile.hpp"

typedef cG2DFile<NNSG2dCharacterData, NNS_G2D_BINFILE_SIG_CHARACTERDATA> MenuCharacters;
typedef cG2DFile<NNSG2dPaletteData, NNS_G2D_BINFILE_SIG_PALETTEDATA> MenuPalette;
typedef cG2DFile<NNSG2dCellDataBank, NNS_G2D_BINFILE_SIG_CELL> MenuCells;
typedef cG2DFile<NNSG2dAnimBankData, NNS_G2D_BINFILE_SIG_CELLANIM> MenuAnimations;

struct MenuStatusPalette {
    /* 00 */ u8 mFrame;
    /* 01 */ u8 mLastFrame;
    /* 02 */ u16 mTimer;
    /* 04 */ u16 *mColors;
    /* 08 */ MenuPalette mPalette;
    /* 20 */
};

class cG2DCellAnim;

class MenuOam {
public:
    struct Params {
        /* 00 */ s16 x;
        /* 02 */ s16 y;
        /* 04 */ u8 affineIndex;
        /* 05 */ u8 palette;
        /* 06 */ u16 tile;
        /* 08 */ u32 flags;
        /* 0C */
    };

    /* 000 */ u8 mCount;
    /* 001 */ u8 mPreviousCount;
    /* 002 */ u8 mFirstAffine;
    /* 003 */ u8 mLastAffine;
    /* 004 */ u32 mUsedAffine;
    /* 008 */ GXOamAttr mObjects[128];
    /* 408 */ MtxFx22 mMatrices[32];
    /* 608 */

    MenuOam();
    void Clear();
    bool SetAffine(const MtxFx22 *matrices, u8 first, u8 count);
    bool SetAffine(const MtxFx22 *matrices, const MtxFx22 *transforms, u8 first, u8 count);
    u32 EndFrame();
    int AddObjects(const Params *params, const u16 *src, int count, int stride);
    int AddCell(const Params *params, const NNSG2dCellOAMAttrData *objects, int count);
    int AddOam(const Params *params, const GXOamAttr *objects, int count);
    int DrawAnimation(cG2DCellAnim *animation, s16 x, s16 y, u16 tile, u8 palette, int priority);
    int DrawCell(MenuCells *cells, MenuAnimations *animations, s16 x, s16 y, u16 tile, u8 palette, int priority, u16 sequence,
                 u16 frame);
};
