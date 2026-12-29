#include "Menu/GuildMenu.hpp"

#include <stdio.h>

#include "053_FieldMenu/cFieldMenu.hpp"
#include "Character/cChrParam.hpp"
#include "Graphics/FadeManager.hpp"
#include "Item/Inventory.hpp"
#include "Menu/MenuFace.hpp"
#include "Menu/MenuSave.hpp"
#include "Script/CAdvManager.hpp"
#include "Script/CAdvScript.hpp"
#include "Script/CFlag.hpp"
#include "System/Memory.hpp"
#include <string.h>

extern "C" void func_0207b974();

static GuildButton sButtons[] = {{64, 144, 48, 24}, {144, 144, 48, 24}};
static GuildCell sCells[]     = {{20, 216, 40}, {7, 64, 144}, {7, 144, 144}};

class cMainGuildConfirm : public cFieldMenuMode {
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

    /* 01AC */ cMessage mMessage;
    /* 01D4 */ cBuffer mMessageBuffer;
    /* 01E0 */ u8 mUnk_1E0;
    /* 01E4 */ cNtrPltRamBlk mTextPalette;
    /* 0204 */ cNtrBgChrVrmBlk mTextChars;
    /* 0228 */ u8 mText[32 * 24 * 32];
    /* 6228 */ cNtrObjChrVrmBlk mFaceChars[3];
    /* 6294 */ cNtrPltRamBlk mFacePalettes[3];
    /* 62F4 */ Face mFaces[3];
    /* 6420 */ u8 mFaceCount;
    /* 6421 */ u8 mPressed;
    /* 6424 */ const char *mUnk_6424;
    /* 6428 */ s32 mUnk_6428;
    /* 642C */ u8 mUnk_642C;
    /* 642D */ u8 mUnk_642D;
    /* 6430 */ s32 mQuestName;
    /* 6434 */ s32 mBaseLevel;
    /* 6438 */ s32 mJobLevel;
    /* 643C */ s32 mMaxHp;
    /* 6440 */ s32 mMaxSp;
    /* 6444 */ s32 mHours;
    /* 6448 */ s32 mMinutes;
    /* 644C */ s32 mPrompt;
    /* 6450 */ SaveData *mSaves[2];
    /* 6458 */ SaveManager::Result mResults[2];
    /* 6460 */ cUnit mUnit;
    /* 6698 */

    cMainGuildConfirm();
    virtual ~cMainGuildConfirm();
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
    void LoadFaces();
    void UploadFaces();
    void FreeFaces();
    void DrawText();
    void DrawButtons();
    void LoadPalette(cNtrPltRamBlk *block, const char *path);
    void ClearText();
    bool Hit(MenuTouch touch, GuildButton button);

    void ReadSlot(u32 slot, s32 request) {
        data_020ddb30->mSaveData = mSaves[slot];
        SaveManager::GetInstance()->Start(request);
        while (SaveManager::GetInstance()->mOperation != SaveManager::IDLE) {
            SaveManager::GetInstance()->Update();
        }
        mResults[slot] = SaveManager::GetInstance()->mResult;
    }
};

cMainGuildConfirm::cMainGuildConfirm() :
    mMessage(24 * data_020ddb30->GetTextCapacityMultiplier()),
    mMessageBuffer(0),
    mFaceCount(0),
    mPressed(0),
    mUnk_6424(0),
    mUnk_6428(0),
    mUnk_642C(0),
    mUnk_642D(0),
    mQuestName(0),
    mBaseLevel(0),
    mJobLevel(0),
    mMaxHp(0),
    mMaxSp(0),
    mHours(0),
    mMinutes(0),
    mPrompt(-1) {
    mMenuId                                     = 25;
    mNextMenuId                                 = 25;
    mState                                      = 0;
    MenuManager::GetInstance()->mShowCharacters = true;
}

cMainGuildConfirm::~cMainGuildConfirm() {
    this->vfunc_1C();
}

