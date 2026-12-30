#include "Skill/cSkillObject.hpp"
#include "054_FieldMenuMap/cFieldMenuMap.hpp"
#include "Character/cAction.hpp"
#include "Character/cChrParam.hpp"
#include "Effect/EffectManager.hpp"
#include "Item/Inventory.hpp"
#include "Map/FieldCursor.hpp"
#include "Map/cMap.hpp"
#include "Menu/MenuManager.hpp"
#include "Network/Network.hpp"
#include "Skill/AttackManager.hpp"
#include "Skill/SkillManager.hpp"
#include "Skill/cSkillDatabase.hpp"
#include "Sound/SoundManager.hpp"
#include "System/GameData.hpp"
#include "System/Random.hpp"
#include "Text/cMessage.hpp"

#pragma thumb on

SkillEffect::~SkillEffect() {}

cSkillObject::cSkillObject() {
    Reset();
}

cSkillObject::~cSkillObject() {}

void cSkillObject::Reset() {
    mSkillId    = -1;
    mLevel      = 0;
    mTier       = 4;
    mCharge     = 0;
    mCaster     = -1;
    mSource     = 0;
    mTargetType = 0;
    mTarget     = -1;
    mPointCount = 0;
    mDirection  = 0;
    mTapCount   = 0;
    mRadius     = 0;
    mWaitTime   = 0;
    for (u8 i = 0; i < 4; i++) {
        mPositions[i].Set(0, 0, 0);
    }
    for (u8 i = 0; i < 8; i++) {
        mEffectIds[i] = 0xFF;
    }
    mState           = 0;
    mDuration        = 0;
    mPauseTimer      = 0;
    mPower           = 0;
    mConditionRate   = 0;
    mMotion          = 3;
    mLastMotionCount = 0;
    mFastMotion      = 0;
    mHasCastTime     = 0;
    mMoveStep.Set(0, 0, 0);
    mMoveFrames = 0;
    mAttackId   = 0xFF;
    mShakeIndex = 0;
    mShakeFrame = 0;
}

void cSkillObject::UpdateTargeting() {
    if (mState != 1) {
        return;
    }
    if (IsCanceled()) {
        Stop();
        MenuManager::GetInstance()->CancelShortcutSkill(1);
        return;
    }
    Multiplayer *multi = Multiplayer::GetInstance();
    bool sent          = false;
    switch (mTargeting.Update()) {
        case 0:
            return;
        case 1: {
            if (IsTargetedMagic()) {
                u32 unit = gCharacterManager->GetCharacter(mTarget)->GetAppearance().mUnitId;
                if ((s32) unit >= 0 && (s32) unit <= 18 && Inventory::GetInstance()->GetEquipmentBonus(unit, 133, false) > 0) {
                    gSoundManager->PlaySound(2, -1);
                    Stop();
                    MenuManager::GetInstance()->CancelShortcutSkill(1);
                    return;
                }
            }
            mTargetType = 1;
            u8 sequence = 0;
            if (Multiplayer::IsActive()) {
                sequence = multi->GetActionSequence();
                multi->AddTargetAction(mCaster, mSkillId, mLevel, mTier, mTarget, mCharge);
            }
            sent = Network::GetInstance()->SendTargetSkill(sequence, mCaster, true, mSkillId, mLevel, mTier, mTarget, mCharge);
            break;
        }
        case 2: {
            mTargetType = 1;
            u8 sequence = 0;
            if (Multiplayer::IsActive()) {
                sequence = multi->GetActionSequence();
                multi->AddTargetAction(mCaster, mSkillId, mLevel, mTier, mTarget, mTapCount);
            }
            sent =
                Network::GetInstance()->SendTargetSkill(sequence, mCaster, true, mSkillId, mLevel, mTier, mTarget, mTapCount);
            break;
        }
        case 3: {
            mTargetType = 0;
            u8 sequence = 0;
            if (Multiplayer::IsActive()) {
                sequence = multi->GetActionSequence();
                multi->AddPositionAction(mCaster, mSkillId, mLevel, mTier, mPositions[0], mCharge);
            }
            sent = Network::GetInstance()->SendPositionSkill(sequence, mCaster, true, mSkillId, mLevel, mTier, mPositions[0],
                                                             mCharge);
            break;
        }
        case 4: {
            mTargetType = 0;
            u8 sequence = 0;
            if (Multiplayer::IsActive()) {
                sequence = multi->GetActionSequence();
                multi->AddLineAction(mCaster, mSkillId, mLevel, mTier, mPositions[0], mPositions[1], mPositions[2]);
            }
            sent = Network::GetInstance()->SendLineSkill(sequence, mCaster, true, mSkillId, mLevel, mTier, mPositions[0],
                                                         mPositions[1], mPositions[2]);
            break;
        }
        case 5: {
            mTargetType = 0;
            u8 sequence = 0;
            if (Multiplayer::IsActive()) {
                sequence = multi->GetActionSequence();
                multi->AddPointsAction(mCaster, mSkillId, mLevel, mTier, mPointCount, mPositions);
            }
            sent = Network::GetInstance()->SendPointsSkill(sequence, mCaster, true, mSkillId, mLevel, mTier, mPointCount,
                                                           mPositions);
            break;
        }
        case 6: {
            fx32 radius = FX_MulInline(mRadius, FX32_CONST(1000)) & 0x7FFFF000;
            mTargetType = 0;
            u8 sequence = 0;
            if (Multiplayer::IsActive()) {
                sequence = multi->GetActionSequence();
                multi->AddCircleAction(mCaster, mSkillId, mLevel, mTier, mPositions[0], radius);
            }
            sent    = Network::GetInstance()->SendCircleSkill(sequence, mCaster, true, mSkillId, mLevel, mTier, mPositions[0],
                                                              radius);
            mRadius = FX_Div(radius, FX32_CONST(1000));
            break;
        }
        case 7:
            gSoundManager->PlaySound(2, -1);
            Stop();
            MenuManager::GetInstance()->CancelShortcutSkill(1);
            return;
    }
    FieldCursor::GetInstance()->Reset();
    if (sent) {
        cCharacter *character = gCharacterManager->GetCharacter(mCaster);
        mState                = 2;
        MenuManager::GetInstance()->CancelShortcutSkill(0);
        character->mSkillId = mSkillId;
        character->SetFlag(cCharacter::FLAG_INPUT_LOCKED);
    } else {
        Stop();
        MenuManager::GetInstance()->CancelShortcutSkill(1);
    }
}

