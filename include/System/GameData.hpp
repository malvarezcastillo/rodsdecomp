#pragma once

#include "types.h"

class CFlag;
class cUnit;

struct GameData {
    /* 00 */ u8 mUnk_00[0x20];
    /* 20 */ s32 mLanguage;
    /* 24 */ s32 mUnk_24;
    /* 28 */ s32 mTextSpeed;
    /* 2C */ s32 mUnk_2C;
    /* 30 */ CFlag *mFlags;
    /* 34 */ s32 mProgress;
    /* 38 */ s8 mMapType;
    /* 39 */ u8 mMapNo;
    /* 3A */ u8 mUnk_3A;
    /* 3B */ u8 mUnk_3B[0x29];
    /* 64 */ char mScript[64];
    /* A4 */ u8 mUnk_A4[0x40];
    /* E4 */ CFlag *mUnk_E4;
    /* E8 */ u8 mUnk_E8[4];
    /* EC */ cUnit *mUnits;
    /* F0 */ u8 mUnk_F0;
    /* F1 */ s8 mUnk_F1;
    /* F2 */ s8 mUnk_F2;
    /* F3 ... */

    const char *GetLanguageSuffix(s32 language);
    const char *GetLocalizedPath(const char *name, s32 directory);
    void InitFlags();
};

extern GameData *data_020ddb30;
