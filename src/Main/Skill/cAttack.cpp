#include "Character/cCharacter.hpp"
#include "Effect/EffectManager.hpp"
#include "Map/cMap.hpp"
#include "Skill/AttackManager.hpp"

#pragma thumb on

cAttack::cAttack() {
    mData          = NULL;
    mFlags         = 0;
    mId            = 255;
    mAge           = 0;
    mDelay         = 0;
    mUnk_4C        = 255;
    mSource        = 255;
    mSkillIndex    = 255;
    mSkillId       = 255;
    mUnk_51        = 255;
    mUnk_52        = 0;
    mUnk_6C        = NULL;
    mUnk_70        = NULL;
    mUnk_58        = -1;
    mUnk_5C        = -1;
    mUnk_60        = 0;
    mExtraLifetime = 0;
    mRadiusScale   = FX32_ONE;
}

cAttack::~cAttack() {}

void cAttack::Init(u8 id, const AttackData *data, const VecFx32 &position, u16 direction, bool mirror, u8 kind) {
    mData = data;
    mOrigin.Set(position);
    mDirection     = direction;
    mMirror        = mirror;
    mId            = id;
    mUnk_52        = kind;
    mUnk_58        = -1;
    mUnk_5C        = -1;
    mAge           = 0;
    mDelay         = 0;
    mExtraLifetime = 0;
    mRadiusScale   = FX32_ONE;
    this->Update(0);
}

void cAttack::Reset() {
    mData          = NULL;
    mFlags         = 0;
    mId            = 255;
    mAge           = 0;
    mDelay         = 0;
    mSource        = 255;
    mSkillIndex    = 255;
    mSkillId       = 255;
    mUnk_51        = 255;
    mUnk_52        = 0;
    mUnk_6C        = NULL;
    mUnk_70        = NULL;
    mUnk_58        = -1;
    mUnk_60        = 0;
    mExtraLifetime = 0;
    mRadiusScale   = FX32_ONE;
}

void cAttack::GetHitPosition(cVecFx32 &out, u16 direction, const Cylinder &target) {
    RotateY(out, 0, 0, target.mRadius, direction);
    out.Add(target.mPosition);
    fx32 y = this->GetPosition().y;
    out.y  = y + mShape.mHeight / 2;
}

void cAttack::SetRadiusScale(fx32 factor) {
    mRadiusScale = factor;
    if (mRadiusScale != FX32_ONE) {
        mShape.mRadius = FX_MulInline(mShape.mRadius, mRadiusScale);
    }
}

bool cAttack::Intersects(const Cylinder &target) {
    if (this->IsActive() && mDelay <= 0) {
        return mShape.Intersects(mPosition, mDirection, target);
    }
    return false;
}

bool cAttack::IsActive() {
    if (!mData) {
        return false;
    }
    if (mDisabled) {
        return false;
    }
    fx32 duration = mExtraLifetime + (mData->mLifetime << FX32_SHIFT);
    if (duration > 0 && mAge >= duration) {
        return false;
    }
    return true;
}

void cAttack::Hit(const VecFx32 &position, s32 type) {
    switch (type) {
        case 0:
            if (mData->mFlags & 0x1000) {
                return;
            }
            break;
        case 1:
            if (mData->mFlags & 0x2000) {
                return;
            }
            break;
        case 2:
            if (mData->mFlags & 0x4000) {
                return;
            }
            break;
    }
    if (mUnk_6C) {
        AttackManager *manager = AttackManager::GetInstance();
        cAttack *attack        = manager->CreateAttack(mUnk_6C, position, mDirection, false, mUnk_52);
        attack->mSource        = mSource;
        attack->mUnk_4C        = mUnk_4C;
        if (mUnk_5C != (u32) -1) {
            attack->mUnk_58 = mUnk_5C;
        }
    }
    if (mUnk_70) {
        EffectParams params    = *mUnk_70;
        EffectManager *effects = EffectManager::GetInstance();
        effects->CreateEffect(&params, position, 0, mDirection, false, false);
    }
    if (mData->mFlags & 4) {
        mUnk_1A_2 = 1;
    }
}

cVecFx32 &cAttack::GetPosition() {
    return mPosition;
}

const cVecFx32 &cAttack::GetPosition() const {
    return mPosition;
}

static inline s32 Interpolate(s32 start, s32 end, fx32 time, fx32 duration) {
    return start + (s64) time * (end - start) / duration;
}

