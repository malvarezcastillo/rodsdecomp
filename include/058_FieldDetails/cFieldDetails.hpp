#pragma once

#include "Menu/cFieldMenuMode.hpp"

class cFieldDetails : public cFieldMenuMode {
public:
    /* 0020 */ u8 mUnk_20[0x689C];
    /* 68BC */

    void Refresh();
};
