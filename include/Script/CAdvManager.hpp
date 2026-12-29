#pragma once

#include "Script/CAdvMessage.hpp"

class CAdvPrimitive;
class CAdvScript;

class CAdvManager {
public:
    /* 00 (vtable) */
    /* 04 */ fx32 mUnk_04;
    /* 08 */ s32 mUnk_08;
    /* 0C */ CAdvMessage *mMessage;
    /* 10 */ CAdvPrimitive *mPrimitive;
    /* 14 */ CAdvScript *mScript;
    /* 18 */ char mScriptFile[64];
    /* 58 */

    CAdvManager();
    virtual ~CAdvManager();
    static CAdvManager *GetInstance();
    void Init();
    void Update();
};
