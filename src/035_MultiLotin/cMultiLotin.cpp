#include "058_FieldDetails/cFieldDetails.hpp"
#include "Graphics/FadeManager.hpp"
#include "Item/cItemDatabase.hpp"
#include "Menu/EquipmentPreview.hpp"
#include "Menu/LotinRewards.hpp"
#include "Menu/MenuInput.hpp"
#include "Menu/MenuMotion.hpp"
#include "Menu/MenuSizes.hpp"
#include "Menu/MultiMenu.hpp"
#include "Network/Network.hpp"
#include "Script/CFlag.hpp"
#include "Sound/SoundManager.hpp"

#pragma thumb on

namespace MultiMenu {
    template <class T> void DrawLotinResults(T &menu);
    class cMultiLotin;
    typedef cMultiLotin LotinMenu;
    typedef LotinRewards<LotinMenu> Rewards;
    typedef EquipmentPreview<LotinMenu> Preview;

    template struct LotinRewards<LotinMenu>;
} // namespace MultiMenu

template bool EquipmentPreview<MultiMenu::LotinMenu>::CanEquip(u8, ItemType, s32);
template void EquipmentPreview<MultiMenu::LotinMenu>::Compare(u8, EquipSlot, Equipment, bool *, bool *);
template bool EquipmentPreview<MultiMenu::LotinMenu>::IsEquipped(u8, ItemType, u8);
template EquipSlot EquipmentPreview<MultiMenu::LotinMenu>::ChooseSlot(u8, ItemType);
template u16 EquipmentPreview<MultiMenu::LotinMenu>::PreviewAttack(u8, EquipSlot, Equipment);
namespace MultiMenu {
    static const MenuRect sButtons[] = {
        {104, 144, 160, 168}, {228, 24, 255, 43},  {0, 24, 27, 43},      {16, 168, 63, 185}, {80, 168, 143, 185},
        {160, 168, 207, 185}, {64, 144, 112, 168}, {144, 144, 192, 168}, {32, 24, 191, 39},  {32, 96, 191, 111},
        {16, 40, 239, 95},    {16, 112, 239, 167}, {24, 80, 231, 95},    {24, 96, 231, 111}, {24, 112, 231, 127},
        {24, 128, 231, 143},  {68, 64, 203, 86},   {68, 96, 203, 120},
    };

    class cMultiLotin : public cFieldMenuMode {
    public:
        /* 0020 */ cMessage mMessage;
        /* 0048 */ cBuffer mMessageBuffer;
        /* 0054 */ cMessage mSundries;
        /* 007C */ cBuffer mSundriesBuffer;
        /* 0088 */ cMessage mCards;
        /* 00B0 */ cBuffer mCardBuffer;
        /* 00BC */ cNtrPltRamBlk mTextPalette;
        /* 00DC */ cNtrBgChrVrmBlk mTextChars;
        /* 0100 */ u8 mText[32 * 24 * 32];
        /* 6100 */ cNtrObjChrVrmBlk mObjChars;
        /* 6124 */ cNtrPltRamBlk mObjPalette;
        /* 6144 */ MenuPalette mPalette;
        /* 615C */ u16 *mPaletteAddress;
        /* 6160 */ u8 mCurrentPalette;
        /* 6164 */ MenuCells mCells;
        /* 617C */ MenuAnimations mAnimations;
        /* 6194 */ cG2DCellAnim mPageRight;
        /* 6200 */ cG2DCellAnim mPageLeft;
        /* 626C */ cG2DCellAnim mIcon;
        /* 62D8 */ cG2DCellAnim mRollAnim;
        /* 6344 */ cNtrPltRamBlk mBgPalette;
        /* 6364 */ cNtrBgScrVrmBlk mBg1;
        /* 6390 */ cNtrBgChrVrmBlk mBg2Chars;
        /* 63B4 */ cNtrBgScrVrmBlk mBg2;
        /* 63E0 */ cNtrBgChrVrmBlk mBg3Chars;
        /* 6404 */ cNtrBgScrVrmBlk mBg3;
        /* 6430 */ u8 mPage;
        /* 6431 */ u8 mBackground;
        /* 6432 */ u8 mLoadedBackground;
        /* 6434 */ fx32 mDelay;
        /* 6438 */ LotinItem mItems[17];
        /* 6504 */ u8 mCount;
        /* 6505 */ u8 mPageCount;
        /* 6506 */ u8 mListPage;
        /* 6507 */ u8 mIndex;
        /* 6508 */ u8 mLastRoll;
        /* 6509 */ bool mShowDetails;
        /* 650A */ s16 mRemaining;
        /* 650C */ u8 mChoices[3];
        /* 650F */ u8 mLocalId;
        /* 6510 */ u8 mPaletteFrame;
        /* 6512 */ u16 mPaletteTimer;
        /* 6514 */ u16 mPlayers;
        /* 6516 */ u16 mReceived;
        /* 6518 */ u16 mReady;
        /* 651A */ bool mHasRoll[3][16];
        /* 654A */ s16 mHighest[16];
        /* 656A */ u16 mWinner[16];
        /* 658A */ s16 mRolls[3][16];
        /* 65EA */ u16 mSendIndex;
        /* 65EC */ u16 mWait;
        /* 65F0 */ OSTick mWaitStart;
        /* 65F8 */ u16 mBonusTypes[3];
        /* 65FE */ u16 mBonusIds[3];
        /* 6604 */ s32 mBaseExp;
        /* 6608 */ s32 mJobExp;
        /* 660C */ MenuMotion mMotion;
        /* 688C */ bool mAllDecided;
        /* 6890 */ OSTick mStartTime;
        /* 6898 */

        cMultiLotin();
        virtual ~cMultiLotin();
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

        void InitGraphics();
        void UpdateRolls(fx32 step);
        void SetPage(u8 page);
        void DrawIntro();
        void DrawExp();
        void DrawBonuses();
        void DrawItems();
        void DrawContinue();
        void DrawSave();
        void DrawRetry();
        void DrawExit();
        void DrawTimer();
        void ClearText();
        bool CheckButton(MenuTouch *touch, u8 index, u8 *result);
        bool CheckRow(MenuTouch *touch, u8 first, u8 count, u8 *result, u8 *row);
        void LoadPalette(cNtrPltRamBlk *block, const char *path);
        void SetPalette(u8 palette);
        void ShowDetails();
        void CompareEquipment();

