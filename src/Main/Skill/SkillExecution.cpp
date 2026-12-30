#include "008_MainEffect/cMainEffect.hpp"
#include "054_FieldMenuMap/cFieldMenuMap.hpp"
#include "Character/cAction.hpp"
#include "Character/cEnemyData.hpp"
#include "Effect/EffectManager.hpp"
#include "Graphics/FadeManager.hpp"
#include "Item/Inventory.hpp"
#include "Map/FieldController.hpp"
#include "Menu/MenuManager.hpp"
#include "Menu/ShortcutManager.hpp"
#include "Network/Network.hpp"
#include "Script/CAdvManager.hpp"
#include "Script/CAdvScript.hpp"
#include "Script/CFlag.hpp"
#include "Skill/AttackManager.hpp"
#include "Skill/SkillManager.hpp"
#include "Skill/cSkillDatabase.hpp"
#include "Skill/cSkillObject.hpp"
#include "Sound/SoundManager.hpp"
#include "System/GameData.hpp"
#include "System/Random.hpp"
#include "System/cTaskManager.hpp"

#include <nnsys/g3d.h>

#pragma thumb on

SkillExecution::SkillExecution() :
    mSkill(NULL),
    mSkillId(0),
    mLevel(0),
    mType(0),
    mCaster(0) {}

void SkillExecution::Start(cSkillObject *skill, s16 id, u8 level, s16 caster) {
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    mSkill           = skill;
    mSkillId         = id;
    mLevel           = level;
    mCaster          = caster;
    mType            = data->GetExecutionType();
}

void SkillExecution::Reset() {
    mSkill   = NULL;
    mSkillId = 0;
    mType    = 0;
}

void SkillExecution::Execute() {
    cAction *caster         = static_cast<cAction *>(gCharacterManager->GetCharacter(mCaster));
    caster->mSkillId        = 255;
    caster->mEventMoveState = 0;
    if (mSkill->mTarget != -1 && mSkill->IsTargetedMagic()) {
        cAction *target = static_cast<cAction *>(gCharacterManager->GetCharacter(mSkill->mTarget));
        u32 unit        = target->GetAppearance().mUnitId;
        if ((s32) unit >= 0 && (s32) unit <= 18 && Inventory::GetInstance()->GetEquipmentBonus(unit, 133, false) > 0) {
            MenuManager::GetInstance()->mSubMenu->mRedraw = true;
            mSkill->mDuration                             = FX32_CONST(4);
            return;
        }
    }
    {
        cVecFx32 origin   = caster->GetPosition();
        cVecFx32 position = mSkill->mPositions[0];
        s16 slot          = mSkill->mTarget;
        if (slot != -1 && slot != mCaster) {
            position = gCharacterManager->GetCharacter(slot)->GetPosition();
        }
        caster->SetDirection(FX_Atan2Idx(position.x - origin.x, position.z - origin.z));
    }
    switch (mType) {
        case cSkillData::EXECUTION_HEAL:
            Heal();
            break;
        case cSkillData::EXECUTION_REVIVE:
            Revive();
            break;
        case cSkillData::EXECUTION_CURE:
            CureConditions();
            break;
        case cSkillData::EXECUTION_SANCTUARY:
            CastSanctuary();
            break;
        case cSkillData::EXECUTION_RESTORE_HP:
            RestoreHp();
            break;
        case cSkillData::EXECUTION_RESTORE_SP:
            RestoreSp();
            break;
        case cSkillData::EXECUTION_CONDITION:
            ApplyCondition();
            break;
        case cSkillData::EXECUTION_AREA_CONDITION:
            ApplyAreaCondition();
            break;
        case cSkillData::EXECUTION_ENCHANT_WEAPON:
            EnchantWeapon();
            break;
        case cSkillData::EXECUTION_BOLTS:
            CastBolts();
            break;
        case cSkillData::EXECUTION_WALL:
            CreateWall();
            break;
        case cSkillData::EXECUTION_POSITIONS:
            StrikePositions();
            break;
        case cSkillData::EXECUTION_LINE:
            StrikeLine();
            break;
        case cSkillData::EXECUTION_HEAVENS_DRIVE:
            CastHeavensDrive();
            break;
        case cSkillData::EXECUTION_AREA_MAGIC:
            CastAreaMagic();
            break;
        case cSkillData::EXECUTION_MAGIC_SHOT:
            ShootMagic();
            break;
        case cSkillData::EXECUTION_FIRE_PILLAR:
            CastFirePillar();
            break;
        case cSkillData::EXECUTION_MAGNUS_EXORCISMUS:
            CastMagnusExorcismus();
            break;
        case cSkillData::EXECUTION_TARGET:
            StrikeTarget();
            break;
        case cSkillData::EXECUTION_ATTACK:
            Attack();
            break;
        case cSkillData::EXECUTION_REPEATED_ATTACK:
            AttackRepeatedly();
            break;
        case cSkillData::EXECUTION_AREA_ATTACK:
            AttackArea();
            break;
        case cSkillData::EXECUTION_SHOT:
            Shoot();
            break;
        case cSkillData::EXECUTION_KNOCK_BACK:
            AttackWithKnockBack();
            break;
        case cSkillData::EXECUTION_CHARGE:
            ChargeAttack();
            break;
        case cSkillData::EXECUTION_BLITZ_BEAT:
            CastBlitzBeat();
            break;
        case cSkillData::EXECUTION_FALCON_ARROW:
            CastFalconArrow();
            break;
        case cSkillData::EXECUTION_DAMAGE_TRAP:
            SetDamageTrap();
            break;
        case cSkillData::EXECUTION_CONDITION_TRAP:
            SetConditionTrap();
            break;
        case cSkillData::EXECUTION_REMOVE_TRAP:
            RemoveTrap();
            break;
        case cSkillData::EXECUTION_SPRING_TRAP:
            SpringTrap();
            break;
        case cSkillData::EXECUTION_MONSTER_PROPERTY:
            ShowMonsterProperty();
            break;
        case cSkillData::EXECUTION_STEAL:
            StealItem();
            break;
        case cSkillData::EXECUTION_TELEPORT:
            Teleport();
            break;
        case cSkillData::EXECUTION_REVEAL_HIDDEN:
            RevealHidden();
            break;
        case cSkillData::EXECUTION_PROTECTION:
            CreateProtection();
            break;
        case cSkillData::EXECUTION_ELEMENT_RATE:
            RaiseElementRate();
            break;
    }
    cSkillData::Level *level;
    u16 delay;
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    level            = data->GetLevel(mLevel);
    delay            = level->mDelay;
    if (cTaskManager::GetInstance()->mHalfFrameRate) {
        delay /= 2;
    }
    u16 local = 0;
    if (Multiplayer::GetInstance()) {
        local = Multiplayer::GetInstance()->GetLocalId();
    }
    if (mCaster == local) {
        ShortcutManager::GetInstance()->mSkillDelay = delay << FX32_SHIFT;
    } else {
        caster->mSkillDelay = delay;
    }
    MenuManager::GetInstance()->mSubMenu->mRedraw = true;
    CAdvScript *script                            = CAdvManager::GetInstance()->mScript;
    if (!script->IsRunning() && !FadeManager::GetInstance()->mFading && data->GetCategory() != cSkillData::CATEGORY_TRAP) {
        if (caster->GetAppearance().mKind == CharacterAppearance::KIND_ENEMY && data->GetSoundId() == 0xffff) {
            cEnemyData::GetInstance()->PlaySound(0, (u8) caster->GetAppearance().mJob);
        } else if (data->GetSoundId()) {
            SoundManager *sound = gSoundManager;
            u16 id              = data->GetSoundId();
            sound->PlaySound(id, -1);
        }
    }
    if (mSkill->mCharge == 2) {
        mSkill->mPower         = level->mChargedPower;
        mSkill->mConditionRate = level->mValue2;
    } else {
        mSkill->mPower         = level->mPower;
        mSkill->mConditionRate = level->mConditionRate;
    }
    u32 unit               = caster->GetAppearance().mUnitId;
    cChrAbility *abilities = &caster->mAbilities;
    u8 tier                = mSkill->mTier;
    SkillManager *manager  = SkillManager::GetInstance();
    s32 cost               = manager->GetSpCost(mSkillId, mLevel, tier);
    // Fake match: without the cast, which has no effect, the ID is loaded after the call to GetInstance.
    if ((s32) unit >= 0 && (s32) unit <= 18 && Inventory::GetInstance()->GetEquipmentBonus((u32) unit, 120, false) > 0) {
        cost *= 2;
    }
    if (caster->GetAppearance().mKind != CharacterAppearance::KIND_ENEMY) {
        caster->mStats.AddSp(-cost);
    }
    abilities->IncrementUses(mSkillId);
}

