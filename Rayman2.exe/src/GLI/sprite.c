#include "GLI/misc_trivial.h"
#include "GLI/VisuSet.h"
#include "GLI/watrplan.h"
#include "GLI/Camera.h"
#include "GLI/Texture.h"
#include "GLI/GLI_globals.h"
#include "FIL/File.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "HIE/HIE_globals.h"
#include "MMG/SNA_reloc.h"
#include "GLI/texture_lifecycle.h"
#include "GLI/Init_Gli.h"
#include "MTH/MTH3D.h"
#include "GAM/GAM_types.h"
#include "GAM/GAM_globals.h"
#include "POS/POS_types.h"
#include "GLI/Object.h"
#include "GLI/Proj.h"
#include "GLI/sprite.h"

static void *GLI_PC_g_p_vLensFlareRef;   /* 0x004A72A8 */

#include "ISI/ISI_Ext.h"
#include "GLI/Cache.h"
#include "ERM/CpaError.h"

#include "GLI/GLI_BigGlobals.h"

#pragma intrinsic(memcpy)

#include "GLI/VisuS_st.h"

/* 0x426B80 */
extern ACP_tdxBool HIE_fn_bIsSegmentIntersectedInCameraSector(POS_tdstCompletePosition *p_stMatA,
                                                                   POS_tdstCompletePosition *p_stMatB);

unsigned long __cdecl GAM_PC_fn_ulGetEngineTrameNumber(void);

/* 0x00428dd0 */
void __cdecl GLI_vSetLensFlareRef ( void *p_vRef )
{
    GLI_PC_g_p_vLensFlareRef = p_vRef;
}

/* 0x00428de0 */
char __cdecl GLI_cRegisterLensFlare (void *p_vRef)
{
    long i;
    long lNb;

    if (p_vRef != NULL) {
        lNb = GLI_PC_g_stLensFlareTab.lNumberOfLensFlare;
        for (i = 0; i < lNb; i++) {
            if (GLI_PC_g_stLensFlareTab.p_vReference[i] == p_vRef) return (char)i;
        }

        if (lNb < GLI_C_MaxLensFlare) {
            GLI_PC_g_stLensFlareTab.p_vReference[lNb] = p_vRef;
            GLI_PC_g_stLensFlareTab.lApparitionTrame[GLI_PC_g_stLensFlareTab.lNumberOfLensFlare] =
                (long)GAM_PC_fn_ulGetEngineTrameNumber();
            GLI_PC_g_stLensFlareTab.lCounter[GLI_PC_g_stLensFlareTab.lNumberOfLensFlare] = 0;
            GLI_PC_g_stLensFlareTab.bIntersect[GLI_PC_g_stLensFlareTab.lNumberOfLensFlare] = 0;
            return (char)(++GLI_PC_g_stLensFlareTab.lNumberOfLensFlare - 1);
        }
    }
    return -1;
}

/* 0x00428e60 */
void __cdecl GLI_vUnregisterLensFlare(void *p_vRef)
{
    long i;
    long lNb;

    if (p_vRef != NULL) {
        lNb = GLI_PC_g_stLensFlareTab.lNumberOfLensFlare;
        for (i = 0; i < lNb; i++) {
            if (GLI_PC_g_stLensFlareTab.p_vReference[i] == p_vRef) {
                if (i + 1 < lNb)
                    memcpy(&GLI_PC_g_stLensFlareTab.p_vReference[i],
                           &GLI_PC_g_stLensFlareTab.p_vReference[i + 1],
                           (lNb - i) * sizeof(void *));
                GLI_PC_g_stLensFlareTab.lNumberOfLensFlare--;
                return;
            }
        }
    }
}

/* 0x00428ed0 */
long __cdecl GLI_lLensFlareExist(void *p_vRef)
{
    long i;

    if (p_vRef != NULL) {
        for (i = 0; i < GLI_PC_g_stLensFlareTab.lNumberOfLensFlare; i++) {
            if (GLI_PC_g_stLensFlareTab.p_vReference[i] == p_vRef) {
                return i;
            }
        }
    }
    return -1;
}
void __cdecl GLI_vInitLensFlare (void)
{
    GLI_PC_g_stLensFlareTab.lNumberOfLensFlare = 0;
}

