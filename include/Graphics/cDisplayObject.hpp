#pragma once

#include "Graphics/cVecFx32.hpp"

class DisplayManager;

class cDisplayObject {
public:
    /* 00 (vtable) */
    /* 04 */ int mType;
    /* 08 */ cDisplayObject *mNext;
    /* 0C */ cVecFx32 mPosition;
    /* 1C */ s64 mDistanceSquared;
    /* 24 */

    explicit cDisplayObject(int type);
    virtual ~cDisplayObject();

    virtual cVecFx32 &GetPosition();
    virtual const cVecFx32 &GetPosition() const;
    void SetPosition(const cVecFx32 &position);
    virtual void UpdateDistance();
    virtual bool IsTranslucent() const;
    virtual bool IsVisible(DisplayManager *manager);
    virtual void Draw(DisplayManager *manager);
};

class cDisplayDirect : public cDisplayObject {
public:
    /* 24 */

    cDisplayDirect();
    virtual ~cDisplayDirect();
};
