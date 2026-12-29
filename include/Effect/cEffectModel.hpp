#pragma once

#include "Graphics/cModel.hpp"

#include "Effect/EffectManager.hpp"

class cEffectModel : public cEffect {
public:
    class Model : public cModel {
    public:
        /* 108 */ fx32 mDepthOffset;
        /* 10C */

        Model();
        virtual void UpdateDistance();
        virtual void Draw(DisplayList *manager);
    };

    /* 05C */ Model mModel;
    /* 168 */

    void *operator new(size_t size, void *memory);
    void operator delete(void *memory);
    cEffectModel();
    virtual ~cEffectModel();

    void UpdateRotation();
    virtual void Init(EffectParams *params, const VecFx32 &position, u16 rotationX, u16 rotationY, bool mirror, bool upload);
    virtual void Reset();
    virtual bool IsActive();
    virtual void Restart();
    virtual void Stop();
    virtual void TogglePause();
    virtual void SetAlpha(u8 alpha);
    virtual cVecFx32 &GetPosition();
    virtual const cVecFx32 &GetPosition() const;
    virtual bool Update(fx32 elapsed);
    virtual void vfunc_30();
    virtual void vfunc_58();

private:
    inline void ApplyScale();
    inline void ApplyFlags();
};
