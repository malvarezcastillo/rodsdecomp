#pragma once

#include "types.h"

enum ItemType {
    ITEM_CONSUMPTION,
    ITEM_SUNDRIES,
    ITEM_CARD,
    ITEM_KNIFE,
    ITEM_1H_SWORD,
    ITEM_2H_SWORD,
    ITEM_1H_SPEAR,
    ITEM_2H_SPEAR,
    ITEM_1H_AX,
    ITEM_2H_AX,
    ITEM_CLUB,
    ITEM_ROD,
    ITEM_BOW,
    ITEM_KATAR,
    ITEM_BOOK,
    ITEM_ARROW,
    ITEM_SHIELD,
    ITEM_HELMET,
    ITEM_ARMOR,
    ITEM_CLOAK,
    ITEM_SHOES,
    ITEM_ACCESSORY,
    ITEM_EVENT,
    ITEM_TYPE_COUNT
};

enum EquipKind {
    EQUIP_RIGHT_HAND,
    EQUIP_LEFT_HAND,
    EQUIP_BOTH_HANDS,
    EQUIP_HELMET,
    EQUIP_ARMOR,
    EQUIP_CLOAK,
    EQUIP_SHOES,
    EQUIP_ACCESSORY,
    EQUIP_ARROW,
    EQUIP_NONE
};

class cItemBase {
public:
    /* 00 (vtable) */
    /* 04 */ const char *mName;
    /* 08 */ s32 mPrice;
    /* 0C */

    virtual ~cItemBase() {}

    // Inline virtuals declared without bodies are emitted in earlier files.
    virtual ItemType GetType() = 0;
    virtual const char *GetName() {
        return mName;
    }
    virtual s32 GetPrice() {
        return mPrice;
    }
    virtual s32 GetSellPrice() {
        return GetPrice() / 2;
    }
    virtual s32 GetMaxQuantity() {
        return 99;
    }
    virtual s32 vfunc_1C() {
        return 0;
    }
    virtual EquipKind GetEquipSlot() {
        return EQUIP_NONE;
    }
    virtual s16 GetAttack() {
        return 0;
    }
    virtual s32 vfunc_28() {
        return 0;
    }
    virtual s32 vfunc_2C() {
        return 0;
    }
    virtual s8 vfunc_30() {
        return 0;
    }
    virtual s8 vfunc_34() {
        return 0;
    }
    virtual s8 vfunc_38() {
        return 0;
    }
    virtual s8 vfunc_3C() {
        return 0;
    }
    virtual s8 vfunc_40() {
        return 0;
    }
    virtual s8 vfunc_44() {
        return 0;
    }
    virtual u8 GetCardSlots() {
        return 0;
    }
    virtual u32 GetJobMask() {
        return 0;
    }
    virtual u8 vfunc_50() {
        return 0;
    }
    virtual u8 vfunc_54() {
        return 0;
    }
    virtual u32 vfunc_58() {
        return 0;
    }
    virtual u16 GetCardSlotType() {
        return 0;
    }
    virtual void SetName(const char *name) {
        mName = name;
    }
    virtual void SetPrice(s32 price) {
        mPrice = price;
    }
    virtual const char *UnresolveName(const char *names) {
        const char *name = mName;
        mName -= (u32) names;
        return name;
    }
    virtual void ResolveName(const char *names) {
        mName += (u32) names;
    }
};

class cConsumptionItem : public cItemBase {
public:
    /* 0C */ s32 mUnk_0C;
    /* 10 */

    virtual ItemType GetType() {
        return ITEM_CONSUMPTION;
    }
};

class cSundriesItem : public cItemBase {
public:
    virtual ItemType GetType() {
        return ITEM_SUNDRIES;
    }
};

class cCardItem : public cItemBase {
public:
    /* 0C */ u16 mUnk_0C;
    /* 0E */ u16 mCardSlotType;
    /* 10 */

    virtual ItemType GetType() {
        return ITEM_CARD;
    }
    virtual u32 vfunc_58() {
        return mUnk_0C;
    }
    virtual u16 GetCardSlotType() {
        return mCardSlotType;
    }
};

class cEventItem : public cItemBase {
public:
    virtual ItemType GetType() {
        return ITEM_EVENT;
    }
    virtual s32 GetMaxQuantity() {
        return 1;
    }
};

