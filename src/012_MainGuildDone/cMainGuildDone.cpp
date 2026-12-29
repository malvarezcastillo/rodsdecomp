#include "Menu/GuildMenu.hpp"

#include <stdio.h>

#include "053_FieldMenu/cFieldMenu.hpp"
#include "Character/cChrParam.hpp"
#include "Graphics/FadeManager.hpp"
#include "Graphics/cG2DCellAnim.hpp"
#include "Item/Inventory.hpp"
#include "Menu/MenuFace.hpp"
#include "Menu/MenuSave.hpp"
#include "Network/Network.hpp"
#include "Script/CAdvManager.hpp"
#include "Script/CAdvScript.hpp"
#include "Script/CFlag.hpp"
#include "System/Memory.hpp"
#include <string.h>

extern "C" void func_0207b974();

static GuildCell sCells[] = {{20, 216, 40}, {9, 228, 160}};

class cMainGuildDone : public cFieldMenuMode {
    struct Face : MenuFace {};

public:
    /* 0020 */ cNtrBgScrVrmBlk mBg0;
    /* 004C */ cNtrBgScrVrmBlk mBg1;
    /* 0078 */ cNtrBgScrVrmBlk mBg2;
    /* 00A4 */ cNtrBgScrVrmBlk mBg3;
    /* 00D0 */ cNtrBgChrVrmBlk mBgChars;
    /* 00F4 */ cNtrBgChrVrmBlk mBg2Chars;
    /* 0118 */ cNtrPltRamBlk mBgPalette;
    /* 0138 */ cNtrObjChrVrmBlk mObjChars;
    /* 015C */ cNtrPltRamBlk mObjPalette;
    /* 017C */ MenuCells mCells;
    /* 0194 */ MenuAnimations mAnimations;

    /* 01AC */ cG2DCellAnim mCursor;
    /* 0218 */ cMessage mMessage;
    /* 0240 */ cBuffer mMessageBuffer;
    /* 024C */ u8 mUnk_24C;
    /* 0250 */ cNtrPltRamBlk mTextPalette;
    /* 0270 */ cNtrBgChrVrmBlk mTextChars;
    /* 0294 */ u8 mText[32 * 24 * 32];
    /* 6294 */ cNtrObjChrVrmBlk mFaceChars[3];
    /* 6300 */ cNtrPltRamBlk mFacePalettes[3];
    /* 6360 */ Face mFaces[3];
    /* 648C */ u8 mFaceCount;
    /* 6490 */ cBuffer mBgBuffer;
    /* 649C */ cNsc mScreen;
    /* 64A8 */ u8 mUnk_64A8;
    /* 64AC */ s32 mUnk_64AC;
    /* 64B0 */ u8 mUnk_64B0;
    /* 64B1 */ u8 mUnk_64B1;
    /* 64B4 */ s32 mUnk_64B4;
    /* 64B8 */ s32 mIndex;
    /* 64BC */ s32 mBaseLevel;
    /* 64C0 */ s32 mJobLevel;
    /* 64C4 */ s32 mMaxHp;
    /* 64C8 */ s32 mMaxSp;
    /* 64CC */ s32 mHours;
    /* 64D0 */ s32 mMinutes;
    /* 64D4 */ SaveData *mSave;
    /* 64D8 */ SaveManager::Result mResult;
    /* 64DC */ SaveManager::Result mPreviousResult;
    /* 64E0 */ bool mUpdateBackground;
    /* 64E1 */ bool mUpdateFaces;
    /* 64E4 */ cUnit mUnit;
    /* 671C */ s32 mPrompt;
    /* 6720 */

    cMainGuildDone();
    virtual ~cMainGuildDone();
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual void vfunc_10();
    virtual void vfunc_18();
    virtual void vfunc_1C();
    virtual void vfunc_20(s32 arg);
    virtual s32 vfunc_2C(fx32 step);
    virtual s32 vfunc_30();

    virtual u8 vfunc_5C(MenuTouch *touch, u8 result);
    void InitGraphics();
    void LoadFaces(bool deferred);
    void DrawFaces();
    void UploadFaces();
    void FreeFaces();
    void DrawText();
    void DrawButtons();
    void LoadPalette(cNtrPltRamBlk *block, const char *path);
    void ClearText();

    void ReadSlot() {
        data_020ddb30->mSaveData = mSave;
        if (MenuManager::GetInstance()->mItemId == 0) {
            SaveManager::GetInstance()->Start(3);
        } else {
            SaveManager::GetInstance()->Start(5);
        }
        while (SaveManager::GetInstance()->mOperation != SaveManager::IDLE) {
            SaveManager::GetInstance()->Update();
        }
        mResult = SaveManager::GetInstance()->mResult;
    }

    s32 GetBackgroundIndex() const {
        s32 index = MenuManager::GetInstance()->mItemId;
        if (mResult != SaveManager::SUCCESS) {
            index += 2;
        }
        return index + 1;
    }

    void InitFaces() {
        for (u32 i = 0; i < mFaceCount; ++i) {
            MenuManager::GetInstance()->GetMainObj()->AllocateTiles(&mFaceChars[i], 16, 0);
            MenuManager::GetInstance()->GetMainObjPalette()->AllocatePalettes(&mFacePalettes[i], 1);
        }
        this->LoadFaces(false);
        this->UploadFaces();
    }
};

