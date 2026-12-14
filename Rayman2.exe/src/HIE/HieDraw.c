#include "HIE/HIE_types.h"
#include "HIE/HieSpObj.h"
#include "POS/POS_types.h"
#include "POS/PosProto.h"
#include "MTH/MTH_flt.h"
#include "GEO/GEO_types.h"
#include "GEO/GeoBdVol.h"
#include "GLI/light.h"
#include "GLI/misc_trivial.h"
#include "GLI/sprite.h"
#include "GLI/watrplan.h"
#include "GLI/Object.h"
#include "HIE/HIE_globals.h"
#include "PO/POProto.h"
#include "IPO/IPOProto.h"
#include "GLI/VisuSet.h"
#include "GEO/GEO_globals.h"
#include "MMG/MMG_alloc.h"
#include "MMG/MMG_pubaccess.h"
#include "ERM/CpaError.h"
#include "GEO/ErrGEO.h"
#include "GLD/GLD_Pub.h"
#include "GEO/Culling.h"
#include "GLI/Vpt3D.h"
#include "HDL/HDL.h"
#include "GLI/GLI_BigGlobals.h"
#include "SPO/HieDrw.h"
#include "GLI/GLI_Defn.h"

POS_tdstCompletePosition *g_p_stCurrentInCamCoordsMatrix;   /* 0x00514D64 */

/* 0x00514D60 */
extern MTH_tdxReal HiePick_VoidReal;

#include "GAM/Actions/StdGame.h"

#include "SPO/HieExt.h"

#include "ISI/ISI_Ext.h"
#include "ISI/ISI_Func.h"

#include "GLI/VisuSet.h"

#include "GLI/VisuS_st.h"

#include "GAM/GAM_types.h"
#include "SPO/HieMtStk.h"

void GLI_lSendVisualSetToViewportWithRLI2(struct GLD_tdstViewportAttributes_ *_hVpt, GEO_tdstVisualSet *_hVS, MTH3D_tdstVector *_p_stCenter, long _lDrawMask, ACP_tdxHandleToRadiosity hISI);

void GLI_lSendVisualSetToViewportBV2(struct GLD_tdstViewportAttributes_ *_hVpt, GEO_tdstVisualSet *_hVS, MTH3D_tdstVector *_p_stCenter, float _fRadius, long _lDrawMask);

void GLI_lSendVisualSetToViewport(struct GLD_tdstViewportAttributes_ *_hVpt, GEO_tdstVisualSet *_hVS, float _xDistance, long _lDrawMask);

void GLI_lSendVisualSetToViewport2(struct GLD_tdstViewportAttributes_ *_hVpt, GEO_tdstVisualSet *_hVS, MTH3D_tdstVector *_p_stCenter, long _lDrawMask);

void ISI_fn_vFreeISI(ACP_tdxHandleToRadiosity hRLI);

#include "GAM/Actions/MSlight.h"
#include "GLI/light.h"

/* 0x00416D40 */
extern unsigned char fn_ucGetNumberOfRLIFromCharacter(HIE_tdstSuperObject *hSprObj,
                                                      unsigned char *p_ucIndex1,
                                                      unsigned char *p_ucIndex2,
                                                      MTH_tdxReal *p_xPercent);

#include "GAM/Actions/3dData.h"

POS_tdstCompletePosition *HIE_hRetrieveCurrentMatrix(void)
{
    return HIE_g_p_stCurrentInCamCoordsMatrix;
}

void fn_vSendOneModuleToViewPort(GLD_tdxHandleToViewportAttributes _hVpt, HIE_tdxHandleToSuperObject _hSprObj , long _lDrawMask);

