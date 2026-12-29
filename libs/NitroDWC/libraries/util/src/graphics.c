#include <util_private.h>

void UtilGraphics_ShowPlanes(int screen, int planes) {
    if (screen == 1) {
        GXS_SetVisiblePlane(GXS_GetVisiblePlane() | planes);
    } else {
        GX_SetVisiblePlane(GX_GetVisiblePlane() | planes);
    }
}

void UtilGraphics_HidePlanes(int screen, int planes) {
    if (screen == 1) {
        GXS_SetVisiblePlane(GXS_GetVisiblePlane() & ~planes);
    } else {
        GX_SetVisiblePlane(GX_GetVisiblePlane() & ~planes);
    }
}

void UtilGraphics_SetWindowPosition(int screen, int window, const UtilRect *rect) {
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

void UtilGraphics_SetWindowPlanes(int screen, int window, int planes, BOOL effect) {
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
