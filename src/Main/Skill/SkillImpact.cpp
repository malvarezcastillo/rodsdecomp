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
        case 3:
            Heal(target, attack, flag);
            break;
        case 7:
            ApplyCondition(target, attack, flag);
            break;
        case 10:
            func_0209c7e8(target, attack, flag);
            break;
        case 11:
            func_0209c840(target, attack, flag);
            break;
        case 14:
            func_0209c9c4(target, attack, flag);
            break;
        case 15:
            func_0209ca80(target, attack, flag);
            break;
        case 16:
            func_0209cb10(target, attack, flag);
            break;
        case 17:
            func_0209cb60(target, attack, flag);
            break;
        case 20:
            func_0209cc64(target, attack, flag);
            break;
        case 21:
            func_0209cd04(target, attack, flag);
            break;
        case 22:
            func_0209ce70(target, attack, flag);
            break;
        case 23:
            func_0209cf84(target, attack, flag);
            break;
        case 25:
            func_0209d1d8(target, attack, flag);
            break;
        case 28:
            func_0209d258(target, attack, flag);
            break;
        case 34:
            func_0209d35c(target, attack, flag);
            break;
        case 35:
            func_0209d468(target, attack, flag);
            break;
        case 9:
            func_0209d4e8(target, attack, flag);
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
    cCharacter *character    = data_020ddb08->GetCharacter(target);
    if (character->mStats.mSettings.mElement == UnitSettings::ELEMENT_UNDEAD) {
        u32 unit = character->GetAppearance().mUnitId;
        if ((s32) unit >= 0 && (s32) unit <= 18 && Inventory::GetInstance()->GetEquipmentBonus(unit, 133, false) > 0) {
            return;
        }
        if (data_020ddb30->mGimmick == 9 && target >= 3) {
            return;
        }
        data_020ddb08->SendEvent(mCaster, target, 0, 0, (s16) level->mUnk_04, 0, 0, 0, 0, 0, 0);
    } else {
        character->mStats.AddHp(level->mUnk_06);
        character->AddDamageNumber(level->mUnk_06, 2, 0);
    }
    mCooldown[target] = level->mUnk_08;
}

void SkillImpact::ApplyCondition(s16 target, s16 attack, bool flag) {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    cCharacter *character    = data_020ddb08->GetCharacter(target);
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
    if (character->GetAppearance().mKind == 1 && (character->mStats.mSettings.mEnemyFlags & 0x10)) {
        return;
    }
    if ((data->vfunc_14() == 6 || data->vfunc_14() == 7) && conditions->IsActive(31)) {
        return;
    }
    if (mSkillId == 121 || mSkillId == 125) {
        conditions->RequestRemoval(14);
        conditions->RequestRemoval(15);
        conditions->RequestRemoval(27);
        conditions->RequestRemoval(28);
        conditions->RequestRemoval(42);
    }
    if (condition >= 11) {
        conditions->Add(condition, level->mConditionDuration << FX32_SHIFT, level->mUnk_06, level->mUnk_08);
    } else {
        if (conditions->IsActive(condition)) {
            return;
        }
        if (data_020ddb30->mGimmick == 9 && target >= 3) {
            return;
        }
        s32 duration = 0;
        if (data_020ddb08->RollSkillCondition(mSkillId, mLevel, character, condition, mSkill->mConditionRate, &duration,
                                              &character->mAbilities)) {
            data_020ddb08->SendEvent(mCaster, target, 0, 9, 0, 0, 0, condition, duration, 0, 0);
        }
    }
}

void SkillImpact::func_0209c7e8(s16 target, s16 attack, bool flag) {
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    if (flag && data->GetHitEffect()) {
        CreateEffect(target, data->GetHitEffect());
    }
    if (mSkillId == 23) {
        mCooldown[target] = 15;
    }
}

