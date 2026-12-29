#pragma once

#include "types.h"

class cCondition {
public:
    struct Entry {
        /* 00 */ s32 mId;
        /* 04 */ fx32 mDuration;
        /* 08 */ fx32 mTimer;
        /* 0C */ u8 mValue;
        /* 0D */ u8 mValue2;
        /* 10 */ Entry *mNext;
        /* 14 */ s32 mState;
        /* 18 */
    };

    struct SavedEntry {
        /* 00 */ s32 mId;
        /* 04 */ fx32 mDuration;
        /* 08 */ u8 mValue;
        /* 09 */ u8 mValue2;
        /* 0C */
    };

    struct Effect {
        /* 00 */ s32 mCondition;
        /* 04 */ u8 mId;
        /* 08 */
    };

    /* 00 (vtable) */
    /* 04 */ Entry *mAilments;
    /* 08 */ Entry *mModifiers;
    /* 0C */ bool mActive[53];
    /* 44 */ s32 mPending;
    /* 48 */ bool mEffectActive;
    /* 4C */ s32 mPrevious;
    /* 50 */ s32 mCurrent;
    /* 54 */ s32 mUnk_54;
    /* 58 */ u16 mFromColor;
    /* 5A */ u16 mColor;
    /* 5C */ u16 mToColor;
    /* 60 */ fx32 mColorTimer;
    /* 64 */ u8 mOwner;
    /* 68 */ Effect mEffects[4];
    /* 88 */

    cCondition();
    virtual ~cCondition();

    void Init();
    void Free();
    void ClearAilments();
    void ClearModifiers();
    bool Add(s32 id, fx32 duration, u8 value, u8 value2);
    bool RequestRemoval(s32 id);
    bool Remove(s32 id);
    void Update(fx32 elapsed);
    u16 GetColor(s32 id);
    bool HasAilments();
    bool HasAny();
    s32 LastAilment();
    s32 GetReplacedAilment();
    void RefreshStats();
    void UpdateEntries(fx32 elapsed);
    void UpdateAilments(fx32 elapsed);
    void UpdateModifiers(fx32 elapsed);
    u8 CountAilments();
    void SetEffect(s32 condition, u8 id);
    u8 GetEffect(s32 condition);
    u8 GetValue(s32 id);
    u8 GetValue2(s32 id);
    u8 CopyTo(SavedEntry *output, u8 limit);

    bool IsActive(s32 id) {
        return mActive[id];
    }

    Entry *GetList(s32 id) {
        return id >= 1 && id <= 10 ? mAilments : mModifiers;
    }

    bool HasExclusive() {
        return (mActive[7] | mActive[8] | mActive[9] | mActive[10]) != 0;
    }
};
