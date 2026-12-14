#include "GLI/ui_state.h"
#include "GLI/GLI_globals.h"
#include "GAM/GAM_PC_DrawLock.h"
#include "TMP/Tmp_Ext.h"
#include "ERM/CpaError.h"
#include "FIL/File.h"
#include "GLD/GLD_Pub.h"
#include "GLI/GLD.h"
#include <string.h>
#include "GLI/ui_reset_redraw.h"
#include "GLI/misc_trivial.h"

#define GLI_PC_g_lOverlayBufferSize  (GLI_PC_g_stProgressUi.lBufferSize)
#define GLI_PC_g_p_vOverlayBuffer    (GLI_PC_g_stProgressUi.p_vBuffer)
#define GLI_PC_g_lOverlayBufferDimC  (GLI_PC_g_stProgressUi.lBufferDimC)
#define GLI_PC_g_lOverlayBufferDim8  (GLI_PC_g_stProgressUi.lBufferDim8)

#include "GLI/PixFmt.h"
#include "GLI/Init_Gli_helpers.h"
#include "GLI/cluster3_texture_table.h"
#include "GLI/Memory.h"
#include "GLI/Texture.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static const unsigned long  k_xBP_One_bits      = 0x3F800000UL;       /* 0x0049c9a8 */

#define M_U64(hi, lo) (((unsigned __int64)(hi) << 32) | (unsigned __int64)(lo))
static const unsigned __int64 k_dBP_RecipFF_bits = M_U64(0x3F701010UL, 0x10101010UL); /* 0x0049c9b0 */
static const unsigned long  k_xBP_255_bits      = 0x437F0000UL;       /* 0x0049c9b8 */
static const unsigned __int64 k_dBP_One_bits    = M_U64(0x3FF00000UL, 0x00000000UL); /* 0x0049c9c0 */
static const unsigned __int64 k_dBP_Neg255_bits = M_U64(0xC06FE000UL, 0x00000000UL); /* 0x0049c9c8 */
#define GLI_BP_K_xOne     (*(const float  *)&k_xBP_One_bits)
#define GLI_BP_K_dRecipFF (*(const double *)&k_dBP_RecipFF_bits)
#define GLI_BP_K_x255     (*(const float  *)&k_xBP_255_bits)
#define GLI_BP_K_dOne     (*(const double *)&k_dBP_One_bits)
#define GLI_BP_K_dNeg255  (*(const double *)&k_dBP_Neg255_bits)
#include "GAM/GAM_globals.h"
#define GLI_PC_p_hCdFallbackFile (&GLI_PC_g_hCdFallbackFile)
#include "GLI/Init_Gli.h"

static const char GLI_CD_szInsertMsg[] = "Please insert the CD";

static const char GLI_CD_szPathFmt[]   = "%c\\\\%s";

#include "GLI/CdFileLoader.h"

void __cdecl GLI_PC_fn_vResetAndLoadProgressUiImage(struct GLI_PC_stProgressUi *p_stUiObject, char *p_szName, int iFmt);

void __cdecl GLI_PC_fn_vFirstInitUiState(void)
{
    GLI_PC_g_ucRandomPickEnabled = 0;

    if (GLI_PC_g_ucErrorChannelId == 0xff) {
        GLI_PC_g_ucErrorChannelId = Erm_fn_ucInitErrMsg();
    }
}

void __cdecl VIG_fn_vInitVignette(void)
{

    GLD_tdstViewportAttributes stViewAttrib;
    unsigned long ulSize;

    GAM_PC_M_ulWaitDrawSemaphore((HANDLE)GLI_PC_g_hOverlaySemaphore);

    FIL_fn_vInitGlobalHandleToFileInConcatFile();

    GLD_bGetViewportAttributes(GLI_PC_g_uwOverlayDevice,
                               GLI_PC_g_uwOverlayViewport,
                               &stViewAttrib);

    ulSize = stViewAttrib.dwWidth * stViewAttrib.dwHeight * 2;
    GLI_PC_g_lOverlayBufferSize = (long)ulSize;
    GLI_PC_g_p_vOverlayBuffer   = TMP_fnp_vMalloc(ulSize);
    GLI_PC_g_lOverlayBufferDimC = (long)stViewAttrib.dwWidth;
    GLI_PC_g_lOverlayBufferDim8 = (long)stViewAttrib.dwHeight;

    GAM_PC_M_bReleaseDrawSemaphore((HANDLE)GLI_PC_g_hOverlaySemaphore);
}

