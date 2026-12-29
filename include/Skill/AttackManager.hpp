#pragma once

#include "Graphics/cBase3DObject.hpp"

struct EffectParams;
struct Cylinder;

struct AttackShape {
    /* 00 */ s32 mType;
    /* 04 */ fx32 mInner;
    /* 08 */ fx32 mRadius;
    /* 0C */ s32 mStart;
    /* 10 */ s32 mEnd;
    /* 14 */ fx32 mHeight;
    /* 18 */

    bool Intersects(const VecFx32 &origin, u16 direction, const Cylinder &target);
};

struct AttackData {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */ fx32 mRadius;
    /* 0C */ s32 mUnk_0C;
    /* 10 */ s32 mUnk_10;
    /* 14 */ fx32 mHeight;
    /* 18 */ VecFx32 mOffset;
    /* 24 */ fx32 mVelocityX;
    /* 28 */ fx32 mVelocityY;
    /* 2C */ fx32 mVelocityZ;
    /* 30 */ s32 mUnk_30;
    /* 34 */ s32 mUnk_34;
    /* 38 */ s32 mUnk_38;
    /* 3C */ s32 mUnk_3C;
    /* 40 */ u16 mUnk_40;
    /* 42 */ u16 mLifetime;
    /* 44 */ s32 mUnk_44;
    /* 48 */ u32 mFlags;
    /* 4C */ s32 mUnk_4C;
    /* 50 */ s32 mUnk_50;
    /* 54 */ s32 mUnk_54;
    /* 58 */
};

class cAttack : public cBase3DObject {
public:
    /* 04 */ const AttackData *mData;
    /* 08 */ cVecFx32 mOrigin;
    /* 18 */ u16 mDirection;
    /* 1A */ u8 mMirror : 1;
    /* 1A */ u8 : 1;
    /* 1A */ u8 mUnk_1A_2 : 1;
    /* 1A */ union {
        u8 mFlags;
        struct {
            u8 mMirror : 1;
            u8 mDisabled : 1;
            u8 mUnk_1A_2 : 1;
        };
    };
    /* 1B */ u8 mId;
    /* 1C */ AttackShape mShape;
    /* 34 */ fx32 mAge;
    /* 38 */ fx32 mDelay;
    /* 3C */ cVecFx32 mPosition;
    /* 4C */ s32 mUnk_4C;
    /* 50 */ u8 mSource;
    /* 51 */ u8 mUnk_51;
    /* 52 */ u8 mUnk_52;
    /* 54 */ u16 mSkillIndex;
    /* 56 */ s16 mSkillId;
    /* 58 */ u32 mUnk_58;
    /* 5C */ u32 mUnk_5C;
    /* 60 */ u32 mUnk_60;
    /* 64 */ fx32 mExtraLifetime;
    /* 68 */ fx32 mRadiusScale;
    /* 6C */ const AttackData *mUnk_6C;
    /* 70 */ const EffectParams *mUnk_70;
    /* 74 ... */

    bool IsActive();
    /* 74 */ cVecFx32 mScale;
    /* 84 */ cVecFx32 mUnk_84;
    /* 94 */

    cAttack();
    virtual ~cAttack();
    virtual cVecFx32 &GetPosition();
    virtual const cVecFx32 &GetPosition() const;
    virtual cVecFx32 &GetScale();
    virtual cVecFx32 &vfunc_24();
    virtual bool Update(fx32 elapsed);

    void Init(u8 id, const AttackData *data, const VecFx32 &position, u16 direction, bool mirror, u8 kind);
    void Reset();
    void GetHitPosition(cVecFx32 &out, u16 direction, const Cylinder &target);
    void SetRadiusScale(fx32 factor);
    bool Intersects(const Cylinder &target);
    bool IsActive();
    void Hit(const VecFx32 &position, s32 type);
};

class AttackManager {
public:
    /* 0000 */ cAttack mAttacks[32];
    /* 1280 */ u8 mFreeIds[32];
    /* 12A0 */ u8 mFreeCount;
    /* 12A4 */ u32 mReserved;
    /* 12A8 */

    AttackManager();
    static AttackManager *GetInstance();
    cAttack *CreateAttack(const AttackData *data, const VecFx32 &position, u16 arg, bool flag, u8 arg5);
    u8 AllocateId();
    void ReleaseId(u8 id);
    cAttack *CreateAttack(const AttackData *data, const VecFx32 &position, u16 direction, bool mirror, s32 kind);
    void RemoveAttack(u8 id);
    void Clear();
    void Update(fx32 elapsed);
    cAttack *GetAttack(u8 id);
    void func_02060300(u8 slot, u16 skill);
};
