#include "058_FieldDetails/cFieldDetails.hpp"
#include "Graphics/FadeManager.hpp"
#include "Item/cItemDatabase.hpp"
#include "Menu/EquipmentPreview.hpp"
#include "Menu/LotinRewards.hpp"
#include "Menu/MenuInput.hpp"
#include "Menu/MenuMotion.hpp"
#include "Menu/MultiMenu.hpp"
#include "Network/Network.hpp"
#include "Script/CFlag.hpp"
#include "Sound/SoundManager.hpp"

namespace MultiMenu {
    template <class T> void DrawLotinResults(T &menu);
    class cMultiLotinSingle;
    typedef cMultiLotinSingle LotinMenu;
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
        {104, 144, 160, 168}, {228, 24, 255, 43},   {0, 24, 27, 43},     {72, 152, 119, 169}, {136, 152, 183, 169},
        {64, 144, 112, 168},  {144, 144, 192, 168}, {24, 48, 231, 63},   {24, 64, 231, 79},   {24, 80, 231, 95},
        {24, 96, 231, 111},   {24, 112, 231, 127},  {24, 128, 231, 143}, {60, 64, 195, 86},   {60, 96, 195, 120},
    };

    class cMultiLotinSingle : public cFieldMenuMode {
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
        /* 62D8 */ cNtrPltRamBlk mBgPalette;
        /* 62F8 */ cNtrBgScrVrmBlk mBg1;
        /* 6324 */ cNtrBgChrVrmBlk mBg2Chars;
        /* 6348 */ cNtrBgScrVrmBlk mBg2;
        /* 6374 */ cNtrBgChrVrmBlk mBg3Chars;
        /* 6398 */ cNtrBgScrVrmBlk mBg3;
        /* 63C4 */ u8 mPage;
        /* 63C5 */ u8 mBackground;
        /* 63C6 */ u8 mLoadedBackground;
        /* 63C8 */ fx32 mDelay;
        /* 63CC */ u8 mUnk_63CC[4];
        /* 63D0 */ LotinItem mItems[17];
        /* 649C */ u8 mCount;
        /* 649D */ u8 mPageCount;
        /* 649E */ u8 mListPage;
        /* 649F */ u8 mIndex;
        /* 64A0 */ bool mShowDetails;
        /* 64A2 */ s16 mRemaining;
        /* 64A4 */ u8 mPaletteFrame;
        /* 64A6 */ u16 mPaletteTimer;
        /* 64A8 */ u8 mUnk_64A8[2];
        /* 64AA */ u16 mBonusTypes[3];
        /* 64B0 */ u16 mBonusIds[3];
        /* 64B8 */ s32 mBaseExp;
        /* 64BC */ s32 mJobExp;
        /* 64C0 */ MenuMotion mMotion;
        /* 6740 */

        cMultiLotinSingle();
        virtual ~cMultiLotinSingle();
        virtual void vfunc_08();
        virtual void vfunc_0C();
        virtual void vfunc_10();
        virtual void vfunc_18();
        virtual void vfunc_1C();
        virtual void vfunc_20(s32 arg);
        virtual s32 vfunc_2C(fx32 step);
        virtual s32 vfunc_30();
        virtual void vfunc_58();
        virtual u8 vfunc_5C(MenuTouch *touch, u8 result);
        virtual bool vfunc_60(MenuTouch *touch, u8 index);
        virtual bool vfunc_64(MenuTouch *touch, u8 index);

        void InitGraphics();
        void FinishSelection(fx32 step);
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
        bool CheckRow(MenuTouch *touch, u8 *result, u8 *row);
        void LoadPalette(cNtrPltRamBlk *block, const char *path);
        void SetPalette(u8 palette);
        void ShowDetails();
        void CompareEquipment();

        enum {
            NETWORKED    = false,
            FIRST_ACTION = 13
        };
        void InitIcons() {
            mIcon.Init(mCells.mData, mAnimations.mData, NULL);
            mIcon.SetSequence(52, true);
        }
        cFieldDetails *GetDetails() {
            return static_cast<cFieldDetails *>(MenuManager::GetInstance()->GetSubMenu());
        }
        void Choose(u8 state) {
            mItems[mIndex].mState = state;
            mDelay                = 20 * FX32_ONE;
            data_020ddbd8->PlaySound(0);
            s16 next = Rewards::FindNext(mItems, mIndex, mCount);
            if (next != -1) {
                mListPage = next / 6;
                mIndex    = next;
                this->ShowDetails();
            }
        }
        void LeaveDungeon() {
            data_020ddb08->func_020558bc(0);
            MenuManager::GetInstance()->func_02061738();
            data_020ddb30->mFloor = 127;
            this->SetPage(6);
        }
        void ShowActions(u8 fieldText) {
            mMotion.MoveY(4, -16, 6, 0, 0, true);
            mMotion.MoveY(4, -48, 6, 0, 1, true);
            MenuManager::GetInstance()->mFieldTextId = fieldText;
            mBackground                              = 2;
        }
    };

    inline void SetPartyDisplay(MenuManager *menu, bool enabled) {
        menu->mUnk_EBD[0] = enabled;
        menu->mUnk_EBD[1] = enabled;
        menu->mUnk_EBD[2] = enabled;
    }

    cMultiLotinSingle::cMultiLotinSingle() :
        mMessage(64 * data_020ddb30->GetTextCapacityMultiplier()),
        mMessageBuffer(0),
        mSundries(40 * data_020ddb30->GetTextCapacityMultiplier()),
        mSundriesBuffer(0),
        mCards(40 * data_020ddb30->GetTextCapacityMultiplier()),
        mCardBuffer(0) {
        mMenuId     = 47;
        mNextMenuId = 47;
        mState      = 0;
    }

    cMultiLotinSingle::~cMultiLotinSingle() {
        this->vfunc_1C();
    }

    void cMultiLotinSingle::vfunc_08() {
        if (mState != 0) {
            return;
        }
        this->InitGraphics();
        this->vfunc_0C();
        this->vfunc_10();
        mState            = 6;
        mLoadedBackground = 0;
        if (MenuManager::GetInstance()->mPreviousMainMenuId == 26) {
            this->SetPage(9);
        } else if (MenuManager::GetInstance()->mPreviousMainMenuId == 25 ||
                   MenuManager::GetInstance()->mPreviousMainMenuId == 28) {
            this->SetPage(7);
        } else {
            Rewards::Load(data_020ddb30->mFloor / 5 - 1, mItems, &mCount, &mBaseExp, &mJobExp, mBonusTypes, mBonusIds);
            for (u8 i = 0; i < 3; ++i) {
                if (Rewards::SkipBonus((ItemType) mBonusTypes[i], mBonusIds[i])) {
                    mBonusTypes[i] = 0xFF;
                }
            }
            mPageCount                    = (mCount - 1) / 6 + 1;
            mListPage                     = 0;
            mIndex                        = 0;
            mShowDetails                  = false;
            mPaletteTimer                 = 0;
            mPaletteFrame                 = 0;
            cCharacterManager *characters = data_020ddb08;
            for (u32 i = 0; i < 32; ++i) {
                cCharacter *character = characters->GetCharacter(i);
                if (character) {
                    if (character->IsDead()) {
                        character->func_0204ccd0(9999, false);
                    }
                    character->mStats.Refresh(0xFFFF, 0xFFFF);
                }
            }
            SetPartyDisplay(MenuManager::GetInstance(), true);
            for (u8 i = 0; i < 3; ++i) {
                MenuManager::GetInstance()->mUnk_EC0[i] = 0;
                MenuManager::GetInstance()->mUnk_EC3[i] = 0;
                MenuManager::GetInstance()->mUnk_EC6[i] = 0;
            }
            if (data_020ddb30->mFloor == 15) {
                data_020ddb30->mFlags->Set(89);
            } else if (data_020ddb30->mFloor == 30) {
                data_020ddb30->mFlags->Set(90);
            }
            this->SetPage(0);
        }
        MenuManager::GetInstance()->mItemId = 0;
    }
} // namespace MultiMenu

