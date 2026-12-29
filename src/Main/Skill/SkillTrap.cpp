#include "Skill/SkillTrap.hpp"
#include "Character/cCharacter.hpp"
#include "Character/cCharacterManager.hpp"
#include "Effect/EffectManager.hpp"
#include "Skill/AttackManager.hpp"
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
    EffectSpawn effect;
    effect.mParams.Init();
    effect.mParams.mId          = 161;
    effect.mParams.mDepthOffset = 0x19a;
    mEffectId                   = EffectManager::GetInstance()->CreateEffect(&effect.mParams, position, false);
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
    cCharacter *caster = gCharacterManager->GetCharacter(mSkill->mCaster);
    if (!caster) {
        Stop();
        return;
    }
    cVecFx32 position = GetPosition();
    if (data->GetTargetEffect()) {
        EffectParams params;
        params.Init();
        params.mId          = data->GetTargetEffect();
        params.mDepthOffset = FX32_ONE / 2;
        EffectManager::GetInstance()->CreateEffect(&params, position, false);
    }
    const AttackData *attackData;
    s16 id                = mSkill->mCaster;
    SkillManager *manager = SkillManager::GetInstance();
    attackData            = manager->GetAttackData(data->GetAttackIndex(), id);
    cAttack *attack       = AttackManager::GetInstance()->CreateAttack(attackData, position, 0, false, 0);
    if (attack) {
        attack->mSource     = caster->mId;
        attack->mSkillIndex = mSkill->mIndex;
        attack->SetRadiusScale((data->GetRadiusScale() << 12) / 100);
        attack->mDelay = data->GetAttackDelay() << 12;
    }
    mSkill->mPauseTimer = 0;
    if (data->GetSoundId()) {
        SoundManager *sound = gSoundManager;
        sound->PlaySound(data->GetSoundId(), -1);
    }
    Stop();
    u8 side = mSide == 0 ? 1 : 0;
    SkillManager::GetInstance()->TriggerTraps(position, attackData->mRadius, attackData->mHeight, side);
}