void __cdecl GLI_PC_fn_vOpenFileWithCdFallback(char *path)
{
    char  szSaved[256];
    void *pHandle;

    pHandle = FIL_fn_vOpenConcatFile(path);
    *GLI_PC_p_hCdFallbackFile = pHandle;

    if (pHandle == NULL) {
        strcpy(szSaved, path);
        sprintf(path,
                GLI_CD_szPathFmt,
                (int)g_cCDROM,
                szSaved);
        pHandle = FIL_fn_vOpenConcatFile(path);
        *GLI_PC_p_hCdFallbackFile = pHandle;

        while (pHandle == NULL) {
            int iRc = Erm_fn_iMessageBox(
                (char *)GLI_CD_szInsertMsg,
                (char *)GLI_CD_szInsertMsg,
                0x40035u);
            if (iRc == 2) {
                GLI_FatalExitOrSleep();
            }
            pHandle = FIL_fn_vOpenConcatFile(path);
            *GLI_PC_p_hCdFallbackFile = pHandle;
        }

        strcpy(path, szSaved);
    }
}
void __cdecl VIG_fn_vCloseBigFileVignette(void)
{
    FIL_fn_vCloseConcatFile(&GLI_PC_g_hCdFallbackFile);
    FIL_fn_vFreeGlobalHandleToFileInConcatFile();
}

void __cdecl GLI_PC_fn_vSetOverlayDevice(unsigned short p_uArg1, unsigned short p_uArg2, void *h_pGdiHandle)
{
    GLI_PC_g_uwOverlayDevice   = p_uArg1;
    GLI_PC_g_uwOverlayViewport = p_uArg2;
    GLI_PC_g_hOverlaySemaphore = h_pGdiHandle;
}

void __cdecl GLI_PC_fn_vShowProgressUiIfOverlay(void)
{
    if (GLI_PC_g_p_vOverlayBuffer != (void *)0) {
        GLI_PC_fn_vShowProgressUiImage(&GLI_PC_g_stProgressUi);
    }
}

/* 0x0045ee10 */
void __cdecl GLI_PC_fn_vShowProgressUiImage(struct GLI_PC_stProgressUi *p_stUiObject)
{
    GLD_tdstViewportAttributes stViewAttrib;

    if (_stricmp(p_stUiObject->szName, GLI_PC_g_stProgressUi.szName) != 0) {
        GLI_PC_fn_vResetAndLoadProgressUiImage(p_stUiObject, p_stUiObject->szName, p_stUiObject->lFormatKind);
    }
    GAM_PC_M_ulWaitDrawSemaphore((HANDLE)GLI_PC_g_hOverlaySemaphore);
    GLD_bGetViewportAttributes(GLI_PC_g_uwOverlayDevice, GLI_PC_g_uwOverlayViewport, &stViewAttrib);
    GLI_PC_fn_vWrite16bBitmapToBackBuffer(p_stUiObject->p_vBuffer,
                                          p_stUiObject->lBufferDimC,
                                          p_stUiObject->lBufferDim8,
                                          stViewAttrib.dwLeftInPixForClip, stViewAttrib.dwTopInPixForClip,
                                          stViewAttrib.dwRightInPixForClip, stViewAttrib.dwBottomInPixForClip);
    GLD_bFlipDeviceWithSynchro(GLI_PC_g_uwOverlayDevice, 0xff);
    GAM_PC_M_bReleaseDrawSemaphore((HANDLE)GLI_PC_g_hOverlaySemaphore);
}

