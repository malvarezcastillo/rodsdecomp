#include "Character/cEnemy.hpp"
#include "Map/cMap.hpp"

#pragma thumb on

cEnemy::cEnemy(u8 slot, CharacterAppearance appearance) :
    cAction(slot, appearance) {
    mUnk_145C = 0;
}

cEnemy::~cEnemy() {}

u8 cEnemy::vfunc_68() {
    switch (mUnk_39C) {
        case 1:
            return 2;
        default:
            return 2;
    }
}

u8 cEnemy::vfunc_6C() {
    switch (mUnk_39C) {
        case 1:
            return 0;
        default:
            return 0;
    }
}

u8 cEnemy::vfunc_70() {
    return 0;
}

static inline u16 RoundDirection(u16 angle) {
    u16 direction = (angle + 0xFFF) & ~0x1FFF;
    return direction;
}

void cEnemy::FacePlayer() {
    cCharacter *player = data_020ddb08->GetCharacter(0);
    fx32 dx            = player->GetPosition().x - this->GetPosition().x;
    fx32 dz            = player->GetPosition().z - this->GetPosition().z;
    u16 angle          = FX_Atan2Idx(dx, dz);
    // Fake match: passing the rounded u16 directly drops a second pair of narrowing shifts.
    this->SetDirection(RoundDirection(angle) & 0xFFFF);
}

bool cEnemy::CanSeePlayer() {
    cCharacter *player = data_020ddb08->GetCharacter(0);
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
