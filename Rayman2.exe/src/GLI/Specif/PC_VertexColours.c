#include "POS.h"
#include "GLI/GLI_BigGlobals.h"
#include "GLI/light.h"
#include "GLI/Specif/PC_VertexColours.h"

void __cdecl GLI_vSerialComputeVertexColorIndexedNoAlpha(GLI_tdstInternalGlobalValuesFor3dEngine *p_stThis, short sCount, short *psIdx)
{
    short        *psEnd;
    float         fBaseR;
    float         fBaseG;
    float         fBaseB;
    float         fBaseA;
    unsigned long ulAlpha;
    int           iOff;
    float         fR;
    float         fG;
    float         fB;
    unsigned long ulR;
    unsigned long ulG;
    unsigned long ulB;

    psEnd  = psIdx + sCount;
    fBaseR = p_stThis->GLI_stColorsAdd.xR + 24576.0f;
    fBaseG = p_stThis->GLI_stColorsAdd.xG + 24576.0f;
    fBaseB = p_stThis->GLI_stColorsAdd.xB + 24576.0f;
    fBaseA = p_stThis->GLI_stColorsAdd.xA + 24576.0f;
    if ((*(unsigned long *)&fBaseA & 0x400000) == 0) {
        ulAlpha = 0;
    }
    else {
        if (((*(unsigned long *)&fBaseA >> 8) & 0xff) == 0) {
            ulAlpha = *(unsigned long *)&fBaseA & 0xff;
        }
        else {
            ulAlpha = 0xff;
        }
    }

    for (; psIdx < psEnd; psIdx++) {
        iOff = *psIdx;
        fR = p_stThis->GLI_aDEF_stColorsRLID[iOff].xR * p_stThis->GLI_stColorsMul.xR + fBaseR;
        fG = p_stThis->GLI_aDEF_stColorsRLID[iOff].xG * p_stThis->GLI_stColorsMul.xG + fBaseG;
        fB = p_stThis->GLI_aDEF_stColorsRLID[iOff].xB * p_stThis->GLI_stColorsMul.xB + fBaseB;

        if ((*(unsigned long *)&fB & 0x400000) == 0) {
            ulB = 0;
        }
        else {
            if (((*(unsigned long *)&fB >> 8) & 0xff) == 0) {
                ulB = *(unsigned long *)&fB & 0xff;
            }
            else {
                ulB = 0xff;
            }
        }
        if ((*(unsigned long *)&fR & 0x400000) == 0) {
            ulR = 0;
        }
        else {
            if (((*(unsigned long *)&fR >> 8) & 0xff) == 0) {
                ulR = (*(unsigned long *)&fR & 0xff) << 16;
            }
            else {
                ulR = 0xff0000;
            }
        }
        if ((*(unsigned long *)&fG & 0x400000) == 0) {
            ulG = 0;
        }
        else {
            if (((*(unsigned long *)&fG >> 8) & 0xff) == 0) {
                ulG = (*(unsigned long *)&fG & 0xff) << 8;
            }
            else {
                ulG = 0xff00;
            }
        }
        p_stThis->GLI_ScreenPoint[iOff].ulPackedColor = (ulAlpha << 24) | ulB | ulG | ulR;
    }
}

