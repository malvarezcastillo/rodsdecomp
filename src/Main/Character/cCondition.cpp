#include "Character/cCondition.hpp"
#include "Character/cAction.hpp"
#include "Character/cChrParam.hpp"
#include "Effect/EffectManager.hpp"
#include "Menu/MenuManager.hpp"
#include "Menu/cFieldMenuMode.hpp"
#include "Network/Network.hpp"
#include "Skill/SkillManager.hpp"
#include "System/GameData.hpp"
#include "System/Memory.hpp"

#pragma thumb on

static const fx32 COLOR_TIME = FX32_CONST(60);

cCondition::cCondition() {
    Init();
}

cCondition::~cCondition() {
    Free();
}

void cCondition::Init() {
    mAilments  = NULL;
    mModifiers = NULL;
    for (s32 i = 0; i < COUNT; i++) {
        mActive[i] = 0;
    }
    mPending      = 0;
    mPrevious     = 0;
    mCurrent      = 0;
    mShownAilment = 0;
    mFromColor    = 0;
    mColor        = 0;
    mToColor      = 0;
    mColorTimer   = 0;
    mEffectActive = false;
    for (s32 i = 0; i < 4; i++) {
        mEffects[i].mCondition = 0;
        mEffects[i].mId        = 0xff;
    }
}

void cCondition::Free() {
    ClearAilments();
    ClearModifiers();
}

void cCondition::ClearAilments() {
    Entry *entry = mAilments;
    while (entry) {
        Entry *old = entry;
        entry      = entry->mNext;
        if (old) {
            delete old;
        }
    }
    mAilments = NULL;
    for (s32 i = 0; i < 11; i++) {
        mActive[i] = 0;
    }
    mPending      = 0;
    mPrevious     = 0;
    mCurrent      = 0;
    mShownAilment = 0;
    mFromColor    = 0;
    mColor        = 0;
    mToColor      = 0;
    mColorTimer   = 0;
    for (s32 i = 0; i < 4; i++) {
        if (mEffects[i].mId != 0xff) {
            EffectManager *manager = EffectManager::GetInstance();
            manager->RemoveEffect(mEffects[i].mId);
        }
        mEffects[i].mCondition = 0;
        mEffects[i].mId        = 0xff;
    }
}

void cCondition::ClearModifiers() {
    Entry *entry = mModifiers;
    while (entry) {
        Entry *old = entry;
        entry      = entry->mNext;
        if (old) {
            delete old;
        }
    }
    mModifiers = NULL;
}

static inline s32 LocalId() {
    s32 id = 0;
    if (Multiplayer::GetInstance()) {
        id = Multiplayer::GetInstance()->GetLocalId();
    }
    return id;
}

bool cCondition::Add(s32 id, fx32 duration, u8 value, u8 value2) {
    if (HasExclusive()) {
        return false;
    }
    if (id >= PETRIFY && id <= SLEEP) {
        ClearAilments();
    }
    Entry *last = GetList(id);
    if (mActive[id]) {
        while (last) {
            if (last->mId == id) {
                last->mDuration = duration;
                last->mValue    = value;
                last->mValue2   = value2;
                last->mState    = 0;
                if (id >= FIRST_AILMENT && id <= LAST_AILMENT) {
                    mColorTimer   = COLOR_TIME;
                    mPrevious     = 0;
                    mCurrent      = id;
                    mShownAilment = id;
                }
                return true;
            }
            last = last->mNext;
        }
    } else if (last) {
        Entry *next;
        while ((next = last->mNext) != NULL) {
            last = next;
        }
    }
    Entry *entry     = new(1, NULL, 0) Entry;
    entry->mId       = id;
    entry->mValue    = value;
    entry->mValue2   = value2;
    entry->mDuration = duration;
    entry->mTimer    = 0;
    if (!last) {
        if (id >= FIRST_AILMENT && id <= LAST_AILMENT) {
            mAilments    = entry;
            entry->mNext = NULL;
        } else {
            mModifiers   = entry;
            entry->mNext = NULL;
        }
    } else {
        last->mNext  = entry;
        entry->mNext = NULL;
    }
    // Fake match: without the cast, the compiler keeps the address of the array across calls.
    mActive[(u32) id] = true;
    if (id >= FIRST_AILMENT && id <= LAST_AILMENT) {
        mColorTimer   = COLOR_TIME;
        mPrevious     = 0;
        mCurrent      = id;
        mShownAilment = id;
    }
    entry->mState = 0;
    if (id <= 10 && CountAilments() > 4) {
        cCell3DCharacter *character = static_cast<cCell3DCharacter *>(gCharacterManager->GetCharacter(mOwner));
        if (character) {
            character->ClearEffect();
        }
        Remove(GetReplacedAilment());
    }
    if (id == 3 && LocalId() == mOwner) {
        gGameData->ChangeCameraDistance(100, 0);
    }
    return true;
}