void SkillExecution::Heal() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    s32 amount;
    // Fake match: without this second variable for the manager, the stack has another layout.
    cCharacterManager *characters = gCharacterManager;
    cCharacter *caster            = gCharacterManager->GetCharacter(mCaster);
    cCharacter *target            = gCharacterManager->GetCharacter(mSkill->mTarget);
    PlayMotion(mCaster);
    amount = (caster->mStats.GetBaseLevel() + caster->mStats.GetInt()) / 8 * ((mLevel + 1) * 8 + 4);
    if (mSkillId == 168) {
        amount = amount * 70 / 100;
    }
    if (mSkillId == 69 && target->mStats.mSettings.mElement == UnitSettings::ELEMENT_UNDEAD) {
        AttachEffect(data->GetHitEffect(), target->GetId());
        if (gGameData->mGimmick == 9 && mSkill->mTarget >= 3) {
            return;
        }
        u32 unit = target->GetAppearance().mUnitId;
        if ((s32) unit >= 0 && (s32) unit <= 18 && Inventory::GetInstance()->GetEquipmentBonus(unit, 133, false) > 0) {
            amount = 0;
        }
        characters->SendEvent(mCaster, mSkill->mTarget, 0, 0, amount / 2, 0, 0, 0, 0, 0, 0);
    } else {
        u16 effect = data->GetTargetEffect() + level->mValue;
        AttachEffect(effect, target->GetId());
        target->mStats.AddHp(amount);
        target->AddDamageNumber((u16) amount, 2, 0);
    }

    for (s32 i = 3; i < 13; ++i) {
        cAction *enemy = static_cast<cAction *>(characters->GetCharacter(i));
        if (enemy && enemy->GetThreatTarget() != -1 &&
            VEC_Distance(&caster->GetPosition(), &enemy->GetPosition()) <= enemy->mAggroRange / 256) {
            fx32 threat = FX_MulInline(amount << FX32_SHIFT, FX32_CONST(0.5));
            enemy->AddThreat(mCaster, threat);
        }
    }
    mSkill->mDuration = level->mDuration << FX32_SHIFT;
}

void SkillExecution::Revive() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    cAction *caster          = static_cast<cAction *>(gCharacterManager->GetCharacter(mCaster));
    cAction *target          = static_cast<cAction *>(gCharacterManager->GetCharacter(mSkill->mTarget));
    PlayMotion(mCaster);
    if (mSkillId == 81 && target->mStats.mSettings.mElement == UnitSettings::ELEMENT_UNDEAD) {
        s32 amount;
        AttachEffect(data->GetHitEffect(), target->GetId());
        if (gGameData->mGimmick == 9 && mSkill->mTarget >= 3) {
            return;
        }
        u32 unit = target->GetAppearance().mUnitId;
        if ((s32) unit >= 0 && (s32) unit <= 18 && Inventory::GetInstance()->GetEquipmentBonus(unit, 133, false) > 0) {
            amount = 0;
        } else {
            amount = level->mPower + (caster->mStats.GetBaseLevel() + caster->mStats.GetInt());
        }
        gCharacterManager->SendEvent(mCaster, mSkill->mTarget, 0, 0, amount, 0, 0, 0, 0, 0, 0);
    } else {
        AttachEffect(data->GetTargetEffect(), target->GetId());
        target->Revive(level->mValue * target->mStats.GetMaxHp() / 100, true);
    }
    mSkill->mDuration = level->mDuration << FX32_SHIFT;
}

void SkillExecution::CureConditions() {
    s16 id                 = mSkillId;
    cSkillData *data       = cSkillDatabase::GetInstance()->GetSkill(id);
    cAction *target        = static_cast<cAction *>(gCharacterManager->GetCharacter(mSkill->mTarget));
    cCondition *conditions = &target->mStats.mConditions;
    PlayMotion(mCaster);
    AttachEffect(data->GetTargetEffect(), target->GetId());
    s32 condition = data->GetCondition();
    if (condition) {
        conditions->RequestRemoval(condition);
    } else {
        conditions->RequestRemoval(cCondition::SILENCE);
        conditions->RequestRemoval(cCondition::BLIND);
        conditions->RequestRemoval(cCondition::CONFUSION);
        conditions->RequestRemoval(cCondition::PETRIFY);
        conditions->RequestRemoval(cCondition::FREEZE);
        conditions->RequestRemoval(cCondition::STUN);
        conditions->RequestRemoval(cCondition::SLEEP);
    }
    mSkill->mDuration = data->GetLevel(mLevel)->mDuration << FX32_SHIFT;
}

void SkillExecution::CastSanctuary() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    PlayMotion(mCaster);
    if (mSkillId == 80) {
        s16 index             = mSkill->mIndex;
        SkillManager *manager = SkillManager::GetInstance();
        manager->StopDuplicates(index, mSkillId, mCaster);
    }
    cVecFx32 pos;
    pos = mSkill->mPositions[0];
    CreateEffect(data->GetInitialEffect(), pos, FX32_ONE, FX32_CONST(0.5));
    fx32 radius = (data->GetRadiusScale() << FX32_SHIFT) / 100;
    fx32 scale  = FX_Div(mSkill->mRadius, FX32_CONST(0.4));
    fx32 size   = FX_MulInline(radius, scale);
    u8 effect   = CreateEffect(data->GetTargetEffect(), pos, scale, FX32_CONST(0.1));
    if (effect != 0xff) {
        mSkill->AddEffect(effect);
        const AttackData *params = SkillManager::GetInstance()->GetAttackData(data->GetAttackIndex(), mCaster);
        u16 time                 = level->mDuration - params->mLifetime;
        cAttack *attack          = CreateAttack(params, pos, 0, mCaster, data->GetAttackDelay() << FX32_SHIFT);
        if (attack) {
            attack->mExtraLifetime = time << FX32_SHIFT;
            attack->SetRadiusScale(size);
        }
    }
    mSkill->mDuration = ((u16) (level->mDuration + data->GetAttackDelay() + data->GetAttackInterval())) << FX32_SHIFT;
}

void SkillExecution::RestoreHp() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    cAction *target          = static_cast<cAction *>(gCharacterManager->GetCharacter(mSkill->mTarget));
    PlayMotion(mCaster);
    AttachEffect(data->GetTargetEffect(), target->GetId());
    s16 amount = level->mValue;
    target->mStats.AddHp(amount);
    target->AddDamageNumber((u16) amount, 2, 0);
    mSkill->mDuration = level->mDuration << FX32_SHIFT;
}

void SkillExecution::RestoreSp() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    cAction *caster          = static_cast<cAction *>(gCharacterManager->GetCharacter(mCaster));
    cAction *target          = static_cast<cAction *>(gCharacterManager->GetCharacter(mSkill->mTarget));
    PlayMotion(mCaster);
    u16 effect = data->GetTargetEffect();
    s16 amount;
    if (mSkillId == 169) {
        amount = caster->mStats.GetInt() * (mLevel + 1) / 2;
        effect += level->mValue;
    } else {
        amount = level->mValue;
    }
    AttachEffect(effect, target->GetId());
    target->mStats.AddSp(amount);
    target->AddDamageNumber((u16) amount, 3, 0);
    mSkill->mDuration = level->mDuration << FX32_SHIFT;
}

