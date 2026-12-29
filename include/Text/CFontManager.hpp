#pragma once

#include "System/cBuffer.hpp"

class Font {
public:
    /* 00 */ const u8 *mData;
    /* 04 */

    Font() :
        mData(0) {}
    void SetData(const u8 *data);
};

class CFontManager {
public:
    /* 00 (vtable) */
    /* 04 */ cBuffer mBuffers[3];
    /* 28 */ Font mFonts[3];
    /* 34 */

    CFontManager();
    virtual ~CFontManager();

    static CFontManager *GetInstance();
    void Load();
};
