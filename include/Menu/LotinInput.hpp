#pragma once

namespace MultiMenu {
    void LotinMenu::VBlank(s32 arg) {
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

    void LotinMenu::Release() {
        this->FreeGraphics();
    }

    void LotinMenu::FreeGraphics() {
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

    bool LotinMenu::HitButton(MenuTouch *touch, u8 index) {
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
            if (menu.HitButton(touch, first + i)) {
                if ((touch->flags & MenuTouch::Down) && !(touch->flags & MenuTouch::Held)) {
                    MenuManager *manager = MenuManager::GetInstance();
                    manager->SetButtonState(first + i, 1, 1);
                    MenuManager::GetInstance()->mPressedButton = first + i;
                    *result                                    = 1;
                }
                if ((touch->flags & MenuTouch::Released) && MenuManager::GetInstance()->mPressedButton == first + i) {
                    *row = i;
                    return true;
                }
            }
        }
        return false;
    }

} // namespace MultiMenu