#pragma optimize("y", off)
void HIE_fn_vSendStaticWorldToViewport(void *_hVpt,
                                        HIE_tdstSuperObject *_hSprObj,
                                        long _DrawMask,
                                        long _lCullingResult)
{
    ACP_tdxIndex i;
    HIE_tdstSuperObject *hChild;
    long lCullingResult;
    GEO_tdxHandleToParallelBox hParallelBox;
    MTH3D_tdstVector *p_stBdvMinPoint, *p_stBdvMaxPoint;
    MTH3D_tdstVector stMinPoint, stMaxPoint;

    _DrawMask &= HIE_fn_lGetSuperObjectDrawMask(_hSprObj);

    HIE_fn_vPushMatrix(_hSprObj);
    HIE_fn_vPushOnCameraMatrixStack(_hSprObj);

    if (_lCullingResult != GEO_C_lCullingOut)
    {

        if (HIE_M_MustBeDisplayed(_DrawMask) && !HIE_fn_SO_bIsHidden( _hSprObj ))
        {

            fn_vSendOneModuleToViewPort(_hVpt, _hSprObj, _DrawMask);
        }
    }

    HIE_M_ForEachChildOf(_hSprObj, hChild, i)
    {
        hParallelBox = (GEO_tdxHandleToParallelBox) HIE_fn_hGetSuperObjectBoundingVolume(hChild);
        if ( hParallelBox )
        {
            POS_tdstCompletePosition *hMatrix;

            p_stBdvMinPoint = GEO_fn_pGetMinPointOfParallelBox(hParallelBox);
            p_stBdvMaxPoint = GEO_fn_pGetMaxPointOfParallelBox(hParallelBox);

            hMatrix = HIE_fn_hGetSuperObjectGlobalMatrix(hChild);
            if(!POS_fn_ulIsIdentityMatrix(hMatrix))
            {
                MTH3D_tdstVector *p_stTransVec;

                p_stTransVec = POS_fn_vGetTranslationVectorReadOnly(hMatrix);
                MTH3D_M_vAddVector(&stMinPoint, p_stTransVec, p_stBdvMinPoint);
                MTH3D_M_vAddVector(&stMaxPoint, p_stTransVec, p_stBdvMaxPoint);
                p_stBdvMinPoint = &stMinPoint;
                p_stBdvMaxPoint = &stMaxPoint;
            }

            lCullingResult = GEO_lCullingBox(_hVpt, p_stBdvMinPoint, p_stBdvMaxPoint, _lCullingResult);
        }
        else
        {
            lCullingResult = GEO_C_lCullingIntersect;
        }
        if ( (lCullingResult != GEO_C_lCullingOut) || HIE_fn_SO_bCheckChildren(hChild) )
        {
            HIE_fn_vSendStaticWorldToViewport(_hVpt,
                hChild,
                _DrawMask,
                lCullingResult);
        }
    }

    HIE_fn_vPopMatrix();
    HIE_fn_vPopOnCameraMatrixStack();
}
#pragma optimize("", on)

void HIE_fn_vSendCharacterModulesToViewPort(void *hVpt,
                                             HIE_tdstSuperObject *hSprObj,
                                             long DrawMask)
{
    HIE_tdstSuperObject *hChild;
    GLI_tdxHandleToLight hLight;

    if (HIE_fn_SO_bIsSuperimposed(hSprObj))
        return;

    HIE_fn_vPushMatrix(hSprObj);
    HIE_fn_vPushOnCameraMatrixStack(hSprObj);

    if ((unsigned char)(hSprObj->ulFlags >> 16) & 0x02)
        GLI_xSetViewportLightsOnOff(0);
    hLight = HIE_fn_hGetSuperObjectLight(hSprObj);
    if (hLight)
        GLI_vAddLightToViewport(hVpt, hLight);

    DrawMask &= HIE_fn_lGetSuperObjectDrawMask(hSprObj);
    if (HIE_M_MustBeDisplayed(DrawMask) && !HIE_fn_SO_bIsHidden(hSprObj))
        fn_vSendOneModuleToViewPort(hVpt, hSprObj, DrawMask);

    for (hChild = hSprObj->hFirstElementDyn;
         hChild != NULL;
         hChild = hChild->hNextBrotherDyn)
    {
        if (HIE_fn_ulGetSuperObjectType(hChild) != HIE_C_ulActor)
            HIE_fn_vSendCharacterModulesToViewPort(hVpt, hChild, DrawMask);
    }

    if (hLight)
        GLI_vPopLightsInViewport(hVpt, 1);
    if ((unsigned char)(hSprObj->ulFlags >> 16) & 0x02)
        GLI_xSetViewportLightsOnOff(1);

    HIE_fn_vPopMatrix();
    HIE_fn_vPopOnCameraMatrixStack();
}

void HIE_vSetCharactereRLI ( unsigned char ucNbRLI, unsigned char ucIndex1, unsigned char ucIndex2, MTH_tdxReal xPercent);

#pragma optimize("y", off)

#define SPO_M_UpdateLightsBeforeSending(_hSO,_hLight,_hVpt) \
{                                                           \
    if (((_hSO)->ulFlags & HIE_C_Flag_ExcluLight))          \
        GLI_xSetViewportLightsOnOff(0);                     \
    _hLight=HIE_fn_hGetSuperObjectLight(_hSO);              \
    if(_hLight)                                             \
        GLI_vAddLightToViewport(_hVpt,_hLight);             \
}