bool cCondition::RequestRemoval(s32 id) {
    Entry *entry = GetList(id);
    if (IsActive(id)) {
        if (entry->mId == id) {
            entry->mState = 2;
            mPending      = id;
            return true;
        }
        while ((entry = entry->mNext) != NULL) {
            if (entry->mId == id) {
                entry->mState = 2;
                mPending      = id;
                return true;
            }
        }
    }
    return false;
}

bool cCondition::Remove(s32 id) {
    Entry *entry = GetList(id);
    if (IsActive(id)) {
        u8 effect = GetEffect(mPending);
        if (effect != 0xff) {
            EffectManager::GetInstance()->RemoveEffect(effect);
            SetEffect(mCurrent, 0xff);
        }
        cCell3DCharacter *character = static_cast<cCell3DCharacter *>(gCharacterManager->GetCharacter(mOwner));
        if (character && (id == 2 || id == 5)) {
            character->ClearEffect();
        }
        if (entry->mId == id) {
            mActive[(u32) id] = false;
            if (id >= FIRST_AILMENT && id <= LAST_AILMENT) {
                if (mAilments->mNext) {
                    Entry *old = mAilments;
                    mAilments  = mAilments->mNext;
                    if (old) {
                        delete old;
                    }
                } else {
                    if (mAilments) {
                        delete mAilments;
                        mAilments = NULL;
                    }
                }
                if (mAilments) {
                    mShownAilment = mAilments->mId;
                } else {
                    mShownAilment = 0;
                }
            } else {
                if (mModifiers->mNext) {
                    Entry *old = mModifiers;
                    mModifiers = mModifiers->mNext;
                    if (old) {
                        delete old;
                    }
                } else {
                    if (mModifiers) {
                        delete mModifiers;
                        mModifiers = NULL;
                    }
                }
            }
            mEffectActive = false;
            character->Stand();
            return true;
        }
        Entry *next;
        while ((next = entry->mNext) != NULL) {
            if (next->mId == id) {
                mActive[(u32) id] = false;
                Entry *old        = entry->mNext;
                entry->mNext      = old->mNext;
                if (old) {
                    delete old;
                }
                if (id >= FIRST_AILMENT && id <= LAST_AILMENT) {
                    if (entry) {
                        mShownAilment = entry->mId;
                    } else {
                        mShownAilment = 0;
                    }
                }
                mEffectActive = false;
                character->Stand();
                return true;
            }
            entry = next;
        }
    }
    return false;
}

