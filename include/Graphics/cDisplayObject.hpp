#pragma once

#include "Graphics/cVecFx32.hpp"

class DisplayList;

class cDisplayObject {
public:
    enum Type {
        Direct,
        Cell,
        Model
    };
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
    virtual bool IsVisible(DisplayList *manager);
    virtual void Draw(DisplayList *manager);
};

class cDisplayDirect : public cDisplayObject {
public:
    /* 24 */

    cDisplayDirect();
    virtual ~cDisplayDirect();
};