cMainGuildDone::cMainGuildDone() :
    mMessage(24 * data_020ddb30->GetTextCapacityMultiplier()),
    mMessageBuffer(0),
    mFaceCount(0),
    mBgBuffer(0),
    mScreen(NULL),
    mUnk_64A8(0),
    mUnk_64AC(0),
    mUnk_64B0(0),
    mUnk_64B1(0),
    mUnk_64B4(0),
    mIndex(0),
    mBaseLevel(0),
    mJobLevel(0),
    mMaxHp(0),
    mMaxSp(0),
    mHours(0),
    mMinutes(0),
    mPrompt(-1) {
    mMenuId                                     = 26;
    mNextMenuId                                 = 26;
    mState                                      = 0;
    MenuManager::GetInstance()->mShowCharacters = true;
    mUpdateBackground                           = false;
    mUpdateFaces                                = false;
}

cMainGuildDone::~cMainGuildDone() {
    this->vfunc_1C();
}

void cMainGuildDone::vfunc_08() {
    bool loaded = false;
    if (mState != 0) {
        return;
    }
    this->InitGraphics();
    this->vfunc_0C();
    this->vfunc_10();
    s32 job;

    UnitStats stats;
    CharacterAppearance appearance;
    StatModifiers mods, rates;
    switch (MenuManager::GetInstance()->GetMode()) {
        case 25: {
            MenuManager *selection = MenuManager::GetInstance();
            u8 slot                = selection->GetCharacterSlot();
            cGuildManager *guild   = cGuildManager::GetInstance();
            appearance             = guild->mRecruits[guild->mOrder[slot]].mAppearance;
            selection              = MenuManager::GetInstance();
            slot                   = selection->GetCharacterSlot();
            guild                  = cGuildManager::GetInstance();
            const UnitStats *base  = &guild->mRecruits[guild->mOrder[slot]].mStats;
            stats                  = *base;
            // The game repeats both lookups without using the returned recruit.
            MenuManager::GetInstance()->GetCharacterSlot();
            cGuildManager::GetInstance();
            job = appearance.mJob % 17;
            memset(&mods, 0, sizeof(mods));
            cChrParam::GetInstance()->func_0205cffc(&mods, job, stats.mJobLevel);
            cChrParam::GetInstance()->func_0205ccdc(&stats, &mods, NULL, job, ITEM_TYPE_COUNT, ITEM_TYPE_COUNT,
                                                    appearance.mUnk_20 == 4, false);

            mMaxHp     = stats.mMaxHp;
            mMaxSp     = stats.mMaxSp;
            mBaseLevel = stats.mBaseLevel;
            mJobLevel  = stats.mJobLevel;
            mFaceCount = 1;
            break;
        }
        case 38: {
            data_020ddb08->func_020559a4(0);
            data_020ddb08->func_020559a4(1);
            data_020ddb08->func_020559a4(2);
            u8 slot     = MenuManager::GetInstance()->GetCharacterSlot();
            cUnit unit  = *data_020ddb30->GetUnit(slot);
            s32 current = unit.mAppearance.mJob % 17;
            data_020ddb08->JobChange(unit.mAppearance.mUnk_00, current + 7);
            data_020ddb08->func_02054b28(data_020ddb30->mPartyIds[0], 0, true);
            data_020ddb08->func_02054b28(data_020ddb30->mPartyIds[1], 1, true);
            data_020ddb08->func_02054b28(data_020ddb30->mPartyIds[2], 2, true);
        }
    // Fall through to the updated unit's stats.
        case 19: {
            ItemType left, right;
            MenuManager *selection = MenuManager::GetInstance();
            u8 slot                = selection->GetCharacterSlot();
            stats                  = data_020ddb30->GetUnit(slot)->mStats;
            selection              = MenuManager::GetInstance();
            slot                   = selection->GetCharacterSlot();
            appearance             = data_020ddb30->GetUnit(slot)->mAppearance;
            job                    = appearance.mJob;
            job %= 17;
            memset(&mods, 0, sizeof(mods));
            MI_CpuFill16(&rates, 100, sizeof(rates));
            MenuManager *menu = MenuManager::GetInstance();
            Inventory *inv    = Inventory::GetInstance();
            inv->func_02094860(menu->GetCharacterSlot(), NULL);
            cChrParam *params = cChrParam::GetInstance();
            params->func_0205cffc(&mods, job, stats.mJobLevel);
            menu   = MenuManager::GetInstance();
            params = cChrParam::GetInstance();
            params->func_0205d328(&mods, menu->GetCharacterSlot(), 0);
            menu   = MenuManager::GetInstance();
            params = cChrParam::GetInstance();
            params->func_0205d954(&rates, menu->GetCharacterSlot(), 0);

            menu = MenuManager::GetInstance();
            inv  = Inventory::GetInstance();
            inv->GetEquippedItem(menu->GetCharacterSlot(), SLOT_LEFT_HAND, &left, NULL);
            menu = MenuManager::GetInstance();
            inv  = Inventory::GetInstance();
            inv->GetEquippedItem(menu->GetCharacterSlot(), SLOT_RIGHT_HAND, &right, NULL);
            cChrParam::GetInstance()->func_0205ccdc(&stats, &mods, &rates, job, left, right, appearance.mUnk_20 == 4, false);
            slot = MenuManager::GetInstance()->GetCharacterSlot();
            mMessage.Format(data_020ddb30->GetUnit(slot)->mName);
            slot                  = MenuManager::GetInstance()->GetCharacterSlot();
            cUnit *unit           = data_020ddb30->GetUnit(slot);
            MenuManager *messages = MenuManager::GetInstance();
            messages->SetJobMessage(unit->mAppearance.mJob % 17);
            if (MenuManager::GetInstance()->GetMode() == 19) {
                menu = MenuManager::GetInstance();
                inv  = Inventory::GetInstance();
                inv->func_020947bc(menu->GetCharacterSlot());
            }
            mMaxHp     = stats.mMaxHp;
            mMaxSp     = stats.mMaxSp;
            mBaseLevel = stats.mBaseLevel;
            mJobLevel  = stats.mJobLevel;
            mFaceCount = 1;

            this->InitFaces();
            loaded = true;
            break;
        }
        case 30:
        case 31: {
            UnitStats saved;
            if (mResult == SaveManager::SUCCESS) {
                StatModifiers bonuses;
                MenuManager *menu = MenuManager::GetInstance();
                menu->func_02062c38(mSave, &saved, &bonuses);
                memcpy(&mUnit, mSave->GetUnit(0), sizeof(cUnit));
                mUnit.mStats  = saved;
                mUnit.mUnk_84 = bonuses;
            }
            const UnitStats *base = &mUnit.mStats;
            stats                 = *base;

            mMaxHp      = stats.mMaxHp;
            mMaxSp      = stats.mMaxSp;
            mBaseLevel  = stats.mBaseLevel;
            mJobLevel   = stats.mJobLevel;
            s32 minutes = mSave->mFrameCount / 3600;
            s32 hours   = minutes / 60;
            minutes %= 60;
            if (hours > 999) {
                hours   = 999;
                minutes = 59;
            }
            mHours     = hours;
            mMinutes   = minutes;
            mFaceCount = 3;

            mPrompt                                           = 375;
            MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
            cFieldMenu *field = dynamic_cast<cFieldMenu *>(MenuManager::GetInstance()->GetSubMenu());
            if (mResult == SaveManager::SUCCESS) {
                if (field) {
                    field->mShowParty = true;
                }
            } else if (mResult == SaveManager::NO_RESPONSE) {
                if (field) {
                    field->mShowParty = false;
                }
                mPrompt = 385;
            } else if (field) {
                field->mShowParty = false;
            }
            break;
        }
        case 39:
            break;
    }
    switch (MenuManager::GetInstance()->GetMode()) {
        case 19: {
            MenuManager *menu = MenuManager::GetInstance();
            GameData *data    = data_020ddb30;
            data->RemoveRecruit(menu->GetCharacterSlot());
            break;
        }
        case 25: {
            MenuManager *menu = MenuManager::GetInstance();
            GameData *data    = data_020ddb30;
            mIndex            = data->AddRecruit(menu->GetCharacterSlot());
            break;
        }
        case 11: {
            s32 index                = MenuManager::GetInstance()->mItemId;
            cQuestInfo::Quest *quest = cQuestInfo::GetInstance()->GetQuest(index % 6);
            s32 first                = MenuManager::GetInstance()->mQuestView == 0 ? 0 : 85;
            mIndex                   = first + (quest->mId - 1);
            break;
        }
        case 13:
            if (MenuManager::GetInstance()->mQuestView == 0) {
                mIndex = 0;
            } else {
                mIndex = cGuildManager::GetInstance()->mQuestId + 84;
            }
            MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
            break;
        case 30:
        case 31: {
            u16 slot = MenuManager::GetInstance()->mItemId;
            data_020ddb30->SavePartyPositions();
            if (slot == 0) {
                SaveManager::GetInstance()->Start(2);
            } else {
                SaveManager::GetInstance()->Start(4);
            }
            break;
        }
        case 38:
        case 39:
            break;
    }
    if (!loaded) {
        this->InitFaces();
    }
    mState = 6;
}

