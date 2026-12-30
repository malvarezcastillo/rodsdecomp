#include "Character/cChrAbility.hpp"
#include "Character/cAbilityList.hpp"
#include "Character/cChrParam.hpp"
#include "Skill/SkillManager.hpp"
#include "Skill/cSkillDatabase.hpp"
#include "System/Memory.hpp"
#include "System/Nitro.hpp"
#include "System/Random.hpp"

#pragma thumb on

cChrAbility::cChrAbility() {
    Init();
}

cChrAbility::~cChrAbility() {
    Free();
}

void cChrAbility::Init() {
    mLists[0]    = NULL;
    mLists[1]    = NULL;
    mCounts[0]   = 0;
    mCounts[1]   = 0;
    mTotalWeight = 0;
    ClearSelection();
}

void cChrAbility::ClearSelection() {
    mSelectedSkill  = 255;
    mSelectedOrder  = 255;
    mSelectedLevel  = 255;
    mSelectedWeight = 0;
}

void cChrAbility::Free() {
    // Deleting a node unlinks it. The original checks the next pointer again before each delete.
    cAbilityList *node = mLists[0];
    while (node) {
        if (!node->mNext) {
            break;
        }
        if (node->mNext) {
            delete node->mNext;
        }
    }
    if (mLists[0]) {
        delete mLists[0];
        mLists[0] = NULL;
    }
    node = mLists[1];
    while (node) {
        if (!node->mNext) {
            break;
        }
        if (node->mNext) {
            delete node->mNext;
        }
    }
    if (mLists[1]) {
        delete mLists[1];
        mLists[1] = NULL;
    }
    mCounts[0] = 0;
    mCounts[1] = 0;
}

void cChrAbility::AddSkill(s32 skillId, u8 level, u8 order, s32 index, s32 job, u16 uses) {
    cAbilityList *node;
    if (cSkillDatabase::GetInstance()->GetSkill(skillId)->GetCategory() != cSkillData::CATEGORY_PASSIVE) {
        node = mLists[0];
        ++mCounts[0];
    } else {
        node = mLists[1];
        ++mCounts[1];
    }

    s32 weight;
    if (index == 7 && job == 17) {
        weight = 30;
    } else {
        s32 group = 0;
        if (job >= 8) {
            group = 1;
        }
        weight = cSkillDatabase::GetInstance()->GetSkill(skillId)->GetWeight((u8) (index + group * 7));
    }
    cAbilityList *added = new(0, NULL, 0) cAbilityList(skillId, level, order, weight, uses);
    while (node) {
        if (order == node->mOrder) {
            node->mSkillId = skillId;
            node->mLevel   = level;
            node->mWeight  = weight;
            node->mUses    = uses;
            if (cSkillDatabase::GetInstance()->GetSkill(skillId)->GetCategory() != cSkillData::CATEGORY_PASSIVE) {
                --mCounts[0];
            } else {
                --mCounts[1];
            }
            if (added) {
                delete added;
            }
            return;
        }
        if (node->mOrder > order) {
            node->InsertBefore(added);
            if (cSkillDatabase::GetInstance()->GetSkill(skillId)->GetCategory() != cSkillData::CATEGORY_PASSIVE) {
                mTotalWeight += added->mWeight;
                if (node == mLists[0]) {
                    mLists[0] = added;
                }
            } else {
                if (node == mLists[1]) {
                    mLists[1] = added;
                }
            }
            return;
        }
        if (!node->mNext) {
            node->InsertAfter(added);
            if (cSkillDatabase::GetInstance()->GetSkill(skillId)->GetCategory() != cSkillData::CATEGORY_PASSIVE) {
                mTotalWeight += added->mWeight;
            }
            return;
        }
        node = node->mNext;
    }
    if (cSkillDatabase::GetInstance()->GetSkill(skillId)->GetCategory() != cSkillData::CATEGORY_PASSIVE) {
        mLists[0] = added;
        mTotalWeight += added->mWeight;
    } else {
        mLists[1] = added;
    }
}

void cChrAbility::Clear() {
    Free();
}

inline cAbilityList *cChrAbility::GetList(s32 skillId) {
    return cSkillDatabase::GetInstance()->GetSkill(skillId)->GetCategory() != cSkillData::CATEGORY_PASSIVE ? mLists[0]
                                                                                                           : mLists[1];
}

u8 cChrAbility::GetSkillLevel(s32 skillId) {
    u8 result          = 255;
    cAbilityList *node = GetList(skillId);
    while (node) {
        if (skillId == node->mSkillId) {
            result = node->mLevel;
            break;
        }
        node = node->mNext;
    }
    return result;
}

