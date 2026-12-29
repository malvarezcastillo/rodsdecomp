#include "Guild/cGuildManager.hpp"
#include "Item/cItemDatabase.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Menu/cFieldMenuMode.hpp"
#include "Script/CFlag.hpp"

#include <string.h>

// The game stores these strings as UTF-8. Escape them to bypass Shift JIS conversion.
static char sDigitEn9[]    = "9";
static char sDigitJa9[]    = "\xef\xbc\x99";
static char sDigitJa6[]    = "\xef\xbc\x96";
static char sDigitJa0[]    = "\xef\xbc\x90";
static char sDigitJa8[]    = "\xef\xbc\x98";
static char sDigitJa3[]    = "\xef\xbc\x93";
static char sDigitJa7[]    = "\xef\xbc\x97";
static char sDigitJa1[]    = "\xef\xbc\x91";
static char sDigitJa2[]    = "\xef\xbc\x92";
static char sDigitJa5[]    = "\xef\xbc\x95";
static char sDigitJa4[]    = "\xef\xbc\x94";
static s16 sRewardStride   = 8;
static char sDigitEn5[]    = "5";
static char sDigitEn8[]    = "8";
static char sDigitEn2[]    = "2";
static char sDigitEn1[]    = "1";
static char sDigitEn6[]    = "6";
static char sDigitEn0[]    = "0";
static char sDigitEn3[]    = "3";
static char sDigitEn7[]    = "7";
static char sDigitEn4[]    = "4";
static char sCardCountJa[] = "%s%s\xe6\x9e\x9a";
static char sItemJa[]      = "%s";
static char sZenyKo[]      = "%s\xe3\x82\xbc\xe3\x83\x8b\xe3\x83\xbc";
static char sJobExpJa[]    = "\xef\xbc\xaa\xef\xbd\x8f\xef\xbd\x82\xe7\xb5\x8c\xe9\xa8\x93\xe5\x80\xa4";
static char sItemCountKo[] = "%s%s\xe5\x80\x8b";
static char sSecretJa[]    = "\xe7\xa7\x98\xe5\xaf\x86\xe3\x81\xae\xe6\x8a\x9c\xe3\x81\x91\xe9\x81\x93";
static char sShamanJa[] =
    "\xe3\x82\xb7\xe3\x83\xa3\xe3\x83\xbc\xe3\x83\x9e\xe3\x83\xb3\xe3\x81\xb8\xe3\x81\xae\xe8\xbb\xa2\xe8\x81\xb7";
static char sDarkKnightJa[] =
    "\xe3\x83\x80\xe3\x83\xbc\xe3\x82\xaf\xe3\x83\x8a\xe3\x82\xa4\xe3\x83\x88\xe3\x81\xb8\xe3\x81\xae\xe8\xbb\xa2\xe8\x81\xb7";
static char sCardCountEn[]  = "%s%s";
static char sItemEn[]       = "%s";
static char sZenyEn[]       = "%s zenies";
static char sJobExpEn[]     = "Job Experience";
static char sItemCountEn[]  = "%s%s";
static char sSecretEn[]     = "Secret Pathway";
static char sShamanEn[]     = "Becoming a Shaman";
static char sDarkKnightEn[] = "Becoming a Dark Knight";
static char sCardCountKo[]  = "%s%s\xe6\x9e\x9a";
static char sItemKo[]       = "%s";
static char sZenyJa[]       = "%s\xe3\x82\xbc\xe3\x83\x8b\xe3\x83\xbc";
static char sJobExpKo[]     = "\xef\xbc\xaa\xef\xbd\x8f\xef\xbd\x82\xe7\xb5\x8c\xe9\xa8\x93\xe5\x80\xa4";
static char sItemCountJa[]  = "%s%s\xe5\x80\x8b";
static char sSecretKo[]     = "\xe7\xa7\x98\xe5\xaf\x86\xe3\x81\xae\xe6\x8a\x9c\xe3\x81\x91\xe9\x81\x93";
static char sShamanKo[] =
    "\xe3\x82\xb7\xe3\x83\xa3\xe3\x83\xbc\xe3\x83\x9e\xe3\x83\xb3\xe3\x81\xb8\xe3\x81\xae\xe8\xbb\xa2\xe8\x81\xb7";
static char sDarkKnightKo[] =
    "\xe3\x83\x80\xe3\x83\xbc\xe3\x82\xaf\xe3\x83\x8a\xe3\x82\xa4\xe3\x83\x88\xe3\x81\xb8\xe3\x81\xae\xe8\xbb\xa2\xe8\x81\xb7";
