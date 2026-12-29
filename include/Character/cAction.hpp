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

    u8 func_0204f8c0(s32 id, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
    void func_0204fab8();
    void ClearEffect();
    void func_0204fce4();
};

class cAction : public cCell3DCharacter {
public:
    /* 134C */ u8 mUnk_134C[0xFC];
    /* 1448 */ s32 mUnk_1448;
    /* 144C */ s32 mUnk_144C;
    /* 1450 */ s32 mUnk_1450;
    /* 1454 ... */

    void SetThink(u8 value);
    void Move(cVecFx32 pos, fx32 speed, bool arg3, bool arg4, bool arg5);
};