        enum {
            NETWORKED    = true,
            FIRST_ACTION = 16,
            WAITING      = 400,
            ROLL_WAITING = 3100,
            DISPLAY_TIME = 600 * FX32_ONE
        };
        void InitIcons() {
            mIcon.Init(mCells.mData, mAnimations.mData, NULL);
            mIcon.SetSequence(52, true);
            mRollAnim.Init(mCells.mData, mAnimations.mData, NULL);
            mRollAnim.SetSequence(139, true);
        }
        cFieldDetails *GetDetails() {
            return static_cast<cFieldDetails *>(MenuManager::GetInstance()->GetSubMenu());
        }
        void ExchangeItems();
        void UpdateTimer();
        void ExchangeRolls();
        void UpdateVotes();
        void WaitForExit();
        void FinishSelection();
        void ResolveVotes();
        void FinishVote();

        static bool IsLocal() {
            bool active = false;
            if (Multiplayer::GetInstance()) {
                active = Multiplayer::GetInstance()->mMode == Multiplayer::MODE_LOCAL;
            }
            return active;
        }
        static bool IsWifi() {
            bool active = false;
            if (Multiplayer::GetInstance()) {
                active = Multiplayer::GetInstance()->mMode == Multiplayer::MODE_WIFI;
            }
            return active;
        }

        OSTick Elapsed() const {
            OSTick now = OS_GetTick();
            return mStartTime > now ? now + mStartTime : now - mStartTime;
        }
        void ResetExchange(u16 wait) {
            mReceived = 0;
            mReady    = 0;
            mWait     = wait;
        }
        void BeginRoll(s32 index) {
            mItems[index].mState = LotinItem::ROLL_ONES;
            mItems[index].mRoll  = 0;
            mDelay               = 5 * FX32_ONE;
        }
        void RecordRoll(s32 index) {
            if (mHighest[index] < mItems[index].mRoll) {
                mHighest[index] = mItems[index].mRoll;
                mWinner[index]  = mLocalId;
            }
            mHasRoll[mLocalId][index] = true;
            mRolls[mLocalId][index]   = mItems[index].mRoll;
        }
        void Advance(fx32 step, u8 page) {
            if (mDelay > 0) {
                mDelay -= step;
            } else {
                this->SetPage(page);
            }
        }
        template <int Packet, int Time> inline void CheckReady();
        inline void SendCountdown(u16 time);
        inline void ReadCountdown();
        inline void ReceiveVotes();
    };
    CHECK_MENU_SIZE(cMultiLotin);

    cMultiLotin::cMultiLotin() :
        mMessage(64 * gGameData->GetTextCapacityMultiplier()),
        mMessageBuffer(0),
        mSundries(40 * gGameData->GetTextCapacityMultiplier()),
        mSundriesBuffer(0),
        mCards(40 * gGameData->GetTextCapacityMultiplier()),
        mCardBuffer(0) {
        mStartTime  = OS_GetTick();
        mMenuId     = 47;
        mNextMenuId = 47;
        mState      = 0;
    }

    cMultiLotin::~cMultiLotin() {
        this->Release();
    }

    void cMultiLotin::Init() {
        if (mState != 0) {
            return;
        }
        this->InitGraphics();
        this->AllocateScreens();
        this->LoadGraphics();
        mState            = 6;
        mLoadedBackground = 0;
        if (MenuManager::GetInstance()->mPreviousMainMenuId == 26) {
            this->SetPage(10);
        } else if (MenuManager::GetInstance()->mPreviousMainMenuId == 25 ||
                   MenuManager::GetInstance()->mPreviousMainMenuId == 28) {
            this->SetPage(8);
        } else {
            MenuManager::GetInstance()->mShowLinkLevel = true;
            mLocalId                                   = Multiplayer::GetLocalPlayerId();
            mPlayers                                   = Multiplayer::GetInstance()->GetAidBitmap();
            mReceived                                  = 0;
            mReady                                     = 0;
            for (u32 i = 0; i < 16; ++i) {
                mHighest[i] = 0;
                mWinner[i]  = 3;
            }
            Rewards::Load(gGameData->mFloor / 5 - 1, mItems, &mCount, &mBaseExp, &mJobExp, mBonusTypes, mBonusIds);
            for (u8 i = 0; i < 3; ++i) {
                if (Rewards::SkipBonus((ItemType) mBonusTypes[i], mBonusIds[i])) {
                    mBonusTypes[i] = 0xFF;
                }
            }
            for (u32 i = 0; i < 3; ++i) {
                for (u32 j = 0; j < 16; ++j) {
                    mHasRoll[i][j] = false;
                }
            }
            mSendIndex   = 0;
            mWait        = WAITING;
            mWaitStart   = 0;
            mPageCount   = (mCount - 1) / 2 + 1;
            mListPage    = 0;
            mIndex       = 0;
            mLastRoll    = 0;
            mShowDetails = false;
            for (u32 i = 0; i < 3; ++i) {
                mChoices[i] = 2;
            }
            mPaletteTimer = 0;
            mPaletteFrame = 0;
            memset(mRolls, 0, sizeof(mRolls));
            mAllDecided = false;
            RestoreParty(true);
            this->SetPage(0);
            if (MenuManager::GetInstance()->mTimeLimit == 0xFFFF) {
                MenuManager::GetInstance()->mTimeLimit = 301;
            }
        }
        MenuManager::GetInstance()->mItemId = 0;
    }
} // namespace MultiMenu

#include "Menu/LotinGraphics.hpp"

