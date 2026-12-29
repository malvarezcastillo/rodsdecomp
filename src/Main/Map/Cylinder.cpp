#include "Map/Collision.hpp"

bool Cylinder::Intersects(const Cylinder &other) const {
    fx32 top      = mPosition.y + mHeight;
    fx32 otherTop = other.mPosition.y + other.mHeight;
    if (mPosition.y < otherTop && other.mPosition.y < top) {
        fx32 x     = mPosition.x - other.mPosition.x;
        fx32 z     = mPosition.z - other.mPosition.z;
        s64 radius = mRadius + other.mRadius;
        if ((((s64) x * x + 0x800) >> FX32_SHIFT) + (((s64) z * z + 0x800) >> FX32_SHIFT) <
            ((radius * radius + 0x800) >> FX32_SHIFT)) {
            return true;
        }
    }
    return false;
}

static inline void DrawCylinderCaps(const VecFx16 *points, bool lit) {
    const VecFx16 *circle = points;
    G3_Begin(GX_BEGIN_QUADS);
    if (lit) {
        G3_Normal(0, FX16_ONE - 1, 0);
    }
    for (u8 i = 0; i < 8; i++) {
        G3_Vtx10(0, FX16_ONE, 0);
        G3_VtxXZ(circle[0].x, circle[0].z);
        G3_VtxXZ(circle[1].x, circle[1].z);
        circle += 2;
        G3_VtxXZ(circle->x, circle->z);
    }
    G3_End();
    G3_Begin(GX_BEGIN_QUADS);
    if (lit) {
        G3_Normal(0, -FX16_ONE, 0);
    }
    for (u8 i = 0; i < 8; i++) {
        G3_Vtx10(0, 0, 0);
        G3_VtxXZ(circle[0].x, circle[0].z);
        G3_VtxXZ(circle[-1].x, circle[-1].z);
        circle -= 2;
        G3_VtxXZ(circle->x, circle->z);
    }
    G3_End();
}

static inline void DrawSides(const VecFx16 *circle) {
    G3_Begin(GX_BEGIN_QUAD_STRIP);
    const VecFx16 *point = circle;
    for (u8 i = 0; i < 17; i++, point++) {
        fx16 z;
        fx16 x;
        fx16 nx;
        fx16 nz;
        x  = point->x;
        z  = point->z;
        nx = x == FX16_ONE ? FX16_ONE - 1 : x;
        nz = z == FX16_ONE ? FX16_ONE - 1 : z;
        G3_Normal(nx, 0, nz);
        G3_Vtx10(x, FX16_ONE, z);
        G3_Vtx10(x, 0, z);
    }
    G3_End();
}
void Cylinder::Draw(GXRgb color, bool lit) const {
    VecFx16 circle[17];
    u16 angle = 0;
    for (u8 i = 0; i < 17; i++) {
        circle[i].x = FX_SinIdx(angle);
        circle[i].y = 0;
        circle[i].z = FX_CosIdx(angle);
        angle += 0x1000;
    }
    G3_Translate(mPosition.x, mPosition.y, mPosition.z);
    G3_Scale(mRadius, mHeight, mRadius);
    if (lit) {
        u8 r          = color & GX_RGB_R_MASK;
        u8 g          = (color & GX_RGB_G_MASK) >> GX_RGB_G_SHIFT;
        u8 b          = (color & GX_RGB_B_MASK) >> GX_RGB_B_SHIFT;
        GXRgb diffuse = GX_RGB(r * 6 / 8, g * 6 / 8, b * 6 / 8);
        GXRgb ambient = GX_RGB(r * 2 / 8, g * 2 / 8, b * 2 / 8);
        G3_MaterialColorDiffAmb(diffuse, ambient, FALSE);
        G3_MaterialColorSpecEmi(0, 0, FALSE);
        DrawCylinderCaps(circle, true);
        DrawSides(circle);
    } else {
        G3_Color(color);
        DrawCylinderCaps(circle, false);
        G3_Begin(GX_BEGIN_QUAD_STRIP);
        const VecFx16 *point = circle;
        for (u8 i = 0; i < 17; i++, point++) {
            G3_Vtx10(point->x, FX16_ONE, point->z);
            G3_Vtx10(point->x, 0, point->z);
        }
        G3_End();
    }
}
