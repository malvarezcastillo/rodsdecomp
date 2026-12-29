#pragma once

#include "Graphics/cNtrVrm.hpp"
#include "Item/cItemBase.hpp"
#include "Menu/MenuOam.hpp"
#include "Text/cMessage.hpp"

class cFieldMenuMode;

class MenuManager {
public:
    /* 0000 */ cNtrBgVrmMngrA mMainBg;
    /* 0048 */ cNtrObjChrVrmMngrA mMainObj;
    /* 0074 */ cNtrPltRamMngr mMainBgPalette;
    /* 00A0 */ cNtrPltRamMngr mMainObjPalette;
    /* 00CC */ MenuOam mMainOam;
    /* 06D4 */ cNtrBgVrmMngrB mSubBg;
    /* 0710 */ cNtrObjChrVrmMngrB mSubObj;
    /* 073C */ cNtrPltRamMngr mSubBgPalette;
    /* 0768 */ cNtrPltRamMngr mSubObjPalette;
    /* 0794 */ MenuOam mSubOam;
    /* 0D9C */ cMessage mJobMessage;
    /* 0DC4 */ u8 mUnk_DC4[0xC];
    /* 0DD0 */ cMessage mMenuMessage;
    /* 0DF8 */ u8 mUnk_DF8[0x9B];
    /* 0E93 */ u8 mUnk_E93;
    /* 0E94 */ u16 mItemId;
    /* 0E96 */ u8 mUnk_E96[6];
    /* 0E9C */ s32 mUnk_E9C;
    /* 0EA0 */ s32 mUnk_EA0;
    /* 0EA4 */ s32 mUnk_EA4;
    /* 0EA8 */ s32 mUnk_EA8;
    /* 0EAC */ s32 mUnk_EAC;
    /* 0EB0 */ u8 mUnk_EB0[8];
    /* 0EB8 */ bool mShowCharacters;
    /* 0EB9 */ bool mUnk_EB9;
    /* 0EBA */ u8 mUnk_EBA[0x14];
    /* 0ECE */ u8 mUnk_ECE;
    /* 0ECF */ bool mUnk_ECF;
    /* 0ED0 */ u8 mEditMessage;
    /* 0ED1 */ u8 mUnk_ED1[7];
    /* 0ED8 */ bool mUnk_ED8;
    /* 0ED9 */ u8 mUnk_ED9[7];
    /* 0EE0 */ ItemType mDetailItemType;
    /* 0EE4 */ u8 mDetailItemId;
    /* 0EE5 */ u8 mUnk_EE5;
    /* 0EE6 */ u8 mUnk_EE6[0x12C];
    /* 1012 */ u8 mPressedButton;
    /* 1013 */ bool mUnk_1013;
    /* 1014 */ u8 mUnk_1014[0xC];
    /* 1020 */ s32 mPreviousSubMenuId;
    /* 1024 */ s32 mPreviousMainMenuId;
    /* 1028 */ s32 mPreviousMode;
    /* 102C */ s32 mMode;
    /* 1030 */ u8 mUnk_1030[8];
    /* 1038 */ cFieldMenuMode *mSubMenu;
    /* 103C */ cFieldMenuMode *mMainMenu;
    /* 1040 */

    static MenuManager *GetInstance();

    cFieldMenuMode *GetMainMenu() {
        return mMainMenu;
    }

    cFieldMenuMode *GetSubMenu() {
        return mSubMenu;
    }

    cNtrBgVrmMngrA *GetMainBg() {
        return &mMainBg;
    }
    cNtrObjChrVrmMngrA *GetMainObj() {
        return &mMainObj;
    }
    cNtrPltRamMngr *GetMainBgPalette() {
        return &mMainBgPalette;
    }
    cNtrPltRamMngr *GetMainObjPalette() {
        return &mMainObjPalette;
    }
    MenuOam *GetMainOam() {
        return &mMainOam;
    }

    cNtrBgVrmMngrB *GetSubBg() {
        return &mSubBg;
    }

    cNtrObjChrVrmMngrB *GetSubObj() {
        return &mSubObj;
    }

    cNtrPltRamMngr *GetSubBgPalette() {
        return &mSubBgPalette;
    }

    cNtrPltRamMngr *GetSubObjPalette() {
        return &mSubObjPalette;
    }

    MenuOam *GetSubOam() {
        return &mSubOam;
    }

    void SetDetailItem(ItemType type, u8 id, u8 arg) {
        mDetailItemType = type;
        mDetailItemId   = id;
        mUnk_EE5        = arg;
    }

    void func_02060a70();
    void ReleaseMenus(bool sub, bool main);
    void LoadMenu(bool sub, s32 id);
    void Draw();
    void Update(fx32 step);
    void func_02061684(s32 arg);
    void func_02061738();
    s32 GetMode();
    s32 GetPreviousMode();
    void func_02061d60();
    void InitVram(u32 bg, u32 obj, u32 subBg, u32 subObj);
    void func_02061f24(s32 arg);
    s32 GetTownIndex(s32 mapType);
    void func_02061d24(u8 value);
    u8 func_02061d30();
    void SetMenuMessage(s32 id);
    void SetButtonState(u8 index, u8 enabled, u8 pressed);
    s32 GetButtonState(u8 index);
    void func_020617c8(s32 arg);
};
