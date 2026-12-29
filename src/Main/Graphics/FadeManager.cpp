#include "Graphics/FadeManager.hpp"
#include "System/Memory.hpp"
#include "System/Nitro.hpp"

#pragma thumb on

static FadeManager *sInstance;

FadeManager::FadeManager() :
    mMain(0),
    mSub(1) {
    mMainTarget = 0;
    mSubTarget  = 0;
    mFading     = false;
}

FadeManager *FadeManager::GetInstance() {
    if (!sInstance) {
        sInstance = new(0, NULL, 0) FadeManager();
    }
    return sInstance;
}

void FadeManager::FadeIn(bool main, bool sub, u16 duration) {
    if (mFading) {
        return;
    }
    if (main) {
        if (GX_GetMasterBrightness() != 0) {
            mMain.Start(0, duration);
            mTasks.Append(&mMain);
            mFading = true;
        }
        mMainTarget = 0;
    }
    if (sub) {
        if (GXS_GetMasterBrightness() != 0) {
            mSub.Start(0, duration);
            mTasks.Append(&mSub);
            mFading = true;
        }
        mSubTarget = 0;
    }
}

void FadeManager::FadeOut(bool main, bool sub, bool white, u16 duration) {
    if (mFading) {
        return;
    }
    int mode       = white == false ? 1 : 2;
    int brightness = !white ? -16 : 16;
    if (main) {
        if (brightness != GX_GetMasterBrightness()) {
            mMain.Start(mode, duration);
            mTasks.Append(&mMain);
            mFading = true;
        }
        mMainTarget = brightness;
    }
    if (sub) {
        if (brightness != GXS_GetMasterBrightness()) {
            mSub.Start(mode, duration);
            mTasks.Append(&mSub);
            mFading = true;
        }
        mSubTarget = brightness;
    }
}

bool FadeManager::IsFaded() const {
    BOOL faded = TRUE;
    if (!GX_GetMasterBrightness() && !GXS_GetMasterBrightness()) {
        faded = FALSE;
    }
    return faded != FALSE;
}

void FadeManager::Update() {
    if (mFading) {
        mTasks.Update();
        if (!mMain.IsLinked() && !mSub.IsLinked()) {
            mFading = false;
        }
    }
}

void FadeManager::ApplyTargets() {
    GX_SetMasterBrightness(mMainTarget);
    GXS_SetMasterBrightness(mSubTarget);
}
