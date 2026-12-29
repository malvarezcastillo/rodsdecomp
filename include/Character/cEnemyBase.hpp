#pragma once

#include "Character/cEnemy.hpp"

class cEnemyBase : public cEnemy {
public:
    /* 1460 */

    cEnemyBase(u8 slot, CharacterAppearance appearance);
    virtual ~cEnemyBase();
    virtual bool vfunc_A8(fx32 elapsed);
};
