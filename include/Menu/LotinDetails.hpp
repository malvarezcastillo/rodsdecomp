#pragma once

namespace MultiMenu {
    bool LotinMenu::CancelButton(MenuTouch *touch, u8 index) {
        return CancelMenuButton(*this, sButtons, touch, index);
    }

    void LotinMenu::LoadPalette(cNtrPltRamBlk *block, const char *path) {
        LoadMainPalette(block, path);
    }

    void LotinMenu::ResetButtons() {
        if (MenuManager::GetInstance()->mButtonsEnabled) {
            MenuManager::GetInstance()->mPressedButton = 0xFF;
            EnableMenuButton(0);
            EnableMenuButton(FIRST_ACTION);
            EnableMenuButton(FIRST_ACTION + 1);
            EnableMenuButton(1);
            EnableMenuButton(2);
            EnableMenuButton(3);
            EnableMenuButton(4);
            EnableMenuButton(5);
            EnableMenuButton(6);
            if (NETWORKED) {
                EnableMenuButton(7);
            }
        }
    }

    void LotinMenu::SetPalette(u8 palette) {
        if (mCurrentPalette != palette) {
            mCurrentPalette = palette;
            MI_CpuCopy8((u8 *) mPalette.mData->pRawData + mCurrentPalette * 32, mPaletteAddress, 18);
        }
    }

    void LotinMenu::ShowDetails() {
        MenuManager *menu = MenuManager::GetInstance();
        this->CompareEquipment();
        if (MenuManager::GetInstance()->GetSubMenu()->mMenuId != 6) {
            MenuManager::GetInstance()->GetSubMenu()->mState      = 8;
            MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 6;
            MenuManager::GetInstance()->GetMainMenu()->mState     = 10;
            menu->mTransition                                     = 10;
            menu->mUnk_EBA                                        = true;
            FadeManager::GetInstance()->FadeOut(false, true, 0, 2);
            mShowDetails = true;
            return;
        }

        if (mItems[mIndex].mType == ITEM_CARD) {
            SetPartyDisplay(menu, false);
            this->GetDetails()->LoadBackground(5);
            menu->mDetailCategory = 5;
            this->GetDetails()->ShowCard(mItems[mIndex].mId);
        } else {
            menu->UpdateEquipEligibility((u8) mItems[mIndex].mType, mItems[mIndex].mId);
            menu->SetDetailItem(mItems[mIndex].mType, mItems[mIndex].mId, 0);
            this->GetDetails()->ResetCard();
            if (mItems[mIndex].mType == ITEM_CONSUMPTION) {
                this->GetDetails()->LoadBackground(0);
            } else if (mItems[mIndex].mType == ITEM_SUNDRIES) {
                this->GetDetails()->LoadBackground(2);
            } else {
                this->GetDetails()->LoadBackground(1);
            }
            menu->mDetailCategory = 4;
            this->GetDetails()->Refresh();
        }
        MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
    }

    void LotinMenu::CompareEquipment() {
        u8 i;
        MenuManager *menu = MenuManager::GetInstance();
        if (mItems[mIndex].mType == ITEM_CONSUMPTION || mItems[mIndex].mType == ITEM_SUNDRIES ||
            mItems[mIndex].mType == ITEM_CARD || mItems[mIndex].mType == ITEM_EVENT) {
            for (u8 i = 0; i < 3; ++i) {
                menu->mPartyStatsUp[i]   = 0;
                menu->mPartyStatsDown[i] = 0;
                menu->mPartyEquipped[i]  = 0;
            }
            return;
        }
        Equipment item;
        item.Init(mItems[mIndex].mType, mItems[mIndex].mId);
        for (i = 0; i < 3; ++i) {
            bool up = false, down = false;
            EquipSlot equip = Preview::ChooseSlot(i, (ItemType) item.mType);
            if (menu->mItemId != 0xff && Preview::CanEquip(i, mItems[mIndex].mType, mItems[mIndex].mId)) {
                Preview::Compare(i, equip, item, &up, &down);
            }
            bool equipped            = Preview::IsEquipped(i, mItems[mIndex].mType, mItems[mIndex].mId);
            menu->mPartyStatsUp[i]   = up;
            menu->mPartyStatsDown[i] = down;
            menu->mPartyEquipped[i]  = equipped;
        }
    }

} // namespace MultiMenu
