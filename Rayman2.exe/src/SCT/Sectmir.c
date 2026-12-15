#include "GLI/light.h"
#include "HIE/HIE_types.h"

extern void  __cdecl SECT_fn_vSendFogToViewport(void *_p_stVpt, HIE_tdstSuperObject *_hSprObjSector);
extern void  __cdecl GLI_vSetTextureDontAcceptFog(void);
#include "GLI/misc_trivial.h"
#include "GLI/watrplan.h"
#include "GLI/GLD.h"
#include "GLI/Camera.h"
#include "GLI/Object.h"
#include "POS/POS_types.h"
#include "AGO/AGO.h"
#include "SPO/HieMtStk.h"

void fn_vSendOneModuleToViewPort(GLD_tdxHandleToViewportAttributes _hVpt,HIE_tdxHandleToSuperObject   _hSprObj,long _lDrawMask);
#include "SPO/HieExt.h"
#include "HIE/HIE_globals.h"

#include "GLD/GLD_Pub.h"
#include "HIE/HIE_types.h"
#include "GEO/GEO_types.h"
#include "SCT/Sector.h"
#include "SCT/SectExt.h"
#include "MTH/MTH3D.h"

#define SCT_C_xNbMaxOfMirrorsInVisibleSectors 6

#include "GEO/GeoObj.h"
#include "GEO/Culling.h"

/* 0x0044B410 */
void __cdecl SCT_fn_vGetSymMatrixOfCameraInMirror(POS_tdstCompletePosition *_p_stSourceMatrix,
                                            POS_tdstCompletePosition *_p_stMirrorMatrix,
                                            MTH3D_tdstVector         *_p_stReflectedPoint,
                                            MTH3D_tdstVector         *_p_stPlaneNormal,
                                            MTH3D_tdstVector         *_p_stPlanePoint)
{
    POS_tdstCompletePosition stInvSource;
    POS_tdstCompletePosition stReflection;
    POS_tdstCompletePosition stTmp;
    MTH3D_tdstVector         stI, stJ, stK;
    MTH3D_tdstVector         stTrans;
    MTH3D_tdstVector         stReflected;
    MTH_tdxReal              t;

    POS_fn_vSetIdentityMatrix(&stInvSource);
    POS_fn_vInvertMatrix(&stInvSource, _p_stSourceMatrix);
    POS_fn_vSetIdentityMatrix(&stReflection);

    stI.xY = _p_stPlaneNormal->xY * _p_stPlaneNormal->xX * -2.0f;
    stI.xZ = _p_stPlaneNormal->xZ * _p_stPlaneNormal->xX * -2.0f;
    stJ.xZ = _p_stPlaneNormal->xY * _p_stPlaneNormal->xZ * -2.0f;
    stI.xX = MTH_C_ONE - (_p_stPlaneNormal->xX * _p_stPlaneNormal->xX + _p_stPlaneNormal->xX * _p_stPlaneNormal->xX);
    stJ.xY = MTH_C_ONE - (_p_stPlaneNormal->xY * _p_stPlaneNormal->xY + _p_stPlaneNormal->xY * _p_stPlaneNormal->xY);
    stK.xZ = MTH_C_ONE - (_p_stPlaneNormal->xZ * _p_stPlaneNormal->xZ + _p_stPlaneNormal->xZ * _p_stPlaneNormal->xZ);
    stJ.xX = stI.xY;
    stK.xX = stI.xZ;
    stK.xY = stJ.xZ;
    POS_fn_vSetRotationMatrix(&stReflection, &stI, &stJ, &stK);

    POS_fn_vGetTranslationVector(&stInvSource, &stTrans);
    MTH3D_M_vSubVector(&stReflected, &stTrans, _p_stPlanePoint);
    t = MTH_M_xMul(MTH3D_M_xDotProductVector(_p_stPlaneNormal, &stReflected), -2.0f);
    MTH3D_M_vMulScalarVector(&stReflected, t, _p_stPlaneNormal);
    MTH3D_M_vAddVector(&stReflected, &stReflected, &stTrans);

    stTmp = stInvSource;
    POS_fn_vMulMatrixMatrix(&stInvSource, &stReflection, &stTmp);
    POS_fn_vSetTranslationVector(&stInvSource, &stReflected);
    *_p_stReflectedPoint = stReflected;

    POS_fn_vSetIdentityMatrix(_p_stMirrorMatrix);
    POS_fn_vInvertMatrix(_p_stMirrorMatrix, &stInvSource);
}

