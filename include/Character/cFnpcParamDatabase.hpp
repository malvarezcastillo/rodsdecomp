#pragma once

#include "types.h"

struct UnitStats;

class cFnpcParamDatabase {
public:
    struct Requirement {
        /* 00 */ u8 mStat;
        /* 01 */ u8 mValue;
        /* 02 */
    };

    struct Limit {
        /* 00 */ u8 mStat;
        /* 01 */ u8 mCap;
        /* 02 */ Requirement mRequirements[2];
        /* 06 */
    };

    struct Growth {
        /* 00 */ u8 mWeights[6];
        /* 06 */ Limit mLimits[3];
        /* 18 */
    };

    /* 00 (vtable) */
    /* 04 */ Growth mGrowth[25];
    /* 25C */

    cFnpcParamDatabase();
    virtual ~cFnpcParamDatabase();

    static cFnpcParamDatabase *GetInstance();
    void Load();
    void RaiseStats(UnitStats *stats, s32 group, s32 index);
};
