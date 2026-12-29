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
    s16 MoveXFor(s16 type, s16 x, s16 step, s16 frames, s16 slot, bool autoClear);
    s16 MoveX(s16 type, s16 x, s16 step, s16 target, s16 slot, bool autoClear);
    s16 MoveY(s16 type, s16 y, s16 step, s16 target, s16 slot, bool autoClear);
    void Update(fx32 step);
};

class MenuFade {
public:
    struct Layer {
        /* 00 */ u8 mUnk_00[6];
        /* 06 */ s8 mUnk_06;
        /* 07 */ s8 mAlpha;
        /* 08 */ s16 mUnk_08;
        /* 0A */ s16 mUnk_0A;
        /* 0C */ s16 mDelay;
        /* 0E */ s16 mFrames;
        /* 10 */ s16 mFlags;
        /* 12 */
    };

    /* 00 */ Layer mLayers[4];
    /* 48 */ s8 mScreen;
    /* 49 */ s8 mUnk_49;
    /* 4A */

    MenuFade(s8 screen, s8 arg);
    ~MenuFade();
    void Start(s32 layers, s32 type, s16 frames, s16 delay, s8 alpha = -1);
    void Update();
    bool IsActive();
};
