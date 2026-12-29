#include "Character/cCharacter.hpp"
#include "Graphics/FadeManager.hpp"
#include "Graphics/Renderer.hpp"
#include "Graphics/cG2DCellAnim.hpp"
#include "Graphics/cTexVrm.hpp"
#include "Guild/cGuildManager.hpp"
#include "Map/CMapScript.hpp"
#include "Map/FieldCursor.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Menu/MenuInput.hpp"
#include "Menu/MenuMotion.hpp"
#include "Script/CFlag.hpp"
#include "Script/CommonScript.hpp"
#include "Skill/AttackManager.hpp"
#include "Skill/SkillManager.hpp"
#include "Sound/SoundManager.hpp"
#include "Text/CFontManager.hpp"

#include <stdio.h>

namespace TownMenu {

    enum Button {
        ENTRY_BUTTON = 0,
        UP_BUTTON    = 4,
        DOWN_BUTTON  = 5
    };

    enum Action {
        NONE,
        OPEN_SHOPS,
        OPEN_LOCATIONS,
        OPEN_EXITS,
        LEAVE,
        TRAVEL,
        SAVE,
        ENTER_SHOP,
        ENTER_LOCATION,
        BACK,
        END
    };

    struct Entry {
        /* 00 */ u8 action;
        /* 01 */ u8 message;
        /* 02 */ u16 firstProgress;
        /* 04 */ u16 lastProgress;
        /* 06 */ u16 flag;
        /* 08 */ u8 value;
        /* 0A */ u16 mapType;
        /* 0C */ u8 mapNo;
        /* 10 */ fx32 x;
        /* 14 */ fx32 y;
        /* 18 */ fx32 z;
    /* 1C */
    };

    class cTownMenu : public cFieldMenuMode {
    public:
        struct Position {
            /* 00 */ s16 x;
            /* 02 */ s16 y;
        /* 04 */
        };

        /* 0020 */ cMessage mMessage;
        /* 0048 */ cBuffer mMessageBuffer;
        /* 0054 */ cNtrPltRamBlk mTextPalette;
        /* 0074 */ cNtrBgChrVrmBlk mTextChars;
        /* 0098 */ u8 mText[32 * 24 * 32];
        /* 6098 */ cNtrObjChrVrmBlk mObjChars;
        /* 60BC */ cNtrPltRamBlk mObjPalette;
        /* 60DC */ MenuCells mCells;
        /* 60F4 */ MenuAnimations mAnimations;
        /* 610C */ cNtrBgScrVrmBlk mBg0;
        /* 6138 */ cNtrBgScrVrmBlk mBg1;
        /* 6164 */ cNtrBgScrVrmBlk mBg2;
        /* 6190 */ cNtrBgScrVrmBlk mBg3;
        /* 61BC */ cNtrBgChrVrmBlk mWindowChars;
        /* 61E0 */ cNtrPltRamBlk mWindowPalette;
        /* 6200 */ cNtrBgChrVrmBlk mTownChars;
        /* 6224 */ cNtrPltRamBlk mTownPalette;
        /* 6244 */ cNtrPltRamMngr mTownExtPalette;
        /* 6270 */ cNtrBgChrVrmBlk mKafraChars;
        /* 6294 */ cNtrPltRamBlk mKafraPalette;
        /* 62B4 */ cNtrPltRamMngr mKafraExtPalette;
        /* 62E0 */ cG2DCellAnim mUp;
        /* 634C */ cG2DCellAnim mDown;
        /* 63B8 */ cG2DCellAnim mMore;
        /* 6424 */ s8 mSelected;
        /* 6428 */ Entry mEntries[20];
        /* 6658 */ u8 mCount;
        /* 6659 */ u8 mFirst;
        /* 665A */ u8 mPrev;
        /* 665B */ u8 mTown;
        /* 665C */ u8 mMessageId;
        /* 665D */ u8 mLength;
        /* 665E */ u8 mMessagePage;
        /* 665F */ bool mNextPage;
        /* 6660 */ bool mShowingMessage;
        /* 6661 */ u8 mDelay;
        /* 6662 */ bool mSwitchSubMenu;
        /* 6663 */ bool mIntro;
        /* 6664 */ u8 mScroll;
        /* 6666 */ Position mPositions[4];
        /* 6676 */ u8 mRepeat;
        /* 6677 */ bool mPlayMusic;
        /* 6678 */ bool mLeaving;
        /* 667A */ u16 mUnk_667A;
        /* 667C */ MenuMotion mMotion;
    /* 68FC */

        cTownMenu();
        virtual ~cTownMenu();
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
        void DrawText();
        void DrawButtons();
        u16 GetTileOffset() const {
            return mObjChars.mTileOffset;
        }
        u8 GetPalette() const {
            return mObjPalette.mFirstPalette;
        }
        void ClearText();
        bool CheckButton(MenuTouch *touch, u8 index, u8 *result);
        void LoadPalette(cNtrPltRamBlk *block, const char *path);
        void StartMessage(u8 id);
        void NextPage();
        s32 DrawDescription(void *tiles, u16 stride, s32 color, cMessage *message, u16 x, u16 y, s32 font, u8 length,
                            u8 spacing);
        void SelectEntry();
        void MoveParty();
        void OpenSaveMenu();
        void ChangeSubMenu(s32 id);
        void Scroll(bool down);
        void RunScript();
        void LoadEntries(u8 list);
        void StartScroll(u8 type);
        void FreeField();
    };

    static const MenuRect sButtons[] = {{8, 27, 127, 46},  {8, 48, 127, 67}, {8, 69, 127, 88},
                                        {8, 90, 127, 109}, {40, 9, 98, 24},  {40, 112, 98, 127}};
    static const s32 sTextColors[]   = {0, 1, 2, 3, 6, 9, 12};

