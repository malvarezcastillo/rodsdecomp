#pragma once

#include "Graphics/cBase3DObject.hpp"

struct AttackData {
    /* 00 */ u8 mUnk_00[8];
    /* 08 */ fx32 mRadius;
    /* 0C */ u8 mUnk_0C[8];
    /* 14 */ fx32 mHeight;
    /* 18 */ u8 mUnk_18[0x40];
    /* 58 */
};

class cAttack : public cBase3DObject {
public:
    /* 04 */ const AttackData *mData;
    /* 08 */ cVecFx32 mOrigin;
    /* 18 */ u16 mUnk_18;
    /* 1A */ u8 : 2;
    /* 1A */ u8 mUnk_1A_2 : 1;
    /* 1B */ u8 mId;
    /* 1C */ u8 mUnk_1C[0x18];
    /* 34 */ fx32 mAge;
    /* 38 */ fx32 mUnk_38;
    /* 3C */ cVecFx32 mPosition;
    /* 4C */ s32 mUnk_4C;
    /* 50 */ u8 mUnk_50;
    /* 51 */ u8 mUnk_51;
    /* 52 */ u8 mUnk_52;
    /* 54 */ u16 mUnk_54;
    /* 56 ... */

    void func_0205f55c(fx32 factor);
};

class AttackManager {
public:
    static AttackManager *GetInstance();
    cAttack *CreateAttack(const AttackData *data, const VecFx32 &position, u16 arg, bool flag, u8 arg5);
    cAttack *GetAttack(u8 id);
};