void cMainGuildConfirm::vfunc_08() {
    if (mState != 0) {
        return;
    }
    this->InitGraphics();
    this->vfunc_0C();
    this->vfunc_10();
    s32 job;
    UnitStats stats, saved;
    CharacterAppearance appearance;
    StatModifiers mods, rates;
    EquipmentSet set;
    switch (MenuManager::GetInstance()->GetMode()) {
        case 10: {
            s32 index                = MenuManager::GetInstance()->mItemId;
            cQuestInfo::Quest *quest = cQuestInfo::GetInstance()->GetQuest(index % 6);
            s32 first                = MenuManager::GetInstance()->mQuestView == 0 ? 0 : 85;
            mQuestName               = first + (quest->mId - 1);
            break;
        }
        case 12:
            if (MenuManager::GetInstance()->mQuestView == 0) {
                mQuestName = 0;
            } else {
                mQuestName = cGuildManager::GetInstance()->mQuestId + 84;
            }
            MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
            break;
        case 24: {
            MenuManager *selection = MenuManager::GetInstance();
            u8 slot                = selection->GetCharacterSlot();
            cGuildManager *guild   = cGuildManager::GetInstance();
            appearance             = guild->mRecruits[guild->mOrder[slot]].mAppearance;
            selection              = MenuManager::GetInstance();
            slot                   = selection->GetCharacterSlot();
            guild                  = cGuildManager::GetInstance();
            const UnitStats *base  = &guild->mRecruits[guild->mOrder[slot]].mStats;
            stats                  = *base;
            job                    = appearance.mJob % 17;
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
        case 18:
        case 37: {
            MenuManager *selection = MenuManager::GetInstance();
            u8 slot                = selection->GetCharacterSlot();
            stats                  = data_020ddb30->GetUnit(slot)->mStats;
            selection              = MenuManager::GetInstance();
            slot                   = selection->GetCharacterSlot();
            appearance             = data_020ddb30->GetUnit(slot)->mAppearance;
            job                    = appearance.mJob % 17;
            memset(&mods, 0, sizeof(mods));
            MI_CpuFill16(&rates, 100, sizeof(rates));
            for (s32 i = 0; i < 8; i++) {
                MenuManager *menu = MenuManager::GetInstance();
                Inventory *inv    = Inventory::GetInstance();
                set.mItems[i]     = *inv->GetEquippedData(menu->GetCharacterSlot(), i);
            }
            MenuManager *menu = MenuManager::GetInstance();
            Inventory *inv    = Inventory::GetInstance();
            inv->func_02094860(menu->GetCharacterSlot(), NULL);
            cChrParam::GetInstance()->func_0205cffc(&mods, job, stats.mJobLevel);
            menu              = MenuManager::GetInstance();
            cChrParam *params = cChrParam::GetInstance();
            params->func_0205d328(&mods, menu->GetCharacterSlot(), 0);
            menu   = MenuManager::GetInstance();
            params = cChrParam::GetInstance();
            params->func_0205d954(&rates, menu->GetCharacterSlot(), 0);
            cChrParam::GetInstance()->func_0205ccdc(&stats, &mods, &rates, job, set.mItems[1].mType, set.mItems[0].mType,
                                                    appearance.mUnk_20 == 4, false);

            mMaxHp     = stats.mMaxHp;
            mMaxSp     = stats.mMaxSp;
            mBaseLevel = stats.mBaseLevel;
            mJobLevel  = stats.mJobLevel;
            mFaceCount = 1;
            break;
        }
        case 28:
        case 29: {
            u32 slot = MenuManager::GetInstance()->mItemId;
            if (mResults[slot] == SaveManager::SUCCESS) {
                StatModifiers bonuses;
                MenuManager *menu = MenuManager::GetInstance();
                menu->func_02062c38(mSaves[slot], &saved, &bonuses);
                memcpy(&mUnit, mSaves[slot]->GetUnit(0), sizeof(cUnit));
                mUnit.mStats  = saved;
                mUnit.mUnk_84 = bonuses;
            }
            const UnitStats *base = &mUnit.mStats;
            stats                 = *base;

            mMaxHp      = stats.mMaxHp;
            mMaxSp      = stats.mMaxSp;
            mBaseLevel  = stats.mBaseLevel;
            mJobLevel   = stats.mJobLevel;
            s32 minutes = mSaves[slot]->mFrameCount / 3600;
            s32 hours   = minutes / 60;
            minutes %= 60;
            if (hours > 999) {
                hours   = 999;
                minutes = 59;
            }
            mHours     = hours;
            mMinutes   = minutes;
            mFaceCount = 3;
            if (MenuManager::GetInstance()->GetMode() == 28) {
                mPrompt = 373;
            } else {
                mPrompt = 374;
            }
            MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
            cFieldMenu *field = dynamic_cast<cFieldMenu *>(MenuManager::GetInstance()->GetSubMenu());
            if (mResults[slot] == SaveManager::SUCCESS) {
                if (field) {
                    field->mShowParty = true;
                }
            } else if (field) {
                field->mShowParty = false;
            }
            break;
        }
    }
    for (u32 i = 0; i < mFaceCount; ++i) {
        MenuManager::GetInstance()->GetMainObj()->AllocateTiles(&mFaceChars[i], 16, 0);
        MenuManager::GetInstance()->GetMainObjPalette()->AllocatePalettes(&mFacePalettes[i], 1);
    }
    this->LoadFaces();
    mPressed = 2;
    mState   = 6;
}

void cMainGuildConfirm::InitGraphics() {
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_2D);
    MenuManager::GetInstance()->GetMainBg()->Init(GX_VRAM_BG_128_D, GX_BGMODE_0, false);
    GX_SetVisibleWnd(GX_WNDMASK_NONE);
    GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
    GX_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
    G2_SetBG0Priority(3);
    G2_BG0Mosaic(FALSE);
    G2_SetBG0Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0000, GX_BG_CHARBASE_0x14000,
                     GX_BG_EXTPLTT_23);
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

