#pragma once

#include "Menu/MenuFace.hpp"
#include "Menu/MenuManager.hpp"
#include "Menu/cFieldMenuMode.hpp"
#include "System/SaveManager.hpp"

struct GuildButton;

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
    /* 6424 */ const char *mMessageFormat;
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
    void LoadFaces();
    void UploadFaces();
    void FreeFaces();
    void DrawText();
    void DrawButtons();
    void LoadPalette(cNtrPltRamBlk *block, const char *path);
    void ClearText();
    bool Hit(MenuTouch touch, GuildButton button);

    inline void ReadSlot(u32 slot, s32 request);
};
