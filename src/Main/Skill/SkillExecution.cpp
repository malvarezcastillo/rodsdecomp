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
    cAction *caster         = static_cast<cAction *>(data_020ddb08->GetCharacter(mCaster));
    caster->mSkillId        = 255;
    caster->mEventMoveState = 0;
    if (mSkill->mTarget != -1 && mSkill->func_02098720()) {
        cAction *target = static_cast<cAction *>(data_020ddb08->GetCharacter(mSkill->mTarget));
        u32 unit        = target->GetAppearance().mUnk_00;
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
            position = data_020ddb08->GetCharacter(slot)->GetPosition();
        }
        caster->SetDirection(FX_Atan2Idx(position.x - origin.x, position.z - origin.z));
    }
    switch (mType) {
        case 0:
            Heal();
            break;
        case 1:
            func_0209dde0();
            break;
        case 2:
            func_0209df4c();
            break;
        case 3:
            func_0209e018();
            break;
        case 4:
            RestoreHp();
            break;
        case 5:
            RestoreSp();
            break;
        case 6:
            func_0209e314();
            break;
        case 7:
            func_0209e574();
            break;
        case 8:
            func_0209e748();
            break;
        case 9:
            func_0209e908();
            break;
        case 10:
            func_0209ea9c();
            break;
        case 11:
            func_0209ecd4();
            break;
        case 12:
            func_0209ef80();
            break;
        case 13:
            func_0209f138();
            break;
        case 14:
            func_0209f2c0();
            break;
        case 15:
            func_0209f4d8();
            break;
        case 16:
            func_0209f7bc();
            break;
        case 17:
            func_0209f8d4();
            break;
        case 18:
            func_0209fa54();
            break;
        case 19:
            func_0209fb50();
            break;
        case 20:
            func_0209fda8();
            break;
        case 21:
            func_0209ff34();
            break;
        case 22:
            func_020a01e0();
            break;
        case 23:
            func_020a046c();
            break;
        case 24:
            func_020a0568();
            break;
        case 25:
            func_020a076c();
            break;
        case 26:
            func_020a0808();
            break;
        case 27:
            func_020a0a08();
            break;
        case 28:
            func_020a0aa8();
            break;
        case 29:
            func_020a0b48();
            break;
        case 30:
            func_020a0bb8();
            break;
        case 31:
            func_020a0c78();
            break;
        case 32:
            StealItem();
            break;
        case 33:
            func_020a0e4c();
            break;
        case 34:
            func_020a0f28();
            break;
        case 35:
            func_020a1118();
            break;
        case 36:
            func_020a1274();
            break;
    }
    cSkillData::Level *level;
    u16 delay;
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    level            = data->GetLevel(mLevel);
    delay            = level->mDelay;
    if (cTaskManager::GetInstance()->mUnk_FA) {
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
    if (!script->IsRunning() && !FadeManager::GetInstance()->mFading && data->vfunc_14() != 9) {
        if (caster->GetAppearance().mUnk_20 == 1 && data->GetSoundId() == 0xffff) {
            cEnemyData::GetInstance()->PlaySound(0, (u8) caster->GetAppearance().mJob);
        } else if (data->GetSoundId()) {
            SoundManager *sound = data_020ddbd8;
            u16 id              = data->GetSoundId();
            sound->PlaySound(id, -1);
        }
    }
    if (mSkill->mCharge == 2) {
        mSkill->mUnk_25E       = level->mUnk_02;
        mSkill->mConditionRate = level->mUnk_08;
    } else {
        mSkill->mUnk_25E       = level->mUnk_04;
        mSkill->mConditionRate = level->mUnk_12;
    }
    u32 unit               = caster->GetAppearance().mUnk_00;
    cChrAbility *abilities = &caster->mAbilities;
    u8 tier                = mSkill->mTier;
    SkillManager *manager  = SkillManager::GetInstance();
    s32 cost               = manager->GetSpCost(mSkillId, mLevel, tier);
    // The explicit unit cast keeps the load before the call to GetInstance.
    if ((s32) unit >= 0 && (s32) unit <= 18 && Inventory::GetInstance()->GetEquipmentBonus((u32) unit, 120, false) > 0) {
        cost *= 2;
    }
    if (caster->GetAppearance().mUnk_20 != 1) {
        caster->mStats.AddSp(-cost);
    }
    abilities->IncrementUses(mSkillId);
}