namespace MultiMenu {
    s32 cMultiLotin::Update(fx32 step) {
        if (IsLocal()) {
            Multiplayer::GetInstance()->CheckLocalError();
        } else if (IsWifi()) {
            Multiplayer::GetInstance()->CheckWifiError();
        }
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
                break;
            case 7:
                mState = 8;
                break;
            case 8:
                return 60;
            case 5:
                mMotion.Update(FX32_ONE);
                mPageRight.Tick(FX32_ONE);
                mPageLeft.Tick(FX32_ONE);
                mIcon.Tick(FX32_ONE);
                mRollAnim.Tick(FX32_ONE);
                switch (mPage) {
                    case 0:
                        this->ExchangeItems();
                        break;
                    case 1:
                        this->UpdateTimer();
                        this->ExchangeRolls();
                        this->Advance(step, 2);
                        break;
                    case 2:
                        this->UpdateTimer();
                        this->ExchangeRolls();
                        this->Advance(step, 3);
                        break;
                    case 3:
                        this->UpdateTimer();
                        this->ExchangeRolls();
                        this->Advance(step, 4);
                        break;
                    case 4:
                        this->UpdateTimer();
                        this->UpdateRolls(step);
                        this->ExchangeRolls();
                        break;
                    case 5:
                        this->UpdateTimer();
                        this->Advance(step, 5);
                        break;
                    case 6:
                        this->UpdateTimer();
                        this->UpdateVotes();
                        break;
                    case 9:
                        this->UpdateTimer();
                        this->WaitForExit();
                        break;
                    case 7:
                    case 8:
                    case 10:
                        break;
                }
                break;
            case 10:
                if (mShowDetails) {
                    s32 next          = MenuManager::GetInstance()->GetSubMenu()->mNextMenuId;
                    MenuManager *menu = MenuManager::GetInstance();
                    menu->LoadMenu(true, next);
                    if (mItems[mIndex].mType == ITEM_CARD) {
                        SetPartyDisplay(MenuManager::GetInstance(), false);
                        MenuManager::GetInstance()->mDetailCategory = 5;
                    } else {
                        MenuManager *details = MenuManager::GetInstance();
                        details->UpdateEquipEligibility((u8) mItems[mIndex].mType, mItems[mIndex].mId);
                        ItemType type;
                        u8 id = mItems[mIndex].mId;
                        type  = mItems[mIndex].mType;
                        MenuManager::GetInstance()->SetDetailItem(type, id, 0);
                        MenuManager::GetInstance()->mDetailCategory = 4;
                    }
                    MenuManager::GetInstance()->GetSubMenu()->Init();
                    if (mItems[mIndex].mType == ITEM_CARD) {
                        this->GetDetails()->ShowCard(mItems[mIndex].mId);
                    }
                    MenuManager::GetInstance()->GetSubMenu()->mState = 5;
                    FadeManager::GetInstance()->FadeIn(false, true, 2);
                    mState                                  = 5;
                    MenuManager::GetInstance()->mTransition = 5;
                } else {
                    MenuManager::GetInstance()->LoadMenu(true, 7);
                    MenuManager::GetInstance()->GetSubMenu()->Init();
                    MenuManager::GetInstance()->GetSubMenu()->mState = 5;
                    FadeManager::GetInstance()->FadeIn(false, true, 2);
                    mState                                  = 5;
                    MenuManager::GetInstance()->mTransition = 5;
                    MenuManager::GetInstance()->ResetTime();
                    MenuManager::GetInstance()->mTimeLimit = 301;
                    mWait                                  = 400;
                    mWaitStart                             = 0;
                    this->SetPage(5);
                    mListPage  = 0;
                    mStartTime = OS_GetTick();
                }
                break;
        }
        return 47;
    }

    void cMultiLotin::UpdateRolls(fx32 step) {
        u8 decided   = 0;
        bool advance = false;
        for (u8 i = 0; i < mCount; ++i) {
            if (mItems[i].mState == LotinItem::ROLL_ONES) {
                mItems[i].mRoll = RandomRangeInclusive(1, 999);
                if (mDelay > 0) {
                    mDelay -= step;
                } else {
                    mItems[i].mState = LotinItem::ROLL_TENS;
                    mDelay           = 5 * FX32_ONE;
                }
            } else if (mItems[i].mState == LotinItem::ROLL_TENS) {
                s16 ones = mItems[i].mRoll % 10;

                mItems[i].mRoll = ones + (s16) RandomRangeInclusive(1, 99) * 10;
                if (mDelay > 0) {
                    mDelay -= step;
                } else {
                    mItems[i].mState = LotinItem::ROLL_HUNDREDS;
                    mDelay           = 25 * FX32_ONE;
                }
            } else if (mItems[i].mState == LotinItem::ROLL_HUNDREDS) {
                if (mDelay > 20 * FX32_ONE) {
                    s16 rest = mItems[i].mRoll % 100;
                    if (rest) {
                        mItems[i].mRoll = rest + (s16) RandomRangeInclusive(0, 9) * 100;
                    } else {
                        mItems[i].mRoll = rest + (s16) RandomRangeInclusive(1, 9) * 100;
                    }
                }
                if (mDelay > 0) {
                    mDelay -= step;
                } else {
                    mItems[i].mState = LotinItem::ROLLED;
                    advance          = true;
                    this->RecordRoll(i);
                    mLastRoll = i;
                }
            }
            if (mItems[i].mState == LotinItem::PASSING) {
                if (mDelay > 0) {
                    mDelay -= step;
                } else {
                    advance               = true;
                    mItems[i].mState      = LotinItem::PASS;
                    mHasRoll[mLocalId][i] = true;
                    mLastRoll             = i;
                }
            } else if (mItems[i].mState == LotinItem::ROLLED || mItems[i].mState == LotinItem::PASS) {
                ++decided;
            }
        }
        if (advance) {
            s16 next = Rewards::FindNext(mItems, mIndex, mCount);
            if (next != -1) {
                mListPage = next / 2;
                mIndex    = next;
                this->ShowDetails();
            }
        }
        if (decided == mCount) {
            mAllDecided = true;
        }
    }

    u8 cMultiLotin::HandleTouch(MenuTouch *touch, u8 result) {
        if (FadeManager::GetInstance()->mFading) {
            return 0;
        }
        if (mMotion.mSlots[0].type == 4 || mMotion.mSlots[1].type == 4) {
            return 0;
        }
        if ((mPage == 1 || mPage == 2 || mPage == 3 || mPage == 5) && this->CheckButton(touch, 0, &result)) {
            switch (mPage) {
                case 0:
                    break;
                case 1:
                    this->SetPage(2);
                    break;
                case 2:
                    this->SetPage(3);
                    break;
                case 3:
                    this->SetPage(4);
                    break;
                case 5:
                    this->SetPage(5);
                    break;
            }
            gSoundManager->PlaySound(0);
        }
        if (mItems[mIndex].mState != LotinItem::ROLL_ONES && mItems[mIndex].mState != LotinItem::ROLL_TENS &&
            mItems[mIndex].mState != LotinItem::ROLL_HUNDREDS) {
            if (mPage == 4 && this->CheckButton(touch, 2, &result)) {
                mListPage = (mListPage + mPageCount - 1) % mPageCount;
                mIndex    = mListPage * 2;
                this->ShowDetails();
                gSoundManager->PlaySound(0);
            }
            if (mPage == 4 && this->CheckButton(touch, 1, &result)) {
                mListPage = (mListPage + 1) % mPageCount;
                mIndex    = mListPage * 2;
                this->ShowDetails();
                gSoundManager->PlaySound(0);
            }
            u8 row;
            if (mPage == 4 && this->CheckRow(touch, 8, 2, &result, &row)) {
                mIndex = mListPage * 2 + row;
                this->ShowDetails();
                gSoundManager->PlaySound(3);
            }
            if (mPage == 4 && this->CheckRow(touch, 10, 2, &result, &row)) {
                mIndex = mListPage * 2 + row;
                this->ShowDetails();
                gSoundManager->PlaySound(3);
            }
            if (mItems[mIndex].mState == LotinItem::PENDING && mPage == 4 && mWait == ROLL_WAITING &&
                this->CheckButton(touch, 3, &result)) {
                mItems[mIndex].mState = LotinItem::ROLL_ONES;
                mItems[mIndex].mRoll  = 0;
                mDelay                = 5 * FX32_ONE;
                gSoundManager->PlaySound(0);
                this->ShowDetails();
            }
            if (!mAllDecided && mPage == 4 && mWait == ROLL_WAITING && this->CheckButton(touch, 4, &result)) {
                for (s32 i = mListPage * 2; i < (mListPage + 1) * 2 && i < mCount; ++i) {
                    if (mItems[i].mState == LotinItem::PENDING) {
                        this->BeginRoll(i);
                    }
                }
                for (s32 i = 0; i < mCount; ++i) {
                    if (mItems[i].mState == LotinItem::PENDING) {
                        mItems[i].mState = LotinItem::ROLLED;
                        mItems[i].mRoll  = RandomRangeInclusive(1, 999);
                        this->RecordRoll(i);
                    }
                }
                gSoundManager->PlaySound(0);
                this->ShowDetails();
            }
            if (mItems[mIndex].mState == LotinItem::PENDING && mPage == 4 && mWait == ROLL_WAITING &&
                this->CheckButton(touch, 5, &result)) {
                mItems[mIndex].mState = LotinItem::PASSING;
                mItems[mIndex].mRoll  = 0;
                mDelay                = 10 * FX32_ONE;
                gSoundManager->PlaySound(0);
                this->ShowDetails();
            }
        }
        if (mPage == 6 && this->CheckButton(touch, 16, &result) && mReceived != mPlayers) {
            mChoices[mLocalId] = 0;
            mReceived |= 1 << mLocalId;
            gSoundManager->PlaySound(0);
        }
        if (mPage == 6 && this->CheckButton(touch, 17, &result) && mReceived != mPlayers) {
            mChoices[mLocalId] = 1;
            mReceived |= 1 << mLocalId;
            gSoundManager->PlaySound(0);
        }
        if (mPage == 8 && this->CheckButton(touch, 6, &result)) {
            this->SetPage(10);
            gSoundManager->PlaySound(0);
        }
        if (mPage == 8 && this->CheckButton(touch, 7, &result)) {
            this->SetPage(7);
            gSoundManager->PlaySound(1);
        }
        return result;
    }

    void cMultiLotin::SetPage(u8 page) {
        GameData *game = GetGameData();
        Multiplayer::GetInstance();
        mPage                                             = page;
        MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
        switch (mPage) {
            case 0:
            case 1:
                MenuManager::GetInstance()->mFieldTextId = 7;
                mBackground                              = 0;
                mDelay                                   = DISPLAY_TIME;
                break;
            case 2: {
                MenuManager::GetInstance()->mFieldTextId = 8;
                mBackground                              = 0;
                mDelay                                   = DISPLAY_TIME;
                cCharacter *character                    = gCharacterManager->GetCharacter(mLocalId);
                if (character) {
                    gCharacterManager->AddExp(character->GetId(), mBaseExp, false, true);
                    gCharacterManager->AddExp(character->GetId(), mJobExp, true, true);
                }
                cCharacterManager *characters = gCharacterManager;
                characters->SaveUnit(Multiplayer::GetLocalPlayerId());
                characters->CopyToLeader(Multiplayer::GetLocalPlayerId());
                break;
            }
            case 3:
                if (mBonusTypes[0] != 0xFF || mBonusTypes[1] != 0xFF || mBonusTypes[2] != 0xFF) {
                    MenuManager::GetInstance()->mFieldTextId = 9;
                    mBackground                              = 0;
                    mDelay                                   = DISPLAY_TIME;
                    for (u8 i = 0; i < 3; ++i) {
                        if (mBonusTypes[i] != 0xFF) {
                            Rewards::AddBonus((ItemType) mBonusTypes[i], mBonusIds[i]);
                        }
                    }
                } else {
                    this->SetPage(4);
                }
                break;
            case 4:
                MenuManager::GetInstance()->mFieldTextId = 10;
                mBackground                              = 1;
                break;
            case 5:
                if (mRemaining > 0) {
                    MenuManager::GetInstance()->mFieldTextId = 11;
                    mBackground                              = 0;
                    mDelay                                   = DISPLAY_TIME;
                    mRemaining -= 4;
                    ++mListPage;
                } else {
                    mReceived = 0;
                    SetPartyDisplay(MenuManager::GetInstance(), true);
                    this->SetPage(6);
                }
                break;
            case 6:
                if (game->mFloor >= 50) {
                    if (!IsLocal()) {
                        if (WifiConnection::GetInstance()->mMatchMode == 1) {
                            game->mFloor = 126;
                        }
                        mDelay = DISPLAY_TIME;
                    }
                    mReceived |= 1 << mLocalId;
                    this->SetPage(9);
                } else {
                    mMotion.MoveY(4, -16, 6, 0, 0, true);
                    mMotion.MoveY(4, -48, 6, 0, 1, true);
                    MenuManager::GetInstance()->mFieldTextId = 12;
                    mBackground                              = 2;
                    mDelay                                   = DISPLAY_TIME;
                }
                break;
            case 7:
                MenuManager::GetInstance()->mFieldTextId = 13;
                if (game->mMultiplayerMode == Multiplayer::MODE_LOCAL) {
                    Multiplayer::GetInstance()->mMode = Multiplayer::MODE_NONE;
                    Multiplayer::GetInstance()->StopLocal(0);
                    Rewards::OpenSave(47);
                } else if (game->mMultiplayerMode == Multiplayer::MODE_WIFI) {
                    Multiplayer::GetInstance()->DisconnectWifi();
                    MenuManager::GetInstance()->mFieldTextId = 18;
                    MenuManager::GetInstance()->ChangeMenus(56, 7);
                }
                break;
            case 8:
                MenuManager::GetInstance()->mFieldTextId = 13;
                mBackground                              = 0;
                break;
            case 9:
                MenuManager::GetInstance()->mFieldTextId = 15;
                mBackground                              = 0;
                break;
            case 10:
                if (game->mMultiplayerMode == Multiplayer::MODE_LOCAL) {
                    ChangeMainMenu(45);
                } else if (IsWifi()) {
                    ChangeMainMenu(56);
                }
                break;
        }
    }

    s32 cMultiLotin::Draw() {
        switch (mState) {
            case 8:
                return 1;
            case 5:
            case 6:
                this->ClearText();
                MenuManager::GetInstance()->GetMainOam()->Clear();
                switch (mPage) {
                    case 0:
                    case 1:
                        this->DrawIntro();
                        break;
                    case 2:
                        this->DrawExp();
                        break;
                    case 3:
                        this->DrawBonuses();
                        break;
                    case 4:
                        this->DrawItems();
                        break;
                    case 5:
                        DrawLotinResults(*this);
                        break;
                    case 6:
                        this->DrawContinue();
                        break;
                    case 7:
                        this->DrawSave();
                        break;
                    case 8:
                        this->DrawRetry();
                        break;
                    case 9:
                        this->DrawExit();
                        break;
                    case 10:
                        break;
                }
                break;
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 7:
            case 9:
            case 10:
                break;
        }
        return 0;
    }

} // namespace MultiMenu