void __cdecl GLI_vSerialComputeVertexColor2NoAlpha(GLI_tdstInternalGlobalValuesFor3dEngine *p_stThis, short sCount)
{
    float         fBaseR;
    float         fBaseG;
    float         fBaseB;
    float         fBaseA;
    unsigned long ulAlpha;
    float         fR;
    float         fG;
    float         fB;
    unsigned long ulR;
    unsigned long ulG;
    unsigned long ulB;
    GEO_tdstColor *p_stCol;
    GLI_tdstAligned2DVector *p_stOut;
    short         sLeft;

    fBaseR = p_stThis->GLI_stColorsAdd.xR + 24576.0f;
    fBaseG = p_stThis->GLI_stColorsAdd.xG + 24576.0f;
    fBaseB = p_stThis->GLI_stColorsAdd.xB + 24576.0f;
    fBaseA = p_stThis->GLI_stColorsAdd.xA + 24576.0f;
    if ((*(unsigned long *)&fBaseA & 0x400000) == 0) {
        ulAlpha = 0;
    }
    else {
        if (((*(unsigned long *)&fBaseA >> 8) & 0xff) == 0) {
            ulAlpha = *(unsigned long *)&fBaseA & 0xff;
        }
        else {
            ulAlpha = 0xff;
        }
    }

    p_stCol = p_stThis->GLI_aDEF_stColorsRLID;
    p_stOut = p_stThis->GLI_ScreenPoint;
    sLeft = sCount;
    while (sLeft != 0) {
        fR = p_stCol->xR * p_stThis->GLI_stColorsMul.xR + fBaseR;
        fG = p_stCol->xG * p_stThis->GLI_stColorsMul.xG + fBaseG;
        fB = p_stCol->xB * p_stThis->GLI_stColorsMul.xB + fBaseB;

        if ((*(unsigned long *)&fB & 0x400000) == 0) {
            ulB = 0;
        }
        else {
            if (((*(unsigned long *)&fB >> 8) & 0xff) == 0) {
                ulB = *(unsigned long *)&fB & 0xff;
            }
            else {
                ulB = 0xff;
            }
        }
        if ((*(unsigned long *)&fR & 0x400000) == 0) {
            ulR = 0;
        }
        else {
            if (((*(unsigned long *)&fR >> 8) & 0xff) == 0) {
                ulR = (*(unsigned long *)&fR & 0xff) << 16;
            }
            else {
                ulR = 0xff0000;
            }
        }
        if ((*(unsigned long *)&fG & 0x400000) == 0) {
            ulG = 0;
        }
        else {
            if (((*(unsigned long *)&fG >> 8) & 0xff) == 0) {
                ulG = (*(unsigned long *)&fG & 0xff) << 8;
            }
            else {
                ulG = 0xff00;
            }
        }
        p_stOut->ulPackedColor = (ulAlpha << 24) | ulB | ulG | ulR;

        p_stCol++;
        p_stOut++;
        sLeft--;
    }
}

void __cdecl GLI_vSerialComputeVertexColorIndexedAlpha(GLI_tdstInternalGlobalValuesFor3dEngine *p_stThis, short sCount, short *psIdx)
{
    float         fBaseR;
    float         fBaseG;
    float         fBaseB;
    float         fBaseA;
    int           iOff;
    short         sLeft;
    unsigned long ulOut;
    float         fR;
    float         fG;
    float         fB;
    float         fA;

    fBaseR = p_stThis->GLI_stColorsAdd.xR + 24576.0f;
    fBaseG = p_stThis->GLI_stColorsAdd.xG + 24576.0f;
    fBaseB = p_stThis->GLI_stColorsAdd.xB + 24576.0f;
    fBaseA = p_stThis->GLI_stColorsAdd.xA + 24576.0f;

    sLeft = sCount;
    while (sLeft != 0) {
        iOff = *psIdx;
        fR = p_stThis->GLI_aDEF_stColorsRLID[iOff].xR * p_stThis->GLI_stColorsMul.xR + fBaseR;
        fG = p_stThis->GLI_aDEF_stColorsRLID[iOff].xG * p_stThis->GLI_stColorsMul.xG + fBaseG;
        fB = p_stThis->GLI_aDEF_stColorsRLID[iOff].xB * p_stThis->GLI_stColorsMul.xB + fBaseB;
        fA = p_stThis->GLI_aDEF_stColorsRLID[iOff].xA * p_stThis->GLI_stColorsMul.xA + fBaseA;

        ulOut = 0;
        if ((*(unsigned long *)&fB & 0x400000) != 0) {
            if (((*(unsigned long *)&fB >> 8) & 0xff) == 0) {
                ulOut = *(unsigned long *)&fB & 0xff;
            }
            else {
                ulOut = 0xff;
            }
        }
        if ((*(unsigned long *)&fR & 0x400000) != 0) {
            if (((*(unsigned long *)&fR >> 8) & 0xff) == 0) {
                ulOut |= (*(unsigned long *)&fR & 0xff) << 16;
            }
            else {
                ulOut |= 0xff0000;
            }
        }
        if ((*(unsigned long *)&fG & 0x400000) != 0) {
            if (((*(unsigned long *)&fG >> 8) & 0xff) == 0) {
                ulOut |= (*(unsigned long *)&fG & 0xff) << 8;
            }
            else {
                ulOut |= 0xff00;
            }
        }
        if ((*(unsigned long *)&fA & 0x400000) != 0) {
            if (((*(unsigned long *)&fA >> 8) & 0xff) == 0) {
                ulOut |= *(unsigned long *)&fA << 24;
            }
            else {
                ulOut |= 0xff000000;
            }
        }
        p_stThis->GLI_ScreenPoint[iOff].ulPackedColor = ulOut;
        psIdx++;
        sLeft--;
    }
}

