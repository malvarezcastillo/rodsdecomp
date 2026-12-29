#pragma once

#include "types.h"

#include <string.h>

class CFlag {
public:
    /* 00 (vtable) */
    /* 04 */ u32 *mWords;
    /* 08 */ s32 mBitCount;
    /* 0C */

    CFlag(s32 count, s32 heap);
    virtual ~CFlag();

    virtual void Set(s32 bit) {
        mWords[bit / 32] |= 1u << (bit % 32);
    }
    virtual void Clear(s32 bit) {
        mWords[bit / 32] &= ~(1u << (bit % 32));
    }
    virtual void Toggle(s32 bit) {
        mWords[bit / 32] ^= 1u << (bit % 32);
    }
    virtual bool Test(s32 bit) {
        return (mWords[bit / 32] & (1u << (bit % 32))) != 0;
    }
    virtual s32 GetBitCount() {
        return mBitCount;
    }
    virtual void ClearAll() {
        memset(mWords, 0, mBitCount / 32 * sizeof(u32));
    }
    virtual void SetRange(s32 start, s32 count, bool value);
    virtual void CopyFrom(const void *src) {
        memcpy(mWords, src, mBitCount / 32 * sizeof(u32));
    }
    virtual void CopyTo(void *dst) {
        memcpy(dst, mWords, mBitCount / 32 * sizeof(u32));
    }

private:
    void SetPartial(s32 start, s32 bits, bool value) {
        if (value) {
            for (s32 i = 0; i < bits; ++i) {
                Set(start + i);
            }
        } else {
            for (s32 i = 0; i < bits; ++i) {
                Clear(start + i);
            }
        }
    }
};
