#include "GliVd1vf/GliVd1vf_State.h"

#define GLI_C_xInterpolationHigh 0.98f
#define GLI_C_xInterpolationLow  0.02f
#define GLI_C_xInterpolationBias (-49152.0f)

#define M_ColorPart(ulBit, lShift, ulMask) \
    ((ulBits & (ulBit)) ? ((ulColor2 >> (lShift)) & (ulMask)) : ((ulColor1 >> (lShift)) & (ulMask)))

unsigned long GLI_InterpolatePackedColor(unsigned long ulColor1, unsigned long ulColor2, float xT)
{
    unsigned long ulBits;
    unsigned long ulColor;

    if (xT >= GLI_C_xInterpolationHigh) return ulColor2;
    if (xT <= GLI_C_xInterpolationLow) return ulColor1;

    xT = xT - GLI_C_xInterpolationBias;
    ulBits = *(unsigned long *)&xT;

    ulColor  = M_ColorPart(0x80, 1, 0x7f7f7f7f);
    ulColor += M_ColorPart(0x40, 2, 0x3f3f3f3f);
    ulColor += M_ColorPart(0x20, 3, 0x1f1f1f1f);
    ulColor += M_ColorPart(0x10, 4, 0x0f0f0f0f);
    ulColor += M_ColorPart(0x08, 5, 0x07070707);
    ulColor += M_ColorPart(0x04, 6, 0x03030303);
    ulColor += M_ColorPart(0x02, 7, 0x01010101);
    return ulColor;
}
