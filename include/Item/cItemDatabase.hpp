#pragma once

#include "Item/cItemBase.hpp"

class cItemDatabase {
public:
    static s32 sItemSizes[ITEM_TYPE_COUNT];

    /* 00 (vtable) */
    /* 04 */ char *mNames;
    /* 08 */ cItemBase *mItems[ITEM_TYPE_COUNT];
    /* 64 */ s32 mCounts[ITEM_TYPE_COUNT];
    /* C0 */

    cItemDatabase();
    virtual ~cItemDatabase();

    static cItemDatabase *GetInstance();
    void Load();

    cItemBase *GetItem(ItemType type, s32 index) {
        return (cItemBase *) ((u8 *) mItems[type] + sItemSizes[type] * index);
    }
};
