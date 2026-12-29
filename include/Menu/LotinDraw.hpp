#pragma once

extern u16 data_020c4cc0[4][5];

namespace MultiMenu {
    inline void DrawNextLabel(LotinMenu &menu) {
        s32 spacing = 24;
        s32 offset  = 0;
        if (data_020ddb30->mLanguage == 1) {
            spacing = 0;
            offset  = 6;
        }
        menu.mMessage.SetMessage(178);
        s32 y = MenuManager::GetInstance()->GetButtonState(0) ? 151 : 150;
        menu.DrawMessage(menu.mText, 32, 0, &menu.mMessage, false, 110 + offset, y, 0, spacing);
    }

    inline void DrawNextButton(LotinMenu &menu, u8 sequence) {
        u16 tile;
        u8 palette;

        palette = menu.mObjPalette.mFirstPalette;
        tile    = menu.mObjChars.mTileOffset;
        s32 y   = MenuManager::GetInstance()->GetButtonState(0) ? 145 : 144;
        MenuManager::GetInstance()->GetMainOam()->DrawCell(&menu.mCells, &menu.mAnimations, 104, y, tile, palette, 2, sequence,
                                                           0);
        palette = menu.mObjPalette.mFirstPalette;
        tile    = menu.mObjChars.mTileOffset;
        MenuManager::GetInstance()->GetMainOam()->DrawAnimation(&menu.mIcon, 228, 160, tile, palette, 2);
    }

