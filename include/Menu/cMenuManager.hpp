#pragma once

#include "Text/cMessage.hpp"

class cFieldMenuMode;

class cMenuManager {
public:
    /* 0000 */ u8 mUnk_00[0xD9C];
    /* 0D9C */ cMessage mJobMessage;
    /* 0DC4 */ u8 mUnk_DC4[0xC];
    /* 0DD0 */ cMessage mMenuMessage;
    /* 0DF8 */ u8 mUnk_DF8[0xA4];
    /* 0E9C */ s32 mUnk_E9C;
    /* 0EA0 */ u8 mUnk_EA0[0x18];
    /* 0EB8 */ u8 mUnk_EB8;
    /* 0EB9 */ u8 mUnk_EB9[0x17F];
    /* 1038 */ cFieldMenuMode *mSubMenu;
    /* 103C */ cFieldMenuMode *mMainMenu;
    /* 1040 */

    static cMenuManager *GetInstance();

    cFieldMenuMode *GetMainMenu() {
        return mMainMenu;
    }

    cFieldMenuMode *GetSubMenu() {
        return mSubMenu;
    }

    void InitVram(u32 bg, u32 obj, u32 subBg, u32 subObj);
    void SetMenuMessage(s32 id);
    void func_020628ec(s32 index, u8 arg2, u8 arg3);
};
