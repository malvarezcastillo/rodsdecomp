#pragma once

#include "types.h"

class cMessage {
public:
    struct Header {
        /* 00 */ u32 mUnk_00;
        /* 04 */ u32 mUnk_04;
        /* 08 */ u32 mStride : 8;
        /* 08 */ u32 mCount : 24;
        /* 0C */ u32 mSize;
        /* 10 */
    };

    /* 00 (vtable) */
    /* 04 */ const Header *mData;
    /* 08 */ u16 *mText;
    /* 0C */ s32 mId;
    /* 10 */ u32 mSize;
    /* 14 */ u32 mPosition;
    /* 18 */ u16 mLength;
    /* 1A */ u16 mPageCount;
    /* 1C */ u8 mLineSpacing;
    /* 1E */ u16 mCapacity;
    /* 20 */ const char *mString;
    /* 24 */ s32 mNumber;
    /* 28 */

    explicit cMessage(s32 capacity);
    virtual ~cMessage();
    void SetData(const void *table);
    void SetMessage(s32 index, s32 page = 0);
    void Format(const char *format, ...);
    u16 GetChar(bool advance);
    u32 SetPosition(u32 position);
    s8 GetCenterOffset(s8 charWidth, s8 width) const;
};

extern "C" s32 DecodeUtf8(u16 *out, const char *src);
u32 Utf8Length(const char *src);
