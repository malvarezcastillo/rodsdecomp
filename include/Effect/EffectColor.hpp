#pragma once

#include "Scene/cBase3DScene.hpp"

inline GXRgb GetEffectColor(cBase3DScene *scene, GXRgb color) {
    u16 b, g, r;
    r           = (color & GX_RGB_R_MASK) >> GX_RGB_R_SHIFT;
    g           = (color & GX_RGB_G_MASK) >> GX_RGB_G_SHIFT;
    b           = (color & GX_RGB_B_MASK) >> GX_RGB_B_SHIFT;
    GXRgb light = scene->GetLightColor(0);
    u16 lg, lr;
    lr = ((light & GX_RGB_R_MASK) >> GX_RGB_R_SHIFT) + 15;
    if (lr > 31) {
        lr = 31;
    }
    lg = ((light & GX_RGB_G_MASK) >> GX_RGB_G_SHIFT) + 15;
    if (lg > 31) {
        lg = 31;
    }
    u16 lb = ((light & GX_RGB_B_MASK) >> GX_RGB_B_SHIFT) + 15;
    if (lb > 31) {
        lb = 31;
    }
    u16 red   = (r + 1) * lr / 32;
    u16 green = (g + 1) * lg / 32;
    u16 blue  = (b + 1) * lb / 32;
    return GX_RGB(red, green, blue);
}