/* 0x0045eed0 */
void __cdecl GLI_RefreshUiSurfaceIfVisible(GLI_PC_tdstProgressUi *p_stUi)
{
    GLD_tdstViewportAttributes stViewAttr;
    unsigned long ulCurPos;
    unsigned long ulLastPos;
    void *hSemaphore;

    if (_stricmp(p_stUi->szName, GLI_PC_g_stProgressUi.szName) != 0) {
        GLI_PC_fn_vResetAndLoadProgressUiImage(p_stUi, p_stUi->szName, p_stUi->lFormatKind);
    }
    if (p_stUi->ucProgressBarEnabled == 0) {
        return;
    }
    ulCurPos = p_stUi->ulProgressBarCurPos;
    ulLastPos = p_stUi->ulProgressBarLastPos;
    if (ulCurPos <= ulLastPos) {
        return;
    }
    hSemaphore = GLI_PC_g_hOverlaySemaphore;
    GAM_PC_M_ulWaitDrawSemaphore(hSemaphore);
    GLD_bGetViewportAttributes(GLI_PC_g_uwOverlayDevice, GLI_PC_g_uwOverlayViewport, &stViewAttr);
    GLI_PC_fn_vWrite16bBitmapToBackBuffer(p_stUi->p_vBuffer, p_stUi->lBufferDimC, p_stUi->lBufferDim8,
                                          stViewAttr.dwLeftInPixForClip, stViewAttr.dwTopInPixForClip,
                                          stViewAttr.dwRightInPixForClip, stViewAttr.dwBottomInPixForClip);
    GLD_bFlipDeviceWithSynchro(GLI_PC_g_uwOverlayDevice, C_NoSynchro);
    hSemaphore = GLI_PC_g_hOverlaySemaphore;
    GAM_PC_M_bReleaseDrawSemaphore(hSemaphore);
}

