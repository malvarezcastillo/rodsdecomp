#pragma once

#include "Graphics/cBase3DObject.hpp"

struct EffectParams {
    enum Type {
        Cell3D,
        Model,
        Particle
    };

    /* 00 */ u8 mType;
    /* 01 */ u8 mModelType; // type of the model resources, for Cell3D the ID of the cell files
    /* 02 */ u16 mId;
    /* 04 */ u16 mColor;
    /* 06 */ u16 mRotationX;
    /* 08 */ u16 mRotationY;
    /* 0A */ u16 mRotationZ;
    /* 0C */ fx32 mScale;
    /* 10 */ fx32 mDepthOffset;
    /* 14 */ fx32 mSpeed;
    /* 18 */ u8 mAlpha;
    /* 19 */ u8 mStartFrame;
    /* 1A */ u16 mFlags;
    /* 1C */

    void Init();
};

struct EffectSpawn {
    /* 00 */ cVecFx32 mPosition;
    /* 10 */ EffectParams mParams;
    /* 2C */
};

class cEffect : public cBase3DObject {
public:
    /* 04 */ EffectParams mParams;
    /* 20 */ u32 mTextureBytes;
    /* 24 */ cVecFx32 mScale;
    /* 34 */ u16 mRotationX;
    /* 36 */ u16 mRotationY;
    /* 38 */ bool mMirror;
    /* 39 */ u8 mAlpha;
    /* 3A */ u8 mSlot;
    /* 3C */ cVecFx32 mOffset;
    /* 4C */ u8 mCaster;
    /* 4D */ u8 mUnk_4D;
    /* 4E */ u16 mSkillId;
    /* 50 */ union {
        u8 mFlags;
        struct {
            u8 mFading : 1;
            u8 mFinished : 1;
            u8 mRemove : 1;
            u8 mPersistent : 1;
        };
    };
    /* 51 */ u8 mId;
    /* 54 */ fx32 mLifetime;
    /* 58 */ fx32 mTime;
    /* 5C */

    cEffect();
    virtual ~cEffect();
    virtual void MoveTo(const cVecFx32 &position);
    virtual void SetScale(const cVecFx32 &scale);
    virtual cVecFx32 &GetScale();
    virtual cVecFx32 &GetMovementScale();
    virtual bool Update(fx32 elapsed);
    virtual void SetAlpha(u8 alpha);
    virtual void Init(EffectParams *params, const VecFx32 &position, u16 rotationX, u16 rotationY, bool mirror, bool upload);
    virtual void Attach(EffectParams *params, u8 slot, const cVecFx32 &offset, u16 rotationX, u16 rotationY, bool mirror,
                        bool upload);
    virtual void Reset();
    virtual bool IsActive();
    virtual void Restart();
    virtual void Stop();
    virtual void TogglePause();
    virtual void SetDelay(fx32 duration);
    virtual void vfunc_58();

    void ApplyAlpha();
    void SetLifetime(fx32 duration);
};

class EffectManager {
public:
    struct Slot {
        /* 000 */ EffectManager *mManager;
        /* 004 */ u8 mId;
        /* 005 */ bool mUsed;
        /* 006 */ bool mReserved;
        /* 008 */ u32 mStorage[0x270 / sizeof(u32)];
        /* 278 */

        inline cEffect *Construct(EffectParams *params);
    };

    /* 0000 */ u32 mTextureBytes;
    /* 0004 */ cEffect *mEffects[64];
    /* 0104 */ Slot mSlots[64];
    /* 9F04 */

    EffectManager();
    static EffectManager *GetInstance();
    Slot *AllocateSlot(u16 id);
    void FreeSlot(Slot *slot);
    u16 CreateEffect(EffectParams *params, const VecFx32 &position, u16 rotationX, u16 rotationY, bool mirror, bool upload);
    u16 CreateEffect(u16 id, EffectParams *params, const VecFx32 &position, u16 rotationX, u16 rotationY, bool mirror,
                     bool upload);
    u16 AttachEffect(u16 id, EffectParams *params, u8 slot, const cVecFx32 &offset, u16 rotationX, u16 rotationY, bool mirror,
                     bool upload);
    u16 CreateEffect(EffectParams *params, const VecFx32 &position, bool loop, s32 type, u16 id);
    u16 CreateEffect(EffectParams *params, const VecFx32 &position, bool loop);
    u16 AttachEffect(EffectParams *params, u8 slot, const cVecFx32 &offset, bool loop, s32 type, u16 id);
    u16 AttachEffect(EffectParams *params, u8 slot, const cVecFx32 &offset, bool loop);
    void RemoveEffect(u16 id);
    void RemoveTransientEffects();
    void RemoveAllEffects();
    cEffect *GetEffect(u16 id);
    void Update(fx32 step);
    void UpdateEffect(s32 id, fx32 step);
    void Draw();
    void RemoveSkillEffects(u8 slot, u16 skill);
    void RemoveSkillEffects();
    void UploadTextures(bool beginEnd);
};