void cCondition::Update(fx32 elapsed) {
    if (HasAilments()) {
        if (HasExclusive()) {
            mColor = GetColor(mCurrent);
        } else {
            u16 color;
            s32 last = LastAilment();
            if (mColorTimer <= 0) {
                color     = mToColor;
                mPrevious = mCurrent;
                if (mCurrent) {
                    mCurrent = 0;
                } else {
                    mCurrent = last;
                }
                mColorTimer = COLOR_TIME;
            } else if (mColorTimer >= COLOR_TIME) {
                color = GetColor(mPrevious);
            } else {
                mFromColor = GetColor(mPrevious);
                mToColor   = GetColor(mCurrent);
                s32 to;
                s32 red   = mFromColor & 0x1f;
                s32 green = (mFromColor & 0x3e0) >> 5;
                s32 blue  = (mFromColor & 0x7c00) >> 10;
                to        = mToColor;
                red += (COLOR_TIME - mColorTimer) * ((to & 0x1f) - red) / COLOR_TIME;
                green += (COLOR_TIME - mColorTimer) * (((to & 0x3e0) >> 5) - green) / COLOR_TIME;
                blue += (COLOR_TIME - mColorTimer) * (((to & 0x7c00) >> 10) - blue) / COLOR_TIME;
                color = red | green << 5 | blue << 10;
            }
            mColor = color;
            mColorTimer -= elapsed;
        }
        UpdateEntries(elapsed);
    } else if (HasAny()) {
        if (mActive[KYRIE_ELEISON]) {
            mColor = GetColor(KYRIE_ELEISON);
            gCharacterManager->GetCharacter(mOwner)->mFlags |= 0x400;
        } else if (mActive[ENERGY_COAT]) {
            mColor = GetColor(ENERGY_COAT);
            gCharacterManager->GetCharacter(mOwner)->mFlags |= 0x400;
        } else {
            mColor = GetColor(0);
            gCharacterManager->GetCharacter(mOwner)->mFlags &= ~0x400;
        }
        UpdateEntries(elapsed);
    } else {
        mColor = GetColor(0);
        gCharacterManager->GetCharacter(mOwner)->mFlags &= ~0x400;
    }
}

u16 cCondition::GetColor(s32 id) {
    static const u16 colors[COUNT] = {0x7fff, 0x6d38, 0x69ac, 0x14a5, 0x313b, 0x0ed9, 0x122e, 0x5294, 0x72e4, 0x2abf, 0x522d,
                                      0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff,
                                      0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x3fde,
                                      0x7fff, 0x3fde, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff,
                                      0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff, 0x7fff};
    return colors[id];
}

bool cCondition::HasAilments() {
    for (s32 i = 0; i < 11; i++) {
        if (mActive[i]) {
            return true;
        }
    }
    return false;
}

bool cCondition::HasAny() {
    for (s32 i = 0; i < COUNT; i++) {
        if (mActive[i]) {
            return true;
        }
    }
    return false;
}

s32 cCondition::LastAilment() {
    Entry *entry = mAilments;
    if (!entry) {
        return 0;
    }
    s32 id = entry->mId;
    while (entry->mNext) {
        entry = entry->mNext;
        if (entry->mId <= LAST_AILMENT) {
            id = entry->mId;
        }
    }
    return id;
}

s32 cCondition::GetReplacedAilment() {
    Entry *entry = mAilments;
    if (!entry) {
        return 0;
    }
    s32 id = entry->mId;
    while (entry->mNext) {
        entry = entry->mNext;
        if (entry->mId <= LAST_AILMENT) {
            id = entry->mId;
            break;
        }
    }
    return id;
}