void cSkillObject::Update() {
    switch (mState) {
        case 1:
            if (IsCanceled()) {
                Stop();
                MenuManager::GetInstance()->CancelShortcutSkill(1);
            }
            break;
        case 2:
            if (!WaitForAction()) {
                mState = 3;
            }
            break;
        case 3:
            if (!WaitForMovement()) {
                mState = 4;
            }
            break;
        case 4:
            if (!WaitForCast()) {
                if (mCaster >= 0 && mCaster <= 2) {
                    cCharacter *character = gCharacterManager->GetCharacter(mCaster);
                    s16 id                = mSkillId;
                    const char *name      = cSkillDatabase::GetInstance()->GetSkill(id)->GetName();
                    GameData *game        = gGameData;
                    s32 a                 = Utf8Length(character->mName);
                    s32 b                 = Utf8Length(name);
                    if (a + b < 20 * game->GetTextCapacityMultiplier()) {
                        static_cast<cFieldMenuMap *>(MenuManager::GetInstance()->GetSubMenu())
                            ->ShowMessage(4, character->mName, (s32) name);
                    } else {
                        static_cast<cFieldMenuMap *>(MenuManager::GetInstance()->GetSubMenu())
                            ->ShowMessage(18, character->mName, 0);
                        static_cast<cFieldMenuMap *>(MenuManager::GetInstance()->GetSubMenu())->ShowMessage(19, name, 0);
                    }
                }
                mState = 5;
            }
            break;
        case 5:
            if (!WaitForCastEffect()) {
                mState = 6;
            }
            break;
        case 6:
            if (!Execute()) {
                Stop();
            }
            break;
        case 7:
            if (!UpdateExecution()) {
                Stop();
            }
            for (s16 i = 0; i < 8; ++i) {
                mEffects[i].Update();
            }
            break;
    }
}

void cSkillObject::Start(s16 skillId, u8 level, s16 caster) {
    mSkillId    = skillId;
    mLevel      = level;
    mState      = 1;
    mCaster     = caster;
    mSource     = 0;
    mTargetType = 0;
    mTarget     = -1;
    mPointCount = 0;
    mDirection  = 0;
    mTapCount   = 0;
    mRadius     = 0;
    mWaitTime   = 0;
    mPower      = 0;
    mMoveStep.Set(0, 0, 0);
    mMoveFrames           = 0;
    cCharacter *character = gCharacterManager->GetCharacter(caster);
    if (character) {
        mTier = character->mAbilities.GetSkillTier(mSkillId);
    }
    mTargeting.Start(this, mSkillId, mLevel);
    mExecution.Start(this, mSkillId, mLevel, mCaster);
    mImpact.Start(this, mSkillId, mLevel, mCaster);
}

