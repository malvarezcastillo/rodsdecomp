#pragma once

#include "types.h"

class MenuMotion {
public:
    struct Slot {
        /* 00 */ s16 x;
        /* 02 */ s16 y;
        /* 04 */ s16 targetX;
        /* 06 */ s16 targetY;
        /* 08 */ s16 stepX;
        /* 0A */ s16 stepY;
        /* 0C */ s16 frames;
        /* 0E */ u16 type : 15;
        /* 0E */ u16 autoClear : 1;
        /* 10 */
    };

    /* 000 */ Slot mSlots[40];
    /* 280 */

    MenuMotion();
    ~MenuMotion();
    s16 MoveY(s16 type, s16 y, s16 step, s16 target, s16 slot, bool autoClear);
    void Update(fx32 step);
};