#include "Menu/LotinDraw.hpp"

namespace MultiMenu {

    void cMultiLotin::DrawItems() {
        s32 top;
        s16 left;

        this->DrawTimer();
        mMessage.SetMessage(27);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
        s32 spacing = 24;
        s32 offset  = 0;
        if (gGameData->mLanguage == 1) {
            spacing = 0;
            offset  = 10;
        }
        s16 x = 22 + offset;
        mMessage.SetMessage(34);
        top = MenuManager::GetInstance()->GetButtonState(3) ? 173 : 172;
        this->DrawMessage(mText, 32, 0, &mMessage, false, x, top, 0, 0);
        offset = 0;
        if (gGameData->mLanguage == 1) {
            offset = 8;
        }
        x = 88 + offset;
        mMessage.SetMessage(35);
        top = MenuManager::GetInstance()->GetButtonState(4) ? 173 : 172;
        this->DrawMessage(mText, 32, 0, &mMessage, false, x, top, 0, 0);
        offset = 0;
        if (gGameData->mLanguage == 1) {
            offset = 6;
        }
        x = 166 + offset;
        mMessage.SetMessage(36);
        top = MenuManager::GetInstance()->GetButtonState(5) ? 173 : 172;
        this->DrawMessage(mText, 32, 0, &mMessage, false, x, top, 0, spacing);
        mMessage.Format("%d/%d", mListPage + 1, mPageCount);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 201, 27, 0, 0);