void cMainGuildDone::InitGraphics() {
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_2D);
    MenuManager::GetInstance()->GetMainBg()->Init(GX_VRAM_BG_128_D, GX_BGMODE_0, false);
    GX_SetVisibleWnd(GX_WNDMASK_NONE);
    GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
    GX_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
    G2_SetBG0Priority(3);
    G2_BG0Mosaic(FALSE);
    G2_SetBG0Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0000, GX_BG_CHARBASE_0x14000,
                     GX_BG_EXTPLTT_01);
    G2_SetBG0Offset(0, 0);
    G2_SetBG1Priority(2);
    G2_BG1Mosaic(FALSE);
    G2_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0800, GX_BG_CHARBASE_0x10000,
                     GX_BG_EXTPLTT_01);
    G2_SetBG1Offset(0, 0);
    G2_SetBG2Priority(1);
    G2_BG2Mosaic(FALSE);
    G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x10000);
    G2_SetBG3Priority(0);
    G2_BG3Mosaic(FALSE);
    G2_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1800, GX_BG_CHARBASE_0x00000);
    G2_BlendNone();
}

void cMainGuildDone::vfunc_0C() {

    mSave = new(0, NULL, 0) SaveData;
    memset(mSave, 0, sizeof(SaveData));
    switch (MenuManager::GetInstance()->GetMode()) {
        case 30:
        case 31:
            this->ReadSlot();
            break;
        default:
            mResult = SaveManager::SUCCESS;
            break;
    }
    mPreviousResult = mResult;
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg0, 0, 0, 24, 0, 0, 5, 0);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 4, 1);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 0, 4, 2);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 0, 3);
    MI_CpuClearFast(mText, sizeof(mText));
}

