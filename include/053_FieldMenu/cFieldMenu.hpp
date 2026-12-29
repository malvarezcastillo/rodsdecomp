#pragma once

#include "Menu/cFieldMenuMode.hpp"

class cFieldMenu : public cFieldMenuMode {
public:
    /* 0020 */ u8 mUnk_20[0x81A4];
    /* 81C4 */ u32 mZeny;
    /* 81C8 */ bool mShowParty;
    /* 81C9 */ u8 mUnk_81C9[0x4B];
    /* 8214 */

    cFieldMenu();
    bool IsFading();
    void LoadFaces();
    void func_ov053_0215e5cc();
};
