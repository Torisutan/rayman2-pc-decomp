#include "GliDX6vf/GliDX6vf.h"
#include "GliDX6vf/GLI_DX6Types.h"
#include "GLI/PixFmt.h"

#define GLI_DDPF_ALPHAPIXELS 0x00000001

void __cdecl GLI_vDerivePixelFormatRecord(void *derivedRecord, void *pixelFormat)
{
    GLD_tdstPixelFormat *out = (GLD_tdstPixelFormat *)derivedRecord;
    GLI_DDPIXELFORMAT   *src = (GLI_DDPIXELFORMAT *)pixelFormat;

    out->xFormatNumber = 0;
    out->bAlpha        = (ACP_tdxBool)(src->dwFlags & GLI_DDPF_ALPHAPIXELS);

    out->lPixelNbBits  = src->dwRGBBitCount;
    out->ulPixelMask   = GLI_lMakeBitMask(out->lPixelNbBits);
    out->lPixelNbBytes = out->lPixelNbBits / 8;

    out->ulRedMask     = src->dwRBitMask;
    out->lRedShift     = GLI_lFindFirstSetBit(out->ulRedMask);
    out->lRedNbBits    = GLI_lBitRunLength(out->ulRedMask >> out->lRedShift);

    out->ulGreenMask   = src->dwGBitMask;
    out->lGreenShift   = GLI_lFindFirstSetBit(out->ulGreenMask);
    out->lGreenNbBits  = GLI_lBitRunLength(out->ulGreenMask >> out->lGreenShift);

    out->ulBlueMask    = src->dwBBitMask;
    out->lBlueShift    = GLI_lFindFirstSetBit(out->ulBlueMask);
    out->lBlueNbBits   = GLI_lBitRunLength(out->ulBlueMask >> out->lBlueShift);

    if (out->bAlpha)
    {
        out->ulAlphaMask  = src->dwRGBAlphaBitMask;
        out->lAlphaShift  = GLI_lFindFirstSetBit(out->ulAlphaMask);
        out->lAlphaNbBits = GLI_lBitRunLength(out->ulAlphaMask >> out->lAlphaShift);
    }
    else
    {
        out->ulAlphaMask  = 0;
        out->lAlphaShift  = 0;
        out->lAlphaNbBits = 0;
    }
}