/* 0x0045efb0 */
void __cdecl GLI_RefreshUiSurfaceUnsynchronized(GLI_PC_tdstProgressUi *p_stUi)
{
    GLD_tdstViewportAttributes stViewAttr;

    if (_stricmp(p_stUi->szName, GLI_PC_g_stProgressUi.szName) != 0) {
        GLI_PC_fn_vResetAndLoadProgressUiImage(p_stUi, p_stUi->szName, p_stUi->lFormatKind);
    }
    GLD_bGetViewportAttributes(GLI_PC_g_uwOverlayDevice, GLI_PC_g_uwOverlayViewport, &stViewAttr);
    GLI_PC_fn_vWrite16bBitmapToBackBuffer(p_stUi->p_vBuffer, p_stUi->lBufferDimC, p_stUi->lBufferDim8,
                                          stViewAttr.dwLeftInPixForClip, stViewAttr.dwTopInPixForClip,
                                          stViewAttr.dwRightInPixForClip, stViewAttr.dwBottomInPixForClip);
}
void __cdecl GLI_BlendPixelIntoUiSurface(GLI_PC_tdstProgressUi *p_stUi,
                                         int x,
                                         int y,
                                         float *p_xBlendDesc)
{
    GLD_tdstPixelFormat   *p_stPf;
    unsigned char         *pucBuf;
    unsigned char         *pucPix;
    unsigned short        *pusPix;
    unsigned long          ulIdx;
    unsigned long          ulPix;
    unsigned long          ulOut;
    long                   lWidth;
    long                   lFormat;
    long                   lOld;
    long                   lT1;
    long                   lG8;
    long                   lB8;
    unsigned char          ucTerm0;
    unsigned char          ucTerm1;
    unsigned char          ucTerm2;
    float                  xA0;
    float                  xA1;
    float                  xA2;
    float                  xA3;
    float                  xOneMinusA3f;
    float                  xTerm2f;
    double                 dOneMinusA3;
    double                 dRecipFF;
    double                 dTerm0;
    double                 dTerm1;
    double                 dTerm2;

    if (x < 0 || x >= p_stUi->lBufferDimC || y < 0 || y >= p_stUi->lBufferDim8) {
        return;
    }
    lWidth = p_stUi->lBufferDimC;
    lFormat = p_stUi->lFormatKind;
    pucBuf = (unsigned char *)p_stUi->p_vBuffer;
    ulIdx = (unsigned long)(y * lWidth + x);
    xA0 = p_xBlendDesc[0];
    xA1 = p_xBlendDesc[1];
    xA2 = p_xBlendDesc[2];
    xA3 = p_xBlendDesc[3];

    if (lFormat == 1) {
        pucPix = pucBuf + ulIdx * 4;
        dOneMinusA3 = (double)GLI_BP_K_xOne - (double)xA3;
        dRecipFF = GLI_BP_K_dRecipFF;
        dTerm0 = (double)xA0 * dOneMinusA3 + ((double)pucPix[0] * dRecipFF) * (double)xA3;
        dTerm1 = (double)xA1 * dOneMinusA3 + ((double)pucPix[1] * dRecipFF) * (double)xA3;
        dTerm2 = (double)xA2 * dOneMinusA3 + ((double)pucPix[2] * dRecipFF) * (double)xA3;
        xTerm2f = (float)dTerm2;
        pucPix[0] = (unsigned char)(long)(dTerm0 * GLI_BP_K_x255);
        pucPix[1] = (unsigned char)(long)(dTerm1 * GLI_BP_K_x255);
        pucPix[2] = (unsigned char)(long)((double)xTerm2f * GLI_BP_K_x255);
        return;
    }

    if (lFormat == 2) {
        p_stPf = &p_stUi->stPixelFormat;
        pusPix = (unsigned short *)pucBuf + ulIdx;
        ulPix = (unsigned long)*pusPix;
        dOneMinusA3 = GLI_BP_K_dOne - (double)xA3;

        lOld = (long)(((ulPix & p_stPf->ulBlueMask) >> p_stPf->lBlueShift)
                      << (8 - p_stPf->lBlueNbBits));
        ucTerm2 = (unsigned char)(long)((double)lOld * (double)xA3
                                        - ((double)xA2 * dOneMinusA3) * GLI_BP_K_dNeg255);

        lOld = (long)(((ulPix & p_stPf->ulGreenMask) >> p_stPf->lGreenShift)
                      << (8 - p_stPf->lGreenNbBits));
        ucTerm1 = (unsigned char)(long)((double)lOld * (double)xA3
                                        - ((double)xA1 * dOneMinusA3) * GLI_BP_K_dNeg255);

        lOld = (long)(((ulPix & p_stPf->ulRedMask) >> p_stPf->lRedShift)
                      << (8 - p_stPf->lRedNbBits));
        ucTerm0 = (unsigned char)(long)((double)lOld * (double)xA3
                                        - ((double)xA0 * dOneMinusA3) * GLI_BP_K_dNeg255);

        ulOut = (((unsigned long)ucTerm0 >> (8 - p_stPf->lRedNbBits)) << p_stPf->lRedShift)
              | (((unsigned long)ucTerm1 >> (8 - p_stPf->lGreenNbBits)) << p_stPf->lGreenShift)
              | (((unsigned long)ucTerm2 >> (8 - p_stPf->lBlueNbBits)) << p_stPf->lBlueShift);
        *pusPix = (unsigned short)(ulOut & 0xffffu);
        return;
    }

    if (lFormat == 3) {
        pucPix = pucBuf + ulIdx * 2;
        ulPix = (unsigned long)pucPix[0] | ((unsigned long)pucPix[1] << 8);
        lT1 = (long)((ulPix >> 7) & 0xf8u);
        lG8 = (long)((ulPix >> 3) & 0x7cu);
        lB8 = (long)((ulPix & 0x1fu) << 3);
        xOneMinusA3f = (float)((double)GLI_BP_K_xOne - (double)xA3);
        dRecipFF = GLI_BP_K_dRecipFF;
        dTerm0 = ((double)lB8 * dRecipFF) * (double)xA3 + (double)xA0 * (double)xOneMinusA3f;
        dTerm1 = ((double)lG8 * dRecipFF) * (double)xA3 + (double)xA1 * (double)xOneMinusA3f;
        dTerm2 = ((double)lT1 * dRecipFF) * (double)xA3 + (double)xA2 * (double)xOneMinusA3f;
        ucTerm2 = (unsigned char)(long)(dTerm2 * GLI_BP_K_x255);
        ucTerm1 = (unsigned char)(long)(dTerm1 * GLI_BP_K_x255);
        ucTerm0 = (unsigned char)(long)(dTerm0 * GLI_BP_K_x255);
        ulOut = ((((unsigned long)ucTerm2 & 0xf8u) << 5)
                 + ((unsigned long)ucTerm1 & 0xf8u)) * 4u
              + ((unsigned long)ucTerm0 >> 3);
        pucPix[0] = (unsigned char)(ulOut & 0xffu);
        pucPix[1] = (unsigned char)((ulOut >> 8) & 0xffu);
        return;
    }
}

