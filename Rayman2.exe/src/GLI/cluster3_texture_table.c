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

#define GLI_PC_M_ulPackTexel565(x) \
    ((((x) & 0xf80000) >> 3) | (((x) & 0xfc00) << 11) | (((x) & 0xf8) << 24))
#define GLI_PC_M_ulPackTexel4444(x) \
    (((x) & 0xf0000000) | (((x) & 0xf00000) >> 4) | (((x) & 0xf000) << 8) | (((x) & 0xf0) << 20))
#define GLI_PC_M_ulPackTexel1555(x) \
    (((x) & 0x80000000) | (((x) & 0xf80000) >> 3) | (((x) & 0xf800) << 10) | (((x) & 0xf8) << 23))

#include "GLI/GLI_types.h"

#include "GLI/devinfo.h"

/* 0x0042C250 */
unsigned long __cdecl GLI_vVerifyTextureIsRealyAlpha(GLI_tdstTexture *p_stTexture)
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

void __cdecl GLI_vCompressTex565(GLI_tdstTexture *p_stTexture, unsigned long *pulOut)
{
    unsigned long *pulTexel;
    unsigned long  ulCount;
    unsigned long  ulIdx;

    if (p_stTexture->ulTextureCaps & GLI_C_Tex_lNZTexture) {
        GLI_vCompressNZTex565(p_stTexture, pulOut);
        return;
    }
    pulTexel = (unsigned long *)p_stTexture->p_vBitMap;
    if (p_stTexture->uwWidth == 1 && p_stTexture->uwHeight == 1) {
        *pulOut = GLI_PC_M_ulPackTexel565(pulTexel[0]) >> 16;
        return;
    }
    ulCount = (p_stTexture->uwWidth * p_stTexture->uwHeight) >> 1;
    for (ulIdx = 0; ulIdx < ulCount; ulIdx++) {
        pulOut[ulIdx] = GLI_PC_M_ulPackTexel565(pulTexel[2 * ulIdx + 1]) + (GLI_PC_M_ulPackTexel565(pulTexel[2 * ulIdx]) >> 16);
    }
}

void __cdecl GLI_vCompressNZTex565(GLI_tdstTexture *p_stTexture, unsigned long *pulOut)
{
    unsigned long *pulTexel;
    unsigned long  ulKey;
    unsigned long  ulKeyPacked;
    unsigned long  ulFirst;
    unsigned long  ulSecond;
    unsigned long  ulIdx;

    pulTexel = (unsigned long *)p_stTexture->p_vBitMap;
    if (p_stTexture->uwWidth == 1 && p_stTexture->uwHeight == 1) {
        *pulOut = GLI_PC_M_ulPackTexel565(pulTexel[0]) >> 16;
        return;
    }

    ulKey = p_stTexture->ulChromakeyColorRGBA;
    ulKeyPacked = GLI_PC_M_ulPackTexel565(ulKey);
    for (ulIdx = 0; ulIdx < (unsigned long)((p_stTexture->uwWidth * p_stTexture->uwHeight) >> 1); ulIdx++) {
        ulFirst = GLI_PC_M_ulPackTexel565(pulTexel[2 * ulIdx]);
        if (ulFirst == ulKeyPacked && pulTexel[2 * ulIdx] != ulKey) {
            ulFirst ^= 0x200000;
        }
        ulSecond = GLI_PC_M_ulPackTexel565(pulTexel[2 * ulIdx + 1]);
        if (ulSecond == ulKeyPacked && pulTexel[2 * ulIdx + 1] != ulKey) {
            ulSecond ^= 0x200000;
        }
        pulOut[ulIdx] = ulSecond + (ulFirst >> 16);
    }
}
void __cdecl GLI_vCompressTex4444(GLI_tdstTexture *p_stTexture, unsigned long *pulOut)
{
    unsigned long *pulTexel;
    unsigned long  ulIdx;

    pulTexel = (unsigned long *)p_stTexture->p_vBitMap;
    for (ulIdx = 0; ulIdx < (unsigned long)((p_stTexture->uwHeight * p_stTexture->uwWidth) >> 1); ulIdx++) {
        pulOut[ulIdx] = GLI_PC_M_ulPackTexel4444(pulTexel[2 * ulIdx + 1]) + (GLI_PC_M_ulPackTexel4444(pulTexel[2 * ulIdx]) >> 16);
    }
}

