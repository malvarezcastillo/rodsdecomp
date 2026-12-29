#pragma once

#include "Graphics/cG2DCellAnim.hpp"
#include "Menu/MenuFace.hpp"
#include "Menu/MenuManager.hpp"
#include "Menu/cFieldMenuMode.hpp"
#include "System/SaveManager.hpp"

struct GuildButton;

class cMainGuildDataSave : public cFieldMenuMode {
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
    /* 0218 */ u8 mPaletteFrame;
    /* 021A */ u16 mFrameTimer;
    /* 021C */ MenuPalette mPalette;
    /* 0234 */ u16 *mPaletteAddress;
    /* 0238 */ u8 mCurrentPalette;
    /* 023C */ cMessage mMessage;
    /* 0264 */ cBuffer mMessageBuffer;
    /* 0270 */ u8 mUnk_270;
    /* 0274 */ cNtrPltRamBlk mTextPalette;
    /* 0294 */ cNtrBgChrVrmBlk mTextChars;
    /* 02B8 */ u8 mText[32 * 24 * 32];
    /* 62B8 */ cNtrObjChrVrmBlk mFaceChars[6];
    /* 6390 */ cNtrPltRamBlk mFacePalettes[6];
    /* 6450 */ Face mFaces[6];
    /* 66A8 */ u8 mPressed;
    /* 66A9 */ u8 mSelection;
    /* 66AC */ SaveData *mSaves[2];
    /* 66B4 */ SaveManager::Result mResults[2];
    /* 66BC */ cUnit mUnits[3];
    /* 6D64 */

    cMainGuildDataSave();
    virtual ~cMainGuildDataSave();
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
    void SetPaletteFrame(u8 frame);
    void DrawText();
    void DrawButtons();
    void LoadPalette(cNtrPltRamBlk *block, const char *path);
    void ClearText();
    bool Hit(MenuTouch touch, GuildButton button);

    inline void SelectSlot(u32 slot);

    inline void ReadSlot(u32 slot, s32 request);
};