static const char *sDigits[]  = {sDigitJa0, sDigitJa1, sDigitJa2, sDigitJa3, sDigitJa4, sDigitJa5, sDigitJa6,
                                 sDigitJa7, sDigitJa8, sDigitJa9, sDigitEn0, sDigitEn1, sDigitEn2, sDigitEn3,
                                 sDigitEn4, sDigitEn5, sDigitEn6, sDigitEn7, sDigitEn8, sDigitEn9, NULL};
static const char *sRewards[] = {sItemCountJa, sItemJa, sZenyJa, sJobExpJa, sCardCountJa, sSecretJa, sShamanJa, sDarkKnightJa,
                                 sItemCountEn, sItemEn, sZenyEn, sJobExpEn, sCardCountEn, sSecretEn, sShamanEn, sDarkKnightEn,
                                 sItemCountKo, sItemKo, sZenyKo, sJobExpKo, sCardCountKo, sSecretKo, sShamanKo, sDarkKnightKo,
                                 NULL};

class cFieldQuest : public cFieldMenuMode {
public:
    /* 0020 */ cFieldQuest *mSelf;
    /* 0024 */ cNtrObjChrVrmBlk mObjChars;
    /* 0048 */ cNtrPltRamBlk mObjPalette;
    /* 0068 */ MenuCells mCells;
    /* 0080 */ MenuAnimations mAnimations;
    /* 0098 */ cNtrBgChrVrmBlk mBgChars;
    /* 00BC */ cNtrPltRamBlk mBgPalette;
    /* 00DC */ cNtrBgScrVrmBlk mBg0;
    /* 0108 */ cNtrBgScrVrmBlk mBg1;
    /* 0134 */ cNtrBgScrVrmBlk mBg2;
    /* 0160 */ cNtrBgChrVrmBlk mBlankTile;
    /* 0184 */ cNtrBgChrVrmBlk mTextChars;
    /* 01A8 */ cNtrPltRamBlk mTextPalette;
    /* 01C8 */ u8 mText[32 * 24 * 32];
    /* 61C8 */ cMessage mName;
    /* 61F0 */ cBuffer mNameBuffer;
    /* 61FC */ cMessage mCondition;
    /* 6224 */ cBuffer mConditionBuffer;
    /* 6230 */ cMessage mClient;
    /* 6258 */ cBuffer mClientBuffer;
    /* 6264 */ cMessage mInfo;
    /* 628C */ cBuffer mInfoBuffer;
    /* 6298 */ char mNumber[64];
    /* 62D8 */

    cFieldQuest();
    virtual ~cFieldQuest();
    virtual void Init();
    virtual void AllocateScreens();
    virtual void LoadGraphics();
    virtual void FreeGraphics();
    virtual void Release();
    virtual void VBlank(s32 arg);
    virtual s32 Update(fx32 step);
    virtual s32 Draw();

    void InitGraphics();
    void LoadPalette(cNtrPltRamBlk *block, const char *path);
    void func_ov056_0215b4a8();
    void DrawText();
    void ClearText();
    void FormatNumber(s16 value);
};

cFieldQuest::cFieldQuest() :
    mName(24 * data_020ddb30->GetTextCapacityMultiplier()),
    mNameBuffer(0),
    mCondition(24 * data_020ddb30->GetTextCapacityMultiplier()),
    mConditionBuffer(0),
    mClient(24 * data_020ddb30->GetTextCapacityMultiplier()),
    mClientBuffer(0),
    mInfo(80 * data_020ddb30->GetTextCapacityMultiplier()),
    mInfoBuffer(0) {
    mSelf       = this;
    mMenuId     = 4;
    mNextMenuId = 4;
    mState      = 0;
}

cFieldQuest::~cFieldQuest() {
    this->Release();
}

void cFieldQuest::InitGraphics() {
    GXS_SetGraphicsMode(GX_BGMODE_0);
    GXS_SetVisibleWnd(GX_WNDMASK_NONE);
    GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ);
    GXS_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
    G2S_SetBG0Priority(0);
    G2S_BG0Mosaic(FALSE);
    G2S_SetBG0Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0000, GX_BG_CHARBASE_0x00000,
                      GX_BG_EXTPLTT_01);
    G2S_SetBG1Priority(3);
    G2S_BG1Mosaic(FALSE);
    G2S_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0800, GX_BG_CHARBASE_0x08000,
                      GX_BG_EXTPLTT_23);
    G2S_SetBG2Priority(2);
    G2S_BG2Mosaic(FALSE);
    G2S_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x08000);
    G2S_BlendNone();
}

