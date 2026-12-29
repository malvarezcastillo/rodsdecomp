#pragma once

#include "types.h"

class CFlag;
class cUnit;

struct GameData {
    /* 00 */ u8 mUnk_00[0x20];
    /* 20 */ s32 mLanguage;
    /* 24 */ u8 mUnk_24[0xC];
    /* 30 */ CFlag *mFlags;
    /* 34 */ s32 mProgress;
    /* 38 */ s8 mUnk_38;
    /* 39 */ u8 mUnk_39[0xB3];
    /* EC */ cUnit *mUnits;
    /* F0 ... */

    const char *GetLanguageSuffix(s32 language);
    const char *GetLocalizedPath(const char *name, s32 directory);
};

extern GameData *data_020ddb30;
