#pragma once

#include "Graphics/VectorInterpolation.hpp"
#include "System/Touch.hpp"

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
    /* F9C */ u8 mUnk_F9C;
    /* F9D */ bool mDefaultPosition;
    /* F9E */ u8 mUnk_F9E[0x1A];
    /* FB8 */

    void func_0207895c(s32 arg, MenuTouch *touch);
    void func_02079d5c();
    void func_02076bf8(u8 slot);
    void func_02076c08();
    cCharacter *PickCharacter(s32 x, s32 y, cCharacter *ignore, bool flag);
    cCharacter *PickEnemyFirst(s32 x, s32 y, cCharacter *ignore, bool flag);
    bool func_02076edc(s32 x, s32 y, cVecFx32 *position, u16 arg);
    void ChangeMap(s32 type, s32 number, s32 position, s32 arg);

    void SetMode(s32 mode) {
        if (mMode != mode) {
            this->func_02079d5c();
        }
        mMode = mode;
    }
};

extern FieldController *data_020ddbbc;
