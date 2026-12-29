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
    /* 19 */ u8 mUnk_19;
    /* 1A */ u8 mPage;
    /* 1C */ u16 mUnk_1C;
    /* 1E */ bool mHasNextPage;
    /* 1F */ u8 mUnk_1F;
    /* 20 */

    cFieldMenuMode();
    virtual ~cFieldMenuMode();
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual void vfunc_10();
    virtual void vfunc_14();
    virtual void vfunc_18();
    virtual void vfunc_1C();
    virtual void vfunc_20(s32 arg);
    virtual s32 vfunc_24();
    virtual s32 vfunc_28();
    virtual s32 vfunc_2C(fx32 step);
    virtual s32 vfunc_30();
    virtual void vfunc_34();
    virtual void vfunc_38();
    virtual void vfunc_3C();
    virtual void vfunc_40();
    virtual void vfunc_44();
    virtual void vfunc_48();
    virtual void vfunc_4C();
    virtual void vfunc_50();
    virtual void vfunc_54(bool printing);
    virtual void vfunc_58();
    virtual u8 vfunc_5C(MenuTouch *touch, u8 result);
    virtual bool vfunc_60(MenuTouch *touch, u8 index);
    virtual bool vfunc_64(MenuTouch *touch, u8 index);
    virtual s32 vfunc_68(s32 id, s32 arg, s16 *values, u16 count);
    virtual void vfunc_6C();

    s32 UpdateFieldMenu(s32 id) {
        switch (mState) {
            case 0:
                this->vfunc_08();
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