u16 cChrAbility::GetSkillUses(s32 skillId) {
    u16 result         = 0;
    cAbilityList *node = GetList(skillId);
    while (node) {
        if (skillId == node->mSkillId) {
            result = node->mUses;
            break;
        }
        node = node->mNext;
    }
    return result;
}

void cChrAbility::IncrementUses(s32 skillId) {
    cAbilityList *node = GetList(skillId);
    while (node) {
        if (skillId == node->mSkillId) {
            node->IncrementUses();
            break;
        }
        node = node->mNext;
    }
}

s32 cChrAbility::GetSkillTier(s32 skillId) {
    s32 result         = 4;
    cAbilityList *node = GetList(skillId);
    while (node) {
        if (skillId == node->mSkillId) {
            result = node->GetTier();
            break;
        }
        node = node->mNext;
    }
    return result;
}

static inline void CopyAbility(Ability *out, cAbilityList *node) {
    out->mSkillId = node->mSkillId;
    out->mLevel   = node->mLevel;
    out->mOrder   = node->mOrder;
    out->mWeight  = node->mWeight;
    out->mUses    = node->mUses;
}

u16 cChrAbility::CopyAbilities(Ability *out, s32 list) {
    u16 count = 0;
    if ((u32) list <= 1) {
        cAbilityList *node = list == 0 ? mLists[0] : mLists[1];
        while (node) {
            CopyAbility(out, node);
            ++count;
            node = node->mNext;
            ++out;
        }
    } else {
        cAbilityList *first  = mLists[0];
        cAbilityList *second = mLists[1];
        while (first || second) {
            bool takeSecond;
            if (!first) {
                takeSecond = true;
            } else if (!second) {
                takeSecond = false;
            } else if (first->mOrder < second->mOrder) {
                takeSecond = false;
            } else {
                takeSecond = true;
            }
            if (!takeSecond) {
                CopyAbility(out, first);
                first = first->mNext;
            } else {
                CopyAbility(out, second);
                second = second->mNext;
            }
            ++count;
            ++out;
        }
    }
    return count;
}

inline void cChrAbility::Select(const cAbilityList *node) {
    mSelectedSkill  = node->mSkillId;
    mSelectedOrder  = node->mOrder;
    mSelectedLevel  = node->mLevel;
    mSelectedWeight = node->mWeight;
}

bool cChrAbility::SelectAttackSkill() {
    bool found = false;
    ClearSelection();
    cAbilityList *node = mLists[0];
    u16 total          = 0;
    while (node) {
        s32 skillId       = node->mSkillId;
        cSkillData *skill = cSkillDatabase::GetInstance()->GetSkill(skillId);
        u8 type           = skill->GetCategory();
        if (type < cSkillData::CATEGORY_PHYSICAL) {
            node = node->mNext;
            continue;
        }
        u16 weight = node->mWeight;
        total += weight;
        u16 roll = RandomRangeInclusive(1, total);
        if (roll <= weight) {
            Select(node);
            found = true;
        }
        node = node->mNext;
    }
    return found;
}

bool cChrAbility::SelectElementalSkill() {
    bool found = false;
    ClearSelection();
    cAbilityList *node = mLists[0];
    u16 total          = 0;
    while (node) {
        s32 skillId       = node->mSkillId;
        cSkillData *skill = cSkillDatabase::GetInstance()->GetSkill(skillId);
        u8 type           = skill->GetCategory();
        if (type < cSkillData::CATEGORY_PHYSICAL) {
            node = node->mNext;
            continue;
        }
        u8 element = skill->GetElement();
        if (element == 0 || element == 10) {
            node = node->mNext;
            continue;
        }
        u16 weight = node->mWeight;
        total += weight;
        u16 roll = RandomRangeInclusive(1, total);
        if (roll <= weight) {
            Select(node);
            found = true;
        }
        node = node->mNext;
    }
    return found;
}

bool cChrAbility::SelectSupportSkill() {
    bool found = false;
    ClearSelection();
    cAbilityList *node = mLists[0];
    u16 total          = 0;
    while (node) {
        s32 skillId       = node->mSkillId;
        cSkillData *skill = cSkillDatabase::GetInstance()->GetSkill(skillId);
        u8 type           = skill->GetCategory();
        if (type < cSkillData::CATEGORY_PHYSICAL_BUFF || type > cSkillData::CATEGORY_BARRIER) {
            node = node->mNext;
            continue;
        }
        u16 weight = 30;
        total += weight;
        u16 roll = RandomRangeInclusive(1, total);
        if (roll <= weight) {
            Select(node);
            found = true;
        }
        node = node->mNext;
    }
    return found;
}

