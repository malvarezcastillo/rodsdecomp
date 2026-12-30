#include "Character/cAction.hpp"
#include "054_FieldMenuMap/cFieldMenuMap.hpp"
#include "Character/cChrParam.hpp"
#include "Character/cEnemyData.hpp"
#include "Character/cThinkData.hpp"
#include "Effect/EffectManager.hpp"
#include "Graphics/FadeManager.hpp"
#include "Item/Inventory.hpp"
#include "Item/cItemDatabase.hpp"
#include "Map/CMapScript.hpp"
#include "Map/FieldController.hpp"
#include "Map/FieldCursor.hpp"
#include "Map/cMap.hpp"
#include "Menu/MenuManager.hpp"
#include "Menu/ShortcutManager.hpp"
#include "Network/Network.hpp"
#include "Script/CAdvManager.hpp"
#include "Script/CAdvScript.hpp"
#include "Script/CFlag.hpp"
#include "Skill/SkillManager.hpp"
#include "Skill/cSkillDatabase.hpp"
#include "Sound/SoundManager.hpp"
#include "System/GameData.hpp"
#include "System/Random.hpp"

#include <nnsys/g3d.h>

#pragma thumb on

static u16 SnapActionDirection(s32 angle) {
    // Original bug: with AND instead of OR, this is never true. Angles near north snap to 0x2000, or to the last sector.
    if (angle > 0xf000 && angle <= 0x1000) {
        return 0;
    }
    if (angle < 0x3000) {
        return 0x2000;
    }
    if (angle < 0x5000) {
        return 0x4000;
    }
    if (angle < 0x7000) {
        return 0x6000;
    }
    if (angle < 0x9000) {
        return 0x8000;
    }
    if (angle < 0xb000) {
        return 0xa000;
    }
    if (angle < 0xd000) {
        return 0xc000;
    }
    if (angle < 0xf000) {
        return 0xe000;
    }
    return 0;
}

cAction::cAction(u8 slot, CharacterAppearance appearance) :
    cCell3DCharacter(slot, appearance) {
    mCurrentAction = 0;
    mManualAction  = 20;
    mActionTimer   = 0;
    mTargetId      = -1;
    mDestination.Set(0, 0, 0);
    mUnk_139C  = 0;
    mUnk_13BC  = 0;
    mWallTimer = 0;
    mUnk_13B0  = 0;
    for (s32 i = 0; i < 3; i++) {
        mThreat[i] = 0;
    }
    this->ResetCurrentAction();
    this->Roll();
    this->SetAction(0, 0);
    mThink              = THINK_MANUAL;
    mUnk_1440           = 0;
    mUnk_1442           = 0;
    mUnk_1444           = 0;
    mIdleDuration       = 0;
    mWalkDuration       = 0;
    mAggroRange         = 0;
    mEffectId           = 255;
    mUnk_134C           = -1;
    mUnk_13B4           = 0;
    mFollowAngle        = 0;
    mSupportSkillDelay  = 0;
    mRuleSkillDelay     = 0;
    mThreatTimer        = 0;
    mSoundDelay         = 0;
    mSkillDelay         = 0;
    mFollowTarget       = 0;
    mCommand            = 0;
    mCommandTarget      = -1;
    mCommandSkill       = 255;
    mCommandLevel       = 0;
    mHasCommand         = 0;
    mChosenAction       = 0;
    mChosenTarget       = -1;
    mChosenSkill        = 255;
    mChosenLevel        = 0;
    mChoiceDuration     = 0;
    mAvoidSkills        = 0;
    mIgnoreOrders       = 0;
    mAvoidSupportSkills = 0;
    mCastTime           = 0;
    mCastState          = 0;
    mFollowState        = 0;
    mFollowAlpha        = 31;
    mMoveSoundPending   = -1;
    mMotionCount        = 0;
    mActionPending      = 0;
    mOrderedTarget      = 255;
    mCancelMove         = 0;
}

cAction::~cAction() {
    if (mUnk_134C != -1 && mEffectId != 255) {
        EffectManager *effects = EffectManager::GetInstance();
        effects->RemoveEffect(mEffectId);
        mEffectId = 255;
        mUnk_134C = -1;
    }
    if (this->GetAppearance().mJob == 84 || this->GetAppearance().mJob == 85) {
        if (mPart.mEffect != 255) {
            EffectManager *effects = EffectManager::GetInstance();
            if (effects->GetEffect(mPart.mEffect)) {
                effects = EffectManager::GetInstance();
                effects->RemoveEffect(mPart.mEffect);
            }
        }
    }
}

static inline void SendChoice(cAction *unit, bool timed) {
    u8 id            = unit->mId;
    Network *network = Network::GetInstance();
    network->SendCommand(id, unit->mChosenAction, unit->mChosenTarget, unit->mChosenSkill, unit->mChosenLevel,
                         timed ? unit->mChoiceDuration : 0);
    unit->mActionPending = 1;
    unit->mActionTimer   = FX32_CONST(10);
}

void cAction::UpdateThink(fx32 elapsed) {
    if (!this->IsDead()) {
        if (mRuleSkillDelay) {
            mRuleSkillDelay--;
        }
        if (mThreatTimer) {
            mThreatTimer--;
        }
        if (mSoundDelay) {
            mSoundDelay--;
        }
        if (mSkillDelay) {
            mSkillDelay--;
        }
        if (mActive != 1 || (mMotionSet != 1 && mMotionSet != 2)) {
            return;
        }
        if (mManualAction == 20) {
            bool enabled = true;
            if (gGameData->mFlags->Test(GameData::FLAG_NO_AI)) {
                enabled = false;
            }
            if (gGameData->mFlags->Test(GameData::FLAG_NO_ENEMY_AI) &&
                this->GetAppearance().mKind == CharacterAppearance::KIND_ENEMY) {
                enabled = false;
            }
            if (!enabled && this->GetAppearance().mJob != 84 && this->GetAppearance().mJob != 85) {
                this->SetThink(THINK_STOP);
            } else if (mId < 3) {
                mIgnoreOrders = 0;
                if (this->CheckRules(elapsed, 0)) {
                    if (mThink != THINK_ORDERED) {
                        this->SetThink(THINK_FIGHT);
                    }
                } else {
                    bool ordered = false;
                    if (mThink == THINK_ORDERED) {
                        if (mOrderedTarget != 255) {
                            cCharacter *target = gCharacterManager->GetCharacter(mOrderedTarget);
                            if (!target || target->IsDead() || this->FindEnemyNearLeader(false) == -1) {
                                mOrderedTarget = 255;
                                if (mTactics == 4) {
                                    this->SetThink(THINK_FOLLOW);
                                } else {
                                    this->SetThink(THINK_FIGHT);
                                }
                            } else {
                                ordered = true;
                            }
                        } else {
                            ordered = true;
                        }
                    }
                    if (!ordered) {
                        switch (mEventMoveState) {
                            case 0:
                            case 1:
                                if (!mActionPending) {
                                    if (mMotion != MOTION_STAND && mMotion != MOTION_BATTLE_STAND && mMotion != MOTION_WALK) {
                                        break;
                                    }
                                    if (this->FindEnemyNearLeader(true) == -1 || mTactics == 4 || mTactics == 3 ||
                                        mFollowAlpha < 31) {
                                        this->SetThink(THINK_FOLLOW);
                                    } else {
                                        this->SetThink(THINK_FIGHT);
                                    }
                                }
                                break;
                        }
                    }
                }
            } else if (mThink != THINK_PART) {
                if (this->UpdateThreat()) {
                    this->SetThink(THINK_FIGHT);
                } else {
                    this->SetThink(THINK_IDLE);
                }
            }
        }
        switch (mThink) {
            case 0:
            case THINK_STOP:
            case THINK_PART:
                break;
            case THINK_MANUAL:
                mCurrentAction = mManualAction;
                break;
            case THINK_FOLLOW:
                mActionTimer = 0;
                break;
            case THINK_IDLE:
                if (!Multiplayer::GetLocalPlayerId()) {
                    this->ChooseIdleAction();
                    mActionPending = 1;
                }
                break;
            case THINK_FIGHT:
            case THINK_ORDERED:
                if (Multiplayer::IsActive()) {
                    if (Multiplayer::GetLocalPlayerId()) {
                        break;
                    }
                    if (this->CheckRules(elapsed, 1)) {
                        SendChoice(this, true);
                    } else if (this->ChooseEnemyAction(elapsed)) {
                        SendChoice(this, true);
                    }
                } else if (mId < 3) {
                    u16 roll          = RandomInclusive(100);
                    u16 trust         = mStats.mSettings.mTrust;
                    cChrParam *params = cChrParam::GetInstance();
                    s32 level         = params->GetTrustLevel(trust);
                    if (roll < cChrParam::GetInstance()->mTrustChances[level]) {
                        mIgnoreOrders = 0;
                    } else {
                        mIgnoreOrders = 1;
                    }
                    mAvoidSkills        = 0;
                    mAvoidSupportSkills = 0;
                    if (this->CheckRules(elapsed, 0)) {
                        SendChoice(this, false);
                    } else if (this->ChoosePartyAction(elapsed)) {
                        if (mThink == THINK_ORDERED) {
                            u8 id            = mId;
                            Network *network = Network::GetInstance();
                            network->SendCommand(id, mChosenAction, mOrderedTarget, mChosenSkill, mChosenLevel, 0);
                        } else {
                            u8 id            = mId;
                            Network *network = Network::GetInstance();
                            network->SendCommand(id, mChosenAction, mChosenTarget, mChosenSkill, mChosenLevel, 0);
                        }
                        mActionPending = 1;
                        mActionTimer   = FX32_CONST(10);
                    }
                } else {
                    if (this->CheckRules(elapsed, 1)) {
                        SendChoice(this, true);
                    } else if (this->ChooseEnemyAction(elapsed)) {
                        SendChoice(this, true);
                    }
                }
                break;
        }
    }
}

bool cAction::UpdateFollowing(fx32 &elapsed) {
    const s32 kFollowTurn  = 0x2000;
    const fx32 kFollowStop = 0x300;
    this->ClearFlag(FLAG_BATTLE_STANCE);
    bool stopped       = false;
    cCharacter *leader = gCharacterManager->GetCharacter(0);
    if (!leader) {
        this->SetFollowState(0);
        return true;
    }
    if (mBits.mKnockedBack) {
        mOffscreenTime = 0;
        return true;
    }
    if (mSkillId != 255 || mCurrentAction == 8) {
        mOffscreenTime = 0;
        return true;
    }
    fx32 start, stop, far, near;
    if (mId == 1) {
        start = 0x600;
        start += this->vfunc_34();
        start += leader->vfunc_34();
        stop = kFollowStop;
        stop += this->vfunc_34();
        stop += leader->vfunc_34();
        far = 0x8e0;
        far += this->vfunc_34();
        far += leader->vfunc_34();
        near = 0x700;
        near += this->vfunc_34();
        near += leader->vfunc_34();
    } else {
        start = 0xb00;
        start += this->vfunc_34();
        start += leader->vfunc_34();
        stop = 0x800;
        stop += this->vfunc_34();
        stop += leader->vfunc_34();
        far = 0xde0;
        far += this->vfunc_34();
        far += leader->vfunc_34();
        near = 0xc00;
        near += this->vfunc_34();
        near += leader->vfunc_34();
    }
    if (mFollowAlpha < 31) {
        this->SetAlpha(++mFollowAlpha);
    }
    int x = 0, y = 0;
    if (NNS_G3dWorldPosToScrPos(&this->GetPosition(), &x, &y) == -1) {
        mOffscreenTime += elapsed;
        if (mOffscreenTime > FX32_CONST(180)) {
            this->SetFollowState(3);
            mOffscreenTime = 0;
            return false;
        }
    } else {
        mOffscreenTime = 0;
    }
    switch (mFollowState) {
        case 0:
            this->FaceLeader();
            if (mMotion == MOTION_WALK) {
                this->Stand();
            }
            if (start < this->GetLeaderDistance()) {
                mFollowAngle     = RandomRangeInclusive(0, 30);
                mFollowAngleBase = 15;
                this->SetFollowState(1);
                if (mMotion != MOTION_WALK) {
                    this->Walk();
                }
            } else {
                stopped = true;
            }
            break;
        case 1: {
            this->UseWallCollision();
            u16 angle = this->GetLeaderDirection();
            u16 delta = angle - mDirection;
            if (delta >= kFollowTurn) {
                this->SetDirection(angle);
            }
            fx32 distance = this->GetLeaderDistance();
            if (distance <= stop) {
                this->SetFollowState(0);
                if (mMotion != MOTION_STAND) {
                    this->Stand();
                }
                this->UseCharacterCollision();
                stopped = true;
            }
            if (far < distance) {
                this->SetFollowState(2);
            }
            break;
        }
        case 2: {
            this->UseWallCollision();
            u16 angle = this->GetLeaderDirection();
            u16 delta = angle - mDirection;
            if (mMotion != MOTION_WALK) {
                this->Walk();
            }
            if (delta >= kFollowTurn) {
                this->SetDirection(angle);
            }
            if (this->GetLeaderDistance() <= near) {
                this->SetFollowState(1);
            }
            break;
        }
        case 3:
            this->SetFollowState(4);
            break;
        case 4:
            this->SetFollowState(0);
            break;
        default:
            this->SetFollowState(0);
            break;
    }
    return stopped;
}