void cSkillObject::Start(s16 skillId, u8 level, s16 caster, s16 target, const cVecFx32 &position) {
    cCharacter *character = gCharacterManager->GetCharacter(caster);
    if (!character) {
        return;
    }

    mSkillId = skillId;
    mLevel   = level;
    mCharge  = 1;
    mCaster  = caster;
    mSource  = 1;
    mPositions[0].Set(position);
    mPointCount = 1;
    mDirection  = 0;
    mTapCount   = 0;
    mRadius     = 0;
    mPower      = 0;
    mWaitTime   = 0;
    mMoveStep.Set(0, 0, 0);
    mMoveFrames      = 0;
    mTier            = character->mAbilities.GetSkillTier(mSkillId);
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    switch (data->GetTargetType()) {
        case 2:
            ChooseTapCount(target);
            break;
        case 3:
            ChoosePositions(target);
            break;
        case 14:
            ChooseLine(target);
            break;
        case 15:
            ChooseRadius(target);
            break;
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
            ChooseCharge(target);
            mTargetType = 0;
            mTarget     = -1;
            if (data->GetTargetType() == 8 && mSkillId != 11) {
                mTargetType = 1;
                mTarget     = target;
            }
            break;
        case 19:
            mCharge     = 2;
            mTargetType = 1;
            mTarget     = target;
            break;
        case 0:
        case 1:
        case 4:
        case 5:
        case 6:
        case 7:
        case 20:
            mTargetType = 1;
            mTarget     = target;
            break;
        case 16:
        case 17:
        case 18:
            mTargetType = 0;
            mTarget     = -1;
            break;
    }
    if (mSkillId == 136) {
        mCharge = mLevel;
    }
    mTargeting.Start(this, mSkillId, mLevel);
    mExecution.Start(this, mSkillId, mLevel, mCaster);
    mImpact.Start(this, mSkillId, mLevel, mCaster);
    character->mSkillId = mSkillId;
    s32 job             = character->GetAppearance().mJob;
    if (character->GetAppearance().mKind != CharacterAppearance::KIND_ENEMY || (job != 84 && job != 85 && job != 36)) {
        MoveCaster(mTarget, mPositions[0]);
    } else {
        character->mCastTime = data->GetLevel(mLevel)->mCastTime << FX32_SHIFT;
        character->SetFlag(cCharacter::FLAG_CAST_PENDING);
    }
    mState = 3;
}

void cSkillObject::Start(s16 skillId, u8 level, s16 caster, s16 target, const cVecFx32 *positions, u32 count, u16 arg,
                         fx32 radius, u8 tier) {
    cCharacter *character = gCharacterManager->GetCharacter(caster);
    if (!character) {
        return;
    }

    mSkillId   = skillId;
    mLevel     = level;
    mTier      = tier;
    mState     = 2;
    mCaster    = caster;
    mSource    = 2;
    mDirection = 0;
    mRadius    = radius;
    mWaitTime  = 0;
    mPower     = 0;
    mMoveStep.Set(0, 0, 0);
    mMoveFrames      = 0;
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    if (data->GetTargetType() == 2) {
        mTapCount = arg;
    } else {
        mCharge = arg;
    }
    mTargetType = 1;
    mTarget     = target;
    for (u32 i = 0; i < count; ++i) {
        AddPosition(positions[i]);
    }
    switch (data->GetTargetType()) {
        case 8:
            mTargetType = 1;
            mTarget     = target;
            if (mSkillId == 11) {
                mTargetType = 0;
                mTarget     = -1;
            }
            break;
        case 0:
        case 1:
        case 2:
        case 4:
        case 5:
        case 6:
        case 7:
        case 19:
        case 20:
            mTargetType = 1;
            mTarget     = target;
            break;
        case 3:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
            mTargetType = 0;
            mTarget     = -1;
            break;
    }
    mTargeting.Start(this, mSkillId, mLevel);
    mExecution.Start(this, mSkillId, mLevel, mCaster);
    mImpact.Start(this, mSkillId, mLevel, mCaster);
    character->mSkillId = mSkillId;
    s32 job             = character->GetAppearance().mJob;
    if (character->GetAppearance().mKind != CharacterAppearance::KIND_ENEMY || (job != 84 && job != 85 && job != 36)) {
        MoveCaster(mTarget, mPositions[0]);
    } else {
        character->mCastTime = data->GetLevel(mLevel)->mCastTime << FX32_SHIFT;
        character->SetFlag(cCharacter::FLAG_CAST_PENDING);
    }
    mState = 3;
}

void cSkillObject::Stop() {
    for (u8 i = 0; i < 8; i++) {
        if (mEffectIds[i] != 0xFF) {
            EffectManager *manager = EffectManager::GetInstance();
            manager->RemoveEffect(mEffectIds[i]);
        }
        mEffects[i].Stop();
    }
    s16 id = mSkillId;
    if (id != -1 && cSkillDatabase::GetInstance()->GetSkill(id)->GetExecutionType() == cSkillData::EXECUTION_PROTECTION &&
        mState == 7) {
        SkillManager::GetInstance()->SetAttack((u8) mCaster, 0xff, 0xff);
    }
    if (mState == 1) {
        SkillManager::GetInstance()->StopDrawing();
        SkillManager::GetInstance()->HideGauge();
    }
    if (mState >= 2 && mState <= 6) {
        cAction *character = static_cast<cAction *>(gCharacterManager->GetCharacter(mCaster));
        if (character) {
            character->mSkillId = 255;
            character->EndCast();
            character->StopMoving();
            character->mSkillDelay = 0;
        }
    }
    Reset();
    mTargeting.Reset();
    mExecution.Reset();
    mImpact.Reset();
}