void SkillExecution::ApplyCondition() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    cAction *caster          = static_cast<cAction *>(gCharacterManager->GetCharacter(mCaster));
    cAction *target          = static_cast<cAction *>(gCharacterManager->GetCharacter(mSkill->mTarget));
    CharacterStats *stats    = &target->mStats;
    cCondition *conditions   = &stats->mConditions;
    s32 condition            = data->GetCondition();
    switch (condition) {
        case cCondition::AUTO_COUNTER:
            caster->PlayMotion(cCharacter::MOTION_BATTLE_STAND, FX32_ONE);
            caster->SetFlag(cCharacter::FLAG_INPUT_LOCKED);
            break;
        case cCondition::CELESTIAL_HEAT:
            caster->PlayMotion(12, FX32_ONE);
            break;
        case cCondition::CELESTIAL_WRATH:
            caster->PlayMotion(10, FX32_ONE);
            break;
        case cCondition::SOLAR_PROTECTION:
        case cCondition::LUNAR_PROTECTION:
        case cCondition::STELLAR_PROTECTION:
            caster->PlayMotion(11, FX32_ONE);
            break;
        default:
            PlayMotion(mCaster);
            break;
    }
    if (mSkillId == 17 || mSkillId == 13 || mSkillId == 158) {
        conditions->RequestRemoval(cCondition::ONE_HAND_QUICKEN);
        conditions->RequestRemoval(cCondition::TWO_HAND_QUICKEN);
        conditions->RequestRemoval(cCondition::ADRENALINE_RUSH);
        conditions->RequestRemoval(cCondition::FULL_ADRENALINE_RUSH);
        conditions->RequestRemoval(cCondition::SHADOW_QUICKEN);
    }
    if (data->GetInitialEffect()) {
        AttachEffect(data->GetInitialEffect(), target->GetId());
    }
    if (mSkillId == 68 &&
        (stats->mSettings.mElement == UnitSettings::ELEMENT_UNDEAD || stats->mSettings.mRace == UnitSettings::RACE_DEMON)) {
        if (!(stats->mSettings.mEnemyFlags & 0x10)) {
            conditions->Add(cCondition::REVERSED_BLESSING, level->mConditionDuration << FX32_SHIFT, level->mValue,
                            level->mValue2);
        }
    } else {
        conditions->Add(condition, level->mConditionDuration << FX32_SHIFT, level->mValue, level->mValue2);
    }
    if (mSkillId == 5) {
        for (s32 i = 3; i < 13; ++i) {
            cAction *enemy = static_cast<cAction *>(gCharacterManager->GetCharacter(i));
            if (enemy && enemy->GetThreatTarget() != -1 &&
                VEC_Distance(&caster->GetPosition(), &enemy->GetPosition()) <= enemy->mAggroRange / 256) {
                fx32 threat = enemy->mThreat[(u8) mCaster];
                enemy->SetThreat(mCaster, threat * level->mPower / 100);
            }
        }
    }
    mSkill->mDuration = level->mDuration << FX32_SHIFT;
}

void SkillExecution::ApplyAreaCondition() {
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    PlayMotion(mCaster);
    if (mSkillId == 103) {
        s16 index             = mSkill->mIndex;
        SkillManager *manager = SkillManager::GetInstance();
        manager->StopDuplicates(index, mSkillId, mCaster);
    }
    cVecFx32 pos;
    pos = mSkill->mPositions[0];
    if (data->GetInitialEffect()) {
        CreateEffect(data->GetInitialEffect(), pos, FX32_ONE, FX32_CONST(0.5));
    }
    fx32 radius = (data->GetRadiusScale() << FX32_SHIFT) / 100;
    if (data->GetTargetEffect()) {
        fx32 scale = FX32_ONE;
        if (data->GetTargetType() == 15) {
            scale  = FX_Div(mSkill->mRadius, FX32_CONST(0.4));
            radius = FX_MulInline(radius, scale);
        }
        mSkill->AddEffect(CreateEffect(data->GetTargetEffect(), pos, scale, FX32_CONST(0.1)));
    }
    u16 time                 = data->GetLevel(mLevel)->mDuration;
    const AttackData *params = SkillManager::GetInstance()->GetAttackData(data->GetAttackIndex(), mCaster);
    cAttack *attack          = CreateAttack(params, pos, 0, mCaster, data->GetAttackDelay() << FX32_SHIFT);
    if (attack) {
        attack->mExtraLifetime = (u16) (time - params->mLifetime) << FX32_SHIFT;
        attack->SetRadiusScale(radius);
    }
    if (mSkillId == 120) {
        SkillManager::GetInstance()->ShakeCamera(FX32_CONST(50), FX32_CONST(0.2), data->GetAttackDelay() << FX32_SHIFT);
    }
    mSkill->mDuration = ((u16) (time + data->GetAttackDelay() + data->GetAttackInterval())) << FX32_SHIFT;
}

void SkillExecution::EnchantWeapon() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    u8 slot                  = mSkill->mTarget;
    cAction *target          = static_cast<cAction *>(gCharacterManager->GetCharacter(slot));
    PlayMotion(mCaster);
    u8 type = data->GetElement();
    if (mSkillId == 79 && target->mStats.mSettings.mElement == UnitSettings::ELEMENT_UNDEAD) {
        AttachEffect(data->GetHitEffect(), slot);
        if (gGameData->mGimmick == 9 && slot >= 3) {
            return;
        }
        gCharacterManager->SendEvent(mCaster, slot, 0, 0, (s16) level->mPower, 0, 0, 0, 0, 0, 0);
    } else {
        EffectParams params;
        cVecFx32 offset(0, 0, 0);
        params.Init();
        params.mFlags       = 0x1000;
        params.mId          = data->GetTargetEffect();
        params.mDepthOffset = FX32_CONST(0.5);
        if (mSkillId == 136) {
            params.mId = 14;
            switch (mSkill->mCharge) {
                case 0:
                    params.mColor = GX_RGB(31, 31, 8);
                    type          = 2;
                    break;
                case 1:
                    params.mColor = GX_RGB(8, 31, 8);
                    type          = 4;
                    break;
                case 2:
                    params.mColor = GX_RGB(8, 8, 31);
                    type          = 1;
                    break;
                case 3:
                    params.mColor = GX_RGB(31, 8, 8);
                    type          = 3;
                    break;
            }
        }
        u8 index        = EffectManager::GetInstance()->AttachEffect(&params, slot, offset, false);
        cEffect *effect = EffectManager::GetInstance()->GetEffect(index);
        if (effect) {
            effect->mSkillId = mSkillId;
            if (mSkillId == 136) {
                mSkill->mEffectIds[0] = index;
            }
        }
        target->mStats.mConditions.Add(cCondition::WEAPON_ELEMENT, level->mConditionDuration << FX32_SHIFT, type,
                                       level->mConditionRate);
    }
    mSkill->mDuration = level->mDuration << FX32_SHIFT;
}

void SkillExecution::CastBolts() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    PlayMotion(mCaster);
    u8 index;
    EffectParams effect;
    effect.Init();
    effect.mId          = data->GetTargetEffect();
    effect.mDepthOffset = FX32_CONST(0.1);
    cVecFx32 pos, origin, velocity(0, 0, 0);
    const AttackData *params = SkillManager::GetInstance()->GetAttackData(data->GetAttackIndex(), mCaster);
    fx32 delay;
    u16 count;
    if (mSkill->mCharge == 2) {
        count = level->mChargedValue;
    } else {
        count = level->mHitCount;
    }
    EffectManager *effects = EffectManager::GetInstance();
    pos                    = mSkill->mPositions[0];
    origin                 = pos;
    origin.y += FX32_CONST(1.6);
    for (u16 i = 0; i < count; i++) {
        delay             = (i * data->GetAttackInterval() + 1) << FX32_SHIFT;
        index             = effects->CreateEffect(&effect, pos, false);
        cEffect *instance = effects->GetEffect(index);
        if (!instance) {
            break;
        }
        instance->SetDelay(delay);
        instance->mSkillId = mSkillId;
        SkillEffect *entry = mSkill->StartEffect(index, pos, velocity, 0xff);
        if (entry) {
            entry->mLifetime = data->GetAttackDelay() + i * data->GetAttackInterval();
        }
        if (!CreateAttack(params, origin, 0, mCaster, delay)) {
            break;
        }
    }
    mSkill->mDuration = level->mDuration << FX32_SHIFT;
}

void SkillExecution::CreateWall() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    cAction *caster          = static_cast<cAction *>(gCharacterManager->GetCharacter(mCaster));
    if (caster->GetAppearance().mJob != 84 && caster->GetAppearance().mJob != 85) {
        PlayMotion(mCaster);
    }
    if (mSkillId == 23) {
        s16 index             = mSkill->mIndex;
        SkillManager *manager = SkillManager::GetInstance();
        manager->StopDuplicates(index, mSkillId, mCaster);
    }
    EffectParams effect;
    effect.Init();
    effect.mId = data->GetTargetEffect();
    cVecFx32 pos;
    u8 index                 = 0xff;
    const AttackData *params = SkillManager::GetInstance()->GetAttackData(data->GetAttackIndex(), mCaster);
    u16 time                 = level->mDuration - params->mLifetime;
    EffectManager *effects   = EffectManager::GetInstance();
    for (s32 i = 0; i < mSkill->mPointCount; ++i) {
        pos = mSkill->GetPosition(i);
        switch (mSkillId) {
            case 23:
                index = effects->CreateEffect(&effect, pos, false);
                mSkill->AddEffect(index);
                break;
            case 35: {
                cVecFx32 velocity(0, 0, 0);
                index              = effects->CreateEffect(&effect, pos, false);
                SkillEffect *entry = mSkill->StartEffect(index, pos, velocity, 0xff);
                if (entry) {
                    entry->mLifetime = level->mDuration;
                }
                break;
            }
            case 178:
            case 184:
                index = effects->CreateEffect(&effect, pos, false);
                break;
        }
        if (index == 0xff) {
            break;
        }
        cEffect *instance = effects->GetEffect(index);
        if (instance) {
            instance->mSkillId = mSkillId;
        }
        cAttack *attack = CreateAttack(params, pos, 0, mCaster, data->GetAttackDelay() << FX32_SHIFT);
        if (!attack) {
            break;
        }
        attack->mExtraLifetime = time << FX32_SHIFT;
    }
    mSkill->mDuration = ((u16) (level->mDuration + data->GetAttackInterval())) << FX32_SHIFT;
}

