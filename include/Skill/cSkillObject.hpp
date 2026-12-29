#pragma once

#include "Skill/SkillEffect.hpp"

class cSkillObject;

class SkillTarget {
public:
    /* 00 */ cSkillObject *mSkill;
    /* 04 */ s16 mSkillId;
    /* 06 */ u8 mLevel;
    /* 07 */ u8 mType;
    /* 08 */ u16 mUnk_08;
    /* 0A */ u16 mUnk_0A;
    /* 0C */ s32 mUnk_0C;
    /* 10 */ u8 mUnk_10;
    /* 11 */ u8 mUnk_11;
    /* 12 */ s16 mUnk_12;
    /* 14 */ s16 mUnk_14;
    /* 18 */ cVecFx32 mPosition;
    /* 28 */ u8 mUnk_28;
    /* 2C */

    SkillTarget();
    void Start(cSkillObject *skill, s16 id, u8 level);
    void Reset();
    s32 Update();
};

class SkillExecution {
public:
    /* 00 */ cSkillObject *mSkill;
    /* 04 */ s16 mSkillId;
    /* 06 */ u8 mLevel;
    /* 07 */ u8 mType;
    /* 08 */ s16 mCaster;
    /* 0C */

    SkillExecution();
    void Start(cSkillObject *skill, s16 id, u8 level, s16 caster);
    void Reset();
    void Execute();
};

class SkillImpact {
public:
    /* 00 */ cSkillObject *mSkill;
    /* 04 */ s16 mSkillId;
    /* 06 */ u8 mLevel;
    /* 07 */ u8 mType;
    /* 08 */ s16 mCaster;
    /* 0A */ u8 mUnk_0A;
    /* 0C */ s16 mUnk_0C;
    /* 0E */ s16 mUnk_0E[32];
    /* 50 */

    SkillImpact();
    void Start(cSkillObject *skill, s16 id, u8 level, s16 caster);
    void Reset();
    void Apply(s32 target, s32 attack, bool flag);
    void func_0209c4fc(s32 arg);
};

class cSkillObject {
public:
    /* 000 (vtable) */
    /* 004 */ SkillTarget mTargeting;
    /* 030 */ SkillExecution mExecution;
    /* 03C */ SkillImpact mImpact;
    /* 08C */ SkillEffect mEffects[8];
    /* 1EC */ s32 mIndex;
    /* 1F0 */ s16 mSkillId;
    /* 1F2 */ u8 mLevel;
    /* 1F3 */ u8 mTier;
    /* 1F4 */ s32 mUnk_1F4;
    /* 1F8 */ s16 mCaster;
    /* 1FC */ s32 mSource;
    /* 200 */ s16 mTargetType;
    /* 202 */ s16 mTarget;
    /* 204 */ cVecFx32 mPositions[4];
    /* 244 */ u16 mDirection;
    /* 246 */ u8 mPointCount;
    /* 247 */ u8 mUnk_247;
    /* 248 */ fx32 mRadius;
    /* 24C */ s16 mState;
    /* 24E */ u16 mWaitTime;
    /* 250 */ u8 mEffectIds[8];
    /* 258 */ fx32 mDuration;
    /* 25C */ u8 mUnk_25C;
    /* 25E */ u16 mUnk_25E;
    /* 260 */ u16 mUnk_260;
    /* 264 */ s32 mUnk_264;
    /* 268 */ u8 mUnk_268;
    /* 269 */ u8 mUnk_269;
    /* 26A */ u8 mUnk_26A;
    /* 26C */ cVecFx32 mMoveStep;
    /* 27C */ u8 mMoveFrames;
    /* 27D */ u8 mAttackId;
    /* 27E */ u8 mShakeIndex;
    /* 27F */ u8 mShakeFrame;
    /* 280 */

    cSkillObject();
    virtual ~cSkillObject();
    void Reset();
    void UpdateTargeting();
    void Update();
    void Start(s16 skillId, u8 level, s16 caster);
    void Start(s16 skillId, u8 level, s16 caster, s16 target, const cVecFx32 &position);
    void Start(s16 skillId, u8 level, s16 caster, s16 target, const cVecFx32 *positions, u32 count, u16 arg, fx32 radius,
               u8 tier);
    void Stop();
    void ApplyImpact(s32 target, s32 attack, bool flag);
    void func_02097c10(s32 arg);

    bool WaitForAction();
    bool func_02097ddc();
    bool func_02097ec4();
    bool func_02097f10();
    bool Execute();
    bool func_020981b0();
    bool func_020982e4();
    void AddPosition(const cVecFx32 &pos);
    void AddEffect(u8 effect);
    void ClearEffects();
    void RemoveEffect(s32 index);
    SkillEffect *StartEffect(u8 id, const cVecFx32 &position, const cVecFx32 &velocity, u8 attack);
    void StopEffect(s32 attack);
    void StartMovement(const cVecFx32 &step, u8 frames, u8 attack);
    bool func_02098720();
    void MoveCaster(s16 target, const cVecFx32 &position);
    bool IsCanceled();
    bool UpdateMovement();
    void func_02098c6c();
    void UpdateCameraShake();
    void func_02098d5c(u8 target);
    void func_02098f20(u8 target);
    void func_02098fd4(u8 target);
    void func_0209913c(u8 target);
    void func_02099200(u8 target);
    bool SnapToGround(cVecFx32 &position);
};