    static const Entry sTown4Shops[] = {
        {BACK, 64},
        {ENTER_SHOP, 0, 0, 0, 0, 0, GameData::MAP_LIGHTHALZEN_WEAPON_SHOP, 0, 1339, 32, 5278},
        {ENTER_SHOP, 2, 0, 0, 0, 0, GameData::MAP_LIGHTHALZEN_ITEM_SHOP, 0, 1362, 32, 3019},
        {ENTER_SHOP, 4, 0, 0, 0, 0, GameData::MAP_LIGHTHALZEN_BAR, 0, 5652, 32, 1147},
        {ENTER_SHOP, 6, 0, 0, 0, 0, GameData::MAP_LIGHTHALZEN_HOTEL, 0, 3570, 32, 2801},
        {END},
    };
    static const Entry sTown0Menu[] = {
        {OPEN_SHOPS, 58}, {ENTER_LOCATION, 54, 301, 304, 0, 0, 71, 0, 1362, 32, 3019},  {OPEN_EXITS, 62},
        {SAVE, 40},       {ENTER_LOCATION, 42, 500, 0, 439, 0, 88, 0, -2983, 32, 1373}, {END},
    };
    static const Entry sTown0Locations[] = {
        {BACK, 64},
        {END},
    };
    static const Entry sTown0Exits[] = {
        {LEAVE, 12, 0, 0, 0, 0, GameData::MAP_WEST_PRONTERA_WOODS, 2, -12388, 32, 40547},
        {LEAVE, 20, 0, 0, 0, 0, GameData::MAP_GEFFEN_BRIDGE, 5, 80153, 32, 15160},
        {BACK, 66},
        {END},
    };
    static const Entry sTown1Menu[] = {
        {OPEN_SHOPS, 58},
        {OPEN_EXITS, 62},
        {SAVE, 40},
        {END},
    };
    static const Entry sTown1Shops[] = {
        {BACK, 64},
        {ENTER_SHOP, 0, 0, 0, 0, 0, GameData::MAP_MOROCC_WEAPON_SHOP, 0, 1339, 32, 5278},
        {ENTER_SHOP, 2, 0, 0, 0, 0, GameData::MAP_MOROCC_ITEM_SHOP, 0, 1362, 32, 3019},
        {ENTER_SHOP, 4, 0, 0, 0, 0, GameData::MAP_MOROCC_BAR, 0, 5652, 32, 1147},
        {ENTER_SHOP, 6, 0, 0, 0, 0, GameData::MAP_MOROCC_HOTEL, 0, 3570, 32, 2801},
        {ENTER_SHOP, 8, 0, 0, 0, 0, GameData::MAP_MOROCC_SMITHY, 0, 1507, 32, 2584},
        {END},
    };
    static const Entry sTown3Locations[] = {
        {BACK, 64},
        {END},
    };
    static const Entry sTown1Exits[] = {
        {LEAVE, 18, 0, 0, 0, 0, 11, 10, -794, 32, 10240},
        {BACK, 66},
        {END},
    };
    static const Entry sTown2Menu[] = {
        {OPEN_SHOPS, 58},
        {OPEN_LOCATIONS, 60},
        {OPEN_EXITS, 62},
        {SAVE, 40},
        {ENTER_LOCATION, 48, 500, 0, 0, 0, GameData::MAP_GUILD_1, 0, 1838, 32, 4780},
        {ENTER_LOCATION, 56, 0, 0, 0, 0, 64, 0, 875, 32, 2871},
        {TRAVEL, 50, 601, 601, 18, 0, 81, 0, 0, 32},
        {TRAVEL, 50, 601, 601, 18, 1, 81, 0, 0, 32},
        {TRAVEL, 50, 602, 604, 0, 0, 81, 0, 0, 32},
        {TRAVEL, 50, 605, 605, 57, 0, 81, 0, 0, 32},
        {TRAVEL, 50, 605, 605, 57, 1, 81, 0, 0, 32},
        {TRAVEL, 50, 606, 699, 0, 0, 81, 0, 0, 32},
        {TRAVEL, 50, 800, 0, 0, 0, 81, 0, 0, 32},
        {END},
    };
    static const Entry sTown2Shops[] = {
        {BACK, 64},
        {ENTER_SHOP, 0, 0, 0, 0, 0, GameData::MAP_PRONTERA_WEAPON_SHOP, 0, 1339, 32, 5278},
        {ENTER_SHOP, 2, 0, 0, 0, 0, GameData::MAP_PRONTERA_ITEM_SHOP, 0, 1362, 32, 3019},
        {ENTER_SHOP, 4, 0, 0, 0, 0, GameData::MAP_PRONTERA_BAR, 0, 5652, 32, 1147},
        {ENTER_SHOP, 6, 0, 0, 0, 0, GameData::MAP_PRONTERA_HOTEL, 0, 3570, 32, 2801},
        {ENTER_SHOP, 8, 0, 0, 0, 0, GameData::MAP_PRONTERA_SMITHY, 0, 1507, 32, 2584},
        {END},
    };
    static const Entry sTown2Locations[] = {
        {ENTER_LOCATION, 26, 0, 0, 0, 0, GameData::MAP_SWORDSMAN_GUILD, 0, 2376, 32, 2007},
        {ENTER_LOCATION, 28, 0, 0, 0, 0, GameData::MAP_MAGICIAN_GUILD, 0, 2376, 32, 2007},
        {ENTER_LOCATION, 32, 0, 0, 0, 0, GameData::MAP_ARCHER_GUILD, 0, 2376, 32, 2007},
        {ENTER_LOCATION, 30, 0, 0, 0, 0, GameData::MAP_ACOLYTE_GUILD, 0, 2335, 32, 2171},
        {ENTER_LOCATION, 34, 0, 0, 0, 0, GameData::MAP_THIEF_GUILD, 0, 2376, 32, 2007},
        {ENTER_LOCATION, 36, 0, 0, 0, 0, GameData::MAP_MERCHANT_GUILD, 0, 2048, 32, 2048},
        {ENTER_LOCATION, 38, 0, 0, 0, 0, GameData::MAP_TAEKWON_GUILD, 0, 0, 32, 3359},
        {BACK, 64},
        {END},
    };
    static const Entry sTown2Exits[] = {
        {LEAVE, 10, 0, 0, 0, 0, 13, 7, 41411, 32, -14646},
        {BACK, 66},
        {END},
    };
    static const Entry sTown3Menu[] = {
        {OPEN_SHOPS, 58},
        {OPEN_EXITS, 62},
        {TRAVEL, 52, 0, 699, 1918, 0, 81, 0, 0, 32},
        {TRAVEL, 52, 700, 700, 1918, 0, 81, 0, 0, 32},
        {TRAVEL, 52, 701, 799, 1918, 0, 81, 0, 0, 32},
        {TRAVEL, 52, 800, 0, 0, 0, 81, 0, 0, 32},
        {SAVE, 40},
        {END},
    };
    static const Entry sTown3Shops[] = {
        {BACK, 64},
        {ENTER_SHOP, 0, 0, 0, 0, 0, GameData::MAP_JUNO_WEAPON_SHOP, 0, 1339, 32, 5278},
        {ENTER_SHOP, 2, 0, 0, 0, 0, GameData::MAP_JUNO_ITEM_SHOP, 0, 1362, 32, 3019},
        {ENTER_SHOP, 4, 0, 0, 0, 0, GameData::MAP_JUNO_BAR, 0, 5652, 32, 1147},
        {ENTER_SHOP, 6, 0, 0, 0, 0, GameData::MAP_JUNO_HOTEL, 0, 3570, 32, 2801},
        {ENTER_SHOP, 8, 0, 0, 0, 0, GameData::MAP_JUNO_SMITHY, 0, 1507, 32, 2584},
        {END},
    };
    static const Entry sTown4Locations[] = {
        {BACK, 64},
        {END},
    };
    static const Entry sTown4Exits[] = {
        {LEAVE, 14, 0, 0, 0, 0, 16, 6, -44220, 32, 49526},
        {BACK, 66},
        {END},
    };
    static const Entry sTown4Menu[] = {
        {OPEN_SHOPS, 58},
        {OPEN_EXITS, 62},
        {SAVE, 40},
        {LEAVE, 22, 606, 606, 21, 0, GameData::MAP_LIGHTHALZEN, 1, 0, 32, 33997},
        {LEAVE, 22, 606, 606, 21, 1, GameData::MAP_LABORATORY_B1F, 7, 0, 32, 33997},
        {LEAVE, 22, 607, 799, 0, 0, GameData::MAP_LABORATORY_B1F, 7, 0, 32, 33997},
        {LEAVE, 22, 901, 0, 0, 0, GameData::MAP_LABORATORY_B1F, 7, 0, 32, 33997},
        {LEAVE, 24, 0, 900, 1930, 1, GameData::MAP_LABORATORY_B1F, 2, 45056, 32, -45056},
        {ENTER_LOCATION, 42, 900, 0, 422, 0, 89, 0, -3016, 32, 1573},
        {END},
    };
    static const Entry sTown0Shops[] = {
        {BACK, 64},
        {ENTER_SHOP, 0, 0, 0, 0, 0, GameData::MAP_GEFFEN_WEAPON_SHOP, 0, 1802, 32, 5775},
        {ENTER_SHOP, 2, 0, 0, 0, 0, GameData::MAP_GEFFEN_ITEM_SHOP, 0, 1362, 32, 3019},
        {ENTER_SHOP, 4, 0, 0, 0, 0, GameData::MAP_GEFFEN_BAR, 0, 6349, 32, 2130},
        {ENTER_SHOP, 6, 0, 0, 0, 0, GameData::MAP_GEFFEN_HOTEL, 0, 3527, 32, 3555},
        {END},
    };
    static const Entry sTown1Locations[] = {
        {BACK, 64},
        {END},
    };
    static const Entry sTown3Exits[] = {
        {LEAVE, 14, 0, 0, 0, 0, 16, 1, -3294, 8224, -49992},
        {BACK, 66},
        {END},
    };
    static const Entry *sLists[] = {
        sTown0Menu,      sTown0Shops, sTown0Locations, sTown0Exits,     sTown1Menu,      sTown1Shops, sTown1Locations,
        sTown1Exits,     sTown2Menu,  sTown2Shops,     sTown2Locations, sTown2Exits,     sTown3Menu,  sTown3Shops,
        sTown3Locations, sTown3Exits, sTown4Menu,      sTown4Shops,     sTown4Locations, sTown4Exits,
    };

