#pragma once

#include "Character/cCharacter.hpp"
#include "Graphics/cCell3D.hpp"

class cCell3DCharacter : public cCharacter {
public:
    /* 06C8 */ cCell3D mCells[6];
    /* 1340 */ u8 mUnk_1340[6];
    /* 1346 */ u8 mUnk_1346;
    /* 1347 */ u8 mUnk_1347;
    /* 1348 */ u16 mUnk_1348;
    /* 134C */
};

class cAction : public cCell3DCharacter {
public:
    /* 134C */ u8 mUnk_134C[0xFC];
    /* 1448 */ s32 mUnk_1448;
    /* 144C */ s32 mUnk_144C;
    /* 1450 */ s32 mUnk_1450;
    /* 1454 ... */
};