void SkillExecution::Heal() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    s32 amount;
    // Keeping the manager for the threat loop preserves the original stack layout.
    cCharacterManager *characters = data_020ddb08;
    cCharacter *caster            = data_020ddb08->GetCharacter(mCaster);
    cCharacter *target            = data_020ddb08->GetCharacter(mSkill->mTarget);
    PlayMotion(mCaster);
    amount = (caster->mStats.GetBaseLevel() + caster->mStats.GetInt()) / 8 * ((mLevel + 1) * 8 + 4);
    if (mSkillId == 168) {
        amount = amount * 70 / 100;
    }
    if (mSkillId == 69 && target->mStats.mSettings.mElement == UnitSettings::ELEMENT_UNDEAD) {
        AttachEffect(data->GetHitEffect(), target->GetId());
        if (data_020ddb30->mGimmick == 9 && mSkill->mTarget >= 3) {
            return;
        }
        u32 unit = target->GetAppearance().mUnk_00;
        if ((s32) unit >= 0 && (s32) unit <= 18 && Inventory::GetInstance()->GetEquipmentBonus(unit, 133, false) > 0) {
            amount = 0;
        }
        characters->func_0205347c(mCaster, mSkill->mTarget, 0, 0, amount / 2, 0, 0, 0, 0, 0, 0);
    } else {
        u16 effect = data->GetTargetEffect() + level->mUnk_06;
        AttachEffect(effect, target->GetId());
        target->mStats.AddHp(amount);
        target->func_0204f040((u16) amount, 2, 0);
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

void SkillExecution::func_0209dde0() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    cAction *caster          = static_cast<cAction *>(data_020ddb08->GetCharacter(mCaster));
    cAction *target          = static_cast<cAction *>(data_020ddb08->GetCharacter(mSkill->mTarget));
    PlayMotion(mCaster);
    if (mSkillId == 81 && target->mStats.mSettings.mElement == UnitSettings::ELEMENT_UNDEAD) {
        s32 amount;
        AttachEffect(data->GetHitEffect(), target->GetId());
        if (data_020ddb30->mGimmick == 9 && mSkill->mTarget >= 3) {
            return;
        }
        u32 unit = target->GetAppearance().mUnk_00;
        if ((s32) unit >= 0 && (s32) unit <= 18 && Inventory::GetInstance()->GetEquipmentBonus(unit, 133, false) > 0) {
            amount = 0;
        } else {
            amount = level->mUnk_04 + (caster->mStats.GetBaseLevel() + caster->mStats.GetInt());
        }
        data_020ddb08->func_0205347c(mCaster, mSkill->mTarget, 0, 0, amount, 0, 0, 0, 0, 0, 0);
    } else {
        AttachEffect(data->GetTargetEffect(), target->GetId());
        target->func_0204ccd0(level->mUnk_06 * target->mStats.GetMaxHp() / 100, true);
    }
    mSkill->mDuration = level->mDuration << FX32_SHIFT;
}

void SkillExecution::func_0209df4c() {
    s16 id                 = mSkillId;
    cSkillData *data       = cSkillDatabase::GetInstance()->GetSkill(id);
    cAction *target        = static_cast<cAction *>(data_020ddb08->GetCharacter(mSkill->mTarget));
    cCondition *conditions = &target->mStats.mConditions;
    PlayMotion(mCaster);
    AttachEffect(data->GetTargetEffect(), target->GetId());
    s32 condition = data->GetCondition();
    if (condition) {
        conditions->RequestRemoval(condition);
    } else {
        conditions->RequestRemoval(2);
        conditions->RequestRemoval(3);
        conditions->RequestRemoval(5);
        conditions->RequestRemoval(7);
        conditions->RequestRemoval(8);
        conditions->RequestRemoval(9);
        conditions->RequestRemoval(10);
    }
    mSkill->mDuration = data->GetLevel(mLevel)->mDuration << FX32_SHIFT;
}

void SkillExecution::func_0209e018() {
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
    fx32 radius = (data->vfunc_30() << FX32_SHIFT) / 100;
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
    cAction *target          = static_cast<cAction *>(data_020ddb08->GetCharacter(mSkill->mTarget));
    PlayMotion(mCaster);
    AttachEffect(data->GetTargetEffect(), target->GetId());
    s16 amount = level->mUnk_06;
    target->mStats.AddHp(amount);
    target->func_0204f040((u16) amount, 2, 0);
    mSkill->mDuration = level->mDuration << FX32_SHIFT;
}

