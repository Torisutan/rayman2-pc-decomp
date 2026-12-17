#include "GLI/texture_mipmap.h"
#include "GLI/load.h"
#include "GLI/GLI_globals.h"
#include "GLI/GLI_types.h"

#include "GLI/texture_lifecycle.h"
#include "GLI/Init_Gli.h"
#include "GLI/cluster3_texture_table.h"
#include "GLI/Cache.h"
#include "GLI/misc_trivial.h"
#include "GLI/GLI_types.h"

#include "GLI/Memory.h"
#include "FIL/File.h"

#include "GLI/GLI_globals.h"
#include "GLI/devinfo.h"
#include "GLI/texture_mipmap.h"

/* 0x0042d1a0 */
unsigned char TEX_ucGetTextureQualityLevel(struct GLI_tdstTexture_ *p_stTexture)
{
   return( (unsigned char)p_stTexture->lTextureQuality );
}

#include "GAM/Actions/MS_Micro.h"
ACP_tdxBool fn_bMicroGetActivationFlag(MS_tdxHandleToMicro h_MS_Micro)
{
   return( h_MS_Micro->bIsActive );
}

/* 0x00501540 */
static char GLI_PC_gs_aszTexturePath[0x104];

char *__cdecl GLI_fn_szGetPathOfTexture(void)
{
    return GLI_PC_gs_aszTexturePath;
}

/* 0x0042d1c0 */
int __cdecl GLI_PC_fn_lHalveTextureWidth(struct GLI_tdstTexture_ *hTexture)
{
    int lSizeBefore;

    /* 0x00504824 */
    lSizeBefore = (*GLI_DRV_lGetSizeOfTexture)(hTexture);
    hTexture->uwWidth >>= 1;
    return lSizeBefore - (*GLI_DRV_lGetSizeOfTexture)(hTexture);
}

/* 0x0042d1f0 */
int __cdecl GLI_PC_fn_lHalveTextureHeight(struct GLI_tdstTexture_ *hTexture)
{
    int lSizeBefore;

    /* 0x00504824 */
    lSizeBefore = (*GLI_DRV_lGetSizeOfTexture)(hTexture);
    hTexture->uwHeight >>= 1;
    return lSizeBefore - (*GLI_DRV_lGetSizeOfTexture)(hTexture);
}

/* 0x0042d220 */
int __cdecl GLI_PC_fn_lHalveTextureMipBoth(struct GLI_tdstTexture_ *hTexture)
{
    int lSizeBefore;

    if (hTexture->uwHeight > 4 &&
        hTexture->uwWidth > 4)
    {
        lSizeBefore = (*GLI_DRV_lGetSizeOfTexture)(hTexture);
        hTexture->uwHeight >>= 1;
        hTexture->uwWidth >>= 1;
        hTexture->ulCompressionCounter += 1;
        return lSizeBefore - (*GLI_DRV_lGetSizeOfTexture)(hTexture);
    }
    return 0;
}

