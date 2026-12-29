#pragma once

#include "Graphics/cG2DCellAnim.hpp"
#include "Graphics/cNtrPack.hpp"
#include "Graphics/cNtrVrm.hpp"
#include "Menu/MenuMotion.hpp"
#include "Menu/MenuOam.hpp"
#include "Menu/cFieldMenuMode.hpp"
#include "Text/cMessage.hpp"

class cFieldDetails : public cFieldMenuMode {
public:
    struct Face {
        /* 00 */ cNtrObjChrVrmBlk mChars;
        /* 24 */ cNtrPltRamBlk mPalette;
        /* 44 */ MenuCells mCells;
        /* 5C */ MenuAnimations mAnimations;
        /* 74 */ bool mLoaded;
        /* 78 */
    };

    struct StatusPalette : MenuStatusPalette {};
    struct StatusPalette : MenuStatusPalette {};

    /* 0020 */ cFieldDetails *mSelf;
    /* 0024 */ cNtrPltRamMngr mExtPalette;
    /* 0050 */ bool mShowBg3;
    /* 0051 */ bool mUnk_51;
    /* 0052 */ bool mUpdatePlanes;
    /* 0054 */ s32 mUnk_54;
    /* 0058 */ s32 mCardId;
    /* 005C */ s32 mSkillLevel;
    /* 0060 */ bool mCarried;
    /* 0064 */ cNtrBgChrVrmBlk mBgChars;
    /* 0088 */ cNtrPltRamBlk mBgPalette;
    /* 00A8 */ cNtrBgChrVrmBlk mCardChars;
    /* 00CC */ cNtrPltRamBlk mCardPalette;
    /* 00EC */ cNtrBgScrVrmBlk mBg0;
    /* 0118 */ cNtrBgScrVrmBlk mBg1;
    /* 0144 */ cNtrBgScrVrmBlk mBg2;
    /* 0170 */ cNtrBgScrVrmBlk mBg3;
    /* 019C */ cNtrBgChrVrmBlk mBlankTile;
    /* 01C0 */ cNtrBgChrVrmBlk mTextChars;
    /* 01E4 */ cNtrPltRamBlk mTextPalette;
    /* 0204 */ u8 mText[32 * 24 * 32];
    /* 6204 */ cNtrObjChrVrmBlk mGaugeChars;
    /* 6228 */ cNtrPltRamBlk mGaugePalette;
    /* 6248 */ MenuCells mGaugeCells;
    /* 6260 */ MenuAnimations mGaugeAnimations;
    /* 6278 */ cG2DCellAnim mGauge1;
    /* 62E4 */ cG2DCellAnim mGauge2;
    /* 6350 */ cNtrObjChrVrmBlk mItemChars;
    /* 6374 */ cNtrPltRamBlk mItemPalette;
    /* 6394 */ MenuCells mItemCells;
    /* 63AC */ MenuAnimations mItemAnimations;
    /* 63C4 */ cNtrPack mItemPack;
    /* 63F8 */ cNtrObjChrVrmBlk mIconChars;
    /* 641C */ cNtrPltRamBlk mIconPalette;
    /* 643C */ MenuCells mIconCells;
    /* 6454 */ MenuAnimations mIconAnimations;
    /* 646C */ u8 mIconSet;
    /* 6470 */ cMessage mConsumption;
    /* 6498 */ cBuffer mConsumptionBuffer;
    /* 64A4 */ cMessage mEquipment;
    /* 64CC */ cBuffer mEquipmentBuffer;
    /* 64D8 */ cMessage mSundries;
    /* 6500 */ cBuffer mSundriesBuffer;
    /* 650C */ cMessage mEvent;
    /* 6534 */ cBuffer mEventBuffer;
    /* 6540 */ cMessage mCard;
    /* 6568 */ cBuffer mCardBuffer;
    /* 6574 */ cMessage mSkill;
    /* 659C */ cBuffer mSkillBuffer;
    /* 65A8 */ Face mFaces[3];
    /* 6710 */ StatusPalette mPalettes[10];
    /* 6850 */ cNtrPltRamBlk mGrayPalette;
    /* 6870 */ MenuFade mFade;
    /* 68BC */

    cFieldDetails();
    virtual ~cFieldDetails();
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual void vfunc_10();
    virtual void vfunc_18();
    virtual void vfunc_1C();
    virtual void vfunc_20(s32 arg);
    virtual s32 vfunc_2C(fx32 step);
    virtual s32 vfunc_30();

    void InitGraphics();
    void LoadPalette(cNtrPltRamBlk *block, const char *path);
    void DrawIcons();
    void DrawStatus();
    void UpdatePalette(u8 index, u8 frame);
    void DrawText();
    void func_ov058_0215bfb0();
    void DrawConsumption();
    void DrawEquipment();
    void DrawSundries();
    void DrawEventItem();
    void DrawCard();
    void DrawShopItem();
    void DrawSkill();
    void DrawShortcutSkill();
    void DrawFaces();
    void ClearText();
    void ClearTiles(s32 x, s32 y, s32 width, s32 height);
    void Refresh();
    void LoadItemIcon();
    void LoadDetailIcon();
    void FreeItemIcon();
    void LoadCard(u8 id);
    void LoadStatusBackground();
    void LoadItemBackground();
    void LoadEquipmentBackground();
    void LoadCardBackground();
    void LoadSkillBackground();
    void LoadShortcutBackground();
    void SetSkillLevel(s32 level);
    void ShowCard(u8 id);
    void ResetCard();
    void ShowShortcut(bool item);
    void ShowSkill(s32 category);
    void LoadBackground(s32 category);
    void SetBackgroundMode(s32 category);
    void LoadCategory(s32 category);
    void LoadFaces();
    void FreeFaces();
    void UpdateSkillIcons(u8 set);
    u8 GetSkillIcon(u16 id);
    void AllocateIcons();
    void LoadIcons(s32 index);
    bool IsFading();
};
