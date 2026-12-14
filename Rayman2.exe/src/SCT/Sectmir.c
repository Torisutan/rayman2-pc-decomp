#include "GLI/light.h"
#include "HIE/HIE_types.h"

extern void  __cdecl SCT_PC_fn_vCollectMirrorsOfSectors(void *_hVpt, void *_hSprObjSector,
                                                        void *_p_hMirrorSO, void *_p_hGeomMirror,
                                                        void *_p_hSectorList, short *_p_shNb);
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
    const float C_xOne      =  1.0f;   /* 0x0049C8E0 */
    const float C_xMinusTwo = -2.0f;   /* 0x0049C8D8 */

    POS_tdstCompletePosition stInvSource;
    POS_tdstCompletePosition stReflection;
    POS_tdstCompletePosition stTmp;
    MTH3D_tdstVector         stI, stJ, stK;
    MTH3D_tdstVector         stTrans;
    MTH3D_tdstVector         stReflected;
    MTH3D_tdstVector         stD;
    MTH3D_tdstVector         stNt;
    float nx = _p_stPlaneNormal->xX;
    float ny = _p_stPlaneNormal->xY;
    float nz = _p_stPlaneNormal->xZ;
    float t;

    POS_fn_vSetIdentityMatrix(&stInvSource);
    POS_fn_vInvertMatrix(&stInvSource, _p_stSourceMatrix);
    POS_fn_vSetIdentityMatrix(&stReflection);

    stI.xX = C_xOne - (nx * nx + nx * nx);
    stI.xY = ny * nx * C_xMinusTwo;
    stI.xZ = nz * nx * C_xMinusTwo;
    stJ.xX = stI.xY;
    stJ.xY = C_xOne - (ny * ny + ny * ny);
    stJ.xZ = ny * nz * C_xMinusTwo;
    stK.xX = stI.xZ;
    stK.xY = stJ.xZ;
    stK.xZ = C_xOne - (nz * nz + nz * nz);
    POS_fn_vSetRotationMatrix(&stReflection, &stI, &stJ, &stK);

    POS_fn_vGetTranslationVector(&stInvSource, &stTrans);

    MTH3D_M_vSubVector(&stD, &stTrans, _p_stPlanePoint);
    t = (ny * stD.xY + nx * stD.xX + nz * stD.xZ) * C_xMinusTwo;
    stNt.xX = nx * t;
    stNt.xY = ny * t;
    stNt.xZ = nz * t;
    MTH3D_M_vAddVector(&stReflected, &stTrans, &stNt);

    stTmp = stInvSource;
    POS_fn_vMulMatrixMatrix(&stInvSource, &stReflection, &stTmp);
    POS_fn_vSetTranslationVector(&stInvSource, &stReflected);
    *_p_stReflectedPoint = stReflected;

    POS_fn_vSetIdentityMatrix(_p_stMirrorMatrix);
    POS_fn_vInvertMatrix(_p_stMirrorMatrix, &stInvSource);
}
void __cdecl SCT_PC_fn_vCollectMirrorsOfSectors(void *_hVpt, HIE_tdstSuperObject *_hSprObjSector,
                                                HIE_tdstSuperObject **_p_hHandleOfMirror,
                                                void **_p_hHandleOfGeometricMirror,
                                                HIE_tdstSuperObject **_p_hSectorList,
                                                short *_p_shNbOfSectors)
{
    SECT_tdxHandleOfSectorObject                 hSectorObject;
    SECT_tdxHandleOfElementLstCharacter          hCharacter;
    HIE_tdstSuperObject                         *hChild;
    SECT_tdxHandleOfElementLstGraphicInteraction hGraphicInteractionChild;
    HIE_tdstSuperObject                         *hNeighbour;
    short                shNbNeighbours;
    short                shLoop;
    short                shIdx;
    short                shCountBefore;

    *_p_shNbOfSectors = 0;
    hSectorObject = (SECT_tdxHandleOfSectorObject)HIE_fn_hGetSuperObjectObject(_hSprObjSector);
    if ((_hSprObjSector->lDrawModeMask & GLI_C_lHasNoMirror) == 0) {
        HIE_fn_hFindAllMirrorsInHierarchy(_hVpt, _hSprObjSector, _p_hHandleOfMirror,
                                          _p_hHandleOfGeometricMirror, _p_shNbOfSectors, 6);
    }
    for (hCharacter = LST2_M_DynamicGetFirstElement(&hSectorObject->stListOfCharacters);
         hCharacter != NULL;
         hCharacter = LST2_M_DynamicGetNextElement(hCharacter)) {
        hChild = hCharacter->hPointerOfCharacter;
        if ((hChild->lDrawModeMask & GLI_C_lHasNoMirror) == 0) {
            HIE_fn_hFindAllMirrorsInHierarchy(_hVpt, hChild, _p_hHandleOfMirror,
                                              _p_hHandleOfGeometricMirror, _p_shNbOfSectors, 6);
        }
    }

    shIdx = 0;
    if (0 < *_p_shNbOfSectors) {
        do {
            _p_hSectorList[shIdx] = _hSprObjSector;
            shIdx = (short)(shIdx + 1);
        } while (shIdx < *_p_shNbOfSectors);
    }

    hGraphicInteractionChild = LST2_M_StaticGetFirstElement(&hSectorObject->stListOfSectorsInGraphicInteraction);
    shNbNeighbours = (short)LST2_M_StaticGetNumberOfElements(&hSectorObject->stListOfSectorsInGraphicInteraction);
    if (0 < shNbNeighbours) {
        shLoop = shNbNeighbours;
        do {
            shCountBefore = *_p_shNbOfSectors;
            shIdx         = shCountBefore;
            hNeighbour    = hGraphicInteractionChild->hPointerOfSectorSO;
            if ((hNeighbour->lDrawModeMask & GLI_C_lHasNoMirror) == 0) {
                HIE_fn_hFindAllMirrorsInHierarchy(_hVpt, hNeighbour, _p_hHandleOfMirror,
                                                  _p_hHandleOfGeometricMirror, _p_shNbOfSectors, 6);
            }
            for (hCharacter = LST2_M_DynamicGetFirstElement(&((SECT_tdxHandleOfSectorObject)HIE_fn_hGetSuperObjectObject(hNeighbour))->stListOfCharacters);
                 hCharacter != NULL;
                 hCharacter = LST2_M_DynamicGetNextElement(hCharacter)) {
                hChild = hCharacter->hPointerOfCharacter;
                if ((hChild->lDrawModeMask & GLI_C_lHasNoMirror) == 0) {
                    HIE_fn_hFindAllMirrorsInHierarchy(_hVpt, hChild, _p_hHandleOfMirror,
                                                      _p_hHandleOfGeometricMirror,
                                                      _p_shNbOfSectors, 6);
                }
            }
            if (shCountBefore < *_p_shNbOfSectors) {
                do {
                    _p_hSectorList[shIdx] = hNeighbour;
                    shIdx = (short)(shIdx + 1);
                } while (shIdx < *_p_shNbOfSectors);
            }
            hGraphicInteractionChild = LST2_M_StaticGetNextElement(hGraphicInteractionChild);
            shLoop   = (short)(shLoop - 1);
        } while (shLoop != 0);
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
    unsigned long  aulDevAttr[24];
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

        GLD_bGetDeviceAttributes((unsigned long)(short)hDevice, (void *)aulDevAttr);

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
            if (stI.xX * stNormal.xX + stI.xY * stNormal.xY + stI.xZ * stNormal.xZ < 0.0f) {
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

                GLI_xAdjustCameraToViewport2((void *)aulDevAttr, p_stVpt, &stCamCopy);
                fZFar = fn_xGetSectorZFar(hSprObjSector);
                GEO_fn_vComputeCameraParametersForCulling(p_stVpt, fZFar);

                if (*pucVisible != 0) {
                    pvElemSO = ((HIE_tdstSuperObject *)*ppvSectorElem)->hLinkedObject.p_Void;

                    if (((GEO_tdstGeometricObject *)*ppvGeom)->xNbElements == 1) {
                        GLI_vSetWaterplane(p_stVpt, &stNormal,
                                     stWorldPoint.xX * stNormal.xX + stWorldPoint.xY * stNormal.xY + stWorldPoint.xZ * stNormal.xZ);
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
