#include "Graphics/FadeManager.hpp"
#include "Graphics/cG2DCellAnim.hpp"
#include "Guild/cGuildManager.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Menu/MenuInput.hpp"
#include "Menu/MenuSizes.hpp"
#include "Quest/cQuestInfo.hpp"
#include "Script/CAdvManager.hpp"
#include "Script/CAdvScript.hpp"
#include "Script/CFlag.hpp"
#include "Sound/SoundManager.hpp"
#include "System/cFile.hpp"

#include <stdio.h>
#include <string.h>

static const MenuRect sButtons[] = {
    {224, 176, 255, 192}, {28, 24, 87, 43},   {88, 24, 147, 43},   {16, 152, 63, 169},  {228, 24, 255, 40},
    {0, 24, 27, 40},      {190, 0, 207, 15},  {232, 0, 249, 15},   {24, 48, 231, 63},   {24, 64, 231, 79},
    {24, 80, 231, 95},    {24, 96, 231, 111}, {24, 112, 231, 127}, {24, 128, 231, 143},
};

static const PaletteTiming sPaletteTiming = {{11, 9, 9, 9, 35, 9, 9, 9}};

struct QuestOrder {
    /* 00 */ u8 ids[99];
    /* 63 */
};

static const QuestOrder sQuestOrder = {
    {1,  2,  3,  4,  6,  7,  9,  10, 11, 12, 13, 14, 15, 16,  17,  18,  19,  21,  22,  23,  24,  25,  26,  27, 28,
     29, 30, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 46,  47,  48,  49,  50,  51,  52,  54,  56,  57,  58, 61,
     62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75,  76,  77,  78,  79,  80,  81,  82,  83,  84,  85, 86,
     87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110}};
static bool sViewedPages[17];

class cMainQuest : public cFieldMenuMode {
public:
    /* 0020 */ cMainQuest *mSelf;
    /* 0024 */ bool mBackgroundLoaded;
    /* 0025 */ bool mMainComplete;
    /* 0026 */ bool mSideComplete;
    /* 0028 */ s32 mButtonTimer;
    /* 002C */ s32 mUnk_2C;
    /* 0030 */ s32 mUnk_30;
    /* 0034 */ u8 mUnk_34;
    /* 0035 */ u8 mListPage;
    /* 0036 */ u8 mPageCount;
    /* 0037 */ u8 mRow;
    /* 0038 */ u8 mCount;
    /* 0039 */ u8 mMainPage;
    /* 003A */ u8 mMainRow;
    /* 003B */ u8 mSidePage;
    /* 003C */ u8 mSideRow;
    /* 003D */ u8 mPaletteFrame;
    /* 003E */ u16 mFrameTimer;
    /* 0040 */ cMessage mQuestName;
    /* 0068 */ cBuffer mMessageBuffer;
    /* 0074 */ u8 mUnk_74[4];
    /* 0078 */ cNtrPltRamBlk mTextPalette;
    /* 0098 */ cNtrBgChrVrmBlk mTextChars;
    /* 00BC */ u8 mText[32 * 24 * 32];
    /* 60BC */ cNtrObjChrVrmBlk mObjChars;
    /* 60E0 */ cNtrPltRamBlk mObjPalette;
    /* 6100 */ MenuCells mCells;
    /* 6118 */ MenuAnimations mAnimations;
    /* 6130 */ cG2DCellAnim mNext;
    /* 619C */ cG2DCellAnim mPrevious;
    /* 6208 */ cNtrBgScrVrmBlk mBg1;
    /* 6234 */ cNtrBgScrVrmBlk mBg2;
    /* 6260 */ cNtrBgScrVrmBlk mBg3;
    /* 628C */ cNtrBgChrVrmBlk mBgChars;
    /* 62B0 */ cNtrBgChrVrmBlk mBg2Chars;
    /* 62D4 */ cNtrPltRamBlk mBgPalette;
    /* 62F4 */ MenuPalette mPalette;
    /* 630C */ u16 *mPaletteAddress;
    /* 6310 */ u8 mCurrentPalette;
    /* 6314 */

    cMainQuest();
    virtual ~cMainQuest();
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
    void ClearText();
    void SetPaletteFrame(u8 frame);
    void ConfirmQuest();
    void LoadPage();
    void SelectFirstRow();
    void MarkPagesViewed();
    void CheckMainCompletion();
    void CheckSideCompletion();
    void UpdateSelection();
    void FindMainQuest();
    void FindSideQuest();

    // The second test of -1 is present at all three call sites.
    bool HasPrerequisite(const cQuestInfo::Quest *quest) const {
        bool ready = false;
        if (quest->mBeforeClear == -1) {
            ready = true;
        } else if (quest->mBeforeClear != -1 && gGameData->mFlags->Test(quest->mBeforeClear)) {
            ready = true;
        }
        return ready;
    }

