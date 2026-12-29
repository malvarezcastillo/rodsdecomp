#pragma once

#include "Character/cCharacterManager.hpp"
#include "Graphics/cG2DCellAnim.hpp"
#include "Graphics/cNtrPack.hpp"
#include "Graphics/cNtrVrm.hpp"
#include "Item/cItemBase.hpp"
#include "Menu/MenuFace.hpp"
#include "Menu/MenuMotion.hpp"
#include "Menu/cFieldMenuMode.hpp"
#include "Text/cMessage.hpp"

class cMainEffect : public cFieldMenuMode {
public:
    struct Face {
        /* 00 */ cNtrObjChrVrmBlk mChars;
        /* 24 */ cNtrPltRamBlk mPalette;
        /* 44 */ MenuCells mCells;
        /* 5C */ MenuAnimations mAnimations;
        /* 74 */ bool mLoaded;
        /* 78 */
    };

    struct ShortcutIcon : MenuFace {};

    struct IconVram {
        /* 00 */ cNtrObjChrVrmBlk mChars;
        /* 24 */ cNtrPltRamBlk mPalette;
        /* 44 */
    };

    struct Emotion {
        /* 00 */ cNtrObjChrVrmBlk mChars;
        /* 24 */ MenuCells mCells;
        /* 3C */ MenuAnimations mAnimations;
        /* 54 */ s16 mCount;
        /* 56 */ s16 mId;
        /* 58 */
    };

    /* 0020 */ cMainEffect *mSelf;
    /* 0024 */ bool mWasHidden;
    /* 0025 */ bool mReloadIcons;
    /* 0026 */ bool mUnk_26;
    /* 0027 */ u8 mUnk_27;
    /* 0028 */ bool mBranchButtons[3];
    /* 002C */ s16 mBranch;
    /* 002E */ s16 mBranchResult;
    /* 0030 */ u8 mBranchPage;
    /* 0034 */ s32 mSpeakerId;
    /* 0038 */ s32 mUnk_38;
    /* 003C */ s32 mAlpha;
    /* 0040 */ bool mUnk_40;
    /* 0041 */ bool mShowHud;
    /* 0042 */ bool mShowMoney;
    /* 0044 */ s16 mWarpTimer;
    /* 0048 */ cMessage mMessage;
    /* 0070 */ cBuffer mMessageBuffer;
    /* 007C */ u16 mMessageId;
    /* 007E */ bool mShortcutDrawn;
    /* 0080 */ cNtrObjChrVrmBlk mDigitChars;
    /* 00A4 */ cNtrObjChrVrmBlk mCursorChars;
    /* 00C8 */ cNtrObjChrVrmBlk mObjChars;
    /* 00EC */ cNtrPltRamBlk mDigitPalette;
    /* 010C */ cNtrPltRamBlk mCursorPalette;
    /* 012C */ cNtrPltRamBlk mObjPalette;
    /* 014C */ MenuCells mDigitCells;
    /* 0164 */ MenuAnimations mDigitAnimations;
    /* 017C */ MenuCells mCursorCells;
    /* 0194 */ MenuAnimations mCursorAnimations;
    /* 01AC */ MenuCells mCells;
    /* 01C4 */ MenuAnimations mAnimations;
    /* 01DC */ cG2DCellAnim mNext;
    /* 0248 */ cG2DCellAnim mShortcutCursor;
    /* 02B4 */ cG2DCellAnim mFaceCursor;
    /* 0320 */ Face mFaces[3];
    /* 0488 */ ShortcutIcon mIcons[12];
    /* 0938 */ cNtrPack mPacks[12];
    /* 0BA8 */ IconVram mIconVram[4];
    /* 0CB8 */ cNtrBgScrVrmBlk mBg1;
    /* 0CE4 */ cNtrBgScrVrmBlk mBg2;
    /* 0D10 */ cNtrBgScrVrmBlk mBg3;
    /* 0D3C */ cNtrBgChrVrmBlk mBgChars;
    /* 0D60 */ cNtrPltRamBlk mBgPalette;
    /* 0D80 */ cNtrBgChrVrmBlk mBlank;
    /* 0DA4 */ cNtrPltRamBlk mTextPalette;
    /* 0DC4 */ cNtrPltRamBlk mEffectPalette;
    /* 0DE4 */ cNtrBgChrVrmBlk mMessageChars;
    /* 0E08 */ u8 mMessageText[32 * 8 * 32];
    /* 2E08 */ cNtrBgChrVrmBlk mTextChars;
    /* 2E2C */ u8 mText[32 * 24 * 32];
    /* 8E2C */ Emotion mEmotions[2];
    /* 8EDC */ MenuMotion mMotion;
    /* 915C */ bool mShowTargetMessage;
    /* 915D */ u8 mInfoTimer;
    /* 9160 */

