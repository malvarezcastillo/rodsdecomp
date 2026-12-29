#include "Item/cItemDatabase.hpp"
#include "System/GameData.hpp"
#include "System/Memory.hpp"
#include "System/cBuffer.hpp"

#include <stdio.h>
#include <string.h>

#pragma thumb on

static cItemDatabase *sInstance;

s32 cItemDatabase::sItemSizes[ITEM_TYPE_COUNT] = {
    sizeof(cConsumptionItem), sizeof(cSundriesItem),  sizeof(cCardItem),    sizeof(cKnifeItem), sizeof(c1hSwordItem),
    sizeof(c2hSwordItem),     sizeof(c1hSpearItem),   sizeof(c2hSpearItem), sizeof(c1hAxItem),  sizeof(c2hAxItem),
    sizeof(cClubItem),        sizeof(cRodItem),       sizeof(cBowItem),     sizeof(cKatarItem), sizeof(cBookItem),
    sizeof(cArrowItem),       sizeof(cShieldItem),    sizeof(cHelmetItem),  sizeof(cArmorItem), sizeof(cCloakItem),
    sizeof(cShoesItem),       sizeof(cAccessoryItem), sizeof(cEventItem),
};

cItemDatabase::cItemDatabase() {
    mNames = NULL;
    memset(mItems, 0, sizeof(mItems));
}

cItemDatabase::~cItemDatabase() {
    for (s32 i = 0; i < ITEM_TYPE_COUNT; ++i) {
        if (mItems[i] != NULL) {
            delete[] mItems[i];
            mItems[i] = NULL;
        }
    }
    if (mNames != NULL) {
        delete[] mNames;
        mNames = NULL;
    }
}

cItemDatabase *cItemDatabase::GetInstance() {
    if (sInstance == NULL) {
        sInstance = new(0, NULL, 0) cItemDatabase();
    }
    return sInstance;
}

void cItemDatabase::Load() {
    char path[64];
    sprintf(path, "/script/dbs/item%s.ldb", data_020ddb30->GetLanguageSuffix(data_020ddb30->mLanguage));
    cBuffer buffer(0);
    buffer.Load(path, 0);

    u8 *src = buffer.mData;
    u32 nameSize;
    memcpy(&nameSize, src, sizeof(nameSize));
    src += sizeof(nameSize);
    mNames = new(0, NULL, 0) char[nameSize];
    memcpy(mNames, src, nameSize);
    src += nameSize;
    memcpy(mCounts, src, sizeof(mCounts));
    src += sizeof(mCounts);

    mItems[ITEM_CONSUMPTION] = new(0, NULL, 0) cConsumptionItem[mCounts[ITEM_CONSUMPTION]];
    mItems[ITEM_SUNDRIES]    = new(0, NULL, 0) cSundriesItem[mCounts[ITEM_SUNDRIES]];
    mItems[ITEM_CARD]        = new(0, NULL, 0) cCardItem[mCounts[ITEM_CARD]];
    mItems[ITEM_KNIFE]       = new(0, NULL, 0) cKnifeItem[mCounts[ITEM_KNIFE]];
    mItems[ITEM_1H_SWORD]    = new(0, NULL, 0) c1hSwordItem[mCounts[ITEM_1H_SWORD]];
    mItems[ITEM_2H_SWORD]    = new(0, NULL, 0) c2hSwordItem[mCounts[ITEM_2H_SWORD]];
    mItems[ITEM_1H_SPEAR]    = new(0, NULL, 0) c1hSpearItem[mCounts[ITEM_1H_SPEAR]];
    mItems[ITEM_2H_SPEAR]    = new(0, NULL, 0) c2hSpearItem[mCounts[ITEM_2H_SPEAR]];
    mItems[ITEM_1H_AX]       = new(0, NULL, 0) c1hAxItem[mCounts[ITEM_1H_AX]];
    mItems[ITEM_2H_AX]       = new(0, NULL, 0) c2hAxItem[mCounts[ITEM_2H_AX]];
    mItems[ITEM_CLUB]        = new(0, NULL, 0) cClubItem[mCounts[ITEM_CLUB]];
    mItems[ITEM_ROD]         = new(0, NULL, 0) cRodItem[mCounts[ITEM_ROD]];
    mItems[ITEM_BOW]         = new(0, NULL, 0) cBowItem[mCounts[ITEM_BOW]];
    mItems[ITEM_KATAR]       = new(0, NULL, 0) cKatarItem[mCounts[ITEM_KATAR]];
    mItems[ITEM_BOOK]        = new(0, NULL, 0) cBookItem[mCounts[ITEM_BOOK]];
    mItems[ITEM_ARROW]       = new(0, NULL, 0) cArrowItem[mCounts[ITEM_ARROW]];
    mItems[ITEM_SHIELD]      = new(0, NULL, 0) cShieldItem[mCounts[ITEM_SHIELD]];
    mItems[ITEM_HELMET]      = new(0, NULL, 0) cHelmetItem[mCounts[ITEM_HELMET]];
    mItems[ITEM_ARMOR]       = new(0, NULL, 0) cArmorItem[mCounts[ITEM_ARMOR]];
    mItems[ITEM_CLOAK]       = new(0, NULL, 0) cCloakItem[mCounts[ITEM_CLOAK]];
    mItems[ITEM_SHOES]       = new(0, NULL, 0) cShoesItem[mCounts[ITEM_SHOES]];
    mItems[ITEM_ACCESSORY]   = new(0, NULL, 0) cAccessoryItem[mCounts[ITEM_ACCESSORY]];
    mItems[ITEM_EVENT]       = new(0, NULL, 0) cEventItem[mCounts[ITEM_EVENT]];

    ItemType type = ITEM_CONSUMPTION;
    do {
        // The file stores only the fields after the vtable pointer.
        s32 size  = sItemSizes[type] - sizeof(void *);
        s32 count = mCounts[type];
        for (s32 i = 0; i < count; ++i) {
            cItemBase *item = GetItem(type, i);
            memcpy(&item->mName, src, size);
            item->ResolveName(mNames);
            src += size;
        }
        type = (ItemType) (type + 1);
    } while (type < ITEM_TYPE_COUNT);
    buffer.Free();
}
