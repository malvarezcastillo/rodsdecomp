#pragma once

#include "Menu/cFieldMenuMode.hpp"

class cFieldDetails : public cFieldMenuMode {
public:
    /* 0020 */ u8 mUnk_20[0x38];
    /* 0058 */ s32 mCardId;
    /* 005C */ s32 mSkillLevel;
    /* 0060 */ u8 mUnk_60[0x685C];
    /* 68BC */

    cFieldDetails();
    void Refresh();
    void func_ov058_0215e648();
    void func_ov058_0215e94c();
    void SetSkillLevel(s32 level);
    void ShowCard(u8 id);
    void func_ov058_0215eabc(bool item);
    void func_ov058_0215ec0c(s32 arg);
    void func_ov058_0215ecec(s32 category);
    void func_ov058_0215f29c();
    void func_ov058_0215f318(s32 arg);
    bool func_ov058_0215f418();
};
