#include "Skill/SkillTrap.hpp"
#include "Character/AttackManager.hpp"
#include "Character/cCharacter.hpp"
#include "Character/cCharacterManager.hpp"
#include "Effect/EffectManager.hpp"
#include "Skill/SkillManager.hpp"
#include "Skill/cSkillDatabase.hpp"
#include "Skill/cSkillObject.hpp"
#include "Sound/SoundManager.hpp"

#include <nnsys/g3d.h>

#pragma thumb on

SkillTrap::SkillTrap() :
    mSkill(NULL),
    mSkillId(0),
    mCaster(-1),
    mLifetime(0),
    mFuse(0),
    mSide(0),
    mEffectId(0xff) {}

void SkillTrap::Start(cSkillObject *skill, const cVecFx32 &position, s16 skillId, u16 lifetime, u8 side) {
    mSkill          = skill;
    mSkillId        = skillId;
    mCaster         = mSkill->mCaster;
    mLifetime       = lifetime;
    mSide           = side;
    mFuse           = 0;
    mArea.mPosition = position;
    mArea.mRadius   = 0x1e0;
    mArea.mHeight   = 0x100;

    // The effect's local position is constructed but the call uses the supplied position.
    struct {
        /* 00 */ cVecFx32 position;
        /* 10 */ EffectParams params;
        /* 2C */
    } effect;
    effect.params.mId     = 161;
    effect.params.mUnk_10 = 0x19a;
    mEffectId             = EffectManager::GetInstance()->CreateEffect(&effect.params, position, false);
}

void SkillTrap::Stop() {
    mSkill   = NULL;
    mSkillId = 0;
    mCaster  = -1;
    if (mEffectId != 0xff) {
        EffectManager *manager = EffectManager::GetInstance();
        manager->RemoveEffect(mEffectId);
    }
    mEffectId = 0xff;
    mLifetime = 0;
    mFuse     = 0;
    mSide     = 0;
}

void SkillTrap::Update() {
    if (mFuse) {
        --mFuse;
        if (!mFuse) {
            Trigger();
        }
    } else {
        --mLifetime;
        if (!mLifetime) {
            mSkill->Stop();
            Stop();
        }
    }
}

bool SkillTrap::Intersects(const Cylinder &area, u8 side) {
    if (side == mSide) {
        return false;
    }
    return area.Intersects(mArea);
}

bool SkillTrap::ContainsPoint(s32 x, s32 y) {
    cVecFx32 corner;
    s32 left, top, right, bottom;
    corner = GetPosition();
    corner.x -= mArea.mRadius;
    corner.y += mArea.mHeight;
    corner.z -= mArea.mRadius;
    NNS_G3dWorldPosToScrPos(&corner, &left, &top);
    corner = GetPosition();
    corner.x += mArea.mRadius;
    corner.z += mArea.mRadius;
    NNS_G3dWorldPosToScrPos(&corner, &right, &bottom);
    if (left <= x && x <= right && top <= y && y <= bottom) {
        return true;
    }
    return false;
}

void SkillTrap::Trigger() {
    cSkillData *data   = cSkillDatabase::GetInstance()->GetSkill(mSkillId);
    cCharacter *caster = data_020ddb08->GetCharacter(mSkill->mCaster);
    if (!caster) {
        Stop();
        return;
    }
    cVecFx32 position = GetPosition();
    if (data->vfunc_20()) {
        EffectParams params;
        params.mId     = data->vfunc_20();
        params.mUnk_10 = FX32_ONE / 2;
        EffectManager::GetInstance()->CreateEffect(&params, position, false);
    }
    const AttackData *attackData;
    s16 id                = mSkill->mCaster;
    SkillManager *manager = SkillManager::GetInstance();
    attackData            = manager->GetAttackData(data->vfunc_34(), id);
    cAttack *attack       = AttackManager::GetInstance()->CreateAttack(attackData, position, 0, false, 0);
    if (attack) {
        attack->mUnk_50 = caster->mUnk_1B0;
        attack->mUnk_54 = mSkill->mUnk_1EC;
        attack->func_0205f55c((data->vfunc_30() << 12) / 100);
        attack->mUnk_38 = data->vfunc_48() << 12;
    }
    mSkill->mUnk_25C = 0;
    if (data->vfunc_28()) {
        SoundManager *sound = data_020ddbd8;
        sound->PlaySound(data->vfunc_28(), -1);
    }
    Stop();
    u8 side = mSide == 0 ? 1 : 0;
    SkillManager::GetInstance()->TriggerTraps(position, attackData->mRadius, attackData->mHeight, side);
}
