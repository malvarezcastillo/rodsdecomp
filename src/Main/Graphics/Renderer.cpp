#include "Graphics/Renderer.hpp"
#include "Graphics/cDisplayCellAnim.hpp"
#include "System/Memory.hpp"

#include <nnsys/g2d/g2d_OamSoftwareSpriteDraw.h>
#include <nnsys/g3d.h>

// Fake match: the camera only uses two of these vectors. As constants of their own, the linker drops the other three.
static const VecFx32 sCameraUp[] = {{0, FX32_ONE, 0}, {0, FX32_ONE, 0}, {0, FX32_ONE, 0}, {0, FX32_ONE, 0}, {0, FX32_ONE, 0}};
static VecFx32 sScale            = {FX32_ONE, FX32_ONE, FX32_ONE};
static fx32 sSlope;
static Renderer *sInstance;
static fx32 sShadowSlope;
static VecFx32 sPosition;
static VecFx32 sOffset;

static void DrawShadow(NNSG2dRendererInstance *renderer, NNSG2dRenderSurface *, const NNSG2dCellData *, const MtxFx32 *) {
    MtxFx43 &mtx = renderer->rendererCore.mtxFor3DGE;
    mtx._30 /= 256;
    mtx._31 /= 256;
    const fx32 slope = sShadowSlope;
    mtx._02 += FX_MUL(slope, mtx._01);
    mtx._12 += FX_MUL(slope, mtx._11);
    mtx._22 += FX_MUL(slope, mtx._21);
    mtx._32 += FX_MUL(slope, mtx._31);
    mtx._30 += sPosition.x;
    mtx._31 += sPosition.y;
    mtx._32 += sPosition.z + 0x10e0;
    MTX_ScaleApply43(&mtx, &mtx, sScale.x / 256, -sScale.y / 256, sScale.z);
}

static void DrawSprite(NNSG2dRendererInstance *renderer, NNSG2dRenderSurface *, const NNSG2dCellData *, const MtxFx32 *) {
    MtxFx43 &mtx = renderer->rendererCore.mtxFor3DGE;
    mtx._30 /= 256;
    mtx._31 /= 256;
    sSlope           = FX_Div(FX_SinIdx(0), FX_CosIdx(0));
    const fx32 slope = sSlope;
    mtx._02 += FX_MUL(slope, mtx._01);
    mtx._12 += FX_MUL(slope, mtx._11);
    mtx._22 += FX_MUL(slope, mtx._21);
    mtx._32 += FX_MUL(slope, mtx._31);
    mtx._30 += sPosition.x;
    mtx._31 += sPosition.y;
    mtx._32 += sPosition.z + 0x12c0;
    MTX_ScaleApply43(&mtx, &mtx, sScale.x / 256, -sScale.y / 256, sScale.z);
    mtx._30 += sOffset.x;
    mtx._31 += sOffset.y;
    mtx._32 += sOffset.z;
}

static void CorrectUV(fx32 *u0, fx32 *v0, fx32 *u1, fx32 *v1, BOOL flipH, BOOL flipV) {
    if (flipH) {
        *u0 -= FX32_ONE;
        *u1 -= FX32_ONE;
    }
    if (flipV) {
        *v0 -= FX32_ONE;
        *v1 -= FX32_ONE;
    }
}
cDisplayCellAnimEx::cDisplayCellAnimEx() {
    mDrawShadow = false;
    mDrawSprite = false;
}

cDisplayCellAnimEx::~cDisplayCellAnimEx() {}

cVecFx32 &cDisplayCellAnimEx::GetPosition() {
    return mWorldPosition;
}
const cVecFx32 &cDisplayCellAnimEx::GetPosition() const {
    return mWorldPosition;
}

