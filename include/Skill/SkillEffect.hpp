#pragma once

#include "Graphics/cVecFx32.hpp"

class SkillEffect {
public:
    /* 00 */ s16 mSkillId;
    /* 02 */ u8 mEffectId;
    /* 04 */ cVecFx32 mPosition;
    /* 14 */ cVecFx32 mVelocity;
    /* 24 */ u16 mDelay;
    /* 26 */ u16 mLifetime;
    /* 28 */ u8 mAttackId;
    /* 2C */

    SkillEffect();
    ~SkillEffect();
    void Start(s16 skillId, u8 effectId, const cVecFx32 &position, const cVecFx32 &velocity, u8 attackId);
    void Stop();
    void Update();
    bool IsActive();
};