void SkillExecution::StrikePositions() {
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    u8 index;
    fx32 startTime;
    if (mSkillId == 197) {
        cAction *caster      = static_cast<cAction *>(gCharacterManager->GetCharacter(mCaster));
        caster->mUnk_3AC     = 0;
        caster->mMotionCount = 1;
    } else {
        PlayMotion(mCaster);
    }
    EffectParams effect;
    effect.Init();
    effect.mId          = data->GetTargetEffect();
    effect.mDepthOffset = FX32_CONST(0.5);
    if (mSkillId == 26 || mSkillId == 27) {
        effect.mDepthOffset = FX32_CONST(0.1);
    }
    cVecFx32 pos;
    fx32 radius              = (data->GetRadiusScale() << FX32_SHIFT) / 100;
    const AttackData *params = SkillManager::GetInstance()->GetAttackData(data->GetAttackIndex(), mCaster);
    EffectManager *effects   = EffectManager::GetInstance();
    for (s32 i = 0; i < mSkill->mPointCount; ++i) {
        pos = mSkill->GetPosition(i);
        if (data->GetInitialEffect()) {
            startTime         = (i * data->GetAttackInterval() + 1) << FX32_SHIFT;
            effect.mId        = data->GetInitialEffect();
            index             = effects->CreateEffect(&effect, pos, false);
            cEffect *instance = effects->GetEffect(index);
            if (!instance) {
                break;
            }
            instance->SetDelay(startTime);
            instance->mSkillId = mSkillId;
            if (mSkillId == 32) {
                cVecFx32 velocity(0, 0, 0);
                SkillEffect *entry = mSkill->StartEffect(index, pos, velocity, 0xff);
                if (entry) {
                    entry->mLifetime = data->GetAttackDelay() + i * data->GetAttackInterval();
                }
            }
        }
        fx32 delay = (data->GetAttackDelay() + i * data->GetAttackInterval()) << FX32_SHIFT;
        if (data->GetTargetEffect()) {
            effect.mId        = data->GetTargetEffect();
            u8 index          = effects->CreateEffect(&effect, pos, false);
            cEffect *instance = effects->GetEffect(index);
            if (!instance) {
                break;
            }
            instance->SetDelay(delay);
            instance->mSkillId = mSkillId;
        }
        if (mSkillId == 26 || mSkillId == 27) {
            pos.y += FX32_ONE;
        }
        cAttack *attack = CreateAttack(params, pos, 0, mCaster, delay);
        if (!attack) {
            break;
        }
        attack->SetRadiusScale(radius);
    }
    if (mSkillId == 32) {
        u8 count = mSkill->mPointCount;
        SkillManager::GetInstance()->ShakeCamera((u16) (count * 60) << FX32_SHIFT, FX32_CONST(0.2),
                                                 data->GetAttackInterval() << FX32_SHIFT);
    }
    mSkill->mDuration = data->GetLevel(mLevel)->mDuration << FX32_SHIFT;
}

void SkillExecution::StrikeLine() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    cAction *caster          = static_cast<cAction *>(gCharacterManager->GetCharacter(mCaster));
    PlayMotion(mCaster);
    u8 interval = data->GetAttackInterval();
    EffectParams effect;
    effect.Init();
    effect.mId = data->GetTargetEffect();
    cVecFx32 pos, delta;
    delta.x = 0;
    delta.y = 0;
    delta.z = 640;
    RotateY(delta, delta.x, delta.y, delta.z, caster->mDirection);
    pos                      = caster->GetPosition();
    const AttackData *params = SkillManager::GetInstance()->GetAttackData(data->GetAttackIndex(), mCaster);
    fx32 delay;
    u16 count;
    if (mSkill->mCharge == 2) {
        count = level->mChargedValue;
    } else {
        count = level->mValue;
    }
    for (u16 i = 0; i < count; ++i) {
        fx32 delay = (data->GetAttackDelay() + i * interval) << FX32_SHIFT;
        pos.Add(delta);
        if (mSkill->SnapToGround(pos)) {
            u8 index          = EffectManager::GetInstance()->CreateEffect(&effect, pos, false);
            cEffect *instance = EffectManager::GetInstance()->GetEffect(index);
            if (!instance) {
                break;
            }
            instance->SetDelay(delay);
            instance->mSkillId = mSkillId;
            cAttack *attack    = CreateAttack(params, pos, 0, mCaster, delay);
            if (!attack) {
                break;
            }
            attack->SetRadiusScale(FX32_ONE);
        }
    }
    if (mSkillId == 36) {
        SkillManager::GetInstance()->ShakeCamera(FX32_CONST(30), FX32_CONST(0.2), 0);
    }
    mSkill->mDuration = level->mDuration << FX32_SHIFT;
}

void SkillExecution::CastHeavensDrive() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    PlayMotion(mCaster);
    cVecFx32 pos = mSkill->mPositions[0];
    fx32 radius  = (data->GetRadiusScale() << FX32_SHIFT) / 100;
    u8 idEffect  = data->GetTargetEffect();
    fx32 scale;
    if (mSkill->mCharge == 2) {
        fx32 factor = (level->mChargedValue << FX32_SHIFT) / 100;
        radius      = FX_MulInline(radius, factor);
        ++idEffect;
        scale = FX_Div(factor, FX32_CONST(1.5));
    } else {
        scale  = (level->mValue << FX32_SHIFT) / 100;
        radius = FX_MulInline(radius, scale);
    }
    u8 index = CreateEffect(idEffect, pos, scale, FX32_CONST(0.5));
    if (index != 0xff) {
        cEffect *instance = EffectManager::GetInstance()->GetEffect(index);
        if (instance) {
            instance->mSkillId = mSkillId;
        }
        const AttackData *params = SkillManager::GetInstance()->GetAttackData(data->GetAttackIndex(), mCaster);
        cAttack *attack          = CreateAttack(params, pos, 0, mCaster, data->GetAttackDelay() << FX32_SHIFT);
        if (attack) {
            attack->SetRadiusScale(radius);
        }
        SkillManager::GetInstance()->ShakeCamera(FX32_CONST(30), FX32_CONST(0.2), 0);
    }
    mSkill->mDuration = level->mDuration << FX32_SHIFT;
}

void SkillExecution::CastAreaMagic() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    PlayMotion(mCaster);
    cVecFx32 pos = mSkill->mPositions[0];
    fx32 offset  = 0;
    if (mSkillId == 186) {
        offset = FX32_CONST(1.2);
    }
    fx32 radius = (data->GetRadiusScale() << FX32_SHIFT) / 100;
    fx32 scale;
    if (data->GetTargetType() != 15) {
        if (mSkill->mCharge == 2) {
            scale = (level->mChargedValue << FX32_SHIFT) / 100;
        } else {
            scale = (level->mValue << FX32_SHIFT) / 100;
        }
        radius = FX_MulInline(radius, scale);
    } else {
        scale  = FX_Div(mSkill->mRadius, FX32_CONST(0.5));
        radius = FX_MulInline(radius, scale);
    }
    if (mSkillId == 186) {
        scale = radius;
    }
    u8 index = CreateEffect(data->GetTargetEffect(), pos, scale, offset);
    if (mSkillId == 179) {
        mSkill->AddEffect(index);
    }
    if (index != 0xff) {
        cEffect *instance = EffectManager::GetInstance()->GetEffect(index);
        if (instance) {
            instance->mSkillId = mSkillId;
        }
        const AttackData *params = SkillManager::GetInstance()->GetAttackData(data->GetAttackIndex(), mCaster);
        cAttack *attack          = CreateAttack(params, pos, 0, mCaster, data->GetAttackDelay() << FX32_SHIFT);
        if (attack) {
            attack->SetRadiusScale(radius);
            attack->mExtraLifetime = data->GetExtraLifetime() << FX32_SHIFT;
        }
    }
    if (mSkillId == 34) {
        SkillManager::GetInstance()->ShakeCamera(FX32_CONST(10), FX32_CONST(0.2), data->GetAttackDelay() << FX32_SHIFT);
    } else if (mSkillId == 41) {
        SkillManager::GetInstance()->ShakeCamera(FX32_CONST(180), FX32_CONST(0.2), 0);
    } else if (mSkillId == 186) {
        SkillManager::GetInstance()->ShakeCamera(FX32_CONST(30), FX32_CONST(0.2), data->GetAttackDelay() << FX32_SHIFT);
    }
    mSkill->mDuration = level->mDuration << FX32_SHIFT;
}

