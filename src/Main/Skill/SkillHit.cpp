#include "Skill/SkillHit.hpp"
#include "Character/cCharacter.hpp"
#include "Character/cCharacterManager.hpp"
#include "Skill/cSkillObject.hpp"

#pragma thumb on

SkillHit::SkillHit() :
    mSkill(NULL),
    mTimer(-1),
    mInterval(-1),
    mRemaining(0),
    mSource(0),
    mTarget(0) {}

void SkillHit::Start(u8 source, u8 target, cSkillObject *skill, s16 interval, u8 count) {
    mSkill     = skill;
    mSource    = source;
    mTarget    = target;
    mTimer     = interval;
    mInterval  = interval;
    mRemaining = count;
}

void SkillHit::Stop() {
    mTimer     = -1;
    mInterval  = -1;
    mSkill     = NULL;
    mSource    = 0;
    mTarget    = 0;
    mRemaining = 0;
}

void SkillHit::Update() {
    if (!IsActive()) {
        return;
    }
    --mTimer;
    cCharacter *target = data_020ddb08->GetCharacter(mTarget);
    if (!target || !target->mStats.GetHp()) {
        mSkill->mPauseTimer = 0;
        Stop();
        return;
    }
    if (!mTimer) {
        data_020ddb08->func_02050a38(mTarget, mSource, (s16) mSkill->mIndex, 0, 0);
        if (target->mUnk_3A4 != 3 && target->mUnk_3A4 != 4 && target->mUnk_3A4 != 6) {
            target->func_0204be30(7, FX32_ONE);
        }
        target->mUnk_450 = 10 * FX32_ONE;
        --mRemaining;
        mTimer = mInterval;
        if (!mRemaining) {
            mSkill->mPauseTimer = 0;
            Stop();
        }
    }
}

bool SkillHit::IsActive() {
    return mSkill && mTimer >= 0;
}