void cAction::SetFollowState(s32 state) {
    switch (state) {
        case 0:
            this->Stand();
            break;
        case 1:
            this->Walk();
            break;
        case 2:
            this->Walk();
            break;
        case 3:
            mFollowAlpha = 0;
            this->Stand();
            break;
        case 4:
            this->SetPosition(gCharacterManager->GetCharacter(0)->GetPosition());
            break;
    }
    mFollowState = state;
}

void cAction::PlaceBehind(u8 slot) {
    fx32 distance;
    cCharacter *leader = gCharacterManager->GetCharacter(slot);
    u16 angle          = leader->mDirection;
    distance           = 32;
    distance += leader->vfunc_34();
    distance += this->vfunc_34();
    VecFx32 start = leader->GetPosition();
    VecFx32 dest  = {};
    RotateY(dest, 0, 0, distance, angle + 0x8000);
    dest.y += 24;
    VEC_Add(&start, &dest, &dest);
    cApfBin::WallHit hit;
    if (cMap::GetInstance()->IntersectWalls(&hit, start, dest)) {
        this->SetFollowState(3);
    } else {
        this->GetPosition().Set(dest);
        this->GetPosition().y -= 24;
    }
    // The call passes the address one word before dest, as if dest were the base of a cVecFx32.
    this->SetPosition(static_cast<cVecFx32 &>(dest));
}

void cAction::FaceLeader() {
    this->SetDirection(this->GetLeaderDirection());
}

static inline u32 DegreesToDirection(u32 degrees) {
    return (u16) ((degrees << 16) / 360);
}

u16 cAction::GetLeaderDirection() {
    cCharacter *leader = gCharacterManager->GetCharacter(0);
    fx32 dx            = leader->GetPosition().x - this->GetPosition().x;
    fx32 dz            = leader->GetPosition().z - this->GetPosition().z;
    u16 angle          = FX_Atan2Idx(dx, dz);
    u16 offset         = DegreesToDirection(mFollowAngle - mFollowAngleBase);
    return angle + offset;
}

fx32 cAction::GetLeaderDistance() {
    cCharacter *leader = gCharacterManager->GetCharacter(0);
    if (!leader) {
        return 0;
    }
    fx32 dx = this->GetPosition().x - leader->GetPosition().x;
    fx32 dz = this->GetPosition().z - leader->GetPosition().z;
    return FX_Sqrt(FX_MulInline(dx, dx) + FX_MulInline(dz, dz));
}

bool cAction::vfunc_88(fx32 elapsed) {
    if (this->IsDead()) {
        return false;
    }
    cCondition *conditions = &mStats.mConditions;
    if (conditions->HasExclusive()) {
        return false;
    }
    if (mActive == 1) {
        switch (mThink) {
            case THINK_FOLLOW:
                this->UpdateFollowing(elapsed);
                break;
            case THINK_MANUAL:
            case THINK_FIGHT:
            case THINK_IDLE:
            case THINK_STOP:
                return this->vfunc_EC(elapsed);
            case THINK_ORDERED:
                if (mOrderedTarget != 255) {
                    return this->vfunc_EC(elapsed);
                }
                this->UpdateFollowing(elapsed);
                break;
            case THINK_PART:
                this->UpdatePart(elapsed);
                break;
        }
    }
    return cCharacter::vfunc_88(elapsed);
}

bool cAction::vfunc_A8(fx32 elapsed) {
    switch (mMotion) {
        case MOTION_HIT: {
            bool result = cCell3DCharacter::vfunc_A8(elapsed);
            if (!result) {
                mUnk_139C      = 0;
                mLastDirection = mDirection;
            }
            return result;
        }
        case MOTION_STAND:
            mUnk_139C = 0;
            break;
    }
    return cCell3DCharacter::vfunc_A8(elapsed);
}

void cAction::EndCast() {
    if (!(mStats.mSettings.mEnemyFlags & 0x80) && this->GetAppearance().mJob != 36) {
        this->ClearFlag(FLAG_IMMOVABLE);
    }
    this->ClearFlag(FLAG_INPUT_LOCKED);
    if (mManualAction != 20) {
        this->SetManualAction(0);
        this->vfunc_58(0);
        mEventMoveState = 0;
        mUnk_3AC        = 0;
    }
    mUnk_139C |= 1;
    this->ResetCurrentAction();
    mCastState = 0;
}

void cAction::CancelAction() {
    if (!(mStats.mSettings.mEnemyFlags & 0x80) && this->GetAppearance().mJob != 36) {
        this->ClearFlag(FLAG_IMMOVABLE);
    }
    this->ClearFlag(FLAG_INPUT_LOCKED);
    if (mManualAction != 20) {
        this->SetManualAction(0);
        mEventMoveState = 0;
        mUnk_3AC        = 0;
    }
    mUnk_139C |= 1;
    this->ResetCurrentAction();
}

static inline void AttackMotion(cAction *unit, s32 fallback) {
    if (unit->CanUseMotion(cCharacter::MOTION_ATTACK_2, 4)) {
        unit->vfunc_7C(cCharacter::MOTION_ATTACK_2);
        if (unit->HasMotionFlag(0)) {
            unit->SetMotionFlag(0, false);
        } else {
            unit->SetMotionFlag(0, true);
        }
    } else {
        unit->vfunc_7C(fallback);
    }
}

void cAction::UpdateAttack(s32 action, fx32 elapsed, s32 motion) {
    switch (action) {
        case 8:
            if (mMotionCount > 0) {
                this->SetFlag(FLAG_BATTLE_STANCE);
                this->SetFlag(FLAG_NO_COMMANDS);
                AttackMotion(this, motion);
                this->ClearFlag(FLAG_NO_COMMANDS);
            } else {
                mUnk_139C |= 1;
                this->ResetCurrentAction();
                if (mManualAction != 20) {
                    this->SetManualAction(0);
                    this->vfunc_58(0);
                    mEventMoveState = 0;
                    this->SetAction(4, 0);
                    mUnk_3AC = 0;
                } else {
                    this->SetAction(4, 0);
                }
            }
            break;
        case 2: {
            if (this->GetAppearance().mJob == 80) {
                cAction *first  = static_cast<cAction *>(gCharacterManager->FindEnemy(84));
                cAction *second = static_cast<cAction *>(gCharacterManager->FindEnemy(85));
                // Original bug: both read the first part, so the second one is never checked.
                PartState a        = first->GetPartState();
                const PartState &b = first->GetPartState();
                if (!a.mState && !b.mState) {
                    first->SetPartState(3);
                    second->SetPartState(3);
                    mActionTimer = FX32_CONST(240);
                    this->ResetCurrentAction();
                }
                return;
            }
            this->SetFlag(FLAG_BATTLE_STANCE);
            s32 delay = mAttackDelay;
            s32 timer = mAttackTimer;
            if (this->GetAppearance().mKind == CharacterAppearance::KIND_PLAYER) {
                u8 rates[5]      = {100, 90, 80, 75, 75};
                u8 twoHanded[5]  = {100, 90, 85, 80, 70};
                fx32 speed[5]    = {FX32_CONST(1.1), FX32_CONST(1.2), FX32_CONST(1.3), FX32_CONST(1.4), FX32_CONST(1.5)};
                Equipment weapon = *Inventory::GetInstance()->GetEquippedData(this->GetAppearance().mUnitId, 0);
                switch (weapon.mType) {
                    case ITEM_KNIFE:
                    case ITEM_1H_SWORD:
                    case ITEM_1H_SPEAR:
                    case ITEM_1H_AX:
                    case ITEM_CLUB:
                    case ITEM_ROD:
                    case ITEM_KATAR:
                    case ITEM_BOOK:
                    case ITEM_TYPE_COUNT:
                        delay        = delay * rates[mComboCount] / 100;
                        mMotionSpeed = speed[mComboCount];
                        break;
                    case ITEM_2H_SWORD:
                    case ITEM_2H_SPEAR:
                    case ITEM_2H_AX:
                    case ITEM_BOW:
                        delay        = delay * twoHanded[mComboCount] / 100;
                        mMotionSpeed = speed[mComboCount];
                        break;
                }
            }
            if (!Inventory::GetInstance()->HasArrows(this->GetAppearance().mUnitId) || delay > timer) {
                break;
            }
            fx32 duration = FX_MulInline(FX32_CONST(200 - mStats.GetAttackSpeed()), FX32_CONST(1.2));
            mAttackDelay  = duration;
            mAttackTimer  = 0;
            if (this->GetAppearance().mKind == CharacterAppearance::KIND_ENEMY) {
                s32 job             = this->GetAppearance().mJob;
                cEnemyData *enemies = cEnemyData::GetInstance();
                enemies->PlaySound(0, (u8) job);
            } else if (this->GetAppearance().mKind == CharacterAppearance::KIND_PLAYER) {
                Equipment weapon = *Inventory::GetInstance()->GetEquippedData(this->GetAppearance().mUnitId, 0);
                u8 sounds[12]    = {16, 17, 17, 18, 18, 19, 19, 20, 21, 22, 23, 24};
                if (weapon.mType == 0) {
                    gSoundManager->PlaySound(20);
                } else {
                    gSoundManager->PlaySound(sounds[weapon.mType - ITEM_KNIFE]);
                }
            }
            mActionTimer = duration;
            AttackMotion(this, 3);
            this->ResetCurrentAction();
            if (mManualAction != 20) {
                if ((gGameData->mOptions & (1 << mId)) && Inventory::GetInstance()->HasArrows(this->GetAppearance().mUnitId)) {
                    this->SetAction(1, 0);
                } else {
                    this->SetManualAction(0);
                    this->vfunc_58(0);
                    mEventMoveState = 0;
                    this->SetAction(4, 0);
                    FieldCursor::GetInstance()->Reset();
                }
            }
            break;
        }
    }
}

cAction::PartState cAction::GetPartState() {
    return mPart;
}

static inline cFieldMenuMap *GetFieldMap() {
    return static_cast<cFieldMenuMap *>(MenuManager::GetInstance()->GetSubMenu());
}

static inline bool CannotSeeTarget(cAction *unit, cCharacter *target) {
    bool hidden           = false;
    CharacterStats *stats = &unit->mStats;
    if (target->mStats.mConditions.IsActive(cCondition::STEALTH) && unit->mStats.mSettings.mRace != UnitSettings::RACE_DEMON &&
        unit->mStats.mSettings.mRace != UnitSettings::RACE_INSECT && !(stats->mSettings.mEnemyFlags & 0x10)) {
        hidden = true;
    }
    return hidden;
}

static inline void ReleaseCursor(cAction *unit) {
    if ((!Multiplayer::IsActive() || unit->mId == Multiplayer::GetLocalPlayerId()) &&
        !CAdvManager::GetInstance()->mScript->IsRunning()) {
        FieldCursor::GetInstance()->Reset();
        FieldCursor::GetInstance()->ClearTouch();
    }
}

static inline void OpenGimmick(cCharacter *target) {
    target->PlayMotion(14, FX32_ONE);
    target->SetFlag(cCharacter::FLAG_FIX_MOTION);
}

static inline void AdvanceGimmick(cCharacter *target, u32 step) {
    // The first comparison is redundant but the original has it.
    if (GetGameData()->mGimmickData[1] >= step - 1 && GetGameData()->mGimmickData[1] == step - 1) {
        gGameData->mGimmickData[1] = step;
        OpenGimmick(target);
        gSoundManager->PlaySound(57);
        if (gGameData->mGimmickData[0] == step) {
            gGameData->mFlags->Set(GameData::FLAG_SWITCHES);
            GetFieldMap()->ShowMessage(22, NULL, 0);
        }
    }
}

static inline const char *GetItemName(ItemType type, s32 id) {
    return cItemDatabase::GetInstance()->GetItem(type, id)->GetName();
}

