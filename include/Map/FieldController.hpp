#pragma once

#include "Graphics/VectorInterpolation.hpp"
#include "System/Touch.hpp"
#include <nnsys/g2d/g2d_CellTransferManager.h>

class cCharacter;

class FieldController {
public:
    enum Mode {
        MODE_FIELD,
        MODE_SKILL,
        MODE_MENU,
        MODE_MESSAGE,
        MODE_TACTICS,
        MODE_ITEM,
        MODE_GAME_OVER,
        MODE_BRANCH
    };

    /* 000 */ NNSGfdVramTransferTask mVramTasks[64];
    /* 400 */ NNSG2dCellTransferState mTransfers[60];
    /* F40 */ u8 mUnitSlot;
    /* F44 */ VectorInterpolation mOffset;
    /* F7C */ s32 mMode;
    /* F80 */ s8 mCharacter;
    /* F81 */ u8 mPaused;
    /* F82 */ u8 mHideWorld;
    /* F83 */ u8 mUnk_F83[1];
    /* F84 */ s16 mItemTarget;
    /* F86 */ bool mPickingItemTarget;
    /* F87 */ u8 mUnk_F87[5];
    /* F8C */ cVecFx32 mPosition;
    /* F9C */ u8 mPreviousMapType;
    /* F9D */ bool mDefaultPosition;
    /* F9E */ bool mChoosingMessage;
    /* FA0 */ s32 mMessageIndex;
    /* FA4 */ u16 mAidBitmap;
    /* FA6 */ u16 mReadyBitmap;
    /* FA8 */ u16 mUnk_FA8;
    /* FAA */ u16 mWaitTime;
    /* FAC */ OSTick mWaitStart;
    /* FB4 */ bool mMenuEnabled;
    /* FB5 */ bool mIgnoreMoves;
    /* FB8 */

    FieldController();
    static FieldController *GetInstance();
    void InitTransfers();
    cCharacter *GetUnit();
    void SetUnitSlot(u8 slot);
    void ResetOffset();
    cCharacter *PickCharacter(u16 x, u16 y, cCharacter *ignore, bool flag);
    cCharacter *PickEnemyFirst(u16 x, u16 y, cCharacter *ignore, bool flag);
    cCharacter *PickSlot(u16 x, u16 y, u8 slot, bool flag);
    void ScreenToWorld(s32 x, s32 y, cVecFx32 *position, u16 scale);
    void Update(fx32 elapsed);
    s32 func_02077204(cCharacter *character, s32 state);
    void ReceivePackets();
    void ReceiveSpawns();
    void UpdateDungeonSync();
    void ReceiveSkill(cCharacter *character);
    void ReceiveItemUse(cCharacter *character);
    void HandleTouch(cCharacter *character, MenuTouch *touch);
    void HandlePadInput(cCharacter *character, s32 action);
    void HandleFieldTouch(cCharacter *character, MenuTouch *touch);
    void HandleMenuTouch(cCharacter *character, MenuTouch *touch);
    void HandleSkillTouch(cCharacter *character, MenuTouch *touch);
    void HandleMessageTouch(cCharacter *character, MenuTouch *touch);
    void HandleTacticsTouch(cCharacter *character, MenuTouch *touch);
    void HandleItemTouch(cCharacter *character, MenuTouch *touch);
    void HandleGameOverTouch(cCharacter *character, MenuTouch *touch);
    void HandleBranchTouch(cCharacter *character, MenuTouch *touch);
    bool UseItem(u8 source, u8 target);
    void CheckAreas();
    void DeselectCharacter();
    void ChangeMap(s32 type, s32 number, s32 position, u8 white);

    void RestoreParty();
    void BeginDungeonSync(bool fade);
    void SyncDungeonLayout();
    void SyncFirstEnemyBlock();
    void SyncSecondEnemyBlock();

    void SetMode(s32 mode) {
        if (mMode != MODE_FIELD) {
            this->DeselectCharacter();
        }
        mMode = mode;
    }
};

extern FieldController *gFieldController;