    void DrawSideQuest(cQuestInfo::Quest *quest, s32 current, s32 y) {
        s32 color = 0;
        if (quest->mId == current) {
            color = 3;
        } else {
            cQuestInfo *info = cQuestInfo::GetInstance();
            if (info->GetState(quest->mId, true)) {
                color = 12;
            }
        }
        mQuestName.SetMessage(quest->mId + 84);
        this->DrawMessage(mText, 32, color, &mQuestName, false, 29, y, 0, 0);
        if (color == 12) {
            MenuManager::GetInstance()->SetMenuMessage(174);
            this->DrawMessage(mText, 32, 12, &MenuManager::GetInstance()->mMenuMessage, false, 200, y, 0, 0);
        }
    }

    void DrawUnknownQuest(s32 y) {
        MenuManager::GetInstance()->SetMenuMessage(59);
        this->DrawMessage(mText, 32, 2, &MenuManager::GetInstance()->mMenuMessage, false, 29, y, 0, 0);
    }

    void DrawCell(MenuManager *menu, s16 x, s16 y, int priority, u16 sequence) {
        menu->GetMainOam()->DrawCell(&mCells, &mAnimations, x, y, mObjChars.mTileOffset, mObjPalette.mFirstPalette, priority,
                                     sequence, 0);
    }
};
CHECK_MENU_SIZE(cMainQuest);

cMainQuest::cMainQuest() :
    mQuestName(24 * gGameData->GetTextCapacityMultiplier()),
    mMessageBuffer(0) {
    mSelf                                       = this;
    mMenuId                                     = 22;
    mNextMenuId                                 = 22;
    mState                                      = 0;
    mButtonTimer                                = 0;
    mFrameTimer                                 = 0;
    mPaletteFrame                               = 0;
    mUnk_34                                     = 0xFF;
    mBackgroundLoaded                           = false;
    mMainComplete                               = false;
    mSideComplete                               = false;
    mUnk_2C                                     = -1;
    mUnk_30                                     = -1;
    mCount                                      = 0;
    mPageCount                                  = 0;
    mMainPage                                   = 0;
    mMainRow                                    = 0;
    mSidePage                                   = 0;
    mSideRow                                    = 0;
    MenuManager::GetInstance()->mShowCharacters = false;
}

cMainQuest::~cMainQuest() {
    this->Release();
}

void cMainQuest::InitGraphics() {
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_2D);
    GX_SetVisibleWnd(GX_WNDMASK_NONE);
    GX_SetVisiblePlane(GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
    GX_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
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

void cMainQuest::AllocateScreens() {
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 0, 0);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 0, 5, 1);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 4, 2);
    MI_CpuClearFast(mText, sizeof(mText));
    mRedraw = true;
}

void cMainQuest::LoadGraphics() {
    MI_CpuClear8((void *) HW_BG_PLTT, HW_BG_PLTT_SIZE);
    MenuManager::GetInstance()->GetMainBg()->AllocateTiles(&mTextChars, 2, 32 * 24);
    cFile::ChangeDir(gGameData->Get2DPath("/down_menu/cell"));
    {
        MenuCharacters file;
        file.Load("sis1505_icon.NCGR");
        LoadObjChars(MenuManager::GetInstance()->GetMainObj(), &mObjChars, &file);
    }
    {
        MenuPalette file;
        file.Load("sis1505_icon.NCLR");
        LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mObjPalette, &file);
        mPalette.Load("sis1505_anim.NCLR");
        mPaletteAddress = (u16 *) HW_OBJ_PLTT;
        mPaletteAddress += (mObjPalette.mFirstPalette + 1) * 16;
        mCurrentPalette = 8;
    }
    mCells.Load("sis1505_icon.NCER");
    mAnimations.Load("sis1505_icon.NANR");
    mNext.Init(mCells.mData, mAnimations.mData, NULL);
    mNext.SetSequence(19, true);
    mPrevious.Init(mCells.mData, mAnimations.mData, NULL);
    mPrevious.SetSequence(20, true);
    cFile::ChangeDir(gGameData->Get2DPath("/down_menu/bg"));
    cBuffer buffer(0);
    char path[64];
    {
        buffer.Load("sis1506_menu_bg_ncl.bin");
        cNcl file(buffer.mData);
        CopyMainBgPalette(mBgPalette, file);
    }
    {
        buffer.Load("sis1506_menu_bg_ncg.bin");
        cNcg file(buffer.mData);
        CopyMainBgChars(mBgChars, file, 8);
    }
    {
        buffer.Load("sis1506_menu_bg2_ncg.bin");
        cNcg file(buffer.mData);
        CopyMainBgChars(mBg2Chars, file, 4);
    }
    {
        buffer.Load("sis1506_menu_bg2_nsc.bin");
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg2, mBg2Chars, mBgPalette, 2, false);
    }
    {
        if (MenuManager::GetInstance()->GetMode() == 9) {
            sprintf(path, "sis180a_quju_bg1_nsc.bin");
        } else {
            sprintf(path, "sis1525_qujo_bg1_nsc.bin");
        }
        buffer.Load(path);
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg3, mBgChars, mBgPalette, 3, false);
    }
    mBackgroundLoaded = true;
    this->LoadPalette(&mTextPalette, gGameData->GetLocalizedPath("font.NCLR", 0));
    if (!mMessageBuffer.mData) {
        mMessageBuffer.LoadFile(gGameData->GetLocalizedPath("msg_quest_name.msg", 0));
        mQuestName.SetData(mMessageBuffer.mData);
        mQuestName.SetMessage(0);
        mQuestName.mLineSpacing = 4;
    }
    InitTextMap(mBg1, mTextChars, mTextPalette, 1);
}

