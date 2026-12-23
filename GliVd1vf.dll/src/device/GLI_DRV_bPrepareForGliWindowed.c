#include "GliVd1vf/GliVd1vf_State.h"

__declspec(dllexport) long __cdecl GLI_DRV_bPrepareForGliWindowed(HWND hwnd)
{
    DDSURFACEDESC ddsd;
    RECT rect;
    HRESULT hr;

    GLI_g_bWindowedMode = FALSE;
    GLI_g_WindowHandle = hwnd;
    hr = DirectDrawCreate(NULL, &GLI_g_lpDD, NULL);
    if (hr != DD_OK) {
        GLI_g_lpDD = NULL;
        return FALSE;
    }
    hr = GLI_g_lpDD->lpVtbl->QueryInterface(GLI_g_lpDD, &IID_IDirectDraw2, (LPVOID *)&GLI_g_lpDD2);
    if (hr != DD_OK) {
        GLI_g_bWindowedObjectsFree = TRUE;
        GLI_vReleaseWindowedObjects();
        return FALSE;
    }
    hr = GLI_g_lpDD2->lpVtbl->SetCooperativeLevel(GLI_g_lpDD2, hwnd, DDSCL_NORMAL);
    if (hr != DD_OK) {
        GLI_g_bWindowedObjectsFree = TRUE;
        GLI_vReleaseWindowedObjects();
        return FALSE;
    }

    memset(&ddsd, 0, sizeof(ddsd));
    ddsd.dwSize = sizeof(ddsd);
    ddsd.dwFlags = DDSD_CAPS;
    ddsd.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE;
    GLI_g_bWindowedObjectsFree = FALSE;
    hr = GLI_g_lpDD2->lpVtbl->CreateSurface(GLI_g_lpDD2, &ddsd, &GLI_g_lpDDSPrimary, NULL);
    if (hr != DD_OK) {
        GLI_g_bWindowedObjectsFree = TRUE;
        GLI_vReleaseWindowedObjects();
        return FALSE;
    }
    hr = GLI_g_lpDD2->lpVtbl->CreateClipper(GLI_g_lpDD2, 0, &GLI_g_lpDDClipper, NULL);
    if (hr != DD_OK) {
        GLI_g_bWindowedObjectsFree = TRUE;
        GLI_vReleaseWindowedObjects();
        return FALSE;
    }
    hr = GLI_g_lpDDClipper->lpVtbl->SetHWnd(GLI_g_lpDDClipper, 0, hwnd);
    if (hr != DD_OK) {
        GLI_g_bWindowedObjectsFree = TRUE;
        GLI_vReleaseWindowedObjects();
        return FALSE;
    }
    hr = GLI_g_lpDDSPrimary->lpVtbl->SetClipper(GLI_g_lpDDSPrimary, GLI_g_lpDDClipper);
    if (hr != DD_OK) {
        GLI_g_bWindowedObjectsFree = TRUE;
        GLI_vReleaseWindowedObjects();
        return FALSE;
    }

    GetClientRect(hwnd, &rect);
    GLI_g_bWindowedMode = TRUE;
    memset(&ddsd, 0, sizeof(ddsd));
    ddsd.dwSize = sizeof(ddsd);
    ddsd.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH;
    ddsd.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_SYSTEMMEMORY;
    GLI_vComputeWindowedSize();
    ddsd.dwHeight = GLI_g_lWindowedHeight;
    ddsd.dwWidth = GLI_g_lWindowedWidth;
    hr = GLI_g_lpDD2->lpVtbl->CreateSurface(GLI_g_lpDD2, &ddsd, &GLI_g_lpDDSCopy, NULL);
    if (hr != DD_OK) {
        GLI_g_bWindowedObjectsFree = TRUE;
        GLI_g_bWindowedMode = FALSE;
        GLI_vReleaseWindowedObjects();
        return FALSE;
    }
    grSstControl(GR_CONTROL_DEACTIVATE);
    GLI_g_bWindowedObjectsFree = TRUE;
    return TRUE;
}
