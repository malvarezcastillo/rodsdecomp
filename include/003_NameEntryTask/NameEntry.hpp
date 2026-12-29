#pragma once

#include "003_NameEntryTask/NameKeyboard.hpp"

class NameEntry {
public:
    /* 0000 */ cNtrObjChrVrmBlk mObjChars;
    /* 0024 */ cNtrPltRamBlk mObjPalette;
    /* 0044 */ MenuCells mCells;
    /* 005C */ MenuAnimations mAnimations;
    /* 0074 */ cG2DCellAnim mAnimation;
    /* 00E0 */ cNtrBgScrVrmBlk mMainBg1;
    /* 010C */ cNtrBgScrVrmBlk mMainBg2;
    /* 0138 */ cNtrBgScrVrmBlk mMainBg3;
    /* 0164 */ cNtrBgChrVrmBlk mMainChars;
    /* 0188 */ cNtrPltRamBlk mMainPalette;
    /* 01A8 */ cMessage mMessage;
    /* 01D0 */ cBuffer mBuffer;
    /* 01DC */ cNtrPltRamBlk mMainTextPalette;
    /* 01FC */ cNtrBgChrVrmBlk mMainTextChars;
    /* 0220 */ cNtrPltRamBlk mSubTextPalette;
    /* 0240 */ cNtrBgChrVrmBlk mSubTextChars;
    /* 0264 */ u8 mText[32 * 24 * 32];
    /* 6264 */ cNtrBgScrVrmBlk mSubBg0;
    /* 6290 */ cNtrBgScrVrmBlk mSubBg1;
    /* 62BC */ cNtrBgScrVrmBlk mSubBg2;
    /* 62E8 */ cNtrBgScrVrmBlk mSubBg3;
    /* 6314 */ cNtrBgChrVrmBlk mSubChars;
    /* 6338 */ cNtrBgChrVrmBlk mSubChars2;
    /* 635C */ cNtrPltRamBlk mSubPalette;
    /* 637C */ cNtrObjChrVrmBlk mFaceChars;
    /* 63A0 */ cNtrPltRamBlk mFacePalette;
    /* 63C0 */ MenuCells mFaceCells;
    /* 63D8 */ MenuAnimations mFaceAnimations;
    /* 63F0 */ NameEntryTouch mTouch;
    /* 6414 */ NameKeyboard mKeyboard;
    /* 658C */ char *mOutput;
    /* 6590 */ u8 mCapacity;
    /* 6591 */ char mName[48];
    /* 65C1 */ u8 mType;
    /* 65C2 */ u8 mState;
    /* 65C3 */ u8 mUnk_65C3[17];
    /* 65D4 */

    NameEntry(char *out, u8 capacity, const char *initial, s32 type);
    ~NameEntry();
    void Init();
    void LoadMain();
    void LoadSub();
    void Update(fx32 step);
    void UpdateKeyboard();
    bool IsDuplicate();
    bool IsReserved();
    void UpdateConfirmation();
    void UpdateError();
    void LoadDialog(u8 state);
    void Draw(fx32 step);
    void DrawKeyboardText();
    void DrawKeyboardObjects();
    void DrawConfirmationText();
    void DrawConfirmationObjects();
    void DrawErrorText();
    void DrawErrorObjects();
    void DrawSub();
    void VBlank();
    void Accept();
    void Unload();
    void UnloadMain();
    void UnloadSub();
};