    cTownMenu::cTownMenu() :
        mMessage(64 * data_020ddb30->GetTextCapacityMultiplier()),
        mMessageBuffer(0),
        mTownExtPalette(true),
        mKafraExtPalette(true) {
        mLeaving    = false;
        mMenuId     = 39;
        mNextMenuId = 39;
        mState      = 0;
    }

    cTownMenu::~cTownMenu() {
        this->Release();
    }

    void cTownMenu::Init() {
        if (mState != 0) {
            return;
        }
        DisableVramBanks();
        GX_SetBankForTex(GX_VRAM_TEX_0_D);
        GX_SetBankForTexPltt(GX_VRAM_TEXPLTT_0_F);
        GX_SetBankForBG(GX_VRAM_BG_256_AB);
        GX_SetBankForOBJ(GX_VRAM_OBJ_16_G);
        GX_SetBankForBGExtPltt(GX_VRAM_BGEXTPLTT_0123_E);
        GX_SetBankForSubBG(GX_VRAM_SUB_BG_32_H);
        GX_SetBankForSubOBJ(GX_VRAM_SUB_OBJ_16_I);
        MenuManager::GetInstance()->InitVram(GX_VRAM_BG_256_AB, GX_VRAM_OBJ_16_G, GX_VRAM_SUB_BG_32_H, GX_VRAM_SUB_OBJ_16_I);
        u8 returning                                  = MenuManager::GetInstance()->mShopTown != -1 ? 1 : 0;
        mTown                                         = MenuManager::GetInstance()->GetTownIndex(data_020ddb30->mMapType);
        u8 town                                       = mTown;
        MenuManager::GetInstance()->mShopTown         = town;
        MenuManager::GetInstance()->mHasEventPosition = 1;
        if (data_020ddb30->mFlags->Test(GameData::FLAG_RETURN_TO_TOWN_MENU)) {
            data_020ddb30->mFlags->Clear(GameData::FLAG_RETURN_TO_TOWN_MENU);
            this->LoadEntries(1);
            returning = 1;
        } else {
            this->LoadEntries(0);
        }
        mNextPage       = false;
        mShowingMessage = false;
        mIntro          = true;
        mMessageId      = 0;
        mMessagePage    = 0;
        mSwitchSubMenu  = false;
        mPlayMusic      = true;
        mRepeat         = 0;
        mUnk_667A       = 0;
        mLeaving        = false;
        this->StartScroll(1);
        this->InitGraphics();
        this->AllocateScreens();
        this->LoadGraphics();
        mState = 6;
        this->StartMessage(70 + 2 * mTown + returning);
        cGuildManager::GetInstance()->UpdateOrderAble(mTown);
        this->RunScript();
    }

