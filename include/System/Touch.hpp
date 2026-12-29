#pragma once

#include "types.h"

struct MenuTouch {
    /* 00 */ u32 flags;
    /* 04 */ u16 x;
    /* 06 */ u16 y;
    /* 08 */ u16 previousX;
    /* 0A */ u16 previousY;
    /* 0C */
};

bool GetTouch(MenuTouch *touch);
