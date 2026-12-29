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
