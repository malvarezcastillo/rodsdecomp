#include "Graphics/FadeManager.hpp"
#include "Graphics/cG2DCellAnim.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Menu/cFieldMenuMode.hpp"
#include "Network/Network.hpp"

namespace FieldText {
    static s16 sFloorStride = 2;
    // The game uses UTF-8 here. Escape the non-ASCII text to bypass Shift JIS conversion.
    // The Korean entry repeats the Japanese unlock message.
    static char sClearedEn[] = "Floor %d cleared!!";
    // %d階クリア！！
    static char sClearedJa[]  = "%d\xe9\x9a\x8e\xe3\x82\xaf\xe3\x83\xaa\xe3\x82\xa2\xef\xbc\x81\xef\xbc\x81";
    static char sClearedKo[]  = "%d\xec\xb8\xb5\xed\x81\xb4\xeb\xa6\xac\xec\x96\xb4\xef\xbc\x81\xef\xbc\x81";
    static char sUnlockedEn[] = "You may begin on Floor %d \nfrom now on.";
    // Same text, separate buffer.
    static char sUnlockedKo[] =
        "\xe6\xac\xa1\xe5\x9b\x9e\xe3\x80\x81%"
        "d\xe9\x9a\x8e\xe3\x81\x8b\xe3\x82\x89\xe6\x94\xbb\xe7\x95\xa5\xe3\x81\x99\xe3\x82\x8b\xe3\x81\x93\xe3\x81\xa8\xe3\x81"
        "\x8c\n\xe5\x8f\xaf\xe8\x83\xbd\xe3\x81\xab\xe3\x81\xaa\xe3\x82\x8a\xe3\x81\xbe\xe3\x81\x97\xe3\x81\x9f\xe3\x80\x82";
    // 次回、%d階から攻略することが\n可能になりました。
    static char sUnlockedJa[] =
        "\xe6\xac\xa1\xe5\x9b\x9e\xe3\x80\x81%"
        "d\xe9\x9a\x8e\xe3\x81\x8b\xe3\x82\x89\xe6\x94\xbb\xe7\x95\xa5\xe3\x81\x99\xe3\x82\x8b\xe3\x81\x93\xe3\x81\xa8\xe3\x81"
        "\x8c\n\xe5\x8f\xaf\xe8\x83\xbd\xe3\x81\xab\xe3\x81\xaa\xe3\x82\x8a\xe3\x81\xbe\xe3\x81\x97\xe3\x81\x9f\xe3\x80\x82";
    static const char *sFloorMessages[] = {sClearedJa, sUnlockedJa, sClearedEn, sUnlockedEn, sClearedKo, sUnlockedKo, NULL};

    class cFieldText : public cFieldMenuMode {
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
        /* 610C */ cNtrBgScrVrmBlk mBg1;
        /* 6138 */ cNtrBgScrVrmBlk mBg3;
        /* 6164 */ cNtrBgChrVrmBlk mBgChars;
        /* 6188 */ cNtrPltRamBlk mBgPalette;
        /* 61A8 */ cG2DCellAnim mIcon;
        /* 6214 */ fx32 mIconX;
        /* 6218 */ fx32 mIconY;
        /* 621C */ s32 mUnk_621C;
        /* 6220 */ s32 mUnk_6220;
        /* 6224 */ fx32 mUnk_6224;
        /* 6228 */

        cFieldText();
        virtual ~cFieldText();
        virtual void Init();
        virtual void AllocateScreens();
        virtual void LoadGraphics();
        virtual void FreeGraphics();
        virtual void Release();
        virtual void VBlank(s32 arg);
        virtual s32 Update(fx32 step);
        virtual s32 Draw();
        virtual u8 HandleTouch(MenuTouch *touch, u8 result);

        void InitGraphics();
        void DrawText();
        void DrawButtons();
        void ClearText();
        void LoadPalette(cNtrPltRamBlk *block, const char *path);
        void ShowText(s32 id, u16 y, u16 x = 34) {
            mMessage.SetMessage(id);
            this->DrawMessage(mText, 32, 1, &mMessage, false, x, y, 0, 0);
        }
    };

    cFieldText::cFieldText() :
        mMessage(80 * data_020ddb30->GetTextCapacityMultiplier()),
        mMessageBuffer(0) {
        mMenuId     = 7;
        mNextMenuId = 7;
        mState      = 0;
    }