        s32 i;
        u8 id;
        s32 listIndex;
        u8 rollSequence;
        for (i = mListPage * 2; i < (mListPage + 1) * 2; ++i) {
            if (i >= mCount) {
                break;
            }
            left          = sButtons[i % 2 + 8].left + 3;
            top           = (s16) (sButtons[i % 2 + 8].top + 3);
            ItemType type = mItems[i].mType;
            id            = mItems[i].mId;
            if (type == ITEM_CONSUMPTION) {
                mCards.Format(cItemDatabase::GetInstance()->GetItem(type, id)->GetName());
                this->DrawMessage(mText, 32, 0, &mCards, false, left, top, 0, 0);
            } else if (type == ITEM_SUNDRIES) {
                mCards.Format(cItemDatabase::GetInstance()->GetItem(type, id)->GetName());
                this->DrawMessage(mText, 32, 0, &mCards, false, left, top, 0, 0);
            } else if (type == ITEM_CARD) {
                Inventory::GetInstance();
                mCards.SetMessage(id);
                this->DrawMessage(mText, 32, 0, &mCards, false, left, top, 0, 0);
            } else {
                Inventory *inv = Inventory::GetInstance();
                MenuManager::GetInstance()->mMenuMessage.Format(inv->GetItemName(type, id));
                MenuManager *names = MenuManager::GetInstance();
                this->DrawMessage(mText, 32, 0, &names->mMenuMessage, false, left, top, 0, 0);
                s32 slots = Inventory::GetInstance()->GetCardSlotCount(type, id);
                if (slots) {
                    s32 sequence = gCardSlotSequences[slots - 1][0];
                    u8 palette   = mObjPalette.mFirstPalette;
                    u16 tile     = mObjChars.mTileOffset;
                    MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, left + 142, top - 3, tile,
                                                                       palette, 1, sequence, 0);
                }
            }
        }

        for (listIndex = mListPage * 2; listIndex < (mListPage + 1) * 2; ++listIndex) {
            if (listIndex >= mCount) {
                break;
            }
            for (u8 j = 0; j < 3; ++j) {
                if (Multiplayer::GetInstance()->IsConnected(j)) {
                    top        = 46 + (listIndex % 2) * 72 + j * 16;
                    cUnit unit = *gGameData->GetUnit(16 + j);
                    mMessage.Format(unit.mName);
                    this->DrawMessage(mText, 32, 1, &mMessage, false, 100, (s16) top, 0, 0);
                    s16 scoreY = top;
                    if (j == mLocalId) {
                        if (mItems[listIndex].mState == LotinItem::PENDING) {
                            mMessage.Format("---");
                            this->DrawMessage(mText, 32, 1, &mMessage, false, 206, scoreY + 1, 0, 8);
                        } else if (mItems[listIndex].mState == LotinItem::PASS ||
                                   mItems[listIndex].mState == LotinItem::PASSING) {
                            mMessage.SetMessage(36);
                            this->DrawMessage(mText, 32, 1, &mMessage, false, 206, scoreY, 0, 0);
                        } else {
                            mMessage.Format("%3d", mItems[listIndex].mRoll);
                            this->DrawMessage(mText, 32, 1, &mMessage, false, 206, scoreY + 1, 0, 8);
                        }
                    } else if (mRolls[j][listIndex] == 0) {
                        if (mHasRoll[j][listIndex]) {
                            mMessage.SetMessage(36);
                            this->DrawMessage(mText, 32, 1, &mMessage, false, 206, scoreY, 0, 0);
                        } else {
                            mMessage.Format("---");
                            this->DrawMessage(mText, 32, 1, &mMessage, false, 206, scoreY + 1, 0, 8);
                        }
                    } else {
                        mMessage.Format("%3d", mRolls[j][listIndex]);
                        this->DrawMessage(mText, 32, 1, &mMessage, false, 206, scoreY + 1, 0, 8);
                    }
                }
            }
        }

        bool done = mWait < ROLL_WAITING;

        {
            rollSequence = mItems[mIndex].mState != LotinItem::PENDING || done ? 108
                           : MenuManager::GetInstance()->GetButtonState(3)     ? 14
                                                                               : 13;
            u8 palette   = mObjPalette.mFirstPalette;
            u16 tile     = mObjChars.mTileOffset;
            s32 y        = MenuManager::GetInstance()->GetButtonState(3) ? 169 : 168;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 16, y, tile, palette, 2, rollSequence,
                                                               0);
        }

        {
            u8 palette;
            u16 tile;
            u8 state    = mItems[mIndex].mState;
            u8 sequence = state == LotinItem::ROLL_ONES || state == LotinItem::ROLL_TENS ||
                                  state == LotinItem::ROLL_HUNDREDS || state == LotinItem::PASSING || mAllDecided || done
                              ? 145
                          : MenuManager::GetInstance()->GetButtonState(4) ? 92
                                                                          : 91;
            palette     = mObjPalette.mFirstPalette;
            tile        = mObjChars.mTileOffset;
            s32 y       = MenuManager::GetInstance()->GetButtonState(4) ? 169 : 168;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 80, y, tile, palette, 2, sequence, 0);
        }

        {
            u8 palette;
            u16 tile;
            u8 sequence = mItems[mIndex].mState != LotinItem::PENDING || done ? 108
                          : MenuManager::GetInstance()->GetButtonState(5)     ? 14
                                                                              : 13;
            palette     = mObjPalette.mFirstPalette;
            tile        = mObjChars.mTileOffset;
            s32 y       = MenuManager::GetInstance()->GetButtonState(5) ? 169 : 168;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 160, y, tile, palette, 2, sequence, 0);
        }
        if (MenuManager::GetInstance()->GetButtonState(1)) {
            DrawMainCell(&mCells, &mAnimations, 228, 24, mObjChars, mObjPalette, 2, 22, 0);
        } else {
            DrawMainAnimation(mPageRight, 228, 24, mObjChars, mObjPalette, 2);
        }
        if (MenuManager::GetInstance()->GetButtonState(2)) {
            DrawMainCell(&mCells, &mAnimations, 4, 24, mObjChars, mObjPalette, 2, 21, 0);
        } else {
            DrawMainAnimation(mPageLeft, 4, 24, mObjChars, mObjPalette, 2);
        }

        left = sButtons[mIndex % 2 + 8].left;
        top  = sButtons[mIndex % 2 + 8].top;
        DrawMainCell(&mCells, &mAnimations, left, top, mObjChars, mObjPalette, 0x402, 138, 0);
        left = sButtons[mIndex % 2 + 10].left + 8;
        top  = sButtons[mIndex % 2 + 10].top + 8;
        DrawMainAnimation(mRollAnim, left, top, mObjChars, mObjPalette, 2);
        DrawMainCell(&mCells, &mAnimations, 196, 25, mObjChars, mObjPalette, 2, 136, 0);
        DrawMainCell(&mCells, &mAnimations, 224, 176, mObjChars, mObjPalette, 2, 121, 0);
        if (++mPaletteTimer >= 8) {
            mPaletteTimer = 0;
            if (++mPaletteFrame >= 8) {
                mPaletteFrame = 0;
            }
        }
        this->SetPalette(mPaletteFrame);
    }

    template void DrawLotinResults(cMultiLotin &);

    void cMultiLotin::DrawContinue() {
        s16 x;
        this->DrawTimer();
        mMessage.SetMessage(31);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
        if (mMotion.mSlots[0].type != 4) {
            mMessage.SetMessage(38);
            this->DrawMessage(mText, 32, 0, &mMessage, false, 78, 70, 0, 0);
        }
        if (mMotion.mSlots[1].type != 4) {
            mMessage.SetMessage(39);
            this->DrawMessage(mText, 32, 0, &mMessage, false, 78, 102, 0, 0);
        }
        s16 y         = mMotion.mSlots[0].y + 64;
        bool selected = true;
        if (!MenuManager::GetInstance()->GetButtonState(16) && mChoices[mLocalId] != 0) {
            selected = false;
        }
        s32 sequence = selected ? 113 : 112;
        DrawMainCell(&mCells, &mAnimations, 68, y, mObjChars, mObjPalette, 2, (u8) sequence, 0);
        y        = mMotion.mSlots[1].y + 96;
        selected = true;
        if (!MenuManager::GetInstance()->GetButtonState(17) && mChoices[mLocalId] != 1) {
            selected = false;
        }
        sequence = selected ? 113 : 112;
        DrawMainCell(&mCells, &mAnimations, 68, y, mObjChars, mObjPalette, 2, (u8) sequence, 0);
        for (u32 i = 0; i < 3; ++i) {
            if (mChoices[i] != 2) {
                u8 palette;
                u16 tile;
                x       = sButtons[mChoices[i] + 16].left - 8;
                s16 y   = sButtons[mChoices[i] + 16].top;
                palette = mObjPalette.mFirstPalette;
                tile    = mObjChars.mTileOffset;
                MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, x, y, tile, palette, 2, 115 + i, 0);
            }
        }
        DrawMainCell(&mCells, &mAnimations, 224, 176, mObjChars, mObjPalette, 2, 121, 0);
    }

    void cMultiLotin::DrawSave() {
        mMessage.SetMessage(32);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
    }

    void cMultiLotin::DrawRetry() {
        DrawLotinRetry(*this, 6);
    }

    void cMultiLotin::DrawExit() {
        mMessage.SetMessage(186);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 29, 91, 0, 0);
    }

    void cMultiLotin::DrawTimer() {
        MenuManager::GetInstance()->DrawTime(&mMessage, mText, 32);
        DrawMainCell(&mCells, &mAnimations, 190, 0, mObjChars, mObjPalette, 2, 135, 0);
    }
} // namespace MultiMenu