void cCondition::RefreshStats() {
    UnitStats stats;
    UnitStats base;
    UnitStats modified;
    StatModifiers bonuses;
    StatModifiers rates;
    StatModifiers initial;
    cCharacter *character = gCharacterManager->GetCharacter(mOwner);
    u32 id                = character->GetAppearance().mUnitId;
    character->mStats.GetBase(&stats);
    character->mStats.GetBonuses(&bonuses);
    character->mStats.GetRates(&rates);
    MI_CpuFill16(&rates, 100, sizeof(rates));
    character->mStats.GetBase(&base);
    if (id <= 18) {
        {
            u8 slot           = character->GetId();
            cChrParam *params = cChrParam::GetInstance();
            params->CalcBonuses(&initial, slot, NULL, false, true, true);
        }
        {
            bool special      = character->UsesBow();
            u8 slot           = character->GetId();
            cChrParam *params = cChrParam::GetInstance();
            params->CalcCharacterStats(&base, &initial, NULL, slot, special, 0);
        }
    }
    for (Entry *entry = mAilments; entry; entry = entry->mNext) {
        if (entry->mId == CURSE) {
            bonuses.mLuk = -stats.mLuk;
            character->mStats.SetBonuses(&bonuses);
        }
    }
    for (Entry *entry = mModifiers; entry; entry = entry->mNext) {
        switch (entry->mId) {
            case ONE_HAND_QUICKEN:
            case TWO_HAND_QUICKEN:
                rates.mAttackSpeed += entry->mValue;
                break;
            case PROVOKE:
                rates.mDefense -= entry->mValue;
                rates.mAttack += entry->mValue2;
                break;
            case QUAGMIRE:
                rates.mAgi -= entry->mValue;
                rates.mDex -= entry->mValue;
                break;
            case ANGELUS:
                rates.mDefense += entry->mValue;
                break;
            case REVERSED_BLESSING:
                rates.mStr -= 50;
                rates.mInt -= 50;
                rates.mDex -= 50;
                break;
            case ADRENALINE_RUSH:
            case FULL_ADRENALINE_RUSH:
                rates.mAttackSpeed += entry->mValue;
                break;
            case OVER_THRUST:
                rates.mAttack += entry->mValue;
                break;
            case SOLAR_PROTECTION:
                rates.mDefense += entry->mValue;
                break;
            case STELLAR_PROTECTION:
                rates.mAttackSpeed += entry->mValue;
                break;
            case SHADOW_QUICKEN:
                rates.mAttackSpeed += entry->mValue;
                break;
            case ATTACK_SPEED_UP:
                rates.mAttackSpeed += entry->mValue;
                break;
            case ATTACK_UP:
                bonuses.mAttack += entry->mValue;
                character->mStats.SetBonuses(&bonuses);
                break;
            case MAGIC_ATTACK_UP:
                bonuses.mMagicAttack += entry->mValue;
                character->mStats.SetBonuses(&bonuses);
                break;
        }
    }
    {
        u8 slot           = character->GetId();
        cChrParam *params = cChrParam::GetInstance();
        params->CalcBonuses(&bonuses, slot, NULL, true, false, true);
    }
    if (id <= 18) {
        character->mStats.GetBase(&modified);
        {
            bool special      = character->UsesBow();
            u8 slot           = character->GetId();
            cChrParam *params = cChrParam::GetInstance();
            params->CalcCharacterStats(&modified, &bonuses, &rates, slot, special, 0);
        }
        character->mStats.SetRates(&rates);
        u8 slot           = character->GetId();
        cChrParam *params = cChrParam::GetInstance();
        params->UpdateStatChange(&modified, &base, 0, slot);
        cChrParam::GetInstance()->AddEquipmentRates(&rates, id, 0);
    }
    character->mStats.SetRates(&rates);
    if (id <= 18) {
        bool special      = character->UsesBow();
        u8 slot           = character->GetId();
        cChrParam *params = cChrParam::GetInstance();
        params->CalcCharacterStats(&stats, &bonuses, &rates, slot, special, 0);
    } else {
        cChrParam::GetInstance()->CalcEnemyStats(&stats, &bonuses, &rates, 0);
    }
    character->mStats.SetBase(&stats);
    character->mStats.SetBonuses(&bonuses);
}

void cCondition::UpdateEntries(fx32 elapsed) {
    UpdateAilments(elapsed);
    UpdateModifiers(elapsed);
}