void cFieldQuest::AllocateScreens() {
    MenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mBg0, 0, 0, 24, 0, 0, 0, 0);
    MenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 2, 1);
    MenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 0, 2, 2);
    MI_CpuClearFast(mText, sizeof(mText));
    mRedraw = true;
}

void cFieldQuest::LoadGraphics() {
    MI_CpuClear8((void *) HW_DB_BG_PLTT, HW_DB_BG_PLTT_SIZE);
    MenuManager::GetInstance()->GetSubOam()->Clear();
    MI_CpuCopyFast(MenuManager::GetInstance()->GetSubOam()->mObjects, (void *) HW_DB_OAM, HW_DB_OAM_SIZE);
    MenuManager::GetInstance()->GetSubBg()->AllocateTiles(&mTextChars, 1, 32 * 24);
    {
        MenuCharacters file;
        file.Load(data_020ddb30->Get2DPath("/up_menu/cell/sis1501_gauge.NCGR"));
        LoadObjChars(MenuManager::GetInstance()->GetSubObj(), &mObjChars, &file);
    }
    {
        MenuPalette file;
        file.Load(data_020ddb30->Get2DPath("/up_menu/cell/sis1501_gauge.NCLR"));
        LoadObjPalette(MenuManager::GetInstance()->GetSubObjPalette(), &mObjPalette, &file);
    }
    mCells.Load(data_020ddb30->Get2DPath("/up_menu/cell/sis1501_gauge.NCER"));
    mAnimations.Load(data_020ddb30->Get2DPath("/up_menu/cell/sis1501_gauge.NANR"));
    cBuffer buffer(0);
    {
        buffer.Load(data_020ddb30->Get2DPath("/up_menu/bg/sis1500_menu_bg_ncl.bin"));
        cNcl file(buffer.mData);
        s32 size = file.GetSize();
        MenuManager::GetInstance()->GetSubBgPalette()->Allocate(&mBgPalette, size);
        MI_CpuCopyFast(file.GetColors(), mBgPalette.GetAddress(), size);
    }
    {
        buffer.Load(data_020ddb30->Get2DPath("/up_menu/bg/sis1500_menu_bg_ncg.bin"));
        cNcg file(buffer.mData);
        s32 size = file.GetSize();
        MenuManager::GetInstance()->GetSubBg()->AllocateChars(&mBgChars, 6, size);
        MI_CpuCopyFast(file.GetTiles(), mBgChars.GetAddress(), size);
    }
    {
        buffer.Load(data_020ddb30->Get2DPath("/up_menu/bg/sis1500_menu_bg2_nsc.bin"));
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg1, mBgChars, mBgPalette, 1);
    }
    {
        buffer.Load(data_020ddb30->Get2DPath("/up_menu/bg/sis1526_quka_bg1_nsc.bin"));
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg2, mBgChars, mBgPalette, 2);
    }
    this->LoadPalette(&mTextPalette, data_020ddb30->GetLocalizedPath("font.NCLR", 0));
    if (!mNameBuffer.mData) {
        mNameBuffer.LoadFile(data_020ddb30->GetLocalizedPath("msg_quest_name.msg", 0));
        mName.SetData(mNameBuffer.mData);
        this->ResetText();
        mName.mLineSpacing = 4;
    }
    if (!mConditionBuffer.mData) {
        mConditionBuffer.LoadFile(data_020ddb30->GetLocalizedPath("msg_quest_condition.msg", 0));
        mCondition.SetData(mConditionBuffer.mData);
        mCondition.mLineSpacing = 4;
    }
    if (!mClientBuffer.mData) {
        mClientBuffer.LoadFile(data_020ddb30->GetLocalizedPath("msg_quest_client.msg", 0));
        mClient.SetData(mClientBuffer.mData);
        mClient.mLineSpacing = 4;
    }
    if (!mInfoBuffer.mData) {
        mInfoBuffer.LoadFile(data_020ddb30->GetLocalizedPath("msg_quest_info.msg", 0));
        mInfo.SetData(mInfoBuffer.mData);
        mInfo.mLineSpacing = 4;
    }
    if (!mBlankTile.IsAllocated()) {
        MenuManager::GetInstance()->GetSubBg()->AllocateTiles(&mBlankTile, 1, 1);
    }
    InitTextTiles(mBg0, mBlankTile, mTextChars, mTextPalette);
}