#include "GEO/GeoSprit.h"
#include "GMT/GmtFunct.h"

/* 0x00428F10 */
void __cdecl GLI_vDrawLensFlare(struct GLD_tdstViewportAttributes_ *p_stVpt,
                                             struct GEO_tdstGeometricObject_ *p_stObj,
                                             GEO_tdstIndexedSprite *p_lSprite,
                                             struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals)
{
    ACP_tdxHandleOfSprite pObj;
    float         *pVec;
    int            lKey;
    signed char    cIdx;
    unsigned long  ulFrame;
    unsigned long  ulIdxU;
    unsigned long  ulRes;
    unsigned char  cFlagNew;
    unsigned char  cFlagStored;
    float          xW;
    float          xSx;
    float          xSy;
    float          xScX;
    float          xScY;
    float          xAlpha;
    float         *pPosX;
    float         *pPosY;
    float          aQuad[16];
    short          sIdx;
    int            iState;
    int            iSlot;
    ACP_tdxHandleOfMaterial hMaterial;
    unsigned long  ulFlagsG;
    int            bSkipStore;

    (void)p_stVpt;
    (void)p_stObj;

    lKey =GLI_lLensFlareExist(GLI_PC_g_p_vLensFlareRef);
    cIdx = (signed char)lKey;
    ulFrame = GAM_PC_fn_ulGetEngineTrameNumber();
    ulIdxU = (unsigned long)(long)cIdx;
    bSkipStore = 0;

    if (((ulFrame ^ ulIdxU) & 1UL) == 0) {
        if (cIdx < 0) return;
        if (ulFrame - (unsigned long)GLI_PC_g_stLensFlareTab.lApparitionTrame[ulIdxU] < 8UL) {
            cFlagNew = GLI_PC_g_stLensFlareTab.bIntersect[ulIdxU];
            bSkipStore = 1;
        } else {
            ulRes = (unsigned long)HIE_fn_bIsSegmentIntersectedInCameraSector(
                        p_stGlobals->gs_st_CameraMatrix,
                        p_stGlobals->gs_st_CurrentMatrix);
            cFlagNew = (unsigned char)ulRes;
            xW = (float)(ulRes & 0xffUL);
            if ((float)(int)(signed char)GLI_PC_g_stLensFlareTab.bIntersect[ulIdxU] != xW) {
                GLI_PC_g_stLensFlareTab.lCounter[ulIdxU] = 0;
            }
        }
        if (!bSkipStore) {
            GLI_PC_g_stLensFlareTab.bIntersect[ulIdxU] = cFlagNew;
        }
    } else {
        ulRes = (unsigned long)HIE_fn_bIsSegmentIntersectedInCameraSector(
                    p_stGlobals->gs_st_CameraMatrix,
                    p_stGlobals->gs_st_CurrentMatrix);
        cFlagNew = (unsigned char)ulRes;
        xW = (float)(ulRes & 0xffUL);
        if (cIdx < 0) {
            bSkipStore = 1;
        } else {
            if ((float)(int)(signed char)GLI_PC_g_stLensFlareTab.bIntersect[ulIdxU] != xW) {
                GLI_PC_g_stLensFlareTab.lCounter[ulIdxU] = 0;
            }
            GLI_PC_g_stLensFlareTab.bIntersect[ulIdxU] = cFlagNew;
        }
    }
    cFlagStored = cFlagNew;

    xW = 1.0f;
    if (cFlagStored == 0) {
        iSlot = GLI_cRegisterLensFlare(GLI_PC_g_p_vLensFlareRef);
        GLI_PC_g_stLensFlareTab.lApparitionTrame[iSlot] = (long)ulFrame;
        iState = GLI_PC_g_stLensFlareTab.lCounter[iSlot];
        if (iState < 4) {
            GLI_PC_g_stLensFlareTab.lCounter[iSlot] = iState + 1;
            xW = (float)iState * 0.125f;
        }
    } else {
        if (cIdx < 0) return;
        if (7UL < ulFrame - (unsigned long)GLI_PC_g_stLensFlareTab.lApparitionTrame[ulIdxU]) {
            GLI_vUnregisterLensFlare(GLI_PC_g_p_vLensFlareRef);
            return;
        }
        xW = (float)(unsigned long)(8UL - (ulFrame - (unsigned long)GLI_PC_g_stLensFlareTab.lApparitionTrame[ulIdxU])) * 0.125f;
    }

    pObj = p_lSprite->hSprite;
    pVec = &pObj->d_xSizeOfSprite->xX;
    xSx = pVec[0];
    xSy = -pVec[1];
    if (3UL < p_stGlobals->gs_st_CurrentMatrixMultiplyedWithCameraMatrix.ulType) {
        xScX = POS_fn_xGetXScale(&p_stGlobals->gs_st_CurrentMatrixMultiplyedWithCameraMatrix);
        xScY = POS_fn_xGetYScale(&p_stGlobals->gs_st_CurrentMatrixMultiplyedWithCameraMatrix);
        xSx = xScX * pVec[0];
        xSy = -pVec[1] * xScY;
    }

    sIdx = (short)p_lSprite->xCenterPoint;
    pPosX = &p_stGlobals->GLI_ScreenPoint[sIdx].xX;
    pPosY = &p_stGlobals->GLI_ScreenPoint[sIdx].xY;

    aQuad[0]  = xSx * xW + *pPosX;
    aQuad[1]  = xSy * xW + *pPosY;
    aQuad[4]  = -xSx * xW + *pPosX;
    aQuad[5]  = xSy * xW + *pPosY;
    aQuad[8]  = -xSx * xW + *pPosX;
    aQuad[9]  = *pPosY + -xSy * xW;
    aQuad[12] = xSx * xW + *pPosX;
    aQuad[13] = *pPosY + -xSy * xW;

    if (xW < 100.0f) {
        xAlpha = GLI_vGetGlobalAlpha();
        GLI_vSetGlobalAlpha((float)(xAlpha * xW));
    }

    hMaterial = GMT_fn_hGetVisualMaterial(*pObj->d_hMaterial);
    ulFlagsG = (unsigned long)p_stGlobals->lHierachDrawMask;
    p_stGlobals->hCurrentMaterial = hMaterial;
    p_stGlobals->lHierachDrawMask = (long)(ulFlagsG & 0xfffffbffUL);
    p_stGlobals->ulSpecularColorForSprite = ((unsigned long *)p_stGlobals->GLI_aDEF_stColorsRLIS)[sIdx];
    GLI_vDoMaterialSelection(p_stGlobals);
    (*GLI_DRV_vSendSpriteToClip_)((struct GLI_tdstAligned2DVector_ *)aQuad, 1.0f, p_stGlobals);
    GLI_PC_g_p_vLensFlareRef = NULL;
    p_stGlobals->lHierachDrawMask = (long)ulFlagsG;
}

