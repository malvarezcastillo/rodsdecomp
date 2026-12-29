#include "Character/cCharacter.hpp"
#include "Effect/EffectManager.hpp"
#include "Item/Inventory.hpp"
#include "Network/Network.hpp"
#include "Skill/AttackManager.hpp"
#include "Skill/SkillManager.hpp"
#include "Skill/cSkillDatabase.hpp"
#include "Skill/cSkillObject.hpp"
#include "System/GameData.hpp"

#pragma thumb on

SkillImpact::SkillImpact() :
    mSkill(NULL),
    mSkillId(0),
    mType(0),
    mHitCount(0),
    mLastTarget(-1) {}

void SkillImpact::Start(cSkillObject *skill, s16 id, u8 level, s16 caster) {
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    mSkill           = skill;
    mSkillId         = id;
    mLevel           = level;
    mCaster          = caster;
    mHitCount        = 0;
    mLastTarget      = -1;
    mType            = data->GetExecutionType();
    for (u8 i = 0; i < 32; ++i) {
        mCooldown[i] = 0;
    }
}

void SkillImpact::Reset() {
    mSkill      = NULL;
    mSkillId    = 0;
    mType       = 0;
    mCaster     = 0;
    mHitCount   = 0;
    mLastTarget = -1;
    for (u8 i = 0; i < 32; ++i) {
        mCooldown[i] = 0;
    }
}

void SkillImpact::Apply(s16 target, s16 attack, bool flag) {
    if (!mSkill) {
        return;
    }
    AttackManager::GetInstance()->GetAttack(attack);
    mCooldown[target] = 9999;
    switch (mType) {
        case cSkillData::EXECUTION_SANCTUARY:
            Heal(target, attack, flag);
            break;
        case cSkillData::EXECUTION_AREA_CONDITION:
            ApplyCondition(target, attack, flag);
            break;
        case cSkillData::EXECUTION_WALL:
            HitWall(target, attack, flag);
            break;
        case cSkillData::EXECUTION_POSITIONS:
            HitPosition(target, attack, flag);
            break;
        case cSkillData::EXECUTION_AREA_MAGIC:
            HitAreaMagic(target, attack, flag);
            break;
        case cSkillData::EXECUTION_MAGIC_SHOT:
            HitMagicShot(target, attack, flag);
            break;
        case cSkillData::EXECUTION_FIRE_PILLAR:
            HitFirePillar(target, attack, flag);
            break;
        case cSkillData::EXECUTION_MAGNUS_EXORCISMUS:
            HitMagnusExorcismus(target, attack, flag);
            break;
        case cSkillData::EXECUTION_REPEATED_ATTACK:
            HitRepeatedly(target, attack, flag);
            break;
        case cSkillData::EXECUTION_AREA_ATTACK:
            HitArea(target, attack, flag);
            break;
        case cSkillData::EXECUTION_SHOT:
            HitShot(target, attack, flag);
            break;
        case cSkillData::EXECUTION_KNOCK_BACK:
            HitWithKnockBack(target, attack, flag);
            break;
        case cSkillData::EXECUTION_BLITZ_BEAT:
            HitBlitzBeat(target, attack, flag);
            break;
        case cSkillData::EXECUTION_CONDITION_TRAP:
            HitConditionTrap(target, attack, flag);
            break;
        case cSkillData::EXECUTION_REVEAL_HIDDEN:
            RevealHidden(target, attack, flag);
            break;
        case cSkillData::EXECUTION_PROTECTION:
            ApplyProtection(target, attack, flag);
            break;
        case cSkillData::EXECUTION_BOLTS:
            HitBolt(target, attack, flag);
            break;
        default:
            s16 id           = mSkillId;
            cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
            if (flag && data->GetHitEffect()) {
                CreateEffect(target, data->GetHitEffect());
            }
            break;
    }
}

bool SkillImpact::CanHit(s32 target) {
    if (mCooldown[target] > 0) {
        --mCooldown[target];
        return false;
    }
    if (mSkillId == 15 && mHitCount && mLastTarget == target) {
        return false;
    }
    return true;
}