void __cdecl GLI_vSerialComputeVertexColor2Alpha(GLI_tdstInternalGlobalValuesFor3dEngine *p_stThis, short sCount)
{
    float         fBaseR;
    float         fBaseG;
    float         fBaseB;
    float         fBaseA;
    GEO_tdstColor *p_stCol;
    GLI_tdstAligned2DVector *p_stOut;
    short         sLeft;
    float         fR;
    float         fG;
    float         fB;
    float         fA;

    fBaseR = p_stThis->GLI_stColorsAdd.xR + 24576.0f;
    fBaseG = p_stThis->GLI_stColorsAdd.xG + 24576.0f;
    fBaseB = p_stThis->GLI_stColorsAdd.xB + 24576.0f;
    fBaseA = p_stThis->GLI_stColorsAdd.xA + 24576.0f;

    p_stOut = p_stThis->GLI_ScreenPoint;
    p_stCol = p_stThis->GLI_aDEF_stColorsRLID;
    sLeft = sCount;
    while (sLeft != 0) {
        p_stOut->ulPackedColor = 0;
        fR = p_stCol->xR * p_stThis->GLI_stColorsMul.xR + fBaseR;
        fG = p_stCol->xG * p_stThis->GLI_stColorsMul.xG + fBaseG;
        fB = p_stCol->xB * p_stThis->GLI_stColorsMul.xB + fBaseB;
        fA = p_stCol->xA * p_stThis->GLI_stColorsMul.xA + fBaseA;

        if ((*(unsigned long *)&fB & 0x400000) != 0) {
            if (((*(unsigned long *)&fB >> 8) & 0xff) == 0) {
                p_stOut->ulPackedColor |= *(unsigned long *)&fB & 0xff;
            }
            else {
                p_stOut->ulPackedColor |= 0xff;
            }
        }
        if ((*(unsigned long *)&fR & 0x400000) != 0) {
            if (((*(unsigned long *)&fR >> 8) & 0xff) == 0) {
                p_stOut->ulPackedColor |= (*(unsigned long *)&fR & 0xff) << 16;
            }
            else {
                p_stOut->ulPackedColor |= 0xff0000;
            }
        }
        if ((*(unsigned long *)&fG & 0x400000) != 0) {
            if (((*(unsigned long *)&fG >> 8) & 0xff) == 0) {
                p_stOut->ulPackedColor |= (*(unsigned long *)&fG & 0xff) << 8;
            }
            else {
                p_stOut->ulPackedColor |= 0xff00;
            }
        }
        if ((*(unsigned long *)&fA & 0x400000) != 0) {
            if (((*(unsigned long *)&fA >> 8) & 0xff) == 0) {
                p_stOut->ulPackedColor |= *(unsigned long *)&fA << 24;
            }
            else {
                p_stOut->ulPackedColor |= 0xff000000;
            }
        }
        p_stCol++;
        p_stOut++;
        sLeft--;
    }
}
