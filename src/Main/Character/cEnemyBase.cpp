#include "Character/cEnemyBase.hpp"

#pragma thumb on

cEnemyBase::cEnemyBase(u8 slot, CharacterAppearance appearance) :
    cEnemy(slot, appearance) {}

cEnemyBase::~cEnemyBase() {}

bool cEnemyBase::vfunc_A8(fx32 elapsed) {
    if (mUnk_3A4 == 8) {
        CharacterStats *stats = &mStats;
        if (mUnk_1348 == 0xFFFF && !stats->mSettings.mBits.mUnk_02) {
            fx32 time = mUnk_434 - elapsed;
            if (time <= 0) {
                time = 0;
                if (mStats.GetHp() <= 0) {
                    mStats.func_02095aa8(true);
                }
            }
            mUnk_434 = time;
        }
    } else if (!func_0204c040()) {
        bool active = mCells[0].IsActive();
        if (!active && !mBits.mFixMotion) {
            this->AdvanceMotion();
        }
        return !active;
    }
    return false;
}
