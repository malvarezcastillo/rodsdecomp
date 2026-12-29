#pragma once

#include "Graphics/cG2DCellAnim.hpp"
#include "Graphics/cNtrVrm.hpp"
#include "Menu/MenuOam.hpp"
#include "Menu/cFieldMenuMode.hpp"
#include "Text/cMessage.hpp"

class cMainPassword : public cFieldMenuMode {
public:
    /* 0020 */ cMessage mMessage;
    /* 0048 */ cBuffer mMessageBuffer;
    /* 0054 */ s32 mUnk_54;
    /* 0058 */ cNtrPltRamBlk mTextPalette;
    /* 0078 */ cNtrBgChrVrmBlk mTextChars;
    /* 009C */ u8 mText[32 * 24 * 32];
    /* 609C */ cNtrObjChrVrmBlk mObjChars;
    /* 60C0 */ cNtrPltRamBlk mObjPalette;
    /* 60E0 */ MenuCells mCells;
    /* 60F8 */ MenuAnimations mAnimations;
    /* 6110 */ cNtrBgScrVrmBlk mBg0;
    /* 613C */ cNtrBgScrVrmBlk mBg1;
    /* 6168 */ cNtrBgScrVrmBlk mBg2;
    /* 6194 */ cNtrBgScrVrmBlk mBg3;
    /* 61C0 */ cNtrBgChrVrmBlk mBgChars[2];
    /* 6208 */ cNtrPltRamBlk mBgPalette;
    /* 6228 */ cG2DCellAnim mIcon;
    /* 6294 */ MenuPalette mPalette;
    /* 62AC */ u8 mUnk_62AC[8];
    /* 62B4 */ s32 mStep;
    /* 62B8 */ s32 mPressed;
    /* 62BC */ s32 mSelection;
    /* 62C0 */ s32 mItemId;
    /* 62C4 */ char mPassword[3][8][8];
    /* 6384 */

    cMainPassword();
    virtual ~cMainPassword();
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual void vfunc_10();
    virtual void vfunc_18();
    virtual void vfunc_1C();
    virtual void vfunc_20(s32 arg);
    virtual s32 vfunc_2C(fx32 step);
    virtual s32 vfunc_30();

    virtual u8 vfunc_5C(MenuTouch *touch, u8 result);
    virtual bool vfunc_60(MenuTouch *touch, u8 index);

    void InitGraphics();
    void LoadPalette(cNtrPltRamBlk *block, const char *path);
    void DrawText();
    void DrawButtons();
    void ClearText();
};