void SkillExecution::ShootMagic() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    cAction *caster          = static_cast<cAction *>(gCharacterManager->GetCharacter(mCaster));
    u32 job                  = caster->GetAppearance().mJob;
    if (job != 84 && job != 85) {
        PlayMotion(mCaster);
    }
    u8 index;
    EffectParams effect;
    cVecFx32 pos;

    effect.Init();
    effect.mId          = data->GetTargetEffect();
    effect.mDepthOffset = FX32_CONST(0.5);
    effect.mRotationY   = caster->mDirection;
    cVecFx32 velocity;
    const AttackData *params = SkillManager::GetInstance()->GetAttackData(data->GetAttackIndex(), mCaster);
    RotateY(velocity, params->mVelocity.x, params->mVelocity.y, params->mVelocity.z, caster->mDirection);
    fx32 time;
    if (mSkill->mCharge == 2) {
        time = (params->mLifetime * level->mChargedValue / 100 - params->mLifetime) << FX32_SHIFT;
    } else {
        time = (params->mLifetime * level->mValue / 100 - params->mLifetime) << FX32_SHIFT;
    }
    for (u8 i = 0; i < level->mHitCount; i++) {
        u16 delay = (data->GetAttackDelay() + i * data->GetAttackInterval());
        if (job != 84 && job != 85) {
            pos = caster->GetPosition();
            pos.y += 640;
            index             = EffectManager::GetInstance()->CreateEffect(&effect, pos, false);
            cEffect *instance = EffectManager::GetInstance()->GetEffect(index);
            if (!instance) {
                break;
            }
            instance->SetDelay(delay << FX32_SHIFT);
            instance->mSkillId = mSkillId;
            cAttack *attack    = CreateAttack(params, pos, caster->mDirection, mCaster, delay << FX32_SHIFT);
            if (!attack) {
                break;
            }
            attack->mExtraLifetime = time;
            SkillEffect *entry     = mSkill->StartEffect(index, pos, velocity, attack->mId);
            if (entry) {
                entry->mDelay = delay;
            }
        } else {
            u16 angle         = 0;
            cCharacter *enemy = gCharacterManager->FindEnemy(80);
            switch (cCharacter::Direction4(enemy->mDirection)) {
                case 0:
                    angle = 0xe38f;
                    break;
                case 1:
                    angle = 0x1c71;
                    break;
                case 2:
                    angle = 0x638e;
                    break;
                case 3:
                    angle = 0x9c72;
                    break;
            }
            cVecFx32 origin(caster->GetPosition() + caster->GetCellOffset(0));
            cAttack *attack = CreateAttack(params, origin, angle, mCaster, delay << FX32_SHIFT);
            if (!attack) {
                break;
            }
            attack->mExtraLifetime = time;
        }
    }
    if (mSkillId == 89) {
        SkillManager::GetInstance()->ShakeCamera(FX32_CONST(30), FX32_CONST(0.2), data->GetAttackDelay() << FX32_SHIFT);
    }
    mSkill->mDuration = level->mDuration << FX32_SHIFT;
}

void SkillExecution::CastFirePillar() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    PlayMotion(mCaster);
    if (mSkillId == 31) {
        s16 index             = mSkill->mIndex;
        SkillManager *manager = SkillManager::GetInstance();
        manager->StopDuplicates(index, mSkillId, mCaster);
    }
    cVecFx32 pos;
    pos      = mSkill->mPositions[0];
    u8 index = CreateEffect(data->GetTargetEffect(), pos, FX32_ONE, FX32_CONST(0.1));
    u16 time = 0;
    if (index != 0xff) {
        mSkill->AddEffect(index);
        const AttackData *params = SkillManager::GetInstance()->GetAttackData(data->GetAttackIndex(), mCaster);
        if (mSkill->mCharge == 2) {
            time = level->mChargedValue;
        } else {
            time = level->mValue;
        }
        cAttack *attack = CreateAttack(params, pos, 0, mCaster, 0);
        if (attack) {
            attack->mExtraLifetime = (u16) (time - params->mLifetime) << FX32_SHIFT;
        }
    }
    mSkill->mDuration = ((u16) (time + level->mDuration)) << FX32_SHIFT;
}

void SkillExecution::CastMagnusExorcismus() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    PlayMotion(mCaster);
    cVecFx32 pos = mSkill->mPositions[0];
    fx32 scale;
    if (mSkill->mCharge == 2) {
        scale = (level->mChargedValue << FX32_SHIFT) / 100;
    } else {
        scale = (level->mValue << FX32_SHIFT) / 100;
    }
    CreateEffect(data->GetTargetEffect(), pos, FX32_ONE, FX32_CONST(0.5));
    cVecFx32 velocity(0, 0, 0);
    u8 first           = CreateEffect(248, pos, scale, FX32_CONST(0.1));
    SkillEffect *entry = mSkill->StartEffect(first, pos, velocity, 0xff);
    if (entry) {
        entry->mLifetime = level->mDuration;
    }
    u8 index          = CreateEffect(249, pos, scale, FX32_CONST(0.1));
    cEffect *instance = EffectManager::GetInstance()->GetEffect(index);
    if (instance) {
        instance->SetDelay(level->mDuration << FX32_SHIFT);
        instance->mSkillId       = mSkillId;
        const AttackData *params = SkillManager::GetInstance()->GetAttackData(data->GetAttackIndex(), mCaster);
        cAttack *attack          = CreateAttack(params, pos, 0, mCaster, data->GetAttackDelay() << FX32_SHIFT);
        if (attack) {
            u16 time = level->mDuration - params->mLifetime;
            attack->SetRadiusScale(scale);
            attack->mExtraLifetime = time << FX32_SHIFT;
        }
    }
    mSkill->mDuration = ((u16) (level->mDuration + data->GetAttackDelay())) << FX32_SHIFT;
}

void SkillExecution::StrikeTarget() {
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    cAction *target  = static_cast<cAction *>(gCharacterManager->GetCharacter(mSkill->mTarget));
    PlayMotion(mCaster);
    if (mSkillId == 176) {
        AttachEffect(data->GetTargetEffect(), target->GetId());
    }
    u8 index          = AttachEffect(data->GetHitEffect(), target->GetId());
    cEffect *instance = EffectManager::GetInstance()->GetEffect(index);
    if (instance) {
        instance->SetDelay(data->GetAttackDelay() << FX32_SHIFT);
        instance->mSkillId    = mSkillId;
        s16 slot              = mSkill->mTarget;
        SkillManager *manager = SkillManager::GetInstance();
        manager->StartHit(mCaster, slot, mSkill, data->GetAttackDelay(), 1);
        mSkill->mPauseTimer = 1;
    }
    mSkill->mDuration = data->GetLevel(mLevel)->mDuration << FX32_SHIFT;
}

void SkillExecution::Attack() {
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    cAction *caster  = static_cast<cAction *>(gCharacterManager->GetCharacter(mCaster));
    caster->mUnk_3AC = 0;
    if (mSkillId == 130) {
        caster->PlayMotion(11, FX32_ONE);
    } else if (mSkillId == 132) {
        caster->PlayMotion(13, FX32_ONE);
    }
    cVecFx32 pos;
    if (data->GetInitialEffect()) {
        pos = caster->GetPosition();
        CreateEffect(data->GetInitialEffect(), pos, FX32_ONE, FX32_CONST(0.5));
    }
    if (data->GetTargetEffect()) {
        pos = gCharacterManager->GetCharacter(mSkill->mTarget)->GetPosition();
        CreateEffect(data->GetTargetEffect(), pos, FX32_ONE, FX32_CONST(0.5));
    }
    if (mSkillId == 94 || mSkillId == 96) {
        PlayMotion(mCaster);
    } else {
        caster->mMotionCount = 1;
    }
    const AttackData *params = SkillManager::GetInstance()->GetAttackData(data->GetAttackIndex(), mCaster);
    u32 cost;
    u16 local;
    u16 angle              = caster->mDirection;
    const cVecFx32 &origin = caster->GetPosition();
    CreateAttack(params, origin, angle, mCaster, data->GetAttackDelay() << FX32_SHIFT);
    if (mSkillId == 111 && caster->GetAppearance().mKind == CharacterAppearance::KIND_PLAYER) {
        if (Multiplayer::IsActive()) {
            local = 0;
            if (Multiplayer::GetInstance()) {
                local = Multiplayer::GetInstance()->GetLocalId();
            }
            // Remote casts still start the timer, but only the local caster spends zeny.
            if (mCaster != local) {
                goto finish;
            }
        }
        cost         = data->GetLevel(mLevel)->mValue;
        s32 discount = caster->mAbilities.GetSkillLevel(124);
        if (discount != 0xff) {
            u16 rate = cSkillDatabase::GetInstance()->GetSkill(124)->GetLevel(discount - 1)->mValue;
            cost     = cost * (100 - rate) / 100;
        }
        Inventory::GetInstance()->SubtractMoney(cost);
    }
finish:
    mSkill->mDuration = data->GetLevel(mLevel)->mDuration << FX32_SHIFT;
}

