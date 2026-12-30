#pragma once

#include "types.h"

class cCondition {
public:
    // The modifiers are named after the skill that starts them, the last four after their effect.
    enum Id {
        POISON = 1,
        SILENCE,
        BLIND,
        CURSE,
        CONFUSION,
        UNDEAD,
        PETRIFY,
        FREEZE,
        STUN,
        SLEEP,
        ANKLE_SNARE,
        GRIMTOOTH,
        NOVICE_ATTACK,
        ONE_HAND_QUICKEN,
        TWO_HAND_QUICKEN,
        CRAZY_UPROAR,
        PROVOKE,
        IMPROVE_CONCENTRATION,
        INCREASE_AGILITY,
        IMPOSITIO_MANUS,
        BLESSING,
        REVERSED_BLESSING,
        RUNNING,
        QUAGMIRE,
        ANGELUS,
        GLORIA,
        ADRENALINE_RUSH,
        FULL_ADRENALINE_RUSH,
        OVER_THRUST,
        MAGNIFICAT,
        STEALTH,
        ENERGY_COAT,
        LEX_AETERNA,
        KYRIE_ELEISON,
        MAXIMIZE_POWER,
        CELESTIAL_HEAT,
        CELESTIAL_WRATH,
        SOLAR_PROTECTION,
        LUNAR_PROTECTION,
        STELLAR_PROTECTION,
        DARK_BREATH,
        SHADOW_QUICKEN,
        SPIRITUAL_PROTECTION,
        SPIRITUAL_WRATH,
        WEAPON_ELEMENT,
        SAFETY_WALL,
        PNEUMA,
        AUTO_COUNTER,
        ATTACK_SPEED_UP,
        SPEED_UP,
        ATTACK_UP,
        MAGIC_ATTACK_UP,
        COUNT,

        FIRST_AILMENT  = POISON,
        LAST_AILMENT   = SLEEP,
        FIRST_MODIFIER = ANKLE_SNARE
    };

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
    /* 0C */ bool mActive[COUNT];
    /* 44 */ s32 mPending;
    /* 48 */ bool mEffectActive;
    /* 4C */ s32 mPrevious;
    /* 50 */ s32 mCurrent;
    /* 54 */ s32 mShownAilment;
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
        return id >= FIRST_AILMENT && id <= LAST_AILMENT ? mAilments : mModifiers;
    }

    bool HasExclusive() {
        return (mActive[PETRIFY] | mActive[FREEZE] | mActive[STUN] | mActive[SLEEP]) != 0;
    }
};
