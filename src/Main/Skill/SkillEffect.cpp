#include "Skill/SkillEffect.hpp"
#include "Character/AttackManager.hpp"
#include "Effect/EffectManager.hpp"

#pragma thumb on

SkillEffect::SkillEffect() :
    mSkillId(0),
    mEffectId(0xFF),
    mDelay(0),
    mLifetime(0),
    mAttackId(0xFF) {
    mPosition.Set(0, 0, 0);
    mVelocity.Set(0, 0, 0);
}

void SkillEffect::Start(s16 skillId, u8 effectId, const cVecFx32 &position, const cVecFx32 &velocity, u8 attackId) {
    mSkillId  = skillId;
    mEffectId = effectId;
    mAttackId = attackId;
    mPosition = position;
    mVelocity = velocity;
    mDelay    = 0;
    mLifetime = 0;
}

void SkillEffect::Stop() {
    if (mEffectId != 0xff) {
        EffectManager *manager = EffectManager::GetInstance();
        manager->RemoveEffect(mEffectId);
    }
    mSkillId  = 0;
    mEffectId = 0xff;
    mAttackId = 0xff;
    mPosition.Set(0, 0, 0);
    mVelocity.Set(0, 0, 0);
    mDelay = 0;
}

void SkillEffect::Update() {
    if (mEffectId == 0xff) {
        return;
    }
    if (mDelay) {
        --mDelay;
        return;
    }
    if (mAttackId != 0xff) {
        AttackManager *manager = AttackManager::GetInstance();
        cAttack *attack        = manager->GetAttack(mAttackId);
        if (!attack || attack->mUnk_1A_2) {
            Stop();
            return;
        }
    }
    mPosition.Add(mVelocity);
    cBase3DObject *effect = EffectManager::GetInstance()->GetEffect(mEffectId);
    if (effect) {
        effect->vfunc_14(mPosition);
    }
    if (mLifetime) {
        --mLifetime;
        if (!mLifetime) {
            if (mSkillId == 35) {
                EffectParams params;
                params.Init();
                params.mType = 2;
                params.mId   = 69;
                EffectManager::GetInstance()->CreateEffect(&params, mPosition, false);
            }
            Stop();
        }
    }
}

bool SkillEffect::IsActive() {
    return mEffectId != 0xff;
}
