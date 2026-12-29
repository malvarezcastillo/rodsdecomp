#pragma once

#include "Script/CAdvMessage.hpp"

class CAdvManager {
public:
    /* 00 (vtable) */
    /* 04 */ u8 mUnk_04[8];
    /* 0C */ CAdvMessage *mMessage;
    /* 10 */ u8 mUnk_10[0x48];
    /* 58 */

    virtual ~CAdvManager();
    static CAdvManager *GetInstance();
};