void cMainQuest::Init() {
    bool main, side;
    MenuManager *menu = MenuManager::GetInstance();
    if (mState != 0) {
        return;
    }
    this->InitGraphics();
    this->AllocateScreens();
    this->LoadGraphics();
    main = false;
    side = false;
    if (MenuManager::GetInstance()->GetMode() == 9) {
        switch (menu->mQuestView) {
            case 1:
                side                      = true;
                menu->mCanSelectCharacter = true;
                mCount                    = 99;
                break;
            case 2:
                menu->mCanSelectCharacter = false;
                mCount                    = 6;
                break;
            case 3:
                menu->mCanSelectCharacter = false;
                mCount                    = 6;
                break;
            case 4:
                menu->mCanSelectCharacter = false;
                mCount                    = 6;
                break;
            case 5:
                menu->mCanSelectCharacter = false;
                mCount                    = 6;
                break;
            case 6:
                menu->mCanSelectCharacter = false;
                mCount                    = 6;
                break;
            case 7:
                menu->mCanSelectCharacter = false;
                mCount                    = 69;
                break;
        }
        mPageCount = (mCount - 1) / 6 + 1;
        this->CheckSideCompletion();
    } else {
        main             = true;
        menu->mQuestView = 1;
        mCount           = 99;
        side             = true;
        this->CheckSideCompletion();
        menu->mQuestView          = 0;
        mCount                    = 85;
        mPageCount                = (mCount - 1) / 6 + 1;
        menu->mCanSelectCharacter = false;
        this->CheckMainCompletion();
    }
    if (main) {
        this->FindMainQuest();
    }
    if (side) {
        this->FindSideQuest();
    }
    switch (menu->mQuestView) {
        case 0:
            mListPage = mMainPage;
            mRow      = mMainRow;
            break;
        case 1:
            mListPage = mSidePage;
            mRow      = mSideRow;
            break;
        default:
            mListPage = 0;
            mRow      = 0;
            break;
    }
    menu->mItemId = mListPage * 6 + mRow;
    this->LoadPage();
    mState = 6;
}

s32 cMainQuest::Update(fx32 step) {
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
            this->MarkPagesViewed();
            return 60;
        case 5:
            mNext.Tick(FX32_ONE);
            mPrevious.Tick(FX32_ONE);
            if (MenuManager::GetInstance()->mNoticeTime > 0 && MenuManager::GetInstance()->TickMessage()) {
                MenuManager::GetInstance()->mNotice = 0;
            }
            if (mButtonTimer > 0 && --mButtonTimer == 0) {
                this->ResetButtons();
            }
            break;
        case 10: {
            s32 next          = MenuManager::GetInstance()->GetSubMenu()->mNextMenuId;
            MenuManager *menu = MenuManager::GetInstance();
            menu->LoadMenu(true, next);
            MenuManager::GetInstance()->GetSubMenu()->mState = 0;
            MenuManager::GetInstance()->GetSubMenu()->Init();
            MenuManager::GetInstance()->GetSubMenu()->mState = 5;
            FadeManager::GetInstance()->FadeIn(false, true, 2);
            this->ResetButtons();
            mState                                  = 5;
            MenuManager::GetInstance()->mTransition = 5;
            break;
        }
    }
    return 22;
}

s32 cMainQuest::Draw() {
    switch (mState) {
        case 8:
            return 1;
        case 4:
        case 5:
        case 6:
        case 10:
            this->ClearText();
            this->DrawText();
            this->DrawButtons();
            break;
    }
    return 0;
}

void cMainQuest::LoadPalette(cNtrPltRamBlk *block, const char *path) {
    LoadMainPalette(block, path);
}

