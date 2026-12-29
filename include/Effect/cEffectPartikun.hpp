#pragma once

#include "Effect/EffectManager.hpp"
#include "Effect/cPartikun.hpp"

class cEffectPartikun : public cEffect {
public:
    /* 05C */ cPartikun mParticle;
    /* 124 */ fx32 mDelay;
    /* 128 */

    void *operator new(size_t size, void *memory);
    void operator delete(void *memory);
    cEffectPartikun();
    virtual ~cEffectPartikun();

    void UpdateRotation();
    virtual void Attach(EffectParams *params, u8 slot, const cVecFx32 &offset, u16 rotationX, u16 rotationY, bool mirror,
                        bool upload);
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
    virtual void vfunc_54(fx32 duration);
    u32 GetResourceIndex(u32 index);
    virtual void vfunc_58();
    virtual void SetScale(const cVecFx32 &scale);

private:
    inline void LoadParticle(bool mirror, bool upload);
};
