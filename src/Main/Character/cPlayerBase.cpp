#include "Character/cPlayerBase.hpp"

#pragma thumb on

cPlayerBase::cPlayerBase(u8 slot, CharacterAppearance appearance) :
    cPlayer(slot, appearance) {}

cPlayerBase::~cPlayerBase() {}

bool cPlayerBase::vfunc_A8(fx32 elapsed) {
    if (mUnk_3A4 == 8) {
        CharacterStats *stats = &mStats;
        if (mUnk_1348 == 0xFFFF && !stats->mSettings.mBits.mUnk_02) {
            fx32 time = mUnk_434 - elapsed;
            if (time <= 0) {
                time = 0;
                mStats.GetHp();
            }
            mUnk_434 = time;
        }
    } else if (!func_0204c040()) {
        bool active = mCells[0].IsActive();
        if (!active && mUnk_3A4 != 9 && mUnk_3A4 != 0 && !mBits.mFixMotion) {
            this->AdvanceMotion();
        }
        return !active;
    }
    return false;
}
