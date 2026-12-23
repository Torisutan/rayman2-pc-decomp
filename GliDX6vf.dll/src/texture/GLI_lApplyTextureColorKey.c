#include "GliDX6vf/GliDX6vf.h"
#include "GliDX6vf/GLI_DX6Types.h"
#include "GLI.h"

#include <string.h>

#define GLI_DDCKEY_SRCBLT 0x00000008u

typedef struct GLI_SurfaceVtbl_ForColorKey {
    void *reserved0[22];
    HRESULT (STDMETHODCALLTYPE *GetSurfaceDesc)(void *self, void *desc);
    void *reserved1[6];
    HRESULT (STDMETHODCALLTYPE *SetColorKey)(void *self, DWORD flags, GLI_DDCOLORKEY *colorKey);
} GLI_SurfaceVtbl_ForColorKey;

typedef struct GLI_Surface_ForColorKey {
    const GLI_SurfaceVtbl_ForColorKey *lpVtbl;
} GLI_Surface_ForColorKey;

int __cdecl GLI_lApplyTextureColorKey(void *texture, void *surface)
{
    GLI_Surface_ForColorKey *ddSurface = (GLI_Surface_ForColorKey *)surface;
    GLI_DDSURFACEDESC2 desc;
    GLI_DDCOLORKEY colorKey;
    DWORD redMask, greenMask, blueMask, key;
    int redShift, redAdjust, greenShift, greenAdjust, blueShift, blueAdjust;
    char *chromakey;
    HRESULT hr;

    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(desc);
    if (ddSurface->lpVtbl->GetSurfaceDesc(ddSurface, &desc) != 0)
        return 0;

    if (desc.ddpfPixelFormat.dwRGBBitCount == 8)
        return 0;

    chromakey = (char *)&((GLI_tdstTexture *)texture)->ulChromakeyColorRGBA;
    redMask   = desc.ddpfPixelFormat.dwRBitMask;
    greenMask = desc.ddpfPixelFormat.dwGBitMask;
    blueMask  = desc.ddpfPixelFormat.dwBBitMask;
    GLI_vAnalyzeColorMask(redMask, &redShift, &redAdjust);
    GLI_vAnalyzeColorMask(greenMask, &greenShift, &greenAdjust);
    GLI_vAnalyzeColorMask(blueMask, &blueShift, &blueAdjust);

    key = (((char)(chromakey[0] >> redAdjust) << redShift) & redMask) |
          (((char)(chromakey[1] >> greenAdjust) << greenShift) & greenMask) |
          (((char)(chromakey[2] >> blueAdjust) << blueShift) & blueMask);
    colorKey.dwColorSpaceLowValue  = key;
    colorKey.dwColorSpaceHighValue = key;

    hr = ddSurface->lpVtbl->SetColorKey(ddSurface, GLI_DDCKEY_SRCBLT, &colorKey);
    return hr == 0;
}