    void cTownMenu::InitGraphics() {
        mTownExtPalette.Init(2);
        mKafraExtPalette.Init(4);
        GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_2D);
        MenuManager::GetInstance()->GetMainBg()->Init(GX_VRAM_BG_256_AB, 0, 0);
        GX_SetVisibleWnd(GX_WNDMASK_NONE);
        GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
        GX_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
        G2_SetBG0Priority(3);
        G2_BG0Mosaic(FALSE);
        G2_SetBG0Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_256, GX_BG_SCRBASE_0x1800, GX_BG_CHARBASE_0x18000,
                         GX_BG_EXTPLTT_01);
        G2_SetBG0Offset(0, 0);
        G2_SetBG1Priority(0);
        G2_BG1Mosaic(FALSE);
        G2_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0000, GX_BG_CHARBASE_0x00000,
                         GX_BG_EXTPLTT_23);
        G2_SetBG1Offset(0, 0);
        G2_SetBG2Priority(2);
        G2_BG2Mosaic(FALSE);
        G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_256, GX_BG_SCRBASE_0x0800, GX_BG_CHARBASE_0x14000);
        G2_SetBG2Offset(128, 16);
        G2_SetBG3Priority(1);
        G2_BG3Mosaic(FALSE);
        G2_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x10000);
        G2_SetBG3Offset(0, 0);
        G2_BlendNone();
        G2_SetBlendAlpha(0, 1, 8, 6);
    }

    void cTownMenu::AllocateScreens() {
        MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg0, 0, 0, 24, 0, 1, 6, 3);
        MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 0, 0);
        MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 1, 5, 1);
        MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 4, 2);
        MI_CpuClearFast(mText, sizeof(mText));
    }

#define TOWN_BG_PATH(path, ext)                                                   \
    switch (mTown) {                                                              \
        case 0:                                                                   \
            path = data_020ddb30->Get2DPath("/town_menu/bg/sis1925_" ext ".bin"); \
            break;                                                                \
        case 1:                                                                   \
            path = data_020ddb30->Get2DPath("/town_menu/bg/sis1923_" ext ".bin"); \
            break;                                                                \
        case 2:                                                                   \
            path = data_020ddb30->Get2DPath("/town_menu/bg/sis1921_" ext ".bin"); \
            break;                                                                \
        case 3:                                                                   \
            path = data_020ddb30->Get2DPath("/town_menu/bg/sis1927_" ext ".bin"); \
            break;                                                                \
        case 4:                                                                   \
            path = data_020ddb30->Get2DPath("/town_menu/bg/sis1929_" ext ".bin"); \
            break;                                                                \
    }

    void cTownMenu::LoadGraphics() {
        MI_CpuClear8((void *) HW_BG_PLTT, HW_BG_PLTT_SIZE);
        MenuManager::GetInstance()->GetMainBg()->AllocateTiles(&mTextChars, 2, 32 * 24);
        {
            MenuCharacters chars;
            chars.Load(data_020ddb30->Get2DPath("/town_menu/cell/sis1910_town_obj.NCGR"));
            LoadObjChars(MenuManager::GetInstance()->GetMainObj(), &mObjChars, &chars);
        }
        {
            MenuPalette palette;
            palette.Load(data_020ddb30->Get2DPath("/town_menu/cell/sis1910_town_obj.NCLR"));
            LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mObjPalette, &palette);
        }
        mCells.Load(data_020ddb30->Get2DPath("/town_menu/cell/sis1910_town_obj.NCER"));
        mAnimations.Load(data_020ddb30->Get2DPath("/town_menu/cell/sis1910_town_obj.NANR"));
        mUp.Init(mCells.mData, mAnimations.mData, NULL);
        mUp.SetSequence(3, true);
        mDown.Init(mCells.mData, mAnimations.mData, NULL);
        mDown.SetSequence(5, true);
        mMore.Init(mCells.mData, mAnimations.mData, NULL);
        mMore.SetSequence(7, true);
        cBuffer buffer(0);
        {
            buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1580_meswin_ncl.bin"));
            cNcl palette(buffer.mData);
            CopyMainBgPalette(mWindowPalette, palette);
        }
        {
            buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1580_meswin_ncg.bin"));
            cNcg chars(buffer.mData);
            CopyMainBgChars(mWindowChars, chars, 8);
        }
        {
            buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1580_meswin_l_nsc.bin"));
            cNsc map(buffer.mData);
            CopyBgScreen(map, mBg3, mWindowChars, mWindowPalette, 3);
        }

        {
            const char *path;
            TOWN_BG_PATH(path, "ncl");
            buffer.Load(path);
            cNcl palette(buffer.mData);
            u32 size = palette.GetSize();
            mTownExtPalette.AllocatePalettes(&mTownPalette, 1);
            DC_FlushRange(palette.GetColors(), size);
            GX_BeginLoadBGExtPltt();
            GX_LoadBGExtPltt(palette.GetColors(), (u32) mTownPalette.GetAddress(), size);
            GX_EndLoadBGExtPltt();
        }
        {
            const char *path;
            TOWN_BG_PATH(path, "ncg");
            buffer.Load(path);
            cNcg chars(buffer.mData);
            CopyMainBgChars(mTownChars, chars, 1);
        }
        {
            const char *path;
            TOWN_BG_PATH(path, "nsc");
            buffer.Load(path);
            u16 tile   = mTownChars.GetTileOffset(0);
            u8 palette = mTownPalette.mFirstPalette;
            cNsc map(buffer.mData);
            map.CopyRect(mBg0.GetAddress(), 0, 0, mBg0.mWidth, 0, 0, map.mData->mWidth, map.mData->mHeight, tile, palette);
        }
        s32 kafra;
        switch (mTown) {
            case 0:
                kafra = 1;
                break;
            case 1:
                kafra = 2;
                break;
            case 2:
                kafra = 0;
                break;
            case 3:
                kafra = 3;
                break;
            case 4:
                kafra = 4;
                break;
        }

        char path[64];
        {
            sprintf(path, "/kafra/sis188%d_kaf_0%d_ncl.bin", kafra, kafra + 1);
            sprintf(path, data_020ddb30->Get2DPath(path));
            buffer.Load(path);
            cNcl palette(buffer.mData);
            u32 size = palette.GetSize();
            mKafraExtPalette.AllocatePalettes(&mKafraPalette, 1);
            DC_FlushRange(palette.GetColors(), size);
            GX_BeginLoadBGExtPltt();
            GX_LoadBGExtPltt(palette.GetColors(), (u32) mKafraPalette.GetAddress(), size);
            GX_EndLoadBGExtPltt();
        }
        {
            sprintf(path, "/kafra/sis188%d_kaf_0%d_ncg.bin", kafra, kafra + 1);
            sprintf(path, data_020ddb30->Get2DPath(path));
            buffer.Load(path);
            cNcg chars(buffer.mData);
            CopyMainBgChars(mKafraChars, chars, 4);
        }
        {
            sprintf(path, "/kafra/sis188%d_kaf_0%d_nsc.bin", kafra, kafra + 1);
            sprintf(path, data_020ddb30->Get2DPath(path));
            buffer.Load(path);
            u16 tile   = mKafraChars.GetTileOffset(2);
            u8 palette = mKafraPalette.mFirstPalette;
            cNsc map(buffer.mData);
            map.CopyRect(mBg2.GetAddress(), 0, 0, mBg2.mWidth, 0, 0, map.mData->mWidth, map.mData->mHeight, tile, palette);
        }
        this->LoadPalette(&mTextPalette, data_020ddb30->GetLocalizedPath("font.NCLR", 0));
        InitTextMap(mBg1, mTextChars, mTextPalette, 1);
        if (!mMessageBuffer.mData) {
            mMessageBuffer.LoadFile(data_020ddb30->GetLocalizedPath("msg_town_menu.msg", 0));
            mMessage.SetData(mMessageBuffer.mData);
            mMessage.SetMessage(0);
            mMessage.mLineSpacing = 4;
        }
    }