void cMainGuildDone::vfunc_10() {
    MI_CpuClear8((void *) HW_BG_PLTT, HW_BG_PLTT_SIZE);
    MenuManager::GetInstance()->GetMainBg()->AllocateTiles(&mTextChars, 8, 32 * 24);
    cFile::ChangeDir(data_020ddb30->Get2DPath("/down_menu/cell"));
    {
        MenuCharacters file;
        file.Load("sis151d_short_ic.NCGR");
        LoadObjChars(MenuManager::GetInstance()->GetMainObj(), &mObjChars, &file);
    }
    {
        MenuPalette file;
        file.Load("sis151d_short_ic.NCLR");
        LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mObjPalette, &file);
    }
    mCells.Load("sis151d_short_ic.NCER");
    mAnimations.Load("sis151d_short_ic.NANR");
    mCursor.Init(mCells.mData, mAnimations.mData, NULL);
    mCursor.SetSequence(9, true);
    cFile::ChangeDir(data_020ddb30->Get2DPath("/down_menu/bg"));
    cBuffer buffer(0);
    char path[64];
    {
        if (MenuManager::GetInstance()->GetMode() == 11 || MenuManager::GetInstance()->GetMode() == 13) {
            buffer.Load("sis1506_menu_bg_ncl.bin");
        } else {
            buffer.Load("sis1801_gime_bg_ncl.bin");
        }
        cNcl file(buffer.mData);
        CopyMainBgPalette(mBgPalette, file);
    }
    {
        buffer.Load("sis1506_menu_bg_ncg.bin");
        cNcg file(buffer.mData);
        CopyMainBgChars(mBgChars, file, 6);
    }
    {
        buffer.Load("sis1506_menu_bg2_ncg.bin");
        cNcg file(buffer.mData);
        CopyMainBgChars(mBg2Chars, file, 1);
    }
    {
        buffer.Load("sis1506_menu_bg2_nsc.bin");
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg0, mBg2Chars, mBgPalette, 0, false);
    }

    switch (MenuManager::GetInstance()->GetMode()) {
        case 11:
        case 13:
            sprintf(path, "sis150b_shih_bg1_nsc.bin");
            break;
        case 19:
        case 25:
        case 38:
            sprintf(path, "sis1808_meda_bg1_nsc.bin");
            break;
        case 30:
        case 31:
        case 32:
            sprintf(path, "sis152b_sak%d_bg1_nsc.bin", this->GetBackgroundIndex());
            break;
        case 39:
            sprintf(path, "sis151e_stka_bg1_nsc.bin");
            break;
    }
    {
        buffer.Load(path);
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg1, mBgChars, mBgPalette, 1, false);
    }
    if (MenuManager::GetInstance()->GetMode() == 19 || MenuManager::GetInstance()->GetMode() == 25 ||
        MenuManager::GetInstance()->GetMode() == 38) {
        buffer.Load("sis1808_meda_bg0_nsc.bin");
        {
            cNsc file(buffer.mData);
            CopyBgScreen(file, mBg2, mBgChars, mBgPalette, 2, false);
        }
        GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
    }
    buffer.Free();
    this->LoadPalette(&mTextPalette, data_020ddb30->GetLocalizedPath("font.NCLR", 0));
    if (!mMessageBuffer.mData) {
        sprintf(path, data_020ddb30->GetLocalizedPath("msg_quest_name.msg", 0));
        mMessageBuffer.func_02040528(path);
        mMessage.SetData(mMessageBuffer.mData);
        mMessage.SetMessage(0);
        mUnk_24C = 0;
        this->ResetText();
        mMessage.mLineSpacing = 4;
    }
    InitTextMap(mBg3, mTextChars, mTextPalette, 3);
}

void cMainGuildDone::vfunc_18() {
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
    if (MenuManager::GetInstance()->GetMode() == 19 || MenuManager::GetInstance()->GetMode() == 25 ||
        MenuManager::GetInstance()->GetMode() == 38 || MenuManager::GetInstance()->GetMode() == 32) {
        this->FreeFaces();
    }
    MenuManager::GetInstance()->GetMainObj()->FreeChars(&mObjChars);
    MenuManager::GetInstance()->GetMainObjPalette()->FreePalette(&mObjPalette);
    MenuManager::GetInstance()->GetMainBg()->FreeChars(&mBgChars);
    MenuManager::GetInstance()->GetMainBg()->FreeChars(&mBg2Chars);
    MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mBgPalette);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg0);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg1);
    if (MenuManager::GetInstance()->GetMode() == 19 || MenuManager::GetInstance()->GetMode() == 25 ||
        MenuManager::GetInstance()->GetMode() == 38) {
        MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg2);
    }
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg3);
}

void cMainGuildDone::vfunc_1C() {
    this->vfunc_18();
    if (mSave) {
        delete[] mSave;
        mSave = NULL;
    }
}

void cMainGuildDone::vfunc_20(s32 arg) {
    if (mUpdateBackground) {
        mUpdateBackground = false;
        CopyBgScreen(mScreen, mBg1, mBgChars, mBgPalette, 1, false);
        mBgBuffer.Free();
    }
    if (mUpdateFaces) {
        mUpdateFaces = false;
        this->UploadFaces();
        this->DrawFaces();
    }
    if (mState == 5 || mState == 6) {
        MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
        MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
    }
}