void cCondition::UpdateAilments(fx32 elapsed) {
    bool local = true;
    if (mOwner >= 29) {
        local = false;
    }
    cCell3DCharacter *character = static_cast<cCell3DCharacter *>(gCharacterManager->GetCharacter(mOwner));
    for (Entry *entry = mAilments; entry; entry = entry->mNext) {
        if (local) {
            entry->mDuration -= elapsed;
        }
        s32 effectId;
        s32 animation;
        bool persist;
        bool animate;
        s32 endEffect;
        fx32 rate;
        u32 limit;
        switch (entry->mState) {
            case 0: {
                EffectParams params;
                cVecFx32 offset(0, 0, 0);
                bool create = true;
                persist     = false;
                animate     = false;
                switch (entry->mId) {
                    case POISON:
                        effectId = 26;
                        break;
                    case SILENCE:
                        animation = 10;
                        animate   = true;
                        break;
                    case BLIND:
                        effectId = 27;
                        break;
                    case CURSE:
                        effectId = 28;
                        break;
                    case CONFUSION:
                        animation = 1;
                        animate   = true;
                        break;
                    case UNDEAD:
                        effectId = 29;
                        break;
                    case STUN:
                        effectId = 30;
                        persist  = true;
                        break;
                    case SLEEP:
                        effectId = 31;
                        persist  = true;
                        break;
                    case FREEZE:
                        if (local) {
                            effectId = 16;
                            persist  = true;
                        } else {
                            create = false;
                        }
                        break;
                    default:
                        create = false;
                        break;
                }
                if (create) {
                    params.Init();
                    params.mDepthOffset = FX32_CONST(0.6);
                    params.mFlags       = 0x1000;
                    u16 effect          = 0xff;
                    if (animate) {
                        character->ClearEffect();
                        effect        = character->StartEmotion(animation, 0, 0, 0, 0, 0);
                        mEffectActive = true;
                        if (!local && effect != 0xff) {
                            EffectManager::GetInstance()->GetEffect(effect)->mAlpha = 0;
                        }
                    } else {
                        if (persist == true) {
                            params.mId = effectId;
                            u16 slot   = mOwner - 29;
                            if (local == true) {
                                EffectManager *manager = EffectManager::GetInstance();
                                effect                 = manager->AttachEffect(&params, mOwner, offset, true, 2, effectId);
                            } else {
                                params.mFlags |= 1;
                                EffectManager *manager = EffectManager::GetInstance();
                                effect                 = manager->AttachEffect(slot + 61, &params, mOwner, offset, 0, 0, 0, 0);
                                if (effect != 0xff) {
                                    EffectManager::GetInstance()->GetEffect(effect)->mAlpha = 0;
                                }
                            }
                            if (effect != 0xff) {
                                EffectManager::GetInstance()->GetEffect(effect)->mFlags |= 8;
                            }
                        } else if (local == true) {
                            EffectManager *manager = EffectManager::GetInstance();
                            effect                 = manager->AttachEffect(&params, mOwner, offset, false, 2, effectId);
                        }
                        if (persist && effect != 0xff) {
                            SetEffect(mCurrent, effect);
                        }
                    }
                }
                character->SetFlag(cCharacter::FLAG_OWN_COLOR);
                entry->mState = 1;
                if (local) {
                    RefreshStats();
                }
            }
        // Fall through.
            case 1:
                if (entry->mDuration <= 0) {
                    entry->mState = 2;
                    mPending      = entry->mId;
                    break;
                }
                switch (entry->mId) {
                    case POISON:
                        entry->mTimer += elapsed;
                        if (entry->mTimer >= FX32_CONST(cChrParam::GetInstance()->mHpDrainInterval)) {
                            entry->mTimer      = 0;
                            cCharacter *target = gCharacterManager->GetCharacter(mOwner);
                            limit              = cChrParam::GetInstance()->mHpDrainLimit;
                            s32 hp             = target->mStats.GetHp();
                            if (100 * hp / target->mStats.GetMaxHp() > limit) {
                                rate         = FX_Div(FX32_CONST(cChrParam::GetInstance()->mHpDrainPercent), FX32_CONST(100));
                                fx32 current = FX32_CONST(target->mStats.GetHp());
                                target->mStats.SetHp(target->mStats.GetHp() - (FX_MulInline(current, rate) >> 12));
                                MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
                            }
                        }
                        break;
                    case SILENCE:
                    case CONFUSION:
                        if (mEffectActive) {
                            entry->mTimer += elapsed;
                            if (entry->mTimer >= FX32_CONST(120)) {
                                mEffectActive = false;
                                mPending      = entry->mId;
                            }
                        }
                        break;
                }
                break;
            case 2: {
                EffectParams params;
                cVecFx32 offset(0, 0, 0);

                bool create = true;

                switch (entry->mId) {
                    case FREEZE:
                        endEffect = 17;
                        break;
                    case CURSE:
                        create = false;
                        break;
                    default:
                        create = false;
                        break;
                }
                if (create) {
                    params.Init();
                    params.mDepthOffset = FX32_CONST(0.6);
                    params.mFlags       = 0x1000;
                    params.mId          = endEffect;
                    u8 slot             = character->GetId();
                    EffectManager *mgr  = EffectManager::GetInstance();
                    mgr->AttachEffect(&params, slot, offset, false);
                }
                entry->mState = 3;
                break;
            }
            case 3:
                if (entry->mId == 2 || entry->mId == 5) {
                    character->EndEmotion();
                }
                Remove(entry->mId);
                if (local) {
                    RefreshStats();
                }
                break;
        }
    }
}

