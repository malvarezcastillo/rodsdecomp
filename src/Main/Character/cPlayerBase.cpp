#include "Character/cPlayerBase.hpp"

#pragma thumb on

cPlayerBase::cPlayerBase(u8 slot, CharacterAppearance appearance) :
    cPlayer(slot, appearance) {}

cPlayerBase::~cPlayerBase() {}

bool cPlayerBase::vfunc_A8(fx32 elapsed) {
    if (mMotion == MOTION_DEAD) {
        CharacterStats *stats = &mStats;
        if (mUnk_1348 == 0xFFFF && !stats->mSettings.mBits.mDead) {
            fx32 time = mDeathDelay - elapsed;
            if (time <= 0) {
                time = 0;
                mStats.GetHp();
            }
            mDeathDelay = time;
        }
    } else if (!IsStanding()) {
        bool active = mCells[0].IsActive();
        if (!active && mMotion != 9 && mMotion != MOTION_WALK && !mBits.mFixMotion) {
            this->AdvanceMotion();
        }
        return !active;
    }
    return false;
}
