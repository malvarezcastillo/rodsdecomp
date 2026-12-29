#include "Graphics/cBase3DObject.hpp"

cBase3DObject::cBase3DObject() {}
cBase3DObject::~cBase3DObject() {}

bool cBase3DObject::Update(fx32 elapsed) {
    return true;
}
void cBase3DObject::Draw() {}
void cBase3DObject::SetMovementScale(const cVecFx32 &value) {}
void cBase3DObject::SetPosition(const cVecFx32 &position) {}
void cBase3DObject::Translate(const cVecFx32 &delta) {}
void cBase3DObject::SetScale(const cVecFx32 &scale) {}
void cBase3DObject::MoveTo(const cVecFx32 &position) {}
