#pragma once

#include "Skill/SkillEffect.hpp"

class cSkillObject {
public:
    /* 000 (vtable) */
    /* 004 */ u8 mUnk_04[0x88];
    /* 08C */ SkillEffect mEffects[8];
    /* 1EC */ s32 mIndex;
    /* 1F0 */ s16 mSkillId;
    /* 1F2 */ u8 mLevel;
    /* 1F3 */ u8 mTier;
    /* 1F4 */ s32 mUnk_1F4;
    /* 1F8 */ s16 mCaster;
    /* 1FA */ u8 mUnk_1FA[0xA];
    /* 204 */ cVecFx32 mUnk_204[4];
    /* 244 */ u8 mUnk_244[8];
    /* 24C */ s16 mState;
    /* 24E */ s16 mUnk_24E;
    /* 250 */ u8 mEffectIds[8];
    /* 258 */ u32 mUnk_258;
    /* 25C */ u8 mUnk_25C;
    /* 25D */ u8 mUnk_25D[0xF];
    /* 26C */ cVecFx32 mUnk_26C;
    /* 27C */ u8 mUnk_27C[4];
    /* 280 */

    cSkillObject();
    virtual ~cSkillObject();
    void func_02096ddc();
    void func_020973a8();
    void Start(s16 skillId, u8 level, s16 caster);
    void Start(s16 skillId, u8 level, s16 caster, s16 target, const cVecFx32 &position);
    void Start(s16 skillId, u8 level, s16 caster, s16 target, const cVecFx32 *positions, u32 count, u16 arg, fx32 radius,
               u8 tier);
    void Stop();
    void func_02097c04(s32 target, s32 attack, bool flag);
    void func_02097c10(s32 arg);
};
