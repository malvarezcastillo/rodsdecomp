#pragma once

#include "Character/cAction.hpp"

class cEnemy : public cAction {
public:
    /* 145C */ u8 mUnk_145C;
    /* 1460 */

    cEnemy(u8 slot, CharacterAppearance appearance);
    virtual ~cEnemy();
    virtual u8 GetStandMotion();
    virtual u8 GetWalkMotion();
    virtual u8 vfunc_70();
    virtual s32 vfunc_DC();
    virtual s32 vfunc_E0();
    virtual s32 vfunc_E4();
    virtual s32 vfunc_E8();
    virtual void FacePlayer();
    virtual bool CanSeePlayer();
};