    void LotinMenu::DrawIntro() {
        mMessage.SetMessage(27);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
        mMessage.SetMessage(16);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 29, 54, 0, 0);
        if (!NETWORKED || mPage == 1) {
            DrawNextLabel(*this);
            DrawNextButton(*this, MenuManager::GetInstance()->GetButtonState(0) ? 18 : 17);
        }
    }

    void LotinMenu::DrawExp() {
        mMessage.SetMessage(28);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
        DrawNextLabel(*this);
        mMessage.SetMessage(26);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 29, 54, 0, 0);
        mMessage.Format("%d\n\n%d", mBaseExp, mJobExp);
        this->DrawMessage(mText, 32, 12, &mMessage, false, 33, 70, 0, 12);
        DrawNextButton(*this, MenuManager::GetInstance()->GetButtonState(0) ? 18 : 17);
    }

    inline void DrawBonusMarkers(LotinMenu &menu, u8 row) {
        u8 i;
        u16 tile;
        u8 palette;
        for (i = 0; i < row; ++i) {
            palette = menu.mObjPalette.mFirstPalette;
            tile    = menu.mObjChars.mTileOffset;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&menu.mCells, &menu.mAnimations, 24, 40 + i * 24, tile, palette,
                                                               2, 122, 0);
        }
    }

    void LotinMenu::DrawBonuses() {
        mMessage.SetMessage(29);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
        DrawNextLabel(*this);
        u8 i   = 0;
        u8 row = 0;
        for (; i < 3; ++i) {
            ItemType type = (ItemType) mBonusTypes[i];
            if (type != (ItemType) 0xFF) {
                u16 id = mBonusIds[i];
                if (type == ITEM_CONSUMPTION) {
                    mCards.Format(cItemDatabase::GetInstance()->GetItem(type, id)->GetName());
                    this->DrawMessage(mText, 32, 0, &mCards, false, 33, 43 + row * 24, 0, 0);
                } else if (type == ITEM_SUNDRIES) {
                    mCards.Format(cItemDatabase::GetInstance()->GetItem(type, id)->GetName());
                    this->DrawMessage(mText, 32, 0, &mCards, false, 33, 43 + row * 24, 0, 0);
                } else if (type == ITEM_CARD) {
                    Inventory::GetInstance();
                    mCards.SetMessage(id);
                    this->DrawMessage(mText, 32, 0, &mCards, false, 33, 43 + row * 24, 0, 0);
                } else {
                    Inventory *inv = Inventory::GetInstance();
                    MenuManager::GetInstance()->mMenuMessage.Format(inv->GetItemName(type, id));
                    this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 33, 43 + row * 24, 0, 0);
                }
                ++row;
            }
        }
        DrawNextButton(*this, MenuManager::GetInstance()->GetButtonState(0) ? 18 : 17);
        DrawBonusMarkers(*this, row);
    }

    template <class T> void DrawLotinResults(T &menu) {
        u8 row;
        u8 skip;
        s32 i;
        ItemType type;
        u8 id;
        u8 next;
        menu.DrawTimer();
        menu.mMessage.SetMessage(30);
        menu.DrawMessage(menu.mText, 32, 1, &menu.mMessage, false, 10, 2, 0, 0);
        DrawNextLabel(menu);
        row  = 0;
        skip = menu.mListPage * 4;
        for (i = 0; i < menu.mCount; ++i) {
            if (row >= 4) {
                break;
            }
            if (menu.mItems[i].mState != LotinItem::TAKE) {
                continue;
            }
            if (skip) {
                --skip;
                continue;
            }
            type = menu.mItems[i].mType;
            id   = menu.mItems[i].mId;
            if (type == ITEM_CONSUMPTION) {
                menu.mCards.Format(cItemDatabase::GetInstance()->GetItem(type, id)->GetName());
                menu.DrawMessage(menu.mText, 32, 0, &menu.mCards, false, 33, 43 + row * 24, 0, 0);
            } else if (type == ITEM_SUNDRIES) {
                menu.mCards.Format(cItemDatabase::GetInstance()->GetItem(type, id)->GetName());
                menu.DrawMessage(menu.mText, 32, 0, &menu.mCards, false, 33, 43 + row * 24, 0, 0);
            } else if (type == ITEM_CARD) {
                Inventory::GetInstance();
                menu.mCards.SetMessage(id);
                menu.DrawMessage(menu.mText, 32, 0, &menu.mCards, false, 33, 43 + row * 24, 0, 0);
            } else {
                Inventory *inv = Inventory::GetInstance();
                MenuManager::GetInstance()->mMenuMessage.Format(inv->GetItemName(type, id));
                MenuManager *names = MenuManager::GetInstance();
                menu.DrawMessage(menu.mText, 32, 0, &names->mMenuMessage, false, 33, 43 + row * 24, 0, 0);
                s32 slots = Inventory::GetInstance()->GetCardSlotCount(type, id);
                if (slots) {
                    s32 sequence = data_020c4cc0[slots - 1][0];
                    DrawMainCell(&menu.mCells, &menu.mAnimations, 214, 40 + row * 24, menu.mObjChars, menu.mObjPalette, 1,
                                 sequence, 0);
                }
            }
            DrawMainCell(&menu.mCells, &menu.mAnimations, 24, 40 + row * 24, menu.mObjChars, menu.mObjPalette, 2, 122, 0);
            ++row;
        }
        next = MenuManager::GetInstance()->GetButtonState(0) ? 18 : 17;
        DrawNextButton(menu, next);
    }

    inline void DrawLotinActions(LotinMenu &menu, bool canContinue) {
        menu.mMessage.SetMessage(31);
        menu.DrawMessage(menu.mText, 32, 1, &menu.mMessage, false, 10, 2, 0, 0);
        if (menu.mMotion.mSlots[0].type != 4) {
            menu.mMessage.SetMessage(38);
            menu.DrawMessage(menu.mText, 32, 0, &menu.mMessage, false, 70, 70, 0, 0);
        }
        if (menu.mMotion.mSlots[1].type != 4) {
            menu.mMessage.SetMessage(canContinue ? 39 : 176);
            menu.DrawMessage(menu.mText, 32, 0, &menu.mMessage, false, 70, 102, 0, 0);
        }
        u16 tile;
        u8 palette;
        s16 y;
        s32 sequence;
        y = menu.mMotion.mSlots[0].y + 64;
        if (canContinue) {
            sequence = MenuManager::GetInstance()->GetButtonState(13) ? 113 : 112;
        } else {
            sequence = 114;
        }
        palette = menu.mObjPalette.mFirstPalette;
        tile    = menu.mObjChars.mTileOffset;
        MenuManager::GetInstance()->GetMainOam()->DrawCell(&menu.mCells, &menu.mAnimations, 60, y, tile, palette, 2,
                                                           (u8) sequence, 0);
        s16 exitY = menu.mMotion.mSlots[1].y + 96;
        u16 exitTile;
        u8 exitPalette;
        sequence    = MenuManager::GetInstance()->GetButtonState(14) ? 113 : 112;
        exitPalette = menu.mObjPalette.mFirstPalette;
        exitTile    = menu.mObjChars.mTileOffset;
        MenuManager::GetInstance()->GetMainOam()->DrawCell(&menu.mCells, &menu.mAnimations, 60, exitY, exitTile, exitPalette,
                                                           2, (u8) sequence, 0);
        palette = menu.mObjPalette.mFirstPalette;
        tile    = menu.mObjChars.mTileOffset;
        MenuManager::GetInstance()->GetMainOam()->DrawCell(&menu.mCells, &menu.mAnimations, 224, 176, tile, palette, 2, 121,
                                                           0);
    }

    inline void DrawLotinRetry(LotinMenu &menu, u8 first) {
        menu.mMessage.SetMessage(31);
        menu.DrawMessage(menu.mText, 32, 1, &menu.mMessage, false, 10, 2, 0, 0);
        menu.mMessage.SetMessage(25);
        menu.DrawMessage(menu.mText, 32, 1, &menu.mMessage, false, 29, 43, 0, 0);
        {
            s32 offset;
            s32 spacing = 24;
            offset      = 8;
            if (data_020ddb30->mLanguage == 1) {
                offset  = 8;
                spacing = 0;
            }
            menu.mMessage.SetMessage(179);
            s32 y = MenuManager::GetInstance()->GetButtonState(first) ? 151 : 150;
            menu.DrawMessage(menu.mText, 32, 0, &menu.mMessage, false, 70 + offset, y, 0, spacing);
        }
        {
            s32 offset = 0;
            if (data_020ddb30->mLanguage == 1) {
                offset = 12;
            }
            menu.mMessage.SetMessage(180);
            s32 y = MenuManager::GetInstance()->GetButtonState(first + 1) ? 151 : 150;
            menu.DrawMessage(menu.mText, 32, 0, &menu.mMessage, false, 150 + offset, y, 0, 0);
        }
        u8 rightSequence;
        u16 rightTile;
        u8 rightPalette;
        {
            u16 tile;
            u8 palette;
            u8 sequence = MenuManager::GetInstance()->GetButtonState(first) ? 18 : 17;
            palette     = menu.mObjPalette.mFirstPalette;
            tile        = menu.mObjChars.mTileOffset;
            s32 y       = MenuManager::GetInstance()->GetButtonState(first) ? 145 : 144;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&menu.mCells, &menu.mAnimations, 64, y, tile, palette, 2,
                                                               sequence, 0);
        }
        {
            rightSequence = MenuManager::GetInstance()->GetButtonState(first + 1) ? 18 : 17;
            rightPalette  = menu.mObjPalette.mFirstPalette;
            rightTile     = menu.mObjChars.mTileOffset;
            s32 y         = MenuManager::GetInstance()->GetButtonState(first + 1) ? 145 : 144;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&menu.mCells, &menu.mAnimations, 144, y, rightTile,
                                                               rightPalette, 2, rightSequence, 0);
        }
    }
} // namespace MultiMenu
