#pragma once

#include "System/Touch.hpp"

class cMessage;

class cFieldMenuMode {
public:
    /* 00 (vtable) */
    /* 04 */ cFieldMenuMode *mUnk_04;
    /* 08 */ s32 mState;
    /* 0C */ s32 mMenuId;
    /* 10 */ s32 mNextMenuId;
    /* 14 */ bool mRedraw;
    /* 15 */ bool mPrinting;
    /* 16 */ u8 mCharsShown;
    /* 17 */ u8 mCharDelay;
    /* 18 */ u8 mCharTimer;
    /* 19 */ u8 mDrawStrokes;
    /* 1A */ u8 mPage;
    /* 1C */ u16 mUnk_1C;
    /* 1E */ bool mHasNextPage;
    /* 1F */ u8 mMessageOpen;
    /* 20 */

    cFieldMenuMode();
    virtual ~cFieldMenuMode();
    virtual void Init();
    virtual void AllocateScreens();
    virtual void LoadGraphics();
    virtual void vfunc_14();
    virtual void FreeGraphics();
    virtual void Release();
    virtual void VBlank(s32 arg);
    virtual s32 vfunc_24();
    virtual s32 vfunc_28();
    virtual s32 Update(fx32 step);
    virtual s32 Draw();
    virtual void vfunc_34();
    virtual void vfunc_38();
    virtual void vfunc_3C();
    virtual void vfunc_40();
    virtual void Open();
    virtual void Close();
    virtual void FinishText();
    virtual void ShowNextPage();
    virtual void SetPrinting(bool printing);
    virtual void ResetButtons();
    virtual u8 HandleTouch(MenuTouch *touch, u8 result);
    virtual bool HitButton(MenuTouch *touch, u8 index);
    virtual bool CancelButton(MenuTouch *touch, u8 index);
    virtual s32 DrawStroke(s32 id, s32 arg, s16 *values, u16 count);
    virtual void ClearAllText();

    s32 UpdateFieldMenu(s32 id) {
        switch (mState) {
            case 0:
                this->Init();
                break;
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
                break;
            case 7:
                mState = 8;
                break;
            case 8:
                return 60;
        }
        return id;
    }

    u16 DrawString(void *tiles, u16 stride, s32 color, const char *text, u16 x, u16 y, s32 font, u8 spacing);
    void ResetText();
    void DrawShortMessage(void *tiles, u16 stride, s32 color, cMessage *message, bool partial, u16 x, u16 y, s32 font,
                          u8 spacing);
    void DrawShortMessage(void *tiles, u16 stride, s32 color, cMessage *message, u16 x, u16 y, s32 font, u8 spacing);
    u16 DrawMessage(void *tiles, u16 stride, s32 color, cMessage *message, bool partial, u16 x, u16 y, s32 font, u8 spacing);
    u16 DrawMessage(void *tiles, u16 stride, s32 color, cMessage *message, bool partial, u16 x, u16 y, u16 right, u16 bottom,
                    s32 font, u8 spacing);
    void SetCharDelay(u8 delay);
    u8 GetCharDelay();
    u8 GetCharTimer();
    bool AdvanceText(cMessage *message, bool enabled);
    void StartText(u8 delay);
};
