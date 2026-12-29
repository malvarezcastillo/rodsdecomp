#pragma once

#include "Skill/SkillEffect.hpp"

class cSkillObject {
public:
    /* 000 (vtable) */
    /* 004 */ u8 mUnk_04[0x88];
    /* 08C */ SkillEffect mEffects[8];
    /* 1EC */ s32 mUnk_1EC;
    /* 1F0 */ s16 mSkillId;
    /* 1F2 */ u8 mUnk_1F2;
    /* 1F3 */ u8 mUnk_1F3;
    /* 1F4 */ s32 mUnk_1F4;
    /* 1F8 */ s16 mCaster;
    /* 1FA */ u8 mUnk_1FA[0xA];
    /* 204 */ cVecFx32 mUnk_204[4];
    /* 244 */ u8 mUnk_244[0xC];
    /* 250 */ u8 mEffectIds[8];
    /* 258 */ u32 mUnk_258;
    /* 25C */ u8 mUnk_25C;
    /* 25D */ u8 mUnk_25D[0xF];
    /* 26C */ cVecFx32 mUnk_26C;
    /* 27C */ u8 mUnk_27C[4];
    /* 280 */

    cSkillObject();
    virtual ~cSkillObject();
    void Stop();
};