u8 cMainGuildDone::vfunc_5C(MenuTouch *touch, u8 result) {
    if (mResult == SaveManager::NO_RESPONSE) {
        if (FadeManager::GetInstance()->mFading) {
            return 0;
        }
        func_0207b974();
    }
    if (touch->flags == MenuTouch::Released) {
        MenuManager::GetInstance()->mUnk_E9C = 8;
        switch (MenuManager::GetInstance()->GetMode()) {
            case 11:
            case 13: {
                s32 view = MenuManager::GetInstance()->mQuestView;
                if (view >= 2 && view <= 6) {
                    ReturnToFieldMenu(8);
                    MenuManager::GetInstance()->func_0206170c(0);
                    if (cGuildManager::GetInstance()->mUnk_18[0]) {
                        char path[128];
                        sprintf(path, "%s", cGuildManager::GetInstance()->mUnk_18);
                        CAdvManager::GetInstance()->mScript->Start(path);
                        const char *empty = "";
                        strcpy(cGuildManager::GetInstance()->mUnk_18, empty);
                    } else {
                        CAdvManager::GetInstance()->mScript->Start("/script/quest/bar_10.lbn");
                    }
                } else {

                    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 22;
                    MenuManager::GetInstance()->GetMainMenu()->vfunc_48();
                    MenuManager::GetInstance()->func_0206170c(9);
                }
                data_020ddbd8->PlaySound(0);
                break;
            }
            case 19:
                MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 5;
                MenuManager::GetInstance()->GetSubMenu()->vfunc_48();
                MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 23;
                MenuManager::GetInstance()->GetMainMenu()->vfunc_48();
                MenuManager::GetInstance()->func_0206170c(14);
                data_020ddbd8->PlaySound(0);
                break;
            case 25:
                MenuManager::GetInstance()->GetSubMenu()->vfunc_48();
                MenuManager::GetInstance()->GetMainMenu()->vfunc_48();
                data_020ddb30->mMode     = 8;
                data_020ddb30->mUnk_1C70 = mIndex - 1;
                MenuManager::GetInstance()->func_0206170c(26);
                data_020ddbd8->PlaySound(0);
                break;
            case 38:
                MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 5;
                MenuManager::GetInstance()->GetSubMenu()->vfunc_48();
                MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 23;
                MenuManager::GetInstance()->GetMainMenu()->vfunc_48();
                MenuManager::GetInstance()->func_0206170c(33);
                data_020ddbd8->PlaySound(0);
                break;
            case 32:
                if (MenuManager::GetInstance()->mReturnMenuId != 255 && MenuManager::GetInstance()->mReturnMenuId != 39) {
                    s32 next                                  = MenuManager::GetInstance()->mReturnMenuId;
                    MenuManager::GetInstance()->mReturnMenuId = 255;
                    if (data_020ddb30->mUnk_14 && (next == 59 || next == 47)) {
                        if (data_020ddb30->mUnk_14 == 1) {
                            ChangeMainMenu(45);
                            MenuManager::GetInstance()->func_0206170c(0);
                        } else {
                            bool wifi = false;
                            if (Multiplayer::GetInstance()) {
                                wifi = Multiplayer::GetInstance()->mMode == 2;
                            }
                            if (wifi) {
                                ChangeMainMenu(56);
                                MenuManager::GetInstance()->func_0206170c(0);
                            }
                        }
                    } else if (!data_020ddb30->mUnk_14 && (next == 59 || next == 47)) {
                        data_020ddb30->mFlags->Set(91);
                        ReturnToFieldMenu();
                    } else {
                        MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = next;
                        MenuManager::GetInstance()->GetMainMenu()->vfunc_48();
                        MenuManager::GetInstance()->func_0206170c(0);
                    }
                } else if (data_020ddb30->mMode == 2) {
                    ReturnToFieldMenu(8, 1);
                    MenuManager::GetInstance()->func_0206170c(0);
                    data_020ddbd8->StopBgm(30);
                } else if (data_020ddb30->mMode == 10) {
                    ReturnToFieldMenu(8);
                    MenuManager::GetInstance()->func_0206170c(0);
                } else {
                    MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 1;
                    MenuManager::GetInstance()->GetSubMenu()->vfunc_48();
                    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 28;
                    MenuManager::GetInstance()->GetMainMenu()->vfunc_48();
                    MenuManager::GetInstance()->func_0206170c(27);
                }
                Inventory::GetInstance()->func_02094860(0, NULL);
                data_020ddbd8->PlaySound(0);
                break;
            case 39:
                MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 5;
                MenuManager::GetInstance()->GetSubMenu()->vfunc_48();
                MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 23;
                MenuManager::GetInstance()->GetMainMenu()->vfunc_48();
                MenuManager::GetInstance()->func_0206170c(33);
                data_020ddbd8->PlaySound(0);
                break;
        }
    }

    switch (MenuManager::GetInstance()->GetMode()) {
        case 30:
        case 31:
            SaveManager::GetInstance()->Update();
            if (SaveManager::GetInstance()->mOperation == SaveManager::IDLE) {
                MenuManager::GetInstance()->func_0206170c(32);
                switch (SaveManager::GetInstance()->mResult) {
                    case SaveManager::SUCCESS:
                        data_020ddbd8->PlaySound(33);
                        mPrompt = 376;
                        break;
                    case SaveManager::FAILURE:
                    case SaveManager::ERROR:
                        mPrompt = 380;
                        break;
                    case SaveManager::TIMEOUT:
                        mPrompt = 377;
                        break;
                    case SaveManager::NO_RESPONSE:
                        mPrompt = 385;
                        break;
                }
                this->ReadSlot();
                if (mResult != mPreviousResult) {
                    mPreviousResult   = mResult;
                    mUpdateBackground = true;
                    cFile::ChangeDir(data_020ddb30->Get2DPath("/down_menu/bg"));
                    char path[64];
                    sprintf(path, "sis152b_sak%d_bg1_nsc.bin", this->GetBackgroundIndex());
                    mBgBuffer.Free();
                    mBgBuffer.Load(path);
                    mScreen.SetData(mBgBuffer.mData);
                }
                if (mResult == SaveManager::SUCCESS) {
                    UnitStats stats;
                    StatModifiers bonuses;
                    MenuManager *menu = MenuManager::GetInstance();
                    menu->func_02062c38(mSave, &stats, &bonuses);
                    memcpy(&mUnit, mSave->GetUnit(0), sizeof(cUnit));
                    mUnit.mStats  = stats;
                    mUnit.mUnk_84 = bonuses;
                    mMaxHp        = stats.mMaxHp;
                    mMaxSp        = stats.mMaxSp;
                    mBaseLevel    = stats.mBaseLevel;
                    mJobLevel     = stats.mJobLevel;
                    s32 minutes   = mSave->mFrameCount / 3600;
                    s32 hours     = minutes / 60;
                    minutes %= 60;
                    if (hours > 999) {
                        hours   = 999;
                        minutes = 59;
                    }
                    mHours     = hours;
                    mMinutes   = minutes;
                    mFaceCount = 3;

                    this->LoadFaces(true);
                }
                if (MenuManager::GetInstance()->GetSubMenu()->mMenuId == 1) {
                    MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
                    cFieldMenu *field = dynamic_cast<cFieldMenu *>(MenuManager::GetInstance()->GetSubMenu());
                    if (mResult == SaveManager::SUCCESS) {
                        if (field) {
                            field->mShowParty = true;
                            field->LoadFaces();
                        }
                    } else if (field) {
                        field->mShowParty = false;
                    }
                }
            }
            break;
    }
    return result;
}

