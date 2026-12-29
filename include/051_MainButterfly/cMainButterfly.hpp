#pragma once

#include "Graphics/cG2DCellAnim.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Menu/cFieldMenuMode.hpp"

class cMainButterfly : public cFieldMenuMode {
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
    /* 61C0 */ cNtrBgChrVrmBlk mBgChars;
    /* 61E4 */ cNtrPltRamBlk mBgPalette;
    /* 6204 */ cG2DCellAnim mIcon;
    /* 6270 */ MenuPalette mPalette;
    /* 6288 */ u8 mUnk_6288[8];
    /* 6290 */ s32 mStep;
    /* 6294 */ s32 mPressed;
    /* 6298 */ s32 mDestination;
    /* 629C */ s32 mMap;
    /* 62A0 */

    cMainButterfly();
    virtual ~cMainButterfly();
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