#include "Menu/LotinInput.hpp"

namespace MultiMenu {
    bool LotinMenu::CheckRow(MenuTouch *touch, u8 first, u8 count, u8 *result, u8 *row) {
        return CheckLotinRow(*this, touch, first, count, result, row);
    }
} // namespace MultiMenu

#include "Menu/LotinDetails.hpp"

namespace MultiMenu {
    inline void cMultiLotin::SendCountdown(u16 time) {
        OSTick now       = this->Elapsed();
        OSTick elapsed   = now - mWaitStart;
        Network *network = Network::GetInstance();
        network->SendCountdown(0, time - OS_TicksToMilliSeconds(elapsed));
    }

    inline void cMultiLotin::ReadCountdown() {
        u32 packet = Network::GetInstance()->FindPacket(0, Network::PACKET_COUNTDOWN, NULL);
        if (packet) {
            mWait      = Network::GetInstance()->ReadCountdown(packet);
            mWaitStart = this->Elapsed();
        }
    }

    template <int Packet, int Time> inline void cMultiLotin::CheckReady() {
        if (!mLocalId) {
            if (!(mReady & 1) && mReceived == mPlayers) {
                mReady |= 1;
            }
            for (u32 i = 1; i < 3; ++i) {
                if (Multiplayer::GetInstance()->IsConnected(i) && !(mReady & (1 << i))) {
                    u32 packet = Network::GetInstance()->FindPacket(i, Packet, NULL);
                    if (packet && (Packet == Network::PACKET_LOTIN_ROLL ? Network::GetInstance()->ReadLotinRollsReady(packet)
                                                                        : Network::GetInstance()->ReadVoteReady(packet))) {
                        mReady |= 1 << i;
                    }
                }
            }
            if (mWait == Time + 100 && mReady == mPlayers) {
                mWait      = Time;
                mWaitStart = this->Elapsed();
            }
            if (mWait < Time + 100) {
                this->SendCountdown(Time);
            }
        } else if ((mReceived & (1 << mLocalId)) && mWait == Time + 100) {
            this->ReadCountdown();
        }
    }

