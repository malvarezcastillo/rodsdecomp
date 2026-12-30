#include "Character/cCharacter.hpp"
#include "Effect/EffectManager.hpp"
#include "Map/cMap.hpp"
#include "Skill/AttackManager.hpp"

#pragma thumb on

cAttack::cAttack() {
    mData              = NULL;
    mFlags             = 0;
    mId                = 255;
    mAge               = 0;
    mDelay             = 0;
    mMotion            = 255;
    mSource            = 255;
    mSkillIndex        = 255;
    mSkillId           = 255;
    mFollowedCharacter = 255;
    mKind              = 0;
    mHitAttack         = NULL;
    mHitEffect         = NULL;
    mUnk_58            = -1;
    mUnk_5C            = -1;
    mUnk_60            = 0;
    mExtraLifetime     = 0;
    mRadiusScale       = FX32_ONE;
}

cAttack::~cAttack() {}

void cAttack::Init(u8 id, const AttackData *data, const VecFx32 &position, u16 direction, bool mirror, u8 kind) {
    mData = data;
    mOrigin.Set(position);
    mDirection     = direction;
    mMirror        = mirror;
    mId            = id;
    mKind          = kind;
    mUnk_58        = -1;
    mUnk_5C        = -1;
    mAge           = 0;
    mDelay         = 0;
    mExtraLifetime = 0;
    mRadiusScale   = FX32_ONE;
    this->Update(0);
}