#define SPO_M_UpdateLightsAfterSending(_hSO,_hLight,_hVpt)  \
{                                                           \
    if(_hLight)                                             \
    {                                                       \
        GLI_vPopLightsInViewport(_hVpt , 1);                \
    }                                                       \
    if (((_hSO)->ulFlags & HIE_C_Flag_ExcluLight))          \
        GLI_xSetViewportLightsOnOff(1);                     \
}

void HIE_fn_vSendCharacterToViewport
(
    void                                *_hVpt,
    HIE_tdstSuperObject                 *_hSprObj,
    long                                _DrawMask,
    long                                _lCullingResult
)
{
    ACP_tdxIndex                        i;
    HIE_tdstSuperObject                 *hChild;
    void                                *hLight;
    GEO_tdxHandleToBoundingSphere       hBoundingSphere = NULL;
    ACP_tdxBool                         bCanComputeLight , bDisplayed , bOnPlatform;
    MTH_tdxReal                         xTransparencyZoneLevel,xTransparencyZoneMax,xMaxZone,xMinZone;
    unsigned long                       ulCustomBit , ulFlags , ulDrawMask;
    unsigned char                       ucIndex1, ucIndex2, ucNbRLIUse ;
    MTH_tdxReal                         xPercent ;
    MTH3D_tdstVector                    *p_stSphereCenter;
    MTH_tdxReal                         xSphereRadius;
    HIE_tdstSuperObject                 *hFather;

    int                                 cRLIEnabled;
    MTH3D_tdstVector                    stTransformedCenter;
    MTH_tdxReal                         xScale;
    int                                 iLight;
    int                                 bInRange;

    if ( HIE_fn_SO_bIsSuperimposed (_hSprObj) || !M_ObjectIsActive((struct tdstEngineObject_*)HIE_fn_hGetSuperObjectObject(_hSprObj)) )
    {
        return ;
    }

    ulCustomBit = fn_ulStandardGameGetCustomBitsSO(_hSprObj);

    if( HIE_fn_SO_bIsHidden(_hSprObj) )
    {
        MS_tdxHandleToStandardGame hStdGame = M_GetMSHandle(_hSprObj,StandardGame);

        fn_vStandardGameSetCustomBits(hStdGame, ulCustomBit | GAM_C_CustBitOutOfVisibility);
        fn_vStandardGameSetUselessCulling(hStdGame,FALSE);
        return;
    }

    bOnPlatform = FALSE;

    hFather = HIE_M_hGetSuperObjectFather(_hSprObj);
    if( hFather && (HIE_fn_ulGetSuperObjectType(hFather) == HIE_C_ulActor) && (fn_ucStandardGameGetPlatFormType(M_GetMSHandle(hFather, StandardGame)) != 0) )
    {
        bOnPlatform = TRUE;
#if !defined(U64_NO_PUSH_MATRIX)
        HIE_fn_vPushMatrix (hFather);
#endif
        HIE_fn_vPushOnCameraMatrixStack(hFather);
    }

#if !defined(U64_NO_PUSH_MATRIX)
    HIE_fn_vPushMatrix (_hSprObj);
#endif
    HIE_fn_vPushOnCameraMatrixStack(_hSprObj);

    hBoundingSphere = (GEO_tdxHandleToBoundingSphere)HIE_fn_hGetSuperObjectBoundingVolume(_hSprObj);
    if (hBoundingSphere)
    {
        p_stSphereCenter = GEO_fn_pGetCenterPointOfBoundingSphere(hBoundingSphere);
        xSphereRadius = GEO_fn_xGetRadiusOfBoundingSphere(hBoundingSphere);
    }

    if( ulCustomBit & GAM_C_CustBitUsesTransparencyZone )
    {
        xTransparencyZoneMax    = GEO_xGetZFar();
        xTransparencyZoneLevel  = GEO_xGetZFarTransparencyZone();
        xMaxZone                = MTH_M_xLongToReal(fn_ucStandardGameGetTransparencyZoneMaxSO(_hSprObj));
        xMinZone                = MTH_M_xLongToReal(fn_ucStandardGameGetTransparencyZoneMinSO(_hSprObj));

        if( MTH_M_bIsNull(xTransparencyZoneMax) )
        {
            GEO_vSetZFar( xMaxZone );
            GEO_vSetZFarTransparencyZone( MTH_M_xSub( xMaxZone , xMinZone ) );
        }
        else if( MTH_M_bLess( xMinZone , xTransparencyZoneMax ) )
        {
            GEO_vSetZFar( MTH_M_xMin(xTransparencyZoneMax , xMaxZone) );
            GEO_vSetZFarTransparencyZone( MTH_M_xSub( GEO_xGetZFar() , xMinZone ) );
        }
        ulFlags = HIE_fn_SO_ulGetFlags(_hSprObj);
        HIE_fn_SO_vSetFlags(_hSprObj, ulFlags | HIE_C_Flag_ModuleTransparency);
        ulDrawMask = HIE_fn_lGetSuperObjectDrawMask(_hSprObj);
        HIE_fn_vSetSuperObjectDrawMask(_hSprObj , ulDrawMask & ~GLI_C_lIsNotGrided );

        _lCullingResult &= ~(GEO_C_lCullingNear | GEO_C_lCullingFar);
    }

    if( (_lCullingResult != GEO_C_lCullingIn) && hBoundingSphere )
        _lCullingResult = GEO_lCullingSphereNoMMM(_hVpt, p_stSphereCenter, xSphereRadius, HIE_fn_hGetSuperObjectGlobalMatrix(_hSprObj), _lCullingResult);
    else
        _lCullingResult  = GEO_C_lCullingIn;

    _DrawMask |= ~HIE_C_InheritableFlags;
    _DrawMask &= HIE_fn_lGetSuperObjectDrawMask(_hSprObj);

    if ( HIE_M_MustBeDisplayed(_DrawMask) && !HIE_fn_SO_bIsHidden( _hSprObj ) && (_lCullingResult != GEO_C_lCullingOut) )
    {
        ulCustomBit &= ~GAM_C_CustBitOutOfVisibility;
        bDisplayed = TRUE;

        fn_vStandardGameSetUselessCulling(M_GetMSHandle(_hSprObj,StandardGame),TRUE);

    }
    else
    {

        ulCustomBit |= GAM_C_CustBitOutOfVisibility;
        bDisplayed = FALSE;

        fn_vStandardGameSetUselessCulling(M_GetMSHandle(_hSprObj,StandardGame),FALSE);

    }

    fn_vStandardGameSetCustomBits(M_GetMSHandle(_hSprObj,StandardGame), ulCustomBit);

    if( bDisplayed && (HIE_M_lGetNumberOfChildren(_hSprObj) > 0) )
    {

        ucNbRLIUse = fn_ucGetNumberOfRLIFromCharacter (_hSprObj, &ucIndex1, &ucIndex2, &xPercent) ;
        HIE_vSetCharactereRLI ( ucNbRLIUse, ucIndex1, ucIndex2, xPercent ) ;

        bCanComputeLight = TRUE;

        if ( ucNbRLIUse > 0 )
        {
            GLI_xSetViewportLightsOnOff(0);
        }
        else
        {
            SPO_M_UpdateLightsBeforeSending(_hSprObj , hLight , _hVpt);
        }

        fn_v3dDataUpdateLightCounter(_hSprObj);
        cRLIEnabled = fn_b3dDataCanComputeLight(_hSprObj);
        if (hBoundingSphere == NULL) {
            GLI_vResetTableOfActiveLightsForChar((char)(cRLIEnabled != 0));
        } else {
            xScale = POS_fn_xGetMaxScale(HIE_fn_hGetSuperObjectGlobalMatrix(_hSprObj));
            xSphereRadius = xScale * xSphereRadius;
            POS_fn_vMulMatrixVertex(&stTransformedCenter,
                                    HIE_fn_hGetSuperObjectGlobalMatrix(_hSprObj),
                                    p_stSphereCenter);
            for (iLight = 0; iLight < g_lActiveLightCount; iLight++) {
                bInRange = GLI_bDoesLightAffectBV(GLI_gs_aDEF_p_CurrentListOfLight[iLight],
                                        &stTransformedCenter, xSphereRadius);
                GLI_vSetLightActivityForChar(iLight, (unsigned char)((char)bInRange != '\0'));
            }
        }

        HIE_M_ForEachChildOf(_hSprObj, hChild, i)
        if (HIE_fn_ulGetSuperObjectType(hChild)!=HIE_C_ulActor)
            HIE_fn_vSendCharacterModulesToViewPort(_hVpt, hChild, _DrawMask );

        if ( ucNbRLIUse > 0 )
        {
            GLI_xSetViewportLightsOnOff(1);
        }
        else
        {
            SPO_M_UpdateLightsAfterSending(_hSprObj , hLight , _hVpt);
        }

        HIE_vSetCharactereRLI ( 0, 0, 0, 0 ) ;

    }

    if( ulCustomBit & GAM_C_CustBitUsesTransparencyZone )
    {
        GEO_vSetZFar( xTransparencyZoneMax );
        GEO_vSetZFarTransparencyZone( xTransparencyZoneLevel );
        HIE_fn_SO_vSetFlags(_hSprObj, ulFlags);
        HIE_fn_vSetSuperObjectDrawMask(_hSprObj , ulDrawMask );
    }

#if !defined(U64_NO_PUSH_MATRIX)
    HIE_fn_vPopMatrix();
#endif
    HIE_fn_vPopOnCameraMatrixStack();

    if( bOnPlatform )
    {
#if !defined(U64_NO_PUSH_MATRIX)
        HIE_fn_vPopMatrix ();
#endif
        HIE_fn_vPopOnCameraMatrixStack();
    }

}
#pragma optimize("", on)