void SkillExecution::AttackRepeatedly() {
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    cAction *caster  = static_cast<cAction *>(gCharacterManager->GetCharacter(mCaster));
    caster->mUnk_3AC = 0;
    cVecFx32 pos;
    s16 count = mSkill->mTapCount;
    pos       = caster->GetPosition();
    u8 index  = CreateEffect(data->GetInitialEffect(), pos, FX32_ONE, FX32_CONST(0.5));
    if (mSkillId == 150) {
        cEffect *instance = EffectManager::GetInstance()->GetEffect(index);
        if (instance) {
            instance->SetLifetime((data->GetAttackDelay() + count * data->GetAttackInterval()) << FX32_SHIFT);
            instance->mSkillId = mSkillId;
        }
    }
    mSkill->mFastMotion = 1;
    if (count >= 0) {
        caster->mMotionCount = count;
    }
    const AttackData *params = SkillManager::GetInstance()->GetAttackData(data->GetAttackIndex(), mCaster);
    for (s16 i = 0; i < count; i++) {
        fx32 delay = (data->GetAttackDelay() + i * data->GetAttackInterval()) << FX32_SHIFT;
        CreateAttack(params, pos, caster->mDirection, mCaster, delay);
    }
    mSkill->mDuration = (u16) (data->GetAttackDelay() + count * data->GetAttackInterval()) << FX32_SHIFT;
}

void SkillExecution::AttackArea() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    cAction *caster          = static_cast<cAction *>(gCharacterManager->GetCharacter(mCaster));
    if (mSkillId == 18 || mSkillId == 19 || mSkillId == 46) {
        caster->mUnk_3AC     = 0;
        caster->mMotionCount = 1;
    } else if (mSkillId == 131) {
        caster->mUnk_3AC = 0;
        caster->PlayMotion(12, FX32_ONE);
        caster->mMotionCount = 1;
        mSkill->mMotion      = 4;
    } else {
        PlayMotion(mCaster);
    }
    EffectParams effect;
    cVecFx32 pos;
    effect.Init();
    if (data->GetInitialEffect()) {
        effect.mId          = data->GetInitialEffect();
        effect.mDepthOffset = FX32_CONST(0.5);
        if (mSkillId == 46) {
            effect.mRotationY = caster->mDirection;
        }
        pos               = caster->GetPosition();
        u8 index          = EffectManager::GetInstance()->CreateEffect(&effect, pos, false);
        cEffect *instance = EffectManager::GetInstance()->GetEffect(index);
        if (instance) {
            instance->mSkillId = mSkillId;
        }
    }
    fx32 scale;
    if (data->GetTargetType() != 15) {
        if (mSkill->mCharge == 2) {
            scale = (level->mChargedValue << FX32_SHIFT) / 100;
        } else {
            scale = (level->mValue << FX32_SHIFT) / 100;
        }
    } else {
        fx32 unit = FX32_CONST(0.5);
        if (mSkillId == 113) {
            unit = FX32_CONST(0.4);
        }
        scale = FX_Div(mSkill->mRadius, unit);
    }
    fx32 size = scale;
    if (data->GetRadiusScale() != 100) {
        size = FX_MulInline(scale, (data->GetRadiusScale() << FX32_SHIFT) / 100);
    }
    pos = mSkill->mPositions[0];
    if (data->GetTargetEffect()) {
        effect.mId    = data->GetTargetEffect();
        effect.mScale = scale;
        if (mSkillId == 163) {
            effect.mDepthOffset = FX32_CONST(0.1);
        } else {
            effect.mDepthOffset = FX32_CONST(0.5);
        }
        u8 index          = EffectManager::GetInstance()->CreateEffect(&effect, pos, false);
        cEffect *instance = EffectManager::GetInstance()->GetEffect(index);
        if (instance) {
            instance->mSkillId = mSkillId;
        }
    }
    const AttackData *params = SkillManager::GetInstance()->GetAttackData(data->GetAttackIndex(), mCaster);
    cAttack *attack          = CreateAttack(params, pos, 0, mCaster, data->GetAttackDelay() << FX32_SHIFT);
    if (attack) {
        attack->SetRadiusScale(size);
        attack->mExtraLifetime = data->GetExtraLifetime() << FX32_SHIFT;
    }
    if (mSkillId == 127) {
        SkillManager::GetInstance()->ShakeCamera(FX32_CONST(240), FX32_CONST(0.2), data->GetAttackDelay() << FX32_SHIFT);
    }
    mSkill->mDuration = level->mDuration << FX32_SHIFT;
}

void SkillExecution::Shoot() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    cAction *caster          = static_cast<cAction *>(gCharacterManager->GetCharacter(mCaster));
    u16 count                = level->mHitCount;
    if (data->GetTargetType() == 2) {
        count = mSkill->mTapCount;
    }
    caster->mUnk_3AC = 0;
    if ((s16) count >= 0) {
        caster->mMotionCount = count;
    }
    EffectParams effect;
    cVecFx32 pos;
    effect.Init();
    if (data->GetInitialEffect()) {
        effect.mId          = data->GetInitialEffect();
        effect.mDepthOffset = FX32_CONST(0.5);
        pos                 = caster->GetPosition();
        u8 index            = EffectManager::GetInstance()->CreateEffect(&effect, pos, false);
        cEffect *instance   = EffectManager::GetInstance()->GetEffect(index);
        if (instance) {
            instance->mSkillId = mSkillId;
        }
        effect.mDepthOffset = 0;
    }
    effect.mId        = data->GetTargetEffect();
    effect.mRotationY = caster->mDirection;
    cVecFx32 velocity;
    const AttackData *params = SkillManager::GetInstance()->GetAttackData(data->GetAttackIndex(), mCaster);
    RotateY(velocity, params->mVelocity.x, params->mVelocity.y, params->mVelocity.z, caster->mDirection);
    cVecFx32 offset;
    offset.x = 0;
    offset.y = 640;
    offset.z = 256;
    RotateY(offset, offset.x, offset.y, offset.z, caster->mDirection);
    pos.Set(caster->GetPosition() + offset);
    fx32 radius = (data->GetRadiusScale() << FX32_SHIFT) / 100;
    fx32 time   = params->mLifetime << FX32_SHIFT;
    for (u16 i = 0; i < count; ++i) {
        u16 delay         = data->GetAttackDelay() + i * data->GetAttackInterval();
        u8 index          = EffectManager::GetInstance()->CreateEffect(&effect, pos, false);
        cEffect *instance = EffectManager::GetInstance()->GetEffect(index);
        if (instance) {
            instance->SetDelay(delay << FX32_SHIFT);
            instance->mSkillId = mSkillId;
        }
        cAttack *attack = CreateAttack(params, pos, caster->mDirection, mCaster, delay << FX32_SHIFT);
        if (!attack) {
            break;
        }
        attack->SetRadiusScale(radius);
        attack->mExtraLifetime = time;
        SkillEffect *entry     = mSkill->StartEffect(index, pos, velocity, attack->mId);
        if (entry) {
            entry->mDelay = delay;
        }
    }
    mSkill->mDuration = level->mDuration << FX32_SHIFT;
}

void SkillExecution::AttackWithKnockBack() {
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    cAction *caster  = static_cast<cAction *>(gCharacterManager->GetCharacter(mCaster));
    caster->mUnk_3AC = 0;
    cVecFx32 pos;
    pos = caster->GetPosition();
    if (data->GetInitialEffect()) {
        CreateEffect(data->GetInitialEffect(), pos, FX32_ONE, FX32_CONST(0.5));
    }
    mSkill->mDirection       = caster->mDirection;
    caster->mMotionCount     = 1;
    const AttackData *params = SkillManager::GetInstance()->GetAttackData(data->GetAttackIndex(), mCaster);
    u16 angle                = caster->mDirection;
    CreateAttack(params, pos, angle, mCaster, data->GetAttackDelay() << FX32_SHIFT);
    mSkill->mDuration = data->GetLevel(mLevel)->mDuration << FX32_SHIFT;
}

