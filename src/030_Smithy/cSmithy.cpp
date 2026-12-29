#include "053_FieldMenu/cFieldMenu.hpp"
#include "Character/JobData.hpp"
#include "Character/cCharacter.hpp"
#include "Character/cChrParam.hpp"
#include "Graphics/FadeManager.hpp"
#include "Graphics/cG2DCellAnim.hpp"
#include "Item/Inventory.hpp"
#include "Menu/MenuFace.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Menu/MenuInput.hpp"
#include "Sound/SoundManager.hpp"

#include <nitro/fs.h>
#include <stdio.h>

extern u16 data_020c4cc0[4][5];

namespace Smithy {

    static const MenuRect sButtons[] = {
        {224, 176, 255, 192}, {64, 144, 112, 168}, {144, 144, 192, 168}, {6, 15, 46, 41},     {42, 15, 82, 41},
        {78, 15, 118, 41},    {15, 40, 239, 55},   {15, 56, 239, 71},    {15, 72, 239, 87},   {15, 88, 239, 103},
        {15, 104, 239, 119},  {15, 120, 239, 135}, {15, 136, 239, 151},  {15, 152, 239, 167},
    };

    static s32 GetRefineColor(s32 level) {
        return level == 0 ? 0 : 5;
    }

    class cSmithy : public cFieldMenuMode {
    public:
        struct Face {
            /* 00 */ cNtrObjChrVrmBlk mChars;
            /* 24 */ cNtrPltRamBlk mPalette;
            /* 44 */ MenuCells mCells;
            /* 5C */ MenuAnimations mAnimations;
            /* 74 */ bool mLoaded;
        /* 78 */
        };

        /* 0020 */ cSmithy *mSelf;
        /* 0024 */ bool mBackgroundLoaded;
        /* 0025 */ bool mDialog;
        /* 0026 */ u8 mConfirmStep;
        /* 0027 */ u8 mRow;
        /* 0028 */ cNtrPltRamBlk mTextPalette;
        /* 0048 */ cNtrBgChrVrmBlk mTextChars;
        /* 006C */ u8 mText[32 * 24 * 32];
        /* 606C */ cNtrObjChrVrmBlk mObjChars;
        /* 6090 */ cNtrPltRamBlk mObjPalette;
        /* 60B0 */ MenuCells mCells;
        /* 60C8 */ MenuAnimations mAnimations;
        /* 60E0 */ cG2DCellAnim mIcon;
        /* 614C */ Face mFaces[3];
        /* 62B4 */ cNtrPltRamBlk mGrayPalette;
        /* 62D4 */ cNtrBgScrVrmBlk mBg1;
        /* 6300 */ cNtrBgScrVrmBlk mBg2;
        /* 632C */ cNtrBgScrVrmBlk mBg3;
        /* 6358 */ cNtrBgChrVrmBlk mBgChars;
        /* 637C */ cNtrBgChrVrmBlk mBg2Chars;
        /* 63A0 */ cNtrPltRamBlk mBgPalette;
        /* 63C0 */ u8 mPaletteFrame;
        /* 63C2 */ u16 mFrameTimer;
        /* 63C4 */ MenuPalette mPalette;
        /* 63DC */ u16 *mPaletteAddress;
        /* 63E0 */ u8 mCurrentPalette;
        /* 63E4 */ cMessage mItemMessage;
        /* 640C */ cBuffer mItemBuffer;
        /* 6418 */ s32 mButtonTimer;
        /* 641C */ u8 mPartyCount;
        /* 641D */ s8 mCharacterSlot;
    /* 6420 */