bool cAttack::Update(fx32 elapsed) {
    if (!this->IsActive()) {
        return false;
    }
    mDelay -= elapsed;
    if (mDelay < 0) {
        mDelay = 0;
    }
    if (mDelay > 0) {
        return false;
    }
    mAge += elapsed;
    fx32 lifetime = mExtraLifetime + (mData->mLifetime << FX32_SHIFT);
    if (lifetime > 0 && mAge > lifetime) {
        mAge = lifetime;
    }
    if (!mAge || !(mData->mFlags & 8)) {
        cVecFx32 offset = mData->mOffset + mData->mVelocity * mAge;
        if (mData->mAccelerationY) {
            offset.y += FX_MulInline(FX_MulInline(mData->mAccelerationY, mAge), mAge / 2);
        }
        if (mMirror) {
            offset.x = -offset.x;
        }
        if (mData->mFlags & 0x20000) {
            RotateY(mPosition, offset.x, offset.y, offset.z, ((mDirection + 0x2000) / 0x4000) * 0x4000);
        } else {
            RotateY(mPosition, offset.x, offset.y, offset.z, mDirection);
        }
        mPosition.Add(mOrigin);
    }
    if (mUnk_51 != 255) {
        cCharacter *target = data_020ddb08->GetCharacter(mUnk_51);
        if (!target || target->mStats.GetHp() == 0) {
            mUnk_1A_2 = 1;
        } else {
            mPosition = target->GetPosition();
        }
    }

    mShape.mType  = mData->mType;
    fx32 duration = mData->mRadiusDuration << FX32_SHIFT;
    if (mAge >= duration) {
        mShape.mInner  = mData->mInner;
        mShape.mRadius = mData->mRadius;
    } else {
        fx32 start = mData->mInitialRadius;
        fx32 inner, outer;
        fx32 *first, *second;
        if (mData->mFlags & 0x20) {
            inner  = mData->mRadius;
            outer  = mData->mInner;
            first  = &mShape.mRadius;
            second = &mShape.mInner;
        } else {
            inner  = mData->mInner;
            outer  = mData->mRadius;
            first  = &mShape.mInner;
            second = &mShape.mRadius;
        }
        if (mData->mType == 1) {
            *first = Interpolate(start, inner, mAge, duration);
        } else {
            *first = inner;
        }
        *second = Interpolate(start, outer, mAge, duration);
    }
    if (mRadiusScale != FX32_ONE) {
        mShape.mRadius = FX_MulInline(mShape.mRadius, mRadiusScale);
    }

    duration = mData->mEndDuration << FX32_SHIFT;
    s32 start, end;
    s32 *first, *second;
    if (mData->mFlags & 0x40) {
        start  = mData->mEnd;
        end    = mData->mStart;
        first  = &mShape.mEnd;
        second = &mShape.mStart;
    } else {
        start  = mData->mStart;
        end    = mData->mEnd;
        first  = &mShape.mStart;
        second = &mShape.mEnd;
    }
    *first = start;
    if (mAge >= duration) {
        *second = end;
    } else {
        *second = Interpolate(mData->mInitialEnd, end, mAge, duration);
    }
    if (mData->mType == 0 && mMirror) {
        s32 angle     = mShape.mStart;
        mShape.mStart = -mShape.mEnd;
        mShape.mEnd   = -angle;
    }
    duration = mData->mHeightDuration << FX32_SHIFT;
    if (mAge >= duration) {
        mShape.mHeight = mData->mHeight;
    } else {
        mShape.mHeight = Interpolate(mData->mInitialHeight, mData->mHeight, mAge, duration);
    }

    if (mAge > 0 && ((mData->mFlags & 0x80) || (mData->mFlags & 0x100) || (mData->mFlags & 0x10000))) {
        cVecFx32 pos;
        if (mData->mFlags & 0x80) {
            cVecFx32 endPos;
            if (mShape.mType == 1) {
                pos.Set(0, mShape.mHeight / 2, mShape.mStart);
                endPos.Set(0, mShape.mHeight / 2, mShape.mEnd);
            } else {
                pos.Set(0, mShape.mHeight / 2, mShape.mInner);
                endPos.Set(0, mShape.mHeight / 2, mShape.mRadius);
            }
            pos.RotateY(mDirection);
            endPos.RotateY(mDirection);
            pos.Add(mPosition);
            endPos.Add(mPosition);
            if (cMap::GetInstance()->IntersectWalls(NULL, pos, endPos)) {
                if (!mUnk_1A_2) {
                    this->Hit(pos, 2);
                    mUnk_1A_2 = 1;
                }
                // A wall hit takes precedence over a ground hit in the same frame.
                goto collisionDone;
            }
        }
        if ((mData->mFlags & 0x100) || (mData->mFlags & 0x10000)) {
            if (mShape.mType == 1) {
                pos.Set(mPosition.x, mPosition.y + mShape.mHeight, (mShape.mEnd + mShape.mStart) / 2);
            } else {
                pos.Set(mPosition.x, mPosition.y + mShape.mHeight, mPosition.z);
            }
            cApfBin::Ground ground;
            if (cMap::GetInstance()->GetGround(&ground, pos) && ground.mHeight >= mPosition.y) {
                if (mData->mFlags & 0x10000) {
                    mPosition.y = ground.mHeight;
                    pos.y -= mShape.mHeight / 2;
                } else if (!mUnk_1A_2) {
                    mPosition.y = ground.mHeight;
                    pos.y -= mShape.mHeight / 2;
                    this->Hit(pos, 1);
                    mUnk_1A_2 = 1;
                }
            }
        }
    collisionDone:;
    }
    return true;
}

static inline s64 Square(fx32 v) {
    return (s64) v * v;
}

