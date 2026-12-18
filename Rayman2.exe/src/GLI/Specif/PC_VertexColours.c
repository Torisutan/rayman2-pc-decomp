#include "POS/POS_types.h"
#include "GLI/GLI_BigGlobals.h"
#include "GLI/light.h"

#define GLI_PC_M_ulBits(f)        (*(unsigned long *)&(f))
#define GLI_PC_M_ulChan(f) \
    ((GLI_PC_M_ulBits(f) & 0x400000ul) == 0ul ? 0ul :   \
     (((GLI_PC_M_ulBits(f) >> 8) & 0xfful) == 0ul ? (GLI_PC_M_ulBits(f) & 0xfful) : 0xfful))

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

    psEnd  = psIdx + sCount;
    fBaseR = p_stThis->GLI_stColorsAdd.xR - -24576.0f;
    fBaseG = p_stThis->GLI_stColorsAdd.xG - -24576.0f;
    fBaseB = p_stThis->GLI_stColorsAdd.xB - -24576.0f;
    fBaseA = p_stThis->GLI_stColorsAdd.xA - -24576.0f;
    ulAlpha = GLI_PC_M_ulChan(fBaseA);

    for (; psIdx < psEnd; psIdx++) {
        iOff = (int)*psIdx;
        fR = p_stThis->GLI_aDEF_stColorsRLID[iOff].xR * p_stThis->GLI_stColorsMul.xR + fBaseR;
        fG = p_stThis->GLI_aDEF_stColorsRLID[iOff].xG * p_stThis->GLI_stColorsMul.xG + fBaseG;
        fB = p_stThis->GLI_aDEF_stColorsRLID[iOff].xB * p_stThis->GLI_stColorsMul.xB + fBaseB;
        p_stThis->GLI_ScreenPoint[iOff].ulPackedColor =
            (ulAlpha << 0x18) | GLI_PC_M_ulChan(fB) | (GLI_PC_M_ulChan(fG) << 0x8) | (GLI_PC_M_ulChan(fR) << 0x10);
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
    GEO_tdstColor *p_stCol;
    GLI_tdstAligned2DVector *p_stOut;
    short         sLeft;

    fBaseR = p_stThis->GLI_stColorsAdd.xR - -24576.0f;
    fBaseG = p_stThis->GLI_stColorsAdd.xG - -24576.0f;
    fBaseB = p_stThis->GLI_stColorsAdd.xB - -24576.0f;
    fBaseA = p_stThis->GLI_stColorsAdd.xA - -24576.0f;
    ulAlpha = GLI_PC_M_ulChan(fBaseA);

    if (sCount != 0) {
        p_stCol = p_stThis->GLI_aDEF_stColorsRLID;
        p_stOut = p_stThis->GLI_ScreenPoint;
        sLeft  = sCount;
        do {
            fR = p_stCol->xR * p_stThis->GLI_stColorsMul.xR + fBaseR;
            fG = p_stCol->xG * p_stThis->GLI_stColorsMul.xG + fBaseG;
            fB = p_stCol->xB * p_stThis->GLI_stColorsMul.xB + fBaseB;
            p_stOut->ulPackedColor = (ulAlpha << 0x18) | GLI_PC_M_ulChan(fB) | (GLI_PC_M_ulChan(fG) << 0x8) | (GLI_PC_M_ulChan(fR) << 0x10);
            p_stCol++;
            p_stOut++;
            sLeft--;
        } while (sLeft != 0);
    }
}
#define GLI_PC_M_ulAlphaRaw(f) \
    ((GLI_PC_M_ulBits(f) & 0x400000ul) == 0ul ? 0ul :   \
     (((GLI_PC_M_ulBits(f) >> 8) & 0xfful) == 0ul ? (GLI_PC_M_ulBits(f) << 24) : 0xff000000ul))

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

    fBaseR = p_stThis->GLI_stColorsAdd.xR - -24576.0f;
    fBaseG = p_stThis->GLI_stColorsAdd.xG - -24576.0f;
    fBaseB = p_stThis->GLI_stColorsAdd.xB - -24576.0f;
    fBaseA = p_stThis->GLI_stColorsAdd.xA - -24576.0f;

    if (sCount != 0) {
        sLeft = sCount;
        do {
            iOff = (int)*psIdx;
            fR = p_stThis->GLI_aDEF_stColorsRLID[iOff].xR * p_stThis->GLI_stColorsMul.xR + fBaseR;
            fG = p_stThis->GLI_aDEF_stColorsRLID[iOff].xG * p_stThis->GLI_stColorsMul.xG + fBaseG;
            fB = p_stThis->GLI_aDEF_stColorsRLID[iOff].xB * p_stThis->GLI_stColorsMul.xB + fBaseB;
            fA = p_stThis->GLI_aDEF_stColorsRLID[iOff].xA * p_stThis->GLI_stColorsMul.xA + fBaseA;
            ulOut = GLI_PC_M_ulChan(fR) << 0x10;
            ulOut = ulOut | (GLI_PC_M_ulChan(fG) << 0x8);
            ulOut = ulOut | GLI_PC_M_ulChan(fB);
            ulOut = ulOut | GLI_PC_M_ulAlphaRaw(fA);
            p_stThis->GLI_ScreenPoint[iOff].ulPackedColor = ulOut;
            psIdx++;
            sLeft--;
        } while (sLeft != 0);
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

    fBaseR = p_stThis->GLI_stColorsAdd.xR - -24576.0f;
    fBaseG = p_stThis->GLI_stColorsAdd.xG - -24576.0f;
    fBaseB = p_stThis->GLI_stColorsAdd.xB - -24576.0f;
    fBaseA = p_stThis->GLI_stColorsAdd.xA - -24576.0f;

    if (sCount != 0) {
        p_stOut = p_stThis->GLI_ScreenPoint;
        p_stCol = p_stThis->GLI_aDEF_stColorsRLID;
        sLeft  = sCount;
        do {
            p_stOut->ulPackedColor = 0;
            fR = p_stCol->xR * p_stThis->GLI_stColorsMul.xR + fBaseR;
            fG = p_stCol->xG * p_stThis->GLI_stColorsMul.xG + fBaseG;
            fB = p_stCol->xB * p_stThis->GLI_stColorsMul.xB + fBaseB;
            fA = p_stCol->xA * p_stThis->GLI_stColorsMul.xA + fBaseA;
            p_stOut->ulPackedColor = GLI_PC_M_ulChan(fR) << 0x10;
            p_stOut->ulPackedColor = p_stOut->ulPackedColor | (GLI_PC_M_ulChan(fG) << 0x8);
            p_stOut->ulPackedColor = p_stOut->ulPackedColor | GLI_PC_M_ulChan(fB);
            p_stOut->ulPackedColor = p_stOut->ulPackedColor | GLI_PC_M_ulAlphaRaw(fA);
            p_stCol++;
            p_stOut++;
            sLeft--;
        } while (sLeft != 0);
    }
}
