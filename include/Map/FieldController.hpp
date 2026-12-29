#pragma once

#include "Graphics/VectorInterpolation.hpp"
#include "System/Touch.hpp"
#include <nnsys/g2d/g2d_CellTransferManager.h>

class cCharacter;

class FieldController {
public:
    /* 000 */ u8 mUnk_00[0xF40];
    /* F40 */ u8 mUnk_F40;
    /* F44 */ VectorInterpolation mUnk_F44;
    /* F7C */ s32 mMode;
    /* F80 */ s8 mCharacter;
    /* F81 */ u8 mUnk_F81[0xB];
    /* F8C */ cVecFx32 mUnk_F8C;
    /* 000 */ NNSGfdVramTransferTask mVramTasks[64];
    /* 400 */ NNSG2dCellTransferState mTransfers[60];
    /* F40 */ u8 mUnitSlot;
    /* F44 */ VectorInterpolation mOffset;
    /* F7C */ s32 mMode;
    /* F80 */ s8 mCharacter;
    /* F81 */ u8 mUnk_F81;
    /* F82 */ u8 mUnk_F82;
    /* F84 */ s16 mUnk_F84;
    /* F86 */ u8 mUnk_F86;
    /* F87 */ u8 mUnk_F87[5];
    /* F8C */ cVecFx32 mPosition;
    /* F9C */ u8 mUnk_F9C;
    /* F9D */ bool mDefaultPosition;
    /* F9E */ u8 mUnk_F9E;
    /* FA0 */ s32 mUnk_FA0;
    /* FA4 */ u16 mAidBitmap;
    /* FA6 */ u16 mUnk_FA6;
    /* FA8 */ u16 mUnk_FA8;
    /* FAA */ u16 mUnk_FAA;
    /* FAC */ u32 mUnk_FAC;
    /* FB0 */ u32 mUnk_FB0;
    /* FB4 */ bool mUnk_FB4;
    /* FB5 */ bool mUnk_FB5;
    /* FB8 */

    FieldController();
    static FieldController *GetInstance();
    void InitTransfers();
    cCharacter *GetUnit();
    void func_02076bf8(u8 slot);
    void func_02076c08();
    cCharacter *PickCharacter(s32 x, s32 y, cCharacter *ignore, bool flag);
    cCharacter *PickEnemyFirst(s32 x, s32 y, cCharacter *ignore, bool flag);
    cCharacter *PickSlot(s32 x, s32 y, u8 slot, bool flag);
    bool func_02076edc(s32 x, s32 y, cVecFx32 *position, u16 arg);
    void func_020782e8();
    void func_02078378();
    void func_02078610(cCharacter *character);
    void func_0207886c(cCharacter *character);
    void func_0207895c(s32 arg, MenuTouch *touch);
    void func_02078df8(s32 arg, MenuTouch *touch);
    void func_02079360(s32 arg, MenuTouch *touch);
    void func_020793f4(s32 arg, MenuTouch *touch);
    void func_0207941c(s32 arg, MenuTouch *touch);
    void func_020795dc(s32 arg, MenuTouch *touch);
    void func_02079670(s32 arg, MenuTouch *touch);
    void func_020797f0(s32 arg, MenuTouch *touch);
    void func_0207983c(s32 arg, MenuTouch *touch);
    void func_0207998c();
    void func_02079d5c();
    void ChangeMap(s32 type, s32 number, s32 position, s32 arg);

    void func_0207a414();
    void func_0207a4bc(bool fade);
    void func_0207a544();
    void func_0207aa68();
    void func_0207ad7c();

    void SetMode(s32 mode) {
        if (mMode != mode) {
            this->func_02079d5c();
        }
        mMode = mode;
    }
};

extern FieldController *data_020ddbbc;