bool cChrAbility::SelectTrap() {
    bool found = false;
    ClearSelection();
    cAbilityList *node = mLists[0];
    u16 total          = 0;
    while (node) {
        s32 skillId       = node->mSkillId;
        cSkillData *skill = cSkillDatabase::GetInstance()->GetSkill(skillId);
        u8 type           = skill->GetCategory();
        if (type != cSkillData::CATEGORY_TRAP) {
            node = node->mNext;
            continue;
        }
        u16 weight = node->mWeight;
        total += weight;
        u16 roll = RandomRangeInclusive(1, total);
        if (roll <= weight) {
            Select(node);
            found = true;
        }
        node = node->mNext;
    }
    return found;
}

bool cChrAbility::SelectBarrier() {
    bool found = false;
    ClearSelection();
    cAbilityList *node = mLists[0];
    u16 total          = 0;
    while (node) {
        s32 skillId       = node->mSkillId;
        cSkillData *skill = cSkillDatabase::GetInstance()->GetSkill(skillId);
        u8 type           = skill->GetCategory();
        if (type != cSkillData::CATEGORY_BARRIER) {
            node = node->mNext;
            continue;
        }
        u16 weight = node->mWeight;
        total += weight;
        u16 roll = RandomRangeInclusive(1, total);
        if (roll <= weight) {
            Select(node);
            found = true;
        }
        node = node->mNext;
    }
    return found;
}

bool cChrAbility::SelectHighestPriority() {
    bool found = false;
    ClearSelection();
    cAbilityList *node = mLists[0];
    u16 total          = 0;
    u8 highest         = 1;
    while (node) {
        s32 skillId       = node->mSkillId;
        cSkillData *skill = cSkillDatabase::GetInstance()->GetSkill(skillId);
        u8 priority       = skill->GetPriority();
        if (priority > highest) {
            highest = priority;
            total   = node->mWeight;
        } else if (priority == highest) {
            total += node->mWeight;
        }
        node = node->mNext;
    }
    if (!total) {
        return false;
    }
    node    = mLists[0];
    u8 roll = RandomRangeInclusive(0, total);
    u16 sum = 0;
    while (node) {
        s32 skillId       = node->mSkillId;
        cSkillData *skill = cSkillDatabase::GetInstance()->GetSkill(skillId);
        if (skill->GetCategory() < cSkillData::CATEGORY_PHYSICAL) {
            node = node->mNext;
            continue;
        }
        if (skill->GetPriority() >= highest) {
            sum += node->mWeight;
            if (roll <= sum) {
                Select(node);
                found = true;
                break;
            }
        }
        node = node->mNext;
    }
    return found;
}

bool cChrAbility::SelectElement(s32 element) {
    bool found = false;
    ClearSelection();
    cAbilityList *node = mLists[0];
    u16 total          = 0;
    u8 highest         = 5;
    while (node) {
        s32 skillId       = node->mSkillId;
        cSkillData *skill = cSkillDatabase::GetInstance()->GetSkill(skillId);
        u8 priority       = skill->GetPriority();
        if (element == skill->GetElement()) {
            if (priority > highest) {
                highest = priority;
                total   = node->mWeight;
            } else if (priority == highest) {
                total += node->mWeight;
            }
        }
        node = node->mNext;
    }
    if (!total) {
        return false;
    }
    node    = mLists[0];
    u8 roll = RandomRangeInclusive(0, total);
    u16 sum = 0;
    while (node) {
        s32 skillId       = node->mSkillId;
        cSkillData *skill = cSkillDatabase::GetInstance()->GetSkill(skillId);
        if (skill->GetCategory() < cSkillData::CATEGORY_PHYSICAL) {
            node = node->mNext;
            continue;
        }
        // Original bug: this doesn't check the element again, so it can select a skill of another one. The Cardinal (enemy 79)
        // selects Lord of Vermillion instead of Storm Gust.
        if (skill->GetPriority() >= highest) {
            sum += node->mWeight;
            if (roll <= sum) {
                Select(node);
                found = true;
                break;
            }
        }
        node = node->mNext;
    }
    return found;
}