#include "GLD/GLD_Pub.h"

#include "GLI/Vpt3D.h"
void GLI_vDrawIndexedSprite(struct GLD_tdstViewportAttributes_ *p_stVpt,
                            struct GEO_tdstGeometricObject_ *p_stObj,
                            struct GEO_tdstIndexedSprite_ *p_lSprite,
                            struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals)
{
    struct GLD_tdstViewportAttributes_ *p_stVptAttrib = p_stVpt;
    ACP_tdxHandleOfSprite pObj;
    float         *pVec;
    int            iIdx16;
    short          sIdx;
    GEO_tdstIndexedSprite *p_stISpr;
    float          aCorners[12];
    float          aProj[12];
    float          aQuad[16];
    float          xScX;
    float          xScY;
    float          xZ;
    float          xPosX;
    float          xPosY;
    float          xA0;
    float          xA4;
    float          xV94;
    float          xV90;
    ACP_tdxHandleOfMaterial hMaterial;
    unsigned long  ulFlagsG;
    void          *pCam;

    p_stISpr = p_lSprite;
    pObj = p_stISpr->hSprite;
    sIdx = (short)p_stISpr->xCenterPoint;
    iIdx16 = (int)sIdx * 0x10;

    if (pObj != 0 && 0.0f <= p_stGlobals->GLI_ScreenPoint[sIdx].xOoZ &&
        (*pObj->d_xSpriteDrawMode &GEO_C_lSpriteDrawDisable) == 0) {
        pVec = &pObj->d_xSizeOfSprite->xX;
        xA4 = pVec[0];
        xA0 = 0.0f;
        xV94 = 0.0f;
        xV90 = -pVec[1];

        if ((*pObj->d_xSpriteDrawMode &GEO_C_lSpriteDrawModeLensFlare) != 0) {
            GLI_vDrawLensFlare(p_stVpt, p_stObj, p_lSprite, p_stGlobals);
            return;
        }

        if (3UL < p_stGlobals->gs_st_CurrentMatrixMultiplyedWithCameraMatrix.ulType) {
            xScX = POS_fn_xGetXScale(&p_stGlobals->gs_st_CurrentMatrixMultiplyedWithCameraMatrix);
            xScY = POS_fn_xGetYScale(&p_stGlobals->gs_st_CurrentMatrixMultiplyedWithCameraMatrix);
            pVec = &p_stISpr->hSprite->d_xSizeOfSprite->xX;
            xA4 = xScX * pVec[0];
            xV90 = (-pVec[1]) * xScY;
        }

        xZ = p_stGlobals->GLI_TurnedScaledDisplecedPoint[sIdx].xZ;
        aCorners[0] = xA4;
        aCorners[1] = xA0;
        aCorners[2] = xZ;
        aCorners[4] = xV94;
        aCorners[5] = xV90;
        aCorners[6] = xZ;
        aCorners[8] = 0.0f;
        aCorners[9] = 0.0f;
        aCorners[10] = xZ;

        if ((*pObj->d_xSpriteDrawMode &GEO_C_lSpriteDrawMode2DScaled) == 0) {
            xPosX = p_stGlobals->GLI_ScreenPoint[sIdx].xX;
            xPosY = p_stGlobals->GLI_ScreenPoint[sIdx].xY;
            aQuad[0]  = (xA4 + xV94) + xPosX;
            aQuad[1]  = (xA0 + xV90) + xPosY;
            aQuad[4]  = (xPosX - xA4) + xV94;
            aQuad[5]  = (xPosY - xA0) + xV90;
            aQuad[8]  = (xPosX - xA4) - xV94;
            aQuad[9]  = (xPosY - xA0) - xV90;
            aQuad[12] = (xA4 + xPosX) - xV94;
            aQuad[13] = (xA0 + xPosY) - xV90;
        } else {
            pCam = ((GLI_tdstSpecificAttributesFor3D *)p_stVptAttrib->p_vSpecificToXD)->p_stCam;
            GLI_xSerialProjectionNoTrans(pCam, 3, aCorners, aProj);
            xPosX = p_stGlobals->GLI_ScreenPoint[sIdx].xX;
            xPosY = p_stGlobals->GLI_ScreenPoint[sIdx].xY;
            aQuad[0]  = ((xPosX - aProj[0]) - aProj[4]) + aProj[8];
            aQuad[1]  = ((xPosY - aProj[1]) - aProj[5]) + aProj[9];
            aQuad[4]  = ((aProj[0] + xPosX) - aProj[4]) + aProj[8];
            aQuad[5]  = ((aProj[1] + xPosY) - aProj[5]) + aProj[9];
            aQuad[8]  = aProj[0] + aProj[4] + aProj[8] + xPosX;
            aQuad[9]  = aProj[1] + aProj[5] + aProj[9] + xPosY;
            aQuad[12] = ((xPosX - aProj[0]) + aProj[4]) + aProj[8];
            aQuad[13] = ((xPosY - aProj[1]) + aProj[5]) + aProj[9];
        }

        hMaterial = GMT_fn_hGetVisualMaterial(*pObj->d_hMaterial);
        ulFlagsG = (unsigned long)p_stGlobals->lHierachDrawMask;
        p_stGlobals->hCurrentMaterial = hMaterial;
        p_stGlobals->lHierachDrawMask = (long)(ulFlagsG & 0xfffffbffUL);
        p_stGlobals->ulSpecularColorForSprite = ((unsigned long *)p_stGlobals->GLI_aDEF_stColorsRLIS)[sIdx];
        GLI_vDoMaterialSelection(p_stGlobals);
        (*GLI_DRV_vSendSpriteToClip_)((struct GLI_tdstAligned2DVector_ *)aQuad,
                                      p_stGlobals->GLI_ScreenPoint[sIdx].xOoZ,
                                      p_stGlobals);
        p_stGlobals->lHierachDrawMask = (long)ulFlagsG;
    }
}
