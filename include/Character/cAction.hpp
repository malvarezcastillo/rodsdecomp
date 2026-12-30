#pragma once

#include "Character/cCharacter.hpp"
#include "Graphics/cCell3D.hpp"

class cCell3DCharacter : public cCharacter {
public:
    /* 06C8 */ cCell3D mCells[6];
    /* 1340 */ u8 mPartLoaded[6];
    /* 1346 */ u8 mMotionLoop;
    /* 1347 */ u8 mMotionLoopCount;
    /* 1348 */ u16 mUnk_1348;
    /* 134C */

    cCell3DCharacter(u8 slot, CharacterAppearance appearance);
    virtual ~cCell3DCharacter();
    virtual cVecFx32 &GetPosition();
    virtual const cVecFx32 &GetPosition() const;
    virtual void Translate(const cVecFx32 &delta);
    virtual void MoveTo(const cVecFx32 &position) {
        this->SetPosition(position);
    }
    virtual void SetPosition(const cVecFx32 &position);
    virtual void SetScale(const cVecFx32 &scale);
    virtual cVecFx32 &GetScale();
    virtual cVecFx32 &GetMovementScale();
    virtual void SetMovementScale(const cVecFx32 &value);
    virtual void Draw();
    virtual void vfunc_44(s32 arg);
    virtual void vfunc_48();
    virtual void LoadParts(u16 id, s32 arg);
    virtual void UnloadParts(s32 arg);
    virtual void UploadTextures(s32 beginLoad);
    virtual bool vfunc_5C(s32 arg);
    virtual void vfunc_60(s32 motion);
    virtual void vfunc_64();
    virtual void SetDirection(u16 angle);
    virtual const ShadowSize *vfunc_84();
    virtual u8 vfunc_90();
    virtual bool vfunc_94();
    virtual bool vfunc_98();
    virtual void Tick(fx32 elapsed);
    virtual void TickPack(fx32 elapsed);
    virtual void Restart();
    virtual bool vfunc_A8(fx32 elapsed);
    virtual void SetColor(GXRgb color);
    virtual GXRgb GetColor();
    virtual void SetAlpha(u8 alpha);
    virtual u8 GetAlpha();
    virtual void SetSpeed(fx32 speed);

    u16 GetSequence(u32 kind, u32 id, u32 part, s32 direction, bool pack);
    s32 GetBank(u32 kind, bool pack);
    u32 MotionMask(u32 kind, u32 id, u32 job, u32 part, s32 mode, u32 requested, u32 *texture);
    u32 GetMotionMask0();
    u32 GetMotionMask1();
    u32 GetMotionMask2();
    u32 GetMotionMask3();
    void UpdateCellOffsets();
    bool UsesEightDirections();
    void SetCellOffset(const cVecFx32 &offset);
    void func_0204e874(const cVecFx32 &value);
    cVecFx32 &GetCellOffset(s32 index);
    u8 StartEmotion(s32 id, s32 duration, s32 y, s32 x, u8 sound, u8 menu);
    void EndEmotion();
    void ClearDamageNumbers();
};

class cAction : public cCell3DCharacter {
public:
    enum Think {
        THINK_MANUAL = 1,
        THINK_FOLLOW,
        THINK_FIGHT,
        THINK_IDLE,
        THINK_STOP,
        THINK_ORDERED, // by the player
        THINK_PART     // a part of a boss
    };

    struct PartState {
        /* 00 */ s32 mState;
        /* 04 */ u8 mStep;
        /* 08 */ s32 mAngle;
        /* 0C */ cVecFx32 mOffset;
        /* 1C */ u8 mParentSlot;
        /* 20 */ fx32 mTimer;
        /* 24 */ u32 mFlags;
        /* 28 */ u8 mEffect;
        /* 2C */
    };

