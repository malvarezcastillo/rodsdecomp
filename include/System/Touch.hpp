#pragma once

#include "types.h"

struct MenuTouch {
    enum Flag {
        Down     = 1,
        Held     = 2,
        Released = 4
    };

    union {
        /* 00 */ u32 words[3];
        struct {
            /* 00 */ u32 flags;
            /* 04 */ u16 x;
            /* 06 */ u16 y;
            /* 08 */ u16 previousX;
            /* 0A */ u16 previousY;
        };
    };
    /* 0C */
};

void InitTouch();
void ResetTouch();
bool UpdateTouch(MenuTouch *touch);
bool GetTouch(MenuTouch *touch);

extern volatile u16 data_020dd8fc;

struct MenuRect {
    /* 00 */ u8 left;
    /* 01 */ u8 top;
    /* 02 */ u8 right;
    /* 03 */ u8 bottom;
    /* 04 */

    bool Contains(const MenuTouch *touch) const {
        if (touch->x >= left && touch->x <= right && touch->y >= top && touch->y <= bottom) {
            return true;
        }
        return false;
    }
};
