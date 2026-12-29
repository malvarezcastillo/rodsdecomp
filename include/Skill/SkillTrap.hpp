#pragma once

#include "Graphics/cVecFx32.hpp"

class cSkillObject;

struct Cylinder {
    /* 00 */ VecFx32 mPosition;
    /* 0C */ fx32 mRadius;
    /* 10 */ fx32 mHeight;
    /* 14 */

    bool Intersects(const Cylinder &other) const;
};

class SkillTrap {
public:
    /* 00 */ cSkillObject *mSkill;
    /* 04 */ Cylinder mArea;
    /* 18 */ s16 mSkillId;
    /* 1A */ s16 mCaster;
    /* 1C */ u16 mLifetime;
    /* 1E */ u16 mFuse;
    /* 20 */ u8 mSide;
    /* 21 */ u8 mEffectId;
    /* 24 */

    SkillTrap();
    void Start(cSkillObject *skill, const cVecFx32 &position, s16 skillId, u16 lifetime, u8 side);
    void Stop();
    void Update();
    bool Intersects(const Cylinder &area, u8 side);
    bool ContainsPoint(s32 x, s32 y);
    void Trigger();
    cVecFx32 GetPosition();
};
