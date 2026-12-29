#include "Character/cFnpcParamDatabase.hpp"
#include "Character/cUnit.hpp"
#include "System/Memory.hpp"
#include "System/Random.hpp"
#include "System/cBuffer.hpp"

#include <string.h>

#pragma thumb on

static cFnpcParamDatabase *sInstance;
static u8 sGroupSizes[] = {4, 3, 2, 3, 3, 3, 3, 3, 1};

cFnpcParamDatabase::cFnpcParamDatabase() {
    memset(mGrowth, 0, sizeof(mGrowth));
}

cFnpcParamDatabase::~cFnpcParamDatabase() {}

cFnpcParamDatabase *cFnpcParamDatabase::GetInstance() {
    if (sInstance == NULL) {
        sInstance = new(0, NULL, 0) cFnpcParamDatabase();
    }
    return sInstance;
}

void cFnpcParamDatabase::Load() {
    cBuffer buffer(0);
    buffer.Load("/script/dbs/fnpc.ldb", 0);
    memcpy(mGrowth, buffer.mData, sizeof(mGrowth));
    buffer.Free();
}

void cFnpcParamDatabase::RaiseStats(UnitStats *stats, s32 group, s32 index) {
    s32 offset = 0;
    for (s32 i = 0; i < group; ++i) {
        offset += sGroupSizes[i];
    }
    offset += index;
    Growth *growth = &mGrowth[offset];

    u8 strCap, vitCap, agiCap, intCap, dexCap, lukCap;
    strCap = 99;
    vitCap = 99;
    agiCap = 99;
    intCap = 99;
    dexCap = 99;
    lukCap = 99;
    for (s32 i = 0; i < 3; ++i) {
        if (growth->mLimits[i].mStat == 0) {
            break;
        }
        u8 *cap  = NULL;
        u8 value = growth->mLimits[i].mCap;
        switch (growth->mLimits[i].mStat) {
            case 1:
                cap = &strCap;
                break;
            case 2:
                cap = &vitCap;
                break;
            case 3:
                cap = &agiCap;
                break;
            case 4:
                cap = &intCap;
                break;
            case 5:
                cap = &dexCap;
                break;
            case 6:
                cap = &lukCap;
                break;
        }

        bool met[2] = {true, true};
        for (s32 j = 0; j < 2; ++j) {
            switch (growth->mLimits[i].mRequirements[j].mStat) {
                case 1:
                    if (growth->mLimits[i].mRequirements[j].mValue > stats->mStr) {
                        met[j] = false;
                    }
                    break;
                case 2:
                    if (growth->mLimits[i].mRequirements[j].mValue > stats->mVit) {
                        met[j] = false;
                    }
                    break;
                case 3:
                    if (growth->mLimits[i].mRequirements[j].mValue > stats->mAgi) {
                        met[j] = false;
                    }
                    break;
                case 4:
                    if (growth->mLimits[i].mRequirements[j].mValue > stats->mInt) {
                        met[j] = false;
                    }
                    break;
                case 5:
                    if (growth->mLimits[i].mRequirements[j].mValue > stats->mDex) {
                        met[j] = false;
                    }
                    break;
                case 6:
                    if (growth->mLimits[i].mRequirements[j].mValue > stats->mLuk) {
                        met[j] = false;
                    }
                    break;
            }
        }
        if (!met[0] || !met[1]) {
            *cap = value;
            break;
        }
    }

    s32 i;
    s32 points = 1;
    if (stats->mBaseLevel >= 45) {
        points = 2;
    }
    for (i = 0; i < points; ++i) {
        for (;;) {
            u8 roll = RandomInclusive(100);
            if (growth->mWeights[0] >= roll) {
                if (stats->mStr >= strCap) {
                    continue;
                }
                ++stats->mStr;
                break;
            }
            roll -= growth->mWeights[0];
            if (growth->mWeights[1] >= roll) {
                if (stats->mVit >= vitCap) {
                    continue;
                }
                ++stats->mVit;
                break;
            }
            roll -= growth->mWeights[1];
            if (growth->mWeights[2] >= roll) {
                if (stats->mAgi >= agiCap) {
                    continue;
                }
                ++stats->mAgi;
                break;
            }
            roll -= growth->mWeights[2];
            if (growth->mWeights[3] >= roll) {
                if (stats->mInt >= intCap) {
                    continue;
                }
                ++stats->mInt;
                break;
            }
            roll -= growth->mWeights[3];
            if (growth->mWeights[4] >= roll) {
                if (stats->mDex >= dexCap) {
                    continue;
                }
                ++stats->mDex;
                break;
            }
            roll -= growth->mWeights[4];
            if (growth->mWeights[5] >= roll) {
                if (stats->mLuk >= lukCap) {
                    continue;
                }
                ++stats->mLuk;
                break;
            }
            ++stats->mLuk;
            break;
        }
    }
}
