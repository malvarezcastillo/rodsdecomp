#include "Text/CFontManager.hpp"
#include "System/GameData.hpp"
#include "System/Memory.hpp"

#pragma thumb on

static CFontManager *sInstance;
static const char *sFontNames[] = {"msgcmn.fnt", "font8x8.fnt", "font9x9.fnt"};

CFontManager::CFontManager() {}

CFontManager::~CFontManager() {
    for (s32 i = 0; i < 3; ++i) {
        mBuffers[i].Free();
    }
}

CFontManager *CFontManager::GetInstance() {
    if (sInstance == NULL) {
        sInstance = new(0, NULL, 0) CFontManager();
    }
    return sInstance;
}

void CFontManager::Load() {
    // Fake match: the original reads the global pointer again for each font path.
    GameData *volatile &game = data_020ddb30;
    for (s32 i = 0; i < 3; ++i) {
        if (game->mLanguage != 2 && i == 2) {
            continue;
        }
        if (i == 0) {
            mBuffers[i].func_02040528(game->GetLocalizedPath(sFontNames[i], 0), 0);
        } else {
            mBuffers[i].func_02040528(game->GetLocalizedPath(sFontNames[i], 1), 0);
        }
        mFonts[i].SetData(mBuffers[i].mData);
    }
}
