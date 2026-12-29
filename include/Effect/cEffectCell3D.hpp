#pragma once

#include "Effect/EffectManager.hpp"
#include "Graphics/cCell3D.hpp"

class cEffectCell3D : public cEffect {
public:
    /* 05C */ cCell3D mCell;
    /* 270 */

    void *operator new(size_t size, void *memory);
    void operator delete(void *memory);
    cEffectCell3D();
    virtual ~cEffectCell3D();
    virtual void Init(EffectParams *params, const VecFx32 &position, u16 rotationX, u16 rotationY, bool mirror, bool upload);
    virtual void Attach(EffectParams *params, u8 slot, const cVecFx32 &offset, u16 rotationX, u16 rotationY, bool mirror,
                        bool upload);
    virtual void Reset();
    virtual bool IsActive();
    virtual void Restart();
    virtual void Stop();
    virtual void TogglePause();
    virtual void SetAlpha(u8 alpha);
    virtual cVecFx32 &GetPosition();
    virtual const cVecFx32 &GetPosition() const;
    virtual void SetScale(const cVecFx32 &scale);
    virtual bool Update(fx32 elapsed);
    virtual void vfunc_30();
    void UploadTexture(bool beginEnd);
};