static inline bool NearCorner(fx32 x, fx32 z, fx32 sine, fx32 cosine, fx32 distance, s64 radius) {
    fx32 dx = FX_MulInline(sine, distance) - x;
    fx32 dz = FX_MulInline(cosine, distance) - z;
    return Square(dx) + Square(dz) < radius;
}

bool AttackShape::Intersects(const VecFx32 &origin, u16 direction, const Cylinder &target) {
    VecFx32 rotated;
    fx32 radius    = target.mRadius;
    fx32 height    = target.mHeight;
    cVecFx32 delta = target.mPosition - origin;
    if (delta.y + height <= 0 || mHeight <= delta.y) {
        return false;
    }
    delta.RotateY(-(s16) direction);
    switch (mType) {
        case 0: {
            s64 distance = Square(delta.x) + Square(delta.z);
            fx32 inner   = mInner - radius;
            if (inner > 0 && Square(inner) >= distance) {
                return false;
            }
            fx32 outer = mRadius + radius;
            if (distance >= Square(outer)) {
                return false;
            }
            if (mStart < mEnd) {
                delta.RotateY(0x8000);
                u16 angle = FX_Atan2Idx(delta.x, delta.z);
                u32 start = (u16) ((mStart + (0x8000 << FX32_SHIFT)) >> FX32_SHIFT);
                u32 end   = (u16) ((mEnd + (0x8000 << FX32_SHIFT)) >> FX32_SHIFT);
                if (start <= angle && angle <= end) {
                    break;
                }
                s64 radiusSq  = Square(radius);
                fx32 sinStart = FX_SinIdx(start);
                fx32 cosStart = FX_CosIdx(start);
                fx32 sinEnd   = FX_SinIdx(end);
                fx32 cosEnd   = FX_CosIdx(end);
                s64 innerSq   = Square(mInner);
                s64 outerSq   = Square(mRadius);
                if (distance >= innerSq && distance <= outerSq) {
                    bool nearStart = false;
                    bool nearEnd   = false;
                    fx32 first     = FX_MulInline(delta.x, sinStart) + FX_MulInline(delta.z, cosStart);
                    if (first > 0) {
                        nearStart = distance - Square(first) < radiusSq;
                    }
                    fx32 second = FX_MulInline(delta.x, sinEnd) + FX_MulInline(delta.z, cosEnd);
                    if (second > 0) {
                        nearEnd = distance - Square(second) < radiusSq;
                    }
                    if (!nearStart && !nearEnd) {
                        return false;
                    }
                } else if (distance < innerSq) {
                    if (!NearCorner(delta.x, delta.z, sinStart, cosStart, mInner, radiusSq) &&
                        !NearCorner(delta.x, delta.z, sinEnd, cosEnd, mInner, radiusSq)) {
                        return false;
                    }
                } else {
                    if (!NearCorner(delta.x, delta.z, sinStart, cosStart, mRadius, radiusSq) &&
                        !NearCorner(delta.x, delta.z, sinEnd, cosEnd, mRadius, radiusSq)) {
                        return false;
                    }
                }
            }
            break;
        }
        case 1: {
            if (delta.z <= mStart - radius || mEnd + radius <= delta.z) {
                return false;
            }
            fx32 minWidth, maxWidth;
            if (mRadius > mInner) {
                maxWidth = mRadius;
                minWidth = mInner;
            } else {
                maxWidth = mInner;
                minWidth = mRadius;
            }
            if (delta.x <= -(maxWidth + radius) || maxWidth + radius <= delta.x) {
                return false;
            }
            if (mRadius == mInner) {
                break;
            }
            fx32 dx = mRadius - mInner;
            fx32 dz = mEnd - mStart;
            CP_SetSqrt64(Square(dx) + Square(dz));
            u16 angle   = FX_Atan2Idx(dx, dz);
            fx32 length = CP_GetSqrtResult32();
            if (delta.x < -minWidth) {
                RotateY(rotated, delta.x + mInner, 0, delta.z - mStart, angle);
                if (rotated.x <= -radius || -radius >= rotated.z || rotated.z >= length + radius) {
                    return false;
                }
                CP_SetSqrt64(Square(radius) - Square(rotated.x));
                fx32 overlap = CP_GetSqrtResult32();
                if (rotated.z + overlap <= 0 || length <= rotated.z - overlap) {
                    return false;
                }
            }
            if (minWidth < delta.x) {
                RotateY(rotated, delta.x - mInner, 0, delta.z - mStart, -(s16) FX_Atan2Idx(dx, dz));
                if (rotated.x >= radius || -radius >= rotated.z || rotated.z >= length + radius) {
                    return false;
                }
                CP_SetSqrt64(Square(radius) - Square(rotated.x));
                fx32 overlap = CP_GetSqrtResult32();
                if (rotated.z + overlap <= 0 || length <= rotated.z - overlap) {
                    return false;
                }
            }
            break;
        }
        default:
            return false;
    }
    return true;
}

cVecFx32 &cAttack::vfunc_24() {
    return mUnk_84;
}

cVecFx32 &cAttack::GetScale() {
    return mScale;
}
