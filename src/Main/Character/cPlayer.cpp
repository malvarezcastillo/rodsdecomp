#include "Character/cPlayer.hpp"

cPlayer::cPlayer(u8 slot, CharacterAppearance appearance) :
    cAction(slot, appearance) {
    mFollowState   = 0;
    mFollowAlpha   = 31;
    mOffscreenTime = 0;
    mUnk_145C      = -1;
    mUnk_1460      = 0;
}

cPlayer::~cPlayer() {}

bool cPlayer::vfunc_A8(fx32 elapsed) {
    return false;
}

u8 cPlayer::GetStandMotion() {
    switch (mMotionSet) {
        case 0:
        case 3:
            return MOTION_STAND;
        case 1:
        case 2:
            if (mBits.mBattleStance) {
                return MOTION_BATTLE_STAND;
            }
            return MOTION_STAND;
    }
    return MOTION_NONE;
}

u8 cPlayer::GetWalkMotion() {
    switch (mMotionSet) {
        case 0:
        case 2:
        case 3:
            return MOTION_WALK;
        case 1:
            return MOTION_WALK;
    }
    return MOTION_NONE;
}

u8 cPlayer::vfunc_70() {
    switch (mMotionSet) {
        case 0:
        case 1:
        case 2:
        case 3:
            return MOTION_WALK;
    }
    return MOTION_NONE;
}

s32 cPlayer::vfunc_D8() {
    return 250;
}
s32 cPlayer::vfunc_E8() {
    return 2;
}
s32 cPlayer::vfunc_E4() {
    return 0;
}
s32 cPlayer::vfunc_E0() {
    return 12;
}
s32 cPlayer::vfunc_DC() {
    return 3;
}
