#pragma once

#include "Graphics/cVecFx32.hpp"

class cBase3DObject {
public:
    /* 00 (vtable) */
    /* 04 */

    cBase3DObject();
    virtual ~cBase3DObject();
    virtual cVecFx32 &GetPosition()             = 0;
    virtual const cVecFx32 &GetPosition() const = 0;
    virtual void Translate(const cVecFx32 &delta);
    virtual void MoveTo(const cVecFx32 &position);
    virtual void SetPosition(const cVecFx32 &position);
    virtual void SetScale(const cVecFx32 &scale);
    virtual cVecFx32 &GetScale()         = 0;
    virtual cVecFx32 &GetMovementScale() = 0;
    virtual void SetMovementScale(const cVecFx32 &value);
    virtual bool Update(fx32 elapsed);
    virtual void Draw();
};