void cMainQuest::DrawText() {
    // The original also fetches the menu manager before taking the game data pointer.
    MenuManager::GetInstance();
    GameData *data = gGameData;
    s32 title, notice;
    s32 current;
    s32 color = 0;
    if (MenuManager::GetInstance()->GetMode() == 9) {
        title  = 102;
        notice = 277;
        if (MenuManager::GetInstance()->mQuestView == 1) {
            MenuManager::GetInstance()->SetMenuMessage(192);
        } else {
            MenuManager::GetInstance()->SetMenuMessage(193);
        }
        this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 44, 30, 0, 0);
        s32 spacing = 24;
        if (gGameData->mLanguage == 1) {
            spacing = 0;
        }
        MenuManager::GetInstance()->SetMenuMessage(191);
        s32 y = MenuManager::GetInstance()->GetButtonState(3) ? 156 : 155;
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 22, y, 0, spacing);
    } else {
        title  = 90;
        notice = 275;
        MenuManager::GetInstance()->SetMenuMessage(187);
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 36, 28, 0, 0);
        MenuManager::GetInstance()->SetMenuMessage(189);
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 96, 28, 0, 0);
    }
    MenuManager::GetInstance()->SetMenuMessage(title);
    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);
    if (MenuManager::GetInstance()->mNotice == 20) {
        notice = 57;
        color  = 12;
    }
    DrawMainCell(&mCells, &mAnimations, 196, 25, mObjChars, mObjPalette, 2, 136, 0);
    MenuManager::GetInstance()->SetMenuMessage(notice);
    this->DrawMessage(mText, 32, color, &MenuManager::GetInstance()->mMenuMessage, false, 10, 178, 0, 0);
    s32 list = MenuManager::GetInstance()->mQuestView;
    char text[64];
    sprintf(text, "%2d/%d", mListPage + 1, mPageCount);
    this->DrawString(mText, 32, 1, text, 196, 27, 0, 0);
    current = cGuildManager::GetInstance()->mQuestId;
    for (s32 i = 0; i < 6; ++i) {
        if (mListPage * 6 + i >= mCount) {
            break;
        }
        cQuestInfo::Quest *quest = cQuestInfo::GetInstance()->GetQuest(i);
        if (list == 0) {
            s32 visible = 0;
            if (quest->mMode == 2 || quest->mMode == 3 || quest->mMode == 8) {
                if (quest->mProgress && quest->mProgress <= data->mProgress) {
                    visible = 1;
                }
            } else if (quest->mMode == 4 || quest->mMode == 5 || quest->mMode == 9) {
                if (quest->mFlags[1] && data->mFlags->Test(quest->mFlags[1])) {
                    visible = 2;
                }
            } else {
                if (quest->mProgress <= data->mProgress && data->mFlags->Test(quest->mFlags[1])) {
                    visible = 3;
                }
            }
            if (visible) {
                s32 color = 3;
                if (quest->mMode == 2 || quest->mMode == 4 || quest->mMode == 6) {
                    if ((u32) quest->mFlags[0] <= (u32) data->mProgress) {
                        color = 0;
                    }
                } else if (quest->mMode == 3 || quest->mMode == 5 || quest->mMode == 7) {
                    if (quest->mFlags[2] && data->mFlags->Test(quest->mFlags[2])) {
                        color = 0;
                    }
                } else {
                    if ((u32) quest->mFlags[0] <= (u32) data->mProgress && data->mFlags->Test(quest->mFlags[2])) {
                        color = 0;
                    }
                }
                mQuestName.SetMessage(mListPage * 6 + i);
                this->DrawMessage(mText, 32, color, &mQuestName, false, 29, 51 + i * 16, 0, 0);
            } else {
                this->DrawUnknownQuest(51 + i * 16);
            }
        } else if (list == 1) {
            if (quest->mFlags[0] && data->mFlags->Test(quest->mFlags[0])) {
                if (quest->mFlags[3] && data->mFlags->Test(quest->mFlags[3])) {
                    cQuestInfo::GetInstance()->SetState(quest->mId, 0, true);
                }
                this->DrawSideQuest(quest, current, 51 + i * 16);
            } else {
                this->DrawUnknownQuest(51 + i * 16);
            }
        } else {
            bool ready = this->HasPrerequisite(quest);
            if (quest->mProgress && quest->mProgress <= gGameData->mProgress && ready) {
                this->DrawSideQuest(quest, current, 51 + i * 16);
            } else {
                this->DrawUnknownQuest(51 + i * 16);
            }
        }
    }
}