#undef TOWN_BG_PATH

    s32 cTownMenu::Update(fx32 step) {
        u8 i;
        switch (mState) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 9:
                break;
            case 6:
                if (mPlayMusic) {
                    mPlayMusic = false;
                    s32 bgm    = -1;
                    switch (mTown) {
                        case 0:
                            bgm = 2;
                            break;
                        case 1:
                            bgm = 2;
                            break;
                        case 2:
                            bgm = 2;
                            break;
                        case 3:
                            bgm = 3;
                            break;
                        case 4:
                            bgm = 3;
                            break;
                    }
                    if (bgm != -1) {
                        if (bgm != data_020ddbd8->GetBgmId(0)) {
                            data_020ddbd8->PlayBgm(bgm, false);
                        }
                    } else {
                        data_020ddbd8->StopBgm(15);
                    }
                }
                break;
            case 7:
                mState = 8;
                break;
            case 8:
                return 60;
            case 5: {
                mUp.Tick(FX32_ONE);
                mDown.Tick(FX32_ONE);
                mMore.Tick(FX32_ONE);
                switch (mScroll) {
                    case 0:
                        break;
                    case 1:
                        if (!mIntro) {
                            for (i = 0; i < 4 && i < mCount; i++) {
                                mPositions[i].x =
                                    mPositions[i].x + 12 < sButtons[i].left ? mPositions[i].x + 12 : sButtons[i].left;
                            }
                            if (mPositions[i - 1].x == sButtons[i - 1].left) {
                                mScroll = 0;
                            }
                        }
                        break;
                    case 2:
                        for (i = 0; i < 3; i++) {
                            mPositions[i].y = mPositions[i].y - 2 > sButtons[i].top ? mPositions[i].y - 2 : sButtons[i].top;
                        }
                        mPositions[3].x += 16;
                        if (mPositions[3].x >= 8) {
                            mScroll         = 0;
                            mPositions[3].x = 8;
                        }
                        break;
                    case 3:
                        for (i = 0; i < 3; i++) {
                            mPositions[i].y =
                                mPositions[i].y + 2 < sButtons[i + 1].top ? mPositions[i].y + 2 : sButtons[i + 1].top;
                        }
                        mPositions[3].x += 16;
                        if (mPositions[3].x >= 8) {
                            mScroll = 0;
                            mFirst  = mPrev;
                            for (i = 0; i < 4; i++) {
                                mPositions[i].x = sButtons[i].left;
                                mPositions[i].y = sButtons[i].top;
                            }
                        }
                        break;
                }
                if (mLeaving) {
                    ReturnToFieldMenu();
                }
                break;
            }
            case 10:
                if (mSwitchSubMenu) {
                    s32 next          = MenuManager::GetInstance()->GetSubMenu()->mNextMenuId;
                    MenuManager *menu = MenuManager::GetInstance();
                    menu->LoadMenu(true, next);
                    MenuManager::GetInstance()->GetSubMenu()->mState = 0;
                    MenuManager::GetInstance()->GetSubMenu()->Init();
                    MenuManager::GetInstance()->GetSubMenu()->mState = 5;
                    FadeManager::GetInstance()->FadeIn(false, true, 2);
                    mState                                  = 5;
                    MenuManager::GetInstance()->mTransition = 5;
                    mSwitchSubMenu                          = false;
                }
                break;
        }
        return 39;
    }

    u8 cTownMenu::HandleTouch(MenuTouch *touch, u8 result) {
        if (FadeManager::GetInstance()->mFading || mLeaving) {
            return 0;
        }
        if (mNextPage && (touch->flags & MenuTouch::Released)) {
            this->NextPage();
        }
        if (mCount > 4) {
            if (this->CheckButton(touch, UP_BUTTON, &result) && mScroll == 0) {
                this->Scroll(false);
                data_020ddbd8->PlaySound(3);
                return result;
            }
            if (this->CheckButton(touch, DOWN_BUTTON, &result) && mScroll == 0) {
                this->Scroll(true);
                data_020ddbd8->PlaySound(3);
                return result;
            }
            s32 up   = MenuManager::GetInstance()->GetButtonState(UP_BUTTON);
            s32 down = MenuManager::GetInstance()->GetButtonState(DOWN_BUTTON);
            if ((touch->flags & MenuTouch::Down) && !(touch->flags & MenuTouch::Held)) {
                if (up || down) {
                    mRepeat = 30;
                }
            }
            if (up || down) {
                if (mRepeat) {
                    mRepeat--;
                } else {
                    this->Scroll(!up);
                    mRepeat = 11;
                    data_020ddbd8->PlaySound(3);
                }
            } else {
                mRepeat = 0;
            }
        }
        if (mScroll) {
            return 0;
        }
        for (u8 i = 0; i < 4 && i < mCount && !mScroll; i++) {
            if (this->CheckButton(touch, ENTRY_BUTTON + i, &result)) {
                u8 index = (mFirst + i) % mCount;
                if (mEntries[index].action != NONE) {
                    if (mSelected == index) {
                        this->SelectEntry();
                        data_020ddbd8->PlaySound(0);
                    } else {
                        this->ChangeSubMenu(0);
                        data_020ddbd8->PlaySound(3);
                        mSelected = index;
                        this->StartMessage(mEntries[mSelected].message + 1);
                    }
                    return result;
                }
            }
        }
        return result;
    }

    s32 cTownMenu::Draw() {
        switch (mState) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 7:
            case 9:
            case 10:
                break;
            case 8:
                return 1;
            case 4:
            case 5:
            case 6:
                this->ClearText();
                this->DrawText();
                this->DrawButtons();
                break;
        }
        return 0;
    }

    void cTownMenu::DrawText() {
        mMessage.SetMessage(mMessageId, mMessagePage);
        s32 result = this->DrawDescription(mText, 32, 1, &mMessage, 10, 141, 0, mLength, 0);
        if (result == 0) {
            if (!mDelay) {
                mDelay = 3;
                mLength++;
                if (!data_020ddb30->mTextSpeed) {
                    mLength++;
                } else if (data_020ddb30->mTextSpeed == 1) {
                    if (mLength < mMessage.mLength) {
                        mLength += 3;
                        if (mLength > mMessage.mLength) {
                            mLength = mMessage.mLength;
                        }
                    } else {
                        mLength++;
                    }
                } else {
                    if (mLength != mMessage.mLength) {
                        mLength = mMessage.mLength;
                    } else {
                        mLength++;
                    }
                }
            } else {
                mDelay--;
            }
        } else if (result == 1) {
            mShowingMessage = false;
            mIntro          = false;
        } else if (result == 2) {
            mNextPage = true;
        }
        if (mIntro) {
            return;
        }
        for (u8 i = 0; i < 4 && i < mCount; i++) {
            u8 index = (mFirst + i) % mCount;
            if (!mEntries[index].action) {
                return;
            }
            if (sButtons[i].left != mPositions[i].x) {
                return;
            }
            mMessage.SetMessage(mEntries[index].message);
            this->DrawMessage(mText, 32, 0, &mMessage, false, mPositions[i].x + 6, mPositions[i].y + 4, 0, 0);
        }
    }

    static inline MenuManager *GetMenu() {
        return MenuManager::GetInstance();
    }

    void cTownMenu::DrawButtons() {
        u8 i;
        if (mNextPage) {
            DrawMainAnimation(mMore, 240, 172, mObjChars, mObjPalette, 1);
        }
        if (mIntro) {
            return;
        }
        DrawMainCell(&mCells, &mAnimations, 128, 96, mObjChars, mObjPalette, 0x402, 8, 0);
        for (i = 0; i < 4 && i < mCount; i++) {
            u8 index = (mFirst + i) % mCount;
            if (mEntries[index].action != NONE) {
                bool selected = false;
                if (mSelected == index && sButtons[i].left == mPositions[i].x) {
                    selected = true;
                }
                s32 sequence = selected ? 1 : GetMenu()->GetButtonState(ENTRY_BUTTON + i);
                GetMenu()->GetMainOam()->DrawCell(&mCells, &mAnimations, mPositions[i].x, mPositions[i].y,
                                                  this->GetTileOffset(), this->GetPalette(), 1, sequence, 0);
            }
        }
        if (mNextPage || mCount <= 4) {
            return;
        }
        if (GetMenu()->GetButtonState(UP_BUTTON)) {
            DrawMainCell(&mCells, &mAnimations, 40, 9, mObjChars, mObjPalette, 1, 4, 0);
        } else {
            DrawMainAnimation(mUp, 40, 9, mObjChars, mObjPalette, 1);
        }
        if (GetMenu()->GetButtonState(DOWN_BUTTON)) {
            DrawMainCell(&mCells, &mAnimations, 40, 112, mObjChars, mObjPalette, 1, 6, 0);
        } else {
            DrawMainAnimation(mDown, 40, 112, mObjChars, mObjPalette, 1);
        }
    }

    void cTownMenu::VBlank(s32 arg) {
        if (mState == 5 || mState == 6) {
            MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
            MenuManager::GetInstance()->GetMainOam()->Clear();
            MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
        }
    }

    void cTownMenu::Release() {
        if (mLeaving) {
            this->FreeField();
        }
        this->FreeGraphics();
    }

    void cTownMenu::FreeGraphics() {
        if (!mObjChars.IsAllocated()) {
            return;
        }
        this->ClearText();
        MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
        mMessageBuffer.Free();
        MenuManager::GetInstance()->GetMainOam()->Clear();
        MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
        mCells.Free();
        mAnimations.Free();
        MenuManager::GetInstance()->GetMainObj()->FreeChars(&mObjChars);
        MenuManager::GetInstance()->GetMainObjPalette()->FreePalette(&mObjPalette);
        mTownExtPalette.Clear();
        mKafraExtPalette.Clear();
        MenuManager::GetInstance()->GetMainBg()->FreeChars(&mTownChars);
        MenuManager::GetInstance()->GetMainBg()->FreeChars(&mKafraChars);
        MenuManager::GetInstance()->GetMainBg()->FreeChars(&mTextChars);
        MenuManager::GetInstance()->GetMainBg()->FreeChars(&mWindowChars);
        MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mTownPalette);
        MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mKafraPalette);
        MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mTextPalette);
        MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mWindowPalette);
        MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg0);
        MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg1);
        MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg2);
        MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg3);
        GX_SetVisiblePlane(GX_PLANEMASK_NONE);
        if (mNextMenuId != 10) {
            DisableVramBanks();
            GX_SetBankForTex(GX_VRAM_TEX_01_AB);
            GX_SetBankForTexPltt(GX_VRAM_TEXPLTT_0_F);
            GX_SetBankForBG(GX_VRAM_BG_128_D);
            GX_SetBankForOBJ(GX_VRAM_OBJ_16_G);
            GX_SetBankForSubBG(GX_VRAM_SUB_BG_128_C);
            GX_SetBankForSubOBJ(GX_VRAM_SUB_OBJ_16_I);
            GX_SetBankForSubBGExtPltt(GX_VRAM_SUB_BGEXTPLTT_0123_H);
            MenuManager::GetInstance()->InitVram(GX_VRAM_BG_128_D, GX_VRAM_OBJ_16_G, GX_VRAM_SUB_BG_128_C,
                                                 GX_VRAM_SUB_OBJ_16_I);
        }
        G2_SetBG1Offset(0, 0);
        G2_SetBG2Offset(0, 0);
        G2_SetBG3Offset(0, 0);
    }

    void cTownMenu::ClearText() {
        MI_CpuClearFast(mText, sizeof(mText));
    }

    bool cTownMenu::HitButton(MenuTouch *touch, u8 index) {
        return HitMenuButton(sButtons, touch, index);
    }

    bool cTownMenu::CheckButton(MenuTouch *touch, u8 index, u8 *result) {
        return CheckMenuButton(*this, touch, index, result);
    }

    bool cTownMenu::CancelButton(MenuTouch *touch, u8 index) {
        return CancelMenuButton(*this, sButtons, touch, index);
    }

    void cTownMenu::LoadPalette(cNtrPltRamBlk *block, const char *path) {
        LoadMainPalette(block, path);
    }

    void cTownMenu::ResetButtons() {
        if (!MenuManager::GetInstance()->mUnk_1013) {
            return;
        }
        MenuManager::GetInstance()->mPressedButton = 0xFF;
        EnableMenuButton(0);
        EnableMenuButton(1);
        EnableMenuButton(2);
        EnableMenuButton(3);
        EnableMenuButton(UP_BUTTON);
        EnableMenuButton(DOWN_BUTTON);
    }

    void cTownMenu::StartMessage(u8 id) {
        mMessageId      = id;
        mLength         = 0;
        mShowingMessage = true;
        mMessagePage    = 0;
        mDelay          = 0;
    }

    void cTownMenu::NextPage() {
        mLength   = 0;
        mNextPage = false;
        ++mMessagePage;
        mDelay = 0;
    }

    s32 cTownMenu::DrawDescription(void *tiles, u16 stride, s32 color, cMessage *message, u16 x, u16 y, s32 font, u8 length,
                                   u8 spacing) {
        s32 i;
        Font *face = &CFontManager::GetInstance()->mFonts[font];
        u16 left   = x;
        message->SetPosition(0);
        i = 0;
        while (true) {
            u16 c = message->GetChar(true);
            if (c == 0 || c == '\n') {
                x = left;
                y += 17;
                break;
            }
            u8 width = face->DrawChar(tiles, stride, c, x, y, 0);
            if (!spacing) {
                x += width;
            } else {
                x += spacing;
            }
            i = (u8) (i + 1);
        }
        s32 end = length + i;
        for (; i < end; i++) {
            u16 c = message->GetChar(true);
            if (c == 0) {
                return 1;
            }
            if (c == 0xFFFC) {
                return 2;
            }
            if (c == '\n' || x >= 256) {
                x = left;
                y += 12 + message->mLineSpacing;
                if (c == '\n') {
                    continue;
                }
            }
            if (c >= 0xFFEF && c <= 0xFFF5) {
                color = sTextColors[0xFFF5 - c];
                continue;
            }
            u8 width = face->DrawChar(tiles, stride, c, x, y, color);
            if (!spacing) {
                x += width;
            } else {
                x += spacing;
            }
        }
        return 0;
    }

    void cTownMenu::SelectEntry() {
        switch (mEntries[mSelected].action) {
            case NONE:
                break;
            case BACK:
                this->LoadEntries(0);
                this->StartScroll(1);
                break;
            case OPEN_SHOPS:
                this->LoadEntries(1);
                this->StartScroll(1);
                break;
            case OPEN_LOCATIONS:
                this->LoadEntries(2);
                this->StartScroll(1);
                break;
            case OPEN_EXITS:
                this->LoadEntries(3);
                this->StartScroll(1);
                break;
            case LEAVE:
            case TRAVEL:
            case ENTER_SHOP:
            case ENTER_LOCATION:
                this->MoveParty();
                break;
            case SAVE:
                this->OpenSaveMenu();
                break;
        }
    }

    void cTownMenu::MoveParty() {
        data_020ddb30->mMapType = mEntries[mSelected].mapType;
        data_020ddb30->mMapNo   = mEntries[mSelected].mapNo;
        data_020ddb30->mPosNo   = 0;
        cVecFx32 pos;
        for (u8 i = 0; i < 3; i++) {
            if (i == 0) {
                pos.x = mEntries[mSelected].x;
                pos.y = mEntries[mSelected].y;
                pos.z = mEntries[mSelected].z;
            } else if (i == 1) {
                pos.x = mEntries[mSelected].x + 0x214;
                pos.y = mEntries[mSelected].y;
                pos.z = mEntries[mSelected].z - 0x28F;
            } else {
                pos.x = mEntries[mSelected].x - 0x214;
                pos.y = mEntries[mSelected].y;
                pos.z = mEntries[mSelected].z - 0x28F;
            }
            cCharacter *character = data_020ddb08->GetCharacter(i);
            if (character) {
                character->SetPosition(pos);
            }
        }
        data_020ddb30->SavePartyPositions();
        mLeaving = true;
        if (mEntries[mSelected].action == TRAVEL) {
            if (mTown == 2) {
                data_020ddb30->mFlags->Set(GameData::FLAG_AIRSHIP_TO_JUNO);
            } else if (mTown == 3) {
                data_020ddb30->mFlags->Clear(GameData::FLAG_AIRSHIP_TO_JUNO);
            }
            data_020ddbd8->StopBgm(120);
        }
        if (mEntries[mSelected].action == LEAVE || mEntries[mSelected].action == TRAVEL) {
            MenuManager::GetInstance()->mShopTown = -1;
        }
        if (mEntries[mSelected].action == ENTER_SHOP) {
            data_020ddb30->mFlags->Set(GameData::FLAG_RETURN_TO_TOWN_MENU);
        }
    }

    void cTownMenu::OpenSaveMenu() {
        MenuManager::GetInstance()->mTransition = 8;
        MenuManager::GetInstance()->SetMode(27);
        MenuManager::GetInstance()->GetSubMenu()->mNextMenuId  = 1;
        MenuManager::GetInstance()->GetSubMenu()->mState       = 7;
        MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 28;
        MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
        MenuManager::GetInstance()->mReturnMenuId              = 39;
    }

    void cTownMenu::ChangeSubMenu(s32 id) {
        if (id == MenuManager::GetInstance()->GetSubMenu()->mMenuId) {
            return;
        }
        MenuManager::GetInstance()->GetSubMenu()->mState      = 8;
        MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = id;
        MenuManager::GetInstance()->GetMainMenu()->mState     = 10;
        MenuManager::GetInstance()->mTransition               = 10;
        MenuManager::GetInstance()->mUnk_EBA                  = true;
        FadeManager::GetInstance()->FadeOut(false, true, 0, 2);
        mSwitchSubMenu = true;
    }

    void cTownMenu::Scroll(bool down) {
        if (down) {
            mFirst = (mFirst + 1) % mCount;
            this->StartScroll(2);
        } else {
            mPrev = (mFirst + mCount - 1) % mCount;
            this->StartScroll(3);
        }
    }

    void cTownMenu::RunScript() {
        LuaScript script;
        script.Open();
        lua_settop(script.mState, 0);
        CommonScript::GetInstance()->Register(&script);
        script.RunFile("/script/town_menu/dat_town_menu.lbn");
        script.Close();
    }

    void cTownMenu::LoadEntries(u8 list) {
        mCount     = 20;
        u8 index   = list + mTown * 4;
        u8 skipped = 0;
        u8 i;
        for (i = 0; i < 20 && sLists[index][i].action != END; i++) {
            mEntries[i].action = NONE;
            if (sLists[index][i].action != NONE && sLists[index][i].firstProgress <= data_020ddb30->mProgress &&
                (sLists[index][i].lastProgress >= data_020ddb30->mProgress || sLists[index][i].lastProgress == 0) &&
                (sLists[index][i].flag == 0 || sLists[index][i].value == data_020ddb30->mFlags->Test(sLists[index][i].flag))) {
                mEntries[i - skipped] = sLists[index][i];
            } else {
                skipped++;
            }
        }
        mCount    = i - skipped;
        mSelected = -1;
        mFirst    = 0;
    }

    void cTownMenu::StartScroll(u8 type) {
        switch (type) {
            case 1:
                for (u8 i = 0; i < 4 && i < mCount; i++) {
                    mPositions[i].x = -128 - i * 32;
                    mPositions[i].y = sButtons[i].top;
                }
                mScroll = 1;
                break;
            case 2:
                for (u8 i = 0; i < 3; i++) {
                    mPositions[i].y = sButtons[i + 1].top;
                }
                mPositions[3].x = -160;
                mPositions[3].y = 90;
                mScroll         = 2;
                break;
            case 3:
                mPositions[3].x = -160;
                mPositions[3].y = 27;
                mScroll         = 3;
                break;
        }
    }

    void cTownMenu::FreeField() {
        if (MenuManager::GetInstance()->mActiveSkill != -1) {
            MenuManager::GetInstance()->CancelShortcutSkill(1);
        }
        SkillManager::GetInstance()->StopAll();
        EffectManager::GetInstance()->RemoveAllEffects();
        data_020ddb08->StorePartyMember(0);
        data_020ddb08->StorePartyMember(1);
        data_020ddb08->StorePartyMember(2);
        data_020ddb08->DeleteAllCharacters();
        AttackManager::GetInstance()->Clear();
        FieldCursor::GetInstance()->Reset();
        CMapScript::GetInstance()->DestroyInstance();
        Renderer::GetInstance()->DestroyInstance();
        cTexPixVrmMngr::GetInstance()->DestroyInstance();
        cTexPltVrmMngr::GetInstance()->DestroyInstance();
        data_020ddb30->mFieldLoaded = 0;
        mLeaving                    = false;
    }
} // namespace TownMenu