void SkillExecution::ChargeAttack() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    cAction *caster          = static_cast<cAction *>(gCharacterManager->GetCharacter(mCaster));
    caster->mUnk_3AC         = 0;
    if (mSkillId == 129 || mSkillId == 133) {
        caster->PlayMotion(10, FX32_ONE);
        mSkill->mMotion = 4;
    }
    mSkill->mDirection = caster->mDirection;
    if (data->GetInitialEffect()) {
        AttachEffect(data->GetInitialEffect(), mCaster);
    }
    if (data->GetTargetEffect()) {
        mSkill->AddEffect(AttachEffect(data->GetTargetEffect(), mCaster));
    }
    caster->mMotionCount     = 1;
    const AttackData *params = SkillManager::GetInstance()->GetAttackData(data->GetAttackIndex(), mCaster);
    cAttack *attack          = CreateAttack(params, caster->GetPosition(), caster->mDirection, mCaster, 0);
    if (attack) {
        if (mSkillId == 126) {
            attack->SetRadiusScale(1600);
        } else if (mSkillId == 133) {
            attack->SetRadiusScale(caster->vfunc_34());
        } else {
            attack->SetRadiusScale(caster->vfunc_34());
            caster->SetFlag(cCharacter::FLAG_NO_CHARACTER_COLLISION);
        }
        attack->mFollowedCharacter = mCaster;
        cVecFx32 delta(0, 0, 0);
        delta.z = 96;
        fx32 scale;
        if (mSkill->mCharge == 2) {
            scale = (level->mChargedValue << FX32_SHIFT) / 100;
        } else {
            scale = (level->mValue << FX32_SHIFT) / 100;
        }
        delta.z = FX_MulInline(delta.z, scale);
        RotateY(delta, delta.x, delta.y, delta.z, caster->mDirection);
        mSkill->StartMovement(delta, data->GetAttackDelay(), attack->mId);
    }
    mSkill->mDuration = level->mDuration << FX32_SHIFT;
}

void SkillExecution::CastBlitzBeat() {
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    cAction *target  = static_cast<cAction *>(gCharacterManager->GetCharacter(mSkill->mTarget));
    PlayMotion(mCaster);
    const AttackData *params = SkillManager::GetInstance()->GetAttackData(data->GetAttackIndex(), mCaster);
    fx32 time;
    SendFalcon(target->GetPosition(), params->mVelocity.z, &time, true);
    mSkill->mDuration = data->GetLevel(mLevel)->mDuration << FX32_SHIFT;
}

void SkillExecution::CastFalconArrow() {
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    cAction *caster  = static_cast<cAction *>(gCharacterManager->GetCharacter(mCaster));
    cAction *target  = static_cast<cAction *>(gCharacterManager->GetCharacter(mSkill->mTarget));
    const AttackData *params;
    caster->PlayMotion(cCharacter::MOTION_SKILL, FX32_ONE);
    EffectManager *effects = EffectManager::GetInstance();
    u16 idEffect           = data->GetInitialEffect();
    CreateEffect(idEffect, caster->GetPosition(), FX32_ONE, FX32_CONST(0.1));
    EffectParams effect;
    cVecFx32 velocity, pos;
    params = SkillManager::GetInstance()->GetAttackData(data->GetAttackIndex(), mCaster);
    effect.Init();
    effect.mId          = data->GetTargetEffect();
    effect.mDepthOffset = FX32_CONST(0.5);
    effect.mRotationY   = caster->mDirection + 0x8000;
    pos                 = caster->GetPosition();
    velocity.Set(0, 288, 0);
    u8 index          = effects->CreateEffect(&effect, pos, false);
    cEffect *instance = effects->GetEffect(index);
    if (instance) {
        instance->mSkillId = mSkillId;
    }
    mSkill->StartEffect(index, pos, velocity, 0xff);
    pos = target->GetPosition();
    pos.y += FX32_CONST(2);
    cAttack *attack = CreateAttack(params, pos, 0, mCaster, data->GetAttackDelay() << FX32_SHIFT);
    if (attack) {
        velocity.Set(0, -288, 0);
        index    = effects->CreateEffect(&effect, pos, false);
        instance = effects->GetEffect(index);
        instance->SetDelay(data->GetAttackDelay() << FX32_SHIFT);
        SkillEffect *entry = mSkill->StartEffect(index, pos, velocity, attack->mId);
        if (entry) {
            entry->mDelay = data->GetAttackDelay();
        }
    }
    mSkill->mDuration = data->GetLevel(mLevel)->mDuration << FX32_SHIFT;
}

void SkillExecution::SetDamageTrap() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    cAction *caster          = static_cast<cAction *>(gCharacterManager->GetCharacter(mCaster));
    s32 side                 = caster->GetAppearance().mKind == CharacterAppearance::KIND_PLAYER ? 0 : 1;
    PlayMotion(mCaster);
    cSkillObject *skill   = mSkill;
    SkillManager *manager = SkillManager::GetInstance();
    manager->StartTrap(mSkill, skill->mPositions[0], mSkillId, level->mValue, side);
    mSkill->mPauseTimer = 1;
    mSkill->mDuration   = level->mDuration << FX32_SHIFT;
}

void SkillExecution::SetConditionTrap() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    cAction *caster          = static_cast<cAction *>(gCharacterManager->GetCharacter(mCaster));
    s32 side                 = caster->GetAppearance().mKind == CharacterAppearance::KIND_PLAYER ? 0 : 1;
    PlayMotion(mCaster);
    cSkillObject *skill   = mSkill;
    SkillManager *manager = SkillManager::GetInstance();
    manager->StartTrap(mSkill, skill->mPositions[0], mSkillId, level->mValue, side);
    mSkill->mPauseTimer = 1;
    mSkill->mDuration   = level->mDuration << FX32_SHIFT;
}

void SkillExecution::RemoveTrap() {
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    PlayMotion(mCaster);
    cVecFx32 pos    = mSkill->mPositions[0];
    SkillTrap *trap = SkillManager::GetInstance()->FindTrap(pos);
    if (trap) {
        trap->Stop();
    }
    mSkill->mDuration = data->GetLevel(mLevel)->mDuration << FX32_SHIFT;
}

void SkillExecution::SpringTrap() {
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    PlayMotion(mCaster);
    cVecFx32 pos    = mSkill->mPositions[0];
    SkillTrap *trap = SkillManager::GetInstance()->FindTrap(pos);
    if (trap) {
        fx32 time;
        SendFalcon(pos, 240, &time, false);
        u8 index          = CreateEffect(data->GetHitEffect(), pos, FX32_ONE, FX32_CONST(0.5));
        cEffect *instance = EffectManager::GetInstance()->GetEffect(index);
        if (instance) {
            instance->SetDelay(time);
            instance->mSkillId = mSkillId;
        }
        trap->mFuse = time >> FX32_SHIFT;
    }
    mSkill->mDuration = data->GetLevel(mLevel)->mDuration << FX32_SHIFT;
}

void SkillExecution::ShowMonsterProperty() {
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    cAction *target  = static_cast<cAction *>(gCharacterManager->GetCharacter(mSkill->mTarget));
    PlayMotion(mCaster);
    AttachEffect(data->GetTargetEffect(), target->GetId());
    target->mStats.mSettings.mBits.mAnalyzed = 1;
    if (MenuManager::GetInstance()->mMainMenu->mMenuId == 10) {
        static_cast<cMainEffect *>(MenuManager::GetInstance()->mMainMenu)->ShowTargetMessage();
    }
    mSkill->mDuration = data->GetLevel(mLevel)->mDuration << FX32_SHIFT;
}

void SkillExecution::StealItem() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    cAction *target          = static_cast<cAction *>(gCharacterManager->GetCharacter(mSkill->mTarget));
    PlayMotion(mCaster);
    AttachEffect(data->GetInitialEffect(), mCaster);
    u16 chance = level->mValue;
    if (target->mStats.mSettings.mEnemyFlags & 0x10) {
        chance = 0;
    }
    if (target->mBits.mStolen) {
        chance = 0;
    }
    if (Multiplayer::IsActive()) {
        chance = 0;
    }
    if (gGameData->mMapType >= GameData::MAP_TOWER_LOW && gGameData->mMapType <= GameData::MAP_TOWER_LOBBY) {
        chance = 0;
    }
    if ((u16) RandomRangeInclusive(1, 100) <= chance) {
        s32 job = target->GetAppearance().mJob;
        cEnemyData::GetInstance()->StealItem((u8) job);
        target->SetFlag(cCharacter::FLAG_STOLEN);
    } else {
        static_cast<cFieldMenuMap *>(MenuManager::GetInstance()->mSubMenu)->ShowMessage(17, NULL, 0);
    }
    mSkill->mDuration = level->mDuration << FX32_SHIFT;
}