void cMainGuildConfirm::vfunc_0C() {
    mSaves[0] = new(0, NULL, 0) SaveData;
    mSaves[1] = new(0, NULL, 0) SaveData;
    memset(mSaves[0], 0, sizeof(SaveData));
    memset(mSaves[1], 0, sizeof(SaveData));
    this->ReadSlot(0, 3);
    this->ReadSlot(1, 5);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg0, 0, 0, 24, 0, 0, 5, 0);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 4, 1);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 0, 4, 2);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 0, 3);
    MI_CpuClearFast(mText, sizeof(mText));
}

void cMainGuildConfirm::vfunc_10() {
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
    cFile::ChangeDir(data_020ddb30->Get2DPath("/down_menu/bg"));
    cBuffer buffer(0);
    char path[64];
    {
        if (MenuManager::GetInstance()->GetMode() == 10 || MenuManager::GetInstance()->GetMode() == 12) {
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
        case 10:
        case 12:
            sprintf(path, "sis150b_shih_bg1_nsc.bin");
            break;
        case 18:
        case 24:
        case 37:
            sprintf(path, "sis1808_meda_bg1_nsc.bin");
            break;
        case 28:
        case 29:
        case 32: {
            s32 index = MenuManager::GetInstance()->mItemId;
            if (mResults[index] != SaveManager::SUCCESS) {
                index += 2;
            }
            sprintf(path, "sis152b_sak%d_bg1_nsc.bin", index + 1);
            break;
        }
    }
    {
        buffer.Load(path);
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg1, mBgChars, mBgPalette, 1, false);
    }
    if (MenuManager::GetInstance()->GetMode() == 18 || MenuManager::GetInstance()->GetMode() == 24 ||
        MenuManager::GetInstance()->GetMode() == 37) {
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
        mUnk_1E0 = 0;
        this->ResetText();
        mMessage.mLineSpacing = 4;
    }
    InitTextMap(mBg3, mTextChars, mTextPalette, 3);
}

