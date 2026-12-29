#pragma once

#include "Graphics/cNtrVrm.hpp"
#include "Menu/MenuFace.hpp"
#include "Menu/MenuMotion.hpp"
#include "Menu/cFieldMenuMode.hpp"
#include "Text/cMessage.hpp"

class cFieldMenu : public cFieldMenuMode {
    struct Face : MenuFace {};

public:
    struct StatusPalette : MenuStatusPalette {};

    /* 0020 */ cFieldMenu *mSelf;
    /* 0024 */ cNtrObjChrVrmBlk mBarChars;
    /* 0048 */ u8 mBars[4][0x500];
    /* 1448 */ cNtrObjChrVrmBlk mGaugeChars;
    /* 146C */ cNtrPltRamBlk mGaugePalette;
    /* 148C */ MenuCells mGaugeCells;
    /* 14A4 */ MenuAnimations mGaugeAnimations;
    /* 14BC */ cNtrObjChrVrmBlk mStatusChars;
    /* 14E0 */ cNtrPltRamBlk mStatusPalette;
    /* 1500 */ MenuCells mStatusCells;
    /* 1518 */ MenuAnimations mStatusAnimations;
    /* 1530 */ cNtrObjChrVrmBlk mFaceChars;
    /* 1554 */ cNtrPltRamBlk mFacePalette;
    /* 1574 */ Face mFaces[3];
    /* 16A0 */ cNtrBgScrVrmBlk mBg0;
    /* 16CC */ cNtrBgScrVrmBlk mBg1;
    /* 16F8 */ cNtrBgScrVrmBlk mBg2;
    /* 1724 */ cNtrBgScrVrmBlk mBg3;
    /* 1750 */ cNtrBgChrVrmBlk mBgChars;
    /* 1774 */ cNtrBgChrVrmBlk mBlankTile;
    /* 1798 */ cNtrPltRamBlk mBgPalette;
    /* 17B8 */ cNtrPltRamBlk mTextPalette;
    /* 17D8 */ cNtrBgChrVrmBlk mTextChars;
    /* 17FC */ u8 mText[32 * 24 * 32];
    /* 77FC */ cMessage mMessage;
    /* 7824 */ cBuffer mBuffer;
    /* 7830 */ cNtrObjChrVrmBlk mLabelChars;
    /* 7854 */ cNtrPltRamBlk mLabelPalette;
    /* 7874 */ u8 mLabels[0x800];
    /* 8074 */ StatusPalette mPalettes[10];
    /* 81B4 */ bool mShowStatus;
    /* 81B5 */ bool mUnk_81B5;
    /* 81B6 */ u8 mUnk_81B6[10];
    /* 81C0 */ s32 mItemId;
    /* 81C4 */ u32 mZeny;
    /* 81C8 */ bool mShowParty;
    /* 81CA */ MenuFade mFade;
    /* 8214 */

    cFieldMenu();
    virtual ~cFieldMenu();
    virtual void Init();
    virtual void AllocateScreens();
    virtual void LoadGraphics();
    virtual void FreeGraphics();
    virtual void Release();
    virtual void VBlank(s32 arg);
    virtual s32 Update(fx32 step);
    virtual s32 Draw();
    virtual bool HitButton(MenuTouch *touch, u8 index);
    virtual bool CancelButton(MenuTouch *touch, u8 index);

    void InitGraphics();
    void DrawBar(u8 *tiles, u32 value, u32 max, u8 color, cNtrPltRamBlk *palette);
    void DrawNumber(s32 value, s16 x, s16 y, s32 color);
    void LoadPalette(cNtrPltRamBlk *block, const char *path);
    void DrawAttribute(void *tiles, u16 stride, u16 value, s16 bonus, s32 color, s32 bonusColor, u16 x, u16 y, s32 font,
                       bool zero);
    void DrawStat(void *tiles, u16 stride, s32 value, s16 bonus, s32 color, u16 x, u16 y, s32 font);
    void DrawIcons();
    void DrawStats();
    void DrawText();
    void ClearText();
    void LoadFaces();
    void UploadFace();
    void FreeFaces();
    void UpdatePalette(u8 index, u8 frame);
    bool IsFading();
};