s32 cMainGuildDone::vfunc_2C(fx32 step) {
    switch (mState) {
        case 0:
            this->vfunc_08();
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 6:
            break;
        case 7:
            mState = 8;
            break;
        case 8:
            return 60;
        case 5:
            mCursor.Tick(FX32_ONE);
            break;
    }
    return 26;
}

s32 cMainGuildDone::vfunc_30() {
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
    }
    return 0;
}

void cMainGuildDone::DrawText() {
    char text[16] = {};

    switch (MenuManager::GetInstance()->GetMode()) {
        case 25: {
            MenuManager *labels = MenuManager::GetInstance();
            labels->SetMenuMessage(415);
            labels = MenuManager::GetInstance();
            this->DrawMessage(mText, 32, 1, &labels->mMenuMessage, false, 10, 2, 0, 0);

            MenuManager *menu     = MenuManager::GetInstance();
            MenuManager *messages = MenuManager::GetInstance();
            messages->SetMenuMessage(menu->GetCharacterSlot() + 104);
            labels = MenuManager::GetInstance();
            this->DrawMessage(mText, 32, 1, &labels->mMenuMessage, false, 60, 43, 0, 0);

            u8 slot                         = MenuManager::GetInstance()->GetCharacterSlot();
            cGuildManager *guild            = cGuildManager::GetInstance();
            cGuildManager::Recruit *recruit = &guild->mRecruits[guild->mOrder[slot]];
            messages                        = MenuManager::GetInstance();
            messages->SetJobMessage(recruit->mAppearance.mJob % 17);
            labels = MenuManager::GetInstance();
            this->DrawMessage(mText, 32, 1, &labels->mJobMessage, false, 60, 59, 0, 0);
            sprintf(text, "Lv %2d/%2d", mBaseLevel, mJobLevel);
            this->DrawString(mText, 32, 1, text, 165, 45, 1, 8);
            sprintf(text, "HP %5d", mMaxHp);
            this->DrawString(mText, 32, 1, text, 165, 53, 1, 8);
            sprintf(text, "SP %5d", mMaxSp);
            this->DrawString(mText, 32, 1, text, 165, 61, 1, 8);
            labels = MenuManager::GetInstance();
            labels->SetMenuMessage(473);
            labels = MenuManager::GetInstance();
            this->DrawMessage(mText, 32, 1, &labels->mMenuMessage, false, 32, 92, 0, 0);
            break;
        }
        case 19: {
            MenuManager::GetInstance()->SetMenuMessage(414);
            this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);
            this->DrawMessage(mText, 32, 1, &mMessage, false, 60, 43, 0, 0);
            this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mJobMessage, false, 60, 59, 0, 0);
            sprintf(text, "Lv %2d/%2d", mBaseLevel, mJobLevel);
            this->DrawString(mText, 32, 1, text, 165, 45, 1, 8);
            sprintf(text, "HP %5d", mMaxHp);
            this->DrawString(mText, 32, 1, text, 165, 53, 1, 8);
            sprintf(text, "SP %5d", mMaxSp);
            this->DrawString(mText, 32, 1, text, 165, 61, 1, 8);
            MenuManager::GetInstance()->SetMenuMessage(471);
            this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 32, 92, 0, 0);
            break;
        }
        case 38: {
            MenuManager::GetInstance()->SetMenuMessage(65);
            this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);

            u8 slot = MenuManager::GetInstance()->GetCharacterSlot();
            mMessage.Format(data_020ddb30->GetUnit(slot)->mName);
            this->DrawMessage(mText, 32, 1, &mMessage, false, 60, 43, 0, 0);

            slot                  = MenuManager::GetInstance()->GetCharacterSlot();
            cUnit *unit           = data_020ddb30->GetUnit(slot);
            MenuManager *messages = MenuManager::GetInstance();
            messages->SetJobMessage(unit->mAppearance.mJob % 17);
            this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mJobMessage, false, 60, 59, 0, 0);
            sprintf(text, "Lv %2d/%2d", mBaseLevel, mJobLevel);
            this->DrawString(mText, 32, 1, text, 165, 45, 1, 8);
            sprintf(text, "HP %5d", mMaxHp);
            this->DrawString(mText, 32, 1, text, 165, 53, 1, 8);
            sprintf(text, "SP %5d", mMaxSp);
            this->DrawString(mText, 32, 1, text, 165, 61, 1, 8);

            u8 index      = MenuManager::GetInstance()->GetCharacterSlot();
            cUnit current = *data_020ddb30->GetUnit(index);
            if (current.mFlags & 1) {
                s32 job = current.mAppearance.mJob;
                job %= 17;
                MenuManager::GetInstance()->SetMenuMessage(job + 378);
                this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 32, 92, 0, 0);
                MenuManager::GetInstance()->SetMenuMessage(394);
                this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 32, 108, 0, 0);
            }
            break;
        }
        case 30:
        case 32: {
            MenuManager::GetInstance()->SetMenuMessage(96);
            this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);

            if (mResult == SaveManager::SUCCESS) {
                SaveData *save                 = mSave;
                const cUnit *unit              = save->GetUnit(0);
                CharacterAppearance appearance = unit->mAppearance;
                UnitStats stats                = unit->mStats;
                mMessage.Format(unit->mName);
                this->DrawMessage(mText, 32, 1, &mMessage, false, 144, 44, 0, 0);

                MenuManager::GetInstance()->SetJobMessage(appearance.mJob % 17);
                this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mJobMessage, false, 144, 59, 0, 0);

                s32 minutes = save->mFrameCount / 3600;
                s32 hours   = minutes / 60;
                minutes %= 60;
                if (hours > 999) {
                    hours   = 999;
                    minutes = 59;
                }
                sprintf(text, "TIME %3d:%02d", hours, minutes);
                this->DrawString(mText, 32, 1, text, 32, 79, 1, 0);
                sprintf(text, "Lv %2d/%2d", stats.mBaseLevel, stats.mJobLevel);
                this->DrawString(mText, 32, 1, text, 147, 79, 1, 8);
                if (mPrompt != -1) {
                    MenuManager *menu = MenuManager::GetInstance();
                    menu->SetMenuMessage(mPrompt);
                    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 32, 108, 0, 0);
                }
            } else if (mResult == SaveManager::NO_RESPONSE) {
                if (mPrompt != -1) {
                    MenuManager *menu = MenuManager::GetInstance();
                    menu->SetMenuMessage(mPrompt);
                    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 32, 108, 0, 0);
                }
            } else if (mResult == SaveManager::INVALID) {
                MenuManager::GetInstance()->SetMenuMessage(382);
                this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 32, 58, 0, 0);
                if (mPrompt != -1) {
                    MenuManager *menu = MenuManager::GetInstance();
                    menu->SetMenuMessage(mPrompt);
                    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 32, 104, 0, 0);
                }
            }
            break;
        }
        case 31:
            if (mResult == SaveManager::NO_RESPONSE) {
                if (mPrompt != -1) {
                    MenuManager *menu = MenuManager::GetInstance();
                    menu->SetMenuMessage(mPrompt);
                    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 32, 108, 0, 0);
                }
            } else {
                MenuManager::GetInstance()->SetMenuMessage(65);
                this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);
                MenuManager::GetInstance()->SetMenuMessage(381);
                this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 32, 58, 0, 0);
                if (mPrompt != -1) {
                    MenuManager *menu = MenuManager::GetInstance();
                    menu->SetMenuMessage(mPrompt);
                    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 32, 104, 0, 0);
                }
            }
            break;
        case 39:
            MenuManager::GetInstance()->SetMenuMessage(65);
            this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);
            MenuManager::GetInstance()->SetMenuMessage(395);
            this->DrawMessage(mText, 32, 12, &MenuManager::GetInstance()->mMenuMessage, false, 24, 45, 0, 0);
            break;
        default:
            MenuManager::GetInstance()->SetMenuMessage(65);
            this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);
            mMessage.SetMessage(mIndex);
            this->DrawMessage(mText, 32, 1, &mMessage, false, 29, 43, 0, 0);
            break;
    }
    if (MenuManager::GetInstance()->GetMode() == 11) {
        s32 view = MenuManager::GetInstance()->mQuestView;
        if (view >= 2 && view <= 6) {
            MenuManager::GetInstance()->SetMenuMessage(54);
        } else {
            MenuManager::GetInstance()->SetMenuMessage(51);
        }
        this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 26, 66, 0, 0);
    } else if (MenuManager::GetInstance()->GetMode() == 13) {
        MenuManager::GetInstance()->SetMenuMessage(53);
        this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 26, 66, 0, 0);
    }
}

