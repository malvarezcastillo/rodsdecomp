#pragma once

#include "Character/cAction.hpp"

class cPlayer : public cAction {
public:
    /* 145C */ s32 mUnk_145C;
    /* 1460 */ s32 mUnk_1460;
    /* 1464 */

    cPlayer(u8 slot, CharacterAppearance appearance);
    virtual ~cPlayer();
    virtual bool vfunc_A8(fx32 elapsed);
    virtual u8 GetStandMotion();
    virtual u8 GetWalkMotion();
    virtual u8 vfunc_70();
    virtual s32 vfunc_D8();
    virtual s32 vfunc_DC();
    virtual s32 vfunc_E0();
    virtual s32 vfunc_E4();
    virtual s32 vfunc_E8();
};