#include "Menu/LotinGraphics.hpp"

namespace MultiMenu {

    s32 cMultiLotinSingle::vfunc_2C(fx32 step) {
        switch (mState) {
            case 0:
                this->vfunc_08();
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
                switch (mPage) {
                    case 0:
                    case 1:
                    case 2:
                    case 4:
                    case 5:
                    case 6:
                    case 7:
                    case 8:
                    case 9:
                        break;
                    case 3:
                        this->FinishSelection(step);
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
                        MenuManager::GetInstance()->mUnk_EA0 = 5;
                    } else {
                        MenuManager *details = MenuManager::GetInstance();
                        details->func_02063508((ItemType) (u8) mItems[mIndex].mType, mItems[mIndex].mId);
                        ItemType type;
                        u8 id = mItems[mIndex].mId;
                        type  = mItems[mIndex].mType;
                        MenuManager::GetInstance()->SetDetailItem(type, id, 0);
                        MenuManager::GetInstance()->mUnk_EA0 = 4;
                    }
                    MenuManager::GetInstance()->GetSubMenu()->vfunc_08();
                    if (mItems[mIndex].mType == ITEM_CARD) {
                        this->GetDetails()->ShowCard(mItems[mIndex].mId);
                    }
                    MenuManager::GetInstance()->GetSubMenu()->mState = 5;
                    FadeManager::GetInstance()->FadeIn(false, true, 2);
                    mState                               = 5;
                    MenuManager::GetInstance()->mUnk_E9C = 5;
                } else {
                    MenuManager::GetInstance()->LoadMenu(true, 7);
                    MenuManager::GetInstance()->GetSubMenu()->vfunc_08();
                    MenuManager::GetInstance()->GetSubMenu()->mState = 5;
                    FadeManager::GetInstance()->FadeIn(false, true, 2);
                    mState                               = 5;
                    MenuManager::GetInstance()->mUnk_E9C = 5;
                    this->SetPage(4);
                    mListPage = 0;
                }
                break;
        }
        return 47;
    }

    void cMultiLotinSingle::FinishSelection(fx32 step) {
        u8 decided = 0;
        for (u8 i = 0; i < mCount; ++i) {
            if (mItems[i].mState == LotinItem::TAKE || mItems[i].mState == LotinItem::PASS) {
                ++decided;
            }
        }
        if (decided != mCount) {
            return;
        }
        if (mDelay > 0) {
            mDelay -= step;
            return;
        }
        Rewards::Collect(mCount, mItems);
        mRemaining = 0;
        for (u8 i = 0; i < mCount; ++i) {
            if (mItems[i].mState == LotinItem::TAKE) {
                ++mRemaining;
            }
        }
        MenuManager::GetInstance()->GetSubMenu()->mState      = 7;
        MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 7;
        MenuManager::GetInstance()->GetMainMenu()->mState     = 10;
        MenuManager::GetInstance()->mUnk_E9C                  = 10;
        MenuManager::GetInstance()->mUnk_EBA                  = true;
        FadeManager::GetInstance()->FadeOut(false, true, 0, 2);
        mShowDetails = false;
    }

    u8 cMultiLotinSingle::vfunc_5C(MenuTouch *touch, u8 result) {
        if (FadeManager::GetInstance()->mFading) {
            return 0;
        }
        if (mMotion.mSlots[0].type == 4 || mMotion.mSlots[1].type == 4) {
            return 0;
        }
        if ((mPage == 0 || mPage == 1 || mPage == 2 || mPage == 4) && this->CheckButton(touch, 0, &result)) {
            switch (mPage) {
                case 0:
                    this->SetPage(1);
                    break;
                case 1:
                    this->SetPage(2);
                    break;
                case 2:
                    this->SetPage(3);
                    break;
                case 4:
                    this->SetPage(4);
                    break;
            }
            data_020ddbd8->PlaySound(0);
        }
        if (mPage == 3 && this->CheckButton(touch, 2, &result)) {
            mListPage = (mListPage + mPageCount - 1) % mPageCount;
            mIndex    = mListPage * 6;
            this->ShowDetails();
            data_020ddbd8->PlaySound(0);
        }
        if (mPage == 3 && this->CheckButton(touch, 1, &result)) {
            mListPage = (mListPage + 1) % mPageCount;
            mIndex    = mListPage * 6;
            this->ShowDetails();
            data_020ddbd8->PlaySound(0);
        }
        u8 row;
        if (mPage == 3 && this->CheckRow(touch, &result, &row)) {
            mIndex = mListPage * 6 + row;
            this->ShowDetails();
            data_020ddbd8->PlaySound(3);
        }
        if (mItems[mIndex].mState == LotinItem::PENDING && mPage == 3 && this->CheckButton(touch, 3, &result)) {
            this->Choose(LotinItem::TAKE);
        }
        if (mItems[mIndex].mState == LotinItem::PENDING && mPage == 3 && this->CheckButton(touch, 4, &result)) {
            this->Choose(LotinItem::PASS);
        }
        if (mPage == 5 && this->CheckButton(touch, 13, &result)) {
            MenuManager::GetInstance()->mUnk_E9C                   = 8;
            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 46;
            MenuManager::GetInstance()->GetMainMenu()->vfunc_48();
            data_020ddbd8->PlaySound(0);
        }
        if ((mPage == 5 || mPage == 8) && this->CheckButton(touch, 14, &result)) {
            this->LeaveDungeon();
            data_020ddbd8->PlaySound(0);
        }
        if (mPage == 7 && this->CheckButton(touch, 5, &result)) {
            this->SetPage(9);
            data_020ddbd8->PlaySound(0);
        }
        if (mPage == 7 && this->CheckButton(touch, 6, &result)) {
            this->SetPage(6);
            data_020ddbd8->PlaySound(1);
        }
        return result;
    }

    void cMultiLotinSingle::SetPage(u8 page) {
        mPage                                             = page;
        MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
        switch (mPage) {
            case 0:
                MenuManager::GetInstance()->mFieldTextId = 7;
                mBackground                              = 0;
                break;
            case 1:
                if (mBaseExp != 0 || mJobExp != 0) {
                    MenuManager::GetInstance()->mFieldTextId = 8;
                    mBackground                              = 0;
                    if (cCharacter *character = data_020ddb08->GetCharacter(0)) {
                        // Fake match: direct access keeps the manager from GetCharacter for the first AddExp.
                        cCharacterManager *volatile &manager = data_020ddb08;
                        manager->AddExp(character->GetId(), mBaseExp, false, true);
                        data_020ddb08->AddExp(character->GetId(), mJobExp, true, true);
                    }
                    cCharacterManager *characters = data_020ddb08;
                    characters->func_020559c8(0);
                    characters->func_02055148(0);
                } else {
                    this->SetPage(2);
                }
                break;
            case 2:
                if (mBonusTypes[0] != 0xFF || mBonusTypes[1] != 0xFF || mBonusTypes[2] != 0xFF) {
                    MenuManager::GetInstance()->mFieldTextId = 9;
                    mBackground                              = 0;
                    for (u8 i = 0; i < 3; ++i) {
                        if (mBonusTypes[i] != 0xFF) {
                            Rewards::AddBonus((ItemType) mBonusTypes[i], mBonusIds[i]);
                        }
                    }
                } else {
                    this->SetPage(3);
                }
                break;
            case 3:
                MenuManager::GetInstance()->mFieldTextId = 10;
                mBackground                              = 1;
                break;
            case 4:
                if (mRemaining > 0) {
                    MenuManager::GetInstance()->mFieldTextId = 11;
                    mBackground                              = 0;
                    mRemaining -= 4;
                    ++mListPage;
                } else {
                    SetPartyDisplay(MenuManager::GetInstance(), true);
                    this->SetPage(5);
                }
                break;
            case 5: {
                GameData *game = GetGameData();
                s32 floor      = game->mFloor;
                if (floor >= 50) {
                    this->LeaveDungeon();
                } else {
                    s32 thresholds[9] = {0, 101, 201, 301, 401, 501, 601, 701, 801};
                    u8 group          = floor / 5 - 1;
                    if (game->mProgress > thresholds[group]) {
                        this->ShowActions(12);
                    } else {
                        this->SetPage(8);
                    }
                }
                break;
            }
            case 6:
                MenuManager::GetInstance()->mFieldTextId = 13;
                Rewards::OpenSave(47);
                break;
            case 7:
                MenuManager::GetInstance()->mFieldTextId = 13;
                mBackground                              = 0;
                break;
            case 8:
                this->ShowActions(14);
                break;
            case 9:
                data_020ddb30->mFlags->Set(91);
                ReturnToFieldMenu();
                break;
        }
    }

    s32 cMultiLotinSingle::vfunc_30() {
        switch (mState) {
            case 8:
                return 1;
            case 4:
            case 5:
            case 6:
                this->ClearText();
                MenuManager::GetInstance()->GetMainOam()->Clear();
                switch (mPage) {
                    case 0:
                        this->DrawIntro();
                        break;
                    case 1:
                        this->DrawExp();
                        break;
                    case 2:
                        this->DrawBonuses();
                        break;
                    case 3:
                        this->DrawItems();
                        break;
                    case 4:
                        DrawLotinResults(*this);
                        break;
                    case 5:
                        this->DrawContinue();
                        break;
                    case 6:
                        this->DrawSave();
                        break;
                    case 7:
                        this->DrawRetry();
                        break;
                    case 8:
                        this->DrawExit();
                        break;
                    case 9:
                        break;
                }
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

} // namespace MultiMenu

#include "Menu/LotinDraw.hpp"

namespace MultiMenu {
    void cMultiLotinSingle::DrawItems() {
        this->DrawTimer();
        mMessage.SetMessage(27);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
        MenuManager *menu = MenuManager::GetInstance();
        menu->SetMenuMessage(195);
        menu = MenuManager::GetInstance();
        this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 162, 2, 0, 0);
        Inventory *inventory = Inventory::GetInstance();
        mMessage.Format("%3d/100", 100 - inventory->ItemCount());
        this->DrawMessage(mText, 32, 0, &mMessage, false, 210, 3, 0, 0);
        s32 spacing = 24;
        s32 offset  = 0;
        if (data_020ddb30->mLanguage == 1) {
            spacing = 0;
            offset  = 10;
        }
        s16 x = 78 + offset;
        mMessage.SetMessage(34);
        menu  = MenuManager::GetInstance();
        s32 y = menu->GetButtonState(3) ? 157 : 156;
        this->DrawMessage(mText, 32, 0, &mMessage, false, x, y, 0, 0);
        offset = 0;
        if (data_020ddb30->mLanguage == 1) {
            offset = 8;
        }
        x = 142 + offset;
        mMessage.SetMessage(36);
        menu      = MenuManager::GetInstance();
        s32 passY = menu->GetButtonState(4) ? 157 : 156;
        this->DrawMessage(mText, 32, 0, &mMessage, false, x, passY, 0, spacing);
        mMessage.SetMessage(33);
        this->DrawMessage(mText, 32, 0, &mMessage, false, 10, 178, 0, 0);
        mMessage.Format("%d/%d", mListPage + 1, mPageCount);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 201, 27, 0, 0);
        for (s32 i = mListPage * 6; i < (mListPage + 1) * 6; ++i) {
            if (i >= mCount) {
                break;
            }
            ItemType type = mItems[i].mType;
            u8 id         = mItems[i].mId;
            if (type == ITEM_CONSUMPTION) {
                mCards.Format(cItemDatabase::GetInstance()->GetItem(type, id)->GetName());
                this->DrawMessage(mText, 32, 0, &mCards, false, 29, 51 + (i % 6) * 16, 0, 0);
            } else if (type == ITEM_SUNDRIES) {
                mCards.Format(cItemDatabase::GetInstance()->GetItem(type, id)->GetName());
                this->DrawMessage(mText, 32, 0, &mCards, false, 29, 51 + (i % 6) * 16, 0, 0);
            } else if (type == ITEM_CARD) {
                Inventory::GetInstance();
                mCards.SetMessage(id);
                this->DrawMessage(mText, 32, 0, &mCards, false, 29, 51 + (i % 6) * 16, 0, 0);
            } else {
                Inventory *inv = Inventory::GetInstance();
                MenuManager::GetInstance()->mMenuMessage.Format(inv->GetItemName(type, id));
                MenuManager *names = MenuManager::GetInstance();
                this->DrawMessage(mText, 32, 0, &names->mMenuMessage, false, 29, 51 + (i % 6) * 16, 0, 0);
                s32 slots = Inventory::GetInstance()->GetCardSlotCount(type, id);
                if (slots) {
                    u16 sequence = data_020c4cc0[slots - 1][0];
                    u8 palette   = mObjPalette.mFirstPalette;
                    u16 tile     = mObjChars.mTileOffset;
                    MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 188, 48 + (i % 6) * 16, tile,
                                                                       palette, 1, sequence, 0);
                }
            }
            if (mItems[i].mState == LotinItem::PENDING) {
                mMessage.Format("---");
                this->DrawMessage(mText, 32, 0, &mMessage, false, 204, 51 + (i % 6) * 16, 0, 8);
            } else if (mItems[i].mState == LotinItem::PASS) {
                mMessage.SetMessage(36);
                this->DrawMessage(mText, 32, 0, &mMessage, false, 204, 51 + (i % 6) * 16, 0, 0);
            } else {
                mMessage.SetMessage(37);
                this->DrawMessage(mText, 32, 0, &mMessage, false, 204, 51 + (i % 6) * 16, 0, 0);
            }
        }
        {
            u8 sequence = mItems[mIndex].mState != LotinItem::PENDING     ? 108
                          : MenuManager::GetInstance()->GetButtonState(3) ? 14
                                                                          : 13;
            u8 palette  = mObjPalette.mFirstPalette;
            u16 tile    = mObjChars.mTileOffset;
            s32 y       = MenuManager::GetInstance()->GetButtonState(3) ? 153 : 152;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 72, y, tile, palette, 2, sequence, 0);
        }
        {
            u8 palette;
            u8 sequence = mItems[mIndex].mState != LotinItem::PENDING     ? 108
                          : MenuManager::GetInstance()->GetButtonState(4) ? 14
                                                                          : 13;
            palette     = mObjPalette.mFirstPalette;
            u16 tile    = mObjChars.mTileOffset;
            s32 y       = MenuManager::GetInstance()->GetButtonState(4) ? 153 : 152;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 136, y, tile, palette, 2, sequence, 0);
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
        {
            u8 palette = mObjPalette.mFirstPalette;
            u16 tile   = mObjChars.mTileOffset;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 24, 48 + (mIndex % 6) * 16, tile,
                                                               palette, 0x402, 137, 0);
        }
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

    template void DrawLotinResults(cMultiLotinSingle &);

    void cMultiLotinSingle::DrawContinue() {
        this->DrawTimer();
        DrawLotinActions(*this, true);
    }

    void cMultiLotinSingle::DrawSave() {
        mMessage.SetMessage(32);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
    }

    void cMultiLotinSingle::DrawRetry() {
        DrawLotinRetry(*this, 5);
    }

    void cMultiLotinSingle::DrawExit() {
        DrawLotinActions(*this, false);
    }

    void cMultiLotinSingle::DrawTimer() {}
} // namespace MultiMenu

#include "Menu/LotinDetails.hpp"