class cWeaponItem : public cItemBase {
public:
    /* 0C */ u32 mJobMask;
    /* 10 */ s16 mAttack;
    /* 12 */ u8 mUnk_12;
    /* 13 */ s8 mUnk_13;
    /* 14 */ s8 mUnk_14;
    /* 15 */ s8 mUnk_15;
    /* 16 */ s8 mUnk_16;
    /* 17 */ s8 mUnk_17;
    /* 18 */ s8 mUnk_18;
    /* 19 */ u8 mCardSlots;
    /* 1A */ u8 mUnk_1A;
    /* 1B */ u8 mUnk_1B;
    /* 1C */ u32 mUnk_1C;
    /* 20 */

    virtual s16 GetAttack() {
        return mAttack;
    }
    virtual s8 vfunc_30() {
        return mUnk_13;
    }
    virtual s8 vfunc_34() {
        return mUnk_14;
    }
    virtual s8 vfunc_38() {
        return mUnk_15;
    }
    virtual s8 vfunc_3C() {
        return mUnk_16;
    }
    virtual s8 vfunc_40() {
        return mUnk_17;
    }
    virtual s8 vfunc_44() {
        return mUnk_18;
    }
    virtual u8 GetCardSlots() {
        return mCardSlots;
    }
    virtual u32 GetJobMask() {
        return mJobMask;
    }
    virtual u8 vfunc_50() {
        return mUnk_1A;
    }
    virtual u8 vfunc_54() {
        return mUnk_1B;
    }
    virtual u32 vfunc_58() {
        return mUnk_1C;
    }
};

class cKnifeItem : public cWeaponItem {
public:
    virtual ItemType GetType() {
        return ITEM_KNIFE;
    }
    virtual s32 vfunc_1C() {
        return 0;
    }
    virtual EquipKind GetEquipSlot() {
        return EQUIP_RIGHT_HAND;
    }
};

class c1hSwordItem : public cWeaponItem {
public:
    virtual ItemType GetType() {
        return ITEM_1H_SWORD;
    }
    virtual s32 vfunc_1C() {
        return 0;
    }
    virtual EquipKind GetEquipSlot() {
        return EQUIP_RIGHT_HAND;
    }
};

class c2hSwordItem : public cWeaponItem {
public:
    virtual ItemType GetType() {
        return ITEM_2H_SWORD;
    }
    virtual s32 vfunc_1C() {
        return 0;
    }
    virtual EquipKind GetEquipSlot() {
        return EQUIP_BOTH_HANDS;
    }
};

class c1hSpearItem : public cWeaponItem {
public:
    virtual ItemType GetType() {
        return ITEM_1H_SPEAR;
    }
    virtual s32 vfunc_1C() {
        return 1;
    }
    virtual EquipKind GetEquipSlot() {
        return EQUIP_RIGHT_HAND;
    }
};

class c2hSpearItem : public cWeaponItem {
public:
    virtual ItemType GetType() {
        return ITEM_2H_SPEAR;
    }
    virtual s32 vfunc_1C() {
        return 1;
    }
    virtual EquipKind GetEquipSlot() {
        return EQUIP_BOTH_HANDS;
    }
};

class c1hAxItem : public cWeaponItem {
public:
    virtual ItemType GetType() {
        return ITEM_1H_AX;
    }
    virtual s32 vfunc_1C() {
        return 0;
    }
    virtual EquipKind GetEquipSlot() {
        return EQUIP_RIGHT_HAND;
    }
};

class c2hAxItem : public cWeaponItem {
public:
    virtual ItemType GetType() {
        return ITEM_2H_AX;
    }
    virtual s32 vfunc_1C() {
        return 0;
    }
    virtual EquipKind GetEquipSlot() {
        return EQUIP_BOTH_HANDS;
    }
};

class cClubItem : public cWeaponItem {
public:
    virtual ItemType GetType() {
        return ITEM_CLUB;
    }
    virtual s32 vfunc_1C() {
        return 2;
    }
    virtual EquipKind GetEquipSlot() {
        return EQUIP_RIGHT_HAND;
    }
};

class cRodItem : public cWeaponItem {
public:
    virtual ItemType GetType() {
        return ITEM_ROD;
    }
    virtual s32 vfunc_1C() {
        return 2;
    }
    virtual EquipKind GetEquipSlot() {
        return EQUIP_RIGHT_HAND;
    }
};

