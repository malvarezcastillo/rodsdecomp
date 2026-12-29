#pragma once

namespace MultiMenu {
    void LotinMenu::vfunc_20(s32 arg) {
        if (mState == 5 || mState == 6 || mState == 10) {
            MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
            MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
        }
        if (mLoadedBackground != mBackground) {
            cBuffer buffer(0);
            switch (mBackground) {
                case 0:
                    buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis151e_stka_bg1_nsc.bin"));
                    break;
                case 1:
                    if (NETWORKED) {
                        buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1990_loti_bg1_nsc.bin"));
                    } else {
                        buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1525_qujo_bg1_nsc.bin"));
                    }
                    break;
                case 2:
                    buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1980_muts_bg1_nsc.bin"));
                    break;
                default:
                    return;
            }
            cNsc file(buffer.mData);
            CopyBgScreen(file, mBg2, mBg2Chars, mBgPalette, 2, false);
            mLoadedBackground = mBackground;
        }
    }

    void LotinMenu::vfunc_1C() {
        this->vfunc_18();
    }

    void LotinMenu::vfunc_18() {
        if (mObjChars.IsAllocated()) {
            this->ClearText();
            MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
            mMessageBuffer.Free();
            mSundriesBuffer.Free();
            mCardBuffer.Free();
            ReleaseMainTiles(*this);
            mPalette.Free();
            GX_SetVisiblePlane(GX_PLANEMASK_NONE);
        }
    }

    void LotinMenu::ClearText() {
        MI_CpuClearFast(mText, sizeof(mText));
    }

    bool LotinMenu::vfunc_60(MenuTouch *touch, u8 index) {
        return HitMenuButton(sButtons, touch, index);
    }

    bool LotinMenu::CheckButton(MenuTouch *touch, u8 index, u8 *result) {
        return CheckMenuButton(*this, touch, index, result);
    }

    inline bool CheckLotinRow(LotinMenu &menu, MenuTouch *touch, u8 first, u8 count, u8 *result, u8 *row) {
        for (u8 i = 0; i < count; ++i) {
            if (i + menu.mListPage * count >= menu.mCount) {
                break;
            }
            if (menu.vfunc_60(touch, i + first)) {
                if ((touch->flags & MenuTouch::Down) && !(touch->flags & MenuTouch::Held)) {
                    MenuManager *manager = MenuManager::GetInstance();
                    manager->SetButtonState(i + first, 1, 1);
                    MenuManager::GetInstance()->mPressedButton = i + first;
                    *result                                    = 1;
                }
                if ((touch->flags & MenuTouch::Released) && MenuManager::GetInstance()->mPressedButton == i + first) {
                    *row = i;
                    return true;
                }
            }
        }
        return false;
    }

    bool LotinMenu::CheckRow(MenuTouch *touch, u8 *result, u8 *row) {
        return CheckLotinRow(*this, touch, 7, 6, result, row);
    }

    bool LotinMenu::vfunc_64(MenuTouch *touch, u8 index) {
        return CancelMenuButton(*this, sButtons, touch, index);
    }

    void LotinMenu::LoadPalette(cNtrPltRamBlk *block, const char *path) {
        LoadMainPalette(block, path);
    }

    void LotinMenu::vfunc_58() {
        if (MenuManager::GetInstance()->mUnk_1013) {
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
            menu->mUnk_E9C                                        = 10;
            menu->mUnk_EBA                                        = true;
            FadeManager::GetInstance()->FadeOut(false, true, 0, 2);
            mShowDetails = true;
            return;
        }

        if (mItems[mIndex].mType == ITEM_CARD) {
            SetPartyDisplay(menu, false);
            this->GetDetails()->LoadBackground(5);
            menu->mUnk_EA0 = 5;
            this->GetDetails()->ShowCard(mItems[mIndex].mId);
        } else {
            menu->func_02063508((ItemType) (u8) mItems[mIndex].mType, mItems[mIndex].mId);
            menu->SetDetailItem(mItems[mIndex].mType, mItems[mIndex].mId, 0);
            this->GetDetails()->ResetCard();
            if (mItems[mIndex].mType == ITEM_CONSUMPTION) {
                this->GetDetails()->LoadBackground(0);
            } else if (mItems[mIndex].mType == ITEM_SUNDRIES) {
                this->GetDetails()->LoadBackground(2);
            } else {
                this->GetDetails()->LoadBackground(1);
            }
            menu->mUnk_EA0 = 4;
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
                menu->mUnk_EC0[i] = 0;
                menu->mUnk_EC3[i] = 0;
                menu->mUnk_EC6[i] = 0;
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
            bool equipped     = Preview::IsEquipped(i, mItems[mIndex].mType, mItems[mIndex].mId);
            menu->mUnk_EC0[i] = up;
            menu->mUnk_EC3[i] = down;
            menu->mUnk_EC6[i] = equipped;
        }
    }

} // namespace MultiMenu
