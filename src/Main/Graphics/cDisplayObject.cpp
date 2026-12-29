#include "Graphics/Renderer.hpp"
#include "Graphics/cDisplayCellAnim.hpp"
#include "Graphics/cDisplayRenderObj.hpp"

cDisplayObject::cDisplayObject(int type) {
    mType            = type;
    mNext            = NULL;
    mDistanceSquared = 0x7fffffffffffffffLL;
}

cDisplayObject::~cDisplayObject() {}

cVecFx32 &cDisplayObject::GetPosition() {
    return mPosition;
}
const cVecFx32 &cDisplayObject::GetPosition() const {
    return mPosition;
}
void cDisplayObject::SetPosition(const cVecFx32 &position) {
    mPosition = position;
}
void cDisplayObject::UpdateDistance() {}
bool cDisplayObject::IsTranslucent() const {
    return false;
}
bool cDisplayObject::IsVisible(DisplayList *manager) {
    return true;
}
void cDisplayObject::Draw(DisplayList *manager) {}

cDisplayDirect::cDisplayDirect() :
    cDisplayObject(Direct) {}
cDisplayDirect::~cDisplayDirect() {}

cDisplayCellAnim::cDisplayCellAnim() :
    cDisplayObject(Cell),
    mScale(FX32_ONE),
    mUnk_44(FX32_ONE) {
    mAnimation     = NULL;
    mColor         = GX_RGB(31, 31, 31);
    mAlpha         = 31;
    mPaletteOffset = 0;
    mFlipH         = false;
    mFlipV         = false;
    mFog           = false;
    mImage         = NULL;
    mPalette       = NULL;
    mUnk_58        = 0;
}

cDisplayCellAnim::~cDisplayCellAnim() {}

cVecFx32 &cDisplayCellAnim::GetScale() {
    return mScale;
}
const cVecFx32 &cDisplayCellAnim::GetScale() const {
    return mScale;
}
cVecFx32 &cDisplayCellAnim::vfunc_30() {
    return mUnk_44;
}

bool cDisplayCellAnim::IsTranslucent() const {
    return mAlpha < 31;
}

void cDisplayCellAnim::UpdateDistance() {
    mDistanceSquared = (s64) mPosition.z * mPosition.z;
}

bool cDisplayCellAnim::IsVisible(DisplayList *manager) {
    return mAlpha != 0;
}

void cDisplayCellAnim::Draw(DisplayList *manager) {
    CellRenderer &renderer = manager->mRenderer;
    NNS_G2dSetRendererFlipMode(&renderer, mFlipH, mFlipV);
    renderer.SetImage(mImage, mPalette, 0);
    if (mPaletteOffset) {
        NNS_G2dSetRendererOverwritePlttNoOffset(&renderer, mPaletteOffset);
        NNS_G2dSetRendererOverwriteEnable(&renderer, NNS_G2D_RND_OVERWRITE_PLTTNO_OFFS);
    } else {
        NNS_G2dSetRendererOverwriteDisable(&renderer, NNS_G2D_RND_OVERWRITE_PLTTNO_OFFS);
    }
    G3_Color(mColor);
    this->SetPolygonAttr(manager);
    this->DrawCell(manager);
}

void cDisplayCellAnim::SetPolygonAttr(DisplayList *manager) {
    if (mAlpha < 31) {
        G3_PolygonAttr(0, GX_POLYGONMODE_MODULATE, GX_CULL_NONE, manager->NextPolygon(), mAlpha,
                       mFog ? GX_POLYGON_ATTR_MISC_FOG : 0);
    } else {
        G3_PolygonAttr(0, GX_POLYGONMODE_MODULATE, GX_CULL_NONE, 0, 31, mFog ? GX_POLYGON_ATTR_MISC_FOG : 0);
    }
}

void cDisplayCellAnim::DrawCell(DisplayList *manager) {
    NNS_G2dPushMtx();
    if (mPosition.x || mPosition.y || mPosition.z) {
        NNS_G2dTranslate(mPosition.x, mPosition.y, mPosition.z);
    }
    if (mScale.x != FX32_ONE || mScale.y != FX32_ONE || mScale.z != FX32_ONE) {
        NNS_G2dScale(mScale.x, mScale.y, mScale.z);
    }
    NNS_G2dDrawCellAnimation(mAnimation);
    NNS_G2dPopMtx();
}

static DisplayList *sDisplayList;
// Fake match: the original has this null pointer in .data.
#pragma explicit_zero_data on
static cDisplayRenderObj *sObject = NULL;
#pragma explicit_zero_data reset
static u64 sUsedPolygons;
static u8 sPolygonMap[64];