void cSkillObject::ApplyImpact(s16 target, s16 attack, bool flag) {
    mImpact.Apply(target, attack, flag);
}

bool cSkillObject::CanHit(s32 target) {
    return mImpact.CanHit(target);
}

bool cSkillObject::WaitForAction() {
    if (++mWaitTime >= 120) {
        Stop();
        return true;
    }
    u32 offset, type;
    bool flag;
    if (!Network::GetInstance()->FindSkillPacket(mCaster, &offset, &type, &flag)) {
        return true;
    }
    if (Multiplayer::IsActive()) {
        u8 sequence = Network::GetInstance()->ReadSkillSequence(offset);
        Multiplayer::GetInstance()->RecordAction((u8) mCaster, sequence);
    }
    cVecFx32 pos(0, 0, 0);
    switch (type) {
        case Network::PACKET_TARGET_SKILL:
            mTargetType = 1;
            {
                s16 target = Network::GetInstance()->ReadSkillTarget(offset);
                MoveCaster(target, pos);
            }
            break;
        case Network::PACKET_POSITION_SKILL:
            mTargetType = 0;
            pos         = Network::GetInstance()->ReadSkillPosition(offset);
            MoveCaster(-1, pos);
            break;
        case Network::PACKET_LINE_SKILL:
            mTargetType = 0;
            pos         = Network::GetInstance()->ReadSkillLinePoint(offset, 0);
            MoveCaster(-1, pos);
            break;
        case Network::PACKET_POINTS_SKILL:
            mTargetType = 0;
            pos         = Network::GetInstance()->ReadSkillPoint(offset, 0);
            MoveCaster(-1, pos);
            break;
        case Network::PACKET_CIRCLE_SKILL:
            mTargetType = 0;
            pos         = Network::GetInstance()->ReadSkillCenter(offset);
            MoveCaster(-1, pos);
            break;
    }
    return false;
}

bool cSkillObject::WaitForMovement() {
    cAction *character = static_cast<cAction *>(gCharacterManager->GetCharacter(mCaster));
    if (IsCanceled()) {
        Stop();
        return true;
    }
    if (++mWaitTime >= 300) {
        Stop();
        return true;
    }
    if (character->mEventMoveState == 7) {
        return true;
    }
    BOOL ready = character->mBits.mCastPending ? TRUE : FALSE;
    if (!ready) {
        Stop();
        return true;
    }
    character->ClearFlag(cCharacter::FLAG_CAST_PENDING);
    cCondition *conditions = &character->mStats.mConditions;
    if (mSkillId == 93 && conditions->IsActive(cCondition::STEALTH)) {
        conditions->RequestRemoval(cCondition::STEALTH);
        Stop();
        return true;
    }
    if (mSkillId == 123 && conditions->IsActive(cCondition::MAXIMIZE_POWER)) {
        conditions->RequestRemoval(cCondition::MAXIMIZE_POWER);
        Stop();
        return true;
    }
    StartCast();
    return false;
}

bool cSkillObject::WaitForCast() {
    cAction *character = static_cast<cAction *>(gCharacterManager->GetCharacter(mCaster));
    if (IsCanceled()) {
        Stop();
        return true;
    }
    if (character->mEventMoveState == 5) {
        return true;
    }
    return false;
}

bool cSkillObject::WaitForCastEffect() {
    if (IsCanceled()) {
        Stop();
        return true;
    }
    if (!mDuration) {
        cAction *character     = static_cast<cAction *>(gCharacterManager->GetCharacter(mCaster));
        EffectManager *manager = EffectManager::GetInstance();
        s16 id                 = mSkillId;
        cSkillData *data       = cSkillDatabase::GetInstance()->GetSkill(id);
        EffectParams params;
        params.Init();
        params.mDepthOffset += FX32_CONST(0.5);
        if (mHasCastTime) {
            params.mId        = 253;
            cVecFx32 position = character->GetPosition();
            if (character->GetAppearance().mKind == CharacterAppearance::KIND_ENEMY && character->GetAppearance().mJob != 75 &&
                character->GetAppearance().mJob != 81 && character->GetAppearance().mJob != 125) {
                position.y += character->mFloatHeight;
            }
            manager->CreateEffect(&params, position, false);

            mDuration = FX32_CONST(10);
        } else {
            u8 type = data->GetCategory();
            if (type != cSkillData::CATEGORY_PHYSICAL && type != cSkillData::CATEGORY_PHYSICAL_ULTIMATE && mSkillId != 186) {
                params.mId        = type <= cSkillData::CATEGORY_CURE ? 24 : 254;
                cVecFx32 position = character->GetPosition();
                if (character->GetAppearance().mKind == CharacterAppearance::KIND_ENEMY &&
                    character->GetAppearance().mJob != 75 && character->GetAppearance().mJob != 81 &&
                    character->GetAppearance().mJob != 125) {
                    position.y += character->mFloatHeight;
                }
                manager->CreateEffect(&params, position, false);

                mDuration = FX32_CONST(25);
            } else {
                return false;
            }
        }
    } else {
        mDuration -= FX32_ONE;
        if (!mDuration) {
            return false;
        }
    }
    return true;
}

