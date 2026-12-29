#include "Menu/ShortcutManager.hpp"
#include "Character/cCharacter.hpp"
#include "Item/Inventory.hpp"
#include "Network/Network.hpp"
#include "Skill/SkillManager.hpp"
#include "System/GameData.hpp"
#include "System/Memory.hpp"

#pragma thumb on

static ShortcutManager *sInstance;

ShortcutManager::ShortcutManager() {}

ShortcutManager *ShortcutManager::GetInstance() {
    if (!sInstance) {
        sInstance = new(0, NULL, 0) ShortcutManager();
    }
    return sInstance;
}

void ShortcutManager::Reset() {
    for (s32 page = 0; page < 3; ++page) {
        for (s32 slot = 0; slot < 4; ++slot) {
            mSlots[page][slot].mType     = 3;
            mSlots[page][slot].mId       = 0;
            mSlots[page][slot].mCooldown = 0;
            mSlots[page][slot].mUsable   = 0;
        }
    }
    mCurrentPage = 0;
    mCurrentSlot = 0;
    mSkillDelay  = 0;
}

void ShortcutManager::Set(u8 page, u8 slot, s32 type, u8 id, u8 level, fx32 cooldown, u8 usable) {
    if (page >= 3 || slot >= 4) {
        return;
    }
    if (type == 1) {
        s32 count = Inventory::GetInstance()->GetQuantity(ITEM_CONSUMPTION, id, 1);
        if (!count) {
            return;
        }
        mSlots[page][slot].mCount = count;
    } else {
        mSlots[page][slot].mCount = level;
    }
    mSlots[page][slot].mType     = type;
    mSlots[page][slot].mId       = id;
    mSlots[page][slot].mCooldown = cooldown;
    mSlots[page][slot].mUsable   = usable;
}

ShortcutManager::Slot *ShortcutManager::GetSlot(u8 page, u8 slot) {
    if (page < 3 && slot < 4) {
        return &mSlots[page][slot];
    }
    return NULL;
}

void ShortcutManager::SetPage(u8 page) {
    if (page < 3) {
        mCurrentPage = page;
    }
}

u8 ShortcutManager::GetCurrentPage() {
    return mCurrentPage;
}

void ShortcutManager::SetSlot(u8 slot) {
    if (slot < 4) {
        mCurrentSlot = slot;
    }
}

u8 ShortcutManager::GetCurrentSlot() {
    return mCurrentSlot;
}

s32 ShortcutManager::GetType() {
    return mSlots[mCurrentPage][mCurrentSlot].mType;
}

s32 ShortcutManager::GetType(u8 slot) {
    return mSlots[mCurrentPage][slot].mType;
}

s32 ShortcutManager::GetType(u8 page, u8 slot) {
    if (page < 3 && slot < 4) {
        return mSlots[page][slot].mType;
    }
    return 3;
}

u8 ShortcutManager::GetId() {
    return mSlots[mCurrentPage][mCurrentSlot].mId;
}

u8 ShortcutManager::GetId(u8 slot) {
    if (slot < 4) {
        return mSlots[mCurrentPage][slot].mId;
    }
    return 0;
}

u8 ShortcutManager::GetId(u8 page, u8 slot) {
    if (page < 3 && slot < 4) {
        return mSlots[page][slot].mId;
    }
    return 0;
}

u8 ShortcutManager::GetCount(u8 slot) {
    if (slot < 4) {
        return mSlots[mCurrentPage][slot].mCount;
    }
    return 0;
}

u8 ShortcutManager::IsUsable(u8 slot) {
    if (slot < 4) {
        return mSlots[mCurrentPage][slot].mUsable;
    }
    return 0;
}

u8 ShortcutManager::NextPage() {
    if (++mCurrentPage == 3) {
        mCurrentPage = 0;
    }
    return mCurrentPage;
}