bool cChrAbility::SelectEffectiveElement(ElementRates rates) {
    bool found = false;
    ClearSelection();
    cAbilityList *node = mLists[0];
    u16 total          = 0;
    s32 best           = 11;
    s32 highest        = 100;
    while (node) {
        s32 skillId       = node->mSkillId;
        cSkillData *skill = cSkillDatabase::GetInstance()->GetSkill(skillId);
        s32 element       = skill->GetElement();
        if (element == 10) {
            element = 0;
        }
        s32 rate = cChrParam::GetInstance()->GetElementRate(element, rates);
        if (rate > highest) {
            highest = rate;
            best    = element;
            total   = node->mWeight;
        } else if (rate == highest) {
            total += node->mWeight;
        }
        node = node->mNext;
    }
    if (best == 11) {
        return false;
    }
    node    = mLists[0];
    u8 roll = RandomRangeInclusive(0, total);
    u16 sum = 0;
    while (node) {
        s32 skillId       = node->mSkillId;
        cSkillData *skill = cSkillDatabase::GetInstance()->GetSkill(skillId);
        if (skill->GetCategory() < cSkillData::CATEGORY_PHYSICAL) {
            node = node->mNext;
            continue;
        }
        s32 element = skill->GetElement();
        if (element == 10) {
            element = 0;
        }
        if (element == best) {
            sum += node->mWeight;
            if (roll <= sum) {
                Select(node);
                found = true;
                break;
            }
        }
        node = node->mNext;
    }
    return found;
}

bool cChrAbility::SelectStrongestEffective(ElementRates rates) {
    bool found = false;
    ClearSelection();
    cAbilityList *node = mLists[0];
    s16 highest        = 100;
    s32 best           = 0;
    while (node) {
        s32 element;
        s32 skillId       = node->mSkillId;
        cSkillData *skill = cSkillDatabase::GetInstance()->GetSkill(skillId);
        if (skill->GetCategory() < cSkillData::CATEGORY_PHYSICAL) {
            node = node->mNext;
            continue;
        }
        element = skill->GetElement();
        if (element == 10) {
            element = 0;
        }
        s32 power;
        cChrParam *param = cChrParam::GetInstance();
        s16 rate         = param->GetElementRate(element, rates);
        if (rate >= highest) {
            highest  = rate;
            u8 level = node->mLevel - 1;
            power    = skill->GetLevel(level)->mPower;
            s32 hits = skill->GetLevel(level)->mHitCount;
            // Original bug: both are integers, but FX_MUL divides the product by 4096. The result is 0 for every skill in the
            // game, so this never selects one.
            s32 value = FX_MUL(hits, power);
            if (value > best) {
                best = value;
                Select(node);
                found = true;
            }
        }
        node = node->mNext;
    }
    return found;
}

bool cChrAbility::SelectStrongestOfElement(ElementRates rates, s32 element) {
    bool found = false;
    ClearSelection();
    cAbilityList *node = mLists[0];
    s32 best           = 0;
    while (node) {
        s32 skillId       = node->mSkillId;
        cSkillData *skill = cSkillDatabase::GetInstance()->GetSkill(skillId);
        if (skill->GetCategory() < cSkillData::CATEGORY_PHYSICAL) {
            node = node->mNext;
            continue;
        }
        s32 current = skill->GetElement();
        if (current == element) {
            u8 level  = node->mLevel - 1;
            s32 power = skill->GetLevel(level)->mPower;
            s32 hits  = skill->GetLevel(level)->mHitCount;
            // Original bug: always 0, as in SelectStrongestEffective
            s32 value = FX_MUL(hits, power);
            if (value > best) {
                best = value;
                Select(node);
                found = true;
            }
        }
        node = node->mNext;
    }
    return found;
}

bool cChrAbility::SelectHighestWeight() {
    bool found = false;
    ClearSelection();
    cAbilityList *node = mLists[0];
    s32 best           = 0;
    s16 ties           = 0;
    while (node) {
        s32 skillId       = node->mSkillId;
        cSkillData *skill = cSkillDatabase::GetInstance()->GetSkill(skillId);
        if (skill->GetCategory() < cSkillData::CATEGORY_PHYSICAL) {
            node = node->mNext;
            continue;
        }
        bool selected = false;
        if (node->mWeight > best) {
            ties     = 0;
            selected = true;
        } else if (best == node->mWeight) {
            ++ties;
            if (RandomRangeInclusive(0, ties) == 0) {
                selected = true;
            }
        }
        if (selected) {
            Select(node);
            best  = node->mWeight;
            found = true;
        }
        node = node->mNext;
    }
    return found;
}