void cFieldQuest::Init() {
    if (mState != 0) {
        return;
    }
    this->InitGraphics();
    this->AllocateScreens();
    this->LoadGraphics();
    mState = 6;
}

s32 cFieldQuest::Update(fx32 step) {
    return this->UpdateFieldMenu(4);
}

s32 cFieldQuest::Draw() {
    switch (mState) {
        case 8:
            return 1;
        case 4:
        case 5:
        case 6:
            if (mRedraw) {
                this->ClearText();
                this->DrawText();
                mRedraw = false;
            }
            this->func_ov056_0215b4a8();
            break;
    }
    return 0;
}

void cFieldQuest::LoadPalette(cNtrPltRamBlk *block, const char *path) {
    LoadSubPalette(block, path);
}

void cFieldQuest::func_ov056_0215b4a8() {}

void cFieldQuest::DrawText() {
    s32 index;
    bool visible;
    MenuManager *menu = MenuManager::GetInstance();
    GameData *data    = data_020ddb30;
    menu->SetMenuMessage(183);
    this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 24, 37, 0, 0);
    menu->SetMenuMessage(184);
    this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 24, 53, 0, 0);
    menu->SetMenuMessage(185);
    this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 24, 68, 0, 0);
    index = menu->mItemId;
    if (index == 255) {
        return;
    }
    if (MenuManager::GetInstance()->GetMode() == 12 || MenuManager::GetInstance()->GetMode() == 13) {
        index            = cGuildManager::GetInstance()->mQuestId;
        s16 list         = menu->mQuestView;
        cQuestInfo *info = cQuestInfo::GetInstance();
        info->Load(index / 6, list);
    }
    cQuestInfo::Quest *quest = cQuestInfo::GetInstance()->GetQuest(index % 6);
    visible                  = false;
    bool showReward          = false;
    s32 message              = 0;
    if (menu->mQuestView == 0) {
        if (quest->mMode == 2 || quest->mMode == 3 || quest->mMode == 8) {
            if (quest->mProgress && quest->mProgress <= data->mProgress) {
                visible    = true;
                showReward = true;
            }
        } else if (quest->mMode == 4 || quest->mMode == 5 || quest->mMode == 9) {
            if (quest->mFlags[1] && data->mFlags->Test(quest->mFlags[1])) {
                visible    = true;
                showReward = true;
            }
        } else {
            if (quest->mProgress <= data->mProgress && data->mFlags->Test(quest->mFlags[1])) {
                visible    = true;
                showReward = true;
            }
        }
        message = index;
    } else if (menu->mQuestView == 1) {
        if (quest->mFlags[0] && data->mFlags->Test(quest->mFlags[0])) {
            visible = true;
            if (quest->mFlags[3] && data->mFlags->Test(quest->mFlags[3])) {
                showReward = true;
            }
            if (quest->mId == cGuildManager::GetInstance()->mQuestId && data->mFlags->Test(GameData::FLAG_QUEST_CLEARED)) {
                showReward = true;
            }
        }
        message = quest->mId + 84;
    } else if (menu->mQuestView >= 2 && menu->mQuestView <= 6) {
        if (quest->mProgress && quest->mProgress <= data->mProgress) {
            if (quest->mBeforeClear == -1) {
                visible = true;
            } else if (data->mFlags->Test(quest->mBeforeClear)) {
                visible = true;
            }
            if (visible && quest->mFlags[3] && data->mFlags->Test(quest->mFlags[3])) {
                showReward = true;
            }
        }
        message = quest->mId + 84;
    }
    if (visible) {
        mName.SetMessage(message);
        this->DrawMessage(mText, 32, 1, &mName, false, 22, 18, 0, 0);
        if (quest->mType != -1) {
            mCondition.SetMessage(quest->mType);
            this->DrawMessage(mText, 32, 1, &mCondition, false, 78, 37, 0, 0);
        } else {
            menu->SetMenuMessage(58);
            this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 78, 37, 0, 0);
        }
        if (showReward) {
            if (quest->mPayMode == 0) {
                this->FormatNumber(quest->mPayValues[0]);
                mInfo.Format((sRewards + 2)[sRewardStride * data_020ddb30->mLanguage], mNumber);
                this->DrawMessage(mText, 32, 1, &mInfo, false, 78, 53, 0, 0);
            } else if (quest->mPayMode == 1) {
                ItemType type = (ItemType) quest->mPayValues[0];
                switch (type) {
                    case ITEM_CONSUMPTION:
                    case ITEM_SUNDRIES:
                    case ITEM_EVENT:
                        if (quest->mPayValues[2] > 0) {
                            this->FormatNumber(quest->mPayValues[2]);
                            ItemType type    = (ItemType) quest->mPayValues[0];
                            s32 id           = quest->mPayValues[1];
                            cItemBase *item  = cItemDatabase::GetInstance()->GetItem(type, id);
                            s32 lang         = data_020ddb30->mLanguage;
                            const char *name = item->GetName();
                            mInfo.Format(sRewards[sRewardStride * lang + 0], name, mNumber);
                        } else {
                            s32 id           = quest->mPayValues[1];
                            cItemBase *item  = cItemDatabase::GetInstance()->GetItem(type, id);
                            s32 lang         = data_020ddb30->mLanguage;
                            const char *name = item->GetName();
                            mInfo.Format((sRewards + 1)[sRewardStride * lang], name);
                        }
                        break;
                    case ITEM_CARD:
                        if (quest->mPayValues[2] > 0) {
                            this->FormatNumber(quest->mPayValues[2]);
                            ItemType type    = (ItemType) quest->mPayValues[0];
                            s32 id           = quest->mPayValues[1];
                            cItemBase *item  = cItemDatabase::GetInstance()->GetItem(type, id);
                            s32 lang         = data_020ddb30->mLanguage;
                            const char *name = item->GetName();
                            mInfo.Format((sRewards + 4)[sRewardStride * lang], name, mNumber);
                        } else {
                            s32 id           = quest->mPayValues[1];
                            cItemBase *item  = cItemDatabase::GetInstance()->GetItem(type, id);
                            s32 lang         = data_020ddb30->mLanguage;
                            const char *name = item->GetName();
                            mInfo.Format((sRewards + 1)[sRewardStride * lang], name);
                        }
                        break;
                    case ITEM_KNIFE:
                    case ITEM_1H_SWORD:
                    case ITEM_2H_SWORD:
                    case ITEM_1H_SPEAR:
                    case ITEM_2H_SPEAR:
                    case ITEM_1H_AX:
                    case ITEM_2H_AX:
                    case ITEM_CLUB:
                    case ITEM_ROD:
                    case ITEM_BOW:
                    case ITEM_KATAR:
                    case ITEM_BOOK:
                    case ITEM_ARROW:
                    case ITEM_SHIELD:
                    case ITEM_HELMET:
                    case ITEM_ARMOR:
                    case ITEM_CLOAK:
                    case ITEM_SHOES:
                    case ITEM_ACCESSORY: {
                        s32 id           = quest->mPayValues[1];
                        cItemBase *item  = cItemDatabase::GetInstance()->GetItem(type, id);
                        s32 lang         = data_020ddb30->mLanguage;
                        const char *name = item->GetName();
                        mInfo.Format((sRewards + 1)[sRewardStride * lang], name);
                        break;
                    }
                }
                this->DrawMessage(mText, 32, 1, &mInfo, false, 78, 53, 0, 0);
            } else if (quest->mPayMode == 2) {
                mInfo.Format((sRewards + 3)[sRewardStride * data_020ddb30->mLanguage]);
                this->DrawMessage(mText, 32, 1, &mInfo, false, 78, 53, 0, 0);
            } else if (quest->mPayMode == -1) {
                menu->SetMenuMessage(58);
                this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 78, 53, 0, 0);
            } else if (quest->mPayMode == 3) {
                menu->SetMenuMessage(59);
                this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 78, 53, 0, 0);
            } else if (quest->mPayMode == 4) {
                mInfo.Format((sRewards + 5)[sRewardStride * data_020ddb30->mLanguage]);
                this->DrawMessage(mText, 32, 1, &mInfo, false, 78, 53, 0, 0);
            } else if (quest->mPayMode == 5) {
                mInfo.Format((sRewards + 6)[sRewardStride * data_020ddb30->mLanguage]);
                this->DrawMessage(mText, 32, 1, &mInfo, false, 78, 53, 0, 0);
            } else if (quest->mPayMode == 6) {
                mInfo.Format((sRewards + 7)[sRewardStride * data_020ddb30->mLanguage]);
                this->DrawMessage(mText, 32, 1, &mInfo, false, 78, 53, 0, 0);
            } else if (quest->mPayMode == 7) {
                if (data->mFlags->Test(520)) {
                    this->FormatNumber(quest->mPayValues[0]);
                } else if (data->mFlags->Test(521)) {
                    this->FormatNumber(quest->mPayValues[1]);
                } else {
                    this->FormatNumber(quest->mPayValues[2]);
                }
                mInfo.Format((sRewards + 2)[sRewardStride * data_020ddb30->mLanguage], mNumber);
                this->DrawMessage(mText, 32, 1, &mInfo, false, 78, 53, 0, 0);
            }
        } else {
            menu->SetMenuMessage(59);
            this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 78, 53, 0, 0);
        }
        if (quest->mClient != -1) {
            if (quest->mClient == 82 && !data_020ddb30->mFlags->Test(quest->mFlags[0])) {
                menu->SetMenuMessage(59);
                this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 78, 68, 0, 0);
            } else {
                mClient.SetMessage(quest->mClient);
                this->DrawMessage(mText, 32, 1, &mClient, false, 78, 68, 0, 0);
            }
        } else {
            menu->SetMenuMessage(58);
            this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 78, 68, 0, 0);
        }
        mInfo.SetMessage(message);
        this->DrawMessage(mText, 32, 1, &mInfo, false, 22, 126, 238, 168, 0, 0);
    } else {
        menu->SetMenuMessage(59);
        this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 22, 18, 0, 0);
        menu->SetMenuMessage(59);
        this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 78, 37, 0, 0);
        menu->SetMenuMessage(59);
        this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 78, 53, 0, 0);
        menu->SetMenuMessage(59);
        this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 78, 68, 0, 0);
        if (menu->mQuestView == 0) {
            menu->SetMenuMessage(56);
        } else if (menu->mQuestView == 1) {
            menu->SetMenuMessage(55);
        } else {
            menu->SetMenuMessage(57);
        }
        this->DrawMessage(mText, 32, 12, &menu->mMenuMessage, false, 22, 126, 0, 0);
    }
}

