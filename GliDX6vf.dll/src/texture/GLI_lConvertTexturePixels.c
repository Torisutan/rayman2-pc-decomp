#include "GliDX6vf/GliDX6vf.h"
#include "GliDX6vf/GliDX6vf_State.h"
#include "GliDX6vf/GLI_DX6Types.h"
#include "GLI.h"

#include <string.h>

#define GLI_DDERR_WASSTILLDRAWING ((HRESULT)0x8876021cu)

#define GLI_TEXTURE_CHROMAKEYED 0x2

#define M_Texture ((GLI_tdstTexture *)textureRecord)

#define M_Channel(pixel, byte, adjust, shift, mask) \
    (((char)(((char *)(pixel))[byte] >> (adjust)) << (shift)) & (mask))

#define M_PackRGB(pixel) \
    (M_Channel(pixel, 0, redAdjust, redShift, redMask) | \
     M_Channel(pixel, 1, greenAdjust, greenShift, greenMask) | \
     M_Channel(pixel, 2, blueAdjust, blueShift, blueMask))

#define M_PackAlpha(pixel) M_Channel(pixel, 3, alphaAdjust, alphaShift, alphaMask)

int __cdecl GLI_lConvertTexturePixels(unsigned int *sourcePixels, void *surface, void *textureRecord)
{
    GLI_IDirectDrawSurface4 *ddSurface = (GLI_IDirectDrawSurface4 *)surface;
    GLI_DDSURFACEDESC2 desc;
    DWORD redMask, greenMask, blueMask, alphaMask;
    int redShift, redAdjust, greenShift, greenAdjust, blueShift, blueAdjust, alphaShift, alphaAdjust;
    long x, y;
    HRESULT hr;

    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(desc);
    do
    {
    } while (ddSurface->lpVtbl->Lock(ddSurface, NULL, &desc, 0, NULL) == GLI_DDERR_WASSTILLDRAWING);

    if (desc.ddpfPixelFormat.dwRGBBitCount == 8)
        memcpy(desc.lpSurface, sourcePixels, desc.dwWidth * desc.dwHeight);
    else
    {
        redMask   = desc.ddpfPixelFormat.dwRBitMask;
        greenMask = desc.ddpfPixelFormat.dwGBitMask;
        blueMask  = desc.ddpfPixelFormat.dwBBitMask;
        alphaMask = desc.ddpfPixelFormat.dwRGBAlphaBitMask;
        GLI_vAnalyzeColorMask(redMask, &redShift, &redAdjust);
        GLI_vAnalyzeColorMask(greenMask, &greenShift, &greenAdjust);
        GLI_vAnalyzeColorMask(blueMask, &blueShift, &blueAdjust);
        GLI_vAnalyzeColorMask(alphaMask, &alphaShift, &alphaAdjust);

        switch (desc.ddpfPixelFormat.dwRGBBitCount)
        {
        case 32:
            {
                unsigned int  *source = sourcePixels;
                unsigned char *line = (unsigned char *)desc.lpSurface;

                for (y = 0; y < (long)desc.dwHeight; y++, line += desc.lPitch)
                {
                    unsigned long *dest = (unsigned long *)line;

                    for (x = 0; x < (long)desc.dwWidth; x++)
                    {
                        *dest = M_PackRGB(source) | M_PackAlpha(source);
                        dest++;
                        source++;
                    }
                }
            }
            break;

        case 24:
            {
                unsigned int  *source = sourcePixels;
                unsigned char *line = (unsigned char *)desc.lpSurface;

                for (y = 0; y < (long)desc.dwHeight; y++, line += desc.lPitch)
                {
                    unsigned char *dest = line;

                    for (x = 0; x < (long)desc.dwWidth; x++)
                    {
                        *(unsigned long *)dest = M_PackRGB(source);
                        dest += 3;
                        source++;
                    }
                }
            }
            break;

        case 16:
            {
                unsigned int  *source = sourcePixels;
                unsigned char *line = (unsigned char *)desc.lpSurface;
                unsigned long  key;

                if (textureRecord != NULL && (M_Texture->ulTextureCaps & GLI_TEXTURE_CHROMAKEYED))
                {
                    key = M_PackRGB(&M_Texture->ulChromakeyColorRGBA);
                    for (y = 0; y < (long)desc.dwHeight; y++, line += desc.lPitch)
                    {
                        unsigned short *dest = (unsigned short *)line;

                        for (x = 0; x < (long)desc.dwWidth; x++)
                        {
                            *dest = (unsigned short)(M_PackRGB(source) | M_PackAlpha(source));

                            if ((*dest & ~alphaMask) == (unsigned short)key &&
                                ((M_Texture->ulChromakeyColorRGBA ^ *source) & 0xffffff))
                                *dest ^= 1 << greenShift;

                            else if ((*dest & ~alphaMask) == (unsigned short)key)
                                *dest &= ~alphaMask;
                            dest++;
                            source++;
                        }
                    }
                }
                else
                {
                    for (y = 0; y < (long)desc.dwHeight; y++, line += desc.lPitch)
                    {
                        unsigned short *dest = (unsigned short *)line;

                        for (x = 0; x < (long)desc.dwWidth; x++)
                        {
                            *dest = (unsigned short)(M_PackRGB(source) | M_PackAlpha(source));
                            dest++;
                            source++;
                        }
                    }
                }
            }
            break;
        }
    }

    hr = ddSurface->lpVtbl->Unlock(ddSurface, desc.lpSurface);
    return hr == 0;
}
