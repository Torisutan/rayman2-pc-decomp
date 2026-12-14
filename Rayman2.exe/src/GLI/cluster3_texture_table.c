#include "GLI/cluster3_texture_table.h"
#include "GLI/GLI_globals.h"
#include "GLI/GLD.h"
#include "GLI/PixFmt.h"
#include <string.h>

#ifdef WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

#define GLI_PC_C_lMaxDefinedPixelFormat 16

#define GLI_PC_M_ulPackTexel(x) \
    ((((x) & 0xfc00ul) + ((x) & 0xf8ul) * 0x2000ul) * 0x800ul + (((x) >> 3) & 0x1f0000ul))

typedef struct GLI_PC_tdstTexelPackSrc {
    unsigned char    aucPad0[8];
    unsigned long   *pulTexelPairs;
    unsigned char    aucPad1[0x14 - 0x0C];
    unsigned char    ucFlags;
    unsigned char    aucPad1b[0x18 - 0x15];
    short            sSizeA;
    unsigned short   usSizeB;
    unsigned char    aucPad2[0x2C - 0x1C];
    unsigned long    ulKeyColour;
} GLI_PC_tdstTexelPackSrc;

#include "GLI/GLI_types.h"

typedef int cluster3_texture_table_GLI_PC_fn_vTrackMaxTextureBytes_knob0,
	cluster3_texture_table_GLI_PC_fn_vTrackMaxTextureBytes_knob1;

#include "GLI/devinfo.h"

typedef int cluster3_texture_table_GLD_vBitmapConvert16bPixelFormat_knob0,
	cluster3_texture_table_GLD_vBitmapConvert16bPixelFormat_knob1,
	cluster3_texture_table_GLD_vBitmapConvert16bPixelFormat_knob2,
	cluster3_texture_table_GLD_vBitmapConvert16bPixelFormat_knob3,
	cluster3_texture_table_GLD_vBitmapConvert16bPixelFormat_knob4,
	cluster3_texture_table_GLD_vBitmapConvert16bPixelFormat_knob5,
	cluster3_texture_table_GLD_vBitmapConvert16bPixelFormat_knob6,
	cluster3_texture_table_GLD_vBitmapConvert16bPixelFormat_knob7,
	cluster3_texture_table_GLD_vBitmapConvert16bPixelFormat_knob8,
	cluster3_texture_table_GLD_vBitmapConvert16bPixelFormat_knob9;

typedef int cluster3_texture_table_GLI_PC_ulVerifyTextureIsReallyAlpha_knob0,
	cluster3_texture_table_GLI_PC_ulVerifyTextureIsReallyAlpha_knob1;
unsigned long __cdecl GLI_PC_ulVerifyTextureIsReallyAlpha(GLI_tdstTexture *p_stTexture)
{
    unsigned long  ulAlpha = 0xFF000000u;
    unsigned int   uiCount  = (unsigned int)p_stTexture->uwHeight * (unsigned int)p_stTexture->uwWidth;

    if (uiCount > 0) {
        unsigned long *pulTexel = (unsigned long *)p_stTexture->p_vBitMap;
        do {
            ulAlpha &= *pulTexel++;
        } while (--uiCount != 0);
    }
    return ulAlpha;
}

void __cdecl GLI_PC_fn_vCompressTex565(GLI_PC_tdstTexelPackSrc *p_st, unsigned long *pulOut)
{
    unsigned long  ulFirst;
    unsigned long  ulSecond;
    unsigned long  ulCount;
    unsigned long  ulIdx;
    unsigned long *pulPair;

    if ((p_st->ucFlags & 0x2) != 0) {
        GLI_PC_fn_vPackColourKeyTexels(p_st, pulOut);
        return;
    }
    if (p_st->usSizeB == 1 && p_st->sSizeA == 1) {
        ulFirst = p_st->pulTexelPairs[0];
        *pulOut = GLI_PC_M_ulPackTexel(ulFirst) >> 16;
        return;
    }

    ulCount = (unsigned long)(((long)((unsigned long)p_st->usSizeB * (unsigned long)(unsigned short)p_st->sSizeA)) >> 1);
    ulIdx = 0;
    if (ulCount != 0) {
        do {
            pulPair = p_st->pulTexelPairs + ulIdx * 2;
            ulFirst = pulPair[0];
            ulSecond = pulPair[1];
            *pulOut = GLI_PC_M_ulPackTexel(ulSecond) + (GLI_PC_M_ulPackTexel(ulFirst) >> 16);
            pulOut++;
            ulIdx++;
        } while (ulIdx < ulCount);
    }
}