        cSmithy();
        virtual ~cSmithy();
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
        void LoadPalette(cNtrPltRamBlk *block, const char *path);
        void DrawText();
        void DrawButtons();
        void OpenDialog();
        u8 HandleDialog(MenuTouch *touch, u8 result);
        void Refine();
        void DrawCostLabels(s32 spacing) {
            s32 x = 0;
            if (data_020ddb30->mLanguage == 1) {
                x = 5;
            }
            MenuManager::GetInstance()->SetMenuMessage(332);
            this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 38 + x, 75, 0, spacing);
            x = 0;
            if (data_020ddb30->mLanguage == 1) {
                x = 3;
            }
            MenuManager::GetInstance()->SetMenuMessage(338);
            this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 38 + x, 91, 0, 0);
        }
        void DrawDialogLabels(s32 spacing) {
            s32 x = 0;
            if (data_020ddb30->mLanguage == 1) {
                x = 8;
            }
            MenuManager::GetInstance()->SetMenuMessage(134);
            s32 y = MenuManager::GetInstance()->GetButtonState(1) ? 151 : 150;
            this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 70 + x, y, 0, spacing);
            x = 0;
            if (data_020ddb30->mLanguage == 1) {
                x = 12;
            }
            MenuManager::GetInstance()->SetMenuMessage(135);
            y = MenuManager::GetInstance()->GetButtonState(2) ? 151 : 150;
            this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 150 + x, y, 0, 0);
        }
        void DrawDialogText();
        void DrawDialogButtons();
        void CloseDialog();
        void ClearText();
        void SetPaletteFrame(u8 frame);
        void BreakEquipment();
        void LoadFaces();
        void FreeFaces();

        static s32 UnitId(cCharacter *character) {
            const CharacterAppearance &appearance = character->GetAppearance();
            return appearance.mUnitId;
        }
    };

    cSmithy::cSmithy() :
        mItemMessage(40 * data_020ddb30->GetTextCapacityMultiplier()),
        mItemBuffer(0) {
        MenuManager *menu = MenuManager::GetInstance();
        mSelf             = this;
        mMenuId           = 44;
        mNextMenuId       = 44;
        mState            = 0;
        menu->mNotice     = 0;
        mFrameTimer       = 0;
        mPaletteFrame     = 0;
        mRow              = 0;
        menu->SetCharacterSlot(0);
        menu->mEquipSlot  = 0;
        menu->mItemId     = 0;
        mBackgroundLoaded = false;
        mDialog           = false;
        mButtonTimer      = 0;
        mCharacterSlot    = 0;
        mPartyCount       = 0;
        for (u8 i = 0; i < 3 && data_020ddb30->mPartyIds[i] != -1; ++i) {
            ++mPartyCount;
        }
        menu->mUnk_EBA        = false;
        menu->mShowCharacters = true;
        menu->ReadBaseStats();
        menu->ReadBonuses();
        menu->CalculateStats(0);
        menu->mCanSelectCharacter                     = true;
        menu->mNoticeTime                             = 0;
        menu->mPartyEnabled[menu->GetCharacterSlot()] = 1;
    }

    cSmithy::~cSmithy() {
        this->Release();
    }

    void cSmithy::Init() {
        if (mState != 0) {
            return;
        }
        this->InitGraphics();
        this->AllocateScreens();
        this->LoadGraphics();
        mState                              = 6;
        MenuManager::GetInstance()->mItemId = 0;
    }

    void cSmithy::InitGraphics() {
        GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_3D);
        GX_SetVisibleWnd(GX_WNDMASK_NONE);
        GX_SetVisiblePlane(GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
        GX_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
        G2_SetBG0Priority(0);
        G2_SetBG1Priority(1);
        G2_BG1Mosaic(FALSE);
        G2_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0000, GX_BG_CHARBASE_0x00000,
                         GX_BG_EXTPLTT_23);
        G2_SetBG1Offset(0, 0);
        G2_SetBG2Priority(3);
        G2_BG2Mosaic(FALSE);
        G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0800, GX_BG_CHARBASE_0x14000);
        G2_SetBG3Priority(2);
        G2_BG3Mosaic(FALSE);
        G2_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x10000);
        G2_BlendNone();
        G2_SetBlendAlpha(0, GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3, 13, 4);
    }
    void cSmithy::AllocateScreens() {
        MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 0, 0);
        MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 0, 5, 1);
        MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 4, 2);
        MI_CpuClearFast(mText, sizeof(mText));
    }
    void cSmithy::LoadGraphics() {
        MI_CpuClear8((void *) HW_BG_PLTT, HW_BG_PLTT_SIZE);
        MenuManager::GetInstance()->GetMainBg()->AllocateTiles(&mTextChars, 2, 32 * 24);
        {
            MenuCharacters file;
            file.Load(data_020ddb30->Get2DPath("/down_menu/cell/sis1505_icon.NCGR"));
            LoadObjChars(MenuManager::GetInstance()->GetMainObj(), &mObjChars, &file);
        }
        {
            MenuPalette file;
            file.Load(data_020ddb30->Get2DPath("/down_menu/cell/sis1505_icon.NCLR"));
            LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mObjPalette, &file);
            mPalette.Load(data_020ddb30->Get2DPath("/down_menu/cell/sis1505_anim.NCLR"));
            mPaletteAddress = (u16 *) HW_OBJ_PLTT;
            mPaletteAddress += (mObjPalette.mFirstPalette + 1) * 16;
            mCurrentPalette = 8;
        }
        mCells.Load(data_020ddb30->Get2DPath("/down_menu/cell/sis1505_icon.NCER"));
        mAnimations.Load(data_020ddb30->Get2DPath("/down_menu/cell/sis1505_icon.NANR"));
        mIcon.Init(mCells.mData, mAnimations.mData, NULL);
        mIcon.SetSequence(52, true);
        this->LoadFaces();
        {
            MenuPalette file;
            file.Load(data_020ddb30->Get2DPath("/up_menu/face/sis1708_gray_m.NCLR"));
            LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mGrayPalette, &file);
        }
        cBuffer buffer(0);
        {
            buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1506_menu_bg_ncl.bin"));
            cNcl file(buffer.mData);
            CopyMainBgPalette(mBgPalette, file);
        }
        {
            buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1901_buse_bg_ncg.bin"));
            cNcg file(buffer.mData);
            s32 size = file.GetSize();
            MenuManager::GetInstance()->GetMainBg()->AllocateTiles(&mBgChars, 8, 32 * 32);
            MI_CpuCopyFast(file.GetTiles(), mBgChars.GetAddress(), size);
        }
        {
            buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1506_menu_bg2_ncg.bin"));
            cNcg file(buffer.mData);
            CopyMainBgChars(mBg2Chars, file, 4);
        }
        {
            buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1901_buse_bg2_nsc.bin"));
            cNsc file(buffer.mData);
            CopyBgScreen(file, mBg2, mBg2Chars, mBgPalette, 2, false);
        }
        {
            buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1905_sese_bg1_nsc.bin"));
            cNsc file(buffer.mData);
            CopyBgScreen(file, mBg3, mBgChars, mBgPalette, 3, false);
        }
        mBackgroundLoaded = true;
        this->LoadPalette(&mTextPalette, data_020ddb30->GetLocalizedPath("font.NCLR", 0));
        u16 *map = (u16 *) mBg1.GetAddress();
        u16 tile = mTextChars.GetTileOffset(1) | (mTextPalette.mFirstPalette << 12);
        for (u16 i = 0; i < 32 * 24; ++i) {
            map[i] = i + tile;
        }
        if (!mItemBuffer.mData) {
            mItemBuffer.LoadFile(data_020ddb30->GetLocalizedPath("msg_equipment_name.msg", 0));
            mItemMessage.SetData(mItemBuffer.mData);
            this->ResetText();
            mItemMessage.mLineSpacing = 4;
        }
    }
    s32 cSmithy::Update(fx32 step) {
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
                mIcon.Tick(FX32_ONE);
                if (mButtonTimer > 0 && --mButtonTimer == 0) {
                    MenuManager::GetInstance()->ClearButtons();
                }
                if (MenuManager::GetInstance()->mNoticeTime > 0 && MenuManager::GetInstance()->TickMessage()) {
                    MenuManager::GetInstance()->mNotice = 0;
                }
                break;
            case 10: {
                mBackgroundLoaded = false;
                mDialog ^= 1;
                if (mDialog) {
                    MenuManager::GetInstance()->mCanSelectCharacter = false;
                } else {
                    MenuManager::GetInstance()->mCanSelectCharacter = true;
                }
                s32 next          = MenuManager::GetInstance()->GetSubMenu()->mNextMenuId;
                MenuManager *menu = MenuManager::GetInstance();
                menu->LoadMenu(true, next);
                MenuManager::GetInstance()->GetSubMenu()->mState = 0;
                MenuManager::GetInstance()->GetSubMenu()->Init();
                MenuManager::GetInstance()->GetSubMenu()->mState = 5;
                FadeManager::GetInstance()->FadeIn(true, true, 2);
                mState                                  = 5;
                MenuManager::GetInstance()->mTransition = 5;
                break;
            }
        }
        return 44;
    }

    u8 cSmithy::HandleTouch(MenuTouch *touch, u8 result) {
        if (FadeManager::GetInstance()->mFading || mButtonTimer > 0) {
            return 0;
        }
        if (mDialog) {
            return this->HandleDialog(touch, result);
        }
        if (this->HitButton(touch, 0)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                MenuManager::GetInstance()->SetButtonState(0, 1, 1);
                MenuManager::GetInstance()->mPressedButton = 0;
                result                                     = 1;
            }
            if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 0) {
                MenuManager::GetInstance()->SetSmithyResult(0, 0, 0, 0);
                MenuManager::GetInstance()->SetButtonState(0, 1, 0);
                ReturnToFieldMenu();
                data_020ddbd8->PlaySound(1);
            }
        }
        for (s32 i = 0; i < 8; ++i) {
            if (this->HitButton(touch, i + 6)) {
                if ((touch->flags & 1) && !(touch->flags & 2)) {
                    MenuManager::GetInstance()->mPressedButton = i + 6;
                    result                                     = 1;
                }
                if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == i + 6) {
                    MenuManager::GetInstance()->ClearButtons();
                    if (mRow == i) {
                        this->OpenDialog();
                    } else {
                        mRow                                   = i;
                        MenuManager::GetInstance()->mEquipSlot = i;
                        MenuManager::GetInstance()->mItemId    = i;
                        data_020ddbd8->PlaySound(3);
                    }
                }
            }
        }
        for (s32 i = 0; i < 3; ++i) {
            if (mFaces[i].mLoaded && this->HitButton(touch, i + 3)) {
                if ((touch->flags & 1) && !(touch->flags & 2)) {
                    MenuManager::GetInstance()->SetButtonState(i + 3, 1, 1);
                    MenuManager::GetInstance()->mPressedButton = i + 3;
                    result                                     = 1;
                }
                if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == i + 3) {
                    MenuManager::GetInstance()->ClearButtons();
                    MenuManager::GetInstance()->SetButtonState(i + 3, 1, 0);
                    data_020ddbd8->PlaySound(3);
                    mCharacterSlot = i;
                    MenuManager::GetInstance()->SetCharacterSlot(i);
                    MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
                    MenuManager::GetInstance()->ReadBaseStats();
                    MenuManager::GetInstance()->ReadBonuses();
                    MenuManager::GetInstance()->CalculateStats(0);
                    if (MenuManager::GetInstance()->GetSubMenu()->mMenuId == 1) {
                        cFieldMenu *field = dynamic_cast<cFieldMenu *>(MenuManager::GetInstance()->GetSubMenu());
                        if (field) {
                            field->UploadFace();
                        }
                    }
                }
            }
        }
        return result;
    }

    s32 cSmithy::Draw() {
        switch (mState) {
            case 10:
                break;
            case 8:
                return 1;
            case 4:
            case 5:
            case 6:
                this->ClearText();
                if (mDialog) {
                    this->DrawDialogText();
                    this->DrawDialogButtons();
                } else {
                    this->DrawText();
                    this->DrawButtons();
                }
                break;
        }
        return 0;
    }
    void cSmithy::DrawText() {
        MenuManager::GetInstance()->SetMenuMessage(214);
        this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);
        MenuManager::GetInstance();
        MenuManager::GetInstance()->SetMenuMessage(361);
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 10, 178, 0, 0);
        u32 unit = GetMenuUnitId();
        for (u8 i = 0; i < 8; ++i) {
            ItemType type = ITEM_CONSUMPTION;
            s32 id        = 0;
            if (Inventory::GetInstance()->GetEquippedItem(unit, (EquipSlot) i, &type, &id)) {
                s32 color = GetRefineColor(Inventory::GetInstance()->GetEquippedRefine(unit, i));
                if (!Inventory::GetInstance()->GetRefineCost(unit, i)) {
                    color = 2;
                }
                Inventory *inventory = Inventory::GetInstance();
                mItemMessage.SetMessage(inventory->GetEquipmentNameId(type, id));
                this->DrawMessage(mText, 32, color, &mItemMessage, false, 37, 43 + i * 16, 0, 0);
                Inventory *cards = Inventory::GetInstance();
                s32 slots        = cards->GetCardSlotCount(type, id);
                if (slots != 0) {
                    s32 count         = Inventory::GetInstance()->CountEquippedCards(unit, i);
                    u16 sequence      = data_020c4cc0[slots - 1][count];
                    u8 palette        = mObjPalette.mFirstPalette;
                    u16 tile          = mObjChars.mTileOffset;
                    MenuManager *menu = MenuManager::GetInstance();
                    menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 224, 40 + i * 16, tile, palette, 1, sequence, 0);
                }
            }
        }
    }

    void cSmithy::DrawButtons() {
        s32 back = MenuManager::GetInstance()->GetButtonState(0);
        DrawMainCell(&mCells, &mAnimations, 224, 176, mObjChars, mObjPalette, 2, (u8) back, 0);
        DrawMainCell(&mCells, &mAnimations, 15, 40, mObjChars, mObjPalette, 2, 27, 0);
        DrawMainCell(&mCells, &mAnimations, 15, 56, mObjChars, mObjPalette, 2, 29, 0);
        DrawMainCell(&mCells, &mAnimations, 15, 72, mObjChars, mObjPalette, 2, 37, 0);
        DrawMainCell(&mCells, &mAnimations, 15, 88, mObjChars, mObjPalette, 2, 31, 0);
        DrawMainCell(&mCells, &mAnimations, 15, 104, mObjChars, mObjPalette, 2, 39, 0);
        DrawMainCell(&mCells, &mAnimations, 15, 120, mObjChars, mObjPalette, 2, 41, 0);
        DrawMainCell(&mCells, &mAnimations, 15, 136, mObjChars, mObjPalette, 2, 33, 0);
        DrawMainCell(&mCells, &mAnimations, 15, 152, mObjChars, mObjPalette, 2, 35, 0);
        this->SetPaletteFrame(mPaletteFrame);
        u8 y = 40 + mRow * 16;
        if (++mFrameTimer >= 8) {
            mFrameTimer = 0;
            if (++mPaletteFrame >= 8) {
                mPaletteFrame = 0;
            }
        }
        DrawMainCell(&mCells, &mAnimations, 16, y, mObjChars, mObjPalette, 0x402, 5, 0);
        for (s32 i = 0; i < 3; ++i) {
            cCharacter *character = data_020ddb08->GetCharacter(i);
            if (mFaces[i].mLoaded && character) {
                s32 priority = mCharacterSlot == i ? 0 : 3;
                if (mCharacterSlot == i) {
                    DrawMainCell(&mFaces[i].mCells, &mFaces[i].mAnimations, 10 + i * 36, 13, mFaces[i].mChars,
                                 mFaces[i].mPalette, priority, 0, 0);
                } else {
                    DrawMainCell(&mFaces[i].mCells, &mFaces[i].mAnimations, 10 + i * 36, 13, mFaces[i].mChars, mGrayPalette,
                                 priority, 0, 0);
                }
                s32 sequence = mCharacterSlot == i ? 141 : 140;
                DrawMainCell(&mCells, &mAnimations, 6 + i * 36, 15, mObjChars, mObjPalette, priority, sequence, 0);
            }
        }
    }

    void cSmithy::VBlank(s32 arg) {
        if (mState != 5 && mState != 6 && mState != 10) {
            return;
        }
        MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
        MenuManager::GetInstance()->GetMainOam()->Clear();
        MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
        if (mBackgroundLoaded) {
            return;
        }
        mBackgroundLoaded = true;
        cBuffer buffer(0);
        if (mDialog) {
            if (mConfirmStep == 2) {
                buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis150b_shih_bg1_nsc.bin"));
                cNsc file(buffer.mData);
                CopyBgScreen(file, mBg3, mBgChars, mBgPalette, 3, false);
            } else {
                MenuManager::GetInstance()->GetMainBg()->FreeChars(&mBgChars);
                {
                    buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1506_menu_bg_ncg.bin"));
                    cNcg file(buffer.mData);
                    CopyMainBgChars(mBgChars, file, 8);
                }
                {
                    buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1806_saka_bg1_nsc.bin"));
                    cNsc file(buffer.mData);
                    CopyBgScreen(file, mBg3, mBgChars, mBgPalette, 3, false);
                }
            }
        } else {
            MenuManager::GetInstance()->GetMainBg()->FreeChars(&mBgChars);
            {
                buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1901_buse_bg_ncg.bin"));
                cNcg file(buffer.mData);
                CopyMainBgChars(mBgChars, file, 8);
            }
            {
                buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1905_sese_bg1_nsc.bin"));
                cNsc file(buffer.mData);
                CopyBgScreen(file, mBg3, mBgChars, mBgPalette, 3, false);
            }
        }
    }
    void cSmithy::Release() {
        if (mSelf != NULL) {
            this->FreeGraphics();
            for (s32 i = 0; i < 3; ++i) {
                if (data_020ddb08->GetCharacter(i + 29)) {
                    data_020ddb08->DeleteCharacter(i + 29);
                }
            }
            mSelf = NULL;
        }
    }
    void cSmithy::FreeGraphics() {
        if (!mObjChars.IsAllocated()) {
            return;
        }
        this->ClearText();
        MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
        mItemBuffer.Free();
        MenuManager::GetInstance()->GetMainOam()->Clear();
        MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
        mCells.Free();
        mAnimations.Free();
        MenuManager::GetInstance()->GetMainObj()->FreeChars(&mObjChars);
        MenuManager::GetInstance()->GetMainObjPalette()->FreePalette(&mObjPalette);
        this->FreeFaces();
        MenuManager::GetInstance()->GetMainObjPalette()->FreePalette(&mGrayPalette);
        MenuManager::GetInstance()->GetMainBg()->FreeChars(&mTextChars);
        MenuManager::GetInstance()->GetMainBg()->FreeChars(&mBgChars);
        MenuManager::GetInstance()->GetMainBg()->FreeChars(&mBg2Chars);
        MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mTextPalette);
        MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mBgPalette);
        MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg1);
        MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg2);
        MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg3);
        mPalette.Free();
        GX_SetVisiblePlane(GX_PLANEMASK_NONE);
    }
    void cSmithy::OpenDialog() {
        u32 unit       = GetMenuUnitId();
        ItemType type  = ITEM_CONSUMPTION;
        s32 id         = 0;
        EquipSlot slot = (EquipSlot) MenuManager::GetInstance()->mEquipSlot;
        if (!Inventory::GetInstance()->GetEquippedItem(unit, slot, &type, &id)) {
            data_020ddbd8->PlaySound(2);
            return;
        }
        if (!Inventory::GetInstance()->GetRefineCost(unit, slot)) {
            data_020ddbd8->PlaySound(2);
            return;
        }
        data_020ddbd8->PlaySound(0);
        s32 level    = Inventory::GetInstance()->GetEquippedRefine(unit, slot);
        mConfirmStep = 1;
        u32 price    = Inventory::GetInstance()->GetRefineCost(unit, slot);
        if (Inventory::GetInstance()->mZeny < price) {
            mConfirmStep = 0;
        }
        MenuManager::GetInstance()->mDetailCategory = 4;
        MenuManager::GetInstance()->SetDetailItem(type, id, level);
        MenuManager::GetInstance()->GetSubMenu()->mState      = 8;
        MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 6;
        MenuManager::GetInstance()->GetSubMenu()->Close();
        MenuManager::GetInstance()->GetMainMenu()->mState = 10;
        MenuManager::GetInstance()->mTransition           = 10;
        MenuManager::GetInstance()->mUnk_EBA              = true;
        FadeManager::GetInstance()->FadeOut(true, true, false, 2);
    }

    u8 cSmithy::HandleDialog(MenuTouch *touch, u8 result) {
        if (mConfirmStep == 0) {
            if (touch->flags & 4) {
                data_020ddbd8->PlaySound(0);
                this->CloseDialog();
            }
            return result;
        }
        if (this->HitButton(touch, 1)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                MenuManager::GetInstance()->SetButtonState(1, 1, 1);
                MenuManager::GetInstance()->mPressedButton = 1;
                result                                     = 1;
            }
            if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 1) {
                MenuManager::GetInstance()->ClearButtons();
                MenuManager::GetInstance()->SetButtonState(1, 1, 0);
                MenuManager::GetInstance()->mNoticeTime = 1;
                this->Refine();
            }
        }
        if (this->HitButton(touch, 2)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                MenuManager::GetInstance()->SetButtonState(2, 1, 1);
                MenuManager::GetInstance()->mPressedButton = 2;
                result                                     = 1;
            }
            if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 2) {
                MenuManager::GetInstance()->ClearButtons();
                MenuManager::GetInstance()->SetButtonState(2, 1, 0);
                MenuManager::GetInstance()->mNoticeTime = 1;
                this->CloseDialog();
                data_020ddbd8->PlaySound(1);
            }
        }
        return result;
    }

    void cSmithy::Refine() {
        UnitStats stats;
        StatModifiers bonuses;
        StatModifiers rates;
        s32 slot;
        u32 unit;
        MenuManager *menu;
        Inventory *inventory  = Inventory::GetInstance();
        menu                  = MenuManager::GetInstance();
        slot                  = menu->mEquipSlot;
        s32 member            = menu->GetCharacterSlot();
        cCharacter *character = data_020ddb08->GetCharacter(member);
        unit                  = UnitId(character);
        if (mConfirmStep == 1) {
            mConfirmStep      = 2;
            mBackgroundLoaded = false;
            data_020ddbd8->PlaySound(0);
            return;
        }
        data_020ddbd8->PlaySound(32);
        inventory->SubtractMoney(inventory->GetRefineCost(unit, slot));
        ItemType type = ITEM_CONSUMPTION;
        s32 id        = 0;
        s32 level     = inventory->GetEquippedRefine(unit, slot);
        inventory->GetEquippedItem(unit, (EquipSlot) slot, &type, &id);
        u8 town = menu->GetTownIndex(data_020ddb30->mMapType);
        if (inventory->Refine(town, unit, slot)) {
            menu->SetSmithyResult(1, type, id, level + 1);
        } else {
            this->BreakEquipment();
            menu->SetSmithyResult(2, type, id, level);
            inventory->UpdateBonuses(unit, NULL);
        }
        cChrParam *params = cChrParam::GetInstance();
        character->mStats.GetBase(&stats);
        params->CalcBonuses(&bonuses, character->mId, NULL, true, false, true);
        params->CalcRates(&rates, character->mId, 0, true);
        params->CalcCharacterStats(&stats, &bonuses, &rates, character->mId, character->UsesBow(), 0);
        menu->SetButtonState(0, 1, 0);
        menu->mTransition                                      = 7;
        MenuManager::GetInstance()->GetSubMenu()->mNextMenuId  = 0;
        MenuManager::GetInstance()->GetSubMenu()->mState       = 7;
        MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 10;
        MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
        data_020ddbbc->SetMode(FieldController::MODE_FIELD);
        data_020ddb30->mMode = 7;
    }

    void cSmithy::DrawDialogText() {
        char text[12];
        MenuManager::GetInstance()->SetMenuMessage(214);
        this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);
        ItemType type                    = ITEM_CONSUMPTION;
        s32 id                           = 0;
        CharacterAppearance::UnitId unit = GetMenuUnitId();
        s32 slot                         = MenuManager::GetInstance()->mEquipSlot;
        Inventory *equipment             = Inventory::GetInstance();
        equipment->GetEquippedItem(unit, (EquipSlot) slot, &type, &id);
        Inventory *inventory = Inventory::GetInstance();
        mItemMessage.SetMessage(inventory->GetEquipmentNameId(type, id));
        this->DrawMessage(mText, 32, 1, &mItemMessage, false, 29, 42, 0, 0);
        s32 spacing = 24;
        if (data_020ddb30->mLanguage == 1) {
            spacing = 0;
        }
        if (mConfirmStep == 0) {
            this->DrawCostLabels(spacing);
            MenuManager::GetInstance()->SetMenuMessage(362);
            this->DrawMessage(mText, 32, 12, &MenuManager::GetInstance()->mMenuMessage, false, 33, 112, 0, 0);
            CharacterAppearance::UnitId unit = GetMenuUnitId();
            s32 slot                         = MenuManager::GetInstance()->mEquipSlot;
            sprintf(text, "%10dz", Inventory::GetInstance()->GetRefineCost(unit, slot));
            this->DrawString(mText, 32, 1, text, 92, 75, 0, 10);
            sprintf(text, "%10dz", Inventory::GetInstance()->mZeny);
            this->DrawString(mText, 32, 1, text, 92, 91, 0, 10);
        } else if (mConfirmStep == 1) {
            this->DrawCostLabels(spacing);
            this->DrawDialogLabels(spacing);
            MenuManager::GetInstance()->SetMenuMessage(363);
            this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 33, 112, 0, 0);
            CharacterAppearance::UnitId unit = GetMenuUnitId();
            s32 slot                         = MenuManager::GetInstance()->mEquipSlot;
            sprintf(text, "%10dz", Inventory::GetInstance()->GetRefineCost(unit, slot));
            this->DrawString(mText, 32, 1, text, 92, 75, 0, 10);
            sprintf(text, "%10dz", Inventory::GetInstance()->mZeny);
            this->DrawString(mText, 32, 1, text, 92, 91, 0, 10);
        } else {
            MenuManager::GetInstance()->SetMenuMessage(365);
            this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 33, 80, 0, 0);
            MenuManager::GetInstance()->SetMenuMessage(366);
            this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 33, 96, 0, 0);
            MenuManager::GetInstance()->SetMenuMessage(367);
            this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 33, 112, 0, 0);
            this->DrawDialogLabels(spacing);
        }
    }

    void cSmithy::DrawDialogButtons() {
        MenuManager *menu = MenuManager::GetInstance();
        if (mConfirmStep == 0) {
            menu->GetMainOam()->DrawAnimation(&mIcon, 228, 160, mObjChars.mTileOffset, mObjPalette.mFirstPalette, 1);
        } else if (mConfirmStep == 1) {
            {
                u8 sequence = menu->GetButtonState(1) ? 18 : 17;
                u8 palette  = mObjPalette.mFirstPalette;
                u16 tile    = mObjChars.mTileOffset;
                s32 y       = menu->GetButtonState(1) ? 145 : 144;
                menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 64, y, tile, palette, 2, sequence, 0);
            }
            {
                u8 sequence = menu->GetButtonState(2) ? 18 : 17;
                u8 palette  = mObjPalette.mFirstPalette;
                u16 tile    = mObjChars.mTileOffset;
                s32 y       = menu->GetButtonState(2) ? 145 : 144;
                menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 144, y, tile, palette, 2, sequence, 0);
            }
        } else {
            {
                u8 sequence = menu->GetButtonState(1) ? 18 : 17;
                u8 palette  = mObjPalette.mFirstPalette;
                u16 tile    = mObjChars.mTileOffset;
                s32 y       = menu->GetButtonState(1) ? 145 : 144;
                menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 64, y, tile, palette, 2, sequence, 0);
            }
            {
                u8 sequence = menu->GetButtonState(2) ? 18 : 17;
                u8 palette  = mObjPalette.mFirstPalette;
                u16 tile    = mObjChars.mTileOffset;
                s32 y       = menu->GetButtonState(2) ? 145 : 144;
                menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 144, y, tile, palette, 2, sequence, 0);
            }
        }
        ItemType type                         = ITEM_CONSUMPTION;
        s32 id                                = 0;
        u8 member                             = menu->GetCharacterSlot();
        cCharacter *character                 = data_020ddb08->GetCharacter(member);
        const CharacterAppearance &appearance = character->GetAppearance();
        s32 unit                              = appearance.mUnitId;
        EquipSlot slot                        = (EquipSlot) menu->mEquipSlot;
        Inventory *items                      = Inventory::GetInstance();
        items->GetEquippedItem(unit, slot, &type, &id);
        Inventory *inventory = Inventory::GetInstance();
        s32 slots            = inventory->GetCardSlotCount(type, id);
        if (slots != 0) {
            s32 index           = menu->mEquipSlot;
            Inventory *equipped = Inventory::GetInstance();
            s32 count           = equipped->CountEquippedCards(unit, index);
            menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 216, 40, mObjChars.mTileOffset, mObjPalette.mFirstPalette, 2,
                                         (*(data_020c4cc0 + slots - 1))[count], 0);
        }
    }

    void cSmithy::CloseDialog() {
        MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 1;
        MenuManager::GetInstance()->GetSubMenu()->Close();
        MenuManager::GetInstance()->GetMainMenu()->mState = 10;
        MenuManager::GetInstance()->mTransition           = 10;
        MenuManager::GetInstance()->mUnk_EBA              = false;
        FadeManager::GetInstance()->FadeOut(true, true, false, 2);
    }
    void cSmithy::ClearText() {
        MI_CpuClearFast(mText, sizeof(mText));
    }
    bool cSmithy::HitButton(MenuTouch *touch, u8 index) {
        return HitMenuButton(sButtons, touch, index);
    }
    bool cSmithy::CancelButton(MenuTouch *touch, u8 index) {
        return CancelMenuButton(*this, sButtons, touch, index);
    }
    void cSmithy::SetPaletteFrame(u8 frame) {
        if (mCurrentPalette != frame) {
            mCurrentPalette = frame;
            MI_CpuCopy8((u8 *) mPalette.mData->pRawData + mCurrentPalette * 32, mPaletteAddress, 18);
        }
    }
    void cSmithy::LoadPalette(cNtrPltRamBlk *block, const char *path) {
        LoadMainPalette(block, path);
    }
    void cSmithy::ResetButtons() {
        if (MenuManager::GetInstance()->mUnk_1013) {
            MenuManager::GetInstance()->mPressedButton = 0xFF;
            MenuManager::GetInstance()->SetButtonState(1, 1, 0);
            MenuManager::GetInstance()->SetButtonState(2, 1, 0);
            MenuManager::GetInstance()->SetButtonState(0, 1, 0);
            MenuManager::GetInstance()->SetButtonState(14, 1, 0);
        }
    }

    void cSmithy::BreakEquipment() {
        cCharacter *character;
        s32 slot  = MenuManager::GetInstance()->mEquipSlot;
        u8 member = MenuManager::GetInstance()->GetCharacterSlot();
        character = data_020ddb08->GetCharacter(member);
        u32 unit  = UnitId(character);
        Inventory::GetInstance()->BreakEquipment(unit, (EquipSlot) slot);
        if (slot != SLOT_RIGHT_HAND && slot != SLOT_LEFT_HAND) {
            return;
        }
        {
            CharacterAppearance appearance = character->GetAppearance();
            ItemType right;
            s32 rightId;
            ItemType left;
            s32 leftId;
            Inventory::GetInstance()->GetEquippedItem(unit, SLOT_RIGHT_HAND, &right, &rightId);
            Inventory::GetInstance()->GetEquippedItem(unit, SLOT_LEFT_HAND, &left, &leftId);
            gJobData.SetWeaponAppearance(appearance.mJob, left, leftId, right, &appearance);
            character->SetAppearance(appearance);
            character->LoadParts(appearance.mWeapon, 4);
            character->LoadParts(appearance.mShield, 3);
        }
    }

    void cSmithy::LoadFaces() {
        for (s32 i = 0; i < 3; ++i) {
            char path[512]        = {0};
            cCharacter *character = data_020ddb08->GetCharacter(i);
            if (!character) {
                mFaces[i].mLoaded = false;
                continue;
            }
            CharacterAppearance appearance = character->GetAppearance();
            u8 gender                      = appearance.mHead / 23;
            u8 face                        = appearance.mHead % 23;
            u8 palette                     = appearance.mPalette % 8;
            u16 file                       = face + (0x1600 + gender * 128);
            FS_ChangeDir(data_020ddb30->Get2DPath("/up_menu/face"));
            sprintf(path, "sis%4x_%d_%c.NCGR", file, face + 1, gender == 0 ? 'm' : 'f');
            MenuCharacters chars;
            chars.Load(path);
            sprintf(path, "%s", data_020c4d54[palette]);
            MenuPalette colors;
            colors.Load(path);
            LoadObjChars(MenuManager::GetInstance()->GetMainObj(), &mFaces[i].mChars, &chars);
            LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mFaces[i].mPalette, &colors);
            sprintf(path, "sis%4x_%d_%c.NCER", file, face + 1, gender == 0 ? 'm' : 'f');
            mFaces[i].mCells.Load(path);
            sprintf(path, "sis%4x_%d_%c.NANR", file, face + 1, gender == 0 ? 'm' : 'f');
            mFaces[i].mAnimations.Load(path);
            mFaces[i].mLoaded = true;
        }
    }

    void cSmithy::FreeFaces() {
        for (s32 i = 0; i < 3; ++i) {
            if (mFaces[i].mLoaded) {
                MenuManager::GetInstance()->GetMainObj()->FreeChars(&mFaces[i].mChars);
                MenuManager::GetInstance()->GetMainObjPalette()->FreePalette(&mFaces[i].mPalette);
                mFaces[i].mCells.Free();
                mFaces[i].mAnimations.Free();
                mFaces[i].mLoaded = false;
            }
        }
    }

} // namespace Smithy