void cMainGuildConfirm::vfunc_18() {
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
    if (MenuManager::GetInstance()->GetMode() == 18 || MenuManager::GetInstance()->GetMode() == 24 ||
        MenuManager::GetInstance()->GetMode() == 37 || MenuManager::GetInstance()->GetMode() == 28 ||
        MenuManager::GetInstance()->GetMode() == 29 || MenuManager::GetInstance()->GetMode() == 32) {
        this->FreeFaces();
    }
    MenuManager::GetInstance()->GetMainObj()->FreeChars(&mObjChars);
    MenuManager::GetInstance()->GetMainObjPalette()->FreePalette(&mObjPalette);
    MenuManager::GetInstance()->GetMainBg()->FreeChars(&mBgChars);
    MenuManager::GetInstance()->GetMainBg()->FreeChars(&mBg2Chars);
    MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mBgPalette);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg0);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg1);
    if (MenuManager::GetInstance()->GetMode() == 18 || MenuManager::GetInstance()->GetMode() == 24 ||
        MenuManager::GetInstance()->GetMode() == 37) {
        MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg2);
    }
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg3);
}

void cMainGuildConfirm::vfunc_1C() {
    this->vfunc_18();
    // The game pairs scalar new with array delete for the two save images.
    if (mSaves[0]) {
        delete[] mSaves[0];
        mSaves[0] = NULL;
    }
    if (mSaves[1]) {
        delete[] mSaves[1];
        mSaves[1] = NULL;
    }
}

void cMainGuildConfirm::vfunc_20(s32 arg) {
    if (mState == 5 || mState == 6) {
        MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
        MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
    }
}

u8 cMainGuildConfirm::vfunc_5C(MenuTouch *touch, u8 result) {

    if ((MenuManager::GetInstance()->GetMode() == 28 || MenuManager::GetInstance()->GetMode() == 29) &&
        mResults[MenuManager::GetInstance()->mItemId] == SaveManager::NO_RESPONSE) {
        if (FadeManager::GetInstance()->mFading) {
            return 0;
        }
        func_0207b974();
    }
    u32 button = 2;
    for (u32 i = 0; i < 2; ++i) {
        if (this->Hit(*touch, sButtons[i])) {
            button = i;
            break;
        }
    }
    if (button == 2) {
        if (mPressed != 2) {
            mPressed = 2;
        }
    } else {
        switch (button) {
            case 0:
                if (touch->flags == MenuTouch::Down) {
                    mPressed = 0;
                } else if (touch->flags == MenuTouch::Released && mPressed == 0) {
                    MenuManager::GetInstance()->mUnk_E9C                   = 8;
                    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 26;
                    MenuManager::GetInstance()->GetMainMenu()->vfunc_48();
                    switch (MenuManager::GetInstance()->GetMode()) {
                        case 10: {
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
                                MenuManager::GetInstance()->func_0206170c(11);
                            }
                            break;
                        }
                        case 12:
                            MenuManager::GetInstance()->func_0206170c(13);
                            break;
                        case 18:
                            MenuManager::GetInstance()->func_0206170c(19);
                            break;
                        case 24:
                            MenuManager::GetInstance()->func_0206170c(25);
                            break;
                        case 37:
                            MenuManager::GetInstance()->func_0206170c(38);
                            break;
                        case 28:
                            MenuManager::GetInstance()->func_0206170c(30);
                            break;
                        case 29:
                            MenuManager::GetInstance()->func_0206170c(31);
                            break;
                        case 32:
                            break;
                    }
                    data_020ddbd8->PlaySound(0);
                }
                break;
            case 1:
                if (touch->flags == MenuTouch::Down) {
                    mPressed = 1;
                } else if (touch->flags == MenuTouch::Released && mPressed == 1) {
                    MenuManager::GetInstance()->mUnk_E9C = 8;
                    switch (MenuManager::GetInstance()->GetMode()) {
                        case 10:
                        case 12:
                            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 22;
                            MenuManager::GetInstance()->GetMainMenu()->vfunc_48();
                            MenuManager::GetInstance()->func_0206170c(9);
                            break;
                        case 18:
                            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 23;
                            MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
                            MenuManager::GetInstance()->func_0206170c(14);
                            break;
                        case 24:
                            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 23;
                            MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
                            MenuManager::GetInstance()->func_0206170c(20);
                            break;
                        case 37:
                            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 23;
                            MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
                            MenuManager::GetInstance()->func_0206170c(33);
                            break;
                        case 28:
                        case 29:
                            if (MenuManager::GetInstance()->mReturnMenuId != 255 &&
                                MenuManager::GetInstance()->mReturnMenuId != 39 &&
                                MenuManager::GetInstance()->mReturnMenuId != 51) {
                                s32 next = MenuManager::GetInstance()->mReturnMenuId;
                                MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = next;
                                MenuManager::GetInstance()->mReturnMenuId              = 255;
                                MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
                                MenuManager::GetInstance()->func_0206170c(0);
                            } else if (MenuManager::GetInstance()->mReturnMenuId == 51) {
                                MenuManager::GetInstance()->mReturnMenuId = 255;
                                ReturnToFieldMenu(8);
                                MenuManager::GetInstance()->func_0206170c(0);
                                data_020ddb30->mUnk_14 = 0;
                                data_020ddb30->mFlags->Set(91);
                            } else {
                                MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 28;
                                MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
                                MenuManager::GetInstance()->func_0206170c(27);
                            }
                            Inventory::GetInstance()->func_02094860(0, NULL);
                            break;
                    }
                    data_020ddbd8->PlaySound(1);
                }
                break;
        }
    }
    return result;
}
s32 cMainGuildConfirm::vfunc_2C(fx32 step) {
    return this->UpdateFieldMenu(25);
}