void SkillExecution::RestoreSp() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    cAction *caster          = static_cast<cAction *>(data_020ddb08->GetCharacter(mCaster));
    cAction *target          = static_cast<cAction *>(data_020ddb08->GetCharacter(mSkill->mTarget));
    PlayMotion(mCaster);
    u16 effect = data->GetTargetEffect();
    s16 amount;
    if (mSkillId == 169) {
        amount = caster->mStats.GetInt() * (mLevel + 1) / 2;
        effect += level->mUnk_06;
    } else {
        amount = level->mUnk_06;
    }
    AttachEffect(effect, target->GetId());
    target->mStats.AddSp(amount);
    target->func_0204f040((u16) amount, 3, 0);
    mSkill->mDuration = level->mDuration << FX32_SHIFT;
}

void SkillExecution::func_0209e314() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    cAction *caster          = static_cast<cAction *>(data_020ddb08->GetCharacter(mCaster));
    cAction *target          = static_cast<cAction *>(data_020ddb08->GetCharacter(mSkill->mTarget));
    CharacterStats *stats    = &target->mStats;
    cCondition *conditions   = &stats->mConditions;
    s32 condition            = data->GetCondition();
    switch (condition) {
        case 48:
            caster->func_0204be30(2, FX32_ONE);
            caster->SetFlag(0x2000);
            break;
        case 36:
            caster->func_0204be30(12, FX32_ONE);
            break;
        case 37:
            caster->func_0204be30(10, FX32_ONE);
            break;
        case 38:
        case 39:
        case 40:
            caster->func_0204be30(11, FX32_ONE);
            break;
        default:
            PlayMotion(mCaster);
            break;
    }
    if (mSkillId == 17 || mSkillId == 13 || mSkillId == 158) {
        conditions->RequestRemoval(14);
        conditions->RequestRemoval(15);
        conditions->RequestRemoval(27);
        conditions->RequestRemoval(28);
        conditions->RequestRemoval(42);
    }
    if (data->GetInitialEffect()) {
        AttachEffect(data->GetInitialEffect(), target->GetId());
    }
    if (mSkillId == 68 && (stats->mSettings.mElement == UnitSettings::ELEMENT_UNDEAD || stats->mSettings.mUnk_04 == 0)) {
        if (!(stats->mSettings.mUnk_28 & 0x10)) {
            conditions->Add(22, level->mConditionDuration << FX32_SHIFT, level->mUnk_06, level->mUnk_08);
        }
    } else {
        conditions->Add(condition, level->mConditionDuration << FX32_SHIFT, level->mUnk_06, level->mUnk_08);
    }
    if (mSkillId == 5) {
        for (s32 i = 3; i < 13; ++i) {
            cAction *enemy = static_cast<cAction *>(data_020ddb08->GetCharacter(i));
            if (enemy && enemy->GetThreatTarget() != -1 &&
                VEC_Distance(&caster->GetPosition(), &enemy->GetPosition()) <= enemy->mAggroRange / 256) {
                fx32 threat = enemy->mThreat[(u8) mCaster];
                enemy->SetThreat(mCaster, threat * level->mUnk_04 / 100);
            }
        }
    }
    mSkill->mDuration = level->mDuration << FX32_SHIFT;
}

void SkillExecution::func_0209e574() {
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
    fx32 radius = (data->vfunc_30() << FX32_SHIFT) / 100;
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

void SkillExecution::func_0209e748() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    u8 slot                  = mSkill->mTarget;
    cAction *target          = static_cast<cAction *>(data_020ddb08->GetCharacter(slot));
    PlayMotion(mCaster);
    u8 type = data->vfunc_18();
    if (mSkillId == 79 && target->mStats.mSettings.mElement == UnitSettings::ELEMENT_UNDEAD) {
        AttachEffect(data->GetHitEffect(), slot);
        if (data_020ddb30->mGimmick == 9 && slot >= 3) {
            return;
        }
        data_020ddb08->func_0205347c(mCaster, slot, 0, 0, (s16) level->mUnk_04, 0, 0, 0, 0, 0, 0);
    } else {
        EffectParams params;
        cVecFx32 offset(0, 0, 0);
        params.Init();
        params.mFlags  = 0x1000;
        params.mId     = data->GetTargetEffect();
        params.mUnk_10 = FX32_CONST(0.5);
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
        target->mStats.mConditions.Add(45, level->mConditionDuration << FX32_SHIFT, type, level->mUnk_12);
    }
    mSkill->mDuration = level->mDuration << FX32_SHIFT;
}