void cMainQuest::DrawButtons() {
    GameData *data;
    bool complete;
    s32 visible;
    MenuManager *menu = MenuManager::GetInstance();
    data              = gGameData;
    s16 list          = menu->mQuestView;
    if (MenuManager::GetInstance()->GetMode() == 9) {
        u8 sequence = menu->GetButtonState(3) ? 14 : 13;
        u8 palette  = mObjPalette.mFirstPalette;
        u16 tile    = mObjChars.mTileOffset;
        s32 y       = menu->GetButtonState(3) ? 153 : 152;
        menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 16, y, tile, palette, 2, sequence, 0);
    } else {
        u8 sequence = list == 0 ? 111 : 110;
        this->DrawCell(menu, 28, 24, 2, sequence);
        sequence = list == 1 ? 111 : 110;
        this->DrawCell(menu, 88, 24, 2, sequence);
    }
    if ((list == 0 && mMainComplete) || (list == 1 && mSideComplete)) {
        this->DrawCell(menu, 80, 154, 2, 78);
    }
    for (s32 i = 0; i < 6; ++i) {
        if (mListPage * 6 + i >= mCount) {
            break;
        }
        cQuestInfo::Quest *quest = cQuestInfo::GetInstance()->GetQuest(i);
        complete                 = false;
        if (list == 0) {
            visible = 0;
            if (quest->mMode == 2 || quest->mMode == 3 || quest->mMode == 8) {
                if (quest->mProgress && quest->mProgress <= data->mProgress) {
                    visible = 1;
                }
            } else if (quest->mMode == 4 || quest->mMode == 9) {
                if (quest->mFlags[1] && data->mFlags->Test(quest->mFlags[1])) {
                    visible = 2;
                }
            } else {
                if (quest->mProgress <= data->mProgress && data->mFlags->Test(quest->mFlags[1])) {
                    visible = 3;
                }
            }
            if (visible) {
                if (quest->mMode == 2 || quest->mMode == 4 || quest->mMode == 6) {
                    if ((u32) quest->mFlags[0] <= (u32) data->mProgress) {
                        complete = true;
                    }
                } else if (quest->mMode == 3 || quest->mMode == 5 || quest->mMode == 7) {
                    if (quest->mFlags[2] && data->mFlags->Test(quest->mFlags[2])) {
                        complete = true;
                    }
                } else {
                    if ((u32) quest->mFlags[0] <= (u32) data->mProgress && data->mFlags->Test(quest->mFlags[2])) {
                        complete = true;
                    }
                }
                if (!complete) {
                    this->DrawCell(menu, 200, 48 + i * 16, 2, 71);
                }
            }
        } else {
            if (quest->mFlags[3] && data->mFlags->Test(quest->mFlags[3])) {
                complete = true;
            }
            if (list == 1) {
                s32 current = cGuildManager::GetInstance()->mQuestId;
                if (current != -1 && quest->mId == current) {
                    this->DrawCell(menu, 200, 48 + i * 16, 2, 71);
                }
            }
        }
        if (complete) {
            this->DrawCell(menu, 215, 48 + i * 16, 2, 70);
        }
    }
    if (mPageCount > 1) {
        if (menu->GetButtonState(4)) {
            this->DrawCell(menu, 228, 24, 2, 22);
        } else {
            menu->GetMainOam()->DrawAnimation(&mNext, 228, 24, mObjChars.mTileOffset, mObjPalette.mFirstPalette, 2);
        }
        if (menu->GetButtonState(5)) {
            this->DrawCell(menu, 4, 24, 2, 21);
        } else {
            menu->GetMainOam()->DrawAnimation(&mPrevious, 4, 24, mObjChars.mTileOffset, mObjPalette.mFirstPalette, 2);
        }
    }
    DrawMainCell(&mCells, &mAnimations, 196, 25, mObjChars, mObjPalette, 2, 136, 0);
    s32 back = menu->GetButtonState(0);
    menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 224, 176, mObjChars.mTileOffset, mObjPalette.mFirstPalette, 2,
                                 (u8) back, 0);
    u8 cursor            = mRow * 16 + 48;
    PaletteTiming timing = sPaletteTiming;
    if (++mFrameTimer >= timing.frames[mPaletteFrame]) {
        mFrameTimer = 0;
        if (++mPaletteFrame >= 8) {
            mPaletteFrame = 0;
        }
    }
    this->SetPaletteFrame(mPaletteFrame);
    this->DrawCell(menu, 24, cursor, 0x402, 137);
}

void cMainQuest::ClearText() {
    MI_CpuClearFast(mText, sizeof(mText));
}

void cMainQuest::VBlank(s32 arg) {
    if (mState == 5 || mState == 6 || mState == 10) {
        MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
        MenuManager::GetInstance()->GetMainOam()->Clear();
        MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
        if (!mBackgroundLoaded) {
            cBuffer buffer(0);
            buffer.Load(gGameData->Get2DPath("/down_menu/bg/sis1525_qujo_bg1_nsc.bin"));
            {
                cNsc screen(buffer.mData);
                CopyBgScreen(screen, mBg3, mBgChars, mBgPalette, 3, false);
            }
            mBackgroundLoaded = true;
        }
    }
}