bool cDisplayCellAnimEx::IsVisible(DisplayList *manager) {
    if (cDisplayCellAnim::IsVisible(manager)) {
        cVecFx32 position;
        MTX_MultVec43(&mWorldPosition, NNS_G3dGlbGetCameraMtx(), &position);
        if (position.z < 0) {
            mPosition.Set(position);
            return true;
        }
    }
    return false;
}

void cDisplayCellAnimEx::DrawCell(DisplayList *manager) {
    bool shadow = mDrawShadow;
    bool sprite = mDrawSprite;
    NNS_G2dSetOamSoftEmuUVFlipCorrectFunc(CorrectUV);
    if (shadow || sprite) {
        sPosition   = mPosition;
        sPosition.z = mPosition.z;
        sPosition.y = mPosition.y;
        sScale      = mScale;
        sOffset     = mOffset;
        if (shadow) {
            manager->mSurface.pBeforeDrawCellBackFunc = DrawShadow;
            NNS_G2dDrawCellAnimation(mAnimation);
        }
        if (sprite) {
            manager->mSurface.pBeforeDrawCellBackFunc = DrawSprite;
            NNS_G2dDrawCellAnimation(mAnimation);
        }
        manager->mSurface.pBeforeDrawCellBackFunc = NULL;
    } else {
        cDisplayCellAnim::DrawCell(manager);
    }
    NNS_G2dResetOamSoftEmuUVFlipCorrectFunc();
}

Renderer::Renderer() {
    sShadowSlope = -FX_Div(FX_CosIdx(0x1555), FX_SinIdx(0x1555));
    sSlope       = FX_Div(FX_SinIdx(0x3777), FX_CosIdx(0x3777));
    mDistance    = (s64) FX_CosIdx(0x38e / 2) * 0x600 / FX_SinIdx(0x38e / 2);
    mFov         = 0x38e;
    mPitch       = 0x2aaa;
    mYaw         = 0x15e;
}

Renderer *Renderer::GetInstance() {
    if (!sInstance) {
        sInstance = new(0, NULL, 0) Renderer();
    }
    return sInstance;
}

void Renderer::DestroyInstance() {
    if (sInstance) {
        delete sInstance;
        sInstance = NULL;
    }
}

void Renderer::SetFieldOfView(u16 angle) {
    if (mFov == angle) {
        return;
    }
    mFov      = angle;
    mDistance = (s64) FX_CosIdx(angle / 2) * 0x600 / FX_SinIdx(angle / 2);
}

void Renderer::SetDistance(fx32 distance) {
    mDistance = distance;
}

void Renderer::SetPitch(u16 angle) {
    mPitch = angle;
}

VecFx32 Renderer::GetSceneCameraPosition(const VecFx32 &target) const {
    cVecFx32 eye(0, mDistance, 0);
    if (mPitch) {
        eye.RotateX(mPitch);
    }
    if (mYaw) {
        eye.RotateY(mYaw);
    }
    eye.Add(target);
    return eye;
}

void Renderer::SetProjection() {
    NNS_G3dGlbPerspective(FX_SinIdx(mFov / 2), FX_CosIdx(mFov / 2), FX32_CONST(4.0 / 3.0), FX32_CONST(0.1), 2048 * FX32_ONE);
}

void Renderer::LookAtScene(const VecFx32 &target) {
    VecFx32 up   = sCameraUp[2];
    cVecFx32 eye = this->GetSceneCameraPosition(target);
    NNS_G3dGlbLookAt(&eye, &up, &target);
}

void Renderer::LookAt(const VecFx32 &target) {
    VecFx32 up   = sCameraUp[1];
    cVecFx32 eye = this->GetCameraPosition(target);
    NNS_G3dGlbLookAt(&eye, &up, &target);
}

VecFx32 Renderer::GetCameraPosition(const VecFx32 &target) const {
    cVecFx32 eye(0, mCameraDistance, 0);
    if (mPitch) {
        eye.RotateX(mPitch);
    }
    if (mYaw) {
        eye.RotateY(mYaw);
    }
    eye.Add(target);
    return eye;
}