#pragma optimize("y", off)
void HIE_fn_hFindAllMirrorsInHierarchy(void *hVpt, HIE_tdstSuperObject *hSprObj,
    HIE_tdstSuperObject **p_hHandleOfMirror, void **p_hHandleOfGeometricMirror,
    short *p_shNbOfMirrors, short shNbMaxOfMirrors)
{
    unsigned long ulType;
    int bOBB;
    float *pBV;
    long lCulling;
    HIE_tdstSuperObject *hChild;
    MTH3D_tdstVector stMin, stMax;
    MTH3D_tdstVector *pTranslation;
    POS_tdstCompletePosition *hMatrix;
    short sCount;
    void *pPOData;
    POS_tdstCompletePosition stLocalMatrix;

    pBV = (float *)hSprObj->hBoundingVolume;
    bOBB = (hSprObj->ulFlags & HIE_C_Flag_ulTypeOfBoundingVolume) != 0;

    /* 0x0045C850 */
    if (pBV != NULL) {
        if (!bOBB) {
            lCulling = GEO_lCullingSphere(hVpt, (MTH3D_tdstVector *)pBV, pBV[3],
                                           hSprObj->hGlobalMatrix, 0);
        } else {

            hMatrix = (POS_tdstCompletePosition *)hSprObj->hGlobalMatrix;
            pTranslation = POS_fn_vGetTranslationVectorReadOnly(hMatrix);
            stMin.xX = pBV[0] + pTranslation->xX; stMin.xY = pBV[1] + pTranslation->xY;
            stMin.xZ = pBV[2] + pTranslation->xZ;
            stMax.xX = pBV[3] + pTranslation->xX; stMax.xY = pBV[4] + pTranslation->xY;
            stMax.xZ = pBV[5] + pTranslation->xZ;
            /* 0x0045C850 */
            POS_fn_vSetIdentityMatrix(&stLocalMatrix);
            lCulling = GEO_lCullingBox(hVpt, &stMin, &stMax, 0);
        }

        if (lCulling == GEO_C_lCullingOut)
            return;
    }

    ulType = hSprObj->ulTypeOfLinkedObject;
    if ((ulType & 0x250) != 0) {
        sCount = *p_shNbOfMirrors;
        if (sCount < shNbMaxOfMirrors) {
            p_hHandleOfMirror[sCount] = hSprObj;
            if (ulType == HIE_C_ulMirror) {
                p_hHandleOfGeometricMirror[sCount] = hSprObj->hLinkedObject.p_Void;
            } else if (ulType == HIE_C_ulPO_Mirror || ulType == HIE_C_ulIPO_Mirror) {
                /* 0x0045C850 */
                pPOData = IPO_fn_hGetPhysicalObject(hSprObj->hLinkedObject.p_Void);
                if (ulType == HIE_C_ulIPO_Mirror)
                    pPOData = IPO_fn_hGetPhysicalObject(pPOData);
                GLI_vGetVisualSetLOD(pPOData, 0, &HiePick_VoidReal, &HiePick_GeoHandle);
                p_hHandleOfGeometricMirror[sCount] = HiePick_GeoHandle;
            }
            (*p_shNbOfMirrors)++;
        }
    }

    for (hChild = hSprObj->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn) {
        HIE_fn_hFindAllMirrorsInHierarchy(hVpt, hChild, p_hHandleOfMirror,
                                           p_hHandleOfGeometricMirror,
                                           p_shNbOfMirrors, shNbMaxOfMirrors);
    }
}
#pragma optimize("", on)