void SkillExecution::Teleport() {
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    gGameData->mFlags->Set(GameData::FLAG_WARP_BY_SKILL);
    MenuManager *menu = MenuManager::GetInstance();
    menu->ClearButtons();
    menu->SetButtonState(0, 1, 0);
    menu->mTransition                                  = 8;
    MenuManager::GetInstance()->mSubMenu->mNextMenuId  = 9;
    MenuManager::GetInstance()->mSubMenu->mState       = 7;
    MenuManager::GetInstance()->mMainMenu->mNextMenuId = 37;
    MenuManager::GetInstance()->mMainMenu->mState      = 7;
    FieldController *field                             = gFieldController;
    if (field->mMode != FieldController::MODE_FIELD) {
        field->DeselectCharacter();
    }
    field->mMode     = FieldController::MODE_MENU;
    gGameData->mMode = 6;
    menu->SetCharacterSlot(0);
    menu->SetMainPage(0);
    menu->SetGuildPage(0xff);
    mSkill->mDuration = data->GetLevel(mLevel)->mDuration << FX32_SHIFT;
}

void SkillExecution::RevealHidden() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    PlayMotion(mCaster);
    if (mSkillId == 21 || mSkillId == 72) {
        s16 index             = mSkill->mIndex;
        SkillManager *manager = SkillManager::GetInstance();
        manager->StopDuplicates(index, mSkillId, mCaster);
    }
    cVecFx32 pos;
    pos         = mSkill->mPositions[0];
    fx32 radius = (data->GetRadiusScale() << FX32_SHIFT) / 100;
    fx32 delay  = data->GetAttackDelay() << FX32_SHIFT;
    if (data->GetTargetEffect()) {
        fx32 scale        = FX_Div(mSkill->mRadius, FX32_CONST(0.5));
        radius            = FX_MulInline(radius, scale);
        scale             = FX_Div(scale, FX32_CONST(1.5));
        u8 index          = CreateEffect(data->GetTargetEffect(), pos, scale, FX32_CONST(0.1));
        cEffect *instance = EffectManager::GetInstance()->GetEffect(index);
        if (instance) {
            instance->mSkillId = mSkillId;
        }
        if (mSkillId != 60) {
            cVecFx32 velocity(0, 0, 0);
            SkillEffect *entry = mSkill->StartEffect(index, pos, velocity, 0xff);
            if (entry) {
                entry->mLifetime = level->mDuration;
            }
        } else {
            SendFalcon(pos, 240, &delay, false);
            if (instance) {
                instance->SetDelay(delay);
            }
        }
    }
    const AttackData *params = SkillManager::GetInstance()->GetAttackData(data->GetAttackIndex(), mCaster);
    u16 time                 = level->mDuration - params->mLifetime;
    cAttack *attack          = CreateAttack(params, pos, 0, mCaster, delay);
    if (attack) {
        attack->mExtraLifetime = time << FX32_SHIFT;
        attack->SetRadiusScale(radius);
    }
    mSkill->mDuration = ((u16) (level->mDuration + data->GetAttackDelay() + data->GetAttackInterval())) << FX32_SHIFT;
}

void SkillExecution::CreateProtection() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    PlayMotion(mCaster);
    SkillManager::GetInstance()->StopAttack((u8) mCaster);
    cVecFx32 pos;
    pos = mSkill->mPositions[0];
    CreateEffect(data->GetInitialEffect(), pos, FX32_ONE, FX32_CONST(0.5));
    mSkill->AddEffect(CreateEffect(data->GetTargetEffect(), pos, FX32_ONE, FX32_CONST(0.1)));
    const AttackData *params = SkillManager::GetInstance()->GetAttackData(data->GetAttackIndex(), mCaster);
    u16 time                 = level->mDuration - params->mLifetime;
    fx32 radius              = (data->GetRadiusScale() << FX32_SHIFT) / 100;
    cAttack *attack          = CreateAttack(params, pos, 0, mCaster, data->GetAttackDelay() << FX32_SHIFT);
    if (attack) {
        attack->SetRadiusScale(radius);
        attack->mExtraLifetime = time << FX32_SHIFT;
        u8 attackId            = attack->mId;
        s16 index              = mSkill->mIndex;
        SkillManager *manager  = SkillManager::GetInstance();
        manager->SetAttack((u8) mCaster, index, attackId);
    }
    mSkill->mDuration = ((u16) (level->mDuration + data->GetAttackInterval())) << FX32_SHIFT;
}

void SkillExecution::RaiseElementRate() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    PlayMotion(mCaster);
    AttachEffect(data->GetInitialEffect(), mCaster);
    SkillManager::GetInstance()->SetElementBonus(data->GetElement(), level->mValue, level->mValue2);
    mSkill->mDuration = level->mDuration << FX32_SHIFT;
}

u8 SkillExecution::CreateEffect(u16 id, const cVecFx32 &position, fx32 scale, fx32 depthOffset) {
    EffectParams effect;
    effect.Init();
    effect.mId          = id;
    effect.mScale       = scale;
    effect.mDepthOffset = depthOffset;
    u8 index            = EffectManager::GetInstance()->CreateEffect(&effect, position, false);
    cEffect *instance   = EffectManager::GetInstance()->GetEffect(index);
    if (instance) {
        instance->mCaster  = mCaster;
        instance->mSkillId = mSkillId;
    }
    return index;
}

u8 SkillExecution::AttachEffect(u16 id, u8 target) {
    EffectParams effect;
    cVecFx32 offset(0, 0, 0);
    effect.Init();
    effect.mId          = id;
    effect.mDepthOffset = FX32_CONST(0.5);
    effect.mFlags       = 0x1000;
    u8 index            = EffectManager::GetInstance()->AttachEffect(&effect, target, offset, false);
    cEffect *instance   = EffectManager::GetInstance()->GetEffect(index);
    if (instance) {
        instance->mCaster  = mCaster;
        instance->mSkillId = mSkillId;
    }
    return index;
}

cAttack *SkillExecution::CreateAttack(const AttackData *params, const cVecFx32 &position, u16 direction, u8 source,
                                      fx32 delay) {
    cAttack *attack = AttackManager::GetInstance()->CreateAttack(params, position, direction, false, 0);
    if (!attack) {
        return NULL;
    }
    attack->mSource     = source;
    attack->mSkillIndex = mSkill->mIndex;
    attack->mSkillId    = mSkillId;
    attack->mDelay      = delay;
    return attack;
}

bool SkillExecution::SendFalcon(const cVecFx32 &position, fx32 speed, fx32 *time, bool attack) {
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    EffectParams effect;
    effect.Init();
    effect.mId          = 87;
    effect.mDepthOffset = FX32_CONST(0.5);
    cVecFx32 velocity;
    cVecFx32 dest = position;
    cVecFx32 origin;
    velocity.x = 0;
    velocity.y = 0;
    velocity.z = speed;
    s32 x, y;
    NNS_G3dWorldPosToScrPos(&dest, &x, &y);
    u16 direction;
    fx32 distance;
    if (x < 128) {
        gFieldController->ScreenToWorld(255, (u16) y, &origin, 0);
        effect.mRotationY = 0x4000;
        direction         = 0xc000;
        distance          = origin.x - dest.x;
    } else {
        gFieldController->ScreenToWorld(0, (u16) y, &origin, 0);
        effect.mRotationY = 0xc000;
        direction         = 0x4000;
        distance          = dest.x - origin.x;
    }
    RotateY(velocity, velocity.x, velocity.y, velocity.z, direction);
    origin.y += FX32_CONST(0.1);
    u8 index          = EffectManager::GetInstance()->CreateEffect(&effect, origin, false);
    cEffect *instance = EffectManager::GetInstance()->GetEffect(index);
    if (!instance) {
        return false;
    }
    instance->SetDelay(data->GetAttackDelay() << FX32_SHIFT);
    instance->mSkillId = mSkillId;
    u8 attackId        = 0xff;
    if (attack) {
        const AttackData *params = SkillManager::GetInstance()->GetAttackData(data->GetAttackIndex(), mCaster);
        cAttack *hit             = CreateAttack(params, origin, direction, mCaster, data->GetAttackDelay() << FX32_SHIFT);
        if (!hit) {
            return false;
        }
        attackId = hit->mId;
    }
    SkillEffect *entry = mSkill->StartEffect(index, origin, velocity, attackId);
    if (entry) {
        entry->mDelay = data->GetAttackDelay();
    }
    *time = FX_Div(distance, speed);
    *time &= ~(FX32_ONE - 1);
    return true;
}

void SkillExecution::PlayMotion(u8 slot) {
    cCharacter *character = gCharacterManager->GetCharacter(slot);
    if (character->GetAppearance().mJob == 79) {
        if (mSkillId == 33 || mSkillId == 34 || mSkillId == 32 || mSkillId == 40) {
            character->PlayMotion(16, FX32_ONE);
        } else {
            character->PlayMotion(15, FX32_ONE);
        }
    } else {
        character->PlayMotion(cCharacter::MOTION_SKILL, FX32_ONE);
    }
}
