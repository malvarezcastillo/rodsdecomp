#pragma once

#include "Character/cPlayer.hpp"

class cPlayerBase : public cPlayer {
public:
    /* 1464 */

    cPlayerBase(u8 slot, CharacterAppearance appearance);
    virtual ~cPlayerBase();
    virtual bool vfunc_A8(fx32 elapsed);
};
