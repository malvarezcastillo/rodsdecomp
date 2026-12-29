#include "Graphics/Renderer.hpp"

#include <nnsys/g3d.h>

DisplayList::DisplayList() {
    mSurface.SetView(0, 0, 256 * FX32_ONE, 192 * FX32_ONE);
    mSurface.type = NNS_G2D_SURFACETYPE_MAIN3D;
    NNS_G2dAddRendererTargetSurface(&mRenderer, &mSurface);
    mRenderer.spriteZoffsetStep = 0;
    this->Clear();
    mFirstPolygon = 0;
    mPolygonCount = 64;
}

void DisplayList::SetPolygonRange(s32 first, s32 count) {
    mFirstPolygon = first;
    mPolygonCount = count;
}

s32 DisplayList::NextPolygon() {
    s32 index = mPolygonIndex;
    s32 first = mFirstPolygon;
    ++mPolygonIndex;
    if (mPolygonIndex >= mPolygonCount) {
        mPolygonIndex %= mPolygonCount;
    }
    return first + index;
}

void DisplayList::Clear() {
    for (int i = 0; i < 3; i++) {
        mTailLinks[i] = &mHeads[i];
    }
    mTranslucent = NULL;
}

void DisplayList::Add(cDisplayObject *object) {
    if (!object->IsVisible(this)) {
        return;
    }
    if (object->IsTranslucent()) {
        object->UpdateDistance();
        cDisplayObject **link = &mTranslucent;
        s64 distance          = object->mDistanceSquared;
        cDisplayObject *current;
        for (;;) {
            current = *link;
            if (!current || current->mDistanceSquared < distance) {
                break;
            }
            link = &current->mNext;
        }
        object->mNext = current;
        *link         = object;
    } else {
        int type          = object->mType;
        *mTailLinks[type] = object;
        mTailLinks[type]  = &object->mNext;
    }
}

void DisplayList::Begin(int type) {
    switch (type) {
        case cDisplayObject::Model:
            NNS_G3dGeIdentity();
            break;
        case cDisplayObject::Direct:
        case cDisplayObject::Cell:
            G3_MtxMode(GX_MTXMODE_PROJECTION);
            if (type == cDisplayObject::Cell) {
                MTX_Identity44(&mProjection);
                MTX_Concat44(&mProjection, NNS_G3dGlbGetProjectionMtx(), &mProjection);
                G3_LoadMtx44(&mProjection);
            } else {
                G3_LoadMtx44(NNS_G3dGlbGetProjectionMtx());
            }
            G3_MtxMode(GX_MTXMODE_TEXTURE);
            G3_Identity();
            G3_MtxMode(GX_MTXMODE_POSITION);
            G3_Identity();
            if (type == cDisplayObject::Cell) {
                mRenderer.Begin();
            }
            break;
    }
}

void DisplayList::End(int type) {
    switch (type) {
        case cDisplayObject::Model:
            NNS_G3dGeFlushBuffer();
            break;
        case cDisplayObject::Cell:
            mRenderer.End();
        case cDisplayObject::Direct:
            G3_MtxMode(GX_MTXMODE_PROJECTION);
            G3_LoadMtx44(NNS_G3dGlbGetProjectionMtx());
            G3_MultMtx43(NNS_G3dGlbGetCameraMtx());
            G3_MtxMode(GX_MTXMODE_POSITION_VECTOR);
            break;
    }
}

void DisplayList::DrawObject(cDisplayObject *object) {
    int type = object->mType;
    if (type != mCurrentType) {
        this->End(mCurrentType);
        this->Begin(type);
        mCurrentType = type;
    }
    object->Draw(this);
}

void DisplayList::Draw() {
    G3X_Reset();
    NNS_G3dGlbFlushVP();
    mCurrentType  = cDisplayObject::Model;
    mPolygonIndex = 0;
    for (int i = 0; i < 3; i++) {
        *mTailLinks[i] = NULL;
        for (cDisplayObject *obj = mHeads[i]; obj; obj = obj->mNext) {
            this->DrawObject(obj);
        }
    }
    for (cDisplayObject *obj = mTranslucent; obj; obj = obj->mNext) {
        this->DrawObject(obj);
    }
    this->End(mCurrentType);
    this->Clear();
}