/* 0x004A7248 */
void HIE_fn_vSendSPOToFixViewport
(
    void                                *_hVpt,
    HIE_tdstSuperObject                 *_hSprObj,
    long                                _DrawMask,
    long                                _lCullingResult
)
{
    ACP_tdxIndex                        i;
    HIE_tdstSuperObject                 *hChild;
    GLI_tdxHandleToLight                hLight;
    GEO_tdxHandleToBoundingSphere       hBoundingSphere = NULL;
    ACP_tdxBool                         bDisplayed;
    MTH3D_tdstVector                    stSphereCenter;
    MTH_tdxReal                         xSphereRadius;
    unsigned long                       ulCustomBit;
    unsigned char                       ucIndex1, ucIndex2, ucNbRLIUse ;
    MTH_tdxReal                         xPercent ;

    HIE_fn_vPushMatrix (_hSprObj);

    HIE_fn_vPushOnCameraMatrixStack(_hSprObj);

    if ( HIE_fn_ulGetSuperObjectType(_hSprObj) == HIE_C_ulActor )
    {
        if( HIE_M_lGetNumberOfChildren(_hSprObj) > 0)
        {

            MS_tdxHandleToStandardGame hStdGame = M_GetMSHandle(_hSprObj,StandardGame);

            hBoundingSphere = (GEO_tdxHandleToBoundingSphere)HIE_fn_hGetSuperObjectBoundingVolume(_hSprObj);
            if ( hBoundingSphere )
            {
                MTH3D_M_vCopyVector(&stSphereCenter, GEO_fn_pGetCenterPointOfBoundingSphere(hBoundingSphere));
                xSphereRadius = GEO_fn_xGetRadiusOfBoundingSphere(hBoundingSphere);
            }

            if( (_lCullingResult != GEO_C_lCullingIn) && hBoundingSphere )
                _lCullingResult = GEO_lCullingSphereNoMMM(_hVpt, &stSphereCenter, xSphereRadius, HIE_fn_hGetSuperObjectGlobalMatrix(_hSprObj), _lCullingResult);
            else
                _lCullingResult = GEO_C_lCullingIn;

            _DrawMask |= ~HIE_C_InheritableFlags;
            _DrawMask &= HIE_fn_lGetSuperObjectDrawMask(_hSprObj);
            ulCustomBit = fn_ulStandardGameGetCustomBitsSO(_hSprObj);

            if ( HIE_M_MustBeDisplayed(_DrawMask) && !HIE_fn_SO_bIsHidden( _hSprObj ) && (_lCullingResult != GEO_C_lCullingOut))
            {
                ulCustomBit &= ~GAM_C_CustBitOutOfVisibility;
                bDisplayed = TRUE;

                fn_vStandardGameSetUselessCulling(hStdGame,TRUE);

            }
            else
            {

                ulCustomBit |= GAM_C_CustBitOutOfVisibility;
                bDisplayed = FALSE;

                fn_vStandardGameSetUselessCulling(hStdGame,FALSE);

            }

            fn_vStandardGameSetCustomBits(hStdGame,ulCustomBit);

            if(bDisplayed)
            {

                SPO_M_UpdateLightsBeforeSending(_hSprObj , hLight , _hVpt);
                ucNbRLIUse = fn_ucGetNumberOfRLIFromCharacter (_hSprObj, &ucIndex1, &ucIndex2, &xPercent) ;
                HIE_vSetCharactereRLI ( ucNbRLIUse, ucIndex1, ucIndex2, xPercent ) ;

                HIE_M_ForEachChildOf(_hSprObj, hChild, i)
                if (HIE_fn_ulGetSuperObjectType(hChild)!=HIE_C_ulActor)
                {
                    if (HIE_fn_SO_ulGetFlags(_hSprObj) & HIE_C_Flag_ulRenderOnNearPlane)
                        HIE_fn_SO_vSetFlags(hChild, HIE_fn_SO_ulGetFlags(hChild) | HIE_C_Flag_ulRenderOnNearPlane);
                    HIE_fn_vSendSPOToFixViewport(_hVpt, hChild, _DrawMask , _lCullingResult);
                }

                SPO_M_UpdateLightsAfterSending(_hSprObj , hLight , _hVpt);
                HIE_vSetCharactereRLI(0, 0, 0, 0) ;

            }
        }
        else
        {

        }
    }
    else
    {

        _DrawMask &= HIE_fn_lGetSuperObjectDrawMask(_hSprObj);
        if ( HIE_M_MustBeDisplayed(_DrawMask) && !HIE_fn_SO_bIsHidden( _hSprObj ) )
            fn_vSendOneModuleToViewPort(_hVpt ,_hSprObj, _DrawMask);

        HIE_M_ForEachChildOf(_hSprObj, hChild, i)
        if ( HIE_fn_ulGetSuperObjectType(hChild) != HIE_C_ulActor )
            HIE_fn_vSendSPOToFixViewport(_hVpt, hChild, _DrawMask, _lCullingResult);

    }

    HIE_fn_vPopMatrix ();
    HIE_fn_vPopOnCameraMatrixStack();

}

