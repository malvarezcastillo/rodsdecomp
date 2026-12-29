#pragma once

#include "types.h"

struct GameData {
    /* 00 */ u8 mUnk_00[0x20];
    /* 20 */ s32 mLanguage;
    /* 24 ... */

    const char *GetLanguageSuffix(s32 language);
    const char *GetLocalizedPath(const char *name, s32 directory);
};

extern GameData *data_020ddb30;