void cFieldQuest::ClearText() {
    MI_CpuClearFast(mText, sizeof(mText));
}

void cFieldQuest::VBlank(s32 arg) {
    if (mState == 5 || mState == 6) {
        MenuManager::GetInstance()->GetSubOam()->EndFrame();
        MI_CpuCopyFast(MenuManager::GetInstance()->GetSubOam()->mObjects, (void *) HW_DB_OAM, HW_DB_OAM_SIZE);
        MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
    }
}

void cFieldQuest::FreeGraphics() {
    if (!mBgChars.IsAllocated()) {
        return;
    }
    MI_CpuClearFast(mTextChars.GetAddress(), sizeof(mText));
    MenuManager::GetInstance()->GetSubBg()->FreeChars(&mBgChars);
    MenuManager::GetInstance()->GetSubBg()->FreeChars(&mBlankTile);
    MenuManager::GetInstance()->GetSubBg()->FreeChars(&mTextChars);
    MenuManager::GetInstance()->GetSubBgPalette()->FreePalette(&mBgPalette);
    MenuManager::GetInstance()->GetSubBgPalette()->FreePalette(&mTextPalette);
    MenuManager::GetInstance()->GetSubBg()->FreeScreen(&mBg0);
    MenuManager::GetInstance()->GetSubBg()->FreeScreen(&mBg1);
    MenuManager::GetInstance()->GetSubBg()->FreeScreen(&mBg2);
    mNameBuffer.Free();
    mConditionBuffer.Free();
    mClientBuffer.Free();
    mInfoBuffer.Free();
    GXS_SetVisiblePlane(GX_PLANEMASK_NONE);
}

void cFieldQuest::Release() {
    if (mSelf != NULL) {
        this->FreeGraphics();
        mSelf = NULL;
    }
}

void cFieldQuest::FormatNumber(s16 value) {

    s32 digits[20];
    s32 count = 0;
    strcpy(mNumber, "");
    s32 number = value;
    if (number == 0) {
        count     = 1;
        digits[0] = 0;
    } else {
        while (number != 0) {
            digits[count] = number % 10;
            ++count;
            number /= 10;
        }
    }
    for (s32 i = 0; i < count; ++i) {
        s32 digit = digits[count - 1 - i];
        strcat(mNumber, sDigits[data_020ddb30->mLanguage * 10 + digit]);
    }
}