ACP_tdxBool HIE_fn_bSendSPOToFixViewport(void *_hVpt, long _lDrawMask)
{
    char cSaveFog;
    unsigned char ucSinusState;
    short xI;
    HIE_tdstSuperObject **ppSPO;

    cSaveFog = GLI_cGlobalFogIsOn;
    GLI_cGlobalFogIsOn = 0;
    GLI_vFogOff();
    ucSinusState = GLI_fn_SinusEffect_vGetState();
    if (!GLI_fn_SinusEffect_cIsSecondViewportAffected())
        GLI_fn_SinusEffect_vSetState(0);

    HIE_fn_bInitCameraMatrixStack(_hVpt);

    ppSPO = (HIE_tdstSuperObject **)HIE_gd_hFixSPO;
    for (xI = 0; xI < HIE_g_xFixIndex; xI++, ppSPO++) {
        HIE_fn_vSendSPOToFixViewport(_hVpt, *ppSPO,
            (long)((unsigned long)(*ppSPO)->lDrawModeMask & (unsigned long)_lDrawMask), 0);
    }

    GLI_fn_SinusEffect_vSetState(ucSinusState);
    GLI_cGlobalFogIsOn = cSaveFog;
    if (cSaveFog)
        GLI_vFogOn();

    return 1;
}

