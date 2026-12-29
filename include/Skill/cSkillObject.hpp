#pragma once

#include "Skill/SkillEffect.hpp"

class cSkillObject;
class cCharacter;
class cAttack;
struct AttackData;

class SkillTarget {
public:
    struct Point {
        /* 00 */ u16 x;
        /* 02 */ u16 y;
        /* 04 */
    };

    /* 00 */ cSkillObject *mSkill;
    /* 04 */ s16 mSkillId;
    /* 06 */ u8 mLevel;
    /* 07 */ u8 mType;
    /* 08 */ u16 mTime;
    /* 0A */ u16 mChargeTime;
    /* 0C */ fx32 mLength;
    /* 10 */ u8 mStarted;
    /* 11 */ u8 mAiming;
    /* 12 */ Point mStart;
    /* 18 */ cVecFx32 mPosition;
    /* 28 */ u8 mDragging;
    /* 2C */

    SkillTarget();
    void Start(cSkillObject *skill, s16 id, u8 level);
    void Reset();
    s32 Update();
    s32 TraceLine(u16 elapsed);
    s32 CountTaps(u16 elapsed);
    s32 SelectPoints(u16 elapsed);
    s32 SelectCharacter(u16 elapsed);
    s32 SelectAlly(u16 elapsed);
    s32 SelectEnemy(u16 elapsed);
    s32 SelectSelf(u16 elapsed);
    s32 ChargeSelf(u16 elapsed);
    s32 ChargePosition(u16 elapsed);
    s32 ChargePoint(u16 elapsed);
    s32 DrawLine(u16 elapsed);
    s32 DrawCircle(u16 elapsed);
    s32 SelectPosition(u16 elapsed);
    s32 SelectTrap(u16 elapsed);
    s32 SelectLevel(u16 elapsed);

    void CreateEffect(const cVecFx32 &position, u16 id, fx32 arg, bool append);
    void AttachEffect(u16 id);
    bool FindEnemy(const Point &start, const Point &end);
    bool FindTrap(const Point &start, const Point &end);
    bool GetLinePoints();
    u8 PickPartyMember();
    void PositionAlly(u8 slot);
    bool CanRevive(u8 slot);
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
    void Heal();
    void func_0209dde0();
    void func_0209df4c();
    void func_0209e018();
    void RestoreHp();
    void RestoreSp();
    void func_0209e314();
    void func_0209e574();
    void func_0209e748();
    void func_0209e908();
    void func_0209ea9c();
    void func_0209ecd4();
    void func_0209ef80();
    void func_0209f138();
    void func_0209f2c0();
    void func_0209f4d8();
    void func_0209f7bc();
    void func_0209f8d4();
    void func_0209fa54();
    void func_0209fb50();
    void func_0209fda8();
    void func_0209ff34();
    void func_020a01e0();
    void func_020a046c();
    void func_020a0568();
    void func_020a076c();
    void func_020a0808();
    void func_020a0a08();
    void func_020a0aa8();
    void func_020a0b48();
    void func_020a0bb8();
    void func_020a0c78();
    void StealItem();
    void func_020a0e4c();
    void func_020a0f28();
    void func_020a1118();
    void func_020a1274();

    u8 CreateEffect(u16 id, const cVecFx32 &position, fx32 scale, fx32 arg);
    u8 AttachEffect(u16 id, u8 target);
    cAttack *CreateAttack(const AttackData *params, const cVecFx32 &position, u16 direction, u8 source, fx32 delay);
    bool func_020a13f8(const cVecFx32 &position, fx32 speed, fx32 *time, bool attack);
    void PlayMotion(u8 slot);
};

class SkillImpact {
public:
    /* 00 */ cSkillObject *mSkill;
    /* 04 */ s16 mSkillId;
    /* 06 */ u8 mLevel;
    /* 07 */ u8 mType;
    /* 08 */ s16 mCaster;
    /* 0A */ u8 mHitCount;
    /* 0C */ s16 mLastTarget;
    /* 0E */ s16 mCooldown[32];
    /* 50 */

    SkillImpact();
    void Start(cSkillObject *skill, s16 id, u8 level, s16 caster);
    void Reset();
    void Apply(s16 target, s16 attack, bool flag);
    bool CanHit(s32 target);
    void Heal(s16 target, s16 attack, bool flag);
    void ApplyCondition(s16 target, s16 attack, bool flag);
    void func_0209c7e8(s16 target, s16 attack, bool flag);
    void func_0209c840(s16 target, s16 attack, bool flag);
    void func_0209c9c4(s16 target, s16 attack, bool flag);
    void func_0209ca80(s16 target, s16 attack, bool flag);
    void func_0209cb10(s16 target, s16 attack, bool flag);
    void func_0209cb60(s16 target, s16 attack, bool flag);
    void func_0209cc64(s16 target, s16 attack, bool flag);
    void func_0209cd04(s16 target, s16 attack, bool flag);
    void func_0209ce70(s16 target, s16 attack, bool flag);
    void func_0209cf84(s16 target, s16 attack, bool flag);
    void func_0209d1d8(s16 target, s16 attack, bool flag);
    void func_0209d258(s16 target, s16 attack, bool flag);
    void func_0209d35c(s16 target, s16 attack, bool flag);
    void func_0209d468(s16 target, s16 attack, bool flag);
    void func_0209d4e8(s16 target, s16 attack, bool flag);

    u8 CreateEffect(s32 target, u16 effect);
    void KnockBack(s32 target, u16 direction, fx32 scale);
    void HitReaction(cCharacter *character);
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
    /* 1F4 */ u32 mCharge;
    /* 1F8 */ s16 mCaster;
    /* 1FC */ s32 mSource;
    /* 200 */ s16 mTargetType;
    /* 202 */ s16 mTarget;
    /* 204 */ cVecFx32 mPositions[4];
    /* 244 */ u16 mDirection;
    /* 246 */ u8 mPointCount;
    /* 247 */ u8 mTapCount;
    /* 248 */ fx32 mRadius;
    /* 24C */ s16 mState;
    /* 24E */ u16 mWaitTime;
    /* 250 */ u8 mEffectIds[8];
    /* 258 */ fx32 mDuration;
    /* 25C */ u8 mPauseTimer;
    /* 25E */ u16 mUnk_25E;
    /* 260 */ u16 mConditionRate;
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
    void ApplyImpact(s16 target, s16 attack, bool flag);
    bool CanHit(s32 target);

    bool WaitForAction();
    bool func_02097ddc();
    bool func_02097ec4();
    bool func_02097f10();
    bool Execute();
    bool func_020981b0();
    bool func_020982e4();
    cVecFx32 &GetPosition(u8 index) {
        return mPositions[index];
    }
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
