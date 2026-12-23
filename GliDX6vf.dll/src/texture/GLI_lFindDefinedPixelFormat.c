#include "GliDX6vf/GliDX6vf.h"
#include "GliDX6vf/GliDX6vf_State.h"
#include "GliDX6vf/GLI_DX6Types.h"
#include "GLI/PixFmt.h"

#define GLI_DDPF_ALPHAPIXELS 0x00000001
#define GLI_DDPF_RGB         0x00000040

int __cdecl GLI_lFindDefinedPixelFormat(void *pixelFormat)
{
    GLI_DDPIXELFORMAT   *source = (GLI_DDPIXELFORMAT *)pixelFormat;
    GLD_tdstPixelFormat *definedFormat;
    int                  index;

    if ((source->dwFlags & GLI_DDPF_RGB) == 0)
        return -1;

    index = 0;
    while (1)
    {
        definedFormat = ((GLI_GetDefinedPixelFormatFunction)GLI_g_GetDefinedPixelFormat)(index);
        if (definedFormat == NULL)
            return -1;

        if (definedFormat->lPixelNbBits == (long)source->dwRGBBitCount)
        {
            if (source->dwFlags & GLI_DDPF_ALPHAPIXELS)
            {
                if (definedFormat->bAlpha && (char)GLI_lPixelFormatMasksMatch4(definedFormat, source))
                    return index;
            }
            else
            {
                if (!definedFormat->bAlpha && (char)GLI_lPixelFormatMasksMatch3(definedFormat, source))
                    return index;
            }
        }
        index++;
    }
}
