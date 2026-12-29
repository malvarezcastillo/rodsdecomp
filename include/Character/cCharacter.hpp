#pragma once

#include "Graphics/cBase3DObject.hpp"

class cCharacter : public cBase3DObject {
public:
    /* 004 */ u8 mUnk_04[0x310];
    /* 314 */ u8 mEffectId;
    /* 315 */ u8 mUnk_315[0x93];
    /* 3A8 */ s32 mUnk_3A8;
    /* 3AC ... */
};