void cCondition::UpdateModifiers(fx32 elapsed) {
    if (mOwner >= 29) {
        return;
    }
    cCell3DCharacter *character = static_cast<cCell3DCharacter *>(gCharacterManager->GetCharacter(mOwner));
    for (Entry *entry = mModifiers; entry; entry = entry->mNext) {
        entry->mDuration -= elapsed;
        switch (entry->mState) {
            case 0:
                switch (entry->mId) {
                    case STEALTH:
                        character->SetFlag(cCharacter::FLAG_HIDING);
                        // The original clears and resets bit zero in one assignment.
                        character->mFlags = (character->mFlags & ~1) | 1;
                        character->SetFlag(cCharacter::FLAG_SHADOW_HIDDEN);
                        character->SetFlag(cCharacter::FLAG_NO_CHARACTER_COLLISION);
                        break;
                    case AUTO_COUNTER: {
                        character->SetFlag(cCharacter::FLAG_INPUT_LOCKED);
                        s32 player = LocalId();
                        u8 slot    = character->GetId();
                        if (slot == player) {
                            SkillManager::GetInstance()->ShowGauge(entry->mValue2, slot);
                        }
                        entry->mValue2 = 0;
                        break;
                    }
                }
                entry->mState = 1;
                RefreshStats();
            // Fall through.
            case 1:
                if (entry->mDuration <= 0) {
                    entry->mState = 2;
                    mPending      = entry->mId;
                    break;
                }
                switch (entry->mId) {
                    case LEX_AETERNA:
                        entry->mDuration += elapsed;
                        break;
                    case MAXIMIZE_POWER:
                        entry->mTimer += elapsed;
                        if (entry->mTimer >= FX32_CONST(60 * entry->mValue)) {
                            if (character->mStats.mBase.mSp > 0) {
                                character->mStats.AddSp(-1);
                                MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
                            } else {
                                RequestRemoval(MAXIMIZE_POWER);
                            }
                            entry->mTimer = 0;
                        }
                        break;
                    case DARK_BREATH:
                    case SHADOW_QUICKEN:
                        entry->mTimer += elapsed;
                        if (entry->mTimer >= FX32_CONST(60 * entry->mValue2)) {
                            if (character->mStats.GetHp() > 5) {
                                character->mStats.AddHp(-5);
                                MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
                            } else {
                                RequestRemoval(entry->mId);
                            }
                            entry->mTimer = 0;
                        }
                        break;
                    case AUTO_COUNTER: {
                        ++entry->mValue2;
                        s32 player = LocalId();
                        u8 slot    = character->GetId();
                        if (slot == player) {
                            SkillManager::GetInstance()->SetGaugeValue(entry->mValue2);
                        }
                        break;
                    }
                    case NOVICE_ATTACK:
                        if (entry->mTimer < FX32_CONST(20)) {
                            entry->mTimer += elapsed;
                            entry->mDuration += elapsed;
                        } else {
                            entry->mValue = 1;
                        }
                        break;
                }
                break;
            case 2: {
                EffectParams params;
                cVecFx32 offset(0, 0, 0);
                bool create = false;
                s32 effectId;
                switch (entry->mId) {
                    case STEALTH:
                        character->ClearFlag(cCharacter::FLAG_HIDING);
                        character->ClearFlag(cCharacter::FLAG_HIDDEN);
                        if (!(character->mStats.mSettings.mEnemyFlags & 0x20)) {
                            character->ClearFlag(cCharacter::FLAG_SHADOW_HIDDEN);
                        }
                        character->ClearFlag(cCharacter::FLAG_NO_CHARACTER_COLLISION);
                        effectId = 113;
                        create   = true;
                        break;
                    case AUTO_COUNTER: {
                        character->ClearFlag(cCharacter::FLAG_INPUT_LOCKED);
                        s32 player = LocalId();
                        u8 slot    = character->GetId();
                        if (slot == player) {
                            SkillManager::GetInstance()->HideGauge();
                        }
                        create = false;
                        break;
                    }
                }
                if (create) {
                    params.Init();
                    params.mId          = effectId;
                    params.mDepthOffset = FX32_CONST(0.6);
                    params.mFlags       = 0x1000;
                    u8 slot             = character->GetId();
                    EffectManager *mgr  = EffectManager::GetInstance();
                    mgr->AttachEffect(&params, slot, offset, false);
                }
                entry->mState = 3;
                break;
            }
            case 3:
                character->EndEmotion();
                if (GetEffect(mPending) != 0xff) {
                    EffectManager *manager = EffectManager::GetInstance();
                    manager->RemoveEffect(GetEffect(mPending));
                    SetEffect(mCurrent, 0xff);
                }
                Remove(entry->mId);
                RefreshStats();
                break;
        }
    }
}