void SkillImpact::Heal(s16 target, s16 attack, bool flag) {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    cCharacter *character    = gCharacterManager->GetCharacter(target);
    if (character->mStats.mSettings.mElement == UnitSettings::ELEMENT_UNDEAD) {
        u32 unit = character->GetAppearance().mUnitId;
        if ((s32) unit >= 0 && (s32) unit <= 18 && Inventory::GetInstance()->GetEquipmentBonus(unit, 133, false) > 0) {
            return;
        }
        if (gGameData->mGimmick == 9 && target >= 3) {
            return;
        }
        gCharacterManager->SendEvent(mCaster, target, 0, 0, (s16) level->mPower, 0, 0, 0, 0, 0, 0);
    } else {
        character->mStats.AddHp(level->mValue);
        character->AddDamageNumber(level->mValue, 2, 0);
    }
    mCooldown[target] = level->mValue2;
}

void SkillImpact::ApplyCondition(s16 target, s16 attack, bool flag) {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    cCharacter *character    = gCharacterManager->GetCharacter(target);
    cCondition *conditions   = &character->mStats.mConditions;
    s32 condition            = data->GetCondition();
    if (mSkillId == 121 || mSkillId == 122) {
        ItemType type = ITEM_CONSUMPTION;
        s32 unit      = character->GetAppearance().mUnitId;
        Inventory::GetInstance()->GetEquippedItem(unit, SLOT_RIGHT_HAND, &type, NULL);
        if (type != ITEM_1H_AX && type != ITEM_2H_AX && type != ITEM_CLUB) {
            return;
        }
    }
    if (character->GetAppearance().mKind == CharacterAppearance::KIND_ENEMY &&
        (character->mStats.mSettings.mEnemyFlags & 0x10)) {
        return;
    }
    if ((data->GetCategory() == cSkillData::CATEGORY_PHYSICAL_DEBUFF ||
         data->GetCategory() == cSkillData::CATEGORY_MAGIC_DEBUFF) &&
        conditions->IsActive(cCondition::STEALTH)) {
        return;
    }
    if (mSkillId == 121 || mSkillId == 125) {
        conditions->RequestRemoval(cCondition::ONE_HAND_QUICKEN);
        conditions->RequestRemoval(cCondition::TWO_HAND_QUICKEN);
        conditions->RequestRemoval(cCondition::ADRENALINE_RUSH);
        conditions->RequestRemoval(cCondition::FULL_ADRENALINE_RUSH);
        conditions->RequestRemoval(cCondition::SHADOW_QUICKEN);
    }
    if (condition >= cCondition::FIRST_MODIFIER) {
        conditions->Add(condition, level->mConditionDuration << FX32_SHIFT, level->mValue, level->mValue2);
    } else {
        if (conditions->IsActive(condition)) {
            return;
        }
        if (gGameData->mGimmick == 9 && target >= 3) {
            return;
        }
        s32 duration = 0;
        if (gCharacterManager->RollSkillCondition(mSkillId, mLevel, character, condition, mSkill->mConditionRate, &duration,
                                                  &character->mAbilities)) {
            gCharacterManager->SendEvent(mCaster, target, 0, 9, 0, 0, 0, condition, duration, 0, 0);
        }
    }
}

void SkillImpact::HitWall(s16 target, s16 attack, bool flag) {
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    if (flag && data->GetHitEffect()) {
        CreateEffect(target, data->GetHitEffect());
    }
    if (mSkillId == 23) {
        mCooldown[target] = 15;
    }
}

void SkillImpact::HitPosition(s16 target, s16 attack, bool flag) {
    cSkillData::Level *level;
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    level            = data->GetLevel(mLevel);
    if (mSkillId == 181) {
        mCooldown[target] = 20;
    } else if (mSkillId == 32) {
        if (flag && data->GetHitEffect()) {
            CreateEffect(target, data->GetHitEffect());
        }
        u8 count              = level->mValue;
        SkillManager *manager = SkillManager::GetInstance();
        if (manager->StartHit(mCaster, target, mSkill, 8, count - 1)) {
            mSkill->mPauseTimer = 1;
        }
        mCooldown[target] = 2;
    } else if (mSkillId == 26) {
        if (flag && data->GetHitEffect()) {
            CreateEffect(target, data->GetHitEffect());
        }
        u8 count = level->mHitCount;
        if (mSkill->mCharge == 2) {
            count = level->mChargedValue;
        }
        if (count - 1 > 0) {
            SkillManager *manager = SkillManager::GetInstance();
            if (manager->StartHit(mCaster, target, mSkill, 8, count - 1)) {
                mSkill->mPauseTimer = 1;
            }
        }
    } else if (mSkillId == 165) {
        if (flag && data->GetHitEffect()) {
            CreateEffect(target, data->GetHitEffect());
        }
        mCooldown[target] = 2;
    } else {
        if (flag && data->GetHitEffect()) {
            CreateEffect(target, data->GetHitEffect());
        }
        mCooldown[target] = 15;
    }
}

