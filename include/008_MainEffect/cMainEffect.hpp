#pragma once

#include "Item/cItemBase.hpp"
#include "Menu/cFieldMenuMode.hpp"

class cMainEffect : public cFieldMenuMode {
public:
    /* 20 */ u8 mUnk_20[0xc];
    /* 2C */ s16 mBranch;
    /* 2E */ s16 mBranchResult;
    /* 30 */ u8 mUnk_30[8];
    /* 38 */ s32 mUnk_38;
    /* 3C ... */

    void ShowMoneyWindow();
    void HideMoneyWindow();
    void func_ov008_021553f4();
    void func_ov008_02155488();
    void ShowTreasure(ItemType type, s32 id, s32 quantity);
    void SetSmithyMes();
    void OpenTacticsWindow(u8 id);
    void func_ov008_02155974();
    void SetBranchSelect(s32 count);
    void Start2DEffect(u16 id);
    void Stop2DEffect();
};