    void cMultiLotin::ExchangeItems() {
        bool same;
        if (!mLocalId) {
            for (u32 i = 1; i < 3; ++i) {
                if (Multiplayer::GetInstance()->IsConnected(i) && !(mReceived & (1 << i))) {
                    u32 packet = Network::GetInstance()->FindPacket(i, Network::PACKET_LOTIN_ITEMS, NULL);
                    if (packet && Network::GetInstance()->ReadLotinItemsReady(packet)) {
                        mReceived |= (1 << i) + 1;
                    }
                }
            }
            if (mWait == WAITING && mReceived == mPlayers) {
                mWait      = 300;
                mWaitStart = this->Elapsed();
            }
            if (mWait < WAITING) {
                this->SendCountdown(300);
            }
        } else if (mReceived == 0) {
            s32 packet = Network::GetInstance()->FindPacket(0, Network::PACKET_LOTIN_ITEMS, NULL);
            if (packet) {
                mCount     = Network::GetInstance()->ReadLotinCount(packet);
                mPageCount = (mCount - 1) / 2 + 1;
                for (u32 i = 0; i < mCount; ++i) {
                    Network::GetInstance()->ReadLotinItem(packet, i, &mItems[i].mType, &mItems[i].mId);
                    mItems[i].mRoll  = 0;
                    mItems[i].mState = LotinItem::PENDING;
                }
                mItems[mCount].mType = (ItemType) 0xFF;
                mItems[mCount].mId   = 0;
                mReceived            = 1;
            }
        } else if (mReceived == 1) {
            s32 packet = Network::GetInstance()->FindPacket(0, Network::PACKET_LOTIN_ITEMS, NULL);
            if (packet) {
                same      = true;
                u16 count = Network::GetInstance()->ReadLotinCount(packet);
                if (mCount != count) {
                    mCount               = count;
                    mPageCount           = (mCount - 1) / 2 + 1;
                    mItems[mCount].mType = (ItemType) 0xFF;
                    mItems[mCount].mId   = 0;
                    same                 = false;
                }
                for (u32 i = 0; i < mCount; ++i) {
                    ItemType type;
                    u8 id;
                    Network::GetInstance()->ReadLotinItem(packet, i, &type, &id);
                    if (type != mItems[i].mType || id != mItems[i].mId) {
                        mItems[i].mType  = type;
                        mItems[i].mId    = id;
                        mItems[i].mRoll  = 0;
                        mItems[i].mState = LotinItem::PENDING;
                        same             = false;
                    }
                }
                if (same) {
                    mReceived = mPlayers;
                }
            }
        } else if (mReceived == mPlayers && mWait == WAITING) {
            this->ReadCountdown();
        }
        for (u32 i = 0; i < mCount; ++i) {
            Network::GetInstance()->WriteLotinItem(i, mItems[i].mType, mItems[i].mId);
        }
        Network *network = Network::GetInstance();
        network->SendLotinItems(mLocalId, mCount, mReceived == mPlayers);
        if (mWait < WAITING && mWait < OS_TicksToMilliSeconds(this->Elapsed() - mWaitStart)) {
            this->SetPage(1);
            MenuManager::GetInstance()->mTimeLimit = 301;
            mStartTime                             = OS_GetTick();
            this->ResetExchange(ROLL_WAITING);
        }
    }

    void cMultiLotin::UpdateTimer() {
        MenuManager::GetInstance()->UpdateTime();
    }