void cMainGuildDone::DrawButtons() {
    MenuManager::GetInstance()->GetMainOam()->Clear();
    switch (MenuManager::GetInstance()->GetMode()) {
        case 19:
        case 25:
        case 38:
            if (mFaces[0].mLoaded) {
                u8 palette = mFacePalettes[0].mFirstPalette;
                u16 tile   = mFaceChars[0].mTileOffset;
                MenuManager::GetInstance()->GetMainOam()->DrawCell(&mFaces[0].mCells, &mFaces[0].mAnimations, 23, 41, tile,
                                                                   palette, 1, 0, 0);
            }
            break;
        case 30:
        case 32:
            if (!mUpdateFaces) {
                this->DrawFaces();
            }
            break;
        case 31:
            break;
    }
    if (mPrompt != 385) {
        u8 palette = mObjPalette.mFirstPalette;
        u16 tile   = mObjChars.mTileOffset;
        MenuManager::GetInstance()->GetMainOam()->DrawAnimation(&mCursor, sCells[1].x, sCells[1].y, tile, palette, 1);
    }
}

void cMainGuildDone::DrawFaces() {
    MenuManager *menu = MenuManager::GetInstance();
    for (s32 i = 0; i < mFaceCount; ++i) {
        if (mFaces[i].mLoaded) {
            menu->GetMainOam()->DrawCell(&mFaces[i].mCells, &mFaces[i].mAnimations, 28 + 32 * (i % 3), 44 + 72 * (i / 3),
                                         mFaceChars[i].mTileOffset, mFacePalettes[i].mFirstPalette, 1, 0, 0);
        }
    }
}

