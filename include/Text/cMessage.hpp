#pragma once

#include "types.h"

class cMessage {
public:
    /* 00 (vtable) */
    /* 04 */ const void *mData;
    /* 08 */ u16 *mText;
    /* 0C */ s32 mId;
    /* 10 */ u32 mSize;
    /* 14 */ u32 mPosition;
    /* 18 */ u16 mLength;
    /* 1A */ u16 mPageCount;
    /* 1C */ u8 mLineSpacing;
    /* 1E */ u16 mCapacity;
    /* 20 */ u8 mUnk_20[8];
    /* 28 */

    cMessage(s32 capacity);
    virtual ~cMessage();
    void SetData(const void *data);
    void SetMessage(s32 id, s32 page = 0);
    void Format(const char *format, ...);
    u16 GetChar(bool advance);
    u32 SetPosition(u32 position);
};
