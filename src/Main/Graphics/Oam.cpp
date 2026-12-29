#include "Graphics/Oam.hpp"

#define NNS_G2D_LIMIT_CELL_X_128
#include <nnsys/g2d.h>

#include <g2di_Mtx32.h>
#include <g2di_OamUtil.h>

void TransformOam(GXOamAttr *object, const MtxFx22 *matrix, bool doubleSize) {
    NNSG2dFVec2 translation;
    NNS_G2dGetOamTransFx32(object, &translation);
    MulMtx22(matrix, &translation, &translation);
    const GXOamShape shape = G2_GetOBJShape(object);
    int halfWidth          = NNS_G2dGetOamSizeX(&shape) >> 1;
    int halfHeight         = NNS_G2dGetOamSizeY(&shape) >> 1;
    translation.x += halfWidth * (matrix->_00 - FX32_ONE) + matrix->_10 * halfHeight;
    translation.y += halfHeight * (matrix->_11 - FX32_ONE) + matrix->_01 * halfWidth;
    if (doubleSize) {
        translation.x -= halfWidth * FX32_ONE;
        translation.y -= halfHeight * FX32_ONE;
    }
    G2_SetOBJPosition(object, (translation.x + 0x800) >> FX32_SHIFT, (translation.y + 0x800) >> FX32_SHIFT);
}
