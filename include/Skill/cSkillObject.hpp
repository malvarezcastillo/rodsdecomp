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

    void CreateEffect(const cVecFx32 &position, u16 id, fx32 scale, bool append);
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
    void Revive();
    void CureConditions();
    void CastSanctuary();
    void RestoreHp();
    void RestoreSp();
    void ApplyCondition();
    void ApplyAreaCondition();
    void EnchantWeapon();
    void CastBolts();
    void CreateWall();
    void StrikePositions();
    void StrikeLine();
    void CastHeavensDrive();
    void CastAreaMagic();
    void ShootMagic();
    void CastFirePillar();
    void CastMagnusExorcismus();
    void StrikeTarget();
    void Attack();
    void AttackRepeatedly();
    void AttackArea();
    void Shoot();
    void AttackWithKnockBack();
    void ChargeAttack();
    void CastBlitzBeat();
    void CastFalconArrow();
    void SetDamageTrap();
    void SetConditionTrap();
    void RemoveTrap();
    void SpringTrap();
    void ShowMonsterProperty();
    void StealItem();
    void Teleport();
    void RevealHidden();
    void CreateProtection();
    void RaiseElementRate();

    u8 CreateEffect(u16 id, const cVecFx32 &position, fx32 scale, fx32 depthOffset);
    u8 AttachEffect(u16 id, u8 target);
    cAttack *CreateAttack(const AttackData *params, const cVecFx32 &position, u16 direction, u8 source, fx32 delay);
    bool SendFalcon(const cVecFx32 &position, fx32 speed, fx32 *time, bool attack);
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
    void HitWall(s16 target, s16 attack, bool flag);
    void HitPosition(s16 target, s16 attack, bool flag);
    void HitAreaMagic(s16 target, s16 attack, bool flag);
    void HitMagicShot(s16 target, s16 attack, bool flag);
    void HitFirePillar(s16 target, s16 attack, bool flag);
    void HitMagnusExorcismus(s16 target, s16 attack, bool flag);
    void HitRepeatedly(s16 target, s16 attack, bool flag);
    void HitArea(s16 target, s16 attack, bool flag);
    void HitShot(s16 target, s16 attack, bool flag);
    void HitWithKnockBack(s16 target, s16 attack, bool flag);
    void HitBlitzBeat(s16 target, s16 attack, bool flag);
    void HitConditionTrap(s16 target, s16 attack, bool flag);
    void RevealHidden(s16 target, s16 attack, bool flag);
    void ApplyProtection(s16 target, s16 attack, bool flag);
    void HitBolt(s16 target, s16 attack, bool flag);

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
    /* 25E */ u16 mPower;
    /* 260 */ u16 mConditionRate;
    /* 264 */ s32 mMotion;
    /* 268 */ u8 mLastMotionCount;
    /* 269 */ u8 mFastMotion;
    /* 26A */ u8 mHasCastTime;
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
    bool WaitForMovement();
    bool WaitForCast();
    bool WaitForCastEffect();
    bool Execute();
    bool UpdateExecution();
    bool StartCast();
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
    bool IsTargetedMagic();
    void MoveCaster(s16 target, const cVecFx32 &position);
    bool IsCanceled();
    bool UpdateMovement();
    void CreateFinalAttack();
    void UpdateCameraShake();
    void ChoosePositions(u8 target);
    void ChooseTapCount(u8 target);
    void ChooseLine(u8 target);
    void ChooseRadius(u8 target);
    void ChooseCharge(u8 target);
    bool SnapToGround(cVecFx32 &position);
};