void SkillExecution::func_0209e908() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    PlayMotion(mCaster);
    u8 index;
    EffectParams effect;
    effect.Init();
    effect.mId     = data->GetTargetEffect();
    effect.mUnk_10 = FX32_CONST(0.1);
    cVecFx32 pos, origin, velocity(0, 0, 0);
    const AttackData *params = SkillManager::GetInstance()->GetAttackData(data->GetAttackIndex(), mCaster);
    fx32 delay;
    u16 count;
    if (mSkill->mCharge == 2) {
        count = level->mUnk_00;
    } else {
        count = level->mUnk_16;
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
        instance->vfunc_54(delay);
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

void SkillExecution::func_0209ea9c() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    cAction *caster          = static_cast<cAction *>(data_020ddb08->GetCharacter(mCaster));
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

void SkillExecution::func_0209ecd4() {
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    u8 index;
    fx32 startTime;
    if (mSkillId == 197) {
        cAction *caster      = static_cast<cAction *>(data_020ddb08->GetCharacter(mCaster));
        caster->mUnk_3AC     = 0;
        caster->mMotionCount = 1;
    } else {
        PlayMotion(mCaster);
    }
    EffectParams effect;
    effect.Init();
    effect.mId     = data->GetTargetEffect();
    effect.mUnk_10 = FX32_CONST(0.5);
    if (mSkillId == 26 || mSkillId == 27) {
        effect.mUnk_10 = FX32_CONST(0.1);
    }
    cVecFx32 pos;
    fx32 radius              = (data->vfunc_30() << FX32_SHIFT) / 100;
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
            instance->vfunc_54(startTime);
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
            instance->vfunc_54(delay);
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

void SkillExecution::func_0209ef80() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    cAction *caster          = static_cast<cAction *>(data_020ddb08->GetCharacter(mCaster));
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
        count = level->mUnk_00;
    } else {
        count = level->mUnk_06;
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
            instance->vfunc_54(delay);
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

void SkillExecution::func_0209f138() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    PlayMotion(mCaster);
    cVecFx32 pos = mSkill->mPositions[0];
    fx32 radius  = (data->vfunc_30() << FX32_SHIFT) / 100;
    u8 idEffect  = data->GetTargetEffect();
    fx32 scale;
    if (mSkill->mCharge == 2) {
        fx32 factor = (level->mUnk_00 << FX32_SHIFT) / 100;
        radius      = FX_MulInline(radius, factor);
        ++idEffect;
        scale = FX_Div(factor, FX32_CONST(1.5));
    } else {
        scale  = (level->mUnk_06 << FX32_SHIFT) / 100;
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

void SkillExecution::func_0209f2c0() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    PlayMotion(mCaster);
    cVecFx32 pos = mSkill->mPositions[0];
    fx32 offset  = 0;
    if (mSkillId == 186) {
        offset = FX32_CONST(1.2);
    }
    fx32 radius = (data->vfunc_30() << FX32_SHIFT) / 100;
    fx32 scale;
    if (data->GetTargetType() != 15) {
        if (mSkill->mCharge == 2) {
            scale = (level->mUnk_00 << FX32_SHIFT) / 100;
        } else {
            scale = (level->mUnk_06 << FX32_SHIFT) / 100;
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
            attack->mExtraLifetime = data->vfunc_38() << FX32_SHIFT;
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

void SkillExecution::func_0209f4d8() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    cAction *caster          = static_cast<cAction *>(data_020ddb08->GetCharacter(mCaster));
    u32 job                  = caster->GetAppearance().mJob;
    if (job != 84 && job != 85) {
        PlayMotion(mCaster);
    }
    u8 index;
    EffectParams effect;
    cVecFx32 pos;

    effect.Init();
    effect.mId        = data->GetTargetEffect();
    effect.mUnk_10    = FX32_CONST(0.5);
    effect.mRotationY = caster->mDirection;
    cVecFx32 velocity;
    const AttackData *params = SkillManager::GetInstance()->GetAttackData(data->GetAttackIndex(), mCaster);
    RotateY(velocity, params->mVelocity.x, params->mVelocity.y, params->mVelocity.z, caster->mDirection);
    fx32 time;
    if (mSkill->mCharge == 2) {
        time = (params->mLifetime * level->mUnk_00 / 100 - params->mLifetime) << FX32_SHIFT;
    } else {
        time = (params->mLifetime * level->mUnk_06 / 100 - params->mLifetime) << FX32_SHIFT;
    }
    for (u8 i = 0; i < level->mUnk_16; i++) {
        u16 delay = (data->GetAttackDelay() + i * data->GetAttackInterval());
        if (job != 84 && job != 85) {
            pos = caster->GetPosition();
            pos.y += 640;
            index             = EffectManager::GetInstance()->CreateEffect(&effect, pos, false);
            cEffect *instance = EffectManager::GetInstance()->GetEffect(index);
            if (!instance) {
                break;
            }
            instance->vfunc_54(delay << FX32_SHIFT);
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
            cCharacter *enemy = data_020ddb08->FindEnemy(80);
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

void SkillExecution::func_0209f7bc() {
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
            time = level->mUnk_00;
        } else {
            time = level->mUnk_06;
        }
        cAttack *attack = CreateAttack(params, pos, 0, mCaster, 0);
        if (attack) {
            attack->mExtraLifetime = (u16) (time - params->mLifetime) << FX32_SHIFT;
        }
    }
    mSkill->mDuration = ((u16) (time + level->mDuration)) << FX32_SHIFT;
}

void SkillExecution::func_0209f8d4() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    PlayMotion(mCaster);
    cVecFx32 pos = mSkill->mPositions[0];
    fx32 scale;
    if (mSkill->mCharge == 2) {
        scale = (level->mUnk_00 << FX32_SHIFT) / 100;
    } else {
        scale = (level->mUnk_06 << FX32_SHIFT) / 100;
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
        instance->vfunc_54(level->mDuration << FX32_SHIFT);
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

void SkillExecution::func_0209fa54() {
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    cAction *target  = static_cast<cAction *>(data_020ddb08->GetCharacter(mSkill->mTarget));
    PlayMotion(mCaster);
    if (mSkillId == 176) {
        AttachEffect(data->GetTargetEffect(), target->GetId());
    }
    u8 index          = AttachEffect(data->GetHitEffect(), target->GetId());
    cEffect *instance = EffectManager::GetInstance()->GetEffect(index);
    if (instance) {
        instance->vfunc_54(data->GetAttackDelay() << FX32_SHIFT);
        instance->mSkillId    = mSkillId;
        s16 slot              = mSkill->mTarget;
        SkillManager *manager = SkillManager::GetInstance();
        manager->StartHit(mCaster, slot, mSkill, data->GetAttackDelay(), 1);
        mSkill->mPauseTimer = 1;
    }
    mSkill->mDuration = data->GetLevel(mLevel)->mDuration << FX32_SHIFT;
}

void SkillExecution::func_0209fb50() {
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    cAction *caster  = static_cast<cAction *>(data_020ddb08->GetCharacter(mCaster));
    caster->mUnk_3AC = 0;
    if (mSkillId == 130) {
        caster->func_0204be30(11, FX32_ONE);
    } else if (mSkillId == 132) {
        caster->func_0204be30(13, FX32_ONE);
    }
    cVecFx32 pos;
    if (data->GetInitialEffect()) {
        pos = caster->GetPosition();
        CreateEffect(data->GetInitialEffect(), pos, FX32_ONE, FX32_CONST(0.5));
    }
    if (data->GetTargetEffect()) {
        pos = data_020ddb08->GetCharacter(mSkill->mTarget)->GetPosition();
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
    if (mSkillId == 111 && caster->GetAppearance().mUnk_20 == 0) {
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
        cost         = data->GetLevel(mLevel)->mUnk_06;
        s32 discount = caster->mAbilities.GetSkillLevel(124);
        if (discount != 0xff) {
            u16 rate = cSkillDatabase::GetInstance()->GetSkill(124)->GetLevel(discount - 1)->mUnk_06;
            cost     = cost * (100 - rate) / 100;
        }
        Inventory::GetInstance()->SubtractMoney(cost);
    }
finish:
    mSkill->mDuration = data->GetLevel(mLevel)->mDuration << FX32_SHIFT;
}

void SkillExecution::func_0209fda8() {
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    cAction *caster  = static_cast<cAction *>(data_020ddb08->GetCharacter(mCaster));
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
    mSkill->mUnk_269 = 1;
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

void SkillExecution::func_0209ff34() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    cAction *caster          = static_cast<cAction *>(data_020ddb08->GetCharacter(mCaster));
    if (mSkillId == 18 || mSkillId == 19 || mSkillId == 46) {
        caster->mUnk_3AC     = 0;
        caster->mMotionCount = 1;
    } else if (mSkillId == 131) {
        caster->mUnk_3AC = 0;
        caster->func_0204be30(12, FX32_ONE);
        caster->mMotionCount = 1;
        mSkill->mUnk_264     = 4;
    } else {
        PlayMotion(mCaster);
    }
    EffectParams effect;
    cVecFx32 pos;
    effect.Init();
    if (data->GetInitialEffect()) {
        effect.mId     = data->GetInitialEffect();
        effect.mUnk_10 = FX32_CONST(0.5);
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
            scale = (level->mUnk_00 << FX32_SHIFT) / 100;
        } else {
            scale = (level->mUnk_06 << FX32_SHIFT) / 100;
        }
    } else {
        fx32 unit = FX32_CONST(0.5);
        if (mSkillId == 113) {
            unit = FX32_CONST(0.4);
        }
        scale = FX_Div(mSkill->mRadius, unit);
    }
    fx32 size = scale;
    if (data->vfunc_30() != 100) {
        size = FX_MulInline(scale, (data->vfunc_30() << FX32_SHIFT) / 100);
    }
    pos = mSkill->mPositions[0];
    if (data->GetTargetEffect()) {
        effect.mId     = data->GetTargetEffect();
        effect.mUnk_0C = scale;
        if (mSkillId == 163) {
            effect.mUnk_10 = FX32_CONST(0.1);
        } else {
            effect.mUnk_10 = FX32_CONST(0.5);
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
        attack->mExtraLifetime = data->vfunc_38() << FX32_SHIFT;
    }
    if (mSkillId == 127) {
        SkillManager::GetInstance()->ShakeCamera(FX32_CONST(240), FX32_CONST(0.2), data->GetAttackDelay() << FX32_SHIFT);
    }
    mSkill->mDuration = level->mDuration << FX32_SHIFT;
}

void SkillExecution::func_020a01e0() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    cAction *caster          = static_cast<cAction *>(data_020ddb08->GetCharacter(mCaster));
    u16 count                = level->mUnk_16;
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
        effect.mId        = data->GetInitialEffect();
        effect.mUnk_10    = FX32_CONST(0.5);
        pos               = caster->GetPosition();
        u8 index          = EffectManager::GetInstance()->CreateEffect(&effect, pos, false);
        cEffect *instance = EffectManager::GetInstance()->GetEffect(index);
        if (instance) {
            instance->mSkillId = mSkillId;
        }
        effect.mUnk_10 = 0;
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
    fx32 radius = (data->vfunc_30() << FX32_SHIFT) / 100;
    fx32 time   = params->mLifetime << FX32_SHIFT;
    for (u16 i = 0; i < count; ++i) {
        u16 delay         = data->GetAttackDelay() + i * data->GetAttackInterval();
        u8 index          = EffectManager::GetInstance()->CreateEffect(&effect, pos, false);
        cEffect *instance = EffectManager::GetInstance()->GetEffect(index);
        if (instance) {
            instance->vfunc_54(delay << FX32_SHIFT);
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

void SkillExecution::func_020a046c() {
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    cAction *caster  = static_cast<cAction *>(data_020ddb08->GetCharacter(mCaster));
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

void SkillExecution::func_020a0568() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    cAction *caster          = static_cast<cAction *>(data_020ddb08->GetCharacter(mCaster));
    caster->mUnk_3AC         = 0;
    if (mSkillId == 129 || mSkillId == 133) {
        caster->func_0204be30(10, FX32_ONE);
        mSkill->mUnk_264 = 4;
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
            caster->SetFlag(8);
        }
        attack->mUnk_51 = mCaster;
        cVecFx32 delta(0, 0, 0);
        delta.z = 96;
        fx32 scale;
        if (mSkill->mCharge == 2) {
            scale = (level->mUnk_00 << FX32_SHIFT) / 100;
        } else {
            scale = (level->mUnk_06 << FX32_SHIFT) / 100;
        }
        delta.z = FX_MulInline(delta.z, scale);
        RotateY(delta, delta.x, delta.y, delta.z, caster->mDirection);
        mSkill->StartMovement(delta, data->GetAttackDelay(), attack->mId);
    }
    mSkill->mDuration = level->mDuration << FX32_SHIFT;
}

void SkillExecution::func_020a076c() {
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    cAction *target  = static_cast<cAction *>(data_020ddb08->GetCharacter(mSkill->mTarget));
    PlayMotion(mCaster);
    const AttackData *params = SkillManager::GetInstance()->GetAttackData(data->GetAttackIndex(), mCaster);
    fx32 time;
    func_020a13f8(target->GetPosition(), params->mVelocity.z, &time, true);
    mSkill->mDuration = data->GetLevel(mLevel)->mDuration << FX32_SHIFT;
}

void SkillExecution::func_020a0808() {
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    cAction *caster  = static_cast<cAction *>(data_020ddb08->GetCharacter(mCaster));
    cAction *target  = static_cast<cAction *>(data_020ddb08->GetCharacter(mSkill->mTarget));
    const AttackData *params;
    caster->func_0204be30(6, FX32_ONE);
    EffectManager *effects = EffectManager::GetInstance();
    u16 idEffect           = data->GetInitialEffect();
    CreateEffect(idEffect, caster->GetPosition(), FX32_ONE, FX32_CONST(0.1));
    EffectParams effect;
    cVecFx32 velocity, pos;
    params = SkillManager::GetInstance()->GetAttackData(data->GetAttackIndex(), mCaster);
    effect.Init();
    effect.mId        = data->GetTargetEffect();
    effect.mUnk_10    = FX32_CONST(0.5);
    effect.mRotationY = caster->mDirection + 0x8000;
    pos               = caster->GetPosition();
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
        instance->vfunc_54(data->GetAttackDelay() << FX32_SHIFT);
        SkillEffect *entry = mSkill->StartEffect(index, pos, velocity, attack->mId);
        if (entry) {
            entry->mDelay = data->GetAttackDelay();
        }
    }
    mSkill->mDuration = data->GetLevel(mLevel)->mDuration << FX32_SHIFT;
}

void SkillExecution::func_020a0a08() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    cAction *caster          = static_cast<cAction *>(data_020ddb08->GetCharacter(mCaster));
    s32 side                 = caster->GetAppearance().mUnk_20 == 0 ? 0 : 1;
    PlayMotion(mCaster);
    cSkillObject *skill   = mSkill;
    SkillManager *manager = SkillManager::GetInstance();
    manager->StartTrap(mSkill, skill->mPositions[0], mSkillId, level->mUnk_06, side);
    mSkill->mPauseTimer = 1;
    mSkill->mDuration   = level->mDuration << FX32_SHIFT;
}

void SkillExecution::func_020a0aa8() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    cAction *caster          = static_cast<cAction *>(data_020ddb08->GetCharacter(mCaster));
    s32 side                 = caster->GetAppearance().mUnk_20 == 0 ? 0 : 1;
    PlayMotion(mCaster);
    cSkillObject *skill   = mSkill;
    SkillManager *manager = SkillManager::GetInstance();
    manager->StartTrap(mSkill, skill->mPositions[0], mSkillId, level->mUnk_06, side);
    mSkill->mPauseTimer = 1;
    mSkill->mDuration   = level->mDuration << FX32_SHIFT;
}

void SkillExecution::func_020a0b48() {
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

void SkillExecution::func_020a0bb8() {
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    PlayMotion(mCaster);
    cVecFx32 pos    = mSkill->mPositions[0];
    SkillTrap *trap = SkillManager::GetInstance()->FindTrap(pos);
    if (trap) {
        fx32 time;
        func_020a13f8(pos, 240, &time, false);
        u8 index          = CreateEffect(data->GetHitEffect(), pos, FX32_ONE, FX32_CONST(0.5));
        cEffect *instance = EffectManager::GetInstance()->GetEffect(index);
        if (instance) {
            instance->vfunc_54(time);
            instance->mSkillId = mSkillId;
        }
        trap->mFuse = time >> FX32_SHIFT;
    }
    mSkill->mDuration = data->GetLevel(mLevel)->mDuration << FX32_SHIFT;
}

void SkillExecution::func_020a0c78() {
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    cAction *target  = static_cast<cAction *>(data_020ddb08->GetCharacter(mSkill->mTarget));
    PlayMotion(mCaster);
    AttachEffect(data->GetTargetEffect(), target->GetId());
    target->mStats.mSettings.mBits.mUnk_03 = 1;
    if (MenuManager::GetInstance()->mMainMenu->mMenuId == 10) {
        static_cast<cMainEffect *>(MenuManager::GetInstance()->mMainMenu)->func_ov008_02157a20();
    }
    mSkill->mDuration = data->GetLevel(mLevel)->mDuration << FX32_SHIFT;
}

void SkillExecution::StealItem() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    cAction *target          = static_cast<cAction *>(data_020ddb08->GetCharacter(mSkill->mTarget));
    PlayMotion(mCaster);
    AttachEffect(data->GetInitialEffect(), mCaster);
    u16 chance = level->mUnk_06;
    if (target->mStats.mSettings.mUnk_28 & 0x10) {
        chance = 0;
    }
    if (target->mBits.mStolen) {
        chance = 0;
    }
    if (Multiplayer::IsActive()) {
        chance = 0;
    }
    if (data_020ddb30->mMapType >= 67 && data_020ddb30->mMapType <= 70) {
        chance = 0;
    }
    if ((u16) RandomRangeInclusive(1, 100) <= chance) {
        s32 job = target->GetAppearance().mJob;
        cEnemyData::GetInstance()->StealItem((u8) job);
        target->SetFlag(0x20000);
    } else {
        static_cast<cFieldMenuMap *>(MenuManager::GetInstance()->mSubMenu)->ShowMessage(17, NULL, 0);
    }
    mSkill->mDuration = level->mDuration << FX32_SHIFT;
}

void SkillExecution::func_020a0e4c() {
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    data_020ddb30->mFlags->Set(4014);
    MenuManager *menu = MenuManager::GetInstance();
    menu->ClearButtons();
    menu->SetButtonState(0, 1, 0);
    menu->mUnk_E9C                                     = 8;
    MenuManager::GetInstance()->mSubMenu->mNextMenuId  = 9;
    MenuManager::GetInstance()->mSubMenu->mState       = 7;
    MenuManager::GetInstance()->mMainMenu->mNextMenuId = 37;
    MenuManager::GetInstance()->mMainMenu->mState      = 7;
    FieldController *field                             = data_020ddbbc;
    if (field->mMode != 0) {
        field->DeselectCharacter();
    }
    field->mMode         = 2;
    data_020ddb30->mMode = 6;
    menu->SetCharacterSlot(0);
    menu->SetMainPage(0);
    menu->SetGuildPage(0xff);
    mSkill->mDuration = data->GetLevel(mLevel)->mDuration << FX32_SHIFT;
}

void SkillExecution::func_020a0f28() {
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
    fx32 radius = (data->vfunc_30() << FX32_SHIFT) / 100;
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
            func_020a13f8(pos, 240, &delay, false);
            if (instance) {
                instance->vfunc_54(delay);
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

void SkillExecution::func_020a1118() {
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
    fx32 radius              = (data->vfunc_30() << FX32_SHIFT) / 100;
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

void SkillExecution::func_020a1274() {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    PlayMotion(mCaster);
    AttachEffect(data->GetInitialEffect(), mCaster);
    SkillManager::GetInstance()->func_0209a0ac(data->vfunc_18(), level->mUnk_06, level->mUnk_08);
    mSkill->mDuration = level->mDuration << FX32_SHIFT;
}

u8 SkillExecution::CreateEffect(u16 id, const cVecFx32 &position, fx32 scale, fx32 arg) {
    EffectParams effect;
    effect.Init();
    effect.mId        = id;
    effect.mUnk_0C    = scale;
    effect.mUnk_10    = arg;
    u8 index          = EffectManager::GetInstance()->CreateEffect(&effect, position, false);
    cEffect *instance = EffectManager::GetInstance()->GetEffect(index);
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
    effect.mId        = id;
    effect.mUnk_10    = FX32_CONST(0.5);
    effect.mFlags     = 0x1000;
    u8 index          = EffectManager::GetInstance()->AttachEffect(&effect, target, offset, false);
    cEffect *instance = EffectManager::GetInstance()->GetEffect(index);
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

bool SkillExecution::func_020a13f8(const cVecFx32 &position, fx32 speed, fx32 *time, bool attack) {
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    EffectParams effect;
    effect.Init();
    effect.mId     = 87;
    effect.mUnk_10 = FX32_CONST(0.5);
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
        data_020ddbbc->ScreenToWorld(255, (u16) y, &origin, 0);
        effect.mRotationY = 0x4000;
        direction         = 0xc000;
        distance          = origin.x - dest.x;
    } else {
        data_020ddbbc->ScreenToWorld(0, (u16) y, &origin, 0);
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
    instance->vfunc_54(data->GetAttackDelay() << FX32_SHIFT);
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
    cCharacter *character = data_020ddb08->GetCharacter(slot);
    if (character->GetAppearance().mJob == 79) {
        if (mSkillId == 33 || mSkillId == 34 || mSkillId == 32 || mSkillId == 40) {
            character->func_0204be30(16, FX32_ONE);
        } else {
            character->func_0204be30(15, FX32_ONE);
        }
    } else {
        character->func_0204be30(6, FX32_ONE);
    }
}
