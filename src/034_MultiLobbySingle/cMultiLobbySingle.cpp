#include "Graphics/FadeManager.hpp"
#include "Menu/MenuInput.hpp"
#include "Menu/MenuMotion.hpp"
#include "Menu/MenuSizes.hpp"
#include "Menu/MultiLobby.hpp"
#include "Menu/MultiMenu.hpp"
#include "Network/Network.hpp"
#include "Script/CFlag.hpp"
#include "Sound/SoundManager.hpp"

namespace MultiMenu {
    static const MenuRect sButtons[] = {
        {224, 176, 255, 192}, {60, 48, 195, 72}, {60, 80, 195, 104},
        {60, 112, 195, 136},  {60, 64, 195, 86}, {60, 96, 195, 120},
    };

    class cMultiLobbySingle : public cFieldMenuMode {
    public:
        /* 0020 */ cMessage mMessage;
        /* 0048 */ cBuffer mMessageBuffer;
        /* 0054 */ cNtrPltRamBlk mTextPalette;
        /* 0074 */ cNtrBgChrVrmBlk mTextChars;
        /* 0098 */ u8 mText[32 * 24 * 32];
        /* 6098 */ cNtrObjChrVrmBlk mObjChars;
        /* 60BC */ cNtrPltRamBlk mObjPalette;
        /* 60DC */ MenuCells mCells;
        /* 60F4 */ MenuAnimations mAnimations;
        /* 610C */ cNtrPltRamBlk mBgPalette;
        /* 612C */ cNtrBgScrVrmBlk mBg1;
        /* 6158 */ cNtrBgChrVrmBlk mBg2Chars;
        /* 617C */ cNtrBgScrVrmBlk mBg2;
        /* 61A8 */ cNtrBgChrVrmBlk mBg3Chars;
        /* 61CC */ cNtrBgScrVrmBlk mBg3;
        /* 61F8 */ u8 mPage;
        /* 61F9 */ u8 mUnk_61F9;
        /* 61FA */ u8 mLastFloorOption;
        /* 61FC */ MenuMotion mMotion;
        /* 647C */

        cMultiLobbySingle();
        virtual ~cMultiLobbySingle();
        virtual void Init();
        virtual void AllocateScreens();
        virtual void LoadGraphics();
        virtual void FreeGraphics();
        virtual void Release();
        virtual void VBlank(s32 arg);
        virtual s32 Update(fx32 step);
        virtual s32 Draw();
        virtual void ResetButtons();
        virtual u8 HandleTouch(MenuTouch *touch, u8 result);
        virtual bool HitButton(MenuTouch *touch, u8 index);
        virtual bool CancelButton(MenuTouch *touch, u8 index);

        enum {
            MULTIPLAYER_LOBBY = false
        };
        void InitGraphics();
        void DrawText();
        void DrawButtons();
        void ClearText();
        void LoadPalette(cNtrPltRamBlk *block, const char *path);
        void SetPage(u8 page);
    };
    CHECK_MENU_SIZE(cMultiLobbySingle);

    cMultiLobbySingle::cMultiLobbySingle() :
        mMessage(40 * gGameData->GetTextCapacityMultiplier()),
        mMessageBuffer(0) {
        mMenuId     = 46;
        mNextMenuId = 46;
        mState      = 0;
    }

    cMultiLobbySingle::~cMultiLobbySingle() {
        this->Release();
    }

    void cMultiLobbySingle::Init() {
        if (mState != 0) {
            return;
        }
        this->InitGraphics();
        this->AllocateScreens();
        this->LoadGraphics();
        mLastFloorOption = gGameData->GetLastFloorOption();
        mState           = 6;
        this->SetPage(0);
    }

    typedef cMultiLobbySingle StartMenu;
} // namespace MultiMenu

#include "Menu/MultiStartGraphics.hpp"

namespace MultiMenu {
    s32 cMultiLobbySingle::Update(fx32 step) {
        switch (mState) {
            case 0:
                this->Init();
                break;
            case 1:
            case 2:
            case 3:
            case 4:
            case 6:
            case 9:
            case 10:
                break;
            case 7:
                mState = 8;
                break;
            case 8:
                return 60;
            case 5:
                mMotion.Update(FX32_ONE);
                break;
        }
        return 46;
    }

