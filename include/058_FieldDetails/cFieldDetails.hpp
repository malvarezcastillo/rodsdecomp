#pragma once

#include "Menu/cFieldMenuMode.hpp"

class cFieldDetails : public cFieldMenuMode {
public:
    /* 0020 */ u8 mUnk_20[0x38];
    /* 0058 */ s32 mCardId;
    /* 005C */ u8 mUnk_5C[0x6860];
    /* 68BC */

    void Refresh();
    void ShowCard(u8 id);
};