void __cdecl GLI_vCompressTex1555(GLI_tdstTexture *p_stTexture, unsigned long *pulOut)
{
    unsigned long *pulTexel;
    unsigned long  ulCount;
    unsigned long  ulIdx;

    pulTexel = (unsigned long *)p_stTexture->p_vBitMap;
    if (p_stTexture->uwWidth == 1 && p_stTexture->uwHeight == 1) {
        *pulOut = GLI_PC_M_ulPackTexel1555(pulTexel[0]) >> 16;
        return;
    }
    ulCount = (p_stTexture->uwWidth * p_stTexture->uwHeight) >> 1;
    for (ulIdx = 0; ulIdx < ulCount; ulIdx++) {
        pulOut[ulIdx] = GLI_PC_M_ulPackTexel1555(pulTexel[2 * ulIdx + 1]) + (GLI_PC_M_ulPackTexel1555(pulTexel[2 * ulIdx]) >> 16);
    }
}

/* 0x0042c670 */
void __cdecl GLI_fn_vUnallocTextureInChannel(unsigned char ucChannel)
{
    int i;

    for (i = 0; i < C_lMaxNumberOfTexture; i++) {
        if (GLI_gs_aDEFTableOfTextureMemoryChannels[i] == ucChannel) {
            GLI_gs_aDEFTableOfTextureMemoryChannels[i] = GLI_TEXIsUnallocated;
            GLI_gs_aDEFTableOfTextureAlreadyRead[i] = NULL;
        }
    }
}

/* 0x0042c6b0 */
void __cdecl GLI_fn_vUnallocAllTextures(void)
{
    int i;

    for (i = 0; i < C_lMaxNumberOfTexture; i++) {
        GLI_gs_aDEFTableOfTextureAlreadyRead[i] = NULL;
    }
    for (i = 0; i < C_lMaxNumberOfTexture; i++) {
        GLI_gs_aDEFTableOfTextureMemoryChannels[i] = GLI_TEXIsUnallocated;
    }
}

int __cdecl GLI_lComputeTexturesSize(void)
{
    int   lTotal = 0;
    int   i;

    for (i = 0; i < C_lMaxNumberOfTexture; i++) {
        unsigned long ulKey = GLI_gs_aDEFTableOfTextureMemoryChannels[i];

        if (ulKey != GLI_TEXIsUnallocated) {

            GLI_tdstTexture *p_stTex = GLI_gs_aDEFTableOfTextureAlreadyRead[i];

            if (p_stTex != NULL) {
                /* 0x00504824 */
                lTotal += (*GLI_DRV_lGetSizeOfTexture)(p_stTex);
            }
        }
    }
    return lTotal;
}
unsigned long __cdecl GLI_lGetBigestSizeOfTexture(void)
{
    int i;
    int lMax = 0;

    for (i = 0; i < C_lMaxNumberOfTexture; i++) {
        if (GLI_gs_aDEFTableOfTextureMemoryChannels[i] != GLI_TEXIsUnallocated &&
            GLI_gs_aDEFTableOfTextureAlreadyRead[i] != NULL) {
            int lPixels = (int)GLI_gs_aDEFTableOfTextureAlreadyRead[i]->uwRealHeight *
                          (int)GLI_gs_aDEFTableOfTextureAlreadyRead[i]->uwRealWidth;
            int lBytes = lPixels * 6;

            if ((GLI_gs_aDEFTableOfTextureAlreadyRead[i]->ulTextureCaps & GLI_C_Tex_lMAATexture) != 0) {
                lBytes += lBytes;
            }
            if (lMax < lBytes) {
                lMax = lBytes;
            }
        }
    }
    return (unsigned long)lMax;
}

void __cdecl GLI_vUnCompressExistantTexture(void)
{
    int i;
    for (i = 0; i < C_lMaxNumberOfTexture; i++) {
        unsigned long ulKey = GLI_gs_aDEFTableOfTextureMemoryChannels[i];
        GLI_tdstTexture *p_stTex;

        if (ulKey == GLI_TEXIsUnallocated) continue;

        p_stTex = GLI_gs_aDEFTableOfTextureAlreadyRead[i];
        if (p_stTex == NULL) continue;

        p_stTex->uwHeight = p_stTex->uwRealHeight;

        p_stTex = GLI_gs_aDEFTableOfTextureAlreadyRead[i];
        p_stTex->uwWidth = p_stTex->uwRealWidth;

        p_stTex = GLI_gs_aDEFTableOfTextureAlreadyRead[i];
        p_stTex->ulCompressionCounter = 0;
    }
}
