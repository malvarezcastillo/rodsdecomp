#pragma once

#include "Menu/cFieldMenuMode.hpp"

class cFieldMenuMap : public cFieldMenuMode {
public:
    /* 0020 */ u8 mUnk_20[0x4C48];
    /* 4C68 */ u8 mUnk_4C68[0x264];
    /* 4ECC */ u8 mUnk_4ECC;
    /* 4ECD */ u8 mUnk_4ECD;
    /* 4ECE */ u8 mUnk_4ECE[2];
    /* 4ED0 */

    cFieldMenuMap();
    void Refresh();
    void func_ov054_0215eb08(bool value);
    void func_ov054_0215eb14(u8 slot, s32 value);
    void func_ov054_0215e3f4(u8 type, u8 mapNo, bool arg);
    void func_ov054_0215eae0();
    void ShowMessage(s32 kind, const char *name, s32 arg);
    void func_ov054_0215fba8();
};