    cFieldText::~cFieldText() {
        this->Release();
    }

    void cFieldText::Init() {
        if (mState != 0) {
            return;
        }
        this->InitGraphics();
        this->AllocateScreens();
        this->LoadGraphics();
        mState    = 6;
        mIconX    = 228 * FX32_ONE;
        mIconY    = 188 * FX32_ONE;
        mUnk_621C = -20;
        mUnk_6220 = 0;
        mUnk_6224 = FX32_ONE;
        mRedraw   = true;
    }

    void cFieldText::InitGraphics() {
        GXS_SetGraphicsMode(GX_BGMODE_0);
        GXS_SetVisibleWnd(GX_WNDMASK_NONE);
        GXS_SetVisiblePlane(GX_PLANEMASK_BG1 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
        GXS_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
        G2S_SetBG0Priority(0);
        G2S_SetBG1Priority(1);
        G2S_BG1Mosaic(FALSE);
        G2S_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0000, GX_BG_CHARBASE_0x00000,
                          GX_BG_EXTPLTT_23);
        G2S_SetBG1Offset(0, 0);
        G2S_SetBG3Priority(2);
        G2S_BG3Mosaic(FALSE);
        G2S_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x00000);
        G2S_BlendNone();
    }

    void cFieldText::AllocateScreens() {
        MenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 0, 0);
        MenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 0, 2);
        MI_CpuClearFast(mText, sizeof(mText));
    }

    void cFieldText::LoadGraphics() {
        MI_CpuClear8((void *) HW_DB_BG_PLTT, HW_DB_BG_PLTT_SIZE);
        MenuManager::GetInstance()->GetSubBg()->AllocateTiles(&mTextChars, 2, 32 * 24);
        MenuManager::GetInstance()->GetSubOam()->Clear();
        MI_CpuCopyFast(MenuManager::GetInstance()->GetSubOam()->mObjects, (void *) HW_DB_OAM, HW_DB_OAM_SIZE);
        {
            MenuCharacters file;
            file.Load(data_020ddb30->Get2DPath("/up_menu/cell/sis1970_multi.NCGR"));
            LoadObjChars(MenuManager::GetInstance()->GetSubObj(), &mObjChars, &file);
        }
        {
            MenuPalette file;
            file.Load(data_020ddb30->Get2DPath("/up_menu/cell/sis1970_multi.NCLR"));
            LoadObjPalette(MenuManager::GetInstance()->GetSubObjPalette(), &mObjPalette, &file);
        }
        mCells.Load(data_020ddb30->Get2DPath("/up_menu/cell/sis1970_multi.NCER"));
        mAnimations.Load(data_020ddb30->Get2DPath("/up_menu/cell/sis1970_multi.NANR"));

        mIcon.Init(mCells.mData, mAnimations.mData, NULL);
        mIcon.SetSequence(8, true);
        cBuffer buffer(0);
        if (MenuManager::GetInstance()->mFieldTextId == 38) {
            buffer.Load(data_020ddb30->Get2DPath("/up_menu/bg/sis1523_mejo_bg_ncl.bin"));
            cNcl file(buffer.mData);
            s32 size = file.GetSize();
            MenuManager::GetInstance()->GetSubBgPalette()->Allocate(&mBgPalette, size);
            MI_CpuCopyFast(file.GetColors(), mBgPalette.GetAddress(), size);
        } else {
            buffer.Load(data_020ddb30->Get2DPath("/up_menu/bg/sis1500_menu_bg_ncl.bin"));
            cNcl file(buffer.mData);
            s32 size = file.GetSize();
            MenuManager::GetInstance()->GetSubBgPalette()->Allocate(&mBgPalette, size);
            MI_CpuCopyFast(file.GetColors(), mBgPalette.GetAddress(), size);
        }
        {
            buffer.Load(data_020ddb30->Get2DPath("/up_menu/bg/sis1960_text_bg_ncg.bin"));
            cNcg file(buffer.mData);
            s32 size = file.GetSize();
            MenuManager::GetInstance()->GetSubBg()->AllocateChars(&mBgChars, 8, size);
            MI_CpuCopyFast(file.GetTiles(), mBgChars.GetAddress(), size);
        }
        {
            buffer.Load(data_020ddb30->Get2DPath("/up_menu/bg/sis1960_text_bg1_nsc.bin"));
            cNsc file(buffer.mData);
            CopyBgScreen(file, mBg3, mBgChars, mBgPalette, 3, false);
        }
        this->LoadPalette(&mTextPalette, data_020ddb30->GetLocalizedPath("font.NCLR", 0));
        u16 *map = (u16 *) mBg1.GetAddress();
        u16 tile = mTextChars.GetTileOffset(1) | (mTextPalette.mFirstPalette << 12);
        for (u16 i = 0; i < 32 * 24; ++i) {
            map[i] = i + tile;
        }
        if (!mMessageBuffer.mData) {
            mMessageBuffer.LoadFile(data_020ddb30->GetLocalizedPath("msg_multiPlay.msg", 0));
            mMessage.SetData(mMessageBuffer.mData);
            mMessage.SetMessage(0);
            mMessage.mLineSpacing = 4;
        }
    }

    s32 cFieldText::Update(fx32 step) {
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
                break;
        }
        return 7;
    }

    u8 cFieldText::HandleTouch(MenuTouch *touch, u8 result) {
        if (FadeManager::GetInstance()->mFading) {
            result = 0;
        }
        return result;
    }

    s32 cFieldText::Draw() {
        switch (mState) {
            case 8:
                return 1;
            case 4:
            case 5:
            case 6:
                mIcon.Tick(FX32_ONE);
                if (mRedraw) {
                    this->ClearText();
                    this->DrawText();
                    mRedraw = false;
                }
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

    void cFieldText::DrawText() {
        switch (MenuManager::GetInstance()->mFieldTextId) {
            case 0:
                this->ShowText(0, 84);
                break;
            case 1:
                this->ShowText(1, 84);
                break;
            case 2:
                this->ShowText(3, 84);
                break;
            case 3:
                this->ShowText(2, 84);
                break;
            case 4:
                this->ShowText(1, 84);
                break;
            case 5:
                this->ShowText(7, 52);
                this->ShowText(8, 100);
                break;
            case 6:
                this->ShowText(9, 84);
                break;
            case 7: {
                u8 floor = data_020ddb30->mFloor;
                if (floor == 15 || floor == 30) {
                    mMessage.Format(sFloorMessages[sFloorStride * data_020ddb30->mLanguage], floor);
                    this->DrawMessage(mText, 32, 12, &mMessage, false, 84, 76, 0, 0);
                    mMessage.Format((sFloorMessages + 1)[sFloorStride * data_020ddb30->mLanguage], floor + 1);
                    this->DrawMessage(mText, 32, 1, &mMessage, false, 42, 92, 0, 0);
                } else {
                    mMessage.Format(sFloorMessages[sFloorStride * data_020ddb30->mLanguage], floor);
                    this->DrawMessage(mText, 32, 12, &mMessage, false, 84, 92, 0, 0);
                }
            } break;
            case 8:
                this->ShowText(23, 92, 84);
                break;
            case 9:
                this->ShowText(22, 92, 72);
                break;
            case 10:
                if (data_020ddb30->mMultiplayerMode == Multiplayer::MODE_NONE) {
                    mMessage.SetMessage(18);
                } else {
                    mMessage.SetMessage(17);
                }
                this->DrawMessage(mText, 32, 1, &mMessage, false, 34, 76, 0, 0);
                break;
            case 11:
                this->ShowText(24, 92);
                break;
            case 12:
                this->ShowText(19, 84);
                break;
            case 13:
                this->ShowText(21, 84);
                break;
            case 14:
                this->ShowText(20, 76);
                break;
            case 15:
                this->ShowText(40, 84);
                break;
            case 16:
                this->ShowText(41, 92);
                break;
            case 17:
                this->ShowText(58, 76);
                break;
            case 18:
                this->ShowText(59, 84);
                break;
            case 19:
                this->ShowText(91, 92);
                break;
            case 20:
                this->ShowText(92, 76);
                break;
            case 21:
                this->ShowText(93, 92);
                break;
            case 22:
                this->ShowText(94, 92);
                break;
            case 23:
                this->ShowText(95, 92);
                break;
            case 24:
                this->ShowText(96, 92);
                break;
            case 25:
                this->ShowText(63, 84);
                break;
            case 26:
                this->ShowText(64, 84);
                break;
            case 27:
                this->ShowText(87, 92);
                break;
            case 28:
                this->ShowText(88, 76);
                break;
            case 29:
                this->ShowText(113, 52);
                break;
            case 30:
                this->ShowText(114, 68);
                break;
            case 31:
                this->ShowText(119, 84);
                break;
            case 32:
                this->ShowText(120, 92);
                break;
            case 33:
                this->ShowText(121, 92);
                break;
            case 34:
                this->ShowText(122, 92);
                break;
            case 35:
                this->ShowText(123, 92);
                break;
            case 36:
                this->ShowText(173, 84);
                break;
            case 37:
                this->ShowText(189, 58, 26);
                break;
            case 38:
                MenuManager::GetInstance()->SetMenuMessage(61);
                this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 34, 64, 0, 0);
                MenuManager::GetInstance()->SetMenuMessage(62);
                this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 34, 88, 0, 0);
                MenuManager::GetInstance()->SetMenuMessage(63);
                this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 34, 112, 0, 0);
                break;
            case 39:
                this->ShowText(190, 56);
                break;
            case 40:
                this->ShowText(191, 56);
                break;
        }
    }

    void cFieldText::DrawButtons() {
        if (MenuManager::GetInstance()->mShowLinkLevel) {
            u8 sequence = 0;
            if (data_020ddb30->mMultiplayerMode == Multiplayer::MODE_WIFI) {
                sequence = 4;
            }
            s32 level = 0;
            if (Multiplayer::GetInstance()) {
                level = Multiplayer::GetInstance()->GetLinkLevel();
            }
            sequence += level;
            DrawSubCell(&mCells, &mAnimations, 240, 0, mObjChars, mObjPalette, 2, sequence, 0);
        }
        s32 priority      = mUnk_621C > 0 ? 0x42 : 2;
        u8 palette        = mObjPalette.mFirstPalette;
        u16 tile          = mObjChars.mTileOffset;
        MenuManager *menu = MenuManager::GetInstance();
        menu->GetSubOam()->DrawAnimation(&mIcon, mIconX >> FX32_SHIFT, mIconY >> FX32_SHIFT, tile, palette, priority);
    }

    void cFieldText::VBlank(s32 arg) {
        if (mState == 5 || mState == 6 || mState == 10) {
            MI_CpuCopyFast(MenuManager::GetInstance()->GetSubOam()->mObjects, (void *) HW_DB_OAM, HW_DB_OAM_SIZE);
            MenuManager::GetInstance()->GetSubOam()->Clear();
            MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
        }
    }

    void cFieldText::Release() {
        this->FreeGraphics();
    }

    void cFieldText::FreeGraphics() {
        if (!mObjChars.IsAllocated()) {
            return;
        }
        this->ClearText();
        MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
        mMessageBuffer.Free();
        MenuManager::GetInstance()->GetSubOam()->Clear();
        MI_CpuCopyFast(MenuManager::GetInstance()->GetSubOam()->mObjects, (void *) HW_DB_OAM, HW_DB_OAM_SIZE);
        mCells.Free();
        mAnimations.Free();
        MenuManager::GetInstance()->GetSubObj()->FreeChars(&mObjChars);
        MenuManager::GetInstance()->GetSubObjPalette()->FreePalette(&mObjPalette);
        MenuManager::GetInstance()->GetSubBg()->FreeChars(&mTextChars);
        MenuManager::GetInstance()->GetSubBg()->FreeChars(&mBgChars);
        MenuManager::GetInstance()->GetSubBgPalette()->FreePalette(&mTextPalette);
        MenuManager::GetInstance()->GetSubBgPalette()->FreePalette(&mBgPalette);
        MenuManager::GetInstance()->GetSubBg()->FreeScreen(&mBg1);
        MenuManager::GetInstance()->GetSubBg()->FreeScreen(&mBg3);
        GXS_SetVisiblePlane(GX_PLANEMASK_NONE);
    }

    void cFieldText::ClearText() {
        MI_CpuClearFast(mText, sizeof(mText));
    }

    void cFieldText::LoadPalette(cNtrPltRamBlk *block, const char *path) {
        LoadSubPalette(block, path);
    }
} // namespace FieldText
