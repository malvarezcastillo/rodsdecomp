#pragma once

#include "Graphics/cG2DCellAnim.hpp"
#include "Graphics/cNitroCharacter.hpp"
#include "Menu/MenuFace.hpp"
#include "Menu/MenuManager.hpp"
#include "Menu/cFieldMenuMode.hpp"
#include "System/SaveManager.hpp"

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
    void LoadFaces(bool deferred);
    void DrawFaces();
    void UploadFaces();
    void FreeFaces();
    void DrawText();
    void DrawButtons();
    void LoadPalette(cNtrPltRamBlk *block, const char *path);
    void ClearText();

    inline void ReadSlot();

    inline s32 GetBackgroundIndex() const;

    inline void InitFaces();
};
