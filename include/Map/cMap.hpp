#pragma once

#include "Graphics/cBase3DObject.hpp"
#include "Graphics/cModel.hpp"
#include "Map/cApf.hpp"

class cMap : public cBase3DObject {
public:
    class Model : public cModel {
    public:
        /* 108 */ fx32 mDistanceOffset;
        /* 10C */ bool mDrawFirst;
        /* 110 */

        Model();
        virtual void UpdateDistance();
    };

    class Apf : public cApf, public cDisplayDirect {
    public:
        /* 48 */

        virtual void Draw(DisplayList *manager);
    };

    class BattleAreaApf : public cApfBin, public cDisplayDirect {
    public:
        /* 3C */

        virtual void Draw(DisplayList *manager);
    };

    class ObjectApf : public cApf, public cDisplayDirect {
    public:
        /* 48 */ u16 mRotation;
        /* 4C */

        ObjectApf();
        bool GetGround(Ground *out, const VecFx32 &position) const;
        bool GetGround(Ground *out, const Cylinder &area) const;
        bool ResolveMovement(VecFx32 *out, const Cylinder &area, const VecFx32 &delta) const;
        bool IntersectWalls(WallHit *hit, const VecFx32 &start, const VecFx32 &end) const;
        virtual void Draw(DisplayList *manager);
    };

    struct Matrix {
        /* 00 */ s32 mValues[3][3];
        /* 24 */

        Matrix();
        void Identity();
    };

    /* 004 */ Matrix mMatrix;
    /* 028 */ s32 mUnk_28;
    /* 02C */ s32 mUnk_2C;
    /* 030 */ u32 mVramSize;
    /* 034 */ Model *mModels;
    /* 038 */ Apf mApf;
    /* 080 */ BattleAreaApf mBattleArea;
    /* 0BC */ u8 mUnk_BC[0x220];
    /* 2DC */ ObjectApf mObjects[32];
    /* C5C */ cVecFx32 mPosition;
    /* C6C */ s32 mMapType;
    /* C70 */ u8 mMapNo;
    /* C71 */ u8 mModelCount;
    /* C74 */

    cMap();
    virtual ~cMap();
    static cMap *GetInstance();
    void Load(s32 type, u8 number, bool loadScript);
    bool IsModelHidden(s32 type, u8 number, u16 index) const;
    void Unload(bool freeScript);
    Model *GetMotion(u8 index);
    bool GetGround(cApfBin::Ground *out, const VecFx32 &position) const;
    bool GetGround(cApfBin::Ground *out, const Cylinder &area) const;
    bool ResolveMovement(VecFx32 *out, const Cylinder &area, const VecFx32 &delta) const;
    bool IntersectWalls(cApfBin::WallHit *hit, const VecFx32 &start, const VecFx32 &end) const;
    virtual cVecFx32 &GetPosition();
    virtual const cVecFx32 &GetPosition() const;
    virtual cVecFx32 &GetScale();
    virtual cVecFx32 &GetMovementScale();
    virtual bool Update(fx32 elapsed);
    virtual void Draw();
    void DrawCollision();
    void StartMotion(u16 index);
    void StopMotion(u16 index);
    void ShowModel(u16 index, bool visible);
    static void CreateMultiDungeon();
};