    u8 cMultiLobbySingle::HandleTouch(MenuTouch *touch, u8 result) {
        if (FadeManager::GetInstance()->mFading) {
            return 0;
        }
        if (mMotion.mSlots[0].type == 4 || mMotion.mSlots[1].type == 4 || mMotion.mSlots[2].type == 4) {
            return 0;
        }
        if (mPage == 0) {
            for (s32 i = 0; i < 2; ++i) {
                if (this->HitButton(touch, i + 4)) {
                    if ((touch->flags & MenuTouch::Down) && !(touch->flags & MenuTouch::Held)) {
                        MenuManager::GetInstance()->mPressedButton = i + 4;
                        MenuManager::GetInstance()->SetButtonState(i + 4, 1, 1);
                        result = 1;
                    }
                    if ((touch->flags & MenuTouch::Released) && MenuManager::GetInstance()->mPressedButton == i + 4) {
                        MenuManager::GetInstance()->SetButtonState(i + 4, 1, 0);
                        if (i == 0) {
                            OpenLobbyEquipment();
                            MenuManager::GetInstance()->SetCharacterSlot(Multiplayer::GetLocalPlayerId());
                            MenuManager::GetInstance()->SetMainPage(0);
                        } else if (i == 1) {
                            if (gGameData->mFloor == 0) {
                                this->SetPage(1);
                            } else {
                                this->SetPage(5);
                            }
                            gCharacterManager->SaveUnit(Multiplayer::GetLocalPlayerId());
                            gCharacterManager->CopyToLeader(Multiplayer::GetLocalPlayerId());
                        }
                        gSoundManager->PlaySound(0);
                    }
                }
            }
            if (gGameData->mMapType == GameData::MAP_TOWER_LOBBY && this->HitButton(touch, 0)) {
                if ((touch->flags & MenuTouch::Down) && !(touch->flags & MenuTouch::Held)) {
                    MenuManager::GetInstance()->SetButtonState(0, 1, 1);
                    MenuManager::GetInstance()->mPressedButton = 0;
                    result                                     = 1;
                }
                if ((touch->flags & MenuTouch::Released) && MenuManager::GetInstance()->mPressedButton == 0) {
                    MenuManager::GetInstance()->SetButtonState(0, 1, 0);
                    ReturnToFieldMenu();
                    gSoundManager->PlaySound(1);
                    gGameData->mFlags->Set(GameData::FLAG_RETURN_TO_TOWER_LOBBY);
                }
            }
        } else {
            if (this->HitButton(touch, 0)) {
                if ((touch->flags & MenuTouch::Down) && !(touch->flags & MenuTouch::Held)) {
                    MenuManager::GetInstance()->SetButtonState(0, 1, 1);
                    MenuManager::GetInstance()->mPressedButton = 0;
                    result                                     = 1;
                }
                if ((touch->flags & MenuTouch::Released) && MenuManager::GetInstance()->mPressedButton == 0) {
                    MenuManager::GetInstance()->SetButtonState(0, 1, 0);
                    this->SetPage(0);
                    gSoundManager->PlaySound(1);
                }
            }
            u8 count = mLastFloorOption + 1;
            for (s32 i = 0; i < count; ++i) {
                if (this->HitButton(touch, i + 1)) {
                    if ((touch->flags & MenuTouch::Down) && !(touch->flags & MenuTouch::Held)) {
                        MenuManager::GetInstance()->mPressedButton = i + 1;
                        MenuManager::GetInstance()->SetButtonState(i + 1, 1, 1);
                        result = 1;
                    }
                    if ((touch->flags & MenuTouch::Released) && MenuManager::GetInstance()->mPressedButton == i + 1) {
                        MenuManager::GetInstance()->SetButtonState(i + 1, 1, 0);
                        SelectStartingFloor(i);
                        this->SetPage(5);
                        gSoundManager->PlaySound(0);
                    }
                }
            }
        }
        return result;
    }

    s32 cMultiLobbySingle::Draw() {
        switch (mState) {
            case 8:
                return 1;
            case 4:
            case 5:
            case 6:
                this->ClearText();
                this->DrawText();
                this->DrawButtons();
                break;
            case 0:
            case 1:
            case 2:
            case 3:
            case 7:
            case 9:
            case 10:
                break;
        }
        return 0;
    }

