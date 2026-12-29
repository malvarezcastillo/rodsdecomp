#pragma once

#include "System/cBuffer.hpp"
#include "Text/Font.hpp"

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
