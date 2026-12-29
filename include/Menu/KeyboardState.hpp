#pragma once

#include "Graphics/cG2DCellAnim.hpp"
#include "Graphics/cNtrVrm.hpp"
#include "Menu/MenuOam.hpp"
#include "Menu/NameEntryTouch.hpp"
#include "System/GameData.hpp"
#include "Text/cMessage.hpp"

struct KeyboardState {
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
    /* 175 */ bool mChat;
    /* 178 */

    KeyboardState(char *out, u8 capacity, bool localized) :
        mMessage(localized ? 60 * data_020ddb30->GetTextCapacityMultiplier() : 60),
        mBuffer(0),
        mOutput(out),
        mCapacity(capacity) {}

    // A replacement message keeps the current keyboard page and the send button.
    enum ResetMode {
        NAME,
        MESSAGE,
        REPLACE
    };
    void ResetCursor(ResetMode mode, const char *text = NULL) {
        if (data_020ddb30->mLanguage == 1) {
            if (mode == REPLACE) {
                strcpy(mText, text);
            }
            mLength = strlen(mText);
            mCursor = mLength < mCapacity ? mLength + 1 : mCapacity;
            if (mode != REPLACE) {
                mPage = 2;
            }
            mTimer   = 0;
            mCursorX = 16 + (mCursor - 1) * 8;
            mTouch.Read();
            mDone = false;
            if (mode == MESSAGE) {
                mChat = false;
            }
        } else {
            if (mode == REPLACE) {
                strcpy(mText, text);
            }
            mLength = strlen(mText) / 3;
            mCursor = mLength < mCapacity ? mLength + 1 : mCapacity;
            if (mode != REPLACE) {
                mPage = 0;
            }
            mTimer   = 0;
            mCursorX = 16 + (mCursor - 1) * 16;
            mTouch.Read();
            mDone = false;
            if (mode == MESSAGE) {
                mChat = false;
            }
        }
    }
};
