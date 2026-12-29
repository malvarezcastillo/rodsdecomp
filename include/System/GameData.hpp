#pragma once

#include "types.h"

struct GameData {
    /* 00 */ u8 mUnk_00[0x20];
    /* 20 */ s32 mLanguage;
    /* 24 ... */

    const char *GetLanguageSuffix(s32 language);
};

extern GameData *data_020ddb30;
