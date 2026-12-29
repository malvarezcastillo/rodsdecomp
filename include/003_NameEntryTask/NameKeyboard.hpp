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
        mX      = 0;
        mY      = 0;
        mWidth  = 0;
        mHeight = 0;
        mButton = 0xFFFF;
    }

    bool Inside(u16 x, u16 y, u16 width, u16 height) const {
        if (mTouch.x >= x && mTouch.x <= x + width && mTouch.y >= y && mTouch.y <= y + height) {
            return true;
        }
        return false;
    }
    bool Pressed(u16 x, u16 y, u16 width, u16 height) const {
        bool down = (mTouch.flags & MenuTouch::Down) != 0;
        if (down) {
            down = (mPrevious.flags & MenuTouch::Down) == 0;
        }
        if (down) {
            down = Inside(x, y, width, height);
        }
        return down;
    }
    void Select(u16 x, u16 y, u16 width, u16 height, u16 button) {
        mX      = x;
        mY      = y;
        mWidth  = width;
        mHeight = height;
        mButton = button;
    }
    void Check(u16 x, u16 y, u16 width, u16 height, u16 button) {
        if (Pressed(x, y, width, height)) {
            Select(x, y, width, height, button);
        }
    }
    bool InButton(u16 x, u16 y, u16 width, u16 height, u32 flag) const {
        bool active = flag != 0;
        if (active) {
            active = Inside(x, y, width, height);
        }
        return active;
    }
    bool Released() const {
        return InButton(mX, mY, mWidth, mHeight, mTouch.flags & MenuTouch::Released);
    }
    bool Held() const {
        return InButton(mX, mY, mWidth, mHeight, mTouch.flags & MenuTouch::Down);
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
    void HandleTouch();
    bool HasText();
    void Insert(u16 index);
    void MoveLeft();
    void MoveRight();
    void Backspace();
    void Delete();
    void ToggleSmall();
    void ToggleVoicing();
    void ToggleSemiVoicing();
    void DrawText(void *tiles);
    void DrawObjects();
    void Accept();
    void Unload();
};