/* 0x0045f420 */
void __cdecl GLI_DrawProgressBarFrameAndFill(GLI_PC_tdstProgressUi *p_stUi)
{
    float *p_xBlend;
    unsigned long ulX;
    unsigned long ulY;
    unsigned long ulXEnd;
    unsigned long ulYEnd;
    long lYTop;
    long lYBottom;

    if (GLI_PC_g_lProgressBarDivisor == 0) {
        GLI_PC_g_lProgressBarDivisor = 100;
    }
    ulY = (unsigned long)p_stUi->lBarYStart;
    ulYEnd = (unsigned long)p_stUi->lBarYEnd;
    if (ulY <= ulYEnd) {
        do {
            ulX = (unsigned long)p_stUi->lBarXStart;
            ulXEnd = (unsigned long)p_stUi->lBarXEnd;
            if (ulX <= ulXEnd) {
                p_xBlend = p_stUi->a_xBackgroundBlend;
                do {
                    GLI_BlendPixelIntoUiSurface(p_stUi, (int)ulX, (int)ulY, p_xBlend);
                    ulXEnd = (unsigned long)p_stUi->lBarXEnd;
                    ulX++;
                } while (ulX <= ulXEnd);
            }
            ulYEnd = (unsigned long)p_stUi->lBarYEnd;
            ulY++;
        } while (ulY <= ulYEnd);
    }
    ulX = (unsigned long)p_stUi->lBarXStart + 1;
    ulXEnd = (unsigned long)p_stUi->lBarXEnd - 1;
    if (ulX <= ulXEnd) {
        p_xBlend = p_stUi->a_xBorderBlend;
        do {
            lYTop = p_stUi->lBarYStart;
            GLI_BlendPixelIntoUiSurface(p_stUi, (int)ulX, lYTop, p_xBlend);
            lYBottom = p_stUi->lBarYEnd;
            GLI_BlendPixelIntoUiSurface(p_stUi, (int)ulX, lYBottom, p_xBlend);
            ulXEnd = (unsigned long)p_stUi->lBarXEnd - 1;
            ulX++;
        } while (ulX <= ulXEnd);
    }
    ulY = (unsigned long)p_stUi->lBarYStart;
    ulYEnd = (unsigned long)p_stUi->lBarYEnd;
    if (ulY <= ulYEnd) {
        p_xBlend = p_stUi->a_xBorderBlend;
        do {
            lYTop = p_stUi->lBarXStart;
            GLI_BlendPixelIntoUiSurface(p_stUi, lYTop, (int)ulY, p_xBlend);
            lYBottom = p_stUi->lBarXEnd;
            GLI_BlendPixelIntoUiSurface(p_stUi, lYBottom, (int)ulY, p_xBlend);
            ulYEnd = (unsigned long)p_stUi->lBarYEnd;
            ulY++;
        } while (ulY <= ulYEnd);
    }
    GLI_FillProgressBarSpan(&GLI_PC_g_stProgressUi, 0, GLI_PC_g_lProgressBarCurPos);
}

