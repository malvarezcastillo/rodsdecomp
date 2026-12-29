#include "Menu/MenuMotion.hpp"
#include "System/Nitro.hpp"

#pragma thumb on

extern void (*gSetBgOffset[])(int, int);

MenuFade::MenuFade(s8 screen, s8 arg) {
    this->Clear();
    mScreen = screen;
    mUnk_49 = arg;
}

MenuFade::~MenuFade() {}

void MenuFade::Clear() {
    for (s32 i = 0; i < 4; ++i) {
        this->ClearLayer(i);
    }
    mScreen = 0;
    mUnk_49 = 0;
}

void MenuFade::ClearLayer(s8 layer) {
    mLayers[layer].mX            = 0;
    mLayers[layer].mY            = 0;
    mLayers[layer].mStepX        = 0;
    mLayers[layer].mStepY        = 0;
    mLayers[layer].mDelay        = 0;
    mLayers[layer].mFrames       = 0;
    mLayers[layer].mFlags        = 0;
    mLayers[layer].mInitialAlpha = 0;
    mLayers[layer].mAlpha        = 0;
    mLayers[layer].mDuration     = 0;
    mLayers[layer].mFadeFrames   = 0;
}

static inline s16 ClampAlpha(s16 alpha) {
    s32 result;
    if (alpha < 0) {
        result = 0;
    } else if (alpha > 16) {
        result = 16;
    } else {
        result = alpha;
    }
    return result;
}

void MenuFade::Start(s32 layers, s32 type, s16 frames, s16 delay, s8 initial) {
    s32 alpha = initial;
    if (alpha == -1) {
        alpha = type == 16 ? 0 : 16;
    }
    s16 level = ClampAlpha(alpha);
    for (s32 i = 0; i < 4; ++i) {
        if ((1 << i) & layers) {
            Layer *state   = &mLayers[i];
            state->mFrames = frames;
            state->mDelay  = delay;
            state->mFlags |= type;
            state->mInitialAlpha = level;
            state->mAlpha        = level;
            state->mFadeFrames   = frames;
            state->mDuration     = frames;
        }
    }
    if (type == 16) {
        if (mScreen == 0) {
            s16 visible = GX_GetVisiblePlane();
            GX_SetVisiblePlane(visible & ~layers);
        } else {
            s16 visible = GXS_GetVisiblePlane();
            GXS_SetVisiblePlane(visible & ~layers);
        }
    }
}

void MenuFade::MoveY(s8 layer, s16 y, s8 step, s16 frames, s16 delay) {
    mLayers[layer].mY      = y;
    mLayers[layer].mStepY  = step;
    mLayers[layer].mFrames = frames;
    mLayers[layer].mDelay  = delay;
    mLayers[layer].mFlags |= 2;
    gSetBgOffset[layer + mScreen * 4](0, -y);
}

void MenuFade::Update() {
    for (s32 i = 0; i < 4; ++i) {
        Layer *state = &mLayers[i];
        if (state->mDelay > 0) {
            --state->mDelay;
            continue;
        }
        if (state->mFrames <= 0) {
            continue;
        }
        --state->mFrames;
        s16 fade   = state->mFlags & 0xF0;
        s16 scroll = state->mFlags & 0xF;
        if (fade) {
            --state->mFadeFrames;
            s16 elapsed = state->mDuration - state->mFadeFrames;
            s16 rate    = state->mDuration * 100 / elapsed;
            s16 alpha;
            if (fade == 16) {
                alpha = 1600 / rate + state->mInitialAlpha;
            } else {
                alpha = state->mInitialAlpha - 1600 / rate;
            }
            alpha = ClampAlpha(alpha);
            if (mScreen == 0) {
                G2_SetBlendAlpha(1 << i, 31, alpha, 16 - alpha);
                s16 visible = GX_GetVisiblePlane();
                GX_SetVisiblePlane(visible | (1 << i));
            } else {
                G2S_SetBlendAlpha(1 << i, 31, alpha, 16 - alpha);
                s16 visible = GXS_GetVisiblePlane();
                GXS_SetVisiblePlane(visible | (1 << i));
            }
            if (state->mFadeFrames == 0) {
                state->mAlpha = 0;
            } else {
                state->mAlpha = alpha;
            }
        }
        if (scroll) {
            state->mX += state->mStepX;
            state->mY += state->mStepY;
            gSetBgOffset[i + mScreen * 4]((s16) -state->mX, (s16) -state->mY);
        }
        if (state->mFrames <= 0) {
            this->ClearLayer(i);
        }
    }
}

bool MenuFade::IsActive() {
    for (s32 i = 0; i < 4; ++i) {
        if (mLayers[i].mFrames != 0) {
            return true;
        }
    }
    return false;
}
