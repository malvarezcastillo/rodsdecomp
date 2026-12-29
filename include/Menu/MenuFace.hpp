#pragma once

#include "Menu/MenuOam.hpp"

struct MenuFace {
    /* 00 */ MenuCharacters mChars;
    /* 18 */ MenuPalette mPalette;
    /* 30 */ MenuCells mCells;
    /* 48 */ MenuAnimations mAnimations;
    /* 60 */ bool mLoaded;
    /* 64 */
};

extern const char *data_020c4d54[];
