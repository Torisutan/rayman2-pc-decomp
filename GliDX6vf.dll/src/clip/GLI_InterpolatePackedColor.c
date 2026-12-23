#include "GliDX6vf/GliDX6vf_State.h"
#include "GliDX6vf/clip_staging.h"

#define GLI_INTERP_HI       0.98f
#define GLI_INTERP_LO       0.02f
#define GLI_INTERP_BIAS   (-49152.0f)

#define M_ColorPart(bit, shift, mask) \
    ((coefBits & (bit)) ? ((color2 >> (shift)) & (mask)) : ((color1 >> (shift)) & (mask)))

unsigned int __cdecl GLI_InterpolatePackedColor(unsigned int color1,
                                                 unsigned int color2,
                                                 float coef)
{
    unsigned long coefBits;
    unsigned int  color;

    if (coef >= GLI_INTERP_HI) return color2;
    if (coef <= GLI_INTERP_LO) return color1;

    coef = coef - GLI_INTERP_BIAS;
    coefBits = *(unsigned long *)&coef;

    color  = M_ColorPart(0x80, 1, 0x7f7f7f7f);
    color += M_ColorPart(0x40, 2, 0x3f3f3f3f);
    color += M_ColorPart(0x20, 3, 0x1f1f1f1f);
    color += M_ColorPart(0x10, 4, 0x0f0f0f0f);
    color += M_ColorPart(0x08, 5, 0x07070707);
    color += M_ColorPart(0x04, 6, 0x03030303);
    color += M_ColorPart(0x02, 7, 0x01010101);
    return color;
}