void cMainQuest::FreeGraphics() {
    if (!mObjChars.IsAllocated()) {
        return;
    }
    this->ClearText();
    MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
    MenuManager::GetInstance()->GetMainOam()->Clear();
    MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
    mMessageBuffer.Free();
    mCells.Free();
    mAnimations.Free();
    MenuManager::GetInstance()->GetMainObj()->FreeChars(&mObjChars);
    MenuManager::GetInstance()->GetMainObjPalette()->FreePalette(&mObjPalette);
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

void cMainQuest::Release() {
    if (mSelf != NULL) {
        this->FreeGraphics();
        mSelf = NULL;
    }
}

void cMainQuest::ResetButtons() {
    if (MenuManager::GetInstance()->mButtonsEnabled) {
        MenuManager::GetInstance()->mPressedButton = 0xFF;
        MenuManager::GetInstance()->SetButtonState(1, 1, 0);
        MenuManager::GetInstance()->SetButtonState(2, 1, 0);
        MenuManager::GetInstance()->SetButtonState(3, 1, 0);
        MenuManager::GetInstance()->SetButtonState(4, 1, 0);
        MenuManager::GetInstance()->SetButtonState(5, 1, 0);
        MenuManager::GetInstance()->SetButtonState(6, 1, 0);
        MenuManager::GetInstance()->SetButtonState(7, 1, 0);
        MenuManager::GetInstance()->SetButtonState(0, 1, 0);
        MenuManager::GetInstance()->SetButtonState(14, 1, 0);
        mUnk_34 = 0xFF;
    }
}

u8 cMainQuest::HandleTouch(MenuTouch *touch, u8 result) {
    s32 i;
    MenuManager *menu = MenuManager::GetInstance();
    s32 list          = menu->mQuestView;
    if (this->HitButton(touch, 0)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            menu->SetButtonState(0, 1, 1);
            menu->mPressedButton = 0;
            result               = 1;
        }
        if ((touch->flags & 4) && menu->mPressedButton == 0) {
            menu->mNoticeTime = 1;
            menu->SetButtonState(0, 1, 0);
            menu->mTransition = 8;
            if (MenuManager::GetInstance()->GetMode() == 9) {
                if (MenuManager::GetInstance()->mPreviousMainMenuId == 24) {
                    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 24;
                    MenuManager::GetInstance()->GetMainMenu()->Close();
                    if (MenuManager::GetInstance()->GetSubMenu()->mMenuId != 5) {
                        MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 5;
                        MenuManager::GetInstance()->GetSubMenu()->Close();
                    }
                } else {
                    menu->mTransition                                      = 8;
                    MenuManager::GetInstance()->GetSubMenu()->mNextMenuId  = 0;
                    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 10;
                    MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
                    gFieldController->SetMode(FieldController::MODE_FIELD);
                    gGameData->mMode = 7;
                    this->MarkPagesViewed();
                    char path[64];
                    sprintf(path, "/script/quest/bar_07.lbn");
                    CAdvManager::GetInstance()->mScript->Start(path);
                    const char *empty = "";
                    strcpy(cGuildManager::GetInstance()->mQuestScript, empty);
                    s16 town             = cGuildManager::GetInstance()->mQuestTown;
                    cGuildManager *guild = cGuildManager::GetInstance();
                    guild->UpdateOrderAble(town);
                }
            } else {
                MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 11;
                MenuManager::GetInstance()->GetMainMenu()->Close();
                MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 1;
                MenuManager::GetInstance()->GetSubMenu()->Close();
            }
            gSoundManager->PlaySound(1);
        }
    }
    if (MenuManager::GetInstance()->GetMode() == 9) {
        if (this->HitButton(touch, 3)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                menu->SetButtonState(3, 1, 1);
                menu->mPressedButton = 3;
                result               = 1;
            }
            if ((touch->flags & 4) && menu->mPressedButton == 3) {
                menu->mNoticeTime = 1;
                menu->ClearButtons();
                menu->SetButtonState(3, 1, 0);
                this->ConfirmQuest();
                MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
                gSoundManager->PlaySound(0);
            }
        }
    } else {
        if (list == 1 && this->HitButton(touch, 1)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                menu->SetButtonState(1, 1, 1);
                menu->mPressedButton = 1;
                result               = 1;
            }
            if ((touch->flags & 4) && menu->mPressedButton == 1) {
                menu->mNoticeTime = 1;
                menu->ClearButtons();
                menu->SetButtonState(1, 1, 0);
                menu->mQuestView = 0;
                mCount           = 85;
                mPageCount       = (mCount - 1) / 6 + 1;
                mListPage        = mMainPage;
                mRow             = mMainRow;
                this->LoadPage();
                menu->mItemId                                     = mListPage * 6 + mRow;
                MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
                gSoundManager->PlaySound(0);
            }
        }
        if (list == 0 && this->HitButton(touch, 2)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                menu->SetButtonState(2, 1, 1);
                menu->mPressedButton = 2;
                result               = 1;
            }
            if ((touch->flags & 4) && menu->mPressedButton == 2) {
                menu->mNoticeTime = 1;
                menu->ClearButtons();
                menu->SetButtonState(2, 1, 0);
                menu->mQuestView = 1;
                mCount           = 99;
                mPageCount       = (mCount - 1) / 6 + 1;
                mListPage        = 0;
                mListPage        = mSidePage;
                mRow             = mSideRow;
                this->LoadPage();
                menu->mItemId                                     = mListPage * 6 + mRow;
                MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
                gSoundManager->PlaySound(0);
            }
        }
    }
    if (mPageCount > 1) {
        if (this->HitButton(touch, 4)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                menu->SetButtonState(4, 1, 1);
                menu->mPressedButton = 4;
                result               = 1;
            }
            if ((touch->flags & 4) && menu->mPressedButton == 4) {
                menu->mNoticeTime = 1;
                menu->ClearButtons();
                menu->SetButtonState(4, 1, 0);
                mListPage = (mListPage + 1) % mPageCount;
                this->LoadPage();
                this->SelectFirstRow();
                gSoundManager->PlaySound(0);
            }
        }
        if (this->HitButton(touch, 5)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                menu->SetButtonState(5, 1, 1);
                menu->mPressedButton = 5;
                result               = 1;
            }
            if ((touch->flags & 4) && menu->mPressedButton == 5) {
                menu->mNoticeTime = 1;
                menu->ClearButtons();
                menu->SetButtonState(5, 1, 0);
                mListPage = (mListPage + mPageCount - 1) % mPageCount;
                this->LoadPage();
                this->SelectFirstRow();
                gSoundManager->PlaySound(0);
            }
        }
    }
    for (i = 0; i < 6; ++i) {
        if (this->HitButton(touch, i + 8)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                menu->mPressedButton = i + 8;
                result               = 1;
            }
            if ((touch->flags & 4) && i + 8 == menu->mPressedButton) {
                menu->mNoticeTime = 1;
                menu->ClearButtons();
                if (mRow == i) {
                    if (MenuManager::GetInstance()->GetMode() == 9) {
                        this->ConfirmQuest();
                    }
                    gSoundManager->PlaySound(0);
                } else {
                    mRow = i;
                    this->UpdateSelection();
                    gSoundManager->PlaySound(3);
                }
            }
        }
    }
    return result;
}

