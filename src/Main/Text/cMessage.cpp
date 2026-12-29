#include "Text/cMessage.hpp"
#include "Character/cUnit.hpp"
#include "Script/CAdvMessage.hpp"
#include "System/GameData.hpp"
#include "System/Memory.hpp"

#include <stdarg.h>
#include <stdio.h>

struct GuildData {
    /* 00 */ u8 mUnk_00[0x60];
    /* 60 */ char mName[1];
};

struct AdventureData {
    /* 00 */ u8 mUnk_00[0xC];
    /* 0C */ CAdvMessage *mMessage;
};

struct MessageCharacter {
    /* 000 */ u8 mUnk_00[0x484];
    /* 484 */ char mName[1];
};

struct MessageCharacters {
    /* 00 */ u8 mUnk_00[0x14];
    /* 14 */ MessageCharacter *mCharacters[32];

    MessageCharacter *Get(u8 index) {
        if (index != 0xff) {
            return mCharacters[index];
        }
        return NULL;
    }
};

extern "C" GuildData *func_020a3360();
extern "C" AdventureData *func_020861a8();
extern MessageCharacters *data_020ddb08;

cMessage::cMessage(s32 capacity) {
    mText = new(0, NULL, 0) u16[capacity];
    this->SetData(NULL);
    mLength      = 0;
    mPageCount   = 0;
    mLineSpacing = 0;
    mCapacity    = capacity;
    mString      = NULL;
    mNumber      = 0;
}

cMessage::~cMessage() {
    if (mText) {
        delete[] mText;
        mText = NULL;
    }
    this->SetData(NULL);
    mLength      = 0;
    mPageCount   = 0;
    mLineSpacing = 0;
}

void cMessage::SetData(const void *table) {
    mData = (const Header *) table;
    mId   = -1;
    mSize = mPosition = 0;
}

static inline void AppendUtf8(u16 *&dst, u16 &ch, const char *src, bool copy, u32 &length) {
    for (;;) {
        src += DecodeUtf8(&ch, src);
        if (!ch) {
            break;
        }
        if (copy) {
            *dst++ = ch;
        }
        ++length;
    }
}

void cMessage::SetMessage(s32 index, s32 page) {
    u16 *dst           = mText;
    const u32 *offsets = (const u32 *) (mData + 1);
    u32 stride         = mData->mStride;
    u32 offsetIndex    = index * stride;
    const u32 *entry   = offsets + offsetIndex;
    u32 offset         = *entry;
    const u16 *src     = (const u16 *) ((const u8 *) mData + offset);
    mId                = index;
    u32 end            = offsetIndex + 1 < mData->mCount * stride ? entry[1] : mData->mSize;
    mSize              = end - offset;
    mPosition          = 0;
    mLength            = 0;
    mPageCount         = 0;

    bool copy = false;
    if (page == 0) {
        copy = true;
    }
    u32 current = 0;
    u32 length  = 0;
    u32 i       = 0;
    for (;;) {
        bool newPage = false;
        u16 ch       = src[i++];
        if (!ch) {
            if (copy) {
                *dst = ch;
            }
            if (page == current) {
                mLength = length;
            }
            break;
        }
        if (ch == '\n' || ch == 0xfffd) {
            if (copy) {
                *dst++ = '\n';
            }
            ++length;
        } else if (ch == 0xfffc) {
            if (copy) {
                *dst++ = ch;
            }
            ++length;
            newPage = true;
        } else if (ch == 0xfffb) {
            AppendUtf8(dst, ch, data_020ddb30->mUnits[0].mName, copy, length);
        } else if (ch == 0xfffa) {
            AppendUtf8(dst, ch, data_020ddb30->mUnits[1].mName, copy, length);
            ++length;
        } else if (ch == 0xfff9) {
            AppendUtf8(dst, ch, func_020a3360()->mName, copy, length);
            ++length;
        } else if (ch == 0xfff8) {
            MessageCharacter *character = data_020ddb08->Get(func_020861a8()->mMessage->mUnk_4D0);
            if (!character) {
                character = data_020ddb08->Get(0);
            }
            AppendUtf8(dst, ch, character->mName, copy, length);
            ++length;
        } else if (ch == 0xfff7) {
            if (mString) {
                AppendUtf8(dst, ch, mString, copy, length);
            }
        } else if (ch == 0xfff6) {
            char buffer[12];
            sprintf(buffer, "%d", mNumber);
            AppendUtf8(dst, ch, buffer, copy, length);
        } else {
            if (copy) {
                *dst++ = ch;
            }
            ++length;
        }
        if (newPage) {
            if (page == current) {
                mLength = length;
                copy    = false;
            }
            current++;
            if (page == current) {
                copy = true;
            }
            length = 0;
        }
    }
    if (length) {
        mPageCount = current + 1;
    } else {
        mPageCount = current;
    }
}

void cMessage::Format(const char *format, ...) {
    char buffer[256];
    u16 *dst;
    const char *src;
    va_list args;
    va_start(args, format);
    vsprintf(buffer, format, args);
    va_end(args);
    dst        = mText;
    src        = buffer;
    mId        = -1;
    mSize      = 0;
    mPosition  = 0;
    mLength    = 0;
    mPageCount = 1;
    for (;;) {
        u16 ch;
        src += DecodeUtf8(&ch, src);
        if (!ch) {
            *dst = 0;
            return;
        }
        switch (ch) {
        // The original dispatch still has a zero case after the terminator check.
            case 0:
                src = NULL;
                break;
            case '\r':
                break;
            default:
                *dst++ = ch;
                ++mLength;
                break;
        }
    }
}

u16 cMessage::GetChar(bool advance) {
    u16 ch = mText[mPosition];
    if (advance) {
        mPosition++;
    }
    return ch;
}

u32 cMessage::SetPosition(u32 position) {
    u32 old   = mPosition;
    mPosition = position;
    return old;
}

s32 DecodeUtf8(u16 *out, const char *src) {
    const u8 *bytes = (const u8 *) src;
    u16 ch          = bytes[0];
    int size        = 1;
    if (ch >= 0x80) {
        if (ch < 0xe0) {
            ch = ((ch & 0x1f) << 6) | (bytes[1] & 0x3f);
            size++;
        } else if (ch < 0xf0) {
            ch = ((ch & 0xf) << 12) | ((bytes[1] & 0x3f) << 6) | (bytes[2] & 0x3f);
            size += 2;
        }
    }
    if (out) {
        *out = ch;
    }
    return size;
}

u32 Utf8Length(const char *src) {
    u32 length = 0;
    for (;;) {
        u16 ch;
        src += DecodeUtf8(&ch, src);
        if (!ch) {
            break;
        }
        ++length;
    }
    return length;
}

s8 cMessage::GetCenterOffset(s8 charWidth, s8 width) const {
    if (!mLength || !charWidth || !width) {
        return 0;
    }
    s16 pairs = mLength / 2;
    s16 odd   = mLength % 2;
    s8 offset = width - charWidth;
    offset /= 2;
    offset -= charWidth * pairs;
    offset -= (charWidth / 2) * odd;
    return offset;
}