void SkillImpact::HitAreaMagic(s16 target, s16 attack, bool flag) {
    u8 effect;
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    if (mSkillId == 41) {
        effect                = CreateEffect(target, data->GetHitEffect());
        u8 count              = data->GetLevel(mLevel)->mValue2;
        SkillManager *manager = SkillManager::GetInstance();
        if (manager->StartHit(mCaster, target, mSkill, 8, count - 1)) {
            mSkill->mPauseTimer = 1;
        }
        EffectManager::GetInstance()->GetEffect(effect)->SetLifetime(count * FX32_CONST(8));
    } else {
        if (flag && data->GetHitEffect()) {
            CreateEffect(target, data->GetHitEffect());
        }
        mCooldown[target] = 15;
    }
}

void SkillImpact::HitMagicShot(s16 target, s16 attack, bool flag) {
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    if (flag && data->GetHitEffect()) {
        u8 effect = CreateEffect(target, data->GetHitEffect());
        if (mSkillId == 33) {
            EffectManager::GetInstance()->GetEffect(effect)->SetLifetime(FX32_CONST(30));
        }
    }
    cAttack *hit = AttackManager::GetInstance()->GetAttack(attack);
    if (hit->mData->mFlags & 4) {
        mSkill->StopEffect((u8) attack);
        mCooldown[target] = 0;
    }
}

void SkillImpact::HitFirePillar(s16 target, s16 attack, bool flag) {
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    if (flag && data->GetHitEffect()) {
        CreateEffect(target, data->GetHitEffect());
    }
    mCooldown[target] = 15;
}

void SkillImpact::HitMagnusExorcismus(s16 target, s16 attack, bool flag) {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    cCharacter *character    = gCharacterManager->GetCharacter(target);
    CharacterStats *stats    = &character->mStats;
    u32 unit                 = character->GetAppearance().mUnitId;
    if ((s32) unit >= 0 && (s32) unit <= 18 && Inventory::GetInstance()->GetEquipmentBonus(unit, 133, false) > 0) {
        return;
    }
    if (stats->mSettings.mElement == UnitSettings::ELEMENT_UNDEAD || stats->mSettings.mRace == UnitSettings::RACE_DEMON) {
        if (stats->mConditions.IsActive(cCondition::STEALTH)) {
            mCooldown[target] = 180;
            return;
        }
        if (data->GetHitEffect()) {
            CreateEffect(target, data->GetHitEffect());
        }
        u8 count = level->mHitCount;
        if (mSkill->mCharge == 2) {
            count = level->mValue2;
        }
        SkillManager *manager = SkillManager::GetInstance();
        if (manager->StartHit(mCaster, target, mSkill, 8, count)) {
            mSkill->mPauseTimer = 1;
        }
        mCooldown[target] = 180;
    }
}

void SkillImpact::HitRepeatedly(s16 target, s16 attack, bool flag) {
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    if (flag) {
        if (mSkillId == 150) {
            ++mHitCount;
            if (mHitCount == mSkill->mTapCount) {
                CreateEffect(target, 7);
            } else if (mHitCount % 2 == 1) {
                CreateEffect(target, 5);
            } else {
                CreateEffect(target, 6);
            }
        } else if (data->GetHitEffect()) {
            CreateEffect(target, data->GetHitEffect());
        }
    }
    mCooldown[target] = 0;
}

void SkillImpact::HitArea(s16 target, s16 attack, bool flag) {
    s16 id                = mSkillId;
    cSkillData *data      = cSkillDatabase::GetInstance()->GetSkill(id);
    cCharacter *character = gCharacterManager->GetCharacter(target);
    if (flag && data->GetHitEffect()) {
        CreateEffect(target, data->GetHitEffect());
    }
    if (mSkillId == 18 || mSkillId == 19) {
        ++mHitCount;
        if (mHitCount == 1) {
            SkillManager::GetInstance()->ShakeCamera(FX32_CONST(30), FX32_CONST(0.2), 0);
        }
    } else if (mSkillId == 113 || mSkillId == 131) {
        bool active = Multiplayer::IsActive();
        if (!active && flag) {
            cAttack *hit    = AttackManager::GetInstance()->GetAttack(attack);
            cVecFx32 origin = hit->GetPosition();
            cVecFx32 pos    = character->GetPosition();
            u16 angle       = FX_Atan2Idx(pos.x - origin.x, pos.z - origin.z) - character->mDirection;
            KnockBack(target, angle, (data->GetLevel(mLevel)->mValue << FX32_SHIFT) / 100);
        }
    }
    if (mSkillId == 127) {
        mCooldown[target] = 15;
    }
}