bool cAction::vfunc_EC(fx32 &elapsed) {
    if (this->IsDead() == true) {
        return true;
    }
    if (mTargetId != -1) {
        cCharacter *target = gCharacterManager->GetCharacter(mTargetId);
        if (target) {
            bool hidden = CannotSeeTarget(this, target);
            if (target->IsDead() || hidden || !target->mStats.GetHp()) {
                if (mId >= 3) {
                    this->SetThreat(mTargetId, 0);
                }
                this->ClearFlag(FLAG_BATTLE_STANCE);
                bool reset = false;
                if (mManualAction != 20 && mManualAction == 2) {
                    this->SetManualAction(0);
                    this->vfunc_58(0);
                    mEventMoveState = 0;
                    this->ClearFlag(FLAG_BATTLE_STANCE);
                    FieldCursor::GetInstance()->Reset();
                    reset = true;
                }
                if (reset && this->GetAppearance().mUnitId == 0 && mTargetId >= 3) {
                    cCharacterManager *manager = gCharacterManager;
                    cCharacter *enemy          = manager->FindNearestEnemy(this->GetPosition());
                    if (enemy) {
                        u8 slot             = enemy->mId;
                        FieldCursor *cursor = FieldCursor::GetInstance();
                        cursor->SetUnit(slot, 2, true);
                        mTarget = enemy;
                        this->SetManualAction(2);
                        this->vfunc_58(1);
                        s32 weapon    = this->GetAppearance().mWeaponType;
                        fx32 distance = gCharacterManager->GetAttackRange(weapon, mPerson, &mAbilities);
                        weapon        = this->GetAppearance().mWeaponType;
                        fx32 retreat  = gCharacterManager->GetRetreatRange(weapon, mPerson, &mAbilities);
                        this->MoveToTarget(enemy->mId, distance, retreat, false);
                        mEventMoveState = 2;
                    }
                }
            }
        }
    }
    if (this->IsStanding() || this->IsWalking() || this->func_0204c074()) {
        if (mTargetId != -1) {
            cCharacter *target = gCharacterManager->GetCharacter(mTargetId);
            if (target) {
                const VecFx32 *pos = &target->GetPosition();
                mTargetDistance    = VEC_Distance(&this->GetPosition(), pos);
            } else {
                if (mCastTime > 0) {
                    mCommandTarget = -1;
                    this->ClearFlag(FLAG_BATTLE_STANCE);
                }
                this->ClearFlag(FLAG_BATTLE_STANCE);
                if (mManualAction != 20 && mManualAction == 2) {
                    this->SetManualAction(0);
                    this->vfunc_58(0);
                    mEventMoveState = 0;
                    this->ClearFlag(FLAG_BATTLE_STANCE);
                    FieldCursor::GetInstance()->Reset();
                }
            }
        }
        switch (mActionState) {
            case 0: {
                s32 action = mManualAction;
                if (action == 20) {
                    if (mHasCommand) {
                        mHasCommand = 0;
                        this->UpdateTarget();
                        break;
                    }
                    action = mCurrentAction;
                }
                switch (action) {
                    case 2:
                        this->UpdateDirection();
                        this->UpdateAttack(2, elapsed, MOTION_ATTACK_1);
                        break;
                    case 3: {
                        this->UpdateDirection();
                        this->Stand();
                        cAction *first  = static_cast<cAction *>(gCharacterManager->FindEnemy(84));
                        cAction *second = static_cast<cAction *>(gCharacterManager->FindEnemy(85));
                        // Original bug: both read the first part, so the second one is never checked.
                        PartState a        = first->GetPartState();
                        const PartState &b = first->GetPartState();
                        if (!a.mState && !b.mState) {
                            first->SetPartState(4);
                            second->SetPartState(4);
                            mActionTimer = FX32_CONST(240);
                            this->ResetCurrentAction();
                        }
                        break;
                    }
                    case 4:
                    case 5:
                    case 6: {
                        this->UpdateDirection();
                        this->Stand();
                        cAction *first  = static_cast<cAction *>(gCharacterManager->FindEnemy(84));
                        cAction *second = static_cast<cAction *>(gCharacterManager->FindEnemy(85));
                        // Original bug: both read the first part, so the second one is never checked.
                        PartState a        = first->GetPartState();
                        const PartState &b = first->GetPartState();
                        if (!a.mState && !b.mState) {
                            if (action == 5) {
                                first->SetPartState(5);
                                second->SetPartState(0);
                                first->SetDirection(mDirection);
                                second->SetDirection(mDirection);
                            }
                            if (action == 4) {
                                first->SetPartState(0);
                                second->SetPartState(5);
                                first->SetDirection(mDirection);
                                second->SetDirection(mDirection);
                            }
                            if (action == 6) {
                                first->SetPartState(5);
                                second->SetPartState(5);
                                first->SetDirection(mDirection);
                                second->SetDirection(mDirection);
                            }
                            mActionTimer = FX32_CONST(480);
                            this->ResetCurrentAction();
                        }
                        break;
                    }
                    case 7: {
                        this->UpdateDirection();
                        this->Stand();
                        cAction *first  = static_cast<cAction *>(gCharacterManager->FindEnemy(84));
                        cAction *second = static_cast<cAction *>(gCharacterManager->FindEnemy(85));
                        // Original bug: both read the first part, so the second one is never checked.
                        PartState a        = first->GetPartState();
                        const PartState &b = first->GetPartState();
                        if (!a.mState && !b.mState) {
                            first->SetPartState(6);
                            second->SetPartState(6);
                            mActionTimer = FX32_CONST(400);
                            this->ResetCurrentAction();
                        }
                        break;
                    }
                    case 1: {
                        cCharacter *target = gCharacterManager->GetCharacter(mTargetId);
                        if (target && target->IsDead() == false && !CAdvManager::GetInstance()->mScript->IsRunning()) {
                            Interaction *interaction = &target->mInteraction;
                            if (interaction->mTag == 0xfcfc00) {
                                const char *name = GetItemName((ItemType) interaction->mType, interaction->mItemId);
                                if (Inventory::GetInstance()->AddItem((ItemType) interaction->mType, interaction->mItemId,
                                                                      interaction->mCount, true, 1)) {
                                    GetFieldMap()->ShowMessage(2, name, 0);
                                    if (interaction->mFlag != -1) {
                                        gGameData->mFlags->Set(interaction->mFlag);
                                    }
                                    target->mStats.SetDead(true);
                                    OpenGimmick(target);
                                } else {
                                    GetFieldMap()->ShowMessage(10, name, 0);
                                }
                            } else if (interaction->mTag == 0xfdfd00) {
                                switch (target->mInteraction.mType) {
                                    case 0:
                                        if (!GetGameData()->mFlags->Test(mId + GameData::FLAG_SWITCHES)) {
                                            s32 count = 0, total = 0;
                                            GetGameData()->mFlags->Set(mId + GameData::FLAG_SWITCHES);
                                            for (s32 i = 0; i < 3; i++) {
                                                if (GetGameData()->mFlags->Test(i + GameData::FLAG_SWITCHES)) {
                                                    count++;
                                                }
                                                if (GetGameData()->mPartyIds[(u8) i] != -1) {
                                                    total++;
                                                }
                                            }
                                            if (count == total) {
                                                OpenGimmick(target);
                                                GetFieldMap()->ShowMessage(22, NULL, 0);
                                                gSoundManager->PlaySound(58);
                                            }
                                        }
                                        break;
                                    case 1: {
                                        s32 count = 0;
                                        if (!GetGameData()->IsGimmickCleared()) {
                                            for (s32 i = 0; i < GetGameData()->mGimmickData[0]; i++) {
                                                if (GetGameData()->mGimmickData[i + 1] == GetGameData()->mDungeonNo &&
                                                    !GetGameData()->mFlags->Test(i + GameData::FLAG_SWITCHES)) {
                                                    GetGameData()->mFlags->Set(i + GameData::FLAG_SWITCHES);
                                                    OpenGimmick(target);
                                                    gSoundManager->PlaySound(57);
                                                }
                                                if (GetGameData()->mFlags->Test(i + GameData::FLAG_SWITCHES)) {
                                                    count++;
                                                }
                                            }
                                            if (count == GetGameData()->GetGimmickData()[0] &&
                                                GetGameData()->IsGimmickCleared()) {
                                                GetFieldMap()->ShowMessage(22, NULL, 0);
                                            }
                                        }
                                        break;
                                    }
                                    case 2:
                                        AdvanceGimmick(target, 1);
                                        break;
                                    case 3:
                                        AdvanceGimmick(target, 2);
                                        break;
                                    case 4:
                                        AdvanceGimmick(target, 3);
                                        break;
                                }
                            } else if (gGameData->mMode != 6 && target->mScriptFile[0]) {
                                cCharacter *player = gCharacterManager->GetCharacter(Multiplayer::GetLocalPlayerId());
                                if (player) {
                                    target->ClearFlag(FLAG_BATTLE_STANCE);
                                    FieldCursor::GetInstance()->ClearTouch();
                                    player->mEventMoveState = 8;
                                }
                                CAdvManager::GetInstance()->mScript->Start(target->mScriptFile);
                            }
                        }
                        mActionTimer = 0;
            // Fall through to the idle action.
                    }
                    case 0:
                    case 11:
                        if (mActionTimer <= 0) {
                            this->UseCharacterCollision();
                            mActionPending = 0;
                            this->Stand();
                            if (mEventMoveState != 8) {
                                mEventMoveState = 0;
                            }
                            mMoveSoundPending = -1;
                            if (mManualAction != 20) {
                                this->vfunc_58(0);
                                this->SetManualAction(0);
                                ReleaseCursor(this);
                            }
                        } else {
                            if (action != 11) {
                                this->UseCharacterCollision();
                            } else {
                                this->UseWallCollision();
                            }
                            this->Stand();
                            mActionTimer -= elapsed;
                            if (mActionTimer < 0) {
                                mActionTimer = 0;
                            }
                        }
                        break;
                    case 8:
                        switch (mCastState) {
                            case 0:
                                mCastState      = 1;
                                mEventMoveState = 5;
                                break;
                            case 1:
                                this->UpdateDirection();
                                if (mCastTime <= 0) {
                                    mCastTime       = 0;
                                    mCastState      = 2;
                                    mEventMoveState = 6;
                                } else {
                                    mCastTime -= elapsed;
                                }
                                break;
                            case 2:
                                break;
                        }
                        break;
                    case 9:
                        mActionPending                    = 0;
                        gCharacterManager->mSummonPending = 1;
                        break;
                    case 10:
                        break;
                }
                break;
            }
            case 1: {
                cCondition *conditions = &mStats.mConditions;
                if (conditions->HasExclusive() || mCancelMove) {
                    this->UseCharacterCollision();
                    this->SetAction(0, 0);
                    this->CancelAction();
                    mCancelMove = 0;
                    if (mEventMoveState == 7) {
                        this->ClearFlag(FLAG_CAST_PENDING);
                    }
                    break;
                }
                this->UseWallCollision();
                VecFx32 pos = this->GetPosition();
                VecFx32 goal;
                if (mFollowTarget == 1) {
                    if (mTargetId != -1) {
                        cCharacter *target = gCharacterManager->GetCharacter(mTargetId);
                        if (!target) {
                            this->ResetCurrentAction();
                            this->StopMoving();
                            mActionTimer = FX32_CONST(40);
                            break;
                        }
                        bool hidden = CannotSeeTarget(this, target);
                        if (!target->mStats.GetHp() || (mActionTimer <= 0 && mEventMoveState != 2) || hidden) {
                            this->ResetCurrentAction();
                            this->StopMoving();
                            mActionTimer = FX32_CONST(40);
                            break;
                        }
                        goal = target->GetPosition();
                        mActionTimer -= elapsed;
                        if (mActionTimer < 0) {
                            mActionTimer = 0;
                        }
                    } else {
                        this->ResetCurrentAction();
                        this->StopMoving();
                        break;
                    }
                } else {
                    goal = mDestination;
                }
                SnapActionDirection(FX_Atan2Idx(((goal.x - pos.x) >> 8) << 3, ((goal.z - pos.z) >> 8) << 3));
                fx32 height     = pos.y < goal.y ? goal.y - pos.y : pos.y - goal.y;
                pos.y           = 0;
                goal.y          = 0;
                mTargetDistance = VEC_Distance(&pos, &goal);
                if (mTargetDistance <= mStopDistance && height < FX32_CONST(0.45)) {
                    this->UpdateDirection();
                    this->StopMoving();
                    break;
                }
                if (height < FX32_CONST(0.45) && (!this->AvoidWall(goal) || mBits.mNoWallCollision)) {
                    if (mMoveSoundPending) {
                        if (this->GetAppearance().mKind == CharacterAppearance::KIND_ENEMY && !mSoundDelay) {
                            s32 job             = this->GetAppearance().mJob;
                            cEnemyData *enemies = cEnemyData::GetInstance();
                            enemies->PlaySound(2, (u8) job);
                            mSoundDelay = 30;
                        }
                        mMoveSoundPending = 0;
                    }
                    this->Walk();
                } else {
                    this->ResetCurrentAction();
                    this->StopMoving();
                    this->UseCharacterCollision();
                    if (mEventMoveState == 7) {
                        this->ClearFlag(FLAG_CAST_PENDING);
                    }
                    if (mManualAction != 20) {
                        this->SetManualAction(0);
                        this->vfunc_58(0);
                        mEventMoveState = 0;
                        ReleaseCursor(this);
                    }
                }
                break;
            }
            case 2: {
                cCondition *conditions = &mStats.mConditions;
                if (conditions->HasExclusive()) {
                    this->SetAction(0, 0);
                    this->UseCharacterCollision();
                    this->CancelAction();
                    break;
                }
                VecFx32 pos = this->GetPosition();
                VecFx32 goal;
                if (mFollowTarget == 1) {
                    if (mTargetId != -1) {
                        cCharacter *target = gCharacterManager->GetCharacter(mTargetId);
                        if (!target) {
                            this->ResetCurrentAction();
                            this->StopMoving();
                            break;
                        }
                        bool hidden = CannotSeeTarget(this, target);
                        if (!target->mStats.GetHp() || hidden) {
                            this->ResetCurrentAction();
                            this->StopMoving();
                            break;
                        }
                        goal = target->GetPosition();
                    } else {
                        this->Walk();
                        this->UseWallCollision();
                        break;
                    }
                } else {
                    goal = mDestination;
                }
                s32 angle = FX_Atan2Idx(goal.x - pos.x, goal.z - pos.z);
                fx32 distance;
                cApfBin *map = &cMap::GetInstance()->mApf;
                distance     = -(this->GetSize()->mRadius + 128);
                cApfBin::WallHit hit;
                VecFx32 dir = {};
                dir.x       = FX_SinIdx(angle);
                dir.z       = FX_CosIdx(angle);
                VEC_MultAdd(distance, &dir, &this->GetPosition(), &dir);
                if (!map->IntersectWalls(&hit, this->GetPosition(), dir)) {
                    mTargetDirection = angle - 0x8000;
                    this->TurnTo(mTargetDirection);
                    if (mRetreatDistance >= VEC_Distance(&pos, &goal)) {
                        this->Walk();
                        this->UseWallCollision();
                        break;
                    }
                }
                if (!mStats.mConditions.IsActive(cCondition::CONFUSION)) {
                    this->UpdateDirection();
                }
                this->StopMoving();
                break;
            }
            case 4:
                if (mActionTimer <= 0) {
                    this->SetAction(0, 0);
                } else {
                    mActionTimer -= elapsed;
                    if (mActionTimer < 0) {
                        mActionTimer = 0;
                    }
                }
                break;
            case 3:
                if (mActionTimer <= 0 || this->WallAhead()) {
                    this->Stand();
                    this->SetAction(0, 0);
                    this->UseCharacterCollision();
                } else {
                    this->TurnTo(mWalkDirection);
                    this->Walk();
                    this->UseWallCollision();
                    mActionTimer -= elapsed;
                    if (mActionTimer < 0) {
                        mActionTimer = 0;
                    }
                }
                break;
        }
    }
    return true;
}

