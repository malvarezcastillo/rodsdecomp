#include "Graphics/cVecFx32.hpp"

cVecFx32::cVecFx32() {
    x = y = z = 0;
}

cVecFx32::cVecFx32(fx32 value) {
    x = y = z = value;
}

cVecFx32::cVecFx32(fx32 x, fx32 y, fx32 z) {
    this->x = x;
    this->y = y;
    this->z = z;
}

cVecFx32::cVecFx32(const VecFx32 &value) {
    this->Set(value);
}

cVecFx32::~cVecFx32() {}

cVecFx32 &cVecFx32::Set(fx32 value) {
    x = y = z = value;
    return *this;
}

cVecFx32 &cVecFx32::Set(fx32 x, fx32 y, fx32 z) {
    this->x = x;
    this->y = y;
    this->z = z;
    return *this;
}

cVecFx32 &cVecFx32::Set(const VecFx32 &value) {
    return this->Set(value.x, value.y, value.z);
}

cVecFx32 &cVecFx32::Add(fx32 x, fx32 y, fx32 z) {
    this->x += x;
    this->y += y;
    this->z += z;
    return *this;
}

cVecFx32 &cVecFx32::Add(const VecFx32 &value) {
    return this->Add(value.x, value.y, value.z);
}

cVecFx32 &cVecFx32::Subtract(fx32 x, fx32 y, fx32 z) {
    this->x -= x;
    this->y -= y;
    this->z -= z;
    return *this;
}

cVecFx32 &cVecFx32::Subtract(const VecFx32 &value) {
    return this->Subtract(value.x, value.y, value.z);
}

cVecFx32 &cVecFx32::operator*=(fx32 scale) {
    x = FX_MUL(x, scale);
    y = FX_MUL(y, scale);
    z = FX_MUL(z, scale);
    return *this;
}

cVecFx32 &cVecFx32::operator/=(fx32 scale) {
    x = FX_Div(x, scale);
    y = FX_Div(y, scale);
    z = FX_Div(z, scale);
    return *this;
}

cVecFx32 &cVecFx32::RotateX(u16 angle) {
    ::RotateX(*this, x, y, z, angle);
    return *this;
}

cVecFx32 &cVecFx32::RotateY(u16 angle) {
    ::RotateY(*this, x, y, z, angle);
    return *this;
}

cVecFx32 &cVecFx32::Normalize() {
    VEC_Normalize(this, this);
    return *this;
}

VecFx32 operator+(const VecFx32 &lhs, const VecFx32 &rhs) {
    VecFx32 result = {lhs.x + rhs.x, lhs.y + rhs.y, lhs.z + rhs.z};
    return result;
}

VecFx32 operator-(const VecFx32 &lhs, const VecFx32 &rhs) {
    VecFx32 result = {lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z};
    return result;
}

VecFx32 operator*(const VecFx32 &value, fx32 scale) {
    VecFx32 result = {FX_MUL(value.x, scale), FX_MUL(value.y, scale), FX_MUL(value.z, scale)};
    return result;
}

bool operator==(const VecFx32 &lhs, const VecFx32 &rhs) {
    return lhs.x == rhs.x && lhs.y == rhs.y && lhs.z == rhs.z;
}

void RotateX(VecFx32 &out, fx32 x, fx32 y, fx32 z, u16 angle) {
    if (angle && (y || z)) {
        fx32 c = FX_CosIdx(angle);
        fx32 s = FX_SinIdx(angle);
        out.x  = x;
        out.y  = FX_MUL(y, c) - FX_MUL(z, s);
        out.z  = FX_MUL(y, s) + FX_MUL(z, c);
    } else {
        out.x = x;
        out.y = y;
        out.z = z;
    }
}

void RotateY(VecFx16 &out, fx16 x, fx16 y, fx16 z, u16 angle) {
    if (angle && (x || z)) {
        fx32 c = FX_CosIdx(angle);
        fx32 s = FX_SinIdx(angle);
        out.x  = FX_MUL(z, s) + FX_MUL(x, c);
        out.y  = y;
        out.z  = FX_MUL(z, c) - FX_MUL(x, s);
    } else {
        out.x = x;
        out.y = y;
        out.z = z;
    }
}

void RotateY(VecFx32 &out, fx32 x, fx32 y, fx32 z, u16 angle) {
    if (angle && (x || z)) {
        fx32 c = FX_CosIdx(angle);
        fx32 s = FX_SinIdx(angle);
        out.x  = FX_MUL(z, s) + FX_MUL(x, c);
        out.y  = y;
        out.z  = FX_MUL(z, c) - FX_MUL(x, s);
    } else {
        out.x = x;
        out.y = y;
        out.z = z;
    }
}
