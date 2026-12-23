#include "GliDX6vf/GliDX6vf.h"
#include "GliDX6vf/GliDX6vf_State.h"
#include "GliDX6vf/GLI_DX6Types.h"

#define GLI_DDSD_CAPS_HEIGHT_WIDTH_PIXELFORMAT 0x00001007u
#define GLI_DDSD_MIPMAPCOUNT 0x00020000u

#define GLI_DDSCAPS_LOCAL_TEXTURE_MIPMAP_VIDEOMEMORY 0x10405000u
#define GLI_DDSCAPS_NONLOCAL_TEXTURE_MIPMAP_VIDEOMEMORY 0x20405000u
#define GLI_DDSCAPS_MIPMAP_COMPLEX 0x00400008u

#define GLI_DDSCAPS_LOCAL_TEXTURE_ALLOCONLOAD_VIDEOMEMORY 0x14005000u

#define M_ulDeviceCaps  (((DWORD *)GLI_g_GliCaps)[1])
#define M_ulTextureCaps (((DWORD *)GLI_g_GliCaps)[2])

#define M_GetFreeTextureMemory(freeMem) \
    GLI_QueryAvailableVidMem(GLI_g_pDirectDraw4, GLI_DDSCAPS_LOCAL_TEXTURE_MIPMAP_VIDEOMEMORY, \
                             &totalMem, &(freeMem)); \
    if (M_ulDeviceCaps & 0x2) \
    { \
        GLI_QueryAvailableVidMem(GLI_g_pDirectDraw4, GLI_DDSCAPS_NONLOCAL_TEXTURE_MIPMAP_VIDEOMEMORY, \
                                 &totalMem, &nonLocalMem); \
        (freeMem) += nonLocalMem; \
    }

#define M_ForEachSize \
    for (row = 0, width = 1; row < GLI_TEXTURE_COST_DIMENSION_COUNT; row++, width <<= 1) \
        for (column = 0, height = 1; column < GLI_TEXTURE_COST_DIMENSION_COUNT; column++, height <<= 1)

void __cdecl GLI_vSelectTextureFormats(void)
{
    GLI_DDSURFACEDESC2 surfaceDesc;
    GLI_IDirectDrawSurface4 *surface;
    DWORD width, height;
    DWORD freeBefore, freeAfter, totalMem, nonLocalMem;
    signed char format, mipmap, row, column;

    memset(&surfaceDesc, 0, sizeof(surfaceDesc));
    surfaceDesc.dwSize = sizeof(surfaceDesc);

    for (format = 0; format < GLI_TEXTURE_COST_FORMAT_COUNT; format++)
    {
        surfaceDesc.dwFlags    = GLI_DDSD_CAPS_HEIGHT_WIDTH_PIXELFORMAT;
        surfaceDesc.ddsCaps[0] = GLI_DDSCAPS_LOCAL_TEXTURE_ALLOCONLOAD_VIDEOMEMORY;
        GLI_vGetSelectedTextureFormat(format, &surfaceDesc.ddpfPixelFormat);

        for (mipmap = 0; mipmap < GLI_TEXTURE_COST_PLANE_COUNT; mipmap++)
        {
            if (mipmap)
            {
                if (!(M_ulTextureCaps & 0x4))
                {

                    M_ForEachSize
                        GLI_g_TextureMemoryCostTable[format][1][row][column] =
                            GLI_g_TextureMemoryCostTable[format][0][row][column];
                    continue;
                }
                surfaceDesc.ddsCaps[0] |= GLI_DDSCAPS_MIPMAP_COMPLEX;
                surfaceDesc.dwFlags    |= GLI_DDSD_MIPMAPCOUNT;
            }

            M_ForEachSize
            {
                surfaceDesc.dwHeight = height;
                surfaceDesc.dwWidth  = width;
                if (mipmap)
                    surfaceDesc.dwMipMapCount = (row > column ? column : row) + 1;

                M_GetFreeTextureMemory(freeBefore);
                if (GLI_g_pDirectDraw4->lpVtbl->CreateSurface(GLI_g_pDirectDraw4, &surfaceDesc, &surface, NULL) == 0 &&
                    surface != NULL)
                {
                    M_GetFreeTextureMemory(freeAfter);
                    GLI_g_TextureMemoryCostTable[format][mipmap][row][column] = freeBefore - freeAfter;
                    do
                    {
                    } while (surface->lpVtbl->Release(surface) != 0);
                }
                else
                    GLI_g_TextureMemoryCostTable[format][mipmap][row][column] = 0;
            }
        }
    }
}
