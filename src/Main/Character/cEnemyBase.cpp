#include "Character/cEnemyBase.hpp"

#pragma thumb on

cEnemyBase::cEnemyBase(u8 slot, CharacterAppearance appearance) :
    cEnemy(slot, appearance) {}

cEnemyBase::~cEnemyBase() {}

bool cEnemyBase::vfunc_A8(fx32 elapsed) {
    if (mMotion == MOTION_DEAD) {
        CharacterStats *stats = &mStats;
        if (mUnk_1348 == 0xFFFF && !stats->mSettings.mBits.mDead) {
            fx32 time = mDeathDelay - elapsed;
            if (time <= 0) {
                time = 0;
                if (mStats.GetHp() <= 0) {
                    mStats.SetDead(true);
                }
            }
            mDeathDelay = time;
        }
    } else if (!IsStanding()) {
        bool active = mCells[0].IsActive();
        if (!active && !mBits.mFixMotion) {
            this->AdvanceMotion();
        }
        return !active;
    }
    return false;
}