/* 0x0045f530 */
void __cdecl GLI_FillProgressBarSpan(GLI_PC_tdstProgressUi *p_stUi,
                                     unsigned int old_progress,
                                     unsigned int new_progress)
{
    float (*pxCorner)[4];
    float a_xDesc[4];
    float xDiv;
    float xW2Pf;
    float xW2Qf;
    float xQRf;
    double dDiv;
    long lXStart;
    long lXEnd;
    long lYStart;
    long lYEnd;
    long lWidth;
    long lHeight;
    long lY;
    long lRowOff;
    long lHRem;
    long lRowW;
    long lW2;
    long lX;
    long lXLimit;
    long lP;
    long lQ;
    long lW2P;
    long lW2Q;
    long lPR;
    long lQR;

    if (old_progress >= new_progress) {
        return;
    }
    pxCorner = p_stUi->a_xCornerBlend;
    lXStart = p_stUi->lBarXStart;
    lXEnd = p_stUi->lBarXEnd;
    lYStart = p_stUi->lBarYStart;
    lYEnd = p_stUi->lBarYEnd;
    lWidth = lXEnd - lXStart;
    lHeight = lYEnd - lYStart;
    lY = lYStart + 2;

    while ((unsigned long)lY <= (unsigned long)(lYEnd - 2)) {
        lRowOff = lY - p_stUi->lBarYStart;
        lHRem = lYEnd - lY;
        lX = (long)((unsigned long)old_progress + (unsigned long)lXStart + 2u);
        lXLimit = (long)((unsigned long)new_progress + (unsigned long)lXStart + 1u);
        if ((unsigned long)lX <= (unsigned long)lXLimit) {
            lRowW = lHeight - lRowOff;
            lW2 = lHeight - lHRem;
            xDiv = (float)(lHeight * lWidth);
            dDiv = (double)xDiv;
            do {
                lXEnd = p_stUi->lBarXEnd;
                lP = lWidth - (lXEnd - lX);
                lQ = lWidth - (lX - lXStart);
                lW2P = lW2 * lP;
                lW2Q = lW2 * lQ;
                lPR = lP * lRowW;
                lQR = lQ * lRowW;
                xW2Pf = (float)lW2P;
                xW2Qf = (float)lW2Q;
                xQRf = (float)lQR;

                a_xDesc[0] = (float)(((((double)lW2P * pxCorner[3][0]) / dDiv
                                       + ((double)lW2Q * pxCorner[2][0]) / dDiv)
                                       + ((double)lPR * pxCorner[1][0]) / dDiv)
                                       + ((double)xQRf * pxCorner[0][0]) / dDiv);
                a_xDesc[1] = (float)(((((double)xW2Pf * pxCorner[3][1]) / dDiv
                                       + ((double)xW2Qf * pxCorner[2][1]) / dDiv)
                                       + ((double)lQR * pxCorner[0][1]) / dDiv)
                                       + ((double)lPR * pxCorner[1][1]) / dDiv);
                a_xDesc[2] = (float)(((((double)xW2Qf * pxCorner[2][2]) / dDiv
                                       + ((double)xW2Pf * pxCorner[3][2]) / dDiv)
                                       + ((double)xQRf * pxCorner[0][2]) / dDiv)
                                       + ((double)lPR * pxCorner[1][2]) / dDiv);
                a_xDesc[3] = (float)(((((double)lPR * pxCorner[1][3]) / dDiv
                                       + ((double)xQRf * pxCorner[0][3]) / dDiv)
                                       + ((double)xW2Pf * pxCorner[3][3]) / dDiv)
                                       + ((double)xW2Qf * pxCorner[2][3]) / dDiv);

                if ((unsigned long)lX <= (unsigned long)(lXEnd - 2)) {
                    GLI_BlendPixelIntoUiSurface(p_stUi, (int)lX, (int)lY, a_xDesc);
                }
                lXStart = p_stUi->lBarXStart;
                lX++;
            } while ((unsigned long)lX <= (unsigned long)(new_progress + (unsigned long)lXStart + 1u));
        }
        lYEnd = p_stUi->lBarYEnd;
        lY++;
    }
}