bool cAction::WallAhead() {
    fx32 size = this->vfunc_34() + 256;
    u16 angle = mDirection;
    cApfBin::WallHit hit;
    VecFx32 dir = {};
    dir.x       = FX_SinIdx(angle);
    dir.z       = FX_CosIdx(angle);
    VecFx32 end;
    VEC_MultAdd(size, &dir, &this->GetPosition(), &end);
    cMap *map = cMap::GetInstance();
    if (map->IntersectWalls(&hit, this->GetPosition(), end)) {
        return true;
    }
    return false;
}

void cAction::SetAction(s32 state, s32 arg) {
    mActionState = state;
    switch (state) {
        case 0:
            break;
        case 2:
            mActionTimer = FX32_CONST(20);
            mUnk_13A4    = mUnk_13A4 == -1 ? 1 : -1;
            break;
        case 4:
            break;
    }
}

void cAction::SetThink(u8 value) {
    if (value != mThink) {
        mActionPending = 0;
    }
    mThink = value;
}

void cAction::SetManualAction(u8 arg) {
    if (mManual == 1) {
        mManualAction = arg;
    }
}

void cAction::Move(cVecFx32 pos, fx32 range, bool force, bool noRetreat, bool retreat) {
    cCondition *conditions = &mStats.mConditions;
    if (conditions->HasExclusive()) {
        this->SetAction(0, 0);
        this->CancelAction();
        return;
    }
    mDestination    = pos;
    mFollowTarget   = 0;
    mTargetDistance = VEC_Distance(&this->GetPosition(), &pos);
    mTargetRadius   = 0;
    this->SetAction(0, 0);
    if (CAdvManager::GetInstance()->mScript->IsRunning()) {
        mActionTimer = 0;
    } else {
        mActionTimer = FX32_CONST(600);
    }
    mStopDistance = range / 256;
    if (mStopDistance < mTargetDistance) {
        if (mTargetDistance - mStopDistance > FX32_CONST(0.1) || force) {
            this->SetAction(1, 0);
        }
    } else if (mId != Multiplayer::GetLocalPlayerId()) {
        if (retreat) {
            mRetreatDistance = mStopDistance;
            this->SetAction(2, 0);
        } else if (!noRetreat && mStopDistance - mTargetDistance > FX32_CONST(0.1)) {
            mRetreatDistance = mTargetDistance;
            this->SetAction(2, 0);
        }
    }
}

void cAction::Retreat(cVecFx32 pos, s32 range) {
    mDestination     = pos;
    mFollowTarget    = 0;
    mTargetDistance  = VEC_Distance(&this->GetPosition(), &pos);
    mTargetRadius    = 0;
    mActionTimer     = FX32_CONST(600);
    mStopDistance    = range / 256;
    mRetreatDistance = mTargetDistance * 2;
    this->SetAction(2, 0);
}

cVecFx32 cAction::GetDestination() {
    return mDestination;
}

void cAction::MoveToTarget(s32 target, fx32 range, bool noRetreat) {
    this->MoveToTarget(target, range, range, noRetreat);
}

void cAction::MoveToTarget(s32 target, fx32 range, fx32 distance, bool noRetreat) {
    cCondition *conditions = &mStats.mConditions;
    if (conditions->HasExclusive()) {
        this->SetAction(0, 0);
        this->CancelAction();
        return;
    }
    this->SetAction(0, 0);
    cCharacter *character = gCharacterManager->GetCharacter(target);
    if (!character) {
        return;
    }
    mTargetId          = target;
    mFollowTarget      = 1;
    const VecFx32 *pos = &character->GetPosition();
    mTargetDistance    = VEC_Distance(&this->GetPosition(), pos);
    mStopDistance      = range / 256;
    mActionTimer       = FX32_CONST(600);
    if (target == mId) {
        return;
    }
    if (mStopDistance < mTargetDistance) {
        if (mTargetDistance - mStopDistance > FX32_CONST(0.1)) {
            this->SetAction(1, 0);
        }
    } else if (!noRetreat && distance / 256 - mTargetDistance > FX32_CONST(0.1)) {
        mStopDistance    = distance / 256;
        mRetreatDistance = mStopDistance;
        this->SetAction(2, 0);
    }
}

u8 cAction::FindPartySlot(s32 id) {
    s32 i;
    cCharacterManager *manager = gCharacterManager;
    for (i = 0; i < 3; i++) {
        cCharacter *character = manager->GetCharacter(i);
        if (character) {
            s32 unit = character->GetAppearance().mUnitId;
            if (unit == id) {
                return i;
            }
        }
    }
    return 255;
}

void cAction::QueueCommand(u8 type, s8 target, s32 skill, u8 level, fx32 duration) {
    mCommand       = type;
    mCommandTarget = target;
    mCommandSkill  = skill;
    mCommandLevel  = level;
    mHasCommand    = 1;
    if (mCommand != 0 && mCommand != 8 && mCommand != 2) {
        mActionTimer = duration;
        if (mActionTimer <= 0) {
            mActionTimer = FX32_CONST(600);
        }
    }
    this->SetAction(0, 0);
}

void cAction::QueueMove(u8 type, u16 angle, fx32 duration) {
    mCommand       = type;
    mWalkDirection = angle;
    mActionTimer   = duration;
    mHasCommand    = 1;
    if (type == 0) {
        this->SetAction(4, 0);
        this->Stand();
    } else {
        this->SetAction(3, 0);
    }
}

s32 cAction::TurnTo(u16 direction) {
    this->func_020aadcc();
    mLastDirection = direction;
    this->SetDirection(mLastDirection);
    return 0;
}

u16 cAction::GetTargetDirection() {
    VecFx32 start = this->GetPosition();
    VecFx32 end   = this->GetPosition();
    if (mFollowTarget == 1) {
        cCharacter *target = gCharacterManager->GetCharacter(mTargetId);
        if (!target) {
            end = this->GetPosition();
        } else {
            end = target->GetPosition();
        }
    } else {
        end = mDestination;
    }
    return FX_Atan2Idx(end.x - start.x, end.z - start.z);
}

s32 cAction::UpdateDirection() {
    u16 angle;
    if (mFollowTarget == 1 && mTargetId == -1) {
        if (mLastDirection == mDirection) {
            mTargetDirection = 0xe000;
        }
        angle = mTargetDirection;
    } else {
        mTargetDirection = this->GetTargetDirection();
        angle            = mTargetDirection;
    }
    return this->TurnTo(angle);
}

fx32 cAction::func_020aadcc() {
    return FX32_ONE;
}

void cAction::Roll() {
    mRoll = RandomRangeInclusive(0, 100);
}

void cAction::ResetCurrentAction() {
    mCurrentAction = 0;
}

s8 cAction::FindEnemyNearLeader(bool requireThreat) {
    s8 result          = -1;
    cCharacter *leader = gCharacterManager->GetCharacter(0);
    for (u32 i = this->vfunc_DC(); i <= this->vfunc_E0(); i++) {
        cAction *enemy = static_cast<cAction *>(gCharacterManager->GetCharacter(i));
        if (!enemy || !enemy->mStats.GetHp()) {
            continue;
        }
        const VecFx32 *pos = &enemy->GetPosition();
        if (VEC_Distance(&leader->GetPosition(), pos) < FX32_CONST(350) / 256) {
            if (requireThreat && !enemy->UpdateThreat()) {
                continue;
            }
            result = i;
            break;
        }
    }
    return result;
}

static inline bool ChooseRuleAction(cAction *unit, const cThinkData::Rule *rule, u8 level, bool delay) {
    switch (rule->mAction) {
        case 0:
            unit->mChosenAction = 2;
            break;
        case 1: {
            u8 id                 = unit->mId;
            SkillManager *manager = SkillManager::GetInstance();
            if (!manager->CanUse(rule->mSkill, level - 1, id, false, 5)) {
                return false;
            }
            unit->mChosenAction = 8;
            unit->mChosenSkill  = rule->mSkill;
            unit->mChosenLevel  = level - 1;
            if (delay) {
                unit->mRuleSkillDelay = 150;
            }
            break;
        }
    }
    return true;
}

bool cAction::CheckRules(fx32 &elapsed, s32 enemy) {
    if (mActionPending) {
        return false;
    }
    if (mFollowAlpha < 31) {
        return false;
    }
    if (mStats.mConditions.IsActive(cCondition::CONFUSION)) {
        return false;
    }
    bool useSkills = true;
    bool earlyHeal = false;
    u8 level;
    const cThinkData::Rule *rules;
    s32 count;
    if (enemy == 1) {
        cThinkData::EnemyTable *table = cThinkData::GetInstance()->mEnemies;
        rules                         = table->mRules;
        count                         = table->mCounts[0];
    } else {
        u8 person                         = mPerson;
        u8 job                            = mJob;
        cThinkData *think                 = cThinkData::GetInstance();
        cThinkData::CharacterTable *table = &think->mCharacters[job][person];
        count                             = table->mCounts[0];
        rules                             = table->mRules;
        if (!mIgnoreOrders) {
            if (mTactics == 2 || mTactics == 4 || mTactics == 11) {
                useSkills = false;
            } else if (mTactics == 7) {
                earlyHeal = true;
            }
        }
    }
    if (mSkillDelay) {
        useSkills = false;
    }
    const cThinkData::Rule *rule = rules;
    for (s32 i = 0; i < count; i++, rule++) {
        level = 0;
        if (rule->mSkill) {
            if (!useSkills) {
                continue;
            }
            if (!gGameData->mFlags->Test(GameData::FLAG_AI_SKILLS) && gGameData->mProgress < 105) {
                continue;
            }
            if (rule->mSkill == 69 || rule->mSkill == 168) {
                if (mStats.GetInt() < 8 || mRuleSkillDelay) {
                    continue;
                }
            }
            if (rule->mSkill == 169 && mStats.GetInt() < 8) {
                continue;
            }
            level = mAbilities.GetSkillLevel(rule->mSkill);
            if (!level || level > 8) {
                continue;
            }
        }
        switch (rule->mTarget) {
            case 12:
            case 29:
            case 32: {
                u8 limit = rule->mLimit;
                if ((rule->mTarget == 12 || rule->mTarget == 32) && earlyHeal) {
                    limit += 20;
                    if (limit > 90) {
                        limit = 90;
                    }
                }
                s32 first     = this->vfunc_E4();
                s32 last      = this->vfunc_E8();
                mChosenTarget = this->FindLowTarget((s8) rule->mTarget, limit, first, last);
                if (mChosenTarget == -1) {
                    continue;
                }
                return ChooseRuleAction(this, rule, level, enemy == 1);
            }
            case 13:
                if (mStats.mBase.mSp * 100 / mStats.mBase.mMaxSp <= rule->mLimit) {
                    mAvoidSkills = 1;
                    return false;
                }
                break;
            case 33:
                if (mStats.mBase.mSp * 100 / mStats.mBase.mMaxSp <= rule->mLimit) {
                    mAvoidSupportSkills = 1;
                    return false;
                }
                break;
            case 21:
            case 22:
            case 23: {
                s32 first     = this->vfunc_E4();
                s32 last      = this->vfunc_E8();
                mChosenTarget = this->FindAttacker((s8) rule->mTarget, rule->mLimit, first, last);
                if (mChosenTarget == -1) {
                    continue;
                }
                return ChooseRuleAction(this, rule, level, false);
            }
            case 24:
            case 25:
            case 26:
            case 27:
            case 28: {
                s32 first     = this->vfunc_E4();
                s32 last      = this->vfunc_E8();
                mChosenTarget = this->FindConditionTarget((s8) rule->mTarget, first, last);
                if (mChosenTarget == -1) {
                    continue;
                }
                return ChooseRuleAction(this, rule, level, false);
            }
        }
    }
    return false;
}