    void cMultiLotin::ExchangeRolls() {
        u16 receivedIndex;
        if (MenuManager::GetInstance()->mTimeLeft == 0) {
            switch (mPage) {
                case 0:
                    break;
                case 1:
                case 2:
                case 3:
                    this->SetPage(mPage + 1);
                    break;
                case 4:
                    if (mWait == ROLL_WAITING) {
                        mWait      = 3000;
                        mWaitStart = this->Elapsed();
                    }
                    break;
                case 5:
                    this->SetPage(5);
                    break;
            }
        }
        this->CheckReady<Network::PACKET_LOTIN_ROLL, 3000>();
        for (u32 i = 0; i < 3; ++i) {
            if (Multiplayer::GetInstance()->IsConnected(i)) {
                if (i != mLocalId) {
                    u32 packet = Network::GetInstance()->FindPacket(i, Network::PACKET_LOTIN_ROLL, NULL);
                    if (packet) {
                        receivedIndex = Network::GetInstance()->ReadLotinRollIndex(packet);
                        u16 roll      = (s16) Network::GetInstance()->ReadLotinRoll(packet);
                        if (mHighest[receivedIndex] < roll) {
                            mHighest[receivedIndex] = roll;
                            mWinner[receivedIndex]  = i;
                        }
                        mHasRoll[i][receivedIndex] = true;
                        mRolls[i][receivedIndex]   = roll;
                    }
                }
                if (!(mReceived & (1 << i))) {
                    for (u32 j = 0; j < mCount; ++j) {
                        if (!mHasRoll[i][j]) {
                            break;
                        }
                        if (j == mCount - 1) {
                            mReceived |= 1 << i;
                        }
                    }
                }
            }
        }

        if (!Network::GetInstance()->WasSent()) {
            // Original bug: index stays unset when the sole item is still pending.
            // All ten LotinInfo tables yield eight items after the ItemGetNum cap.
            u32 index;
            if (mItems[mSendIndex].mState == LotinItem::ROLLED || mItems[mSendIndex].mState == LotinItem::PASS) {
                index      = mSendIndex;
                mSendIndex = (mSendIndex + 1) % mCount;
            } else {
                for (u32 i = 1; i < mCount; ++i) {
                    index = (mSendIndex + i) % mCount;
                    if (mItems[index].mState == LotinItem::ROLLED || mItems[index].mState == LotinItem::PASS) {
                        mSendIndex = (index + 1) % mCount;
                        break;
                    }
                    if (i == mCount - 1) {
                        index = mCount;
                    }
                }
            }
            if (index < mCount) {
                if (mItems[index].mState == LotinItem::ROLLED) {
                    Network::GetInstance()->SendLotinRoll(mLocalId, index, mItems[index].mRoll, mReceived == mPlayers);
                } else if (mItems[index].mState == LotinItem::PASS) {
                    Network::GetInstance()->SendLotinRoll(mLocalId, index, 0, mReceived == mPlayers);
                }
            }
        }
        if (mWait < ROLL_WAITING && mWait < OS_TicksToMilliSeconds(this->Elapsed() - mWaitStart)) {
            this->FinishSelection();
        }
    }

    inline void cMultiLotin::ReceiveVotes() {
        for (u32 i = 0; i < 3; ++i) {
            if (Multiplayer::GetInstance()->IsConnected(i) && i != mLocalId) {
                u32 packet = Network::GetInstance()->FindPacket(i, Network::PACKET_VOTE, NULL);
                if (packet) {
                    mChoices[i] = Network::GetInstance()->ReadVote(packet);
                    if (!(mReceived & (1 << i))) {
                        mReceived |= 1 << i;
                    }
                }
            }
        }
    }

    void cMultiLotin::UpdateVotes() {
        if (MenuManager::GetInstance()->mTimeLeft == 0 && mPage == 6) {
            mWait = 0;
        }
        this->CheckReady<Network::PACKET_VOTE, 300>();
        this->ReceiveVotes();
        if (mChoices[mLocalId] != 2) {
            Network *network = Network::GetInstance();
            network->SendVote(mLocalId, mChoices[mLocalId], mReceived == mPlayers);
        }
        if (mWait < WAITING) {
            this->ResolveVotes();
            if (mWait < OS_TicksToMilliSeconds(this->Elapsed() - mWaitStart)) {
                this->FinishVote();
            }
        }
    }

    void cMultiLotin::WaitForExit() {
        if (MenuManager::GetInstance()->mTimeLeft == 0) {
            mWait = 0;
        }
        this->CheckReady<Network::PACKET_VOTE, 300>();
        this->ReceiveVotes();
        Network::GetInstance()->SendVote(mLocalId, 0, mReceived == mPlayers);
        if (mWait < WAITING && mWait < OS_TicksToMilliSeconds(this->Elapsed() - mWaitStart)) {
            mChoices[mLocalId] = 0;
            this->FinishVote();
        }
    }

    void cMultiLotin::FinishSelection() {
        mRemaining = 0;
        for (u8 i = 0; i < mCount; ++i) {
            if (mLocalId == mWinner[i]) {
                mItems[i].mState = LotinItem::TAKE;
                ++mRemaining;
            }
        }
        Rewards::Collect(mCount, mItems);
        MenuManager::GetInstance()->GetSubMenu()->mState      = 7;
        MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 7;
        MenuManager::GetInstance()->GetMainMenu()->mState     = 10;
        MenuManager::GetInstance()->mTransition               = 10;
        MenuManager::GetInstance()->mUnk_EBA                  = true;
        FadeManager::GetInstance()->FadeOut(false, true, 0, 2);
        this->ResetExchange(WAITING);
        mShowDetails = false;
    }

    void cMultiLotin::ResolveVotes() {
        u16 proceed = 0;
        for (u32 i = 0; i < 3; ++i) {
            if (Multiplayer::GetInstance()->IsConnected(i) && mChoices[i] == 0) {
                proceed |= 1 << i;
            }
        }
        for (u32 i = 0; i < 3; ++i) {
            if (Multiplayer::GetInstance()->IsConnected(i)) {
                if (proceed == mPlayers) {
                    mChoices[i] = 0;
                } else {
                    mChoices[i] = 1;
                }
            }
        }
    }

    void cMultiLotin::FinishVote() {
        s32 action;
        if (!mChoices[mLocalId]) {
            if (gGameData->mFloor == 126) {
                action = 2;
            } else if (gGameData->mFloor == 50) {
                action = 0;
            } else {
                action = 1;
            }
        } else {
            action = 0;
        }
        switch (action) {
            case 0:
                gGameData->mFloor = 0;
                gCharacterManager->GetCharacter(mLocalId)->mStats.Refresh(0xFFFF, 0xFFFF);
                gCharacterManager->RestoreParty(mLocalId);
                MenuManager::GetInstance()->RefreshFieldMenus();
                this->SetPage(7);
                this->ResetExchange(WAITING);
                break;
            case 1:
                MenuManager::GetInstance()->mTransition                = 8;
                MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 46;
                MenuManager::GetInstance()->GetMainMenu()->Close();
                MenuManager::GetInstance()->mTimeLimit = 0xFFFF;
                break;
            case 2:
                ReturnToFieldMenu();
                break;
        }
    }
} // namespace MultiMenu
