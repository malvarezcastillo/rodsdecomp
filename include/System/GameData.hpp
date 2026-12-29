#pragma once

#include "Character/cUnit.hpp"
#include "Graphics/CellFileCache.hpp"
#include "Graphics/cVecFx32.hpp"
#include "types.h"
#include <string.h>

class CFlag;
struct SaveData;

struct GameData {
    /* 00 */ CellFileCache mCellFiles;
    /* 08 */ CellPackCache mCellPacks;
    /* 10 */ s32 mMode;
    /* 14 */ s32 mUnk_14;
    /* 18 */ u8 mUnk_18;
    /* 19 */ bool mChangingTask;
    /* 1A */ u8 mUnk_1A[6];
    /* 20 */ s32 mLanguage;
    /* 24 */ s32 mOptions;
    /* 28 */ s32 mTextSpeed;
    /* 2C */ s32 mUnk_2C;
    /* 30 */ CFlag *mFlags;
    /* 34 */ s32 mProgress;
    /* 38 */ s8 mMapType;
    /* 39 */ u8 mMapNo;
    /* 3A */ s8 mUnk_3A;
    /* 3B */ u8 mUnk_3B[5];
    /* 40 */ VecFx32 mPartyPositions[3];
    /* 64 */ char mScript[64];
    /* A4 */ u8 mUnk_A4[0x40];
    /* E4 */ CFlag *mUnk_E4;
    /* E8 */ u8 mUnk_E8[4];
    /* EC */ cUnit *mUnits;
    /* F0 */ s8 mPartyIds[3];
    /* F3 */ u8 mUnk_F3[3];
    /* F6 */ u8 mMemo[16][28][8];
    /* EF6 */ u8 mUnk_EF6[0xB07];
    /* 19FD */ u8 mUnk_19FD;
    /* 19FE */ u8 mUnk_19FE[2];
    /* 1A00 */ SaveData *mSaveData;
    /* 1A04 */ s8 mFloor;
    /* 1A05 */ u8 mUnk_1A05[0x8C];
    /* 1A91 */ char mQuickMessages[12][36];
    /* 1C41 */ u8 mUnk_1C41[0x2F];
    /* 1C70 */ u8 mUnk_1C70;
    /* 1C71 */ u8 mUnk_1C71[0x37];
    /* 1CA8 */ cVecFx32 mCameraTarget;
    /* 1CB8 */ u8 mUnk_1CB8[0x4D];
    /* 1D05 */ u8 mMessageButtons[4];
    /* 1D09 ... */

    bool IsOptionEnabled(s32 mask) const {
        return (mOptions & mask) != 0;
    }
    void SetOption(s32 mask, bool enabled) {
        if (enabled) {
            mOptions |= mask;
        } else {
            mOptions &= ~mask;
        }
    }
    s32 GetTextSpeed() const {
        return mTextSpeed;
    }

    const char *GetLanguageSuffix(s32 language);
    const char *GetLocalizedPath(const char *name, s32 directory);
    const char *Get2DPath(const char *file);
    s16 GetTextCapacityMultiplier();
    void InitFlags();
    s32 func_02074208();
    s32 func_0207423c();
    void func_02076038(s32 value, s32 arg);
    cUnit *GetUnit(u8 id) {
        return &mUnits[id];
    }
    void SavePartyPositions();
    s32 LoadSaveData(const SaveData *save);
    void CopyPartyIds() {
        memcpy(mUnk_F3, mPartyIds, sizeof(mPartyIds));
    }
    void RestoreConditions(u8 id);
    void func_02074c2c(u8 value);
    u8 func_02074c38();
};

extern GameData *data_020ddb30;