static inline bool IsStolen(cCharacter *character) {
    if (character->mBits.mStolen) {
        return true;
    }
    return false;
}

bool cAction::ChoosePartyAction(fx32 &elapsed) {
    if (mActionPending) {
        return false;
    }
    if (mFollowAlpha < 31) {
        return false;
    }
    if (mStats.mConditions.IsActive(cCondition::CONFUSION)) {
        return false;
    }
    s32 person        = mPerson;
    s32 job           = mJob;
    cThinkData *think = cThinkData::GetInstance();
    s8 rule           = think->ChooseTarget(job, person);
    bool fixed        = false;
    if (!mIgnoreOrders) {
        switch (mTactics) {
            case 0: {
                s8 target = static_cast<cAction *>(gCharacterManager->GetCharacter(0))->mTargetId;
                if (target != -1) {
                    mChosenTarget = target;
                    fixed         = true;
                }
                break;
            }
            case 1: {
                u32 first     = this->vfunc_DC();
                mChosenTarget = this->FindTargetByStats(0, first, this->vfunc_E0());
                fixed         = true;
                break;
            }
            case 8:
                rule = 31;
                break;
            case 3:
            case 4:
                fixed = true;
                break;
        }
    }
    if (!fixed) {
        mChosenTarget = this->FindTarget(rule);
    }
    if (mOrderedTarget == 255 && mChosenTarget == -1) {
        return false;
    }
    bool adjust = false;
    if (!mIgnoreOrders && mTactics == 12) {
        adjust = true;
    }
    person     = mPerson;
    job        = mJob;
    think      = cThinkData::GetInstance();
    s32 action = think->ChooseAction(job, person, adjust);
    if (!mIgnoreOrders) {
        if (mTactics == 2 && action == 1) {
            action = 0;
        }
        if (mTactics != 5 && mAvoidSkills && action == 1) {
            action = 0;
        }
    }
    switch (action) {
        case 0:
            mChosenAction = 2;
            break;
        case 1:
            if (gGameData->mFlags->Test(GameData::FLAG_AI_SKILLS) || gGameData->mProgress >= 105) {
                if (mSkillDelay) {
                    return false;
                }
                mChosenAction     = 8;
                u16 trust         = mStats.mSettings.mTrust;
                cChrParam *params = cChrParam::GetInstance();
                s32 group         = params->GetTrustLevel(trust);
                person            = mPerson;
                job               = mJob;
                think             = cThinkData::GetInstance();
                s32 choice        = think->ChooseSkill(job, person, group);
                if (!mIgnoreOrders) {
                    switch (mTactics) {
                        case 7:
                            choice = 2;
                            break;
                        case 9:
                            if (choice == 6) {
                                choice = 1;
                            }
                            break;
                        case 10:
                            if (mChosenTarget != -1 || mOrderedTarget != 255) {
                                s8 target = mChosenTarget;
                                if (target == -1) {
                                    target = mOrderedTarget;
                                }
                                cCharacter *character = gCharacterManager->GetCharacter(target);
                                if (character && mAbilities.GetSkillLevel(92) != 255 && IsStolen(character) == false) {
                                    choice = 19;
                                }
                            }
                            break;
                        case 11:
                            if (choice == 2 || choice == 7 || choice == 17) {
                                choice = 1;
                            }
                            break;
                    }
                }
                if (mAvoidSupportSkills && choice == 2) {
                    choice = 1;
                }
                if (this->ChooseSkill(choice) < 0) {
                    return false;
                }
            } else {
                mChosenAction = 0;
                mActionTimer  = FX32_CONST(mIdleDuration);
            }
            break;
        case 2:
            mChosenAction = 0;
            mActionTimer  = FX32_CONST(mIdleDuration);
            break;
    }
    return true;
}

bool cAction::ChooseIdleAction() {
    if (mActionPending || (mStats.mSettings.mEnemyFlags & 0x100)) {
        return false;
    }
    switch (RandomRangeInclusive(0, 1)) {
        case 0: {
            u32 delay        = mIdleDuration;
            f32 frames       = (delay > 0 ? delay * FX32_ONE + 0.5f : delay * FX32_ONE - 0.5f);
            u8 id            = mId;
            Network *network = Network::GetInstance();
            network->SendIdle(id, frames);
            break;
        }
        case 1: {
            if (!this->CanUseMotion(MOTION_WALK, 0)) {
                return false;
            }
            u32 delay        = mWalkDuration;
            u16 angle        = RandomRangeInclusive(0, 0xffff) & 0xe000;
            f32 frames       = (delay > 0 ? delay * FX32_ONE + 0.5f : delay * FX32_ONE - 0.5f);
            u8 id            = mId;
            Network *network = Network::GetInstance();
            network->SendWalk(id, angle, frames);
            if (this->GetAppearance().mKind == CharacterAppearance::KIND_ENEMY && !mSoundDelay) {
                s32 job             = this->GetAppearance().mJob;
                cEnemyData *enemies = cEnemyData::GetInstance();
                enemies->PlaySound(2, (u8) job);
                mSoundDelay = 30;
            }
            break;
        }
    }
    mActionPending = 1;
    return true;
}

bool cAction::ChooseEnemyAction(fx32 &elapsed) {
    if (mActionPending) {
        return false;
    }
    if (mStats.mConditions.IsActive(cCondition::CONFUSION)) {
        return false;
    }
    bool second = false;
    if (this->GetAppearance().mJob == 80) {
        if (mStats.GetHp() * 100 / mStats.GetMaxHp() <= 30) {
            second = true;
        }
    } else if (this->GetAppearance().mJob == 79) {
        if (mStats.GetHp() * 100 / mStats.GetMaxHp() <= 50) {
            second = true;
        }
    }
    s32 job           = this->GetAppearance().mJob;
    cThinkData *think = cThinkData::GetInstance();
    s32 target        = this->FindTarget(think->ChooseEnemyTarget((u8) job, second));
    if (target != -1) {
        mChosenTarget = target;
    } else {
        return false;
    }
    job           = this->GetAppearance().mJob;
    think         = cThinkData::GetInstance();
    s32 action    = think->ChooseEnemyAction((u8) job, second);
    fx32 duration = 0;
    switch (action) {
        case 0:
            mChosenAction = 2;
            duration      = FX32_CONST(RandomRangeInclusive(60, 90));
            break;
        case 1:
            if (mSkillDelay) {
                return false;
            }
            mChosenAction = 8;
            job           = this->GetAppearance().mJob;
            think         = cThinkData::GetInstance();
            if (this->ChooseSkill(think->ChooseEnemySkill((u8) job, second)) < 0) {
                return false;
            }
            break;
        case 3:
            mChosenAction = 9;
            break;
        case 4:
            mChosenAction = 3;
            break;
        case 5:
            if (mSkillDelay) {
                return false;
            }
            mChosenAction = 4;
            break;
        case 6:
            if (mSkillDelay) {
                return false;
            }
            mChosenAction = 5;
            break;
        case 7:
            if (mSkillDelay) {
                return false;
            }
            mChosenAction = 6;
            break;
        case 8:
            if (mSkillDelay) {
                return false;
            }
            mChosenAction = 7;
            break;
    }
    mChoiceDuration = duration;
    return true;
}

void cAction::UpdateTarget() {
    mTargetId = mCommandTarget;
    if (mTargetId == -1) {
        return;
    }
    cCharacter *character = gCharacterManager->GetCharacter(mTargetId);
    if (character) {
        mTargetRadius   = character->GetSize()->mRadius;
        mTargetDistance = VEC_Distance(&this->GetPosition(), &character->GetPosition());
        mDestination    = character->GetPosition();
    } else {
        return;
    }
    mCurrentAction = mCommand;
    if (!Inventory::GetInstance()->HasArrows(this->GetAppearance().mUnitId)) {
        mCurrentAction = 0;
    }
    switch (mCurrentAction) {
        case 0:
            break;
        case 8:
            this->StartTargetSkill();
            break;
        case 2: {
            s32 weapon    = this->GetAppearance().mWeaponType;
            fx32 distance = gCharacterManager->GetAttackRange(weapon, mPerson, &mAbilities);
            weapon        = this->GetAppearance().mWeaponType;
            fx32 retreat  = gCharacterManager->GetRetreatRange(weapon, mPerson, &mAbilities);
            mFollowTarget = 1;
            this->MoveToTarget(mTargetId, distance, retreat, false);
            break;
        }
    }
}

void cAction::StartTargetSkill() {
    s32 skill             = mCommandSkill;
    u8 level              = mCommandLevel;
    u8 id                 = mId;
    SkillManager *manager = SkillManager::GetInstance();
    manager->StartSkill(skill, level, id, mTargetId, mDestination);
    s32 time     = cSkillDatabase::GetInstance()->GetSkill(skill)->GetLevel(level)->mCastTime;
    mActionTimer = FX32_CONST(time + 60);
    mSkillDelay  = 150;
}

void cAction::AddThreat(u8 slot, fx32 amount) {
    this->SetThreat(slot, mThreat[slot] + amount);
}

void cAction::SetThreat(u8 slot, fx32 amount) {
    if (slot >= 3) {
        return;
    }
    mThreat[slot] = amount;
    if (mThreat[slot] > FX32_CONST(65535)) {
        mThreat[slot] = FX32_CONST(65535);
    }
    if (mThreat[slot] < 0) {
        mThreat[slot] = FX32_ONE;
    }
    bool found = false;
    if (mThreat[slot] > 0) {
        found = true;
    }
    for (s32 i = 0; i < 3; i++) {
        if (i != slot && mThreat[slot] < mThreat[i]) {
            mTargetId = i;
            found     = true;
        }
    }
    if (!found) {
        mTargetId = -1;
    }
}

bool cAction::UpdateThreat() {
    if (FadeManager::GetInstance()->mFading || gGameData->GetDungeonSyncPhase()) {
        return false;
    }
    for (s32 i = 0; i < 3; i++) {
        if (mThreat[(u8) i] <= 0) {
            continue;
        }
        cCharacter *member = gCharacterManager->GetCharacter(i);
        if (!member || member->IsDead()) {
            continue;
        }
        const VecFx32 *pos    = &this->GetPosition();
        fx32 distance         = VEC_Distance(&member->GetPosition(), pos);
        CharacterStats *stats = &mStats;
        if (distance <= FX32_CONST(mAggroRange) / 256 || (stats->mSettings.mEnemyFlags & 2) || mThreatTimer) {
            return true;
        }
        this->SetThreat(i, 0);
    }
    bool found             = false;
    CharacterStats *traits = &mStats;
    if ((traits->mSettings.mEnemyFlags & 1) || (traits->mSettings.mEnemyFlags & 2)) {
        for (s32 i = 0; i < 3; i++) {
            cCharacter *member = gCharacterManager->GetCharacter(i);
            if (!member || member->IsDead()) {
                continue;
            }
            const VecFx32 *pos      = &this->GetPosition();
            fx32 distance           = VEC_Distance(&member->GetPosition(), pos);
            CharacterStats *current = &mStats;
            if (distance <= FX32_CONST(mAggroRange) / 256 || (current->mSettings.mEnemyFlags & 2) || mThreatTimer) {
                this->SetThreat(i, FX32_CONST(5));
                found = true;
            }
        }
    }
    if (found) {
        return true;
    }

    if (traits->mSettings.mEnemyFlags & 8) {
        for (s32 i = 0; i < 3; i++) {
            cCharacter *member = gCharacterManager->GetCharacter(i);
            if (!member || member->IsDead()) {
                continue;
            }
            const VecFx32 *pos = &this->GetPosition();
            fx32 distance      = VEC_Distance(&member->GetPosition(), pos);
            if (distance <= FX32_CONST(mAggroRange) / 256 && member->mEventMoveState == 5) {
                this->SetThreat(i, FX32_CONST(5));
                return true;
            }
        }
    }

    if (traits->mSettings.mEnemyFlags & 4) {
        for (s32 i = 3; i < 13; i++) {
            cAction *enemy = static_cast<cAction *>(gCharacterManager->GetCharacter(i));
            if (!enemy || enemy->IsDead()) {
                continue;
            }
            if (enemy->GetAppearance().mJob != this->GetAppearance().mJob) {
                continue;
            }
            const VecFx32 *pos = &this->GetPosition();
            fx32 distance      = VEC_Distance(&enemy->GetPosition(), pos);
            if (distance <= FX32_CONST(mAggroRange) / 256) {
                s32 target = enemy->GetThreatTarget();
                if (target != -1) {
                    this->SetThreat(target, FX32_CONST(5));
                    return true;
                }
            }
        }
    }
    return false;
}

s32 cAction::GetThreatTarget() {
    fx32 best = 0;
    s8 target = -1;
    for (s32 i = 0; i < 3; i++) {
        cCharacter *character = gCharacterManager->GetCharacter(i);
        if (!character) {
            continue;
        }
        fx32 height = this->GetPosition().y - character->GetPosition().y;
        if (height < FX32_CONST(-0.45) || height > FX32_CONST(0.45)) {
            continue;
        }
        CharacterStats *stats = &mStats;
        if (character->mStats.mConditions.IsActive(cCondition::STEALTH) &&
            mStats.mSettings.mRace != UnitSettings::RACE_DEMON && mStats.mSettings.mRace != UnitSettings::RACE_INSECT &&
            !(stats->mSettings.mEnemyFlags & 0x10)) {
            continue;
        }
        fx32 threat = mThreat[(u8) i];
        if (threat > 0 && best < threat) {
            best   = mThreat[i];
            target = i;
        }
    }
    return target;
}