bool cSkillObject::Execute() {
    if (IsCanceled()) {
        return false;
    }
    bool remote = false;
    if (mSource == 2) {
        remote = true;
    }
    if (!SkillManager::GetInstance()->CanUse(mSkillId, mLevel, mCaster, remote, mTier)) {
        return false;
    }
    static_cast<cAction *>(gCharacterManager->GetCharacter(mCaster))->EndCast();
    mExecution.Execute();
    mState = 7;
    return true;
}

bool cSkillObject::UpdateExecution() {
    if (!mDuration) {
        return false;
    }
    cAction *character = static_cast<cAction *>(gCharacterManager->GetCharacter(mCaster));
    if (!character) {
        cAttack *attack = AttackManager::GetInstance()->GetAttack(mAttackId);
        if (attack) {
            attack->mRemove = 1;
        }
        return false;
    }
    s16 value = character->mMotionCount;
    if (value > 0) {
        if (mSkillId == 150 && mLastMotionCount != value) {
            mLastMotionCount = value;
            if (mMotion == 3) {
                mMotion = 4;
            } else {
                mMotion = 3;
            }
        }
        if (mFastMotion) {
            fx32 speed              = character->mMotionSpeed;
            character->mMotionSpeed = FX32_CONST(2);
            character->UpdateAttack(8, 0, mMotion);
            character->mMotionSpeed = speed;
        } else {
            character->UpdateAttack(8, 0, mMotion);
        }
    }
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    if (data->GetExecutionType() == cSkillData::EXECUTION_CHARGE && mMoveFrames && UpdateMovement()) {
        return true;
    }
    if (mSkillId == 34) {
        UpdateCameraShake();
    }
    if (!mPauseTimer) {
        mDuration -= FX32_ONE;
    }
    return true;
}

bool cSkillObject::StartCast() {
    cAction *character = static_cast<cAction *>(gCharacterManager->GetCharacter(mCaster));
    s16 id             = mSkillId;
    cSkillData *data   = cSkillDatabase::GetInstance()->GetSkill(id);
    u16 duration       = data->GetLevel(mLevel)->mCastTime;
    u32 job            = character->GetAppearance().mJob;
    if (job != 84 && job != 85) {
        character->SetFlag(cCharacter::FLAG_IMMOVABLE);
        character->SetFlag(cCharacter::FLAG_INPUT_LOCKED);
        character->Stand();
    }
    if (!duration) {
        return false;
    }
    mHasCastTime           = 1;
    EffectManager *manager = EffectManager::GetInstance();
    cVecFx32 position;
    EffectParams params;
    params.Init();
    params.mId    = 3;
    params.mScale = FX32_CONST(0.4);
    if (mTargetType == 0) {
        for (u8 i = 0; i < mPointCount; ++i) {
            position        = mPositions[i];
            u8 effectId     = manager->CreateEffect(&params, position, false);
            cEffect *effect = manager->GetEffect(effectId);
            if (effect) {
                effect->SetLifetime(duration << FX32_SHIFT);
            }
        }
    } else {
        cCharacter *target = gCharacterManager->GetCharacter(mTarget);
        if (target) {
            position                       = target->GetPosition();
            CharacterAppearance appearance = target->GetAppearance();
            if (appearance.mKind == CharacterAppearance::KIND_ENEMY && appearance.mJob != 8 && appearance.mJob != 9 &&
                appearance.mJob != 77 && appearance.mJob != 113 && appearance.mJob != 75 && appearance.mJob != 81 &&
                appearance.mJob != 125) {
                position.y += target->mFloatHeight;
            }
            u8 effectId     = manager->CreateEffect(&params, position, false);
            cEffect *effect = manager->GetEffect(effectId);
            if (effect) {
                effect->SetLifetime(duration << FX32_SHIFT);
            }
        }
    }
    if (data->GetCategory() >= cSkillData::CATEGORY_MAGIC) {
        EffectParams params;
        params.Init();
        params.mId        = 23;
        cVecFx32 position = character->GetPosition();
        if (character->GetAppearance().mKind == CharacterAppearance::KIND_ENEMY && job != 75 && job != 81 && job != 125) {
            position.y += character->mFloatHeight;
        }
        u8 effectId     = manager->CreateEffect(&params, position, true);
        cEffect *effect = manager->GetEffect(effectId);
        if (effect) {
            effect->SetLifetime(duration << FX32_SHIFT);
        }
    } else {
        EffectParams params;
        params.Init();
        params.mId = 24;
        params.mDepthOffset += FX32_CONST(0.5);
        cVecFx32 position = character->GetPosition();
        if (character->GetAppearance().mKind == CharacterAppearance::KIND_ENEMY && job != 75 && job != 81 && job != 125) {
            position.y += character->mFloatHeight;
        }
        manager->CreateEffect(&params, position, false);
    }
    return true;
}

