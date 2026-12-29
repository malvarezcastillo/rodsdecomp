#include "Character/cEnemy.hpp"
#include "Map/cMap.hpp"

#pragma thumb on

cEnemy::cEnemy(u8 slot, CharacterAppearance appearance) :
    cAction(slot, appearance) {
    mUnk_145C = 0;
}

cEnemy::~cEnemy() {}

u8 cEnemy::GetStandMotion() {
    switch (mMotionSet) {
        case 1:
            return MOTION_BATTLE_STAND;
        default:
            return MOTION_BATTLE_STAND;
    }
}

u8 cEnemy::GetWalkMotion() {
    switch (mMotionSet) {
        case 1:
            return MOTION_WALK;
        default:
            return MOTION_WALK;
    }
}

u8 cEnemy::vfunc_70() {
    return MOTION_WALK;
}

void cEnemy::FacePlayer() {
    cCharacter *player = gCharacterManager->GetCharacter(0);
    fx32 dx            = player->GetPosition().x - this->GetPosition().x;
    fx32 dz            = player->GetPosition().z - this->GetPosition().z;
    u16 angle          = FX_Atan2Idx(dx, dz);
    this->SetDirection(RoundDirection(angle));
}

bool cEnemy::CanSeePlayer() {
    cCharacter *player = gCharacterManager->GetCharacter(0);
    if (player && VEC_Distance(&this->GetPosition(), &player->GetPosition()) <= FX32_CONST(0.75)) {
        cApfBin::WallHit hit;
        if (!cMap::GetInstance()->IntersectWalls(&hit, this->GetPosition(), player->GetPosition())) {
            return true;
        }
    }
    return false;
}

s32 cAction::vfunc_D8() {
    return 0;
}
s32 cEnemy::vfunc_E8() {
    return 12;
}
s32 cEnemy::vfunc_E4() {
    return 3;
}
s32 cEnemy::vfunc_E0() {
    return 2;
}
s32 cEnemy::vfunc_DC() {
    return 0;
}