s32 cMainGuildConfirm::vfunc_30() {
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

void cMainGuildConfirm::DrawText() {
    char text[16] = {};
    bool save     = false;
    switch (MenuManager::GetInstance()->GetMode()) {
        case 24: {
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
            labels->SetMenuMessage(472);
            labels = MenuManager::GetInstance();
            this->DrawMessage(mText, 32, 1, &labels->mMenuMessage, false, 32, 92, 0, 0);
            break;
        }
        case 18: {
            MenuManager::GetInstance()->SetMenuMessage(414);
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
            MenuManager::GetInstance()->SetMenuMessage(469);
            this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 32, 92, 0, 0);
            MenuManager::GetInstance()->SetMenuMessage(470);
            this->DrawMessage(mText, 32, 12, &MenuManager::GetInstance()->mMenuMessage, false, 32, 124, 0, 0);
            break;
        }
        case 37: {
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
                MenuManager::GetInstance()->SetMenuMessage(job + 385);
                this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 32, 92, 0, 0);
                MenuManager::GetInstance()->SetMenuMessage(393);
                this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 32, 108, 0, 0);
            }
            break;
        }
        case 28:
        case 32: {
            save                = true;
            MenuManager *labels = MenuManager::GetInstance();
            labels->SetMenuMessage(96);
            labels = MenuManager::GetInstance();
            this->DrawMessage(mText, 32, 1, &labels->mMenuMessage, false, 10, 2, 0, 0);

            u32 slot = MenuManager::GetInstance()->mItemId;
            if (mResults[slot] == SaveManager::SUCCESS) {
                CharacterAppearance appearance = mUnit.GetAppearance();
                UnitStats stats                = mUnit.GetStats();
                mMessage.Format(mUnit.mName);
                this->DrawMessage(mText, 32, 1, &mMessage, false, 144, 44, 0, 0);

                labels = MenuManager::GetInstance();
                labels->SetJobMessage(appearance.mJob % 17);
                labels = MenuManager::GetInstance();
                this->DrawMessage(mText, 32, 1, &labels->mJobMessage, false, 144, 59, 0, 0);
                sprintf(text, "TIME %3d:%02d", mHours, mMinutes);
                this->DrawString(mText, 32, 1, text, 32, 79, 1, 0);
                sprintf(text, "Lv %2d/%2d", stats.mBaseLevel, stats.mJobLevel);
                this->DrawString(mText, 32, 1, text, 147, 79, 1, 8);
                if (mPrompt != -1) {
                    MenuManager *messages = MenuManager::GetInstance();
                    messages->SetMenuMessage(mPrompt);
                    labels = MenuManager::GetInstance();
                    this->DrawMessage(mText, 32, 1, &labels->mMenuMessage, false, 32, 108, 0, 0);
                }
            } else if (mResults[slot] == SaveManager::INVALID) {
                labels = MenuManager::GetInstance();
                labels->SetMenuMessage(382);
                labels = MenuManager::GetInstance();
                this->DrawMessage(mText, 32, 1, &labels->mMenuMessage, false, 32, 58, 0, 0);
                if (mPrompt != -1) {
                    MenuManager *messages = MenuManager::GetInstance();
                    messages->SetMenuMessage(mPrompt);
                    labels = MenuManager::GetInstance();
                    this->DrawMessage(mText, 32, 1, &labels->mMenuMessage, false, 32, 104, 0, 0);
                }
            } else if (mResults[slot] == SaveManager::NO_RESPONSE) {
                labels = MenuManager::GetInstance();
                labels->SetMenuMessage(379);
                labels = MenuManager::GetInstance();
                this->DrawMessage(mText, 32, 1, &labels->mMenuMessage, false, 32, 104, 0, 0);
            }
            break;
        }
        case 29:
            save = true;
            if (mResults[MenuManager::GetInstance()->mItemId] == SaveManager::NO_RESPONSE) {
                MenuManager::GetInstance()->SetMenuMessage(379);
                this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 32, 104, 0, 0);
            } else {
                MenuManager::GetInstance()->SetMenuMessage(65);
                this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);
                MenuManager::GetInstance()->SetMenuMessage(381);
                this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 32, 58, 0, 0);
                if (mPrompt != -1) {
                    MenuManager *messages = MenuManager::GetInstance();
                    messages->SetMenuMessage(mPrompt);
                    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 32, 108, 0, 0);
                }
            }
            break;
        case 10:
        case 12:
            MenuManager::GetInstance()->SetMenuMessage(102);
            this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);
            mMessage.SetMessage(mQuestName);
            this->DrawMessage(mText, 32, 1, &mMessage, false, 29, 43, 0, 0);
            break;
        default:
            MenuManager::GetInstance()->SetMenuMessage(65);
            this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);
            mMessage.Format(mUnk_6424);
            this->DrawMessage(mText, 32, 1, &mMessage, false, 29, 43, 0, 0);
            break;
    }
    if (MenuManager::GetInstance()->GetMode() == 10) {
        MenuManager::GetInstance()->SetMenuMessage(50);
        this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 26, 66, 0, 0);
    } else if (MenuManager::GetInstance()->GetMode() == 12) {
        MenuManager::GetInstance()->SetMenuMessage(52);
        this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 26, 66, 0, 0);
    }
    if ((save && mResults[MenuManager::GetInstance()->mItemId] != SaveManager::NO_RESPONSE) || !save) {
        s32 spacing = 24, x = 0;
        if (data_020ddb30->mLanguage == 1) {
            spacing = 0;
            x       = 8;
        }
        // Fake match: without the two reassignments, both offsets are sign-extended after SetMenuMessage.
        s16 offset = mPressed == 0 ? 1 : 0;
        offset     = (s16) offset;
        MenuManager::GetInstance()->SetMenuMessage(134);
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 70 + x, 150 + offset, 0, spacing);

        x = 0;
        if (data_020ddb30->mLanguage == 1) {
            x = 12;
        }
        offset = mPressed == 1 ? 1 : 0;
        offset = (s16) offset;
        MenuManager::GetInstance()->SetMenuMessage(135);
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 150 + x, 150 + offset, 0, 0);
    }
}