    cMainEffect();
    virtual ~cMainEffect();

    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual void vfunc_10();
    virtual void vfunc_18();
    virtual void vfunc_1C();
    virtual void vfunc_20(s32 arg);
    virtual s32 vfunc_2C(fx32 step);
    virtual s32 vfunc_30();
    virtual void vfunc_4C();
    virtual void vfunc_50();
    virtual void vfunc_54(bool printing);
    virtual void vfunc_58();
    virtual u8 vfunc_5C(MenuTouch *touch, u8 result);
    virtual bool vfunc_60(MenuTouch *touch, u8 index);
    virtual bool vfunc_64(MenuTouch *touch, u8 index);
    virtual s32 vfunc_68(s32 id, s32 arg, s16 *values, u16 count);
    virtual void vfunc_6C();

    void InitGraphics();
    void DrawDamageNumbers();
    void DrawCursor();
    void DrawPositionCursor();
    void DrawEnemyCursor();
    void DrawUnitCursor();
    void DrawSpeakerCursor();
    void DrawTouchCursor();
    s32 DrawNumber(u16 number, s32 x, s32 y, s32 style, bool large);
    void DrawControls();
    void DrawBranches();
    void ShowMoneyWindow();
    void HideMoneyWindow();
    void DrawMoney();
    void DrawGameOver();
    void DrawShortcuts();
    void DrawShortcutInfo();
    bool IsUnit20(CharacterAppearance appearance) {
        return appearance.mUnk_00 == 20;
    }
    bool IsType3(CharacterAppearance appearance) {
        return appearance.mUnk_20 == 3;
    }
    void DrawFaces();
    void DrawGauges();
    void DrawGauge(fx32 percent, fx32 x, fx32 y, fx32 width, fx32 height, u8 red, u8 green, u8 blue, u8 alpha);
    void LoadPalette(cNtrPltRamBlk *block, const char *path);
    void ClearMessage();
    void ClearText();
    u8 func_ov008_02154e88(MenuTouch *touch, u8 result);
    u8 func_ov008_021550e4(MenuTouch *touch, u8 result);
    bool TouchButton(MenuTouch *touch, u8 index, u8 *result, bool reset);
    void func_ov008_021553f4();
    void func_ov008_02155488();
    void ResetMessage();
    bool LoadMessage(const char *file);
    void UnloadMessage();
    bool ShowMessage(u16 id);
    void ShowTreasure(ItemType type, s32 id, s32 quantity);
    void SetSmithyMes();
    void SetMessageNumber(s32 number);
    void func_ov008_02155820(bool unload);
    void OpenTacticsWindow(u8 id);
    void func_ov008_02155974();
    void func_ov008_021559b8();
    void func_ov008_02155bf0();
    void func_ov008_02155ce0();
    void LoadBranchScreen();
    void LoadMessageScreen();
    void SetBranchSelect(s32 count);
    void SelectBranch(s16 result);
    void ChangeBranchPage(u8 page);
    void Start2DEffect(u16 id);
    void UpdateEffect();
    void Stop2DEffect();
    void HideShortcuts();
    void ShowShortcuts();
    void HideFaces();
    void ShowFaces();
    void PressShortcut(s32 slot);
    bool SelectShortcut(s32 slot);
    void UseShortcut(s32 slot);
    void CancelShortcut();
    void CloseSelection();
    void LoadIcons();
    void ClearShortcut(u8 page, u8 slot);
    void LoadFaces();
    void FreeFaces();
    void Refresh();
    void func_ov008_0215729c(s32 arg);
    void CancelItem();
    void func_ov008_021573bc();
    void func_ov008_021573c4();
    void UpdateWarp();
    void ClearEmotions();
    s32 func_ov008_02157690(s32 id, s32 slot);
    void func_ov008_02157838(u8 id);
    void FreeEmotion(s16 index);
    void DrawEmotions();
    u16 GetTacticsIndex(s32 job, s32 tactics);
    s32 GetTactics(s32 job, u16 index);
    void func_ov008_02157a20();
};