void __cdecl GLI_PC_fn_vPackColourKeyTexels(GLI_PC_tdstTexelPackSrc *p_st, unsigned long *pulOut)
{
    unsigned long  ulKey;
    unsigned long  ulKeyPacked;
    unsigned long  ulFirst;
    unsigned long  ulSecond;
    unsigned long  ulPackFirst;
    unsigned long  ulPackSecond;
    unsigned long  ulCount;
    unsigned long  ulIdx;
    unsigned long *pulPair;

    if (p_st->usSizeB == 1 && p_st->sSizeA == 1) {
        ulFirst = p_st->pulTexelPairs[0];
        *pulOut = GLI_PC_M_ulPackTexel(ulFirst) >> 16;
        return;
    }

    ulKey       = p_st->ulKeyColour;
    ulKeyPacked = GLI_PC_M_ulPackTexel(ulKey);
    ulCount     = (unsigned long)(((long)((unsigned long)p_st->usSizeB * (unsigned long)p_st->sSizeA)) >> 1);
    ulIdx       = 0;

    if (ulCount != 0) {
        do {
            pulPair = p_st->pulTexelPairs + ulIdx * 2;
            ulFirst = pulPair[0];
            ulPackFirst = GLI_PC_M_ulPackTexel(ulFirst);
            if (ulPackFirst == ulKeyPacked && ulFirst != ulKey) {
                ulPackFirst ^= 0x200000ul;
            }
            ulSecond = pulPair[1];
            ulPackSecond = GLI_PC_M_ulPackTexel(ulSecond);
            if (ulPackSecond == ulKeyPacked && ulSecond != ulKey) {
                ulPackSecond ^= 0x200000ul;
            }
            pulOut[ulIdx] = ulPackSecond + (ulPackFirst >> 16);
            ulIdx++;
        } while (ulIdx < ulCount);
    }
}
#define GLI_PC_M_ulPack4444Texel(x) \
    ((((x) & 0xf000ul) + ((x) & 0xf0ul) * 0x1000ul) * 0x100ul + ((x) & 0xf0000000ul) + (((x) >> 4) & 0xf0000ul))

void __cdecl GLI_PC_fn_vCompressTex4444(GLI_PC_tdstTexelPackSrc *p_st, unsigned long *pulOut)
{
    unsigned long  ulFirst;
    unsigned long  ulSecond;
    unsigned long  ulIdx;
    unsigned long *pulPair;

    ulIdx = 0;
    if ((((long)((unsigned long)(unsigned short)p_st->sSizeA * (unsigned long)p_st->usSizeB)) >> 1) != 0) {
        do {
            pulPair = p_st->pulTexelPairs + ulIdx * 2;
            ulFirst = pulPair[0];
            ulSecond = pulPair[1];
            *pulOut = GLI_PC_M_ulPack4444Texel(ulSecond) + (GLI_PC_M_ulPack4444Texel(ulFirst) >> 16);
            pulOut++;
            ulIdx++;
        } while (ulIdx < (unsigned long)(((long)((unsigned long)(unsigned short)p_st->sSizeA * (unsigned long)p_st->usSizeB)) >> 1));
    }
}
#define GLI_PC_M_ulPack1555Texel(x) \
    ((((x) & 0xf800ul) + ((x) & 0xf8ul) * 0x2000ul) * 0x400ul + ((x) & 0x80000000ul) + (((x) >> 3) & 0x1f0000ul))