/* 0x0044B610 */
void __cdecl SCT_PC_fn_vCollectMirrorsOfSectors(void *_hVpt, HIE_tdstSuperObject *_hSprObjSector,
                                                HIE_tdstSuperObject **_p_hHandleOfMirror,
                                                void **_p_hHandleOfGeometricMirror,
                                                HIE_tdstSuperObject **_p_hSectorList,
                                                short *_p_shNbOfSectors)
{
    SECT_tdxHandleOfSectorObject                 hSectorObject;
    SECT_tdxHandleOfElementLstCharacter          hCharacter;
    SECT_tdxHandleOfElementLstGraphicInteraction hGraphicInteractionChild;
    long  xI;
    long  xJ;
    short shIdx;

    *_p_shNbOfSectors = 0;
    hSectorObject = (SECT_tdxHandleOfSectorObject)HIE_fn_hGetSuperObjectObject(_hSprObjSector);
    if ((_hSprObjSector->lDrawModeMask & GLI_C_lHasNoMirror) == 0)
        HIE_fn_hFindAllMirrorsInHierarchy(_hVpt, _hSprObjSector, _p_hHandleOfMirror, _p_hHandleOfGeometricMirror, _p_shNbOfSectors, 6);
    LST2_M_DynamicForEachElementOf(&(hSectorObject->stListOfCharacters), hCharacter, xI)
    {
        if ((hCharacter->hPointerOfCharacter->lDrawModeMask & GLI_C_lHasNoMirror) == 0)
            HIE_fn_hFindAllMirrorsInHierarchy(_hVpt, hCharacter->hPointerOfCharacter, _p_hHandleOfMirror, _p_hHandleOfGeometricMirror, _p_shNbOfSectors, 6);
    }
    for (shIdx = 0; shIdx < *_p_shNbOfSectors; shIdx++)
        _p_hSectorList[shIdx] = _hSprObjSector;

    LST2_M_StaticForEachElementOf(&(hSectorObject->stListOfSectorsInGraphicInteraction), hGraphicInteractionChild, xI)
    {
        shIdx = *_p_shNbOfSectors;
        if ((hGraphicInteractionChild->hPointerOfSectorSO->lDrawModeMask & GLI_C_lHasNoMirror) == 0)
            HIE_fn_hFindAllMirrorsInHierarchy(_hVpt, hGraphicInteractionChild->hPointerOfSectorSO, _p_hHandleOfMirror, _p_hHandleOfGeometricMirror, _p_shNbOfSectors, 6);
        LST2_M_DynamicForEachElementOf(&(((SECT_tdxHandleOfSectorObject)HIE_fn_hGetSuperObjectObject(hGraphicInteractionChild->hPointerOfSectorSO))->stListOfCharacters), hCharacter, xJ)
        {
            if ((hCharacter->hPointerOfCharacter->lDrawModeMask & GLI_C_lHasNoMirror) == 0)
                HIE_fn_hFindAllMirrorsInHierarchy(_hVpt, hCharacter->hPointerOfCharacter, _p_hHandleOfMirror, _p_hHandleOfGeometricMirror, _p_shNbOfSectors, 6);
        }
        for (; shIdx < *_p_shNbOfSectors; shIdx++)
            _p_hSectorList[shIdx] = hGraphicInteractionChild->hPointerOfSectorSO;
    }
}