    /* 134A */ u8 mUnk_134A[2];
    /* 134C */ s32 mUnk_134C;
    /* 1350 */ s32 mEffectId;
    /* 1354 */ u8 mUnk_1354[8];
    /* 135C */ fx32 mActionTimer;
    /* 1360 */ u8 mUnk_1360[4];
    /* 1364 */ s8 mTargetId;
    /* 1368 */ cVecFx32 mDestination;
    /* 1378 */ u8 mCurrentAction;
    /* 1379 */ u8 mManualAction;
    /* 137A */ u8 mRoll;
    /* 137B */ u8 mActionPending;
    /* 137C */ fx32 mRetreatDistance;
    /* 1380 */ fx32 mUnk_1380;
    /* 1384 */ fx32 mThreat[3];
    /* 1390 */ u16 mTargetDirection;
    /* 1392 */ u16 mLastDirection;
    /* 1394 */ u16 mWalkDirection;
    /* 1396 */ u16 mUnk_1396;
    /* 1398 */ fx32 mTargetDistance;
    /* 139C */ s32 mUnk_139C;
    /* 13A0 */ u16 mCastState;
    /* 13A2 */ u8 mUnk_13A2[2];
    /* 13A4 */ s32 mUnk_13A4;
    /* 13A8 */ fx32 mStopDistance;
    /* 13AC */ fx32 mWallTimer;
    /* 13B0 */ s32 mUnk_13B0;
    /* 13B4 */ s32 mUnk_13B4;
    /* 13B8 */ fx32 mTargetRadius;
    /* 13BC */ s32 mUnk_13BC;
    /* 13C0 */ s32 mFollowAngle;
    /* 13C4 */ s32 mFollowAngleBase;
    /* 13C8 */ u8 mSupportSkillDelay;
    /* 13CA */ u16 mRuleSkillDelay;
    /* 13CC */ u16 mThreatTimer;
    /* 13CE */ u16 mSoundDelay;
    /* 13D0 */ u16 mSkillDelay;
    /* 13D2 */ s16 mMotionCount;
    /* 13D4 */ s32 mMoveSoundPending;
    /* 13D8 */ u8 mOrderedTarget;
    /* 13D9 */ u8 mUnk_13D9[15];
    /* 13E8 */ u8 mCommand;
    /* 13E9 */ s8 mCommandTarget;
    /* 13EC */ s32 mCommandSkill;
    /* 13F0 */ u8 mCommandLevel;
    /* 13F1 */ u8 mHasCommand;
    /* 13F2 */ u8 mUnk_13F2[2];
    /* 13F4 */ u8 mChosenAction;
    /* 13F5 */ s8 mChosenTarget;
    /* 13F8 */ s32 mChosenSkill;
    /* 13FC */ u8 mChosenLevel;
    /* 13FD */ u8 mAvoidSkills;
    /* 13FE */ u8 mIgnoreOrders;
    /* 13FF */ u8 mAvoidSupportSkills;
    /* 1400 */ fx32 mChoiceDuration;
    /* 1404 */ u8 mCancelMove;
    /* 1405 */ u8 mUnk_1405[3];
    /* 1408 */ s32 mActionState;
    /* 140C */ PartState mPart;
    /* 1438 */ s32 mFollowTarget;
    /* 143C */ u8 mThink;
    /* 143E */ u16 mFollowState;
    /* 1440 */ u8 mUnk_1440;
    /* 1442 */ u16 mUnk_1442;
    /* 1444 */ u8 mUnk_1444;
    /* 1448 */ s32 mIdleDuration;
    /* 144C */ s32 mWalkDuration;
    /* 1450 */ s32 mAggroRange;
    /* 1454 */ u16 mFollowAlpha;
    /* 1458 */ s32 mOffscreenTime;
    /* 145C */

    cAction(u8 slot, CharacterAppearance appearance);
    virtual ~cAction();
    virtual bool vfunc_88(fx32 elapsed);
    virtual void UpdateThink(fx32 elapsed);
    virtual bool vfunc_A8(fx32 elapsed);
    virtual void UpdateConditions(fx32 elapsed);
    virtual s32 vfunc_D8();
    virtual s32 vfunc_DC() = 0;
    virtual s32 vfunc_E0() = 0;
    virtual s32 vfunc_E4() = 0;
    virtual s32 vfunc_E8() = 0;
    virtual bool vfunc_EC(fx32 &elapsed);

    void AdvanceMotion() {
        if (++mMotionLoop == mMotionLoopCount) {
            Stand();
            s16 count = mMotionCount - 1;
            if (count >= 0) {
                mMotionCount = count;
            }
        } else {
            vfunc_64();
        }
    }

    bool UpdateFollowing(fx32 &elapsed);
    void SetFollowState(s32 state);
    void PlaceBehind(u8 slot);
    void FaceLeader();
    u16 GetLeaderDirection();
    fx32 GetLeaderDistance();
    void EndCast();
    void CancelAction();
    void UpdateAttack(s32 action, fx32 elapsed, s32 motion);
    PartState GetPartState();
    bool WallAhead();
    void SetAction(s32 state, s32 arg);
    cVecFx32 GetDestination();
    u8 FindPartySlot(s32 id);
    s32 TurnTo(u16 direction);
    u16 GetTargetDirection();
    s32 UpdateDirection();
    fx32 func_020aadcc();
    void Roll();
    void ResetCurrentAction();
    s8 FindEnemyNearLeader(bool requireThreat);
    bool CheckRules(fx32 &elapsed, s32 enemy);
    bool ChoosePartyAction(fx32 &elapsed);
    bool ChooseIdleAction();
    bool ChooseEnemyAction(fx32 &elapsed);
    s32 ChooseSkill(s32 rule);
    void UpdateTarget();
    void StartTargetSkill();
    bool UpdateThreat();
    s8 FindBuffTarget(s32 skill);
    s32 FindTarget(s8 rule);
    s8 FindTargetByStats(s8 rule, u32 first, u32 last);
    s8 FindTargetByVictim(s8 rule, u32 first, u32 last);
    s8 FindLowTarget(s8 rule, u8 limit, u32 first, u32 last);
    s8 FindAttacker(s8 rule, u8 limit, u32 first, u32 last);
    s8 FindConditionTarget(s32 condition, u32 first, u32 last);
    void AddThreat(u8 slot, fx32 amount);
    void SetThreat(u8 slot, fx32 amount);
    s32 GetThreatTarget();
    void StopMoving();
    bool AvoidWall(const VecFx32 &goal);
    bool CanUseMotion(s32 motion, s32 index);
    bool CheckWall(u16 angle, fx32 distance, u16 *normal);
    void UseWallCollision();
    void UseCharacterCollision();
    void InitPart();
    void UpdatePart(fx32 elapsed);
    bool SetPartDirection(u16 angle);
    void SetPartState(int state);
    void CancelMove(u8 arg);
    void SetManualAction(u8 arg);
    void Retreat(cVecFx32 pos, s32 range);
    void MoveToTarget(s32 target, fx32 range, bool noRetreat);
    void MoveToTarget(s32 target, fx32 range, fx32 distance, bool noRetreat);
    void QueueCommand(u8 type, s8 target, s32 skill, u8 level, fx32 duration);
    void QueueMove(u8 type, u16 angle, fx32 duration);
    void SetThink(u8 value);
    void Move(cVecFx32 pos, fx32 range, bool force, bool noRetreat, bool retreat);
};
