#include "Effect/EffectManager.hpp"
#include "Effect/cEffectCell3D.hpp"
#include "Effect/cEffectModel.hpp"
#include "Effect/cEffectPartikun.hpp"
#include "System/Memory.hpp"

#pragma thumb on

struct ModelEffects {
    /* 00 */ const u8 *mIndices;
    /* 04 */ u32 mCount;
    /* 08 */
};

// Each model type maps its effect IDs to resource indices.
// Keep the order of equal-sized index tables for the linker.
static const u8 sModel00[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
static const u8 sModel01[] = {0, 1, 2, 3, 4};
static const u8 sModel02[] = {0, 1, 2, 3, 4};
static const u8 sModel03[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
static const u8 sModel12[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
static const u8 sModel59[] = {0, 1, 2, 3, 4, 5, 6};
static const u8 sModel06[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
static const u8 sModel44[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
static const u8 sModel08[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};
static const u8 sModel09[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
static const u8 sModel10[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
static const u8 sModel11[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
static const u8 sModel13[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
static const u8 sModel17[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
static const u8 sModel14[] = {0, 1, 2, 3};
static const u8 sModel15[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21};
static const u8 sModel52[] = {0};
static const u8 sModel48[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
static const u8 sModel18[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20};
static const u8 sModel19[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20};
static const u8 sModel20[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20};
static const u8 sModel22[] = {0};
static const u8 sModel24[] = {0};
static const u8 sModel89[] = {0};
static const u8 sModel58[] = {0};
static const u8 sModel49[] = {0, 1};
static const u8 sModel57[] = {0};
static const u8 sModel77[] = {0};
static const u8 sModel47[] = {0};
static const u8 sModel50[] = {0};
static const u8 sModel87[] = {0};
static const u8 sModel31[] = {0, 1};
static const u8 sModel74[] = {0};
static const u8 sModel33[] = {0, 1, 2, 3, 4, 5, 6, 7};
static const u8 sModel34[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};
static const u8 sModel53[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
static const u8 sModel36[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
static const u8 sModel37[] = {0, 1, 2, 3};
static const u8 sModel38[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};
static const u8 sModel35[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
static const u8 sModel40[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
static const u8 sModel41[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
static const u8 sModel42[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
static const u8 sModel32[] = {0};
static const u8 sModel04[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
static const u8 sModel45[] = {0, 1};
static const u8 sModel60[] = {0};
static const u8 sModel75[] = {0};
static const u8 sModel07[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
static const u8 sModel68[] = {0, 1};
static const u8 sModel46[] = {0};
static const u8 sModel28[] = {0};
static const u8 sModel21[] = {0};
static const u8 sModel80[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
static const u8 sModel61[] = {0, 1};
static const u8 sModel62[] = {0};
static const u8 sModel64[] = {0, 1};
static const u8 sModel86[] = {0};
static const u8 sModel65[] = {0};
static const u8 sModel05[] = {0, 1, 2, 3, 4, 5, 6};
static const u8 sModel73[] = {0};
static const u8 sModel84[] = {0, 1};
static const u8 sModel55[] = {0};
static const u8 sModel63[] = {0, 1, 2, 3, 4, 5};
static const u8 sModel54[] = {0, 1};
static const u8 sModel90[] = {0};
static const u8 sModel72[] = {0};
static const u8 sModel56[] = {0, 1};
static const u8 sModel67[] = {0, 1};
static const u8 sModel69[] = {0, 1, 2};
static const u8 sModel70[] = {0};
static const u8 sModel83[] = {0};
static const u8 sModel43[] = {0};
static const u8 sModel27[] = {0};
static const u8 sModel71[] = {0};
static const u8 sModel30[] = {0};
static const u8 sModel29[] = {0};
static const u8 sModel66[] = {0};
static const u8 sModel78[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24};
static const u8 sModel79[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
static const u8 sModel39[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
static const u8 sModel81[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};
static const u8 sModel23[] = {0};
static const u8 sModel26[] = {0};
static const u8 sModel85[] = {0, 1};
static const u8 sModel25[] = {0, 1};
static const u8 sModel16[] = {0};
static const u8 sModel88[] = {0};
static const u8 sModel76[] = {0};
static const u8 sModel82[] = {0};
static const u8 sModel51[] = {0};

static const ModelEffects sModelEffects[] = {
    {sModel00, 10}, {sModel01, 5},  {sModel02, 5},  {sModel03, 9},  {sModel04, 9},  {sModel05, 7},  {sModel06, 12},
    {sModel07, 9},  {sModel08, 16}, {sModel09, 10}, {sModel10, 11}, {sModel11, 11}, {sModel12, 9},  {sModel13, 9},
    {sModel14, 4},  {sModel15, 22}, {sModel16, 1},  {sModel17, 9},  {sModel18, 21}, {sModel19, 21}, {sModel20, 21},
    {sModel21, 1},  {sModel22, 1},  {sModel23, 1},  {sModel24, 1},  {sModel25, 2},  {sModel26, 1},  {sModel27, 1},
    {sModel28, 1},  {sModel29, 1},  {sModel30, 1},  {sModel31, 2},  {sModel32, 1},  {sModel33, 8},  {sModel34, 16},
    {sModel35, 9},  {sModel36, 11}, {sModel37, 4},  {sModel38, 16}, {sModel39, 9},  {sModel40, 9},  {sModel41, 9},
    {sModel42, 9},  {sModel43, 1},  {sModel44, 9},  {sModel45, 2},  {sModel46, 1},  {sModel47, 1},  {sModel48, 9},
    {sModel49, 2},  {sModel50, 1},  {sModel51, 1},  {sModel52, 1},  {sModel53, 9},  {sModel54, 2},  {sModel55, 1},
    {sModel56, 2},  {sModel57, 1},  {sModel58, 1},  {sModel59, 7},  {sModel60, 1},  {sModel61, 2},  {sModel62, 1},
    {sModel63, 6},  {sModel64, 2},  {sModel65, 1},  {sModel66, 1},  {sModel67, 2},  {sModel68, 2},  {sModel69, 3},
    {sModel70, 1},  {sModel71, 1},  {sModel72, 1},  {sModel73, 1},  {sModel74, 1},  {sModel75, 1},  {sModel76, 1},
    {sModel77, 1},  {sModel78, 25}, {sModel79, 10}, {sModel80, 9},  {sModel81, 17}, {sModel82, 1},  {sModel83, 1},
    {sModel84, 2},  {sModel85, 2},  {sModel86, 1},  {sModel87, 1},  {sModel88, 1},  {sModel89, 1},  {sModel90, 1},
};

static EffectManager *sInstance;

EffectManager::EffectManager() {
    for (int i = 0; i < 64; ++i) {
        mEffects[i]         = NULL;
        mSlots[i].mManager  = this;
        mSlots[i].mId       = i;
        mSlots[i].mUsed     = false;
        mSlots[i].mReserved = false;
    }
    mTextureBytes = 0;
}

EffectManager *EffectManager::GetInstance() {
    if (!sInstance) {
        sInstance = new(0, NULL, 0) EffectManager();
    }
    return sInstance;
}

EffectManager::Slot *EffectManager::AllocateSlot(u16 id) {
    if (id != 0xFF) {
        Slot *slot = &mSlots[id];
        if (!slot->mUsed) {
            slot->mUsed = true;
            return slot;
        }
    } else {
        for (int i = 0; i < 60; ++i) {
            Slot *slot = &mSlots[i];
            if (!slot->mUsed && !slot->mReserved) {
                slot->mUsed = true;
                return slot;
            }
        }
    }
    return NULL;
}

void EffectManager::FreeSlot(Slot *slot) {
    slot->mUsed = false;
}

u16 EffectManager::CreateEffect(EffectParams *params, const VecFx32 &position, u16 rotationX, u16 rotationY, bool mirror,
                                bool upload) {
    return this->CreateEffect(0xFF, params, position, rotationX, rotationY, mirror, upload);
}

inline cEffect *EffectManager::Slot::Construct(EffectParams *params) {
    cEffect *effect;
    switch (params->mType) {
        case EffectParams::Cell3D:
            effect = new(mStorage) cEffectCell3D();
            break;
        case EffectParams::Model:
            effect = new(mStorage) cEffectModel();
            break;
        case EffectParams::Particle:
            effect = new(mStorage) cEffectPartikun();
            if (params->mId == 260) {
                params->mRotationZ = 0x4000;
            }
            break;
        default:
            effect = NULL;
            break;
    }
    return effect;
}

u16 EffectManager::CreateEffect(u16 id, EffectParams *params, const VecFx32 &position, u16 rotationX, u16 rotationY,
                                bool mirror, bool upload) {
    u16 result = 0xFF;
    Slot *slot = this->AllocateSlot(id);
    if (!slot) {
        return 0xFF;
    }
    cEffect *effect = slot->Construct(params);
    if (effect) {
        effect->Init(params, position, rotationX, rotationY, mirror, upload);
        mEffects[slot->mId] = effect;
        effect->mId         = slot->mId;
        result              = effect->mId;
        mTextureBytes += effect->mTextureBytes;
    }
    return result;
}

u16 EffectManager::AttachEffect(u16 id, EffectParams *params, u8 slot, const cVecFx32 &offset, u16 rotationX, u16 rotationY,
                                bool mirror, bool upload) {
    u16 result  = 0xFF;
    Slot *entry = this->AllocateSlot(id);
    if (!entry) {
        return 0xFF;
    }
    cEffect *effect = entry->Construct(params);
    if (effect) {
        effect->Attach(params, slot, offset, rotationX, rotationY, mirror, upload);
        mEffects[entry->mId] = effect;
        effect->mId          = entry->mId;
        result               = effect->mId;
        mTextureBytes += effect->mTextureBytes;
    }
    return result;
}

static inline void SetEffectType(EffectParams *params, bool loop, int type, u16 id) {
    params->mType = type;
    if (loop) {
        params->mFlags |= 1;
    } else {
        params->mFlags &= ~1;
    }
    switch (params->mType) {
        case EffectParams::Cell3D:
            break;
        case EffectParams::Model:
            params->mId = sModelEffects[params->mModelType].mIndices[id];
            break;
        case EffectParams::Particle:
            params->mId = id;
            break;
    }
}

u16 EffectManager::CreateEffect(EffectParams *params, const VecFx32 &position, bool loop, s32 type, u16 id) {
    SetEffectType(params, loop, type, id);
    return this->CreateEffect(0xFF, params, position, 0, 0, false, false);
}

u16 EffectManager::CreateEffect(EffectParams *params, const VecFx32 &position, bool loop) {
    return this->CreateEffect(params, position, loop, params->mType, params->mId);
}

u16 EffectManager::AttachEffect(EffectParams *params, u8 slot, const cVecFx32 &offset, bool loop, s32 type, u16 id) {
    SetEffectType(params, loop, type, id);
    return this->AttachEffect(0xFF, params, slot, offset, 0, 0, false, false);
}

u16 EffectManager::AttachEffect(EffectParams *params, u8 slot, const cVecFx32 &offset, bool loop) {
    return this->AttachEffect(params, slot, offset, loop, params->mType, params->mId);
}

void EffectManager::RemoveEffect(u16 id) {
    cEffect *effect = mEffects[id];
    if (effect) {
        mTextureBytes -= effect->mTextureBytes;
        mEffects[id] = NULL;
        effect->Reset();
        effect->~cEffect();
        this->FreeSlot((Slot *) ((u8 *) effect - offsetof(Slot, mStorage)));
    }
}

void EffectManager::RemoveTransientEffects() {
    for (int i = 0; i < 64; ++i) {
        if (this->GetEffect(i) && !this->GetEffect(i)->mPersistent) {
            this->RemoveEffect(i);
        }
    }
}

void EffectManager::RemoveAllEffects() {
    for (int i = 0; i < 64; ++i) {
        this->RemoveEffect(i);
    }
}

cEffect *EffectManager::GetEffect(u16 id) {
    s32 index = id;
    if (index < 64) {
        return mEffects[index];
    }
    return NULL;
}

void EffectManager::Update(fx32 step) {
    for (int i = 0; i < 64; ++i) {
        this->UpdateEffect(i, step);
    }
}

void EffectManager::UpdateEffect(s32 id, fx32 step) {
    cEffect *effect = mEffects[id];
    if (effect) {
        if (effect->mRemove || (!effect->Update(step) && !(effect->mParams.mFlags & 0x10))) {
            this->RemoveEffect(id);
        }
    }
}

void EffectManager::Draw() {
    for (int i = 0; i < 64; ++i) {
        if (mEffects[i]) {
            mEffects[i]->Draw();
        }
    }
}

void EffectManager::RemoveSkillEffects(u8 slot, u16 skill) {
    for (int i = 0; i < 64; ++i) {
        cEffect *effect = mEffects[i];
        if (effect && slot == effect->mCaster && skill == effect->mSkillId) {
            this->RemoveEffect(i);
        }
    }
}

void EffectManager::RemoveSkillEffects() {
    for (int i = 0; i < 64; ++i) {
        cEffect *effect = mEffects[i];
        if (effect && effect->mSkillId != 0xFF) {
            this->RemoveEffect(i);
        }
    }
}

void EffectParams::Init() {
    mType        = Particle;
    mModelType   = 0;
    mId          = 0;
    mAlpha       = 31;
    mColor       = GX_RGB(31, 31, 31);
    mRotationX   = 0;
    mRotationY   = 0;
    mRotationZ   = 0;
    mScale       = FX32_ONE;
    mDepthOffset = 0;
    mSpeed       = FX32_ONE;
    mStartFrame  = 0;
    mFlags       = 0;
}

void EffectManager::UploadTextures(bool beginEnd) {
    for (int i = 0; i < 64; ++i) {
        cEffect *effect = mEffects[i];
        if (effect && effect->mParams.mType == EffectParams::Cell3D) {
            static_cast<cEffectCell3D *>(effect)->UploadTexture(beginEnd);
        }
    }
}