void cSkillObject::AddPosition(const cVecFx32 &pos) {
    if (mPointCount < 4) {
        mPositions[mPointCount] = pos;
        ++mPointCount;
    }
}

void cSkillObject::AddEffect(u8 effect) {
    for (u8 i = 0; i < 8; i++) {
        if (mEffectIds[i] == 0xff) {
            mEffectIds[i] = effect;
            return;
        }
    }
}

void cSkillObject::ClearEffects() {
    for (u8 i = 0; i < 8; ++i) {
        if (mEffectIds[i] != 0xff) {
            EffectManager *manager = EffectManager::GetInstance();
            manager->RemoveEffect(mEffectIds[i]);
            mEffectIds[i] = 0xff;
        }
    }
}

void cSkillObject::RemoveEffect(s32 index) {
    if (mEffectIds[index] != 0xff) {
        EffectManager *manager = EffectManager::GetInstance();
        manager->RemoveEffect(mEffectIds[index]);
        mEffectIds[index] = 0xff;
    }
}

SkillEffect *cSkillObject::StartEffect(u8 id, const cVecFx32 &position, const cVecFx32 &velocity, u8 attack) {
    for (s16 i = 0; i < 8; ++i) {
        if (!mEffects[i].IsActive()) {
            mEffects[i].Start(mSkillId, id, position, velocity, attack);
            return &mEffects[i];
        }
    }
    return NULL;
}

void cSkillObject::StopEffect(s32 attack) {
    for (u8 i = 0; i < 8; ++i) {
        if (mEffects[i].IsActive() && mEffects[i].mAttackId == attack) {
            mEffects[i].Stop();
        }
    }
}

void cSkillObject::StartMovement(const cVecFx32 &step, u8 frames, u8 attack) {
    mMoveStep   = step;
    mMoveFrames = frames;
    mAttackId   = attack;
}

bool cSkillObject::IsTargetedMagic() {
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    if (data->GetCategory() >= cSkillData::CATEGORY_MAGIC && data->GetTargetType() != 9) {
        return true;
    }
    return false;
}

void cSkillObject::MoveCaster(s16 target, const cVecFx32 &position) {
    bool flag;
    cCharacterManager *manager = gCharacterManager;
    cAction *character         = static_cast<cAction *>(manager->GetCharacter(mCaster));
    s16 id                     = mSkillId;
    cSkillData *data           = cSkillDatabase::GetInstance()->GetSkill(id);
    fx32 speed;
    switch (data->GetExecutionType()) {
        case cSkillData::EXECUTION_ATTACK:
        case cSkillData::EXECUTION_REPEATED_ATTACK:
        case cSkillData::EXECUTION_KNOCK_BACK:
        case cSkillData::EXECUTION_STEAL: {
            s32 type = character->GetAppearance().mWeaponType;
            if (type == 4) {
                type = 1;
            }
            speed = manager->GetAttackRange(type, character->mPerson, &character->mAbilities);
            break;
        }
        case cSkillData::EXECUTION_AREA_ATTACK:
            if (mSkillId == 131) {
                speed = FX32_CONST(10);
            } else {
                speed = manager->GetAttackRange(12, character->mPerson, &character->mAbilities);
            }
            break;
        case cSkillData::EXECUTION_REMOVE_TRAP:
        case cSkillData::EXECUTION_SPRING_TRAP:
            speed = manager->GetAttackRange(1, character->mPerson, &character->mAbilities);
            speed = FX_MulInline(speed, FX32_CONST(data->GetLevel(mLevel)->mValue));
            break;
        default:
            speed = manager->GetAttackRange(12, character->mPerson, &character->mAbilities);
            break;
    }
    flag = false;
    if (mSource == 1 && data->GetCategory() >= cSkillData::CATEGORY_MAGIC && !character->GetAppearance().mKind) {
        flag  = true;
        speed = FX_Div(speed, FX32_CONST(1.5));
    }
    character->mCastTime       = data->GetLevel(mLevel)->mCastTime << FX32_SHIFT;
    character->mEventMoveState = 7;
    character->SetFlag(cCharacter::FLAG_CAST_PENDING);
    if (mSource != 1) {
        character->vfunc_58(1);
        character->SetManualAction(8);
    }
    if (target != -1) {
        character->MoveToTarget(target, speed, true);
    } else {
        character->Move(position, speed, false, false, flag);
    }
    mWaitTime = 0;
}

