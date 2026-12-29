#include <util_private.h>

void func_ov062_02199530(int screen, int planes) {
    if (screen == 1) {
        GXS_SetVisiblePlane(GXS_GetVisiblePlane() | planes);
    } else {
        GX_SetVisiblePlane(GX_GetVisiblePlane() | planes);
    }
}

void func_ov062_02199584(int screen, int planes) {
    if (screen == 1) {
        GXS_SetVisiblePlane(GXS_GetVisiblePlane() & ~planes);
    } else {
        GX_SetVisiblePlane(GX_GetVisiblePlane() & ~planes);
    }
}

void func_ov062_021995e0(int screen, int window, const UtilRect *rect) {
    if (screen == 1) {
        if (window == 0) {
            G2S_SetWnd0Position(rect->left, rect->top, rect->right, rect->bottom);
        } else {
            G2S_SetWnd1Position(rect->left, rect->top, rect->right, rect->bottom);
        }
    } else {
        if (window == 0) {
            G2_SetWnd0Position(rect->left, rect->top, rect->right, rect->bottom);
        } else {
            G2_SetWnd1Position(rect->left, rect->top, rect->right, rect->bottom);
        }
    }
}

void func_ov062_021996f8(int screen, int window, int planes, BOOL effect) {
    switch (window) {
        case 0:
            if (screen == 1) {
                G2S_SetWnd0InsidePlane(planes, effect);
            } else {
                G2_SetWnd0InsidePlane(planes, effect);
            }
            break;

        case 1:
            if (screen == 1) {
                G2S_SetWnd1InsidePlane(planes, effect);
            } else {
                G2_SetWnd1InsidePlane(planes, effect);
            }
            break;

        case 2:
            if (screen == 1) {
                G2S_SetWndOBJInsidePlane(planes, effect);
            } else {
                G2_SetWndOBJInsidePlane(planes, effect);
            }
            break;

        case 3:
            if (screen == 1) {
                G2S_SetWndOutsidePlane(planes, effect);
            } else {
                G2_SetWndOutsidePlane(planes, effect);
            }
            break;
    }
}
