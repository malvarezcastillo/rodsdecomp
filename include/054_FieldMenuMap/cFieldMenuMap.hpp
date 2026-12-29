#pragma once

#include "Graphics/cG2DCellAnim.hpp"
#include "Graphics/cNitroCharacter.hpp"
#include "Graphics/cNtrVrm.hpp"
#include "Menu/MenuOam.hpp"
#include "Menu/cFieldMenuMode.hpp"
#include "Text/cMessage.hpp"

class cFieldMenuMap : public cFieldMenuMode {
public:
    struct PartyMember {
        /* 00 */ u8 mHp;
        /* 01 */ u8 mSp;
        /* 02 */ s8 mHitTimer;
        /* 03 */ u8 mUnk_03;
        /* 04 */ u8 mUnk_04;
        /* 05 */
    };

    struct Face {
        /* 00 */ cNtrObjChrVrmBlk mChars;
        /* 24 */ cNtrPltRamBlk mPalette;
        /* 44 */ MenuCells mCells;
        /* 5C */ MenuAnimations mAnimations;
        /* 74 */ bool mLoaded;
        /* 78 */
    };

    struct Message {
        /* 00 */ char mText[3][64];
        /* C0 */ s32 mColors[3];
        /* CC */
    };

    /* 0020 */ cFieldMenuMap *mSelf;
    /* 0024 */ bool mBackgroundReady;
    /* 0025 */ bool mHideMarkers;
    /* 0026 */ bool mBlink;
    /* 0027 */ bool mSkillDrawn;
    /* 0028 */ u8 mBlinkTimer;
    /* 0029 */ u8 mSkillIcon;
    /* 002A */ PartyMember mParty[3];
    /* 003C */ cNtrPltRamBlk mFontPalette;
    /* 005C */ cNtrObjChrVrmBlk mWarningChars;
    /* 0080 */ u8 mWarnings[3][4 * 32];
    /* 0200 */ cNtrBgChrVrmBlk mPartyChars;
    /* 0224 */ u8 mPartyText[16 * 16 * 32];
    /* 2224 */ cNtrObjChrVrmBlk mFieldChars;
    /* 2248 */ cNtrPltRamBlk mFieldPalette;
    /* 2268 */ MenuCells mFieldCells;
    /* 2280 */ MenuAnimations mFieldAnimations;
    /* 2298 */ cG2DCellAnim mMarker;
    /* 2304 */ cG2DCellAnim mLowHp;
    /* 2370 */ cG2DCellAnim mDead;
    /* 23DC */ MenuPalette mAnimationPalette;
    /* 23F4 */ u8 *mStatusColors[3];
    /* 2400 */ u8 mUnk_2400[3];
    /* 2404 */ cNtrObjChrVrmBlk mNameChars;
    /* 2428 */ cNtrObjChrVrmBlk mSkillChars;
    /* 244C */ u8 mNameText[0x700];
    /* 2B4C */ u8 mSkillText[0x500];
    /* 304C */ s8 mSkillX;
    /* 3050 */ Face mFaces[3];
    /* 31B8 */ cNtrObjChrVrmBlk mIconChars;
    /* 31DC */ cNtrPltRamBlk mIconPalette;
    /* 31FC */ MenuCells mIconCells;
    /* 3214 */ MenuAnimations mIconAnimations;
    /* 322C */ cBuffer mFieldBuffer;
    /* 3238 */ cNsc mFieldScreen;
    /* 3244 */ cBuffer mSkillBuffer;
    /* 3250 */ cNsc mSkillScreen;
    /* 325C */ cNtrBgScrVrmBlk mBg0;
    /* 3288 */ cNtrBgScrVrmBlk mBg1;
    /* 32B4 */ cNtrBgScrVrmBlk mBg2;
    /* 32E0 */ cNtrBgScrVrmBlk mBg3;
    /* 330C */ cNtrBgChrVrmBlk mBgChars;
    /* 3330 */ cNtrPltRamBlk mBgPalette;
    /* 3350 */ cNtrPltRamBlk mTextPalette;
    /* 3370 */ cNtrBgChrVrmBlk mTextChars;
    /* 3394 */ u8 mText[32 * 6 * 32];
    /* 4B94 */ cNtrBgChrVrmBlk mBlankTile;
    /* 4BB8 */ cNtrBgChrVrmBlk mMapChars;
    /* 4BDC */ cNtrPltRamBlk mMapPalette;
    /* 4BFC */ s8 mMapType;
    /* 4BFD */ bool mShowGoal;
    /* 4BFE */ s8 mFloor;
    /* 4BFF */ bool mUnk_4BFF;
    /* 4C00 */ cMessage mTown;
    /* 4C28 */ cBuffer mTownBuffer;
    /* 4C34 */ cMessage mMap;
    /* 4C5C */ cBuffer mMapBuffer;
    /* 4C68 */ Message mMessages[3];
    /* 4ECC */ u8 mFirstMessage;
    /* 4ECD */ u8 mMessageCount;
    /* 4ECE */ bool mShowMessages;
    /* 4ED0 */

    cFieldMenuMap();
    virtual ~cFieldMenuMap();
    virtual void Init();
    virtual void AllocateScreens();
    virtual void LoadGraphics();
    virtual void FreeGraphics();
    virtual void Release();
    virtual void VBlank(s32 arg);
    virtual s32 Update(fx32 step);
    virtual s32 Draw();
    virtual void ClearAllText();

    void InitGraphics();
    void DrawText();
    void func_ov054_0215c4ec();
    void DrawIcons();
    void DrawMarkers();
    void DrawSkill();
    void DrawParty();
    void SetHp(u8 slot, u8 percent);
    void SetSp(u8 slot, u8 percent);
    void DrawWarnings();
    void ClearWarnings();
    void ClearText();
    void LoadPalette(cNtrPltRamBlk *block, const char *path);
    void func_ov054_0215e3f4(u8 type, u8 mapNo, bool force);
    void ReloadIcons();
    void SetGoalVisible(bool value);
    void SetHitTimer(u8 slot, s32 frames);
    void UpdateStatusPalette(u8 slot, s32 condition);
    void UpdatePalettes();
    void CycleAilment(u8 slot);
    void UpdateBackground();
    void LoadFaces();
    void FreeFaces();
    void Refresh();
    void InitStatusPalettes();
    void LoadIcons();
    void FreeIcons();
    void ShowMessage(s32 kind, const char *name, s32 arg);
    void ToggleMessages();
    void SetMessageDisplay(bool show);
};