bool cChrAbility::SelectHighestSpCost() {
    bool found = false;
    ClearSelection();
    cAbilityList *node = mLists[0];
    u16 best           = 0;
    s16 ties           = 0;
    while (node) {
        s32 skillId       = node->mSkillId;
        cSkillData *skill = cSkillDatabase::GetInstance()->GetSkill(skillId);
        if (skill->GetCategory() < cSkillData::CATEGORY_PHYSICAL) {
            node = node->mNext;
            continue;
        }
        bool selected;
        s32 id                = node->mSkillId;
        u8 level              = node->mLevel;
        SkillManager *manager = SkillManager::GetInstance();
        u16 value             = manager->GetSpCost(id, level - 1, node->GetTier());
        selected              = false;
        if (value > best) {
            ties     = 0;
            selected = true;
        } else if (value == best) {
            ++ties;
            if (RandomRangeInclusive(0, ties) == 0) {
                selected = true;
            }
        }
        if (selected) {
            Select(node);
            best  = value;
            found = true;
        }
        node = node->mNext;
    }
    return found;
}

bool cChrAbility::SelectLowestSpCost() {
    bool found = false;
    ClearSelection();
    cAbilityList *node = mLists[0];
    u16 best           = 255;
    u16 ties           = 0;
    while (node) {
        s32 skillId       = node->mSkillId;
        cSkillData *skill = cSkillDatabase::GetInstance()->GetSkill(skillId);
        if (skill->GetCategory() < cSkillData::CATEGORY_MAGIC) {
            node = node->mNext;
            continue;
        }
        bool selected;
        s32 id                = node->mSkillId;
        u8 level              = node->mLevel;
        SkillManager *manager = SkillManager::GetInstance();
        u16 value             = manager->GetSpCost(id, level - 1, node->GetTier());
        selected              = false;
        if (value < best) {
            ties     = 0;
            selected = true;
        } else if (value == best) {
            ++ties;
            if (RandomRangeInclusive(0, ties) == 0) {
                selected = true;
            }
        }
        if (selected) {
            Select(node);
            best  = value;
            found = true;
        }
        node = node->mNext;
    }
    return found;
}

bool cChrAbility::SelectUltimateSkill() {
    bool found = false;
    ClearSelection();
    cAbilityList *node = mLists[0];
    u16 total          = 0;
    while (node) {
        s32 skillId       = node->mSkillId;
        cSkillData *skill = cSkillDatabase::GetInstance()->GetSkill(skillId);
        u8 type           = skill->GetCategory();
        if (type != cSkillData::CATEGORY_PHYSICAL_ULTIMATE && type != cSkillData::CATEGORY_MAGIC_ULTIMATE) {
            node = node->mNext;
            continue;
        }
        u16 weight = node->mWeight;
        total += weight;
        u16 roll = RandomRangeInclusive(1, total);
        if (roll <= weight) {
            Select(node);
            found = true;
        }
        node = node->mNext;
    }
    return found;
}

bool cChrAbility::SelectHighestPower() {
    bool found = false;
    ClearSelection();
    cAbilityList *node = mLists[0];
    u16 best           = 0;
    u16 ties           = 0;
    while (node) {
        s32 skillId       = node->mSkillId;
        cSkillData *skill = cSkillDatabase::GetInstance()->GetSkill(skillId);
        if (skill->GetCategory() < cSkillData::CATEGORY_PHYSICAL) {
            node = node->mNext;
            continue;
        }
        u16 value     = skill->GetLevel(node->mLevel - 1)->mPower;
        bool selected = false;
        if (value > best) {
            ties     = 0;
            selected = true;
        } else if (value == best) {
            ++ties;
            if (RandomRangeInclusive(0, ties) == 0) {
                selected = true;
            }
        }
        if (selected) {
            Select(node);
            best  = value;
            found = true;
        }
        node = node->mNext;
    }
    return found;
}

bool cChrAbility::func_02085f10() {
    bool found = false;
    ClearSelection();
    cAbilityList *node = mLists[0];
    u16 total          = 0;
    while (node) {
        s32 skillId       = node->mSkillId;
        cSkillData *skill = cSkillDatabase::GetInstance()->GetSkill(skillId);
        u8 type           = skill->GetCategory();
        if (type < cSkillData::CATEGORY_PHYSICAL) {
            node = node->mNext;
            continue;
        }
        if (node->mSkillId == 111) {
            node = node->mNext;
            continue;
        }
        u16 weight = node->mWeight;
        total += weight;
        u16 roll = RandomRangeInclusive(1, total);
        if (roll <= weight) {
            Select(node);
            found = true;
        }
        node = node->mNext;
    }
    return found;
}