bool cMainQuest::HitButton(MenuTouch *touch, u8 index) {
    return HitMenuButton(sButtons, touch, index);
}

bool cMainQuest::CancelButton(MenuTouch *touch, u8 index) {
    return CancelMenuButton(*this, sButtons, touch, index);
}

void cMainQuest::SetPaletteFrame(u8 frame) {
    if (mCurrentPalette != frame) {
        mCurrentPalette = frame;
        MI_CpuCopy8((u8 *) mPalette.mData->pRawData + mCurrentPalette * 32, mPaletteAddress, 18);
    }
}

void cMainQuest::ConfirmQuest() {
    MenuManager::GetInstance()->mNoticeTime = 1;
    if (MenuManager::GetInstance()->mItemId == 0xFF) {
        return;
    }
    bool ready;
    u8 row                   = mRow;
    cQuestInfo::Quest *quest = cQuestInfo::GetInstance()->GetQuest(row);
    ready                    = this->HasPrerequisite(quest);
    if (quest->mProgress > gGameData->mProgress || !ready) {
        MenuManager::GetInstance()->mNotice     = 20;
        MenuManager::GetInstance()->mNoticeTime = 120;
        return;
    }
    // The first flag is read even though only the third one blocks confirmation.
    if (quest->mFlags[0]) {
        gGameData->mFlags->Test(quest->mFlags[0]);
    }
    if (quest->mFlags[2] && gGameData->mFlags->Test(quest->mFlags[2])) {
        MenuManager::GetInstance()->mNotice     = 20;
        MenuManager::GetInstance()->mNoticeTime = 120;
        return;
    }
    if (cGuildManager::GetInstance()->mQuestId != -1) {
        MenuManager::GetInstance()->mTransition                = 8;
        MenuManager::GetInstance()->mUnk_EBA                   = true;
        MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 25;
        MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
        FadeManager::GetInstance()->FadeOut(true, false, false, 2);
        MenuManager::GetInstance()->SetMode(12);
    } else {
        MenuManager::GetInstance()->mTransition                = 8;
        MenuManager::GetInstance()->mUnk_EBA                   = true;
        MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 25;
        MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
        FadeManager::GetInstance()->FadeOut(true, false, false, 2);
        MenuManager::GetInstance()->SetMode(10);
        s32 index        = MenuManager::GetInstance()->mItemId;
        const char *file = cQuestInfo::GetInstance()->mQuests[index % 6].mFile;
        if (file[0]) {
            strcpy(cGuildManager::GetInstance()->mQuestScript, file);
        } else {
            const char *empty = "";
            strcpy(cGuildManager::GetInstance()->mQuestScript, empty);
        }
    }
}