u8 cCondition::CountAilments() {
    u8 count = 0;
    for (s32 i = 0; i < 11; i++) {
        if (mActive[i]) {
            ++count;
        }
    }
    return count;
}

void cCondition::SetEffect(s32 condition, u8 id) {
    for (s32 i = 0; i < 4; i++) {
        if (mEffects[i].mId == 0xff) {
            mEffects[i].mCondition = condition;
            mEffects[i].mId        = id;
            return;
        }
        if (mEffects[i].mCondition == condition) {
            if (id != 0xff) {
                return;
            }
            mEffects[i].mCondition = 0;
            mEffects[i].mId        = id;
        }
    }
}

u8 cCondition::GetEffect(s32 condition) {
    for (s32 i = 0; i < 4; i++) {
        if (mEffects[i].mCondition == condition) {
            return mEffects[i].mId;
        }
    }
    return 0xff;
}

u8 cCondition::GetValue(s32 id) {
    if (!IsActive(id)) {
        return 0;
    }
    for (Entry *entry = GetList(id); entry; entry = entry->mNext) {
        if (entry->mId == id) {
            return entry->mValue;
        }
    }
    return 0;
}

u8 cCondition::GetValue2(s32 id) {
    if (!IsActive(id)) {
        return 0;
    }
    for (Entry *entry = GetList(id); entry; entry = entry->mNext) {
        if (entry->mId == id) {
            return entry->mValue2;
        }
    }
    return 0;
}

u8 cCondition::CopyTo(SavedEntry *output, u8 limit) {
    Entry *entry = mAilments;
    u8 count     = 0;
    for (; entry; entry = entry->mNext) {
        output->mId       = entry->mId;
        output->mDuration = entry->mDuration;
        output->mValue    = entry->mValue;
        output->mValue2   = entry->mValue2;
        ++output;
        if (++count > limit) {
            break;
        }
    }
    for (entry = mModifiers; entry; entry = entry->mNext) {
        output->mId       = entry->mId;
        output->mDuration = entry->mDuration;
        output->mValue    = entry->mValue;
        output->mValue2   = entry->mValue2;
        ++output;
        if (++count > limit) {
            break;
        }
    }
    return count;
}
