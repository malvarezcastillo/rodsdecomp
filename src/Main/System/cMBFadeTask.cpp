#include "System/cMBFadeTask.hpp"
#include "System/Nitro.hpp"

void cMBFadeTask::Start(int mode, u16 duration) {
    mMode     = mode;
    mDuration = duration;
    mFrame    = 0;
}

bool cMBFadeTask::Update() {
    ++mFrame;
    int brightness = mFrame * 16 / mDuration;
    switch (mMode) {
        case 0:
            brightness = 16 - brightness;
            u16 effect;
            switch (mScreen) {
                case 0:
                    effect = (reg_GX_MASTER_BRIGHT & REG_GX_MASTER_BRIGHT_E_MOD_MASK) >> REG_GX_MASTER_BRIGHT_E_MOD_SHIFT;
                    break;
                case 1:
                    effect = (reg_GXS_DB_MASTER_BRIGHT & REG_GXS_DB_MASTER_BRIGHT_E_MOD_MASK) >>
                             REG_GXS_DB_MASTER_BRIGHT_E_MOD_SHIFT;
                    break;
            }
            if (effect == 2) {
                brightness = -brightness;
            }
            break;
        case 1:
            brightness = -brightness;
            break;
    }
    switch (mScreen) {
        case 0:
            GX_SetMasterBrightness(brightness);
            break;
        case 1:
            GXS_SetMasterBrightness(brightness);
            break;
    }
    return mFrame < mDuration;
}