static void ApplyMaterial(NNSG3dRS *state) {
    NNSG3dMatAnmResult *material = NNS_G3dRSGetMatAnmResult(state);
    if (sObject->IsTranslucent()) {
        u32 attr  = material->prmPolygonAttr;
        u32 alpha = (attr & REG_G3_POLYGON_ATTR_ALPHA_MASK) >> REG_G3_POLYGON_ATTR_ALPHA_SHIFT;
        u32 id    = (attr & REG_G3_POLYGON_ATTR_ID_MASK) >> REG_G3_POLYGON_ATTR_ID_SHIFT;
        u64 bit   = 1ULL << id;
        if (!(sUsedPolygons & bit)) {
            sPolygonMap[id] = sDisplayList->NextPolygon();
            sUsedPolygons |= bit;
        }
        attr &= ~(REG_G3_POLYGON_ATTR_ID_MASK | REG_G3_POLYGON_ATTR_ALPHA_MASK);
        id             = sPolygonMap[id];
        u32 finalAlpha = alpha * sObject->mAlpha / 31;
        material->prmPolygonAttr =
            attr | (finalAlpha << REG_G3_POLYGON_ATTR_ALPHA_SHIFT) | (id << REG_G3_POLYGON_ATTR_ID_SHIFT);
    }
    GXRgb color = sObject->mColor;
    if (color != GX_RGB(31, 31, 31)) {
        u32 diffuse = material->prmMatColor0;
        int r       = (int) (diffuse & GX_RGB_R_MASK) * (color & GX_RGB_R_MASK) / 31;
        u32 tinted  = (diffuse & ~0x7fff) | 0x8000 | r;
        int g       = (int) ((diffuse & GX_RGB_G_MASK) >> GX_RGB_G_SHIFT) * ((color & GX_RGB_G_MASK) >> GX_RGB_G_SHIFT) / 31;
        int b       = (int) ((diffuse & GX_RGB_B_MASK) >> GX_RGB_B_SHIFT) * ((color & GX_RGB_B_MASK) >> GX_RGB_B_SHIFT) / 31;
        material->prmMatColor0 = tinted | g << GX_RGB_G_SHIFT | b << GX_RGB_B_SHIFT;
    }
}

cDisplayRenderObj::cDisplayRenderObj() :
    cDisplayObject(Model),
    mScale(FX32_ONE) {
    mRenderObj = NULL;
    MTX_Identity33(&mRotation);
    mAlpha = 31;
    mFlags = 0;
    mColor = GX_RGB(31, 31, 31);
}

cDisplayRenderObj::~cDisplayRenderObj() {}

bool cDisplayRenderObj::IsTranslucent() const {
    return mTranslucent || mAlpha < 31;
}

void cDisplayRenderObj::UpdateDistance() {
    const VecFx32 &position = this->GetPosition();
    const VecFx32 *camera   = NNS_G3dGlbGetCameraPos();
    fx32 x                  = camera->x - position.x;
    fx32 y                  = camera->y - position.y;
    fx32 z                  = camera->z - position.z;
    mDistanceSquared        = (s64) x * x + (s64) y * y + (s64) z * z;
}

bool cDisplayRenderObj::IsVisible(DisplayList *manager) {
    if (!mAlpha) {
        return false;
    }
    if (!mSkipBoxTest) {
        G3_MtxMode(GX_MTXMODE_PROJECTION);
        G3_LoadMtx44(NNS_G3dGlbGetProjectionMtx());
        G3_MtxMode(GX_MTXMODE_POSITION);
        G3_LoadMtx43(NNS_G3dGlbGetCameraMtx());
        const VecFx32 &p = this->GetPosition();
        fx32 x = p.x, y = p.y, z = p.z;
        if (x || y || z) {
            G3_Translate(x, y, z);
        }
        G3_MultMtx33(&mRotation);
        x = mScale.x;
        y = mScale.y;
        z = mScale.z;
        if (x != FX32_ONE || y != FX32_ONE || z != FX32_ONE) {
            G3_Scale(x, y, z);
        }
        const NNSG3dResMdlInfo *info = &mRenderObj->resMdl->info;
        fx32 scale                   = info->boxPosScale;
        if (scale != FX32_ONE) {
            G3_Scale(scale, scale, scale);
        }
        G3_PolygonAttr(0, GX_POLYGONMODE_MODULATE, GX_CULL_NONE, 0, 31,
                       GX_POLYGON_ATTR_MISC_DISP_1DOT | GX_POLYGON_ATTR_MISC_FAR_CLIPPING);
        G3_Begin(GX_BEGIN_TRIANGLES);
        G3_End();
        G3_BoxTest((const GXBoxTestParam *) &info->boxX);
        s32 visible;
        while (G3X_GetBoxTestResult(&visible)) {
        }
        if (!visible) {
            return false;
        }
    }
    return true;
}

void cDisplayRenderObj::Draw(DisplayList *manager) {
    const VecFx32 &p = static_cast<const cDisplayRenderObj *>(this)->GetPosition();
    fx32 x = p.x, y = p.y, z = p.z;
    if (x || y || z) {
        NNS_G3dGeTranslate(x, y, z);
    }
    NNS_G3dGeMultMtx33(&mRotation);
    x = mScale.x;
    y = mScale.y;
    z = mScale.z;
    if (x != FX32_ONE || y != FX32_ONE || z != FX32_ONE) {
        NNS_G3dGeScale(x, y, z);
    }
    bool modify = mColor != GX_RGB(31, 31, 31) || this->IsTranslucent();
    if (modify) {
        sDisplayList  = manager;
        sObject       = this;
        sUsedPolygons = 0;
        NNS_G3dRenderObjSetCallBack(mRenderObj, ApplyMaterial, NULL, NNS_G3D_SBC_MAT, NNS_G3D_SBC_CALLBACK_TIMING_B);
    }
    NNS_G3dDraw(mRenderObj);
    if (modify) {
        NNS_G3dRenderObjResetCallBack(mRenderObj);
    }
    NNS_G3dGeIdentity();
}
