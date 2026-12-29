#pragma once

#include "Item/cItemBase.hpp"

class Inventory {
public:
    static Inventory *GetInstance();
    s32 GetQuantity(ItemType type, s32 id, s32 storage);
};