void cMainGuildConfirm::DrawButtons() {
    bool save = false;
    MenuManager::GetInstance()->GetMainOam()->Clear();
    switch (MenuManager::GetInstance()->GetMode()) {
        case 18:
        case 24:
        case 37:
            if (mFaces[0].mLoaded) {
                u8 palette = mFacePalettes[0].mFirstPalette;
                u16 tile   = mFaceChars[0].mTileOffset;
                MenuManager::GetInstance()->GetMainOam()->DrawCell(&mFaces[0].mCells, &mFaces[0].mAnimations, 23, 41, tile,
                                                                   palette, 1, 0, 0);
            }
            break;
        case 28:
            save = true;
            for (u32 i = 0; i < mFaceCount; ++i) {
                if (mFaces[i].mLoaded) {
                    u8 palette = mFacePalettes[i].mFirstPalette;
                    u16 tile   = mFaceChars[i].mTileOffset;
                    MenuManager::GetInstance()->GetMainOam()->DrawCell(&mFaces[i].mCells, &mFaces[i].mAnimations,
                                                                       28 + 32 * (i % 3), 44 + 72 * (i / 3), tile, palette, 1,
                                                                       0, 0);
                }
            }
            break;
        case 29:
            save = true;
            break;
    }
    if ((save && mResults[MenuManager::GetInstance()->mItemId] != SaveManager::NO_RESPONSE) || !save) {
        {
            s32 offset = (s16) (mPressed == 0 ? 1 : 0);
            u8 palette = mObjPalette.mFirstPalette;
            u16 tile   = mObjChars.mTileOffset;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, sCells[1].x, sCells[1].y + offset, tile,
                                                               palette, 1, sCells[1].sequence + offset, 0);
        }
        {
            s32 offset = (s16) (mPressed == 1 ? 1 : 0);
            u8 palette = mObjPalette.mFirstPalette;
            u16 tile   = mObjChars.mTileOffset;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, sCells[2].x, sCells[2].y + offset, tile,
                                                               palette, 1, sCells[2].sequence + offset, 0);
        }
    }
}

