#include "Script/CFlag.hpp"
#include "System/Memory.hpp"

#include <string.h>

#pragma thumb on

CFlag::CFlag(s32 count, s32 heap) {
    mBitCount = (count + 31) / 32 * 32;
    mWords    = new(heap, NULL, 0) u32[mBitCount / 32];
    ClearAll();
}

CFlag::~CFlag() {
    if (mWords) {
        delete[] mWords;
        mWords = NULL;
    }
}

void CFlag::SetRange(s32 start, s32 count, bool value) {
    s32 bits = start & 31;
    if (bits) {
        bits = 32 - bits;
        if (bits > count) {
            bits = count;
        }
        SetPartial(start, bits, value);
        start += bits;
        count -= bits;
    }
    s32 words = count / 32;
    memset(&mWords[start / 32], value ? -1 : 0, words * sizeof(u32));
    bits = count & 31;
    if (bits) {
        count &= ~31;
        s32 tailStart = start + count;
        SetPartial(tailStart, bits, value);
    }
}