void cAttack::Reset() {
    mData              = NULL;
    mFlags             = 0;
    mId                = 255;
    mAge               = 0;
    mDelay             = 0;
    mSource            = 255;
    mSkillIndex        = 255;
    mSkillId           = 255;
    mFollowedCharacter = 255;
    mKind              = 0;
    mHitAttack         = NULL;
    mHitEffect         = NULL;
    mUnk_58            = -1;
    mUnk_60            = 0;
    mExtraLifetime     = 0;
    mRadiusScale       = FX32_ONE;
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
    if (mHitAttack) {
        AttackManager *manager = AttackManager::GetInstance();
        cAttack *attack        = manager->CreateAttack(mHitAttack, position, mDirection, false, mKind);
        attack->mSource        = mSource;
        attack->mMotion        = mMotion;
        if (mUnk_5C != (u32) -1) {
            attack->mUnk_58 = mUnk_5C;
        }
    }
    if (mHitEffect) {
        EffectParams params    = *mHitEffect;
        EffectManager *effects = EffectManager::GetInstance();
        effects->CreateEffect(&params, position, 0, mDirection, false, false);
    }
    if (mData->mFlags & 4) {
        mRemove = 1;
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
    if (mFollowedCharacter != 255) {
        cCharacter *target = gCharacterManager->GetCharacter(mFollowedCharacter);
        if (!target || target->mStats.GetHp() == 0) {
            mRemove = 1;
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
                if (!mRemove) {
                    this->Hit(pos, 2);
                    mRemove = 1;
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
                } else if (!mRemove) {
                    mPosition.y = ground.mHeight;
                    pos.y -= mShape.mHeight / 2;
                    this->Hit(pos, 1);
                    mRemove = 1;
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

static inline s32 SectorAngle(fx32 value) {
    return (u16) ((value + (0x8000 << FX32_SHIFT)) >> FX32_SHIFT);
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
    u16 start, end;
    s64 radiusSq, innerSq, outerSq;
    fx16 sinStart, cosStart, sinEnd, cosEnd;
    s64 z, x;
    fx32 dz, dx;
    fx32 innerRadius, outerRadius;
    fx32 minWidth, maxWidth;
    switch (mType) {
        case 0: {
            // Annular sector. Compare squared distances before checking the two radial edges.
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
                start     = SectorAngle(mStart);
                end       = SectorAngle(mEnd);
                if (start <= angle && angle <= end) {
                    break;
                }
                radiusSq       = (s64) radius * radius;
                s32 startIndex = (start >> 4) * 2;
                sinStart       = FX_SinCosTable_[startIndex];
                cosStart       = FX_SinCosTable_[startIndex + 1];
                s32 endIndex   = (end >> 4) * 2;
                sinEnd         = FX_SinCosTable_[endIndex];
                cosEnd         = FX_SinCosTable_[endIndex + 1];
                innerRadius    = mInner;
                innerSq        = (u64) innerRadius * innerRadius;
                outerRadius    = mRadius;
                outerSq        = (u64) outerRadius * outerRadius;
                if (distance >= innerSq && distance <= outerSq) {
                    // Round each component of the projection separately.
                    z          = delta.z;
                    x          = delta.x;
                    fx32 first = (fx32) ((x * sinStart + 0x800) >> FX32_SHIFT) + (fx32) ((z * cosStart + 0x800) >> FX32_SHIFT);
                    bool nearStart = first > 0 && distance - Square(first) < radiusSq;
                    fx32 second    = (fx32) ((x * sinEnd + 0x800) >> FX32_SHIFT) + (fx32) ((z * cosEnd + 0x800) >> FX32_SHIFT);
                    bool nearEnd   = false;
                    if (second > 0) {
                        nearEnd = distance - Square(second) < radiusSq;
                    }
                    if (!nearStart && !nearEnd) {
                        return false;
                    }
                } else if (distance < innerSq) {
                    fx32 xa = FX_MulInline(sinStart, innerRadius) - delta.x;
                    fx32 za = FX_MulInline(cosStart, innerRadius) - delta.z;
                    if (Square(xa) + Square(za) < radiusSq) {
                        break;
                    }
                    fx32 xb = FX_MulInline(sinEnd, innerRadius) - delta.x;
                    fx32 zb = FX_MulInline(cosEnd, innerRadius) - delta.z;
                    if (Square(xb) + Square(zb) >= radiusSq) {
                        return false;
                    }
                } else {
                    fx32 xa = FX_MulInline(sinStart, outerRadius) - delta.x;
                    fx32 za = FX_MulInline(cosStart, outerRadius) - delta.z;
                    if (Square(xa) + Square(za) < radiusSq) {
                        break;
                    }
                    fx32 xb = FX_MulInline(sinEnd, outerRadius) - delta.x;
                    fx32 zb = FX_MulInline(cosEnd, outerRadius) - delta.z;
                    if (Square(xb) + Square(zb) >= radiusSq) {
                        return false;
                    }
                }
            }
            break;
        }
        case 1: {
            // Tapered rectangle. Rotate into the frame of each sloping side.
            fx32 lower = mStart - radius, upper = mEnd + radius;
            fx32 offset = delta.z;
            if (offset <= lower || upper <= offset) {
                return false;
            }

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
            dx = mRadius - mInner;
            dz = mEnd - mStart;
            CP_SetSqrt64(Square(dx) + Square(dz));
            u16 angle   = FX_Atan2Idx(dx, dz);
            fx32 length = CP_GetSqrtResult32();
            if (delta.x < -minWidth) {
                RotateY(rotated, delta.x + mInner, 0, delta.z - mStart, angle);
                if (rotated.x > -radius && -radius < rotated.z && rotated.z < length + radius) {
                    s64 radiusSquared = Square(radius);
                    s64 xSquared      = Square(rotated.x);
                    CP_SetSqrt64(radiusSquared - xSquared);
                    fx32 overlap = CP_GetSqrtResult32();
                    if (rotated.z + overlap <= 0 || length <= rotated.z - overlap) {
                        return false;
                    }
                } else {
                    return false;
                }
            }
            if (minWidth < delta.x) {
                RotateY(rotated, delta.x - mInner, 0, delta.z - mStart, -(s16) FX_Atan2Idx(dx, dz));
                if (rotated.x < radius && -radius < rotated.z && rotated.z < length + radius) {
                    s64 radiusSquared = Square(radius);
                    s64 xSquared      = Square(rotated.x);
                    CP_SetSqrt64(radiusSquared - xSquared);
                    fx32 overlap = CP_GetSqrtResult32();
                    if (rotated.z + overlap <= 0 || length <= rotated.z - overlap) {
                        return false;
                    }
                } else {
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

cVecFx32 &cAttack::GetMovementScale() {
    return mMovementScale;
}

cVecFx32 &cAttack::GetScale() {
    return mScale;
}
