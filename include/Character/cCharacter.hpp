#pragma once

#include "Character/CharacterStats.hpp"
#include "Graphics/cBase3DObject.hpp"

class cCharacter : public cBase3DObject {
public:
    /* 004 */ CharacterStats mStats;
    /* 164 */ cChrAbility mAbilities;
    /* 180 */ u8 mUnk_180[0x30];
    /* 1B0 */ u8 mUnk_1B0;
    /* 1B1 */ u8 mUnk_1B1[0x163];
    /* 314 */ u8 mEffectId;
    /* 315 */ u8 mUnk_315[0x8F];
    /* 3A4 */ s32 mUnk_3A4;
    /* 3A8 */ s32 mUnk_3A8;
    /* 3AC */ u8 mUnk_3AC[0xA4];
    /* 450 */ fx32 mUnk_450;
    /* 454 ... */

    bool func_0204be30(s32 arg, fx32 rate);
};