bool cSkillObject::IsCanceled() {
    cAction *character = static_cast<cAction *>(gCharacterManager->GetCharacter(mCaster));
    if (!character || !character->mStats.GetHp() || character->mStats.mSettings.mBits.mDead) {
        return true;
    }
    cCondition *conditions = &character->mStats.mConditions;
    if (conditions->IsActive(cCondition::SILENCE)) {
        return true;
    }
    if (conditions->HasExclusive()) {
        return true;
    }
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    if (mTargetType == 1) {
        if (mTarget != -1) {
            cCharacter *target = gCharacterManager->GetCharacter(mTarget);
            if (!target) {
                return true;
            }
            if (data->GetExecutionType() != cSkillData::EXECUTION_REVIVE && !target->mStats.GetHp()) {
                return true;
            }
        } else {
            return false;
        }
    }
    return false;
}

bool cSkillObject::UpdateMovement() {
    cAction *character = static_cast<cAction *>(gCharacterManager->GetCharacter(mCaster));
    --mMoveFrames;
    cAttack *attack = AttackManager::GetInstance()->GetAttack(mAttackId);
    if (!character || !character->mStats.GetHp()) {
        if (attack) {
            attack->mRemove = 1;
        }
        mMoveFrames = 0;
        return false;
    }
    if (!mMoveFrames || !attack || attack->mRemove) {
        if (mSkillId == 16) {
            CreateFinalAttack();
        }
        if (mSkillId != 126 && mSkillId != 133) {
            character->ClearFlag(cCharacter::FLAG_NO_CHARACTER_COLLISION);
        }
        if (mSkillId == 129) {
            character->SetDirection(mDirection);
        }
        if (attack) {
            attack->mRemove = 1;
        }
        mMoveFrames = 0;
        return false;
    }
    cVecFx32 position = character->GetPosition();
    cVecFx32 delta    = mMoveStep;
    cVecFx32 next(position + delta);
    Cylinder area = character->GetCylinder();
    if (cMap::GetInstance()->ResolveMovement(&delta, area, delta)) {
        mMoveStep.Set(0, 0, 0);
        mMoveFrames = 0;
    }
    area.mPosition = area.mPosition + delta;
    next.Set(area.mPosition);
    cApfBin::Ground ground;
    if (cMap::GetInstance()->GetGround(&ground, area)) {
        next.y                   = ground.mHeight + FX32_ONE / 128;
        character->mGroundHeight = ground.mHeight;
    }
    character->MoveTo(next);
    if (mSkillId == 129 && mMoveFrames % 5 == 0) {
        character->SetDirection(character->mDirection + 0x8000);
    }
    return true;
}

void cSkillObject::CreateFinalAttack() {
    cAction *character     = static_cast<cAction *>(gCharacterManager->GetCharacter(mCaster));
    SkillManager *skills   = SkillManager::GetInstance();
    const AttackData *data = skills->GetAttackData(0, mCaster);
    u16 direction          = character->mDirection;
    AttackManager *manager = AttackManager::GetInstance();
    cAttack *attack        = manager->CreateAttack(data, character->GetPosition(), direction, false, 0);
    attack->mSource        = character->GetId();
    attack->mSkillIndex    = mIndex;
    mPower *= 2;
}

void cSkillObject::UpdateCameraShake() {
    if (mShakeIndex < 9) {
        u8 frames[] = {37, 55, 63, 78, 100, 115, 125, 135, 146};
        ++mShakeFrame;
        if (mShakeFrame == frames[mShakeIndex]) {
            ++mShakeIndex;
            SkillManager::GetInstance()->ShakeCamera(FX32_CONST(5), FX32_CONST(0.2), 0);
        }
    }
}

void cSkillObject::ChoosePositions(u8 target) {
    u8 weights[5][3]      = {{90, 10, 0xff}, {60, 40, 0xff}, {25, 50, 25}, {0xff, 40, 60}, {0xff, 10, 90}};
    u8 roll               = RandomRangeInclusive(0, 99);
    u8 count              = 0;
    mTargetType           = 0;
    mTarget               = -1;
    cCharacter *character = gCharacterManager->GetCharacter(target);
    u8 level;
    if (character->GetAppearance().mKind == CharacterAppearance::KIND_PLAYER) {
        u16 trust         = character->mStats.mSettings.mTrust;
        cChrParam *params = cChrParam::GetInstance();
        level             = params->GetTrustLevel(trust);
    } else {
        level = 2;
    }
    u8 total = 0;
    for (u8 i = 0; i < 3; ++i) {
        if (weights[level][i] != 0xff) {
            total += weights[level][i];
            if (roll < total) {
                count = i + 1;
                break;
            }
        }
    }
    if (count == 1) {
        mPointCount = count;
        return;
    }
    u16 distances[4] = {50, 100, 150, 200};
    u8 points        = 1;
    u16 lastAngle = 0, lastDistance = 0;
    for (u8 i = 1; i < count; ++i) {
        u16 angle = RandomRangeInclusive(1, 72);
        angle *= 5;
        u16 distance = RandomRangeInclusive(0, 3);
        if (i > 1 && angle == lastAngle && distance == lastDistance) {
            if (!distance) {
                ++distance;
            } else {
                --distance;
            }
        }
        cVecFx32 pos(0, 0, 0);
        pos.z        = (distances[distance] << FX32_SHIFT) / 256;
        s32 rotation = (u16) ((angle << 16) / 360);
        pos.RotateY(rotation);
        pos.Add(mPositions[0]);
        if (SnapToGround(pos)) {
            mPositions[points] = pos;
            ++points;
        }
        lastAngle    = angle;
        lastDistance = distance;
    }
    mPointCount = points;
}