/* 0x0045f7e0 */
unsigned int __cdecl GLI_AddToProgressBar(int lIncrement)
{
    unsigned long ulStart;
    unsigned char ucEnabled;
    unsigned long ulSpan;
    unsigned long ulAccum;
    unsigned long ulNewPos;
    unsigned long ulLastPos;

    ulStart = GLI_PC_g_lProgressBarStart;
    ucEnabled = GLI_PC_g_bProgressBarEnabled;
    ulSpan = GLI_PC_g_lProgressBarEnd - ulStart - 3;
    if (ucEnabled != 0) {
        ulLastPos = GLI_PC_g_lProgressBarLastPos;
        ulAccum = GLI_PC_g_lProgressBarAccum + (unsigned long)lIncrement;
        ulNewPos = (ulSpan * ulAccum) / GLI_PC_g_lProgressBarDivisor;
        GLI_PC_g_lProgressBarAccum = ulAccum;
        GLI_PC_g_lProgressBarCurPos = ulNewPos;
        if (ulNewPos > ulLastPos && ulNewPos - ulLastPos > (ulSpan / 10) / 5) {
            GLI_FillProgressBarSpan(&GLI_PC_g_stProgressUi, ulLastPos, ulNewPos);
            GLI_RefreshUiSurfaceIfVisible(&GLI_PC_g_stProgressUi);
            GLI_PC_g_lProgressBarLastPos = GLI_PC_g_lProgressBarCurPos;
        }
    }
    return ulNewPos;
}

void __cdecl VIG_fn_vLoadBMPVignette(struct GLI_PC_stProgressUi *p_stUiObject, char *p_szName, int iFmt)
{
    char                  szFile[260];
    char                  szFile2[260];
    char                 *p_szOut;
    short                 sLo;
    short                 sHi;
    short                 sLo2;
    short                 sHi2;
    short                 sPick;
    GLD_tdstPixelFormat   stDevFmt;
    FIL_tdstGF            stGF;
    char                 *p_szDot;

    p_szOut = szFile;
    if (iFmt != 1 && iFmt != 2 && iFmt != 3)
    {
        Erm_fn_ClearLastError(0);
        Erm_fn_v_UpdateLastError(10, GLI_PC_g_ucErrorChannelId, 0, 6, -1, 0xff, 0xff, NULL);
    }
    if (GLI_PC_fn_szStristr(p_szName, "Random") != NULL)
    {
        sscanf(p_szName, "Random<%[^,],%hi,%hi,%[^,],%hi,%hi>",
               szFile, &sLo, &sHi, szFile2, &sLo2, &sHi2);
        if (GLI_PC_g_ucRandomPickEnabled != 0)
        {
            sHi = sHi2;
            sLo = sLo2;
            p_szOut = szFile2;
        }
        sPick = sHi;
        if (sHi != sLo)
        {
            srand((unsigned int)time(NULL));
            sPick = (short)((rand() * (sHi - sLo)) / 0x7fff + sLo);
        }
        sprintf(p_szOut, "%s%02d.gf", p_szOut, sPick);
    }
    else
    {
        strcpy(szFile, p_szName);
        p_szDot = strrchr(szFile, '.');
        strcpy(p_szDot, ".gf");
    }
    FIL_fn_vLoadGFFromConcatFileWithoutInvertPicture(GLI_PC_g_hCdFallbackFile, FIL_PC_fn_szGetDirectoryOfVignettes(), p_szOut, &stGF);
    if (stGF.p_ucBitMap != NULL)
        GLI_PC_g_p_ucLoadingScreenBitmap = stGF.p_ucBitMap;
    p_stUiObject->p_vBuffer = GLI_PC_g_stProgressUi.p_vBuffer;
    strcpy(GLI_PC_g_stProgressUi.szName, p_szOut);
    GLD_vYInvertBitmap24b(GLI_PC_g_p_ucLoadingScreenBitmap, 0x280, 0x1e0);
    GLD_bGetPixelFormatOfDevice(&stDevFmt, (short)GLI_PC_g_uwOverlayDevice, (short)GLI_PC_g_uwOverlayViewport);
    if (stDevFmt.lPixelNbBits == 0x20)
    {
        GLI_PC_g_stProgressUi.lFormatKind = 0;
        GLD_vSetDefinedPixelFormat(&GLI_PC_g_stProgressUi.stPixelFormat, 5);
        memcpy(GLI_PC_g_stProgressUi.p_vBuffer, GLI_PC_g_p_ucLoadingScreenBitmap,
               (size_t)GLI_PC_g_stProgressUi.lBufferSize);
    }
    else if (stDevFmt.lPixelNbBits == 0x10)
    {
        if (GLI_PC_g_stProgressUi.lBufferDimC == 0x280 && GLI_PC_g_stProgressUi.lBufferDim8 == 0x1e0)
            GLD_vBitmapConvert24bTo16bPixelFormat((unsigned short *)GLI_PC_g_stProgressUi.p_vBuffer,
                                                  GLI_PC_g_p_ucLoadingScreenBitmap, 0x280, 0x1e0);
        else
            GLD_vBitmapConvert24bTo16bPixelFormatAndFiltre((unsigned short *)GLI_PC_g_stProgressUi.p_vBuffer,
                                                           GLI_PC_g_stProgressUi.lBufferDimC,
                                                           GLI_PC_g_stProgressUi.lBufferDim8,
                                                           GLI_PC_g_p_ucLoadingScreenBitmap, 0x280, 0x1e0);
        GLI_PC_g_stProgressUi.lFormatKind = 2;
        GLD_vSetDefinedPixelFormat(&GLI_PC_g_stProgressUi.stPixelFormat, 7);
        GLD_vBitmapConvert16bPixelFormat(&stDevFmt, &GLI_PC_g_stProgressUi.stPixelFormat,
                                         (unsigned short *)GLI_PC_g_stProgressUi.p_vBuffer,
                                         GLI_PC_g_stProgressUi.lBufferSize);
    }
    GLD_vCopyPixelFormat(&GLI_PC_g_stProgressUi.stPixelFormat, &stDevFmt);
    *p_stUiObject = GLI_PC_g_stProgressUi;
    GLI_PC_fn_vFreeIfNotNull((void **)&GLI_PC_g_p_ucLoadingScreenBitmap);
}