void cMainGuildDone::LoadPalette(cNtrPltRamBlk *block, const char *path) {
    LoadMainPalette(block, path);
}

void cMainGuildDone::ClearText() {
    MI_CpuClearFast(mText, sizeof(mText));
}

void cMainGuildDone::LoadFaces(bool deferred) {
    cFile::ChangeDir(data_020ddb30->Get2DPath("/up_menu/face"));
    this->FreeFaces();
    for (u32 i = 0; i < 3; ++i) {

        char path[512] = {};
        CharacterAppearance appearance;
        switch (MenuManager::GetInstance()->GetMode()) {
            case 25: {
                u8 slot              = MenuManager::GetInstance()->GetCharacterSlot();
                cGuildManager *guild = cGuildManager::GetInstance();
                appearance           = guild->mRecruits[guild->mOrder[slot]].mAppearance;
                break;
            }
            case 19:
            case 38: {
                u8 slot    = MenuManager::GetInstance()->GetCharacterSlot();
                appearance = data_020ddb30->GetUnit(slot)->mAppearance;
                break;
            }
            case 30:
            case 31:
            case 32: {
                if (mResult != SaveManager::SUCCESS) {
                    return;
                }
                SaveData *save = mSave;
                s32 id         = save->mPartyIds[i];
                if (id == -1) {
                    mFaces[i].mLoaded = false;
                    continue;
                }
                appearance = save->GetUnit(id)->mAppearance;
                break;
            }
            default:
                return;
        }
        u8 gender = appearance.mUnk_08 / 23;
        u8 face   = appearance.mUnk_08 % 23;
        u8 color  = appearance.mUnk_0C % 8 + gender * 8;
        u16 id    = 0x1600 + gender * 0x80 + face;
        sprintf(path, "sis%4x_%d_%c.NCGR", id, face + 1, gender == 0 ? 'm' : 'f');
        mFaces[i].mChars.Load(path);
        sprintf(path, "%s", data_020c4d54[color]);
        mFaces[i].mPalette.Load(path);
        sprintf(path, "sis%4x_%d_%c.NCER", id, face + 1, gender == 0 ? 'm' : 'f');
        mFaces[i].mCells.Load(path);
        sprintf(path, "sis%4x_%d_%c.NANR", id, face + 1, gender == 0 ? 'm' : 'f');
        mFaces[i].mAnimations.Load(path);
        mFaces[i].mLoaded = true;
    }
    mUpdateFaces = deferred;
}

void cMainGuildDone::UploadFaces() {
    for (u32 i = 0; i < mFaceCount; ++i) {
        if (mFaces[i].mLoaded) {
            LoadObjChars(MenuManager::GetInstance()->GetMainObj(), &mFaceChars[i], &mFaces[i].mChars);
            LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mFacePalettes[i], &mFaces[i].mPalette);
        }
    }
}

void cMainGuildDone::FreeFaces() {
    for (u32 i = 0; i < mFaceCount; ++i) {
        if (mFaceChars[i].IsAllocated()) {
            MenuManager::GetInstance()->GetMainObj()->FreeChars(&mFaceChars[i]);
            MenuManager::GetInstance()->GetMainObjPalette()->FreePalette(&mFacePalettes[i]);
        }
        if (mFaces[i].mLoaded) {
            mFaces[i].mChars.Free();
            mFaces[i].mPalette.Free();
            mFaces[i].mCells.Free();
            mFaces[i].mAnimations.Free();
            mFaces[i].mLoaded = false;
        }
    }
}