void ShortcutManager::Update() {
    cCharacter *character = gCharacterManager->GetCharacter(Multiplayer::GetLocalPlayerId());
    if (!character) {
        return;
    }
    if (mSkillDelay > 0) {
        mSkillDelay -= FX32_ONE;
    }
    s32 page, index;
    s32 skill;
    u8 level;
    cCondition *conditions = &character->mStats.mConditions;
    for (page = 0; page < 3; ++page) {
        for (index = 0; index < 4; ++index) {
            Slot *slot = &mSlots[page][index];
            if (slot->mType == 3) {
                continue;
            }
            if (slot->mType == 0) {
                if (GetGameData()->mGimmick == 11) {
                    slot->mUsable = 0;
                    continue;
                }
                if (mSkillDelay > 0) {
                    slot->mUsable = 0;
                    continue;
                }
            }
            if (slot->mType == 1 && GetGameData()->mGimmick == 12) {
                slot->mUsable = 0;
                continue;
            }
            if (character->mStats.GetHp() == 0 || character->mStats.mSettings.mBits.mDead) {
                slot->mUsable = 0;
                continue;
            }
            slot->mUsable = 1;
            if (slot->mCooldown > 0) {
                slot->mCooldown -= FX32_ONE;
                slot->mUsable = 0;
                continue;
            }
            if (page != mCurrentPage) {
                slot->mUsable = 0;
                continue;
            }
            if (character->mSkillId != 0xff) {
                slot->mUsable = 0;
                continue;
            }
            if (conditions->HasExclusive()) {
                slot->mUsable = 0;
                continue;
            }
            if (conditions->IsActive(cCondition::STEALTH)) {
                if (slot->mType == 1) {
                    slot->mUsable = 0;
                    continue;
                }
                if (slot->mId != 93 && slot->mId != 101) {
                    slot->mUsable = 0;
                    continue;
                }
            }
            if (slot->mType == 1) {
                if (slot->mId == 16 && !GetGameData()->CanUseButterfly()) {
                    slot->mUsable = 0;
                    continue;
                }
                if (slot->mId == 21 && !GetGameData()->CanUseFly()) {
                    slot->mUsable = 0;
                    continue;
                }
            } else {
                skill = slot->mId;
                level = slot->mCount;
                if (!SkillManager::GetInstance()->CanUse(skill, level, Multiplayer::GetLocalPlayerId(), false, 5)) {
                    slot->mUsable = 0;
                }
            }
        }
    }
}

bool ShortcutManager::Find(u8 *page, u8 *slot, s32 type, u8 id) {
    *page = 3;
    *slot = 4;
    for (s32 i = 0; i < 3; ++i) {
        for (s32 j = 0; j < 4; ++j) {
            if (mSlots[i][j].mType != 3 && mSlots[i][j].mType == type && mSlots[i][j].mId == id) {
                *page = i;
                *slot = j;
                return true;
            }
        }
    }
    return false;
}

void ShortcutManager::Clear() {
    mSlots[mCurrentPage][mCurrentSlot].mType     = 3;
    mSlots[mCurrentPage][mCurrentSlot].mId       = 0;
    mSlots[mCurrentPage][mCurrentSlot].mCooldown = 0;
    mSlots[mCurrentPage][mCurrentSlot].mUsable   = 0;
}

void ShortcutManager::Clear(u8 page, u8 slot) {
    if (page < 3 && slot < 4) {
        mSlots[page][slot].mType     = 3;
        mSlots[page][slot].mId       = 0;
        mSlots[page][slot].mCooldown = 0;
        mSlots[page][slot].mUsable   = 0;
    }
}

void ShortcutManager::ClearType(s32 type) {
    if (type == 3) {
        this->Reset();
        return;
    }
    for (s32 page = 0; page < 3; ++page) {
        for (s32 slot = 0; slot < 4; ++slot) {
            if (type == mSlots[page][slot].mType) {
                this->Clear(page, slot);
            }
        }
    }
}
