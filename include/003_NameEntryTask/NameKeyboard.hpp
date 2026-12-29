#pragma once

#include "Graphics/cG2DCellAnim.hpp"
#include "Graphics/cNtrVrm.hpp"
#include "Menu/MenuOam.hpp"
#include "Menu/NameEntryTouch.hpp"
#include "Text/cMessage.hpp"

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