    void cMultiLobbySingle::DrawText() {
        mMessage.SetMessage(10);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
        switch (mPage) {
            case 0:
                DrawLobbyActions(*this);
                break;
            case 1:
                DrawFloorOptions(*this, 70);
                break;
            case 5:
                break;
        }
    }

    void cMultiLobbySingle::DrawButtons() {
        s32 sequence;
        if (!mPage) {
            s16 y    = mMotion.mSlots[0].y + 64;
            sequence = MenuManager::GetInstance()->GetButtonState(4) ? 113 : 112;
            DrawMainCell(&mCells, &mAnimations, 60, y, mObjChars, mObjPalette, 2, (u8) sequence, 0);
            y        = mMotion.mSlots[1].y + 96;
            sequence = MenuManager::GetInstance()->GetButtonState(5) ? 113 : 112;
            DrawMainCell(&mCells, &mAnimations, 60, y, mObjChars, mObjPalette, 2, (u8) sequence, 0);
        } else {
            for (s32 i = 0; i < 3; ++i) {
                u8 palette;
                u16 tile;
                s16 x = sButtons[i + 1].left;
                s16 y = sButtons[i + 1].top + mMotion.mSlots[(s16) i].y;
                s32 seq;
                if (MenuManager::GetInstance()->GetButtonState(i + 1)) {
                    seq = 113;
                } else if (mLastFloorOption < i) {
                    seq = 114;
                } else {
                    seq = 112;
                }
                palette = mObjPalette.mFirstPalette;
                tile    = mObjChars.mTileOffset;
                MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, x, y, tile, palette, 2, (u8) seq, 0);
            }
        }
        if (gGameData->mMapType == GameData::MAP_TOWER_LOBBY || mPage == 1) {
            sequence = MenuManager::GetInstance()->GetButtonState(0);
            DrawMainCell(&mCells, &mAnimations, 224, 176, mObjChars, mObjPalette, 2, (u8) sequence, 0);
        } else {
            DrawMainCell(&mCells, &mAnimations, 224, 176, mObjChars, mObjPalette, 2, 121, 0);
        }
    }

    void cMultiLobbySingle::VBlank(s32 arg) {
        CopyMainGraphics(*this);
    }

    void cMultiLobbySingle::Release() {
        if (gGameData->mFlags->Test(GameData::FLAG_RETURN_TO_TOWER_LOBBY)) {
            gCharacterManager->RestoreParty(0);
            MenuManager::GetInstance()->RefreshFieldMenus();
        }
        this->FreeGraphics();
    }

    void cMultiLobbySingle::FreeGraphics() {
        FreeMainGraphics(*this);
    }

    void cMultiLobbySingle::ClearText() {
        MI_CpuClearFast(mText, sizeof(mText));
    }

    bool cMultiLobbySingle::HitButton(MenuTouch *touch, u8 index) {
        return HitMenuButton(sButtons, touch, index);
    }

    bool cMultiLobbySingle::CancelButton(MenuTouch *touch, u8 index) {
        return CancelMenuButton(*this, sButtons, touch, index);
    }

    void cMultiLobbySingle::LoadPalette(cNtrPltRamBlk *block, const char *path) {
        LoadMainPalette(block, path);
    }

    void cMultiLobbySingle::ResetButtons() {
        if (MenuManager::GetInstance()->mButtonsEnabled) {
            MenuManager::GetInstance()->mPressedButton = 0xFF;
            MenuManager::GetInstance()->SetButtonState(0, 1, 0);
            MenuManager::GetInstance()->SetButtonState(1, 1, 0);
            MenuManager::GetInstance()->SetButtonState(2, 1, 0);
            MenuManager::GetInstance()->SetButtonState(3, 1, 0);
            MenuManager::GetInstance()->SetButtonState(4, 1, 0);
            MenuManager::GetInstance()->SetButtonState(5, 1, 0);
        }
    }

    void cMultiLobbySingle::SetPage(u8 page) {
        mPage                                             = page;
        MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
        switch (mPage) {
            case 0:
                ShowLobbyActions(mMotion);
                break;
            case 1:
                ShowFloorOptions(mMotion);
                break;
            case 5:
                EnterDungeon();
                break;
        }
    }
} // namespace MultiMenu
