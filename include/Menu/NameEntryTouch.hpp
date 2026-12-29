#pragma once

#include "System/Touch.hpp"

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
    u16 GetHeight() const {
        return mHeight;
    }
    s32 GetWidth() const {
        return mWidth;
    }
    u16 GetY() const {
        return mY;
    }
    u16 GetX() const {
        return mX;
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