void cSkillObject::ChooseTapCount(u8 target) {
    u8 weights[5][8]      = {{50, 40, 5, 5, 0xff, 0xff, 0xff, 0xff},
                             {0xff, 40, 30, 20, 10, 0xff, 0xff, 0xff},
                             {0xff, 0xff, 25, 25, 25, 25, 0xff, 0xff},
                             {0xff, 0xff, 0xff, 10, 20, 30, 40, 0xff},
                             {0xff, 0xff, 0xff, 0xff, 5, 5, 40, 50}};
    u8 roll               = RandomRangeInclusive(0, 99);
    mTargetType           = 1;
    mTarget               = target;
    cCharacter *character = gCharacterManager->GetCharacter(target);
    u8 level;
    if (character->GetAppearance().mKind == CharacterAppearance::KIND_PLAYER) {
        u16 trust         = character->mStats.mSettings.mTrust;
        cChrParam *params = cChrParam::GetInstance();
        level             = params->GetTrustLevel(trust);
    } else {
        level = 2;
    }
    u8 total = 0;
    for (u8 i = 0; i < 8; ++i) {
        if (weights[level][i] != 0xff) {
            total += weights[level][i];
            if (roll < total) {
                mTapCount = i + 1;
                break;
            }
        }
    }
}

void cSkillObject::ChooseLine(u8 target) {
    mTargetType     = 0;
    mTarget         = -1;
    cVecFx32 center = gCharacterManager->GetCharacter(target)->GetPosition();
    cVecFx32 origin = gCharacterManager->GetCharacter(mCaster)->GetPosition();
    origin.y        = center.y;
    cVecFx32 offset(center - origin);
    offset.Normalize();
    offset.RotateY(0x4000);
    offset *= FX32_ONE * 5 / 32;
    mPositions[0] = center;
    mPointCount   = 1;
    cVecFx32 pos(center + offset);
    if (SnapToGround(pos)) {
        mPositions[mPointCount] = pos;
        ++mPointCount;
    }
    pos.Set(center - offset);
    if (SnapToGround(pos)) {
        mPositions[mPointCount] = pos;
        ++mPointCount;
    }
}

void cSkillObject::ChooseRadius(u8 target) {
    u8 weights[5][4] = {{90, 10, 0xff, 0xff}, {60, 30, 10, 0xff}, {25, 25, 25, 25}, {0xff, 10, 30, 60}, {0xff, 0xff, 10, 90}};
    u8 roll          = RandomRangeInclusive(0, 99);
    mTargetType      = 0;
    mTarget          = -1;
    cCharacter *character = gCharacterManager->GetCharacter(target);
    u8 level;
    if (character->GetAppearance().mKind == CharacterAppearance::KIND_PLAYER) {
        u16 trust         = character->mStats.mSettings.mTrust;
        cChrParam *params = cChrParam::GetInstance();
        level             = params->GetTrustLevel(trust);
    } else {
        level = 2;
    }
    u16 radius = 100;
    u8 total   = 0;
    for (u16 i = 0; i < 4; ++i) {
        if (weights[level][i] != 0xff) {
            total += weights[level][i];
            if (roll < total) {
                radius = 100 + 20 * i;
                break;
            }
        }
    }
    mRadius = ((radius * 5) << FX32_SHIFT) / 1000;
}

void cSkillObject::ChooseCharge(u8 target) {
    u8 weights[5][2]      = {{90, 10}, {75, 25}, {50, 50}, {25, 75}, {10, 90}};
    u8 roll               = RandomRangeInclusive(0, 99);
    cCharacter *character = gCharacterManager->GetCharacter(target);
    u8 level;
    if (character->GetAppearance().mKind == CharacterAppearance::KIND_PLAYER) {
        u16 trust         = character->mStats.mSettings.mTrust;
        cChrParam *params = cChrParam::GetInstance();
        level             = params->GetTrustLevel(trust);
    } else {
        level = 2;
    }
    if (roll < weights[level][0]) {
        mCharge = 1;
    } else {
        mCharge = 2;
    }
}

bool cSkillObject::SnapToGround(cVecFx32 &position) {
    cApfBin::Ground ground;
    cVecFx32 point = position;
    point.y += FX32_CONST(0.45);
    if (cMap::GetInstance()->GetGround(&ground, point)) {
        point.y = ground.mHeight;
    } else {
        return false;
    }
    fx32 height = point.y - gGameData->mCamera.mTarget.y;
    if (height < FX32_CONST(-0.45) || height > FX32_CONST(0.45)) {
        return false;
    }
    position = point;
    return true;
}
