#pragma once

#include "Menu/cFieldMenuMode.hpp"

class cFieldMenuMap : public cFieldMenuMode {
public:
    void ShowMessage(s32 kind, const char *name, s32 arg);
};