void __cdecl GLI_PC_fn_vCompressTex1555(GLI_PC_tdstTexelPackSrc *p_st, unsigned long *pulOut)
{
    unsigned long  ulFirst;
    unsigned long  ulSecond;
    unsigned long  ulCount;
    unsigned long  ulIdx;
    unsigned long *pulPair;

    if (p_st->usSizeB == 1 && p_st->sSizeA == 1) {
        ulFirst = p_st->pulTexelPairs[0];
        *pulOut = GLI_PC_M_ulPack1555Texel(ulFirst) >> 16;
        return;
    }

    ulCount = (unsigned long)(((long)((unsigned long)p_st->usSizeB * (unsigned long)(unsigned short)p_st->sSizeA)) >> 1);
    ulIdx = 0;
    if (ulCount != 0) {
        do {
            pulPair = p_st->pulTexelPairs + ulIdx * 2;
            ulFirst = pulPair[0];
            ulSecond = pulPair[1];
            *pulOut = GLI_PC_M_ulPack1555Texel(ulSecond) + (GLI_PC_M_ulPack1555Texel(ulFirst) >> 16);
            pulOut++;
            ulIdx++;
        } while (ulIdx < ulCount);
    }
}

/* 0x0042c670 */
void __cdecl GLI_PC_fn_vReleaseTextureSlotsOfKey(unsigned char ucChannel)
{
    int i;

    for (i = 0; i < 0x400; i++) {
        if (GLI_gs_aDEFTableOfTextureMemoryChannels[i] == ucChannel) {
            GLI_gs_aDEFTableOfTextureMemoryChannels[i] = 0xc0de0005;
            GLI_gs_aDEFTableOfTextureAlreadyRead[i] = NULL;
        }
    }
}

void __cdecl GLI_PC_fn_vResetTextureSlotTables(void)
{
    int i;

    for (i = 0; i < 0x400; i++) {
        GLI_gs_aDEFTableOfTextureAlreadyRead[i] = NULL;
    }
    for (i = 0; i < 0x400; i++) {
        GLI_gs_aDEFTableOfTextureMemoryChannels[i] = 0xc0de0005;
    }
}

int __cdecl GLI_PC_fn_lSumSizeOfLoadedTextures(void)
{
    int   lTotal = 0;
    int   i;

    for (i = 0; i < 0x400; i++) {
        unsigned long ulKey = GLI_gs_aDEFTableOfTextureMemoryChannels[i];
        GLI_tdstTexture *p_stTex = GLI_gs_aDEFTableOfTextureAlreadyRead[i];

        if (ulKey != 0xC0DE0005ul && p_stTex != NULL) {
            /* 0x00504824 */
            lTotal += (*GLI_DRV_lGetSizeOfTexture)(p_stTex);
        }
    }
    return lTotal;
}
unsigned long __cdecl GLI_PC_fn_vTrackMaxTextureBytes(void)
{
    int i;
    int lMax = 0;

    for (i = 0; i < 0x400; i++) {
        if (GLI_gs_aDEFTableOfTextureMemoryChannels[i] != 0xC0DE0005ul) {
            GLI_tdstTexture *p_stTex = GLI_gs_aDEFTableOfTextureAlreadyRead[i];

            if (p_stTex != NULL) {
                int lPixels = (int)p_stTex->uwRealHeight * (int)p_stTex->uwRealWidth;
                int lBytes = lPixels * 6;

                if ((p_stTex->ulTextureCaps & GLI_C_Tex_lMAATexture) != 0) {
                    lBytes += lBytes;
                }
                if (lMax < lBytes) {
                    lMax = lBytes;
                }
            }
        }
    }
    return (unsigned long)lMax;
}

void __cdecl GLI_PC_fn_vResetAllTexturesToFullSize(void)
{
    int i;
    for (i = 0; i < 0x400; i++) {
        unsigned long ulKey = GLI_gs_aDEFTableOfTextureMemoryChannels[i];
        GLI_tdstTexture *p_stTex;

        if (ulKey == 0xC0DE0005ul) continue;

        p_stTex = GLI_gs_aDEFTableOfTextureAlreadyRead[i];
        if (p_stTex == NULL) continue;

        p_stTex->uwHeight = p_stTex->uwRealHeight;

        p_stTex = GLI_gs_aDEFTableOfTextureAlreadyRead[i];
        p_stTex->uwWidth = p_stTex->uwRealWidth;

        p_stTex = GLI_gs_aDEFTableOfTextureAlreadyRead[i];
        p_stTex->ulCompressionCounter = 0;
    }
}