void SCT_fn_vSendSectorWhereIAmToViewportWithMirror(MTH3D_tdstVector *p_stAbsolutePositionOfCamera,
                                                    GLD_tdhDevice hDevice,
                                                    GLD_tdhViewport hViewport,
                                                    struct GLD_tdstViewportAttributes_ *p_stVpt,
                                                    HIE_tdstSuperObject *hSprObjSector,
                                                    long lDrawMask)
{
    GLI_tdstCamera stCamCopy;
    GLD_tdstDeviceAttributes stDevAttrib;
    POS_tdstCompletePosition stMatrix;
    POS_tdstCompletePosition *a_hMirrorMatrix[SCT_C_xNbMaxOfMirrorsInVisibleSectors];
    void          *apvSectorElem[SCT_C_xNbMaxOfMirrorsInVisibleSectors];
    HIE_tdstSuperObject *apvMirrorSO[SCT_C_xNbMaxOfMirrorsInVisibleSectors];
    void          *apvGeomMirror[SCT_C_xNbMaxOfMirrorsInVisibleSectors];
    MTH3D_tdstVector stI;
    MTH3D_tdstVector stJ;
    MTH3D_tdstVector stK;
    MTH3D_tdstVector stWorldPoint;
    MTH3D_tdstVector stLocalPoint;
    MTH3D_tdstVector stNormal;
    MTH3D_tdstVector stReflected;
    unsigned char  acVisible[8];
    GLI_tdstCamera *p_stCam;
    void         **ppvGeom;
    void         **ppvSectorElem;
    void         **ppvMirrorSO;
    void          *pvElemSO;
    unsigned char *pucVisible;
    struct GLD_tdstViewportAttributes_ *pstVptAttr;
    unsigned long  ulSavedVpt10;
    unsigned long  ulSavedVpt11;
    unsigned long  ulSavedVpt0E;
    unsigned long  ulSavedVpt0F;
    unsigned long  ulMinVpt10;
    unsigned long  ulMinVpt0E;
    unsigned long  ulMaxVpt11;
    unsigned long  ulMaxVpt0F;
    unsigned short usClip;
    float          fZFar;
    short          shCount;
    int            i;
    int            iIdx;

    pstVptAttr = p_stVpt;

    fZFar = fn_xGetSectorZFar(hSprObjSector);
    GEO_fn_vComputeCameraParametersForCulling(p_stVpt, fZFar);
    SCT_PC_fn_vCollectMirrorsOfSectors(p_stVpt, hSprObjSector, (void *)apvMirrorSO,
                                       (void *)apvGeomMirror, (void *)apvSectorElem, &shCount);

    if (GLI_cGlobalFogIsOn != 0) {
        GLI_vSetFog2(GLI_xFogBlendNear, GLI_xFogNear, GLI_xFogBlendFar,
                     GLI_xFogFar, GLI_xFogInfinite, &GLI_stFogColor);
        GLI_vFogOn();
    }

    if (shCount != 0) {
        ulSavedVpt10 = pstVptAttr->dwClipLeftInPix;
        ulSavedVpt11 = pstVptAttr->dwClipRightInPix;
        ulSavedVpt0E = pstVptAttr->dwClipTopInPix;
        ulSavedVpt0F = pstVptAttr->dwClipBottomInPix;
        ulMinVpt10 = 0x10000;
        ulMaxVpt11 = 0;
        ulMinVpt0E = 0x10000;
        ulMaxVpt0F = 0;

        GLD_bGetDeviceAttributes(hDevice, &stDevAttrib);

        for (i = 0; (short)i < shCount; i++) {
            iIdx = (int)(short)i;
            acVisible[iIdx] = 1;
            pucVisible = acVisible + iIdx;
            ppvMirrorSO = (void **)&apvMirrorSO[iIdx];
            ppvGeom = &apvGeomMirror[iIdx];
            ppvSectorElem = &apvSectorElem[iIdx];

            a_hMirrorMatrix[iIdx] = apvMirrorSO[iIdx]->hGlobalMatrix;
            GEO_vGetPointOfObject(apvGeomMirror[iIdx], &stLocalPoint, 0);
            POS_fn_vMulMatrixVertex(&stWorldPoint, a_hMirrorMatrix[iIdx], &stLocalPoint);
            GEO_vGetNormalOfGeometricObjectElement(apvGeomMirror[iIdx], 0, 0, &stLocalPoint);
            POS_fn_vGetRotationMatrix(a_hMirrorMatrix[iIdx], &stI, &stJ, &stK);
            POS_fn_vSetIdentityMatrix(&stMatrix);
            POS_fn_vSetRotationMatrix(&stMatrix, &stI, &stJ, &stK);
            POS_fn_vMulMatrixVector(&stNormal, &stMatrix, &stLocalPoint);

            /* 0x44B90E */
            MTH3D_M_vSubVector(&stI, p_stAbsolutePositionOfCamera, &stWorldPoint);
            if (MTH3D_M_xDotProductVector(&stI, &stNormal) < MTH_C_ZERO) {
                *pucVisible = 0;
            }

            if (*pucVisible != 0) {
                GLI_xGetViewportCamera(hDevice, hViewport, &p_stCam);
                GLI_vCopyCamera(&stCamCopy, p_stCam);
                GLI_xGetCameraMatrix(&stCamCopy, &stMatrix);
                SCT_fn_vGetSymMatrixOfCameraInMirror(&stMatrix, &stMatrix, &stReflected,
                                               &stNormal, &stWorldPoint);
                GLI_xSetCameraMatrix(&stCamCopy, &stMatrix);
                GLI_xSetViewportCamera(hDevice, hViewport, &stCamCopy);

                usClip = GLI_vAdjustCameraToMirror(apvGeomMirror[iIdx], a_hMirrorMatrix[iIdx],
                                                          &stMatrix, &stCamCopy, p_stVpt, lDrawMask);
                if ((char)usClip == 0) {
                    *pucVisible = 0;
                }

                GLI_xAdjustCameraToViewport2(&stDevAttrib, p_stVpt, &stCamCopy);
                fZFar = fn_xGetSectorZFar(hSprObjSector);
                GEO_fn_vComputeCameraParametersForCulling(p_stVpt, fZFar);

                if (*pucVisible != 0) {
                    pvElemSO = ((HIE_tdstSuperObject *)*ppvSectorElem)->hLinkedObject.p_Void;

                    if (((GEO_tdstGeometricObject *)*ppvGeom)->xNbElements == 1) {
                        GLI_vSetWaterplane(p_stVpt, &stNormal,
                                     MTH3D_M_xDotProductVector(&stWorldPoint, &stNormal));
                    }
                    else {
                        GLI_vSetWaterplaneOff();
                    }

                    SCT_fn_vSendSectorWhereIAmToViewport(&stReflected, p_stVpt,
                        (((SECT_tdxHandleOfSectorObject)pvElemSO)->xVirtual == 0) ? *ppvSectorElem : hSprObjSector,
                        (long)(lDrawMask + 0xFDF00000UL));

                    if (pstVptAttr->dwClipLeftInPix < ulMinVpt10) {
                        ulMinVpt10 = pstVptAttr->dwClipLeftInPix;
                    }
                    if (pstVptAttr->dwClipTopInPix < ulMinVpt0E) {
                        ulMinVpt0E = pstVptAttr->dwClipTopInPix;
                    }
                    if (ulMaxVpt11 < pstVptAttr->dwClipRightInPix) {
                        ulMaxVpt11 = pstVptAttr->dwClipRightInPix;
                    }
                    if (ulMaxVpt0F < pstVptAttr->dwClipBottomInPix) {
                        ulMaxVpt0F = pstVptAttr->dwClipBottomInPix;
                    }
                    pstVptAttr->dwClipRightInPix = ulSavedVpt11;
                    pstVptAttr->dwClipLeftInPix = ulSavedVpt10;
                    pstVptAttr->dwClipTopInPix = ulSavedVpt0E;
                    pstVptAttr->dwClipBottomInPix = ulSavedVpt0F;

                    if (((GEO_tdstGeometricObject *)*ppvGeom)->xNbElements != 1) {
                        GLI_vSetWaterplaneOn();
                    }
                    GLI_xSendListToViewport(pstVptAttr);
                    GLI_xClearViewingList();
                    GLI_xSetViewportCamera(hDevice, hViewport, p_stCam);

                    bViewingInMirror = 1;
                    GLI_vWaterplaneDisable2DSinus();
                    HIE_fn_bInitCameraMatrixStack(p_stVpt);
                    HIE_fn_vPushMatrix(*ppvMirrorSO);
                    HIE_fn_vPushOnCameraMatrixStack(*ppvMirrorSO);
                    SECT_fn_vSendDynamicLightsFromWhereIAmToViewport(p_stVpt, (HIE_tdstSuperObject *)*ppvSectorElem);
                    SECT_fn_vSendFogToViewport(p_stVpt, (HIE_tdstSuperObject *)*ppvSectorElem);
                    fn_vSendOneModuleToViewPort(p_stVpt, *ppvMirrorSO, lDrawMask);
                    GLI_vClearListOfLightInViewport(p_stVpt);
                    HIE_fn_vPopMatrix();
                    HIE_fn_vPopOnCameraMatrixStack();
                    bViewingInMirror = 0;
                }
            }
        }
    }

    fZFar = fn_xGetSectorZFar(hSprObjSector);
    GEO_fn_vComputeCameraParametersForCulling(p_stVpt, fZFar);
    SCT_fn_vSendSectorWhereIAmToViewport(p_stAbsolutePositionOfCamera, p_stVpt, hSprObjSector, lDrawMask);
    AGO_vProcessAllParts(p_stVpt);
}