void SkillImpact::HitShot(s16 target, s16 attack, bool flag) {
    cSkillData::Level *level;
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    level            = data->GetLevel(mLevel);
    if (flag && data->GetHitEffect()) {
        CreateEffect(target, data->GetHitEffect());
    }
    cAttack *hit = AttackManager::GetInstance()->GetAttack(attack);
    if (mSkillId == 48 || mSkillId == 58) {
        bool active = Multiplayer::IsActive();
        if (!active && flag) {
            cCharacter *character = gCharacterManager->GetCharacter(target);
            u16 angle             = hit->mDirection - character->mDirection;
            fx32 scale;
            if (mSkill->mCharge == 2) {
                scale = (level->mChargedValue << FX32_SHIFT) / 100;
            } else {
                scale = (level->mValue << FX32_SHIFT) / 100;
            }
            KnockBack(target, angle, scale);
        }
    }
    if (hit->mData->mFlags & 4) {
        mSkill->StopEffect((u8) attack);
        mCooldown[target] = 0;
    }
}

void SkillImpact::HitWithKnockBack(s16 target, s16 attack, bool flag) {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    bool active              = Multiplayer::IsActive();
    if (active) {
        if (flag && data->GetHitEffect()) {
            CreateEffect(target, data->GetHitEffect());
        }
        return;
    }
    cCharacter *character = gCharacterManager->GetCharacter(target);
    if (mHitCount) {
        if (gCharacterManager->HitCharacter(target, mCaster, (s16) mSkill->mIndex, (u8) attack, 0)) {
            if (data->GetHitEffect()) {
                CreateEffect(target, data->GetHitEffect());
            }
            HitReaction(character);
        }
        AttackManager::GetInstance()->GetAttack(attack)->mRemove = 1;
    } else if (flag) {
        if (data->GetHitEffect()) {
            CreateEffect(target, data->GetHitEffect());
        }
        u16 angle = mSkill->mDirection - character->mDirection;
        fx32 scale;
        if (mSkill->mCharge == 2) {
            scale = (level->mChargedValue << FX32_SHIFT) / 100;
        } else {
            scale = (level->mValue << FX32_SHIFT) / 100;
        }
        KnockBack(target, angle, scale);
        if (mSkillId == 15) {
            const AttackData *params = SkillManager::GetInstance()->GetAttackData(16, mCaster);
            cCharacter *caster       = gCharacterManager->GetCharacter(mCaster);
            if (caster) {
                u16 direction          = mSkill->mDirection;
                AttackManager *manager = AttackManager::GetInstance();
                cAttack *hit           = manager->CreateAttack(params, character->GetPosition(), direction, false, 0);
                if (hit) {
                    hit->mSource     = caster->GetId();
                    hit->mSkillIndex = mSkill->mIndex;
                    hit->SetRadiusScale(FX_MulInline(character->vfunc_34(), FX32_CONST(1.1)));
                    hit->mFollowedCharacter = target;
                }
                mSkill->mPower = level->mPower * level->mChargedPower / 100;
                mLastTarget    = target;
                ++mHitCount;
            }
        }
    }
}

void SkillImpact::HitBlitzBeat(s16 target, s16 attack, bool flag) {
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    if (flag && data->GetHitEffect()) {
        CreateEffect(target, data->GetHitEffect());
    }
    u8 count = data->GetLevel(mLevel)->mHitCount - 1;
    if (count) {
        SkillManager *manager = SkillManager::GetInstance();
        if (manager->StartHit(mCaster, target, mSkill, 8, count)) {
            mSkill->mPauseTimer = 1;
        }
    }
}