static inline s16 SelectSkill(cAction *unit, s32 skill, u8 level) {
    unit->mChosenSkill = skill;
    unit->mChosenLevel = level;
    return unit->mChosenSkill;
}

static inline s16 SelectSkill(cAction *unit, cChrAbility *abilities) {
    unit->mChosenSkill = abilities->mSelectedSkill;
    unit->mChosenLevel = abilities->mSelectedLevel - 1;
    return unit->mChosenSkill;
}

s32 cAction::ChooseSkill(s32 rule) {
    s16 skill = -1;
    if (mChosenTarget == -1 && mOrderedTarget == 255) {
        return -1;
    }
    cChrAbility *abilities = &mAbilities;
    s8 target              = mChosenTarget;
    if (target == -1) {
        target = mOrderedTarget;
    }
    cCharacter *character = gCharacterManager->GetCharacter(target);
    if (!character) {
        return -1;
    }
    bool enemy            = this->GetAppearance().mKind == CharacterAppearance::KIND_ENEMY;
    CharacterStats *stats = &character->mStats;
    switch (rule) {
        case 0:
            if (abilities->SelectAttackSkill()) {
                skill = SelectSkill(this, abilities);
            }
            break;
        case 1:
            if (abilities->SelectHighestWeight()) {
                skill = SelectSkill(this, abilities);
            }
            break;
        case 2: {
            bool selected;
            if (enemy && mSupportSkillDelay) {
                selected = abilities->SelectHighestWeight();
            } else {
                selected = abilities->SelectSupportSkill();
            }
            if (selected) {
                skill = SelectSkill(this, abilities);
                if (enemy && !mSupportSkillDelay) {
                    mSupportSkillDelay = 6;
                }
            }
            break;
        }
        case 10:
            if (abilities->SelectHighestSpCost()) {
                skill = SelectSkill(this, abilities);
            }
            break;
        case 4:
            if (abilities->SelectHighestPriority()) {
                skill = SelectSkill(this, abilities);
            }
            break;
        case 5: {
            if (abilities->SelectEffectiveElement(stats->mSettings.mElementRates)) {
                skill = SelectSkill(this, abilities);
            }
            break;
        }
        case 22:
        case 23: {
            if (abilities->SelectStrongestEffective(stats->mSettings.mElementRates)) {
                skill = SelectSkill(this, abilities);
            }
            break;
        }
        case 6:
            if (abilities->SelectTrap()) {
                skill = SelectSkill(this, abilities);
            }
            break;
        case 11:
            if (abilities->SelectLowestSpCost()) {
                skill = SelectSkill(this, abilities);
            }
            break;
        case 7:
            if (abilities->SelectBarrier()) {
                skill = SelectSkill(this, abilities);
            }
            break;
        case 16: {
            if (abilities->SelectStrongestOfElement(stats->mSettings.mElementRates, 5)) {
                skill = SelectSkill(this, abilities);
            }
            break;
        }
        case 12:
            if (abilities->SelectElement(3)) {
                skill = SelectSkill(this, abilities);
            }
            break;
        case 13:
            if (abilities->SelectElement(2)) {
                skill = SelectSkill(this, abilities);
            }
            break;
        case 14:
            if (abilities->SelectElement(1)) {
                skill = SelectSkill(this, abilities);
            }
            break;
        case 15:
            if (abilities->SelectElement(4)) {
                skill = SelectSkill(this, abilities);
            }
            break;
        case 17: {
            s32 level = abilities->GetSkillLevel(136);
            if (level == 255) {
                break;
            }
            ElementRates rates = stats->mSettings.mElementRates;
            u8 best            = 0;
            u8 index           = 0;
            if (rates.mValues[4] > best && rates.mValues[4] >= 100) {
                best  = rates.mValues[4];
                index = 0;
            }
            if (rates.mValues[3] > best && rates.mValues[3] >= 100) {
                best  = rates.mValues[3];
                index = 1;
            }
            if (rates.mValues[2] > best && rates.mValues[2] >= 100) {
                best  = rates.mValues[2];
                index = 2;
            }
            if (rates.mValues[1] > best && rates.mValues[1] >= 100) {
                best  = rates.mValues[1];
                index = 3;
            }
            if (best > 100 && (u8) (level - 1) >= index) {
                skill = SelectSkill(this, 136, index);
            }
            break;
        }
        case 9:
            if (abilities->SelectElementalSkill()) {
                skill = SelectSkill(this, abilities);
            }
            break;
        case 18: {
            s32 level = abilities->GetSkillLevel(5);
            if (level != 255) {
                skill = SelectSkill(this, 5, level - 1);
            }
            break;
        }
        case 19: {
            s32 level = abilities->GetSkillLevel(92);
            if (level != 255) {
                skill = SelectSkill(this, 92, level - 1);
            }
            break;
        }
        case 20: {
            s32 level = abilities->GetSkillLevel(111);
            if (level != 255) {
                skill = SelectSkill(this, 111, level - 1);
            }
            break;
        }
        case 21: {
            s32 level = abilities->GetSkillLevel(160);
            if (level != 255) {
                skill = SelectSkill(this, 160, level - 1);
            }
            break;
        }
        case 3:
            if (abilities->SelectHighestPower()) {
                skill = SelectSkill(this, abilities);
            }
            break;
        case 8:
            if (abilities->SelectUltimateSkill()) {
                skill = SelectSkill(this, abilities);
            }
            break;
    }
    if (skill == 111 && !mIgnoreOrders && mTactics == 13) {
        skill = -1;
        if (abilities->func_02085f10()) {
            skill = SelectSkill(this, abilities);
        }
    }
    if (skill != -1) {
        u8 id                 = mId;
        SkillManager *manager = SkillManager::GetInstance();
        if (!manager->CanUse(mChosenSkill, mChosenLevel, id, false, 5)) {
            return -1;
        }
        s32 type = cSkillDatabase::GetInstance()->GetSkill(skill)->GetCategory();
        if (type == cSkillData::CATEGORY_PHYSICAL_BUFF || type == cSkillData::CATEGORY_MAGIC_BUFF ||
            type == cSkillData::CATEGORY_BARRIER) {
            s32 slot = this->FindBuffTarget(skill);
            if (slot == -1) {
                return -1;
            }
            mChosenTarget = slot;
        }
        if (enemy && mSupportSkillDelay) {
            mSupportSkillDelay--;
        }
    }
    return skill;
}

s8 cAction::FindBuffTarget(s32 skill) {
    s8 slot          = -1;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(skill);
    s32 condition    = data->GetCondition();
    bool self        = false;
    if (data->GetTargetType() == 7 || data->GetTargetType() == 8 || data->GetTargetType() == 19) {
        self = true;
    }
    if (this->GetAppearance().mKind == CharacterAppearance::KIND_PLAYER && !self) {
        for (s8 i = 0; i < 3; i++) {
            cCharacter *character = gCharacterManager->GetCharacter(i);
            if (character && character->mStats.GetHp() > 0 && !character->mStats.mConditions.IsActive(condition)) {
                slot = i;
                break;
            }
        }
    } else if (!mStats.mConditions.IsActive(condition)) {
        slot = mId;
    }
    return slot;
}

s32 cAction::FindTarget(s8 rule) {
    s32 target = -1;
    if (rule >= 0 && rule < 6) {
        switch (rule) {
            case 0:
            case 2:
            case 3:
            case 4:
            case 30: {
                u32 first = this->vfunc_DC();
                target    = this->FindTargetByStats(rule, first, this->vfunc_E0());
                break;
            }
            case 1:
            case 5:
            case 31: {
                u32 first = this->vfunc_DC();
                target    = this->FindTargetByVictim(rule, first, this->vfunc_E0());
                break;
            }
        }
    } else if (rule < 14) {
        switch (rule) {
            case 6:
            case 8:
            case 9:
            case 10: {
                u32 first = this->vfunc_E4();
                target    = this->FindTargetByStats(rule, first, this->vfunc_E8());
                break;
            }
            case 7:
            case 11: {
                u32 first = this->vfunc_E4();
                target    = this->FindTargetByVictim(rule, first, this->vfunc_E8());
                break;
            }
        }
    } else {
        switch (rule) {
            case 14:
                target = this->GetThreatTarget();
                break;
            case 15:
                target = (s8) this->FindPartySlot(0);
                break;
            case 16:
                target = (s8) this->FindPartySlot(1);
                break;
            case 17:
                target = (s8) this->FindPartySlot(2);
                break;
            case 18:
                target = (s8) this->FindPartySlot(3);
                break;
            case 19:
                target = (s8) this->FindPartySlot(4);
                break;
            case 20: {
                u32 first = this->vfunc_DC();
                target    = this->FindTargetByStats(rule, first, this->vfunc_E0());
                break;
            }
        }
    }
    return target;
}

static inline fx32 LeaderDistance(cCharacter *leader, cCharacter *character) {
    const VecFx32 *pos = &character->GetPosition();
    return VEC_Distance(&leader->GetPosition(), pos);
}

s8 cAction::FindTargetByStats(s8 rule, u32 first, u32 last) {
    s8 target            = -1;
    CharacterStats *best = NULL;
    cCharacter *leader   = gCharacterManager->GetCharacter(0);
    fx32 bestDistance    = FX32_CONST(999);
    fx32 distance;
    for (u32 i = first; i <= last; i++) {
        cAction *character = static_cast<cAction *>(gCharacterManager->GetCharacter(i));
        if (!character || !character->mStats.GetHp()) {
            continue;
        }
        if (LeaderDistance(leader, character) >= FX32_CONST(350) / 256 || !character->UpdateThreat()) {
            continue;
        }
        fx32 height = this->GetPosition().y - character->GetPosition().y;
        if (height < FX32_CONST(-0.45) || height > FX32_CONST(0.45)) {
            continue;
        }
        CharacterStats *stats = &mStats;
        if (character->mStats.mConditions.IsActive(cCondition::STEALTH) &&
            mStats.mSettings.mRace != UnitSettings::RACE_DEMON && mStats.mSettings.mRace != UnitSettings::RACE_INSECT &&
            !(stats->mSettings.mEnemyFlags & 0x10)) {
            continue;
        }
        if (!best) {
            best   = &character->mStats;
            target = i;
            // Original bug: the distance of the first candidate is not calculated yet, so the comparisons use a random value.
            bestDistance = distance;
            continue;
        }
        const VecFx32 *pos = &character->GetPosition();
        distance           = VEC_Distance(&this->GetPosition(), pos);
        switch (rule) {
            case 0:
            case 6:
                if (best->GetBaseLevel() < character->mStats.GetBaseLevel()) {
                    best         = &character->mStats;
                    target       = i;
                    bestDistance = distance;
                } else if (best->GetBaseLevel() == character->mStats.GetBaseLevel() && bestDistance > distance) {
                    best         = &character->mStats;
                    target       = i;
                    bestDistance = distance;
                }
                break;
            case 30:
                if (best->GetBaseLevel() > character->mStats.GetBaseLevel()) {
                    best         = &character->mStats;
                    target       = i;
                    bestDistance = distance;
                } else if (best->GetBaseLevel() == character->mStats.GetBaseLevel() && bestDistance > distance) {
                    best         = &character->mStats;
                    target       = i;
                    bestDistance = distance;
                }
                break;
            case 2:
            case 8:
                if (best->GetHp() < character->mStats.GetHp()) {
                    best         = &character->mStats;
                    target       = i;
                    bestDistance = distance;
                } else if (best->GetHp() == character->mStats.GetHp() && bestDistance > distance) {
                    best         = &character->mStats;
                    target       = i;
                    bestDistance = distance;
                }
                break;
            // Original bug: this is the same as 2 and 8. The rules were probably meant to prefer fewer HP, as 30 does for
            // levels.
            case 3:
            case 9:
                if (best->GetHp() < character->mStats.GetHp()) {
                    best         = &character->mStats;
                    target       = i;
                    bestDistance = distance;
                } else if (best->GetHp() == character->mStats.GetHp() && bestDistance > distance) {
                    best         = &character->mStats;
                    target       = i;
                    bestDistance = distance;
                }
                break;
            case 4:
            case 10:
                if (bestDistance > distance) {
                    best         = &character->mStats;
                    target       = i;
                    bestDistance = distance;
                }
                break;
        }
    }
    return target;
}