/* 0x0045fb90 */
char * __cdecl GLI_PC_fn_szStristr(char *szHaystack, char *szNeedle)
{
    char *p_szScan      = szHaystack;
    char *p_szMatch     = szHaystack;

    char *p_szNeedle    = szNeedle;

    while (*p_szScan != '\0') {
        if (*p_szNeedle == '\0') {
            break;
        }
        {
            if (tolower(*p_szScan) ==
                tolower(*p_szNeedle)) {

                if (p_szMatch == NULL) {
                    p_szMatch = p_szScan;
                }
                p_szNeedle++;
            } else {

                p_szNeedle = szNeedle;
                p_szMatch  = NULL;
            }
            p_szScan++;
        }
    }

    return (*p_szNeedle == '\0') ? p_szMatch : NULL;
}

void __cdecl GLI_PC_fn_vResetAndLoadProgressUiImage(struct GLI_PC_stProgressUi *p_stUiObject, char *p_szName, int iFmt)
{
    GLI_PC_fn_vDisableProgressUiAndClearName(p_stUiObject);
    VIG_fn_vLoadBMPVignette(p_stUiObject, p_szName, iFmt);
}

void __cdecl GLI_PC_fn_vSetProgressUiNameAndFormat(struct GLI_PC_stProgressUi *p_stUiObject, char *p_szName, long lMode)
{
    if (_stricmp(p_stUiObject->szName, p_szName) != 0)
    {
        GLI_PC_fn_vDisableProgressUiAndClearName(p_stUiObject);
        strcpy(p_stUiObject->szName, p_szName);
        p_stUiObject->lFormatKind = lMode;
    }
}

void __cdecl GLI_PC_fn_vDisableProgressUiAndClearName(struct GLI_PC_stProgressUi *p_stUiObject)
{
    p_stUiObject->ucProgressBarEnabled = 0;
    GLI_PC_g_stProgressUi.szName[0] = 0;
}