void cMainGuildConfirm::LoadPalette(cNtrPltRamBlk *block, const char *path) {
    LoadMainPalette(block, path);
}

void cMainGuildConfirm::ClearText() {
    MI_CpuClearFast(mText, sizeof(mText));
}

void cMainGuildConfirm::LoadFaces() {
    cFile::ChangeDir(data_020ddb30->Get2DPath("/up_menu/face"));
    this->FreeFaces();
    for (u32 i = 0; i < mFaceCount; ++i) {

        char path[512] = {};
        CharacterAppearance appearance;
        switch (MenuManager::GetInstance()->GetMode()) {
            case 24: {
                u8 slot              = MenuManager::GetInstance()->GetCharacterSlot();
                cGuildManager *guild = cGuildManager::GetInstance();
                appearance           = guild->mRecruits[guild->mOrder[slot]].mAppearance;
                break;
            }
            case 18:
            case 37: {
                u8 slot    = MenuManager::GetInstance()->GetCharacterSlot();
                appearance = data_020ddb30->GetUnit(slot)->mAppearance;
                break;
            }
            case 28:
            case 29: {
                if (mResults[MenuManager::GetInstance()->mItemId] != SaveManager::SUCCESS) {
                    return;
                }
                SaveData *save = mSaves[MenuManager::GetInstance()->mItemId];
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
    this->UploadFaces();
}

void cMainGuildConfirm::UploadFaces() {
    for (u32 i = 0; i < mFaceCount; ++i) {
        if (mFaces[i].mLoaded) {
            LoadObjChars(MenuManager::GetInstance()->GetMainObj(), &mFaceChars[i], &mFaces[i].mChars);
            LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mFacePalettes[i], &mFaces[i].mPalette);
        }
    }
}

void cMainGuildConfirm::FreeFaces() {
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

bool cMainGuildConfirm::Hit(MenuTouch touch, GuildButton button) {
    return HitGuildButton(touch, button);
}
