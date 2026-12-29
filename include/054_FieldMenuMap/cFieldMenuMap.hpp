#pragma once

#include "Menu/cFieldMenuMode.hpp"

class cFieldMenuMap : public cFieldMenuMode {
public:
    /* 0020 */ u8 mUnk_20[0x4EB0];
    /* 4ED0 */

    cFieldMenuMap();
    void Refresh();
    void func_ov054_0215e3f4(u8 type, u8 mapNo, bool arg);
    void ShowMessage(s32 kind, const char *name, s32 arg);
};