s8 cAction::FindTargetByVictim(s8 rule, u32 first, u32 last) {
    s8 target            = -1;
    cCharacter *leader   = gCharacterManager->GetCharacter(0);
    CharacterStats *best = NULL;
    fx32 bestDistance    = FX32_CONST(999);
    bool preferred       = false;
    fx32 distance;
    for (u32 i = first; i <= last; i++) {
        cAction *character = static_cast<cAction *>(gCharacterManager->GetCharacter(i));
        if (!character || !character->mStats.GetHp()) {
            continue;
        }
        if (LeaderDistance(leader, character) >= FX32_CONST(350) / 256 || !character->UpdateThreat()) {
            continue;
        }
        fx32 height = this->GetPosition().y - character->GetPosition().y;
        if (height < FX32_CONST(-0.45) || height > FX32_CONST(0.45)) {
            continue;
        }
        CharacterStats *stats = &mStats;
        if (character->mStats.mConditions.IsActive(cCondition::STEALTH) &&
            mStats.mSettings.mRace != UnitSettings::RACE_DEMON && mStats.mSettings.mRace != UnitSettings::RACE_INSECT &&
            !(stats->mSettings.mEnemyFlags & 0x10)) {
            continue;
        }
        if (!best) {
            best   = &character->mStats;
            target = i;
            // Original bug: as in FindTargetByStats, the first distance is not calculated yet.
            bestDistance = distance;
            switch (rule) {
                case 1:
                case 7:
                    if (character->mTargetId == mId) {
                        preferred = true;
                    }
                    break;
                case 5:
                case 11:
                    if (character->mTargetId == 0) {
                        preferred = true;
                    }
                    break;
                case 31: {
                    cCharacter *victim = gCharacterManager->GetCharacter(character->mTargetId);
                    if (victim && (victim->mJob == 2 || victim->mJob == 9 || victim->mJob == 4 || victim->mJob == 11 ||
                                   victim->mJob == 15)) {
                        preferred = true;
                    }
                    break;
                }
            }
            continue;
        }
        const VecFx32 *pos = &character->GetPosition();
        distance           = VEC_Distance(&this->GetPosition(), pos);
        switch (rule) {
            case 1:
            case 7:
                if (preferred) {
                    if (character->mTargetId == mId) {
                        preferred    = true;
                        best         = &character->mStats;
                        target       = i;
                        bestDistance = distance;
                    }
                } else if (character->mTargetId == mId) {
                    preferred    = true;
                    best         = &character->mStats;
                    target       = i;
                    bestDistance = distance;
                } else if (bestDistance > distance) {
                    best         = &character->mStats;
                    target       = i;
                    bestDistance = distance;
                }
                break;
            case 5:
            case 11:
                if (preferred) {
                    if (character->mTargetId == 0) {
                        preferred    = true;
                        best         = &character->mStats;
                        target       = i;
                        bestDistance = distance;
                    }
                } else if (character->mTargetId == 0) {
                    preferred    = true;
                    best         = &character->mStats;
                    target       = i;
                    bestDistance = distance;
                } else if (bestDistance > distance) {
                    best         = &character->mStats;
                    target       = i;
                    bestDistance = distance;
                }
                break;
            case 31: {
                cCharacter *victim = gCharacterManager->GetCharacter(character->mTargetId);
                if (!victim) {
                    break;
                }
                if (preferred) {
                    if ((victim->mJob == 2 || victim->mJob == 9 || victim->mJob == 4 || victim->mJob == 11 ||
                         victim->mJob == 15)) {
                        preferred = true;
                        if (bestDistance > distance) {
                            best         = &character->mStats;
                            target       = i;
                            bestDistance = distance;
                        }
                    }
                } else if ((victim->mJob == 2 || victim->mJob == 9 || victim->mJob == 4 || victim->mJob == 11 ||
                            victim->mJob == 15)) {
                    preferred    = true;
                    best         = &character->mStats;
                    target       = i;
                    bestDistance = distance;
                } else if (bestDistance > distance) {
                    best         = &character->mStats;
                    target       = i;
                    bestDistance = distance;
                }
                break;
            }
        }
    }
    return target;
}

s8 cAction::FindLowTarget(s8 rule, u8 limit, u32 first, u32 last) {
    s8 target            = -1;
    cCharacter *leader   = gCharacterManager->GetCharacter(0);
    CharacterStats *best = NULL;
    s32 percent;
    fx32 bestDistance;
    fx32 distance;
    u8 count     = 0;
    bestDistance = FX32_CONST(999);
    for (u32 i = first; i <= last; i++) {
        cCharacter *character = gCharacterManager->GetCharacter(i);
        if (!character || !character->mStats.GetHp() || LeaderDistance(leader, character) >= FX32_CONST(350) / 256) {
            continue;
        }
        fx32 height = this->GetPosition().y - character->GetPosition().y;
        if (height < FX32_CONST(-0.45) || height > FX32_CONST(0.45)) {
            continue;
        }
        switch (rule) {
            case 12:
            case 32:
                percent = character->mStats.GetHp() * 100 / character->mStats.GetMaxHp();
                break;
            case 29:
                percent = character->mStats.mBase.mSp * 100 / character->mStats.mBase.mMaxSp;
                break;
        }
        if (percent > limit) {
            continue;
        }
        count++;
        if (rule == 32 && count < 2) {
            continue;
        }
        if (!best) {
            target = i;
            best   = &character->mStats;
            // Original bug: as in FindTargetByStats, the first distance is not calculated yet.
            bestDistance = distance;
            continue;
        }
        const VecFx32 *pos = &character->GetPosition();
        distance           = VEC_Distance(&this->GetPosition(), pos);
        switch (rule) {
            case 12:
            case 32:
                if (best->GetHp() > character->mStats.GetHp()) {
                    target       = i;
                    best         = &character->mStats;
                    bestDistance = distance;
                } else if (best->GetHp() == character->mStats.GetHp() && bestDistance > distance) {
                    best   = &character->mStats;
                    target = i;
                }
                break;
            case 29:
                if (best->mBase.mSp > character->mStats.mBase.mSp) {
                    target       = i;
                    best         = &character->mStats;
                    bestDistance = distance;
                } else if (best->mBase.mSp == character->mStats.mBase.mSp && bestDistance > distance) {
                    best   = &character->mStats;
                    target = i;
                }
                break;
        }
    }
    return target;
}

static inline bool HasStatus(cCondition *conditions) {
    return conditions->IsActive(cCondition::SILENCE) || conditions->IsActive(cCondition::STUN) ||
           conditions->IsActive(cCondition::SLEEP) || conditions->IsActive(cCondition::PETRIFY) ||
           conditions->IsActive(cCondition::FREEZE) || conditions->IsActive(cCondition::CONFUSION) ||
           conditions->IsActive(cCondition::BLIND);
}

s8 cAction::FindConditionTarget(s32 condition, u32 first, u32 last) {
    for (u32 i = first; i <= last; i++) {
        cCharacter *character = gCharacterManager->GetCharacter(i);
        if (!character) {
            continue;
        }
        cCondition *conditions = &character->mStats.mConditions;
        switch (condition) {
            case 24:
                if (character->IsDead() && character->GetAppearance().mUnitId != 0) {
                    return i;
                }
                break;
            case 25:
                if (HasStatus(conditions)) {
                    return i;
                }
                break;
            case 26:
                if (i == 0 && HasStatus(conditions)) {
                    return i;
                }
                break;
            case 27:
                if (conditions->IsActive(cCondition::POISON)) {
                    return i;
                }
                break;
            case 28:
                if (conditions->IsActive(cCondition::POISON) && i == 0) {
                    return i;
                }
                break;
        }
    }
    return -1;
}

s8 cAction::FindAttacker(s8 rule, u8 limit, u32 first, u32 last) {
    cCharacter *leader = gCharacterManager->GetCharacter(0);
    for (u32 i = first; i <= last; i++) {
        cAction *enemy = static_cast<cAction *>(gCharacterManager->GetCharacter(i));
        if (!enemy || !enemy->mStats.GetHp()) {
            continue;
        }
        if (LeaderDistance(leader, enemy) >= FX32_CONST(350) / 256 || !enemy->UpdateThreat()) {
            continue;
        }
        fx32 height = this->GetPosition().y - enemy->GetPosition().y;
        if (height < FX32_CONST(-0.45) || height > FX32_CONST(0.45)) {
            continue;
        }
        cCharacter *victim = gCharacterManager->GetCharacter(enemy->mTargetId);
        if (!victim) {
            continue;
        }
        if (victim->mStats.GetHp() * 100 / victim->mStats.GetMaxHp() > limit) {
            continue;
        }
        switch (rule) {
            case 21:
                if ((victim->mJob == 2 || victim->mJob == 9 || victim->mJob == 4 || victim->mJob == 11 ||
                     victim->mJob == 15)) {
                    return i;
                }
                break;
            case 22:
                if (victim->mJob == 3 || victim->mJob == 10) {
                    return i;
                }
                break;
            case 23: {
                s32 job = victim->mJob;
                if (job == 1 || job == 8 || job == 5 || job == 12 || job == 6 || job == 13 || job == 7 || job == 14 ||
                    job == 16) {
                    return i;
                }
                break;
            }
        }
    }
    return -1;
}

void cAction::StopMoving() {
    this->SetAction(0, 0);
    this->Stand();
    this->UseCharacterCollision();
    mActionTimer = 0;
}

bool cAction::AvoidWall(const VecFx32 &goal) {
    const fx32 kWallMargin = 128;
    mUnk_13BC              = 0;
    u16 angle              = this->GetTargetDirection();
    u16 normal             = angle;
    const Size *size       = this->GetSize();
    fx32 radius            = size->mRadius;
    fx32 distance          = mTargetDistance;
    distance += radius;
    fx32 height;
    if (mFollowTarget == 1) {
        height = gCharacterManager->GetCharacter(mTargetId)->GetPosition().y - this->GetPosition().y;
    } else {
        height = mDestination.y - this->GetPosition().y;
    }
    if (!this->CheckWall(angle, distance, NULL)) {
        mWallTimer = 0;
        if (this->UpdateDirection()) {
            return true;
        }
        return false;
    }
    u16 direction = mDirection;
    if (this->CheckWall(direction, this->GetSize()->mRadius + kWallMargin, &normal)) {
        if (mSkillId != 255 || mCurrentAction == 8) {
            return false;
        }
        if (mActionState == 1 && mManualAction != 20) {
            return true;
        }
        if (mWallTimer != 0) {
            mWallTimer -= FX32_ONE;
        } else {
            u16 left  = normal + 0x3e93;
            u16 right = normal - 0x3e93;
            VecFx32 a, b;
            RotateY(a, 0, 0, 1600, left);
            RotateY(b, 0, 0, 1600, right);
            VecFx32 pos = this->GetPosition();
            a.x += pos.x;
            a.y += pos.y;
            a.z += pos.z;
            b.x += pos.x;
            b.y += pos.y;
            b.z += pos.z;
            fx32 d1 = VEC_Distance(&goal, &a);
            fx32 d2 = VEC_Distance(&goal, &b);
            if (d1 == d2) {
                if (!RandomRangeInclusive(0, 1)) {
                    mTargetDirection = left;
                } else {
                    mTargetDirection = right;
                }
            } else if (d1 < d2) {
                mTargetDirection = left;
            } else {
                mTargetDirection = right;
            }
            mWallTimer = FX32_CONST(40);
            mWallTimer = FX_Div(mWallTimer, mMoveSpeed);
            mWallTimer &= 0x7ffff000;
        }
        if (!this->TurnTo(mTargetDirection) && height * height <= 0x90000) {
            return false;
        }
    } else {
        if (!mWallTimer) {
            mTargetDirection = angle;
            if (!this->TurnTo(angle) && height * height <= 0x90000) {
                return false;
            }
        } else {
            mWallTimer -= FX32_ONE;
            if (mActionState == 1 && mManualAction != 20) {
                return false;
            }
        }
        mTargetDirection = angle;
    }
    this->Walk();
    return false;
}

bool cAction::CanUseMotion(s32 motion, s32 index) {
    if (!cCharacter::vfunc_5C(motion)) {
        return false;
    }
    if (motion != mMotion && !(mLoadedMotions[index] & (1 << motion))) {
        return false;
    }
    return true;
}

bool cAction::CheckWall(u16 angle, fx32 distance, u16 *normal) {
    cApfBin *map = &cMap::GetInstance()->mApf;
    cApfBin::WallHit hit;
    VecFx32 end = {};
    end.x       = FX_SinIdx(angle);
    end.z       = FX_CosIdx(angle);
    VEC_MultAdd(distance, &end, &this->GetPosition(), &end);
    bool blocked = map->IntersectWalls(&hit, this->GetPosition(), end);
    if (blocked && normal) {
        *normal = FX_Atan2Idx(hit.mNormal.x * distance, hit.mNormal.z * distance);
    }
    return blocked;
}

void cAction::UpdateConditions(fx32 elapsed) {
    if (!CAdvManager::GetInstance()->mScript->IsRunning()) {
        mStats.UpdateConditions(elapsed);
        this->SetColor(mStats.mConditions.mColor);
    } else {
        this->SetColor(mStats.mConditions.GetColor(0));
    }
}

void cAction::UseWallCollision() {
    if (mThink != THINK_PART && !mBits.mHidden && this->GetAppearance().mKind != CharacterAppearance::KIND_ENEMY) {
        this->SetFlag(FLAG_NO_CHARACTER_COLLISION);
    }
    this->ClearFlag(FLAG_NO_WALL_COLLISION);
}