/* 0x0042D270 */
long __cdecl TEX_lComputeCompression(void)
{
    GLI_tdstTexture *p_stTex;
    long lBudget;
    long lLimit;
    long lDelta;
    long lDelta2;
    long lIdx;
    long lCredit;
    long lRound;
    unsigned long ulThreshold;
    unsigned short usDim;

    lBudget = GLI_PC_fn_lSumSizeOfLoadedTextures();
    ulThreshold = GLI_PC_g_stGliCaps.ulTextureMaxSize;
    lLimit = (long)GLI_PC_g_stGliCaps.ulTotalTextureMemory;
    if ((GLI_PC_g_stGliCaps.ulDriverCaps & GLI_PC_C_ulDrvCapsReserveTextureMemory) != 0)
        lLimit -= 0x8000;

    if ((GLI_PC_g_stGliCaps.ulTextureCaps & E_TEX_SupportNonSquare) == 0) {
        lIdx = 0;
        do {
            if (GLI_gs_aDEFTableOfTextureMemoryChannels[lIdx] != GLI_TEXIsUnallocated) {
                p_stTex = GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx];
                if (p_stTex->uwHeight < p_stTex->uwWidth) {
                    do {
                        lDelta = GLI_PC_fn_lHalveTextureWidth(p_stTex);
                        lBudget -= lDelta;
                        p_stTex = GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx];
                    } while (p_stTex->uwHeight < p_stTex->uwWidth);
                }
                p_stTex = GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx];
                if (p_stTex->uwWidth < p_stTex->uwHeight) {
                    do {
                        lDelta = GLI_PC_fn_lHalveTextureHeight(p_stTex);
                        lBudget -= lDelta;
                        p_stTex = GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx];
                    } while (p_stTex->uwWidth < p_stTex->uwHeight);
                }
                p_stTex = GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx];
                usDim = p_stTex->uwWidth;
                while (ulThreshold < usDim) {
                    lDelta = GLI_PC_fn_lHalveTextureWidth(p_stTex);
                    lDelta2 = GLI_PC_fn_lHalveTextureHeight(GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx]);
                    lBudget = (lBudget - lDelta) - lDelta2;
                    p_stTex = GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx];
                    usDim = p_stTex->uwWidth;
                }
            }
            lIdx++;
        } while (lIdx < 1024);
    } else {
        lIdx = 0;
        do {
            if (GLI_gs_aDEFTableOfTextureMemoryChannels[lIdx] != GLI_TEXIsUnallocated) {
                p_stTex = GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx];
                usDim = p_stTex->uwWidth;
                while (ulThreshold < usDim) {
                    lDelta = GLI_PC_fn_lHalveTextureWidth(p_stTex);
                    lBudget -= lDelta;
                    p_stTex = GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx];
                    usDim = p_stTex->uwWidth;
                }
            }
            lIdx++;
        } while (lIdx < 1024);
        lIdx = 0;
        do {
            if (GLI_gs_aDEFTableOfTextureMemoryChannels[lIdx] != GLI_TEXIsUnallocated) {
                p_stTex = GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx];
                usDim = p_stTex->uwHeight;
                while (ulThreshold < usDim) {
                    lDelta = GLI_PC_fn_lHalveTextureHeight(p_stTex);
                    lBudget -= lDelta;
                    p_stTex = GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx];
                    usDim = p_stTex->uwHeight;
                }
            }
            lIdx++;
        } while (lIdx < 1024);
    }

    if (lLimit != -1) {
        lCredit = 1;
        lRound = 10;
        if (lLimit < lBudget) {
            while (0 < lRound) {
                if (lCredit != 0) {
                    lCredit = lCredit - 1;
                    lIdx = 1023;
                    do {
                        if (lBudget <= lLimit)
                            break;
                        if (GLI_gs_aDEFTableOfTextureMemoryChannels[lIdx] != GLI_TEXIsUnallocated &&
                            TEX_ucGetTextureQualityLevel(GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx]) == TEX_C_QLOW) {
                            lCredit = lCredit + 1;
                            lDelta = GLI_PC_fn_lHalveTextureMipBoth(GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx]);
                            lBudget -= lDelta;
                            if (lLimit <= lBudget) {
                                lDelta = GLI_PC_fn_lHalveTextureMipBoth(GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx]);
                                lBudget -= lDelta;
                            }
                        }
                        lIdx--;
                    } while (lIdx >= 0);
                }
                lIdx = 0;
                do {
                    if (lBudget <= lLimit)
                        break;
                    if (GLI_gs_aDEFTableOfTextureMemoryChannels[lIdx] != GLI_TEXIsUnallocated &&
                        TEX_ucGetTextureQualityLevel(GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx]) != TEX_C_QLOW &&
                        TEX_ucGetTextureQualityLevel(GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx]) != TEX_C_QHIGH) {
                        lDelta = GLI_PC_fn_lHalveTextureMipBoth(GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx]);
                        lBudget -= lDelta;
                    }
                    lIdx++;
                } while (lIdx < 1024);
                lIdx = 0;
                do {
                    if (lBudget <= lLimit)
                        return 0;
                    if (GLI_gs_aDEFTableOfTextureMemoryChannels[lIdx] != GLI_TEXIsUnallocated &&
                        TEX_ucGetTextureQualityLevel(GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx]) == TEX_C_QHIGH) {
                        lDelta = GLI_PC_fn_lHalveTextureMipBoth(GLI_gs_aDEFTableOfTextureAlreadyRead[lIdx]);
                        lBudget -= lDelta;
                    }
                    lIdx++;
                } while (lIdx < 1024);
                lRound = lRound - 1;
                if (lBudget <= lLimit)
                    return 0;
            }
        }
    }
    return 0;
}
