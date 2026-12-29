#pragma once

#include "Graphics/cG2DCellAnim.hpp"
#include "Graphics/cNtrVrm.hpp"
#include "Menu/MenuOam.hpp"
#include "System/Touch.hpp"
#include "Text/cMessage.hpp"

class NameEntryTouch {
public:
    /* 00 */ MenuTouch mTouch;
    /* 0C */ MenuTouch mPrevious;
    /* 18 */ u16 mX;
    /* 1A */ u16 mY;
    /* 1C */ u16 mWidth;
    /* 1E */ u16 mHeight;
    /* 20 */ u16 mButton;
    /* 24 */

    void Read() {
        mPrevious.flags     = mTouch.flags;
        mPrevious.x         = mTouch.x;
        mPrevious.y         = mTouch.y;
        mPrevious.previousX = mTouch.previousX;
        mPrevious.previousY = mTouch.previousY;
        GetTouch(&mTouch);
    }
    void Reset() {
        mX = mY = mWidth = mHeight = 0;
        mButton                    = 0xFFFF;
    }

    NameEntryTouch() {
        Read();
        Reset();
    }
};

class NameKeyboard {
public:
    /* 000 */ cNtrObjChrVrmBlk mChars;
    /* 024 */ cNtrPltRamBlk mPalette;
    /* 044 */ MenuCells mCells;
    /* 05C */ MenuAnimations mAnimations;
    /* 074 */ cG2DCellAnim mAnimation;
    /* 0E0 */ cMessage mMessage;
    /* 108 */ cBuffer mBuffer;
    /* 114 */ NameEntryTouch mTouch;
    /* 138 */ char *mOutput;
    /* 13C */ u8 mCapacity;
    /* 13D */ char mText[48];
    /* 16D */ u8 mLength;
    /* 16E */ u8 mCursor;
    /* 16F */ u8 mPage;
    /* 170 */ u16 mTimer;
    /* 172 */ u16 mCursorX;
    /* 174 */ bool mDone;
    /* 178 */

    NameKeyboard(char *out, u8 capacity, const char *initial);
    ~NameKeyboard();
    void Reset();
    void Load();
    void Update(fx32 step);
    void DrawText(void *tiles);
    void DrawObjects();
};