/* 0x0045CD30 */
void *HIE_fn_p_stGetGeometricObjectFromSuperObject(HIE_tdstSuperObject *h_SuperObject)
{
    unsigned long   ulSOType;
    void           *h_PO;
    MTH_tdxReal     p_xThreshold;
    GEO_tdstGeometricObject *p_stObject;

    p_stObject = NULL;

    ulSOType = h_SuperObject->ulTypeOfLinkedObject;

    if (ulSOType == HIE_C_ulEDT_Geometric)
    {
        p_stObject = h_SuperObject->hLinkedObject.p_Void;
    }
    else if (ulSOType & (HIE_C_ulPO | HIE_C_ulPO_Mirror))
    {
        h_PO = h_SuperObject->hLinkedObject.p_Void;
        GLI_vGetVisualSetLOD(PO_fn_hGetVisualSet(h_PO), 0, &p_xThreshold, &p_stObject);
    }
    else if (ulSOType & (HIE_C_ulIPO | HIE_C_ulIPO_Mirror))
    {
        h_PO = IPO_fn_hGetPhysicalObject(h_SuperObject->hLinkedObject.p_Void);
        GLI_vGetVisualSetLOD(PO_fn_hGetVisualSet(h_PO), 0, &p_xThreshold, &p_stObject);
    }
    return p_stObject;
}

/* 0x0045CDA0 */
void HIE_vSetCharactereRLI ( unsigned char ucNbRLI, unsigned char ucIndex1, unsigned char ucIndex2, MTH_tdxReal xPercent)
{
    HIE_g_ucRenderMode = ucNbRLI;
    HIE_g_ucShadowIdx  = (unsigned char)(ucIndex1 - 1);
    HIE_g_ucMirrorIdx  = (unsigned char)(ucIndex2 - 1);
    HIE_g_xMirrorBlend = xPercent;
}