void SkillImpact::func_0209c840(s16 target, s16 attack, bool flag) {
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
        u8 count              = level->mUnk_06;
        SkillManager *manager = SkillManager::GetInstance();
        if (manager->StartHit(mCaster, target, mSkill, 8, count - 1)) {
            mSkill->mPauseTimer = 1;
        }
        mCooldown[target] = 2;
    } else if (mSkillId == 26) {
        if (flag && data->GetHitEffect()) {
            CreateEffect(target, data->GetHitEffect());
        }
        u8 count = level->mUnk_16;
        if (mSkill->mCharge == 2) {
            count = level->mUnk_00;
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

void SkillImpact::func_0209c9c4(s16 target, s16 attack, bool flag) {
    u8 effect;
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    if (mSkillId == 41) {
        effect                = CreateEffect(target, data->GetHitEffect());
        u8 count              = data->GetLevel(mLevel)->mUnk_08;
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

void SkillImpact::func_0209ca80(s16 target, s16 attack, bool flag) {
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

void SkillImpact::func_0209cb10(s16 target, s16 attack, bool flag) {
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    if (flag && data->GetHitEffect()) {
        CreateEffect(target, data->GetHitEffect());
    }
    mCooldown[target] = 15;
}

void SkillImpact::func_0209cb60(s16 target, s16 attack, bool flag) {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    cCharacter *character    = data_020ddb08->GetCharacter(target);
    CharacterStats *stats    = &character->mStats;
    u32 unit                 = character->GetAppearance().mUnitId;
    if ((s32) unit >= 0 && (s32) unit <= 18 && Inventory::GetInstance()->GetEquipmentBonus(unit, 133, false) > 0) {
        return;
    }
    if (stats->mSettings.mElement == UnitSettings::ELEMENT_UNDEAD || stats->mSettings.mRace == 0) {
        if (stats->mConditions.IsActive(31)) {
            mCooldown[target] = 180;
            return;
        }
        if (data->GetHitEffect()) {
            CreateEffect(target, data->GetHitEffect());
        }
        u8 count = level->mUnk_16;
        if (mSkill->mCharge == 2) {
            count = level->mUnk_08;
        }
        SkillManager *manager = SkillManager::GetInstance();
        if (manager->StartHit(mCaster, target, mSkill, 8, count)) {
            mSkill->mPauseTimer = 1;
        }
        mCooldown[target] = 180;
    }
}

void SkillImpact::func_0209cc64(s16 target, s16 attack, bool flag) {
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

void SkillImpact::func_0209cd04(s16 target, s16 attack, bool flag) {
    s16 id                = mSkillId;
    cSkillData *data      = cSkillDatabase::GetInstance()->GetSkill(id);
    cCharacter *character = data_020ddb08->GetCharacter(target);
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
            KnockBack(target, angle, (data->GetLevel(mLevel)->mUnk_06 << FX32_SHIFT) / 100);
        }
    }
    if (mSkillId == 127) {
        mCooldown[target] = 15;
    }
}

void SkillImpact::func_0209ce70(s16 target, s16 attack, bool flag) {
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
            cCharacter *character = data_020ddb08->GetCharacter(target);
            u16 angle             = hit->mDirection - character->mDirection;
            fx32 scale;
            if (mSkill->mCharge == 2) {
                scale = (level->mUnk_00 << FX32_SHIFT) / 100;
            } else {
                scale = (level->mUnk_06 << FX32_SHIFT) / 100;
            }
            KnockBack(target, angle, scale);
        }
    }
    if (hit->mData->mFlags & 4) {
        mSkill->StopEffect((u8) attack);
        mCooldown[target] = 0;
    }
}

void SkillImpact::func_0209cf84(s16 target, s16 attack, bool flag) {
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
    cCharacter *character = data_020ddb08->GetCharacter(target);
    if (mHitCount) {
        if (data_020ddb08->HitCharacter(target, mCaster, (s16) mSkill->mIndex, (u8) attack, 0)) {
            if (data->GetHitEffect()) {
                CreateEffect(target, data->GetHitEffect());
            }
            HitReaction(character);
        }
        AttackManager::GetInstance()->GetAttack(attack)->mUnk_1A_2 = 1;
    } else if (flag) {
        if (data->GetHitEffect()) {
            CreateEffect(target, data->GetHitEffect());
        }
        u16 angle = mSkill->mDirection - character->mDirection;
        fx32 scale;
        if (mSkill->mCharge == 2) {
            scale = (level->mUnk_00 << FX32_SHIFT) / 100;
        } else {
            scale = (level->mUnk_06 << FX32_SHIFT) / 100;
        }
        KnockBack(target, angle, scale);
        if (mSkillId == 15) {
            const AttackData *params = SkillManager::GetInstance()->GetAttackData(16, mCaster);
            cCharacter *caster       = data_020ddb08->GetCharacter(mCaster);
            if (caster) {
                u16 direction          = mSkill->mDirection;
                AttackManager *manager = AttackManager::GetInstance();
                cAttack *hit           = manager->CreateAttack(params, character->GetPosition(), direction, false, 0);
                if (hit) {
                    hit->mSource     = caster->GetId();
                    hit->mSkillIndex = mSkill->mIndex;
                    hit->SetRadiusScale(FX_MulInline(character->vfunc_34(), FX32_CONST(1.1)));
                    hit->mUnk_51 = target;
                }
                mSkill->mUnk_25E = level->mUnk_04 * level->mUnk_02 / 100;
                mLastTarget      = target;
                ++mHitCount;
            }
        }
    }
}

void SkillImpact::func_0209d1d8(s16 target, s16 attack, bool flag) {
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    if (flag && data->GetHitEffect()) {
        CreateEffect(target, data->GetHitEffect());
    }
    u8 count = data->GetLevel(mLevel)->mUnk_16 - 1;
    if (count) {
        SkillManager *manager = SkillManager::GetInstance();
        if (manager->StartHit(mCaster, target, mSkill, 8, count)) {
            mSkill->mPauseTimer = 1;
        }
    }
}

void SkillImpact::func_0209d258(s16 target, s16 attack, bool flag) {
    s16 id                = mSkillId;
    cSkillData *data      = cSkillDatabase::GetInstance()->GetSkill(id);
    cCharacter *character = data_020ddb08->GetCharacter(target);
    CharacterStats *stats = &character->mStats;
    if (character->GetAppearance().mKind == 1) {
        if (stats->mSettings.mEnemyFlags & 0x10) {
            return;
        }
        if (mSkillId == 52 && stats->mSettings.mRace == 3) {
            return;
        }
    }
    if (stats->mConditions.IsActive(31)) {
        return;
    }
    HitReaction(character);
    s32 condition = data->GetCondition();
    s32 duration  = 0;
    if (data_020ddb30->mGimmick == 9 && target >= 3) {
        return;
    }
    if (data_020ddb08->RollSkillCondition(mSkillId, mLevel, character, condition, mSkill->mConditionRate, &duration,
                                          &character->mAbilities)) {
        data_020ddb08->SendEvent(mCaster, target, 0, 9, 0, 0, 0, condition, duration, 0, 0);
    }
}

void SkillImpact::func_0209d35c(s16 target, s16 attack, bool flag) {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    cCharacter *character    = data_020ddb08->GetCharacter(target);
    if (mSkillId != 60) {
        u32 unit = character->GetAppearance().mUnitId;
        if ((s32) unit >= 0 && (s32) unit <= 18 && Inventory::GetInstance()->GetEquipmentBonus(unit, 133, false) > 0) {
            return;
        }
    }
    if (!level->mUnk_06 && !character->mBits.mUnk_16) {
        return;
    }
    character->mStats.mConditions.RequestRemoval(31);
    if (level->mUnk_06 && data_020ddb08->HitCharacter(target, mCaster, (s16) mSkill->mIndex, (u8) attack, 0)) {
        HitReaction(character);
    }
    if (mSkillId == 72) {
        AttackManager::GetInstance()->GetAttack(attack)->mUnk_1A_2 = 1;
        mSkill->mDuration                                          = FX32_CONST(2);
    }
    mCooldown[target] = 15;
}

void SkillImpact::func_0209d468(s16 target, s16 attack, bool flag) {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    cCharacter *character    = data_020ddb08->GetCharacter(target);
    cCondition *conditions   = &character->mStats.mConditions;
    s32 condition            = data->GetCondition();
    if (condition == 46) {
        conditions->RequestRemoval(47);
    } else {
        conditions->RequestRemoval(46);
    }
    conditions->Add(condition, level->mConditionDuration << FX32_SHIFT, 0, 0);
    mCooldown[target] = 0;
}

void SkillImpact::func_0209d4e8(s16 target, s16 attack, bool flag) {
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
    params.mId     = effect;
    params.mUnk_10 = FX32_CONST(0.5);
    cVecFx32 offset(0, 0, 0);
    return EffectManager::GetInstance()->AttachEffect(&params, target, offset, false);
}

void SkillImpact::KnockBack(s32 target, u16 direction, fx32 scale) {
    cCharacter *character = data_020ddb08->GetCharacter(target);
    cVecFx32 delta;
    if (character->GetAppearance().mKind == 1 && character->GetAppearance().mJob == 36) {
        return;
    }
    delta.x = 0;
    delta.y = 0;
    delta.z = 96;
    delta.z = FX_MulInline(delta.z, scale);
    RotateY(character->mKnockback, delta.x, delta.y, delta.z, direction);
    character->ClearFlag(16);
    character->ClearFlag(32);
    character->ClearFlag(64);
    character->SetFlag(0x80000);
}

void SkillImpact::HitReaction(cCharacter *character) {
    if (character->mMotion != 3 && character->mMotion != 4 && character->mMotion != 6) {
        character->PlayMotion(7, FX32_ONE);
    }
    character->mHitCooldown = FX32_CONST(10);
}
