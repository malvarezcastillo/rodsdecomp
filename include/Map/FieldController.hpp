#pragma once

#include "Graphics/VectorInterpolation.hpp"
#include "System/Touch.hpp"
#include <nnsys/g2d/g2d_CellTransferManager.h>

class cCharacter;

class FieldController {
public:
    /* 000 */ NNSGfdVramTransferTask mVramTasks[64];
    /* 400 */ NNSG2dCellTransferState mTransfers[60];
    /* F40 */ u8 mUnitSlot;
    /* F44 */ VectorInterpolation mOffset;
    /* F7C */ s32 mMode;
    /* F80 */ s8 mCharacter;
    /* F81 */ u8 mUnk_F81;
    /* F82 */ u8 mUnk_F82;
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
    /* FB4 */ bool mUnk_FB4;
    /* FB5 */ bool mUnk_FB5;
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
    void func_02077238();
    void func_020782e8();
    void UpdateDungeonSync();
    void func_02078610(cCharacter *character);
    void func_0207886c(cCharacter *character);
    void HandleTouch(cCharacter *character, MenuTouch *touch);
    void HandlePadInput(cCharacter *character, s32 action);
    void func_02078df8(cCharacter *character, MenuTouch *touch);
    void func_02079360(cCharacter *character, MenuTouch *touch);
    void func_020793f4(cCharacter *character, MenuTouch *touch);
    void func_0207941c(cCharacter *character, MenuTouch *touch);
    void func_020795dc(cCharacter *character, MenuTouch *touch);
    void func_02079670(cCharacter *character, MenuTouch *touch);
    void func_020797f0(cCharacter *character, MenuTouch *touch);
    void func_0207983c(cCharacter *character, MenuTouch *touch);
    bool func_02079888(u8 source, u8 target);
    void func_0207998c();
    void func_02079d5c();
    void ChangeMap(s32 type, s32 number, s32 position, u8 white);

    void RestoreParty();
    void BeginDungeonSync(bool fade);
    void SyncDungeonLayout();
    void SyncFirstEnemyBlock();
    void SyncSecondEnemyBlock();

    void SetMode(s32 mode) {
        if (mMode != 0) {
            this->func_02079d5c();
        }
        mMode = mode;
    }
};

extern FieldController *data_020ddbbc;