void cMainQuest::LoadPage() {
    cQuestInfo::GetInstance()->func_020a3220();
    s16 list         = MenuManager::GetInstance()->mQuestView;
    cQuestInfo *info = cQuestInfo::GetInstance();
    info->Load(mListPage, list);
    MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
    if (MenuManager::GetInstance()->mQuestView != 0) {
        sViewedPages[mListPage] = true;
    }
}

void cMainQuest::SelectFirstRow() {
    mRow                                = 0;
    s32 index                           = mListPage * 6;
    MenuManager::GetInstance()->mItemId = index;
}

void cMainQuest::MarkPagesViewed() {
    s32 list = MenuManager::GetInstance()->mQuestView;
    if (list == 0) {
        return;
    }
    MenuManager *menu = MenuManager::GetInstance();
    for (s32 page = 0; page < mPageCount; ++page) {
        if (!sViewedPages[page]) {
            continue;
        }

        cQuestInfo::GetInstance()->Load(page, list);
        for (s32 i = 0; i < 6; ++i) {
            cQuestInfo::Quest *quest = cQuestInfo::GetInstance()->GetQuest(i);
            if (list == 1) {
                if (quest->mFlags[0] && gGameData->mFlags->Test(quest->mFlags[0])) {
                    cQuestInfo::GetInstance()->SetState(quest->mId, 0, true);
                }
            } else {
                bool ready = this->HasPrerequisite(quest);
                if (quest->mProgress <= gGameData->mProgress && ready) {
                    cQuestInfo::GetInstance()->SetState(quest->mId, 0, true);
                }
            }
        }
    }
    if (menu->mPreviousMainMenuId == 24) {
        menu->SetMode(1);
    }
    cQuestInfo::GetInstance()->Load(mListPage, list);
}

void cMainQuest::CheckMainCompletion() {
    if (gGameData->mProgress >= 1400) {
        mMainComplete = true;
    }
}

void cMainQuest::CheckSideCompletion() {
    s32 count = 0;
    if (MenuManager::GetInstance()->mQuestView == 1) {
        count = cGuildManager::GetInstance()->mClearQuestCount;
    } else {
        for (u32 i = 0; i < mCount; ++i) {
            if (i % 6 == 0) {
                s32 list         = MenuManager::GetInstance()->mQuestView;
                cQuestInfo *info = cQuestInfo::GetInstance();
                info->Load(i / 6, list);
            }
            s32 flag = cQuestInfo::GetInstance()->mQuests[i % 6].mFlags[2];
            if (flag && gGameData->mFlags->Test(flag)) {
                ++count;
            }
        }
    }
    if (count >= mCount) {
        mSideComplete = true;
    }
}

void cMainQuest::UpdateSelection() {
    s32 index = mListPage * 6 + mRow;
    if (index < mCount) {
        MenuManager::GetInstance()->mItemId = index;
    } else {
        MenuManager::GetInstance()->mItemId = 0xFF;
    }
    MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
}

void cMainQuest::FindMainQuest() {
    s16 id = cGuildManager::GetInstance()->mMainQuestId;
    if (id == -1 || id == 0) {
        mMainPage = 0;
        mMainRow  = 0;
        return;
    }
    if (gGameData->mProgress >= 1400) {
        mMainPage = 14;
        mMainRow  = 0;
        return;
    }
    mMainPage = (id - 1) / 6;
    mMainRow  = (id - 1) % 6;
}

void cMainQuest::FindSideQuest() {
    s32 id, i;
    QuestOrder order = sQuestOrder;
    id               = cGuildManager::GetInstance()->mQuestId;
    if (id == -1) {
        mSidePage = 0;
        mSideRow  = 0;
        return;
    }
    s32 index = 0;
    for (i = 0; i < 99; ++i) {
        if (order.ids[i] == id) {
            index = i;
            break;
        }
    }
    mSidePage = index / 6;
    mSideRow  = index % 6;
}