void SkillImpact::HitConditionTrap(s16 target, s16 attack, bool flag) {
    s16 id                = mSkillId;
    cSkillData *data      = cSkillDatabase::GetInstance()->GetSkill(id);
    cCharacter *character = gCharacterManager->GetCharacter(target);
    CharacterStats *stats = &character->mStats;
    if (character->GetAppearance().mKind == CharacterAppearance::KIND_ENEMY) {
        if (stats->mSettings.mEnemyFlags & 0x10) {
            return;
        }
        if (mSkillId == 52 && stats->mSettings.mRace == UnitSettings::RACE_PLANT) {
            return;
        }
    }
    if (stats->mConditions.IsActive(cCondition::STEALTH)) {
        return;
    }
    HitReaction(character);
    s32 condition = data->GetCondition();
    s32 duration  = 0;
    if (gGameData->mGimmick == 9 && target >= 3) {
        return;
    }
    if (gCharacterManager->RollSkillCondition(mSkillId, mLevel, character, condition, mSkill->mConditionRate, &duration,
                                              &character->mAbilities)) {
        gCharacterManager->SendEvent(mCaster, target, 0, 9, 0, 0, 0, condition, duration, 0, 0);
    }
}

void SkillImpact::RevealHidden(s16 target, s16 attack, bool flag) {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    cCharacter *character    = gCharacterManager->GetCharacter(target);
    if (mSkillId != 60) {
        u32 unit = character->GetAppearance().mUnitId;
        if ((s32) unit >= 0 && (s32) unit <= 18 && Inventory::GetInstance()->GetEquipmentBonus(unit, 133, false) > 0) {
            return;
        }
    }
    if (!level->mValue && !character->mBits.mHiding) {
        return;
    }
    character->mStats.mConditions.RequestRemoval(cCondition::STEALTH);
    if (level->mValue && gCharacterManager->HitCharacter(target, mCaster, (s16) mSkill->mIndex, (u8) attack, 0)) {
        HitReaction(character);
    }
    if (mSkillId == 72) {
        AttackManager::GetInstance()->GetAttack(attack)->mRemove = 1;
        mSkill->mDuration                                        = FX32_CONST(2);
    }
    mCooldown[target] = 15;
}

void SkillImpact::ApplyProtection(s16 target, s16 attack, bool flag) {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    cCharacter *character    = gCharacterManager->GetCharacter(target);
    cCondition *conditions   = &character->mStats.mConditions;
    s32 condition            = data->GetCondition();
    if (condition == cCondition::SAFETY_WALL) {
        conditions->RequestRemoval(cCondition::PNEUMA);
    } else {
        conditions->RequestRemoval(cCondition::SAFETY_WALL);
    }
    conditions->Add(condition, level->mConditionDuration << FX32_SHIFT, 0, 0);
    mCooldown[target] = 0;
}

void SkillImpact::HitBolt(s16 target, s16 attack, bool flag) {
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    if (flag && data->GetHitEffect()) {
        CreateEffect(target, data->GetHitEffect());
    }
    mCooldown[target] = 0;
}

u8 SkillImpact::CreateEffect(s32 target, u16 effect) {
    EffectParams params;
    params.Init();
    params.mId          = effect;
    params.mDepthOffset = FX32_CONST(0.5);
    cVecFx32 offset(0, 0, 0);
    return EffectManager::GetInstance()->AttachEffect(&params, target, offset, false);
}

void SkillImpact::KnockBack(s32 target, u16 direction, fx32 scale) {
    cCharacter *character = gCharacterManager->GetCharacter(target);
    cVecFx32 delta;
    if (character->GetAppearance().mKind == CharacterAppearance::KIND_ENEMY && character->GetAppearance().mJob == 36) {
        return;
    }
    delta.x = 0;
    delta.y = 0;
    delta.z = 96;
    delta.z = FX_MulInline(delta.z, scale);
    RotateY(character->mKnockback, delta.x, delta.y, delta.z, direction);
    character->ClearFlag(cCharacter::FLAG_NO_WALL_COLLISION);
    character->ClearFlag(cCharacter::FLAG_NO_FLOOR);
    character->ClearFlag(cCharacter::FLAG_NO_GRAVITY);
    character->SetFlag(cCharacter::FLAG_KNOCKED_BACK);
}

void SkillImpact::HitReaction(cCharacter *character) {
    if (character->mMotion != cCharacter::MOTION_ATTACK_1 && character->mMotion != cCharacter::MOTION_ATTACK_2 &&
        character->mMotion != cCharacter::MOTION_SKILL) {
        character->PlayMotion(cCharacter::MOTION_HIT, FX32_ONE);
    }
    character->mHitCooldown = FX32_CONST(10);
}