class cBowItem : public cWeaponItem {
public:
    virtual ItemType GetType() {
        return ITEM_BOW;
    }
    virtual s32 vfunc_1C() {
        return 1;
    }
    virtual EquipKind GetEquipSlot() {
        return EQUIP_BOTH_HANDS;
    }
};

class cKatarItem : public cWeaponItem {
public:
    virtual ItemType GetType() {
        return ITEM_KATAR;
    }
    virtual s32 vfunc_1C() {
        return 0;
    }
    virtual EquipKind GetEquipSlot() {
        return EQUIP_BOTH_HANDS;
    }
};

class cBookItem : public cWeaponItem {
public:
    virtual ItemType GetType() {
        return ITEM_BOOK;
    }
    virtual s32 vfunc_1C() {
        return 2;
    }
    virtual EquipKind GetEquipSlot() {
        return EQUIP_RIGHT_HAND;
    }
};

class cArrowItem : public cItemBase {
public:
    /* 0C */ s16 mAttack;
    /* 0E */ u8 mUnk_0E;
    /* 0F */ u8 mUnk_0F;
    /* 10 */ u32 mUnk_10;
    /* 14 */

    cArrowItem() :
        mUnk_0F(0) {}

    virtual ItemType GetType() {
        return ITEM_ARROW;
    }
    virtual s32 vfunc_1C() {
        return 1;
    }
    virtual EquipKind GetEquipSlot() {
        return EQUIP_ARROW;
    }
    virtual s16 GetAttack() {
        return mAttack;
    }
    virtual u8 vfunc_50() {
        return mUnk_0E;
    }
    virtual u32 vfunc_58() {
        return mUnk_10;
    }
};

class cProtectorItem : public cItemBase {
public:
    /* 0C */ u32 mJobMask;
    /* 10 */ s16 mDefense;
    /* 12 */ s16 mUnk_12;
    /* 14 */ s8 mUnk_14;
    /* 15 */ s8 mUnk_15;
    /* 16 */ s8 mUnk_16;
    /* 17 */ s8 mUnk_17;
    /* 18 */ s8 mUnk_18;
    /* 19 */ s8 mUnk_19;
    /* 1A */ u8 mCardSlots;
    /* 1B */ u8 mUnk_1B;
    /* 1C */ u32 mUnk_1C;
    /* 20 */

    virtual s8 vfunc_30() {
        return mUnk_14;
    }
    virtual s8 vfunc_34() {
        return mUnk_15;
    }
    virtual s8 vfunc_38() {
        return mUnk_16;
    }
    virtual s8 vfunc_3C() {
        return mUnk_17;
    }
    virtual s8 vfunc_40() {
        return mUnk_18;
    }
    virtual s8 vfunc_44() {
        return mUnk_19;
    }
    virtual u8 GetCardSlots() {
        return mCardSlots;
    }
    virtual u32 GetJobMask() {
        return mJobMask;
    }
    virtual u8 vfunc_54() {
        return mUnk_1B;
    }
    virtual u32 vfunc_58() {
        return mUnk_1C;
    }
};

class cShieldItem : public cProtectorItem {
public:
    virtual ItemType GetType() {
        return ITEM_SHIELD;
    }
    virtual EquipKind GetEquipSlot() {
        return EQUIP_LEFT_HAND;
    }
};

class cHelmetItem : public cProtectorItem {
public:
    virtual ItemType GetType() {
        return ITEM_HELMET;
    }
    virtual EquipKind GetEquipSlot() {
        return EQUIP_HELMET;
    }
};

class cArmorItem : public cProtectorItem {
public:
    virtual ItemType GetType() {
        return ITEM_ARMOR;
    }
    virtual EquipKind GetEquipSlot() {
        return EQUIP_ARMOR;
    }
};

class cCloakItem : public cProtectorItem {
public:
    virtual ItemType GetType() {
        return ITEM_CLOAK;
    }
    virtual EquipKind GetEquipSlot() {
        return EQUIP_CLOAK;
    }
};

class cShoesItem : public cProtectorItem {
public:
    virtual ItemType GetType() {
        return ITEM_SHOES;
    }
    virtual EquipKind GetEquipSlot() {
        return EQUIP_SHOES;
    }
};

class cAccessoryItem : public cProtectorItem {
public:
    virtual ItemType GetType() {
        return ITEM_ACCESSORY;
    }
    virtual EquipKind GetEquipSlot() {
        return EQUIP_ACCESSORY;
    }
};
