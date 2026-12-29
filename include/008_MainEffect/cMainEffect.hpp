#pragma once

#include "Item/cItemBase.hpp"
#include "Menu/cFieldMenuMode.hpp"

class cMainEffect : public cFieldMenuMode {
public:
    /* 20 */ u8 mUnk_20[6];
    /* 26 */ bool mUnk_26;
    /* 27 */ u8 mUnk_27;
    /* 28 */ u8 mUnk_28[4];
    /* 2C */ s16 mBranch;
    /* 2E */ s16 mBranchResult;
    /* 30 */ u8 mUnk_30[8];
    /* 38 */ s32 mUnk_38;
    /* 003C */ u8 mUnk_3C[4];
    /* 0040 */ bool mUnk_40;
    /* 0041 */ u8 mUnk_41[0x911F];
    /* 9160 */

    cMainEffect();
    void Refresh();
    void func_ov008_02155bf0();
    u8 func_ov008_02154e88(MenuTouch *touch, u8 result);
    u8 func_ov008_021550e4(MenuTouch *touch, u8 result);
    void func_ov008_0215729c(s32 arg);

    void DrawGauge(fx32 percent, fx32 x, fx32 y, fx32 width, fx32 height, s32 a, s32 b, s32 c, s32 d);
    void func_ov008_021573bc();
    void func_ov008_021573c4();
    void ShowMoneyWindow();
    void HideMoneyWindow();
    void func_ov008_021553f4();
    void func_ov008_02155488();
    void func_ov008_02155820(bool arg);
    void ClearShortcut(u8 page, u8 slot);
    void ShowTreasure(ItemType type, s32 id, s32 quantity);
    void SetSmithyMes();
    void OpenTacticsWindow(u8 id);
    void func_ov008_02155974();
    void func_ov008_021559b8();
    void func_ov008_02155ce0();
    void SetBranchSelect(s32 count);
    void Start2DEffect(u16 id);
    void Stop2DEffect();
    s32 func_ov008_02157690(s32 id, u8 slot);
    void func_ov008_02157838(u8 id);
    void func_ov008_02157a20();
};
