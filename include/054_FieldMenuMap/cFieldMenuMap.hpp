#pragma once

#include "Menu/cFieldMenuMode.hpp"

class cFieldMenuMap : public cFieldMenuMode {
public:
    void func_ov054_0215e3f4(u8 type, u8 mapNo, bool arg);
    void ShowMessage(s32 kind, const char *name, s32 arg);
};
