#pragma once

#include "Graphics/cG2DCellAnim.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Menu/cFieldMenuMode.hpp"

class cFieldButterfly : public cFieldMenuMode {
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
    /* 6204 */ cG2DCellAnim mUnk_6204[3];
    /* 6348 */ cG2DCellAnim mUnk_6348[3];
    /* 648C */ s32 mMap;
    /* 6490 */ s32 mSelection;
    /* 6494 */

    cFieldButterfly();
    virtual ~cFieldButterfly();
    virtual void Init();
    virtual void AllocateScreens();
    virtual void LoadGraphics();
    virtual void FreeGraphics();
    virtual void Release();
    virtual void VBlank(s32 arg);
    virtual s32 Update(fx32 step);
    virtual s32 Draw();

    void InitGraphics();
    void LoadPalette(cNtrPltRamBlk *block, const char *path);
    void func_ov061_0215b3a8();
    void DrawSprites();
    void ClearText();
};