void cAction::UseCharacterCollision() {
    if (mThink != THINK_PART && !mBits.mHidden && this->GetAppearance().mKind != CharacterAppearance::KIND_ENEMY) {
        this->ClearFlag(FLAG_NO_CHARACTER_COLLISION);
    }
    if (mOverlapping) {
        this->ClearFlag(FLAG_NO_WALL_COLLISION);
    } else {
        this->SetFlag(FLAG_NO_WALL_COLLISION);
    }
}

void cAction::InitPart() {
    cCharacterManager *manager = gCharacterManager;
    for (s32 i = 0; i < 32; i++) {
        cCharacter *parent = manager->GetCharacter(i);
        if (parent && parent->GetAppearance().mKind == CharacterAppearance::KIND_ENEMY && parent->GetAppearance().mJob == 80) {
            mPart.mParentSlot = i;
            this->SetPosition(parent->GetPosition());
            break;
        }
    }
    mPart.mAngle = 0;
    this->SetThink(THINK_PART);
    this->SetFlag(FLAG_NO_CHARACTER_COLLISION);
    this->ClearFlag(FLAG_NO_GRAVITY);
    this->SetFlag(FLAG_NOT_SELECTABLE);
    mPart.mState  = 0;
    mPart.mStep   = 0;
    mPart.mTimer  = 0;
    mPart.mEffect = 255;
    mPart.mFlags  = 0;
    if (this->GetAppearance().mJob == 84) {
        mPart.mOffset.x = FX32_CONST(0.2);
        mPart.mOffset.y = FX32_CONST(0.3);
        mPart.mOffset.z = 0;
    } else {
        mPart.mAngle    = 180;
        mPart.mOffset.x = FX32_CONST(-0.2);
        mPart.mOffset.y = FX32_CONST(0.3);
        mPart.mOffset.z = FX32_CONST(-0.05);
    }
}

static inline void StartPartSkill(cAction *part, cAction *parent, s16 skill, const cVecFx32 &goal) {
    s8 target             = parent->mTargetId;
    u8 caster             = part->mId;
    SkillManager *manager = SkillManager::GetInstance();
    manager->StartSkill(skill, 1, caster, target, goal);
}

static inline void FreePartEffect(cAction::PartState &part) {
    if (part.mEffect != 255) {
        EffectManager *manager = EffectManager::GetInstance();
        manager->RemoveEffect(part.mEffect);
        part.mEffect = 255;
    }
}

void cAction::UpdatePart(fx32 elapsed) {
    bool right;
    cVecFx32 bob;
    u32 angle       = (u16) ((mPart.mAngle << 16) / 360);
    bob.x           = FX_MulInline(FX_CosIdx((u16) angle), FX32_CONST(0.02));
    bob.y           = FX_MulInline(FX_SinIdx((u16) angle), FX32_CONST(0.01));
    bob.z           = 0;
    cAction *parent = static_cast<cAction *>(gCharacterManager->GetCharacter(mPart.mParentSlot));
    cAction *other;
    if (this->GetAppearance().mJob == 84) {
        other = static_cast<cAction *>(gCharacterManager->FindEnemy(85));
    } else {
        other = static_cast<cAction *>(gCharacterManager->FindEnemy(84));
    }
    const PartState &partner = other->GetPartState();
    if (!parent || mMotion == MOTION_DEAD) {
        return;
    }
    switch (mPart.mState) {
        case 0: {
            this->SetPartDirection(parent->mDirection);
            if (mPart.mFlags & 1) {
                break;
            }
            if (partner.mState == 4 || partner.mState == 5 || partner.mState == 6) {
                break;
            }
            cVecFx32 origin = parent->GetPosition();
            fx32 dx         = this->GetPosition().x - origin.x;
            fx32 dz         = this->GetPosition().z - origin.z;
            if (FX_Sqrt(FX_MulInline(dx, dx) + FX_MulInline(dz, dz)) > FX32_CONST(0.1)) {
                mPart.mState = 1;
                mPart.mTimer = FX32_CONST(30);
                break;
            }
            break;
        }
        case 1:
            if (mPart.mTimer < 0) {
                mPart.mState = 2;
                mPart.mTimer = 0;
            } else {
                mPart.mTimer -= elapsed;
            }
            break;
        case 2: {
            VecFx32 pos  = this->GetPosition();
            VecFx32 goal = parent->GetPosition();
            SnapActionDirection(FX_Atan2Idx(((goal.x - pos.x) >> 8) << 3, ((goal.z - pos.z) >> 8) << 3));
            pos.y  = 0;
            goal.y = 0;
            if (VEC_Distance(&pos, &goal) <= FX32_CONST(0.1)) {
                mPart.mState = 0;
                this->Stand();
            } else {
                this->SetPartDirection(FX_Atan2Idx(goal.x - pos.x, goal.z - pos.z));
                this->Walk();
            }
            break;
        }
        case 3:
            this->SetPartDirection(parent->mDirection);
            if (mMotionCount <= 0) {
                mPart.mState = 0;
                mPart.mFlags &= ~1;
            }
            break;
        case 4: {
            right = this->SetPartDirection(parent->mDirection);
            switch (mPart.mStep) {
                case 0:
                    if (mPart.mTimer > FX32_CONST(24)) {
                        if (right) {
                            StartPartSkill(this, parent, 184, parent->GetDestination());
                        }
                        mPart.mStep = 1;
                    }
                    break;
                case 1:
                    if (mMotionCount <= 0) {
                        mPart.mState = 0;
                        mPart.mFlags &= ~1;
                    }
                    break;
            }
            mPart.mTimer += elapsed;
            break;
        }
        case 5: {
            right = this->SetPartDirection(parent->mDirection);
            switch (mPart.mStep) {
                case 0: {
                    EffectParams params;
                    cVecFx32 position;
                    params.Init();
                    params.mId          = 221;
                    params.mDepthOffset = FX32_CONST(0.6);
                    params.mRotationY   = mDirection;
                    position.Set(this->GetPosition() + mPart.mOffset);
                    position.y += FX32_CONST(0.2);
                    mPart.mEffect = EffectManager::GetInstance()->CreateEffect(&params, position, false);
                    gSoundManager->PlaySound(416);
                    mPart.mStep = 1;
                    break;
                }
                case 1:
                    if (mPart.mTimer > FX32_CONST(180)) {
                        {
                            StartPartSkill(this, parent, 185, parent->GetDestination());
                        }
                        FreePartEffect(mPart);
                        EffectParams params;
                        cVecFx32 position;
                        params.Init();
                        switch (Direction4(parent->mDirection)) {
                            case 0:
                                params.mId = 265;
                                break;
                            case 1:
                                params.mId = 263;
                                break;
                            case 2:
                                params.mId = 269;
                                break;
                            case 3:
                                params.mId = 267;
                                break;
                        }
                        params.mDepthOffset = FX32_CONST(1.8);
                        position.Set(this->GetPosition() + mPart.mOffset);
                        position.y += FX32_CONST(0.3);
                        if (!right) {
                            position.z += FX32_CONST(0.2);
                        }
                        mPart.mEffect = EffectManager::GetInstance()->CreateEffect(&params, position, false);
                        gSoundManager->PlaySound(417);
                        mPart.mStep = 2;
                    }
                    break;
                case 2:
                    if (mPart.mTimer > FX32_CONST(360)) {
                        FreePartEffect(mPart);
                        EffectParams params;
                        cVecFx32 position;
                        params.Init();
                        switch (Direction4(parent->mDirection)) {
                            case 0:
                                params.mId = 266;
                                break;
                            case 1:
                                params.mId = 264;
                                break;
                            case 2:
                                params.mId = 270;
                                break;
                            case 3:
                                params.mId = 268;
                                break;
                        }
                        params.mDepthOffset = FX32_CONST(1.8);
                        position.Set(this->GetPosition() + mPart.mOffset);
                        position.y += FX32_CONST(0.3);
                        if (!right) {
                            position.z += FX32_CONST(0.2);
                        }
                        EffectManager::GetInstance()->CreateEffect(&params, position, false);
                        mPart.mState = 0;
                        mPart.mFlags &= ~1;
                    }
                    break;
            }
            mPart.mTimer += elapsed;
            break;
        }
        case 6: {
            right = this->SetPartDirection(parent->mDirection);
            switch (mPart.mStep) {
                case 0:
                    if (right) {
                        mPart.mOffset.x += FX_MulInline(mPart.mTimer, FX32_CONST(0.01));
                    } else {
                        mPart.mOffset.x -= FX_MulInline(mPart.mTimer, FX32_CONST(0.01));
                    }
                    if (mPart.mTimer > FX32_CONST(30)) {
                        mPart.mStep = 1;
                    }
                    break;
                case 1:
                    if (right) {
                        mPart.mOffset.x += 31 * FX32_CONST(0.01);
                    } else {
                        mPart.mOffset.x -= 31 * FX32_CONST(0.01);
                    }
                    if (mPart.mTimer > FX32_CONST(60)) {
                        mPart.mStep = 2;
                    }
                    break;
                case 2:
                    if (right) {
                        mPart.mOffset.x +=
                            31 * FX32_CONST(0.01) - FX_MulInline(mPart.mTimer - FX32_CONST(60), FX32_CONST(0.01));
                    } else {
                        mPart.mOffset.x -=
                            31 * FX32_CONST(0.01) - FX_MulInline(mPart.mTimer - FX32_CONST(60), FX32_CONST(0.01));
                    }
                    if (mPart.mTimer > FX32_CONST(90)) {

                        EffectParams params;
                        cVecFx32 position;
                        params.Init();
                        params.mId = 230;
                        position   = gCharacterManager->GetCharacter(0)->GetPosition();
                        EffectManager::GetInstance()->CreateEffect(&params, position, false);
                        mPart.mStep = 3;
                    }
                    break;
                case 3:
                    if (mPart.mTimer > FX32_CONST(115)) {
                        this->PlayMotion(MOTION_SKILL, FX32_ONE);
                        mPart.mOffset.x = 0;
                        mPart.mOffset.z = 0;
                        if (right) {
                            StartPartSkill(this, parent, 186, parent->GetDestination());
                        }
                        gSoundManager->PlaySound(420);
                        mPart.mStep = 4;
                    }
                    break;
                case 4:
                    mPart.mOffset.x = 0;
                    mPart.mOffset.z = FX32_CONST(0.6);
                    if (mPart.mTimer > FX32_CONST(330)) {

                        EffectParams params;
                        cVecFx32 position;
                        params.Init();
                        params.mId = 230;
                        position   = gCharacterManager->GetCharacter(0)->GetPosition();
                        EffectManager::GetInstance()->CreateEffect(&params, position, false);
                        mPart.mStep = 5;
                    }
                    break;
                case 5:
                    mPart.mOffset.x = 0;
                    mPart.mOffset.z = FX32_CONST(0.6);
                    if (mPart.mTimer > FX32_CONST(350)) {
                        this->PlayMotion(MOTION_BATTLE_STAND, FX32_ONE);
                        mPart.mState = 0;
                        mPart.mFlags &= ~1;
                    }
                    break;
            }
            mPart.mTimer += elapsed;
            break;
        }
        case 7:
            if (mPart.mTimer > FX32_CONST(10)) {
                mPart.mState = 0;
                mPart.mFlags &= ~1;
            }
            mPart.mTimer += elapsed;
            break;
    }
    cVecFx32 offset = mPart.mOffset + bob;
    this->SetCellOffset(offset);
    mFloatHeight = offset.y;
}

bool cAction::SetPartDirection(u16 angle) {
    this->SetDirection(angle);
    bool right   = false;
    u8 direction = Direction4(angle);
    if ((this->GetAppearance().mJob == 84 && (direction == 0 || direction == 3)) ||
        (this->GetAppearance().mJob == 85 && (direction == 1 || direction == 2))) {
        right = true;
    }
    if (!(mPart.mFlags & 1)) {
        if (right) {
            mPart.mAngle += 4;
        } else {
            mPart.mAngle -= 4;
        }
    }
    if (right) {
        mPart.mOffset.x = FX32_CONST(0.25);
        mPart.mOffset.y = FX32_CONST(0.25);
        mPart.mOffset.z = 0;
    } else {
        mPart.mOffset.x = FX32_CONST(-0.25);
        mPart.mOffset.y = FX32_CONST(0.25);
        mPart.mOffset.z = FX32_CONST(-0.1);
    }
    return right;
}

void cAction::SetPartState(int state) {
    mPart.mStep  = 0;
    mPart.mTimer = 0;
    switch (state) {
        case 0:
            mPart.mState = 0;
            mPart.mFlags &= ~1;
            break;
        case 7:
            mPart.mState = 7;
            mPart.mFlags |= 1;
            break;
        case 3:
            mPart.mState = 3;
            mMotionCount = 1;
            this->vfunc_7C(MOTION_ATTACK_1);
            mPart.mFlags |= 1;
            break;
        case 4:
            mPart.mState = 4;
            mMotionCount = 1;
            this->vfunc_7C(MOTION_ATTACK_2);
            mPart.mFlags |= 1;
            break;
        case 5:
            mPart.mState = 5;
            mPart.mFlags |= 1;
            break;
        case 6:
            mPart.mState = 6;
            mPart.mFlags |= 1;
            break;
    }
}

void cAction::CancelMove(u8 arg) {
    mCancelMove = arg;
    FieldCursor::GetInstance()->Reset();
}