/* 0x0045CDD0 */
void fn_vSendOneModuleToViewPort(GLD_tdxHandleToViewportAttributes _hVpt,
									 HIE_tdxHandleToSuperObject   _hSprObj ,
									 long _lDrawMask)
{
    unsigned long	ulType;
    MTH_tdxReal		fGlobalAlphaTemp;
    MTH_tdxReal		fCullingTransparency;
    GEO_tdxHandleToBoundingSphere hBV;
    MTH3D_tdstVector stCenter;
    float fRadius;
    void *hVS;
    void *hPO;
    ACP_tdxHandleToRadiosity hRLI;
    ACP_tdxHandleToRadiosity hBlendRLI;
    int iLODCount;

    GLI_vSetLensFlareRef(_hSprObj);
    fGlobalAlphaTemp = GLI_vGetGlobalAlpha();
    fCullingTransparency = GEO_xGetZFarTransparencyLevel();
    GLI_vSetGlobalAlpha(MTH_M_xMul(HIE_fn_fGetSuperObjectTransparenceLevel(_hSprObj), fCullingTransparency));

    ulType = HIE_fn_ulGetSuperObjectType(_hSprObj);
    if( ulType == HIE_C_ulPO )
    {
        hBV = (GEO_tdxHandleToBoundingSphere)PO_fn_hGetBoundingVolume(HIE_fn_hGetSuperObjectObject(_hSprObj));
        MTH3D_M_vCopyVector(&stCenter, GEO_fn_pGetCenterPointOfBoundingSphere(hBV));
        fRadius = GEO_fn_xGetRadiusOfBoundingSphere(hBV);
        hVS = PO_fn_hGetVisualSet(HIE_fn_hGetSuperObjectObject(_hSprObj));
        iLODCount = GLI_lGetVisualSetNumbertOfLOD(hVS);
        if (HIE_g_ucRenderMode == 0 && iLODCount == 1) {
            hRLI = GLI_hGetRLI(hVS, 0);
            GLI_lSendVisualSetToViewportWithRLI2(_hVpt, hVS, &stCenter, _lDrawMask, hRLI);
            GLI_vSetGlobalAlpha(fGlobalAlphaTemp); return;
        }
        if (HIE_g_ucRenderMode == 1) {
            hRLI = GLI_hGetRLI(hVS, HIE_g_ucShadowIdx);
            GLI_lSendVisualSetToViewportWithRLI2(_hVpt, hVS, &stCenter, _lDrawMask, hRLI);
            GLI_vSetGlobalAlpha(fGlobalAlphaTemp); return;
        }
        if (HIE_g_ucRenderMode == 2) {
            hBlendRLI = GLI_hComputeBlendRLI(hVS, HIE_g_ucShadowIdx, HIE_g_ucMirrorIdx, NULL,
                                             HIE_g_xMirrorBlend);
            if (hBlendRLI != NULL) {
                GLI_lSendVisualSetToViewportWithRLI2(_hVpt, hVS, &stCenter, _lDrawMask, hBlendRLI);
                ISI_fn_vFreeISI(hBlendRLI);
                GLI_vSetGlobalAlpha(fGlobalAlphaTemp); return;
            }
            if (hBV != NULL) GLI_lSendVisualSetToViewportBV2(_hVpt, hVS, &stCenter, fRadius, _lDrawMask);
            else              GLI_lSendVisualSetToViewport2(_hVpt, hVS, &stCenter, _lDrawMask);
            GLI_vSetGlobalAlpha(fGlobalAlphaTemp); return;
        }

        if (hBV != NULL) GLI_lSendVisualSetToViewportBV2(_hVpt, hVS, &stCenter, fRadius, _lDrawMask);
        else              GLI_lSendVisualSetToViewport2(_hVpt, hVS, &stCenter, _lDrawMask);
        GLI_vSetGlobalAlpha(fGlobalAlphaTemp); return;
    }

    if( ulType == HIE_C_ulIPO )
    {
        hPO = IPO_fn_hGetPhysicalObject(HIE_fn_hGetSuperObjectObject(_hSprObj));
        hBV = (GEO_tdxHandleToBoundingSphere)PO_fn_hGetBoundingVolume(hPO);
        MTH3D_M_vCopyVector(&stCenter, GEO_fn_pGetCenterPointOfBoundingSphere(hBV));
        hRLI = IPO_fn_hGetRadiosity(HIE_fn_hGetSuperObjectObject(_hSprObj));
        hVS = PO_fn_hGetVisualSet(IPO_fn_hGetPhysicalObject(HIE_fn_hGetSuperObjectObject(_hSprObj)));
        GLI_lSendVisualSetToViewportWithRLI2(_hVpt, hVS, &stCenter, _lDrawMask, hRLI);
        GLI_vSetGlobalAlpha(fGlobalAlphaTemp); return;
    }

    if( ulType == HIE_C_ulIPO_Mirror )
    {
        if (bViewingInMirror) {
            hPO = IPO_fn_hGetPhysicalObject(HIE_fn_hGetSuperObjectObject(_hSprObj));
            hBV = (GEO_tdxHandleToBoundingSphere)PO_fn_hGetBoundingVolume(hPO);
            MTH3D_M_vCopyVector(&stCenter, GEO_fn_pGetCenterPointOfBoundingSphere(hBV));
            hRLI = IPO_fn_hGetRadiosity(HIE_fn_hGetSuperObjectObject(_hSprObj));
            GLI_PC_fn_vSetAMirrorIsDetected(1);
            hVS = PO_fn_hGetVisualSet(IPO_fn_hGetPhysicalObject(HIE_fn_hGetSuperObjectObject(_hSprObj)));
            GLI_lSendVisualSetToViewportWithRLI2(_hVpt, hVS, &stCenter, _lDrawMask, hRLI);
            GLI_PC_fn_vSetAMirrorIsDetected(0);
            GLI_vSetGlobalAlpha(fGlobalAlphaTemp); return;
        }
    }

    else if (ulType & (HIE_C_ulEDT_Geometric | HIE_C_ulSpecialEffect))
    {
        GLI_xSendObjectToViewportWithLights(_hVpt, HIE_fn_hGetSuperObjectObject(_hSprObj), _lDrawMask);
    }

    GLI_vSetGlobalAlpha( fGlobalAlphaTemp );
}
